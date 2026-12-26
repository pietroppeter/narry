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
typedef struct Rtti_0_sysvq0asl Rtti_0_sysvq0asl;
typedef struct LongString_0_sysvq0asl LongString_0_sysvq0asl;
typedef struct RefArg_0_ref3e1grm1 RefArg_0_ref3e1grm1;
typedef struct X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm;
typedef struct string_0_sysvq0asl string_0_sysvq0asl;
typedef struct RefCase_0_ref3e1grm1 RefCase_0_ref3e1grm1;
typedef struct X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1 X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1;
typedef struct X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1;
typedef struct seq_0_I2o7qlg1_ans73xenm seq_0_I2o7qlg1_ans73xenm;
typedef struct X60Qt_0_IArefSX52ootX4fbjX2e0X2esysvq0asl_elef3abwb1 X60Qt_0_IArefSX52ootX4fbjX2e0X2esysvq0asl_elef3abwb1;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm;
typedef struct Found_0_Ifz0qwr_elef3abwb1 Found_0_Ifz0qwr_elef3abwb1;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22 X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22;
typedef struct Found_0_I3p263t_elef3abwb1 Found_0_I3p263t_elef3abwb1;
typedef struct runX60Qenv_0_tes1d7yay1 runX60Qenv_0_tes1d7yay1;
typedef struct Exception_0_sysvq0asl Exception_0_sysvq0asl;
typedef struct ArrayError_Obj_0_faignbvsy1 ArrayError_Obj_0_faignbvsy1;
typedef struct X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs;
typedef struct X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1;
typedef struct Reading_0_tap0nnptj1 Reading_0_tap0nnptj1;
typedef struct RootObj_0_sysvq0asl{
  Rtti_0_sysvq0asl* vt_00;}
RootObj_0_sysvq0asl;
typedef struct string_0_sysvq0asl{
  NU64 bytes_0;
  LongString_0_sysvq0asl* more_0;}
string_0_sysvq0asl;
typedef struct seq_0_I0tuylb_ans73xenm{
  NI64 len_0;
  RefArg_0_ref3e1grm1* data_0;}
seq_0_I0tuylb_ans73xenm;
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
typedef struct RefArray_0_ref3e1grm1{
  string_0_sysvq0asl dtype_0;
  seq_0_Iotb7mc_alg6wab0a shape_0;
  seq_0_Izimvvd1_ans73xenm f_0;
  seq_0_Iotb7mc_alg6wab0a i_0;
  seq_0_Ijmiee61_con0ljxz8 u_0;}
RefArray_0_ref3e1grm1;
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
typedef struct runX60Qenv_0_tes1d7yay1{
  RootObj_0_sysvq0asl Q;
  string_0_sysvq0asl nameX60Qf_0_tes1d7yay1;
  NI64 seenX60Qf_1_tes1d7yay1;
  RefCase_0_ref3e1grm1 cX60Qf_2_tes1d7yay1;
  NI64 stopAfterX60Qf_3_tes1d7yay1;}
runX60Qenv_0_tes1d7yay1;
typedef struct Tally_0_tes1d7yay1{
  NI64 answers_0;
  NI64 items_0;
  NI64 moved_0;
  NI64 asked_0;
  NF64 far_0;}
Tally_0_tes1d7yay1;
typedef struct seq_0_I2o7qlg1_ans73xenm{
  NI64 len_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** data_0;}
seq_0_I2o7qlg1_ans73xenm;
typedef struct openArray_0_Ig73pnk_alg6wab0a{
  string_0_sysvq0asl* a_0;
  NI64 len_0;}
openArray_0_Ig73pnk_alg6wab0a;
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
typedef struct openArray_0_Ilo3aqy1_ans73xenm{
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** a_0;
  NI64 len_0;}
openArray_0_Ilo3aqy1_ans73xenm;
typedef struct openArray_0_Is78vjs1_con0ljxz8{
  RefCase_0_ref3e1grm1* a_0;
  NI64 len_0;}
openArray_0_Is78vjs1_con0ljxz8;
typedef struct openArray_0_Ij9i6zj_alg6wab0a{
  NI64* a_0;
  NI64 len_0;}
openArray_0_Ij9i6zj_alg6wab0a;
typedef struct seq_0_Ixdx2fh1_alg6wab0a{
  NI64 len_0;
  string_0_sysvq0asl* data_0;}
seq_0_Ixdx2fh1_alg6wab0a;
typedef struct seq_0_Ikibori_con0ljxz8{
  NI64 len_0;
  RefCase_0_ref3e1grm1* data_0;}
seq_0_Ikibori_con0ljxz8;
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
typedef struct Exception_0_sysvq0asl{
  RootObj_0_sysvq0asl Q;
  string_0_sysvq0asl msg_0;}
Exception_0_sysvq0asl;
typedef struct X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm{
  NI r_00;
  Exception_0_sysvq0asl d_00;}
X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm;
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
typedef struct X60Qt_0_IAarraySstringX2e0X2esysvq0aslS3_oswd7dmm{
  string_0_sysvq0asl a[IL64(3)];}
X60Qt_0_IAarraySstringX2e0X2esysvq0aslS3_oswd7dmm;
typedef struct X60Qt_0_IArefSrunX60envX2e0X2etes1d7yay1_tes1d7yay1{
  NI r_00;
  runX60Qenv_0_tes1d7yay1 d_00;}
