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
typedef struct LongString_0_sysvq0asl LongString_0_sysvq0asl;
typedef struct X60Qt_0_IAtupleAfS32ZAiS64_fre3u7p9p1{
  NF32 fld_0;
  NI64 fld_1;}
X60Qt_0_IAtupleAfS32ZAiS64_fre3u7p9p1;
typedef struct X60Qt_0_IAtupleAfS64ZAiS64_fre3u7p9p1{
  NF64 fld_0;
  NI64 fld_1;}
X60Qt_0_IAtupleAfS64ZAiS64_fre3u7p9p1;
typedef struct string_0_sysvq0asl{
  NU64 bytes_0;
  LongString_0_sysvq0asl* more_0;}
string_0_sysvq0asl;
typedef struct LongString_0_sysvq0asl{
  NI64 fullLen_0;
  NI64 rc_0;
  NI64 capImpl_0;
  NC8 data_0[];}
LongString_0_sysvq0asl;
static inline void copyMem_0_sysvq0asl(void* dest_8, void* src_5, NI64 size_6);
static inline NI64 nimCheckDiv(NI64 d_0);
extern N_NOINLINE void __attribute__((noreturn)) panic_0_sysvq0asl(string_0_sysvq0asl s_81);
extern LongString_0_sysvq0asl const strlit_0_I6183454302388661071_sysvq0asl;
NF64 copySign_1_rou5f6hwp(NF64 x_7, NF64 y_1){
  NF64 result_7;
  NU64 X60Qxc_7;
  copyMem_0_sysvq0asl((&X60Qxc_7), (&x_7), sizeof(NU64));
  NU64 ux_1 = X60Qxc_7;
  NU64 X60Qxc_8;
  copyMem_0_sysvq0asl((&X60Qxc_8), (&y_1), sizeof(NU64));
  NU64 uy_1 = X60Qxc_8;
  ux_1 = ((NU64)(ux_1 & ((NU64) ~ ((NU64)9223372036854775808ull))));
  ux_1 = ((NU64)(ux_1 | ((NU64)(uy_1 & ((NU64)9223372036854775808ull)))));
  NF64 X60Qxc_9;
  copyMem_0_sysvq0asl((&X60Qxc_9), (&ux_1), sizeof(NF64));
  result_7 = X60Qxc_9;
  return result_7;}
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
static inline NF64 ceil_1_rou5f6hwp(NF64 x_17){
  NF64 result_17;
  {
    NF64 xX60Qh_124 = x_17;
    {
      NF64 resultX60Qh_125;
      NU64 X60QxcX60Qh_126;
      copyMem_0_sysvq0asl((&X60QxcX60Qh_126), (&xX60Qh_124), sizeof(NU64));
      NU64 ixX60Qh_127 = X60QxcX60Qh_126;
      NI64 eX60Qh_128;
      {
        NF64 xX60Qh_134 = xX60Qh_124;
        {
          NU64 X60QxcX60Qh_136;
          copyMem_0_sysvq0asl((&X60QxcX60Qh_136), (&xX60Qh_134), sizeof(NU64));
          NU64 ixX60Qh_137 = X60QxcX60Qh_136;
          eX60Qh_128 = ((NI64)(((NI64)((NU64)(((NU64)(ixX60Qh_137 & ((NU64)9218868437227405312ull))) >> ((NI64)IL64(52))))) - ((NI64)IL64(1023))));
          returnLabelX60Qh_138: ;}}
      if  (((NI64)IL64(52)) <= eX60Qh_128) {
        {
          result_17 = xX60Qh_124;
          goto returnLabelX60Qh_133;}}
      ;
      if  (IL64(0) <= eX60Qh_128) {
        {
          NU64 mX60Qh_129 = ((NU64)(((NU64)4503599627370495ull) >> ((NU32)eX60Qh_128)));
          if  (((NU64)(ixX60Qh_127 & mX60Qh_129)) == ((NU64)0ull)) {
            {
              result_17 = xX60Qh_124;
              goto returnLabelX60Qh_133;}}
          ;
          NB8 X60QxX60Qh_130;
          {
            {
              NB8 X60QxX60Qh_141;
              {
                NF64 xX60Qh_143 = xX60Qh_124;
                {
                  NU64 X60QxcX60Qh_145;
                  copyMem_0_sysvq0asl((&X60QxcX60Qh_145), (&xX60Qh_143), sizeof(NU64));
                  X60QxX60Qh_141 = (!(((NU64)(X60QxcX60Qh_145 & ((NU64)9223372036854775808ull))) == ((NU64)IL64(0))));
                  returnLabelX60Qh_146: ;}}
              X60QxX60Qh_130 = (!X60QxX60Qh_141);
              returnLabelX60Qh_142: ;}}
          if  (X60QxX60Qh_130) {
            {
              ixX60Qh_127 = ((NU64)(ixX60Qh_127 + mX60Qh_129));}}
          ;
          ixX60Qh_127 = ((NU64)(ixX60Qh_127 & ((NU64) ~ mX60Qh_129)));
          NF64 X60QxcX60Qh_131;
          copyMem_0_sysvq0asl((&X60QxcX60Qh_131), (&ixX60Qh_127), sizeof(NF64));
          result_17 = X60QxcX60Qh_131;
          goto returnLabelX60Qh_133;}}
      else {
        {
          if  (((NU64)(ixX60Qh_127 & ((NU64) ~ ((NU64)9223372036854775808ull)))) == ((NU64)0ull)) {
            {
              result_17 = xX60Qh_124;
              goto returnLabelX60Qh_133;}}
          ;
          NB8 X60QxX60Qh_132;
          {
            NF64 xX60Qh_147 = xX60Qh_124;
            {
              NU64 X60QxcX60Qh_149;
              copyMem_0_sysvq0asl((&X60QxcX60Qh_149), (&xX60Qh_147), sizeof(NU64));
              X60QxX60Qh_132 = (!(((NU64)(X60QxcX60Qh_149 & ((NU64)9223372036854775808ull))) == ((NU64)IL64(0))));
              returnLabelX60Qh_150: ;}}
          if  (X60QxX60Qh_132) {
            {
              result_17 = -0.0;
              goto returnLabelX60Qh_133;}}
          else {
            {
              if  ((!(((NU64)(ixX60Qh_127 << IL64(1))) == ((NU64)0ull)))) {
                {
                  result_17 = 1.0;
                  goto returnLabelX60Qh_133;}}
              else {
                {
                  result_17 = xX60Qh_124;
                  goto returnLabelX60Qh_133;}}
              ;}}
          ;}}
      ;
      result_17 = resultX60Qh_125;
      returnLabelX60Qh_133: ;}}
  return result_17;}
