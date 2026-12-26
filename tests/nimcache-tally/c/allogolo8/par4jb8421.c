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
typedef struct LinkedToken_0_linkjwbig LinkedToken_0_linkjwbig;
typedef struct LongString_0_sysvq0asl LongString_0_sysvq0asl;
typedef struct string_0_sysvq0asl string_0_sysvq0asl;
typedef struct NifLineInfo_0_nif0bno621 NifLineInfo_0_nif0bno621;
typedef struct X60Qt_0_IArefSX50oolX2eX4fbjX2e0X2enif0bno621_linkjwbig X60Qt_0_IArefSX50oolX2eX4fbjX2e0X2enif0bno621_linkjwbig;
typedef struct X60Qt_0_IArefSX54agX50oolX2eX4fbjX2e0X2enif0bno621_nif0bno621 X60Qt_0_IArefSX54agX50oolX2eX4fbjX2e0X2enif0bno621_nif0bno621;
typedef struct NifSymbol_0_nif0bno621 NifSymbol_0_nif0bno621;
typedef NU8 IndClass_0_par4jb8421;

#define icNoInd_0_par4jb8421 ((NU8)IL64(0))
#define icLt_0_par4jb8421 ((NU8)IL64(1))
#define icEq_0_par4jb8421 ((NU8)IL64(2))
#define icGt_0_par4jb8421 ((NU8)IL64(3))
typedef NU8 PrimaryMode_0_par4jb8421;

#define pmNormal_0_par4jb8421 ((NU8)IL64(0))
#define pmTypeDesc_0_par4jb8421 ((NU8)IL64(1))
#define pmTypeDef_0_par4jb8421 ((NU8)IL64(2))
#define pmTrySimple_0_par4jb8421 ((NU8)IL64(3))
typedef struct OptSigs_0_par4jb8421{
  NI64 posMarkers_0;
  NI64 kvs_0;}
OptSigs_0_par4jb8421;
typedef struct NifLineInfo_0_nif0bno621{
  NU32 file_0;
  NI32 line_0;
  NI32 col_0;
  NU32 comment_0;}
NifLineInfo_0_nif0bno621;
typedef struct Mark_0_par4jb8421{
  LinkedToken_0_linkjwbig* prev_0;
  NifLineInfo_0_nif0bno621 info_0;
  OptSigs_0_par4jb8421 sigs_0;}
Mark_0_par4jb8421;
typedef struct string_0_sysvq0asl{
  NU64 bytes_0;
  LongString_0_sysvq0asl* more_0;}
string_0_sysvq0asl;
typedef struct seq_0_Ixdx2fh1_alg6wab0a{
  NI64 len_0;
  string_0_sysvq0asl* data_0;}
seq_0_Ixdx2fh1_alg6wab0a;
typedef struct Lexer_0_nimxahen91{
  string_0_sysvq0asl buf_0;
  NI64 pos_0;
  string_0_sysvq0asl filename_0;
  NI32 lineNumber_0;
  NI64 lineStart_0;
  NI32 currLineIndent_0;
  NI32 indentAhead_0;
  seq_0_Ixdx2fh1_alg6wab0a errors_0;}
Lexer_0_nimxahen91;
typedef NU8 TokKind_0_nimxahen91;

