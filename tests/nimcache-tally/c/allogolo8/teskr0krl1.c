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
typedef struct RefCase_0_ref3e1grm1 RefCase_0_ref3e1grm1;
typedef struct RefArg_0_ref3e1grm1 RefArg_0_ref3e1grm1;
typedef struct Trial_0_deci2zzl5 Trial_0_deci2zzl5;
typedef struct LongString_0_sysvq0asl LongString_0_sysvq0asl;
typedef struct openArray_0_Ig73pnk_alg6wab0a{
  string_0_sysvq0asl* a_0;
  NI64 len_0;}
openArray_0_Ig73pnk_alg6wab0a;
typedef struct openArray_0_Is78vjs1_con0ljxz8{
  RefCase_0_ref3e1grm1* a_0;
  NI64 len_0;}
openArray_0_Is78vjs1_con0ljxz8;
typedef struct seq_0_I0tuylb_ans73xenm{
  NI64 len_0;
  RefArg_0_ref3e1grm1* data_0;}
seq_0_I0tuylb_ans73xenm;
typedef struct openArray_0_Iaqioqj1_teskr0krl1{
  Trial_0_deci2zzl5* a_0;
  NI64 len_0;}
openArray_0_Iaqioqj1_teskr0krl1;
typedef struct seq_0_Ixdx2fh1_alg6wab0a{
  NI64 len_0;
  string_0_sysvq0asl* data_0;}
seq_0_Ixdx2fh1_alg6wab0a;
typedef struct seq_0_Ikibori_con0ljxz8{
  NI64 len_0;
  RefCase_0_ref3e1grm1* data_0;}
seq_0_Ikibori_con0ljxz8;
typedef struct seq_0_I2itfz61_deci2zzl5{
  NI64 len_0;
  Trial_0_deci2zzl5* data_0;}
seq_0_I2itfz61_deci2zzl5;
typedef struct string_0_sysvq0asl{
  NU64 bytes_0;
  LongString_0_sysvq0asl* more_0;}
string_0_sysvq0asl;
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
typedef struct X60Qt_0_IAarraySX52efX41rgX2e0X2eref3e1grm1S1_deci2zzl5{
  RefArg_0_ref3e1grm1 a[IL64(1)];}
X60Qt_0_IAarraySX52efX41rgX2e0X2eref3e1grm1S1_deci2zzl5;
typedef struct LongString_0_sysvq0asl{
  NI64 fullLen_0;
  NI64 rc_0;
  NI64 capImpl_0;
  NC8 data_0[];}
LongString_0_sysvq0asl;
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
typedef struct RefFile_0_ref3e1grm1{
  string_0_sysvq0asl numpy_0;
  string_0_sysvq0asl scipy_0;
  string_0_sysvq0asl scikitLearn_0;
  string_0_sysvq0asl function_0;
  seq_0_Ikibori_con0ljxz8 cases_0;
  seq_0_Ixdx2fh1_alg6wab0a problems_0;}
RefFile_0_ref3e1grm1;
typedef struct Finding_0_dectcgkg81{
  NB8 ok_0;
  NF64 back_0;
  NF64 square_0;
  NF64 values_0;
  seq_0_Ixdx2fh1_alg6wab0a problems_0;}
