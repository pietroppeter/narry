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
typedef struct X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm;
typedef struct Pair_0_opt6oz4ft1 Pair_0_opt6oz4ft1;
typedef struct X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1 X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1;
typedef struct X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1;
typedef struct Rtti_0_sysvq0asl Rtti_0_sysvq0asl;
typedef struct LongString_0_sysvq0asl LongString_0_sysvq0asl;
typedef struct X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs;
typedef struct X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1;
typedef struct Reading_0_tap0nnptj1 Reading_0_tap0nnptj1;
typedef NU8 Why_0_opt6oz4ft1;

#define walking_0_opt6oz4ft1 ((NU8)IL64(0))
#define slope_0_opt6oz4ft1 ((NU8)IL64(1))
#define loss_0_opt6oz4ft1 ((NU8)IL64(2))
#define steps_0_opt6oz4ft1 ((NU8)IL64(3))
#define looks_0_opt6oz4ft1 ((NU8)IL64(4))
#define stuck_0_opt6oz4ft1 ((NU8)IL64(5))
#define lost_0_opt6oz4ft1 ((NU8)IL64(6))
typedef struct Pair_0_opt6oz4ft1{
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* s_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* y_0;
  NF64 sy_0;
  NF64 yy_0;}
Pair_0_opt6oz4ft1;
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
typedef struct seq_0_Izimvvd1_ans73xenm{
  NI64 len_0;
  NF64* data_0;}
seq_0_Izimvvd1_ans73xenm;
typedef struct seq_0_Iotb7mc_alg6wab0a{
  NI64 len_0;
  NI64* data_0;}
seq_0_Iotb7mc_alg6wab0a;
typedef struct openArray_0_Ij9i6zj_alg6wab0a{
  NI64* a_0;
  NI64 len_0;}
