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
typedef struct LongString_0_sysvq0asl LongString_0_sysvq0asl;
typedef struct RefArg_0_ref3e1grm1 RefArg_0_ref3e1grm1;
typedef struct RefCase_0_ref3e1grm1 RefCase_0_ref3e1grm1;
typedef struct string_0_sysvq0asl string_0_sysvq0asl;
typedef struct Rtti_0_sysvq0asl Rtti_0_sysvq0asl;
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
typedef struct seq_0_I0tuylb_ans73xenm{
  NI64 len_0;
  RefArg_0_ref3e1grm1* data_0;}
seq_0_I0tuylb_ans73xenm;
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
typedef struct seq_0_Ikibori_con0ljxz8{
  NI64 len_0;
  RefCase_0_ref3e1grm1* data_0;}
seq_0_Ikibori_con0ljxz8;
typedef struct seq_0_Ixdx2fh1_alg6wab0a{
  NI64 len_0;
  string_0_sysvq0asl* data_0;}
seq_0_Ixdx2fh1_alg6wab0a;
typedef struct RefFile_0_ref3e1grm1{
  string_0_sysvq0asl numpy_0;
  string_0_sysvq0asl scipy_0;
  string_0_sysvq0asl scikitLearn_0;
  string_0_sysvq0asl function_0;
  seq_0_Ikibori_con0ljxz8 cases_0;
  seq_0_Ixdx2fh1_alg6wab0a problems_0;}
RefFile_0_ref3e1grm1;
typedef struct Verdict_0_ref3e1grm1{
  NB8 ok_0;
  NI64 elements_0;
  NI64 differing_0;
  NI64 notSameBits_0;
  NF64 maxUlp_0;
  seq_0_Ixdx2fh1_alg6wab0a messages_0;}
Verdict_0_ref3e1grm1;
typedef struct FloatParts_0_ref3e1grm1{
  NB8 negative_0;
  NI64 exponent_0;
  NF64 mantissa_0;
  NI64 special_0;}
FloatParts_0_ref3e1grm1;
typedef struct seq_0_Iflf8jf1_con0ljxz8{
  NI64 len_0;
  NB8* data_0;}
seq_0_Iflf8jf1_con0ljxz8;
typedef struct openArray_0_Ij9i6zj_alg6wab0a{
  NI64* a_0;
  NI64 len_0;}
openArray_0_Ij9i6zj_alg6wab0a;
typedef struct openArray_0_Ijejnmx1_funtz6gny{
  NB8* a_0;
  NI64 len_0;}
openArray_0_Ijejnmx1_funtz6gny;
typedef struct openArray_0_Ig73pnk_alg6wab0a{
  string_0_sysvq0asl* a_0;
  NI64 len_0;}
openArray_0_Ig73pnk_alg6wab0a;
typedef struct openArray_0_I3bzrjr1_ans73xenm{
  RefArg_0_ref3e1grm1* a_0;
  NI64 len_0;}
openArray_0_I3bzrjr1_ans73xenm;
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
typedef N_NIMCALL_PTR(void,  X60Qt_0_IAiS64ZSEAnimcallZAfalseZAR17_sysvq0asl)(NI64);
typedef struct Rtti_0_sysvq0asl{
  NI64 dl_0;
  NU32* dy_0;
  void* mt_0[];}
Rtti_0_sysvq0asl;
static inline seq_0_Iotb7mc_alg6wab0a newSeqUninit_0_I7whkjh1X60Qbody_0_ref3e1grm1(NI64 sizeX60Qb_8);
static inline seq_0_Ijmiee61_con0ljxz8 newSeqUninit_0_Igtmzv6X60Qbody_0_ref3e1grm1(NI64 sizeX60Qb_10);
static inline seq_0_Izimvvd1_ans73xenm newSeqUninit_0_I02czk9X60Qbody_0_ref3e1grm1(NI64 sizeX60Qb_12);
static inline seq_0_Ixdx2fh1_alg6wab0a newSeqUninit_0_Im3cqd9X60Qbody_0_ref3e1grm1(NI64 sizeX60Qb_14);
static inline string_0_sysvq0asl* getQ_8_Io06vsh1X60Qbody_0_ref3e1grm1(seq_0_Ixdx2fh1_alg6wab0a* sX60Qb_41, NI64 iX60Qb_9);
static inline seq_0_I0tuylb_ans73xenm newSeqUninit_0_Imja46cX60Qbody_0_ref3e1grm1(NI64 sizeX60Qb_16);
static inline void add_0_I20up3f1_ref3e1grm1(seq_0_I0tuylb_ans73xenm* s_46, RefArg_0_ref3e1grm1 elem_10);
static inline void add_0_Iu847e4_ref3e1grm1(seq_0_Ikibori_con0ljxz8* s_49, RefCase_0_ref3e1grm1 elem_11);
static inline NI64* getQ_8_Ii9b88kX60Qbody_0_ref3e1grm1(seq_0_Iotb7mc_alg6wab0a* sX60Qb_55, NI64 iX60Qb_12);
static inline NF64* getQ_8_IcpmxdmX60Qbody_0_ref3e1grm1(seq_0_Izimvvd1_ans73xenm* sX60Qb_57, NI64 iX60Qb_13);
static inline NU64* getQ_8_I8n4etsX60Qbody_0_ref3e1grm1(seq_0_Ijmiee61_con0ljxz8* sX60Qb_59, NI64 iX60Qb_15);
static inline string_0_sysvq0asl* getQ_11_IggvztrX60Qbody_0_ref3e1grm1(openArray_0_Ig73pnk_alg6wab0a xX60Qb_18, NI64 idxX60Qb_6);
void eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1(RefArray_0_ref3e1grm1* dest_0);
void eQwasmovedQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1(RefArray_0_ref3e1grm1* dest_0);
RefArray_0_ref3e1grm1 eQdupQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1(RefArray_0_ref3e1grm1* src_0);
void eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1(RefArg_0_ref3e1grm1* dest_0);
void eQwasmovedQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1(RefArg_0_ref3e1grm1* dest_0);
RefArg_0_ref3e1grm1 eQdupQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1(RefArg_0_ref3e1grm1* src_0);
void eQdestroyQ_SX52efX43aseX2e0X2eref3e1grm1_0_ref3e1grm1(RefCase_0_ref3e1grm1* dest_0);
void eQwasmovedQ_SX52efX43aseX2e0X2eref3e1grm1_0_ref3e1grm1(RefCase_0_ref3e1grm1* dest_0);
RefCase_0_ref3e1grm1 eQdupQ_SX52efX43aseX2e0X2eref3e1grm1_0_ref3e1grm1(RefCase_0_ref3e1grm1* src_0);
extern NC8 getQ_10_sysvq0asl(string_0_sysvq0asl s_65, NI64 i_17);
extern NI64 len_4_sysvq0asl(string_0_sysvq0asl s_38);
static inline void nimStrWasMoved(string_0_sysvq0asl* s_48);
extern void add_1_sysvq0asl(string_0_sysvq0asl* s_60, NC8 c_15);
static inline void putQ_10_sysvq0asl(string_0_sysvq0asl* s_66, NI64 i_18, NC8 c_16);
extern string_0_sysvq0asl ampQ_3_sysvq0asl(string_0_sysvq0asl a_72, string_0_sysvq0asl b_22);
extern void nimStrDestroy(string_0_sysvq0asl s_49);
extern NB8 eqQ_21_sysvq0asl(string_0_sysvq0asl a_68, string_0_sysvq0asl b_18);
extern LongString_0_sysvq0asl const strlit_0_I1605344753774012712_con0ljxz8;
extern LongString_0_sysvq0asl const strlit_0_I7312419464253483109_con0ljxz8;
static inline string_0_sysvq0asl nimStrDup(string_0_sysvq0asl s_51);
extern void* alloc_1_sysvq0asl(NI64 size_32);
extern LongString_0_sysvq0asl const strlit_0_I17883998204239970631_alg6wab0a;
extern X60Qt_0_IAiS64ZSEAnimcallZAfalseZAR17_sysvq0asl oomHandler_0_sysvq0asl;
static inline void eQwasMoved_1_I5vdnla_alg6wab0a(seq_0_Ixdx2fh1_alg6wab0a* s_12);
extern NC8* readRawData_0_sysvq0asl(string_0_sysvq0asl* s_44, NI64 start_1);
static inline void add_0_Ig6072n_cmdqs323n1(seq_0_Ixdx2fh1_alg6wab0a* s_1, string_0_sysvq0asl elem_1);
extern NC8 getQX60Qbody_10_sysvq0asl(string_0_sysvq0asl sX60Qb_65, NI64 iX60Qb_17);
static inline void eQwasMoved_1_Ia0kll01_alg6wab0a(seq_0_Iotb7mc_alg6wab0a* s_8);
static inline openArray_0_Ig73pnk_alg6wab0a toOpenArray_1_I6b60gk1_con0ljxz8(seq_0_Ixdx2fh1_alg6wab0a* s_84);
static inline NI64 len_6_Igv2wyu1_con0ljxz8(openArray_0_Ig73pnk_alg6wab0a a_73);
static inline void add_0_I8fahwb_ask5c81m5(seq_0_Iotb7mc_alg6wab0a* s_18, NI64 elem_1);
extern void eQdestroy_1_Ivioh0a_alg6wab0a(seq_0_Ixdx2fh1_alg6wab0a s_11);
static inline void eQwasMoved_1_Iu8y1ro1_ans73xenm(seq_0_Izimvvd1_ans73xenm* s_41);
static inline void eQwasMoved_1_I6m9e8j_con0ljxz8(seq_0_Ijmiee61_con0ljxz8* s_160);
static inline NI64 len_3_Ixq6taz_alg6wab0a(seq_0_Ixdx2fh1_alg6wab0a s_17);
static inline string_0_sysvq0asl* getQ_8_Io06vsh1_dra68ls39(seq_0_Ixdx2fh1_alg6wab0a* s_49, NI64 i_23);
extern void eQdestroy_1_Ic8bbvt1_con0ljxz8(seq_0_Ijmiee61_con0ljxz8 s_159);
extern void eQdestroy_1_Iez2nr5_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_7);
extern void eQdestroy_1_Ittbaxj1_ans73xenm(seq_0_Izimvvd1_ans73xenm s_40);
static inline void add_0_Irfqsxp_con0ljxz8(seq_0_Izimvvd1_ans73xenm* s_55, NF64 elem_14);
static inline void add_0_I388oob1_con0ljxz8(seq_0_Ijmiee61_con0ljxz8* s_57, NU64 elem_15);
extern __thread X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* exc_0_sysvq0asl;
extern void dealloc_1_sysvq0asl(void* p_28);
static inline void seqFenceExit_0_sysvq0asl(NB8 fenced_0);
extern N_NOINLINE void __attribute__((noreturn)) panic_0_sysvq0asl(string_0_sysvq0asl s_81);
extern LongString_0_sysvq0asl const strlit_0_I12772532834582577562_ans73xenm;
extern LongString_0_sysvq0asl const strlit_0_I7548690297617547839_ans73xenm;
extern string_0_sysvq0asl newStringOfCap_0_sysvq0asl(NI64 len_8);
extern void add_2_sysvq0asl(string_0_sysvq0asl* s_61, string_0_sysvq0asl part_0);
extern NI64 allocatedSize_0_sysvq0asl(void* p_29);
static inline NI64 recalcCap_0_sysvq0asl(NI64 oldCap_0, NI64 addedElements_0);
extern void* realloc_1_sysvq0asl(void* p_27, NI64 size_34);
static inline NB8 seqFenceEnter_0_I2hxadg_alg6wab0a(void);
static inline NI64 len_3_Iopntv11_ans73xenm(seq_0_I0tuylb_ans73xenm s_16);
extern string_0_sysvq0asl dollarQ_6_Iubkifn_braz3ue8c(NI64 x_9);
extern void eQdestroy_1_Ijupmh1_con0ljxz8(seq_0_Ikibori_con0ljxz8 s_181);
static inline NI64 len_3_I12oavy1_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_15);
extern void addInt_0_sysvq0asl(string_0_sysvq0asl* s_0, NI64 x_266);
static inline NI64 len_3_I9o6asf_ans73xenm(seq_0_Izimvvd1_ans73xenm s_49);
static inline NF64* getQ_8_Icpmxdm_ans73xenm(seq_0_Izimvvd1_ans73xenm* s_5, NI64 i_3);
extern NB8 eqQ_25_Iobtno91_con0ljxz8(seq_0_Iotb7mc_alg6wab0a x_44, seq_0_Iotb7mc_alg6wab0a y_14);
extern NB8 resize_0_I4buliy_cmdqs323n1(seq_0_Ixdx2fh1_alg6wab0a* dest_1, NI64 addedElements_1);
static inline NI64 len_3_I9otiog_con0ljxz8(seq_0_Ijmiee61_con0ljxz8 s_103);
extern string_0_sysvq0asl dollarQ_7_Ix3x1fs_cpuy20tdr1(NU64 x_276);
static inline NB8 seqFenceEnter_0_I5lekq31_ans73xenm(void);
extern seq_0_Iotb7mc_alg6wab0a eQdup_1_Is27omc_alg6wab0a(seq_0_Iotb7mc_alg6wab0a a_11);
static inline NB8 seqFenceEnter_0_I8pgwck_con0ljxz8(void);
static inline NB8 seqFenceEnter_0_Itfcbe51_ans73xenm(void);
extern seq_0_I0tuylb_ans73xenm eQdup_1_Iagbclt_ans73xenm(seq_0_I0tuylb_ans73xenm a_33);
extern LongString_0_sysvq0asl const strlit_0_I13065830079028605637_sysvq0asl;
extern LongString_0_sysvq0asl const strlit_0_I17755105070667686937_sysvq0asl;
extern NB8 makeUnique_0_sysvq0asl(string_0_sysvq0asl* s_55);
LongString_0_sysvq0asl const strlit_0_I3330193207084279677_ref3e1grm1 = {
  .fullLen_0 = IL64(16), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "0123456789abcdef"}
;
LongString_0_sysvq0asl const strlit_0_I6037272290194368491_ref3e1grm1 = {
  .fullLen_0 = IL64(8), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "7fc00000"}
;
LongString_0_sysvq0asl const strlit_0_I16739221021888974638_ref3e1grm1 = {
  .fullLen_0 = IL64(16), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "7ff8000000000000"}
;
LongString_0_sysvq0asl const strlit_0_I13506639207213464931_ref3e1grm1 = {
  .fullLen_0 = IL64(15), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "narry-reference"}
;
LongString_0_sysvq0asl const strlit_0_I18415178145456425501_ref3e1grm1 = {
  .fullLen_0 = IL64(12), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "scikit-learn"}
;
LongString_0_sysvq0asl const strlit_0_I155458554138578825_ref3e1grm1 = {
  .fullLen_0 = IL64(8), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "function"}
;
LongString_0_sysvq0asl const strlit_0_I13810658637629029762_ref3e1grm1 = {
  .fullLen_0 = IL64(16), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " has no out line"}
;
LongString_0_sysvq0asl const strlit_0_I6823972151325299173_ref3e1grm1 = {
  .fullLen_0 = IL64(20), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " is not understood: "}
;
LongString_0_sysvq0asl const strlit_0_I3156720116348711656_ref3e1grm1 = {
  .fullLen_0 = IL64(9), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "far apart"}
;
LongString_0_sysvq0asl const strlit_0_I11917898208355288932_ref3e1grm1 = {
  .fullLen_0 = IL64(10), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " ulp apart"}
;
LongString_0_sysvq0asl const strlit_0_I9703709179227377491_ref3e1grm1 = {
  .fullLen_0 = IL64(8), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = ": dtype "}
;
LongString_0_sysvq0asl const strlit_0_I1149721433941107810_ref3e1grm1 = {
  .fullLen_0 = IL64(13), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = ", NumPy\'s is "}
;
LongString_0_sysvq0asl const strlit_0_I5471860059956109152_ref3e1grm1 = {
  .fullLen_0 = IL64(8), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = ": shape "}
;
LongString_0_sysvq0asl const strlit_0_I9060101639463110938_ref3e1grm1 = {
  .fullLen_0 = IL64(47), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = ": the number of elements does not fit the shape"}
;
LongString_0_sysvq0asl const strlit_0_I12063231659482714034_ref3e1grm1 = {
  .fullLen_0 = IL64(16), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " elements differ"}
;
string_0_sysvq0asl const hexChars_0_ref3e1grm1 = {
  .bytes_0 = 3906085646303834366ull, .more_0 = (&strlit_0_I3330193207084279677_ref3e1grm1)}
