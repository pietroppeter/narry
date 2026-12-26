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
typedef struct X60Qt_0_IAtupleAfS64ZAfS64_coml2yl7h1{
  NF64 fld_0;
  NF64 fld_1;}
X60Qt_0_IAtupleAfS64ZAfS64_coml2yl7h1;
static inline NF64 abs_1_sysvq0asl(NF64 x_378);
static inline NF64 max_5_sysvq0asl(NF64 x_239, NF64 y_192);
static inline NF64 min_5_sysvq0asl(NF64 x_232, NF64 y_185);
Search_0_seacgtqit startSearch_0_seacgtqit(NF64 v_0, NF64 slope_0, NF64 t_0){
  Search_0_seacgtqit result_0;
  result_0 = (Search_0_seacgtqit){
    .t_0 = t_0, .done_0 = NIM_FALSE, .bracketed_0 = NIM_FALSE, .second_0 = NIM_FALSE, .v0_0 = v_0, .slope0_0 = slope_0, .near_0 = 0.0, .nearV_0 = v_0, .nearSlope_0 = slope_0, .far_0 = 0.0, .farV_0 = v_0, .farSlope_0 = slope_0, .low_0 = 0.0, .high_0 = ((NF64)(5.0 * t_0)), .width_0 = 10000000000.0, .oldWidth_0 = ((NF64)20000000000.0), .wall_0 = ((NF64)20000000000.0)}
  ;
  return result_0;}
NB8 isNumber_0_seacgtqit(NF64 x_0){
  NB8 result_1;
  result_1 = (((NF64)(x_0 - x_0)) == 0.0);
  return result_1;}
X60Qt_0_IAtupleAfS64ZAfS64_coml2yl7h1 cubic_0_seacgtqit(NF64 a_0, NF64 av_0, NF64 aslope_0, NF64 b_0, NF64 bv_0, NF64 bslope_0, NB8 atLeast0_0){
  X60Qt_0_IAtupleAfS64ZAfS64_coml2yl7h1 result_2;
  NF64 theta_0 = ((NF64)(((NF64)(((NF64)(((NF64)(3.0 * ((NF64)(av_0 - bv_0)))) / ((NF64)(b_0 - a_0)))) + aslope_0)) + bslope_0));
  NF64 X60Qx_0 = abs_1_sysvq0asl(theta_0);
  NF64 X60Qx_1 = abs_1_sysvq0asl(aslope_0);
  NF64 X60Qx_2 = abs_1_sysvq0asl(bslope_0);
  NF64 X60Qx_3 = max_5_sysvq0asl(X60Qx_1, X60Qx_2);
  NF64 s_1 = max_5_sysvq0asl(X60Qx_0, X60Qx_3);
  NF64 r_0 = ((NF64)(theta_0 / s_1));
  NF64 under_0 = ((NF64)(((NF64)(r_0 * r_0)) - ((NF64)(((NF64)(aslope_0 / s_1)) * ((NF64)(bslope_0 / s_1))))));
  if  (atLeast0_0) {
    {
      under_0 = max_5_sysvq0asl(0.0, under_0);}}
  ;
  NF64 X60Qx_4 = __builtin_sqrt(under_0);
  result_2 = (X60Qt_0_IAtupleAfS64ZAfS64_coml2yl7h1){
    .fld_0 = theta_0, .fld_1 = ((NF64)(s_1 * X60Qx_4))}
  ;
  return result_2;}