X60Qt_0_IArefSrunX60envX2e0X2etes1d7yay1_tes1d7yay1;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22{
  ErrorCode_0_sysvq0asl fld_0;
  NB8 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22;
typedef struct X60Qt_0_IAarraySstringX2e0X2esysvq0aslS2_dectcgkg81{
  string_0_sysvq0asl a[IL64(2)];}
X60Qt_0_IAarraySstringX2e0X2esysvq0aslS2_dectcgkg81;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46oundX2e0X2eX49fz0qwr_elef3abwb1{
  ErrorCode_0_sysvq0asl fld_0;
  Found_0_Ifz0qwr_elef3abwb1 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46oundX2e0X2eX49fz0qwr_elef3abwb1;
typedef X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm (* X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZSseqX2e0X2eX492o7qlg1AR0SX52ootX4fbjX2e0X2esysvq0aslZAR0SR4ZAnimcallZAtrueZAtrue_elef3abwb1)(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*, seq_0_I2o7qlg1_ans73xenm, X60Qt_0_IArefSX52ootX4fbjX2e0X2esysvq0asl_elef3abwb1*);
typedef struct X60Qt_0_IAclosureX54upleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZSseqX2e0X2eX492o7qlg1AR0SX52ootX4fbjX2e0X2esysvq0aslZAR0SR4ZAnimcallZAtrueZAtrueArefSX52ootX4fbjX2e0X2esysvq0asl_elef3abwb1{
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZSseqX2e0X2eX492o7qlg1AR0SX52ootX4fbjX2e0X2esysvq0aslZAR0SR4ZAnimcallZAtrueZAtrue_elef3abwb1 fld_0;
  X60Qt_0_IArefSX52ootX4fbjX2e0X2esysvq0asl_elef3abwb1* fld_1;}
X60Qt_0_IAclosureX54upleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZSseqX2e0X2eX492o7qlg1AR0SX52ootX4fbjX2e0X2esysvq0aslZAR0SR4ZAnimcallZAtrueZAtrueArefSX52ootX4fbjX2e0X2esysvq0asl_elef3abwb1;
typedef X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22 (* X60Qt_0_ISX46oundX2e0X2eX49fz0qwrArefSX52ootX4fbjX2e0X2esysvq0aslZAboolZAnimcallZAtrueZAR72_elef3abwb1)(Found_0_Ifz0qwr_elef3abwb1*, X60Qt_0_IArefSX52ootX4fbjX2e0X2esysvq0asl_elef3abwb1*);
typedef struct X60Qt_0_IAclosureX54upleSX46oundX2e0X2eX49fz0qwrArefSX52ootX4fbjX2e0X2esysvq0aslZAboolZAnimcallZAtrueZAR72ArefSX52ootX4fbjX2e0X2esysvq0asl_elef3abwb1{
  X60Qt_0_ISX46oundX2e0X2eX49fz0qwrArefSX52ootX4fbjX2e0X2esysvq0aslZAboolZAnimcallZAtrueZAR72_elef3abwb1 fld_0;
  X60Qt_0_IArefSX52ootX4fbjX2e0X2esysvq0asl_elef3abwb1* fld_1;}
X60Qt_0_IAclosureX54upleSX46oundX2e0X2eX49fz0qwrArefSX52ootX4fbjX2e0X2esysvq0aslZAboolZAnimcallZAtrueZAR72ArefSX52ootX4fbjX2e0X2esysvq0asl_elef3abwb1;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46oundX2e0X2eX493p263t_elef3abwb1{
  ErrorCode_0_sysvq0asl fld_0;
  Found_0_I3p263t_elef3abwb1 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46oundX2e0X2eX493p263t_elef3abwb1;
typedef X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22 (* X60Qt_0_ISX46oundX2e0X2eX493p263tArefSX52ootX4fbjX2e0X2esysvq0aslZAboolZAnimcallZAtrueZAR72_elef3abwb1)(Found_0_I3p263t_elef3abwb1*, X60Qt_0_IArefSX52ootX4fbjX2e0X2esysvq0asl_elef3abwb1*);
typedef struct X60Qt_0_IAclosureX54upleSX46oundX2e0X2eX493p263tArefSX52ootX4fbjX2e0X2esysvq0aslZAboolZAnimcallZAtrueZAR72ArefSX52ootX4fbjX2e0X2esysvq0asl_elef3abwb1{
  X60Qt_0_ISX46oundX2e0X2eX493p263tArefSX52ootX4fbjX2e0X2esysvq0aslZAboolZAnimcallZAtrueZAR72_elef3abwb1 fld_0;
  X60Qt_0_IArefSX52ootX4fbjX2e0X2esysvq0asl_elef3abwb1* fld_1;}
X60Qt_0_IAclosureX54upleSX46oundX2e0X2eX493p263tArefSX52ootX4fbjX2e0X2esysvq0aslZAboolZAnimcallZAtrueZAR72ArefSX52ootX4fbjX2e0X2esysvq0asl_elef3abwb1;
typedef struct Bracket_0_Ivaitvd1_elef3abwb1{
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* success_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* status_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* nfev_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* nit_0;
  X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm bracket_0;
  X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm fBracket_0;}
Bracket_0_Ivaitvd1_elef3abwb1;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX42racketX2e0X2eX49vaitvd1_elef3abwb1{
  ErrorCode_0_sysvq0asl fld_0;
  Bracket_0_Ivaitvd1_elef3abwb1 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX42racketX2e0X2eX49vaitvd1_elef3abwb1;
typedef struct Bracket_0_Id0pavs1_elef3abwb1{
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* success_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* status_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* nfev_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* nit_0;
  X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_deceqey121 bracket_0;
  X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_deceqey121 fBracket_0;}
Bracket_0_Id0pavs1_elef3abwb1;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX42racketX2e0X2eX49d0pavs1_elef3abwb1{
  ErrorCode_0_sysvq0asl fld_0;
  Bracket_0_Id0pavs1_elef3abwb1 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX42racketX2e0X2eX49d0pavs1_elef3abwb1;
typedef struct X60Qt_0_IAarrayArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZS2_ans73xenm{
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a[IL64(2)];}
X60Qt_0_IAarrayArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZS2_ans73xenm;
typedef struct X60Qt_0_IAarrayArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZS1_braz3ue8c{
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a[IL64(1)];}
X60Qt_0_IAarrayArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZS1_braz3ue8c;
typedef struct ArrayError_Obj_0_faignbvsy1{
  Exception_0_sysvq0asl Q;}
ArrayError_Obj_0_faignbvsy1;
typedef struct X60Qt_0_IArefSX41rrayX45rrorX2eX4fbjX2e0X2efaignbvsy1_ask8eew22{
  NI r_00;
  ArrayError_Obj_0_faignbvsy1 d_00;}
X60Qt_0_IArefSX41rrayX45rrorX2eX4fbjX2e0X2efaignbvsy1_ask8eew22;
typedef N_NIMCALL_PTR(void,  X60Qt_0_ISrunX60envX2e0X2etes1d7yay1SEAnimcallZAfalseZAR38_tes1d7yay1)(runX60Qenv_0_tes1d7yay1*);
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
typedef struct Complex_0_Ilfacl51_ask5c81m5{
  NF64 re_0;
  NF64 im_0;}
Complex_0_Ilfacl51_ask5c81m5;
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
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm line_0_tes1d7yay1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_1, seq_0_I2o7qlg1_ans73xenm args_1);
static inline NF64* getQ_8_IcpmxdmX60Qbody_0_tes1d7yay1(seq_0_Izimvvd1_ans73xenm* sX60Qb_15, NI64 iX60Qb_6);
static inline NB8 contains_2_Iwfxzva_tes1d7yay1(openArray_0_Ig73pnk_alg6wab0a a_8, string_0_sysvq0asl elem_2);
static inline NI64* getQ_8_Ii9b88kX60Qbody_0_tes1d7yay1(seq_0_Iotb7mc_alg6wab0a* sX60Qb_16, NI64 iX60Qb_7);
static inline seq_0_I2o7qlg1_ans73xenm newSeqUninit_0_I0qr8ziX60Qbody_0_tes1d7yay1(NI64 sizeX60Qb_1);
static inline string_0_sysvq0asl* getQ_11_IggvztrX60Qbody_0_tes1d7yay1(openArray_0_Ig73pnk_alg6wab0a xX60Qb_32, NI64 idxX60Qb_2);
static inline RefCase_0_ref3e1grm1* getQ_11_Iq4ir5q1X60Qbody_0_tes1d7yay1(openArray_0_Is78vjs1_con0ljxz8 xX60Qb_33, NI64 idxX60Qb_3);
void eQdestroyQ_SX46oundX2e0X2eX49fz0qwr_0_tes1d7yay1(Found_0_Ifz0qwr_elef3abwb1* dest_0);
void eQwasmovedQ_SX46oundX2e0X2eX49fz0qwr_0_tes1d7yay1(Found_0_Ifz0qwr_elef3abwb1* dest_0);
void eQdestroyQ_SX46oundX2e0X2eX493p263t_0_tes1d7yay1(Found_0_I3p263t_elef3abwb1* dest_0);
void eQwasmovedQ_SX46oundX2e0X2eX493p263t_0_tes1d7yay1(Found_0_I3p263t_elef3abwb1* dest_0);
void eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_tes1d7yay1(X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm dest_0);
void eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0);
void eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** dest_0);
X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* src_0);
void eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_0_tes1d7yay1(X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_deceqey121 dest_0);
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes1d7yay1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm* dest_0);
void eQdestroyQ_ArefSrunX60envX2e0X2etes1d7yay1_0_tes1d7yay1(X60Qt_0_IArefSrunX60envX2e0X2etes1d7yay1_tes1d7yay1* dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46oundX2e0X2eX49fz0qwr_0_tes1d7yay1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46oundX2e0X2eX49fz0qwr_elef3abwb1* dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46oundX2e0X2eX493p263t_0_tes1d7yay1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46oundX2e0X2eX493p263t_elef3abwb1* dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX42racketX2e0X2eX49vaitvd1_0_tes1d7yay1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX42racketX2e0X2eX49vaitvd1_elef3abwb1* dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX42racketX2e0X2eX49d0pavs1_0_tes1d7yay1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX42racketX2e0X2eX49d0pavs1_elef3abwb1* dest_0);
void eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes1d7yay1(X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* dest_0);
X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes1d7yay1(X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* src_0);
void eQdestroyQ_SrunX60envX2e0X2etes1d7yay1_0_tes1d7yay1(runX60Qenv_0_tes1d7yay1* dest_0);
extern __thread X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* exc_0_sysvq0asl;
static inline NB8 arcDec_0_sysvq0asl(NI64* memLoc_1);
extern void eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1(Array_Obj_0_dis5o5k5u1 dest_0);
extern void deallocFixed_0_sysvq0asl(void* p_30);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm stack_0_funtz6gny(openArray_0_Ilo3aqy1_ans73xenm arrays_2, NI64 axis_37);
extern Complex_0_Ilfacl51_ask5c81m5 X27Qj_0_comvc20t91(string_0_sysvq0asl digits_0);
extern Complex_0_Ilfacl51_ask5c81m5 plusQ_4_comvc20t91(NI64 a_4, Complex_0_Ilfacl51_ask5c81m5 b_4);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm starQ_5_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_20, Complex_0_Ilfacl51_ask5c81m5 x2_20);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm starQ_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_15, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_15);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm starQ_4_opeox9hqg(NI64 x1_19, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_19);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm minusQ_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_8, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_8);
static inline X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** getQ_8_I9q6vih1_ask5c81m5(seq_0_I2o7qlg1_ans73xenm* s_12, NI64 i_4);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm plusQ_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_1, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_1);
static inline void arcInc_0_sysvq0asl(NI64* memLoc_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm slashQ_4_opeox9hqg(NI64 x1_26, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_26);
extern N_NOINLINE void __attribute__((noreturn)) panic_0_sysvq0asl(string_0_sysvq0asl s_81);
extern LongString_0_sysvq0asl const strlit_0_I12772532834582577562_ans73xenm;
extern LongString_0_sysvq0asl const strlit_0_I7548690297617547839_ans73xenm;
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm plusQ_2_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_3, NI64 x2_3);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm sin_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_10);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm exp_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_8);
static inline NB8 nimStrAtLe_0_sysvq0asl(string_0_sysvq0asl s_69, NI64 idx_2, NC8 ch_0);
extern NB8 equalStrings_0_sysvq0asl(string_0_sysvq0asl a_67, string_0_sysvq0asl b_17);
extern NB8 hasArg_0_ref3e1grm1(RefCase_0_ref3e1grm1* c_2, string_0_sysvq0asl name_2);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm notGiven_0_elef3abwb1(void);
extern RefArray_0_ref3e1grm1 arrayArg_0_ref3e1grm1(RefCase_0_ref3e1grm1* c_4, string_0_sysvq0asl name_4);
extern Values_0_val65rcmq1 toValues_0_con0ljxz8(RefArray_0_ref3e1grm1* a_0, NB8* ok_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_0_bachjlq201(Values_0_val65rcmq1* v_0, Backend_0_dis5o5k5u1 backend_0);
extern void eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1(Values_0_val65rcmq1* dest_0);
extern void eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1(RefArray_0_ref3e1grm1* dest_0);
extern N_NOINLINE void __attribute__((noreturn)) failedAssertImpl_0_assy765wm(string_0_sysvq0asl msg_1);
extern void eQwasmovedQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1(RefArray_0_ref3e1grm1* dest_0);
extern string_0_sysvq0asl name_0_dtyez3dct1(DType_0_dtyez3dct1 d_0);
extern seq_0_Iotb7mc_alg6wab0a eQdup_1_Is27omc_alg6wab0a(seq_0_Iotb7mc_alg6wab0a a_11);
extern seq_0_Izimvvd1_ans73xenm eQdup_1_Imfj8kj_ans73xenm(seq_0_Izimvvd1_ans73xenm a_32);
extern seq_0_Ijmiee61_con0ljxz8 eQdup_1_Iwccgs4_con0ljxz8(seq_0_Ijmiee61_con0ljxz8 a_91);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm values_1_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_3);
extern RefArray_0_ref3e1grm1 answer_0_ref3e1grm1(RefCase_0_ref3e1grm1* c_5, string_0_sysvq0asl name_5);
extern NB8 eqQ_21_sysvq0asl(string_0_sysvq0asl a_68, string_0_sysvq0asl b_18);
extern NB8 eqQ_25_Iobtno91_con0ljxz8(seq_0_Iotb7mc_alg6wab0a x_44, seq_0_Iotb7mc_alg6wab0a y_14);
extern string_0_sysvq0asl dollarQ_10_Ivupm3n_elef3abwb1(seq_0_Iotb7mc_alg6wab0a x_30);
extern NI64 len_4_sysvq0asl(string_0_sysvq0asl s_38);
extern string_0_sysvq0asl newStringOfCap_0_sysvq0asl(NI64 len_8);
extern void add_2_sysvq0asl(string_0_sysvq0asl* s_61, string_0_sysvq0asl part_0);
extern void write_0_syn1lfpjv(X60Qt_0_IArefSX46ileX4fbjX2e0X2esyn1lfpjv_fil5gtkhy* f_6, string_0_sysvq0asl s_0);
extern X60Qt_0_IArefSX46ileX4fbjX2e0X2esyn1lfpjv_fil5gtkhy* stdout_0_syn1lfpjv;
extern void write_7_syn1lfpjv(X60Qt_0_IArefSX46ileX4fbjX2e0X2esyn1lfpjv_fil5gtkhy* f_13, NC8 c_0);
extern void nimStrDestroy(string_0_sysvq0asl s_49);
extern RefArg_0_ref3e1grm1 arg_0_ref3e1grm1(RefCase_0_ref3e1grm1* c_3, string_0_sysvq0asl name_3);
static inline void nimStrWasMoved(string_0_sysvq0asl* s_48);
static inline NI64 len_3_I9o6asf_ans73xenm(seq_0_Izimvvd1_ans73xenm s_49);
static inline NI64 len_3_I12oavy1_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_15);
static inline NF64* getQ_8_Icpmxdm_ans73xenm(seq_0_Izimvvd1_ans73xenm* s_5, NI64 i_3);
extern NB8 sameBits_0_ref3e1grm1(NF64 a_0, NF64 b_0);
static inline NF64 abs_1_sysvq0asl(NF64 x_378);
static inline openArray_0_Ig73pnk_alg6wab0a toOpenArray_0_Ib2y0vy1_oswd7dmm(X60Qt_0_IAarraySstringX2e0X2esysvq0aslS3_oswd7dmm* x_7);
static inline NI64* getQ_8_Ii9b88k_ans73xenm(seq_0_Iotb7mc_alg6wab0a* s_9, NI64 i_5);
static inline NI64 abs_0_Ibvf099_bufycwoyy1(NI64 x_17);
extern string_0_sysvq0asl dollarQ_6_Iubkifn_braz3ue8c(NI64 x_9);
extern void eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1(RefArg_0_ref3e1grm1* dest_0);
extern seq_0_Iotb7mc_alg6wab0a shape_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_2);
extern void eQdestroy_1_Iez2nr5_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_7);
extern void* allocFixed_0_sysvq0asl(NI64 size_35);
extern void eQwasmovedQ_SX52efX43aseX2e0X2eref3e1grm1_0_ref3e1grm1(RefCase_0_ref3e1grm1* dest_0);
extern RefCase_0_ref3e1grm1 eQdupQ_SX52efX43aseX2e0X2eref3e1grm1_0_ref3e1grm1(RefCase_0_ref3e1grm1* src_0);
extern void eQdestroyQ_SX52efX43aseX2e0X2eref3e1grm1_0_ref3e1grm1(RefCase_0_ref3e1grm1* dest_0);
static inline openArray_0_Ig73pnk_alg6wab0a toOpenArray_0_I7o82nc_str7j0ifg(X60Qt_0_IAarraySstringX2e0X2esysvq0aslS2_dectcgkg81* x_30);
static inline NI64 len_6_Igv2wyu1_con0ljxz8(openArray_0_Ig73pnk_alg6wab0a a_73);
extern void eQdestroy_1_Iqer3mv1_ans73xenm(seq_0_I2o7qlg1_ans73xenm s_34);
static inline void add_0_I4rzua9_ask8eew22(seq_0_I2o7qlg1_ans73xenm* s_6, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* elem_1);
extern Tolerances_0_elef3abwb1 tolerances_0_elef3abwb1(NF64 xatol_0, NF64 xrtol_0, NF64 fatol_0, NF64 frtol_0);
extern void eQwasmovedQ_SX46oundX2e0X2eX49fz0qwr_0_elef3abwb1(Found_0_Ifz0qwr_elef3abwb1* dest_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46oundX2e0X2eX49fz0qwr_elef3abwb1 findRoot_1_elef3abwb1(X60Qt_0_IAclosureX54upleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZSseqX2e0X2eX492o7qlg1AR0SX52ootX4fbjX2e0X2esysvq0aslZAR0SR4ZAnimcallZAtrueZAtrueArefSX52ootX4fbjX2e0X2esysvq0asl_elef3abwb1 f_4, X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm init_2, seq_0_I2o7qlg1_ans73xenm args_5, Tolerances_0_elef3abwb1* tolerances_2, NI64 maxiter_3, X60Qt_0_IAclosureX54upleSX46oundX2e0X2eX49fz0qwrArefSX52ootX4fbjX2e0X2esysvq0aslZAboolZAnimcallZAtrueZAR72ArefSX52ootX4fbjX2e0X2esysvq0asl_elef3abwb1 callback_1);
extern void eQdestroyQ_SX46oundX2e0X2eX49fz0qwr_0_elef3abwb1(Found_0_Ifz0qwr_elef3abwb1* dest_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46oundX2e0X2eX49fz0qwr_elef3abwb1 findRoot_0_elef3abwb1(X60Qt_0_IAclosureX54upleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZSseqX2e0X2eX492o7qlg1AR0SX52ootX4fbjX2e0X2esysvq0aslZAR0SR4ZAnimcallZAtrueZAtrueArefSX52ootX4fbjX2e0X2esysvq0asl_elef3abwb1 f_3, X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm init_1, seq_0_I2o7qlg1_ans73xenm args_4, Tolerances_0_elef3abwb1* tolerances_1, NI64 maxiter_2);
extern void eQwasmovedQ_SX46oundX2e0X2eX493p263t_0_elef3abwb1(Found_0_I3p263t_elef3abwb1* dest_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46oundX2e0X2eX493p263t_elef3abwb1 findMinimum_1_elef3abwb1(X60Qt_0_IAclosureX54upleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZSseqX2e0X2eX492o7qlg1AR0SX52ootX4fbjX2e0X2esysvq0aslZAR0SR4ZAnimcallZAtrueZAtrueArefSX52ootX4fbjX2e0X2esysvq0asl_elef3abwb1 f_7, X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_deceqey121 init_5, seq_0_I2o7qlg1_ans73xenm args_8, Tolerances_0_elef3abwb1* tolerances_5, NI64 maxiter_6, X60Qt_0_IAclosureX54upleSX46oundX2e0X2eX493p263tArefSX52ootX4fbjX2e0X2esysvq0aslZAboolZAnimcallZAtrueZAR72ArefSX52ootX4fbjX2e0X2esysvq0asl_elef3abwb1 callback_3);
extern void eQdestroyQ_SX46oundX2e0X2eX493p263t_0_elef3abwb1(Found_0_I3p263t_elef3abwb1* dest_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46oundX2e0X2eX493p263t_elef3abwb1 findMinimum_0_elef3abwb1(X60Qt_0_IAclosureX54upleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZSseqX2e0X2eX492o7qlg1AR0SX52ootX4fbjX2e0X2esysvq0aslZAR0SR4ZAnimcallZAtrueZAtrueArefSX52ootX4fbjX2e0X2esysvq0asl_elef3abwb1 f_6, X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_deceqey121 init_4, seq_0_I2o7qlg1_ans73xenm args_7, Tolerances_0_elef3abwb1* tolerances_4, NI64 maxiter_5);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX42racketX2e0X2eX49vaitvd1_elef3abwb1 bracketRoot_0_elef3abwb1(X60Qt_0_IAclosureX54upleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZSseqX2e0X2eX492o7qlg1AR0SX52ootX4fbjX2e0X2esysvq0aslZAR0SR4ZAnimcallZAtrueZAtrueArefSX52ootX4fbjX2e0X2esysvq0asl_elef3abwb1 f_8, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* left_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* right_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* xmin_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* xmax_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* factor_1, seq_0_I2o7qlg1_ans73xenm args_9, NI64 maxiter_7);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX42racketX2e0X2eX49d0pavs1_elef3abwb1 bracketMinimum_0_elef3abwb1(X60Qt_0_IAclosureX54upleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZSseqX2e0X2eX492o7qlg1AR0SX52ootX4fbjX2e0X2esysvq0aslZAR0SR4ZAnimcallZAtrueZAtrueArefSX52ootX4fbjX2e0X2esysvq0asl_elef3abwb1 f_9, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* middle_1, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* left_1, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* right_1, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* xmin_1, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* xmax_1, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* factor_2, seq_0_I2o7qlg1_ans73xenm args_10, NI64 maxiter_8);
extern RefFile_0_ref3e1grm1 parseReference_0_ref3e1grm1(string_0_sysvq0asl text_0);
extern string_0_sysvq0asl const elementwiseCases_0_eley507q71;
static inline NI64 len_3_Ixq6taz_alg6wab0a(seq_0_Ixdx2fh1_alg6wab0a s_17);
static inline NI64 len_3_Iiitoqm1_con0ljxz8(seq_0_Ikibori_con0ljxz8 s_89);
static inline openArray_0_Is78vjs1_con0ljxz8 toOpenArray_1_I95j6tz_con0ljxz8(seq_0_Ikibori_con0ljxz8* s_87);
static inline NI64 len_6_Ijtdt35_con0ljxz8(openArray_0_Is78vjs1_con0ljxz8 a_74);
static inline NI64 len_3_Iopntv11_ans73xenm(seq_0_I0tuylb_ans73xenm s_16);
extern NB8 held_0_defnmf4di(DType_0_dtyez3dct1 d_0, Backend_0_dis5o5k5u1 b_0);
extern NB8 has_0_bachjlq201(Backend_0_dis5o5k5u1 b_1, Capability_0_connwz6a8 c_0);
extern void eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1(RefFile_0_ref3e1grm1* dest_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_3_funtz6gny(NF64 x_51, Backend_0_dis5o5k5u1 backend_5);
extern seq_0_I2o7qlg1_ans73xenm atQ_0_Ivxdlj81_braz3ue8c(X60Qt_0_IAarrayArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZS1_braz3ue8c a_43);
static inline seq_0_I2o7qlg1_ans73xenm newSeqUninit_0_I0qr8ziX60Qbody_0_elef3abwb1(NI64 sizeX60Qb_1);
extern void* alloc_1_sysvq0asl(NI64 size_32);
extern LongString_0_sysvq0asl const strlit_0_I17883998204239970631_alg6wab0a;
extern X60Qt_0_IAiS64ZSEAnimcallZAfalseZAR17_sysvq0asl oomHandler_0_sysvq0asl;
extern void eQdestroyQ_SX42racketX2e0X2eX49vaitvd1_0_elef3abwb1(Bracket_0_Ivaitvd1_elef3abwb1* dest_0);
extern void eQdestroyQ_SX42racketX2e0X2eX49d0pavs1_0_elef3abwb1(Bracket_0_Id0pavs1_elef3abwb1* dest_0);
extern void eQdestroyQ_SX52ootX4fbjX2e0X2esysvq0asl_0_sysvq0asl(RootObj_0_sysvq0asl* dest_0);
extern N_NOINLINE void X60Qini_0_sysvq0asl(void);
extern N_NOINLINE void X60Qini_0_syn1lfpjv(void);
extern N_NOINLINE void X60Qini_0_vfsc9jn7(void);
extern N_NOINLINE void X60Qini_0_nifrvbbuv(void);
extern N_NOINLINE void X60Qini_0_nim09iemr(void);
extern N_NOINLINE void X60Qini_0_jud0a8e9p1(void);
extern string_0_sysvq0asl ampQ_3_sysvq0asl(string_0_sysvq0asl a_72, string_0_sysvq0asl b_22);
extern NI64 allocatedSize_0_sysvq0asl(void* p_29);
static inline NI64 recalcCap_0_sysvq0asl(NI64 oldCap_0, NI64 addedElements_0);
extern void* realloc_1_sysvq0asl(void* p_27, NI64 size_34);
static inline void seqFenceExit_0_sysvq0asl(NB8 fenced_0);
LongString_0_sysvq0asl const strlit_0_I1497867363294780339_tes1d7yay1 = {
  .fullLen_0 = IL64(8), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "parabola"}
;
LongString_0_sysvq0asl const strlit_0_I2394820659054225124_tes1d7yay1 = {
  .fullLen_0 = IL64(12), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = ", and SciPy "}
;
LongString_0_sysvq0asl const strlit_0_I928380427018336494_tes1d7yay1 = {
  .fullLen_0 = IL64(8), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "findRoot"}
;
LongString_0_sysvq0asl const strlit_0_I14988917423077453486_tes1d7yay1 = {
  .fullLen_0 = IL64(11), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "findMinimum"}
;
LongString_0_sysvq0asl const strlit_0_I11943089290960669402_tes1d7yay1 = {
  .fullLen_0 = IL64(22), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " items are not SciPy\'s"}
;
LongString_0_sysvq0asl const strlit_0_I17753395076370899625_tes1d7yay1 = {
  .fullLen_0 = IL64(9), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "stopAfter"}
;
LongString_0_sysvq0asl const strlit_0_I1980249438185987503_tes1d7yay1 = {
  .fullLen_0 = IL64(11), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "bracketRoot"}
;
NU32 const runX60QenvX60Qdy_0_tes1d7yay1[] = {
  1294232418ull, 40230640ull}
;
Rtti_0_sysvq0asl const runX60QenvX60Qvt_0_tes1d7yay1 = {
  .dl_0 = IL64(2), .dy_0 = ((NU32*)(&runX60QenvX60Qdy_0_tes1d7yay1)), .mt_0 = {
    ((void*)eQdestroyQ_SrunX60envX2e0X2etes1d7yay1_0_tes1d7yay1)}}
;
NB8 X60QiniGuard_0_tes1d7yay1;
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qcthunk_4_tes1d7yay1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_1, seq_0_I2o7qlg1_ans73xenm args_1, X60Qt_0_IArefSX52ootX4fbjX2e0X2esysvq0asl_elef3abwb1* X60Qep_0){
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
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = line_0_tes1d7yay1(x_1, args_1);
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
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qcthunk_5_tes1d7yay1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_10, seq_0_I2o7qlg1_ans73xenm args_10, X60Qt_0_IArefSX52ootX4fbjX2e0X2esysvq0asl_elef3abwb1* X60Qep_0){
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
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0;
  {
    {
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_36 = (&(*(&X60QcanRaise_0)).fld_1);
            {
              (*destX60Qh_36) = NIM_NIL;
              returnLabelX60Qh_37: ;}}
          returnLabelX60Qh_35: ;}}
      X60QcanRaise_0.fld_0 = IL64(0);
      X60Qt_0_IAarrayArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZS2_ans73xenm X60QconstRefTempX60Qh_27 = (X60Qt_0_IAarrayArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZS2_ans73xenm){
        .a = {
          x_10, x_10}}
      ;
      openArray_0_Ilo3aqy1_ans73xenm X60QxX60Qh_28;
      {
        {
          if  (((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
            {
              X60QxX60Qh_28 = (openArray_0_Ilo3aqy1_ans73xenm){
                .a_0 = NIM_NIL, .len_0 = IL64(0)}
              ;}}
          else {
            {
              X60QxX60Qh_28 = (openArray_0_Ilo3aqy1_ans73xenm){
                .a_0 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm**)(&(*(&X60QconstRefTempX60Qh_27)))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
              ;}}
          ;
          returnLabelX60Qh_40: ;}}
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaiseX60Qh_29 = stack_0_funtz6gny(X60QxX60Qh_28, IL64(0));
      if  (X60QcanRaiseX60Qh_29.fld_0) {
        X60QcanRaise_0.fld_0 = X60QcanRaiseX60Qh_29.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_30 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_43 = X60QcanRaiseX60Qh_29.fld_1;
              {
                if  (destX60Qh_43) {
                  NB8 X60QxX60Qh_44 = arcDec_0_sysvq0asl((&(*destX60Qh_43).r_00));
                  if  (X60QxX60Qh_44) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_43).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_43);}
                  ;}
                ;
                returnLabelX60Qh_45: ;}}
            returnLabelX60Qh_42: ;}}
        exc_0_sysvq0asl = X60QexitExcX60Qh_30;
        goto returnLabelX60Qh_33;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60QlhsX60Qh_31 = (&X60QcanRaise_0.fld_1);
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_46 = (*X60QlhsX60Qh_31);
        {
          if  (destX60Qh_46) {
            NB8 X60QxX60Qh_47 = arcDec_0_sysvq0asl((&(*destX60Qh_46).r_00));
            if  (X60QxX60Qh_47) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_46).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_46);}
            ;}
          ;
          returnLabelX60Qh_48: ;}}
      (*X60QlhsX60Qh_31) = X60QcanRaiseX60Qh_29.fld_1;
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_49 = (&X60QcanRaiseX60Qh_29.fld_1);
        {
          (*destX60Qh_49) = NIM_NIL;
          returnLabelX60Qh_50: ;}}
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_32 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_53 = X60QcanRaiseX60Qh_29.fld_1;
            {
              if  (destX60Qh_53) {
                NB8 X60QxX60Qh_54 = arcDec_0_sysvq0asl((&(*destX60Qh_53).r_00));
                if  (X60QxX60Qh_54) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_53).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_53);}
                ;}
              ;
              returnLabelX60Qh_55: ;}}
          returnLabelX60Qh_52: ;}}
      exc_0_sysvq0asl = X60QexitExcX60Qh_32;
      returnLabelX60Qh_33: ;}}
  if  (X60QcanRaise_0.fld_0) {
    X60QctRes_0.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_2 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_58 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_58) {
              NB8 X60QxX60Qh_59 = arcDec_0_sysvq0asl((&(*destX60Qh_58).r_00));
              if  (X60QxX60Qh_59) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_58).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_58);}
              ;}
            ;
            returnLabelX60Qh_60: ;}}
        returnLabelX60Qh_57: ;}}
    exc_0_sysvq0asl = X60QexitExc_2;
    return X60QctRes_0;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_1 = (&X60QctRes_0.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_61 = (*X60Qlhs_1);
    {
      if  (destX60Qh_61) {
        NB8 X60QxX60Qh_62 = arcDec_0_sysvq0asl((&(*destX60Qh_61).r_00));
        if  (X60QxX60Qh_62) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_61).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_61);}
        ;}
      ;
      returnLabelX60Qh_63: ;}}
  (*X60Qlhs_1) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_64 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_64) = NIM_NIL;
      returnLabelX60Qh_65: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_3 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_68 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_68) {
            NB8 X60QxX60Qh_69 = arcDec_0_sysvq0asl((&(*destX60Qh_68).r_00));
            if  (X60QxX60Qh_69) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_68).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_68);}
            ;}
          ;
          returnLabelX60Qh_70: ;}}
      returnLabelX60Qh_67: ;}}
  exc_0_sysvq0asl = X60QexitExc_3;
  return X60QctRes_0;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qcthunk_6_tes1d7yay1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_11, seq_0_I2o7qlg1_ans73xenm args_11, X60Qt_0_IArefSX52ootX4fbjX2e0X2esysvq0asl_elef3abwb1* X60Qep_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QctRes_0;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_73 = (&(*(&X60QctRes_0)).fld_1);
        {
          (*destX60Qh_73) = NIM_NIL;
          returnLabelX60Qh_74: ;}}
      returnLabelX60Qh_72: ;}}
  X60QctRes_0.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0;
  {
    {
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_87 = (&(*(&X60QcanRaise_0)).fld_1);
            {
              (*destX60Qh_87) = NIM_NIL;
              returnLabelX60Qh_88: ;}}
          returnLabelX60Qh_86: ;}}
      X60QcanRaise_0.fld_0 = IL64(0);
      Complex_0_Ilfacl51_ask5c81m5 X60QxX60Qh_78 = X27Qj_0_comvc20t91((string_0_sysvq0asl){
        .bytes_0 = 12801ull, .more_0 = NIM_NIL}
      );
      Complex_0_Ilfacl51_ask5c81m5 X60QxX60Qh_79 = plusQ_4_comvc20t91(IL64(1), X60QxX60Qh_78);
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaiseX60Qh_80 = starQ_5_opeox9hqg(x_11, X60QxX60Qh_79);
      if  (X60QcanRaiseX60Qh_80.fld_0) {
        X60QcanRaise_0.fld_0 = X60QcanRaiseX60Qh_80.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_81 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_91 = X60QcanRaiseX60Qh_80.fld_1;
              {
                if  (destX60Qh_91) {
                  NB8 X60QxX60Qh_92 = arcDec_0_sysvq0asl((&(*destX60Qh_91).r_00));
                  if  (X60QxX60Qh_92) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_91).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_91);}
                  ;}
                ;
                returnLabelX60Qh_93: ;}}
            returnLabelX60Qh_90: ;}}
        exc_0_sysvq0asl = X60QexitExcX60Qh_81;
        goto returnLabelX60Qh_84;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60QlhsX60Qh_82 = (&X60QcanRaise_0.fld_1);
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_94 = (*X60QlhsX60Qh_82);
        {
          if  (destX60Qh_94) {
            NB8 X60QxX60Qh_95 = arcDec_0_sysvq0asl((&(*destX60Qh_94).r_00));
            if  (X60QxX60Qh_95) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_94).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_94);}
            ;}
          ;
          returnLabelX60Qh_96: ;}}
      (*X60QlhsX60Qh_82) = X60QcanRaiseX60Qh_80.fld_1;
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_97 = (&X60QcanRaiseX60Qh_80.fld_1);
        {
          (*destX60Qh_97) = NIM_NIL;
          returnLabelX60Qh_98: ;}}
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_83 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_101 = X60QcanRaiseX60Qh_80.fld_1;
            {
              if  (destX60Qh_101) {
                NB8 X60QxX60Qh_102 = arcDec_0_sysvq0asl((&(*destX60Qh_101).r_00));
                if  (X60QxX60Qh_102) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_101).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_101);}
                ;}
              ;
              returnLabelX60Qh_103: ;}}
          returnLabelX60Qh_100: ;}}
      exc_0_sysvq0asl = X60QexitExcX60Qh_83;
      returnLabelX60Qh_84: ;}}
  if  (X60QcanRaise_0.fld_0) {
    X60QctRes_0.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_4 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_106 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_106) {
              NB8 X60QxX60Qh_107 = arcDec_0_sysvq0asl((&(*destX60Qh_106).r_00));
              if  (X60QxX60Qh_107) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_106).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_106);}
              ;}
            ;
            returnLabelX60Qh_108: ;}}
        returnLabelX60Qh_105: ;}}
    exc_0_sysvq0asl = X60QexitExc_4;
    return X60QctRes_0;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_2 = (&X60QctRes_0.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_109 = (*X60Qlhs_2);
    {
      if  (destX60Qh_109) {
        NB8 X60QxX60Qh_110 = arcDec_0_sysvq0asl((&(*destX60Qh_109).r_00));
        if  (X60QxX60Qh_110) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_109).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_109);}
        ;}
      ;
      returnLabelX60Qh_111: ;}}
  (*X60Qlhs_2) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_112 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_112) = NIM_NIL;
      returnLabelX60Qh_113: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_5 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_116 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_116) {
            NB8 X60QxX60Qh_117 = arcDec_0_sysvq0asl((&(*destX60Qh_116).r_00));
            if  (X60QxX60Qh_117) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_116).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_116);}
            ;}
          ;
          returnLabelX60Qh_118: ;}}
      returnLabelX60Qh_115: ;}}
  exc_0_sysvq0asl = X60QexitExc_5;
  return X60QctRes_0;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm cubic_0_tes1d7yay1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_0, seq_0_I2o7qlg1_ans73xenm args_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_0;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1((&result_0));
  result_0.fld_0 = IL64(0);
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_0 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(x_0);
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_1 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(x_0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_0 = starQ_0_opeox9hqg(X60Qxc_0, X60Qxc_1);
  if  (X60Qx_0.fld_0) {
    result_0.fld_0 = X60Qx_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_6 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_0);
    exc_0_sysvq0asl = X60QexitExc_6;
    return result_0;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_3 = X60Qx_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1((&X60Qx_0.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_2 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(x_0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_1 = starQ_0_opeox9hqg(X60Qtmp_3, X60Qxc_2);
  if  (X60Qx_1.fld_0) {
    result_0.fld_0 = X60Qx_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_7 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_0);
    exc_0_sysvq0asl = X60QexitExc_7;
    return result_0;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_3 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(x_0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_2 = starQ_4_opeox9hqg(IL64(2), X60Qxc_3);
  if  (X60Qx_2.fld_0) {
    result_0.fld_0 = X60Qx_2.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_8 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_2);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_0);
    exc_0_sysvq0asl = X60QexitExc_8;
    return result_0;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_4 = X60Qx_1.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1((&X60Qx_1.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_5 = X60Qx_2.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1((&X60Qx_2.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_3 = minusQ_0_opeox9hqg(X60Qtmp_4, X60Qtmp_5);
  if  (X60Qx_3.fld_0) {
    result_0.fld_0 = X60Qx_3.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_9 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_3);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_2);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_0);
    exc_0_sysvq0asl = X60QexitExc_9;
    return result_0;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_4 = getQ_8_I9q6vih1_ask5c81m5((&args_0), IL64(0));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_6 = X60Qx_3.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1((&X60Qx_3.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_4 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1((*X60Qx_4));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = minusQ_0_opeox9hqg(X60Qtmp_6, X60Qxc_4);
  if  (X60QcanRaise_0.fld_0) {
    result_0.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_10 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60QcanRaise_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_3);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_2);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_0);
    exc_0_sysvq0asl = X60QexitExc_10;
    return result_0;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_7 = (&result_0.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1((*X60Qlhs_7));
  (*X60Qlhs_7) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_11 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60QcanRaise_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_3);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_2);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_1);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_0);
  exc_0_sysvq0asl = X60QexitExc_11;
  return result_0;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm line_0_tes1d7yay1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_1, seq_0_I2o7qlg1_ans73xenm args_1){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_1;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1((&result_1));
  result_1.fld_0 = IL64(0);
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_5 = getQ_8_I9q6vih1_ask5c81m5((&args_1), IL64(0));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_5 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(x_1);
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_6 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1((*X60Qx_5));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = minusQ_0_opeox9hqg(X60Qxc_5, X60Qxc_6);
  if  (X60QcanRaise_0.fld_0) {
    result_1.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_12 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60QcanRaise_0);
    exc_0_sysvq0asl = X60QexitExc_12;
    return result_1;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_8 = (&result_1.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1((*X60Qlhs_8));
  (*X60Qlhs_8) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_13 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60QcanRaise_0);
  exc_0_sysvq0asl = X60QexitExc_13;
  return result_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm bump_0_tes1d7yay1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_2, seq_0_I2o7qlg1_ans73xenm args_2){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_2;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1((&result_2));
  result_2.fld_0 = IL64(0);
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_7 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(x_2);
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_8 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(x_2);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_6 = starQ_0_opeox9hqg(X60Qxc_7, X60Qxc_8);
  if  (X60Qx_6.fld_0) {
    result_2.fld_0 = X60Qx_6.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_14 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_6);
    exc_0_sysvq0asl = X60QexitExc_14;
    return result_2;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_7 = getQ_8_I9q6vih1_ask5c81m5((&args_2), IL64(0));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_9 = X60Qx_6.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1((&X60Qx_6.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_9 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1((*X60Qx_7));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = plusQ_0_opeox9hqg(X60Qtmp_9, X60Qxc_9);
  if  (X60QcanRaise_0.fld_0) {
    result_2.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_15 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60QcanRaise_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_6);
    exc_0_sysvq0asl = X60QexitExc_15;
    return result_2;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_10 = (&result_2.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1((*X60Qlhs_10));
  (*X60Qlhs_10) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_16 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60QcanRaise_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_6);
  exc_0_sysvq0asl = X60QexitExc_16;
  return result_2;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm inverse_0_tes1d7yay1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_3, seq_0_I2o7qlg1_ans73xenm args_3){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_3;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_121 = (&(*(&result_3)).fld_1);
        {
          (*destX60Qh_121) = NIM_NIL;
          returnLabelX60Qh_122: ;}}
      returnLabelX60Qh_120: ;}}
  result_3.fld_0 = IL64(0);
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_10;
  {
    {
      if  (x_3) {
        arcInc_0_sysvq0asl((&(*x_3).r_00));}
      ;
      X60Qxc_10 = x_3;
      returnLabelX60Qh_125: ;}}
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_8 = slashQ_4_opeox9hqg(IL64(1), X60Qxc_10);
  if  (X60Qx_8.fld_0) {
    result_3.fld_0 = X60Qx_8.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_17 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_128 = X60Qx_8.fld_1;
          {
            if  (destX60Qh_128) {
              NB8 X60QxX60Qh_129 = arcDec_0_sysvq0asl((&(*destX60Qh_128).r_00));
              if  (X60QxX60Qh_129) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_128).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_128);}
              ;}
            ;
            returnLabelX60Qh_130: ;}}
        returnLabelX60Qh_127: ;}}
    exc_0_sysvq0asl = X60QexitExc_17;
    return result_3;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_9;
  {
    {
      if  ((!(IL64(0) < (*(&args_3)).len_0))) {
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
          X60Qx_9 = (&(*(&(*(&args_3)))).data_0[IL64(0)]);
          returnLabelX60Qh_138: ;}}
      returnLabelX60Qh_134: ;}}
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_11 = X60Qx_8.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_139 = (&X60Qx_8.fld_1);
    {
      (*destX60Qh_139) = NIM_NIL;
      returnLabelX60Qh_140: ;}}
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_11;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* srcX60Qh_141 = (*X60Qx_9);
    {
      if  (srcX60Qh_141) {
        arcInc_0_sysvq0asl((&(*srcX60Qh_141).r_00));}
      ;
      X60Qxc_11 = srcX60Qh_141;
      returnLabelX60Qh_143: ;}}
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = minusQ_0_opeox9hqg(X60Qtmp_11, X60Qxc_11);
  if  (X60QcanRaise_0.fld_0) {
    result_3.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_18 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_146 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_146) {
              NB8 X60QxX60Qh_147 = arcDec_0_sysvq0asl((&(*destX60Qh_146).r_00));
              if  (X60QxX60Qh_147) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_146).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_146);}
              ;}
            ;
            returnLabelX60Qh_148: ;}}
        returnLabelX60Qh_145: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_151 = X60Qx_8.fld_1;
          {
            if  (destX60Qh_151) {
              NB8 X60QxX60Qh_152 = arcDec_0_sysvq0asl((&(*destX60Qh_151).r_00));
              if  (X60QxX60Qh_152) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_151).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_151);}
              ;}
            ;
            returnLabelX60Qh_153: ;}}
        returnLabelX60Qh_150: ;}}
    exc_0_sysvq0asl = X60QexitExc_18;
    return result_3;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_12 = (&result_3.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_154 = (*X60Qlhs_12);
    {
      if  (destX60Qh_154) {
        NB8 X60QxX60Qh_155 = arcDec_0_sysvq0asl((&(*destX60Qh_154).r_00));
        if  (X60QxX60Qh_155) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_154).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_154);}
        ;}
      ;
      returnLabelX60Qh_156: ;}}
  (*X60Qlhs_12) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_157 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_157) = NIM_NIL;
      returnLabelX60Qh_158: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_19 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_161 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_161) {
            NB8 X60QxX60Qh_162 = arcDec_0_sysvq0asl((&(*destX60Qh_161).r_00));
            if  (X60QxX60Qh_162) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_161).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_161);}
            ;}
          ;
          returnLabelX60Qh_163: ;}}
      returnLabelX60Qh_160: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_166 = X60Qx_8.fld_1;
        {
          if  (destX60Qh_166) {
            NB8 X60QxX60Qh_167 = arcDec_0_sysvq0asl((&(*destX60Qh_166).r_00));
            if  (X60QxX60Qh_167) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_166).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_166);}
            ;}
          ;
          returnLabelX60Qh_168: ;}}
      returnLabelX60Qh_165: ;}}
  exc_0_sysvq0asl = X60QexitExc_19;
  return result_3;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm parabola_0_tes1d7yay1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_4, seq_0_I2o7qlg1_ans73xenm args_4){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_4;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1((&result_4));
  result_4.fld_0 = IL64(0);
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_10 = getQ_8_I9q6vih1_ask5c81m5((&args_4), IL64(0));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_12 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(x_4);
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_13 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1((*X60Qx_10));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_11 = minusQ_0_opeox9hqg(X60Qxc_12, X60Qxc_13);
  if  (X60Qx_11.fld_0) {
    result_4.fld_0 = X60Qx_11.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_20 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_11);
    exc_0_sysvq0asl = X60QexitExc_20;
    return result_4;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_12 = getQ_8_I9q6vih1_ask5c81m5((&args_4), IL64(0));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_14 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(x_4);
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_15 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1((*X60Qx_12));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_13 = minusQ_0_opeox9hqg(X60Qxc_14, X60Qxc_15);
  if  (X60Qx_13.fld_0) {
    result_4.fld_0 = X60Qx_13.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_21 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_13);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_11);
    exc_0_sysvq0asl = X60QexitExc_21;
    return result_4;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_13 = X60Qx_11.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1((&X60Qx_11.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_14 = X60Qx_13.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1((&X60Qx_13.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_14 = starQ_0_opeox9hqg(X60Qtmp_13, X60Qtmp_14);
  if  (X60Qx_14.fld_0) {
    result_4.fld_0 = X60Qx_14.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_22 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_14);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_13);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_11);
    exc_0_sysvq0asl = X60QexitExc_22;
    return result_4;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_15 = X60Qx_14.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1((&X60Qx_14.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = plusQ_2_opeox9hqg(X60Qtmp_15, IL64(2));
  if  (X60QcanRaise_0.fld_0) {
    result_4.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_23 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60QcanRaise_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_14);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_13);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_11);
    exc_0_sysvq0asl = X60QexitExc_23;
    return result_4;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_16 = (&result_4.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1((*X60Qlhs_16));
  (*X60Qlhs_16) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_24 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60QcanRaise_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_14);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_13);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_11);
  exc_0_sysvq0asl = X60QexitExc_24;
  return result_4;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm quartic_0_tes1d7yay1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_5, seq_0_I2o7qlg1_ans73xenm args_5){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_5;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1((&result_5));
  result_5.fld_0 = IL64(0);
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_16 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(x_5);
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_17 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(x_5);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_15 = starQ_0_opeox9hqg(X60Qxc_16, X60Qxc_17);
  if  (X60Qx_15.fld_0) {
    result_5.fld_0 = X60Qx_15.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_25 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_15);
    exc_0_sysvq0asl = X60QexitExc_25;
    return result_5;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_17 = X60Qx_15.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1((&X60Qx_15.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_18 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(x_5);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_16 = starQ_0_opeox9hqg(X60Qtmp_17, X60Qxc_18);
  if  (X60Qx_16.fld_0) {
    result_5.fld_0 = X60Qx_16.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_26 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_16);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_15);
    exc_0_sysvq0asl = X60QexitExc_26;
    return result_5;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_18 = X60Qx_16.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1((&X60Qx_16.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_19 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(x_5);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_17 = starQ_0_opeox9hqg(X60Qtmp_18, X60Qxc_19);
  if  (X60Qx_17.fld_0) {
    result_5.fld_0 = X60Qx_17.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_27 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_17);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_16);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_15);
    exc_0_sysvq0asl = X60QexitExc_27;
    return result_5;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_18 = getQ_8_I9q6vih1_ask5c81m5((&args_5), IL64(0));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_20 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1((*X60Qx_18));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_21 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(x_5);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_19 = starQ_0_opeox9hqg(X60Qxc_20, X60Qxc_21);
  if  (X60Qx_19.fld_0) {
    result_5.fld_0 = X60Qx_19.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_28 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_19);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_17);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_16);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_15);
    exc_0_sysvq0asl = X60QexitExc_28;
    return result_5;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_19 = X60Qx_19.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1((&X60Qx_19.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_22 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(x_5);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_20 = starQ_0_opeox9hqg(X60Qtmp_19, X60Qxc_22);
  if  (X60Qx_20.fld_0) {
    result_5.fld_0 = X60Qx_20.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_29 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_20);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_19);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_17);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_16);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_15);
    exc_0_sysvq0asl = X60QexitExc_29;
    return result_5;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_20 = X60Qx_17.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1((&X60Qx_17.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_21 = X60Qx_20.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1((&X60Qx_20.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_21 = minusQ_0_opeox9hqg(X60Qtmp_20, X60Qtmp_21);
  if  (X60Qx_21.fld_0) {
    result_5.fld_0 = X60Qx_21.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_30 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_21);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_20);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_19);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_17);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_16);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_15);
    exc_0_sysvq0asl = X60QexitExc_30;
    return result_5;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_22 = X60Qx_21.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1((&X60Qx_21.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_23 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(x_5);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = plusQ_0_opeox9hqg(X60Qtmp_22, X60Qxc_23);
  if  (X60QcanRaise_0.fld_0) {
    result_5.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_31 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60QcanRaise_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_21);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_20);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_19);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_17);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_16);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_15);
    exc_0_sysvq0asl = X60QexitExc_31;
    return result_5;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_23 = (&result_5.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1((*X60Qlhs_23));
  (*X60Qlhs_23) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_32 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60QcanRaise_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_21);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_20);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_19);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_17);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_16);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_15);
  exc_0_sysvq0asl = X60QexitExc_32;
  return result_5;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm slide_0_tes1d7yay1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_6, seq_0_I2o7qlg1_ans73xenm args_6){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_6;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_171 = (&(*(&result_6)).fld_1);
        {
          (*destX60Qh_171) = NIM_NIL;
          returnLabelX60Qh_172: ;}}
      returnLabelX60Qh_170: ;}}
  result_6.fld_0 = IL64(0);
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_22;
  {
    {
      if  ((!(IL64(0) < (*(&args_6)).len_0))) {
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
          X60Qx_22 = (&(*(&(*(&args_6)))).data_0[IL64(0)]);
          returnLabelX60Qh_180: ;}}
      returnLabelX60Qh_176: ;}}
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_24;
  {
    {
      if  (x_6) {
        arcInc_0_sysvq0asl((&(*x_6).r_00));}
      ;
      X60Qxc_24 = x_6;
      returnLabelX60Qh_183: ;}}
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_25;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* srcX60Qh_184 = (*X60Qx_22);
    {
      if  (srcX60Qh_184) {
        arcInc_0_sysvq0asl((&(*srcX60Qh_184).r_00));}
      ;
      X60Qxc_25 = srcX60Qh_184;
      returnLabelX60Qh_186: ;}}
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = starQ_0_opeox9hqg(X60Qxc_24, X60Qxc_25);
  if  (X60QcanRaise_0.fld_0) {
    result_6.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_33 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_189 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_189) {
              NB8 X60QxX60Qh_190 = arcDec_0_sysvq0asl((&(*destX60Qh_189).r_00));
              if  (X60QxX60Qh_190) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_189).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_189);}
              ;}
            ;
            returnLabelX60Qh_191: ;}}
        returnLabelX60Qh_188: ;}}
    exc_0_sysvq0asl = X60QexitExc_33;
    return result_6;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_24 = (&result_6.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_192 = (*X60Qlhs_24);
    {
      if  (destX60Qh_192) {
        NB8 X60QxX60Qh_193 = arcDec_0_sysvq0asl((&(*destX60Qh_192).r_00));
        if  (X60QxX60Qh_193) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_192).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_192);}
        ;}
      ;
      returnLabelX60Qh_194: ;}}
  (*X60Qlhs_24) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_195 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_195) = NIM_NIL;
      returnLabelX60Qh_196: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_34 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_199 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_199) {
            NB8 X60QxX60Qh_200 = arcDec_0_sysvq0asl((&(*destX60Qh_199).r_00));
            if  (X60QxX60Qh_200) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_199).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_199);}
            ;}
          ;
          returnLabelX60Qh_201: ;}}
      returnLabelX60Qh_198: ;}}
  exc_0_sysvq0asl = X60QexitExc_34;
  return result_6;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm kepler_0_tes1d7yay1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_7, seq_0_I2o7qlg1_ans73xenm args_7){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_7;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1((&result_7));
  result_7.fld_0 = IL64(0);
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_23 = getQ_8_I9q6vih1_ask5c81m5((&args_7), IL64(1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_24 = sin_0_funtz6gny(x_7);
  if  (X60Qx_24.fld_0) {
    result_7.fld_0 = X60Qx_24.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_35 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_24);
    exc_0_sysvq0asl = X60QexitExc_35;
    return result_7;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_25 = X60Qx_24.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1((&X60Qx_24.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_26 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1((*X60Qx_23));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_25 = starQ_0_opeox9hqg(X60Qxc_26, X60Qtmp_25);
  if  (X60Qx_25.fld_0) {
    result_7.fld_0 = X60Qx_25.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_36 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_25);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_24);
    exc_0_sysvq0asl = X60QexitExc_36;
    return result_7;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_26 = X60Qx_25.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1((&X60Qx_25.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_27 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(x_7);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_26 = minusQ_0_opeox9hqg(X60Qxc_27, X60Qtmp_26);
  if  (X60Qx_26.fld_0) {
    result_7.fld_0 = X60Qx_26.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_37 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_26);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_25);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_24);
    exc_0_sysvq0asl = X60QexitExc_37;
    return result_7;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_27 = getQ_8_I9q6vih1_ask5c81m5((&args_7), IL64(0));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_27 = X60Qx_26.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1((&X60Qx_26.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_28 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1((*X60Qx_27));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = minusQ_0_opeox9hqg(X60Qtmp_27, X60Qxc_28);
  if  (X60QcanRaise_0.fld_0) {
    result_7.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_38 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60QcanRaise_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_26);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_25);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_24);
    exc_0_sysvq0asl = X60QexitExc_38;
    return result_7;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_28 = (&result_7.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1((*X60Qlhs_28));
  (*X60Qlhs_28) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_39 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60QcanRaise_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_26);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_25);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_24);
  exc_0_sysvq0asl = X60QexitExc_39;
  return result_7;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm chain_0_tes1d7yay1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_8, seq_0_I2o7qlg1_ans73xenm args_8){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_8;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1((&result_8));
  result_8.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_28 = exp_0_funtz6gny(x_8);
  if  (X60Qx_28.fld_0) {
    result_8.fld_0 = X60Qx_28.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_40 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_28);
    exc_0_sysvq0asl = X60QexitExc_40;
    return result_8;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_29 = getQ_8_I9q6vih1_ask5c81m5((&args_8), IL64(0));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_29 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1((*X60Qx_29));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_30 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(x_8);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_30 = starQ_0_opeox9hqg(X60Qxc_29, X60Qxc_30);
  if  (X60Qx_30.fld_0) {
    result_8.fld_0 = X60Qx_30.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_41 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_28);
    exc_0_sysvq0asl = X60QexitExc_41;
    return result_8;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_29 = X60Qx_28.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1((&X60Qx_28.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_30 = X60Qx_30.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1((&X60Qx_30.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = minusQ_0_opeox9hqg(X60Qtmp_29, X60Qtmp_30);
  if  (X60QcanRaise_0.fld_0) {
    result_8.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_42 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60QcanRaise_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_28);
    exc_0_sysvq0asl = X60QexitExc_42;
    return result_8;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_31 = (&result_8.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1((*X60Qlhs_31));
  (*X60Qlhs_31) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_43 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60QcanRaise_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_30);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_28);
  exc_0_sysvq0asl = X60QexitExc_43;
  return result_8;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm ask_0_tes1d7yay1(string_0_sysvq0asl name_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_9, seq_0_I2o7qlg1_ans73xenm args_9){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_9;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1((&result_9));
  result_9.fld_0 = IL64(0);
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qx_31;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1((&X60Qx_31));
  NB8 X60Qtc_80 = nimStrAtLe_0_sysvq0asl(name_0, IL64(0), (NC8)'k');
  if  (X60Qtc_80) {
    NB8 X60Qtc_81 = nimStrAtLe_0_sysvq0asl(name_0, IL64(0), (NC8)'c');
    if  (X60Qtc_81) {
      if  (equalStrings_0_sysvq0asl(name_0, (string_0_sysvq0asl){
        .bytes_0 = 109304274576133ull, .more_0 = NIM_NIL}
      )) {
        goto X60Qsc_72;}
      else {
        if  (equalStrings_0_sysvq0asl(name_0, (string_0_sysvq0asl){
          .bytes_0 = 482872746500ull, .more_0 = NIM_NIL}
        )) {
          goto X60Qsc_74;}
        else {
          }
        ;}
      ;}
    else {
      if  (equalStrings_0_sysvq0asl(name_0, (string_0_sysvq0asl){
        .bytes_0 = 7310312400256657671ull, .more_0 = NIM_NIL}
      )) {
        goto X60Qsc_75;}
      else {
        if  (equalStrings_0_sysvq0asl(name_0, (string_0_sysvq0asl){
          .bytes_0 = 32199663761582854ull, .more_0 = NIM_NIL}
        )) {
          goto X60Qsc_79;}
        else {
          }
        ;}
      ;}
    ;}
  else {
    NB8 X60Qtc_82 = nimStrAtLe_0_sysvq0asl(name_0, IL64(0), (NC8)'p');
    if  (X60Qtc_82) {
      if  (equalStrings_0_sysvq0asl(name_0, (string_0_sysvq0asl){
        .bytes_0 = 435644099588ull, .more_0 = NIM_NIL}
      )) {
        goto X60Qsc_73;}
      else {
        if  (equalStrings_0_sysvq0asl(name_0, (string_0_sysvq0asl){
          .bytes_0 = 7813572049181438206ull, .more_0 = (&strlit_0_I1497867363294780339_tes1d7yay1)}
        )) {
          goto X60Qsc_76;}
        else {
          }
        ;}
      ;}
    else {
      if  (equalStrings_0_sysvq0asl(name_0, (string_0_sysvq0asl){
        .bytes_0 = 7163384716919664903ull, .more_0 = NIM_NIL}
      )) {
        goto X60Qsc_77;}
      else {
        if  (equalStrings_0_sysvq0asl(name_0, (string_0_sysvq0asl){
          .bytes_0 = 111481939849989ull, .more_0 = NIM_NIL}
        )) {
          goto X60Qsc_78;}
        else {
          }
        ;}
      ;}
    ;}
  ;
  goto X60Qsc_84;
  X60Qsc_72: ;
  {
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_32 = cubic_0_tes1d7yay1(x_9, args_9);
    if  (X60Qx_32.fld_0) {
      result_9.fld_0 = X60Qx_32.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_44 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_32);
      eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_31);
      exc_0_sysvq0asl = X60QexitExc_44;
      return result_9;}
    ;
    X60Qx_31 = X60Qx_32.fld_1;
    eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1((&X60Qx_32.fld_1));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_32);}
  goto X60Qsc_83;
  X60Qsc_73: ;
  {
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_33 = line_0_tes1d7yay1(x_9, args_9);
    if  (X60Qx_33.fld_0) {
      result_9.fld_0 = X60Qx_33.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_45 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_33);
      eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_31);
      exc_0_sysvq0asl = X60QexitExc_45;
      return result_9;}
    ;
    X60Qx_31 = X60Qx_33.fld_1;
    eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1((&X60Qx_33.fld_1));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_33);}
  goto X60Qsc_83;
  X60Qsc_74: ;
  {
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_34 = bump_0_tes1d7yay1(x_9, args_9);
    if  (X60Qx_34.fld_0) {
      result_9.fld_0 = X60Qx_34.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_46 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_34);
      eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_31);
      exc_0_sysvq0asl = X60QexitExc_46;
      return result_9;}
    ;
    X60Qx_31 = X60Qx_34.fld_1;
    eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1((&X60Qx_34.fld_1));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_34);}
  goto X60Qsc_83;
  X60Qsc_75: ;
  {
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_35 = inverse_0_tes1d7yay1(x_9, args_9);
    if  (X60Qx_35.fld_0) {
      result_9.fld_0 = X60Qx_35.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_47 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_35);
      eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_31);
      exc_0_sysvq0asl = X60QexitExc_47;
      return result_9;}
    ;
    X60Qx_31 = X60Qx_35.fld_1;
    eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1((&X60Qx_35.fld_1));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_35);}
  goto X60Qsc_83;
  X60Qsc_76: ;
  {
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_36 = parabola_0_tes1d7yay1(x_9, args_9);
    if  (X60Qx_36.fld_0) {
      result_9.fld_0 = X60Qx_36.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_48 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_36);
      eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_31);
      exc_0_sysvq0asl = X60QexitExc_48;
      return result_9;}
    ;
    X60Qx_31 = X60Qx_36.fld_1;
    eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1((&X60Qx_36.fld_1));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_36);}
  goto X60Qsc_83;
  X60Qsc_77: ;
  {
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_37 = quartic_0_tes1d7yay1(x_9, args_9);
    if  (X60Qx_37.fld_0) {
      result_9.fld_0 = X60Qx_37.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_49 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_37);
      eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_31);
      exc_0_sysvq0asl = X60QexitExc_49;
      return result_9;}
    ;
    X60Qx_31 = X60Qx_37.fld_1;
    eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1((&X60Qx_37.fld_1));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_37);}
  goto X60Qsc_83;
  X60Qsc_78: ;
  {
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_38 = slide_0_tes1d7yay1(x_9, args_9);
    if  (X60Qx_38.fld_0) {
      result_9.fld_0 = X60Qx_38.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_50 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_38);
      eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_31);
      exc_0_sysvq0asl = X60QexitExc_50;
      return result_9;}
    ;
    X60Qx_31 = X60Qx_38.fld_1;
    eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1((&X60Qx_38.fld_1));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_38);}
  goto X60Qsc_83;
  X60Qsc_79: ;
  {
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_39 = kepler_0_tes1d7yay1(x_9, args_9);
    if  (X60Qx_39.fld_0) {
      result_9.fld_0 = X60Qx_39.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_51 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_39);
      eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_31);
      exc_0_sysvq0asl = X60QexitExc_51;
      return result_9;}
    ;
    X60Qx_31 = X60Qx_39.fld_1;
    eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1((&X60Qx_39.fld_1));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_39);}
  goto X60Qsc_83;
  X60Qsc_84: ;
  {
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_40 = chain_0_tes1d7yay1(x_9, args_9);
    if  (X60Qx_40.fld_0) {
      result_9.fld_0 = X60Qx_40.fld_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_52 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_40);
      eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_31);
      exc_0_sysvq0asl = X60QexitExc_52;
      return result_9;}
    ;
    X60Qx_31 = X60Qx_40.fld_1;
    eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1((&X60Qx_40.fld_1));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_40);}
  X60Qsc_83: ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_32 = (&result_9.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1((*X60Qlhs_32));
  (*X60Qlhs_32) = X60Qx_31;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_53 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  exc_0_sysvq0asl = X60QexitExc_53;
  return result_9;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm given_0_tes1d7yay1(RefCase_0_ref3e1grm1* c_0, string_0_sysvq0asl name_1, Backend_0_dis5o5k5u1 backend_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_10;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1((&result_10));
  result_10.fld_0 = IL64(0);
  NB8 X60Qx_41 = hasArg_0_ref3e1grm1((&(*c_0)), name_1);
  if  ((!X60Qx_41)) {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_42 = notGiven_0_elef3abwb1();
      if  (X60Qx_42.fld_0) {
        result_10.fld_0 = X60Qx_42.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_54 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_42);
        exc_0_sysvq0asl = X60QexitExc_54;
        return result_10;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_33 = X60Qx_42.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1((&X60Qx_42.fld_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(result_10);
      result_10 = (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
        .fld_0 = IL64(0), .fld_1 = X60Qtmp_33}
      ;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_55 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_42);
      exc_0_sysvq0asl = X60QexitExc_55;
      return result_10;}}
  ;
  NB8 ok_0 = NIM_TRUE;
  RefArray_0_ref3e1grm1 X60Qx_43 = arrayArg_0_ref3e1grm1((&(*c_0)), name_1);
  Values_0_val65rcmq1 X60Qx_44 = toValues_0_con0ljxz8((&X60Qx_43), (&ok_0));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = asarray_0_bachjlq201((&X60Qx_44), backend_0);
  if  (X60QcanRaise_0.fld_0) {
    result_10.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_56 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60QcanRaise_0);
    eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&X60Qx_44));
    eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_43));
    exc_0_sysvq0asl = X60QexitExc_56;
    return result_10;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_34 = (&result_10.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1((*X60Qlhs_34));
  (*X60Qlhs_34) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1((&X60QcanRaise_0.fld_1));
  if  ((!ok_0)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_57 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60QcanRaise_0);
  eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&X60Qx_44));
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_43));
  exc_0_sysvq0asl = X60QexitExc_57;
  return result_10;}
