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
typedef struct HardWork_0_coml2yl7h1{
  NF64 rx_0;
  NF64 b_0;
  NF64 root_0;
  NF64 y_0;
  NB8 usable_0;}
HardWork_0_coml2yl7h1;
typedef struct Complex_0_Ilfacl51_ask5c81m5{
  NF64 re_0;
  NF64 im_0;}
Complex_0_Ilfacl51_ask5c81m5;
typedef struct X60Qt_0_IAtupleAfS64ZAfS64_coml2yl7h1{
  NF64 fld_0;
  NF64 fld_1;}
X60Qt_0_IAtupleAfS64ZAfS64_coml2yl7h1;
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
static inline NF64 toSingle_0_sincritmb(NF64 x_0);
extern NF64 hypot_1_powl74wog(NF64 x_13, NF64 y_3);
extern NF64 exp_1_exphgqim9(NF64 x_1);
extern NF64 cos_1_trie5hbg31(NF64 x_20);
extern NF64 sin_1_trie5hbg31(NF64 x_18);
extern NF64 ln_1_exphgqim9(NF64 x_3);
extern NF64 log1p_1_exphgqim9(NF64 x_9);
extern NF64 arctan2_1_trie5hbg31(NF64 y_4, NF64 x_32);
extern NF64 expm1_0_hypdm0qpw1(NF64 x_0);
static inline NF64 floor_1_rou5f6hwp(NF64 x_15);
extern NF64 cosh_1_hypdm0qpw1(NF64 x_7);
extern NF64 sinh_1_hypdm0qpw1(NF64 x_5);
extern NF64 tan_1_trie5hbg31(NF64 x_24);
extern NF64 arccos_1_trie5hbg31(NF64 x_28);
extern NF64 arcsin_1_trie5hbg31(NF64 x_26);
extern NF64 arctanh_1_hypdm0qpw1(NF64 x_15);
extern NF64 arctan_1_trie5hbg31(NF64 x_30);
static inline void copyMem_0_sysvq0asl(void* dest_8, void* src_5, NI64 size_6);
static inline Complex_0_Ilfacl51_ask5c81m5 number_0_coml2yl7h1(NF64 re_0, NF64 im_0){
  Complex_0_Ilfacl51_ask5c81m5 result_0;
  result_0 = (Complex_0_Ilfacl51_ask5c81m5){
    .re_0 = re_0, .im_0 = im_0}
  ;
  return result_0;}
static inline NF64 fabs_0_coml2yl7h1(NF64 x_0){
  NF64 result_1;
  NF64 X60Qx_0;
  if  (x_0 < 0.0) {
    {
      X60Qx_0 = ((NF64)- x_0);}}
  else {
    {
      if  (x_0 == 0.0) {
        {
          X60Qx_0 = 0.0;}}
      else {
        {
          X60Qx_0 = x_0;}}
      ;}}
  ;
  result_1 = X60Qx_0;
  return result_1;}
static inline NB8 isNan_0_coml2yl7h1(NF64 x_1){
  NB8 result_2;
  result_2 = (!(x_1 == x_1));
  return result_2;}
static inline NB8 isFinite_0_coml2yl7h1(NF64 x_2){
  NB8 result_3;
  result_3 = (((NF64)(x_2 - x_2)) == 0.0);
  return result_3;}
static inline NB8 isInf_0_coml2yl7h1(NF64 x_3){
  NB8 result_4;
  NB8 X60Qx_1;
  if  (x_3 == INF) {
    {
      X60Qx_1 = NIM_TRUE;}}
  else {
    {
      X60Qx_1 = (x_3 == ((NF64)- INF));}}
  ;
  result_4 = X60Qx_1;
  return result_4;}
static inline NB8 minus_0_coml2yl7h1(NF64 x_4){
  NB8 result_5;
  if  (x_4 == 0.0) {
    {
      result_5 = (((NF64)(1.0 / x_4)) < 0.0);}}
  else {
    {
      result_5 = (x_4 < 0.0);}}
  ;
  return result_5;}
static inline NF64 signed_0_coml2yl7h1(NF64 size_0, NF64 sign_0){
  NF64 result_6;
  NF64 X60Qx_2;
  NB8 X60Qx_3;
  {
    {
      if  (size_0 == 0.0) {
        {
          X60Qx_3 = (((NF64)(1.0 / size_0)) < 0.0);}}
      else {
        {
          X60Qx_3 = (size_0 < 0.0);}}
      ;
      returnLabelX60Qh_3: ;}}
  NB8 X60Qx_4;
  {
    {
      if  (sign_0 == 0.0) {
        {
          X60Qx_4 = (((NF64)(1.0 / sign_0)) < 0.0);}}
      else {
        {
          X60Qx_4 = (sign_0 < 0.0);}}
      ;
      returnLabelX60Qh_6: ;}}
  if  (X60Qx_3 == X60Qx_4) {
    {
      X60Qx_2 = size_0;}}
  else {
    {
      X60Qx_2 = ((NF64)- size_0);}}
  ;
  result_6 = X60Qx_2;
  return result_6;}
static inline NF64 plus_0_coml2yl7h1(NF64 a_0, NF64 b_0, NB8 narrow_1){
  NF64 result_7;
  NF64 X60Qx_5;
  if  (narrow_1) {
    {
      NF64 X60Qx_6 = toSingle_0_sincritmb(((NF64)(a_0 + b_0)));
      X60Qx_5 = X60Qx_6;}}
  else {
    {
      X60Qx_5 = ((NF64)(a_0 + b_0));}}
  ;
  result_7 = X60Qx_5;
  return result_7;}
static inline NF64 productRe_0_coml2yl7h1(NF64 ar_0, NF64 ai_0, NF64 br_0, NF64 bi_0, NB8 narrow_2){
  NF64 result_8;
  NF64 X60Qx_7;
  if  (narrow_2) {
    {
      NF64 X60Qx_8;
      if  (narrow_2) {
        {
          NF64 X60Qx_9 = toSingle_0_sincritmb(((NF64)(ar_0 * br_0)));
          X60Qx_8 = X60Qx_9;}}
      else {
        {
          X60Qx_8 = ((NF64)(ar_0 * br_0));}}
      ;
      NF64 X60Qx_10;
      if  (narrow_2) {
        {
          NF64 X60Qx_11 = toSingle_0_sincritmb(((NF64)(ai_0 * bi_0)));
          X60Qx_10 = X60Qx_11;}}
      else {
        {
          X60Qx_10 = ((NF64)(ai_0 * bi_0));}}
      ;
      NF64 X60Qx_12 = toSingle_0_sincritmb(((NF64)(X60Qx_8 - X60Qx_10)));
      X60Qx_7 = X60Qx_12;}}
  else {
    {
      NF64 X60Qx_13;
      if  (narrow_2) {
        {
          NF64 X60Qx_14 = toSingle_0_sincritmb(((NF64)(ar_0 * br_0)));
          X60Qx_13 = X60Qx_14;}}
      else {
        {
          X60Qx_13 = ((NF64)(ar_0 * br_0));}}
      ;
      NF64 X60Qx_15;
      if  (narrow_2) {
        {
          NF64 X60Qx_16 = toSingle_0_sincritmb(((NF64)(ai_0 * bi_0)));
          X60Qx_15 = X60Qx_16;}}
      else {
        {
          X60Qx_15 = ((NF64)(ai_0 * bi_0));}}
      ;
      X60Qx_7 = ((NF64)(X60Qx_13 - X60Qx_15));}}
  ;
  result_8 = X60Qx_7;
  return result_8;}
static inline NF64 productIm_0_coml2yl7h1(NF64 ar_1, NF64 ai_1, NF64 br_1, NF64 bi_1, NB8 narrow_3){
  NF64 result_9;
  NF64 X60Qx_17;
  if  (narrow_3) {
    {
      NF64 X60Qx_18;
      if  (narrow_3) {
        {
          NF64 X60Qx_19 = toSingle_0_sincritmb(((NF64)(ar_1 * bi_1)));
          X60Qx_18 = X60Qx_19;}}
      else {
        {
          X60Qx_18 = ((NF64)(ar_1 * bi_1));}}
      ;
      NF64 X60Qx_20;
      if  (narrow_3) {
        {
          NF64 X60Qx_21 = toSingle_0_sincritmb(((NF64)(ai_1 * br_1)));
          X60Qx_20 = X60Qx_21;}}
      else {
        {
          X60Qx_20 = ((NF64)(ai_1 * br_1));}}
      ;
      NF64 X60Qx_22 = toSingle_0_sincritmb(((NF64)(X60Qx_18 + X60Qx_20)));
      X60Qx_17 = X60Qx_22;}}
  else {
    {
      NF64 X60Qx_23;
      if  (narrow_3) {
        {
          NF64 X60Qx_24 = toSingle_0_sincritmb(((NF64)(ar_1 * bi_1)));
          X60Qx_23 = X60Qx_24;}}
      else {
        {
          X60Qx_23 = ((NF64)(ar_1 * bi_1));}}
      ;
      NF64 X60Qx_25;
      if  (narrow_3) {
        {
          NF64 X60Qx_26 = toSingle_0_sincritmb(((NF64)(ai_1 * br_1)));
          X60Qx_25 = X60Qx_26;}}
      else {
        {
          X60Qx_25 = ((NF64)(ai_1 * br_1));}}
      ;
      X60Qx_17 = ((NF64)(X60Qx_23 + X60Qx_25));}}
  ;
  result_9 = X60Qx_17;
  return result_9;}
static inline Complex_0_Ilfacl51_ask5c81m5 product_0_coml2yl7h1(Complex_0_Ilfacl51_ask5c81m5 a_1, Complex_0_Ilfacl51_ask5c81m5 b_1, NB8 narrow_4){
  Complex_0_Ilfacl51_ask5c81m5 result_10;
  NF64 X60Qx_27 = productRe_0_coml2yl7h1(a_1.re_0, a_1.im_0, b_1.re_0, b_1.im_0, narrow_4);
  NF64 X60Qx_28 = productIm_0_coml2yl7h1(a_1.re_0, a_1.im_0, b_1.re_0, b_1.im_0, narrow_4);
  result_10 = (Complex_0_Ilfacl51_ask5c81m5){
    .re_0 = X60Qx_27, .im_0 = X60Qx_28}
  ;
  return result_10;}