#define tkInvalid_0_nimxahen91 ((NU8)IL64(0))
#define tkEof_0_nimxahen91 ((NU8)IL64(1))
#define tkSymbol_0_nimxahen91 ((NU8)IL64(2))
#define tkAddr_0_nimxahen91 ((NU8)IL64(3))
#define tkAnd_0_nimxahen91 ((NU8)IL64(4))
#define tkAs_0_nimxahen91 ((NU8)IL64(5))
#define tkAsm_0_nimxahen91 ((NU8)IL64(6))
#define tkBind_0_nimxahen91 ((NU8)IL64(7))
#define tkBlock_0_nimxahen91 ((NU8)IL64(8))
#define tkBreak_0_nimxahen91 ((NU8)IL64(9))
#define tkCase_0_nimxahen91 ((NU8)IL64(10))
#define tkCast_0_nimxahen91 ((NU8)IL64(11))
#define tkConcept_0_nimxahen91 ((NU8)IL64(12))
#define tkConst_0_nimxahen91 ((NU8)IL64(13))
#define tkContinue_0_nimxahen91 ((NU8)IL64(14))
#define tkConverter_0_nimxahen91 ((NU8)IL64(15))
#define tkDefer_0_nimxahen91 ((NU8)IL64(16))
#define tkDiscard_0_nimxahen91 ((NU8)IL64(17))
#define tkDistinct_0_nimxahen91 ((NU8)IL64(18))
#define tkDiv_0_nimxahen91 ((NU8)IL64(19))
#define tkDo_0_nimxahen91 ((NU8)IL64(20))
#define tkElif_0_nimxahen91 ((NU8)IL64(21))
#define tkElse_0_nimxahen91 ((NU8)IL64(22))
#define tkEnd_0_nimxahen91 ((NU8)IL64(23))
#define tkEnum_0_nimxahen91 ((NU8)IL64(24))
#define tkExcept_0_nimxahen91 ((NU8)IL64(25))
#define tkExport_0_nimxahen91 ((NU8)IL64(26))
#define tkFinally_0_nimxahen91 ((NU8)IL64(27))
#define tkFor_0_nimxahen91 ((NU8)IL64(28))
#define tkFrom_0_nimxahen91 ((NU8)IL64(29))
#define tkFunc_0_nimxahen91 ((NU8)IL64(30))
#define tkIf_0_nimxahen91 ((NU8)IL64(31))
#define tkImport_0_nimxahen91 ((NU8)IL64(32))
#define tkIn_0_nimxahen91 ((NU8)IL64(33))
#define tkInclude_0_nimxahen91 ((NU8)IL64(34))
#define tkInterface_0_nimxahen91 ((NU8)IL64(35))
#define tkIs_0_nimxahen91 ((NU8)IL64(36))
#define tkIsnot_0_nimxahen91 ((NU8)IL64(37))
#define tkIterator_0_nimxahen91 ((NU8)IL64(38))
#define tkLet_0_nimxahen91 ((NU8)IL64(39))
#define tkMacro_0_nimxahen91 ((NU8)IL64(40))
#define tkMethod_0_nimxahen91 ((NU8)IL64(41))
#define tkMixin_0_nimxahen91 ((NU8)IL64(42))
#define tkMod_0_nimxahen91 ((NU8)IL64(43))
#define tkNil_0_nimxahen91 ((NU8)IL64(44))
#define tkNot_0_nimxahen91 ((NU8)IL64(45))
#define tkNotin_0_nimxahen91 ((NU8)IL64(46))
#define tkObject_0_nimxahen91 ((NU8)IL64(47))
#define tkOf_0_nimxahen91 ((NU8)IL64(48))
#define tkOr_0_nimxahen91 ((NU8)IL64(49))
#define tkOut_0_nimxahen91 ((NU8)IL64(50))
#define tkProc_0_nimxahen91 ((NU8)IL64(51))
#define tkPtr_0_nimxahen91 ((NU8)IL64(52))
#define tkRaise_0_nimxahen91 ((NU8)IL64(53))
#define tkRef_0_nimxahen91 ((NU8)IL64(54))
#define tkReturn_0_nimxahen91 ((NU8)IL64(55))
#define tkShl_0_nimxahen91 ((NU8)IL64(56))
#define tkShr_0_nimxahen91 ((NU8)IL64(57))
#define tkStatic_0_nimxahen91 ((NU8)IL64(58))
#define tkTemplate_0_nimxahen91 ((NU8)IL64(59))
#define tkTry_0_nimxahen91 ((NU8)IL64(60))
#define tkTuple_0_nimxahen91 ((NU8)IL64(61))
#define tkType_0_nimxahen91 ((NU8)IL64(62))
#define tkUsing_0_nimxahen91 ((NU8)IL64(63))
#define tkVar_0_nimxahen91 ((NU8)IL64(64))
#define tkWhen_0_nimxahen91 ((NU8)IL64(65))
#define tkWhile_0_nimxahen91 ((NU8)IL64(66))
#define tkXor_0_nimxahen91 ((NU8)IL64(67))
#define tkYield_0_nimxahen91 ((NU8)IL64(68))
#define tkIntLit_0_nimxahen91 ((NU8)IL64(69))
#define tkInt8Lit_0_nimxahen91 ((NU8)IL64(70))
#define tkInt16Lit_0_nimxahen91 ((NU8)IL64(71))
#define tkInt32Lit_0_nimxahen91 ((NU8)IL64(72))
#define tkInt64Lit_0_nimxahen91 ((NU8)IL64(73))
#define tkUIntLit_0_nimxahen91 ((NU8)IL64(74))
#define tkUInt8Lit_0_nimxahen91 ((NU8)IL64(75))
#define tkUInt16Lit_0_nimxahen91 ((NU8)IL64(76))
#define tkUInt32Lit_0_nimxahen91 ((NU8)IL64(77))
#define tkUInt64Lit_0_nimxahen91 ((NU8)IL64(78))
#define tkFloatLit_0_nimxahen91 ((NU8)IL64(79))
#define tkFloat32Lit_0_nimxahen91 ((NU8)IL64(80))
#define tkFloat64Lit_0_nimxahen91 ((NU8)IL64(81))
#define tkFloat128Lit_0_nimxahen91 ((NU8)IL64(82))
#define tkStrLit_0_nimxahen91 ((NU8)IL64(83))
#define tkRStrLit_0_nimxahen91 ((NU8)IL64(84))
#define tkTripleStrLit_0_nimxahen91 ((NU8)IL64(85))
#define tkGStrLit_0_nimxahen91 ((NU8)IL64(86))
#define tkGTripleStrLit_0_nimxahen91 ((NU8)IL64(87))
#define tkCharLit_0_nimxahen91 ((NU8)IL64(88))
#define tkCustomLit_0_nimxahen91 ((NU8)IL64(89))
#define tkParLe_0_nimxahen91 ((NU8)IL64(90))
#define tkParRi_0_nimxahen91 ((NU8)IL64(91))
#define tkBracketLe_0_nimxahen91 ((NU8)IL64(92))
#define tkBracketRi_0_nimxahen91 ((NU8)IL64(93))
#define tkCurlyLe_0_nimxahen91 ((NU8)IL64(94))
#define tkCurlyRi_0_nimxahen91 ((NU8)IL64(95))
#define tkBracketDotLe_0_nimxahen91 ((NU8)IL64(96))
#define tkBracketDotRi_0_nimxahen91 ((NU8)IL64(97))
#define tkCurlyDotLe_0_nimxahen91 ((NU8)IL64(98))
#define tkCurlyDotRi_0_nimxahen91 ((NU8)IL64(99))
#define tkParDotLe_0_nimxahen91 ((NU8)IL64(100))
#define tkParDotRi_0_nimxahen91 ((NU8)IL64(101))
#define tkComma_0_nimxahen91 ((NU8)IL64(102))
#define tkSemiColon_0_nimxahen91 ((NU8)IL64(103))
#define tkColon_0_nimxahen91 ((NU8)IL64(104))
#define tkColonColon_0_nimxahen91 ((NU8)IL64(105))
#define tkEquals_0_nimxahen91 ((NU8)IL64(106))
#define tkDot_0_nimxahen91 ((NU8)IL64(107))
#define tkDotDot_0_nimxahen91 ((NU8)IL64(108))
#define tkBracketLeColon_0_nimxahen91 ((NU8)IL64(109))
#define tkOpr_0_nimxahen91 ((NU8)IL64(110))
#define tkComment_0_nimxahen91 ((NU8)IL64(111))
#define tkAccent_0_nimxahen91 ((NU8)IL64(112))
typedef struct Token_0_nimxahen91{
  TokKind_0_nimxahen91 kind_0;
  string_0_sysvq0asl s_0;
  NI32 indent_0;
  NU8 spacing_0;
  NI32 line_0;
  NI32 col_0;
  NI32 base_0;
  NI32 suffixPos_0;
  NI64 iNumber_0;}
