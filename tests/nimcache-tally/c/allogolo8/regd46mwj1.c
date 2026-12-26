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
typedef struct X60Qt_0_IArefSX52egexX4eodeX2eX4fbjX2e0X2eregd46mwj1_regd46mwj1 X60Qt_0_IArefSX52egexX4eodeX2eX4fbjX2e0X2eregd46mwj1_regd46mwj1;
typedef struct LongString_0_sysvq0asl LongString_0_sysvq0asl;
typedef struct RuneRange_0_regd46mwj1 RuneRange_0_regd46mwj1;
typedef struct seq_0_Ibu6eti1_regd46mwj1 seq_0_Ibu6eti1_regd46mwj1;
typedef struct seq_0_Iotb7mc_alg6wab0a seq_0_Iotb7mc_alg6wab0a;
typedef struct seq_0_Ift2sne_par4jb8421 seq_0_Ift2sne_par4jb8421;
typedef struct seq_0_Ie1dxjr1_regd46mwj1 seq_0_Ie1dxjr1_regd46mwj1;
typedef struct Alphabet_0_regd46mwj1 Alphabet_0_regd46mwj1;
typedef struct seq_0_I4k0ndd_regd46mwj1 seq_0_I4k0ndd_regd46mwj1;
typedef struct IntSet_0_intjzfpa IntSet_0_intjzfpa;
typedef struct X60Qt_0_IAtupleSX49ntX53etX2e0X2eintjzfpaAiS64_regd46mwj1 X60Qt_0_IAtupleSX49ntX53etX2e0X2eintjzfpaAiS64_regd46mwj1;
typedef struct HashEntry_0_tabcr240b1 HashEntry_0_tabcr240b1;
typedef struct seq_0_Ibhsy9v_regd46mwj1 seq_0_Ibhsy9v_regd46mwj1;
typedef struct RegexInstr_0_regd46mwj1 RegexInstr_0_regd46mwj1;
typedef struct X60Qt_0_IAarrayAuS8ZS32_cmdqs323n1 X60Qt_0_IAarrayAuS8ZS32_cmdqs323n1;
typedef struct seq_0_Ixiyj6d_regd46mwj1 seq_0_Ixiyj6d_regd46mwj1;
typedef struct NfaEdge_0_regd46mwj1 NfaEdge_0_regd46mwj1;
typedef struct DfaEdge_0_regd46mwj1 DfaEdge_0_regd46mwj1;
typedef struct Utf8Seq_0_regd46mwj1 Utf8Seq_0_regd46mwj1;
typedef struct PredEdge_0_regd46mwj1 PredEdge_0_regd46mwj1;
typedef struct string_0_sysvq0asl string_0_sysvq0asl;
typedef struct Capture_0_regd46mwj1 Capture_0_regd46mwj1;
typedef struct X60Qt_0_IAtupleAiS64ZSseqX2e0X2eX49hyxp6j1_regd46mwj1 X60Qt_0_IAtupleAiS64ZSseqX2e0X2eX49hyxp6j1_regd46mwj1;
typedef struct X60Qt_0_IAtupleAuS64ZSX54runkX2e0X2eintjzfpa_intjzfpa X60Qt_0_IAtupleAuS64ZSX54runkX2e0X2eintjzfpa_intjzfpa;
typedef struct Rtti_0_sysvq0asl Rtti_0_sysvq0asl;
typedef struct Trunk_0_intjzfpa Trunk_0_intjzfpa;
typedef NU8 RegexKind_0_regd46mwj1;

