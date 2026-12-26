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
typedef struct FloatFormat_0_decf3yauh1{
  NI64 sigBits_0;
  NI64 expMin_0;
  NI64 infinitePower_0;
  NI64 minExpRoundToEven_0;
  NI64 maxExpRoundToEven_0;
  NI64 smallestPowerOfTen_0;
  NI64 largestPowerOfTen_0;}
FloatFormat_0_decf3yauh1;
typedef struct BiasedFp_0_decf3yauh1{
  NU64 m_0;
  NI64 p_0;}
BiasedFp_0_decf3yauh1;
typedef struct Number_0_decf3yauh1{
  NU64 mantissa_0;
  NI64 exponent_0;
  NB8 negative_0;
  NB8 manyDigits_0;
  NI64 digitsStart_0;
  NI64 digitsEnd_0;
  NI64 explicitExp_0;}
Number_0_decf3yauh1;
typedef struct X60Qt_0_IAarrayAuS8ZS768_decf3yauh1{
  NU8 a[IL64(768)];}
X60Qt_0_IAarrayAuS8ZS768_decf3yauh1;
typedef struct DecimalSeq_0_decf3yauh1{
  NI64 numDigits_0;
  NI64 decimalPoint_0;
  NB8 truncated_0;
  X60Qt_0_IAarrayAuS8ZS768_decf3yauh1 digits_0;}
DecimalSeq_0_decf3yauh1;
typedef struct openArray_0_Ijk0jkw1_decf3yauh1{
  NC8* a_0;
  NI64 len_0;}
openArray_0_Ijk0jkw1_decf3yauh1;
typedef struct openArray_0_Is74e021_decf3yauh1{
  NU8* a_0;
  NI64 len_0;}
openArray_0_Is74e021_decf3yauh1;
typedef struct X60Qt_0_IAarrayAuS64ZS16_decf3yauh1{
  NU64 a[IL64(16)];}
X60Qt_0_IAarrayAuS64ZS16_decf3yauh1;
typedef struct X60Qt_0_IAarrayAfS64ZS23_decf3yauh1{
  NF64 a[IL64(23)];}
X60Qt_0_IAarrayAfS64ZS23_decf3yauh1;
typedef struct X60Qt_0_IAarrayAfS32ZS11_decf3yauh1{
  NF32 a[IL64(11)];}
X60Qt_0_IAarrayAfS32ZS11_decf3yauh1;
typedef struct X60Qt_0_IAarrayAuS64ZS1302_decf3yauh1{
  NU64 a[IL64(1302)];}
X60Qt_0_IAarrayAuS64ZS1302_decf3yauh1;
typedef struct X60Qt_0_IAarrayAuS16ZS65_decf3yauh1{
  NU16 a[IL64(65)];}
X60Qt_0_IAarrayAuS16ZS65_decf3yauh1;
typedef struct X60Qt_0_IAarrayAuS8ZS1308_decf3yauh1{
  NU8 a[IL64(1308)];}
X60Qt_0_IAarrayAuS8ZS1308_decf3yauh1;
typedef struct X60Qt_0_IAtupleAuS64ZAiS64ZAbool_decf3yauh1{
  NU64 fld_0;
  NI64 fld_1;
  NB8 fld_2;}
X60Qt_0_IAtupleAuS64ZAiS64ZAbool_decf3yauh1;
typedef struct X60Qt_0_IAarrayAuS8ZS32_cmdqs323n1{
  NU8 a[IL64(32)];}
X60Qt_0_IAarrayAuS8ZS32_cmdqs323n1;
typedef struct X60Qt_0_IAarrayAiS64ZS19_decf3yauh1{
  NI64 a[IL64(19)];}
X60Qt_0_IAarrayAiS64ZS19_decf3yauh1;
typedef struct LongString_0_sysvq0asl{
  NI64 fullLen_0;
  NI64 rc_0;
  NI64 capImpl_0;
  NC8 data_0[];}
LongString_0_sysvq0asl;
typedef struct string_0_sysvq0asl{
  NU64 bytes_0;
  LongString_0_sysvq0asl* more_0;}
string_0_sysvq0asl;
static inline NI64 len_6_Iroq7kd1_decf3yauh1(openArray_0_Ijk0jkw1_decf3yauh1 a_4);
static inline NC8* getQ_11_I4d9let1X60Qbody_0_decf3yauh1(openArray_0_Ijk0jkw1_decf3yauh1 xX60Qb_4, NI64 idxX60Qb_1);
static inline NI64 max_3_sysvq0asl(NI64 x_237, NI64 y_190);
static inline NI64 min_3_sysvq0asl(NI64 x_230, NI64 y_183);
extern NI64 len_4_sysvq0asl(string_0_sysvq0asl s_38);
static inline NC8 chr_0_sysvq0asl(NI64 u_0);
extern NC8 getQX60Qbody_10_sysvq0asl(string_0_sysvq0asl sX60Qb_65, NI64 iX60Qb_17);
static inline void copyMem_0_sysvq0asl(void* dest_8, void* src_5, NI64 size_6);
LongString_0_sysvq0asl const strlit_0_I1089657074611319225_decf3yauh1 = {
  .fullLen_0 = IL64(8), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "infinity"}
;
FloatFormat_0_decf3yauh1 const F64_0_decf3yauh1 = {
  .sigBits_0 = ((NI64)IL64(52)), .expMin_0 = ((NI64)IL64(-1022)), .infinitePower_0 = ((NI64)IL64(2047)), .minExpRoundToEven_0 = ((NI64)IL64(-4)), .maxExpRoundToEven_0 = ((NI64)IL64(23)), .smallestPowerOfTen_0 = ((NI64)IL64(-342)), .largestPowerOfTen_0 = ((NI64)IL64(308))}
;
X60Qt_0_IAarrayAuS64ZS16_decf3yauh1 const IntPow10_0_decf3yauh1 = {
  .a = {
    ((NU64)1ull), ((NU64)10ull), ((NU64)100ull), ((NU64)1000ull), ((NU64)10000ull), ((NU64)100000ull), ((NU64)1000000ull), ((NU64)10000000ull), ((NU64)100000000ull), ((NU64)1000000000ull), ((NU64)10000000000ull), ((NU64)100000000000ull), ((NU64)1000000000000ull), ((NU64)10000000000000ull), ((NU64)100000000000000ull), ((NU64)1000000000000000ull)}}
;
X60Qt_0_IAarrayAfS64ZS23_decf3yauh1 const Pow10F64_0_decf3yauh1 = {
  .a = {
    1.0, 10.0, 100.0, 1000.0, 10000.0, 100000.0, 1000000.0, 10000000.0, 100000000.0, 1000000000.0, 10000000000.0, 100000000000.0, 1000000000000.0, 10000000000000.0, 100000000000000.0, 1000000000000000.0, 10000000000000000.0, 1e+17, 1e+18, 1e+19, 1e+20, 1e+21, 1e+22}}
