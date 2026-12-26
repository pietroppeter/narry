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
typedef struct X60Qt_0_IArefSX4eimX4eodeX2eX4fbjX2e0X2emac1mls2a_mac1mls2a X60Qt_0_IArefSX4eimX4eodeX2eX4fbjX2e0X2emac1mls2a_mac1mls2a;
typedef struct LongString_0_sysvq0asl LongString_0_sysvq0asl;
typedef struct string_0_sysvq0asl string_0_sysvq0asl;
typedef struct Rtti_0_sysvq0asl Rtti_0_sysvq0asl;
typedef NU8 NimNodeKind_0_mac1mls2a;

#define nnkNone_0_mac1mls2a ((NU8)IL64(0))
#define nnkEmpty_0_mac1mls2a ((NU8)IL64(1))
#define nnkIdent_0_mac1mls2a ((NU8)IL64(2))
#define nnkSym_0_mac1mls2a ((NU8)IL64(3))
#define nnkClosedSymChoice_0_mac1mls2a ((NU8)IL64(4))
#define nnkOpenSymChoice_0_mac1mls2a ((NU8)IL64(5))
#define nnkIntLit_0_mac1mls2a ((NU8)IL64(6))
#define nnkInt8Lit_0_mac1mls2a ((NU8)IL64(7))
#define nnkInt16Lit_0_mac1mls2a ((NU8)IL64(8))
#define nnkInt32Lit_0_mac1mls2a ((NU8)IL64(9))
#define nnkInt64Lit_0_mac1mls2a ((NU8)IL64(10))
#define nnkUIntLit_0_mac1mls2a ((NU8)IL64(11))
#define nnkUInt8Lit_0_mac1mls2a ((NU8)IL64(12))
#define nnkUInt16Lit_0_mac1mls2a ((NU8)IL64(13))
#define nnkUInt32Lit_0_mac1mls2a ((NU8)IL64(14))
#define nnkUInt64Lit_0_mac1mls2a ((NU8)IL64(15))
#define nnkFloatLit_0_mac1mls2a ((NU8)IL64(16))
#define nnkFloat32Lit_0_mac1mls2a ((NU8)IL64(17))
#define nnkFloat64Lit_0_mac1mls2a ((NU8)IL64(18))
#define nnkStrLit_0_mac1mls2a ((NU8)IL64(19))
#define nnkRStrLit_0_mac1mls2a ((NU8)IL64(20))
#define nnkTripleStrLit_0_mac1mls2a ((NU8)IL64(21))
#define nnkCharLit_0_mac1mls2a ((NU8)IL64(22))
#define nnkNilLit_0_mac1mls2a ((NU8)IL64(23))
#define nnkCall_0_mac1mls2a ((NU8)IL64(24))
#define nnkCommand_0_mac1mls2a ((NU8)IL64(25))
#define nnkCallStrLit_0_mac1mls2a ((NU8)IL64(26))
#define nnkInfix_0_mac1mls2a ((NU8)IL64(27))
#define nnkPrefix_0_mac1mls2a ((NU8)IL64(28))
#define nnkPostfix_0_mac1mls2a ((NU8)IL64(29))
#define nnkHiddenCallConv_0_mac1mls2a ((NU8)IL64(30))
#define nnkExprEqExpr_0_mac1mls2a ((NU8)IL64(31))
#define nnkExprColonExpr_0_mac1mls2a ((NU8)IL64(32))
#define nnkPar_0_mac1mls2a ((NU8)IL64(33))
#define nnkBracket_0_mac1mls2a ((NU8)IL64(34))
#define nnkCurly_0_mac1mls2a ((NU8)IL64(35))
#define nnkTupleConstr_0_mac1mls2a ((NU8)IL64(36))
#define nnkObjConstr_0_mac1mls2a ((NU8)IL64(37))
#define nnkTableConstr_0_mac1mls2a ((NU8)IL64(38))
#define nnkBracketExpr_0_mac1mls2a ((NU8)IL64(39))
#define nnkCurlyExpr_0_mac1mls2a ((NU8)IL64(40))
#define nnkDotExpr_0_mac1mls2a ((NU8)IL64(41))
#define nnkDerefExpr_0_mac1mls2a ((NU8)IL64(42))
#define nnkHiddenDeref_0_mac1mls2a ((NU8)IL64(43))
#define nnkAddr_0_mac1mls2a ((NU8)IL64(44))
#define nnkHiddenAddr_0_mac1mls2a ((NU8)IL64(45))
#define nnkCast_0_mac1mls2a ((NU8)IL64(46))
#define nnkConv_0_mac1mls2a ((NU8)IL64(47))
#define nnkHiddenStdConv_0_mac1mls2a ((NU8)IL64(48))
#define nnkHiddenSubConv_0_mac1mls2a ((NU8)IL64(49))
#define nnkIfExpr_0_mac1mls2a ((NU8)IL64(50))
#define nnkWhenExpr_0_mac1mls2a ((NU8)IL64(51))
#define nnkStmtList_0_mac1mls2a ((NU8)IL64(52))
#define nnkStmtListExpr_0_mac1mls2a ((NU8)IL64(53))
#define nnkBlockExpr_0_mac1mls2a ((NU8)IL64(54))
#define nnkBlockStmt_0_mac1mls2a ((NU8)IL64(55))
#define nnkAsgn_0_mac1mls2a ((NU8)IL64(56))
#define nnkFastAsgn_0_mac1mls2a ((NU8)IL64(57))
#define nnkVarSection_0_mac1mls2a ((NU8)IL64(58))
#define nnkLetSection_0_mac1mls2a ((NU8)IL64(59))
#define nnkConstSection_0_mac1mls2a ((NU8)IL64(60))
#define nnkIdentDefs_0_mac1mls2a ((NU8)IL64(61))
#define nnkVarTuple_0_mac1mls2a ((NU8)IL64(62))
#define nnkIfStmt_0_mac1mls2a ((NU8)IL64(63))
#define nnkWhenStmt_0_mac1mls2a ((NU8)IL64(64))
#define nnkElifBranch_0_mac1mls2a ((NU8)IL64(65))
#define nnkElse_0_mac1mls2a ((NU8)IL64(66))
#define nnkCaseStmt_0_mac1mls2a ((NU8)IL64(67))
#define nnkOfBranch_0_mac1mls2a ((NU8)IL64(68))
#define nnkWhileStmt_0_mac1mls2a ((NU8)IL64(69))
#define nnkForStmt_0_mac1mls2a ((NU8)IL64(70))
#define nnkTryStmt_0_mac1mls2a ((NU8)IL64(71))
#define nnkExceptBranch_0_mac1mls2a ((NU8)IL64(72))
#define nnkFinally_0_mac1mls2a ((NU8)IL64(73))
#define nnkReturnStmt_0_mac1mls2a ((NU8)IL64(74))
#define nnkBreakStmt_0_mac1mls2a ((NU8)IL64(75))
#define nnkContinueStmt_0_mac1mls2a ((NU8)IL64(76))
#define nnkYieldStmt_0_mac1mls2a ((NU8)IL64(77))
#define nnkRaiseStmt_0_mac1mls2a ((NU8)IL64(78))
#define nnkDiscardStmt_0_mac1mls2a ((NU8)IL64(79))
#define nnkProcDef_0_mac1mls2a ((NU8)IL64(80))
#define nnkFuncDef_0_mac1mls2a ((NU8)IL64(81))
#define nnkMethodDef_0_mac1mls2a ((NU8)IL64(82))
#define nnkIteratorDef_0_mac1mls2a ((NU8)IL64(83))
#define nnkMacroDef_0_mac1mls2a ((NU8)IL64(84))
#define nnkTemplateDef_0_mac1mls2a ((NU8)IL64(85))
#define nnkConverterDef_0_mac1mls2a ((NU8)IL64(86))
#define nnkFormalParams_0_mac1mls2a ((NU8)IL64(87))
#define nnkGenericParams_0_mac1mls2a ((NU8)IL64(88))
#define nnkPragma_0_mac1mls2a ((NU8)IL64(89))
#define nnkPragmaExpr_0_mac1mls2a ((NU8)IL64(90))
#define nnkTypeSection_0_mac1mls2a ((NU8)IL64(91))
#define nnkTypeDef_0_mac1mls2a ((NU8)IL64(92))
#define nnkObjectTy_0_mac1mls2a ((NU8)IL64(93))
#define nnkTupleTy_0_mac1mls2a ((NU8)IL64(94))
#define nnkEnumTy_0_mac1mls2a ((NU8)IL64(95))
#define nnkEnumFieldDef_0_mac1mls2a ((NU8)IL64(96))
#define nnkRecList_0_mac1mls2a ((NU8)IL64(97))
#define nnkRecCase_0_mac1mls2a ((NU8)IL64(98))
#define nnkRecWhen_0_mac1mls2a ((NU8)IL64(99))
#define nnkDistinctTy_0_mac1mls2a ((NU8)IL64(100))
#define nnkRefTy_0_mac1mls2a ((NU8)IL64(101))
#define nnkPtrTy_0_mac1mls2a ((NU8)IL64(102))
#define nnkVarTy_0_mac1mls2a ((NU8)IL64(103))
#define nnkProcTy_0_mac1mls2a ((NU8)IL64(104))
#define nnkIteratorTy_0_mac1mls2a ((NU8)IL64(105))
#define nnkRange_0_mac1mls2a ((NU8)IL64(106))
#define nnkImportStmt_0_mac1mls2a ((NU8)IL64(107))
#define nnkExportStmt_0_mac1mls2a ((NU8)IL64(108))
#define nnkIncludeStmt_0_mac1mls2a ((NU8)IL64(109))
#define nnkFromImport_0_mac1mls2a ((NU8)IL64(110))
#define nnkImportExcept_0_mac1mls2a ((NU8)IL64(111))
#define nnkBind_0_mac1mls2a ((NU8)IL64(112))
#define nnkMixin_0_mac1mls2a ((NU8)IL64(113))
#define nnkUsing_0_mac1mls2a ((NU8)IL64(114))
#define nnkCommentStmt_0_mac1mls2a ((NU8)IL64(115))
#define nnkStaticStmt_0_mac1mls2a ((NU8)IL64(116))
#define nnkDefer_0_mac1mls2a ((NU8)IL64(117))
#define nnkAsm_0_mac1mls2a ((NU8)IL64(118))
#define nnkDo_0_mac1mls2a ((NU8)IL64(119))
#define nnkAccQQuoted_0_mac1mls2a ((NU8)IL64(120))
#define nnkError_0_mac1mls2a ((NU8)IL64(121))
#define nnkType_0_mac1mls2a ((NU8)IL64(122))
typedef struct seq_0_I6z8u4y1_mac1mls2a{
  NI64 len_0;
  X60Qt_0_IArefSX4eimX4eodeX2eX4fbjX2e0X2emac1mls2a_mac1mls2a** data_0;}