Finding_0_dectcgkg81;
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
extern N_NOINLINE void X60Qini_0_sysvq0asl(void);
extern N_NOINLINE void X60Qini_0_syn1lfpjv(void);
extern seq_0_Ixdx2fh1_alg6wab0a decompositionCases_0_dectcgkg81(void);
static inline openArray_0_Ig73pnk_alg6wab0a toOpenArray_1_I6b60gk1_con0ljxz8(seq_0_Ixdx2fh1_alg6wab0a* s_84);
static inline NI64 len_6_Igv2wyu1_con0ljxz8(openArray_0_Ig73pnk_alg6wab0a a_73);
extern RefFile_0_ref3e1grm1 parseReference_0_ref3e1grm1(string_0_sysvq0asl text_0);
static inline NI64 len_3_Ixq6taz_alg6wab0a(seq_0_Ixdx2fh1_alg6wab0a s_17);
extern N_NOINLINE void __attribute__((noreturn)) failedAssertImpl_0_assy765wm(string_0_sysvq0asl msg_1);
static inline openArray_0_Is78vjs1_con0ljxz8 toOpenArray_1_I95j6tz_con0ljxz8(seq_0_Ikibori_con0ljxz8* s_87);
static inline NI64 len_6_Ijtdt35_con0ljxz8(openArray_0_Is78vjs1_con0ljxz8 a_74);
extern seq_0_I0tuylb_ans73xenm eQdup_1_Iagbclt_ans73xenm(seq_0_I0tuylb_ans73xenm a_33);
extern string_0_sysvq0asl answerText_0_ref3e1grm1(RefCase_0_ref3e1grm1* c_6, string_0_sysvq0asl name_6);
extern NB8 eqQ_21_sysvq0asl(string_0_sysvq0asl a_68, string_0_sysvq0asl b_18);
extern RefArg_0_ref3e1grm1 refused_0_dectcgkg81(void);
extern void eQdestroy_1_Iyihpmo1_ans73xenm(seq_0_I0tuylb_ans73xenm s_44);
extern seq_0_I0tuylb_ans73xenm atQ_0_Iw2yr7t_deci2zzl5(X60Qt_0_IAarraySX52efX41rgX2e0X2eref3e1grm1S1_deci2zzl5 a_32);
extern Finding_0_dectcgkg81 judge_0_dectcgkg81(RefCase_0_ref3e1grm1* c_3, seq_0_I0tuylb_ans73xenm got_3);
static inline string_0_sysvq0asl nimStrDup(string_0_sysvq0asl s_51);
static inline string_0_sysvq0asl* getQ_8_Io06vsh1_dra68ls39(seq_0_Ixdx2fh1_alg6wab0a* s_49, NI64 i_23);
extern NI64 len_4_sysvq0asl(string_0_sysvq0asl s_38);
extern string_0_sysvq0asl newStringOfCap_0_sysvq0asl(NI64 len_8);
extern void add_2_sysvq0asl(string_0_sysvq0asl* s_61, string_0_sysvq0asl part_0);
extern void write_0_syn1lfpjv(X60Qt_0_IArefSX46ileX4fbjX2e0X2esyn1lfpjv_fil5gtkhy* f_6, string_0_sysvq0asl s_0);
extern X60Qt_0_IArefSX46ileX4fbjX2e0X2esyn1lfpjv_fil5gtkhy* stdout_0_syn1lfpjv;
extern void write_7_syn1lfpjv(X60Qt_0_IArefSX46ileX4fbjX2e0X2esyn1lfpjv_fil5gtkhy* f_13, NC8 c_0);
extern void nimStrDestroy(string_0_sysvq0asl s_49);
extern void eQdestroyQ_SX46indingX2e0X2edectcgkg81_0_dectcgkg81(Finding_0_dectcgkg81* dest_0);
extern void eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1(RefFile_0_ref3e1grm1* dest_0);
extern seq_0_I2itfz61_deci2zzl5 rightAnswers_0_deci2zzl5(void);
extern seq_0_I2itfz61_deci2zzl5 wrongAnswers_0_deci2zzl5(void);
extern string_0_sysvq0asl ampQ_3_sysvq0asl(string_0_sysvq0asl a_72, string_0_sysvq0asl b_22);
extern void eQdestroy_1_Ij7gs7m_deci2zzl5(seq_0_I2itfz61_deci2zzl5 s_57);
extern void eQdestroy_1_Ivioh0a_alg6wab0a(seq_0_Ixdx2fh1_alg6wab0a s_11);
extern N_NOINLINE void __attribute__((noreturn)) panic_0_sysvq0asl(string_0_sysvq0asl s_81);
extern LongString_0_sysvq0asl const strlit_0_I12772532834582577562_ans73xenm;
extern LongString_0_sysvq0asl const strlit_0_I7548690297617547839_ans73xenm;
LongString_0_sysvq0asl const strlit_0_I4848668127051780619_teskr0krl1 = {
  .fullLen_0 = IL64(15), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "ERROR refused: "}
