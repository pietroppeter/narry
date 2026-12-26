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
typedef struct Complex_0_Ilfacl51_ask5c81m5 Complex_0_Ilfacl51_ask5c81m5;
typedef struct X60Qt_0_IAarrayAfS64ZS2_ask5c81m5 X60Qt_0_IAarrayAfS64ZS2_ask5c81m5;
typedef struct X60Qt_0_IAarrayAiS64ZS2_ans73xenm X60Qt_0_IAarrayAiS64ZS2_ans73xenm;
typedef struct seq_0_Iotb7mc_alg6wab0a seq_0_Iotb7mc_alg6wab0a;
typedef struct X60Qt_0_IAarrayAR0AiS64ZS2ZS2_tes5qf0171 X60Qt_0_IAarrayAR0AiS64ZS2ZS2_tes5qf0171;
typedef struct X60Qt_0_IAarrayAR0AR0AR0AiS64ZS1ZS2ZS1ZS1_tesnzev1h1 X60Qt_0_IAarrayAR0AR0AR0AiS64ZS1ZS2ZS1ZS1_tesnzev1h1;
typedef struct seq_0_Iflf8jf1_con0ljxz8 seq_0_Iflf8jf1_con0ljxz8;
typedef struct seq_0_Ibhsdeb1_tes8nmyke seq_0_Ibhsdeb1_tes8nmyke;
typedef struct seq_0_Izimvvd1_ans73xenm seq_0_Izimvvd1_ans73xenm;
typedef struct seq_0_Iysn62v1_con0ljxz8 seq_0_Iysn62v1_con0ljxz8;
typedef struct X60Qt_0_IAarrayAR0AR0AiS64ZS1ZS2ZS1_tesnzev1h1 X60Qt_0_IAarrayAR0AR0AiS64ZS1ZS2ZS1_tesnzev1h1;
typedef struct X60Qt_0_IAarrayAR0AiS64ZS1ZS2_tesnzev1h1 X60Qt_0_IAarrayAR0AiS64ZS1ZS2_tesnzev1h1;
typedef struct X60Qt_0_IAarrayAiS64ZS1_ans73xenm X60Qt_0_IAarrayAiS64ZS1_ans73xenm;
typedef struct X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1 X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1;
typedef struct X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1;
typedef struct X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm;
typedef struct Rtti_0_sysvq0asl Rtti_0_sysvq0asl;
typedef struct LongString_0_sysvq0asl LongString_0_sysvq0asl;
typedef struct X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8 X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8;
typedef struct Exception_0_sysvq0asl Exception_0_sysvq0asl;
typedef struct ArrayError_Obj_0_faignbvsy1 ArrayError_Obj_0_faignbvsy1;
typedef struct X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs;
typedef struct X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1;
typedef struct Reading_0_tap0nnptj1 Reading_0_tap0nnptj1;
typedef struct openArray_0_I8jqt5c1_ask5c81m5{
  NF64* a_0;
  NI64 len_0;}
openArray_0_I8jqt5c1_ask5c81m5;
typedef struct seq_0_Izimvvd1_ans73xenm{
  NI64 len_0;
  NF64* data_0;}
seq_0_Izimvvd1_ans73xenm;
typedef struct openArray_0_Ij9i6zj_alg6wab0a{
  NI64* a_0;
  NI64 len_0;}
openArray_0_Ij9i6zj_alg6wab0a;
typedef struct openArray_0_Ijejnmx1_funtz6gny{
  NB8* a_0;
  NI64 len_0;}
openArray_0_Ijejnmx1_funtz6gny;
typedef struct openArray_0_Is9op9a_funtz6gny{
  Complex_0_Ilfacl51_ask5c81m5* a_0;
  NI64 len_0;}
openArray_0_Is9op9a_funtz6gny;
typedef struct seq_0_Is8b1t31_funtz6gny{
  NI64 len_0;
  Complex_0_Ilfacl51_ask5c81m5* data_0;}
seq_0_Is8b1t31_funtz6gny;
typedef struct openArray_0_If5caa5_tes5qf0171{
  X60Qt_0_IAarrayAfS64ZS2_ask5c81m5* a_0;
  NI64 len_0;}
openArray_0_If5caa5_tes5qf0171;
typedef struct seq_0_Idrttvc_tesnzev1h1{
  NI64 len_0;
  X60Qt_0_IAarrayAiS64ZS2_ans73xenm* data_0;}
seq_0_Idrttvc_tesnzev1h1;
typedef struct openArray_0_Iztnliv_tes5qf0171{
  X60Qt_0_IAarrayAiS64ZS2_ans73xenm* a_0;
  NI64 len_0;}
openArray_0_Iztnliv_tes5qf0171;
typedef struct seq_0_Iotb7mc_alg6wab0a{
  NI64 len_0;
  NI64* data_0;}
seq_0_Iotb7mc_alg6wab0a;
typedef struct openArray_0_Iley2vg1_bufycwoyy1{
  seq_0_Iotb7mc_alg6wab0a* a_0;
  NI64 len_0;}
openArray_0_Iley2vg1_bufycwoyy1;
typedef struct openArray_0_I1j8mmx1_tesnzev1h1{
  X60Qt_0_IAarrayAR0AiS64ZS2ZS2_tes5qf0171* a_0;
  NI64 len_0;}
openArray_0_I1j8mmx1_tesnzev1h1;
typedef struct openArray_0_Ippt7jr1_tesnzev1h1{
  X60Qt_0_IAarrayAR0AR0AR0AiS64ZS1ZS2ZS1ZS1_tesnzev1h1* a_0;
  NI64 len_0;}
openArray_0_Ippt7jr1_tesnzev1h1;
typedef struct seq_0_Iysn62v1_con0ljxz8{
  NI64 len_0;
  seq_0_Iotb7mc_alg6wab0a* data_0;}
seq_0_Iysn62v1_con0ljxz8;
typedef struct seq_0_Iflf8jf1_con0ljxz8{
  NI64 len_0;
  NB8* data_0;}
seq_0_Iflf8jf1_con0ljxz8;
typedef struct seq_0_Ibhsdeb1_tes8nmyke{
  NI64 len_0;
  seq_0_Iflf8jf1_con0ljxz8* data_0;}
seq_0_Ibhsdeb1_tes8nmyke;
typedef struct seq_0_Ifkkb171_tescvodg81{
  NI64 len_0;
  seq_0_Ibhsdeb1_tes8nmyke* data_0;}
seq_0_Ifkkb171_tescvodg81;
typedef struct openArray_0_Imsb8mf_tescvodg81{
  seq_0_Ibhsdeb1_tes8nmyke* a_0;
  NI64 len_0;}
openArray_0_Imsb8mf_tescvodg81;
typedef struct seq_0_Iylyr1x_funtz6gny{
  NI64 len_0;
  seq_0_Izimvvd1_ans73xenm* data_0;}
seq_0_Iylyr1x_funtz6gny;
typedef struct openArray_0_I3jo71a1_priyr5l701{
  seq_0_Izimvvd1_ans73xenm* a_0;
  NI64 len_0;}
openArray_0_I3jo71a1_priyr5l701;
typedef struct seq_0_I0tm3o41_tescvodg81{
  NI64 len_0;
  seq_0_Iysn62v1_con0ljxz8* data_0;}
seq_0_I0tm3o41_tescvodg81;
typedef struct openArray_0_Iiie1r_tescvodg81{
  seq_0_Iysn62v1_con0ljxz8* a_0;
  NI64 len_0;}
openArray_0_Iiie1r_tescvodg81;
typedef NU8 Backend_0_dis5o5k5u1;

#define bkCpu_0_dis5o5k5u1 ((NU8)IL64(0))
#define bkTape_0_dis5o5k5u1 ((NU8)IL64(1))
#define bkTally_0_dis5o5k5u1 ((NU8)IL64(2))
typedef struct openArray_0_Ienkiky_tesnzev1h1{
  Backend_0_dis5o5k5u1* a_0;
  NI64 len_0;}
openArray_0_Ienkiky_tesnzev1h1;
typedef struct Complex_0_Ilfacl51_ask5c81m5{
  NF64 re_0;
  NF64 im_0;}
Complex_0_Ilfacl51_ask5c81m5;
typedef struct openArray_0_Ieklce71_tesnzev1h1{
  X60Qt_0_IAarrayAR0AR0AiS64ZS1ZS2ZS1_tesnzev1h1* a_0;
  NI64 len_0;}
openArray_0_Ieklce71_tesnzev1h1;
typedef struct openArray_0_I5qk0ls_tes8nmyke{
  seq_0_Iflf8jf1_con0ljxz8* a_0;
  NI64 len_0;}
openArray_0_I5qk0ls_tes8nmyke;
typedef struct openArray_0_I1c773x1_tesnzev1h1{
  X60Qt_0_IAarrayAR0AiS64ZS1ZS2_tesnzev1h1* a_0;
  NI64 len_0;}
openArray_0_I1c773x1_tesnzev1h1;
typedef struct openArray_0_Ildfebu_tesnzev1h1{
  X60Qt_0_IAarrayAiS64ZS1_ans73xenm* a_0;
  NI64 len_0;}
openArray_0_Ildfebu_tesnzev1h1;
typedef struct X60Qt_0_IAarrayAfS64ZS2_ask5c81m5{
  NF64 a[IL64(2)];}
X60Qt_0_IAarrayAfS64ZS2_ask5c81m5;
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
typedef struct X60Qt_0_IAarrayAiS64ZS2_ans73xenm{
  NI64 a[IL64(2)];}
X60Qt_0_IAarrayAiS64ZS2_ans73xenm;
typedef struct X60Qt_0_IAarrayAboolZS2_tes0qtkz8{
  NB8 a[IL64(2)];}
X60Qt_0_IAarrayAboolZS2_tes0qtkz8;
typedef struct X60Qt_0_IAarraySX43omplexX2e0X2eX49lfacl51S1_tes4tkhti1{
  Complex_0_Ilfacl51_ask5c81m5 a[IL64(1)];}
X60Qt_0_IAarraySX43omplexX2e0X2eX49lfacl51S1_tes4tkhti1;
typedef struct X60Qt_0_IAarrayAR0AfS64ZS2ZS2_tes5qf0171{
  X60Qt_0_IAarrayAfS64ZS2_ask5c81m5 a[IL64(2)];}
X60Qt_0_IAarrayAR0AfS64ZS2ZS2_tes5qf0171;
typedef struct X60Qt_0_IAarrayAR0AiS64ZS2ZS3_tesnzev1h1{
  X60Qt_0_IAarrayAiS64ZS2_ans73xenm a[IL64(3)];}
X60Qt_0_IAarrayAR0AiS64ZS2ZS3_tesnzev1h1;
typedef struct X60Qt_0_IAarraySseqX2e0X2eX49otb7mcS2_cpuy20tdr1{
  seq_0_Iotb7mc_alg6wab0a a[IL64(2)];}
X60Qt_0_IAarraySseqX2e0X2eX49otb7mcS2_cpuy20tdr1;
typedef struct X60Qt_0_IAarrayAR0AiS64ZS2ZS2_tes5qf0171{
  X60Qt_0_IAarrayAiS64ZS2_ans73xenm a[IL64(2)];}
X60Qt_0_IAarrayAR0AiS64ZS2ZS2_tes5qf0171;
typedef struct X60Qt_0_IAarrayAR0AR0AiS64ZS2ZS2ZS1_tesnzev1h1{
  X60Qt_0_IAarrayAR0AiS64ZS2ZS2_tes5qf0171 a[IL64(1)];}
X60Qt_0_IAarrayAR0AR0AiS64ZS2ZS2ZS1_tesnzev1h1;
typedef struct X60Qt_0_IAarrayAiS64ZS1_ans73xenm{
  NI64 a[IL64(1)];}
X60Qt_0_IAarrayAiS64ZS1_ans73xenm;
typedef struct X60Qt_0_IAarrayAR0AiS64ZS1ZS2_tesnzev1h1{
  X60Qt_0_IAarrayAiS64ZS1_ans73xenm a[IL64(2)];}
X60Qt_0_IAarrayAR0AiS64ZS1ZS2_tesnzev1h1;
typedef struct X60Qt_0_IAarrayAR0AR0AiS64ZS1ZS2ZS1_tesnzev1h1{
  X60Qt_0_IAarrayAR0AiS64ZS1ZS2_tesnzev1h1 a[IL64(1)];}
X60Qt_0_IAarrayAR0AR0AiS64ZS1ZS2ZS1_tesnzev1h1;
typedef struct X60Qt_0_IAarrayAR0AR0AR0AiS64ZS1ZS2ZS1ZS1_tesnzev1h1{
  X60Qt_0_IAarrayAR0AR0AiS64ZS1ZS2ZS1_tesnzev1h1 a[IL64(1)];}
X60Qt_0_IAarrayAR0AR0AR0AiS64ZS1ZS2ZS1ZS1_tesnzev1h1;
typedef struct X60Qt_0_IAarrayAR0AR0AR0AR0AiS64ZS1ZS2ZS1ZS1ZS1_tesnzev1h1{
  X60Qt_0_IAarrayAR0AR0AR0AiS64ZS1ZS2ZS1ZS1_tesnzev1h1 a[IL64(1)];}
X60Qt_0_IAarrayAR0AR0AR0AR0AiS64ZS1ZS2ZS1ZS1ZS1_tesnzev1h1;
typedef struct X60Qt_0_IAarrayAiS64ZS5_tes0qtkz8{
  NI64 a[IL64(5)];}
X60Qt_0_IAarrayAiS64ZS5_tes0qtkz8;
typedef struct X60Qt_0_IAarraySseqX2e0X2eX49zimvvd1S2_tes0spfyb{
  seq_0_Izimvvd1_ans73xenm a[IL64(2)];}
X60Qt_0_IAarraySseqX2e0X2eX49zimvvd1S2_tes0spfyb;
typedef struct X60Qt_0_IAarrayAiS64ZS3_ask8eew22{
  NI64 a[IL64(3)];}
X60Qt_0_IAarrayAiS64ZS3_ask8eew22;
typedef struct X60Qt_0_IAarraySseqX2e0X2eX49otb7mcS1_cpuy20tdr1{
  seq_0_Iotb7mc_alg6wab0a a[IL64(1)];}
X60Qt_0_IAarraySseqX2e0X2eX49otb7mcS1_cpuy20tdr1;
typedef struct X60Qt_0_IAarraySseqX2e0X2eX49ysn62v1S2_tescvodg81{
  seq_0_Iysn62v1_con0ljxz8 a[IL64(2)];}
X60Qt_0_IAarraySseqX2e0X2eX49ysn62v1S2_tescvodg81;
typedef struct X60Qt_0_IAarraySX43omplexX2e0X2eX49lfacl51S2_tes4tkhti1{
  Complex_0_Ilfacl51_ask5c81m5 a[IL64(2)];}
X60Qt_0_IAarraySX43omplexX2e0X2eX49lfacl51S2_tes4tkhti1;
typedef struct X60Qt_0_IAarrayAfS64ZS1_ask8eew22{
  NF64 a[IL64(1)];}
X60Qt_0_IAarrayAfS64ZS1_ask8eew22;
typedef struct X60Qt_0_IAarraySX42ackendX2e0X2edis5o5k5u1S2_tesnzev1h1{
  Backend_0_dis5o5k5u1 a[IL64(2)];}
X60Qt_0_IAarraySX42ackendX2e0X2edis5o5k5u1S2_tesnzev1h1;
typedef struct X60Qt_0_IAarrayAR0AiS64ZS2ZS1_tesnzev1h1{
  X60Qt_0_IAarrayAiS64ZS2_ans73xenm a[IL64(1)];}
X60Qt_0_IAarrayAR0AiS64ZS2ZS1_tesnzev1h1;
typedef struct X60Qt_0_IAtupleAarrayAiS64ZS2ZAR6AiS64ZS2_tesnzev1h1{
  X60Qt_0_IAarrayAiS64ZS2_ans73xenm fld_0;
  X60Qt_0_IAarrayAiS64ZS2_ans73xenm fld_1;}
X60Qt_0_IAtupleAarrayAiS64ZS2ZAR6AiS64ZS2_tesnzev1h1;
typedef struct X60Qt_0_IAtupleSseqX2e0X2eX49otb7mcSR6_con0ljxz8{
  seq_0_Iotb7mc_alg6wab0a fld_0;
  seq_0_Iotb7mc_alg6wab0a fld_1;}
X60Qt_0_IAtupleSseqX2e0X2eX49otb7mcSR6_con0ljxz8;
typedef struct X60Qt_0_IAarrayAiS64ZS0_braz3ue8c{
  NI64 a[IL64(0)];}
X60Qt_0_IAarrayAiS64ZS0_braz3ue8c;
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
typedef struct Rtti_0_sysvq0asl{
  NI64 dl_0;
  NU32* dy_0;
  void* mt_0[];}
Rtti_0_sysvq0asl;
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
typedef N_NIMCALL_PTR(void,  X60Qt_0_IAiS64ZSEAnimcallZAfalseZAR17_sysvq0asl)(NI64);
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
seq_0_Idrttvc_tesnzev1h1 atQ_0_Ipk46pt_tesnzev1h1(X60Qt_0_IAarrayAR0AiS64ZS2ZS3_tesnzev1h1 a_23);
static inline openArray_0_Iztnliv_tes5qf0171 toOpenArray_1_Id9c2ui1_tesnzev1h1(seq_0_Idrttvc_tesnzev1h1* s_14);
static inline openArray_0_I1j8mmx1_tesnzev1h1 toOpenArray_0_I6i6on91_tesnzev1h1(X60Qt_0_IAarrayAR0AR0AiS64ZS2ZS2ZS1_tesnzev1h1* x_164);
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_0_Iptbkt3_tesnzev1h1(openArray_0_I1j8mmx1_tesnzev1h1 x_165, Backend_0_dis5o5k5u1 backend_32);
static inline openArray_0_Ippt7jr1_tesnzev1h1 toOpenArray_0_Ipx6t8q1_tesnzev1h1(X60Qt_0_IAarrayAR0AR0AR0AR0AiS64ZS1ZS2ZS1ZS1ZS1_tesnzev1h1* x_167);
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_0_Ibzfyhh_tesnzev1h1(openArray_0_Ippt7jr1_tesnzev1h1 x_168, Backend_0_dis5o5k5u1 backend_34);
static inline seq_0_Izimvvd1_ans73xenm newSeqUninit_0_I02czk9X60Qbody_0_tesnzev1h1(NI64 sizeX60Qb_6);
static inline seq_0_Iysn62v1_con0ljxz8 newSeqUninit_0_IsderpbX60Qbody_0_tesnzev1h1(NI64 sizeX60Qb_8);
static inline seq_0_Ifkkb171_tescvodg81 newSeqUninit_0_IvyeqlxX60Qbody_0_tesnzev1h1(NI64 sizeX60Qb_10);
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_1_Iq77md71_tesnzev1h1(openArray_0_Ijejnmx1_funtz6gny x_178, DType_0_dtyez3dct1 dtype_19, Backend_0_dis5o5k5u1 backend_43);
static inline openArray_0_Ienkiky_tesnzev1h1 toOpenArray_0_I58f9a11_tesnzev1h1(X60Qt_0_IAarraySX42ackendX2e0X2edis5o5k5u1S2_tesnzev1h1* x_183);
static inline openArray_0_Iztnliv_tes5qf0171 toOpenArray_0_Ixop3l2_tesnzev1h1(X60Qt_0_IAarrayAR0AiS64ZS2ZS1_tesnzev1h1* x_185);
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_1_Ibob8s91_tesnzev1h1(openArray_0_Iztnliv_tes5qf0171 x_186, DType_0_dtyez3dct1 dtype_23, Backend_0_dis5o5k5u1 backend_47);
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_2_I1j5w2i_tesnzev1h1(openArray_0_Iztnliv_tes5qf0171 x_189, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* like_3);
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm tensordot_2_Ih7eaxk_tesnzev1h1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_1, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_1, X60Qt_0_IAtupleAarrayAiS64ZS2ZAR6AiS64ZS2_tesnzev1h1* axes_1);
static inline seq_0_Iotb7mc_alg6wab0a newSeqUninit_0_I7whkjh1X60Qbody_0_tesnzev1h1(NI64 sizeX60Qb_14);
static inline NI64 len_6_I43qjln_tesnzev1h1(openArray_0_Ienkiky_tesnzev1h1 a_56);
static inline Backend_0_dis5o5k5u1* getQ_11_Iw52hyo1X60Qbody_0_tesnzev1h1(openArray_0_Ienkiky_tesnzev1h1 xX60Qb_215, NI64 idxX60Qb_1);
ErrorCode_0_sysvq0asl gatherLists_0_Isdfh151_tesnzev1h1(Values_0_val65rcmq1* v_19, openArray_0_I1j8mmx1_tesnzev1h1 x_228, NI64 axis_19);
ErrorCode_0_sysvq0asl gatherLists_0_I93381r_tesnzev1h1(Values_0_val65rcmq1* v_20, openArray_0_Ippt7jr1_tesnzev1h1 x_232, NI64 axis_20);
static inline X60Qt_0_IAarrayAR0AiS64ZS2ZS2_tes5qf0171 default_25_Iix8pzp1_tesnzev1h1(void);
static inline X60Qt_0_IAarrayAR0AiS64ZS2ZS2_tes5qf0171* getQ_11_I77md4xX60Qbody_0_tesnzev1h1(openArray_0_I1j8mmx1_tesnzev1h1 xX60Qb_254, NI64 idxX60Qb_13);
static inline X60Qt_0_IAarrayAR0AR0AR0AiS64ZS1ZS2ZS1ZS1_tesnzev1h1 default_25_Ijmyddm_tesnzev1h1(void);
static inline openArray_0_Ieklce71_tesnzev1h1 toOpenArray_0_Iiji6wa_tesnzev1h1(X60Qt_0_IAarrayAR0AR0AR0AiS64ZS1ZS2ZS1ZS1_tesnzev1h1* x_258);
ErrorCode_0_sysvq0asl gatherLists_0_Ix5sh0a_tesnzev1h1(Values_0_val65rcmq1* v_26, openArray_0_Ieklce71_tesnzev1h1 x_259, NI64 axis_26);
static inline X60Qt_0_IAarrayAR0AR0AR0AiS64ZS1ZS2ZS1ZS1_tesnzev1h1* getQ_11_I0vm7o6X60Qbody_0_tesnzev1h1(openArray_0_Ippt7jr1_tesnzev1h1 xX60Qb_263, NI64 idxX60Qb_15);
static inline X60Qt_0_IAarrayAR0AR0AiS64ZS1ZS2ZS1_tesnzev1h1 default_25_Iwby5ad_tesnzev1h1(void);
static inline NI64 len_6_Iqrempx_tesnzev1h1(openArray_0_Ieklce71_tesnzev1h1 a_68);
static inline openArray_0_I1c773x1_tesnzev1h1 toOpenArray_0_Il2ulsg_tesnzev1h1(X60Qt_0_IAarrayAR0AR0AiS64ZS1ZS2ZS1_tesnzev1h1* x_274);
ErrorCode_0_sysvq0asl gatherLists_0_If3xbl81_tesnzev1h1(Values_0_val65rcmq1* v_29, openArray_0_I1c773x1_tesnzev1h1 x_275, NI64 axis_29);
static inline X60Qt_0_IAarrayAR0AR0AiS64ZS1ZS2ZS1_tesnzev1h1* getQ_11_I69fb2oX60Qbody_0_tesnzev1h1(openArray_0_Ieklce71_tesnzev1h1 xX60Qb_279, NI64 idxX60Qb_23);
static inline X60Qt_0_IAarrayAR0AiS64ZS1ZS2_tesnzev1h1 default_25_Izqgz8e1_tesnzev1h1(void);
static inline NI64 len_6_I5cutpt_tesnzev1h1(openArray_0_I1c773x1_tesnzev1h1 a_73);
static inline openArray_0_Ildfebu_tesnzev1h1 toOpenArray_0_Ip9rugu_tesnzev1h1(X60Qt_0_IAarrayAR0AiS64ZS1ZS2_tesnzev1h1* x_286);
ErrorCode_0_sysvq0asl gatherLists_0_Idx608m1_tesnzev1h1(Values_0_val65rcmq1* v_31, openArray_0_Ildfebu_tesnzev1h1 x_287, NI64 axis_31);
static inline X60Qt_0_IAarrayAR0AiS64ZS1ZS2_tesnzev1h1* getQ_11_Ixms6fzX60Qbody_0_tesnzev1h1(openArray_0_I1c773x1_tesnzev1h1 xX60Qb_289, NI64 idxX60Qb_28);
static inline X60Qt_0_IAarrayAiS64ZS1_ans73xenm default_25_Ij29ruu1_tesnzev1h1(void);
static inline NI64 len_6_Izitni3_tesnzev1h1(openArray_0_Ildfebu_tesnzev1h1 a_76);
static inline X60Qt_0_IAarrayAiS64ZS1_ans73xenm* getQ_11_Idgmv4fX60Qbody_0_tesnzev1h1(openArray_0_Ildfebu_tesnzev1h1 xX60Qb_292, NI64 idxX60Qb_29);
void eQdestroy_1_Ij6luuh1_tesnzev1h1(seq_0_Idrttvc_tesnzev1h1 s_102);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm dest_0);
void eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesnzev1h1(X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* dest_0);
X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesnzev1h1(X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* src_0);
void eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0);
X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* src_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8 dest_0);
static inline openArray_0_I8jqt5c1_ask5c81m5 toOpenArray_0_I4t9o4d_ask5c81m5(X60Qt_0_IAarrayAfS64ZS2_ask5c81m5* x_17);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_0_I3vc22c1_ask8eew22(openArray_0_I8jqt5c1_ask5c81m5 x_8, Backend_0_dis5o5k5u1 backend_2);
extern __thread X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* exc_0_sysvq0asl;
extern string_0_sysvq0asl dollarQ_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_39);
extern NB8 eqQ_21_sysvq0asl(string_0_sysvq0asl a_68, string_0_sysvq0asl b_18);
extern N_NOINLINE void __attribute__((noreturn)) failedAssertImpl_0_assy765wm(string_0_sysvq0asl msg_1);
extern void nimStrDestroy(string_0_sysvq0asl s_49);
extern DType_0_dtyez3dct1 dtype_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_1);
extern Backend_0_dis5o5k5u1 backend_1_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_0);
extern seq_0_Izimvvd1_ans73xenm atQ_0_Iob1gro_ask8eew22(X60Qt_0_IAarrayAfS64ZS2_ask5c81m5 a_23);
static inline openArray_0_I8jqt5c1_ask5c81m5 toOpenArray_1_I4quhor1_ask8eew22(seq_0_Izimvvd1_ans73xenm* s_3);
extern void eQdestroy_1_Ittbaxj1_ans73xenm(seq_0_Izimvvd1_ans73xenm s_40);
static inline openArray_0_Ij9i6zj_alg6wab0a toOpenArray_0_Iatvttu1_logcha8zn1(X60Qt_0_IAarrayAiS64ZS2_ans73xenm* x_13);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_0_Ib5h0g11_ask8eew22(openArray_0_Ij9i6zj_alg6wab0a x_11, Backend_0_dis5o5k5u1 backend_4);
static inline openArray_0_Ijejnmx1_funtz6gny toOpenArray_0_Ivuqig1_tes0qtkz8(X60Qt_0_IAarrayAboolZS2_tes0qtkz8* x_19);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_0_I7qwem5_tesbhq5v41(openArray_0_Ijejnmx1_funtz6gny x_21, Backend_0_dis5o5k5u1 backend_10);
extern Complex_0_Ilfacl51_ask5c81m5 X27Qj_0_comvc20t91(string_0_sysvq0asl digits_0);
extern Complex_0_Ilfacl51_ask5c81m5 plusQ_4_comvc20t91(NI64 a_4, Complex_0_Ilfacl51_ask5c81m5 b_4);
static inline openArray_0_Is9op9a_funtz6gny toOpenArray_0_Ie3bg181_tesj9bdp71(X60Qt_0_IAarraySX43omplexX2e0X2eX49lfacl51S1_tes4tkhti1* x_37);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_0_Ivlqqub1_tes4tkhti1(openArray_0_Is9op9a_funtz6gny x_12, Backend_0_dis5o5k5u1 backend_7);
extern seq_0_Is8b1t31_funtz6gny atQ_0_I4t19hl_tes4tkhti1(X60Qt_0_IAarraySX43omplexX2e0X2eX49lfacl51S1_tes4tkhti1 a_22);
static inline openArray_0_Is9op9a_funtz6gny toOpenArray_1_Ihgf2js1_tes4tkhti1(seq_0_Is8b1t31_funtz6gny* s_6);
extern void eQdestroy_1_Iz9m6jv1_funtz6gny(seq_0_Is8b1t31_funtz6gny s_134);
static inline openArray_0_If5caa5_tes5qf0171 toOpenArray_0_Iy5w4a8_tes5qf0171(X60Qt_0_IAarrayAR0AfS64ZS2ZS2_tes5qf0171* x_27);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_0_I72g21y_tes5qf0171(openArray_0_If5caa5_tes5qf0171 x_28, Backend_0_dis5o5k5u1 backend_15);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_0_Ik29vhn1_tes5qf0171(openArray_0_Iztnliv_tes5qf0171 x_32, Backend_0_dis5o5k5u1 backend_17);
extern seq_0_Iotb7mc_alg6wab0a atQ_0_Igs0bam1_ans73xenm(X60Qt_0_IAarrayAiS64ZS2_ans73xenm a_21);
static inline openArray_0_Iley2vg1_bufycwoyy1 toOpenArray_0_Ivnrske_cpuy20tdr1(X60Qt_0_IAarraySseqX2e0X2eX49otb7mcS2_cpuy20tdr1* x_206);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_0_Id7u7yw_tes0spfyb(openArray_0_Iley2vg1_bufycwoyy1 x_21, Backend_0_dis5o5k5u1 backend_17);
extern void eQdestroy_1_Iez2nr5_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_7);
extern seq_0_Iotb7mc_alg6wab0a shape_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_2);
extern seq_0_Iotb7mc_alg6wab0a atQ_0_Ir0mnj3_teskd4h1p1(X60Qt_0_IAarrayAiS64ZS5_tes0qtkz8 a_39);
extern NB8 eqQ_25_Iobtno91_con0ljxz8(seq_0_Iotb7mc_alg6wab0a x_44, seq_0_Iotb7mc_alg6wab0a y_14);
extern void eQdestroy_1_I9kz6lg1_tescvodg81(seq_0_Ifkkb171_tescvodg81 s_143);
extern void eQdestroy_1_Il9fjhi1_con0ljxz8(seq_0_Iysn62v1_con0ljxz8 s_165);
extern seq_0_Iotb7mc_alg6wab0a atQ_0_Iq62prd_ans73xenm(X60Qt_0_IAarrayAiS64ZS1_ans73xenm a_18);
static inline openArray_0_Iley2vg1_bufycwoyy1 toOpenArray_1_Ip9ec59_con0ljxz8(seq_0_Iysn62v1_con0ljxz8* s_68);
static inline openArray_0_Imsb8mf_tescvodg81 toOpenArray_1_Ib86liu1_tescvodg81(seq_0_Ifkkb171_tescvodg81* s_32);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_0_Ivzxskc1_tescvodg81(openArray_0_Imsb8mf_tescvodg81 x_25, Backend_0_dis5o5k5u1 backend_24);
extern seq_0_Izimvvd1_ans73xenm eQdup_1_Imfj8kj_ans73xenm(seq_0_Izimvvd1_ans73xenm a_32);
extern seq_0_Iylyr1x_funtz6gny atQ_0_Itc463g_tes0spfyb(X60Qt_0_IAarraySseqX2e0X2eX49zimvvd1S2_tes0spfyb a_17);
static inline void eQwasMoved_1_Iu8y1ro1_ans73xenm(seq_0_Izimvvd1_ans73xenm* s_41);
static inline openArray_0_I3jo71a1_priyr5l701 toOpenArray_1_Imvtbm91_priyr5l701(seq_0_Iylyr1x_funtz6gny* s_31);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_0_Ivxs1if_tes7afvkn1(openArray_0_I3jo71a1_priyr5l701 x_10, Backend_0_dis5o5k5u1 backend_5);
extern void eQdestroy_1_I6atjoi1_funtz6gny(seq_0_Iylyr1x_funtz6gny s_141);
extern seq_0_Iotb7mc_alg6wab0a atQ_0_Icox7x61_ask8eew22(X60Qt_0_IAarrayAiS64ZS3_ask8eew22 a_18);
static inline void eQwasMoved_1_Ia0kll01_alg6wab0a(seq_0_Iotb7mc_alg6wab0a* s_8);
extern seq_0_Iysn62v1_con0ljxz8 atQ_0_Ivk17uy_tes0spfyb(X60Qt_0_IAarraySseqX2e0X2eX49otb7mcS2_cpuy20tdr1 a_14);
extern seq_0_Iysn62v1_con0ljxz8 atQ_0_Ihv6i64_tes0spfyb(X60Qt_0_IAarraySseqX2e0X2eX49otb7mcS1_cpuy20tdr1 a_27);
static inline void eQwasMoved_1_I56ilcm1_con0ljxz8(seq_0_Iysn62v1_con0ljxz8* s_166);
extern seq_0_I0tm3o41_tescvodg81 atQ_0_I10d1j3_tescvodg81(X60Qt_0_IAarraySseqX2e0X2eX49ysn62v1S2_tescvodg81 a_28);
static inline openArray_0_Iiie1r_tescvodg81 toOpenArray_1_Iv6iyb3_tescvodg81(seq_0_I0tm3o41_tescvodg81* s_23);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_0_Iv1n2ed_tescvodg81(openArray_0_Iiie1r_tescvodg81 x_27, Backend_0_dis5o5k5u1 backend_26);
extern void eQdestroy_1_I0kwi811_tescvodg81(seq_0_I0tm3o41_tescvodg81 s_125);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_1_Ie0g99i1_tes0spfyb(openArray_0_Ij9i6zj_alg6wab0a x_14, DType_0_dtyez3dct1 dtype_8, Backend_0_dis5o5k5u1 backend_12);
extern seq_0_Is8b1t31_funtz6gny atQ_0_Iw25qdl_tes4tkhti1(X60Qt_0_IAarraySX43omplexX2e0X2eX49lfacl51S2_tes4tkhti1 a_23);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_1_It0isf9_tesl4xepe(openArray_0_Is9op9a_funtz6gny x_26, DType_0_dtyez3dct1 dtype_9, Backend_0_dis5o5k5u1 backend_17);
static inline openArray_0_I8jqt5c1_ask5c81m5 toOpenArray_0_I2clu8h1_tesj9bdp71(X60Qt_0_IAarrayAfS64ZS1_ask8eew22* x_30);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_1_Iun5roa1_tes0spfyb(openArray_0_I8jqt5c1_ask5c81m5 x_18, DType_0_dtyez3dct1 dtype_11, Backend_0_dis5o5k5u1 backend_16);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_1_Igrp6m5_tes0spfyb(openArray_0_Iley2vg1_bufycwoyy1 x_10, DType_0_dtyez3dct1 dtype_4, Backend_0_dis5o5k5u1 backend_8);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_3_funtz6gny(NF64 x_51, Backend_0_dis5o5k5u1 backend_5);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_6_funtz6gny(NI64 x_54, Backend_0_dis5o5k5u1 backend_7);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_9_funtz6gny(NB8 x_57, Backend_0_dis5o5k5u1 backend_9);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_7_funtz6gny(NI64 x_55, DType_0_dtyez3dct1 dtype_4, Backend_0_dis5o5k5u1 backend_8);
static inline openArray_0_Ij9i6zj_alg6wab0a toOpenArray_0_I55vxv1_elef3abwb1(X60Qt_0_IAarrayAiS64ZS1_ans73xenm* x_27);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm zeros_0_funtz6gny(openArray_0_Ij9i6zj_alg6wab0a shape_0, Backend_0_dis5o5k5u1 backend_14);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm zeros_3_funtz6gny(NI64 n_0, Backend_0_dis5o5k5u1 backend_16);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm zeros_1_funtz6gny(openArray_0_Ij9i6zj_alg6wab0a shape_1, DType_0_dtyez3dct1 dtype_9, Backend_0_dis5o5k5u1 backend_15);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm ones_0_funtz6gny(openArray_0_Ij9i6zj_alg6wab0a shape_3, Backend_0_dis5o5k5u1 backend_18);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm ones_1_funtz6gny(openArray_0_Ij9i6zj_alg6wab0a shape_4, DType_0_dtyez3dct1 dtype_11, Backend_0_dis5o5k5u1 backend_19);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm ones_3_funtz6gny(NI64 n_3, Backend_0_dis5o5k5u1 backend_20);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm empty_0_funtz6gny(openArray_0_Ij9i6zj_alg6wab0a shape_6, Backend_0_dis5o5k5u1 backend_22);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm full_3_funtz6gny(openArray_0_Ij9i6zj_alg6wab0a shape_12, NI64 fillValue_3, Backend_0_dis5o5k5u1 backend_28);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm full_4_funtz6gny(openArray_0_Ij9i6zj_alg6wab0a shape_13, NI64 fillValue_4, DType_0_dtyez3dct1 dtype_16, Backend_0_dis5o5k5u1 backend_29);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm full_1_funtz6gny(openArray_0_Ij9i6zj_alg6wab0a shape_10, NF64 fillValue_1, DType_0_dtyez3dct1 dtype_15, Backend_0_dis5o5k5u1 backend_27);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm full_9_funtz6gny(openArray_0_Ij9i6zj_alg6wab0a shape_18, NB8 fillValue_9, Backend_0_dis5o5k5u1 backend_32);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm arange_3_funtz6gny(NI64 stop_4, Backend_0_dis5o5k5u1 backend_37);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm arange_4_funtz6gny(NI64 stop_5, DType_0_dtyez3dct1 dtype_21, Backend_0_dis5o5k5u1 backend_38);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm arange_0_funtz6gny(NI64 start_3, NI64 stop_1, NI64 step_3, Backend_0_dis5o5k5u1 backend_35);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm arange_9_funtz6gny(NF64 stop_11, Backend_0_dis5o5k5u1 backend_42);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_2_I1fyjng_ask5c81m5(openArray_0_I8jqt5c1_ask5c81m5 x_18, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* like_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_8_funtz6gny(NI64 x_56, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* like_2);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_5_funtz6gny(NF64 x_53, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* like_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_11_funtz6gny(NB8 x_59, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* like_3);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_20_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_70, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* like_5);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm zeros_2_funtz6gny(openArray_0_Ij9i6zj_alg6wab0a shape_2, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* like_6);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm zeros_5_funtz6gny(NI64 n_2, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* like_7);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm ones_2_funtz6gny(openArray_0_Ij9i6zj_alg6wab0a shape_5, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* like_8);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm ones_5_funtz6gny(NI64 n_5, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* like_9);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm empty_2_funtz6gny(openArray_0_Ij9i6zj_alg6wab0a shape_8, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* like_10);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm full_5_funtz6gny(openArray_0_Ij9i6zj_alg6wab0a shape_14, NI64 fillValue_5, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* like_13);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm full_2_funtz6gny(openArray_0_Ij9i6zj_alg6wab0a shape_11, NF64 fillValue_2, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* like_12);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm arange_5_funtz6gny(NI64 stop_6, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* like_17);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm arange_2_funtz6gny(NI64 start_5, NI64 stop_3, NI64 step_5, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* like_16);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm arange_8_funtz6gny(NF64 start_9, NF64 stop_10, NF64 step_9, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* like_18);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm linspace_2_funtz6gny(NF64 start_13, NF64 stop_17, NI64 num_3, NB8 endpoint_3, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* like_20);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm eye_2_funtz6gny(NI64 nRows_3, NI64 nCols_3, NI64 k_3, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* like_21);
extern NB8 sharesMemory_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_20, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* b_9);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm reshape_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_23, openArray_0_Ij9i6zj_alg6wab0a shape_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm reshape_3_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_26, openArray_0_Ij9i6zj_alg6wab0a shape_4, NB8 copy_2);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm permuteDims_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_27, openArray_0_Ij9i6zj_alg6wab0a axes_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm broadcastTo_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_31, openArray_0_Ij9i6zj_alg6wab0a shape_5);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm sum_2_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_111, openArray_0_Ij9i6zj_alg6wab0a axis_9, NB8 keepdims_3);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm sum_5_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_114, openArray_0_Ij9i6zj_alg6wab0a axis_11, DType_0_dtyez3dct1 dtype_32, NB8 keepdims_6);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm prod_2_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_117, openArray_0_Ij9i6zj_alg6wab0a axis_13, NB8 keepdims_9);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm max_2_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_123, openArray_0_Ij9i6zj_alg6wab0a axis_17, NB8 keepdims_15);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm min_2_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_126, openArray_0_Ij9i6zj_alg6wab0a axis_19, NB8 keepdims_18);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm any_2_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_129, openArray_0_Ij9i6zj_alg6wab0a axis_21, NB8 keepdims_21);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm all_2_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_132, openArray_0_Ij9i6zj_alg6wab0a axis_23, NB8 keepdims_24);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm mean_2_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_137, openArray_0_Ij9i6zj_alg6wab0a axis_25, NB8 keepdims_28);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm variance_2_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_141, openArray_0_Ij9i6zj_alg6wab0a axis_27, NF64 correction_3, NB8 keepdims_32);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm std_2_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_144, openArray_0_Ij9i6zj_alg6wab0a axis_29, NF64 correction_6, NB8 keepdims_35);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm countNonzero_2_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_147, openArray_0_Ij9i6zj_alg6wab0a axis_31, NB8 keepdims_38);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm flip_2_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_100, openArray_0_Ij9i6zj_alg6wab0a axis_4);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm moveaxis_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_101, openArray_0_Ij9i6zj_alg6wab0a source_0, openArray_0_Ij9i6zj_alg6wab0a destination_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm roll_2_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_105, openArray_0_Ij9i6zj_alg6wab0a shift_2, openArray_0_Ij9i6zj_alg6wab0a axis_6);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm roll_3_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_106, NI64 shift_3, openArray_0_Ij9i6zj_alg6wab0a axis_7);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm tile_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_162, openArray_0_Ij9i6zj_alg6wab0a repetitions_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm take_1_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_166, openArray_0_Ij9i6zj_alg6wab0a indices_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm take_2_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_167, openArray_0_Ij9i6zj_alg6wab0a indices_2, NI64 axis_45);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm tensordot_1_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_36, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_36, X60Qt_0_IAtupleSseqX2e0X2eX49otb7mcSR6_con0ljxz8* axes_6);
static inline openArray_0_Ij9i6zj_alg6wab0a toOpenArray_0_I00u0s71_braz3ue8c(X60Qt_0_IAarrayAiS64ZS0_braz3ue8c* x_12);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm reshape_1_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_24, seq_0_Iotb7mc_alg6wab0a shape_2);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8 randomState_0_ranycqv8i(NI64 seed_2);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm rand_3_ranycqv8i(X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* rng_19, openArray_0_Ij9i6zj_alg6wab0a shape_1, Backend_0_dis5o5k5u1 backend_4);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm normal_1_ranycqv8i(X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* rng_31, NF64 loc_1, NF64 scale_1, openArray_0_Ij9i6zj_alg6wab0a size_6, Backend_0_dis5o5k5u1 backend_12);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm randint_3_ranycqv8i(X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* rng_40, NI64 low_8, NI64 high_8, openArray_0_Ij9i6zj_alg6wab0a size_12, DType_0_dtyez3dct1 dtype_3, Backend_0_dis5o5k5u1 backend_17);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm randint_2_ranycqv8i(X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* rng_39, NI64 low_7, NI64 high_7, openArray_0_Ij9i6zj_alg6wab0a size_11, Backend_0_dis5o5k5u1 backend_16);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm choice_2_ranycqv8i(X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* rng_52, NI64 a_2, openArray_0_Ij9i6zj_alg6wab0a size_17, NB8 replace_3, Backend_0_dis5o5k5u1 backend_24);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm choice_8_ranycqv8i(X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* rng_58, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_6, openArray_0_Ij9i6zj_alg6wab0a size_21, NB8 replace_9);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm choice_9_ranycqv8i(X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* rng_59, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_7, openArray_0_Ij9i6zj_alg6wab0a size_22, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* p_9, NB8 replace_10);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm uniform_1_ranycqv8i(X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* rng_21, NF64 low_1, NF64 high_1, openArray_0_Ij9i6zj_alg6wab0a size_2, Backend_0_dis5o5k5u1 backend_5);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm randomSample_1_ranycqv8i(X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* rng_14, openArray_0_Ij9i6zj_alg6wab0a size_0, Backend_0_dis5o5k5u1 backend_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm standardNormal_1_ranycqv8i(X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* rng_24, openArray_0_Ij9i6zj_alg6wab0a size_4, Backend_0_dis5o5k5u1 backend_7);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm exponential_2_ranycqv8i(X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* rng_34, NF64 scale_4, openArray_0_Ij9i6zj_alg6wab0a size_8, Backend_0_dis5o5k5u1 backend_14);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8 randomState_2_ranycqv8i(openArray_0_Ij9i6zj_alg6wab0a seed_4);
static inline openArray_0_Ij9i6zj_alg6wab0a toOpenArray_1_I0f1kd4_ans73xenm(seq_0_Iotb7mc_alg6wab0a* s_13);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm rand_1_ranycqv8i(X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* rng_17, NI64 n_0, Backend_0_dis5o5k5u1 backend_2);
extern void* alloc_1_sysvq0asl(NI64 size_32);
extern LongString_0_sysvq0asl const strlit_0_I17883998204239970631_alg6wab0a;
extern X60Qt_0_IAiS64ZSEAnimcallZAfalseZAR17_sysvq0asl oomHandler_0_sysvq0asl;
extern DType_0_dtyez3dct1 heldByLists_1_funtz6gny(void);
extern DType_0_dtyez3dct1 fitted_0_defnmf4di(DType_0_dtyez3dct1 d_1, Backend_0_dis5o5k5u1 b_1);
extern Values_0_val65rcmq1 noNumbersYet_0_funtz6gny(DType_0_dtyez3dct1 dtype_0);
extern void eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1(Values_0_val65rcmq1* dest_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm arrayOfGathered_0_funtz6gny(Values_0_val65rcmq1* v_5, Backend_0_dis5o5k5u1 backend_1);
static inline NB8 arcDec_0_sysvq0asl(NI64* memLoc_1);
extern void eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1(Array_Obj_0_dis5o5k5u1 dest_0);
extern void deallocFixed_0_sysvq0asl(void* p_30);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm arrayOfLists_0_Ir9dwtp_tesbhq5v41(openArray_0_Ijejnmx1_funtz6gny x_34, DType_0_dtyez3dct1 dtype_10, Backend_0_dis5o5k5u1 backend_12);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm arrayOfLists_0_I8kqfti_tes5qf0171(openArray_0_Iztnliv_tes5qf0171 x_47, DType_0_dtyez3dct1 dtype_9, Backend_0_dis5o5k5u1 backend_24);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm contracted_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_34, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_34, openArray_0_Ij9i6zj_alg6wab0a axes1_0, openArray_0_Ij9i6zj_alg6wab0a axes2_0);
static inline NI64 len_3_I12oavy1_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_15);
static inline void add_0_I8fahwb_ask5c81m5(seq_0_Iotb7mc_alg6wab0a* s_18, NI64 elem_1);
static inline openArray_0_Iztnliv_tes5qf0171 toOpenArray_0_I20q3ms_tes5qf0171(X60Qt_0_IAarrayAR0AiS64ZS2ZS2_tes5qf0171* x_31);
extern ErrorCode_0_sysvq0asl gatherLists_0_Iuioi1u1_tes5qf0171(Values_0_val65rcmq1* v_9, openArray_0_Iztnliv_tes5qf0171 x_59, NI64 axis_8);
static inline NI64* getQ_8_Ii9b88k_ans73xenm(seq_0_Iotb7mc_alg6wab0a* s_9, NI64 i_5);
extern ErrorCode_0_sysvq0asl notARectangle_0_funtz6gny(NI64 row_0, NI64 length_0, NI64 first_0);
extern ErrorCode_0_sysvq0asl gatherLists_0_I6neukk_ask8eew22(Values_0_val65rcmq1* v_6, openArray_0_Ij9i6zj_alg6wab0a x_19, NI64 axis_3);
extern void dealloc_1_sysvq0asl(void* p_28);
static inline void seqFenceExit_0_sysvq0asl(NB8 fenced_0);
static inline void arcInc_0_sysvq0asl(NI64* memLoc_0);
extern void eQdestroyQ_SX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_ranycqv8i(RandomState_Obj_0_ranycqv8i* dest_0);
extern N_NOINLINE void X60Qini_0_sysvq0asl(void);
extern N_NOINLINE void X60Qini_0_syn1lfpjv(void);
extern N_NOINLINE void X60Qini_0_vfsc9jn7(void);
extern N_NOINLINE void X60Qini_0_nifrvbbuv(void);
extern N_NOINLINE void X60Qini_0_nim09iemr(void);
extern string_0_sysvq0asl ampQ_3_sysvq0asl(string_0_sysvq0asl a_72, string_0_sysvq0asl b_22);
extern void __attribute__((noreturn)) quit_2_syn1lfpjv(string_0_sysvq0asl msg_1);
extern void write_0_syn1lfpjv(X60Qt_0_IArefSX46ileX4fbjX2e0X2esyn1lfpjv_fil5gtkhy* f_6, string_0_sysvq0asl s_0);
extern X60Qt_0_IArefSX46ileX4fbjX2e0X2esyn1lfpjv_fil5gtkhy* stdout_0_syn1lfpjv;
extern void write_7_syn1lfpjv(X60Qt_0_IArefSX46ileX4fbjX2e0X2esyn1lfpjv_fil5gtkhy* f_13, NC8 c_0);
extern NI64 allocatedSize_0_sysvq0asl(void* p_29);
static inline NI64 recalcCap_0_sysvq0asl(NI64 oldCap_0, NI64 addedElements_0);
extern void* realloc_1_sysvq0asl(void* p_27, NI64 size_34);
extern N_NOINLINE void __attribute__((noreturn)) panic_0_sysvq0asl(string_0_sysvq0asl s_81);
extern LongString_0_sysvq0asl const strlit_0_I12772532834582577562_ans73xenm;
extern LongString_0_sysvq0asl const strlit_0_I7548690297617547839_ans73xenm;
LongString_0_sysvq0asl const strlit_0_I11639632757334463432_tesnzev1h1 = {
  .fullLen_0 = IL64(10), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "[1.0, 2.0]"}
;
LongString_0_sysvq0asl const strlit_0_I12274013308240029748_tesnzev1h1 = {
  .fullLen_0 = IL64(13), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "[true, false]"}
;
LongString_0_sysvq0asl const strlit_0_I6725826079388059361_tesnzev1h1 = {
  .fullLen_0 = IL64(24), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "[[1.0, 2.0], [3.0, 4.0]]"}
;
LongString_0_sysvq0asl const strlit_0_I16529744955676684074_tesnzev1h1 = {
  .fullLen_0 = IL64(24), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "[[1, 2], [3, 4], [5, 6]]"}
;
LongString_0_sysvq0asl const strlit_0_I3372550754535124493_tesnzev1h1 = {
  .fullLen_0 = IL64(16), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "[[1, 2], [3, 4]]"}
;
LongString_0_sysvq0asl const strlit_0_I17126335413057716105_tesnzev1h1 = {
  .fullLen_0 = IL64(18), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "[[[1, 2], [3, 4]]]"}
;
LongString_0_sysvq0asl const strlit_0_I3538071449412004792_tesnzev1h1 = {
  .fullLen_0 = IL64(13), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "[false, true]"}
;
LongString_0_sysvq0asl const strlit_0_I11842017739534455190_tesnzev1h1 = {
  .fullLen_0 = IL64(10), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "[1.0, 0.0]"}
;
LongString_0_sysvq0asl const strlit_0_I2946361157156566810_tesnzev1h1 = {
  .fullLen_0 = IL64(12), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "[[1.0, 2.0]]"}
;
LongString_0_sysvq0asl const strlit_0_I45570820048121605_tesnzev1h1 = {
  .fullLen_0 = IL64(10), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "[0.0, 0.0]"}
;
LongString_0_sysvq0asl const strlit_0_I15893279347916475705_tesnzev1h1 = {
  .fullLen_0 = IL64(12), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "[[0.0, 0.0]]"}
;
LongString_0_sysvq0asl const strlit_0_I2749894370198401007_tesnzev1h1 = {
  .fullLen_0 = IL64(10), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "[1.0, 1.0]"}
;
LongString_0_sysvq0asl const strlit_0_I13923208942636768591_tesnzev1h1 = {
  .fullLen_0 = IL64(10), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "[7.0, 7.0]"}
;
LongString_0_sysvq0asl const strlit_0_I14034432591181847455_tesnzev1h1 = {
  .fullLen_0 = IL64(10), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "[0.5, 0.5]"}
;
LongString_0_sysvq0asl const strlit_0_I12185060786888887777_tesnzev1h1 = {
  .fullLen_0 = IL64(12), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "[true, true]"}
;
LongString_0_sysvq0asl const strlit_0_I14146458649739999792_tesnzev1h1 = {
  .fullLen_0 = IL64(9), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "[0, 1, 2]"}
;
LongString_0_sysvq0asl const strlit_0_I1221787446034569482_tesnzev1h1 = {
  .fullLen_0 = IL64(15), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "[0.0, 1.0, 2.0]"}
;
LongString_0_sysvq0asl const strlit_0_I9137896499523766612_tesnzev1h1 = {
  .fullLen_0 = IL64(10), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "[0.0, 1.0]"}
;
LongString_0_sysvq0asl const strlit_0_I42751672233956276_tesnzev1h1 = {
  .fullLen_0 = IL64(10), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "[0.0, 0.5]"}
;
LongString_0_sysvq0asl const strlit_0_I17453986768416375021_tesnzev1h1 = {
  .fullLen_0 = IL64(15), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "[0.0, 0.5, 1.0]"}
;
LongString_0_sysvq0asl const strlit_0_I818863794540281327_tesnzev1h1 = {
  .fullLen_0 = IL64(24), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "[[1.0, 0.0], [0.0, 1.0]]"}
;
LongString_0_sysvq0asl const strlit_0_I10387054780740051198_tesnzev1h1 = {
  .fullLen_0 = IL64(12), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "[[0.0, 1.0]]"}
;
LongString_0_sysvq0asl const strlit_0_I10294363118073666614_tesnzev1h1 = {
  .fullLen_0 = IL64(22), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "[[0, 1, 2], [3, 4, 5]]"}
;
LongString_0_sysvq0asl const strlit_0_I4440431007433507322_tesnzev1h1 = {
  .fullLen_0 = IL64(24), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "[[0, 1], [2, 3], [4, 5]]"}
;
LongString_0_sysvq0asl const strlit_0_I13711131644936745404_tesnzev1h1 = {
  .fullLen_0 = IL64(24), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "[[0, 3], [1, 4], [2, 5]]"}
;
LongString_0_sysvq0asl const strlit_0_I7522528154106182589_tesnzev1h1 = {
  .fullLen_0 = IL64(16), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "[[0, 1], [0, 1]]"}
;
LongString_0_sysvq0asl const strlit_0_I11158318158989277526_tesnzev1h1 = {
  .fullLen_0 = IL64(9), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "[3, 5, 7]"}
;
LongString_0_sysvq0asl const strlit_0_I6009855955257994966_tesnzev1h1 = {
  .fullLen_0 = IL64(11), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "[[3, 5, 7]]"}
;
LongString_0_sysvq0asl const strlit_0_I720893178954421244_tesnzev1h1 = {
  .fullLen_0 = IL64(12), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "[[0, 4, 10]]"}
;
LongString_0_sysvq0asl const strlit_0_I6375498983059904436_tesnzev1h1 = {
  .fullLen_0 = IL64(10), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "[[2], [5]]"}
;
LongString_0_sysvq0asl const strlit_0_I2290755821980372164_tesnzev1h1 = {
  .fullLen_0 = IL64(10), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "[[0], [3]]"}
;
LongString_0_sysvq0asl const strlit_0_I1984305621023309537_tesnzev1h1 = {
  .fullLen_0 = IL64(20), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "[[true, true, true]]"}
;
LongString_0_sysvq0asl const strlit_0_I2905866635378895888_tesnzev1h1 = {
  .fullLen_0 = IL64(21), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "[[false, true, true]]"}
;
LongString_0_sysvq0asl const strlit_0_I8912717551674007056_tesnzev1h1 = {
  .fullLen_0 = IL64(14), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "[[1.0], [4.0]]"}
;
LongString_0_sysvq0asl const strlit_0_I15374041290653414614_tesnzev1h1 = {
  .fullLen_0 = IL64(18), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "[2.25, 2.25, 2.25]"}
;
LongString_0_sysvq0asl const strlit_0_I16739085766538324633_tesnzev1h1 = {
  .fullLen_0 = IL64(17), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "[[1.5, 1.5, 1.5]]"}
;
LongString_0_sysvq0asl const strlit_0_I7485941955576575098_tesnzev1h1 = {
  .fullLen_0 = IL64(10), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "[[2], [3]]"}
;
LongString_0_sysvq0asl const strlit_0_I2232092489449912436_tesnzev1h1 = {
  .fullLen_0 = IL64(22), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "[[5, 4, 3], [2, 1, 0]]"}
;
LongString_0_sysvq0asl const strlit_0_I12619921251056024408_tesnzev1h1 = {
  .fullLen_0 = IL64(22), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "[[5, 3, 4], [2, 0, 1]]"}
;
LongString_0_sysvq0asl const strlit_0_I13413182433522338143_tesnzev1h1 = {
  .fullLen_0 = IL64(16), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "[[2, 0], [5, 3]]"}
;
LongString_0_sysvq0asl const strlit_0_I4462912984739675914_tesnzev1h1 = {
  .fullLen_0 = IL64(18), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "test_first_lines: "}
;
LongString_0_sysvq0asl const strlit_0_I6021489820177190766_tesnzev1h1 = {
  .fullLen_0 = IL64(15), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "first lines: ok"}
;
NB8 X60QiniGuard_0_tesnzev1h1;
ErrorCode_0_sysvq0asl lists_0_tesnzev1h1(void){
  {
    X60Qt_0_IAarrayAfS64ZS2_ask5c81m5 X60QconstRefTemp_0 = (X60Qt_0_IAarrayAfS64ZS2_ask5c81m5){
      .a = {
        1.0, 2.0}}
    ;
    openArray_0_I8jqt5c1_ask5c81m5 X60Qx_0 = toOpenArray_0_I4t9o4d_ask5c81m5((&X60QconstRefTemp_0));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm x_4 = asarray_0_I3vc22c1_ask8eew22(X60Qx_0, IL64(0));
    if  (x_4.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_0 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_4);
      exc_0_sysvq0asl = X60QexitExc_0;
      return x_4.fld_0;}
    ;
    string_0_sysvq0asl X60Qx_1 = dollarQ_0_bachjlq201(x_4.fld_1);
    NB8 X60Qx_2 = eqQ_21_sysvq0asl(X60Qx_1, (string_0_sysvq0asl){
      .bytes_0 = 3611935486596176894ull, .more_0 = (&strlit_0_I11639632757334463432_tesnzev1h1)}
    );
    if  ((!X60Qx_2)) {
      {
        string_0_sysvq0asl X60Qx_3 = dollarQ_0_bachjlq201(x_4.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_3);
        nimStrDestroy(X60Qx_3);}}
    ;
    DType_0_dtyez3dct1 X60Qx_4 = dtype_0_bachjlq201(x_4.fld_1);
    if  ((!(X60Qx_4 == IL64(10)))) {
      {
        string_0_sysvq0asl X60Qx_5 = dollarQ_0_bachjlq201(x_4.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_5);
        nimStrDestroy(X60Qx_5);}}
    ;
    Backend_0_dis5o5k5u1 X60Qx_6 = backend_1_bachjlq201(x_4.fld_1);
    if  ((!(X60Qx_6 == IL64(0)))) {
      {
        string_0_sysvq0asl X60Qx_7 = dollarQ_0_bachjlq201(x_4.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_7);
        nimStrDestroy(X60Qx_7);}}
    ;
    nimStrDestroy(X60Qx_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_4);}
  {
    seq_0_Izimvvd1_ans73xenm X60Qx_8 = atQ_0_Iob1gro_ask8eew22((X60Qt_0_IAarrayAfS64ZS2_ask5c81m5){
      .a = {
        1.0, 2.0}}
    );
    openArray_0_I8jqt5c1_ask5c81m5 X60Qx_9 = toOpenArray_1_I4quhor1_ask8eew22((&X60Qx_8));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm x_5 = asarray_0_I3vc22c1_ask8eew22(X60Qx_9, IL64(0));
    if  (x_5.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_1 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_5);
      eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_8);
      exc_0_sysvq0asl = X60QexitExc_1;
      return x_5.fld_0;}
    ;
    string_0_sysvq0asl X60Qx_10 = dollarQ_0_bachjlq201(x_5.fld_1);
    NB8 X60Qx_11 = eqQ_21_sysvq0asl(X60Qx_10, (string_0_sysvq0asl){
      .bytes_0 = 3611935486596176894ull, .more_0 = (&strlit_0_I11639632757334463432_tesnzev1h1)}
    );
    if  ((!X60Qx_11)) {
      {
        string_0_sysvq0asl X60Qx_12 = dollarQ_0_bachjlq201(x_5.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_12);
        nimStrDestroy(X60Qx_12);}}
    ;
    DType_0_dtyez3dct1 X60Qx_13 = dtype_0_bachjlq201(x_5.fld_1);
    if  ((!(X60Qx_13 == IL64(10)))) {
      {
        string_0_sysvq0asl X60Qx_14 = dollarQ_0_bachjlq201(x_5.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_14);
        nimStrDestroy(X60Qx_14);}}
    ;
    Backend_0_dis5o5k5u1 X60Qx_15 = backend_1_bachjlq201(x_5.fld_1);
    if  ((!(X60Qx_15 == IL64(0)))) {
      {
        string_0_sysvq0asl X60Qx_16 = dollarQ_0_bachjlq201(x_5.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_16);
        nimStrDestroy(X60Qx_16);}}
    ;
    nimStrDestroy(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_5);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_8);}
  {
    X60Qt_0_IAarrayAiS64ZS2_ans73xenm X60QconstRefTemp_1 = (X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
      .a = {
        IL64(1), IL64(2)}}
    ;
    openArray_0_Ij9i6zj_alg6wab0a X60Qx_17 = toOpenArray_0_Iatvttu1_logcha8zn1((&X60QconstRefTemp_1));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm x_8 = asarray_0_Ib5h0g11_ask8eew22(X60Qx_17, IL64(0));
    if  (x_8.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_2 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_8);
      exc_0_sysvq0asl = X60QexitExc_2;
      return x_8.fld_0;}
    ;
    string_0_sysvq0asl X60Qx_18 = dollarQ_0_bachjlq201(x_8.fld_1);
    NB8 X60Qx_19 = eqQ_21_sysvq0asl(X60Qx_18, (string_0_sysvq0asl){
      .bytes_0 = 26232286595865350ull, .more_0 = NIM_NIL}
    );
    if  ((!X60Qx_19)) {
      {
        string_0_sysvq0asl X60Qx_20 = dollarQ_0_bachjlq201(x_8.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_20);
        nimStrDestroy(X60Qx_20);}}
    ;
    DType_0_dtyez3dct1 X60Qx_21 = dtype_0_bachjlq201(x_8.fld_1);
    if  ((!(X60Qx_21 == IL64(4)))) {
      {
        string_0_sysvq0asl X60Qx_22 = dollarQ_0_bachjlq201(x_8.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_22);
        nimStrDestroy(X60Qx_22);}}
    ;
    Backend_0_dis5o5k5u1 X60Qx_23 = backend_1_bachjlq201(x_8.fld_1);
    if  ((!(X60Qx_23 == IL64(0)))) {
      {
        string_0_sysvq0asl X60Qx_24 = dollarQ_0_bachjlq201(x_8.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_24);
        nimStrDestroy(X60Qx_24);}}
    ;
    nimStrDestroy(X60Qx_18);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_8);}
  {
    X60Qt_0_IAarrayAboolZS2_tes0qtkz8 X60QconstRefTemp_2 = (X60Qt_0_IAarrayAboolZS2_tes0qtkz8){
      .a = {
        NIM_TRUE, NIM_FALSE}}
    ;
    openArray_0_Ijejnmx1_funtz6gny X60Qx_25 = toOpenArray_0_Ivuqig1_tes0qtkz8((&X60QconstRefTemp_2));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm x_11 = asarray_0_I7qwem5_tesbhq5v41(X60Qx_25, IL64(0));
    if  (x_11.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_3 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_11);
      exc_0_sysvq0asl = X60QexitExc_3;
      return x_11.fld_0;}
    ;
    string_0_sysvq0asl X60Qx_26 = dollarQ_0_bachjlq201(x_11.fld_1);
    NB8 X60Qx_27 = eqQ_21_sysvq0asl(X60Qx_26, (string_0_sysvq0asl){
      .bytes_0 = 2318339463294770174ull, .more_0 = (&strlit_0_I12274013308240029748_tesnzev1h1)}
    );
    if  ((!X60Qx_27)) {
      {
        string_0_sysvq0asl X60Qx_28 = dollarQ_0_bachjlq201(x_11.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_28);
        nimStrDestroy(X60Qx_28);}}
    ;
    DType_0_dtyez3dct1 X60Qx_29 = dtype_0_bachjlq201(x_11.fld_1);
    if  ((!(X60Qx_29 == IL64(0)))) {
      {
        string_0_sysvq0asl X60Qx_30 = dollarQ_0_bachjlq201(x_11.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_30);
        nimStrDestroy(X60Qx_30);}}
    ;
    Backend_0_dis5o5k5u1 X60Qx_31 = backend_1_bachjlq201(x_11.fld_1);
    if  ((!(X60Qx_31 == IL64(0)))) {
      {
        string_0_sysvq0asl X60Qx_32 = dollarQ_0_bachjlq201(x_11.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_32);
        nimStrDestroy(X60Qx_32);}}
    ;
    nimStrDestroy(X60Qx_26);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_11);}
  {
    Complex_0_Ilfacl51_ask5c81m5 X60Qx_33 = X27Qj_0_comvc20t91((string_0_sysvq0asl){
      .bytes_0 = 12801ull, .more_0 = NIM_NIL}
    );
    Complex_0_Ilfacl51_ask5c81m5 X60Qx_34 = plusQ_4_comvc20t91(IL64(1), X60Qx_33);
    X60Qt_0_IAarraySX43omplexX2e0X2eX49lfacl51S1_tes4tkhti1 X60QconstRefTemp_3 = (X60Qt_0_IAarraySX43omplexX2e0X2eX49lfacl51S1_tes4tkhti1){
      .a = {
        X60Qx_34}}
    ;
    openArray_0_Is9op9a_funtz6gny X60Qx_35 = toOpenArray_0_Ie3bg181_tesj9bdp71((&X60QconstRefTemp_3));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm x_14 = asarray_0_Ivlqqub1_tes4tkhti1(X60Qx_35, IL64(0));
    if  (x_14.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_4 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_14);
      exc_0_sysvq0asl = X60QexitExc_4;
      return x_14.fld_0;}
    ;
    string_0_sysvq0asl X60Qx_36 = dollarQ_0_bachjlq201(x_14.fld_1);
    Complex_0_Ilfacl51_ask5c81m5 X60Qx_37 = X27Qj_0_comvc20t91((string_0_sysvq0asl){
      .bytes_0 = 12801ull, .more_0 = NIM_NIL}
    );
    Complex_0_Ilfacl51_ask5c81m5 X60Qx_38 = plusQ_4_comvc20t91(IL64(1), X60Qx_37);
    seq_0_Is8b1t31_funtz6gny X60Qx_39 = atQ_0_I4t19hl_tes4tkhti1((X60Qt_0_IAarraySX43omplexX2e0X2eX49lfacl51S1_tes4tkhti1){
      .a = {
        X60Qx_38}}
    );
    openArray_0_Is9op9a_funtz6gny X60Qx_40 = toOpenArray_1_Ihgf2js1_tes4tkhti1((&X60Qx_39));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_41 = asarray_0_Ivlqqub1_tes4tkhti1(X60Qx_40, IL64(0));
    if  (X60Qx_41.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_5 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_41);
      eQdestroy_1_Iz9m6jv1_funtz6gny(X60Qx_39);
      nimStrDestroy(X60Qx_36);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_14);
      exc_0_sysvq0asl = X60QexitExc_5;
      return X60Qx_41.fld_0;}
    ;
    string_0_sysvq0asl X60Qx_42 = dollarQ_0_bachjlq201(X60Qx_41.fld_1);
    NB8 X60Qx_43 = eqQ_21_sysvq0asl(X60Qx_36, X60Qx_42);
    if  ((!X60Qx_43)) {
      {
        string_0_sysvq0asl X60Qx_44 = dollarQ_0_bachjlq201(x_14.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_44);
        nimStrDestroy(X60Qx_44);}}
    ;
    DType_0_dtyez3dct1 X60Qx_45 = dtype_0_bachjlq201(x_14.fld_1);
    if  ((!(X60Qx_45 == IL64(12)))) {
      {
        string_0_sysvq0asl X60Qx_46 = dollarQ_0_bachjlq201(x_14.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_46);
        nimStrDestroy(X60Qx_46);}}
    ;
    Backend_0_dis5o5k5u1 X60Qx_47 = backend_1_bachjlq201(x_14.fld_1);
    if  ((!(X60Qx_47 == IL64(0)))) {
      {
        string_0_sysvq0asl X60Qx_48 = dollarQ_0_bachjlq201(x_14.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_48);
        nimStrDestroy(X60Qx_48);}}
    ;
    nimStrDestroy(X60Qx_42);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_41);
    eQdestroy_1_Iz9m6jv1_funtz6gny(X60Qx_39);
    nimStrDestroy(X60Qx_36);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_14);}
  {
    X60Qt_0_IAarrayAR0AfS64ZS2ZS2_tes5qf0171 X60QconstRefTemp_4 = (X60Qt_0_IAarrayAR0AfS64ZS2ZS2_tes5qf0171){
      .a = {
        (X60Qt_0_IAarrayAfS64ZS2_ask5c81m5){
          .a = {
            1.0, 2.0}}
        , (X60Qt_0_IAarrayAfS64ZS2_ask5c81m5){
          .a = {
            3.0, 4.0}}}}
    ;
    openArray_0_If5caa5_tes5qf0171 X60Qx_49 = toOpenArray_0_Iy5w4a8_tes5qf0171((&X60QconstRefTemp_4));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm x_17 = asarray_0_I72g21y_tes5qf0171(X60Qx_49, IL64(0));
    if  (x_17.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_6 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_17);
      exc_0_sysvq0asl = X60QexitExc_6;
      return x_17.fld_0;}
    ;
    string_0_sysvq0asl X60Qx_50 = dollarQ_0_bachjlq201(x_17.fld_1);
    NB8 X60Qx_51 = eqQ_21_sysvq0asl(X60Qx_50, (string_0_sysvq0asl){
      .bytes_0 = 2318280883143662590ull, .more_0 = (&strlit_0_I6725826079388059361_tesnzev1h1)}
    );
    if  ((!X60Qx_51)) {
      {
        string_0_sysvq0asl X60Qx_52 = dollarQ_0_bachjlq201(x_17.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_52);
        nimStrDestroy(X60Qx_52);}}
    ;
    DType_0_dtyez3dct1 X60Qx_53 = dtype_0_bachjlq201(x_17.fld_1);
    if  ((!(X60Qx_53 == IL64(10)))) {
      {
        string_0_sysvq0asl X60Qx_54 = dollarQ_0_bachjlq201(x_17.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_54);
        nimStrDestroy(X60Qx_54);}}
    ;
    Backend_0_dis5o5k5u1 X60Qx_55 = backend_1_bachjlq201(x_17.fld_1);
    if  ((!(X60Qx_55 == IL64(0)))) {
      {
        string_0_sysvq0asl X60Qx_56 = dollarQ_0_bachjlq201(x_17.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_56);
        nimStrDestroy(X60Qx_56);}}
    ;
    nimStrDestroy(X60Qx_50);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_17);}
  {
    seq_0_Idrttvc_tesnzev1h1 X60Qx_57 = atQ_0_Ipk46pt_tesnzev1h1((X60Qt_0_IAarrayAR0AiS64ZS2ZS3_tesnzev1h1){
      .a = {
        (X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
          .a = {
            IL64(1), IL64(2)}}
        , (X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
          .a = {
            IL64(3), IL64(4)}}
        , (X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
          .a = {
            IL64(5), IL64(6)}}}}
    );
    openArray_0_Iztnliv_tes5qf0171 X60Qx_58 = toOpenArray_1_Id9c2ui1_tesnzev1h1((&X60Qx_57));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm x_19 = asarray_0_Ik29vhn1_tes5qf0171(X60Qx_58, IL64(0));
    if  (x_19.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_7 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_19);
      eQdestroy_1_Ij6luuh1_tesnzev1h1(X60Qx_57);
      exc_0_sysvq0asl = X60QexitExc_7;
      return x_19.fld_0;}
    ;
    string_0_sysvq0asl X60Qx_59 = dollarQ_0_bachjlq201(x_19.fld_1);
    NB8 X60Qx_60 = eqQ_21_sysvq0asl(X60Qx_59, (string_0_sysvq0asl){
      .bytes_0 = 6715465368541551614ull, .more_0 = (&strlit_0_I16529744955676684074_tesnzev1h1)}
    );
    if  ((!X60Qx_60)) {
      {
        string_0_sysvq0asl X60Qx_61 = dollarQ_0_bachjlq201(x_19.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_61);
        nimStrDestroy(X60Qx_61);}}
    ;
    DType_0_dtyez3dct1 X60Qx_62 = dtype_0_bachjlq201(x_19.fld_1);
    if  ((!(X60Qx_62 == IL64(4)))) {
      {
        string_0_sysvq0asl X60Qx_63 = dollarQ_0_bachjlq201(x_19.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_63);
        nimStrDestroy(X60Qx_63);}}
    ;
    Backend_0_dis5o5k5u1 X60Qx_64 = backend_1_bachjlq201(x_19.fld_1);
    if  ((!(X60Qx_64 == IL64(0)))) {
      {
        string_0_sysvq0asl X60Qx_65 = dollarQ_0_bachjlq201(x_19.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_65);
        nimStrDestroy(X60Qx_65);}}
    ;
    nimStrDestroy(X60Qx_59);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_19);
    eQdestroy_1_Ij6luuh1_tesnzev1h1(X60Qx_57);}
  {
    seq_0_Iotb7mc_alg6wab0a X60Qx_66 = atQ_0_Igs0bam1_ans73xenm((X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
      .a = {
        IL64(1), IL64(2)}}
    );
    seq_0_Iotb7mc_alg6wab0a X60Qx_67 = atQ_0_Igs0bam1_ans73xenm((X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
      .a = {
        IL64(3), IL64(4)}}
    );
    X60Qt_0_IAarraySseqX2e0X2eX49otb7mcS2_cpuy20tdr1 X60QconstRefTemp_5 = (X60Qt_0_IAarraySseqX2e0X2eX49otb7mcS2_cpuy20tdr1){
      .a = {
        X60Qx_66, X60Qx_67}}
    ;
    openArray_0_Iley2vg1_bufycwoyy1 X60Qx_68 = toOpenArray_0_Ivnrske_cpuy20tdr1((&X60QconstRefTemp_5));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm x_22 = asarray_0_Id7u7yw_tes0spfyb(X60Qx_68, IL64(0));
    if  (x_22.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_8 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_22);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_67);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_66);
      exc_0_sysvq0asl = X60QexitExc_8;
      return x_22.fld_0;}
    ;
    string_0_sysvq0asl X60Qx_69 = dollarQ_0_bachjlq201(x_22.fld_1);
    NB8 X60Qx_70 = eqQ_21_sysvq0asl(X60Qx_69, (string_0_sysvq0asl){
      .bytes_0 = 6715465368541551614ull, .more_0 = (&strlit_0_I3372550754535124493_tesnzev1h1)}
    );
    if  ((!X60Qx_70)) {
      {
        string_0_sysvq0asl X60Qx_71 = dollarQ_0_bachjlq201(x_22.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_71);
        nimStrDestroy(X60Qx_71);}}
    ;
    DType_0_dtyez3dct1 X60Qx_72 = dtype_0_bachjlq201(x_22.fld_1);
    if  ((!(X60Qx_72 == IL64(4)))) {
      {
        string_0_sysvq0asl X60Qx_73 = dollarQ_0_bachjlq201(x_22.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_73);
        nimStrDestroy(X60Qx_73);}}
    ;
    Backend_0_dis5o5k5u1 X60Qx_74 = backend_1_bachjlq201(x_22.fld_1);
    if  ((!(X60Qx_74 == IL64(0)))) {
      {
        string_0_sysvq0asl X60Qx_75 = dollarQ_0_bachjlq201(x_22.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_75);
        nimStrDestroy(X60Qx_75);}}
    ;
    nimStrDestroy(X60Qx_69);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_22);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_67);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_66);}
  {
    X60Qt_0_IAarrayAR0AR0AiS64ZS2ZS2ZS1_tesnzev1h1 X60QconstRefTemp_6 = (X60Qt_0_IAarrayAR0AR0AiS64ZS2ZS2ZS1_tesnzev1h1){
      .a = {
        (X60Qt_0_IAarrayAR0AiS64ZS2ZS2_tes5qf0171){
          .a = {
            (X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
              .a = {
                IL64(1), IL64(2)}}
            , (X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
              .a = {
                IL64(3), IL64(4)}}}}}}
    ;
    openArray_0_I1j8mmx1_tesnzev1h1 X60Qx_76 = toOpenArray_0_I6i6on91_tesnzev1h1((&X60QconstRefTemp_6));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm x_25 = asarray_0_Iptbkt3_tesnzev1h1(X60Qx_76, IL64(0));
    if  (x_25.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_9 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_25);
      exc_0_sysvq0asl = X60QexitExc_9;
      return x_25.fld_0;}
    ;
    string_0_sysvq0asl X60Qx_77 = dollarQ_0_bachjlq201(x_25.fld_1);
    NB8 X60Qx_78 = eqQ_21_sysvq0asl(X60Qx_77, (string_0_sysvq0asl){
      .bytes_0 = 3611935491648871422ull, .more_0 = (&strlit_0_I17126335413057716105_tesnzev1h1)}
    );
    if  ((!X60Qx_78)) {
      {
        string_0_sysvq0asl X60Qx_79 = dollarQ_0_bachjlq201(x_25.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_79);
        nimStrDestroy(X60Qx_79);}}
    ;
    DType_0_dtyez3dct1 X60Qx_80 = dtype_0_bachjlq201(x_25.fld_1);
    if  ((!(X60Qx_80 == IL64(4)))) {
      {
        string_0_sysvq0asl X60Qx_81 = dollarQ_0_bachjlq201(x_25.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_81);
        nimStrDestroy(X60Qx_81);}}
    ;
    Backend_0_dis5o5k5u1 X60Qx_82 = backend_1_bachjlq201(x_25.fld_1);
    if  ((!(X60Qx_82 == IL64(0)))) {
      {
        string_0_sysvq0asl X60Qx_83 = dollarQ_0_bachjlq201(x_25.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_83);
        nimStrDestroy(X60Qx_83);}}
    ;
    nimStrDestroy(X60Qx_77);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_25);}
  X60Qt_0_IAarrayAR0AR0AR0AR0AiS64ZS1ZS2ZS1ZS1ZS1_tesnzev1h1 X60QconstRefTemp_7 = (X60Qt_0_IAarrayAR0AR0AR0AR0AiS64ZS1ZS2ZS1ZS1ZS1_tesnzev1h1){
    .a = {
      (X60Qt_0_IAarrayAR0AR0AR0AiS64ZS1ZS2ZS1ZS1_tesnzev1h1){
        .a = {
          (X60Qt_0_IAarrayAR0AR0AiS64ZS1ZS2ZS1_tesnzev1h1){
            .a = {
              (X60Qt_0_IAarrayAR0AiS64ZS1ZS2_tesnzev1h1){
                .a = {
                  (X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
                    .a = {
                      IL64(1)}}
                  , (X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
                    .a = {
                      IL64(2)}}}}}}}}}}
  ;
  openArray_0_Ippt7jr1_tesnzev1h1 X60Qx_84 = toOpenArray_0_Ipx6t8q1_tesnzev1h1((&X60QconstRefTemp_7));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_85 = asarray_0_Ibzfyhh_tesnzev1h1(X60Qx_84, IL64(0));
  if  (X60Qx_85.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_10 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_85);
    exc_0_sysvq0asl = X60QexitExc_10;
    return X60Qx_85.fld_0;}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_86 = shape_0_bachjlq201(X60Qx_85.fld_1);
  seq_0_Iotb7mc_alg6wab0a X60Qx_87 = atQ_0_Ir0mnj3_teskd4h1p1((X60Qt_0_IAarrayAiS64ZS5_tes0qtkz8){
    .a = {
      IL64(1), IL64(1), IL64(1), IL64(2), IL64(1)}}
  );
  NB8 X60Qx_88 = eqQ_25_Iobtno91_con0ljxz8(X60Qx_86, X60Qx_87);
  if  ((!X60Qx_88)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  seq_0_Izimvvd1_ans73xenm none_0 = newSeqUninit_0_I02czk9X60Qbody_0_tesnzev1h1(IL64(0));
  seq_0_Iysn62v1_con0ljxz8 noRow_0 = newSeqUninit_0_IsderpbX60Qbody_0_tesnzev1h1(IL64(0));
  seq_0_Ifkkb171_tescvodg81 noTable_0 = newSeqUninit_0_IvyeqlxX60Qbody_0_tesnzev1h1(IL64(0));
  openArray_0_I8jqt5c1_ask5c81m5 X60Qx_89 = toOpenArray_1_I4quhor1_ask8eew22((&none_0));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_90 = asarray_0_I3vc22c1_ask8eew22(X60Qx_89, IL64(0));
  if  (X60Qx_90.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_11 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_90);
    eQdestroy_1_I9kz6lg1_tescvodg81(noTable_0);
    eQdestroy_1_Il9fjhi1_con0ljxz8(noRow_0);
    eQdestroy_1_Ittbaxj1_ans73xenm(none_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_87);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_86);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_85);
    exc_0_sysvq0asl = X60QexitExc_11;
    return X60Qx_90.fld_0;}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_91 = shape_0_bachjlq201(X60Qx_90.fld_1);
  seq_0_Iotb7mc_alg6wab0a X60Qx_92 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
    .a = {
      IL64(0)}}
  );
  NB8 X60Qx_93 = eqQ_25_Iobtno91_con0ljxz8(X60Qx_91, X60Qx_92);
  if  ((!X60Qx_93)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  openArray_0_Iley2vg1_bufycwoyy1 X60Qx_94 = toOpenArray_1_Ip9ec59_con0ljxz8((&noRow_0));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_95 = asarray_0_Id7u7yw_tes0spfyb(X60Qx_94, IL64(0));
  if  (X60Qx_95.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_12 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_95);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_92);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_91);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_90);
    eQdestroy_1_I9kz6lg1_tescvodg81(noTable_0);
    eQdestroy_1_Il9fjhi1_con0ljxz8(noRow_0);
    eQdestroy_1_Ittbaxj1_ans73xenm(none_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_87);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_86);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_85);
    exc_0_sysvq0asl = X60QexitExc_12;
    return X60Qx_95.fld_0;}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_96 = shape_0_bachjlq201(X60Qx_95.fld_1);
  seq_0_Iotb7mc_alg6wab0a X60Qx_97 = atQ_0_Igs0bam1_ans73xenm((X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
    .a = {
      IL64(0), IL64(0)}}
  );
  NB8 X60Qx_98 = eqQ_25_Iobtno91_con0ljxz8(X60Qx_96, X60Qx_97);
  if  ((!X60Qx_98)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  openArray_0_Imsb8mf_tescvodg81 X60Qx_99 = toOpenArray_1_Ib86liu1_tescvodg81((&noTable_0));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_100 = asarray_0_Ivzxskc1_tescvodg81(X60Qx_99, IL64(0));
  if  (X60Qx_100.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_13 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_100);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_97);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_96);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_95);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_92);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_91);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_90);
    eQdestroy_1_I9kz6lg1_tescvodg81(noTable_0);
    eQdestroy_1_Il9fjhi1_con0ljxz8(noRow_0);
    eQdestroy_1_Ittbaxj1_ans73xenm(none_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_87);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_86);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_85);
    exc_0_sysvq0asl = X60QexitExc_13;
    return X60Qx_100.fld_0;}
  ;
  DType_0_dtyez3dct1 X60Qx_101 = dtype_0_bachjlq201(X60Qx_100.fld_1);
  if  ((!(X60Qx_101 == IL64(0)))) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  seq_0_Izimvvd1_ans73xenm X60Qtmp_0 = none_0;
  seq_0_Izimvvd1_ans73xenm X60Qxc_0 = eQdup_1_Imfj8kj_ans73xenm(none_0);
  seq_0_Iylyr1x_funtz6gny X60Qtmp_1 = atQ_0_Itc463g_tes0spfyb((X60Qt_0_IAarraySseqX2e0X2eX49zimvvd1S2_tes0spfyb){
    .a = {
      X60Qxc_0, X60Qtmp_0}}
  );
  eQwasMoved_1_Iu8y1ro1_ans73xenm((&none_0));
  seq_0_Iylyr1x_funtz6gny X60Qx_102 = X60Qtmp_1;
  openArray_0_I3jo71a1_priyr5l701 X60Qx_103 = toOpenArray_1_Imvtbm91_priyr5l701((&X60Qx_102));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_104 = asarray_0_Ivxs1if_tes7afvkn1(X60Qx_103, IL64(0));
  if  (X60Qx_104.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_14 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_104);
    eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_102);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_100);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_97);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_96);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_95);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_92);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_91);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_90);
    eQdestroy_1_I9kz6lg1_tescvodg81(noTable_0);
    eQdestroy_1_Il9fjhi1_con0ljxz8(noRow_0);
    eQdestroy_1_Ittbaxj1_ans73xenm(none_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_87);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_86);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_85);
    exc_0_sysvq0asl = X60QexitExc_14;
    return X60Qx_104.fld_0;}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_105 = shape_0_bachjlq201(X60Qx_104.fld_1);
  seq_0_Iotb7mc_alg6wab0a X60Qx_106 = atQ_0_Igs0bam1_ans73xenm((X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
    .a = {
      IL64(2), IL64(0)}}
  );
  NB8 X60Qx_107 = eqQ_25_Iobtno91_con0ljxz8(X60Qx_105, X60Qx_106);
  if  ((!X60Qx_107)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  NB8 failed_0 = NIM_FALSE;
  ErrorCode_0_sysvq0asl X60Qcode_1;
  {
    {
      seq_0_Iotb7mc_alg6wab0a X60Qx_108 = atQ_0_Icox7x61_ask8eew22((X60Qt_0_IAarrayAiS64ZS3_ask8eew22){
        .a = {
          IL64(1), IL64(2), IL64(3)}}
      );
      seq_0_Iotb7mc_alg6wab0a X60Qx_109 = atQ_0_Igs0bam1_ans73xenm((X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
        .a = {
          IL64(4), IL64(5)}}
      );
      seq_0_Iotb7mc_alg6wab0a X60Qtmp_2 = X60Qx_108;
      eQwasMoved_1_Ia0kll01_alg6wab0a((&X60Qx_108));
      seq_0_Iotb7mc_alg6wab0a X60Qtmp_3 = X60Qx_109;
      eQwasMoved_1_Ia0kll01_alg6wab0a((&X60Qx_109));
      seq_0_Iysn62v1_con0ljxz8 X60Qx_110 = atQ_0_Ivk17uy_tes0spfyb((X60Qt_0_IAarraySseqX2e0X2eX49otb7mcS2_cpuy20tdr1){
        .a = {
          X60Qtmp_2, X60Qtmp_3}}
      );
      openArray_0_Iley2vg1_bufycwoyy1 X60Qx_111 = toOpenArray_1_Ip9ec59_con0ljxz8((&X60Qx_110));
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_112 = asarray_0_Id7u7yw_tes0spfyb(X60Qx_111, IL64(0));
      if  (X60Qx_112.fld_0) {
        X60Qcode_1 = X60Qx_112.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_15 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_112);
        eQdestroy_1_Il9fjhi1_con0ljxz8(X60Qx_110);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_109);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_108);
        exc_0_sysvq0asl = X60QexitExc_15;
        goto X60Qexlab_0;}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_112);
      eQdestroy_1_Il9fjhi1_con0ljxz8(X60Qx_110);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_109);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_108);}}
  goto X60Qexend_1;
  X60Qexlab_0: ;
  {
    {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_1 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesnzev1h1(exc_0_sysvq0asl);
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesnzev1h1(exc_0_sysvq0asl);
      exc_0_sysvq0asl = NIM_NIL;
      if  ((!(X60Qerr_1 != NIM_NIL))) {
        goto XC2QXB4Qcl_12;}
      ;
      XC2QXB4Qcz_13: ;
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
        goto XC2QXB4Qcl_12;}
      ;
      XC2QXB4Qct_10: ;
      {
        failed_0 = NIM_TRUE;}
      goto XC2QXB4Qce_11;
      XC2QXB4Qcl_12: ;
      {
        eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesnzev1h1(exc_0_sysvq0asl);
        exc_0_sysvq0asl = X60Qerr_1;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_16 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_106);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_105);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_104);
        eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_102);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_100);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_97);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_96);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_95);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_92);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_91);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_90);
        eQdestroy_1_I9kz6lg1_tescvodg81(noTable_0);
        eQdestroy_1_Il9fjhi1_con0ljxz8(noRow_0);
        eQdestroy_1_Ittbaxj1_ans73xenm(none_0);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_87);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_86);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_85);
        exc_0_sysvq0asl = X60QexitExc_16;
        return X60Qcode_1;}
      XC2QXB4Qce_11: ;
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesnzev1h1(X60Qerr_1);}}
  X60Qexend_1: ;
  if  ((!failed_0)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  NB8 failed_1 = NIM_FALSE;
  ErrorCode_0_sysvq0asl X60Qcode_2;
  {
    {
      seq_0_Iotb7mc_alg6wab0a X60Qx_113 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
        .a = {
          IL64(1)}}
      );
      seq_0_Iotb7mc_alg6wab0a X60Qx_114 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
        .a = {
          IL64(2)}}
      );
      seq_0_Iotb7mc_alg6wab0a X60Qtmp_4 = X60Qx_113;
      eQwasMoved_1_Ia0kll01_alg6wab0a((&X60Qx_113));
      seq_0_Iotb7mc_alg6wab0a X60Qtmp_5 = X60Qx_114;
      eQwasMoved_1_Ia0kll01_alg6wab0a((&X60Qx_114));
      seq_0_Iysn62v1_con0ljxz8 X60Qx_115 = atQ_0_Ivk17uy_tes0spfyb((X60Qt_0_IAarraySseqX2e0X2eX49otb7mcS2_cpuy20tdr1){
        .a = {
          X60Qtmp_4, X60Qtmp_5}}
      );
      seq_0_Iotb7mc_alg6wab0a X60Qx_116 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
        .a = {
          IL64(3)}}
      );
      seq_0_Iotb7mc_alg6wab0a X60Qtmp_6 = X60Qx_116;
      eQwasMoved_1_Ia0kll01_alg6wab0a((&X60Qx_116));
      seq_0_Iysn62v1_con0ljxz8 X60Qx_117 = atQ_0_Ihv6i64_tes0spfyb((X60Qt_0_IAarraySseqX2e0X2eX49otb7mcS1_cpuy20tdr1){
        .a = {
          X60Qtmp_6}}
      );
      seq_0_Iysn62v1_con0ljxz8 X60Qtmp_7 = X60Qx_115;
      eQwasMoved_1_I56ilcm1_con0ljxz8((&X60Qx_115));
      seq_0_Iysn62v1_con0ljxz8 X60Qtmp_8 = X60Qx_117;
      eQwasMoved_1_I56ilcm1_con0ljxz8((&X60Qx_117));
      seq_0_I0tm3o41_tescvodg81 X60Qx_118 = atQ_0_I10d1j3_tescvodg81((X60Qt_0_IAarraySseqX2e0X2eX49ysn62v1S2_tescvodg81){
        .a = {
          X60Qtmp_7, X60Qtmp_8}}
      );
      openArray_0_Iiie1r_tescvodg81 X60Qx_119 = toOpenArray_1_Iv6iyb3_tescvodg81((&X60Qx_118));
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_120 = asarray_0_Iv1n2ed_tescvodg81(X60Qx_119, IL64(0));
      if  (X60Qx_120.fld_0) {
        X60Qcode_2 = X60Qx_120.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_17 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_120);
        eQdestroy_1_I0kwi811_tescvodg81(X60Qx_118);
        eQdestroy_1_Il9fjhi1_con0ljxz8(X60Qx_117);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_116);
        eQdestroy_1_Il9fjhi1_con0ljxz8(X60Qx_115);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_114);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_113);
        exc_0_sysvq0asl = X60QexitExc_17;
        goto X60Qexlab_2;}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_120);
      eQdestroy_1_I0kwi811_tescvodg81(X60Qx_118);
      eQdestroy_1_Il9fjhi1_con0ljxz8(X60Qx_117);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_116);
      eQdestroy_1_Il9fjhi1_con0ljxz8(X60Qx_115);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_114);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_113);}}
  goto X60Qexend_3;
  X60Qexlab_2: ;
  {
    {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_2 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesnzev1h1(exc_0_sysvq0asl);
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesnzev1h1(exc_0_sysvq0asl);
      exc_0_sysvq0asl = NIM_NIL;
      if  ((!(X60Qerr_2 != NIM_NIL))) {
        goto XC2QXB4Qcl_16;}
      ;
      XC2QXB4Qcz_17: ;
      NB8 X60Qxc_3;
      Rtti_0_sysvq0asl* X60QvtableTemp_1;
      if  (((void*)X60Qerr_2) == NIM_NIL) {
        X60Qxc_3 = NIM_TRUE;}
      else {
        X60QvtableTemp_1 = (*X60Qerr_2).d_00.Q.vt_00;
        NB8 X60Qxc_4;
        if  (IL64(2) < (*X60QvtableTemp_1).dl_0) {
          X60Qxc_4 = ((*X60QvtableTemp_1).dy_0[IL64(2)] == 3844623395ull);}
        else {
          X60Qxc_4 = NIM_FALSE;}
        ;
        X60Qxc_3 = X60Qxc_4;}
      ;
      if  ((!X60Qxc_3)) {
        goto XC2QXB4Qcl_16;}
      ;
      XC2QXB4Qct_14: ;
      {
        failed_1 = NIM_TRUE;}
      goto XC2QXB4Qce_15;
      XC2QXB4Qcl_16: ;
      {
        eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesnzev1h1(exc_0_sysvq0asl);
        exc_0_sysvq0asl = X60Qerr_2;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_18 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_106);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_105);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_104);
        eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_102);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_100);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_97);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_96);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_95);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_92);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_91);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_90);
        eQdestroy_1_I9kz6lg1_tescvodg81(noTable_0);
        eQdestroy_1_Il9fjhi1_con0ljxz8(noRow_0);
        eQdestroy_1_Ittbaxj1_ans73xenm(none_0);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_87);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_86);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_85);
        exc_0_sysvq0asl = X60QexitExc_18;
        return X60Qcode_2;}
      XC2QXB4Qce_15: ;
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesnzev1h1(X60Qerr_2);}}
  X60Qexend_3: ;
  if  ((!failed_1)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  NB8 failed_2 = NIM_FALSE;
  ErrorCode_0_sysvq0asl X60Qcode_3;
  {
    {
      seq_0_Iotb7mc_alg6wab0a X60Qx_121 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
        .a = {
          IL64(1)}}
      );
      seq_0_Iotb7mc_alg6wab0a X60Qx_122 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
        .a = {
          IL64(2)}}
      );
      seq_0_Iotb7mc_alg6wab0a X60Qtmp_9 = X60Qx_121;
      eQwasMoved_1_Ia0kll01_alg6wab0a((&X60Qx_121));
      seq_0_Iotb7mc_alg6wab0a X60Qtmp_10 = X60Qx_122;
      eQwasMoved_1_Ia0kll01_alg6wab0a((&X60Qx_122));
      seq_0_Iysn62v1_con0ljxz8 X60Qx_123 = atQ_0_Ivk17uy_tes0spfyb((X60Qt_0_IAarraySseqX2e0X2eX49otb7mcS2_cpuy20tdr1){
        .a = {
          X60Qtmp_9, X60Qtmp_10}}
      );
      seq_0_Iotb7mc_alg6wab0a X60Qx_124 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
        .a = {
          IL64(3)}}
      );
      seq_0_Iotb7mc_alg6wab0a X60Qx_125 = atQ_0_Igs0bam1_ans73xenm((X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
        .a = {
          IL64(4), IL64(5)}}
      );
      seq_0_Iotb7mc_alg6wab0a X60Qtmp_11 = X60Qx_124;
      eQwasMoved_1_Ia0kll01_alg6wab0a((&X60Qx_124));
      seq_0_Iotb7mc_alg6wab0a X60Qtmp_12 = X60Qx_125;
      eQwasMoved_1_Ia0kll01_alg6wab0a((&X60Qx_125));
      seq_0_Iysn62v1_con0ljxz8 X60Qx_126 = atQ_0_Ivk17uy_tes0spfyb((X60Qt_0_IAarraySseqX2e0X2eX49otb7mcS2_cpuy20tdr1){
        .a = {
          X60Qtmp_11, X60Qtmp_12}}
      );
      seq_0_Iysn62v1_con0ljxz8 X60Qtmp_13 = X60Qx_123;
      eQwasMoved_1_I56ilcm1_con0ljxz8((&X60Qx_123));
      seq_0_Iysn62v1_con0ljxz8 X60Qtmp_14 = X60Qx_126;
      eQwasMoved_1_I56ilcm1_con0ljxz8((&X60Qx_126));
      seq_0_I0tm3o41_tescvodg81 X60Qx_127 = atQ_0_I10d1j3_tescvodg81((X60Qt_0_IAarraySseqX2e0X2eX49ysn62v1S2_tescvodg81){
        .a = {
          X60Qtmp_13, X60Qtmp_14}}
      );
      openArray_0_Iiie1r_tescvodg81 X60Qx_128 = toOpenArray_1_Iv6iyb3_tescvodg81((&X60Qx_127));
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_129 = asarray_0_Iv1n2ed_tescvodg81(X60Qx_128, IL64(0));
      if  (X60Qx_129.fld_0) {
        X60Qcode_3 = X60Qx_129.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_19 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_129);
        eQdestroy_1_I0kwi811_tescvodg81(X60Qx_127);
        eQdestroy_1_Il9fjhi1_con0ljxz8(X60Qx_126);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_125);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_124);
        eQdestroy_1_Il9fjhi1_con0ljxz8(X60Qx_123);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_122);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_121);
        exc_0_sysvq0asl = X60QexitExc_19;
        goto X60Qexlab_4;}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_129);
      eQdestroy_1_I0kwi811_tescvodg81(X60Qx_127);
      eQdestroy_1_Il9fjhi1_con0ljxz8(X60Qx_126);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_125);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_124);
      eQdestroy_1_Il9fjhi1_con0ljxz8(X60Qx_123);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_122);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_121);}}
  goto X60Qexend_5;
  X60Qexlab_4: ;
  {
    {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_3 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesnzev1h1(exc_0_sysvq0asl);
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesnzev1h1(exc_0_sysvq0asl);
      exc_0_sysvq0asl = NIM_NIL;
      if  ((!(X60Qerr_3 != NIM_NIL))) {
        goto XC2QXB4Qcl_20;}
      ;
      XC2QXB4Qcz_21: ;
      NB8 X60Qxc_5;
      Rtti_0_sysvq0asl* X60QvtableTemp_2;
      if  (((void*)X60Qerr_3) == NIM_NIL) {
        X60Qxc_5 = NIM_TRUE;}
      else {
        X60QvtableTemp_2 = (*X60Qerr_3).d_00.Q.vt_00;
        NB8 X60Qxc_6;
        if  (IL64(2) < (*X60QvtableTemp_2).dl_0) {
          X60Qxc_6 = ((*X60QvtableTemp_2).dy_0[IL64(2)] == 3844623395ull);}
        else {
          X60Qxc_6 = NIM_FALSE;}
        ;
        X60Qxc_5 = X60Qxc_6;}
      ;
      if  ((!X60Qxc_5)) {
        goto XC2QXB4Qcl_20;}
      ;
      XC2QXB4Qct_18: ;
      {
        failed_2 = NIM_TRUE;}
      goto XC2QXB4Qce_19;
      XC2QXB4Qcl_20: ;
      {
        eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesnzev1h1(exc_0_sysvq0asl);
        exc_0_sysvq0asl = X60Qerr_3;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_20 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_106);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_105);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_104);
        eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_102);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_100);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_97);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_96);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_95);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_92);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_91);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_90);
        eQdestroy_1_I9kz6lg1_tescvodg81(noTable_0);
        eQdestroy_1_Il9fjhi1_con0ljxz8(noRow_0);
        eQdestroy_1_Ittbaxj1_ans73xenm(none_0);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_87);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_86);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_85);
        exc_0_sysvq0asl = X60QexitExc_20;
        return X60Qcode_3;}
      XC2QXB4Qce_19: ;
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesnzev1h1(X60Qerr_3);}}
  X60Qexend_5: ;
  if  ((!failed_2)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_21 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_106);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_105);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_104);
  eQdestroy_1_I6atjoi1_funtz6gny(X60Qx_102);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_100);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_97);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_96);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_95);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_92);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_91);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_90);
  eQdestroy_1_I9kz6lg1_tescvodg81(noTable_0);
  eQdestroy_1_Il9fjhi1_con0ljxz8(noRow_0);
  eQdestroy_1_Ittbaxj1_ans73xenm(none_0);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_87);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_86);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_85);
  exc_0_sysvq0asl = X60QexitExc_21;
  return IL64(0);}
ErrorCode_0_sysvq0asl numbers_0_tesnzev1h1(void){
  {
    X60Qt_0_IAarrayAiS64ZS2_ans73xenm X60QconstRefTemp_0 = (X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
      .a = {
        IL64(1), IL64(2)}}
    ;
    openArray_0_Ij9i6zj_alg6wab0a X60Qx_130 = toOpenArray_0_Iatvttu1_logcha8zn1((&X60QconstRefTemp_0));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm x_33 = asarray_1_Ie0g99i1_tes0spfyb(X60Qx_130, IL64(9), IL64(0));
    if  (x_33.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_22 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_33);
      exc_0_sysvq0asl = X60QexitExc_22;
      return x_33.fld_0;}
    ;
    string_0_sysvq0asl X60Qx_131 = dollarQ_0_bachjlq201(x_33.fld_1);
    NB8 X60Qx_132 = eqQ_21_sysvq0asl(X60Qx_131, (string_0_sysvq0asl){
      .bytes_0 = 3611935486596176894ull, .more_0 = (&strlit_0_I11639632757334463432_tesnzev1h1)}
    );
    if  ((!X60Qx_132)) {
      {
        string_0_sysvq0asl X60Qx_133 = dollarQ_0_bachjlq201(x_33.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_133);
        nimStrDestroy(X60Qx_133);}}
    ;
    DType_0_dtyez3dct1 X60Qx_134 = dtype_0_bachjlq201(x_33.fld_1);
    if  ((!(X60Qx_134 == IL64(9)))) {
      {
        string_0_sysvq0asl X60Qx_135 = dollarQ_0_bachjlq201(x_33.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_135);
        nimStrDestroy(X60Qx_135);}}
    ;
    Backend_0_dis5o5k5u1 X60Qx_136 = backend_1_bachjlq201(x_33.fld_1);
    if  ((!(X60Qx_136 == IL64(0)))) {
      {
        string_0_sysvq0asl X60Qx_137 = dollarQ_0_bachjlq201(x_33.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_137);
        nimStrDestroy(X60Qx_137);}}
    ;
    nimStrDestroy(X60Qx_131);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_33);}
  {
    X60Qt_0_IAarrayAiS64ZS2_ans73xenm X60QconstRefTemp_1 = (X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
      .a = {
        IL64(1), IL64(2)}}
    ;
    openArray_0_Ij9i6zj_alg6wab0a X60Qx_138 = toOpenArray_0_Iatvttu1_logcha8zn1((&X60QconstRefTemp_1));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm x_34 = asarray_1_Ie0g99i1_tes0spfyb(X60Qx_138, IL64(5), IL64(0));
    if  (x_34.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_23 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_34);
      exc_0_sysvq0asl = X60QexitExc_23;
      return x_34.fld_0;}
    ;
    string_0_sysvq0asl X60Qx_139 = dollarQ_0_bachjlq201(x_34.fld_1);
    NB8 X60Qx_140 = eqQ_21_sysvq0asl(X60Qx_139, (string_0_sysvq0asl){
      .bytes_0 = 26232286595865350ull, .more_0 = NIM_NIL}
    );
    if  ((!X60Qx_140)) {
      {
        string_0_sysvq0asl X60Qx_141 = dollarQ_0_bachjlq201(x_34.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_141);
        nimStrDestroy(X60Qx_141);}}
    ;
    DType_0_dtyez3dct1 X60Qx_142 = dtype_0_bachjlq201(x_34.fld_1);
    if  ((!(X60Qx_142 == IL64(5)))) {
      {
        string_0_sysvq0asl X60Qx_143 = dollarQ_0_bachjlq201(x_34.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_143);
        nimStrDestroy(X60Qx_143);}}
    ;
    Backend_0_dis5o5k5u1 X60Qx_144 = backend_1_bachjlq201(x_34.fld_1);
    if  ((!(X60Qx_144 == IL64(0)))) {
      {
        string_0_sysvq0asl X60Qx_145 = dollarQ_0_bachjlq201(x_34.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_145);
        nimStrDestroy(X60Qx_145);}}
    ;
    nimStrDestroy(X60Qx_139);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_34);}
  {
    X60Qt_0_IAarrayAiS64ZS2_ans73xenm X60QconstRefTemp_2 = (X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
      .a = {
        IL64(0), IL64(2)}}
    ;
    openArray_0_Ij9i6zj_alg6wab0a X60Qx_146 = toOpenArray_0_Iatvttu1_logcha8zn1((&X60QconstRefTemp_2));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm x_35 = asarray_1_Ie0g99i1_tes0spfyb(X60Qx_146, IL64(0), IL64(0));
    if  (x_35.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_24 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_35);
      exc_0_sysvq0asl = X60QexitExc_24;
      return x_35.fld_0;}
    ;
    string_0_sysvq0asl X60Qx_147 = dollarQ_0_bachjlq201(x_35.fld_1);
    NB8 X60Qx_148 = eqQ_21_sysvq0asl(X60Qx_147, (string_0_sysvq0asl){
      .bytes_0 = 3199090019644365822ull, .more_0 = (&strlit_0_I3538071449412004792_tesnzev1h1)}
    );
    if  ((!X60Qx_148)) {
      {
        string_0_sysvq0asl X60Qx_149 = dollarQ_0_bachjlq201(x_35.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_149);
        nimStrDestroy(X60Qx_149);}}
    ;
    DType_0_dtyez3dct1 X60Qx_150 = dtype_0_bachjlq201(x_35.fld_1);
    if  ((!(X60Qx_150 == IL64(0)))) {
      {
        string_0_sysvq0asl X60Qx_151 = dollarQ_0_bachjlq201(x_35.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_151);
        nimStrDestroy(X60Qx_151);}}
    ;
    Backend_0_dis5o5k5u1 X60Qx_152 = backend_1_bachjlq201(x_35.fld_1);
    if  ((!(X60Qx_152 == IL64(0)))) {
      {
        string_0_sysvq0asl X60Qx_153 = dollarQ_0_bachjlq201(x_35.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_153);
        nimStrDestroy(X60Qx_153);}}
    ;
    nimStrDestroy(X60Qx_147);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_35);}
  {
    X60Qt_0_IAarrayAboolZS2_tes0qtkz8 X60QconstRefTemp_3 = (X60Qt_0_IAarrayAboolZS2_tes0qtkz8){
      .a = {
        NIM_TRUE, NIM_FALSE}}
    ;
    openArray_0_Ijejnmx1_funtz6gny X60Qx_154 = toOpenArray_0_Ivuqig1_tes0qtkz8((&X60QconstRefTemp_3));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm x_37 = asarray_1_Iq77md71_tesnzev1h1(X60Qx_154, IL64(10), IL64(0));
    if  (x_37.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_25 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_37);
      exc_0_sysvq0asl = X60QexitExc_25;
      return x_37.fld_0;}
    ;
    string_0_sysvq0asl X60Qx_155 = dollarQ_0_bachjlq201(x_37.fld_1);
    NB8 X60Qx_156 = eqQ_21_sysvq0asl(X60Qx_155, (string_0_sysvq0asl){
      .bytes_0 = 3467820298520321022ull, .more_0 = (&strlit_0_I11842017739534455190_tesnzev1h1)}
    );
    if  ((!X60Qx_156)) {
      {
        string_0_sysvq0asl X60Qx_157 = dollarQ_0_bachjlq201(x_37.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_157);
        nimStrDestroy(X60Qx_157);}}
    ;
    DType_0_dtyez3dct1 X60Qx_158 = dtype_0_bachjlq201(x_37.fld_1);
    if  ((!(X60Qx_158 == IL64(10)))) {
      {
        string_0_sysvq0asl X60Qx_159 = dollarQ_0_bachjlq201(x_37.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_159);
        nimStrDestroy(X60Qx_159);}}
    ;
    Backend_0_dis5o5k5u1 X60Qx_160 = backend_1_bachjlq201(x_37.fld_1);
    if  ((!(X60Qx_160 == IL64(0)))) {
      {
        string_0_sysvq0asl X60Qx_161 = dollarQ_0_bachjlq201(x_37.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_161);
        nimStrDestroy(X60Qx_161);}}
    ;
    nimStrDestroy(X60Qx_155);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_37);}
  {
    X60Qt_0_IAarrayAiS64ZS2_ans73xenm X60QconstRefTemp_4 = (X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
      .a = {
        IL64(1), IL64(2)}}
    ;
    openArray_0_Ij9i6zj_alg6wab0a X60Qx_162 = toOpenArray_0_Iatvttu1_logcha8zn1((&X60QconstRefTemp_4));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm x_39 = asarray_1_Ie0g99i1_tes0spfyb(X60Qx_162, IL64(11), IL64(0));
    if  (x_39.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_26 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_39);
      exc_0_sysvq0asl = X60QexitExc_26;
      return x_39.fld_0;}
    ;
    string_0_sysvq0asl X60Qx_163 = dollarQ_0_bachjlq201(x_39.fld_1);
    Complex_0_Ilfacl51_ask5c81m5 X60Qx_164 = X27Qj_0_comvc20t91((string_0_sysvq0asl){
      .bytes_0 = 12289ull, .more_0 = NIM_NIL}
    );
    Complex_0_Ilfacl51_ask5c81m5 X60Qx_165 = plusQ_4_comvc20t91(IL64(1), X60Qx_164);
    Complex_0_Ilfacl51_ask5c81m5 X60Qx_166 = X27Qj_0_comvc20t91((string_0_sysvq0asl){
      .bytes_0 = 12289ull, .more_0 = NIM_NIL}
    );
    Complex_0_Ilfacl51_ask5c81m5 X60Qx_167 = plusQ_4_comvc20t91(IL64(2), X60Qx_166);
    seq_0_Is8b1t31_funtz6gny X60Qx_168 = atQ_0_Iw25qdl_tes4tkhti1((X60Qt_0_IAarraySX43omplexX2e0X2eX49lfacl51S2_tes4tkhti1){
      .a = {
        X60Qx_165, X60Qx_167}}
    );
    openArray_0_Is9op9a_funtz6gny X60Qx_169 = toOpenArray_1_Ihgf2js1_tes4tkhti1((&X60Qx_168));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_170 = asarray_1_It0isf9_tesl4xepe(X60Qx_169, IL64(11), IL64(0));
    if  (X60Qx_170.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_27 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_170);
      eQdestroy_1_Iz9m6jv1_funtz6gny(X60Qx_168);
      nimStrDestroy(X60Qx_163);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_39);
      exc_0_sysvq0asl = X60QexitExc_27;
      return X60Qx_170.fld_0;}
    ;
    string_0_sysvq0asl X60Qx_171 = dollarQ_0_bachjlq201(X60Qx_170.fld_1);
    NB8 X60Qx_172 = eqQ_21_sysvq0asl(X60Qx_163, X60Qx_171);
    if  ((!X60Qx_172)) {
      {
        string_0_sysvq0asl X60Qx_173 = dollarQ_0_bachjlq201(x_39.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_173);
        nimStrDestroy(X60Qx_173);}}
    ;
    DType_0_dtyez3dct1 X60Qx_174 = dtype_0_bachjlq201(x_39.fld_1);
    if  ((!(X60Qx_174 == IL64(11)))) {
      {
        string_0_sysvq0asl X60Qx_175 = dollarQ_0_bachjlq201(x_39.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_175);
        nimStrDestroy(X60Qx_175);}}
    ;
    Backend_0_dis5o5k5u1 X60Qx_176 = backend_1_bachjlq201(x_39.fld_1);
    if  ((!(X60Qx_176 == IL64(0)))) {
      {
        string_0_sysvq0asl X60Qx_177 = dollarQ_0_bachjlq201(x_39.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_177);
        nimStrDestroy(X60Qx_177);}}
    ;
    nimStrDestroy(X60Qx_171);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_170);
    eQdestroy_1_Iz9m6jv1_funtz6gny(X60Qx_168);
    nimStrDestroy(X60Qx_163);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_39);}
  NB8 failed_3 = NIM_FALSE;
  ErrorCode_0_sysvq0asl X60Qcode_4;
  {
    {
      X60Qt_0_IAarrayAiS64ZS2_ans73xenm X60QconstRefTemp_5 = (X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
        .a = {
          IL64(1), IL64(300)}}
      ;
      openArray_0_Ij9i6zj_alg6wab0a X60Qx_178 = toOpenArray_0_Iatvttu1_logcha8zn1((&X60QconstRefTemp_5));
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_179 = asarray_1_Ie0g99i1_tes0spfyb(X60Qx_178, IL64(1), IL64(0));
      if  (X60Qx_179.fld_0) {
        X60Qcode_4 = X60Qx_179.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_28 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_179);
        exc_0_sysvq0asl = X60QexitExc_28;
        goto X60Qexlab_0;}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_179);}}
  goto X60Qexend_1;
  X60Qexlab_0: ;
  {
    {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_4 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesnzev1h1(exc_0_sysvq0asl);
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesnzev1h1(exc_0_sysvq0asl);
      exc_0_sysvq0asl = NIM_NIL;
      if  ((!(X60Qerr_4 != NIM_NIL))) {
        goto XC2QXB4Qcl_8;}
      ;
      XC2QXB4Qcz_9: ;
      NB8 X60Qxc_7;
      Rtti_0_sysvq0asl* X60QvtableTemp_3;
      if  (((void*)X60Qerr_4) == NIM_NIL) {
        X60Qxc_7 = NIM_TRUE;}
      else {
        X60QvtableTemp_3 = (*X60Qerr_4).d_00.Q.vt_00;
        NB8 X60Qxc_8;
        if  (IL64(2) < (*X60QvtableTemp_3).dl_0) {
          X60Qxc_8 = ((*X60QvtableTemp_3).dy_0[IL64(2)] == 3844623395ull);}
        else {
          X60Qxc_8 = NIM_FALSE;}
        ;
        X60Qxc_7 = X60Qxc_8;}
      ;
      if  ((!X60Qxc_7)) {
        goto XC2QXB4Qcl_8;}
      ;
      XC2QXB4Qct_6: ;
      {
        failed_3 = NIM_TRUE;}
      goto XC2QXB4Qce_7;
      XC2QXB4Qcl_8: ;
      {
        eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesnzev1h1(exc_0_sysvq0asl);
        exc_0_sysvq0asl = X60Qerr_4;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_29 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        exc_0_sysvq0asl = X60QexitExc_29;
        return X60Qcode_4;}
      XC2QXB4Qce_7: ;
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesnzev1h1(X60Qerr_4);}}
  X60Qexend_1: ;
  if  ((!failed_3)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  NB8 failed_4 = NIM_FALSE;
  ErrorCode_0_sysvq0asl X60Qcode_5;
  {
    {
      X60Qt_0_IAarrayAiS64ZS2_ans73xenm X60QconstRefTemp_6 = (X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
        .a = {
          IL64(1), IL64(-1)}}
      ;
      openArray_0_Ij9i6zj_alg6wab0a X60Qx_180 = toOpenArray_0_Iatvttu1_logcha8zn1((&X60QconstRefTemp_6));
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_181 = asarray_1_Ie0g99i1_tes0spfyb(X60Qx_180, IL64(5), IL64(0));
      if  (X60Qx_181.fld_0) {
        X60Qcode_5 = X60Qx_181.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_30 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_181);
        exc_0_sysvq0asl = X60QexitExc_30;
        goto X60Qexlab_2;}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_181);}}
  goto X60Qexend_3;
  X60Qexlab_2: ;
  {
    {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_5 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesnzev1h1(exc_0_sysvq0asl);
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesnzev1h1(exc_0_sysvq0asl);
      exc_0_sysvq0asl = NIM_NIL;
      if  ((!(X60Qerr_5 != NIM_NIL))) {
        goto XC2QXB4Qcl_12;}
      ;
      XC2QXB4Qcz_13: ;
      NB8 X60Qxc_9;
      Rtti_0_sysvq0asl* X60QvtableTemp_4;
      if  (((void*)X60Qerr_5) == NIM_NIL) {
        X60Qxc_9 = NIM_TRUE;}
      else {
        X60QvtableTemp_4 = (*X60Qerr_5).d_00.Q.vt_00;
        NB8 X60Qxc_10;
        if  (IL64(2) < (*X60QvtableTemp_4).dl_0) {
          X60Qxc_10 = ((*X60QvtableTemp_4).dy_0[IL64(2)] == 3844623395ull);}
        else {
          X60Qxc_10 = NIM_FALSE;}
        ;
        X60Qxc_9 = X60Qxc_10;}
      ;
      if  ((!X60Qxc_9)) {
        goto XC2QXB4Qcl_12;}
      ;
      XC2QXB4Qct_10: ;
      {
        failed_4 = NIM_TRUE;}
      goto XC2QXB4Qce_11;
      XC2QXB4Qcl_12: ;
      {
        eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesnzev1h1(exc_0_sysvq0asl);
        exc_0_sysvq0asl = X60Qerr_5;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_31 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        exc_0_sysvq0asl = X60QexitExc_31;
        return X60Qcode_5;}
      XC2QXB4Qce_11: ;
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesnzev1h1(X60Qerr_5);}}
  X60Qexend_3: ;
  if  ((!failed_4)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  NB8 failed_5 = NIM_FALSE;
  ErrorCode_0_sysvq0asl X60Qcode_6;
  {
    {
      X60Qt_0_IAarrayAfS64ZS1_ask8eew22 X60QconstRefTemp_7 = (X60Qt_0_IAarrayAfS64ZS1_ask8eew22){
        .a = {
          1.5}}
      ;
      openArray_0_I8jqt5c1_ask5c81m5 X60Qx_182 = toOpenArray_0_I2clu8h1_tesj9bdp71((&X60QconstRefTemp_7));
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_183 = asarray_1_Iun5roa1_tes0spfyb(X60Qx_182, IL64(4), IL64(0));
      if  (X60Qx_183.fld_0) {
        X60Qcode_6 = X60Qx_183.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_32 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_183);
        exc_0_sysvq0asl = X60QexitExc_32;
        goto X60Qexlab_4;}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_183);}}
  goto X60Qexend_5;
  X60Qexlab_4: ;
  {
    {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_6 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesnzev1h1(exc_0_sysvq0asl);
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesnzev1h1(exc_0_sysvq0asl);
      exc_0_sysvq0asl = NIM_NIL;
      if  ((!(X60Qerr_6 != NIM_NIL))) {
        goto XC2QXB4Qcl_16;}
      ;
      XC2QXB4Qcz_17: ;
      NB8 X60Qxc_11;
      Rtti_0_sysvq0asl* X60QvtableTemp_5;
      if  (((void*)X60Qerr_6) == NIM_NIL) {
        X60Qxc_11 = NIM_TRUE;}
      else {
        X60QvtableTemp_5 = (*X60Qerr_6).d_00.Q.vt_00;
        NB8 X60Qxc_12;
        if  (IL64(2) < (*X60QvtableTemp_5).dl_0) {
          X60Qxc_12 = ((*X60QvtableTemp_5).dy_0[IL64(2)] == 3844623395ull);}
        else {
          X60Qxc_12 = NIM_FALSE;}
        ;
        X60Qxc_11 = X60Qxc_12;}
      ;
      if  ((!X60Qxc_11)) {
        goto XC2QXB4Qcl_16;}
      ;
      XC2QXB4Qct_14: ;
      {
        failed_5 = NIM_TRUE;}
      goto XC2QXB4Qce_15;
      XC2QXB4Qcl_16: ;
      {
        eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesnzev1h1(exc_0_sysvq0asl);
        exc_0_sysvq0asl = X60Qerr_6;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_33 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        exc_0_sysvq0asl = X60QexitExc_33;
        return X60Qcode_6;}
      XC2QXB4Qce_15: ;
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesnzev1h1(X60Qerr_6);}}
  X60Qexend_5: ;
  if  ((!failed_5)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  NB8 failed_6 = NIM_FALSE;
  ErrorCode_0_sysvq0asl X60Qcode_7;
  {
    {
      seq_0_Iotb7mc_alg6wab0a X60Qx_184 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
        .a = {
          IL64(1)}}
      );
      seq_0_Iotb7mc_alg6wab0a X60Qx_185 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
        .a = {
          IL64(300)}}
      );
      seq_0_Iotb7mc_alg6wab0a X60Qtmp_15 = X60Qx_184;
      eQwasMoved_1_Ia0kll01_alg6wab0a((&X60Qx_184));
      seq_0_Iotb7mc_alg6wab0a X60Qtmp_16 = X60Qx_185;
      eQwasMoved_1_Ia0kll01_alg6wab0a((&X60Qx_185));
      seq_0_Iysn62v1_con0ljxz8 X60Qx_186 = atQ_0_Ivk17uy_tes0spfyb((X60Qt_0_IAarraySseqX2e0X2eX49otb7mcS2_cpuy20tdr1){
        .a = {
          X60Qtmp_15, X60Qtmp_16}}
      );
      openArray_0_Iley2vg1_bufycwoyy1 X60Qx_187 = toOpenArray_1_Ip9ec59_con0ljxz8((&X60Qx_186));
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_188 = asarray_1_Igrp6m5_tes0spfyb(X60Qx_187, IL64(1), IL64(0));
      if  (X60Qx_188.fld_0) {
        X60Qcode_7 = X60Qx_188.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_34 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_188);
        eQdestroy_1_Il9fjhi1_con0ljxz8(X60Qx_186);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_185);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_184);
        exc_0_sysvq0asl = X60QexitExc_34;
        goto X60Qexlab_6;}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_188);
      eQdestroy_1_Il9fjhi1_con0ljxz8(X60Qx_186);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_185);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_184);}}
  goto X60Qexend_7;
  X60Qexlab_6: ;
  {
    {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_7 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesnzev1h1(exc_0_sysvq0asl);
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesnzev1h1(exc_0_sysvq0asl);
      exc_0_sysvq0asl = NIM_NIL;
      if  ((!(X60Qerr_7 != NIM_NIL))) {
        goto XC2QXB4Qcl_20;}
      ;
      XC2QXB4Qcz_21: ;
      NB8 X60Qxc_13;
      Rtti_0_sysvq0asl* X60QvtableTemp_6;
      if  (((void*)X60Qerr_7) == NIM_NIL) {
        X60Qxc_13 = NIM_TRUE;}
      else {
        X60QvtableTemp_6 = (*X60Qerr_7).d_00.Q.vt_00;
        NB8 X60Qxc_14;
        if  (IL64(2) < (*X60QvtableTemp_6).dl_0) {
          X60Qxc_14 = ((*X60QvtableTemp_6).dy_0[IL64(2)] == 3844623395ull);}
        else {
          X60Qxc_14 = NIM_FALSE;}
        ;
        X60Qxc_13 = X60Qxc_14;}
      ;
      if  ((!X60Qxc_13)) {
        goto XC2QXB4Qcl_20;}
      ;
      XC2QXB4Qct_18: ;
      {
        failed_6 = NIM_TRUE;}
      goto XC2QXB4Qce_19;
      XC2QXB4Qcl_20: ;
      {
        eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesnzev1h1(exc_0_sysvq0asl);
        exc_0_sysvq0asl = X60Qerr_7;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_35 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        exc_0_sysvq0asl = X60QexitExc_35;
        return X60Qcode_7;}
      XC2QXB4Qce_19: ;
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesnzev1h1(X60Qerr_7);}}
  X60Qexend_7: ;
  if  ((!failed_6)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  return IL64(0);}
ErrorCode_0_sysvq0asl places_0_tesnzev1h1(void){
  X60Qt_0_IAarraySX42ackendX2e0X2edis5o5k5u1S2_tesnzev1h1 X60QconstRefTemp_0 = (X60Qt_0_IAarraySX42ackendX2e0X2edis5o5k5u1S2_tesnzev1h1){
    .a = {
      IL64(0), IL64(1)}}
  ;
  openArray_0_Ienkiky_tesnzev1h1 X60Qx_189 = toOpenArray_0_I58f9a11_tesnzev1h1((&X60QconstRefTemp_0));
  {
    NI64 X60Qii_0 = IL64(0);
    NI64 X60Qii_1 = len_6_I43qjln_tesnzev1h1(X60Qx_189);
    if  (X60Qii_0 < X60Qii_1) {
      while  (NIM_TRUE) {
        {
          Backend_0_dis5o5k5u1* X60Qii_2 = getQ_11_Iw52hyo1X60Qbody_0_tesnzev1h1(X60Qx_189, X60Qii_0);
          {
            {
              X60Qt_0_IAarrayAfS64ZS1_ask8eew22 X60QconstRefTemp_1 = (X60Qt_0_IAarrayAfS64ZS1_ask8eew22){
                .a = {
                  1.0}}
              ;
              openArray_0_I8jqt5c1_ask5c81m5 X60Qii_4 = toOpenArray_0_I2clu8h1_tesj9bdp71((&X60QconstRefTemp_1));
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_5 = asarray_0_I3vc22c1_ask8eew22(X60Qii_4, (*X60Qii_2));
              if  (X60Qii_5.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_36 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_5);
                exc_0_sysvq0asl = X60QexitExc_36;
                return X60Qii_5.fld_0;}
              ;
              string_0_sysvq0asl X60Qii_6 = dollarQ_0_bachjlq201(X60Qii_5.fld_1);
              NB8 X60Qii_7 = eqQ_21_sysvq0asl(X60Qii_6, (string_0_sysvq0asl){
                .bytes_0 = 102461514799877ull, .more_0 = NIM_NIL}
              );
              if  ((!X60Qii_7)) {
                {
                  string_0_sysvq0asl X60Qii_8 = dollarQ_0_bachjlq201(X60Qii_5.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_8);
                  nimStrDestroy(X60Qii_8);}}
              ;
              DType_0_dtyez3dct1 X60Qii_9 = dtype_0_bachjlq201(X60Qii_5.fld_1);
              if  ((!(X60Qii_9 == IL64(10)))) {
                {
                  string_0_sysvq0asl X60Qii_10 = dollarQ_0_bachjlq201(X60Qii_5.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_10);
                  nimStrDestroy(X60Qii_10);}}
              ;
              Backend_0_dis5o5k5u1 X60Qii_11 = backend_1_bachjlq201(X60Qii_5.fld_1);
              if  ((!(X60Qii_11 == (*X60Qii_2)))) {
                {
                  string_0_sysvq0asl X60Qii_12 = dollarQ_0_bachjlq201(X60Qii_5.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_12);
                  nimStrDestroy(X60Qii_12);}}
              ;
              nimStrDestroy(X60Qii_6);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_5);}
            {
              X60Qt_0_IAarrayAfS64ZS1_ask8eew22 X60QconstRefTemp_2 = (X60Qt_0_IAarrayAfS64ZS1_ask8eew22){
                .a = {
                  1.0}}
              ;
              openArray_0_I8jqt5c1_ask5c81m5 X60Qii_13 = toOpenArray_0_I2clu8h1_tesj9bdp71((&X60QconstRefTemp_2));
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_14 = asarray_0_I3vc22c1_ask8eew22(X60Qii_13, (*X60Qii_2));
              if  (X60Qii_14.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_37 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_14);
                exc_0_sysvq0asl = X60QexitExc_37;
                return X60Qii_14.fld_0;}
              ;
              string_0_sysvq0asl X60Qii_15 = dollarQ_0_bachjlq201(X60Qii_14.fld_1);
              NB8 X60Qii_16 = eqQ_21_sysvq0asl(X60Qii_15, (string_0_sysvq0asl){
                .bytes_0 = 102461514799877ull, .more_0 = NIM_NIL}
              );
              if  ((!X60Qii_16)) {
                {
                  string_0_sysvq0asl X60Qii_17 = dollarQ_0_bachjlq201(X60Qii_14.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_17);
                  nimStrDestroy(X60Qii_17);}}
              ;
              DType_0_dtyez3dct1 X60Qii_18 = dtype_0_bachjlq201(X60Qii_14.fld_1);
              if  ((!(X60Qii_18 == IL64(10)))) {
                {
                  string_0_sysvq0asl X60Qii_19 = dollarQ_0_bachjlq201(X60Qii_14.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_19);
                  nimStrDestroy(X60Qii_19);}}
              ;
              Backend_0_dis5o5k5u1 X60Qii_20 = backend_1_bachjlq201(X60Qii_14.fld_1);
              if  ((!(X60Qii_20 == (*X60Qii_2)))) {
                {
                  string_0_sysvq0asl X60Qii_21 = dollarQ_0_bachjlq201(X60Qii_14.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_21);
                  nimStrDestroy(X60Qii_21);}}
              ;
              nimStrDestroy(X60Qii_15);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_14);}
            {
              X60Qt_0_IAarrayAfS64ZS1_ask8eew22 X60QconstRefTemp_3 = (X60Qt_0_IAarrayAfS64ZS1_ask8eew22){
                .a = {
                  1.0}}
              ;
              openArray_0_I8jqt5c1_ask5c81m5 X60Qii_22 = toOpenArray_0_I2clu8h1_tesj9bdp71((&X60QconstRefTemp_3));
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_23 = asarray_1_Iun5roa1_tes0spfyb(X60Qii_22, IL64(9), IL64(0));
              if  (X60Qii_23.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_38 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_23);
                exc_0_sysvq0asl = X60QexitExc_38;
                return X60Qii_23.fld_0;}
              ;
              string_0_sysvq0asl X60Qii_24 = dollarQ_0_bachjlq201(X60Qii_23.fld_1);
              NB8 X60Qii_25 = eqQ_21_sysvq0asl(X60Qii_24, (string_0_sysvq0asl){
                .bytes_0 = 102461514799877ull, .more_0 = NIM_NIL}
              );
              if  ((!X60Qii_25)) {
                {
                  string_0_sysvq0asl X60Qii_26 = dollarQ_0_bachjlq201(X60Qii_23.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_26);
                  nimStrDestroy(X60Qii_26);}}
              ;
              DType_0_dtyez3dct1 X60Qii_27 = dtype_0_bachjlq201(X60Qii_23.fld_1);
              if  ((!(X60Qii_27 == IL64(9)))) {
                {
                  string_0_sysvq0asl X60Qii_28 = dollarQ_0_bachjlq201(X60Qii_23.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_28);
                  nimStrDestroy(X60Qii_28);}}
              ;
              Backend_0_dis5o5k5u1 X60Qii_29 = backend_1_bachjlq201(X60Qii_23.fld_1);
              if  ((!(X60Qii_29 == IL64(0)))) {
                {
                  string_0_sysvq0asl X60Qii_30 = dollarQ_0_bachjlq201(X60Qii_23.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_30);
                  nimStrDestroy(X60Qii_30);}}
              ;
              nimStrDestroy(X60Qii_24);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_23);}
            {
              X60Qt_0_IAarrayAfS64ZS1_ask8eew22 X60QconstRefTemp_4 = (X60Qt_0_IAarrayAfS64ZS1_ask8eew22){
                .a = {
                  1.0}}
              ;
              openArray_0_I8jqt5c1_ask5c81m5 X60Qii_31 = toOpenArray_0_I2clu8h1_tesj9bdp71((&X60QconstRefTemp_4));
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_32 = asarray_1_Iun5roa1_tes0spfyb(X60Qii_31, IL64(9), (*X60Qii_2));
              if  (X60Qii_32.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_39 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_32);
                exc_0_sysvq0asl = X60QexitExc_39;
                return X60Qii_32.fld_0;}
              ;
              string_0_sysvq0asl X60Qii_33 = dollarQ_0_bachjlq201(X60Qii_32.fld_1);
              NB8 X60Qii_34 = eqQ_21_sysvq0asl(X60Qii_33, (string_0_sysvq0asl){
                .bytes_0 = 102461514799877ull, .more_0 = NIM_NIL}
              );
              if  ((!X60Qii_34)) {
                {
                  string_0_sysvq0asl X60Qii_35 = dollarQ_0_bachjlq201(X60Qii_32.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_35);
                  nimStrDestroy(X60Qii_35);}}
              ;
              DType_0_dtyez3dct1 X60Qii_36 = dtype_0_bachjlq201(X60Qii_32.fld_1);
              if  ((!(X60Qii_36 == IL64(9)))) {
                {
                  string_0_sysvq0asl X60Qii_37 = dollarQ_0_bachjlq201(X60Qii_32.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_37);
                  nimStrDestroy(X60Qii_37);}}
              ;
              Backend_0_dis5o5k5u1 X60Qii_38 = backend_1_bachjlq201(X60Qii_32.fld_1);
              if  ((!(X60Qii_38 == (*X60Qii_2)))) {
                {
                  string_0_sysvq0asl X60Qii_39 = dollarQ_0_bachjlq201(X60Qii_32.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_39);
                  nimStrDestroy(X60Qii_39);}}
              ;
              nimStrDestroy(X60Qii_33);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_32);}
            {
              X60Qt_0_IAarrayAfS64ZS1_ask8eew22 X60QconstRefTemp_5 = (X60Qt_0_IAarrayAfS64ZS1_ask8eew22){
                .a = {
                  1.0}}
              ;
              openArray_0_I8jqt5c1_ask5c81m5 X60Qii_40 = toOpenArray_0_I2clu8h1_tesj9bdp71((&X60QconstRefTemp_5));
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_41 = asarray_1_Iun5roa1_tes0spfyb(X60Qii_40, IL64(9), (*X60Qii_2));
              if  (X60Qii_41.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_40 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_41);
                exc_0_sysvq0asl = X60QexitExc_40;
                return X60Qii_41.fld_0;}
              ;
              string_0_sysvq0asl X60Qii_42 = dollarQ_0_bachjlq201(X60Qii_41.fld_1);
              NB8 X60Qii_43 = eqQ_21_sysvq0asl(X60Qii_42, (string_0_sysvq0asl){
                .bytes_0 = 102461514799877ull, .more_0 = NIM_NIL}
              );
              if  ((!X60Qii_43)) {
                {
                  string_0_sysvq0asl X60Qii_44 = dollarQ_0_bachjlq201(X60Qii_41.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_44);
                  nimStrDestroy(X60Qii_44);}}
              ;
              DType_0_dtyez3dct1 X60Qii_45 = dtype_0_bachjlq201(X60Qii_41.fld_1);
              if  ((!(X60Qii_45 == IL64(9)))) {
                {
                  string_0_sysvq0asl X60Qii_46 = dollarQ_0_bachjlq201(X60Qii_41.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_46);
                  nimStrDestroy(X60Qii_46);}}
              ;
              Backend_0_dis5o5k5u1 X60Qii_47 = backend_1_bachjlq201(X60Qii_41.fld_1);
              if  ((!(X60Qii_47 == (*X60Qii_2)))) {
                {
                  string_0_sysvq0asl X60Qii_48 = dollarQ_0_bachjlq201(X60Qii_41.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_48);
                  nimStrDestroy(X60Qii_48);}}
              ;
              nimStrDestroy(X60Qii_42);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_41);}
            {
              X60Qt_0_IAarrayAfS64ZS1_ask8eew22 X60QconstRefTemp_6 = (X60Qt_0_IAarrayAfS64ZS1_ask8eew22){
                .a = {
                  1.0}}
              ;
              openArray_0_I8jqt5c1_ask5c81m5 X60Qii_49 = toOpenArray_0_I2clu8h1_tesj9bdp71((&X60QconstRefTemp_6));
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_50 = asarray_1_Iun5roa1_tes0spfyb(X60Qii_49, IL64(9), (*X60Qii_2));
              if  (X60Qii_50.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_41 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_50);
                exc_0_sysvq0asl = X60QexitExc_41;
                return X60Qii_50.fld_0;}
              ;
              string_0_sysvq0asl X60Qii_51 = dollarQ_0_bachjlq201(X60Qii_50.fld_1);
              NB8 X60Qii_52 = eqQ_21_sysvq0asl(X60Qii_51, (string_0_sysvq0asl){
                .bytes_0 = 102461514799877ull, .more_0 = NIM_NIL}
              );
              if  ((!X60Qii_52)) {
                {
                  string_0_sysvq0asl X60Qii_53 = dollarQ_0_bachjlq201(X60Qii_50.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_53);
                  nimStrDestroy(X60Qii_53);}}
              ;
              DType_0_dtyez3dct1 X60Qii_54 = dtype_0_bachjlq201(X60Qii_50.fld_1);
              if  ((!(X60Qii_54 == IL64(9)))) {
                {
                  string_0_sysvq0asl X60Qii_55 = dollarQ_0_bachjlq201(X60Qii_50.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_55);
                  nimStrDestroy(X60Qii_55);}}
              ;
              Backend_0_dis5o5k5u1 X60Qii_56 = backend_1_bachjlq201(X60Qii_50.fld_1);
              if  ((!(X60Qii_56 == (*X60Qii_2)))) {
                {
                  string_0_sysvq0asl X60Qii_57 = dollarQ_0_bachjlq201(X60Qii_50.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_57);
                  nimStrDestroy(X60Qii_57);}}
              ;
              nimStrDestroy(X60Qii_51);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_50);}
            {
              X60Qt_0_IAarrayAR0AiS64ZS2ZS1_tesnzev1h1 X60QconstRefTemp_7 = (X60Qt_0_IAarrayAR0AiS64ZS2ZS1_tesnzev1h1){
                .a = {
                  (X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
                    .a = {
                      IL64(1), IL64(2)}}}}
              ;
              openArray_0_Iztnliv_tes5qf0171 X60Qii_58 = toOpenArray_0_Ixop3l2_tesnzev1h1((&X60QconstRefTemp_7));
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_59 = asarray_1_Ibob8s91_tesnzev1h1(X60Qii_58, IL64(9), (*X60Qii_2));
              if  (X60Qii_59.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_42 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_59);
                exc_0_sysvq0asl = X60QexitExc_42;
                return X60Qii_59.fld_0;}
              ;
              string_0_sysvq0asl X60Qii_60 = dollarQ_0_bachjlq201(X60Qii_59.fld_1);
              NB8 X60Qii_61 = eqQ_21_sysvq0asl(X60Qii_60, (string_0_sysvq0asl){
                .bytes_0 = 2318280883143662590ull, .more_0 = (&strlit_0_I2946361157156566810_tesnzev1h1)}
              );
              if  ((!X60Qii_61)) {
                {
                  string_0_sysvq0asl X60Qii_62 = dollarQ_0_bachjlq201(X60Qii_59.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_62);
                  nimStrDestroy(X60Qii_62);}}
              ;
              DType_0_dtyez3dct1 X60Qii_63 = dtype_0_bachjlq201(X60Qii_59.fld_1);
              if  ((!(X60Qii_63 == IL64(9)))) {
                {
                  string_0_sysvq0asl X60Qii_64 = dollarQ_0_bachjlq201(X60Qii_59.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_64);
                  nimStrDestroy(X60Qii_64);}}
              ;
              Backend_0_dis5o5k5u1 X60Qii_65 = backend_1_bachjlq201(X60Qii_59.fld_1);
              if  ((!(X60Qii_65 == (*X60Qii_2)))) {
                {
                  string_0_sysvq0asl X60Qii_66 = dollarQ_0_bachjlq201(X60Qii_59.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_66);
                  nimStrDestroy(X60Qii_66);}}
              ;
              nimStrDestroy(X60Qii_60);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_59);}
            {
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_67 = asarray_3_funtz6gny(2.0, (*X60Qii_2));
              if  (X60Qii_67.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_43 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_67);
                exc_0_sysvq0asl = X60QexitExc_43;
                return X60Qii_67.fld_0;}
              ;
              string_0_sysvq0asl X60Qii_68 = dollarQ_0_bachjlq201(X60Qii_67.fld_1);
              NB8 X60Qii_69 = eqQ_21_sysvq0asl(X60Qii_68, (string_0_sysvq0asl){
                .bytes_0 = 808333827ull, .more_0 = NIM_NIL}
              );
              if  ((!X60Qii_69)) {
                {
                  string_0_sysvq0asl X60Qii_70 = dollarQ_0_bachjlq201(X60Qii_67.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_70);
                  nimStrDestroy(X60Qii_70);}}
              ;
              DType_0_dtyez3dct1 X60Qii_71 = dtype_0_bachjlq201(X60Qii_67.fld_1);
              if  ((!(X60Qii_71 == IL64(10)))) {
                {
                  string_0_sysvq0asl X60Qii_72 = dollarQ_0_bachjlq201(X60Qii_67.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_72);
                  nimStrDestroy(X60Qii_72);}}
              ;
              Backend_0_dis5o5k5u1 X60Qii_73 = backend_1_bachjlq201(X60Qii_67.fld_1);
              if  ((!(X60Qii_73 == (*X60Qii_2)))) {
                {
                  string_0_sysvq0asl X60Qii_74 = dollarQ_0_bachjlq201(X60Qii_67.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_74);
                  nimStrDestroy(X60Qii_74);}}
              ;
              nimStrDestroy(X60Qii_68);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_67);}
            {
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_75 = asarray_6_funtz6gny(IL64(2), (*X60Qii_2));
              if  (X60Qii_75.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_44 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_75);
                exc_0_sysvq0asl = X60QexitExc_44;
                return X60Qii_75.fld_0;}
              ;
              string_0_sysvq0asl X60Qii_76 = dollarQ_0_bachjlq201(X60Qii_75.fld_1);
              NB8 X60Qii_77 = eqQ_21_sysvq0asl(X60Qii_76, (string_0_sysvq0asl){
                .bytes_0 = 12801ull, .more_0 = NIM_NIL}
              );
              if  ((!X60Qii_77)) {
                {
                  string_0_sysvq0asl X60Qii_78 = dollarQ_0_bachjlq201(X60Qii_75.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_78);
                  nimStrDestroy(X60Qii_78);}}
              ;
              DType_0_dtyez3dct1 X60Qii_79 = dtype_0_bachjlq201(X60Qii_75.fld_1);
              if  ((!(X60Qii_79 == IL64(4)))) {
                {
                  string_0_sysvq0asl X60Qii_80 = dollarQ_0_bachjlq201(X60Qii_75.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_80);
                  nimStrDestroy(X60Qii_80);}}
              ;
              Backend_0_dis5o5k5u1 X60Qii_81 = backend_1_bachjlq201(X60Qii_75.fld_1);
              if  ((!(X60Qii_81 == (*X60Qii_2)))) {
                {
                  string_0_sysvq0asl X60Qii_82 = dollarQ_0_bachjlq201(X60Qii_75.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_82);
                  nimStrDestroy(X60Qii_82);}}
              ;
              nimStrDestroy(X60Qii_76);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_75);}
            {
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_83 = asarray_9_funtz6gny(NIM_TRUE, (*X60Qii_2));
              if  (X60Qii_83.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_45 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_83);
                exc_0_sysvq0asl = X60QexitExc_45;
                return X60Qii_83.fld_0;}
              ;
              string_0_sysvq0asl X60Qii_84 = dollarQ_0_bachjlq201(X60Qii_83.fld_1);
              NB8 X60Qii_85 = eqQ_21_sysvq0asl(X60Qii_84, (string_0_sysvq0asl){
                .bytes_0 = 435762131972ull, .more_0 = NIM_NIL}
              );
              if  ((!X60Qii_85)) {
                {
                  string_0_sysvq0asl X60Qii_86 = dollarQ_0_bachjlq201(X60Qii_83.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_86);
                  nimStrDestroy(X60Qii_86);}}
              ;
              DType_0_dtyez3dct1 X60Qii_87 = dtype_0_bachjlq201(X60Qii_83.fld_1);
              if  ((!(X60Qii_87 == IL64(0)))) {
                {
                  string_0_sysvq0asl X60Qii_88 = dollarQ_0_bachjlq201(X60Qii_83.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_88);
                  nimStrDestroy(X60Qii_88);}}
              ;
              Backend_0_dis5o5k5u1 X60Qii_89 = backend_1_bachjlq201(X60Qii_83.fld_1);
              if  ((!(X60Qii_89 == (*X60Qii_2)))) {
                {
                  string_0_sysvq0asl X60Qii_90 = dollarQ_0_bachjlq201(X60Qii_83.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_90);
                  nimStrDestroy(X60Qii_90);}}
              ;
              nimStrDestroy(X60Qii_84);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_83);}
            {
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_91 = asarray_7_funtz6gny(IL64(2), IL64(9), (*X60Qii_2));
              if  (X60Qii_91.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_46 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_91);
                exc_0_sysvq0asl = X60QexitExc_46;
                return X60Qii_91.fld_0;}
              ;
              string_0_sysvq0asl X60Qii_92 = dollarQ_0_bachjlq201(X60Qii_91.fld_1);
              NB8 X60Qii_93 = eqQ_21_sysvq0asl(X60Qii_92, (string_0_sysvq0asl){
                .bytes_0 = 808333827ull, .more_0 = NIM_NIL}
              );
              if  ((!X60Qii_93)) {
                {
                  string_0_sysvq0asl X60Qii_94 = dollarQ_0_bachjlq201(X60Qii_91.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_94);
                  nimStrDestroy(X60Qii_94);}}
              ;
              DType_0_dtyez3dct1 X60Qii_95 = dtype_0_bachjlq201(X60Qii_91.fld_1);
              if  ((!(X60Qii_95 == IL64(9)))) {
                {
                  string_0_sysvq0asl X60Qii_96 = dollarQ_0_bachjlq201(X60Qii_91.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_96);
                  nimStrDestroy(X60Qii_96);}}
              ;
              Backend_0_dis5o5k5u1 X60Qii_97 = backend_1_bachjlq201(X60Qii_91.fld_1);
              if  ((!(X60Qii_97 == (*X60Qii_2)))) {
                {
                  string_0_sysvq0asl X60Qii_98 = dollarQ_0_bachjlq201(X60Qii_91.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_98);
                  nimStrDestroy(X60Qii_98);}}
              ;
              nimStrDestroy(X60Qii_92);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_91);}
            {
              X60Qt_0_IAarrayAiS64ZS1_ans73xenm X60QconstRefTemp_8 = (X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
                .a = {
                  IL64(2)}}
              ;
              openArray_0_Ij9i6zj_alg6wab0a X60Qii_99 = toOpenArray_0_I55vxv1_elef3abwb1((&X60QconstRefTemp_8));
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_100 = zeros_0_funtz6gny(X60Qii_99, (*X60Qii_2));
              if  (X60Qii_100.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_47 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_100);
                exc_0_sysvq0asl = X60QexitExc_47;
                return X60Qii_100.fld_0;}
              ;
              string_0_sysvq0asl X60Qii_101 = dollarQ_0_bachjlq201(X60Qii_100.fld_1);
              NB8 X60Qii_102 = eqQ_21_sysvq0asl(X60Qii_101, (string_0_sysvq0asl){
                .bytes_0 = 3467820298520255486ull, .more_0 = (&strlit_0_I45570820048121605_tesnzev1h1)}
              );
              if  ((!X60Qii_102)) {
                {
                  string_0_sysvq0asl X60Qii_103 = dollarQ_0_bachjlq201(X60Qii_100.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_103);
                  nimStrDestroy(X60Qii_103);}}
              ;
              DType_0_dtyez3dct1 X60Qii_104 = dtype_0_bachjlq201(X60Qii_100.fld_1);
              if  ((!(X60Qii_104 == IL64(10)))) {
                {
                  string_0_sysvq0asl X60Qii_105 = dollarQ_0_bachjlq201(X60Qii_100.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_105);
                  nimStrDestroy(X60Qii_105);}}
              ;
              Backend_0_dis5o5k5u1 X60Qii_106 = backend_1_bachjlq201(X60Qii_100.fld_1);
              if  ((!(X60Qii_106 == (*X60Qii_2)))) {
                {
                  string_0_sysvq0asl X60Qii_107 = dollarQ_0_bachjlq201(X60Qii_100.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_107);
                  nimStrDestroy(X60Qii_107);}}
              ;
              nimStrDestroy(X60Qii_101);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_100);}
            {
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_108 = zeros_3_funtz6gny(IL64(2), (*X60Qii_2));
              if  (X60Qii_108.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_48 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_108);
                exc_0_sysvq0asl = X60QexitExc_48;
                return X60Qii_108.fld_0;}
              ;
              string_0_sysvq0asl X60Qii_109 = dollarQ_0_bachjlq201(X60Qii_108.fld_1);
              NB8 X60Qii_110 = eqQ_21_sysvq0asl(X60Qii_109, (string_0_sysvq0asl){
                .bytes_0 = 3467820298520255486ull, .more_0 = (&strlit_0_I45570820048121605_tesnzev1h1)}
              );
              if  ((!X60Qii_110)) {
                {
                  string_0_sysvq0asl X60Qii_111 = dollarQ_0_bachjlq201(X60Qii_108.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_111);
                  nimStrDestroy(X60Qii_111);}}
              ;
              DType_0_dtyez3dct1 X60Qii_112 = dtype_0_bachjlq201(X60Qii_108.fld_1);
              if  ((!(X60Qii_112 == IL64(10)))) {
                {
                  string_0_sysvq0asl X60Qii_113 = dollarQ_0_bachjlq201(X60Qii_108.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_113);
                  nimStrDestroy(X60Qii_113);}}
              ;
              Backend_0_dis5o5k5u1 X60Qii_114 = backend_1_bachjlq201(X60Qii_108.fld_1);
              if  ((!(X60Qii_114 == (*X60Qii_2)))) {
                {
                  string_0_sysvq0asl X60Qii_115 = dollarQ_0_bachjlq201(X60Qii_108.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_115);
                  nimStrDestroy(X60Qii_115);}}
              ;
              nimStrDestroy(X60Qii_109);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_108);}
            {
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_116 = zeros_3_funtz6gny(IL64(2), (*X60Qii_2));
              if  (X60Qii_116.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_49 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_116);
                exc_0_sysvq0asl = X60QexitExc_49;
                return X60Qii_116.fld_0;}
              ;
              string_0_sysvq0asl X60Qii_117 = dollarQ_0_bachjlq201(X60Qii_116.fld_1);
              NB8 X60Qii_118 = eqQ_21_sysvq0asl(X60Qii_117, (string_0_sysvq0asl){
                .bytes_0 = 3467820298520255486ull, .more_0 = (&strlit_0_I45570820048121605_tesnzev1h1)}
              );
              if  ((!X60Qii_118)) {
                {
                  string_0_sysvq0asl X60Qii_119 = dollarQ_0_bachjlq201(X60Qii_116.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_119);
                  nimStrDestroy(X60Qii_119);}}
              ;
              DType_0_dtyez3dct1 X60Qii_120 = dtype_0_bachjlq201(X60Qii_116.fld_1);
              if  ((!(X60Qii_120 == IL64(10)))) {
                {
                  string_0_sysvq0asl X60Qii_121 = dollarQ_0_bachjlq201(X60Qii_116.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_121);
                  nimStrDestroy(X60Qii_121);}}
              ;
              Backend_0_dis5o5k5u1 X60Qii_122 = backend_1_bachjlq201(X60Qii_116.fld_1);
              if  ((!(X60Qii_122 == (*X60Qii_2)))) {
                {
                  string_0_sysvq0asl X60Qii_123 = dollarQ_0_bachjlq201(X60Qii_116.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_123);
                  nimStrDestroy(X60Qii_123);}}
              ;
              nimStrDestroy(X60Qii_117);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_116);}
            {
              X60Qt_0_IAarrayAiS64ZS2_ans73xenm X60QconstRefTemp_9 = (X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
                .a = {
                  IL64(1), IL64(2)}}
              ;
              openArray_0_Ij9i6zj_alg6wab0a X60Qii_124 = toOpenArray_0_Iatvttu1_logcha8zn1((&X60QconstRefTemp_9));
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_125 = zeros_0_funtz6gny(X60Qii_124, (*X60Qii_2));
              if  (X60Qii_125.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_50 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_125);
                exc_0_sysvq0asl = X60QexitExc_50;
                return X60Qii_125.fld_0;}
              ;
              string_0_sysvq0asl X60Qii_126 = dollarQ_0_bachjlq201(X60Qii_125.fld_1);
              NB8 X60Qii_127 = eqQ_21_sysvq0asl(X60Qii_126, (string_0_sysvq0asl){
                .bytes_0 = 2318280883126885374ull, .more_0 = (&strlit_0_I15893279347916475705_tesnzev1h1)}
              );
              if  ((!X60Qii_127)) {
                {
                  string_0_sysvq0asl X60Qii_128 = dollarQ_0_bachjlq201(X60Qii_125.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_128);
                  nimStrDestroy(X60Qii_128);}}
              ;
              DType_0_dtyez3dct1 X60Qii_129 = dtype_0_bachjlq201(X60Qii_125.fld_1);
              if  ((!(X60Qii_129 == IL64(10)))) {
                {
                  string_0_sysvq0asl X60Qii_130 = dollarQ_0_bachjlq201(X60Qii_125.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_130);
                  nimStrDestroy(X60Qii_130);}}
              ;
              Backend_0_dis5o5k5u1 X60Qii_131 = backend_1_bachjlq201(X60Qii_125.fld_1);
              if  ((!(X60Qii_131 == (*X60Qii_2)))) {
                {
                  string_0_sysvq0asl X60Qii_132 = dollarQ_0_bachjlq201(X60Qii_125.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_132);
                  nimStrDestroy(X60Qii_132);}}
              ;
              nimStrDestroy(X60Qii_126);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_125);}
            {
              X60Qt_0_IAarrayAiS64ZS1_ans73xenm X60QconstRefTemp_10 = (X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
                .a = {
                  IL64(2)}}
              ;
              openArray_0_Ij9i6zj_alg6wab0a X60Qii_133 = toOpenArray_0_I55vxv1_elef3abwb1((&X60QconstRefTemp_10));
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_134 = zeros_1_funtz6gny(X60Qii_133, IL64(1), IL64(0));
              if  (X60Qii_134.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_51 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_134);
                exc_0_sysvq0asl = X60QexitExc_51;
                return X60Qii_134.fld_0;}
              ;
              string_0_sysvq0asl X60Qii_135 = dollarQ_0_bachjlq201(X60Qii_134.fld_1);
              NB8 X60Qii_136 = eqQ_21_sysvq0asl(X60Qii_135, (string_0_sysvq0asl){
                .bytes_0 = 26230087572544262ull, .more_0 = NIM_NIL}
              );
              if  ((!X60Qii_136)) {
                {
                  string_0_sysvq0asl X60Qii_137 = dollarQ_0_bachjlq201(X60Qii_134.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_137);
                  nimStrDestroy(X60Qii_137);}}
              ;
              DType_0_dtyez3dct1 X60Qii_138 = dtype_0_bachjlq201(X60Qii_134.fld_1);
              if  ((!(X60Qii_138 == IL64(1)))) {
                {
                  string_0_sysvq0asl X60Qii_139 = dollarQ_0_bachjlq201(X60Qii_134.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_139);
                  nimStrDestroy(X60Qii_139);}}
              ;
              Backend_0_dis5o5k5u1 X60Qii_140 = backend_1_bachjlq201(X60Qii_134.fld_1);
              if  ((!(X60Qii_140 == IL64(0)))) {
                {
                  string_0_sysvq0asl X60Qii_141 = dollarQ_0_bachjlq201(X60Qii_134.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_141);
                  nimStrDestroy(X60Qii_141);}}
              ;
              nimStrDestroy(X60Qii_135);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_134);}
            {
              X60Qt_0_IAarrayAiS64ZS1_ans73xenm X60QconstRefTemp_11 = (X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
                .a = {
                  IL64(2)}}
              ;
              openArray_0_Ij9i6zj_alg6wab0a X60Qii_142 = toOpenArray_0_I55vxv1_elef3abwb1((&X60QconstRefTemp_11));
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_143 = zeros_1_funtz6gny(X60Qii_142, IL64(1), (*X60Qii_2));
              if  (X60Qii_143.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_52 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_143);
                exc_0_sysvq0asl = X60QexitExc_52;
                return X60Qii_143.fld_0;}
              ;
              string_0_sysvq0asl X60Qii_144 = dollarQ_0_bachjlq201(X60Qii_143.fld_1);
              NB8 X60Qii_145 = eqQ_21_sysvq0asl(X60Qii_144, (string_0_sysvq0asl){
                .bytes_0 = 26230087572544262ull, .more_0 = NIM_NIL}
              );
              if  ((!X60Qii_145)) {
                {
                  string_0_sysvq0asl X60Qii_146 = dollarQ_0_bachjlq201(X60Qii_143.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_146);
                  nimStrDestroy(X60Qii_146);}}
              ;
              DType_0_dtyez3dct1 X60Qii_147 = dtype_0_bachjlq201(X60Qii_143.fld_1);
              if  ((!(X60Qii_147 == IL64(1)))) {
                {
                  string_0_sysvq0asl X60Qii_148 = dollarQ_0_bachjlq201(X60Qii_143.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_148);
                  nimStrDestroy(X60Qii_148);}}
              ;
              Backend_0_dis5o5k5u1 X60Qii_149 = backend_1_bachjlq201(X60Qii_143.fld_1);
              if  ((!(X60Qii_149 == (*X60Qii_2)))) {
                {
                  string_0_sysvq0asl X60Qii_150 = dollarQ_0_bachjlq201(X60Qii_143.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_150);
                  nimStrDestroy(X60Qii_150);}}
              ;
              nimStrDestroy(X60Qii_144);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_143);}
            {
              X60Qt_0_IAarrayAiS64ZS1_ans73xenm X60QconstRefTemp_12 = (X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
                .a = {
                  IL64(2)}}
              ;
              openArray_0_Ij9i6zj_alg6wab0a X60Qii_151 = toOpenArray_0_I55vxv1_elef3abwb1((&X60QconstRefTemp_12));
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_152 = zeros_1_funtz6gny(X60Qii_151, IL64(1), (*X60Qii_2));
              if  (X60Qii_152.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_53 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_152);
                exc_0_sysvq0asl = X60QexitExc_53;
                return X60Qii_152.fld_0;}
              ;
              string_0_sysvq0asl X60Qii_153 = dollarQ_0_bachjlq201(X60Qii_152.fld_1);
              NB8 X60Qii_154 = eqQ_21_sysvq0asl(X60Qii_153, (string_0_sysvq0asl){
                .bytes_0 = 26230087572544262ull, .more_0 = NIM_NIL}
              );
              if  ((!X60Qii_154)) {
                {
                  string_0_sysvq0asl X60Qii_155 = dollarQ_0_bachjlq201(X60Qii_152.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_155);
                  nimStrDestroy(X60Qii_155);}}
              ;
              DType_0_dtyez3dct1 X60Qii_156 = dtype_0_bachjlq201(X60Qii_152.fld_1);
              if  ((!(X60Qii_156 == IL64(1)))) {
                {
                  string_0_sysvq0asl X60Qii_157 = dollarQ_0_bachjlq201(X60Qii_152.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_157);
                  nimStrDestroy(X60Qii_157);}}
              ;
              Backend_0_dis5o5k5u1 X60Qii_158 = backend_1_bachjlq201(X60Qii_152.fld_1);
              if  ((!(X60Qii_158 == (*X60Qii_2)))) {
                {
                  string_0_sysvq0asl X60Qii_159 = dollarQ_0_bachjlq201(X60Qii_152.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_159);
                  nimStrDestroy(X60Qii_159);}}
              ;
              nimStrDestroy(X60Qii_153);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_152);}
            {
              X60Qt_0_IAarrayAiS64ZS1_ans73xenm X60QconstRefTemp_13 = (X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
                .a = {
                  IL64(2)}}
              ;
              openArray_0_Ij9i6zj_alg6wab0a X60Qii_160 = toOpenArray_0_I55vxv1_elef3abwb1((&X60QconstRefTemp_13));
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_161 = ones_0_funtz6gny(X60Qii_160, (*X60Qii_2));
              if  (X60Qii_161.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_54 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_161);
                exc_0_sysvq0asl = X60QexitExc_54;
                return X60Qii_161.fld_0;}
              ;
              string_0_sysvq0asl X60Qii_162 = dollarQ_0_bachjlq201(X60Qii_161.fld_1);
              NB8 X60Qii_163 = eqQ_21_sysvq0asl(X60Qii_162, (string_0_sysvq0asl){
                .bytes_0 = 3539877892558248958ull, .more_0 = (&strlit_0_I2749894370198401007_tesnzev1h1)}
              );
              if  ((!X60Qii_163)) {
                {
                  string_0_sysvq0asl X60Qii_164 = dollarQ_0_bachjlq201(X60Qii_161.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_164);
                  nimStrDestroy(X60Qii_164);}}
              ;
              DType_0_dtyez3dct1 X60Qii_165 = dtype_0_bachjlq201(X60Qii_161.fld_1);
              if  ((!(X60Qii_165 == IL64(10)))) {
                {
                  string_0_sysvq0asl X60Qii_166 = dollarQ_0_bachjlq201(X60Qii_161.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_166);
                  nimStrDestroy(X60Qii_166);}}
              ;
              Backend_0_dis5o5k5u1 X60Qii_167 = backend_1_bachjlq201(X60Qii_161.fld_1);
              if  ((!(X60Qii_167 == (*X60Qii_2)))) {
                {
                  string_0_sysvq0asl X60Qii_168 = dollarQ_0_bachjlq201(X60Qii_161.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_168);
                  nimStrDestroy(X60Qii_168);}}
              ;
              nimStrDestroy(X60Qii_162);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_161);}
            {
              X60Qt_0_IAarrayAiS64ZS1_ans73xenm X60QconstRefTemp_14 = (X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
                .a = {
                  IL64(2)}}
              ;
              openArray_0_Ij9i6zj_alg6wab0a X60Qii_169 = toOpenArray_0_I55vxv1_elef3abwb1((&X60QconstRefTemp_14));
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_170 = ones_1_funtz6gny(X60Qii_169, IL64(1), IL64(0));
              if  (X60Qii_170.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_55 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_170);
                exc_0_sysvq0asl = X60QexitExc_55;
                return X60Qii_170.fld_0;}
              ;
              string_0_sysvq0asl X60Qii_171 = dollarQ_0_bachjlq201(X60Qii_170.fld_1);
              NB8 X60Qii_172 = eqQ_21_sysvq0asl(X60Qii_171, (string_0_sysvq0asl){
                .bytes_0 = 26231187084237574ull, .more_0 = NIM_NIL}
              );
              if  ((!X60Qii_172)) {
                {
                  string_0_sysvq0asl X60Qii_173 = dollarQ_0_bachjlq201(X60Qii_170.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_173);
                  nimStrDestroy(X60Qii_173);}}
              ;
              DType_0_dtyez3dct1 X60Qii_174 = dtype_0_bachjlq201(X60Qii_170.fld_1);
              if  ((!(X60Qii_174 == IL64(1)))) {
                {
                  string_0_sysvq0asl X60Qii_175 = dollarQ_0_bachjlq201(X60Qii_170.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_175);
                  nimStrDestroy(X60Qii_175);}}
              ;
              Backend_0_dis5o5k5u1 X60Qii_176 = backend_1_bachjlq201(X60Qii_170.fld_1);
              if  ((!(X60Qii_176 == IL64(0)))) {
                {
                  string_0_sysvq0asl X60Qii_177 = dollarQ_0_bachjlq201(X60Qii_170.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_177);
                  nimStrDestroy(X60Qii_177);}}
              ;
              nimStrDestroy(X60Qii_171);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_170);}
            {
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_178 = ones_3_funtz6gny(IL64(2), (*X60Qii_2));
              if  (X60Qii_178.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_56 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_178);
                exc_0_sysvq0asl = X60QexitExc_56;
                return X60Qii_178.fld_0;}
              ;
              string_0_sysvq0asl X60Qii_179 = dollarQ_0_bachjlq201(X60Qii_178.fld_1);
              NB8 X60Qii_180 = eqQ_21_sysvq0asl(X60Qii_179, (string_0_sysvq0asl){
                .bytes_0 = 3539877892558248958ull, .more_0 = (&strlit_0_I2749894370198401007_tesnzev1h1)}
              );
              if  ((!X60Qii_180)) {
                {
                  string_0_sysvq0asl X60Qii_181 = dollarQ_0_bachjlq201(X60Qii_178.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_181);
                  nimStrDestroy(X60Qii_181);}}
              ;
              DType_0_dtyez3dct1 X60Qii_182 = dtype_0_bachjlq201(X60Qii_178.fld_1);
              if  ((!(X60Qii_182 == IL64(10)))) {
                {
                  string_0_sysvq0asl X60Qii_183 = dollarQ_0_bachjlq201(X60Qii_178.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_183);
                  nimStrDestroy(X60Qii_183);}}
              ;
              Backend_0_dis5o5k5u1 X60Qii_184 = backend_1_bachjlq201(X60Qii_178.fld_1);
              if  ((!(X60Qii_184 == (*X60Qii_2)))) {
                {
                  string_0_sysvq0asl X60Qii_185 = dollarQ_0_bachjlq201(X60Qii_178.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_185);
                  nimStrDestroy(X60Qii_185);}}
              ;
              nimStrDestroy(X60Qii_179);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_178);}
            {
              X60Qt_0_IAarrayAiS64ZS1_ans73xenm X60QconstRefTemp_15 = (X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
                .a = {
                  IL64(2)}}
              ;
              openArray_0_Ij9i6zj_alg6wab0a X60Qii_186 = toOpenArray_0_I55vxv1_elef3abwb1((&X60QconstRefTemp_15));
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_187 = empty_0_funtz6gny(X60Qii_186, (*X60Qii_2));
              if  (X60Qii_187.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_57 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_187);
                exc_0_sysvq0asl = X60QexitExc_57;
                return X60Qii_187.fld_0;}
              ;
              string_0_sysvq0asl X60Qii_188 = dollarQ_0_bachjlq201(X60Qii_187.fld_1);
              NB8 X60Qii_189 = eqQ_21_sysvq0asl(X60Qii_188, (string_0_sysvq0asl){
                .bytes_0 = 3467820298520255486ull, .more_0 = (&strlit_0_I45570820048121605_tesnzev1h1)}
              );
              if  ((!X60Qii_189)) {
                {
                  string_0_sysvq0asl X60Qii_190 = dollarQ_0_bachjlq201(X60Qii_187.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_190);
                  nimStrDestroy(X60Qii_190);}}
              ;
              DType_0_dtyez3dct1 X60Qii_191 = dtype_0_bachjlq201(X60Qii_187.fld_1);
              if  ((!(X60Qii_191 == IL64(10)))) {
                {
                  string_0_sysvq0asl X60Qii_192 = dollarQ_0_bachjlq201(X60Qii_187.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_192);
                  nimStrDestroy(X60Qii_192);}}
              ;
              Backend_0_dis5o5k5u1 X60Qii_193 = backend_1_bachjlq201(X60Qii_187.fld_1);
              if  ((!(X60Qii_193 == (*X60Qii_2)))) {
                {
                  string_0_sysvq0asl X60Qii_194 = dollarQ_0_bachjlq201(X60Qii_187.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_194);
                  nimStrDestroy(X60Qii_194);}}
              ;
              nimStrDestroy(X60Qii_188);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_187);}
            {
              X60Qt_0_IAarrayAiS64ZS1_ans73xenm X60QconstRefTemp_16 = (X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
                .a = {
                  IL64(2)}}
              ;
              openArray_0_Ij9i6zj_alg6wab0a X60Qii_195 = toOpenArray_0_I55vxv1_elef3abwb1((&X60QconstRefTemp_16));
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_196 = full_3_funtz6gny(X60Qii_195, IL64(7), (*X60Qii_2));
              if  (X60Qii_196.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_58 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_196);
                exc_0_sysvq0asl = X60QexitExc_58;
                return X60Qii_196.fld_0;}
              ;
              string_0_sysvq0asl X60Qii_197 = dollarQ_0_bachjlq201(X60Qii_196.fld_1);
              NB8 X60Qii_198 = eqQ_21_sysvq0asl(X60Qii_197, (string_0_sysvq0asl){
                .bytes_0 = 26237784154397446ull, .more_0 = NIM_NIL}
              );
              if  ((!X60Qii_198)) {
                {
                  string_0_sysvq0asl X60Qii_199 = dollarQ_0_bachjlq201(X60Qii_196.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_199);
                  nimStrDestroy(X60Qii_199);}}
              ;
              DType_0_dtyez3dct1 X60Qii_200 = dtype_0_bachjlq201(X60Qii_196.fld_1);
              if  ((!(X60Qii_200 == IL64(4)))) {
                {
                  string_0_sysvq0asl X60Qii_201 = dollarQ_0_bachjlq201(X60Qii_196.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_201);
                  nimStrDestroy(X60Qii_201);}}
              ;
              Backend_0_dis5o5k5u1 X60Qii_202 = backend_1_bachjlq201(X60Qii_196.fld_1);
              if  ((!(X60Qii_202 == (*X60Qii_2)))) {
                {
                  string_0_sysvq0asl X60Qii_203 = dollarQ_0_bachjlq201(X60Qii_196.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_203);
                  nimStrDestroy(X60Qii_203);}}
              ;
              nimStrDestroy(X60Qii_197);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_196);}
            {
              X60Qt_0_IAarrayAiS64ZS1_ans73xenm X60QconstRefTemp_17 = (X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
                .a = {
                  IL64(2)}}
              ;
              openArray_0_Ij9i6zj_alg6wab0a X60Qii_204 = toOpenArray_0_I55vxv1_elef3abwb1((&X60QconstRefTemp_17));
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_205 = full_3_funtz6gny(X60Qii_204, IL64(7), (*X60Qii_2));
              if  (X60Qii_205.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_59 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_205);
                exc_0_sysvq0asl = X60QexitExc_59;
                return X60Qii_205.fld_0;}
              ;
              string_0_sysvq0asl X60Qii_206 = dollarQ_0_bachjlq201(X60Qii_205.fld_1);
              NB8 X60Qii_207 = eqQ_21_sysvq0asl(X60Qii_206, (string_0_sysvq0asl){
                .bytes_0 = 26237784154397446ull, .more_0 = NIM_NIL}
              );
              if  ((!X60Qii_207)) {
                {
                  string_0_sysvq0asl X60Qii_208 = dollarQ_0_bachjlq201(X60Qii_205.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_208);
                  nimStrDestroy(X60Qii_208);}}
              ;
              DType_0_dtyez3dct1 X60Qii_209 = dtype_0_bachjlq201(X60Qii_205.fld_1);
              if  ((!(X60Qii_209 == IL64(4)))) {
                {
                  string_0_sysvq0asl X60Qii_210 = dollarQ_0_bachjlq201(X60Qii_205.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_210);
                  nimStrDestroy(X60Qii_210);}}
              ;
              Backend_0_dis5o5k5u1 X60Qii_211 = backend_1_bachjlq201(X60Qii_205.fld_1);
              if  ((!(X60Qii_211 == (*X60Qii_2)))) {
                {
                  string_0_sysvq0asl X60Qii_212 = dollarQ_0_bachjlq201(X60Qii_205.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_212);
                  nimStrDestroy(X60Qii_212);}}
              ;
              nimStrDestroy(X60Qii_206);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_205);}
            {
              X60Qt_0_IAarrayAiS64ZS1_ans73xenm X60QconstRefTemp_18 = (X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
                .a = {
                  IL64(2)}}
              ;
              openArray_0_Ij9i6zj_alg6wab0a X60Qii_213 = toOpenArray_0_I55vxv1_elef3abwb1((&X60QconstRefTemp_18));
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_214 = full_4_funtz6gny(X60Qii_213, IL64(7), IL64(9), IL64(0));
              if  (X60Qii_214.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_60 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_214);
                exc_0_sysvq0asl = X60QexitExc_60;
                return X60Qii_214.fld_0;}
              ;
              string_0_sysvq0asl X60Qii_215 = dollarQ_0_bachjlq201(X60Qii_214.fld_1);
              NB8 X60Qii_216 = eqQ_21_sysvq0asl(X60Qii_215, (string_0_sysvq0asl){
                .bytes_0 = 3972223456786209790ull, .more_0 = (&strlit_0_I13923208942636768591_tesnzev1h1)}
              );
              if  ((!X60Qii_216)) {
                {
                  string_0_sysvq0asl X60Qii_217 = dollarQ_0_bachjlq201(X60Qii_214.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_217);
                  nimStrDestroy(X60Qii_217);}}
              ;
              DType_0_dtyez3dct1 X60Qii_218 = dtype_0_bachjlq201(X60Qii_214.fld_1);
              if  ((!(X60Qii_218 == IL64(9)))) {
                {
                  string_0_sysvq0asl X60Qii_219 = dollarQ_0_bachjlq201(X60Qii_214.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_219);
                  nimStrDestroy(X60Qii_219);}}
              ;
              Backend_0_dis5o5k5u1 X60Qii_220 = backend_1_bachjlq201(X60Qii_214.fld_1);
              if  ((!(X60Qii_220 == IL64(0)))) {
                {
                  string_0_sysvq0asl X60Qii_221 = dollarQ_0_bachjlq201(X60Qii_214.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_221);
                  nimStrDestroy(X60Qii_221);}}
              ;
              nimStrDestroy(X60Qii_215);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_214);}
            {
              X60Qt_0_IAarrayAiS64ZS1_ans73xenm X60QconstRefTemp_19 = (X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
                .a = {
                  IL64(2)}}
              ;
              openArray_0_Ij9i6zj_alg6wab0a X60Qii_222 = toOpenArray_0_I55vxv1_elef3abwb1((&X60QconstRefTemp_19));
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_223 = full_1_funtz6gny(X60Qii_222, 0.5, IL64(9), (*X60Qii_2));
              if  (X60Qii_223.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_61 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_223);
                exc_0_sysvq0asl = X60QexitExc_61;
                return X60Qii_223.fld_0;}
              ;
              string_0_sysvq0asl X60Qii_224 = dollarQ_0_bachjlq201(X60Qii_223.fld_1);
              NB8 X60Qii_225 = eqQ_21_sysvq0asl(X60Qii_224, (string_0_sysvq0asl){
                .bytes_0 = 3467820319995091966ull, .more_0 = (&strlit_0_I14034432591181847455_tesnzev1h1)}
              );
              if  ((!X60Qii_225)) {
                {
                  string_0_sysvq0asl X60Qii_226 = dollarQ_0_bachjlq201(X60Qii_223.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_226);
                  nimStrDestroy(X60Qii_226);}}
              ;
              DType_0_dtyez3dct1 X60Qii_227 = dtype_0_bachjlq201(X60Qii_223.fld_1);
              if  ((!(X60Qii_227 == IL64(9)))) {
                {
                  string_0_sysvq0asl X60Qii_228 = dollarQ_0_bachjlq201(X60Qii_223.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_228);
                  nimStrDestroy(X60Qii_228);}}
              ;
              Backend_0_dis5o5k5u1 X60Qii_229 = backend_1_bachjlq201(X60Qii_223.fld_1);
              if  ((!(X60Qii_229 == (*X60Qii_2)))) {
                {
                  string_0_sysvq0asl X60Qii_230 = dollarQ_0_bachjlq201(X60Qii_223.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_230);
                  nimStrDestroy(X60Qii_230);}}
              ;
              nimStrDestroy(X60Qii_224);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_223);}
            {
              X60Qt_0_IAarrayAiS64ZS1_ans73xenm X60QconstRefTemp_20 = (X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
                .a = {
                  IL64(2)}}
              ;
              openArray_0_Ij9i6zj_alg6wab0a X60Qii_231 = toOpenArray_0_I55vxv1_elef3abwb1((&X60QconstRefTemp_20));
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_232 = full_9_funtz6gny(X60Qii_231, NIM_TRUE, (*X60Qii_2));
              if  (X60Qii_232.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_62 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_232);
                exc_0_sysvq0asl = X60QexitExc_62;
                return X60Qii_232.fld_0;}
              ;
              string_0_sysvq0asl X60Qii_233 = dollarQ_0_bachjlq201(X60Qii_232.fld_1);
              NB8 X60Qii_234 = eqQ_21_sysvq0asl(X60Qii_233, (string_0_sysvq0asl){
                .bytes_0 = 2318339463294770174ull, .more_0 = (&strlit_0_I12185060786888887777_tesnzev1h1)}
              );
              if  ((!X60Qii_234)) {
                {
                  string_0_sysvq0asl X60Qii_235 = dollarQ_0_bachjlq201(X60Qii_232.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_235);
                  nimStrDestroy(X60Qii_235);}}
              ;
              DType_0_dtyez3dct1 X60Qii_236 = dtype_0_bachjlq201(X60Qii_232.fld_1);
              if  ((!(X60Qii_236 == IL64(0)))) {
                {
                  string_0_sysvq0asl X60Qii_237 = dollarQ_0_bachjlq201(X60Qii_232.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_237);
                  nimStrDestroy(X60Qii_237);}}
              ;
              Backend_0_dis5o5k5u1 X60Qii_238 = backend_1_bachjlq201(X60Qii_232.fld_1);
              if  ((!(X60Qii_238 == (*X60Qii_2)))) {
                {
                  string_0_sysvq0asl X60Qii_239 = dollarQ_0_bachjlq201(X60Qii_232.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_239);
                  nimStrDestroy(X60Qii_239);}}
              ;
              nimStrDestroy(X60Qii_233);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_232);}
            {
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_240 = arange_3_funtz6gny(IL64(3), (*X60Qii_2));
              if  (X60Qii_240.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_63 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_240);
                exc_0_sysvq0asl = X60QexitExc_63;
                return X60Qii_240.fld_0;}
              ;
              string_0_sysvq0asl X60Qii_241 = dollarQ_0_bachjlq201(X60Qii_240.fld_1);
              NB8 X60Qii_242 = eqQ_21_sysvq0asl(X60Qii_241, (string_0_sysvq0asl){
                .bytes_0 = 2318281922439044094ull, .more_0 = (&strlit_0_I14146458649739999792_tesnzev1h1)}
              );
              if  ((!X60Qii_242)) {
                {
                  string_0_sysvq0asl X60Qii_243 = dollarQ_0_bachjlq201(X60Qii_240.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_243);
                  nimStrDestroy(X60Qii_243);}}
              ;
              DType_0_dtyez3dct1 X60Qii_244 = dtype_0_bachjlq201(X60Qii_240.fld_1);
              if  ((!(X60Qii_244 == IL64(4)))) {
                {
                  string_0_sysvq0asl X60Qii_245 = dollarQ_0_bachjlq201(X60Qii_240.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_245);
                  nimStrDestroy(X60Qii_245);}}
              ;
              Backend_0_dis5o5k5u1 X60Qii_246 = backend_1_bachjlq201(X60Qii_240.fld_1);
              if  ((!(X60Qii_246 == (*X60Qii_2)))) {
                {
                  string_0_sysvq0asl X60Qii_247 = dollarQ_0_bachjlq201(X60Qii_240.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_247);
                  nimStrDestroy(X60Qii_247);}}
              ;
              nimStrDestroy(X60Qii_241);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_240);}
            {
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_248 = arange_3_funtz6gny(IL64(3), (*X60Qii_2));
              if  (X60Qii_248.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_64 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_248);
                exc_0_sysvq0asl = X60QexitExc_64;
                return X60Qii_248.fld_0;}
              ;
              string_0_sysvq0asl X60Qii_249 = dollarQ_0_bachjlq201(X60Qii_248.fld_1);
              NB8 X60Qii_250 = eqQ_21_sysvq0asl(X60Qii_249, (string_0_sysvq0asl){
                .bytes_0 = 2318281922439044094ull, .more_0 = (&strlit_0_I14146458649739999792_tesnzev1h1)}
              );
              if  ((!X60Qii_250)) {
                {
                  string_0_sysvq0asl X60Qii_251 = dollarQ_0_bachjlq201(X60Qii_248.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_251);
                  nimStrDestroy(X60Qii_251);}}
              ;
              DType_0_dtyez3dct1 X60Qii_252 = dtype_0_bachjlq201(X60Qii_248.fld_1);
              if  ((!(X60Qii_252 == IL64(4)))) {
                {
                  string_0_sysvq0asl X60Qii_253 = dollarQ_0_bachjlq201(X60Qii_248.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_253);
                  nimStrDestroy(X60Qii_253);}}
              ;
              Backend_0_dis5o5k5u1 X60Qii_254 = backend_1_bachjlq201(X60Qii_248.fld_1);
              if  ((!(X60Qii_254 == (*X60Qii_2)))) {
                {
                  string_0_sysvq0asl X60Qii_255 = dollarQ_0_bachjlq201(X60Qii_248.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_255);
                  nimStrDestroy(X60Qii_255);}}
              ;
              nimStrDestroy(X60Qii_249);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_248);}
            {
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_256 = arange_4_funtz6gny(IL64(3), IL64(1), (*X60Qii_2));
              if  (X60Qii_256.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_65 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_256);
                exc_0_sysvq0asl = X60QexitExc_65;
                return X60Qii_256.fld_0;}
              ;
              string_0_sysvq0asl X60Qii_257 = dollarQ_0_bachjlq201(X60Qii_256.fld_1);
              NB8 X60Qii_258 = eqQ_21_sysvq0asl(X60Qii_257, (string_0_sysvq0asl){
                .bytes_0 = 2318281922439044094ull, .more_0 = (&strlit_0_I14146458649739999792_tesnzev1h1)}
              );
              if  ((!X60Qii_258)) {
                {
                  string_0_sysvq0asl X60Qii_259 = dollarQ_0_bachjlq201(X60Qii_256.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_259);
                  nimStrDestroy(X60Qii_259);}}
              ;
              DType_0_dtyez3dct1 X60Qii_260 = dtype_0_bachjlq201(X60Qii_256.fld_1);
              if  ((!(X60Qii_260 == IL64(1)))) {
                {
                  string_0_sysvq0asl X60Qii_261 = dollarQ_0_bachjlq201(X60Qii_256.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_261);
                  nimStrDestroy(X60Qii_261);}}
              ;
              Backend_0_dis5o5k5u1 X60Qii_262 = backend_1_bachjlq201(X60Qii_256.fld_1);
              if  ((!(X60Qii_262 == (*X60Qii_2)))) {
                {
                  string_0_sysvq0asl X60Qii_263 = dollarQ_0_bachjlq201(X60Qii_256.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_263);
                  nimStrDestroy(X60Qii_263);}}
              ;
              nimStrDestroy(X60Qii_257);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_256);}
            {
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_264 = arange_0_funtz6gny(IL64(1), IL64(3), IL64(1), (*X60Qii_2));
              if  (X60Qii_264.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_66 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_264);
                exc_0_sysvq0asl = X60QexitExc_66;
                return X60Qii_264.fld_0;}
              ;
              string_0_sysvq0asl X60Qii_265 = dollarQ_0_bachjlq201(X60Qii_264.fld_1);
              NB8 X60Qii_266 = eqQ_21_sysvq0asl(X60Qii_265, (string_0_sysvq0asl){
                .bytes_0 = 26232286595865350ull, .more_0 = NIM_NIL}
              );
              if  ((!X60Qii_266)) {
                {
                  string_0_sysvq0asl X60Qii_267 = dollarQ_0_bachjlq201(X60Qii_264.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_267);
                  nimStrDestroy(X60Qii_267);}}
              ;
              DType_0_dtyez3dct1 X60Qii_268 = dtype_0_bachjlq201(X60Qii_264.fld_1);
              if  ((!(X60Qii_268 == IL64(4)))) {
                {
                  string_0_sysvq0asl X60Qii_269 = dollarQ_0_bachjlq201(X60Qii_264.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_269);
                  nimStrDestroy(X60Qii_269);}}
              ;
              Backend_0_dis5o5k5u1 X60Qii_270 = backend_1_bachjlq201(X60Qii_264.fld_1);
              if  ((!(X60Qii_270 == (*X60Qii_2)))) {
                {
                  string_0_sysvq0asl X60Qii_271 = dollarQ_0_bachjlq201(X60Qii_264.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_271);
                  nimStrDestroy(X60Qii_271);}}
              ;
              nimStrDestroy(X60Qii_265);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_264);}
            {
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_272 = arange_9_funtz6gny(3.0, (*X60Qii_2));
              if  (X60Qii_272.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_67 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_272);
                exc_0_sysvq0asl = X60QexitExc_67;
                return X60Qii_272.fld_0;}
              ;
              string_0_sysvq0asl X60Qii_273 = dollarQ_0_bachjlq201(X60Qii_272.fld_1);
              NB8 X60Qii_274 = eqQ_21_sysvq0asl(X60Qii_273, (string_0_sysvq0asl){
                .bytes_0 = 3539877892558183422ull, .more_0 = (&strlit_0_I1221787446034569482_tesnzev1h1)}
              );
              if  ((!X60Qii_274)) {
                {
                  string_0_sysvq0asl X60Qii_275 = dollarQ_0_bachjlq201(X60Qii_272.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_275);
                  nimStrDestroy(X60Qii_275);}}
              ;
              DType_0_dtyez3dct1 X60Qii_276 = dtype_0_bachjlq201(X60Qii_272.fld_1);
              if  ((!(X60Qii_276 == IL64(10)))) {
                {
                  string_0_sysvq0asl X60Qii_277 = dollarQ_0_bachjlq201(X60Qii_272.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_277);
                  nimStrDestroy(X60Qii_277);}}
              ;
              Backend_0_dis5o5k5u1 X60Qii_278 = backend_1_bachjlq201(X60Qii_272.fld_1);
              if  ((!(X60Qii_278 == (*X60Qii_2)))) {
                {
                  string_0_sysvq0asl X60Qii_279 = dollarQ_0_bachjlq201(X60Qii_272.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_279);
                  nimStrDestroy(X60Qii_279);}}
              ;
              nimStrDestroy(X60Qii_273);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_272);}}
          X60Qii_0 = ((NI64)(X60Qii_0 + IL64(1)));}
        X60Qii_1 = len_6_I43qjln_tesnzev1h1(X60Qx_189);
        if (!(X60Qii_0 < X60Qii_1)) break;}}
    ;
    X60Qii_3: ;}
  XC2QXB4Qlx_1: ;
  return IL64(0);}
ErrorCode_0_sysvq0asl beside_0_tesnzev1h1(void){
  X60Qt_0_IAarraySX42ackendX2e0X2edis5o5k5u1S2_tesnzev1h1 X60QconstRefTemp_0 = (X60Qt_0_IAarraySX42ackendX2e0X2edis5o5k5u1S2_tesnzev1h1){
    .a = {
      IL64(0), IL64(1)}}
  ;
  openArray_0_Ienkiky_tesnzev1h1 X60Qx_434 = toOpenArray_0_I58f9a11_tesnzev1h1((&X60QconstRefTemp_0));
  {
    NI64 X60Qii_280 = IL64(0);
    NI64 X60Qii_281 = len_6_I43qjln_tesnzev1h1(X60Qx_434);
    if  (X60Qii_280 < X60Qii_281) {
      while  (NIM_TRUE) {
        {
          Backend_0_dis5o5k5u1* X60Qii_282 = getQ_11_Iw52hyo1X60Qbody_0_tesnzev1h1(X60Qx_434, X60Qii_280);
          {
            X60Qt_0_IAarrayAfS64ZS2_ask5c81m5 X60QconstRefTemp_1 = (X60Qt_0_IAarrayAfS64ZS2_ask5c81m5){
              .a = {
                0.5, 1.5}}
            ;
            openArray_0_I8jqt5c1_ask5c81m5 X60Qii_284 = toOpenArray_0_I4t9o4d_ask5c81m5((&X60QconstRefTemp_1));
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_285 = asarray_1_Iun5roa1_tes0spfyb(X60Qii_284, IL64(9), (*X60Qii_282));
            if  (X60Qii_285.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_68 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_285);
              exc_0_sysvq0asl = X60QexitExc_68;
              return X60Qii_285.fld_0;}
            ;
            {
              X60Qt_0_IAarrayAfS64ZS2_ask5c81m5 X60QconstRefTemp_2 = (X60Qt_0_IAarrayAfS64ZS2_ask5c81m5){
                .a = {
                  1.0, 2.0}}
              ;
              openArray_0_I8jqt5c1_ask5c81m5 X60Qii_286 = toOpenArray_0_I4t9o4d_ask5c81m5((&X60QconstRefTemp_2));
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_287 = asarray_2_I1fyjng_ask5c81m5(X60Qii_286, X60Qii_285.fld_1);
              if  (X60Qii_287.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_69 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_287);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_285);
                exc_0_sysvq0asl = X60QexitExc_69;
                return X60Qii_287.fld_0;}
              ;
              string_0_sysvq0asl X60Qii_288 = dollarQ_0_bachjlq201(X60Qii_287.fld_1);
              NB8 X60Qii_289 = eqQ_21_sysvq0asl(X60Qii_288, (string_0_sysvq0asl){
                .bytes_0 = 3611935486596176894ull, .more_0 = (&strlit_0_I11639632757334463432_tesnzev1h1)}
              );
              if  ((!X60Qii_289)) {
                {
                  string_0_sysvq0asl X60Qii_290 = dollarQ_0_bachjlq201(X60Qii_287.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_290);
                  nimStrDestroy(X60Qii_290);}}
              ;
              DType_0_dtyez3dct1 X60Qii_291 = dtype_0_bachjlq201(X60Qii_287.fld_1);
              if  ((!(X60Qii_291 == IL64(9)))) {
                {
                  string_0_sysvq0asl X60Qii_292 = dollarQ_0_bachjlq201(X60Qii_287.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_292);
                  nimStrDestroy(X60Qii_292);}}
              ;
              Backend_0_dis5o5k5u1 X60Qii_293 = backend_1_bachjlq201(X60Qii_287.fld_1);
              if  ((!(X60Qii_293 == (*X60Qii_282)))) {
                {
                  string_0_sysvq0asl X60Qii_294 = dollarQ_0_bachjlq201(X60Qii_287.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_294);
                  nimStrDestroy(X60Qii_294);}}
              ;
              nimStrDestroy(X60Qii_288);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_287);}
            {
              X60Qt_0_IAarrayAR0AiS64ZS2ZS1_tesnzev1h1 X60QconstRefTemp_3 = (X60Qt_0_IAarrayAR0AiS64ZS2ZS1_tesnzev1h1){
                .a = {
                  (X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
                    .a = {
                      IL64(1), IL64(2)}}}}
              ;
              openArray_0_Iztnliv_tes5qf0171 X60Qii_295 = toOpenArray_0_Ixop3l2_tesnzev1h1((&X60QconstRefTemp_3));
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_296 = asarray_2_I1j5w2i_tesnzev1h1(X60Qii_295, X60Qii_285.fld_1);
              if  (X60Qii_296.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_70 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_296);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_285);
                exc_0_sysvq0asl = X60QexitExc_70;
                return X60Qii_296.fld_0;}
              ;
              string_0_sysvq0asl X60Qii_297 = dollarQ_0_bachjlq201(X60Qii_296.fld_1);
              NB8 X60Qii_298 = eqQ_21_sysvq0asl(X60Qii_297, (string_0_sysvq0asl){
                .bytes_0 = 2318280883143662590ull, .more_0 = (&strlit_0_I2946361157156566810_tesnzev1h1)}
              );
              if  ((!X60Qii_298)) {
                {
                  string_0_sysvq0asl X60Qii_299 = dollarQ_0_bachjlq201(X60Qii_296.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_299);
                  nimStrDestroy(X60Qii_299);}}
              ;
              DType_0_dtyez3dct1 X60Qii_300 = dtype_0_bachjlq201(X60Qii_296.fld_1);
              if  ((!(X60Qii_300 == IL64(9)))) {
                {
                  string_0_sysvq0asl X60Qii_301 = dollarQ_0_bachjlq201(X60Qii_296.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_301);
                  nimStrDestroy(X60Qii_301);}}
              ;
              Backend_0_dis5o5k5u1 X60Qii_302 = backend_1_bachjlq201(X60Qii_296.fld_1);
              if  ((!(X60Qii_302 == (*X60Qii_282)))) {
                {
                  string_0_sysvq0asl X60Qii_303 = dollarQ_0_bachjlq201(X60Qii_296.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_303);
                  nimStrDestroy(X60Qii_303);}}
              ;
              nimStrDestroy(X60Qii_297);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_296);}
            {
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_304 = asarray_8_funtz6gny(IL64(3), X60Qii_285.fld_1);
              if  (X60Qii_304.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_71 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_304);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_285);
                exc_0_sysvq0asl = X60QexitExc_71;
                return X60Qii_304.fld_0;}
              ;
              string_0_sysvq0asl X60Qii_305 = dollarQ_0_bachjlq201(X60Qii_304.fld_1);
              NB8 X60Qii_306 = eqQ_21_sysvq0asl(X60Qii_305, (string_0_sysvq0asl){
                .bytes_0 = 808334083ull, .more_0 = NIM_NIL}
              );
              if  ((!X60Qii_306)) {
                {
                  string_0_sysvq0asl X60Qii_307 = dollarQ_0_bachjlq201(X60Qii_304.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_307);
                  nimStrDestroy(X60Qii_307);}}
              ;
              DType_0_dtyez3dct1 X60Qii_308 = dtype_0_bachjlq201(X60Qii_304.fld_1);
              if  ((!(X60Qii_308 == IL64(9)))) {
                {
                  string_0_sysvq0asl X60Qii_309 = dollarQ_0_bachjlq201(X60Qii_304.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_309);
                  nimStrDestroy(X60Qii_309);}}
              ;
              Backend_0_dis5o5k5u1 X60Qii_310 = backend_1_bachjlq201(X60Qii_304.fld_1);
              if  ((!(X60Qii_310 == (*X60Qii_282)))) {
                {
                  string_0_sysvq0asl X60Qii_311 = dollarQ_0_bachjlq201(X60Qii_304.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_311);
                  nimStrDestroy(X60Qii_311);}}
              ;
              nimStrDestroy(X60Qii_305);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_304);}
            {
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_312 = asarray_5_funtz6gny(3.5, X60Qii_285.fld_1);
              if  (X60Qii_312.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_72 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_312);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_285);
                exc_0_sysvq0asl = X60QexitExc_72;
                return X60Qii_312.fld_0;}
              ;
              string_0_sysvq0asl X60Qii_313 = dollarQ_0_bachjlq201(X60Qii_312.fld_1);
              NB8 X60Qii_314 = eqQ_21_sysvq0asl(X60Qii_313, (string_0_sysvq0asl){
                .bytes_0 = 892220163ull, .more_0 = NIM_NIL}
              );
              if  ((!X60Qii_314)) {
                {
                  string_0_sysvq0asl X60Qii_315 = dollarQ_0_bachjlq201(X60Qii_312.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_315);
                  nimStrDestroy(X60Qii_315);}}
              ;
              DType_0_dtyez3dct1 X60Qii_316 = dtype_0_bachjlq201(X60Qii_312.fld_1);
              if  ((!(X60Qii_316 == IL64(9)))) {
                {
                  string_0_sysvq0asl X60Qii_317 = dollarQ_0_bachjlq201(X60Qii_312.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_317);
                  nimStrDestroy(X60Qii_317);}}
              ;
              Backend_0_dis5o5k5u1 X60Qii_318 = backend_1_bachjlq201(X60Qii_312.fld_1);
              if  ((!(X60Qii_318 == (*X60Qii_282)))) {
                {
                  string_0_sysvq0asl X60Qii_319 = dollarQ_0_bachjlq201(X60Qii_312.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_319);
                  nimStrDestroy(X60Qii_319);}}
              ;
              nimStrDestroy(X60Qii_313);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_312);}
            {
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_320 = asarray_11_funtz6gny(NIM_TRUE, X60Qii_285.fld_1);
              if  (X60Qii_320.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_73 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_320);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_285);
                exc_0_sysvq0asl = X60QexitExc_73;
                return X60Qii_320.fld_0;}
              ;
              string_0_sysvq0asl X60Qii_321 = dollarQ_0_bachjlq201(X60Qii_320.fld_1);
              NB8 X60Qii_322 = eqQ_21_sysvq0asl(X60Qii_321, (string_0_sysvq0asl){
                .bytes_0 = 808333571ull, .more_0 = NIM_NIL}
              );
              if  ((!X60Qii_322)) {
                {
                  string_0_sysvq0asl X60Qii_323 = dollarQ_0_bachjlq201(X60Qii_320.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_323);
                  nimStrDestroy(X60Qii_323);}}
              ;
              DType_0_dtyez3dct1 X60Qii_324 = dtype_0_bachjlq201(X60Qii_320.fld_1);
              if  ((!(X60Qii_324 == IL64(9)))) {
                {
                  string_0_sysvq0asl X60Qii_325 = dollarQ_0_bachjlq201(X60Qii_320.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_325);
                  nimStrDestroy(X60Qii_325);}}
              ;
              Backend_0_dis5o5k5u1 X60Qii_326 = backend_1_bachjlq201(X60Qii_320.fld_1);
              if  ((!(X60Qii_326 == (*X60Qii_282)))) {
                {
                  string_0_sysvq0asl X60Qii_327 = dollarQ_0_bachjlq201(X60Qii_320.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_327);
                  nimStrDestroy(X60Qii_327);}}
              ;
              nimStrDestroy(X60Qii_321);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_320);}
            {
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_328 = arange_3_funtz6gny(IL64(2), IL64(0));
              if  (X60Qii_328.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_74 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_328);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_285);
                exc_0_sysvq0asl = X60QexitExc_74;
                return X60Qii_328.fld_0;}
              ;
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_329 = asarray_20_funtz6gny(X60Qii_328.fld_1, X60Qii_285.fld_1);
              if  (X60Qii_329.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_75 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_329);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_328);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_285);
                exc_0_sysvq0asl = X60QexitExc_75;
                return X60Qii_329.fld_0;}
              ;
              string_0_sysvq0asl X60Qii_330 = dollarQ_0_bachjlq201(X60Qii_329.fld_1);
              NB8 X60Qii_331 = eqQ_21_sysvq0asl(X60Qii_330, (string_0_sysvq0asl){
                .bytes_0 = 3539877892558183422ull, .more_0 = (&strlit_0_I9137896499523766612_tesnzev1h1)}
              );
              if  ((!X60Qii_331)) {
                {
                  string_0_sysvq0asl X60Qii_332 = dollarQ_0_bachjlq201(X60Qii_329.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_332);
                  nimStrDestroy(X60Qii_332);}}
              ;
              DType_0_dtyez3dct1 X60Qii_333 = dtype_0_bachjlq201(X60Qii_329.fld_1);
              if  ((!(X60Qii_333 == IL64(9)))) {
                {
                  string_0_sysvq0asl X60Qii_334 = dollarQ_0_bachjlq201(X60Qii_329.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_334);
                  nimStrDestroy(X60Qii_334);}}
              ;
              Backend_0_dis5o5k5u1 X60Qii_335 = backend_1_bachjlq201(X60Qii_329.fld_1);
              if  ((!(X60Qii_335 == (*X60Qii_282)))) {
                {
                  string_0_sysvq0asl X60Qii_336 = dollarQ_0_bachjlq201(X60Qii_329.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_336);
                  nimStrDestroy(X60Qii_336);}}
              ;
              nimStrDestroy(X60Qii_330);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_329);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_328);}
            {
              X60Qt_0_IAarrayAiS64ZS2_ans73xenm X60QconstRefTemp_4 = (X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
                .a = {
                  IL64(1), IL64(2)}}
              ;
              openArray_0_Ij9i6zj_alg6wab0a X60Qii_337 = toOpenArray_0_Iatvttu1_logcha8zn1((&X60QconstRefTemp_4));
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_338 = zeros_2_funtz6gny(X60Qii_337, X60Qii_285.fld_1);
              if  (X60Qii_338.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_76 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_338);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_285);
                exc_0_sysvq0asl = X60QexitExc_76;
                return X60Qii_338.fld_0;}
              ;
              string_0_sysvq0asl X60Qii_339 = dollarQ_0_bachjlq201(X60Qii_338.fld_1);
              NB8 X60Qii_340 = eqQ_21_sysvq0asl(X60Qii_339, (string_0_sysvq0asl){
                .bytes_0 = 2318280883126885374ull, .more_0 = (&strlit_0_I15893279347916475705_tesnzev1h1)}
              );
              if  ((!X60Qii_340)) {
                {
                  string_0_sysvq0asl X60Qii_341 = dollarQ_0_bachjlq201(X60Qii_338.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_341);
                  nimStrDestroy(X60Qii_341);}}
              ;
              DType_0_dtyez3dct1 X60Qii_342 = dtype_0_bachjlq201(X60Qii_338.fld_1);
              if  ((!(X60Qii_342 == IL64(9)))) {
                {
                  string_0_sysvq0asl X60Qii_343 = dollarQ_0_bachjlq201(X60Qii_338.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_343);
                  nimStrDestroy(X60Qii_343);}}
              ;
              Backend_0_dis5o5k5u1 X60Qii_344 = backend_1_bachjlq201(X60Qii_338.fld_1);
              if  ((!(X60Qii_344 == (*X60Qii_282)))) {
                {
                  string_0_sysvq0asl X60Qii_345 = dollarQ_0_bachjlq201(X60Qii_338.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_345);
                  nimStrDestroy(X60Qii_345);}}
              ;
              nimStrDestroy(X60Qii_339);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_338);}
            {
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_346 = zeros_5_funtz6gny(IL64(2), X60Qii_285.fld_1);
              if  (X60Qii_346.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_77 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_346);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_285);
                exc_0_sysvq0asl = X60QexitExc_77;
                return X60Qii_346.fld_0;}
              ;
              string_0_sysvq0asl X60Qii_347 = dollarQ_0_bachjlq201(X60Qii_346.fld_1);
              NB8 X60Qii_348 = eqQ_21_sysvq0asl(X60Qii_347, (string_0_sysvq0asl){
                .bytes_0 = 3467820298520255486ull, .more_0 = (&strlit_0_I45570820048121605_tesnzev1h1)}
              );
              if  ((!X60Qii_348)) {
                {
                  string_0_sysvq0asl X60Qii_349 = dollarQ_0_bachjlq201(X60Qii_346.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_349);
                  nimStrDestroy(X60Qii_349);}}
              ;
              DType_0_dtyez3dct1 X60Qii_350 = dtype_0_bachjlq201(X60Qii_346.fld_1);
              if  ((!(X60Qii_350 == IL64(9)))) {
                {
                  string_0_sysvq0asl X60Qii_351 = dollarQ_0_bachjlq201(X60Qii_346.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_351);
                  nimStrDestroy(X60Qii_351);}}
              ;
              Backend_0_dis5o5k5u1 X60Qii_352 = backend_1_bachjlq201(X60Qii_346.fld_1);
              if  ((!(X60Qii_352 == (*X60Qii_282)))) {
                {
                  string_0_sysvq0asl X60Qii_353 = dollarQ_0_bachjlq201(X60Qii_346.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_353);
                  nimStrDestroy(X60Qii_353);}}
              ;
              nimStrDestroy(X60Qii_347);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_346);}
            {
              X60Qt_0_IAarrayAiS64ZS1_ans73xenm X60QconstRefTemp_5 = (X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
                .a = {
                  IL64(2)}}
              ;
              openArray_0_Ij9i6zj_alg6wab0a X60Qii_354 = toOpenArray_0_I55vxv1_elef3abwb1((&X60QconstRefTemp_5));
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_355 = ones_2_funtz6gny(X60Qii_354, X60Qii_285.fld_1);
              if  (X60Qii_355.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_78 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_355);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_285);
                exc_0_sysvq0asl = X60QexitExc_78;
                return X60Qii_355.fld_0;}
              ;
              string_0_sysvq0asl X60Qii_356 = dollarQ_0_bachjlq201(X60Qii_355.fld_1);
              NB8 X60Qii_357 = eqQ_21_sysvq0asl(X60Qii_356, (string_0_sysvq0asl){
                .bytes_0 = 3539877892558248958ull, .more_0 = (&strlit_0_I2749894370198401007_tesnzev1h1)}
              );
              if  ((!X60Qii_357)) {
                {
                  string_0_sysvq0asl X60Qii_358 = dollarQ_0_bachjlq201(X60Qii_355.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_358);
                  nimStrDestroy(X60Qii_358);}}
              ;
              DType_0_dtyez3dct1 X60Qii_359 = dtype_0_bachjlq201(X60Qii_355.fld_1);
              if  ((!(X60Qii_359 == IL64(9)))) {
                {
                  string_0_sysvq0asl X60Qii_360 = dollarQ_0_bachjlq201(X60Qii_355.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_360);
                  nimStrDestroy(X60Qii_360);}}
              ;
              Backend_0_dis5o5k5u1 X60Qii_361 = backend_1_bachjlq201(X60Qii_355.fld_1);
              if  ((!(X60Qii_361 == (*X60Qii_282)))) {
                {
                  string_0_sysvq0asl X60Qii_362 = dollarQ_0_bachjlq201(X60Qii_355.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_362);
                  nimStrDestroy(X60Qii_362);}}
              ;
              nimStrDestroy(X60Qii_356);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_355);}
            {
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_363 = ones_5_funtz6gny(IL64(2), X60Qii_285.fld_1);
              if  (X60Qii_363.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_79 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_363);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_285);
                exc_0_sysvq0asl = X60QexitExc_79;
                return X60Qii_363.fld_0;}
              ;
              string_0_sysvq0asl X60Qii_364 = dollarQ_0_bachjlq201(X60Qii_363.fld_1);
              NB8 X60Qii_365 = eqQ_21_sysvq0asl(X60Qii_364, (string_0_sysvq0asl){
                .bytes_0 = 3539877892558248958ull, .more_0 = (&strlit_0_I2749894370198401007_tesnzev1h1)}
              );
              if  ((!X60Qii_365)) {
                {
                  string_0_sysvq0asl X60Qii_366 = dollarQ_0_bachjlq201(X60Qii_363.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_366);
                  nimStrDestroy(X60Qii_366);}}
              ;
              DType_0_dtyez3dct1 X60Qii_367 = dtype_0_bachjlq201(X60Qii_363.fld_1);
              if  ((!(X60Qii_367 == IL64(9)))) {
                {
                  string_0_sysvq0asl X60Qii_368 = dollarQ_0_bachjlq201(X60Qii_363.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_368);
                  nimStrDestroy(X60Qii_368);}}
              ;
              Backend_0_dis5o5k5u1 X60Qii_369 = backend_1_bachjlq201(X60Qii_363.fld_1);
              if  ((!(X60Qii_369 == (*X60Qii_282)))) {
                {
                  string_0_sysvq0asl X60Qii_370 = dollarQ_0_bachjlq201(X60Qii_363.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_370);
                  nimStrDestroy(X60Qii_370);}}
              ;
              nimStrDestroy(X60Qii_364);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_363);}
            {
              X60Qt_0_IAarrayAiS64ZS1_ans73xenm X60QconstRefTemp_6 = (X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
                .a = {
                  IL64(2)}}
              ;
              openArray_0_Ij9i6zj_alg6wab0a X60Qii_371 = toOpenArray_0_I55vxv1_elef3abwb1((&X60QconstRefTemp_6));
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_372 = empty_2_funtz6gny(X60Qii_371, X60Qii_285.fld_1);
              if  (X60Qii_372.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_80 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_372);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_285);
                exc_0_sysvq0asl = X60QexitExc_80;
                return X60Qii_372.fld_0;}
              ;
              string_0_sysvq0asl X60Qii_373 = dollarQ_0_bachjlq201(X60Qii_372.fld_1);
              NB8 X60Qii_374 = eqQ_21_sysvq0asl(X60Qii_373, (string_0_sysvq0asl){
                .bytes_0 = 3467820298520255486ull, .more_0 = (&strlit_0_I45570820048121605_tesnzev1h1)}
              );
              if  ((!X60Qii_374)) {
                {
                  string_0_sysvq0asl X60Qii_375 = dollarQ_0_bachjlq201(X60Qii_372.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_375);
                  nimStrDestroy(X60Qii_375);}}
              ;
              DType_0_dtyez3dct1 X60Qii_376 = dtype_0_bachjlq201(X60Qii_372.fld_1);
              if  ((!(X60Qii_376 == IL64(9)))) {
                {
                  string_0_sysvq0asl X60Qii_377 = dollarQ_0_bachjlq201(X60Qii_372.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_377);
                  nimStrDestroy(X60Qii_377);}}
              ;
              Backend_0_dis5o5k5u1 X60Qii_378 = backend_1_bachjlq201(X60Qii_372.fld_1);
              if  ((!(X60Qii_378 == (*X60Qii_282)))) {
                {
                  string_0_sysvq0asl X60Qii_379 = dollarQ_0_bachjlq201(X60Qii_372.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_379);
                  nimStrDestroy(X60Qii_379);}}
              ;
              nimStrDestroy(X60Qii_373);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_372);}
            {
              X60Qt_0_IAarrayAiS64ZS1_ans73xenm X60QconstRefTemp_7 = (X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
                .a = {
                  IL64(2)}}
              ;
              openArray_0_Ij9i6zj_alg6wab0a X60Qii_380 = toOpenArray_0_I55vxv1_elef3abwb1((&X60QconstRefTemp_7));
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_381 = full_5_funtz6gny(X60Qii_380, IL64(7), X60Qii_285.fld_1);
              if  (X60Qii_381.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_81 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_381);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_285);
                exc_0_sysvq0asl = X60QexitExc_81;
                return X60Qii_381.fld_0;}
              ;
              string_0_sysvq0asl X60Qii_382 = dollarQ_0_bachjlq201(X60Qii_381.fld_1);
              NB8 X60Qii_383 = eqQ_21_sysvq0asl(X60Qii_382, (string_0_sysvq0asl){
                .bytes_0 = 3972223456786209790ull, .more_0 = (&strlit_0_I13923208942636768591_tesnzev1h1)}
              );
              if  ((!X60Qii_383)) {
                {
                  string_0_sysvq0asl X60Qii_384 = dollarQ_0_bachjlq201(X60Qii_381.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_384);
                  nimStrDestroy(X60Qii_384);}}
              ;
              DType_0_dtyez3dct1 X60Qii_385 = dtype_0_bachjlq201(X60Qii_381.fld_1);
              if  ((!(X60Qii_385 == IL64(9)))) {
                {
                  string_0_sysvq0asl X60Qii_386 = dollarQ_0_bachjlq201(X60Qii_381.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_386);
                  nimStrDestroy(X60Qii_386);}}
              ;
              Backend_0_dis5o5k5u1 X60Qii_387 = backend_1_bachjlq201(X60Qii_381.fld_1);
              if  ((!(X60Qii_387 == (*X60Qii_282)))) {
                {
                  string_0_sysvq0asl X60Qii_388 = dollarQ_0_bachjlq201(X60Qii_381.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_388);
                  nimStrDestroy(X60Qii_388);}}
              ;
              nimStrDestroy(X60Qii_382);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_381);}
            {
              X60Qt_0_IAarrayAiS64ZS1_ans73xenm X60QconstRefTemp_8 = (X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
                .a = {
                  IL64(2)}}
              ;
              openArray_0_Ij9i6zj_alg6wab0a X60Qii_389 = toOpenArray_0_I55vxv1_elef3abwb1((&X60QconstRefTemp_8));
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_390 = full_2_funtz6gny(X60Qii_389, 0.5, X60Qii_285.fld_1);
              if  (X60Qii_390.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_82 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_390);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_285);
                exc_0_sysvq0asl = X60QexitExc_82;
                return X60Qii_390.fld_0;}
              ;
              string_0_sysvq0asl X60Qii_391 = dollarQ_0_bachjlq201(X60Qii_390.fld_1);
              NB8 X60Qii_392 = eqQ_21_sysvq0asl(X60Qii_391, (string_0_sysvq0asl){
                .bytes_0 = 3467820319995091966ull, .more_0 = (&strlit_0_I14034432591181847455_tesnzev1h1)}
              );
              if  ((!X60Qii_392)) {
                {
                  string_0_sysvq0asl X60Qii_393 = dollarQ_0_bachjlq201(X60Qii_390.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_393);
                  nimStrDestroy(X60Qii_393);}}
              ;
              DType_0_dtyez3dct1 X60Qii_394 = dtype_0_bachjlq201(X60Qii_390.fld_1);
              if  ((!(X60Qii_394 == IL64(9)))) {
                {
                  string_0_sysvq0asl X60Qii_395 = dollarQ_0_bachjlq201(X60Qii_390.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_395);
                  nimStrDestroy(X60Qii_395);}}
              ;
              Backend_0_dis5o5k5u1 X60Qii_396 = backend_1_bachjlq201(X60Qii_390.fld_1);
              if  ((!(X60Qii_396 == (*X60Qii_282)))) {
                {
                  string_0_sysvq0asl X60Qii_397 = dollarQ_0_bachjlq201(X60Qii_390.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_397);
                  nimStrDestroy(X60Qii_397);}}
              ;
              nimStrDestroy(X60Qii_391);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_390);}
            {
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_398 = arange_5_funtz6gny(IL64(2), X60Qii_285.fld_1);
              if  (X60Qii_398.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_83 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_398);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_285);
                exc_0_sysvq0asl = X60QexitExc_83;
                return X60Qii_398.fld_0;}
              ;
              string_0_sysvq0asl X60Qii_399 = dollarQ_0_bachjlq201(X60Qii_398.fld_1);
              NB8 X60Qii_400 = eqQ_21_sysvq0asl(X60Qii_399, (string_0_sysvq0asl){
                .bytes_0 = 3539877892558183422ull, .more_0 = (&strlit_0_I9137896499523766612_tesnzev1h1)}
              );
              if  ((!X60Qii_400)) {
                {
                  string_0_sysvq0asl X60Qii_401 = dollarQ_0_bachjlq201(X60Qii_398.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_401);
                  nimStrDestroy(X60Qii_401);}}
              ;
              DType_0_dtyez3dct1 X60Qii_402 = dtype_0_bachjlq201(X60Qii_398.fld_1);
              if  ((!(X60Qii_402 == IL64(9)))) {
                {
                  string_0_sysvq0asl X60Qii_403 = dollarQ_0_bachjlq201(X60Qii_398.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_403);
                  nimStrDestroy(X60Qii_403);}}
              ;
              Backend_0_dis5o5k5u1 X60Qii_404 = backend_1_bachjlq201(X60Qii_398.fld_1);
              if  ((!(X60Qii_404 == (*X60Qii_282)))) {
                {
                  string_0_sysvq0asl X60Qii_405 = dollarQ_0_bachjlq201(X60Qii_398.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_405);
                  nimStrDestroy(X60Qii_405);}}
              ;
              nimStrDestroy(X60Qii_399);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_398);}
            {
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_406 = arange_2_funtz6gny(IL64(1), IL64(3), IL64(1), X60Qii_285.fld_1);
              if  (X60Qii_406.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_84 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_406);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_285);
                exc_0_sysvq0asl = X60QexitExc_84;
                return X60Qii_406.fld_0;}
              ;
              string_0_sysvq0asl X60Qii_407 = dollarQ_0_bachjlq201(X60Qii_406.fld_1);
              NB8 X60Qii_408 = eqQ_21_sysvq0asl(X60Qii_407, (string_0_sysvq0asl){
                .bytes_0 = 3611935486596176894ull, .more_0 = (&strlit_0_I11639632757334463432_tesnzev1h1)}
              );
              if  ((!X60Qii_408)) {
                {
                  string_0_sysvq0asl X60Qii_409 = dollarQ_0_bachjlq201(X60Qii_406.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_409);
                  nimStrDestroy(X60Qii_409);}}
              ;
              DType_0_dtyez3dct1 X60Qii_410 = dtype_0_bachjlq201(X60Qii_406.fld_1);
              if  ((!(X60Qii_410 == IL64(9)))) {
                {
                  string_0_sysvq0asl X60Qii_411 = dollarQ_0_bachjlq201(X60Qii_406.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_411);
                  nimStrDestroy(X60Qii_411);}}
              ;
              Backend_0_dis5o5k5u1 X60Qii_412 = backend_1_bachjlq201(X60Qii_406.fld_1);
              if  ((!(X60Qii_412 == (*X60Qii_282)))) {
                {
                  string_0_sysvq0asl X60Qii_413 = dollarQ_0_bachjlq201(X60Qii_406.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_413);
                  nimStrDestroy(X60Qii_413);}}
              ;
              nimStrDestroy(X60Qii_407);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_406);}
            {
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_414 = arange_8_funtz6gny(0.0, 1.0, 0.5, X60Qii_285.fld_1);
              if  (X60Qii_414.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_85 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_414);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_285);
                exc_0_sysvq0asl = X60QexitExc_85;
                return X60Qii_414.fld_0;}
              ;
              string_0_sysvq0asl X60Qii_415 = dollarQ_0_bachjlq201(X60Qii_414.fld_1);
              NB8 X60Qii_416 = eqQ_21_sysvq0asl(X60Qii_415, (string_0_sysvq0asl){
                .bytes_0 = 3467820298520255486ull, .more_0 = (&strlit_0_I42751672233956276_tesnzev1h1)}
              );
              if  ((!X60Qii_416)) {
                {
                  string_0_sysvq0asl X60Qii_417 = dollarQ_0_bachjlq201(X60Qii_414.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_417);
                  nimStrDestroy(X60Qii_417);}}
              ;
              DType_0_dtyez3dct1 X60Qii_418 = dtype_0_bachjlq201(X60Qii_414.fld_1);
              if  ((!(X60Qii_418 == IL64(9)))) {
                {
                  string_0_sysvq0asl X60Qii_419 = dollarQ_0_bachjlq201(X60Qii_414.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_419);
                  nimStrDestroy(X60Qii_419);}}
              ;
              Backend_0_dis5o5k5u1 X60Qii_420 = backend_1_bachjlq201(X60Qii_414.fld_1);
              if  ((!(X60Qii_420 == (*X60Qii_282)))) {
                {
                  string_0_sysvq0asl X60Qii_421 = dollarQ_0_bachjlq201(X60Qii_414.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_421);
                  nimStrDestroy(X60Qii_421);}}
              ;
              nimStrDestroy(X60Qii_415);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_414);}
            {
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_422 = linspace_2_funtz6gny(0.0, 1.0, IL64(3), NIM_TRUE, X60Qii_285.fld_1);
              if  (X60Qii_422.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_86 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_422);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_285);
                exc_0_sysvq0asl = X60QexitExc_86;
                return X60Qii_422.fld_0;}
              ;
              string_0_sysvq0asl X60Qii_423 = dollarQ_0_bachjlq201(X60Qii_422.fld_1);
              NB8 X60Qii_424 = eqQ_21_sysvq0asl(X60Qii_423, (string_0_sysvq0asl){
                .bytes_0 = 3467820298520255486ull, .more_0 = (&strlit_0_I17453986768416375021_tesnzev1h1)}
              );
              if  ((!X60Qii_424)) {
                {
                  string_0_sysvq0asl X60Qii_425 = dollarQ_0_bachjlq201(X60Qii_422.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_425);
                  nimStrDestroy(X60Qii_425);}}
              ;
              DType_0_dtyez3dct1 X60Qii_426 = dtype_0_bachjlq201(X60Qii_422.fld_1);
              if  ((!(X60Qii_426 == IL64(9)))) {
                {
                  string_0_sysvq0asl X60Qii_427 = dollarQ_0_bachjlq201(X60Qii_422.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_427);
                  nimStrDestroy(X60Qii_427);}}
              ;
              Backend_0_dis5o5k5u1 X60Qii_428 = backend_1_bachjlq201(X60Qii_422.fld_1);
              if  ((!(X60Qii_428 == (*X60Qii_282)))) {
                {
                  string_0_sysvq0asl X60Qii_429 = dollarQ_0_bachjlq201(X60Qii_422.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_429);
                  nimStrDestroy(X60Qii_429);}}
              ;
              nimStrDestroy(X60Qii_423);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_422);}
            {
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_430 = eye_2_funtz6gny(IL64(2), ((NI64)(IL64(-9223372036854775807) - IL64(1))), IL64(0), X60Qii_285.fld_1);
              if  (X60Qii_430.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_87 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_430);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_285);
                exc_0_sysvq0asl = X60QexitExc_87;
                return X60Qii_430.fld_0;}
              ;
              string_0_sysvq0asl X60Qii_431 = dollarQ_0_bachjlq201(X60Qii_430.fld_1);
              NB8 X60Qii_432 = eqQ_21_sysvq0asl(X60Qii_431, (string_0_sysvq0asl){
                .bytes_0 = 2318280883143662590ull, .more_0 = (&strlit_0_I818863794540281327_tesnzev1h1)}
              );
              if  ((!X60Qii_432)) {
                {
                  string_0_sysvq0asl X60Qii_433 = dollarQ_0_bachjlq201(X60Qii_430.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_433);
                  nimStrDestroy(X60Qii_433);}}
              ;
              DType_0_dtyez3dct1 X60Qii_434 = dtype_0_bachjlq201(X60Qii_430.fld_1);
              if  ((!(X60Qii_434 == IL64(9)))) {
                {
                  string_0_sysvq0asl X60Qii_435 = dollarQ_0_bachjlq201(X60Qii_430.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_435);
                  nimStrDestroy(X60Qii_435);}}
              ;
              Backend_0_dis5o5k5u1 X60Qii_436 = backend_1_bachjlq201(X60Qii_430.fld_1);
              if  ((!(X60Qii_436 == (*X60Qii_282)))) {
                {
                  string_0_sysvq0asl X60Qii_437 = dollarQ_0_bachjlq201(X60Qii_430.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_437);
                  nimStrDestroy(X60Qii_437);}}
              ;
              nimStrDestroy(X60Qii_431);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_430);}
            {
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_438 = eye_2_funtz6gny(IL64(1), IL64(2), IL64(1), X60Qii_285.fld_1);
              if  (X60Qii_438.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_88 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_438);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_285);
                exc_0_sysvq0asl = X60QexitExc_88;
                return X60Qii_438.fld_0;}
              ;
              string_0_sysvq0asl X60Qii_439 = dollarQ_0_bachjlq201(X60Qii_438.fld_1);
              NB8 X60Qii_440 = eqQ_21_sysvq0asl(X60Qii_439, (string_0_sysvq0asl){
                .bytes_0 = 2318280883126885374ull, .more_0 = (&strlit_0_I10387054780740051198_tesnzev1h1)}
              );
              if  ((!X60Qii_440)) {
                {
                  string_0_sysvq0asl X60Qii_441 = dollarQ_0_bachjlq201(X60Qii_438.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_441);
                  nimStrDestroy(X60Qii_441);}}
              ;
              DType_0_dtyez3dct1 X60Qii_442 = dtype_0_bachjlq201(X60Qii_438.fld_1);
              if  ((!(X60Qii_442 == IL64(9)))) {
                {
                  string_0_sysvq0asl X60Qii_443 = dollarQ_0_bachjlq201(X60Qii_438.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_443);
                  nimStrDestroy(X60Qii_443);}}
              ;
              Backend_0_dis5o5k5u1 X60Qii_444 = backend_1_bachjlq201(X60Qii_438.fld_1);
              if  ((!(X60Qii_444 == (*X60Qii_282)))) {
                {
                  string_0_sysvq0asl X60Qii_445 = dollarQ_0_bachjlq201(X60Qii_438.fld_1);
                  failedAssertImpl_0_assy765wm(X60Qii_445);
                  nimStrDestroy(X60Qii_445);}}
              ;
              nimStrDestroy(X60Qii_439);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_438);}
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qii_285);}
          X60Qii_280 = ((NI64)(X60Qii_280 + IL64(1)));}
        X60Qii_281 = len_6_I43qjln_tesnzev1h1(X60Qx_434);
        if (!(X60Qii_280 < X60Qii_281)) break;}}
    ;
    X60Qii_283: ;}
  XC2QXB4Qlx_1: ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm x_101 = arange_3_funtz6gny(IL64(3), IL64(0));
  if  (x_101.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_89 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_101);
    exc_0_sysvq0asl = X60QexitExc_89;
    return x_101.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_577 = asarray_20_funtz6gny(x_101.fld_1, x_101.fld_1);
  if  (X60Qx_577.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_90 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_577);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_101);
    exc_0_sysvq0asl = X60QexitExc_90;
    return X60Qx_577.fld_0;}
  ;
  NB8 X60Qx_578 = sharesMemory_0_bachjlq201(x_101.fld_1, X60Qx_577.fld_1);
  if  ((!X60Qx_578)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  NB8 failed_7 = NIM_FALSE;
  ErrorCode_0_sysvq0asl X60Qcode_8;
  {
    {
      X60Qt_0_IAarrayAfS64ZS1_ask8eew22 X60QconstRefTemp_9 = (X60Qt_0_IAarrayAfS64ZS1_ask8eew22){
        .a = {
          1.5}}
      ;
      openArray_0_I8jqt5c1_ask5c81m5 X60Qx_579 = toOpenArray_0_I2clu8h1_tesj9bdp71((&X60QconstRefTemp_9));
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_580 = asarray_2_I1fyjng_ask5c81m5(X60Qx_579, x_101.fld_1);
      if  (X60Qx_580.fld_0) {
        X60Qcode_8 = X60Qx_580.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_91 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_580);
        exc_0_sysvq0asl = X60QexitExc_91;
        goto X60Qexlab_0;}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_580);}}
  goto X60Qexend_1;
  X60Qexlab_0: ;
  {
    {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_8 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesnzev1h1(exc_0_sysvq0asl);
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesnzev1h1(exc_0_sysvq0asl);
      exc_0_sysvq0asl = NIM_NIL;
      if  ((!(X60Qerr_8 != NIM_NIL))) {
        goto XC2QXB4Qcl_24;}
      ;
      XC2QXB4Qcz_25: ;
      NB8 X60Qxc_15;
      Rtti_0_sysvq0asl* X60QvtableTemp_7;
      if  (((void*)X60Qerr_8) == NIM_NIL) {
        X60Qxc_15 = NIM_TRUE;}
      else {
        X60QvtableTemp_7 = (*X60Qerr_8).d_00.Q.vt_00;
        NB8 X60Qxc_16;
        if  (IL64(2) < (*X60QvtableTemp_7).dl_0) {
          X60Qxc_16 = ((*X60QvtableTemp_7).dy_0[IL64(2)] == 3844623395ull);}
        else {
          X60Qxc_16 = NIM_FALSE;}
        ;
        X60Qxc_15 = X60Qxc_16;}
      ;
      if  ((!X60Qxc_15)) {
        goto XC2QXB4Qcl_24;}
      ;
      XC2QXB4Qct_22: ;
      {
        failed_7 = NIM_TRUE;}
      goto XC2QXB4Qce_23;
      XC2QXB4Qcl_24: ;
      {
        eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesnzev1h1(exc_0_sysvq0asl);
        exc_0_sysvq0asl = X60Qerr_8;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_92 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_577);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_101);
        exc_0_sysvq0asl = X60QexitExc_92;
        return X60Qcode_8;}
      XC2QXB4Qce_23: ;
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesnzev1h1(X60Qerr_8);}}
  X60Qexend_1: ;
  if  ((!failed_7)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  NB8 failed_8 = NIM_FALSE;
  ErrorCode_0_sysvq0asl X60Qcode_9;
  {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_581 = asarray_5_funtz6gny(1.5, x_101.fld_1);
      if  (X60Qx_581.fld_0) {
        X60Qcode_9 = X60Qx_581.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_93 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_581);
        exc_0_sysvq0asl = X60QexitExc_93;
        goto X60Qexlab_2;}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_581);}}
  goto X60Qexend_3;
  X60Qexlab_2: ;
  {
    {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_9 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesnzev1h1(exc_0_sysvq0asl);
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesnzev1h1(exc_0_sysvq0asl);
      exc_0_sysvq0asl = NIM_NIL;
      if  ((!(X60Qerr_9 != NIM_NIL))) {
        goto XC2QXB4Qcl_28;}
      ;
      XC2QXB4Qcz_29: ;
      NB8 X60Qxc_17;
      Rtti_0_sysvq0asl* X60QvtableTemp_8;
      if  (((void*)X60Qerr_9) == NIM_NIL) {
        X60Qxc_17 = NIM_TRUE;}
      else {
        X60QvtableTemp_8 = (*X60Qerr_9).d_00.Q.vt_00;
        NB8 X60Qxc_18;
        if  (IL64(2) < (*X60QvtableTemp_8).dl_0) {
          X60Qxc_18 = ((*X60QvtableTemp_8).dy_0[IL64(2)] == 3844623395ull);}
        else {
          X60Qxc_18 = NIM_FALSE;}
        ;
        X60Qxc_17 = X60Qxc_18;}
      ;
      if  ((!X60Qxc_17)) {
        goto XC2QXB4Qcl_28;}
      ;
      XC2QXB4Qct_26: ;
      {
        failed_8 = NIM_TRUE;}
      goto XC2QXB4Qce_27;
      XC2QXB4Qcl_28: ;
      {
        eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesnzev1h1(exc_0_sysvq0asl);
        exc_0_sysvq0asl = X60Qerr_9;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_94 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_577);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_101);
        exc_0_sysvq0asl = X60QexitExc_94;
        return X60Qcode_9;}
      XC2QXB4Qce_27: ;
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesnzev1h1(X60Qerr_9);}}
  X60Qexend_3: ;
  if  ((!failed_8)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_95 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_577);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_101);
  exc_0_sysvq0asl = X60QexitExc_95;
  return IL64(0);}
ErrorCode_0_sysvq0asl shapesAndAxes_0_tesnzev1h1(void){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_582 = arange_3_funtz6gny(IL64(6), IL64(0));
  if  (X60Qx_582.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_96 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_582);
    exc_0_sysvq0asl = X60QexitExc_96;
    return X60Qx_582.fld_0;}
  ;
  X60Qt_0_IAarrayAiS64ZS2_ans73xenm X60QconstRefTemp_0 = (X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
    .a = {
      IL64(2), IL64(3)}}
  ;
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_583 = toOpenArray_0_Iatvttu1_logcha8zn1((&X60QconstRefTemp_0));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm a_15 = reshape_0_bachjlq201(X60Qx_582.fld_1, X60Qx_583);
  if  (a_15.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_97 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(a_15);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_582);
    exc_0_sysvq0asl = X60QexitExc_97;
    return a_15.fld_0;}
  ;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_102 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(a_15.fld_1);
    string_0_sysvq0asl X60Qx_584 = dollarQ_0_bachjlq201(x_102);
    NB8 X60Qx_585 = eqQ_21_sysvq0asl(X60Qx_584, (string_0_sysvq0asl){
      .bytes_0 = 3184361785689594878ull, .more_0 = (&strlit_0_I10294363118073666614_tesnzev1h1)}
    );
    if  ((!X60Qx_585)) {
      {
        string_0_sysvq0asl X60Qx_586 = dollarQ_0_bachjlq201(x_102);
        failedAssertImpl_0_assy765wm(X60Qx_586);
        nimStrDestroy(X60Qx_586);}}
    ;
    nimStrDestroy(X60Qx_584);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_102);}
  {
    X60Qt_0_IAarrayAiS64ZS2_ans73xenm X60QconstRefTemp_1 = (X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
      .a = {
        IL64(3), IL64(-1)}}
    ;
    openArray_0_Ij9i6zj_alg6wab0a X60Qx_587 = toOpenArray_0_Iatvttu1_logcha8zn1((&X60QconstRefTemp_1));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm x_103 = reshape_0_bachjlq201(a_15.fld_1, X60Qx_587);
    if  (x_103.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_98 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_103);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(a_15);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_582);
      exc_0_sysvq0asl = X60QexitExc_98;
      return x_103.fld_0;}
    ;
    string_0_sysvq0asl X60Qx_588 = dollarQ_0_bachjlq201(x_103.fld_1);
    NB8 X60Qx_589 = eqQ_21_sysvq0asl(X60Qx_588, (string_0_sysvq0asl){
      .bytes_0 = 6715183893548063742ull, .more_0 = (&strlit_0_I4440431007433507322_tesnzev1h1)}
    );
    if  ((!X60Qx_589)) {
      {
        string_0_sysvq0asl X60Qx_590 = dollarQ_0_bachjlq201(x_103.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_590);
        nimStrDestroy(X60Qx_590);}}
    ;
    nimStrDestroy(X60Qx_588);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_103);}
  {
    X60Qt_0_IAarrayAiS64ZS2_ans73xenm X60QconstRefTemp_2 = (X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
      .a = {
        IL64(3), IL64(2)}}
    ;
    openArray_0_Ij9i6zj_alg6wab0a X60Qx_591 = toOpenArray_0_Iatvttu1_logcha8zn1((&X60QconstRefTemp_2));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm x_104 = reshape_3_bachjlq201(a_15.fld_1, X60Qx_591, NIM_TRUE);
    if  (x_104.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_99 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_104);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(a_15);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_582);
      exc_0_sysvq0asl = X60QexitExc_99;
      return x_104.fld_0;}
    ;
    string_0_sysvq0asl X60Qx_592 = dollarQ_0_bachjlq201(x_104.fld_1);
    NB8 X60Qx_593 = eqQ_21_sysvq0asl(X60Qx_592, (string_0_sysvq0asl){
      .bytes_0 = 6715183893548063742ull, .more_0 = (&strlit_0_I4440431007433507322_tesnzev1h1)}
    );
    if  ((!X60Qx_593)) {
      {
        string_0_sysvq0asl X60Qx_594 = dollarQ_0_bachjlq201(x_104.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_594);
        nimStrDestroy(X60Qx_594);}}
    ;
    nimStrDestroy(X60Qx_592);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_104);}
  {
    X60Qt_0_IAarrayAiS64ZS2_ans73xenm X60QconstRefTemp_3 = (X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
      .a = {
        IL64(3), IL64(2)}}
    ;
    openArray_0_Ij9i6zj_alg6wab0a X60Qx_595 = toOpenArray_0_Iatvttu1_logcha8zn1((&X60QconstRefTemp_3));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm x_105 = reshape_3_bachjlq201(a_15.fld_1, X60Qx_595, NIM_TRUE);
    if  (x_105.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_100 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_105);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(a_15);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_582);
      exc_0_sysvq0asl = X60QexitExc_100;
      return x_105.fld_0;}
    ;
    string_0_sysvq0asl X60Qx_596 = dollarQ_0_bachjlq201(x_105.fld_1);
    NB8 X60Qx_597 = eqQ_21_sysvq0asl(X60Qx_596, (string_0_sysvq0asl){
      .bytes_0 = 6715183893548063742ull, .more_0 = (&strlit_0_I4440431007433507322_tesnzev1h1)}
    );
    if  ((!X60Qx_597)) {
      {
        string_0_sysvq0asl X60Qx_598 = dollarQ_0_bachjlq201(x_105.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_598);
        nimStrDestroy(X60Qx_598);}}
    ;
    nimStrDestroy(X60Qx_596);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_105);}
  {
    X60Qt_0_IAarrayAiS64ZS2_ans73xenm X60QconstRefTemp_4 = (X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
      .a = {
        IL64(1), IL64(0)}}
    ;
    openArray_0_Ij9i6zj_alg6wab0a X60Qx_599 = toOpenArray_0_Iatvttu1_logcha8zn1((&X60QconstRefTemp_4));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm x_106 = permuteDims_0_bachjlq201(a_15.fld_1, X60Qx_599);
    if  (x_106.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_101 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_106);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(a_15);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_582);
      exc_0_sysvq0asl = X60QexitExc_101;
      return x_106.fld_0;}
    ;
    string_0_sysvq0asl X60Qx_600 = dollarQ_0_bachjlq201(x_106.fld_1);
    NB8 X60Qx_601 = eqQ_21_sysvq0asl(X60Qx_600, (string_0_sysvq0asl){
      .bytes_0 = 6715746843501485054ull, .more_0 = (&strlit_0_I13711131644936745404_tesnzev1h1)}
    );
    if  ((!X60Qx_601)) {
      {
        string_0_sysvq0asl X60Qx_602 = dollarQ_0_bachjlq201(x_106.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_602);
        nimStrDestroy(X60Qx_602);}}
    ;
    nimStrDestroy(X60Qx_600);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_106);}
  {
    X60Qt_0_IAarrayAiS64ZS2_ans73xenm X60QconstRefTemp_5 = (X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
      .a = {
        IL64(1), IL64(0)}}
    ;
    openArray_0_Ij9i6zj_alg6wab0a X60Qx_603 = toOpenArray_0_Iatvttu1_logcha8zn1((&X60QconstRefTemp_5));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm x_107 = permuteDims_0_bachjlq201(a_15.fld_1, X60Qx_603);
    if  (x_107.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_102 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_107);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(a_15);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_582);
      exc_0_sysvq0asl = X60QexitExc_102;
      return x_107.fld_0;}
    ;
    string_0_sysvq0asl X60Qx_604 = dollarQ_0_bachjlq201(x_107.fld_1);
    NB8 X60Qx_605 = eqQ_21_sysvq0asl(X60Qx_604, (string_0_sysvq0asl){
      .bytes_0 = 6715746843501485054ull, .more_0 = (&strlit_0_I13711131644936745404_tesnzev1h1)}
    );
    if  ((!X60Qx_605)) {
      {
        string_0_sysvq0asl X60Qx_606 = dollarQ_0_bachjlq201(x_107.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_606);
        nimStrDestroy(X60Qx_606);}}
    ;
    nimStrDestroy(X60Qx_604);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_107);}
  {
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_607 = arange_3_funtz6gny(IL64(2), IL64(0));
    if  (X60Qx_607.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_103 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_607);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(a_15);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_582);
      exc_0_sysvq0asl = X60QexitExc_103;
      return X60Qx_607.fld_0;}
    ;
    X60Qt_0_IAarrayAiS64ZS2_ans73xenm X60QconstRefTemp_6 = (X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
      .a = {
        IL64(2), IL64(2)}}
    ;
    openArray_0_Ij9i6zj_alg6wab0a X60Qx_608 = toOpenArray_0_Iatvttu1_logcha8zn1((&X60QconstRefTemp_6));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm x_108 = broadcastTo_0_bachjlq201(X60Qx_607.fld_1, X60Qx_608);
    if  (x_108.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_104 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_108);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_607);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(a_15);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_582);
      exc_0_sysvq0asl = X60QexitExc_104;
      return x_108.fld_0;}
    ;
    string_0_sysvq0asl X60Qx_609 = dollarQ_0_bachjlq201(x_108.fld_1);
    NB8 X60Qx_610 = eqQ_21_sysvq0asl(X60Qx_609, (string_0_sysvq0asl){
      .bytes_0 = 6715183893548063742ull, .more_0 = (&strlit_0_I7522528154106182589_tesnzev1h1)}
    );
    if  ((!X60Qx_610)) {
      {
        string_0_sysvq0asl X60Qx_611 = dollarQ_0_bachjlq201(x_108.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_611);
        nimStrDestroy(X60Qx_611);}}
    ;
    nimStrDestroy(X60Qx_609);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_108);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_607);}
  {
    X60Qt_0_IAarrayAiS64ZS2_ans73xenm X60QconstRefTemp_7 = (X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
      .a = {
        IL64(0), IL64(1)}}
    ;
    openArray_0_Ij9i6zj_alg6wab0a X60Qx_612 = toOpenArray_0_Iatvttu1_logcha8zn1((&X60QconstRefTemp_7));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm x_109 = sum_2_funtz6gny(a_15.fld_1, X60Qx_612, NIM_FALSE);
    if  (x_109.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_105 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_109);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(a_15);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_582);
      exc_0_sysvq0asl = X60QexitExc_105;
      return x_109.fld_0;}
    ;
    string_0_sysvq0asl X60Qx_613 = dollarQ_0_bachjlq201(x_109.fld_1);
    NB8 X60Qx_614 = eqQ_21_sysvq0asl(X60Qx_613, (string_0_sysvq0asl){
      .bytes_0 = 3485954ull, .more_0 = NIM_NIL}
    );
    if  ((!X60Qx_614)) {
      {
        string_0_sysvq0asl X60Qx_615 = dollarQ_0_bachjlq201(x_109.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_615);
        nimStrDestroy(X60Qx_615);}}
    ;
    nimStrDestroy(X60Qx_613);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_109);}
  {
    X60Qt_0_IAarrayAiS64ZS2_ans73xenm X60QconstRefTemp_8 = (X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
      .a = {
        IL64(0), IL64(1)}}
    ;
    openArray_0_Ij9i6zj_alg6wab0a X60Qx_616 = toOpenArray_0_Iatvttu1_logcha8zn1((&X60QconstRefTemp_8));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm x_110 = sum_2_funtz6gny(a_15.fld_1, X60Qx_616, NIM_FALSE);
    if  (x_110.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_106 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_110);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(a_15);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_582);
      exc_0_sysvq0asl = X60QexitExc_106;
      return x_110.fld_0;}
    ;
    string_0_sysvq0asl X60Qx_617 = dollarQ_0_bachjlq201(x_110.fld_1);
    NB8 X60Qx_618 = eqQ_21_sysvq0asl(X60Qx_617, (string_0_sysvq0asl){
      .bytes_0 = 3485954ull, .more_0 = NIM_NIL}
    );
    if  ((!X60Qx_618)) {
      {
        string_0_sysvq0asl X60Qx_619 = dollarQ_0_bachjlq201(x_110.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_619);
        nimStrDestroy(X60Qx_619);}}
    ;
    nimStrDestroy(X60Qx_617);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_110);}
  {
    X60Qt_0_IAarrayAiS64ZS2_ans73xenm X60QconstRefTemp_9 = (X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
      .a = {
        IL64(0), IL64(1)}}
    ;
    openArray_0_Ij9i6zj_alg6wab0a X60Qx_620 = toOpenArray_0_Iatvttu1_logcha8zn1((&X60QconstRefTemp_9));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm x_111 = sum_2_funtz6gny(a_15.fld_1, X60Qx_620, NIM_TRUE);
    if  (x_111.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_107 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_111);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(a_15);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_582);
      exc_0_sysvq0asl = X60QexitExc_107;
      return x_111.fld_0;}
    ;
    string_0_sysvq0asl X60Qx_621 = dollarQ_0_bachjlq201(x_111.fld_1);
    NB8 X60Qx_622 = eqQ_21_sysvq0asl(X60Qx_621, (string_0_sysvq0asl){
      .bytes_0 = 26279655876811526ull, .more_0 = NIM_NIL}
    );
    if  ((!X60Qx_622)) {
      {
        string_0_sysvq0asl X60Qx_623 = dollarQ_0_bachjlq201(x_111.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_623);
        nimStrDestroy(X60Qx_623);}}
    ;
    nimStrDestroy(X60Qx_621);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_111);}
  {
    X60Qt_0_IAarrayAiS64ZS1_ans73xenm X60QconstRefTemp_10 = (X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
      .a = {
        IL64(0)}}
    ;
    openArray_0_Ij9i6zj_alg6wab0a X60Qx_624 = toOpenArray_0_I55vxv1_elef3abwb1((&X60QconstRefTemp_10));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm x_112 = sum_5_funtz6gny(a_15.fld_1, X60Qx_624, IL64(3), NIM_FALSE);
    if  (x_112.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_108 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_112);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(a_15);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_582);
      exc_0_sysvq0asl = X60QexitExc_108;
      return x_112.fld_0;}
    ;
    string_0_sysvq0asl X60Qx_625 = dollarQ_0_bachjlq201(x_112.fld_1);
    NB8 X60Qx_626 = eqQ_21_sysvq0asl(X60Qx_625, (string_0_sysvq0asl){
      .bytes_0 = 2318286320485751806ull, .more_0 = (&strlit_0_I11158318158989277526_tesnzev1h1)}
    );
    if  ((!X60Qx_626)) {
      {
        string_0_sysvq0asl X60Qx_627 = dollarQ_0_bachjlq201(x_112.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_627);
        nimStrDestroy(X60Qx_627);}}
    ;
    nimStrDestroy(X60Qx_625);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_112);}
  {
    X60Qt_0_IAarrayAiS64ZS1_ans73xenm X60QconstRefTemp_11 = (X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
      .a = {
        IL64(0)}}
    ;
    openArray_0_Ij9i6zj_alg6wab0a X60Qx_628 = toOpenArray_0_I55vxv1_elef3abwb1((&X60QconstRefTemp_11));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm x_113 = sum_5_funtz6gny(a_15.fld_1, X60Qx_628, IL64(3), NIM_TRUE);
    if  (x_113.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_109 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_113);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(a_15);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_582);
      exc_0_sysvq0asl = X60QexitExc_109;
      return x_113.fld_0;}
    ;
    string_0_sysvq0asl X60Qx_629 = dollarQ_0_bachjlq201(x_113.fld_1);
    NB8 X60Qx_630 = eqQ_21_sysvq0asl(X60Qx_629, (string_0_sysvq0asl){
      .bytes_0 = 3185487685646769150ull, .more_0 = (&strlit_0_I6009855955257994966_tesnzev1h1)}
    );
    if  ((!X60Qx_630)) {
      {
        string_0_sysvq0asl X60Qx_631 = dollarQ_0_bachjlq201(x_113.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_631);
        nimStrDestroy(X60Qx_631);}}
    ;
    nimStrDestroy(X60Qx_629);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_113);}
  {
    X60Qt_0_IAarrayAiS64ZS2_ans73xenm X60QconstRefTemp_12 = (X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
      .a = {
        IL64(0), IL64(1)}}
    ;
    openArray_0_Ij9i6zj_alg6wab0a X60Qx_632 = toOpenArray_0_Iatvttu1_logcha8zn1((&X60QconstRefTemp_12));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm x_114 = prod_2_funtz6gny(a_15.fld_1, X60Qx_632, NIM_FALSE);
    if  (x_114.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_110 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_114);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(a_15);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_582);
      exc_0_sysvq0asl = X60QexitExc_110;
      return x_114.fld_0;}
    ;
    string_0_sysvq0asl X60Qx_633 = dollarQ_0_bachjlq201(x_114.fld_1);
    NB8 X60Qx_634 = eqQ_21_sysvq0asl(X60Qx_633, (string_0_sysvq0asl){
      .bytes_0 = 12289ull, .more_0 = NIM_NIL}
    );
    if  ((!X60Qx_634)) {
      {
        string_0_sysvq0asl X60Qx_635 = dollarQ_0_bachjlq201(x_114.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_635);
        nimStrDestroy(X60Qx_635);}}
    ;
    nimStrDestroy(X60Qx_633);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_114);}
  {
    X60Qt_0_IAarrayAiS64ZS1_ans73xenm X60QconstRefTemp_13 = (X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
      .a = {
        IL64(0)}}
    ;
    openArray_0_Ij9i6zj_alg6wab0a X60Qx_636 = toOpenArray_0_I55vxv1_elef3abwb1((&X60QconstRefTemp_13));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm x_115 = prod_2_funtz6gny(a_15.fld_1, X60Qx_636, NIM_TRUE);
    if  (x_115.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_111 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_115);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(a_15);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_582);
      exc_0_sysvq0asl = X60QexitExc_111;
      return x_115.fld_0;}
    ;
    string_0_sysvq0asl X60Qx_637 = dollarQ_0_bachjlq201(x_115.fld_1);
    NB8 X60Qx_638 = eqQ_21_sysvq0asl(X60Qx_637, (string_0_sysvq0asl){
      .bytes_0 = 3185206210619726846ull, .more_0 = (&strlit_0_I720893178954421244_tesnzev1h1)}
    );
    if  ((!X60Qx_638)) {
      {
        string_0_sysvq0asl X60Qx_639 = dollarQ_0_bachjlq201(x_115.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_639);
        nimStrDestroy(X60Qx_639);}}
    ;
    nimStrDestroy(X60Qx_637);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_115);}
  {
    X60Qt_0_IAarrayAiS64ZS2_ans73xenm X60QconstRefTemp_14 = (X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
      .a = {
        IL64(0), IL64(1)}}
    ;
    openArray_0_Ij9i6zj_alg6wab0a X60Qx_640 = toOpenArray_0_Iatvttu1_logcha8zn1((&X60QconstRefTemp_14));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm x_116 = max_2_funtz6gny(a_15.fld_1, X60Qx_640, NIM_FALSE);
    if  (x_116.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_112 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_116);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(a_15);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_582);
      exc_0_sysvq0asl = X60QexitExc_112;
      return x_116.fld_0;}
    ;
    string_0_sysvq0asl X60Qx_641 = dollarQ_0_bachjlq201(x_116.fld_1);
    NB8 X60Qx_642 = eqQ_21_sysvq0asl(X60Qx_641, (string_0_sysvq0asl){
      .bytes_0 = 13569ull, .more_0 = NIM_NIL}
    );
    if  ((!X60Qx_642)) {
      {
        string_0_sysvq0asl X60Qx_643 = dollarQ_0_bachjlq201(x_116.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_643);
        nimStrDestroy(X60Qx_643);}}
    ;
    nimStrDestroy(X60Qx_641);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_116);}
  {
    X60Qt_0_IAarrayAiS64ZS1_ans73xenm X60QconstRefTemp_15 = (X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
      .a = {
        IL64(1)}}
    ;
    openArray_0_Ij9i6zj_alg6wab0a X60Qx_644 = toOpenArray_0_I55vxv1_elef3abwb1((&X60QconstRefTemp_15));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm x_117 = max_2_funtz6gny(a_15.fld_1, X60Qx_644, NIM_TRUE);
    if  (x_117.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_113 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_117);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(a_15);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_582);
      exc_0_sysvq0asl = X60QexitExc_113;
      return x_117.fld_0;}
    ;
    string_0_sysvq0asl X60Qx_645 = dollarQ_0_bachjlq201(x_117.fld_1);
    NB8 X60Qx_646 = eqQ_21_sysvq0asl(X60Qx_645, (string_0_sysvq0asl){
      .bytes_0 = 6566297035494611966ull, .more_0 = (&strlit_0_I6375498983059904436_tesnzev1h1)}
    );
    if  ((!X60Qx_646)) {
      {
        string_0_sysvq0asl X60Qx_647 = dollarQ_0_bachjlq201(x_117.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_647);
        nimStrDestroy(X60Qx_647);}}
    ;
    nimStrDestroy(X60Qx_645);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_117);}
  {
    X60Qt_0_IAarrayAiS64ZS2_ans73xenm X60QconstRefTemp_16 = (X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
      .a = {
        IL64(0), IL64(1)}}
    ;
    openArray_0_Ij9i6zj_alg6wab0a X60Qx_648 = toOpenArray_0_Iatvttu1_logcha8zn1((&X60QconstRefTemp_16));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm x_118 = min_2_funtz6gny(a_15.fld_1, X60Qx_648, NIM_FALSE);
    if  (x_118.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_114 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_118);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(a_15);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_582);
      exc_0_sysvq0asl = X60QexitExc_114;
      return x_118.fld_0;}
    ;
    string_0_sysvq0asl X60Qx_649 = dollarQ_0_bachjlq201(x_118.fld_1);
    NB8 X60Qx_650 = eqQ_21_sysvq0asl(X60Qx_649, (string_0_sysvq0asl){
      .bytes_0 = 12289ull, .more_0 = NIM_NIL}
    );
    if  ((!X60Qx_650)) {
      {
        string_0_sysvq0asl X60Qx_651 = dollarQ_0_bachjlq201(x_118.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_651);
        nimStrDestroy(X60Qx_651);}}
    ;
    nimStrDestroy(X60Qx_649);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_118);}
  {
    X60Qt_0_IAarrayAiS64ZS1_ans73xenm X60QconstRefTemp_17 = (X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
      .a = {
        IL64(1)}}
    ;
    openArray_0_Ij9i6zj_alg6wab0a X60Qx_652 = toOpenArray_0_I55vxv1_elef3abwb1((&X60QconstRefTemp_17));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm x_119 = min_2_funtz6gny(a_15.fld_1, X60Qx_652, NIM_TRUE);
    if  (x_119.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_115 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_119);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(a_15);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_582);
      exc_0_sysvq0asl = X60QexitExc_115;
      return x_119.fld_0;}
    ;
    string_0_sysvq0asl X60Qx_653 = dollarQ_0_bachjlq201(x_119.fld_1);
    NB8 X60Qx_654 = eqQ_21_sysvq0asl(X60Qx_653, (string_0_sysvq0asl){
      .bytes_0 = 6566297035461057534ull, .more_0 = (&strlit_0_I2290755821980372164_tesnzev1h1)}
    );
    if  ((!X60Qx_654)) {
      {
        string_0_sysvq0asl X60Qx_655 = dollarQ_0_bachjlq201(x_119.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_655);
        nimStrDestroy(X60Qx_655);}}
    ;
    nimStrDestroy(X60Qx_653);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_119);}
  {
    X60Qt_0_IAarrayAiS64ZS2_ans73xenm X60QconstRefTemp_18 = (X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
      .a = {
        IL64(0), IL64(1)}}
    ;
    openArray_0_Ij9i6zj_alg6wab0a X60Qx_656 = toOpenArray_0_Iatvttu1_logcha8zn1((&X60QconstRefTemp_18));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm x_120 = any_2_funtz6gny(a_15.fld_1, X60Qx_656, NIM_FALSE);
    if  (x_120.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_116 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_120);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(a_15);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_582);
      exc_0_sysvq0asl = X60QexitExc_116;
      return x_120.fld_0;}
    ;
    string_0_sysvq0asl X60Qx_657 = dollarQ_0_bachjlq201(x_120.fld_1);
    NB8 X60Qx_658 = eqQ_21_sysvq0asl(X60Qx_657, (string_0_sysvq0asl){
      .bytes_0 = 435762131972ull, .more_0 = NIM_NIL}
    );
    if  ((!X60Qx_658)) {
      {
        string_0_sysvq0asl X60Qx_659 = dollarQ_0_bachjlq201(x_120.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_659);
        nimStrDestroy(X60Qx_659);}}
    ;
    nimStrDestroy(X60Qx_657);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_120);}
  {
    X60Qt_0_IAarrayAiS64ZS1_ans73xenm X60QconstRefTemp_19 = (X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
      .a = {
        IL64(0)}}
    ;
    openArray_0_Ij9i6zj_alg6wab0a X60Qx_660 = toOpenArray_0_I55vxv1_elef3abwb1((&X60QconstRefTemp_19));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm x_121 = any_2_funtz6gny(a_15.fld_1, X60Qx_660, NIM_TRUE);
    if  (x_121.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_117 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_121);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(a_15);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_582);
      exc_0_sysvq0asl = X60QexitExc_117;
      return x_121.fld_0;}
    ;
    string_0_sysvq0asl X60Qx_661 = dollarQ_0_bachjlq201(x_121.fld_1);
    NB8 X60Qx_662 = eqQ_21_sysvq0asl(X60Qx_661, (string_0_sysvq0asl){
      .bytes_0 = 3199092244755471358ull, .more_0 = (&strlit_0_I1984305621023309537_tesnzev1h1)}
    );
    if  ((!X60Qx_662)) {
      {
        string_0_sysvq0asl X60Qx_663 = dollarQ_0_bachjlq201(x_121.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_663);
        nimStrDestroy(X60Qx_663);}}
    ;
    nimStrDestroy(X60Qx_661);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_121);}
  {
    X60Qt_0_IAarrayAiS64ZS2_ans73xenm X60QconstRefTemp_20 = (X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
      .a = {
        IL64(0), IL64(1)}}
    ;
    openArray_0_Ij9i6zj_alg6wab0a X60Qx_664 = toOpenArray_0_Iatvttu1_logcha8zn1((&X60QconstRefTemp_20));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm x_122 = all_2_funtz6gny(a_15.fld_1, X60Qx_664, NIM_FALSE);
    if  (x_122.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_118 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_122);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(a_15);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_582);
      exc_0_sysvq0asl = X60QexitExc_118;
      return x_122.fld_0;}
    ;
    string_0_sysvq0asl X60Qx_665 = dollarQ_0_bachjlq201(x_122.fld_1);
    NB8 X60Qx_666 = eqQ_21_sysvq0asl(X60Qx_665, (string_0_sysvq0asl){
      .bytes_0 = 111546413966853ull, .more_0 = NIM_NIL}
    );
    if  ((!X60Qx_666)) {
      {
        string_0_sysvq0asl X60Qx_667 = dollarQ_0_bachjlq201(x_122.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_667);
        nimStrDestroy(X60Qx_667);}}
    ;
    nimStrDestroy(X60Qx_665);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_122);}
  {
    X60Qt_0_IAarrayAiS64ZS1_ans73xenm X60QconstRefTemp_21 = (X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
      .a = {
        IL64(0)}}
    ;
    openArray_0_Ij9i6zj_alg6wab0a X60Qx_668 = toOpenArray_0_I55vxv1_elef3abwb1((&X60QconstRefTemp_21));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm x_123 = all_2_funtz6gny(a_15.fld_1, X60Qx_668, NIM_TRUE);
    if  (x_123.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_119 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_123);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(a_15);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_582);
      exc_0_sysvq0asl = X60QexitExc_119;
      return x_123.fld_0;}
    ;
    string_0_sysvq0asl X60Qx_669 = dollarQ_0_bachjlq201(x_123.fld_1);
    NB8 X60Qx_670 = eqQ_21_sysvq0asl(X60Qx_669, (string_0_sysvq0asl){
      .bytes_0 = 7310305785737337854ull, .more_0 = (&strlit_0_I2905866635378895888_tesnzev1h1)}
    );
    if  ((!X60Qx_670)) {
      {
        string_0_sysvq0asl X60Qx_671 = dollarQ_0_bachjlq201(x_123.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_671);
        nimStrDestroy(X60Qx_671);}}
    ;
    nimStrDestroy(X60Qx_669);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_123);}
  {
    X60Qt_0_IAarrayAiS64ZS2_ans73xenm X60QconstRefTemp_22 = (X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
      .a = {
        IL64(0), IL64(1)}}
    ;
    openArray_0_Ij9i6zj_alg6wab0a X60Qx_672 = toOpenArray_0_Iatvttu1_logcha8zn1((&X60QconstRefTemp_22));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm x_124 = mean_2_funtz6gny(a_15.fld_1, X60Qx_672, NIM_FALSE);
    if  (x_124.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_120 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_124);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(a_15);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_582);
      exc_0_sysvq0asl = X60QexitExc_120;
      return x_124.fld_0;}
    ;
    string_0_sysvq0asl X60Qx_673 = dollarQ_0_bachjlq201(x_124.fld_1);
    NB8 X60Qx_674 = eqQ_21_sysvq0asl(X60Qx_673, (string_0_sysvq0asl){
      .bytes_0 = 892219907ull, .more_0 = NIM_NIL}
    );
    if  ((!X60Qx_674)) {
      {
        string_0_sysvq0asl X60Qx_675 = dollarQ_0_bachjlq201(x_124.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_675);
        nimStrDestroy(X60Qx_675);}}
    ;
    nimStrDestroy(X60Qx_673);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_124);}
  {
    X60Qt_0_IAarrayAiS64ZS1_ans73xenm X60QconstRefTemp_23 = (X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
      .a = {
        IL64(1)}}
    ;
    openArray_0_Ij9i6zj_alg6wab0a X60Qx_676 = toOpenArray_0_I55vxv1_elef3abwb1((&X60QconstRefTemp_23));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm x_125 = mean_2_funtz6gny(a_15.fld_1, X60Qx_676, NIM_TRUE);
    if  (x_125.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_121 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_125);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(a_15);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_582);
      exc_0_sysvq0asl = X60QexitExc_121;
      return x_125.fld_0;}
    ;
    string_0_sysvq0asl X60Qx_677 = dollarQ_0_bachjlq201(x_125.fld_1);
    NB8 X60Qx_678 = eqQ_21_sysvq0asl(X60Qx_677, (string_0_sysvq0asl){
      .bytes_0 = 3196764285457619966ull, .more_0 = (&strlit_0_I8912717551674007056_tesnzev1h1)}
    );
    if  ((!X60Qx_678)) {
      {
        string_0_sysvq0asl X60Qx_679 = dollarQ_0_bachjlq201(x_125.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_679);
        nimStrDestroy(X60Qx_679);}}
    ;
    nimStrDestroy(X60Qx_677);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_125);}
  {
    X60Qt_0_IAarrayAiS64ZS1_ans73xenm X60QconstRefTemp_24 = (X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
      .a = {
        IL64(0)}}
    ;
    openArray_0_Ij9i6zj_alg6wab0a X60Qx_680 = toOpenArray_0_I55vxv1_elef3abwb1((&X60QconstRefTemp_24));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm x_126 = variance_2_funtz6gny(a_15.fld_1, X60Qx_680, 0.0, NIM_FALSE);
    if  (x_126.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_122 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_126);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(a_15);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_582);
      exc_0_sysvq0asl = X60QexitExc_122;
      return x_126.fld_0;}
    ;
    string_0_sysvq0asl X60Qx_681 = dollarQ_0_bachjlq201(x_126.fld_1);
    NB8 X60Qx_682 = eqQ_21_sysvq0asl(X60Qx_681, (string_0_sysvq0asl){
      .bytes_0 = 2318286397828652030ull, .more_0 = (&strlit_0_I15374041290653414614_tesnzev1h1)}
    );
    if  ((!X60Qx_682)) {
      {
        string_0_sysvq0asl X60Qx_683 = dollarQ_0_bachjlq201(x_126.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_683);
        nimStrDestroy(X60Qx_683);}}
    ;
    nimStrDestroy(X60Qx_681);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_126);}
  {
    X60Qt_0_IAarrayAiS64ZS1_ans73xenm X60QconstRefTemp_25 = (X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
      .a = {
        IL64(0)}}
    ;
    openArray_0_Ij9i6zj_alg6wab0a X60Qx_684 = toOpenArray_0_I55vxv1_elef3abwb1((&X60QconstRefTemp_25));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm x_127 = std_2_funtz6gny(a_15.fld_1, X60Qx_684, 0.0, NIM_TRUE);
    if  (x_127.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_123 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_127);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(a_15);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_582);
      exc_0_sysvq0asl = X60QexitExc_123;
      return x_127.fld_0;}
    ;
    string_0_sysvq0asl X60Qx_685 = dollarQ_0_bachjlq201(x_127.fld_1);
    NB8 X60Qx_686 = eqQ_21_sysvq0asl(X60Qx_685, (string_0_sysvq0asl){
      .bytes_0 = 2318286380701801470ull, .more_0 = (&strlit_0_I16739085766538324633_tesnzev1h1)}
    );
    if  ((!X60Qx_686)) {
      {
        string_0_sysvq0asl X60Qx_687 = dollarQ_0_bachjlq201(x_127.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_687);
        nimStrDestroy(X60Qx_687);}}
    ;
    nimStrDestroy(X60Qx_685);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_127);}
  {
    X60Qt_0_IAarrayAiS64ZS2_ans73xenm X60QconstRefTemp_26 = (X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
      .a = {
        IL64(0), IL64(1)}}
    ;
    openArray_0_Ij9i6zj_alg6wab0a X60Qx_688 = toOpenArray_0_Iatvttu1_logcha8zn1((&X60QconstRefTemp_26));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm x_128 = countNonzero_2_funtz6gny(a_15.fld_1, X60Qx_688, NIM_FALSE);
    if  (x_128.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_124 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_128);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(a_15);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_582);
      exc_0_sysvq0asl = X60QexitExc_124;
      return x_128.fld_0;}
    ;
    string_0_sysvq0asl X60Qx_689 = dollarQ_0_bachjlq201(x_128.fld_1);
    NB8 X60Qx_690 = eqQ_21_sysvq0asl(X60Qx_689, (string_0_sysvq0asl){
      .bytes_0 = 13569ull, .more_0 = NIM_NIL}
    );
    if  ((!X60Qx_690)) {
      {
        string_0_sysvq0asl X60Qx_691 = dollarQ_0_bachjlq201(x_128.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_691);
        nimStrDestroy(X60Qx_691);}}
    ;
    nimStrDestroy(X60Qx_689);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_128);}
  {
    X60Qt_0_IAarrayAiS64ZS1_ans73xenm X60QconstRefTemp_27 = (X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
      .a = {
        IL64(1)}}
    ;
    openArray_0_Ij9i6zj_alg6wab0a X60Qx_692 = toOpenArray_0_I55vxv1_elef3abwb1((&X60QconstRefTemp_27));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm x_129 = countNonzero_2_funtz6gny(a_15.fld_1, X60Qx_692, NIM_TRUE);
    if  (x_129.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_125 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_129);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(a_15);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_582);
      exc_0_sysvq0asl = X60QexitExc_125;
      return x_129.fld_0;}
    ;
    string_0_sysvq0asl X60Qx_693 = dollarQ_0_bachjlq201(x_129.fld_1);
    NB8 X60Qx_694 = eqQ_21_sysvq0asl(X60Qx_693, (string_0_sysvq0asl){
      .bytes_0 = 6566297035494611966ull, .more_0 = (&strlit_0_I7485941955576575098_tesnzev1h1)}
    );
    if  ((!X60Qx_694)) {
      {
        string_0_sysvq0asl X60Qx_695 = dollarQ_0_bachjlq201(x_129.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_695);
        nimStrDestroy(X60Qx_695);}}
    ;
    nimStrDestroy(X60Qx_693);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_129);}
  {
    X60Qt_0_IAarrayAiS64ZS2_ans73xenm X60QconstRefTemp_28 = (X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
      .a = {
        IL64(0), IL64(1)}}
    ;
    openArray_0_Ij9i6zj_alg6wab0a X60Qx_696 = toOpenArray_0_Iatvttu1_logcha8zn1((&X60QconstRefTemp_28));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm x_130 = flip_2_funtz6gny(a_15.fld_1, X60Qx_696);
    if  (x_130.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_126 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_130);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(a_15);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_582);
      exc_0_sysvq0asl = X60QexitExc_126;
      return x_130.fld_0;}
    ;
    string_0_sysvq0asl X60Qx_697 = dollarQ_0_bachjlq201(x_130.fld_1);
    NB8 X60Qx_698 = eqQ_21_sysvq0asl(X60Qx_697, (string_0_sysvq0asl){
      .bytes_0 = 3185206210703612926ull, .more_0 = (&strlit_0_I2232092489449912436_tesnzev1h1)}
    );
    if  ((!X60Qx_698)) {
      {
        string_0_sysvq0asl X60Qx_699 = dollarQ_0_bachjlq201(x_130.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_699);
        nimStrDestroy(X60Qx_699);}}
    ;
    nimStrDestroy(X60Qx_697);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_130);}
  {
    X60Qt_0_IAarrayAiS64ZS2_ans73xenm X60QconstRefTemp_29 = (X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
      .a = {
        IL64(0), IL64(1)}}
    ;
    openArray_0_Ij9i6zj_alg6wab0a X60Qx_700 = toOpenArray_0_Iatvttu1_logcha8zn1((&X60QconstRefTemp_29));
    X60Qt_0_IAarrayAiS64ZS2_ans73xenm X60QconstRefTemp_30 = (X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
      .a = {
        IL64(1), IL64(0)}}
    ;
    openArray_0_Ij9i6zj_alg6wab0a X60Qx_701 = toOpenArray_0_Iatvttu1_logcha8zn1((&X60QconstRefTemp_30));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm x_131 = moveaxis_0_funtz6gny(a_15.fld_1, X60Qx_700, X60Qx_701);
    if  (x_131.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_127 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_131);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(a_15);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_582);
      exc_0_sysvq0asl = X60QexitExc_127;
      return x_131.fld_0;}
    ;
    string_0_sysvq0asl X60Qx_702 = dollarQ_0_bachjlq201(x_131.fld_1);
    NB8 X60Qx_703 = eqQ_21_sysvq0asl(X60Qx_702, (string_0_sysvq0asl){
      .bytes_0 = 6715746843501485054ull, .more_0 = (&strlit_0_I13711131644936745404_tesnzev1h1)}
    );
    if  ((!X60Qx_703)) {
      {
        string_0_sysvq0asl X60Qx_704 = dollarQ_0_bachjlq201(x_131.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_704);
        nimStrDestroy(X60Qx_704);}}
    ;
    nimStrDestroy(X60Qx_702);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_131);}
  {
    X60Qt_0_IAarrayAiS64ZS2_ans73xenm X60QconstRefTemp_31 = (X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
      .a = {
        IL64(1), IL64(1)}}
    ;
    openArray_0_Ij9i6zj_alg6wab0a X60Qx_705 = toOpenArray_0_Iatvttu1_logcha8zn1((&X60QconstRefTemp_31));
    X60Qt_0_IAarrayAiS64ZS2_ans73xenm X60QconstRefTemp_32 = (X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
      .a = {
        IL64(0), IL64(1)}}
    ;
    openArray_0_Ij9i6zj_alg6wab0a X60Qx_706 = toOpenArray_0_Iatvttu1_logcha8zn1((&X60QconstRefTemp_32));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm x_132 = roll_2_funtz6gny(a_15.fld_1, X60Qx_705, X60Qx_706);
    if  (x_132.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_128 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_132);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(a_15);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_582);
      exc_0_sysvq0asl = X60QexitExc_128;
      return x_132.fld_0;}
    ;
    string_0_sysvq0asl X60Qx_707 = dollarQ_0_bachjlq201(x_132.fld_1);
    NB8 X60Qx_708 = eqQ_21_sysvq0asl(X60Qx_707, (string_0_sysvq0asl){
      .bytes_0 = 3184924735726902270ull, .more_0 = (&strlit_0_I12619921251056024408_tesnzev1h1)}
    );
    if  ((!X60Qx_708)) {
      {
        string_0_sysvq0asl X60Qx_709 = dollarQ_0_bachjlq201(x_132.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_709);
        nimStrDestroy(X60Qx_709);}}
    ;
    nimStrDestroy(X60Qx_707);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_132);}
  {
    X60Qt_0_IAarrayAiS64ZS2_ans73xenm X60QconstRefTemp_33 = (X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
      .a = {
        IL64(0), IL64(1)}}
    ;
    openArray_0_Ij9i6zj_alg6wab0a X60Qx_710 = toOpenArray_0_Iatvttu1_logcha8zn1((&X60QconstRefTemp_33));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm x_133 = roll_3_funtz6gny(a_15.fld_1, IL64(1), X60Qx_710);
    if  (x_133.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_129 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_133);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(a_15);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_582);
      exc_0_sysvq0asl = X60QexitExc_129;
      return x_133.fld_0;}
    ;
    string_0_sysvq0asl X60Qx_711 = dollarQ_0_bachjlq201(x_133.fld_1);
    NB8 X60Qx_712 = eqQ_21_sysvq0asl(X60Qx_711, (string_0_sysvq0asl){
      .bytes_0 = 3184924735726902270ull, .more_0 = (&strlit_0_I12619921251056024408_tesnzev1h1)}
    );
    if  ((!X60Qx_712)) {
      {
        string_0_sysvq0asl X60Qx_713 = dollarQ_0_bachjlq201(x_133.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_713);
        nimStrDestroy(X60Qx_713);}}
    ;
    nimStrDestroy(X60Qx_711);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_133);}
  {
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_714 = arange_3_funtz6gny(IL64(2), IL64(0));
    if  (X60Qx_714.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_130 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_714);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(a_15);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_582);
      exc_0_sysvq0asl = X60QexitExc_130;
      return X60Qx_714.fld_0;}
    ;
    X60Qt_0_IAarrayAiS64ZS2_ans73xenm X60QconstRefTemp_34 = (X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
      .a = {
        IL64(2), IL64(1)}}
    ;
    openArray_0_Ij9i6zj_alg6wab0a X60Qx_715 = toOpenArray_0_Iatvttu1_logcha8zn1((&X60QconstRefTemp_34));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm x_134 = tile_0_funtz6gny(X60Qx_714.fld_1, X60Qx_715);
    if  (x_134.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_131 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_134);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_714);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(a_15);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_582);
      exc_0_sysvq0asl = X60QexitExc_131;
      return x_134.fld_0;}
    ;
    string_0_sysvq0asl X60Qx_716 = dollarQ_0_bachjlq201(x_134.fld_1);
    NB8 X60Qx_717 = eqQ_21_sysvq0asl(X60Qx_716, (string_0_sysvq0asl){
      .bytes_0 = 6715183893548063742ull, .more_0 = (&strlit_0_I7522528154106182589_tesnzev1h1)}
    );
    if  ((!X60Qx_717)) {
      {
        string_0_sysvq0asl X60Qx_718 = dollarQ_0_bachjlq201(x_134.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_718);
        nimStrDestroy(X60Qx_718);}}
    ;
    nimStrDestroy(X60Qx_716);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_134);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_714);}
  {
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_719 = arange_3_funtz6gny(IL64(5), IL64(0));
    if  (X60Qx_719.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_132 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_719);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(a_15);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_582);
      exc_0_sysvq0asl = X60QexitExc_132;
      return X60Qx_719.fld_0;}
    ;
    X60Qt_0_IAarrayAiS64ZS2_ans73xenm X60QconstRefTemp_35 = (X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
      .a = {
        IL64(3), IL64(1)}}
    ;
    openArray_0_Ij9i6zj_alg6wab0a X60Qx_720 = toOpenArray_0_Iatvttu1_logcha8zn1((&X60QconstRefTemp_35));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm x_135 = take_1_funtz6gny(X60Qx_719.fld_1, X60Qx_720);
    if  (x_135.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_133 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_135);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_719);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(a_15);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_582);
      exc_0_sysvq0asl = X60QexitExc_133;
      return x_135.fld_0;}
    ;
    string_0_sysvq0asl X60Qx_721 = dollarQ_0_bachjlq201(x_135.fld_1);
    NB8 X60Qx_722 = eqQ_21_sysvq0asl(X60Qx_721, (string_0_sysvq0asl){
      .bytes_0 = 26231187084368646ull, .more_0 = NIM_NIL}
    );
    if  ((!X60Qx_722)) {
      {
        string_0_sysvq0asl X60Qx_723 = dollarQ_0_bachjlq201(x_135.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_723);
        nimStrDestroy(X60Qx_723);}}
    ;
    nimStrDestroy(X60Qx_721);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_135);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_719);}
  {
    X60Qt_0_IAarrayAiS64ZS2_ans73xenm X60QconstRefTemp_36 = (X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
      .a = {
        IL64(2), IL64(0)}}
    ;
    openArray_0_Ij9i6zj_alg6wab0a X60Qx_724 = toOpenArray_0_Iatvttu1_logcha8zn1((&X60QconstRefTemp_36));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm x_136 = take_2_funtz6gny(a_15.fld_1, X60Qx_724, IL64(1));
    if  (x_136.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_134 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_136);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(a_15);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_582);
      exc_0_sysvq0asl = X60QexitExc_134;
      return x_136.fld_0;}
    ;
    string_0_sysvq0asl X60Qx_725 = dollarQ_0_bachjlq201(x_136.fld_1);
    NB8 X60Qx_726 = eqQ_21_sysvq0asl(X60Qx_725, (string_0_sysvq0asl){
      .bytes_0 = 6714902418604907518ull, .more_0 = (&strlit_0_I13413182433522338143_tesnzev1h1)}
    );
    if  ((!X60Qx_726)) {
      {
        string_0_sysvq0asl X60Qx_727 = dollarQ_0_bachjlq201(x_136.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_727);
        nimStrDestroy(X60Qx_727);}}
    ;
    nimStrDestroy(X60Qx_725);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_136);}
  {
    X60Qt_0_IAtupleAarrayAiS64ZS2ZAR6AiS64ZS2_tesnzev1h1 X60QconstRefTemp_37 = (X60Qt_0_IAtupleAarrayAiS64ZS2ZAR6AiS64ZS2_tesnzev1h1){
      .fld_0 = (X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
        .a = {
          IL64(0), IL64(1)}}
      , .fld_1 = (X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
        .a = {
          IL64(0), IL64(1)}}}
    ;
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm x_137 = tensordot_2_Ih7eaxk_tesnzev1h1(a_15.fld_1, a_15.fld_1, (&X60QconstRefTemp_37));
    if  (x_137.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_135 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_137);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(a_15);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_582);
      exc_0_sysvq0asl = X60QexitExc_135;
      return x_137.fld_0;}
    ;
    string_0_sysvq0asl X60Qx_728 = dollarQ_0_bachjlq201(x_137.fld_1);
    NB8 X60Qx_729 = eqQ_21_sysvq0asl(X60Qx_728, (string_0_sysvq0asl){
      .bytes_0 = 3486978ull, .more_0 = NIM_NIL}
    );
    if  ((!X60Qx_729)) {
      {
        string_0_sysvq0asl X60Qx_730 = dollarQ_0_bachjlq201(x_137.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_730);
        nimStrDestroy(X60Qx_730);}}
    ;
    nimStrDestroy(X60Qx_728);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_137);}
  {
    seq_0_Iotb7mc_alg6wab0a X60Qx_731 = atQ_0_Igs0bam1_ans73xenm((X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
      .a = {
        IL64(0), IL64(1)}}
    );
    seq_0_Iotb7mc_alg6wab0a X60Qx_732 = atQ_0_Igs0bam1_ans73xenm((X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
      .a = {
        IL64(0), IL64(1)}}
    );
    X60Qt_0_IAtupleSseqX2e0X2eX49otb7mcSR6_con0ljxz8 X60QconstRefTemp_38 = (X60Qt_0_IAtupleSseqX2e0X2eX49otb7mcSR6_con0ljxz8){
      .fld_0 = X60Qx_731, .fld_1 = X60Qx_732}
    ;
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm x_138 = tensordot_1_funtz6gny(a_15.fld_1, a_15.fld_1, (&X60QconstRefTemp_38));
    if  (x_138.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_136 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_138);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_732);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_731);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(a_15);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_582);
      exc_0_sysvq0asl = X60QexitExc_136;
      return x_138.fld_0;}
    ;
    string_0_sysvq0asl X60Qx_733 = dollarQ_0_bachjlq201(x_138.fld_1);
    NB8 X60Qx_734 = eqQ_21_sysvq0asl(X60Qx_733, (string_0_sysvq0asl){
      .bytes_0 = 3486978ull, .more_0 = NIM_NIL}
    );
    if  ((!X60Qx_734)) {
      {
        string_0_sysvq0asl X60Qx_735 = dollarQ_0_bachjlq201(x_138.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_735);
        nimStrDestroy(X60Qx_735);}}
    ;
    nimStrDestroy(X60Qx_733);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_138);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_732);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_731);}
  seq_0_Iotb7mc_alg6wab0a empty_0 = newSeqUninit_0_I7whkjh1X60Qbody_0_tesnzev1h1(IL64(0));
  {
    X60Qt_0_IAarrayAiS64ZS1_ans73xenm X60QconstRefTemp_39 = (X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
      .a = {
        IL64(7)}}
    ;
    openArray_0_Ij9i6zj_alg6wab0a X60Qx_736 = toOpenArray_0_I55vxv1_elef3abwb1((&X60QconstRefTemp_39));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_737 = asarray_0_Ib5h0g11_ask8eew22(X60Qx_736, IL64(0));
    if  (X60Qx_737.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_137 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_737);
      eQdestroy_1_Iez2nr5_alg6wab0a(empty_0);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(a_15);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_582);
      exc_0_sysvq0asl = X60QexitExc_137;
      return X60Qx_737.fld_0;}
    ;
    X60Qt_0_IAarrayAiS64ZS0_braz3ue8c X60QconstRefTemp_40 = (X60Qt_0_IAarrayAiS64ZS0_braz3ue8c){
      .a = {
        }}
    ;
    openArray_0_Ij9i6zj_alg6wab0a X60Qx_738 = toOpenArray_0_I00u0s71_braz3ue8c((&X60QconstRefTemp_40));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm x_140 = reshape_0_bachjlq201(X60Qx_737.fld_1, X60Qx_738);
    if  (x_140.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_138 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_140);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_737);
      eQdestroy_1_Iez2nr5_alg6wab0a(empty_0);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(a_15);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_582);
      exc_0_sysvq0asl = X60QexitExc_138;
      return x_140.fld_0;}
    ;
    string_0_sysvq0asl X60Qx_739 = dollarQ_0_bachjlq201(x_140.fld_1);
    NB8 X60Qx_740 = eqQ_21_sysvq0asl(X60Qx_739, (string_0_sysvq0asl){
      .bytes_0 = 14081ull, .more_0 = NIM_NIL}
    );
    if  ((!X60Qx_740)) {
      {
        string_0_sysvq0asl X60Qx_741 = dollarQ_0_bachjlq201(x_140.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_741);
        nimStrDestroy(X60Qx_741);}}
    ;
    nimStrDestroy(X60Qx_739);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_140);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_737);}
  {
    X60Qt_0_IAarrayAiS64ZS1_ans73xenm X60QconstRefTemp_41 = (X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
      .a = {
        IL64(7)}}
    ;
    openArray_0_Ij9i6zj_alg6wab0a X60Qx_742 = toOpenArray_0_I55vxv1_elef3abwb1((&X60QconstRefTemp_41));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_743 = asarray_0_Ib5h0g11_ask8eew22(X60Qx_742, IL64(0));
    if  (X60Qx_743.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_139 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_743);
      eQdestroy_1_Iez2nr5_alg6wab0a(empty_0);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(a_15);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_582);
      exc_0_sysvq0asl = X60QexitExc_139;
      return X60Qx_743.fld_0;}
    ;
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm x_141 = reshape_1_bachjlq201(X60Qx_743.fld_1, empty_0);
    if  (x_141.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_140 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_141);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_743);
      eQdestroy_1_Iez2nr5_alg6wab0a(empty_0);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(a_15);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_582);
      exc_0_sysvq0asl = X60QexitExc_140;
      return x_141.fld_0;}
    ;
    string_0_sysvq0asl X60Qx_744 = dollarQ_0_bachjlq201(x_141.fld_1);
    NB8 X60Qx_745 = eqQ_21_sysvq0asl(X60Qx_744, (string_0_sysvq0asl){
      .bytes_0 = 14081ull, .more_0 = NIM_NIL}
    );
    if  ((!X60Qx_745)) {
      {
        string_0_sysvq0asl X60Qx_746 = dollarQ_0_bachjlq201(x_141.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_746);
        nimStrDestroy(X60Qx_746);}}
    ;
    nimStrDestroy(X60Qx_744);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_141);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_743);}
  {
    X60Qt_0_IAarrayAiS64ZS0_braz3ue8c X60QconstRefTemp_42 = (X60Qt_0_IAarrayAiS64ZS0_braz3ue8c){
      .a = {
        }}
    ;
    openArray_0_Ij9i6zj_alg6wab0a X60Qx_747 = toOpenArray_0_I00u0s71_braz3ue8c((&X60QconstRefTemp_42));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm x_142 = full_3_funtz6gny(X60Qx_747, IL64(7), IL64(0));
    if  (x_142.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_141 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_142);
      eQdestroy_1_Iez2nr5_alg6wab0a(empty_0);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(a_15);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_582);
      exc_0_sysvq0asl = X60QexitExc_141;
      return x_142.fld_0;}
    ;
    string_0_sysvq0asl X60Qx_748 = dollarQ_0_bachjlq201(x_142.fld_1);
    NB8 X60Qx_749 = eqQ_21_sysvq0asl(X60Qx_748, (string_0_sysvq0asl){
      .bytes_0 = 14081ull, .more_0 = NIM_NIL}
    );
    if  ((!X60Qx_749)) {
      {
        string_0_sysvq0asl X60Qx_750 = dollarQ_0_bachjlq201(x_142.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_750);
        nimStrDestroy(X60Qx_750);}}
    ;
    nimStrDestroy(X60Qx_748);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_142);}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_142 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroy_1_Iez2nr5_alg6wab0a(empty_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(a_15);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_582);
  exc_0_sysvq0asl = X60QexitExc_142;
  return IL64(0);}
ErrorCode_0_sysvq0asl randomly_0_tesnzev1h1(void){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8 X60Qx_751 = randomState_0_ranycqv8i(IL64(0));
  if  (X60Qx_751.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_143 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_751);
    exc_0_sysvq0asl = X60QexitExc_143;
    return X60Qx_751.fld_0;}
  ;
  X60Qt_0_IAarrayAiS64ZS2_ans73xenm X60QconstRefTemp_0 = (X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
    .a = {
      IL64(2), IL64(3)}}
  ;
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_752 = toOpenArray_0_Iatvttu1_logcha8zn1((&X60QconstRefTemp_0));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_753 = rand_3_ranycqv8i(X60Qx_751.fld_1, X60Qx_752, IL64(0));
  if  (X60Qx_753.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_144 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_753);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_751);
    exc_0_sysvq0asl = X60QexitExc_144;
    return X60Qx_753.fld_0;}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_754 = shape_0_bachjlq201(X60Qx_753.fld_1);
  seq_0_Iotb7mc_alg6wab0a X60Qx_755 = atQ_0_Igs0bam1_ans73xenm((X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
    .a = {
      IL64(2), IL64(3)}}
  );
  NB8 X60Qx_756 = eqQ_25_Iobtno91_con0ljxz8(X60Qx_754, X60Qx_755);
  if  ((!X60Qx_756)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8 X60Qx_757 = randomState_0_ranycqv8i(IL64(0));
  if  (X60Qx_757.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_145 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_757);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_755);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_754);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_753);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_751);
    exc_0_sysvq0asl = X60QexitExc_145;
    return X60Qx_757.fld_0;}
  ;
  X60Qt_0_IAarrayAiS64ZS2_ans73xenm X60QconstRefTemp_1 = (X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
    .a = {
      IL64(2), IL64(3)}}
  ;
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_758 = toOpenArray_0_Iatvttu1_logcha8zn1((&X60QconstRefTemp_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_759 = normal_1_ranycqv8i(X60Qx_757.fld_1, 0.0, 1.0, X60Qx_758, IL64(0));
  if  (X60Qx_759.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_146 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_759);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_757);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_755);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_754);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_753);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_751);
    exc_0_sysvq0asl = X60QexitExc_146;
    return X60Qx_759.fld_0;}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_760 = shape_0_bachjlq201(X60Qx_759.fld_1);
  seq_0_Iotb7mc_alg6wab0a X60Qx_761 = atQ_0_Igs0bam1_ans73xenm((X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
    .a = {
      IL64(2), IL64(3)}}
  );
  NB8 X60Qx_762 = eqQ_25_Iobtno91_con0ljxz8(X60Qx_760, X60Qx_761);
  if  ((!X60Qx_762)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8 X60Qx_763 = randomState_0_ranycqv8i(IL64(0));
  if  (X60Qx_763.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_147 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_763);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_761);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_760);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_759);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_757);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_755);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_754);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_753);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_751);
    exc_0_sysvq0asl = X60QexitExc_147;
    return X60Qx_763.fld_0;}
  ;
  X60Qt_0_IAarrayAiS64ZS2_ans73xenm X60QconstRefTemp_2 = (X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
    .a = {
      IL64(2), IL64(3)}}
  ;
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_764 = toOpenArray_0_Iatvttu1_logcha8zn1((&X60QconstRefTemp_2));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_765 = normal_1_ranycqv8i(X60Qx_763.fld_1, 0.0, 1.0, X60Qx_764, IL64(1));
  if  (X60Qx_765.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_148 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_765);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_763);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_761);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_760);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_759);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_757);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_755);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_754);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_753);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_751);
    exc_0_sysvq0asl = X60QexitExc_148;
    return X60Qx_765.fld_0;}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_766 = shape_0_bachjlq201(X60Qx_765.fld_1);
  seq_0_Iotb7mc_alg6wab0a X60Qx_767 = atQ_0_Igs0bam1_ans73xenm((X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
    .a = {
      IL64(2), IL64(3)}}
  );
  NB8 X60Qx_768 = eqQ_25_Iobtno91_con0ljxz8(X60Qx_766, X60Qx_767);
  if  ((!X60Qx_768)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8 X60Qx_769 = randomState_0_ranycqv8i(IL64(0));
  if  (X60Qx_769.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_149 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_769);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_767);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_766);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_765);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_763);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_761);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_760);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_759);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_757);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_755);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_754);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_753);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_751);
    exc_0_sysvq0asl = X60QexitExc_149;
    return X60Qx_769.fld_0;}
  ;
  X60Qt_0_IAarrayAiS64ZS2_ans73xenm X60QconstRefTemp_3 = (X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
    .a = {
      IL64(2), IL64(3)}}
  ;
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_770 = toOpenArray_0_Iatvttu1_logcha8zn1((&X60QconstRefTemp_3));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_771 = randint_3_ranycqv8i(X60Qx_769.fld_1, IL64(0), IL64(9), X60Qx_770, IL64(3), IL64(0));
  if  (X60Qx_771.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_150 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_771);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_769);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_767);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_766);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_765);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_763);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_761);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_760);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_759);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_757);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_755);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_754);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_753);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_751);
    exc_0_sysvq0asl = X60QexitExc_150;
    return X60Qx_771.fld_0;}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_772 = shape_0_bachjlq201(X60Qx_771.fld_1);
  seq_0_Iotb7mc_alg6wab0a X60Qx_773 = atQ_0_Igs0bam1_ans73xenm((X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
    .a = {
      IL64(2), IL64(3)}}
  );
  NB8 X60Qx_774 = eqQ_25_Iobtno91_con0ljxz8(X60Qx_772, X60Qx_773);
  if  ((!X60Qx_774)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8 X60Qx_775 = randomState_0_ranycqv8i(IL64(0));
  if  (X60Qx_775.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_151 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_775);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_773);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_772);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_771);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_769);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_767);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_766);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_765);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_763);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_761);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_760);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_759);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_757);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_755);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_754);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_753);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_751);
    exc_0_sysvq0asl = X60QexitExc_151;
    return X60Qx_775.fld_0;}
  ;
  X60Qt_0_IAarrayAiS64ZS2_ans73xenm X60QconstRefTemp_4 = (X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
    .a = {
      IL64(2), IL64(3)}}
  ;
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_776 = toOpenArray_0_Iatvttu1_logcha8zn1((&X60QconstRefTemp_4));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_777 = randint_2_ranycqv8i(X60Qx_775.fld_1, IL64(0), IL64(9), X60Qx_776, IL64(1));
  if  (X60Qx_777.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_152 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_777);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_775);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_773);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_772);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_771);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_769);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_767);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_766);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_765);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_763);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_761);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_760);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_759);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_757);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_755);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_754);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_753);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_751);
    exc_0_sysvq0asl = X60QexitExc_152;
    return X60Qx_777.fld_0;}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_778 = shape_0_bachjlq201(X60Qx_777.fld_1);
  seq_0_Iotb7mc_alg6wab0a X60Qx_779 = atQ_0_Igs0bam1_ans73xenm((X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
    .a = {
      IL64(2), IL64(3)}}
  );
  NB8 X60Qx_780 = eqQ_25_Iobtno91_con0ljxz8(X60Qx_778, X60Qx_779);
  if  ((!X60Qx_780)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8 X60Qx_781 = randomState_0_ranycqv8i(IL64(0));
  if  (X60Qx_781.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_153 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_781);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_779);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_778);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_777);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_775);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_773);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_772);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_771);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_769);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_767);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_766);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_765);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_763);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_761);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_760);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_759);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_757);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_755);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_754);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_753);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_751);
    exc_0_sysvq0asl = X60QexitExc_153;
    return X60Qx_781.fld_0;}
  ;
  X60Qt_0_IAarrayAiS64ZS2_ans73xenm X60QconstRefTemp_5 = (X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
    .a = {
      IL64(2), IL64(2)}}
  ;
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_782 = toOpenArray_0_Iatvttu1_logcha8zn1((&X60QconstRefTemp_5));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_783 = choice_2_ranycqv8i(X60Qx_781.fld_1, IL64(5), X60Qx_782, NIM_FALSE, IL64(0));
  if  (X60Qx_783.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_154 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_783);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_781);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_779);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_778);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_777);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_775);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_773);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_772);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_771);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_769);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_767);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_766);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_765);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_763);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_761);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_760);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_759);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_757);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_755);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_754);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_753);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_751);
    exc_0_sysvq0asl = X60QexitExc_154;
    return X60Qx_783.fld_0;}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_784 = shape_0_bachjlq201(X60Qx_783.fld_1);
  seq_0_Iotb7mc_alg6wab0a X60Qx_785 = atQ_0_Igs0bam1_ans73xenm((X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
    .a = {
      IL64(2), IL64(2)}}
  );
  NB8 X60Qx_786 = eqQ_25_Iobtno91_con0ljxz8(X60Qx_784, X60Qx_785);
  if  ((!X60Qx_786)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8 X60Qx_787 = randomState_0_ranycqv8i(IL64(0));
  if  (X60Qx_787.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_155 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_787);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_785);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_784);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_783);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_781);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_779);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_778);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_777);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_775);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_773);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_772);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_771);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_769);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_767);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_766);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_765);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_763);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_761);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_760);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_759);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_757);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_755);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_754);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_753);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_751);
    exc_0_sysvq0asl = X60QexitExc_155;
    return X60Qx_787.fld_0;}
  ;
  X60Qt_0_IAarrayAiS64ZS2_ans73xenm X60QconstRefTemp_6 = (X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
    .a = {
      IL64(2), IL64(2)}}
  ;
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_788 = toOpenArray_0_Iatvttu1_logcha8zn1((&X60QconstRefTemp_6));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_789 = choice_2_ranycqv8i(X60Qx_787.fld_1, IL64(5), X60Qx_788, NIM_TRUE, IL64(1));
  if  (X60Qx_789.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_156 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_789);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_787);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_785);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_784);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_783);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_781);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_779);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_778);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_777);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_775);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_773);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_772);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_771);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_769);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_767);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_766);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_765);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_763);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_761);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_760);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_759);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_757);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_755);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_754);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_753);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_751);
    exc_0_sysvq0asl = X60QexitExc_156;
    return X60Qx_789.fld_0;}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_790 = shape_0_bachjlq201(X60Qx_789.fld_1);
  seq_0_Iotb7mc_alg6wab0a X60Qx_791 = atQ_0_Igs0bam1_ans73xenm((X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
    .a = {
      IL64(2), IL64(2)}}
  );
  NB8 X60Qx_792 = eqQ_25_Iobtno91_con0ljxz8(X60Qx_790, X60Qx_791);
  if  ((!X60Qx_792)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8 X60Qx_793 = randomState_0_ranycqv8i(IL64(0));
  if  (X60Qx_793.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_157 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_793);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_791);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_790);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_789);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_787);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_785);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_784);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_783);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_781);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_779);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_778);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_777);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_775);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_773);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_772);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_771);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_769);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_767);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_766);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_765);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_763);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_761);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_760);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_759);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_757);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_755);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_754);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_753);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_751);
    exc_0_sysvq0asl = X60QexitExc_157;
    return X60Qx_793.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_794 = arange_3_funtz6gny(IL64(5), IL64(0));
  if  (X60Qx_794.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_158 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_794);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_793);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_791);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_790);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_789);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_787);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_785);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_784);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_783);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_781);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_779);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_778);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_777);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_775);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_773);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_772);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_771);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_769);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_767);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_766);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_765);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_763);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_761);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_760);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_759);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_757);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_755);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_754);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_753);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_751);
    exc_0_sysvq0asl = X60QexitExc_158;
    return X60Qx_794.fld_0;}
  ;
  X60Qt_0_IAarrayAiS64ZS2_ans73xenm X60QconstRefTemp_7 = (X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
    .a = {
      IL64(2), IL64(2)}}
  ;
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_795 = toOpenArray_0_Iatvttu1_logcha8zn1((&X60QconstRefTemp_7));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_796 = choice_8_ranycqv8i(X60Qx_793.fld_1, X60Qx_794.fld_1, X60Qx_795, NIM_FALSE);
  if  (X60Qx_796.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_159 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_796);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_794);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_793);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_791);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_790);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_789);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_787);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_785);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_784);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_783);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_781);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_779);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_778);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_777);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_775);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_773);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_772);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_771);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_769);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_767);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_766);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_765);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_763);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_761);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_760);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_759);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_757);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_755);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_754);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_753);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_751);
    exc_0_sysvq0asl = X60QexitExc_159;
    return X60Qx_796.fld_0;}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_797 = shape_0_bachjlq201(X60Qx_796.fld_1);
  seq_0_Iotb7mc_alg6wab0a X60Qx_798 = atQ_0_Igs0bam1_ans73xenm((X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
    .a = {
      IL64(2), IL64(2)}}
  );
  NB8 X60Qx_799 = eqQ_25_Iobtno91_con0ljxz8(X60Qx_797, X60Qx_798);
  if  ((!X60Qx_799)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8 X60Qx_800 = randomState_0_ranycqv8i(IL64(0));
  if  (X60Qx_800.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_160 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_800);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_798);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_797);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_796);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_794);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_793);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_791);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_790);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_789);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_787);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_785);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_784);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_783);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_781);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_779);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_778);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_777);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_775);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_773);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_772);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_771);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_769);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_767);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_766);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_765);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_763);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_761);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_760);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_759);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_757);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_755);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_754);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_753);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_751);
    exc_0_sysvq0asl = X60QexitExc_160;
    return X60Qx_800.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_801 = arange_3_funtz6gny(IL64(2), IL64(0));
  if  (X60Qx_801.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_161 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_801);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_800);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_798);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_797);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_796);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_794);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_793);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_791);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_790);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_789);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_787);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_785);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_784);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_783);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_781);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_779);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_778);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_777);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_775);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_773);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_772);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_771);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_769);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_767);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_766);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_765);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_763);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_761);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_760);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_759);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_757);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_755);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_754);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_753);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_751);
    exc_0_sysvq0asl = X60QexitExc_161;
    return X60Qx_801.fld_0;}
  ;
  X60Qt_0_IAarrayAiS64ZS2_ans73xenm X60QconstRefTemp_8 = (X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
    .a = {
      IL64(2), IL64(2)}}
  ;
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_802 = toOpenArray_0_Iatvttu1_logcha8zn1((&X60QconstRefTemp_8));
  X60Qt_0_IAarrayAfS64ZS2_ask5c81m5 X60QconstRefTemp_9 = (X60Qt_0_IAarrayAfS64ZS2_ask5c81m5){
    .a = {
      0.5, 0.5}}
  ;
  openArray_0_I8jqt5c1_ask5c81m5 X60Qx_803 = toOpenArray_0_I4t9o4d_ask5c81m5((&X60QconstRefTemp_9));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_804 = asarray_0_I3vc22c1_ask8eew22(X60Qx_803, IL64(0));
  if  (X60Qx_804.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_162 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_804);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_801);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_800);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_798);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_797);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_796);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_794);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_793);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_791);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_790);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_789);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_787);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_785);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_784);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_783);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_781);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_779);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_778);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_777);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_775);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_773);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_772);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_771);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_769);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_767);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_766);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_765);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_763);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_761);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_760);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_759);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_757);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_755);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_754);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_753);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_751);
    exc_0_sysvq0asl = X60QexitExc_162;
    return X60Qx_804.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_805 = choice_9_ranycqv8i(X60Qx_800.fld_1, X60Qx_801.fld_1, X60Qx_802, X60Qx_804.fld_1, NIM_TRUE);
  if  (X60Qx_805.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_163 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_805);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_804);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_801);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_800);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_798);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_797);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_796);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_794);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_793);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_791);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_790);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_789);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_787);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_785);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_784);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_783);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_781);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_779);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_778);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_777);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_775);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_773);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_772);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_771);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_769);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_767);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_766);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_765);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_763);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_761);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_760);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_759);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_757);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_755);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_754);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_753);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_751);
    exc_0_sysvq0asl = X60QexitExc_163;
    return X60Qx_805.fld_0;}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_806 = shape_0_bachjlq201(X60Qx_805.fld_1);
  seq_0_Iotb7mc_alg6wab0a X60Qx_807 = atQ_0_Igs0bam1_ans73xenm((X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
    .a = {
      IL64(2), IL64(2)}}
  );
  NB8 X60Qx_808 = eqQ_25_Iobtno91_con0ljxz8(X60Qx_806, X60Qx_807);
  if  ((!X60Qx_808)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8 X60Qx_809 = randomState_0_ranycqv8i(IL64(0));
  if  (X60Qx_809.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_164 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_809);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_807);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_806);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_805);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_804);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_801);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_800);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_798);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_797);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_796);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_794);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_793);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_791);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_790);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_789);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_787);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_785);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_784);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_783);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_781);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_779);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_778);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_777);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_775);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_773);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_772);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_771);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_769);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_767);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_766);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_765);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_763);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_761);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_760);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_759);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_757);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_755);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_754);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_753);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_751);
    exc_0_sysvq0asl = X60QexitExc_164;
    return X60Qx_809.fld_0;}
  ;
  X60Qt_0_IAarrayAiS64ZS1_ans73xenm X60QconstRefTemp_10 = (X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
    .a = {
      IL64(2)}}
  ;
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_810 = toOpenArray_0_I55vxv1_elef3abwb1((&X60QconstRefTemp_10));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_811 = uniform_1_ranycqv8i(X60Qx_809.fld_1, 0.0, 1.0, X60Qx_810, IL64(1));
  if  (X60Qx_811.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_165 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_811);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_809);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_807);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_806);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_805);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_804);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_801);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_800);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_798);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_797);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_796);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_794);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_793);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_791);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_790);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_789);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_787);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_785);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_784);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_783);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_781);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_779);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_778);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_777);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_775);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_773);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_772);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_771);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_769);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_767);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_766);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_765);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_763);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_761);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_760);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_759);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_757);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_755);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_754);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_753);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_751);
    exc_0_sysvq0asl = X60QexitExc_165;
    return X60Qx_811.fld_0;}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_812 = shape_0_bachjlq201(X60Qx_811.fld_1);
  seq_0_Iotb7mc_alg6wab0a X60Qx_813 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
    .a = {
      IL64(2)}}
  );
  NB8 X60Qx_814 = eqQ_25_Iobtno91_con0ljxz8(X60Qx_812, X60Qx_813);
  if  ((!X60Qx_814)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8 X60Qx_815 = randomState_0_ranycqv8i(IL64(0));
  if  (X60Qx_815.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_166 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_815);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_813);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_812);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_811);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_809);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_807);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_806);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_805);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_804);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_801);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_800);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_798);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_797);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_796);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_794);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_793);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_791);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_790);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_789);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_787);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_785);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_784);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_783);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_781);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_779);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_778);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_777);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_775);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_773);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_772);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_771);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_769);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_767);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_766);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_765);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_763);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_761);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_760);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_759);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_757);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_755);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_754);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_753);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_751);
    exc_0_sysvq0asl = X60QexitExc_166;
    return X60Qx_815.fld_0;}
  ;
  X60Qt_0_IAarrayAiS64ZS1_ans73xenm X60QconstRefTemp_11 = (X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
    .a = {
      IL64(2)}}
  ;
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_816 = toOpenArray_0_I55vxv1_elef3abwb1((&X60QconstRefTemp_11));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_817 = randomSample_1_ranycqv8i(X60Qx_815.fld_1, X60Qx_816, IL64(1));
  if  (X60Qx_817.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_167 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_817);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_815);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_813);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_812);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_811);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_809);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_807);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_806);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_805);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_804);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_801);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_800);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_798);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_797);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_796);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_794);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_793);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_791);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_790);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_789);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_787);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_785);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_784);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_783);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_781);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_779);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_778);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_777);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_775);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_773);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_772);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_771);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_769);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_767);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_766);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_765);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_763);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_761);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_760);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_759);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_757);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_755);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_754);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_753);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_751);
    exc_0_sysvq0asl = X60QexitExc_167;
    return X60Qx_817.fld_0;}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_818 = shape_0_bachjlq201(X60Qx_817.fld_1);
  seq_0_Iotb7mc_alg6wab0a X60Qx_819 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
    .a = {
      IL64(2)}}
  );
  NB8 X60Qx_820 = eqQ_25_Iobtno91_con0ljxz8(X60Qx_818, X60Qx_819);
  if  ((!X60Qx_820)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8 X60Qx_821 = randomState_0_ranycqv8i(IL64(0));
  if  (X60Qx_821.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_168 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_821);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_819);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_818);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_817);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_815);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_813);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_812);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_811);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_809);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_807);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_806);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_805);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_804);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_801);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_800);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_798);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_797);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_796);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_794);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_793);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_791);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_790);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_789);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_787);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_785);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_784);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_783);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_781);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_779);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_778);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_777);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_775);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_773);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_772);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_771);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_769);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_767);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_766);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_765);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_763);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_761);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_760);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_759);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_757);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_755);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_754);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_753);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_751);
    exc_0_sysvq0asl = X60QexitExc_168;
    return X60Qx_821.fld_0;}
  ;
  X60Qt_0_IAarrayAiS64ZS1_ans73xenm X60QconstRefTemp_12 = (X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
    .a = {
      IL64(2)}}
  ;
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_822 = toOpenArray_0_I55vxv1_elef3abwb1((&X60QconstRefTemp_12));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_823 = standardNormal_1_ranycqv8i(X60Qx_821.fld_1, X60Qx_822, IL64(1));
  if  (X60Qx_823.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_169 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_823);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_821);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_819);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_818);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_817);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_815);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_813);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_812);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_811);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_809);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_807);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_806);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_805);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_804);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_801);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_800);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_798);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_797);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_796);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_794);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_793);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_791);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_790);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_789);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_787);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_785);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_784);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_783);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_781);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_779);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_778);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_777);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_775);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_773);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_772);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_771);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_769);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_767);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_766);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_765);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_763);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_761);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_760);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_759);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_757);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_755);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_754);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_753);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_751);
    exc_0_sysvq0asl = X60QexitExc_169;
    return X60Qx_823.fld_0;}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_824 = shape_0_bachjlq201(X60Qx_823.fld_1);
  seq_0_Iotb7mc_alg6wab0a X60Qx_825 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
    .a = {
      IL64(2)}}
  );
  NB8 X60Qx_826 = eqQ_25_Iobtno91_con0ljxz8(X60Qx_824, X60Qx_825);
  if  ((!X60Qx_826)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8 X60Qx_827 = randomState_0_ranycqv8i(IL64(0));
  if  (X60Qx_827.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_170 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_827);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_825);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_824);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_823);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_821);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_819);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_818);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_817);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_815);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_813);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_812);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_811);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_809);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_807);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_806);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_805);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_804);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_801);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_800);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_798);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_797);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_796);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_794);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_793);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_791);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_790);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_789);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_787);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_785);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_784);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_783);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_781);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_779);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_778);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_777);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_775);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_773);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_772);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_771);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_769);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_767);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_766);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_765);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_763);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_761);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_760);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_759);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_757);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_755);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_754);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_753);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_751);
    exc_0_sysvq0asl = X60QexitExc_170;
    return X60Qx_827.fld_0;}
  ;
  X60Qt_0_IAarrayAiS64ZS1_ans73xenm X60QconstRefTemp_13 = (X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
    .a = {
      IL64(2)}}
  ;
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_828 = toOpenArray_0_I55vxv1_elef3abwb1((&X60QconstRefTemp_13));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_829 = exponential_2_ranycqv8i(X60Qx_827.fld_1, 1.0, X60Qx_828, IL64(1));
  if  (X60Qx_829.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_171 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_829);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_827);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_825);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_824);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_823);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_821);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_819);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_818);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_817);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_815);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_813);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_812);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_811);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_809);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_807);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_806);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_805);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_804);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_801);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_800);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_798);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_797);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_796);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_794);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_793);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_791);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_790);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_789);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_787);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_785);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_784);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_783);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_781);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_779);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_778);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_777);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_775);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_773);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_772);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_771);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_769);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_767);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_766);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_765);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_763);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_761);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_760);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_759);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_757);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_755);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_754);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_753);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_751);
    exc_0_sysvq0asl = X60QexitExc_171;
    return X60Qx_829.fld_0;}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_830 = shape_0_bachjlq201(X60Qx_829.fld_1);
  seq_0_Iotb7mc_alg6wab0a X60Qx_831 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
    .a = {
      IL64(2)}}
  );
  NB8 X60Qx_832 = eqQ_25_Iobtno91_con0ljxz8(X60Qx_830, X60Qx_831);
  if  ((!X60Qx_832)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  {
    X60Qt_0_IAarrayAiS64ZS2_ans73xenm X60QconstRefTemp_14 = (X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
      .a = {
        IL64(1), IL64(2)}}
    ;
    openArray_0_Ij9i6zj_alg6wab0a X60Qx_833 = toOpenArray_0_Iatvttu1_logcha8zn1((&X60QconstRefTemp_14));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8 X60Qx_834 = randomState_2_ranycqv8i(X60Qx_833);
    if  (X60Qx_834.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_172 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_834);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_831);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_830);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_829);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_827);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_825);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_824);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_823);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_821);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_819);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_818);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_817);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_815);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_813);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_812);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_811);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_809);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_807);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_806);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_805);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_804);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_801);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_800);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_798);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_797);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_796);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_794);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_793);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_791);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_790);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_789);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_787);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_785);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_784);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_783);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_781);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_779);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_778);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_777);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_775);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_773);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_772);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_771);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_769);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_767);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_766);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_765);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_763);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_761);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_760);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_759);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_757);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_755);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_754);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_753);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_751);
      exc_0_sysvq0asl = X60QexitExc_172;
      return X60Qx_834.fld_0;}
    ;
    X60Qt_0_IAarrayAiS64ZS1_ans73xenm X60QconstRefTemp_15 = (X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
      .a = {
        IL64(2)}}
    ;
    openArray_0_Ij9i6zj_alg6wab0a X60Qx_835 = toOpenArray_0_I55vxv1_elef3abwb1((&X60QconstRefTemp_15));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm x_143 = rand_3_ranycqv8i(X60Qx_834.fld_1, X60Qx_835, IL64(0));
    if  (x_143.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_173 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_143);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_834);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_831);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_830);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_829);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_827);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_825);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_824);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_823);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_821);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_819);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_818);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_817);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_815);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_813);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_812);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_811);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_809);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_807);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_806);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_805);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_804);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_801);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_800);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_798);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_797);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_796);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_794);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_793);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_791);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_790);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_789);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_787);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_785);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_784);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_783);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_781);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_779);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_778);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_777);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_775);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_773);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_772);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_771);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_769);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_767);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_766);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_765);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_763);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_761);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_760);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_759);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_757);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_755);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_754);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_753);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_751);
      exc_0_sysvq0asl = X60QexitExc_173;
      return x_143.fld_0;}
    ;
    string_0_sysvq0asl X60Qx_836 = dollarQ_0_bachjlq201(x_143.fld_1);
    seq_0_Iotb7mc_alg6wab0a X60Qx_837 = atQ_0_Igs0bam1_ans73xenm((X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
      .a = {
        IL64(1), IL64(2)}}
    );
    openArray_0_Ij9i6zj_alg6wab0a X60Qx_838 = toOpenArray_1_I0f1kd4_ans73xenm((&X60Qx_837));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8 X60Qx_839 = randomState_2_ranycqv8i(X60Qx_838);
    if  (X60Qx_839.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_174 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_839);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_837);
      nimStrDestroy(X60Qx_836);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_143);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_834);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_831);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_830);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_829);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_827);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_825);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_824);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_823);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_821);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_819);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_818);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_817);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_815);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_813);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_812);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_811);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_809);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_807);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_806);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_805);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_804);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_801);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_800);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_798);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_797);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_796);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_794);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_793);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_791);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_790);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_789);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_787);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_785);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_784);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_783);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_781);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_779);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_778);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_777);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_775);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_773);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_772);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_771);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_769);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_767);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_766);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_765);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_763);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_761);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_760);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_759);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_757);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_755);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_754);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_753);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_751);
      exc_0_sysvq0asl = X60QexitExc_174;
      return X60Qx_839.fld_0;}
    ;
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_840 = rand_1_ranycqv8i(X60Qx_839.fld_1, IL64(2), IL64(0));
    if  (X60Qx_840.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_175 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_840);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_839);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_837);
      nimStrDestroy(X60Qx_836);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_143);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_834);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_831);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_830);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_829);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_827);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_825);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_824);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_823);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_821);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_819);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_818);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_817);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_815);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_813);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_812);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_811);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_809);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_807);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_806);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_805);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_804);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_801);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_800);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_798);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_797);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_796);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_794);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_793);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_791);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_790);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_789);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_787);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_785);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_784);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_783);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_781);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_779);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_778);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_777);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_775);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_773);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_772);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_771);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_769);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_767);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_766);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_765);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_763);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_761);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_760);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_759);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_757);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_755);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_754);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_753);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_751);
      exc_0_sysvq0asl = X60QexitExc_175;
      return X60Qx_840.fld_0;}
    ;
    string_0_sysvq0asl X60Qx_841 = dollarQ_0_bachjlq201(X60Qx_840.fld_1);
    NB8 X60Qx_842 = eqQ_21_sysvq0asl(X60Qx_836, X60Qx_841);
    if  ((!X60Qx_842)) {
      {
        string_0_sysvq0asl X60Qx_843 = dollarQ_0_bachjlq201(x_143.fld_1);
        failedAssertImpl_0_assy765wm(X60Qx_843);
        nimStrDestroy(X60Qx_843);}}
    ;
    nimStrDestroy(X60Qx_841);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_840);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_839);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_837);
    nimStrDestroy(X60Qx_836);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(x_143);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_834);}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_176 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_831);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_830);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_829);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_827);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_825);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_824);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_823);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_821);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_819);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_818);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_817);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_815);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_813);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_812);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_811);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_809);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_807);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_806);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_805);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_804);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_801);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_800);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_798);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_797);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_796);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_794);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_793);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_791);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_790);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_789);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_787);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_785);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_784);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_783);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_781);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_779);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_778);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_777);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_775);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_773);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_772);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_771);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_769);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_767);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_766);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_765);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_763);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_761);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_760);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_759);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_757);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_755);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_754);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qx_753);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qx_751);
  exc_0_sysvq0asl = X60QexitExc_176;
  return IL64(0);}
ErrorCode_0_sysvq0asl check_0_tesnzev1h1(void){
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = lists_0_tesnzev1h1();
  if  (X60QcanRaise_0) {
    return X60QcanRaise_0;}
  ;
  ErrorCode_0_sysvq0asl X60QcanRaise_1 = numbers_0_tesnzev1h1();
  if  (X60QcanRaise_1) {
    return X60QcanRaise_1;}
  ;
  ErrorCode_0_sysvq0asl X60QcanRaise_2 = places_0_tesnzev1h1();
  if  (X60QcanRaise_2) {
    return X60QcanRaise_2;}
  ;
  ErrorCode_0_sysvq0asl X60QcanRaise_3 = beside_0_tesnzev1h1();
  if  (X60QcanRaise_3) {
    return X60QcanRaise_3;}
  ;
  ErrorCode_0_sysvq0asl X60QcanRaise_4 = shapesAndAxes_0_tesnzev1h1();
  if  (X60QcanRaise_4) {
    return X60QcanRaise_4;}
  ;
  ErrorCode_0_sysvq0asl X60QcanRaise_5 = randomly_0_tesnzev1h1();
  if  (X60QcanRaise_5) {
    return X60QcanRaise_5;}
  ;
  return IL64(0);}
seq_0_Idrttvc_tesnzev1h1 atQ_0_Ipk46pt_tesnzev1h1(X60Qt_0_IAarrayAR0AiS64ZS2ZS3_tesnzev1h1 a_23){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Idrttvc_tesnzev1h1 result_56;
  {
    NI64 sizeX60QbX60Qh_104 = ((NI64)(((NI64)(((NI64)((NI64)IL64(2))) - ((NI64)((NI64)IL64(0))))) + IL64(1)));
    {
      if  (sizeX60QbX60Qh_104 == IL64(0)) {
        result_56 = (seq_0_Idrttvc_tesnzev1h1){
          .len_0 = sizeX60QbX60Qh_104, .data_0 = NIM_NIL}
        ;}
      else {
        NI64 memSizeX60Qh_106;
        {
          {
            NI64 X60QconstRefTempX60Qh_112;
            LENGC_OVF_ = __builtin_mul_overflow(sizeX60QbX60Qh_104, sizeof(X60Qt_0_IAarrayAiS64ZS2_ans73xenm), &X60QconstRefTempX60Qh_112);
            memSizeX60Qh_106 = X60QconstRefTempX60Qh_112;
            if  (LENGC_OVF_) {
              goto XC2QXB4QctX60Qh_114;}
            ;
            XC2QXB4QczX60Qh_113: ;
            if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60QbX60Qh_104))) {
              goto XC2QXB4QceX60Qh_115;}
            ;
            XC2QXB4QctX60Qh_114: ;
            {
              memSizeX60Qh_106 = ((NI64)IL64(9223372036854775807));}
            XC2QXB4QceX60Qh_115: ;
            returnLabelX60Qh_116: ;}}
        void* X60QxX60Qh_107 = alloc_1_sysvq0asl(memSizeX60Qh_106);
        result_56 = (seq_0_Idrttvc_tesnzev1h1){
          .len_0 = sizeX60QbX60Qh_104, .data_0 = ((X60Qt_0_IAarrayAiS64ZS2_ans73xenm*)X60QxX60Qh_107)}
        ;
        if  ((!(result_56.data_0 == NIM_NIL))) {
          string_0_sysvq0asl X60QxX60Qh_108 = (string_0_sysvq0asl){
            .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
          ;}
        else {
          result_56.len_0 = IL64(0);
          oomHandler_0_sysvq0asl(memSizeX60Qh_106);}
        ;}
      ;
      returnLabelX60Qh_109: ;}}
  if  ((!(result_56.data_0 == NIM_NIL))) {
    NI64 i_2 = IL64(0);
    if  (i_2 < ((NI64)(((NI64)(((NI64)((NI64)IL64(2))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))) {
      while  (NIM_TRUE) {
        result_56.data_0[i_2] = a_23.a[((NI)((NI64)(i_2 + ((NI64)((NI64)IL64(0))))))];
        i_2 = ((NI64)(i_2 + IL64(1)));
        if (!(i_2 < ((NI64)(((NI64)(((NI64)((NI64)IL64(2))) - ((NI64)((NI64)IL64(0))))) + IL64(1))))) break;}}
    ;
    XC2QXB4Qlx_1: ;}
  else {
    }
  ;
  return result_56;}
static inline openArray_0_Iztnliv_tes5qf0171 toOpenArray_1_Id9c2ui1_tesnzev1h1(seq_0_Idrttvc_tesnzev1h1* s_14){
  openArray_0_Iztnliv_tes5qf0171 result_58;
  X60Qt_0_IAarrayAiS64ZS2_ans73xenm* X60Qx_857;
  {
    {
      X60Qx_857 = (*s_14).data_0;
      returnLabelX60Qh_119: ;}}
  result_58 = (openArray_0_Iztnliv_tes5qf0171){
    .a_0 = X60Qx_857, .len_0 = (*s_14).len_0}
  ;
  return result_58;}
static inline openArray_0_I1j8mmx1_tesnzev1h1 toOpenArray_0_I6i6on91_tesnzev1h1(X60Qt_0_IAarrayAR0AR0AiS64ZS2ZS2ZS1_tesnzev1h1* x_164){
  openArray_0_I1j8mmx1_tesnzev1h1 result_70;
  if  (((NI64)(((NI64)(((NI64)((NI64)IL64(0))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
    {
      result_70 = (openArray_0_I1j8mmx1_tesnzev1h1){
        .a_0 = NIM_NIL, .len_0 = IL64(0)}
      ;}}
  else {
    {
      result_70 = (openArray_0_I1j8mmx1_tesnzev1h1){
        .a_0 = ((X60Qt_0_IAarrayAR0AiS64ZS2ZS2_tes5qf0171*)(&(*x_164))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(0))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
      ;}}
  ;
  return result_70;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_0_Iptbkt3_tesnzev1h1(openArray_0_I1j8mmx1_tesnzev1h1 x_165, Backend_0_dis5o5k5u1 backend_32){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_73;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_143 = (&(*(&result_73)).fld_1);
        {
          (*destX60Qh_143) = NIM_NIL;
          returnLabelX60Qh_144: ;}}
      returnLabelX60Qh_142: ;}}
  result_73.fld_0 = IL64(0);
  DType_0_dtyez3dct1 X60Qx_862;
  {
    {
      {
        {
          X60Qx_862 = heldByLists_1_funtz6gny();
          returnLabelX60Qh_148: ;}}
      returnLabelX60Qh_146: ;}}
  DType_0_dtyez3dct1 X60Qx_863 = fitted_0_defnmf4di(X60Qx_862, backend_32);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0;
  {
    {
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_163 = (&(*(&X60QcanRaise_0)).fld_1);
            {
              (*destX60Qh_163) = NIM_NIL;
              returnLabelX60Qh_164: ;}}
          returnLabelX60Qh_162: ;}}
      X60QcanRaise_0.fld_0 = IL64(0);
      Values_0_val65rcmq1 gatheredX60Qh_153 = noNumbersYet_0_funtz6gny(X60Qx_863);
      ErrorCode_0_sysvq0asl X60QcanRaiseX60Qh_154 = gatherLists_0_Isdfh151_tesnzev1h1((&gatheredX60Qh_153), x_165, IL64(0));
      if  (X60QcanRaiseX60Qh_154) {
        X60QcanRaise_0.fld_0 = X60QcanRaiseX60Qh_154;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_155 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&gatheredX60Qh_153));
        exc_0_sysvq0asl = X60QexitExcX60Qh_155;
        goto returnLabelX60Qh_160;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaiseX60Qh_156 = arrayOfGathered_0_funtz6gny((&gatheredX60Qh_153), backend_32);
      if  (X60QcanRaiseX60Qh_156.fld_0) {
        X60QcanRaise_0.fld_0 = X60QcanRaiseX60Qh_156.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_157 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_167 = X60QcanRaiseX60Qh_156.fld_1;
              {
                if  (destX60Qh_167) {
                  NB8 X60QxX60Qh_168 = arcDec_0_sysvq0asl((&(*destX60Qh_167).r_00));
                  if  (X60QxX60Qh_168) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_167).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_167);}
                  ;}
                ;
                returnLabelX60Qh_169: ;}}
            returnLabelX60Qh_166: ;}}
        eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&gatheredX60Qh_153));
        exc_0_sysvq0asl = X60QexitExcX60Qh_157;
        goto returnLabelX60Qh_160;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60QlhsX60Qh_158 = (&X60QcanRaise_0.fld_1);
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_170 = (*X60QlhsX60Qh_158);
        {
          if  (destX60Qh_170) {
            NB8 X60QxX60Qh_171 = arcDec_0_sysvq0asl((&(*destX60Qh_170).r_00));
            if  (X60QxX60Qh_171) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_170).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_170);}
            ;}
          ;
          returnLabelX60Qh_172: ;}}
      (*X60QlhsX60Qh_158) = X60QcanRaiseX60Qh_156.fld_1;
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_173 = (&X60QcanRaiseX60Qh_156.fld_1);
        {
          (*destX60Qh_173) = NIM_NIL;
          returnLabelX60Qh_174: ;}}
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_159 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_177 = X60QcanRaiseX60Qh_156.fld_1;
            {
              if  (destX60Qh_177) {
                NB8 X60QxX60Qh_178 = arcDec_0_sysvq0asl((&(*destX60Qh_177).r_00));
                if  (X60QxX60Qh_178) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_177).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_177);}
                ;}
              ;
              returnLabelX60Qh_179: ;}}
          returnLabelX60Qh_176: ;}}
      eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&gatheredX60Qh_153));
      exc_0_sysvq0asl = X60QexitExcX60Qh_159;
      returnLabelX60Qh_160: ;}}
  if  (X60QcanRaise_0.fld_0) {
    result_73.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_191 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_182 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_182) {
              NB8 X60QxX60Qh_183 = arcDec_0_sysvq0asl((&(*destX60Qh_182).r_00));
              if  (X60QxX60Qh_183) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_182).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_182);}
              ;}
            ;
            returnLabelX60Qh_184: ;}}
        returnLabelX60Qh_181: ;}}
    exc_0_sysvq0asl = X60QexitExc_191;
    return result_73;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_24 = (&result_73.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_185 = (*X60Qlhs_24);
    {
      if  (destX60Qh_185) {
        NB8 X60QxX60Qh_186 = arcDec_0_sysvq0asl((&(*destX60Qh_185).r_00));
        if  (X60QxX60Qh_186) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_185).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_185);}
        ;}
      ;
      returnLabelX60Qh_187: ;}}
  (*X60Qlhs_24) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_188 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_188) = NIM_NIL;
      returnLabelX60Qh_189: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_192 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_192 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_192) {
            NB8 X60QxX60Qh_193 = arcDec_0_sysvq0asl((&(*destX60Qh_192).r_00));
            if  (X60QxX60Qh_193) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_192).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_192);}
            ;}
          ;
          returnLabelX60Qh_194: ;}}
      returnLabelX60Qh_191: ;}}
  exc_0_sysvq0asl = X60QexitExc_192;
  return result_73;}
static inline openArray_0_Ippt7jr1_tesnzev1h1 toOpenArray_0_Ipx6t8q1_tesnzev1h1(X60Qt_0_IAarrayAR0AR0AR0AR0AiS64ZS1ZS2ZS1ZS1ZS1_tesnzev1h1* x_167){
  openArray_0_Ippt7jr1_tesnzev1h1 result_75;
  if  (((NI64)(((NI64)(((NI64)((NI64)IL64(0))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
    {
      result_75 = (openArray_0_Ippt7jr1_tesnzev1h1){
        .a_0 = NIM_NIL, .len_0 = IL64(0)}
      ;}}
  else {
    {
      result_75 = (openArray_0_Ippt7jr1_tesnzev1h1){
        .a_0 = ((X60Qt_0_IAarrayAR0AR0AR0AiS64ZS1ZS2ZS1ZS1_tesnzev1h1*)(&(*x_167))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(0))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
      ;}}
  ;
  return result_75;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_0_Ibzfyhh_tesnzev1h1(openArray_0_Ippt7jr1_tesnzev1h1 x_168, Backend_0_dis5o5k5u1 backend_34){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_78;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_197 = (&(*(&result_78)).fld_1);
        {
          (*destX60Qh_197) = NIM_NIL;
          returnLabelX60Qh_198: ;}}
      returnLabelX60Qh_196: ;}}
  result_78.fld_0 = IL64(0);
  DType_0_dtyez3dct1 X60Qx_864;
  {
    {
      {
        {
          {
            {
              {
                {
                  X60Qx_864 = heldByLists_1_funtz6gny();
                  returnLabelX60Qh_206: ;}}
              returnLabelX60Qh_204: ;}}
          returnLabelX60Qh_202: ;}}
      returnLabelX60Qh_200: ;}}
  DType_0_dtyez3dct1 X60Qx_865 = fitted_0_defnmf4di(X60Qx_864, backend_34);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0;
  {
    {
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_221 = (&(*(&X60QcanRaise_0)).fld_1);
            {
              (*destX60Qh_221) = NIM_NIL;
              returnLabelX60Qh_222: ;}}
          returnLabelX60Qh_220: ;}}
      X60QcanRaise_0.fld_0 = IL64(0);
      Values_0_val65rcmq1 gatheredX60Qh_211 = noNumbersYet_0_funtz6gny(X60Qx_865);
      ErrorCode_0_sysvq0asl X60QcanRaiseX60Qh_212 = gatherLists_0_I93381r_tesnzev1h1((&gatheredX60Qh_211), x_168, IL64(0));
      if  (X60QcanRaiseX60Qh_212) {
        X60QcanRaise_0.fld_0 = X60QcanRaiseX60Qh_212;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_213 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&gatheredX60Qh_211));
        exc_0_sysvq0asl = X60QexitExcX60Qh_213;
        goto returnLabelX60Qh_218;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaiseX60Qh_214 = arrayOfGathered_0_funtz6gny((&gatheredX60Qh_211), backend_34);
      if  (X60QcanRaiseX60Qh_214.fld_0) {
        X60QcanRaise_0.fld_0 = X60QcanRaiseX60Qh_214.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_215 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_225 = X60QcanRaiseX60Qh_214.fld_1;
              {
                if  (destX60Qh_225) {
                  NB8 X60QxX60Qh_226 = arcDec_0_sysvq0asl((&(*destX60Qh_225).r_00));
                  if  (X60QxX60Qh_226) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_225).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_225);}
                  ;}
                ;
                returnLabelX60Qh_227: ;}}
            returnLabelX60Qh_224: ;}}
        eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&gatheredX60Qh_211));
        exc_0_sysvq0asl = X60QexitExcX60Qh_215;
        goto returnLabelX60Qh_218;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60QlhsX60Qh_216 = (&X60QcanRaise_0.fld_1);
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_228 = (*X60QlhsX60Qh_216);
        {
          if  (destX60Qh_228) {
            NB8 X60QxX60Qh_229 = arcDec_0_sysvq0asl((&(*destX60Qh_228).r_00));
            if  (X60QxX60Qh_229) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_228).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_228);}
            ;}
          ;
          returnLabelX60Qh_230: ;}}
      (*X60QlhsX60Qh_216) = X60QcanRaiseX60Qh_214.fld_1;
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_231 = (&X60QcanRaiseX60Qh_214.fld_1);
        {
          (*destX60Qh_231) = NIM_NIL;
          returnLabelX60Qh_232: ;}}
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_217 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_235 = X60QcanRaiseX60Qh_214.fld_1;
            {
              if  (destX60Qh_235) {
                NB8 X60QxX60Qh_236 = arcDec_0_sysvq0asl((&(*destX60Qh_235).r_00));
                if  (X60QxX60Qh_236) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_235).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_235);}
                ;}
              ;
              returnLabelX60Qh_237: ;}}
          returnLabelX60Qh_234: ;}}
      eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&gatheredX60Qh_211));
      exc_0_sysvq0asl = X60QexitExcX60Qh_217;
      returnLabelX60Qh_218: ;}}
  if  (X60QcanRaise_0.fld_0) {
    result_78.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_193 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_240 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_240) {
              NB8 X60QxX60Qh_241 = arcDec_0_sysvq0asl((&(*destX60Qh_240).r_00));
              if  (X60QxX60Qh_241) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_240).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_240);}
              ;}
            ;
            returnLabelX60Qh_242: ;}}
        returnLabelX60Qh_239: ;}}
    exc_0_sysvq0asl = X60QexitExc_193;
    return result_78;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_25 = (&result_78.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_243 = (*X60Qlhs_25);
    {
      if  (destX60Qh_243) {
        NB8 X60QxX60Qh_244 = arcDec_0_sysvq0asl((&(*destX60Qh_243).r_00));
        if  (X60QxX60Qh_244) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_243).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_243);}
        ;}
      ;
      returnLabelX60Qh_245: ;}}
  (*X60Qlhs_25) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_246 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_246) = NIM_NIL;
      returnLabelX60Qh_247: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_194 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_250 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_250) {
            NB8 X60QxX60Qh_251 = arcDec_0_sysvq0asl((&(*destX60Qh_250).r_00));
            if  (X60QxX60Qh_251) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_250).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_250);}
            ;}
          ;
          returnLabelX60Qh_252: ;}}
      returnLabelX60Qh_249: ;}}
  exc_0_sysvq0asl = X60QexitExc_194;
  return result_78;}
static inline seq_0_Izimvvd1_ans73xenm newSeqUninit_0_I02czk9X60Qbody_0_tesnzev1h1(NI64 sizeX60Qb_6){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Izimvvd1_ans73xenm result_82;
  if  (sizeX60Qb_6 == IL64(0)) {
    result_82 = (seq_0_Izimvvd1_ans73xenm){
      .len_0 = sizeX60Qb_6, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_0;
    {
      {
        NI64 X60QconstRefTempX60Qh_268;
        LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qb_6, sizeof(NF64), &X60QconstRefTempX60Qh_268);
        memSize_0 = X60QconstRefTempX60Qh_268;
        if  (LENGC_OVF_) {
          goto XC2QXB4QctX60Qh_270;}
        ;
        XC2QXB4QczX60Qh_269: ;
        if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qb_6))) {
          goto XC2QXB4QceX60Qh_271;}
        ;
        XC2QXB4QctX60Qh_270: ;
        {
          memSize_0 = ((NI64)IL64(9223372036854775807));}
        XC2QXB4QceX60Qh_271: ;
        returnLabelX60Qh_272: ;}}
    void* X60Qx_870 = alloc_1_sysvq0asl(memSize_0);
    result_82 = (seq_0_Izimvvd1_ans73xenm){
      .len_0 = sizeX60Qb_6, .data_0 = ((NF64*)X60Qx_870)}
    ;
    if  ((!(result_82.data_0 == NIM_NIL))) {
      string_0_sysvq0asl X60Qx_871 = (string_0_sysvq0asl){
        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
      ;}
    else {
      result_82.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_0);}
    ;}
  ;
  return result_82;}
static inline seq_0_Iysn62v1_con0ljxz8 newSeqUninit_0_IsderpbX60Qbody_0_tesnzev1h1(NI64 sizeX60Qb_8){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Iysn62v1_con0ljxz8 result_83;
  if  (sizeX60Qb_8 == IL64(0)) {
    result_83 = (seq_0_Iysn62v1_con0ljxz8){
      .len_0 = sizeX60Qb_8, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_1;
    {
      {
        NI64 X60QconstRefTempX60Qh_288;
        LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qb_8, sizeof(seq_0_Iotb7mc_alg6wab0a), &X60QconstRefTempX60Qh_288);
        memSize_1 = X60QconstRefTempX60Qh_288;
        if  (LENGC_OVF_) {
          goto XC2QXB4QctX60Qh_290;}
        ;
        XC2QXB4QczX60Qh_289: ;
        if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qb_8))) {
          goto XC2QXB4QceX60Qh_291;}
        ;
        XC2QXB4QctX60Qh_290: ;
        {
          memSize_1 = ((NI64)IL64(9223372036854775807));}
        XC2QXB4QceX60Qh_291: ;
        returnLabelX60Qh_292: ;}}
    void* X60Qx_872 = alloc_1_sysvq0asl(memSize_1);
    result_83 = (seq_0_Iysn62v1_con0ljxz8){
      .len_0 = sizeX60Qb_8, .data_0 = ((seq_0_Iotb7mc_alg6wab0a*)X60Qx_872)}
    ;
    if  ((!(result_83.data_0 == NIM_NIL))) {
      string_0_sysvq0asl X60Qx_873 = (string_0_sysvq0asl){
        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
      ;}
    else {
      result_83.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_1);}
    ;}
  ;
  return result_83;}
static inline seq_0_Ifkkb171_tescvodg81 newSeqUninit_0_IvyeqlxX60Qbody_0_tesnzev1h1(NI64 sizeX60Qb_10){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Ifkkb171_tescvodg81 result_84;
  if  (sizeX60Qb_10 == IL64(0)) {
    result_84 = (seq_0_Ifkkb171_tescvodg81){
      .len_0 = sizeX60Qb_10, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_2;
    {
      {
        NI64 X60QconstRefTempX60Qh_308;
        LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qb_10, sizeof(seq_0_Ibhsdeb1_tes8nmyke), &X60QconstRefTempX60Qh_308);
        memSize_2 = X60QconstRefTempX60Qh_308;
        if  (LENGC_OVF_) {
          goto XC2QXB4QctX60Qh_310;}
        ;
        XC2QXB4QczX60Qh_309: ;
        if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qb_10))) {
          goto XC2QXB4QceX60Qh_311;}
        ;
        XC2QXB4QctX60Qh_310: ;
        {
          memSize_2 = ((NI64)IL64(9223372036854775807));}
        XC2QXB4QceX60Qh_311: ;
        returnLabelX60Qh_312: ;}}
    void* X60Qx_874 = alloc_1_sysvq0asl(memSize_2);
    result_84 = (seq_0_Ifkkb171_tescvodg81){
      .len_0 = sizeX60Qb_10, .data_0 = ((seq_0_Ibhsdeb1_tes8nmyke*)X60Qx_874)}
    ;
    if  ((!(result_84.data_0 == NIM_NIL))) {
      string_0_sysvq0asl X60Qx_875 = (string_0_sysvq0asl){
        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
      ;}
    else {
      result_84.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_2);}
    ;}
  ;
  return result_84;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_1_Iq77md71_tesnzev1h1(openArray_0_Ijejnmx1_funtz6gny x_178, DType_0_dtyez3dct1 dtype_19, Backend_0_dis5o5k5u1 backend_43){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_114;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_507 = (&(*(&result_114)).fld_1);
        {
          (*destX60Qh_507) = NIM_NIL;
          returnLabelX60Qh_508: ;}}
      returnLabelX60Qh_506: ;}}
  result_114.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = arrayOfLists_0_Ir9dwtp_tesbhq5v41(x_178, dtype_19, backend_43);
  if  (X60QcanRaise_0.fld_0) {
    result_114.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_203 = exc_0_sysvq0asl;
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
    exc_0_sysvq0asl = X60QexitExc_203;
    return result_114;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_30 = (&result_114.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_514 = (*X60Qlhs_30);
    {
      if  (destX60Qh_514) {
        NB8 X60QxX60Qh_515 = arcDec_0_sysvq0asl((&(*destX60Qh_514).r_00));
        if  (X60QxX60Qh_515) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_514).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_514);}
        ;}
      ;
      returnLabelX60Qh_516: ;}}
  (*X60Qlhs_30) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_517 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_517) = NIM_NIL;
      returnLabelX60Qh_518: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_204 = exc_0_sysvq0asl;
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
  exc_0_sysvq0asl = X60QexitExc_204;
  return result_114;}
static inline openArray_0_Ienkiky_tesnzev1h1 toOpenArray_0_I58f9a11_tesnzev1h1(X60Qt_0_IAarraySX42ackendX2e0X2edis5o5k5u1S2_tesnzev1h1* x_183){
  openArray_0_Ienkiky_tesnzev1h1 result_123;
  if  (((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
    {
      result_123 = (openArray_0_Ienkiky_tesnzev1h1){
        .a_0 = NIM_NIL, .len_0 = IL64(0)}
      ;}}
  else {
    {
      result_123 = (openArray_0_Ienkiky_tesnzev1h1){
        .a_0 = ((Backend_0_dis5o5k5u1*)(&(*x_183))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
      ;}}
  ;
  return result_123;}
static inline openArray_0_Iztnliv_tes5qf0171 toOpenArray_0_Ixop3l2_tesnzev1h1(X60Qt_0_IAarrayAR0AiS64ZS2ZS1_tesnzev1h1* x_185){
  openArray_0_Iztnliv_tes5qf0171 result_127;
  if  (((NI64)(((NI64)(((NI64)((NI64)IL64(0))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
    {
      result_127 = (openArray_0_Iztnliv_tes5qf0171){
        .a_0 = NIM_NIL, .len_0 = IL64(0)}
      ;}}
  else {
    {
      result_127 = (openArray_0_Iztnliv_tes5qf0171){
        .a_0 = ((X60Qt_0_IAarrayAiS64ZS2_ans73xenm*)(&(*x_185))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(0))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
      ;}}
  ;
  return result_127;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_1_Ibob8s91_tesnzev1h1(openArray_0_Iztnliv_tes5qf0171 x_186, DType_0_dtyez3dct1 dtype_23, Backend_0_dis5o5k5u1 backend_47){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_129;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_577 = (&(*(&result_129)).fld_1);
        {
          (*destX60Qh_577) = NIM_NIL;
          returnLabelX60Qh_578: ;}}
      returnLabelX60Qh_576: ;}}
  result_129.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = arrayOfLists_0_I8kqfti_tes5qf0171(x_186, dtype_23, backend_47);
  if  (X60QcanRaise_0.fld_0) {
    result_129.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_211 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_581 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_581) {
              NB8 X60QxX60Qh_582 = arcDec_0_sysvq0asl((&(*destX60Qh_581).r_00));
              if  (X60QxX60Qh_582) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_581).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_581);}
              ;}
            ;
            returnLabelX60Qh_583: ;}}
        returnLabelX60Qh_580: ;}}
    exc_0_sysvq0asl = X60QexitExc_211;
    return result_129;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_34 = (&result_129.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_584 = (*X60Qlhs_34);
    {
      if  (destX60Qh_584) {
        NB8 X60QxX60Qh_585 = arcDec_0_sysvq0asl((&(*destX60Qh_584).r_00));
        if  (X60QxX60Qh_585) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_584).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_584);}
        ;}
      ;
      returnLabelX60Qh_586: ;}}
  (*X60Qlhs_34) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_587 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_587) = NIM_NIL;
      returnLabelX60Qh_588: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_212 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_591 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_591) {
            NB8 X60QxX60Qh_592 = arcDec_0_sysvq0asl((&(*destX60Qh_591).r_00));
            if  (X60QxX60Qh_592) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_591).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_591);}
            ;}
          ;
          returnLabelX60Qh_593: ;}}
      returnLabelX60Qh_590: ;}}
  exc_0_sysvq0asl = X60QexitExc_212;
  return result_129;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_2_I1j5w2i_tesnzev1h1(openArray_0_Iztnliv_tes5qf0171 x_189, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* like_3){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_134;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_596 = (&(*(&result_134)).fld_1);
        {
          (*destX60Qh_596) = NIM_NIL;
          returnLabelX60Qh_597: ;}}
      returnLabelX60Qh_595: ;}}
  result_134.fld_0 = IL64(0);
  DType_0_dtyez3dct1 X60Qx_890 = dtype_0_bachjlq201(like_3);
  Backend_0_dis5o5k5u1 X60Qx_891 = backend_1_bachjlq201(like_3);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = arrayOfLists_0_I8kqfti_tes5qf0171(x_189, X60Qx_890, X60Qx_891);
  if  (X60QcanRaise_0.fld_0) {
    result_134.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_215 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_600 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_600) {
              NB8 X60QxX60Qh_601 = arcDec_0_sysvq0asl((&(*destX60Qh_600).r_00));
              if  (X60QxX60Qh_601) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_600).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_600);}
              ;}
            ;
            returnLabelX60Qh_602: ;}}
        returnLabelX60Qh_599: ;}}
    exc_0_sysvq0asl = X60QexitExc_215;
    return result_134;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_36 = (&result_134.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_603 = (*X60Qlhs_36);
    {
      if  (destX60Qh_603) {
        NB8 X60QxX60Qh_604 = arcDec_0_sysvq0asl((&(*destX60Qh_603).r_00));
        if  (X60QxX60Qh_604) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_603).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_603);}
        ;}
      ;
      returnLabelX60Qh_605: ;}}
  (*X60Qlhs_36) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_606 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_606) = NIM_NIL;
      returnLabelX60Qh_607: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_216 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_610 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_610) {
            NB8 X60QxX60Qh_611 = arcDec_0_sysvq0asl((&(*destX60Qh_610).r_00));
            if  (X60QxX60Qh_611) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_610).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_610);}
            ;}
          ;
          returnLabelX60Qh_612: ;}}
      returnLabelX60Qh_609: ;}}
  exc_0_sysvq0asl = X60QexitExc_216;
  return result_134;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm tensordot_2_Ih7eaxk_tesnzev1h1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_1, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_1, X60Qt_0_IAtupleAarrayAiS64ZS2ZAR6AiS64ZS2_tesnzev1h1* axes_1){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_135;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_615 = (&(*(&result_135)).fld_1);
        {
          (*destX60Qh_615) = NIM_NIL;
          returnLabelX60Qh_616: ;}}
      returnLabelX60Qh_614: ;}}
  result_135.fld_0 = IL64(0);
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_892;
  {
    {
      if  (((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
        {
          X60Qx_892 = (openArray_0_Ij9i6zj_alg6wab0a){
            .a_0 = NIM_NIL, .len_0 = IL64(0)}
          ;}}
      else {
        {
          X60Qx_892 = (openArray_0_Ij9i6zj_alg6wab0a){
            .a_0 = ((NI64*)(&(*(&(*axes_1).fld_0)))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
          ;}}
      ;
      returnLabelX60Qh_619: ;}}
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_893;
  {
    {
      if  (((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
        {
          X60Qx_893 = (openArray_0_Ij9i6zj_alg6wab0a){
            .a_0 = NIM_NIL, .len_0 = IL64(0)}
          ;}}
      else {
        {
          X60Qx_893 = (openArray_0_Ij9i6zj_alg6wab0a){
            .a_0 = ((NI64*)(&(*(&(*axes_1).fld_1)))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
          ;}}
      ;
      returnLabelX60Qh_622: ;}}
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = contracted_0_funtz6gny(x1_1, x2_1, X60Qx_892, X60Qx_893);
  if  (X60QcanRaise_0.fld_0) {
    result_135.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_217 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_625 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_625) {
              NB8 X60QxX60Qh_626 = arcDec_0_sysvq0asl((&(*destX60Qh_625).r_00));
              if  (X60QxX60Qh_626) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_625).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_625);}
              ;}
            ;
            returnLabelX60Qh_627: ;}}
        returnLabelX60Qh_624: ;}}
    exc_0_sysvq0asl = X60QexitExc_217;
    return result_135;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_37 = (&result_135.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_628 = (*X60Qlhs_37);
    {
      if  (destX60Qh_628) {
        NB8 X60QxX60Qh_629 = arcDec_0_sysvq0asl((&(*destX60Qh_628).r_00));
        if  (X60QxX60Qh_629) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_628).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_628);}
        ;}
      ;
      returnLabelX60Qh_630: ;}}
  (*X60Qlhs_37) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_631 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_631) = NIM_NIL;
      returnLabelX60Qh_632: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_218 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_635 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_635) {
            NB8 X60QxX60Qh_636 = arcDec_0_sysvq0asl((&(*destX60Qh_635).r_00));
            if  (X60QxX60Qh_636) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_635).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_635);}
            ;}
          ;
          returnLabelX60Qh_637: ;}}
      returnLabelX60Qh_634: ;}}
  exc_0_sysvq0asl = X60QexitExc_218;
  return result_135;}
static inline seq_0_Iotb7mc_alg6wab0a newSeqUninit_0_I7whkjh1X60Qbody_0_tesnzev1h1(NI64 sizeX60Qb_14){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Iotb7mc_alg6wab0a result_136;
  if  (sizeX60Qb_14 == IL64(0)) {
    result_136 = (seq_0_Iotb7mc_alg6wab0a){
      .len_0 = sizeX60Qb_14, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_3;
    {
      {
        NI64 X60QconstRefTempX60Qh_640;
        LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qb_14, sizeof(NI64), &X60QconstRefTempX60Qh_640);
        memSize_3 = X60QconstRefTempX60Qh_640;
        if  (LENGC_OVF_) {
          goto XC2QXB4QctX60Qh_642;}
        ;
        XC2QXB4QczX60Qh_641: ;
        if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qb_14))) {
          goto XC2QXB4QceX60Qh_643;}
        ;
        XC2QXB4QctX60Qh_642: ;
        {
          memSize_3 = ((NI64)IL64(9223372036854775807));}
        XC2QXB4QceX60Qh_643: ;
        returnLabelX60Qh_644: ;}}
    void* X60Qx_894 = alloc_1_sysvq0asl(memSize_3);
    result_136 = (seq_0_Iotb7mc_alg6wab0a){
      .len_0 = sizeX60Qb_14, .data_0 = ((NI64*)X60Qx_894)}
    ;
    if  ((!(result_136.data_0 == NIM_NIL))) {
      string_0_sysvq0asl X60Qx_895 = (string_0_sysvq0asl){
        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
      ;}
    else {
      result_136.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_3);}
    ;}
  ;
  return result_136;}
static inline NI64 len_6_I26teut_tesnzev1h1(openArray_0_I1j8mmx1_tesnzev1h1 a_50){
  NI64 result_190;
  result_190 = a_50.len_0;
  return result_190;}
static inline NI64 len_6_Imikrav_tesnzev1h1(openArray_0_Ippt7jr1_tesnzev1h1 a_51){
  NI64 result_195;
  result_195 = a_51.len_0;
  return result_195;}
static inline NI64 len_6_I43qjln_tesnzev1h1(openArray_0_Ienkiky_tesnzev1h1 a_56){
  NI64 result_240;
  result_240 = a_56.len_0;
  return result_240;}
static inline Backend_0_dis5o5k5u1* getQ_11_Iw52hyo1X60Qbody_0_tesnzev1h1(openArray_0_Ienkiky_tesnzev1h1 xX60Qb_215, NI64 idxX60Qb_1){
  Backend_0_dis5o5k5u1* result_242;
  result_242 = (&xX60Qb_215.a_0[idxX60Qb_1]);
  return result_242;}
ErrorCode_0_sysvq0asl gatherLists_0_Isdfh151_tesnzev1h1(Values_0_val65rcmq1* v_19, openArray_0_I1j8mmx1_tesnzev1h1 x_228, NI64 axis_19){
  NI64 X60Qx_956 = len_3_I12oavy1_alg6wab0a((*v_19).shape_0);
  if  (axis_19 == X60Qx_956) {
    {
      NI64 X60Qx_957 = len_6_I26teut_tesnzev1h1(x_228);
      add_0_I8fahwb_ask5c81m5((&(*v_19).shape_0), X60Qx_957);}}
  ;
  {
    NI64 X60Qx_959 = len_6_I26teut_tesnzev1h1(x_228);
    if  ((!(X60Qx_959 == IL64(0)))) {
      {
        goto X60QL_958;}}
    ;
    {
      NI64 X60Qx_960 = len_3_I12oavy1_alg6wab0a((*v_19).shape_0);
      if  ((!(((NI64)(axis_19 + IL64(1))) == X60Qx_960))) {
        {
          goto X60QL_958;}}
      ;}
    X60Qt_0_IAarrayAR0AiS64ZS2ZS2_tes5qf0171 none_4 = default_25_Iix8pzp1_tesnzev1h1();
    openArray_0_Iztnliv_tes5qf0171 X60Qx_961 = toOpenArray_0_I20q3ms_tes5qf0171((&none_4));
    ErrorCode_0_sysvq0asl X60QcanRaise_0 = gatherLists_0_Iuioi1u1_tes5qf0171(v_19, X60Qx_961, ((NI64)(axis_19 + IL64(1))));
    if  (X60QcanRaise_0) {
      return X60QcanRaise_0;}
    ;}
  X60QL_958: ;
  NI64 X60Qx_962 = len_6_I26teut_tesnzev1h1(x_228);
  {
    NI64 X60Qlf_14 = IL64(0);
    NI64 X60Qii_478 = X60Qlf_14;
    if  (X60Qii_478 < X60Qx_962) {
      while  (NIM_TRUE) {
        {
          {
            {
              NI64 X60Qii_480 = len_3_I12oavy1_alg6wab0a((*v_19).shape_0);
              if  ((!(((NI64)(axis_19 + IL64(1))) < X60Qii_480))) {
                {
                  goto X60Qii_483;}}
              ;
              {
                NI64* X60Qii_481 = getQ_8_Ii9b88k_ans73xenm((&(*v_19).shape_0), ((NI64)(axis_19 + IL64(1))));
                if  (((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == (*X60Qii_481)) {
                  {
                    goto X60Qii_483;}}
                ;}
              NI64* X60Qii_482 = getQ_8_Ii9b88k_ans73xenm((&(*v_19).shape_0), ((NI64)(axis_19 + IL64(1))));
              ErrorCode_0_sysvq0asl X60QcanRaise_1 = notARectangle_0_funtz6gny(X60Qii_478, ((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1))), (*X60Qii_482));
              if  (X60QcanRaise_1) {
                return X60QcanRaise_1;}
              ;}
            X60Qii_483: ;
            X60Qt_0_IAarrayAR0AiS64ZS2ZS2_tes5qf0171* X60Qii_484 = getQ_11_I77md4xX60Qbody_0_tesnzev1h1(x_228, X60Qii_478);
            openArray_0_Iztnliv_tes5qf0171 X60Qii_485 = toOpenArray_0_I20q3ms_tes5qf0171((&(*X60Qii_484)));
            ErrorCode_0_sysvq0asl X60QcanRaise_2 = gatherLists_0_Iuioi1u1_tes5qf0171(v_19, X60Qii_485, ((NI64)(axis_19 + IL64(1))));
            if  (X60QcanRaise_2) {
              return X60QcanRaise_2;}
            ;}
          X60Qii_478 = ((NI64)(X60Qii_478 + IL64(1)));}
        if (!(X60Qii_478 < X60Qx_962)) break;}}
    ;
    X60Qii_479: ;}
  XC2QXB4Qlx_1: ;
  return IL64(0);}
ErrorCode_0_sysvq0asl gatherLists_0_I93381r_tesnzev1h1(Values_0_val65rcmq1* v_20, openArray_0_Ippt7jr1_tesnzev1h1 x_232, NI64 axis_20){
  NI64 X60Qx_969 = len_3_I12oavy1_alg6wab0a((*v_20).shape_0);
  if  (axis_20 == X60Qx_969) {
    {
      NI64 X60Qx_970 = len_6_Imikrav_tesnzev1h1(x_232);
      add_0_I8fahwb_ask5c81m5((&(*v_20).shape_0), X60Qx_970);}}
  ;
  {
    NI64 X60Qx_972 = len_6_Imikrav_tesnzev1h1(x_232);
    if  ((!(X60Qx_972 == IL64(0)))) {
      {
        goto X60QL_971;}}
    ;
    {
      NI64 X60Qx_973 = len_3_I12oavy1_alg6wab0a((*v_20).shape_0);
      if  ((!(((NI64)(axis_20 + IL64(1))) == X60Qx_973))) {
        {
          goto X60QL_971;}}
      ;}
    X60Qt_0_IAarrayAR0AR0AR0AiS64ZS1ZS2ZS1ZS1_tesnzev1h1 none_5 = default_25_Ijmyddm_tesnzev1h1();
    openArray_0_Ieklce71_tesnzev1h1 X60Qx_974 = toOpenArray_0_Iiji6wa_tesnzev1h1((&none_5));
    ErrorCode_0_sysvq0asl X60QcanRaise_0 = gatherLists_0_Ix5sh0a_tesnzev1h1(v_20, X60Qx_974, ((NI64)(axis_20 + IL64(1))));
    if  (X60QcanRaise_0) {
      return X60QcanRaise_0;}
    ;}
  X60QL_971: ;
  NI64 X60Qx_975 = len_6_Imikrav_tesnzev1h1(x_232);
  {
    NI64 X60Qlf_16 = IL64(0);
    NI64 X60Qii_486 = X60Qlf_16;
    if  (X60Qii_486 < X60Qx_975) {
      while  (NIM_TRUE) {
        {
          {
            {
              NI64 X60Qii_488 = len_3_I12oavy1_alg6wab0a((*v_20).shape_0);
              if  ((!(((NI64)(axis_20 + IL64(1))) < X60Qii_488))) {
                {
                  goto X60Qii_491;}}
              ;
              {
                NI64* X60Qii_489 = getQ_8_Ii9b88k_ans73xenm((&(*v_20).shape_0), ((NI64)(axis_20 + IL64(1))));
                if  (((NI64)(((NI64)(((NI64)((NI64)IL64(0))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == (*X60Qii_489)) {
                  {
                    goto X60Qii_491;}}
                ;}
              NI64* X60Qii_490 = getQ_8_Ii9b88k_ans73xenm((&(*v_20).shape_0), ((NI64)(axis_20 + IL64(1))));
              ErrorCode_0_sysvq0asl X60QcanRaise_1 = notARectangle_0_funtz6gny(X60Qii_486, ((NI64)(((NI64)(((NI64)((NI64)IL64(0))) - ((NI64)((NI64)IL64(0))))) + IL64(1))), (*X60Qii_490));
              if  (X60QcanRaise_1) {
                return X60QcanRaise_1;}
              ;}
            X60Qii_491: ;
            X60Qt_0_IAarrayAR0AR0AR0AiS64ZS1ZS2ZS1ZS1_tesnzev1h1* X60Qii_492 = getQ_11_I0vm7o6X60Qbody_0_tesnzev1h1(x_232, X60Qii_486);
            openArray_0_Ieklce71_tesnzev1h1 X60Qii_493 = toOpenArray_0_Iiji6wa_tesnzev1h1((&(*X60Qii_492)));
            ErrorCode_0_sysvq0asl X60QcanRaise_2 = gatherLists_0_Ix5sh0a_tesnzev1h1(v_20, X60Qii_493, ((NI64)(axis_20 + IL64(1))));
            if  (X60QcanRaise_2) {
              return X60QcanRaise_2;}
            ;}
          X60Qii_486 = ((NI64)(X60Qii_486 + IL64(1)));}
        if (!(X60Qii_486 < X60Qx_975)) break;}}
    ;
    X60Qii_487: ;}
  XC2QXB4Qlx_1: ;
  return IL64(0);}
static inline X60Qt_0_IAarrayAR0AiS64ZS2ZS2_tes5qf0171 default_25_Iix8pzp1_tesnzev1h1(void){
  X60Qt_0_IAarrayAR0AiS64ZS2ZS2_tes5qf0171 result_262;
  openArray_0_Iztnliv_tes5qf0171 X60Qx_1039;
  {
    {
      if  (((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
        {
          X60Qx_1039 = (openArray_0_Iztnliv_tes5qf0171){
            .a_0 = NIM_NIL, .len_0 = IL64(0)}
          ;}}
      else {
        {
          X60Qx_1039 = (openArray_0_Iztnliv_tes5qf0171){
            .a_0 = ((X60Qt_0_IAarrayAiS64ZS2_ans73xenm*)(&(*(&result_262)))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
          ;}}
      ;
      returnLabelX60Qh_1128: ;}}
  {
    openArray_0_Iztnliv_tes5qf0171 X60Qlf_32 = X60Qx_1039;
    NI64 X60Qii_538 = IL64(0);
    NI64 X60Qii_539;
    {
      {
        X60Qii_539 = X60Qlf_32.len_0;
        returnLabelX60Qh_1131: ;}}
    if  (X60Qii_538 < X60Qii_539) {
      while  (NIM_TRUE) {
        X60Qt_0_IAarrayAiS64ZS2_ans73xenm* X60Qii_540;
        {
          {
            X60Qii_540 = (&X60Qlf_32.a_0[X60Qii_538]);
            returnLabelX60Qh_1135: ;}}
        {
          (*X60Qii_540) = (X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
            .a = {
              0}}
          ;}
        X60Qii_538 = ((NI64)(X60Qii_538 + IL64(1)));
        {
          {
            X60Qii_539 = X60Qlf_32.len_0;
            returnLabelX60Qh_1138: ;}}
        if (!(X60Qii_538 < X60Qii_539)) break;}}
    ;
    X60Qii_541: ;}
  XC2QXB4Qlx_1: ;
  return result_262;}
static inline X60Qt_0_IAarrayAR0AiS64ZS2ZS2_tes5qf0171* getQ_11_I77md4xX60Qbody_0_tesnzev1h1(openArray_0_I1j8mmx1_tesnzev1h1 xX60Qb_254, NI64 idxX60Qb_13){
  X60Qt_0_IAarrayAR0AiS64ZS2ZS2_tes5qf0171* result_266;
  result_266 = (&xX60Qb_254.a_0[idxX60Qb_13]);
  return result_266;}
static inline X60Qt_0_IAarrayAR0AR0AR0AiS64ZS1ZS2ZS1ZS1_tesnzev1h1 default_25_Ijmyddm_tesnzev1h1(void){
  X60Qt_0_IAarrayAR0AR0AR0AiS64ZS1ZS2ZS1ZS1_tesnzev1h1 result_268;
  openArray_0_Ieklce71_tesnzev1h1 X60Qx_1041;
  {
    {
      if  (((NI64)(((NI64)(((NI64)((NI64)IL64(0))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
        {
          X60Qx_1041 = (openArray_0_Ieklce71_tesnzev1h1){
            .a_0 = NIM_NIL, .len_0 = IL64(0)}
          ;}}
      else {
        {
          X60Qx_1041 = (openArray_0_Ieklce71_tesnzev1h1){
            .a_0 = ((X60Qt_0_IAarrayAR0AR0AiS64ZS1ZS2ZS1_tesnzev1h1*)(&(*(&result_268)))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(0))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
          ;}}
      ;
      returnLabelX60Qh_1147: ;}}
  {
    openArray_0_Ieklce71_tesnzev1h1 X60Qlf_36 = X60Qx_1041;
    NI64 X60Qii_543 = IL64(0);
    NI64 X60Qii_544;
    {
      {
        X60Qii_544 = X60Qlf_36.len_0;
        returnLabelX60Qh_1150: ;}}
    if  (X60Qii_543 < X60Qii_544) {
      while  (NIM_TRUE) {
        X60Qt_0_IAarrayAR0AR0AiS64ZS1ZS2ZS1_tesnzev1h1* X60Qii_545;
        {
          {
            X60Qii_545 = (&X60Qlf_36.a_0[X60Qii_543]);
            returnLabelX60Qh_1154: ;}}
        {
          (*X60Qii_545) = (X60Qt_0_IAarrayAR0AR0AiS64ZS1ZS2ZS1_tesnzev1h1){
            .a = {
              0}}
          ;}
        X60Qii_543 = ((NI64)(X60Qii_543 + IL64(1)));
        {
          {
            X60Qii_544 = X60Qlf_36.len_0;
            returnLabelX60Qh_1157: ;}}
        if (!(X60Qii_543 < X60Qii_544)) break;}}
    ;
    X60Qii_546: ;}
  XC2QXB4Qlx_1: ;
  return result_268;}
static inline openArray_0_Ieklce71_tesnzev1h1 toOpenArray_0_Iiji6wa_tesnzev1h1(X60Qt_0_IAarrayAR0AR0AR0AiS64ZS1ZS2ZS1ZS1_tesnzev1h1* x_258){
  openArray_0_Ieklce71_tesnzev1h1 result_270;
  if  (((NI64)(((NI64)(((NI64)((NI64)IL64(0))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
    {
      result_270 = (openArray_0_Ieklce71_tesnzev1h1){
        .a_0 = NIM_NIL, .len_0 = IL64(0)}
      ;}}
  else {
    {
      result_270 = (openArray_0_Ieklce71_tesnzev1h1){
        .a_0 = ((X60Qt_0_IAarrayAR0AR0AiS64ZS1ZS2ZS1_tesnzev1h1*)(&(*x_258))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(0))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
      ;}}
  ;
  return result_270;}
ErrorCode_0_sysvq0asl gatherLists_0_Ix5sh0a_tesnzev1h1(Values_0_val65rcmq1* v_26, openArray_0_Ieklce71_tesnzev1h1 x_259, NI64 axis_26){
  NI64 X60Qx_1043 = len_3_I12oavy1_alg6wab0a((*v_26).shape_0);
  if  (axis_26 == X60Qx_1043) {
    {
      NI64 X60Qx_1044 = len_6_Iqrempx_tesnzev1h1(x_259);
      add_0_I8fahwb_ask5c81m5((&(*v_26).shape_0), X60Qx_1044);}}
  ;
  {
    NI64 X60Qx_1046 = len_6_Iqrempx_tesnzev1h1(x_259);
    if  ((!(X60Qx_1046 == IL64(0)))) {
      {
        goto X60QL_1045;}}
    ;
    {
      NI64 X60Qx_1047 = len_3_I12oavy1_alg6wab0a((*v_26).shape_0);
      if  ((!(((NI64)(axis_26 + IL64(1))) == X60Qx_1047))) {
        {
          goto X60QL_1045;}}
      ;}
    X60Qt_0_IAarrayAR0AR0AiS64ZS1ZS2ZS1_tesnzev1h1 none_9 = default_25_Iwby5ad_tesnzev1h1();
    openArray_0_I1c773x1_tesnzev1h1 X60Qx_1048 = toOpenArray_0_Il2ulsg_tesnzev1h1((&none_9));
    ErrorCode_0_sysvq0asl X60QcanRaise_0 = gatherLists_0_If3xbl81_tesnzev1h1(v_26, X60Qx_1048, ((NI64)(axis_26 + IL64(1))));
    if  (X60QcanRaise_0) {
      return X60QcanRaise_0;}
    ;}
  X60QL_1045: ;
  NI64 X60Qx_1049 = len_6_Iqrempx_tesnzev1h1(x_259);
  {
    NI64 X60Qlf_40 = IL64(0);
    NI64 X60Qii_548 = X60Qlf_40;
    if  (X60Qii_548 < X60Qx_1049) {
      while  (NIM_TRUE) {
        {
          {
            {
              NI64 X60Qii_550 = len_3_I12oavy1_alg6wab0a((*v_26).shape_0);
              if  ((!(((NI64)(axis_26 + IL64(1))) < X60Qii_550))) {
                {
                  goto X60Qii_553;}}
              ;
              {
                NI64* X60Qii_551 = getQ_8_Ii9b88k_ans73xenm((&(*v_26).shape_0), ((NI64)(axis_26 + IL64(1))));
                if  (((NI64)(((NI64)(((NI64)((NI64)IL64(0))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == (*X60Qii_551)) {
                  {
                    goto X60Qii_553;}}
                ;}
              NI64* X60Qii_552 = getQ_8_Ii9b88k_ans73xenm((&(*v_26).shape_0), ((NI64)(axis_26 + IL64(1))));
              ErrorCode_0_sysvq0asl X60QcanRaise_1 = notARectangle_0_funtz6gny(X60Qii_548, ((NI64)(((NI64)(((NI64)((NI64)IL64(0))) - ((NI64)((NI64)IL64(0))))) + IL64(1))), (*X60Qii_552));
              if  (X60QcanRaise_1) {
                return X60QcanRaise_1;}
              ;}
            X60Qii_553: ;
            X60Qt_0_IAarrayAR0AR0AiS64ZS1ZS2ZS1_tesnzev1h1* X60Qii_554 = getQ_11_I69fb2oX60Qbody_0_tesnzev1h1(x_259, X60Qii_548);
            openArray_0_I1c773x1_tesnzev1h1 X60Qii_555 = toOpenArray_0_Il2ulsg_tesnzev1h1((&(*X60Qii_554)));
            ErrorCode_0_sysvq0asl X60QcanRaise_2 = gatherLists_0_If3xbl81_tesnzev1h1(v_26, X60Qii_555, ((NI64)(axis_26 + IL64(1))));
            if  (X60QcanRaise_2) {
              return X60QcanRaise_2;}
            ;}
          X60Qii_548 = ((NI64)(X60Qii_548 + IL64(1)));}
        if (!(X60Qii_548 < X60Qx_1049)) break;}}
    ;
    X60Qii_549: ;}
  XC2QXB4Qlx_1: ;
  return IL64(0);}
static inline X60Qt_0_IAarrayAR0AR0AR0AiS64ZS1ZS2ZS1ZS1_tesnzev1h1* getQ_11_I0vm7o6X60Qbody_0_tesnzev1h1(openArray_0_Ippt7jr1_tesnzev1h1 xX60Qb_263, NI64 idxX60Qb_15){
  X60Qt_0_IAarrayAR0AR0AR0AiS64ZS1ZS2ZS1ZS1_tesnzev1h1* result_274;
  result_274 = (&xX60Qb_263.a_0[idxX60Qb_15]);
  return result_274;}
static inline X60Qt_0_IAarrayAR0AR0AiS64ZS1ZS2ZS1_tesnzev1h1 default_25_Iwby5ad_tesnzev1h1(void){
  X60Qt_0_IAarrayAR0AR0AiS64ZS1ZS2ZS1_tesnzev1h1 result_292;
  openArray_0_I1c773x1_tesnzev1h1 X60Qx_1088;
  {
    {
      if  (((NI64)(((NI64)(((NI64)((NI64)IL64(0))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
        {
          X60Qx_1088 = (openArray_0_I1c773x1_tesnzev1h1){
            .a_0 = NIM_NIL, .len_0 = IL64(0)}
          ;}}
      else {
        {
          X60Qx_1088 = (openArray_0_I1c773x1_tesnzev1h1){
            .a_0 = ((X60Qt_0_IAarrayAR0AiS64ZS1ZS2_tesnzev1h1*)(&(*(&result_292)))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(0))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
          ;}}
      ;
      returnLabelX60Qh_1211: ;}}
  {
    openArray_0_I1c773x1_tesnzev1h1 X60Qlf_44 = X60Qx_1088;
    NI64 X60Qii_568 = IL64(0);
    NI64 X60Qii_569;
    {
      {
        X60Qii_569 = X60Qlf_44.len_0;
        returnLabelX60Qh_1214: ;}}
    if  (X60Qii_568 < X60Qii_569) {
      while  (NIM_TRUE) {
        X60Qt_0_IAarrayAR0AiS64ZS1ZS2_tesnzev1h1* X60Qii_570;
        {
          {
            X60Qii_570 = (&X60Qlf_44.a_0[X60Qii_568]);
            returnLabelX60Qh_1218: ;}}
        {
          (*X60Qii_570) = (X60Qt_0_IAarrayAR0AiS64ZS1ZS2_tesnzev1h1){
            .a = {
              0}}
          ;}
        X60Qii_568 = ((NI64)(X60Qii_568 + IL64(1)));
        {
          {
            X60Qii_569 = X60Qlf_44.len_0;
            returnLabelX60Qh_1221: ;}}
        if (!(X60Qii_568 < X60Qii_569)) break;}}
    ;
    X60Qii_571: ;}
  XC2QXB4Qlx_1: ;
  return result_292;}
static inline NI64 len_6_Iqrempx_tesnzev1h1(openArray_0_Ieklce71_tesnzev1h1 a_68){
  NI64 result_294;
  result_294 = a_68.len_0;
  return result_294;}
static inline openArray_0_I1c773x1_tesnzev1h1 toOpenArray_0_Il2ulsg_tesnzev1h1(X60Qt_0_IAarrayAR0AR0AiS64ZS1ZS2ZS1_tesnzev1h1* x_274){
  openArray_0_I1c773x1_tesnzev1h1 result_297;
  if  (((NI64)(((NI64)(((NI64)((NI64)IL64(0))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
    {
      result_297 = (openArray_0_I1c773x1_tesnzev1h1){
        .a_0 = NIM_NIL, .len_0 = IL64(0)}
      ;}}
  else {
    {
      result_297 = (openArray_0_I1c773x1_tesnzev1h1){
        .a_0 = ((X60Qt_0_IAarrayAR0AiS64ZS1ZS2_tesnzev1h1*)(&(*x_274))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(0))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
      ;}}
  ;
  return result_297;}
ErrorCode_0_sysvq0asl gatherLists_0_If3xbl81_tesnzev1h1(Values_0_val65rcmq1* v_29, openArray_0_I1c773x1_tesnzev1h1 x_275, NI64 axis_29){
  NI64 X60Qx_1090 = len_3_I12oavy1_alg6wab0a((*v_29).shape_0);
  if  (axis_29 == X60Qx_1090) {
    {
      NI64 X60Qx_1091 = len_6_I5cutpt_tesnzev1h1(x_275);
      add_0_I8fahwb_ask5c81m5((&(*v_29).shape_0), X60Qx_1091);}}
  ;
  {
    NI64 X60Qx_1093 = len_6_I5cutpt_tesnzev1h1(x_275);
    if  ((!(X60Qx_1093 == IL64(0)))) {
      {
        goto X60QL_1092;}}
    ;
    {
      NI64 X60Qx_1094 = len_3_I12oavy1_alg6wab0a((*v_29).shape_0);
      if  ((!(((NI64)(axis_29 + IL64(1))) == X60Qx_1094))) {
        {
          goto X60QL_1092;}}
      ;}
    X60Qt_0_IAarrayAR0AiS64ZS1ZS2_tesnzev1h1 none_11 = default_25_Izqgz8e1_tesnzev1h1();
    openArray_0_Ildfebu_tesnzev1h1 X60Qx_1095 = toOpenArray_0_Ip9rugu_tesnzev1h1((&none_11));
    ErrorCode_0_sysvq0asl X60QcanRaise_0 = gatherLists_0_Idx608m1_tesnzev1h1(v_29, X60Qx_1095, ((NI64)(axis_29 + IL64(1))));
    if  (X60QcanRaise_0) {
      return X60QcanRaise_0;}
    ;}
  X60QL_1092: ;
  NI64 X60Qx_1096 = len_6_I5cutpt_tesnzev1h1(x_275);
  {
    NI64 X60Qlf_48 = IL64(0);
    NI64 X60Qii_573 = X60Qlf_48;
    if  (X60Qii_573 < X60Qx_1096) {
      while  (NIM_TRUE) {
        {
          {
            {
              NI64 X60Qii_575 = len_3_I12oavy1_alg6wab0a((*v_29).shape_0);
              if  ((!(((NI64)(axis_29 + IL64(1))) < X60Qii_575))) {
                {
                  goto X60Qii_578;}}
              ;
              {
                NI64* X60Qii_576 = getQ_8_Ii9b88k_ans73xenm((&(*v_29).shape_0), ((NI64)(axis_29 + IL64(1))));
                if  (((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == (*X60Qii_576)) {
                  {
                    goto X60Qii_578;}}
                ;}
              NI64* X60Qii_577 = getQ_8_Ii9b88k_ans73xenm((&(*v_29).shape_0), ((NI64)(axis_29 + IL64(1))));
              ErrorCode_0_sysvq0asl X60QcanRaise_1 = notARectangle_0_funtz6gny(X60Qii_573, ((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1))), (*X60Qii_577));
              if  (X60QcanRaise_1) {
                return X60QcanRaise_1;}
              ;}
            X60Qii_578: ;
            X60Qt_0_IAarrayAR0AiS64ZS1ZS2_tesnzev1h1* X60Qii_579 = getQ_11_Ixms6fzX60Qbody_0_tesnzev1h1(x_275, X60Qii_573);
            openArray_0_Ildfebu_tesnzev1h1 X60Qii_580 = toOpenArray_0_Ip9rugu_tesnzev1h1((&(*X60Qii_579)));
            ErrorCode_0_sysvq0asl X60QcanRaise_2 = gatherLists_0_Idx608m1_tesnzev1h1(v_29, X60Qii_580, ((NI64)(axis_29 + IL64(1))));
            if  (X60QcanRaise_2) {
              return X60QcanRaise_2;}
            ;}
          X60Qii_573 = ((NI64)(X60Qii_573 + IL64(1)));}
        if (!(X60Qii_573 < X60Qx_1096)) break;}}
    ;
    X60Qii_574: ;}
  XC2QXB4Qlx_1: ;
  return IL64(0);}
static inline X60Qt_0_IAarrayAR0AR0AiS64ZS1ZS2ZS1_tesnzev1h1* getQ_11_I69fb2oX60Qbody_0_tesnzev1h1(openArray_0_Ieklce71_tesnzev1h1 xX60Qb_279, NI64 idxX60Qb_23){
  X60Qt_0_IAarrayAR0AR0AiS64ZS1ZS2ZS1_tesnzev1h1* result_301;
  result_301 = (&xX60Qb_279.a_0[idxX60Qb_23]);
  return result_301;}
static inline X60Qt_0_IAarrayAR0AiS64ZS1ZS2_tesnzev1h1 default_25_Izqgz8e1_tesnzev1h1(void){
  X60Qt_0_IAarrayAR0AiS64ZS1ZS2_tesnzev1h1 result_317;
  openArray_0_Ildfebu_tesnzev1h1 X60Qx_1108;
  {
    {
      if  (((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
        {
          X60Qx_1108 = (openArray_0_Ildfebu_tesnzev1h1){
            .a_0 = NIM_NIL, .len_0 = IL64(0)}
          ;}}
      else {
        {
          X60Qx_1108 = (openArray_0_Ildfebu_tesnzev1h1){
            .a_0 = ((X60Qt_0_IAarrayAiS64ZS1_ans73xenm*)(&(*(&result_317)))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
          ;}}
      ;
      returnLabelX60Qh_1263: ;}}
  {
    openArray_0_Ildfebu_tesnzev1h1 X60Qlf_50 = X60Qx_1108;
    NI64 X60Qii_581 = IL64(0);
    NI64 X60Qii_582;
    {
      {
        X60Qii_582 = X60Qlf_50.len_0;
        returnLabelX60Qh_1266: ;}}
    if  (X60Qii_581 < X60Qii_582) {
      while  (NIM_TRUE) {
        X60Qt_0_IAarrayAiS64ZS1_ans73xenm* X60Qii_583;
        {
          {
            X60Qii_583 = (&X60Qlf_50.a_0[X60Qii_581]);
            returnLabelX60Qh_1270: ;}}
        {
          (*X60Qii_583) = (X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
            .a = {
              0}}
          ;}
        X60Qii_581 = ((NI64)(X60Qii_581 + IL64(1)));
        {
          {
            X60Qii_582 = X60Qlf_50.len_0;
            returnLabelX60Qh_1273: ;}}
        if (!(X60Qii_581 < X60Qii_582)) break;}}
    ;
    X60Qii_584: ;}
  XC2QXB4Qlx_1: ;
  return result_317;}
static inline NI64 len_6_I5cutpt_tesnzev1h1(openArray_0_I1c773x1_tesnzev1h1 a_73){
  NI64 result_319;
  result_319 = a_73.len_0;
  return result_319;}
static inline openArray_0_Ildfebu_tesnzev1h1 toOpenArray_0_Ip9rugu_tesnzev1h1(X60Qt_0_IAarrayAR0AiS64ZS1ZS2_tesnzev1h1* x_286){
  openArray_0_Ildfebu_tesnzev1h1 result_322;
  if  (((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
    {
      result_322 = (openArray_0_Ildfebu_tesnzev1h1){
        .a_0 = NIM_NIL, .len_0 = IL64(0)}
      ;}}
  else {
    {
      result_322 = (openArray_0_Ildfebu_tesnzev1h1){
        .a_0 = ((X60Qt_0_IAarrayAiS64ZS1_ans73xenm*)(&(*x_286))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
      ;}}
  ;
  return result_322;}
ErrorCode_0_sysvq0asl gatherLists_0_Idx608m1_tesnzev1h1(Values_0_val65rcmq1* v_31, openArray_0_Ildfebu_tesnzev1h1 x_287, NI64 axis_31){
  NI64 X60Qx_1110 = len_3_I12oavy1_alg6wab0a((*v_31).shape_0);
  if  (axis_31 == X60Qx_1110) {
    {
      NI64 X60Qx_1111 = len_6_Izitni3_tesnzev1h1(x_287);
      add_0_I8fahwb_ask5c81m5((&(*v_31).shape_0), X60Qx_1111);}}
  ;
  {
    NI64 X60Qx_1113 = len_6_Izitni3_tesnzev1h1(x_287);
    if  ((!(X60Qx_1113 == IL64(0)))) {
      {
        goto X60QL_1112;}}
    ;
    {
      NI64 X60Qx_1114 = len_3_I12oavy1_alg6wab0a((*v_31).shape_0);
      if  ((!(((NI64)(axis_31 + IL64(1))) == X60Qx_1114))) {
        {
          goto X60QL_1112;}}
      ;}
    X60Qt_0_IAarrayAiS64ZS1_ans73xenm none_12 = default_25_Ij29ruu1_tesnzev1h1();
    openArray_0_Ij9i6zj_alg6wab0a X60Qx_1115 = toOpenArray_0_I55vxv1_elef3abwb1((&none_12));
    ErrorCode_0_sysvq0asl X60QcanRaise_0 = gatherLists_0_I6neukk_ask8eew22(v_31, X60Qx_1115, ((NI64)(axis_31 + IL64(1))));
    if  (X60QcanRaise_0) {
      return X60QcanRaise_0;}
    ;}
  X60QL_1112: ;
  NI64 X60Qx_1116 = len_6_Izitni3_tesnzev1h1(x_287);
  {
    NI64 X60Qlf_54 = IL64(0);
    NI64 X60Qii_586 = X60Qlf_54;
    if  (X60Qii_586 < X60Qx_1116) {
      while  (NIM_TRUE) {
        {
          {
            {
              NI64 X60Qii_588 = len_3_I12oavy1_alg6wab0a((*v_31).shape_0);
              if  ((!(((NI64)(axis_31 + IL64(1))) < X60Qii_588))) {
                {
                  goto X60Qii_591;}}
              ;
              {
                NI64* X60Qii_589 = getQ_8_Ii9b88k_ans73xenm((&(*v_31).shape_0), ((NI64)(axis_31 + IL64(1))));
                if  (((NI64)(((NI64)(((NI64)((NI64)IL64(0))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == (*X60Qii_589)) {
                  {
                    goto X60Qii_591;}}
                ;}
              NI64* X60Qii_590 = getQ_8_Ii9b88k_ans73xenm((&(*v_31).shape_0), ((NI64)(axis_31 + IL64(1))));
              ErrorCode_0_sysvq0asl X60QcanRaise_1 = notARectangle_0_funtz6gny(X60Qii_586, ((NI64)(((NI64)(((NI64)((NI64)IL64(0))) - ((NI64)((NI64)IL64(0))))) + IL64(1))), (*X60Qii_590));
              if  (X60QcanRaise_1) {
                return X60QcanRaise_1;}
              ;}
            X60Qii_591: ;
            X60Qt_0_IAarrayAiS64ZS1_ans73xenm* X60Qii_592 = getQ_11_Idgmv4fX60Qbody_0_tesnzev1h1(x_287, X60Qii_586);
            openArray_0_Ij9i6zj_alg6wab0a X60Qii_593 = toOpenArray_0_I55vxv1_elef3abwb1((&(*X60Qii_592)));
            ErrorCode_0_sysvq0asl X60QcanRaise_2 = gatherLists_0_I6neukk_ask8eew22(v_31, X60Qii_593, ((NI64)(axis_31 + IL64(1))));
            if  (X60QcanRaise_2) {
              return X60QcanRaise_2;}
            ;}
          X60Qii_586 = ((NI64)(X60Qii_586 + IL64(1)));}
        if (!(X60Qii_586 < X60Qx_1116)) break;}}
    ;
    X60Qii_587: ;}
  XC2QXB4Qlx_1: ;
  return IL64(0);}
static inline X60Qt_0_IAarrayAR0AiS64ZS1ZS2_tesnzev1h1* getQ_11_Ixms6fzX60Qbody_0_tesnzev1h1(openArray_0_I1c773x1_tesnzev1h1 xX60Qb_289, NI64 idxX60Qb_28){
  X60Qt_0_IAarrayAR0AiS64ZS1ZS2_tesnzev1h1* result_325;
  result_325 = (&xX60Qb_289.a_0[idxX60Qb_28]);
  return result_325;}
static inline X60Qt_0_IAarrayAiS64ZS1_ans73xenm default_25_Ij29ruu1_tesnzev1h1(void){
  X60Qt_0_IAarrayAiS64ZS1_ans73xenm result_328;
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_1125;
  {
    {
      if  (((NI64)(((NI64)(((NI64)((NI64)IL64(0))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
        {
          X60Qx_1125 = (openArray_0_Ij9i6zj_alg6wab0a){
            .a_0 = NIM_NIL, .len_0 = IL64(0)}
          ;}}
      else {
        {
          X60Qx_1125 = (openArray_0_Ij9i6zj_alg6wab0a){
            .a_0 = ((NI64*)(&(*(&result_328)))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(0))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
          ;}}
      ;
      returnLabelX60Qh_1280: ;}}
  {
    openArray_0_Ij9i6zj_alg6wab0a X60Qlf_56 = X60Qx_1125;
    NI64 X60Qii_594 = IL64(0);
    NI64 X60Qii_595;
    {
      {
        X60Qii_595 = X60Qlf_56.len_0;
        returnLabelX60Qh_1283: ;}}
    if  (X60Qii_594 < X60Qii_595) {
      while  (NIM_TRUE) {
        NI64* X60Qii_596;
        {
          {
            X60Qii_596 = (&X60Qlf_56.a_0[X60Qii_594]);
            returnLabelX60Qh_1287: ;}}
        {
          (*X60Qii_596) = ((NI64)IL64(0));}
        X60Qii_594 = ((NI64)(X60Qii_594 + IL64(1)));
        {
          {
            X60Qii_595 = X60Qlf_56.len_0;
            returnLabelX60Qh_1290: ;}}
        if (!(X60Qii_594 < X60Qii_595)) break;}}
    ;
    X60Qii_597: ;}
  XC2QXB4Qlx_1: ;
  return result_328;}
static inline NI64 len_6_Izitni3_tesnzev1h1(openArray_0_Ildfebu_tesnzev1h1 a_76){
  NI64 result_330;
  result_330 = a_76.len_0;
  return result_330;}
static inline X60Qt_0_IAarrayAiS64ZS1_ans73xenm* getQ_11_Idgmv4fX60Qbody_0_tesnzev1h1(openArray_0_Ildfebu_tesnzev1h1 xX60Qb_292, NI64 idxX60Qb_29){
  X60Qt_0_IAarrayAiS64ZS1_ans73xenm* result_332;
  result_332 = (&xX60Qb_292.a_0[idxX60Qb_29]);
  return result_332;}
void eQdestroy_1_Ij6luuh1_tesnzev1h1(seq_0_Idrttvc_tesnzev1h1 s_102){
  if  ((!(s_102.data_0 == NIM_NIL))) {
    {
      NI64 i_29 = IL64(0);
      XC2QXB4Qlx_1: ;
      NB8 fenced_5;
      {
        {
          fenced_5 = NIM_FALSE;
          returnLabelX60Qh_1336: ;}}
      dealloc_1_sysvq0asl(((void*)((void*)s_102.data_0)));
      seqFenceExit_0_sysvq0asl(fenced_5);}}
  ;}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1700 = dest_0.fld_1;
    {
      if  (destX60Qh_1700) {
        NB8 X60QxX60Qh_1701 = arcDec_0_sysvq0asl((&(*destX60Qh_1700).r_00));
        if  (X60QxX60Qh_1701) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1700).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1700);}
        ;}
      ;
      returnLabelX60Qh_1702: ;}}}
void eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesnzev1h1(X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* dest_0){
  if  (dest_0) {
    NB8 X60Qx_0 = arcDec_0_sysvq0asl((&(*dest_0).r_00));
    if  (X60Qx_0) {
      Exception_0_sysvq0asl* X60QvtableTemp_9 = (&(*dest_0).d_00);
      ((X60Qt_0_ISX45xceptionX2e0X2esysvq0aslSEAnimcallZAfalseZAR39_ask8eew22)(*(*X60QvtableTemp_9).Q.vt_00).mt_0[IL64(0)])((&(*X60QvtableTemp_9)));
      deallocFixed_0_sysvq0asl(dest_0);}
    ;}
  ;}
X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesnzev1h1(X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* src_0){
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* dest_0;
  if  (src_0) {
    arcInc_0_sysvq0asl((&(*src_0).r_00));}
  ;
  dest_0 = src_0;
  return dest_0;}
void eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0){
  if  (dest_0) {
    NB8 X60Qx_1 = arcDec_0_sysvq0asl((&(*dest_0).r_00));
    if  (X60Qx_1) {
      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*dest_0).d_00);
      deallocFixed_0_sysvq0asl(dest_0);}
    ;}
  ;}
X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesnzev1h1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* src_0){
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0;
  if  (src_0) {
    arcInc_0_sysvq0asl((&(*src_0).r_00));}
  ;
  dest_0 = src_0;
  return dest_0;}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_tesnzev1h1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8 dest_0){
  {
    X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* destX60Qh_1703 = dest_0.fld_1;
    {
      if  (destX60Qh_1703) {
        NB8 X60QxX60Qh_1704 = arcDec_0_sysvq0asl((&(*destX60Qh_1703).r_00));
        if  (X60QxX60Qh_1704) {
          eQdestroyQ_SX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_ranycqv8i((&(*destX60Qh_1703).d_00));
          deallocFixed_0_sysvq0asl(destX60Qh_1703);}
        ;}
      ;
      returnLabelX60Qh_1705: ;}}}
N_NOINLINE void X60Qini_0_tesnzev1h1(void){
  if (X60QiniGuard_0_tesnzev1h1){
    return;}
  X60QiniGuard_0_tesnzev1h1 = NIM_TRUE;
  X60Qini_0_sysvq0asl();
  X60Qini_0_syn1lfpjv();
  X60Qini_0_vfsc9jn7();
  X60Qini_0_nifrvbbuv();
  X60Qini_0_nim09iemr();
  ErrorCode_0_sysvq0asl X60Qcode_10;
  {
    {
      ErrorCode_0_sysvq0asl X60QcanRaise_2 = check_0_tesnzev1h1();
      if  (X60QcanRaise_2) {
        X60Qcode_10 = X60QcanRaise_2;
        goto X60Qexlab_0;}
      ;}}
  goto X60Qexend_1;
  X60Qexlab_0: ;
  {
    {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_10 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesnzev1h1(exc_0_sysvq0asl);
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesnzev1h1(exc_0_sysvq0asl);
      exc_0_sysvq0asl = NIM_NIL;
      X60Qt_0_IArefSX41rrayX45rrorX2eX4fbjX2e0X2efaignbvsy1_ask8eew22* e_0 = ((X60Qt_0_IArefSX41rrayX45rrorX2eX4fbjX2e0X2efaignbvsy1_ask8eew22*)X60Qerr_10);
      string_0_sysvq0asl X60Qx_844 = ampQ_3_sysvq0asl((string_0_sysvq0asl){
        .bytes_0 = 7594862775363794174ull, .more_0 = (&strlit_0_I4462912984739675914_tesnzev1h1)}
      , (*e_0).d_00.Q.msg_0);
      quit_2_syn1lfpjv(X60Qx_844);
      nimStrDestroy(X60Qx_844);
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesnzev1h1(X60Qerr_10);}}
  X60Qexend_1: ;
  write_0_syn1lfpjv(stdout_0_syn1lfpjv, (string_0_sysvq0asl){
    .bytes_0 = 7791355394540529406ull, .more_0 = (&strlit_0_I6021489820177190766_tesnzev1h1)}
  );
  write_7_syn1lfpjv(stdout_0_syn1lfpjv, (NC8)'\012');}
static inline openArray_0_I8jqt5c1_ask5c81m5 toOpenArray_0_I4t9o4d_ask5c81m5(X60Qt_0_IAarrayAfS64ZS2_ask5c81m5* x_17){
  openArray_0_I8jqt5c1_ask5c81m5 result_88;
  if  (((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
    {
      result_88 = (openArray_0_I8jqt5c1_ask5c81m5){
        .a_0 = NIM_NIL, .len_0 = IL64(0)}
      ;}}
  else {
    {
      result_88 = (openArray_0_I8jqt5c1_ask5c81m5){
        .a_0 = ((NF64*)(&(*x_17))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
      ;}}
  ;
  return result_88;}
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
static inline openArray_0_Is9op9a_funtz6gny toOpenArray_1_Ihgf2js1_tes4tkhti1(seq_0_Is8b1t31_funtz6gny* s_6){
  openArray_0_Is9op9a_funtz6gny result_9;
  Complex_0_Ilfacl51_ask5c81m5* X60Qx_410;
  {
    {
      X60Qx_410 = (*s_6).data_0;
      returnLabelX60Qh_16: ;}}
  result_9 = (openArray_0_Is9op9a_funtz6gny){
    .a_0 = X60Qx_410, .len_0 = (*s_6).len_0}
  ;
  return result_9;}
static inline openArray_0_If5caa5_tes5qf0171 toOpenArray_0_Iy5w4a8_tes5qf0171(X60Qt_0_IAarrayAR0AfS64ZS2ZS2_tes5qf0171* x_27){
  openArray_0_If5caa5_tes5qf0171 result_50;
  if  (((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
    {
      result_50 = (openArray_0_If5caa5_tes5qf0171){
        .a_0 = NIM_NIL, .len_0 = IL64(0)}
      ;}}
  else {
    {
      result_50 = (openArray_0_If5caa5_tes5qf0171){
        .a_0 = ((X60Qt_0_IAarrayAfS64ZS2_ask5c81m5*)(&(*x_27))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
      ;}}
  ;
  return result_50;}
static inline openArray_0_Iley2vg1_bufycwoyy1 toOpenArray_0_Ivnrske_cpuy20tdr1(X60Qt_0_IAarraySseqX2e0X2eX49otb7mcS2_cpuy20tdr1* x_206){
  openArray_0_Iley2vg1_bufycwoyy1 result_129;
  if  (((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
    {
      result_129 = (openArray_0_Iley2vg1_bufycwoyy1){
        .a_0 = NIM_NIL, .len_0 = IL64(0)}
      ;}}
  else {
    {
      result_129 = (openArray_0_Iley2vg1_bufycwoyy1){
        .a_0 = ((seq_0_Iotb7mc_alg6wab0a*)(&(*x_206))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
      ;}}
  ;
  return result_129;}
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
static inline openArray_0_Imsb8mf_tescvodg81 toOpenArray_1_Ib86liu1_tescvodg81(seq_0_Ifkkb171_tescvodg81* s_32){
  openArray_0_Imsb8mf_tescvodg81 result_69;
  seq_0_Ibhsdeb1_tes8nmyke* X60Qx_482;
  {
    {
      X60Qx_482 = (*s_32).data_0;
      returnLabelX60Qh_399: ;}}
  result_69 = (openArray_0_Imsb8mf_tescvodg81){
    .a_0 = X60Qx_482, .len_0 = (*s_32).len_0}
  ;
  return result_69;}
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
static inline void eQwasMoved_1_I56ilcm1_con0ljxz8(seq_0_Iysn62v1_con0ljxz8* s_166){
  (*s_166).len_0 = IL64(0);
  (*s_166).data_0 = NIM_NIL;}
static inline openArray_0_Iiie1r_tescvodg81 toOpenArray_1_Iv6iyb3_tescvodg81(seq_0_I0tm3o41_tescvodg81* s_23){
  openArray_0_Iiie1r_tescvodg81 result_42;
  seq_0_Iysn62v1_con0ljxz8* X60Qx_475;
  {
    {
      X60Qx_475 = (*s_23).data_0;
      returnLabelX60Qh_119: ;}}
  result_42 = (openArray_0_Iiie1r_tescvodg81){
    .a_0 = X60Qx_475, .len_0 = (*s_23).len_0}
  ;
  return result_42;}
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
static inline openArray_0_Ij9i6zj_alg6wab0a toOpenArray_0_I00u0s71_braz3ue8c(X60Qt_0_IAarrayAiS64ZS0_braz3ue8c* x_12){
  openArray_0_Ij9i6zj_alg6wab0a result_73;
  if  (((NI64)(((NI64)(((NI64)((NI64)IL64(-1))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
    {
      result_73 = (openArray_0_Ij9i6zj_alg6wab0a){
        .a_0 = NIM_NIL, .len_0 = IL64(0)}
      ;}}
  else {
    {
      result_73 = (openArray_0_Ij9i6zj_alg6wab0a){
        .a_0 = ((NI64*)(&(*x_12))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(-1))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
      ;}}
  ;
  return result_73;}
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
static inline NI64 len_3_I12oavy1_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_15){
  NI64 result_13;
  result_13 = s_15.len_0;
  return result_13;}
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
