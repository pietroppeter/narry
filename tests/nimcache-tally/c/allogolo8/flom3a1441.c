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
typedef struct LongString_0_sysvq0asl LongString_0_sysvq0asl;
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
static inline void nimStrWasMoved(string_0_sysvq0asl* s_48);
extern string_0_sysvq0asl dollarQ_8_sysvq0asl(NF64 x_412);
extern NI64 len_4_sysvq0asl(string_0_sysvq0asl s_38);
extern NC8 getQX60Qbody_10_sysvq0asl(string_0_sysvq0asl sX60Qb_65, NI64 iX60Qb_17);
extern NC8 getQ_10_sysvq0asl(string_0_sysvq0asl s_65, NI64 i_17);
extern void nimStrDestroy(string_0_sysvq0asl s_49);
extern void add_1_sysvq0asl(string_0_sysvq0asl* s_60, NC8 c_15);
extern void setLen_1_sysvq0asl(string_0_sysvq0asl* s_64, NI64 newLen_16);
extern string_0_sysvq0asl ampQ_3_sysvq0asl(string_0_sysvq0asl a_72, string_0_sysvq0asl b_22);
extern void add_2_sysvq0asl(string_0_sysvq0asl* s_61, string_0_sysvq0asl part_0);
extern void addInt_0_sysvq0asl(string_0_sysvq0asl* s_0, NI64 x_266);
string_0_sysvq0asl floatText_0_flom3a1441(NF64 x_0){
  string_0_sysvq0asl result_0;
  nimStrWasMoved((&result_0));
  string_0_sysvq0asl own_0 = dollarQ_8_sysvq0asl(x_0);
  string_0_sysvq0asl digits_0 = (string_0_sysvq0asl){
    .bytes_0 = 0ull, .more_0 = NIM_NIL}
  ;
  NI64 point_0 = IL64(0);
  NB8 sawPoint_0 = NIM_FALSE;
  NI64 exponent_0 = IL64(0);
  NI64 k_0 = IL64(0);
  NB8 X60Qx_0;
  NI64 X60Qx_1 = len_4_sysvq0asl(own_0);
  if  (IL64(0) < X60Qx_1) {
    {
      NC8 X60Qx_2 = getQX60Qbody_10_sysvq0asl(own_0, IL64(0));
      X60Qx_0 = (X60Qx_2 == (NC8)'-');}}
  else {
    {
      X60Qx_0 = NIM_FALSE;}}
  ;
  NB8 negative_0 = X60Qx_0;
  if  (negative_0) {
    {
      k_0 = IL64(1);}}
  ;
  {
    NC8 X60Qx_5 = getQ_10_sysvq0asl(own_0, k_0);
    if  (X60Qx_5 < (NC8)'0') {
      {
        goto X60QL_4;}}
    ;
    {
      NC8 X60Qx_6 = getQ_10_sysvq0asl(own_0, k_0);
      if  ((!((NC8)'9' < X60Qx_6))) {
        {
          goto X60QL_3;}}
      ;}
    X60QL_4: ;
    string_0_sysvq0asl X60Qtmp_0 = own_0;
    nimStrDestroy(digits_0);
    return X60Qtmp_0;}
  X60QL_3: ;
  while  (NIM_TRUE) {
    NI64 X60Qx_9 = len_4_sysvq0asl(own_0);
    if  ((!(k_0 < X60Qx_9))) {
      {
        goto X60QL_8;}}
    ;
    {
      NC8 X60Qx_10 = getQX60Qbody_10_sysvq0asl(own_0, k_0);
      if  ((!(X60Qx_10 == (NC8)'e'))) {
        {
          goto X60QL_7;}}
      ;}
    X60QL_8: ;
    goto XC2QXB4Qlx_1;
    X60QL_7: ;
    NC8 c_0 = getQX60Qbody_10_sysvq0asl(own_0, k_0);
    if  (c_0 == (NC8)'.') {
      {
        sawPoint_0 = NIM_TRUE;}}
    else {
      {
        {
          NI64 X60Qx_14 = len_4_sysvq0asl(digits_0);
          if  (IL64(0) < X60Qx_14) {
            {
              goto X60QL_13;}}
          ;
          if  (c_0 == (NC8)'0') {
            {
              goto X60QL_12;}}
          ;
          X60QL_13: ;
          add_1_sysvq0asl((&digits_0), c_0);
          if  ((!sawPoint_0)) {
            {
              point_0 = ((NI64)(point_0 + IL64(1)));}}
          ;}
        goto X60QL_11;
        X60QL_12: ;
        {
          if  ((!sawPoint_0)) {
            {
              goto X60QL_11;}}
          ;
          point_0 = ((NI64)(point_0 - IL64(1)));}
        X60QL_11: ;}}
    ;
    k_0 = ((NI64)(k_0 + IL64(1)));}
  XC2QXB4Qlx_1: ;
  NI64 X60Qx_15 = len_4_sysvq0asl(own_0);
  if  (k_0 < X60Qx_15) {
    {
      k_0 = ((NI64)(k_0 + IL64(1)));
      NC8 X60Qx_16 = getQ_10_sysvq0asl(own_0, k_0);
      NB8 down_0 = (X60Qx_16 == (NC8)'-');
      {
        NC8 X60Qx_19 = getQ_10_sysvq0asl(own_0, k_0);
        if  (X60Qx_19 == (NC8)'-') {
          {
            goto X60QL_18;}}
        ;
        {
          NC8 X60Qx_20 = getQ_10_sysvq0asl(own_0, k_0);
          if  ((!(X60Qx_20 == (NC8)'+'))) {
            {
              goto X60QL_17;}}
          ;}
        X60QL_18: ;
        k_0 = ((NI64)(k_0 + IL64(1)));}
      X60QL_17: ;
      NI64 X60Qx_21 = len_4_sysvq0asl(own_0);
      if  (k_0 < X60Qx_21) {
        while  (NIM_TRUE) {
          {
            NC8 X60Qx_22 = getQX60Qbody_10_sysvq0asl(own_0, k_0);
            exponent_0 = ((NI64)(((NI64)(exponent_0 * IL64(10))) + ((NI64)(((NI64)X60Qx_22) - ((NI64)(NC8)'0')))));
            k_0 = ((NI64)(k_0 + IL64(1)));}
          X60Qx_21 = len_4_sysvq0asl(own_0);
          if (!(k_0 < X60Qx_21)) break;}}
      ;
      XC2QXB4Qlx_3: ;
      if  (down_0) {
        {
          exponent_0 = ((NI64)- exponent_0);}}
      ;}}
  ;
  while  (NIM_TRUE) {
    NI64 X60Qx_25 = len_4_sysvq0asl(digits_0);
    if  ((!(IL64(0) < X60Qx_25))) {
      {
        goto X60QL_24;}}
    ;
    {
      NI64 X60Qx_26 = len_4_sysvq0asl(digits_0);
      NC8 X60Qx_27 = getQX60Qbody_10_sysvq0asl(digits_0, ((NI64)(X60Qx_26 - IL64(1))));
      if  (X60Qx_27 == (NC8)'0') {
        {
          goto X60QL_23;}}
      ;}
    X60QL_24: ;
    goto XC2QXB4Qlx_5;
    X60QL_23: ;
    NI64 X60Qx_28 = len_4_sysvq0asl(digits_0);
    setLen_1_sysvq0asl((&digits_0), ((NI64)(X60Qx_28 - IL64(1))));}
  XC2QXB4Qlx_5: ;
  string_0_sysvq0asl X60Qx_29;
  nimStrWasMoved((&X60Qx_29));
  if  (negative_0) {
    {
      X60Qx_29 = (string_0_sysvq0asl){
        .bytes_0 = 11521ull, .more_0 = NIM_NIL}
      ;}}
  else {
    {
      X60Qx_29 = (string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      ;}}
  ;
  result_0 = X60Qx_29;
  nimStrWasMoved((&X60Qx_29));
  NI64 X60Qx_30 = len_4_sysvq0asl(digits_0);
  if  (X60Qx_30 == IL64(0)) {
    {
      string_0_sysvq0asl X60Qx_31 = ampQ_3_sysvq0asl(result_0, (string_0_sysvq0asl){
        .bytes_0 = 808333315ull, .more_0 = NIM_NIL}
      );
      string_0_sysvq0asl X60Qlhs_1 = X60Qx_31;
      nimStrDestroy(result_0);
      result_0 = X60Qlhs_1;
      nimStrDestroy(X60Qx_29);
      nimStrDestroy(digits_0);
      nimStrDestroy(own_0);
      return result_0;}}
  ;
  point_0 = ((NI64)(point_0 + exponent_0));
  if  (point_0 < IL64(-6)) {
    goto XC2QXB4Qct_7;}
  ;
  XC2QXB4Qcz_10: ;
  if  ((!(IL64(17) < point_0))) {
    goto XC2QXB4Qcl_9;}
  ;
  XC2QXB4Qct_7: ;
  {
    NC8 X60Qx_32 = getQX60Qbody_10_sysvq0asl(digits_0, IL64(0));
    add_1_sysvq0asl((&result_0), X60Qx_32);
    NI64 X60Qx_33 = len_4_sysvq0asl(digits_0);
    if  (IL64(1) < X60Qx_33) {
      {
        add_1_sysvq0asl((&result_0), (NC8)'.');
        k_0 = IL64(1);
        NI64 X60Qx_34 = len_4_sysvq0asl(digits_0);
        if  (k_0 < X60Qx_34) {
          while  (NIM_TRUE) {
            {
              NC8 X60Qx_35 = getQX60Qbody_10_sysvq0asl(digits_0, k_0);
              add_1_sysvq0asl((&result_0), X60Qx_35);
              k_0 = ((NI64)(k_0 + IL64(1)));}
            X60Qx_34 = len_4_sysvq0asl(digits_0);
            if (!(k_0 < X60Qx_34)) break;}}
        ;
        XC2QXB4Qlx_11: ;}}
    ;
    NI64 e_0 = ((NI64)(point_0 - IL64(1)));
    string_0_sysvq0asl X60Qx_36;
    nimStrWasMoved((&X60Qx_36));
    if  (e_0 < IL64(0)) {
      {
        X60Qx_36 = (string_0_sysvq0asl){
          .bytes_0 = 2974978ull, .more_0 = NIM_NIL}
        ;}}
    else {
      {
        X60Qx_36 = (string_0_sysvq0asl){
          .bytes_0 = 2843906ull, .more_0 = NIM_NIL}
        ;}}
    ;
    add_2_sysvq0asl((&result_0), X60Qx_36);
    NI64 X60Qx_37;
    if  (e_0 < IL64(0)) {
      {
        X60Qx_37 = ((NI64)- e_0);}}
    else {
      {
        X60Qx_37 = e_0;}}
    ;
    string_0_sysvq0asl X60Qx_38;
    {
      {
        nimStrWasMoved((&X60Qx_38));
        X60Qx_38 = (string_0_sysvq0asl){
          .bytes_0 = 0ull, .more_0 = NIM_NIL}
        ;
        addInt_0_sysvq0asl((&X60Qx_38), X60Qx_37);
        returnLabelX60Qh_3: ;}}
    add_2_sysvq0asl((&result_0), X60Qx_38);
    nimStrDestroy(X60Qx_38);
    nimStrDestroy(X60Qx_36);}
  goto XC2QXB4Qce_8;
  XC2QXB4Qcl_9: ;
  {
    if  (point_0 <= IL64(0)) {
      {
        add_2_sysvq0asl((&result_0), (string_0_sysvq0asl){
          .bytes_0 = 3026946ull, .more_0 = NIM_NIL}
        );
        k_0 = point_0;
        if  (k_0 < IL64(0)) {
          while  (NIM_TRUE) {
            {
              add_1_sysvq0asl((&result_0), (NC8)'0');
              k_0 = ((NI64)(k_0 + IL64(1)));}
            if (!(k_0 < IL64(0))) break;}}
        ;
        XC2QXB4Qlx_13: ;
        add_2_sysvq0asl((&result_0), digits_0);}}
    else {
      {
        k_0 = IL64(0);
        while  (NIM_TRUE) {
          if  (k_0 < point_0) {
            {
              goto X60QL_39;}}
          ;
          {
            NI64 X60Qx_40 = len_4_sysvq0asl(digits_0);
            if  (k_0 < X60Qx_40) {
              {
                goto X60QL_39;}}
            ;}
          goto XC2QXB4Qlx_15;
          X60QL_39: ;
          if  (k_0 == point_0) {
            {
              add_1_sysvq0asl((&result_0), (NC8)'.');}}
          ;
          NC8 X60Qx_41;
          NI64 X60Qx_42 = len_4_sysvq0asl(digits_0);
          if  (k_0 < X60Qx_42) {
            {
              NC8 X60Qx_43 = getQX60Qbody_10_sysvq0asl(digits_0, k_0);
              X60Qx_41 = X60Qx_43;}}
          else {
            {
              X60Qx_41 = (NC8)'0';}}
          ;
          add_1_sysvq0asl((&result_0), X60Qx_41);
          k_0 = ((NI64)(k_0 + IL64(1)));}
        XC2QXB4Qlx_15: ;
        NI64 X60Qx_44 = len_4_sysvq0asl(digits_0);
        if  (X60Qx_44 <= point_0) {
          {
            add_2_sysvq0asl((&result_0), (string_0_sysvq0asl){
              .bytes_0 = 3157506ull, .more_0 = NIM_NIL}
            );}}
        ;}}
    ;}
  XC2QXB4Qce_8: ;
  nimStrDestroy(X60Qx_29);
  nimStrDestroy(digits_0);
  nimStrDestroy(own_0);
  return result_0;}
static inline void nimStrWasMoved(string_0_sysvq0asl* s_48){
  (*s_48).bytes_0 = ((NU64)IL64(0));}
