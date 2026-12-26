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
typedef struct RefCase_0_ref3e1grm1 RefCase_0_ref3e1grm1;
typedef struct string_0_sysvq0asl string_0_sysvq0asl;
typedef struct RefArg_0_ref3e1grm1 RefArg_0_ref3e1grm1;
typedef struct LongString_0_sysvq0asl LongString_0_sysvq0asl;
typedef struct seq_0_Iotb7mc_alg6wab0a{
  NI64 len_0;
  NI64* data_0;}
seq_0_Iotb7mc_alg6wab0a;
typedef struct seq_0_Izimvvd1_ans73xenm{
  NI64 len_0;
  NF64* data_0;}
seq_0_Izimvvd1_ans73xenm;
typedef struct openArray_0_Ihfaw761_con0ljxz8{
  X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5* a_0;
  NI64 len_0;}
openArray_0_Ihfaw761_con0ljxz8;
typedef struct openArray_0_Is78vjs1_con0ljxz8{
  RefCase_0_ref3e1grm1* a_0;
  NI64 len_0;}
openArray_0_Is78vjs1_con0ljxz8;
typedef struct openArray_0_I8jqt5c1_ask5c81m5{
  NF64* a_0;
  NI64 len_0;}
openArray_0_I8jqt5c1_ask5c81m5;
typedef struct seq_0_Ixdx2fh1_alg6wab0a{
  NI64 len_0;
  string_0_sysvq0asl* data_0;}
seq_0_Ixdx2fh1_alg6wab0a;
typedef struct seq_0_Ikibori_con0ljxz8{
  NI64 len_0;
  RefCase_0_ref3e1grm1* data_0;}
seq_0_Ikibori_con0ljxz8;
typedef struct seq_0_I0tuylb_ans73xenm{
  NI64 len_0;
  RefArg_0_ref3e1grm1* data_0;}
seq_0_I0tuylb_ans73xenm;
typedef struct seq_0_Ijmiee61_con0ljxz8{
  NI64 len_0;
  NU64* data_0;}
seq_0_Ijmiee61_con0ljxz8;
typedef struct seq_0_Ilvi9zw_con0ljxz8{
  NI64 len_0;
  X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5* data_0;}
seq_0_Ilvi9zw_con0ljxz8;
typedef struct X60Qt_0_IAarrayAiS64ZS2_ans73xenm{
  NI64 a[IL64(2)];}
X60Qt_0_IAarrayAiS64ZS2_ans73xenm;
typedef struct X60Qt_0_IAarrayAfS64ZS2_ask5c81m5{
  NF64 a[IL64(2)];}
X60Qt_0_IAarrayAfS64ZS2_ask5c81m5;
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
typedef struct Tally_0_con0ljxz8{
  NI64 functions_0;
  NI64 compared_0;
  NI64 withoutCandidate_0;
  NI64 cases_0;
  NI64 casesCompared_0;
  NI64 notYet_0;
  NI64 lacking_0;
  NI64 values_0;
  NI64 errors_0;}
Tally_0_con0ljxz8;
typedef NU8 Backend_0_dis5o5k5u1;

#define bkCpu_0_dis5o5k5u1 ((NU8)IL64(0))
#define bkTape_0_dis5o5k5u1 ((NU8)IL64(1))
#define bkTally_0_dis5o5k5u1 ((NU8)IL64(2))
typedef struct RefFile_0_ref3e1grm1{
  string_0_sysvq0asl numpy_0;
  string_0_sysvq0asl scipy_0;
  string_0_sysvq0asl scikitLearn_0;
  string_0_sysvq0asl function_0;
  seq_0_Ikibori_con0ljxz8 cases_0;
  seq_0_Ixdx2fh1_alg6wab0a problems_0;}
RefFile_0_ref3e1grm1;
typedef struct RefArray_0_ref3e1grm1{
  string_0_sysvq0asl dtype_0;
  seq_0_Iotb7mc_alg6wab0a shape_0;
  seq_0_Izimvvd1_ans73xenm f_0;
  seq_0_Iotb7mc_alg6wab0a i_0;
  seq_0_Ijmiee61_con0ljxz8 u_0;}
RefArray_0_ref3e1grm1;
typedef struct RefCase_0_ref3e1grm1{
  string_0_sysvq0asl function_0;
  string_0_sysvq0asl label_0;
  NI64 tol_0;
  NI64 whole_0;
  NI64 signal_0;
  seq_0_I0tuylb_ans73xenm args_0;
  RefArray_0_ref3e1grm1 expected_0;
  seq_0_I0tuylb_ans73xenm answers_0;}
RefCase_0_ref3e1grm1;
typedef struct Verdict_0_ref3e1grm1{
  NB8 ok_0;
  NI64 elements_0;
  NI64 differing_0;
  NI64 notSameBits_0;
  NF64 maxUlp_0;
  seq_0_Ixdx2fh1_alg6wab0a messages_0;}
Verdict_0_ref3e1grm1;
typedef struct RefArg_0_ref3e1grm1{
  string_0_sysvq0asl name_0;
  string_0_sysvq0asl kind_0;
  RefArray_0_ref3e1grm1 arr_0;
  NI64 intValue_0;
  NF64 floatValue_0;
  NF64 imagValue_0;
  NB8 boolValue_0;
  seq_0_Iotb7mc_alg6wab0a ints_0;
  string_0_sysvq0asl str_0;}
RefArg_0_ref3e1grm1;
typedef struct seq_0_I7epg22_syn1lfpjv{
  NI64 len_0;
  NC8* data_0;}
seq_0_I7epg22_syn1lfpjv;
typedef struct FileObj_0_syn1lfpjv{
  int fd_0;
  NU8 flags_0;
  seq_0_I7epg22_syn1lfpjv wbuf_0;
  seq_0_I7epg22_syn1lfpjv rbuf_0;
  NI64 rpos_0;}
FileObj_0_syn1lfpjv;
typedef struct X60Qt_0_IArefSX46ileX4fbjX2e0X2esyn1lfpjv_fil5gtkhy{
  NI r_00;
  FileObj_0_syn1lfpjv d_00;}
X60Qt_0_IArefSX46ileX4fbjX2e0X2esyn1lfpjv_fil5gtkhy;
extern Tally_0_con0ljxz8 promotion_0_con0ljxz8(NB8 quiet_1);
extern Tally_0_con0ljxz8 conformance_1_con0ljxz8(Backend_0_dis5o5k5u1 backend_18, NB8 quiet_0);
extern void write_0_syn1lfpjv(X60Qt_0_IArefSX46ileX4fbjX2e0X2esyn1lfpjv_fil5gtkhy* f_6, string_0_sysvq0asl s_0);
extern X60Qt_0_IArefSX46ileX4fbjX2e0X2esyn1lfpjv_fil5gtkhy* stdout_0_syn1lfpjv;
extern void write_7_syn1lfpjv(X60Qt_0_IArefSX46ileX4fbjX2e0X2esyn1lfpjv_fil5gtkhy* f_13, NC8 c_0);
extern string_0_sysvq0asl newStringOfCap_0_sysvq0asl(NI64 len_8);
extern void add_2_sysvq0asl(string_0_sysvq0asl* s_61, string_0_sysvq0asl part_0);
extern string_0_sysvq0asl ampQ_3_sysvq0asl(string_0_sysvq0asl a_72, string_0_sysvq0asl b_22);
extern RefFile_0_ref3e1grm1 parseReference_0_ref3e1grm1(string_0_sysvq0asl text_0);
extern void eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1(RefFile_0_ref3e1grm1* dest_0);
extern void nimStrDestroy(string_0_sysvq0asl s_49);
extern RefCase_0_ref3e1grm1 eQdupQ_SX52efX43aseX2e0X2eref3e1grm1_0_ref3e1grm1(RefCase_0_ref3e1grm1* src_0);
extern N_NOINLINE void __attribute__((noreturn)) panic_0_sysvq0asl(string_0_sysvq0asl s_81);
extern LongString_0_sysvq0asl const strlit_0_I12772532834582577562_ans73xenm;
extern LongString_0_sysvq0asl const strlit_0_I7548690297617547839_ans73xenm;
extern Verdict_0_ref3e1grm1 compare_0_ref3e1grm1(RefCase_0_ref3e1grm1* c_7, RefArray_0_ref3e1grm1* got_1);
extern RefArray_0_ref3e1grm1 eQdupQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1(RefArray_0_ref3e1grm1* src_0);
extern LongString_0_sysvq0asl const strlit_0_I254376287442003950_bufycwoyy1;
extern LongString_0_sysvq0asl const strlit_0_I5800680306735620323_bufycwoyy1;
extern void eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1(RefArray_0_ref3e1grm1* dest_0);
extern NF64 notANumber_0_ref3e1grm1(void);
extern NF64 infinity_0_ref3e1grm1(void);
extern seq_0_Iotb7mc_alg6wab0a atQ_0_Igs0bam1_ans73xenm(X60Qt_0_IAarrayAiS64ZS2_ans73xenm a_21);
extern void eQdestroy_1_Iez2nr5_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_7);
static inline void eQwasMoved_1_Ia0kll01_alg6wab0a(seq_0_Iotb7mc_alg6wab0a* s_8);
extern seq_0_Izimvvd1_ans73xenm atQ_0_Iob1gro_ask8eew22(X60Qt_0_IAarrayAfS64ZS2_ask5c81m5 a_23);
extern void eQdestroy_1_Ittbaxj1_ans73xenm(seq_0_Izimvvd1_ans73xenm s_40);
static inline void eQwasMoved_1_Iu8y1ro1_ans73xenm(seq_0_Izimvvd1_ans73xenm* s_41);
extern void eQwasmovedQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1(RefArray_0_ref3e1grm1* dest_0);
extern NF64 float64FromHex_0_ref3e1grm1(string_0_sysvq0asl s_2, NB8* ok_0);
extern void eQdestroyQ_SX56erdictX2e0X2eref3e1grm1_0_ref3e1grm1(Verdict_0_ref3e1grm1* dest_0);
extern NB8 sameBits_0_ref3e1grm1(NF64 a_0, NF64 b_0);
extern void eQdestroyQ_SX52efX43aseX2e0X2eref3e1grm1_0_ref3e1grm1(RefCase_0_ref3e1grm1* dest_0);
extern NB8 eqQ_21_sysvq0asl(string_0_sysvq0asl a_68, string_0_sysvq0asl b_18);
extern RefArray_0_ref3e1grm1 answer_0_ref3e1grm1(RefCase_0_ref3e1grm1* c_5, string_0_sysvq0asl name_5);
extern string_0_sysvq0asl answerText_0_ref3e1grm1(RefCase_0_ref3e1grm1* c_6, string_0_sysvq0asl name_6);
extern NF64 apart_0_ref3e1grm1(RefArray_0_ref3e1grm1* got_2, RefArray_0_ref3e1grm1* want_1);
extern NF64 ulpDistance_0_ref3e1grm1(NF64 a_1, NF64 b_1, NB8 single_2);
extern NF64 float32FromHex_0_ref3e1grm1(string_0_sysvq0asl s_3, NB8* ok_1);
extern seq_0_Ilvi9zw_con0ljxz8 referenceValues_0_ind32misp(void);
extern NB8 isFloatDtype_0_ref3e1grm1(string_0_sysvq0asl dtype_0);
extern NB8 isSingle_0_ref3e1grm1(string_0_sysvq0asl dtype_2);
extern string_0_sysvq0asl hexOfFloat_0_ref3e1grm1(NF64 x_4, NB8 single_1);
extern NI64 len_4_sysvq0asl(string_0_sysvq0asl s_38);
extern void eQdestroy_1_Iufzhtc1_con0ljxz8(seq_0_Ilvi9zw_con0ljxz8 s_175);
extern void dealloc_1_sysvq0asl(void* p_28);
static inline void seqFenceExit_0_sysvq0asl(NB8 fenced_0);
LongString_0_sysvq0asl const strlit_0_I16523654092367841857_dif3x74ez = {
  .fullLen_0 = IL64(17), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "ERROR self test: "}