;
NF64 scale2_0_ref3e1grm1(NF64 x_0, NI64 k_0){
  NF64 result_0;
  result_0 = x_0;
  NI64 n_0 = k_0;
  if  (IL64(60) <= n_0) {
    while  (NIM_TRUE) {
      {
        result_0 = ((NF64)(result_0 * 1.152921504606847e+18));
        n_0 = ((NI64)(n_0 - IL64(60)));}
      if (!(IL64(60) <= n_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  if  (IL64(0) < n_0) {
    while  (NIM_TRUE) {
      {
        result_0 = ((NF64)(result_0 * 2.0));
        n_0 = ((NI64)(n_0 - IL64(1)));}
      if (!(IL64(0) < n_0)) break;}}
  ;
  XC2QXB4Qlx_3: ;
  if  (n_0 <= IL64(-60)) {
    while  (NIM_TRUE) {
      {
        result_0 = ((NF64)(result_0 / 1.152921504606847e+18));
        n_0 = ((NI64)(n_0 + IL64(60)));}
      if (!(n_0 <= IL64(-60))) break;}}
  ;
  XC2QXB4Qlx_5: ;
  if  (n_0 < IL64(0)) {
    while  (NIM_TRUE) {
      {
        result_0 = ((NF64)(result_0 / 2.0));
        n_0 = ((NI64)(n_0 + IL64(1)));}
      if (!(n_0 < IL64(0))) break;}}
  ;
  XC2QXB4Qlx_7: ;
  return result_0;}
NF64 infinity_0_ref3e1grm1(void){
  NF64 result_1;
  result_1 = 1e+300;
  result_1 = ((NF64)(result_1 * result_1));
  return result_1;}
NF64 notANumber_0_ref3e1grm1(void){
  NF64 result_2;
  NF64 inf_0;
  {
    {
      inf_0 = 1e+300;
      inf_0 = ((NF64)(inf_0 * inf_0));
      returnLabelX60Qh_2: ;}}
  result_2 = ((NF64)(inf_0 - inf_0));
  return result_2;}
NB8 isNaN_0_ref3e1grm1(NF64 x_1){
  NB8 result_3;
  result_3 = (!(x_1 == x_1));
  return result_3;}
NB8 isNegative_0_ref3e1grm1(NF64 x_2){
  NB8 result_4;
  if  (x_2 == 0.0) {
    {
      result_4 = (((NF64)(1.0 / x_2)) < 0.0);}}
  else {
    {
      result_4 = (x_2 < 0.0);}}
  ;
  return result_4;}
NB8 sameBits_0_ref3e1grm1(NF64 a_0, NF64 b_0){
  NB8 result_5;
  if  ((!(a_0 == a_0))) {
    {
      result_5 = isNaN_0_ref3e1grm1(b_0);}}
  else {
    {
      if  (a_0 == b_0) {
        {
          if  (a_0 == 0.0) {
            {
              NB8 X60Qx_1;
              {
                {
                  if  (a_0 == 0.0) {
                    {
                      X60Qx_1 = (((NF64)(1.0 / a_0)) < 0.0);}}
                  else {
                    {
                      X60Qx_1 = (a_0 < 0.0);}}
                  ;
                  returnLabelX60Qh_6: ;}}
              NB8 X60Qx_2;
              {
                {
                  if  (b_0 == 0.0) {
                    {
                      X60Qx_2 = (((NF64)(1.0 / b_0)) < 0.0);}}
                  else {
                    {
                      X60Qx_2 = (b_0 < 0.0);}}
                  ;
                  returnLabelX60Qh_9: ;}}
              result_5 = (X60Qx_1 == X60Qx_2);}}
          else {
            {
              result_5 = NIM_TRUE;}}
          ;}}
      else {
        {
          result_5 = NIM_FALSE;}}
      ;}}
  ;
  return result_5;}
NI64 hexDigit_0_ref3e1grm1(NC8 c_0){
  NI64 result_6;
  if  ((!((NC8)'0' <= c_0))) {
    goto XC2QXB4Qcl_3;}
  ;
  XC2QXB4Qcz_4: ;
  if  ((!(c_0 <= (NC8)'9'))) {
    goto XC2QXB4Qcl_3;}
  ;
  XC2QXB4Qct_1: ;
  {
    result_6 = ((NI64)(((NI64)c_0) - ((NI64)(NC8)'0')));}
  goto XC2QXB4Qce_2;
  XC2QXB4Qcl_3: ;
  {
    if  ((!((NC8)'a' <= c_0))) {
      goto XC2QXB4Qcl_7;}
    ;
    XC2QXB4Qcz_8: ;
    if  ((!(c_0 <= (NC8)'f'))) {
      goto XC2QXB4Qcl_7;}
    ;
    XC2QXB4Qct_5: ;
    {
      result_6 = ((NI64)(((NI64)(((NI64)c_0) - ((NI64)(NC8)'a'))) + IL64(10)));}
    goto XC2QXB4Qce_6;
    XC2QXB4Qcl_7: ;
    {
      if  ((!((NC8)'A' <= c_0))) {
        goto XC2QXB4Qcl_11;}
      ;
      XC2QXB4Qcz_12: ;
      if  ((!(c_0 <= (NC8)'F'))) {
        goto XC2QXB4Qcl_11;}
      ;
      XC2QXB4Qct_9: ;
      {
        result_6 = ((NI64)(((NI64)(((NI64)c_0) - ((NI64)(NC8)'A'))) + IL64(10)));}
      goto XC2QXB4Qce_10;
      XC2QXB4Qcl_11: ;
      {
        result_6 = IL64(-1);}
      XC2QXB4Qce_10: ;}
    XC2QXB4Qce_6: ;}
  XC2QXB4Qce_2: ;
  return result_6;}
NI64 hexInt_0_ref3e1grm1(string_0_sysvq0asl s_0, NI64 first_0, NI64 last_0){
  NI64 result_7;
  result_7 = IL64(0);
  NI64 k_2 = first_0;
  if  (k_2 <= last_0) {
    while  (NIM_TRUE) {
      {
        NC8 X60Qx_3 = getQ_10_sysvq0asl(s_0, k_2);
        NI64 d_1 = hexDigit_0_ref3e1grm1(X60Qx_3);
        if  (d_1 < IL64(0)) {
          {
            result_7 = IL64(-1);
            return result_7;}}
        ;
        result_7 = ((NI64)(((NI64)(result_7 * IL64(16))) + d_1));
        k_2 = ((NI64)(k_2 + IL64(1)));}
      if (!(k_2 <= last_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  return result_7;}
NF64 hexFloat_0_ref3e1grm1(string_0_sysvq0asl s_1, NI64 first_1, NI64 last_1){
  NF64 result_8;
  result_8 = 0.0;
  NI64 k_3 = first_1;
  if  (k_3 <= last_1) {
    while  (NIM_TRUE) {
      {
        NC8 X60Qx_4 = getQ_10_sysvq0asl(s_1, k_3);
        NI64 d_2 = hexDigit_0_ref3e1grm1(X60Qx_4);
        if  (d_2 < IL64(0)) {
          {
            result_8 = -1.0;
            return result_8;}}
        ;
        result_8 = ((NF64)(((NF64)(result_8 * 16.0)) + ((NF64)d_2)));
        k_3 = ((NI64)(k_3 + IL64(1)));}
      if (!(k_3 <= last_1)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  return result_8;}
NF64 floatFromParts_0_ref3e1grm1(NB8 negative_0, NI64 exponent_0, NF64 mantissa_0, NI64 maxExponent_0, NI64 mantissaBits_0, NI64 bias_0){
  NF64 result_9;
  if  (exponent_0 == maxExponent_0) {
    {
      if  (mantissa_0 == 0.0) {
        {
          result_9 = infinity_0_ref3e1grm1();}}
      else {
        {
          NF64 X60Qx_5 = notANumber_0_ref3e1grm1();
          return X60Qx_5;}}
      ;}}
  else {
    {
      if  (exponent_0 == IL64(0)) {
        {
          result_9 = scale2_0_ref3e1grm1(mantissa_0, ((NI64)- ((NI64)(((NI64)(bias_0 + mantissaBits_0)) - IL64(1)))));}}
      else {
        {
          NF64 X60Qx_6 = scale2_0_ref3e1grm1(1.0, mantissaBits_0);
          result_9 = scale2_0_ref3e1grm1(((NF64)(X60Qx_6 + mantissa_0)), ((NI64)(((NI64)(exponent_0 - bias_0)) - mantissaBits_0)));}}
      ;}}
  ;
  if  (negative_0) {
    {
      result_9 = ((NF64)- result_9);}}
  ;
  return result_9;}
NF64 float64FromHex_0_ref3e1grm1(string_0_sysvq0asl s_2, NB8* ok_0){
  NF64 result_10;
  (*ok_0) = NIM_FALSE;
  result_10 = 0.0;
  NI64 X60Qx_7 = len_4_sysvq0asl(s_2);
  if  ((!(X60Qx_7 == IL64(16)))) {
    {
      return result_10;}}
  ;
  NI64 top_0 = hexInt_0_ref3e1grm1(s_2, IL64(0), IL64(2));
  NF64 mantissa_1 = hexFloat_0_ref3e1grm1(s_2, IL64(3), IL64(15));
  if  (top_0 < IL64(0)) {
    goto XC2QXB4Qct_1;}
  ;
  XC2QXB4Qcz_3: ;
  if  ((!(mantissa_1 < 0.0))) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qct_1: ;
  {
    return result_10;}
  XC2QXB4Qce_2: ;
  (*ok_0) = NIM_TRUE;
  result_10 = floatFromParts_0_ref3e1grm1((((NI64)(top_0 / IL64(2048))) == IL64(1)), ((NI64)(top_0 % IL64(2048))), mantissa_1, IL64(2047), IL64(52), IL64(1023));
  return result_10;}
NF64 float32FromHex_0_ref3e1grm1(string_0_sysvq0asl s_3, NB8* ok_1){
  NF64 result_11;
  (*ok_1) = NIM_FALSE;
  result_11 = 0.0;
  NI64 X60Qx_8 = len_4_sysvq0asl(s_3);
  if  ((!(X60Qx_8 == IL64(8)))) {
    {
      return result_11;}}
  ;
  NI64 top_1;
  {
    {
      top_1 = IL64(0);
      NI64 kX60Qh_14 = IL64(0);
      if  (kX60Qh_14 <= IL64(2)) {
        while  (NIM_TRUE) {
          {
            NC8 X60QxX60Qh_15 = getQ_10_sysvq0asl(s_3, kX60Qh_14);
            NI64 dX60Qh_16 = hexDigit_0_ref3e1grm1(X60QxX60Qh_15);
            if  (dX60Qh_16 < IL64(0)) {
              {
                top_1 = IL64(-1);
                goto returnLabelX60Qh_18;}}
            ;
            top_1 = ((NI64)(((NI64)(top_1 * IL64(16))) + dX60Qh_16));
            kX60Qh_14 = ((NI64)(kX60Qh_14 + IL64(1)));}
          if (!(kX60Qh_14 <= IL64(2))) break;}}
      ;
      XC2QXB4QlxX60Qh_17: ;
      returnLabelX60Qh_18: ;}}
  NI64 rest_0;
  {
    {
      rest_0 = IL64(0);
      NI64 kX60Qh_23 = IL64(3);
      if  (kX60Qh_23 <= IL64(7)) {
        while  (NIM_TRUE) {
          {
            NC8 X60QxX60Qh_24 = getQ_10_sysvq0asl(s_3, kX60Qh_23);
            NI64 dX60Qh_25 = hexDigit_0_ref3e1grm1(X60QxX60Qh_24);
            if  (dX60Qh_25 < IL64(0)) {
              {
                rest_0 = IL64(-1);
                goto returnLabelX60Qh_27;}}
            ;
            rest_0 = ((NI64)(((NI64)(rest_0 * IL64(16))) + dX60Qh_25));
            kX60Qh_23 = ((NI64)(kX60Qh_23 + IL64(1)));}
          if (!(kX60Qh_23 <= IL64(7))) break;}}
      ;
      XC2QXB4QlxX60Qh_26: ;
      returnLabelX60Qh_27: ;}}
  if  (top_1 < IL64(0)) {
    goto XC2QXB4Qct_1;}
  ;
  XC2QXB4Qcz_3: ;
  if  ((!(rest_0 < IL64(0)))) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qct_1: ;
  {
    return result_11;}
  XC2QXB4Qce_2: ;
  (*ok_1) = NIM_TRUE;
  NF64 mantissa_2 = ((NF64)(((NF64)(((NF64)((NI64)(top_1 % IL64(8)))) * 1048576.0)) + ((NF64)rest_0)));
  result_11 = floatFromParts_0_ref3e1grm1((((NI64)(top_1 / IL64(2048))) == IL64(1)), ((NI64)(((NI64)(top_1 % IL64(2048))) / IL64(8))), mantissa_2, IL64(255), IL64(23), IL64(127));
  return result_11;}
FloatParts_0_ref3e1grm1 parts_0_ref3e1grm1(NF64 x_3, NB8 single_0){
  FloatParts_0_ref3e1grm1 result_12;
  NI64 X60Qx_9;
  if  (single_0) {
    {
      X60Qx_9 = IL64(23);}}
  else {
    {
      X60Qx_9 = IL64(52);}}
  ;
  NI64 mantissaBits_1 = X60Qx_9;
  NI64 X60Qx_10;
  if  (single_0) {
    {
      X60Qx_10 = IL64(127);}}
  else {
    {
      X60Qx_10 = IL64(1023);}}
  ;
  NI64 bias_1 = X60Qx_10;
  result_12 = (FloatParts_0_ref3e1grm1){
    .negative_0 = NIM_FALSE, .exponent_0 = IL64(0), .mantissa_0 = 0.0, .special_0 = IL64(0)}
  ;
  NB8 X60Qx_11 = isNaN_0_ref3e1grm1(x_3);
  if  (X60Qx_11) {
    {
      result_12.special_0 = IL64(2);
      return result_12;}}
  ;
  NB8 X60Qx_12 = isNegative_0_ref3e1grm1(x_3);
  result_12.negative_0 = X60Qx_12;
  NF64 X60Qx_13;
  if  (x_3 < 0.0) {
    {
      X60Qx_13 = ((NF64)- x_3);}}
  else {
    {
      X60Qx_13 = x_3;}}
  ;
  NF64 a_4 = X60Qx_13;
  NF64 X60Qx_14 = infinity_0_ref3e1grm1();
  if  (a_4 == X60Qx_14) {
    {
      result_12.special_0 = IL64(1);
      return result_12;}}
  ;
  NF64 X60Qx_15 = scale2_0_ref3e1grm1(1.0, ((NI64)(IL64(1) - bias_1)));
  if  (a_4 < X60Qx_15) {
    {
      NF64 X60Qx_16 = scale2_0_ref3e1grm1(a_4, ((NI64)(((NI64)(bias_1 + mantissaBits_1)) - IL64(1))));
      result_12.mantissa_0 = X60Qx_16;
      return result_12;}}
  ;
  NF64 low_0 = scale2_0_ref3e1grm1(1.0, mantissaBits_1);
  NF64 high_0 = ((NF64)(low_0 * 2.0));
  NI64 k_4 = IL64(0);
  if  (a_4 < low_0) {
    while  (NIM_TRUE) {
      {
        a_4 = ((NF64)(a_4 * 2.0));
        k_4 = ((NI64)(k_4 - IL64(1)));}
      if (!(a_4 < low_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  if  (high_0 <= a_4) {
    while  (NIM_TRUE) {
      {
        a_4 = ((NF64)(a_4 / 2.0));
        k_4 = ((NI64)(k_4 + IL64(1)));}
      if (!(high_0 <= a_4)) break;}}
  ;
  XC2QXB4Qlx_3: ;
  result_12.exponent_0 = ((NI64)(((NI64)(k_4 + bias_1)) + mantissaBits_1));
  result_12.mantissa_0 = ((NF64)(a_4 - low_0));
  return result_12;}
string_0_sysvq0asl hexOfInt_0_ref3e1grm1(NI64 v_0, NI64 digits_0){
  string_0_sysvq0asl result_13;
  nimStrWasMoved((&result_13));
  result_13 = (string_0_sysvq0asl){
    .bytes_0 = 0ull, .more_0 = NIM_NIL}
  ;
  NI64 k_5 = IL64(0);
  if  (k_5 < digits_0) {
    while  (NIM_TRUE) {
      {
        add_1_sysvq0asl((&result_13), (NC8)'0');
        k_5 = ((NI64)(k_5 + IL64(1)));}
      if (!(k_5 < digits_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  NI64 n_1 = v_0;
  k_5 = ((NI64)(digits_0 - IL64(1)));
  if  (IL64(0) <= k_5) {
    while  (NIM_TRUE) {
      {
        NC8 X60Qx_17 = getQ_10_sysvq0asl(hexChars_0_ref3e1grm1, ((NI64)(n_1 % IL64(16))));
        putQ_10_sysvq0asl((&result_13), k_5, X60Qx_17);
        n_1 = ((NI64)(n_1 / IL64(16)));
        k_5 = ((NI64)(k_5 - IL64(1)));}
      if (!(IL64(0) <= k_5)) break;}}
  ;
  XC2QXB4Qlx_3: ;
  return result_13;}
string_0_sysvq0asl hexOfFloat_0_ref3e1grm1(NF64 x_4, NB8 single_1){
  string_0_sysvq0asl result_14;
  nimStrWasMoved((&result_14));
  FloatParts_0_ref3e1grm1 p_0 = parts_0_ref3e1grm1(x_4, single_1);
  if  (single_1) {
    {
      if  (p_0.special_0 == IL64(2)) {
        {
          return (string_0_sysvq0asl){
            .bytes_0 = 3472328297086859262ull, .more_0 = (&strlit_0_I6037272290194368491_ref3e1grm1)}
          ;}}
      ;
      NI64 X60Qx_18;
      if  (p_0.special_0 == IL64(1)) {
        {
          X60Qx_18 = IL64(255);}}
      else {
        {
          X60Qx_18 = p_0.exponent_0;}}
      ;
      NI64 e_0 = X60Qx_18;
      NI64 high_1 = ((NI64)((NF64)(p_0.mantissa_0 / 1048576.0)));
      NI64 low_1 = ((NI64)((NF64)(p_0.mantissa_0 - ((NF64)(((NF64)high_1) * 1048576.0)))));
      NI64 X60Qx_19;
      if  (p_0.negative_0) {
        {
          X60Qx_19 = IL64(2048);}}
      else {
        {
          X60Qx_19 = IL64(0);}}
      ;
      NI64 sign_0 = X60Qx_19;
      string_0_sysvq0asl X60Qx_20 = hexOfInt_0_ref3e1grm1(((NI64)(((NI64)(sign_0 + ((NI64)(e_0 * IL64(8))))) + high_1)), IL64(3));
      string_0_sysvq0asl X60Qx_21 = hexOfInt_0_ref3e1grm1(low_1, IL64(5));
      result_14 = ampQ_3_sysvq0asl(X60Qx_20, X60Qx_21);
      nimStrDestroy(X60Qx_21);
      nimStrDestroy(X60Qx_20);}}
  else {
    {
      if  (p_0.special_0 == IL64(2)) {
        {
          return (string_0_sysvq0asl){
            .bytes_0 = 3472328331496929278ull, .more_0 = (&strlit_0_I16739221021888974638_ref3e1grm1)}
          ;}}
      ;
      NI64 X60Qx_22;
      if  (p_0.special_0 == IL64(1)) {
        {
          X60Qx_22 = IL64(2047);}}
      else {
        {
          X60Qx_22 = p_0.exponent_0;}}
      ;
      NI64 e_1 = X60Qx_22;
      NI64 high_2 = ((NI64)((NF64)(p_0.mantissa_0 / 16777216.0)));
      NI64 low_2 = ((NI64)((NF64)(p_0.mantissa_0 - ((NF64)(((NF64)high_2) * 16777216.0)))));
      NI64 X60Qx_23;
      if  (p_0.negative_0) {
        {
          X60Qx_23 = IL64(2048);}}
      else {
        {
          X60Qx_23 = IL64(0);}}
      ;
      NI64 sign_1 = X60Qx_23;
      string_0_sysvq0asl X60Qx_24 = hexOfInt_0_ref3e1grm1(((NI64)(sign_1 + e_1)), IL64(3));
      string_0_sysvq0asl X60Qx_25 = hexOfInt_0_ref3e1grm1(high_2, IL64(7));
      string_0_sysvq0asl X60Qx_26 = ampQ_3_sysvq0asl(X60Qx_24, X60Qx_25);
      string_0_sysvq0asl X60Qx_27 = hexOfInt_0_ref3e1grm1(low_2, IL64(6));
      result_14 = ampQ_3_sysvq0asl(X60Qx_26, X60Qx_27);
      nimStrDestroy(X60Qx_27);
      nimStrDestroy(X60Qx_26);
      nimStrDestroy(X60Qx_25);
      nimStrDestroy(X60Qx_24);}}
  ;
  return result_14;}
NF64 ulpDistance_0_ref3e1grm1(NF64 a_1, NF64 b_1, NB8 single_2){
  NF64 result_15;
  NB8 X60Qx_28 = sameBits_0_ref3e1grm1(a_1, b_1);
  if  (X60Qx_28) {
    {
      return 0.0;}}
  ;
  FloatParts_0_ref3e1grm1 p_1 = parts_0_ref3e1grm1(a_1, single_2);
  FloatParts_0_ref3e1grm1 q_0 = parts_0_ref3e1grm1(b_1, single_2);
  if  ((!(p_1.special_0 == IL64(0)))) {
    goto XC2QXB4Qct_1;}
  ;
  XC2QXB4Qcz_3: ;
  if  (q_0.special_0 == IL64(0)) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qct_1: ;
  {
    return 1e+300;}
  XC2QXB4Qce_2: ;
  NI64 X60Qx_29;
  if  (single_2) {
    {
      X60Qx_29 = IL64(23);}}
  else {
    {
      X60Qx_29 = IL64(52);}}
  ;
  NF64 perExponent_0 = scale2_0_ref3e1grm1(1.0, X60Qx_29);
  if  (p_1.negative_0 == q_0.negative_0) {
    {
      NI64 X60Qx_30;
      if  (p_1.exponent_0 == IL64(0)) {
        {
          X60Qx_30 = IL64(1);}}
      else {
        {
          X60Qx_30 = p_1.exponent_0;}}
      ;
      NI64 ea_0 = X60Qx_30;
      NI64 X60Qx_31;
      if  (q_0.exponent_0 == IL64(0)) {
        {
          X60Qx_31 = IL64(1);}}
      else {
        {
          X60Qx_31 = q_0.exponent_0;}}
      ;
      NI64 eb_0 = X60Qx_31;
      if  (IL64(1) < ((NI64)(ea_0 - eb_0))) {
        goto XC2QXB4Qct_4;}
      ;
      XC2QXB4Qcz_6: ;
      if  ((!(IL64(1) < ((NI64)(eb_0 - ea_0))))) {
        goto XC2QXB4Qce_5;}
      ;
      XC2QXB4Qct_4: ;
      {
        return 1e+300;}
      XC2QXB4Qce_5: ;
      NF64 X60Qx_32;
      if  (p_1.exponent_0 == IL64(0)) {
        {
          X60Qx_32 = p_1.mantissa_0;}}
      else {
        {
          X60Qx_32 = ((NF64)(p_1.mantissa_0 + perExponent_0));}}
      ;
      NF64 ma_0 = X60Qx_32;
      NF64 X60Qx_33;
      if  (q_0.exponent_0 == IL64(0)) {
        {
          X60Qx_33 = q_0.mantissa_0;}}
      else {
        {
          X60Qx_33 = ((NF64)(q_0.mantissa_0 + perExponent_0));}}
      ;
      NF64 mb_0 = X60Qx_33;
      result_15 = ((NF64)(((NF64)(((NF64)((NI64)(ea_0 - eb_0))) * perExponent_0)) + ((NF64)(ma_0 - mb_0))));
      if  (result_15 < 0.0) {
        {
          result_15 = ((NF64)- result_15);}}
      ;}}
  else {
    {
      if  (IL64(1) < p_1.exponent_0) {
        goto XC2QXB4Qct_7;}
      ;
      XC2QXB4Qcz_9: ;
      if  ((!(IL64(1) < q_0.exponent_0))) {
        goto XC2QXB4Qce_8;}
      ;
      XC2QXB4Qct_7: ;
      {
        return 1e+300;}
      XC2QXB4Qce_8: ;
      NF64 X60Qx_34;
      if  (p_1.exponent_0 == IL64(0)) {
        {
          X60Qx_34 = p_1.mantissa_0;}}
      else {
        {
          X60Qx_34 = ((NF64)(p_1.mantissa_0 + perExponent_0));}}
      ;
      NF64 ma_1 = X60Qx_34;
      NF64 X60Qx_35;
      if  (q_0.exponent_0 == IL64(0)) {
        {
          X60Qx_35 = q_0.mantissa_0;}}
      else {
        {
          X60Qx_35 = ((NF64)(q_0.mantissa_0 + perExponent_0));}}
      ;
      NF64 mb_1 = X60Qx_35;
      result_15 = ((NF64)(ma_1 + mb_1));}}
  ;
  return result_15;}
NB8 isFloatDtype_0_ref3e1grm1(string_0_sysvq0asl dtype_0){
  NB8 result_16;
  NB8 X60Qx_36;
  NB8 X60Qx_37 = eqQ_21_sysvq0asl(dtype_0, (string_0_sysvq0asl){
    .bytes_0 = 3762322500544652807ull, .more_0 = NIM_NIL}
  );
  if  (X60Qx_37) {
    {
      X60Qx_36 = NIM_TRUE;}}
  else {
    {
      NB8 X60Qx_38 = eqQ_21_sysvq0asl(dtype_0, (string_0_sysvq0asl){
        .bytes_0 = 3617362887538664967ull, .more_0 = NIM_NIL}
      );
      X60Qx_36 = X60Qx_38;}}
  ;
  result_16 = X60Qx_36;
  return result_16;}
NB8 isComplexDtype_0_ref3e1grm1(string_0_sysvq0asl dtype_1){
  NB8 result_17;
  NB8 X60Qx_39;
  NB8 X60Qx_40 = eqQ_21_sysvq0asl(dtype_1, (string_0_sysvq0asl){
    .bytes_0 = 8675459487327282174ull, .more_0 = (&strlit_0_I1605344753774012712_con0ljxz8)}
  );
  if  (X60Qx_40) {
    {
      X60Qx_39 = NIM_TRUE;}}
  else {
    {
      NB8 X60Qx_41 = eqQ_21_sysvq0asl(dtype_1, (string_0_sysvq0asl){
        .bytes_0 = 8675459487327282174ull, .more_0 = (&strlit_0_I7312419464253483109_con0ljxz8)}
      );
      X60Qx_39 = X60Qx_41;}}
  ;
  result_17 = X60Qx_39;
  return result_17;}
NB8 isSingle_0_ref3e1grm1(string_0_sysvq0asl dtype_2){
  NB8 result_18;
  NB8 X60Qx_42;
  NB8 X60Qx_43 = eqQ_21_sysvq0asl(dtype_2, (string_0_sysvq0asl){
    .bytes_0 = 3617362887538664967ull, .more_0 = NIM_NIL}
  );
  if  (X60Qx_43) {
    {
      X60Qx_42 = NIM_TRUE;}}
  else {
    {
      NB8 X60Qx_44 = eqQ_21_sysvq0asl(dtype_2, (string_0_sysvq0asl){
        .bytes_0 = 8675459487327282174ull, .more_0 = (&strlit_0_I7312419464253483109_con0ljxz8)}
      );
      X60Qx_42 = X60Qx_44;}}
  ;
  result_18 = X60Qx_42;
  return result_18;}
NB8 isUnsignedDtype_0_ref3e1grm1(string_0_sysvq0asl dtype_3){
  NB8 result_19;
  NB8 X60Qx_45;
  {
    NB8 X60Qx_48 = eqQ_21_sysvq0asl(dtype_3, (string_0_sysvq0asl){
      .bytes_0 = 62072719766789ull, .more_0 = NIM_NIL}
    );
    if  (X60Qx_48) {
      {
        goto X60QL_46;}}
    ;
    {
      NB8 X60Qx_49 = eqQ_21_sysvq0asl(dtype_3, (string_0_sysvq0asl){
        .bytes_0 = 15254024880747782ull, .more_0 = NIM_NIL}
      );
      if  (X60Qx_49) {
        {
          goto X60QL_46;}}
      ;}
    {
      NB8 X60Qx_50 = eqQ_21_sysvq0asl(dtype_3, (string_0_sysvq0asl){
        .bytes_0 = 14130323997160710ull, .more_0 = NIM_NIL}
      );
      if  (X60Qx_50) {
        {
          goto X60QL_46;}}
      ;}
    NB8 X60Qx_51 = eqQ_21_sysvq0asl(dtype_3, (string_0_sysvq0asl){
      .bytes_0 = 14696572485465350ull, .more_0 = NIM_NIL}
    );
    X60Qx_45 = X60Qx_51;}
  goto X60QL_47;
  X60QL_46: ;
  X60Qx_45 = NIM_TRUE;
  X60QL_47: ;
  result_19 = X60Qx_45;
  return result_19;}
NB8 isSignedDtype_0_ref3e1grm1(string_0_sysvq0asl dtype_4){
  NB8 result_20;
  NB8 X60Qx_52;
  {
    NB8 X60Qx_55 = eqQ_21_sysvq0asl(dtype_4, (string_0_sysvq0asl){
      .bytes_0 = 242471561476ull, .more_0 = NIM_NIL}
    );
    if  (X60Qx_55) {
      {
        goto X60QL_53;}}
    ;
    {
      NB8 X60Qx_56 = eqQ_21_sysvq0asl(dtype_4, (string_0_sysvq0asl){
        .bytes_0 = 59586034690309ull, .more_0 = NIM_NIL}
      );
      if  (X60Qx_56) {
        {
          goto X60QL_53;}}
      ;}
    {
      NB8 X60Qx_57 = eqQ_21_sysvq0asl(dtype_4, (string_0_sysvq0asl){
        .bytes_0 = 55196578113797ull, .more_0 = NIM_NIL}
      );
      if  (X60Qx_57) {
        {
          goto X60QL_53;}}
      ;}
    NB8 X60Qx_58 = eqQ_21_sysvq0asl(dtype_4, (string_0_sysvq0asl){
      .bytes_0 = 57408486271237ull, .more_0 = NIM_NIL}
    );
    X60Qx_52 = X60Qx_58;}
  goto X60QL_54;
  X60QL_53: ;
  X60Qx_52 = NIM_TRUE;
  X60QL_54: ;
  result_20 = X60Qx_52;
  return result_20;}
NI64 size_0_ref3e1grm1(seq_0_Iotb7mc_alg6wab0a shape_0){
  NI64 result_21;
  result_21 = IL64(1);
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_59;
  {
    {
      NI64* X60QxX60Qh_30;
      {
        {
          X60QxX60Qh_30 = (*(&shape_0)).data_0;
          returnLabelX60Qh_34: ;}}
      X60Qx_59 = (openArray_0_Ij9i6zj_alg6wab0a){
        .a_0 = X60QxX60Qh_30, .len_0 = (*(&shape_0)).len_0}
      ;
      returnLabelX60Qh_31: ;}}
  {
    NI64 X60Qii_0 = IL64(0);
    NI64 X60Qii_1;
    {
      {
        X60Qii_1 = X60Qx_59.len_0;
        returnLabelX60Qh_37: ;}}
    if  (X60Qii_0 < X60Qii_1) {
      while  (NIM_TRUE) {
        {
          NI64* X60Qii_2;
          {
            {
              X60Qii_2 = (&X60Qx_59.a_0[X60Qii_0]);
              returnLabelX60Qh_41: ;}}
          {
            result_21 = ((NI64)(result_21 * (*X60Qii_2)));}
          X60Qii_0 = ((NI64)(X60Qii_0 + IL64(1)));}
        {
          {
            X60Qii_1 = X60Qx_59.len_0;
            returnLabelX60Qh_44: ;}}
        if (!(X60Qii_0 < X60Qii_1)) break;}}
    ;
    X60Qii_3: ;}
  XC2QXB4Qlx_1: ;
  return result_21;}
RefArray_0_ref3e1grm1 floatArray_0_ref3e1grm1(string_0_sysvq0asl dtype_5, seq_0_Iotb7mc_alg6wab0a shape_1, seq_0_Izimvvd1_ans73xenm f_0){
  NB8 LENGC_OVF_ = NIM_FALSE;
  RefArray_0_ref3e1grm1 result_24;
  {
    {
      nimStrWasMoved((&(*(&result_24)).dtype_0));
      {
        seq_0_Iotb7mc_alg6wab0a* sX60Qh_73 = (&(*(&result_24)).shape_0);
        {
          (*sX60Qh_73).len_0 = IL64(0);
          (*sX60Qh_73).data_0 = NIM_NIL;
          returnLabelX60Qh_74: ;}}
      {
        seq_0_Izimvvd1_ans73xenm* sX60Qh_75 = (&(*(&result_24)).f_0);
        {
          (*sX60Qh_75).len_0 = IL64(0);
          (*sX60Qh_75).data_0 = NIM_NIL;
          returnLabelX60Qh_76: ;}}
      {
        seq_0_Iotb7mc_alg6wab0a* sX60Qh_77 = (&(*(&result_24)).i_0);
        {
          (*sX60Qh_77).len_0 = IL64(0);
          (*sX60Qh_77).data_0 = NIM_NIL;
          returnLabelX60Qh_78: ;}}
      {
        seq_0_Ijmiee61_con0ljxz8* sX60Qh_79 = (&(*(&result_24)).u_0);
        {
          (*sX60Qh_79).len_0 = IL64(0);
          (*sX60Qh_79).data_0 = NIM_NIL;
          returnLabelX60Qh_80: ;}}
      returnLabelX60Qh_72: ;}}
  seq_0_Iotb7mc_alg6wab0a X60Qx_60;
  {
    {
      X60Qx_60 = (seq_0_Iotb7mc_alg6wab0a){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_86: ;}}
  seq_0_Ijmiee61_con0ljxz8 X60Qx_61;
  {
    {
      X60Qx_61 = (seq_0_Ijmiee61_con0ljxz8){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_99: ;}}
  seq_0_Iotb7mc_alg6wab0a X60Qtmp_0 = X60Qx_60;
  seq_0_Ijmiee61_con0ljxz8 X60Qtmp_1 = X60Qx_61;
  string_0_sysvq0asl X60Qxc_0 = nimStrDup(dtype_5);
  seq_0_Iotb7mc_alg6wab0a X60Qxc_1;
  {
    {
      NI64 X60QxX60Qh_109;
      {
        {
          X60QxX60Qh_109 = shape_1.len_0;
          returnLabelX60Qh_115: ;}}
      {
        {
          if  (X60QxX60Qh_109 == IL64(0)) {
            X60Qxc_1 = (seq_0_Iotb7mc_alg6wab0a){
              .len_0 = X60QxX60Qh_109, .data_0 = NIM_NIL}
            ;}
          else {
            NI64 memSizeX60Qh_118;
            {
              {
                NI64 X60QconstRefTempX60Qh_124;
                LENGC_OVF_ = __builtin_mul_overflow(X60QxX60Qh_109, sizeof(NI64), &X60QconstRefTempX60Qh_124);
                memSizeX60Qh_118 = X60QconstRefTempX60Qh_124;
                if  (LENGC_OVF_) {
                  goto XC2QXB4QctX60Qh_126;}
                ;
                XC2QXB4QczX60Qh_125: ;
                if  ((!(((NI64)IL64(4611686018427387903)) < X60QxX60Qh_109))) {
                  goto XC2QXB4QceX60Qh_127;}
                ;
                XC2QXB4QctX60Qh_126: ;
                {
                  memSizeX60Qh_118 = ((NI64)IL64(9223372036854775807));}
                XC2QXB4QceX60Qh_127: ;
                returnLabelX60Qh_128: ;}}
            void* X60QxX60Qh_119 = alloc_1_sysvq0asl(memSizeX60Qh_118);
            X60Qxc_1 = (seq_0_Iotb7mc_alg6wab0a){
              .len_0 = X60QxX60Qh_109, .data_0 = ((NI64*)X60QxX60Qh_119)}
            ;
            if  ((!(X60Qxc_1.data_0 == NIM_NIL))) {
              string_0_sysvq0asl X60QxX60Qh_120 = (string_0_sysvq0asl){
                .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
              ;}
            else {
              X60Qxc_1.len_0 = IL64(0);
              oomHandler_0_sysvq0asl(memSizeX60Qh_118);}
            ;}
          ;
          returnLabelX60Qh_121: ;}}
      NI64 iX60Qh_110 = IL64(0);
      if  (iX60Qh_110 < X60Qxc_1.len_0) {
        while  (NIM_TRUE) {
          X60Qxc_1.data_0[iX60Qh_110] = shape_1.data_0[iX60Qh_110];
          iX60Qh_110 = ((NI64)(iX60Qh_110 + IL64(1)));
          if (!(iX60Qh_110 < X60Qxc_1.len_0)) break;}}
      ;
      XC2QXB4QlxX60Qh_111: ;
      returnLabelX60Qh_112: ;}}
  seq_0_Izimvvd1_ans73xenm X60Qxc_2;
  {
    {
      NI64 X60QxX60Qh_131;
      {
        {
          X60QxX60Qh_131 = f_0.len_0;
          returnLabelX60Qh_137: ;}}
      {
        {
          if  (X60QxX60Qh_131 == IL64(0)) {
            X60Qxc_2 = (seq_0_Izimvvd1_ans73xenm){
              .len_0 = X60QxX60Qh_131, .data_0 = NIM_NIL}
            ;}
          else {
            NI64 memSizeX60Qh_140;
            {
              {
                NI64 X60QconstRefTempX60Qh_146;
                LENGC_OVF_ = __builtin_mul_overflow(X60QxX60Qh_131, sizeof(NF64), &X60QconstRefTempX60Qh_146);
                memSizeX60Qh_140 = X60QconstRefTempX60Qh_146;
                if  (LENGC_OVF_) {
                  goto XC2QXB4QctX60Qh_148;}
                ;
                XC2QXB4QczX60Qh_147: ;
                if  ((!(((NI64)IL64(4611686018427387903)) < X60QxX60Qh_131))) {
                  goto XC2QXB4QceX60Qh_149;}
                ;
                XC2QXB4QctX60Qh_148: ;
                {
                  memSizeX60Qh_140 = ((NI64)IL64(9223372036854775807));}
                XC2QXB4QceX60Qh_149: ;
                returnLabelX60Qh_150: ;}}
            void* X60QxX60Qh_141 = alloc_1_sysvq0asl(memSizeX60Qh_140);
            X60Qxc_2 = (seq_0_Izimvvd1_ans73xenm){
              .len_0 = X60QxX60Qh_131, .data_0 = ((NF64*)X60QxX60Qh_141)}
            ;
            if  ((!(X60Qxc_2.data_0 == NIM_NIL))) {
              string_0_sysvq0asl X60QxX60Qh_142 = (string_0_sysvq0asl){
                .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
              ;}
            else {
              X60Qxc_2.len_0 = IL64(0);
              oomHandler_0_sysvq0asl(memSizeX60Qh_140);}
            ;}
          ;
          returnLabelX60Qh_143: ;}}
      NI64 iX60Qh_132 = IL64(0);
      if  (iX60Qh_132 < X60Qxc_2.len_0) {
        while  (NIM_TRUE) {
          X60Qxc_2.data_0[iX60Qh_132] = f_0.data_0[iX60Qh_132];
          iX60Qh_132 = ((NI64)(iX60Qh_132 + IL64(1)));
          if (!(iX60Qh_132 < X60Qxc_2.len_0)) break;}}
      ;
      XC2QXB4QlxX60Qh_133: ;
      returnLabelX60Qh_134: ;}}
  result_24 = (RefArray_0_ref3e1grm1){
    .dtype_0 = X60Qxc_0, .shape_0 = X60Qxc_1, .f_0 = X60Qxc_2, .i_0 = X60Qtmp_0, .u_0 = X60Qtmp_1}
  ;
  return result_24;}
seq_0_Ixdx2fh1_alg6wab0a splitOn_0_ref3e1grm1(string_0_sysvq0asl s_4, NC8 sep_0){
  seq_0_Ixdx2fh1_alg6wab0a result_29;
  eQwasMoved_1_I5vdnla_alg6wab0a((&result_29));
  result_29 = newSeqUninit_0_Im3cqd9X60Qbody_0_ref3e1grm1(IL64(0));
  string_0_sysvq0asl piece_0 = (string_0_sysvq0asl){
    .bytes_0 = 0ull, .more_0 = NIM_NIL}
  ;
  {
    NI64 X60Qii_9 = len_4_sysvq0asl(s_4);
    if  (IL64(0) < X60Qii_9) {
      {
        NC8* X60Qii_10 = readRawData_0_sysvq0asl((&s_4), IL64(0));
        NI64 X60Qii_11 = IL64(0);
        if  (X60Qii_11 < X60Qii_9) {
          while  (NIM_TRUE) {
            {
              NC8 X60Qii_13 = X60Qii_10[X60Qii_11];
              {
                if  (X60Qii_13 == sep_0) {
                  {
                    NI64 X60Qii_14 = len_4_sysvq0asl(piece_0);
                    if  (IL64(0) < X60Qii_14) {
                      {
                        string_0_sysvq0asl X60Qtmp_9 = piece_0;
                        nimStrWasMoved((&piece_0));
                        add_0_Ig6072n_cmdqs323n1((&result_29), X60Qtmp_9);}}
                    ;
                    nimStrDestroy(piece_0);
                    piece_0 = (string_0_sysvq0asl){
                      .bytes_0 = 0ull, .more_0 = NIM_NIL}
                    ;}}
                else {
                  {
                    add_1_sysvq0asl((&piece_0), X60Qii_13);}}
                ;}
              X60Qii_11 = ((NI64)(X60Qii_11 + IL64(1)));}
            if (!(X60Qii_11 < X60Qii_9)) break;}}
        ;
        X60Qii_12: ;}}
    ;}
  XC2QXB4Qlx_1: ;
  NI64 X60Qx_72 = len_4_sysvq0asl(piece_0);
  if  (IL64(0) < X60Qx_72) {
    {
      string_0_sysvq0asl X60Qtmp_10 = piece_0;
      nimStrWasMoved((&piece_0));
      add_0_Ig6072n_cmdqs323n1((&result_29), X60Qtmp_10);}}
  ;
  nimStrDestroy(piece_0);
  return result_29;}
NI64 parseDecimal_0_ref3e1grm1(string_0_sysvq0asl s_5, NB8* ok_2){
  NI64 result_30;
  NI64 X60Qx_73 = len_4_sysvq0asl(s_5);
  (*ok_2) = (IL64(0) < X60Qx_73);
  result_30 = IL64(0);
  NI64 k_6 = IL64(0);
  NB8 negative_1 = NIM_FALSE;
  {
    NI64 X60Qx_75 = len_4_sysvq0asl(s_5);
    if  ((!(IL64(0) < X60Qx_75))) {
      {
        goto X60QL_74;}}
    ;
    {
      NC8 X60Qx_76 = getQX60Qbody_10_sysvq0asl(s_5, IL64(0));
      if  ((!(X60Qx_76 == (NC8)'-'))) {
        {
          goto X60QL_74;}}
      ;}
    negative_1 = NIM_TRUE;
    k_6 = IL64(1);
    NI64 X60Qx_77 = len_4_sysvq0asl(s_5);
    (*ok_2) = (IL64(1) < X60Qx_77);}
  X60QL_74: ;
  NI64 X60Qx_78 = len_4_sysvq0asl(s_5);
  if  (k_6 < X60Qx_78) {
    while  (NIM_TRUE) {
      {
        {
          NC8 X60Qx_81 = getQX60Qbody_10_sysvq0asl(s_5, k_6);
          if  (X60Qx_81 < (NC8)'0') {
            {
              goto X60QL_80;}}
          ;
          {
            NC8 X60Qx_82 = getQX60Qbody_10_sysvq0asl(s_5, k_6);
            if  ((!((NC8)'9' < X60Qx_82))) {
              {
                goto X60QL_79;}}
            ;}
          X60QL_80: ;
          (*ok_2) = NIM_FALSE;
          return result_30;}
        X60QL_79: ;
        NC8 X60Qx_83 = getQX60Qbody_10_sysvq0asl(s_5, k_6);
        result_30 = ((NI64)(((NI64)(result_30 * IL64(10))) + ((NI64)(((NI64)X60Qx_83) - ((NI64)(NC8)'0')))));
        k_6 = ((NI64)(k_6 + IL64(1)));}
      X60Qx_78 = len_4_sysvq0asl(s_5);
      if (!(k_6 < X60Qx_78)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  if  (negative_1) {
    {
      result_30 = ((NI64)- result_30);}}
  ;
  return result_30;}
NI64 parseInt64_0_ref3e1grm1(string_0_sysvq0asl s_6, NB8* ok_3){
  NI64 result_31;
  NI64 X60Qx_84 = len_4_sysvq0asl(s_6);
  (*ok_3) = (IL64(0) < X60Qx_84);
  result_31 = ((NI64)IL64(0));
  NI64 k_7 = IL64(0);
  NB8 negative_2 = NIM_FALSE;
  {
    NI64 X60Qx_86 = len_4_sysvq0asl(s_6);
    if  ((!(IL64(0) < X60Qx_86))) {
      {
        goto X60QL_85;}}
    ;
    {
      NC8 X60Qx_87 = getQX60Qbody_10_sysvq0asl(s_6, IL64(0));
      if  ((!(X60Qx_87 == (NC8)'-'))) {
        {
          goto X60QL_85;}}
      ;}
    negative_2 = NIM_TRUE;
    k_7 = IL64(1);
    NI64 X60Qx_88 = len_4_sysvq0asl(s_6);
    (*ok_3) = (IL64(1) < X60Qx_88);}
  X60QL_85: ;
  NI64 X60Qx_89 = len_4_sysvq0asl(s_6);
  if  (k_7 < X60Qx_89) {
    while  (NIM_TRUE) {
      {
        {
          NC8 X60Qx_92 = getQX60Qbody_10_sysvq0asl(s_6, k_7);
          if  (X60Qx_92 < (NC8)'0') {
            {
              goto X60QL_91;}}
          ;
          {
            NC8 X60Qx_93 = getQX60Qbody_10_sysvq0asl(s_6, k_7);
            if  ((!((NC8)'9' < X60Qx_93))) {
              {
                goto X60QL_90;}}
            ;}
          X60QL_91: ;
          (*ok_3) = NIM_FALSE;
          return result_31;}
        X60QL_90: ;
        NC8 X60Qx_94 = getQX60Qbody_10_sysvq0asl(s_6, k_7);
        result_31 = ((NI64)(((NI64)(result_31 * ((NI64)IL64(10)))) - ((NI64)((NI64)(((NI64)X60Qx_94) - ((NI64)(NC8)'0'))))));
        k_7 = ((NI64)(k_7 + IL64(1)));}
      X60Qx_89 = len_4_sysvq0asl(s_6);
      if (!(k_7 < X60Qx_89)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  if  ((!negative_2)) {
    {
      result_31 = ((NI64)- result_31);}}
  ;
  return result_31;}
NU64 parseUint64_0_ref3e1grm1(string_0_sysvq0asl s_7, NB8* ok_4){
  NU64 result_32;
  NI64 X60Qx_95 = len_4_sysvq0asl(s_7);
  (*ok_4) = (IL64(0) < X60Qx_95);
  result_32 = ((NU64)0ull);
  {
    NI64 X60Qii_15 = len_4_sysvq0asl(s_7);
    if  (IL64(0) < X60Qii_15) {
      {
        NC8* X60Qii_16 = readRawData_0_sysvq0asl((&s_7), IL64(0));
        NI64 X60Qii_17 = IL64(0);
        if  (X60Qii_17 < X60Qii_15) {
          while  (NIM_TRUE) {
            {
              NC8 X60Qii_19 = X60Qii_16[X60Qii_17];
              {
                if  (X60Qii_19 < (NC8)'0') {
                  goto X60Qii_21;}
                ;
                X60Qii_20: ;
                if  ((!((NC8)'9' < X60Qii_19))) {
                  goto X60Qii_22;}
                ;
                X60Qii_21: ;
                {
                  (*ok_4) = NIM_FALSE;
                  return result_32;}
                X60Qii_22: ;
                result_32 = ((NU64)(((NU64)(result_32 * ((NU64)10ull))) + ((NU64)((NI64)(((NI64)X60Qii_19) - ((NI64)(NC8)'0'))))));}
              X60Qii_17 = ((NI64)(X60Qii_17 + IL64(1)));}
            if (!(X60Qii_17 < X60Qii_15)) break;}}
        ;
        X60Qii_18: ;}}
    ;}
  XC2QXB4Qlx_1: ;
  return result_32;}
seq_0_Iotb7mc_alg6wab0a parseShape_0_ref3e1grm1(string_0_sysvq0asl s_8, NB8* ok_5){
  seq_0_Iotb7mc_alg6wab0a result_33;
  eQwasMoved_1_Ia0kll01_alg6wab0a((&result_33));
  result_33 = newSeqUninit_0_I7whkjh1X60Qbody_0_ref3e1grm1(IL64(0));
  (*ok_5) = NIM_TRUE;
  NB8 X60Qx_96 = eqQ_21_sysvq0asl(s_8, (string_0_sysvq0asl){
    .bytes_0 = 11521ull, .more_0 = NIM_NIL}
  );
  if  (X60Qx_96) {
    {
      return result_33;}}
  ;
  seq_0_Ixdx2fh1_alg6wab0a X60Qx_97 = splitOn_0_ref3e1grm1(s_8, (NC8)',');
  openArray_0_Ig73pnk_alg6wab0a X60Qx_98 = toOpenArray_1_I6b60gk1_con0ljxz8((&X60Qx_97));
  {
    NI64 X60Qii_23 = IL64(0);
    NI64 X60Qii_24 = len_6_Igv2wyu1_con0ljxz8(X60Qx_98);
    if  (X60Qii_23 < X60Qii_24) {
      while  (NIM_TRUE) {
        {
          string_0_sysvq0asl* X60Qii_25 = getQ_11_IggvztrX60Qbody_0_ref3e1grm1(X60Qx_98, X60Qii_23);
          {
            NB8 X60Qii_27 = NIM_FALSE;
            NI64 X60Qii_28 = parseDecimal_0_ref3e1grm1((*X60Qii_25), (&X60Qii_27));
            add_0_I8fahwb_ask5c81m5((&result_33), X60Qii_28);
            if  ((!X60Qii_27)) {
              {
                (*ok_5) = NIM_FALSE;}}
            ;}
          X60Qii_23 = ((NI64)(X60Qii_23 + IL64(1)));}
        X60Qii_24 = len_6_Igv2wyu1_con0ljxz8(X60Qx_98);
        if (!(X60Qii_23 < X60Qii_24)) break;}}
    ;
    X60Qii_26: ;}
  XC2QXB4Qlx_1: ;
  eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_97);
  return result_33;}
RefArray_0_ref3e1grm1 parseArray_0_ref3e1grm1(seq_0_Ixdx2fh1_alg6wab0a words_0, NI64 first_2, NB8* ok_6){
  RefArray_0_ref3e1grm1 result_35;
  eQwasmovedQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&result_35));
  (*ok_6) = NIM_FALSE;
  seq_0_Iotb7mc_alg6wab0a X60Qx_100 = newSeqUninit_0_I7whkjh1X60Qbody_0_ref3e1grm1(IL64(0));
  seq_0_Izimvvd1_ans73xenm X60Qx_101 = newSeqUninit_0_I02czk9X60Qbody_0_ref3e1grm1(IL64(0));
  seq_0_Iotb7mc_alg6wab0a X60Qx_102 = newSeqUninit_0_I7whkjh1X60Qbody_0_ref3e1grm1(IL64(0));
  seq_0_Ijmiee61_con0ljxz8 X60Qx_103 = newSeqUninit_0_Igtmzv6X60Qbody_0_ref3e1grm1(IL64(0));
  seq_0_Iotb7mc_alg6wab0a X60Qtmp_11 = X60Qx_100;
  eQwasMoved_1_Ia0kll01_alg6wab0a((&X60Qx_100));
  seq_0_Izimvvd1_ans73xenm X60Qtmp_12 = X60Qx_101;
  eQwasMoved_1_Iu8y1ro1_ans73xenm((&X60Qx_101));
  seq_0_Iotb7mc_alg6wab0a X60Qtmp_13 = X60Qx_102;
  eQwasMoved_1_Ia0kll01_alg6wab0a((&X60Qx_102));
  seq_0_Ijmiee61_con0ljxz8 X60Qtmp_14 = X60Qx_103;
  eQwasMoved_1_I6m9e8j_con0ljxz8((&X60Qx_103));
  result_35 = (RefArray_0_ref3e1grm1){
    .dtype_0 = (string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    , .shape_0 = X60Qtmp_11, .f_0 = X60Qtmp_12, .i_0 = X60Qtmp_13, .u_0 = X60Qtmp_14}
  ;
  {
    NI64 X60Qx_106 = len_3_Ixq6taz_alg6wab0a(words_0);
    if  (X60Qx_106 < ((NI64)(first_2 + IL64(3)))) {
      {
        goto X60QL_105;}}
    ;
    {
      string_0_sysvq0asl* X60Qx_107 = getQ_8_Io06vsh1_dra68ls39((&words_0), ((NI64)(first_2 + IL64(2))));
      NB8 X60Qx_108 = eqQ_21_sysvq0asl((*X60Qx_107), (string_0_sysvq0asl){
        .bytes_0 = 14849ull, .more_0 = NIM_NIL}
      );
      if  (X60Qx_108) {
        {
          goto X60QL_104;}}
      ;}
    X60QL_105: ;
    eQdestroy_1_Ic8bbvt1_con0ljxz8(X60Qx_103);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_102);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_101);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_100);
    return result_35;}
  X60QL_104: ;
  string_0_sysvq0asl* X60Qx_109 = getQ_8_Io06vsh1_dra68ls39((&words_0), first_2);
  string_0_sysvq0asl* X60Qlhs_15 = (&result_35.dtype_0);
  nimStrDestroy((*X60Qlhs_15));
  string_0_sysvq0asl X60Qxc_10 = nimStrDup((*X60Qx_109));
  (*X60Qlhs_15) = X60Qxc_10;
  NB8 good_1 = NIM_FALSE;
  string_0_sysvq0asl* X60Qx_110 = getQ_8_Io06vsh1_dra68ls39((&words_0), ((NI64)(first_2 + IL64(1))));
  seq_0_Iotb7mc_alg6wab0a X60Qx_111 = parseShape_0_ref3e1grm1((*X60Qx_110), (&good_1));
  seq_0_Iotb7mc_alg6wab0a* X60Qlhs_16 = (&result_35.shape_0);
  eQdestroy_1_Iez2nr5_alg6wab0a((*X60Qlhs_16));
  (*X60Qlhs_16) = X60Qx_111;
  eQwasMoved_1_Ia0kll01_alg6wab0a((&X60Qx_111));
  if  ((!good_1)) {
    {
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_111);
      eQdestroy_1_Ic8bbvt1_con0ljxz8(X60Qx_103);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_102);
      eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_101);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_100);
      return result_35;}}
  ;
  string_0_sysvq0asl dtype_8 = nimStrDup(result_35.dtype_0);
  NI64 k_8 = ((NI64)(first_2 + IL64(3)));
  NI64 X60Qx_112 = len_3_Ixq6taz_alg6wab0a(words_0);
  if  (k_8 < X60Qx_112) {
    while  (NIM_TRUE) {
      {
        good_1 = NIM_FALSE;
        {
          NB8 X60Qx_116 = eqQ_21_sysvq0asl(dtype_8, (string_0_sysvq0asl){
            .bytes_0 = 3762322500544652807ull, .more_0 = NIM_NIL}
          );
          if  (X60Qx_116) {
            {
              goto X60QL_115;}}
          ;
          {
            NB8 X60Qx_117 = eqQ_21_sysvq0asl(dtype_8, (string_0_sysvq0asl){
              .bytes_0 = 8675459487327282174ull, .more_0 = (&strlit_0_I1605344753774012712_con0ljxz8)}
            );
            if  ((!X60Qx_117)) {
              {
                goto X60QL_114;}}
            ;}
          X60QL_115: ;
          string_0_sysvq0asl* X60Qx_118 = getQ_8_Io06vsh1_dra68ls39((&words_0), k_8);
          NF64 X60Qx_119 = float64FromHex_0_ref3e1grm1((*X60Qx_118), (&good_1));
          add_0_Irfqsxp_con0ljxz8((&result_35.f_0), X60Qx_119);}
        goto X60QL_113;
        X60QL_114: ;
        {
          NB8 X60Qx_122 = eqQ_21_sysvq0asl(dtype_8, (string_0_sysvq0asl){
            .bytes_0 = 3617362887538664967ull, .more_0 = NIM_NIL}
          );
          if  (X60Qx_122) {
            {
              goto X60QL_121;}}
          ;
          {
            NB8 X60Qx_123 = eqQ_21_sysvq0asl(dtype_8, (string_0_sysvq0asl){
              .bytes_0 = 8675459487327282174ull, .more_0 = (&strlit_0_I7312419464253483109_con0ljxz8)}
            );
            if  ((!X60Qx_123)) {
              {
                goto X60QL_120;}}
            ;}
          X60QL_121: ;
          string_0_sysvq0asl* X60Qx_124 = getQ_8_Io06vsh1_dra68ls39((&words_0), k_8);
          NF64 X60Qx_125 = float32FromHex_0_ref3e1grm1((*X60Qx_124), (&good_1));
          add_0_Irfqsxp_con0ljxz8((&result_35.f_0), X60Qx_125);}
        goto X60QL_113;
        X60QL_120: ;
        {
          NB8 X60Qx_128 = eqQ_21_sysvq0asl(dtype_8, (string_0_sysvq0asl){
            .bytes_0 = 465726038532ull, .more_0 = NIM_NIL}
          );
          if  (X60Qx_128) {
            {
              goto X60QL_127;}}
          ;
          {
            NB8 X60Qx_129 = isSignedDtype_0_ref3e1grm1(dtype_8);
            if  ((!X60Qx_129)) {
              {
                goto X60QL_126;}}
            ;}
          X60QL_127: ;
          string_0_sysvq0asl* X60Qx_130 = getQ_8_Io06vsh1_dra68ls39((&words_0), k_8);
          NI64 X60Qx_131 = parseInt64_0_ref3e1grm1((*X60Qx_130), (&good_1));
          add_0_I8fahwb_ask5c81m5((&result_35.i_0), X60Qx_131);}
        goto X60QL_113;
        X60QL_126: ;
        {
          NB8 X60Qx_132 = isUnsignedDtype_0_ref3e1grm1(dtype_8);
          if  ((!X60Qx_132)) {
            {
              goto X60QL_113;}}
          ;
          string_0_sysvq0asl* X60Qx_133 = getQ_8_Io06vsh1_dra68ls39((&words_0), k_8);
          NU64 X60Qx_134 = parseUint64_0_ref3e1grm1((*X60Qx_133), (&good_1));
          add_0_I388oob1_con0ljxz8((&result_35.u_0), X60Qx_134);}
        X60QL_113: ;
        if  ((!good_1)) {
          {
            nimStrDestroy(dtype_8);
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_111);
            eQdestroy_1_Ic8bbvt1_con0ljxz8(X60Qx_103);
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_102);
            eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_101);
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_100);
            return result_35;}}
        ;
        k_8 = ((NI64)(k_8 + IL64(1)));}
      X60Qx_112 = len_3_Ixq6taz_alg6wab0a(words_0);
      if (!(k_8 < X60Qx_112)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  NI64 X60Qx_135 = len_3_Ixq6taz_alg6wab0a(words_0);
  NI64 count_0 = ((NI64)(((NI64)(X60Qx_135 - first_2)) - IL64(3)));
  NI64 X60Qx_136;
  NB8 X60Qx_137 = isComplexDtype_0_ref3e1grm1(dtype_8);
  if  (X60Qx_137) {
    {
      NI64 X60Qx_138 = size_0_ref3e1grm1(result_35.shape_0);
      X60Qx_136 = ((NI64)(IL64(2) * X60Qx_138));}}
  else {
    {
      NI64 X60Qx_139 = size_0_ref3e1grm1(result_35.shape_0);
      X60Qx_136 = X60Qx_139;}}
  ;
  NI64 wanted_0 = X60Qx_136;
  (*ok_6) = (count_0 == wanted_0);
  nimStrDestroy(dtype_8);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_111);
  eQdestroy_1_Ic8bbvt1_con0ljxz8(X60Qx_103);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_102);
  eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_101);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_100);
  return result_35;}
RefCase_0_ref3e1grm1 emptyCase_0_ref3e1grm1(string_0_sysvq0asl function_0){
  RefCase_0_ref3e1grm1 result_37;
  eQwasmovedQ_SX52efX43aseX2e0X2eref3e1grm1_0_ref3e1grm1((&result_37));
  seq_0_I0tuylb_ans73xenm X60Qx_140 = newSeqUninit_0_Imja46cX60Qbody_0_ref3e1grm1(IL64(0));
  seq_0_Iotb7mc_alg6wab0a X60Qx_141 = newSeqUninit_0_I7whkjh1X60Qbody_0_ref3e1grm1(IL64(0));
  seq_0_Izimvvd1_ans73xenm X60Qx_142 = newSeqUninit_0_I02czk9X60Qbody_0_ref3e1grm1(IL64(0));
  seq_0_Iotb7mc_alg6wab0a X60Qx_143 = newSeqUninit_0_I7whkjh1X60Qbody_0_ref3e1grm1(IL64(0));
  seq_0_Ijmiee61_con0ljxz8 X60Qx_144 = newSeqUninit_0_Igtmzv6X60Qbody_0_ref3e1grm1(IL64(0));
  seq_0_I0tuylb_ans73xenm X60Qx_145 = newSeqUninit_0_Imja46cX60Qbody_0_ref3e1grm1(IL64(0));
  seq_0_I0tuylb_ans73xenm X60Qtmp_17 = X60Qx_140;
  seq_0_Iotb7mc_alg6wab0a X60Qtmp_18 = X60Qx_141;
  seq_0_Izimvvd1_ans73xenm X60Qtmp_19 = X60Qx_142;
  seq_0_Iotb7mc_alg6wab0a X60Qtmp_20 = X60Qx_143;
  seq_0_Ijmiee61_con0ljxz8 X60Qtmp_21 = X60Qx_144;
  seq_0_I0tuylb_ans73xenm X60Qtmp_22 = X60Qx_145;
  string_0_sysvq0asl X60Qxc_11 = nimStrDup(function_0);
  result_37 = (RefCase_0_ref3e1grm1){
    .function_0 = X60Qxc_11, .label_0 = (string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    , .tol_0 = IL64(0), .whole_0 = IL64(0), .signal_0 = IL64(0), .args_0 = X60Qtmp_17, .expected_0 = (RefArray_0_ref3e1grm1){
      .dtype_0 = (string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      , .shape_0 = X60Qtmp_18, .f_0 = X60Qtmp_19, .i_0 = X60Qtmp_20, .u_0 = X60Qtmp_21}
    , .answers_0 = X60Qtmp_22}
  ;
  return result_37;}
RefArg_0_ref3e1grm1 emptyArg_0_ref3e1grm1(string_0_sysvq0asl name_0, string_0_sysvq0asl kind_0){
  RefArg_0_ref3e1grm1 result_38;
  eQwasmovedQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&result_38));
  seq_0_Iotb7mc_alg6wab0a X60Qx_146 = newSeqUninit_0_I7whkjh1X60Qbody_0_ref3e1grm1(IL64(0));
  seq_0_Izimvvd1_ans73xenm X60Qx_147 = newSeqUninit_0_I02czk9X60Qbody_0_ref3e1grm1(IL64(0));
  seq_0_Iotb7mc_alg6wab0a X60Qx_148 = newSeqUninit_0_I7whkjh1X60Qbody_0_ref3e1grm1(IL64(0));
  seq_0_Ijmiee61_con0ljxz8 X60Qx_149 = newSeqUninit_0_Igtmzv6X60Qbody_0_ref3e1grm1(IL64(0));
  seq_0_Iotb7mc_alg6wab0a X60Qx_150 = newSeqUninit_0_I7whkjh1X60Qbody_0_ref3e1grm1(IL64(0));
  seq_0_Iotb7mc_alg6wab0a X60Qtmp_23 = X60Qx_146;
  seq_0_Izimvvd1_ans73xenm X60Qtmp_24 = X60Qx_147;
  seq_0_Iotb7mc_alg6wab0a X60Qtmp_25 = X60Qx_148;
  seq_0_Ijmiee61_con0ljxz8 X60Qtmp_26 = X60Qx_149;
  seq_0_Iotb7mc_alg6wab0a X60Qtmp_27 = X60Qx_150;
  string_0_sysvq0asl X60Qxc_12 = nimStrDup(name_0);
  string_0_sysvq0asl X60Qxc_13 = nimStrDup(kind_0);
  result_38 = (RefArg_0_ref3e1grm1){
    .name_0 = X60Qxc_12, .kind_0 = X60Qxc_13, .arr_0 = (RefArray_0_ref3e1grm1){
      .dtype_0 = (string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      , .shape_0 = X60Qtmp_23, .f_0 = X60Qtmp_24, .i_0 = X60Qtmp_25, .u_0 = X60Qtmp_26}
    , .intValue_0 = IL64(0), .floatValue_0 = 0.0, .imagValue_0 = 0.0, .boolValue_0 = NIM_FALSE, .ints_0 = X60Qtmp_27, .str_0 = (string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}}
  ;
  return result_38;}
RefFile_0_ref3e1grm1 parseReference_0_ref3e1grm1(string_0_sysvq0asl text_0){
  NB8 LENGC_OVF_ = NIM_FALSE;
  RefFile_0_ref3e1grm1 result_39;
  {
    {
      nimStrWasMoved((&(*(&result_39)).numpy_0));
      nimStrWasMoved((&(*(&result_39)).scipy_0));
      nimStrWasMoved((&(*(&result_39)).scikitLearn_0));
      nimStrWasMoved((&(*(&result_39)).function_0));
      {
        seq_0_Ikibori_con0ljxz8* sX60Qh_401 = (&(*(&result_39)).cases_0);
        {
          (*sX60Qh_401).len_0 = IL64(0);
          (*sX60Qh_401).data_0 = NIM_NIL;
          returnLabelX60Qh_402: ;}}
      {
        seq_0_Ixdx2fh1_alg6wab0a* sX60Qh_403 = (&(*(&result_39)).problems_0);
        {
          (*sX60Qh_403).len_0 = IL64(0);
          (*sX60Qh_403).data_0 = NIM_NIL;
          returnLabelX60Qh_404: ;}}
      returnLabelX60Qh_400: ;}}
  seq_0_Ikibori_con0ljxz8 X60Qx_151;
  {
    {
      X60Qx_151 = (seq_0_Ikibori_con0ljxz8){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_410: ;}}
  seq_0_Ixdx2fh1_alg6wab0a X60Qx_152;
  {
    {
      X60Qx_152 = (seq_0_Ixdx2fh1_alg6wab0a){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_423: ;}}
  seq_0_Ikibori_con0ljxz8 X60Qtmp_28 = X60Qx_151;
  {
    {
      (*(&X60Qx_151)).len_0 = IL64(0);
      (*(&X60Qx_151)).data_0 = NIM_NIL;
      returnLabelX60Qh_432: ;}}
  seq_0_Ixdx2fh1_alg6wab0a X60Qtmp_29 = X60Qx_152;
  {
    {
      (*(&X60Qx_152)).len_0 = IL64(0);
      (*(&X60Qx_152)).data_0 = NIM_NIL;
      returnLabelX60Qh_434: ;}}
  result_39 = (RefFile_0_ref3e1grm1){
    .numpy_0 = (string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    , .scipy_0 = (string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    , .scikitLearn_0 = (string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    , .function_0 = (string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    , .cases_0 = X60Qtmp_28, .problems_0 = X60Qtmp_29}
  ;
  RefCase_0_ref3e1grm1 current_0 = emptyCase_0_ref3e1grm1((string_0_sysvq0asl){
    .bytes_0 = 0ull, .more_0 = NIM_NIL}
  );
  NB8 open_0 = NIM_FALSE;
  NI64 number_0 = IL64(0);
  seq_0_Ixdx2fh1_alg6wab0a X60Qx_153 = splitOn_0_ref3e1grm1(text_0, (NC8)'\012');
  openArray_0_Ig73pnk_alg6wab0a X60Qx_154;
  {
    {
      string_0_sysvq0asl* X60QxX60Qh_437;
      {
        {
          X60QxX60Qh_437 = (*(&X60Qx_153)).data_0;
          returnLabelX60Qh_441: ;}}
      X60Qx_154 = (openArray_0_Ig73pnk_alg6wab0a){
        .a_0 = X60QxX60Qh_437, .len_0 = (*(&X60Qx_153)).len_0}
      ;
      returnLabelX60Qh_438: ;}}
  {
    NI64 X60Qii_29 = IL64(0);
    NI64 X60Qii_30;
    {
      {
        X60Qii_30 = X60Qx_154.len_0;
        returnLabelX60Qh_444: ;}}
    if  (X60Qii_29 < X60Qii_30) {
      while  (NIM_TRUE) {
        {
          string_0_sysvq0asl* X60Qii_31;
          {
            {
              X60Qii_31 = (&X60Qx_154.a_0[X60Qii_29]);
              returnLabelX60Qh_448: ;}}
          {
            {
              number_0 = ((NI64)(number_0 + IL64(1)));
              seq_0_Ixdx2fh1_alg6wab0a X60Qii_33 = splitOn_0_ref3e1grm1((*X60Qii_31), (NC8)' ');
              NI64 X60Qii_34;
              {
                {
                  X60Qii_34 = X60Qii_33.len_0;
                  returnLabelX60Qh_451: ;}}
              if  (X60Qii_34 == IL64(0)) {
                {
                  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_0 = exc_0_sysvq0asl;
                  exc_0_sysvq0asl = NIM_NIL;
                  {
                    {
                      if  ((!(X60Qii_33.data_0 == NIM_NIL))) {
                        {
                          NI64 iX60Qh_453 = IL64(0);
                          if  (iX60Qh_453 < X60Qii_33.len_0) {
                            while  (NIM_TRUE) {
                              {
                                nimStrDestroy(X60Qii_33.data_0[iX60Qh_453]);
                                iX60Qh_453 = ((NI64)(iX60Qh_453 + IL64(1)));}
                              if (!(iX60Qh_453 < X60Qii_33.len_0)) break;}}
                          ;
                          XC2QXB4QlxX60Qh_454: ;
                          NB8 fencedX60Qh_455;
                          {
                            {
                              fencedX60Qh_455 = NIM_FALSE;
                              returnLabelX60Qh_458: ;}}
                          dealloc_1_sysvq0asl(((void*)((void*)X60Qii_33.data_0)));
                          seqFenceExit_0_sysvq0asl(fencedX60Qh_455);}}
                      ;
                      returnLabelX60Qh_456: ;}}
                  exc_0_sysvq0asl = X60QexitExc_0;
                  goto X60Qii_133;}}
              ;
              string_0_sysvq0asl* X60Qii_35;
              {
                {
                  X60Qii_35 = (&(*(&X60Qii_33)).data_0[IL64(0)]);
                  returnLabelX60Qh_462: ;}}
              string_0_sysvq0asl X60Qii_36 = nimStrDup((*X60Qii_35));
              NI64 X60Qii_37;
              {
                {
                  X60Qii_37 = X60Qii_33.len_0;
                  returnLabelX60Qh_465: ;}}
              NB8 X60Qii_38 = (IL64(2) <= X60Qii_37);
              {
                NB8 X60Qii_39 = eqQ_21_sysvq0asl(X60Qii_36, (string_0_sysvq0asl){
                  .bytes_0 = 8227365626727984894ull, .more_0 = (&strlit_0_I13506639207213464931_ref3e1grm1)}
                );
                if  ((!X60Qii_39)) {
                  {
                    goto X60Qii_43;}}
                ;
                NB8 X60Qii_40;
                if  (X60Qii_38) {
                  {
                    string_0_sysvq0asl* X60Qii_41;
                    {
                      {
                        if  ((!(IL64(1) < (*(&X60Qii_33)).len_0))) {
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
                            X60Qii_41 = (&(*(&(*(&X60Qii_33)))).data_0[IL64(1)]);
                            returnLabelX60Qh_473: ;}}
                        returnLabelX60Qh_469: ;}}
                    NB8 X60Qii_42 = eqQ_21_sysvq0asl((*X60Qii_41), (string_0_sysvq0asl){
                      .bytes_0 = 12545ull, .more_0 = NIM_NIL}
                    );
                    X60Qii_40 = X60Qii_42;}}
                else {
                  {
                    X60Qii_40 = NIM_FALSE;}}
                ;
                X60Qii_38 = X60Qii_40;}
              goto X60Qii_128;
              X60Qii_43: ;
              {
                NB8 X60Qii_44 = eqQ_21_sysvq0asl(X60Qii_36, (string_0_sysvq0asl){
                  .bytes_0 = 133523779710469ull, .more_0 = NIM_NIL}
                );
                if  ((!X60Qii_44)) {
                  {
                    goto X60Qii_46;}}
                ;
                if  ((!X60Qii_38)) {
                  {
                    goto X60Qii_46;}}
                ;
                string_0_sysvq0asl* X60Qii_45;
                {
                  {
                    if  ((!(IL64(1) < (*(&X60Qii_33)).len_0))) {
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
                        X60Qii_45 = (&(*(&(*(&X60Qii_33)))).data_0[IL64(1)]);
                        returnLabelX60Qh_481: ;}}
                    returnLabelX60Qh_477: ;}}
                string_0_sysvq0asl* X60Qlhs_30 = (&result_39.numpy_0);
                nimStrDestroy((*X60Qlhs_30));
                string_0_sysvq0asl X60Qxc_14 = nimStrDup((*X60Qii_45));
                (*X60Qlhs_30) = X60Qxc_14;}
              goto X60Qii_128;
              X60Qii_46: ;
              {
                NB8 X60Qii_47 = eqQ_21_sysvq0asl(X60Qii_36, (string_0_sysvq0asl){
                  .bytes_0 = 133523711423237ull, .more_0 = NIM_NIL}
                );
                if  ((!X60Qii_47)) {
                  {
                    goto X60Qii_49;}}
                ;
                if  ((!X60Qii_38)) {
                  {
                    goto X60Qii_49;}}
                ;
                string_0_sysvq0asl* X60Qii_48;
                {
                  {
                    if  ((!(IL64(1) < (*(&X60Qii_33)).len_0))) {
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
                        X60Qii_48 = (&(*(&(*(&X60Qii_33)))).data_0[IL64(1)]);
                        returnLabelX60Qh_489: ;}}
                    returnLabelX60Qh_485: ;}}
                string_0_sysvq0asl* X60Qlhs_31 = (&result_39.scipy_0);
                nimStrDestroy((*X60Qlhs_31));
                string_0_sysvq0asl X60Qxc_15 = nimStrDup((*X60Qii_48));
                (*X60Qlhs_31) = X60Qxc_15;}
              goto X60Qii_128;
              X60Qii_49: ;
              {
                NB8 X60Qii_50 = eqQ_21_sysvq0asl(X60Qii_36, (string_0_sysvq0asl){
                  .bytes_0 = 3275358739055735806ull, .more_0 = (&strlit_0_I18415178145456425501_ref3e1grm1)}
                );
                if  ((!X60Qii_50)) {
                  {
                    goto X60Qii_52;}}
                ;
                if  ((!X60Qii_38)) {
                  {
                    goto X60Qii_52;}}
                ;
                string_0_sysvq0asl* X60Qii_51;
                {
                  {
                    if  ((!(IL64(1) < (*(&X60Qii_33)).len_0))) {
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
                        X60Qii_51 = (&(*(&(*(&X60Qii_33)))).data_0[IL64(1)]);
                        returnLabelX60Qh_497: ;}}
                    returnLabelX60Qh_493: ;}}
                string_0_sysvq0asl* X60Qlhs_32 = (&result_39.scikitLearn_0);
                nimStrDestroy((*X60Qlhs_32));
                string_0_sysvq0asl X60Qxc_16 = nimStrDup((*X60Qii_51));
                (*X60Qlhs_32) = X60Qxc_16;}
              goto X60Qii_128;
              X60Qii_52: ;
              {
                NB8 X60Qii_53 = eqQ_21_sysvq0asl(X60Qii_36, (string_0_sysvq0asl){
                  .bytes_0 = 8028075781168391934ull, .more_0 = (&strlit_0_I155458554138578825_ref3e1grm1)}
                );
                if  ((!X60Qii_53)) {
                  {
                    goto X60Qii_55;}}
                ;
                if  ((!X60Qii_38)) {
                  {
                    goto X60Qii_55;}}
                ;
                string_0_sysvq0asl* X60Qii_54;
                {
                  {
                    if  ((!(IL64(1) < (*(&X60Qii_33)).len_0))) {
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
                        X60Qii_54 = (&(*(&(*(&X60Qii_33)))).data_0[IL64(1)]);
                        returnLabelX60Qh_505: ;}}
                    returnLabelX60Qh_501: ;}}
                string_0_sysvq0asl* X60Qlhs_33 = (&result_39.function_0);
                nimStrDestroy((*X60Qlhs_33));
                string_0_sysvq0asl X60Qxc_17 = nimStrDup((*X60Qii_54));
                (*X60Qlhs_33) = X60Qxc_17;}
              goto X60Qii_128;
              X60Qii_55: ;
              {
                NB8 X60Qii_56 = eqQ_21_sysvq0asl(X60Qii_36, (string_0_sysvq0asl){
                  .bytes_0 = 435727459076ull, .more_0 = NIM_NIL}
                );
                if  ((!X60Qii_56)) {
                  {
                    goto X60Qii_60;}}
                ;
                if  ((!X60Qii_38)) {
                  {
                    goto X60Qii_60;}}
                ;
                if  (open_0) {
                  {
                    NI64 X60Qii_57 = len_4_sysvq0asl(current_0.label_0);
                    string_0_sysvq0asl X60Qii_58 = newStringOfCap_0_sysvq0asl(((NI64)(X60Qii_57 + IL64(21))));
                    add_2_sysvq0asl((&X60Qii_58), (string_0_sysvq0asl){
                      .bytes_0 = 35620099547909ull, .more_0 = NIM_NIL}
                    );
                    add_2_sysvq0asl((&X60Qii_58), current_0.label_0);
                    add_2_sysvq0asl((&X60Qii_58), (string_0_sysvq0asl){
                      .bytes_0 = 8029390865575715070ull, .more_0 = (&strlit_0_I13810658637629029762_ref3e1grm1)}
                    );
                    string_0_sysvq0asl X60Qtmp_34 = X60Qii_58;
                    {
                      seq_0_Ixdx2fh1_alg6wab0a* sX60Qh_506 = (&result_39.problems_0);
                      {
                        NB8 fencedX60Qh_508;
                        {
                          {
                            fencedX60Qh_508 = NIM_FALSE;
                            returnLabelX60Qh_517: ;}}
                        NI64 LX60Qh_509 = (*sX60Qh_506).len_0;
                        {
                          NI64 X60QxX60Qh_510;
                          {
                            seq_0_Ixdx2fh1_alg6wab0a sX60Qh_518 = (*sX60Qh_506);
                            {
                              if  ((!(sX60Qh_518.data_0 == NIM_NIL))) {
                                {
                                  NI64 X60QxX60Qh_521 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_518.data_0)));
                                  X60QxX60Qh_510 = X60QxX60Qh_521;}}
                              else {
                                {
                                  X60QxX60Qh_510 = IL64(0);}}
                              ;
                              returnLabelX60Qh_522: ;}}
                          if  ((!(X60QxX60Qh_510 < ((NI64)(((NI64)(LX60Qh_509 * sizeof(string_0_sysvq0asl))) + sizeof(string_0_sysvq0asl)))))) {
                            goto X60QLX60Qh_512;}
                          ;
                          {
                            NB8 X60QxX60Qh_511;
                            {
                              {
                                NI64 X60QxX60Qh_526;
                                {
                                  seq_0_Ixdx2fh1_alg6wab0a sX60Qh_533 = (*sX60Qh_506);
                                  {
                                    if  ((!(sX60Qh_533.data_0 == NIM_NIL))) {
                                      {
                                        NI64 X60QxX60Qh_536 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_533.data_0)));
                                        X60QxX60Qh_526 = X60QxX60Qh_536;}}
                                    else {
                                      {
                                        X60QxX60Qh_526 = IL64(0);}}
                                    ;
                                    returnLabelX60Qh_537: ;}}
                                NI64 oldCapX60Qh_527 = ((NI64)_Qlengc_sdiv64(X60QxX60Qh_526, sizeof(string_0_sysvq0asl)));
                                NI64 newCapX60Qh_528 = recalcCap_0_sysvq0asl(oldCapX60Qh_527, IL64(1));
                                NI64 memSizeX60Qh_529;
                                {
                                  {
                                    NI64 X60QconstRefTempX60Qh_540;
                                    LENGC_OVF_ = __builtin_mul_overflow(newCapX60Qh_528, sizeof(string_0_sysvq0asl), &X60QconstRefTempX60Qh_540);
                                    memSizeX60Qh_529 = X60QconstRefTempX60Qh_540;
                                    if  (LENGC_OVF_) {
                                      goto XC2QXB4QctX60Qh_542;}
                                    ;
                                    XC2QXB4QczX60Qh_541: ;
                                    if  ((!(((NI64)IL64(4611686018427387903)) < newCapX60Qh_528))) {
                                      goto XC2QXB4QceX60Qh_543;}
                                    ;
                                    XC2QXB4QctX60Qh_542: ;
                                    {
                                      memSizeX60Qh_529 = ((NI64)IL64(9223372036854775807));}
                                    XC2QXB4QceX60Qh_543: ;
                                    returnLabelX60Qh_544: ;}}
                                void* X60QxX60Qh_530 = realloc_1_sysvq0asl(((void*)((void*)(*sX60Qh_506).data_0)), memSizeX60Qh_529);
                                string_0_sysvq0asl* pX60Qh_531 = ((string_0_sysvq0asl*)X60QxX60Qh_530);
                                if  (pX60Qh_531 == NIM_NIL) {
                                  oomHandler_0_sysvq0asl(memSizeX60Qh_529);
                                  X60QxX60Qh_511 = NIM_FALSE;}
                                else {
                                  (*sX60Qh_506).data_0 = pX60Qh_531;
                                  X60QxX60Qh_511 = NIM_TRUE;}
                                ;
                                returnLabelX60Qh_532: ;}}
                            if  (X60QxX60Qh_511) {
                              goto X60QLX60Qh_512;}
                            ;}
                          seqFenceExit_0_sysvq0asl(fencedX60Qh_508);
                          nimStrDestroy(X60Qtmp_34);}
                        goto X60QLX60Qh_514;
                        X60QLX60Qh_512: ;
                        {
                          (*sX60Qh_506).data_0[LX60Qh_509] = X60Qtmp_34;
                          NI64* X60QdesugarX60Qh_513 = (&(*sX60Qh_506).len_0);
                          (*X60QdesugarX60Qh_513) = ((NI64)((*X60QdesugarX60Qh_513) + IL64(1)));
                          seqFenceExit_0_sysvq0asl(fencedX60Qh_508);}
                        X60QLX60Qh_514: ;
                        returnLabelX60Qh_515: ;}}}}
                ;
                {
                  {
                    {
                      seq_0_I0tuylb_ans73xenm sX60Qh_547 = (*(&current_0)).answers_0;
                      {
                        if  ((!(sX60Qh_547.data_0 == NIM_NIL))) {
                          {
                            NI64 iX60Qh_548 = IL64(0);
                            if  (iX60Qh_548 < sX60Qh_547.len_0) {
                              while  (NIM_TRUE) {
                                {
                                  {
                                    RefArg_0_ref3e1grm1* destX60Qh_552 = (&sX60Qh_547.data_0[iX60Qh_548]);
                                    {
                                      nimStrDestroy((*destX60Qh_552).str_0);
                                      {
                                        seq_0_Iotb7mc_alg6wab0a sX60Qh_554 = (*destX60Qh_552).ints_0;
                                        {
                                          if  ((!(sX60Qh_554.data_0 == NIM_NIL))) {
                                            {
                                              NI64 iX60Qh_555 = IL64(0);
                                              XC2QXB4QlxX60Qh_556: ;
                                              NB8 fencedX60Qh_557 = seqFenceEnter_0_I2hxadg_alg6wab0a();
                                              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_554.data_0)));
                                              seqFenceExit_0_sysvq0asl(fencedX60Qh_557);}}
                                          ;
                                          returnLabelX60Qh_558: ;}}
                                      {
                                        RefArray_0_ref3e1grm1* destX60Qh_559 = (&(*destX60Qh_552).arr_0);
                                        {
                                          eQdestroy_1_Ic8bbvt1_con0ljxz8((*destX60Qh_559).u_0);
                                          eQdestroy_1_Iez2nr5_alg6wab0a((*destX60Qh_559).i_0);
                                          eQdestroy_1_Ittbaxj1_ans73xenm((*destX60Qh_559).f_0);
                                          eQdestroy_1_Iez2nr5_alg6wab0a((*destX60Qh_559).shape_0);
                                          nimStrDestroy((*destX60Qh_559).dtype_0);
                                          returnLabelX60Qh_560: ;}}
                                      nimStrDestroy((*destX60Qh_552).kind_0);
                                      nimStrDestroy((*destX60Qh_552).name_0);
                                      returnLabelX60Qh_553: ;}}
                                  iX60Qh_548 = ((NI64)(iX60Qh_548 + IL64(1)));}
                                if (!(iX60Qh_548 < sX60Qh_547.len_0)) break;}}
                            ;
                            XC2QXB4QlxX60Qh_549: ;
                            NB8 fencedX60Qh_550;
                            {
                              {
                                fencedX60Qh_550 = NIM_FALSE;
                                returnLabelX60Qh_562: ;}}
                            dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_547.data_0)));
                            seqFenceExit_0_sysvq0asl(fencedX60Qh_550);}}
                        ;
                        returnLabelX60Qh_551: ;}}
                    {
                      RefArray_0_ref3e1grm1* destX60Qh_563 = (&(*(&current_0)).expected_0);
                      {
                        {
                          seq_0_Ijmiee61_con0ljxz8 sX60Qh_565 = (*destX60Qh_563).u_0;
                          {
                            if  ((!(sX60Qh_565.data_0 == NIM_NIL))) {
                              {
                                NI64 iX60Qh_566 = IL64(0);
                                XC2QXB4QlxX60Qh_567: ;
                                NB8 fencedX60Qh_568;
                                {
                                  {
                                    fencedX60Qh_568 = NIM_FALSE;
                                    returnLabelX60Qh_571: ;}}
                                dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_565.data_0)));
                                seqFenceExit_0_sysvq0asl(fencedX60Qh_568);}}
                            ;
                            returnLabelX60Qh_569: ;}}
                        {
                          seq_0_Iotb7mc_alg6wab0a sX60Qh_572 = (*destX60Qh_563).i_0;
                          {
                            if  ((!(sX60Qh_572.data_0 == NIM_NIL))) {
                              {
                                NI64 iX60Qh_573 = IL64(0);
                                XC2QXB4QlxX60Qh_574: ;
                                NB8 fencedX60Qh_575;
                                {
                                  {
                                    fencedX60Qh_575 = NIM_FALSE;
                                    returnLabelX60Qh_578: ;}}
                                dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_572.data_0)));
                                seqFenceExit_0_sysvq0asl(fencedX60Qh_575);}}
                            ;
                            returnLabelX60Qh_576: ;}}
                        {
                          seq_0_Izimvvd1_ans73xenm sX60Qh_579 = (*destX60Qh_563).f_0;
                          {
                            if  ((!(sX60Qh_579.data_0 == NIM_NIL))) {
                              {
                                NI64 iX60Qh_580 = IL64(0);
                                XC2QXB4QlxX60Qh_581: ;
                                NB8 fencedX60Qh_582;
                                {
                                  {
                                    fencedX60Qh_582 = NIM_FALSE;
                                    returnLabelX60Qh_585: ;}}
                                dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_579.data_0)));
                                seqFenceExit_0_sysvq0asl(fencedX60Qh_582);}}
                            ;
                            returnLabelX60Qh_583: ;}}
                        {
                          seq_0_Iotb7mc_alg6wab0a sX60Qh_586 = (*destX60Qh_563).shape_0;
                          {
                            if  ((!(sX60Qh_586.data_0 == NIM_NIL))) {
                              {
                                NI64 iX60Qh_587 = IL64(0);
                                XC2QXB4QlxX60Qh_588: ;
                                NB8 fencedX60Qh_589;
                                {
                                  {
                                    fencedX60Qh_589 = NIM_FALSE;
                                    returnLabelX60Qh_592: ;}}
                                dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_586.data_0)));
                                seqFenceExit_0_sysvq0asl(fencedX60Qh_589);}}
                            ;
                            returnLabelX60Qh_590: ;}}
                        nimStrDestroy((*destX60Qh_563).dtype_0);
                        returnLabelX60Qh_564: ;}}
                    {
                      seq_0_I0tuylb_ans73xenm sX60Qh_593 = (*(&current_0)).args_0;
                      {
                        if  ((!(sX60Qh_593.data_0 == NIM_NIL))) {
                          {
                            NI64 iX60Qh_594 = IL64(0);
                            if  (iX60Qh_594 < sX60Qh_593.len_0) {
                              while  (NIM_TRUE) {
                                {
                                  {
                                    RefArg_0_ref3e1grm1* destX60Qh_598 = (&sX60Qh_593.data_0[iX60Qh_594]);
                                    {
                                      nimStrDestroy((*destX60Qh_598).str_0);
                                      {
                                        seq_0_Iotb7mc_alg6wab0a sX60Qh_600 = (*destX60Qh_598).ints_0;
                                        {
                                          if  ((!(sX60Qh_600.data_0 == NIM_NIL))) {
                                            {
                                              NI64 iX60Qh_601 = IL64(0);
                                              XC2QXB4QlxX60Qh_602: ;
                                              NB8 fencedX60Qh_603 = seqFenceEnter_0_I2hxadg_alg6wab0a();
                                              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_600.data_0)));
                                              seqFenceExit_0_sysvq0asl(fencedX60Qh_603);}}
                                          ;
                                          returnLabelX60Qh_604: ;}}
                                      {
                                        RefArray_0_ref3e1grm1* destX60Qh_605 = (&(*destX60Qh_598).arr_0);
                                        {
                                          eQdestroy_1_Ic8bbvt1_con0ljxz8((*destX60Qh_605).u_0);
                                          eQdestroy_1_Iez2nr5_alg6wab0a((*destX60Qh_605).i_0);
                                          eQdestroy_1_Ittbaxj1_ans73xenm((*destX60Qh_605).f_0);
                                          eQdestroy_1_Iez2nr5_alg6wab0a((*destX60Qh_605).shape_0);
                                          nimStrDestroy((*destX60Qh_605).dtype_0);
                                          returnLabelX60Qh_606: ;}}
                                      nimStrDestroy((*destX60Qh_598).kind_0);
                                      nimStrDestroy((*destX60Qh_598).name_0);
                                      returnLabelX60Qh_599: ;}}
                                  iX60Qh_594 = ((NI64)(iX60Qh_594 + IL64(1)));}
                                if (!(iX60Qh_594 < sX60Qh_593.len_0)) break;}}
                            ;
                            XC2QXB4QlxX60Qh_595: ;
                            NB8 fencedX60Qh_596;
                            {
                              {
                                fencedX60Qh_596 = NIM_FALSE;
                                returnLabelX60Qh_608: ;}}
                            dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_593.data_0)));
                            seqFenceExit_0_sysvq0asl(fencedX60Qh_596);}}
                        ;
                        returnLabelX60Qh_597: ;}}
                    nimStrDestroy((*(&current_0)).label_0);
                    nimStrDestroy((*(&current_0)).function_0);
                    returnLabelX60Qh_546: ;}}
                current_0 = emptyCase_0_ref3e1grm1(result_39.function_0);
                string_0_sysvq0asl* X60Qii_59;
                {
                  {
                    if  ((!(IL64(1) < (*(&X60Qii_33)).len_0))) {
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
                        X60Qii_59 = (&(*(&(*(&X60Qii_33)))).data_0[IL64(1)]);
                        returnLabelX60Qh_616: ;}}
                    returnLabelX60Qh_612: ;}}
                string_0_sysvq0asl* X60Qlhs_35 = (&current_0.label_0);
                nimStrDestroy((*X60Qlhs_35));
                string_0_sysvq0asl X60Qxc_18 = nimStrDup((*X60Qii_59));
                (*X60Qlhs_35) = X60Qxc_18;
                open_0 = NIM_TRUE;}
              goto X60Qii_128;
              X60Qii_60: ;
              {
                NB8 X60Qii_61 = eqQ_21_sysvq0asl(X60Qii_36, (string_0_sysvq0asl){
                  .bytes_0 = 1819243523ull, .more_0 = NIM_NIL}
                );
                if  ((!X60Qii_61)) {
                  {
                    goto X60Qii_64;}}
                ;
                if  ((!X60Qii_38)) {
                  {
                    goto X60Qii_64;}}
                ;
                if  ((!open_0)) {
                  {
                    goto X60Qii_64;}}
                ;
                string_0_sysvq0asl* X60Qii_62;
                {
                  {
                    if  ((!(IL64(1) < (*(&X60Qii_33)).len_0))) {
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
                        X60Qii_62 = (&(*(&(*(&X60Qii_33)))).data_0[IL64(1)]);
                        returnLabelX60Qh_624: ;}}
                    returnLabelX60Qh_620: ;}}
                NI64 X60Qii_63 = parseDecimal_0_ref3e1grm1((*X60Qii_62), (&X60Qii_38));
                current_0.tol_0 = X60Qii_63;}
              goto X60Qii_128;
              X60Qii_64: ;
              {
                NB8 X60Qii_65 = eqQ_21_sysvq0asl(X60Qii_36, (string_0_sysvq0asl){
                  .bytes_0 = 111516399990533ull, .more_0 = NIM_NIL}
                );
                if  ((!X60Qii_65)) {
                  {
                    goto X60Qii_68;}}
                ;
                if  ((!X60Qii_38)) {
                  {
                    goto X60Qii_68;}}
                ;
                if  ((!open_0)) {
                  {
                    goto X60Qii_68;}}
                ;
                string_0_sysvq0asl* X60Qii_66;
                {
                  {
                    if  ((!(IL64(1) < (*(&X60Qii_33)).len_0))) {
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
                        X60Qii_66 = (&(*(&(*(&X60Qii_33)))).data_0[IL64(1)]);
                        returnLabelX60Qh_632: ;}}
                    returnLabelX60Qh_628: ;}}
                NI64 X60Qii_67 = parseDecimal_0_ref3e1grm1((*X60Qii_66), (&X60Qii_38));
                current_0.whole_0 = X60Qii_67;}
              goto X60Qii_128;
              X60Qii_68: ;
              {
                NB8 X60Qii_69 = eqQ_21_sysvq0asl(X60Qii_36, (string_0_sysvq0asl){
                  .bytes_0 = 30506424294011654ull, .more_0 = NIM_NIL}
                );
                if  ((!X60Qii_69)) {
                  {
                    goto X60Qii_72;}}
                ;
                if  ((!X60Qii_38)) {
                  {
                    goto X60Qii_72;}}
                ;
                if  ((!open_0)) {
                  {
                    goto X60Qii_72;}}
                ;
                string_0_sysvq0asl* X60Qii_70 = getQ_8_Io06vsh1_dra68ls39((&X60Qii_33), IL64(1));
                NI64 X60Qii_71 = parseDecimal_0_ref3e1grm1((*X60Qii_70), (&X60Qii_38));
                current_0.signal_0 = X60Qii_71;}
              goto X60Qii_128;
              X60Qii_72: ;
              {
                NB8 X60Qii_73 = eqQ_21_sysvq0asl(X60Qii_36, (string_0_sysvq0asl){
                  .bytes_0 = 7235842ull, .more_0 = NIM_NIL}
                );
                if  ((!X60Qii_73)) {
                  {
                    goto X60Qii_78;}}
                ;
                if  ((!open_0)) {
                  {
                    goto X60Qii_78;}}
                ;
                string_0_sysvq0asl X60Qii_74;
                nimStrWasMoved((&X60Qii_74));
                if  (X60Qii_38) {
                  {
                    string_0_sysvq0asl* X60Qii_75 = getQ_8_Io06vsh1_dra68ls39((&X60Qii_33), IL64(1));
                    X60Qii_74 = nimStrDup((*X60Qii_75));}}
                else {
                  {
                    X60Qii_74 = (string_0_sysvq0asl){
                      .bytes_0 = 0ull, .more_0 = NIM_NIL}
                    ;}}
                ;
                RefArg_0_ref3e1grm1 X60Qii_76 = emptyArg_0_ref3e1grm1(X60Qii_74, (string_0_sysvq0asl){
                  .bytes_0 = 133459438887173ull, .more_0 = NIM_NIL}
                );
                RefArray_0_ref3e1grm1 X60Qii_77 = parseArray_0_ref3e1grm1(X60Qii_33, IL64(2), (&X60Qii_38));
                RefArray_0_ref3e1grm1* X60Qlhs_36 = (&X60Qii_76.arr_0);
                eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&(*X60Qlhs_36)));
                (*X60Qlhs_36) = X60Qii_77;
                RefArg_0_ref3e1grm1 X60Qtmp_37 = X60Qii_76;
                eQwasmovedQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_76));
                add_0_I20up3f1_ref3e1grm1((&current_0.args_0), X60Qtmp_37);
                eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_76));
                nimStrDestroy(X60Qii_74);}
              goto X60Qii_128;
              X60Qii_78: ;
              {
                NB8 X60Qii_79 = eqQ_21_sysvq0asl(X60Qii_36, (string_0_sysvq0asl){
                  .bytes_0 = 1735549187ull, .more_0 = NIM_NIL}
                );
                if  ((!X60Qii_79)) {
                  {
                    goto X60Qii_108;}}
                ;
                if  ((!open_0)) {
                  {
                    goto X60Qii_108;}}
                ;
                {
                  NI64 X60Qii_80;
                  {
                    {
                      X60Qii_80 = X60Qii_33.len_0;
                      returnLabelX60Qh_635: ;}}
                  if  ((!(IL64(3) <= X60Qii_80))) {
                    {
                      goto X60Qii_108;}}
                  ;}
                string_0_sysvq0asl* X60Qii_81 = getQ_8_Io06vsh1X60Qbody_0_ref3e1grm1((&X60Qii_33), IL64(1));
                string_0_sysvq0asl* X60Qii_82 = getQ_8_Io06vsh1X60Qbody_0_ref3e1grm1((&X60Qii_33), IL64(2));
                RefArg_0_ref3e1grm1 X60Qii_83 = emptyArg_0_ref3e1grm1((*X60Qii_81), (*X60Qii_82));
                X60Qii_38 = NIM_TRUE;
                NB8 X60Qii_84 = eqQ_21_sysvq0asl(X60Qii_83.kind_0, (string_0_sysvq0asl){
                  .bytes_0 = 435644493316ull, .more_0 = NIM_NIL}
                );
                if  (X60Qii_84) {
                  {
                    }}
                else {
                  {
                    NI64 X60Qii_85 = len_3_Ixq6taz_alg6wab0a(X60Qii_33);
                    if  (X60Qii_85 < IL64(4)) {
                      {
                        X60Qii_38 = NIM_FALSE;}}
                    else {
                      {
                        NB8 X60Qii_86 = eqQ_21_sysvq0asl(X60Qii_83.kind_0, (string_0_sysvq0asl){
                          .bytes_0 = 1953392899ull, .more_0 = NIM_NIL}
                        );
                        if  (X60Qii_86) {
                          {
                            string_0_sysvq0asl* X60Qii_87 = getQ_8_Io06vsh1X60Qbody_0_ref3e1grm1((&X60Qii_33), IL64(3));
                            NI64 X60Qii_88 = parseDecimal_0_ref3e1grm1((*X60Qii_87), (&X60Qii_38));
                            X60Qii_83.intValue_0 = X60Qii_88;}}
                        else {
                          {
                            NB8 X60Qii_89 = eqQ_21_sysvq0asl(X60Qii_83.kind_0, (string_0_sysvq0asl){
                              .bytes_0 = 465726038532ull, .more_0 = NIM_NIL}
                            );
                            if  (X60Qii_89) {
                              {
                                string_0_sysvq0asl* X60Qii_90 = getQ_8_Io06vsh1X60Qbody_0_ref3e1grm1((&X60Qii_33), IL64(3));
                                NB8 X60Qii_91 = eqQ_21_sysvq0asl((*X60Qii_90), (string_0_sysvq0asl){
                                  .bytes_0 = 12545ull, .more_0 = NIM_NIL}
                                );
                                X60Qii_83.boolValue_0 = X60Qii_91;}}
                            else {
                              {
                                NB8 X60Qii_92 = eqQ_21_sysvq0asl(X60Qii_83.kind_0, (string_0_sysvq0asl){
                                  .bytes_0 = 127961830024709ull, .more_0 = NIM_NIL}
                                );
                                if  (X60Qii_92) {
                                  {
                                    string_0_sysvq0asl* X60Qii_93 = getQ_8_Io06vsh1X60Qbody_0_ref3e1grm1((&X60Qii_33), IL64(3));
                                    NF64 X60Qii_94 = float64FromHex_0_ref3e1grm1((*X60Qii_93), (&X60Qii_38));
                                    X60Qii_83.floatValue_0 = X60Qii_94;}}
                                else {
                                  {
                                    NB8 X60Qii_95 = eqQ_21_sysvq0asl(X60Qii_83.kind_0, (string_0_sysvq0asl){
                                      .bytes_0 = 8675459487327281927ull, .more_0 = NIM_NIL}
                                    );
                                    if  (X60Qii_95) {
                                      {
                                        string_0_sysvq0asl* X60Qii_96 = getQ_8_Io06vsh1X60Qbody_0_ref3e1grm1((&X60Qii_33), IL64(3));
                                        NF64 X60Qii_97 = float64FromHex_0_ref3e1grm1((*X60Qii_96), (&X60Qii_38));
                                        X60Qii_83.floatValue_0 = X60Qii_97;
                                        {
                                          if  ((!X60Qii_38)) {
                                            {
                                              goto X60Qii_101;}}
                                          ;
                                          {
                                            NI64 X60Qii_98 = len_3_Ixq6taz_alg6wab0a(X60Qii_33);
                                            if  ((!(X60Qii_98 == IL64(5)))) {
                                              {
                                                goto X60Qii_101;}}
                                            ;}
                                          string_0_sysvq0asl* X60Qii_99 = getQ_8_Io06vsh1X60Qbody_0_ref3e1grm1((&X60Qii_33), IL64(4));
                                          NF64 X60Qii_100 = float64FromHex_0_ref3e1grm1((*X60Qii_99), (&X60Qii_38));
                                          X60Qii_83.imagValue_0 = X60Qii_100;}
                                        goto X60Qii_102;
                                        X60Qii_101: ;
                                        {
                                          X60Qii_38 = NIM_FALSE;}
                                        X60Qii_102: ;}}
                                    else {
                                      {
                                        NB8 X60Qii_103 = eqQ_21_sysvq0asl(X60Qii_83.kind_0, (string_0_sysvq0asl){
                                          .bytes_0 = 495874631940ull, .more_0 = NIM_NIL}
                                        );
                                        if  (X60Qii_103) {
                                          {
                                            string_0_sysvq0asl* X60Qii_104 = getQ_8_Io06vsh1X60Qbody_0_ref3e1grm1((&X60Qii_33), IL64(3));
                                            seq_0_Iotb7mc_alg6wab0a X60Qii_105 = parseShape_0_ref3e1grm1((*X60Qii_104), (&X60Qii_38));
                                            seq_0_Iotb7mc_alg6wab0a* X60Qlhs_38 = (&X60Qii_83.ints_0);
                                            eQdestroy_1_Iez2nr5_alg6wab0a((*X60Qlhs_38));
                                            (*X60Qlhs_38) = X60Qii_105;}}
                                        else {
                                          {
                                            NB8 X60Qii_106 = eqQ_21_sysvq0asl(X60Qii_83.kind_0, (string_0_sysvq0asl){
                                              .bytes_0 = 1920234243ull, .more_0 = NIM_NIL}
                                            );
                                            if  (X60Qii_106) {
                                              {
                                                string_0_sysvq0asl* X60Qii_107 = getQ_8_Io06vsh1X60Qbody_0_ref3e1grm1((&X60Qii_33), IL64(3));
                                                string_0_sysvq0asl* X60Qlhs_39 = (&X60Qii_83.str_0);
                                                nimStrDestroy((*X60Qlhs_39));
                                                string_0_sysvq0asl X60Qxc_19 = nimStrDup((*X60Qii_107));
                                                (*X60Qlhs_39) = X60Qxc_19;}}
                                            else {
                                              {
                                                X60Qii_38 = NIM_FALSE;}}
                                            ;}}
                                        ;}}
                                    ;}}
                                ;}}
                            ;}}
                        ;}}
                    ;}}
                ;
                RefArg_0_ref3e1grm1 X60Qtmp_40 = X60Qii_83;
                eQwasmovedQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_83));
                add_0_I20up3f1_ref3e1grm1((&current_0.args_0), X60Qtmp_40);
                eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_83));}
              goto X60Qii_128;
              X60Qii_108: ;
              {
                NB8 X60Qii_109 = eqQ_21_sysvq0asl(X60Qii_36, (string_0_sysvq0asl){
                  .bytes_0 = 1953853187ull, .more_0 = NIM_NIL}
                );
                if  ((!X60Qii_109)) {
                  {
                    goto X60Qii_112;}}
                ;
                if  ((!open_0)) {
                  {
                    goto X60Qii_112;}}
                ;
                RefArray_0_ref3e1grm1 X60Qii_110 = parseArray_0_ref3e1grm1(X60Qii_33, IL64(1), (&X60Qii_38));
                RefArray_0_ref3e1grm1* X60Qlhs_41 = (&current_0.expected_0);
                eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&(*X60Qlhs_41)));
                (*X60Qlhs_41) = X60Qii_110;
                NI64 X60Qii_111 = len_3_Iopntv11_ans73xenm(current_0.answers_0);
                if  (IL64(0) < X60Qii_111) {
                  {
                    X60Qii_38 = NIM_FALSE;}}
                ;
                if  (X60Qii_38) {
                  {
                    RefCase_0_ref3e1grm1 X60Qxc_20 = eQdupQ_SX52efX43aseX2e0X2eref3e1grm1_0_ref3e1grm1((&current_0));
                    add_0_Iu847e4_ref3e1grm1((&result_39.cases_0), X60Qxc_20);}}
                ;
                open_0 = NIM_FALSE;}
              goto X60Qii_128;
              X60Qii_112: ;
              {
                NB8 X60Qii_113 = eqQ_21_sysvq0asl(X60Qii_36, (string_0_sysvq0asl){
                  .bytes_0 = 32199711057142022ull, .more_0 = NIM_NIL}
                );
                if  ((!X60Qii_113)) {
                  {
                    goto X60Qii_124;}}
                ;
                if  ((!open_0)) {
                  {
                    goto X60Qii_124;}}
                ;
                string_0_sysvq0asl X60Qii_114;
                nimStrWasMoved((&X60Qii_114));
                if  (X60Qii_38) {
                  {
                    string_0_sysvq0asl* X60Qii_115 = getQ_8_Io06vsh1_dra68ls39((&X60Qii_33), IL64(1));
                    X60Qii_114 = nimStrDup((*X60Qii_115));}}
                else {
                  {
                    X60Qii_114 = (string_0_sysvq0asl){
                      .bytes_0 = 0ull, .more_0 = NIM_NIL}
                    ;}}
                ;
                RefArg_0_ref3e1grm1 X60Qii_116 = emptyArg_0_ref3e1grm1(X60Qii_114, (string_0_sysvq0asl){
                  .bytes_0 = 133459438887173ull, .more_0 = NIM_NIL}
                );
                {
                  NI64 X60Qii_117 = len_3_Ixq6taz_alg6wab0a(X60Qii_33);
                  if  ((!(X60Qii_117 == IL64(4)))) {
                    {
                      goto X60Qii_121;}}
                  ;
                  {
                    string_0_sysvq0asl* X60Qii_118 = getQ_8_Io06vsh1X60Qbody_0_ref3e1grm1((&X60Qii_33), IL64(2));
                    NB8 X60Qii_119 = eqQ_21_sysvq0asl((*X60Qii_118), (string_0_sysvq0asl){
                      .bytes_0 = 1920234243ull, .more_0 = NIM_NIL}
                    );
                    if  ((!X60Qii_119)) {
                      {
                        goto X60Qii_121;}}
                    ;}
                  string_0_sysvq0asl* X60Qlhs_42 = (&X60Qii_116.kind_0);
                  nimStrDestroy((*X60Qlhs_42));
                  (*X60Qlhs_42) = (string_0_sysvq0asl){
                    .bytes_0 = 1920234243ull, .more_0 = NIM_NIL}
                  ;
                  string_0_sysvq0asl* X60Qii_120 = getQ_8_Io06vsh1X60Qbody_0_ref3e1grm1((&X60Qii_33), IL64(3));
                  string_0_sysvq0asl* X60Qlhs_43 = (&X60Qii_116.str_0);
                  nimStrDestroy((*X60Qlhs_43));
                  string_0_sysvq0asl X60Qxc_21 = nimStrDup((*X60Qii_120));
                  (*X60Qlhs_43) = X60Qxc_21;}
                goto X60Qii_123;
                X60Qii_121: ;
                {
                  RefArray_0_ref3e1grm1 X60Qii_122 = parseArray_0_ref3e1grm1(X60Qii_33, IL64(2), (&X60Qii_38));
                  RefArray_0_ref3e1grm1* X60Qlhs_44 = (&X60Qii_116.arr_0);
                  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&(*X60Qlhs_44)));
                  (*X60Qlhs_44) = X60Qii_122;}
                X60Qii_123: ;
                RefArg_0_ref3e1grm1 X60Qtmp_45 = X60Qii_116;
                eQwasmovedQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_116));
                add_0_I20up3f1_ref3e1grm1((&current_0.answers_0), X60Qtmp_45);
                eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_116));
                nimStrDestroy(X60Qii_114);}
              goto X60Qii_128;
              X60Qii_124: ;
              {
                NB8 X60Qii_125 = eqQ_21_sysvq0asl((*X60Qii_31), (string_0_sysvq0asl){
                  .bytes_0 = 1684956419ull, .more_0 = NIM_NIL}
                );
                if  ((!X60Qii_125)) {
                  {
                    goto X60Qii_127;}}
                ;
                if  ((!open_0)) {
                  {
                    goto X60Qii_127;}}
                ;
                NI64 X60Qii_126 = len_3_Iopntv11_ans73xenm(current_0.answers_0);
                X60Qii_38 = (IL64(0) < X60Qii_126);
                if  (X60Qii_38) {
                  {
                    RefCase_0_ref3e1grm1 X60Qxc_22 = eQdupQ_SX52efX43aseX2e0X2eref3e1grm1_0_ref3e1grm1((&current_0));
                    add_0_Iu847e4_ref3e1grm1((&result_39.cases_0), X60Qxc_22);}}
                ;
                open_0 = NIM_FALSE;}
              goto X60Qii_128;
              X60Qii_127: ;
              {
                X60Qii_38 = NIM_FALSE;}
              X60Qii_128: ;
              if  ((!X60Qii_38)) {
                {
                  string_0_sysvq0asl X60Qii_129 = dollarQ_6_Iubkifn_braz3ue8c(number_0);
                  NI64 X60Qii_130 = len_4_sysvq0asl(X60Qii_129);
                  NI64 X60Qii_131 = len_4_sysvq0asl(X60Qii_36);
                  string_0_sysvq0asl X60Qii_132 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qii_130 + X60Qii_131)) + IL64(25))));
                  add_2_sysvq0asl((&X60Qii_132), (string_0_sysvq0asl){
                    .bytes_0 = 35620016188421ull, .more_0 = NIM_NIL}
                  );
                  add_2_sysvq0asl((&X60Qii_132), X60Qii_129);
                  add_2_sysvq0asl((&X60Qii_132), (string_0_sysvq0asl){
                    .bytes_0 = 8390045716468801790ull, .more_0 = (&strlit_0_I6823972151325299173_ref3e1grm1)}
                  );
                  add_2_sysvq0asl((&X60Qii_132), X60Qii_36);
                  string_0_sysvq0asl X60Qtmp_46 = X60Qii_132;
                  add_0_Ig6072n_cmdqs323n1((&result_39.problems_0), X60Qtmp_46);
                  nimStrDestroy(X60Qii_129);}}
              ;
              nimStrDestroy(X60Qii_36);
              eQdestroy_1_Ivioh0a_alg6wab0a(X60Qii_33);}
            X60Qii_133: ;}
          X60Qii_29 = ((NI64)(X60Qii_29 + IL64(1)));}
        X60Qii_30 = len_6_Igv2wyu1_con0ljxz8(X60Qx_154);
        if (!(X60Qii_29 < X60Qii_30)) break;}}
    ;
    X60Qii_32: ;}
  XC2QXB4Qlx_1: ;
  if  (open_0) {
    {
      NI64 X60Qx_246 = len_4_sysvq0asl(current_0.label_0);
      string_0_sysvq0asl X60Qdc_4 = newStringOfCap_0_sysvq0asl(((NI64)(X60Qx_246 + IL64(21))));
      add_2_sysvq0asl((&X60Qdc_4), (string_0_sysvq0asl){
        .bytes_0 = 35620099547909ull, .more_0 = NIM_NIL}
      );
      add_2_sysvq0asl((&X60Qdc_4), current_0.label_0);
      add_2_sysvq0asl((&X60Qdc_4), (string_0_sysvq0asl){
        .bytes_0 = 8029390865575715070ull, .more_0 = (&strlit_0_I13810658637629029762_ref3e1grm1)}
      );
      string_0_sysvq0asl X60Qtmp_47 = X60Qdc_4;
      add_0_Ig6072n_cmdqs323n1((&result_39.problems_0), X60Qtmp_47);}}
  ;
  eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_153);
  eQdestroyQ_SX52efX43aseX2e0X2eref3e1grm1_0_ref3e1grm1((&current_0));
  eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_152);
  eQdestroy_1_Ijupmh1_con0ljxz8(X60Qx_151);
  return result_39;}
