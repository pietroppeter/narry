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
static inline void copyMem_0_sysvq0asl(void* dest_8, void* src_5, NI64 size_6);
extern NF64 exp_1_exphgqim9(NF64 x_1);
extern NF64 ln_1_exphgqim9(NF64 x_3);
extern NF64 log1p_1_exphgqim9(NF64 x_9);
NF64 expm1_0_hypdm0qpw1(NF64 x_0){
  NF64 result_0;
  NF64 x_16 = x_0;
  NU64 X60Qxc_0;
  copyMem_0_sysvq0asl((&X60Qxc_0), (&x_16), sizeof(NU64));
  NU64 ui_0 = X60Qxc_0;
  NU32 hx_0 = ((NU32)((NU64)(((NU64)(ui_0 >> IL64(32))) & ((NU64)2147483647ull))));
  NI32 sign_0 = ((NI32)((NU64)(ui_0 >> IL64(63))));
  if  (((NU32)1078159482ull) <= hx_0) {
    {
      if  ((!(x_16 == x_16))) {
        {
          return x_16;}}
      ;
      if  ((!(sign_0 == ((NI32)IL64(0))))) {
        {
          return -1.0;}}
      ;
      if  (709.782712893384 < x_16) {
        {
          NU64 X60Qxc_1 = ((NU64)9214364837600034816ull);
          NF64 X60Qxc_2;
          copyMem_0_sysvq0asl((&X60Qxc_2), (&X60Qxc_1), sizeof(NF64));
          NF64 largeQ_float_0 = X60Qxc_2;
          x_16 = ((NF64)(x_16 * largeQ_float_0));
          return x_16;}}
      ;}}
  ;
  NF64 hi_0;
  NF64 lo_0;
  NI32 k_0;
  NF64 c_0;
  if  (((NU32)1071001154ull) < hx_0) {
    {
      if  (hx_0 < ((NU32)1072734898ull)) {
        {
          if  (sign_0 == ((NI32)IL64(0))) {
            {
              hi_0 = ((NF64)(x_16 - 0.6931471803691238));
              lo_0 = 1.9082149292705877e-10;
              k_0 = ((NI32)IL64(1));}}
          else {
            {
              hi_0 = ((NF64)(x_16 + 0.6931471803691238));
              lo_0 = ((NF64)-1.9082149292705877e-10);
              k_0 = ((NI32)IL64(-1));}}
          ;}}
      else {
        {
          NF64 X60Qx_0;
          if  ((!(sign_0 == ((NI32)IL64(0))))) {
            {
              X60Qx_0 = -0.5;}}
          else {
            {
              X60Qx_0 = 0.5;}}
          ;
          k_0 = ((NI32)((NF64)(((NF64)(1.4426950408889634 * x_16)) + X60Qx_0)));
          NF64 t_0 = ((NF64)k_0);
          hi_0 = ((NF64)(x_16 - ((NF64)(t_0 * 0.6931471803691238))));
          lo_0 = ((NF64)(t_0 * 1.9082149292705877e-10));}}
      ;
      x_16 = ((NF64)(hi_0 - lo_0));
      c_0 = ((NF64)(((NF64)(hi_0 - x_16)) - lo_0));}}
  else {
    {
      if  (hx_0 < ((NU32)1016070144ull)) {
        {
          return x_16;}}
      else {
        {
          c_0 = 0.0;
          k_0 = ((NI32)IL64(0));}}
      ;}}
  ;
  NF64 hfx_0 = ((NF64)(0.5 * x_16));
  NF64 hxs_0 = ((NF64)(x_16 * hfx_0));
  NF64 r1_0 = ((NF64)(1.0 + ((NF64)(hxs_0 * ((NF64)(-0.03333333333333313 + ((NF64)(hxs_0 * ((NF64)(0.0015873015872548146 + ((NF64)(hxs_0 * ((NF64)(-0.0000793650757867488 + ((NF64)(hxs_0 * ((NF64)(0.000004008217827329362 + ((NF64)(hxs_0 * -0.00000020109921818362437))))))))))))))))))));
  NF64 t_1 = ((NF64)(3.0 - ((NF64)(r1_0 * hfx_0))));
  NF64 e_0 = ((NF64)(hxs_0 * ((NF64)(((NF64)(r1_0 - t_1)) / ((NF64)(6.0 - ((NF64)(x_16 * t_1))))))));
  if  (k_0 == ((NI32)IL64(0))) {
    {
      result_0 = ((NF64)(x_16 - ((NF64)(((NF64)(x_16 * e_0)) - hxs_0))));
      return result_0;}}
  ;
  e_0 = ((NF64)(((NF64)(x_16 * ((NF64)(e_0 - c_0)))) - c_0));
  e_0 = ((NF64)(e_0 - hxs_0));
  if  (k_0 == ((NI32)IL64(-1))) {
    {
      result_0 = ((NF64)(((NF64)(0.5 * ((NF64)(x_16 - e_0)))) - 0.5));
      return result_0;}}
  ;
  if  (k_0 == ((NI32)IL64(1))) {
    {
      if  (x_16 < -0.25) {
        {
          result_0 = ((NF64)(-2.0 * ((NF64)(e_0 - ((NF64)(x_16 + 0.5))))));
          return result_0;}}
      ;
      result_0 = ((NF64)(1.0 + ((NF64)(2.0 * ((NF64)(x_16 - e_0))))));
      return result_0;}}
  ;
  ui_0 = ((NU64)(((NU64)(((NU64)1023ull) + ((NU64)k_0))) << IL64(52)));
  NF64 X60Qxc_3;
  copyMem_0_sysvq0asl((&X60Qxc_3), (&ui_0), sizeof(NF64));
  NF64 twopk_0 = X60Qxc_3;
  if  (k_0 < ((NI32)IL64(0))) {
    goto XC2QXB4Qct_1;}
  ;
  XC2QXB4Qcz_3: ;
  if  ((!(((NI32)IL64(56)) < k_0))) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qct_1: ;
  {
    NF64 y_0 = ((NF64)(((NF64)(x_16 - e_0)) + 1.0));
    if  (k_0 == ((NI32)IL64(1024))) {
      {
        NU64 X60Qxc_4 = ((NU64)9214364837600034816ull);
        NF64 X60Qxc_5;
        copyMem_0_sysvq0asl((&X60Qxc_5), (&X60Qxc_4), sizeof(NF64));
        NF64 largeQ_float_1 = X60Qxc_5;
        y_0 = ((NF64)(((NF64)(y_0 * 2.0)) * largeQ_float_1));}}
    else {
      {
        y_0 = ((NF64)(y_0 * twopk_0));}}
    ;
    result_0 = ((NF64)(y_0 - 1.0));
    return result_0;}
  XC2QXB4Qce_2: ;
  ui_0 = ((NU64)(((NU64)(((NU64)1023ull) - ((NU64)k_0))) << IL64(52)));
  NF64 X60Qxc_6;
  copyMem_0_sysvq0asl((&X60Qxc_6), (&ui_0), sizeof(NF64));
  NF64 uf_0 = X60Qxc_6;
  if  (k_0 < ((NI32)IL64(20))) {
    {
      result_0 = ((NF64)(((NF64)(((NF64)(x_16 - e_0)) + ((NF64)(1.0 - uf_0)))) * twopk_0));
      return result_0;}}
  else {
    {
      result_0 = ((NF64)(((NF64)(((NF64)(x_16 - ((NF64)(e_0 + uf_0)))) + 1.0)) * twopk_0));
      return result_0;}}
  ;
  return result_0;}