;
LongString_0_sysvq0asl const strlit_0_I12092325211818548442_teskr0krl1 = {
  .fullLen_0 = IL64(17), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "ERROR not found: "}
;
NI64 tables_0_teskr0krl1 = IL64(0);
NI64 refusals_0_teskr0krl1 = IL64(0);
NF64 most_0_teskr0krl1 = 0.0;
NB8 X60QiniGuard_0_teskr0krl1;
static inline openArray_0_Iaqioqj1_teskr0krl1 toOpenArray_1_Ivfctja1_teskr0krl1(seq_0_I2itfz61_deci2zzl5* s_12){
  openArray_0_Iaqioqj1_teskr0krl1 result_19;
  Trial_0_deci2zzl5* X60Qx_29;
  {
    {
      X60Qx_29 = (*s_12).data_0;
      returnLabelX60Qh_30: ;}}
  result_19 = (openArray_0_Iaqioqj1_teskr0krl1){
    .a_0 = X60Qx_29, .len_0 = (*s_12).len_0}
  ;
  return result_19;}
static inline string_0_sysvq0asl* getQ_11_IggvztrX60Qbody_0_teskr0krl1(openArray_0_Ig73pnk_alg6wab0a xX60Qb_3, NI64 idxX60Qb_3){
  string_0_sysvq0asl* result_27;
  result_27 = (&xX60Qb_3.a_0[idxX60Qb_3]);
  return result_27;}
static inline RefCase_0_ref3e1grm1* getQ_11_Iq4ir5q1X60Qbody_0_teskr0krl1(openArray_0_Is78vjs1_con0ljxz8 xX60Qb_4, NI64 idxX60Qb_4){
  RefCase_0_ref3e1grm1* result_35;
  result_35 = (&xX60Qb_4.a_0[idxX60Qb_4]);
  return result_35;}
static inline NI64 len_6_Ibwknmm_teskr0krl1(openArray_0_Iaqioqj1_teskr0krl1 a_13){
  NI64 result_38;
  result_38 = a_13.len_0;
  return result_38;}
static inline Trial_0_deci2zzl5* getQ_11_Iuy2gpsX60Qbody_0_teskr0krl1(openArray_0_Iaqioqj1_teskr0krl1 xX60Qb_5, NI64 idxX60Qb_5){
  Trial_0_deci2zzl5* result_44;
  result_44 = (&xX60Qb_5.a_0[idxX60Qb_5]);
  return result_44;}
