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
typedef struct X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5 X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5;
typedef struct LongString_0_sysvq0asl LongString_0_sysvq0asl;
typedef struct seq_0_Ilvi9zw_con0ljxz8{
  NI64 len_0;
  X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5* data_0;}
seq_0_Ilvi9zw_con0ljxz8;
typedef struct string_0_sysvq0asl{
  NU64 bytes_0;
  LongString_0_sysvq0asl* more_0;}
string_0_sysvq0asl;
typedef struct X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5{
  string_0_sysvq0asl fld_0;
  string_0_sysvq0asl fld_1;}
X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5;
typedef struct LongString_0_sysvq0asl{
  NI64 fullLen_0;
  NI64 rc_0;
  NI64 capImpl_0;
  NC8 data_0[];}
LongString_0_sysvq0asl;
typedef N_NIMCALL_PTR(void,  X60Qt_0_IAiS64ZSEAnimcallZAfalseZAR17_sysvq0asl)(NI64);
static inline void add_0_I3qbx4y1_ind32misp(seq_0_Ilvi9zw_con0ljxz8* s_1, X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5 elem_1);
static inline string_0_sysvq0asl nimStrDup(string_0_sysvq0asl s_51);
extern string_0_sysvq0asl const absCases_0_absw182lg1;
extern string_0_sysvq0asl const acosCases_0_aco2z9hug1;
extern string_0_sysvq0asl const acoshCases_0_acoapt5qx;
extern string_0_sysvq0asl const addCases_0_add1abaj5;
extern string_0_sysvq0asl const allCases_0_all4iqzt11;
extern string_0_sysvq0asl const anyCases_0_anyj5q3d;
extern string_0_sysvq0asl const arangeCases_0_araoy09m51;
extern string_0_sysvq0asl const argmaxCases_0_argbd2wl1;
extern string_0_sysvq0asl const argminCases_0_argvjc5qw1;
extern string_0_sysvq0asl const argsortCases_0_argtq1yla1;
extern string_0_sysvq0asl const asarrayCases_0_asaidv2a5;
extern string_0_sysvq0asl const asinCases_0_asimnp42o1;
extern string_0_sysvq0asl const asinhCases_0_asispg2y3;
extern string_0_sysvq0asl const astypeCases_0_ast97d1zz;
extern string_0_sysvq0asl const atanCases_0_ataq337h4;
extern string_0_sysvq0asl const atan2Cases_0_ata1pa8p31;
extern string_0_sysvq0asl const atanhCases_0_ata4h8mf01;
extern string_0_sysvq0asl const bitwiseAndCases_0_bitkbkdqb1;
extern LongString_0_sysvq0asl const strlit_0_I5581861321464330334_con0ljxz8;
extern string_0_sysvq0asl const bitwiseInvertCases_0_bit4e6w6x1;
extern string_0_sysvq0asl const bitwiseLeftShiftCases_0_bitzl3cqt;
extern LongString_0_sysvq0asl const strlit_0_I454239955807904967_con0ljxz8;
extern string_0_sysvq0asl const bitwiseOrCases_0_bitkbd43i1;
extern LongString_0_sysvq0asl const strlit_0_I12825798535974961900_con0ljxz8;
extern string_0_sysvq0asl const bitwiseRightShiftCases_0_bitw446ti;
extern LongString_0_sysvq0asl const strlit_0_I3485312364919679526_con0ljxz8;
extern string_0_sysvq0asl const bitwiseXorCases_0_bit2134oa;
extern LongString_0_sysvq0asl const strlit_0_I9469113211277095334_con0ljxz8;
extern string_0_sysvq0asl const blockAtCases_0_blocxv9cs;
extern LongString_0_sysvq0asl const strlit_0_I18194267354342496818_con0ljxz8;
extern string_0_sysvq0asl const broadcastArraysCases_0_bro97wzt91;
extern LongString_0_sysvq0asl const strlit_0_I11366123041828149803_con0ljxz8;
extern string_0_sysvq0asl const broadcastShapesCases_0_brokvdd6t1;
extern LongString_0_sysvq0asl const strlit_0_I8128922153769736451_con0ljxz8;
extern string_0_sysvq0asl const broadcastToCases_0_broa6gve2;
extern LongString_0_sysvq0asl const strlit_0_I13302349985695253872_con0ljxz8;
extern string_0_sysvq0asl const canCastCases_0_canf7hyno;
extern LongString_0_sysvq0asl const strlit_0_I4714839052666088949_con0ljxz8;
extern string_0_sysvq0asl const ceilCases_0_ceiojk2so1;
extern string_0_sysvq0asl const clipCases_0_clivme7ix1;
extern string_0_sysvq0asl const complexCases_0_com34outr;
extern string_0_sysvq0asl const concatCases_0_con4v95mu1;
extern string_0_sysvq0asl const conjCases_0_conh8b9u41;
extern string_0_sysvq0asl const copysignCases_0_copz6vkli1;
extern LongString_0_sysvq0asl const strlit_0_I9496862717352779781_con0ljxz8;
extern string_0_sysvq0asl const cosCases_0_cosmawqic1;
extern string_0_sysvq0asl const coshCases_0_cosl916zf;
extern string_0_sysvq0asl const countNonzeroCases_0_cou2yduhe;
extern LongString_0_sysvq0asl const strlit_0_I18060138837194926170_con0ljxz8;
extern string_0_sysvq0asl const crossCases_0_crotpnjme;
extern string_0_sysvq0asl const cumulativeProdCases_0_cum9a5g8a;
extern LongString_0_sysvq0asl const strlit_0_I861945473357088502_con0ljxz8;
extern string_0_sysvq0asl const cumulativeSumCases_0_cumbkwfsa1;
extern LongString_0_sysvq0asl const strlit_0_I268028929573659914_con0ljxz8;
extern string_0_sysvq0asl const defaultDtypesCases_0_defrlbfel1;
extern LongString_0_sysvq0asl const strlit_0_I15765410240531301930_con0ljxz8;
extern string_0_sysvq0asl const diagonalCases_0_dia8vc9ux1;
extern LongString_0_sysvq0asl const strlit_0_I11606098318795229786_con0ljxz8;
extern string_0_sysvq0asl const diffCases_0_difeira92;
extern string_0_sysvq0asl const divideCases_0_divc636pw1;
extern string_0_sysvq0asl const dtypesCases_0_dtya6r1g2;
extern string_0_sysvq0asl const emptyCases_0_empuxdiw71;
extern string_0_sysvq0asl const emptyLikeCases_0_empdwrd0a1;
extern LongString_0_sysvq0asl const strlit_0_I11602168743376585712_con0ljxz8;
extern string_0_sysvq0asl const equalCases_0_equkotf8e;
extern string_0_sysvq0asl const expCases_0_expkm1c9y;
extern string_0_sysvq0asl const expm1Cases_0_expe0zobh1;
extern string_0_sysvq0asl const eyeCases_0_eye65f0o3;
extern string_0_sysvq0asl const fftCases_0_fftitpmno;
extern string_0_sysvq0asl const fftfreqCases_0_fftquzh4x1;
extern string_0_sysvq0asl const fftnCases_0_fft0iu8v31;
extern string_0_sysvq0asl const fftshiftCases_0_fft5x7z4y1;
extern LongString_0_sysvq0asl const strlit_0_I3206321315340793257_con0ljxz8;
extern string_0_sysvq0asl const finfoCases_0_finyumhdx;
extern string_0_sysvq0asl const flipCases_0_flijlpcmm;
extern string_0_sysvq0asl const floorCases_0_flojj0y5;
extern string_0_sysvq0asl const floorDivideCases_0_flotrgq1m1;
extern LongString_0_sysvq0asl const strlit_0_I2857351376841608691_con0ljxz8;
extern string_0_sysvq0asl const fullCases_0_ful48emtz;
extern string_0_sysvq0asl const fullLikeCases_0_ful10yf6f;
extern LongString_0_sysvq0asl const strlit_0_I15705156419920142074_con0ljxz8;
extern string_0_sysvq0asl const getitemCases_0_getzv3em9;
extern string_0_sysvq0asl const greaterCases_0_grezostlg;
extern string_0_sysvq0asl const greaterEqualCases_0_greuny75y1;
extern LongString_0_sysvq0asl const strlit_0_I9981396379596691494_con0ljxz8;
extern string_0_sysvq0asl const hfftCases_0_hffdnzltp;
extern string_0_sysvq0asl const hypotCases_0_hyp6i1vex;
extern string_0_sysvq0asl const iaddCases_0_iad1itzg7;
extern string_0_sysvq0asl const iaddBlockAtCases_0_iadq080m3;
extern LongString_0_sysvq0asl const strlit_0_I8232539642624878303_con0ljxz8;
extern string_0_sysvq0asl const ifftCases_0_iff08xek11;
extern string_0_sysvq0asl const ifftnCases_0_iffe1bg5j1;
extern string_0_sysvq0asl const ifftshiftCases_0_iffce8xmw;
extern LongString_0_sysvq0asl const strlit_0_I7437841502355185912_con0ljxz8;
extern string_0_sysvq0asl const ifloordivCases_0_ifl4pck5s1;
extern LongString_0_sysvq0asl const strlit_0_I11025648847321608469_con0ljxz8;
extern string_0_sysvq0asl const ihfftCases_0_ihfpj9dda1;
extern string_0_sysvq0asl const iinfoCases_0_iin57lmzf1;
extern string_0_sysvq0asl const imagCases_0_imaqqik4c;
extern string_0_sysvq0asl const imodCases_0_imoe1s4w81;
extern string_0_sysvq0asl const imulCases_0_imu291n2n;
extern string_0_sysvq0asl const indexArrayCases_0_indvv0ve3;
extern LongString_0_sysvq0asl const strlit_0_I3263603914133562673_con0ljxz8;
extern string_0_sysvq0asl const ipowCases_0_ipoo0bhqk;
extern string_0_sysvq0asl const irfftCases_0_irfupgzok1;
extern string_0_sysvq0asl const irfftnCases_0_irfkvt3vb1;
extern string_0_sysvq0asl const isdtypeCases_0_isdt8dvcs1;
extern string_0_sysvq0asl const isfiniteCases_0_isfsp7jc6;
extern string_0_sysvq0asl const isinCases_0_isi41qgcl;
extern string_0_sysvq0asl const isinfCases_0_isi1fa18p;
extern string_0_sysvq0asl const isnanCases_0_isnebt2sl;
extern string_0_sysvq0asl const isubCases_0_isuthne4e;
extern string_0_sysvq0asl const itruedivCases_0_itr7dpkkm1;
extern LongString_0_sysvq0asl const strlit_0_I969488594863562919_con0ljxz8;
extern string_0_sysvq0asl const lessCases_0_leshwnxbe;
extern string_0_sysvq0asl const lessEqualCases_0_leskio25w1;
extern LongString_0_sysvq0asl const strlit_0_I8583157010961675311_con0ljxz8;
extern string_0_sysvq0asl const linspaceCases_0_linlsgyvm1;
extern LongString_0_sysvq0asl const strlit_0_I9514979540496465822_con0ljxz8;
extern string_0_sysvq0asl const logCases_0_logleltpm1;
extern string_0_sysvq0asl const log10Cases_0_logt2m79e1;
extern string_0_sysvq0asl const log1pCases_0_logajm8mw;
extern string_0_sysvq0asl const log2Cases_0_logbj1ox71;
extern string_0_sysvq0asl const logaddexpCases_0_logsypmxh;
extern LongString_0_sysvq0asl const strlit_0_I6923819069177257623_con0ljxz8;
extern string_0_sysvq0asl const logicalAndCases_0_logrn5qkq1;
extern LongString_0_sysvq0asl const strlit_0_I10136772116335698714_con0ljxz8;
extern string_0_sysvq0asl const logicalNotCases_0_logulis9d;
extern string_0_sysvq0asl const logicalOrCases_0_logilfaw6;
extern LongString_0_sysvq0asl const strlit_0_I8725008727322942328_con0ljxz8;
extern string_0_sysvq0asl const logicalXorCases_0_logiskoq81;
extern LongString_0_sysvq0asl const strlit_0_I5686321780947998618_con0ljxz8;
extern string_0_sysvq0asl const matmulCases_0_mat6k5xyl;
extern string_0_sysvq0asl const matrixNormCases_0_mat2ie56k;
extern LongString_0_sysvq0asl const strlit_0_I16444247462030161611_con0ljxz8;
extern string_0_sysvq0asl const matrixPowerCases_0_matxttnsx;
extern LongString_0_sysvq0asl const strlit_0_I2547127634340915850_con0ljxz8;
extern string_0_sysvq0asl const matrixTransposeCases_0_mata8lt2p1;
extern LongString_0_sysvq0asl const strlit_0_I9954342786226205660_con0ljxz8;
extern string_0_sysvq0asl const maxCases_0_maxfme90y;
extern string_0_sysvq0asl const maximumCases_0_maxyc8kxx1;
extern string_0_sysvq0asl const meanCases_0_meax8yqfw1;
extern string_0_sysvq0asl const meshgridCases_0_mes8mb5ze;
extern LongString_0_sysvq0asl const strlit_0_I2148138729283842956_con0ljxz8;
extern string_0_sysvq0asl const minCases_0_minn47x2j;
extern string_0_sysvq0asl const minimumCases_0_minbox4ad1;
extern string_0_sysvq0asl const moveaxisCases_0_mov8lj8q2;
extern LongString_0_sysvq0asl const strlit_0_I14448812506982274725_con0ljxz8;
extern string_0_sysvq0asl const multiplyCases_0_mulqvpwik;
extern LongString_0_sysvq0asl const strlit_0_I5360832793319323877_con0ljxz8;
extern string_0_sysvq0asl const negativeCases_0_neg3ijtf;
extern string_0_sysvq0asl const nextafterCases_0_nexr9srvx1;
extern LongString_0_sysvq0asl const strlit_0_I1466219301333552946_con0ljxz8;
extern string_0_sysvq0asl const nonzeroCases_0_nont59c8t1;
extern string_0_sysvq0asl const notEqualCases_0_notwchujh1;
extern LongString_0_sysvq0asl const strlit_0_I2847953175827225077_con0ljxz8;
extern string_0_sysvq0asl const onesCases_0_oneyjem3m1;
extern string_0_sysvq0asl const onesLikeCases_0_one2g6dev1;
extern LongString_0_sysvq0asl const strlit_0_I6927977133373156898_con0ljxz8;
extern string_0_sysvq0asl const outerCases_0_outn8br1l;
extern string_0_sysvq0asl const permuteDimsCases_0_pery2al;
extern LongString_0_sysvq0asl const strlit_0_I18331005595551650169_con0ljxz8;
extern string_0_sysvq0asl const positiveCases_0_posnun0sz;
extern LongString_0_sysvq0asl const strlit_0_I5554175458581045338_con0ljxz8;
extern string_0_sysvq0asl const powCases_0_powqje5lg1;
extern string_0_sysvq0asl const prodCases_0_prob71k84;
extern string_0_sysvq0asl const randomChoiceCases_0_rany64u921;
extern LongString_0_sysvq0asl const strlit_0_I6202850017352040196_con0ljxz8;
extern string_0_sysvq0asl const randomExponentialCases_0_ranu07myd1;
extern LongString_0_sysvq0asl const strlit_0_I15194858021802730490_con0ljxz8;
extern string_0_sysvq0asl const randomNormalCases_0_ranu9v09b;
extern LongString_0_sysvq0asl const strlit_0_I17130051710558899632_con0ljxz8;
extern string_0_sysvq0asl const randomPermutationCases_0_ran9kd9f7;
extern LongString_0_sysvq0asl const strlit_0_I11761368774204304437_con0ljxz8;
extern string_0_sysvq0asl const randomRandintCases_0_ranshiv1u1;
extern LongString_0_sysvq0asl const strlit_0_I17245246638292279929_con0ljxz8;
extern string_0_sysvq0asl const randomSampleCases_0_ranye6bg3;
extern LongString_0_sysvq0asl const strlit_0_I6362737534848657717_con0ljxz8;
extern string_0_sysvq0asl const randomShuffleCases_0_ran78xomh1;
extern LongString_0_sysvq0asl const strlit_0_I16984664520209882600_con0ljxz8;
extern string_0_sysvq0asl const randomStandardNormalCases_0_ranrb8sdm;
extern LongString_0_sysvq0asl const strlit_0_I16332083608298431460_con0ljxz8;
extern string_0_sysvq0asl const randomUniformCases_0_rantgj49y1;
extern LongString_0_sysvq0asl const strlit_0_I2412328120095528257_con0ljxz8;
extern string_0_sysvq0asl const realCases_0_rea0p3i9v1;
extern string_0_sysvq0asl const reciprocalCases_0_recznseyl;
extern LongString_0_sysvq0asl const strlit_0_I981337687132313845_con0ljxz8;
extern string_0_sysvq0asl const remainderCases_0_remricoii1;
extern LongString_0_sysvq0asl const strlit_0_I6898050188594125656_con0ljxz8;
extern string_0_sysvq0asl const repeatCases_0_rep611ou3;
extern string_0_sysvq0asl const reshapeCases_0_resqbydtx;
extern string_0_sysvq0asl const resultTypeCases_0_resyqrk7c;
extern LongString_0_sysvq0asl const strlit_0_I8555442084175609641_con0ljxz8;
extern string_0_sysvq0asl const resultTypeManyCases_0_restfwpm71;
extern LongString_0_sysvq0asl const strlit_0_I5965664196746778133_con0ljxz8;
extern string_0_sysvq0asl const resultTypeNumberCases_0_rescegt851;
extern LongString_0_sysvq0asl const strlit_0_I6355321701061041327_con0ljxz8;
extern string_0_sysvq0asl const rfftCases_0_rffh66j6b1;
extern string_0_sysvq0asl const rfftfreqCases_0_rffntj8jx;
extern LongString_0_sysvq0asl const strlit_0_I10298040568296548397_con0ljxz8;
extern string_0_sysvq0asl const rfftnCases_0_rff5h8lqn1;
extern string_0_sysvq0asl const rollCases_0_rolo9jxh81;
extern string_0_sysvq0asl const roundCases_0_routwt9eb;
extern string_0_sysvq0asl const searchsortedCases_0_seabo21cc;
extern LongString_0_sysvq0asl const strlit_0_I10695197141313253164_bachjlq201;
extern string_0_sysvq0asl const setBlockAtCases_0_setot49sq;
extern LongString_0_sysvq0asl const strlit_0_I13311289699025984851_con0ljxz8;
extern string_0_sysvq0asl const setitemCases_0_setdzluni;
extern string_0_sysvq0asl const setitemOverlapCases_0_setjmj26h;
extern LongString_0_sysvq0asl const strlit_0_I2991967132591945740_con0ljxz8;
extern string_0_sysvq0asl const signCases_0_siggx7oeb;
extern string_0_sysvq0asl const signbitCases_0_sig3j5spd;
extern string_0_sysvq0asl const sinCases_0_sinqlu869;
extern string_0_sysvq0asl const sinhCases_0_sin0tekbw1;
extern string_0_sysvq0asl const sliceCases_0_sligzcrhx1;
extern string_0_sysvq0asl const sortCases_0_sor5bskfu;
extern string_0_sysvq0asl const sqrtCases_0_sqru4j99k1;
extern string_0_sysvq0asl const squareCases_0_squb48q7x;
extern string_0_sysvq0asl const stackCases_0_stagzt3691;
extern string_0_sysvq0asl const stdCases_0_stdh60mbi1;
extern string_0_sysvq0asl const subtractCases_0_sub0ywkwg;
extern LongString_0_sysvq0asl const strlit_0_I5817958895473892673_con0ljxz8;
extern string_0_sysvq0asl const sumCases_0_sumho5vya1;
extern string_0_sysvq0asl const sumTiledCases_0_sum69ybke1;
extern LongString_0_sysvq0asl const strlit_0_I16647521006979564711_con0ljxz8;
extern string_0_sysvq0asl const takeCases_0_tak8wb5cf1;
extern string_0_sysvq0asl const takeAlongAxisCases_0_taku8vjcs;
extern LongString_0_sysvq0asl const strlit_0_I2055476982723810388_con0ljxz8;
extern string_0_sysvq0asl const tanCases_0_tan2e58831;
extern string_0_sysvq0asl const tanhCases_0_tanfa75vf1;
extern string_0_sysvq0asl const tensordotCases_0_tenwq6u3m1;
extern LongString_0_sysvq0asl const strlit_0_I10414966557892395531_con0ljxz8;
extern string_0_sysvq0asl const tileCases_0_til1ynzxw1;
extern string_0_sysvq0asl const traceCases_0_tra4ugzrm;
extern string_0_sysvq0asl const trilCases_0_trip6bgcy1;
extern string_0_sysvq0asl const triuCases_0_tri6rhiyu1;
extern string_0_sysvq0asl const truncCases_0_trui25as91;
extern string_0_sysvq0asl const uniqueAllCases_0_uniu4qwxi1;
extern LongString_0_sysvq0asl const strlit_0_I15765335316233613054_con0ljxz8;
extern string_0_sysvq0asl const uniqueCountsCases_0_uniuz1avd1;
extern LongString_0_sysvq0asl const strlit_0_I5912819699299313979_con0ljxz8;
extern string_0_sysvq0asl const uniqueInverseCases_0_unidatx51;
extern LongString_0_sysvq0asl const strlit_0_I6661261585852810093_con0ljxz8;
extern string_0_sysvq0asl const uniqueValuesCases_0_uni4u603y;
extern LongString_0_sysvq0asl const strlit_0_I9874948812691010001_con0ljxz8;
extern string_0_sysvq0asl const unstackCases_0_unsokm8gg;
extern string_0_sysvq0asl const varCases_0_vard7f1al1;
extern string_0_sysvq0asl const vecdotCases_0_vecu46wye1;
extern string_0_sysvq0asl const vectorNormCases_0_vec6a5ppx1;
extern LongString_0_sysvq0asl const strlit_0_I10604244850174279541_con0ljxz8;
extern string_0_sysvq0asl const whereCases_0_whepogcrf;
extern string_0_sysvq0asl const zerosCases_0_zerzmodrg;
extern string_0_sysvq0asl const zerosLikeCases_0_zerfjo11s;
extern LongString_0_sysvq0asl const strlit_0_I17143670828963203262_con0ljxz8;
extern NI64 allocatedSize_0_sysvq0asl(void* p_29);
static inline NI64 recalcCap_0_sysvq0asl(NI64 oldCap_0, NI64 addedElements_0);
extern void* realloc_1_sysvq0asl(void* p_27, NI64 size_34);
extern X60Qt_0_IAiS64ZSEAnimcallZAfalseZAR17_sysvq0asl oomHandler_0_sysvq0asl;
static inline void seqFenceExit_0_sysvq0asl(NB8 fenced_0);
extern void nimStrDestroy(string_0_sysvq0asl s_49);
LongString_0_sysvq0asl const strlit_0_I11400470495009812857_ind32misp = {
  .fullLen_0 = IL64(14), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "bitwise_invert"}
