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
typedef struct string_0_sysvq0asl string_0_sysvq0asl;
typedef struct NifSymbol_0_nif0bno621 NifSymbol_0_nif0bno621;
typedef struct LongString_0_sysvq0asl LongString_0_sysvq0asl;
typedef NU8 SkipIntent_0_nifrvbbuv;

#define SkipTag_0_nifrvbbuv ((NU8)IL64(0))
#define SkipParRi_0_nifrvbbuv ((NU8)IL64(1))
#define SkipName_0_nifrvbbuv ((NU8)IL64(2))
#define SkipExport_0_nifrvbbuv ((NU8)IL64(3))
#define SkipPragmas_0_nifrvbbuv ((NU8)IL64(4))
#define SkipType_0_nifrvbbuv ((NU8)IL64(5))
#define SkipExpr_0_nifrvbbuv ((NU8)IL64(6))
#define SkipStmt_0_nifrvbbuv ((NU8)IL64(7))
#define SkipValue_0_nifrvbbuv ((NU8)IL64(8))
#define SkipGenParams_0_nifrvbbuv ((NU8)IL64(9))
#define SkipCond_0_nifrvbbuv ((NU8)IL64(10))
#define SkipBody_0_nifrvbbuv ((NU8)IL64(11))
#define SkipEffects_0_nifrvbbuv ((NU8)IL64(12))
#define SkipResult_0_nifrvbbuv ((NU8)IL64(13))
#define SkipFull_0_nifrvbbuv ((NU8)IL64(14))
typedef NU8 TagClass_0_nifrvbbuv;

#define Anything_0_nifrvbbuv ((NU8)IL64(0))
#define AnyExpr_0_nifrvbbuv ((NU8)IL64(1))
#define AnyStmt_0_nifrvbbuv ((NU8)IL64(2))
#define AnyType_0_nifrvbbuv ((NU8)IL64(3))
typedef struct seq_0_Iotb7mc_alg6wab0a{
  NI64 len_0;
  NI64* data_0;}
seq_0_Iotb7mc_alg6wab0a;
typedef struct seq_0_Ixdx2fh1_alg6wab0a{
  NI64 len_0;
  string_0_sysvq0asl* data_0;}
seq_0_Ixdx2fh1_alg6wab0a;
typedef struct seq_0_Ifpndlw1_linkjwbig{
  NI64 len_0;
  NU32* data_0;}
seq_0_Ifpndlw1_linkjwbig;
typedef struct BiTable_0_I7k2a211_linkjwbig{
  seq_0_Ixdx2fh1_alg6wab0a vals_0;
  seq_0_Ifpndlw1_linkjwbig keys_0;}
BiTable_0_I7k2a211_linkjwbig;
typedef struct seq_0_Itvft0a_nif0bno621{
  NI64 len_0;
  NU32* data_0;}
seq_0_Itvft0a_nif0bno621;
typedef struct BiTable_0_Idqz8a9_nif0bno621{
  seq_0_Ixdx2fh1_alg6wab0a vals_0;
  seq_0_Itvft0a_nif0bno621 keys_0;}
BiTable_0_Idqz8a9_nif0bno621;
typedef struct TagPool_Obj_0_nif0bno621{
  BiTable_0_Idqz8a9_nif0bno621 tags_0;
  NU32 escapeTag_0;}
TagPool_Obj_0_nif0bno621;
typedef struct X60Qt_0_IArefSX54agX50oolX2eX4fbjX2e0X2enif0bno621_nif0bno621{
  NI r_00;
  TagPool_Obj_0_nif0bno621 d_00;}
X60Qt_0_IArefSX54agX50oolX2eX4fbjX2e0X2enif0bno621_nif0bno621;
typedef struct seq_0_Ipuk62e_nif0bno621{
  NI64 len_0;
  NifSymbol_0_nif0bno621* data_0;}
seq_0_Ipuk62e_nif0bno621;
typedef struct seq_0_Iabkicg1_nif0bno621{
  NI64 len_0;
  NU32* data_0;}
seq_0_Iabkicg1_nif0bno621;
typedef struct BiTable_0_Is9z0wc_nif0bno621{
  seq_0_Ipuk62e_nif0bno621 vals_0;
  seq_0_Iabkicg1_nif0bno621 keys_0;}
BiTable_0_Is9z0wc_nif0bno621;
typedef struct seq_0_If70loa_nif0bno621{
  NI64 len_0;
  NU32* data_0;}
seq_0_If70loa_nif0bno621;
typedef struct BiTable_0_Ieutpr21_nif0bno621{
  seq_0_Ixdx2fh1_alg6wab0a vals_0;
  seq_0_If70loa_nif0bno621 keys_0;}
BiTable_0_Ieutpr21_nif0bno621;
typedef struct Pool_Obj_0_nif0bno621{
  BiTable_0_I7k2a211_linkjwbig strings_0;
  BiTable_0_Is9z0wc_nif0bno621 symbols_0;
  BiTable_0_Ieutpr21_nif0bno621 filenames_0;}
Pool_Obj_0_nif0bno621;
typedef struct X60Qt_0_IArefSX50oolX2eX4fbjX2e0X2enif0bno621_linkjwbig{
  NI r_00;
  Pool_Obj_0_nif0bno621 d_00;}