seq_0_I6z8u4y1_mac1mls2a;
typedef struct string_0_sysvq0asl{
  NU64 bytes_0;
  LongString_0_sysvq0asl* more_0;}
string_0_sysvq0asl;
typedef struct NimNode_Obj_0_mac1mls2a{
  NimNodeKind_0_mac1mls2a kindField_0;
  seq_0_I6z8u4y1_mac1mls2a kids_0;
  string_0_sysvq0asl strValField_0;
  NI64 intValField_0;
  NF64 floatValField_0;
  string_0_sysvq0asl tagField_0;}
NimNode_Obj_0_mac1mls2a;
typedef NU8 BindSymRule_0_mac1mls2a;

#define brClosed_0_mac1mls2a ((NU8)IL64(0))
#define brOpen_0_mac1mls2a ((NU8)IL64(1))
#define brForceOpen_0_mac1mls2a ((NU8)IL64(2))
typedef struct openArray_0_Ig73pnk_alg6wab0a{
  string_0_sysvq0asl* a_0;
  NI64 len_0;}
openArray_0_Ig73pnk_alg6wab0a;
typedef struct openArray_0_Ioz5msm_mac1mls2a{
  X60Qt_0_IArefSX4eimX4eodeX2eX4fbjX2e0X2emac1mls2a_mac1mls2a** a_0;
  NI64 len_0;}