;
X60Qt_0_IAarrayAuS64ZS1302_decf3yauh1 const PowerOfFive128_0_decf3yauh1 = {
  .a = {
    ((NU64)17218479456385750618ull), ((NU64)1242899115359157055ull), ((NU64)10761549660241094136ull), ((NU64)5388497965526861063ull), ((NU64)13451937075301367670ull), ((NU64)6735622456908576329ull), ((NU64)16814921344126709587ull), ((NU64)17642900107990496220ull), ((NU64)10509325840079193492ull), ((NU64)8720969558280366185ull), ((NU64)13136657300098991865ull), ((NU64)10901211947850457732ull), ((NU64)16420821625123739831ull), ((NU64)18238200953240460069ull), ((NU64)10263013515702337394ull), ((NU64)18316404623416369399ull), ((NU64)12828766894627921743ull), ((NU64)13672133742415685941ull), ((NU64)16035958618284902179ull), ((NU64)12478481159592219522ull), ((NU64)10022474136428063862ull), ((NU64)5493207715531443249ull), ((NU64)12528092670535079827ull), ((NU64)16089881681269079869ull), ((NU64)15660115838168849784ull), ((NU64)15500666083158961933ull), ((NU64)9787572398855531115ull), ((NU64)9687916301974351208ull), ((NU64)12234465498569413894ull), ((NU64)7498209359040551106ull), ((NU64)15293081873211767368ull), ((NU64)149389661945913074ull), ((NU64)9558176170757354605ull), ((NU64)93368538716195671ull), ((NU64)11947720213446693256ull), ((NU64)4728396691822632493ull), ((NU64)14934650266808366570ull), ((NU64)5910495864778290617ull), ((NU64)9334156416755229106ull), ((NU64)8305745933913819539ull), ((NU64)11667695520944036383ull), ((NU64)1158810380537498616ull), ((NU64)14584619401180045478ull), ((NU64)15283571030954036982ull), ((NU64)18230774251475056848ull), ((NU64)9881091751837770420ull), ((NU64)11394233907171910530ull), ((NU64)6175682344898606512ull), ((NU64)14242792383964888162ull), ((NU64)16942974967978033949ull), ((NU64)17803490479956110203ull), ((NU64)11955346673117766628ull), ((NU64)11127181549972568877ull), ((NU64)5166248661484910190ull), ((NU64)13908976937465711096ull), ((NU64)11069496845283525642ull), ((NU64)17386221171832138870ull), ((NU64)13836871056604407053ull), ((NU64)10866388232395086794ull), ((NU64)4036358391950366504ull), ((NU64)13582985290493858492ull), ((NU64)14268820026792733938ull), ((NU64)16978731613117323115ull), ((NU64)17836025033490917422ull), ((NU64)10611707258198326947ull), ((NU64)8841672636718129437ull), ((NU64)13264634072747908684ull), ((NU64)6440404777470273892ull), ((NU64)16580792590934885855ull), ((NU64)8050505971837842365ull), ((NU64)10362995369334303659ull), ((NU64)11949095260039733334ull), ((NU64)12953744211667879574ull), ((NU64)10324683056622278764ull), ((NU64)16192180264584849468ull), ((NU64)3682481783923072647ull), ((NU64)10120112665365530917ull), ((NU64)11524923151806696212ull), ((NU64)12650140831706913647ull), ((NU64)571095884476206553ull), ((NU64)15812676039633642058ull), ((NU64)14548927910877421904ull), ((NU64)9882922524771026286ull), ((NU64)13704765962725776594ull), ((NU64)12353653155963782858ull), ((NU64)7907585416552444934ull), ((NU64)15442066444954728573ull), ((NU64)661109733835780360ull), ((NU64)9651291528096705358ull), ((NU64)2719036592861056677ull), ((NU64)12064114410120881697ull), ((NU64)12622167777931096654ull), ((NU64)15080143012651102122ull), ((NU64)1942651667131707105ull), ((NU64)9425089382906938826ull), ((NU64)5825843310384704845ull), ((NU64)11781361728633673532ull), ((NU64)16505676174835656864ull), ((NU64)14726702160792091916ull), ((NU64)2185351144835019464ull), ((NU64)18408377700990114895ull), ((NU64)2731688931043774330ull), ((NU64)11505236063118821809ull), ((NU64)8624834609543440812ull), ((NU64)14381545078898527261ull), ((NU64)15392729280356688919ull), ((NU64)17976931348623159077ull), ((NU64)5405853545163697437ull), ((NU64)11235582092889474423ull), ((NU64)5684501474941004850ull), ((NU64)14044477616111843029ull), ((NU64)2493940825248868159ull), ((NU64)17555597020139803786ull), ((NU64)7729112049988473103ull), ((NU64)10972248137587377366ull), ((NU64)9442381049670183593ull), ((NU64)13715310171984221708ull), ((NU64)2579604275232953683ull), ((NU64)17144137714980277135ull), ((NU64)3224505344041192104ull), ((NU64)10715086071862673209ull), ((NU64)8932844867666826921ull), ((NU64)13393857589828341511ull), ((NU64)15777742103010921555ull), ((NU64)16742321987285426889ull), ((NU64)15110491610336264040ull), ((NU64)10463951242053391806ull), ((NU64)2526528228819083169ull), ((NU64)13079939052566739757ull), ((NU64)12381532322878629770ull), ((NU64)16349923815708424697ull), ((NU64)1641857348316123500ull), ((NU64)10218702384817765435ull), ((NU64)12555375888766046947ull), ((NU64)12773377981022206794ull), ((NU64)11082533842530170780ull), ((NU64)15966722476277758493ull), ((NU64)4629795266307937667ull), ((NU64)9979201547673599058ull), ((NU64)5199465050656154994ull), ((NU64)12474001934591998822ull), ((NU64)15722703350174969551ull), ((NU64)15592502418239998528ull), ((NU64)10430007150863936130ull), ((NU64)9745314011399999080ull), ((NU64)6518754469289960081ull), ((NU64)12181642514249998850ull), ((NU64)8148443086612450102ull), ((NU64)15227053142812498563ull), ((NU64)962181821410786819ull), ((NU64)9516908214257811601ull), ((NU64)16742264702877599426ull), ((NU64)11896135267822264502ull), ((NU64)7092772823314835570ull), ((NU64)14870169084777830627ull), ((NU64)18089338065998320271ull), ((NU64)9293855677986144142ull), ((NU64)8999993282035256217ull), ((NU64)11617319597482680178ull), ((NU64)2026619565689294464ull), ((NU64)14521649496853350222ull), ((NU64)11756646493966393888ull), ((NU64)18152061871066687778ull), ((NU64)5472436080603216552ull), ((NU64)11345038669416679861ull), ((NU64)8031958568804398249ull), ((NU64)14181298336770849826ull), ((NU64)14651634229432885715ull), ((NU64)17726622920963562283ull), ((NU64)9091170749936331336ull), ((NU64)11079139325602226427ull), ((NU64)3376138709496513133ull), ((NU64)13848924157002783033ull), ((NU64)18055231442152805128ull), ((NU64)17311155196253478792ull), ((NU64)8733981247408842698ull), ((NU64)10819471997658424245ull), ((NU64)5458738279630526686ull), ((NU64)13524339997073030306ull), ((NU64)11435108867965546262ull), ((NU64)16905424996341287883ull), ((NU64)5070514048102157020ull), ((NU64)10565890622713304927ull), ((NU64)863228270850154185ull), ((NU64)13207363278391631158ull), ((NU64)14914093393844856443ull), ((NU64)16509204097989538948ull), ((NU64)9419244705451294746ull), ((NU64)10318252561243461842ull), ((NU64)15110399977761835024ull), ((NU64)12897815701554327303ull), ((NU64)9664627935347517973ull), ((NU64)16122269626942909129ull), ((NU64)7469098900757009562ull), ((NU64)10076418516839318205ull), ((NU64)16197401859041600736ull), ((NU64)12595523146049147757ull), ((NU64)6411694268519837208ull), ((NU64)15744403932561434696ull), ((NU64)12626303854077184414ull), ((NU64)9840252457850896685ull), ((NU64)7891439908798240259ull), ((NU64)12300315572313620856ull), ((NU64)14475985904425188227ull), ((NU64)15375394465392026070ull), ((NU64)18094982380531485284ull), ((NU64)9609621540870016294ull), ((NU64)6697677969404790399ull), ((NU64)12012026926087520367ull), ((NU64)17595469498610763806ull), ((NU64)15015033657609400459ull), ((NU64)17382650854836066854ull), ((NU64)9384396036005875287ull), ((NU64)8558313775058847832ull), ((NU64)11730495045007344109ull), ((NU64)6086206200396171886ull), ((NU64)14663118806259180136ull), ((NU64)12219443768922602761ull), ((NU64)18328898507823975170ull), ((NU64)15274304711153253452ull), ((NU64)11455561567389984481ull), ((NU64)14158126462898171311ull), ((NU64)14319451959237480602ull), ((NU64)3862600023340550427ull), ((NU64)17899314949046850752ull), ((NU64)14051622066030463842ull), ((NU64)11187071843154281720ull), ((NU64)8782263791269039901ull), ((NU64)13983839803942852150ull), ((NU64)10977829739086299876ull), ((NU64)17479799754928565188ull), ((NU64)4498915137003099037ull), ((NU64)10924874846830353242ull), ((NU64)12035193997481712706ull), ((NU64)13656093558537941553ull), ((NU64)5820620459997365075ull), ((NU64)17070116948172426941ull), ((NU64)11887461593424094248ull), ((NU64)10668823092607766838ull), ((NU64)9735506505103752857ull), ((NU64)13336028865759708548ull), ((NU64)2946011094524915263ull), ((NU64)16670036082199635685ull), ((NU64)3682513868156144079ull), ((NU64)10418772551374772303ull), ((NU64)4607414176811284001ull), ((NU64)13023465689218465379ull), ((NU64)1147581702586717097ull), ((NU64)16279332111523081723ull), ((NU64)15269535183515560084ull), ((NU64)10174582569701926077ull), ((NU64)7237616480483531100ull), ((NU64)12718228212127407596ull), ((NU64)13658706619031801779ull), ((NU64)15897785265159259495ull), ((NU64)17073383273789752224ull), ((NU64)9936115790724537184ull), ((NU64)17588393573759676996ull), ((NU64)12420144738405671481ull), ((NU64)3538747893490044629ull), ((NU64)15525180923007089351ull), ((NU64)9035120885289943691ull), ((NU64)9703238076879430844ull), ((NU64)12564479580947296663ull), ((NU64)12129047596099288555ull), ((NU64)15705599476184120828ull), ((NU64)15161309495124110694ull), ((NU64)15020313326802763131ull), ((NU64)9475818434452569184ull), ((NU64)4776009810824339053ull), ((NU64)11844773043065711480ull), ((NU64)5970012263530423816ull), ((NU64)14805966303832139350ull), ((NU64)7462515329413029771ull), ((NU64)9253728939895087094ull), ((NU64)52386062455755702ull), ((NU64)11567161174868858867ull), ((NU64)9288854614924470436ull), ((NU64)14458951468586073584ull), ((NU64)6999382250228200141ull), ((NU64)18073689335732591980ull), ((NU64)8749227812785250177ull), ((NU64)11296055834832869987ull), ((NU64)14691639419845557168ull), ((NU64)14120069793541087484ull), ((NU64)13752863256379558556ull), ((NU64)17650087241926359355ull), ((NU64)17191079070474448196ull), ((NU64)11031304526203974597ull), ((NU64)8438581409832836170ull), ((NU64)13789130657754968246ull), ((NU64)15159912780718433117ull), ((NU64)17236413322193710308ull), ((NU64)9726518939043265588ull), ((NU64)10772758326371068942ull), ((NU64)15302446373756816800ull), ((NU64)13465947907963836178ull), ((NU64)9904685930341245193ull), ((NU64)16832434884954795223ull), ((NU64)3157485376071780683ull), ((NU64)10520271803096747014ull), ((NU64)8890957387685944783ull), ((NU64)13150339753870933768ull), ((NU64)1890324697752655170ull), ((NU64)16437924692338667210ull), ((NU64)2362905872190818963ull), ((NU64)10273702932711667006ull), ((NU64)6088502188546649756ull), ((NU64)12842128665889583757ull), ((NU64)16833999772538088003ull), ((NU64)16052660832361979697ull), ((NU64)7207441660390446292ull), ((NU64)10032913020226237310ull), ((NU64)16033866083812498692ull), ((NU64)12541141275282796638ull), ((NU64)10818960567910847557ull), ((NU64)15676426594103495798ull), ((NU64)4300328673033783639ull), ((NU64)9797766621314684873ull), ((NU64)16522763475928278486ull), ((NU64)12247208276643356092ull), ((NU64)6818396289628184396ull), ((NU64)15309010345804195115ull), ((NU64)8522995362035230495ull), ((NU64)9568131466127621947ull), ((NU64)3021029092058325107ull), ((NU64)11960164332659527433ull), ((NU64)17611344420355070096ull), ((NU64)14950205415824409292ull), ((NU64)8179122470161673908ull), ((NU64)9343878384890255807ull), ((NU64)14335323580705822000ull), ((NU64)11679847981112819759ull), ((NU64)13307468457454889596ull), ((NU64)14599809976391024699ull), ((NU64)12022649553391224092ull), ((NU64)18249762470488780874ull), ((NU64)10416625923311642211ull), ((NU64)11406101544055488046ull), ((NU64)11122077220497164286ull), ((NU64)14257626930069360058ull), ((NU64)4679224488766679549ull), ((NU64)17822033662586700072ull), ((NU64)15072402647813125244ull), ((NU64)11138771039116687545ull), ((NU64)9420251654883203278ull), ((NU64)13923463798895859431ull), ((NU64)16387000587031392001ull), ((NU64)17404329748619824289ull), ((NU64)15872064715361852097ull), ((NU64)10877706092887390181ull), ((NU64)3002511419460075705ull), ((NU64)13597132616109237726ull), ((NU64)8364825292752482535ull), ((NU64)16996415770136547158ull), ((NU64)1232659579085827361ull), ((NU64)10622759856335341973ull), ((NU64)14605470292210805812ull), ((NU64)13278449820419177467ull), ((NU64)4421779809981343554ull), ((NU64)16598062275523971834ull), ((NU64)915538744049291538ull), ((NU64)10373788922202482396ull), ((NU64)5183897733458195115ull), ((NU64)12967236152753102995ull), ((NU64)6479872166822743894ull), ((NU64)16209045190941378744ull), ((NU64)3488154190101041964ull), ((NU64)10130653244338361715ull), ((NU64)2180096368813151227ull), ((NU64)12663316555422952143ull), ((NU64)16560178516298602746ull), ((NU64)15829145694278690179ull), ((NU64)16088537126945865529ull), ((NU64)9893216058924181362ull), ((NU64)7749492695127472003ull), ((NU64)12366520073655226703ull), ((NU64)463493832054564196ull), ((NU64)15458150092069033378ull), ((NU64)14414425345350368957ull), ((NU64)9661343807543145861ull), ((NU64)13620701859271368502ull), ((NU64)12076679759428932327ull), ((NU64)3190819268807046916ull), ((NU64)15095849699286165408ull), ((NU64)17823582141290972357ull), ((NU64)9434906062053853380ull), ((NU64)11139738838306857723ull), ((NU64)11793632577567316725ull), ((NU64)13924673547883572154ull), ((NU64)14742040721959145907ull), ((NU64)3570783879572301480ull), ((NU64)18427550902448932383ull), ((NU64)18298537904747540562ull), ((NU64)11517219314030582739ull), ((NU64)18354115218108294707ull), ((NU64)14396524142538228424ull), ((NU64)18330958004207980480ull), ((NU64)17995655178172785531ull), ((NU64)4466953431550423984ull), ((NU64)11247284486357990957ull), ((NU64)486002885505321038ull), ((NU64)14059105607947488696ull), ((NU64)5219189625309039202ull), ((NU64)17573882009934360870ull), ((NU64)6523987031636299002ull), ((NU64)10983676256208975543ull), ((NU64)17912549950054850588ull), ((NU64)13729595320261219429ull), ((NU64)17779001419141175331ull), ((NU64)17161994150326524287ull), ((NU64)8388693718644305452ull), ((NU64)10726246343954077679ull), ((NU64)12160462601793772764ull), ((NU64)13407807929942597099ull), ((NU64)10588892233814828051ull), ((NU64)16759759912428246374ull), ((NU64)8624429273841147159ull), ((NU64)10474849945267653984ull), ((NU64)778582277723329070ull), ((NU64)13093562431584567480ull), ((NU64)973227847154161338ull), ((NU64)16366953039480709350ull), ((NU64)1216534808942701673ull), ((NU64)10229345649675443343ull), ((NU64)14595392310871352257ull), ((NU64)12786682062094304179ull), ((NU64)13632554370161802418ull), ((NU64)15983352577617880224ull), ((NU64)12429006944274865118ull), ((NU64)9989595361011175140ull), ((NU64)7768129340171790699ull), ((NU64)12486994201263968925ull), ((NU64)9710161675214738374ull), ((NU64)15608742751579961156ull), ((NU64)16749388112445810871ull), ((NU64)9755464219737475723ull), ((NU64)1244995533423855986ull), ((NU64)12194330274671844653ull), ((NU64)15391302472061983695ull), ((NU64)15242912843339805817ull), ((NU64)5404070034795315907ull), ((NU64)9526820527087378635ull), ((NU64)14906758817815542202ull), ((NU64)11908525658859223294ull), ((NU64)14021762503842039848ull), ((NU64)14885657073574029118ull), ((NU64)8303831092947774002ull), ((NU64)9303535670983768199ull), ((NU64)578208414664970847ull), ((NU64)11629419588729710248ull), ((NU64)14557818573613377271ull), ((NU64)14536774485912137810ull), ((NU64)18197273217016721589ull), ((NU64)18170968107390172263ull), ((NU64)13523219484416126178ull), ((NU64)11356855067118857664ull), ((NU64)15369541205401160717ull), ((NU64)14196068833898572081ull), ((NU64)765182433041899281ull), ((NU64)17745086042373215101ull), ((NU64)5568164059729762005ull), ((NU64)11090678776483259438ull), ((NU64)5785945546544795205ull), ((NU64)13863348470604074297ull), ((NU64)16455803970035769814ull), ((NU64)17329185588255092872ull), ((NU64)6734696907262548556ull), ((NU64)10830740992659433045ull), ((NU64)4209185567039092847ull), ((NU64)13538426240824291306ull), ((NU64)9873167977226253963ull), ((NU64)16923032801030364133ull), ((NU64)3118087934678041646ull), ((NU64)10576895500643977583ull), ((NU64)4254647968387469981ull), ((NU64)13221119375804971979ull), ((NU64)706623942056949572ull), ((NU64)16526399219756214973ull), ((NU64)14718337982853350677ull), ((NU64)10328999512347634358ull), ((NU64)11504804248497038125ull), ((NU64)12911249390434542948ull), ((NU64)5157633273766521849ull), ((NU64)16139061738043178685ull), ((NU64)6447041592208152311ull), ((NU64)10086913586276986678ull), ((NU64)6335244004343789146ull), ((NU64)12608641982846233347ull), ((NU64)17142427042284512241ull), ((NU64)15760802478557791684ull), ((NU64)16816347784428252397ull), ((NU64)9850501549098619803ull), ((NU64)1286845328412881940ull), ((NU64)12313126936373274753ull), ((NU64)15443614715798266137ull), ((NU64)15391408670466593442ull), ((NU64)5469460339465668959ull), ((NU64)9619630419041620901ull), ((NU64)8030098730593431003ull), ((NU64)12024538023802026126ull), ((NU64)14649309431669176658ull), ((NU64)15030672529752532658ull), ((NU64)9088264752731695015ull), ((NU64)9394170331095332911ull), ((NU64)10291851488884697288ull), ((NU64)11742712913869166139ull), ((NU64)8253128342678483706ull), ((NU64)14678391142336457674ull), ((NU64)5704724409920716729ull), ((NU64)18347988927920572092ull), ((NU64)16354277549255671720ull), ((NU64)11467493079950357558ull), ((NU64)998051431430019017ull), ((NU64)14334366349937946947ull), ((NU64)10470936326142299579ull), ((NU64)17917957937422433684ull), ((NU64)8476984389250486570ull), ((NU64)11198723710889021052ull), ((NU64)14521487280136329914ull), ((NU64)13998404638611276315ull), ((NU64)18151859100170412392ull), ((NU64)17498005798264095394ull), ((NU64)18078137856785627587ull), ((NU64)10936253623915059621ull), ((NU64)15910522178918405146ull), ((NU64)13670317029893824527ull), ((NU64)6053094668365842720ull), ((NU64)17087896287367280659ull), ((NU64)2954682317029915496ull), ((NU64)10679935179604550411ull), ((NU64)17987577512639554849ull), ((NU64)13349918974505688014ull), ((NU64)17872785872372055657ull), ((NU64)16687398718132110018ull), ((NU64)13117610303610293764ull), ((NU64)10429624198832568761ull), ((NU64)12810192458183821506ull), ((NU64)13037030248540710952ull), ((NU64)2177682517447613171ull), ((NU64)16296287810675888690ull), ((NU64)2722103146809516464ull), ((NU64)10185179881672430431ull), ((NU64)6313000485183335694ull), ((NU64)12731474852090538039ull), ((NU64)3279564588051781713ull), ((NU64)15914343565113172548ull), ((NU64)17934513790346890853ull), ((NU64)9946464728195732843ull), ((NU64)1985699082112030975ull), ((NU64)12433080910244666053ull), ((NU64)16317181907922202431ull), ((NU64)15541351137805832567ull), ((NU64)6561419329620589327ull), ((NU64)9713344461128645354ull), ((NU64)11018416108653950185ull), ((NU64)12141680576410806693ull), ((NU64)4549648098962661924ull), ((NU64)15177100720513508366ull), ((NU64)10298746142130715309ull), ((NU64)9485687950320942729ull), ((NU64)1825030320404309164ull), ((NU64)11857109937901178411ull), ((NU64)6892973918932774359ull), ((NU64)14821387422376473014ull), ((NU64)4004531380238580045ull), ((NU64)9263367138985295633ull), ((NU64)16337890167931276240ull), ((NU64)11579208923731619542ull), ((NU64)6587304654631931588ull), ((NU64)14474011154664524427ull), ((NU64)17457502855144690293ull), ((NU64)18092513943330655534ull), ((NU64)17210192550503474962ull), ((NU64)11307821214581659709ull), ((NU64)6144684325637283947ull), ((NU64)14134776518227074636ull), ((NU64)12292541425473992838ull), ((NU64)17668470647783843295ull), ((NU64)15365676781842491048ull), ((NU64)11042794154864902059ull), ((NU64)16521077016292638761ull), ((NU64)13803492693581127574ull), ((NU64)16039660251938410547ull), ((NU64)17254365866976409468ull), ((NU64)10826203278068237376ull), ((NU64)10783978666860255917ull), ((NU64)15989749085647424168ull), ((NU64)13479973333575319897ull), ((NU64)6152128301777116498ull), ((NU64)16849966666969149871ull), ((NU64)12301846395648783526ull), ((NU64)10531229166855718669ull), ((NU64)14606183024921571560ull), ((NU64)13164036458569648337ull), ((NU64)4422670725869800738ull), ((NU64)16455045573212060421ull), ((NU64)10140024425764638826ull), ((NU64)10284403483257537763ull), ((NU64)8643358275316593218ull), ((NU64)12855504354071922204ull), ((NU64)6192511825718353619ull), ((NU64)16069380442589902755ull), ((NU64)7740639782147942024ull), ((NU64)10043362776618689222ull), ((NU64)2532056854628769813ull), ((NU64)12554203470773361527ull), ((NU64)12388443105140738074ull), ((NU64)15692754338466701909ull), ((NU64)10873867862998534689ull), ((NU64)9807971461541688693ull), ((NU64)9102010423587778132ull), ((NU64)12259964326927110866ull), ((NU64)15989199047912110569ull), ((NU64)15324955408658888583ull), ((NU64)10763126773035362404ull), ((NU64)9578097130411805364ull), ((NU64)13644483260788183358ull), ((NU64)11972621413014756705ull), ((NU64)17055604075985229198ull), ((NU64)14965776766268445882ull), ((NU64)7484447039699372786ull), ((NU64)9353610478917778676ull), ((NU64)9289465418239495895ull), ((NU64)11692013098647223345ull), ((NU64)11611831772799369869ull), ((NU64)14615016373309029182ull), ((NU64)679731660717048624ull), ((NU64)18268770466636286477ull), ((NU64)10073036612751086588ull), ((NU64)11417981541647679048ull), ((NU64)8601490892183123070ull), ((NU64)14272476927059598810ull), ((NU64)10751863615228903838ull), ((NU64)17840596158824498513ull), ((NU64)4216457482181353989ull), ((NU64)11150372599265311570ull), ((NU64)14164500972431816003ull), ((NU64)13937965749081639463ull), ((NU64)8482254178684994196ull), ((NU64)17422457186352049329ull), ((NU64)5991131704928854841ull), ((NU64)10889035741470030830ull), ((NU64)15273672361649004036ull), ((NU64)13611294676837538538ull), ((NU64)9868718415206479237ull), ((NU64)17014118346046923173ull), ((NU64)3112525982153323238ull), ((NU64)10633823966279326983ull), ((NU64)4251171748059520976ull), ((NU64)13292279957849158729ull), ((NU64)702278666647013315ull), ((NU64)16615349947311448411ull), ((NU64)5489534351736154548ull), ((NU64)10384593717069655257ull), ((NU64)1125115960621402641ull), ((NU64)12980742146337069071ull), ((NU64)6018080969204141205ull), ((NU64)16225927682921336339ull), ((NU64)2910915193077788602ull), ((NU64)10141204801825835211ull), ((NU64)17960223060169475540ull), ((NU64)12676506002282294014ull), ((NU64)17838592806784456521ull), ((NU64)15845632502852867518ull), ((NU64)13074868971625794844ull), ((NU64)9903520314283042199ull), ((NU64)3560107088838733873ull), ((NU64)12379400392853802748ull), ((NU64)18285191916330581054ull), ((NU64)15474250491067253436ull), ((NU64)4409745821703674701ull), ((NU64)9671406556917033397ull), ((NU64)11979463175419572496ull), ((NU64)12089258196146291747ull), ((NU64)1139270913992301908ull), ((NU64)15111572745182864683ull), ((NU64)15259146697772541097ull), ((NU64)9444732965739290427ull), ((NU64)7231123676894144234ull), ((NU64)11805916207174113034ull), ((NU64)4427218577690292388ull), ((NU64)14757395258967641292ull), ((NU64)14757395258967641293ull), ((NU64)9223372036854775808ull), ((NU64)0ull), ((NU64)11529215046068469760ull), ((NU64)0ull), ((NU64)14411518807585587200ull), ((NU64)0ull), ((NU64)18014398509481984000ull), ((NU64)0ull), ((NU64)11258999068426240000ull), ((NU64)0ull), ((NU64)14073748835532800000ull), ((NU64)0ull), ((NU64)17592186044416000000ull), ((NU64)0ull), ((NU64)10995116277760000000ull), ((NU64)0ull), ((NU64)13743895347200000000ull), ((NU64)0ull), ((NU64)17179869184000000000ull), ((NU64)0ull), ((NU64)10737418240000000000ull), ((NU64)0ull), ((NU64)13421772800000000000ull), ((NU64)0ull), ((NU64)16777216000000000000ull), ((NU64)0ull), ((NU64)10485760000000000000ull), ((NU64)0ull), ((NU64)13107200000000000000ull), ((NU64)0ull), ((NU64)16384000000000000000ull), ((NU64)0ull), ((NU64)10240000000000000000ull), ((NU64)0ull), ((NU64)12800000000000000000ull), ((NU64)0ull), ((NU64)16000000000000000000ull), ((NU64)0ull), ((NU64)10000000000000000000ull), ((NU64)0ull), ((NU64)12500000000000000000ull), ((NU64)0ull), ((NU64)15625000000000000000ull), ((NU64)0ull), ((NU64)9765625000000000000ull), ((NU64)0ull), ((NU64)12207031250000000000ull), ((NU64)0ull), ((NU64)15258789062500000000ull), ((NU64)0ull), ((NU64)9536743164062500000ull), ((NU64)0ull), ((NU64)11920928955078125000ull), ((NU64)0ull), ((NU64)14901161193847656250ull), ((NU64)0ull), ((NU64)9313225746154785156ull), ((NU64)4611686018427387904ull), ((NU64)11641532182693481445ull), ((NU64)5764607523034234880ull), ((NU64)14551915228366851806ull), ((NU64)11817445422220181504ull), ((NU64)18189894035458564758ull), ((NU64)5548434740920451072ull), ((NU64)11368683772161602973ull), ((NU64)17302829768357445632ull), ((NU64)14210854715202003717ull), ((NU64)7793479155164643328ull), ((NU64)17763568394002504646ull), ((NU64)14353534962383192064ull), ((NU64)11102230246251565404ull), ((NU64)4359273333062107136ull), ((NU64)13877787807814456755ull), ((NU64)5449091666327633920ull), ((NU64)17347234759768070944ull), ((NU64)2199678564482154496ull), ((NU64)10842021724855044340ull), ((NU64)1374799102801346560ull), ((NU64)13552527156068805425ull), ((NU64)1718498878501683200ull), ((NU64)16940658945086006781ull), ((NU64)6759809616554491904ull), ((NU64)10587911840678754238ull), ((NU64)6530724019560251392ull), ((NU64)13234889800848442797ull), ((NU64)17386777061305090048ull), ((NU64)16543612251060553497ull), ((NU64)7898413271349198848ull), ((NU64)10339757656912845935ull), ((NU64)16465723340661719040ull), ((NU64)12924697071141057419ull), ((NU64)15970468157399760896ull), ((NU64)16155871338926321774ull), ((NU64)15351399178322313216ull), ((NU64)10097419586828951109ull), ((NU64)4982938468024057856ull), ((NU64)12621774483536188886ull), ((NU64)10840359103457460224ull), ((NU64)15777218104420236108ull), ((NU64)4327076842467049472ull), ((NU64)9860761315262647567ull), ((NU64)11927795063396681728ull), ((NU64)12325951644078309459ull), ((NU64)10298057810818464256ull), ((NU64)15407439555097886824ull), ((NU64)8260886245095692416ull), ((NU64)9629649721936179265ull), ((NU64)5163053903184807760ull), ((NU64)12037062152420224081ull), ((NU64)11065503397408397604ull), ((NU64)15046327690525280101ull), ((NU64)18443565265187884909ull), ((NU64)9403954806578300063ull), ((NU64)13833071299956122020ull), ((NU64)11754943508222875079ull), ((NU64)12679653106517764621ull), ((NU64)14693679385278593849ull), ((NU64)11237880364719817872ull), ((NU64)18367099231598242312ull), ((NU64)212292400617608628ull), ((NU64)11479437019748901445ull), ((NU64)132682750386005392ull), ((NU64)14349296274686126806ull), ((NU64)4777539456409894645ull), ((NU64)17936620343357658507ull), ((NU64)15195296357367144114ull), ((NU64)11210387714598536567ull), ((NU64)7191217214140771119ull), ((NU64)14012984643248170709ull), ((NU64)4377335499248575995ull), ((NU64)17516230804060213386ull), ((NU64)10083355392488107898ull), ((NU64)10947644252537633366ull), ((NU64)10913783138732455340ull), ((NU64)13684555315672041708ull), ((NU64)4418856886560793367ull), ((NU64)17105694144590052135ull), ((NU64)5523571108200991709ull), ((NU64)10691058840368782584ull), ((NU64)10369760970266701674ull), ((NU64)13363823550460978230ull), ((NU64)12962201212833377092ull), ((NU64)16704779438076222788ull), ((NU64)6979379479186945558ull), ((NU64)10440487148797639242ull), ((NU64)13585484211346616781ull), ((NU64)13050608935997049053ull), ((NU64)7758483227328495169ull), ((NU64)16313261169996311316ull), ((NU64)14309790052588006865ull), ((NU64)10195788231247694572ull), ((NU64)18166990819722280098ull), ((NU64)12744735289059618216ull), ((NU64)4261994450943298507ull), ((NU64)15930919111324522770ull), ((NU64)5327493063679123134ull), ((NU64)9956824444577826731ull), ((NU64)7941369183226839863ull), ((NU64)12446030555722283414ull), ((NU64)5315025460606161924ull), ((NU64)15557538194652854267ull), ((NU64)15867153862612478214ull), ((NU64)9723461371658033917ull), ((NU64)7611128154919104931ull), ((NU64)12154326714572542396ull), ((NU64)14125596212076269068ull), ((NU64)15192908393215677995ull), ((NU64)17656995265095336336ull), ((NU64)9495567745759798747ull), ((NU64)8729779031470891258ull), ((NU64)11869459682199748434ull), ((NU64)6300537770911226168ull), ((NU64)14836824602749685542ull), ((NU64)17099044250493808518ull), ((NU64)9273015376718553464ull), ((NU64)6075216638131242420ull), ((NU64)11591269220898191830ull), ((NU64)7594020797664053025ull), ((NU64)14489086526122739788ull), ((NU64)269153960225290473ull), ((NU64)18111358157653424735ull), ((NU64)336442450281613091ull), ((NU64)11319598848533390459ull), ((NU64)7127805559067090038ull), ((NU64)14149498560666738074ull), ((NU64)4298070930406474644ull), ((NU64)17686873200833422592ull), ((NU64)14595960699862869113ull), ((NU64)11054295750520889120ull), ((NU64)9122475437414293195ull), ((NU64)13817869688151111400ull), ((NU64)11403094296767866494ull), ((NU64)17272337110188889250ull), ((NU64)14253867870959833118ull), ((NU64)10795210693868055781ull), ((NU64)13520353437777283602ull), ((NU64)13494013367335069727ull), ((NU64)3065383741939440791ull), ((NU64)16867516709168837158ull), ((NU64)17666787732706464701ull), ((NU64)10542197943230523224ull), ((NU64)6430056314514152534ull), ((NU64)13177747429038154030ull), ((NU64)8037570393142690668ull), ((NU64)16472184286297692538ull), ((NU64)823590954573587527ull), ((NU64)10295115178936057836ull), ((NU64)5126430365035880108ull), ((NU64)12868893973670072295ull), ((NU64)6408037956294850135ull), ((NU64)16086117467087590369ull), ((NU64)3398361426941174765ull), ((NU64)10053823416929743980ull), ((NU64)13653190937906703988ull), ((NU64)12567279271162179975ull), ((NU64)17066488672383379985ull), ((NU64)15709099088952724969ull), ((NU64)16721424822051837077ull), ((NU64)9818186930595453106ull), ((NU64)3533361486141316317ull), ((NU64)12272733663244316382ull), ((NU64)13640073894531421205ull), ((NU64)15340917079055395478ull), ((NU64)7826720331309500698ull), ((NU64)9588073174409622174ull), ((NU64)280014188641050032ull), ((NU64)11985091468012027717ull), ((NU64)9573389772656088348ull), ((NU64)14981364335015034646ull), ((NU64)16578423234247498339ull), ((NU64)9363352709384396654ull), ((NU64)5749828502977298558ull), ((NU64)11704190886730495817ull), ((NU64)16410657665576399005ull), ((NU64)14630238608413119772ull), ((NU64)6678264026688335045ull), ((NU64)18287798260516399715ull), ((NU64)8347830033360418806ull), ((NU64)11429873912822749822ull), ((NU64)2911550761636567802ull), ((NU64)14287342391028437277ull), ((NU64)12862810488900485560ull), ((NU64)17859177988785546597ull), ((NU64)2243455055843443238ull), ((NU64)11161986242990966623ull), ((NU64)3708002419115845976ull), ((NU64)13952482803738708279ull), ((NU64)23317005467419566ull), ((NU64)17440603504673385348ull), ((NU64)13864204312116438170ull), ((NU64)10900377190420865842ull), ((NU64)17888499731927549664ull), ((NU64)13625471488026082303ull), ((NU64)13137252628054661272ull), ((NU64)17031839360032602879ull), ((NU64)11809879766640938686ull), ((NU64)10644899600020376799ull), ((NU64)14298703881791668535ull), ((NU64)13306124500025470999ull), ((NU64)13261693833812197764ull), ((NU64)16632655625031838749ull), ((NU64)11965431273837859301ull), ((NU64)10395409765644899218ull), ((NU64)9784237555362356015ull), ((NU64)12994262207056124023ull), ((NU64)3006924907348169211ull), ((NU64)16242827758820155028ull), ((NU64)17593714189467375226ull), ((NU64)10151767349262596893ull), ((NU64)1772699331562333708ull), ((NU64)12689709186578246116ull), ((NU64)6827560182880305039ull), ((NU64)15862136483222807645ull), ((NU64)8534450228600381299ull), ((NU64)9913835302014254778ull), ((NU64)7639874402088932264ull), ((NU64)12392294127517818473ull), ((NU64)326470965756389522ull), ((NU64)15490367659397273091ull), ((NU64)5019774725622874806ull), ((NU64)9681479787123295682ull), ((NU64)831516194300602802ull), ((NU64)12101849733904119602ull), ((NU64)10262767279730529310ull), ((NU64)15127312167380149503ull), ((NU64)3605087062808385830ull), ((NU64)9454570104612593439ull), ((NU64)9170708441896323000ull), ((NU64)11818212630765741799ull), ((NU64)6851699533943015846ull), ((NU64)14772765788457177249ull), ((NU64)3952938399001381903ull), ((NU64)9232978617785735780ull), ((NU64)13999801545444333449ull), ((NU64)11541223272232169725ull), ((NU64)17499751931805416812ull), ((NU64)14426529090290212157ull), ((NU64)8039631859474607303ull), ((NU64)18033161362862765196ull), ((NU64)14661225842770647033ull), ((NU64)11270725851789228247ull), ((NU64)18386638188586430203ull), ((NU64)14088407314736535309ull), ((NU64)18371611717305649850ull), ((NU64)17610509143420669137ull), ((NU64)9129456591349898601ull), ((NU64)11006568214637918210ull), ((NU64)17235125415662156385ull), ((NU64)13758210268297397763ull), ((NU64)12320534732722919674ull), ((NU64)17197762835371747204ull), ((NU64)10788982397476261688ull), ((NU64)10748601772107342002ull), ((NU64)15966486035277439363ull), ((NU64)13435752215134177503ull), ((NU64)10734735507242023396ull), ((NU64)16794690268917721879ull), ((NU64)8806733365625141341ull), ((NU64)10496681418073576174ull), ((NU64)12421737381156795194ull), ((NU64)13120851772591970218ull), ((NU64)6303799689591218185ull), ((NU64)16401064715739962772ull), ((NU64)17103121648843798539ull), ((NU64)10250665447337476733ull), ((NU64)1466078993672598279ull), ((NU64)12813331809171845916ull), ((NU64)6444284760518135752ull), ((NU64)16016664761464807395ull), ((NU64)8055355950647669691ull), ((NU64)10010415475915504622ull), ((NU64)2728754459941099604ull), ((NU64)12513019344894380777ull), ((NU64)12634315111781150314ull), ((NU64)15641274181117975972ull), ((NU64)1957835834444274180ull), ((NU64)9775796363198734982ull), ((NU64)10447019433382447170ull), ((NU64)12219745453998418728ull), ((NU64)3835402254873283155ull), ((NU64)15274681817498023410ull), ((NU64)4794252818591603944ull), ((NU64)9546676135936264631ull), ((NU64)7608094030047140369ull), ((NU64)11933345169920330789ull), ((NU64)4898431519131537557ull), ((NU64)14916681462400413486ull), ((NU64)10734725417341809851ull), ((NU64)9322925914000258429ull), ((NU64)2097517367411243253ull), ((NU64)11653657392500323036ull), ((NU64)7233582727691441970ull), ((NU64)14567071740625403795ull), ((NU64)9041978409614302462ull), ((NU64)18208839675781754744ull), ((NU64)6690786993590490174ull), ((NU64)11380524797363596715ull), ((NU64)4181741870994056359ull), ((NU64)14225655996704495894ull), ((NU64)615491320315182544ull), ((NU64)17782069995880619867ull), ((NU64)9992736187248753989ull), ((NU64)11113793747425387417ull), ((NU64)3939617107816777291ull), ((NU64)13892242184281734271ull), ((NU64)9536207403198359517ull), ((NU64)17365302730352167839ull), ((NU64)7308573235570561493ull), ((NU64)10853314206470104899ull), ((NU64)11485387299872682789ull), ((NU64)13566642758087631124ull), ((NU64)9745048106413465582ull), ((NU64)16958303447609538905ull), ((NU64)12181310133016831978ull), ((NU64)10598939654755961816ull), ((NU64)695789805494438130ull), ((NU64)13248674568444952270ull), ((NU64)869737256868047663ull), ((NU64)16560843210556190337ull), ((NU64)10310543607939835386ull), ((NU64)10350527006597618960ull), ((NU64)17973304801030866876ull), ((NU64)12938158758247023701ull), ((NU64)4019886927579031980ull), ((NU64)16172698447808779626ull), ((NU64)9636544677901177879ull), ((NU64)10107936529880487266ull), ((NU64)10634526442115624078ull), ((NU64)12634920662350609083ull), ((NU64)4069786015789754290ull), ((NU64)15793650827938261354ull), ((NU64)475546501309804958ull), ((NU64)9871031767461413346ull), ((NU64)4908902581746016003ull), ((NU64)12338789709326766682ull), ((NU64)15359500264037295811ull), ((NU64)15423487136658458353ull), ((NU64)9976003293191843956ull), ((NU64)9639679460411536470ull), ((NU64)17764217104313372233ull), ((NU64)12049599325514420588ull), ((NU64)12981899343536939483ull), ((NU64)15061999156893025735ull), ((NU64)16227374179421174354ull), ((NU64)9413749473058141084ull), ((NU64)17059637889779315827ull), ((NU64)11767186841322676356ull), ((NU64)2877803288514593168ull), ((NU64)14708983551653345445ull), ((NU64)3597254110643241460ull), ((NU64)18386229439566681806ull), ((NU64)9108253656731439729ull), ((NU64)11491393399729176129ull), ((NU64)1080972517029761926ull), ((NU64)14364241749661470161ull), ((NU64)5962901664714590312ull), ((NU64)17955302187076837701ull), ((NU64)12065313099320625794ull), ((NU64)11222063866923023563ull), ((NU64)9846663696289085073ull), ((NU64)14027579833653779454ull), ((NU64)7696643601933968437ull), ((NU64)17534474792067224318ull), ((NU64)397432465562684739ull), ((NU64)10959046745042015198ull), ((NU64)14083453346258841674ull), ((NU64)13698808431302518998ull), ((NU64)8380944645968776284ull), ((NU64)17123510539128148748ull), ((NU64)1252808770606194547ull), ((NU64)10702194086955092967ull), ((NU64)10006377518483647400ull), ((NU64)13377742608693866209ull), ((NU64)7896285879677171346ull), ((NU64)16722178260867332761ull), ((NU64)14482043368023852087ull), ((NU64)10451361413042082976ull), ((NU64)2133748077373825698ull), ((NU64)13064201766302603720ull), ((NU64)2667185096717282123ull), ((NU64)16330252207878254650ull), ((NU64)3333981370896602653ull), ((NU64)10206407629923909156ull), ((NU64)6695424375237764562ull), ((NU64)12758009537404886445ull), ((NU64)8369280469047205703ull), ((NU64)15947511921756108056ull), ((NU64)15073286604736395033ull), ((NU64)9967194951097567535ull), ((NU64)9420804127960246895ull), ((NU64)12458993688871959419ull), ((NU64)7164319141522920715ull), ((NU64)15573742111089949274ull), ((NU64)4343712908476262990ull), ((NU64)9733588819431218296ull), ((NU64)7326506586225052273ull), ((NU64)12166986024289022870ull), ((NU64)9158133232781315341ull), ((NU64)15208732530361278588ull), ((NU64)2224294504121868368ull), ((NU64)9505457831475799117ull), ((NU64)10613556101930943538ull), ((NU64)11881822289344748896ull), ((NU64)17878631145841067327ull), ((NU64)14852277861680936121ull), ((NU64)3901544858591782542ull), ((NU64)9282673663550585075ull), ((NU64)13967680582688333849ull), ((NU64)11603342079438231344ull), ((NU64)12847914709933029407ull), ((NU64)14504177599297789180ull), ((NU64)16059893387416286759ull), ((NU64)18130221999122236476ull), ((NU64)1628122660560806833ull), ((NU64)11331388749451397797ull), ((NU64)10240948699705280078ull), ((NU64)14164235936814247246ull), ((NU64)17412871893058988002ull), ((NU64)17705294921017809058ull), ((NU64)12542717829468959195ull), ((NU64)11065809325636130661ull), ((NU64)12450884661845487401ull), ((NU64)13832261657045163327ull), ((NU64)1728547772024695539ull), ((NU64)17290327071306454158ull), ((NU64)15995742770313033136ull), ((NU64)10806454419566533849ull), ((NU64)5385653213018257806ull), ((NU64)13508068024458167311ull), ((NU64)11343752534700210161ull), ((NU64)16885085030572709139ull), ((NU64)9568004649947874797ull), ((NU64)10553178144107943212ull), ((NU64)3674159897003727796ull), ((NU64)13191472680134929015ull), ((NU64)4592699871254659745ull), ((NU64)16489340850168661269ull), ((NU64)1129188820640936778ull), ((NU64)10305838031355413293ull), ((NU64)3011586022114279438ull), ((NU64)12882297539194266616ull), ((NU64)8376168546070237202ull), ((NU64)16102871923992833270ull), ((NU64)10470210682587796502ull), ((NU64)10064294952495520794ull), ((NU64)1932195658189984910ull), ((NU64)12580368690619400992ull), ((NU64)11638616609592256945ull), ((NU64)15725460863274251240ull), ((NU64)14548270761990321182ull), ((NU64)9828413039546407025ull), ((NU64)9092669226243950738ull), ((NU64)12285516299433008781ull), ((NU64)15977522551232326327ull), ((NU64)15356895374291260977ull), ((NU64)6136845133758244197ull), ((NU64)9598059608932038110ull), ((NU64)15364743254667372383ull), ((NU64)11997574511165047638ull), ((NU64)9982557031479439671ull), ((NU64)14996968138956309548ull), ((NU64)3254824252494523781ull), ((NU64)9373105086847693467ull), ((NU64)11257637194663853171ull), ((NU64)11716381358559616834ull), ((NU64)9460360474902428559ull), ((NU64)14645476698199521043ull), ((NU64)2602078556773259891ull), ((NU64)18306845872749401303ull), ((NU64)17087656251248738576ull), ((NU64)11441778670468375814ull), ((NU64)17597314184671543466ull), ((NU64)14302223338085469768ull), ((NU64)12773270693984653525ull), ((NU64)17877779172606837210ull), ((NU64)15966588367480816906ull), ((NU64)11173611982879273256ull), ((NU64)14590803748102898470ull), ((NU64)13967014978599091570ull), ((NU64)18238504685128623088ull), ((NU64)17458768723248864463ull), ((NU64)13574758819556003052ull), ((NU64)10911730452030540289ull), ((NU64)15401753289863583763ull), ((NU64)13639663065038175362ull), ((NU64)5417133557047315992ull), ((NU64)17049578831297719202ull), ((NU64)15994788983163920798ull), ((NU64)10655986769561074501ull), ((NU64)14608429132904838403ull), ((NU64)13319983461951343127ull), ((NU64)4425478360848884291ull), ((NU64)16649979327439178909ull), ((NU64)920161932633717460ull), ((NU64)10406237079649486818ull), ((NU64)2880944217109767365ull), ((NU64)13007796349561858522ull), ((NU64)12824552308241985014ull), ((NU64)16259745436952323153ull), ((NU64)6807318348447705459ull), ((NU64)10162340898095201970ull), ((NU64)15783789013848285672ull), ((NU64)12702926122619002463ull), ((NU64)10506364230455581282ull), ((NU64)15878657653273753079ull), ((NU64)8521269269642088699ull), ((NU64)9924161033296095674ull), ((NU64)12243322321167387293ull), ((NU64)12405201291620119593ull), ((NU64)6080780864604458308ull), ((NU64)15506501614525149491ull), ((NU64)12212662099182960789ull), ((NU64)9691563509078218432ull), ((NU64)5327070802775656541ull), ((NU64)12114454386347773040ull), ((NU64)6658838503469570676ull), ((NU64)15143067982934716300ull), ((NU64)8323548129336963345ull), ((NU64)9464417489334197687ull), ((NU64)14425589617690377899ull), ((NU64)11830521861667747109ull), ((NU64)13420301003685584469ull), ((NU64)14788152327084683887ull), ((NU64)2940318199324816875ull), ((NU64)9242595204427927429ull), ((NU64)8755227902219092403ull), ((NU64)11553244005534909286ull), ((NU64)15555720896201253407ull), ((NU64)14441555006918636608ull), ((NU64)10221279083396790951ull), ((NU64)18051943758648295760ull), ((NU64)12776598854245988689ull), ((NU64)11282464849155184850ull), ((NU64)7985374283903742931ull), ((NU64)14103081061443981063ull), ((NU64)758345818024902856ull), ((NU64)17628851326804976328ull), ((NU64)14782990327813292282ull), ((NU64)11018032079253110205ull), ((NU64)9239368954883307676ull), ((NU64)13772540099066387756ull), ((NU64)16160897212031522499ull), ((NU64)17215675123832984696ull), ((NU64)1754377441329851508ull), ((NU64)10759796952395615435ull), ((NU64)1096485900831157192ull), ((NU64)13449746190494519293ull), ((NU64)15205665431321110202ull), ((NU64)16812182738118149117ull), ((NU64)5172023733869224041ull), ((NU64)10507614211323843198ull), ((NU64)5538357842881958977ull), ((NU64)13134517764154803997ull), ((NU64)16146319340457224530ull), ((NU64)16418147205193504997ull), ((NU64)6347841120289366950ull), ((NU64)10261342003245940623ull), ((NU64)6273243709394548296ull)}}