NB8 hasArg_0_ref3e1grm1(RefCase_0_ref3e1grm1* c_2, string_0_sysvq0asl name_2){
  NB8 result_42;
  NI64 X60Qx_250;
  {
    RefCase_0_ref3e1grm1* cX60Qh_646 = (&(*c_2));
    {
      X60Qx_250 = IL64(-1);
      NI64 kX60Qh_649 = IL64(0);
      NI64 X60QxX60Qh_650;
      {
        {
          X60QxX60Qh_650 = (*cX60Qh_646).args_0.len_0;
          returnLabelX60Qh_657: ;}}
      if  (kX60Qh_649 < X60QxX60Qh_650) {
        while  (NIM_TRUE) {
          {
            RefArg_0_ref3e1grm1* X60QxX60Qh_651;
            {
              {
                X60QxX60Qh_651 = (&(*(&(*cX60Qh_646).args_0)).data_0[kX60Qh_649]);
                returnLabelX60Qh_661: ;}}
            NB8 X60QxX60Qh_652 = eqQ_21_sysvq0asl((*X60QxX60Qh_651).name_0, name_2);
            if  (X60QxX60Qh_652) {
              {
                X60Qx_250 = kX60Qh_649;
                goto returnLabelX60Qh_654;}}
            ;
            kX60Qh_649 = ((NI64)(kX60Qh_649 + IL64(1)));}
          {
            {
              X60QxX60Qh_650 = (*cX60Qh_646).args_0.len_0;
              returnLabelX60Qh_664: ;}}
          if (!(kX60Qh_649 < X60QxX60Qh_650)) break;}}
      ;
      XC2QXB4QlxX60Qh_653: ;
      returnLabelX60Qh_654: ;}}
  result_42 = (IL64(0) <= X60Qx_250);
  return result_42;}