Token_0_nimxahen91;
typedef struct seq_0_Ioxgwwi1_linkjwbig{
  NI64 len_0;
  LinkedToken_0_linkjwbig** data_0;}
seq_0_Ioxgwwi1_linkjwbig;
typedef struct Arena_0_linkjwbig{
  seq_0_Ioxgwwi1_linkjwbig blocks_0;
  NI64 used_0;}
Arena_0_linkjwbig;
typedef struct seq_0_Ift2sne_par4jb8421{
  NI64 len_0;
  NI32* data_0;}
seq_0_Ift2sne_par4jb8421;
typedef NU16 NiflerKind_0_nif9mf2fj1;

#define None_0_nif9mf2fj1 ((NU16)IL64(0))
#define ErrL_0_nif9mf2fj1 ((NU16)IL64(1))
#define SufL_0_nif9mf2fj1 ((NU16)IL64(2))
#define AtL_0_nif9mf2fj1 ((NU16)IL64(3))
#define DerefL_0_nif9mf2fj1 ((NU16)IL64(4))
#define DotL_0_nif9mf2fj1 ((NU16)IL64(5))
#define ParL_0_nif9mf2fj1 ((NU16)IL64(7))
#define AddrL_0_nif9mf2fj1 ((NU16)IL64(8))
#define NilL_0_nif9mf2fj1 ((NU16)IL64(9))
#define OconstrL_0_nif9mf2fj1 ((NU16)IL64(25))
#define BracketL_0_nif9mf2fj1 ((NU16)IL64(27))
#define CurlyL_0_nif9mf2fj1 ((NU16)IL64(28))
#define CurlyatL_0_nif9mf2fj1 ((NU16)IL64(29))
#define KvL_0_nif9mf2fj1 ((NU16)IL64(30))
#define VvL_0_nif9mf2fj1 ((NU16)IL64(31))
#define CastL_0_nif9mf2fj1 ((NU16)IL64(48))
#define CallL_0_nif9mf2fj1 ((NU16)IL64(50))
#define CmdL_0_nif9mf2fj1 ((NU16)IL64(51))
#define RangesL_0_nif9mf2fj1 ((NU16)IL64(53))
#define VarL_0_nif9mf2fj1 ((NU16)IL64(56))
#define ParamL_0_nif9mf2fj1 ((NU16)IL64(57))
#define ConstL_0_nif9mf2fj1 ((NU16)IL64(58))
#define LetL_0_nif9mf2fj1 ((NU16)IL64(62))
#define TypevarL_0_nif9mf2fj1 ((NU16)IL64(65))
#define EfldL_0_nif9mf2fj1 ((NU16)IL64(68))
#define FldL_0_nif9mf2fj1 ((NU16)IL64(69))
#define ProcL_0_nif9mf2fj1 ((NU16)IL64(71))
#define FuncL_0_nif9mf2fj1 ((NU16)IL64(72))
#define IteratorL_0_nif9mf2fj1 ((NU16)IL64(73))
#define ConverterL_0_nif9mf2fj1 ((NU16)IL64(74))
#define MethodL_0_nif9mf2fj1 ((NU16)IL64(75))
#define MacroL_0_nif9mf2fj1 ((NU16)IL64(76))
#define TemplateL_0_nif9mf2fj1 ((NU16)IL64(77))
#define TypeL_0_nif9mf2fj1 ((NU16)IL64(78))
#define BlockL_0_nif9mf2fj1 ((NU16)IL64(79))
#define AsgnL_0_nif9mf2fj1 ((NU16)IL64(84))
#define IfL_0_nif9mf2fj1 ((NU16)IL64(87))
#define WhenL_0_nif9mf2fj1 ((NU16)IL64(88))
#define ElifL_0_nif9mf2fj1 ((NU16)IL64(89))
#define ElseL_0_nif9mf2fj1 ((NU16)IL64(90))
#define TypevarsL_0_nif9mf2fj1 ((NU16)IL64(91))
#define BreakL_0_nif9mf2fj1 ((NU16)IL64(92))
#define ContinueL_0_nif9mf2fj1 ((NU16)IL64(93))
#define ForL_0_nif9mf2fj1 ((NU16)IL64(94))
#define WhileL_0_nif9mf2fj1 ((NU16)IL64(95))
#define CaseL_0_nif9mf2fj1 ((NU16)IL64(97))
#define OfL_0_nif9mf2fj1 ((NU16)IL64(98))
#define RetL_0_nif9mf2fj1 ((NU16)IL64(101))
#define YldL_0_nif9mf2fj1 ((NU16)IL64(102))
#define StmtsL_0_nif9mf2fj1 ((NU16)IL64(103))
#define ParamsL_0_nif9mf2fj1 ((NU16)IL64(104))
#define ObjectL_0_nif9mf2fj1 ((NU16)IL64(106))
#define EnumL_0_nif9mf2fj1 ((NU16)IL64(107))
#define ProctypeL_0_nif9mf2fj1 ((NU16)IL64(108))
#define PtrL_0_nif9mf2fj1 ((NU16)IL64(119))
#define PragmasL_0_nif9mf2fj1 ((NU16)IL64(140))
#define PragmaxL_0_nif9mf2fj1 ((NU16)IL64(141))
#define IncludeL_0_nif9mf2fj1 ((NU16)IL64(150))
#define ImportL_0_nif9mf2fj1 ((NU16)IL64(151))
#define ImportasL_0_nif9mf2fj1 ((NU16)IL64(152))
#define FromimportL_0_nif9mf2fj1 ((NU16)IL64(153))
#define ImportexceptL_0_nif9mf2fj1 ((NU16)IL64(154))
#define ExportL_0_nif9mf2fj1 ((NU16)IL64(155))
#define ExportexceptL_0_nif9mf2fj1 ((NU16)IL64(157))
#define CommentL_0_nif9mf2fj1 ((NU16)IL64(158))
#define DiscardL_0_nif9mf2fj1 ((NU16)IL64(159))
#define TryL_0_nif9mf2fj1 ((NU16)IL64(160))
#define RaiseL_0_nif9mf2fj1 ((NU16)IL64(161))
#define StaticL_0_nif9mf2fj1 ((NU16)IL64(165))
#define UnpackflatL_0_nif9mf2fj1 ((NU16)IL64(179))
#define UnpacktupL_0_nif9mf2fj1 ((NU16)IL64(180))
#define UnpackdeclL_0_nif9mf2fj1 ((NU16)IL64(183))
#define ExceptL_0_nif9mf2fj1 ((NU16)IL64(184))
#define FinL_0_nif9mf2fj1 ((NU16)IL64(185))
#define TupleL_0_nif9mf2fj1 ((NU16)IL64(186))
#define RefL_0_nif9mf2fj1 ((NU16)IL64(190))
#define MutL_0_nif9mf2fj1 ((NU16)IL64(191))
#define OutL_0_nif9mf2fj1 ((NU16)IL64(192))
#define ConceptL_0_nif9mf2fj1 ((NU16)IL64(197))
#define DistinctL_0_nif9mf2fj1 ((NU16)IL64(198))
#define ItertypeL_0_nif9mf2fj1 ((NU16)IL64(199))
#define QQuotedL_0_nif9mf2fj1 ((NU16)IL64(242))
#define TupL_0_nif9mf2fj1 ((NU16)IL64(248))
#define TabconstrL_0_nif9mf2fj1 ((NU16)IL64(251))
#define CallstrlitL_0_nif9mf2fj1 ((NU16)IL64(256))
#define InfixL_0_nif9mf2fj1 ((NU16)IL64(257))
#define PrefixL_0_nif9mf2fj1 ((NU16)IL64(258))
#define TypeofL_0_nif9mf2fj1 ((NU16)IL64(270))
#define ExprL_0_nif9mf2fj1 ((NU16)IL64(283))
#define DoL_0_nif9mf2fj1 ((NU16)IL64(284))
#define StaticstmtL_0_nif9mf2fj1 ((NU16)IL64(306))
#define BindL_0_nif9mf2fj1 ((NU16)IL64(307))
#define MixinL_0_nif9mf2fj1 ((NU16)IL64(308))
#define UsingL_0_nif9mf2fj1 ((NU16)IL64(309))
#define AsmL_0_nif9mf2fj1 ((NU16)IL64(310))
#define DeferL_0_nif9mf2fj1 ((NU16)IL64(311))
typedef struct seq_0_Iw27jdf_par4jb8421{
  NI64 len_0;
  NiflerKind_0_nif9mf2fj1* data_0;}