;
LongString_0_sysvq0asl const strlit_0_I589008140492914976_dif3x74ez = {
  .fullLen_0 = IL64(39), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "narry-reference 1\012numpy 0\012function add\012"}
;
LongString_0_sysvq0asl const strlit_0_I5419697262134294046_dif3x74ez = {
  .fullLen_0 = IL64(68), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "case tiny\012tol 0\012in x1 float64 2 : 3fb999999999999a 0000000000000000\012"}
;
LongString_0_sysvq0asl const strlit_0_I3732392074077122123_dif3x74ez = {
  .fullLen_0 = IL64(52), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "in x2 float64 2 : 3fc999999999999a 0000000000000000\012"}
;
LongString_0_sysvq0asl const strlit_0_I18123102436010683686_dif3x74ez = {
  .fullLen_0 = IL64(50), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "out float64 2 : 3fd3333333333334 0000000000000000\012"}
;
LongString_0_sysvq0asl const strlit_0_I11026890216673413245_dif3x74ez = {
  .fullLen_0 = IL64(25), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "the smallest file is read"}
;
LongString_0_sysvq0asl const strlit_0_I13438565017143437807_dif3x74ez = {
  .fullLen_0 = IL64(25), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "0.1 + 0.2 is read exactly"}
;
LongString_0_sysvq0asl const strlit_0_I17739400761814576001_dif3x74ez = {
  .fullLen_0 = IL64(25), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "NumPy\'s own answer passes"}
;
LongString_0_sysvq0asl const strlit_0_I9428577676894473296_dif3x74ez = {
  .fullLen_0 = IL64(30), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "a value one bit away is caught"}
;
LongString_0_sysvq0asl const strlit_0_I16048040619767483886_dif3x74ez = {
  .fullLen_0 = IL64(29), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "minus zero for zero is caught"}
;
LongString_0_sysvq0asl const strlit_0_I10155461253938341881_dif3x74ez = {
  .fullLen_0 = IL64(22), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "a NaN for a NaN passes"}
;
LongString_0_sysvq0asl const strlit_0_I380149038972818671_dif3x74ez = {
  .fullLen_0 = IL64(31), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "an infinity for a NaN is caught"}
;
LongString_0_sysvq0asl const strlit_0_I9276981474135300396_dif3x74ez = {
  .fullLen_0 = IL64(23), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "another dtype is caught"}
;
LongString_0_sysvq0asl const strlit_0_I10195605995149979285_dif3x74ez = {
  .fullLen_0 = IL64(23), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "another shape is caught"}
;
LongString_0_sysvq0asl const strlit_0_I7783787512799891819_dif3x74ez = {
  .fullLen_0 = IL64(46), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "a small number near zero passes in a transform"}
;
LongString_0_sysvq0asl const strlit_0_I5404410688933578443_dif3x74ez = {
  .fullLen_0 = IL64(22), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "a larger one is caught"}
;
LongString_0_sysvq0asl const strlit_0_I517876135203077340_dif3x74ez = {
  .fullLen_0 = IL64(43), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "a number for a NaN is caught in a transform"}
;
LongString_0_sysvq0asl const strlit_0_I15189863754533108913_dif3x74ez = {
  .fullLen_0 = IL64(34), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "one ulp passes when one is allowed"}
;
LongString_0_sysvq0asl const strlit_0_I11881039137772409018_dif3x74ez = {
  .fullLen_0 = IL64(16), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "3fd3333333333332"}
;
LongString_0_sysvq0asl const strlit_0_I8297986483608904748_dif3x74ez = {
  .fullLen_0 = IL64(38), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "two ulp are caught when one is allowed"}
;
LongString_0_sysvq0asl const strlit_0_I6159870576628435489_dif3x74ez = {
  .fullLen_0 = IL64(52), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "narry-reference 1\012function exp\012case z\012tol 0\012whole 2\012"}
;
LongString_0_sysvq0asl const strlit_0_I14670425836167109009_dif3x74ez = {
  .fullLen_0 = IL64(49), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "arg by complex 3ff0000000000000 8000000000000000\012"}
;
LongString_0_sysvq0asl const strlit_0_I10798551757441353922_dif3x74ez = {
  .fullLen_0 = IL64(87), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "out complex128 2 : 3ff0000000000000 3c90000000000000 bff0000000000000 0000000000000000\012"}
;
LongString_0_sysvq0asl const strlit_0_I4499852535382907769_dif3x74ez = {
  .fullLen_0 = IL64(24), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "complex numbers are read"}
;
LongString_0_sysvq0asl const strlit_0_I18428786261761475671_dif3x74ez = {
  .fullLen_0 = IL64(38), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "a complex answer passes against itself"}
;
LongString_0_sysvq0asl const strlit_0_I397719895224092385_dif3x74ez = {
  .fullLen_0 = IL64(46), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "a small part far off passes beside a large one"}
;
LongString_0_sysvq0asl const strlit_0_I5436176835994057032_dif3x74ez = {
  .fullLen_0 = IL64(58), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "a number five epsilons away is caught when two are allowed"}
;
LongString_0_sysvq0asl const strlit_0_I16468764775771950039_dif3x74ez = {
  .fullLen_0 = IL64(60), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "the sign of a zero part is caught: it says the side of a cut"}
;
LongString_0_sysvq0asl const strlit_0_I13616834708227214211_dif3x74ez = {
  .fullLen_0 = IL64(46), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "without the tolerance the same bits are wanted"}
;
LongString_0_sysvq0asl const strlit_0_I8972073376869972731_dif3x74ez = {
  .fullLen_0 = IL64(44), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "narry-reference 1\012function add\012case i\012tol 0\012"}
;
LongString_0_sysvq0asl const strlit_0_I17417320391796496590_dif3x74ez = {
  .fullLen_0 = IL64(55), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "out int64 2 : 9223372036854775807 -9223372036854775808\012"}
;
LongString_0_sysvq0asl const strlit_0_I17948479183261878214_dif3x74ez = {
  .fullLen_0 = IL64(26), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "the ends of int64 are read"}
;
LongString_0_sysvq0asl const strlit_0_I5720497386669244186_dif3x74ez = {
  .fullLen_0 = IL64(29), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "an integer one away is caught"}
;
LongString_0_sysvq0asl const strlit_0_I6517222028750710799_dif3x74ez = {
  .fullLen_0 = IL64(44), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "narry-reference 1\012function add\012case u\012tol 0\012"}
;
LongString_0_sysvq0asl const strlit_0_I6439818145511090683_dif3x74ez = {
  .fullLen_0 = IL64(36), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "out uint64 1 : 18446744073709551615\012"}
;
LongString_0_sysvq0asl const strlit_0_I3271707850598433880_dif3x74ez = {
  .fullLen_0 = IL64(25), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "the end of uint64 is read"}
;
LongString_0_sysvq0asl const strlit_0_I100531277842708901_dif3x74ez = {
  .fullLen_0 = IL64(11), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "surprise 1\012"}
;
LongString_0_sysvq0asl const strlit_0_I13474771870470109765_dif3x74ez = {
  .fullLen_0 = IL64(27), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "an unknown line is reported"}
;
LongString_0_sysvq0asl const strlit_0_I794729506736494210_dif3x74ez = {
  .fullLen_0 = IL64(45), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "case broken\012out float64 2 : 0000000000000000\012"}
;
LongString_0_sysvq0asl const strlit_0_I11983222913819542071_dif3x74ez = {
  .fullLen_0 = IL64(38), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "a wrong number of elements is reported"}
;
LongString_0_sysvq0asl const strlit_0_I840595608565022378_dif3x74ez = {
  .fullLen_0 = IL64(71), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "narry-reference 1\012scikit-learn 0\012function fit\012case tiny\012arg seed int 1\012"}
;
LongString_0_sysvq0asl const strlit_0_I2418296587803395204_dif3x74ez = {
  .fullLen_0 = IL64(109), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "answer coef float64 2 : 4000000000000000 3ff0000000000000\012answer steps int64 - : 7\012answer stop str slope\012end\012"}
;
LongString_0_sysvq0asl const strlit_0_I5616163207364777107_dif3x74ez = {
  .fullLen_0 = IL64(35), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "a case with several answers is read"}
;
LongString_0_sysvq0asl const strlit_0_I10471308100493071706_dif3x74ez = {
  .fullLen_0 = IL64(30), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "an answer is found by its name"}
;
LongString_0_sysvq0asl const strlit_0_I8766347228660123340_dif3x74ez = {
  .fullLen_0 = IL64(23), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "an answer can be a word"}
;
LongString_0_sysvq0asl const strlit_0_I6619399856793143557_dif3x74ez = {
  .fullLen_0 = IL64(36), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "an answer that is not there is empty"}
;
LongString_0_sysvq0asl const strlit_0_I3091683910789367289_dif3x74ez = {
  .fullLen_0 = IL64(36), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "an answer is no distance from itself"}
;
LongString_0_sysvq0asl const strlit_0_I3115289517983094709_dif3x74ez = {
  .fullLen_0 = IL64(58), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "a half away, where the largest number is two, is a quarter"}
;
LongString_0_sysvq0asl const strlit_0_I15388440576086280917_dif3x74ez = {
  .fullLen_0 = IL64(30), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "a NaN is far from every answer"}
;
LongString_0_sysvq0asl const strlit_0_I3972537618330298430_dif3x74ez = {
  .fullLen_0 = IL64(20), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "another shape is far"}
;
LongString_0_sysvq0asl const strlit_0_I15945901444781204825_dif3x74ez = {
  .fullLen_0 = IL64(27), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "function fit\012case none\012end\012"}
;
LongString_0_sysvq0asl const strlit_0_I15211246618494785308_dif3x74ez = {
  .fullLen_0 = IL64(36), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "a case without an answer is reported"}
;
LongString_0_sysvq0asl const strlit_0_I14054383327272458305_dif3x74ez = {
  .fullLen_0 = IL64(43), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "function fit\012case cut\012answer x int64 - : 1\012"}
;
LongString_0_sysvq0asl const strlit_0_I16934002936164210240_dif3x74ez = {
  .fullLen_0 = IL64(34), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "a case without its end is reported"}
;
LongString_0_sysvq0asl const strlit_0_I12509665269549024007_dif3x74ez = {
  .fullLen_0 = IL64(16), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "3fefffffffffffff"}
;
LongString_0_sysvq0asl const strlit_0_I4191123624553992345_dif3x74ez = {
  .fullLen_0 = IL64(52), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "the float before 1.0 is one away, across an exponent"}
;
LongString_0_sysvq0asl const strlit_0_I13106104258831554220_dif3x74ez = {
  .fullLen_0 = IL64(16), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "0010000000000000"}
;
LongString_0_sysvq0asl const strlit_0_I13435178955445131299_dif3x74ez = {
  .fullLen_0 = IL64(16), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "000fffffffffffff"}
;
LongString_0_sysvq0asl const strlit_0_I3003770697854786026_dif3x74ez = {
  .fullLen_0 = IL64(58), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "the largest subnormal is one away from the smallest normal"}
;
LongString_0_sysvq0asl const strlit_0_I14020221290697523890_dif3x74ez = {
  .fullLen_0 = IL64(16), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "0000000000000001"}
;
LongString_0_sysvq0asl const strlit_0_I16741056397225768122_dif3x74ez = {
  .fullLen_0 = IL64(16), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "8000000000000001"}
;
LongString_0_sysvq0asl const strlit_0_I18391303520741131182_dif3x74ez = {
  .fullLen_0 = IL64(54), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "the smallest floats on each side of zero are two apart"}
;
LongString_0_sysvq0asl const strlit_0_I775226176873968679_dif3x74ez = {
  .fullLen_0 = IL64(10), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "far is far"}
;
LongString_0_sysvq0asl const strlit_0_I3491958829794004292_dif3x74ez = {
  .fullLen_0 = IL64(8), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "3f800000"}