static inline NF64 trunc_1_rou5f6hwp(NF64 x_19){
  NF64 result_19;
  X60Qt_0_IAtupleAfS64ZAiS64_fre3u7p9p1 X60Qx_15;
  {
    NF64 xX60Qh_169 = x_19;
    {
      NU64 X60QxcX60Qh_171;
      copyMem_0_sysvq0asl((&X60QxcX60Qh_171), (&xX60Qh_169), sizeof(NU64));
      NU64 xiX60Qh_172 = X60QxcX60Qh_171;
      NI64 eX60Qh_173;
      {
        NF64 xX60Qh_182 = xX60Qh_169;
        {
          NU64 X60QxcX60Qh_184;
          copyMem_0_sysvq0asl((&X60QxcX60Qh_184), (&xX60Qh_182), sizeof(NU64));
          NU64 ixX60Qh_185 = X60QxcX60Qh_184;
          eX60Qh_173 = ((NI64)(((NI64)((NU64)(((NU64)(ixX60Qh_185 & ((NU64)9218868437227405312ull))) >> ((NI64)IL64(52))))) - ((NI64)IL64(1023))));
          returnLabelX60Qh_186: ;}}
      if  (((NI64)IL64(52)) <= eX60Qh_173) {
        {
          X60Qx_15 = (X60Qt_0_IAtupleAfS64ZAiS64_fre3u7p9p1){
            .fld_0 = xX60Qh_169, .fld_1 = IL64(0)}
          ;
          goto returnLabelX60Qh_181;}}
      ;
      NU64 X60QxX60Qh_174;
      if  (eX60Qh_173 < IL64(0)) {
        {
          X60QxX60Qh_174 = ((NU64) ~ ((NU64)9223372036854775808ull));}}
      else {
        {
          X60QxX60Qh_174 = ((NU64)(((NU64)4503599627370495ull) >> ((NU32)eX60Qh_173)));}}
      ;
      NU64 clearMaskX60Qh_175 = X60QxX60Qh_174;
      NU64 clearedX60Qh_176 = ((NU64)(xiX60Qh_172 & clearMaskX60Qh_175));
      NI64 X60QxX60Qh_177;
      if  (clearedX60Qh_176 == ((NU64)0ull)) {
        {
          X60QxX60Qh_177 = IL64(0);}}
      else {
        {
          X60QxX60Qh_177 = IL64(1);}}
      ;
      NI64 statusX60Qh_178 = X60QxX60Qh_177;
      NU64 X60QxcX60Qh_179 = ((NU64)(xiX60Qh_172 ^ clearedX60Qh_176));
      NF64 X60QxcX60Qh_180;
      copyMem_0_sysvq0asl((&X60QxcX60Qh_180), (&X60QxcX60Qh_179), sizeof(NF64));
      X60Qx_15 = (X60Qt_0_IAtupleAfS64ZAiS64_fre3u7p9p1){
        .fld_0 = X60QxcX60Qh_180, .fld_1 = statusX60Qh_178}
      ;
      returnLabelX60Qh_181: ;}}
  result_19 = X60Qx_15.fld_0;
  return result_19;}