X60Qt_0_IArefSX50oolX2eX4fbjX2e0X2enif0bno621_linkjwbig;
typedef struct LongString_0_sysvq0asl{
  NI64 fullLen_0;
  NI64 rc_0;
  NI64 capImpl_0;
  NC8 data_0[];}
LongString_0_sysvq0asl;
typedef NU16 TagEnum_0_tagfbdtya1;

#define InvalidTagId_0_tagfbdtya1 ((NU16)IL64(0))
#define ErrTagId_0_tagfbdtya1 ((NU16)IL64(1))
#define SufTagId_0_tagfbdtya1 ((NU16)IL64(2))
#define AtTagId_0_tagfbdtya1 ((NU16)IL64(3))
#define DerefTagId_0_tagfbdtya1 ((NU16)IL64(4))
#define DotTagId_0_tagfbdtya1 ((NU16)IL64(5))
#define PatTagId_0_tagfbdtya1 ((NU16)IL64(6))
#define ParTagId_0_tagfbdtya1 ((NU16)IL64(7))
#define AddrTagId_0_tagfbdtya1 ((NU16)IL64(8))
#define NilTagId_0_tagfbdtya1 ((NU16)IL64(9))
#define NotnilTagId_0_tagfbdtya1 ((NU16)IL64(10))
#define UncheckedTagId_0_tagfbdtya1 ((NU16)IL64(11))
#define InfTagId_0_tagfbdtya1 ((NU16)IL64(12))
#define NeginfTagId_0_tagfbdtya1 ((NU16)IL64(13))
#define NanTagId_0_tagfbdtya1 ((NU16)IL64(14))
#define FalseTagId_0_tagfbdtya1 ((NU16)IL64(15))
#define TrueTagId_0_tagfbdtya1 ((NU16)IL64(16))
#define AndTagId_0_tagfbdtya1 ((NU16)IL64(17))
#define OrTagId_0_tagfbdtya1 ((NU16)IL64(18))
#define XorTagId_0_tagfbdtya1 ((NU16)IL64(19))
#define NotTagId_0_tagfbdtya1 ((NU16)IL64(20))
#define NegTagId_0_tagfbdtya1 ((NU16)IL64(21))
#define SizeofTagId_0_tagfbdtya1 ((NU16)IL64(22))
#define AlignofTagId_0_tagfbdtya1 ((NU16)IL64(23))
#define OffsetofTagId_0_tagfbdtya1 ((NU16)IL64(24))
#define OconstrTagId_0_tagfbdtya1 ((NU16)IL64(25))
#define AconstrTagId_0_tagfbdtya1 ((NU16)IL64(26))
#define BracketTagId_0_tagfbdtya1 ((NU16)IL64(27))
#define CurlyTagId_0_tagfbdtya1 ((NU16)IL64(28))
#define CurlyatTagId_0_tagfbdtya1 ((NU16)IL64(29))
#define KvTagId_0_tagfbdtya1 ((NU16)IL64(30))
#define VvTagId_0_tagfbdtya1 ((NU16)IL64(31))
#define OvfTagId_0_tagfbdtya1 ((NU16)IL64(32))
#define AddTagId_0_tagfbdtya1 ((NU16)IL64(33))
#define SubTagId_0_tagfbdtya1 ((NU16)IL64(34))
#define MulTagId_0_tagfbdtya1 ((NU16)IL64(35))
#define DivTagId_0_tagfbdtya1 ((NU16)IL64(36))
#define ModTagId_0_tagfbdtya1 ((NU16)IL64(37))
#define ShrTagId_0_tagfbdtya1 ((NU16)IL64(38))
#define ShlTagId_0_tagfbdtya1 ((NU16)IL64(39))
#define BitandTagId_0_tagfbdtya1 ((NU16)IL64(40))
#define BitorTagId_0_tagfbdtya1 ((NU16)IL64(41))
#define BitxorTagId_0_tagfbdtya1 ((NU16)IL64(42))
#define BitnotTagId_0_tagfbdtya1 ((NU16)IL64(43))
#define EqTagId_0_tagfbdtya1 ((NU16)IL64(44))
#define NeqTagId_0_tagfbdtya1 ((NU16)IL64(45))
#define LeTagId_0_tagfbdtya1 ((NU16)IL64(46))
#define LtTagId_0_tagfbdtya1 ((NU16)IL64(47))
#define CastTagId_0_tagfbdtya1 ((NU16)IL64(48))
#define ConvTagId_0_tagfbdtya1 ((NU16)IL64(49))
#define CallTagId_0_tagfbdtya1 ((NU16)IL64(50))
#define CmdTagId_0_tagfbdtya1 ((NU16)IL64(51))
#define RangeTagId_0_tagfbdtya1 ((NU16)IL64(52))
#define RangesTagId_0_tagfbdtya1 ((NU16)IL64(53))
#define GvarTagId_0_tagfbdtya1 ((NU16)IL64(54))
#define TvarTagId_0_tagfbdtya1 ((NU16)IL64(55))
#define VarTagId_0_tagfbdtya1 ((NU16)IL64(56))
#define ParamTagId_0_tagfbdtya1 ((NU16)IL64(57))
#define ConstTagId_0_tagfbdtya1 ((NU16)IL64(58))
#define ResultTagId_0_tagfbdtya1 ((NU16)IL64(59))
#define GletTagId_0_tagfbdtya1 ((NU16)IL64(60))
#define TletTagId_0_tagfbdtya1 ((NU16)IL64(61))
#define LetTagId_0_tagfbdtya1 ((NU16)IL64(62))
#define CursorTagId_0_tagfbdtya1 ((NU16)IL64(63))
#define PatternvarTagId_0_tagfbdtya1 ((NU16)IL64(64))
#define TypevarTagId_0_tagfbdtya1 ((NU16)IL64(65))
#define StaticTypevarTagId_0_tagfbdtya1 ((NU16)IL64(66))
#define StaticParamTagId_0_tagfbdtya1 ((NU16)IL64(67))
#define EfldTagId_0_tagfbdtya1 ((NU16)IL64(68))
#define FldTagId_0_tagfbdtya1 ((NU16)IL64(69))
#define GfldTagId_0_tagfbdtya1 ((NU16)IL64(70))
#define ProcTagId_0_tagfbdtya1 ((NU16)IL64(71))
#define FuncTagId_0_tagfbdtya1 ((NU16)IL64(72))
#define IteratorTagId_0_tagfbdtya1 ((NU16)IL64(73))
#define ConverterTagId_0_tagfbdtya1 ((NU16)IL64(74))
#define MethodTagId_0_tagfbdtya1 ((NU16)IL64(75))
#define MacroTagId_0_tagfbdtya1 ((NU16)IL64(76))
#define TemplateTagId_0_tagfbdtya1 ((NU16)IL64(77))
#define TypeTagId_0_tagfbdtya1 ((NU16)IL64(78))
#define BlockTagId_0_tagfbdtya1 ((NU16)IL64(79))
#define ModuleTagId_0_tagfbdtya1 ((NU16)IL64(80))
#define CchoiceTagId_0_tagfbdtya1 ((NU16)IL64(81))
#define OchoiceTagId_0_tagfbdtya1 ((NU16)IL64(82))
#define EmitTagId_0_tagfbdtya1 ((NU16)IL64(83))
#define AsgnTagId_0_tagfbdtya1 ((NU16)IL64(84))
#define KeepovfTagId_0_tagfbdtya1 ((NU16)IL64(85))
#define ScopeTagId_0_tagfbdtya1 ((NU16)IL64(86))
#define IfTagId_0_tagfbdtya1 ((NU16)IL64(87))
#define WhenTagId_0_tagfbdtya1 ((NU16)IL64(88))
#define ElifTagId_0_tagfbdtya1 ((NU16)IL64(89))
#define ElseTagId_0_tagfbdtya1 ((NU16)IL64(90))
#define TypevarsTagId_0_tagfbdtya1 ((NU16)IL64(91))
#define BreakTagId_0_tagfbdtya1 ((NU16)IL64(92))
#define ContinueTagId_0_tagfbdtya1 ((NU16)IL64(93))
#define ForTagId_0_tagfbdtya1 ((NU16)IL64(94))
#define WhileTagId_0_tagfbdtya1 ((NU16)IL64(95))
#define CoroforTagId_0_tagfbdtya1 ((NU16)IL64(96))
#define CaseTagId_0_tagfbdtya1 ((NU16)IL64(97))
#define OfTagId_0_tagfbdtya1 ((NU16)IL64(98))
#define LabTagId_0_tagfbdtya1 ((NU16)IL64(99))
#define JmpTagId_0_tagfbdtya1 ((NU16)IL64(100))
#define RetTagId_0_tagfbdtya1 ((NU16)IL64(101))
#define YldTagId_0_tagfbdtya1 ((NU16)IL64(102))
#define StmtsTagId_0_tagfbdtya1 ((NU16)IL64(103))
#define ParamsTagId_0_tagfbdtya1 ((NU16)IL64(104))
#define UnionTagId_0_tagfbdtya1 ((NU16)IL64(105))
#define ObjectTagId_0_tagfbdtya1 ((NU16)IL64(106))
#define EnumTagId_0_tagfbdtya1 ((NU16)IL64(107))
#define ProctypeTagId_0_tagfbdtya1 ((NU16)IL64(108))
#define AtomicTagId_0_tagfbdtya1 ((NU16)IL64(109))
#define RoTagId_0_tagfbdtya1 ((NU16)IL64(110))
#define RestrictTagId_0_tagfbdtya1 ((NU16)IL64(111))
#define CpprefTagId_0_tagfbdtya1 ((NU16)IL64(112))
#define ITagId_0_tagfbdtya1 ((NU16)IL64(113))
#define UTagId_0_tagfbdtya1 ((NU16)IL64(114))
#define FTagId_0_tagfbdtya1 ((NU16)IL64(115))
#define CTagId_0_tagfbdtya1 ((NU16)IL64(116))
#define BoolTagId_0_tagfbdtya1 ((NU16)IL64(117))
#define VoidTagId_0_tagfbdtya1 ((NU16)IL64(118))
#define PtrTagId_0_tagfbdtya1 ((NU16)IL64(119))
#define ArrayTagId_0_tagfbdtya1 ((NU16)IL64(120))
#define FlexarrayTagId_0_tagfbdtya1 ((NU16)IL64(121))
#define AptrTagId_0_tagfbdtya1 ((NU16)IL64(122))
#define CdeclTagId_0_tagfbdtya1 ((NU16)IL64(123))
#define StdcallTagId_0_tagfbdtya1 ((NU16)IL64(124))
#define SafecallTagId_0_tagfbdtya1 ((NU16)IL64(125))
#define SyscallTagId_0_tagfbdtya1 ((NU16)IL64(126))
#define FastcallTagId_0_tagfbdtya1 ((NU16)IL64(127))
#define ThiscallTagId_0_tagfbdtya1 ((NU16)IL64(128))
#define NoconvTagId_0_tagfbdtya1 ((NU16)IL64(129))
#define MemberTagId_0_tagfbdtya1 ((NU16)IL64(130))
#define NimcallTagId_0_tagfbdtya1 ((NU16)IL64(131))
#define InlineTagId_0_tagfbdtya1 ((NU16)IL64(132))
#define NoinlineTagId_0_tagfbdtya1 ((NU16)IL64(133))
#define ClosureTagId_0_tagfbdtya1 ((NU16)IL64(134))
#define AttrTagId_0_tagfbdtya1 ((NU16)IL64(135))
#define SmryTagId_0_tagfbdtya1 ((NU16)IL64(136))
#define VarargsTagId_0_tagfbdtya1 ((NU16)IL64(137))
#define WasTagId_0_tagfbdtya1 ((NU16)IL64(138))
#define SelectanyTagId_0_tagfbdtya1 ((NU16)IL64(139))
#define PragmasTagId_0_tagfbdtya1 ((NU16)IL64(140))
#define PragmaxTagId_0_tagfbdtya1 ((NU16)IL64(141))
#define AlignTagId_0_tagfbdtya1 ((NU16)IL64(142))
#define BitsTagId_0_tagfbdtya1 ((NU16)IL64(143))
#define VectorTagId_0_tagfbdtya1 ((NU16)IL64(144))
#define NodeclTagId_0_tagfbdtya1 ((NU16)IL64(145))
#define InclTagId_0_tagfbdtya1 ((NU16)IL64(146))
#define ExclTagId_0_tagfbdtya1 ((NU16)IL64(147))
#define IncTagId_0_tagfbdtya1 ((NU16)IL64(148))
#define DecTagId_0_tagfbdtya1 ((NU16)IL64(149))
#define IncludeTagId_0_tagfbdtya1 ((NU16)IL64(150))
#define ImportTagId_0_tagfbdtya1 ((NU16)IL64(151))
#define ImportasTagId_0_tagfbdtya1 ((NU16)IL64(152))
#define FromimportTagId_0_tagfbdtya1 ((NU16)IL64(153))
#define ImportexceptTagId_0_tagfbdtya1 ((NU16)IL64(154))
#define ExportTagId_0_tagfbdtya1 ((NU16)IL64(155))
#define FromexportTagId_0_tagfbdtya1 ((NU16)IL64(156))
#define ExportexceptTagId_0_tagfbdtya1 ((NU16)IL64(157))
#define CommentTagId_0_tagfbdtya1 ((NU16)IL64(158))
#define DiscardTagId_0_tagfbdtya1 ((NU16)IL64(159))
#define TryTagId_0_tagfbdtya1 ((NU16)IL64(160))
#define RaiseTagId_0_tagfbdtya1 ((NU16)IL64(161))
#define OnerrTagId_0_tagfbdtya1 ((NU16)IL64(162))
#define RaisesTagId_0_tagfbdtya1 ((NU16)IL64(163))
#define ErrsTagId_0_tagfbdtya1 ((NU16)IL64(164))
#define StaticTagId_0_tagfbdtya1 ((NU16)IL64(165))
#define IteTagId_0_tagfbdtya1 ((NU16)IL64(166))
#define LoopTagId_0_tagfbdtya1 ((NU16)IL64(167))
#define VTagId_0_tagfbdtya1 ((NU16)IL64(168))
#define EtupatTagId_0_tagfbdtya1 ((NU16)IL64(169))
#define UnknownTagId_0_tagfbdtya1 ((NU16)IL64(170))
#define JtrueTagId_0_tagfbdtya1 ((NU16)IL64(171))
#define MflagTagId_0_tagfbdtya1 ((NU16)IL64(172))
#define VflagTagId_0_tagfbdtya1 ((NU16)IL64(173))
#define EitherTagId_0_tagfbdtya1 ((NU16)IL64(174))
#define JoinTagId_0_tagfbdtya1 ((NU16)IL64(175))
#define GraphTagId_0_tagfbdtya1 ((NU16)IL64(176))
#define ForbindTagId_0_tagfbdtya1 ((NU16)IL64(177))
#define KillTagId_0_tagfbdtya1 ((NU16)IL64(178))
#define UnpackflatTagId_0_tagfbdtya1 ((NU16)IL64(179))
#define UnpacktupTagId_0_tagfbdtya1 ((NU16)IL64(180))
#define CallargsTagId_0_tagfbdtya1 ((NU16)IL64(181))
#define ForcallTagId_0_tagfbdtya1 ((NU16)IL64(182))
#define UnpackdeclTagId_0_tagfbdtya1 ((NU16)IL64(183))
#define ExceptTagId_0_tagfbdtya1 ((NU16)IL64(184))
#define FinTagId_0_tagfbdtya1 ((NU16)IL64(185))
#define TupleTagId_0_tagfbdtya1 ((NU16)IL64(186))
#define ClosureTupleTagId_0_tagfbdtya1 ((NU16)IL64(187))
#define OnumTagId_0_tagfbdtya1 ((NU16)IL64(188))
#define AnumTagId_0_tagfbdtya1 ((NU16)IL64(189))
#define RefTagId_0_tagfbdtya1 ((NU16)IL64(190))
#define MutTagId_0_tagfbdtya1 ((NU16)IL64(191))
#define OutTagId_0_tagfbdtya1 ((NU16)IL64(192))
#define LentTagId_0_tagfbdtya1 ((NU16)IL64(193))
#define SinkTagId_0_tagfbdtya1 ((NU16)IL64(194))
#define OwnedTagId_0_tagfbdtya1 ((NU16)IL64(195))
#define NiltTagId_0_tagfbdtya1 ((NU16)IL64(196))
#define ConceptTagId_0_tagfbdtya1 ((NU16)IL64(197))
#define DistinctTagId_0_tagfbdtya1 ((NU16)IL64(198))
#define ItertypeTagId_0_tagfbdtya1 ((NU16)IL64(199))
#define RangetypeTagId_0_tagfbdtya1 ((NU16)IL64(200))
#define UarrayTagId_0_tagfbdtya1 ((NU16)IL64(201))
#define SetTagId_0_tagfbdtya1 ((NU16)IL64(202))
#define AutoTagId_0_tagfbdtya1 ((NU16)IL64(203))
#define SymkindTagId_0_tagfbdtya1 ((NU16)IL64(204))
#define TypekindTagId_0_tagfbdtya1 ((NU16)IL64(205))
#define TypedescTagId_0_tagfbdtya1 ((NU16)IL64(206))
#define UntypedTagId_0_tagfbdtya1 ((NU16)IL64(207))
#define TypedTagId_0_tagfbdtya1 ((NU16)IL64(208))
#define CstringTagId_0_tagfbdtya1 ((NU16)IL64(209))
#define PointerTagId_0_tagfbdtya1 ((NU16)IL64(210))
#define OrdinalTagId_0_tagfbdtya1 ((NU16)IL64(211))
#define MagicTagId_0_tagfbdtya1 ((NU16)IL64(212))
#define ImportcTagId_0_tagfbdtya1 ((NU16)IL64(213))
#define ImportcppTagId_0_tagfbdtya1 ((NU16)IL64(214))
#define DynlibTagId_0_tagfbdtya1 ((NU16)IL64(215))
#define ExportcTagId_0_tagfbdtya1 ((NU16)IL64(216))
#define HeaderTagId_0_tagfbdtya1 ((NU16)IL64(217))
#define ThreadvarTagId_0_tagfbdtya1 ((NU16)IL64(218))
#define GlobalTagId_0_tagfbdtya1 ((NU16)IL64(219))
#define DiscardableTagId_0_tagfbdtya1 ((NU16)IL64(220))
#define NoreturnTagId_0_tagfbdtya1 ((NU16)IL64(221))
#define BorrowTagId_0_tagfbdtya1 ((NU16)IL64(222))
#define NoSideEffectTagId_0_tagfbdtya1 ((NU16)IL64(223))
#define NodestroyTagId_0_tagfbdtya1 ((NU16)IL64(224))
#define LiftedTagId_0_tagfbdtya1 ((NU16)IL64(225))
#define PluginTagId_0_tagfbdtya1 ((NU16)IL64(226))
#define BycopyTagId_0_tagfbdtya1 ((NU16)IL64(227))
#define ByrefTagId_0_tagfbdtya1 ((NU16)IL64(228))
#define NoinitTagId_0_tagfbdtya1 ((NU16)IL64(229))
#define RequiresTagId_0_tagfbdtya1 ((NU16)IL64(230))
#define EnsuresTagId_0_tagfbdtya1 ((NU16)IL64(231))
#define AssumeTagId_0_tagfbdtya1 ((NU16)IL64(232))
#define AssertTagId_0_tagfbdtya1 ((NU16)IL64(233))
#define InvariantTagId_0_tagfbdtya1 ((NU16)IL64(234))
#define BuildTagId_0_tagfbdtya1 ((NU16)IL64(235))
#define FeatureTagId_0_tagfbdtya1 ((NU16)IL64(236))
#define StringTagId_0_tagfbdtya1 ((NU16)IL64(237))
#define ViewTagId_0_tagfbdtya1 ((NU16)IL64(238))
#define EstablishesBorrowTagId_0_tagfbdtya1 ((NU16)IL64(239))
#define ReadonlyViewTagId_0_tagfbdtya1 ((NU16)IL64(240))
#define IncompleteStructTagId_0_tagfbdtya1 ((NU16)IL64(241))
#define QQuotedTagId_0_tagfbdtya1 ((NU16)IL64(242))
#define HderefTagId_0_tagfbdtya1 ((NU16)IL64(243))
#define DdotTagId_0_tagfbdtya1 ((NU16)IL64(244))
#define HaddrTagId_0_tagfbdtya1 ((NU16)IL64(245))
#define NewrefTagId_0_tagfbdtya1 ((NU16)IL64(246))
#define NewobjTagId_0_tagfbdtya1 ((NU16)IL64(247))
#define TupTagId_0_tagfbdtya1 ((NU16)IL64(248))
#define TupconstrTagId_0_tagfbdtya1 ((NU16)IL64(249))
#define SetconstrTagId_0_tagfbdtya1 ((NU16)IL64(250))
#define TabconstrTagId_0_tagfbdtya1 ((NU16)IL64(251))
#define AshrTagId_0_tagfbdtya1 ((NU16)IL64(252))
#define BaseobjTagId_0_tagfbdtya1 ((NU16)IL64(253))
#define HconvTagId_0_tagfbdtya1 ((NU16)IL64(254))
#define DconvTagId_0_tagfbdtya1 ((NU16)IL64(255))
#define CallstrlitTagId_0_tagfbdtya1 ((NU16)IL64(256))
#define InfixTagId_0_tagfbdtya1 ((NU16)IL64(257))
#define PrefixTagId_0_tagfbdtya1 ((NU16)IL64(258))
#define HcallTagId_0_tagfbdtya1 ((NU16)IL64(259))
#define CompilesTagId_0_tagfbdtya1 ((NU16)IL64(260))
#define DeclaredTagId_0_tagfbdtya1 ((NU16)IL64(261))
#define DefinedTagId_0_tagfbdtya1 ((NU16)IL64(262))
#define AstToStrTagId_0_tagfbdtya1 ((NU16)IL64(263))
#define BindSymTagId_0_tagfbdtya1 ((NU16)IL64(264))
#define BindSymNameTagId_0_tagfbdtya1 ((NU16)IL64(265))
#define InstanceofTagId_0_tagfbdtya1 ((NU16)IL64(266))
#define ProccallTagId_0_tagfbdtya1 ((NU16)IL64(267))
#define HighTagId_0_tagfbdtya1 ((NU16)IL64(268))
#define LowTagId_0_tagfbdtya1 ((NU16)IL64(269))
#define TypeofTagId_0_tagfbdtya1 ((NU16)IL64(270))
#define UnpackTagId_0_tagfbdtya1 ((NU16)IL64(271))
#define FieldsTagId_0_tagfbdtya1 ((NU16)IL64(272))
#define FieldpairsTagId_0_tagfbdtya1 ((NU16)IL64(273))
#define EnumtostrTagId_0_tagfbdtya1 ((NU16)IL64(274))
#define IsmainmoduleTagId_0_tagfbdtya1 ((NU16)IL64(275))
#define InstantiationinfoTagId_0_tagfbdtya1 ((NU16)IL64(276))
#define DefaultobjTagId_0_tagfbdtya1 ((NU16)IL64(277))
#define DefaulttupTagId_0_tagfbdtya1 ((NU16)IL64(278))
#define DefaultdistinctTagId_0_tagfbdtya1 ((NU16)IL64(279))
#define DelayTagId_0_tagfbdtya1 ((NU16)IL64(280))
#define Delay0TagId_0_tagfbdtya1 ((NU16)IL64(281))
#define SuspendTagId_0_tagfbdtya1 ((NU16)IL64(282))
#define ExprTagId_0_tagfbdtya1 ((NU16)IL64(283))
#define DoTagId_0_tagfbdtya1 ((NU16)IL64(284))
#define ArratTagId_0_tagfbdtya1 ((NU16)IL64(285))
#define TupatTagId_0_tagfbdtya1 ((NU16)IL64(286))
#define PlussetTagId_0_tagfbdtya1 ((NU16)IL64(287))
#define MinussetTagId_0_tagfbdtya1 ((NU16)IL64(288))
#define MulsetTagId_0_tagfbdtya1 ((NU16)IL64(289))
#define XorsetTagId_0_tagfbdtya1 ((NU16)IL64(290))
#define EqsetTagId_0_tagfbdtya1 ((NU16)IL64(291))
#define LesetTagId_0_tagfbdtya1 ((NU16)IL64(292))
#define LtsetTagId_0_tagfbdtya1 ((NU16)IL64(293))
#define InsetTagId_0_tagfbdtya1 ((NU16)IL64(294))
#define CardTagId_0_tagfbdtya1 ((NU16)IL64(295))
#define SuccTagId_0_tagfbdtya1 ((NU16)IL64(296))
#define PredTagId_0_tagfbdtya1 ((NU16)IL64(297))
#define EmoveTagId_0_tagfbdtya1 ((NU16)IL64(298))
#define DestroyTagId_0_tagfbdtya1 ((NU16)IL64(299))
#define DupTagId_0_tagfbdtya1 ((NU16)IL64(300))
#define CopyTagId_0_tagfbdtya1 ((NU16)IL64(301))
#define WasmovedTagId_0_tagfbdtya1 ((NU16)IL64(302))
#define SinkhTagId_0_tagfbdtya1 ((NU16)IL64(303))
#define TraceTagId_0_tagfbdtya1 ((NU16)IL64(304))
#define ErrvTagId_0_tagfbdtya1 ((NU16)IL64(305))
#define StaticstmtTagId_0_tagfbdtya1 ((NU16)IL64(306))
#define BindTagId_0_tagfbdtya1 ((NU16)IL64(307))
#define MixinTagId_0_tagfbdtya1 ((NU16)IL64(308))
#define UsingTagId_0_tagfbdtya1 ((NU16)IL64(309))
#define AsmTagId_0_tagfbdtya1 ((NU16)IL64(310))
#define DeferTagId_0_tagfbdtya1 ((NU16)IL64(311))
#define IndexTagId_0_tagfbdtya1 ((NU16)IL64(312))
#define InjectTagId_0_tagfbdtya1 ((NU16)IL64(313))
#define GensymTagId_0_tagfbdtya1 ((NU16)IL64(314))
#define DirtyTagId_0_tagfbdtya1 ((NU16)IL64(315))
#define ErrorTagId_0_tagfbdtya1 ((NU16)IL64(316))
#define ReportTagId_0_tagfbdtya1 ((NU16)IL64(317))
#define TagsTagId_0_tagfbdtya1 ((NU16)IL64(318))
#define DeprecatedTagId_0_tagfbdtya1 ((NU16)IL64(319))
#define SideEffectTagId_0_tagfbdtya1 ((NU16)IL64(320))
#define KeepOverflowFlagTagId_0_tagfbdtya1 ((NU16)IL64(321))
#define SemanticsTagId_0_tagfbdtya1 ((NU16)IL64(322))
#define InheritableTagId_0_tagfbdtya1 ((NU16)IL64(323))
#define BaseTagId_0_tagfbdtya1 ((NU16)IL64(324))
#define PureTagId_0_tagfbdtya1 ((NU16)IL64(325))
#define FinalTagId_0_tagfbdtya1 ((NU16)IL64(326))
#define AcyclicTagId_0_tagfbdtya1 ((NU16)IL64(327))
#define PragmaTagId_0_tagfbdtya1 ((NU16)IL64(328))
#define InternalTypeNameTagId_0_tagfbdtya1 ((NU16)IL64(329))
#define InternalFieldPairsTagId_0_tagfbdtya1 ((NU16)IL64(330))
#define FailedTagId_0_tagfbdtya1 ((NU16)IL64(331))
#define IsTagId_0_tagfbdtya1 ((NU16)IL64(332))
#define EnvpTagId_0_tagfbdtya1 ((NU16)IL64(333))
#define PackedTagId_0_tagfbdtya1 ((NU16)IL64(334))
#define PassiveTagId_0_tagfbdtya1 ((NU16)IL64(335))
#define PushTagId_0_tagfbdtya1 ((NU16)IL64(336))
#define CallConvTagId_0_tagfbdtya1 ((NU16)IL64(337))
#define PopTagId_0_tagfbdtya1 ((NU16)IL64(338))
#define PassLTagId_0_tagfbdtya1 ((NU16)IL64(339))
#define PassCTagId_0_tagfbdtya1 ((NU16)IL64(340))
#define MethodsTagId_0_tagfbdtya1 ((NU16)IL64(341))
#define SizeTagId_0_tagfbdtya1 ((NU16)IL64(342))
#define UncheckedAccessTagId_0_tagfbdtya1 ((NU16)IL64(343))
#define UncheckedAssignTagId_0_tagfbdtya1 ((NU16)IL64(344))
#define ProfilerTagId_0_tagfbdtya1 ((NU16)IL64(345))
#define StacktraceTagId_0_tagfbdtya1 ((NU16)IL64(346))
#define GcsafeTagId_0_tagfbdtya1 ((NU16)IL64(347))
#define UsedTagId_0_tagfbdtya1 ((NU16)IL64(348))
#define CompileTagId_0_tagfbdtya1 ((NU16)IL64(349))
#define BundleTagId_0_tagfbdtya1 ((NU16)IL64(350))
#define ToClosureTagId_0_tagfbdtya1 ((NU16)IL64(351))
#define SyncTagId_0_tagfbdtya1 ((NU16)IL64(352))
#define AssumeSyncTagId_0_tagfbdtya1 ((NU16)IL64(353))
#define InstructionTagId_0_tagfbdtya1 ((NU16)IL64(354))
#define IntrinsicTagId_0_tagfbdtya1 ((NU16)IL64(355))
#define InstrTagId_0_tagfbdtya1 ((NU16)IL64(356))
#define RegisterTagId_0_tagfbdtya1 ((NU16)IL64(357))
#define StackTagId_0_tagfbdtya1 ((NU16)IL64(358))
#define AssemblerTagId_0_tagfbdtya1 ((NU16)IL64(359))
#define DeferexpansionTagId_0_tagfbdtya1 ((NU16)IL64(360))
#define NeedtypesTagId_0_tagfbdtya1 ((NU16)IL64(361))
#define AlwaysInlineTagId_0_tagfbdtya1 ((NU16)IL64(362))
#define NakedTagId_0_tagfbdtya1 ((NU16)IL64(363))
#define InterruptTagId_0_tagfbdtya1 ((NU16)IL64(364))
#define ConstrefTagId_0_tagfbdtya1 ((NU16)IL64(365))
#define DependencyTagId_0_tagfbdtya1 ((NU16)IL64(366))
#define PluginCallTagId_0_tagfbdtya1 ((NU16)IL64(367))
#define ImportjsTagId_0_tagfbdtya1 ((NU16)IL64(368))
#define LinkTagId_0_tagfbdtya1 ((NU16)IL64(369))
#define IntdefineTagId_0_tagfbdtya1 ((NU16)IL64(370))
#define BooldefineTagId_0_tagfbdtya1 ((NU16)IL64(371))
#define StrdefineTagId_0_tagfbdtya1 ((NU16)IL64(372))
#define EnableTraceTagId_0_tagfbdtya1 ((NU16)IL64(373))
#define LinearObligationTagId_0_tagfbdtya1 ((NU16)IL64(374))
#define CanFormCyclesTagId_0_tagfbdtya1 ((NU16)IL64(375))
#define AlwaysTagId_0_tagfbdtya1 ((NU16)IL64(376))
#define SupportsCopyMemTagId_0_tagfbdtya1 ((NU16)IL64(377))
#define OptionkeyTagId_0_tagfbdtya1 ((NU16)IL64(378))
#define HasViewTagId_0_tagfbdtya1 ((NU16)IL64(379))
typedef struct string_0_sysvq0asl{
  NU64 bytes_0;
  LongString_0_sysvq0asl* more_0;}