static inline Complex_0_Ilfacl51_ask5c81m5 quotient_0_coml2yl7h1(Complex_0_Ilfacl51_ask5c81m5 a_2, Complex_0_Ilfacl51_ask5c81m5 b_2, NB8 narrow_5){
  Complex_0_Ilfacl51_ask5c81m5 result_11;
  NF64 br_2 = fabs_0_coml2yl7h1(b_2.re_0);
  NF64 bi_2 = fabs_0_coml2yl7h1(b_2.im_0);
  if  (bi_2 <= br_2) {
    {
      if  ((!(br_2 == 0.0))) {
        goto XC2QXB4Qcl_3;}
      ;
      XC2QXB4Qcz_4: ;
      if  ((!(bi_2 == 0.0))) {
        goto XC2QXB4Qcl_3;}
      ;
      XC2QXB4Qct_1: ;
      {
        NF64 X60Qx_29;
        if  (narrow_5) {
          {
            NF64 X60Qx_30 = toSingle_0_sincritmb(((NF64)(a_2.re_0 / br_2)));
            X60Qx_29 = X60Qx_30;}}
        else {
          {
            X60Qx_29 = ((NF64)(a_2.re_0 / br_2));}}
        ;
        NF64 X60Qx_31;
        if  (narrow_5) {
          {
            NF64 X60Qx_32 = toSingle_0_sincritmb(((NF64)(a_2.im_0 / bi_2)));
            X60Qx_31 = X60Qx_32;}}
        else {
          {
            X60Qx_31 = ((NF64)(a_2.im_0 / bi_2));}}
        ;
        result_11 = (Complex_0_Ilfacl51_ask5c81m5){
          .re_0 = X60Qx_29, .im_0 = X60Qx_31}
        ;}
      goto XC2QXB4Qce_2;
      XC2QXB4Qcl_3: ;
      {
        NF64 X60Qx_33;
        if  (narrow_5) {
          {
            NF64 X60Qx_34 = toSingle_0_sincritmb(((NF64)(b_2.im_0 / b_2.re_0)));
            X60Qx_33 = X60Qx_34;}}
        else {
          {
            X60Qx_33 = ((NF64)(b_2.im_0 / b_2.re_0));}}
        ;
        NF64 ratio_0 = X60Qx_33;
        NF64 X60Qx_35;
        if  (narrow_5) {
          {
            NF64 X60Qx_36;
            if  (narrow_5) {
              {
                NF64 X60Qx_37;
                if  (narrow_5) {
                  {
                    NF64 X60Qx_38 = toSingle_0_sincritmb(((NF64)(b_2.im_0 * ratio_0)));
                    X60Qx_37 = X60Qx_38;}}
                else {
                  {
                    X60Qx_37 = ((NF64)(b_2.im_0 * ratio_0));}}
                ;
                NF64 X60Qx_39 = toSingle_0_sincritmb(((NF64)(b_2.re_0 + X60Qx_37)));
                X60Qx_36 = X60Qx_39;}}
            else {
              {
                NF64 X60Qx_40;
                if  (narrow_5) {
                  {
                    NF64 X60Qx_41 = toSingle_0_sincritmb(((NF64)(b_2.im_0 * ratio_0)));
                    X60Qx_40 = X60Qx_41;}}
                else {
                  {
                    X60Qx_40 = ((NF64)(b_2.im_0 * ratio_0));}}
                ;
                X60Qx_36 = ((NF64)(b_2.re_0 + X60Qx_40));}}
            ;
            NF64 X60Qx_42 = toSingle_0_sincritmb(((NF64)(1.0 / X60Qx_36)));
            X60Qx_35 = X60Qx_42;}}
        else {
          {
            NF64 X60Qx_43;
            if  (narrow_5) {
              {
                NF64 X60Qx_44;
                if  (narrow_5) {
                  {
                    NF64 X60Qx_45 = toSingle_0_sincritmb(((NF64)(b_2.im_0 * ratio_0)));
                    X60Qx_44 = X60Qx_45;}}
                else {
                  {
                    X60Qx_44 = ((NF64)(b_2.im_0 * ratio_0));}}
                ;
                NF64 X60Qx_46 = toSingle_0_sincritmb(((NF64)(b_2.re_0 + X60Qx_44)));
                X60Qx_43 = X60Qx_46;}}
            else {
              {
                NF64 X60Qx_47;
                if  (narrow_5) {
                  {
                    NF64 X60Qx_48 = toSingle_0_sincritmb(((NF64)(b_2.im_0 * ratio_0)));
                    X60Qx_47 = X60Qx_48;}}
                else {
                  {
                    X60Qx_47 = ((NF64)(b_2.im_0 * ratio_0));}}
                ;
                X60Qx_43 = ((NF64)(b_2.re_0 + X60Qx_47));}}
            ;
            X60Qx_35 = ((NF64)(1.0 / X60Qx_43));}}
        ;
        NF64 scale_0 = X60Qx_35;
        NF64 X60Qx_49;
        if  (narrow_5) {
          {
            NF64 X60Qx_50;
            if  (narrow_5) {
              {
                NF64 X60Qx_51;
                if  (narrow_5) {
                  {
                    NF64 X60Qx_52 = toSingle_0_sincritmb(((NF64)(a_2.im_0 * ratio_0)));
                    X60Qx_51 = X60Qx_52;}}
                else {
                  {
                    X60Qx_51 = ((NF64)(a_2.im_0 * ratio_0));}}
                ;
                NF64 X60Qx_53 = toSingle_0_sincritmb(((NF64)(a_2.re_0 + X60Qx_51)));
                X60Qx_50 = X60Qx_53;}}
            else {
              {
                NF64 X60Qx_54;
                if  (narrow_5) {
                  {
                    NF64 X60Qx_55 = toSingle_0_sincritmb(((NF64)(a_2.im_0 * ratio_0)));
                    X60Qx_54 = X60Qx_55;}}
                else {
                  {
                    X60Qx_54 = ((NF64)(a_2.im_0 * ratio_0));}}
                ;
                X60Qx_50 = ((NF64)(a_2.re_0 + X60Qx_54));}}
            ;
            NF64 X60Qx_56 = toSingle_0_sincritmb(((NF64)(X60Qx_50 * scale_0)));
            X60Qx_49 = X60Qx_56;}}
        else {
          {
            NF64 X60Qx_57;
            if  (narrow_5) {
              {
                NF64 X60Qx_58;
                if  (narrow_5) {
                  {
                    NF64 X60Qx_59 = toSingle_0_sincritmb(((NF64)(a_2.im_0 * ratio_0)));
                    X60Qx_58 = X60Qx_59;}}
                else {
                  {
                    X60Qx_58 = ((NF64)(a_2.im_0 * ratio_0));}}
                ;
                NF64 X60Qx_60 = toSingle_0_sincritmb(((NF64)(a_2.re_0 + X60Qx_58)));
                X60Qx_57 = X60Qx_60;}}
            else {
              {
                NF64 X60Qx_61;
                if  (narrow_5) {
                  {
                    NF64 X60Qx_62 = toSingle_0_sincritmb(((NF64)(a_2.im_0 * ratio_0)));
                    X60Qx_61 = X60Qx_62;}}
                else {
                  {
                    X60Qx_61 = ((NF64)(a_2.im_0 * ratio_0));}}
                ;
                X60Qx_57 = ((NF64)(a_2.re_0 + X60Qx_61));}}
            ;
            X60Qx_49 = ((NF64)(X60Qx_57 * scale_0));}}
        ;
        NF64 X60Qx_63;
        if  (narrow_5) {
          {
            NF64 X60Qx_64;
            if  (narrow_5) {
              {
                NF64 X60Qx_65;
                if  (narrow_5) {
                  {
                    NF64 X60Qx_66 = toSingle_0_sincritmb(((NF64)(a_2.re_0 * ratio_0)));
                    X60Qx_65 = X60Qx_66;}}
                else {
                  {
                    X60Qx_65 = ((NF64)(a_2.re_0 * ratio_0));}}
                ;
                NF64 X60Qx_67 = toSingle_0_sincritmb(((NF64)(a_2.im_0 - X60Qx_65)));
                X60Qx_64 = X60Qx_67;}}
            else {
              {
                NF64 X60Qx_68;
                if  (narrow_5) {
                  {
                    NF64 X60Qx_69 = toSingle_0_sincritmb(((NF64)(a_2.re_0 * ratio_0)));
                    X60Qx_68 = X60Qx_69;}}
                else {
                  {
                    X60Qx_68 = ((NF64)(a_2.re_0 * ratio_0));}}
                ;
                X60Qx_64 = ((NF64)(a_2.im_0 - X60Qx_68));}}
            ;
            NF64 X60Qx_70 = toSingle_0_sincritmb(((NF64)(X60Qx_64 * scale_0)));
            X60Qx_63 = X60Qx_70;}}
        else {
          {
            NF64 X60Qx_71;
            if  (narrow_5) {
              {
                NF64 X60Qx_72;
                if  (narrow_5) {
                  {
                    NF64 X60Qx_73 = toSingle_0_sincritmb(((NF64)(a_2.re_0 * ratio_0)));
                    X60Qx_72 = X60Qx_73;}}
                else {
                  {
                    X60Qx_72 = ((NF64)(a_2.re_0 * ratio_0));}}
                ;
                NF64 X60Qx_74 = toSingle_0_sincritmb(((NF64)(a_2.im_0 - X60Qx_72)));
                X60Qx_71 = X60Qx_74;}}
            else {
              {
                NF64 X60Qx_75;
                if  (narrow_5) {
                  {
                    NF64 X60Qx_76 = toSingle_0_sincritmb(((NF64)(a_2.re_0 * ratio_0)));
                    X60Qx_75 = X60Qx_76;}}
                else {
                  {
                    X60Qx_75 = ((NF64)(a_2.re_0 * ratio_0));}}
                ;
                X60Qx_71 = ((NF64)(a_2.im_0 - X60Qx_75));}}
            ;
            X60Qx_63 = ((NF64)(X60Qx_71 * scale_0));}}
        ;
        result_11 = (Complex_0_Ilfacl51_ask5c81m5){
          .re_0 = X60Qx_49, .im_0 = X60Qx_63}
        ;}
      XC2QXB4Qce_2: ;}}
  else {
    {
      NF64 X60Qx_77;
      if  (narrow_5) {
        {
          NF64 X60Qx_78 = toSingle_0_sincritmb(((NF64)(b_2.re_0 / b_2.im_0)));
          X60Qx_77 = X60Qx_78;}}
      else {
        {
          X60Qx_77 = ((NF64)(b_2.re_0 / b_2.im_0));}}
      ;
      NF64 ratio_1 = X60Qx_77;
      NF64 X60Qx_79;
      if  (narrow_5) {
        {
          NF64 X60Qx_80;
          if  (narrow_5) {
            {
              NF64 X60Qx_81;
              if  (narrow_5) {
                {
                  NF64 X60Qx_82 = toSingle_0_sincritmb(((NF64)(b_2.re_0 * ratio_1)));
                  X60Qx_81 = X60Qx_82;}}
              else {
                {
                  X60Qx_81 = ((NF64)(b_2.re_0 * ratio_1));}}
              ;
              NF64 X60Qx_83 = toSingle_0_sincritmb(((NF64)(b_2.im_0 + X60Qx_81)));
              X60Qx_80 = X60Qx_83;}}
          else {
            {
              NF64 X60Qx_84;
              if  (narrow_5) {
                {
                  NF64 X60Qx_85 = toSingle_0_sincritmb(((NF64)(b_2.re_0 * ratio_1)));
                  X60Qx_84 = X60Qx_85;}}
              else {
                {
                  X60Qx_84 = ((NF64)(b_2.re_0 * ratio_1));}}
              ;
              X60Qx_80 = ((NF64)(b_2.im_0 + X60Qx_84));}}
          ;
          NF64 X60Qx_86 = toSingle_0_sincritmb(((NF64)(1.0 / X60Qx_80)));
          X60Qx_79 = X60Qx_86;}}
      else {
        {
          NF64 X60Qx_87;
          if  (narrow_5) {
            {
              NF64 X60Qx_88;
              if  (narrow_5) {
                {
                  NF64 X60Qx_89 = toSingle_0_sincritmb(((NF64)(b_2.re_0 * ratio_1)));
                  X60Qx_88 = X60Qx_89;}}
              else {
                {
                  X60Qx_88 = ((NF64)(b_2.re_0 * ratio_1));}}
              ;
              NF64 X60Qx_90 = toSingle_0_sincritmb(((NF64)(b_2.im_0 + X60Qx_88)));
              X60Qx_87 = X60Qx_90;}}
          else {
            {
              NF64 X60Qx_91;
              if  (narrow_5) {
                {
                  NF64 X60Qx_92 = toSingle_0_sincritmb(((NF64)(b_2.re_0 * ratio_1)));
                  X60Qx_91 = X60Qx_92;}}
              else {
                {
                  X60Qx_91 = ((NF64)(b_2.re_0 * ratio_1));}}
              ;
              X60Qx_87 = ((NF64)(b_2.im_0 + X60Qx_91));}}
          ;
          X60Qx_79 = ((NF64)(1.0 / X60Qx_87));}}
      ;
      NF64 scale_1 = X60Qx_79;
      NF64 X60Qx_93;
      if  (narrow_5) {
        {
          NF64 X60Qx_94;
          if  (narrow_5) {
            {
              NF64 X60Qx_95;
              if  (narrow_5) {
                {
                  NF64 X60Qx_96 = toSingle_0_sincritmb(((NF64)(a_2.re_0 * ratio_1)));
                  X60Qx_95 = X60Qx_96;}}
              else {
                {
                  X60Qx_95 = ((NF64)(a_2.re_0 * ratio_1));}}
              ;
              NF64 X60Qx_97 = toSingle_0_sincritmb(((NF64)(X60Qx_95 + a_2.im_0)));
              X60Qx_94 = X60Qx_97;}}
          else {
            {
              NF64 X60Qx_98;
              if  (narrow_5) {
                {
                  NF64 X60Qx_99 = toSingle_0_sincritmb(((NF64)(a_2.re_0 * ratio_1)));
                  X60Qx_98 = X60Qx_99;}}
              else {
                {
                  X60Qx_98 = ((NF64)(a_2.re_0 * ratio_1));}}
              ;
              X60Qx_94 = ((NF64)(X60Qx_98 + a_2.im_0));}}
          ;
          NF64 X60Qx_100 = toSingle_0_sincritmb(((NF64)(X60Qx_94 * scale_1)));
          X60Qx_93 = X60Qx_100;}}
      else {
        {
          NF64 X60Qx_101;
          if  (narrow_5) {
            {
              NF64 X60Qx_102;
              if  (narrow_5) {
                {
                  NF64 X60Qx_103 = toSingle_0_sincritmb(((NF64)(a_2.re_0 * ratio_1)));
                  X60Qx_102 = X60Qx_103;}}
              else {
                {
                  X60Qx_102 = ((NF64)(a_2.re_0 * ratio_1));}}
              ;
              NF64 X60Qx_104 = toSingle_0_sincritmb(((NF64)(X60Qx_102 + a_2.im_0)));
              X60Qx_101 = X60Qx_104;}}
          else {
            {
              NF64 X60Qx_105;
              if  (narrow_5) {
                {
                  NF64 X60Qx_106 = toSingle_0_sincritmb(((NF64)(a_2.re_0 * ratio_1)));
                  X60Qx_105 = X60Qx_106;}}
              else {
                {
                  X60Qx_105 = ((NF64)(a_2.re_0 * ratio_1));}}
              ;
              X60Qx_101 = ((NF64)(X60Qx_105 + a_2.im_0));}}
          ;
          X60Qx_93 = ((NF64)(X60Qx_101 * scale_1));}}
      ;
      NF64 X60Qx_107;
      if  (narrow_5) {
        {
          NF64 X60Qx_108;
          if  (narrow_5) {
            {
              NF64 X60Qx_109;
              if  (narrow_5) {
                {
                  NF64 X60Qx_110 = toSingle_0_sincritmb(((NF64)(a_2.im_0 * ratio_1)));
                  X60Qx_109 = X60Qx_110;}}
              else {
                {
                  X60Qx_109 = ((NF64)(a_2.im_0 * ratio_1));}}
              ;
              NF64 X60Qx_111 = toSingle_0_sincritmb(((NF64)(X60Qx_109 - a_2.re_0)));
              X60Qx_108 = X60Qx_111;}}
          else {
            {
              NF64 X60Qx_112;
              if  (narrow_5) {
                {
                  NF64 X60Qx_113 = toSingle_0_sincritmb(((NF64)(a_2.im_0 * ratio_1)));
                  X60Qx_112 = X60Qx_113;}}
              else {
                {
                  X60Qx_112 = ((NF64)(a_2.im_0 * ratio_1));}}
              ;
              X60Qx_108 = ((NF64)(X60Qx_112 - a_2.re_0));}}
          ;
          NF64 X60Qx_114 = toSingle_0_sincritmb(((NF64)(X60Qx_108 * scale_1)));
          X60Qx_107 = X60Qx_114;}}
      else {
        {
          NF64 X60Qx_115;
          if  (narrow_5) {
            {
              NF64 X60Qx_116;
              if  (narrow_5) {
                {
                  NF64 X60Qx_117 = toSingle_0_sincritmb(((NF64)(a_2.im_0 * ratio_1)));
                  X60Qx_116 = X60Qx_117;}}
              else {
                {
                  X60Qx_116 = ((NF64)(a_2.im_0 * ratio_1));}}
              ;
              NF64 X60Qx_118 = toSingle_0_sincritmb(((NF64)(X60Qx_116 - a_2.re_0)));
              X60Qx_115 = X60Qx_118;}}
          else {
            {
              NF64 X60Qx_119;
              if  (narrow_5) {
                {
                  NF64 X60Qx_120 = toSingle_0_sincritmb(((NF64)(a_2.im_0 * ratio_1)));
                  X60Qx_119 = X60Qx_120;}}
              else {
                {
                  X60Qx_119 = ((NF64)(a_2.im_0 * ratio_1));}}
              ;
              X60Qx_115 = ((NF64)(X60Qx_119 - a_2.re_0));}}
          ;
          X60Qx_107 = ((NF64)(X60Qx_115 * scale_1));}}
      ;
      result_11 = (Complex_0_Ilfacl51_ask5c81m5){
        .re_0 = X60Qx_93, .im_0 = X60Qx_107}
      ;}}
  ;
  return result_11;}
static inline Complex_0_Ilfacl51_ask5c81m5 reciprocal_0_coml2yl7h1(Complex_0_Ilfacl51_ask5c81m5 a_3, NB8 narrow_6){
  Complex_0_Ilfacl51_ask5c81m5 result_12;
  NF64 X60Qx_121 = fabs_0_coml2yl7h1(a_3.im_0);
  NF64 X60Qx_122 = fabs_0_coml2yl7h1(a_3.re_0);
  if  (X60Qx_121 <= X60Qx_122) {
    {
      NF64 X60Qx_123;
      if  (narrow_6) {
        {
          NF64 X60Qx_124 = toSingle_0_sincritmb(((NF64)(a_3.im_0 / a_3.re_0)));
          X60Qx_123 = X60Qx_124;}}
      else {
        {
          X60Qx_123 = ((NF64)(a_3.im_0 / a_3.re_0));}}
      ;
      NF64 ratio_2 = X60Qx_123;
      NF64 X60Qx_125;
      if  (narrow_6) {
        {
          NF64 X60Qx_126;
          if  (narrow_6) {
            {
              NF64 X60Qx_127 = toSingle_0_sincritmb(((NF64)(a_3.im_0 * ratio_2)));
              X60Qx_126 = X60Qx_127;}}
          else {
            {
              X60Qx_126 = ((NF64)(a_3.im_0 * ratio_2));}}
          ;
          NF64 X60Qx_128 = toSingle_0_sincritmb(((NF64)(a_3.re_0 + X60Qx_126)));
          X60Qx_125 = X60Qx_128;}}
      else {
        {
          NF64 X60Qx_129;
          if  (narrow_6) {
            {
              NF64 X60Qx_130 = toSingle_0_sincritmb(((NF64)(a_3.im_0 * ratio_2)));
              X60Qx_129 = X60Qx_130;}}
          else {
            {
              X60Qx_129 = ((NF64)(a_3.im_0 * ratio_2));}}
          ;
          X60Qx_125 = ((NF64)(a_3.re_0 + X60Qx_129));}}
      ;
      NF64 size_1 = X60Qx_125;
      NF64 X60Qx_131;
      if  (narrow_6) {
        {
          NF64 X60Qx_132 = toSingle_0_sincritmb(((NF64)(1.0 / size_1)));
          X60Qx_131 = X60Qx_132;}}
      else {
        {
          X60Qx_131 = ((NF64)(1.0 / size_1));}}
      ;
      NF64 X60Qx_133;
      if  (narrow_6) {
        {
          NF64 X60Qx_134 = toSingle_0_sincritmb(((NF64)(((NF64)- ratio_2) / size_1)));
          X60Qx_133 = X60Qx_134;}}
      else {
        {
          X60Qx_133 = ((NF64)(((NF64)- ratio_2) / size_1));}}
      ;
      result_12 = (Complex_0_Ilfacl51_ask5c81m5){
        .re_0 = X60Qx_131, .im_0 = X60Qx_133}
      ;}}
  else {
    {
      NF64 X60Qx_135;
      if  (narrow_6) {
        {
          NF64 X60Qx_136 = toSingle_0_sincritmb(((NF64)(a_3.re_0 / a_3.im_0)));
          X60Qx_135 = X60Qx_136;}}
      else {
        {
          X60Qx_135 = ((NF64)(a_3.re_0 / a_3.im_0));}}
      ;
      NF64 ratio_3 = X60Qx_135;
      NF64 X60Qx_137;
      if  (narrow_6) {
        {
          NF64 X60Qx_138;
          if  (narrow_6) {
            {
              NF64 X60Qx_139 = toSingle_0_sincritmb(((NF64)(a_3.re_0 * ratio_3)));
              X60Qx_138 = X60Qx_139;}}
          else {
            {
              X60Qx_138 = ((NF64)(a_3.re_0 * ratio_3));}}
          ;
          NF64 X60Qx_140 = toSingle_0_sincritmb(((NF64)(X60Qx_138 + a_3.im_0)));
          X60Qx_137 = X60Qx_140;}}
      else {
        {
          NF64 X60Qx_141;
          if  (narrow_6) {
            {
              NF64 X60Qx_142 = toSingle_0_sincritmb(((NF64)(a_3.re_0 * ratio_3)));
              X60Qx_141 = X60Qx_142;}}
          else {
            {
              X60Qx_141 = ((NF64)(a_3.re_0 * ratio_3));}}
          ;
          X60Qx_137 = ((NF64)(X60Qx_141 + a_3.im_0));}}
      ;
      NF64 size_2 = X60Qx_137;
      NF64 X60Qx_143;
      if  (narrow_6) {
        {
          NF64 X60Qx_144 = toSingle_0_sincritmb(((NF64)(ratio_3 / size_2)));
          X60Qx_143 = X60Qx_144;}}
      else {
        {
          X60Qx_143 = ((NF64)(ratio_3 / size_2));}}
      ;
      NF64 X60Qx_145;
      if  (narrow_6) {
        {
          NF64 X60Qx_146 = toSingle_0_sincritmb(((NF64)(-1.0 / size_2)));
          X60Qx_145 = X60Qx_146;}}
      else {
        {
          X60Qx_145 = ((NF64)(-1.0 / size_2));}}
      ;
      result_12 = (Complex_0_Ilfacl51_ask5c81m5){
        .re_0 = X60Qx_143, .im_0 = X60Qx_145}
      ;}}
  ;
  return result_12;}