openArray_0_Ij9i6zj_alg6wab0a;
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
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm{
  ErrorCode_0_sysvq0asl fld_0;
  NF64 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm;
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
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_ans73xenm{
  ErrorCode_0_sysvq0asl fld_0;
  Descent_0_opt6oz4ft1 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_ans73xenm;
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
static inline seq_0_Itlwv63_opt6oz4ft1 newSeqUninit_0_Iv35zjg1X60Qbody_0_opt6oz4ft1(NI64 sizeX60Qb_2);
static inline NI64 len_3_I9rjx431_opt6oz4ft1(seq_0_Itlwv63_opt6oz4ft1 s_6);
seq_0_Izimvvd1_ans73xenm newSeq_1_I8d2i0y1X60Qbody_0_opt6oz4ft1(NI64 sizeX60Qb_4);
static inline Pair_0_opt6oz4ft1* getQ_8_I6dkxpg1X60Qbody_0_opt6oz4ft1(seq_0_Itlwv63_opt6oz4ft1* sX60Qb_7, NI64 iX60Qb_6);
static inline void add_0_Iao72f9_opt6oz4ft1(seq_0_Itlwv63_opt6oz4ft1* s_10, Pair_0_opt6oz4ft1 elem_3);
void delete_0_Ifldq781_opt6oz4ft1(seq_0_Itlwv63_opt6oz4ft1* s_12, NI64 idx_1);
static inline NB8 seqFenceEnter_0_Ia3fbhk1_opt6oz4ft1(void);
void eQdestroy_1_Iu0d2ly1_opt6oz4ft1(seq_0_Itlwv63_opt6oz4ft1 s_33);
static inline void eQwasMoved_1_Id7s6tv_opt6oz4ft1(seq_0_Itlwv63_opt6oz4ft1* s_34);
void eQdestroyQ_SX50airX2e0X2eopt6oz4ft1_0_opt6oz4ft1(Pair_0_opt6oz4ft1* dest_0);
void eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0);
void eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** dest_0);
X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* src_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm dest_0);
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm XE2QX88QX99Q_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_86, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_86);
extern __thread X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* exc_0_sysvq0asl;
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm toFloat_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_87);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm abs_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_3);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm max_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_121, NB8 keepdims_13);
extern NI64 ndim_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_91);
static inline void nimStrWasMoved(string_0_sysvq0asl* s_48);
extern void addInt_0_sysvq0asl(string_0_sysvq0asl* s_0, NI64 x_266);
extern NI64 len_4_sysvq0asl(string_0_sysvq0asl s_38);
extern string_0_sysvq0asl newStringOfCap_0_sysvq0asl(NI64 len_8);
extern void add_2_sysvq0asl(string_0_sysvq0asl* s_61, string_0_sysvq0asl part_0);
extern ErrorCode_0_sysvq0asl fail_0_faignbvsy1(string_0_sysvq0asl msg_0);
extern void nimStrDestroy(string_0_sysvq0asl s_49);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44X54ypeX2e0X2edtyez3dct1_cheybldiy1 floatOf_1_flo3nmwhj1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm astype_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_10, DType_0_dtyez3dct1 to_0, NB8 copy_0);
static inline NB8 arcDec_0_sysvq0asl(NI64* memLoc_1);
extern void eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1(Array_Obj_0_dis5o5k5u1 dest_0);
extern void deallocFixed_0_sysvq0asl(void* p_30);
extern Search_0_seacgtqit startSearch_0_seacgtqit(NF64 v_0, NF64 slope_0, NF64 t_0);
extern void dealloc_1_sysvq0asl(void* p_28);
static inline void seqFenceExit_0_sysvq0asl(NB8 fenced_0);
static inline void arcInc_0_sysvq0asl(NI64* memLoc_0);
extern void eQdestroy_1_Ittbaxj1_ans73xenm(seq_0_Izimvvd1_ans73xenm s_40);
static inline void putQ_8_I2kr6wk1_con0ljxz8(seq_0_Izimvvd1_ans73xenm* s_78, NI64 i_22, NF64 elem_20);
static inline NF64* getQ_8_Icpmxdm_ans73xenm(seq_0_Izimvvd1_ans73xenm* s_5, NI64 i_3);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm starQ_3_opeox9hqg(NF64 x1_18, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_18);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm minusQ_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_8, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_8);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm starQ_1_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_16, NF64 x2_16);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm plusQ_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_1, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm minusQ_7_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm sqrt_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_7);
extern string_0_sysvq0asl ampQ_3_sysvq0asl(string_0_sysvq0asl a_72, string_0_sysvq0asl b_22);
extern seq_0_Iotb7mc_alg6wab0a shape_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_2);
extern string_0_sysvq0asl collectionToString_0_Irkicjn_elef3abwb1(openArray_0_Ij9i6zj_alg6wab0a x_43, string_0_sysvq0asl prefix_1, string_0_sysvq0asl suffix_1);
extern void eQdestroy_1_Iez2nr5_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_7);
extern DType_0_dtyez3dct1 dtype_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_1);
extern NB8 isNumber_0_seacgtqit(NF64 x_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46loatX49nfoX2e0X2elimlgyv5e1_con0ljxz8 finfo_0_limlgyv5e1(DType_0_dtyez3dct1 dtype_0);
static inline NF64 abs_1_sysvq0asl(NF64 x_378);
static inline NF64 max_5_sysvq0asl(NF64 x_239, NF64 y_192);
extern void tell_0_seacgtqit(Search_0_seacgtqit* s_0, NF64 v_2, NF64 slope_2);
extern void* alloc_1_sysvq0asl(NI64 size_32);
extern LongString_0_sysvq0asl const strlit_0_I17883998204239970631_alg6wab0a;
extern X60Qt_0_IAiS64ZSEAnimcallZAfalseZAR17_sysvq0asl oomHandler_0_sysvq0asl;
static inline NI64 memSizeInBytes_0_I9xmoo4_ans73xenm(NI64 size_14);
extern NI64 allocatedSize_0_sysvq0asl(void* p_29);
static inline NI64 recalcCap_0_sysvq0asl(NI64 oldCap_0, NI64 addedElements_0);
extern void* realloc_1_sysvq0asl(void* p_27, NI64 size_34);
extern N_NOINLINE void __attribute__((noreturn)) panic_0_sysvq0asl(string_0_sysvq0asl s_81);
extern LongString_0_sysvq0asl const strlit_0_I254376287442003950_bufycwoyy1;
extern LongString_0_sysvq0asl const strlit_0_I5800680306735620323_bufycwoyy1;
extern LongString_0_sysvq0asl const strlit_0_I12772532834582577562_ans73xenm;
extern LongString_0_sysvq0asl const strlit_0_I7548690297617547839_ans73xenm;
LongString_0_sysvq0asl const strlit_0_I10165167521948504869_opt6oz4ft1 = {
  .fullLen_0 = IL64(14), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "lbfgs: x0 has "}
;
LongString_0_sysvq0asl const strlit_0_I2893704928305358142_opt6oz4ft1 = {
  .fullLen_0 = IL64(24), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " axes, and must have one"}
;
LongString_0_sysvq0asl const strlit_0_I913582335630153699_opt6oz4ft1 = {
  .fullLen_0 = IL64(27), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "tell: the descent is over, "}
;
LongString_0_sysvq0asl const strlit_0_I8497691869906707868_opt6oz4ft1 = {
  .fullLen_0 = IL64(29), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "tell: the gradient has shape "}
;
LongString_0_sysvq0asl const strlit_0_I15470605935285786738_opt6oz4ft1 = {
  .fullLen_0 = IL64(12), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = ", and x has "}
;
LongString_0_sysvq0asl const strlit_0_I18370229997927661597_opt6oz4ft1 = {
  .fullLen_0 = IL64(84), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "/root/.local/nimony/lib/std/system/seqimpl.nim(378, 42): 0 <= idx [AssertionDefect]\012"}
;
LongString_0_sysvq0asl const strlit_0_I8657201316745101600_opt6oz4ft1 = {
  .fullLen_0 = IL64(87), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "/root/.local/nimony/lib/std/system/seqimpl.nim(378, 42): idx < s.len [AssertionDefect]\012"}
;
LongString_0_sysvq0asl const strlit_0_I9026662001852400442_opt6oz4ft1 = {
  .fullLen_0 = IL64(18), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "the slope is small"}
;
LongString_0_sysvq0asl const strlit_0_I3098198237225314875_opt6oz4ft1 = {
  .fullLen_0 = IL64(25), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "the function stands still"}
;
LongString_0_sysvq0asl const strlit_0_I641226115955846307_opt6oz4ft1 = {
  .fullLen_0 = IL64(12), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "out of steps"}
;
LongString_0_sysvq0asl const strlit_0_I3264495198590370288_opt6oz4ft1 = {
  .fullLen_0 = IL64(12), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "out of looks"}
;
LongString_0_sysvq0asl const strlit_0_I12080595658509995579_opt6oz4ft1 = {
  .fullLen_0 = IL64(11), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "no way down"}
;
LongString_0_sysvq0asl const strlit_0_I452835967070164156_opt6oz4ft1 = {
  .fullLen_0 = IL64(23), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "no number to start from"}
;
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm dot_0_opt6oz4ft1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* b_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm result_0;
  result_0.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_0 = XE2QX88QX99Q_0_opeox9hqg(a_0, b_0);
  if  (X60Qx_0.fld_0) {
    result_0.fld_0 = X60Qx_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_0 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(X60Qx_0);
    exc_0_sysvq0asl = X60QexitExc_0;
    return result_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60QcanRaise_0 = toFloat_0_funtz6gny(X60Qx_0.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_0.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_1 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(X60Qx_0);
    exc_0_sysvq0asl = X60QexitExc_1;
    return result_0;}
  ;
  result_0.fld_1 = X60QcanRaise_0.fld_1;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_2 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(X60Qx_0);
  exc_0_sysvq0asl = X60QexitExc_2;
  return result_0;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm largest_0_opt6oz4ft1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* g_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm result_1;
  result_1.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_1 = abs_0_funtz6gny(g_0);
  if  (X60Qx_1.fld_0) {
    result_1.fld_0 = X60Qx_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_3 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(X60Qx_1);
    exc_0_sysvq0asl = X60QexitExc_3;
    return result_1;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_2 = max_0_funtz6gny(X60Qx_1.fld_1, NIM_FALSE);
  if  (X60Qx_2.fld_0) {
    result_1.fld_0 = X60Qx_2.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_4 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(X60Qx_2);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(X60Qx_1);
    exc_0_sysvq0asl = X60QexitExc_4;
    return result_1;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60QcanRaise_0 = toFloat_0_funtz6gny(X60Qx_2.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_1.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_5 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(X60Qx_2);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(X60Qx_1);
    exc_0_sysvq0asl = X60QexitExc_5;
    return result_1;}
  ;
  result_1.fld_1 = X60QcanRaise_0.fld_1;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_6 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(X60Qx_2);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(X60Qx_1);
  exc_0_sysvq0asl = X60QexitExc_6;
  return result_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_ans73xenm lbfgs_0_opt6oz4ft1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x0_0, NF64 gtol_0, NF64 ftol_0, NI64 maxiter_0, NI64 maxcor_0, NI64 maxls_0, NI64 maxfun_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44escentX2e0X2eopt6oz4ft1_ans73xenm result_2;
  {
    {
      {
        Descent_0_opt6oz4ft1* destX60Qh_3 = (&(*(&result_2)).fld_1);
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_5 = (&(*destX60Qh_3).x_0);
            {
              (*destX60Qh_5) = NIM_NIL;
              returnLabelX60Qh_6: ;}}
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_7 = (&(*destX60Qh_3).jac_0);
            {
              (*destX60Qh_7) = NIM_NIL;
              returnLabelX60Qh_8: ;}}
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_9 = (&(*destX60Qh_3).x0_0);
            {
              (*destX60Qh_9) = NIM_NIL;
              returnLabelX60Qh_10: ;}}
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_11 = (&(*destX60Qh_3).jac0_0);
            {
              (*destX60Qh_11) = NIM_NIL;
              returnLabelX60Qh_12: ;}}
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_13 = (&(*destX60Qh_3).d_0);
            {
              (*destX60Qh_13) = NIM_NIL;
              returnLabelX60Qh_14: ;}}
          {
            seq_0_Itlwv63_opt6oz4ft1* sX60Qh_15 = (&(*destX60Qh_3).memory_0);
            {
              (*sX60Qh_15).len_0 = IL64(0);
              (*sX60Qh_15).data_0 = NIM_NIL;
              returnLabelX60Qh_16: ;}}
          returnLabelX60Qh_4: ;}}
      returnLabelX60Qh_2: ;}}
  result_2.fld_0 = IL64(0);
  NI64 X60Qx_3 = ndim_0_funtz6gny(x0_0);
  if  ((!(X60Qx_3 == IL64(1)))) {
    {
      NI64 X60Qx_4 = ndim_0_funtz6gny(x0_0);
      string_0_sysvq0asl X60Qdc_1;
      {
        {
          nimStrWasMoved((&X60Qdc_1));
          X60Qdc_1 = (string_0_sysvq0asl){
            .bytes_0 = 0ull, .more_0 = NIM_NIL}
          ;
          addInt_0_sysvq0asl((&X60Qdc_1), X60Qx_4);
          returnLabelX60Qh_19: ;}}
      NI64 X60Qx_5 = len_4_sysvq0asl(X60Qdc_1);
      string_0_sysvq0asl X60Qdc_2 = newStringOfCap_0_sysvq0asl(((NI64)(X60Qx_5 + IL64(38))));
      add_2_sysvq0asl((&X60Qdc_2), (string_0_sysvq0asl){
        .bytes_0 = 2322295445799464190ull, .more_0 = (&strlit_0_I10165167521948504869_opt6oz4ft1)}
      );
      add_2_sysvq0asl((&X60Qdc_2), X60Qdc_1);
      add_2_sysvq0asl((&X60Qdc_2), (string_0_sysvq0asl){
        .bytes_0 = 2318354787837485310ull, .more_0 = (&strlit_0_I2893704928305358142_opt6oz4ft1)}
      );
      ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qdc_2);
      if  (X60QcanRaise_0) {
        result_2.fld_0 = X60QcanRaise_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_7 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        nimStrDestroy(X60Qdc_2);
        nimStrDestroy(X60Qdc_1);
        exc_0_sysvq0asl = X60QexitExc_7;
        return result_2;}
      ;
      nimStrDestroy(X60Qdc_2);
      nimStrDestroy(X60Qdc_1);}}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44X54ypeX2e0X2edtyez3dct1_cheybldiy1 X60Qx_6 = floatOf_1_flo3nmwhj1(x0_0);
  if  (X60Qx_6.fld_0) {
    result_2.fld_0 = X60Qx_6.fld_0;
    return result_2;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm x_1 = astype_0_bachjlq201(x0_0, X60Qx_6.fld_1, NIM_TRUE);
  if  (x_1.fld_0) {
    result_2.fld_0 = x_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_8 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_22 = x_1.fld_1;
          {
            if  (destX60Qh_22) {
              NB8 X60QxX60Qh_23 = arcDec_0_sysvq0asl((&(*destX60Qh_22).r_00));
              if  (X60QxX60Qh_23) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_22).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_22);}
              ;}
            ;
            returnLabelX60Qh_24: ;}}
        returnLabelX60Qh_21: ;}}
    exc_0_sysvq0asl = X60QexitExc_8;
    return result_2;}
  ;
  seq_0_Itlwv63_opt6oz4ft1 X60Qx_7;
  {
    {
      X60Qx_7 = (seq_0_Itlwv63_opt6oz4ft1){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_30: ;}}
  Search_0_seacgtqit X60Qx_8 = startSearch_0_seacgtqit(0.0, -1.0, 1.0);
  Descent_0_opt6oz4ft1* X60Qlhs_0 = (&result_2.fld_1);
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_1 = x_1.fld_1;
  seq_0_Itlwv63_opt6oz4ft1 X60Qtmp_2 = X60Qx_7;
  {
    Descent_0_opt6oz4ft1* destX60Qh_38 = (&(*X60Qlhs_0));
    {
      {
        seq_0_Itlwv63_opt6oz4ft1 sX60Qh_40 = (*destX60Qh_38).memory_0;
        {
          if  ((!(sX60Qh_40.data_0 == NIM_NIL))) {
            {
              NI64 iX60Qh_41 = IL64(0);
              if  (iX60Qh_41 < sX60Qh_40.len_0) {
                while  (NIM_TRUE) {
                  {
                    {
                      Pair_0_opt6oz4ft1* destX60Qh_45 = (&sX60Qh_40.data_0[iX60Qh_41]);
                      {
                        {
                          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_47 = (*destX60Qh_45).y_0;
                          {
                            if  (destX60Qh_47) {
                              NB8 X60QxX60Qh_48 = arcDec_0_sysvq0asl((&(*destX60Qh_47).r_00));
                              if  (X60QxX60Qh_48) {
                                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_47).d_00);
                                deallocFixed_0_sysvq0asl(destX60Qh_47);}
                              ;}
                            ;
                            returnLabelX60Qh_49: ;}}
                        {
                          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_50 = (*destX60Qh_45).s_0;
                          {
                            if  (destX60Qh_50) {
                              NB8 X60QxX60Qh_51 = arcDec_0_sysvq0asl((&(*destX60Qh_50).r_00));
                              if  (X60QxX60Qh_51) {
                                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_50).d_00);
                                deallocFixed_0_sysvq0asl(destX60Qh_50);}
                              ;}
                            ;
                            returnLabelX60Qh_52: ;}}
                        returnLabelX60Qh_46: ;}}
                    iX60Qh_41 = ((NI64)(iX60Qh_41 + IL64(1)));}
                  if (!(iX60Qh_41 < sX60Qh_40.len_0)) break;}}
              ;
              XC2QXB4QlxX60Qh_42: ;
              NB8 fencedX60Qh_43;
              {
                {
                  fencedX60Qh_43 = NIM_FALSE;
                  returnLabelX60Qh_54: ;}}
              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_40.data_0)));
              seqFenceExit_0_sysvq0asl(fencedX60Qh_43);}}
          ;
          returnLabelX60Qh_44: ;}}
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_55 = (*destX60Qh_38).d_0;
        {
          if  (destX60Qh_55) {
            NB8 X60QxX60Qh_56 = arcDec_0_sysvq0asl((&(*destX60Qh_55).r_00));
            if  (X60QxX60Qh_56) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_55).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_55);}
            ;}
          ;
          returnLabelX60Qh_57: ;}}
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_58 = (*destX60Qh_38).jac0_0;
        {
          if  (destX60Qh_58) {
            NB8 X60QxX60Qh_59 = arcDec_0_sysvq0asl((&(*destX60Qh_58).r_00));
            if  (X60QxX60Qh_59) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_58).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_58);}
            ;}
          ;
          returnLabelX60Qh_60: ;}}
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_61 = (*destX60Qh_38).x0_0;
        {
          if  (destX60Qh_61) {
            NB8 X60QxX60Qh_62 = arcDec_0_sysvq0asl((&(*destX60Qh_61).r_00));
            if  (X60QxX60Qh_62) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_61).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_61);}
            ;}
          ;
          returnLabelX60Qh_63: ;}}
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_64 = (*destX60Qh_38).jac_0;
        {
          if  (destX60Qh_64) {
            NB8 X60QxX60Qh_65 = arcDec_0_sysvq0asl((&(*destX60Qh_64).r_00));
            if  (X60QxX60Qh_65) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_64).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_64);}
            ;}
          ;
          returnLabelX60Qh_66: ;}}
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_67 = (*destX60Qh_38).x_0;
        {
          if  (destX60Qh_67) {
            NB8 X60QxX60Qh_68 = arcDec_0_sysvq0asl((&(*destX60Qh_67).r_00));
            if  (X60QxX60Qh_68) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_67).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_67);}
            ;}
          ;
          returnLabelX60Qh_69: ;}}
      returnLabelX60Qh_39: ;}}
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_0;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* srcX60Qh_70 = x_1.fld_1;
    {
      if  (srcX60Qh_70) {
        arcInc_0_sysvq0asl((&(*srcX60Qh_70).r_00));}
      ;
      X60Qxc_0 = srcX60Qh_70;
      returnLabelX60Qh_72: ;}}
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* srcX60Qh_73 = x_1.fld_1;
    {
      if  (srcX60Qh_73) {
        arcInc_0_sysvq0asl((&(*srcX60Qh_73).r_00));}
      ;
      X60Qxc_1 = srcX60Qh_73;
      returnLabelX60Qh_75: ;}}
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_2;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* srcX60Qh_76 = x_1.fld_1;
    {
      if  (srcX60Qh_76) {
        arcInc_0_sysvq0asl((&(*srcX60Qh_76).r_00));}
      ;
      X60Qxc_2 = srcX60Qh_76;
      returnLabelX60Qh_78: ;}}
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_3;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* srcX60Qh_79 = x_1.fld_1;
    {
      if  (srcX60Qh_79) {
        arcInc_0_sysvq0asl((&(*srcX60Qh_79).r_00));}
      ;
      X60Qxc_3 = srcX60Qh_79;
      returnLabelX60Qh_81: ;}}
  Descent_0_opt6oz4ft1 X60Qtmp_3 = (Descent_0_opt6oz4ft1){
    .x_0 = X60Qxc_0, .fun_0 = 0.0, .jac_0 = X60Qxc_1, .nit_0 = IL64(0), .nfev_0 = IL64(0), .why_0 = IL64(0), .gtol_0 = gtol_0, .ftol_0 = ftol_0, .maxiter_0 = maxiter_0, .maxcor_0 = maxcor_0, .maxls_0 = maxls_0, .maxfun_0 = maxfun_0, .x0_0 = X60Qxc_2, .jac0_0 = X60Qxc_3, .d_0 = X60Qtmp_1, .fun0_0 = 0.0, .slope0_0 = 0.0, .memory_0 = X60Qtmp_2, .search_0 = X60Qx_8, .tries_0 = IL64(0)}
  ;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_82 = (&x_1.fld_1);
    {
      (*destX60Qh_82) = NIM_NIL;
      returnLabelX60Qh_83: ;}}
  (*X60Qlhs_0) = X60Qtmp_3;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_9 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_86 = x_1.fld_1;
        {
          if  (destX60Qh_86) {
            NB8 X60QxX60Qh_87 = arcDec_0_sysvq0asl((&(*destX60Qh_86).r_00));
            if  (X60QxX60Qh_87) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_86).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_86);}
            ;}
          ;
          returnLabelX60Qh_88: ;}}
      returnLabelX60Qh_85: ;}}
  exc_0_sysvq0asl = X60QexitExc_9;
  return result_2;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm downhill_0_opt6oz4ft1(Descent_0_opt6oz4ft1* w_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_3;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1((&result_3));
  result_3.fld_0 = IL64(0);
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* q_0 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1((*w_0).jac_0);
  NI64 X60Qx_9 = len_3_I9rjx431_opt6oz4ft1((*w_0).memory_0);
  seq_0_Izimvvd1_ans73xenm a_1 = newSeq_1_I8d2i0y1X60Qbody_0_opt6oz4ft1(X60Qx_9);
  NI64 X60Qx_10 = len_3_I9rjx431_opt6oz4ft1((*w_0).memory_0);
  {
    NI64 X60Qlf_0 = ((NI64)(X60Qx_10 - IL64(1)));
    NI64 X60Qlf_1 = IL64(0);
    NI64 X60Qlf_2 = IL64(1);
    NI64 X60Qii_0 = X60Qlf_0;
    if  (X60Qlf_1 <= X60Qii_0) {
      {
        while  (NIM_TRUE) {
          {
            Pair_0_opt6oz4ft1* X60Qii_2 = getQ_8_I6dkxpg1X60Qbody_0_opt6oz4ft1((&(*w_0).memory_0), X60Qii_0);
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qii_3 = dot_0_opt6oz4ft1((*X60Qii_2).s_0, q_0);
            if  (X60Qii_3.fld_0) {
              result_3.fld_0 = X60Qii_3.fld_0;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_10 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroy_1_Ittbaxj1_ans73xenm(a_1);
              eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(q_0);
              exc_0_sysvq0asl = X60QexitExc_10;
              return result_3;}
            ;
            Pair_0_opt6oz4ft1* X60Qii_4 = getQ_8_I6dkxpg1X60Qbody_0_opt6oz4ft1((&(*w_0).memory_0), X60Qii_0);
            putQ_8_I2kr6wk1_con0ljxz8((&a_1), X60Qii_0, ((NF64)(X60Qii_3.fld_1 / (*X60Qii_4).sy_0)));
            NF64* X60Qii_5 = getQ_8_Icpmxdm_ans73xenm((&a_1), X60Qii_0);
            Pair_0_opt6oz4ft1* X60Qii_6 = getQ_8_I6dkxpg1X60Qbody_0_opt6oz4ft1((&(*w_0).memory_0), X60Qii_0);
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_4 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1((*X60Qii_6).y_0);
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_7 = starQ_3_opeox9hqg((*X60Qii_5), X60Qxc_4);
            if  (X60Qii_7.fld_0) {
              result_3.fld_0 = X60Qii_7.fld_0;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_11 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(X60Qii_7);
              eQdestroy_1_Ittbaxj1_ans73xenm(a_1);
              eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(q_0);
              exc_0_sysvq0asl = X60QexitExc_11;
              return result_3;}
            ;
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_4 = q_0;
            eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1((&q_0));
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_5 = X60Qii_7.fld_1;
            eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1((&X60Qii_7.fld_1));
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = minusQ_0_opeox9hqg(X60Qtmp_4, X60Qtmp_5);
            if  (X60QcanRaise_0.fld_0) {
              result_3.fld_0 = X60QcanRaise_0.fld_0;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_12 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(X60QcanRaise_0);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(X60Qii_7);
              eQdestroy_1_Ittbaxj1_ans73xenm(a_1);
              eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(q_0);
              exc_0_sysvq0asl = X60QexitExc_12;
              return result_3;}
            ;
            eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(q_0);
            q_0 = X60QcanRaise_0.fld_1;
            eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1((&X60QcanRaise_0.fld_1));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(X60QcanRaise_0);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(X60Qii_7);}
          if  (X60Qii_0 < ((NI64)(X60Qlf_1 + ((NI64)X60Qlf_2)))) {
            {
              goto X60Qii_1;}}
          ;
          X60Qii_0 = ((NI64)(X60Qii_0 - ((NI64)X60Qlf_2)));}
        X60Qii_1: ;}}
    ;}
  XC2QXB4Qlx_1: ;
  NI64 X60Qx_17 = len_3_I9rjx431_opt6oz4ft1((*w_0).memory_0);
  if  (IL64(0) < X60Qx_17) {
    {
      NI64 X60Qx_18 = len_3_I9rjx431_opt6oz4ft1((*w_0).memory_0);
      NI64 newest_0 = ((NI64)(X60Qx_18 - IL64(1)));
      Pair_0_opt6oz4ft1* X60Qx_19 = getQ_8_I6dkxpg1X60Qbody_0_opt6oz4ft1((&(*w_0).memory_0), newest_0);
      Pair_0_opt6oz4ft1* X60Qx_20 = getQ_8_I6dkxpg1X60Qbody_0_opt6oz4ft1((&(*w_0).memory_0), newest_0);
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_6 = q_0;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1((&q_0));
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = starQ_1_opeox9hqg(X60Qtmp_6, ((NF64)((*X60Qx_19).sy_0 / (*X60Qx_20).yy_0)));
      if  (X60QcanRaise_1.fld_0) {
        result_3.fld_0 = X60QcanRaise_1.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_13 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(X60QcanRaise_1);
        eQdestroy_1_Ittbaxj1_ans73xenm(a_1);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(q_0);
        exc_0_sysvq0asl = X60QexitExc_13;
        return result_3;}
      ;
      eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(q_0);
      q_0 = X60QcanRaise_1.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1((&X60QcanRaise_1.fld_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(X60QcanRaise_1);}}
  ;
  NI64 X60Qx_21 = len_3_I9rjx431_opt6oz4ft1((*w_0).memory_0);
  {
    NI64 X60Qlf_4 = IL64(0);
    NI64 X60Qii_8 = X60Qlf_4;
    if  (X60Qii_8 < X60Qx_21) {
      while  (NIM_TRUE) {
        {
          {
            Pair_0_opt6oz4ft1* X60Qii_10 = getQ_8_I6dkxpg1X60Qbody_0_opt6oz4ft1((&(*w_0).memory_0), X60Qii_8);
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qii_11 = dot_0_opt6oz4ft1((*X60Qii_10).y_0, q_0);
            if  (X60Qii_11.fld_0) {
              result_3.fld_0 = X60Qii_11.fld_0;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_14 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroy_1_Ittbaxj1_ans73xenm(a_1);
              eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(q_0);
              exc_0_sysvq0asl = X60QexitExc_14;
              return result_3;}
            ;
            Pair_0_opt6oz4ft1* X60Qii_12 = getQ_8_I6dkxpg1X60Qbody_0_opt6oz4ft1((&(*w_0).memory_0), X60Qii_8);
            NF64 X60Qii_13 = ((NF64)(X60Qii_11.fld_1 / (*X60Qii_12).sy_0));
            NF64* X60Qii_14 = getQ_8_Icpmxdm_ans73xenm((&a_1), X60Qii_8);
            Pair_0_opt6oz4ft1* X60Qii_15 = getQ_8_I6dkxpg1X60Qbody_0_opt6oz4ft1((&(*w_0).memory_0), X60Qii_8);
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_5 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1((*X60Qii_15).s_0);
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_16 = starQ_3_opeox9hqg(((NF64)((*X60Qii_14) - X60Qii_13)), X60Qxc_5);
            if  (X60Qii_16.fld_0) {
              result_3.fld_0 = X60Qii_16.fld_0;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_15 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(X60Qii_16);
              eQdestroy_1_Ittbaxj1_ans73xenm(a_1);
              eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(q_0);
              exc_0_sysvq0asl = X60QexitExc_15;
              return result_3;}
            ;
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_7 = q_0;
            eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1((&q_0));
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_8 = X60Qii_16.fld_1;
            eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1((&X60Qii_16.fld_1));
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_2 = plusQ_0_opeox9hqg(X60Qtmp_7, X60Qtmp_8);
            if  (X60QcanRaise_2.fld_0) {
              result_3.fld_0 = X60QcanRaise_2.fld_0;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_16 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(X60QcanRaise_2);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(X60Qii_16);
              eQdestroy_1_Ittbaxj1_ans73xenm(a_1);
              eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(q_0);
              exc_0_sysvq0asl = X60QexitExc_16;
              return result_3;}
            ;
            eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(q_0);
            q_0 = X60QcanRaise_2.fld_1;
            eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1((&X60QcanRaise_2.fld_1));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(X60QcanRaise_2);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(X60Qii_16);}
          X60Qii_8 = ((NI64)(X60Qii_8 + IL64(1)));}
        if (!(X60Qii_8 < X60Qx_21)) break;}}
    ;
    X60Qii_9: ;}
  XC2QXB4Qlx_3: ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_3 = minusQ_7_opeox9hqg(q_0);
  if  (X60QcanRaise_3.fld_0) {
    result_3.fld_0 = X60QcanRaise_3.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_17 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(X60QcanRaise_3);
    eQdestroy_1_Ittbaxj1_ans73xenm(a_1);
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(q_0);
    exc_0_sysvq0asl = X60QexitExc_17;
    return result_3;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_9 = (&result_3.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1((*X60Qlhs_9));
  (*X60Qlhs_9) = X60QcanRaise_3.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1((&X60QcanRaise_3.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_18 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(X60QcanRaise_3);
  eQdestroy_1_Ittbaxj1_ans73xenm(a_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(q_0);
  exc_0_sysvq0asl = X60QexitExc_18;
  return result_3;}
ErrorCode_0_sysvq0asl setOut_0_opt6oz4ft1(Descent_0_opt6oz4ft1* w_1){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_28 = downhill_0_opt6oz4ft1((&(*w_1)));
  if  (X60Qx_28.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_19 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(X60Qx_28);
    exc_0_sysvq0asl = X60QexitExc_19;
    return X60Qx_28.fld_0;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_10 = (&(*w_1).d_0);
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qlhs_11 = X60Qx_28.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1((&X60Qx_28.fld_1));
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1((*X60Qlhs_10));
  (*X60Qlhs_10) = X60Qlhs_11;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qx_29 = dot_0_opt6oz4ft1((*w_1).jac_0, (*w_1).d_0);
  if  (X60Qx_29.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_20 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(X60Qx_28);
    exc_0_sysvq0asl = X60QexitExc_20;
    return X60Qx_29.fld_0;}
  ;
  (*w_1).slope0_0 = X60Qx_29.fld_1;
  {
    if  ((!(0.0 <= (*w_1).slope0_0))) {
      {
        goto X60QL_30;}}
    ;
    {
      NI64 X60Qx_31 = len_3_I9rjx431_opt6oz4ft1((*w_1).memory_0);
      if  ((!(IL64(0) < X60Qx_31))) {
        {
          goto X60QL_30;}}
      ;}
    seq_0_Itlwv63_opt6oz4ft1 X60Qx_32 = newSeqUninit_0_Iv35zjg1X60Qbody_0_opt6oz4ft1(IL64(0));
    seq_0_Itlwv63_opt6oz4ft1* X60Qlhs_12 = (&(*w_1).memory_0);
    eQdestroy_1_Iu0d2ly1_opt6oz4ft1((*X60Qlhs_12));
    (*X60Qlhs_12) = X60Qx_32;
    eQwasMoved_1_Id7s6tv_opt6oz4ft1((&X60Qx_32));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_33 = minusQ_7_opeox9hqg((*w_1).jac_0);
    if  (X60Qx_33.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_21 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(X60Qx_33);
      eQdestroy_1_Iu0d2ly1_opt6oz4ft1(X60Qx_32);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(X60Qx_28);
      exc_0_sysvq0asl = X60QexitExc_21;
      return X60Qx_33.fld_0;}
    ;
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_13 = (&(*w_1).d_0);
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qlhs_14 = X60Qx_33.fld_1;
    eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1((&X60Qx_33.fld_1));
    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1((*X60Qlhs_13));
    (*X60Qlhs_13) = X60Qlhs_14;
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qx_34 = dot_0_opt6oz4ft1((*w_1).jac_0, (*w_1).d_0);
    if  (X60Qx_34.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_22 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(X60Qx_33);
      eQdestroy_1_Iu0d2ly1_opt6oz4ft1(X60Qx_32);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(X60Qx_28);
      exc_0_sysvq0asl = X60QexitExc_22;
      return X60Qx_34.fld_0;}
    ;
    (*w_1).slope0_0 = X60Qx_34.fld_1;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(X60Qx_33);
    eQdestroy_1_Iu0d2ly1_opt6oz4ft1(X60Qx_32);}
  X60QL_30: ;
  if  (0.0 <= (*w_1).slope0_0) {
    {
      (*w_1).why_0 = IL64(5);
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_23 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(X60Qx_28);
      exc_0_sysvq0asl = X60QexitExc_23;
      return IL64(0);}}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_15 = (&(*w_1).x0_0);
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qlhs_16 = (*w_1).x0_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_6 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1((*w_1).x_0);
  (*X60Qlhs_15) = X60Qxc_6;
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(X60Qlhs_16);
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_17 = (&(*w_1).jac0_0);
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qlhs_18 = (*w_1).jac0_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_7 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1((*w_1).jac_0);
  (*X60Qlhs_17) = X60Qxc_7;
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(X60Qlhs_18);
  (*w_1).fun0_0 = (*w_1).fun_0;
  NF64 X60Qx_35;
  if  ((*w_1).nit_0 == IL64(0)) {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_36 = XE2QX88QX99Q_0_opeox9hqg((*w_1).d_0, (*w_1).d_0);
      if  (X60Qx_36.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_24 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(X60Qx_36);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(X60Qx_28);
        exc_0_sysvq0asl = X60QexitExc_24;
        return X60Qx_36.fld_0;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_37 = sqrt_0_funtz6gny(X60Qx_36.fld_1);
      if  (X60Qx_37.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_25 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(X60Qx_37);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(X60Qx_36);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(X60Qx_28);
        exc_0_sysvq0asl = X60QexitExc_25;
        return X60Qx_37.fld_0;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qx_38 = toFloat_0_funtz6gny(X60Qx_37.fld_1);
      if  (X60Qx_38.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_26 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(X60Qx_37);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(X60Qx_36);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(X60Qx_28);
        exc_0_sysvq0asl = X60QexitExc_26;
        return X60Qx_38.fld_0;}
      ;
      X60Qx_35 = ((NF64)(1.0 / X60Qx_38.fld_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(X60Qx_37);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(X60Qx_36);}}
  else {
    {
      X60Qx_35 = 1.0;}}
  ;
  NF64 t_2 = X60Qx_35;
  Search_0_seacgtqit X60Qx_39 = startSearch_0_seacgtqit((*w_1).fun_0, (*w_1).slope0_0, t_2);
  (*w_1).search_0 = X60Qx_39;
  (*w_1).tries_0 = IL64(0);
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_8 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1((*w_1).d_0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_40 = starQ_3_opeox9hqg(t_2, X60Qxc_8);
  if  (X60Qx_40.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_27 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(X60Qx_40);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(X60Qx_28);
    exc_0_sysvq0asl = X60QexitExc_27;
    return X60Qx_40.fld_0;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_19 = X60Qx_40.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1((&X60Qx_40.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_9 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1((*w_1).x0_0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_41 = plusQ_0_opeox9hqg(X60Qxc_9, X60Qtmp_19);
  if  (X60Qx_41.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_28 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(X60Qx_41);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(X60Qx_40);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(X60Qx_28);
    exc_0_sysvq0asl = X60QexitExc_28;
    return X60Qx_41.fld_0;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_20 = (&(*w_1).x_0);
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qlhs_21 = X60Qx_41.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1((&X60Qx_41.fld_1));
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1((*X60Qlhs_20));
  (*X60Qlhs_20) = X60Qlhs_21;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_29 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(X60Qx_41);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(X60Qx_40);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(X60Qx_28);
  exc_0_sysvq0asl = X60QexitExc_29;
  return IL64(0);}
ErrorCode_0_sysvq0asl remember_0_opt6oz4ft1(Descent_0_opt6oz4ft1* w_3, NF64 t_0, NF64 bend_0){
  if  (bend_0 <= ((NF64)(((NF64)(2.220446049250313e-16 * ((NF64)- (*w_3).slope0_0))) * t_0))) {
    {
      return IL64(0);}}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_12 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1((*w_3).jac_0);
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_13 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1((*w_3).jac0_0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm y_0 = minusQ_0_opeox9hqg(X60Qxc_12, X60Qxc_13);
  if  (y_0.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_31 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(y_0);
    exc_0_sysvq0asl = X60QexitExc_31;
    return y_0.fld_0;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_14 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1((*w_3).d_0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_44 = starQ_3_opeox9hqg(t_0, X60Qxc_14);
  if  (X60Qx_44.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_32 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(X60Qx_44);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(y_0);
    exc_0_sysvq0asl = X60QexitExc_32;
    return X60Qx_44.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qx_45 = dot_0_opt6oz4ft1(y_0.fld_1, y_0.fld_1);
  if  (X60Qx_45.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_33 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(X60Qx_44);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(y_0);
    exc_0_sysvq0asl = X60QexitExc_33;
    return X60Qx_45.fld_0;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_27 = X60Qx_44.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1((&X60Qx_44.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_28 = y_0.fld_1;
  add_0_Iao72f9_opt6oz4ft1((&(*w_3).memory_0), (Pair_0_opt6oz4ft1){
    .s_0 = X60Qtmp_27, .y_0 = X60Qtmp_28, .sy_0 = bend_0, .yy_0 = X60Qx_45.fld_1}
  );
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1((&y_0.fld_1));
  NI64 X60Qx_46 = len_3_I9rjx431_opt6oz4ft1((*w_3).memory_0);
  if  ((*w_3).maxcor_0 < X60Qx_46) {
    {
      delete_0_Ifldq781_opt6oz4ft1((&(*w_3).memory_0), IL64(0));}}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_34 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(X60Qx_44);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(y_0);
  exc_0_sysvq0asl = X60QexitExc_34;
  return IL64(0);}
ErrorCode_0_sysvq0asl tell_0_opt6oz4ft1(Descent_0_opt6oz4ft1* w_5, NF64 fun_1, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* jac_0){
  if  ((!((*w_5).why_0 == IL64(0)))) {
    {
      string_0_sysvq0asl X60Qtmp_29;
      {
        Why_0_opt6oz4ft1 eX60Qh_164 = (*w_5).why_0;
        {
          string_0_sysvq0asl resultX60Qh_165;
          nimStrWasMoved((&resultX60Qh_165));
          switch (eX60Qh_164){
            case IL64(0):
            {
              {
                X60Qtmp_29 = (string_0_sysvq0asl){
                  .bytes_0 = 7453010343445493511ull, .more_0 = NIM_NIL}
                ;
                goto returnLabelX60Qh_166;}}
            break;
            case IL64(1):
            {
              {
                X60Qtmp_29 = (string_0_sysvq0asl){
                  .bytes_0 = 8028918818672243966ull, .more_0 = (&strlit_0_I9026662001852400442_opt6oz4ft1)}
                ;
                goto returnLabelX60Qh_166;}}
            break;
            case IL64(2):
            {
              {
                X60Qtmp_29 = (string_0_sysvq0asl){
                  .bytes_0 = 7959380205773550846ull, .more_0 = (&strlit_0_I3098198237225314875_opt6oz4ft1)}
                ;
                goto returnLabelX60Qh_166;}}
            break;
            case IL64(3):
            {
              {
                X60Qtmp_29 = (string_0_sysvq0asl){
                  .bytes_0 = 2334675642021670910ull, .more_0 = (&strlit_0_I641226115955846307_opt6oz4ft1)}
                ;
                goto returnLabelX60Qh_166;}}
            break;
            case IL64(4):
            {
              {
                X60Qtmp_29 = (string_0_sysvq0asl){
                  .bytes_0 = 2334675642021670910ull, .more_0 = (&strlit_0_I3264495198590370288_opt6oz4ft1)}
                ;
                goto returnLabelX60Qh_166;}}
            break;
            case IL64(5):
            {
              {
                X60Qtmp_29 = (string_0_sysvq0asl){
                  .bytes_0 = 2340008645668859646ull, .more_0 = (&strlit_0_I12080595658509995579_opt6oz4ft1)}
                ;
                goto returnLabelX60Qh_166;}}
            break;
            case IL64(6):
            {
              {
                X60Qtmp_29 = (string_0_sysvq0asl){
                  .bytes_0 = 7092454104029425406ull, .more_0 = (&strlit_0_I452835967070164156_opt6oz4ft1)}
                ;
                goto returnLabelX60Qh_166;}}
            break;}
          X60Qtmp_29 = resultX60Qh_165;
          returnLabelX60Qh_166: ;}}
      string_0_sysvq0asl X60Qx_54 = ampQ_3_sysvq0asl((string_0_sysvq0asl){
        .bytes_0 = 8367752345003848958ull, .more_0 = (&strlit_0_I913582335630153699_opt6oz4ft1)}
      , X60Qtmp_29);
      ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qx_54);
      if  (X60QcanRaise_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_35 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        nimStrDestroy(X60Qx_54);
        nimStrDestroy(X60Qtmp_29);
        exc_0_sysvq0asl = X60QexitExc_35;
        return X60QcanRaise_0;}
      ;
      nimStrDestroy(X60Qx_54);
      nimStrDestroy(X60Qtmp_29);}}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_55 = shape_0_bachjlq201(jac_0);
  seq_0_Iotb7mc_alg6wab0a X60Qx_56 = shape_0_bachjlq201((*w_5).x_0);
  NB8 X60Qx_57;
  {
    seq_0_Iotb7mc_alg6wab0a xX60Qh_167 = X60Qx_55;
    seq_0_Iotb7mc_alg6wab0a yX60Qh_168 = X60Qx_56;
    {
      NB8 resultX60Qh_169;
      if  ((!(xX60Qh_167.len_0 == yX60Qh_168.len_0))) {
        {
          X60Qx_57 = NIM_FALSE;
          goto returnLabelX60Qh_178;}}
      ;
      NI64* X60QxX60Qh_170;
      {
        {
          X60QxX60Qh_170 = yX60Qh_168.data_0;
          returnLabelX60Qh_181: ;}}
      NI64* X60QxX60Qh_171;
      {
        {
          X60QxX60Qh_171 = xX60Qh_167.data_0;
          returnLabelX60Qh_184: ;}}
      if  (X60QxX60Qh_170 == X60QxX60Qh_171) {
        {
          X60Qx_57 = NIM_TRUE;
          goto returnLabelX60Qh_178;}}
      ;
      {
        NI64 X60QlfX60Qh_172 = IL64(0);
        NI64 X60QiiX60Qh_173 = X60QlfX60Qh_172;
        if  (X60QiiX60Qh_173 < xX60Qh_167.len_0) {
          while  (NIM_TRUE) {
            {
              {
                NI64* X60QiiX60Qh_174;
                {
                  {
                    X60QiiX60Qh_174 = (&(*(&xX60Qh_167)).data_0[X60QiiX60Qh_173]);
                    returnLabelX60Qh_188: ;}}
                NI64* X60QiiX60Qh_175;
                {
                  {
                    X60QiiX60Qh_175 = (&(*(&yX60Qh_168)).data_0[X60QiiX60Qh_173]);
                    returnLabelX60Qh_192: ;}}
                if  ((!((*X60QiiX60Qh_174) == (*X60QiiX60Qh_175)))) {
                  {
                    X60Qx_57 = NIM_FALSE;
                    goto returnLabelX60Qh_178;}}
                ;}
              X60QiiX60Qh_173 = ((NI64)(X60QiiX60Qh_173 + IL64(1)));}
            if (!(X60QiiX60Qh_173 < xX60Qh_167.len_0)) break;}}
        ;
        X60QiiX60Qh_176: ;}
      XC2QXB4QlxX60Qh_177: ;
      X60Qx_57 = NIM_TRUE;
      returnLabelX60Qh_178: ;}}
  if  ((!X60Qx_57)) {
    {
      seq_0_Iotb7mc_alg6wab0a X60Qx_58 = shape_0_bachjlq201(jac_0);
      string_0_sysvq0asl X60Qdc_3;
      {
        seq_0_Iotb7mc_alg6wab0a xX60Qh_193 = X60Qx_58;
        {
          nimStrWasMoved((&X60Qdc_3));
          openArray_0_Ij9i6zj_alg6wab0a X60QxX60Qh_195;
          {
            {
              NI64* X60QxX60Qh_199;
              {
                {
                  X60QxX60Qh_199 = (*(&xX60Qh_193)).data_0;
                  returnLabelX60Qh_203: ;}}
              X60QxX60Qh_195 = (openArray_0_Ij9i6zj_alg6wab0a){
                .a_0 = X60QxX60Qh_199, .len_0 = (*(&xX60Qh_193)).len_0}
              ;
              returnLabelX60Qh_200: ;}}
          X60Qdc_3 = collectionToString_0_Irkicjn_elef3abwb1(X60QxX60Qh_195, (string_0_sysvq0asl){
            .bytes_0 = 5980162ull, .more_0 = NIM_NIL}
          , (string_0_sysvq0asl){
            .bytes_0 = 23809ull, .more_0 = NIM_NIL}
          );
          returnLabelX60Qh_196: ;}}
      seq_0_Iotb7mc_alg6wab0a X60Qx_59 = shape_0_bachjlq201((*w_5).x_0);
      string_0_sysvq0asl X60Qdc_4;
      {
        seq_0_Iotb7mc_alg6wab0a xX60Qh_204 = X60Qx_59;
        {
          nimStrWasMoved((&X60Qdc_4));
          openArray_0_Ij9i6zj_alg6wab0a X60QxX60Qh_206;
          {
            {
              NI64* X60QxX60Qh_210;
              {
                {
                  X60QxX60Qh_210 = (*(&xX60Qh_204)).data_0;
                  returnLabelX60Qh_214: ;}}
              X60QxX60Qh_206 = (openArray_0_Ij9i6zj_alg6wab0a){
                .a_0 = X60QxX60Qh_210, .len_0 = (*(&xX60Qh_204)).len_0}
              ;
              returnLabelX60Qh_211: ;}}
          X60Qdc_4 = collectionToString_0_Irkicjn_elef3abwb1(X60QxX60Qh_206, (string_0_sysvq0asl){
            .bytes_0 = 5980162ull, .more_0 = NIM_NIL}
          , (string_0_sysvq0asl){
            .bytes_0 = 23809ull, .more_0 = NIM_NIL}
          );
          returnLabelX60Qh_207: ;}}
      NI64 X60Qx_60 = len_4_sysvq0asl(X60Qdc_3);
      NI64 X60Qx_61 = len_4_sysvq0asl(X60Qdc_4);
      string_0_sysvq0asl X60Qdc_5 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qx_60 + X60Qx_61)) + IL64(41))));
      add_2_sysvq0asl((&X60Qdc_5), (string_0_sysvq0asl){
        .bytes_0 = 8367752345003848958ull, .more_0 = (&strlit_0_I8497691869906707868_opt6oz4ft1)}
      );
      add_2_sysvq0asl((&X60Qdc_5), X60Qdc_3);
      add_2_sysvq0asl((&X60Qdc_5), (string_0_sysvq0asl){
        .bytes_0 = 8656028909044772094ull, .more_0 = (&strlit_0_I15470605935285786738_opt6oz4ft1)}
      );
      add_2_sysvq0asl((&X60Qdc_5), X60Qdc_4);
      ErrorCode_0_sysvq0asl X60QcanRaise_1 = fail_0_faignbvsy1(X60Qdc_5);
      if  (X60QcanRaise_1) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_36 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        nimStrDestroy(X60Qdc_5);
        nimStrDestroy(X60Qdc_4);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_59);
        nimStrDestroy(X60Qdc_3);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_58);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_56);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_55);
        exc_0_sysvq0asl = X60QexitExc_36;
        return X60QcanRaise_1;}
      ;
      nimStrDestroy(X60Qdc_5);
      nimStrDestroy(X60Qdc_4);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_59);
      nimStrDestroy(X60Qdc_3);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_58);}}
  ;
  (*w_5).fun_0 = fun_1;
  DType_0_dtyez3dct1 X60Qx_62 = dtype_0_bachjlq201((*w_5).x_0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_63 = astype_0_bachjlq201(jac_0, X60Qx_62, NIM_TRUE);
  if  (X60Qx_63.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_37 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_217 = X60Qx_63.fld_1;
          {
            if  (destX60Qh_217) {
              NB8 X60QxX60Qh_218 = arcDec_0_sysvq0asl((&(*destX60Qh_217).r_00));
              if  (X60QxX60Qh_218) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_217).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_217);}
              ;}
            ;
            returnLabelX60Qh_219: ;}}
        returnLabelX60Qh_216: ;}}
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_56);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_55);
    exc_0_sysvq0asl = X60QexitExc_37;
    return X60Qx_63.fld_0;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_30 = (&(*w_5).jac_0);
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qlhs_31 = X60Qx_63.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_220 = (&X60Qx_63.fld_1);
    {
      (*destX60Qh_220) = NIM_NIL;
      returnLabelX60Qh_221: ;}}
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_222 = (*X60Qlhs_30);
    {
      if  (destX60Qh_222) {
        NB8 X60QxX60Qh_223 = arcDec_0_sysvq0asl((&(*destX60Qh_222).r_00));
        if  (X60QxX60Qh_223) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_222).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_222);}
        ;}
      ;
      returnLabelX60Qh_224: ;}}
  (*X60Qlhs_30) = X60Qlhs_31;
  NI64* X60Qdesugar_0 = (&(*w_5).nfev_0);
  (*X60Qdesugar_0) = ((NI64)((*X60Qdesugar_0) + IL64(1)));
  if  ((*w_5).nfev_0 == IL64(1)) {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm steepest_0 = largest_0_opt6oz4ft1((*w_5).jac_0);
      if  (steepest_0.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_38 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_227 = X60Qx_63.fld_1;
              {
                if  (destX60Qh_227) {
                  NB8 X60QxX60Qh_228 = arcDec_0_sysvq0asl((&(*destX60Qh_227).r_00));
                  if  (X60QxX60Qh_228) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_227).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_227);}
                  ;}
                ;
                returnLabelX60Qh_229: ;}}
            returnLabelX60Qh_226: ;}}
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_56);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_55);
        exc_0_sysvq0asl = X60QexitExc_38;
        return steepest_0.fld_0;}
      ;
      {
        NB8 X60Qx_67 = isNumber_0_seacgtqit(fun_1);
        if  ((!X60Qx_67)) {
          {
            goto X60QL_66;}}
        ;
        {
          NB8 X60Qx_68 = isNumber_0_seacgtqit(steepest_0.fld_1);
          if  (X60Qx_68) {
            {
              goto X60QL_65;}}
          ;}
        X60QL_66: ;
        (*w_5).why_0 = IL64(6);}
      goto X60QL_64;
      X60QL_65: ;
      {
        if  ((!(steepest_0.fld_1 <= (*w_5).gtol_0))) {
          {
            goto X60QL_69;}}
        ;
        (*w_5).why_0 = IL64(1);}
      goto X60QL_64;
      X60QL_69: ;
      {
        ErrorCode_0_sysvq0asl X60QcanRaise_2 = setOut_0_opt6oz4ft1(w_5);
        if  (X60QcanRaise_2) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_39 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_232 = X60Qx_63.fld_1;
                {
                  if  (destX60Qh_232) {
                    NB8 X60QxX60Qh_233 = arcDec_0_sysvq0asl((&(*destX60Qh_232).r_00));
                    if  (X60QxX60Qh_233) {
                      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_232).d_00);
                      deallocFixed_0_sysvq0asl(destX60Qh_232);}
                    ;}
                  ;
                  returnLabelX60Qh_234: ;}}
              returnLabelX60Qh_231: ;}}
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_56);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_55);
          exc_0_sysvq0asl = X60QexitExc_39;
          return X60QcanRaise_2;}
        ;}
      X60QL_64: ;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_40 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_237 = X60Qx_63.fld_1;
            {
              if  (destX60Qh_237) {
                NB8 X60QxX60Qh_238 = arcDec_0_sysvq0asl((&(*destX60Qh_237).r_00));
                if  (X60QxX60Qh_238) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_237).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_237);}
                ;}
              ;
              returnLabelX60Qh_239: ;}}
          returnLabelX60Qh_236: ;}}
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_56);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_55);
      exc_0_sysvq0asl = X60QexitExc_40;
      return IL64(0);}}
  ;
  NF64 t_3 = (*w_5).search_0.t_0;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm slopeHere_1 = dot_0_opt6oz4ft1((*w_5).jac_0, (*w_5).d_0);
  if  (slopeHere_1.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_41 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_242 = X60Qx_63.fld_1;
          {
            if  (destX60Qh_242) {
              NB8 X60QxX60Qh_243 = arcDec_0_sysvq0asl((&(*destX60Qh_242).r_00));
              if  (X60QxX60Qh_243) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_242).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_242);}
              ;}
            ;
            returnLabelX60Qh_244: ;}}
        returnLabelX60Qh_241: ;}}
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_56);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_55);
    exc_0_sysvq0asl = X60QexitExc_41;
    return slopeHere_1.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qx_70;
  {
    Descent_0_opt6oz4ft1* wX60Qh_245 = (&(*w_5));
    NF64 slopeHereX60Qh_248 = slopeHere_1.fld_1;
    {
      X60Qx_70.fld_0 = IL64(0);
      X60Qx_70.fld_1 = fun_1;
      DType_0_dtyez3dct1 X60QxX60Qh_250 = dtype_0_bachjlq201((*wX60Qh_245).x_0);
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46loatX49nfoX2e0X2elimlgyv5e1_con0ljxz8 X60QxX60Qh_251 = finfo_0_limlgyv5e1(X60QxX60Qh_250);
      if  (X60QxX60Qh_251.fld_0) {
        X60Qx_70.fld_0 = X60QxX60Qh_251.fld_0;
        goto returnLabelX60Qh_258;}
      ;
      NF64 digitsX60Qh_252 = X60QxX60Qh_251.fld_1.eps_0;
      {
        if  ((!(1e-10 < digitsX60Qh_252))) {
          {
            goto X60QLX60Qh_257;}}
        ;
        {
          NF64 X60QxX60Qh_253 = abs_1_sysvq0asl(((NF64)(fun_1 - (*wX60Qh_245).fun0_0)));
          NF64 X60QxX60Qh_254 = abs_1_sysvq0asl(fun_1);
          NF64 X60QxX60Qh_255 = abs_1_sysvq0asl((*wX60Qh_245).fun0_0);
          NF64 X60QxX60Qh_256 = max_5_sysvq0asl(X60QxX60Qh_254, X60QxX60Qh_255);
          if  ((!(X60QxX60Qh_253 <= ((NF64)(((NF64)(16.0 * digitsX60Qh_252)) * X60QxX60Qh_256))))) {
            {
              goto X60QLX60Qh_257;}}
          ;}
        X60Qx_70.fld_1 = ((NF64)((*wX60Qh_245).fun0_0 + ((NF64)(((NF64)(t_3 * ((NF64)((*wX60Qh_245).slope0_0 + slopeHereX60Qh_248)))) / 2.0))));}
      X60QLX60Qh_257: ;
      returnLabelX60Qh_258: ;}}
  if  (X60Qx_70.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_42 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_261 = X60Qx_63.fld_1;
          {
            if  (destX60Qh_261) {
              NB8 X60QxX60Qh_262 = arcDec_0_sysvq0asl((&(*destX60Qh_261).r_00));
              if  (X60QxX60Qh_262) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_261).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_261);}
              ;}
            ;
            returnLabelX60Qh_263: ;}}
        returnLabelX60Qh_260: ;}}
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_56);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_55);
    exc_0_sysvq0asl = X60QexitExc_42;
    return X60Qx_70.fld_0;}
  ;
  (*w_5).fun_0 = X60Qx_70.fld_1;
  tell_0_seacgtqit((&(*w_5).search_0), (*w_5).fun_0, slopeHere_1.fld_1);
  NI64* X60Qdesugar_1 = (&(*w_5).tries_0);
  (*X60Qdesugar_1) = ((NI64)((*X60Qdesugar_1) + IL64(1)));
  if  ((!(*w_5).search_0.done_0)) {
    {
      if  ((*w_5).maxls_0 <= (*w_5).tries_0) {
        {
          ErrorCode_0_sysvq0asl X60QcanRaise_3;
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60QlhsX60Qh_265 = (&(*w_5).x_0);
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60QlhsX60Qh_266 = (*w_5).x_0;
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60QxcX60Qh_267;
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* srcX60Qh_277 = (*w_5).x0_0;
                {
                  if  (srcX60Qh_277) {
                    arcInc_0_sysvq0asl((&(*srcX60Qh_277).r_00));}
                  ;
                  X60QxcX60Qh_267 = srcX60Qh_277;
                  returnLabelX60Qh_279: ;}}
              (*X60QlhsX60Qh_265) = X60QxcX60Qh_267;
              {
                {
                  if  (X60QlhsX60Qh_266) {
                    NB8 X60QxX60Qh_281 = arcDec_0_sysvq0asl((&(*X60QlhsX60Qh_266).r_00));
                    if  (X60QxX60Qh_281) {
                      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*X60QlhsX60Qh_266).d_00);
                      deallocFixed_0_sysvq0asl(X60QlhsX60Qh_266);}
                    ;}
                  ;
                  returnLabelX60Qh_282: ;}}
              (*w_5).fun_0 = (*w_5).fun0_0;
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60QlhsX60Qh_268 = (&(*w_5).jac_0);
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60QlhsX60Qh_269 = (*w_5).jac_0;
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60QxcX60Qh_270;
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* srcX60Qh_283 = (*w_5).jac0_0;
                {
                  if  (srcX60Qh_283) {
                    arcInc_0_sysvq0asl((&(*srcX60Qh_283).r_00));}
                  ;
                  X60QxcX60Qh_270 = srcX60Qh_283;
                  returnLabelX60Qh_285: ;}}
              (*X60QlhsX60Qh_268) = X60QxcX60Qh_270;
              {
                {
                  if  (X60QlhsX60Qh_269) {
                    NB8 X60QxX60Qh_287 = arcDec_0_sysvq0asl((&(*X60QlhsX60Qh_269).r_00));
                    if  (X60QxX60Qh_287) {
                      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*X60QlhsX60Qh_269).d_00);
                      deallocFixed_0_sysvq0asl(X60QlhsX60Qh_269);}
                    ;}
                  ;
                  returnLabelX60Qh_288: ;}}
              NI64 X60QxX60Qh_271;
              {
                {
                  X60QxX60Qh_271 = (*w_5).memory_0.len_0;
                  returnLabelX60Qh_291: ;}}
              if  (X60QxX60Qh_271 == IL64(0)) {
                {
                  (*w_5).why_0 = IL64(5);}}
              else {
                {
                  seq_0_Itlwv63_opt6oz4ft1 X60QxX60Qh_272 = newSeqUninit_0_Iv35zjg1X60Qbody_0_opt6oz4ft1(IL64(0));
                  seq_0_Itlwv63_opt6oz4ft1* X60QlhsX60Qh_273 = (&(*w_5).memory_0);
                  {
                    seq_0_Itlwv63_opt6oz4ft1 sX60Qh_292 = (*X60QlhsX60Qh_273);
                    {
                      if  ((!(sX60Qh_292.data_0 == NIM_NIL))) {
                        {
                          NI64 iX60Qh_293 = IL64(0);
                          if  (iX60Qh_293 < sX60Qh_292.len_0) {
                            while  (NIM_TRUE) {
                              {
                                eQdestroyQ_SX50airX2e0X2eopt6oz4ft1_0_opt6oz4ft1((&sX60Qh_292.data_0[iX60Qh_293]));
                                iX60Qh_293 = ((NI64)(iX60Qh_293 + IL64(1)));}
                              if (!(iX60Qh_293 < sX60Qh_292.len_0)) break;}}
                          ;
                          XC2QXB4QlxX60Qh_294: ;
                          NB8 fencedX60Qh_295 = seqFenceEnter_0_Ia3fbhk1_opt6oz4ft1();
                          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_292.data_0)));
                          seqFenceExit_0_sysvq0asl(fencedX60Qh_295);}}
                      ;
                      returnLabelX60Qh_296: ;}}
                  (*X60QlhsX60Qh_273) = X60QxX60Qh_272;
                  eQwasMoved_1_Id7s6tv_opt6oz4ft1((&X60QxX60Qh_272));
                  ErrorCode_0_sysvq0asl X60QcanRaiseX60Qh_274 = setOut_0_opt6oz4ft1(w_5);
                  if  (X60QcanRaiseX60Qh_274) {
                    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_275 = exc_0_sysvq0asl;
                    exc_0_sysvq0asl = NIM_NIL;
                    eQdestroy_1_Iu0d2ly1_opt6oz4ft1(X60QxX60Qh_272);
                    exc_0_sysvq0asl = X60QexitExcX60Qh_275;
                    X60QcanRaise_3 = X60QcanRaiseX60Qh_274;
                    goto returnLabelX60Qh_276;}
                  ;
                  eQdestroy_1_Iu0d2ly1_opt6oz4ft1(X60QxX60Qh_272);}}
              ;
              X60QcanRaise_3 = IL64(0);
              returnLabelX60Qh_276: ;}}
          if  (X60QcanRaise_3) {
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_43 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(X60Qx_63);
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_56);
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_55);
            exc_0_sysvq0asl = X60QexitExc_43;
            return X60QcanRaise_3;}
          ;}}
      else {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_15 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1((*w_5).d_0);
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_71 = starQ_3_opeox9hqg((*w_5).search_0.t_0, X60Qxc_15);
          if  (X60Qx_71.fld_0) {
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_44 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(X60Qx_71);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(X60Qx_63);
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_56);
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_55);
            exc_0_sysvq0asl = X60QexitExc_44;
            return X60Qx_71.fld_0;}
          ;
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_32 = X60Qx_71.fld_1;
          eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1((&X60Qx_71.fld_1));
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_16 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1((*w_5).x0_0);
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_72 = plusQ_0_opeox9hqg(X60Qxc_16, X60Qtmp_32);
          if  (X60Qx_72.fld_0) {
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_45 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(X60Qx_72);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(X60Qx_71);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(X60Qx_63);
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_56);
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_55);
            exc_0_sysvq0asl = X60QexitExc_45;
            return X60Qx_72.fld_0;}
          ;
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_33 = (&(*w_5).x_0);
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qlhs_34 = X60Qx_72.fld_1;
          eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1((&X60Qx_72.fld_1));
          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1((*X60Qlhs_33));
          (*X60Qlhs_33) = X60Qlhs_34;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(X60Qx_72);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(X60Qx_71);}}
      ;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_46 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(X60Qx_63);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_56);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_55);
      exc_0_sysvq0asl = X60QexitExc_46;
      return IL64(0);}}
  ;
  NI64* X60Qdesugar_2 = (&(*w_5).nit_0);
  (*X60Qdesugar_2) = ((NI64)((*X60Qdesugar_2) + IL64(1)));
  if  ((*w_5).maxiter_0 <= (*w_5).nit_0) {
    {
      (*w_5).why_0 = IL64(3);}}
  else {
    {
      if  ((*w_5).maxfun_0 < (*w_5).nfev_0) {
        {
          (*w_5).why_0 = IL64(4);}}
      else {
        {
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qx_73 = largest_0_opt6oz4ft1((*w_5).jac_0);
          if  (X60Qx_73.fld_0) {
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_47 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(X60Qx_63);
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_56);
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_55);
            exc_0_sysvq0asl = X60QexitExc_47;
            return X60Qx_73.fld_0;}
          ;
          if  (X60Qx_73.fld_1 <= (*w_5).gtol_0) {
            {
              (*w_5).why_0 = IL64(1);}}
          else {
            {
              NF64 X60Qx_74 = abs_1_sysvq0asl((*w_5).fun0_0);
              NF64 X60Qx_75 = abs_1_sysvq0asl((*w_5).fun_0);
              NF64 X60Qx_76 = max_5_sysvq0asl(X60Qx_74, X60Qx_75);
              NF64 X60Qx_77 = max_5_sysvq0asl(X60Qx_76, 1.0);
              if  (((NF64)((*w_5).fun0_0 - (*w_5).fun_0)) <= ((NF64)((*w_5).ftol_0 * X60Qx_77))) {
                {
                  (*w_5).why_0 = IL64(2);}}
              else {
                {
                  ErrorCode_0_sysvq0asl X60QcanRaise_4 = remember_0_opt6oz4ft1(w_5, t_3, ((NF64)(((NF64)(slopeHere_1.fld_1 - (*w_5).slope0_0)) * t_3)));
                  if  (X60QcanRaise_4) {
                    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_48 = exc_0_sysvq0asl;
                    exc_0_sysvq0asl = NIM_NIL;
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(X60Qx_63);
                    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_56);
                    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_55);
                    exc_0_sysvq0asl = X60QexitExc_48;
                    return X60QcanRaise_4;}
                  ;
                  ErrorCode_0_sysvq0asl X60QcanRaise_5 = setOut_0_opt6oz4ft1(w_5);
                  if  (X60QcanRaise_5) {
                    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_49 = exc_0_sysvq0asl;
                    exc_0_sysvq0asl = NIM_NIL;
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(X60Qx_63);
                    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_56);
                    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_55);
                    exc_0_sysvq0asl = X60QexitExc_49;
                    return X60QcanRaise_5;}
                  ;}}
              ;}}
          ;}}
      ;}}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_50 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(X60Qx_63);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_56);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_55);
  exc_0_sysvq0asl = X60QexitExc_50;
  return IL64(0);}