seq_0_Iw27jdf_par4jb8421;
typedef struct seq_0_I7lry08_nif3d7mll1{
  NI64 len_0;
  NifLineInfo_0_nif0bno621* data_0;}
seq_0_I7lry08_nif3d7mll1;
typedef struct seq_0_Iflf8jf1_con0ljxz8{
  NI64 len_0;
  NB8* data_0;}
seq_0_Iflf8jf1_con0ljxz8;
typedef struct Parser_0_par4jb8421{
  Lexer_0_nimxahen91 lex_0;
  Token_0_nimxahen91 tok_0;
  Arena_0_linkjwbig arena_0;
  LinkedToken_0_linkjwbig* first_0;
  LinkedToken_0_linkjwbig* last_0;
  NU32 file_0;
  NI32 currInd_0;
  seq_0_Ift2sne_par4jb8421 indStack_0;
  NI64 inPragma_0;
  TokKind_0_nimxahen91 prevKind_0;
  NB8 filterFailed_0;
  NI64 prevEndLine_0;
  NI64 prevEndCol_0;
  NI64 inSemiStmtList_0;
  OptSigs_0_par4jb8421 sigs_0;
  seq_0_Iw27jdf_par4jb8421 sections_0;
  seq_0_I7lry08_nif3d7mll1 infos_0;
  seq_0_Iflf8jf1_con0ljxz8 wrapFields_0;
  X60Qt_0_IArefSX50oolX2eX4fbjX2e0X2enif0bno621_linkjwbig* pool_0;
  X60Qt_0_IArefSX54agX50oolX2eX4fbjX2e0X2enif0bno621_nif0bno621* tags_0;
  NB8 failed_0;
  NI64 errLine_0;
  NI64 errCol_0;
  string_0_sysvq0asl errMsg_0;}