void step_0_seacgtqit(NF64* near_0, NF64* nearV_0, NF64* nearSlope_0, NF64* far_0, NF64* farV_0, NF64* farSlope_0, NF64* t_1, NF64 v_1, NF64 slope_1, NB8* bracketed_0, NF64 low_0, NF64 high_0){
  NF64 X60Qx_5 = abs_1_sysvq0asl((*nearSlope_0));
  NB8 turns_0 = (((NF64)(slope_1 * ((NF64)((*nearSlope_0) / X60Qx_5)))) < 0.0);
  NF64 next_0;
  if  ((*nearV_0) < v_1) {
    {
      X60Qt_0_IAtupleAfS64ZAfS64_coml2yl7h1 X60Qtmptup_0 = cubic_0_seacgtqit((*near_0), (*nearV_0), (*nearSlope_0), (*t_1), v_1, slope_1, NIM_FALSE);
      NF64 theta_1 = X60Qtmptup_0.fld_0;
      NF64 gamma_0 = X60Qtmptup_0.fld_1;
      if  ((*t_1) < (*near_0)) {
        {
          gamma_0 = ((NF64)- gamma_0);}}
      ;
      NF64 r_1 = ((NF64)(((NF64)(((NF64)(gamma_0 - (*nearSlope_0))) + theta_1)) / ((NF64)(((NF64)(((NF64)(gamma_0 - (*nearSlope_0))) + gamma_0)) + slope_1))));
      NF64 c_0 = ((NF64)((*near_0) + ((NF64)(r_1 * ((NF64)((*t_1) - (*near_0)))))));
      NF64 q_0 = ((NF64)((*near_0) + ((NF64)(((NF64)(((NF64)((*nearSlope_0) / ((NF64)(((NF64)(((NF64)((*nearV_0) - v_1)) / ((NF64)((*t_1) - (*near_0))))) + (*nearSlope_0))))) / 2.0)) * ((NF64)((*t_1) - (*near_0)))))));
      NF64 X60Qx_6;
      NF64 X60Qx_7 = abs_1_sysvq0asl(((NF64)(c_0 - (*near_0))));
      NF64 X60Qx_8 = abs_1_sysvq0asl(((NF64)(q_0 - (*near_0))));
      if  (X60Qx_7 < X60Qx_8) {
        {
          X60Qx_6 = c_0;}}
      else {
        {
          X60Qx_6 = ((NF64)(c_0 + ((NF64)(((NF64)(q_0 - c_0)) / 2.0))));}}
      ;
      next_0 = X60Qx_6;
      (*bracketed_0) = NIM_TRUE;}}
  else {
    {
      if  (turns_0) {
        {
          X60Qt_0_IAtupleAfS64ZAfS64_coml2yl7h1 X60Qtmptup_1 = cubic_0_seacgtqit((*near_0), (*nearV_0), (*nearSlope_0), (*t_1), v_1, slope_1, NIM_FALSE);
          NF64 theta_2 = X60Qtmptup_1.fld_0;
          NF64 gamma_1 = X60Qtmptup_1.fld_1;
          if  ((*near_0) < (*t_1)) {
            {
              gamma_1 = ((NF64)- gamma_1);}}
          ;
          NF64 r_2 = ((NF64)(((NF64)(((NF64)(gamma_1 - slope_1)) + theta_2)) / ((NF64)(((NF64)(((NF64)(gamma_1 - slope_1)) + gamma_1)) + (*nearSlope_0)))));
          NF64 c_1 = ((NF64)((*t_1) + ((NF64)(r_2 * ((NF64)((*near_0) - (*t_1)))))));
          NF64 q_1 = ((NF64)((*t_1) + ((NF64)(((NF64)(slope_1 / ((NF64)(slope_1 - (*nearSlope_0))))) * ((NF64)((*near_0) - (*t_1)))))));
          NF64 X60Qx_9;
          NF64 X60Qx_10 = abs_1_sysvq0asl(((NF64)(q_1 - (*t_1))));
          NF64 X60Qx_11 = abs_1_sysvq0asl(((NF64)(c_1 - (*t_1))));
          if  (X60Qx_10 < X60Qx_11) {
            {
              X60Qx_9 = c_1;}}
          else {
            {
              X60Qx_9 = q_1;}}
          ;
          next_0 = X60Qx_9;
          (*bracketed_0) = NIM_TRUE;}}
      else {
        {
          NF64 X60Qx_12 = abs_1_sysvq0asl(slope_1);
          NF64 X60Qx_13 = abs_1_sysvq0asl((*nearSlope_0));
          if  (X60Qx_12 < X60Qx_13) {
            {
              X60Qt_0_IAtupleAfS64ZAfS64_coml2yl7h1 X60Qtmptup_2 = cubic_0_seacgtqit((*near_0), (*nearV_0), (*nearSlope_0), (*t_1), v_1, slope_1, NIM_TRUE);
              NF64 theta_3 = X60Qtmptup_2.fld_0;
              NF64 gamma_2 = X60Qtmptup_2.fld_1;
              if  ((*near_0) < (*t_1)) {
                {
                  gamma_2 = ((NF64)- gamma_2);}}
              ;
              NF64 r_3 = ((NF64)(((NF64)(((NF64)(gamma_2 - slope_1)) + theta_3)) / ((NF64)(((NF64)(gamma_2 + ((NF64)((*nearSlope_0) - slope_1)))) + gamma_2))));
              NF64 X60Qx_14;
              if  ((!(r_3 < 0.0))) {
                goto XC2QXB4Qcl_3;}
              ;
              XC2QXB4Qcz_4: ;
              if  (gamma_2 == 0.0) {
                goto XC2QXB4Qcl_3;}
              ;
              XC2QXB4Qct_1: ;
              {
                X60Qx_14 = ((NF64)((*t_1) + ((NF64)(r_3 * ((NF64)((*near_0) - (*t_1)))))));}
              goto XC2QXB4Qce_2;
              XC2QXB4Qcl_3: ;
              {
                if  ((*near_0) < (*t_1)) {
                  {
                    X60Qx_14 = high_0;}}
                else {
                  {
                    X60Qx_14 = low_0;}}
                ;}
              XC2QXB4Qce_2: ;
              NF64 c_2 = X60Qx_14;
              NF64 q_2 = ((NF64)((*t_1) + ((NF64)(((NF64)(slope_1 / ((NF64)(slope_1 - (*nearSlope_0))))) * ((NF64)((*near_0) - (*t_1)))))));
              if  ((*bracketed_0)) {
                {
                  NF64 X60Qx_15;
                  NF64 X60Qx_16 = abs_1_sysvq0asl(((NF64)(c_2 - (*t_1))));
                  NF64 X60Qx_17 = abs_1_sysvq0asl(((NF64)(q_2 - (*t_1))));
                  if  (X60Qx_16 < X60Qx_17) {
                    {
                      X60Qx_15 = c_2;}}
                  else {
                    {
                      X60Qx_15 = q_2;}}
                  ;
                  next_0 = X60Qx_15;
                  NF64 limit_0 = ((NF64)((*t_1) + ((NF64)(0.66 * ((NF64)((*far_0) - (*t_1)))))));
                  NF64 X60Qx_18;
                  if  ((*near_0) < (*t_1)) {
                    {
                      NF64 X60Qx_19 = min_5_sysvq0asl(limit_0, next_0);
                      X60Qx_18 = X60Qx_19;}}
                  else {
                    {
                      NF64 X60Qx_20 = max_5_sysvq0asl(limit_0, next_0);
                      X60Qx_18 = X60Qx_20;}}
                  ;
                  next_0 = X60Qx_18;}}
              else {
                {
                  NF64 X60Qx_21;
                  NF64 X60Qx_22 = abs_1_sysvq0asl(((NF64)(q_2 - (*t_1))));
                  NF64 X60Qx_23 = abs_1_sysvq0asl(((NF64)(c_2 - (*t_1))));
                  if  (X60Qx_22 < X60Qx_23) {
                    {
                      X60Qx_21 = c_2;}}
                  else {
                    {
                      X60Qx_21 = q_2;}}
                  ;
                  next_0 = X60Qx_21;
                  NF64 X60Qx_24 = min_5_sysvq0asl(high_0, next_0);
                  next_0 = max_5_sysvq0asl(low_0, X60Qx_24);}}
              ;}}
          else {
            {
              if  ((*bracketed_0)) {
                {
                  X60Qt_0_IAtupleAfS64ZAfS64_coml2yl7h1 X60Qtmptup_3 = cubic_0_seacgtqit((*t_1), v_1, slope_1, (*far_0), (*farV_0), (*farSlope_0), NIM_FALSE);
                  NF64 theta_4 = X60Qtmptup_3.fld_0;
                  NF64 gamma_3 = X60Qtmptup_3.fld_1;
                  if  ((*far_0) < (*t_1)) {
                    {
                      gamma_3 = ((NF64)- gamma_3);}}
                  ;
                  NF64 r_4 = ((NF64)(((NF64)(((NF64)(gamma_3 - slope_1)) + theta_4)) / ((NF64)(((NF64)(((NF64)(gamma_3 - slope_1)) + gamma_3)) + (*farSlope_0)))));
                  next_0 = ((NF64)((*t_1) + ((NF64)(r_4 * ((NF64)((*far_0) - (*t_1)))))));}}
              else {
                {
                  NF64 X60Qx_25;
                  if  ((*near_0) < (*t_1)) {
                    {
                      X60Qx_25 = high_0;}}
                  else {
                    {
                      X60Qx_25 = low_0;}}
                  ;
                  next_0 = X60Qx_25;}}
              ;}}
          ;}}
      ;}}
  ;
  if  ((*nearV_0) < v_1) {
    {
      (*far_0) = (*t_1);
      (*farV_0) = v_1;
      (*farSlope_0) = slope_1;}}
  else {
    {
      if  (turns_0) {
        {
          (*far_0) = (*near_0);
          (*farV_0) = (*nearV_0);
          (*farSlope_0) = (*nearSlope_0);}}
      ;
      (*near_0) = (*t_1);
      (*nearV_0) = v_1;
      (*nearSlope_0) = slope_1;}}
  ;
  (*t_1) = next_0;}