NB8 success_0_opt6oz4ft1(Descent_0_opt6oz4ft1* w_6){
  NB8 result_8;
  NB8 X60Qx_78;
  if  ((*w_6).why_0 == IL64(1)) {
    {
      X60Qx_78 = NIM_TRUE;}}
  else {
    {
      X60Qx_78 = ((*w_6).why_0 == IL64(2));}}
  ;
  result_8 = X60Qx_78;
  return result_8;}
static inline seq_0_Itlwv63_opt6oz4ft1 newSeqUninit_0_Iv35zjg1X60Qbody_0_opt6oz4ft1(NI64 sizeX60Qb_2){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Itlwv63_opt6oz4ft1 result_10;
  if  (sizeX60Qb_2 == IL64(0)) {
    result_10 = (seq_0_Itlwv63_opt6oz4ft1){
      .len_0 = sizeX60Qb_2, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_0;
    {
      {
        NI64 X60QconstRefTempX60Qh_299;
        LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qb_2, sizeof(Pair_0_opt6oz4ft1), &X60QconstRefTempX60Qh_299);
        memSize_0 = X60QconstRefTempX60Qh_299;
        if  (LENGC_OVF_) {
          goto XC2QXB4QctX60Qh_301;}
        ;
        XC2QXB4QczX60Qh_300: ;
        if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qb_2))) {
          goto XC2QXB4QceX60Qh_302;}
        ;
        XC2QXB4QctX60Qh_301: ;
        {
          memSize_0 = ((NI64)IL64(9223372036854775807));}
        XC2QXB4QceX60Qh_302: ;
        returnLabelX60Qh_303: ;}}
    void* X60Qx_79 = alloc_1_sysvq0asl(memSize_0);
    result_10 = (seq_0_Itlwv63_opt6oz4ft1){
      .len_0 = sizeX60Qb_2, .data_0 = ((Pair_0_opt6oz4ft1*)X60Qx_79)}
    ;
    if  ((!(result_10.data_0 == NIM_NIL))) {
      string_0_sysvq0asl X60Qx_80 = (string_0_sysvq0asl){
        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
      ;}
    else {
      result_10.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_0);}
    ;}
  ;
  return result_10;}