RefArg_0_ref3e1grm1 arg_0_ref3e1grm1(RefCase_0_ref3e1grm1* c_3, string_0_sysvq0asl name_3){
  RefArg_0_ref3e1grm1 result_43;
  {
    {
      nimStrWasMoved((&(*(&result_43)).name_0));
      nimStrWasMoved((&(*(&result_43)).kind_0));
      {
        RefArray_0_ref3e1grm1* destX60Qh_667 = (&(*(&result_43)).arr_0);
        {
          nimStrWasMoved((&(*destX60Qh_667).dtype_0));
          {
            seq_0_Iotb7mc_alg6wab0a* sX60Qh_669 = (&(*destX60Qh_667).shape_0);
            {
              (*sX60Qh_669).len_0 = IL64(0);
              (*sX60Qh_669).data_0 = NIM_NIL;
              returnLabelX60Qh_670: ;}}
          {
            seq_0_Izimvvd1_ans73xenm* sX60Qh_671 = (&(*destX60Qh_667).f_0);
            {
              (*sX60Qh_671).len_0 = IL64(0);
              (*sX60Qh_671).data_0 = NIM_NIL;
              returnLabelX60Qh_672: ;}}
          {
            seq_0_Iotb7mc_alg6wab0a* sX60Qh_673 = (&(*destX60Qh_667).i_0);
            {
              (*sX60Qh_673).len_0 = IL64(0);
              (*sX60Qh_673).data_0 = NIM_NIL;
              returnLabelX60Qh_674: ;}}
          {
            seq_0_Ijmiee61_con0ljxz8* sX60Qh_675 = (&(*destX60Qh_667).u_0);
            {
              (*sX60Qh_675).len_0 = IL64(0);
              (*sX60Qh_675).data_0 = NIM_NIL;
              returnLabelX60Qh_676: ;}}
          returnLabelX60Qh_668: ;}}
      {
        seq_0_Iotb7mc_alg6wab0a* sX60Qh_677 = (&(*(&result_43)).ints_0);
        {
          (*sX60Qh_677).len_0 = IL64(0);
          (*sX60Qh_677).data_0 = NIM_NIL;
          returnLabelX60Qh_678: ;}}
      nimStrWasMoved((&(*(&result_43)).str_0));
      returnLabelX60Qh_666: ;}}
  NI64 k_10;
  {
    RefCase_0_ref3e1grm1* cX60Qh_679 = (&(*c_3));
    {
      k_10 = IL64(-1);
      NI64 kX60Qh_682 = IL64(0);
      NI64 X60QxX60Qh_683;
      {
        {
          X60QxX60Qh_683 = (*cX60Qh_679).args_0.len_0;
          returnLabelX60Qh_690: ;}}
      if  (kX60Qh_682 < X60QxX60Qh_683) {
        while  (NIM_TRUE) {
          {
            RefArg_0_ref3e1grm1* X60QxX60Qh_684;
            {
              {
                X60QxX60Qh_684 = (&(*(&(*cX60Qh_679).args_0)).data_0[kX60Qh_682]);
                returnLabelX60Qh_694: ;}}
            NB8 X60QxX60Qh_685 = eqQ_21_sysvq0asl((*X60QxX60Qh_684).name_0, name_3);
            if  (X60QxX60Qh_685) {
              {
                k_10 = kX60Qh_682;
                goto returnLabelX60Qh_687;}}
            ;
            kX60Qh_682 = ((NI64)(kX60Qh_682 + IL64(1)));}
          {
            {
              X60QxX60Qh_683 = (*cX60Qh_679).args_0.len_0;
              returnLabelX60Qh_697: ;}}
          if (!(kX60Qh_682 < X60QxX60Qh_683)) break;}}
      ;
      XC2QXB4QlxX60Qh_686: ;
      returnLabelX60Qh_687: ;}}
  if  (IL64(0) <= k_10) {
    {
      RefArg_0_ref3e1grm1* X60Qx_251;
      {
        seq_0_I0tuylb_ans73xenm* sX60Qh_698 = (&(*c_3).args_0);
        {
          if  ((!(k_10 < (*sX60Qh_698).len_0))) {
            panic_0_sysvq0asl((string_0_sysvq0asl){
              .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
            );}
          ;
          if  ((!(IL64(0) <= k_10))) {
            panic_0_sysvq0asl((string_0_sysvq0asl){
              .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
            );}
          ;
          {
            {
              X60Qx_251 = (&(*(&(*sX60Qh_698))).data_0[k_10]);
              returnLabelX60Qh_705: ;}}
          returnLabelX60Qh_701: ;}}
      result_43 = eQdupQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&(*X60Qx_251)));}}
  else {
    {
      result_43 = emptyArg_0_ref3e1grm1(name_3, (string_0_sysvq0asl){
        .bytes_0 = 435644493316ull, .more_0 = NIM_NIL}
      );}}
  ;
  return result_43;}
RefArray_0_ref3e1grm1 arrayArg_0_ref3e1grm1(RefCase_0_ref3e1grm1* c_4, string_0_sysvq0asl name_4){
  RefArray_0_ref3e1grm1 result_44;
  {
    {
      nimStrWasMoved((&(*(&result_44)).dtype_0));
      {
        seq_0_Iotb7mc_alg6wab0a* sX60Qh_708 = (&(*(&result_44)).shape_0);
        {
          (*sX60Qh_708).len_0 = IL64(0);
          (*sX60Qh_708).data_0 = NIM_NIL;
          returnLabelX60Qh_709: ;}}
      {
        seq_0_Izimvvd1_ans73xenm* sX60Qh_710 = (&(*(&result_44)).f_0);
        {
          (*sX60Qh_710).len_0 = IL64(0);
          (*sX60Qh_710).data_0 = NIM_NIL;
          returnLabelX60Qh_711: ;}}
      {
        seq_0_Iotb7mc_alg6wab0a* sX60Qh_712 = (&(*(&result_44)).i_0);
        {
          (*sX60Qh_712).len_0 = IL64(0);
          (*sX60Qh_712).data_0 = NIM_NIL;
          returnLabelX60Qh_713: ;}}
      {
        seq_0_Ijmiee61_con0ljxz8* sX60Qh_714 = (&(*(&result_44)).u_0);
        {
          (*sX60Qh_714).len_0 = IL64(0);
          (*sX60Qh_714).data_0 = NIM_NIL;
          returnLabelX60Qh_715: ;}}
      returnLabelX60Qh_707: ;}}
  RefArg_0_ref3e1grm1 X60Qx_252;
  {
    RefCase_0_ref3e1grm1* cX60Qh_716 = (&(*c_4));
    {
      {
        {
          nimStrWasMoved((&(*(&X60Qx_252)).name_0));
          nimStrWasMoved((&(*(&X60Qx_252)).kind_0));
          {
            RefArray_0_ref3e1grm1* destX60Qh_724 = (&(*(&X60Qx_252)).arr_0);
            {
              nimStrWasMoved((&(*destX60Qh_724).dtype_0));
              {
                seq_0_Iotb7mc_alg6wab0a* sX60Qh_726 = (&(*destX60Qh_724).shape_0);
                {
                  (*sX60Qh_726).len_0 = IL64(0);
                  (*sX60Qh_726).data_0 = NIM_NIL;
                  returnLabelX60Qh_727: ;}}
              {
                seq_0_Izimvvd1_ans73xenm* sX60Qh_728 = (&(*destX60Qh_724).f_0);
                {
                  (*sX60Qh_728).len_0 = IL64(0);
                  (*sX60Qh_728).data_0 = NIM_NIL;
                  returnLabelX60Qh_729: ;}}
              {
                seq_0_Iotb7mc_alg6wab0a* sX60Qh_730 = (&(*destX60Qh_724).i_0);
                {
                  (*sX60Qh_730).len_0 = IL64(0);
                  (*sX60Qh_730).data_0 = NIM_NIL;
                  returnLabelX60Qh_731: ;}}
              {
                seq_0_Ijmiee61_con0ljxz8* sX60Qh_732 = (&(*destX60Qh_724).u_0);
                {
                  (*sX60Qh_732).len_0 = IL64(0);
                  (*sX60Qh_732).data_0 = NIM_NIL;
                  returnLabelX60Qh_733: ;}}
              returnLabelX60Qh_725: ;}}
          {
            seq_0_Iotb7mc_alg6wab0a* sX60Qh_734 = (&(*(&X60Qx_252)).ints_0);
            {
              (*sX60Qh_734).len_0 = IL64(0);
              (*sX60Qh_734).data_0 = NIM_NIL;
              returnLabelX60Qh_735: ;}}
          nimStrWasMoved((&(*(&X60Qx_252)).str_0));
          returnLabelX60Qh_723: ;}}
      NI64 kX60Qh_719;
      {
        RefCase_0_ref3e1grm1* cX60Qh_736 = (&(*cX60Qh_716));
        {
          kX60Qh_719 = IL64(-1);
          NI64 kX60Qh_739 = IL64(0);
          NI64 X60QxX60Qh_740;
          {
            {
              X60QxX60Qh_740 = (*cX60Qh_736).args_0.len_0;
              returnLabelX60Qh_747: ;}}
          if  (kX60Qh_739 < X60QxX60Qh_740) {
            while  (NIM_TRUE) {
              {
                RefArg_0_ref3e1grm1* X60QxX60Qh_741;
                {
                  {
                    X60QxX60Qh_741 = (&(*(&(*cX60Qh_736).args_0)).data_0[kX60Qh_739]);
                    returnLabelX60Qh_751: ;}}
                NB8 X60QxX60Qh_742 = eqQ_21_sysvq0asl((*X60QxX60Qh_741).name_0, name_4);
                if  (X60QxX60Qh_742) {
                  {
                    kX60Qh_719 = kX60Qh_739;
                    goto returnLabelX60Qh_744;}}
                ;
                kX60Qh_739 = ((NI64)(kX60Qh_739 + IL64(1)));}
              {
                {
                  X60QxX60Qh_740 = (*cX60Qh_736).args_0.len_0;
                  returnLabelX60Qh_754: ;}}
              if (!(kX60Qh_739 < X60QxX60Qh_740)) break;}}
          ;
          XC2QXB4QlxX60Qh_743: ;
          returnLabelX60Qh_744: ;}}
      if  (IL64(0) <= kX60Qh_719) {
        {
          RefArg_0_ref3e1grm1* X60QxX60Qh_720;
          {
            seq_0_I0tuylb_ans73xenm* sX60Qh_755 = (&(*cX60Qh_716).args_0);
            {
              if  ((!(kX60Qh_719 < (*sX60Qh_755).len_0))) {
                panic_0_sysvq0asl((string_0_sysvq0asl){
                  .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
                );}
              ;
              if  ((!(IL64(0) <= kX60Qh_719))) {
                panic_0_sysvq0asl((string_0_sysvq0asl){
                  .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
                );}
              ;
              {
                {
                  X60QxX60Qh_720 = (&(*(&(*sX60Qh_755))).data_0[kX60Qh_719]);
                  returnLabelX60Qh_762: ;}}
              returnLabelX60Qh_758: ;}}
          X60Qx_252 = eQdupQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&(*X60QxX60Qh_720)));}}
      else {
        {
          X60Qx_252 = emptyArg_0_ref3e1grm1(name_4, (string_0_sysvq0asl){
            .bytes_0 = 435644493316ull, .more_0 = NIM_NIL}
          );}}
      ;
      returnLabelX60Qh_721: ;}}
  result_44 = X60Qx_252.arr_0;
  {
    RefArray_0_ref3e1grm1* destX60Qh_763 = (&X60Qx_252.arr_0);
    {
      nimStrWasMoved((&(*destX60Qh_763).dtype_0));
      {
        seq_0_Iotb7mc_alg6wab0a* sX60Qh_765 = (&(*destX60Qh_763).shape_0);
        {
          (*sX60Qh_765).len_0 = IL64(0);
          (*sX60Qh_765).data_0 = NIM_NIL;
          returnLabelX60Qh_766: ;}}
      {
        seq_0_Izimvvd1_ans73xenm* sX60Qh_767 = (&(*destX60Qh_763).f_0);
        {
          (*sX60Qh_767).len_0 = IL64(0);
          (*sX60Qh_767).data_0 = NIM_NIL;
          returnLabelX60Qh_768: ;}}
      {
        seq_0_Iotb7mc_alg6wab0a* sX60Qh_769 = (&(*destX60Qh_763).i_0);
        {
          (*sX60Qh_769).len_0 = IL64(0);
          (*sX60Qh_769).data_0 = NIM_NIL;
          returnLabelX60Qh_770: ;}}
      {
        seq_0_Ijmiee61_con0ljxz8* sX60Qh_771 = (&(*destX60Qh_763).u_0);
        {
          (*sX60Qh_771).len_0 = IL64(0);
          (*sX60Qh_771).data_0 = NIM_NIL;
          returnLabelX60Qh_772: ;}}
      returnLabelX60Qh_764: ;}}
  {
    {
      nimStrDestroy((*(&X60Qx_252)).str_0);
      {
        seq_0_Iotb7mc_alg6wab0a sX60Qh_775 = (*(&X60Qx_252)).ints_0;
        {
          if  ((!(sX60Qh_775.data_0 == NIM_NIL))) {
            {
              NI64 iX60Qh_776 = IL64(0);
              XC2QXB4QlxX60Qh_777: ;
              NB8 fencedX60Qh_778;
              {
                {
                  fencedX60Qh_778 = NIM_FALSE;
                  returnLabelX60Qh_781: ;}}
              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_775.data_0)));
              seqFenceExit_0_sysvq0asl(fencedX60Qh_778);}}
          ;
          returnLabelX60Qh_779: ;}}
      {
        RefArray_0_ref3e1grm1* destX60Qh_782 = (&(*(&X60Qx_252)).arr_0);
        {
          {
            seq_0_Ijmiee61_con0ljxz8 sX60Qh_784 = (*destX60Qh_782).u_0;
            {
              if  ((!(sX60Qh_784.data_0 == NIM_NIL))) {
                {
                  NI64 iX60Qh_785 = IL64(0);
                  XC2QXB4QlxX60Qh_786: ;
                  NB8 fencedX60Qh_787;
                  {
                    {
                      fencedX60Qh_787 = NIM_FALSE;
                      returnLabelX60Qh_790: ;}}
                  dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_784.data_0)));
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_787);}}
              ;
              returnLabelX60Qh_788: ;}}
          {
            seq_0_Iotb7mc_alg6wab0a sX60Qh_791 = (*destX60Qh_782).i_0;
            {
              if  ((!(sX60Qh_791.data_0 == NIM_NIL))) {
                {
                  NI64 iX60Qh_792 = IL64(0);
                  XC2QXB4QlxX60Qh_793: ;
                  NB8 fencedX60Qh_794;
                  {
                    {
                      fencedX60Qh_794 = NIM_FALSE;
                      returnLabelX60Qh_797: ;}}
                  dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_791.data_0)));
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_794);}}
              ;
              returnLabelX60Qh_795: ;}}
          {
            seq_0_Izimvvd1_ans73xenm sX60Qh_798 = (*destX60Qh_782).f_0;
            {
              if  ((!(sX60Qh_798.data_0 == NIM_NIL))) {
                {
                  NI64 iX60Qh_799 = IL64(0);
                  XC2QXB4QlxX60Qh_800: ;
                  NB8 fencedX60Qh_801;
                  {
                    {
                      fencedX60Qh_801 = NIM_FALSE;
                      returnLabelX60Qh_804: ;}}
                  dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_798.data_0)));
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_801);}}
              ;
              returnLabelX60Qh_802: ;}}
          eQdestroy_1_Iez2nr5_alg6wab0a((*destX60Qh_782).shape_0);
          nimStrDestroy((*destX60Qh_782).dtype_0);
          returnLabelX60Qh_783: ;}}
      nimStrDestroy((*(&X60Qx_252)).kind_0);
      nimStrDestroy((*(&X60Qx_252)).name_0);
      returnLabelX60Qh_774: ;}}
  return result_44;}
RefArray_0_ref3e1grm1 answer_0_ref3e1grm1(RefCase_0_ref3e1grm1* c_5, string_0_sysvq0asl name_5){
  RefArray_0_ref3e1grm1 result_45;
  {
    {
      nimStrWasMoved((&(*(&result_45)).dtype_0));
      {
        seq_0_Iotb7mc_alg6wab0a* sX60Qh_807 = (&(*(&result_45)).shape_0);
        {
          (*sX60Qh_807).len_0 = IL64(0);
          (*sX60Qh_807).data_0 = NIM_NIL;
          returnLabelX60Qh_808: ;}}
      {
        seq_0_Izimvvd1_ans73xenm* sX60Qh_809 = (&(*(&result_45)).f_0);
        {
          (*sX60Qh_809).len_0 = IL64(0);
          (*sX60Qh_809).data_0 = NIM_NIL;
          returnLabelX60Qh_810: ;}}
      {
        seq_0_Iotb7mc_alg6wab0a* sX60Qh_811 = (&(*(&result_45)).i_0);
        {
          (*sX60Qh_811).len_0 = IL64(0);
          (*sX60Qh_811).data_0 = NIM_NIL;
          returnLabelX60Qh_812: ;}}
      {
        seq_0_Ijmiee61_con0ljxz8* sX60Qh_813 = (&(*(&result_45)).u_0);
        {
          (*sX60Qh_813).len_0 = IL64(0);
          (*sX60Qh_813).data_0 = NIM_NIL;
          returnLabelX60Qh_814: ;}}
      returnLabelX60Qh_806: ;}}
  seq_0_Iotb7mc_alg6wab0a X60Qx_253;
  {
    {
      X60Qx_253 = (seq_0_Iotb7mc_alg6wab0a){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_820: ;}}
  seq_0_Izimvvd1_ans73xenm X60Qx_254;
  {
    {
      X60Qx_254 = (seq_0_Izimvvd1_ans73xenm){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_833: ;}}
  seq_0_Iotb7mc_alg6wab0a X60Qx_255;
  {
    {
      X60Qx_255 = (seq_0_Iotb7mc_alg6wab0a){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_846: ;}}
  seq_0_Ijmiee61_con0ljxz8 X60Qx_256;
  {
    {
      X60Qx_256 = (seq_0_Ijmiee61_con0ljxz8){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_859: ;}}
  seq_0_Iotb7mc_alg6wab0a X60Qtmp_48 = X60Qx_253;
  seq_0_Izimvvd1_ans73xenm X60Qtmp_49 = X60Qx_254;
  seq_0_Iotb7mc_alg6wab0a X60Qtmp_50 = X60Qx_255;
  seq_0_Ijmiee61_con0ljxz8 X60Qtmp_51 = X60Qx_256;
  result_45 = (RefArray_0_ref3e1grm1){
    .dtype_0 = (string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    , .shape_0 = X60Qtmp_48, .f_0 = X60Qtmp_49, .i_0 = X60Qtmp_50, .u_0 = X60Qtmp_51}
  ;
  openArray_0_I3bzrjr1_ans73xenm X60Qx_257;
  {
    seq_0_I0tuylb_ans73xenm* sX60Qh_867 = (&(*c_5).answers_0);
    {
      RefArg_0_ref3e1grm1* X60QxX60Qh_869;
      {
        {
          X60QxX60Qh_869 = (*sX60Qh_867).data_0;
          returnLabelX60Qh_873: ;}}
      X60Qx_257 = (openArray_0_I3bzrjr1_ans73xenm){
        .a_0 = X60QxX60Qh_869, .len_0 = (*sX60Qh_867).len_0}
      ;
      returnLabelX60Qh_870: ;}}
  {
    NI64 X60Qii_134 = IL64(0);
    NI64 X60Qii_135;
    {
      {
        X60Qii_135 = X60Qx_257.len_0;
        returnLabelX60Qh_876: ;}}
    if  (X60Qii_134 < X60Qii_135) {
      while  (NIM_TRUE) {
        {
          RefArg_0_ref3e1grm1* X60Qii_136;
          {
            {
              X60Qii_136 = (&X60Qx_257.a_0[X60Qii_134]);
              returnLabelX60Qh_880: ;}}
          {
            NB8 X60Qii_138 = eqQ_21_sysvq0asl((*X60Qii_136).name_0, name_5);
            if  (X60Qii_138) {
              {
                {
                  {
                    {
                      seq_0_Ijmiee61_con0ljxz8 sX60Qh_883 = (*(&result_45)).u_0;
                      {
                        if  ((!(sX60Qh_883.data_0 == NIM_NIL))) {
                          {
                            NI64 iX60Qh_884 = IL64(0);
                            XC2QXB4QlxX60Qh_885: ;
                            NB8 fencedX60Qh_886;
                            {
                              {
                                fencedX60Qh_886 = NIM_FALSE;
                                returnLabelX60Qh_889: ;}}
                            dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_883.data_0)));
                            seqFenceExit_0_sysvq0asl(fencedX60Qh_886);}}
                        ;
                        returnLabelX60Qh_887: ;}}
                    {
                      seq_0_Iotb7mc_alg6wab0a sX60Qh_890 = (*(&result_45)).i_0;
                      {
                        if  ((!(sX60Qh_890.data_0 == NIM_NIL))) {
                          {
                            NI64 iX60Qh_891 = IL64(0);
                            XC2QXB4QlxX60Qh_892: ;
                            NB8 fencedX60Qh_893;
                            {
                              {
                                fencedX60Qh_893 = NIM_FALSE;
                                returnLabelX60Qh_896: ;}}
                            dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_890.data_0)));
                            seqFenceExit_0_sysvq0asl(fencedX60Qh_893);}}
                        ;
                        returnLabelX60Qh_894: ;}}
                    eQdestroy_1_Ittbaxj1_ans73xenm((*(&result_45)).f_0);
                    eQdestroy_1_Iez2nr5_alg6wab0a((*(&result_45)).shape_0);
                    nimStrDestroy((*(&result_45)).dtype_0);
                    returnLabelX60Qh_882: ;}}
                result_45 = eQdupQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&(*X60Qii_136).arr_0));}}
            ;}
          X60Qii_134 = ((NI64)(X60Qii_134 + IL64(1)));}
        {
          {
            X60Qii_135 = X60Qx_257.len_0;
            returnLabelX60Qh_899: ;}}
        if (!(X60Qii_134 < X60Qii_135)) break;}}
    ;
    X60Qii_137: ;}
  XC2QXB4Qlx_1: ;
  return result_45;}
string_0_sysvq0asl answerText_0_ref3e1grm1(RefCase_0_ref3e1grm1* c_6, string_0_sysvq0asl name_6){
  string_0_sysvq0asl result_47;
  nimStrWasMoved((&result_47));
  result_47 = (string_0_sysvq0asl){
    .bytes_0 = 0ull, .more_0 = NIM_NIL}
  ;
  openArray_0_I3bzrjr1_ans73xenm X60Qx_259;
  {
    seq_0_I0tuylb_ans73xenm* sX60Qh_900 = (&(*c_6).answers_0);
    {
      RefArg_0_ref3e1grm1* X60QxX60Qh_902;
      {
        {
          X60QxX60Qh_902 = (*sX60Qh_900).data_0;
          returnLabelX60Qh_906: ;}}
      X60Qx_259 = (openArray_0_I3bzrjr1_ans73xenm){
        .a_0 = X60QxX60Qh_902, .len_0 = (*sX60Qh_900).len_0}
      ;
      returnLabelX60Qh_903: ;}}
  {
    NI64 X60Qii_139 = IL64(0);
    NI64 X60Qii_140;
    {
      {
        X60Qii_140 = X60Qx_259.len_0;
        returnLabelX60Qh_909: ;}}
    if  (X60Qii_139 < X60Qii_140) {
      while  (NIM_TRUE) {
        {
          RefArg_0_ref3e1grm1* X60Qii_141;
          {
            {
              X60Qii_141 = (&X60Qx_259.a_0[X60Qii_139]);
              returnLabelX60Qh_913: ;}}
          {
            NB8 X60Qii_143 = eqQ_21_sysvq0asl((*X60Qii_141).name_0, name_6);
            if  (X60Qii_143) {
              {
                nimStrDestroy(result_47);
                result_47 = nimStrDup((*X60Qii_141).str_0);}}
            ;}
          X60Qii_139 = ((NI64)(X60Qii_139 + IL64(1)));}
        {
          {
            X60Qii_140 = X60Qx_259.len_0;
            returnLabelX60Qh_916: ;}}
        if (!(X60Qii_139 < X60Qii_140)) break;}}
    ;
    X60Qii_142: ;}
  XC2QXB4Qlx_1: ;
  return result_47;}
