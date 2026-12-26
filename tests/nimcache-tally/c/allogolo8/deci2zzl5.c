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
typedef struct RefArg_0_ref3e1grm1 RefArg_0_ref3e1grm1;
typedef struct Trial_0_deci2zzl5 Trial_0_deci2zzl5;
typedef struct string_0_sysvq0asl string_0_sysvq0asl;
typedef struct RefCase_0_ref3e1grm1 RefCase_0_ref3e1grm1;
typedef struct string_0_sysvq0asl{
  NU64 bytes_0;
  LongString_0_sysvq0asl* more_0;}
string_0_sysvq0asl;
typedef struct seq_0_I0tuylb_ans73xenm{
  NI64 len_0;
  RefArg_0_ref3e1grm1* data_0;}
seq_0_I0tuylb_ans73xenm;
typedef struct seq_0_Iotb7mc_alg6wab0a{
  NI64 len_0;
  NI64* data_0;}
seq_0_Iotb7mc_alg6wab0a;
typedef struct seq_0_Izimvvd1_ans73xenm{
  NI64 len_0;
  NF64* data_0;}
seq_0_Izimvvd1_ans73xenm;
typedef struct seq_0_Ijmiee61_con0ljxz8{
  NI64 len_0;
  NU64* data_0;}
seq_0_Ijmiee61_con0ljxz8;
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
typedef struct Trial_0_deci2zzl5{
  string_0_sysvq0asl what_0;
  RefCase_0_ref3e1grm1 c_0;
  seq_0_I0tuylb_ans73xenm got_0;
  string_0_sysvq0asl complaint_0;}
Trial_0_deci2zzl5;
typedef struct seq_0_I2itfz61_deci2zzl5{
  NI64 len_0;
  Trial_0_deci2zzl5* data_0;}
seq_0_I2itfz61_deci2zzl5;
typedef struct openArray_0_Ig73pnk_alg6wab0a{
  string_0_sysvq0asl* a_0;
  NI64 len_0;}
openArray_0_Ig73pnk_alg6wab0a;
typedef struct openArray_0_Is78vjs1_con0ljxz8{
  RefCase_0_ref3e1grm1* a_0;
  NI64 len_0;}
openArray_0_Is78vjs1_con0ljxz8;
typedef struct seq_0_Ixdx2fh1_alg6wab0a{
  NI64 len_0;
  string_0_sysvq0asl* data_0;}
seq_0_Ixdx2fh1_alg6wab0a;
typedef struct seq_0_Ikibori_con0ljxz8{
  NI64 len_0;
  RefCase_0_ref3e1grm1* data_0;}
seq_0_Ikibori_con0ljxz8;
typedef struct X60Qt_0_IAarrayAiS64ZS2_ans73xenm{
  NI64 a[IL64(2)];}
X60Qt_0_IAarrayAiS64ZS2_ans73xenm;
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
typedef struct X60Qt_0_IAarraySX52efX41rgX2e0X2eref3e1grm1S2_deci2zzl5{
  RefArg_0_ref3e1grm1 a[IL64(2)];}
X60Qt_0_IAarraySX52efX41rgX2e0X2eref3e1grm1S2_deci2zzl5;
typedef struct X60Qt_0_IAarraySX52efX41rgX2e0X2eref3e1grm1S3_deci2zzl5{
  RefArg_0_ref3e1grm1 a[IL64(3)];}
X60Qt_0_IAarraySX52efX41rgX2e0X2eref3e1grm1S3_deci2zzl5;
typedef struct X60Qt_0_IAarrayAiS64ZS1_ans73xenm{
  NI64 a[IL64(1)];}
X60Qt_0_IAarrayAiS64ZS1_ans73xenm;
typedef struct X60Qt_0_IAarrayAfS64ZS3_ask8eew22{
  NF64 a[IL64(3)];}
X60Qt_0_IAarrayAfS64ZS3_ask8eew22;
typedef struct X60Qt_0_IAarrayAfS64ZS9_deci2zzl5{
  NF64 a[IL64(9)];}
X60Qt_0_IAarrayAfS64ZS9_deci2zzl5;
typedef struct X60Qt_0_IAarraySX52efX41rgX2e0X2eref3e1grm1S1_deci2zzl5{
  RefArg_0_ref3e1grm1 a[IL64(1)];}
X60Qt_0_IAarraySX52efX41rgX2e0X2eref3e1grm1S1_deci2zzl5;
typedef struct X60Qt_0_IAarrayAfS64ZS4_deci2zzl5{
  NF64 a[IL64(4)];}
X60Qt_0_IAarrayAfS64ZS4_deci2zzl5;
typedef struct X60Qt_0_IAarrayAfS64ZS1_ask8eew22{
  NF64 a[IL64(1)];}
X60Qt_0_IAarrayAfS64ZS1_ask8eew22;
typedef struct LongString_0_sysvq0asl{
  NI64 fullLen_0;
  NI64 rc_0;
  NI64 capImpl_0;
  NC8 data_0[];}
LongString_0_sysvq0asl;
typedef struct RefFile_0_ref3e1grm1{
  string_0_sysvq0asl numpy_0;
  string_0_sysvq0asl scipy_0;
  string_0_sysvq0asl scikitLearn_0;
  string_0_sysvq0asl function_0;
  seq_0_Ikibori_con0ljxz8 cases_0;
  seq_0_Ixdx2fh1_alg6wab0a problems_0;}
RefFile_0_ref3e1grm1;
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
typedef N_NIMCALL_PTR(void,  X60Qt_0_IAiS64ZSEAnimcallZAfalseZAR17_sysvq0asl)(NI64);
static inline seq_0_I0tuylb_ans73xenm newSeqUninit_0_Imja46cX60Qbody_0_deci2zzl5(NI64 sizeX60Qb_5);
static inline seq_0_Iotb7mc_alg6wab0a newSeqUninit_0_I7whkjh1X60Qbody_0_deci2zzl5(NI64 sizeX60Qb_7);
static inline seq_0_Izimvvd1_ans73xenm newSeqUninit_0_I02czk9X60Qbody_0_deci2zzl5(NI64 sizeX60Qb_9);
static inline seq_0_Ijmiee61_con0ljxz8 newSeqUninit_0_Igtmzv6X60Qbody_0_deci2zzl5(NI64 sizeX60Qb_11);
seq_0_I0tuylb_ans73xenm atQ_0_Iplgkpa1_deci2zzl5(X60Qt_0_IAarraySX52efX41rgX2e0X2eref3e1grm1S2_deci2zzl5 a_26);
static inline void add_0_Iynujss1_deci2zzl5(seq_0_I2itfz61_deci2zzl5* s_23, Trial_0_deci2zzl5 elem_5);
seq_0_I0tuylb_ans73xenm atQ_0_Iefitiq_deci2zzl5(X60Qt_0_IAarraySX52efX41rgX2e0X2eref3e1grm1S3_deci2zzl5 a_27);
seq_0_Izimvvd1_ans73xenm atQ_0_Itn8o861_deci2zzl5(X60Qt_0_IAarrayAfS64ZS9_deci2zzl5 a_31);
seq_0_I0tuylb_ans73xenm atQ_0_Iw2yr7t_deci2zzl5(X60Qt_0_IAarraySX52efX41rgX2e0X2eref3e1grm1S1_deci2zzl5 a_32);
seq_0_Izimvvd1_ans73xenm atQ_0_I4v3lrz_deci2zzl5(X60Qt_0_IAarrayAfS64ZS4_deci2zzl5 a_33);
static inline string_0_sysvq0asl* getQ_11_IggvztrX60Qbody_0_deci2zzl5(openArray_0_Ig73pnk_alg6wab0a xX60Qb_7, NI64 idxX60Qb_2);
static inline RefCase_0_ref3e1grm1* getQ_11_Iq4ir5q1X60Qbody_0_deci2zzl5(openArray_0_Is78vjs1_con0ljxz8 xX60Qb_8, NI64 idxX60Qb_3);
void eQdestroyQ_AarraySX52efX41rgX2e0X2eref3e1grm1S2_0_deci2zzl5(X60Qt_0_IAarraySX52efX41rgX2e0X2eref3e1grm1S2_deci2zzl5* dest_0);
void eQdestroyQ_AarraySX52efX41rgX2e0X2eref3e1grm1S3_0_deci2zzl5(X60Qt_0_IAarraySX52efX41rgX2e0X2eref3e1grm1S3_deci2zzl5* dest_0);
void eQdestroyQ_AarraySX52efX41rgX2e0X2eref3e1grm1S1_0_deci2zzl5(X60Qt_0_IAarraySX52efX41rgX2e0X2eref3e1grm1S1_deci2zzl5* dest_0);
extern void eQwasmovedQ_SX52efX43aseX2e0X2eref3e1grm1_0_ref3e1grm1(RefCase_0_ref3e1grm1* dest_0);
extern seq_0_Ixdx2fh1_alg6wab0a decompositionCases_0_dectcgkg81(void);
static inline openArray_0_Ig73pnk_alg6wab0a toOpenArray_1_I6b60gk1_con0ljxz8(seq_0_Ixdx2fh1_alg6wab0a* s_84);
static inline NI64 len_6_Igv2wyu1_con0ljxz8(openArray_0_Ig73pnk_alg6wab0a a_73);
extern RefFile_0_ref3e1grm1 parseReference_0_ref3e1grm1(string_0_sysvq0asl text_0);
extern NB8 eqQ_21_sysvq0asl(string_0_sysvq0asl a_68, string_0_sysvq0asl b_18);
static inline openArray_0_Is78vjs1_con0ljxz8 toOpenArray_1_I95j6tz_con0ljxz8(seq_0_Ikibori_con0ljxz8* s_87);
static inline NI64 len_6_Ijtdt35_con0ljxz8(openArray_0_Is78vjs1_con0ljxz8 a_74);
extern void eQdestroyQ_SX52efX43aseX2e0X2eref3e1grm1_0_ref3e1grm1(RefCase_0_ref3e1grm1* dest_0);
extern RefCase_0_ref3e1grm1 eQdupQ_SX52efX43aseX2e0X2eref3e1grm1_0_ref3e1grm1(RefCase_0_ref3e1grm1* src_0);
extern void eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1(RefFile_0_ref3e1grm1* dest_0);
extern NI64 len_4_sysvq0asl(string_0_sysvq0asl s_38);
extern string_0_sysvq0asl newStringOfCap_0_sysvq0asl(NI64 len_8);
extern void add_2_sysvq0asl(string_0_sysvq0asl* s_61, string_0_sysvq0asl part_0);
extern void write_0_syn1lfpjv(X60Qt_0_IArefSX46ileX4fbjX2e0X2esyn1lfpjv_fil5gtkhy* f_6, string_0_sysvq0asl s_0);
extern X60Qt_0_IArefSX46ileX4fbjX2e0X2esyn1lfpjv_fil5gtkhy* stdout_0_syn1lfpjv;
extern void write_7_syn1lfpjv(X60Qt_0_IArefSX46ileX4fbjX2e0X2esyn1lfpjv_fil5gtkhy* f_13, NC8 c_0);
extern void __attribute__((noreturn)) quit_0_syn1lfpjv(NI64 value_0);
extern void nimStrDestroy(string_0_sysvq0asl s_49);
extern void eQdestroy_1_Ivioh0a_alg6wab0a(seq_0_Ixdx2fh1_alg6wab0a s_11);
extern NB8 isComplexDtype_0_ref3e1grm1(string_0_sysvq0asl dtype_1);
extern N_NOINLINE void __attribute__((noreturn)) panic_0_sysvq0asl(string_0_sysvq0asl s_81);
extern LongString_0_sysvq0asl const strlit_0_I12772532834582577562_ans73xenm;
extern LongString_0_sysvq0asl const strlit_0_I7548690297617547839_ans73xenm;
static inline NI64* getQ_8_Ii9b88k_ans73xenm(seq_0_Iotb7mc_alg6wab0a* s_9, NI64 i_5);
static inline NF64* getQ_8_Icpmxdm_ans73xenm(seq_0_Izimvvd1_ans73xenm* s_5, NI64 i_3);
static inline void putQ_8_I2kr6wk1_con0ljxz8(seq_0_Izimvvd1_ans73xenm* s_78, NI64 i_22, NF64 elem_20);
extern void eQwasmovedQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1(RefArray_0_ref3e1grm1* dest_0);
extern RefArray_0_ref3e1grm1 eQdupQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1(RefArray_0_ref3e1grm1* src_0);
static inline void eQwasMoved_1_I3w89lf_ans73xenm(seq_0_I0tuylb_ans73xenm* s_45);
extern seq_0_Iotb7mc_alg6wab0a atQ_0_Igs0bam1_ans73xenm(X60Qt_0_IAarrayAiS64ZS2_ans73xenm a_21);
extern RefArray_0_ref3e1grm1 floatArray_0_ref3e1grm1(string_0_sysvq0asl dtype_5, seq_0_Iotb7mc_alg6wab0a shape_1, seq_0_Izimvvd1_ans73xenm f_0);
static inline void add_0_Irfqsxp_con0ljxz8(seq_0_Izimvvd1_ans73xenm* s_55, NF64 elem_14);
extern RefArg_0_ref3e1grm1 part_0_dectcgkg81(string_0_sysvq0asl name_0, RefArray_0_ref3e1grm1* a_0);
extern void eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1(RefArray_0_ref3e1grm1* dest_0);
extern void eQdestroy_1_Ittbaxj1_ans73xenm(seq_0_Izimvvd1_ans73xenm s_40);
extern void eQdestroy_1_Iez2nr5_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_7);
extern RefArray_0_ref3e1grm1 answer_0_ref3e1grm1(RefCase_0_ref3e1grm1* c_5, string_0_sysvq0asl name_5);
extern LongString_0_sysvq0asl const strlit_0_I254376287442003950_bufycwoyy1;
extern LongString_0_sysvq0asl const strlit_0_I5800680306735620323_bufycwoyy1;
static inline string_0_sysvq0asl nimStrDup(string_0_sysvq0asl s_51);
extern seq_0_Iotb7mc_alg6wab0a atQ_0_Iq62prd_ans73xenm(X60Qt_0_IAarrayAiS64ZS1_ans73xenm a_18);
extern seq_0_Izimvvd1_ans73xenm atQ_0_Iay5ndd_ask8eew22(X60Qt_0_IAarrayAfS64ZS3_ask8eew22 a_24);
extern RefArray_0_ref3e1grm1 arrayArg_0_ref3e1grm1(RefCase_0_ref3e1grm1* c_4, string_0_sysvq0asl name_4);
extern LongString_0_sysvq0asl const strlit_0_I7174888996564582005_deceqey121;
extern RefArg_0_ref3e1grm1 refused_0_dectcgkg81(void);
extern seq_0_Izimvvd1_ans73xenm atQ_0_Ijmawcr1_ask8eew22(X60Qt_0_IAarrayAfS64ZS1_ask8eew22 a_12);
static inline NF64 abs_1_sysvq0asl(NF64 x_378);
extern void* alloc_1_sysvq0asl(NI64 size_32);
extern LongString_0_sysvq0asl const strlit_0_I17883998204239970631_alg6wab0a;
extern X60Qt_0_IAiS64ZSEAnimcallZAfalseZAR17_sysvq0asl oomHandler_0_sysvq0asl;
extern NI64 allocatedSize_0_sysvq0asl(void* p_29);
static inline NI64 recalcCap_0_sysvq0asl(NI64 oldCap_0, NI64 addedElements_0);
extern void* realloc_1_sysvq0asl(void* p_27, NI64 size_34);
static inline void seqFenceExit_0_sysvq0asl(NB8 fenced_0);
extern void eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1(RefArg_0_ref3e1grm1* dest_0);
extern void dealloc_1_sysvq0asl(void* p_28);
LongString_0_sysvq0asl const strlit_0_I8173289691230122316_deci2zzl5 = {
  .fullLen_0 = IL64(14), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "ERROR no case "}
;
LongString_0_sysvq0asl const strlit_0_I14535803620912907909_deci2zzl5 = {
  .fullLen_0 = IL64(12), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "eigenvectors"}
;
LongString_0_sysvq0asl const strlit_0_I2256239163249099293_deci2zzl5 = {
  .fullLen_0 = IL64(11), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "eigenvalues"}
;
LongString_0_sysvq0asl const strlit_0_I11125490958963596922_deci2zzl5 = {
  .fullLen_0 = IL64(39), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "half of the vectors point the other way"}
;
LongString_0_sysvq0asl const strlit_0_I1616027632980311299_deci2zzl5 = {
  .fullLen_0 = IL64(10), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "ring-pairs"}
;
LongString_0_sysvq0asl const strlit_0_I3284029604732963070_deci2zzl5 = {
  .fullLen_0 = IL64(52), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "two vectors with equal values, turned in their plane"}
;
LongString_0_sysvq0asl const strlit_0_I16793668251973582779_deci2zzl5 = {
  .fullLen_0 = IL64(8), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "identity"}
;
LongString_0_sysvq0asl const strlit_0_I1892755688046934224_deci2zzl5 = {
  .fullLen_0 = IL64(27), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "other axes for the identity"}
;
LongString_0_sysvq0asl const strlit_0_I7200280834766753394_deci2zzl5 = {
  .fullLen_0 = IL64(38), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "a pair of vectors points the other way"}
;
LongString_0_sysvq0asl const strlit_0_I3007262496151710280_deci2zzl5 = {
  .fullLen_0 = IL64(9), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "tall-full"}
;
LongString_0_sysvq0asl const strlit_0_I7890341757277967935_deci2zzl5 = {
  .fullLen_0 = IL64(41), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "the vectors beyond the last value, turned"}
;
LongString_0_sysvq0asl const strlit_0_I424022492781700197_deci2zzl5 = {
  .fullLen_0 = IL64(14), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "square-reduced"}
;
LongString_0_sysvq0asl const strlit_0_I11796858273927117915_deci2zzl5 = {
  .fullLen_0 = IL64(42), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "a column of Q and its row of R change sign"}
;
LongString_0_sysvq0asl const strlit_0_I9250917293712688507_deci2zzl5 = {
  .fullLen_0 = IL64(36), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "a complex vector turned by a quarter"}
;
LongString_0_sysvq0asl const strlit_0_I13090569054880252004_deci2zzl5 = {
  .fullLen_0 = IL64(59), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "the pairs of a table that is not symmetric in another order"}
;
LongString_0_sysvq0asl const strlit_0_I17461093660662964235_deci2zzl5 = {
  .fullLen_0 = IL64(36), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "the parts do not give the table back"}
;
LongString_0_sysvq0asl const strlit_0_I7746548203227300673_deci2zzl5 = {
  .fullLen_0 = IL64(49), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "the vectors are not of length one at right angles"}
;
LongString_0_sysvq0asl const strlit_0_I4379142003495690442_deci2zzl5 = {
  .fullLen_0 = IL64(49), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "put back, the answer does not give what was asked"}
;
LongString_0_sysvq0asl const strlit_0_I6463266181974824651_deci2zzl5 = {
  .fullLen_0 = IL64(54), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "the determinant is further away than roundings take it"}
;
LongString_0_sysvq0asl const strlit_0_I9763930537379321481_deci2zzl5 = {
  .fullLen_0 = IL64(43), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "the vectors in the rows, not in the columns"}
;
LongString_0_sysvq0asl const strlit_0_I2656786230704690385_deci2zzl5 = {
  .fullLen_0 = IL64(28), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "values right to eight digits"}
;
LongString_0_sysvq0asl const strlit_0_I11917879645440521488_deci2zzl5 = {
  .fullLen_0 = IL64(26), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "the values are not NumPy\'s"}
;
LongString_0_sysvq0asl const strlit_0_I12358318695344743334_deci2zzl5 = {
  .fullLen_0 = IL64(37), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "vectors computed with half the digits"}
;
LongString_0_sysvq0asl const strlit_0_I15130312693670141525_deci2zzl5 = {
  .fullLen_0 = IL64(28), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "two pairs in the wrong order"}
;
LongString_0_sysvq0asl const strlit_0_I10475228618632964034_deci2zzl5 = {
  .fullLen_0 = IL64(34), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "the values are not in rising order"}
;
LongString_0_sysvq0asl const strlit_0_I11980541215521704316_deci2zzl5 = {
  .fullLen_0 = IL64(43), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "the same vector twice, for two equal values"}
;
LongString_0_sysvq0asl const strlit_0_I118559796696268324_deci2zzl5 = {
  .fullLen_0 = IL64(49), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "a tiny table taken for zeros: its axes as vectors"}
;
LongString_0_sysvq0asl const strlit_0_I18073932284831998953_deci2zzl5 = {
  .fullLen_0 = IL64(9), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "holds-nan"}
;
LongString_0_sysvq0asl const strlit_0_I8099445364506737094_deci2zzl5 = {
  .fullLen_0 = IL64(42), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "plain numbers for a table that holds a NaN"}
;
LongString_0_sysvq0asl const strlit_0_I13954632646888530635_deci2zzl5 = {
  .fullLen_0 = IL64(58), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "finite numbers for a table that holds a NaN or an infinity"}
;
LongString_0_sysvq0asl const strlit_0_I2280494955058428236_deci2zzl5 = {
  .fullLen_0 = IL64(20), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "V where Vh should be"}
;
LongString_0_sysvq0asl const strlit_0_I11401356379538802113_deci2zzl5 = {
  .fullLen_0 = IL64(41), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "one vector of a pair points the other way"}
;
LongString_0_sysvq0asl const strlit_0_I205180921409030481_deci2zzl5 = {
  .fullLen_0 = IL64(27), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "a singular value below zero"}
;
LongString_0_sysvq0asl const strlit_0_I18102645703041790676_deci2zzl5 = {
  .fullLen_0 = IL64(48), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "the values are not in falling order down to zero"}
;
LongString_0_sysvq0asl const strlit_0_I6093163422265462394_deci2zzl5 = {
  .fullLen_0 = IL64(43), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "singular values from the table times itself"}
;
LongString_0_sysvq0asl const strlit_0_I12006304527989617778_deci2zzl5 = {
  .fullLen_0 = IL64(15), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "lauchli-reduced"}
;
LongString_0_sysvq0asl const strlit_0_I17988921046872029013_deci2zzl5 = {
  .fullLen_0 = IL64(25), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "a schoolbook Gram-Schmidt"}
;
LongString_0_sysvq0asl const strlit_0_I10016124424243115925_deci2zzl5 = {
  .fullLen_0 = IL64(33), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "dust left under the diagonal of R"}
;
LongString_0_sysvq0asl const strlit_0_I8996792782586643211_deci2zzl5 = {
  .fullLen_0 = IL64(32), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "R is not zero under its diagonal"}
;
LongString_0_sysvq0asl const strlit_0_I387608577543942641_deci2zzl5 = {
  .fullLen_0 = IL64(33), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "a column of L with the other sign"}
;
LongString_0_sysvq0asl const strlit_0_I15643035313941278940_deci2zzl5 = {
  .fullLen_0 = IL64(33), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "the diagonal of L is not positive"}
;
LongString_0_sysvq0asl const strlit_0_I3961674310202523328_deci2zzl5 = {
  .fullLen_0 = IL64(16), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "a-negative-value"}
;
LongString_0_sysvq0asl const strlit_0_I7505240788128511137_deci2zzl5 = {
  .fullLen_0 = IL64(35), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "an answer for a table that has none"}
;
LongString_0_sysvq0asl const strlit_0_I6988824827116953343_deci2zzl5 = {
  .fullLen_0 = IL64(24), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "NumPy refuses this table"}
;
LongString_0_sysvq0asl const strlit_0_I13347380972252588164_deci2zzl5 = {
  .fullLen_0 = IL64(39), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "a refusal of a table that has an answer"}
;
LongString_0_sysvq0asl const strlit_0_I18288241720922351188_deci2zzl5 = {
  .fullLen_0 = IL64(32), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "refused, and NumPy has an answer"}
;
LongString_0_sysvq0asl const strlit_0_I7276086139174656764_deci2zzl5 = {
  .fullLen_0 = IL64(19), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "a-tiny-first-number"}
;
LongString_0_sysvq0asl const strlit_0_I8351670470405245812_deci2zzl5 = {
  .fullLen_0 = IL64(47), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "elimination that divides by a tiny first number"}
;
LongString_0_sysvq0asl const strlit_0_I13939646490850171249_deci2zzl5 = {
  .fullLen_0 = IL64(31), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "a solution with half the digits"}
;
LongString_0_sysvq0asl const strlit_0_I10298577183712190944_deci2zzl5 = {
  .fullLen_0 = IL64(22), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "an inverse on its side"}
;
LongString_0_sysvq0asl const strlit_0_I9996340156889219782_deci2zzl5 = {
  .fullLen_0 = IL64(14), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "two-equal-rows"}
;
LongString_0_sysvq0asl const strlit_0_I4090188331455447696_deci2zzl5 = {
  .fullLen_0 = IL64(30), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "a solution where there is none"}
;
LongString_0_sysvq0asl const strlit_0_I14806861491508971688_deci2zzl5 = {
  .fullLen_0 = IL64(35), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "a swap of rows that was not counted"}
;
LongString_0_sysvq0asl const strlit_0_I14606644192106480504_deci2zzl5 = {
  .fullLen_0 = IL64(24), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "whole-numbers-no-inverse"}
;
LongString_0_sysvq0asl const strlit_0_I11909283756470221797_deci2zzl5 = {
  .fullLen_0 = IL64(36), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "a determinant that should be nothing"}
;
LongString_0_sysvq0asl const strlit_0_I3204600598531446216_deci2zzl5 = {
  .fullLen_0 = IL64(9), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "logabsdet"}
;
LongString_0_sysvq0asl const strlit_0_I7204111134935664065_deci2zzl5 = {
  .fullLen_0 = IL64(23), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "a logarithm in base two"}
;
LongString_0_sysvq0asl const strlit_0_I17900196112461295920_deci2zzl5 = {
  .fullLen_0 = IL64(52), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "a value and its vector given twice, another left out"}
;
LongString_0_sysvq0asl const strlit_0_I14308235060904778426_deci2zzl5 = {
  .fullLen_0 = IL64(39), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "the values do not add up to the table\'s"}
;
LongString_0_sysvq0asl const strlit_0_I9558862877700344658_deci2zzl5 = {
  .fullLen_0 = IL64(22), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "a vector of length two"}
;
LongString_0_sysvq0asl const strlit_0_I3168175169437045975_deci2zzl5 = {
  .fullLen_0 = IL64(29), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "a vector is not of length one"}
;
LongString_0_sysvq0asl const strlit_0_I229820700697311527_deci2zzl5 = {
  .fullLen_0 = IL64(19), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "roots-one-to-twenty"}
;
LongString_0_sysvq0asl const strlit_0_I827250085192739598_deci2zzl5 = {
  .fullLen_0 = IL64(52), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "a small value taken for nothing beside large numbers"}
;
LongString_0_sysvq0asl const strlit_0_I8100688190045902549_deci2zzl5 = {
  .fullLen_0 = IL64(59), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "a value is further away than roundings of the table take it"}
;
string_0_sysvq0asl const back_0_deci2zzl5 = {
  .bytes_0 = 8241992077507327230ull, .more_0 = (&strlit_0_I17461093660662964235_deci2zzl5)}
;
string_0_sysvq0asl const square_0_deci2zzl5 = {
  .bytes_0 = 7162260663915017470ull, .more_0 = (&strlit_0_I7746548203227300673_deci2zzl5)}
;
string_0_sysvq0asl const putBack_0_deci2zzl5 = {
  .bytes_0 = 7161112774028128510ull, .more_0 = (&strlit_0_I4379142003495690442_deci2zzl5)}
;
string_0_sysvq0asl const away_0_deci2zzl5 = {
  .bytes_0 = 8387219971350492414ull, .more_0 = (&strlit_0_I6463266181974824651_deci2zzl5)}