static inline NI64 len_3_I9rjx431_opt6oz4ft1(seq_0_Itlwv63_opt6oz4ft1 s_6){
  NI64 result_12;
  result_12 = s_6.len_0;
  return result_12;}
seq_0_Izimvvd1_ans73xenm newSeq_1_I8d2i0y1X60Qbody_0_opt6oz4ft1(NI64 sizeX60Qb_4){
  seq_0_Izimvvd1_ans73xenm result_14;
  if  (sizeX60Qb_4 == IL64(0)) {
    result_14 = (seq_0_Izimvvd1_ans73xenm){
      .len_0 = sizeX60Qb_4, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_1 = memSizeInBytes_0_I9xmoo4_ans73xenm(sizeX60Qb_4);
    void* X60Qx_81 = alloc_1_sysvq0asl(memSize_1);
    result_14 = (seq_0_Izimvvd1_ans73xenm){
      .len_0 = sizeX60Qb_4, .data_0 = ((NF64*)X60Qx_81)}
    ;
    if  ((!(result_14.data_0 == NIM_NIL))) {
      NI64 i_5 = IL64(0);
      if  (i_5 < sizeX60Qb_4) {
        while  (NIM_TRUE) {
          result_14.data_0[i_5] = ((NF64)0.0);
          i_5 = ((NI64)(i_5 + IL64(1)));
          if (!(i_5 < sizeX60Qb_4)) break;}}
      ;
      XC2QXB4Qlx_1: ;}
    else {
      result_14.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_1);}
    ;}
  ;
  return result_14;}