openArray_0_Ioz5msm_mac1mls2a;
typedef struct X60Qt_0_IAarrayAuS8ZS16_mac1mls2a{
  NU8 a[IL64(16)];}
X60Qt_0_IAarrayAuS8ZS16_mac1mls2a;
typedef struct X60Qt_0_IAarrayAuS8ZS32_cmdqs323n1{
  NU8 a[IL64(32)];}
X60Qt_0_IAarrayAuS8ZS32_cmdqs323n1;
typedef struct X60Qt_0_IArefSX4eimX4eodeX2eX4fbjX2e0X2emac1mls2a_mac1mls2a{
  NI r_00;
  NimNode_Obj_0_mac1mls2a d_00;}
X60Qt_0_IArefSX4eimX4eodeX2eX4fbjX2e0X2emac1mls2a_mac1mls2a;
typedef struct X60Qt_0_IAarrayArefSX4eimX4eodeX2eX4fbjX2e0X2emac1mls2aZS2_mac1mls2a{
  X60Qt_0_IArefSX4eimX4eodeX2eX4fbjX2e0X2emac1mls2a_mac1mls2a* a[IL64(2)];}
X60Qt_0_IAarrayArefSX4eimX4eodeX2eX4fbjX2e0X2emac1mls2aZS2_mac1mls2a;
typedef struct X60Qt_0_IAarrayArefSX4eimX4eodeX2eX4fbjX2e0X2emac1mls2aZS3_mac1mls2a{
  X60Qt_0_IArefSX4eimX4eodeX2eX4fbjX2e0X2emac1mls2a_mac1mls2a* a[IL64(3)];}