;
RefCase_0_ref3e1grm1 caseOf_0_deci2zzl5(string_0_sysvq0asl function_0, string_0_sysvq0asl label_0){
  RefCase_0_ref3e1grm1 result_0;
  eQwasmovedQ_SX52efX43aseX2e0X2eref3e1grm1_0_ref3e1grm1((&result_0));
  seq_0_I0tuylb_ans73xenm X60Qx_0 = newSeqUninit_0_Imja46cX60Qbody_0_deci2zzl5(IL64(0));
  seq_0_Iotb7mc_alg6wab0a X60Qx_1 = newSeqUninit_0_I7whkjh1X60Qbody_0_deci2zzl5(IL64(0));
  seq_0_Izimvvd1_ans73xenm X60Qx_2 = newSeqUninit_0_I02czk9X60Qbody_0_deci2zzl5(IL64(0));
  seq_0_Iotb7mc_alg6wab0a X60Qx_3 = newSeqUninit_0_I7whkjh1X60Qbody_0_deci2zzl5(IL64(0));
  seq_0_Ijmiee61_con0ljxz8 X60Qx_4 = newSeqUninit_0_Igtmzv6X60Qbody_0_deci2zzl5(IL64(0));
  seq_0_I0tuylb_ans73xenm X60Qx_5 = newSeqUninit_0_Imja46cX60Qbody_0_deci2zzl5(IL64(0));
  seq_0_I0tuylb_ans73xenm X60Qtmp_0 = X60Qx_0;
  seq_0_Iotb7mc_alg6wab0a X60Qtmp_1 = X60Qx_1;
  seq_0_Izimvvd1_ans73xenm X60Qtmp_2 = X60Qx_2;
  seq_0_Iotb7mc_alg6wab0a X60Qtmp_3 = X60Qx_3;
  seq_0_Ijmiee61_con0ljxz8 X60Qtmp_4 = X60Qx_4;
  seq_0_I0tuylb_ans73xenm X60Qtmp_5 = X60Qx_5;
  result_0 = (RefCase_0_ref3e1grm1){
    .function_0 = (string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    , .label_0 = (string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    , .tol_0 = IL64(0), .whole_0 = IL64(0), .signal_0 = ((NI64)IL64(0)), .args_0 = X60Qtmp_0, .expected_0 = (RefArray_0_ref3e1grm1){
      .dtype_0 = (string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      , .shape_0 = X60Qtmp_1, .f_0 = X60Qtmp_2, .i_0 = X60Qtmp_3, .u_0 = X60Qtmp_4}
    , .answers_0 = X60Qtmp_5}
  ;
  seq_0_Ixdx2fh1_alg6wab0a X60Qx_6 = decompositionCases_0_dectcgkg81();
  openArray_0_Ig73pnk_alg6wab0a X60Qx_7 = toOpenArray_1_I6b60gk1_con0ljxz8((&X60Qx_6));
  {
    NI64 X60Qii_0 = IL64(0);
    NI64 X60Qii_1 = len_6_Igv2wyu1_con0ljxz8(X60Qx_7);
    if  (X60Qii_0 < X60Qii_1) {
      while  (NIM_TRUE) {
        {
          string_0_sysvq0asl* X60Qii_2 = getQ_11_IggvztrX60Qbody_0_deci2zzl5(X60Qx_7, X60Qii_0);
          {
            RefFile_0_ref3e1grm1 X60Qii_4 = parseReference_0_ref3e1grm1((*X60Qii_2));
            NB8 X60Qii_5 = eqQ_21_sysvq0asl(X60Qii_4.function_0, function_0);
            if  (X60Qii_5) {
              {
                openArray_0_Is78vjs1_con0ljxz8 X60Qii_6 = toOpenArray_1_I95j6tz_con0ljxz8((&X60Qii_4.cases_0));
                {
                  NI64 X60Qii_10 = IL64(0);
                  NI64 X60Qii_11 = len_6_Ijtdt35_con0ljxz8(X60Qii_6);
                  if  (X60Qii_10 < X60Qii_11) {
                    while  (NIM_TRUE) {
                      {
                        RefCase_0_ref3e1grm1* X60Qii_12 = getQ_11_Iq4ir5q1X60Qbody_0_deci2zzl5(X60Qii_6, X60Qii_10);
                        {
                          NB8 X60Qii_14 = eqQ_21_sysvq0asl((*X60Qii_12).label_0, label_0);
                          if  (X60Qii_14) {
                            {
                              eQdestroyQ_SX52efX43aseX2e0X2eref3e1grm1_0_ref3e1grm1((&result_0));
                              result_0 = eQdupQ_SX52efX43aseX2e0X2eref3e1grm1_0_ref3e1grm1((&(*X60Qii_12)));}}
                          ;}
                        X60Qii_10 = ((NI64)(X60Qii_10 + IL64(1)));}
                      X60Qii_11 = len_6_Ijtdt35_con0ljxz8(X60Qii_6);
                      if (!(X60Qii_10 < X60Qii_11)) break;}}
                  ;
                  X60Qii_13: ;}
                X60Qii_9: ;}}
            ;
            eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_4));}
          X60Qii_0 = ((NI64)(X60Qii_0 + IL64(1)));}
        X60Qii_1 = len_6_Igv2wyu1_con0ljxz8(X60Qx_7);
        if (!(X60Qii_0 < X60Qii_1)) break;}}
    ;
    X60Qii_3: ;}
  XC2QXB4Qlx_1: ;
  NB8 X60Qx_11 = eqQ_21_sysvq0asl(result_0.function_0, (string_0_sysvq0asl){
    .bytes_0 = 0ull, .more_0 = NIM_NIL}
  );
  if  (X60Qx_11) {
    {
      NI64 X60Qx_12 = len_4_sysvq0asl(function_0);
      NI64 X60Qx_13 = len_4_sysvq0asl(label_0);
      string_0_sysvq0asl X60Qdc_1 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qx_12 + X60Qx_13)) + IL64(15))));
      add_2_sysvq0asl((&X60Qdc_1), (string_0_sysvq0asl){
        .bytes_0 = 7935433044063831550ull, .more_0 = (&strlit_0_I8173289691230122316_deci2zzl5)}
      );
      add_2_sysvq0asl((&X60Qdc_1), function_0);
      add_2_sysvq0asl((&X60Qdc_1), (string_0_sysvq0asl){
        .bytes_0 = 8193ull, .more_0 = NIM_NIL}
      );
      add_2_sysvq0asl((&X60Qdc_1), label_0);
      write_0_syn1lfpjv(stdout_0_syn1lfpjv, X60Qdc_1);
      write_7_syn1lfpjv(stdout_0_syn1lfpjv, (NC8)'\012');
      quit_0_syn1lfpjv(IL64(1));
      nimStrDestroy(X60Qdc_1);}}
  ;
  eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_6);
  return result_0;}
NI64 place_0_deci2zzl5(RefArray_0_ref3e1grm1* a_0, NI64 i_0, NI64 j_0){
  NI64 result_3;
  NI64 X60Qx_14;
  NB8 X60Qx_15 = isComplexDtype_0_ref3e1grm1((*a_0).dtype_0);
  if  (X60Qx_15) {
    {
      X60Qx_14 = IL64(2);}}
  else {
    {
      X60Qx_14 = IL64(1);}}
  ;
  NI64 w_0 = X60Qx_14;
  NI64 X60Qx_16;
  {
    {
      X60Qx_16 = (*a_0).shape_0.len_0;
      returnLabelX60Qh_3: ;}}
  NI64* X60Qx_17;
  {
    seq_0_Iotb7mc_alg6wab0a* sX60Qh_4 = (&(*a_0).shape_0);
    NI64 iX60Qh_5 = ((NI64)(X60Qx_16 - IL64(1)));
    {
      if  ((!(iX60Qh_5 < (*sX60Qh_4).len_0))) {
        panic_0_sysvq0asl((string_0_sysvq0asl){
          .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
        );}
      ;
      if  ((!(IL64(0) <= iX60Qh_5))) {
        panic_0_sysvq0asl((string_0_sysvq0asl){
          .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
        );}
      ;
      {
        {
          X60Qx_17 = (&(*(&(*sX60Qh_4))).data_0[iX60Qh_5]);
          returnLabelX60Qh_11: ;}}
      returnLabelX60Qh_7: ;}}
  result_3 = ((NI64)(w_0 * ((NI64)(((NI64)(i_0 * (*X60Qx_17))) + j_0))));
  return result_3;}
void timesColumn_0_deci2zzl5(RefArray_0_ref3e1grm1* a_1, NI64 j_1, NF64 by_0){
  NB8 wide_0 = isComplexDtype_0_ref3e1grm1((*a_1).dtype_0);
  NI64* X60Qx_18 = getQ_8_Ii9b88k_ans73xenm((&(*a_1).shape_0), IL64(0));
  {
    NI64 X60Qlf_6 = IL64(0);
    NI64 X60Qii_15 = X60Qlf_6;
    if  (X60Qii_15 < (*X60Qx_18)) {
      while  (NIM_TRUE) {
        {
          {
            NI64 X60Qii_17 = place_0_deci2zzl5((&(*a_1)), X60Qii_15, j_1);
            NF64* X60Qii_18 = getQ_8_Icpmxdm_ans73xenm((&(*a_1).f_0), X60Qii_17);
            putQ_8_I2kr6wk1_con0ljxz8((&(*a_1).f_0), X60Qii_17, ((NF64)((*X60Qii_18) * by_0)));
            if  (wide_0) {
              {
                NF64* X60Qii_19 = getQ_8_Icpmxdm_ans73xenm((&(*a_1).f_0), ((NI64)(X60Qii_17 + IL64(1))));
                putQ_8_I2kr6wk1_con0ljxz8((&(*a_1).f_0), ((NI64)(X60Qii_17 + IL64(1))), ((NF64)((*X60Qii_19) * by_0)));}}
            ;}
          X60Qii_15 = ((NI64)(X60Qii_15 + IL64(1)));}
        if (!(X60Qii_15 < (*X60Qx_18))) break;}}
    ;
    X60Qii_16: ;}
  XC2QXB4Qlx_1: ;}
void turnColumns_0_deci2zzl5(RefArray_0_ref3e1grm1* a_3, NI64 j_2, NI64 k_0, NF64 c_0, NF64 s_0){
  NI64* X60Qx_23 = getQ_8_Ii9b88k_ans73xenm((&(*a_3).shape_0), IL64(0));
  {
    NI64 X60Qlf_10 = IL64(0);
    NI64 X60Qii_24 = X60Qlf_10;
    if  (X60Qii_24 < (*X60Qx_23)) {
      while  (NIM_TRUE) {
        {
          {
            NI64 X60Qii_26 = place_0_deci2zzl5((&(*a_3)), X60Qii_24, j_2);
            NF64* X60Qii_27 = getQ_8_Icpmxdm_ans73xenm((&(*a_3).f_0), X60Qii_26);
            NF64 X60Qii_28 = (*X60Qii_27);
            NI64 X60Qii_29 = place_0_deci2zzl5((&(*a_3)), X60Qii_24, k_0);
            NF64* X60Qii_30 = getQ_8_Icpmxdm_ans73xenm((&(*a_3).f_0), X60Qii_29);
            NF64 X60Qii_31 = (*X60Qii_30);
            NI64 X60Qii_32 = place_0_deci2zzl5((&(*a_3)), X60Qii_24, j_2);
            putQ_8_I2kr6wk1_con0ljxz8((&(*a_3).f_0), X60Qii_32, ((NF64)(((NF64)(c_0 * X60Qii_28)) - ((NF64)(s_0 * X60Qii_31)))));
            NI64 X60Qii_33 = place_0_deci2zzl5((&(*a_3)), X60Qii_24, k_0);
            putQ_8_I2kr6wk1_con0ljxz8((&(*a_3).f_0), X60Qii_33, ((NF64)(((NF64)(s_0 * X60Qii_28)) + ((NF64)(c_0 * X60Qii_31)))));}
          X60Qii_24 = ((NI64)(X60Qii_24 + IL64(1)));}
        if (!(X60Qii_24 < (*X60Qx_23))) break;}}
    ;
    X60Qii_25: ;}
  XC2QXB4Qlx_1: ;}
RefArray_0_ref3e1grm1 transposed_0_deci2zzl5(RefArray_0_ref3e1grm1* a_4){
  RefArray_0_ref3e1grm1 result_6;
  eQwasmovedQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&result_6));
  result_6 = eQdupQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&(*a_4)));
  NI64* X60Qx_30 = getQ_8_Ii9b88k_ans73xenm((&(*a_4).shape_0), IL64(0));
  {
    NI64 X60Qlf_12 = IL64(0);
    NI64 X60Qii_34 = X60Qlf_12;
    if  (X60Qii_34 < (*X60Qx_30)) {
      while  (NIM_TRUE) {
        {
          {
            NI64* X60Qii_36 = getQ_8_Ii9b88k_ans73xenm((&(*a_4).shape_0), IL64(1));
            {
              NI64 X60Qlf_14 = IL64(0);
              NI64 X60Qii_42 = X60Qlf_14;
              if  (X60Qii_42 < (*X60Qii_36)) {
                while  (NIM_TRUE) {
                  {
                    {
                      NI64 X60Qii_44 = place_0_deci2zzl5((&(*a_4)), X60Qii_34, X60Qii_42);
                      NI64 X60Qii_45 = place_0_deci2zzl5((&(*a_4)), X60Qii_42, X60Qii_34);
                      NF64* X60Qii_46 = getQ_8_Icpmxdm_ans73xenm((&(*a_4).f_0), X60Qii_45);
                      putQ_8_I2kr6wk1_con0ljxz8((&result_6.f_0), X60Qii_44, (*X60Qii_46));}
                    X60Qii_42 = ((NI64)(X60Qii_42 + IL64(1)));}
                  if (!(X60Qii_42 < (*X60Qii_36))) break;}}
              ;
              X60Qii_43: ;}
            X60Qii_41: ;}
          X60Qii_34 = ((NI64)(X60Qii_34 + IL64(1)));}
        if (!(X60Qii_34 < (*X60Qx_30))) break;}}
    ;
    X60Qii_35: ;}
  XC2QXB4Qlx_1: ;
  return result_6;}
seq_0_I0tuylb_ans73xenm gramSchmidt_0_deci2zzl5(RefArray_0_ref3e1grm1* a_6){
  seq_0_I0tuylb_ans73xenm result_7;
  eQwasMoved_1_I3w89lf_ans73xenm((&result_7));
  NI64* X60Qx_42 = getQ_8_Ii9b88k_ans73xenm((&(*a_6).shape_0), IL64(0));
  NI64 m_0 = (*X60Qx_42);
  NI64* X60Qx_43 = getQ_8_Ii9b88k_ans73xenm((&(*a_6).shape_0), IL64(1));
  NI64 n_0 = (*X60Qx_43);
  RefArray_0_ref3e1grm1 q_0 = eQdupQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&(*a_6)));
  seq_0_Iotb7mc_alg6wab0a X60Qx_44 = atQ_0_Igs0bam1_ans73xenm((X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
    .a = {
      n_0, n_0}}
  );
  seq_0_Izimvvd1_ans73xenm X60Qx_45 = newSeqUninit_0_I02czk9X60Qbody_0_deci2zzl5(IL64(0));
  RefArray_0_ref3e1grm1 r_0 = floatArray_0_ref3e1grm1((*a_6).dtype_0, X60Qx_44, X60Qx_45);
  {
    NI64 X60Qlf_18 = IL64(0);
    NI64 X60Qlf_19 = ((NI64)(n_0 * n_0));
    NI64 X60Qii_56 = X60Qlf_18;
    if  (X60Qii_56 < X60Qlf_19) {
      while  (NIM_TRUE) {
        {
          {
            add_0_Irfqsxp_con0ljxz8((&r_0.f_0), 0.0);}
          X60Qii_56 = ((NI64)(X60Qii_56 + IL64(1)));}
        if (!(X60Qii_56 < X60Qlf_19)) break;}}
    ;
    X60Qii_57: ;}
  XC2QXB4Qlx_1: ;
  {
    NI64 X60Qlf_21 = IL64(0);
    NI64 X60Qii_58 = X60Qlf_21;
    if  (X60Qii_58 < n_0) {
      while  (NIM_TRUE) {
        {
          {
            {
              NI64 X60Qlf_23 = IL64(0);
              NI64 X60Qii_93 = X60Qlf_23;
              if  (X60Qii_93 < X60Qii_58) {
                while  (NIM_TRUE) {
                  {
                    {
                      NF64 X60Qii_95 = 0.0;
                      {
                        NI64 X60Qlf_25 = IL64(0);
                        NI64 X60Qii_103 = X60Qlf_25;
                        if  (X60Qii_103 < m_0) {
                          while  (NIM_TRUE) {
                            {
                              {
                                NI64 X60Qii_105 = place_0_deci2zzl5((&q_0), X60Qii_103, X60Qii_93);
                                NF64* X60Qii_106 = getQ_8_Icpmxdm_ans73xenm((&q_0.f_0), X60Qii_105);
                                NI64 X60Qii_107 = place_0_deci2zzl5((&(*a_6)), X60Qii_103, X60Qii_58);
                                NF64* X60Qii_108 = getQ_8_Icpmxdm_ans73xenm((&(*a_6).f_0), X60Qii_107);
                                X60Qii_95 = ((NF64)(X60Qii_95 + ((NF64)((*X60Qii_106) * (*X60Qii_108)))));}
                              X60Qii_103 = ((NI64)(X60Qii_103 + IL64(1)));}
                            if (!(X60Qii_103 < m_0)) break;}}
                        ;
                        X60Qii_104: ;}
                      X60Qii_101: ;
                      NI64 X60Qii_102 = place_0_deci2zzl5((&r_0), X60Qii_93, X60Qii_58);
                      putQ_8_I2kr6wk1_con0ljxz8((&r_0.f_0), X60Qii_102, X60Qii_95);}
                    X60Qii_93 = ((NI64)(X60Qii_93 + IL64(1)));}
                  if (!(X60Qii_93 < X60Qii_58)) break;}}
              ;
              X60Qii_94: ;}
            X60Qii_69: ;
            {
              NI64 X60Qlf_27 = IL64(0);
              NI64 X60Qii_109 = X60Qlf_27;
              if  (X60Qii_109 < X60Qii_58) {
                while  (NIM_TRUE) {
                  {
                    {
                      {
                        NI64 X60Qlf_29 = IL64(0);
                        NI64 X60Qii_120 = X60Qlf_29;
                        if  (X60Qii_120 < m_0) {
                          while  (NIM_TRUE) {
                            {
                              {
                                NI64 X60Qii_122 = place_0_deci2zzl5((&q_0), X60Qii_120, X60Qii_58);
                                NI64 X60Qii_123 = place_0_deci2zzl5((&q_0), X60Qii_120, X60Qii_58);
                                NF64* X60Qii_124 = getQ_8_Icpmxdm_ans73xenm((&q_0.f_0), X60Qii_123);
                                NI64 X60Qii_125 = place_0_deci2zzl5((&r_0), X60Qii_109, X60Qii_58);
                                NF64* X60Qii_126 = getQ_8_Icpmxdm_ans73xenm((&r_0.f_0), X60Qii_125);
                                NI64 X60Qii_127 = place_0_deci2zzl5((&q_0), X60Qii_120, X60Qii_109);
                                NF64* X60Qii_128 = getQ_8_Icpmxdm_ans73xenm((&q_0.f_0), X60Qii_127);
                                putQ_8_I2kr6wk1_con0ljxz8((&q_0.f_0), X60Qii_122, ((NF64)((*X60Qii_124) - ((NF64)((*X60Qii_126) * (*X60Qii_128))))));}
                              X60Qii_120 = ((NI64)(X60Qii_120 + IL64(1)));}
                            if (!(X60Qii_120 < m_0)) break;}}
                        ;
                        X60Qii_121: ;}
                      X60Qii_119: ;}
                    X60Qii_109 = ((NI64)(X60Qii_109 + IL64(1)));}
                  if (!(X60Qii_109 < X60Qii_58)) break;}}
              ;
              X60Qii_110: ;}
            X60Qii_80: ;
            NF64 X60Qii_81 = 0.0;
            {
              NI64 X60Qlf_31 = IL64(0);
              NI64 X60Qii_129 = X60Qlf_31;
              if  (X60Qii_129 < m_0) {
                while  (NIM_TRUE) {
                  {
                    {
                      NI64 X60Qii_131 = place_0_deci2zzl5((&q_0), X60Qii_129, X60Qii_58);
                      NF64* X60Qii_132 = getQ_8_Icpmxdm_ans73xenm((&q_0.f_0), X60Qii_131);
                      NI64 X60Qii_133 = place_0_deci2zzl5((&q_0), X60Qii_129, X60Qii_58);
                      NF64* X60Qii_134 = getQ_8_Icpmxdm_ans73xenm((&q_0.f_0), X60Qii_133);
                      X60Qii_81 = ((NF64)(X60Qii_81 + ((NF64)((*X60Qii_132) * (*X60Qii_134)))));}
                    X60Qii_129 = ((NI64)(X60Qii_129 + IL64(1)));}
                  if (!(X60Qii_129 < m_0)) break;}}
              ;
              X60Qii_130: ;}
            X60Qii_87: ;
            NF64 X60Qii_88;
            if  (1.0 < X60Qii_81) {
              {
                X60Qii_88 = X60Qii_81;}}
            else {
              {
                X60Qii_88 = 1.0;}}
            ;
            NF64 X60Qii_89 = X60Qii_88;
            {
              NI64 X60Qlf_33 = IL64(0);
              NI64 X60Qlf_34 = IL64(80);
              NI64 X60Qii_135 = X60Qlf_33;
              if  (X60Qii_135 < X60Qlf_34) {
                while  (NIM_TRUE) {
                  {
                    {
                      X60Qii_89 = ((NF64)(0.5 * ((NF64)(X60Qii_89 + ((NF64)(X60Qii_81 / X60Qii_89))))));}
                    X60Qii_135 = ((NI64)(X60Qii_135 + IL64(1)));}
                  if (!(X60Qii_135 < X60Qlf_34)) break;}}
              ;
              X60Qii_136: ;}
            X60Qii_91: ;
            NI64 X60Qii_92 = place_0_deci2zzl5((&r_0), X60Qii_58, X60Qii_58);
            putQ_8_I2kr6wk1_con0ljxz8((&r_0.f_0), X60Qii_92, X60Qii_89);
            timesColumn_0_deci2zzl5((&q_0), X60Qii_58, ((NF64)(1.0 / X60Qii_89)));}
          X60Qii_58 = ((NI64)(X60Qii_58 + IL64(1)));}
        if (!(X60Qii_58 < n_0)) break;}}
    ;
    X60Qii_59: ;}
  XC2QXB4Qlx_3: ;
  RefArg_0_ref3e1grm1 X60Qx_64 = part_0_dectcgkg81((string_0_sysvq0asl){
    .bytes_0 = 20737ull, .more_0 = NIM_NIL}
  , (&q_0));
  RefArg_0_ref3e1grm1 X60Qx_65 = part_0_dectcgkg81((string_0_sysvq0asl){
    .bytes_0 = 20993ull, .more_0 = NIM_NIL}
  , (&r_0));
  RefArg_0_ref3e1grm1 X60Qtmp_6 = X60Qx_64;
  RefArg_0_ref3e1grm1 X60Qtmp_7 = X60Qx_65;
  result_7 = atQ_0_Iplgkpa1_deci2zzl5((X60Qt_0_IAarraySX52efX41rgX2e0X2eref3e1grm1S2_deci2zzl5){
    .a = {
      X60Qtmp_6, X60Qtmp_7}}
  );
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&r_0));
  eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_45);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_44);
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&q_0));
  return result_7;}