string_0_sysvq0asl shapeText_0_ref3e1grm1(seq_0_Iotb7mc_alg6wab0a shape_5){
  string_0_sysvq0asl result_48;
  nimStrWasMoved((&result_48));
  result_48 = (string_0_sysvq0asl){
    .bytes_0 = 10241ull, .more_0 = NIM_NIL}
  ;
  NI64 k_11 = IL64(0);
  NI64 X60Qx_261 = len_3_I12oavy1_alg6wab0a(shape_5);
  if  (k_11 < X60Qx_261) {
    while  (NIM_TRUE) {
      {
        if  (IL64(0) < k_11) {
          {
            add_2_sysvq0asl((&result_48), (string_0_sysvq0asl){
              .bytes_0 = 2108418ull, .more_0 = NIM_NIL}
            );}}
        ;
        NI64* X60Qx_262 = getQ_8_Ii9b88kX60Qbody_0_ref3e1grm1((&shape_5), k_11);
        string_0_sysvq0asl X60Qx_263 = dollarQ_6_Iubkifn_braz3ue8c((*X60Qx_262));
        add_2_sysvq0asl((&result_48), X60Qx_263);
        k_11 = ((NI64)(k_11 + IL64(1)));
        nimStrDestroy(X60Qx_263);}
      X60Qx_261 = len_3_I12oavy1_alg6wab0a(shape_5);
      if (!(k_11 < X60Qx_261)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  add_2_sysvq0asl((&result_48), (string_0_sysvq0asl){
    .bytes_0 = 10497ull, .more_0 = NIM_NIL}
  );
  return result_48;}
string_0_sysvq0asl ulpText_0_ref3e1grm1(NF64 d_0){
  string_0_sysvq0asl result_50;
  nimStrWasMoved((&result_50));
  if  (1e+300 <= d_0) {
    {
      result_50 = (string_0_sysvq0asl){
        .bytes_0 = 7021218611056436990ull, .more_0 = (&strlit_0_I3156720116348711656_ref3e1grm1)}
      ;}}
  else {
    {
      string_0_sysvq0asl X60Qx_264;
      {
        NI64 xX60Qh_917 = ((NI64)d_0);
        {
          nimStrWasMoved((&X60Qx_264));
          X60Qx_264 = (string_0_sysvq0asl){
            .bytes_0 = 0ull, .more_0 = NIM_NIL}
          ;
          addInt_0_sysvq0asl((&X60Qx_264), xX60Qh_917);
          returnLabelX60Qh_919: ;}}
      result_50 = ampQ_3_sysvq0asl(X60Qx_264, (string_0_sysvq0asl){
        .bytes_0 = 8097789272216903934ull, .more_0 = (&strlit_0_I11917898208355288932_ref3e1grm1)}
      );
      nimStrDestroy(X60Qx_264);}}
  ;
  return result_50;}
NB8 nearAsNumbers_0_ref3e1grm1(NF64 gotRe_0, NF64 gotIm_0, NF64 wantRe_0, NF64 wantIm_0, NB8 single_3, NI64 epsilons_0){
  NB8 result_51;
  {
    NB8 X60Qx_267 = isNaN_0_ref3e1grm1(wantRe_0);
    if  (X60Qx_267) {
      {
        goto X60QL_266;}}
    ;
    {
      NB8 X60Qx_268 = isNaN_0_ref3e1grm1(wantIm_0);
      if  (X60Qx_268) {
        {
          goto X60QL_266;}}
      ;}
    if  ((!(((NF64)(wantRe_0 - wantRe_0)) == 0.0))) {
      {
        goto X60QL_266;}}
    ;
    if  (((NF64)(wantIm_0 - wantIm_0)) == 0.0) {
      {
        goto X60QL_265;}}
    ;
    X60QL_266: ;
    NB8 X60Qx_269;
    NB8 X60Qx_270 = sameBits_0_ref3e1grm1(gotRe_0, wantRe_0);
    if  (X60Qx_270) {
      {
        X60Qx_269 = NIM_TRUE;}}
    else {
      {
        NF64 X60Qx_271 = ulpDistance_0_ref3e1grm1(gotRe_0, wantRe_0, single_3);
        X60Qx_269 = (X60Qx_271 <= ((NF64)epsilons_0));}}
    ;
    NB8 re_0 = X60Qx_269;
    NB8 X60Qx_272;
    NB8 X60Qx_273 = sameBits_0_ref3e1grm1(gotIm_0, wantIm_0);
    if  (X60Qx_273) {
      {
        X60Qx_272 = NIM_TRUE;}}
    else {
      {
        NF64 X60Qx_274 = ulpDistance_0_ref3e1grm1(gotIm_0, wantIm_0, single_3);
        X60Qx_272 = (X60Qx_274 <= ((NF64)epsilons_0));}}
    ;
    NB8 im_0 = X60Qx_272;
    NB8 X60Qx_275;
    if  (re_0) {
      {
        X60Qx_275 = im_0;}}
    else {
      {
        X60Qx_275 = NIM_FALSE;}}
    ;
    return X60Qx_275;}
  X60QL_265: ;
  NF64 X60Qx_276;
  if  (wantRe_0 < 0.0) {
    {
      X60Qx_276 = ((NF64)- wantRe_0);}}
  else {
    {
      X60Qx_276 = wantRe_0;}}
  ;
  NF64 re_1 = X60Qx_276;
  NF64 X60Qx_277;
  if  (wantIm_0 < 0.0) {
    {
      X60Qx_277 = ((NF64)- wantIm_0);}}
  else {
    {
      X60Qx_277 = wantIm_0;}}
  ;
  NF64 im_1 = X60Qx_277;
  NF64 X60Qx_278;
  if  (im_1 < re_1) {
    {
      X60Qx_278 = re_1;}}
  else {
    {
      X60Qx_278 = im_1;}}
  ;
  NF64 size_6 = X60Qx_278;
  if  (size_6 == 0.0) {
    {
      NB8 X60Qx_279;
      NB8 X60Qx_280 = sameBits_0_ref3e1grm1(gotRe_0, wantRe_0);
      if  (X60Qx_280) {
        {
          NB8 X60Qx_281 = sameBits_0_ref3e1grm1(gotIm_0, wantIm_0);
          X60Qx_279 = X60Qx_281;}}
      else {
        {
          X60Qx_279 = NIM_FALSE;}}
      ;
      return X60Qx_279;}}
  ;
  {
    if  ((!(wantRe_0 == 0.0))) {
      {
        goto X60QL_284;}}
    ;
    if  ((!(gotRe_0 == 0.0))) {
      {
        goto X60QL_284;}}
    ;
    {
      NB8 X60Qx_285 = sameBits_0_ref3e1grm1(gotRe_0, wantRe_0);
      if  ((!X60Qx_285)) {
        {
          goto X60QL_283;}}
      ;}
    X60QL_284: ;
    if  ((!(wantIm_0 == 0.0))) {
      {
        goto X60QL_282;}}
    ;
    if  ((!(gotIm_0 == 0.0))) {
      {
        goto X60QL_282;}}
    ;
    {
      NB8 X60Qx_286 = sameBits_0_ref3e1grm1(gotIm_0, wantIm_0);
      if  (X60Qx_286) {
        {
          goto X60QL_282;}}
      ;}
    X60QL_283: ;
    return NIM_FALSE;}
  X60QL_282: ;
  NF64 x_6 = ((NF64)(((NF64)(gotRe_0 / size_6)) - ((NF64)(wantRe_0 / size_6))));
  NF64 y_0 = ((NF64)(((NF64)(gotIm_0 / size_6)) - ((NF64)(wantIm_0 / size_6))));
  NI64 X60Qx_287;
  if  (single_3) {
    {
      X60Qx_287 = IL64(-23);}}
  else {
    {
      X60Qx_287 = IL64(-52);}}
  ;
  NF64 X60Qx_288 = scale2_0_ref3e1grm1(1.0, X60Qx_287);
  NF64 allowed_1 = ((NF64)(((NF64)epsilons_0) * X60Qx_288));
  NF64 modulus_0 = ((NF64)(((NF64)(((NF64)(re_1 / size_6)) * ((NF64)(re_1 / size_6)))) + ((NF64)(((NF64)(im_1 / size_6)) * ((NF64)(im_1 / size_6))))));
  result_51 = (((NF64)(((NF64)(x_6 * x_6)) + ((NF64)(y_0 * y_0)))) <= ((NF64)(((NF64)(allowed_1 * allowed_1)) * modulus_0)));
  return result_51;}
NF64 largest_0_ref3e1grm1(RefArray_0_ref3e1grm1* a_3){
  NF64 result_52;
  result_52 = 0.0;
  NI64 X60Qx_289;
  NB8 X60Qx_290 = isComplexDtype_0_ref3e1grm1((*a_3).dtype_0);
  if  (X60Qx_290) {
    {
      X60Qx_289 = IL64(2);}}
  else {
    {
      X60Qx_289 = IL64(1);}}
  ;
  NI64 step_0 = X60Qx_289;
  NI64 k_12 = IL64(0);
  NI64 X60Qx_291 = len_3_I9o6asf_ans73xenm((*a_3).f_0);
  if  (((NI64)(k_12 + step_0)) <= X60Qx_291) {
    while  (NIM_TRUE) {
      {
        NF64* X60Qx_292 = getQ_8_Icpmxdm_ans73xenm((&(*a_3).f_0), k_12);
        NF64 re_2 = (*X60Qx_292);
        NF64 X60Qx_293;
        if  (step_0 == IL64(2)) {
          {
            NF64* X60Qx_294 = getQ_8_Icpmxdm_ans73xenm((&(*a_3).f_0), ((NI64)(k_12 + IL64(1))));
            X60Qx_293 = (*X60Qx_294);}}
        else {
          {
            X60Qx_293 = 0.0;}}
        ;
        NF64 im_2 = X60Qx_293;
        NF64 size_7 = __builtin_sqrt(((NF64)(((NF64)(re_2 * re_2)) + ((NF64)(im_2 * im_2)))));
        if  ((!(((NF64)(size_7 - size_7)) == 0.0))) {
          goto XC2QXB4Qce_4;}
        ;
        XC2QXB4Qcz_5: ;
        if  ((!(result_52 < size_7))) {
          goto XC2QXB4Qce_4;}
        ;
        XC2QXB4Qct_3: ;
        {
          result_52 = size_7;}
        XC2QXB4Qce_4: ;
        k_12 = ((NI64)(k_12 + step_0));}
      X60Qx_291 = len_3_I9o6asf_ans73xenm((*a_3).f_0);
      if (!(((NI64)(k_12 + step_0)) <= X60Qx_291)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  return result_52;}
NB8 nearInSignal_0_ref3e1grm1(RefArray_0_ref3e1grm1* got_0, RefArray_0_ref3e1grm1* want_0, NI64 k_1, NF64 allowed_0){
  NB8 result_54;
  NI64 X60Qx_295;
  NB8 X60Qx_296 = isComplexDtype_0_ref3e1grm1((*want_0).dtype_0);
  if  (X60Qx_296) {
    {
      X60Qx_295 = ((NI64)(k_1 - ((NI64)(k_1 % IL64(2)))));}}
  else {
    {
      X60Qx_295 = k_1;}}
  ;
  NI64 first_3 = X60Qx_295;
  NF64 far_0 = 0.0;
  NI64 at_0 = first_3;
  while  (NIM_TRUE) {
    NI64 X60Qx_299 = len_3_I9o6asf_ans73xenm((*want_0).f_0);
    if  ((!(at_0 < X60Qx_299))) {
      {
        goto X60QL_298;}}
    ;
    if  (at_0 == first_3) {
      {
        goto X60QL_297;}}
    ;
    if  ((!(at_0 == ((NI64)(first_3 + IL64(1)))))) {
      {
        goto X60QL_300;}}
    ;
    {
      NB8 X60Qx_301 = isComplexDtype_0_ref3e1grm1((*want_0).dtype_0);
      if  (X60Qx_301) {
        {
          goto X60QL_297;}}
      ;}
    X60QL_300: ;
    X60QL_298: ;
    goto XC2QXB4Qlx_1;
    X60QL_297: ;
    NF64* X60Qx_302 = getQ_8_Icpmxdm_ans73xenm((&(*want_0).f_0), at_0);
    NF64* X60Qx_303 = getQ_8_Icpmxdm_ans73xenm((&(*want_0).f_0), at_0);
    if  ((!(((NF64)((*X60Qx_302) - (*X60Qx_303))) == 0.0))) {
      {
        NF64* X60Qx_304 = getQ_8_Icpmxdm_ans73xenm((&(*got_0).f_0), k_1);
        NF64* X60Qx_305 = getQ_8_Icpmxdm_ans73xenm((&(*want_0).f_0), k_1);
        NB8 X60Qx_306 = sameBits_0_ref3e1grm1((*X60Qx_304), (*X60Qx_305));
        return X60Qx_306;}}
    ;
    NF64* X60Qx_307 = getQ_8_Icpmxdm_ans73xenm((&(*got_0).f_0), at_0);
    NF64* X60Qx_308 = getQ_8_Icpmxdm_ans73xenm((&(*want_0).f_0), at_0);
    NF64 d_3 = ((NF64)((*X60Qx_307) - (*X60Qx_308)));
    far_0 = ((NF64)(far_0 + ((NF64)(d_3 * d_3))));
    at_0 = ((NI64)(at_0 + IL64(1)));}
  XC2QXB4Qlx_1: ;
  result_54 = (far_0 <= ((NF64)(allowed_0 * allowed_0)));
  return result_54;}
Verdict_0_ref3e1grm1 compare_0_ref3e1grm1(RefCase_0_ref3e1grm1* c_7, RefArray_0_ref3e1grm1* got_1){
  NB8 LENGC_OVF_ = NIM_FALSE;
  Verdict_0_ref3e1grm1 result_55;
  {
    {
      {
        seq_0_Ixdx2fh1_alg6wab0a* sX60Qh_922 = (&(*(&result_55)).messages_0);
        {
          (*sX60Qh_922).len_0 = IL64(0);
          (*sX60Qh_922).data_0 = NIM_NIL;
          returnLabelX60Qh_923: ;}}
      returnLabelX60Qh_921: ;}}
  seq_0_Ixdx2fh1_alg6wab0a X60Qx_309;
  {
    {
      X60Qx_309 = (seq_0_Ixdx2fh1_alg6wab0a){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_929: ;}}
  seq_0_Ixdx2fh1_alg6wab0a X60Qtmp_52 = X60Qx_309;
  {
    {
      (*(&X60Qx_309)).len_0 = IL64(0);
      (*(&X60Qx_309)).data_0 = NIM_NIL;
      returnLabelX60Qh_938: ;}}
  result_55 = (Verdict_0_ref3e1grm1){
    .ok_0 = NIM_TRUE, .elements_0 = IL64(0), .differing_0 = IL64(0), .notSameBits_0 = IL64(0), .maxUlp_0 = 0.0, .messages_0 = X60Qtmp_52}
  ;
  RefArray_0_ref3e1grm1 want_2;
  {
    RefArray_0_ref3e1grm1* srcX60Qh_939 = (&(*c_7).expected_0);
    {
      string_0_sysvq0asl X60QxX60Qh_941 = nimStrDup((*srcX60Qh_939).dtype_0);
      want_2.dtype_0 = X60QxX60Qh_941;
      seq_0_Iotb7mc_alg6wab0a X60QxX60Qh_942;
      {
        seq_0_Iotb7mc_alg6wab0a aX60Qh_947 = (*srcX60Qh_939).shape_0;
        {
          NI64 X60QxX60Qh_949;
          {
            {
              X60QxX60Qh_949 = aX60Qh_947.len_0;
              returnLabelX60Qh_955: ;}}
          {
            {
              if  (X60QxX60Qh_949 == IL64(0)) {
                X60QxX60Qh_942 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = X60QxX60Qh_949, .data_0 = NIM_NIL}
                ;}
              else {
                NI64 memSizeX60Qh_958;
                {
                  {
                    NI64 X60QconstRefTempX60Qh_964;
                    LENGC_OVF_ = __builtin_mul_overflow(X60QxX60Qh_949, sizeof(NI64), &X60QconstRefTempX60Qh_964);
                    memSizeX60Qh_958 = X60QconstRefTempX60Qh_964;
                    if  (LENGC_OVF_) {
                      goto XC2QXB4QctX60Qh_966;}
                    ;
                    XC2QXB4QczX60Qh_965: ;
                    if  ((!(((NI64)IL64(4611686018427387903)) < X60QxX60Qh_949))) {
                      goto XC2QXB4QceX60Qh_967;}
                    ;
                    XC2QXB4QctX60Qh_966: ;
                    {
                      memSizeX60Qh_958 = ((NI64)IL64(9223372036854775807));}
                    XC2QXB4QceX60Qh_967: ;
                    returnLabelX60Qh_968: ;}}
                void* X60QxX60Qh_959 = alloc_1_sysvq0asl(memSizeX60Qh_958);
                X60QxX60Qh_942 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = X60QxX60Qh_949, .data_0 = ((NI64*)X60QxX60Qh_959)}
                ;
                if  ((!(X60QxX60Qh_942.data_0 == NIM_NIL))) {
                  string_0_sysvq0asl X60QxX60Qh_960 = (string_0_sysvq0asl){
                    .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
                  ;}
                else {
                  X60QxX60Qh_942.len_0 = IL64(0);
                  oomHandler_0_sysvq0asl(memSizeX60Qh_958);}
                ;}
              ;
              returnLabelX60Qh_961: ;}}
          NI64 iX60Qh_950 = IL64(0);
          if  (iX60Qh_950 < X60QxX60Qh_942.len_0) {
            while  (NIM_TRUE) {
              X60QxX60Qh_942.data_0[iX60Qh_950] = aX60Qh_947.data_0[iX60Qh_950];
              iX60Qh_950 = ((NI64)(iX60Qh_950 + IL64(1)));
              if (!(iX60Qh_950 < X60QxX60Qh_942.len_0)) break;}}
          ;
          XC2QXB4QlxX60Qh_951: ;
          returnLabelX60Qh_952: ;}}
      want_2.shape_0 = X60QxX60Qh_942;
      seq_0_Izimvvd1_ans73xenm X60QxX60Qh_943;
      {
        seq_0_Izimvvd1_ans73xenm aX60Qh_969 = (*srcX60Qh_939).f_0;
        {
          NI64 X60QxX60Qh_971;
          {
            {
              X60QxX60Qh_971 = aX60Qh_969.len_0;
              returnLabelX60Qh_977: ;}}
          {
            {
              if  (X60QxX60Qh_971 == IL64(0)) {
                X60QxX60Qh_943 = (seq_0_Izimvvd1_ans73xenm){
                  .len_0 = X60QxX60Qh_971, .data_0 = NIM_NIL}
                ;}
              else {
                NI64 memSizeX60Qh_980;
                {
                  {
                    NI64 X60QconstRefTempX60Qh_986;
                    LENGC_OVF_ = __builtin_mul_overflow(X60QxX60Qh_971, sizeof(NF64), &X60QconstRefTempX60Qh_986);
                    memSizeX60Qh_980 = X60QconstRefTempX60Qh_986;
                    if  (LENGC_OVF_) {
                      goto XC2QXB4QctX60Qh_988;}
                    ;
                    XC2QXB4QczX60Qh_987: ;
                    if  ((!(((NI64)IL64(4611686018427387903)) < X60QxX60Qh_971))) {
                      goto XC2QXB4QceX60Qh_989;}
                    ;
                    XC2QXB4QctX60Qh_988: ;
                    {
                      memSizeX60Qh_980 = ((NI64)IL64(9223372036854775807));}
                    XC2QXB4QceX60Qh_989: ;
                    returnLabelX60Qh_990: ;}}
                void* X60QxX60Qh_981 = alloc_1_sysvq0asl(memSizeX60Qh_980);
                X60QxX60Qh_943 = (seq_0_Izimvvd1_ans73xenm){
                  .len_0 = X60QxX60Qh_971, .data_0 = ((NF64*)X60QxX60Qh_981)}
                ;
                if  ((!(X60QxX60Qh_943.data_0 == NIM_NIL))) {
                  string_0_sysvq0asl X60QxX60Qh_982 = (string_0_sysvq0asl){
                    .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
                  ;}
                else {
                  X60QxX60Qh_943.len_0 = IL64(0);
                  oomHandler_0_sysvq0asl(memSizeX60Qh_980);}
                ;}
              ;
              returnLabelX60Qh_983: ;}}
          NI64 iX60Qh_972 = IL64(0);
          if  (iX60Qh_972 < X60QxX60Qh_943.len_0) {
            while  (NIM_TRUE) {
              X60QxX60Qh_943.data_0[iX60Qh_972] = aX60Qh_969.data_0[iX60Qh_972];
              iX60Qh_972 = ((NI64)(iX60Qh_972 + IL64(1)));
              if (!(iX60Qh_972 < X60QxX60Qh_943.len_0)) break;}}
          ;
          XC2QXB4QlxX60Qh_973: ;
          returnLabelX60Qh_974: ;}}
      want_2.f_0 = X60QxX60Qh_943;
      seq_0_Iotb7mc_alg6wab0a X60QxX60Qh_944;
      {
        seq_0_Iotb7mc_alg6wab0a aX60Qh_991 = (*srcX60Qh_939).i_0;
        {
          NI64 X60QxX60Qh_993;
          {
            {
              X60QxX60Qh_993 = aX60Qh_991.len_0;
              returnLabelX60Qh_999: ;}}
          {
            {
              if  (X60QxX60Qh_993 == IL64(0)) {
                X60QxX60Qh_944 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = X60QxX60Qh_993, .data_0 = NIM_NIL}
                ;}
              else {
                NI64 memSizeX60Qh_1002;
                {
                  {
                    NI64 X60QconstRefTempX60Qh_1008;
                    LENGC_OVF_ = __builtin_mul_overflow(X60QxX60Qh_993, sizeof(NI64), &X60QconstRefTempX60Qh_1008);
                    memSizeX60Qh_1002 = X60QconstRefTempX60Qh_1008;
                    if  (LENGC_OVF_) {
                      goto XC2QXB4QctX60Qh_1010;}
                    ;
                    XC2QXB4QczX60Qh_1009: ;
                    if  ((!(((NI64)IL64(4611686018427387903)) < X60QxX60Qh_993))) {
                      goto XC2QXB4QceX60Qh_1011;}
                    ;
                    XC2QXB4QctX60Qh_1010: ;
                    {
                      memSizeX60Qh_1002 = ((NI64)IL64(9223372036854775807));}
                    XC2QXB4QceX60Qh_1011: ;
                    returnLabelX60Qh_1012: ;}}
                void* X60QxX60Qh_1003 = alloc_1_sysvq0asl(memSizeX60Qh_1002);
                X60QxX60Qh_944 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = X60QxX60Qh_993, .data_0 = ((NI64*)X60QxX60Qh_1003)}
                ;
                if  ((!(X60QxX60Qh_944.data_0 == NIM_NIL))) {
                  string_0_sysvq0asl X60QxX60Qh_1004 = (string_0_sysvq0asl){
                    .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
                  ;}
                else {
                  X60QxX60Qh_944.len_0 = IL64(0);
                  oomHandler_0_sysvq0asl(memSizeX60Qh_1002);}
                ;}
              ;
              returnLabelX60Qh_1005: ;}}
          NI64 iX60Qh_994 = IL64(0);
          if  (iX60Qh_994 < X60QxX60Qh_944.len_0) {
            while  (NIM_TRUE) {
              X60QxX60Qh_944.data_0[iX60Qh_994] = aX60Qh_991.data_0[iX60Qh_994];
              iX60Qh_994 = ((NI64)(iX60Qh_994 + IL64(1)));
              if (!(iX60Qh_994 < X60QxX60Qh_944.len_0)) break;}}
          ;
          XC2QXB4QlxX60Qh_995: ;
          returnLabelX60Qh_996: ;}}
      want_2.i_0 = X60QxX60Qh_944;
      seq_0_Ijmiee61_con0ljxz8 X60QxX60Qh_945;
      {
        seq_0_Ijmiee61_con0ljxz8 aX60Qh_1013 = (*srcX60Qh_939).u_0;
        {
          NI64 X60QxX60Qh_1015;
          {
            {
              X60QxX60Qh_1015 = aX60Qh_1013.len_0;
              returnLabelX60Qh_1021: ;}}
          {
            {
              if  (X60QxX60Qh_1015 == IL64(0)) {
                X60QxX60Qh_945 = (seq_0_Ijmiee61_con0ljxz8){
                  .len_0 = X60QxX60Qh_1015, .data_0 = NIM_NIL}
                ;}
              else {
                NI64 memSizeX60Qh_1024;
                {
                  {
                    NI64 X60QconstRefTempX60Qh_1030;
                    LENGC_OVF_ = __builtin_mul_overflow(X60QxX60Qh_1015, sizeof(NU64), &X60QconstRefTempX60Qh_1030);
                    memSizeX60Qh_1024 = X60QconstRefTempX60Qh_1030;
                    if  (LENGC_OVF_) {
                      goto XC2QXB4QctX60Qh_1032;}
                    ;
                    XC2QXB4QczX60Qh_1031: ;
                    if  ((!(((NI64)IL64(4611686018427387903)) < X60QxX60Qh_1015))) {
                      goto XC2QXB4QceX60Qh_1033;}
                    ;
                    XC2QXB4QctX60Qh_1032: ;
                    {
                      memSizeX60Qh_1024 = ((NI64)IL64(9223372036854775807));}
                    XC2QXB4QceX60Qh_1033: ;
                    returnLabelX60Qh_1034: ;}}
                void* X60QxX60Qh_1025 = alloc_1_sysvq0asl(memSizeX60Qh_1024);
                X60QxX60Qh_945 = (seq_0_Ijmiee61_con0ljxz8){
                  .len_0 = X60QxX60Qh_1015, .data_0 = ((NU64*)X60QxX60Qh_1025)}
                ;
                if  ((!(X60QxX60Qh_945.data_0 == NIM_NIL))) {
                  string_0_sysvq0asl X60QxX60Qh_1026 = (string_0_sysvq0asl){
                    .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
                  ;}
                else {
                  X60QxX60Qh_945.len_0 = IL64(0);
                  oomHandler_0_sysvq0asl(memSizeX60Qh_1024);}
                ;}
              ;
              returnLabelX60Qh_1027: ;}}
          NI64 iX60Qh_1016 = IL64(0);
          if  (iX60Qh_1016 < X60QxX60Qh_945.len_0) {
            while  (NIM_TRUE) {
              X60QxX60Qh_945.data_0[iX60Qh_1016] = aX60Qh_1013.data_0[iX60Qh_1016];
              iX60Qh_1016 = ((NI64)(iX60Qh_1016 + IL64(1)));
              if (!(iX60Qh_1016 < X60QxX60Qh_945.len_0)) break;}}
          ;
          XC2QXB4QlxX60Qh_1017: ;
          returnLabelX60Qh_1018: ;}}
      want_2.u_0 = X60QxX60Qh_945;
      returnLabelX60Qh_946: ;}}
  string_0_sysvq0asl X60Qx_310 = ampQ_3_sysvq0asl((*c_7).function_0, (string_0_sysvq0asl){
    .bytes_0 = 8193ull, .more_0 = NIM_NIL}
  );
  string_0_sysvq0asl where_0 = ampQ_3_sysvq0asl(X60Qx_310, (*c_7).label_0);
  NB8 X60Qx_311 = eqQ_21_sysvq0asl((*got_1).dtype_0, want_2.dtype_0);
  if  ((!X60Qx_311)) {
    {
      result_55.ok_0 = NIM_FALSE;
      NI64 X60Qx_312 = len_4_sysvq0asl(where_0);
      NI64 X60Qx_313 = len_4_sysvq0asl((*got_1).dtype_0);
      NI64 X60Qx_314 = len_4_sysvq0asl(want_2.dtype_0);
      string_0_sysvq0asl X60Qdc_5 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(((NI64)(X60Qx_312 + X60Qx_313)) + X60Qx_314)) + IL64(21))));
      add_2_sysvq0asl((&X60Qdc_5), where_0);
      add_2_sysvq0asl((&X60Qdc_5), (string_0_sysvq0asl){
        .bytes_0 = 7309475736025316094ull, .more_0 = (&strlit_0_I9703709179227377491_ref3e1grm1)}
      );
      add_2_sysvq0asl((&X60Qdc_5), (*got_1).dtype_0);
      add_2_sysvq0asl((&X60Qdc_5), (string_0_sysvq0asl){
        .bytes_0 = 8741607227315465470ull, .more_0 = (&strlit_0_I1149721433941107810_ref3e1grm1)}
      );
      add_2_sysvq0asl((&X60Qdc_5), want_2.dtype_0);
      string_0_sysvq0asl X60Qtmp_53 = X60Qdc_5;
      {
        seq_0_Ixdx2fh1_alg6wab0a* sX60Qh_1035 = (&result_55.messages_0);
        {
          NB8 fencedX60Qh_1037;
          {
            {
              fencedX60Qh_1037 = NIM_FALSE;
              returnLabelX60Qh_1046: ;}}
          NI64 LX60Qh_1038 = (*sX60Qh_1035).len_0;
          {
            NI64 X60QxX60Qh_1039;
            {
              seq_0_Ixdx2fh1_alg6wab0a sX60Qh_1047 = (*sX60Qh_1035);
              {
                if  ((!(sX60Qh_1047.data_0 == NIM_NIL))) {
                  {
                    NI64 X60QxX60Qh_1050 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_1047.data_0)));
                    X60QxX60Qh_1039 = X60QxX60Qh_1050;}}
                else {
                  {
                    X60QxX60Qh_1039 = IL64(0);}}
                ;
                returnLabelX60Qh_1051: ;}}
            if  ((!(X60QxX60Qh_1039 < ((NI64)(((NI64)(LX60Qh_1038 * sizeof(string_0_sysvq0asl))) + sizeof(string_0_sysvq0asl)))))) {
              goto X60QLX60Qh_1041;}
            ;
            {
              NB8 X60QxX60Qh_1040;
              {
                {
                  NI64 X60QxX60Qh_1055;
                  {
                    seq_0_Ixdx2fh1_alg6wab0a sX60Qh_1062 = (*sX60Qh_1035);
                    {
                      if  ((!(sX60Qh_1062.data_0 == NIM_NIL))) {
                        {
                          NI64 X60QxX60Qh_1065 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_1062.data_0)));
                          X60QxX60Qh_1055 = X60QxX60Qh_1065;}}
                      else {
                        {
                          X60QxX60Qh_1055 = IL64(0);}}
                      ;
                      returnLabelX60Qh_1066: ;}}
                  NI64 oldCapX60Qh_1056 = ((NI64)_Qlengc_sdiv64(X60QxX60Qh_1055, sizeof(string_0_sysvq0asl)));
                  NI64 newCapX60Qh_1057 = recalcCap_0_sysvq0asl(oldCapX60Qh_1056, IL64(1));
                  NI64 memSizeX60Qh_1058;
                  {
                    {
                      NI64 X60QconstRefTempX60Qh_1069;
                      LENGC_OVF_ = __builtin_mul_overflow(newCapX60Qh_1057, sizeof(string_0_sysvq0asl), &X60QconstRefTempX60Qh_1069);
                      memSizeX60Qh_1058 = X60QconstRefTempX60Qh_1069;
                      if  (LENGC_OVF_) {
                        goto XC2QXB4QctX60Qh_1071;}
                      ;
                      XC2QXB4QczX60Qh_1070: ;
                      if  ((!(((NI64)IL64(4611686018427387903)) < newCapX60Qh_1057))) {
                        goto XC2QXB4QceX60Qh_1072;}
                      ;
                      XC2QXB4QctX60Qh_1071: ;
                      {
                        memSizeX60Qh_1058 = ((NI64)IL64(9223372036854775807));}
                      XC2QXB4QceX60Qh_1072: ;
                      returnLabelX60Qh_1073: ;}}
                  void* X60QxX60Qh_1059 = realloc_1_sysvq0asl(((void*)((void*)(*sX60Qh_1035).data_0)), memSizeX60Qh_1058);
                  string_0_sysvq0asl* pX60Qh_1060 = ((string_0_sysvq0asl*)X60QxX60Qh_1059);
                  if  (pX60Qh_1060 == NIM_NIL) {
                    oomHandler_0_sysvq0asl(memSizeX60Qh_1058);
                    X60QxX60Qh_1040 = NIM_FALSE;}
                  else {
                    (*sX60Qh_1035).data_0 = pX60Qh_1060;
                    X60QxX60Qh_1040 = NIM_TRUE;}
                  ;
                  returnLabelX60Qh_1061: ;}}
              if  (X60QxX60Qh_1040) {
                goto X60QLX60Qh_1041;}
              ;}
            seqFenceExit_0_sysvq0asl(fencedX60Qh_1037);
            nimStrDestroy(X60Qtmp_53);}
          goto X60QLX60Qh_1043;
          X60QLX60Qh_1041: ;
          {
            (*sX60Qh_1035).data_0[LX60Qh_1038] = X60Qtmp_53;
            NI64* X60QdesugarX60Qh_1042 = (&(*sX60Qh_1035).len_0);
            (*X60QdesugarX60Qh_1042) = ((NI64)((*X60QdesugarX60Qh_1042) + IL64(1)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_1037);}
          X60QLX60Qh_1043: ;
          returnLabelX60Qh_1044: ;}}
      nimStrDestroy(where_0);
      nimStrDestroy(X60Qx_310);
      {
        {
          {
            seq_0_Ijmiee61_con0ljxz8 sX60Qh_1076 = (*(&want_2)).u_0;
            {
              if  ((!(sX60Qh_1076.data_0 == NIM_NIL))) {
                {
                  NI64 iX60Qh_1077 = IL64(0);
                  XC2QXB4QlxX60Qh_1078: ;
                  NB8 fencedX60Qh_1079;
                  {
                    {
                      fencedX60Qh_1079 = NIM_FALSE;
                      returnLabelX60Qh_1082: ;}}
                  dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1076.data_0)));
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_1079);}}
              ;
              returnLabelX60Qh_1080: ;}}
          {
            seq_0_Iotb7mc_alg6wab0a sX60Qh_1083 = (*(&want_2)).i_0;
            {
              if  ((!(sX60Qh_1083.data_0 == NIM_NIL))) {
                {
                  NI64 iX60Qh_1084 = IL64(0);
                  XC2QXB4QlxX60Qh_1085: ;
                  NB8 fencedX60Qh_1086;
                  {
                    {
                      fencedX60Qh_1086 = NIM_FALSE;
                      returnLabelX60Qh_1089: ;}}
                  dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1083.data_0)));
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_1086);}}
              ;
              returnLabelX60Qh_1087: ;}}
          {
            seq_0_Izimvvd1_ans73xenm sX60Qh_1090 = (*(&want_2)).f_0;
            {
              if  ((!(sX60Qh_1090.data_0 == NIM_NIL))) {
                {
                  NI64 iX60Qh_1091 = IL64(0);
                  XC2QXB4QlxX60Qh_1092: ;
                  NB8 fencedX60Qh_1093;
                  {
                    {
                      fencedX60Qh_1093 = NIM_FALSE;
                      returnLabelX60Qh_1096: ;}}
                  dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1090.data_0)));
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_1093);}}
              ;
              returnLabelX60Qh_1094: ;}}
          {
            seq_0_Iotb7mc_alg6wab0a sX60Qh_1097 = (*(&want_2)).shape_0;
            {
              if  ((!(sX60Qh_1097.data_0 == NIM_NIL))) {
                {
                  NI64 iX60Qh_1098 = IL64(0);
                  XC2QXB4QlxX60Qh_1099: ;
                  NB8 fencedX60Qh_1100;
                  {
                    {
                      fencedX60Qh_1100 = NIM_FALSE;
                      returnLabelX60Qh_1103: ;}}
                  dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1097.data_0)));
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_1100);}}
              ;
              returnLabelX60Qh_1101: ;}}
          nimStrDestroy((*(&want_2)).dtype_0);
          returnLabelX60Qh_1075: ;}}
      {
        {
          if  ((!(X60Qx_309.data_0 == NIM_NIL))) {
            {
              NI64 iX60Qh_1105 = IL64(0);
              if  (iX60Qh_1105 < X60Qx_309.len_0) {
                while  (NIM_TRUE) {
                  {
                    nimStrDestroy(X60Qx_309.data_0[iX60Qh_1105]);
                    iX60Qh_1105 = ((NI64)(iX60Qh_1105 + IL64(1)));}
                  if (!(iX60Qh_1105 < X60Qx_309.len_0)) break;}}
              ;
              XC2QXB4QlxX60Qh_1106: ;
              NB8 fencedX60Qh_1107;
              {
                {
                  fencedX60Qh_1107 = NIM_FALSE;
                  returnLabelX60Qh_1110: ;}}
              dealloc_1_sysvq0asl(((void*)((void*)X60Qx_309.data_0)));
              seqFenceExit_0_sysvq0asl(fencedX60Qh_1107);}}
          ;
          returnLabelX60Qh_1108: ;}}
      return result_55;}}
  ;
  NB8 X60Qx_315 = eqQ_25_Iobtno91_con0ljxz8((*got_1).shape_0, want_2.shape_0);
  if  ((!X60Qx_315)) {
    {
      result_55.ok_0 = NIM_FALSE;
      string_0_sysvq0asl X60Qdc_6 = shapeText_0_ref3e1grm1((*got_1).shape_0);
      string_0_sysvq0asl X60Qdc_7 = shapeText_0_ref3e1grm1(want_2.shape_0);
      NI64 X60Qx_316 = len_4_sysvq0asl(where_0);
      NI64 X60Qx_317 = len_4_sysvq0asl(X60Qdc_6);
      NI64 X60Qx_318 = len_4_sysvq0asl(X60Qdc_7);
      string_0_sysvq0asl X60Qdc_8 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(((NI64)(X60Qx_316 + X60Qx_317)) + X60Qx_318)) + IL64(21))));
      add_2_sysvq0asl((&X60Qdc_8), where_0);
      add_2_sysvq0asl((&X60Qdc_8), (string_0_sysvq0asl){
        .bytes_0 = 7309449296458300158ull, .more_0 = (&strlit_0_I5471860059956109152_ref3e1grm1)}
      );
      add_2_sysvq0asl((&X60Qdc_8), X60Qdc_6);
      add_2_sysvq0asl((&X60Qdc_8), (string_0_sysvq0asl){
        .bytes_0 = 8741607227315465470ull, .more_0 = (&strlit_0_I1149721433941107810_ref3e1grm1)}
      );
      add_2_sysvq0asl((&X60Qdc_8), X60Qdc_7);
      string_0_sysvq0asl X60Qtmp_54 = X60Qdc_8;
      {
        seq_0_Ixdx2fh1_alg6wab0a* sX60Qh_1111 = (&result_55.messages_0);
        {
          NB8 fencedX60Qh_1113;
          {
            {
              fencedX60Qh_1113 = NIM_FALSE;
              returnLabelX60Qh_1122: ;}}
          NI64 LX60Qh_1114 = (*sX60Qh_1111).len_0;
          {
            NI64 X60QxX60Qh_1115;
            {
              seq_0_Ixdx2fh1_alg6wab0a sX60Qh_1123 = (*sX60Qh_1111);
              {
                if  ((!(sX60Qh_1123.data_0 == NIM_NIL))) {
                  {
                    NI64 X60QxX60Qh_1126 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_1123.data_0)));
                    X60QxX60Qh_1115 = X60QxX60Qh_1126;}}
                else {
                  {
                    X60QxX60Qh_1115 = IL64(0);}}
                ;
                returnLabelX60Qh_1127: ;}}
            if  ((!(X60QxX60Qh_1115 < ((NI64)(((NI64)(LX60Qh_1114 * sizeof(string_0_sysvq0asl))) + sizeof(string_0_sysvq0asl)))))) {
              goto X60QLX60Qh_1117;}
            ;
            {
              NB8 X60QxX60Qh_1116 = resize_0_I4buliy_cmdqs323n1(sX60Qh_1111, IL64(1));
              if  (X60QxX60Qh_1116) {
                goto X60QLX60Qh_1117;}
              ;}
            seqFenceExit_0_sysvq0asl(fencedX60Qh_1113);
            nimStrDestroy(X60Qtmp_54);}
          goto X60QLX60Qh_1119;
          X60QLX60Qh_1117: ;
          {
            (*sX60Qh_1111).data_0[LX60Qh_1114] = X60Qtmp_54;
            NI64* X60QdesugarX60Qh_1118 = (&(*sX60Qh_1111).len_0);
            (*X60QdesugarX60Qh_1118) = ((NI64)((*X60QdesugarX60Qh_1118) + IL64(1)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_1113);}
          X60QLX60Qh_1119: ;
          returnLabelX60Qh_1120: ;}}
      nimStrDestroy(X60Qdc_7);
      nimStrDestroy(X60Qdc_6);
      nimStrDestroy(where_0);
      nimStrDestroy(X60Qx_310);
      eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&want_2));
      eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_309);
      return result_55;}}
  ;
  {
    NI64 X60Qx_321 = len_3_I9o6asf_ans73xenm((*got_1).f_0);
    NI64 X60Qx_322 = len_3_I9o6asf_ans73xenm(want_2.f_0);
    if  ((!(X60Qx_321 == X60Qx_322))) {
      {
        goto X60QL_320;}}
    ;
    {
      NI64 X60Qx_323 = len_3_I12oavy1_alg6wab0a((*got_1).i_0);
      NI64 X60Qx_324 = len_3_I12oavy1_alg6wab0a(want_2.i_0);
      if  ((!(X60Qx_323 == X60Qx_324))) {
        {
          goto X60QL_320;}}
      ;}
    {
      NI64 X60Qx_325 = len_3_I9otiog_con0ljxz8((*got_1).u_0);
      NI64 X60Qx_326 = len_3_I9otiog_con0ljxz8(want_2.u_0);
      if  (X60Qx_325 == X60Qx_326) {
        {
          goto X60QL_319;}}
      ;}
    X60QL_320: ;
    result_55.ok_0 = NIM_FALSE;
    string_0_sysvq0asl X60Qx_327 = ampQ_3_sysvq0asl(where_0, (string_0_sysvq0asl){
      .bytes_0 = 7935454042726087422ull, .more_0 = (&strlit_0_I9060101639463110938_ref3e1grm1)}
    );
    string_0_sysvq0asl X60Qtmp_55 = X60Qx_327;
    add_0_Ig6072n_cmdqs323n1((&result_55.messages_0), X60Qtmp_55);
    nimStrDestroy(where_0);
    nimStrDestroy(X60Qx_310);
    eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&want_2));
    eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_309);
    return result_55;}
  X60QL_319: ;
  NB8 single_4 = isSingle_0_ref3e1grm1(want_2.dtype_0);
  NF64 tolerance_0 = ((NF64)(*c_7).tol_0);
  NF64 X60Qx_328;
  if  (IL64(0) < (*c_7).signal_0) {
    {
      NI64 X60Qx_329;
      if  (single_4) {
        {
          X60Qx_329 = IL64(-23);}}
      else {
        {
          X60Qx_329 = IL64(-52);}}
      ;
      NF64 X60Qx_330 = scale2_0_ref3e1grm1(1.0, X60Qx_329);
      NF64 X60Qx_331 = largest_0_ref3e1grm1((&want_2));
      X60Qx_328 = ((NF64)(((NF64)(((NF64)(*c_7).signal_0) * X60Qx_330)) * X60Qx_331));}}
  else {
    {
      X60Qx_328 = 0.0;}}
  ;
  NF64 allowed_2 = X60Qx_328;
  NI64 X60Qx_332 = len_3_I9o6asf_ans73xenm(want_2.f_0);
  NI64 X60Qx_333 = len_3_I12oavy1_alg6wab0a(want_2.i_0);
  NI64 X60Qx_334 = len_3_I9otiog_con0ljxz8(want_2.u_0);
  result_55.elements_0 = ((NI64)(((NI64)(X60Qx_332 + X60Qx_333)) + X60Qx_334));
  NI64 k_13 = IL64(0);
  NI64 X60Qx_335 = len_3_I9o6asf_ans73xenm(want_2.f_0);
  if  (k_13 < X60Qx_335) {
    while  (NIM_TRUE) {
      {
        NF64* X60Qx_336 = getQ_8_IcpmxdmX60Qbody_0_ref3e1grm1((&(*got_1).f_0), k_13);
        NF64* X60Qx_337 = getQ_8_IcpmxdmX60Qbody_0_ref3e1grm1((&want_2.f_0), k_13);
        NB8 X60Qx_338 = sameBits_0_ref3e1grm1((*X60Qx_336), (*X60Qx_337));
        if  ((!X60Qx_338)) {
          {
            result_55.notSameBits_0 = ((NI64)(result_55.notSameBits_0 + IL64(1)));
            NF64* X60Qx_339 = getQ_8_IcpmxdmX60Qbody_0_ref3e1grm1((&(*got_1).f_0), k_13);
            NF64* X60Qx_340 = getQ_8_IcpmxdmX60Qbody_0_ref3e1grm1((&want_2.f_0), k_13);
            NF64 d_4 = ulpDistance_0_ref3e1grm1((*X60Qx_339), (*X60Qx_340), single_4);
            if  (result_55.maxUlp_0 < d_4) {
              {
                result_55.maxUlp_0 = d_4;}}
            ;
            NB8 X60Qx_341;
            if  (tolerance_0 < d_4) {
              {
                X60Qx_341 = NIM_TRUE;}}
            else {
              {
                X60Qx_341 = ((*c_7).tol_0 == IL64(0));}}
            ;
            NB8 far_1 = X60Qx_341;
            {
              if  ((!far_1)) {
                {
                  goto X60QL_342;}}
              ;
              if  ((!(IL64(0) < (*c_7).whole_0))) {
                {
                  goto X60QL_342;}}
              ;
              {
                NB8 X60Qx_343 = isComplexDtype_0_ref3e1grm1(want_2.dtype_0);
                if  ((!X60Qx_343)) {
                  {
                    goto X60QL_342;}}
                ;}
              NI64 first_4 = ((NI64)(k_13 - ((NI64)(k_13 % IL64(2)))));
              NF64* X60Qx_344 = getQ_8_Icpmxdm_ans73xenm((&(*got_1).f_0), first_4);
              NF64* X60Qx_345 = getQ_8_Icpmxdm_ans73xenm((&(*got_1).f_0), ((NI64)(first_4 + IL64(1))));
              NF64* X60Qx_346 = getQ_8_Icpmxdm_ans73xenm((&want_2.f_0), first_4);
              NF64* X60Qx_347 = getQ_8_Icpmxdm_ans73xenm((&want_2.f_0), ((NI64)(first_4 + IL64(1))));
              NB8 X60Qx_348 = nearAsNumbers_0_ref3e1grm1((*X60Qx_344), (*X60Qx_345), (*X60Qx_346), (*X60Qx_347), single_4, (*c_7).whole_0);
              far_1 = (!X60Qx_348);}
            X60QL_342: ;
            if  ((!far_1)) {
              goto XC2QXB4Qce_4;}
            ;
            XC2QXB4Qcz_5: ;
            if  ((!(IL64(0) < (*c_7).signal_0))) {
              goto XC2QXB4Qce_4;}
            ;
            XC2QXB4Qct_3: ;
            {
              NB8 X60Qx_349 = nearInSignal_0_ref3e1grm1((&(*got_1)), (&want_2), k_13, allowed_2);
              far_1 = (!X60Qx_349);}
            XC2QXB4Qce_4: ;
            if  (far_1) {
              {
                result_55.differing_0 = ((NI64)(result_55.differing_0 + IL64(1)));
                NI64 X60Qx_350 = len_3_Ixq6taz_alg6wab0a(result_55.messages_0);
                if  (X60Qx_350 < ((NI64)IL64(3))) {
                  {
                    string_0_sysvq0asl X60Qdc_9 = dollarQ_6_Iubkifn_braz3ue8c(k_13);
                    NF64* X60Qx_351 = getQ_8_IcpmxdmX60Qbody_0_ref3e1grm1((&(*got_1).f_0), k_13);
                    string_0_sysvq0asl X60Qdc_10 = hexOfFloat_0_ref3e1grm1((*X60Qx_351), single_4);
                    NF64* X60Qx_352 = getQ_8_IcpmxdmX60Qbody_0_ref3e1grm1((&want_2.f_0), k_13);
                    string_0_sysvq0asl X60Qdc_11 = hexOfFloat_0_ref3e1grm1((*X60Qx_352), single_4);
                    string_0_sysvq0asl X60Qdc_12 = ulpText_0_ref3e1grm1(d_4);
                    NI64 X60Qx_353 = len_4_sysvq0asl(where_0);
                    NI64 X60Qx_354 = len_4_sysvq0asl(X60Qdc_9);
                    NI64 X60Qx_355 = len_4_sysvq0asl(X60Qdc_10);
                    NI64 X60Qx_356 = len_4_sysvq0asl(X60Qdc_11);
                    NI64 X60Qx_357 = len_4_sysvq0asl(X60Qdc_12);
                    string_0_sysvq0asl X60Qdc_13 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(((NI64)(((NI64)(((NI64)(X60Qx_353 + X60Qx_354)) + X60Qx_355)) + X60Qx_356)) + X60Qx_357)) + IL64(21))));
                    add_2_sysvq0asl((&X60Qdc_13), where_0);
                    add_2_sysvq0asl((&X60Qdc_13), (string_0_sysvq0asl){
                      .bytes_0 = 5971970ull, .more_0 = NIM_NIL}
                    );
                    add_2_sysvq0asl((&X60Qdc_13), X60Qdc_9);
                    add_2_sysvq0asl((&X60Qdc_13), (string_0_sysvq0asl){
                      .bytes_0 = 540695811ull, .more_0 = NIM_NIL}
                    );
                    add_2_sysvq0asl((&X60Qdc_13), X60Qdc_10);
                    add_2_sysvq0asl((&X60Qdc_13), (string_0_sysvq0asl){
                      .bytes_0 = 8741607227315465470ull, .more_0 = (&strlit_0_I1149721433941107810_ref3e1grm1)}
                    );
                    add_2_sysvq0asl((&X60Qdc_13), X60Qdc_11);
                    add_2_sysvq0asl((&X60Qdc_13), (string_0_sysvq0asl){
                      .bytes_0 = 2629634ull, .more_0 = NIM_NIL}
                    );
                    add_2_sysvq0asl((&X60Qdc_13), X60Qdc_12);
                    add_2_sysvq0asl((&X60Qdc_13), (string_0_sysvq0asl){
                      .bytes_0 = 10497ull, .more_0 = NIM_NIL}
                    );
                    string_0_sysvq0asl X60Qtmp_56 = X60Qdc_13;
                    add_0_Ig6072n_cmdqs323n1((&result_55.messages_0), X60Qtmp_56);
                    nimStrDestroy(X60Qdc_12);
                    nimStrDestroy(X60Qdc_11);
                    nimStrDestroy(X60Qdc_10);
                    nimStrDestroy(X60Qdc_9);}}
                ;}}
            ;}}
        ;
        k_13 = ((NI64)(k_13 + IL64(1)));}
      X60Qx_335 = len_3_I9o6asf_ans73xenm(want_2.f_0);
      if (!(k_13 < X60Qx_335)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  k_13 = IL64(0);
  NI64 X60Qx_358 = len_3_I12oavy1_alg6wab0a(want_2.i_0);
  if  (k_13 < X60Qx_358) {
    while  (NIM_TRUE) {
      {
        NI64* X60Qx_359 = getQ_8_Ii9b88kX60Qbody_0_ref3e1grm1((&(*got_1).i_0), k_13);
        NI64* X60Qx_360 = getQ_8_Ii9b88kX60Qbody_0_ref3e1grm1((&want_2.i_0), k_13);
        if  ((!((*X60Qx_359) == (*X60Qx_360)))) {
          {
            result_55.differing_0 = ((NI64)(result_55.differing_0 + IL64(1)));
            NI64 X60Qx_361 = len_3_Ixq6taz_alg6wab0a(result_55.messages_0);
            if  (X60Qx_361 < ((NI64)IL64(3))) {
              {
                string_0_sysvq0asl X60Qdc_14 = dollarQ_6_Iubkifn_braz3ue8c(k_13);
                NI64* X60Qx_362 = getQ_8_Ii9b88kX60Qbody_0_ref3e1grm1((&(*got_1).i_0), k_13);
                string_0_sysvq0asl X60Qdc_15 = dollarQ_6_Iubkifn_braz3ue8c((*X60Qx_362));
                NI64* X60Qx_363 = getQ_8_Ii9b88kX60Qbody_0_ref3e1grm1((&want_2.i_0), k_13);
                string_0_sysvq0asl X60Qdc_16 = dollarQ_6_Iubkifn_braz3ue8c((*X60Qx_363));
                NI64 X60Qx_364 = len_4_sysvq0asl(where_0);
                NI64 X60Qx_365 = len_4_sysvq0asl(X60Qdc_14);
                NI64 X60Qx_366 = len_4_sysvq0asl(X60Qdc_15);
                NI64 X60Qx_367 = len_4_sysvq0asl(X60Qdc_16);
                string_0_sysvq0asl X60Qdc_17 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(((NI64)(((NI64)(X60Qx_364 + X60Qx_365)) + X60Qx_366)) + X60Qx_367)) + IL64(18))));
                add_2_sysvq0asl((&X60Qdc_17), where_0);
                add_2_sysvq0asl((&X60Qdc_17), (string_0_sysvq0asl){
                  .bytes_0 = 5971970ull, .more_0 = NIM_NIL}
                );
                add_2_sysvq0asl((&X60Qdc_17), X60Qdc_14);
                add_2_sysvq0asl((&X60Qdc_17), (string_0_sysvq0asl){
                  .bytes_0 = 540695811ull, .more_0 = NIM_NIL}
                );
                add_2_sysvq0asl((&X60Qdc_17), X60Qdc_15);
                add_2_sysvq0asl((&X60Qdc_17), (string_0_sysvq0asl){
                  .bytes_0 = 8741607227315465470ull, .more_0 = (&strlit_0_I1149721433941107810_ref3e1grm1)}
                );
                add_2_sysvq0asl((&X60Qdc_17), X60Qdc_16);
                string_0_sysvq0asl X60Qtmp_57 = X60Qdc_17;
                add_0_Ig6072n_cmdqs323n1((&result_55.messages_0), X60Qtmp_57);
                nimStrDestroy(X60Qdc_16);
                nimStrDestroy(X60Qdc_15);
                nimStrDestroy(X60Qdc_14);}}
            ;}}
        ;
        k_13 = ((NI64)(k_13 + IL64(1)));}
      X60Qx_358 = len_3_I12oavy1_alg6wab0a(want_2.i_0);
      if (!(k_13 < X60Qx_358)) break;}}
  ;
  XC2QXB4Qlx_6: ;
  k_13 = IL64(0);
  NI64 X60Qx_368 = len_3_I9otiog_con0ljxz8(want_2.u_0);
  if  (k_13 < X60Qx_368) {
    while  (NIM_TRUE) {
      {
        NU64* X60Qx_369 = getQ_8_I8n4etsX60Qbody_0_ref3e1grm1((&(*got_1).u_0), k_13);
        NU64* X60Qx_370 = getQ_8_I8n4etsX60Qbody_0_ref3e1grm1((&want_2.u_0), k_13);
        if  ((!((*X60Qx_369) == (*X60Qx_370)))) {
          {
            result_55.differing_0 = ((NI64)(result_55.differing_0 + IL64(1)));
            NI64 X60Qx_371 = len_3_Ixq6taz_alg6wab0a(result_55.messages_0);
            if  (X60Qx_371 < ((NI64)IL64(3))) {
              {
                string_0_sysvq0asl X60Qdc_18 = dollarQ_6_Iubkifn_braz3ue8c(k_13);
                NU64* X60Qx_372 = getQ_8_I8n4etsX60Qbody_0_ref3e1grm1((&(*got_1).u_0), k_13);
                string_0_sysvq0asl X60Qdc_19 = dollarQ_7_Ix3x1fs_cpuy20tdr1((*X60Qx_372));
                NU64* X60Qx_373 = getQ_8_I8n4etsX60Qbody_0_ref3e1grm1((&want_2.u_0), k_13);
                string_0_sysvq0asl X60Qdc_20 = dollarQ_7_Ix3x1fs_cpuy20tdr1((*X60Qx_373));
                NI64 X60Qx_374 = len_4_sysvq0asl(where_0);
                NI64 X60Qx_375 = len_4_sysvq0asl(X60Qdc_18);
                NI64 X60Qx_376 = len_4_sysvq0asl(X60Qdc_19);
                NI64 X60Qx_377 = len_4_sysvq0asl(X60Qdc_20);
                string_0_sysvq0asl X60Qdc_21 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(((NI64)(((NI64)(X60Qx_374 + X60Qx_375)) + X60Qx_376)) + X60Qx_377)) + IL64(18))));
                add_2_sysvq0asl((&X60Qdc_21), where_0);
                add_2_sysvq0asl((&X60Qdc_21), (string_0_sysvq0asl){
                  .bytes_0 = 5971970ull, .more_0 = NIM_NIL}
                );
                add_2_sysvq0asl((&X60Qdc_21), X60Qdc_18);
                add_2_sysvq0asl((&X60Qdc_21), (string_0_sysvq0asl){
                  .bytes_0 = 540695811ull, .more_0 = NIM_NIL}
                );
                add_2_sysvq0asl((&X60Qdc_21), X60Qdc_19);
                add_2_sysvq0asl((&X60Qdc_21), (string_0_sysvq0asl){
                  .bytes_0 = 8741607227315465470ull, .more_0 = (&strlit_0_I1149721433941107810_ref3e1grm1)}
                );
                add_2_sysvq0asl((&X60Qdc_21), X60Qdc_20);
                string_0_sysvq0asl X60Qtmp_58 = X60Qdc_21;
                add_0_Ig6072n_cmdqs323n1((&result_55.messages_0), X60Qtmp_58);
                nimStrDestroy(X60Qdc_20);
                nimStrDestroy(X60Qdc_19);
                nimStrDestroy(X60Qdc_18);}}
            ;}}
        ;
        k_13 = ((NI64)(k_13 + IL64(1)));}
      X60Qx_368 = len_3_I9otiog_con0ljxz8(want_2.u_0);
      if (!(k_13 < X60Qx_368)) break;}}
  ;
  XC2QXB4Qlx_8: ;
  if  (IL64(0) < result_55.differing_0) {
    {
      result_55.ok_0 = NIM_FALSE;
      NI64 X60Qx_378 = len_3_Ixq6taz_alg6wab0a(result_55.messages_0);
      if  (X60Qx_378 < result_55.differing_0) {
        {
          string_0_sysvq0asl X60Qdc_22 = dollarQ_6_Iubkifn_braz3ue8c(result_55.differing_0);
          string_0_sysvq0asl X60Qdc_23 = dollarQ_6_Iubkifn_braz3ue8c(result_55.elements_0);
          NI64 X60Qx_379 = len_4_sysvq0asl(where_0);
          NI64 X60Qx_380 = len_4_sysvq0asl(X60Qdc_22);
          NI64 X60Qx_381 = len_4_sysvq0asl(X60Qdc_23);
          string_0_sysvq0asl X60Qdc_24 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(((NI64)(X60Qx_379 + X60Qx_380)) + X60Qx_381)) + IL64(22))));
          add_2_sysvq0asl((&X60Qdc_24), where_0);
          add_2_sysvq0asl((&X60Qdc_24), (string_0_sysvq0asl){
            .bytes_0 = 2112002ull, .more_0 = NIM_NIL}
          );
          add_2_sysvq0asl((&X60Qdc_24), X60Qdc_22);
          add_2_sysvq0asl((&X60Qdc_24), (string_0_sysvq0asl){
            .bytes_0 = 139157512196ull, .more_0 = NIM_NIL}
          );
          add_2_sysvq0asl((&X60Qdc_24), X60Qdc_23);
          add_2_sysvq0asl((&X60Qdc_24), (string_0_sysvq0asl){
            .bytes_0 = 7954884599197540606ull, .more_0 = (&strlit_0_I12063231659482714034_ref3e1grm1)}
          );
          string_0_sysvq0asl X60Qtmp_59 = X60Qdc_24;
          add_0_Ig6072n_cmdqs323n1((&result_55.messages_0), X60Qtmp_59);
          nimStrDestroy(X60Qdc_23);
          nimStrDestroy(X60Qdc_22);}}
      ;}}
  ;
  nimStrDestroy(where_0);
  nimStrDestroy(X60Qx_310);
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&want_2));
  eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_309);
  return result_55;}