Parser_0_par4jb8421;
typedef struct seq_0_I0i8yi21_par4jb8421{
  NI64 len_0;
  LinkedToken_0_linkjwbig** data_0;}
seq_0_I0i8yi21_par4jb8421;
typedef struct openArray_0_Ig73pnk_alg6wab0a{
  string_0_sysvq0asl* a_0;
  NI64 len_0;}
openArray_0_Ig73pnk_alg6wab0a;
typedef struct HSlice_0_Itr7u5h1_par4jb8421{
  TokKind_0_nimxahen91 a_0;
  TokKind_0_nimxahen91 b_0;}
HSlice_0_Itr7u5h1_par4jb8421;
typedef struct openArray_0_Il9m3au1_par4jb8421{
  LinkedToken_0_linkjwbig** a_0;
  NI64 len_0;}
openArray_0_Il9m3au1_par4jb8421;
typedef struct seq_0_If70loa_nif0bno621{
  NI64 len_0;
  NU32* data_0;}
seq_0_If70loa_nif0bno621;
typedef struct BiTable_0_Ieutpr21_nif0bno621{
  seq_0_Ixdx2fh1_alg6wab0a vals_0;
  seq_0_If70loa_nif0bno621 keys_0;}
BiTable_0_Ieutpr21_nif0bno621;
typedef struct seq_0_Ifpndlw1_linkjwbig{
  NI64 len_0;
  NU32* data_0;}