#define reEps_0_regd46mwj1 ((NU8)IL64(0))
#define reChar_0_regd46mwj1 ((NU8)IL64(1))
#define reStr_0_regd46mwj1 ((NU8)IL64(2))
#define reCClass_0_regd46mwj1 ((NU8)IL64(3))
#define reStar_0_regd46mwj1 ((NU8)IL64(4))
#define rePlus_0_regd46mwj1 ((NU8)IL64(5))
#define reOpt_0_regd46mwj1 ((NU8)IL64(6))
#define reCat_0_regd46mwj1 ((NU8)IL64(7))
#define reAlt_0_regd46mwj1 ((NU8)IL64(8))
#define reCapture_0_regd46mwj1 ((NU8)IL64(9))
#define reCaptureEnd_0_regd46mwj1 ((NU8)IL64(10))
#define reBackref_0_regd46mwj1 ((NU8)IL64(11))
#define reBegin_0_regd46mwj1 ((NU8)IL64(12))
#define reEnd_0_regd46mwj1 ((NU8)IL64(13))
#define reWordBoundary_0_regd46mwj1 ((NU8)IL64(14))
#define reWordBoundaryNot_0_regd46mwj1 ((NU8)IL64(15))
typedef struct RuneRange_0_regd46mwj1{
  NI64 a_0;
  NI64 b_0;}
RuneRange_0_regd46mwj1;
typedef struct string_0_sysvq0asl{
  NU64 bytes_0;
  LongString_0_sysvq0asl* more_0;}
string_0_sysvq0asl;
typedef struct seq_0_Ibu6eti1_regd46mwj1{
  NI64 len_0;
  RuneRange_0_regd46mwj1* data_0;}
seq_0_Ibu6eti1_regd46mwj1;
typedef struct RegexNode_Obj_0_regd46mwj1{
  RegexKind_0_regd46mwj1 kind_0;
  X60Qt_0_IArefSX52egexX4eodeX2eX4fbjX2e0X2eregd46mwj1_regd46mwj1* a_0;
  X60Qt_0_IArefSX52egexX4eodeX2eX4fbjX2e0X2eregd46mwj1_regd46mwj1* b_0;
  NI32 r_0;
  NC8 c_0;
  string_0_sysvq0asl s_0;
  seq_0_Ibu6eti1_regd46mwj1 cc_0;
  NI64 rule_0;
  NI64 at_0;
  NI64 width_0;}
RegexNode_Obj_0_regd46mwj1;
typedef NU8 RegexFlag_0_regd46mwj1;

#define reExtended_0_regd46mwj1 ((NU8)IL64(0))
#define reNoBackrefs_0_regd46mwj1 ((NU8)IL64(1))
#define reNoCaptures_0_regd46mwj1 ((NU8)IL64(2))
#define reAllowEvil_0_regd46mwj1 ((NU8)IL64(3))
typedef struct ReCtx_0_regd46mwj1{
  string_0_sysvq0asl buf_0;
  NI64 pos_0;
  NU8 flags_0;
  NI64 captures_0;
  string_0_sysvq0asl err_0;}
ReCtx_0_regd46mwj1;
typedef struct seq_0_Ixiyj6d_regd46mwj1{
  NI64 len_0;
  X60Qt_0_IArefSX52egexX4eodeX2eX4fbjX2e0X2eregd46mwj1_regd46mwj1** data_0;}
seq_0_Ixiyj6d_regd46mwj1;
typedef struct seq_0_Iw5f3c3_regd46mwj1{
  NI64 len_0;
  seq_0_Ibu6eti1_regd46mwj1* data_0;}
seq_0_Iw5f3c3_regd46mwj1;
typedef struct seq_0_Iysn62v1_con0ljxz8{
  NI64 len_0;
  seq_0_Iotb7mc_alg6wab0a* data_0;}
seq_0_Iysn62v1_con0ljxz8;
typedef struct seq_0_Iflf8jf1_con0ljxz8{
  NI64 len_0;
  NB8* data_0;}
seq_0_Iflf8jf1_con0ljxz8;
typedef struct Positions_0_regd46mwj1{
  seq_0_Ixiyj6d_regd46mwj1 atoms_0;
  seq_0_Iw5f3c3_regd46mwj1 sets_0;
  seq_0_Iysn62v1_con0ljxz8 follow_0;
  seq_0_Iw5f3c3_regd46mwj1 groupFirst_0;
  seq_0_Iflf8jf1_con0ljxz8 groupNullable_0;
  seq_0_Iflf8jf1_con0ljxz8 groupSeen_0;}