Complex_0_Ilfacl51_ask5c81m5 direction_0_coml2yl7h1(Complex_0_Ilfacl51_ask5c81m5 a_4, NB8 narrow_7){
  Complex_0_Ilfacl51_ask5c81m5 result_13;
  NF64 X60Qx_147;
  if  (narrow_7) {
    {
      NF64 X60Qx_148 = hypot_1_powl74wog(a_4.re_0, a_4.im_0);
      NF64 X60Qx_149 = toSingle_0_sincritmb(X60Qx_148);
      X60Qx_147 = X60Qx_149;}}
  else {
    {
      NF64 X60Qx_150 = hypot_1_powl74wog(a_4.re_0, a_4.im_0);
      X60Qx_147 = X60Qx_150;}}
  ;
  NF64 size_3 = X60Qx_147;
  NB8 X60Qx_151 = isNan_0_coml2yl7h1(size_3);
  if  (X60Qx_151) {
    {
      result_13 = (Complex_0_Ilfacl51_ask5c81m5){
        .re_0 = NAN, .im_0 = NAN}
      ;}}
  else {
    {
      NB8 X60Qx_152 = isInf_0_coml2yl7h1(size_3);
      if  (X60Qx_152) {
        {
          NB8 X60Qx_153 = isInf_0_coml2yl7h1(a_4.re_0);
          if  (X60Qx_153) {
            {
              NB8 X60Qx_154 = isInf_0_coml2yl7h1(a_4.im_0);
              if  (X60Qx_154) {
                {
                  result_13 = (Complex_0_Ilfacl51_ask5c81m5){
                    .re_0 = NAN, .im_0 = NAN}
                  ;}}
              else {
                {
                  NF64 X60Qx_155;
                  if  (0.0 < a_4.re_0) {
                    {
                      X60Qx_155 = 1.0;}}
                  else {
                    {
                      X60Qx_155 = -1.0;}}
                  ;
                  result_13 = (Complex_0_Ilfacl51_ask5c81m5){
                    .re_0 = X60Qx_155, .im_0 = 0.0}
                  ;}}
              ;}}
          else {
            {
              NF64 X60Qx_156;
              if  (0.0 < a_4.im_0) {
                {
                  X60Qx_156 = 1.0;}}
              else {
                {
                  X60Qx_156 = -1.0;}}
              ;
              result_13 = (Complex_0_Ilfacl51_ask5c81m5){
                .re_0 = 0.0, .im_0 = X60Qx_156}
              ;}}
          ;}}
      else {
        {
          if  (size_3 == 0.0) {
            {
              result_13 = (Complex_0_Ilfacl51_ask5c81m5){
                .re_0 = 0.0, .im_0 = 0.0}
              ;}}
          else {
            {
              NF64 X60Qx_157;
              if  (narrow_7) {
                {
                  NF64 X60Qx_158 = toSingle_0_sincritmb(((NF64)(a_4.re_0 / size_3)));
                  X60Qx_157 = X60Qx_158;}}
              else {
                {
                  X60Qx_157 = ((NF64)(a_4.re_0 / size_3));}}
              ;
              NF64 X60Qx_159;
              if  (narrow_7) {
                {
                  NF64 X60Qx_160 = toSingle_0_sincritmb(((NF64)(a_4.im_0 / size_3)));
                  X60Qx_159 = X60Qx_160;}}
              else {
                {
                  X60Qx_159 = ((NF64)(a_4.im_0 / size_3));}}
              ;
              result_13 = (Complex_0_Ilfacl51_ask5c81m5){
                .re_0 = X60Qx_157, .im_0 = X60Qx_159}
              ;}}
          ;}}
      ;}}
  ;
  return result_13;}
Complex_0_Ilfacl51_ask5c81m5 scaledExp_0_coml2yl7h1(NF64 x_6, NF64 y_0, NB8 halved_0){
  Complex_0_Ilfacl51_ask5c81m5 result_14;
  NF64 size_4 = exp_1_exphgqim9(((NF64)(x_6 - ((NF64)1246.9717778273416))));
  NF64 X60Qx_161;
  if  (halved_0) {
    {
      X60Qx_161 = 2.113178124542661e+270;}}
  else {
    {
      X60Qx_161 = 4.226356249085322e+270;}}
  ;
  NF64 last_0 = X60Qx_161;
  NF64 X60Qx_162 = cos_1_trie5hbg31(y_0);
  NF64 X60Qx_163 = sin_1_trie5hbg31(y_0);
  result_14 = (Complex_0_Ilfacl51_ask5c81m5){
    .re_0 = ((NF64)(((NF64)(((NF64)(size_4 * X60Qx_162)) * 8.452712498170644e+270)) * last_0)), .im_0 = ((NF64)(((NF64)(((NF64)(size_4 * X60Qx_163)) * 8.452712498170644e+270)) * last_0))}
  ;
  return result_14;}
Complex_0_Ilfacl51_ask5c81m5 expOf_0_coml2yl7h1(Complex_0_Ilfacl51_ask5c81m5 z_0){
  Complex_0_Ilfacl51_ask5c81m5 result_15;
  X60Qt_0_IAtupleAfS64ZAfS64_coml2yl7h1 X60Qtmptup_0 = (X60Qt_0_IAtupleAfS64ZAfS64_coml2yl7h1){
    .fld_0 = z_0.re_0, .fld_1 = z_0.im_0}
  ;
  NF64 r_0 = X60Qtmptup_0.fld_0;
  NF64 i_0 = X60Qtmptup_0.fld_1;
  NB8 X60Qx_164 = isFinite_0_coml2yl7h1(r_0);
  if  (X60Qx_164) {
    {
      if  ((!(709.782712893384 <= r_0))) {
        goto XC2QXB4Qcl_3;}
      ;
      XC2QXB4Qcz_4: ;
      if  ((!(r_0 <= 1454.915931995325))) {
        goto XC2QXB4Qcl_3;}
      ;
      XC2QXB4Qct_1: ;
      {
        result_15 = scaledExp_0_coml2yl7h1(r_0, i_0, NIM_FALSE);}
      goto XC2QXB4Qce_2;
      XC2QXB4Qcl_3: ;
      {
        NB8 X60Qx_165 = isFinite_0_coml2yl7h1(i_0);
        if  (X60Qx_165) {
          {
            NF64 x_10 = exp_1_exphgqim9(r_0);
            NF64 X60Qx_166 = cos_1_trie5hbg31(i_0);
            NF64 X60Qx_167 = sin_1_trie5hbg31(i_0);
            result_15 = (Complex_0_Ilfacl51_ask5c81m5){
              .re_0 = ((NF64)(x_10 * X60Qx_166)), .im_0 = ((NF64)(x_10 * X60Qx_167))}
            ;}}
        else {
          {
            result_15 = (Complex_0_Ilfacl51_ask5c81m5){
              .re_0 = NAN, .im_0 = NAN}
            ;}}
        ;}
      XC2QXB4Qce_2: ;}}
  else {
    {
      NB8 X60Qx_168 = isNan_0_coml2yl7h1(r_0);
      if  (X60Qx_168) {
        {
          if  (i_0 == 0.0) {
            {
              result_15 = z_0;}}
          else {
            {
              result_15 = (Complex_0_Ilfacl51_ask5c81m5){
                .re_0 = r_0, .im_0 = NAN}
              ;}}
          ;}}
      else {
        {
          if  (0.0 < r_0) {
            {
              if  (i_0 == 0.0) {
                {
                  result_15 = z_0;}}
              else {
                {
                  NB8 X60Qx_169 = isFinite_0_coml2yl7h1(i_0);
                  if  (X60Qx_169) {
                    {
                      NF64 X60Qx_170 = cos_1_trie5hbg31(i_0);
                      NF64 X60Qx_171 = sin_1_trie5hbg31(i_0);
                      result_15 = (Complex_0_Ilfacl51_ask5c81m5){
                        .re_0 = ((NF64)(r_0 * X60Qx_170)), .im_0 = ((NF64)(r_0 * X60Qx_171))}
                      ;}}
                  else {
                    {
                      result_15 = (Complex_0_Ilfacl51_ask5c81m5){
                        .re_0 = r_0, .im_0 = NAN}
                      ;}}
                  ;}}
              ;}}
          else {
            {
              NB8 X60Qx_172 = isFinite_0_coml2yl7h1(i_0);
              if  (X60Qx_172) {
                {
                  NF64 X60Qx_173 = cos_1_trie5hbg31(i_0);
                  NF64 X60Qx_174 = sin_1_trie5hbg31(i_0);
                  result_15 = (Complex_0_Ilfacl51_ask5c81m5){
                    .re_0 = ((NF64)(0.0 * X60Qx_173)), .im_0 = ((NF64)(0.0 * X60Qx_174))}
                  ;}}
              else {
                {
                  result_15 = (Complex_0_Ilfacl51_ask5c81m5){
                    .re_0 = 0.0, .im_0 = 0.0}
                  ;}}
              ;}}
          ;}}
      ;}}
  ;
  return result_15;}
Complex_0_Ilfacl51_ask5c81m5 logOf_0_coml2yl7h1(Complex_0_Ilfacl51_ask5c81m5 z_1){
  Complex_0_Ilfacl51_ask5c81m5 result_16;
  NF64 ax_0 = fabs_0_coml2yl7h1(z_1.re_0);
  NF64 ay_0 = fabs_0_coml2yl7h1(z_1.im_0);
  NF64 size_5 = 0.0;
  if  (((NF64)4.4942328371557893e+307) < ax_0) {
    goto XC2QXB4Qct_1;}
  ;
  XC2QXB4Qcz_4: ;
  if  ((!(((NF64)4.4942328371557893e+307) < ay_0))) {
    goto XC2QXB4Qcl_3;}
  ;
  XC2QXB4Qct_1: ;
  {
    NF64 X60Qx_175 = hypot_1_powl74wog(((NF64)(ax_0 / 2.0)), ((NF64)(ay_0 / 2.0)));
    NF64 X60Qx_176 = ln_1_exphgqim9(X60Qx_175);
    size_5 = ((NF64)(X60Qx_176 + 0.6931471805599453));}
  goto XC2QXB4Qce_2;
  XC2QXB4Qcl_3: ;
  {
    if  ((!(ax_0 < 2.2250738585072014e-308))) {
      goto XC2QXB4Qcl_7;}
    ;
    XC2QXB4Qcz_8: ;
    if  ((!(ay_0 < 2.2250738585072014e-308))) {
      goto XC2QXB4Qcl_7;}
    ;
    XC2QXB4Qct_5: ;
    {
      if  (0.0 < ax_0) {
        goto XC2QXB4Qct_9;}
      ;
      XC2QXB4Qcz_12: ;
      if  ((!(0.0 < ay_0))) {
        goto XC2QXB4Qcl_11;}
      ;
      XC2QXB4Qct_9: ;
      {
        NF64 X60Qx_177 = hypot_1_powl74wog(((NF64)(ax_0 * 9007199254740992.0)), ((NF64)(ay_0 * 9007199254740992.0)));
        NF64 X60Qx_178 = ln_1_exphgqim9(X60Qx_177);
        size_5 = ((NF64)(X60Qx_178 - ((NF64)36.7368005696771)));}
      goto XC2QXB4Qce_10;
      XC2QXB4Qcl_11: ;
      {
        size_5 = ((NF64)- INF);}
      XC2QXB4Qce_10: ;}
    goto XC2QXB4Qce_6;
    XC2QXB4Qcl_7: ;
    {
      NF64 h_1 = hypot_1_powl74wog(ax_0, ay_0);
      if  ((!(0.71 <= h_1))) {
        goto XC2QXB4Qcl_15;}
      ;
      XC2QXB4Qcz_16: ;
      if  ((!(h_1 <= 1.73))) {
        goto XC2QXB4Qcl_15;}
      ;
      XC2QXB4Qct_13: ;
      {
        NF64 X60Qx_179;
        if  (ay_0 < ax_0) {
          {
            X60Qx_179 = ax_0;}}
        else {
          {
            X60Qx_179 = ay_0;}}
        ;
        NF64 most_0 = X60Qx_179;
        NF64 X60Qx_180;
        if  (ay_0 < ax_0) {
          {
            X60Qx_180 = ay_0;}}
        else {
          {
            X60Qx_180 = ax_0;}}
        ;
        NF64 least_0 = X60Qx_180;
        NF64 X60Qx_181 = log1p_1_exphgqim9(((NF64)(((NF64)(((NF64)(most_0 - 1.0)) * ((NF64)(most_0 + 1.0)))) + ((NF64)(least_0 * least_0)))));
        size_5 = ((NF64)(X60Qx_181 / 2.0));}
      goto XC2QXB4Qce_14;
      XC2QXB4Qcl_15: ;
      {
        size_5 = ln_1_exphgqim9(h_1);}
      XC2QXB4Qce_14: ;}
    XC2QXB4Qce_6: ;}
  XC2QXB4Qce_2: ;
  NF64 X60Qx_182 = arctan2_1_trie5hbg31(z_1.im_0, z_1.re_0);
  result_16 = (Complex_0_Ilfacl51_ask5c81m5){
    .re_0 = size_5, .im_0 = X60Qx_182}
  ;
  return result_16;}