static inline Pair_0_opt6oz4ft1* getQ_8_I6dkxpg1X60Qbody_0_opt6oz4ft1(seq_0_Itlwv63_opt6oz4ft1* sX60Qb_7, NI64 iX60Qb_6){
  Pair_0_opt6oz4ft1* result_17;
  result_17 = (&(*sX60Qb_7).data_0[iX60Qb_6]);
  return result_17;}
static inline void add_0_Iao72f9_opt6oz4ft1(seq_0_Itlwv63_opt6oz4ft1* s_10, Pair_0_opt6oz4ft1 elem_3){
  NB8 LENGC_OVF_ = NIM_FALSE;
  NB8 fenced_0;
  {
    {
      fenced_0 = NIM_FALSE;
      returnLabelX60Qh_330: ;}}
  NI64 L_0 = (*s_10).len_0;
  {
    NI64 X60Qx_84;
    {
      seq_0_Itlwv63_opt6oz4ft1 sX60Qh_331 = (*s_10);
      {
        if  ((!(sX60Qh_331.data_0 == NIM_NIL))) {
          {
            NI64 X60QxX60Qh_334 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_331.data_0)));
            X60Qx_84 = X60QxX60Qh_334;}}
        else {
          {
            X60Qx_84 = IL64(0);}}
        ;
        returnLabelX60Qh_335: ;}}
    if  ((!(X60Qx_84 < ((NI64)(((NI64)(L_0 * sizeof(Pair_0_opt6oz4ft1))) + sizeof(Pair_0_opt6oz4ft1)))))) {
      goto X60QL_83;}
    ;
    {
      NB8 X60Qx_85;
      {
        {
          NI64 X60QxX60Qh_339;
          {
            seq_0_Itlwv63_opt6oz4ft1 sX60Qh_346 = (*s_10);
            {
              if  ((!(sX60Qh_346.data_0 == NIM_NIL))) {
                {
                  NI64 X60QxX60Qh_349 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_346.data_0)));
                  X60QxX60Qh_339 = X60QxX60Qh_349;}}
              else {
                {
                  X60QxX60Qh_339 = IL64(0);}}
              ;
              returnLabelX60Qh_350: ;}}
          NI64 oldCapX60Qh_340 = ((NI64)_Qlengc_sdiv64(X60QxX60Qh_339, sizeof(Pair_0_opt6oz4ft1)));
          NI64 newCapX60Qh_341 = recalcCap_0_sysvq0asl(oldCapX60Qh_340, IL64(1));
          NI64 memSizeX60Qh_342;
          {
            {
              NI64 X60QconstRefTempX60Qh_353;
              LENGC_OVF_ = __builtin_mul_overflow(newCapX60Qh_341, sizeof(Pair_0_opt6oz4ft1), &X60QconstRefTempX60Qh_353);
              memSizeX60Qh_342 = X60QconstRefTempX60Qh_353;
              if  (LENGC_OVF_) {
                goto XC2QXB4QctX60Qh_355;}
              ;
              XC2QXB4QczX60Qh_354: ;
              if  ((!(((NI64)IL64(4611686018427387903)) < newCapX60Qh_341))) {
                goto XC2QXB4QceX60Qh_356;}
              ;
              XC2QXB4QctX60Qh_355: ;
              {
                memSizeX60Qh_342 = ((NI64)IL64(9223372036854775807));}
              XC2QXB4QceX60Qh_356: ;
              returnLabelX60Qh_357: ;}}
          void* X60QxX60Qh_343 = realloc_1_sysvq0asl(((void*)((void*)(*s_10).data_0)), memSizeX60Qh_342);
          Pair_0_opt6oz4ft1* pX60Qh_344 = ((Pair_0_opt6oz4ft1*)X60QxX60Qh_343);
          if  (pX60Qh_344 == NIM_NIL) {
            oomHandler_0_sysvq0asl(memSizeX60Qh_342);
            X60Qx_85 = NIM_FALSE;}
          else {
            (*s_10).data_0 = pX60Qh_344;
            X60Qx_85 = NIM_TRUE;}
          ;
          returnLabelX60Qh_345: ;}}
      if  (X60Qx_85) {
        goto X60QL_83;}
      ;}
    seqFenceExit_0_sysvq0asl(fenced_0);
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_360 = (*(&elem_3)).y_0;
          {
            if  (destX60Qh_360) {
              NB8 X60QxX60Qh_361 = arcDec_0_sysvq0asl((&(*destX60Qh_360).r_00));
              if  (X60QxX60Qh_361) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_360).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_360);}
              ;}
            ;
            returnLabelX60Qh_362: ;}}
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_363 = (*(&elem_3)).s_0;
          {
            if  (destX60Qh_363) {
              NB8 X60QxX60Qh_364 = arcDec_0_sysvq0asl((&(*destX60Qh_363).r_00));
              if  (X60QxX60Qh_364) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_363).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_363);}
              ;}
            ;
            returnLabelX60Qh_365: ;}}
        returnLabelX60Qh_359: ;}}}
  goto X60QL_82;
  X60QL_83: ;
  {
    (*s_10).data_0[L_0] = elem_3;
    NI64* X60Qdesugar_3 = (&(*s_10).len_0);
    (*X60Qdesugar_3) = ((NI64)((*X60Qdesugar_3) + IL64(1)));
    seqFenceExit_0_sysvq0asl(fenced_0);}
  X60QL_82: ;}