Positions_0_regd46mwj1;
typedef struct seq_0_Iotb7mc_alg6wab0a{
  NI64 len_0;
  NI64* data_0;}
seq_0_Iotb7mc_alg6wab0a;
typedef struct Glu_0_regd46mwj1{
  NB8 nullable_0;
  seq_0_Iotb7mc_alg6wab0a first_0;
  seq_0_Iotb7mc_alg6wab0a last_0;}
Glu_0_regd46mwj1;
typedef struct Alphabet_0_regd46mwj1{
  RegexKind_0_regd46mwj1 kind_0;
  NC8 val_0;}
Alphabet_0_regd46mwj1;
typedef struct NfaEdge_0_regd46mwj1{
  Alphabet_0_regd46mwj1 cond_0;
  NC8 hi_0;
  NI32 dest_0;}
NfaEdge_0_regd46mwj1;
typedef struct seq_0_Ik7wkpe_regd46mwj1{
  NI64 len_0;
  seq_0_Ift2sne_par4jb8421* data_0;}
seq_0_Ik7wkpe_regd46mwj1;
typedef struct seq_0_Ilgijw3_regd46mwj1{
  NI64 len_0;
  seq_0_Ie1dxjr1_regd46mwj1* data_0;}
seq_0_Ilgijw3_regd46mwj1;
typedef struct Nfa_0_regd46mwj1{
  NI64 captures_0;
  NI64 backrefs_0;
  NI64 stateCount_0;
  seq_0_Ik7wkpe_regd46mwj1 eps_0;
  seq_0_Ilgijw3_regd46mwj1 trans_0;
  seq_0_Iotb7mc_alg6wab0a toRules_0;}
Nfa_0_regd46mwj1;
typedef struct seq_0_Ijfj0yk_regd46mwj1{
  NI64 len_0;
  Alphabet_0_regd46mwj1* data_0;}
seq_0_Ijfj0yk_regd46mwj1;
typedef struct Letters_0_regd46mwj1{
  seq_0_Iotb7mc_alg6wab0a firstByte_0;
  seq_0_Ijfj0yk_regd46mwj1 markers_0;}
Letters_0_regd46mwj1;
typedef struct DfaEdge_0_regd46mwj1{
  NI64 letter_0;
  NI32 dest_0;}
DfaEdge_0_regd46mwj1;
typedef struct seq_0_Ighbogw1_regd46mwj1{
  NI64 len_0;
  seq_0_I4k0ndd_regd46mwj1* data_0;}
seq_0_Ighbogw1_regd46mwj1;
typedef struct Dfa_0_regd46mwj1{
  NI64 startState_0;
  NI64 stateCount_0;
  NI64 captures_0;
  NI64 backrefs_0;
  NI64 ruleCount_0;
  Letters_0_regd46mwj1 letters_0;
  seq_0_Ighbogw1_regd46mwj1 trans_0;
  seq_0_Iotb7mc_alg6wab0a toRules_0;}
Dfa_0_regd46mwj1;
typedef struct X60Qt_0_IAarrayAcS8ZS4_regd46mwj1{
  NC8 a[IL64(4)];}
X60Qt_0_IAarrayAcS8ZS4_regd46mwj1;
typedef struct Utf8Seq_0_regd46mwj1{
  NI64 len_0;
  X60Qt_0_IAarrayAcS8ZS4_regd46mwj1 lo_0;
  X60Qt_0_IAarrayAcS8ZS4_regd46mwj1 hi_0;}
Utf8Seq_0_regd46mwj1;
typedef struct seq_0_Id4us0e_regd46mwj1{
  NI64 len_0;
  IntSet_0_intjzfpa* data_0;}
seq_0_Id4us0e_regd46mwj1;
typedef struct seq_0_Ilkki7x1_regd46mwj1{
  NI64 len_0;
  X60Qt_0_IAtupleSX49ntX53etX2e0X2eintjzfpaAiS64_regd46mwj1* data_0;}