seq_0_I2itfz61_deci2zzl5 rightAnswers_0_deci2zzl5(void){
  seq_0_I2itfz61_deci2zzl5 result_8;
  {
    {
      (*(&result_8)).len_0 = IL64(0);
      (*(&result_8)).data_0 = NIM_NIL;
      returnLabelX60Qh_166: ;}}
  {
    {
      result_8 = (seq_0_I2itfz61_deci2zzl5){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_172: ;}}
  RefCase_0_ref3e1grm1 c_2 = caseOf_0_deci2zzl5((string_0_sysvq0asl){
    .bytes_0 = 448411559172ull, .more_0 = NIM_NIL}
  , (string_0_sysvq0asl){
    .bytes_0 = 30803249600754182ull, .more_0 = NIM_NIL}
  );
  RefArray_0_ref3e1grm1 v_0 = answer_0_ref3e1grm1((&c_2), (string_0_sysvq0asl){
    .bytes_0 = 7311152426888291838ull, .more_0 = (&strlit_0_I14535803620912907909_deci2zzl5)}
  );
  {
    NI64 X60Qlf_36 = IL64(0);
    NI64 X60Qlf_37 = IL64(10);
    NI64 X60Qii_137 = X60Qlf_36;
    if  (X60Qii_137 < X60Qlf_37) {
      while  (NIM_TRUE) {
        {
          {
            timesColumn_0_deci2zzl5((&v_0), ((NI64)(IL64(2) * X60Qii_137)), -1.0);}
          X60Qii_137 = ((NI64)(X60Qii_137 + IL64(1)));}
        if (!(X60Qii_137 < X60Qlf_37)) break;}}
    ;
    X60Qii_138: ;}
  XC2QXB4Qlx_1: ;
  RefArray_0_ref3e1grm1 X60Qx_66 = answer_0_ref3e1grm1((&c_2), (string_0_sysvq0asl){
    .bytes_0 = 7022922050736580094ull, .more_0 = (&strlit_0_I2256239163249099293_deci2zzl5)}
  );
  RefArg_0_ref3e1grm1 X60Qx_67 = part_0_dectcgkg81((string_0_sysvq0asl){
    .bytes_0 = 7022922050736580094ull, .more_0 = (&strlit_0_I2256239163249099293_deci2zzl5)}
  , (&X60Qx_66));
  RefArg_0_ref3e1grm1 X60Qx_68 = part_0_dectcgkg81((string_0_sysvq0asl){
    .bytes_0 = 7311152426888291838ull, .more_0 = (&strlit_0_I14535803620912907909_deci2zzl5)}
  , (&v_0));
  RefArg_0_ref3e1grm1 X60Qtmp_8 = X60Qx_67;
  RefArg_0_ref3e1grm1 X60Qtmp_9 = X60Qx_68;
  seq_0_I0tuylb_ans73xenm X60Qx_69 = atQ_0_Iplgkpa1_deci2zzl5((X60Qt_0_IAarraySX52efX41rgX2e0X2eref3e1grm1S2_deci2zzl5){
    .a = {
      X60Qtmp_8, X60Qtmp_9}}
  );
  RefCase_0_ref3e1grm1 X60Qtmp_10 = c_2;
  seq_0_I0tuylb_ans73xenm X60Qtmp_11 = X60Qx_69;
  add_0_Iynujss1_deci2zzl5((&result_8), (Trial_0_deci2zzl5){
    .what_0 = (string_0_sysvq0asl){
      .bytes_0 = 7381153938560608510ull, .more_0 = (&strlit_0_I11125490958963596922_deci2zzl5)}
    , .c_0 = X60Qtmp_10, .got_0 = X60Qtmp_11, .complaint_0 = (string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}}
  );
  c_2 = caseOf_0_deci2zzl5((string_0_sysvq0asl){
    .bytes_0 = 448411559172ull, .more_0 = NIM_NIL}
  , (string_0_sysvq0asl){
    .bytes_0 = 7021161741327889150ull, .more_0 = (&strlit_0_I1616027632980311299_deci2zzl5)}
  );
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&v_0));
  v_0 = answer_0_ref3e1grm1((&c_2), (string_0_sysvq0asl){
    .bytes_0 = 7311152426888291838ull, .more_0 = (&strlit_0_I14535803620912907909_deci2zzl5)}
  );
  turnColumns_0_deci2zzl5((&v_0), IL64(1), IL64(2), 0.6, 0.8);
  RefArray_0_ref3e1grm1 X60Qx_70 = answer_0_ref3e1grm1((&c_2), (string_0_sysvq0asl){
    .bytes_0 = 7022922050736580094ull, .more_0 = (&strlit_0_I2256239163249099293_deci2zzl5)}
  );
  RefArg_0_ref3e1grm1 X60Qx_71 = part_0_dectcgkg81((string_0_sysvq0asl){
    .bytes_0 = 7022922050736580094ull, .more_0 = (&strlit_0_I2256239163249099293_deci2zzl5)}
  , (&X60Qx_70));
  RefArg_0_ref3e1grm1 X60Qx_72 = part_0_dectcgkg81((string_0_sysvq0asl){
    .bytes_0 = 7311152426888291838ull, .more_0 = (&strlit_0_I14535803620912907909_deci2zzl5)}
  , (&v_0));
  RefArg_0_ref3e1grm1 X60Qtmp_12 = X60Qx_71;
  RefArg_0_ref3e1grm1 X60Qtmp_13 = X60Qx_72;
  seq_0_I0tuylb_ans73xenm X60Qx_73 = atQ_0_Iplgkpa1_deci2zzl5((X60Qt_0_IAarraySX52efX41rgX2e0X2eref3e1grm1S2_deci2zzl5){
    .a = {
      X60Qtmp_12, X60Qtmp_13}}
  );
  RefCase_0_ref3e1grm1 X60Qtmp_14 = c_2;
  seq_0_I0tuylb_ans73xenm X60Qtmp_15 = X60Qx_73;
  add_0_Iynujss1_deci2zzl5((&result_8), (Trial_0_deci2zzl5){
    .what_0 = (string_0_sysvq0asl){
      .bytes_0 = 7162260664083772670ull, .more_0 = (&strlit_0_I3284029604732963070_deci2zzl5)}
    , .c_0 = X60Qtmp_14, .got_0 = X60Qtmp_15, .complaint_0 = (string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}}
  );
  c_2 = caseOf_0_deci2zzl5((string_0_sysvq0asl){
    .bytes_0 = 448411559172ull, .more_0 = NIM_NIL}
  , (string_0_sysvq0asl){
    .bytes_0 = 8388363798450563582ull, .more_0 = (&strlit_0_I16793668251973582779_deci2zzl5)}
  );
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&v_0));
  v_0 = answer_0_ref3e1grm1((&c_2), (string_0_sysvq0asl){
    .bytes_0 = 7311152426888291838ull, .more_0 = (&strlit_0_I14535803620912907909_deci2zzl5)}
  );
  turnColumns_0_deci2zzl5((&v_0), IL64(0), IL64(1), 0.6, 0.8);
  turnColumns_0_deci2zzl5((&v_0), IL64(1), IL64(2), 0.28, 0.96);
  turnColumns_0_deci2zzl5((&v_0), IL64(2), IL64(3), 0.8, 0.6);
  RefArray_0_ref3e1grm1 X60Qx_74 = answer_0_ref3e1grm1((&c_2), (string_0_sysvq0asl){
    .bytes_0 = 7022922050736580094ull, .more_0 = (&strlit_0_I2256239163249099293_deci2zzl5)}
  );
  RefArg_0_ref3e1grm1 X60Qx_75 = part_0_dectcgkg81((string_0_sysvq0asl){
    .bytes_0 = 7022922050736580094ull, .more_0 = (&strlit_0_I2256239163249099293_deci2zzl5)}
  , (&X60Qx_74));
  RefArg_0_ref3e1grm1 X60Qx_76 = part_0_dectcgkg81((string_0_sysvq0asl){
    .bytes_0 = 7311152426888291838ull, .more_0 = (&strlit_0_I14535803620912907909_deci2zzl5)}
  , (&v_0));
  RefArg_0_ref3e1grm1 X60Qtmp_16 = X60Qx_75;
  RefArg_0_ref3e1grm1 X60Qtmp_17 = X60Qx_76;
  seq_0_I0tuylb_ans73xenm X60Qx_77 = atQ_0_Iplgkpa1_deci2zzl5((X60Qt_0_IAarraySX52efX41rgX2e0X2eref3e1grm1S2_deci2zzl5){
    .a = {
      X60Qtmp_16, X60Qtmp_17}}
  );
  RefCase_0_ref3e1grm1 X60Qtmp_18 = c_2;
  seq_0_I0tuylb_ans73xenm X60Qtmp_19 = X60Qx_77;
  add_0_Iynujss1_deci2zzl5((&result_8), (Trial_0_deci2zzl5){
    .what_0 = (string_0_sysvq0asl){
      .bytes_0 = 6998719600803475454ull, .more_0 = (&strlit_0_I1892755688046934224_deci2zzl5)}
    , .c_0 = X60Qtmp_18, .got_0 = X60Qtmp_19, .complaint_0 = (string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}}
  );
  c_2 = caseOf_0_deci2zzl5((string_0_sysvq0asl){
    .bytes_0 = 1685484291ull, .more_0 = NIM_NIL}
  , (string_0_sysvq0asl){
    .bytes_0 = 28554735555539718ull, .more_0 = NIM_NIL}
  );
  RefArray_0_ref3e1grm1 u_0 = answer_0_ref3e1grm1((&c_2), (string_0_sysvq0asl){
    .bytes_0 = 21761ull, .more_0 = NIM_NIL}
  );
  RefArray_0_ref3e1grm1 vh_0 = answer_0_ref3e1grm1((&c_2), (string_0_sysvq0asl){
    .bytes_0 = 6837762ull, .more_0 = NIM_NIL}
  );
  timesColumn_0_deci2zzl5((&u_0), IL64(3), -1.0);
  {
    {
      NI64* X60QxX60Qh_183;
      {
        seq_0_Iotb7mc_alg6wab0a* sX60Qh_191 = (&(*(&vh_0)).shape_0);
        {
          if  ((!(IL64(1) < (*sX60Qh_191).len_0))) {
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
              X60QxX60Qh_183 = (&(*(&(*sX60Qh_191))).data_0[IL64(1)]);
              returnLabelX60Qh_198: ;}}
          returnLabelX60Qh_194: ;}}
      {
        NI64 X60QlfX60Qh_184 = IL64(0);
        NI64 X60QiiX60Qh_185 = X60QlfX60Qh_184;
        if  (X60QiiX60Qh_185 < (*X60QxX60Qh_183)) {
          while  (NIM_TRUE) {
            {
              {
                NI64 X60QiiX60Qh_186;
                {
                  RefArray_0_ref3e1grm1* aX60Qh_199 = (&(*(&vh_0)));
                  {
                    NI64 X60QxX60Qh_203;
                    NB8 X60QxX60Qh_204 = isComplexDtype_0_ref3e1grm1((*aX60Qh_199).dtype_0);
                    if  (X60QxX60Qh_204) {
                      {
                        X60QxX60Qh_203 = IL64(2);}}
                    else {
                      {
                        X60QxX60Qh_203 = IL64(1);}}
                    ;
                    NI64 wX60Qh_205 = X60QxX60Qh_203;
                    NI64 X60QxX60Qh_206;
                    {
                      {
                        X60QxX60Qh_206 = (*aX60Qh_199).shape_0.len_0;
                        returnLabelX60Qh_211: ;}}
                    NI64* X60QxX60Qh_207;
                    {
                      seq_0_Iotb7mc_alg6wab0a* sX60Qh_212 = (&(*aX60Qh_199).shape_0);
                      NI64 iX60Qh_213 = ((NI64)(X60QxX60Qh_206 - IL64(1)));
                      {
                        if  ((!(iX60Qh_213 < (*sX60Qh_212).len_0))) {
                          panic_0_sysvq0asl((string_0_sysvq0asl){
                            .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
                          );}
                        ;
                        if  ((!(IL64(0) <= iX60Qh_213))) {
                          panic_0_sysvq0asl((string_0_sysvq0asl){
                            .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
                          );}
                        ;
                        {
                          {
                            X60QxX60Qh_207 = (&(*(&(*sX60Qh_212))).data_0[iX60Qh_213]);
                            returnLabelX60Qh_219: ;}}
                        returnLabelX60Qh_215: ;}}
                    X60QiiX60Qh_186 = ((NI64)(wX60Qh_205 * ((NI64)(((NI64)(IL64(3) * (*X60QxX60Qh_207))) + X60QiiX60Qh_185))));
                    returnLabelX60Qh_208: ;}}
                NF64* X60QiiX60Qh_187;
                {
                  seq_0_Izimvvd1_ans73xenm* sX60Qh_220 = (&(*(&vh_0)).f_0);
                  {
                    if  ((!(X60QiiX60Qh_186 < (*sX60Qh_220).len_0))) {
                      panic_0_sysvq0asl((string_0_sysvq0asl){
                        .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
                      );}
                    ;
                    if  ((!(IL64(0) <= X60QiiX60Qh_186))) {
                      panic_0_sysvq0asl((string_0_sysvq0asl){
                        .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
                      );}
                    ;
                    {
                      {
                        X60QiiX60Qh_187 = (&(*(&(*sX60Qh_220))).data_0[X60QiiX60Qh_186]);
                        returnLabelX60Qh_227: ;}}
                    returnLabelX60Qh_223: ;}}
                {
                  seq_0_Izimvvd1_ans73xenm* sX60Qh_228 = (&(*(&vh_0)).f_0);
                  NF64 elemX60Qh_230 = ((NF64)((*X60QiiX60Qh_187) * -1.0));
                  {
                    if  ((!(X60QiiX60Qh_186 < (*sX60Qh_228).len_0))) {
                      panic_0_sysvq0asl((string_0_sysvq0asl){
                        .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I254376287442003950_bufycwoyy1)}
                      );}
                    ;
                    if  ((!(IL64(0) <= X60QiiX60Qh_186))) {
                      panic_0_sysvq0asl((string_0_sysvq0asl){
                        .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I5800680306735620323_bufycwoyy1)}
                      );}
                    ;
                    {
                      {
                        (*sX60Qh_228).data_0[X60QiiX60Qh_186] = elemX60Qh_230;
                        returnLabelX60Qh_235: ;}}
                    returnLabelX60Qh_231: ;}}}
              X60QiiX60Qh_185 = ((NI64)(X60QiiX60Qh_185 + IL64(1)));}
            if (!(X60QiiX60Qh_185 < (*X60QxX60Qh_183))) break;}}
        ;
        X60QiiX60Qh_188: ;}
      XC2QXB4QlxX60Qh_189: ;
      returnLabelX60Qh_190: ;}}
  RefArg_0_ref3e1grm1 X60Qx_78 = part_0_dectcgkg81((string_0_sysvq0asl){
    .bytes_0 = 21761ull, .more_0 = NIM_NIL}
  , (&u_0));
  RefArray_0_ref3e1grm1 X60Qx_79 = answer_0_ref3e1grm1((&c_2), (string_0_sysvq0asl){
    .bytes_0 = 21249ull, .more_0 = NIM_NIL}
  );
  RefArg_0_ref3e1grm1 X60Qx_80 = part_0_dectcgkg81((string_0_sysvq0asl){
    .bytes_0 = 21249ull, .more_0 = NIM_NIL}
  , (&X60Qx_79));
  RefArg_0_ref3e1grm1 X60Qx_81 = part_0_dectcgkg81((string_0_sysvq0asl){
    .bytes_0 = 6837762ull, .more_0 = NIM_NIL}
  , (&vh_0));
  RefArg_0_ref3e1grm1 X60Qtmp_20 = X60Qx_78;
  RefArg_0_ref3e1grm1 X60Qtmp_21 = X60Qx_80;
  RefArg_0_ref3e1grm1 X60Qtmp_22 = X60Qx_81;
  seq_0_I0tuylb_ans73xenm X60Qx_82 = atQ_0_Iefitiq_deci2zzl5((X60Qt_0_IAarraySX52efX41rgX2e0X2eref3e1grm1S3_deci2zzl5){
    .a = {
      X60Qtmp_20, X60Qtmp_21, X60Qtmp_22}}
  );
  RefCase_0_ref3e1grm1 X60Qtmp_23 = c_2;
  seq_0_I0tuylb_ans73xenm X60Qtmp_24 = X60Qx_82;
  add_0_Iynujss1_deci2zzl5((&result_8), (Trial_0_deci2zzl5){
    .what_0 = (string_0_sysvq0asl){
      .bytes_0 = 2338047023772623358ull, .more_0 = (&strlit_0_I7200280834766753394_deci2zzl5)}
    , .c_0 = X60Qtmp_23, .got_0 = X60Qtmp_24, .complaint_0 = (string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}}
  );
  c_2 = caseOf_0_deci2zzl5((string_0_sysvq0asl){
    .bytes_0 = 1685484291ull, .more_0 = NIM_NIL}
  , (string_0_sysvq0asl){
    .bytes_0 = 8459498893760099582ull, .more_0 = (&strlit_0_I3007262496151710280_deci2zzl5)}
  );
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&u_0));
  u_0 = answer_0_ref3e1grm1((&c_2), (string_0_sysvq0asl){
    .bytes_0 = 21761ull, .more_0 = NIM_NIL}
  );
  turnColumns_0_deci2zzl5((&u_0), IL64(10), IL64(20), 0.6, 0.8);
  RefArg_0_ref3e1grm1 X60Qx_83 = part_0_dectcgkg81((string_0_sysvq0asl){
    .bytes_0 = 21761ull, .more_0 = NIM_NIL}
  , (&u_0));
  RefArray_0_ref3e1grm1 X60Qx_84 = answer_0_ref3e1grm1((&c_2), (string_0_sysvq0asl){
    .bytes_0 = 21249ull, .more_0 = NIM_NIL}
  );
  RefArg_0_ref3e1grm1 X60Qx_85 = part_0_dectcgkg81((string_0_sysvq0asl){
    .bytes_0 = 21249ull, .more_0 = NIM_NIL}
  , (&X60Qx_84));
  RefArray_0_ref3e1grm1 X60Qx_86 = answer_0_ref3e1grm1((&c_2), (string_0_sysvq0asl){
    .bytes_0 = 6837762ull, .more_0 = NIM_NIL}
  );
  RefArg_0_ref3e1grm1 X60Qx_87 = part_0_dectcgkg81((string_0_sysvq0asl){
    .bytes_0 = 6837762ull, .more_0 = NIM_NIL}
  , (&X60Qx_86));
  RefArg_0_ref3e1grm1 X60Qtmp_25 = X60Qx_83;
  RefArg_0_ref3e1grm1 X60Qtmp_26 = X60Qx_85;
  RefArg_0_ref3e1grm1 X60Qtmp_27 = X60Qx_87;
  seq_0_I0tuylb_ans73xenm X60Qx_88 = atQ_0_Iefitiq_deci2zzl5((X60Qt_0_IAarraySX52efX41rgX2e0X2eref3e1grm1S3_deci2zzl5){
    .a = {
      X60Qtmp_25, X60Qtmp_26, X60Qtmp_27}}
  );
  RefCase_0_ref3e1grm1 X60Qtmp_28 = c_2;
  seq_0_I0tuylb_ans73xenm X60Qtmp_29 = X60Qx_88;
  add_0_Iynujss1_deci2zzl5((&result_8), (Trial_0_deci2zzl5){
    .what_0 = (string_0_sysvq0asl){
      .bytes_0 = 7162260663915017470ull, .more_0 = (&strlit_0_I7890341757277967935_deci2zzl5)}
    , .c_0 = X60Qtmp_28, .got_0 = X60Qtmp_29, .complaint_0 = (string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}}
  );
  c_2 = caseOf_0_deci2zzl5((string_0_sysvq0asl){
    .bytes_0 = 7500034ull, .more_0 = NIM_NIL}
  , (string_0_sysvq0asl){
    .bytes_0 = 3271146467262297086ull, .more_0 = (&strlit_0_I424022492781700197_deci2zzl5)}
  );
  RefArray_0_ref3e1grm1 q_1 = answer_0_ref3e1grm1((&c_2), (string_0_sysvq0asl){
    .bytes_0 = 20737ull, .more_0 = NIM_NIL}
  );
  RefArray_0_ref3e1grm1 r_1 = answer_0_ref3e1grm1((&c_2), (string_0_sysvq0asl){
    .bytes_0 = 20993ull, .more_0 = NIM_NIL}
  );
  timesColumn_0_deci2zzl5((&q_1), IL64(4), -1.0);
  {
    {
      NI64* X60QxX60Qh_239;
      {
        seq_0_Iotb7mc_alg6wab0a* sX60Qh_247 = (&(*(&r_1)).shape_0);
        {
          if  ((!(IL64(1) < (*sX60Qh_247).len_0))) {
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
              X60QxX60Qh_239 = (&(*(&(*sX60Qh_247))).data_0[IL64(1)]);
              returnLabelX60Qh_254: ;}}
          returnLabelX60Qh_250: ;}}
      {
        NI64 X60QlfX60Qh_240 = IL64(0);
        NI64 X60QiiX60Qh_241 = X60QlfX60Qh_240;
        if  (X60QiiX60Qh_241 < (*X60QxX60Qh_239)) {
          while  (NIM_TRUE) {
            {
              {
                NI64 X60QiiX60Qh_242;
                {
                  RefArray_0_ref3e1grm1* aX60Qh_255 = (&(*(&r_1)));
                  {
                    NI64 X60QxX60Qh_259;
                    NB8 X60QxX60Qh_260 = isComplexDtype_0_ref3e1grm1((*aX60Qh_255).dtype_0);
                    if  (X60QxX60Qh_260) {
                      {
                        X60QxX60Qh_259 = IL64(2);}}
                    else {
                      {
                        X60QxX60Qh_259 = IL64(1);}}
                    ;
                    NI64 wX60Qh_261 = X60QxX60Qh_259;
                    NI64 X60QxX60Qh_262;
                    {
                      {
                        X60QxX60Qh_262 = (*aX60Qh_255).shape_0.len_0;
                        returnLabelX60Qh_267: ;}}
                    NI64* X60QxX60Qh_263;
                    {
                      seq_0_Iotb7mc_alg6wab0a* sX60Qh_268 = (&(*aX60Qh_255).shape_0);
                      NI64 iX60Qh_269 = ((NI64)(X60QxX60Qh_262 - IL64(1)));
                      {
                        if  ((!(iX60Qh_269 < (*sX60Qh_268).len_0))) {
                          panic_0_sysvq0asl((string_0_sysvq0asl){
                            .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
                          );}
                        ;
                        if  ((!(IL64(0) <= iX60Qh_269))) {
                          panic_0_sysvq0asl((string_0_sysvq0asl){
                            .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
                          );}
                        ;
                        {
                          {
                            X60QxX60Qh_263 = (&(*(&(*sX60Qh_268))).data_0[iX60Qh_269]);
                            returnLabelX60Qh_275: ;}}
                        returnLabelX60Qh_271: ;}}
                    X60QiiX60Qh_242 = ((NI64)(wX60Qh_261 * ((NI64)(((NI64)(IL64(4) * (*X60QxX60Qh_263))) + X60QiiX60Qh_241))));
                    returnLabelX60Qh_264: ;}}
                NF64* X60QiiX60Qh_243;
                {
                  seq_0_Izimvvd1_ans73xenm* sX60Qh_276 = (&(*(&r_1)).f_0);
                  {
                    if  ((!(X60QiiX60Qh_242 < (*sX60Qh_276).len_0))) {
                      panic_0_sysvq0asl((string_0_sysvq0asl){
                        .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
                      );}
                    ;
                    if  ((!(IL64(0) <= X60QiiX60Qh_242))) {
                      panic_0_sysvq0asl((string_0_sysvq0asl){
                        .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
                      );}
                    ;
                    {
                      {
                        X60QiiX60Qh_243 = (&(*(&(*sX60Qh_276))).data_0[X60QiiX60Qh_242]);
                        returnLabelX60Qh_283: ;}}
                    returnLabelX60Qh_279: ;}}
                {
                  seq_0_Izimvvd1_ans73xenm* sX60Qh_284 = (&(*(&r_1)).f_0);
                  NF64 elemX60Qh_286 = ((NF64)((*X60QiiX60Qh_243) * -1.0));
                  {
                    if  ((!(X60QiiX60Qh_242 < (*sX60Qh_284).len_0))) {
                      panic_0_sysvq0asl((string_0_sysvq0asl){
                        .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I254376287442003950_bufycwoyy1)}
                      );}
                    ;
                    if  ((!(IL64(0) <= X60QiiX60Qh_242))) {
                      panic_0_sysvq0asl((string_0_sysvq0asl){
                        .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I5800680306735620323_bufycwoyy1)}
                      );}
                    ;
                    {
                      {
                        (*sX60Qh_284).data_0[X60QiiX60Qh_242] = elemX60Qh_286;
                        returnLabelX60Qh_291: ;}}
                    returnLabelX60Qh_287: ;}}}
              X60QiiX60Qh_241 = ((NI64)(X60QiiX60Qh_241 + IL64(1)));}
            if (!(X60QiiX60Qh_241 < (*X60QxX60Qh_239))) break;}}
        ;
        X60QiiX60Qh_244: ;}
      XC2QXB4QlxX60Qh_245: ;
      returnLabelX60Qh_246: ;}}
  RefArg_0_ref3e1grm1 X60Qx_89 = part_0_dectcgkg81((string_0_sysvq0asl){
    .bytes_0 = 20737ull, .more_0 = NIM_NIL}
  , (&q_1));
  RefArg_0_ref3e1grm1 X60Qx_90 = part_0_dectcgkg81((string_0_sysvq0asl){
    .bytes_0 = 20993ull, .more_0 = NIM_NIL}
  , (&r_1));
  RefArg_0_ref3e1grm1 X60Qtmp_30 = X60Qx_89;
  RefArg_0_ref3e1grm1 X60Qtmp_31 = X60Qx_90;
  seq_0_I0tuylb_ans73xenm X60Qx_91 = atQ_0_Iplgkpa1_deci2zzl5((X60Qt_0_IAarraySX52efX41rgX2e0X2eref3e1grm1S2_deci2zzl5){
    .a = {
      X60Qtmp_30, X60Qtmp_31}}
  );
  RefCase_0_ref3e1grm1 X60Qtmp_32 = c_2;
  seq_0_I0tuylb_ans73xenm X60Qtmp_33 = X60Qx_91;
  add_0_Iynujss1_deci2zzl5((&result_8), (Trial_0_deci2zzl5){
    .what_0 = (string_0_sysvq0asl){
      .bytes_0 = 7887329548069528062ull, .more_0 = (&strlit_0_I11796858273927117915_deci2zzl5)}
    , .c_0 = X60Qtmp_32, .got_0 = X60Qtmp_33, .complaint_0 = (string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}}
  );
  c_2 = caseOf_0_deci2zzl5((string_0_sysvq0asl){
    .bytes_0 = 1734960387ull, .more_0 = NIM_NIL}
  , (string_0_sysvq0asl){
    .bytes_0 = 30803249600754182ull, .more_0 = NIM_NIL}
  );
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&v_0));
  v_0 = answer_0_ref3e1grm1((&c_2), (string_0_sysvq0asl){
    .bytes_0 = 7311152426888291838ull, .more_0 = (&strlit_0_I14535803620912907909_deci2zzl5)}
  );
  RefArray_0_ref3e1grm1 values_0 = answer_0_ref3e1grm1((&c_2), (string_0_sysvq0asl){
    .bytes_0 = 7022922050736580094ull, .more_0 = (&strlit_0_I2256239163249099293_deci2zzl5)}
  );
  NI64* X60Qx_92;
  {
    seq_0_Iotb7mc_alg6wab0a* sX60Qh_292 = (&v_0.shape_0);
    {
      if  ((!(IL64(0) < (*sX60Qh_292).len_0))) {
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
          X60Qx_92 = (&(*(&(*sX60Qh_292))).data_0[IL64(0)]);
          returnLabelX60Qh_299: ;}}
      returnLabelX60Qh_295: ;}}
  {
    NI64 X60Qlf_39 = IL64(0);
    NI64 X60Qii_139 = X60Qlf_39;
    if  (X60Qii_139 < (*X60Qx_92)) {
      while  (NIM_TRUE) {
        {
          {
            NI64 X60Qii_141;
            {
              {
                NI64 X60QxX60Qh_304;
                NB8 X60QxX60Qh_305 = isComplexDtype_0_ref3e1grm1((*(&v_0)).dtype_0);
                if  (X60QxX60Qh_305) {
                  {
                    X60QxX60Qh_304 = IL64(2);}}
                else {
                  {
                    X60QxX60Qh_304 = IL64(1);}}
                ;
                NI64 wX60Qh_306 = X60QxX60Qh_304;
                NI64 X60QxX60Qh_307;
                {
                  {
                    X60QxX60Qh_307 = (*(&v_0)).shape_0.len_0;
                    returnLabelX60Qh_312: ;}}
                NI64* X60QxX60Qh_308;
                {
                  seq_0_Iotb7mc_alg6wab0a* sX60Qh_313 = (&(*(&v_0)).shape_0);
                  NI64 iX60Qh_314 = ((NI64)(X60QxX60Qh_307 - IL64(1)));
                  {
                    if  ((!(iX60Qh_314 < (*sX60Qh_313).len_0))) {
                      panic_0_sysvq0asl((string_0_sysvq0asl){
                        .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
                      );}
                    ;
                    if  ((!(IL64(0) <= iX60Qh_314))) {
                      panic_0_sysvq0asl((string_0_sysvq0asl){
                        .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
                      );}
                    ;
                    {
                      {
                        X60QxX60Qh_308 = (&(*(&(*sX60Qh_313))).data_0[iX60Qh_314]);
                        returnLabelX60Qh_320: ;}}
                    returnLabelX60Qh_316: ;}}
                X60Qii_141 = ((NI64)(wX60Qh_306 * ((NI64)(((NI64)(X60Qii_139 * (*X60QxX60Qh_308))) + IL64(2)))));
                returnLabelX60Qh_309: ;}}
            NF64* X60Qii_142;
            {
              seq_0_Izimvvd1_ans73xenm* sX60Qh_321 = (&v_0.f_0);
              {
                if  ((!(X60Qii_141 < (*sX60Qh_321).len_0))) {
                  panic_0_sysvq0asl((string_0_sysvq0asl){
                    .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
                  );}
                ;
                if  ((!(IL64(0) <= X60Qii_141))) {
                  panic_0_sysvq0asl((string_0_sysvq0asl){
                    .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
                  );}
                ;
                {
                  {
                    X60Qii_142 = (&(*(&(*sX60Qh_321))).data_0[X60Qii_141]);
                    returnLabelX60Qh_328: ;}}
                returnLabelX60Qh_324: ;}}
            NF64 X60Qii_143 = (*X60Qii_142);
            NF64* X60Qii_144;
            {
              seq_0_Izimvvd1_ans73xenm* sX60Qh_329 = (&v_0.f_0);
              NI64 iX60Qh_330 = ((NI64)(X60Qii_141 + IL64(1)));
              {
                if  ((!(iX60Qh_330 < (*sX60Qh_329).len_0))) {
                  panic_0_sysvq0asl((string_0_sysvq0asl){
                    .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
                  );}
                ;
                if  ((!(IL64(0) <= iX60Qh_330))) {
                  panic_0_sysvq0asl((string_0_sysvq0asl){
                    .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
                  );}
                ;
                {
                  {
                    X60Qii_144 = (&(*(&(*sX60Qh_329))).data_0[iX60Qh_330]);
                    returnLabelX60Qh_336: ;}}
                returnLabelX60Qh_332: ;}}
            {
              seq_0_Izimvvd1_ans73xenm* sX60Qh_337 = (&v_0.f_0);
              NF64 elemX60Qh_339 = ((NF64)- (*X60Qii_144));
              {
                if  ((!(X60Qii_141 < (*sX60Qh_337).len_0))) {
                  panic_0_sysvq0asl((string_0_sysvq0asl){
                    .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I254376287442003950_bufycwoyy1)}
                  );}
                ;
                if  ((!(IL64(0) <= X60Qii_141))) {
                  panic_0_sysvq0asl((string_0_sysvq0asl){
                    .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I5800680306735620323_bufycwoyy1)}
                  );}
                ;
                {
                  {
                    (*sX60Qh_337).data_0[X60Qii_141] = elemX60Qh_339;
                    returnLabelX60Qh_344: ;}}
                returnLabelX60Qh_340: ;}}
            {
              seq_0_Izimvvd1_ans73xenm* sX60Qh_345 = (&v_0.f_0);
              NI64 iX60Qh_346 = ((NI64)(X60Qii_141 + IL64(1)));
              {
                if  ((!(iX60Qh_346 < (*sX60Qh_345).len_0))) {
                  panic_0_sysvq0asl((string_0_sysvq0asl){
                    .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I254376287442003950_bufycwoyy1)}
                  );}
                ;
                if  ((!(IL64(0) <= iX60Qh_346))) {
                  panic_0_sysvq0asl((string_0_sysvq0asl){
                    .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I5800680306735620323_bufycwoyy1)}
                  );}
                ;
                {
                  {
                    (*sX60Qh_345).data_0[iX60Qh_346] = X60Qii_143;
                    returnLabelX60Qh_352: ;}}
                returnLabelX60Qh_348: ;}}}
          X60Qii_139 = ((NI64)(X60Qii_139 + IL64(1)));}
        if (!(X60Qii_139 < (*X60Qx_92))) break;}}
    ;
    X60Qii_140: ;}
  XC2QXB4Qlx_3: ;
  RefArg_0_ref3e1grm1 X60Qx_95 = part_0_dectcgkg81((string_0_sysvq0asl){
    .bytes_0 = 7022922050736580094ull, .more_0 = (&strlit_0_I2256239163249099293_deci2zzl5)}
  , (&values_0));
  RefArg_0_ref3e1grm1 X60Qx_96 = part_0_dectcgkg81((string_0_sysvq0asl){
    .bytes_0 = 7311152426888291838ull, .more_0 = (&strlit_0_I14535803620912907909_deci2zzl5)}
  , (&v_0));
  RefArg_0_ref3e1grm1 X60Qtmp_34 = X60Qx_95;
  RefArg_0_ref3e1grm1 X60Qtmp_35 = X60Qx_96;
  seq_0_I0tuylb_ans73xenm X60Qx_97 = atQ_0_Iplgkpa1_deci2zzl5((X60Qt_0_IAarraySX52efX41rgX2e0X2eref3e1grm1S2_deci2zzl5){
    .a = {
      X60Qtmp_34, X60Qtmp_35}}
  );
  seq_0_I0tuylb_ans73xenm X60Qtmp_36 = X60Qx_97;
  RefCase_0_ref3e1grm1 X60Qxc_0 = eQdupQ_SX52efX43aseX2e0X2eref3e1grm1_0_ref3e1grm1((&c_2));
  add_0_Iynujss1_deci2zzl5((&result_8), (Trial_0_deci2zzl5){
    .what_0 = (string_0_sysvq0asl){
      .bytes_0 = 7813865678659674622ull, .more_0 = (&strlit_0_I9250917293712688507_deci2zzl5)}
    , .c_0 = X60Qxc_0, .got_0 = X60Qtmp_36, .complaint_0 = (string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}}
  );
  {
    NI64 X60Qlf_41 = IL64(0);
    NI64 X60Qlf_42 = IL64(1);
    NI64 X60Qii_145 = X60Qlf_41;
    if  (X60Qii_145 <= X60Qlf_42) {
      while  (NIM_TRUE) {
        {
          {
            NF64* X60Qii_147;
            {
              seq_0_Izimvvd1_ans73xenm* sX60Qh_353 = (&values_0.f_0);
              NI64 iX60Qh_354 = ((NI64)(IL64(2) + X60Qii_145));
              {
                if  ((!(iX60Qh_354 < (*sX60Qh_353).len_0))) {
                  panic_0_sysvq0asl((string_0_sysvq0asl){
                    .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
                  );}
                ;
                if  ((!(IL64(0) <= iX60Qh_354))) {
                  panic_0_sysvq0asl((string_0_sysvq0asl){
                    .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
                  );}
                ;
                {
                  {
                    X60Qii_147 = (&(*(&(*sX60Qh_353))).data_0[iX60Qh_354]);
                    returnLabelX60Qh_360: ;}}
                returnLabelX60Qh_356: ;}}
            NF64 X60Qii_148 = (*X60Qii_147);
            NF64* X60Qii_149 = getQ_8_Icpmxdm_ans73xenm((&values_0.f_0), ((NI64)(IL64(8) + X60Qii_145)));
            putQ_8_I2kr6wk1_con0ljxz8((&values_0.f_0), ((NI64)(IL64(2) + X60Qii_145)), (*X60Qii_149));
            putQ_8_I2kr6wk1_con0ljxz8((&values_0.f_0), ((NI64)(IL64(8) + X60Qii_145)), X60Qii_148);
            NI64* X60Qii_150 = getQ_8_Ii9b88k_ans73xenm((&v_0.shape_0), IL64(0));
            {
              NI64 X60Qlf_44 = IL64(0);
              NI64 X60Qii_160 = X60Qlf_44;
              if  (X60Qii_160 < (*X60Qii_150)) {
                while  (NIM_TRUE) {
                  {
                    {
                      NI64 X60Qii_162 = place_0_deci2zzl5((&v_0), X60Qii_160, IL64(1));
                      NF64* X60Qii_163 = getQ_8_Icpmxdm_ans73xenm((&v_0.f_0), ((NI64)(X60Qii_162 + X60Qii_145)));
                      NF64 X60Qii_164 = (*X60Qii_163);
                      NI64 X60Qii_165 = place_0_deci2zzl5((&v_0), X60Qii_160, IL64(1));
                      NI64 X60Qii_166 = place_0_deci2zzl5((&v_0), X60Qii_160, IL64(4));
                      NF64* X60Qii_167 = getQ_8_Icpmxdm_ans73xenm((&v_0.f_0), ((NI64)(X60Qii_166 + X60Qii_145)));
                      putQ_8_I2kr6wk1_con0ljxz8((&v_0.f_0), ((NI64)(X60Qii_165 + X60Qii_145)), (*X60Qii_167));
                      NI64 X60Qii_168 = place_0_deci2zzl5((&v_0), X60Qii_160, IL64(4));
                      putQ_8_I2kr6wk1_con0ljxz8((&v_0.f_0), ((NI64)(X60Qii_168 + X60Qii_145)), X60Qii_164);}
                    X60Qii_160 = ((NI64)(X60Qii_160 + IL64(1)));}
                  if (!(X60Qii_160 < (*X60Qii_150))) break;}}
              ;
              X60Qii_161: ;}
            X60Qii_159: ;}
          X60Qii_145 = ((NI64)(X60Qii_145 + IL64(1)));}
        if (!(X60Qii_145 <= X60Qlf_42)) break;}}
    ;
    X60Qii_146: ;}
  XC2QXB4Qlx_5: ;
  RefArg_0_ref3e1grm1 X60Qx_107 = part_0_dectcgkg81((string_0_sysvq0asl){
    .bytes_0 = 7022922050736580094ull, .more_0 = (&strlit_0_I2256239163249099293_deci2zzl5)}
  , (&values_0));
  RefArg_0_ref3e1grm1 X60Qx_108 = part_0_dectcgkg81((string_0_sysvq0asl){
    .bytes_0 = 7311152426888291838ull, .more_0 = (&strlit_0_I14535803620912907909_deci2zzl5)}
  , (&v_0));
  RefArg_0_ref3e1grm1 X60Qtmp_37 = X60Qx_107;
  RefArg_0_ref3e1grm1 X60Qtmp_38 = X60Qx_108;
  seq_0_I0tuylb_ans73xenm X60Qx_109 = atQ_0_Iplgkpa1_deci2zzl5((X60Qt_0_IAarraySX52efX41rgX2e0X2eref3e1grm1S2_deci2zzl5){
    .a = {
      X60Qtmp_37, X60Qtmp_38}}
  );
  RefCase_0_ref3e1grm1 X60Qtmp_39 = c_2;
  seq_0_I0tuylb_ans73xenm X60Qtmp_40 = X60Qx_109;
  add_0_Iynujss1_deci2zzl5((&result_8), (Trial_0_deci2zzl5){
    .what_0 = (string_0_sysvq0asl){
      .bytes_0 = 7593473731165975806ull, .more_0 = (&strlit_0_I13090569054880252004_deci2zzl5)}
    , .c_0 = X60Qtmp_39, .got_0 = X60Qtmp_40, .complaint_0 = (string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}}
  );
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&values_0));
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&r_1));
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&q_1));
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_86));
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_84));
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_79));
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&vh_0));
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&u_0));
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_74));
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_70));
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_66));
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&v_0));
  return result_8;}