RefArray_0_ref3e1grm1 toRef_0_tes1d7yay1(Values_0_val65rcmq1* v_0){
  RefArray_0_ref3e1grm1 result_11;
  eQwasmovedQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&result_11));
  string_0_sysvq0asl X60Qx_45 = name_0_dtyez3dct1((*v_0).dtype_0);
  string_0_sysvq0asl X60Qtmp_35 = X60Qx_45;
  seq_0_Iotb7mc_alg6wab0a X60Qxc_31 = eQdup_1_Is27omc_alg6wab0a((*v_0).shape_0);
  seq_0_Izimvvd1_ans73xenm X60Qxc_32 = eQdup_1_Imfj8kj_ans73xenm((*v_0).f_0);
  seq_0_Iotb7mc_alg6wab0a X60Qxc_33 = eQdup_1_Is27omc_alg6wab0a((*v_0).i_0);
  seq_0_Ijmiee61_con0ljxz8 X60Qxc_34 = eQdup_1_Iwccgs4_con0ljxz8((*v_0).u_0);
  result_11 = (RefArray_0_ref3e1grm1){
    .dtype_0 = X60Qtmp_35, .shape_0 = X60Qxc_31, .f_0 = X60Qxc_32, .i_0 = X60Qxc_33, .u_0 = X60Qxc_34}
  ;
  return result_11;}