seq_0_Ilkki7x1_regd46mwj1;
typedef struct seq_0_Ikxuplm1_intjzfpa{
  NI64 len_0;
  HashEntry_0_tabcr240b1* data_0;}
seq_0_Ikxuplm1_intjzfpa;
typedef struct Table_0_I4lnh4h1_regd46mwj1{
  seq_0_Ilkki7x1_regd46mwj1 data_0;
  seq_0_Ikxuplm1_intjzfpa hashes_0;}
Table_0_I4lnh4h1_regd46mwj1;
typedef struct seq_0_Ift2sne_par4jb8421{
  NI64 len_0;
  NI32* data_0;}
seq_0_Ift2sne_par4jb8421;
typedef struct SubsetBuilder_0_regd46mwj1{
  seq_0_Id4us0e_regd46mwj1 states_0;
  Table_0_I4lnh4h1_regd46mwj1 known_0;
  seq_0_Id4us0e_regd46mwj1 targets_0;
  seq_0_Iflf8jf1_con0ljxz8 hasLetter_0;
  seq_0_Iotb7mc_alg6wab0a letters_0;
  seq_0_Ift2sne_par4jb8421 stack_0;}
SubsetBuilder_0_regd46mwj1;
typedef struct PredEdge_0_regd46mwj1{
  NI64 letter_0;
  NI32 src_0;}
PredEdge_0_regd46mwj1;
typedef struct seq_0_Isumvsk1_regd46mwj1{
  NI64 len_0;
  seq_0_Ibhsy9v_regd46mwj1* data_0;}
seq_0_Isumvsk1_regd46mwj1;
typedef struct Refiner_0_regd46mwj1{
  seq_0_Ik7wkpe_regd46mwj1 blocks_0;
  seq_0_Iotb7mc_alg6wab0a blockOf_0;
  seq_0_Iotb7mc_alg6wab0a work_0;
  seq_0_Iflf8jf1_con0ljxz8 inWork_0;
  seq_0_Isumvsk1_regd46mwj1 preds_0;
  seq_0_Id4us0e_regd46mwj1 inv_0;
  seq_0_Iflf8jf1_con0ljxz8 hasLetter_0;
  seq_0_Iotb7mc_alg6wab0a letters_0;
  seq_0_Iotb7mc_alg6wab0a hits_0;
  seq_0_Iotb7mc_alg6wab0a hitBlocks_0;}
Refiner_0_regd46mwj1;
typedef NU8 RegexOpcode_0_regd46mwj1;

#define opcRet_0_regd46mwj1 ((NU8)IL64(0))
#define opcRetAccept_0_regd46mwj1 ((NU8)IL64(1))
#define opcAccept_0_regd46mwj1 ((NU8)IL64(2))
#define opcTestSet_0_regd46mwj1 ((NU8)IL64(3))
#define opcTestChar_0_regd46mwj1 ((NU8)IL64(4))
#define opcTJmp_0_regd46mwj1 ((NU8)IL64(5))
#define opcBegin_0_regd46mwj1 ((NU8)IL64(6))
#define opcEnd_0_regd46mwj1 ((NU8)IL64(7))
#define opcWordBound_0_regd46mwj1 ((NU8)IL64(8))
#define opcCaptureBegin_0_regd46mwj1 ((NU8)IL64(9))
#define opcCaptureEnd_0_regd46mwj1 ((NU8)IL64(10))
#define opcBackref_0_regd46mwj1 ((NU8)IL64(11))
typedef struct RegexInstr_0_regd46mwj1{
  RegexOpcode_0_regd46mwj1 opc_0;
  NI32 arg_0;}
RegexInstr_0_regd46mwj1;
typedef struct seq_0_I2lc68g1_regd46mwj1{
  NI64 len_0;
  RegexInstr_0_regd46mwj1* data_0;}
seq_0_I2lc68g1_regd46mwj1;
typedef struct seq_0_Il1wpt_regd46mwj1{
  NI64 len_0;
  X60Qt_0_IAarrayAuS8ZS32_cmdqs323n1* data_0;}