seq_0_Ifpndlw1_linkjwbig;
typedef struct BiTable_0_I7k2a211_linkjwbig{
  seq_0_Ixdx2fh1_alg6wab0a vals_0;
  seq_0_Ifpndlw1_linkjwbig keys_0;}
BiTable_0_I7k2a211_linkjwbig;
typedef struct X60Qt_0_IAarrayAuS8ZS15_nim09iemr{
  NU8 a[IL64(15)];}
X60Qt_0_IAarrayAuS8ZS15_nim09iemr;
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
typedef struct Pool_Obj_0_nif0bno621{
  BiTable_0_I7k2a211_linkjwbig strings_0;
  BiTable_0_Is9z0wc_nif0bno621 symbols_0;
  BiTable_0_Ieutpr21_nif0bno621 filenames_0;}
Pool_Obj_0_nif0bno621;
typedef struct X60Qt_0_IArefSX50oolX2eX4fbjX2e0X2enif0bno621_linkjwbig{
  NI r_00;
  Pool_Obj_0_nif0bno621 d_00;}
X60Qt_0_IArefSX50oolX2eX4fbjX2e0X2enif0bno621_linkjwbig;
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
typedef struct LongString_0_sysvq0asl{
  NI64 fullLen_0;
  NI64 rc_0;
  NI64 capImpl_0;
  NC8 data_0[];}