NF64 kQ_expo2_0_hypdm0qpw1(NF64 x_2){
  NF64 result_2;
  NU64 X60Qxc_16 = ((NU64)4653942887746821515ull);
  NF64 X60Qxc_17;
  copyMem_0_sysvq0asl((&X60Qxc_17), (&X60Qxc_16), sizeof(NF64));
  NF64 kQ_ln2_0 = X60Qxc_17;
  NU64 scaleQ_bits_0 = ((NU64)(((NU64)(((NU64)1023ull) + ((NU64)((NI32)(((NI32)IL64(2043)) / ((NI32)IL64(2))))))) << IL64(20)));
  NU64 X60Qxc_18 = ((NU64)(scaleQ_bits_0 << IL64(32)));
  NF64 X60Qxc_19;
  copyMem_0_sysvq0asl((&X60Qxc_19), (&X60Qxc_18), sizeof(NF64));
  NF64 scale_0 = X60Qxc_19;
  NF64 X60Qx_2 = exp_1_exphgqim9(((NF64)(x_2 - kQ_ln2_0)));
  result_2 = ((NF64)(((NF64)(X60Qx_2 * scale_0)) * scale_0));
  return result_2;}
NF64 sinh_1_hypdm0qpw1(NF64 x_5){
  NF64 result_5;
  NF64 h_1 = 0.5;
  NU64 X60Qxc_25;
  copyMem_0_sysvq0asl((&X60Qxc_25), (&x_5), sizeof(NU64));
  NU64 ui_1 = X60Qxc_25;
  if  ((!(((NU64)(ui_1 >> IL64(63))) == ((NU64)IL64(0))))) {
    {
      h_1 = ((NF64)- h_1);}}
  ;
  ui_1 = ((NU64)(ui_1 & ((NU64)9223372036854775807ull)));
  NF64 X60Qxc_26;
  copyMem_0_sysvq0asl((&X60Qxc_26), (&ui_1), sizeof(NF64));
  NF64 absx_1 = X60Qxc_26;
  NU32 w_1 = ((NU32)((NU64)(ui_1 >> IL64(32))));
  if  (w_1 < ((NU32)1082535490ull)) {
    {
      NF64 t_5 = expm1_0_hypdm0qpw1(absx_1);
      if  (w_1 < ((NU32)1072693248ull)) {
        {
          if  (w_1 < ((NU32)(((NU32)1072693248ull) - ((NU32)(((NU32)26ull) << IL64(20)))))) {
            {
              return x_5;}}
          ;
          result_5 = ((NF64)(h_1 * ((NF64)(((NF64)(2.0 * t_5)) - ((NF64)(((NF64)(t_5 * t_5)) / ((NF64)(t_5 + 1.0))))))));
          return result_5;}}
      ;
      result_5 = ((NF64)(h_1 * ((NF64)(t_5 + ((NF64)(t_5 / ((NF64)(t_5 + 1.0))))))));
      return result_5;}}
  ;
  NF64 X60Qx_5 = kQ_expo2_0_hypdm0qpw1(absx_1);
  NF64 t_6 = ((NF64)(((NF64)(2.0 * h_1)) * X60Qx_5));
  result_5 = t_6;
  return result_5;}