string_0_sysvq0asl;
typedef struct X60Qt_0_IAtupleSstringX2e0X2esysvq0aslAiS64_tagfbdtya1{
  string_0_sysvq0asl fld_0;
  NI64 fld_1;}
X60Qt_0_IAtupleSstringX2e0X2esysvq0aslAiS64_tagfbdtya1;
typedef struct X60Qt_0_IAarrayAtupleSstringX2e0X2esysvq0aslAiS64ZZS380_tagfbdtya1{
  X60Qt_0_IAtupleSstringX2e0X2esysvq0aslAiS64_tagfbdtya1 a[IL64(380)];}
X60Qt_0_IAarrayAtupleSstringX2e0X2esysvq0aslAiS64ZZS380_tagfbdtya1;
typedef struct NifSymbol_0_nif0bno621{
  NU32 name_0;
  NI32 disamb_0;
  NU32 dedup_0;
  NU32 module_0;}
NifSymbol_0_nif0bno621;
extern X60Qt_0_IArefSX54agX50oolX2eX4fbjX2e0X2enif0bno621_nif0bno621* newTagPool_0_nif0bno621(void);
extern NU32 registerTag_0_nif0bno621(X60Qt_0_IArefSX54agX50oolX2eX4fbjX2e0X2enif0bno621_nif0bno621* tp_0, string_0_sysvq0asl tag_0);
extern X60Qt_0_IAarrayAtupleSstringX2e0X2esysvq0aslAiS64ZZS380_tagfbdtya1 const TagData_0_tagfbdtya1;
extern string_0_sysvq0asl ampQ_3_sysvq0asl(string_0_sysvq0asl a_72, string_0_sysvq0asl b_22);
extern N_NOINLINE void __attribute__((noreturn)) failedAssertImpl_0_assy765wm(string_0_sysvq0asl msg_1);
extern void nimStrDestroy(string_0_sysvq0asl s_49);
extern N_NOINLINE void X60Qini_0_sysvq0asl(void);
extern N_NOINLINE void X60Qini_0_syn1lfpjv(void);
extern N_NOINLINE void X60Qini_0_vfsc9jn7(void);
extern X60Qt_0_IArefSX50oolX2eX4fbjX2e0X2enif0bno621_linkjwbig* newPool_0_nif0bno621(void);
LongString_0_sysvq0asl const strlit_0_I724983464679404054_nifrvbbuv = {
  .fullLen_0 = IL64(26), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "tag pool misalignment for "}