ErrorCode_0_sysvq0asl says_0_tes1d7yay1(Tally_0_tes1d7yay1* t_0, RefCase_0_ref3e1grm1* c_1, string_0_sysvq0asl name_2, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* got_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm X60Qx_46 = values_1_bachjlq201(got_0);
  if  (X60Qx_46.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_58 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes1d7yay1((&X60Qx_46));
    exc_0_sysvq0asl = X60QexitExc_58;
    return X60Qx_46.fld_0;}
  ;
  RefArray_0_ref3e1grm1 a_0 = toRef_0_tes1d7yay1((&X60Qx_46.fld_1));
  RefArray_0_ref3e1grm1 b_0 = answer_0_ref3e1grm1((&(*c_1)), name_2);
  {
    NB8 X60Qx_49 = eqQ_21_sysvq0asl(a_0.dtype_0, b_0.dtype_0);
    if  ((!X60Qx_49)) {
      {
        goto X60QL_48;}}
    ;
    {
      NB8 X60Qx_50 = eqQ_25_Iobtno91_con0ljxz8(a_0.shape_0, b_0.shape_0);
      if  (X60Qx_50) {
        {
          goto X60QL_47;}}
      ;}
    X60QL_48: ;
    string_0_sysvq0asl X60Qdc_1 = dollarQ_10_Ivupm3n_elef3abwb1(a_0.shape_0);
    string_0_sysvq0asl X60Qdc_2 = dollarQ_10_Ivupm3n_elef3abwb1(b_0.shape_0);
    NI64 X60Qx_51 = len_4_sysvq0asl((*c_1).function_0);
    NI64 X60Qx_52 = len_4_sysvq0asl((*c_1).label_0);
    NI64 X60Qx_53 = len_4_sysvq0asl(name_2);
    NI64 X60Qx_54 = len_4_sysvq0asl(a_0.dtype_0);
    NI64 X60Qx_55 = len_4_sysvq0asl(X60Qdc_1);
    NI64 X60Qx_56 = len_4_sysvq0asl(b_0.dtype_0);
    NI64 X60Qx_57 = len_4_sysvq0asl(X60Qdc_2);
    string_0_sysvq0asl X60Qdc_3 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(((NI64)(((NI64)(((NI64)(((NI64)(((NI64)(X60Qx_51 + X60Qx_52)) + X60Qx_53)) + X60Qx_54)) + X60Qx_55)) + X60Qx_56)) + X60Qx_57)) + IL64(24))));
    add_2_sysvq0asl((&X60Qdc_3), (string_0_sysvq0asl){
      .bytes_0 = 9097699891758342ull, .more_0 = NIM_NIL}
    );
    add_2_sysvq0asl((&X60Qdc_3), (*c_1).function_0);
    add_2_sysvq0asl((&X60Qdc_3), (string_0_sysvq0asl){
      .bytes_0 = 8193ull, .more_0 = NIM_NIL}
    );
    add_2_sysvq0asl((&X60Qdc_3), (*c_1).label_0);
    add_2_sysvq0asl((&X60Qdc_3), (string_0_sysvq0asl){
      .bytes_0 = 8193ull, .more_0 = NIM_NIL}
    );
    add_2_sysvq0asl((&X60Qdc_3), name_2);
    add_2_sysvq0asl((&X60Qdc_3), (string_0_sysvq0asl){
      .bytes_0 = 2112002ull, .more_0 = NIM_NIL}
    );
    add_2_sysvq0asl((&X60Qdc_3), a_0.dtype_0);
    add_2_sysvq0asl((&X60Qdc_3), (string_0_sysvq0asl){
      .bytes_0 = 8193ull, .more_0 = NIM_NIL}
    );
    add_2_sysvq0asl((&X60Qdc_3), X60Qdc_1);
    add_2_sysvq0asl((&X60Qdc_3), (string_0_sysvq0asl){
      .bytes_0 = 5989897929641438462ull, .more_0 = (&strlit_0_I2394820659054225124_tes1d7yay1)}
    );
    add_2_sysvq0asl((&X60Qdc_3), b_0.dtype_0);
    add_2_sysvq0asl((&X60Qdc_3), (string_0_sysvq0asl){
      .bytes_0 = 8193ull, .more_0 = NIM_NIL}
    );
    add_2_sysvq0asl((&X60Qdc_3), X60Qdc_2);
    write_0_syn1lfpjv(stdout_0_syn1lfpjv, X60Qdc_3);
    write_7_syn1lfpjv(stdout_0_syn1lfpjv, (NC8)'\012');
    if  ((!NIM_FALSE)) {
      {
        failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
          .bytes_0 = 0ull, .more_0 = NIM_NIL}
        );}}
    ;
    nimStrDestroy(X60Qdc_3);
    nimStrDestroy(X60Qdc_2);
    nimStrDestroy(X60Qdc_1);}
  X60QL_47: ;
  RefArg_0_ref3e1grm1 X60Qx_58 = arg_0_ref3e1grm1((&(*c_1)), (string_0_sysvq0asl){
    .bytes_0 = 26113ull, .more_0 = NIM_NIL}
  );
  string_0_sysvq0asl f_2 = X60Qx_58.str_0;
  nimStrWasMoved((&X60Qx_58.str_0));
  NB8 X60Qx_59;
  NB8 X60Qx_60 = eqQ_21_sysvq0asl(f_2, (string_0_sysvq0asl){
    .bytes_0 = 32199663761582854ull, .more_0 = NIM_NIL}
  );
  if  ((!X60Qx_60)) {
    {
      NB8 X60Qx_61 = eqQ_21_sysvq0asl(f_2, (string_0_sysvq0asl){
        .bytes_0 = 121398884852485ull, .more_0 = NIM_NIL}
      );
      X60Qx_59 = (!X60Qx_61);}}
  else {
    {
      X60Qx_59 = NIM_FALSE;}}
  ;
  NB8 exact_0 = X60Qx_59;
  NI64 wrong_0 = IL64(0);
  (*t_0).answers_0 = ((NI64)((*t_0).answers_0 + IL64(1)));
  NI64 X60Qx_62 = len_3_I9o6asf_ans73xenm(a_0.f_0);
  NI64 X60Qx_63 = len_3_I12oavy1_alg6wab0a(a_0.i_0);
  (*t_0).items_0 = ((NI64)(((NI64)((*t_0).items_0 + X60Qx_62)) + X60Qx_63));
  NI64 X60Qx_64 = len_3_I9o6asf_ans73xenm(a_0.f_0);
  {
    NI64 X60Qlf_0 = IL64(0);
    NI64 X60Qii_0 = X60Qlf_0;
    if  (X60Qii_0 < X60Qx_64) {
      while  (NIM_TRUE) {
        {
          {
            {
              NF64* X60Qii_2 = getQ_8_IcpmxdmX60Qbody_0_tes1d7yay1((&a_0.f_0), X60Qii_0);
              NF64* X60Qii_3 = getQ_8_Icpmxdm_ans73xenm((&b_0.f_0), X60Qii_0);
              NB8 X60Qii_4 = sameBits_0_ref3e1grm1((*X60Qii_2), (*X60Qii_3));
              if  (X60Qii_4) {
                {
                  goto X60Qii_27;}}
              ;
              (*t_0).moved_0 = ((NI64)((*t_0).moved_0 + IL64(1)));
              NF64* X60Qii_5 = getQ_8_IcpmxdmX60Qbody_0_tes1d7yay1((&a_0.f_0), X60Qii_0);
              NF64* X60Qii_6 = getQ_8_Icpmxdm_ans73xenm((&b_0.f_0), X60Qii_0);
              NF64 X60Qii_7 = abs_1_sysvq0asl(((NF64)((*X60Qii_5) - (*X60Qii_6))));
              NF64* X60Qii_8 = getQ_8_Icpmxdm_ans73xenm((&b_0.f_0), X60Qii_0);
              NF64 X60Qii_9 = abs_1_sysvq0asl((*X60Qii_8));
              NF64 X60Qii_10 = ((NF64)(X60Qii_7 / X60Qii_9));
              NB8 X60Qii_11;
              {
                NB8 X60Qii_12 = eqQ_21_sysvq0asl((*c_1).function_0, (string_0_sysvq0asl){
                  .bytes_0 = 8029727251927492350ull, .more_0 = (&strlit_0_I928380427018336494_tes1d7yay1)}
                );
                if  (X60Qii_12) {
                  {
                    goto X60Qii_14;}}
                ;
                {
                  NB8 X60Qii_13 = eqQ_21_sysvq0asl((*c_1).function_0, (string_0_sysvq0asl){
                    .bytes_0 = 7955975310471161598ull, .more_0 = (&strlit_0_I14988917423077453486_tes1d7yay1)}
                  );
                  if  ((!X60Qii_13)) {
                    {
                      goto X60Qii_16;}}
                  ;}
                X60Qii_14: ;
                NB8 X60Qii_15 = eqQ_21_sysvq0asl(name_2, (string_0_sysvq0asl){
                  .bytes_0 = 30721ull, .more_0 = NIM_NIL}
                );
                X60Qii_11 = X60Qii_15;}
              goto X60Qii_19;
              X60Qii_16: ;
              {
                X60Qt_0_IAarraySstringX2e0X2esysvq0aslS3_oswd7dmm X60QconstRefTemp_0 = (X60Qt_0_IAarraySstringX2e0X2esysvq0aslS3_oswd7dmm){
                  .a = {
                    (string_0_sysvq0asl){
                      .bytes_0 = 499934129156ull, .more_0 = NIM_NIL}
                    , (string_0_sysvq0asl){
                      .bytes_0 = 28548151084936454ull, .more_0 = NIM_NIL}
                    , (string_0_sysvq0asl){
                      .bytes_0 = 127991760384517ull, .more_0 = NIM_NIL}}}
                ;
                openArray_0_Ig73pnk_alg6wab0a X60Qii_17 = toOpenArray_0_Ib2y0vy1_oswd7dmm((&X60QconstRefTemp_0));
                NB8 X60Qii_18 = contains_2_Iwfxzva_tes1d7yay1(X60Qii_17, name_2);
                X60Qii_11 = X60Qii_18;}
              X60Qii_19: ;
              NB8 X60Qii_20 = X60Qii_11;
              if  ((!X60Qii_20)) {
                goto X60Qii_25;}
              ;
              X60Qii_21: ;
              if  (exact_0) {
                goto X60Qii_25;}
              ;
              X60Qii_22: ;
              {
                if  ((*t_0).far_0 < X60Qii_10) {
                  {
                    (*t_0).far_0 = X60Qii_10;}}
                ;
                NF64 X60Qii_23;
                NB8 X60Qii_24 = eqQ_21_sysvq0asl((*c_1).function_0, (string_0_sysvq0asl){
                  .bytes_0 = 7955975310471161598ull, .more_0 = (&strlit_0_I14988917423077453486_tes1d7yay1)}
                );
                if  (X60Qii_24) {
                  {
                    X60Qii_23 = 0.0000001;}}
                else {
                  {
                    X60Qii_23 = 1e-14;}}
                ;
                if  (X60Qii_10 <= X60Qii_23) {
                  {
                    goto X60Qii_27;}}
                ;}
              goto X60Qii_26;
              X60Qii_25: ;
              {
                if  ((!exact_0)) {
                  {
                    goto X60Qii_27;}}
                ;}
              X60Qii_26: ;
              wrong_0 = ((NI64)(wrong_0 + IL64(1)));}
            X60Qii_27: ;}
          X60Qii_0 = ((NI64)(X60Qii_0 + IL64(1)));}
        if (!(X60Qii_0 < X60Qx_64)) break;}}
    ;
    X60Qii_1: ;}
  XC2QXB4Qlx_1: ;
  NI64 X60Qx_84 = len_3_I12oavy1_alg6wab0a(a_0.i_0);
  {
    NI64 X60Qlf_2 = IL64(0);
    NI64 X60Qii_28 = X60Qlf_2;
    if  (X60Qii_28 < X60Qx_84) {
      while  (NIM_TRUE) {
        {
          {
            {
              NI64* X60Qii_30 = getQ_8_Ii9b88kX60Qbody_0_tes1d7yay1((&a_0.i_0), X60Qii_28);
              NI64* X60Qii_31 = getQ_8_Ii9b88k_ans73xenm((&b_0.i_0), X60Qii_28);
              if  ((*X60Qii_30) == (*X60Qii_31)) {
                {
                  goto X60Qii_39;}}
              ;
              (*t_0).moved_0 = ((NI64)((*t_0).moved_0 + IL64(1)));
              NI64* X60Qii_32 = getQ_8_Ii9b88kX60Qbody_0_tes1d7yay1((&a_0.i_0), X60Qii_28);
              NI64* X60Qii_33 = getQ_8_Ii9b88k_ans73xenm((&b_0.i_0), X60Qii_28);
              NI64 X60Qii_34 = abs_0_Ibvf099_bufycwoyy1(((NI64)((NI64)((*X60Qii_32) - (*X60Qii_33)))));
              if  ((*t_0).asked_0 < X60Qii_34) {
                {
                  (*t_0).asked_0 = X60Qii_34;}}
              ;
              {
                if  (exact_0) {
                  {
                    goto X60Qii_37;}}
                ;
                if  (IL64(2) < X60Qii_34) {
                  {
                    goto X60Qii_37;}}
                ;
                {
                  NB8 X60Qii_35 = eqQ_21_sysvq0asl(name_2, (string_0_sysvq0asl){
                    .bytes_0 = 32498765033403142ull, .more_0 = NIM_NIL}
                  );
                  if  (X60Qii_35) {
                    {
                      goto X60Qii_37;}}
                  ;}
                {
                  NB8 X60Qii_36 = eqQ_21_sysvq0asl(name_2, (string_0_sysvq0asl){
                    .bytes_0 = 8319104414228247303ull, .more_0 = NIM_NIL}
                  );
                  if  ((!X60Qii_36)) {
                    {
                      goto X60Qii_38;}}
                  ;}
                X60Qii_37: ;
                wrong_0 = ((NI64)(wrong_0 + IL64(1)));}
              X60Qii_38: ;}
            X60Qii_39: ;}
          X60Qii_28 = ((NI64)(X60Qii_28 + IL64(1)));}
        if (!(X60Qii_28 < X60Qx_84)) break;}}
    ;
    X60Qii_29: ;}
  XC2QXB4Qlx_7: ;
  if  (IL64(0) < wrong_0) {
    {
      string_0_sysvq0asl X60Qdc_4 = dollarQ_6_Iubkifn_braz3ue8c(wrong_0);
      NI64 X60Qx_93 = len_4_sysvq0asl((*c_1).function_0);
      NI64 X60Qx_94 = len_4_sysvq0asl((*c_1).label_0);
      NI64 X60Qx_95 = len_4_sysvq0asl(name_2);
      NI64 X60Qx_96 = len_4_sysvq0asl(X60Qdc_4);
      string_0_sysvq0asl X60Qdc_5 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(((NI64)(((NI64)(X60Qx_93 + X60Qx_94)) + X60Qx_95)) + X60Qx_96)) + IL64(32))));
      add_2_sysvq0asl((&X60Qdc_5), (string_0_sysvq0asl){
        .bytes_0 = 9097699891758342ull, .more_0 = NIM_NIL}
      );
      add_2_sysvq0asl((&X60Qdc_5), (*c_1).function_0);
      add_2_sysvq0asl((&X60Qdc_5), (string_0_sysvq0asl){
        .bytes_0 = 8193ull, .more_0 = NIM_NIL}
      );
      add_2_sysvq0asl((&X60Qdc_5), (*c_1).label_0);
      add_2_sysvq0asl((&X60Qdc_5), (string_0_sysvq0asl){
        .bytes_0 = 8193ull, .more_0 = NIM_NIL}
      );
      add_2_sysvq0asl((&X60Qdc_5), name_2);
      add_2_sysvq0asl((&X60Qdc_5), (string_0_sysvq0asl){
        .bytes_0 = 2112002ull, .more_0 = NIM_NIL}
      );
      add_2_sysvq0asl((&X60Qdc_5), X60Qdc_4);
      add_2_sysvq0asl((&X60Qdc_5), (string_0_sysvq0asl){
        .bytes_0 = 2338332914047590654ull, .more_0 = (&strlit_0_I11943089290960669402_tes1d7yay1)}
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
      nimStrDestroy(X60Qdc_4);}}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_59 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  nimStrDestroy(f_2);
  eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_58));
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&b_0));
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&a_0));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes1d7yay1((&X60Qx_46));
  exc_0_sysvq0asl = X60QexitExc_59;
  return IL64(0);}
ErrorCode_0_sysvq0asl saysRest_0_tes1d7yay1(Tally_0_tes1d7yay1* t_1, RefCase_0_ref3e1grm1* c_2, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* success_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* status_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* nfev_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* nit_0){
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = says_0_tes1d7yay1(t_1, (&(*c_2)), (string_0_sysvq0asl){
    .bytes_0 = 8319104414228247303ull, .more_0 = NIM_NIL}
  , success_0);
  if  (X60QcanRaise_0) {
    return X60QcanRaise_0;}
  ;
  ErrorCode_0_sysvq0asl X60QcanRaise_1 = says_0_tes1d7yay1(t_1, (&(*c_2)), (string_0_sysvq0asl){
    .bytes_0 = 32498765033403142ull, .more_0 = NIM_NIL}
  , status_0);
  if  (X60QcanRaise_1) {
    return X60QcanRaise_1;}
  ;
  ErrorCode_0_sysvq0asl X60QcanRaise_2 = says_0_tes1d7yay1(t_1, (&(*c_2)), (string_0_sysvq0asl){
    .bytes_0 = 508507352580ull, .more_0 = NIM_NIL}
  , nfev_0);
  if  (X60QcanRaise_2) {
    return X60QcanRaise_2;}
  ;
  ErrorCode_0_sysvq0asl X60QcanRaise_3 = says_0_tes1d7yay1(t_1, (&(*c_2)), (string_0_sysvq0asl){
    .bytes_0 = 1953066499ull, .more_0 = NIM_NIL}
  , nit_0);
  if  (X60QcanRaise_3) {
    return X60QcanRaise_3;}
  ;
  return IL64(0);}
ErrorCode_0_sysvq0asl saysBetween_0_tes1d7yay1(Tally_0_tes1d7yay1* t_2, RefCase_0_ref3e1grm1* c_3, X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm bracket_0, X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm f_0){
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = says_0_tes1d7yay1(t_2, (&(*c_3)), (string_0_sysvq0asl){
    .bytes_0 = 499934129156ull, .more_0 = NIM_NIL}
  , bracket_0.fld_0);
  if  (X60QcanRaise_0) {
    return X60QcanRaise_0;}
  ;
  ErrorCode_0_sysvq0asl X60QcanRaise_1 = says_0_tes1d7yay1(t_2, (&(*c_3)), (string_0_sysvq0asl){
    .bytes_0 = 127991760384517ull, .more_0 = NIM_NIL}
  , bracket_0.fld_1);
  if  (X60QcanRaise_1) {
    return X60QcanRaise_1;}
  ;
  ErrorCode_0_sysvq0asl X60QcanRaise_2 = says_0_tes1d7yay1(t_2, (&(*c_3)), (string_0_sysvq0asl){
    .bytes_0 = 127983134991877ull, .more_0 = NIM_NIL}
  , f_0.fld_0);
  if  (X60QcanRaise_2) {
    return X60QcanRaise_2;}
  ;
  ErrorCode_0_sysvq0asl X60QcanRaise_3 = says_0_tes1d7yay1(t_2, (&(*c_3)), (string_0_sysvq0asl){
    .bytes_0 = 32765890656364038ull, .more_0 = NIM_NIL}
  , f_0.fld_1);
  if  (X60QcanRaise_3) {
    return X60QcanRaise_3;}
  ;
  return IL64(0);}
ErrorCode_0_sysvq0asl saysAround_0_tes1d7yay1(Tally_0_tes1d7yay1* t_3, RefCase_0_ref3e1grm1* c_4, X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_deceqey121 bracket_1, X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_deceqey121 f_1){
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = says_0_tes1d7yay1(t_3, (&(*c_4)), (string_0_sysvq0asl){
    .bytes_0 = 499934129156ull, .more_0 = NIM_NIL}
  , bracket_1.fld_0);
  if  (X60QcanRaise_0) {
    return X60QcanRaise_0;}
  ;
  ErrorCode_0_sysvq0asl X60QcanRaise_1 = says_0_tes1d7yay1(t_3, (&(*c_4)), (string_0_sysvq0asl){
    .bytes_0 = 28548151084936454ull, .more_0 = NIM_NIL}
  , bracket_1.fld_1);
  if  (X60QcanRaise_1) {
    return X60QcanRaise_1;}
  ;
  ErrorCode_0_sysvq0asl X60QcanRaise_2 = says_0_tes1d7yay1(t_3, (&(*c_4)), (string_0_sysvq0asl){
    .bytes_0 = 127991760384517ull, .more_0 = NIM_NIL}
  , bracket_1.fld_2);
  if  (X60QcanRaise_2) {
    return X60QcanRaise_2;}
  ;
  ErrorCode_0_sysvq0asl X60QcanRaise_3 = says_0_tes1d7yay1(t_3, (&(*c_4)), (string_0_sysvq0asl){
    .bytes_0 = 127983134991877ull, .more_0 = NIM_NIL}
  , f_1.fld_0);
  if  (X60QcanRaise_3) {
    return X60QcanRaise_3;}
  ;
  ErrorCode_0_sysvq0asl X60QcanRaise_4 = says_0_tes1d7yay1(t_3, (&(*c_4)), (string_0_sysvq0asl){
    .bytes_0 = 7308326677741659655ull, .more_0 = NIM_NIL}
  , f_1.fld_1);
  if  (X60QcanRaise_4) {
    return X60QcanRaise_4;}
  ;
  ErrorCode_0_sysvq0asl X60QcanRaise_5 = says_0_tes1d7yay1(t_3, (&(*c_4)), (string_0_sysvq0asl){
    .bytes_0 = 32765890656364038ull, .more_0 = NIM_NIL}
  , f_1.fld_2);
  if  (X60QcanRaise_5) {
    return X60QcanRaise_5;}
  ;
  return IL64(0);}
NF64 number_0_tes1d7yay1(RefCase_0_ref3e1grm1* c_5, string_0_sysvq0asl name_3, NF64 other_0){
  NF64 result_16;
  NF64 X60Qx_97;
  NB8 X60Qx_98 = hasArg_0_ref3e1grm1((&(*c_5)), name_3);
  if  (X60Qx_98) {
    {
      RefArg_0_ref3e1grm1 X60Qx_99 = arg_0_ref3e1grm1((&(*c_5)), name_3);
      X60Qx_97 = X60Qx_99.floatValue_0;
      eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_99));}}
  else {
    {
      X60Qx_97 = other_0;}}
  ;
  result_16 = X60Qx_97;
  return result_16;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm f_0_tes1d7yay1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_17, seq_0_I2o7qlg1_ans73xenm args_12, X60Qt_0_IArefSX52ootX4fbjX2e0X2esysvq0asl_elef3abwb1* X60Qep_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_17;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_204 = (&(*(&result_17)).fld_1);
        {
          (*destX60Qh_204) = NIM_NIL;
          returnLabelX60Qh_205: ;}}
      returnLabelX60Qh_203: ;}}
  result_17.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = ask_0_tes1d7yay1((*((X60Qt_0_IArefSrunX60envX2e0X2etes1d7yay1_tes1d7yay1*)X60Qep_0)).d_00.nameX60Qf_0_tes1d7yay1, x_17, args_12);
  if  (X60QcanRaise_0.fld_0) {
    result_17.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_60 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_208 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_208) {
              NB8 X60QxX60Qh_209 = arcDec_0_sysvq0asl((&(*destX60Qh_208).r_00));
              if  (X60QxX60Qh_209) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_208).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_208);}
              ;}
            ;
            returnLabelX60Qh_210: ;}}
        returnLabelX60Qh_207: ;}}
    exc_0_sysvq0asl = X60QexitExc_60;
    return result_17;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_36 = (&result_17.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_211 = (*X60Qlhs_36);
    {
      if  (destX60Qh_211) {
        NB8 X60QxX60Qh_212 = arcDec_0_sysvq0asl((&(*destX60Qh_211).r_00));
        if  (X60QxX60Qh_212) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_211).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_211);}
        ;}
      ;
      returnLabelX60Qh_213: ;}}
  (*X60Qlhs_36) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_214 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_214) = NIM_NIL;
      returnLabelX60Qh_215: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_61 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_218 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_218) {
            NB8 X60QxX60Qh_219 = arcDec_0_sysvq0asl((&(*destX60Qh_218).r_00));
            if  (X60QxX60Qh_219) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_218).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_218);}
            ;}
          ;
          returnLabelX60Qh_220: ;}}
      returnLabelX60Qh_217: ;}}
  exc_0_sysvq0asl = X60QexitExc_61;
  return result_17;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22 watch_0_tes1d7yay1(Found_0_Ifz0qwr_elef3abwb1* r_0, X60Qt_0_IArefSX52ootX4fbjX2e0X2esysvq0asl_elef3abwb1* X60Qep_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22 result_19;
  result_19.fld_0 = IL64(0);
  (*((X60Qt_0_IArefSrunX60envX2e0X2etes1d7yay1_tes1d7yay1*)X60Qep_0)).d_00.seenX60Qf_1_tes1d7yay1 = ((NI64)((*((X60Qt_0_IArefSrunX60envX2e0X2etes1d7yay1_tes1d7yay1*)X60Qep_0)).d_00.seenX60Qf_1_tes1d7yay1 + IL64(1)));
  seq_0_Iotb7mc_alg6wab0a X60Qx_116 = shape_0_bachjlq201((*r_0).x_0);
  RefArray_0_ref3e1grm1 X60Qx_117 = answer_0_ref3e1grm1((&(*((X60Qt_0_IArefSrunX60envX2e0X2etes1d7yay1_tes1d7yay1*)X60Qep_0)).d_00.cX60Qf_2_tes1d7yay1), (string_0_sysvq0asl){
    .bytes_0 = 30721ull, .more_0 = NIM_NIL}
  );
  NB8 X60Qx_118 = eqQ_25_Iobtno91_con0ljxz8(X60Qx_116, X60Qx_117.shape_0);
  if  ((!X60Qx_118)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  result_19.fld_1 = ((*((X60Qt_0_IArefSrunX60envX2e0X2etes1d7yay1_tes1d7yay1*)X60Qep_0)).d_00.seenX60Qf_1_tes1d7yay1 == (*((X60Qt_0_IArefSrunX60envX2e0X2etes1d7yay1_tes1d7yay1*)X60Qep_0)).d_00.stopAfterX60Qf_3_tes1d7yay1);
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_62 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_117));
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_116);
  exc_0_sysvq0asl = X60QexitExc_62;
  return result_19;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22 watch_1_tes1d7yay1(Found_0_I3p263t_elef3abwb1* r_2, X60Qt_0_IArefSX52ootX4fbjX2e0X2esysvq0asl_elef3abwb1* X60Qep_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22 result_20;
  result_20.fld_0 = IL64(0);
  (*((X60Qt_0_IArefSrunX60envX2e0X2etes1d7yay1_tes1d7yay1*)X60Qep_0)).d_00.seenX60Qf_1_tes1d7yay1 = ((NI64)((*((X60Qt_0_IArefSrunX60envX2e0X2etes1d7yay1_tes1d7yay1*)X60Qep_0)).d_00.seenX60Qf_1_tes1d7yay1 + IL64(1)));
  result_20.fld_1 = ((*((X60Qt_0_IArefSrunX60envX2e0X2etes1d7yay1_tes1d7yay1*)X60Qep_0)).d_00.seenX60Qf_1_tes1d7yay1 == (*((X60Qt_0_IArefSrunX60envX2e0X2etes1d7yay1_tes1d7yay1*)X60Qep_0)).d_00.stopAfterX60Qf_3_tes1d7yay1);
  return result_20;}