;
X60Qt_0_IAarrayAuS16ZS65_decf3yauh1 const LeftShiftTable_0_decf3yauh1 = {
  .a = {
    ((NU16)0ull), ((NU16)2048ull), ((NU16)2049ull), ((NU16)2051ull), ((NU16)4102ull), ((NU16)4105ull), ((NU16)4109ull), ((NU16)6162ull), ((NU16)6167ull), ((NU16)6173ull), ((NU16)8228ull), ((NU16)8235ull), ((NU16)8243ull), ((NU16)8252ull), ((NU16)10310ull), ((NU16)10320ull), ((NU16)10331ull), ((NU16)12391ull), ((NU16)12403ull), ((NU16)12416ull), ((NU16)14478ull), ((NU16)14492ull), ((NU16)14507ull), ((NU16)14523ull), ((NU16)16588ull), ((NU16)16605ull), ((NU16)16623ull), ((NU16)18690ull), ((NU16)18709ull), ((NU16)18729ull), ((NU16)20798ull), ((NU16)20819ull), ((NU16)20841ull), ((NU16)20864ull), ((NU16)22936ull), ((NU16)22960ull), ((NU16)22985ull), ((NU16)25059ull), ((NU16)25085ull), ((NU16)25112ull), ((NU16)27188ull), ((NU16)27216ull), ((NU16)27245ull), ((NU16)27275ull), ((NU16)29354ull), ((NU16)29385ull), ((NU16)29417ull), ((NU16)31498ull), ((NU16)31531ull), ((NU16)31565ull), ((NU16)33648ull), ((NU16)33683ull), ((NU16)33719ull), ((NU16)33756ull), ((NU16)35842ull), ((NU16)35880ull), ((NU16)35919ull), ((NU16)38007ull), ((NU16)38047ull), ((NU16)38088ull), ((NU16)40178ull), ((NU16)1308ull), ((NU16)1308ull), ((NU16)1308ull), ((NU16)1308ull)}}