seq_0_I2itfz61_deci2zzl5 wrongAnswers_0_deci2zzl5(void){
  seq_0_I2itfz61_deci2zzl5 result_10;
  {
    {
      (*(&result_10)).len_0 = IL64(0);
      (*(&result_10)).data_0 = NIM_NIL;
      returnLabelX60Qh_362: ;}}
  {
    {
      result_10 = (seq_0_I2itfz61_deci2zzl5){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_368: ;}}
  RefCase_0_ref3e1grm1 c_3 = caseOf_0_deci2zzl5((string_0_sysvq0asl){
    .bytes_0 = 448411559172ull, .more_0 = NIM_NIL}
  , (string_0_sysvq0asl){
    .bytes_0 = 30803249600754182ull, .more_0 = NIM_NIL}
  );
  RefArray_0_ref3e1grm1 values_1 = answer_0_ref3e1grm1((&c_3), (string_0_sysvq0asl){
    .bytes_0 = 7022922050736580094ull, .more_0 = (&strlit_0_I2256239163249099293_deci2zzl5)}
  );
  RefArray_0_ref3e1grm1 vectors_0 = answer_0_ref3e1grm1((&c_3), (string_0_sysvq0asl){
    .bytes_0 = 7311152426888291838ull, .more_0 = (&strlit_0_I14535803620912907909_deci2zzl5)}
  );
  NI64 n_1;
  {
    {
      n_1 = values_1.f_0.len_0;
      returnLabelX60Qh_378: ;}}
  RefArg_0_ref3e1grm1 X60Qx_110 = part_0_dectcgkg81((string_0_sysvq0asl){
    .bytes_0 = 7022922050736580094ull, .more_0 = (&strlit_0_I2256239163249099293_deci2zzl5)}
  , (&values_1));
  RefArray_0_ref3e1grm1 X60Qx_111 = transposed_0_deci2zzl5((&vectors_0));
  RefArg_0_ref3e1grm1 X60Qx_112 = part_0_dectcgkg81((string_0_sysvq0asl){
    .bytes_0 = 7311152426888291838ull, .more_0 = (&strlit_0_I14535803620912907909_deci2zzl5)}
  , (&X60Qx_111));
  RefArg_0_ref3e1grm1 X60Qtmp_41 = X60Qx_110;
  RefArg_0_ref3e1grm1 X60Qtmp_42 = X60Qx_112;
  seq_0_I0tuylb_ans73xenm X60Qx_113 = atQ_0_Iplgkpa1_deci2zzl5((X60Qt_0_IAarraySX52efX41rgX2e0X2eref3e1grm1S2_deci2zzl5){
    .a = {
      X60Qtmp_41, X60Qtmp_42}}
  );
  seq_0_I0tuylb_ans73xenm X60Qtmp_43 = X60Qx_113;
  RefCase_0_ref3e1grm1 X60Qxc_1 = eQdupQ_SX52efX43aseX2e0X2eref3e1grm1_0_ref3e1grm1((&c_3));
  string_0_sysvq0asl X60Qxc_2 = nimStrDup(back_0_deci2zzl5);
  add_0_Iynujss1_deci2zzl5((&result_10), (Trial_0_deci2zzl5){
    .what_0 = (string_0_sysvq0asl){
      .bytes_0 = 7162260663915017470ull, .more_0 = (&strlit_0_I9763930537379321481_deci2zzl5)}
    , .c_0 = X60Qxc_1, .got_0 = X60Qtmp_43, .complaint_0 = X60Qxc_2}
  );
  RefArray_0_ref3e1grm1 w_1 = eQdupQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&values_1));
  RefArray_0_ref3e1grm1 v_1 = eQdupQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&vectors_0));
  {
    NI64 X60Qlf_46 = IL64(0);
    NI64 X60Qii_169 = X60Qlf_46;
    if  (X60Qii_169 < n_1) {
      while  (NIM_TRUE) {
        {
          {
            NF64* X60Qii_171;
            {
              {
                X60Qii_171 = (&(*(&w_1.f_0)).data_0[X60Qii_169]);
                returnLabelX60Qh_382: ;}}
            {
              seq_0_Izimvvd1_ans73xenm* sX60QbX60Qh_383 = (&w_1.f_0);
              NF64 elemX60QbX60Qh_385 = ((NF64)((*X60Qii_171) * 1.00000001));
              {
                (*sX60QbX60Qh_383).data_0[X60Qii_169] = elemX60QbX60Qh_385;
                returnLabelX60Qh_386: ;}}}
          X60Qii_169 = ((NI64)(X60Qii_169 + IL64(1)));}
        if (!(X60Qii_169 < n_1)) break;}}
    ;
    X60Qii_170: ;}
  XC2QXB4Qlx_1: ;
  RefArg_0_ref3e1grm1 X60Qx_115 = part_0_dectcgkg81((string_0_sysvq0asl){
    .bytes_0 = 7022922050736580094ull, .more_0 = (&strlit_0_I2256239163249099293_deci2zzl5)}
  , (&w_1));
  RefArg_0_ref3e1grm1 X60Qx_116 = part_0_dectcgkg81((string_0_sysvq0asl){
    .bytes_0 = 7311152426888291838ull, .more_0 = (&strlit_0_I14535803620912907909_deci2zzl5)}
  , (&vectors_0));
  RefArg_0_ref3e1grm1 X60Qtmp_44 = X60Qx_115;
  RefArg_0_ref3e1grm1 X60Qtmp_45 = X60Qx_116;
  seq_0_I0tuylb_ans73xenm X60Qx_117 = atQ_0_Iplgkpa1_deci2zzl5((X60Qt_0_IAarraySX52efX41rgX2e0X2eref3e1grm1S2_deci2zzl5){
    .a = {
      X60Qtmp_44, X60Qtmp_45}}
  );
  seq_0_I0tuylb_ans73xenm X60Qtmp_46 = X60Qx_117;
  RefCase_0_ref3e1grm1 X60Qxc_3 = eQdupQ_SX52efX43aseX2e0X2eref3e1grm1_0_ref3e1grm1((&c_3));
  add_0_Iynujss1_deci2zzl5((&result_10), (Trial_0_deci2zzl5){
    .what_0 = (string_0_sysvq0asl){
      .bytes_0 = 2338324186539325182ull, .more_0 = (&strlit_0_I2656786230704690385_deci2zzl5)}
    , .c_0 = X60Qxc_3, .got_0 = X60Qtmp_46, .complaint_0 = (string_0_sysvq0asl){
      .bytes_0 = 7809653110349526270ull, .more_0 = (&strlit_0_I11917879645440521488_deci2zzl5)}}
  );
  NI64 X60Qx_118;
  {
    {
      X60Qx_118 = v_1.f_0.len_0;
      returnLabelX60Qh_389: ;}}
  {
    NI64 X60Qlf_48 = IL64(0);
    NI64 X60Qii_172 = X60Qlf_48;
    if  (X60Qii_172 < X60Qx_118) {
      while  (NIM_TRUE) {
        {
          {
            NF64* X60Qii_174;
            {
              {
                X60Qii_174 = (&(*(&v_1.f_0)).data_0[X60Qii_172]);
                returnLabelX60Qh_393: ;}}
            {
              seq_0_Izimvvd1_ans73xenm* sX60QbX60Qh_394 = (&v_1.f_0);
              NF64 elemX60QbX60Qh_396 = ((NF64)(((NF64)((*X60Qii_174) + 134217728.0)) - 134217728.0));
              {
                (*sX60QbX60Qh_394).data_0[X60Qii_172] = elemX60QbX60Qh_396;
                returnLabelX60Qh_397: ;}}}
          X60Qii_172 = ((NI64)(X60Qii_172 + IL64(1)));}
        if (!(X60Qii_172 < X60Qx_118)) break;}}
    ;
    X60Qii_173: ;}
  XC2QXB4Qlx_3: ;
  RefArg_0_ref3e1grm1 X60Qx_120 = part_0_dectcgkg81((string_0_sysvq0asl){
    .bytes_0 = 7022922050736580094ull, .more_0 = (&strlit_0_I2256239163249099293_deci2zzl5)}
  , (&values_1));
  RefArg_0_ref3e1grm1 X60Qx_121 = part_0_dectcgkg81((string_0_sysvq0asl){
    .bytes_0 = 7311152426888291838ull, .more_0 = (&strlit_0_I14535803620912907909_deci2zzl5)}
  , (&v_1));
  RefArg_0_ref3e1grm1 X60Qtmp_47 = X60Qx_120;
  RefArg_0_ref3e1grm1 X60Qtmp_48 = X60Qx_121;
  seq_0_I0tuylb_ans73xenm X60Qx_122 = atQ_0_Iplgkpa1_deci2zzl5((X60Qt_0_IAarraySX52efX41rgX2e0X2eref3e1grm1S2_deci2zzl5){
    .a = {
      X60Qtmp_47, X60Qtmp_48}}
  );
  seq_0_I0tuylb_ans73xenm X60Qtmp_49 = X60Qx_122;
  RefCase_0_ref3e1grm1 X60Qxc_4 = eQdupQ_SX52efX43aseX2e0X2eref3e1grm1_0_ref3e1grm1((&c_3));
  string_0_sysvq0asl X60Qxc_5 = nimStrDup(square_0_deci2zzl5);
  add_0_Iynujss1_deci2zzl5((&result_10), (Trial_0_deci2zzl5){
    .what_0 = (string_0_sysvq0asl){
      .bytes_0 = 8318834007381210878ull, .more_0 = (&strlit_0_I12358318695344743334_deci2zzl5)}
    , .c_0 = X60Qxc_4, .got_0 = X60Qtmp_49, .complaint_0 = X60Qxc_5}
  );
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&w_1));
  w_1 = eQdupQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&values_1));
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&v_1));
  v_1 = vectors_0;
  NF64* X60Qx_123;
  {
    seq_0_Izimvvd1_ans73xenm* sX60Qh_398 = (&values_1.f_0);
    {
      if  ((!(IL64(1) < (*sX60Qh_398).len_0))) {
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
          X60Qx_123 = (&(*(&(*sX60Qh_398))).data_0[IL64(1)]);
          returnLabelX60Qh_405: ;}}
      returnLabelX60Qh_401: ;}}
  {
    seq_0_Izimvvd1_ans73xenm* sX60Qh_406 = (&w_1.f_0);
    NF64 elemX60Qh_408 = (*X60Qx_123);
    {
      if  ((!(IL64(0) < (*sX60Qh_406).len_0))) {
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
          (*sX60Qh_406).data_0[IL64(0)] = elemX60Qh_408;
          returnLabelX60Qh_413: ;}}
      returnLabelX60Qh_409: ;}}
  NF64* X60Qx_124;
  {
    seq_0_Izimvvd1_ans73xenm* sX60Qh_414 = (&values_1.f_0);
    {
      if  ((!(IL64(0) < (*sX60Qh_414).len_0))) {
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
          X60Qx_124 = (&(*(&(*sX60Qh_414))).data_0[IL64(0)]);
          returnLabelX60Qh_421: ;}}
      returnLabelX60Qh_417: ;}}
  {
    seq_0_Izimvvd1_ans73xenm* sX60Qh_422 = (&w_1.f_0);
    NF64 elemX60Qh_424 = (*X60Qx_124);
    {
      if  ((!(IL64(1) < (*sX60Qh_422).len_0))) {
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
          (*sX60Qh_422).data_0[IL64(1)] = elemX60Qh_424;
          returnLabelX60Qh_429: ;}}
      returnLabelX60Qh_425: ;}}
  {
    {
      NI64* X60QxX60Qh_433;
      {
        seq_0_Iotb7mc_alg6wab0a* sX60Qh_446 = (&(*(&v_1)).shape_0);
        {
          if  ((!(IL64(0) < (*sX60Qh_446).len_0))) {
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
              X60QxX60Qh_433 = (&(*(&(*sX60Qh_446))).data_0[IL64(0)]);
              returnLabelX60Qh_453: ;}}
          returnLabelX60Qh_449: ;}}
      {
        NI64 X60QlfX60Qh_434 = IL64(0);
        NI64 X60QiiX60Qh_435 = X60QlfX60Qh_434;
        if  (X60QiiX60Qh_435 < (*X60QxX60Qh_433)) {
          while  (NIM_TRUE) {
            {
              {
                NI64 X60QiiX60Qh_436;
                {
                  RefArray_0_ref3e1grm1* aX60Qh_454 = (&(*(&v_1)));
                  {
                    NI64 X60QxX60Qh_458;
                    NB8 X60QxX60Qh_459 = isComplexDtype_0_ref3e1grm1((*aX60Qh_454).dtype_0);
                    if  (X60QxX60Qh_459) {
                      {
                        X60QxX60Qh_458 = IL64(2);}}
                    else {
                      {
                        X60QxX60Qh_458 = IL64(1);}}
                    ;
                    NI64 wX60Qh_460 = X60QxX60Qh_458;
                    NI64 X60QxX60Qh_461;
                    {
                      {
                        X60QxX60Qh_461 = (*aX60Qh_454).shape_0.len_0;
                        returnLabelX60Qh_466: ;}}
                    NI64* X60QxX60Qh_462;
                    {
                      seq_0_Iotb7mc_alg6wab0a* sX60Qh_467 = (&(*aX60Qh_454).shape_0);
                      NI64 iX60Qh_468 = ((NI64)(X60QxX60Qh_461 - IL64(1)));
                      {
                        if  ((!(iX60Qh_468 < (*sX60Qh_467).len_0))) {
                          panic_0_sysvq0asl((string_0_sysvq0asl){
                            .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
                          );}
                        ;
                        if  ((!(IL64(0) <= iX60Qh_468))) {
                          panic_0_sysvq0asl((string_0_sysvq0asl){
                            .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
                          );}
                        ;
                        {
                          {
                            X60QxX60Qh_462 = (&(*(&(*sX60Qh_467))).data_0[iX60Qh_468]);
                            returnLabelX60Qh_474: ;}}
                        returnLabelX60Qh_470: ;}}
                    X60QiiX60Qh_436 = ((NI64)(wX60Qh_460 * ((NI64)(((NI64)(X60QiiX60Qh_435 * (*X60QxX60Qh_462))) + IL64(0)))));
                    returnLabelX60Qh_463: ;}}
                NF64* X60QiiX60Qh_437;
                {
                  seq_0_Izimvvd1_ans73xenm* sX60Qh_475 = (&(*(&v_1)).f_0);
                  {
                    if  ((!(X60QiiX60Qh_436 < (*sX60Qh_475).len_0))) {
                      panic_0_sysvq0asl((string_0_sysvq0asl){
                        .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
                      );}
                    ;
                    if  ((!(IL64(0) <= X60QiiX60Qh_436))) {
                      panic_0_sysvq0asl((string_0_sysvq0asl){
                        .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
                      );}
                    ;
                    {
                      {
                        X60QiiX60Qh_437 = (&(*(&(*sX60Qh_475))).data_0[X60QiiX60Qh_436]);
                        returnLabelX60Qh_482: ;}}
                    returnLabelX60Qh_478: ;}}
                NF64 X60QiiX60Qh_438 = (*X60QiiX60Qh_437);
                NI64 X60QiiX60Qh_439;
                {
                  RefArray_0_ref3e1grm1* aX60Qh_483 = (&(*(&v_1)));
                  {
                    NI64 X60QxX60Qh_487;
                    NB8 X60QxX60Qh_488 = isComplexDtype_0_ref3e1grm1((*aX60Qh_483).dtype_0);
                    if  (X60QxX60Qh_488) {
                      {
                        X60QxX60Qh_487 = IL64(2);}}
                    else {
                      {
                        X60QxX60Qh_487 = IL64(1);}}
                    ;
                    NI64 wX60Qh_489 = X60QxX60Qh_487;
                    NI64 X60QxX60Qh_490;
                    {
                      {
                        X60QxX60Qh_490 = (*aX60Qh_483).shape_0.len_0;
                        returnLabelX60Qh_495: ;}}
                    NI64* X60QxX60Qh_491;
                    {
                      seq_0_Iotb7mc_alg6wab0a* sX60Qh_496 = (&(*aX60Qh_483).shape_0);
                      NI64 iX60Qh_497 = ((NI64)(X60QxX60Qh_490 - IL64(1)));
                      {
                        if  ((!(iX60Qh_497 < (*sX60Qh_496).len_0))) {
                          panic_0_sysvq0asl((string_0_sysvq0asl){
                            .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
                          );}
                        ;
                        if  ((!(IL64(0) <= iX60Qh_497))) {
                          panic_0_sysvq0asl((string_0_sysvq0asl){
                            .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
                          );}
                        ;
                        {
                          {
                            X60QxX60Qh_491 = (&(*(&(*sX60Qh_496))).data_0[iX60Qh_497]);
                            returnLabelX60Qh_503: ;}}
                        returnLabelX60Qh_499: ;}}
                    X60QiiX60Qh_439 = ((NI64)(wX60Qh_489 * ((NI64)(((NI64)(X60QiiX60Qh_435 * (*X60QxX60Qh_491))) + IL64(0)))));
                    returnLabelX60Qh_492: ;}}
                NI64 X60QiiX60Qh_440;
                {
                  RefArray_0_ref3e1grm1* aX60Qh_504 = (&(*(&v_1)));
                  {
                    NI64 X60QxX60Qh_508;
                    NB8 X60QxX60Qh_509 = isComplexDtype_0_ref3e1grm1((*aX60Qh_504).dtype_0);
                    if  (X60QxX60Qh_509) {
                      {
                        X60QxX60Qh_508 = IL64(2);}}
                    else {
                      {
                        X60QxX60Qh_508 = IL64(1);}}
                    ;
                    NI64 wX60Qh_510 = X60QxX60Qh_508;
                    NI64 X60QxX60Qh_511;
                    {
                      {
                        X60QxX60Qh_511 = (*aX60Qh_504).shape_0.len_0;
                        returnLabelX60Qh_516: ;}}
                    NI64* X60QxX60Qh_512;
                    {
                      seq_0_Iotb7mc_alg6wab0a* sX60Qh_517 = (&(*aX60Qh_504).shape_0);
                      NI64 iX60Qh_518 = ((NI64)(X60QxX60Qh_511 - IL64(1)));
                      {
                        if  ((!(iX60Qh_518 < (*sX60Qh_517).len_0))) {
                          panic_0_sysvq0asl((string_0_sysvq0asl){
                            .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
                          );}
                        ;
                        if  ((!(IL64(0) <= iX60Qh_518))) {
                          panic_0_sysvq0asl((string_0_sysvq0asl){
                            .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
                          );}
                        ;
                        {
                          {
                            X60QxX60Qh_512 = (&(*(&(*sX60Qh_517))).data_0[iX60Qh_518]);
                            returnLabelX60Qh_524: ;}}
                        returnLabelX60Qh_520: ;}}
                    X60QiiX60Qh_440 = ((NI64)(wX60Qh_510 * ((NI64)(((NI64)(X60QiiX60Qh_435 * (*X60QxX60Qh_512))) + IL64(1)))));
                    returnLabelX60Qh_513: ;}}
                NF64* X60QiiX60Qh_441;
                {
                  seq_0_Izimvvd1_ans73xenm* sX60Qh_525 = (&(*(&v_1)).f_0);
                  {
                    if  ((!(X60QiiX60Qh_440 < (*sX60Qh_525).len_0))) {
                      panic_0_sysvq0asl((string_0_sysvq0asl){
                        .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
                      );}
                    ;
                    if  ((!(IL64(0) <= X60QiiX60Qh_440))) {
                      panic_0_sysvq0asl((string_0_sysvq0asl){
                        .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
                      );}
                    ;
                    {
                      {
                        X60QiiX60Qh_441 = (&(*(&(*sX60Qh_525))).data_0[X60QiiX60Qh_440]);
                        returnLabelX60Qh_532: ;}}
                    returnLabelX60Qh_528: ;}}
                {
                  seq_0_Izimvvd1_ans73xenm* sX60Qh_533 = (&(*(&v_1)).f_0);
                  NF64 elemX60Qh_535 = (*X60QiiX60Qh_441);
                  {
                    if  ((!(X60QiiX60Qh_439 < (*sX60Qh_533).len_0))) {
                      panic_0_sysvq0asl((string_0_sysvq0asl){
                        .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I254376287442003950_bufycwoyy1)}
                      );}
                    ;
                    if  ((!(IL64(0) <= X60QiiX60Qh_439))) {
                      panic_0_sysvq0asl((string_0_sysvq0asl){
                        .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I5800680306735620323_bufycwoyy1)}
                      );}
                    ;
                    {
                      {
                        (*sX60Qh_533).data_0[X60QiiX60Qh_439] = elemX60Qh_535;
                        returnLabelX60Qh_540: ;}}
                    returnLabelX60Qh_536: ;}}
                NI64 X60QiiX60Qh_442;
                {
                  RefArray_0_ref3e1grm1* aX60Qh_541 = (&(*(&v_1)));
                  {
                    NI64 X60QxX60Qh_545;
                    NB8 X60QxX60Qh_546 = isComplexDtype_0_ref3e1grm1((*aX60Qh_541).dtype_0);
                    if  (X60QxX60Qh_546) {
                      {
                        X60QxX60Qh_545 = IL64(2);}}
                    else {
                      {
                        X60QxX60Qh_545 = IL64(1);}}
                    ;
                    NI64 wX60Qh_547 = X60QxX60Qh_545;
                    NI64 X60QxX60Qh_548;
                    {
                      {
                        X60QxX60Qh_548 = (*aX60Qh_541).shape_0.len_0;
                        returnLabelX60Qh_553: ;}}
                    NI64* X60QxX60Qh_549;
                    {
                      seq_0_Iotb7mc_alg6wab0a* sX60Qh_554 = (&(*aX60Qh_541).shape_0);
                      NI64 iX60Qh_555 = ((NI64)(X60QxX60Qh_548 - IL64(1)));
                      {
                        if  ((!(iX60Qh_555 < (*sX60Qh_554).len_0))) {
                          panic_0_sysvq0asl((string_0_sysvq0asl){
                            .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
                          );}
                        ;
                        if  ((!(IL64(0) <= iX60Qh_555))) {
                          panic_0_sysvq0asl((string_0_sysvq0asl){
                            .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
                          );}
                        ;
                        {
                          {
                            X60QxX60Qh_549 = (&(*(&(*sX60Qh_554))).data_0[iX60Qh_555]);
                            returnLabelX60Qh_561: ;}}
                        returnLabelX60Qh_557: ;}}
                    X60QiiX60Qh_442 = ((NI64)(wX60Qh_547 * ((NI64)(((NI64)(X60QiiX60Qh_435 * (*X60QxX60Qh_549))) + IL64(1)))));
                    returnLabelX60Qh_550: ;}}
                {
                  seq_0_Izimvvd1_ans73xenm* sX60Qh_562 = (&(*(&v_1)).f_0);
                  {
                    if  ((!(X60QiiX60Qh_442 < (*sX60Qh_562).len_0))) {
                      panic_0_sysvq0asl((string_0_sysvq0asl){
                        .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I254376287442003950_bufycwoyy1)}
                      );}
                    ;
                    if  ((!(IL64(0) <= X60QiiX60Qh_442))) {
                      panic_0_sysvq0asl((string_0_sysvq0asl){
                        .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I5800680306735620323_bufycwoyy1)}
                      );}
                    ;
                    {
                      {
                        (*sX60Qh_562).data_0[X60QiiX60Qh_442] = X60QiiX60Qh_438;
                        returnLabelX60Qh_569: ;}}
                    returnLabelX60Qh_565: ;}}}
              X60QiiX60Qh_435 = ((NI64)(X60QiiX60Qh_435 + IL64(1)));}
            if (!(X60QiiX60Qh_435 < (*X60QxX60Qh_433))) break;}}
        ;
        X60QiiX60Qh_443: ;}
      XC2QXB4QlxX60Qh_444: ;
      returnLabelX60Qh_445: ;}}
  RefArg_0_ref3e1grm1 X60Qx_125 = part_0_dectcgkg81((string_0_sysvq0asl){
    .bytes_0 = 7022922050736580094ull, .more_0 = (&strlit_0_I2256239163249099293_deci2zzl5)}
  , (&w_1));
  RefArg_0_ref3e1grm1 X60Qx_126 = part_0_dectcgkg81((string_0_sysvq0asl){
    .bytes_0 = 7311152426888291838ull, .more_0 = (&strlit_0_I14535803620912907909_deci2zzl5)}
  , (&v_1));
  RefArg_0_ref3e1grm1 X60Qtmp_50 = X60Qx_125;
  RefArg_0_ref3e1grm1 X60Qtmp_51 = X60Qx_126;
  seq_0_I0tuylb_ans73xenm X60Qx_127 = atQ_0_Iplgkpa1_deci2zzl5((X60Qt_0_IAarraySX52efX41rgX2e0X2eref3e1grm1S2_deci2zzl5){
    .a = {
      X60Qtmp_50, X60Qtmp_51}}
  );
  RefCase_0_ref3e1grm1 X60Qtmp_52 = c_3;
  seq_0_I0tuylb_ans73xenm X60Qtmp_53 = X60Qx_127;
  add_0_Iynujss1_deci2zzl5((&result_10), (Trial_0_deci2zzl5){
    .what_0 = (string_0_sysvq0asl){
      .bytes_0 = 7593473731334731006ull, .more_0 = (&strlit_0_I15130312693670141525_deci2zzl5)}
    , .c_0 = X60Qtmp_52, .got_0 = X60Qtmp_53, .complaint_0 = (string_0_sysvq0asl){
      .bytes_0 = 7809653110349526270ull, .more_0 = (&strlit_0_I10475228618632964034_deci2zzl5)}}
  );
  c_3 = caseOf_0_deci2zzl5((string_0_sysvq0asl){
    .bytes_0 = 448411559172ull, .more_0 = NIM_NIL}
  , (string_0_sysvq0asl){
    .bytes_0 = 7021161741327889150ull, .more_0 = (&strlit_0_I1616027632980311299_deci2zzl5)}
  );
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&v_1));
  v_1 = answer_0_ref3e1grm1((&c_3), (string_0_sysvq0asl){
    .bytes_0 = 7311152426888291838ull, .more_0 = (&strlit_0_I14535803620912907909_deci2zzl5)}
  );
  NI64* X60Qx_128;
  {
    seq_0_Iotb7mc_alg6wab0a* sX60Qh_570 = (&v_1.shape_0);
    {
      if  ((!(IL64(0) < (*sX60Qh_570).len_0))) {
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
          X60Qx_128 = (&(*(&(*sX60Qh_570))).data_0[IL64(0)]);
          returnLabelX60Qh_577: ;}}
      returnLabelX60Qh_573: ;}}
  {
    NI64 X60Qlf_50 = IL64(0);
    NI64 X60Qii_175 = X60Qlf_50;
    if  (X60Qii_175 < (*X60Qx_128)) {
      while  (NIM_TRUE) {
        {
          {
            NI64 X60Qii_177;
            {
              {
                NI64 X60QxX60Qh_582;
                NB8 X60QxX60Qh_583 = isComplexDtype_0_ref3e1grm1((*(&v_1)).dtype_0);
                if  (X60QxX60Qh_583) {
                  {
                    X60QxX60Qh_582 = IL64(2);}}
                else {
                  {
                    X60QxX60Qh_582 = IL64(1);}}
                ;
                NI64 wX60Qh_584 = X60QxX60Qh_582;
                NI64 X60QxX60Qh_585;
                {
                  {
                    X60QxX60Qh_585 = (*(&v_1)).shape_0.len_0;
                    returnLabelX60Qh_590: ;}}
                NI64* X60QxX60Qh_586;
                {
                  seq_0_Iotb7mc_alg6wab0a* sX60Qh_591 = (&(*(&v_1)).shape_0);
                  NI64 iX60Qh_592 = ((NI64)(X60QxX60Qh_585 - IL64(1)));
                  {
                    if  ((!(iX60Qh_592 < (*sX60Qh_591).len_0))) {
                      panic_0_sysvq0asl((string_0_sysvq0asl){
                        .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
                      );}
                    ;
                    if  ((!(IL64(0) <= iX60Qh_592))) {
                      panic_0_sysvq0asl((string_0_sysvq0asl){
                        .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
                      );}
                    ;
                    {
                      {
                        X60QxX60Qh_586 = (&(*(&(*sX60Qh_591))).data_0[iX60Qh_592]);
                        returnLabelX60Qh_598: ;}}
                    returnLabelX60Qh_594: ;}}
                X60Qii_177 = ((NI64)(wX60Qh_584 * ((NI64)(((NI64)(X60Qii_175 * (*X60QxX60Qh_586))) + IL64(2)))));
                returnLabelX60Qh_587: ;}}
            NI64 X60Qii_178;
            {
              {
                NI64 X60QxX60Qh_603;
                NB8 X60QxX60Qh_604 = isComplexDtype_0_ref3e1grm1((*(&v_1)).dtype_0);
                if  (X60QxX60Qh_604) {
                  {
                    X60QxX60Qh_603 = IL64(2);}}
                else {
                  {
                    X60QxX60Qh_603 = IL64(1);}}
                ;
                NI64 wX60Qh_605 = X60QxX60Qh_603;
                NI64 X60QxX60Qh_606;
                {
                  {
                    X60QxX60Qh_606 = (*(&v_1)).shape_0.len_0;
                    returnLabelX60Qh_611: ;}}
                NI64* X60QxX60Qh_607;
                {
                  seq_0_Iotb7mc_alg6wab0a* sX60Qh_612 = (&(*(&v_1)).shape_0);
                  NI64 iX60Qh_613 = ((NI64)(X60QxX60Qh_606 - IL64(1)));
                  {
                    if  ((!(iX60Qh_613 < (*sX60Qh_612).len_0))) {
                      panic_0_sysvq0asl((string_0_sysvq0asl){
                        .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
                      );}
                    ;
                    if  ((!(IL64(0) <= iX60Qh_613))) {
                      panic_0_sysvq0asl((string_0_sysvq0asl){
                        .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
                      );}
                    ;
                    {
                      {
                        X60QxX60Qh_607 = (&(*(&(*sX60Qh_612))).data_0[iX60Qh_613]);
                        returnLabelX60Qh_619: ;}}
                    returnLabelX60Qh_615: ;}}
                X60Qii_178 = ((NI64)(wX60Qh_605 * ((NI64)(((NI64)(X60Qii_175 * (*X60QxX60Qh_607))) + IL64(1)))));
                returnLabelX60Qh_608: ;}}
            NF64* X60Qii_179;
            {
              seq_0_Izimvvd1_ans73xenm* sX60Qh_620 = (&v_1.f_0);
              {
                if  ((!(X60Qii_178 < (*sX60Qh_620).len_0))) {
                  panic_0_sysvq0asl((string_0_sysvq0asl){
                    .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
                  );}
                ;
                if  ((!(IL64(0) <= X60Qii_178))) {
                  panic_0_sysvq0asl((string_0_sysvq0asl){
                    .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
                  );}
                ;
                {
                  {
                    X60Qii_179 = (&(*(&(*sX60Qh_620))).data_0[X60Qii_178]);
                    returnLabelX60Qh_627: ;}}
                returnLabelX60Qh_623: ;}}
            {
              seq_0_Izimvvd1_ans73xenm* sX60Qh_628 = (&v_1.f_0);
              NF64 elemX60Qh_630 = (*X60Qii_179);
              {
                if  ((!(X60Qii_177 < (*sX60Qh_628).len_0))) {
                  panic_0_sysvq0asl((string_0_sysvq0asl){
                    .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I254376287442003950_bufycwoyy1)}
                  );}
                ;
                if  ((!(IL64(0) <= X60Qii_177))) {
                  panic_0_sysvq0asl((string_0_sysvq0asl){
                    .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I5800680306735620323_bufycwoyy1)}
                  );}
                ;
                {
                  {
                    (*sX60Qh_628).data_0[X60Qii_177] = elemX60Qh_630;
                    returnLabelX60Qh_635: ;}}
                returnLabelX60Qh_631: ;}}}
          X60Qii_175 = ((NI64)(X60Qii_175 + IL64(1)));}
        if (!(X60Qii_175 < (*X60Qx_128))) break;}}
    ;
    X60Qii_176: ;}
  XC2QXB4Qlx_5: ;
  RefArray_0_ref3e1grm1 X60Qx_132 = answer_0_ref3e1grm1((&c_3), (string_0_sysvq0asl){
    .bytes_0 = 7022922050736580094ull, .more_0 = (&strlit_0_I2256239163249099293_deci2zzl5)}
  );
  RefArg_0_ref3e1grm1 X60Qx_133 = part_0_dectcgkg81((string_0_sysvq0asl){
    .bytes_0 = 7022922050736580094ull, .more_0 = (&strlit_0_I2256239163249099293_deci2zzl5)}
  , (&X60Qx_132));
  RefArg_0_ref3e1grm1 X60Qx_134 = part_0_dectcgkg81((string_0_sysvq0asl){
    .bytes_0 = 7311152426888291838ull, .more_0 = (&strlit_0_I14535803620912907909_deci2zzl5)}
  , (&v_1));
  RefArg_0_ref3e1grm1 X60Qtmp_54 = X60Qx_133;
  RefArg_0_ref3e1grm1 X60Qtmp_55 = X60Qx_134;
  seq_0_I0tuylb_ans73xenm X60Qx_135 = atQ_0_Iplgkpa1_deci2zzl5((X60Qt_0_IAarraySX52efX41rgX2e0X2eref3e1grm1S2_deci2zzl5){
    .a = {
      X60Qtmp_54, X60Qtmp_55}}
  );
  RefCase_0_ref3e1grm1 X60Qtmp_56 = c_3;
  seq_0_I0tuylb_ans73xenm X60Qtmp_57 = X60Qx_135;
  string_0_sysvq0asl X60Qxc_6 = nimStrDup(square_0_deci2zzl5);
  add_0_Iynujss1_deci2zzl5((&result_10), (Trial_0_deci2zzl5){
    .what_0 = (string_0_sysvq0asl){
      .bytes_0 = 7881707405852570878ull, .more_0 = (&strlit_0_I11980541215521704316_deci2zzl5)}
    , .c_0 = X60Qtmp_56, .got_0 = X60Qtmp_57, .complaint_0 = X60Qxc_6}
  );
  c_3 = caseOf_0_deci2zzl5((string_0_sysvq0asl){
    .bytes_0 = 448411559172ull, .more_0 = NIM_NIL}
  , (string_0_sysvq0asl){
    .bytes_0 = 521543447556ull, .more_0 = NIM_NIL}
  );
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&v_1));
  v_1 = answer_0_ref3e1grm1((&c_3), (string_0_sysvq0asl){
    .bytes_0 = 7311152426888291838ull, .more_0 = (&strlit_0_I14535803620912907909_deci2zzl5)}
  );
  NI64* X60Qx_136;
  {
    seq_0_Iotb7mc_alg6wab0a* sX60Qh_636 = (&v_1.shape_0);
    {
      if  ((!(IL64(0) < (*sX60Qh_636).len_0))) {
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
          X60Qx_136 = (&(*(&(*sX60Qh_636))).data_0[IL64(0)]);
          returnLabelX60Qh_643: ;}}
      returnLabelX60Qh_639: ;}}
  {
    NI64 X60Qlf_52 = IL64(0);
    NI64 X60Qii_180 = X60Qlf_52;
    if  (X60Qii_180 < (*X60Qx_136)) {
      while  (NIM_TRUE) {
        {
          {
            NI64* X60Qii_182;
            {
              seq_0_Iotb7mc_alg6wab0a* sX60Qh_644 = (&v_1.shape_0);
              {
                if  ((!(IL64(1) < (*sX60Qh_644).len_0))) {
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
                    X60Qii_182 = (&(*(&(*sX60Qh_644))).data_0[IL64(1)]);
                    returnLabelX60Qh_651: ;}}
                returnLabelX60Qh_647: ;}}
            {
              NI64 X60Qlf_54 = IL64(0);
              NI64 X60Qii_187 = X60Qlf_54;
              if  (X60Qii_187 < (*X60Qii_182)) {
                while  (NIM_TRUE) {
                  {
                    {
                      NI64 X60Qii_189;
                      {
                        {
                          NI64 X60QxX60Qh_656;
                          NB8 X60QxX60Qh_657 = isComplexDtype_0_ref3e1grm1((*(&v_1)).dtype_0);
                          if  (X60QxX60Qh_657) {
                            {
                              X60QxX60Qh_656 = IL64(2);}}
                          else {
                            {
                              X60QxX60Qh_656 = IL64(1);}}
                          ;
                          NI64 wX60Qh_658 = X60QxX60Qh_656;
                          NI64 X60QxX60Qh_659;
                          {
                            {
                              X60QxX60Qh_659 = (*(&v_1)).shape_0.len_0;
                              returnLabelX60Qh_664: ;}}
                          NI64* X60QxX60Qh_660;
                          {
                            seq_0_Iotb7mc_alg6wab0a* sX60Qh_665 = (&(*(&v_1)).shape_0);
                            NI64 iX60Qh_666 = ((NI64)(X60QxX60Qh_659 - IL64(1)));
                            {
                              if  ((!(iX60Qh_666 < (*sX60Qh_665).len_0))) {
                                panic_0_sysvq0asl((string_0_sysvq0asl){
                                  .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
                                );}
                              ;
                              if  ((!(IL64(0) <= iX60Qh_666))) {
                                panic_0_sysvq0asl((string_0_sysvq0asl){
                                  .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
                                );}
                              ;
                              {
                                {
                                  X60QxX60Qh_660 = (&(*(&(*sX60Qh_665))).data_0[iX60Qh_666]);
                                  returnLabelX60Qh_672: ;}}
                              returnLabelX60Qh_668: ;}}
                          X60Qii_189 = ((NI64)(wX60Qh_658 * ((NI64)(((NI64)(X60Qii_180 * (*X60QxX60Qh_660))) + X60Qii_187))));
                          returnLabelX60Qh_661: ;}}
                      NF64 X60Qii_190;
                      if  (X60Qii_180 == X60Qii_187) {
                        {
                          X60Qii_190 = 1.0;}}
                      else {
                        {
                          X60Qii_190 = 0.0;}}
                      ;
                      {
                        seq_0_Izimvvd1_ans73xenm* sX60Qh_673 = (&v_1.f_0);
                        {
                          if  ((!(X60Qii_189 < (*sX60Qh_673).len_0))) {
                            panic_0_sysvq0asl((string_0_sysvq0asl){
                              .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I254376287442003950_bufycwoyy1)}
                            );}
                          ;
                          if  ((!(IL64(0) <= X60Qii_189))) {
                            panic_0_sysvq0asl((string_0_sysvq0asl){
                              .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I5800680306735620323_bufycwoyy1)}
                            );}
                          ;
                          {
                            {
                              (*sX60Qh_673).data_0[X60Qii_189] = X60Qii_190;
                              returnLabelX60Qh_680: ;}}
                          returnLabelX60Qh_676: ;}}}
                    X60Qii_187 = ((NI64)(X60Qii_187 + IL64(1)));}
                  if (!(X60Qii_187 < (*X60Qii_182))) break;}}
              ;
              X60Qii_188: ;}
            X60Qii_186: ;}
          X60Qii_180 = ((NI64)(X60Qii_180 + IL64(1)));}
        if (!(X60Qii_180 < (*X60Qx_136))) break;}}
    ;
    X60Qii_181: ;}
  XC2QXB4Qlx_7: ;
  RefArray_0_ref3e1grm1 X60Qx_140 = answer_0_ref3e1grm1((&c_3), (string_0_sysvq0asl){
    .bytes_0 = 7022922050736580094ull, .more_0 = (&strlit_0_I2256239163249099293_deci2zzl5)}
  );
  RefArg_0_ref3e1grm1 X60Qx_141 = part_0_dectcgkg81((string_0_sysvq0asl){
    .bytes_0 = 7022922050736580094ull, .more_0 = (&strlit_0_I2256239163249099293_deci2zzl5)}
  , (&X60Qx_140));
  RefArg_0_ref3e1grm1 X60Qx_142 = part_0_dectcgkg81((string_0_sysvq0asl){
    .bytes_0 = 7311152426888291838ull, .more_0 = (&strlit_0_I14535803620912907909_deci2zzl5)}
  , (&v_1));
  RefArg_0_ref3e1grm1 X60Qtmp_58 = X60Qx_141;
  RefArg_0_ref3e1grm1 X60Qtmp_59 = X60Qx_142;
  seq_0_I0tuylb_ans73xenm X60Qx_143 = atQ_0_Iplgkpa1_deci2zzl5((X60Qt_0_IAarraySX52efX41rgX2e0X2eref3e1grm1S2_deci2zzl5){
    .a = {
      X60Qtmp_58, X60Qtmp_59}}
  );
  RefCase_0_ref3e1grm1 X60Qtmp_60 = c_3;
  seq_0_I0tuylb_ans73xenm X60Qtmp_61 = X60Qx_143;
  string_0_sysvq0asl X60Qxc_7 = nimStrDup(back_0_deci2zzl5);
  add_0_Iynujss1_deci2zzl5((&result_10), (Trial_0_deci2zzl5){
    .what_0 = (string_0_sysvq0asl){
      .bytes_0 = 2340022880594584062ull, .more_0 = (&strlit_0_I118559796696268324_deci2zzl5)}
    , .c_0 = X60Qtmp_60, .got_0 = X60Qtmp_61, .complaint_0 = X60Qxc_7}
  );
  c_3 = caseOf_0_deci2zzl5((string_0_sysvq0asl){
    .bytes_0 = 448411559172ull, .more_0 = NIM_NIL}
  , (string_0_sysvq0asl){
    .bytes_0 = 7939128593277217022ull, .more_0 = (&strlit_0_I18073932284831998953_deci2zzl5)}
  );
  seq_0_Iotb7mc_alg6wab0a X60Qx_144 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
    .a = {
      IL64(3)}}
  );
  seq_0_Izimvvd1_ans73xenm X60Qx_145 = atQ_0_Iay5ndd_ask8eew22((X60Qt_0_IAarrayAfS64ZS3_ask8eew22){
    .a = {
      1.0, 1.0, 1.0}}
  );
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&w_1));
  w_1 = floatArray_0_ref3e1grm1((string_0_sysvq0asl){
    .bytes_0 = 3762322500544652807ull, .more_0 = NIM_NIL}
  , X60Qx_144, X60Qx_145);
  seq_0_Iotb7mc_alg6wab0a X60Qx_146 = atQ_0_Igs0bam1_ans73xenm((X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
    .a = {
      IL64(3), IL64(3)}}
  );
  seq_0_Izimvvd1_ans73xenm X60Qx_147 = atQ_0_Itn8o861_deci2zzl5((X60Qt_0_IAarrayAfS64ZS9_deci2zzl5){
    .a = {
      1.0, 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 1.0}}
  );
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&v_1));
  v_1 = floatArray_0_ref3e1grm1((string_0_sysvq0asl){
    .bytes_0 = 3762322500544652807ull, .more_0 = NIM_NIL}
  , X60Qx_146, X60Qx_147);
  RefArg_0_ref3e1grm1 X60Qx_148 = part_0_dectcgkg81((string_0_sysvq0asl){
    .bytes_0 = 7022922050736580094ull, .more_0 = (&strlit_0_I2256239163249099293_deci2zzl5)}
  , (&w_1));
  RefArg_0_ref3e1grm1 X60Qx_149 = part_0_dectcgkg81((string_0_sysvq0asl){
    .bytes_0 = 7311152426888291838ull, .more_0 = (&strlit_0_I14535803620912907909_deci2zzl5)}
  , (&v_1));
  RefArg_0_ref3e1grm1 X60Qtmp_62 = X60Qx_148;
  RefArg_0_ref3e1grm1 X60Qtmp_63 = X60Qx_149;
  seq_0_I0tuylb_ans73xenm X60Qx_150 = atQ_0_Iplgkpa1_deci2zzl5((X60Qt_0_IAarraySX52efX41rgX2e0X2eref3e1grm1S2_deci2zzl5){
    .a = {
      X60Qtmp_62, X60Qtmp_63}}
  );
  RefCase_0_ref3e1grm1 X60Qtmp_64 = c_3;
  seq_0_I0tuylb_ans73xenm X60Qtmp_65 = X60Qx_150;
  add_0_Iynujss1_deci2zzl5((&result_10), (Trial_0_deci2zzl5){
    .what_0 = (string_0_sysvq0asl){
      .bytes_0 = 7935463942311932158ull, .more_0 = (&strlit_0_I8099445364506737094_deci2zzl5)}
    , .c_0 = X60Qtmp_64, .got_0 = X60Qtmp_65, .complaint_0 = (string_0_sysvq0asl){
      .bytes_0 = 2334399978034259710ull, .more_0 = (&strlit_0_I13954632646888530635_deci2zzl5)}}
  );
  c_3 = caseOf_0_deci2zzl5((string_0_sysvq0asl){
    .bytes_0 = 1685484291ull, .more_0 = NIM_NIL}
  , (string_0_sysvq0asl){
    .bytes_0 = 28554735555539718ull, .more_0 = NIM_NIL}
  );
  RefArray_0_ref3e1grm1 u_1 = answer_0_ref3e1grm1((&c_3), (string_0_sysvq0asl){
    .bytes_0 = 21761ull, .more_0 = NIM_NIL}
  );
  RefArray_0_ref3e1grm1 s_10 = answer_0_ref3e1grm1((&c_3), (string_0_sysvq0asl){
    .bytes_0 = 21249ull, .more_0 = NIM_NIL}
  );
  RefArray_0_ref3e1grm1 vh_1 = answer_0_ref3e1grm1((&c_3), (string_0_sysvq0asl){
    .bytes_0 = 6837762ull, .more_0 = NIM_NIL}
  );
  RefArg_0_ref3e1grm1 X60Qx_151 = part_0_dectcgkg81((string_0_sysvq0asl){
    .bytes_0 = 21761ull, .more_0 = NIM_NIL}
  , (&u_1));
  RefArg_0_ref3e1grm1 X60Qx_152 = part_0_dectcgkg81((string_0_sysvq0asl){
    .bytes_0 = 21249ull, .more_0 = NIM_NIL}
  , (&s_10));
  RefArray_0_ref3e1grm1 X60Qx_153 = transposed_0_deci2zzl5((&vh_1));
  RefArg_0_ref3e1grm1 X60Qx_154 = part_0_dectcgkg81((string_0_sysvq0asl){
    .bytes_0 = 6837762ull, .more_0 = NIM_NIL}
  , (&X60Qx_153));
  RefArg_0_ref3e1grm1 X60Qtmp_66 = X60Qx_151;
  RefArg_0_ref3e1grm1 X60Qtmp_67 = X60Qx_152;
  RefArg_0_ref3e1grm1 X60Qtmp_68 = X60Qx_154;
  seq_0_I0tuylb_ans73xenm X60Qx_155 = atQ_0_Iefitiq_deci2zzl5((X60Qt_0_IAarraySX52efX41rgX2e0X2eref3e1grm1S3_deci2zzl5){
    .a = {
      X60Qtmp_66, X60Qtmp_67, X60Qtmp_68}}
  );
  seq_0_I0tuylb_ans73xenm X60Qtmp_69 = X60Qx_155;
  RefCase_0_ref3e1grm1 X60Qxc_8 = eQdupQ_SX52efX43aseX2e0X2eref3e1grm1_0_ref3e1grm1((&c_3));
  string_0_sysvq0asl X60Qxc_9 = nimStrDup(back_0_deci2zzl5);
  add_0_Iynujss1_deci2zzl5((&result_10), (Trial_0_deci2zzl5){
    .what_0 = (string_0_sysvq0asl){
      .bytes_0 = 7310016644525348606ull, .more_0 = (&strlit_0_I2280494955058428236_deci2zzl5)}
    , .c_0 = X60Qxc_8, .got_0 = X60Qtmp_69, .complaint_0 = X60Qxc_9}
  );
  timesColumn_0_deci2zzl5((&u_1), IL64(3), -1.0);
  RefArg_0_ref3e1grm1 X60Qx_156 = part_0_dectcgkg81((string_0_sysvq0asl){
    .bytes_0 = 21761ull, .more_0 = NIM_NIL}
  , (&u_1));
  RefArg_0_ref3e1grm1 X60Qx_157 = part_0_dectcgkg81((string_0_sysvq0asl){
    .bytes_0 = 21249ull, .more_0 = NIM_NIL}
  , (&s_10));
  RefArg_0_ref3e1grm1 X60Qx_158 = part_0_dectcgkg81((string_0_sysvq0asl){
    .bytes_0 = 6837762ull, .more_0 = NIM_NIL}
  , (&vh_1));
  RefArg_0_ref3e1grm1 X60Qtmp_70 = X60Qx_156;
  RefArg_0_ref3e1grm1 X60Qtmp_71 = X60Qx_157;
  RefArg_0_ref3e1grm1 X60Qtmp_72 = X60Qx_158;
  seq_0_I0tuylb_ans73xenm X60Qx_159 = atQ_0_Iefitiq_deci2zzl5((X60Qt_0_IAarraySX52efX41rgX2e0X2eref3e1grm1S3_deci2zzl5){
    .a = {
      X60Qtmp_70, X60Qtmp_71, X60Qtmp_72}}
  );
  seq_0_I0tuylb_ans73xenm X60Qtmp_73 = X60Qx_159;
  RefCase_0_ref3e1grm1 X60Qxc_10 = eQdupQ_SX52efX43aseX2e0X2eref3e1grm1_0_ref3e1grm1((&c_3));
  string_0_sysvq0asl X60Qxc_11 = nimStrDup(back_0_deci2zzl5);
  add_0_Iynujss1_deci2zzl5((&result_10), (Trial_0_deci2zzl5){
    .what_0 = (string_0_sysvq0asl){
      .bytes_0 = 7162260663915409406ull, .more_0 = (&strlit_0_I11401356379538802113_deci2zzl5)}
    , .c_0 = X60Qxc_10, .got_0 = X60Qtmp_73, .complaint_0 = X60Qxc_11}
  );
  NI64 X60Qx_160;
  {
    {
      X60Qx_160 = s_10.f_0.len_0;
      returnLabelX60Qh_683: ;}}
  NI64 last_0 = ((NI64)(X60Qx_160 - IL64(1)));
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&u_1));
  u_1 = answer_0_ref3e1grm1((&c_3), (string_0_sysvq0asl){
    .bytes_0 = 21761ull, .more_0 = NIM_NIL}
  );
  timesColumn_0_deci2zzl5((&u_1), last_0, -1.0);
  NF64* X60Qx_161;
  {
    seq_0_Izimvvd1_ans73xenm* sX60Qh_684 = (&s_10.f_0);
    {
      if  ((!(last_0 < (*sX60Qh_684).len_0))) {
        panic_0_sysvq0asl((string_0_sysvq0asl){
          .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
        );}
      ;
      if  ((!(IL64(0) <= last_0))) {
        panic_0_sysvq0asl((string_0_sysvq0asl){
          .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
        );}
      ;
      {
        {
          X60Qx_161 = (&(*(&(*sX60Qh_684))).data_0[last_0]);
          returnLabelX60Qh_691: ;}}
      returnLabelX60Qh_687: ;}}
  {
    seq_0_Izimvvd1_ans73xenm* sX60Qh_692 = (&s_10.f_0);
    NF64 elemX60Qh_694 = ((NF64)- (*X60Qx_161));
    {
      if  ((!(last_0 < (*sX60Qh_692).len_0))) {
        panic_0_sysvq0asl((string_0_sysvq0asl){
          .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I254376287442003950_bufycwoyy1)}
        );}
      ;
      if  ((!(IL64(0) <= last_0))) {
        panic_0_sysvq0asl((string_0_sysvq0asl){
          .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I5800680306735620323_bufycwoyy1)}
        );}
      ;
      {
        {
          (*sX60Qh_692).data_0[last_0] = elemX60Qh_694;
          returnLabelX60Qh_699: ;}}
      returnLabelX60Qh_695: ;}}
  RefArg_0_ref3e1grm1 X60Qx_162 = part_0_dectcgkg81((string_0_sysvq0asl){
    .bytes_0 = 21761ull, .more_0 = NIM_NIL}
  , (&u_1));
  RefArg_0_ref3e1grm1 X60Qx_163 = part_0_dectcgkg81((string_0_sysvq0asl){
    .bytes_0 = 21249ull, .more_0 = NIM_NIL}
  , (&s_10));
  RefArg_0_ref3e1grm1 X60Qx_164 = part_0_dectcgkg81((string_0_sysvq0asl){
    .bytes_0 = 6837762ull, .more_0 = NIM_NIL}
  , (&vh_1));
  RefArg_0_ref3e1grm1 X60Qtmp_74 = X60Qx_162;
  RefArg_0_ref3e1grm1 X60Qtmp_75 = X60Qx_163;
  RefArg_0_ref3e1grm1 X60Qtmp_76 = X60Qx_164;
  seq_0_I0tuylb_ans73xenm X60Qx_165 = atQ_0_Iefitiq_deci2zzl5((X60Qt_0_IAarraySX52efX41rgX2e0X2eref3e1grm1S3_deci2zzl5){
    .a = {
      X60Qtmp_74, X60Qtmp_75, X60Qtmp_76}}
  );
  RefCase_0_ref3e1grm1 X60Qtmp_77 = c_3;
  seq_0_I0tuylb_ans73xenm X60Qtmp_78 = X60Qx_165;
  add_0_Iynujss1_deci2zzl5((&result_10), (Trial_0_deci2zzl5){
    .what_0 = (string_0_sysvq0asl){
      .bytes_0 = 8459851824220889598ull, .more_0 = (&strlit_0_I205180921409030481_deci2zzl5)}
    , .c_0 = X60Qtmp_77, .got_0 = X60Qtmp_78, .complaint_0 = (string_0_sysvq0asl){
      .bytes_0 = 7809653110349526270ull, .more_0 = (&strlit_0_I18102645703041790676_deci2zzl5)}}
  );
  c_3 = caseOf_0_deci2zzl5((string_0_sysvq0asl){
    .bytes_0 = 1685484291ull, .more_0 = NIM_NIL}
  , (string_0_sysvq0asl){
    .bytes_0 = 7596561447847554055ull, .more_0 = NIM_NIL}
  );
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&s_10));
  s_10 = answer_0_ref3e1grm1((&c_3), (string_0_sysvq0asl){
    .bytes_0 = 21249ull, .more_0 = NIM_NIL}
  );
  NI64 X60Qx_166;
  {
    {
      X60Qx_166 = s_10.f_0.len_0;
      returnLabelX60Qh_702: ;}}
  {
    NI64 X60Qlf_56 = IL64(1);
    NI64 X60Qii_191 = X60Qlf_56;
    if  (X60Qii_191 < X60Qx_166) {
      while  (NIM_TRUE) {
        {
          {
            {
              seq_0_Izimvvd1_ans73xenm* sX60QbX60Qh_703 = (&s_10.f_0);
              {
                (*sX60QbX60Qh_703).data_0[X60Qii_191] = 0.0;
                returnLabelX60Qh_706: ;}}}
          X60Qii_191 = ((NI64)(X60Qii_191 + IL64(1)));}
        if (!(X60Qii_191 < X60Qx_166)) break;}}
    ;
    X60Qii_192: ;}
  XC2QXB4Qlx_11: ;
  RefArray_0_ref3e1grm1 X60Qx_167 = answer_0_ref3e1grm1((&c_3), (string_0_sysvq0asl){
    .bytes_0 = 21761ull, .more_0 = NIM_NIL}
  );
  RefArg_0_ref3e1grm1 X60Qx_168 = part_0_dectcgkg81((string_0_sysvq0asl){
    .bytes_0 = 21761ull, .more_0 = NIM_NIL}
  , (&X60Qx_167));
  RefArg_0_ref3e1grm1 X60Qx_169 = part_0_dectcgkg81((string_0_sysvq0asl){
    .bytes_0 = 21249ull, .more_0 = NIM_NIL}
  , (&s_10));
  RefArray_0_ref3e1grm1 X60Qx_170 = answer_0_ref3e1grm1((&c_3), (string_0_sysvq0asl){
    .bytes_0 = 6837762ull, .more_0 = NIM_NIL}
  );
  RefArg_0_ref3e1grm1 X60Qx_171 = part_0_dectcgkg81((string_0_sysvq0asl){
    .bytes_0 = 6837762ull, .more_0 = NIM_NIL}
  , (&X60Qx_170));
  RefArg_0_ref3e1grm1 X60Qtmp_79 = X60Qx_168;
  RefArg_0_ref3e1grm1 X60Qtmp_80 = X60Qx_169;
  RefArg_0_ref3e1grm1 X60Qtmp_81 = X60Qx_171;
  seq_0_I0tuylb_ans73xenm X60Qx_172 = atQ_0_Iefitiq_deci2zzl5((X60Qt_0_IAarraySX52efX41rgX2e0X2eref3e1grm1S3_deci2zzl5){
    .a = {
      X60Qtmp_79, X60Qtmp_80, X60Qtmp_81}}
  );
  RefCase_0_ref3e1grm1 X60Qtmp_82 = c_3;
  seq_0_I0tuylb_ans73xenm X60Qtmp_83 = X60Qx_172;
  string_0_sysvq0asl X60Qxc_12 = nimStrDup(back_0_deci2zzl5);
  add_0_Iynujss1_deci2zzl5((&result_10), (Trial_0_deci2zzl5){
    .what_0 = (string_0_sysvq0asl){
      .bytes_0 = 7020115006258246654ull, .more_0 = (&strlit_0_I6093163422265462394_deci2zzl5)}
    , .c_0 = X60Qtmp_82, .got_0 = X60Qtmp_83, .complaint_0 = X60Qxc_12}
  );
  c_3 = caseOf_0_deci2zzl5((string_0_sysvq0asl){
    .bytes_0 = 7500034ull, .more_0 = NIM_NIL}
  , (string_0_sysvq0asl){
    .bytes_0 = 7596561447847554302ull, .more_0 = (&strlit_0_I12006304527989617778_deci2zzl5)}
  );
  RefArray_0_ref3e1grm1 X60Qx_173 = arrayArg_0_ref3e1grm1((&c_3), (string_0_sysvq0asl){
    .bytes_0 = 30721ull, .more_0 = NIM_NIL}
  );
  seq_0_I0tuylb_ans73xenm X60Qx_174 = gramSchmidt_0_deci2zzl5((&X60Qx_173));
  RefCase_0_ref3e1grm1 X60Qtmp_84 = c_3;
  seq_0_I0tuylb_ans73xenm X60Qtmp_85 = X60Qx_174;
  string_0_sysvq0asl X60Qxc_13 = nimStrDup(square_0_deci2zzl5);
  add_0_Iynujss1_deci2zzl5((&result_10), (Trial_0_deci2zzl5){
    .what_0 = (string_0_sysvq0asl){
      .bytes_0 = 8029751436967436798ull, .more_0 = (&strlit_0_I17988921046872029013_deci2zzl5)}
    , .c_0 = X60Qtmp_84, .got_0 = X60Qtmp_85, .complaint_0 = X60Qxc_13}
  );
  c_3 = caseOf_0_deci2zzl5((string_0_sysvq0asl){
    .bytes_0 = 7500034ull, .more_0 = NIM_NIL}
  , (string_0_sysvq0asl){
    .bytes_0 = 3271146467262297086ull, .more_0 = (&strlit_0_I424022492781700197_deci2zzl5)}
  );
  RefArray_0_ref3e1grm1 r_2 = answer_0_ref3e1grm1((&c_3), (string_0_sysvq0asl){
    .bytes_0 = 20993ull, .more_0 = NIM_NIL}
  );
  NI64 X60Qx_175;
  {
    {
      NI64 X60QxX60Qh_711;
      NB8 X60QxX60Qh_712 = isComplexDtype_0_ref3e1grm1((*(&r_2)).dtype_0);
      if  (X60QxX60Qh_712) {
        {
          X60QxX60Qh_711 = IL64(2);}}
      else {
        {
          X60QxX60Qh_711 = IL64(1);}}
      ;
      NI64 wX60Qh_713 = X60QxX60Qh_711;
      NI64 X60QxX60Qh_714;
      {
        {
          X60QxX60Qh_714 = (*(&r_2)).shape_0.len_0;
          returnLabelX60Qh_719: ;}}
      NI64* X60QxX60Qh_715;
      {
        seq_0_Iotb7mc_alg6wab0a* sX60Qh_720 = (&(*(&r_2)).shape_0);
        NI64 iX60Qh_721 = ((NI64)(X60QxX60Qh_714 - IL64(1)));
        {
          if  ((!(iX60Qh_721 < (*sX60Qh_720).len_0))) {
            panic_0_sysvq0asl((string_0_sysvq0asl){
              .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
            );}
          ;
          if  ((!(IL64(0) <= iX60Qh_721))) {
            panic_0_sysvq0asl((string_0_sysvq0asl){
              .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
            );}
          ;
          {
            {
              X60QxX60Qh_715 = (&(*(&(*sX60Qh_720))).data_0[iX60Qh_721]);
              returnLabelX60Qh_727: ;}}
          returnLabelX60Qh_723: ;}}
      X60Qx_175 = ((NI64)(wX60Qh_713 * ((NI64)(((NI64)(IL64(3) * (*X60QxX60Qh_715))) + IL64(1)))));
      returnLabelX60Qh_716: ;}}
  {
    seq_0_Izimvvd1_ans73xenm* sX60Qh_728 = (&r_2.f_0);
    {
      if  ((!(X60Qx_175 < (*sX60Qh_728).len_0))) {
        panic_0_sysvq0asl((string_0_sysvq0asl){
          .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I254376287442003950_bufycwoyy1)}
        );}
      ;
      if  ((!(IL64(0) <= X60Qx_175))) {
        panic_0_sysvq0asl((string_0_sysvq0asl){
          .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I5800680306735620323_bufycwoyy1)}
        );}
      ;
      {
        {
          (*sX60Qh_728).data_0[X60Qx_175] = 1e-17;
          returnLabelX60Qh_735: ;}}
      returnLabelX60Qh_731: ;}}
  RefArray_0_ref3e1grm1 X60Qx_176 = answer_0_ref3e1grm1((&c_3), (string_0_sysvq0asl){
    .bytes_0 = 20737ull, .more_0 = NIM_NIL}
  );
  RefArg_0_ref3e1grm1 X60Qx_177 = part_0_dectcgkg81((string_0_sysvq0asl){
    .bytes_0 = 20737ull, .more_0 = NIM_NIL}
  , (&X60Qx_176));
  RefArg_0_ref3e1grm1 X60Qx_178 = part_0_dectcgkg81((string_0_sysvq0asl){
    .bytes_0 = 20993ull, .more_0 = NIM_NIL}
  , (&r_2));
  RefArg_0_ref3e1grm1 X60Qtmp_86 = X60Qx_177;
  RefArg_0_ref3e1grm1 X60Qtmp_87 = X60Qx_178;
  seq_0_I0tuylb_ans73xenm X60Qx_179 = atQ_0_Iplgkpa1_deci2zzl5((X60Qt_0_IAarraySX52efX41rgX2e0X2eref3e1grm1S2_deci2zzl5){
    .a = {
      X60Qtmp_86, X60Qtmp_87}}
  );
  RefCase_0_ref3e1grm1 X60Qtmp_88 = c_3;
  seq_0_I0tuylb_ans73xenm X60Qtmp_89 = X60Qx_179;
  add_0_Iynujss1_deci2zzl5((&result_10), (Trial_0_deci2zzl5){
    .what_0 = (string_0_sysvq0asl){
      .bytes_0 = 7308251979840840958ull, .more_0 = (&strlit_0_I10016124424243115925_deci2zzl5)}
    , .c_0 = X60Qtmp_88, .got_0 = X60Qtmp_89, .complaint_0 = (string_0_sysvq0asl){
      .bytes_0 = 8029390865705227006ull, .more_0 = (&strlit_0_I8996792782586643211_deci2zzl5)}}
  );
  c_3 = caseOf_0_deci2zzl5((string_0_sysvq0asl){
    .bytes_0 = 7742643700780000254ull, .more_0 = (&strlit_0_I7174888996564582005_deceqey121)}
  , (string_0_sysvq0asl){
    .bytes_0 = 30803249600754182ull, .more_0 = NIM_NIL}
  );
  RefArray_0_ref3e1grm1 lower_0 = answer_0_ref3e1grm1((&c_3), (string_0_sysvq0asl){
    .bytes_0 = 19457ull, .more_0 = NIM_NIL}
  );
  timesColumn_0_deci2zzl5((&lower_0), IL64(2), -1.0);
  RefArg_0_ref3e1grm1 X60Qx_180 = part_0_dectcgkg81((string_0_sysvq0asl){
    .bytes_0 = 19457ull, .more_0 = NIM_NIL}
  , (&lower_0));
  RefArg_0_ref3e1grm1 X60Qtmp_90 = X60Qx_180;
  seq_0_I0tuylb_ans73xenm X60Qx_181 = atQ_0_Iw2yr7t_deci2zzl5((X60Qt_0_IAarraySX52efX41rgX2e0X2eref3e1grm1S1_deci2zzl5){
    .a = {
      X60Qtmp_90}}
  );
  RefCase_0_ref3e1grm1 X60Qtmp_91 = c_3;
  seq_0_I0tuylb_ans73xenm X60Qtmp_92 = X60Qx_181;
  add_0_Iynujss1_deci2zzl5((&result_10), (Trial_0_deci2zzl5){
    .what_0 = (string_0_sysvq0asl){
      .bytes_0 = 7887329548069528062ull, .more_0 = (&strlit_0_I387608577543942641_deci2zzl5)}
    , .c_0 = X60Qtmp_91, .got_0 = X60Qtmp_92, .complaint_0 = (string_0_sysvq0asl){
      .bytes_0 = 7019251584536704254ull, .more_0 = (&strlit_0_I15643035313941278940_deci2zzl5)}}
  );
  c_3 = caseOf_0_deci2zzl5((string_0_sysvq0asl){
    .bytes_0 = 7742643700780000254ull, .more_0 = (&strlit_0_I7174888996564582005_deceqey121)}
  , (string_0_sysvq0asl){
    .bytes_0 = 8386097666478399998ull, .more_0 = (&strlit_0_I3961674310202523328_deci2zzl5)}
  );
  seq_0_Iotb7mc_alg6wab0a X60Qx_182 = atQ_0_Igs0bam1_ans73xenm((X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
    .a = {
      IL64(2), IL64(2)}}
  );
  seq_0_Izimvvd1_ans73xenm X60Qx_183 = atQ_0_I4v3lrz_deci2zzl5((X60Qt_0_IAarrayAfS64ZS4_deci2zzl5){
    .a = {
      1.0, 0.0, 2.0, 0.0}}
  );
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&lower_0));
  lower_0 = floatArray_0_ref3e1grm1((string_0_sysvq0asl){
    .bytes_0 = 3762322500544652807ull, .more_0 = NIM_NIL}
  , X60Qx_182, X60Qx_183);
  RefArg_0_ref3e1grm1 X60Qx_184 = part_0_dectcgkg81((string_0_sysvq0asl){
    .bytes_0 = 19457ull, .more_0 = NIM_NIL}
  , (&lower_0));
  RefArg_0_ref3e1grm1 X60Qtmp_93 = X60Qx_184;
  seq_0_I0tuylb_ans73xenm X60Qx_185 = atQ_0_Iw2yr7t_deci2zzl5((X60Qt_0_IAarraySX52efX41rgX2e0X2eref3e1grm1S1_deci2zzl5){
    .a = {
      X60Qtmp_93}}
  );
  RefCase_0_ref3e1grm1 X60Qtmp_94 = c_3;
  seq_0_I0tuylb_ans73xenm X60Qtmp_95 = X60Qx_185;
  add_0_Iynujss1_deci2zzl5((&result_10), (Trial_0_deci2zzl5){
    .what_0 = (string_0_sysvq0asl){
      .bytes_0 = 8607344676270137854ull, .more_0 = (&strlit_0_I7505240788128511137_deci2zzl5)}
    , .c_0 = X60Qtmp_94, .got_0 = X60Qtmp_95, .complaint_0 = (string_0_sysvq0asl){
      .bytes_0 = 8223706305919274750ull, .more_0 = (&strlit_0_I6988824827116953343_deci2zzl5)}}
  );
  c_3 = caseOf_0_deci2zzl5((string_0_sysvq0asl){
    .bytes_0 = 7742643700780000254ull, .more_0 = (&strlit_0_I7174888996564582005_deceqey121)}
  , (string_0_sysvq0asl){
    .bytes_0 = 8390880529144702983ull, .more_0 = NIM_NIL}
  );
  RefArg_0_ref3e1grm1 X60Qx_186 = refused_0_dectcgkg81();
  RefArg_0_ref3e1grm1 X60Qtmp_96 = X60Qx_186;
  seq_0_I0tuylb_ans73xenm X60Qx_187 = atQ_0_Iw2yr7t_deci2zzl5((X60Qt_0_IAarraySX52efX41rgX2e0X2eref3e1grm1S1_deci2zzl5){
    .a = {
      X60Qtmp_96}}
  );
  RefCase_0_ref3e1grm1 X60Qtmp_97 = c_3;
  seq_0_I0tuylb_ans73xenm X60Qtmp_98 = X60Qx_187;
  add_0_Iynujss1_deci2zzl5((&result_10), (Trial_0_deci2zzl5){
    .what_0 = (string_0_sysvq0asl){
      .bytes_0 = 8319668472529314302ull, .more_0 = (&strlit_0_I13347380972252588164_deci2zzl5)}
    , .c_0 = X60Qtmp_97, .got_0 = X60Qtmp_98, .complaint_0 = (string_0_sysvq0asl){
      .bytes_0 = 7234315324506862334ull, .more_0 = (&strlit_0_I18288241720922351188_deci2zzl5)}}
  );
  c_3 = caseOf_0_deci2zzl5((string_0_sysvq0asl){
    .bytes_0 = 111559299789573ull, .more_0 = NIM_NIL}
  , (string_0_sysvq0asl){
    .bytes_0 = 3276771603088499198ull, .more_0 = (&strlit_0_I7276086139174656764_deci2zzl5)}
  );
  RefArray_0_ref3e1grm1 x_4 = answer_0_ref3e1grm1((&c_3), (string_0_sysvq0asl){
    .bytes_0 = 1953853187ull, .more_0 = NIM_NIL}
  );
  {
    seq_0_Izimvvd1_ans73xenm* sX60Qh_736 = (&x_4.f_0);
    {
      if  ((!(IL64(0) < (*sX60Qh_736).len_0))) {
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
          (*sX60Qh_736).data_0[IL64(0)] = 0.0;
          returnLabelX60Qh_743: ;}}
      returnLabelX60Qh_739: ;}}
  RefArg_0_ref3e1grm1 X60Qx_188 = part_0_dectcgkg81((string_0_sysvq0asl){
    .bytes_0 = 1953853187ull, .more_0 = NIM_NIL}
  , (&x_4));
  RefArg_0_ref3e1grm1 X60Qtmp_99 = X60Qx_188;
  seq_0_I0tuylb_ans73xenm X60Qx_189 = atQ_0_Iw2yr7t_deci2zzl5((X60Qt_0_IAarraySX52efX41rgX2e0X2eref3e1grm1S1_deci2zzl5){
    .a = {
      X60Qtmp_99}}
  );
  RefCase_0_ref3e1grm1 X60Qtmp_100 = c_3;
  seq_0_I0tuylb_ans73xenm X60Qtmp_101 = X60Qx_189;
  string_0_sysvq0asl X60Qxc_14 = nimStrDup(putBack_0_deci2zzl5);
  add_0_Iynujss1_deci2zzl5((&result_10), (Trial_0_deci2zzl5){
    .what_0 = (string_0_sysvq0asl){
      .bytes_0 = 7020664787758245374ull, .more_0 = (&strlit_0_I8351670470405245812_deci2zzl5)}
    , .c_0 = X60Qtmp_100, .got_0 = X60Qtmp_101, .complaint_0 = X60Qxc_14}
  );
  c_3 = caseOf_0_deci2zzl5((string_0_sysvq0asl){
    .bytes_0 = 111559299789573ull, .more_0 = NIM_NIL}
  , (string_0_sysvq0asl){
    .bytes_0 = 30803249600754182ull, .more_0 = NIM_NIL}
  );
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&x_4));
  x_4 = answer_0_ref3e1grm1((&c_3), (string_0_sysvq0asl){
    .bytes_0 = 1953853187ull, .more_0 = NIM_NIL}
  );
  NI64 X60Qx_190;
  {
    {
      X60Qx_190 = x_4.f_0.len_0;
      returnLabelX60Qh_746: ;}}
  {
    NI64 X60Qlf_58 = IL64(0);
    NI64 X60Qii_193 = X60Qlf_58;
    if  (X60Qii_193 < X60Qx_190) {
      while  (NIM_TRUE) {
        {
          {
            NF64* X60Qii_195;
            {
              {
                X60Qii_195 = (&(*(&x_4.f_0)).data_0[X60Qii_193]);
                returnLabelX60Qh_750: ;}}
            {
              seq_0_Izimvvd1_ans73xenm* sX60QbX60Qh_751 = (&x_4.f_0);
              NF64 elemX60QbX60Qh_753 = ((NF64)(((NF64)((*X60Qii_195) + 134217728.0)) - 134217728.0));
              {
                (*sX60QbX60Qh_751).data_0[X60Qii_193] = elemX60QbX60Qh_753;
                returnLabelX60Qh_754: ;}}}
          X60Qii_193 = ((NI64)(X60Qii_193 + IL64(1)));}
        if (!(X60Qii_193 < X60Qx_190)) break;}}
    ;
    X60Qii_194: ;}
  XC2QXB4Qlx_13: ;
  RefArg_0_ref3e1grm1 X60Qx_192 = part_0_dectcgkg81((string_0_sysvq0asl){
    .bytes_0 = 1953853187ull, .more_0 = NIM_NIL}
  , (&x_4));
  RefArg_0_ref3e1grm1 X60Qtmp_102 = X60Qx_192;
  seq_0_I0tuylb_ans73xenm X60Qx_193 = atQ_0_Iw2yr7t_deci2zzl5((X60Qt_0_IAarraySX52efX41rgX2e0X2eref3e1grm1S1_deci2zzl5){
    .a = {
      X60Qtmp_102}}
  );
  RefCase_0_ref3e1grm1 X60Qtmp_103 = c_3;
  seq_0_I0tuylb_ans73xenm X60Qtmp_104 = X60Qx_193;
  string_0_sysvq0asl X60Qxc_15 = nimStrDup(putBack_0_deci2zzl5);
  add_0_Iynujss1_deci2zzl5((&result_10), (Trial_0_deci2zzl5){
    .what_0 = (string_0_sysvq0asl){
      .bytes_0 = 8391732706603459070ull, .more_0 = (&strlit_0_I13939646490850171249_deci2zzl5)}
    , .c_0 = X60Qtmp_103, .got_0 = X60Qtmp_104, .complaint_0 = X60Qxc_15}
  );
  c_3 = caseOf_0_deci2zzl5((string_0_sysvq0asl){
    .bytes_0 = 1986947331ull, .more_0 = NIM_NIL}
  , (string_0_sysvq0asl){
    .bytes_0 = 30803249600754182ull, .more_0 = NIM_NIL}
  );
  RefArray_0_ref3e1grm1 X60Qx_194 = answer_0_ref3e1grm1((&c_3), (string_0_sysvq0asl){
    .bytes_0 = 1953853187ull, .more_0 = NIM_NIL}
  );
  RefArray_0_ref3e1grm1 X60Qx_195 = transposed_0_deci2zzl5((&X60Qx_194));
  RefArg_0_ref3e1grm1 X60Qx_196 = part_0_dectcgkg81((string_0_sysvq0asl){
    .bytes_0 = 1953853187ull, .more_0 = NIM_NIL}
  , (&X60Qx_195));
  RefArg_0_ref3e1grm1 X60Qtmp_105 = X60Qx_196;
  seq_0_I0tuylb_ans73xenm X60Qx_197 = atQ_0_Iw2yr7t_deci2zzl5((X60Qt_0_IAarraySX52efX41rgX2e0X2eref3e1grm1S1_deci2zzl5){
    .a = {
      X60Qtmp_105}}
  );
  RefCase_0_ref3e1grm1 X60Qtmp_106 = c_3;
  seq_0_I0tuylb_ans73xenm X60Qtmp_107 = X60Qx_197;
  string_0_sysvq0asl X60Qxc_16 = nimStrDup(putBack_0_deci2zzl5);
  add_0_Iynujss1_deci2zzl5((&result_10), (Trial_0_deci2zzl5){
    .what_0 = (string_0_sysvq0asl){
      .bytes_0 = 7311152442877305342ull, .more_0 = (&strlit_0_I10298577183712190944_deci2zzl5)}
    , .c_0 = X60Qtmp_106, .got_0 = X60Qtmp_107, .complaint_0 = X60Qxc_16}
  );
  c_3 = caseOf_0_deci2zzl5((string_0_sysvq0asl){
    .bytes_0 = 111559299789573ull, .more_0 = NIM_NIL}
  , (string_0_sysvq0asl){
    .bytes_0 = 8462656420623906046ull, .more_0 = (&strlit_0_I9996340156889219782_deci2zzl5)}
  );
  seq_0_Iotb7mc_alg6wab0a X60Qx_198 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
    .a = {
      IL64(3)}}
  );
  seq_0_Izimvvd1_ans73xenm X60Qx_199 = atQ_0_Iay5ndd_ask8eew22((X60Qt_0_IAarrayAfS64ZS3_ask8eew22){
    .a = {
      1.0, 1.0, 1.0}}
  );
  RefArray_0_ref3e1grm1 X60Qx_200 = floatArray_0_ref3e1grm1((string_0_sysvq0asl){
    .bytes_0 = 3762322500544652807ull, .more_0 = NIM_NIL}
  , X60Qx_198, X60Qx_199);
  RefArg_0_ref3e1grm1 X60Qx_201 = part_0_dectcgkg81((string_0_sysvq0asl){
    .bytes_0 = 1953853187ull, .more_0 = NIM_NIL}
  , (&X60Qx_200));
  RefArg_0_ref3e1grm1 X60Qtmp_108 = X60Qx_201;
  seq_0_I0tuylb_ans73xenm X60Qx_202 = atQ_0_Iw2yr7t_deci2zzl5((X60Qt_0_IAarraySX52efX41rgX2e0X2eref3e1grm1S1_deci2zzl5){
    .a = {
      X60Qtmp_108}}
  );
  RefCase_0_ref3e1grm1 X60Qtmp_109 = c_3;
  seq_0_I0tuylb_ans73xenm X60Qtmp_110 = X60Qx_202;
  add_0_Iynujss1_deci2zzl5((&result_10), (Trial_0_deci2zzl5){
    .what_0 = (string_0_sysvq0asl){
      .bytes_0 = 8391732706603459070ull, .more_0 = (&strlit_0_I4090188331455447696_deci2zzl5)}
    , .c_0 = X60Qtmp_109, .got_0 = X60Qtmp_110, .complaint_0 = (string_0_sysvq0asl){
      .bytes_0 = 8223706305919274750ull, .more_0 = (&strlit_0_I6988824827116953343_deci2zzl5)}}
  );
  c_3 = caseOf_0_deci2zzl5((string_0_sysvq0asl){
    .bytes_0 = 1952801795ull, .more_0 = NIM_NIL}
  , (string_0_sysvq0asl){
    .bytes_0 = 482671555332ull, .more_0 = NIM_NIL}
  );
  seq_0_Iotb7mc_alg6wab0a X60Qx_203;
  {
    {
      X60Qx_203 = (seq_0_Iotb7mc_alg6wab0a){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_760: ;}}
  seq_0_Izimvvd1_ans73xenm X60Qx_204 = atQ_0_Ijmawcr1_ask8eew22((X60Qt_0_IAarrayAfS64ZS1_ask8eew22){
    .a = {
      1.0}}
  );
  RefArray_0_ref3e1grm1 X60Qx_205 = floatArray_0_ref3e1grm1((string_0_sysvq0asl){
    .bytes_0 = 3762322500544652807ull, .more_0 = NIM_NIL}
  , X60Qx_203, X60Qx_204);
  RefArg_0_ref3e1grm1 X60Qx_206 = part_0_dectcgkg81((string_0_sysvq0asl){
    .bytes_0 = 1953853187ull, .more_0 = NIM_NIL}
  , (&X60Qx_205));
  RefArg_0_ref3e1grm1 X60Qtmp_111 = X60Qx_206;
  seq_0_I0tuylb_ans73xenm X60Qx_207 = atQ_0_Iw2yr7t_deci2zzl5((X60Qt_0_IAarraySX52efX41rgX2e0X2eref3e1grm1S1_deci2zzl5){
    .a = {
      X60Qtmp_111}}
  );
  RefCase_0_ref3e1grm1 X60Qtmp_112 = c_3;
  seq_0_I0tuylb_ans73xenm X60Qtmp_113 = X60Qx_207;
  string_0_sysvq0asl X60Qxc_17 = nimStrDup(away_0_deci2zzl5);
  add_0_Iynujss1_deci2zzl5((&result_10), (Trial_0_deci2zzl5){
    .what_0 = (string_0_sysvq0asl){
      .bytes_0 = 2337475372265791998ull, .more_0 = (&strlit_0_I14806861491508971688_deci2zzl5)}
    , .c_0 = X60Qtmp_112, .got_0 = X60Qtmp_113, .complaint_0 = X60Qxc_17}
  );
  c_3 = caseOf_0_deci2zzl5((string_0_sysvq0asl){
    .bytes_0 = 1952801795ull, .more_0 = NIM_NIL}
  , (string_0_sysvq0asl){
    .bytes_0 = 7939113234524043262ull, .more_0 = (&strlit_0_I14606644192106480504_deci2zzl5)}
  );
  seq_0_Iotb7mc_alg6wab0a X60Qx_208;
  {
    {
      X60Qx_208 = (seq_0_Iotb7mc_alg6wab0a){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_773: ;}}
  seq_0_Izimvvd1_ans73xenm X60Qx_209 = atQ_0_Ijmawcr1_ask8eew22((X60Qt_0_IAarrayAfS64ZS1_ask8eew22){
    .a = {
      1e-9}}
  );
  RefArray_0_ref3e1grm1 X60Qx_210 = floatArray_0_ref3e1grm1((string_0_sysvq0asl){
    .bytes_0 = 3762322500544652807ull, .more_0 = NIM_NIL}
  , X60Qx_208, X60Qx_209);
  RefArg_0_ref3e1grm1 X60Qx_211 = part_0_dectcgkg81((string_0_sysvq0asl){
    .bytes_0 = 1953853187ull, .more_0 = NIM_NIL}
  , (&X60Qx_210));
  RefArg_0_ref3e1grm1 X60Qtmp_114 = X60Qx_211;
  seq_0_I0tuylb_ans73xenm X60Qx_212 = atQ_0_Iw2yr7t_deci2zzl5((X60Qt_0_IAarraySX52efX41rgX2e0X2eref3e1grm1S1_deci2zzl5){
    .a = {
      X60Qtmp_114}}
  );
  RefCase_0_ref3e1grm1 X60Qtmp_115 = c_3;
  seq_0_I0tuylb_ans73xenm X60Qtmp_116 = X60Qx_212;
  string_0_sysvq0asl X60Qxc_18 = nimStrDup(away_0_deci2zzl5);
  add_0_Iynujss1_deci2zzl5((&result_10), (Trial_0_deci2zzl5){
    .what_0 = (string_0_sysvq0asl){
      .bytes_0 = 8243122671791923710ull, .more_0 = (&strlit_0_I11909283756470221797_deci2zzl5)}
    , .c_0 = X60Qtmp_115, .got_0 = X60Qtmp_116, .complaint_0 = X60Qxc_18}
  );
  c_3 = caseOf_0_deci2zzl5((string_0_sysvq0asl){
    .bytes_0 = 8387220276461204231ull, .more_0 = NIM_NIL}
  , (string_0_sysvq0asl){
    .bytes_0 = 30803249600754182ull, .more_0 = NIM_NIL}
  );
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&x_4));
  x_4 = answer_0_ref3e1grm1((&c_3), (string_0_sysvq0asl){
    .bytes_0 = 7238237196601224446ull, .more_0 = (&strlit_0_I3204600598531446216_deci2zzl5)}
  );
  NF64* X60Qx_213;
  {
    seq_0_Izimvvd1_ans73xenm* sX60Qh_781 = (&x_4.f_0);
    {
      if  ((!(IL64(0) < (*sX60Qh_781).len_0))) {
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
          X60Qx_213 = (&(*(&(*sX60Qh_781))).data_0[IL64(0)]);
          returnLabelX60Qh_788: ;}}
      returnLabelX60Qh_784: ;}}
  {
    seq_0_Izimvvd1_ans73xenm* sX60Qh_789 = (&x_4.f_0);
    NF64 elemX60Qh_791 = ((NF64)((*X60Qx_213) * 1.4426950408889634));
    {
      if  ((!(IL64(0) < (*sX60Qh_789).len_0))) {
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
          (*sX60Qh_789).data_0[IL64(0)] = elemX60Qh_791;
          returnLabelX60Qh_796: ;}}
      returnLabelX60Qh_792: ;}}
  RefArray_0_ref3e1grm1 X60Qx_214 = answer_0_ref3e1grm1((&c_3), (string_0_sysvq0asl){
    .bytes_0 = 474181366532ull, .more_0 = NIM_NIL}
  );
  RefArg_0_ref3e1grm1 X60Qx_215 = part_0_dectcgkg81((string_0_sysvq0asl){
    .bytes_0 = 474181366532ull, .more_0 = NIM_NIL}
  , (&X60Qx_214));
  RefArg_0_ref3e1grm1 X60Qx_216 = part_0_dectcgkg81((string_0_sysvq0asl){
    .bytes_0 = 7238237196601224446ull, .more_0 = (&strlit_0_I3204600598531446216_deci2zzl5)}
  , (&x_4));
  RefArg_0_ref3e1grm1 X60Qtmp_117 = X60Qx_215;
  RefArg_0_ref3e1grm1 X60Qtmp_118 = X60Qx_216;
  seq_0_I0tuylb_ans73xenm X60Qx_217 = atQ_0_Iplgkpa1_deci2zzl5((X60Qt_0_IAarraySX52efX41rgX2e0X2eref3e1grm1S2_deci2zzl5){
    .a = {
      X60Qtmp_117, X60Qtmp_118}}
  );
  RefCase_0_ref3e1grm1 X60Qtmp_119 = c_3;
  seq_0_I0tuylb_ans73xenm X60Qtmp_120 = X60Qx_217;
  string_0_sysvq0asl X60Qxc_19 = nimStrDup(away_0_deci2zzl5);
  add_0_Iynujss1_deci2zzl5((&result_10), (Trial_0_deci2zzl5){
    .what_0 = (string_0_sysvq0asl){
      .bytes_0 = 8241982521317810686ull, .more_0 = (&strlit_0_I7204111134935664065_deci2zzl5)}
    , .c_0 = X60Qtmp_119, .got_0 = X60Qtmp_120, .complaint_0 = X60Qxc_19}
  );
  c_3 = caseOf_0_deci2zzl5((string_0_sysvq0asl){
    .bytes_0 = 1734960387ull, .more_0 = NIM_NIL}
  , (string_0_sysvq0asl){
    .bytes_0 = 30803249600754182ull, .more_0 = NIM_NIL}
  );
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&w_1));
  w_1 = answer_0_ref3e1grm1((&c_3), (string_0_sysvq0asl){
    .bytes_0 = 7022922050736580094ull, .more_0 = (&strlit_0_I2256239163249099293_deci2zzl5)}
  );
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&v_1));
  v_1 = answer_0_ref3e1grm1((&c_3), (string_0_sysvq0asl){
    .bytes_0 = 7311152426888291838ull, .more_0 = (&strlit_0_I14535803620912907909_deci2zzl5)}
  );
  {
    NI64 X60Qlf_60 = IL64(0);
    NI64 X60Qlf_61 = IL64(1);
    NI64 X60Qii_196 = X60Qlf_60;
    if  (X60Qii_196 <= X60Qlf_61) {
      while  (NIM_TRUE) {
        {
          {
            NF64* X60Qii_198;
            {
              seq_0_Izimvvd1_ans73xenm* sX60Qh_797 = (&w_1.f_0);
              {
                if  ((!(X60Qii_196 < (*sX60Qh_797).len_0))) {
                  panic_0_sysvq0asl((string_0_sysvq0asl){
                    .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
                  );}
                ;
                if  ((!(IL64(0) <= X60Qii_196))) {
                  panic_0_sysvq0asl((string_0_sysvq0asl){
                    .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
                  );}
                ;
                {
                  {
                    X60Qii_198 = (&(*(&(*sX60Qh_797))).data_0[X60Qii_196]);
                    returnLabelX60Qh_804: ;}}
                returnLabelX60Qh_800: ;}}
            {
              seq_0_Izimvvd1_ans73xenm* sX60Qh_805 = (&w_1.f_0);
              NI64 iX60Qh_806 = ((NI64)(IL64(2) + X60Qii_196));
              NF64 elemX60Qh_807 = (*X60Qii_198);
              {
                if  ((!(iX60Qh_806 < (*sX60Qh_805).len_0))) {
                  panic_0_sysvq0asl((string_0_sysvq0asl){
                    .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I254376287442003950_bufycwoyy1)}
                  );}
                ;
                if  ((!(IL64(0) <= iX60Qh_806))) {
                  panic_0_sysvq0asl((string_0_sysvq0asl){
                    .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I5800680306735620323_bufycwoyy1)}
                  );}
                ;
                {
                  {
                    (*sX60Qh_805).data_0[iX60Qh_806] = elemX60Qh_807;
                    returnLabelX60Qh_812: ;}}
                returnLabelX60Qh_808: ;}}
            NI64* X60Qii_199;
            {
              seq_0_Iotb7mc_alg6wab0a* sX60Qh_813 = (&v_1.shape_0);
              {
                if  ((!(IL64(0) < (*sX60Qh_813).len_0))) {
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
                    X60Qii_199 = (&(*(&(*sX60Qh_813))).data_0[IL64(0)]);
                    returnLabelX60Qh_820: ;}}
                returnLabelX60Qh_816: ;}}
            {
              NI64 X60Qlf_63 = IL64(0);
              NI64 X60Qii_205 = X60Qlf_63;
              if  (X60Qii_205 < (*X60Qii_199)) {
                while  (NIM_TRUE) {
                  {
                    {
                      NI64 X60Qii_207;
                      {
                        {
                          NI64 X60QxX60Qh_825;
                          NB8 X60QxX60Qh_826 = isComplexDtype_0_ref3e1grm1((*(&v_1)).dtype_0);
                          if  (X60QxX60Qh_826) {
                            {
                              X60QxX60Qh_825 = IL64(2);}}
                          else {
                            {
                              X60QxX60Qh_825 = IL64(1);}}
                          ;
                          NI64 wX60Qh_827 = X60QxX60Qh_825;
                          NI64 X60QxX60Qh_828;
                          {
                            {
                              X60QxX60Qh_828 = (*(&v_1)).shape_0.len_0;
                              returnLabelX60Qh_833: ;}}
                          NI64* X60QxX60Qh_829;
                          {
                            seq_0_Iotb7mc_alg6wab0a* sX60Qh_834 = (&(*(&v_1)).shape_0);
                            NI64 iX60Qh_835 = ((NI64)(X60QxX60Qh_828 - IL64(1)));
                            {
                              if  ((!(iX60Qh_835 < (*sX60Qh_834).len_0))) {
                                panic_0_sysvq0asl((string_0_sysvq0asl){
                                  .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
                                );}
                              ;
                              if  ((!(IL64(0) <= iX60Qh_835))) {
                                panic_0_sysvq0asl((string_0_sysvq0asl){
                                  .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
                                );}
                              ;
                              {
                                {
                                  X60QxX60Qh_829 = (&(*(&(*sX60Qh_834))).data_0[iX60Qh_835]);
                                  returnLabelX60Qh_841: ;}}
                              returnLabelX60Qh_837: ;}}
                          X60Qii_207 = ((NI64)(wX60Qh_827 * ((NI64)(((NI64)(X60Qii_205 * (*X60QxX60Qh_829))) + IL64(1)))));
                          returnLabelX60Qh_830: ;}}
                      NI64 X60Qii_208;
                      {
                        {
                          NI64 X60QxX60Qh_846;
                          NB8 X60QxX60Qh_847 = isComplexDtype_0_ref3e1grm1((*(&v_1)).dtype_0);
                          if  (X60QxX60Qh_847) {
                            {
                              X60QxX60Qh_846 = IL64(2);}}
                          else {
                            {
                              X60QxX60Qh_846 = IL64(1);}}
                          ;
                          NI64 wX60Qh_848 = X60QxX60Qh_846;
                          NI64 X60QxX60Qh_849;
                          {
                            {
                              X60QxX60Qh_849 = (*(&v_1)).shape_0.len_0;
                              returnLabelX60Qh_854: ;}}
                          NI64* X60QxX60Qh_850;
                          {
                            seq_0_Iotb7mc_alg6wab0a* sX60Qh_855 = (&(*(&v_1)).shape_0);
                            NI64 iX60Qh_856 = ((NI64)(X60QxX60Qh_849 - IL64(1)));
                            {
                              if  ((!(iX60Qh_856 < (*sX60Qh_855).len_0))) {
                                panic_0_sysvq0asl((string_0_sysvq0asl){
                                  .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
                                );}
                              ;
                              if  ((!(IL64(0) <= iX60Qh_856))) {
                                panic_0_sysvq0asl((string_0_sysvq0asl){
                                  .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
                                );}
                              ;
                              {
                                {
                                  X60QxX60Qh_850 = (&(*(&(*sX60Qh_855))).data_0[iX60Qh_856]);
                                  returnLabelX60Qh_862: ;}}
                              returnLabelX60Qh_858: ;}}
                          X60Qii_208 = ((NI64)(wX60Qh_848 * ((NI64)(((NI64)(X60Qii_205 * (*X60QxX60Qh_850))) + IL64(0)))));
                          returnLabelX60Qh_851: ;}}
                      NF64* X60Qii_209;
                      {
                        seq_0_Izimvvd1_ans73xenm* sX60Qh_863 = (&v_1.f_0);
                        NI64 iX60Qh_864 = ((NI64)(X60Qii_208 + X60Qii_196));
                        {
                          if  ((!(iX60Qh_864 < (*sX60Qh_863).len_0))) {
                            panic_0_sysvq0asl((string_0_sysvq0asl){
                              .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
                            );}
                          ;
                          if  ((!(IL64(0) <= iX60Qh_864))) {
                            panic_0_sysvq0asl((string_0_sysvq0asl){
                              .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
                            );}
                          ;
                          {
                            {
                              X60Qii_209 = (&(*(&(*sX60Qh_863))).data_0[iX60Qh_864]);
                              returnLabelX60Qh_870: ;}}
                          returnLabelX60Qh_866: ;}}
                      {
                        seq_0_Izimvvd1_ans73xenm* sX60Qh_871 = (&v_1.f_0);
                        NI64 iX60Qh_872 = ((NI64)(X60Qii_207 + X60Qii_196));
                        NF64 elemX60Qh_873 = (*X60Qii_209);
                        {
                          if  ((!(iX60Qh_872 < (*sX60Qh_871).len_0))) {
                            panic_0_sysvq0asl((string_0_sysvq0asl){
                              .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I254376287442003950_bufycwoyy1)}
                            );}
                          ;
                          if  ((!(IL64(0) <= iX60Qh_872))) {
                            panic_0_sysvq0asl((string_0_sysvq0asl){
                              .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I5800680306735620323_bufycwoyy1)}
                            );}
                          ;
                          {
                            {
                              (*sX60Qh_871).data_0[iX60Qh_872] = elemX60Qh_873;
                              returnLabelX60Qh_878: ;}}
                          returnLabelX60Qh_874: ;}}}
                    X60Qii_205 = ((NI64)(X60Qii_205 + IL64(1)));}
                  if (!(X60Qii_205 < (*X60Qii_199))) break;}}
              ;
              X60Qii_206: ;}
            X60Qii_204: ;}
          X60Qii_196 = ((NI64)(X60Qii_196 + IL64(1)));}
        if (!(X60Qii_196 <= X60Qlf_61)) break;}}
    ;
    X60Qii_197: ;}
  XC2QXB4Qlx_15: ;
  RefArg_0_ref3e1grm1 X60Qx_223 = part_0_dectcgkg81((string_0_sysvq0asl){
    .bytes_0 = 7022922050736580094ull, .more_0 = (&strlit_0_I2256239163249099293_deci2zzl5)}
  , (&w_1));
  RefArg_0_ref3e1grm1 X60Qx_224 = part_0_dectcgkg81((string_0_sysvq0asl){
    .bytes_0 = 7311152426888291838ull, .more_0 = (&strlit_0_I14535803620912907909_deci2zzl5)}
  , (&v_1));
  RefArg_0_ref3e1grm1 X60Qtmp_121 = X60Qx_223;
  RefArg_0_ref3e1grm1 X60Qtmp_122 = X60Qx_224;
  seq_0_I0tuylb_ans73xenm X60Qx_225 = atQ_0_Iplgkpa1_deci2zzl5((X60Qt_0_IAarraySX52efX41rgX2e0X2eref3e1grm1S2_deci2zzl5){
    .a = {
      X60Qtmp_121, X60Qtmp_122}}
  );
  seq_0_I0tuylb_ans73xenm X60Qtmp_123 = X60Qx_225;
  RefCase_0_ref3e1grm1 X60Qxc_20 = eQdupQ_SX52efX43aseX2e0X2eref3e1grm1_0_ref3e1grm1((&c_3));
  add_0_Iynujss1_deci2zzl5((&result_10), (Trial_0_deci2zzl5){
    .what_0 = (string_0_sysvq0asl){
      .bytes_0 = 7310868735955329534ull, .more_0 = (&strlit_0_I17900196112461295920_deci2zzl5)}
    , .c_0 = X60Qxc_20, .got_0 = X60Qtmp_123, .complaint_0 = (string_0_sysvq0asl){
      .bytes_0 = 7809653110349526270ull, .more_0 = (&strlit_0_I14308235060904778426_deci2zzl5)}}
  );
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&v_1));
  v_1 = answer_0_ref3e1grm1((&c_3), (string_0_sysvq0asl){
    .bytes_0 = 7311152426888291838ull, .more_0 = (&strlit_0_I14535803620912907909_deci2zzl5)}
  );
  timesColumn_0_deci2zzl5((&v_1), IL64(5), 2.0);
  RefArray_0_ref3e1grm1 X60Qx_226 = answer_0_ref3e1grm1((&c_3), (string_0_sysvq0asl){
    .bytes_0 = 7022922050736580094ull, .more_0 = (&strlit_0_I2256239163249099293_deci2zzl5)}
  );
  RefArg_0_ref3e1grm1 X60Qx_227 = part_0_dectcgkg81((string_0_sysvq0asl){
    .bytes_0 = 7022922050736580094ull, .more_0 = (&strlit_0_I2256239163249099293_deci2zzl5)}
  , (&X60Qx_226));
  RefArg_0_ref3e1grm1 X60Qx_228 = part_0_dectcgkg81((string_0_sysvq0asl){
    .bytes_0 = 7311152426888291838ull, .more_0 = (&strlit_0_I14535803620912907909_deci2zzl5)}
  , (&v_1));
  RefArg_0_ref3e1grm1 X60Qtmp_124 = X60Qx_227;
  RefArg_0_ref3e1grm1 X60Qtmp_125 = X60Qx_228;
  seq_0_I0tuylb_ans73xenm X60Qx_229 = atQ_0_Iplgkpa1_deci2zzl5((X60Qt_0_IAarraySX52efX41rgX2e0X2eref3e1grm1S2_deci2zzl5){
    .a = {
      X60Qtmp_124, X60Qtmp_125}}
  );
  RefCase_0_ref3e1grm1 X60Qtmp_126 = c_3;
  seq_0_I0tuylb_ans73xenm X60Qtmp_127 = X60Qx_229;
  add_0_Iynujss1_deci2zzl5((&result_10), (Trial_0_deci2zzl5){
    .what_0 = (string_0_sysvq0asl){
      .bytes_0 = 8031153322933117438ull, .more_0 = (&strlit_0_I9558862877700344658_deci2zzl5)}
    , .c_0 = X60Qtmp_126, .got_0 = X60Qtmp_127, .complaint_0 = (string_0_sysvq0asl){
      .bytes_0 = 8031153322933117438ull, .more_0 = (&strlit_0_I3168175169437045975_deci2zzl5)}}
  );
  c_3 = caseOf_0_deci2zzl5((string_0_sysvq0asl){
    .bytes_0 = 1734960387ull, .more_0 = NIM_NIL}
  , (string_0_sysvq0asl){
    .bytes_0 = 8011186256084955902ull, .more_0 = (&strlit_0_I229820700697311527_deci2zzl5)}
  );
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&w_1));
  w_1 = answer_0_ref3e1grm1((&c_3), (string_0_sysvq0asl){
    .bytes_0 = 7022922050736580094ull, .more_0 = (&strlit_0_I2256239163249099293_deci2zzl5)}
  );
  NI64 smallest_0 = IL64(0);
  NI64* X60Qx_230;
  {
    seq_0_Iotb7mc_alg6wab0a* sX60Qh_879 = (&w_1.shape_0);
    {
      if  ((!(IL64(0) < (*sX60Qh_879).len_0))) {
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
          X60Qx_230 = (&(*(&(*sX60Qh_879))).data_0[IL64(0)]);
          returnLabelX60Qh_886: ;}}
      returnLabelX60Qh_882: ;}}
  {
    NI64 X60Qlf_65 = IL64(0);
    NI64 X60Qii_210 = X60Qlf_65;
    if  (X60Qii_210 < (*X60Qx_230)) {
      while  (NIM_TRUE) {
        {
          {
            NF64* X60Qii_212;
            {
              seq_0_Izimvvd1_ans73xenm* sX60Qh_887 = (&w_1.f_0);
              NI64 iX60Qh_888 = ((NI64)(IL64(2) * X60Qii_210));
              {
                if  ((!(iX60Qh_888 < (*sX60Qh_887).len_0))) {
                  panic_0_sysvq0asl((string_0_sysvq0asl){
                    .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
                  );}
                ;
                if  ((!(IL64(0) <= iX60Qh_888))) {
                  panic_0_sysvq0asl((string_0_sysvq0asl){
                    .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
                  );}
                ;
                {
                  {
                    X60Qii_212 = (&(*(&(*sX60Qh_887))).data_0[iX60Qh_888]);
                    returnLabelX60Qh_894: ;}}
                returnLabelX60Qh_890: ;}}
            NF64 X60Qii_213 = abs_1_sysvq0asl((*X60Qii_212));
            NF64* X60Qii_214 = getQ_8_Icpmxdm_ans73xenm((&w_1.f_0), ((NI64)(IL64(2) * smallest_0)));
            NF64 X60Qii_215 = abs_1_sysvq0asl((*X60Qii_214));
            if  (X60Qii_213 < X60Qii_215) {
              {
                smallest_0 = X60Qii_210;}}
            ;}
          X60Qii_210 = ((NI64)(X60Qii_210 + IL64(1)));}
        if (!(X60Qii_210 < (*X60Qx_230))) break;}}
    ;
    X60Qii_211: ;}
  XC2QXB4Qlx_19: ;
  putQ_8_I2kr6wk1_con0ljxz8((&w_1.f_0), ((NI64)(IL64(2) * smallest_0)), 0.0);
  RefArg_0_ref3e1grm1 X60Qx_235 = part_0_dectcgkg81((string_0_sysvq0asl){
    .bytes_0 = 7022922050736580094ull, .more_0 = (&strlit_0_I2256239163249099293_deci2zzl5)}
  , (&w_1));
  RefArray_0_ref3e1grm1 X60Qx_236 = answer_0_ref3e1grm1((&c_3), (string_0_sysvq0asl){
    .bytes_0 = 7311152426888291838ull, .more_0 = (&strlit_0_I14535803620912907909_deci2zzl5)}
  );
  RefArg_0_ref3e1grm1 X60Qx_237 = part_0_dectcgkg81((string_0_sysvq0asl){
    .bytes_0 = 7311152426888291838ull, .more_0 = (&strlit_0_I14535803620912907909_deci2zzl5)}
  , (&X60Qx_236));
  RefArg_0_ref3e1grm1 X60Qtmp_128 = X60Qx_235;
  RefArg_0_ref3e1grm1 X60Qtmp_129 = X60Qx_237;
  seq_0_I0tuylb_ans73xenm X60Qx_238 = atQ_0_Iplgkpa1_deci2zzl5((X60Qt_0_IAarraySX52efX41rgX2e0X2eref3e1grm1S2_deci2zzl5){
    .a = {
      X60Qtmp_128, X60Qtmp_129}}
  );
  RefCase_0_ref3e1grm1 X60Qtmp_130 = c_3;
  seq_0_I0tuylb_ans73xenm X60Qtmp_131 = X60Qx_238;
  add_0_Iynujss1_deci2zzl5((&result_10), (Trial_0_deci2zzl5){
    .what_0 = (string_0_sysvq0asl){
      .bytes_0 = 7812726576291799550ull, .more_0 = (&strlit_0_I827250085192739598_deci2zzl5)}
    , .c_0 = X60Qtmp_130, .got_0 = X60Qtmp_131, .complaint_0 = (string_0_sysvq0asl){
      .bytes_0 = 7310868735955329534ull, .more_0 = (&strlit_0_I8100688190045902549_deci2zzl5)}}
  );
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_236));
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_226));
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_214));
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_210));
  eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_209);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_208);
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_205));
  eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_204);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_203);
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_200));
  eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_199);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_198);
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_195));
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_194));
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&x_4));
  eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_183);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_182);
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&lower_0));
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_176));
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&r_2));
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_173));
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_170));
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_167));
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_153));
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&vh_1));
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&s_10));
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&u_1));
  eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_147);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_146);
  eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_145);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_144);
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_140));
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_132));
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&v_1));
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&w_1));
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_111));
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&values_1));
  return result_10;}