NF64 mod_1_rou5f6hwp(NF64 x_27, NF64 y_5){
  NF64 result_27;
  NU64 X60Qxc_32;
  copyMem_0_sysvq0asl((&X60Qxc_32), (&x_27), sizeof(NU64));
  NU64 sx_1 = ((NU64)(X60Qxc_32 & ((NU64)9223372036854775808ull)));
  NU64 X60Qxc_33;
  copyMem_0_sysvq0asl((&X60Qxc_33), (&x_27), sizeof(NU64));
  NU64 ux_3 = ((NU64)(X60Qxc_33 & ((NU64) ~ ((NU64)9223372036854775808ull))));
  NU64 X60Qxc_34;
  copyMem_0_sysvq0asl((&X60Qxc_34), (&y_5), sizeof(NU64));
  NU64 uy_3 = ((NU64)(X60Qxc_34 & ((NU64) ~ ((NU64)9223372036854775808ull))));
  NB8 xNanOrInf_1 = (((NU64)(ux_3 & ((NU64)9218868437227405312ull))) == ((NU64)9218868437227405312ull));
  NB8 yNanOrZero_1 = (((NU64)(((NU64)(uy_3 - ((NU64)1ull))) & ((NU64)9218868437227405312ull))) == ((NU64)9218868437227405312ull));
  if  (xNanOrInf_1) {
    goto XC2QXB4Qct_1;}
  ;
  XC2QXB4Qcz_3: ;
  if  ((!yNanOrZero_1)) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qct_1: ;
  {
    result_27 = ((NF64)(((NF64)(x_27 * y_5)) / ((NF64)(x_27 * y_5))));
    return result_27;}
  XC2QXB4Qce_2: ;
  if  (ux_3 < uy_3) {
    {
      return x_27;}}
  ;
  NU64 X60Qx_21;
  if  (((NU64)4503599627370496ull) <= ux_3) {
    {
      X60Qx_21 = ((NU64)(ux_3 - ((NU64)4503599627370496ull)));}}
  else {
    {
      X60Qx_21 = ((NU64)0ull);}}
  ;
  NU64 satX_1 = X60Qx_21;
  NU64 X60Qx_22;
  if  (((NU64)4503599627370496ull) <= uy_3) {
    {
      X60Qx_22 = ((NU64)(uy_3 - ((NU64)4503599627370496ull)));}}
  else {
    {
      X60Qx_22 = ((NU64)0ull);}}
  ;
  NU64 satY_1 = X60Qx_22;
  NU64 num_1 = ((NU64)(ux_3 - ((NU64)(satX_1 & ((NU64)9218868437227405312ull)))));
  NU64 den_1 = ((NU64)(uy_3 - ((NU64)(satY_1 & ((NU64)9218868437227405312ull)))));
  NU32 ex_1 = ((NU32)((NU64)(satX_1 >> ((NI64)IL64(52)))));
  NU32 ey_1 = ((NU32)((NU64)(satY_1 >> ((NI64)IL64(52)))));
  NU64 rem_3;
  {
    NU32 exponentX60Qh_335 = ((NU32)(ex_1 - ey_1));
    {
      rem_3 = num_1;
      if  (((NU64)(den_1 << IL64(1))) <= rem_3) {
        {
          NI64 X60QxcX60Qh_339 = nimCheckDiv(((NI64)den_1));
          rem_3 = ((NU64)(rem_3 % ((NU64)X60QxcX60Qh_339)));}}
      ;
      NU32 nX60Qh_340 = exponentX60Qh_335;
      if  (((NU32)0ull) < nX60Qh_340) {
        while  (NIM_TRUE) {
          {
            if  (den_1 <= rem_3) {
              {
                rem_3 = ((NU64)(rem_3 - den_1));}}
            ;
            rem_3 = ((NU64)(rem_3 << IL64(1)));
            nX60Qh_340 = ((NU32)(nX60Qh_340 - 1ull));}
          if (!(((NU32)0ull) < nX60Qh_340)) break;}}
      ;
      XC2QXB4QlxX60Qh_341: ;
      if  (den_1 <= rem_3) {
        {
          rem_3 = ((NU64)(rem_3 - den_1));}}
      ;
      returnLabelX60Qh_342: ;}}
  if  (rem_3 == ((NU64)0ull)) {
    {
      NF64 X60Qxc_35;
      copyMem_0_sysvq0asl((&X60Qxc_35), (&sx_1), sizeof(NF64));
      return X60Qxc_35;}}
  ;
  NU64 top_1 = rem_3;
  NU32 log2rem_1 = ((NU32)0ull);
  if  (((NU64)1ull) < top_1) {
    while  (NIM_TRUE) {
      {
        top_1 = ((NU64)(top_1 >> IL64(1)));
        log2rem_1 = ((NU32)(log2rem_1 + 1ull));}
      if (!(((NU64)1ull) < top_1)) break;}}
  ;
  XC2QXB4Qlx_4: ;
  NU32 maxShift_1 = ((NU32)(((NU32)((NI64)IL64(52))) - log2rem_1));
  NU32 X60Qx_23;
  if  (ey_1 < maxShift_1) {
    {
      X60Qx_23 = ey_1;}}
  else {
    {
      X60Qx_23 = maxShift_1;}}
  ;
  NU32 shift_1 = X60Qx_23;
  NU64 bits_1 = ((NU64)(((NU64)(rem_3 << shift_1)) + ((NU64)(((NU64)((NU32)(ey_1 - shift_1))) << ((NI64)IL64(52))))));
  NU64 X60Qxc_36 = ((NU64)(sx_1 | bits_1));
  NF64 X60Qxc_37;
  copyMem_0_sysvq0asl((&X60Qxc_37), (&X60Qxc_36), sizeof(NF64));
  result_27 = X60Qxc_37;
  return result_27;}
static inline void copyMem_0_sysvq0asl(void* dest_8, void* src_5, NI64 size_6){
  memcpy(dest_8, src_5, ((size_t)size_6));}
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
