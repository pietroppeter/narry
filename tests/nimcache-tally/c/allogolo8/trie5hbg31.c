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
typedef struct openArray_0_I6zi0dv_con0ljxz8{
  NU64* a_0;
  NI64 len_0;}
openArray_0_I6zi0dv_con0ljxz8;
typedef struct X60Qt_0_IAarrayAuS64ZS50_trie5hbg31{
  NU64 a[IL64(50)];}
X60Qt_0_IAarrayAuS64ZS50_trie5hbg31;
typedef struct X60Qt_0_IAarrayAfS64ZS13_spe4dhpe8{
  NF64 a[IL64(13)];}
X60Qt_0_IAarrayAfS64ZS13_spe4dhpe8;
typedef struct X60Qt_0_IAarrayAuS64ZS53_trie5hbg31{
  NU64 a[IL64(53)];}
X60Qt_0_IAarrayAuS64ZS53_trie5hbg31;
typedef struct X60Qt_0_IAtupleAfS64ZAfS64_coml2yl7h1{
  NF64 fld_0;
  NF64 fld_1;}
X60Qt_0_IAtupleAfS64ZAfS64_coml2yl7h1;
typedef struct X60Qt_0_IAtupleAiS64ZAfS64ZAfS64_trie5hbg31{
  NI64 fld_0;
  NF64 fld_1;
  NF64 fld_2;}
X60Qt_0_IAtupleAiS64ZAfS64ZAfS64_trie5hbg31;
typedef struct X60Qt_0_IAarrayAuS64ZS3_trie5hbg31{
  NU64 a[IL64(3)];}
X60Qt_0_IAarrayAuS64ZS3_trie5hbg31;
typedef struct X60Qt_0_IAarrayAuS64ZS12_trie5hbg31{
  NU64 a[IL64(12)];}
X60Qt_0_IAarrayAuS64ZS12_trie5hbg31;
typedef struct X60Qt_0_IAarrayAfS64ZS5_trie5hbg31{
  NF64 a[IL64(5)];}
X60Qt_0_IAarrayAfS64ZS5_trie5hbg31;
typedef struct X60Qt_0_IAarrayAfS64ZS11_tes7h07pm{
  NF64 a[IL64(11)];}
X60Qt_0_IAarrayAfS64ZS11_tes7h07pm;
typedef struct X60Qt_0_IAtupleAfS32ZAfS32_trie5hbg31{
  NF32 fld_0;
  NF32 fld_1;}
X60Qt_0_IAtupleAfS32ZAfS32_trie5hbg31;
static inline X60Qt_0_IAarrayAuS64ZS53_trie5hbg31 default_25_Ipgyqub_trie5hbg31(void);
static inline X60Qt_0_IAarrayAuS64ZS12_trie5hbg31 default_25_Igtkljh1_trie5hbg31(void);
static inline void copyMem_0_sysvq0asl(void* dest_8, void* src_5, NI64 size_6);
static inline void plusQeQ_1_Isxb0rs1_exphgqim9(NF64* x_27, NF64 y_7);
static inline NI64 nimIcheckB(NI64 i_22, NI64 b_27);
extern N_NOINLINE void raiseIndexError3_0_Ice8haj1_sysvq0asl(NI64 i_81, NI64 a_106, NI64 b_48);
X60Qt_0_IAarrayAuS64ZS50_trie5hbg31 const IPIO2_0_trie5hbg31 = {
  .a = {
    ((NU64)10680707ull), ((NU64)7228996ull), ((NU64)1387004ull), ((NU64)2578385ull), ((NU64)16069853ull), ((NU64)12639074ull), ((NU64)9804092ull), ((NU64)4427841ull), ((NU64)16666979ull), ((NU64)11263675ull), ((NU64)12935607ull), ((NU64)2387514ull), ((NU64)4345298ull), ((NU64)14681673ull), ((NU64)3074569ull), ((NU64)13734428ull), ((NU64)16653803ull), ((NU64)1880361ull), ((NU64)10960616ull), ((NU64)8533493ull), ((NU64)3062596ull), ((NU64)8710556ull), ((NU64)7349940ull), ((NU64)6258241ull), ((NU64)3772886ull), ((NU64)3769171ull), ((NU64)3798172ull), ((NU64)8675211ull), ((NU64)12450088ull), ((NU64)3874808ull), ((NU64)9961438ull), ((NU64)366607ull), ((NU64)15675153ull), ((NU64)9132554ull), ((NU64)7151469ull), ((NU64)3571407ull), ((NU64)2607881ull), ((NU64)12013382ull), ((NU64)4155038ull), ((NU64)6285869ull), ((NU64)7677882ull), ((NU64)13102053ull), ((NU64)15825725ull), ((NU64)473591ull), ((NU64)9065106ull), ((NU64)15363067ull), ((NU64)6271263ull), ((NU64)9264392ull), ((NU64)5636912ull), ((NU64)4652155ull)}}
;
X60Qt_0_IAarrayAfS64ZS13_spe4dhpe8 const T_0_trie5hbg31 = {
  .a = {
    0.3333333333333341, 0.13333333333320124, 0.05396825397622605, 0.021869488294859542, 0.0088632398235993, 0.0035920791075913124, 0.0014562094543252903, 0.0005880412408202641, 0.0002464631348184699, 0.00007817944429395571, 0.00007140724913826082, -0.000018558637485527546, 0.00002590730518636337}}
;
X60Qt_0_IAarrayAfS64ZS5_trie5hbg31 const ATANHI_0_trie5hbg31 = {
  .a = {
    0.0, 0.4636476090008061, 0.7853981633974483, 0.982793723247329, 1.5707963267948966}}
;
X60Qt_0_IAarrayAfS64ZS5_trie5hbg31 const ATANLO_0_trie5hbg31 = {
  .a = {
    0.0, 2.2698777452961687e-17, 3.061616997868383e-17, 1.3903311031230998e-17, 6.123233995736766e-17}}
;
X60Qt_0_IAarrayAfS64ZS5_trie5hbg31 const MP_0_trie5hbg31 = {
  .a = {
    1.0, 2.0, 1.0, 1.0, 0.0}}
;
X60Qt_0_IAarrayAfS64ZS5_trie5hbg31 const MQQ_0_trie5hbg31 = {
  .a = {
    0.0, -1.0, -1.0, -1.5, -1.0}}
;
X60Qt_0_IAarrayAfS64ZS5_trie5hbg31 const MR_0_trie5hbg31 = {
  .a = {
    0.0, 1.0, 1.0, 1.5, 1.0}}
;
X60Qt_0_IAarrayAfS64ZS5_trie5hbg31 const MS_0_trie5hbg31 = {
  .a = {
    1.0, 2.0, 1.0, 1.0, 0.0}}
;
X60Qt_0_IAarrayAfS64ZS11_tes7h07pm const AT_0_trie5hbg31 = {
  .a = {
    0.3333333333333293, -0.19999999999876483, 0.14285714272503466, -0.11111110405462356, 0.09090887133436507, -0.0769187620504483, 0.06661073137387531, -0.058335701337905735, 0.049768779946159324, -0.036531572744216916, 0.016285820115365782}}
;
static inline NB8 isNan64_0_trie5hbg31(NF64 x_0){
  NB8 result_0;
  NU64 X60Qxc_0;
  copyMem_0_sysvq0asl((&X60Qxc_0), (&x_0), sizeof(NU64));
  NU64 bits_1 = X60Qxc_0;
  NB8 X60Qx_0;
  if  (((NU64)(((NU64)(bits_1 >> IL64(52))) & ((NU64)2047ull))) == ((NU64)2047ull)) {
    {
      X60Qx_0 = (!(((NU64)(bits_1 & ((NU64)4503599627370495ull))) == ((NU64)0ull)));}}
  else {
    {
      X60Qx_0 = NIM_FALSE;}}
  ;
  result_0 = X60Qx_0;
  return result_0;}
static inline NB8 isInf64_0_trie5hbg31(NF64 x_1){
  NB8 result_1;
  NU64 X60Qxc_1;
  copyMem_0_sysvq0asl((&X60Qxc_1), (&x_1), sizeof(NU64));
  result_1 = (((NU64)(X60Qxc_1 & ((NU64)9223372036854775807ull))) == ((NU64)9218868437227405312ull));
  return result_1;}
static inline NB8 signBit64_0_trie5hbg31(NF64 x_2){
  NB8 result_2;
  NU64 X60Qxc_2;
  copyMem_0_sysvq0asl((&X60Qxc_2), (&x_2), sizeof(NU64));
  result_2 = (!(((NU64)(X60Qxc_2 >> IL64(63))) == ((NU64)0ull)));
  return result_2;}
NF64 kernelSin_0_trie5hbg31(NF64 x_3, NF64 y_0, NI64 iy_0){
  NF64 result_3;
  NF64 z_1 = ((NF64)(x_3 * x_3));
  NF64 w_0 = ((NF64)(z_1 * z_1));
  NF64 r_0 = ((NF64)(((NF64)(0.00833333333332249 + ((NF64)(z_1 * ((NF64)(-0.0001984126982985795 + ((NF64)(z_1 * 0.0000027557313707070068)))))))) + ((NF64)(((NF64)(z_1 * w_0)) * ((NF64)(-2.5050760253406863e-8 + ((NF64)(z_1 * 1.58969099521155e-10))))))));
  NF64 v_0 = ((NF64)(z_1 * x_3));
  NF64 X60Qx_1;
  if  (iy_0 == IL64(0)) {
    {
      X60Qx_1 = ((NF64)(x_3 + ((NF64)(v_0 * ((NF64)(-0.16666666666666632 + ((NF64)(z_1 * r_0))))))));}}
  else {
    {
      X60Qx_1 = ((NF64)(x_3 - ((NF64)(((NF64)(((NF64)(z_1 * ((NF64)(((NF64)(0.5 * y_0)) - ((NF64)(v_0 * r_0)))))) - y_0)) - ((NF64)(v_0 * -0.16666666666666632))))));}}
  ;
  result_3 = X60Qx_1;
  return result_3;}