ErrorCode_0_sysvq0asl run_0_tes1d7yay1(Tally_0_tes1d7yay1* t_4, RefCase_0_ref3e1grm1* c_6, Backend_0_dis5o5k5u1 backend_1){
  void* X60Qxc_35 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSrunX60envX2e0X2etes1d7yay1_tes1d7yay1));
  X60Qt_0_IArefSrunX60envX2e0X2etes1d7yay1_tes1d7yay1* X60Qtmp_37 = ((X60Qt_0_IArefSrunX60envX2e0X2etes1d7yay1_tes1d7yay1*)X60Qxc_35);
  if  (X60Qtmp_37 == NIM_NIL) {
    return IL64(8);}
  ;
  (*X60Qtmp_37) = (X60Qt_0_IArefSrunX60envX2e0X2etes1d7yay1_tes1d7yay1){
    .r_00 = IL64(0), .d_00 = (runX60Qenv_0_tes1d7yay1){
      (&runX60QenvX60Qvt_0_tes1d7yay1), .nameX60Qf_0_tes1d7yay1 = (string_0_sysvq0asl){
        .bytes_0 = ((NU64)0ull), .more_0 = NIM_NIL}
      , .seenX60Qf_1_tes1d7yay1 = ((NI64)IL64(0)), .cX60Qf_2_tes1d7yay1 = (RefCase_0_ref3e1grm1){
        .function_0 = (string_0_sysvq0asl){
          .bytes_0 = ((NU64)0ull), .more_0 = NIM_NIL}
        , .label_0 = (string_0_sysvq0asl){
          .bytes_0 = ((NU64)0ull), .more_0 = NIM_NIL}
        , .tol_0 = ((NI64)IL64(0)), .whole_0 = ((NI64)IL64(0)), .signal_0 = ((NI64)IL64(0)), .args_0 = (seq_0_I0tuylb_ans73xenm){
          .len_0 = ((NI64)IL64(0)), .data_0 = NIM_NIL}
        , .expected_0 = (RefArray_0_ref3e1grm1){
          .dtype_0 = (string_0_sysvq0asl){
            .bytes_0 = ((NU64)0ull), .more_0 = NIM_NIL}
          , .shape_0 = (seq_0_Iotb7mc_alg6wab0a){
            .len_0 = ((NI64)IL64(0)), .data_0 = NIM_NIL}
          , .f_0 = (seq_0_Izimvvd1_ans73xenm){
            .len_0 = ((NI64)IL64(0)), .data_0 = NIM_NIL}
          , .i_0 = (seq_0_Iotb7mc_alg6wab0a){
            .len_0 = ((NI64)IL64(0)), .data_0 = NIM_NIL}
          , .u_0 = (seq_0_Ijmiee61_con0ljxz8){
            .len_0 = ((NI64)IL64(0)), .data_0 = NIM_NIL}}
        , .answers_0 = (seq_0_I0tuylb_ans73xenm){
          .len_0 = ((NI64)IL64(0)), .data_0 = NIM_NIL}}
      , .stopAfterX60Qf_3_tes1d7yay1 = ((NI64)IL64(0))}}
  ;
  X60Qt_0_IArefSrunX60envX2e0X2etes1d7yay1_tes1d7yay1* X60Qel_0 = X60Qtmp_37;
  nimStrWasMoved((&(*X60Qel_0).d_00.nameX60Qf_0_tes1d7yay1));
  eQwasmovedQ_SX52efX43aseX2e0X2eref3e1grm1_0_ref3e1grm1((&(*X60Qel_0).d_00.cX60Qf_2_tes1d7yay1));
  RefCase_0_ref3e1grm1* X60Qlhs_38 = (&(*X60Qel_0).d_00.cX60Qf_2_tes1d7yay1);
  RefCase_0_ref3e1grm1 X60Qlhs_39 = (*X60Qel_0).d_00.cX60Qf_2_tes1d7yay1;
  RefCase_0_ref3e1grm1 X60Qxc_36 = eQdupQ_SX52efX43aseX2e0X2eref3e1grm1_0_ref3e1grm1((&(*c_6)));
  (*X60Qlhs_38) = X60Qxc_36;
  eQdestroyQ_SX52efX43aseX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qlhs_39));
  RefArg_0_ref3e1grm1 X60Qx_100 = arg_0_ref3e1grm1((&(*X60Qel_0).d_00.cX60Qf_2_tes1d7yay1), (string_0_sysvq0asl){
    .bytes_0 = 26113ull, .more_0 = NIM_NIL}
  );
  string_0_sysvq0asl* X60Qlhs_40 = (&(*X60Qel_0).d_00.nameX60Qf_0_tes1d7yay1);
  string_0_sysvq0asl X60Qlhs_41 = X60Qx_100.str_0;
  nimStrWasMoved((&X60Qx_100.str_0));
  nimStrDestroy((*X60Qlhs_40));
  (*X60Qlhs_40) = X60Qlhs_41;
  seq_0_I2o7qlg1_ans73xenm args_13 = newSeqUninit_0_I0qr8ziX60Qbody_0_tes1d7yay1(IL64(0));
  X60Qt_0_IAarraySstringX2e0X2esysvq0aslS2_dectcgkg81 X60QconstRefTemp_0 = (X60Qt_0_IAarraySstringX2e0X2esysvq0aslS2_dectcgkg81){
    .a = {
      (string_0_sysvq0asl){
        .bytes_0 = 207893979396ull, .more_0 = NIM_NIL}
      , (string_0_sysvq0asl){
        .bytes_0 = 212188946692ull, .more_0 = NIM_NIL}}}
  ;
  openArray_0_Ig73pnk_alg6wab0a X60Qx_101 = toOpenArray_0_I7o82nc_str7j0ifg((&X60QconstRefTemp_0));
  {
    NI64 X60Qii_40 = IL64(0);
    NI64 X60Qii_41 = len_6_Igv2wyu1_con0ljxz8(X60Qx_101);
    if  (X60Qii_40 < X60Qii_41) {
      while  (NIM_TRUE) {
        {
          string_0_sysvq0asl* X60Qii_42 = getQ_11_IggvztrX60Qbody_0_tes1d7yay1(X60Qx_101, X60Qii_40);
          {
            NB8 X60Qii_44 = hasArg_0_ref3e1grm1((&(*X60Qel_0).d_00.cX60Qf_2_tes1d7yay1), (*X60Qii_42));
            if  (X60Qii_44) {
              {
                X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_45 = given_0_tes1d7yay1((&(*X60Qel_0).d_00.cX60Qf_2_tes1d7yay1), (*X60Qii_42), backend_1);
                if  (X60Qii_45.fld_0) {
                  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_63 = exc_0_sysvq0asl;
                  exc_0_sysvq0asl = NIM_NIL;
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qii_45);
                  eQdestroy_1_Iqer3mv1_ans73xenm(args_13);
                  eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_100));
                  eQdestroyQ_ArefSrunX60envX2e0X2etes1d7yay1_0_tes1d7yay1(X60Qel_0);
                  exc_0_sysvq0asl = X60QexitExc_63;
                  return X60Qii_45.fld_0;}
                ;
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_42 = X60Qii_45.fld_1;
                eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1((&X60Qii_45.fld_1));
                add_0_I4rzua9_ask8eew22((&args_13), X60Qtmp_42);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qii_45);}}
            ;}
          X60Qii_40 = ((NI64)(X60Qii_40 + IL64(1)));}
        X60Qii_41 = len_6_Igv2wyu1_con0ljxz8(X60Qx_101);
        if (!(X60Qii_40 < X60Qii_41)) break;}}
    ;
    X60Qii_43: ;}
  XC2QXB4Qlx_1: ;
  NF64 X60Qx_104 = number_0_tes1d7yay1((&(*X60Qel_0).d_00.cX60Qf_2_tes1d7yay1), (string_0_sysvq0asl){
    .bytes_0 = 119225949714437ull, .more_0 = NIM_NIL}
  , NAN);
  NF64 X60Qx_105 = number_0_tes1d7yay1((&(*X60Qel_0).d_00.cX60Qf_2_tes1d7yay1), (string_0_sysvq0asl){
    .bytes_0 = 119225950828549ull, .more_0 = NIM_NIL}
  , NAN);
  NF64 X60Qx_106 = number_0_tes1d7yay1((&(*X60Qel_0).d_00.cX60Qf_2_tes1d7yay1), (string_0_sysvq0asl){
    .bytes_0 = 119225949709829ull, .more_0 = NIM_NIL}
  , NAN);
  NF64 X60Qx_107 = number_0_tes1d7yay1((&(*X60Qel_0).d_00.cX60Qf_2_tes1d7yay1), (string_0_sysvq0asl){
    .bytes_0 = 119225950823941ull, .more_0 = NIM_NIL}
  , NAN);
  Tolerances_0_elef3abwb1 near_0 = tolerances_0_elef3abwb1(X60Qx_104, X60Qx_105, X60Qx_106, X60Qx_107);
  NI64 X60Qx_108;
  NB8 X60Qx_109 = hasArg_0_ref3e1grm1((&(*X60Qel_0).d_00.cX60Qf_2_tes1d7yay1), (string_0_sysvq0asl){
    .bytes_0 = 8243122689311599879ull, .more_0 = NIM_NIL}
  );
  if  (X60Qx_109) {
    {
      RefArg_0_ref3e1grm1 X60Qx_110 = arg_0_ref3e1grm1((&(*X60Qel_0).d_00.cX60Qf_2_tes1d7yay1), (string_0_sysvq0asl){
        .bytes_0 = 8243122689311599879ull, .more_0 = NIM_NIL}
      );
      X60Qx_108 = X60Qx_110.intValue_0;
      eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_110));}}
  else {
    {
      X60Qx_108 = IL64(-1);}}
  ;
  NI64 steps_0 = X60Qx_108;
  NI64 X60Qx_111;
  NB8 X60Qx_112 = hasArg_0_ref3e1grm1((&(*X60Qel_0).d_00.cX60Qf_2_tes1d7yay1), (string_0_sysvq0asl){
    .bytes_0 = 8387463307186172926ull, .more_0 = (&strlit_0_I17753395076370899625_tes1d7yay1)}
  );
  if  (X60Qx_112) {
    {
      RefArg_0_ref3e1grm1 X60Qx_113 = arg_0_ref3e1grm1((&(*X60Qel_0).d_00.cX60Qf_2_tes1d7yay1), (string_0_sysvq0asl){
        .bytes_0 = 8387463307186172926ull, .more_0 = (&strlit_0_I17753395076370899625_tes1d7yay1)}
      );
      X60Qx_111 = X60Qx_113.intValue_0;
      eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_113));}}
  else {
    {
      X60Qx_111 = IL64(0);}}
  ;
  (*X60Qel_0).d_00.stopAfterX60Qf_3_tes1d7yay1 = X60Qx_111;
  (*X60Qel_0).d_00.seenX60Qf_1_tes1d7yay1 = IL64(0);
  string_0_sysvq0asl X60Qtc_85 = (*X60Qel_0).d_00.cX60Qf_2_tes1d7yay1.function_0;
  NB8 X60Qtc_89 = nimStrAtLe_0_sysvq0asl(X60Qtc_85, IL64(0), (NC8)'b');
  if  (X60Qtc_89) {
    if  (equalStrings_0_sysvq0asl(X60Qtc_85, (string_0_sysvq0asl){
      .bytes_0 = 8387227955628237566ull, .more_0 = (&strlit_0_I1980249438185987503_tes1d7yay1)}
    )) {
      goto X60Qsc_88;}
    else {
      }
    ;}
  else {
    if  (equalStrings_0_sysvq0asl(X60Qtc_85, (string_0_sysvq0asl){
      .bytes_0 = 8029727251927492350ull, .more_0 = (&strlit_0_I928380427018336494_tes1d7yay1)}
    )) {
      goto X60Qsc_86;}
    else {
      if  (equalStrings_0_sysvq0asl(X60Qtc_85, (string_0_sysvq0asl){
        .bytes_0 = 7955975310471161598ull, .more_0 = (&strlit_0_I14988917423077453486_tes1d7yay1)}
      )) {
        goto X60Qsc_87;}
      else {
        }
      ;}
    ;}
  ;
  goto X60Qsc_91;
  X60Qsc_86: ;
  {
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_114 = given_0_tes1d7yay1((&(*X60Qel_0).d_00.cX60Qf_2_tes1d7yay1), (string_0_sysvq0asl){
      .bytes_0 = 499934129156ull, .more_0 = NIM_NIL}
    , backend_1);
    if  (X60Qx_114.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_64 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_114);
      eQdestroy_1_Iqer3mv1_ans73xenm(args_13);
      eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_100));
      eQdestroyQ_ArefSrunX60envX2e0X2etes1d7yay1_0_tes1d7yay1(X60Qel_0);
      exc_0_sysvq0asl = X60QexitExc_64;
      return X60Qx_114.fld_0;}
    ;
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_115 = given_0_tes1d7yay1((&(*X60Qel_0).d_00.cX60Qf_2_tes1d7yay1), (string_0_sysvq0asl){
      .bytes_0 = 127991760384517ull, .more_0 = NIM_NIL}
    , backend_1);
    if  (X60Qx_115.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_65 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_115);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_114);
      eQdestroy_1_Iqer3mv1_ans73xenm(args_13);
      eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_100));
      eQdestroyQ_ArefSrunX60envX2e0X2etes1d7yay1_0_tes1d7yay1(X60Qel_0);
      exc_0_sysvq0asl = X60QexitExc_65;
      return X60Qx_115.fld_0;}
    ;
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_43 = X60Qx_114.fld_1;
    eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1((&X60Qx_114.fld_1));
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_44 = X60Qx_115.fld_1;
    eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1((&X60Qx_115.fld_1));
    X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm init_0 = (X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm){
      .fld_0 = X60Qtmp_43, .fld_1 = X60Qtmp_44}
    ;
    Found_0_Ifz0qwr_elef3abwb1 X60Qx_119;
    eQwasmovedQ_SX46oundX2e0X2eX49fz0qwr_0_elef3abwb1((&X60Qx_119));
    if  (IL64(0) < (*X60Qel_0).d_00.stopAfterX60Qf_3_tes1d7yay1) {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46oundX2e0X2eX49fz0qwr_elef3abwb1 X60Qx_120 = findRoot_1_elef3abwb1((X60Qt_0_IAclosureX54upleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZSseqX2e0X2eX492o7qlg1AR0SX52ootX4fbjX2e0X2esysvq0aslZAR0SR4ZAnimcallZAtrueZAtrueArefSX52ootX4fbjX2e0X2esysvq0asl_elef3abwb1){
          .fld_0 = f_0_tes1d7yay1, .fld_1 = ((X60Qt_0_IArefSX52ootX4fbjX2e0X2esysvq0asl_elef3abwb1*)X60Qel_0)}
        , init_0, args_13, (&near_0), steps_0, (X60Qt_0_IAclosureX54upleSX46oundX2e0X2eX49fz0qwrArefSX52ootX4fbjX2e0X2esysvq0aslZAboolZAnimcallZAtrueZAR72ArefSX52ootX4fbjX2e0X2esysvq0asl_elef3abwb1){
          .fld_0 = watch_0_tes1d7yay1, .fld_1 = ((X60Qt_0_IArefSX52ootX4fbjX2e0X2esysvq0asl_elef3abwb1*)X60Qel_0)}
        );
        if  (X60Qx_120.fld_0) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_66 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46oundX2e0X2eX49fz0qwr_0_tes1d7yay1((&X60Qx_120));
          eQdestroyQ_SX46oundX2e0X2eX49fz0qwr_0_elef3abwb1((&X60Qx_119));
          eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_tes1d7yay1(init_0);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_115);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_114);
          eQdestroy_1_Iqer3mv1_ans73xenm(args_13);
          eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_100));
          eQdestroyQ_ArefSrunX60envX2e0X2etes1d7yay1_0_tes1d7yay1(X60Qel_0);
          exc_0_sysvq0asl = X60QexitExc_66;
          return X60Qx_120.fld_0;}
        ;
        X60Qx_119 = X60Qx_120.fld_1;
        eQwasmovedQ_SX46oundX2e0X2eX49fz0qwr_0_elef3abwb1((&X60Qx_120.fld_1));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46oundX2e0X2eX49fz0qwr_0_tes1d7yay1((&X60Qx_120));}}
    else {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46oundX2e0X2eX49fz0qwr_elef3abwb1 X60Qx_121 = findRoot_0_elef3abwb1((X60Qt_0_IAclosureX54upleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZSseqX2e0X2eX492o7qlg1AR0SX52ootX4fbjX2e0X2esysvq0aslZAR0SR4ZAnimcallZAtrueZAtrueArefSX52ootX4fbjX2e0X2esysvq0asl_elef3abwb1){
          .fld_0 = f_0_tes1d7yay1, .fld_1 = ((X60Qt_0_IArefSX52ootX4fbjX2e0X2esysvq0asl_elef3abwb1*)X60Qel_0)}
        , init_0, args_13, (&near_0), steps_0);
        if  (X60Qx_121.fld_0) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_67 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46oundX2e0X2eX49fz0qwr_0_tes1d7yay1((&X60Qx_121));
          eQdestroyQ_SX46oundX2e0X2eX49fz0qwr_0_elef3abwb1((&X60Qx_119));
          eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_tes1d7yay1(init_0);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_115);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_114);
          eQdestroy_1_Iqer3mv1_ans73xenm(args_13);
          eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_100));
          eQdestroyQ_ArefSrunX60envX2e0X2etes1d7yay1_0_tes1d7yay1(X60Qel_0);
          exc_0_sysvq0asl = X60QexitExc_67;
          return X60Qx_121.fld_0;}
        ;
        X60Qx_119 = X60Qx_121.fld_1;
        eQwasmovedQ_SX46oundX2e0X2eX49fz0qwr_0_elef3abwb1((&X60Qx_121.fld_1));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46oundX2e0X2eX49fz0qwr_0_tes1d7yay1((&X60Qx_121));}}
    ;
    Found_0_Ifz0qwr_elef3abwb1 r_1 = X60Qx_119;
    eQwasmovedQ_SX46oundX2e0X2eX49fz0qwr_0_tes1d7yay1((&X60Qx_119));
    ErrorCode_0_sysvq0asl X60QcanRaise_0 = says_0_tes1d7yay1(t_4, (&(*X60Qel_0).d_00.cX60Qf_2_tes1d7yay1), (string_0_sysvq0asl){
      .bytes_0 = 30721ull, .more_0 = NIM_NIL}
    , r_1.x_0);
    if  (X60QcanRaise_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_68 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_SX46oundX2e0X2eX49fz0qwr_0_tes1d7yay1((&r_1));
      eQdestroyQ_SX46oundX2e0X2eX49fz0qwr_0_elef3abwb1((&X60Qx_119));
      eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_tes1d7yay1(init_0);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_115);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_114);
      eQdestroy_1_Iqer3mv1_ans73xenm(args_13);
      eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_100));
      eQdestroyQ_ArefSrunX60envX2e0X2etes1d7yay1_0_tes1d7yay1(X60Qel_0);
      exc_0_sysvq0asl = X60QexitExc_68;
      return X60QcanRaise_0;}
    ;
    ErrorCode_0_sysvq0asl X60QcanRaise_1 = says_0_tes1d7yay1(t_4, (&(*X60Qel_0).d_00.cX60Qf_2_tes1d7yay1), (string_0_sysvq0asl){
      .bytes_0 = 5793282ull, .more_0 = NIM_NIL}
    , r_1.fX_0);
    if  (X60QcanRaise_1) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_69 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_SX46oundX2e0X2eX49fz0qwr_0_tes1d7yay1((&r_1));
      eQdestroyQ_SX46oundX2e0X2eX49fz0qwr_0_elef3abwb1((&X60Qx_119));
      eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_tes1d7yay1(init_0);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_115);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_114);
      eQdestroy_1_Iqer3mv1_ans73xenm(args_13);
      eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_100));
      eQdestroyQ_ArefSrunX60envX2e0X2etes1d7yay1_0_tes1d7yay1(X60Qel_0);
      exc_0_sysvq0asl = X60QexitExc_69;
      return X60QcanRaise_1;}
    ;
    ErrorCode_0_sysvq0asl X60QcanRaise_2 = saysRest_0_tes1d7yay1(t_4, (&(*X60Qel_0).d_00.cX60Qf_2_tes1d7yay1), r_1.success_0, r_1.status_0, r_1.nfev_0, r_1.nit_0);
    if  (X60QcanRaise_2) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_70 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_SX46oundX2e0X2eX49fz0qwr_0_tes1d7yay1((&r_1));
      eQdestroyQ_SX46oundX2e0X2eX49fz0qwr_0_elef3abwb1((&X60Qx_119));
      eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_tes1d7yay1(init_0);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_115);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_114);
      eQdestroy_1_Iqer3mv1_ans73xenm(args_13);
      eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_100));
      eQdestroyQ_ArefSrunX60envX2e0X2etes1d7yay1_0_tes1d7yay1(X60Qel_0);
      exc_0_sysvq0asl = X60QexitExc_70;
      return X60QcanRaise_2;}
    ;
    ErrorCode_0_sysvq0asl X60QcanRaise_3 = saysBetween_0_tes1d7yay1(t_4, (&(*X60Qel_0).d_00.cX60Qf_2_tes1d7yay1), r_1.bracket_0, r_1.fBracket_0);
    if  (X60QcanRaise_3) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_71 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_SX46oundX2e0X2eX49fz0qwr_0_tes1d7yay1((&r_1));
      eQdestroyQ_SX46oundX2e0X2eX49fz0qwr_0_elef3abwb1((&X60Qx_119));
      eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_tes1d7yay1(init_0);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_115);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_114);
      eQdestroy_1_Iqer3mv1_ans73xenm(args_13);
      eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_100));
      eQdestroyQ_ArefSrunX60envX2e0X2etes1d7yay1_0_tes1d7yay1(X60Qel_0);
      exc_0_sysvq0asl = X60QexitExc_71;
      return X60QcanRaise_3;}
    ;
    eQdestroyQ_SX46oundX2e0X2eX49fz0qwr_0_tes1d7yay1((&r_1));
    eQdestroyQ_SX46oundX2e0X2eX49fz0qwr_0_elef3abwb1((&X60Qx_119));
    eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_tes1d7yay1(init_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_115);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_114);}
  goto X60Qsc_90;
  X60Qsc_87: ;
  {
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_122 = given_0_tes1d7yay1((&(*X60Qel_0).d_00.cX60Qf_2_tes1d7yay1), (string_0_sysvq0asl){
      .bytes_0 = 499934129156ull, .more_0 = NIM_NIL}
    , backend_1);
    if  (X60Qx_122.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_72 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_122);
      eQdestroy_1_Iqer3mv1_ans73xenm(args_13);
      eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_100));
      eQdestroyQ_ArefSrunX60envX2e0X2etes1d7yay1_0_tes1d7yay1(X60Qel_0);
      exc_0_sysvq0asl = X60QexitExc_72;
      return X60Qx_122.fld_0;}
    ;
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_123 = given_0_tes1d7yay1((&(*X60Qel_0).d_00.cX60Qf_2_tes1d7yay1), (string_0_sysvq0asl){
      .bytes_0 = 28548151084936454ull, .more_0 = NIM_NIL}
    , backend_1);
    if  (X60Qx_123.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_73 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_123);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_122);
      eQdestroy_1_Iqer3mv1_ans73xenm(args_13);
      eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_100));
      eQdestroyQ_ArefSrunX60envX2e0X2etes1d7yay1_0_tes1d7yay1(X60Qel_0);
      exc_0_sysvq0asl = X60QexitExc_73;
      return X60Qx_123.fld_0;}
    ;
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_124 = given_0_tes1d7yay1((&(*X60Qel_0).d_00.cX60Qf_2_tes1d7yay1), (string_0_sysvq0asl){
      .bytes_0 = 127991760384517ull, .more_0 = NIM_NIL}
    , backend_1);
    if  (X60Qx_124.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_74 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_124);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_123);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_122);
      eQdestroy_1_Iqer3mv1_ans73xenm(args_13);
      eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_100));
      eQdestroyQ_ArefSrunX60envX2e0X2etes1d7yay1_0_tes1d7yay1(X60Qel_0);
      exc_0_sysvq0asl = X60QexitExc_74;
      return X60Qx_124.fld_0;}
    ;
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_45 = X60Qx_122.fld_1;
    eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1((&X60Qx_122.fld_1));
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_46 = X60Qx_123.fld_1;
    eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1((&X60Qx_123.fld_1));
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_47 = X60Qx_124.fld_1;
    eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1((&X60Qx_124.fld_1));
    X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_deceqey121 init_1 = (X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_deceqey121){
      .fld_0 = X60Qtmp_45, .fld_1 = X60Qtmp_46, .fld_2 = X60Qtmp_47}
    ;
    NI64 X60Qx_125;
    if  (steps_0 < IL64(0)) {
      {
        X60Qx_125 = IL64(100);}}
    else {
      {
        X60Qx_125 = steps_0;}}
    ;
    NI64 most_0 = X60Qx_125;
    Found_0_I3p263t_elef3abwb1 X60Qx_126;
    eQwasmovedQ_SX46oundX2e0X2eX493p263t_0_elef3abwb1((&X60Qx_126));
    if  (IL64(0) < (*X60Qel_0).d_00.stopAfterX60Qf_3_tes1d7yay1) {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46oundX2e0X2eX493p263t_elef3abwb1 X60Qx_127 = findMinimum_1_elef3abwb1((X60Qt_0_IAclosureX54upleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZSseqX2e0X2eX492o7qlg1AR0SX52ootX4fbjX2e0X2esysvq0aslZAR0SR4ZAnimcallZAtrueZAtrueArefSX52ootX4fbjX2e0X2esysvq0asl_elef3abwb1){
          .fld_0 = f_0_tes1d7yay1, .fld_1 = ((X60Qt_0_IArefSX52ootX4fbjX2e0X2esysvq0asl_elef3abwb1*)X60Qel_0)}
        , init_1, args_13, (&near_0), most_0, (X60Qt_0_IAclosureX54upleSX46oundX2e0X2eX493p263tArefSX52ootX4fbjX2e0X2esysvq0aslZAboolZAnimcallZAtrueZAR72ArefSX52ootX4fbjX2e0X2esysvq0asl_elef3abwb1){
          .fld_0 = watch_1_tes1d7yay1, .fld_1 = ((X60Qt_0_IArefSX52ootX4fbjX2e0X2esysvq0asl_elef3abwb1*)X60Qel_0)}
        );
        if  (X60Qx_127.fld_0) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_75 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46oundX2e0X2eX493p263t_0_tes1d7yay1((&X60Qx_127));
          eQdestroyQ_SX46oundX2e0X2eX493p263t_0_elef3abwb1((&X60Qx_126));
          eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_0_tes1d7yay1(init_1);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_124);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_123);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_122);
          eQdestroy_1_Iqer3mv1_ans73xenm(args_13);
          eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_100));
          eQdestroyQ_ArefSrunX60envX2e0X2etes1d7yay1_0_tes1d7yay1(X60Qel_0);
          exc_0_sysvq0asl = X60QexitExc_75;
          return X60Qx_127.fld_0;}
        ;
        X60Qx_126 = X60Qx_127.fld_1;
        eQwasmovedQ_SX46oundX2e0X2eX493p263t_0_elef3abwb1((&X60Qx_127.fld_1));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46oundX2e0X2eX493p263t_0_tes1d7yay1((&X60Qx_127));}}
    else {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46oundX2e0X2eX493p263t_elef3abwb1 X60Qx_128 = findMinimum_0_elef3abwb1((X60Qt_0_IAclosureX54upleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZSseqX2e0X2eX492o7qlg1AR0SX52ootX4fbjX2e0X2esysvq0aslZAR0SR4ZAnimcallZAtrueZAtrueArefSX52ootX4fbjX2e0X2esysvq0asl_elef3abwb1){
          .fld_0 = f_0_tes1d7yay1, .fld_1 = ((X60Qt_0_IArefSX52ootX4fbjX2e0X2esysvq0asl_elef3abwb1*)X60Qel_0)}
        , init_1, args_13, (&near_0), most_0);
        if  (X60Qx_128.fld_0) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_76 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46oundX2e0X2eX493p263t_0_tes1d7yay1((&X60Qx_128));
          eQdestroyQ_SX46oundX2e0X2eX493p263t_0_elef3abwb1((&X60Qx_126));
          eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_0_tes1d7yay1(init_1);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_124);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_123);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_122);
          eQdestroy_1_Iqer3mv1_ans73xenm(args_13);
          eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_100));
          eQdestroyQ_ArefSrunX60envX2e0X2etes1d7yay1_0_tes1d7yay1(X60Qel_0);
          exc_0_sysvq0asl = X60QexitExc_76;
          return X60Qx_128.fld_0;}
        ;
        X60Qx_126 = X60Qx_128.fld_1;
        eQwasmovedQ_SX46oundX2e0X2eX493p263t_0_elef3abwb1((&X60Qx_128.fld_1));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46oundX2e0X2eX493p263t_0_tes1d7yay1((&X60Qx_128));}}
    ;
    Found_0_I3p263t_elef3abwb1 r_3 = X60Qx_126;
    eQwasmovedQ_SX46oundX2e0X2eX493p263t_0_tes1d7yay1((&X60Qx_126));
    ErrorCode_0_sysvq0asl X60QcanRaise_4 = says_0_tes1d7yay1(t_4, (&(*X60Qel_0).d_00.cX60Qf_2_tes1d7yay1), (string_0_sysvq0asl){
      .bytes_0 = 30721ull, .more_0 = NIM_NIL}
    , r_3.x_0);
    if  (X60QcanRaise_4) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_77 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_SX46oundX2e0X2eX493p263t_0_tes1d7yay1((&r_3));
      eQdestroyQ_SX46oundX2e0X2eX493p263t_0_elef3abwb1((&X60Qx_126));
      eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_0_tes1d7yay1(init_1);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_124);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_123);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_122);
      eQdestroy_1_Iqer3mv1_ans73xenm(args_13);
      eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_100));
      eQdestroyQ_ArefSrunX60envX2e0X2etes1d7yay1_0_tes1d7yay1(X60Qel_0);
      exc_0_sysvq0asl = X60QexitExc_77;
      return X60QcanRaise_4;}
    ;
    ErrorCode_0_sysvq0asl X60QcanRaise_5 = says_0_tes1d7yay1(t_4, (&(*X60Qel_0).d_00.cX60Qf_2_tes1d7yay1), (string_0_sysvq0asl){
      .bytes_0 = 5793282ull, .more_0 = NIM_NIL}
    , r_3.fX_0);
    if  (X60QcanRaise_5) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_78 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_SX46oundX2e0X2eX493p263t_0_tes1d7yay1((&r_3));
      eQdestroyQ_SX46oundX2e0X2eX493p263t_0_elef3abwb1((&X60Qx_126));
      eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_0_tes1d7yay1(init_1);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_124);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_123);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_122);
      eQdestroy_1_Iqer3mv1_ans73xenm(args_13);
      eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_100));
      eQdestroyQ_ArefSrunX60envX2e0X2etes1d7yay1_0_tes1d7yay1(X60Qel_0);
      exc_0_sysvq0asl = X60QexitExc_78;
      return X60QcanRaise_5;}
    ;
    ErrorCode_0_sysvq0asl X60QcanRaise_6 = saysRest_0_tes1d7yay1(t_4, (&(*X60Qel_0).d_00.cX60Qf_2_tes1d7yay1), r_3.success_0, r_3.status_0, r_3.nfev_0, r_3.nit_0);
    if  (X60QcanRaise_6) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_79 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_SX46oundX2e0X2eX493p263t_0_tes1d7yay1((&r_3));
      eQdestroyQ_SX46oundX2e0X2eX493p263t_0_elef3abwb1((&X60Qx_126));
      eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_0_tes1d7yay1(init_1);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_124);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_123);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_122);
      eQdestroy_1_Iqer3mv1_ans73xenm(args_13);
      eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_100));
      eQdestroyQ_ArefSrunX60envX2e0X2etes1d7yay1_0_tes1d7yay1(X60Qel_0);
      exc_0_sysvq0asl = X60QexitExc_79;
      return X60QcanRaise_6;}
    ;
    ErrorCode_0_sysvq0asl X60QcanRaise_7 = saysAround_0_tes1d7yay1(t_4, (&(*X60Qel_0).d_00.cX60Qf_2_tes1d7yay1), r_3.bracket_0, r_3.fBracket_0);
    if  (X60QcanRaise_7) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_80 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_SX46oundX2e0X2eX493p263t_0_tes1d7yay1((&r_3));
      eQdestroyQ_SX46oundX2e0X2eX493p263t_0_elef3abwb1((&X60Qx_126));
      eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_0_tes1d7yay1(init_1);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_124);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_123);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_122);
      eQdestroy_1_Iqer3mv1_ans73xenm(args_13);
      eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_100));
      eQdestroyQ_ArefSrunX60envX2e0X2etes1d7yay1_0_tes1d7yay1(X60Qel_0);
      exc_0_sysvq0asl = X60QexitExc_80;
      return X60QcanRaise_7;}
    ;
    eQdestroyQ_SX46oundX2e0X2eX493p263t_0_tes1d7yay1((&r_3));
    eQdestroyQ_SX46oundX2e0X2eX493p263t_0_elef3abwb1((&X60Qx_126));
    eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_0_tes1d7yay1(init_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_124);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_123);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_122);}
  goto X60Qsc_90;
  X60Qsc_88: ;
  {
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_129 = given_0_tes1d7yay1((&(*X60Qel_0).d_00.cX60Qf_2_tes1d7yay1), (string_0_sysvq0asl){
      .bytes_0 = 812414979ull, .more_0 = NIM_NIL}
    , backend_1);
    if  (X60Qx_129.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_81 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_129);
      eQdestroy_1_Iqer3mv1_ans73xenm(args_13);
      eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_100));
      eQdestroyQ_ArefSrunX60envX2e0X2etes1d7yay1_0_tes1d7yay1(X60Qel_0);
      exc_0_sysvq0asl = X60QexitExc_81;
      return X60Qx_129.fld_0;}
    ;
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_130 = given_0_tes1d7yay1((&(*X60Qel_0).d_00.cX60Qf_2_tes1d7yay1), (string_0_sysvq0asl){
      .bytes_0 = 812808195ull, .more_0 = NIM_NIL}
    , backend_1);
    if  (X60Qx_130.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_82 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_130);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_129);
      eQdestroy_1_Iqer3mv1_ans73xenm(args_13);
      eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_100));
      eQdestroyQ_ArefSrunX60envX2e0X2etes1d7yay1_0_tes1d7yay1(X60Qel_0);
      exc_0_sysvq0asl = X60QexitExc_82;
      return X60Qx_130.fld_0;}
    ;
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_131 = given_0_tes1d7yay1((&(*X60Qel_0).d_00.cX60Qf_2_tes1d7yay1), (string_0_sysvq0asl){
      .bytes_0 = 474215184388ull, .more_0 = NIM_NIL}
    , backend_1);
    if  (X60Qx_131.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_83 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_131);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_130);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_129);
      eQdestroy_1_Iqer3mv1_ans73xenm(args_13);
      eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_100));
      eQdestroyQ_ArefSrunX60envX2e0X2etes1d7yay1_0_tes1d7yay1(X60Qel_0);
      exc_0_sysvq0asl = X60QexitExc_83;
      return X60Qx_131.fld_0;}
    ;
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_132 = given_0_tes1d7yay1((&(*X60Qel_0).d_00.cX60Qf_2_tes1d7yay1), (string_0_sysvq0asl){
      .bytes_0 = 517030639620ull, .more_0 = NIM_NIL}
    , backend_1);
    if  (X60Qx_132.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_84 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_132);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_131);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_130);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_129);
      eQdestroy_1_Iqer3mv1_ans73xenm(args_13);
      eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_100));
      eQdestroyQ_ArefSrunX60envX2e0X2etes1d7yay1_0_tes1d7yay1(X60Qel_0);
      exc_0_sysvq0asl = X60QexitExc_84;
      return X60Qx_132.fld_0;}
    ;
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_133 = given_0_tes1d7yay1((&(*X60Qel_0).d_00.cX60Qf_2_tes1d7yay1), (string_0_sysvq0asl){
      .bytes_0 = 32210693019231750ull, .more_0 = NIM_NIL}
    , backend_1);
    if  (X60Qx_133.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_85 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_133);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_132);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_131);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_130);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_129);
      eQdestroy_1_Iqer3mv1_ans73xenm(args_13);
      eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_100));
      eQdestroyQ_ArefSrunX60envX2e0X2etes1d7yay1_0_tes1d7yay1(X60Qel_0);
      exc_0_sysvq0asl = X60QexitExc_85;
      return X60Qx_133.fld_0;}
    ;
    NI64 X60Qx_134;
    if  (steps_0 < IL64(0)) {
      {
        X60Qx_134 = IL64(1000);}}
    else {
      {
        X60Qx_134 = steps_0;}}
    ;
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX42racketX2e0X2eX49vaitvd1_elef3abwb1 r_4 = bracketRoot_0_elef3abwb1((X60Qt_0_IAclosureX54upleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZSseqX2e0X2eX492o7qlg1AR0SX52ootX4fbjX2e0X2esysvq0aslZAR0SR4ZAnimcallZAtrueZAtrueArefSX52ootX4fbjX2e0X2esysvq0asl_elef3abwb1){
      .fld_0 = f_0_tes1d7yay1, .fld_1 = ((X60Qt_0_IArefSX52ootX4fbjX2e0X2esysvq0asl_elef3abwb1*)X60Qel_0)}
    , X60Qx_129.fld_1, X60Qx_130.fld_1, X60Qx_131.fld_1, X60Qx_132.fld_1, X60Qx_133.fld_1, args_13, X60Qx_134);
    if  (r_4.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_86 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX42racketX2e0X2eX49vaitvd1_0_tes1d7yay1((&r_4));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_133);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_132);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_131);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_130);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_129);
      eQdestroy_1_Iqer3mv1_ans73xenm(args_13);
      eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_100));
      eQdestroyQ_ArefSrunX60envX2e0X2etes1d7yay1_0_tes1d7yay1(X60Qel_0);
      exc_0_sysvq0asl = X60QexitExc_86;
      return r_4.fld_0;}
    ;
    ErrorCode_0_sysvq0asl X60QcanRaise_8 = saysRest_0_tes1d7yay1(t_4, (&(*X60Qel_0).d_00.cX60Qf_2_tes1d7yay1), r_4.fld_1.success_0, r_4.fld_1.status_0, r_4.fld_1.nfev_0, r_4.fld_1.nit_0);
    if  (X60QcanRaise_8) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_87 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX42racketX2e0X2eX49vaitvd1_0_tes1d7yay1((&r_4));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_133);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_132);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_131);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_130);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_129);
      eQdestroy_1_Iqer3mv1_ans73xenm(args_13);
      eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_100));
      eQdestroyQ_ArefSrunX60envX2e0X2etes1d7yay1_0_tes1d7yay1(X60Qel_0);
      exc_0_sysvq0asl = X60QexitExc_87;
      return X60QcanRaise_8;}
    ;
    ErrorCode_0_sysvq0asl X60QcanRaise_9 = saysBetween_0_tes1d7yay1(t_4, (&(*X60Qel_0).d_00.cX60Qf_2_tes1d7yay1), r_4.fld_1.bracket_0, r_4.fld_1.fBracket_0);
    if  (X60QcanRaise_9) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_88 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX42racketX2e0X2eX49vaitvd1_0_tes1d7yay1((&r_4));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_133);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_132);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_131);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_130);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_129);
      eQdestroy_1_Iqer3mv1_ans73xenm(args_13);
      eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_100));
      eQdestroyQ_ArefSrunX60envX2e0X2etes1d7yay1_0_tes1d7yay1(X60Qel_0);
      exc_0_sysvq0asl = X60QexitExc_88;
      return X60QcanRaise_9;}
    ;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX42racketX2e0X2eX49vaitvd1_0_tes1d7yay1((&r_4));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_133);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_132);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_131);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_130);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_129);}
  goto X60Qsc_90;
  X60Qsc_91: ;
  {
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_135 = given_0_tes1d7yay1((&(*X60Qel_0).d_00.cX60Qf_2_tes1d7yay1), (string_0_sysvq0asl){
      .bytes_0 = 812480515ull, .more_0 = NIM_NIL}
    , backend_1);
    if  (X60Qx_135.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_89 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_135);
      eQdestroy_1_Iqer3mv1_ans73xenm(args_13);
      eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_100));
      eQdestroyQ_ArefSrunX60envX2e0X2etes1d7yay1_0_tes1d7yay1(X60Qel_0);
      exc_0_sysvq0asl = X60QexitExc_89;
      return X60Qx_135.fld_0;}
    ;
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_136 = given_0_tes1d7yay1((&(*X60Qel_0).d_00.cX60Qf_2_tes1d7yay1), (string_0_sysvq0asl){
      .bytes_0 = 812414979ull, .more_0 = NIM_NIL}
    , backend_1);
    if  (X60Qx_136.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_90 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_136);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_135);
      eQdestroy_1_Iqer3mv1_ans73xenm(args_13);
      eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_100));
      eQdestroyQ_ArefSrunX60envX2e0X2etes1d7yay1_0_tes1d7yay1(X60Qel_0);
      exc_0_sysvq0asl = X60QexitExc_90;
      return X60Qx_136.fld_0;}
    ;
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_137 = given_0_tes1d7yay1((&(*X60Qel_0).d_00.cX60Qf_2_tes1d7yay1), (string_0_sysvq0asl){
      .bytes_0 = 812808195ull, .more_0 = NIM_NIL}
    , backend_1);
    if  (X60Qx_137.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_91 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_137);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_136);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_135);
      eQdestroy_1_Iqer3mv1_ans73xenm(args_13);
      eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_100));
      eQdestroyQ_ArefSrunX60envX2e0X2etes1d7yay1_0_tes1d7yay1(X60Qel_0);
      exc_0_sysvq0asl = X60QexitExc_91;
      return X60Qx_137.fld_0;}
    ;
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_138 = given_0_tes1d7yay1((&(*X60Qel_0).d_00.cX60Qf_2_tes1d7yay1), (string_0_sysvq0asl){
      .bytes_0 = 474215184388ull, .more_0 = NIM_NIL}
    , backend_1);
    if  (X60Qx_138.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_92 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_138);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_137);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_136);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_135);
      eQdestroy_1_Iqer3mv1_ans73xenm(args_13);
      eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_100));
      eQdestroyQ_ArefSrunX60envX2e0X2etes1d7yay1_0_tes1d7yay1(X60Qel_0);
      exc_0_sysvq0asl = X60QexitExc_92;
      return X60Qx_138.fld_0;}
    ;
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_139 = given_0_tes1d7yay1((&(*X60Qel_0).d_00.cX60Qf_2_tes1d7yay1), (string_0_sysvq0asl){
      .bytes_0 = 517030639620ull, .more_0 = NIM_NIL}
    , backend_1);
    if  (X60Qx_139.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_93 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_139);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_138);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_137);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_136);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_135);
      eQdestroy_1_Iqer3mv1_ans73xenm(args_13);
      eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_100));
      eQdestroyQ_ArefSrunX60envX2e0X2etes1d7yay1_0_tes1d7yay1(X60Qel_0);
      exc_0_sysvq0asl = X60QexitExc_93;
      return X60Qx_139.fld_0;}
    ;
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_140 = given_0_tes1d7yay1((&(*X60Qel_0).d_00.cX60Qf_2_tes1d7yay1), (string_0_sysvq0asl){
      .bytes_0 = 32210693019231750ull, .more_0 = NIM_NIL}
    , backend_1);
    if  (X60Qx_140.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_94 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_140);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_139);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_138);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_137);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_136);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_135);
      eQdestroy_1_Iqer3mv1_ans73xenm(args_13);
      eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_100));
      eQdestroyQ_ArefSrunX60envX2e0X2etes1d7yay1_0_tes1d7yay1(X60Qel_0);
      exc_0_sysvq0asl = X60QexitExc_94;
      return X60Qx_140.fld_0;}
    ;
    NI64 X60Qx_141;
    if  (steps_0 < IL64(0)) {
      {
        X60Qx_141 = IL64(1000);}}
    else {
      {
        X60Qx_141 = steps_0;}}
    ;
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX42racketX2e0X2eX49d0pavs1_elef3abwb1 r_5 = bracketMinimum_0_elef3abwb1((X60Qt_0_IAclosureX54upleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZSseqX2e0X2eX492o7qlg1AR0SX52ootX4fbjX2e0X2esysvq0aslZAR0SR4ZAnimcallZAtrueZAtrueArefSX52ootX4fbjX2e0X2esysvq0asl_elef3abwb1){
      .fld_0 = f_0_tes1d7yay1, .fld_1 = ((X60Qt_0_IArefSX52ootX4fbjX2e0X2esysvq0asl_elef3abwb1*)X60Qel_0)}
    , X60Qx_135.fld_1, X60Qx_136.fld_1, X60Qx_137.fld_1, X60Qx_138.fld_1, X60Qx_139.fld_1, X60Qx_140.fld_1, args_13, X60Qx_141);
    if  (r_5.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_95 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX42racketX2e0X2eX49d0pavs1_0_tes1d7yay1((&r_5));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_140);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_139);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_138);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_137);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_136);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_135);
      eQdestroy_1_Iqer3mv1_ans73xenm(args_13);
      eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_100));
      eQdestroyQ_ArefSrunX60envX2e0X2etes1d7yay1_0_tes1d7yay1(X60Qel_0);
      exc_0_sysvq0asl = X60QexitExc_95;
      return r_5.fld_0;}
    ;
    ErrorCode_0_sysvq0asl X60QcanRaise_10 = saysRest_0_tes1d7yay1(t_4, (&(*X60Qel_0).d_00.cX60Qf_2_tes1d7yay1), r_5.fld_1.success_0, r_5.fld_1.status_0, r_5.fld_1.nfev_0, r_5.fld_1.nit_0);
    if  (X60QcanRaise_10) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_96 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX42racketX2e0X2eX49d0pavs1_0_tes1d7yay1((&r_5));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_140);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_139);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_138);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_137);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_136);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_135);
      eQdestroy_1_Iqer3mv1_ans73xenm(args_13);
      eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_100));
      eQdestroyQ_ArefSrunX60envX2e0X2etes1d7yay1_0_tes1d7yay1(X60Qel_0);
      exc_0_sysvq0asl = X60QexitExc_96;
      return X60QcanRaise_10;}
    ;
    ErrorCode_0_sysvq0asl X60QcanRaise_11 = saysAround_0_tes1d7yay1(t_4, (&(*X60Qel_0).d_00.cX60Qf_2_tes1d7yay1), r_5.fld_1.bracket_0, r_5.fld_1.fBracket_0);
    if  (X60QcanRaise_11) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_97 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX42racketX2e0X2eX49d0pavs1_0_tes1d7yay1((&r_5));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_140);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_139);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_138);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_137);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_136);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_135);
      eQdestroy_1_Iqer3mv1_ans73xenm(args_13);
      eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_100));
      eQdestroyQ_ArefSrunX60envX2e0X2etes1d7yay1_0_tes1d7yay1(X60Qel_0);
      exc_0_sysvq0asl = X60QexitExc_97;
      return X60QcanRaise_11;}
    ;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX42racketX2e0X2eX49d0pavs1_0_tes1d7yay1((&r_5));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_140);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_139);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_138);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_137);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_136);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_135);}
  X60Qsc_90: ;
  if  ((!((*X60Qel_0).d_00.seenX60Qf_1_tes1d7yay1 == (*X60Qel_0).d_00.stopAfterX60Qf_3_tes1d7yay1))) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_98 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroy_1_Iqer3mv1_ans73xenm(args_13);
  eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_100));
  eQdestroyQ_ArefSrunX60envX2e0X2etes1d7yay1_0_tes1d7yay1(X60Qel_0);
  exc_0_sysvq0asl = X60QexitExc_98;
  return IL64(0);}