NF64 apart_0_ref3e1grm1(RefArray_0_ref3e1grm1* got_2, RefArray_0_ref3e1grm1* want_1){
  NF64 result_57;
  {
    NB8 X60Qx_384 = eqQ_21_sysvq0asl((*got_2).dtype_0, (*want_1).dtype_0);
    if  ((!X60Qx_384)) {
      {
        goto X60QL_383;}}
    ;
    {
      NB8 X60Qx_385 = eqQ_25_Iobtno91_con0ljxz8((*got_2).shape_0, (*want_1).shape_0);
      if  ((!X60Qx_385)) {
        {
          goto X60QL_383;}}
      ;}
    {
      NB8 X60Qx_386;
      {
        string_0_sysvq0asl dtypeX60Qh_1128 = (*want_1).dtype_0;
        {
          NB8 X60QxX60Qh_1131 = eqQ_21_sysvq0asl(dtypeX60Qh_1128, (string_0_sysvq0asl){
            .bytes_0 = 3762322500544652807ull, .more_0 = NIM_NIL}
          );
          if  (X60QxX60Qh_1131) {
            {
              X60Qx_386 = NIM_TRUE;}}
          else {
            {
              NB8 X60QxX60Qh_1132 = eqQ_21_sysvq0asl(dtypeX60Qh_1128, (string_0_sysvq0asl){
                .bytes_0 = 3617362887538664967ull, .more_0 = NIM_NIL}
              );
              X60Qx_386 = X60QxX60Qh_1132;}}
          ;
          returnLabelX60Qh_1133: ;}}
      if  ((!X60Qx_386)) {
        {
          goto X60QL_383;}}
      ;}
    {
      NI64 X60Qx_387;
      {
        {
          X60Qx_387 = (*got_2).f_0.len_0;
          returnLabelX60Qh_1136: ;}}
      NI64 X60Qx_388;
      {
        {
          X60Qx_388 = (*want_1).f_0.len_0;
          returnLabelX60Qh_1139: ;}}
      if  (X60Qx_387 == X60Qx_388) {
        {
          goto X60QL_382;}}
      ;}
    X60QL_383: ;
    return 1e+300;}
  X60QL_382: ;
  result_57 = 0.0;
  NF64 top_2 = 0.0;
  NI64 k_14 = IL64(0);
  NI64 X60Qx_389;
  {
    {
      X60Qx_389 = (*want_1).f_0.len_0;
      returnLabelX60Qh_1142: ;}}
  if  (k_14 < X60Qx_389) {
    while  (NIM_TRUE) {
      {
        NF64* X60Qx_390;
        {
          {
            X60Qx_390 = (&(*(&(*got_2).f_0)).data_0[k_14]);
            returnLabelX60Qh_1146: ;}}
        NF64* X60Qx_391;
        {
          {
            X60Qx_391 = (&(*(&(*want_1).f_0)).data_0[k_14]);
            returnLabelX60Qh_1150: ;}}
        NF64 d_5 = ((NF64)((*X60Qx_390) - (*X60Qx_391)));
        if  ((!(((NF64)(d_5 - d_5)) == 0.0))) {
          {
            result_57 = 1e+300;
            return result_57;}}
        ;
        if  (result_57 < d_5) {
          {
            result_57 = d_5;}}
        ;
        if  (result_57 < ((NF64)- d_5)) {
          {
            result_57 = ((NF64)- d_5);}}
        ;
        NF64* X60Qx_392;
        {
          {
            X60Qx_392 = (&(*(&(*want_1).f_0)).data_0[k_14]);
            returnLabelX60Qh_1154: ;}}
        if  (top_2 < (*X60Qx_392)) {
          {
            NF64* X60Qx_393;
            {
              {
                X60Qx_393 = (&(*(&(*want_1).f_0)).data_0[k_14]);
                returnLabelX60Qh_1158: ;}}
            top_2 = (*X60Qx_393);}}
        ;
        NF64* X60Qx_394;
        {
          {
            X60Qx_394 = (&(*(&(*want_1).f_0)).data_0[k_14]);
            returnLabelX60Qh_1162: ;}}
        if  (top_2 < ((NF64)- (*X60Qx_394))) {
          {
            NF64* X60Qx_395;
            {
              {
                X60Qx_395 = (&(*(&(*want_1).f_0)).data_0[k_14]);
                returnLabelX60Qh_1166: ;}}
            top_2 = ((NF64)- (*X60Qx_395));}}
        ;
        k_14 = ((NI64)(k_14 + IL64(1)));}
      {
        {
          X60Qx_389 = (*want_1).f_0.len_0;
          returnLabelX60Qh_1169: ;}}
      if (!(k_14 < X60Qx_389)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  if  (0.0 < top_2) {
    {
      result_57 = ((NF64)(result_57 / top_2));}}
  ;
  return result_57;}
static inline seq_0_Iotb7mc_alg6wab0a newSeqUninit_0_I7whkjh1X60Qbody_0_ref3e1grm1(NI64 sizeX60Qb_8){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Iotb7mc_alg6wab0a result_62;
  if  (sizeX60Qb_8 == IL64(0)) {
    result_62 = (seq_0_Iotb7mc_alg6wab0a){
      .len_0 = sizeX60Qb_8, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_0;
    {
      {
        NI64 X60QconstRefTempX60Qh_1175;
        LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qb_8, sizeof(NI64), &X60QconstRefTempX60Qh_1175);
        memSize_0 = X60QconstRefTempX60Qh_1175;
        if  (LENGC_OVF_) {
          goto XC2QXB4QctX60Qh_1177;}
        ;
        XC2QXB4QczX60Qh_1176: ;
        if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qb_8))) {
          goto XC2QXB4QceX60Qh_1178;}
        ;
        XC2QXB4QctX60Qh_1177: ;
        {
          memSize_0 = ((NI64)IL64(9223372036854775807));}
        XC2QXB4QceX60Qh_1178: ;
        returnLabelX60Qh_1179: ;}}
    void* X60Qx_399 = alloc_1_sysvq0asl(memSize_0);
    result_62 = (seq_0_Iotb7mc_alg6wab0a){
      .len_0 = sizeX60Qb_8, .data_0 = ((NI64*)X60Qx_399)}
    ;
    if  ((!(result_62.data_0 == NIM_NIL))) {
      string_0_sysvq0asl X60Qx_400 = (string_0_sysvq0asl){
        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
      ;}
    else {
      result_62.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_0);}
    ;}
  ;
  return result_62;}
static inline seq_0_Ijmiee61_con0ljxz8 newSeqUninit_0_Igtmzv6X60Qbody_0_ref3e1grm1(NI64 sizeX60Qb_10){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Ijmiee61_con0ljxz8 result_63;
  if  (sizeX60Qb_10 == IL64(0)) {
    result_63 = (seq_0_Ijmiee61_con0ljxz8){
      .len_0 = sizeX60Qb_10, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_1;
    {
      {
        NI64 X60QconstRefTempX60Qh_1195;
        LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qb_10, sizeof(NU64), &X60QconstRefTempX60Qh_1195);
        memSize_1 = X60QconstRefTempX60Qh_1195;
        if  (LENGC_OVF_) {
          goto XC2QXB4QctX60Qh_1197;}
        ;
        XC2QXB4QczX60Qh_1196: ;
        if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qb_10))) {
          goto XC2QXB4QceX60Qh_1198;}
        ;
        XC2QXB4QctX60Qh_1197: ;
        {
          memSize_1 = ((NI64)IL64(9223372036854775807));}
        XC2QXB4QceX60Qh_1198: ;
        returnLabelX60Qh_1199: ;}}
    void* X60Qx_401 = alloc_1_sysvq0asl(memSize_1);
    result_63 = (seq_0_Ijmiee61_con0ljxz8){
      .len_0 = sizeX60Qb_10, .data_0 = ((NU64*)X60Qx_401)}
    ;
    if  ((!(result_63.data_0 == NIM_NIL))) {
      string_0_sysvq0asl X60Qx_402 = (string_0_sysvq0asl){
        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
      ;}
    else {
      result_63.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_1);}
    ;}
  ;
  return result_63;}
static inline seq_0_Izimvvd1_ans73xenm newSeqUninit_0_I02czk9X60Qbody_0_ref3e1grm1(NI64 sizeX60Qb_12){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Izimvvd1_ans73xenm result_64;
  if  (sizeX60Qb_12 == IL64(0)) {
    result_64 = (seq_0_Izimvvd1_ans73xenm){
      .len_0 = sizeX60Qb_12, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_2;
    {
      {
        NI64 X60QconstRefTempX60Qh_1215;
        LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qb_12, sizeof(NF64), &X60QconstRefTempX60Qh_1215);
        memSize_2 = X60QconstRefTempX60Qh_1215;
        if  (LENGC_OVF_) {
          goto XC2QXB4QctX60Qh_1217;}
        ;
        XC2QXB4QczX60Qh_1216: ;
        if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qb_12))) {
          goto XC2QXB4QceX60Qh_1218;}
        ;
        XC2QXB4QctX60Qh_1217: ;
        {
          memSize_2 = ((NI64)IL64(9223372036854775807));}
        XC2QXB4QceX60Qh_1218: ;
        returnLabelX60Qh_1219: ;}}
    void* X60Qx_403 = alloc_1_sysvq0asl(memSize_2);
    result_64 = (seq_0_Izimvvd1_ans73xenm){
      .len_0 = sizeX60Qb_12, .data_0 = ((NF64*)X60Qx_403)}
    ;
    if  ((!(result_64.data_0 == NIM_NIL))) {
      string_0_sysvq0asl X60Qx_404 = (string_0_sysvq0asl){
        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
      ;}
    else {
      result_64.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_2);}
    ;}
  ;
  return result_64;}
static inline seq_0_Ixdx2fh1_alg6wab0a newSeqUninit_0_Im3cqd9X60Qbody_0_ref3e1grm1(NI64 sizeX60Qb_14){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Ixdx2fh1_alg6wab0a result_70;
  if  (sizeX60Qb_14 == IL64(0)) {
    result_70 = (seq_0_Ixdx2fh1_alg6wab0a){
      .len_0 = sizeX60Qb_14, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_3;
    {
      {
        NI64 X60QconstRefTempX60Qh_1267;
        LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qb_14, sizeof(string_0_sysvq0asl), &X60QconstRefTempX60Qh_1267);
        memSize_3 = X60QconstRefTempX60Qh_1267;
        if  (LENGC_OVF_) {
          goto XC2QXB4QctX60Qh_1269;}
        ;
        XC2QXB4QczX60Qh_1268: ;
        if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qb_14))) {
          goto XC2QXB4QceX60Qh_1270;}
        ;
        XC2QXB4QctX60Qh_1269: ;
        {
          memSize_3 = ((NI64)IL64(9223372036854775807));}
        XC2QXB4QceX60Qh_1270: ;
        returnLabelX60Qh_1271: ;}}
    void* X60Qx_412 = alloc_1_sysvq0asl(memSize_3);
    result_70 = (seq_0_Ixdx2fh1_alg6wab0a){
      .len_0 = sizeX60Qb_14, .data_0 = ((string_0_sysvq0asl*)X60Qx_412)}
    ;
    if  ((!(result_70.data_0 == NIM_NIL))) {
      string_0_sysvq0asl X60Qx_413 = (string_0_sysvq0asl){
        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
      ;}
    else {
      result_70.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_3);}
    ;}
  ;
  return result_70;}
static inline string_0_sysvq0asl* getQ_8_Io06vsh1X60Qbody_0_ref3e1grm1(seq_0_Ixdx2fh1_alg6wab0a* sX60Qb_41, NI64 iX60Qb_9){
  string_0_sysvq0asl* result_78;
  result_78 = (&(*sX60Qb_41).data_0[iX60Qb_9]);
  return result_78;}
static inline seq_0_I0tuylb_ans73xenm newSeqUninit_0_Imja46cX60Qbody_0_ref3e1grm1(NI64 sizeX60Qb_16){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_I0tuylb_ans73xenm result_79;
  if  (sizeX60Qb_16 == IL64(0)) {
    result_79 = (seq_0_I0tuylb_ans73xenm){
      .len_0 = sizeX60Qb_16, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_4;
    {
      {
        NI64 X60QconstRefTempX60Qh_1381;
        LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qb_16, sizeof(RefArg_0_ref3e1grm1), &X60QconstRefTempX60Qh_1381);
        memSize_4 = X60QconstRefTempX60Qh_1381;
        if  (LENGC_OVF_) {
          goto XC2QXB4QctX60Qh_1383;}
        ;
        XC2QXB4QczX60Qh_1382: ;
        if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qb_16))) {
          goto XC2QXB4QceX60Qh_1384;}
        ;
        XC2QXB4QctX60Qh_1383: ;
        {
          memSize_4 = ((NI64)IL64(9223372036854775807));}
        XC2QXB4QceX60Qh_1384: ;
        returnLabelX60Qh_1385: ;}}
    void* X60Qx_429 = alloc_1_sysvq0asl(memSize_4);
    result_79 = (seq_0_I0tuylb_ans73xenm){
      .len_0 = sizeX60Qb_16, .data_0 = ((RefArg_0_ref3e1grm1*)X60Qx_429)}
    ;
    if  ((!(result_79.data_0 == NIM_NIL))) {
      string_0_sysvq0asl X60Qx_430 = (string_0_sysvq0asl){
        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
      ;}
    else {
      result_79.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_4);}
    ;}
  ;
  return result_79;}
static inline void add_0_I20up3f1_ref3e1grm1(seq_0_I0tuylb_ans73xenm* s_46, RefArg_0_ref3e1grm1 elem_10){
  NB8 LENGC_OVF_ = NIM_FALSE;
  NB8 fenced_4;
  {
    {
      fenced_4 = NIM_FALSE;
      returnLabelX60Qh_1420: ;}}
  NI64 L_4 = (*s_46).len_0;
  {
    NI64 X60Qx_435;
    {
      seq_0_I0tuylb_ans73xenm sX60Qh_1421 = (*s_46);
      {
        if  ((!(sX60Qh_1421.data_0 == NIM_NIL))) {
          {
            NI64 X60QxX60Qh_1424 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_1421.data_0)));
            X60Qx_435 = X60QxX60Qh_1424;}}
        else {
          {
            X60Qx_435 = IL64(0);}}
        ;
        returnLabelX60Qh_1425: ;}}
    if  ((!(X60Qx_435 < ((NI64)(((NI64)(L_4 * sizeof(RefArg_0_ref3e1grm1))) + sizeof(RefArg_0_ref3e1grm1)))))) {
      goto X60QL_434;}
    ;
    {
      NB8 X60Qx_436;
      {
        {
          NI64 X60QxX60Qh_1429;
          {
            seq_0_I0tuylb_ans73xenm sX60Qh_1436 = (*s_46);
            {
              if  ((!(sX60Qh_1436.data_0 == NIM_NIL))) {
                {
                  NI64 X60QxX60Qh_1439 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_1436.data_0)));
                  X60QxX60Qh_1429 = X60QxX60Qh_1439;}}
              else {
                {
                  X60QxX60Qh_1429 = IL64(0);}}
              ;
              returnLabelX60Qh_1440: ;}}
          NI64 oldCapX60Qh_1430 = ((NI64)_Qlengc_sdiv64(X60QxX60Qh_1429, sizeof(RefArg_0_ref3e1grm1)));
          NI64 newCapX60Qh_1431 = recalcCap_0_sysvq0asl(oldCapX60Qh_1430, IL64(1));
          NI64 memSizeX60Qh_1432;
          {
            {
              NI64 X60QconstRefTempX60Qh_1443;
              LENGC_OVF_ = __builtin_mul_overflow(newCapX60Qh_1431, sizeof(RefArg_0_ref3e1grm1), &X60QconstRefTempX60Qh_1443);
              memSizeX60Qh_1432 = X60QconstRefTempX60Qh_1443;
              if  (LENGC_OVF_) {
                goto XC2QXB4QctX60Qh_1445;}
              ;
              XC2QXB4QczX60Qh_1444: ;
              if  ((!(((NI64)IL64(4611686018427387903)) < newCapX60Qh_1431))) {
                goto XC2QXB4QceX60Qh_1446;}
              ;
              XC2QXB4QctX60Qh_1445: ;
              {
                memSizeX60Qh_1432 = ((NI64)IL64(9223372036854775807));}
              XC2QXB4QceX60Qh_1446: ;
              returnLabelX60Qh_1447: ;}}
          void* X60QxX60Qh_1433 = realloc_1_sysvq0asl(((void*)((void*)(*s_46).data_0)), memSizeX60Qh_1432);
          RefArg_0_ref3e1grm1* pX60Qh_1434 = ((RefArg_0_ref3e1grm1*)X60QxX60Qh_1433);
          if  (pX60Qh_1434 == NIM_NIL) {
            oomHandler_0_sysvq0asl(memSizeX60Qh_1432);
            X60Qx_436 = NIM_FALSE;}
          else {
            (*s_46).data_0 = pX60Qh_1434;
            X60Qx_436 = NIM_TRUE;}
          ;
          returnLabelX60Qh_1435: ;}}
      if  (X60Qx_436) {
        goto X60QL_434;}
      ;}
    seqFenceExit_0_sysvq0asl(fenced_4);
    {
      {
        nimStrDestroy((*(&elem_10)).str_0);
        {
          seq_0_Iotb7mc_alg6wab0a sX60Qh_1450 = (*(&elem_10)).ints_0;
          {
            if  ((!(sX60Qh_1450.data_0 == NIM_NIL))) {
              {
                NI64 iX60Qh_1451 = IL64(0);
                XC2QXB4QlxX60Qh_1452: ;
                NB8 fencedX60Qh_1453;
                {
                  {
                    fencedX60Qh_1453 = NIM_FALSE;
                    returnLabelX60Qh_1456: ;}}
                dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1450.data_0)));
                seqFenceExit_0_sysvq0asl(fencedX60Qh_1453);}}
            ;
            returnLabelX60Qh_1454: ;}}
        {
          RefArray_0_ref3e1grm1* destX60Qh_1457 = (&(*(&elem_10)).arr_0);
          {
            {
              seq_0_Ijmiee61_con0ljxz8 sX60Qh_1459 = (*destX60Qh_1457).u_0;
              {
                if  ((!(sX60Qh_1459.data_0 == NIM_NIL))) {
                  {
                    NI64 iX60Qh_1460 = IL64(0);
                    XC2QXB4QlxX60Qh_1461: ;
                    NB8 fencedX60Qh_1462;
                    {
                      {
                        fencedX60Qh_1462 = NIM_FALSE;
                        returnLabelX60Qh_1465: ;}}
                    dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1459.data_0)));
                    seqFenceExit_0_sysvq0asl(fencedX60Qh_1462);}}
                ;
                returnLabelX60Qh_1463: ;}}
            {
              seq_0_Iotb7mc_alg6wab0a sX60Qh_1466 = (*destX60Qh_1457).i_0;
              {
                if  ((!(sX60Qh_1466.data_0 == NIM_NIL))) {
                  {
                    NI64 iX60Qh_1467 = IL64(0);
                    XC2QXB4QlxX60Qh_1468: ;
                    NB8 fencedX60Qh_1469;
                    {
                      {
                        fencedX60Qh_1469 = NIM_FALSE;
                        returnLabelX60Qh_1472: ;}}
                    dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1466.data_0)));
                    seqFenceExit_0_sysvq0asl(fencedX60Qh_1469);}}
                ;
                returnLabelX60Qh_1470: ;}}
            {
              seq_0_Izimvvd1_ans73xenm sX60Qh_1473 = (*destX60Qh_1457).f_0;
              {
                if  ((!(sX60Qh_1473.data_0 == NIM_NIL))) {
                  {
                    NI64 iX60Qh_1474 = IL64(0);
                    XC2QXB4QlxX60Qh_1475: ;
                    NB8 fencedX60Qh_1476;
                    {
                      {
                        fencedX60Qh_1476 = NIM_FALSE;
                        returnLabelX60Qh_1479: ;}}
                    dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1473.data_0)));
                    seqFenceExit_0_sysvq0asl(fencedX60Qh_1476);}}
                ;
                returnLabelX60Qh_1477: ;}}
            {
              seq_0_Iotb7mc_alg6wab0a sX60Qh_1480 = (*destX60Qh_1457).shape_0;
              {
                if  ((!(sX60Qh_1480.data_0 == NIM_NIL))) {
                  {
                    NI64 iX60Qh_1481 = IL64(0);
                    XC2QXB4QlxX60Qh_1482: ;
                    NB8 fencedX60Qh_1483;
                    {
                      {
                        fencedX60Qh_1483 = NIM_FALSE;
                        returnLabelX60Qh_1486: ;}}
                    dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1480.data_0)));
                    seqFenceExit_0_sysvq0asl(fencedX60Qh_1483);}}
                ;
                returnLabelX60Qh_1484: ;}}
            nimStrDestroy((*destX60Qh_1457).dtype_0);
            returnLabelX60Qh_1458: ;}}
        nimStrDestroy((*(&elem_10)).kind_0);
        nimStrDestroy((*(&elem_10)).name_0);
        returnLabelX60Qh_1449: ;}}}
  goto X60QL_433;
  X60QL_434: ;
  {
    (*s_46).data_0[L_4] = elem_10;
    NI64* X60Qdesugar_4 = (&(*s_46).len_0);
    (*X60Qdesugar_4) = ((NI64)((*X60Qdesugar_4) + IL64(1)));
    seqFenceExit_0_sysvq0asl(fenced_4);}
  X60QL_433: ;}