NF64 kernelCos_0_trie5hbg31(NF64 x_4, NF64 y_1){
  NF64 result_4;
  NF64 z_2 = ((NF64)(x_4 * x_4));
  NF64 w_1 = ((NF64)(z_2 * z_2));
  NF64 r_1 = ((NF64)(((NF64)(z_2 * ((NF64)(0.0416666666666666 + ((NF64)(z_2 * ((NF64)(-0.001388888888887411 + ((NF64)(z_2 * 0.00002480158728947673)))))))))) + ((NF64)(((NF64)(w_1 * w_1)) * ((NF64)(-0.00000027557314351390663 + ((NF64)(z_2 * ((NF64)(2.087572321298175e-9 + ((NF64)(z_2 * -1.1359647557788195e-11))))))))))));
  NF64 hz_0 = ((NF64)(0.5 * z_2));
  w_1 = ((NF64)(1.0 - hz_0));
  result_4 = ((NF64)(w_1 + ((NF64)(((NF64)(((NF64)(1.0 - w_1)) - hz_0)) + ((NF64)(((NF64)(z_2 * r_1)) - ((NF64)(x_4 * y_1))))))));
  return result_4;}
static inline NF64 withLowWordZero_0_trie5hbg31(NF64 x_5){
  NF64 result_5;
  NU64 X60Qxc_3;
  copyMem_0_sysvq0asl((&X60Qxc_3), (&x_5), sizeof(NU64));
  NU64 X60Qxc_4 = ((NU64)(X60Qxc_3 & ((NU64)18446744069414584320ull)));
  NF64 X60Qxc_5;
  copyMem_0_sysvq0asl((&X60Qxc_5), (&X60Qxc_4), sizeof(NF64));
  result_5 = X60Qxc_5;
  return result_5;}
NF64 kernelTan_0_trie5hbg31(NF64 x0_0, NF64 y0_0, NI64 iy_1){
  NF64 result_6;
  NF64 x_33 = x0_0;
  NF64 y_5 = y0_0;
  NU64 X60Qxc_6;
  copyMem_0_sysvq0asl((&X60Qxc_6), (&x_33), sizeof(NU64));
  NI32 hx_0 = ((NI32)((NU32)((NU64)(X60Qxc_6 >> IL64(32)))));
  NI32 ix_0 = ((NI32)(hx_0 & ((NI32)IL64(2147483647))));
  NB8 big_0 = (((NI32)IL64(1072010280)) <= ix_0);
  if  (big_0) {
    {
      if  (hx_0 < ((NI32)IL64(0))) {
        {
          x_33 = ((NF64)- x_33);
          y_5 = ((NF64)- y_5);}}
      ;
      x_33 = ((NF64)(((NF64)(0.7853981633974483 - x_33)) + ((NF64)(3.061616997868383e-17 - y_5))));
      y_5 = 0.0;}}
  ;
  NF64 z_3 = ((NF64)(x_33 * x_33));
  NF64 w_2 = ((NF64)(z_3 * z_3));
  NF64 r_2 = ((NF64)(T_0_trie5hbg31.a[IL64(1)] + ((NF64)(w_2 * ((NF64)(T_0_trie5hbg31.a[IL64(3)] + ((NF64)(w_2 * ((NF64)(T_0_trie5hbg31.a[IL64(5)] + ((NF64)(w_2 * ((NF64)(T_0_trie5hbg31.a[IL64(7)] + ((NF64)(w_2 * ((NF64)(T_0_trie5hbg31.a[IL64(9)] + ((NF64)(w_2 * T_0_trie5hbg31.a[IL64(11)]))))))))))))))))))));
  NF64 v_1 = ((NF64)(z_3 * ((NF64)(T_0_trie5hbg31.a[IL64(2)] + ((NF64)(w_2 * ((NF64)(T_0_trie5hbg31.a[IL64(4)] + ((NF64)(w_2 * ((NF64)(T_0_trie5hbg31.a[IL64(6)] + ((NF64)(w_2 * ((NF64)(T_0_trie5hbg31.a[IL64(8)] + ((NF64)(w_2 * ((NF64)(T_0_trie5hbg31.a[IL64(10)] + ((NF64)(w_2 * T_0_trie5hbg31.a[IL64(12)]))))))))))))))))))))));
  NF64 s_0 = ((NF64)(z_3 * x_33));
  r_2 = ((NF64)(y_5 + ((NF64)(z_3 * ((NF64)(((NF64)(s_0 * ((NF64)(r_2 + v_1)))) + y_5))))));
  plusQeQ_1_Isxb0rs1_exphgqim9((&r_2), ((NF64)(T_0_trie5hbg31.a[IL64(0)] * s_0)));
  w_2 = ((NF64)(x_33 + r_2));
  if  (big_0) {
    {
      v_1 = ((NF64)iy_1);
      NF64 sgn_0 = ((NF64)((NI32)(((NI32)IL64(1)) - ((NI32)(((NI32)(((NI32)hx_0) >> ((NU32)IL64(30)))) & ((NI32)IL64(2)))))));
      result_6 = ((NF64)(sgn_0 * ((NF64)(v_1 - ((NF64)(2.0 * ((NF64)(x_33 - ((NF64)(((NF64)(((NF64)(w_2 * w_2)) / ((NF64)(w_2 + v_1)))) - r_2))))))))));
      return result_6;}}
  ;
  if  (iy_1 == IL64(1)) {
    {
      return w_2;}}
  ;
  z_3 = withLowWordZero_0_trie5hbg31(w_2);
  v_1 = ((NF64)(r_2 - ((NF64)(z_3 - x_33))));
  NF64 a_4 = ((NF64)(-1.0 / w_2));
  NF64 t_0 = withLowWordZero_0_trie5hbg31(a_4);
  s_0 = ((NF64)(1.0 + ((NF64)(t_0 * z_3))));
  result_6 = ((NF64)(t_0 + ((NF64)(a_4 * ((NF64)(s_0 + ((NF64)(t_0 * v_1))))))));
  return result_6;}
static inline NU64 productBit_0_trie5hbg31(X60Qt_0_IAarrayAuS64ZS53_trie5hbg31* a_0, NI64 bit_0){
  NU64 result_7;
  if  (bit_0 < IL64(0)) {
    goto XC2QXB4Qct_1;}
  ;
  XC2QXB4Qcz_3: ;
  if  ((!(((NI64)(IL64(53) * IL64(24))) <= bit_0))) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qct_1: ;
  {
    return ((NU64)0ull);}
  XC2QXB4Qce_2: ;
  result_7 = ((NU64)(((NU64)((*a_0).a[((NI)((NI64)(bit_0 / IL64(24))))] >> ((NI64)(bit_0 % IL64(24))))) & ((NU64)1ull)));
  return result_7;}
X60Qt_0_IAtupleAfS64ZAfS64_coml2yl7h1 fractionValue_0_trie5hbg31(X60Qt_0_IAarrayAuS64ZS53_trie5hbg31* a_1, NI64 bits_0){
  X60Qt_0_IAtupleAfS64ZAfS64_coml2yl7h1 result_8;
  NI64 lz_0 = IL64(0);
  while  (NIM_TRUE) {
    if  ((!(lz_0 < IL64(1000)))) {
      {
        goto X60QL_3;}}
    ;
    {
      NU64 X60Qx_4 = productBit_0_trie5hbg31((&(*a_1)), ((NI64)(((NI64)(bits_0 - IL64(1))) - lz_0)));
      if  (X60Qx_4 == ((NU64)0ull)) {
        {
          goto X60QL_2;}}
      ;}
    X60QL_3: ;
    goto XC2QXB4Qlx_1;
    X60QL_2: ;
    lz_0 = ((NI64)(lz_0 + IL64(1)));}
  XC2QXB4Qlx_1: ;
  if  (IL64(1000) <= lz_0) {
    {
      result_8 = (X60Qt_0_IAtupleAfS64ZAfS64_coml2yl7h1){
        .fld_0 = 0.0, .fld_1 = 0.0}
      ;
      return result_8;}}
  ;
  NU64 h_0 = ((NU64)0ull);
  NU64 l_0 = ((NU64)0ull);
  {
    NI64 X60Qlf_0 = IL64(0);
    NI64 X60Qlf_1 = IL64(53);
    NI64 X60Qii_0 = X60Qlf_0;
    if  (X60Qii_0 < X60Qlf_1) {
      while  (NIM_TRUE) {
        {
          {
            NU64 X60Qii_2 = productBit_0_trie5hbg31((&(*a_1)), ((NI64)(((NI64)(((NI64)(bits_0 - IL64(1))) - lz_0)) - X60Qii_0)));
            h_0 = ((NU64)(((NU64)(h_0 << IL64(1))) | X60Qii_2));}
          X60Qii_0 = ((NI64)(X60Qii_0 + IL64(1)));}
        if (!(X60Qii_0 < X60Qlf_1)) break;}}
    ;
    X60Qii_1: ;}
  XC2QXB4Qlx_3: ;
  {
    NI64 X60Qlf_3 = IL64(53);
    NI64 X60Qlf_4 = IL64(106);
    NI64 X60Qii_3 = X60Qlf_3;
    if  (X60Qii_3 < X60Qlf_4) {
      while  (NIM_TRUE) {
        {
          {
            NU64 X60Qii_5 = productBit_0_trie5hbg31((&(*a_1)), ((NI64)(((NI64)(((NI64)(bits_0 - IL64(1))) - lz_0)) - X60Qii_3)));
            l_0 = ((NU64)(((NU64)(l_0 << IL64(1))) | X60Qii_5));}
          X60Qii_3 = ((NI64)(X60Qii_3 + IL64(1)));}
        if (!(X60Qii_3 < X60Qlf_4)) break;}}
    ;
    X60Qii_4: ;}
  XC2QXB4Qlx_5: ;
  NU64 X60Qxc_7 = ((NU64)(((NU64)((NI64)(((NI64)(IL64(1023) - IL64(53))) - lz_0))) << IL64(52)));
  NF64 X60Qxc_8;
  copyMem_0_sysvq0asl((&X60Qxc_8), (&X60Qxc_7), sizeof(NF64));
  NF64 sh_0 = X60Qxc_8;
  NU64 X60Qxc_9 = ((NU64)(((NU64)((NI64)(((NI64)(IL64(1023) - IL64(106))) - lz_0))) << IL64(52)));
  NF64 X60Qxc_10;
  copyMem_0_sysvq0asl((&X60Qxc_10), (&X60Qxc_9), sizeof(NF64));
  NF64 sl_0 = X60Qxc_10;
  result_8 = (X60Qt_0_IAtupleAfS64ZAfS64_coml2yl7h1){
    .fld_0 = ((NF64)(((NF64)h_0) * sh_0)), .fld_1 = ((NF64)(((NF64)l_0) * sl_0))}
  ;
  return result_8;}