;
LongString_0_sysvq0asl const strlit_0_I3491959929305632503_dif3x74ez = {
  .fullLen_0 = IL64(8), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "3f800001"}
;
LongString_0_sysvq0asl const strlit_0_I11568743523115801353_dif3x74ez = {
  .fullLen_0 = IL64(23), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "float32 has its own ulp"}
;
LongString_0_sysvq0asl const strlit_0_I9293999194716345618_dif3x74ez = {
  .fullLen_0 = IL64(10), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "the float "}
;
LongString_0_sysvq0asl const strlit_0_I4192680392787447634_dif3x74ez = {
  .fullLen_0 = IL64(22), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " survives a round trip"}
;
LongString_0_sysvq0asl const strlit_0_I11856812929865396631_dif3x74ez = {
  .fullLen_0 = IL64(21), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "the files hold floats"}
;
Tally_0_con0ljxz8 difftest_1_dif3x74ez(NB8 quiet_0){
  Tally_0_con0ljxz8 result_0;
  result_0 = promotion_0_con0ljxz8(quiet_0);
  {
    Backend_0_dis5o5k5u1 X60Qii_0 = IL64(0);
    while  (NIM_TRUE) {
      {
        Tally_0_con0ljxz8 X60Qii_2 = conformance_1_con0ljxz8(X60Qii_0, quiet_0);
        result_0.functions_0 = ((NI64)(result_0.functions_0 + X60Qii_2.functions_0));
        result_0.compared_0 = ((NI64)(result_0.compared_0 + X60Qii_2.compared_0));
        result_0.withoutCandidate_0 = ((NI64)(result_0.withoutCandidate_0 + X60Qii_2.withoutCandidate_0));
        result_0.cases_0 = ((NI64)(result_0.cases_0 + X60Qii_2.cases_0));
        result_0.casesCompared_0 = ((NI64)(result_0.casesCompared_0 + X60Qii_2.casesCompared_0));
        result_0.notYet_0 = ((NI64)(result_0.notYet_0 + X60Qii_2.notYet_0));
        result_0.lacking_0 = ((NI64)(result_0.lacking_0 + X60Qii_2.lacking_0));
        result_0.values_0 = ((NI64)(result_0.values_0 + X60Qii_2.values_0));
        result_0.errors_0 = ((NI64)(result_0.errors_0 + X60Qii_2.errors_0));}
      if  (X60Qii_0 == IL64(2)) {
        {
          goto X60Qii_1;}}
      ;
      X60Qii_0 = ((Backend_0_dis5o5k5u1)(X60Qii_0 + ((Backend_0_dis5o5k5u1)IL64(1))));}
    X60Qii_1: ;}
  XC2QXB4Qlx_1: ;
  return result_0;}
void check_0_dif3x74ez(NB8 condition_0, string_0_sysvq0asl what_0, NI64* failures_0){
  if  ((!condition_0)) {
    {
      write_0_syn1lfpjv(stdout_0_syn1lfpjv, (string_0_sysvq0asl){
        .bytes_0 = 8295721014253471230ull, .more_0 = (&strlit_0_I16523654092367841857_dif3x74ez)}
      );
      write_0_syn1lfpjv(stdout_0_syn1lfpjv, what_0);
      write_7_syn1lfpjv(stdout_0_syn1lfpjv, (NC8)'\012');
      (*failures_0) = ((NI64)((*failures_0) + IL64(1)));}}
  ;}