;
LongString_0_sysvq0asl const strlit_0_I2341588790204213142_ind32misp = {
  .fullLen_0 = IL64(8), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "isfinite"}
;
LongString_0_sysvq0asl const strlit_0_I1028601411511119286_ind32misp = {
  .fullLen_0 = IL64(11), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "logical_not"}
;
LongString_0_sysvq0asl const strlit_0_I12682538616232704602_ind32misp = {
  .fullLen_0 = IL64(8), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "negative"}
;
seq_0_Ilvi9zw_con0ljxz8 referenceValues_0_ind32misp(void){
  seq_0_Ilvi9zw_con0ljxz8 result_0;
  {
    {
      (*(&result_0)).len_0 = IL64(0);
      (*(&result_0)).data_0 = NIM_NIL;
      returnLabelX60Qh_2: ;}}
  {
    {
      result_0 = (seq_0_Ilvi9zw_con0ljxz8){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_8: ;}}
  string_0_sysvq0asl X60Qxc_0 = nimStrDup(absCases_0_absw182lg1);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 1935827203ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_0}
  );
  string_0_sysvq0asl X60Qxc_1 = nimStrDup(acosCases_0_aco2z9hug1);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 495790022916ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_1}
  );
  string_0_sysvq0asl X60Qxc_2 = nimStrDup(acoshCases_0_acoapt5qx);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 114844999311621ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_2}
  );
  string_0_sysvq0asl X60Qxc_3 = nimStrDup(addCases_0_add1abaj5);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 1684300035ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_3}
  );
  string_0_sysvq0asl X60Qxc_4 = nimStrDup(allCases_0_all4iqzt11);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 1819042051ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_4}
  );
  string_0_sysvq0asl X60Qxc_5 = nimStrDup(anyCases_0_anyj5q3d);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 2037276931ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_5}
  );
  string_0_sysvq0asl X60Qxc_6 = nimStrDup(arangeCases_0_araoy09m51);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 28542696426725638ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_6}
  );
  string_0_sysvq0asl X60Qxc_7 = nimStrDup(argmaxCases_0_argbd2wl1);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 33884119720157446ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_7}
  );
  string_0_sysvq0asl X60Qxc_8 = nimStrDup(argminCases_0_argvjc5qw1);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 31078166046073094ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_8}
  );
  string_0_sysvq0asl X60Qxc_9 = nimStrDup(argsortCases_0_argtq1yla1);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 8390891597192126727ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_9}
  );
  string_0_sysvq0asl X60Qxc_10 = nimStrDup(asarrayCases_0_asaidv2a5);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 8746397786917003527ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_10}
  );
  string_0_sysvq0asl X60Qxc_11 = nimStrDup(asinCases_0_asimnp42o1);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 474215571716ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_11}
  );
  string_0_sysvq0asl X60Qxc_12 = nimStrDup(asinhCases_0_asispg2y3);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 114823424860421ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_12}
  );
  string_0_sysvq0asl X60Qxc_13 = nimStrDup(astypeCases_0_ast97d1zz);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 28552639594848518ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_13}
  );
  string_0_sysvq0asl X60Qxc_14 = nimStrDup(atanCases_0_ataq337h4);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 474081419524ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_14}
  );
  string_0_sysvq0asl X60Qxc_15 = nimStrDup(atan2Cases_0_ata1pa8p31);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 55449662808325ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_15}
  );
  string_0_sysvq0asl X60Qxc_16 = nimStrDup(atanhCases_0_ata4h8mf01);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 114823290708229ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_16}
  );
  string_0_sysvq0asl X60Qxc_17 = nimStrDup(bitwiseAndCases_0_bitkbkdqb1);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 7310302581927535358ull, .more_0 = (&strlit_0_I5581861321464330334_con0ljxz8)}
    , .fld_1 = X60Qxc_17}
  );
  string_0_sysvq0asl X60Qxc_18 = nimStrDup(bitwiseInvertCases_0_bit4e6w6x1);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 7310302581927535358ull, .more_0 = (&strlit_0_I11400470495009812857_ind32misp)}
    , .fld_1 = X60Qxc_18}
  );
  string_0_sysvq0asl X60Qxc_19 = nimStrDup(bitwiseLeftShiftCases_0_bitzl3cqt);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 7310302581927535358ull, .more_0 = (&strlit_0_I454239955807904967_con0ljxz8)}
    , .fld_1 = X60Qxc_19}
  );
  string_0_sysvq0asl X60Qxc_20 = nimStrDup(bitwiseOrCases_0_bitkbd43i1);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 7310302581927535358ull, .more_0 = (&strlit_0_I12825798535974961900_con0ljxz8)}
    , .fld_1 = X60Qxc_20}
  );
  string_0_sysvq0asl X60Qxc_21 = nimStrDup(bitwiseRightShiftCases_0_bitw446ti);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 7310302581927535358ull, .more_0 = (&strlit_0_I3485312364919679526_con0ljxz8)}
    , .fld_1 = X60Qxc_21}
  );
  string_0_sysvq0asl X60Qxc_22 = nimStrDup(bitwiseXorCases_0_bit2134oa);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 7310302581927535358ull, .more_0 = (&strlit_0_I9469113211277095334_con0ljxz8)}
    , .fld_1 = X60Qxc_22}
  );
  string_0_sysvq0asl X60Qxc_23 = nimStrDup(blockAtCases_0_blocxv9cs);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 7016444819281830654ull, .more_0 = (&strlit_0_I18194267354342496818_con0ljxz8)}
    , .fld_1 = X60Qxc_23}
  );
  string_0_sysvq0asl X60Qxc_24 = nimStrDup(broadcastArraysCases_0_bro97wzt91);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 7017563014017737470ull, .more_0 = (&strlit_0_I11366123041828149803_con0ljxz8)}
    , .fld_1 = X60Qxc_24}
  );
  string_0_sysvq0asl X60Qxc_25 = nimStrDup(broadcastShapesCases_0_brokvdd6t1);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 7017563014017737470ull, .more_0 = (&strlit_0_I8128922153769736451_con0ljxz8)}
    , .fld_1 = X60Qxc_25}
  );
  string_0_sysvq0asl X60Qxc_26 = nimStrDup(broadcastToCases_0_broa6gve2);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 7017563014017737470ull, .more_0 = (&strlit_0_I13302349985695253872_con0ljxz8)}
    , .fld_1 = X60Qxc_26}
  );
  string_0_sysvq0asl X60Qxc_27 = nimStrDup(canCastCases_0_canf7hyno);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 8314035648627565566ull, .more_0 = (&strlit_0_I4714839052666088949_con0ljxz8)}
    , .fld_1 = X60Qxc_27}
  );
  string_0_sysvq0asl X60Qxc_28 = nimStrDup(ceilCases_0_ceiojk2so1);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 465624720132ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_28}
  );
  string_0_sysvq0asl X60Qxc_29 = nimStrDup(clipCases_0_clivme7ix1);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 482805048068ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_29}
  );
  string_0_sysvq0asl X60Qxc_30 = nimStrDup(complexCases_0_com34outr);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 8675459487327281927ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_30}
  );
  string_0_sysvq0asl X60Qxc_31 = nimStrDup(concatCases_0_con4v95mu1);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 32758176980886278ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_31}
  );
  string_0_sysvq0asl X60Qxc_32 = nimStrDup(conjCases_0_conh8b9u41);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 457119326980ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_32}
  );
  string_0_sysvq0asl X60Qxc_33 = nimStrDup(copysignCases_0_copz6vkli1);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 7451614023875781630ull, .more_0 = (&strlit_0_I9496862717352779781_con0ljxz8)}
    , .fld_1 = X60Qxc_33}
  );
  string_0_sysvq0asl X60Qxc_34 = nimStrDup(cosCases_0_cosmawqic1);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 1936679683ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_34}
  );
  string_0_sysvq0asl X60Qxc_35 = nimStrDup(coshCases_0_cosl916zf);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 448613278468ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_35}
  );
  string_0_sysvq0asl X60Qxc_36 = nimStrDup(countNonzeroCases_0_cou2yduhe);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 7953203484725044222ull, .more_0 = (&strlit_0_I18060138837194926170_con0ljxz8)}
    , .fld_1 = X60Qxc_36}
  );
  string_0_sysvq0asl X60Qxc_37 = nimStrDup(crossCases_0_crotpnjme);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 126939628200709ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_37}
  );
  string_0_sysvq0asl X60Qxc_38 = nimStrDup(cumulativeProdCases_0_cum9a5g8a);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 8386103232743957502ull, .more_0 = (&strlit_0_I861945473357088502_con0ljxz8)}
    , .fld_1 = X60Qxc_38}
  );
  string_0_sysvq0asl X60Qxc_39 = nimStrDup(cumulativeSumCases_0_cumbkwfsa1);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 8386103232743957502ull, .more_0 = (&strlit_0_I268028929573659914_con0ljxz8)}
    , .fld_1 = X60Qxc_39}
  );
  string_0_sysvq0asl X60Qxc_40 = nimStrDup(defaultDtypesCases_0_defrlbfel1);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 8389209267074589950ull, .more_0 = (&strlit_0_I15765410240531301930_con0ljxz8)}
    , .fld_1 = X60Qxc_40}
  );
  string_0_sysvq0asl X60Qxc_41 = nimStrDup(diagonalCases_0_dia8vc9ux1);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 7020671358923793662ull, .more_0 = (&strlit_0_I11606098318795229786_con0ljxz8)}
    , .fld_1 = X60Qxc_41}
  );
  string_0_sysvq0asl X60Qxc_42 = nimStrDup(diffCases_0_difeira92);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 439804847108ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_42}
  );
  string_0_sysvq0asl X60Qxc_43 = nimStrDup(divideCases_0_divc636pw1);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 28539376768738310ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_43}
  );
  string_0_sysvq0asl X60Qxc_44 = nimStrDup(dtypesCases_0_dtya6r1g2);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 32481156070138886ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_44}
  );
  string_0_sysvq0asl X60Qxc_45 = nimStrDup(emptyCases_0_empuxdiw71);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 133541009384709ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_45}
  );
  string_0_sysvq0asl X60Qxc_46 = nimStrDup(emptyLikeCases_0_empdwrd0a1);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 7809093819893114366ull, .more_0 = (&strlit_0_I11602168743376585712_con0ljxz8)}
    , .fld_1 = X60Qxc_46}
  );
  string_0_sysvq0asl X60Qxc_47 = nimStrDup(equalCases_0_equkotf8e);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 119165837993221ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_47}
  );
  string_0_sysvq0asl X60Qxc_48 = nimStrDup(expCases_0_expkm1c9y);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 1886938371ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_48}
  );
  string_0_sysvq0asl X60Qxc_49 = nimStrDup(expm1Cases_0_expe0zobh1);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 54346108134661ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_49}
  );
  string_0_sysvq0asl X60Qxc_50 = nimStrDup(eyeCases_0_eye65f0o3);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 1702454531ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_50}
  );
  string_0_sysvq0asl X60Qxc_51 = nimStrDup(fftCases_0_fftitpmno);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 1952867843ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_51}
  );
  string_0_sysvq0asl X60Qxc_52 = nimStrDup(fftfreqCases_0_fftquzh4x1);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 8171062883298731527ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_52}
  );
  string_0_sysvq0asl X60Qxc_53 = nimStrDup(fftnCases_0_fft0iu8v31);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 474399270404ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_53}
  );
  string_0_sysvq0asl X60Qxc_54 = nimStrDup(fftshiftCases_0_fft5x7z4y1);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 7379544309506664190ull, .more_0 = (&strlit_0_I3206321315340793257_con0ljxz8)}
    , .fld_1 = X60Qxc_54}
  );
  string_0_sysvq0asl X60Qxc_55 = nimStrDup(finfoCases_0_finyumhdx);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 122485729748485ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_55}
  );
  string_0_sysvq0asl X60Qxc_56 = nimStrDup(flipCases_0_flijlpcmm);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 482805048836ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_56}
  );
  string_0_sysvq0asl X60Qxc_57 = nimStrDup(floorCases_0_flojj0y5);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 125822936311301ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_57}
  );
  string_0_sysvq0asl X60Qxc_58 = nimStrDup(floorDivideCases_0_flotrgq1m1);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 7232625349516617470ull, .more_0 = (&strlit_0_I2857351376841608691_con0ljxz8)}
    , .fld_1 = X60Qxc_58}
  );
  string_0_sysvq0asl X60Qxc_59 = nimStrDup(fullCases_0_ful48emtz);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 465676101124ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_59}
  );
  string_0_sysvq0asl X60Qxc_60 = nimStrDup(fullLikeCases_0_ful10yf6f);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 7596551590747924222ull, .more_0 = (&strlit_0_I15705156419920142074_con0ljxz8)}
    , .fld_1 = X60Qxc_60}
  );
  string_0_sysvq0asl X60Qxc_61 = nimStrDup(getitemCases_0_getzv3em9);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 7882834719055111943ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_61}
  );
  string_0_sysvq0asl X60Qxc_62 = nimStrDup(greaterCases_0_grezostlg);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 8243122654634206983ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_62}
  );
  string_0_sysvq0asl X60Qxc_63 = nimStrDup(greaterEqualCases_0_greuny75y1);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 8243122654634207230ull, .more_0 = (&strlit_0_I9981396379596691494_con0ljxz8)}
    , .fld_1 = X60Qxc_63}
  );
  string_0_sysvq0asl X60Qxc_64 = nimStrDup(hfftCases_0_hffdnzltp);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 499934193668ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_64}
  );
  string_0_sysvq0asl X60Qxc_65 = nimStrDup(hypotCases_0_hyp6i1vex);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 128021977196549ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_65}
  );
  string_0_sysvq0asl X60Qxc_66 = nimStrDup(iaddCases_0_iad1itzg7);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 431180835076ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_66}
  );
  string_0_sysvq0asl X60Qxc_67 = nimStrDup(iaddBlockAtCases_0_iadq080m3);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 7809909588599335422ull, .more_0 = (&strlit_0_I8232539642624878303_con0ljxz8)}
    , .fld_1 = X60Qxc_67}
  );
  string_0_sysvq0asl X60Qxc_68 = nimStrDup(ifftCases_0_iff08xek11);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 499934193924ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_68}
  );
  string_0_sysvq0asl X60Qxc_69 = nimStrDup(ifftnCases_0_iffe1bg5j1);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 121446213249285ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_69}
  );
  string_0_sysvq0asl X60Qxc_70 = nimStrDup(ifftshiftCases_0_iffce8xmw);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 7595447715331729918ull, .more_0 = (&strlit_0_I7437841502355185912_con0ljxz8)}
    , .fld_1 = X60Qxc_70}
  );
  string_0_sysvq0asl X60Qxc_71 = nimStrDup(ifloordivCases_0_ifl4pck5s1);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 7237970075488512510ull, .more_0 = (&strlit_0_I11025648847321608469_con0ljxz8)}
    , .fld_1 = X60Qxc_71}
  );
  string_0_sysvq0asl X60Qxc_72 = nimStrDup(ihfftCases_0_ihfpj9dda1);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 127983153604869ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_72}
  );
  string_0_sysvq0asl X60Qxc_73 = nimStrDup(iinfoCases_0_iin57lmzf1);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 122485729749253ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_73}
  );
  string_0_sysvq0asl X60Qxc_74 = nimStrDup(imagCases_0_imaqqik4c);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 444016191748ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_74}
  );
  string_0_sysvq0asl X60Qxc_75 = nimStrDup(imodCases_0_imoe1s4w81);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 431366170884ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_75}
  );
  string_0_sysvq0asl X60Qxc_76 = nimStrDup(imulCases_0_imu291n2n);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 465826572548ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_76}
  );
  string_0_sysvq0asl X60Qxc_77 = nimStrDup(indexArrayCases_0_indvv0ve3);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 7016459121338509822ull, .more_0 = (&strlit_0_I3263603914133562673_con0ljxz8)}
    , .fld_1 = X60Qxc_77}
  );
  string_0_sysvq0asl X60Qxc_78 = nimStrDup(ipowCases_0_ipoo0bhqk);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 512970746116ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_78}
  );
  string_0_sysvq0asl X60Qxc_79 = nimStrDup(irfftCases_0_irfupgzok1);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 127983154260229ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_79}
  );
  string_0_sysvq0asl X60Qxc_80 = nimStrDup(irfftnCases_0_irfkvt3vb1);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 31090230592432390ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_80}
  );
  string_0_sysvq0asl X60Qxc_81 = nimStrDup(isdtypeCases_0_isdt8dvcs1);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 7309475736030767367ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_81}
  );
  string_0_sysvq0asl X60Qxc_82 = nimStrDup(isfiniteCases_0_isfsp7jc6);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 8388357179923720702ull, .more_0 = (&strlit_0_I2341588790204213142_ind32misp)}
    , .fld_1 = X60Qxc_82}
  );
  string_0_sysvq0asl X60Qxc_83 = nimStrDup(isinCases_0_isi41qgcl);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 474215573764ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_83}
  );
  string_0_sysvq0asl X60Qxc_84 = nimStrDup(isinfCases_0_isi1fa18p);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 112624401606917ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_84}
  );
  string_0_sysvq0asl X60Qxc_85 = nimStrDup(isnanCases_0_isnebt2sl);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 121364743940357ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_85}
  );
  string_0_sysvq0asl X60Qxc_86 = nimStrDup(isubCases_0_isuthne4e);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 422877292804ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_86}
  );
  string_0_sysvq0asl X60Qxc_87 = nimStrDup(itruedivCases_0_itr7dpkkm1);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 7594306426759309822ull, .more_0 = (&strlit_0_I969488594863562919_con0ljxz8)}
    , .fld_1 = X60Qxc_87}
  );
  string_0_sysvq0asl X60Qxc_88 = nimStrDup(lessCases_0_leshwnxbe);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 495857265668ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_88}
  );
  string_0_sysvq0asl X60Qxc_89 = nimStrDup(lessEqualCases_0_leskio25w1);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 8171042048395537662ull, .more_0 = (&strlit_0_I8583157010961675311_con0ljxz8)}
    , .fld_1 = X60Qxc_89}
  );
  string_0_sysvq0asl X60Qxc_90 = nimStrDup(linspaceCases_0_linlsgyvm1);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 7161128523571752190ull, .more_0 = (&strlit_0_I9514979540496465822_con0ljxz8)}
    , .fld_1 = X60Qxc_90}
  );
  string_0_sysvq0asl X60Qxc_91 = nimStrDup(logCases_0_logleltpm1);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 1735355395ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_91}
  );
  string_0_sysvq0asl X60Qxc_92 = nimStrDup(log10Cases_0_logt2m79e1);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 52988746886149ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_92}
  );
  string_0_sysvq0asl X60Qxc_93 = nimStrDup(log1pCases_0_logajm8mw);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 123357491063813ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_93}
  );
  string_0_sysvq0asl X60Qxc_94 = nimStrDup(log2Cases_0_logbj1ox71);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 216483720196ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_94}
  );
  string_0_sysvq0asl X60Qxc_95 = nimStrDup(logaddexpCases_0_logsypmxh);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 7306074865011748094ull, .more_0 = (&strlit_0_I6923819069177257623_con0ljxz8)}
    , .fld_1 = X60Qxc_95}
  );
  string_0_sysvq0asl X60Qxc_96 = nimStrDup(logicalAndCases_0_logrn5qkq1);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 7809632533195222270ull, .more_0 = (&strlit_0_I10136772116335698714_con0ljxz8)}
    , .fld_1 = X60Qxc_96}
  );
  string_0_sysvq0asl X60Qxc_97 = nimStrDup(logicalNotCases_0_logulis9d);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 7809632533195222270ull, .more_0 = (&strlit_0_I1028601411511119286_ind32misp)}
    , .fld_1 = X60Qxc_97}
  );
  string_0_sysvq0asl X60Qxc_98 = nimStrDup(logicalOrCases_0_logilfaw6);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 7809632533195222270ull, .more_0 = (&strlit_0_I8725008727322942328_con0ljxz8)}
    , .fld_1 = X60Qxc_98}
  );
  string_0_sysvq0asl X60Qxc_99 = nimStrDup(logicalXorCases_0_logiskoq81);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 7809632533195222270ull, .more_0 = (&strlit_0_I5686321780947998618_con0ljxz8)}
    , .fld_1 = X60Qxc_99}
  );
  string_0_sysvq0asl X60Qxc_100 = nimStrDup(matmulCases_0_mat6k5xyl);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 30528410449177862ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_100}
  );
  string_0_sysvq0asl X60Qxc_101 = nimStrDup(matrixNormCases_0_mat2ie56k);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 6879364371108163070ull, .more_0 = (&strlit_0_I16444247462030161611_con0ljxz8)}
    , .fld_1 = X60Qxc_101}
  );
  string_0_sysvq0asl X60Qxc_102 = nimStrDup(matrixPowerCases_0_matxttnsx);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 6879364371108163070ull, .more_0 = (&strlit_0_I2547127634340915850_con0ljxz8)}
    , .fld_1 = X60Qxc_102}
  );
  string_0_sysvq0asl X60Qxc_103 = nimStrDup(matrixTransposeCases_0_mata8lt2p1);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 6879364371108163070ull, .more_0 = (&strlit_0_I9954342786226205660_con0ljxz8)}
    , .fld_1 = X60Qxc_103}
  );
  string_0_sysvq0asl X60Qxc_104 = nimStrDup(maxCases_0_maxfme90y);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 2019650819ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_104}
  );
  string_0_sysvq0asl X60Qxc_105 = nimStrDup(maximumCases_0_maxyc8kxx1);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 7887330622167936263ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_105}
  );
  string_0_sysvq0asl X60Qxc_106 = nimStrDup(meanCases_0_meax8yqfw1);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 474080439556ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_106}
  );
  string_0_sysvq0asl X60Qxc_107 = nimStrDup(meshgridCases_0_mes8mb5ze);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 7598249219637734910ull, .more_0 = (&strlit_0_I2148138729283842956_con0ljxz8)}
    , .fld_1 = X60Qxc_107}
  );
  string_0_sysvq0asl X60Qxc_108 = nimStrDup(minCases_0_minn47x2j);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 1852402947ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_108}
  );
  string_0_sysvq0asl X60Qxc_109 = nimStrDup(minimumCases_0_minbox4ad1);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 7887330622000688391ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_109}
  );
  string_0_sysvq0asl X60Qxc_110 = nimStrDup(moveaxisCases_0_mov8lj8q2);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 7599931459594317310ull, .more_0 = (&strlit_0_I14448812506982274725_con0ljxz8)}
    , .fld_1 = X60Qxc_110}
  );
  string_0_sysvq0asl X60Qxc_111 = nimStrDup(multiplyCases_0_mulqvpwik);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 7813861302244568574ull, .more_0 = (&strlit_0_I5360832793319323877_con0ljxz8)}
    , .fld_1 = X60Qxc_111}
  );
  string_0_sysvq0asl X60Qxc_112 = nimStrDup(negativeCases_0_neg3ijtf);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 8532478930725465854ull, .more_0 = (&strlit_0_I12682538616232704602_ind32misp)}
    , .fld_1 = X60Qxc_112}
  );
  string_0_sysvq0asl X60Qxc_113 = nimStrDup(nextafterCases_0_nexr9srvx1);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 8387498508888141566ull, .more_0 = (&strlit_0_I1466219301333552946_con0ljxz8)}
    , .fld_1 = X60Qxc_113}
  );
  string_0_sysvq0asl X60Qxc_114 = nimStrDup(nonzeroCases_0_nont59c8t1);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 8030592662068227591ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_114}
  );
  string_0_sysvq0asl X60Qxc_115 = nimStrDup(notEqualCases_0_notwchujh1);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 8462656635455631102ull, .more_0 = (&strlit_0_I2847953175827225077_con0ljxz8)}
    , .fld_1 = X60Qxc_115}
  );
  string_0_sysvq0asl X60Qxc_116 = nimStrDup(onesCases_0_oneyjem3m1);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 495622975236ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_116}
  );
  string_0_sysvq0asl X60Qxc_117 = nimStrDup(onesLikeCases_0_one2g6dev1);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 7596551620694798334ull, .more_0 = (&strlit_0_I6927977133373156898_con0ljxz8)}
    , .fld_1 = X60Qxc_117}
  );
  string_0_sysvq0asl X60Qxc_118 = nimStrDup(outerCases_0_outn8br1l);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 125780071116549ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_118}
  );
  string_0_sysvq0asl X60Qxc_119 = nimStrDup(permuteDimsCases_0_pery2al);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 7310597208060293374ull, .more_0 = (&strlit_0_I18331005595551650169_con0ljxz8)}
    , .fld_1 = X60Qxc_119}
  );
  string_0_sysvq0asl X60Qxc_120 = nimStrDup(positiveCases_0_posnun0sz);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 8532478965287186686ull, .more_0 = (&strlit_0_I5554175458581045338_con0ljxz8)}
    , .fld_1 = X60Qxc_120}
  );
  string_0_sysvq0asl X60Qxc_121 = nimStrDup(powCases_0_powqje5lg1);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 2003791875ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_121}
  );
  string_0_sysvq0asl X60Qxc_122 = nimStrDup(prodCases_0_prob71k84);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 431366500356ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_122}
  );
  string_0_sysvq0asl X60Qxc_123 = nimStrDup(randomChoiceCases_0_rany64u921);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 6876274683203908350ull, .more_0 = (&strlit_0_I6202850017352040196_con0ljxz8)}
    , .fld_1 = X60Qxc_123}
  );
  string_0_sysvq0asl X60Qxc_124 = nimStrDup(randomExponentialCases_0_ranu07myd1);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 6876274683203908350ull, .more_0 = (&strlit_0_I15194858021802730490_con0ljxz8)}
    , .fld_1 = X60Qxc_124}
  );
  string_0_sysvq0asl X60Qxc_125 = nimStrDup(randomNormalCases_0_ranu9v09b);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 6876274683203908350ull, .more_0 = (&strlit_0_I17130051710558899632_con0ljxz8)}
    , .fld_1 = X60Qxc_125}
  );
  string_0_sysvq0asl X60Qxc_126 = nimStrDup(randomPermutationCases_0_ran9kd9f7);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 6876274683203908350ull, .more_0 = (&strlit_0_I11761368774204304437_con0ljxz8)}
    , .fld_1 = X60Qxc_126}
  );
  string_0_sysvq0asl X60Qxc_127 = nimStrDup(randomRandintCases_0_ranshiv1u1);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 6876274683203908350ull, .more_0 = (&strlit_0_I17245246638292279929_con0ljxz8)}
    , .fld_1 = X60Qxc_127}
  );
  string_0_sysvq0asl X60Qxc_128 = nimStrDup(randomSampleCases_0_ranye6bg3);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 6876274683203908350ull, .more_0 = (&strlit_0_I6362737534848657717_con0ljxz8)}
    , .fld_1 = X60Qxc_128}
  );
  string_0_sysvq0asl X60Qxc_129 = nimStrDup(randomShuffleCases_0_ran78xomh1);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 6876274683203908350ull, .more_0 = (&strlit_0_I16984664520209882600_con0ljxz8)}
    , .fld_1 = X60Qxc_129}
  );
  string_0_sysvq0asl X60Qxc_130 = nimStrDup(randomStandardNormalCases_0_ranrb8sdm);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 6876274683203908350ull, .more_0 = (&strlit_0_I16332083608298431460_con0ljxz8)}
    , .fld_1 = X60Qxc_130}
  );
  string_0_sysvq0asl X60Qxc_131 = nimStrDup(randomUniformCases_0_rantgj49y1);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 6876274683203908350ull, .more_0 = (&strlit_0_I2412328120095528257_con0ljxz8)}
    , .fld_1 = X60Qxc_131}
  );
  string_0_sysvq0asl X60Qxc_132 = nimStrDup(realCases_0_rea0p3i9v1);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 465490506244ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_132}
  );
  string_0_sysvq0asl X60Qxc_133 = nimStrDup(reciprocalCases_0_recznseyl);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 8030604683496485630ull, .more_0 = (&strlit_0_I981337687132313845_con0ljxz8)}
    , .fld_1 = X60Qxc_133}
  );
  string_0_sysvq0asl X60Qxc_134 = nimStrDup(remainderCases_0_remricoii1);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 7236837518399075070ull, .more_0 = (&strlit_0_I6898050188594125656_con0ljxz8)}
    , .fld_1 = X60Qxc_134}
  );
  string_0_sysvq0asl X60Qxc_135 = nimStrDup(repeatCases_0_rep611ou3);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 32758185603723782ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_135}
  );
  string_0_sysvq0asl X60Qxc_136 = nimStrDup(reshapeCases_0_resqbydtx);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 7309449296462836231ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_136}
  );
  string_0_sysvq0asl X60Qxc_137 = nimStrDup(resultTypeCases_0_resyqrk7c);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 6878241782604591870ull, .more_0 = (&strlit_0_I8555442084175609641_con0ljxz8)}
    , .fld_1 = X60Qxc_137}
  );
  string_0_sysvq0asl X60Qxc_138 = nimStrDup(resultTypeManyCases_0_restfwpm71);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 6878241782604591870ull, .more_0 = (&strlit_0_I5965664196746778133_con0ljxz8)}
    , .fld_1 = X60Qxc_138}
  );
  string_0_sysvq0asl X60Qxc_139 = nimStrDup(resultTypeNumberCases_0_rescegt851);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 6878241782604591870ull, .more_0 = (&strlit_0_I6355321701061041327_con0ljxz8)}
    , .fld_1 = X60Qxc_139}
  );
  string_0_sysvq0asl X60Qxc_140 = nimStrDup(rfftCases_0_rffh66j6b1);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 499934196228ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_140}
  );
  string_0_sysvq0asl X60Qxc_141 = nimStrDup(rfftfreqCases_0_rffntj8jx);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 7310017795295965950ull, .more_0 = (&strlit_0_I10298040568296548397_con0ljxz8)}
    , .fld_1 = X60Qxc_141}
  );
  string_0_sysvq0asl X60Qxc_142 = nimStrDup(rfftnCases_0_rff5h8lqn1);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 121446213251589ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_142}
  );
  string_0_sysvq0asl X60Qxc_143 = nimStrDup(rollCases_0_rolo9jxh81);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 465675710980ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_143}
  );
  string_0_sysvq0asl X60Qxc_144 = nimStrDup(roundCases_0_routwt9eb);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 110425579418117ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_144}
  );
  string_0_sysvq0asl X60Qxc_145 = nimStrDup(searchsortedCases_0_seabo21cc);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 8316006054851081214ull, .more_0 = (&strlit_0_I10695197141313253164_bachjlq201)}
    , .fld_1 = X60Qxc_145}
  );
  string_0_sysvq0asl X60Qxc_146 = nimStrDup(setBlockAtCases_0_setot49sq);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 8028900397808972798ull, .more_0 = (&strlit_0_I13311289699025984851_con0ljxz8)}
    , .fld_1 = X60Qxc_146}
  );
  string_0_sysvq0asl X60Qxc_147 = nimStrDup(setitemCases_0_setdzluni);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 7882834719055115015ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_147}
  );
  string_0_sysvq0asl X60Qxc_148 = nimStrDup(setitemOverlapCases_0_setjmj26h);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 7882834719055115262ull, .more_0 = (&strlit_0_I2991967132591945740_con0ljxz8)}
    , .fld_1 = X60Qxc_148}
  );
  string_0_sysvq0asl X60Qxc_149 = nimStrDup(signCases_0_siggx7oeb);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 474181366532ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_149}
  );
  string_0_sysvq0asl X60Qxc_150 = nimStrDup(signbitCases_0_sig3j5spd);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 8388344007275148039ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_150}
  );
  string_0_sysvq0asl X60Qxc_151 = nimStrDup(sinCases_0_sinqlu869);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 1852404483ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_151}
  );
  string_0_sysvq0asl X60Qxc_152 = nimStrDup(sinhCases_0_sin0tekbw1);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 448529003268ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_152}
  );
  string_0_sysvq0asl X60Qxc_153 = nimStrDup(sliceCases_0_sligzcrhx1);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 111477644882693ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_153}
  );
  string_0_sysvq0asl X60Qxc_154 = nimStrDup(sortCases_0_sor5bskfu);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 500136112900ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_154}
  );
  string_0_sysvq0asl X60Qxc_155 = nimStrDup(sqrtCases_0_sqru4j99k1);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 500136243972ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_155}
  );
  string_0_sysvq0asl X60Qxc_156 = nimStrDup(squareCases_0_squb48q7x);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 28554735555539718ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_156}
  );
  string_0_sysvq0asl X60Qxc_157 = nimStrDup(stackCases_0_stagzt3691);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 118074580955909ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_157}
  );
  string_0_sysvq0asl X60Qxc_158 = nimStrDup(stdCases_0_stdh60mbi1);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 1685353219ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_158}
  );
  string_0_sysvq0asl X60Qxc_159 = nimStrDup(subtractCases_0_sub0ywkwg);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 7161130726689436670ull, .more_0 = (&strlit_0_I5817958895473892673_con0ljxz8)}
    , .fld_1 = X60Qxc_159}
  );
  string_0_sysvq0asl X60Qxc_160 = nimStrDup(sumCases_0_sumho5vya1);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 1836413699ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_160}
  );
  string_0_sysvq0asl X60Qxc_161 = nimStrDup(sumTiledCases_0_sum69ybke1);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 7811902981857965054ull, .more_0 = (&strlit_0_I16647521006979564711_con0ljxz8)}
    , .fld_1 = X60Qxc_161}
  );
  string_0_sysvq0asl X60Qxc_162 = nimStrDup(takeCases_0_tak8wb5cf1);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 435593245700ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_162}
  );
  string_0_sysvq0asl X60Qxc_163 = nimStrDup(takeAlongAxisCases_0_taku8vjcs);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 7809628118035035390ull, .more_0 = (&strlit_0_I2055476982723810388_con0ljxz8)}
    , .fld_1 = X60Qxc_163}
  );
  string_0_sysvq0asl X60Qxc_164 = nimStrDup(tanCases_0_tan2e58831);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 1851880451ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_164}
  );
  string_0_sysvq0asl X60Qxc_165 = nimStrDup(tanhCases_0_tanfa75vf1);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 448528479236ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_165}
  );
  string_0_sysvq0asl X60Qxc_166 = nimStrDup(tensordotCases_0_tenwq6u3m1);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 7237970092701873406ull, .more_0 = (&strlit_0_I10414966557892395531_con0ljxz8)}
    , .fld_1 = X60Qxc_166}
  );
  string_0_sysvq0asl X60Qxc_167 = nimStrDup(tileCases_0_til1ynzxw1);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 435610547204ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_167}
  );
  string_0_sysvq0asl X60Qxc_168 = nimStrDup(traceCases_0_tra4ugzrm);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 111477511058437ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_168}
  );
  string_0_sysvq0asl X60Qxc_169 = nimStrDup(trilCases_0_trip6bgcy1);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 465625576452ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_169}
  );
  string_0_sysvq0asl X60Qxc_170 = nimStrDup(triuCases_0_tri6rhiyu1);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 504280282116ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_170}
  );
  string_0_sysvq0asl X60Qxc_171 = nimStrDup(truncCases_0_trui25as91);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 109326067987461ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_171}
  );
  string_0_sysvq0asl X60Qxc_172 = nimStrDup(uniqueAllCases_0_uniu4qwxi1);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 6874029536211531262ull, .more_0 = (&strlit_0_I15765335316233613054_con0ljxz8)}
    , .fld_1 = X60Qxc_172}
  );
  string_0_sysvq0asl X60Qxc_173 = nimStrDup(uniqueCountsCases_0_uniuz1avd1);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 6874029536211531262ull, .more_0 = (&strlit_0_I5912819699299313979_con0ljxz8)}
    , .fld_1 = X60Qxc_173}
  );
  string_0_sysvq0asl X60Qxc_174 = nimStrDup(uniqueInverseCases_0_unidatx51);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 6874029536211531262ull, .more_0 = (&strlit_0_I6661261585852810093_con0ljxz8)}
    , .fld_1 = X60Qxc_174}
  );
  string_0_sysvq0asl X60Qxc_175 = nimStrDup(uniqueValuesCases_0_uni4u603y);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 6874029536211531262ull, .more_0 = (&strlit_0_I9874948812691010001_con0ljxz8)}
    , .fld_1 = X60Qxc_175}
  );
  string_0_sysvq0asl X60Qxc_176 = nimStrDup(unstackCases_0_unsokm8gg);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 7738135737533363463ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_176}
  );
  string_0_sysvq0asl X60Qxc_177 = nimStrDup(varCases_0_vard7f1al1);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 1918989827ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_177}
  );
  string_0_sysvq0asl X60Qxc_178 = nimStrDup(vecdotCases_0_vecu46wye1);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 32773574253442566ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_178}
  );
  string_0_sysvq0asl X60Qxc_179 = nimStrDup(vectorNormCases_0_vec6a5ppx1);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 6877682126622652158ull, .more_0 = (&strlit_0_I10604244850174279541_con0ljxz8)}
    , .fld_1 = X60Qxc_179}
  );
  string_0_sysvq0asl X60Qxc_180 = nimStrDup(whereCases_0_whepogcrf);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 111542002022149ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_180}
  );
  string_0_sysvq0asl X60Qxc_181 = nimStrDup(zerosCases_0_zerzmodrg);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 126922497817093ull, .more_0 = NIM_NIL}
    , .fld_1 = X60Qxc_181}
  );
  string_0_sysvq0asl X60Qxc_182 = nimStrDup(zerosLikeCases_0_zerfjo11s);
  add_0_I3qbx4y1_ind32misp((&result_0), (X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5){
    .fld_0 = (string_0_sysvq0asl){
      .bytes_0 = 7809087201381546750ull, .more_0 = (&strlit_0_I17143670828963203262_con0ljxz8)}
    , .fld_1 = X60Qxc_182}
  );
  return result_0;}