;
X60Qt_0_IAarrayAuS8ZS1308_decf3yauh1 const LeftShiftPow5_0_decf3yauh1 = {
  .a = {
    ((NU8)5ull), ((NU8)2ull), ((NU8)5ull), ((NU8)1ull), ((NU8)2ull), ((NU8)5ull), ((NU8)6ull), ((NU8)2ull), ((NU8)5ull), ((NU8)3ull), ((NU8)1ull), ((NU8)2ull), ((NU8)5ull), ((NU8)1ull), ((NU8)5ull), ((NU8)6ull), ((NU8)2ull), ((NU8)5ull), ((NU8)7ull), ((NU8)8ull), ((NU8)1ull), ((NU8)2ull), ((NU8)5ull), ((NU8)3ull), ((NU8)9ull), ((NU8)0ull), ((NU8)6ull), ((NU8)2ull), ((NU8)5ull), ((NU8)1ull), ((NU8)9ull), ((NU8)5ull), ((NU8)3ull), ((NU8)1ull), ((NU8)2ull), ((NU8)5ull), ((NU8)9ull), ((NU8)7ull), ((NU8)6ull), ((NU8)5ull), ((NU8)6ull), ((NU8)2ull), ((NU8)5ull), ((NU8)4ull), ((NU8)8ull), ((NU8)8ull), ((NU8)2ull), ((NU8)8ull), ((NU8)1ull), ((NU8)2ull), ((NU8)5ull), ((NU8)2ull), ((NU8)4ull), ((NU8)4ull), ((NU8)1ull), ((NU8)4ull), ((NU8)0ull), ((NU8)6ull), ((NU8)2ull), ((NU8)5ull), ((NU8)1ull), ((NU8)2ull), ((NU8)2ull), ((NU8)0ull), ((NU8)7ull), ((NU8)0ull), ((NU8)3ull), ((NU8)1ull), ((NU8)2ull), ((NU8)5ull), ((NU8)6ull), ((NU8)1ull), ((NU8)0ull), ((NU8)3ull), ((NU8)5ull), ((NU8)1ull), ((NU8)5ull), ((NU8)6ull), ((NU8)2ull), ((NU8)5ull), ((NU8)3ull), ((NU8)0ull), ((NU8)5ull), ((NU8)1ull), ((NU8)7ull), ((NU8)5ull), ((NU8)7ull), ((NU8)8ull), ((NU8)1ull), ((NU8)2ull), ((NU8)5ull), ((NU8)1ull), ((NU8)5ull), ((NU8)2ull), ((NU8)5ull), ((NU8)8ull), ((NU8)7ull), ((NU8)8ull), ((NU8)9ull), ((NU8)0ull), ((NU8)6ull), ((NU8)2ull), ((NU8)5ull), ((NU8)7ull), ((NU8)6ull), ((NU8)2ull), ((NU8)9ull), ((NU8)3ull), ((NU8)9ull), ((NU8)4ull), ((NU8)5ull), ((NU8)3ull), ((NU8)1ull), ((NU8)2ull), ((NU8)5ull), ((NU8)3ull), ((NU8)8ull), ((NU8)1ull), ((NU8)4ull), ((NU8)6ull), ((NU8)9ull), ((NU8)7ull), ((NU8)2ull), ((NU8)6ull), ((NU8)5ull), ((NU8)6ull), ((NU8)2ull), ((NU8)5ull), ((NU8)1ull), ((NU8)9ull), ((NU8)0ull), ((NU8)7ull), ((NU8)3ull), ((NU8)4ull), ((NU8)8ull), ((NU8)6ull), ((NU8)3ull), ((NU8)2ull), ((NU8)8ull), ((NU8)1ull), ((NU8)2ull), ((NU8)5ull), ((NU8)9ull), ((NU8)5ull), ((NU8)3ull), ((NU8)6ull), ((NU8)7ull), ((NU8)4ull), ((NU8)3ull), ((NU8)1ull), ((NU8)6ull), ((NU8)4ull), ((NU8)0ull), ((NU8)6ull), ((NU8)2ull), ((NU8)5ull), ((NU8)4ull), ((NU8)7ull), ((NU8)6ull), ((NU8)8ull), ((NU8)3ull), ((NU8)7ull), ((NU8)1ull), ((NU8)5ull), ((NU8)8ull), ((NU8)2ull), ((NU8)0ull), ((NU8)3ull), ((NU8)1ull), ((NU8)2ull), ((NU8)5ull), ((NU8)2ull), ((NU8)3ull), ((NU8)8ull), ((NU8)4ull), ((NU8)1ull), ((NU8)8ull), ((NU8)5ull), ((NU8)7ull), ((NU8)9ull), ((NU8)1ull), ((NU8)0ull), ((NU8)1ull), ((NU8)5ull), ((NU8)6ull), ((NU8)2ull), ((NU8)5ull), ((NU8)1ull), ((NU8)1ull), ((NU8)9ull), ((NU8)2ull), ((NU8)0ull), ((NU8)9ull), ((NU8)2ull), ((NU8)8ull), ((NU8)9ull), ((NU8)5ull), ((NU8)5ull), ((NU8)0ull), ((NU8)7ull), ((NU8)8ull), ((NU8)1ull), ((NU8)2ull), ((NU8)5ull), ((NU8)5ull), ((NU8)9ull), ((NU8)6ull), ((NU8)0ull), ((NU8)4ull), ((NU8)6ull), ((NU8)4ull), ((NU8)4ull), ((NU8)7ull), ((NU8)7ull), ((NU8)5ull), ((NU8)3ull), ((NU8)9ull), ((NU8)0ull), ((NU8)6ull), ((NU8)2ull), ((NU8)5ull), ((NU8)2ull), ((NU8)9ull), ((NU8)8ull), ((NU8)0ull), ((NU8)2ull), ((NU8)3ull), ((NU8)2ull), ((NU8)2ull), ((NU8)3ull), ((NU8)8ull), ((NU8)7ull), ((NU8)6ull), ((NU8)9ull), ((NU8)5ull), ((NU8)3ull), ((NU8)1ull), ((NU8)2ull), ((NU8)5ull), ((NU8)1ull), ((NU8)4ull), ((NU8)9ull), ((NU8)0ull), ((NU8)1ull), ((NU8)1ull), ((NU8)6ull), ((NU8)1ull), ((NU8)1ull), ((NU8)9ull), ((NU8)3ull), ((NU8)8ull), ((NU8)4ull), ((NU8)7ull), ((NU8)6ull), ((NU8)5ull), ((NU8)6ull), ((NU8)2ull), ((NU8)5ull), ((NU8)7ull), ((NU8)4ull), ((NU8)5ull), ((NU8)0ull), ((NU8)5ull), ((NU8)8ull), ((NU8)0ull), ((NU8)5ull), ((NU8)9ull), ((NU8)6ull), ((NU8)9ull), ((NU8)2ull), ((NU8)3ull), ((NU8)8ull), ((NU8)2ull), ((NU8)8ull), ((NU8)1ull), ((NU8)2ull), ((NU8)5ull), ((NU8)3ull), ((NU8)7ull), ((NU8)2ull), ((NU8)5ull), ((NU8)2ull), ((NU8)9ull), ((NU8)0ull), ((NU8)2ull), ((NU8)9ull), ((NU8)8ull), ((NU8)4ull), ((NU8)6ull), ((NU8)1ull), ((NU8)9ull), ((NU8)1ull), ((NU8)4ull), ((NU8)0ull), ((NU8)6ull), ((NU8)2ull), ((NU8)5ull), ((NU8)1ull), ((NU8)8ull), ((NU8)6ull), ((NU8)2ull), ((NU8)6ull), ((NU8)4ull), ((NU8)5ull), ((NU8)1ull), ((NU8)4ull), ((NU8)9ull), ((NU8)2ull), ((NU8)3ull), ((NU8)0ull), ((NU8)9ull), ((NU8)5ull), ((NU8)7ull), ((NU8)0ull), ((NU8)3ull), ((NU8)1ull), ((NU8)2ull), ((NU8)5ull), ((NU8)9ull), ((NU8)3ull), ((NU8)1ull), ((NU8)3ull), ((NU8)2ull), ((NU8)2ull), ((NU8)5ull), ((NU8)7ull), ((NU8)4ull), ((NU8)6ull), ((NU8)1ull), ((NU8)5ull), ((NU8)4ull), ((NU8)7ull), ((NU8)8ull), ((NU8)5ull), ((NU8)1ull), ((NU8)5ull), ((NU8)6ull), ((NU8)2ull), ((NU8)5ull), ((NU8)4ull), ((NU8)6ull), ((NU8)5ull), ((NU8)6ull), ((NU8)6ull), ((NU8)1ull), ((NU8)2ull), ((NU8)8ull), ((NU8)7ull), ((NU8)3ull), ((NU8)0ull), ((NU8)7ull), ((NU8)7ull), ((NU8)3ull), ((NU8)9ull), ((NU8)2ull), ((NU8)5ull), ((NU8)7ull), ((NU8)8ull), ((NU8)1ull), ((NU8)2ull), ((NU8)5ull), ((NU8)2ull), ((NU8)3ull), ((NU8)2ull), ((NU8)8ull), ((NU8)3ull), ((NU8)0ull), ((NU8)6ull), ((NU8)4ull), ((NU8)3ull), ((NU8)6ull), ((NU8)5ull), ((NU8)3ull), ((NU8)8ull), ((NU8)6ull), ((NU8)9ull), ((NU8)6ull), ((NU8)2ull), ((NU8)8ull), ((NU8)9ull), ((NU8)0ull), ((NU8)6ull), ((NU8)2ull), ((NU8)5ull), ((NU8)1ull), ((NU8)1ull), ((NU8)6ull), ((NU8)4ull), ((NU8)1ull), ((NU8)5ull), ((NU8)3ull), ((NU8)2ull), ((NU8)1ull), ((NU8)8ull), ((NU8)2ull), ((NU8)6ull), ((NU8)9ull), ((NU8)3ull), ((NU8)4ull), ((NU8)8ull), ((NU8)1ull), ((NU8)4ull), ((NU8)4ull), ((NU8)5ull), ((NU8)3ull), ((NU8)1ull), ((NU8)2ull), ((NU8)5ull), ((NU8)5ull), ((NU8)8ull), ((NU8)2ull), ((NU8)0ull), ((NU8)7ull), ((NU8)6ull), ((NU8)6ull), ((NU8)0ull), ((NU8)9ull), ((NU8)1ull), ((NU8)3ull), ((NU8)4ull), ((NU8)6ull), ((NU8)7ull), ((NU8)4ull), ((NU8)0ull), ((NU8)7ull), ((NU8)2ull), ((NU8)2ull), ((NU8)6ull), ((NU8)5ull), ((NU8)6ull), ((NU8)2ull), ((NU8)5ull), ((NU8)2ull), ((NU8)9ull), ((NU8)1ull), ((NU8)0ull), ((NU8)3ull), ((NU8)8ull), ((NU8)3ull), ((NU8)0ull), ((NU8)4ull), ((NU8)5ull), ((NU8)6ull), ((NU8)7ull), ((NU8)3ull), ((NU8)3ull), ((NU8)7ull), ((NU8)0ull), ((NU8)3ull), ((NU8)6ull), ((NU8)1ull), ((NU8)3ull), ((NU8)2ull), ((NU8)8ull), ((NU8)1ull), ((NU8)2ull), ((NU8)5ull), ((NU8)1ull), ((NU8)4ull), ((NU8)5ull), ((NU8)5ull), ((NU8)1ull), ((NU8)9ull), ((NU8)1ull), ((NU8)5ull), ((NU8)2ull), ((NU8)2ull), ((NU8)8ull), ((NU8)3ull), ((NU8)6ull), ((NU8)6ull), ((NU8)8ull), ((NU8)5ull), ((NU8)1ull), ((NU8)8ull), ((NU8)0ull), ((NU8)6ull), ((NU8)6ull), ((NU8)4ull), ((NU8)0ull), ((NU8)6ull), ((NU8)2ull), ((NU8)5ull), ((NU8)7ull), ((NU8)2ull), ((NU8)7ull), ((NU8)5ull), ((NU8)9ull), ((NU8)5ull), ((NU8)7ull), ((NU8)6ull), ((NU8)1ull), ((NU8)4ull), ((NU8)1ull), ((NU8)8ull), ((NU8)3ull), ((NU8)4ull), ((NU8)2ull), ((NU8)5ull), ((NU8)9ull), ((NU8)0ull), ((NU8)3ull), ((NU8)3ull), ((NU8)2ull), ((NU8)0ull), ((NU8)3ull), ((NU8)1ull), ((NU8)2ull), ((NU8)5ull), ((NU8)3ull), ((NU8)6ull), ((NU8)3ull), ((NU8)7ull), ((NU8)9ull), ((NU8)7ull), ((NU8)8ull), ((NU8)8ull), ((NU8)0ull), ((NU8)7ull), ((NU8)0ull), ((NU8)9ull), ((NU8)1ull), ((NU8)7ull), ((NU8)1ull), ((NU8)2ull), ((NU8)9ull), ((NU8)5ull), ((NU8)1ull), ((NU8)6ull), ((NU8)6ull), ((NU8)0ull), ((NU8)1ull), ((NU8)5ull), ((NU8)6ull), ((NU8)2ull), ((NU8)5ull), ((NU8)1ull), ((NU8)8ull), ((NU8)1ull), ((NU8)8ull), ((NU8)9ull), ((NU8)8ull), ((NU8)9ull), ((NU8)4ull), ((NU8)0ull), ((NU8)3ull), ((NU8)5ull), ((NU8)4ull), ((NU8)5ull), ((NU8)8ull), ((NU8)5ull), ((NU8)6ull), ((NU8)4ull), ((NU8)7ull), ((NU8)5ull), ((NU8)8ull), ((NU8)3ull), ((NU8)0ull), ((NU8)0ull), ((NU8)7ull), ((NU8)8ull), ((NU8)1ull), ((NU8)2ull), ((NU8)5ull), ((NU8)9ull), ((NU8)0ull), ((NU8)9ull), ((NU8)4ull), ((NU8)9ull), ((NU8)4ull), ((NU8)7ull), ((NU8)0ull), ((NU8)1ull), ((NU8)7ull), ((NU8)7ull), ((NU8)2ull), ((NU8)9ull), ((NU8)2ull), ((NU8)8ull), ((NU8)2ull), ((NU8)3ull), ((NU8)7ull), ((NU8)9ull), ((NU8)1ull), ((NU8)5ull), ((NU8)0ull), ((NU8)3ull), ((NU8)9ull), ((NU8)0ull), ((NU8)6ull), ((NU8)2ull), ((NU8)5ull), ((NU8)4ull), ((NU8)5ull), ((NU8)4ull), ((NU8)7ull), ((NU8)4ull), ((NU8)7ull), ((NU8)3ull), ((NU8)5ull), ((NU8)0ull), ((NU8)8ull), ((NU8)8ull), ((NU8)6ull), ((NU8)4ull), ((NU8)6ull), ((NU8)4ull), ((NU8)1ull), ((NU8)1ull), ((NU8)8ull), ((NU8)9ull), ((NU8)5ull), ((NU8)7ull), ((NU8)5ull), ((NU8)1ull), ((NU8)9ull), ((NU8)5ull), ((NU8)3ull), ((NU8)1ull), ((NU8)2ull), ((NU8)5ull), ((NU8)2ull), ((NU8)2ull), ((NU8)7ull), ((NU8)3ull), ((NU8)7ull), ((NU8)3ull), ((NU8)6ull), ((NU8)7ull), ((NU8)5ull), ((NU8)4ull), ((NU8)4ull), ((NU8)3ull), ((NU8)2ull), ((NU8)3ull), ((NU8)2ull), ((NU8)0ull), ((NU8)5ull), ((NU8)9ull), ((NU8)4ull), ((NU8)7ull), ((NU8)8ull), ((NU8)7ull), ((NU8)5ull), ((NU8)9ull), ((NU8)7ull), ((NU8)6ull), ((NU8)5ull), ((NU8)6ull), ((NU8)2ull), ((NU8)5ull), ((NU8)1ull), ((NU8)1ull), ((NU8)3ull), ((NU8)6ull), ((NU8)8ull), ((NU8)6ull), ((NU8)8ull), ((NU8)3ull), ((NU8)7ull), ((NU8)7ull), ((NU8)2ull), ((NU8)1ull), ((NU8)6ull), ((NU8)1ull), ((NU8)6ull), ((NU8)0ull), ((NU8)2ull), ((NU8)9ull), ((NU8)7ull), ((NU8)3ull), ((NU8)9ull), ((NU8)3ull), ((NU8)7ull), ((NU8)9ull), ((NU8)8ull), ((NU8)8ull), ((NU8)2ull), ((NU8)8ull), ((NU8)1ull), ((NU8)2ull), ((NU8)5ull), ((NU8)5ull), ((NU8)6ull), ((NU8)8ull), ((NU8)4ull), ((NU8)3ull), ((NU8)4ull), ((NU8)1ull), ((NU8)8ull), ((NU8)8ull), ((NU8)6ull), ((NU8)0ull), ((NU8)8ull), ((NU8)0ull), ((NU8)8ull), ((NU8)0ull), ((NU8)1ull), ((NU8)4ull), ((NU8)8ull), ((NU8)6ull), ((NU8)9ull), ((NU8)6ull), ((NU8)8ull), ((NU8)9ull), ((NU8)9ull), ((NU8)4ull), ((NU8)1ull), ((NU8)4ull), ((NU8)0ull), ((NU8)6ull), ((NU8)2ull), ((NU8)5ull), ((NU8)2ull), ((NU8)8ull), ((NU8)4ull), ((NU8)2ull), ((NU8)1ull), ((NU8)7ull), ((NU8)0ull), ((NU8)9ull), ((NU8)4ull), ((NU8)3ull), ((NU8)0ull), ((NU8)4ull), ((NU8)0ull), ((NU8)4ull), ((NU8)0ull), ((NU8)0ull), ((NU8)7ull), ((NU8)4ull), ((NU8)3ull), ((NU8)4ull), ((NU8)8ull), ((NU8)4ull), ((NU8)4ull), ((NU8)9ull), ((NU8)7ull), ((NU8)0ull), ((NU8)7ull), ((NU8)0ull), ((NU8)3ull), ((NU8)1ull), ((NU8)2ull), ((NU8)5ull), ((NU8)1ull), ((NU8)4ull), ((NU8)2ull), ((NU8)1ull), ((NU8)0ull), ((NU8)8ull), ((NU8)5ull), ((NU8)4ull), ((NU8)7ull), ((NU8)1ull), ((NU8)5ull), ((NU8)2ull), ((NU8)0ull), ((NU8)2ull), ((NU8)0ull), ((NU8)0ull), ((NU8)3ull), ((NU8)7ull), ((NU8)1ull), ((NU8)7ull), ((NU8)4ull), ((NU8)2ull), ((NU8)2ull), ((NU8)4ull), ((NU8)8ull), ((NU8)5ull), ((NU8)3ull), ((NU8)5ull), ((NU8)1ull), ((NU8)5ull), ((NU8)6ull), ((NU8)2ull), ((NU8)5ull), ((NU8)7ull), ((NU8)1ull), ((NU8)0ull), ((NU8)5ull), ((NU8)4ull), ((NU8)2ull), ((NU8)7ull), ((NU8)3ull), ((NU8)5ull), ((NU8)7ull), ((NU8)6ull), ((NU8)0ull), ((NU8)1ull), ((NU8)0ull), ((NU8)0ull), ((NU8)1ull), ((NU8)8ull), ((NU8)5ull), ((NU8)8ull), ((NU8)7ull), ((NU8)1ull), ((NU8)1ull), ((NU8)2ull), ((NU8)4ull), ((NU8)2ull), ((NU8)6ull), ((NU8)7ull), ((NU8)5ull), ((NU8)7ull), ((NU8)8ull), ((NU8)1ull), ((NU8)2ull), ((NU8)5ull), ((NU8)3ull), ((NU8)5ull), ((NU8)5ull), ((NU8)2ull), ((NU8)7ull), ((NU8)1ull), ((NU8)3ull), ((NU8)6ull), ((NU8)7ull), ((NU8)8ull), ((NU8)8ull), ((NU8)0ull), ((NU8)0ull), ((NU8)5ull), ((NU8)0ull), ((NU8)0ull), ((NU8)9ull), ((NU8)2ull), ((NU8)9ull), ((NU8)3ull), ((NU8)5ull), ((NU8)5ull), ((NU8)6ull), ((NU8)2ull), ((NU8)1ull), ((NU8)3ull), ((NU8)3ull), ((NU8)7ull), ((NU8)8ull), ((NU8)9ull), ((NU8)0ull), ((NU8)6ull), ((NU8)2ull), ((NU8)5ull), ((NU8)1ull), ((NU8)7ull), ((NU8)7ull), ((NU8)6ull), ((NU8)3ull), ((NU8)5ull), ((NU8)6ull), ((NU8)8ull), ((NU8)3ull), ((NU8)9ull), ((NU8)4ull), ((NU8)0ull), ((NU8)0ull), ((NU8)2ull), ((NU8)5ull), ((NU8)0ull), ((NU8)4ull), ((NU8)6ull), ((NU8)4ull), ((NU8)6ull), ((NU8)7ull), ((NU8)7ull), ((NU8)8ull), ((NU8)1ull), ((NU8)0ull), ((NU8)6ull), ((NU8)6ull), ((NU8)8ull), ((NU8)9ull), ((NU8)4ull), ((NU8)5ull), ((NU8)3ull), ((NU8)1ull), ((NU8)2ull), ((NU8)5ull), ((NU8)8ull), ((NU8)8ull), ((NU8)8ull), ((NU8)1ull), ((NU8)7ull), ((NU8)8ull), ((NU8)4ull), ((NU8)1ull), ((NU8)9ull), ((NU8)7ull), ((NU8)0ull), ((NU8)0ull), ((NU8)1ull), ((NU8)2ull), ((NU8)5ull), ((NU8)2ull), ((NU8)3ull), ((NU8)2ull), ((NU8)3ull), ((NU8)3ull), ((NU8)8ull), ((NU8)9ull), ((NU8)0ull), ((NU8)5ull), ((NU8)3ull), ((NU8)3ull), ((NU8)4ull), ((NU8)4ull), ((NU8)7ull), ((NU8)2ull), ((NU8)6ull), ((NU8)5ull), ((NU8)6ull), ((NU8)2ull), ((NU8)5ull), ((NU8)4ull), ((NU8)4ull), ((NU8)4ull), ((NU8)0ull), ((NU8)8ull), ((NU8)9ull), ((NU8)2ull), ((NU8)0ull), ((NU8)9ull), ((NU8)8ull), ((NU8)5ull), ((NU8)0ull), ((NU8)0ull), ((NU8)6ull), ((NU8)2ull), ((NU8)6ull), ((NU8)1ull), ((NU8)6ull), ((NU8)1ull), ((NU8)6ull), ((NU8)9ull), ((NU8)4ull), ((NU8)5ull), ((NU8)2ull), ((NU8)6ull), ((NU8)6ull), ((NU8)7ull), ((NU8)2ull), ((NU8)3ull), ((NU8)6ull), ((NU8)3ull), ((NU8)2ull), ((NU8)8ull), ((NU8)1ull), ((NU8)2ull), ((NU8)5ull), ((NU8)2ull), ((NU8)2ull), ((NU8)2ull), ((NU8)0ull), ((NU8)4ull), ((NU8)4ull), ((NU8)6ull), ((NU8)0ull), ((NU8)4ull), ((NU8)9ull), ((NU8)2ull), ((NU8)5ull), ((NU8)0ull), ((NU8)3ull), ((NU8)1ull), ((NU8)3ull), ((NU8)0ull), ((NU8)8ull), ((NU8)0ull), ((NU8)8ull), ((NU8)4ull), ((NU8)7ull), ((NU8)2ull), ((NU8)6ull), ((NU8)3ull), ((NU8)3ull), ((NU8)3ull), ((NU8)6ull), ((NU8)1ull), ((NU8)8ull), ((NU8)1ull), ((NU8)6ull), ((NU8)4ull), ((NU8)0ull), ((NU8)6ull), ((NU8)2ull), ((NU8)5ull), ((NU8)1ull), ((NU8)1ull), ((NU8)1ull), ((NU8)0ull), ((NU8)2ull), ((NU8)2ull), ((NU8)3ull), ((NU8)0ull), ((NU8)2ull), ((NU8)4ull), ((NU8)6ull), ((NU8)2ull), ((NU8)5ull), ((NU8)1ull), ((NU8)5ull), ((NU8)6ull), ((NU8)5ull), ((NU8)4ull), ((NU8)0ull), ((NU8)4ull), ((NU8)2ull), ((NU8)3ull), ((NU8)6ull), ((NU8)3ull), ((NU8)1ull), ((NU8)6ull), ((NU8)6ull), ((NU8)8ull), ((NU8)0ull), ((NU8)9ull), ((NU8)0ull), ((NU8)8ull), ((NU8)2ull), ((NU8)0ull), ((NU8)3ull), ((NU8)1ull), ((NU8)2ull), ((NU8)5ull), ((NU8)5ull), ((NU8)5ull), ((NU8)5ull), ((NU8)1ull), ((NU8)1ull), ((NU8)1ull), ((NU8)5ull), ((NU8)1ull), ((NU8)2ull), ((NU8)3ull), ((NU8)1ull), ((NU8)2ull), ((NU8)5ull), ((NU8)7ull), ((NU8)8ull), ((NU8)2ull), ((NU8)7ull), ((NU8)0ull), ((NU8)2ull), ((NU8)1ull), ((NU8)1ull), ((NU8)8ull), ((NU8)1ull), ((NU8)5ull), ((NU8)8ull), ((NU8)3ull), ((NU8)4ull), ((NU8)0ull), ((NU8)4ull), ((NU8)5ull), ((NU8)4ull), ((NU8)1ull), ((NU8)0ull), ((NU8)1ull), ((NU8)5ull), ((NU8)6ull), ((NU8)2ull), ((NU8)5ull), ((NU8)2ull), ((NU8)7ull), ((NU8)7ull), ((NU8)5ull), ((NU8)5ull), ((NU8)5ull), ((NU8)7ull), ((NU8)5ull), ((NU8)6ull), ((NU8)1ull), ((NU8)5ull), ((NU8)6ull), ((NU8)2ull), ((NU8)8ull), ((NU8)9ull), ((NU8)1ull), ((NU8)3ull), ((NU8)5ull), ((NU8)1ull), ((NU8)0ull), ((NU8)5ull), ((NU8)9ull), ((NU8)0ull), ((NU8)7ull), ((NU8)9ull), ((NU8)1ull), ((NU8)7ull), ((NU8)0ull), ((NU8)2ull), ((NU8)2ull), ((NU8)7ull), ((NU8)0ull), ((NU8)5ull), ((NU8)0ull), ((NU8)7ull), ((NU8)8ull), ((NU8)1ull), ((NU8)2ull), ((NU8)5ull), ((NU8)1ull), ((NU8)3ull), ((NU8)8ull), ((NU8)7ull), ((NU8)7ull), ((NU8)7ull), ((NU8)8ull), ((NU8)7ull), ((NU8)8ull), ((NU8)0ull), ((NU8)7ull), ((NU8)8ull), ((NU8)1ull), ((NU8)4ull), ((NU8)4ull), ((NU8)5ull), ((NU8)6ull), ((NU8)7ull), ((NU8)5ull), ((NU8)5ull), ((NU8)2ull), ((NU8)9ull), ((NU8)5ull), ((NU8)3ull), ((NU8)9ull), ((NU8)5ull), ((NU8)8ull), ((NU8)5ull), ((NU8)1ull), ((NU8)1ull), ((NU8)3ull), ((NU8)5ull), ((NU8)2ull), ((NU8)5ull), ((NU8)3ull), ((NU8)9ull), ((NU8)0ull), ((NU8)6ull), ((NU8)2ull), ((NU8)5ull), ((NU8)6ull), ((NU8)9ull), ((NU8)3ull), ((NU8)8ull), ((NU8)8ull), ((NU8)9ull), ((NU8)3ull), ((NU8)9ull), ((NU8)0ull), ((NU8)3ull), ((NU8)9ull), ((NU8)0ull), ((NU8)7ull), ((NU8)2ull), ((NU8)2ull), ((NU8)8ull), ((NU8)3ull), ((NU8)7ull), ((NU8)7ull), ((NU8)6ull), ((NU8)4ull), ((NU8)7ull), ((NU8)6ull), ((NU8)9ull), ((NU8)7ull), ((NU8)9ull), ((NU8)2ull), ((NU8)5ull), ((NU8)5ull), ((NU8)6ull), ((NU8)7ull), ((NU8)6ull), ((NU8)2ull), ((NU8)6ull), ((NU8)9ull), ((NU8)5ull), ((NU8)3ull), ((NU8)1ull), ((NU8)2ull), ((NU8)5ull), ((NU8)3ull), ((NU8)4ull), ((NU8)6ull), ((NU8)9ull), ((NU8)4ull), ((NU8)4ull), ((NU8)6ull), ((NU8)9ull), ((NU8)5ull), ((NU8)1ull), ((NU8)9ull), ((NU8)5ull), ((NU8)3ull), ((NU8)6ull), ((NU8)1ull), ((NU8)4ull), ((NU8)1ull), ((NU8)8ull), ((NU8)8ull), ((NU8)8ull), ((NU8)2ull), ((NU8)3ull), ((NU8)8ull), ((NU8)4ull), ((NU8)8ull), ((NU8)9ull), ((NU8)6ull), ((NU8)2ull), ((NU8)7ull), ((NU8)8ull), ((NU8)3ull), ((NU8)8ull), ((NU8)1ull), ((NU8)3ull), ((NU8)4ull), ((NU8)7ull), ((NU8)6ull), ((NU8)5ull), ((NU8)6ull), ((NU8)2ull), ((NU8)5ull), ((NU8)1ull), ((NU8)7ull), ((NU8)3ull), ((NU8)4ull), ((NU8)7ull), ((NU8)2ull), ((NU8)3ull), ((NU8)4ull), ((NU8)7ull), ((NU8)5ull), ((NU8)9ull), ((NU8)7ull), ((NU8)6ull), ((NU8)8ull), ((NU8)0ull), ((NU8)7ull), ((NU8)0ull), ((NU8)9ull), ((NU8)4ull), ((NU8)4ull), ((NU8)1ull), ((NU8)1ull), ((NU8)9ull), ((NU8)2ull), ((NU8)4ull), ((NU8)4ull), ((NU8)8ull), ((NU8)1ull), ((NU8)3ull), ((NU8)9ull), ((NU8)1ull), ((NU8)9ull), ((NU8)0ull), ((NU8)6ull), ((NU8)7ull), ((NU8)3ull), ((NU8)8ull), ((NU8)2ull), ((NU8)8ull), ((NU8)1ull), ((NU8)2ull), ((NU8)5ull), ((NU8)8ull), ((NU8)6ull), ((NU8)7ull), ((NU8)3ull), ((NU8)6ull), ((NU8)1ull), ((NU8)7ull), ((NU8)3ull), ((NU8)7ull), ((NU8)9ull), ((NU8)8ull), ((NU8)8ull), ((NU8)4ull), ((NU8)0ull), ((NU8)3ull), ((NU8)5ull), ((NU8)4ull), ((NU8)7ull), ((NU8)2ull), ((NU8)0ull), ((NU8)5ull), ((NU8)9ull), ((NU8)6ull), ((NU8)2ull), ((NU8)2ull), ((NU8)4ull), ((NU8)0ull), ((NU8)6ull), ((NU8)9ull), ((NU8)5ull), ((NU8)9ull), ((NU8)5ull), ((NU8)3ull), ((NU8)3ull), ((NU8)6ull), ((NU8)9ull), ((NU8)1ull), ((NU8)4ull), ((NU8)0ull), ((NU8)6ull), ((NU8)2ull), ((NU8)5ull)}}