static inline seq_0_I0tuylb_ans73xenm newSeqUninit_0_Imja46cX60Qbody_0_deci2zzl5(NI64 sizeX60Qb_5){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_I0tuylb_ans73xenm result_12;
  if  (sizeX60Qb_5 == IL64(0)) {
    result_12 = (seq_0_I0tuylb_ans73xenm){
      .len_0 = sizeX60Qb_5, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_0;
    {
      {
        NI64 X60QconstRefTempX60Qh_897;
        LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qb_5, sizeof(RefArg_0_ref3e1grm1), &X60QconstRefTempX60Qh_897);
        memSize_0 = X60QconstRefTempX60Qh_897;
        if  (LENGC_OVF_) {
          goto XC2QXB4QctX60Qh_899;}
        ;
        XC2QXB4QczX60Qh_898: ;
        if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qb_5))) {
          goto XC2QXB4QceX60Qh_900;}
        ;
        XC2QXB4QctX60Qh_899: ;
        {
          memSize_0 = ((NI64)IL64(9223372036854775807));}
        XC2QXB4QceX60Qh_900: ;
        returnLabelX60Qh_901: ;}}
    void* X60Qx_239 = alloc_1_sysvq0asl(memSize_0);
    result_12 = (seq_0_I0tuylb_ans73xenm){
      .len_0 = sizeX60Qb_5, .data_0 = ((RefArg_0_ref3e1grm1*)X60Qx_239)}
    ;
    if  ((!(result_12.data_0 == NIM_NIL))) {
      string_0_sysvq0asl X60Qx_240 = (string_0_sysvq0asl){
        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
      ;}
    else {
      result_12.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_0);}
    ;}
  ;
  return result_12;}