static inline X60Qt_0_IAtupleAfS64ZAfS64_coml2yl7h1 fracTimesPio2_0_trie5hbg31(NF64 fh_0, NF64 fl_0){
  X60Qt_0_IAtupleAfS64ZAfS64_coml2yl7h1 result_12;
  X60Qt_0_IAtupleAfS64ZAfS64_coml2yl7h1 X60Qtmptup_2;
  {
    {
      NF64 pX60Qh_14 = ((NF64)(fh_0 * 1.5707963267948966));
      X60Qt_0_IAtupleAfS64ZAfS64_coml2yl7h1 X60QtmptupX60Qh_15;
      {
        {
          NF64 cX60Qh_24 = ((NF64)(134217729.0 * fh_0));
          NF64 hiX60Qh_25 = ((NF64)(cX60Qh_24 - ((NF64)(cX60Qh_24 - fh_0))));
          X60QtmptupX60Qh_15 = (X60Qt_0_IAtupleAfS64ZAfS64_coml2yl7h1){
            .fld_0 = hiX60Qh_25, .fld_1 = ((NF64)(fh_0 - hiX60Qh_25))}
          ;
          returnLabelX60Qh_26: ;}}
      NF64 ahX60Qh_16 = X60QtmptupX60Qh_15.fld_0;
      NF64 alX60Qh_17 = X60QtmptupX60Qh_15.fld_1;
      X60Qt_0_IAtupleAfS64ZAfS64_coml2yl7h1 X60QtmptupX60Qh_18;
      {
        {
          NF64 cX60Qh_29 = ((NF64)(134217729.0 * 1.5707963267948966));
          NF64 hiX60Qh_30 = ((NF64)(cX60Qh_29 - ((NF64)(cX60Qh_29 - 1.5707963267948966))));
          X60QtmptupX60Qh_18 = (X60Qt_0_IAtupleAfS64ZAfS64_coml2yl7h1){
            .fld_0 = hiX60Qh_30, .fld_1 = ((NF64)(1.5707963267948966 - hiX60Qh_30))}
          ;
          returnLabelX60Qh_31: ;}}
      NF64 bhX60Qh_19 = X60QtmptupX60Qh_18.fld_0;
      NF64 blX60Qh_20 = X60QtmptupX60Qh_18.fld_1;
      X60Qtmptup_2 = (X60Qt_0_IAtupleAfS64ZAfS64_coml2yl7h1){
        .fld_0 = pX60Qh_14, .fld_1 = ((NF64)(((NF64)(((NF64)(((NF64)(((NF64)(ahX60Qh_16 * bhX60Qh_19)) - pX60Qh_14)) + ((NF64)(ahX60Qh_16 * blX60Qh_20)))) + ((NF64)(alX60Qh_17 * bhX60Qh_19)))) + ((NF64)(alX60Qh_17 * blX60Qh_20))))}
      ;
      returnLabelX60Qh_21: ;}}
  NF64 hp_0 = X60Qtmptup_2.fld_0;
  NF64 he_0 = X60Qtmptup_2.fld_1;
  NF64 t_1 = ((NF64)(he_0 + ((NF64)(((NF64)(fh_0 * 6.123233995736766e-17)) + ((NF64)(fl_0 * 1.5707963267948966))))));
  NF64 h_1 = ((NF64)(hp_0 + t_1));
  NF64 l_1 = ((NF64)(t_1 - ((NF64)(h_1 - hp_0))));
  result_12 = (X60Qt_0_IAtupleAfS64ZAfS64_coml2yl7h1){
    .fld_0 = h_1, .fld_1 = l_1}
  ;
  return result_12;}
X60Qt_0_IAtupleAiS64ZAfS64ZAfS64_trie5hbg31 largeReduceExact_0_trie5hbg31(NF64 x_6){
  X60Qt_0_IAtupleAiS64ZAfS64ZAfS64_trie5hbg31 result_13;
  NU64 X60Qxc_11;
  copyMem_0_sysvq0asl((&X60Qxc_11), (&x_6), sizeof(NU64));
  NU64 raw_0 = ((NU64)(X60Qxc_11 & ((NU64)9223372036854775807ull)));
  NI64 exponent_0 = ((NI64)(((NI64)((NU64)(((NU64)(raw_0 >> IL64(52))) & ((NU64)2047ull)))) - IL64(1023)));
  NU64 significand_0 = ((NU64)(((NU64)(raw_0 & ((NU64)4503599627370495ull))) | ((NU64)(((NU64)1ull) << IL64(52)))));
  X60Qt_0_IAarrayAuS64ZS3_trie5hbg31 m_0 = (X60Qt_0_IAarrayAuS64ZS3_trie5hbg31){
    .a = {
      ((NU64)(significand_0 & ((NU64)16777215ull))), ((NU64)(((NU64)(significand_0 >> IL64(24))) & ((NU64)16777215ull))), ((NU64)(significand_0 >> IL64(48)))}}
  ;
  X60Qt_0_IAarrayAuS64ZS53_trie5hbg31 p_1 = default_25_Ipgyqub_trie5hbg31();
  {
    NI64 X60Qlf_6 = IL64(0);
    NI64 X60Qlf_7 = IL64(50);
    NI64 X60Qii_6 = X60Qlf_6;
    if  (X60Qii_6 < X60Qlf_7) {
      while  (NIM_TRUE) {
        {
          {
            {
              NI64 X60Qlf_9 = IL64(0);
              NI64 X60Qlf_10 = IL64(3);
              NI64 X60Qii_10 = X60Qlf_9;
              if  (X60Qii_10 < X60Qlf_10) {
                while  (NIM_TRUE) {
                  {
                    {
                      NU64* X60Qdesugar_0 = (&p_1.a[((NI)((NI64)(((NI64)(IL64(49) - X60Qii_6)) + X60Qii_10)))]);
                      (*X60Qdesugar_0) = ((NU64)((*X60Qdesugar_0) + ((NU64)(IPIO2_0_trie5hbg31.a[((NI)X60Qii_6)] * m_0.a[((NI)X60Qii_10)]))));}
                    X60Qii_10 = ((NI64)(X60Qii_10 + IL64(1)));}
                  if (!(X60Qii_10 < X60Qlf_10)) break;}}
              ;
              X60Qii_11: ;}
            X60Qii_9: ;}
          X60Qii_6 = ((NI64)(X60Qii_6 + IL64(1)));}
        if (!(X60Qii_6 < X60Qlf_7)) break;}}
    ;
    X60Qii_7: ;}
  XC2QXB4Qlx_1: ;
  {
    NI64 X60Qlf_12 = IL64(0);
    NI64 X60Qlf_13 = IL64(52);
    NI64 X60Qii_12 = X60Qlf_12;
    if  (X60Qii_12 < X60Qlf_13) {
      while  (NIM_TRUE) {
        {
          {
            NU64 X60Qii_14 = ((NU64)(p_1.a[((NI)X60Qii_12)] >> IL64(24)));
            p_1.a[((NI)X60Qii_12)] = ((NU64)(p_1.a[((NI)X60Qii_12)] & ((NU64)16777215ull)));
            NU64* X60Qdesugar_1 = (&p_1.a[((NI)((NI64)(X60Qii_12 + IL64(1))))]);
            (*X60Qdesugar_1) = ((NU64)((*X60Qdesugar_1) + X60Qii_14));}
          X60Qii_12 = ((NI64)(X60Qii_12 + IL64(1)));}
        if (!(X60Qii_12 < X60Qlf_13)) break;}}
    ;
    X60Qii_13: ;}
  XC2QXB4Qlx_5: ;
  NI64 fractionBits_0 = ((NI64)(((NI64)(IL64(1200) + IL64(52))) - exponent_0));
  NI64 floorMod8_0 = IL64(0);
  {
    NI64 X60Qlf_15 = IL64(0);
    NI64 X60Qlf_16 = IL64(3);
    NI64 X60Qii_15 = X60Qlf_15;
    if  (X60Qii_15 < X60Qlf_16) {
      while  (NIM_TRUE) {
        {
          {
            NU64 X60Qii_17 = productBit_0_trie5hbg31((&p_1), ((NI64)(fractionBits_0 + X60Qii_15)));
            floorMod8_0 = ((NI64)(floorMod8_0 | ((NI64)(((NI64)X60Qii_17) << X60Qii_15))));}
          X60Qii_15 = ((NI64)(X60Qii_15 + IL64(1)));}
        if (!(X60Qii_15 < X60Qlf_16)) break;}}
    ;
    X60Qii_16: ;}
  XC2QXB4Qlx_7: ;
  NU64 X60Qx_8 = productBit_0_trie5hbg31((&p_1), ((NI64)(fractionBits_0 - IL64(1))));
  NB8 roundUp_0 = (!(X60Qx_8 == ((NU64)0ull)));
  X60Qt_0_IAarrayAuS64ZS53_trie5hbg31 fracLimbs_0 = p_1;
  if  (roundUp_0) {
    {
      NI64 whole_0 = ((NI64)(fractionBits_0 / IL64(24)));
      NI64 rem_0 = ((NI64)(fractionBits_0 % IL64(24)));
      {
        NI64 X60Qlf_18 = IL64(0);
        NI64 X60Qii_18 = X60Qlf_18;
        if  (X60Qii_18 < whole_0) {
          while  (NIM_TRUE) {
            {
              {
                NI X60Qdesugar_2 = nimIcheckB(((NI)X60Qii_18), IL64(52));
                NI X60Qdesugar_3 = nimIcheckB(((NI)X60Qii_18), IL64(52));
                fracLimbs_0.a[X60Qdesugar_2] = ((NU64)(((NU64)16777215ull) - fracLimbs_0.a[X60Qdesugar_3]));}
              X60Qii_18 = ((NI64)(X60Qii_18 + IL64(1)));}
            if (!(X60Qii_18 < whole_0)) break;}}
        ;
        X60Qii_19: ;}
      XC2QXB4Qlx_9: ;
      NU64 X60Qx_9;
      if  (rem_0 == IL64(0)) {
        {
          X60Qx_9 = ((NU64)0ull);}}
      else {
        {
          X60Qx_9 = ((NU64)(((NU64)(((NU64)1ull) << rem_0)) - ((NU64)1ull)));}}
      ;
      NU64 topMask_0 = X60Qx_9;
      if  (IL64(0) < rem_0) {
        {
          NI X60Qdesugar_4 = nimIcheckB(((NI)whole_0), IL64(52));
          NI X60Qdesugar_5 = nimIcheckB(((NI)whole_0), IL64(52));
          fracLimbs_0.a[X60Qdesugar_4] = ((NU64)(topMask_0 - ((NU64)(fracLimbs_0.a[X60Qdesugar_5] & topMask_0))));}}
      ;
      NU64 carry_1 = ((NU64)1ull);
      {
        NI64 X60Qlf_20 = IL64(0);
        NI64 X60Qii_20 = X60Qlf_20;
        if  (X60Qii_20 < whole_0) {
          while  (NIM_TRUE) {
            {
              {
                NI X60Qdesugar_6 = nimIcheckB(((NI)X60Qii_20), IL64(52));
                NU64 X60Qii_22 = ((NU64)(fracLimbs_0.a[X60Qdesugar_6] + carry_1));
                NI X60Qdesugar_7 = nimIcheckB(((NI)X60Qii_20), IL64(52));
                fracLimbs_0.a[X60Qdesugar_7] = ((NU64)(X60Qii_22 & ((NU64)16777215ull)));
                carry_1 = ((NU64)(X60Qii_22 >> IL64(24)));}
              X60Qii_20 = ((NI64)(X60Qii_20 + IL64(1)));}
            if (!(X60Qii_20 < whole_0)) break;}}
        ;
        X60Qii_21: ;}
      XC2QXB4Qlx_11: ;
      if  (IL64(0) < rem_0) {
        {
          NI X60Qdesugar_8 = nimIcheckB(((NI)whole_0), IL64(52));
          NI X60Qdesugar_9 = nimIcheckB(((NI)whole_0), IL64(52));
          fracLimbs_0.a[X60Qdesugar_8] = ((NU64)(((NU64)(fracLimbs_0.a[X60Qdesugar_9] + carry_1)) & topMask_0));}}
      ;
      floorMod8_0 = ((NI64)(((NI64)(floorMod8_0 + IL64(1))) & IL64(7)));}}
  ;
  X60Qt_0_IAtupleAfS64ZAfS64_coml2yl7h1 X60Qtmptup_3 = fractionValue_0_trie5hbg31((&fracLimbs_0), fractionBits_0);
  NF64 fh_1 = X60Qtmptup_3.fld_0;
  NF64 fl_1 = X60Qtmptup_3.fld_1;
  X60Qt_0_IAtupleAfS64ZAfS64_coml2yl7h1 X60Qtmptup_4 = fracTimesPio2_0_trie5hbg31(fh_1, fl_1);
  NF64 y0_1 = X60Qtmptup_4.fld_0;
  NF64 y1_0 = X60Qtmptup_4.fld_1;
  NI64 X60Qx_10;
  NB8 X60Qx_11 = signBit64_0_trie5hbg31(x_6);
  if  (X60Qx_11) {
    {
      X60Qx_10 = ((NI64)- floorMod8_0);}}
  else {
    {
      X60Qx_10 = floorMod8_0;}}
  ;
  NI64 n_0 = X60Qx_10;
  X60Qt_0_IAtupleAiS64ZAfS64ZAfS64_trie5hbg31 X60Qx_12;
  NB8 X60Qx_13 = signBit64_0_trie5hbg31(x_6);
  if  (X60Qx_13 != roundUp_0) {
    {
      X60Qx_12 = (X60Qt_0_IAtupleAiS64ZAfS64ZAfS64_trie5hbg31){
        .fld_0 = n_0, .fld_1 = ((NF64)- y0_1), .fld_2 = ((NF64)- y1_0)}
      ;}}
  else {
    {
      X60Qx_12 = (X60Qt_0_IAtupleAiS64ZAfS64ZAfS64_trie5hbg31){
        .fld_0 = n_0, .fld_1 = y0_1, .fld_2 = y1_0}
      ;}}
  ;
  result_13 = X60Qx_12;
  return result_13;}