;
X60Qt_0_IAarrayAuS8ZS32_cmdqs323n1 const IdentChars_0_decf3yauh1 = {
  .a = {
    0ull, 0ull, 0ull, 0ull, 0ull, 0ull, 255ull, 3ull, 254ull, 255ull, 255ull, 135ull, 254ull, 255ull, 255ull, 7ull, 0ull, 0ull, 0ull, 0ull, 0ull, 0ull, 0ull, 0ull, 0ull, 0ull, 0ull, 0ull, 0ull, 0ull, 0ull, 0ull}}
;
X60Qt_0_IAarrayAiS64ZS19_decf3yauh1 const Powers_0_decf3yauh1 = {
  .a = {
    ((NI64)IL64(0)), ((NI64)IL64(3)), ((NI64)IL64(6)), ((NI64)IL64(9)), ((NI64)IL64(13)), ((NI64)IL64(16)), ((NI64)IL64(19)), ((NI64)IL64(23)), ((NI64)IL64(26)), ((NI64)IL64(29)), ((NI64)IL64(33)), ((NI64)IL64(36)), ((NI64)IL64(39)), ((NI64)IL64(43)), ((NI64)IL64(46)), ((NI64)IL64(49)), ((NI64)IL64(53)), ((NI64)IL64(56)), ((NI64)IL64(59))}}
;
X60Qt_0_IAtupleAuS64ZAiS64ZAbool_decf3yauh1 takeSignificant_0_decf3yauh1(openArray_0_Ijk0jkw1_decf3yauh1 s_0, NI64 digitsStart_0, NI64 digitsEnd_0){
  X60Qt_0_IAtupleAuS64ZAiS64ZAbool_decf3yauh1 result_0;
  NU64 mantissa_1 = ((NU64)0ull);
  NI64 taken_0 = IL64(0);
  NI64 exponent_0 = IL64(0);
  NB8 many_0 = NIM_FALSE;
  NB8 seen_0 = NIM_FALSE;
  NB8 inFraction_0 = NIM_FALSE;
  NI64 start_1 = max_3_sysvq0asl(digitsStart_0, IL64(0));
  NI64 X60Qx_0 = len_6_Iroq7kd1_decf3yauh1(s_0);
  NI64 stop_0 = min_3_sysvq0asl(digitsEnd_0, X60Qx_0);
  {
    NI64 X60Qii_0 = start_1;
    if  (X60Qii_0 < stop_0) {
      while  (NIM_TRUE) {
        {
          {
            NC8* X60Qii_2 = getQ_11_I4d9let1X60Qbody_0_decf3yauh1(s_0, X60Qii_0);
            NC8 X60Qii_3 = (*X60Qii_2);
            if  (X60Qii_3 == (NC8)'.') {
              {
                inFraction_0 = NIM_TRUE;}}
            else {
              {
                if  ((!(X60Qii_3 == (NC8)'_'))) {
                  {
                    NU64 X60Qii_4 = ((NU64)((NI64)(((NI64)X60Qii_3) - ((NI64)(NC8)'0'))));
                    if  (seen_0) {
                      goto X60Qii_6;}
                    ;
                    X60Qii_5: ;
                    if  (X60Qii_4 == ((NU64)0ull)) {
                      goto X60Qii_7;}
                    ;
                    X60Qii_6: ;
                    {
                      seen_0 = NIM_TRUE;
                      if  (taken_0 < ((NI64)IL64(19))) {
                        {
                          mantissa_1 = ((NU64)(((NU64)(mantissa_1 * ((NU64)10ull))) + X60Qii_4));
                          taken_0 = ((NI64)(taken_0 + IL64(1)));
                          if  (inFraction_0) {
                            {
                              exponent_0 = ((NI64)(exponent_0 - IL64(1)));}}
                          ;}}
                      else {
                        {
                          if  ((!inFraction_0)) {
                            {
                              exponent_0 = ((NI64)(exponent_0 + IL64(1)));}}
                          ;
                          if  ((!(X60Qii_4 == ((NU64)0ull)))) {
                            {
                              many_0 = NIM_TRUE;}}
                          ;}}
                      ;}
                    goto X60Qii_8;
                    X60Qii_7: ;
                    {
                      if  (inFraction_0) {
                        {
                          exponent_0 = ((NI64)(exponent_0 - IL64(1)));}}
                      ;}
                    X60Qii_8: ;}}
                ;}}
            ;}
          X60Qii_0 = ((NI64)(X60Qii_0 + IL64(1)));}
        if (!(X60Qii_0 < stop_0)) break;}}
    ;
    X60Qii_1: ;}
  XC2QXB4Qlx_1: ;
  result_0 = (X60Qt_0_IAtupleAuS64ZAiS64ZAbool_decf3yauh1){
    .fld_0 = mantissa_1, .fld_1 = exponent_0, .fld_2 = many_0}
  ;
  return result_0;}
NI64 readDigitsX60Qbody_0_decf3yauh1(openArray_0_Ijk0jkw1_decf3yauh1 sX60Qb_1, NI64 startX60Qb_0, NU64* mantissaX60Qb_0, NI64* countX60Qb_0){
  NI64 result_4;
  NI64 i_1 = startX60Qb_0;
  while  (NIM_TRUE) {
    NI64 X60Qx_4 = len_6_Iroq7kd1_decf3yauh1(sX60Qb_1);
    if  ((!(i_1 < X60Qx_4))) {
      {
        goto X60QL_3;}}
    ;
    {
      NC8* X60Qx_6 = getQ_11_I4d9let1X60Qbody_0_decf3yauh1(sX60Qb_1, i_1);
      if  ((!((NC8)'0' <= (*X60Qx_6)))) {
        {
          goto X60QL_5;}}
      ;}
    {
      NC8* X60Qx_7 = getQ_11_I4d9let1X60Qbody_0_decf3yauh1(sX60Qb_1, i_1);
      if  ((*X60Qx_7) <= (NC8)'9') {
        {
          goto X60QL_2;}}
      ;}
    X60QL_5: ;
    X60QL_3: ;
    goto XC2QXB4Qlx_1;
    X60QL_2: ;
    NC8* X60Qx_8 = getQ_11_I4d9let1X60Qbody_0_decf3yauh1(sX60Qb_1, i_1);
    (*mantissaX60Qb_0) = ((NU64)(((NU64)((*mantissaX60Qb_0) * ((NU64)10ull))) + ((NU64)((NI64)(((NI64)(*X60Qx_8)) - ((NI64)(NC8)'0'))))));
    NI64* X60Qdesugar_0 = (&(*countX60Qb_0));
    (*X60Qdesugar_0) = ((NI64)((*X60Qdesugar_0) + IL64(1)));
    i_1 = ((NI64)(i_1 + IL64(1)));
    while  (NIM_TRUE) {
      NI64 X60Qx_11 = len_6_Iroq7kd1_decf3yauh1(sX60Qb_1);
      if  ((!(i_1 < X60Qx_11))) {
        {
          goto X60QL_10;}}
      ;
      {
        NC8* X60Qx_12 = getQ_11_I4d9let1X60Qbody_0_decf3yauh1(sX60Qb_1, i_1);
        if  ((*X60Qx_12) == (NC8)'_') {
          {
            goto X60QL_9;}}
        ;}
      X60QL_10: ;
      goto XC2QXB4Qlx_3;
      X60QL_9: ;
      i_1 = ((NI64)(i_1 + IL64(1)));}
    XC2QXB4Qlx_3: ;}
  XC2QXB4Qlx_1: ;
  result_4 = i_1;
  return result_4;}