void tell_0_seacgtqit(Search_0_seacgtqit* s_0, NF64 v_2, NF64 slope_2){
  {
    if  ((!(((NF64)(v_2 - v_2)) == 0.0))) {
      {
        goto X60QL_27;}}
    ;
    {
      if  (((NF64)(slope_2 - slope_2)) == 0.0) {
        {
          goto X60QL_26;}}
      ;}
    X60QL_27: ;
    NF64 X60Qx_30 = min_5_sysvq0asl((*s_0).wall_0, (*s_0).t_0);
    (*s_0).wall_0 = X60Qx_30;
    (*s_0).t_0 = ((NF64)((*s_0).near_0 + ((NF64)(0.5 * ((NF64)((*s_0).t_0 - (*s_0).near_0))))));
    return;}
  X60QL_26: ;
  NF64 told_0 = (*s_0).t_0;
  NF64 promised_0 = ((NF64)(0.001 * (*s_0).slope0_0));
  NF64 line_0 = ((NF64)((*s_0).v0_0 + ((NF64)((*s_0).t_0 * promised_0))));
  if  ((*s_0).second_0) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qcz_4: ;
  if  ((!(v_2 <= line_0))) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qcz_3: ;
  if  ((!(0.0 <= slope_2))) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qct_1: ;
  {
    (*s_0).second_0 = NIM_TRUE;}
  XC2QXB4Qce_2: ;
  if  ((!(*s_0).bracketed_0)) {
    goto XC2QXB4Qce_6;}
  ;
  XC2QXB4Qcz_7: ;
  if  ((*s_0).t_0 <= (*s_0).low_0) {
    goto XC2QXB4Qct_5;}
  ;
  XC2QXB4Qcz_9: ;
  if  ((*s_0).high_0 <= (*s_0).t_0) {
    goto XC2QXB4Qct_5;}
  ;
  XC2QXB4Qcz_8: ;
  if  ((!(((NF64)((*s_0).high_0 - (*s_0).low_0)) <= ((NF64)(0.1 * (*s_0).high_0))))) {
    goto XC2QXB4Qce_6;}
  ;
  XC2QXB4Qct_5: ;
  {
    (*s_0).done_0 = NIM_TRUE;}
  XC2QXB4Qce_6: ;
  if  ((!((*s_0).t_0 == 10000000000.0))) {
    goto XC2QXB4Qce_11;}
  ;
  XC2QXB4Qcz_13: ;
  if  ((!(v_2 <= line_0))) {
    goto XC2QXB4Qce_11;}
  ;
  XC2QXB4Qcz_12: ;
  if  ((!(slope_2 <= promised_0))) {
    goto XC2QXB4Qce_11;}
  ;
  XC2QXB4Qct_10: ;
  {
    (*s_0).done_0 = NIM_TRUE;}
  XC2QXB4Qce_11: ;
  if  ((!((*s_0).t_0 == 0.0))) {
    goto XC2QXB4Qce_15;}
  ;
  XC2QXB4Qcz_16: ;
  if  (line_0 < v_2) {
    goto XC2QXB4Qct_14;}
  ;
  XC2QXB4Qcz_17: ;
  if  ((!(promised_0 <= slope_2))) {
    goto XC2QXB4Qce_15;}
  ;
  XC2QXB4Qct_14: ;
  {
    (*s_0).done_0 = NIM_TRUE;}
  XC2QXB4Qce_15: ;
  {
    if  ((!(v_2 <= line_0))) {
      {
        goto X60QL_31;}}
    ;
    {
      NF64 X60Qx_32 = abs_1_sysvq0asl(slope_2);
      if  ((!(X60Qx_32 <= ((NF64)(0.9 * ((NF64)- (*s_0).slope0_0)))))) {
        {
          goto X60QL_31;}}
      ;}
    (*s_0).done_0 = NIM_TRUE;}
  X60QL_31: ;
  if  ((*s_0).done_0) {
    {
      return;}}
  ;
  if  ((*s_0).second_0) {
    goto XC2QXB4Qcl_20;}
  ;
  XC2QXB4Qcz_22: ;
  if  ((!(v_2 <= (*s_0).nearV_0))) {
    goto XC2QXB4Qcl_20;}
  ;
  XC2QXB4Qcz_21: ;
  if  ((!(line_0 < v_2))) {
    goto XC2QXB4Qcl_20;}
  ;
  XC2QXB4Qct_18: ;
  {
    NF64 nearV_1 = ((NF64)((*s_0).nearV_0 - ((NF64)((*s_0).near_0 * promised_0))));
    NF64 farV_1 = ((NF64)((*s_0).farV_0 - ((NF64)((*s_0).far_0 * promised_0))));
    NF64 nearSlope_1 = ((NF64)((*s_0).nearSlope_0 - promised_0));
    NF64 farSlope_1 = ((NF64)((*s_0).farSlope_0 - promised_0));
    step_0_seacgtqit((&(*s_0).near_0), (&nearV_1), (&nearSlope_1), (&(*s_0).far_0), (&farV_1), (&farSlope_1), (&(*s_0).t_0), ((NF64)(v_2 - ((NF64)((*s_0).t_0 * promised_0)))), ((NF64)(slope_2 - promised_0)), (&(*s_0).bracketed_0), (*s_0).low_0, (*s_0).high_0);
    (*s_0).nearV_0 = ((NF64)(nearV_1 + ((NF64)((*s_0).near_0 * promised_0))));
    (*s_0).farV_0 = ((NF64)(farV_1 + ((NF64)((*s_0).far_0 * promised_0))));
    (*s_0).nearSlope_0 = ((NF64)(nearSlope_1 + promised_0));
    (*s_0).farSlope_0 = ((NF64)(farSlope_1 + promised_0));}
  goto XC2QXB4Qce_19;
  XC2QXB4Qcl_20: ;
  {
    step_0_seacgtqit((&(*s_0).near_0), (&(*s_0).nearV_0), (&(*s_0).nearSlope_0), (&(*s_0).far_0), (&(*s_0).farV_0), (&(*s_0).farSlope_0), (&(*s_0).t_0), v_2, slope_2, (&(*s_0).bracketed_0), (*s_0).low_0, (*s_0).high_0);}
  XC2QXB4Qce_19: ;
  if  ((*s_0).bracketed_0) {
    {
      NF64 X60Qx_33 = abs_1_sysvq0asl(((NF64)((*s_0).far_0 - (*s_0).near_0)));
      if  (((NF64)(0.66 * (*s_0).oldWidth_0)) <= X60Qx_33) {
        {
          (*s_0).t_0 = ((NF64)((*s_0).near_0 + ((NF64)(0.5 * ((NF64)((*s_0).far_0 - (*s_0).near_0))))));}}
      ;
      (*s_0).oldWidth_0 = (*s_0).width_0;
      NF64 X60Qx_34 = abs_1_sysvq0asl(((NF64)((*s_0).far_0 - (*s_0).near_0)));
      (*s_0).width_0 = X60Qx_34;
      NF64 X60Qx_35 = min_5_sysvq0asl((*s_0).near_0, (*s_0).far_0);
      (*s_0).low_0 = X60Qx_35;
      NF64 X60Qx_36 = max_5_sysvq0asl((*s_0).near_0, (*s_0).far_0);
      (*s_0).high_0 = X60Qx_36;}}
  else {
    {
      (*s_0).low_0 = ((NF64)((*s_0).t_0 + ((NF64)(1.1 * ((NF64)((*s_0).t_0 - (*s_0).near_0))))));
      (*s_0).high_0 = ((NF64)((*s_0).t_0 + ((NF64)(4.0 * ((NF64)((*s_0).t_0 - (*s_0).near_0))))));}}
  ;
  NF64 X60Qx_37 = max_5_sysvq0asl((*s_0).t_0, 0.0);
  NF64 X60Qx_38 = min_5_sysvq0asl(X60Qx_37, 10000000000.0);
  (*s_0).t_0 = X60Qx_38;
  if  ((!(*s_0).bracketed_0)) {
    goto XC2QXB4Qce_24;}
  ;
  XC2QXB4Qcz_25: ;
  if  ((*s_0).t_0 <= (*s_0).low_0) {
    goto XC2QXB4Qct_23;}
  ;
  XC2QXB4Qcz_27: ;
  if  ((*s_0).high_0 <= (*s_0).t_0) {
    goto XC2QXB4Qct_23;}
  ;
  XC2QXB4Qcz_26: ;
  if  ((!(((NF64)((*s_0).high_0 - (*s_0).low_0)) <= ((NF64)(0.1 * (*s_0).high_0))))) {
    goto XC2QXB4Qce_24;}
  ;
  XC2QXB4Qct_23: ;
  {
    (*s_0).t_0 = (*s_0).near_0;
    if  ((*s_0).near_0 == told_0) {
      {
        (*s_0).done_0 = NIM_TRUE;}}
    ;}
  XC2QXB4Qce_24: ;
  if  ((*s_0).wall_0 <= (*s_0).t_0) {
    {
      (*s_0).t_0 = ((NF64)((*s_0).near_0 + ((NF64)(0.5 * ((NF64)((*s_0).wall_0 - (*s_0).near_0))))));}}
  ;}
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
static inline NF64 min_5_sysvq0asl(NF64 x_232, NF64 y_185){
  NF64 result_23;
  NF64 X60Qx_5;
  if  (x_232 <= y_185) {
    goto XC2QXB4Qct_1;}
  ;
  XC2QXB4Qcz_4: ;
  if  (y_185 == y_185) {
    goto XC2QXB4Qcl_3;}
  ;
  XC2QXB4Qct_1: ;
  {
    X60Qx_5 = x_232;}
  goto XC2QXB4Qce_2;
  XC2QXB4Qcl_3: ;
  {
    X60Qx_5 = y_185;}
  XC2QXB4Qce_2: ;
  result_23 = X60Qx_5;
  return result_23;}