NI64 selfTest_0_dif3x74ez(void){
  NI64 result_1;
  result_1 = IL64(0);
  NB8 ok_0 = NIM_FALSE;
  string_0_sysvq0asl X60Qdc_1 = newStringOfCap_0_sysvq0asl(IL64(159));
  add_2_sysvq0asl((&X60Qdc_1), (string_0_sysvq0asl){
    .bytes_0 = 8227365626727984894ull, .more_0 = (&strlit_0_I589008140492914976_dif3x74ez)}
  );
  add_2_sysvq0asl((&X60Qdc_1), (string_0_sysvq0asl){
    .bytes_0 = 7598734091380417534ull, .more_0 = (&strlit_0_I5419697262134294046_dif3x74ez)}
  );
  add_2_sysvq0asl((&X60Qdc_1), (string_0_sysvq0asl){
    .bytes_0 = 7358937282644961790ull, .more_0 = (&strlit_0_I3732392074077122123_dif3x74ez)}
  );
  string_0_sysvq0asl text_0 = ampQ_3_sysvq0asl(X60Qdc_1, (string_0_sysvq0asl){
    .bytes_0 = 8028904525273591806ull, .more_0 = (&strlit_0_I18123102436010683686_dif3x74ez)}
  );
  RefFile_0_ref3e1grm1 file_0 = parseReference_0_ref3e1grm1(text_0);
  NB8 X60Qx_0;
  NI64 X60Qx_1;
  {
    {
      X60Qx_1 = file_0.problems_0.len_0;
      returnLabelX60Qh_3: ;}}
  if  (X60Qx_1 == IL64(0)) {
    {
      NI64 X60Qx_2;
      {
        {
          X60Qx_2 = file_0.cases_0.len_0;
          returnLabelX60Qh_6: ;}}
      X60Qx_0 = (X60Qx_2 == IL64(1));}}
  else {
    {
      X60Qx_0 = NIM_FALSE;}}
  ;
  check_0_dif3x74ez(X60Qx_0, (string_0_sysvq0asl){
    .bytes_0 = 7020393977117963518ull, .more_0 = (&strlit_0_I11026890216673413245_dif3x74ez)}
  , (&result_1));
  NI64 X60Qx_3;
  {
    {
      X60Qx_3 = file_0.cases_0.len_0;
      returnLabelX60Qh_9: ;}}
  if  ((!(X60Qx_3 == IL64(1)))) {
    {
      eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
      nimStrDestroy(text_0);
      nimStrDestroy(X60Qdc_1);
      return result_1;}}
  ;
  RefCase_0_ref3e1grm1* X60Qx_4;
  {
    {
      X60Qx_4 = (&(*(&file_0.cases_0)).data_0[IL64(0)]);
      returnLabelX60Qh_13: ;}}
  RefCase_0_ref3e1grm1 c_0 = eQdupQ_SX52efX43aseX2e0X2eref3e1grm1_0_ref3e1grm1((&(*X60Qx_4)));
  NF64* X60Qx_5;
  {
    seq_0_Izimvvd1_ans73xenm* sX60Qh_14 = (&c_0.expected_0.f_0);
    {
      if  ((!(IL64(0) < (*sX60Qh_14).len_0))) {
        panic_0_sysvq0asl((string_0_sysvq0asl){
          .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
        );}
      ;
      if  ((!(IL64(0) <= IL64(0)))) {
        panic_0_sysvq0asl((string_0_sysvq0asl){
          .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
        );}
      ;
      {
        {
          X60Qx_5 = (&(*(&(*sX60Qh_14))).data_0[IL64(0)]);
          returnLabelX60Qh_21: ;}}
      returnLabelX60Qh_17: ;}}
  check_0_dif3x74ez(((*X60Qx_5) == ((NF64)0.30000000000000004)), (string_0_sysvq0asl){
    .bytes_0 = 3467819130339340542ull, .more_0 = (&strlit_0_I13438565017143437807_dif3x74ez)}
  , (&result_1));
  Verdict_0_ref3e1grm1 X60Qx_6 = compare_0_ref3e1grm1((&c_0), (&c_0.expected_0));
  check_0_dif3x74ez(X60Qx_6.ok_0, (string_0_sysvq0asl){
    .bytes_0 = 8297734224794177278ull, .more_0 = (&strlit_0_I17739400761814576001_dif3x74ez)}
  , (&result_1));
  RefArray_0_ref3e1grm1 off_0 = eQdupQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&c_0.expected_0));
  {
    seq_0_Izimvvd1_ans73xenm* sX60Qh_22 = (&off_0.f_0);
    {
      if  ((!(IL64(0) < (*sX60Qh_22).len_0))) {
        panic_0_sysvq0asl((string_0_sysvq0asl){
          .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I254376287442003950_bufycwoyy1)}
        );}
      ;
      if  ((!(IL64(0) <= IL64(0)))) {
        panic_0_sysvq0asl((string_0_sysvq0asl){
          .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I5800680306735620323_bufycwoyy1)}
        );}
      ;
      {
        {
          (*sX60Qh_22).data_0[IL64(0)] = 0.3;
          returnLabelX60Qh_29: ;}}
      returnLabelX60Qh_25: ;}}
  Verdict_0_ref3e1grm1 v_0 = compare_0_ref3e1grm1((&c_0), (&off_0));
  NB8 X60Qx_7;
  if  (v_0.ok_0) {
    goto XC2QXB4Qcl_3;}
  ;
  XC2QXB4Qcz_4: ;
  if  ((!(v_0.differing_0 == IL64(1)))) {
    goto XC2QXB4Qcl_3;}
  ;
  XC2QXB4Qct_1: ;
  {
    X60Qx_7 = (v_0.maxUlp_0 == 1.0);}
  goto XC2QXB4Qce_2;
  XC2QXB4Qcl_3: ;
  {
    X60Qx_7 = NIM_FALSE;}
  XC2QXB4Qce_2: ;
  check_0_dif3x74ez(X60Qx_7, (string_0_sysvq0asl){
    .bytes_0 = 7310868735955329534ull, .more_0 = (&strlit_0_I9428577676894473296_dif3x74ez)}
  , (&result_1));
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&off_0));
  off_0 = eQdupQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&c_0.expected_0));
  {
    seq_0_Izimvvd1_ans73xenm* sX60Qh_30 = (&off_0.f_0);
    {
      if  ((!(IL64(1) < (*sX60Qh_30).len_0))) {
        panic_0_sysvq0asl((string_0_sysvq0asl){
          .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I254376287442003950_bufycwoyy1)}
        );}
      ;
      if  ((!(IL64(0) <= IL64(1)))) {
        panic_0_sysvq0asl((string_0_sysvq0asl){
          .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I5800680306735620323_bufycwoyy1)}
        );}
      ;
      {
        {
          (*sX60Qh_30).data_0[IL64(1)] = -0.0;
          returnLabelX60Qh_37: ;}}
      returnLabelX60Qh_33: ;}}
  Verdict_0_ref3e1grm1 X60Qx_8 = compare_0_ref3e1grm1((&c_0), (&off_0));
  check_0_dif3x74ez((!X60Qx_8.ok_0), (string_0_sysvq0asl){
    .bytes_0 = 8800160620082720254ull, .more_0 = (&strlit_0_I16048040619767483886_dif3x74ez)}
  , (&result_1));
  RefCase_0_ref3e1grm1 nans_0 = eQdupQ_SX52efX43aseX2e0X2eref3e1grm1_0_ref3e1grm1((&c_0));
  NF64 X60Qx_9 = notANumber_0_ref3e1grm1();
  {
    seq_0_Izimvvd1_ans73xenm* sX60Qh_38 = (&nans_0.expected_0.f_0);
    {
      if  ((!(IL64(0) < (*sX60Qh_38).len_0))) {
        panic_0_sysvq0asl((string_0_sysvq0asl){
          .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I254376287442003950_bufycwoyy1)}
        );}
      ;
      if  ((!(IL64(0) <= IL64(0)))) {
        panic_0_sysvq0asl((string_0_sysvq0asl){
          .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I5800680306735620323_bufycwoyy1)}
        );}
      ;
      {
        {
          (*sX60Qh_38).data_0[IL64(0)] = X60Qx_9;
          returnLabelX60Qh_45: ;}}
      returnLabelX60Qh_41: ;}}
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&off_0));
  off_0 = eQdupQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&nans_0.expected_0));
  Verdict_0_ref3e1grm1 X60Qx_10 = compare_0_ref3e1grm1((&nans_0), (&off_0));
  check_0_dif3x74ez(X60Qx_10.ok_0, (string_0_sysvq0asl){
    .bytes_0 = 7358967970952929790ull, .more_0 = (&strlit_0_I10155461253938341881_dif3x74ez)}
  , (&result_1));
  NF64 X60Qx_11 = infinity_0_ref3e1grm1();
  {
    seq_0_Izimvvd1_ans73xenm* sX60Qh_46 = (&off_0.f_0);
    {
      if  ((!(IL64(0) < (*sX60Qh_46).len_0))) {
        panic_0_sysvq0asl((string_0_sysvq0asl){
          .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I254376287442003950_bufycwoyy1)}
        );}
      ;
      if  ((!(IL64(0) <= IL64(0)))) {
        panic_0_sysvq0asl((string_0_sysvq0asl){
          .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I5800680306735620323_bufycwoyy1)}
        );}
      ;
      {
        {
          (*sX60Qh_46).data_0[IL64(0)] = X60Qx_11;
          returnLabelX60Qh_53: ;}}
      returnLabelX60Qh_49: ;}}
  Verdict_0_ref3e1grm1 X60Qx_12 = compare_0_ref3e1grm1((&nans_0), (&off_0));
  check_0_dif3x74ez((!X60Qx_12.ok_0), (string_0_sysvq0asl){
    .bytes_0 = 7594879219401646590ull, .more_0 = (&strlit_0_I380149038972818671_dif3x74ez)}
  , (&result_1));
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&off_0));
  off_0 = eQdupQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&c_0.expected_0));
  string_0_sysvq0asl* X60Qlhs_0 = (&off_0.dtype_0);
  nimStrDestroy((*X60Qlhs_0));
  (*X60Qlhs_0) = (string_0_sysvq0asl){
    .bytes_0 = 3617362887538664967ull, .more_0 = NIM_NIL}
  ;
  Verdict_0_ref3e1grm1 X60Qx_13 = compare_0_ref3e1grm1((&c_0), (&off_0));
  check_0_dif3x74ez((!X60Qx_13.ok_0), (string_0_sysvq0asl){
    .bytes_0 = 8243109542266561022ull, .more_0 = (&strlit_0_I9276981474135300396_dif3x74ez)}
  , (&result_1));
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&off_0));
  off_0 = eQdupQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&c_0.expected_0));
  seq_0_Iotb7mc_alg6wab0a X60Qx_14 = atQ_0_Igs0bam1_ans73xenm((X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
    .a = {
      IL64(2), IL64(1)}}
  );
  seq_0_Iotb7mc_alg6wab0a* X60Qlhs_1 = (&off_0.shape_0);
  eQdestroy_1_Iez2nr5_alg6wab0a((*X60Qlhs_1));
  (*X60Qlhs_1) = X60Qx_14;
  eQwasMoved_1_Ia0kll01_alg6wab0a((&X60Qx_14));
  Verdict_0_ref3e1grm1 X60Qx_15 = compare_0_ref3e1grm1((&c_0), (&off_0));
  check_0_dif3x74ez((!X60Qx_15.ok_0), (string_0_sysvq0asl){
    .bytes_0 = 8243109542266561022ull, .more_0 = (&strlit_0_I10195605995149979285_dif3x74ez)}
  , (&result_1));
  RefCase_0_ref3e1grm1 transform_0 = eQdupQ_SX52efX43aseX2e0X2eref3e1grm1_0_ref3e1grm1((&c_0));
  seq_0_Izimvvd1_ans73xenm X60Qx_16 = atQ_0_Iob1gro_ask8eew22((X60Qt_0_IAarrayAfS64ZS2_ask5c81m5){
    .a = {
      1.0, 0.0}}
  );
  seq_0_Izimvvd1_ans73xenm* X60Qlhs_2 = (&transform_0.expected_0.f_0);
  eQdestroy_1_Ittbaxj1_ans73xenm((*X60Qlhs_2));
  (*X60Qlhs_2) = X60Qx_16;
  eQwasMoved_1_Iu8y1ro1_ans73xenm((&X60Qx_16));
  transform_0.signal_0 = IL64(2);
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&off_0));
  off_0 = eQdupQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&transform_0.expected_0));
  {
    seq_0_Izimvvd1_ans73xenm* sX60Qh_54 = (&off_0.f_0);
    {
      if  ((!(IL64(1) < (*sX60Qh_54).len_0))) {
        panic_0_sysvq0asl((string_0_sysvq0asl){
          .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I254376287442003950_bufycwoyy1)}
        );}
      ;
      if  ((!(IL64(0) <= IL64(1)))) {
        panic_0_sysvq0asl((string_0_sysvq0asl){
          .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I5800680306735620323_bufycwoyy1)}
        );}
      ;
      {
        {
          (*sX60Qh_54).data_0[IL64(1)] = 4e-16;
          returnLabelX60Qh_61: ;}}
      returnLabelX60Qh_57: ;}}
  Verdict_0_ref3e1grm1 X60Qx_17 = compare_0_ref3e1grm1((&transform_0), (&off_0));
  check_0_dif3x74ez(X60Qx_17.ok_0, (string_0_sysvq0asl){
    .bytes_0 = 7812726576291799550ull, .more_0 = (&strlit_0_I7783787512799891819_dif3x74ez)}
  , (&result_1));
  {
    seq_0_Izimvvd1_ans73xenm* sX60Qh_62 = (&off_0.f_0);
    {
      if  ((!(IL64(1) < (*sX60Qh_62).len_0))) {
        panic_0_sysvq0asl((string_0_sysvq0asl){
          .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I254376287442003950_bufycwoyy1)}
        );}
      ;
      if  ((!(IL64(0) <= IL64(1)))) {
        panic_0_sysvq0asl((string_0_sysvq0asl){
          .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I5800680306735620323_bufycwoyy1)}
        );}
      ;
      {
        {
          (*sX60Qh_62).data_0[IL64(1)] = 5e-16;
          returnLabelX60Qh_69: ;}}
      returnLabelX60Qh_65: ;}}
  Verdict_0_ref3e1grm1 X60Qx_18 = compare_0_ref3e1grm1((&transform_0), (&off_0));
  check_0_dif3x74ez((!X60Qx_18.ok_0), (string_0_sysvq0asl){
    .bytes_0 = 7306934683183374846ull, .more_0 = (&strlit_0_I5404410688933578443_dif3x74ez)}
  , (&result_1));
  NF64 X60Qx_19 = notANumber_0_ref3e1grm1();
  {
    seq_0_Izimvvd1_ans73xenm* sX60Qh_70 = (&transform_0.expected_0.f_0);
    {
      if  ((!(IL64(1) < (*sX60Qh_70).len_0))) {
        panic_0_sysvq0asl((string_0_sysvq0asl){
          .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I254376287442003950_bufycwoyy1)}
        );}
      ;
      if  ((!(IL64(0) <= IL64(1)))) {
        panic_0_sysvq0asl((string_0_sysvq0asl){
          .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I5800680306735620323_bufycwoyy1)}
        );}
      ;
      {
        {
          (*sX60Qh_70).data_0[IL64(1)] = X60Qx_19;
          returnLabelX60Qh_77: ;}}
      returnLabelX60Qh_73: ;}}
  Verdict_0_ref3e1grm1 X60Qx_20 = compare_0_ref3e1grm1((&transform_0), (&off_0));
  check_0_dif3x74ez((!X60Qx_20.ok_0), (string_0_sysvq0asl){
    .bytes_0 = 7305521896674583038ull, .more_0 = (&strlit_0_I517876135203077340_dif3x74ez)}
  , (&result_1));
  RefCase_0_ref3e1grm1 loose_0 = eQdupQ_SX52efX43aseX2e0X2eref3e1grm1_0_ref3e1grm1((&c_0));
  loose_0.tol_0 = IL64(1);
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&off_0));
  off_0 = c_0.expected_0;
  eQwasmovedQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&c_0.expected_0));
  {
    seq_0_Izimvvd1_ans73xenm* sX60Qh_78 = (&off_0.f_0);
    {
      if  ((!(IL64(0) < (*sX60Qh_78).len_0))) {
        panic_0_sysvq0asl((string_0_sysvq0asl){
          .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I254376287442003950_bufycwoyy1)}
        );}
      ;
      if  ((!(IL64(0) <= IL64(0)))) {
        panic_0_sysvq0asl((string_0_sysvq0asl){
          .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I5800680306735620323_bufycwoyy1)}
        );}
      ;
      {
        {
          (*sX60Qh_78).data_0[IL64(0)] = 0.3;
          returnLabelX60Qh_85: ;}}
      returnLabelX60Qh_81: ;}}
  Verdict_0_ref3e1grm1 X60Qx_21 = compare_0_ref3e1grm1((&loose_0), (&off_0));
  check_0_dif3x74ez(X60Qx_21.ok_0, (string_0_sysvq0asl){
    .bytes_0 = 8100978611733819390ull, .more_0 = (&strlit_0_I15189863754533108913_dif3x74ez)}
  , (&result_1));
  NF64 X60Qx_22 = float64FromHex_0_ref3e1grm1((string_0_sysvq0asl){
    .bytes_0 = 3689348815567336446ull, .more_0 = (&strlit_0_I11881039137772409018_dif3x74ez)}
  , (&ok_0));
  {
    seq_0_Izimvvd1_ans73xenm* sX60Qh_86 = (&off_0.f_0);
    {
      if  ((!(IL64(0) < (*sX60Qh_86).len_0))) {
        panic_0_sysvq0asl((string_0_sysvq0asl){
          .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I254376287442003950_bufycwoyy1)}
        );}
      ;
      if  ((!(IL64(0) <= IL64(0)))) {
        panic_0_sysvq0asl((string_0_sysvq0asl){
          .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I5800680306735620323_bufycwoyy1)}
        );}
      ;
      {
        {
          (*sX60Qh_86).data_0[IL64(0)] = X60Qx_22;
          returnLabelX60Qh_93: ;}}
      returnLabelX60Qh_89: ;}}
  eQdestroyQ_SX56erdictX2e0X2eref3e1grm1_0_ref3e1grm1((&v_0));
  v_0 = compare_0_ref3e1grm1((&loose_0), (&off_0));
  NB8 X60Qx_23;
  if  ((!v_0.ok_0)) {
    {
      X60Qx_23 = (v_0.maxUlp_0 == 2.0);}}
  else {
    {
      X60Qx_23 = NIM_FALSE;}}
  ;
  check_0_dif3x74ez(X60Qx_23, (string_0_sysvq0asl){
    .bytes_0 = 8100978611902182654ull, .more_0 = (&strlit_0_I8297986483608904748_dif3x74ez)}
  , (&result_1));
  string_0_sysvq0asl X60Qdc_2 = newStringOfCap_0_sysvq0asl(IL64(188));
  add_2_sysvq0asl((&X60Qdc_2), (string_0_sysvq0asl){
    .bytes_0 = 8227365626727984894ull, .more_0 = (&strlit_0_I6159870576628435489_dif3x74ez)}
  );
  add_2_sysvq0asl((&X60Qdc_2), (string_0_sysvq0asl){
    .bytes_0 = 2340009372709708286ull, .more_0 = (&strlit_0_I14670425836167109009_dif3x74ez)}
  );
  add_2_sysvq0asl((&X60Qdc_2), (string_0_sysvq0asl){
    .bytes_0 = 7885630463592984574ull, .more_0 = (&strlit_0_I10798551757441353922_dif3x74ez)}
  );
  RefFile_0_ref3e1grm1 pair_0 = parseReference_0_ref3e1grm1(X60Qdc_2);
  NB8 X60Qx_24;
  {
    NI64 X60Qx_27;
    {
      {
        X60Qx_27 = pair_0.problems_0.len_0;
        returnLabelX60Qh_96: ;}}
    if  ((!(X60Qx_27 == IL64(0)))) {
      {
        goto X60QL_25;}}
    ;
    {
      NI64 X60Qx_28;
      {
        {
          X60Qx_28 = pair_0.cases_0.len_0;
          returnLabelX60Qh_99: ;}}
      if  ((!(X60Qx_28 == IL64(1)))) {
        {
          goto X60QL_25;}}
      ;}
    {
      RefCase_0_ref3e1grm1* X60Qx_29;
      {
        {
          X60Qx_29 = (&(*(&pair_0.cases_0)).data_0[IL64(0)]);
          returnLabelX60Qh_103: ;}}
      if  ((!((*X60Qx_29).whole_0 == IL64(2)))) {
        {
          goto X60QL_25;}}
      ;}
    {
      RefCase_0_ref3e1grm1* X60Qx_30;
      {
        {
          X60Qx_30 = (&(*(&pair_0.cases_0)).data_0[IL64(0)]);
          returnLabelX60Qh_107: ;}}
      RefArg_0_ref3e1grm1* X60Qx_31;
      {
        seq_0_I0tuylb_ans73xenm* sX60Qh_108 = (&(*X60Qx_30).args_0);
        {
          if  ((!(IL64(0) < (*sX60Qh_108).len_0))) {
            panic_0_sysvq0asl((string_0_sysvq0asl){
              .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
            );}
          ;
          if  ((!(IL64(0) <= IL64(0)))) {
            panic_0_sysvq0asl((string_0_sysvq0asl){
              .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
            );}
          ;
          {
            {
              X60Qx_31 = (&(*(&(*sX60Qh_108))).data_0[IL64(0)]);
              returnLabelX60Qh_115: ;}}
          returnLabelX60Qh_111: ;}}
      if  ((!((*X60Qx_31).floatValue_0 == 1.0))) {
        {
          goto X60QL_25;}}
      ;}
    RefCase_0_ref3e1grm1* X60Qx_32;
    {
      {
        X60Qx_32 = (&(*(&pair_0.cases_0)).data_0[IL64(0)]);
        returnLabelX60Qh_119: ;}}
    RefArg_0_ref3e1grm1* X60Qx_33;
    {
      seq_0_I0tuylb_ans73xenm* sX60Qh_120 = (&(*X60Qx_32).args_0);
      {
        if  ((!(IL64(0) < (*sX60Qh_120).len_0))) {
          panic_0_sysvq0asl((string_0_sysvq0asl){
            .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
          );}
        ;
        if  ((!(IL64(0) <= IL64(0)))) {
          panic_0_sysvq0asl((string_0_sysvq0asl){
            .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
          );}
        ;
        {
          {
            X60Qx_33 = (&(*(&(*sX60Qh_120))).data_0[IL64(0)]);
            returnLabelX60Qh_127: ;}}
        returnLabelX60Qh_123: ;}}
    NB8 X60Qx_34 = sameBits_0_ref3e1grm1((*X60Qx_33).imagValue_0, -0.0);
    X60Qx_24 = X60Qx_34;}
  goto X60QL_26;
  X60QL_25: ;
  X60Qx_24 = NIM_FALSE;
  X60QL_26: ;
  check_0_dif3x74ez(X60Qx_24, (string_0_sysvq0asl){
    .bytes_0 = 8675459487327282174ull, .more_0 = (&strlit_0_I4499852535382907769_dif3x74ez)}
  , (&result_1));
  NI64 X60Qx_35;
  {
    {
      X60Qx_35 = pair_0.cases_0.len_0;
      returnLabelX60Qh_130: ;}}
  if  (X60Qx_35 == IL64(1)) {
    {
      RefCase_0_ref3e1grm1* X60Qx_36;
      {
        {
          X60Qx_36 = (&(*(&pair_0.cases_0)).data_0[IL64(0)]);
          returnLabelX60Qh_134: ;}}
      RefCase_0_ref3e1grm1 z_0 = eQdupQ_SX52efX43aseX2e0X2eref3e1grm1_0_ref3e1grm1((&(*X60Qx_36)));
      Verdict_0_ref3e1grm1 X60Qx_37 = compare_0_ref3e1grm1((&z_0), (&z_0.expected_0));
      check_0_dif3x74ez(X60Qx_37.ok_0, (string_0_sysvq0asl){
        .bytes_0 = 7813865678659674622ull, .more_0 = (&strlit_0_I18428786261761475671_dif3x74ez)}
      , (&result_1));
      RefArray_0_ref3e1grm1 near_0 = eQdupQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&z_0.expected_0));
      {
        seq_0_Izimvvd1_ans73xenm* sX60Qh_135 = (&near_0.f_0);
        {
          if  ((!(IL64(1) < (*sX60Qh_135).len_0))) {
            panic_0_sysvq0asl((string_0_sysvq0asl){
              .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I254376287442003950_bufycwoyy1)}
            );}
          ;
          if  ((!(IL64(0) <= IL64(1)))) {
            panic_0_sysvq0asl((string_0_sysvq0asl){
              .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I5800680306735620323_bufycwoyy1)}
            );}
          ;
          {
            {
              (*sX60Qh_135).data_0[IL64(1)] = 0.0;
              returnLabelX60Qh_142: ;}}
          returnLabelX60Qh_138: ;}}
      Verdict_0_ref3e1grm1 X60Qx_38 = compare_0_ref3e1grm1((&z_0), (&near_0));
      check_0_dif3x74ez(X60Qx_38.ok_0, (string_0_sysvq0asl){
        .bytes_0 = 7812726576291799550ull, .more_0 = (&strlit_0_I397719895224092385_dif3x74ez)}
      , (&result_1));
      {
        seq_0_Izimvvd1_ans73xenm* sX60Qh_143 = (&near_0.f_0);
        {
          if  ((!(IL64(1) < (*sX60Qh_143).len_0))) {
            panic_0_sysvq0asl((string_0_sysvq0asl){
              .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I254376287442003950_bufycwoyy1)}
            );}
          ;
          if  ((!(IL64(0) <= IL64(1)))) {
            panic_0_sysvq0asl((string_0_sysvq0asl){
              .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I5800680306735620323_bufycwoyy1)}
            );}
          ;
          {
            {
              (*sX60Qh_143).data_0[IL64(1)] = 1e-15;
              returnLabelX60Qh_150: ;}}
          returnLabelX60Qh_146: ;}}
      Verdict_0_ref3e1grm1 X60Qx_39 = compare_0_ref3e1grm1((&z_0), (&near_0));
      check_0_dif3x74ez((!X60Qx_39.ok_0), (string_0_sysvq0asl){
        .bytes_0 = 7305521896674583038ull, .more_0 = (&strlit_0_I5436176835994057032_dif3x74ez)}
      , (&result_1));
      eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&near_0));
      near_0 = eQdupQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&z_0.expected_0));
      {
        seq_0_Izimvvd1_ans73xenm* sX60Qh_151 = (&near_0.f_0);
        {
          if  ((!(IL64(3) < (*sX60Qh_151).len_0))) {
            panic_0_sysvq0asl((string_0_sysvq0asl){
              .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I254376287442003950_bufycwoyy1)}
            );}
          ;
          if  ((!(IL64(0) <= IL64(3)))) {
            panic_0_sysvq0asl((string_0_sysvq0asl){
              .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I5800680306735620323_bufycwoyy1)}
            );}
          ;
          {
            {
              (*sX60Qh_151).data_0[IL64(3)] = -0.0;
              returnLabelX60Qh_158: ;}}
          returnLabelX60Qh_154: ;}}
      Verdict_0_ref3e1grm1 X60Qx_40 = compare_0_ref3e1grm1((&z_0), (&near_0));
      check_0_dif3x74ez((!X60Qx_40.ok_0), (string_0_sysvq0asl){
        .bytes_0 = 7451613641438688510ull, .more_0 = (&strlit_0_I16468764775771950039_dif3x74ez)}
      , (&result_1));
      RefCase_0_ref3e1grm1 strict_0 = eQdupQ_SX52efX43aseX2e0X2eref3e1grm1_0_ref3e1grm1((&z_0));
      strict_0.whole_0 = IL64(0);
      eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&near_0));
      near_0 = z_0.expected_0;
      eQwasmovedQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&z_0.expected_0));
      {
        seq_0_Izimvvd1_ans73xenm* sX60Qh_159 = (&near_0.f_0);
        {
          if  ((!(IL64(1) < (*sX60Qh_159).len_0))) {
            panic_0_sysvq0asl((string_0_sysvq0asl){
              .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I254376287442003950_bufycwoyy1)}
            );}
          ;
          if  ((!(IL64(0) <= IL64(1)))) {
            panic_0_sysvq0asl((string_0_sysvq0asl){
              .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I5800680306735620323_bufycwoyy1)}
            );}
          ;
          {
            {
              (*sX60Qh_159).data_0[IL64(1)] = 0.0;
              returnLabelX60Qh_166: ;}}
          returnLabelX60Qh_162: ;}}
      Verdict_0_ref3e1grm1 X60Qx_41 = compare_0_ref3e1grm1((&strict_0), (&near_0));
      check_0_dif3x74ez((!X60Qx_41.ok_0), (string_0_sysvq0asl){
        .bytes_0 = 8391735975095138302ull, .more_0 = (&strlit_0_I13616834708227214211_dif3x74ez)}
      , (&result_1));
      eQdestroyQ_SX56erdictX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_41));
      eQdestroyQ_SX52efX43aseX2e0X2eref3e1grm1_0_ref3e1grm1((&strict_0));
      eQdestroyQ_SX56erdictX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_40));
      eQdestroyQ_SX56erdictX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_39));
      eQdestroyQ_SX56erdictX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_38));
      eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&near_0));
      eQdestroyQ_SX56erdictX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_37));
      eQdestroyQ_SX52efX43aseX2e0X2eref3e1grm1_0_ref3e1grm1((&z_0));}}
  ;
  string_0_sysvq0asl X60Qx_42 = ampQ_3_sysvq0asl((string_0_sysvq0asl){
    .bytes_0 = 8227365626727984894ull, .more_0 = (&strlit_0_I8972073376869972731_dif3x74ez)}
  , (string_0_sysvq0asl){
    .bytes_0 = 8389758743951536126ull, .more_0 = (&strlit_0_I17417320391796496590_dif3x74ez)}
  );
  RefFile_0_ref3e1grm1 ints_0 = parseReference_0_ref3e1grm1(X60Qx_42);
  NB8 X60Qx_43;
  {
    NI64 X60Qx_46;
    {
      {
        X60Qx_46 = ints_0.cases_0.len_0;
        returnLabelX60Qh_169: ;}}
    if  ((!(X60Qx_46 == IL64(1)))) {
      {
        goto X60QL_44;}}
    ;
    {
      RefCase_0_ref3e1grm1* X60Qx_47;
      {
        {
          X60Qx_47 = (&(*(&ints_0.cases_0)).data_0[IL64(0)]);
          returnLabelX60Qh_173: ;}}
      NI64* X60Qx_48;
      {
        seq_0_Iotb7mc_alg6wab0a* sX60Qh_174 = (&(*X60Qx_47).expected_0.i_0);
        {
          if  ((!(IL64(0) < (*sX60Qh_174).len_0))) {
            panic_0_sysvq0asl((string_0_sysvq0asl){
              .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
            );}
          ;
          if  ((!(IL64(0) <= IL64(0)))) {
            panic_0_sysvq0asl((string_0_sysvq0asl){
              .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
            );}
          ;
          {
            {
              X60Qx_48 = (&(*(&(*sX60Qh_174))).data_0[IL64(0)]);
              returnLabelX60Qh_181: ;}}
          returnLabelX60Qh_177: ;}}
      if  ((!((*X60Qx_48) == ((NI64)IL64(9223372036854775807))))) {
        {
          goto X60QL_44;}}
      ;}
    RefCase_0_ref3e1grm1* X60Qx_49;
    {
      {
        X60Qx_49 = (&(*(&ints_0.cases_0)).data_0[IL64(0)]);
        returnLabelX60Qh_185: ;}}
    NI64* X60Qx_50;
    {
      seq_0_Iotb7mc_alg6wab0a* sX60Qh_186 = (&(*X60Qx_49).expected_0.i_0);
      {
        if  ((!(IL64(1) < (*sX60Qh_186).len_0))) {
          panic_0_sysvq0asl((string_0_sysvq0asl){
            .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
          );}
        ;
        if  ((!(IL64(0) <= IL64(1)))) {
          panic_0_sysvq0asl((string_0_sysvq0asl){
            .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
          );}
        ;
        {
          {
            X60Qx_50 = (&(*(&(*sX60Qh_186))).data_0[IL64(1)]);
            returnLabelX60Qh_193: ;}}
        returnLabelX60Qh_189: ;}}
    X60Qx_43 = ((*X60Qx_50) == ((NI64)(IL64(-9223372036854775807) - IL64(1))));}
  goto X60QL_45;
  X60QL_44: ;
  X60Qx_43 = NIM_FALSE;
  X60QL_45: ;
  check_0_dif3x74ez(X60Qx_43, (string_0_sysvq0asl){
    .bytes_0 = 7236832841045669118ull, .more_0 = (&strlit_0_I17948479183261878214_dif3x74ez)}
  , (&result_1));
  NI64 X60Qx_51;
  {
    {
      X60Qx_51 = ints_0.cases_0.len_0;
      returnLabelX60Qh_196: ;}}
  if  (X60Qx_51 == IL64(1)) {
    {
      RefCase_0_ref3e1grm1* X60Qx_52;
      {
        {
          X60Qx_52 = (&(*(&ints_0.cases_0)).data_0[IL64(0)]);
          returnLabelX60Qh_200: ;}}
      RefArray_0_ref3e1grm1 offInt_0 = eQdupQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&(*X60Qx_52).expected_0));
      NI64* X60Qx_53;
      {
        seq_0_Iotb7mc_alg6wab0a* sX60Qh_201 = (&offInt_0.i_0);
        {
          if  ((!(IL64(0) < (*sX60Qh_201).len_0))) {
            panic_0_sysvq0asl((string_0_sysvq0asl){
              .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
            );}
          ;
          if  ((!(IL64(0) <= IL64(0)))) {
            panic_0_sysvq0asl((string_0_sysvq0asl){
              .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
            );}
          ;
          {
            {
              X60Qx_53 = (&(*(&(*sX60Qh_201))).data_0[IL64(0)]);
              returnLabelX60Qh_208: ;}}
          returnLabelX60Qh_204: ;}}
      {
        seq_0_Iotb7mc_alg6wab0a* sX60Qh_209 = (&offInt_0.i_0);
        NI64 elemX60Qh_211 = ((NI64)((*X60Qx_53) - ((NI64)IL64(1))));
        {
          if  ((!(IL64(0) < (*sX60Qh_209).len_0))) {
            panic_0_sysvq0asl((string_0_sysvq0asl){
              .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I254376287442003950_bufycwoyy1)}
            );}
          ;
          if  ((!(IL64(0) <= IL64(0)))) {
            panic_0_sysvq0asl((string_0_sysvq0asl){
              .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I5800680306735620323_bufycwoyy1)}
            );}
          ;
          {
            {
              (*sX60Qh_209).data_0[IL64(0)] = elemX60Qh_211;
              returnLabelX60Qh_216: ;}}
          returnLabelX60Qh_212: ;}}
      RefCase_0_ref3e1grm1* X60Qx_54;
      {
        {
          X60Qx_54 = (&(*(&ints_0.cases_0)).data_0[IL64(0)]);
          returnLabelX60Qh_220: ;}}
      Verdict_0_ref3e1grm1 X60Qx_55 = compare_0_ref3e1grm1((&(*X60Qx_54)), (&offInt_0));
      check_0_dif3x74ez((!X60Qx_55.ok_0), (string_0_sysvq0asl){
        .bytes_0 = 7310589492923884030ull, .more_0 = (&strlit_0_I5720497386669244186_dif3x74ez)}
      , (&result_1));
      eQdestroyQ_SX56erdictX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_55));
      eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&offInt_0));}}
  ;
  string_0_sysvq0asl X60Qx_56 = ampQ_3_sysvq0asl((string_0_sysvq0asl){
    .bytes_0 = 8227365626727984894ull, .more_0 = (&strlit_0_I6517222028750710799_dif3x74ez)}
  , (string_0_sysvq0asl){
    .bytes_0 = 7956018998979948542ull, .more_0 = (&strlit_0_I6439818145511090683_dif3x74ez)}
  );
  RefFile_0_ref3e1grm1 uints_0 = parseReference_0_ref3e1grm1(X60Qx_56);
  NB8 X60Qx_57;
  NI64 X60Qx_58;
  {
    {
      X60Qx_58 = uints_0.cases_0.len_0;
      returnLabelX60Qh_223: ;}}
  if  (X60Qx_58 == IL64(1)) {
    {
      RefCase_0_ref3e1grm1* X60Qx_59;
      {
        {
          X60Qx_59 = (&(*(&uints_0.cases_0)).data_0[IL64(0)]);
          returnLabelX60Qh_227: ;}}
      NU64* X60Qx_60;
      {
        seq_0_Ijmiee61_con0ljxz8* sX60Qh_228 = (&(*X60Qx_59).expected_0.u_0);
        {
          if  ((!(IL64(0) < (*sX60Qh_228).len_0))) {
            panic_0_sysvq0asl((string_0_sysvq0asl){
              .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
            );}
          ;
          if  ((!(IL64(0) <= IL64(0)))) {
            panic_0_sysvq0asl((string_0_sysvq0asl){
              .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
            );}
          ;
          {
            {
              X60Qx_60 = (&(*(&(*sX60Qh_228))).data_0[IL64(0)]);
              returnLabelX60Qh_235: ;}}
          returnLabelX60Qh_231: ;}}
      X60Qx_57 = ((*X60Qx_60) == ((NU64)18446744073709551615ull));}}
  else {
    {
      X60Qx_57 = NIM_FALSE;}}
  ;
  check_0_dif3x74ez(X60Qx_57, (string_0_sysvq0asl){
    .bytes_0 = 7236832841045669118ull, .more_0 = (&strlit_0_I3271707850598433880_dif3x74ez)}
  , (&result_1));
  string_0_sysvq0asl X60Qx_61 = ampQ_3_sysvq0asl(text_0, (string_0_sysvq0asl){
    .bytes_0 = 8316304014198535166ull, .more_0 = (&strlit_0_I100531277842708901_dif3x74ez)}
  );
  RefFile_0_ref3e1grm1 X60Qx_62 = parseReference_0_ref3e1grm1(X60Qx_61);
  NI64 X60Qx_63;
  {
    {
      X60Qx_63 = X60Qx_62.problems_0.len_0;
      returnLabelX60Qh_238: ;}}
  check_0_dif3x74ez((X60Qx_63 == IL64(1)), (string_0_sysvq0asl){
    .bytes_0 = 7956574616014447102ull, .more_0 = (&strlit_0_I13474771870470109765_dif3x74ez)}
  , (&result_1));
  string_0_sysvq0asl X60Qx_64 = ampQ_3_sysvq0asl(text_0, (string_0_sysvq0asl){
    .bytes_0 = 8242185888140977150ull, .more_0 = (&strlit_0_I794729506736494210_dif3x74ez)}
  );
  RefFile_0_ref3e1grm1 X60Qx_65 = parseReference_0_ref3e1grm1(X60Qx_64);
  NI64 X60Qx_66;
  {
    {
      X60Qx_66 = X60Qx_65.problems_0.len_0;
      returnLabelX60Qh_241: ;}}
  check_0_dif3x74ez((X60Qx_66 == IL64(1)), (string_0_sysvq0asl){
    .bytes_0 = 7453016970760315390ull, .more_0 = (&strlit_0_I11983222913819542071_dif3x74ez)}
  , (&result_1));
  string_0_sysvq0asl X60Qx_67 = ampQ_3_sysvq0asl((string_0_sysvq0asl){
    .bytes_0 = 8227365626727984894ull, .more_0 = (&strlit_0_I840595608565022378_dif3x74ez)}
  , (string_0_sysvq0asl){
    .bytes_0 = 2338042720270836222ull, .more_0 = (&strlit_0_I2418296587803395204_dif3x74ez)}
  );
  RefFile_0_ref3e1grm1 fit_0 = parseReference_0_ref3e1grm1(X60Qx_67);
  NB8 X60Qx_68;
  {
    NI64 X60Qx_71;
    {
      {
        X60Qx_71 = fit_0.problems_0.len_0;
        returnLabelX60Qh_244: ;}}
    if  ((!(X60Qx_71 == IL64(0)))) {
      {
        goto X60QL_69;}}
    ;
    {
      NI64 X60Qx_72;
      {
        {
          X60Qx_72 = fit_0.cases_0.len_0;
          returnLabelX60Qh_247: ;}}
      if  ((!(X60Qx_72 == IL64(1)))) {
        {
          goto X60QL_69;}}
      ;}
    NB8 X60Qx_73 = eqQ_21_sysvq0asl(fit_0.scikitLearn_0, (string_0_sysvq0asl){
      .bytes_0 = 12289ull, .more_0 = NIM_NIL}
    );
    X60Qx_68 = X60Qx_73;}
  goto X60QL_70;
  X60QL_69: ;
  X60Qx_68 = NIM_FALSE;
  X60QL_70: ;
  check_0_dif3x74ez(X60Qx_68, (string_0_sysvq0asl){
    .bytes_0 = 2334398843973558782ull, .more_0 = (&strlit_0_I5616163207364777107_dif3x74ez)}
  , (&result_1));
  NI64 X60Qx_74;
  {
    {
      X60Qx_74 = fit_0.cases_0.len_0;
      returnLabelX60Qh_250: ;}}
  if  (X60Qx_74 == IL64(1)) {
    {
      RefCase_0_ref3e1grm1* X60Qx_75;
      {
        {
          X60Qx_75 = (&(*(&fit_0.cases_0)).data_0[IL64(0)]);
          returnLabelX60Qh_254: ;}}
      RefArray_0_ref3e1grm1 coef_0 = answer_0_ref3e1grm1((&(*X60Qx_75)), (string_0_sysvq0asl){
        .bytes_0 = 439788462852ull, .more_0 = NIM_NIL}
      );
      NB8 X60Qx_76;
      NF64* X60Qx_77;
      {
        seq_0_Izimvvd1_ans73xenm* sX60Qh_255 = (&coef_0.f_0);
        {
          if  ((!(IL64(0) < (*sX60Qh_255).len_0))) {
            panic_0_sysvq0asl((string_0_sysvq0asl){
              .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
            );}
          ;
          if  ((!(IL64(0) <= IL64(0)))) {
            panic_0_sysvq0asl((string_0_sysvq0asl){
              .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
            );}
          ;
          {
            {
              X60Qx_77 = (&(*(&(*sX60Qh_255))).data_0[IL64(0)]);
              returnLabelX60Qh_262: ;}}
          returnLabelX60Qh_258: ;}}
      if  ((*X60Qx_77) == 2.0) {
        {
          RefCase_0_ref3e1grm1* X60Qx_78;
          {
            {
              X60Qx_78 = (&(*(&fit_0.cases_0)).data_0[IL64(0)]);
              returnLabelX60Qh_266: ;}}
          RefArray_0_ref3e1grm1 X60Qx_79 = answer_0_ref3e1grm1((&(*X60Qx_78)), (string_0_sysvq0asl){
            .bytes_0 = 126926575661829ull, .more_0 = NIM_NIL}
          );
          NI64* X60Qx_80;
          {
            seq_0_Iotb7mc_alg6wab0a* sX60Qh_267 = (&X60Qx_79.i_0);
            {
              if  ((!(IL64(0) < (*sX60Qh_267).len_0))) {
                panic_0_sysvq0asl((string_0_sysvq0asl){
                  .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
                );}
              ;
              if  ((!(IL64(0) <= IL64(0)))) {
                panic_0_sysvq0asl((string_0_sysvq0asl){
                  .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
                );}
              ;
              {
                {
                  X60Qx_80 = (&(*(&(*sX60Qh_267))).data_0[IL64(0)]);
                  returnLabelX60Qh_274: ;}}
              returnLabelX60Qh_270: ;}}
          X60Qx_76 = ((*X60Qx_80) == ((NI64)IL64(7)));
          eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_79));}}
      else {
        {
          X60Qx_76 = NIM_FALSE;}}
      ;
      check_0_dif3x74ez(X60Qx_76, (string_0_sysvq0asl){
        .bytes_0 = 8607344676270137854ull, .more_0 = (&strlit_0_I10471308100493071706_dif3x74ez)}
      , (&result_1));
      NB8 X60Qx_81;
      RefCase_0_ref3e1grm1* X60Qx_82;
      {
        {
          X60Qx_82 = (&(*(&fit_0.cases_0)).data_0[IL64(0)]);
          returnLabelX60Qh_278: ;}}
      string_0_sysvq0asl X60Qx_83 = answerText_0_ref3e1grm1((&(*X60Qx_82)), (string_0_sysvq0asl){
        .bytes_0 = 482906239748ull, .more_0 = NIM_NIL}
      );
      NB8 X60Qx_84 = eqQ_21_sysvq0asl(X60Qx_83, (string_0_sysvq0asl){
        .bytes_0 = 111533580120837ull, .more_0 = NIM_NIL}
      );
      if  (X60Qx_84) {
        {
          RefCase_0_ref3e1grm1* X60Qx_85;
          {
            {
              X60Qx_85 = (&(*(&fit_0.cases_0)).data_0[IL64(0)]);
              returnLabelX60Qh_282: ;}}
          string_0_sysvq0asl X60Qx_86 = answerText_0_ref3e1grm1((&(*X60Qx_85)), (string_0_sysvq0asl){
            .bytes_0 = 439788462852ull, .more_0 = NIM_NIL}
          );
          NB8 X60Qx_87 = eqQ_21_sysvq0asl(X60Qx_86, (string_0_sysvq0asl){
            .bytes_0 = 0ull, .more_0 = NIM_NIL}
          );
          X60Qx_81 = X60Qx_87;
          nimStrDestroy(X60Qx_86);}}
      else {
        {
          X60Qx_81 = NIM_FALSE;}}
      ;
      check_0_dif3x74ez(X60Qx_81, (string_0_sysvq0asl){
        .bytes_0 = 8607344676270137854ull, .more_0 = (&strlit_0_I8766347228660123340_dif3x74ez)}
      , (&result_1));
      RefCase_0_ref3e1grm1* X60Qx_88;
      {
        {
          X60Qx_88 = (&(*(&fit_0.cases_0)).data_0[IL64(0)]);
          returnLabelX60Qh_286: ;}}
      RefArray_0_ref3e1grm1 X60Qx_89 = answer_0_ref3e1grm1((&(*X60Qx_88)), (string_0_sysvq0asl){
        .bytes_0 = 500152886020ull, .more_0 = NIM_NIL}
      );
      NB8 X60Qx_90 = eqQ_21_sysvq0asl(X60Qx_89.dtype_0, (string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );
      check_0_dif3x74ez(X60Qx_90, (string_0_sysvq0asl){
        .bytes_0 = 8607344676270137854ull, .more_0 = (&strlit_0_I6619399856793143557_dif3x74ez)}
      , (&result_1));
      RefArray_0_ref3e1grm1 other_0 = eQdupQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&coef_0));
      NF64 X60Qx_91 = apart_0_ref3e1grm1((&other_0), (&coef_0));
      check_0_dif3x74ez((X60Qx_91 == 0.0), (string_0_sysvq0asl){
        .bytes_0 = 8607344676270137854ull, .more_0 = (&strlit_0_I3091683910789367289_dif3x74ez)}
      , (&result_1));
      {
        seq_0_Izimvvd1_ans73xenm* sX60Qh_287 = (&other_0.f_0);
        {
          if  ((!(IL64(1) < (*sX60Qh_287).len_0))) {
            panic_0_sysvq0asl((string_0_sysvq0asl){
              .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I254376287442003950_bufycwoyy1)}
            );}
          ;
          if  ((!(IL64(0) <= IL64(1)))) {
            panic_0_sysvq0asl((string_0_sysvq0asl){
              .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I5800680306735620323_bufycwoyy1)}
            );}
          ;
          {
            {
              (*sX60Qh_287).data_0[IL64(1)] = 1.5;
              returnLabelX60Qh_294: ;}}
          returnLabelX60Qh_290: ;}}
      NF64 X60Qx_92 = apart_0_ref3e1grm1((&other_0), (&coef_0));
      check_0_dif3x74ez((X60Qx_92 == 0.25), (string_0_sysvq0asl){
        .bytes_0 = 2334672622452761086ull, .more_0 = (&strlit_0_I3115289517983094709_dif3x74ez)}
      , (&result_1));
      NF64 X60Qx_93 = notANumber_0_ref3e1grm1();
      {
        seq_0_Izimvvd1_ans73xenm* sX60Qh_295 = (&other_0.f_0);
        {
          if  ((!(IL64(1) < (*sX60Qh_295).len_0))) {
            panic_0_sysvq0asl((string_0_sysvq0asl){
              .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I254376287442003950_bufycwoyy1)}
            );}
          ;
          if  ((!(IL64(0) <= IL64(1)))) {
            panic_0_sysvq0asl((string_0_sysvq0asl){
              .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I5800680306735620323_bufycwoyy1)}
            );}
          ;
          {
            {
              (*sX60Qh_295).data_0[IL64(1)] = X60Qx_93;
              returnLabelX60Qh_302: ;}}
          returnLabelX60Qh_298: ;}}
      NF64 X60Qx_94 = apart_0_ref3e1grm1((&other_0), (&coef_0));
      check_0_dif3x74ez((X60Qx_94 == 1e+300), (string_0_sysvq0asl){
        .bytes_0 = 7575140753066713598ull, .more_0 = (&strlit_0_I15388440576086280917_dif3x74ez)}
      , (&result_1));
      eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&other_0));
      other_0 = eQdupQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&coef_0));
      seq_0_Iotb7mc_alg6wab0a X60Qx_95 = atQ_0_Igs0bam1_ans73xenm((X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
        .a = {
          IL64(1), IL64(2)}}
      );
      seq_0_Iotb7mc_alg6wab0a* X60Qlhs_3 = (&other_0.shape_0);
      eQdestroy_1_Iez2nr5_alg6wab0a((*X60Qlhs_3));
      (*X60Qlhs_3) = X60Qx_95;
      NF64 X60Qx_96 = apart_0_ref3e1grm1((&other_0), (&coef_0));
      check_0_dif3x74ez((X60Qx_96 == 1e+300), (string_0_sysvq0asl){
        .bytes_0 = 8243109542266561022ull, .more_0 = (&strlit_0_I3972537618330298430_dif3x74ez)}
      , (&result_1));
      eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&other_0));
      eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_89));
      nimStrDestroy(X60Qx_83);
      eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&coef_0));}}
  ;
  RefFile_0_ref3e1grm1 X60Qx_97 = parseReference_0_ref3e1grm1((string_0_sysvq0asl){
    .bytes_0 = 8028075781168391934ull, .more_0 = (&strlit_0_I15945901444781204825_dif3x74ez)}
  );
  NI64 X60Qx_98;
  {
    {
      X60Qx_98 = X60Qx_97.problems_0.len_0;
      returnLabelX60Qh_305: ;}}
  check_0_dif3x74ez((X60Qx_98 == IL64(1)), (string_0_sysvq0asl){
    .bytes_0 = 2334398843973558782ull, .more_0 = (&strlit_0_I15211246618494785308_dif3x74ez)}
  , (&result_1));
  RefFile_0_ref3e1grm1 X60Qx_99 = parseReference_0_ref3e1grm1((string_0_sysvq0asl){
    .bytes_0 = 8028075781168391934ull, .more_0 = (&strlit_0_I14054383327272458305_dif3x74ez)}
  );
  NI64 X60Qx_100;
  {
    {
      X60Qx_100 = X60Qx_99.problems_0.len_0;
      returnLabelX60Qh_308: ;}}
  check_0_dif3x74ez((X60Qx_100 == IL64(1)), (string_0_sysvq0asl){
    .bytes_0 = 2334398843973558782ull, .more_0 = (&strlit_0_I16934002936164210240_dif3x74ez)}
  , (&result_1));
  NF64 X60Qx_101 = float64FromHex_0_ref3e1grm1((string_0_sysvq0asl){
    .bytes_0 = 7378697629467030526ull, .more_0 = (&strlit_0_I12509665269549024007_dif3x74ez)}
  , (&ok_0));
  NF64 X60Qx_102 = ulpDistance_0_ref3e1grm1(1.0, X60Qx_101, NIM_FALSE);
  check_0_dif3x74ez((X60Qx_102 == 1.0), (string_0_sysvq0asl){
    .bytes_0 = 8028904525021082878ull, .more_0 = (&strlit_0_I4191123624553992345_dif3x74ez)}
  , (&result_1));
  NF64 X60Qx_103 = float64FromHex_0_ref3e1grm1((string_0_sysvq0asl){
    .bytes_0 = 3472328296244457726ull, .more_0 = (&strlit_0_I13106104258831554220_dif3x74ez)}
  , (&ok_0));
  NF64 X60Qx_104 = float64FromHex_0_ref3e1grm1((string_0_sysvq0asl){
    .bytes_0 = 7378697628574298366ull, .more_0 = (&strlit_0_I13435178955445131299_dif3x74ez)}
  , (&ok_0));
  NF64 X60Qx_105 = ulpDistance_0_ref3e1grm1(X60Qx_103, X60Qx_104, NIM_FALSE);
  check_0_dif3x74ez((X60Qx_105 == 1.0), (string_0_sysvq0asl){
    .bytes_0 = 8241987679460816126ull, .more_0 = (&strlit_0_I3003770697854786026_dif3x74ez)}
  , (&result_1));
  NF64 X60Qx_106 = float64FromHex_0_ref3e1grm1((string_0_sysvq0asl){
    .bytes_0 = 3472328296227680510ull, .more_0 = (&strlit_0_I14020221290697523890_dif3x74ez)}
  , (&ok_0));
  NF64 X60Qx_107 = float64FromHex_0_ref3e1grm1((string_0_sysvq0asl){
    .bytes_0 = 3472328296227682558ull, .more_0 = (&strlit_0_I16741056397225768122_dif3x74ez)}
  , (&ok_0));
  NF64 X60Qx_108 = ulpDistance_0_ref3e1grm1(X60Qx_106, X60Qx_107, NIM_FALSE);
  check_0_dif3x74ez((X60Qx_108 == 2.0), (string_0_sysvq0asl){
    .bytes_0 = 7020393977117963518ull, .more_0 = (&strlit_0_I18391303520741131182_dif3x74ez)}
  , (&result_1));
  NB8 X60Qx_109;
  NF64 X60Qx_110 = ulpDistance_0_ref3e1grm1(1.0, 2.0, NIM_FALSE);
  if  (1000000000000000.0 <= X60Qx_110) {
    {
      NF64 X60Qx_111 = ulpDistance_0_ref3e1grm1(1.0, 4.0, NIM_FALSE);
      X60Qx_109 = (X60Qx_111 == 1e+300);}}
  else {
    {
      X60Qx_109 = NIM_FALSE;}}
  ;
  check_0_dif3x74ez(X60Qx_109, (string_0_sysvq0asl){
    .bytes_0 = 2338328219614275326ull, .more_0 = (&strlit_0_I775226176873968679_dif3x74ez)}
  , (&result_1));
  NF64 X60Qx_112 = float32FromHex_0_ref3e1grm1((string_0_sysvq0asl){
    .bytes_0 = 3472328296365437950ull, .more_0 = (&strlit_0_I3491958829794004292_dif3x74ez)}
  , (&ok_0));
  NF64 X60Qx_113 = float32FromHex_0_ref3e1grm1((string_0_sysvq0asl){
    .bytes_0 = 3472328296365437950ull, .more_0 = (&strlit_0_I3491959929305632503_dif3x74ez)}
  , (&ok_0));
  NF64 X60Qx_114 = ulpDistance_0_ref3e1grm1(X60Qx_112, X60Qx_113, NIM_TRUE);
  check_0_dif3x74ez((X60Qx_114 == 1.0), (string_0_sysvq0asl){
    .bytes_0 = 3617362887538665214ull, .more_0 = (&strlit_0_I11568743523115801353_dif3x74ez)}
  , (&result_1));
  NI64 floats_0 = IL64(0);
  seq_0_Ilvi9zw_con0ljxz8 X60Qx_115 = referenceValues_0_ind32misp();
  openArray_0_Ihfaw761_con0ljxz8 X60Qx_116;
  {
    {
      X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5* X60QxX60Qh_311;
      {
        {
          X60QxX60Qh_311 = (*(&X60Qx_115)).data_0;
          returnLabelX60Qh_315: ;}}
      X60Qx_116 = (openArray_0_Ihfaw761_con0ljxz8){
        .a_0 = X60QxX60Qh_311, .len_0 = (*(&X60Qx_115)).len_0}
      ;
      returnLabelX60Qh_312: ;}}
  {
    NI64 X60Qii_3 = IL64(0);
    NI64 X60Qii_4;
    {
      {
        X60Qii_4 = X60Qx_116.len_0;
        returnLabelX60Qh_318: ;}}
    if  (X60Qii_3 < X60Qii_4) {
      while  (NIM_TRUE) {
        {
          X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5* X60Qii_5;
          {
            {
              X60Qii_5 = (&X60Qx_116.a_0[X60Qii_3]);
              returnLabelX60Qh_322: ;}}
          {
            RefFile_0_ref3e1grm1 X60Qii_7 = parseReference_0_ref3e1grm1((*X60Qii_5).fld_1);
            openArray_0_Is78vjs1_con0ljxz8 X60Qii_8;
            {
              seq_0_Ikibori_con0ljxz8* sX60Qh_323 = (&X60Qii_7.cases_0);
              {
                RefCase_0_ref3e1grm1* X60QxX60Qh_325;
                {
                  {
                    X60QxX60Qh_325 = (*sX60Qh_323).data_0;
                    returnLabelX60Qh_329: ;}}
                X60Qii_8 = (openArray_0_Is78vjs1_con0ljxz8){
                  .a_0 = X60QxX60Qh_325, .len_0 = (*sX60Qh_323).len_0}
                ;
                returnLabelX60Qh_326: ;}}
            {
              NI64 X60Qii_24 = IL64(0);
              NI64 X60Qii_25;
              {
                {
                  X60Qii_25 = X60Qii_8.len_0;
                  returnLabelX60Qh_332: ;}}
              if  (X60Qii_24 < X60Qii_25) {
                while  (NIM_TRUE) {
                  {
                    RefCase_0_ref3e1grm1* X60Qii_26;
                    {
                      {
                        X60Qii_26 = (&X60Qii_8.a_0[X60Qii_24]);
                        returnLabelX60Qh_336: ;}}
                    {
                      NB8 X60Qii_28 = isFloatDtype_0_ref3e1grm1((*X60Qii_26).expected_0.dtype_0);
                      if  (X60Qii_28) {
                        {
                          NB8 X60Qii_29 = isSingle_0_ref3e1grm1((*X60Qii_26).expected_0.dtype_0);
                          openArray_0_I8jqt5c1_ask5c81m5 X60Qii_30;
                          {
                            seq_0_Izimvvd1_ans73xenm* sX60Qh_337 = (&(*X60Qii_26).expected_0.f_0);
                            {
                              NF64* X60QxX60Qh_339;
                              {
                                {
                                  X60QxX60Qh_339 = (*sX60Qh_337).data_0;
                                  returnLabelX60Qh_343: ;}}
                              X60Qii_30 = (openArray_0_I8jqt5c1_ask5c81m5){
                                .a_0 = X60QxX60Qh_339, .len_0 = (*sX60Qh_337).len_0}
                              ;
                              returnLabelX60Qh_340: ;}}
                          {
                            NI64 X60Qii_41 = IL64(0);
                            NI64 X60Qii_42;
                            {
                              {
                                X60Qii_42 = X60Qii_30.len_0;
                                returnLabelX60Qh_346: ;}}
                            if  (X60Qii_41 < X60Qii_42) {
                              while  (NIM_TRUE) {
                                {
                                  NF64* X60Qii_43;
                                  {
                                    {
                                      X60Qii_43 = (&X60Qii_30.a_0[X60Qii_41]);
                                      returnLabelX60Qh_350: ;}}
                                  {
                                    string_0_sysvq0asl X60Qii_45 = hexOfFloat_0_ref3e1grm1((*X60Qii_43), X60Qii_29);
                                    NF64 X60Qii_46;
                                    if  (X60Qii_29) {
                                      {
                                        NF64 X60Qii_47 = float32FromHex_0_ref3e1grm1(X60Qii_45, (&ok_0));
                                        X60Qii_46 = X60Qii_47;}}
                                    else {
                                      {
                                        NF64 X60Qii_48 = float64FromHex_0_ref3e1grm1(X60Qii_45, (&ok_0));
                                        X60Qii_46 = X60Qii_48;}}
                                    ;
                                    NF64 X60Qii_49 = X60Qii_46;
                                    floats_0 = ((NI64)(floats_0 + IL64(1)));
                                    NB8 X60Qii_50 = sameBits_0_ref3e1grm1(X60Qii_49, (*X60Qii_43));
                                    if  ((!X60Qii_50)) {
                                      {
                                        NI64 X60Qii_51 = len_4_sysvq0asl(X60Qii_45);
                                        string_0_sysvq0asl X60Qii_52 = newStringOfCap_0_sysvq0asl(((NI64)(X60Qii_51 + IL64(32))));
                                        add_2_sysvq0asl((&X60Qii_52), (string_0_sysvq0asl){
                                          .bytes_0 = 8028904525021082878ull, .more_0 = (&strlit_0_I9293999194716345618_dif3x74ez)}
                                        );
                                        add_2_sysvq0asl((&X60Qii_52), X60Qii_45);
                                        add_2_sysvq0asl((&X60Qii_52), (string_0_sysvq0asl){
                                          .bytes_0 = 8532481202998943998ull, .more_0 = (&strlit_0_I4192680392787447634_dif3x74ez)}
                                        );
                                        {
                                          {
                                            {
                                              write_0_syn1lfpjv(stdout_0_syn1lfpjv, (string_0_sysvq0asl){
                                                .bytes_0 = 8295721014253471230ull, .more_0 = (&strlit_0_I16523654092367841857_dif3x74ez)}
                                              );
                                              write_0_syn1lfpjv(stdout_0_syn1lfpjv, X60Qii_52);
                                              write_7_syn1lfpjv(stdout_0_syn1lfpjv, (NC8)'\012');
                                              (*(&result_1)) = ((NI64)((*(&result_1)) + IL64(1)));}
                                            returnLabelX60Qh_354: ;}}
                                        nimStrDestroy(X60Qii_52);}}
                                    ;
                                    nimStrDestroy(X60Qii_45);}
                                  X60Qii_41 = ((NI64)(X60Qii_41 + IL64(1)));}
                                {
                                  {
                                    X60Qii_42 = X60Qii_30.len_0;
                                    returnLabelX60Qh_357: ;}}
                                if (!(X60Qii_41 < X60Qii_42)) break;}}
                            ;
                            X60Qii_44: ;}
                          X60Qii_40: ;}}
                      ;}
                    X60Qii_24 = ((NI64)(X60Qii_24 + IL64(1)));}
                  {
                    {
                      X60Qii_25 = X60Qii_8.len_0;
                      returnLabelX60Qh_360: ;}}
                  if (!(X60Qii_24 < X60Qii_25)) break;}}
              ;
              X60Qii_27: ;}
            X60Qii_23: ;
            eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_7));}
          X60Qii_3 = ((NI64)(X60Qii_3 + IL64(1)));}
        {
          {
            X60Qii_4 = X60Qx_116.len_0;
            returnLabelX60Qh_363: ;}}
        if (!(X60Qii_3 < X60Qii_4)) break;}}
    ;
    X60Qii_6: ;}
  XC2QXB4Qlx_5: ;
  check_0_dif3x74ez((IL64(1000) < floats_0), (string_0_sysvq0asl){
    .bytes_0 = 7811887317977167102ull, .more_0 = (&strlit_0_I11856812929865396631_dif3x74ez)}
  , (&result_1));
  eQdestroy_1_Iufzhtc1_con0ljxz8(X60Qx_115);
  eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_99));
  eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_97));
  eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&fit_0));
  nimStrDestroy(X60Qx_67);
  eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_65));
  nimStrDestroy(X60Qx_64);
  eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_62));
  nimStrDestroy(X60Qx_61);
  eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&uints_0));
  nimStrDestroy(X60Qx_56);
  eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&ints_0));
  nimStrDestroy(X60Qx_42);
  eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&pair_0));
  nimStrDestroy(X60Qdc_2);
  eQdestroyQ_SX56erdictX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_21));
  eQdestroyQ_SX52efX43aseX2e0X2eref3e1grm1_0_ref3e1grm1((&loose_0));
  eQdestroyQ_SX56erdictX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_20));
  eQdestroyQ_SX56erdictX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_18));
  eQdestroyQ_SX56erdictX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_17));
  {
    {
      if  ((!(X60Qx_16.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_365 = IL64(0);
          XC2QXB4QlxX60Qh_366: ;
          NB8 fencedX60Qh_367;
          {
            {
              fencedX60Qh_367 = NIM_FALSE;
              returnLabelX60Qh_370: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)X60Qx_16.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_367);}}
      ;
      returnLabelX60Qh_368: ;}}
  eQdestroyQ_SX52efX43aseX2e0X2eref3e1grm1_0_ref3e1grm1((&transform_0));
  eQdestroyQ_SX56erdictX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_15));
  {
    {
      if  ((!(X60Qx_14.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_372 = IL64(0);
          XC2QXB4QlxX60Qh_373: ;
          NB8 fencedX60Qh_374;
          {
            {
              fencedX60Qh_374 = NIM_FALSE;
              returnLabelX60Qh_377: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)X60Qx_14.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_374);}}
      ;
      returnLabelX60Qh_375: ;}}
  eQdestroyQ_SX56erdictX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_13));
  eQdestroyQ_SX56erdictX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_12));
  eQdestroyQ_SX56erdictX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_10));
  eQdestroyQ_SX52efX43aseX2e0X2eref3e1grm1_0_ref3e1grm1((&nans_0));
  eQdestroyQ_SX56erdictX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_8));
  eQdestroyQ_SX56erdictX2e0X2eref3e1grm1_0_ref3e1grm1((&v_0));
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&off_0));
  eQdestroyQ_SX56erdictX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_6));
  eQdestroyQ_SX52efX43aseX2e0X2eref3e1grm1_0_ref3e1grm1((&c_0));
  eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
  nimStrDestroy(text_0);
  nimStrDestroy(X60Qdc_1);
  return result_1;}
static inline void eQwasMoved_1_Ia0kll01_alg6wab0a(seq_0_Iotb7mc_alg6wab0a* s_8){
  (*s_8).len_0 = IL64(0);
  (*s_8).data_0 = NIM_NIL;}
static inline void eQwasMoved_1_Iu8y1ro1_ans73xenm(seq_0_Izimvvd1_ans73xenm* s_41){
  (*s_41).len_0 = IL64(0);
  (*s_41).data_0 = NIM_NIL;}
static inline void seqFenceExit_0_sysvq0asl(NB8 fenced_0){
  }