NI64 scanNumber_0_decf3yauh1(openArray_0_Ijk0jkw1_decf3yauh1 s_2, Number_0_decf3yauh1* n_0){
  NI64 result_5;
  NI64 i_2 = IL64(0);
  {
    NI64 X60Qx_14 = len_6_Iroq7kd1_decf3yauh1(s_2);
    if  ((!(i_2 < X60Qx_14))) {
      {
        goto X60QL_13;}}
    ;
    {
      NC8* X60Qx_16 = getQ_11_I4d9let1X60Qbody_0_decf3yauh1(s_2, i_2);
      if  ((*X60Qx_16) == (NC8)'-') {
        {
          goto X60QL_15;}}
      ;}
    {
      NC8* X60Qx_17 = getQ_11_I4d9let1X60Qbody_0_decf3yauh1(s_2, i_2);
      if  ((!((*X60Qx_17) == (NC8)'+'))) {
        {
          goto X60QL_13;}}
      ;}
    X60QL_15: ;
    NC8* X60Qx_18 = getQ_11_I4d9let1X60Qbody_0_decf3yauh1(s_2, i_2);
    (*n_0).negative_0 = ((*X60Qx_18) == (NC8)'-');
    i_2 = ((NI64)(i_2 + IL64(1)));}
  X60QL_13: ;
  (*n_0).digitsStart_0 = i_2;
  NU64 mantissa_2 = ((NU64)0ull);
  NI64 digits_0 = IL64(0);
  i_2 = readDigitsX60Qbody_0_decf3yauh1(s_2, i_2, (&mantissa_2), (&digits_0));
  NI64 fraction_0 = IL64(0);
  {
    NI64 X60Qx_20 = len_6_Iroq7kd1_decf3yauh1(s_2);
    if  ((!(i_2 < X60Qx_20))) {
      {
        goto X60QL_19;}}
    ;
    {
      NC8* X60Qx_21 = getQ_11_I4d9let1X60Qbody_0_decf3yauh1(s_2, i_2);
      if  ((!((*X60Qx_21) == (NC8)'.'))) {
        {
          goto X60QL_19;}}
      ;}
    i_2 = ((NI64)(i_2 + IL64(1)));
    i_2 = readDigitsX60Qbody_0_decf3yauh1(s_2, i_2, (&mantissa_2), (&fraction_0));
    digits_0 = ((NI64)(digits_0 + fraction_0));}
  X60QL_19: ;
  (*n_0).digitsEnd_0 = i_2;
  if  (digits_0 == IL64(0)) {
    {
      result_5 = IL64(0);}}
  else {
    {
      result_5 = i_2;
      NI64 exponent_1 = IL64(0);
      {
        NI64 X60Qx_23 = len_6_Iroq7kd1_decf3yauh1(s_2);
        if  ((!(i_2 < X60Qx_23))) {
          {
            goto X60QL_22;}}
        ;
        {
          NC8* X60Qx_25 = getQ_11_I4d9let1X60Qbody_0_decf3yauh1(s_2, i_2);
          if  ((*X60Qx_25) == (NC8)'e') {
            {
              goto X60QL_24;}}
          ;}
        {
          NC8* X60Qx_26 = getQ_11_I4d9let1X60Qbody_0_decf3yauh1(s_2, i_2);
          if  ((!((*X60Qx_26) == (NC8)'E'))) {
            {
              goto X60QL_22;}}
          ;}
        X60QL_24: ;
        NI64 j_0 = ((NI64)(i_2 + IL64(1)));
        NB8 negative_1 = NIM_FALSE;
        {
          NI64 X60Qx_28 = len_6_Iroq7kd1_decf3yauh1(s_2);
          if  ((!(j_0 < X60Qx_28))) {
            {
              goto X60QL_27;}}
          ;
          {
            NC8* X60Qx_30 = getQ_11_I4d9let1X60Qbody_0_decf3yauh1(s_2, j_0);
            if  ((*X60Qx_30) == (NC8)'+') {
              {
                goto X60QL_29;}}
            ;}
          {
            NC8* X60Qx_31 = getQ_11_I4d9let1X60Qbody_0_decf3yauh1(s_2, j_0);
            if  ((!((*X60Qx_31) == (NC8)'-'))) {
              {
                goto X60QL_27;}}
            ;}
          X60QL_29: ;
          NC8* X60Qx_32 = getQ_11_I4d9let1X60Qbody_0_decf3yauh1(s_2, j_0);
          negative_1 = ((*X60Qx_32) == (NC8)'-');
          j_0 = ((NI64)(j_0 + IL64(1)));}
        X60QL_27: ;
        {
          NI64 X60Qx_34 = len_6_Iroq7kd1_decf3yauh1(s_2);
          if  ((!(j_0 < X60Qx_34))) {
            {
              goto X60QL_33;}}
          ;
          {
            NC8* X60Qx_35 = getQ_11_I4d9let1X60Qbody_0_decf3yauh1(s_2, j_0);
            if  ((!((NC8)'0' <= (*X60Qx_35)))) {
              {
                goto X60QL_33;}}
            ;}
          {
            NC8* X60Qx_36 = getQ_11_I4d9let1X60Qbody_0_decf3yauh1(s_2, j_0);
            if  ((!((*X60Qx_36) <= (NC8)'9'))) {
              {
                goto X60QL_33;}}
            ;}
          while  (NIM_TRUE) {
            NI64 X60Qx_39 = len_6_Iroq7kd1_decf3yauh1(s_2);
            if  ((!(j_0 < X60Qx_39))) {
              {
                goto X60QL_38;}}
            ;
            {
              NC8* X60Qx_41 = getQ_11_I4d9let1X60Qbody_0_decf3yauh1(s_2, j_0);
              if  ((!((NC8)'0' <= (*X60Qx_41)))) {
                {
                  goto X60QL_40;}}
              ;}
            {
              NC8* X60Qx_42 = getQ_11_I4d9let1X60Qbody_0_decf3yauh1(s_2, j_0);
              if  ((*X60Qx_42) <= (NC8)'9') {
                {
                  goto X60QL_37;}}
              ;}
            X60QL_40: ;
            X60QL_38: ;
            goto XC2QXB4Qlx_1;
            X60QL_37: ;
            if  (exponent_1 < ((NI64)IL64(65536))) {
              {
                NC8* X60Qx_43 = getQ_11_I4d9let1X60Qbody_0_decf3yauh1(s_2, j_0);
                exponent_1 = ((NI64)(((NI64)(exponent_1 * IL64(10))) + ((NI64)(((NI64)(*X60Qx_43)) - ((NI64)(NC8)'0')))));}}
            ;
            j_0 = ((NI64)(j_0 + IL64(1)));
            while  (NIM_TRUE) {
              NI64 X60Qx_46 = len_6_Iroq7kd1_decf3yauh1(s_2);
              if  ((!(j_0 < X60Qx_46))) {
                {
                  goto X60QL_45;}}
              ;
              {
                NC8* X60Qx_47 = getQ_11_I4d9let1X60Qbody_0_decf3yauh1(s_2, j_0);
                if  ((*X60Qx_47) == (NC8)'_') {
                  {
                    goto X60QL_44;}}
                ;}
              X60QL_45: ;
              goto XC2QXB4Qlx_3;
              X60QL_44: ;
              j_0 = ((NI64)(j_0 + IL64(1)));}
            XC2QXB4Qlx_3: ;}
          XC2QXB4Qlx_1: ;
          if  (negative_1) {
            {
              exponent_1 = ((NI64)- exponent_1);}}
          ;
          result_5 = j_0;}
        X60QL_33: ;}
      X60QL_22: ;
      (*n_0).explicitExp_0 = exponent_1;
      if  (((NI64)IL64(19)) < digits_0) {
        {
          NI64 start_2 = max_3_sysvq0asl((*n_0).digitsStart_0, IL64(0));
          NI64 X60Qx_48 = len_6_Iroq7kd1_decf3yauh1(s_2);
          NI64 stop_1 = min_3_sysvq0asl((*n_0).digitsEnd_0, X60Qx_48);
          NI64 k_1 = start_2;
          while  (NIM_TRUE) {
            if  ((!(k_1 < stop_1))) {
              {
                goto X60QL_50;}}
            ;
            {
              NC8* X60Qx_51 = getQ_11_I4d9let1X60Qbody_0_decf3yauh1(s_2, k_1);
              if  ((*X60Qx_51) == (NC8)'0') {
                {
                  goto X60QL_49;}}
              ;}
            {
              NC8* X60Qx_52 = getQ_11_I4d9let1X60Qbody_0_decf3yauh1(s_2, k_1);
              if  ((*X60Qx_52) == (NC8)'.') {
                {
                  goto X60QL_49;}}
              ;}
            {
              NC8* X60Qx_53 = getQ_11_I4d9let1X60Qbody_0_decf3yauh1(s_2, k_1);
              if  ((*X60Qx_53) == (NC8)'_') {
                {
                  goto X60QL_49;}}
              ;}
            X60QL_50: ;
            goto XC2QXB4Qlx_5;
            X60QL_49: ;
            NC8* X60Qx_54 = getQ_11_I4d9let1X60Qbody_0_decf3yauh1(s_2, k_1);
            if  ((*X60Qx_54) == (NC8)'0') {
              {
                digits_0 = ((NI64)(digits_0 - IL64(1)));}}
            ;
            k_1 = ((NI64)(k_1 + IL64(1)));}
          XC2QXB4Qlx_5: ;}}
      ;
      if  (digits_0 <= ((NI64)IL64(19))) {
        {
          (*n_0).mantissa_0 = mantissa_2;
          (*n_0).exponent_0 = ((NI64)((*n_0).explicitExp_0 - fraction_0));}}
      else {
        {
          X60Qt_0_IAtupleAuS64ZAiS64ZAbool_decf3yauh1 taken_1 = takeSignificant_0_decf3yauh1(s_2, (*n_0).digitsStart_0, (*n_0).digitsEnd_0);
          (*n_0).mantissa_0 = taken_1.fld_0;
          (*n_0).manyDigits_0 = taken_1.fld_2;
          (*n_0).exponent_0 = ((NI64)(taken_1.fld_1 + (*n_0).explicitExp_0));}}
      ;}}
  ;
  return result_5;}
NB8 matchesIgnoreCaseX60Qbody_0_decf3yauh1(openArray_0_Ijk0jkw1_decf3yauh1 sX60Qb_3, NI64 iX60Qb_0, string_0_sysvq0asl wordX60Qb_0){
  NB8 result_6;
  NI64 X60Qx_55 = len_4_sysvq0asl(wordX60Qb_0);
  NI64 X60Qx_56 = len_6_Iroq7kd1_decf3yauh1(sX60Qb_3);
  result_6 = (((NI64)(iX60Qb_0 + X60Qx_55)) <= X60Qx_56);
  NI64 X60Qx_57 = len_4_sysvq0asl(wordX60Qb_0);
  {
    NI64 X60Qlf_1 = IL64(0);
    NI64 X60Qii_9 = X60Qlf_1;
    if  (X60Qii_9 < X60Qx_57) {
      while  (NIM_TRUE) {
        {
          {
            if  (result_6) {
              {
                NI64 X60Qii_11 = ((NI64)(iX60Qb_0 + X60Qii_9));
                NC8* X60Qii_12 = getQ_11_I4d9let1X60Qbody_0_decf3yauh1(sX60Qb_3, X60Qii_11);
                NC8 X60Qii_13 = (*X60Qii_12);
                NC8 X60Qii_14;
                if  ((!((NC8)'A' <= X60Qii_13))) {
                  goto X60Qii_18;}
                ;
                X60Qii_15: ;
                if  ((!(X60Qii_13 <= (NC8)'Z'))) {
                  goto X60Qii_18;}
                ;
                X60Qii_16: ;
                {
                  NC8 X60Qii_17 = chr_0_sysvq0asl(((NI64)(((NI64)X60Qii_13) + ((NI64)(((NI64)(NC8)'a') - ((NI64)(NC8)'A'))))));
                  X60Qii_14 = X60Qii_17;}
                goto X60Qii_19;
                X60Qii_18: ;
                {
                  X60Qii_14 = X60Qii_13;}
                X60Qii_19: ;
                NC8 X60Qii_20 = X60Qii_14;
                NC8 X60Qii_21 = getQX60Qbody_10_sysvq0asl(wordX60Qb_0, X60Qii_9);
                if  ((!(X60Qii_20 == X60Qii_21))) {
                  {
                    result_6 = NIM_FALSE;}}
                ;}}
            ;}
          X60Qii_9 = ((NI64)(X60Qii_9 + IL64(1)));}
        if (!(X60Qii_9 < X60Qx_57)) break;}}
    ;
    X60Qii_10: ;}
  XC2QXB4Qlx_1: ;
  return result_6;}
NI64 scanSpecial_0_decf3yauh1(openArray_0_Ijk0jkw1_decf3yauh1 s_4, NB8* isNan_0, NB8* negative_0){
  NI64 result_7;
  NI64 i_3 = IL64(0);
  {
    NI64 X60Qx_63 = len_6_Iroq7kd1_decf3yauh1(s_4);
    if  ((!(i_3 < X60Qx_63))) {
      {
        goto X60QL_62;}}
    ;
    {
      NC8* X60Qx_65 = getQ_11_I4d9let1X60Qbody_0_decf3yauh1(s_4, i_3);
      if  ((*X60Qx_65) == (NC8)'+') {
        {
          goto X60QL_64;}}
      ;}
    {
      NC8* X60Qx_66 = getQ_11_I4d9let1X60Qbody_0_decf3yauh1(s_4, i_3);
      if  ((!((*X60Qx_66) == (NC8)'-'))) {
        {
          goto X60QL_62;}}
      ;}
    X60QL_64: ;
    NC8* X60Qx_67 = getQ_11_I4d9let1X60Qbody_0_decf3yauh1(s_4, i_3);
    (*negative_0) = ((*X60Qx_67) == (NC8)'-');
    i_3 = ((NI64)(i_3 + IL64(1)));}
  X60QL_62: ;
  NI64 len_0 = IL64(0);
  NB8 X60Qx_68 = matchesIgnoreCaseX60Qbody_0_decf3yauh1(s_4, i_3, (string_0_sysvq0asl){
    .bytes_0 = 1851878915ull, .more_0 = NIM_NIL}
  );
  if  (X60Qx_68) {
    {
      (*isNan_0) = NIM_TRUE;
      len_0 = IL64(3);}}
  else {
    {
      NB8 X60Qx_69 = matchesIgnoreCaseX60Qbody_0_decf3yauh1(s_4, i_3, (string_0_sysvq0asl){
        .bytes_0 = 8388357179923393022ull, .more_0 = (&strlit_0_I1089657074611319225_decf3yauh1)}
      );
      if  (X60Qx_69) {
        {
          len_0 = IL64(8);}}
      else {
        {
          NB8 X60Qx_70 = matchesIgnoreCaseX60Qbody_0_decf3yauh1(s_4, i_3, (string_0_sysvq0asl){
            .bytes_0 = 1718511875ull, .more_0 = NIM_NIL}
          );
          if  (X60Qx_70) {
            {
              len_0 = IL64(3);}}
          ;}}
      ;}}
  ;
  NI64 after_0 = ((NI64)(i_3 + len_0));
  {
    if  ((!(IL64(0) < len_0))) {
      {
        goto X60QL_72;}}
    ;
    {
      NI64 X60Qx_74 = len_6_Iroq7kd1_decf3yauh1(s_4);
      if  (X60Qx_74 <= after_0) {
        {
          goto X60QL_73;}}
      ;}
    {
      NC8* X60Qx_75 = getQ_11_I4d9let1X60Qbody_0_decf3yauh1(s_4, after_0);
      NU64 X60Qdesugar_1 = ((NU)(*X60Qx_75));
      if  (((NU8)(IdentChars_0_decf3yauh1.a[((NU)(X60Qdesugar_1 >> 3ull))] & ((NU8)(1ull << ((NU)(X60Qdesugar_1 & 7ull)))))) != 0ull) {
        {
          goto X60QL_72;}}
      ;}
    X60QL_73: ;
    result_7 = ((NI64)(i_3 + len_0));}
  goto X60QL_71;
  X60QL_72: ;
  {
    result_7 = IL64(0);}
  X60QL_71: ;
  return result_7;}
NI64 leadingZeros_0_decf3yauh1(NU64 x_1){
  NI64 result_8;
  NI32 X60Qx_76 = __builtin_clzll(x_1);
  result_8 = ((NI64)X60Qx_76);
  return result_8;}
static inline NU64 fullMul_0_decf3yauh1(NU64 a_1, NU64 b_1, NU64* hi_1){
  NU64 result_10;
  {
    {
      NU64 aLoX60Qh_5 = ((NU64)(a_1 & ((NU64)4294967295ull)));
      NU64 aHiX60Qh_6 = ((NU64)(a_1 >> IL64(32)));
      NU64 bLoX60Qh_7 = ((NU64)(b_1 & ((NU64)4294967295ull)));
      NU64 bHiX60Qh_8 = ((NU64)(b_1 >> IL64(32)));
      NU64 b00X60Qh_9 = ((NU64)(aLoX60Qh_5 * bLoX60Qh_7));
      NU64 b01X60Qh_10 = ((NU64)(aLoX60Qh_5 * bHiX60Qh_8));
      NU64 b10X60Qh_11 = ((NU64)(aHiX60Qh_6 * bLoX60Qh_7));
      NU64 b11X60Qh_12 = ((NU64)(aHiX60Qh_6 * bHiX60Qh_8));
      NU64 mid1X60Qh_13 = ((NU64)(b10X60Qh_11 + ((NU64)(b00X60Qh_9 >> IL64(32)))));
      NU64 mid2X60Qh_14 = ((NU64)(b01X60Qh_10 + ((NU64)(mid1X60Qh_13 & ((NU64)4294967295ull)))));
      (*hi_1) = ((NU64)(((NU64)(b11X60Qh_12 + ((NU64)(mid1X60Qh_13 >> IL64(32))))) + ((NU64)(mid2X60Qh_14 >> IL64(32)))));
      result_10 = ((NU64)(((NU64)(b00X60Qh_9 & ((NU64)4294967295ull))) | ((NU64)(mid2X60Qh_14 << IL64(32)))));
      returnLabelX60Qh_15: ;}}
  return result_10;}
NI64 power_0_decf3yauh1(NI64 q_0){
  NI64 result_11;
  result_11 = ((NI64)(((NI64)((NI64)(((NI64)((NI64)(q_0 * ((NI64)IL64(217706))))) >> ((NU64)IL64(16))))) + IL64(63)));
  return result_11;}