NF64 cosh_1_hypdm0qpw1(NF64 x_7){
  NF64 result_7;
  NF64 x_19 = x_7;
  NU64 X60Qxc_31;
  copyMem_0_sysvq0asl((&X60Qxc_31), (&x_19), sizeof(NU64));
  NU64 ix_2 = X60Qxc_31;
  ix_2 = ((NU64)(ix_2 & ((NU64)9223372036854775807ull)));
  NF64 X60Qxc_32;
  copyMem_0_sysvq0asl((&X60Qxc_32), (&ix_2), sizeof(NF64));
  x_19 = X60Qxc_32;
  NU32 w_3 = ((NU32)((NU64)(ix_2 >> IL64(32))));
  if  (w_3 < ((NU32)1072049730ull)) {
    {
      if  (w_3 < ((NU32)(((NU32)1072693248ull) - ((NU32)(((NU32)26ull) << IL64(20)))))) {
        {
          NU64 X60Qxc_33 = ((NU64)5147614374084476928ull);
          NF64 X60Qxc_34;
          copyMem_0_sysvq0asl((&X60Qxc_34), (&X60Qxc_33), sizeof(NF64));
          NF64 x1p120_1 = X60Qxc_34;
          NF64 X60Qx_7 = ((NF64)(x_19 + x1p120_1));
          return 1.0;}}
      ;
      NF64 t_9 = expm1_0_hypdm0qpw1(x_19);
      result_7 = ((NF64)(1.0 + ((NF64)(((NF64)(t_9 * t_9)) / ((NF64)(2.0 * ((NF64)(1.0 + t_9))))))));
      return result_7;}}
  ;
  if  (w_3 < ((NU32)1082535490ull)) {
    {
      NF64 t_10 = exp_1_exphgqim9(x_19);
      result_7 = ((NF64)(0.5 * ((NF64)(t_10 + ((NF64)(1.0 / t_10))))));
      return result_7;}}
  ;
  result_7 = kQ_expo2_0_hypdm0qpw1(x_19);
  return result_7;}