X60Qt_0_IAarrayArefSX4eimX4eodeX2eX4fbjX2e0X2emac1mls2aZS3_mac1mls2a;
typedef struct X60Qt_0_IAarrayArefSX4eimX4eodeX2eX4fbjX2e0X2emac1mls2aZS1_mac1mls2a{
  X60Qt_0_IArefSX4eimX4eodeX2eX4fbjX2e0X2emac1mls2a_mac1mls2a* a[IL64(1)];}
X60Qt_0_IAarrayArefSX4eimX4eodeX2eX4fbjX2e0X2emac1mls2aZS1_mac1mls2a;
typedef struct X60Qt_0_IAarraySstringX2e0X2esysvq0aslS16_mac1mls2a{
  string_0_sysvq0asl a[IL64(16)];}
X60Qt_0_IAarraySstringX2e0X2esysvq0aslS16_mac1mls2a;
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
LongString_0_sysvq0asl const strlit_0_I8751063381152294629_mac1mls2a = {
  .fullLen_0 = IL64(10), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "callstrlit"}
;
LongString_0_sysvq0asl const strlit_0_I14232834462320058791_mac1mls2a = {
  .fullLen_0 = IL64(9), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "tabconstr"}
;
LongString_0_sysvq0asl const strlit_0_I3702128624879087435_mac1mls2a = {
  .fullLen_0 = IL64(8), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "template"}
;
LongString_0_sysvq0asl const strlit_0_I7324434049732394125_mac1mls2a = {
  .fullLen_0 = IL64(8), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "distinct"}
;
LongString_0_sysvq0asl const strlit_0_I9724870723393366573_mac1mls2a = {
  .fullLen_0 = IL64(12), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "importexcept"}
;
LongString_0_sysvq0asl const strlit_0_I11995552249169530020_mac1mls2a = {
  .fullLen_0 = IL64(10), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "fromimport"}
;
LongString_0_sysvq0asl const strlit_0_I14243960394433174569_mac1mls2a = {
  .fullLen_0 = IL64(8), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "proctype"}
;
LongString_0_sysvq0asl const strlit_0_I7324381492230202676_mac1mls2a = {
  .fullLen_0 = IL64(10), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "unpackflat"}
;
LongString_0_sysvq0asl const strlit_0_I9029714430241161629_mac1mls2a = {
  .fullLen_0 = IL64(9), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "tupconstr"}
;
LongString_0_sysvq0asl const strlit_0_I13461666048814812671_mac1mls2a = {
  .fullLen_0 = IL64(8), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "typevars"}
;
LongString_0_sysvq0asl const strlit_0_I15186091406668687012_mac1mls2a = {
  .fullLen_0 = IL64(8), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "continue"}
;
LongString_0_sysvq0asl const strlit_0_I7339144146929141967_mac1mls2a = {
  .fullLen_0 = IL64(9), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "converter"}
;
LongString_0_sysvq0asl const strlit_0_I824366505038710063_mac1mls2a = {
  .fullLen_0 = IL64(8), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "iterator"}
;
LongString_0_sysvq0asl const strlit_0_I11829776872415982175_mac1mls2a = {
  .fullLen_0 = IL64(8), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "itertype"}
;
LongString_0_sysvq0asl const strlit_0_I11815539227589970861_mac1mls2a = {
  .fullLen_0 = IL64(10), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "staticstmt"}
;
LongString_0_sysvq0asl const strlit_0_I14362649218154370376_mac1mls2a = {
  .fullLen_0 = IL64(8), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "typedesc"}
;