;
X60Qt_0_IArefSX54agX50oolX2eX4fbjX2e0X2enif0bno621_nif0bno621* globalTags_0_nifrvbbuv;
X60Qt_0_IArefSX50oolX2eX4fbjX2e0X2enif0bno621_linkjwbig* pool_0_nifrvbbuv;
NB8 X60QiniGuard_0_nifrvbbuv;
X60Qt_0_IArefSX54agX50oolX2eX4fbjX2e0X2enif0bno621_nif0bno621* createMasterTagPool_0_nifrvbbuv(void){
  X60Qt_0_IArefSX54agX50oolX2eX4fbjX2e0X2enif0bno621_nif0bno621* result_0;
  {
    {
      (*(&result_0)) = NIM_NIL;
      returnLabelX60Qh_2: ;}}
  result_0 = newTagPool_0_nif0bno621();
  {
    TagEnum_0_tagfbdtya1 X60Qii_0 = IL64(0);
    if  (X60Qii_0 <= IL64(379)) {
      while  (NIM_TRUE) {
        {
          {
            if  ((!(X60Qii_0 == IL64(0)))) {
              {
                NU32 X60Qii_2 = registerTag_0_nif0bno621(result_0, TagData_0_tagfbdtya1.a[((NI)X60Qii_0)].fld_0);
                if  ((!(X60Qii_2 == ((NU32)X60Qii_0)))) {
                  {
                    string_0_sysvq0asl X60Qii_3 = ampQ_3_sysvq0asl((string_0_sysvq0asl){
                      .bytes_0 = 8029759945100588286ull, .more_0 = (&strlit_0_I724983464679404054_nifrvbbuv)}
                    , TagData_0_tagfbdtya1.a[((NI)X60Qii_0)].fld_0);
                    failedAssertImpl_0_assy765wm(X60Qii_3);
                    nimStrDestroy(X60Qii_3);}}
                ;}}
            ;}
          X60Qii_0 = ((TagEnum_0_tagfbdtya1)(X60Qii_0 + ((TagEnum_0_tagfbdtya1)IL64(1))));}
        if (!(X60Qii_0 <= IL64(379))) break;}}
    ;
    X60Qii_1: ;}
  XC2QXB4Qlx_1: ;
  return result_0;}
N_NOINLINE void X60Qini_0_nifrvbbuv(void){
  if (X60QiniGuard_0_nifrvbbuv){
    return;}
  X60QiniGuard_0_nifrvbbuv = NIM_TRUE;
  X60Qini_0_sysvq0asl();
  X60Qini_0_syn1lfpjv();
  X60Qini_0_vfsc9jn7();
  globalTags_0_nifrvbbuv = createMasterTagPool_0_nifrvbbuv();
  pool_0_nifrvbbuv = newPool_0_nif0bno621();}