static inline void add_0_Iu847e4_ref3e1grm1(seq_0_Ikibori_con0ljxz8* s_49, RefCase_0_ref3e1grm1 elem_11){
  NB8 LENGC_OVF_ = NIM_FALSE;
  NB8 fenced_5;
  {
    {
      fenced_5 = NIM_FALSE;
      returnLabelX60Qh_1488: ;}}
  NI64 L_5 = (*s_49).len_0;
  {
    NI64 X60Qx_439;
    {
      seq_0_Ikibori_con0ljxz8 sX60Qh_1489 = (*s_49);
      {
        if  ((!(sX60Qh_1489.data_0 == NIM_NIL))) {
          {
            NI64 X60QxX60Qh_1492 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_1489.data_0)));
            X60Qx_439 = X60QxX60Qh_1492;}}
        else {
          {
            X60Qx_439 = IL64(0);}}
        ;
        returnLabelX60Qh_1493: ;}}
    if  ((!(X60Qx_439 < ((NI64)(((NI64)(L_5 * sizeof(RefCase_0_ref3e1grm1))) + sizeof(RefCase_0_ref3e1grm1)))))) {
      goto X60QL_438;}
    ;
    {
      NB8 X60Qx_440;
      {
        {
          NI64 X60QxX60Qh_1497;
          {
            seq_0_Ikibori_con0ljxz8 sX60Qh_1504 = (*s_49);
            {
              if  ((!(sX60Qh_1504.data_0 == NIM_NIL))) {
                {
                  NI64 X60QxX60Qh_1507 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_1504.data_0)));
                  X60QxX60Qh_1497 = X60QxX60Qh_1507;}}
              else {
                {
                  X60QxX60Qh_1497 = IL64(0);}}
              ;
              returnLabelX60Qh_1508: ;}}
          NI64 oldCapX60Qh_1498 = ((NI64)_Qlengc_sdiv64(X60QxX60Qh_1497, sizeof(RefCase_0_ref3e1grm1)));
          NI64 newCapX60Qh_1499 = recalcCap_0_sysvq0asl(oldCapX60Qh_1498, IL64(1));
          NI64 memSizeX60Qh_1500;
          {
            {
              NI64 X60QconstRefTempX60Qh_1511;
              LENGC_OVF_ = __builtin_mul_overflow(newCapX60Qh_1499, sizeof(RefCase_0_ref3e1grm1), &X60QconstRefTempX60Qh_1511);
              memSizeX60Qh_1500 = X60QconstRefTempX60Qh_1511;
              if  (LENGC_OVF_) {
                goto XC2QXB4QctX60Qh_1513;}
              ;
              XC2QXB4QczX60Qh_1512: ;
              if  ((!(((NI64)IL64(4611686018427387903)) < newCapX60Qh_1499))) {
                goto XC2QXB4QceX60Qh_1514;}
              ;
              XC2QXB4QctX60Qh_1513: ;
              {
                memSizeX60Qh_1500 = ((NI64)IL64(9223372036854775807));}
              XC2QXB4QceX60Qh_1514: ;
              returnLabelX60Qh_1515: ;}}
          void* X60QxX60Qh_1501 = realloc_1_sysvq0asl(((void*)((void*)(*s_49).data_0)), memSizeX60Qh_1500);
          RefCase_0_ref3e1grm1* pX60Qh_1502 = ((RefCase_0_ref3e1grm1*)X60QxX60Qh_1501);
          if  (pX60Qh_1502 == NIM_NIL) {
            oomHandler_0_sysvq0asl(memSizeX60Qh_1500);
            X60Qx_440 = NIM_FALSE;}
          else {
            (*s_49).data_0 = pX60Qh_1502;
            X60Qx_440 = NIM_TRUE;}
          ;
          returnLabelX60Qh_1503: ;}}
      if  (X60Qx_440) {
        goto X60QL_438;}
      ;}
    seqFenceExit_0_sysvq0asl(fenced_5);
    {
      {
        {
          seq_0_I0tuylb_ans73xenm sX60Qh_1518 = (*(&elem_11)).answers_0;
          {
            if  ((!(sX60Qh_1518.data_0 == NIM_NIL))) {
              {
                NI64 iX60Qh_1519 = IL64(0);
                if  (iX60Qh_1519 < sX60Qh_1518.len_0) {
                  while  (NIM_TRUE) {
                    {
                      {
                        RefArg_0_ref3e1grm1* destX60Qh_1523 = (&sX60Qh_1518.data_0[iX60Qh_1519]);
                        {
                          nimStrDestroy((*destX60Qh_1523).str_0);
                          {
                            seq_0_Iotb7mc_alg6wab0a sX60Qh_1525 = (*destX60Qh_1523).ints_0;
                            {
                              if  ((!(sX60Qh_1525.data_0 == NIM_NIL))) {
                                {
                                  NI64 iX60Qh_1526 = IL64(0);
                                  XC2QXB4QlxX60Qh_1527: ;
                                  NB8 fencedX60Qh_1528 = seqFenceEnter_0_I2hxadg_alg6wab0a();
                                  dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1525.data_0)));
                                  seqFenceExit_0_sysvq0asl(fencedX60Qh_1528);}}
                              ;
                              returnLabelX60Qh_1529: ;}}
                          {
                            RefArray_0_ref3e1grm1* destX60Qh_1530 = (&(*destX60Qh_1523).arr_0);
                            {
                              eQdestroy_1_Ic8bbvt1_con0ljxz8((*destX60Qh_1530).u_0);
                              eQdestroy_1_Iez2nr5_alg6wab0a((*destX60Qh_1530).i_0);
                              eQdestroy_1_Ittbaxj1_ans73xenm((*destX60Qh_1530).f_0);
                              eQdestroy_1_Iez2nr5_alg6wab0a((*destX60Qh_1530).shape_0);
                              nimStrDestroy((*destX60Qh_1530).dtype_0);
                              returnLabelX60Qh_1531: ;}}
                          nimStrDestroy((*destX60Qh_1523).kind_0);
                          nimStrDestroy((*destX60Qh_1523).name_0);
                          returnLabelX60Qh_1524: ;}}
                      iX60Qh_1519 = ((NI64)(iX60Qh_1519 + IL64(1)));}
                    if (!(iX60Qh_1519 < sX60Qh_1518.len_0)) break;}}
                ;
                XC2QXB4QlxX60Qh_1520: ;
                NB8 fencedX60Qh_1521;
                {
                  {
                    fencedX60Qh_1521 = NIM_FALSE;
                    returnLabelX60Qh_1533: ;}}
                dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1518.data_0)));
                seqFenceExit_0_sysvq0asl(fencedX60Qh_1521);}}
            ;
            returnLabelX60Qh_1522: ;}}
        {
          RefArray_0_ref3e1grm1* destX60Qh_1534 = (&(*(&elem_11)).expected_0);
          {
            {
              seq_0_Ijmiee61_con0ljxz8 sX60Qh_1536 = (*destX60Qh_1534).u_0;
              {
                if  ((!(sX60Qh_1536.data_0 == NIM_NIL))) {
                  {
                    NI64 iX60Qh_1537 = IL64(0);
                    XC2QXB4QlxX60Qh_1538: ;
                    NB8 fencedX60Qh_1539;
                    {
                      {
                        fencedX60Qh_1539 = NIM_FALSE;
                        returnLabelX60Qh_1542: ;}}
                    dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1536.data_0)));
                    seqFenceExit_0_sysvq0asl(fencedX60Qh_1539);}}
                ;
                returnLabelX60Qh_1540: ;}}
            {
              seq_0_Iotb7mc_alg6wab0a sX60Qh_1543 = (*destX60Qh_1534).i_0;
              {
                if  ((!(sX60Qh_1543.data_0 == NIM_NIL))) {
                  {
                    NI64 iX60Qh_1544 = IL64(0);
                    XC2QXB4QlxX60Qh_1545: ;
                    NB8 fencedX60Qh_1546;
                    {
                      {
                        fencedX60Qh_1546 = NIM_FALSE;
                        returnLabelX60Qh_1549: ;}}
                    dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1543.data_0)));
                    seqFenceExit_0_sysvq0asl(fencedX60Qh_1546);}}
                ;
                returnLabelX60Qh_1547: ;}}
            {
              seq_0_Izimvvd1_ans73xenm sX60Qh_1550 = (*destX60Qh_1534).f_0;
              {
                if  ((!(sX60Qh_1550.data_0 == NIM_NIL))) {
                  {
                    NI64 iX60Qh_1551 = IL64(0);
                    XC2QXB4QlxX60Qh_1552: ;
                    NB8 fencedX60Qh_1553;
                    {
                      {
                        fencedX60Qh_1553 = NIM_FALSE;
                        returnLabelX60Qh_1556: ;}}
                    dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1550.data_0)));
                    seqFenceExit_0_sysvq0asl(fencedX60Qh_1553);}}
                ;
                returnLabelX60Qh_1554: ;}}
            {
              seq_0_Iotb7mc_alg6wab0a sX60Qh_1557 = (*destX60Qh_1534).shape_0;
              {
                if  ((!(sX60Qh_1557.data_0 == NIM_NIL))) {
                  {
                    NI64 iX60Qh_1558 = IL64(0);
                    XC2QXB4QlxX60Qh_1559: ;
                    NB8 fencedX60Qh_1560;
                    {
                      {
                        fencedX60Qh_1560 = NIM_FALSE;
                        returnLabelX60Qh_1563: ;}}
                    dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1557.data_0)));
                    seqFenceExit_0_sysvq0asl(fencedX60Qh_1560);}}
                ;
                returnLabelX60Qh_1561: ;}}
            nimStrDestroy((*destX60Qh_1534).dtype_0);
            returnLabelX60Qh_1535: ;}}
        {
          seq_0_I0tuylb_ans73xenm sX60Qh_1564 = (*(&elem_11)).args_0;
          {
            if  ((!(sX60Qh_1564.data_0 == NIM_NIL))) {
              {
                NI64 iX60Qh_1565 = IL64(0);
                if  (iX60Qh_1565 < sX60Qh_1564.len_0) {
                  while  (NIM_TRUE) {
                    {
                      {
                        RefArg_0_ref3e1grm1* destX60Qh_1569 = (&sX60Qh_1564.data_0[iX60Qh_1565]);
                        {
                          nimStrDestroy((*destX60Qh_1569).str_0);
                          {
                            seq_0_Iotb7mc_alg6wab0a sX60Qh_1571 = (*destX60Qh_1569).ints_0;
                            {
                              if  ((!(sX60Qh_1571.data_0 == NIM_NIL))) {
                                {
                                  NI64 iX60Qh_1572 = IL64(0);
                                  XC2QXB4QlxX60Qh_1573: ;
                                  NB8 fencedX60Qh_1574 = seqFenceEnter_0_I2hxadg_alg6wab0a();
                                  dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1571.data_0)));
                                  seqFenceExit_0_sysvq0asl(fencedX60Qh_1574);}}
                              ;
                              returnLabelX60Qh_1575: ;}}
                          {
                            RefArray_0_ref3e1grm1* destX60Qh_1576 = (&(*destX60Qh_1569).arr_0);
                            {
                              eQdestroy_1_Ic8bbvt1_con0ljxz8((*destX60Qh_1576).u_0);
                              eQdestroy_1_Iez2nr5_alg6wab0a((*destX60Qh_1576).i_0);
                              eQdestroy_1_Ittbaxj1_ans73xenm((*destX60Qh_1576).f_0);
                              eQdestroy_1_Iez2nr5_alg6wab0a((*destX60Qh_1576).shape_0);
                              nimStrDestroy((*destX60Qh_1576).dtype_0);
                              returnLabelX60Qh_1577: ;}}
                          nimStrDestroy((*destX60Qh_1569).kind_0);
                          nimStrDestroy((*destX60Qh_1569).name_0);
                          returnLabelX60Qh_1570: ;}}
                      iX60Qh_1565 = ((NI64)(iX60Qh_1565 + IL64(1)));}
                    if (!(iX60Qh_1565 < sX60Qh_1564.len_0)) break;}}
                ;
                XC2QXB4QlxX60Qh_1566: ;
                NB8 fencedX60Qh_1567 = seqFenceEnter_0_I5lekq31_ans73xenm();
                dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1564.data_0)));
                seqFenceExit_0_sysvq0asl(fencedX60Qh_1567);}}
            ;
            returnLabelX60Qh_1568: ;}}
        nimStrDestroy((*(&elem_11)).label_0);
        nimStrDestroy((*(&elem_11)).function_0);
        returnLabelX60Qh_1517: ;}}}
  goto X60QL_437;
  X60QL_438: ;
  {
    (*s_49).data_0[L_5] = elem_11;
    NI64* X60Qdesugar_5 = (&(*s_49).len_0);
    (*X60Qdesugar_5) = ((NI64)((*X60Qdesugar_5) + IL64(1)));
    seqFenceExit_0_sysvq0asl(fenced_5);}
  X60QL_437: ;}
static inline NI64* getQ_8_Ii9b88kX60Qbody_0_ref3e1grm1(seq_0_Iotb7mc_alg6wab0a* sX60Qb_55, NI64 iX60Qb_12){
  NI64* result_93;
  result_93 = (&(*sX60Qb_55).data_0[iX60Qb_12]);
  return result_93;}
static inline NF64* getQ_8_IcpmxdmX60Qbody_0_ref3e1grm1(seq_0_Izimvvd1_ans73xenm* sX60Qb_57, NI64 iX60Qb_13){
  NF64* result_97;
  result_97 = (&(*sX60Qb_57).data_0[iX60Qb_13]);
  return result_97;}
static inline NU64* getQ_8_I8n4etsX60Qbody_0_ref3e1grm1(seq_0_Ijmiee61_con0ljxz8* sX60Qb_59, NI64 iX60Qb_15){
  NU64* result_103;
  result_103 = (&(*sX60Qb_59).data_0[iX60Qb_15]);
  return result_103;}
static inline string_0_sysvq0asl* getQ_11_IggvztrX60Qbody_0_ref3e1grm1(openArray_0_Ig73pnk_alg6wab0a xX60Qb_18, NI64 idxX60Qb_6){
  string_0_sysvq0asl* result_132;
  result_132 = (&xX60Qb_18.a_0[idxX60Qb_6]);
  return result_132;}
void eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1(RefArray_0_ref3e1grm1* dest_0){
  {
    seq_0_Ijmiee61_con0ljxz8 sX60Qh_1948 = (*dest_0).u_0;
    {
      if  ((!(sX60Qh_1948.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_1949 = IL64(0);
          XC2QXB4QlxX60Qh_1950: ;
          NB8 fencedX60Qh_1951;
          {
            {
              fencedX60Qh_1951 = NIM_FALSE;
              returnLabelX60Qh_1954: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1948.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_1951);}}
      ;
      returnLabelX60Qh_1952: ;}}
  {
    seq_0_Iotb7mc_alg6wab0a sX60Qh_1955 = (*dest_0).i_0;
    {
      if  ((!(sX60Qh_1955.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_1956 = IL64(0);
          XC2QXB4QlxX60Qh_1957: ;
          NB8 fencedX60Qh_1958;
          {
            {
              fencedX60Qh_1958 = NIM_FALSE;
              returnLabelX60Qh_1961: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1955.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_1958);}}
      ;
      returnLabelX60Qh_1959: ;}}
  {
    seq_0_Izimvvd1_ans73xenm sX60Qh_1962 = (*dest_0).f_0;
    {
      if  ((!(sX60Qh_1962.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_1963 = IL64(0);
          XC2QXB4QlxX60Qh_1964: ;
          NB8 fencedX60Qh_1965;
          {
            {
              fencedX60Qh_1965 = NIM_FALSE;
              returnLabelX60Qh_1968: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1962.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_1965);}}
      ;
      returnLabelX60Qh_1966: ;}}
  {
    seq_0_Iotb7mc_alg6wab0a sX60Qh_1969 = (*dest_0).shape_0;
    {
      if  ((!(sX60Qh_1969.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_1970 = IL64(0);
          XC2QXB4QlxX60Qh_1971: ;
          NB8 fencedX60Qh_1972;
          {
            {
              fencedX60Qh_1972 = NIM_FALSE;
              returnLabelX60Qh_1975: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1969.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_1972);}}
      ;
      returnLabelX60Qh_1973: ;}}
  nimStrDestroy((*dest_0).dtype_0);}
void eQwasmovedQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1(RefArray_0_ref3e1grm1* dest_0){
  nimStrWasMoved((&(*dest_0).dtype_0));
  {
    seq_0_Iotb7mc_alg6wab0a* sX60Qh_1976 = (&(*dest_0).shape_0);
    {
      (*sX60Qh_1976).len_0 = IL64(0);
      (*sX60Qh_1976).data_0 = NIM_NIL;
      returnLabelX60Qh_1977: ;}}
  {
    seq_0_Izimvvd1_ans73xenm* sX60Qh_1978 = (&(*dest_0).f_0);
    {
      (*sX60Qh_1978).len_0 = IL64(0);
      (*sX60Qh_1978).data_0 = NIM_NIL;
      returnLabelX60Qh_1979: ;}}
  {
    seq_0_Iotb7mc_alg6wab0a* sX60Qh_1980 = (&(*dest_0).i_0);
    {
      (*sX60Qh_1980).len_0 = IL64(0);
      (*sX60Qh_1980).data_0 = NIM_NIL;
      returnLabelX60Qh_1981: ;}}
  {
    seq_0_Ijmiee61_con0ljxz8* sX60Qh_1982 = (&(*dest_0).u_0);
    {
      (*sX60Qh_1982).len_0 = IL64(0);
      (*sX60Qh_1982).data_0 = NIM_NIL;
      returnLabelX60Qh_1983: ;}}}
RefArray_0_ref3e1grm1 eQdupQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1(RefArray_0_ref3e1grm1* src_0){
  NB8 LENGC_OVF_ = NIM_FALSE;
  RefArray_0_ref3e1grm1 dest_0;
  string_0_sysvq0asl X60Qx_511 = nimStrDup((*src_0).dtype_0);
  dest_0.dtype_0 = X60Qx_511;
  seq_0_Iotb7mc_alg6wab0a X60Qx_512;
  {
    seq_0_Iotb7mc_alg6wab0a aX60Qh_1984 = (*src_0).shape_0;
    {
      NI64 X60QxX60Qh_1986;
      {
        {
          X60QxX60Qh_1986 = aX60Qh_1984.len_0;
          returnLabelX60Qh_1992: ;}}
      {
        {
          if  (X60QxX60Qh_1986 == IL64(0)) {
            X60Qx_512 = (seq_0_Iotb7mc_alg6wab0a){
              .len_0 = X60QxX60Qh_1986, .data_0 = NIM_NIL}
            ;}
          else {
            NI64 memSizeX60Qh_1995;
            {
              {
                NI64 X60QconstRefTempX60Qh_2001;
                LENGC_OVF_ = __builtin_mul_overflow(X60QxX60Qh_1986, sizeof(NI64), &X60QconstRefTempX60Qh_2001);
                memSizeX60Qh_1995 = X60QconstRefTempX60Qh_2001;
                if  (LENGC_OVF_) {
                  goto XC2QXB4QctX60Qh_2003;}
                ;
                XC2QXB4QczX60Qh_2002: ;
                if  ((!(((NI64)IL64(4611686018427387903)) < X60QxX60Qh_1986))) {
                  goto XC2QXB4QceX60Qh_2004;}
                ;
                XC2QXB4QctX60Qh_2003: ;
                {
                  memSizeX60Qh_1995 = ((NI64)IL64(9223372036854775807));}
                XC2QXB4QceX60Qh_2004: ;
                returnLabelX60Qh_2005: ;}}
            void* X60QxX60Qh_1996 = alloc_1_sysvq0asl(memSizeX60Qh_1995);
            X60Qx_512 = (seq_0_Iotb7mc_alg6wab0a){
              .len_0 = X60QxX60Qh_1986, .data_0 = ((NI64*)X60QxX60Qh_1996)}
            ;
            if  ((!(X60Qx_512.data_0 == NIM_NIL))) {
              string_0_sysvq0asl X60QxX60Qh_1997 = (string_0_sysvq0asl){
                .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
              ;}
            else {
              X60Qx_512.len_0 = IL64(0);
              oomHandler_0_sysvq0asl(memSizeX60Qh_1995);}
            ;}
          ;
          returnLabelX60Qh_1998: ;}}
      NI64 iX60Qh_1987 = IL64(0);
      if  (iX60Qh_1987 < X60Qx_512.len_0) {
        while  (NIM_TRUE) {
          X60Qx_512.data_0[iX60Qh_1987] = aX60Qh_1984.data_0[iX60Qh_1987];
          iX60Qh_1987 = ((NI64)(iX60Qh_1987 + IL64(1)));
          if (!(iX60Qh_1987 < X60Qx_512.len_0)) break;}}
      ;
      XC2QXB4QlxX60Qh_1988: ;
      returnLabelX60Qh_1989: ;}}
  dest_0.shape_0 = X60Qx_512;
  seq_0_Izimvvd1_ans73xenm X60Qx_513;
  {
    seq_0_Izimvvd1_ans73xenm aX60Qh_2006 = (*src_0).f_0;
    {
      NI64 X60QxX60Qh_2008;
      {
        {
          X60QxX60Qh_2008 = aX60Qh_2006.len_0;
          returnLabelX60Qh_2014: ;}}
      {
        {
          if  (X60QxX60Qh_2008 == IL64(0)) {
            X60Qx_513 = (seq_0_Izimvvd1_ans73xenm){
              .len_0 = X60QxX60Qh_2008, .data_0 = NIM_NIL}
            ;}
          else {
            NI64 memSizeX60Qh_2017;
            {
              {
                NI64 X60QconstRefTempX60Qh_2023;
                LENGC_OVF_ = __builtin_mul_overflow(X60QxX60Qh_2008, sizeof(NF64), &X60QconstRefTempX60Qh_2023);
                memSizeX60Qh_2017 = X60QconstRefTempX60Qh_2023;
                if  (LENGC_OVF_) {
                  goto XC2QXB4QctX60Qh_2025;}
                ;
                XC2QXB4QczX60Qh_2024: ;
                if  ((!(((NI64)IL64(4611686018427387903)) < X60QxX60Qh_2008))) {
                  goto XC2QXB4QceX60Qh_2026;}
                ;
                XC2QXB4QctX60Qh_2025: ;
                {
                  memSizeX60Qh_2017 = ((NI64)IL64(9223372036854775807));}
                XC2QXB4QceX60Qh_2026: ;
                returnLabelX60Qh_2027: ;}}
            void* X60QxX60Qh_2018 = alloc_1_sysvq0asl(memSizeX60Qh_2017);
            X60Qx_513 = (seq_0_Izimvvd1_ans73xenm){
              .len_0 = X60QxX60Qh_2008, .data_0 = ((NF64*)X60QxX60Qh_2018)}
            ;
            if  ((!(X60Qx_513.data_0 == NIM_NIL))) {
              string_0_sysvq0asl X60QxX60Qh_2019 = (string_0_sysvq0asl){
                .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
              ;}
            else {
              X60Qx_513.len_0 = IL64(0);
              oomHandler_0_sysvq0asl(memSizeX60Qh_2017);}
            ;}
          ;
          returnLabelX60Qh_2020: ;}}
      NI64 iX60Qh_2009 = IL64(0);
      if  (iX60Qh_2009 < X60Qx_513.len_0) {
        while  (NIM_TRUE) {
          X60Qx_513.data_0[iX60Qh_2009] = aX60Qh_2006.data_0[iX60Qh_2009];
          iX60Qh_2009 = ((NI64)(iX60Qh_2009 + IL64(1)));
          if (!(iX60Qh_2009 < X60Qx_513.len_0)) break;}}
      ;
      XC2QXB4QlxX60Qh_2010: ;
      returnLabelX60Qh_2011: ;}}
  dest_0.f_0 = X60Qx_513;
  seq_0_Iotb7mc_alg6wab0a X60Qx_514;
  {
    seq_0_Iotb7mc_alg6wab0a aX60Qh_2028 = (*src_0).i_0;
    {
      NI64 X60QxX60Qh_2030;
      {
        {
          X60QxX60Qh_2030 = aX60Qh_2028.len_0;
          returnLabelX60Qh_2036: ;}}
      {
        {
          if  (X60QxX60Qh_2030 == IL64(0)) {
            X60Qx_514 = (seq_0_Iotb7mc_alg6wab0a){
              .len_0 = X60QxX60Qh_2030, .data_0 = NIM_NIL}
            ;}
          else {
            NI64 memSizeX60Qh_2039;
            {
              {
                NI64 X60QconstRefTempX60Qh_2045;
                LENGC_OVF_ = __builtin_mul_overflow(X60QxX60Qh_2030, sizeof(NI64), &X60QconstRefTempX60Qh_2045);
                memSizeX60Qh_2039 = X60QconstRefTempX60Qh_2045;
                if  (LENGC_OVF_) {
                  goto XC2QXB4QctX60Qh_2047;}
                ;
                XC2QXB4QczX60Qh_2046: ;
                if  ((!(((NI64)IL64(4611686018427387903)) < X60QxX60Qh_2030))) {
                  goto XC2QXB4QceX60Qh_2048;}
                ;
                XC2QXB4QctX60Qh_2047: ;
                {
                  memSizeX60Qh_2039 = ((NI64)IL64(9223372036854775807));}
                XC2QXB4QceX60Qh_2048: ;
                returnLabelX60Qh_2049: ;}}
            void* X60QxX60Qh_2040 = alloc_1_sysvq0asl(memSizeX60Qh_2039);
            X60Qx_514 = (seq_0_Iotb7mc_alg6wab0a){
              .len_0 = X60QxX60Qh_2030, .data_0 = ((NI64*)X60QxX60Qh_2040)}
            ;
            if  ((!(X60Qx_514.data_0 == NIM_NIL))) {
              string_0_sysvq0asl X60QxX60Qh_2041 = (string_0_sysvq0asl){
                .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
              ;}
            else {
              X60Qx_514.len_0 = IL64(0);
              oomHandler_0_sysvq0asl(memSizeX60Qh_2039);}
            ;}
          ;
          returnLabelX60Qh_2042: ;}}
      NI64 iX60Qh_2031 = IL64(0);
      if  (iX60Qh_2031 < X60Qx_514.len_0) {
        while  (NIM_TRUE) {
          X60Qx_514.data_0[iX60Qh_2031] = aX60Qh_2028.data_0[iX60Qh_2031];
          iX60Qh_2031 = ((NI64)(iX60Qh_2031 + IL64(1)));
          if (!(iX60Qh_2031 < X60Qx_514.len_0)) break;}}
      ;
      XC2QXB4QlxX60Qh_2032: ;
      returnLabelX60Qh_2033: ;}}
  dest_0.i_0 = X60Qx_514;
  seq_0_Ijmiee61_con0ljxz8 X60Qx_515;
  {
    seq_0_Ijmiee61_con0ljxz8 aX60Qh_2050 = (*src_0).u_0;
    {
      NI64 X60QxX60Qh_2052;
      {
        {
          X60QxX60Qh_2052 = aX60Qh_2050.len_0;
          returnLabelX60Qh_2058: ;}}
      {
        {
          if  (X60QxX60Qh_2052 == IL64(0)) {
            X60Qx_515 = (seq_0_Ijmiee61_con0ljxz8){
              .len_0 = X60QxX60Qh_2052, .data_0 = NIM_NIL}
            ;}
          else {
            NI64 memSizeX60Qh_2061;
            {
              {
                NI64 X60QconstRefTempX60Qh_2067;
                LENGC_OVF_ = __builtin_mul_overflow(X60QxX60Qh_2052, sizeof(NU64), &X60QconstRefTempX60Qh_2067);
                memSizeX60Qh_2061 = X60QconstRefTempX60Qh_2067;
                if  (LENGC_OVF_) {
                  goto XC2QXB4QctX60Qh_2069;}
                ;
                XC2QXB4QczX60Qh_2068: ;
                if  ((!(((NI64)IL64(4611686018427387903)) < X60QxX60Qh_2052))) {
                  goto XC2QXB4QceX60Qh_2070;}
                ;
                XC2QXB4QctX60Qh_2069: ;
                {
                  memSizeX60Qh_2061 = ((NI64)IL64(9223372036854775807));}
                XC2QXB4QceX60Qh_2070: ;
                returnLabelX60Qh_2071: ;}}
            void* X60QxX60Qh_2062 = alloc_1_sysvq0asl(memSizeX60Qh_2061);
            X60Qx_515 = (seq_0_Ijmiee61_con0ljxz8){
              .len_0 = X60QxX60Qh_2052, .data_0 = ((NU64*)X60QxX60Qh_2062)}
            ;
            if  ((!(X60Qx_515.data_0 == NIM_NIL))) {
              string_0_sysvq0asl X60QxX60Qh_2063 = (string_0_sysvq0asl){
                .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
              ;}
            else {
              X60Qx_515.len_0 = IL64(0);
              oomHandler_0_sysvq0asl(memSizeX60Qh_2061);}
            ;}
          ;
          returnLabelX60Qh_2064: ;}}
      NI64 iX60Qh_2053 = IL64(0);
      if  (iX60Qh_2053 < X60Qx_515.len_0) {
        while  (NIM_TRUE) {
          X60Qx_515.data_0[iX60Qh_2053] = aX60Qh_2050.data_0[iX60Qh_2053];
          iX60Qh_2053 = ((NI64)(iX60Qh_2053 + IL64(1)));
          if (!(iX60Qh_2053 < X60Qx_515.len_0)) break;}}
      ;
      XC2QXB4QlxX60Qh_2054: ;
      returnLabelX60Qh_2055: ;}}
  dest_0.u_0 = X60Qx_515;
  return dest_0;}
void eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1(RefArg_0_ref3e1grm1* dest_0){
  nimStrDestroy((*dest_0).str_0);
  {
    seq_0_Iotb7mc_alg6wab0a sX60Qh_2144 = (*dest_0).ints_0;
    {
      if  ((!(sX60Qh_2144.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_2145 = IL64(0);
          XC2QXB4QlxX60Qh_2146: ;
          NB8 fencedX60Qh_2147;
          {
            {
              fencedX60Qh_2147 = NIM_FALSE;
              returnLabelX60Qh_2150: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_2144.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_2147);}}
      ;
      returnLabelX60Qh_2148: ;}}
  {
    RefArray_0_ref3e1grm1* destX60Qh_2151 = (&(*dest_0).arr_0);
    {
      {
        seq_0_Ijmiee61_con0ljxz8 sX60Qh_2153 = (*destX60Qh_2151).u_0;
        {
          if  ((!(sX60Qh_2153.data_0 == NIM_NIL))) {
            {
              NI64 iX60Qh_2154 = IL64(0);
              XC2QXB4QlxX60Qh_2155: ;
              NB8 fencedX60Qh_2156;
              {
                {
                  fencedX60Qh_2156 = NIM_FALSE;
                  returnLabelX60Qh_2159: ;}}
              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_2153.data_0)));
              seqFenceExit_0_sysvq0asl(fencedX60Qh_2156);}}
          ;
          returnLabelX60Qh_2157: ;}}
      {
        seq_0_Iotb7mc_alg6wab0a sX60Qh_2160 = (*destX60Qh_2151).i_0;
        {
          if  ((!(sX60Qh_2160.data_0 == NIM_NIL))) {
            {
              NI64 iX60Qh_2161 = IL64(0);
              XC2QXB4QlxX60Qh_2162: ;
              NB8 fencedX60Qh_2163;
              {
                {
                  fencedX60Qh_2163 = NIM_FALSE;
                  returnLabelX60Qh_2166: ;}}
              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_2160.data_0)));
              seqFenceExit_0_sysvq0asl(fencedX60Qh_2163);}}
          ;
          returnLabelX60Qh_2164: ;}}
      {
        seq_0_Izimvvd1_ans73xenm sX60Qh_2167 = (*destX60Qh_2151).f_0;
        {
          if  ((!(sX60Qh_2167.data_0 == NIM_NIL))) {
            {
              NI64 iX60Qh_2168 = IL64(0);
              XC2QXB4QlxX60Qh_2169: ;
              NB8 fencedX60Qh_2170;
              {
                {
                  fencedX60Qh_2170 = NIM_FALSE;
                  returnLabelX60Qh_2173: ;}}
              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_2167.data_0)));
              seqFenceExit_0_sysvq0asl(fencedX60Qh_2170);}}
          ;
          returnLabelX60Qh_2171: ;}}
      {
        seq_0_Iotb7mc_alg6wab0a sX60Qh_2174 = (*destX60Qh_2151).shape_0;
        {
          if  ((!(sX60Qh_2174.data_0 == NIM_NIL))) {
            {
              NI64 iX60Qh_2175 = IL64(0);
              XC2QXB4QlxX60Qh_2176: ;
              NB8 fencedX60Qh_2177;
              {
                {
                  fencedX60Qh_2177 = NIM_FALSE;
                  returnLabelX60Qh_2180: ;}}
              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_2174.data_0)));
              seqFenceExit_0_sysvq0asl(fencedX60Qh_2177);}}
          ;
          returnLabelX60Qh_2178: ;}}
      nimStrDestroy((*destX60Qh_2151).dtype_0);
      returnLabelX60Qh_2152: ;}}
  nimStrDestroy((*dest_0).kind_0);
  nimStrDestroy((*dest_0).name_0);}
void eQwasmovedQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1(RefArg_0_ref3e1grm1* dest_0){
  nimStrWasMoved((&(*dest_0).name_0));
  nimStrWasMoved((&(*dest_0).kind_0));
  {
    RefArray_0_ref3e1grm1* destX60Qh_2181 = (&(*dest_0).arr_0);
    {
      nimStrWasMoved((&(*destX60Qh_2181).dtype_0));
      {
        seq_0_Iotb7mc_alg6wab0a* sX60Qh_2183 = (&(*destX60Qh_2181).shape_0);
        {
          (*sX60Qh_2183).len_0 = IL64(0);
          (*sX60Qh_2183).data_0 = NIM_NIL;
          returnLabelX60Qh_2184: ;}}
      {
        seq_0_Izimvvd1_ans73xenm* sX60Qh_2185 = (&(*destX60Qh_2181).f_0);
        {
          (*sX60Qh_2185).len_0 = IL64(0);
          (*sX60Qh_2185).data_0 = NIM_NIL;
          returnLabelX60Qh_2186: ;}}
      {
        seq_0_Iotb7mc_alg6wab0a* sX60Qh_2187 = (&(*destX60Qh_2181).i_0);
        {
          (*sX60Qh_2187).len_0 = IL64(0);
          (*sX60Qh_2187).data_0 = NIM_NIL;
          returnLabelX60Qh_2188: ;}}
      {
        seq_0_Ijmiee61_con0ljxz8* sX60Qh_2189 = (&(*destX60Qh_2181).u_0);
        {
          (*sX60Qh_2189).len_0 = IL64(0);
          (*sX60Qh_2189).data_0 = NIM_NIL;
          returnLabelX60Qh_2190: ;}}
      returnLabelX60Qh_2182: ;}}
  {
    seq_0_Iotb7mc_alg6wab0a* sX60Qh_2191 = (&(*dest_0).ints_0);
    {
      (*sX60Qh_2191).len_0 = IL64(0);
      (*sX60Qh_2191).data_0 = NIM_NIL;
      returnLabelX60Qh_2192: ;}}
  nimStrWasMoved((&(*dest_0).str_0));}
RefArg_0_ref3e1grm1 eQdupQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1(RefArg_0_ref3e1grm1* src_0){
  RefArg_0_ref3e1grm1 dest_0;
  string_0_sysvq0asl X60Qx_516 = nimStrDup((*src_0).name_0);
  dest_0.name_0 = X60Qx_516;
  string_0_sysvq0asl X60Qx_517 = nimStrDup((*src_0).kind_0);
  dest_0.kind_0 = X60Qx_517;
  RefArray_0_ref3e1grm1 X60Qx_518 = eQdupQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&(*src_0).arr_0));
  dest_0.arr_0 = X60Qx_518;
  dest_0.intValue_0 = (*src_0).intValue_0;
  dest_0.floatValue_0 = (*src_0).floatValue_0;
  dest_0.imagValue_0 = (*src_0).imagValue_0;
  dest_0.boolValue_0 = (*src_0).boolValue_0;
  seq_0_Iotb7mc_alg6wab0a X60Qx_519 = eQdup_1_Is27omc_alg6wab0a((*src_0).ints_0);
  dest_0.ints_0 = X60Qx_519;
  string_0_sysvq0asl X60Qx_520 = nimStrDup((*src_0).str_0);
  dest_0.str_0 = X60Qx_520;
  return dest_0;}