N_NOINLINE void X60Qini_0_teskr0krl1(void){
  if (X60QiniGuard_0_teskr0krl1){
    return;}
  X60QiniGuard_0_teskr0krl1 = NIM_TRUE;
  X60Qini_0_sysvq0asl();
  X60Qini_0_syn1lfpjv();
  seq_0_Ixdx2fh1_alg6wab0a X60Qx_0 = decompositionCases_0_dectcgkg81();
  openArray_0_Ig73pnk_alg6wab0a X60Qx_1 = toOpenArray_1_I6b60gk1_con0ljxz8((&X60Qx_0));
  {
    NI64 X60Qii_0 = IL64(0);
    NI64 X60Qii_1 = len_6_Igv2wyu1_con0ljxz8(X60Qx_1);
    if  (X60Qii_0 < X60Qii_1) {
      while  (NIM_TRUE) {
        {
          string_0_sysvq0asl* X60Qii_2 = getQ_11_IggvztrX60Qbody_0_teskr0krl1(X60Qx_1, X60Qii_0);
          {
            RefFile_0_ref3e1grm1 X60Qii_4 = parseReference_0_ref3e1grm1((*X60Qii_2));
            NI64 X60Qii_5 = len_3_Ixq6taz_alg6wab0a(X60Qii_4.problems_0);
            if  ((!(X60Qii_5 == IL64(0)))) {
              {
                failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
                  .bytes_0 = 0ull, .more_0 = NIM_NIL}
                );}}
            ;
            openArray_0_Is78vjs1_con0ljxz8 X60Qii_6 = toOpenArray_1_I95j6tz_con0ljxz8((&X60Qii_4.cases_0));
            {
              NI64 X60Qii_22 = IL64(0);
              NI64 X60Qii_23 = len_6_Ijtdt35_con0ljxz8(X60Qii_6);
              if  (X60Qii_22 < X60Qii_23) {
                while  (NIM_TRUE) {
                  {
                    RefCase_0_ref3e1grm1* X60Qii_24 = getQ_11_Iq4ir5q1X60Qbody_0_teskr0krl1(X60Qii_6, X60Qii_22);
                    {
                      tables_0_teskr0krl1 = ((NI64)(tables_0_teskr0krl1 + IL64(1)));
                      seq_0_I0tuylb_ans73xenm X60Qii_26 = eQdup_1_Iagbclt_ans73xenm((*X60Qii_24).answers_0);
                      string_0_sysvq0asl X60Qii_27 = answerText_0_ref3e1grm1((&(*X60Qii_24)), (string_0_sysvq0asl){
                        .bytes_0 = 32481168685363718ull, .more_0 = NIM_NIL}
                      );
                      NB8 X60Qii_28 = eqQ_21_sysvq0asl(X60Qii_27, (string_0_sysvq0asl){
                        .bytes_0 = 0ull, .more_0 = NIM_NIL}
                      );
                      if  ((!X60Qii_28)) {
                        {
                          refusals_0_teskr0krl1 = ((NI64)(refusals_0_teskr0krl1 + IL64(1)));
                          RefArg_0_ref3e1grm1 X60Qii_29 = refused_0_dectcgkg81();
                          RefArg_0_ref3e1grm1 X60Qtmp_0 = X60Qii_29;
                          eQdestroy_1_Iyihpmo1_ans73xenm(X60Qii_26);
                          X60Qii_26 = atQ_0_Iw2yr7t_deci2zzl5((X60Qt_0_IAarraySX52efX41rgX2e0X2eref3e1grm1S1_deci2zzl5){
                            .a = {
                              X60Qtmp_0}}
                          );}}
                      ;
                      Finding_0_dectcgkg81 X60Qii_30 = judge_0_dectcgkg81((&(*X60Qii_24)), X60Qii_26);
                      if  ((!X60Qii_30.ok_0)) {
                        {
                          string_0_sysvq0asl X60Qii_31 = nimStrDup((*X60Qii_24).function_0);
                          string_0_sysvq0asl X60Qii_32 = nimStrDup((*X60Qii_24).label_0);
                          string_0_sysvq0asl* X60Qii_33 = getQ_8_Io06vsh1_dra68ls39((&X60Qii_30.problems_0), IL64(0));
                          string_0_sysvq0asl X60Qii_34 = nimStrDup((*X60Qii_33));
                          NI64 X60Qii_35 = len_4_sysvq0asl(X60Qii_31);
                          NI64 X60Qii_36 = len_4_sysvq0asl(X60Qii_32);
                          NI64 X60Qii_37 = len_4_sysvq0asl(X60Qii_34);
                          string_0_sysvq0asl X60Qii_38 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(((NI64)(X60Qii_35 + X60Qii_36)) + X60Qii_37)) + IL64(9))));
                          add_2_sysvq0asl((&X60Qii_38), (string_0_sysvq0asl){
                            .bytes_0 = 9097699891758342ull, .more_0 = NIM_NIL}
                          );
                          add_2_sysvq0asl((&X60Qii_38), X60Qii_31);
                          add_2_sysvq0asl((&X60Qii_38), (string_0_sysvq0asl){
                            .bytes_0 = 8193ull, .more_0 = NIM_NIL}
                          );
                          add_2_sysvq0asl((&X60Qii_38), X60Qii_32);
                          add_2_sysvq0asl((&X60Qii_38), (string_0_sysvq0asl){
                            .bytes_0 = 2112002ull, .more_0 = NIM_NIL}
                          );
                          add_2_sysvq0asl((&X60Qii_38), X60Qii_34);
                          write_0_syn1lfpjv(stdout_0_syn1lfpjv, X60Qii_38);
                          write_7_syn1lfpjv(stdout_0_syn1lfpjv, (NC8)'\012');
                          nimStrDestroy(X60Qii_38);
                          nimStrDestroy(X60Qii_34);
                          nimStrDestroy(X60Qii_32);
                          nimStrDestroy(X60Qii_31);}}
                      ;
                      if  ((!X60Qii_30.ok_0)) {
                        {
                          failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
                            .bytes_0 = 0ull, .more_0 = NIM_NIL}
                          );}}
                      ;
                      if  (most_0_teskr0krl1 < X60Qii_30.back_0) {
                        {
                          most_0_teskr0krl1 = X60Qii_30.back_0;}}
                      ;
                      if  (most_0_teskr0krl1 < X60Qii_30.square_0) {
                        {
                          most_0_teskr0krl1 = X60Qii_30.square_0;}}
                      ;
                      if  (most_0_teskr0krl1 < X60Qii_30.values_0) {
                        {
                          most_0_teskr0krl1 = X60Qii_30.values_0;}}
                      ;
                      eQdestroyQ_SX46indingX2e0X2edectcgkg81_0_dectcgkg81((&X60Qii_30));
                      nimStrDestroy(X60Qii_27);
                      eQdestroy_1_Iyihpmo1_ans73xenm(X60Qii_26);}
                    X60Qii_22 = ((NI64)(X60Qii_22 + IL64(1)));}
                  X60Qii_23 = len_6_Ijtdt35_con0ljxz8(X60Qii_6);
                  if (!(X60Qii_22 < X60Qii_23)) break;}}
              ;
              X60Qii_25: ;}
            X60Qii_21: ;
            eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_4));}
          X60Qii_0 = ((NI64)(X60Qii_0 + IL64(1)));}
        X60Qii_1 = len_6_Igv2wyu1_con0ljxz8(X60Qx_1);
        if (!(X60Qii_0 < X60Qii_1)) break;}}
    ;
    X60Qii_3: ;}
  XC2QXB4Qlx_0: ;
  if  ((!(tables_0_teskr0krl1 == IL64(308)))) {
    goto XC2QXB4Qct_4;}
  ;
  XC2QXB4Qcz_6: ;
  if  (refusals_0_teskr0krl1 == IL64(24)) {
    goto XC2QXB4Qce_5;}
  ;
  XC2QXB4Qct_4: ;
  {
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );}
  XC2QXB4Qce_5: ;
  if  ((!(most_0_teskr0krl1 < ((NF64)3.3333333333333335)))) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  seq_0_I2itfz61_deci2zzl5 X60Qx_11 = rightAnswers_0_deci2zzl5();
  openArray_0_Iaqioqj1_teskr0krl1 X60Qx_12 = toOpenArray_1_Ivfctja1_teskr0krl1((&X60Qx_11));
  {
    NI64 X60Qii_39 = IL64(0);
    NI64 X60Qii_40 = len_6_Ibwknmm_teskr0krl1(X60Qx_12);
    if  (X60Qii_39 < X60Qii_40) {
      while  (NIM_TRUE) {
        {
          Trial_0_deci2zzl5* X60Qii_41 = getQ_11_Iuy2gpsX60Qbody_0_teskr0krl1(X60Qx_12, X60Qii_39);
          {
            Finding_0_dectcgkg81 X60Qii_43 = judge_0_dectcgkg81((&(*X60Qii_41).c_0), (*X60Qii_41).got_0);
            if  ((!X60Qii_43.ok_0)) {
              {
                string_0_sysvq0asl X60Qii_44 = nimStrDup((*X60Qii_41).what_0);
                string_0_sysvq0asl* X60Qii_45 = getQ_8_Io06vsh1_dra68ls39((&X60Qii_43.problems_0), IL64(0));
                string_0_sysvq0asl X60Qii_46 = nimStrDup((*X60Qii_45));
                NI64 X60Qii_47 = len_4_sysvq0asl(X60Qii_44);
                NI64 X60Qii_48 = len_4_sysvq0asl(X60Qii_46);
                string_0_sysvq0asl X60Qii_49 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qii_47 + X60Qii_48)) + IL64(17))));
                add_2_sysvq0asl((&X60Qii_49), (string_0_sysvq0asl){
                  .bytes_0 = 8223663420215543294ull, .more_0 = (&strlit_0_I4848668127051780619_teskr0krl1)}
                );
                add_2_sysvq0asl((&X60Qii_49), X60Qii_44);
                add_2_sysvq0asl((&X60Qii_49), (string_0_sysvq0asl){
                  .bytes_0 = 2112002ull, .more_0 = NIM_NIL}
                );
                add_2_sysvq0asl((&X60Qii_49), X60Qii_46);
                write_0_syn1lfpjv(stdout_0_syn1lfpjv, X60Qii_49);
                write_7_syn1lfpjv(stdout_0_syn1lfpjv, (NC8)'\012');
                nimStrDestroy(X60Qii_49);
                nimStrDestroy(X60Qii_46);
                nimStrDestroy(X60Qii_44);}}
            ;
            if  ((!X60Qii_43.ok_0)) {
              {
                failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
                  .bytes_0 = 0ull, .more_0 = NIM_NIL}
                );}}
            ;
            eQdestroyQ_SX46indingX2e0X2edectcgkg81_0_dectcgkg81((&X60Qii_43));}
          X60Qii_39 = ((NI64)(X60Qii_39 + IL64(1)));}
        X60Qii_40 = len_6_Ibwknmm_teskr0krl1(X60Qx_12);
        if (!(X60Qii_39 < X60Qii_40)) break;}}
    ;
    X60Qii_42: ;}
  XC2QXB4Qlx_7: ;
  seq_0_I2itfz61_deci2zzl5 X60Qx_16 = wrongAnswers_0_deci2zzl5();
  openArray_0_Iaqioqj1_teskr0krl1 X60Qx_17 = toOpenArray_1_Ivfctja1_teskr0krl1((&X60Qx_16));
  {
    NI64 X60Qii_50 = IL64(0);
    NI64 X60Qii_51 = len_6_Ibwknmm_teskr0krl1(X60Qx_17);
    if  (X60Qii_50 < X60Qii_51) {
      while  (NIM_TRUE) {
        {
          Trial_0_deci2zzl5* X60Qii_52 = getQ_11_Iuy2gpsX60Qbody_0_teskr0krl1(X60Qx_17, X60Qii_50);
          {
            Finding_0_dectcgkg81 X60Qii_54 = judge_0_dectcgkg81((&(*X60Qii_52).c_0), (*X60Qii_52).got_0);
            NB8 X60Qii_55 = NIM_FALSE;
            openArray_0_Ig73pnk_alg6wab0a X60Qii_56 = toOpenArray_1_I6b60gk1_con0ljxz8((&X60Qii_54.problems_0));
            {
              NI64 X60Qii_71 = IL64(0);
              NI64 X60Qii_72 = len_6_Igv2wyu1_con0ljxz8(X60Qii_56);
              if  (X60Qii_71 < X60Qii_72) {
                while  (NIM_TRUE) {
                  {
                    string_0_sysvq0asl* X60Qii_73 = getQ_11_IggvztrX60Qbody_0_teskr0krl1(X60Qii_56, X60Qii_71);
                    {
                      NB8 X60Qii_75 = eqQ_21_sysvq0asl((*X60Qii_73), (*X60Qii_52).complaint_0);
                      if  (X60Qii_75) {
                        {
                          X60Qii_55 = NIM_TRUE;}}
                      ;}
                    X60Qii_71 = ((NI64)(X60Qii_71 + IL64(1)));}
                  X60Qii_72 = len_6_Igv2wyu1_con0ljxz8(X60Qii_56);
                  if (!(X60Qii_71 < X60Qii_72)) break;}}
              ;
              X60Qii_74: ;}
            X60Qii_59: ;
            if  (X60Qii_54.ok_0) {
              goto X60Qii_61;}
            ;
            X60Qii_60: ;
            if  (X60Qii_55) {
              goto X60Qii_67;}
            ;
            X60Qii_61: ;
            {
              string_0_sysvq0asl X60Qii_62 = ampQ_3_sysvq0asl((string_0_sysvq0asl){
                .bytes_0 = 7935433044063831550ull, .more_0 = (&strlit_0_I12092325211818548442_teskr0krl1)}
              , (*X60Qii_52).what_0);
              write_0_syn1lfpjv(stdout_0_syn1lfpjv, X60Qii_62);
              write_7_syn1lfpjv(stdout_0_syn1lfpjv, (NC8)'\012');
              openArray_0_Ig73pnk_alg6wab0a X60Qii_63 = toOpenArray_1_I6b60gk1_con0ljxz8((&X60Qii_54.problems_0));
              {
                NI64 X60Qii_76 = IL64(0);
                NI64 X60Qii_77 = len_6_Igv2wyu1_con0ljxz8(X60Qii_63);
                if  (X60Qii_76 < X60Qii_77) {
                  while  (NIM_TRUE) {
                    {
                      string_0_sysvq0asl* X60Qii_78 = getQ_11_IggvztrX60Qbody_0_teskr0krl1(X60Qii_63, X60Qii_76);
                      {
                        string_0_sysvq0asl X60Qii_80 = ampQ_3_sysvq0asl((string_0_sysvq0asl){
                          .bytes_0 = 2105346ull, .more_0 = NIM_NIL}
                        , (*X60Qii_78));
                        write_0_syn1lfpjv(stdout_0_syn1lfpjv, X60Qii_80);
                        write_7_syn1lfpjv(stdout_0_syn1lfpjv, (NC8)'\012');
                        nimStrDestroy(X60Qii_80);}
                      X60Qii_76 = ((NI64)(X60Qii_76 + IL64(1)));}
                    X60Qii_77 = len_6_Igv2wyu1_con0ljxz8(X60Qii_63);
                    if (!(X60Qii_76 < X60Qii_77)) break;}}
                ;
                X60Qii_79: ;}
              X60Qii_66: ;
              nimStrDestroy(X60Qii_62);}
            X60Qii_67: ;
            if  (X60Qii_54.ok_0) {
              goto X60Qii_69;}
            ;
            X60Qii_68: ;
            if  (X60Qii_55) {
              goto X60Qii_70;}
            ;
            X60Qii_69: ;
            {
              failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
                .bytes_0 = 0ull, .more_0 = NIM_NIL}
              );}
            X60Qii_70: ;
            eQdestroyQ_SX46indingX2e0X2edectcgkg81_0_dectcgkg81((&X60Qii_54));}
          X60Qii_50 = ((NI64)(X60Qii_50 + IL64(1)));}
        X60Qii_51 = len_6_Ibwknmm_teskr0krl1(X60Qx_17);
        if (!(X60Qii_50 < X60Qii_51)) break;}}
    ;
    X60Qii_53: ;}
  XC2QXB4Qlx_9: ;
  eQdestroy_1_Ij7gs7m_deci2zzl5(X60Qx_16);
  eQdestroy_1_Ij7gs7m_deci2zzl5(X60Qx_11);
  eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_0);}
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
static inline NI64 len_3_Ixq6taz_alg6wab0a(seq_0_Ixdx2fh1_alg6wab0a s_17){
  NI64 result_18;
  result_18 = s_17.len_0;
  return result_18;}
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
static inline string_0_sysvq0asl* getQ_8_Io06vsh1_dra68ls39(seq_0_Ixdx2fh1_alg6wab0a* s_49, NI64 i_23){
  if  ((!(i_23 < (*s_49).len_0))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
    );}
  ;
  if  ((!(IL64(0) <= i_23))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
    );}
  ;
  string_0_sysvq0asl* resultX60Qwres_0;
  {
    {
      resultX60Qwres_0 = (&(*(&(*s_49))).data_0[i_23]);
      returnLabelX60Qh_536: ;}}
  return resultX60Qwres_0;}