ErrorCode_0_sysvq0asl main_0_tes1d7yay1(void){
  RefFile_0_ref3e1grm1 file_0 = parseReference_0_ref3e1grm1(elementwiseCases_0_eley507q71);
  {
    NI64 X60Qx_147 = len_3_Ixq6taz_alg6wab0a(file_0.problems_0);
    if  ((!(X60Qx_147 == IL64(0)))) {
      {
        goto X60QL_146;}}
    ;
    {
      NI64 X60Qx_148 = len_3_Iiitoqm1_con0ljxz8(file_0.cases_0);
      if  ((!(X60Qx_148 == IL64(69)))) {
        {
          goto X60QL_146;}}
      ;}
    {
      NI64 X60Qx_149 = len_4_sysvq0asl(file_0.scipy_0);
      if  (IL64(0) < X60Qx_149) {
        {
          goto X60QL_145;}}
      ;}
    X60QL_146: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );}
  X60QL_145: ;
  NI64 every_0 = IL64(0);
  openArray_0_Is78vjs1_con0ljxz8 X60Qx_150 = toOpenArray_1_I95j6tz_con0ljxz8((&file_0.cases_0));
  {
    NI64 X60Qii_46 = IL64(0);
    NI64 X60Qii_47 = len_6_Ijtdt35_con0ljxz8(X60Qx_150);
    if  (X60Qii_46 < X60Qii_47) {
      while  (NIM_TRUE) {
        {
          RefCase_0_ref3e1grm1* X60Qii_48 = getQ_11_Iq4ir5q1X60Qbody_0_tes1d7yay1(X60Qx_150, X60Qii_46);
          {
            NI64 X60Qii_50 = len_3_Iopntv11_ans73xenm((*X60Qii_48).answers_0);
            every_0 = ((NI64)(every_0 + X60Qii_50));}
          X60Qii_46 = ((NI64)(X60Qii_46 + IL64(1)));}
        X60Qii_47 = len_6_Ijtdt35_con0ljxz8(X60Qx_150);
        if (!(X60Qii_46 < X60Qii_47)) break;}}
    ;
    X60Qii_49: ;}
  XC2QXB4Qlx_1: ;
  {
    Backend_0_dis5o5k5u1 X60Qii_51 = IL64(0);
    while  (NIM_TRUE) {
      {
        {
          NB8 X60Qii_53 = held_0_defnmf4di(IL64(10), X60Qii_51);
          if  ((!X60Qii_53)) {
            {
              goto X60Qii_59;}}
          ;
          NB8 X60Qii_54 = has_0_bachjlq201(X60Qii_51, IL64(1));
          if  ((!X60Qii_54)) {
            {
              goto X60Qii_59;}}
          ;
          Tally_0_tes1d7yay1 X60Qii_55 = (Tally_0_tes1d7yay1){
            .answers_0 = IL64(0), .items_0 = IL64(0), .moved_0 = IL64(0), .asked_0 = IL64(0), .far_0 = 0.0}
          ;
          openArray_0_Is78vjs1_con0ljxz8 X60Qii_56 = toOpenArray_1_I95j6tz_con0ljxz8((&file_0.cases_0));
          {
            NI64 X60Qii_60 = IL64(0);
            NI64 X60Qii_61 = len_6_Ijtdt35_con0ljxz8(X60Qii_56);
            if  (X60Qii_60 < X60Qii_61) {
              while  (NIM_TRUE) {
                {
                  RefCase_0_ref3e1grm1* X60Qii_62 = getQ_11_Iq4ir5q1X60Qbody_0_tes1d7yay1(X60Qii_56, X60Qii_60);
                  {
                    ErrorCode_0_sysvq0asl X60QcanRaise_0 = run_0_tes1d7yay1((&X60Qii_55), (&(*X60Qii_62)), X60Qii_51);
                    if  (X60QcanRaise_0) {
                      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_103 = exc_0_sysvq0asl;
                      exc_0_sysvq0asl = NIM_NIL;
                      eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
                      exc_0_sysvq0asl = X60QexitExc_103;
                      return X60QcanRaise_0;}
                    ;}
                  X60Qii_60 = ((NI64)(X60Qii_60 + IL64(1)));}
                X60Qii_61 = len_6_Ijtdt35_con0ljxz8(X60Qii_56);
                if (!(X60Qii_60 < X60Qii_61)) break;}}
            ;
            X60Qii_63: ;}
          X60Qii_58: ;
          if  ((!(X60Qii_55.answers_0 == every_0))) {
            {
              failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
                .bytes_0 = 0ull, .more_0 = NIM_NIL}
              );}}
          ;}
        X60Qii_59: ;}
      if  (X60Qii_51 == IL64(2)) {
        {
          goto X60Qii_52;}}
      ;
      X60Qii_51 = ((Backend_0_dis5o5k5u1)(X60Qii_51 + ((Backend_0_dis5o5k5u1)IL64(1))));}
    X60Qii_52: ;}
  XC2QXB4Qlx_3: ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm zero_0 = asarray_3_funtz6gny(0.0, IL64(0));
  if  (zero_0.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_104 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(zero_0);
    eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
    exc_0_sysvq0asl = X60QexitExc_104;
    return zero_0.fld_0;}
  ;
  NB8 failed_0 = NIM_FALSE;
  ErrorCode_0_sysvq0asl X60Qcode_6;
  {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_155 = notGiven_0_elef3abwb1();
      if  (X60Qx_155.fld_0) {
        X60Qcode_6 = X60Qx_155.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_105 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_155);
        exc_0_sysvq0asl = X60QexitExc_105;
        goto X60Qexlab_1;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_156 = notGiven_0_elef3abwb1();
      if  (X60Qx_156.fld_0) {
        X60Qcode_6 = X60Qx_156.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_106 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_156);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_155);
        exc_0_sysvq0asl = X60QexitExc_106;
        goto X60Qexlab_1;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_157 = notGiven_0_elef3abwb1();
      if  (X60Qx_157.fld_0) {
        X60Qcode_6 = X60Qx_157.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_107 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_157);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_156);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_155);
        exc_0_sysvq0asl = X60QexitExc_107;
        goto X60Qexlab_1;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_158 = asarray_3_funtz6gny(1.0, IL64(0));
      if  (X60Qx_158.fld_0) {
        X60Qcode_6 = X60Qx_158.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_108 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_158);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_157);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_156);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_155);
        exc_0_sysvq0asl = X60QexitExc_108;
        goto X60Qexlab_1;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_37 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(zero_0.fld_1);
      seq_0_I2o7qlg1_ans73xenm X60Qx_159 = atQ_0_Ivxdlj81_braz3ue8c((X60Qt_0_IAarrayArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZS1_braz3ue8c){
        .a = {
          X60Qxc_37}}
      );
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX42racketX2e0X2eX49vaitvd1_elef3abwb1 X60Qx_160 = bracketRoot_0_elef3abwb1((X60Qt_0_IAclosureX54upleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZSseqX2e0X2eX492o7qlg1AR0SX52ootX4fbjX2e0X2esysvq0aslZAR0SR4ZAnimcallZAtrueZAtrueArefSX52ootX4fbjX2e0X2esysvq0asl_elef3abwb1){
        .fld_0 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZSseqX2e0X2eX492o7qlg1AR0SX52ootX4fbjX2e0X2esysvq0aslZAR0SR4ZAnimcallZAtrueZAtrue_elef3abwb1)X60Qcthunk_4_tes1d7yay1), .fld_1 = NIM_NIL}
      , zero_0.fld_1, X60Qx_155.fld_1, X60Qx_156.fld_1, X60Qx_157.fld_1, X60Qx_158.fld_1, X60Qx_159, IL64(1000));
      if  (X60Qx_160.fld_0) {
        X60Qcode_6 = X60Qx_160.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_109 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX42racketX2e0X2eX49vaitvd1_0_tes1d7yay1((&X60Qx_160));
        eQdestroy_1_Iqer3mv1_ans73xenm(X60Qx_159);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_158);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_157);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_156);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_155);
        exc_0_sysvq0asl = X60QexitExc_109;
        goto X60Qexlab_1;}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX42racketX2e0X2eX49vaitvd1_0_tes1d7yay1((&X60Qx_160));
      eQdestroy_1_Iqer3mv1_ans73xenm(X60Qx_159);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_158);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_157);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_156);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qx_155);}}
  goto X60Qexend_2;
  X60Qexlab_1: ;
  {
    {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_6 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes1d7yay1(exc_0_sysvq0asl);
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes1d7yay1(exc_0_sysvq0asl);
      exc_0_sysvq0asl = NIM_NIL;
      if  ((!(X60Qerr_6 != NIM_NIL))) {
        goto XC2QXB4Qcl_9;}
      ;
      XC2QXB4Qcz_10: ;
      NB8 X60Qxc_38;
      Rtti_0_sysvq0asl* X60QvtableTemp_0;
      if  (((void*)X60Qerr_6) == NIM_NIL) {
        X60Qxc_38 = NIM_TRUE;}
      else {
        X60QvtableTemp_0 = (*X60Qerr_6).d_00.Q.vt_00;
        NB8 X60Qxc_39;
        if  (IL64(2) < (*X60QvtableTemp_0).dl_0) {
          X60Qxc_39 = ((*X60QvtableTemp_0).dy_0[IL64(2)] == 3844623395ull);}
        else {
          X60Qxc_39 = NIM_FALSE;}
        ;
        X60Qxc_38 = X60Qxc_39;}
      ;
      if  ((!X60Qxc_38)) {
        goto XC2QXB4Qcl_9;}
      ;
      XC2QXB4Qct_7: ;
      {
        failed_0 = NIM_TRUE;}
      goto XC2QXB4Qce_8;
      XC2QXB4Qcl_9: ;
      {
        eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes1d7yay1(exc_0_sysvq0asl);
        exc_0_sysvq0asl = X60Qerr_6;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_110 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(zero_0);
        eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
        exc_0_sysvq0asl = X60QexitExc_110;
        return X60Qcode_6;}
      XC2QXB4Qce_8: ;
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes1d7yay1(X60Qerr_6);}}
  X60Qexend_2: ;
  if  ((!failed_0)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  NB8 failed_1 = NIM_FALSE;
  ErrorCode_0_sysvq0asl X60Qcode_7;
  {
    {
      seq_0_I2o7qlg1_ans73xenm X60Qx_161 = newSeqUninit_0_I0qr8ziX60Qbody_0_elef3abwb1(IL64(0));
      Tolerances_0_elef3abwb1 X60Qx_162 = tolerances_0_elef3abwb1(NAN, NAN, NAN, NAN);
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46oundX2e0X2eX49fz0qwr_elef3abwb1 X60Qx_163 = findRoot_0_elef3abwb1((X60Qt_0_IAclosureX54upleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZSseqX2e0X2eX492o7qlg1AR0SX52ootX4fbjX2e0X2esysvq0aslZAR0SR4ZAnimcallZAtrueZAtrueArefSX52ootX4fbjX2e0X2esysvq0asl_elef3abwb1){
        .fld_0 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZSseqX2e0X2eX492o7qlg1AR0SX52ootX4fbjX2e0X2esysvq0aslZAR0SR4ZAnimcallZAtrueZAtrue_elef3abwb1)X60Qcthunk_5_tes1d7yay1), .fld_1 = NIM_NIL}
      , (X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm){
        .fld_0 = zero_0.fld_1, .fld_1 = zero_0.fld_1}
      , X60Qx_161, (&X60Qx_162), IL64(-1));
      if  (X60Qx_163.fld_0) {
        X60Qcode_7 = X60Qx_163.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_111 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46oundX2e0X2eX49fz0qwr_0_tes1d7yay1((&X60Qx_163));
        eQdestroy_1_Iqer3mv1_ans73xenm(X60Qx_161);
        exc_0_sysvq0asl = X60QexitExc_111;
        goto X60Qexlab_3;}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46oundX2e0X2eX49fz0qwr_0_tes1d7yay1((&X60Qx_163));
      eQdestroy_1_Iqer3mv1_ans73xenm(X60Qx_161);}}
  goto X60Qexend_4;
  X60Qexlab_3: ;
  {
    {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_7 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes1d7yay1(exc_0_sysvq0asl);
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes1d7yay1(exc_0_sysvq0asl);
      exc_0_sysvq0asl = NIM_NIL;
      if  ((!(X60Qerr_7 != NIM_NIL))) {
        goto XC2QXB4Qcl_13;}
      ;
      XC2QXB4Qcz_14: ;
      NB8 X60Qxc_40;
      Rtti_0_sysvq0asl* X60QvtableTemp_1;
      if  (((void*)X60Qerr_7) == NIM_NIL) {
        X60Qxc_40 = NIM_TRUE;}
      else {
        X60QvtableTemp_1 = (*X60Qerr_7).d_00.Q.vt_00;
        NB8 X60Qxc_41;
        if  (IL64(2) < (*X60QvtableTemp_1).dl_0) {
          X60Qxc_41 = ((*X60QvtableTemp_1).dy_0[IL64(2)] == 3844623395ull);}
        else {
          X60Qxc_41 = NIM_FALSE;}
        ;
        X60Qxc_40 = X60Qxc_41;}
      ;
      if  ((!X60Qxc_40)) {
        goto XC2QXB4Qcl_13;}
      ;
      XC2QXB4Qct_11: ;
      {
        failed_1 = NIM_TRUE;}
      goto XC2QXB4Qce_12;
      XC2QXB4Qcl_13: ;
      {
        eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes1d7yay1(exc_0_sysvq0asl);
        exc_0_sysvq0asl = X60Qerr_7;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_112 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(zero_0);
        eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
        exc_0_sysvq0asl = X60QexitExc_112;
        return X60Qcode_7;}
      XC2QXB4Qce_12: ;
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes1d7yay1(X60Qerr_7);}}
  X60Qexend_4: ;
  if  ((!failed_1)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  NB8 failed_2 = NIM_FALSE;
  ErrorCode_0_sysvq0asl X60Qcode_8;
  {
    {
      seq_0_I2o7qlg1_ans73xenm X60Qx_164 = newSeqUninit_0_I0qr8ziX60Qbody_0_elef3abwb1(IL64(0));
      Tolerances_0_elef3abwb1 X60Qx_165 = tolerances_0_elef3abwb1(NAN, NAN, NAN, NAN);
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46oundX2e0X2eX49fz0qwr_elef3abwb1 X60Qx_166 = findRoot_0_elef3abwb1((X60Qt_0_IAclosureX54upleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZSseqX2e0X2eX492o7qlg1AR0SX52ootX4fbjX2e0X2esysvq0aslZAR0SR4ZAnimcallZAtrueZAtrueArefSX52ootX4fbjX2e0X2esysvq0asl_elef3abwb1){
        .fld_0 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZSseqX2e0X2eX492o7qlg1AR0SX52ootX4fbjX2e0X2esysvq0aslZAR0SR4ZAnimcallZAtrueZAtrue_elef3abwb1)X60Qcthunk_6_tes1d7yay1), .fld_1 = NIM_NIL}
      , (X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm){
        .fld_0 = zero_0.fld_1, .fld_1 = zero_0.fld_1}
      , X60Qx_164, (&X60Qx_165), IL64(-1));
      if  (X60Qx_166.fld_0) {
        X60Qcode_8 = X60Qx_166.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_113 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46oundX2e0X2eX49fz0qwr_0_tes1d7yay1((&X60Qx_166));
        eQdestroy_1_Iqer3mv1_ans73xenm(X60Qx_164);
        exc_0_sysvq0asl = X60QexitExc_113;
        goto X60Qexlab_5;}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46oundX2e0X2eX49fz0qwr_0_tes1d7yay1((&X60Qx_166));
      eQdestroy_1_Iqer3mv1_ans73xenm(X60Qx_164);}}
  goto X60Qexend_6;
  X60Qexlab_5: ;
  {
    {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_8 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes1d7yay1(exc_0_sysvq0asl);
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes1d7yay1(exc_0_sysvq0asl);
      exc_0_sysvq0asl = NIM_NIL;
      if  ((!(X60Qerr_8 != NIM_NIL))) {
        goto XC2QXB4Qcl_17;}
      ;
      XC2QXB4Qcz_18: ;
      NB8 X60Qxc_42;
      Rtti_0_sysvq0asl* X60QvtableTemp_2;
      if  (((void*)X60Qerr_8) == NIM_NIL) {
        X60Qxc_42 = NIM_TRUE;}
      else {
        X60QvtableTemp_2 = (*X60Qerr_8).d_00.Q.vt_00;
        NB8 X60Qxc_43;
        if  (IL64(2) < (*X60QvtableTemp_2).dl_0) {
          X60Qxc_43 = ((*X60QvtableTemp_2).dy_0[IL64(2)] == 3844623395ull);}
        else {
          X60Qxc_43 = NIM_FALSE;}
        ;
        X60Qxc_42 = X60Qxc_43;}
      ;
      if  ((!X60Qxc_42)) {
        goto XC2QXB4Qcl_17;}
      ;
      XC2QXB4Qct_15: ;
      {
        failed_2 = NIM_TRUE;}
      goto XC2QXB4Qce_16;
      XC2QXB4Qcl_17: ;
      {
        eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes1d7yay1(exc_0_sysvq0asl);
        exc_0_sysvq0asl = X60Qerr_8;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_114 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(zero_0);
        eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
        exc_0_sysvq0asl = X60QexitExc_114;
        return X60Qcode_8;}
      XC2QXB4Qce_16: ;
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes1d7yay1(X60Qerr_8);}}
  X60Qexend_6: ;
  if  ((!failed_2)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_115 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(zero_0);
  eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
  exc_0_sysvq0asl = X60QexitExc_115;
  return IL64(0);}