Complex_0_Ilfacl51_ask5c81m5 expm1Of_0_coml2yl7h1(Complex_0_Ilfacl51_ask5c81m5 z_2, NB8 narrow_8){
  Complex_0_Ilfacl51_ask5c81m5 result_17;
  NF64 X60Qx_183;
  if  (narrow_8) {
    {
      NF64 X60Qx_184;
      if  (narrow_8) {
        {
          NF64 X60Qx_185 = toSingle_0_sincritmb(((NF64)(z_2.im_0 / 2.0)));
          X60Qx_184 = X60Qx_185;}}
      else {
        {
          X60Qx_184 = ((NF64)(z_2.im_0 / 2.0));}}
      ;
      NF64 X60Qx_186 = sin_1_trie5hbg31(X60Qx_184);
      NF64 X60Qx_187 = toSingle_0_sincritmb(X60Qx_186);
      X60Qx_183 = X60Qx_187;}}
  else {
    {
      NF64 X60Qx_188;
      if  (narrow_8) {
        {
          NF64 X60Qx_189 = toSingle_0_sincritmb(((NF64)(z_2.im_0 / 2.0)));
          X60Qx_188 = X60Qx_189;}}
      else {
        {
          X60Qx_188 = ((NF64)(z_2.im_0 / 2.0));}}
      ;
      NF64 X60Qx_190 = sin_1_trie5hbg31(X60Qx_188);
      X60Qx_183 = X60Qx_190;}}
  ;
  NF64 a_8 = X60Qx_183;
  NF64 X60Qx_191;
  if  (narrow_8) {
    {
      NF64 X60Qx_192;
      if  (narrow_8) {
        {
          NF64 X60Qx_193 = expm1_0_hypdm0qpw1(z_2.re_0);
          NF64 X60Qx_194 = toSingle_0_sincritmb(X60Qx_193);
          X60Qx_192 = X60Qx_194;}}
      else {
        {
          NF64 X60Qx_195 = expm1_0_hypdm0qpw1(z_2.re_0);
          X60Qx_192 = X60Qx_195;}}
      ;
      NF64 X60Qx_196;
      if  (narrow_8) {
        {
          NF64 X60Qx_197 = cos_1_trie5hbg31(z_2.im_0);
          NF64 X60Qx_198 = toSingle_0_sincritmb(X60Qx_197);
          X60Qx_196 = X60Qx_198;}}
      else {
        {
          NF64 X60Qx_199 = cos_1_trie5hbg31(z_2.im_0);
          X60Qx_196 = X60Qx_199;}}
      ;
      NF64 X60Qx_200 = toSingle_0_sincritmb(((NF64)(X60Qx_192 * X60Qx_196)));
      X60Qx_191 = X60Qx_200;}}
  else {
    {
      NF64 X60Qx_201;
      if  (narrow_8) {
        {
          NF64 X60Qx_202 = expm1_0_hypdm0qpw1(z_2.re_0);
          NF64 X60Qx_203 = toSingle_0_sincritmb(X60Qx_202);
          X60Qx_201 = X60Qx_203;}}
      else {
        {
          NF64 X60Qx_204 = expm1_0_hypdm0qpw1(z_2.re_0);
          X60Qx_201 = X60Qx_204;}}
      ;
      NF64 X60Qx_205;
      if  (narrow_8) {
        {
          NF64 X60Qx_206 = cos_1_trie5hbg31(z_2.im_0);
          NF64 X60Qx_207 = toSingle_0_sincritmb(X60Qx_206);
          X60Qx_205 = X60Qx_207;}}
      else {
        {
          NF64 X60Qx_208 = cos_1_trie5hbg31(z_2.im_0);
          X60Qx_205 = X60Qx_208;}}
      ;
      X60Qx_191 = ((NF64)(X60Qx_201 * X60Qx_205));}}
  ;
  NF64 wave_0 = X60Qx_191;
  NF64 X60Qx_209;
  if  (narrow_8) {
    {
      NF64 X60Qx_210;
      if  (narrow_8) {
        {
          NF64 X60Qx_211;
          if  (narrow_8) {
            {
              NF64 X60Qx_212 = toSingle_0_sincritmb(((NF64)(2.0 * a_8)));
              X60Qx_211 = X60Qx_212;}}
          else {
            {
              X60Qx_211 = ((NF64)(2.0 * a_8));}}
          ;
          NF64 X60Qx_213 = toSingle_0_sincritmb(((NF64)(X60Qx_211 * a_8)));
          X60Qx_210 = X60Qx_213;}}
      else {
        {
          NF64 X60Qx_214;
          if  (narrow_8) {
            {
              NF64 X60Qx_215 = toSingle_0_sincritmb(((NF64)(2.0 * a_8)));
              X60Qx_214 = X60Qx_215;}}
          else {
            {
              X60Qx_214 = ((NF64)(2.0 * a_8));}}
          ;
          X60Qx_210 = ((NF64)(X60Qx_214 * a_8));}}
      ;
      NF64 X60Qx_216 = toSingle_0_sincritmb(((NF64)(wave_0 - X60Qx_210)));
      X60Qx_209 = X60Qx_216;}}
  else {
    {
      NF64 X60Qx_217;
      if  (narrow_8) {
        {
          NF64 X60Qx_218;
          if  (narrow_8) {
            {
              NF64 X60Qx_219 = toSingle_0_sincritmb(((NF64)(2.0 * a_8)));
              X60Qx_218 = X60Qx_219;}}
          else {
            {
              X60Qx_218 = ((NF64)(2.0 * a_8));}}
          ;
          NF64 X60Qx_220 = toSingle_0_sincritmb(((NF64)(X60Qx_218 * a_8)));
          X60Qx_217 = X60Qx_220;}}
      else {
        {
          NF64 X60Qx_221;
          if  (narrow_8) {
            {
              NF64 X60Qx_222 = toSingle_0_sincritmb(((NF64)(2.0 * a_8)));
              X60Qx_221 = X60Qx_222;}}
          else {
            {
              X60Qx_221 = ((NF64)(2.0 * a_8));}}
          ;
          X60Qx_217 = ((NF64)(X60Qx_221 * a_8));}}
      ;
      X60Qx_209 = ((NF64)(wave_0 - X60Qx_217));}}
  ;
  NF64 X60Qx_223;
  if  (narrow_8) {
    {
      NF64 X60Qx_224;
      if  (narrow_8) {
        {
          NF64 X60Qx_225 = exp_1_exphgqim9(z_2.re_0);
          NF64 X60Qx_226 = toSingle_0_sincritmb(X60Qx_225);
          X60Qx_224 = X60Qx_226;}}
      else {
        {
          NF64 X60Qx_227 = exp_1_exphgqim9(z_2.re_0);
          X60Qx_224 = X60Qx_227;}}
      ;
      NF64 X60Qx_228;
      if  (narrow_8) {
        {
          NF64 X60Qx_229 = sin_1_trie5hbg31(z_2.im_0);
          NF64 X60Qx_230 = toSingle_0_sincritmb(X60Qx_229);
          X60Qx_228 = X60Qx_230;}}
      else {
        {
          NF64 X60Qx_231 = sin_1_trie5hbg31(z_2.im_0);
          X60Qx_228 = X60Qx_231;}}
      ;
      NF64 X60Qx_232 = toSingle_0_sincritmb(((NF64)(X60Qx_224 * X60Qx_228)));
      X60Qx_223 = X60Qx_232;}}
  else {
    {
      NF64 X60Qx_233;
      if  (narrow_8) {
        {
          NF64 X60Qx_234 = exp_1_exphgqim9(z_2.re_0);
          NF64 X60Qx_235 = toSingle_0_sincritmb(X60Qx_234);
          X60Qx_233 = X60Qx_235;}}
      else {
        {
          NF64 X60Qx_236 = exp_1_exphgqim9(z_2.re_0);
          X60Qx_233 = X60Qx_236;}}
      ;
      NF64 X60Qx_237;
      if  (narrow_8) {
        {
          NF64 X60Qx_238 = sin_1_trie5hbg31(z_2.im_0);
          NF64 X60Qx_239 = toSingle_0_sincritmb(X60Qx_238);
          X60Qx_237 = X60Qx_239;}}
      else {
        {
          NF64 X60Qx_240 = sin_1_trie5hbg31(z_2.im_0);
          X60Qx_237 = X60Qx_240;}}
      ;
      X60Qx_223 = ((NF64)(X60Qx_233 * X60Qx_237));}}
  ;
  result_17 = (Complex_0_Ilfacl51_ask5c81m5){
    .re_0 = X60Qx_209, .im_0 = X60Qx_223}
  ;
  return result_17;}
Complex_0_Ilfacl51_ask5c81m5 log1pOf_0_coml2yl7h1(Complex_0_Ilfacl51_ask5c81m5 z_3, NB8 narrow_9){
  Complex_0_Ilfacl51_ask5c81m5 result_18;
  NF64 X60Qx_241;
  if  (narrow_9) {
    {
      NF64 X60Qx_242 = toSingle_0_sincritmb(((NF64)(z_3.re_0 + 1.0)));
      X60Qx_241 = X60Qx_242;}}
  else {
    {
      X60Qx_241 = ((NF64)(z_3.re_0 + 1.0));}}
  ;
  NF64 right_0 = X60Qx_241;
  NF64 X60Qx_243;
  if  (narrow_9) {
    {
      NF64 X60Qx_244 = hypot_1_powl74wog(right_0, z_3.im_0);
      NF64 X60Qx_245 = toSingle_0_sincritmb(X60Qx_244);
      X60Qx_243 = X60Qx_245;}}
  else {
    {
      NF64 X60Qx_246 = hypot_1_powl74wog(right_0, z_3.im_0);
      X60Qx_243 = X60Qx_246;}}
  ;
  NF64 size_6 = X60Qx_243;
  NF64 X60Qx_247;
  if  (narrow_9) {
    {
      NF64 X60Qx_248 = ln_1_exphgqim9(size_6);
      NF64 X60Qx_249 = toSingle_0_sincritmb(X60Qx_248);
      X60Qx_247 = X60Qx_249;}}
  else {
    {
      NF64 X60Qx_250 = ln_1_exphgqim9(size_6);
      X60Qx_247 = X60Qx_250;}}
  ;
  NF64 X60Qx_251;
  if  (narrow_9) {
    {
      NF64 X60Qx_252 = arctan2_1_trie5hbg31(z_3.im_0, right_0);
      NF64 X60Qx_253 = toSingle_0_sincritmb(X60Qx_252);
      X60Qx_251 = X60Qx_253;}}
  else {
    {
      NF64 X60Qx_254 = arctan2_1_trie5hbg31(z_3.im_0, right_0);
      X60Qx_251 = X60Qx_254;}}
  ;
  result_18 = (Complex_0_Ilfacl51_ask5c81m5){
    .re_0 = X60Qx_247, .im_0 = X60Qx_251}
  ;
  return result_18;}
Complex_0_Ilfacl51_ask5c81m5 sqrtOf_0_coml2yl7h1(Complex_0_Ilfacl51_ask5c81m5 z_4){
  Complex_0_Ilfacl51_ask5c81m5 result_19;
  NF64 a_9 = z_4.re_0;
  NF64 b_6 = z_4.im_0;
  if  ((!(a_9 == 0.0))) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qcz_3: ;
  if  ((!(b_6 == 0.0))) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qct_1: ;
  {
    result_19 = (Complex_0_Ilfacl51_ask5c81m5){
      .re_0 = 0.0, .im_0 = b_6}
    ;
    return result_19;}
  XC2QXB4Qce_2: ;
  NB8 X60Qx_255 = isInf_0_coml2yl7h1(b_6);
  if  (X60Qx_255) {
    {
      result_19 = (Complex_0_Ilfacl51_ask5c81m5){
        .re_0 = INF, .im_0 = b_6}
      ;
      return result_19;}}
  ;
  NB8 X60Qx_256 = isNan_0_coml2yl7h1(a_9);
  if  (X60Qx_256) {
    {
      result_19 = (Complex_0_Ilfacl51_ask5c81m5){
        .re_0 = a_9, .im_0 = NAN}
      ;
      return result_19;}}
  ;
  NB8 X60Qx_257 = isInf_0_coml2yl7h1(a_9);
  if  (X60Qx_257) {
    {
      if  (a_9 < 0.0) {
        {
          NF64 X60Qx_258 = fabs_0_coml2yl7h1(((NF64)(b_6 - b_6)));
          NF64 X60Qx_259 = signed_0_coml2yl7h1(a_9, b_6);
          result_19 = (Complex_0_Ilfacl51_ask5c81m5){
            .re_0 = X60Qx_258, .im_0 = X60Qx_259}
          ;
          return result_19;}}
      else {
        {
          NF64 X60Qx_260 = signed_0_coml2yl7h1(((NF64)(b_6 - b_6)), b_6);
          result_19 = (Complex_0_Ilfacl51_ask5c81m5){
            .re_0 = a_9, .im_0 = X60Qx_260}
          ;
          return result_19;}}
      ;}}
  ;
  NB8 X60Qx_261;
  NF64 X60Qx_262 = fabs_0_coml2yl7h1(a_9);
  if  (((NF64)7.446288774449766e+307) <= X60Qx_262) {
    {
      X60Qx_261 = NIM_TRUE;}}
  else {
    {
      NF64 X60Qx_263 = fabs_0_coml2yl7h1(b_6);
      X60Qx_261 = (((NF64)7.446288774449766e+307) <= X60Qx_263);}}
  ;
  NB8 large_0 = X60Qx_261;
  if  (large_0) {
    {
      a_9 = ((NF64)(a_9 * 0.25));
      b_6 = ((NF64)(b_6 * 0.25));}}
  ;
  if  (0.0 <= a_9) {
    {
      NF64 X60Qx_264 = hypot_1_powl74wog(a_9, b_6);
      NF64 t_0 = __builtin_sqrt(((NF64)(((NF64)(a_9 + X60Qx_264)) * 0.5)));
      result_19 = (Complex_0_Ilfacl51_ask5c81m5){
        .re_0 = t_0, .im_0 = ((NF64)(b_6 / ((NF64)(2.0 * t_0))))}
      ;}}
  else {
    {
      NF64 X60Qx_265 = hypot_1_powl74wog(a_9, b_6);
      NF64 t_1 = __builtin_sqrt(((NF64)(((NF64)(((NF64)- a_9) + X60Qx_265)) * 0.5)));
      NF64 X60Qx_266 = fabs_0_coml2yl7h1(b_6);
      NF64 X60Qx_267 = signed_0_coml2yl7h1(t_1, b_6);
      result_19 = (Complex_0_Ilfacl51_ask5c81m5){
        .re_0 = ((NF64)(X60Qx_266 / ((NF64)(2.0 * t_1)))), .im_0 = X60Qx_267}
      ;}}
  ;
  if  (large_0) {
    {
      result_19 = (Complex_0_Ilfacl51_ask5c81m5){
        .re_0 = ((NF64)(result_19.re_0 * 2.0)), .im_0 = ((NF64)(result_19.im_0 * 2.0))}
      ;}}
  ;
  return result_19;}
Complex_0_Ilfacl51_ask5c81m5 power_1_coml2yl7h1(Complex_0_Ilfacl51_ask5c81m5 a_5, Complex_0_Ilfacl51_ask5c81m5 b_3, NB8 narrow_10){
  Complex_0_Ilfacl51_ask5c81m5 result_20;
  if  ((!(b_3.re_0 == 0.0))) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qcz_3: ;
  if  ((!(b_3.im_0 == 0.0))) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qct_1: ;
  {
    result_20 = (Complex_0_Ilfacl51_ask5c81m5){
      .re_0 = 1.0, .im_0 = 0.0}
    ;
    return result_20;}
  XC2QXB4Qce_2: ;
  if  ((!(a_5.re_0 == 0.0))) {
    goto XC2QXB4Qce_5;}
  ;
  XC2QXB4Qcz_6: ;
  if  ((!(a_5.im_0 == 0.0))) {
    goto XC2QXB4Qce_5;}
  ;
  XC2QXB4Qct_4: ;
  {
    if  (0.0 < b_3.re_0) {
      {
        result_20 = (Complex_0_Ilfacl51_ask5c81m5){
          .re_0 = 0.0, .im_0 = 0.0}
        ;
        return result_20;}}
    else {
      {
        result_20 = (Complex_0_Ilfacl51_ask5c81m5){
          .re_0 = NAN, .im_0 = NAN}
        ;
        return result_20;}}
    ;}
  XC2QXB4Qce_5: ;
  {
    if  ((!(b_3.im_0 == 0.0))) {
      {
        goto X60QL_269;}}
    ;
    if  ((!(-100.0 < b_3.re_0))) {
      {
        goto X60QL_269;}}
    ;
    if  ((!(b_3.re_0 < 100.0))) {
      {
        goto X60QL_269;}}
    ;
    {
      NF64 X60Qx_270 = floor_1_rou5f6hwp(b_3.re_0);
      if  ((!(X60Qx_270 == b_3.re_0))) {
        {
          goto X60QL_269;}}
      ;}
    NI64 n_0 = ((NI64)b_3.re_0);
    if  (n_0 == IL64(1)) {
      {
        return a_5;}}
    ;
    if  (n_0 == IL64(2)) {
      {
        Complex_0_Ilfacl51_ask5c81m5 X60Qx_271 = product_0_coml2yl7h1(a_5, a_5, narrow_10);
        return X60Qx_271;}}
    ;
    if  (n_0 == IL64(3)) {
      {
        Complex_0_Ilfacl51_ask5c81m5 X60Qx_272 = product_0_coml2yl7h1(a_5, a_5, narrow_10);
        Complex_0_Ilfacl51_ask5c81m5 X60Qx_273 = product_0_coml2yl7h1(a_5, X60Qx_272, narrow_10);
        return X60Qx_273;}}
    ;
    NB8 negative_0 = (n_0 < IL64(0));
    if  (negative_0) {
      {
        n_0 = ((NI64)- n_0);}}
    ;
    result_20 = (Complex_0_Ilfacl51_ask5c81m5){
      .re_0 = 1.0, .im_0 = 0.0}
    ;
    Complex_0_Ilfacl51_ask5c81m5 square_0 = a_5;
    if  (((NI64)(n_0 % IL64(2))) == IL64(1)) {
      {
        result_20 = product_0_coml2yl7h1(result_20, square_0, narrow_10);}}
    ;
    n_0 = ((NI64)(n_0 / IL64(2)));
    if  (n_0 == IL64(0)) {
      {
        goto XC2QXB4Qlx_7;}}
    ;
    while  (NIM_TRUE) {
      square_0 = product_0_coml2yl7h1(square_0, square_0, narrow_10);
      if  (((NI64)(n_0 % IL64(2))) == IL64(1)) {
        {
          result_20 = product_0_coml2yl7h1(result_20, square_0, narrow_10);}}
      ;
      n_0 = ((NI64)(n_0 / IL64(2)));
      if (!((!(n_0 == IL64(0))))) break;}
    XC2QXB4Qlx_7: ;
    if  (negative_0) {
      {
        result_20 = quotient_0_coml2yl7h1((Complex_0_Ilfacl51_ask5c81m5){
          .re_0 = 1.0, .im_0 = 0.0}
        , result_20, narrow_10);}}
    ;}
  goto X60QL_268;
  X60QL_269: ;
  {
    Complex_0_Ilfacl51_ask5c81m5 l_0 = logOf_0_coml2yl7h1(a_5);
    Complex_0_Ilfacl51_ask5c81m5 X60Qx_274 = product_0_coml2yl7h1(l_0, b_3, NIM_FALSE);
    Complex_0_Ilfacl51_ask5c81m5 e_0 = expOf_0_coml2yl7h1(X60Qx_274);
    NF64 X60Qx_275;
    if  (narrow_10) {
      {
        NF64 X60Qx_276 = toSingle_0_sincritmb(e_0.re_0);
        X60Qx_275 = X60Qx_276;}}
    else {
      {
        X60Qx_275 = e_0.re_0;}}
    ;
    NF64 X60Qx_277;
    if  (narrow_10) {
      {
        NF64 X60Qx_278 = toSingle_0_sincritmb(e_0.im_0);
        X60Qx_277 = X60Qx_278;}}
    else {
      {
        X60Qx_277 = e_0.im_0;}}
    ;
    result_20 = (Complex_0_Ilfacl51_ask5c81m5){
      .re_0 = X60Qx_275, .im_0 = X60Qx_277}
    ;}
  X60QL_268: ;
  return result_20;}