static inline seq_0_Iotb7mc_alg6wab0a newSeqUninit_0_I7whkjh1X60Qbody_0_deci2zzl5(NI64 sizeX60Qb_7){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Iotb7mc_alg6wab0a result_13;
  if  (sizeX60Qb_7 == IL64(0)) {
    result_13 = (seq_0_Iotb7mc_alg6wab0a){
      .len_0 = sizeX60Qb_7, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_1;
    {
      {
        NI64 X60QconstRefTempX60Qh_917;
        LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qb_7, sizeof(NI64), &X60QconstRefTempX60Qh_917);
        memSize_1 = X60QconstRefTempX60Qh_917;
        if  (LENGC_OVF_) {
          goto XC2QXB4QctX60Qh_919;}
        ;
        XC2QXB4QczX60Qh_918: ;
        if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qb_7))) {
          goto XC2QXB4QceX60Qh_920;}
        ;
        XC2QXB4QctX60Qh_919: ;
        {
          memSize_1 = ((NI64)IL64(9223372036854775807));}
        XC2QXB4QceX60Qh_920: ;
        returnLabelX60Qh_921: ;}}
    void* X60Qx_241 = alloc_1_sysvq0asl(memSize_1);
    result_13 = (seq_0_Iotb7mc_alg6wab0a){
      .len_0 = sizeX60Qb_7, .data_0 = ((NI64*)X60Qx_241)}
    ;
    if  ((!(result_13.data_0 == NIM_NIL))) {
      string_0_sysvq0asl X60Qx_242 = (string_0_sysvq0asl){
        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
      ;}
    else {
      result_13.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_1);}
    ;}
  ;
  return result_13;}