X60Qt_0_IAtupleAiS64ZAfS64ZAfS64_trie5hbg31 largeReduce_0_trie5hbg31(NF64 x_7){
  X60Qt_0_IAtupleAiS64ZAfS64ZAfS64_trie5hbg31 result_14;
  NU64 X60Qxc_12;
  copyMem_0_sysvq0asl((&X60Qxc_12), (&x_7), sizeof(NU64));
  NU64 raw_1 = ((NU64)(X60Qxc_12 & ((NU64)9223372036854775807ull)));
  NI64 exponent_1 = ((NI64)(((NI64)((NU64)(((NU64)(raw_1 >> IL64(52))) & ((NU64)2047ull)))) - IL64(1023)));
  NU64 significand_1 = ((NU64)(((NU64)(raw_1 & ((NU64)4503599627370495ull))) | ((NU64)(((NU64)1ull) << IL64(52)))));
  NU64 m0_0 = ((NU64)(significand_1 & ((NU64)16777215ull)));
  NU64 m1_0 = ((NU64)(((NU64)(significand_1 >> IL64(24))) & ((NU64)16777215ull)));
  NU64 m2_0 = ((NU64)(significand_1 >> IL64(48)));
  NI64 fractionBits_1 = ((NI64)(((NI64)(IL64(1200) + IL64(52))) - exponent_1));
  NI64 qLimb_0 = ((NI64)(fractionBits_1 / IL64(24)));
  NI64 qRem_0 = ((NI64)(fractionBits_1 % IL64(24)));
  if  (qLimb_0 < IL64(12)) {
    {
      X60Qt_0_IAtupleAiS64ZAfS64ZAfS64_trie5hbg31 X60Qx_14 = largeReduceExact_0_trie5hbg31(x_7);
      return X60Qx_14;}}
  ;
  X60Qt_0_IAarrayAuS64ZS12_trie5hbg31 p_2 = default_25_Igtkljh1_trie5hbg31();
  {
    NI64 iLo_0 = ((NI64)(IL64(48) - qLimb_0));
    if  (iLo_0 < IL64(0)) {
      {
        iLo_0 = IL64(0);}}
    ;
    NI64 iHi_0 = ((NI64)(IL64(56) - qLimb_0));
    if  (IL64(49) < iHi_0) {
      {
        iHi_0 = IL64(49);}}
    ;
    {
      NI64 X60Qii_23 = iLo_0;
      if  (X60Qii_23 <= iHi_0) {
        while  (NIM_TRUE) {
          {
            {
              NI X60Qdesugar_10 = nimIcheckB(((NI)((NI64)(((NI64)(IL64(56) - qLimb_0)) - X60Qii_23))), IL64(11));
              p_2.a[X60Qdesugar_10] = ((NU64)(p_2.a[X60Qdesugar_10] + ((NU64)(IPIO2_0_trie5hbg31.a[((NI)X60Qii_23)] * m0_0))));}
            X60Qii_23 = ((NI64)(X60Qii_23 + IL64(1)));}
          if (!(X60Qii_23 <= iHi_0)) break;}}
      ;
      X60Qii_24: ;}
    XC2QXB4Qlx_2: ;
    iLo_0 = ((NI64)(IL64(49) - qLimb_0));
    if  (iLo_0 < IL64(0)) {
      {
        iLo_0 = IL64(0);}}
    ;
    iHi_0 = ((NI64)(IL64(57) - qLimb_0));
    if  (IL64(49) < iHi_0) {
      {
        iHi_0 = IL64(49);}}
    ;
    {
      NI64 X60Qii_25 = iLo_0;
      if  (X60Qii_25 <= iHi_0) {
        while  (NIM_TRUE) {
          {
            {
              NI X60Qdesugar_11 = nimIcheckB(((NI)((NI64)(((NI64)(IL64(57) - qLimb_0)) - X60Qii_25))), IL64(11));
              p_2.a[X60Qdesugar_11] = ((NU64)(p_2.a[X60Qdesugar_11] + ((NU64)(IPIO2_0_trie5hbg31.a[((NI)X60Qii_25)] * m1_0))));}
            X60Qii_25 = ((NI64)(X60Qii_25 + IL64(1)));}
          if (!(X60Qii_25 <= iHi_0)) break;}}
      ;
      X60Qii_26: ;}
    XC2QXB4Qlx_4: ;
    iLo_0 = ((NI64)(IL64(50) - qLimb_0));
    if  (iLo_0 < IL64(0)) {
      {
        iLo_0 = IL64(0);}}
    ;
    iHi_0 = ((NI64)(IL64(58) - qLimb_0));
    if  (IL64(49) < iHi_0) {
      {
        iHi_0 = IL64(49);}}
    ;
    NI64 i_9 = iLo_0;
    if  (((NI64)(i_9 + IL64(1))) <= iHi_0) {
      while  (NIM_TRUE) {
        {
          NI X60Qdesugar_12 = nimIcheckB(((NI)i_9), IL64(49));
          NI X60Qdesugar_13 = nimIcheckB(((NI)((NI64)(i_9 + IL64(1)))), IL64(49));
          NU64 pair_0 = ((NU64)(((NU64)(((NU64)(IPIO2_0_trie5hbg31.a[X60Qdesugar_12] << IL64(24))) | IPIO2_0_trie5hbg31.a[X60Qdesugar_13])) * m2_0));
          NI X60Qdesugar_14 = nimIcheckB(((NI)((NI64)(((NI64)(IL64(57) - qLimb_0)) - i_9))), IL64(11));
          p_2.a[X60Qdesugar_14] = ((NU64)(p_2.a[X60Qdesugar_14] + ((NU64)(pair_0 & ((NU64)16777215ull)))));
          NI X60Qdesugar_15 = nimIcheckB(((NI)((NI64)(((NI64)(IL64(58) - qLimb_0)) - i_9))), IL64(11));
          p_2.a[X60Qdesugar_15] = ((NU64)(p_2.a[X60Qdesugar_15] + ((NU64)(pair_0 >> IL64(24)))));
          i_9 = ((NI64)(i_9 + IL64(1)));
          i_9 = ((NI64)(i_9 + IL64(1)));}
        if (!(((NI64)(i_9 + IL64(1))) <= iHi_0)) break;}}
    ;
    XC2QXB4Qlx_6: ;
    if  (i_9 == iHi_0) {
      {
        NI X60Qdesugar_16 = nimIcheckB(((NI)((NI64)(((NI64)(IL64(58) - qLimb_0)) - i_9))), IL64(11));
        NI X60Qdesugar_17 = nimIcheckB(((NI)i_9), IL64(49));
        p_2.a[X60Qdesugar_16] = ((NU64)(p_2.a[X60Qdesugar_16] + ((NU64)(IPIO2_0_trie5hbg31.a[X60Qdesugar_17] * m2_0))));}}
    ;}
  {
    NI64 X60Qlf_24 = IL64(0);
    NI64 X60Qlf_25 = IL64(9);
    NI64 X60Qii_27 = X60Qlf_24;
    if  (X60Qii_27 < X60Qlf_25) {
      while  (NIM_TRUE) {
        {
          {
            NU64 X60Qii_29 = ((NU64)(p_2.a[((NI)X60Qii_27)] >> IL64(24)));
            p_2.a[((NI)X60Qii_27)] = ((NU64)(p_2.a[((NI)X60Qii_27)] & ((NU64)16777215ull)));
            NU64* X60Qdesugar_18 = (&p_2.a[((NI)((NI64)(X60Qii_27 + IL64(1))))]);
            (*X60Qdesugar_18) = ((NU64)((*X60Qdesugar_18) + X60Qii_29));}
          X60Qii_27 = ((NI64)(X60Qii_27 + IL64(1)));}
        if (!(X60Qii_27 < X60Qlf_25)) break;}}
    ;
    X60Qii_28: ;}
  XC2QXB4Qlx_8: ;
  NI64 quad_0 = ((NI64)((NU64)(((NU64)(((NU64)(p_2.a[IL64(7)] >> qRem_0)) | ((NU64)(p_2.a[IL64(8)] << ((NI64)(IL64(24) - qRem_0)))))) & ((NU64)7ull))));
  NU64 roundBit_0 = ((NU64)(((NU64)(((NU64)(((NU64)(p_2.a[IL64(7)] << ((NI64)(IL64(24) - qRem_0)))) | ((NU64)(p_2.a[IL64(6)] >> qRem_0)))) >> IL64(23))) & ((NU64)1ull)));
  {
    if  ((!(((NU64)(p_2.a[IL64(2)] >> IL64(2))) == ((NU64)4194303ull)))) {
      {
        goto XC2QXB4Qblk_10;}}
    ;
    if  ((!(p_2.a[IL64(3)] == ((NU64)16777215ull)))) {
      {
        goto XC2QXB4Qblk_10;}}
    ;
    if  ((!(p_2.a[IL64(4)] == ((NU64)16777215ull)))) {
      {
        goto XC2QXB4Qblk_10;}}
    ;
    if  ((!(p_2.a[IL64(5)] == ((NU64)16777215ull)))) {
      {
        goto XC2QXB4Qblk_10;}}
    ;
    if  ((!(p_2.a[IL64(6)] == ((NU64)16777215ull)))) {
      {
        goto XC2QXB4Qblk_10;}}
    ;
    if  (qRem_0 <= IL64(21)) {
      {
        NU64 m_1 = ((NU64)(((NU64)(((NU64)1ull) << ((NI64)(qRem_0 + IL64(3))))) - ((NU64)1ull)));
        if  ((!(((NU64)(p_2.a[IL64(7)] & m_1)) == m_1))) {
          {
            goto XC2QXB4Qblk_10;}}
        ;}}
    else {
      {
        if  ((!(p_2.a[IL64(7)] == ((NU64)16777215ull)))) {
          {
            goto XC2QXB4Qblk_10;}}
        ;
        NU64 m_2 = ((NU64)(((NU64)(((NU64)1ull) << ((NI64)(qRem_0 - IL64(21))))) - ((NU64)1ull)));
        if  ((!(((NU64)(p_2.a[IL64(8)] & m_2)) == m_2))) {
          {
            goto XC2QXB4Qblk_10;}}
        ;}}
    ;
    X60Qt_0_IAtupleAiS64ZAfS64ZAfS64_trie5hbg31 X60Qx_15 = largeReduceExact_0_trie5hbg31(x_7);
    return X60Qx_15;}
  XC2QXB4Qblk_10: ;
  NU64 lowMask_0 = ((NU64)(((NU64)(((NU64)1ull) << qRem_0)) - ((NU64)1ull)));
  p_2.a[IL64(7)] = ((NU64)(p_2.a[IL64(7)] & lowMask_0));
  NU64 a0_0 = ((NU64)(((NU64)(p_2.a[IL64(7)] << ((NI64)(IL64(24) - qRem_0)))) | ((NU64)(p_2.a[IL64(6)] >> qRem_0))));
  NU64 a1_0 = ((NU64)(((NU64)(((NU64)(p_2.a[IL64(6)] & lowMask_0)) << ((NI64)(IL64(24) - qRem_0)))) | ((NU64)(p_2.a[IL64(5)] >> qRem_0))));
  NU64 a2_0 = ((NU64)(((NU64)(((NU64)(p_2.a[IL64(5)] & lowMask_0)) << ((NI64)(IL64(24) - qRem_0)))) | ((NU64)(p_2.a[IL64(4)] >> qRem_0))));
  NU64 a3_0 = ((NU64)(((NU64)(((NU64)(p_2.a[IL64(4)] & lowMask_0)) << ((NI64)(IL64(24) - qRem_0)))) | ((NU64)(p_2.a[IL64(3)] >> qRem_0))));
  NU64 a4_0 = ((NU64)(((NU64)(((NU64)(p_2.a[IL64(3)] & lowMask_0)) << ((NI64)(IL64(24) - qRem_0)))) | ((NU64)(p_2.a[IL64(2)] >> qRem_0))));
  NU64 ruMask_0 = ((NU64)(((NU64)(((NU64)0ull) - roundBit_0)) & ((NU64)(((NU64)(((NU64)1ull) << IL64(53))) - ((NU64)1ull)))));
  NU64 h_2 = ((NU64)(((NU64)(((NU64)(((NU64)(a0_0 << IL64(29))) | ((NU64)(a1_0 << IL64(5))))) | ((NU64)(a2_0 >> IL64(19))))) ^ ruMask_0));
  NU64 l_2 = ((NU64)(((NU64)(((NU64)(((NU64)(((NU64)(a2_0 & ((NU64)524287ull))) << IL64(34))) | ((NU64)(a3_0 << IL64(10))))) | ((NU64)(a4_0 >> IL64(14))))) ^ ruMask_0));
  NI64 floorMod8_1 = ((NI64)(((NI64)(quad_0 + ((NI64)roundBit_0))) & IL64(7)));
  if  (h_2 < ((NU64)64ull)) {
    {
      X60Qt_0_IAtupleAiS64ZAfS64ZAfS64_trie5hbg31 X60Qx_16 = largeReduceExact_0_trie5hbg31(x_7);
      return X60Qx_16;}}
  ;
  NF64 fh_2 = ((NF64)(((NF64)h_2) * 1.1102230246251565e-16));
  NF64 fl_2 = ((NF64)(((NF64)l_2) * 1.232595164407831e-32));
  X60Qt_0_IAtupleAfS64ZAfS64_coml2yl7h1 X60Qtmptup_5 = fracTimesPio2_0_trie5hbg31(fh_2, fl_2);
  NF64 y0_2 = X60Qtmptup_5.fld_0;
  NF64 y1_1 = X60Qtmptup_5.fld_1;
  NI64 X60Qx_17;
  NB8 X60Qx_18 = signBit64_0_trie5hbg31(x_7);
  if  (X60Qx_18) {
    {
      X60Qx_17 = ((NI64)- floorMod8_1);}}
  else {
    {
      X60Qx_17 = floorMod8_1;}}
  ;
  NI64 n_1 = X60Qx_17;
  NU64 X60Qxc_13;
  copyMem_0_sysvq0asl((&X60Qxc_13), (&x_7), sizeof(NU64));
  NU64 flip_0 = ((NU64)(((NU64)(((NU64)(X60Qxc_13 >> IL64(63))) ^ roundBit_0)) << IL64(63)));
  NU64 X60Qxc_14;
  copyMem_0_sysvq0asl((&X60Qxc_14), (&y0_2), sizeof(NU64));
  NU64 X60Qxc_15 = ((NU64)(X60Qxc_14 ^ flip_0));
  NF64 X60Qxc_16;
  copyMem_0_sysvq0asl((&X60Qxc_16), (&X60Qxc_15), sizeof(NF64));
  NU64 X60Qxc_17;
  copyMem_0_sysvq0asl((&X60Qxc_17), (&y1_1), sizeof(NU64));
  NU64 X60Qxc_18 = ((NU64)(X60Qxc_17 ^ flip_0));
  NF64 X60Qxc_19;
  copyMem_0_sysvq0asl((&X60Qxc_19), (&X60Qxc_18), sizeof(NF64));
  result_14 = (X60Qt_0_IAtupleAiS64ZAfS64ZAfS64_trie5hbg31){
    .fld_0 = n_1, .fld_1 = X60Qxc_16, .fld_2 = X60Qxc_19}
  ;
  return result_14;}