seq_0_Il1wpt_regd46mwj1;
typedef struct X60Qt_0_IAarrayAuS8ZS32_cmdqs323n1{
  NU8 a[IL64(32)];}
X60Qt_0_IAarrayAuS8ZS32_cmdqs323n1;
typedef struct Regex_0_regd46mwj1{
  seq_0_I2lc68g1_regd46mwj1 code_0;
  seq_0_Il1wpt_regd46mwj1 data_0;
  NI64 startAt_0;
  NI64 captures_0;
  seq_0_I2lc68g1_regd46mwj1 capCode_0;
  seq_0_Il1wpt_regd46mwj1 capData_0;
  NI64 capStartAt_0;
  X60Qt_0_IAarrayAuS8ZS32_cmdqs323n1 firstBytes_0;
  NI64 firstByte_0;
  NI64 backrefs_0;
  string_0_sysvq0asl lit_0;
  NI64 litMin_0;
  seq_0_Iotb7mc_alg6wab0a litBack_0;
  seq_0_Il1wpt_regd46mwj1 litBackSets_0;}
Regex_0_regd46mwj1;
typedef struct Capture_0_regd46mwj1{
  NI64 first_0;
  NI64 last_0;}
Capture_0_regd46mwj1;
typedef struct Threads_0_regd46mwj1{
  seq_0_Iotb7mc_alg6wab0a pc_0;
  seq_0_Iotb7mc_alg6wab0a start_0;
  seq_0_Iotb7mc_alg6wab0a nextPc_0;
  seq_0_Iotb7mc_alg6wab0a nextStart_0;
  seq_0_Iotb7mc_alg6wab0a seen_0;
  NI64 step_0;}
Threads_0_regd46mwj1;
typedef struct seq_0_Ihn3svs_regd46mwj1{
  NI64 len_0;
  seq_0_Ixiyj6d_regd46mwj1* data_0;}
seq_0_Ihn3svs_regd46mwj1;
typedef struct seq_0_Ie1dxjr1_regd46mwj1{
  NI64 len_0;
  NfaEdge_0_regd46mwj1* data_0;}
seq_0_Ie1dxjr1_regd46mwj1;
typedef struct seq_0_I4k0ndd_regd46mwj1{
  NI64 len_0;
  DfaEdge_0_regd46mwj1* data_0;}
seq_0_I4k0ndd_regd46mwj1;
typedef struct seq_0_Igkqgbk1_regd46mwj1{
  NI64 len_0;
  Utf8Seq_0_regd46mwj1* data_0;}
seq_0_Igkqgbk1_regd46mwj1;
typedef struct seq_0_Ibhsy9v_regd46mwj1{
  NI64 len_0;
  PredEdge_0_regd46mwj1* data_0;}
seq_0_Ibhsy9v_regd46mwj1;
typedef struct openArray_0_Ig73pnk_alg6wab0a{
  string_0_sysvq0asl* a_0;
  NI64 len_0;}
openArray_0_Ig73pnk_alg6wab0a;
typedef struct seq_0_Ihyxp6j1_regd46mwj1{
  NI64 len_0;
  Capture_0_regd46mwj1* data_0;}
seq_0_Ihyxp6j1_regd46mwj1;
typedef struct openArray_0_Iyqji8v1_regd46mwj1{
  RuneRange_0_regd46mwj1* a_0;
  NI64 len_0;}
openArray_0_Iyqji8v1_regd46mwj1;
typedef struct HSlice_0_I7i6dhy_regd46mwj1{
  NC8 a_0;
  NC8 b_0;}
HSlice_0_I7i6dhy_regd46mwj1;
typedef struct openArray_0_Iidfrxj_regd46mwj1{
  X60Qt_0_IArefSX52egexX4eodeX2eX4fbjX2e0X2eregd46mwj1_regd46mwj1** a_0;
  NI64 len_0;}
openArray_0_Iidfrxj_regd46mwj1;
typedef struct openArray_0_Ij9i6zj_alg6wab0a{
  NI64* a_0;
  NI64 len_0;}