NF64 tanh_1_hypdm0qpw1(NF64 x_9){
  NF64 result_9;
  NF64 x_21 = x_9;
  NU64 X60Qxc_37;
  copyMem_0_sysvq0asl((&X60Qxc_37), (&x_21), sizeof(NU64));
  NU64 ui_2 = X60Qxc_37;
  NB8 sign_3 = (!(((NU64)(ui_2 >> IL64(63))) == ((NU64)IL64(0))));
  ui_2 = ((NU64)(ui_2 & ((NU64)9223372036854775807ull)));
  NF64 X60Qxc_38;
  copyMem_0_sysvq0asl((&X60Qxc_38), (&ui_2), sizeof(NF64));
  x_21 = X60Qxc_38;
  NU32 w_5 = ((NU32)((NU64)(ui_2 >> IL64(32))));
  NF64 t_14;
  if  (((NU32)1071748074ull) < w_5) {
    {
      if  (((NU32)1077149696ull) < w_5) {
        {
          t_14 = ((NF64)(1.0 - ((NF64)(0.0 / x_21))));}}
      else {
        {
          t_14 = expm1_0_hypdm0qpw1(((NF64)(2.0 * x_21)));
          t_14 = ((NF64)(1.0 - ((NF64)(2.0 / ((NF64)(t_14 + 2.0))))));}}
      ;}}
  else {
    {
      if  (((NU32)1070618798ull) < w_5) {
        {
          t_14 = expm1_0_hypdm0qpw1(((NF64)(2.0 * x_21)));
          t_14 = ((NF64)(t_14 / ((NF64)(t_14 + 2.0))));}}
      else {
        {
          if  (((NU32)1048576ull) <= w_5) {
            {
              t_14 = expm1_0_hypdm0qpw1(((NF64)(-2.0 * x_21)));
              t_14 = ((NF64)(((NF64)- t_14) / ((NF64)(t_14 + 2.0))));}}
          else {
            {
              t_14 = x_21;}}
          ;}}
      ;}}
  ;
  NF64 X60Qx_11;
  if  (sign_3) {
    {
      X60Qx_11 = ((NF64)- t_14);}}
  else {
    {
      X60Qx_11 = t_14;}}
  ;
  result_9 = X60Qx_11;
  return result_9;}
NF64 arcsinh_1_hypdm0qpw1(NF64 x_11){
  NF64 result_11;
  NF64 x_23 = x_11;
  NU64 X60Qxc_43;
  copyMem_0_sysvq0asl((&X60Qxc_43), (&x_23), sizeof(NU64));
  NU64 u_1 = X60Qxc_43;
  NI64 e_2 = ((NI64)((NU64)(((NU64)(u_1 >> IL64(52))) & ((NU64)2047ull))));
  NB8 sign_5 = (!(((NU64)(u_1 >> IL64(63))) == ((NU64)IL64(0))));
  u_1 = ((NU64)(u_1 & ((NU64)(((NU64) ~ ((NU64)0ull)) >> IL64(1)))));
  NF64 X60Qxc_44;
  copyMem_0_sysvq0asl((&X60Qxc_44), (&u_1), sizeof(NF64));
  x_23 = X60Qxc_44;
  if  (((NI64)(IL64(1023) + IL64(26))) <= e_2) {
    {
      NF64 X60Qx_17 = ln_1_exphgqim9(x_23);
      x_23 = ((NF64)(X60Qx_17 + 0.6931471805599453));}}
  else {
    {
      if  (((NI64)(IL64(1023) + IL64(1))) <= e_2) {
        {
          NF64 X60Qx_18 = __builtin_sqrt(((NF64)(((NF64)(x_23 * x_23)) + 1.0)));
          x_23 = ln_1_exphgqim9(((NF64)(((NF64)(2.0 * x_23)) + ((NF64)(1.0 / ((NF64)(X60Qx_18 + x_23)))))));}}
      else {
        {
          if  (((NI64)(IL64(1023) - IL64(26))) <= e_2) {
            {
              NF64 X60Qx_19 = __builtin_sqrt(((NF64)(((NF64)(x_23 * x_23)) + 1.0)));
              x_23 = log1p_1_exphgqim9(((NF64)(x_23 + ((NF64)(((NF64)(x_23 * x_23)) / ((NF64)(X60Qx_19 + 1.0)))))));}}
          else {
            {
              NU64 X60Qxc_45 = ((NU64)5147614374084476928ull);
              NF64 X60Qxc_46;
              copyMem_0_sysvq0asl((&X60Qxc_46), (&X60Qxc_45), sizeof(NF64));
              NF64 x1p120_3 = X60Qxc_46;
              NF64 X60Qx_20 = ((NF64)(x_23 + x1p120_3));}}
          ;}}
      ;}}
  ;
  NF64 X60Qx_21;
  if  (sign_5) {
    {
      X60Qx_21 = ((NF64)- x_23);}}
  else {
    {
      X60Qx_21 = x_23;}}
  ;
  result_11 = X60Qx_21;
  return result_11;}