LongString_0_sysvq0asl;
typedef struct LinkedToken_0_linkjwbig{
  NU32 payload_0;
  NifLineInfo_0_nif0bno621 info_0;
  NU64 wide_0;
  LinkedToken_0_linkjwbig* down_0;
  LinkedToken_0_linkjwbig* next_0;}
LinkedToken_0_linkjwbig;
typedef struct NifSymbol_0_nif0bno621{
  NU32 name_0;
  NI32 disamb_0;
  NU32 dedup_0;
  NU32 module_0;}
NifSymbol_0_nif0bno621;
extern N_NOINLINE void __attribute__((noreturn)) panic_0_sysvq0asl(string_0_sysvq0asl s_81);
extern LongString_0_sysvq0asl const strlit_0_I12772532834582577562_ans73xenm;
extern LongString_0_sysvq0asl const strlit_0_I7548690297617547839_ans73xenm;
extern void dealloc_1_sysvq0asl(void* p_28);
static inline void seqFenceExit_0_sysvq0asl(NB8 fenced_0);
static inline NI32* getQ_8_Ipcp5ri_par4jb8421(seq_0_Ift2sne_par4jb8421* s_44, NI64 i_20){
  if  ((!(i_20 < (*s_44).len_0))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
    );}
  ;
  if  ((!(IL64(0) <= i_20))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
    );}
  ;
  NI32* resultX60Qwres_0;
  {
    {
      resultX60Qwres_0 = (&(*(&(*s_44))).data_0[i_20]);
      returnLabelX60Qh_2453: ;}}
  return resultX60Qwres_0;}
void eQdestroy_1_Iv9ij5i1_par4jb8421(seq_0_Ift2sne_par4jb8421 s_154){
  if  ((!(s_154.data_0 == NIM_NIL))) {
    {
      NI64 i_57 = IL64(0);
      XC2QXB4Qlx_1: ;
      NB8 fenced_18;
      {
        {
          fenced_18 = NIM_FALSE;
          returnLabelX60Qh_3281: ;}}
      dealloc_1_sysvq0asl(((void*)((void*)s_154.data_0)));
      seqFenceExit_0_sysvq0asl(fenced_18);}}
  ;}
static inline void seqFenceExit_0_sysvq0asl(NB8 fenced_0){
  }