void computeProductApproxX60Qbody_0_decf3yauh1(NI64 qX60Qb_1, NU64 wX60Qb_0, NI64 precisionX60Qb_0, NU64* loX60Qb_0, NU64* hiX60Qb_2){
  NU64 X60Qx_77;
  if  (precisionX60Qb_0 < IL64(64)) {
    {
      X60Qx_77 = ((NU64)(((NU64)18446744073709551615ull) >> precisionX60Qb_0));}}
  else {
    {
      X60Qx_77 = ((NU64)18446744073709551615ull);}}
  ;
  NU64 mask_0 = X60Qx_77;
  NI64 index_0 = ((NI64)(IL64(2) * ((NI64)(qX60Qb_1 - ((NI64)IL64(-342))))));
  NU64 firstHi_0 = ((NU64)0ull);
  NU64 firstLo_0 = fullMul_0_decf3yauh1(wX60Qb_0, PowerOfFive128_0_decf3yauh1.a[((NI)index_0)], (&firstHi_0));
  if  (((NU64)(firstHi_0 & mask_0)) == mask_0) {
    {
      NU64 secondHi_0 = ((NU64)0ull);
      NU64 X60Qx_78 = fullMul_0_decf3yauh1(wX60Qb_0, PowerOfFive128_0_decf3yauh1.a[((NI)((NI64)(index_0 + IL64(1))))], (&secondHi_0));
      firstLo_0 = ((NU64)(firstLo_0 + secondHi_0));
      if  (firstLo_0 < secondHi_0) {
        {
          firstHi_0 = ((NU64)(firstHi_0 + ((NU64)1ull)));}}
      ;}}
  ;
  (*loX60Qb_0) = firstLo_0;
  (*hiX60Qb_2) = firstHi_0;}
BiasedFp_0_decf3yauh1 computeFloat_0_decf3yauh1(NI64 q_2, NU64 w_1, FloatFormat_0_decf3yauh1* f_0){
  BiasedFp_0_decf3yauh1 result_12;
  if  (w_1 == ((NU64)0ull)) {
    goto XC2QXB4Qct_1;}
  ;
  XC2QXB4Qcz_4: ;
  if  ((!(q_2 < (*f_0).smallestPowerOfTen_0))) {
    goto XC2QXB4Qcl_3;}
  ;
  XC2QXB4Qct_1: ;
  {
    result_12 = (BiasedFp_0_decf3yauh1){
      .m_0 = ((NU64)0ull), .p_0 = IL64(0)}
    ;}
  goto XC2QXB4Qce_2;
  XC2QXB4Qcl_3: ;
  {
    if  ((*f_0).largestPowerOfTen_0 < q_2) {
      {
        result_12 = (BiasedFp_0_decf3yauh1){
          .m_0 = ((NU64)0ull), .p_0 = (*f_0).infinitePower_0}
        ;}}
    else {
      {
        NI64 lz_0 = leadingZeros_0_decf3yauh1(w_1);
        NU64 lo_1 = ((NU64)0ull);
        NU64 hi_3 = ((NU64)0ull);
        computeProductApproxX60Qbody_0_decf3yauh1(q_2, ((NU64)(w_1 << lz_0)), ((NI64)((*f_0).sigBits_0 + IL64(3))), (&lo_1), (&hi_3));
        if  ((!(lo_1 == ((NU64)18446744073709551615ull)))) {
          goto XC2QXB4Qcl_7;}
        ;
        XC2QXB4Qcz_8: ;
        if  (q_2 < IL64(-27)) {
          goto XC2QXB4Qct_5;}
        ;
        XC2QXB4Qcz_9: ;
        if  ((!(IL64(55) < q_2))) {
          goto XC2QXB4Qcl_7;}
        ;
        XC2QXB4Qct_5: ;
        {
          result_12 = (BiasedFp_0_decf3yauh1){
            .m_0 = ((NU64)0ull), .p_0 = IL64(-1)}
          ;}
        goto XC2QXB4Qce_6;
        XC2QXB4Qcl_7: ;
        {
          NI64 upperbit_0 = ((NI64)((NU64)(hi_3 >> IL64(63))));
          NI64 drop_0 = ((NI64)(((NI64)(((NI64)(upperbit_0 + IL64(64))) - (*f_0).sigBits_0)) - IL64(3)));
          NU64 mantissa_3 = ((NU64)(hi_3 >> drop_0));
          NI64 X60Qx_79 = power_0_decf3yauh1(q_2);
          NI64 power2_0 = ((NI64)(((NI64)(((NI64)(((NI64)(X60Qx_79 + upperbit_0)) - lz_0)) - (*f_0).expMin_0)) + IL64(1)));
          if  (power2_0 <= IL64(0)) {
            {
              if  (IL64(64) <= ((NI64)(((NI64)- power2_0) + IL64(1)))) {
                {
                  result_12 = (BiasedFp_0_decf3yauh1){
                    .m_0 = ((NU64)0ull), .p_0 = IL64(0)}
                  ;}}
              else {
                {
                  mantissa_3 = ((NU64)(mantissa_3 >> ((NI64)(((NI64)- power2_0) + IL64(1)))));
                  mantissa_3 = ((NU64)(mantissa_3 + ((NU64)(mantissa_3 & ((NU64)1ull)))));
                  mantissa_3 = ((NU64)(mantissa_3 >> IL64(1)));
                  NI64 X60Qx_80;
                  if  (((NU64)(((NU64)1ull) << (*f_0).sigBits_0)) <= mantissa_3) {
                    {
                      X60Qx_80 = IL64(1);}}
                  else {
                    {
                      X60Qx_80 = IL64(0);}}
                  ;
                  result_12 = (BiasedFp_0_decf3yauh1){
                    .m_0 = mantissa_3, .p_0 = X60Qx_80}
                  ;}}
              ;}}
          else {
            {
              if  ((!(lo_1 <= ((NU64)1ull)))) {
                goto XC2QXB4Qce_11;}
              ;
              XC2QXB4Qcz_15: ;
              if  ((!((*f_0).minExpRoundToEven_0 <= q_2))) {
                goto XC2QXB4Qce_11;}
              ;
              XC2QXB4Qcz_14: ;
              if  ((!(q_2 <= (*f_0).maxExpRoundToEven_0))) {
                goto XC2QXB4Qce_11;}
              ;
              XC2QXB4Qcz_13: ;
              if  ((!(((NU64)(mantissa_3 & ((NU64)3ull))) == ((NU64)1ull)))) {
                goto XC2QXB4Qce_11;}
              ;
              XC2QXB4Qcz_12: ;
              if  ((!(((NU64)(mantissa_3 << drop_0)) == hi_3))) {
                goto XC2QXB4Qce_11;}
              ;
              XC2QXB4Qct_10: ;
              {
                mantissa_3 = ((NU64)(mantissa_3 & ((NU64) ~ ((NU64)1ull))));}
              XC2QXB4Qce_11: ;
              mantissa_3 = ((NU64)(mantissa_3 + ((NU64)(mantissa_3 & ((NU64)1ull)))));
              mantissa_3 = ((NU64)(mantissa_3 >> IL64(1)));
              if  (((NU64)(((NU64)2ull) << (*f_0).sigBits_0)) <= mantissa_3) {
                {
                  mantissa_3 = ((NU64)(((NU64)1ull) << (*f_0).sigBits_0));
                  power2_0 = ((NI64)(power2_0 + IL64(1)));}}
              ;
              mantissa_3 = ((NU64)(mantissa_3 & ((NU64) ~ ((NU64)(((NU64)1ull) << (*f_0).sigBits_0)))));
              if  ((*f_0).infinitePower_0 <= power2_0) {
                {
                  result_12 = (BiasedFp_0_decf3yauh1){
                    .m_0 = ((NU64)0ull), .p_0 = (*f_0).infinitePower_0}
                  ;}}
              else {
                {
                  result_12 = (BiasedFp_0_decf3yauh1){
                    .m_0 = mantissa_3, .p_0 = power2_0}
                  ;}}
              ;}}
          ;}
        XC2QXB4Qce_6: ;}}
    ;}
  XC2QXB4Qce_2: ;
  return result_12;}
void trim_0_decf3yauh1(DecimalSeq_0_decf3yauh1* d_0){
  while  (NIM_TRUE) {
    if  ((!(IL64(0) < (*d_0).numDigits_0))) {
      goto XC2QXB4Qcl_5;}
    ;
    XC2QXB4Qcz_6: ;
    if  ((!((*d_0).digits_0.a[((NI)((NI64)((*d_0).numDigits_0 - IL64(1))))] == ((NU8)0ull)))) {
      goto XC2QXB4Qcl_5;}
    ;
    XC2QXB4Qct_3: ;
    {
      NI64* X60Qdesugar_2 = (&(*d_0).numDigits_0);
      (*X60Qdesugar_2) = ((NI64)((*X60Qdesugar_2) - IL64(1)));}
    goto XC2QXB4Qce_4;
    XC2QXB4Qcl_5: ;
    {
      goto XC2QXB4Qlx_1;}
    XC2QXB4Qce_4: ;}
  XC2QXB4Qlx_1: ;}
NU64 round_0_decf3yauh1(DecimalSeq_0_decf3yauh1* d_1){
  NU64 result_13;
  if  ((*d_1).numDigits_0 == IL64(0)) {
    goto XC2QXB4Qct_1;}
  ;
  XC2QXB4Qcz_4: ;
  if  ((!((*d_1).decimalPoint_0 < IL64(0)))) {
    goto XC2QXB4Qcl_3;}
  ;
  XC2QXB4Qct_1: ;
  {
    result_13 = ((NU64)0ull);}
  goto XC2QXB4Qce_2;
  XC2QXB4Qcl_3: ;
  {
    if  (((NI64)IL64(19)) <= (*d_1).decimalPoint_0) {
      {
        result_13 = ((NU64)18446744073709551615ull);}}
    else {
      {
        NI64 dp_0 = (*d_1).decimalPoint_0;
        result_13 = ((NU64)0ull);
        {
          NI64 X60Qlf_3 = IL64(0);
          NI64 X60Qii_22 = X60Qlf_3;
          if  (X60Qii_22 < dp_0) {
            while  (NIM_TRUE) {
              {
                {
                  result_13 = ((NU64)(result_13 * ((NU64)10ull)));
                  if  (X60Qii_22 < (*d_1).numDigits_0) {
                    {
                      result_13 = ((NU64)(result_13 + ((NU64)(*d_1).digits_0.a[((NI)X60Qii_22)])));}}
                  ;}
                X60Qii_22 = ((NI64)(X60Qii_22 + IL64(1)));}
              if (!(X60Qii_22 < dp_0)) break;}}
          ;
          X60Qii_23: ;}
        XC2QXB4Qlx_5: ;
        NB8 roundUp_0 = NIM_FALSE;
        if  (dp_0 < (*d_1).numDigits_0) {
          {
            roundUp_0 = (((NU8)5ull) <= (*d_1).digits_0.a[((NI)dp_0)]);
            if  ((!((*d_1).digits_0.a[((NI)dp_0)] == ((NU8)5ull)))) {
              goto XC2QXB4Qce_8;}
            ;
            XC2QXB4Qcz_9: ;
            if  ((!(((NI64)(dp_0 + IL64(1))) == (*d_1).numDigits_0))) {
              goto XC2QXB4Qce_8;}
            ;
            XC2QXB4Qct_7: ;
            {
              NB8 X60Qx_81;
              if  ((*d_1).truncated_0) {
                {
                  X60Qx_81 = NIM_TRUE;}}
              else {
                {
                  NB8 X60Qx_82;
                  if  ((!(dp_0 == IL64(0)))) {
                    {
                      X60Qx_82 = (!(((NU8)((*d_1).digits_0.a[((NI)((NI64)(dp_0 - IL64(1))))] & ((NU8)1ull))) == ((NU8)0ull)));}}
                  else {
                    {
                      X60Qx_82 = NIM_FALSE;}}
                  ;
                  X60Qx_81 = X60Qx_82;}}
              ;
              roundUp_0 = X60Qx_81;}
            XC2QXB4Qce_8: ;}}
        ;
        if  (roundUp_0) {
          {
            result_13 = ((NU64)(result_13 + ((NU64)1ull)));}}
        ;}}
    ;}
  XC2QXB4Qce_2: ;
  return result_13;}
NI64 numberOfDigitsLeftShift_0_decf3yauh1(DecimalSeq_0_decf3yauh1* d_2, NI64 shift_0){
  NI64 result_14;
  NI64 s_10 = ((NI64)(shift_0 & IL64(63)));
  NI64 xa_0 = ((NI64)LeftShiftTable_0_decf3yauh1.a[((NI)s_10)]);
  NI64 xb_0 = ((NI64)LeftShiftTable_0_decf3yauh1.a[((NI)((NI64)(s_10 + IL64(1))))]);
  result_14 = ((NI64)(((NI64)xa_0) >> ((NU64)IL64(11))));
  NI64 pow5a_0 = ((NI64)(xa_0 & IL64(2047)));
  NI64 pow5b_0 = ((NI64)(xb_0 & IL64(2047)));
  NI64 i_5 = IL64(0);
  NB8 decided_0 = NIM_FALSE;
  while  (NIM_TRUE) {
    if  (decided_0) {
      goto XC2QXB4Qcl_5;}
    ;
    XC2QXB4Qcz_6: ;
    if  ((!(i_5 < ((NI64)(pow5b_0 - pow5a_0))))) {
      goto XC2QXB4Qcl_5;}
    ;
    XC2QXB4Qct_3: ;
    {
      NI64 at_1 = ((NI64)(pow5a_0 + i_5));
      NU8 p5_0 = LeftShiftPow5_0_decf3yauh1.a[((NI)at_1)];
      if  ((*d_2).numDigits_0 <= i_5) {
        {
          result_14 = ((NI64)(result_14 - IL64(1)));
          decided_0 = NIM_TRUE;}}
      else {
        {
          if  ((!((*d_2).digits_0.a[((NI)i_5)] == p5_0))) {
            {
              if  ((*d_2).digits_0.a[((NI)i_5)] < p5_0) {
                {
                  result_14 = ((NI64)(result_14 - IL64(1)));}}
              ;
              decided_0 = NIM_TRUE;}}
          ;}}
      ;
      i_5 = ((NI64)(i_5 + IL64(1)));}
    goto XC2QXB4Qce_4;
    XC2QXB4Qcl_5: ;
    {
      goto XC2QXB4Qlx_1;}
    XC2QXB4Qce_4: ;}
  XC2QXB4Qlx_1: ;
  return result_14;}
void leftShift_0_decf3yauh1(DecimalSeq_0_decf3yauh1* d_3, NI64 shift_1){
  if  (IL64(0) < (*d_3).numDigits_0) {
    {
      NI64 numNewDigits_0 = numberOfDigitsLeftShift_0_decf3yauh1((&(*d_3)), shift_1);
      NI64 readIndex_0 = (*d_3).numDigits_0;
      NI64 writeIndex_0 = ((NI64)((*d_3).numDigits_0 + numNewDigits_0));
      NU64 n_6 = ((NU64)0ull);
      if  (IL64(0) < readIndex_0) {
        while  (NIM_TRUE) {
          {
            readIndex_0 = ((NI64)(readIndex_0 - IL64(1)));
            writeIndex_0 = ((NI64)(writeIndex_0 - IL64(1)));
            n_6 = ((NU64)(n_6 + ((NU64)(((NU64)(*d_3).digits_0.a[((NI)readIndex_0)]) << shift_1))));
            NU64 quotient_0 = ((NU64)(n_6 / ((NU64)10ull)));
            NU64 remainder_0 = ((NU64)(n_6 - ((NU64)(((NU64)10ull) * quotient_0))));
            if  (writeIndex_0 < ((NI64)IL64(768))) {
              {
                (*d_3).digits_0.a[((NI)writeIndex_0)] = ((NU8)remainder_0);}}
            else {
              {
                if  (((NU64)0ull) < remainder_0) {
                  {
                    (*d_3).truncated_0 = NIM_TRUE;}}
                ;}}
            ;
            n_6 = quotient_0;}
          if (!(IL64(0) < readIndex_0)) break;}}
      ;
      XC2QXB4Qlx_1: ;
      if  (((NU64)0ull) < n_6) {
        while  (NIM_TRUE) {
          {
            writeIndex_0 = ((NI64)(writeIndex_0 - IL64(1)));
            NU64 quotient_1 = ((NU64)(n_6 / ((NU64)10ull)));
            NU64 remainder_1 = ((NU64)(n_6 - ((NU64)(((NU64)10ull) * quotient_1))));
            if  (writeIndex_0 < ((NI64)IL64(768))) {
              {
                (*d_3).digits_0.a[((NI)writeIndex_0)] = ((NU8)remainder_1);}}
            else {
              {
                if  (((NU64)0ull) < remainder_1) {
                  {
                    (*d_3).truncated_0 = NIM_TRUE;}}
                ;}}
            ;
            n_6 = quotient_1;}
          if (!(((NU64)0ull) < n_6)) break;}}
      ;
      XC2QXB4Qlx_3: ;
      NI64 total_0 = ((NI64)((*d_3).numDigits_0 + numNewDigits_0));
      if  (((NI64)IL64(768)) < total_0) {
        {
          (*d_3).numDigits_0 = ((NI64)IL64(768));}}
      else {
        {
          (*d_3).numDigits_0 = total_0;}}
      ;
      (*d_3).decimalPoint_0 = ((NI64)((*d_3).decimalPoint_0 + numNewDigits_0));
      trim_0_decf3yauh1(d_3);}}
  ;}
void rightShift_0_decf3yauh1(DecimalSeq_0_decf3yauh1* d_4, NI64 shift_2){
  NI64 readIndex_1 = IL64(0);
  NI64 writeIndex_1 = IL64(0);
  NU64 n_7 = ((NU64)0ull);
  NB8 empty_0 = NIM_FALSE;
  while  (NIM_TRUE) {
    if  (empty_0) {
      goto XC2QXB4Qcl_5;}
    ;
    XC2QXB4Qcz_6: ;
    if  ((!(((NU64)(n_7 >> shift_2)) == ((NU64)0ull)))) {
      goto XC2QXB4Qcl_5;}
    ;
    XC2QXB4Qct_3: ;
    {
      if  (readIndex_1 < (*d_4).numDigits_0) {
        {
          n_7 = ((NU64)(((NU64)(((NU64)10ull) * n_7)) + ((NU64)(*d_4).digits_0.a[((NI)readIndex_1)])));
          readIndex_1 = ((NI64)(readIndex_1 + IL64(1)));}}
      else {
        {
          if  (n_7 == ((NU64)0ull)) {
            {
              empty_0 = NIM_TRUE;}}
          else {
            {
              if  (((NU64)(n_7 >> shift_2)) == ((NU64)0ull)) {
                while  (NIM_TRUE) {
                  {
                    n_7 = ((NU64)(n_7 * ((NU64)10ull)));
                    readIndex_1 = ((NI64)(readIndex_1 + IL64(1)));}
                  if (!(((NU64)(n_7 >> shift_2)) == ((NU64)0ull))) break;}}
              ;
              XC2QXB4Qlx_7: ;}}
          ;}}
      ;}
    goto XC2QXB4Qce_4;
    XC2QXB4Qcl_5: ;
    {
      goto XC2QXB4Qlx_1;}
    XC2QXB4Qce_4: ;}
  XC2QXB4Qlx_1: ;
  if  ((!empty_0)) {
    {
      (*d_4).decimalPoint_0 = ((NI64)((*d_4).decimalPoint_0 - ((NI64)(readIndex_1 - IL64(1)))));
      if  ((*d_4).decimalPoint_0 < ((NI64)- ((NI64)IL64(2047)))) {
        {
          (*d_4).numDigits_0 = IL64(0);
          (*d_4).decimalPoint_0 = IL64(0);
          (*d_4).truncated_0 = NIM_FALSE;}}
      else {
        {
          NU64 mask_1 = ((NU64)(((NU64)(((NU64)1ull) << shift_2)) - ((NU64)1ull)));
          if  (readIndex_1 < (*d_4).numDigits_0) {
            while  (NIM_TRUE) {
              {
                NU8 newDigit_0 = ((NU8)((NU64)(n_7 >> shift_2)));
                n_7 = ((NU64)(((NU64)(((NU64)10ull) * ((NU64)(n_7 & mask_1)))) + ((NU64)(*d_4).digits_0.a[((NI)readIndex_1)])));
                readIndex_1 = ((NI64)(readIndex_1 + IL64(1)));
                (*d_4).digits_0.a[((NI)writeIndex_1)] = newDigit_0;
                writeIndex_1 = ((NI64)(writeIndex_1 + IL64(1)));}
              if (!(readIndex_1 < (*d_4).numDigits_0)) break;}}
          ;
          XC2QXB4Qlx_9: ;
          if  (((NU64)0ull) < n_7) {
            while  (NIM_TRUE) {
              {
                NU8 newDigit_1 = ((NU8)((NU64)(n_7 >> shift_2)));
                n_7 = ((NU64)(((NU64)10ull) * ((NU64)(n_7 & mask_1))));
                if  (writeIndex_1 < ((NI64)IL64(768))) {
                  {
                    (*d_4).digits_0.a[((NI)writeIndex_1)] = newDigit_1;
                    writeIndex_1 = ((NI64)(writeIndex_1 + IL64(1)));}}
                else {
                  {
                    if  (((NU8)0ull) < newDigit_1) {
                      {
                        (*d_4).truncated_0 = NIM_TRUE;}}
                    ;}}
                ;}
              if (!(((NU64)0ull) < n_7)) break;}}
          ;
          XC2QXB4Qlx_11: ;
          (*d_4).numDigits_0 = writeIndex_1;
          trim_0_decf3yauh1(d_4);}}
      ;}}
  ;}