static inline NF64* getQ_8_IcpmxdmX60Qbody_0_tes1d7yay1(seq_0_Izimvvd1_ans73xenm* sX60Qb_15, NI64 iX60Qb_6){
  NF64* result_40;
  result_40 = (&(*sX60Qb_15).data_0[iX60Qb_6]);
  return result_40;}
static inline NB8 contains_2_Iwfxzva_tes1d7yay1(openArray_0_Ig73pnk_alg6wab0a a_8, string_0_sysvq0asl elem_2){
  NB8 result_45;
  NI64 X60Qx_173;
  {
    {
      NI64 resultX60Qh_279;
      NI64 iX60Qh_280 = IL64(0);
      NI64 X60QxX60Qh_281;
      {
        {
          X60QxX60Qh_281 = a_8.len_0;
          returnLabelX60Qh_288: ;}}
      if  (iX60Qh_280 < X60QxX60Qh_281) {
        while  (NIM_TRUE) {
          {
            string_0_sysvq0asl* X60QxX60Qh_282;
            {
              {
                X60QxX60Qh_282 = (&a_8.a_0[iX60Qh_280]);
                returnLabelX60Qh_292: ;}}
            NB8 X60QxX60Qh_283 = eqQ_21_sysvq0asl((*X60QxX60Qh_282), elem_2);
            if  (X60QxX60Qh_283) {
              {
                X60Qx_173 = iX60Qh_280;
                goto returnLabelX60Qh_285;}}
            ;
            iX60Qh_280 = ((NI64)(iX60Qh_280 + IL64(1)));}
          {
            {
              X60QxX60Qh_281 = a_8.len_0;
              returnLabelX60Qh_295: ;}}
          if (!(iX60Qh_280 < X60QxX60Qh_281)) break;}}
      ;
      XC2QXB4QlxX60Qh_284: ;
      X60Qx_173 = IL64(-1);
      returnLabelX60Qh_285: ;}}
  result_45 = (IL64(0) <= X60Qx_173);
  return result_45;}
static inline NI64* getQ_8_Ii9b88kX60Qbody_0_tes1d7yay1(seq_0_Iotb7mc_alg6wab0a* sX60Qb_16, NI64 iX60Qb_7){
  NI64* result_46;
  result_46 = (&(*sX60Qb_16).data_0[iX60Qb_7]);
  return result_46;}
static inline seq_0_I2o7qlg1_ans73xenm newSeqUninit_0_I0qr8ziX60Qbody_0_tes1d7yay1(NI64 sizeX60Qb_1){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_I2o7qlg1_ans73xenm result_49;
  if  (sizeX60Qb_1 == IL64(0)) {
    result_49 = (seq_0_I2o7qlg1_ans73xenm){
      .len_0 = sizeX60Qb_1, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_0;
    {
      {
        NI64 X60QconstRefTempX60Qh_302;
        LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qb_1, sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*), &X60QconstRefTempX60Qh_302);
        memSize_0 = X60QconstRefTempX60Qh_302;
        if  (LENGC_OVF_) {
          goto XC2QXB4QctX60Qh_304;}
        ;
        XC2QXB4QczX60Qh_303: ;
        if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qb_1))) {
          goto XC2QXB4QceX60Qh_305;}
        ;
        XC2QXB4QctX60Qh_304: ;
        {
          memSize_0 = ((NI64)IL64(9223372036854775807));}
        XC2QXB4QceX60Qh_305: ;
        returnLabelX60Qh_306: ;}}
    void* X60Qx_175 = alloc_1_sysvq0asl(memSize_0);
    result_49 = (seq_0_I2o7qlg1_ans73xenm){
      .len_0 = sizeX60Qb_1, .data_0 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm**)X60Qx_175)}
    ;
    if  ((!(result_49.data_0 == NIM_NIL))) {
      string_0_sysvq0asl X60Qx_176 = (string_0_sysvq0asl){
        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
      ;}
    else {
      result_49.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_0);}
    ;}
  ;
  return result_49;}
static inline string_0_sysvq0asl* getQ_11_IggvztrX60Qbody_0_tes1d7yay1(openArray_0_Ig73pnk_alg6wab0a xX60Qb_32, NI64 idxX60Qb_2){
  string_0_sysvq0asl* result_82;
  result_82 = (&xX60Qb_32.a_0[idxX60Qb_2]);
  return result_82;}
static inline RefCase_0_ref3e1grm1* getQ_11_Iq4ir5q1X60Qbody_0_tes1d7yay1(openArray_0_Is78vjs1_con0ljxz8 xX60Qb_33, NI64 idxX60Qb_3){
  RefCase_0_ref3e1grm1* result_93;
  result_93 = (&xX60Qb_33.a_0[idxX60Qb_3]);
  return result_93;}
void eQdestroyQ_SX46oundX2e0X2eX49fz0qwr_0_tes1d7yay1(Found_0_Ifz0qwr_elef3abwb1* dest_0){
  {
    X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm destX60Qh_651 = (*dest_0).fBracket_0;
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_653 = destX60Qh_651.fld_0;
        {
          if  (destX60Qh_653) {
            NB8 X60QxX60Qh_654 = arcDec_0_sysvq0asl((&(*destX60Qh_653).r_00));
            if  (X60QxX60Qh_654) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_653).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_653);}
            ;}
          ;
          returnLabelX60Qh_655: ;}}
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_656 = destX60Qh_651.fld_1;
        {
          if  (destX60Qh_656) {
            NB8 X60QxX60Qh_657 = arcDec_0_sysvq0asl((&(*destX60Qh_656).r_00));
            if  (X60QxX60Qh_657) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_656).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_656);}
            ;}
          ;
          returnLabelX60Qh_658: ;}}
      returnLabelX60Qh_652: ;}}
  {
    X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm destX60Qh_659 = (*dest_0).bracket_0;
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_661 = destX60Qh_659.fld_0;
        {
          if  (destX60Qh_661) {
            NB8 X60QxX60Qh_662 = arcDec_0_sysvq0asl((&(*destX60Qh_661).r_00));
            if  (X60QxX60Qh_662) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_661).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_661);}
            ;}
          ;
          returnLabelX60Qh_663: ;}}
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_664 = destX60Qh_659.fld_1;
        {
          if  (destX60Qh_664) {
            NB8 X60QxX60Qh_665 = arcDec_0_sysvq0asl((&(*destX60Qh_664).r_00));
            if  (X60QxX60Qh_665) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_664).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_664);}
            ;}
          ;
          returnLabelX60Qh_666: ;}}
      returnLabelX60Qh_660: ;}}
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_667 = (*dest_0).nit_0;
    {
      if  (destX60Qh_667) {
        NB8 X60QxX60Qh_668 = arcDec_0_sysvq0asl((&(*destX60Qh_667).r_00));
        if  (X60QxX60Qh_668) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_667).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_667);}
        ;}
      ;
      returnLabelX60Qh_669: ;}}
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_670 = (*dest_0).nfev_0;
    {
      if  (destX60Qh_670) {
        NB8 X60QxX60Qh_671 = arcDec_0_sysvq0asl((&(*destX60Qh_670).r_00));
        if  (X60QxX60Qh_671) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_670).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_670);}
        ;}
      ;
      returnLabelX60Qh_672: ;}}
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_673 = (*dest_0).fX_0;
    {
      if  (destX60Qh_673) {
        NB8 X60QxX60Qh_674 = arcDec_0_sysvq0asl((&(*destX60Qh_673).r_00));
        if  (X60QxX60Qh_674) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_673).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_673);}
        ;}
      ;
      returnLabelX60Qh_675: ;}}
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_676 = (*dest_0).x_0;
    {
      if  (destX60Qh_676) {
        NB8 X60QxX60Qh_677 = arcDec_0_sysvq0asl((&(*destX60Qh_676).r_00));
        if  (X60QxX60Qh_677) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_676).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_676);}
        ;}
      ;
      returnLabelX60Qh_678: ;}}
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_679 = (*dest_0).status_0;
    {
      if  (destX60Qh_679) {
        NB8 X60QxX60Qh_680 = arcDec_0_sysvq0asl((&(*destX60Qh_679).r_00));
        if  (X60QxX60Qh_680) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_679).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_679);}
        ;}
      ;
      returnLabelX60Qh_681: ;}}
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_682 = (*dest_0).success_0;
    {
      if  (destX60Qh_682) {
        NB8 X60QxX60Qh_683 = arcDec_0_sysvq0asl((&(*destX60Qh_682).r_00));
        if  (X60QxX60Qh_683) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_682).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_682);}
        ;}
      ;
      returnLabelX60Qh_684: ;}}}