Complex_0_Ilfacl51_ask5c81m5 coshOf_0_coml2yl7h1(Complex_0_Ilfacl51_ask5c81m5 z_5){
  Complex_0_Ilfacl51_ask5c81m5 result_21;
  X60Qt_0_IAtupleAfS64ZAfS64_coml2yl7h1 X60Qtmptup_1 = (X60Qt_0_IAtupleAfS64ZAfS64_coml2yl7h1){
    .fld_0 = z_5.re_0, .fld_1 = z_5.im_0}
  ;
  NF64 x_11 = X60Qtmptup_1.fld_0;
  NF64 y_4 = X60Qtmptup_1.fld_1;
  NF64 ax_1 = fabs_0_coml2yl7h1(x_11);
  {
    NB8 X60Qx_281 = isFinite_0_coml2yl7h1(x_11);
    if  ((!X60Qx_281)) {
      {
        goto X60QL_280;}}
    ;
    {
      NB8 X60Qx_282 = isFinite_0_coml2yl7h1(y_4);
      if  ((!X60Qx_282)) {
        {
          goto X60QL_280;}}
      ;}
    if  (y_4 == 0.0) {
      {
        NF64 X60Qx_283 = cosh_1_hypdm0qpw1(x_11);
        result_21 = (Complex_0_Ilfacl51_ask5c81m5){
          .re_0 = X60Qx_283, .im_0 = ((NF64)(x_11 * y_4))}
        ;}}
    else {
      {
        if  (ax_1 < 22.0) {
          {
            NF64 X60Qx_284 = cosh_1_hypdm0qpw1(x_11);
            NF64 X60Qx_285 = cos_1_trie5hbg31(y_4);
            NF64 X60Qx_286 = sinh_1_hypdm0qpw1(x_11);
            NF64 X60Qx_287 = sin_1_trie5hbg31(y_4);
            result_21 = (Complex_0_Ilfacl51_ask5c81m5){
              .re_0 = ((NF64)(X60Qx_284 * X60Qx_285)), .im_0 = ((NF64)(X60Qx_286 * X60Qx_287))}
            ;}}
        else {
          {
            if  (ax_1 < 709.782712893384) {
              {
                NF64 X60Qx_288 = exp_1_exphgqim9(ax_1);
                NF64 h_2 = ((NF64)(X60Qx_288 * 0.5));
                NF64 X60Qx_289 = cos_1_trie5hbg31(y_4);
                NF64 X60Qx_290 = signed_0_coml2yl7h1(h_2, x_11);
                NF64 X60Qx_291 = sin_1_trie5hbg31(y_4);
                result_21 = (Complex_0_Ilfacl51_ask5c81m5){
                  .re_0 = ((NF64)(h_2 * X60Qx_289)), .im_0 = ((NF64)(X60Qx_290 * X60Qx_291))}
                ;}}
            else {
              {
                if  (ax_1 < 1454.915931995325) {
                  {
                    Complex_0_Ilfacl51_ask5c81m5 e_1 = scaledExp_0_coml2yl7h1(ax_1, y_4, NIM_TRUE);
                    NF64 X60Qx_292 = signed_0_coml2yl7h1(1.0, x_11);
                    result_21 = (Complex_0_Ilfacl51_ask5c81m5){
                      .re_0 = e_1.re_0, .im_0 = ((NF64)(e_1.im_0 * X60Qx_292))}
                    ;}}
                else {
                  {
                    NF64 h_3 = ((NF64)(8.98846567431158e+307 * x_11));
                    NF64 X60Qx_293 = cos_1_trie5hbg31(y_4);
                    NF64 X60Qx_294 = sin_1_trie5hbg31(y_4);
                    result_21 = (Complex_0_Ilfacl51_ask5c81m5){
                      .re_0 = ((NF64)(((NF64)(h_3 * h_3)) * X60Qx_293)), .im_0 = ((NF64)(h_3 * X60Qx_294))}
                    ;}}
                ;}}
            ;}}
        ;}}
    ;}
  goto X60QL_279;
  X60QL_280: ;
  {
    if  ((!(x_11 == 0.0))) {
      {
        goto X60QL_295;}}
    ;
    {
      NB8 X60Qx_296 = isFinite_0_coml2yl7h1(y_4);
      if  (X60Qx_296) {
        {
          goto X60QL_295;}}
      ;}
    result_21 = (Complex_0_Ilfacl51_ask5c81m5){
      .re_0 = NAN, .im_0 = 0.0}
    ;}
  goto X60QL_279;
  X60QL_295: ;
  {
    if  ((!(y_4 == 0.0))) {
      {
        goto X60QL_297;}}
    ;
    {
      NB8 X60Qx_298 = isFinite_0_coml2yl7h1(x_11);
      if  (X60Qx_298) {
        {
          goto X60QL_297;}}
      ;}
    NF64 X60Qx_299 = signed_0_coml2yl7h1(0.0, x_11);
    result_21 = (Complex_0_Ilfacl51_ask5c81m5){
      .re_0 = ((NF64)(x_11 * x_11)), .im_0 = ((NF64)(X60Qx_299 * y_4))}
    ;}
  goto X60QL_279;
  X60QL_297: ;
  {
    NB8 X60Qx_302 = isFinite_0_coml2yl7h1(x_11);
    if  (X60Qx_302) {
      {
        goto X60QL_301;}}
    ;
    {
      NB8 X60Qx_303 = isNan_0_coml2yl7h1(x_11);
      if  ((!X60Qx_303)) {
        {
          goto X60QL_300;}}
      ;}
    X60QL_301: ;
    result_21 = (Complex_0_Ilfacl51_ask5c81m5){
      .re_0 = NAN, .im_0 = NAN}
    ;}
  goto X60QL_279;
  X60QL_300: ;
  {
    NB8 X60Qx_305 = isFinite_0_coml2yl7h1(y_4);
    if  (X60Qx_305) {
      {
        goto X60QL_304;}}
    ;
    result_21 = (Complex_0_Ilfacl51_ask5c81m5){
      .re_0 = ((NF64)(x_11 * x_11)), .im_0 = NAN}
    ;}
  goto X60QL_279;
  X60QL_304: ;
  {
    NF64 X60Qx_306 = cos_1_trie5hbg31(y_4);
    NF64 X60Qx_307 = sin_1_trie5hbg31(y_4);
    result_21 = (Complex_0_Ilfacl51_ask5c81m5){
      .re_0 = ((NF64)(((NF64)(x_11 * x_11)) * X60Qx_306)), .im_0 = ((NF64)(x_11 * X60Qx_307))}
    ;}
  X60QL_279: ;
  return result_21;}
Complex_0_Ilfacl51_ask5c81m5 sinhOf_0_coml2yl7h1(Complex_0_Ilfacl51_ask5c81m5 z_6){
  Complex_0_Ilfacl51_ask5c81m5 result_22;
  X60Qt_0_IAtupleAfS64ZAfS64_coml2yl7h1 X60Qtmptup_2 = (X60Qt_0_IAtupleAfS64ZAfS64_coml2yl7h1){
    .fld_0 = z_6.re_0, .fld_1 = z_6.im_0}
  ;
  NF64 x_12 = X60Qtmptup_2.fld_0;
  NF64 y_5 = X60Qtmptup_2.fld_1;
  NF64 ax_2 = fabs_0_coml2yl7h1(x_12);
  {
    NB8 X60Qx_310 = isFinite_0_coml2yl7h1(x_12);
    if  ((!X60Qx_310)) {
      {
        goto X60QL_309;}}
    ;
    {
      NB8 X60Qx_311 = isFinite_0_coml2yl7h1(y_5);
      if  ((!X60Qx_311)) {
        {
          goto X60QL_309;}}
      ;}
    if  (y_5 == 0.0) {
      {
        NF64 X60Qx_312 = sinh_1_hypdm0qpw1(x_12);
        result_22 = (Complex_0_Ilfacl51_ask5c81m5){
          .re_0 = X60Qx_312, .im_0 = y_5}
        ;}}
    else {
      {
        if  (ax_2 < 22.0) {
          {
            NF64 X60Qx_313 = sinh_1_hypdm0qpw1(x_12);
            NF64 X60Qx_314 = cos_1_trie5hbg31(y_5);
            NF64 X60Qx_315 = cosh_1_hypdm0qpw1(x_12);
            NF64 X60Qx_316 = sin_1_trie5hbg31(y_5);
            result_22 = (Complex_0_Ilfacl51_ask5c81m5){
              .re_0 = ((NF64)(X60Qx_313 * X60Qx_314)), .im_0 = ((NF64)(X60Qx_315 * X60Qx_316))}
            ;}}
        else {
          {
            if  (ax_2 < 709.782712893384) {
              {
                NF64 X60Qx_317 = exp_1_exphgqim9(ax_2);
                NF64 h_4 = ((NF64)(X60Qx_317 * 0.5));
                NF64 X60Qx_318 = signed_0_coml2yl7h1(h_4, x_12);
                NF64 X60Qx_319 = cos_1_trie5hbg31(y_5);
                NF64 X60Qx_320 = sin_1_trie5hbg31(y_5);
                result_22 = (Complex_0_Ilfacl51_ask5c81m5){
                  .re_0 = ((NF64)(X60Qx_318 * X60Qx_319)), .im_0 = ((NF64)(h_4 * X60Qx_320))}
                ;}}
            else {
              {
                if  (ax_2 < 1454.915931995325) {
                  {
                    Complex_0_Ilfacl51_ask5c81m5 e_2 = scaledExp_0_coml2yl7h1(ax_2, y_5, NIM_TRUE);
                    NF64 X60Qx_321 = signed_0_coml2yl7h1(1.0, x_12);
                    result_22 = (Complex_0_Ilfacl51_ask5c81m5){
                      .re_0 = ((NF64)(e_2.re_0 * X60Qx_321)), .im_0 = e_2.im_0}
                    ;}}
                else {
                  {
                    NF64 h_5 = ((NF64)(8.98846567431158e+307 * x_12));
                    NF64 X60Qx_322 = cos_1_trie5hbg31(y_5);
                    NF64 X60Qx_323 = sin_1_trie5hbg31(y_5);
                    result_22 = (Complex_0_Ilfacl51_ask5c81m5){
                      .re_0 = ((NF64)(h_5 * X60Qx_322)), .im_0 = ((NF64)(((NF64)(h_5 * h_5)) * X60Qx_323))}
                    ;}}
                ;}}
            ;}}
        ;}}
    ;}
  goto X60QL_308;
  X60QL_309: ;
  {
    if  ((!(x_12 == 0.0))) {
      {
        goto X60QL_324;}}
    ;
    {
      NB8 X60Qx_325 = isFinite_0_coml2yl7h1(y_5);
      if  (X60Qx_325) {
        {
          goto X60QL_324;}}
      ;}
    result_22 = (Complex_0_Ilfacl51_ask5c81m5){
      .re_0 = 0.0, .im_0 = NAN}
    ;}
  goto X60QL_308;
  X60QL_324: ;
  {
    if  ((!(y_5 == 0.0))) {
      {
        goto X60QL_326;}}
    ;
    {
      NB8 X60Qx_327 = isFinite_0_coml2yl7h1(x_12);
      if  (X60Qx_327) {
        {
          goto X60QL_326;}}
      ;}
    result_22 = z_6;}
  goto X60QL_308;
  X60QL_326: ;
  {
    NB8 X60Qx_330 = isFinite_0_coml2yl7h1(x_12);
    if  (X60Qx_330) {
      {
        goto X60QL_329;}}
    ;
    {
      NB8 X60Qx_331 = isNan_0_coml2yl7h1(x_12);
      if  ((!X60Qx_331)) {
        {
          goto X60QL_328;}}
      ;}
    X60QL_329: ;
    result_22 = (Complex_0_Ilfacl51_ask5c81m5){
      .re_0 = NAN, .im_0 = NAN}
    ;}
  goto X60QL_308;
  X60QL_328: ;
  {
    NB8 X60Qx_333 = isFinite_0_coml2yl7h1(y_5);
    if  (X60Qx_333) {
      {
        goto X60QL_332;}}
    ;
    result_22 = (Complex_0_Ilfacl51_ask5c81m5){
      .re_0 = ((NF64)(x_12 * x_12)), .im_0 = NAN}
    ;}
  goto X60QL_308;
  X60QL_332: ;
  {
    NF64 X60Qx_334 = cos_1_trie5hbg31(y_5);
    NF64 X60Qx_335 = sin_1_trie5hbg31(y_5);
    result_22 = (Complex_0_Ilfacl51_ask5c81m5){
      .re_0 = ((NF64)(x_12 * X60Qx_334)), .im_0 = ((NF64)(INF * X60Qx_335))}
    ;}
  X60QL_308: ;
  return result_22;}
Complex_0_Ilfacl51_ask5c81m5 tanhOf_0_coml2yl7h1(Complex_0_Ilfacl51_ask5c81m5 z_7){
  Complex_0_Ilfacl51_ask5c81m5 result_23;
  X60Qt_0_IAtupleAfS64ZAfS64_coml2yl7h1 X60Qtmptup_3 = (X60Qt_0_IAtupleAfS64ZAfS64_coml2yl7h1){
    .fld_0 = z_7.re_0, .fld_1 = z_7.im_0}
  ;
  NF64 x_13 = X60Qtmptup_3.fld_0;
  NF64 y_6 = X60Qtmptup_3.fld_1;
  NB8 X60Qx_336 = isFinite_0_coml2yl7h1(x_13);
  if  ((!X60Qx_336)) {
    {
      NB8 X60Qx_337 = isNan_0_coml2yl7h1(x_13);
      if  (X60Qx_337) {
        {
          NF64 X60Qx_338;
          if  (y_6 == 0.0) {
            {
              X60Qx_338 = y_6;}}
          else {
            {
              X60Qx_338 = x_13;}}
          ;
          result_23 = (Complex_0_Ilfacl51_ask5c81m5){
            .re_0 = x_13, .im_0 = X60Qx_338}
          ;
          return result_23;}}
      ;
      NF64 X60Qx_339 = signed_0_coml2yl7h1(1.0, x_13);
      NF64 X60Qx_340;
      NB8 X60Qx_341 = isFinite_0_coml2yl7h1(y_6);
      if  (X60Qx_341) {
        {
          NF64 X60Qx_342 = sin_1_trie5hbg31(y_6);
          NF64 X60Qx_343 = cos_1_trie5hbg31(y_6);
          X60Qx_340 = ((NF64)(X60Qx_342 * X60Qx_343));}}
      else {
        {
          X60Qx_340 = y_6;}}
      ;
      NF64 X60Qx_344 = signed_0_coml2yl7h1(0.0, X60Qx_340);
      result_23 = (Complex_0_Ilfacl51_ask5c81m5){
        .re_0 = X60Qx_339, .im_0 = X60Qx_344}
      ;
      return result_23;}}
  ;
  NB8 X60Qx_345 = isFinite_0_coml2yl7h1(y_6);
  if  ((!X60Qx_345)) {
    {
      result_23 = (Complex_0_Ilfacl51_ask5c81m5){
        .re_0 = NAN, .im_0 = NAN}
      ;
      return result_23;}}
  ;
  NF64 X60Qx_346 = fabs_0_coml2yl7h1(x_13);
  if  (22.0 <= X60Qx_346) {
    {
      NF64 X60Qx_347 = fabs_0_coml2yl7h1(x_13);
      NF64 small_0 = exp_1_exphgqim9(((NF64)- X60Qx_347));
      NF64 X60Qx_348 = signed_0_coml2yl7h1(1.0, x_13);
      NF64 X60Qx_349 = sin_1_trie5hbg31(y_6);
      NF64 X60Qx_350 = cos_1_trie5hbg31(y_6);
      result_23 = (Complex_0_Ilfacl51_ask5c81m5){
        .re_0 = X60Qx_348, .im_0 = ((NF64)(((NF64)(((NF64)(((NF64)(4.0 * X60Qx_349)) * X60Qx_350)) * small_0)) * small_0))}
      ;
      return result_23;}}
  ;
  NF64 t_2 = tan_1_trie5hbg31(y_6);
  NF64 beta_0 = ((NF64)(1.0 + ((NF64)(t_2 * t_2))));
  NF64 s_0 = sinh_1_hypdm0qpw1(x_13);
  NF64 rho_0 = __builtin_sqrt(((NF64)(1.0 + ((NF64)(s_0 * s_0)))));
  NF64 size_7 = ((NF64)(1.0 + ((NF64)(((NF64)(beta_0 * s_0)) * s_0))));
  result_23 = (Complex_0_Ilfacl51_ask5c81m5){
    .re_0 = ((NF64)(((NF64)(((NF64)(beta_0 * rho_0)) * s_0)) / size_7)), .im_0 = ((NF64)(t_2 / size_7))}
  ;
  return result_23;}
NF64 f_0_coml2yl7h1(NF64 a_6, NF64 b_4, NF64 h_0){
  NF64 result_24;
  if  (b_4 < 0.0) {
    {
      result_24 = ((NF64)(((NF64)(h_0 - b_4)) / 2.0));}}
  else {
    {
      if  (b_4 == 0.0) {
        {
          result_24 = ((NF64)(a_6 / 2.0));}}
      else {
        {
          result_24 = ((NF64)(((NF64)(((NF64)(a_6 * a_6)) / ((NF64)(h_0 + b_4)))) / 2.0));}}
      ;}}
  ;
  return result_24;}