openArray_0_Ij9i6zj_alg6wab0a;
typedef struct HSlice_0_I6e0t4q1_ans73xenm{
  NI64 a_0;
  NI64 b_0;}
HSlice_0_I6e0t4q1_ans73xenm;
typedef struct openArray_0_I1ozb1l_regd46mwj1{
  Utf8Seq_0_regd46mwj1* a_0;
  NI64 len_0;}
openArray_0_I1ozb1l_regd46mwj1;
typedef struct openArray_0_Iyx0tly1_regd46mwj1{
  NfaEdge_0_regd46mwj1* a_0;
  NI64 len_0;}
openArray_0_Iyx0tly1_regd46mwj1;
typedef struct openArray_0_Inqs7yx_regd46mwj1{
  NI32* a_0;
  NI64 len_0;}
openArray_0_Inqs7yx_regd46mwj1;
typedef struct openArray_0_I5l1uko_regd46mwj1{
  DfaEdge_0_regd46mwj1* a_0;
  NI64 len_0;}
openArray_0_I5l1uko_regd46mwj1;
typedef struct openArray_0_Imfllv5_regd46mwj1{
  PredEdge_0_regd46mwj1* a_0;
  NI64 len_0;}
openArray_0_Imfllv5_regd46mwj1;
typedef struct openArray_0_Itlx1rh1_regd46mwj1{
  Alphabet_0_regd46mwj1* a_0;
  NI64 len_0;}
openArray_0_Itlx1rh1_regd46mwj1;
typedef struct seq_0_Iahh7ih_regd46mwj1{
  NI64 len_0;
  X60Qt_0_IAtupleAiS64ZSseqX2e0X2eX49hyxp6j1_regd46mwj1* data_0;}
seq_0_Iahh7ih_regd46mwj1;
typedef struct openArray_0_Ijk0jkw1_decf3yauh1{
  NC8* a_0;
  NI64 len_0;}
openArray_0_Ijk0jkw1_decf3yauh1;
typedef struct seq_0_Iejmrn2_intjzfpa{
  NI64 len_0;
  X60Qt_0_IAtupleAuS64ZSX54runkX2e0X2eintjzfpa_intjzfpa* data_0;}
seq_0_Iejmrn2_intjzfpa;
typedef struct X60Qt_0_IArefSX52egexX4eodeX2eX4fbjX2e0X2eregd46mwj1_regd46mwj1{
  NI r_00;
  RegexNode_Obj_0_regd46mwj1 d_00;}
X60Qt_0_IArefSX52egexX4eodeX2eX4fbjX2e0X2eregd46mwj1_regd46mwj1;
typedef struct RootObj_0_sysvq0asl{
  Rtti_0_sysvq0asl* vt_00;}
RootObj_0_sysvq0asl;
typedef struct Exception_0_sysvq0asl{
  RootObj_0_sysvq0asl Q;
  string_0_sysvq0asl msg_0;}
Exception_0_sysvq0asl;
typedef struct X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm{
  NI r_00;
  Exception_0_sysvq0asl d_00;}
X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm;
typedef struct X60Qt_0_IAarrayAiS64ZS1_ans73xenm{
  NI64 a[IL64(1)];}
X60Qt_0_IAarrayAiS64ZS1_ans73xenm;
typedef struct X60Qt_0_IAarrayAiS64ZS3_ask8eew22{
  NI64 a[IL64(3)];}
X60Qt_0_IAarrayAiS64ZS3_ask8eew22;
typedef struct X60Qt_0_IAarrayAiS64ZS256_regd46mwj1{
  NI64 a[IL64(256)];}
X60Qt_0_IAarrayAiS64ZS256_regd46mwj1;
typedef struct X60Qt_0_IAarrayAuS64ZS8_fol00sf7x1{
  NU64 a[IL64(8)];}
X60Qt_0_IAarrayAuS64ZS8_fol00sf7x1;
typedef struct Trunk_0_intjzfpa{
  X60Qt_0_IAarrayAuS64ZS8_fol00sf7x1 a_0;}