static inline X60Qt_0_IAtupleAiS64ZAfS64ZAfS64_trie5hbg31 reduceQQuarter_0_trie5hbg31(NF64 x_8){
  X60Qt_0_IAtupleAiS64ZAfS64ZAfS64_trie5hbg31 result_16;
  NU64 X60Qxc_20;
  copyMem_0_sysvq0asl((&X60Qxc_20), (&x_8), sizeof(NU64));
  NU64 ax_0 = ((NU64)(X60Qxc_20 & ((NU64)9223372036854775807ull)));
  if  (((NU64)4726846647236308248ull) <= ax_0) {
    {
      X60Qt_0_IAtupleAiS64ZAfS64ZAfS64_trie5hbg31 X60Qx_19 = largeReduce_0_trie5hbg31(x_8);
      return X60Qx_19;}}
  ;
  if  (ax_0 < ((NU64)4605249457297304856ull)) {
    {
      result_16 = (X60Qt_0_IAtupleAiS64ZAfS64ZAfS64_trie5hbg31){
        .fld_0 = IL64(0), .fld_1 = x_8, .fld_2 = 0.0}
      ;
      return result_16;}}
  ;
  NF64 t_2 = ((NF64)(((NF64)(x_8 * 0.6366197723675814)) + 6755399441055744.0));
  NF64 nf_0 = ((NF64)(t_2 - 6755399441055744.0));
  NU64 X60Qxc_21;
  copyMem_0_sysvq0asl((&X60Qxc_21), (&t_2), sizeof(NU64));
  NI64 n_2 = ((NI64)((NI32)((NU32)X60Qxc_21)));
  NF64 y_7 = ((NF64)(x_8 - ((NF64)(nf_0 * 1.5707963109016418))));
  NF64 w_3 = ((NF64)(nf_0 * 1.5893254712295857e-8));
  NF64 r_3 = ((NF64)(y_7 - w_3));
  NF64 y1_2 = ((NF64)(((NF64)(y_7 - r_3)) - w_3));
  y_7 = r_3;
  w_3 = ((NF64)(nf_0 * 6.123233932053594e-17));
  r_3 = ((NF64)(y_7 - w_3));
  y1_2 = ((NF64)(y1_2 + ((NF64)(((NF64)(y_7 - r_3)) - w_3))));
  y_7 = r_3;
  w_3 = ((NF64)(nf_0 * 6.36831716351095e-25));
  r_3 = ((NF64)(y_7 - w_3));
  y1_2 = ((NF64)(y1_2 + ((NF64)(((NF64)(y_7 - r_3)) - w_3))));
  result_16 = (X60Qt_0_IAtupleAiS64ZAfS64ZAfS64_trie5hbg31){
    .fld_0 = n_2, .fld_1 = r_3, .fld_2 = y1_2}
  ;
  return result_16;}