void hardWork_0_coml2yl7h1(HardWork_0_coml2yl7h1* w_0, NF64 x_7, NF64 y_1){
  NF64 r_1 = hypot_1_powl74wog(x_7, ((NF64)(y_1 + 1.0)));
  NF64 s_1 = hypot_1_powl74wog(x_7, ((NF64)(y_1 - 1.0)));
  NF64 a_10 = ((NF64)(((NF64)(r_1 + s_1)) / 2.0));
  if  (a_10 < 1.0) {
    {
      a_10 = 1.0;}}
  ;
  if  (a_10 < 10.0) {
    {
      if  ((!(y_1 == 1.0))) {
        goto XC2QXB4Qcl_3;}
      ;
      XC2QXB4Qcz_4: ;
      if  ((!(x_7 < ((NF64)3.851859888774472e-34)))) {
        goto XC2QXB4Qcl_3;}
      ;
      XC2QXB4Qct_1: ;
      {
        NF64 X60Qx_351 = __builtin_sqrt(x_7);
        (*w_0).rx_0 = X60Qx_351;}
      goto XC2QXB4Qce_2;
      XC2QXB4Qcl_3: ;
      {
        NF64 X60Qx_352 = fabs_0_coml2yl7h1(((NF64)(y_1 - 1.0)));
        if  (((NF64)(2.220446049250313e-16 * X60Qx_352)) <= x_7) {
          {
            NF64 X60Qx_353 = f_0_coml2yl7h1(x_7, ((NF64)(1.0 + y_1)), r_1);
            NF64 X60Qx_354 = f_0_coml2yl7h1(x_7, ((NF64)(1.0 - y_1)), s_1);
            NF64 less1_0 = ((NF64)(X60Qx_353 + X60Qx_354));
            NF64 X60Qx_355 = __builtin_sqrt(((NF64)(less1_0 * ((NF64)(a_10 + 1.0)))));
            NF64 X60Qx_356 = log1p_1_exphgqim9(((NF64)(less1_0 + X60Qx_355)));
            (*w_0).rx_0 = X60Qx_356;}}
        else {
          {
            if  (y_1 < 1.0) {
              {
                NF64 X60Qx_357 = __builtin_sqrt(((NF64)(((NF64)(1.0 - y_1)) * ((NF64)(1.0 + y_1)))));
                (*w_0).rx_0 = ((NF64)(x_7 / X60Qx_357));}}
            else {
              {
                NF64 X60Qx_358 = __builtin_sqrt(((NF64)(((NF64)(y_1 - 1.0)) * ((NF64)(y_1 + 1.0)))));
                NF64 X60Qx_359 = log1p_1_exphgqim9(((NF64)(((NF64)(y_1 - 1.0)) + X60Qx_358)));
                (*w_0).rx_0 = X60Qx_359;}}
            ;}}
        ;}
      XC2QXB4Qce_2: ;}}
  else {
    {
      NF64 X60Qx_360 = __builtin_sqrt(((NF64)(((NF64)(a_10 * a_10)) - 1.0)));
      NF64 X60Qx_361 = ln_1_exphgqim9(((NF64)(a_10 + X60Qx_360)));
      (*w_0).rx_0 = X60Qx_361;}}
  ;
  (*w_0).y_0 = y_1;
  if  (y_1 < 5.966672584960166e-154) {
    {
      (*w_0).usable_0 = NIM_FALSE;
      (*w_0).root_0 = ((NF64)(a_10 * ((NF64)9007199254740992.0)));
      (*w_0).y_0 = ((NF64)(y_1 * ((NF64)9007199254740992.0)));
      return;}}
  ;
  (*w_0).b_0 = ((NF64)(y_1 / a_10));
  (*w_0).usable_0 = NIM_TRUE;
  if  (0.6417 < (*w_0).b_0) {
    {
      (*w_0).usable_0 = NIM_FALSE;
      if  ((!(y_1 == 1.0))) {
        goto XC2QXB4Qcl_7;}
      ;
      XC2QXB4Qcz_8: ;
      if  ((!(x_7 < ((NF64)1.734723475976807e-18)))) {
        goto XC2QXB4Qcl_7;}
      ;
      XC2QXB4Qct_5: ;
      {
        NF64 X60Qx_362 = __builtin_sqrt(x_7);
        NF64 X60Qx_363 = __builtin_sqrt(((NF64)(((NF64)(a_10 + y_1)) / 2.0)));
        (*w_0).root_0 = ((NF64)(X60Qx_362 * X60Qx_363));}
      goto XC2QXB4Qce_6;
      XC2QXB4Qcl_7: ;
      {
        NF64 X60Qx_364 = fabs_0_coml2yl7h1(((NF64)(y_1 - 1.0)));
        if  (((NF64)(2.220446049250313e-16 * X60Qx_364)) <= x_7) {
          {
            NF64 X60Qx_365 = f_0_coml2yl7h1(x_7, ((NF64)(y_1 + 1.0)), r_1);
            NF64 X60Qx_366 = f_0_coml2yl7h1(x_7, ((NF64)(y_1 - 1.0)), s_1);
            NF64 lessY_0 = ((NF64)(X60Qx_365 + X60Qx_366));
            NF64 X60Qx_367 = __builtin_sqrt(((NF64)(lessY_0 * ((NF64)(a_10 + y_1)))));
            (*w_0).root_0 = X60Qx_367;}}
        else {
          {
            if  (1.0 < y_1) {
              {
                NF64 X60Qx_368 = __builtin_sqrt(((NF64)(((NF64)(y_1 + 1.0)) * ((NF64)(y_1 - 1.0)))));
                (*w_0).root_0 = ((NF64)(((NF64)(((NF64)(x_7 * ((NF64)8.112963841460668e+31))) * y_1)) / X60Qx_368));
                (*w_0).y_0 = ((NF64)(y_1 * ((NF64)8.112963841460668e+31)));}}
            else {
              {
                NF64 X60Qx_369 = __builtin_sqrt(((NF64)(((NF64)(1.0 - y_1)) * ((NF64)(1.0 + y_1)))));
                (*w_0).root_0 = X60Qx_369;}}
            ;}}
        ;}
      XC2QXB4Qce_6: ;}}
  ;}
Complex_0_Ilfacl51_ask5c81m5 largeLog_0_coml2yl7h1(NF64 x_8, NF64 y_2){
  Complex_0_Ilfacl51_ask5c81m5 result_25;
  NF64 ax_3 = fabs_0_coml2yl7h1(x_8);
  NF64 ay_1 = fabs_0_coml2yl7h1(y_2);
  if  (ax_3 < ay_1) {
    {
      NF64 t_3 = ax_3;
      ax_3 = ay_1;
      ay_1 = t_3;}}
  ;
  NF64 size_8 = 0.0;
  if  (((NF64)8.988465674311579e+307) < ax_3) {
    {
      NF64 X60Qx_370 = hypot_1_powl74wog(((NF64)(x_8 / 2.718281828459045)), ((NF64)(y_2 / 2.718281828459045)));
      NF64 X60Qx_371 = ln_1_exphgqim9(X60Qx_370);
      size_8 = ((NF64)(X60Qx_371 + 1.0));}}
  else {
    {
      if  (3.351951982485649e+153 < ax_3) {
        goto XC2QXB4Qct_1;}
      ;
      XC2QXB4Qcz_4: ;
      if  ((!(ay_1 < 1.4916681462400413e-154))) {
        goto XC2QXB4Qcl_3;}
      ;
      XC2QXB4Qct_1: ;
      {
        NF64 X60Qx_372 = hypot_1_powl74wog(x_8, y_2);
        size_8 = ln_1_exphgqim9(X60Qx_372);}
      goto XC2QXB4Qce_2;
      XC2QXB4Qcl_3: ;
      {
        NF64 X60Qx_373 = ln_1_exphgqim9(((NF64)(((NF64)(ax_3 * ax_3)) + ((NF64)(ay_1 * ay_1)))));
        size_8 = ((NF64)(X60Qx_373 / 2.0));}
      XC2QXB4Qce_2: ;}}
  ;
  NF64 X60Qx_374 = arctan2_1_trie5hbg31(y_2, x_8);
  result_25 = (Complex_0_Ilfacl51_ask5c81m5){
    .re_0 = size_8, .im_0 = X60Qx_374}
  ;
  return result_25;}
Complex_0_Ilfacl51_ask5c81m5 acosOf_0_coml2yl7h1(Complex_0_Ilfacl51_ask5c81m5 z_8){
  Complex_0_Ilfacl51_ask5c81m5 result_26;
  X60Qt_0_IAtupleAfS64ZAfS64_coml2yl7h1 X60Qtmptup_4 = (X60Qt_0_IAtupleAfS64ZAfS64_coml2yl7h1){
    .fld_0 = z_8.re_0, .fld_1 = z_8.im_0}
  ;
  NF64 x_14 = X60Qtmptup_4.fld_0;
  NF64 y_7 = X60Qtmptup_4.fld_1;
  NF64 ax_4 = fabs_0_coml2yl7h1(x_14);
  NF64 ay_2 = fabs_0_coml2yl7h1(y_7);
  {
    NB8 X60Qx_377 = isNan_0_coml2yl7h1(x_14);
    if  (X60Qx_377) {
      {
        goto X60QL_376;}}
    ;
    {
      NB8 X60Qx_378 = isNan_0_coml2yl7h1(y_7);
      if  ((!X60Qx_378)) {
        {
          goto X60QL_375;}}
      ;}
    X60QL_376: ;
    NB8 X60Qx_379 = isInf_0_coml2yl7h1(x_14);
    if  (X60Qx_379) {
      {
        result_26 = (Complex_0_Ilfacl51_ask5c81m5){
          .re_0 = NAN, .im_0 = ((NF64)- INF)}
        ;
        return result_26;}}
    ;
    NB8 X60Qx_380 = isInf_0_coml2yl7h1(y_7);
    if  (X60Qx_380) {
      {
        result_26 = (Complex_0_Ilfacl51_ask5c81m5){
          .re_0 = NAN, .im_0 = ((NF64)- y_7)}
        ;
        return result_26;}}
    ;
    if  (x_14 == 0.0) {
      {
        result_26 = (Complex_0_Ilfacl51_ask5c81m5){
          .re_0 = 1.5707963267948966, .im_0 = NAN}
        ;
        return result_26;}}
    ;
    result_26 = (Complex_0_Ilfacl51_ask5c81m5){
      .re_0 = NAN, .im_0 = NAN}
    ;
    return result_26;}
  X60QL_375: ;
  if  (4503599627370496.0 < ax_4) {
    goto XC2QXB4Qct_1;}
  ;
  XC2QXB4Qcz_3: ;
  if  ((!(4503599627370496.0 < ay_2))) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qct_1: ;
  {
    Complex_0_Ilfacl51_ask5c81m5 w_1 = largeLog_0_coml2yl7h1(x_14, y_7);
    NF64 ry_0 = ((NF64)(w_1.re_0 + 0.6931471805599453));
    NF64 X60Qx_381 = fabs_0_coml2yl7h1(w_1.im_0);
    NF64 X60Qx_382;
    NB8 X60Qx_383 = minus_0_coml2yl7h1(y_7);
    if  (X60Qx_383) {
      {
        X60Qx_382 = ry_0;}}
    else {
      {
        X60Qx_382 = ((NF64)- ry_0);}}
    ;
    result_26 = (Complex_0_Ilfacl51_ask5c81m5){
      .re_0 = X60Qx_381, .im_0 = X60Qx_382}
    ;
    return result_26;}
  XC2QXB4Qce_2: ;
  if  ((!(x_14 == 1.0))) {
    goto XC2QXB4Qce_5;}
  ;
  XC2QXB4Qcz_6: ;
  if  ((!(y_7 == 0.0))) {
    goto XC2QXB4Qce_5;}
  ;
  XC2QXB4Qct_4: ;
  {
    result_26 = (Complex_0_Ilfacl51_ask5c81m5){
      .re_0 = 0.0, .im_0 = ((NF64)- y_7)}
    ;
    return result_26;}
  XC2QXB4Qce_5: ;
  if  ((!(ax_4 < ((NF64)9.125060374972142e-9)))) {
    goto XC2QXB4Qce_8;}
  ;
  XC2QXB4Qcz_9: ;
  if  ((!(ay_2 < ((NF64)9.125060374972142e-9)))) {
    goto XC2QXB4Qce_8;}
  ;
  XC2QXB4Qct_7: ;
  {
    result_26 = (Complex_0_Ilfacl51_ask5c81m5){
      .re_0 = ((NF64)(1.5707963267948966 - ((NF64)(x_14 - 6.123233995736766e-17)))), .im_0 = ((NF64)- y_7)}
    ;
    return result_26;}
  XC2QXB4Qce_8: ;
  HardWork_0_coml2yl7h1 w_2 = (HardWork_0_coml2yl7h1){
    .rx_0 = 0.0, .b_0 = 0.0, .root_0 = 0.0, .y_0 = 0.0, .usable_0 = NIM_FALSE}
  ;
  hardWork_0_coml2yl7h1((&w_2), ay_2, ax_4);
  NF64 rx_0 = 0.0;
  if  (w_2.usable_0) {
    {
      NF64 X60Qx_384;
      NB8 X60Qx_385 = minus_0_coml2yl7h1(x_14);
      if  (X60Qx_385) {
        {
          X60Qx_384 = ((NF64)- w_2.b_0);}}
      else {
        {
          X60Qx_384 = w_2.b_0;}}
      ;
      rx_0 = arccos_1_trie5hbg31(X60Qx_384);}}
  else {
    {
      NF64 X60Qx_386;
      NB8 X60Qx_387 = minus_0_coml2yl7h1(x_14);
      if  (X60Qx_387) {
        {
          X60Qx_386 = ((NF64)- w_2.y_0);}}
      else {
        {
          X60Qx_386 = w_2.y_0;}}
      ;
      rx_0 = arctan2_1_trie5hbg31(w_2.root_0, X60Qx_386);}}
  ;
  NF64 X60Qx_388;
  NB8 X60Qx_389 = minus_0_coml2yl7h1(y_7);
  if  (X60Qx_389) {
    {
      X60Qx_388 = w_2.rx_0;}}
  else {
    {
      X60Qx_388 = ((NF64)- w_2.rx_0);}}
  ;
  result_26 = (Complex_0_Ilfacl51_ask5c81m5){
    .re_0 = rx_0, .im_0 = X60Qx_388}
  ;
  return result_26;}