Trunk_0_intjzfpa;
typedef struct X60Qt_0_IAtupleAuS64ZSX54runkX2e0X2eintjzfpa_intjzfpa{
  NU64 fld_0;
  Trunk_0_intjzfpa fld_1;}
X60Qt_0_IAtupleAuS64ZSX54runkX2e0X2eintjzfpa_intjzfpa;
typedef struct X60Qt_0_IAtupleAlentAuS64ZZAR6SX54runkX2e0X2eintjzfpa_intjzfpa{
  NU64* fld_0;
  Trunk_0_intjzfpa* fld_1;}
X60Qt_0_IAtupleAlentAuS64ZZAR6SX54runkX2e0X2eintjzfpa_intjzfpa;
typedef struct Table_0_Idy6eqv1_intjzfpa{
  seq_0_Iejmrn2_intjzfpa data_0;
  seq_0_Ikxuplm1_intjzfpa hashes_0;}
Table_0_Idy6eqv1_intjzfpa;
typedef struct IntSet_0_intjzfpa{
  Table_0_Idy6eqv1_intjzfpa t_0;}
IntSet_0_intjzfpa;
typedef struct X60Qt_0_IAarraySX49ntX53etX2e0X2eintjzfpaS1_regd46mwj1{
  IntSet_0_intjzfpa a[IL64(1)];}
X60Qt_0_IAarraySX49ntX53etX2e0X2eintjzfpaS1_regd46mwj1;
typedef struct X60Qt_0_IAtupleSseqX2e0X2eX49jfj0ykAsetAcS8_regd46mwj1{
  seq_0_Ijfj0yk_regd46mwj1 fld_0;
  X60Qt_0_IAarrayAuS8ZS32_cmdqs323n1 fld_1;}
X60Qt_0_IAtupleSseqX2e0X2eX49jfj0ykAsetAcS8_regd46mwj1;
typedef struct X60Qt_0_IAtupleAiS64ZSseqX2e0X2eX49hyxp6j1_regd46mwj1{
  NI64 fld_0;
  seq_0_Ihyxp6j1_regd46mwj1 fld_1;}
X60Qt_0_IAtupleAiS64ZSseqX2e0X2eX49hyxp6j1_regd46mwj1;
typedef struct X60Qt_0_IAarrayAtupleAiS64ZSseqX2e0X2eX49hyxp6j1ZS1_regd46mwj1{
  X60Qt_0_IAtupleAiS64ZSseqX2e0X2eX49hyxp6j1_regd46mwj1 a[IL64(1)];}
X60Qt_0_IAarrayAtupleAiS64ZSseqX2e0X2eX49hyxp6j1ZS1_regd46mwj1;
typedef N_NIMCALL_PTR(NI64,  X60Qt_0_IAiS64ZAiS64ZAiS64ZAnimcallZAfalseZAR27_regd46mwj1)(NI64, NI64);
typedef struct X60Qt_0_IAtupleSX49ntX53etX2e0X2eintjzfpaAiS64_regd46mwj1{
  IntSet_0_intjzfpa fld_0;
  NI64 fld_1;}
X60Qt_0_IAtupleSX49ntX53etX2e0X2eintjzfpaAiS64_regd46mwj1;
typedef struct LongString_0_sysvq0asl{
  NI64 fullLen_0;
  NI64 rc_0;
  NI64 capImpl_0;
  NC8 data_0[];}
LongString_0_sysvq0asl;
typedef struct HashEntry_0_tabcr240b1{
  NU64 fullhash_0;
  NI64 position_0;}
HashEntry_0_tabcr240b1;
typedef struct Rtti_0_sysvq0asl{
  NI64 dl_0;
  NU32* dy_0;
  void* mt_0[];}
Rtti_0_sysvq0asl;
static inline void swap_0_Ie8ilpo1_regd46mwj1(NI64* x_67, NI64* y_12){
  NI64 tmp_2 = (*x_67);
  (*x_67) = (*y_12);
  (*y_12) = tmp_2;}