void delete_0_Ifldq781_opt6oz4ft1(seq_0_Itlwv63_opt6oz4ft1* s_12, NI64 idx_1){
  if  ((!(IL64(0) <= idx_1))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I18370229997927661597_opt6oz4ft1)}
    );}
  ;
  if  ((!(idx_1 < (*s_12).len_0))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I8657201316745101600_opt6oz4ft1)}
    );}
  ;
  {
    {
      NI64 LX60Qh_376 = (*s_12).len_0;
      {
        Pair_0_opt6oz4ft1* destX60Qh_381 = (&(*s_12).data_0[idx_1]);
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_383 = (*destX60Qh_381).y_0;
            {
              if  (destX60Qh_383) {
                NB8 X60QxX60Qh_384 = arcDec_0_sysvq0asl((&(*destX60Qh_383).r_00));
                if  (X60QxX60Qh_384) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_383).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_383);}
                ;}
              ;
              returnLabelX60Qh_385: ;}}
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_386 = (*destX60Qh_381).s_0;
            {
              if  (destX60Qh_386) {
                NB8 X60QxX60Qh_387 = arcDec_0_sysvq0asl((&(*destX60Qh_386).r_00));
                if  (X60QxX60Qh_387) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_386).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_386);}
                ;}
              ;
              returnLabelX60Qh_388: ;}}
          returnLabelX60Qh_382: ;}}
      NI64 iX60Qh_377 = idx_1;
      if  (iX60Qh_377 < ((NI64)(LX60Qh_376 - IL64(1)))) {
        while  (NIM_TRUE) {
          (*s_12).data_0[iX60Qh_377] = (*s_12).data_0[((NI64)(iX60Qh_377 + IL64(1)))];
          iX60Qh_377 = ((NI64)(iX60Qh_377 + IL64(1)));
          if (!(iX60Qh_377 < ((NI64)(LX60Qh_376 - IL64(1))))) break;}}
      ;
      XC2QXB4QlxX60Qh_378: ;
      NI64* X60QdesugarX60Qh_379 = (&(*s_12).len_0);
      (*X60QdesugarX60Qh_379) = ((NI64)((*X60QdesugarX60Qh_379) - IL64(1)));
      returnLabelX60Qh_380: ;}}}