Complex_0_Ilfacl51_ask5c81m5 asinhOf_0_coml2yl7h1(Complex_0_Ilfacl51_ask5c81m5 z_10){
  Complex_0_Ilfacl51_ask5c81m5 result_28;
  X60Qt_0_IAtupleAfS64ZAfS64_coml2yl7h1 X60Qtmptup_5 = (X60Qt_0_IAtupleAfS64ZAfS64_coml2yl7h1){
    .fld_0 = z_10.re_0, .fld_1 = z_10.im_0}
  ;
  NF64 x_15 = X60Qtmptup_5.fld_0;
  NF64 y_8 = X60Qtmptup_5.fld_1;
  NF64 ax_5 = fabs_0_coml2yl7h1(x_15);
  NF64 ay_3 = fabs_0_coml2yl7h1(y_8);
  {
    NB8 X60Qx_403 = isNan_0_coml2yl7h1(x_15);
    if  (X60Qx_403) {
      {
        goto X60QL_402;}}
    ;
    {
      NB8 X60Qx_404 = isNan_0_coml2yl7h1(y_8);
      if  ((!X60Qx_404)) {
        {
          goto X60QL_401;}}
      ;}
    X60QL_402: ;
    NB8 X60Qx_405 = isInf_0_coml2yl7h1(x_15);
    if  (X60Qx_405) {
      {
        result_28 = (Complex_0_Ilfacl51_ask5c81m5){
          .re_0 = x_15, .im_0 = NAN}
        ;
        return result_28;}}
    ;
    NB8 X60Qx_406 = isInf_0_coml2yl7h1(y_8);
    if  (X60Qx_406) {
      {
        result_28 = (Complex_0_Ilfacl51_ask5c81m5){
          .re_0 = y_8, .im_0 = NAN}
        ;
        return result_28;}}
    ;
    if  (y_8 == 0.0) {
      {
        result_28 = (Complex_0_Ilfacl51_ask5c81m5){
          .re_0 = NAN, .im_0 = y_8}
        ;
        return result_28;}}
    ;
    result_28 = (Complex_0_Ilfacl51_ask5c81m5){
      .re_0 = NAN, .im_0 = NAN}
    ;
    return result_28;}
  X60QL_401: ;
  if  (4503599627370496.0 < ax_5) {
    goto XC2QXB4Qct_1;}
  ;
  XC2QXB4Qcz_3: ;
  if  ((!(4503599627370496.0 < ay_3))) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qct_1: ;
  {
    Complex_0_Ilfacl51_ask5c81m5 X60Qx_407;
    NB8 X60Qx_408 = minus_0_coml2yl7h1(x_15);
    if  (X60Qx_408) {
      {
        Complex_0_Ilfacl51_ask5c81m5 X60Qx_409 = largeLog_0_coml2yl7h1(((NF64)- x_15), ((NF64)- y_8));
        X60Qx_407 = X60Qx_409;}}
    else {
      {
        Complex_0_Ilfacl51_ask5c81m5 X60Qx_410 = largeLog_0_coml2yl7h1(x_15, y_8);
        X60Qx_407 = X60Qx_410;}}
    ;
    Complex_0_Ilfacl51_ask5c81m5 w_4 = X60Qx_407;
    NF64 X60Qx_411 = signed_0_coml2yl7h1(((NF64)(w_4.re_0 + 0.6931471805599453)), x_15);
    NF64 X60Qx_412 = signed_0_coml2yl7h1(w_4.im_0, y_8);
    result_28 = (Complex_0_Ilfacl51_ask5c81m5){
      .re_0 = X60Qx_411, .im_0 = X60Qx_412}
    ;
    return result_28;}
  XC2QXB4Qce_2: ;
  if  ((!(ax_5 < ((NF64)9.125060374972142e-9)))) {
    goto XC2QXB4Qce_5;}
  ;
  XC2QXB4Qcz_6: ;
  if  ((!(ay_3 < ((NF64)9.125060374972142e-9)))) {
    goto XC2QXB4Qce_5;}
  ;
  XC2QXB4Qct_4: ;
  {
    return z_10;}
  XC2QXB4Qce_5: ;
  HardWork_0_coml2yl7h1 w_5 = (HardWork_0_coml2yl7h1){
    .rx_0 = 0.0, .b_0 = 0.0, .root_0 = 0.0, .y_0 = 0.0, .usable_0 = NIM_FALSE}
  ;
  hardWork_0_coml2yl7h1((&w_5), ax_5, ay_3);
  NF64 X60Qx_413;
  if  (w_5.usable_0) {
    {
      NF64 X60Qx_414 = arcsin_1_trie5hbg31(w_5.b_0);
      X60Qx_413 = X60Qx_414;}}
  else {
    {
      NF64 X60Qx_415 = arctan2_1_trie5hbg31(w_5.y_0, w_5.root_0);
      X60Qx_413 = X60Qx_415;}}
  ;
  NF64 ry_1 = X60Qx_413;
  NF64 X60Qx_416 = signed_0_coml2yl7h1(w_5.rx_0, x_15);
  NF64 X60Qx_417 = signed_0_coml2yl7h1(ry_1, y_8);
  result_28 = (Complex_0_Ilfacl51_ask5c81m5){
    .re_0 = X60Qx_416, .im_0 = X60Qx_417}
  ;
  return result_28;}
NF64 partOfReciprocal_0_coml2yl7h1(NF64 x_9, NF64 y_3){
  NF64 result_29;
  NF64 ax_6 = fabs_0_coml2yl7h1(x_9);
  NF64 ay_4 = fabs_0_coml2yl7h1(y_3);
  {
    NB8 X60Qx_421 = isInf_0_coml2yl7h1(x_9);
    if  (X60Qx_421) {
      {
        goto X60QL_420;}}
    ;
    if  ((!(((NF64)(ay_4 * 134217728.0)) <= ax_6))) {
      {
        goto X60QL_419;}}
    ;
    X60QL_420: ;
    result_29 = ((NF64)(1.0 / x_9));}
  goto X60QL_418;
  X60QL_419: ;
  {
    NB8 X60Qx_424 = isInf_0_coml2yl7h1(y_3);
    if  (X60Qx_424) {
      {
        goto X60QL_423;}}
    ;
    if  ((!(((NF64)(ax_6 * 134217728.0)) <= ay_4))) {
      {
        goto X60QL_422;}}
    ;
    X60QL_423: ;
    result_29 = ((NF64)(((NF64)(x_9 / y_3)) / y_3));}
  goto X60QL_418;
  X60QL_422: ;
  {
    if  ((!(ax_6 <= 1e+145))) {
      {
        goto X60QL_425;}}
    ;
    result_29 = ((NF64)(x_9 / ((NF64)(((NF64)(x_9 * x_9)) + ((NF64)(y_3 * y_3))))));}
  goto X60QL_418;
  X60QL_425: ;
  {
    X60Qt_0_IAtupleAfS64ZAfS64_coml2yl7h1 X60Qtmptup_6 = (X60Qt_0_IAtupleAfS64ZAfS64_coml2yl7h1){
      .fld_0 = ((NF64)(x_9 * 2.409919865102884e-181)), .fld_1 = ((NF64)(y_3 * 2.409919865102884e-181))}
    ;
    NF64 sx_0 = X60Qtmptup_6.fld_0;
    NF64 sy_0 = X60Qtmptup_6.fld_1;
    result_29 = ((NF64)(((NF64)(sx_0 / ((NF64)(((NF64)(sx_0 * sx_0)) + ((NF64)(sy_0 * sy_0)))))) * 2.409919865102884e-181));}
  X60QL_418: ;
  return result_29;}
Complex_0_Ilfacl51_ask5c81m5 atanhOf_0_coml2yl7h1(Complex_0_Ilfacl51_ask5c81m5 z_11){
  Complex_0_Ilfacl51_ask5c81m5 result_30;
  X60Qt_0_IAtupleAfS64ZAfS64_coml2yl7h1 X60Qtmptup_7 = (X60Qt_0_IAtupleAfS64ZAfS64_coml2yl7h1){
    .fld_0 = z_11.re_0, .fld_1 = z_11.im_0}
  ;
  NF64 x_16 = X60Qtmptup_7.fld_0;
  NF64 y_9 = X60Qtmptup_7.fld_1;
  NF64 ax_7 = fabs_0_coml2yl7h1(x_16);
  NF64 ay_5 = fabs_0_coml2yl7h1(y_9);
  if  ((!(y_9 == 0.0))) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qcz_3: ;
  if  ((!(ax_7 <= 1.0))) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qct_1: ;
  {
    NF64 X60Qx_426 = arctanh_1_hypdm0qpw1(x_16);
    result_30 = (Complex_0_Ilfacl51_ask5c81m5){
      .re_0 = X60Qx_426, .im_0 = y_9}
    ;
    return result_30;}
  XC2QXB4Qce_2: ;
  if  (x_16 == 0.0) {
    {
      NF64 X60Qx_427 = arctan_1_trie5hbg31(y_9);
      result_30 = (Complex_0_Ilfacl51_ask5c81m5){
        .re_0 = x_16, .im_0 = X60Qx_427}
      ;
      return result_30;}}
  ;
  {
    NB8 X60Qx_430 = isNan_0_coml2yl7h1(x_16);
    if  (X60Qx_430) {
      {
        goto X60QL_429;}}
    ;
    {
      NB8 X60Qx_431 = isNan_0_coml2yl7h1(y_9);
      if  ((!X60Qx_431)) {
        {
          goto X60QL_428;}}
      ;}
    X60QL_429: ;
    NB8 X60Qx_432 = isInf_0_coml2yl7h1(x_16);
    if  (X60Qx_432) {
      {
        NF64 X60Qx_433 = signed_0_coml2yl7h1(0.0, x_16);
        result_30 = (Complex_0_Ilfacl51_ask5c81m5){
          .re_0 = X60Qx_433, .im_0 = NAN}
        ;
        return result_30;}}
    ;
    NB8 X60Qx_434 = isInf_0_coml2yl7h1(y_9);
    if  (X60Qx_434) {
      {
        NF64 X60Qx_435 = signed_0_coml2yl7h1(1.5707963267948966, y_9);
        result_30 = (Complex_0_Ilfacl51_ask5c81m5){
          .re_0 = 0.0, .im_0 = X60Qx_435}
        ;
        return result_30;}}
    ;
    result_30 = (Complex_0_Ilfacl51_ask5c81m5){
      .re_0 = NAN, .im_0 = NAN}
    ;
    return result_30;}
  X60QL_428: ;
  if  (4503599627370496.0 < ax_7) {
    goto XC2QXB4Qct_4;}
  ;
  XC2QXB4Qcz_6: ;
  if  ((!(4503599627370496.0 < ay_5))) {
    goto XC2QXB4Qce_5;}
  ;
  XC2QXB4Qct_4: ;
  {
    NF64 X60Qx_436 = partOfReciprocal_0_coml2yl7h1(x_16, y_9);
    NF64 X60Qx_437 = signed_0_coml2yl7h1(1.5707963267948966, y_9);
    result_30 = (Complex_0_Ilfacl51_ask5c81m5){
      .re_0 = X60Qx_436, .im_0 = X60Qx_437}
    ;
    return result_30;}
  XC2QXB4Qce_5: ;
  if  ((!(ax_7 < ((NF64)1.2904784139758925e-8)))) {
    goto XC2QXB4Qce_8;}
  ;
  XC2QXB4Qcz_9: ;
  if  ((!(ay_5 < ((NF64)1.2904784139758925e-8)))) {
    goto XC2QXB4Qce_8;}
  ;
  XC2QXB4Qct_7: ;
  {
    return z_11;}
  XC2QXB4Qce_8: ;
  NF64 rx_1 = 0.0;
  if  ((!(ax_7 == 1.0))) {
    goto XC2QXB4Qcl_12;}
  ;
  XC2QXB4Qcz_13: ;
  if  ((!(ay_5 < 2.220446049250313e-16))) {
    goto XC2QXB4Qcl_12;}
  ;
  XC2QXB4Qct_10: ;
  {
    NF64 X60Qx_438 = ln_1_exphgqim9(ay_5);
    rx_1 = ((NF64)(((NF64)(0.6931471805599453 - X60Qx_438)) / 2.0));}
  goto XC2QXB4Qce_11;
  XC2QXB4Qcl_12: ;
  {
    NF64 gap_0 = ((NF64)(ax_7 - 1.0));
    NF64 X60Qx_439;
    if  (ay_5 < 1.4916681462400413e-154) {
      {
        X60Qx_439 = ((NF64)(gap_0 * gap_0));}}
    else {
      {
        X60Qx_439 = ((NF64)(((NF64)(gap_0 * gap_0)) + ((NF64)(ay_5 * ay_5))));}}
    ;
    NF64 squares_0 = X60Qx_439;
    NF64 X60Qx_440 = log1p_1_exphgqim9(((NF64)(((NF64)(4.0 * ax_7)) / squares_0)));
    rx_1 = ((NF64)(X60Qx_440 / 4.0));}
  XC2QXB4Qce_11: ;
  NF64 ry_2 = 0.0;
  if  (ax_7 == 1.0) {
    {
      NF64 X60Qx_441 = arctan2_1_trie5hbg31(2.0, ((NF64)- ay_5));
      ry_2 = ((NF64)(X60Qx_441 / 2.0));}}
  else {
    {
      if  (ay_5 < 2.220446049250313e-16) {
        {
          NF64 X60Qx_442 = arctan2_1_trie5hbg31(((NF64)(2.0 * ay_5)), ((NF64)(((NF64)(1.0 - ax_7)) * ((NF64)(1.0 + ax_7)))));
          ry_2 = ((NF64)(X60Qx_442 / 2.0));}}
      else {
        {
          NF64 X60Qx_443 = arctan2_1_trie5hbg31(((NF64)(2.0 * ay_5)), ((NF64)(((NF64)(((NF64)(1.0 - ax_7)) * ((NF64)(1.0 + ax_7)))) - ((NF64)(ay_5 * ay_5)))));
          ry_2 = ((NF64)(X60Qx_443 / 2.0));}}
      ;}}
  ;
  NF64 X60Qx_444 = signed_0_coml2yl7h1(rx_1, x_16);
  NF64 X60Qx_445 = signed_0_coml2yl7h1(ry_2, y_9);
  result_30 = (Complex_0_Ilfacl51_ask5c81m5){
    .re_0 = X60Qx_444, .im_0 = X60Qx_445}
  ;
  return result_30;}
static inline NF64 modulus_0_coml2yl7h1(NF64 re_1, NF64 im_1, NB8 narrow_11){
  NF64 result_34;
  {
    NB8 X60Qx_449;
    {
      {
        if  (re_1 == INF) {
          {
            X60Qx_449 = NIM_TRUE;}}
        else {
          {
            X60Qx_449 = (re_1 == ((NF64)- INF));}}
        ;
        returnLabelX60Qh_35: ;}}
    if  (X60Qx_449) {
      {
        goto X60QL_448;}}
    ;
    {
      NB8 X60Qx_450;
      {
        {
          if  (im_1 == INF) {
            {
              X60Qx_450 = NIM_TRUE;}}
          else {
            {
              X60Qx_450 = (im_1 == ((NF64)- INF));}}
          ;
          returnLabelX60Qh_39: ;}}
      if  ((!X60Qx_450)) {
        {
          goto X60QL_447;}}
      ;}
    X60QL_448: ;
    result_34 = INF;}
  goto X60QL_446;
  X60QL_447: ;
  {
    NF64 X60Qx_451;
    if  (narrow_11) {
      {
        NF64 X60Qx_452 = hypot_1_powl74wog(re_1, im_1);
        NF64 X60Qx_453 = toSingle_0_sincritmb(X60Qx_452);
        X60Qx_451 = X60Qx_453;}}
    else {
      {
        NF64 X60Qx_454 = hypot_1_powl74wog(re_1, im_1);
        X60Qx_451 = X60Qx_454;}}
    ;
    result_34 = X60Qx_451;}
  X60QL_446: ;
  return result_34;}
static inline NF64 modulus_1_coml2yl7h1(Complex_0_Ilfacl51_ask5c81m5 z_15, NB8 narrow_12){
  NF64 result_35;
  {
    NF64 reX60Qh_40 = z_15.re_0;
    NF64 imX60Qh_41 = z_15.im_0;
    {
      {
        NB8 X60QxX60Qh_44;
        {
          {
            if  (reX60Qh_40 == INF) {
              {
                X60QxX60Qh_44 = NIM_TRUE;}}
            else {
              {
                X60QxX60Qh_44 = (reX60Qh_40 == ((NF64)- INF));}}
            ;
            returnLabelX60Qh_57: ;}}
        if  (X60QxX60Qh_44) {
          {
            goto X60QLX60Qh_46;}}
        ;
        {
          NB8 X60QxX60Qh_45;
          {
            {
              if  (imX60Qh_41 == INF) {
                {
                  X60QxX60Qh_45 = NIM_TRUE;}}
              else {
                {
                  X60QxX60Qh_45 = (imX60Qh_41 == ((NF64)- INF));}}
              ;
              returnLabelX60Qh_61: ;}}
          if  ((!X60QxX60Qh_45)) {
            {
              goto X60QLX60Qh_47;}}
          ;}
        X60QLX60Qh_46: ;
        result_35 = INF;}
      goto X60QLX60Qh_52;
      X60QLX60Qh_47: ;
      {
        NF64 X60QxX60Qh_48;
        if  (narrow_12) {
          {
            NF64 X60QxX60Qh_49 = hypot_1_powl74wog(reX60Qh_40, imX60Qh_41);
            NF64 X60QxX60Qh_50 = toSingle_0_sincritmb(X60QxX60Qh_49);
            X60QxX60Qh_48 = X60QxX60Qh_50;}}
        else {
          {
            NF64 X60QxX60Qh_51 = hypot_1_powl74wog(reX60Qh_40, imX60Qh_41);
            X60QxX60Qh_48 = X60QxX60Qh_51;}}
        ;
        result_35 = X60QxX60Qh_48;}
      X60QLX60Qh_52: ;
      returnLabelX60Qh_53: ;}}
  return result_35;}
Complex_0_Ilfacl51_ask5c81m5 exponential_1_coml2yl7h1(Complex_0_Ilfacl51_ask5c81m5 z_16){
  Complex_0_Ilfacl51_ask5c81m5 result_36;
  result_36 = expOf_0_coml2yl7h1(z_16);
  return result_36;}