void eQdestroyQ_SX52efX43aseX2e0X2eref3e1grm1_0_ref3e1grm1(RefCase_0_ref3e1grm1* dest_0){
  {
    seq_0_I0tuylb_ans73xenm sX60Qh_2300 = (*dest_0).answers_0;
    {
      if  ((!(sX60Qh_2300.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_2301 = IL64(0);
          if  (iX60Qh_2301 < sX60Qh_2300.len_0) {
            while  (NIM_TRUE) {
              {
                {
                  RefArg_0_ref3e1grm1* destX60Qh_2305 = (&sX60Qh_2300.data_0[iX60Qh_2301]);
                  {
                    nimStrDestroy((*destX60Qh_2305).str_0);
                    {
                      seq_0_Iotb7mc_alg6wab0a sX60Qh_2307 = (*destX60Qh_2305).ints_0;
                      {
                        if  ((!(sX60Qh_2307.data_0 == NIM_NIL))) {
                          {
                            NI64 iX60Qh_2308 = IL64(0);
                            XC2QXB4QlxX60Qh_2309: ;
                            NB8 fencedX60Qh_2310;
                            {
                              {
                                fencedX60Qh_2310 = NIM_FALSE;
                                returnLabelX60Qh_2313: ;}}
                            dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_2307.data_0)));
                            seqFenceExit_0_sysvq0asl(fencedX60Qh_2310);}}
                        ;
                        returnLabelX60Qh_2311: ;}}
                    {
                      RefArray_0_ref3e1grm1* destX60Qh_2314 = (&(*destX60Qh_2305).arr_0);
                      {
                        {
                          seq_0_Ijmiee61_con0ljxz8 sX60Qh_2316 = (*destX60Qh_2314).u_0;
                          {
                            if  ((!(sX60Qh_2316.data_0 == NIM_NIL))) {
                              {
                                NI64 iX60Qh_2317 = IL64(0);
                                XC2QXB4QlxX60Qh_2318: ;
                                NB8 fencedX60Qh_2319 = seqFenceEnter_0_I8pgwck_con0ljxz8();
                                dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_2316.data_0)));
                                seqFenceExit_0_sysvq0asl(fencedX60Qh_2319);}}
                            ;
                            returnLabelX60Qh_2320: ;}}
                        {
                          seq_0_Iotb7mc_alg6wab0a sX60Qh_2321 = (*destX60Qh_2314).i_0;
                          {
                            if  ((!(sX60Qh_2321.data_0 == NIM_NIL))) {
                              {
                                NI64 iX60Qh_2322 = IL64(0);
                                XC2QXB4QlxX60Qh_2323: ;
                                NB8 fencedX60Qh_2324 = seqFenceEnter_0_I2hxadg_alg6wab0a();
                                dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_2321.data_0)));
                                seqFenceExit_0_sysvq0asl(fencedX60Qh_2324);}}
                            ;
                            returnLabelX60Qh_2325: ;}}
                        {
                          seq_0_Izimvvd1_ans73xenm sX60Qh_2326 = (*destX60Qh_2314).f_0;
                          {
                            if  ((!(sX60Qh_2326.data_0 == NIM_NIL))) {
                              {
                                NI64 iX60Qh_2327 = IL64(0);
                                XC2QXB4QlxX60Qh_2328: ;
                                NB8 fencedX60Qh_2329 = seqFenceEnter_0_Itfcbe51_ans73xenm();
                                dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_2326.data_0)));
                                seqFenceExit_0_sysvq0asl(fencedX60Qh_2329);}}
                            ;
                            returnLabelX60Qh_2330: ;}}
                        {
                          seq_0_Iotb7mc_alg6wab0a sX60Qh_2331 = (*destX60Qh_2314).shape_0;
                          {
                            if  ((!(sX60Qh_2331.data_0 == NIM_NIL))) {
                              {
                                NI64 iX60Qh_2332 = IL64(0);
                                XC2QXB4QlxX60Qh_2333: ;
                                NB8 fencedX60Qh_2334 = seqFenceEnter_0_I2hxadg_alg6wab0a();
                                dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_2331.data_0)));
                                seqFenceExit_0_sysvq0asl(fencedX60Qh_2334);}}
                            ;
                            returnLabelX60Qh_2335: ;}}
                        nimStrDestroy((*destX60Qh_2314).dtype_0);
                        returnLabelX60Qh_2315: ;}}
                    nimStrDestroy((*destX60Qh_2305).kind_0);
                    nimStrDestroy((*destX60Qh_2305).name_0);
                    returnLabelX60Qh_2306: ;}}
                iX60Qh_2301 = ((NI64)(iX60Qh_2301 + IL64(1)));}
              if (!(iX60Qh_2301 < sX60Qh_2300.len_0)) break;}}
          ;
          XC2QXB4QlxX60Qh_2302: ;
          NB8 fencedX60Qh_2303;
          {
            {
              fencedX60Qh_2303 = NIM_FALSE;
              returnLabelX60Qh_2337: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_2300.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_2303);}}
      ;
      returnLabelX60Qh_2304: ;}}
  {
    RefArray_0_ref3e1grm1* destX60Qh_2338 = (&(*dest_0).expected_0);
    {
      {
        seq_0_Ijmiee61_con0ljxz8 sX60Qh_2340 = (*destX60Qh_2338).u_0;
        {
          if  ((!(sX60Qh_2340.data_0 == NIM_NIL))) {
            {
              NI64 iX60Qh_2341 = IL64(0);
              XC2QXB4QlxX60Qh_2342: ;
              NB8 fencedX60Qh_2343;
              {
                {
                  fencedX60Qh_2343 = NIM_FALSE;
                  returnLabelX60Qh_2346: ;}}
              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_2340.data_0)));
              seqFenceExit_0_sysvq0asl(fencedX60Qh_2343);}}
          ;
          returnLabelX60Qh_2344: ;}}
      {
        seq_0_Iotb7mc_alg6wab0a sX60Qh_2347 = (*destX60Qh_2338).i_0;
        {
          if  ((!(sX60Qh_2347.data_0 == NIM_NIL))) {
            {
              NI64 iX60Qh_2348 = IL64(0);
              XC2QXB4QlxX60Qh_2349: ;
              NB8 fencedX60Qh_2350;
              {
                {
                  fencedX60Qh_2350 = NIM_FALSE;
                  returnLabelX60Qh_2353: ;}}
              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_2347.data_0)));
              seqFenceExit_0_sysvq0asl(fencedX60Qh_2350);}}
          ;
          returnLabelX60Qh_2351: ;}}
      {
        seq_0_Izimvvd1_ans73xenm sX60Qh_2354 = (*destX60Qh_2338).f_0;
        {
          if  ((!(sX60Qh_2354.data_0 == NIM_NIL))) {
            {
              NI64 iX60Qh_2355 = IL64(0);
              XC2QXB4QlxX60Qh_2356: ;
              NB8 fencedX60Qh_2357;
              {
                {
                  fencedX60Qh_2357 = NIM_FALSE;
                  returnLabelX60Qh_2360: ;}}
              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_2354.data_0)));
              seqFenceExit_0_sysvq0asl(fencedX60Qh_2357);}}
          ;
          returnLabelX60Qh_2358: ;}}
      {
        seq_0_Iotb7mc_alg6wab0a sX60Qh_2361 = (*destX60Qh_2338).shape_0;
        {
          if  ((!(sX60Qh_2361.data_0 == NIM_NIL))) {
            {
              NI64 iX60Qh_2362 = IL64(0);
              XC2QXB4QlxX60Qh_2363: ;
              NB8 fencedX60Qh_2364;
              {
                {
                  fencedX60Qh_2364 = NIM_FALSE;
                  returnLabelX60Qh_2367: ;}}
              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_2361.data_0)));
              seqFenceExit_0_sysvq0asl(fencedX60Qh_2364);}}
          ;
          returnLabelX60Qh_2365: ;}}
      nimStrDestroy((*destX60Qh_2338).dtype_0);
      returnLabelX60Qh_2339: ;}}
  {
    seq_0_I0tuylb_ans73xenm sX60Qh_2368 = (*dest_0).args_0;
    {
      if  ((!(sX60Qh_2368.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_2369 = IL64(0);
          if  (iX60Qh_2369 < sX60Qh_2368.len_0) {
            while  (NIM_TRUE) {
              {
                {
                  RefArg_0_ref3e1grm1* destX60Qh_2373 = (&sX60Qh_2368.data_0[iX60Qh_2369]);
                  {
                    nimStrDestroy((*destX60Qh_2373).str_0);
                    {
                      seq_0_Iotb7mc_alg6wab0a sX60Qh_2375 = (*destX60Qh_2373).ints_0;
                      {
                        if  ((!(sX60Qh_2375.data_0 == NIM_NIL))) {
                          {
                            NI64 iX60Qh_2376 = IL64(0);
                            XC2QXB4QlxX60Qh_2377: ;
                            NB8 fencedX60Qh_2378;
                            {
                              {
                                fencedX60Qh_2378 = NIM_FALSE;
                                returnLabelX60Qh_2381: ;}}
                            dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_2375.data_0)));
                            seqFenceExit_0_sysvq0asl(fencedX60Qh_2378);}}
                        ;
                        returnLabelX60Qh_2379: ;}}
                    {
                      RefArray_0_ref3e1grm1* destX60Qh_2382 = (&(*destX60Qh_2373).arr_0);
                      {
                        {
                          seq_0_Ijmiee61_con0ljxz8 sX60Qh_2384 = (*destX60Qh_2382).u_0;
                          {
                            if  ((!(sX60Qh_2384.data_0 == NIM_NIL))) {
                              {
                                NI64 iX60Qh_2385 = IL64(0);
                                XC2QXB4QlxX60Qh_2386: ;
                                NB8 fencedX60Qh_2387 = seqFenceEnter_0_I8pgwck_con0ljxz8();
                                dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_2384.data_0)));
                                seqFenceExit_0_sysvq0asl(fencedX60Qh_2387);}}
                            ;
                            returnLabelX60Qh_2388: ;}}
                        {
                          seq_0_Iotb7mc_alg6wab0a sX60Qh_2389 = (*destX60Qh_2382).i_0;
                          {
                            if  ((!(sX60Qh_2389.data_0 == NIM_NIL))) {
                              {
                                NI64 iX60Qh_2390 = IL64(0);
                                XC2QXB4QlxX60Qh_2391: ;
                                NB8 fencedX60Qh_2392 = seqFenceEnter_0_I2hxadg_alg6wab0a();
                                dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_2389.data_0)));
                                seqFenceExit_0_sysvq0asl(fencedX60Qh_2392);}}
                            ;
                            returnLabelX60Qh_2393: ;}}
                        eQdestroy_1_Ittbaxj1_ans73xenm((*destX60Qh_2382).f_0);
                        eQdestroy_1_Iez2nr5_alg6wab0a((*destX60Qh_2382).shape_0);
                        nimStrDestroy((*destX60Qh_2382).dtype_0);
                        returnLabelX60Qh_2383: ;}}
                    nimStrDestroy((*destX60Qh_2373).kind_0);
                    nimStrDestroy((*destX60Qh_2373).name_0);
                    returnLabelX60Qh_2374: ;}}
                iX60Qh_2369 = ((NI64)(iX60Qh_2369 + IL64(1)));}
              if (!(iX60Qh_2369 < sX60Qh_2368.len_0)) break;}}
          ;
          XC2QXB4QlxX60Qh_2370: ;
          NB8 fencedX60Qh_2371;
          {
            {
              fencedX60Qh_2371 = NIM_FALSE;
              returnLabelX60Qh_2395: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_2368.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_2371);}}
      ;
      returnLabelX60Qh_2372: ;}}
  nimStrDestroy((*dest_0).label_0);
  nimStrDestroy((*dest_0).function_0);}
void eQwasmovedQ_SX52efX43aseX2e0X2eref3e1grm1_0_ref3e1grm1(RefCase_0_ref3e1grm1* dest_0){
  nimStrWasMoved((&(*dest_0).function_0));
  nimStrWasMoved((&(*dest_0).label_0));
  {
    seq_0_I0tuylb_ans73xenm* sX60Qh_2396 = (&(*dest_0).args_0);
    {
      (*sX60Qh_2396).len_0 = IL64(0);
      (*sX60Qh_2396).data_0 = NIM_NIL;
      returnLabelX60Qh_2397: ;}}
  {
    RefArray_0_ref3e1grm1* destX60Qh_2398 = (&(*dest_0).expected_0);
    {
      nimStrWasMoved((&(*destX60Qh_2398).dtype_0));
      {
        seq_0_Iotb7mc_alg6wab0a* sX60Qh_2400 = (&(*destX60Qh_2398).shape_0);
        {
          (*sX60Qh_2400).len_0 = IL64(0);
          (*sX60Qh_2400).data_0 = NIM_NIL;
          returnLabelX60Qh_2401: ;}}
      {
        seq_0_Izimvvd1_ans73xenm* sX60Qh_2402 = (&(*destX60Qh_2398).f_0);
        {
          (*sX60Qh_2402).len_0 = IL64(0);
          (*sX60Qh_2402).data_0 = NIM_NIL;
          returnLabelX60Qh_2403: ;}}
      {
        seq_0_Iotb7mc_alg6wab0a* sX60Qh_2404 = (&(*destX60Qh_2398).i_0);
        {
          (*sX60Qh_2404).len_0 = IL64(0);
          (*sX60Qh_2404).data_0 = NIM_NIL;
          returnLabelX60Qh_2405: ;}}
      {
        seq_0_Ijmiee61_con0ljxz8* sX60Qh_2406 = (&(*destX60Qh_2398).u_0);
        {
          (*sX60Qh_2406).len_0 = IL64(0);
          (*sX60Qh_2406).data_0 = NIM_NIL;
          returnLabelX60Qh_2407: ;}}
      returnLabelX60Qh_2399: ;}}
  {
    seq_0_I0tuylb_ans73xenm* sX60Qh_2408 = (&(*dest_0).answers_0);
    {
      (*sX60Qh_2408).len_0 = IL64(0);
      (*sX60Qh_2408).data_0 = NIM_NIL;
      returnLabelX60Qh_2409: ;}}}
RefCase_0_ref3e1grm1 eQdupQ_SX52efX43aseX2e0X2eref3e1grm1_0_ref3e1grm1(RefCase_0_ref3e1grm1* src_0){
  RefCase_0_ref3e1grm1 dest_0;
  string_0_sysvq0asl X60Qx_521 = nimStrDup((*src_0).function_0);
  dest_0.function_0 = X60Qx_521;
  string_0_sysvq0asl X60Qx_522 = nimStrDup((*src_0).label_0);
  dest_0.label_0 = X60Qx_522;
  dest_0.tol_0 = (*src_0).tol_0;
  dest_0.whole_0 = (*src_0).whole_0;
  dest_0.signal_0 = (*src_0).signal_0;
  seq_0_I0tuylb_ans73xenm X60Qx_523 = eQdup_1_Iagbclt_ans73xenm((*src_0).args_0);
  dest_0.args_0 = X60Qx_523;
  RefArray_0_ref3e1grm1 X60Qx_524 = eQdupQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&(*src_0).expected_0));
  dest_0.expected_0 = X60Qx_524;
  seq_0_I0tuylb_ans73xenm X60Qx_525 = eQdup_1_Iagbclt_ans73xenm((*src_0).answers_0);
  dest_0.answers_0 = X60Qx_525;
  return dest_0;}
void eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1(RefFile_0_ref3e1grm1* dest_0){
  {
    seq_0_Ixdx2fh1_alg6wab0a sX60Qh_2548 = (*dest_0).problems_0;
    {
      if  ((!(sX60Qh_2548.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_2549 = IL64(0);
          if  (iX60Qh_2549 < sX60Qh_2548.len_0) {
            while  (NIM_TRUE) {
              {
                nimStrDestroy(sX60Qh_2548.data_0[iX60Qh_2549]);
                iX60Qh_2549 = ((NI64)(iX60Qh_2549 + IL64(1)));}
              if (!(iX60Qh_2549 < sX60Qh_2548.len_0)) break;}}
          ;
          XC2QXB4QlxX60Qh_2550: ;
          NB8 fencedX60Qh_2551;
          {
            {
              fencedX60Qh_2551 = NIM_FALSE;
              returnLabelX60Qh_2554: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_2548.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_2551);}}
      ;
      returnLabelX60Qh_2552: ;}}
  {
    seq_0_Ikibori_con0ljxz8 sX60Qh_2555 = (*dest_0).cases_0;
    {
      if  ((!(sX60Qh_2555.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_2556 = IL64(0);
          if  (iX60Qh_2556 < sX60Qh_2555.len_0) {
            while  (NIM_TRUE) {
              {
                {
                  RefCase_0_ref3e1grm1* destX60Qh_2560 = (&sX60Qh_2555.data_0[iX60Qh_2556]);
                  {
                    {
                      seq_0_I0tuylb_ans73xenm sX60Qh_2562 = (*destX60Qh_2560).answers_0;
                      {
                        if  ((!(sX60Qh_2562.data_0 == NIM_NIL))) {
                          {
                            NI64 iX60Qh_2563 = IL64(0);
                            if  (iX60Qh_2563 < sX60Qh_2562.len_0) {
                              while  (NIM_TRUE) {
                                {
                                  {
                                    RefArg_0_ref3e1grm1* destX60Qh_2567 = (&sX60Qh_2562.data_0[iX60Qh_2563]);
                                    {
                                      nimStrDestroy((*destX60Qh_2567).str_0);
                                      eQdestroy_1_Iez2nr5_alg6wab0a((*destX60Qh_2567).ints_0);
                                      eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&(*destX60Qh_2567).arr_0));
                                      nimStrDestroy((*destX60Qh_2567).kind_0);
                                      nimStrDestroy((*destX60Qh_2567).name_0);
                                      returnLabelX60Qh_2568: ;}}
                                  iX60Qh_2563 = ((NI64)(iX60Qh_2563 + IL64(1)));}
                                if (!(iX60Qh_2563 < sX60Qh_2562.len_0)) break;}}
                            ;
                            XC2QXB4QlxX60Qh_2564: ;
                            NB8 fencedX60Qh_2565;
                            {
                              {
                                fencedX60Qh_2565 = NIM_FALSE;
                                returnLabelX60Qh_2570: ;}}
                            dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_2562.data_0)));
                            seqFenceExit_0_sysvq0asl(fencedX60Qh_2565);}}
                        ;
                        returnLabelX60Qh_2566: ;}}
                    {
                      RefArray_0_ref3e1grm1* destX60Qh_2571 = (&(*destX60Qh_2560).expected_0);
                      {
                        {
                          seq_0_Ijmiee61_con0ljxz8 sX60Qh_2573 = (*destX60Qh_2571).u_0;
                          {
                            if  ((!(sX60Qh_2573.data_0 == NIM_NIL))) {
                              {
                                NI64 iX60Qh_2574 = IL64(0);
                                XC2QXB4QlxX60Qh_2575: ;
                                NB8 fencedX60Qh_2576 = seqFenceEnter_0_I8pgwck_con0ljxz8();
                                dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_2573.data_0)));
                                seqFenceExit_0_sysvq0asl(fencedX60Qh_2576);}}
                            ;
                            returnLabelX60Qh_2577: ;}}
                        {
                          seq_0_Iotb7mc_alg6wab0a sX60Qh_2578 = (*destX60Qh_2571).i_0;
                          {
                            if  ((!(sX60Qh_2578.data_0 == NIM_NIL))) {
                              {
                                NI64 iX60Qh_2579 = IL64(0);
                                XC2QXB4QlxX60Qh_2580: ;
                                NB8 fencedX60Qh_2581 = seqFenceEnter_0_I2hxadg_alg6wab0a();
                                dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_2578.data_0)));
                                seqFenceExit_0_sysvq0asl(fencedX60Qh_2581);}}
                            ;
                            returnLabelX60Qh_2582: ;}}
                        {
                          seq_0_Izimvvd1_ans73xenm sX60Qh_2583 = (*destX60Qh_2571).f_0;
                          {
                            if  ((!(sX60Qh_2583.data_0 == NIM_NIL))) {
                              {
                                NI64 iX60Qh_2584 = IL64(0);
                                XC2QXB4QlxX60Qh_2585: ;
                                NB8 fencedX60Qh_2586 = seqFenceEnter_0_Itfcbe51_ans73xenm();
                                dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_2583.data_0)));
                                seqFenceExit_0_sysvq0asl(fencedX60Qh_2586);}}
                            ;
                            returnLabelX60Qh_2587: ;}}
                        {
                          seq_0_Iotb7mc_alg6wab0a sX60Qh_2588 = (*destX60Qh_2571).shape_0;
                          {
                            if  ((!(sX60Qh_2588.data_0 == NIM_NIL))) {
                              {
                                NI64 iX60Qh_2589 = IL64(0);
                                XC2QXB4QlxX60Qh_2590: ;
                                NB8 fencedX60Qh_2591 = seqFenceEnter_0_I2hxadg_alg6wab0a();
                                dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_2588.data_0)));
                                seqFenceExit_0_sysvq0asl(fencedX60Qh_2591);}}
                            ;
                            returnLabelX60Qh_2592: ;}}
                        nimStrDestroy((*destX60Qh_2571).dtype_0);
                        returnLabelX60Qh_2572: ;}}
                    {
                      seq_0_I0tuylb_ans73xenm sX60Qh_2593 = (*destX60Qh_2560).args_0;
                      {
                        if  ((!(sX60Qh_2593.data_0 == NIM_NIL))) {
                          {
                            NI64 iX60Qh_2594 = IL64(0);
                            if  (iX60Qh_2594 < sX60Qh_2593.len_0) {
                              while  (NIM_TRUE) {
                                {
                                  {
                                    RefArg_0_ref3e1grm1* destX60Qh_2598 = (&sX60Qh_2593.data_0[iX60Qh_2594]);
                                    {
                                      nimStrDestroy((*destX60Qh_2598).str_0);
                                      eQdestroy_1_Iez2nr5_alg6wab0a((*destX60Qh_2598).ints_0);
                                      eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&(*destX60Qh_2598).arr_0));
                                      nimStrDestroy((*destX60Qh_2598).kind_0);
                                      nimStrDestroy((*destX60Qh_2598).name_0);
                                      returnLabelX60Qh_2599: ;}}
                                  iX60Qh_2594 = ((NI64)(iX60Qh_2594 + IL64(1)));}
                                if (!(iX60Qh_2594 < sX60Qh_2593.len_0)) break;}}
                            ;
                            XC2QXB4QlxX60Qh_2595: ;
                            NB8 fencedX60Qh_2596;
                            {
                              {
                                fencedX60Qh_2596 = NIM_FALSE;
                                returnLabelX60Qh_2601: ;}}
                            dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_2593.data_0)));
                            seqFenceExit_0_sysvq0asl(fencedX60Qh_2596);}}
                        ;
                        returnLabelX60Qh_2597: ;}}
                    nimStrDestroy((*destX60Qh_2560).label_0);
                    nimStrDestroy((*destX60Qh_2560).function_0);
                    returnLabelX60Qh_2561: ;}}
                iX60Qh_2556 = ((NI64)(iX60Qh_2556 + IL64(1)));}
              if (!(iX60Qh_2556 < sX60Qh_2555.len_0)) break;}}
          ;
          XC2QXB4QlxX60Qh_2557: ;
          NB8 fencedX60Qh_2558;
          {
            {
              fencedX60Qh_2558 = NIM_FALSE;
              returnLabelX60Qh_2603: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_2555.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_2558);}}
      ;
      returnLabelX60Qh_2559: ;}}
  nimStrDestroy((*dest_0).function_0);
  nimStrDestroy((*dest_0).scikitLearn_0);
  nimStrDestroy((*dest_0).scipy_0);
  nimStrDestroy((*dest_0).numpy_0);}
void eQdestroyQ_SX56erdictX2e0X2eref3e1grm1_0_ref3e1grm1(Verdict_0_ref3e1grm1* dest_0){
  {
    seq_0_Ixdx2fh1_alg6wab0a sX60Qh_2718 = (*dest_0).messages_0;
    {
      if  ((!(sX60Qh_2718.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_2719 = IL64(0);
          if  (iX60Qh_2719 < sX60Qh_2718.len_0) {
            while  (NIM_TRUE) {
              {
                nimStrDestroy(sX60Qh_2718.data_0[iX60Qh_2719]);
                iX60Qh_2719 = ((NI64)(iX60Qh_2719 + IL64(1)));}
              if (!(iX60Qh_2719 < sX60Qh_2718.len_0)) break;}}
          ;
          XC2QXB4QlxX60Qh_2720: ;
          NB8 fencedX60Qh_2721;
          {
            {
              fencedX60Qh_2721 = NIM_FALSE;
              returnLabelX60Qh_2724: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_2718.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_2721);}}
      ;
      returnLabelX60Qh_2722: ;}}}
static inline void nimStrWasMoved(string_0_sysvq0asl* s_48){
  (*s_48).bytes_0 = ((NU64)IL64(0));}
static inline void putQ_10_sysvq0asl(string_0_sysvq0asl* s_66, NI64 i_18, NC8 c_16){
  NI64 X60Qxc_1;
  {
    string_0_sysvq0asl sX60Qh_1199 = (*s_66);
    {
      {
        {
          X60Qxc_1 = ((NI64)((NU64)(sX60Qh_1199.bytes_0 & 255ull)));
          returnLabelX60Qh_1204: ;}}
      if  (((NI64)IL64(14)) < X60Qxc_1) {
        {
          X60Qxc_1 = (*sX60Qh_1199.more_0).fullLen_0;}}
      ;
      returnLabelX60Qh_1201: ;}}
  if  ((!(i_18 < X60Qxc_1))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I13065830079028605637_sysvq0asl)}
    );}
  ;
  if  ((!(IL64(0) <= i_18))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I17755105070667686937_sysvq0asl)}
    );}
  ;
  {
    {
      NB8 X60QxX60Qh_1208 = makeUnique_0_sysvq0asl(s_66);
      if  (X60QxX60Qh_1208) {
        {
          NI64 X60QxX60Qh_1209;
          {
            {
              X60QxX60Qh_1209 = ((NI64)((NU64)((*s_66).bytes_0 & 255ull)));
              returnLabelX60Qh_1213: ;}}
          if  (((NI64)IL64(14)) < X60QxX60Qh_1209) {
            {
              (*(*s_66).more_0).data_0[i_18] = c_16;
              if  (i_18 < ((NI64)IL64(7))) {
                {
                  ((NC8*)((NU64)(((NU64)(&(*s_66).bytes_0)) + 1ull)))[i_18] = c_16;}}
              ;}}
          else {
            {
              ((NC8*)((NU64)(((NU64)(&(*s_66).bytes_0)) + 1ull)))[i_18] = c_16;}}
          ;}}
      ;
      returnLabelX60Qh_1210: ;}}}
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
static inline void eQwasMoved_1_I5vdnla_alg6wab0a(seq_0_Ixdx2fh1_alg6wab0a* s_12){
  (*s_12).len_0 = IL64(0);
  (*s_12).data_0 = NIM_NIL;}
static inline void add_0_Ig6072n_cmdqs323n1(seq_0_Ixdx2fh1_alg6wab0a* s_1, string_0_sysvq0asl elem_1){
  NB8 LENGC_OVF_ = NIM_FALSE;
  NB8 fenced_0;
  {
    {
      fenced_0 = NIM_FALSE;
      returnLabelX60Qh_154: ;}}
  NI64 L_0 = (*s_1).len_0;
  {
    NI64 X60Qx_34;
    {
      seq_0_Ixdx2fh1_alg6wab0a sX60Qh_155 = (*s_1);
      {
        if  ((!(sX60Qh_155.data_0 == NIM_NIL))) {
          {
            NI64 X60QxX60Qh_158 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_155.data_0)));
            X60Qx_34 = X60QxX60Qh_158;}}
        else {
          {
            X60Qx_34 = IL64(0);}}
        ;
        returnLabelX60Qh_159: ;}}
    if  ((!(X60Qx_34 < ((NI64)(((NI64)(L_0 * sizeof(string_0_sysvq0asl))) + sizeof(string_0_sysvq0asl)))))) {
      goto X60QL_33;}
    ;
    {
      NB8 X60Qx_35;
      {
        {
          NI64 X60QxX60Qh_163;
          {
            seq_0_Ixdx2fh1_alg6wab0a sX60Qh_170 = (*s_1);
            {
              if  ((!(sX60Qh_170.data_0 == NIM_NIL))) {
                {
                  NI64 X60QxX60Qh_173 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_170.data_0)));
                  X60QxX60Qh_163 = X60QxX60Qh_173;}}
              else {
                {
                  X60QxX60Qh_163 = IL64(0);}}
              ;
              returnLabelX60Qh_174: ;}}
          NI64 oldCapX60Qh_164 = ((NI64)_Qlengc_sdiv64(X60QxX60Qh_163, sizeof(string_0_sysvq0asl)));
          NI64 newCapX60Qh_165 = recalcCap_0_sysvq0asl(oldCapX60Qh_164, IL64(1));
          NI64 memSizeX60Qh_166;
          {
            {
              NI64 X60QconstRefTempX60Qh_177;
              LENGC_OVF_ = __builtin_mul_overflow(newCapX60Qh_165, sizeof(string_0_sysvq0asl), &X60QconstRefTempX60Qh_177);
              memSizeX60Qh_166 = X60QconstRefTempX60Qh_177;
              if  (LENGC_OVF_) {
                goto XC2QXB4QctX60Qh_179;}
              ;
              XC2QXB4QczX60Qh_178: ;
              if  ((!(((NI64)IL64(4611686018427387903)) < newCapX60Qh_165))) {
                goto XC2QXB4QceX60Qh_180;}
              ;
              XC2QXB4QctX60Qh_179: ;
              {
                memSizeX60Qh_166 = ((NI64)IL64(9223372036854775807));}
              XC2QXB4QceX60Qh_180: ;
              returnLabelX60Qh_181: ;}}
          void* X60QxX60Qh_167 = realloc_1_sysvq0asl(((void*)((void*)(*s_1).data_0)), memSizeX60Qh_166);
          string_0_sysvq0asl* pX60Qh_168 = ((string_0_sysvq0asl*)X60QxX60Qh_167);
          if  (pX60Qh_168 == NIM_NIL) {
            oomHandler_0_sysvq0asl(memSizeX60Qh_166);
            X60Qx_35 = NIM_FALSE;}
          else {
            (*s_1).data_0 = pX60Qh_168;
            X60Qx_35 = NIM_TRUE;}
          ;
          returnLabelX60Qh_169: ;}}
      if  (X60Qx_35) {
        goto X60QL_33;}
      ;}
    seqFenceExit_0_sysvq0asl(fenced_0);
    nimStrDestroy(elem_1);}
  goto X60QL_32;
  X60QL_33: ;
  {
    (*s_1).data_0[L_0] = elem_1;
    NI64* X60Qdesugar_6 = (&(*s_1).len_0);
    (*X60Qdesugar_6) = ((NI64)((*X60Qdesugar_6) + IL64(1)));
    seqFenceExit_0_sysvq0asl(fenced_0);}
  X60QL_32: ;}
static inline void eQwasMoved_1_Ia0kll01_alg6wab0a(seq_0_Iotb7mc_alg6wab0a* s_8){
  (*s_8).len_0 = IL64(0);
  (*s_8).data_0 = NIM_NIL;}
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
static inline void add_0_I8fahwb_ask5c81m5(seq_0_Iotb7mc_alg6wab0a* s_18, NI64 elem_1){
  NB8 LENGC_OVF_ = NIM_FALSE;
  NB8 fenced_0;
  {
    {
      fenced_0 = NIM_FALSE;
      returnLabelX60Qh_1180: ;}}
  NI64 L_0 = (*s_18).len_0;
  {
    NI64 X60Qx_654;
    {
      seq_0_Iotb7mc_alg6wab0a sX60Qh_1181 = (*s_18);
      {
        if  ((!(sX60Qh_1181.data_0 == NIM_NIL))) {
          {
            NI64 X60QxX60Qh_1184 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_1181.data_0)));
            X60Qx_654 = X60QxX60Qh_1184;}}
        else {
          {
            X60Qx_654 = IL64(0);}}
        ;
        returnLabelX60Qh_1185: ;}}
    if  ((!(X60Qx_654 < ((NI64)(((NI64)(L_0 * sizeof(NI64))) + sizeof(NI64)))))) {
      goto X60QL_653;}
    ;
    {
      NB8 X60Qx_655;
      {
        {
          NI64 X60QxX60Qh_1189;
          {
            seq_0_Iotb7mc_alg6wab0a sX60Qh_1196 = (*s_18);
            {
              if  ((!(sX60Qh_1196.data_0 == NIM_NIL))) {
                {
                  NI64 X60QxX60Qh_1199 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_1196.data_0)));
                  X60QxX60Qh_1189 = X60QxX60Qh_1199;}}
              else {
                {
                  X60QxX60Qh_1189 = IL64(0);}}
              ;
              returnLabelX60Qh_1200: ;}}
          NI64 oldCapX60Qh_1190 = ((NI64)_Qlengc_sdiv64(X60QxX60Qh_1189, sizeof(NI64)));
          NI64 newCapX60Qh_1191 = recalcCap_0_sysvq0asl(oldCapX60Qh_1190, IL64(1));
          NI64 memSizeX60Qh_1192;
          {
            {
              NI64 X60QconstRefTempX60Qh_1203;
              LENGC_OVF_ = __builtin_mul_overflow(newCapX60Qh_1191, sizeof(NI64), &X60QconstRefTempX60Qh_1203);
              memSizeX60Qh_1192 = X60QconstRefTempX60Qh_1203;
              if  (LENGC_OVF_) {
                goto XC2QXB4QctX60Qh_1205;}
              ;
              XC2QXB4QczX60Qh_1204: ;
              if  ((!(((NI64)IL64(4611686018427387903)) < newCapX60Qh_1191))) {
                goto XC2QXB4QceX60Qh_1206;}
              ;
              XC2QXB4QctX60Qh_1205: ;
              {
                memSizeX60Qh_1192 = ((NI64)IL64(9223372036854775807));}
              XC2QXB4QceX60Qh_1206: ;
              returnLabelX60Qh_1207: ;}}
          void* X60QxX60Qh_1193 = realloc_1_sysvq0asl(((void*)((void*)(*s_18).data_0)), memSizeX60Qh_1192);
          NI64* pX60Qh_1194 = ((NI64*)X60QxX60Qh_1193);
          if  (pX60Qh_1194 == NIM_NIL) {
            oomHandler_0_sysvq0asl(memSizeX60Qh_1192);
            X60Qx_655 = NIM_FALSE;}
          else {
            (*s_18).data_0 = pX60Qh_1194;
            X60Qx_655 = NIM_TRUE;}
          ;
          returnLabelX60Qh_1195: ;}}
      if  (X60Qx_655) {
        goto X60QL_653;}
      ;}
    seqFenceExit_0_sysvq0asl(fenced_0);}
  goto X60QL_652;
  X60QL_653: ;
  {
    (*s_18).data_0[L_0] = elem_1;
    NI64* X60Qdesugar_0 = (&(*s_18).len_0);
    (*X60Qdesugar_0) = ((NI64)((*X60Qdesugar_0) + IL64(1)));
    seqFenceExit_0_sysvq0asl(fenced_0);}
  X60QL_652: ;}
static inline void eQwasMoved_1_Iu8y1ro1_ans73xenm(seq_0_Izimvvd1_ans73xenm* s_41){
  (*s_41).len_0 = IL64(0);
  (*s_41).data_0 = NIM_NIL;}
static inline void eQwasMoved_1_I6m9e8j_con0ljxz8(seq_0_Ijmiee61_con0ljxz8* s_160){
  (*s_160).len_0 = IL64(0);
  (*s_160).data_0 = NIM_NIL;}
static inline NI64 len_3_Ixq6taz_alg6wab0a(seq_0_Ixdx2fh1_alg6wab0a s_17){
  NI64 result_18;
  result_18 = s_17.len_0;
  return result_18;}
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
static inline void add_0_I388oob1_con0ljxz8(seq_0_Ijmiee61_con0ljxz8* s_57, NU64 elem_15){
  NB8 LENGC_OVF_ = NIM_FALSE;
  NB8 fenced_4;
  {
    {
      fenced_4 = NIM_FALSE;
      returnLabelX60Qh_510: ;}}
  NI64 L_4 = (*s_57).len_0;
  {
    NI64 X60Qx_2199;
    {
      seq_0_Ijmiee61_con0ljxz8 sX60Qh_511 = (*s_57);
      {
        if  ((!(sX60Qh_511.data_0 == NIM_NIL))) {
          {
            NI64 X60QxX60Qh_514 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_511.data_0)));
            X60Qx_2199 = X60QxX60Qh_514;}}
        else {
          {
            X60Qx_2199 = IL64(0);}}
        ;
        returnLabelX60Qh_515: ;}}
    if  ((!(X60Qx_2199 < ((NI64)(((NI64)(L_4 * sizeof(NU64))) + sizeof(NU64)))))) {
      goto X60QL_2198;}
    ;
    {
      NB8 X60Qx_2200;
      {
        {
          NI64 X60QxX60Qh_519;
          {
            seq_0_Ijmiee61_con0ljxz8 sX60Qh_526 = (*s_57);
            {
              if  ((!(sX60Qh_526.data_0 == NIM_NIL))) {
                {
                  NI64 X60QxX60Qh_529 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_526.data_0)));
                  X60QxX60Qh_519 = X60QxX60Qh_529;}}
              else {
                {
                  X60QxX60Qh_519 = IL64(0);}}
              ;
              returnLabelX60Qh_530: ;}}
          NI64 oldCapX60Qh_520 = ((NI64)_Qlengc_sdiv64(X60QxX60Qh_519, sizeof(NU64)));
          NI64 newCapX60Qh_521 = recalcCap_0_sysvq0asl(oldCapX60Qh_520, IL64(1));
          NI64 memSizeX60Qh_522;
          {
            {
              NI64 X60QconstRefTempX60Qh_533;
              LENGC_OVF_ = __builtin_mul_overflow(newCapX60Qh_521, sizeof(NU64), &X60QconstRefTempX60Qh_533);
              memSizeX60Qh_522 = X60QconstRefTempX60Qh_533;
              if  (LENGC_OVF_) {
                goto XC2QXB4QctX60Qh_535;}
              ;
              XC2QXB4QczX60Qh_534: ;
              if  ((!(((NI64)IL64(4611686018427387903)) < newCapX60Qh_521))) {
                goto XC2QXB4QceX60Qh_536;}
              ;
              XC2QXB4QctX60Qh_535: ;
              {
                memSizeX60Qh_522 = ((NI64)IL64(9223372036854775807));}
              XC2QXB4QceX60Qh_536: ;
              returnLabelX60Qh_537: ;}}
          void* X60QxX60Qh_523 = realloc_1_sysvq0asl(((void*)((void*)(*s_57).data_0)), memSizeX60Qh_522);
          NU64* pX60Qh_524 = ((NU64*)X60QxX60Qh_523);
          if  (pX60Qh_524 == NIM_NIL) {
            oomHandler_0_sysvq0asl(memSizeX60Qh_522);
            X60Qx_2200 = NIM_FALSE;}
          else {
            (*s_57).data_0 = pX60Qh_524;
            X60Qx_2200 = NIM_TRUE;}
          ;
          returnLabelX60Qh_525: ;}}
      if  (X60Qx_2200) {
        goto X60QL_2198;}
      ;}
    seqFenceExit_0_sysvq0asl(fenced_4);}
  goto X60QL_2197;
  X60QL_2198: ;
  {
    (*s_57).data_0[L_4] = elem_15;
    NI64* X60Qdesugar_4 = (&(*s_57).len_0);
    (*X60Qdesugar_4) = ((NI64)((*X60Qdesugar_4) + IL64(1)));
    seqFenceExit_0_sysvq0asl(fenced_4);}
  X60QL_2197: ;}
static inline void seqFenceExit_0_sysvq0asl(NB8 fenced_0){
  }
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
static inline NB8 seqFenceEnter_0_I2hxadg_alg6wab0a(void){
  NB8 result_11;
  result_11 = NIM_FALSE;
  return result_11;}
static inline NI64 len_3_Iopntv11_ans73xenm(seq_0_I0tuylb_ans73xenm s_16){
  NI64 result_55;
  result_55 = s_16.len_0;
  return result_55;}
static inline NI64 len_3_I12oavy1_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_15){
  NI64 result_13;
  result_13 = s_15.len_0;
  return result_13;}
static inline NI64 len_3_I9o6asf_ans73xenm(seq_0_Izimvvd1_ans73xenm s_49){
  NI64 result_89;
  result_89 = s_49.len_0;
  return result_89;}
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
static inline NI64 len_3_I9otiog_con0ljxz8(seq_0_Ijmiee61_con0ljxz8 s_103){
  NI64 result_211;
  result_211 = s_103.len_0;
  return result_211;}
static inline NB8 seqFenceEnter_0_I5lekq31_ans73xenm(void){
  NB8 result_92;
  result_92 = NIM_FALSE;
  return result_92;}
static inline NB8 seqFenceEnter_0_I8pgwck_con0ljxz8(void){
  NB8 result_183;
  result_183 = NIM_FALSE;
  return result_183;}
static inline NB8 seqFenceEnter_0_Itfcbe51_ans73xenm(void){
  NB8 result_87;
  result_87 = NIM_FALSE;
  return result_87;}