static inline seq_0_Izimvvd1_ans73xenm newSeqUninit_0_I02czk9X60Qbody_0_deci2zzl5(NI64 sizeX60Qb_9){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Izimvvd1_ans73xenm result_14;
  if  (sizeX60Qb_9 == IL64(0)) {
    result_14 = (seq_0_Izimvvd1_ans73xenm){
      .len_0 = sizeX60Qb_9, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_2;
    {
      {
        NI64 X60QconstRefTempX60Qh_937;
        LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qb_9, sizeof(NF64), &X60QconstRefTempX60Qh_937);
        memSize_2 = X60QconstRefTempX60Qh_937;
        if  (LENGC_OVF_) {
          goto XC2QXB4QctX60Qh_939;}
        ;
        XC2QXB4QczX60Qh_938: ;
        if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qb_9))) {
          goto XC2QXB4QceX60Qh_940;}
        ;
        XC2QXB4QctX60Qh_939: ;
        {
          memSize_2 = ((NI64)IL64(9223372036854775807));}
        XC2QXB4QceX60Qh_940: ;
        returnLabelX60Qh_941: ;}}
    void* X60Qx_243 = alloc_1_sysvq0asl(memSize_2);
    result_14 = (seq_0_Izimvvd1_ans73xenm){
      .len_0 = sizeX60Qb_9, .data_0 = ((NF64*)X60Qx_243)}
    ;
    if  ((!(result_14.data_0 == NIM_NIL))) {
      string_0_sysvq0asl X60Qx_244 = (string_0_sysvq0asl){
        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
      ;}
    else {
      result_14.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_2);}
    ;}
  ;
  return result_14;}