static inline NB8 seqFenceEnter_0_Ia3fbhk1_opt6oz4ft1(void){
  NB8 result_26;
  result_26 = NIM_FALSE;
  return result_26;}
void eQdestroy_1_Iu0d2ly1_opt6oz4ft1(seq_0_Itlwv63_opt6oz4ft1 s_33){
  if  ((!(s_33.data_0 == NIM_NIL))) {
    {
      NI64 i_15 = IL64(0);
      if  (i_15 < s_33.len_0) {
        while  (NIM_TRUE) {
          {
            {
              Pair_0_opt6oz4ft1* destX60Qh_446 = (&s_33.data_0[i_15]);
              {
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_448 = (*destX60Qh_446).y_0;
                  {
                    if  (destX60Qh_448) {
                      NB8 X60QxX60Qh_449 = arcDec_0_sysvq0asl((&(*destX60Qh_448).r_00));
                      if  (X60QxX60Qh_449) {
                        eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_448).d_00);
                        deallocFixed_0_sysvq0asl(destX60Qh_448);}
                      ;}
                    ;
                    returnLabelX60Qh_450: ;}}
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_451 = (*destX60Qh_446).s_0;
                  {
                    if  (destX60Qh_451) {
                      NB8 X60QxX60Qh_452 = arcDec_0_sysvq0asl((&(*destX60Qh_451).r_00));
                      if  (X60QxX60Qh_452) {
                        eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_451).d_00);
                        deallocFixed_0_sysvq0asl(destX60Qh_451);}
                      ;}
                    ;
                    returnLabelX60Qh_453: ;}}
                returnLabelX60Qh_447: ;}}
            i_15 = ((NI64)(i_15 + IL64(1)));}
          if (!(i_15 < s_33.len_0)) break;}}
      ;
      XC2QXB4Qlx_1: ;
      NB8 fenced_1;
      {
        {
          fenced_1 = NIM_FALSE;
          returnLabelX60Qh_455: ;}}
      dealloc_1_sysvq0asl(((void*)((void*)s_33.data_0)));
      seqFenceExit_0_sysvq0asl(fenced_1);}}
  ;}