NF64 sin64_0_trie5hbg31(NF64 x_9){
  NF64 result_17;
  NB8 X60Qx_20 = isNan64_0_trie5hbg31(x_9);
  if  (X60Qx_20) {
    {
      return x_9;}}
  ;
  NB8 X60Qx_21 = isInf64_0_trie5hbg31(x_9);
  if  (X60Qx_21) {
    {
      result_17 = ((NF64)(x_9 - x_9));
      return result_17;}}
  ;
  if  (x_9 == 0.0) {
    {
      return x_9;}}
  ;
  X60Qt_0_IAtupleAiS64ZAfS64ZAfS64_trie5hbg31 X60Qtmptup_6 = reduceQQuarter_0_trie5hbg31(x_9);
  NI64 n_3 = X60Qtmptup_6.fld_0;
  NF64 y0_3 = X60Qtmptup_6.fld_1;
  NF64 y1_3 = X60Qtmptup_6.fld_2;
  NF64 X60Qx_22;
  switch (((NI64)(n_3 & IL64(3)))){
    case IL64(0):
    {
      {
        NF64 X60Qx_23 = kernelSin_0_trie5hbg31(y0_3, y1_3, IL64(1));
        X60Qx_22 = X60Qx_23;}}
    break;
    case IL64(1):
    {
      {
        NF64 X60Qx_24 = kernelCos_0_trie5hbg31(y0_3, y1_3);
        X60Qx_22 = X60Qx_24;}}
    break;
    case IL64(2):
    {
      {
        NF64 X60Qx_25 = kernelSin_0_trie5hbg31(y0_3, y1_3, IL64(1));
        X60Qx_22 = ((NF64)- X60Qx_25);}}
    break;
    default:
    {
      {
        NF64 X60Qx_26 = kernelCos_0_trie5hbg31(y0_3, y1_3);
        X60Qx_22 = ((NF64)- X60Qx_26);}}
    break;}
  result_17 = X60Qx_22;
  return result_17;}
NF64 cos64_0_trie5hbg31(NF64 x_10){
  NF64 result_18;
  NB8 X60Qx_27 = isNan64_0_trie5hbg31(x_10);
  if  (X60Qx_27) {
    {
      return x_10;}}
  ;
  NB8 X60Qx_28 = isInf64_0_trie5hbg31(x_10);
  if  (X60Qx_28) {
    {
      result_18 = ((NF64)(x_10 - x_10));
      return result_18;}}
  ;
  if  (x_10 == 0.0) {
    {
      return 1.0;}}
  ;
  X60Qt_0_IAtupleAiS64ZAfS64ZAfS64_trie5hbg31 X60Qtmptup_7 = reduceQQuarter_0_trie5hbg31(x_10);
  NI64 n_4 = X60Qtmptup_7.fld_0;
  NF64 y0_4 = X60Qtmptup_7.fld_1;
  NF64 y1_4 = X60Qtmptup_7.fld_2;
  NF64 X60Qx_29;
  switch (((NI64)(n_4 & IL64(3)))){
    case IL64(0):
    {
      {
        NF64 X60Qx_30 = kernelCos_0_trie5hbg31(y0_4, y1_4);
        X60Qx_29 = X60Qx_30;}}
    break;
    case IL64(1):
    {
      {
        NF64 X60Qx_31 = kernelSin_0_trie5hbg31(y0_4, y1_4, IL64(1));
        X60Qx_29 = ((NF64)- X60Qx_31);}}
    break;
    case IL64(2):
    {
      {
        NF64 X60Qx_32 = kernelCos_0_trie5hbg31(y0_4, y1_4);
        X60Qx_29 = ((NF64)- X60Qx_32);}}
    break;
    default:
    {
      {
        NF64 X60Qx_33 = kernelSin_0_trie5hbg31(y0_4, y1_4, IL64(1));
        X60Qx_29 = X60Qx_33;}}
    break;}
  result_18 = X60Qx_29;
  return result_18;}
NF64 tan64_0_trie5hbg31(NF64 x_12){
  NF64 result_20;
  NB8 X60Qx_37 = isNan64_0_trie5hbg31(x_12);
  if  (X60Qx_37) {
    {
      return x_12;}}
  ;
  NB8 X60Qx_38 = isInf64_0_trie5hbg31(x_12);
  if  (X60Qx_38) {
    {
      result_20 = ((NF64)(x_12 - x_12));
      return result_20;}}
  ;
  if  (x_12 == 0.0) {
    {
      return x_12;}}
  ;
  X60Qt_0_IAtupleAiS64ZAfS64ZAfS64_trie5hbg31 X60Qtmptup_9 = reduceQQuarter_0_trie5hbg31(x_12);
  NI64 n_6 = X60Qtmptup_9.fld_0;
  NF64 y0_6 = X60Qtmptup_9.fld_1;
  NF64 y1_6 = X60Qtmptup_9.fld_2;
  result_20 = kernelTan_0_trie5hbg31(y0_6, y1_6, ((NI64)(IL64(1) - ((NI64)(((NI64)(n_6 & IL64(1))) << IL64(1))))));
  return result_20;}
NF64 asinR_0_trie5hbg31(NF64 z_0){
  NF64 result_21;
  NF64 p_3 = ((NF64)(z_0 * ((NF64)(0.16666666666666666 + ((NF64)(z_0 * ((NF64)(-0.3255658186224009 + ((NF64)(z_0 * ((NF64)(0.20121253213486293 + ((NF64)(z_0 * ((NF64)(-0.04005553450067941 + ((NF64)(z_0 * ((NF64)(0.0007915349942898145 + ((NF64)(z_0 * 0.00003479331075960212))))))))))))))))))))));
  NF64 q_0 = ((NF64)(1.0 + ((NF64)(z_0 * ((NF64)(-2.403394911734414 + ((NF64)(z_0 * ((NF64)(2.0209457602335057 + ((NF64)(z_0 * ((NF64)(-0.6882839716054533 + ((NF64)(z_0 * 0.07703815055590194))))))))))))))));
  result_21 = ((NF64)(p_3 / q_0));
  return result_21;}
NF64 asin64_0_trie5hbg31(NF64 x_13){
  NF64 result_22;
  NF64 X60Qx_39;
  if  (x_13 < 0.0) {
    {
      X60Qx_39 = ((NF64)- x_13);}}
  else {
    {
      X60Qx_39 = x_13;}}
  ;
  NF64 ax_1 = X60Qx_39;
  NB8 X60Qx_40 = isNan64_0_trie5hbg31(x_13);
  if  (X60Qx_40) {
    {
      return x_13;}}
  ;
  if  (1.0 < ax_1) {
    {
      result_22 = ((NF64)(0.0 / ((NF64)(x_13 - x_13))));
      return result_22;}}
  ;
  if  (ax_1 == 1.0) {
    {
      NF64 X60Qx_41;
      NB8 X60Qx_42 = signBit64_0_trie5hbg31(x_13);
      if  (X60Qx_42) {
        {
          X60Qx_41 = ((NF64)-1.5707963267948966);}}
      else {
        {
          X60Qx_41 = 1.5707963267948966;}}
      ;
      return X60Qx_41;}}
  ;
  if  (ax_1 < 0.5) {
    {
      if  (ax_1 < 1e-8) {
        {
          return x_13;}}
      ;
      NF64 X60Qx_43 = asinR_0_trie5hbg31(((NF64)(x_13 * x_13)));
      result_22 = ((NF64)(x_13 + ((NF64)(x_13 * X60Qx_43))));
      return result_22;}}
  ;
  NF64 z_4 = ((NF64)(((NF64)(1.0 - ax_1)) * 0.5));
  NF64 s_2 = __builtin_sqrt(z_4);
  NF64 r_4 = asinR_0_trie5hbg31(z_4);
  NF64 a_7;
  if  (0.975 < ax_1) {
    {
      a_7 = ((NF64)(1.5707963267948966 - ((NF64)(2.0 * ((NF64)(s_2 + ((NF64)(s_2 * r_4))))))));}}
  else {
    {
      NU64 X60Qxc_22;
      copyMem_0_sysvq0asl((&X60Qxc_22), (&s_2), sizeof(NU64));
      NU64 X60Qxc_23 = ((NU64)(X60Qxc_22 & ((NU64)18446744069414584320ull)));
      NF64 X60Qxc_24;
      copyMem_0_sysvq0asl((&X60Qxc_24), (&X60Qxc_23), sizeof(NF64));
      NF64 f_0 = X60Qxc_24;
      NF64 c_2 = ((NF64)(((NF64)(z_4 - ((NF64)(f_0 * f_0)))) / ((NF64)(s_2 + f_0))));
      a_7 = ((NF64)(((NF64)0.7853981633974483) - ((NF64)(((NF64)(((NF64)(((NF64)(2.0 * s_2)) * r_4)) - ((NF64)(6.123233995736766e-17 - ((NF64)(2.0 * c_2)))))) - ((NF64)(((NF64)0.7853981633974483) - ((NF64)(2.0 * f_0))))))));}}
  ;
  NF64 X60Qx_44;
  NB8 X60Qx_45 = signBit64_0_trie5hbg31(x_13);
  if  (X60Qx_45) {
    {
      X60Qx_44 = ((NF64)- a_7);}}
  else {
    {
      X60Qx_44 = a_7;}}
  ;
  result_22 = X60Qx_44;
  return result_22;}