void parseDecimalSeq_0_decf3yauh1(openArray_0_Ijk0jkw1_decf3yauh1 s_5, Number_0_decf3yauh1* n_1, DecimalSeq_0_decf3yauh1* d_5){
  NB8 inFraction_1 = NIM_FALSE;
  NI64 nd_0 = IL64(0);
  NI64 dp_1 = IL64(0);
  {
    NI64 X60Qii_24 = (*n_1).digitsStart_0;
    if  (X60Qii_24 < (*n_1).digitsEnd_0) {
      while  (NIM_TRUE) {
        {
          {
            NC8* X60Qii_26 = getQ_11_I4d9let1X60Qbody_0_decf3yauh1(s_5, X60Qii_24);
            NC8 X60Qii_27 = (*X60Qii_26);
            if  (X60Qii_27 == (NC8)'.') {
              {
                inFraction_1 = NIM_TRUE;}}
            else {
              {
                if  ((!((NC8)'0' <= X60Qii_27))) {
                  goto X60Qii_35;}
                ;
                X60Qii_28: ;
                if  ((!(X60Qii_27 <= (NC8)'9'))) {
                  goto X60Qii_35;}
                ;
                X60Qii_29: ;
                {
                  NU8 X60Qii_30 = ((NU8)((NI64)(((NI64)X60Qii_27) - ((NI64)(NC8)'0'))));
                  if  ((!(nd_0 == IL64(0)))) {
                    goto X60Qii_33;}
                  ;
                  X60Qii_31: ;
                  if  ((!(X60Qii_30 == ((NU8)0ull)))) {
                    goto X60Qii_33;}
                  ;
                  X60Qii_32: ;
                  {
                    if  (inFraction_1) {
                      {
                        dp_1 = ((NI64)(dp_1 - IL64(1)));}}
                    ;}
                  goto X60Qii_34;
                  X60Qii_33: ;
                  {
                    if  (nd_0 < ((NI64)IL64(768))) {
                      {
                        (*d_5).digits_0.a[((NI)nd_0)] = X60Qii_30;}}
                    else {
                      {
                        if  ((!(X60Qii_30 == ((NU8)0ull)))) {
                          {
                            (*d_5).truncated_0 = NIM_TRUE;}}
                        ;}}
                    ;
                    nd_0 = ((NI64)(nd_0 + IL64(1)));
                    if  ((!inFraction_1)) {
                      {
                        dp_1 = ((NI64)(dp_1 + IL64(1)));}}
                    ;}
                  X60Qii_34: ;}
                X60Qii_35: ;}}
            ;}
          X60Qii_24 = ((NI64)(X60Qii_24 + IL64(1)));}
        if (!(X60Qii_24 < (*n_1).digitsEnd_0)) break;}}
    ;
    X60Qii_25: ;}
  XC2QXB4Qlx_1: ;
  if  (((NI64)IL64(768)) < nd_0) {
    {
      (*d_5).numDigits_0 = ((NI64)IL64(768));}}
  else {
    {
      (*d_5).numDigits_0 = nd_0;}}
  ;
  (*d_5).decimalPoint_0 = ((NI64)(dp_1 + (*n_1).explicitExp_0));
  trim_0_decf3yauh1(d_5);
  if  ((*d_5).numDigits_0 == IL64(0)) {
    {
      (*d_5).decimalPoint_0 = IL64(0);}}
  ;}
BiasedFp_0_decf3yauh1 parseLongMantissa_0_decf3yauh1(openArray_0_Ijk0jkw1_decf3yauh1 s_6, Number_0_decf3yauh1* n_2, FloatFormat_0_decf3yauh1* f_1){
  BiasedFp_0_decf3yauh1 result_15;
  BiasedFp_0_decf3yauh1 fpZero_0 = (BiasedFp_0_decf3yauh1){
    .m_0 = ((NU64)0ull), .p_0 = IL64(0)}
  ;
  BiasedFp_0_decf3yauh1 fpInf_0 = (BiasedFp_0_decf3yauh1){
    .m_0 = ((NU64)0ull), .p_0 = (*f_1).infinitePower_0}
  ;
  DecimalSeq_0_decf3yauh1 d_7 = (DecimalSeq_0_decf3yauh1){
    .numDigits_0 = IL64(0), .decimalPoint_0 = IL64(0), .truncated_0 = NIM_FALSE, .digits_0 = (X60Qt_0_IAarrayAuS8ZS768_decf3yauh1){
      .a = {
        0}}}
  ;
  parseDecimalSeq_0_decf3yauh1(s_6, (&(*n_2)), (&d_7));
  result_15 = fpZero_0;
  if  (d_7.numDigits_0 == IL64(0)) {
    goto XC2QXB4Qct_1;}
  ;
  XC2QXB4Qcz_4: ;
  if  ((!(d_7.decimalPoint_0 < IL64(-324)))) {
    goto XC2QXB4Qcl_3;}
  ;
  XC2QXB4Qct_1: ;
  {
    }
  goto XC2QXB4Qce_2;
  XC2QXB4Qcl_3: ;
  {
    if  (IL64(310) <= d_7.decimalPoint_0) {
      {
        result_15 = fpInf_0;}}
    else {
      {
        NI64 exp2_0 = IL64(0);
        NB8 done_0 = NIM_FALSE;
        while  (NIM_TRUE) {
          if  (done_0) {
            goto XC2QXB4Qcl_9;}
          ;
          XC2QXB4Qcz_10: ;
          if  ((!(IL64(0) < d_7.decimalPoint_0))) {
            goto XC2QXB4Qcl_9;}
          ;
          XC2QXB4Qct_7: ;
          {
            NI64 X60Qx_85;
            if  (d_7.decimalPoint_0 < ((NI64)(((NI64)(((NI64)((NI64)IL64(18))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))) {
              {
                X60Qx_85 = Powers_0_decf3yauh1.a[((NI)d_7.decimalPoint_0)];}}
            else {
              {
                X60Qx_85 = ((NI64)IL64(60));}}
            ;
            NI64 shift_3 = X60Qx_85;
            rightShift_0_decf3yauh1((&d_7), shift_3);
            if  (d_7.decimalPoint_0 < ((NI64)- ((NI64)IL64(2047)))) {
              {
                result_15 = fpZero_0;
                done_0 = NIM_TRUE;}}
            ;
            exp2_0 = ((NI64)(exp2_0 + shift_3));}
          goto XC2QXB4Qce_8;
          XC2QXB4Qcl_9: ;
          {
            goto XC2QXB4Qlx_5;}
          XC2QXB4Qce_8: ;}
        XC2QXB4Qlx_5: ;
        while  (NIM_TRUE) {
          if  (done_0) {
            goto XC2QXB4Qcl_15;}
          ;
          XC2QXB4Qcz_16: ;
          if  ((!(d_7.decimalPoint_0 <= IL64(0)))) {
            goto XC2QXB4Qcl_15;}
          ;
          XC2QXB4Qct_13: ;
          {
            NI64 shift_4 = IL64(0);
            if  (d_7.decimalPoint_0 == IL64(0)) {
              {
                if  (((NU8)5ull) <= d_7.digits_0.a[IL64(0)]) {
                  {
                    goto XC2QXB4Qlx_11;}}
                ;
                NI64 X60Qx_86;
                if  (d_7.digits_0.a[IL64(0)] < ((NU8)2ull)) {
                  {
                    X60Qx_86 = IL64(2);}}
                else {
                  {
                    X60Qx_86 = IL64(1);}}
                ;
                shift_4 = X60Qx_86;}}
            else {
              {
                NI64 k_3 = ((NI64)- d_7.decimalPoint_0);
                NI64 X60Qx_87;
                if  (k_3 < ((NI64)(((NI64)(((NI64)((NI64)IL64(18))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))) {
                  {
                    X60Qx_87 = Powers_0_decf3yauh1.a[((NI)k_3)];}}
                else {
                  {
                    X60Qx_87 = ((NI64)IL64(60));}}
                ;
                shift_4 = X60Qx_87;}}
            ;
            leftShift_0_decf3yauh1((&d_7), shift_4);
            if  (((NI64)IL64(2047)) < d_7.decimalPoint_0) {
              {
                result_15 = fpInf_0;
                done_0 = NIM_TRUE;}}
            ;
            exp2_0 = ((NI64)(exp2_0 - shift_4));}
          goto XC2QXB4Qce_14;
          XC2QXB4Qcl_15: ;
          {
            goto XC2QXB4Qlx_11;}
          XC2QXB4Qce_14: ;}
        XC2QXB4Qlx_11: ;
        if  ((!done_0)) {
          {
            exp2_0 = ((NI64)(exp2_0 - IL64(1)));
            if  (exp2_0 < (*f_1).expMin_0) {
              while  (NIM_TRUE) {
                {
                  NI64 shift_5 = min_3_sysvq0asl(((NI64)((*f_1).expMin_0 - exp2_0)), ((NI64)IL64(60)));
                  rightShift_0_decf3yauh1((&d_7), shift_5);
                  exp2_0 = ((NI64)(exp2_0 + shift_5));}
                if (!(exp2_0 < (*f_1).expMin_0)) break;}}
            ;
            XC2QXB4Qlx_17: ;
            if  ((*f_1).infinitePower_0 <= ((NI64)(((NI64)(exp2_0 - (*f_1).expMin_0)) + IL64(1)))) {
              {
                result_15 = fpInf_0;}}
            else {
              {
                leftShift_0_decf3yauh1((&d_7), ((NI64)((*f_1).sigBits_0 + IL64(1))));
                NU64 mantissa_4 = round_0_decf3yauh1((&d_7));
                if  (((NU64)(((NU64)1ull) << ((NI64)((*f_1).sigBits_0 + IL64(1))))) <= mantissa_4) {
                  {
                    rightShift_0_decf3yauh1((&d_7), IL64(1));
                    exp2_0 = ((NI64)(exp2_0 + IL64(1)));
                    mantissa_4 = round_0_decf3yauh1((&d_7));}}
                ;
                if  ((*f_1).infinitePower_0 <= ((NI64)(((NI64)(exp2_0 - (*f_1).expMin_0)) + IL64(1)))) {
                  {
                    result_15 = fpInf_0;}}
                else {
                  {
                    NI64 power2_1 = ((NI64)(((NI64)(exp2_0 - (*f_1).expMin_0)) + IL64(1)));
                    if  (mantissa_4 < ((NU64)(((NU64)1ull) << (*f_1).sigBits_0))) {
                      {
                        power2_1 = ((NI64)(power2_1 - IL64(1)));}}
                    ;
                    result_15 = (BiasedFp_0_decf3yauh1){
                      .m_0 = ((NU64)(mantissa_4 & ((NU64)(((NU64)(((NU64)1ull) << (*f_1).sigBits_0)) - ((NU64)1ull))))), .p_0 = power2_1}
                    ;}}
                ;}}
            ;}}
        ;}}
    ;}
  XC2QXB4Qce_2: ;
  return result_15;}
NU64 decimalToBits_0_decf3yauh1(openArray_0_Ijk0jkw1_decf3yauh1 s_7, Number_0_decf3yauh1* n_3, FloatFormat_0_decf3yauh1* f_2){
  NU64 result_16;
  BiasedFp_0_decf3yauh1 fp_0 = computeFloat_0_decf3yauh1((*n_3).exponent_0, (*n_3).mantissa_0, (&(*f_2)));
  if  ((!(*n_3).manyDigits_0)) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qcz_3: ;
  if  ((!(IL64(0) <= fp_0.p_0))) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qct_1: ;
  {
    BiasedFp_0_decf3yauh1 up_0 = computeFloat_0_decf3yauh1((*n_3).exponent_0, ((NU64)((*n_3).mantissa_0 + ((NU64)1ull))), (&(*f_2)));
    if  ((!(up_0.m_0 == fp_0.m_0))) {
      goto XC2QXB4Qct_4;}
    ;
    XC2QXB4Qcz_6: ;
    if  (up_0.p_0 == fp_0.p_0) {
      goto XC2QXB4Qce_5;}
    ;
    XC2QXB4Qct_4: ;
    {
      fp_0.p_0 = IL64(-1);}
    XC2QXB4Qce_5: ;}
  XC2QXB4Qce_2: ;
  if  (fp_0.p_0 < IL64(0)) {
    {
      fp_0 = parseLongMantissa_0_decf3yauh1(s_7, (&(*n_3)), (&(*f_2)));}}
  ;
  result_16 = ((NU64)(fp_0.m_0 | ((NU64)(((NU64)fp_0.p_0) << (*f_2).sigBits_0))));
  return result_16;}
NB8 fastPath64_0_decf3yauh1(Number_0_decf3yauh1* n_4, NF64* value_0){
  NB8 result_17;
  result_17 = NIM_FALSE;
  if  (NIM_FALSE) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qcz_6: ;
  if  ((*n_4).manyDigits_0) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qcz_5: ;
  if  ((!((*n_4).mantissa_0 <= ((NU64)9007199254740992ull)))) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qcz_4: ;
  if  ((!(((NI64)- ((NI64)IL64(22))) <= (*n_4).exponent_0))) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qcz_3: ;
  if  ((!((*n_4).exponent_0 <= ((NI64)IL64(37))))) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qct_1: ;
  {
    if  ((*n_4).exponent_0 < IL64(0)) {
      {
        (*value_0) = ((NF64)(((NF64)(*n_4).mantissa_0) / Pow10F64_0_decf3yauh1.a[((NI)((NI64)- (*n_4).exponent_0))]));
        result_17 = NIM_TRUE;}}
    else {
      {
        if  ((*n_4).exponent_0 <= ((NI64)IL64(22))) {
          {
            (*value_0) = ((NF64)(((NF64)(*n_4).mantissa_0) * Pow10F64_0_decf3yauh1.a[((NI)(*n_4).exponent_0)]));
            result_17 = NIM_TRUE;}}
        else {
          {
            NU64 pow_0 = IntPow10_0_decf3yauh1.a[((NI)((NI64)((*n_4).exponent_0 - ((NI64)IL64(22)))))];
            if  ((!(((NU64)0ull) < pow_0))) {
              goto XC2QXB4Qce_8;}
            ;
            XC2QXB4Qcz_9: ;
            if  ((!((*n_4).mantissa_0 <= ((NU64)(((NU64)9007199254740992ull) / pow_0))))) {
              goto XC2QXB4Qce_8;}
            ;
            XC2QXB4Qct_7: ;
            {
              (*value_0) = ((NF64)(((NF64)((NU64)((*n_4).mantissa_0 * pow_0))) * Pow10F64_0_decf3yauh1.a[((NI)((NI64)IL64(22)))]));
              result_17 = NIM_TRUE;}
            XC2QXB4Qce_8: ;}}
        ;}}
    ;}
  XC2QXB4Qce_2: ;
  return result_17;}
NI64 parseFloat64_0_decf3yauh1(openArray_0_Ijk0jkw1_decf3yauh1 s_8, NF64* number_0){
  NI64 result_19;
  Number_0_decf3yauh1 n_8 = (Number_0_decf3yauh1){
    .mantissa_0 = ((NU64)0ull), .exponent_0 = IL64(0), .negative_0 = NIM_FALSE, .manyDigits_0 = NIM_FALSE, .digitsStart_0 = IL64(0), .digitsEnd_0 = IL64(0), .explicitExp_0 = IL64(0)}
  ;
  result_19 = scanNumber_0_decf3yauh1(s_8, (&n_8));
  if  (IL64(0) < result_19) {
    {
      NF64 value_2 = 0.0;
      NB8 X60Qx_88 = fastPath64_0_decf3yauh1((&n_8), (&value_2));
      if  ((!X60Qx_88)) {
        {
          NU64 X60Qx_89 = decimalToBits_0_decf3yauh1(s_8, (&n_8), (&F64_0_decf3yauh1));
          NF64 X60Qxc_0;
          copyMem_0_sysvq0asl((&X60Qxc_0), (&X60Qx_89), sizeof(NF64));
          value_2 = X60Qxc_0;}}
      ;
      NF64 X60Qx_90;
      if  (n_8.negative_0) {
        {
          X60Qx_90 = ((NF64)- value_2);}}
      else {
        {
          X60Qx_90 = value_2;}}
      ;
      (*number_0) = X60Qx_90;}}
  else {
    {
      NB8 isNan_1 = NIM_FALSE;
      NB8 negative_2 = NIM_FALSE;
      result_19 = scanSpecial_0_decf3yauh1(s_8, (&isNan_1), (&negative_2));
      if  (IL64(0) < result_19) {
        {
          if  (isNan_1) {
            {
              (*number_0) = NAN;}}
          else {
            {
              if  (negative_2) {
                {
                  (*number_0) = ((NF64)- INF);}}
              else {
                {
                  (*number_0) = INF;}}
              ;}}
          ;}}
      ;}}
  ;
  return result_19;}
static inline NI64 len_6_Iroq7kd1_decf3yauh1(openArray_0_Ijk0jkw1_decf3yauh1 a_4){
  NI64 result_22;
  result_22 = a_4.len_0;
  return result_22;}
static inline NC8* getQ_11_I4d9let1X60Qbody_0_decf3yauh1(openArray_0_Ijk0jkw1_decf3yauh1 xX60Qb_4, NI64 idxX60Qb_1){
  NC8* result_26;
  result_26 = (&xX60Qb_4.a_0[idxX60Qb_1]);
  return result_26;}
static inline NI64 max_3_sysvq0asl(NI64 x_237, NI64 y_190){
  NI64 result_32;
  NI64 X60Qx_9;
  if  (y_190 <= x_237) {
    {
      X60Qx_9 = x_237;}}
  else {
    {
      X60Qx_9 = y_190;}}
  ;
  result_32 = X60Qx_9;
  return result_32;}
static inline NI64 min_3_sysvq0asl(NI64 x_230, NI64 y_183){
  NI64 result_21;
  NI64 X60Qx_3;
  if  (x_230 <= y_183) {
    {
      X60Qx_3 = x_230;}}
  else {
    {
      X60Qx_3 = y_183;}}
  ;
  result_21 = X60Qx_3;
  return result_21;}
static inline NC8 chr_0_sysvq0asl(NI64 u_0){
  NC8 result_248;
  result_248 = ((NC8)((NI64)u_0));
  return result_248;}
static inline void copyMem_0_sysvq0asl(void* dest_8, void* src_5, NI64 size_6){
  memcpy(dest_8, src_5, ((size_t)size_6));}