static inline void eQwasMoved_1_Id7s6tv_opt6oz4ft1(seq_0_Itlwv63_opt6oz4ft1* s_34){
  (*s_34).len_0 = IL64(0);
  (*s_34).data_0 = NIM_NIL;}
void eQdestroyQ_SX50airX2e0X2eopt6oz4ft1_0_opt6oz4ft1(Pair_0_opt6oz4ft1* dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_565 = (*dest_0).y_0;
    {
      if  (destX60Qh_565) {
        NB8 X60QxX60Qh_566 = arcDec_0_sysvq0asl((&(*destX60Qh_565).r_00));
        if  (X60QxX60Qh_566) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_565).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_565);}
        ;}
      ;
      returnLabelX60Qh_567: ;}}
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_568 = (*dest_0).s_0;
    {
      if  (destX60Qh_568) {
        NB8 X60QxX60Qh_569 = arcDec_0_sysvq0asl((&(*destX60Qh_568).r_00));
        if  (X60QxX60Qh_569) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_568).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_568);}
        ;}
      ;
      returnLabelX60Qh_570: ;}}}
void eQdestroyQ_SX44escentX2e0X2eopt6oz4ft1_0_opt6oz4ft1(Descent_0_opt6oz4ft1* dest_0){
  {
    seq_0_Itlwv63_opt6oz4ft1 sX60Qh_605 = (*dest_0).memory_0;
    {
      if  ((!(sX60Qh_605.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_606 = IL64(0);
          if  (iX60Qh_606 < sX60Qh_605.len_0) {
            while  (NIM_TRUE) {
              {
                {
                  Pair_0_opt6oz4ft1* destX60Qh_610 = (&sX60Qh_605.data_0[iX60Qh_606]);
                  {
                    {
                      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_612 = (*destX60Qh_610).y_0;
                      {
                        if  (destX60Qh_612) {
                          NB8 X60QxX60Qh_613 = arcDec_0_sysvq0asl((&(*destX60Qh_612).r_00));
                          if  (X60QxX60Qh_613) {
                            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_612).d_00);
                            deallocFixed_0_sysvq0asl(destX60Qh_612);}
                          ;}
                        ;
                        returnLabelX60Qh_614: ;}}
                    {
                      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_615 = (*destX60Qh_610).s_0;
                      {
                        if  (destX60Qh_615) {
                          NB8 X60QxX60Qh_616 = arcDec_0_sysvq0asl((&(*destX60Qh_615).r_00));
                          if  (X60QxX60Qh_616) {
                            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_615).d_00);
                            deallocFixed_0_sysvq0asl(destX60Qh_615);}
                          ;}
                        ;
                        returnLabelX60Qh_617: ;}}
                    returnLabelX60Qh_611: ;}}
                iX60Qh_606 = ((NI64)(iX60Qh_606 + IL64(1)));}
              if (!(iX60Qh_606 < sX60Qh_605.len_0)) break;}}
          ;
          XC2QXB4QlxX60Qh_607: ;
          NB8 fencedX60Qh_608;
          {
            {
              fencedX60Qh_608 = NIM_FALSE;
              returnLabelX60Qh_619: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_605.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_608);}}
      ;
      returnLabelX60Qh_609: ;}}
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_620 = (*dest_0).d_0;
    {
      if  (destX60Qh_620) {
        NB8 X60QxX60Qh_621 = arcDec_0_sysvq0asl((&(*destX60Qh_620).r_00));
        if  (X60QxX60Qh_621) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_620).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_620);}
        ;}
      ;
      returnLabelX60Qh_622: ;}}
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_623 = (*dest_0).jac0_0;
    {
      if  (destX60Qh_623) {
        NB8 X60QxX60Qh_624 = arcDec_0_sysvq0asl((&(*destX60Qh_623).r_00));
        if  (X60QxX60Qh_624) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_623).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_623);}
        ;}
      ;
      returnLabelX60Qh_625: ;}}
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_626 = (*dest_0).x0_0;
    {
      if  (destX60Qh_626) {
        NB8 X60QxX60Qh_627 = arcDec_0_sysvq0asl((&(*destX60Qh_626).r_00));
        if  (X60QxX60Qh_627) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_626).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_626);}
        ;}
      ;
      returnLabelX60Qh_628: ;}}
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_629 = (*dest_0).jac_0;
    {
      if  (destX60Qh_629) {
        NB8 X60QxX60Qh_630 = arcDec_0_sysvq0asl((&(*destX60Qh_629).r_00));
        if  (X60QxX60Qh_630) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_629).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_629);}
        ;}
      ;
      returnLabelX60Qh_631: ;}}
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_632 = (*dest_0).x_0;
    {
      if  (destX60Qh_632) {
        NB8 X60QxX60Qh_633 = arcDec_0_sysvq0asl((&(*destX60Qh_632).r_00));
        if  (X60QxX60Qh_633) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_632).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_632);}
        ;}
      ;
      returnLabelX60Qh_634: ;}}}
void eQwasmovedQ_SX44escentX2e0X2eopt6oz4ft1_0_opt6oz4ft1(Descent_0_opt6oz4ft1* dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_635 = (&(*dest_0).x_0);
    {
      (*destX60Qh_635) = NIM_NIL;
      returnLabelX60Qh_636: ;}}
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_637 = (&(*dest_0).jac_0);
    {
      (*destX60Qh_637) = NIM_NIL;
      returnLabelX60Qh_638: ;}}
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_639 = (&(*dest_0).x0_0);
    {
      (*destX60Qh_639) = NIM_NIL;
      returnLabelX60Qh_640: ;}}
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_641 = (&(*dest_0).jac0_0);
    {
      (*destX60Qh_641) = NIM_NIL;
      returnLabelX60Qh_642: ;}}
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_643 = (&(*dest_0).d_0);
    {
      (*destX60Qh_643) = NIM_NIL;
      returnLabelX60Qh_644: ;}}
  {
    seq_0_Itlwv63_opt6oz4ft1* sX60Qh_645 = (&(*dest_0).memory_0);
    {
      (*sX60Qh_645).len_0 = IL64(0);
      (*sX60Qh_645).data_0 = NIM_NIL;
      returnLabelX60Qh_646: ;}}}
void eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0){
  if  (dest_0) {
    NB8 X60Qx_129 = arcDec_0_sysvq0asl((&(*dest_0).r_00));
    if  (X60Qx_129) {
      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*dest_0).d_00);
      deallocFixed_0_sysvq0asl(dest_0);}
    ;}
  ;}
void eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** dest_0){
  (*dest_0) = NIM_NIL;}
X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* src_0){
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0;
  if  (src_0) {
    arcInc_0_sysvq0asl((&(*src_0).r_00));}
  ;
  dest_0 = src_0;
  return dest_0;}
string_0_sysvq0asl X60Qdollar_0_ISX57hyX2e0X2eopt6oz4ft1_opt6oz4ft1(Why_0_opt6oz4ft1 e_0){
  string_0_sysvq0asl result_0;
  nimStrWasMoved((&result_0));
  switch (e_0){
    case IL64(0):
    {
      {
        return (string_0_sysvq0asl){
          .bytes_0 = 7453010343445493511ull, .more_0 = NIM_NIL}
        ;}}
    break;
    case IL64(1):
    {
      {
        return (string_0_sysvq0asl){
          .bytes_0 = 8028918818672243966ull, .more_0 = (&strlit_0_I9026662001852400442_opt6oz4ft1)}
        ;}}
    break;
    case IL64(2):
    {
      {
        return (string_0_sysvq0asl){
          .bytes_0 = 7959380205773550846ull, .more_0 = (&strlit_0_I3098198237225314875_opt6oz4ft1)}
        ;}}
    break;
    case IL64(3):
    {
      {
        return (string_0_sysvq0asl){
          .bytes_0 = 2334675642021670910ull, .more_0 = (&strlit_0_I641226115955846307_opt6oz4ft1)}
        ;}}
    break;
    case IL64(4):
    {
      {
        return (string_0_sysvq0asl){
          .bytes_0 = 2334675642021670910ull, .more_0 = (&strlit_0_I3264495198590370288_opt6oz4ft1)}
        ;}}
    break;
    case IL64(5):
    {
      {
        return (string_0_sysvq0asl){
          .bytes_0 = 2340008645668859646ull, .more_0 = (&strlit_0_I12080595658509995579_opt6oz4ft1)}
        ;}}
    break;
    case IL64(6):
    {
      {
        return (string_0_sysvq0asl){
          .bytes_0 = 7092454104029425406ull, .more_0 = (&strlit_0_I452835967070164156_opt6oz4ft1)}
        ;}}
    break;}
  return result_0;}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_802 = dest_0.fld_1;
    {
      if  (destX60Qh_802) {
        NB8 X60QxX60Qh_803 = arcDec_0_sysvq0asl((&(*destX60Qh_802).r_00));
        if  (X60QxX60Qh_803) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_802).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_802);}
        ;}
      ;
      returnLabelX60Qh_804: ;}}}
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_opt6oz4ft1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_819 = (&(*dest_0).fld_1);
    {
      (*destX60Qh_819) = NIM_NIL;
      returnLabelX60Qh_820: ;}}}
static inline void nimStrWasMoved(string_0_sysvq0asl* s_48){
  (*s_48).bytes_0 = ((NU64)IL64(0));}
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
static inline NF64 max_5_sysvq0asl(NF64 x_239, NF64 y_192){
  NF64 result_34;
  NF64 X60Qx_11;
  if  (y_192 <= x_239) {
    goto XC2QXB4Qct_1;}
  ;
  XC2QXB4Qcz_4: ;
  if  (y_192 == y_192) {
    goto XC2QXB4Qcl_3;}
  ;
  XC2QXB4Qct_1: ;
  {
    X60Qx_11 = x_239;}
  goto XC2QXB4Qce_2;
  XC2QXB4Qcl_3: ;
  {
    X60Qx_11 = y_192;}
  XC2QXB4Qce_2: ;
  result_34 = X60Qx_11;
  return result_34;}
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