NF64 acos64_0_trie5hbg31(NF64 x_14){
  NF64 result_23;
  NB8 X60Qx_46 = isNan64_0_trie5hbg31(x_14);
  if  (X60Qx_46) {
    {
      return x_14;}}
  ;
  if  (x_14 < -1.0) {
    goto XC2QXB4Qct_1;}
  ;
  XC2QXB4Qcz_3: ;
  if  ((!(1.0 < x_14))) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qct_1: ;
  {
    result_23 = ((NF64)(0.0 / ((NF64)(x_14 - x_14))));
    return result_23;}
  XC2QXB4Qce_2: ;
  if  (x_14 == 1.0) {
    {
      return 0.0;}}
  ;
  if  (x_14 == -1.0) {
    {
      return 3.141592653589793;}}
  ;
  if  ((!(x_14 < 0.5))) {
    goto XC2QXB4Qce_5;}
  ;
  XC2QXB4Qcz_6: ;
  if  ((!(-0.5 < x_14))) {
    goto XC2QXB4Qce_5;}
  ;
  XC2QXB4Qct_4: ;
  {
    NF64 X60Qx_47 = asinR_0_trie5hbg31(((NF64)(x_14 * x_14)));
    result_23 = ((NF64)(1.5707963267948966 - ((NF64)(x_14 - ((NF64)(6.123233995736766e-17 - ((NF64)(x_14 * X60Qx_47))))))));
    return result_23;}
  XC2QXB4Qce_5: ;
  if  (x_14 < 0.0) {
    {
      NF64 z_5 = ((NF64)(((NF64)(1.0 + x_14)) * 0.5));
      NF64 s_3 = __builtin_sqrt(z_5);
      NF64 X60Qx_48 = asinR_0_trie5hbg31(z_5);
      NF64 w_4 = ((NF64)(((NF64)(X60Qx_48 * s_3)) - 6.123233995736766e-17));
      result_23 = ((NF64)(2.0 * ((NF64)(1.5707963267948966 - ((NF64)(s_3 + w_4))))));
      return result_23;}}
  ;
  NF64 z_6 = ((NF64)(((NF64)(1.0 - x_14)) * 0.5));
  NF64 s_4 = __builtin_sqrt(z_6);
  NU64 X60Qxc_25;
  copyMem_0_sysvq0asl((&X60Qxc_25), (&s_4), sizeof(NU64));
  NU64 X60Qxc_26 = ((NU64)(X60Qxc_25 & ((NU64)18446744069414584320ull)));
  NF64 X60Qxc_27;
  copyMem_0_sysvq0asl((&X60Qxc_27), (&X60Qxc_26), sizeof(NF64));
  NF64 f_1 = X60Qxc_27;
  NF64 c_3 = ((NF64)(((NF64)(z_6 - ((NF64)(f_1 * f_1)))) / ((NF64)(s_4 + f_1))));
  NF64 X60Qx_49 = asinR_0_trie5hbg31(z_6);
  result_23 = ((NF64)(2.0 * ((NF64)(f_1 + ((NF64)(((NF64)(X60Qx_49 * s_4)) + c_3))))));
  return result_23;}
NF64 atan64_0_trie5hbg31(NF64 x_15){
  NF64 result_24;
  NB8 X60Qx_50 = isNan64_0_trie5hbg31(x_15);
  if  (X60Qx_50) {
    {
      return x_15;}}
  ;
  NB8 X60Qx_51 = isInf64_0_trie5hbg31(x_15);
  if  (X60Qx_51) {
    {
      NF64 X60Qx_52;
      NB8 X60Qx_53 = signBit64_0_trie5hbg31(x_15);
      if  (X60Qx_53) {
        {
          X60Qx_52 = ((NF64)-1.5707963267948966);}}
      else {
        {
          X60Qx_52 = ATANHI_0_trie5hbg31.a[IL64(4)];}}
      ;
      return X60Qx_52;}}
  ;
  NU64 X60Qxc_28;
  copyMem_0_sysvq0asl((&X60Qxc_28), (&x_15), sizeof(NU64));
  NU32 ix_1 = ((NU32)((NU64)(((NU64)(X60Qxc_28 >> IL64(32))) & ((NU64)2147483647ull))));
  if  (ix_1 < ((NU32)1044381696ull)) {
    {
      return x_15;}}
  ;
  NU64 X60Qxc_29;
  copyMem_0_sysvq0asl((&X60Qxc_29), (&x_15), sizeof(NU64));
  NU64 X60Qxc_30 = ((NU64)(X60Qxc_29 & ((NU64)9223372036854775807ull)));
  NF64 X60Qxc_31;
  copyMem_0_sysvq0asl((&X60Qxc_31), (&X60Qxc_30), sizeof(NF64));
  NF64 ax_2 = X60Qxc_31;
  NI64 id_0 = ((NI64)(((NI64)(((NI64)(((NI64)(((NI64)(((NU32)1071382528ull) <= ix_1)) + ((NI64)(((NU32)1072037888ull) <= ix_1)))) + ((NI64)(((NU32)1072889856ull) <= ix_1)))) + ((NI64)(((NU32)1073971200ull) <= ix_1)))) - IL64(1)));
  NI64 i_10 = ((NI64)(id_0 + IL64(1)));
  NI X60Qdesugar_19 = nimIcheckB(((NI)i_10), IL64(4));
  NI X60Qdesugar_20 = nimIcheckB(((NI)i_10), IL64(4));
  NI X60Qdesugar_21 = nimIcheckB(((NI)i_10), IL64(4));
  NI X60Qdesugar_22 = nimIcheckB(((NI)i_10), IL64(4));
  NF64 a_8 = ((NF64)(((NF64)(((NF64)(MP_0_trie5hbg31.a[X60Qdesugar_19] * ax_2)) + MQQ_0_trie5hbg31.a[X60Qdesugar_20])) / ((NF64)(((NF64)(MR_0_trie5hbg31.a[X60Qdesugar_21] * ax_2)) + MS_0_trie5hbg31.a[X60Qdesugar_22]))));
  NF64 z_7 = ((NF64)(a_8 * a_8));
  NF64 w_5 = ((NF64)(z_7 * z_7));
  NF64 s1_0 = ((NF64)(z_7 * ((NF64)(AT_0_trie5hbg31.a[IL64(0)] + ((NF64)(w_5 * ((NF64)(AT_0_trie5hbg31.a[IL64(2)] + ((NF64)(w_5 * ((NF64)(AT_0_trie5hbg31.a[IL64(4)] + ((NF64)(w_5 * ((NF64)(AT_0_trie5hbg31.a[IL64(6)] + ((NF64)(w_5 * ((NF64)(AT_0_trie5hbg31.a[IL64(8)] + ((NF64)(w_5 * AT_0_trie5hbg31.a[IL64(10)]))))))))))))))))))))));
  NF64 s2_0 = ((NF64)(w_5 * ((NF64)(AT_0_trie5hbg31.a[IL64(1)] + ((NF64)(w_5 * ((NF64)(AT_0_trie5hbg31.a[IL64(3)] + ((NF64)(w_5 * ((NF64)(AT_0_trie5hbg31.a[IL64(5)] + ((NF64)(w_5 * ((NF64)(AT_0_trie5hbg31.a[IL64(7)] + ((NF64)(w_5 * AT_0_trie5hbg31.a[IL64(9)]))))))))))))))))));
  NI X60Qdesugar_23 = nimIcheckB(((NI)i_10), IL64(4));
  NI X60Qdesugar_24 = nimIcheckB(((NI)i_10), IL64(4));
  NF64 r_5 = ((NF64)(ATANHI_0_trie5hbg31.a[X60Qdesugar_23] - ((NF64)(((NF64)(((NF64)(a_8 * ((NF64)(s1_0 + s2_0)))) - ATANLO_0_trie5hbg31.a[X60Qdesugar_24])) - a_8))));
  NU64 X60Qxc_32;
  copyMem_0_sysvq0asl((&X60Qxc_32), (&r_5), sizeof(NU64));
  NU64 X60Qxc_33;
  copyMem_0_sysvq0asl((&X60Qxc_33), (&x_15), sizeof(NU64));
  NU64 X60Qxc_34 = ((NU64)(X60Qxc_32 | ((NU64)(X60Qxc_33 & ((NU64)9223372036854775808ull)))));
  NF64 X60Qxc_35;
  copyMem_0_sysvq0asl((&X60Qxc_35), (&X60Qxc_34), sizeof(NF64));
  result_24 = X60Qxc_35;
  return result_24;}