static inline void add_0_I3qbx4y1_ind32misp(seq_0_Ilvi9zw_con0ljxz8* s_1, X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5 elem_1){
  NB8 LENGC_OVF_ = NIM_FALSE;
  NB8 fenced_0;
  {
    {
      fenced_0 = NIM_FALSE;
      returnLabelX60Qh_37: ;}}
  NI64 L_0 = (*s_1).len_0;
  {
    NI64 X60Qx_4;
    {
      seq_0_Ilvi9zw_con0ljxz8 sX60Qh_38 = (*s_1);
      {
        if  ((!(sX60Qh_38.data_0 == NIM_NIL))) {
          {
            NI64 X60QxX60Qh_41 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_38.data_0)));
            X60Qx_4 = X60QxX60Qh_41;}}
        else {
          {
            X60Qx_4 = IL64(0);}}
        ;
        returnLabelX60Qh_42: ;}}
    if  ((!(X60Qx_4 < ((NI64)(((NI64)(L_0 * sizeof(X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5))) + sizeof(X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5)))))) {
      goto X60QL_3;}
    ;
    {
      NB8 X60Qx_5;
      {
        {
          NI64 X60QxX60Qh_46;
          {
            seq_0_Ilvi9zw_con0ljxz8 sX60Qh_53 = (*s_1);
            {
              if  ((!(sX60Qh_53.data_0 == NIM_NIL))) {
                {
                  NI64 X60QxX60Qh_56 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_53.data_0)));
                  X60QxX60Qh_46 = X60QxX60Qh_56;}}
              else {
                {
                  X60QxX60Qh_46 = IL64(0);}}
              ;
              returnLabelX60Qh_57: ;}}
          NI64 oldCapX60Qh_47 = ((NI64)_Qlengc_sdiv64(X60QxX60Qh_46, sizeof(X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5)));
          NI64 newCapX60Qh_48 = recalcCap_0_sysvq0asl(oldCapX60Qh_47, IL64(1));
          NI64 memSizeX60Qh_49;
          {
            {
              NI64 X60QconstRefTempX60Qh_60;
              LENGC_OVF_ = __builtin_mul_overflow(newCapX60Qh_48, sizeof(X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5), &X60QconstRefTempX60Qh_60);
              memSizeX60Qh_49 = X60QconstRefTempX60Qh_60;
              if  (LENGC_OVF_) {
                goto XC2QXB4QctX60Qh_62;}
              ;
              XC2QXB4QczX60Qh_61: ;
              if  ((!(((NI64)IL64(4611686018427387903)) < newCapX60Qh_48))) {
                goto XC2QXB4QceX60Qh_63;}
              ;
              XC2QXB4QctX60Qh_62: ;
              {
                memSizeX60Qh_49 = ((NI64)IL64(9223372036854775807));}
              XC2QXB4QceX60Qh_63: ;
              returnLabelX60Qh_64: ;}}
          void* X60QxX60Qh_50 = realloc_1_sysvq0asl(((void*)((void*)(*s_1).data_0)), memSizeX60Qh_49);
          X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5* pX60Qh_51 = ((X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5*)X60QxX60Qh_50);
          if  (pX60Qh_51 == NIM_NIL) {
            oomHandler_0_sysvq0asl(memSizeX60Qh_49);
            X60Qx_5 = NIM_FALSE;}
          else {
            (*s_1).data_0 = pX60Qh_51;
            X60Qx_5 = NIM_TRUE;}
          ;
          returnLabelX60Qh_52: ;}}
      if  (X60Qx_5) {
        goto X60QL_3;}
      ;}
    seqFenceExit_0_sysvq0asl(fenced_0);
    {
      {
        nimStrDestroy((*(&elem_1)).fld_0);
        nimStrDestroy((*(&elem_1)).fld_1);
        returnLabelX60Qh_66: ;}}}
  goto X60QL_2;
  X60QL_3: ;
  {
    (*s_1).data_0[L_0] = elem_1;
    NI64* X60Qdesugar_0 = (&(*s_1).len_0);
    (*X60Qdesugar_0) = ((NI64)((*X60Qdesugar_0) + IL64(1)));
    seqFenceExit_0_sysvq0asl(fenced_0);}
  X60QL_2: ;}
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