NF64 arccosh_1_hypdm0qpw1(NF64 x_13){
  NF64 result_13;
  NU64 X60Qxc_52;
  copyMem_0_sysvq0asl((&X60Qxc_52), (&x_13), sizeof(NU64));
  NU64 ux_1 = X60Qxc_52;
  NF64 X60Qx_28;
  NF64 X60Qxc_53 = 2.0;
  NU64 X60Qxc_54;
  copyMem_0_sysvq0asl((&X60Qxc_54), (&X60Qxc_53), sizeof(NU64));
  if  (((NU64)(ux_1 & ((NU64) ~ ((NU64)9223372036854775808ull)))) < X60Qxc_54) {
    {
      NF64 xQ_1_1 = ((NF64)(x_13 - 1.0));
      NF64 X60Qx_29 = __builtin_sqrt(((NF64)(((NF64)(xQ_1_1 * xQ_1_1)) + ((NF64)(2.0 * xQ_1_1)))));
      NF64 X60Qx_30 = log1p_1_exphgqim9(((NF64)(xQ_1_1 + X60Qx_29)));
      X60Qx_28 = X60Qx_30;}}
  else {
    {
      NF64 X60Qxc_55 = ((NF64)((NU64)(((NU64)1ull) << IL64(26))));
      NU64 X60Qxc_56;
      copyMem_0_sysvq0asl((&X60Qxc_56), (&X60Qxc_55), sizeof(NU64));
      if  (ux_1 < X60Qxc_56) {
        {
          NF64 X60Qx_31 = __builtin_sqrt(((NF64)(((NF64)(x_13 * x_13)) - 1.0)));
          NF64 X60Qx_32 = ln_1_exphgqim9(((NF64)(((NF64)(2.0 * x_13)) - ((NF64)(1.0 / ((NF64)(x_13 + X60Qx_31)))))));
          X60Qx_28 = X60Qx_32;}}
      else {
        {
          NF64 X60Qx_33 = ln_1_exphgqim9(x_13);
          X60Qx_28 = ((NF64)(X60Qx_33 + 0.6931471805599453));}}
      ;}}
  ;
  result_13 = X60Qx_28;
  return result_13;}
NF64 arctanh_1_hypdm0qpw1(NF64 x_15){
  NF64 result_15;
  NF64 x_25 = x_15;
  NU64 X60Qxc_59;
  copyMem_0_sysvq0asl((&X60Qxc_59), (&x_25), sizeof(NU64));
  NU64 u_3 = X60Qxc_59;
  NI64 e_3 = ((NI64)((NU64)(((NU64)(u_3 >> IL64(52))) & ((NU64)2047ull))));
  NB8 sign_7 = (!(((NU64)(u_3 >> IL64(63))) == ((NU64)IL64(0))));
  NU64 X60Qxc_60 = ((NU64)(u_3 & ((NU64)9223372036854775807ull)));
  NF64 X60Qxc_61;
  copyMem_0_sysvq0asl((&X60Qxc_61), (&X60Qxc_60), sizeof(NF64));
  NF64 y_2 = X60Qxc_61;
  if  (e_3 < ((NI64)(IL64(1023) - IL64(1)))) {
    {
      if  (((NI64)(IL64(1023) - IL64(32))) <= e_3) {
        {
          NF64 X60Qx_37 = log1p_1_exphgqim9(((NF64)(((NF64)(2.0 * y_2)) + ((NF64)(((NF64)(((NF64)(2.0 * y_2)) * y_2)) / ((NF64)(1.0 - y_2)))))));
          y_2 = ((NF64)(0.5 * X60Qx_37));}}
      ;}}
  else {
    {
      NF64 X60Qx_38 = log1p_1_exphgqim9(((NF64)(2.0 * ((NF64)(y_2 / ((NF64)(1.0 - y_2)))))));
      y_2 = ((NF64)(0.5 * X60Qx_38));}}
  ;
  NF64 X60Qx_39;
  if  (sign_7) {
    {
      X60Qx_39 = ((NF64)- y_2);}}
  else {
    {
      X60Qx_39 = y_2;}}
  ;
  result_15 = X60Qx_39;
  return result_15;}
static inline void copyMem_0_sysvq0asl(void* dest_8, void* src_5, NI64 size_6){
  memcpy(dest_8, src_5, ((size_t)size_6));}