NF64 atan2Q_64_0_trie5hbg31(NF64 y_2, NF64 x_16){
  NF64 result_25;
  {
    NB8 X60Qx_56 = isNan64_0_trie5hbg31(x_16);
    if  (X60Qx_56) {
      {
        goto X60QL_55;}}
    ;
    {
      NB8 X60Qx_57 = isNan64_0_trie5hbg31(y_2);
      if  ((!X60Qx_57)) {
        {
          goto X60QL_54;}}
      ;}
    X60QL_55: ;
    result_25 = ((NF64)(x_16 + y_2));
    return result_25;}
  X60QL_54: ;
  NU64 X60Qxc_36;
  copyMem_0_sysvq0asl((&X60Qxc_36), (&x_16), sizeof(NU64));
  NU64 xb_0 = X60Qxc_36;
  NU64 X60Qxc_37;
  copyMem_0_sysvq0asl((&X60Qxc_37), (&y_2), sizeof(NU64));
  NU64 yb_0 = X60Qxc_37;
  NU64 ax_3 = ((NU64)(xb_0 & ((NU64)9223372036854775807ull)));
  NU64 ay_0 = ((NU64)(yb_0 & ((NU64)9223372036854775807ull)));
  NB8 sy_0 = (!(((NU64)(yb_0 >> IL64(63))) == ((NU64)0ull)));
  NB8 sx_0 = (!(((NU64)(xb_0 >> IL64(63))) == ((NU64)0ull)));
  if  (ay_0 == ((NU64)0ull)) {
    {
      if  (sx_0) {
        {
          NF64 X60Qx_58;
          if  (sy_0) {
            {
              X60Qx_58 = ((NF64)-3.141592653589793);}}
          else {
            {
              X60Qx_58 = 3.141592653589793;}}
          ;
          return X60Qx_58;}}
      ;
      return y_2;}}
  ;
  if  (ax_3 == ((NU64)0ull)) {
    {
      NF64 X60Qx_59;
      if  (sy_0) {
        {
          X60Qx_59 = ((NF64)-1.5707963267948966);}}
      else {
        {
          X60Qx_59 = 1.5707963267948966;}}
      ;
      return X60Qx_59;}}
  ;
  NB8 xInf_0 = (ax_3 == ((NU64)9218868437227405312ull));
  NB8 yInf_0 = (ay_0 == ((NU64)9218868437227405312ull));
  if  ((!xInf_0)) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qcz_3: ;
  if  ((!yInf_0)) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qct_1: ;
  {
    if  (sx_0) {
      {
        NF64 X60Qx_60;
        if  (sy_0) {
          {
            X60Qx_60 = ((NF64)-2.356194490192345);}}
        else {
          {
            X60Qx_60 = ((NF64)2.356194490192345);}}
        ;
        return X60Qx_60;}}
    ;
    NF64 X60Qx_61;
    if  (sy_0) {
      {
        X60Qx_61 = ((NF64)-0.7853981633974483);}}
    else {
      {
        X60Qx_61 = ((NF64)0.7853981633974483);}}
    ;
    return X60Qx_61;}
  XC2QXB4Qce_2: ;
  if  (yInf_0) {
    {
      NF64 X60Qx_62;
      if  (sy_0) {
        {
          X60Qx_62 = ((NF64)-1.5707963267948966);}}
      else {
        {
          X60Qx_62 = 1.5707963267948966;}}
      ;
      return X60Qx_62;}}
  ;
  if  (xInf_0) {
    {
      if  (sx_0) {
        {
          NF64 X60Qx_63;
          if  (sy_0) {
            {
              X60Qx_63 = ((NF64)-3.141592653589793);}}
          else {
            {
              X60Qx_63 = 3.141592653589793;}}
          ;
          return X60Qx_63;}}
      ;
      NF64 X60Qx_64;
      if  (sy_0) {
        {
          X60Qx_64 = -0.0;}}
      else {
        {
          X60Qx_64 = 0.0;}}
      ;
      return X60Qx_64;}}
  ;
  NF64 X60Qx_65;
  if  (sy_0) {
    {
      X60Qx_65 = ((NF64)- y_2);}}
  else {
    {
      X60Qx_65 = y_2;}}
  ;
  NF64 X60Qx_66;
  if  (sx_0) {
    {
      X60Qx_66 = ((NF64)- x_16);}}
  else {
    {
      X60Qx_66 = x_16;}}
  ;
  NF64 a_9 = atan64_0_trie5hbg31(((NF64)(X60Qx_65 / X60Qx_66)));
  NF64 X60Qx_67;
  if  (sx_0) {
    {
      NF64 X60Qx_68;
      if  (sy_0) {
        {
          X60Qx_68 = ((NF64)(a_9 - 3.141592653589793));}}
      else {
        {
          X60Qx_68 = ((NF64)(3.141592653589793 - a_9));}}
      ;
      X60Qx_67 = X60Qx_68;}}
  else {
    {
      NF64 X60Qx_69;
      if  (sy_0) {
        {
          X60Qx_69 = ((NF64)- a_9);}}
      else {
        {
          X60Qx_69 = a_9;}}
      ;
      X60Qx_67 = X60Qx_69;}}
  ;
  result_25 = X60Qx_67;
  return result_25;}
NF64 sin_1_trie5hbg31(NF64 x_18){
  NF64 result_27;
  result_27 = sin64_0_trie5hbg31(x_18);
  return result_27;}
NF64 cos_1_trie5hbg31(NF64 x_20){
  NF64 result_29;
  result_29 = cos64_0_trie5hbg31(x_20);
  return result_29;}
NF64 tan_1_trie5hbg31(NF64 x_24){
  NF64 result_33;
  result_33 = tan64_0_trie5hbg31(x_24);
  return result_33;}
NF64 arcsin_1_trie5hbg31(NF64 x_26){
  NF64 result_35;
  result_35 = asin64_0_trie5hbg31(x_26);
  return result_35;}
NF64 arccos_1_trie5hbg31(NF64 x_28){
  NF64 result_37;
  result_37 = acos64_0_trie5hbg31(x_28);
  return result_37;}
NF64 arctan_1_trie5hbg31(NF64 x_30){
  NF64 result_39;
  result_39 = atan64_0_trie5hbg31(x_30);
  return result_39;}
NF64 arctan2_1_trie5hbg31(NF64 y_4, NF64 x_32){
  NF64 result_41;
  result_41 = atan2Q_64_0_trie5hbg31(y_4, x_32);
  return result_41;}
static inline X60Qt_0_IAarrayAuS64ZS53_trie5hbg31 default_25_Ipgyqub_trie5hbg31(void){
  X60Qt_0_IAarrayAuS64ZS53_trie5hbg31 result_44;
  openArray_0_I6zi0dv_con0ljxz8 X60Qx_77;
  {
    {
      if  (((NI64)(((NI64)(((NI64)((NI64)IL64(52))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
        {
          X60Qx_77 = (openArray_0_I6zi0dv_con0ljxz8){
            .a_0 = NIM_NIL, .len_0 = IL64(0)}
          ;}}
      else {
        {
          X60Qx_77 = (openArray_0_I6zi0dv_con0ljxz8){
            .a_0 = ((NU64*)(&(*(&result_44)))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(52))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
          ;}}
      ;
      returnLabelX60Qh_34: ;}}
  {
    openArray_0_I6zi0dv_con0ljxz8 X60Qlf_27 = X60Qx_77;
    NI64 X60Qii_30 = IL64(0);
    NI64 X60Qii_31;
    {
      {
        X60Qii_31 = X60Qlf_27.len_0;
        returnLabelX60Qh_37: ;}}
    if  (X60Qii_30 < X60Qii_31) {
      while  (NIM_TRUE) {
        NU64* X60Qii_32;
        {
          {
            X60Qii_32 = (&X60Qlf_27.a_0[X60Qii_30]);
            returnLabelX60Qh_41: ;}}
        {
          (*X60Qii_32) = ((NU64)0ull);}
        X60Qii_30 = ((NI64)(X60Qii_30 + IL64(1)));
        {
          {
            X60Qii_31 = X60Qlf_27.len_0;
            returnLabelX60Qh_44: ;}}
        if (!(X60Qii_30 < X60Qii_31)) break;}}
    ;
    X60Qii_33: ;}
  XC2QXB4Qlx_1: ;
  return result_44;}
static inline X60Qt_0_IAarrayAuS64ZS12_trie5hbg31 default_25_Igtkljh1_trie5hbg31(void){
  X60Qt_0_IAarrayAuS64ZS12_trie5hbg31 result_46;
  openArray_0_I6zi0dv_con0ljxz8 X60Qx_78;
  {
    {
      if  (((NI64)(((NI64)(((NI64)((NI64)IL64(11))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
        {
          X60Qx_78 = (openArray_0_I6zi0dv_con0ljxz8){
            .a_0 = NIM_NIL, .len_0 = IL64(0)}
          ;}}
      else {
        {
          X60Qx_78 = (openArray_0_I6zi0dv_con0ljxz8){
            .a_0 = ((NU64*)(&(*(&result_46)))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(11))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
          ;}}
      ;
      returnLabelX60Qh_47: ;}}
  {
    openArray_0_I6zi0dv_con0ljxz8 X60Qlf_31 = X60Qx_78;
    NI64 X60Qii_34 = IL64(0);
    NI64 X60Qii_35;
    {
      {
        X60Qii_35 = X60Qlf_31.len_0;
        returnLabelX60Qh_50: ;}}
    if  (X60Qii_34 < X60Qii_35) {
      while  (NIM_TRUE) {
        NU64* X60Qii_36;
        {
          {
            X60Qii_36 = (&X60Qlf_31.a_0[X60Qii_34]);
            returnLabelX60Qh_54: ;}}
        {
          (*X60Qii_36) = ((NU64)0ull);}
        X60Qii_34 = ((NI64)(X60Qii_34 + IL64(1)));
        {
          {
            X60Qii_35 = X60Qlf_31.len_0;
            returnLabelX60Qh_57: ;}}
        if (!(X60Qii_34 < X60Qii_35)) break;}}
    ;
    X60Qii_37: ;}
  XC2QXB4Qlx_1: ;
  return result_46;}
static inline void copyMem_0_sysvq0asl(void* dest_8, void* src_5, NI64 size_6){
  memcpy(dest_8, src_5, ((size_t)size_6));}
static inline void plusQeQ_1_Isxb0rs1_exphgqim9(NF64* x_27, NF64 y_7){
  (*x_27) = ((NF64)((*x_27) + y_7));}
static inline NI64 nimIcheckB(NI64 i_22, NI64 b_27){
  NI64 result_235;
  if  ((!(IL64(0) <= i_22))) {
    goto XC2QXB4Qcl_3;}
  ;
  XC2QXB4Qcz_4: ;
  if  ((!(i_22 <= b_27))) {
    goto XC2QXB4Qcl_3;}
  ;
  XC2QXB4Qct_1: ;
  {
    result_235 = i_22;}
  goto XC2QXB4Qce_2;
  XC2QXB4Qcl_3: ;
  {
    result_235 = IL64(0);
    raiseIndexError3_0_Ice8haj1_sysvq0asl(i_22, IL64(0), b_27);}
  XC2QXB4Qce_2: ;
  return result_235;}