Complex_0_Ilfacl51_ask5c81m5 unaryComplex_0_coml2yl7h1(UnaryOp_0_opsouyxpu op_0, Complex_0_Ilfacl51_ask5c81m5 z_17, NB8 narrow_13){
  Complex_0_Ilfacl51_ask5c81m5 result_37;
  switch (op_0){
    case IL64(34):
    {
      {
        result_37 = (Complex_0_Ilfacl51_ask5c81m5){
          .re_0 = z_17.re_0, .im_0 = ((NF64)- z_17.im_0)}
        ;
        return result_37;}}
    break;
    case IL64(33):
    {
      {
        result_37 = reciprocal_0_coml2yl7h1(z_17, narrow_13);
        return result_37;}}
    break;
    case IL64(16):
    {
      {
        result_37 = direction_0_coml2yl7h1(z_17, narrow_13);
        return result_37;}}
    break;
    case IL64(27):
    {
      {
        result_37 = expm1Of_0_coml2yl7h1(z_17, narrow_13);
        return result_37;}}
    break;
    case IL64(28):
    {
      {
        result_37 = log1pOf_0_coml2yl7h1(z_17, narrow_13);
        return result_37;}}
    break;
    case IL64(2):
    {
      {
        result_37 = sqrtOf_0_coml2yl7h1(z_17);}}
    break;
    case IL64(6):
    {
      {
        result_37 = expOf_0_coml2yl7h1(z_17);}}
    break;
    case IL64(7):
    {
      {
        result_37 = logOf_0_coml2yl7h1(z_17);}}
    break;
    case IL64(29):
    {
      {
        Complex_0_Ilfacl51_ask5c81m5 l_1 = logOf_0_coml2yl7h1(z_17);
        result_37 = (Complex_0_Ilfacl51_ask5c81m5){
          .re_0 = ((NF64)(l_1.re_0 * 1.4426950408889634)), .im_0 = ((NF64)(l_1.im_0 * 1.4426950408889634))}
        ;}}
    break;
    case IL64(30):
    {
      {
        Complex_0_Ilfacl51_ask5c81m5 l_2 = logOf_0_coml2yl7h1(z_17);
        result_37 = (Complex_0_Ilfacl51_ask5c81m5){
          .re_0 = ((NF64)(l_2.re_0 * 0.4342944819032518)), .im_0 = ((NF64)(l_2.im_0 * 0.4342944819032518))}
        ;}}
    break;
    case IL64(8):
    {
      {
        Complex_0_Ilfacl51_ask5c81m5 X60Qx_455;
        {
          {
            X60Qx_455 = (Complex_0_Ilfacl51_ask5c81m5){
              .re_0 = ((NF64)- z_17.im_0), .im_0 = z_17.re_0}
            ;
            returnLabelX60Qh_64: ;}}
        Complex_0_Ilfacl51_ask5c81m5 X60Qx_456 = sinhOf_0_coml2yl7h1(X60Qx_455);
        {
          {
            result_37 = (Complex_0_Ilfacl51_ask5c81m5){
              .re_0 = X60Qx_456.im_0, .im_0 = ((NF64)- X60Qx_456.re_0)}
            ;
            returnLabelX60Qh_67: ;}}}}
    break;
    case IL64(9):
    {
      {
        Complex_0_Ilfacl51_ask5c81m5 X60Qx_457;
        {
          {
            X60Qx_457 = (Complex_0_Ilfacl51_ask5c81m5){
              .re_0 = ((NF64)- z_17.im_0), .im_0 = z_17.re_0}
            ;
            returnLabelX60Qh_70: ;}}
        result_37 = coshOf_0_coml2yl7h1(X60Qx_457);}}
    break;
    case IL64(17):
    {
      {
        Complex_0_Ilfacl51_ask5c81m5 X60Qx_458;
        {
          {
            X60Qx_458 = (Complex_0_Ilfacl51_ask5c81m5){
              .re_0 = ((NF64)- z_17.im_0), .im_0 = z_17.re_0}
            ;
            returnLabelX60Qh_73: ;}}
        Complex_0_Ilfacl51_ask5c81m5 X60Qx_459 = tanhOf_0_coml2yl7h1(X60Qx_458);
        {
          {
            result_37 = (Complex_0_Ilfacl51_ask5c81m5){
              .re_0 = X60Qx_459.im_0, .im_0 = ((NF64)- X60Qx_459.re_0)}
            ;
            returnLabelX60Qh_76: ;}}}}
    break;
    case IL64(21):
    {
      {
        result_37 = sinhOf_0_coml2yl7h1(z_17);}}
    break;
    case IL64(22):
    {
      {
        result_37 = coshOf_0_coml2yl7h1(z_17);}}
    break;
    case IL64(23):
    {
      {
        result_37 = tanhOf_0_coml2yl7h1(z_17);}}
    break;
    case IL64(18):
    {
      {
        Complex_0_Ilfacl51_ask5c81m5 X60Qx_460;
        {
          {
            X60Qx_460 = (Complex_0_Ilfacl51_ask5c81m5){
              .re_0 = z_17.im_0, .im_0 = z_17.re_0}
            ;
            returnLabelX60Qh_79: ;}}
        Complex_0_Ilfacl51_ask5c81m5 X60Qx_461 = asinhOf_0_coml2yl7h1(X60Qx_460);
        {
          {
            result_37 = (Complex_0_Ilfacl51_ask5c81m5){
              .re_0 = X60Qx_461.im_0, .im_0 = X60Qx_461.re_0}
            ;
            returnLabelX60Qh_82: ;}}}}
    break;
    case IL64(19):
    {
      {
        result_37 = acosOf_0_coml2yl7h1(z_17);}}
    break;
    case IL64(20):
    {
      {
        Complex_0_Ilfacl51_ask5c81m5 X60Qx_462;
        {
          {
            X60Qx_462 = (Complex_0_Ilfacl51_ask5c81m5){
              .re_0 = z_17.im_0, .im_0 = z_17.re_0}
            ;
            returnLabelX60Qh_85: ;}}
        Complex_0_Ilfacl51_ask5c81m5 X60Qx_463 = atanhOf_0_coml2yl7h1(X60Qx_462);
        {
          {
            result_37 = (Complex_0_Ilfacl51_ask5c81m5){
              .re_0 = X60Qx_463.im_0, .im_0 = X60Qx_463.re_0}
            ;
            returnLabelX60Qh_88: ;}}}}
    break;
    case IL64(24):
    {
      {
        result_37 = asinhOf_0_coml2yl7h1(z_17);}}
    break;
    case IL64(25):
    {
      {
        {
          {
            Complex_0_Ilfacl51_ask5c81m5 wX60Qh_91 = acosOf_0_coml2yl7h1(z_17);
            {
              if  ((!(!(wX60Qh_91.re_0 == wX60Qh_91.re_0)))) {
                {
                  goto X60QLX60Qh_94;}}
              ;
              {
                if  ((!(!(wX60Qh_91.im_0 == wX60Qh_91.im_0)))) {
                  {
                    goto X60QLX60Qh_94;}}
                ;}
              result_37 = (Complex_0_Ilfacl51_ask5c81m5){
                .re_0 = NAN, .im_0 = NAN}
              ;}
            goto X60QLX60Qh_102;
            X60QLX60Qh_94: ;
            {
              if  ((!(!(wX60Qh_91.re_0 == wX60Qh_91.re_0)))) {
                {
                  goto X60QLX60Qh_97;}}
              ;
              NF64 X60QxX60Qh_96;
              {
                NF64 xX60Qh_107 = wX60Qh_91.im_0;
                {
                  if  (xX60Qh_107 < 0.0) {
                    {
                      X60QxX60Qh_96 = ((NF64)- xX60Qh_107);}}
                  else {
                    {
                      if  (xX60Qh_107 == 0.0) {
                        {
                          X60QxX60Qh_96 = 0.0;}}
                      else {
                        {
                          X60QxX60Qh_96 = xX60Qh_107;}}
                      ;}}
                  ;
                  returnLabelX60Qh_110: ;}}
              result_37 = (Complex_0_Ilfacl51_ask5c81m5){
                .re_0 = X60QxX60Qh_96, .im_0 = wX60Qh_91.re_0}
              ;}
            goto X60QLX60Qh_102;
            X60QLX60Qh_97: ;
            {
              if  ((!(!(wX60Qh_91.im_0 == wX60Qh_91.im_0)))) {
                {
                  goto X60QLX60Qh_99;}}
              ;
              result_37 = (Complex_0_Ilfacl51_ask5c81m5){
                .re_0 = wX60Qh_91.im_0, .im_0 = wX60Qh_91.im_0}
              ;}
            goto X60QLX60Qh_102;
            X60QLX60Qh_99: ;
            {
              NF64 X60QxX60Qh_100;
              {
                NF64 xX60Qh_112 = wX60Qh_91.im_0;
                {
                  if  (xX60Qh_112 < 0.0) {
                    {
                      X60QxX60Qh_100 = ((NF64)- xX60Qh_112);}}
                  else {
                    {
                      if  (xX60Qh_112 == 0.0) {
                        {
                          X60QxX60Qh_100 = 0.0;}}
                      else {
                        {
                          X60QxX60Qh_100 = xX60Qh_112;}}
                      ;}}
                  ;
                  returnLabelX60Qh_115: ;}}
              NF64 X60QxX60Qh_101;
              {
                NF64 sizeX60Qh_116 = wX60Qh_91.re_0;
                NF64 signX60Qh_117 = z_17.im_0;
                {
                  NB8 X60QxX60Qh_120;
                  {
                    {
                      if  (sizeX60Qh_116 == 0.0) {
                        {
                          X60QxX60Qh_120 = (((NF64)(1.0 / sizeX60Qh_116)) < 0.0);}}
                      else {
                        {
                          X60QxX60Qh_120 = (sizeX60Qh_116 < 0.0);}}
                      ;
                      returnLabelX60Qh_125: ;}}
                  NB8 X60QxX60Qh_121;
                  {
                    {
                      if  (signX60Qh_117 == 0.0) {
                        {
                          X60QxX60Qh_121 = (((NF64)(1.0 / signX60Qh_117)) < 0.0);}}
                      else {
                        {
                          X60QxX60Qh_121 = (signX60Qh_117 < 0.0);}}
                      ;
                      returnLabelX60Qh_128: ;}}
                  if  (X60QxX60Qh_120 == X60QxX60Qh_121) {
                    {
                      X60QxX60Qh_101 = sizeX60Qh_116;}}
                  else {
                    {
                      X60QxX60Qh_101 = ((NF64)- sizeX60Qh_116);}}
                  ;
                  returnLabelX60Qh_122: ;}}
              result_37 = (Complex_0_Ilfacl51_ask5c81m5){
                .re_0 = X60QxX60Qh_100, .im_0 = X60QxX60Qh_101}
              ;}
            X60QLX60Qh_102: ;
            returnLabelX60Qh_103: ;}}}}
    break;
    case IL64(26):
    {
      {
        result_37 = atanhOf_0_coml2yl7h1(z_17);}}
    break;
    default:
    {
      {
        result_37 = z_17;}}
    break;}
  if  (narrow_13) {
    {
      NF64 X60Qx_464 = toSingle_0_sincritmb(result_37.re_0);
      NF64 X60Qx_465 = toSingle_0_sincritmb(result_37.im_0);
      result_37 = (Complex_0_Ilfacl51_ask5c81m5){
        .re_0 = X60Qx_464, .im_0 = X60Qx_465}
      ;}}
  ;
  return result_37;}
static inline NB8 askComplex_0_coml2yl7h1(UnaryOp_0_opsouyxpu op_2, Complex_0_Ilfacl51_ask5c81m5 z_18){
  NB8 result_39;
  if  (op_2 == IL64(12)) {
    {
      NB8 X60Qx_474;
      if  ((!(z_18.re_0 == z_18.re_0))) {
        {
          X60Qx_474 = NIM_TRUE;}}
      else {
        {
          NB8 X60Qx_476 = isNan_0_coml2yl7h1(z_18.im_0);
          X60Qx_474 = X60Qx_476;}}
      ;
      result_39 = X60Qx_474;}}
  else {
    {
      if  (op_2 == IL64(14)) {
        {
          NB8 X60Qx_477;
          NB8 X60Qx_478;
          {
            {
              if  (z_18.re_0 == INF) {
                {
                  X60Qx_478 = NIM_TRUE;}}
              else {
                {
                  X60Qx_478 = (z_18.re_0 == ((NF64)- INF));}}
              ;
              returnLabelX60Qh_140: ;}}
          if  (X60Qx_478) {
            {
              X60Qx_477 = NIM_TRUE;}}
          else {
            {
              NB8 X60Qx_479;
              {
                {
                  if  (z_18.im_0 == INF) {
                    {
                      X60Qx_479 = NIM_TRUE;}}
                  else {
                    {
                      X60Qx_479 = (z_18.im_0 == ((NF64)- INF));}}
                  ;
                  returnLabelX60Qh_144: ;}}
              X60Qx_477 = X60Qx_479;}}
          ;
          result_39 = X60Qx_477;}}
      else {
        {
          NB8 X60Qx_480;
          if  (((NF64)(z_18.re_0 - z_18.re_0)) == 0.0) {
            {
              NB8 X60Qx_482 = isFinite_0_coml2yl7h1(z_18.im_0);
              X60Qx_480 = X60Qx_482;}}
          else {
            {
              X60Qx_480 = NIM_FALSE;}}
          ;
          result_39 = X60Qx_480;}}
      ;}}
  ;
  return result_39;}
static inline NF64 toSingle_0_sincritmb(NF64 x_0){
  NF64 result_0;
  result_0 = ((NF64)((NF32)x_0));
  return result_0;}
static inline NF64 floor_1_rou5f6hwp(NF64 x_15){
  NF64 result_15;
  {
    NF64 xX60Qh_97 = x_15;
    {
      NF64 resultX60Qh_98;
      NU64 X60QxcX60Qh_99;
      copyMem_0_sysvq0asl((&X60QxcX60Qh_99), (&xX60Qh_97), sizeof(NU64));
      NU64 ixX60Qh_100 = X60QxcX60Qh_99;
      NI64 eX60Qh_101;
      {
        NF64 xX60Qh_107 = xX60Qh_97;
        {
          NU64 X60QxcX60Qh_109;
          copyMem_0_sysvq0asl((&X60QxcX60Qh_109), (&xX60Qh_107), sizeof(NU64));
          NU64 ixX60Qh_110 = X60QxcX60Qh_109;
          eX60Qh_101 = ((NI64)(((NI64)((NU64)(((NU64)(ixX60Qh_110 & ((NU64)9218868437227405312ull))) >> ((NI64)IL64(52))))) - ((NI64)IL64(1023))));
          returnLabelX60Qh_111: ;}}
      if  (((NI64)IL64(52)) <= eX60Qh_101) {
        {
          result_15 = xX60Qh_97;
          goto returnLabelX60Qh_106;}}
      ;
      if  (IL64(0) <= eX60Qh_101) {
        {
          NU64 mX60Qh_102 = ((NU64)(((NU64)4503599627370495ull) >> ((NU32)eX60Qh_101)));
          if  (((NU64)(ixX60Qh_100 & mX60Qh_102)) == ((NU64)0ull)) {
            {
              result_15 = xX60Qh_97;
              goto returnLabelX60Qh_106;}}
          ;
          NB8 X60QxX60Qh_103;
          {
            NF64 xX60Qh_112 = xX60Qh_97;
            {
              NU64 X60QxcX60Qh_114;
              copyMem_0_sysvq0asl((&X60QxcX60Qh_114), (&xX60Qh_112), sizeof(NU64));
              X60QxX60Qh_103 = (!(((NU64)(X60QxcX60Qh_114 & ((NU64)9223372036854775808ull))) == ((NU64)IL64(0))));
              returnLabelX60Qh_115: ;}}
          if  (X60QxX60Qh_103) {
            {
              ixX60Qh_100 = ((NU64)(ixX60Qh_100 + mX60Qh_102));}}
          ;
          ixX60Qh_100 = ((NU64)(ixX60Qh_100 & ((NU64) ~ mX60Qh_102)));
          NF64 X60QxcX60Qh_104;
          copyMem_0_sysvq0asl((&X60QxcX60Qh_104), (&ixX60Qh_100), sizeof(NF64));
          result_15 = X60QxcX60Qh_104;
          goto returnLabelX60Qh_106;}}
      else {
        {
          if  (((NU64)(ixX60Qh_100 & ((NU64) ~ ((NU64)9223372036854775808ull)))) == ((NU64)0ull)) {
            {
              result_15 = xX60Qh_97;
              goto returnLabelX60Qh_106;}}
          ;
          NB8 X60QxX60Qh_105;
          {
            {
              NB8 X60QxX60Qh_118;
              {
                NF64 xX60Qh_120 = xX60Qh_97;
                {
                  NU64 X60QxcX60Qh_122;
                  copyMem_0_sysvq0asl((&X60QxcX60Qh_122), (&xX60Qh_120), sizeof(NU64));
                  X60QxX60Qh_118 = (!(((NU64)(X60QxcX60Qh_122 & ((NU64)9223372036854775808ull))) == ((NU64)IL64(0))));
                  returnLabelX60Qh_123: ;}}
              X60QxX60Qh_105 = (!X60QxX60Qh_118);
              returnLabelX60Qh_119: ;}}
          if  (X60QxX60Qh_105) {
            {
              result_15 = 0.0;
              goto returnLabelX60Qh_106;}}
          else {
            {
              result_15 = -1.0;
              goto returnLabelX60Qh_106;}}
          ;}}
      ;
      result_15 = resultX60Qh_98;
      returnLabelX60Qh_106: ;}}
  return result_15;}
static inline void copyMem_0_sysvq0asl(void* dest_8, void* src_5, NI64 size_6){
  memcpy(dest_8, src_5, ((size_t)size_6));}