void eQwasmovedQ_SX46oundX2e0X2eX49fz0qwr_0_tes1d7yay1(Found_0_Ifz0qwr_elef3abwb1* dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_685 = (&(*dest_0).success_0);
    {
      (*destX60Qh_685) = NIM_NIL;
      returnLabelX60Qh_686: ;}}
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_687 = (&(*dest_0).status_0);
    {
      (*destX60Qh_687) = NIM_NIL;
      returnLabelX60Qh_688: ;}}
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_689 = (&(*dest_0).x_0);
    {
      (*destX60Qh_689) = NIM_NIL;
      returnLabelX60Qh_690: ;}}
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_691 = (&(*dest_0).fX_0);
    {
      (*destX60Qh_691) = NIM_NIL;
      returnLabelX60Qh_692: ;}}
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_693 = (&(*dest_0).nfev_0);
    {
      (*destX60Qh_693) = NIM_NIL;
      returnLabelX60Qh_694: ;}}
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_695 = (&(*dest_0).nit_0);
    {
      (*destX60Qh_695) = NIM_NIL;
      returnLabelX60Qh_696: ;}}
  {
    X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm* destX60Qh_697 = (&(*dest_0).bracket_0);
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_699 = (&(*destX60Qh_697).fld_0);
        {
          (*destX60Qh_699) = NIM_NIL;
          returnLabelX60Qh_700: ;}}
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_701 = (&(*destX60Qh_697).fld_1);
        {
          (*destX60Qh_701) = NIM_NIL;
          returnLabelX60Qh_702: ;}}
      returnLabelX60Qh_698: ;}}
  {
    X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm* destX60Qh_703 = (&(*dest_0).fBracket_0);
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_705 = (&(*destX60Qh_703).fld_0);
        {
          (*destX60Qh_705) = NIM_NIL;
          returnLabelX60Qh_706: ;}}
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_707 = (&(*destX60Qh_703).fld_1);
        {
          (*destX60Qh_707) = NIM_NIL;
          returnLabelX60Qh_708: ;}}
      returnLabelX60Qh_704: ;}}}
void eQdestroyQ_SX46oundX2e0X2eX493p263t_0_tes1d7yay1(Found_0_I3p263t_elef3abwb1* dest_0){
  {
    X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_deceqey121 destX60Qh_881 = (*dest_0).fBracket_0;
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_883 = destX60Qh_881.fld_0;
        {
          if  (destX60Qh_883) {
            NB8 X60QxX60Qh_884 = arcDec_0_sysvq0asl((&(*destX60Qh_883).r_00));
            if  (X60QxX60Qh_884) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_883).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_883);}
            ;}
          ;
          returnLabelX60Qh_885: ;}}
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_886 = destX60Qh_881.fld_1;
        {
          if  (destX60Qh_886) {
            NB8 X60QxX60Qh_887 = arcDec_0_sysvq0asl((&(*destX60Qh_886).r_00));
            if  (X60QxX60Qh_887) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_886).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_886);}
            ;}
          ;
          returnLabelX60Qh_888: ;}}
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_889 = destX60Qh_881.fld_2;
        {
          if  (destX60Qh_889) {
            NB8 X60QxX60Qh_890 = arcDec_0_sysvq0asl((&(*destX60Qh_889).r_00));
            if  (X60QxX60Qh_890) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_889).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_889);}
            ;}
          ;
          returnLabelX60Qh_891: ;}}
      returnLabelX60Qh_882: ;}}
  {
    X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_deceqey121 destX60Qh_892 = (*dest_0).bracket_0;
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_894 = destX60Qh_892.fld_0;
        {
          if  (destX60Qh_894) {
            NB8 X60QxX60Qh_895 = arcDec_0_sysvq0asl((&(*destX60Qh_894).r_00));
            if  (X60QxX60Qh_895) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_894).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_894);}
            ;}
          ;
          returnLabelX60Qh_896: ;}}
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_897 = destX60Qh_892.fld_1;
        {
          if  (destX60Qh_897) {
            NB8 X60QxX60Qh_898 = arcDec_0_sysvq0asl((&(*destX60Qh_897).r_00));
            if  (X60QxX60Qh_898) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_897).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_897);}
            ;}
          ;
          returnLabelX60Qh_899: ;}}
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_900 = destX60Qh_892.fld_2;
        {
          if  (destX60Qh_900) {
            NB8 X60QxX60Qh_901 = arcDec_0_sysvq0asl((&(*destX60Qh_900).r_00));
            if  (X60QxX60Qh_901) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_900).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_900);}
            ;}
          ;
          returnLabelX60Qh_902: ;}}
      returnLabelX60Qh_893: ;}}
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_903 = (*dest_0).nit_0;
    {
      if  (destX60Qh_903) {
        NB8 X60QxX60Qh_904 = arcDec_0_sysvq0asl((&(*destX60Qh_903).r_00));
        if  (X60QxX60Qh_904) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_903).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_903);}
        ;}
      ;
      returnLabelX60Qh_905: ;}}
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_906 = (*dest_0).nfev_0;
    {
      if  (destX60Qh_906) {
        NB8 X60QxX60Qh_907 = arcDec_0_sysvq0asl((&(*destX60Qh_906).r_00));
        if  (X60QxX60Qh_907) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_906).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_906);}
        ;}
      ;
      returnLabelX60Qh_908: ;}}
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_909 = (*dest_0).fX_0;
    {
      if  (destX60Qh_909) {
        NB8 X60QxX60Qh_910 = arcDec_0_sysvq0asl((&(*destX60Qh_909).r_00));
        if  (X60QxX60Qh_910) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_909).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_909);}
        ;}
      ;
      returnLabelX60Qh_911: ;}}
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_912 = (*dest_0).x_0;
    {
      if  (destX60Qh_912) {
        NB8 X60QxX60Qh_913 = arcDec_0_sysvq0asl((&(*destX60Qh_912).r_00));
        if  (X60QxX60Qh_913) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_912).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_912);}
        ;}
      ;
      returnLabelX60Qh_914: ;}}
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_915 = (*dest_0).status_0;
    {
      if  (destX60Qh_915) {
        NB8 X60QxX60Qh_916 = arcDec_0_sysvq0asl((&(*destX60Qh_915).r_00));
        if  (X60QxX60Qh_916) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_915).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_915);}
        ;}
      ;
      returnLabelX60Qh_917: ;}}
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_918 = (*dest_0).success_0;
    {
      if  (destX60Qh_918) {
        NB8 X60QxX60Qh_919 = arcDec_0_sysvq0asl((&(*destX60Qh_918).r_00));
        if  (X60QxX60Qh_919) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_918).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_918);}
        ;}
      ;
      returnLabelX60Qh_920: ;}}}
void eQwasmovedQ_SX46oundX2e0X2eX493p263t_0_tes1d7yay1(Found_0_I3p263t_elef3abwb1* dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_921 = (&(*dest_0).success_0);
    {
      (*destX60Qh_921) = NIM_NIL;
      returnLabelX60Qh_922: ;}}
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_923 = (&(*dest_0).status_0);
    {
      (*destX60Qh_923) = NIM_NIL;
      returnLabelX60Qh_924: ;}}
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_925 = (&(*dest_0).x_0);
    {
      (*destX60Qh_925) = NIM_NIL;
      returnLabelX60Qh_926: ;}}
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_927 = (&(*dest_0).fX_0);
    {
      (*destX60Qh_927) = NIM_NIL;
      returnLabelX60Qh_928: ;}}
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_929 = (&(*dest_0).nfev_0);
    {
      (*destX60Qh_929) = NIM_NIL;
      returnLabelX60Qh_930: ;}}
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_931 = (&(*dest_0).nit_0);
    {
      (*destX60Qh_931) = NIM_NIL;
      returnLabelX60Qh_932: ;}}
  {
    X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_deceqey121* destX60Qh_933 = (&(*dest_0).bracket_0);
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_935 = (&(*destX60Qh_933).fld_0);
        {
          (*destX60Qh_935) = NIM_NIL;
          returnLabelX60Qh_936: ;}}
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_937 = (&(*destX60Qh_933).fld_1);
        {
          (*destX60Qh_937) = NIM_NIL;
          returnLabelX60Qh_938: ;}}
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_939 = (&(*destX60Qh_933).fld_2);
        {
          (*destX60Qh_939) = NIM_NIL;
          returnLabelX60Qh_940: ;}}
      returnLabelX60Qh_934: ;}}
  {
    X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_deceqey121* destX60Qh_941 = (&(*dest_0).fBracket_0);
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_943 = (&(*destX60Qh_941).fld_0);
        {
          (*destX60Qh_943) = NIM_NIL;
          returnLabelX60Qh_944: ;}}
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_945 = (&(*destX60Qh_941).fld_1);
        {
          (*destX60Qh_945) = NIM_NIL;
          returnLabelX60Qh_946: ;}}
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_947 = (&(*destX60Qh_941).fld_2);
        {
          (*destX60Qh_947) = NIM_NIL;
          returnLabelX60Qh_948: ;}}
      returnLabelX60Qh_942: ;}}}
void eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_0_tes1d7yay1(X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10_ans73xenm dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1153 = dest_0.fld_0;
    {
      if  (destX60Qh_1153) {
        NB8 X60QxX60Qh_1154 = arcDec_0_sysvq0asl((&(*destX60Qh_1153).r_00));
        if  (X60QxX60Qh_1154) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1153).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1153);}
        ;}
      ;
      returnLabelX60Qh_1155: ;}}
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1156 = dest_0.fld_1;
    {
      if  (destX60Qh_1156) {
        NB8 X60QxX60Qh_1157 = arcDec_0_sysvq0asl((&(*destX60Qh_1156).r_00));
        if  (X60QxX60Qh_1157) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1156).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1156);}
        ;}
      ;
      returnLabelX60Qh_1158: ;}}}
void eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0){
  if  (dest_0) {
    NB8 X60Qx_262 = arcDec_0_sysvq0asl((&(*dest_0).r_00));
    if  (X60Qx_262) {
      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*dest_0).d_00);
      deallocFixed_0_sysvq0asl(dest_0);}
    ;}
  ;}
void eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** dest_0){
  (*dest_0) = NIM_NIL;}
X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* src_0){
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0;
  if  (src_0) {
    arcInc_0_sysvq0asl((&(*src_0).r_00));}
  ;
  dest_0 = src_0;
  return dest_0;}
void eQdestroyQ_AtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_0_tes1d7yay1(X60Qt_0_IAtupleArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZAR6SR10ZAR6SR10_deceqey121 dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1199 = dest_0.fld_0;
    {
      if  (destX60Qh_1199) {
        NB8 X60QxX60Qh_1200 = arcDec_0_sysvq0asl((&(*destX60Qh_1199).r_00));
        if  (X60QxX60Qh_1200) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1199).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1199);}
        ;}
      ;
      returnLabelX60Qh_1201: ;}}
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1202 = dest_0.fld_1;
    {
      if  (destX60Qh_1202) {
        NB8 X60QxX60Qh_1203 = arcDec_0_sysvq0asl((&(*destX60Qh_1202).r_00));
        if  (X60QxX60Qh_1203) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1202).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1202);}
        ;}
      ;
      returnLabelX60Qh_1204: ;}}
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1205 = dest_0.fld_2;
    {
      if  (destX60Qh_1205) {
        NB8 X60QxX60Qh_1206 = arcDec_0_sysvq0asl((&(*destX60Qh_1205).r_00));
        if  (X60QxX60Qh_1206) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1205).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1205);}
        ;}
      ;
      returnLabelX60Qh_1207: ;}}}
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1259 = (&(*dest_0).fld_1);
    {
      (*destX60Qh_1259) = NIM_NIL;
      returnLabelX60Qh_1260: ;}}}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes1d7yay1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1261 = dest_0.fld_1;
    {
      if  (destX60Qh_1261) {
        NB8 X60QxX60Qh_1262 = arcDec_0_sysvq0asl((&(*destX60Qh_1261).r_00));
        if  (X60QxX60Qh_1262) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1261).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1261);}
        ;}
      ;
      returnLabelX60Qh_1263: ;}}}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes1d7yay1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm* dest_0){
  eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*dest_0).fld_1));}
void eQdestroyQ_ArefSrunX60envX2e0X2etes1d7yay1_0_tes1d7yay1(X60Qt_0_IArefSrunX60envX2e0X2etes1d7yay1_tes1d7yay1* dest_0){
  if  (dest_0) {
    NB8 X60Qx_0 = arcDec_0_sysvq0asl((&(*dest_0).r_00));
    if  (X60Qx_0) {
      runX60Qenv_0_tes1d7yay1* X60QvtableTemp_3 = (&(*dest_0).d_00);
      ((X60Qt_0_ISrunX60envX2e0X2etes1d7yay1SEAnimcallZAfalseZAR38_tes1d7yay1)(*(*X60QvtableTemp_3).Q.vt_00).mt_0[IL64(0)])((&(*X60QvtableTemp_3)));
      deallocFixed_0_sysvq0asl(dest_0);}
    ;}
  ;}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46oundX2e0X2eX49fz0qwr_0_tes1d7yay1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46oundX2e0X2eX49fz0qwr_elef3abwb1* dest_0){
  eQdestroyQ_SX46oundX2e0X2eX49fz0qwr_0_elef3abwb1((&(*dest_0).fld_1));}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46oundX2e0X2eX493p263t_0_tes1d7yay1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46oundX2e0X2eX493p263t_elef3abwb1* dest_0){
  eQdestroyQ_SX46oundX2e0X2eX493p263t_0_elef3abwb1((&(*dest_0).fld_1));}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX42racketX2e0X2eX49vaitvd1_0_tes1d7yay1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX42racketX2e0X2eX49vaitvd1_elef3abwb1* dest_0){
  eQdestroyQ_SX42racketX2e0X2eX49vaitvd1_0_elef3abwb1((&(*dest_0).fld_1));}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX42racketX2e0X2eX49d0pavs1_0_tes1d7yay1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX42racketX2e0X2eX49d0pavs1_elef3abwb1* dest_0){
  eQdestroyQ_SX42racketX2e0X2eX49d0pavs1_0_elef3abwb1((&(*dest_0).fld_1));}
void eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes1d7yay1(X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* dest_0){
  if  (dest_0) {
    NB8 X60Qx_1 = arcDec_0_sysvq0asl((&(*dest_0).r_00));
    if  (X60Qx_1) {
      Exception_0_sysvq0asl* X60QvtableTemp_4 = (&(*dest_0).d_00);
      ((X60Qt_0_ISX45xceptionX2e0X2esysvq0aslSEAnimcallZAfalseZAR39_ask8eew22)(*(*X60QvtableTemp_4).Q.vt_00).mt_0[IL64(0)])((&(*X60QvtableTemp_4)));
      deallocFixed_0_sysvq0asl(dest_0);}
    ;}
  ;}
X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes1d7yay1(X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* src_0){
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* dest_0;
  if  (src_0) {
    arcInc_0_sysvq0asl((&(*src_0).r_00));}
  ;
  dest_0 = src_0;
  return dest_0;}
void eQdestroyQ_SrunX60envX2e0X2etes1d7yay1_0_tes1d7yay1(runX60Qenv_0_tes1d7yay1* dest_0){
  eQdestroyQ_SX52efX43aseX2e0X2eref3e1grm1_0_ref3e1grm1((&(*dest_0).cX60Qf_2_tes1d7yay1));
  nimStrDestroy((*dest_0).nameX60Qf_0_tes1d7yay1);
  eQdestroyQ_SX52ootX4fbjX2e0X2esysvq0asl_0_sysvq0asl((&(*dest_0).Q));}
N_NOINLINE void X60Qini_0_tes1d7yay1(void){
  if (X60QiniGuard_0_tes1d7yay1){
    return;}
  X60QiniGuard_0_tes1d7yay1 = NIM_TRUE;
  X60Qini_0_sysvq0asl();
  X60Qini_0_syn1lfpjv();
  X60Qini_0_vfsc9jn7();
  X60Qini_0_nifrvbbuv();
  X60Qini_0_nim09iemr();
  X60Qini_0_jud0a8e9p1();
  ErrorCode_0_sysvq0asl X60Qcode_9;
  {
    {
      ErrorCode_0_sysvq0asl X60QcanRaise_2 = main_0_tes1d7yay1();
      if  (X60QcanRaise_2) {
        X60Qcode_9 = X60QcanRaise_2;
        goto X60Qexlab_0;}
      ;}}
  goto X60Qexend_1;
  X60Qexlab_0: ;
  {
    {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_9 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes1d7yay1(exc_0_sysvq0asl);
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes1d7yay1(exc_0_sysvq0asl);
      exc_0_sysvq0asl = NIM_NIL;
      X60Qt_0_IArefSX41rrayX45rrorX2eX4fbjX2e0X2efaignbvsy1_ask8eew22* e_0 = ((X60Qt_0_IArefSX41rrayX45rrorX2eX4fbjX2e0X2efaignbvsy1_ask8eew22*)X60Qerr_9);
      string_0_sysvq0asl X60Qx_167 = ampQ_3_sysvq0asl((string_0_sysvq0asl){
        .bytes_0 = 9097699891758342ull, .more_0 = NIM_NIL}
      , (*e_0).d_00.Q.msg_0);
      write_0_syn1lfpjv(stdout_0_syn1lfpjv, X60Qx_167);
      write_7_syn1lfpjv(stdout_0_syn1lfpjv, (NC8)'\012');
      if  ((!NIM_FALSE)) {
        {
          failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
            .bytes_0 = 0ull, .more_0 = NIM_NIL}
          );}}
      ;
      nimStrDestroy(X60Qx_167);
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes1d7yay1(X60Qerr_9);}}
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
static inline void arcInc_0_sysvq0asl(NI64* memLoc_0){
  NI64 X60Qx_237 = __atomic_add_fetch((&(*memLoc_0)), IL64(1), __ATOMIC_SEQ_CST);}
static inline NB8 nimStrAtLe_0_sysvq0asl(string_0_sysvq0asl s_69, NI64 idx_2, NC8 ch_0){
  NB8 result_198;
  NB8 X60Qx_207;
  NI64 X60Qx_208;
  {
    {
      {
        {
          X60Qx_208 = ((NI64)((NU64)(s_69.bytes_0 & 255ull)));
          returnLabelX60Qh_1291: ;}}
      if  (((NI64)IL64(14)) < X60Qx_208) {
        {
          X60Qx_208 = (*s_69.more_0).fullLen_0;}}
      ;
      returnLabelX60Qh_1288: ;}}
  if  (idx_2 < X60Qx_208) {
    {
      NC8 X60Qx_209;
      {
        string_0_sysvq0asl sX60QbX60Qh_1292 = s_69;
        {
          NI64 X60QxX60Qh_1296;
          {
            {
              X60QxX60Qh_1296 = ((NI64)((NU64)(sX60QbX60Qh_1292.bytes_0 & 255ull)));
              returnLabelX60Qh_1300: ;}}
          if  (((NI64)IL64(14)) < X60QxX60Qh_1296) {
            {
              X60Qx_209 = (*sX60QbX60Qh_1292.more_0).data_0[idx_2];}}
          else {
            {
              X60Qx_209 = ((NC8*)((NU64)(((NU64)(&sX60QbX60Qh_1292.bytes_0)) + 1ull)))[idx_2];}}
          ;
          returnLabelX60Qh_1297: ;}}
      X60Qx_207 = (X60Qx_209 <= ch_0);}}
  else {
    {
      X60Qx_207 = NIM_FALSE;}}
  ;
  result_198 = X60Qx_207;
  return result_198;}
static inline void nimStrWasMoved(string_0_sysvq0asl* s_48){
  (*s_48).bytes_0 = ((NU64)IL64(0));}
static inline NI64 len_3_I9o6asf_ans73xenm(seq_0_Izimvvd1_ans73xenm s_49){
  NI64 result_89;
  result_89 = s_49.len_0;
  return result_89;}
static inline NI64 len_3_I12oavy1_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_15){
  NI64 result_13;
  result_13 = s_15.len_0;
  return result_13;}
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
static inline openArray_0_Ig73pnk_alg6wab0a toOpenArray_0_Ib2y0vy1_oswd7dmm(X60Qt_0_IAarraySstringX2e0X2esysvq0aslS3_oswd7dmm* x_7){
  openArray_0_Ig73pnk_alg6wab0a result_26;
  if  (((NI64)(((NI64)(((NI64)((NI64)IL64(2))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
    {
      result_26 = (openArray_0_Ig73pnk_alg6wab0a){
        .a_0 = NIM_NIL, .len_0 = IL64(0)}
      ;}}
  else {
    {
      result_26 = (openArray_0_Ig73pnk_alg6wab0a){
        .a_0 = ((string_0_sysvq0asl*)(&(*x_7))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(2))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
      ;}}
  ;
  return result_26;}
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
static inline NI64 abs_0_Ibvf099_bufycwoyy1(NI64 x_17){
  NI64 result_49;
  NI64 X60Qx_179;
  if  (x_17 < IL64(0)) {
    {
      X60Qx_179 = ((NI64)- x_17);}}
  else {
    {
      X60Qx_179 = x_17;}}
  ;
  result_49 = X60Qx_179;
  return result_49;}
static inline openArray_0_Ig73pnk_alg6wab0a toOpenArray_0_I7o82nc_str7j0ifg(X60Qt_0_IAarraySstringX2e0X2esysvq0aslS2_dectcgkg81* x_30){
  openArray_0_Ig73pnk_alg6wab0a result_106;
  if  (((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
    {
      result_106 = (openArray_0_Ig73pnk_alg6wab0a){
        .a_0 = NIM_NIL, .len_0 = IL64(0)}
      ;}}
  else {
    {
      result_106 = (openArray_0_Ig73pnk_alg6wab0a){
        .a_0 = ((string_0_sysvq0asl*)(&(*x_30))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
      ;}}
  ;
  return result_106;}
static inline NI64 len_6_Igv2wyu1_con0ljxz8(openArray_0_Ig73pnk_alg6wab0a a_73){
  NI64 result_229;
  result_229 = a_73.len_0;
  return result_229;}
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
static inline NI64 len_3_Ixq6taz_alg6wab0a(seq_0_Ixdx2fh1_alg6wab0a s_17){
  NI64 result_18;
  result_18 = s_17.len_0;
  return result_18;}
static inline NI64 len_3_Iiitoqm1_con0ljxz8(seq_0_Ikibori_con0ljxz8 s_89){
  NI64 result_149;
  result_149 = s_89.len_0;
  return result_149;}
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
static inline NI64 len_3_Iopntv11_ans73xenm(seq_0_I0tuylb_ans73xenm s_16){
  NI64 result_55;
  result_55 = s_16.len_0;
  return result_55;}
static inline seq_0_I2o7qlg1_ans73xenm newSeqUninit_0_I0qr8ziX60Qbody_0_elef3abwb1(NI64 sizeX60Qb_1){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_I2o7qlg1_ans73xenm result_51;
  if  (sizeX60Qb_1 == IL64(0)) {
    result_51 = (seq_0_I2o7qlg1_ans73xenm){
      .len_0 = sizeX60Qb_1, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_0;
    {
      {
        NI64 X60QconstRefTempX60Qh_3432;
        LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qb_1, sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*), &X60QconstRefTempX60Qh_3432);
        memSize_0 = X60QconstRefTempX60Qh_3432;
        if  (LENGC_OVF_) {
          goto XC2QXB4QctX60Qh_3434;}
        ;
        XC2QXB4QczX60Qh_3433: ;
        if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qb_1))) {
          goto XC2QXB4QceX60Qh_3435;}
        ;
        XC2QXB4QctX60Qh_3434: ;
        {
          memSize_0 = ((NI64)IL64(9223372036854775807));}
        XC2QXB4QceX60Qh_3435: ;
        returnLabelX60Qh_3436: ;}}
    void* X60Qx_559 = alloc_1_sysvq0asl(memSize_0);
    result_51 = (seq_0_I2o7qlg1_ans73xenm){
      .len_0 = sizeX60Qb_1, .data_0 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm**)X60Qx_559)}
    ;
    if  ((!(result_51.data_0 == NIM_NIL))) {
      string_0_sysvq0asl X60Qx_560 = (string_0_sysvq0asl){
        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
      ;}
    else {
      result_51.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_0);}
    ;}
  ;
  return result_51;}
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