static inline seq_0_Ijmiee61_con0ljxz8 newSeqUninit_0_Igtmzv6X60Qbody_0_deci2zzl5(NI64 sizeX60Qb_11){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Ijmiee61_con0ljxz8 result_15;
  if  (sizeX60Qb_11 == IL64(0)) {
    result_15 = (seq_0_Ijmiee61_con0ljxz8){
      .len_0 = sizeX60Qb_11, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_3;
    {
      {
        NI64 X60QconstRefTempX60Qh_957;
        LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qb_11, sizeof(NU64), &X60QconstRefTempX60Qh_957);
        memSize_3 = X60QconstRefTempX60Qh_957;
        if  (LENGC_OVF_) {
          goto XC2QXB4QctX60Qh_959;}
        ;
        XC2QXB4QczX60Qh_958: ;
        if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qb_11))) {
          goto XC2QXB4QceX60Qh_960;}
        ;
        XC2QXB4QctX60Qh_959: ;
        {
          memSize_3 = ((NI64)IL64(9223372036854775807));}
        XC2QXB4QceX60Qh_960: ;
        returnLabelX60Qh_961: ;}}
    void* X60Qx_245 = alloc_1_sysvq0asl(memSize_3);
    result_15 = (seq_0_Ijmiee61_con0ljxz8){
      .len_0 = sizeX60Qb_11, .data_0 = ((NU64*)X60Qx_245)}
    ;
    if  ((!(result_15.data_0 == NIM_NIL))) {
      string_0_sysvq0asl X60Qx_246 = (string_0_sysvq0asl){
        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
      ;}
    else {
      result_15.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_3);}
    ;}
  ;
  return result_15;}
seq_0_I0tuylb_ans73xenm atQ_0_Iplgkpa1_deci2zzl5(X60Qt_0_IAarraySX52efX41rgX2e0X2eref3e1grm1S2_deci2zzl5 a_26){
  seq_0_I0tuylb_ans73xenm result_34;
  result_34 = newSeqUninit_0_Imja46cX60Qbody_0_deci2zzl5(((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1))));
  if  ((!(result_34.data_0 == NIM_NIL))) {
    NI64 i_24 = IL64(0);
    if  (i_24 < ((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))) {
      while  (NIM_TRUE) {
        result_34.data_0[i_24] = a_26.a[((NI)((NI64)(i_24 + ((NI64)((NI64)IL64(0))))))];
        i_24 = ((NI64)(i_24 + IL64(1)));
        if (!(i_24 < ((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1))))) break;}}
    ;
    XC2QXB4Qlx_1: ;}
  else {
    eQdestroyQ_AarraySX52efX41rgX2e0X2eref3e1grm1S2_0_deci2zzl5((&a_26));}
  ;
  return result_34;}
static inline void add_0_Iynujss1_deci2zzl5(seq_0_I2itfz61_deci2zzl5* s_23, Trial_0_deci2zzl5 elem_5){
  NB8 LENGC_OVF_ = NIM_FALSE;
  NB8 fenced_1;
  {
    {
      fenced_1 = NIM_FALSE;
      returnLabelX60Qh_1043: ;}}
  NI64 L_1 = (*s_23).len_0;
  {
    NI64 X60Qx_261;
    {
      seq_0_I2itfz61_deci2zzl5 sX60Qh_1044 = (*s_23);
      {
        if  ((!(sX60Qh_1044.data_0 == NIM_NIL))) {
          {
            NI64 X60QxX60Qh_1047 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_1044.data_0)));
            X60Qx_261 = X60QxX60Qh_1047;}}
        else {
          {
            X60Qx_261 = IL64(0);}}
        ;
        returnLabelX60Qh_1048: ;}}
    if  ((!(X60Qx_261 < ((NI64)(((NI64)(L_1 * sizeof(Trial_0_deci2zzl5))) + sizeof(Trial_0_deci2zzl5)))))) {
      goto X60QL_260;}
    ;
    {
      NB8 X60Qx_262;
      {
        {
          NI64 X60QxX60Qh_1052;
          {
            seq_0_I2itfz61_deci2zzl5 sX60Qh_1059 = (*s_23);
            {
              if  ((!(sX60Qh_1059.data_0 == NIM_NIL))) {
                {
                  NI64 X60QxX60Qh_1062 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_1059.data_0)));
                  X60QxX60Qh_1052 = X60QxX60Qh_1062;}}
              else {
                {
                  X60QxX60Qh_1052 = IL64(0);}}
              ;
              returnLabelX60Qh_1063: ;}}
          NI64 oldCapX60Qh_1053 = ((NI64)_Qlengc_sdiv64(X60QxX60Qh_1052, sizeof(Trial_0_deci2zzl5)));
          NI64 newCapX60Qh_1054 = recalcCap_0_sysvq0asl(oldCapX60Qh_1053, IL64(1));
          NI64 memSizeX60Qh_1055;
          {
            {
              NI64 X60QconstRefTempX60Qh_1066;
              LENGC_OVF_ = __builtin_mul_overflow(newCapX60Qh_1054, sizeof(Trial_0_deci2zzl5), &X60QconstRefTempX60Qh_1066);
              memSizeX60Qh_1055 = X60QconstRefTempX60Qh_1066;
              if  (LENGC_OVF_) {
                goto XC2QXB4QctX60Qh_1068;}
              ;
              XC2QXB4QczX60Qh_1067: ;
              if  ((!(((NI64)IL64(4611686018427387903)) < newCapX60Qh_1054))) {
                goto XC2QXB4QceX60Qh_1069;}
              ;
              XC2QXB4QctX60Qh_1068: ;
              {
                memSizeX60Qh_1055 = ((NI64)IL64(9223372036854775807));}
              XC2QXB4QceX60Qh_1069: ;
              returnLabelX60Qh_1070: ;}}
          void* X60QxX60Qh_1056 = realloc_1_sysvq0asl(((void*)((void*)(*s_23).data_0)), memSizeX60Qh_1055);
          Trial_0_deci2zzl5* pX60Qh_1057 = ((Trial_0_deci2zzl5*)X60QxX60Qh_1056);
          if  (pX60Qh_1057 == NIM_NIL) {
            oomHandler_0_sysvq0asl(memSizeX60Qh_1055);
            X60Qx_262 = NIM_FALSE;}
          else {
            (*s_23).data_0 = pX60Qh_1057;
            X60Qx_262 = NIM_TRUE;}
          ;
          returnLabelX60Qh_1058: ;}}
      if  (X60Qx_262) {
        goto X60QL_260;}
      ;}
    seqFenceExit_0_sysvq0asl(fenced_1);
    {
      {
        nimStrDestroy((*(&elem_5)).complaint_0);
        {
          seq_0_I0tuylb_ans73xenm sX60Qh_1073 = (*(&elem_5)).got_0;
          {
            if  ((!(sX60Qh_1073.data_0 == NIM_NIL))) {
              {
                NI64 iX60Qh_1074 = IL64(0);
                if  (iX60Qh_1074 < sX60Qh_1073.len_0) {
                  while  (NIM_TRUE) {
                    {
                      eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&sX60Qh_1073.data_0[iX60Qh_1074]));
                      iX60Qh_1074 = ((NI64)(iX60Qh_1074 + IL64(1)));}
                    if (!(iX60Qh_1074 < sX60Qh_1073.len_0)) break;}}
                ;
                XC2QXB4QlxX60Qh_1075: ;
                NB8 fencedX60Qh_1076;
                {
                  {
                    fencedX60Qh_1076 = NIM_FALSE;
                    returnLabelX60Qh_1079: ;}}
                dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1073.data_0)));
                seqFenceExit_0_sysvq0asl(fencedX60Qh_1076);}}
            ;
            returnLabelX60Qh_1077: ;}}
        eQdestroyQ_SX52efX43aseX2e0X2eref3e1grm1_0_ref3e1grm1((&(*(&elem_5)).c_0));
        nimStrDestroy((*(&elem_5)).what_0);
        returnLabelX60Qh_1072: ;}}}
  goto X60QL_259;
  X60QL_260: ;
  {
    (*s_23).data_0[L_1] = elem_5;
    NI64* X60Qdesugar_1 = (&(*s_23).len_0);
    (*X60Qdesugar_1) = ((NI64)((*X60Qdesugar_1) + IL64(1)));
    seqFenceExit_0_sysvq0asl(fenced_1);}
  X60QL_259: ;}
seq_0_I0tuylb_ans73xenm atQ_0_Iefitiq_deci2zzl5(X60Qt_0_IAarraySX52efX41rgX2e0X2eref3e1grm1S3_deci2zzl5 a_27){
  seq_0_I0tuylb_ans73xenm result_36;
  result_36 = newSeqUninit_0_Imja46cX60Qbody_0_deci2zzl5(((NI64)(((NI64)(((NI64)((NI64)IL64(2))) - ((NI64)((NI64)IL64(0))))) + IL64(1))));
  if  ((!(result_36.data_0 == NIM_NIL))) {
    NI64 i_25 = IL64(0);
    if  (i_25 < ((NI64)(((NI64)(((NI64)((NI64)IL64(2))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))) {
      while  (NIM_TRUE) {
        result_36.data_0[i_25] = a_27.a[((NI)((NI64)(i_25 + ((NI64)((NI64)IL64(0))))))];
        i_25 = ((NI64)(i_25 + IL64(1)));
        if (!(i_25 < ((NI64)(((NI64)(((NI64)((NI64)IL64(2))) - ((NI64)((NI64)IL64(0))))) + IL64(1))))) break;}}
    ;
    XC2QXB4Qlx_1: ;}
  else {
    eQdestroyQ_AarraySX52efX41rgX2e0X2eref3e1grm1S3_0_deci2zzl5((&a_27));}
  ;
  return result_36;}
seq_0_Izimvvd1_ans73xenm atQ_0_Itn8o861_deci2zzl5(X60Qt_0_IAarrayAfS64ZS9_deci2zzl5 a_31){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Izimvvd1_ans73xenm result_44;
  {
    NI64 sizeX60QbX60Qh_1080 = ((NI64)(((NI64)(((NI64)((NI64)IL64(8))) - ((NI64)((NI64)IL64(0))))) + IL64(1)));
    {
      if  (sizeX60QbX60Qh_1080 == IL64(0)) {
        result_44 = (seq_0_Izimvvd1_ans73xenm){
          .len_0 = sizeX60QbX60Qh_1080, .data_0 = NIM_NIL}
        ;}
      else {
        NI64 memSizeX60Qh_1082;
        {
          {
            NI64 X60QconstRefTempX60Qh_1088;
            LENGC_OVF_ = __builtin_mul_overflow(sizeX60QbX60Qh_1080, sizeof(NF64), &X60QconstRefTempX60Qh_1088);
            memSizeX60Qh_1082 = X60QconstRefTempX60Qh_1088;
            if  (LENGC_OVF_) {
              goto XC2QXB4QctX60Qh_1090;}
            ;
            XC2QXB4QczX60Qh_1089: ;
            if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60QbX60Qh_1080))) {
              goto XC2QXB4QceX60Qh_1091;}
            ;
            XC2QXB4QctX60Qh_1090: ;
            {
              memSizeX60Qh_1082 = ((NI64)IL64(9223372036854775807));}
            XC2QXB4QceX60Qh_1091: ;
            returnLabelX60Qh_1092: ;}}
        void* X60QxX60Qh_1083 = alloc_1_sysvq0asl(memSizeX60Qh_1082);
        result_44 = (seq_0_Izimvvd1_ans73xenm){
          .len_0 = sizeX60QbX60Qh_1080, .data_0 = ((NF64*)X60QxX60Qh_1083)}
        ;
        if  ((!(result_44.data_0 == NIM_NIL))) {
          string_0_sysvq0asl X60QxX60Qh_1084 = (string_0_sysvq0asl){
            .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
          ;}
        else {
          result_44.len_0 = IL64(0);
          oomHandler_0_sysvq0asl(memSizeX60Qh_1082);}
        ;}
      ;
      returnLabelX60Qh_1085: ;}}
  if  ((!(result_44.data_0 == NIM_NIL))) {
    NI64 i_29 = IL64(0);
    if  (i_29 < ((NI64)(((NI64)(((NI64)((NI64)IL64(8))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))) {
      while  (NIM_TRUE) {
        result_44.data_0[i_29] = a_31.a[((NI)((NI64)(i_29 + ((NI64)((NI64)IL64(0))))))];
        i_29 = ((NI64)(i_29 + IL64(1)));
        if (!(i_29 < ((NI64)(((NI64)(((NI64)((NI64)IL64(8))) - ((NI64)((NI64)IL64(0))))) + IL64(1))))) break;}}
    ;
    XC2QXB4Qlx_1: ;}
  else {
    }
  ;
  return result_44;}
seq_0_I0tuylb_ans73xenm atQ_0_Iw2yr7t_deci2zzl5(X60Qt_0_IAarraySX52efX41rgX2e0X2eref3e1grm1S1_deci2zzl5 a_32){
  seq_0_I0tuylb_ans73xenm result_45;
  result_45 = newSeqUninit_0_Imja46cX60Qbody_0_deci2zzl5(((NI64)(((NI64)(((NI64)((NI64)IL64(0))) - ((NI64)((NI64)IL64(0))))) + IL64(1))));
  if  ((!(result_45.data_0 == NIM_NIL))) {
    NI64 i_30 = IL64(0);
    if  (i_30 < ((NI64)(((NI64)(((NI64)((NI64)IL64(0))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))) {
      while  (NIM_TRUE) {
        result_45.data_0[i_30] = a_32.a[((NI)((NI64)(i_30 + ((NI64)((NI64)IL64(0))))))];
        i_30 = ((NI64)(i_30 + IL64(1)));
        if (!(i_30 < ((NI64)(((NI64)(((NI64)((NI64)IL64(0))) - ((NI64)((NI64)IL64(0))))) + IL64(1))))) break;}}
    ;
    XC2QXB4Qlx_1: ;}
  else {
    eQdestroyQ_AarraySX52efX41rgX2e0X2eref3e1grm1S1_0_deci2zzl5((&a_32));}
  ;
  return result_45;}
seq_0_Izimvvd1_ans73xenm atQ_0_I4v3lrz_deci2zzl5(X60Qt_0_IAarrayAfS64ZS4_deci2zzl5 a_33){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Izimvvd1_ans73xenm result_46;
  {
    NI64 sizeX60QbX60Qh_1093 = ((NI64)(((NI64)(((NI64)((NI64)IL64(3))) - ((NI64)((NI64)IL64(0))))) + IL64(1)));
    {
      if  (sizeX60QbX60Qh_1093 == IL64(0)) {
        result_46 = (seq_0_Izimvvd1_ans73xenm){
          .len_0 = sizeX60QbX60Qh_1093, .data_0 = NIM_NIL}
        ;}
      else {
        NI64 memSizeX60Qh_1095;
        {
          {
            NI64 X60QconstRefTempX60Qh_1101;
            LENGC_OVF_ = __builtin_mul_overflow(sizeX60QbX60Qh_1093, sizeof(NF64), &X60QconstRefTempX60Qh_1101);
            memSizeX60Qh_1095 = X60QconstRefTempX60Qh_1101;
            if  (LENGC_OVF_) {
              goto XC2QXB4QctX60Qh_1103;}
            ;
            XC2QXB4QczX60Qh_1102: ;
            if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60QbX60Qh_1093))) {
              goto XC2QXB4QceX60Qh_1104;}
            ;
            XC2QXB4QctX60Qh_1103: ;
            {
              memSizeX60Qh_1095 = ((NI64)IL64(9223372036854775807));}
            XC2QXB4QceX60Qh_1104: ;
            returnLabelX60Qh_1105: ;}}
        void* X60QxX60Qh_1096 = alloc_1_sysvq0asl(memSizeX60Qh_1095);
        result_46 = (seq_0_Izimvvd1_ans73xenm){
          .len_0 = sizeX60QbX60Qh_1093, .data_0 = ((NF64*)X60QxX60Qh_1096)}
        ;
        if  ((!(result_46.data_0 == NIM_NIL))) {
          string_0_sysvq0asl X60QxX60Qh_1097 = (string_0_sysvq0asl){
            .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
          ;}
        else {
          result_46.len_0 = IL64(0);
          oomHandler_0_sysvq0asl(memSizeX60Qh_1095);}
        ;}
      ;
      returnLabelX60Qh_1098: ;}}
  if  ((!(result_46.data_0 == NIM_NIL))) {
    NI64 i_31 = IL64(0);
    if  (i_31 < ((NI64)(((NI64)(((NI64)((NI64)IL64(3))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))) {
      while  (NIM_TRUE) {
        result_46.data_0[i_31] = a_33.a[((NI)((NI64)(i_31 + ((NI64)((NI64)IL64(0))))))];
        i_31 = ((NI64)(i_31 + IL64(1)));
        if (!(i_31 < ((NI64)(((NI64)(((NI64)((NI64)IL64(3))) - ((NI64)((NI64)IL64(0))))) + IL64(1))))) break;}}
    ;
    XC2QXB4Qlx_1: ;}
  else {
    }
  ;
  return result_46;}
static inline string_0_sysvq0asl* getQ_11_IggvztrX60Qbody_0_deci2zzl5(openArray_0_Ig73pnk_alg6wab0a xX60Qb_7, NI64 idxX60Qb_2){
  string_0_sysvq0asl* result_59;
  result_59 = (&xX60Qb_7.a_0[idxX60Qb_2]);
  return result_59;}
static inline RefCase_0_ref3e1grm1* getQ_11_Iq4ir5q1X60Qbody_0_deci2zzl5(openArray_0_Is78vjs1_con0ljxz8 xX60Qb_8, NI64 idxX60Qb_3){
  RefCase_0_ref3e1grm1* result_67;
  result_67 = (&xX60Qb_8.a_0[idxX60Qb_3]);
  return result_67;}
void eQdestroy_1_Ij7gs7m_deci2zzl5(seq_0_I2itfz61_deci2zzl5 s_57){
  if  ((!(s_57.data_0 == NIM_NIL))) {
    {
      NI64 i_36 = IL64(0);
      if  (i_36 < s_57.len_0) {
        while  (NIM_TRUE) {
          {
            {
              Trial_0_deci2zzl5* destX60Qh_1158 = (&s_57.data_0[i_36]);
              {
                nimStrDestroy((*destX60Qh_1158).complaint_0);
                {
                  seq_0_I0tuylb_ans73xenm sX60Qh_1160 = (*destX60Qh_1158).got_0;
                  {
                    if  ((!(sX60Qh_1160.data_0 == NIM_NIL))) {
                      {
                        NI64 iX60Qh_1161 = IL64(0);
                        if  (iX60Qh_1161 < sX60Qh_1160.len_0) {
                          while  (NIM_TRUE) {
                            {
                              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&sX60Qh_1160.data_0[iX60Qh_1161]));
                              iX60Qh_1161 = ((NI64)(iX60Qh_1161 + IL64(1)));}
                            if (!(iX60Qh_1161 < sX60Qh_1160.len_0)) break;}}
                        ;
                        XC2QXB4QlxX60Qh_1162: ;
                        NB8 fencedX60Qh_1163;
                        {
                          {
                            fencedX60Qh_1163 = NIM_FALSE;
                            returnLabelX60Qh_1166: ;}}
                        dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1160.data_0)));
                        seqFenceExit_0_sysvq0asl(fencedX60Qh_1163);}}
                    ;
                    returnLabelX60Qh_1164: ;}}
                eQdestroyQ_SX52efX43aseX2e0X2eref3e1grm1_0_ref3e1grm1((&(*destX60Qh_1158).c_0));
                nimStrDestroy((*destX60Qh_1158).what_0);
                returnLabelX60Qh_1159: ;}}
            i_36 = ((NI64)(i_36 + IL64(1)));}
          if (!(i_36 < s_57.len_0)) break;}}
      ;
      XC2QXB4Qlx_1: ;
      NB8 fenced_4;
      {
        {
          fenced_4 = NIM_FALSE;
          returnLabelX60Qh_1168: ;}}
      dealloc_1_sysvq0asl(((void*)((void*)s_57.data_0)));
      seqFenceExit_0_sysvq0asl(fenced_4);}}
  ;}
void eQdestroyQ_AarraySX52efX41rgX2e0X2eref3e1grm1S2_0_deci2zzl5(X60Qt_0_IAarraySX52efX41rgX2e0X2eref3e1grm1S2_deci2zzl5* dest_0){
  NI idx_0 = IL64(0);
  if  (idx_0 < IL64(2)) {
    while  (NIM_TRUE) {
      eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&(*dest_0).a[idx_0]));
      idx_0 = ((NI)(idx_0 + IL64(1)));
      if (!(idx_0 < IL64(2))) break;}}
  ;
  XC2QXB4Qlx_1: ;}
void eQdestroyQ_AarraySX52efX41rgX2e0X2eref3e1grm1S3_0_deci2zzl5(X60Qt_0_IAarraySX52efX41rgX2e0X2eref3e1grm1S3_deci2zzl5* dest_0){
  NI idx_0 = IL64(0);
  if  (idx_0 < IL64(3)) {
    while  (NIM_TRUE) {
      eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&(*dest_0).a[idx_0]));
      idx_0 = ((NI)(idx_0 + IL64(1)));
      if (!(idx_0 < IL64(3))) break;}}
  ;
  XC2QXB4Qlx_1: ;}
void eQdestroyQ_AarraySX52efX41rgX2e0X2eref3e1grm1S1_0_deci2zzl5(X60Qt_0_IAarraySX52efX41rgX2e0X2eref3e1grm1S1_deci2zzl5* dest_0){
  NI idx_0 = IL64(0);
  if  (idx_0 < IL64(1)) {
    while  (NIM_TRUE) {
      eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&(*dest_0).a[idx_0]));
      idx_0 = ((NI)(idx_0 + IL64(1)));
      if (!(idx_0 < IL64(1))) break;}}
  ;
  XC2QXB4Qlx_1: ;}
static inline openArray_0_Ig73pnk_alg6wab0a toOpenArray_1_I6b60gk1_con0ljxz8(seq_0_Ixdx2fh1_alg6wab0a* s_84){
  openArray_0_Ig73pnk_alg6wab0a result_140;
  string_0_sysvq0asl* X60Qx_2235;
  {
    {
      X60Qx_2235 = (*s_84).data_0;
      returnLabelX60Qh_814: ;}}
  result_140 = (openArray_0_Ig73pnk_alg6wab0a){
    .a_0 = X60Qx_2235, .len_0 = (*s_84).len_0}
  ;
  return result_140;}
static inline NI64 len_6_Igv2wyu1_con0ljxz8(openArray_0_Ig73pnk_alg6wab0a a_73){
  NI64 result_229;
  result_229 = a_73.len_0;
  return result_229;}
static inline openArray_0_Is78vjs1_con0ljxz8 toOpenArray_1_I95j6tz_con0ljxz8(seq_0_Ikibori_con0ljxz8* s_87){
  openArray_0_Is78vjs1_con0ljxz8 result_145;
  RefCase_0_ref3e1grm1* X60Qx_2238;
  {
    {
      X60Qx_2238 = (*s_87).data_0;
      returnLabelX60Qh_817: ;}}
  result_145 = (openArray_0_Is78vjs1_con0ljxz8){
    .a_0 = X60Qx_2238, .len_0 = (*s_87).len_0}
  ;
  return result_145;}
static inline NI64 len_6_Ijtdt35_con0ljxz8(openArray_0_Is78vjs1_con0ljxz8 a_74){
  NI64 result_237;
  result_237 = a_74.len_0;
  return result_237;}
static inline NI64* getQ_8_Ii9b88k_ans73xenm(seq_0_Iotb7mc_alg6wab0a* s_9, NI64 i_5){
  if  ((!(i_5 < (*s_9).len_0))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
    );}
  ;
  if  ((!(IL64(0) <= i_5))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
    );}
  ;
  NI64* resultX60Qwres_0;
  {
    {
      resultX60Qwres_0 = (&(*(&(*s_9))).data_0[i_5]);
      returnLabelX60Qh_1160: ;}}
  return resultX60Qwres_0;}
static inline NF64* getQ_8_Icpmxdm_ans73xenm(seq_0_Izimvvd1_ans73xenm* s_5, NI64 i_3){
  if  ((!(i_3 < (*s_5).len_0))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
    );}
  ;
  if  ((!(IL64(0) <= i_3))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
    );}
  ;
  NF64* resultX60Qwres_0;
  {
    {
      resultX60Qwres_0 = (&(*(&(*s_5))).data_0[i_3]);
      returnLabelX60Qh_1153: ;}}
  return resultX60Qwres_0;}
static inline void putQ_8_I2kr6wk1_con0ljxz8(seq_0_Izimvvd1_ans73xenm* s_78, NI64 i_22, NF64 elem_20){
  if  ((!(i_22 < (*s_78).len_0))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I254376287442003950_bufycwoyy1)}
    );}
  ;
  if  ((!(IL64(0) <= i_22))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I5800680306735620323_bufycwoyy1)}
    );}
  ;
  {
    {
      (*s_78).data_0[i_22] = elem_20;
      returnLabelX60Qh_805: ;}}}
static inline void eQwasMoved_1_I3w89lf_ans73xenm(seq_0_I0tuylb_ans73xenm* s_45){
  (*s_45).len_0 = IL64(0);
  (*s_45).data_0 = NIM_NIL;}
static inline void add_0_Irfqsxp_con0ljxz8(seq_0_Izimvvd1_ans73xenm* s_55, NF64 elem_14){
  NB8 LENGC_OVF_ = NIM_FALSE;
  NB8 fenced_3;
  {
    {
      fenced_3 = NIM_FALSE;
      returnLabelX60Qh_481: ;}}
  NI64 L_3 = (*s_55).len_0;
  {
    NI64 X60Qx_2195;
    {
      seq_0_Izimvvd1_ans73xenm sX60Qh_482 = (*s_55);
      {
        if  ((!(sX60Qh_482.data_0 == NIM_NIL))) {
          {
            NI64 X60QxX60Qh_485 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_482.data_0)));
            X60Qx_2195 = X60QxX60Qh_485;}}
        else {
          {
            X60Qx_2195 = IL64(0);}}
        ;
        returnLabelX60Qh_486: ;}}
    if  ((!(X60Qx_2195 < ((NI64)(((NI64)(L_3 * sizeof(NF64))) + sizeof(NF64)))))) {
      goto X60QL_2194;}
    ;
    {
      NB8 X60Qx_2196;
      {
        {
          NI64 X60QxX60Qh_490;
          {
            seq_0_Izimvvd1_ans73xenm sX60Qh_497 = (*s_55);
            {
              if  ((!(sX60Qh_497.data_0 == NIM_NIL))) {
                {
                  NI64 X60QxX60Qh_500 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_497.data_0)));
                  X60QxX60Qh_490 = X60QxX60Qh_500;}}
              else {
                {
                  X60QxX60Qh_490 = IL64(0);}}
              ;
              returnLabelX60Qh_501: ;}}
          NI64 oldCapX60Qh_491 = ((NI64)_Qlengc_sdiv64(X60QxX60Qh_490, sizeof(NF64)));
          NI64 newCapX60Qh_492 = recalcCap_0_sysvq0asl(oldCapX60Qh_491, IL64(1));
          NI64 memSizeX60Qh_493;
          {
            {
              NI64 X60QconstRefTempX60Qh_504;
              LENGC_OVF_ = __builtin_mul_overflow(newCapX60Qh_492, sizeof(NF64), &X60QconstRefTempX60Qh_504);
              memSizeX60Qh_493 = X60QconstRefTempX60Qh_504;
              if  (LENGC_OVF_) {
                goto XC2QXB4QctX60Qh_506;}
              ;
              XC2QXB4QczX60Qh_505: ;
              if  ((!(((NI64)IL64(4611686018427387903)) < newCapX60Qh_492))) {
                goto XC2QXB4QceX60Qh_507;}
              ;
              XC2QXB4QctX60Qh_506: ;
              {
                memSizeX60Qh_493 = ((NI64)IL64(9223372036854775807));}
              XC2QXB4QceX60Qh_507: ;
              returnLabelX60Qh_508: ;}}
          void* X60QxX60Qh_494 = realloc_1_sysvq0asl(((void*)((void*)(*s_55).data_0)), memSizeX60Qh_493);
          NF64* pX60Qh_495 = ((NF64*)X60QxX60Qh_494);
          if  (pX60Qh_495 == NIM_NIL) {
            oomHandler_0_sysvq0asl(memSizeX60Qh_493);
            X60Qx_2196 = NIM_FALSE;}
          else {
            (*s_55).data_0 = pX60Qh_495;
            X60Qx_2196 = NIM_TRUE;}
          ;
          returnLabelX60Qh_496: ;}}
      if  (X60Qx_2196) {
        goto X60QL_2194;}
      ;}
    seqFenceExit_0_sysvq0asl(fenced_3);}
  goto X60QL_2193;
  X60QL_2194: ;
  {
    (*s_55).data_0[L_3] = elem_14;
    NI64* X60Qdesugar_3 = (&(*s_55).len_0);
    (*X60Qdesugar_3) = ((NI64)((*X60Qdesugar_3) + IL64(1)));
    seqFenceExit_0_sysvq0asl(fenced_3);}
  X60QL_2193: ;}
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
static inline NF64 abs_1_sysvq0asl(NF64 x_378){
  NF64 result_246;
  NU64 X60Qxc_2;
  {
    {
      memcpy((&X60Qxc_2), (&x_378), ((size_t)sizeof(NU64)));
      returnLabelX60Qh_1948: ;}}
  NU64 X60Qxc_3 = ((NU64)(X60Qxc_2 & ((NU64)9223372036854775807ull)));
  NF64 X60Qxc_4;
  {
    {
      memcpy((&X60Qxc_4), (&X60Qxc_3), ((size_t)sizeof(NF64)));
      returnLabelX60Qh_1952: ;}}
  result_246 = X60Qxc_4;
  return result_246;}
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
