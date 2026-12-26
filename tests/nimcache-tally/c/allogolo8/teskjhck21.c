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
typedef struct Axis_0_dra68ls39 Axis_0_dra68ls39;
typedef struct seq_0_Iotb7mc_alg6wab0a seq_0_Iotb7mc_alg6wab0a;
typedef struct Strided_0_dra68ls39 Strided_0_dra68ls39;
typedef struct X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1 X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1;
typedef struct X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1;
typedef struct X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm;
typedef struct Rtti_0_sysvq0asl Rtti_0_sysvq0asl;
typedef struct LongString_0_sysvq0asl LongString_0_sysvq0asl;
typedef struct Exception_0_sysvq0asl Exception_0_sysvq0asl;
typedef struct ArrayError_Obj_0_faignbvsy1 ArrayError_Obj_0_faignbvsy1;
typedef struct X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs;
typedef struct X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1;
typedef struct Reading_0_tap0nnptj1 Reading_0_tap0nnptj1;
typedef struct seq_0_Iotb7mc_alg6wab0a{
  NI64 len_0;
  NI64* data_0;}
seq_0_Iotb7mc_alg6wab0a;
typedef struct openArray_0_Ij9i6zj_alg6wab0a{
  NI64* a_0;
  NI64 len_0;}
openArray_0_Ij9i6zj_alg6wab0a;
typedef struct seq_0_Izimvvd1_ans73xenm{
  NI64 len_0;
  NF64* data_0;}
seq_0_Izimvvd1_ans73xenm;
typedef struct openArray_0_I8jqt5c1_ask5c81m5{
  NF64* a_0;
  NI64 len_0;}
openArray_0_I8jqt5c1_ask5c81m5;
typedef struct seq_0_Iflf8jf1_con0ljxz8{
  NI64 len_0;
  NB8* data_0;}
seq_0_Iflf8jf1_con0ljxz8;
typedef struct openArray_0_Ijejnmx1_funtz6gny{
  NB8* a_0;
  NI64 len_0;}
openArray_0_Ijejnmx1_funtz6gny;
typedef struct seq_0_Ixdx2fh1_alg6wab0a{
  NI64 len_0;
  string_0_sysvq0asl* data_0;}
seq_0_Ixdx2fh1_alg6wab0a;
typedef struct seq_0_I99ua0k1_dra68ls39{
  NI64 len_0;
  Axis_0_dra68ls39* data_0;}
seq_0_I99ua0k1_dra68ls39;
typedef struct seq_0_Iysn62v1_con0ljxz8{
  NI64 len_0;
  seq_0_Iotb7mc_alg6wab0a* data_0;}
seq_0_Iysn62v1_con0ljxz8;
typedef struct seq_0_Ih8nqox1_dra68ls39{
  NI64 len_0;
  Strided_0_dra68ls39* data_0;}
seq_0_Ih8nqox1_dra68ls39;
typedef struct Complex_0_Ilfacl51_ask5c81m5{
  NF64 re_0;
  NF64 im_0;}
Complex_0_Ilfacl51_ask5c81m5;
typedef struct X60Qt_0_IAarrayAiS64ZS8_fol00sf7x1{
  NI64 a[IL64(8)];}
X60Qt_0_IAarrayAiS64ZS8_fol00sf7x1;
typedef NU8 Backend_0_dis5o5k5u1;

#define bkCpu_0_dis5o5k5u1 ((NU8)IL64(0))
#define bkTape_0_dis5o5k5u1 ((NU8)IL64(1))
#define bkTally_0_dis5o5k5u1 ((NU8)IL64(2))
typedef struct TapeArray_0_tap0nnptj1{
  X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* place_0;}
TapeArray_0_tap0nnptj1;
typedef struct TallyArray_0_talxns6pf1{
  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* inner_0;
  NI64 asked_0;}
TallyArray_0_talxns6pf1;
typedef struct Array_Obj_0_dis5o5k5u1{
  Backend_0_dis5o5k5u1 bk_0;
  union {
    struct {
      X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* cpu_0;}
    ;
    struct {
      TapeArray_0_tap0nnptj1 tape_0;}
    ;
    struct {
      TallyArray_0_talxns6pf1 tally_0;}
    ;}
  ;}
Array_Obj_0_dis5o5k5u1;
typedef struct X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm{
  NI r_00;
  Array_Obj_0_dis5o5k5u1 d_00;}
X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm;
typedef NU8 ErrorCode_0_sysvq0asl;

#define Success_0_sysvq0asl ((NU8)IL64(0))
#define OverflowError_0_sysvq0asl ((NU8)IL64(1))
#define Failure_0_sysvq0asl ((NU8)IL64(2))
#define BugError_0_sysvq0asl ((NU8)IL64(3))
#define IndexError_0_sysvq0asl ((NU8)IL64(4))
#define RangeError_0_sysvq0asl ((NU8)IL64(5))
#define OverlapError_0_sysvq0asl ((NU8)IL64(6))
#define SyntaxError_0_sysvq0asl ((NU8)IL64(7))
#define OutOfMemError_0_sysvq0asl ((NU8)IL64(8))
#define DiskFullError_0_sysvq0asl ((NU8)IL64(9))
#define StackOverflow_0_sysvq0asl ((NU8)IL64(10))
#define IOError_0_sysvq0asl ((NU8)IL64(11))
#define ValueError_0_sysvq0asl ((NU8)IL64(12))
#define KeyError_0_sysvq0asl ((NU8)IL64(13))
#define EndOfStreamError_0_sysvq0asl ((NU8)IL64(14))
#define SkipError_0_sysvq0asl ((NU8)IL64(15))
#define FullError_0_sysvq0asl ((NU8)IL64(16))
#define EmptyError_0_sysvq0asl ((NU8)IL64(17))
#define BusyError_0_sysvq0asl ((NU8)IL64(18))
#define DeadResource_0_sysvq0asl ((NU8)IL64(19))
#define ResourceExhaustedError_0_sysvq0asl ((NU8)IL64(20))
#define DescriptorExhaustedError_0_sysvq0asl ((NU8)IL64(21))
#define PermissionDenied_0_sysvq0asl ((NU8)IL64(22))
#define RetryError_0_sysvq0asl ((NU8)IL64(23))
#define TimeoutError_0_sysvq0asl ((NU8)IL64(24))
#define InterruptedError_0_sysvq0asl ((NU8)IL64(25))
#define DeadlockError_0_sysvq0asl ((NU8)IL64(26))
#define LockedError_0_sysvq0asl ((NU8)IL64(27))
#define FormatMismatch_0_sysvq0asl ((NU8)IL64(28))
#define AlreadyConnected_0_sysvq0asl ((NU8)IL64(29))
#define AddressNotAvailable_0_sysvq0asl ((NU8)IL64(30))
#define AddressFamilyUnsupported_0_sysvq0asl ((NU8)IL64(31))
#define BadOperation_0_sysvq0asl ((NU8)IL64(32))
#define AbortedOperation_0_sysvq0asl ((NU8)IL64(33))
#define UnimplementedOperation_0_sysvq0asl ((NU8)IL64(34))
#define AlreadyInProgress_0_sysvq0asl ((NU8)IL64(35))
#define NameTooLong_0_sysvq0asl ((NU8)IL64(36))
#define NameExists_0_sysvq0asl ((NU8)IL64(37))
#define NameNotFound_0_sysvq0asl ((NU8)IL64(38))
#define ContentTooLong_0_sysvq0asl ((NU8)IL64(39))
#define BadDescriptor_0_sysvq0asl ((NU8)IL64(40))
#define BadExecutable_0_sysvq0asl ((NU8)IL64(41))
#define BadLink_0_sysvq0asl ((NU8)IL64(42))
#define BadProtocol_0_sysvq0asl ((NU8)IL64(43))
#define ProtocolError_0_sysvq0asl ((NU8)IL64(44))
#define ReadonlyProtection_0_sysvq0asl ((NU8)IL64(45))
#define SegFault_0_sysvq0asl ((NU8)IL64(46))
#define DiskCorruption_0_sysvq0asl ((NU8)IL64(47))
#define Disconnected_0_sysvq0asl ((NU8)IL64(48))
#define RefusedConnection_0_sysvq0asl ((NU8)IL64(49))
#define UnreachableHost_0_sysvq0asl ((NU8)IL64(50))
#define UnrecoverableState_0_sysvq0asl ((NU8)IL64(51))
#define AuthenticationRequired_0_sysvq0asl ((NU8)IL64(52))
#define RedirectError_0_sysvq0asl ((NU8)IL64(53))
#define Reserved1_0_sysvq0asl ((NU8)IL64(54))
#define Reserved2_0_sysvq0asl ((NU8)IL64(55))
#define Reserved3_0_sysvq0asl ((NU8)IL64(56))
#define Reserved4_0_sysvq0asl ((NU8)IL64(57))
#define Reserved5_0_sysvq0asl ((NU8)IL64(58))
#define Reserved6_0_sysvq0asl ((NU8)IL64(59))
#define Reserved7_0_sysvq0asl ((NU8)IL64(60))
#define Reserved8_0_sysvq0asl ((NU8)IL64(61))
#define Reserved9_0_sysvq0asl ((NU8)IL64(62))
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm{
  ErrorCode_0_sysvq0asl fld_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm;
typedef struct RootObj_0_sysvq0asl{
  Rtti_0_sysvq0asl* vt_00;}
RootObj_0_sysvq0asl;
typedef struct string_0_sysvq0asl{
  NU64 bytes_0;
  LongString_0_sysvq0asl* more_0;}
string_0_sysvq0asl;
typedef struct Exception_0_sysvq0asl{
  RootObj_0_sysvq0asl Q;
  string_0_sysvq0asl msg_0;}
Exception_0_sysvq0asl;
typedef struct X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm{
  NI r_00;
  Exception_0_sysvq0asl d_00;}
X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm;
typedef struct X60Qt_0_IAarrayAiS64ZS2_ans73xenm{
  NI64 a[IL64(2)];}
X60Qt_0_IAarrayAiS64ZS2_ans73xenm;
typedef NU8 DType_0_dtyez3dct1;

#define dtBool_0_dtyez3dct1 ((NU8)IL64(0))
#define dtInt8_0_dtyez3dct1 ((NU8)IL64(1))
#define dtInt16_0_dtyez3dct1 ((NU8)IL64(2))
#define dtInt32_0_dtyez3dct1 ((NU8)IL64(3))
#define dtInt64_0_dtyez3dct1 ((NU8)IL64(4))
#define dtUint8_0_dtyez3dct1 ((NU8)IL64(5))
#define dtUint16_0_dtyez3dct1 ((NU8)IL64(6))
#define dtUint32_0_dtyez3dct1 ((NU8)IL64(7))
#define dtUint64_0_dtyez3dct1 ((NU8)IL64(8))
#define dtFloat32_0_dtyez3dct1 ((NU8)IL64(9))
#define dtFloat64_0_dtyez3dct1 ((NU8)IL64(10))
#define dtComplex64_0_dtyez3dct1 ((NU8)IL64(11))
#define dtComplex128_0_dtyez3dct1 ((NU8)IL64(12))
typedef struct seq_0_Ijmiee61_con0ljxz8{
  NI64 len_0;
  NU64* data_0;}
seq_0_Ijmiee61_con0ljxz8;
typedef struct Values_0_val65rcmq1{
  DType_0_dtyez3dct1 dtype_0;
  seq_0_Iotb7mc_alg6wab0a shape_0;
  seq_0_Izimvvd1_ans73xenm f_0;
  seq_0_Iotb7mc_alg6wab0a i_0;
  seq_0_Ijmiee61_con0ljxz8 u_0;}
Values_0_val65rcmq1;
typedef struct Strided_0_dra68ls39{
  Values_0_val65rcmq1 memory_0;
  seq_0_Iotb7mc_alg6wab0a shape_0;
  seq_0_Iotb7mc_alg6wab0a strides_0;
  NI64 offset_0;
  NB8 viewed_0;
  string_0_sysvq0asl backend_0;}
Strided_0_dra68ls39;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_dra68ls39{
  ErrorCode_0_sysvq0asl fld_0;
  Strided_0_dra68ls39 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_dra68ls39;
typedef struct X60Qt_0_IAarrayAiS64ZS1_ans73xenm{
  NI64 a[IL64(1)];}
X60Qt_0_IAarrayAiS64ZS1_ans73xenm;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm{
  ErrorCode_0_sysvq0asl fld_0;
  Values_0_val65rcmq1 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201{
  ErrorCode_0_sysvq0asl fld_0;
  seq_0_Iotb7mc_alg6wab0a fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_dra68ls39{
  ErrorCode_0_sysvq0asl fld_0;
  string_0_sysvq0asl fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_dra68ls39;
typedef struct X60Qt_0_IAarrayAfS64ZS6_ask8eew22{
  NF64 a[IL64(6)];}
X60Qt_0_IAarrayAfS64ZS6_ask8eew22;
typedef struct X60Qt_0_IAarrayAboolZS2_tes0qtkz8{
  NB8 a[IL64(2)];}
X60Qt_0_IAarrayAboolZS2_tes0qtkz8;
typedef struct X60Qt_0_IAarrayAiS64ZS3_ask8eew22{
  NI64 a[IL64(3)];}
X60Qt_0_IAarrayAiS64ZS3_ask8eew22;
typedef struct X60Qt_0_IAarrayAiS64ZS4_tap0nnptj1{
  NI64 a[IL64(4)];}
X60Qt_0_IAarrayAiS64ZS4_tap0nnptj1;
typedef struct X60Qt_0_IAarrayAiS64ZS5_tes0qtkz8{
  NI64 a[IL64(5)];}
X60Qt_0_IAarrayAiS64ZS5_tes0qtkz8;
typedef struct Axis_0_dra68ls39{
  string_0_sysvq0asl name_0;
  string_0_sysvq0asl one_0;
  seq_0_Ixdx2fh1_alg6wab0a labels_0;}
Axis_0_dra68ls39;
typedef struct X60Qt_0_IAarraySX41xisX2e0X2edra68ls39S2_teskjhck21{
  Axis_0_dra68ls39 a[IL64(2)];}
X60Qt_0_IAarraySX41xisX2e0X2edra68ls39S2_teskjhck21;
typedef struct X60Qt_0_IAarraySseqX2e0X2eX49otb7mcS2_cpuy20tdr1{
  seq_0_Iotb7mc_alg6wab0a a[IL64(2)];}
X60Qt_0_IAarraySseqX2e0X2eX49otb7mcS2_cpuy20tdr1;
typedef struct X60Qt_0_IAarrayAiS64ZS6_tes7afvkn1{
  NI64 a[IL64(6)];}
X60Qt_0_IAarrayAiS64ZS6_tes7afvkn1;
typedef struct X60Qt_0_IAarraySX53tridedX2e0X2edra68ls39S3_teskjhck21{
  Strided_0_dra68ls39 a[IL64(3)];}
X60Qt_0_IAarraySX53tridedX2e0X2edra68ls39S3_teskjhck21;
typedef struct X60Qt_0_IAarraySstringX2e0X2esysvq0aslS2_dectcgkg81{
  string_0_sysvq0asl a[IL64(2)];}
X60Qt_0_IAarraySstringX2e0X2esysvq0aslS2_dectcgkg81;
typedef struct ArrayError_Obj_0_faignbvsy1{
  Exception_0_sysvq0asl Q;}
ArrayError_Obj_0_faignbvsy1;
typedef struct X60Qt_0_IArefSX41rrayX45rrorX2eX4fbjX2e0X2efaignbvsy1_ask8eew22{
  NI r_00;
  ArrayError_Obj_0_faignbvsy1 d_00;}
X60Qt_0_IArefSX41rrayX45rrorX2eX4fbjX2e0X2efaignbvsy1_ask8eew22;
typedef N_NIMCALL_PTR(void,  X60Qt_0_ISX45xceptionX2e0X2esysvq0aslSEAnimcallZAfalseZAR39_ask8eew22)(Exception_0_sysvq0asl*);
typedef N_NIMCALL_PTR(void,  X60Qt_0_ISX41rrayX45rrorX2eX4fbjX2e0X2efaignbvsy1SEAnimcallZAfalseZAR51_ask8eew22)(ArrayError_Obj_0_faignbvsy1*);
typedef struct LongString_0_sysvq0asl{
  NI64 fullLen_0;
  NI64 rc_0;
  NI64 capImpl_0;
  NC8 data_0[];}
LongString_0_sysvq0asl;
typedef NU8 Look_0_dra68ls39;

#define lkShade_0_dra68ls39 ((NU8)IL64(0))
#define lkGrey_0_dra68ls39 ((NU8)IL64(1))
#define lkColour_0_dra68ls39 ((NU8)IL64(2))
typedef struct DrawOptions_0_dra68ls39{
  NB8 header_0;
  NB8 memory_0;
  NB8 jumps_0;
  NB8 ghosts_0;
  NB8 arrows_0;
  NB8 numbers_0;
  NB8 notes_0;
  NB8 style_0;
  NI64 sel_0;
  seq_0_Iotb7mc_alg6wab0a mark_0;
  NB8 tap_0;
  seq_0_I99ua0k1_dra68ls39 axes_0;
  Look_0_dra68ls39 look_0;
  NI64 tint_0;
  NB8 tintByGrid_0;
  NF64 lo_0;
  NF64 hi_0;
  string_0_sysvq0asl legend_0;
  NI64 minTile_0;
  NI64 maxTiles_0;
  NI64 maxMemory_0;
  NI64 edge_0;
  seq_0_Iysn62v1_con0ljxz8 keep_0;}
DrawOptions_0_dra68ls39;
typedef struct Rtti_0_sysvq0asl{
  NI64 dl_0;
  NU32* dy_0;
  void* mt_0[];}
Rtti_0_sysvq0asl;
typedef N_NIMCALL_PTR(void,  X60Qt_0_IAiS64ZSEAnimcallZAfalseZAR17_sysvq0asl)(NI64);
typedef struct CpuArray_Obj_0_bufycwoyy1{
  X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* buf_0;
  DType_0_dtyez3dct1 dt_0;
  seq_0_Iotb7mc_alg6wab0a shape_0;
  seq_0_Iotb7mc_alg6wab0a strides_0;
  NI64 offset_0;
  NB8 readOnly_0;}
CpuArray_Obj_0_bufycwoyy1;
typedef struct X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1{
  NI r_00;
  CpuArray_Obj_0_bufycwoyy1 d_00;}
X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1;
typedef struct seq_0_Iztfini_tap0nnptj1{
  NI64 len_0;
  X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** data_0;}
seq_0_Iztfini_tap0nnptj1;
typedef struct seq_0_I59hxbx_tap0nnptj1{
  NI64 len_0;
  Reading_0_tap0nnptj1* data_0;}
seq_0_I59hxbx_tap0nnptj1;
typedef struct Place_Obj_0_tap0nnptj1{
  X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* step_0;
  NI64 writes_0;
  NB8 locked_0;
  seq_0_Iztfini_tap0nnptj1 whole_0;
  seq_0_I59hxbx_tap0nnptj1 path_0;
  seq_0_Iotb7mc_alg6wab0a strides_0;
  NB8 stretched_0;
  NI64 seen_0;}
Place_Obj_0_tap0nnptj1;
typedef struct X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1{
  NI r_00;
  Place_Obj_0_tap0nnptj1 d_00;}
X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1;
typedef N_CDECL_PTR(void,  X60Qt_0_IApointerZSEAcdeclZAfalseZAR18_ariqv3zzs)(void*);
typedef struct Numbers_0_I7ro4cf1_ariqv3zzs{
  NB8* first_0;
  NI64 count_0;
  NB8 lent_0;
  X60Qt_0_IApointerZSEAcdeclZAfalseZAR18_ariqv3zzs release_0;
  void* owner_0;}
Numbers_0_I7ro4cf1_ariqv3zzs;
typedef struct Numbers_0_I3p523h_ariqv3zzs{
  NI8* first_0;
  NI64 count_0;
  NB8 lent_0;
  X60Qt_0_IApointerZSEAcdeclZAfalseZAR18_ariqv3zzs release_0;
  void* owner_0;}
Numbers_0_I3p523h_ariqv3zzs;
typedef struct Numbers_0_Iwwxxzg1_ariqv3zzs{
  NI16* first_0;
  NI64 count_0;
  NB8 lent_0;
  X60Qt_0_IApointerZSEAcdeclZAfalseZAR18_ariqv3zzs release_0;
  void* owner_0;}
Numbers_0_Iwwxxzg1_ariqv3zzs;
typedef struct Numbers_0_Ialug1c1_ariqv3zzs{
  NI32* first_0;
  NI64 count_0;
  NB8 lent_0;
  X60Qt_0_IApointerZSEAcdeclZAfalseZAR18_ariqv3zzs release_0;
  void* owner_0;}
Numbers_0_Ialug1c1_ariqv3zzs;
typedef struct Numbers_0_Iupjo531_ariqv3zzs{
  NI64* first_0;
  NI64 count_0;
  NB8 lent_0;
  X60Qt_0_IApointerZSEAcdeclZAfalseZAR18_ariqv3zzs release_0;
  void* owner_0;}
Numbers_0_Iupjo531_ariqv3zzs;
typedef struct Numbers_0_Il34eg8_ariqv3zzs{
  NU8* first_0;
  NI64 count_0;
  NB8 lent_0;
  X60Qt_0_IApointerZSEAcdeclZAfalseZAR18_ariqv3zzs release_0;
  void* owner_0;}
Numbers_0_Il34eg8_ariqv3zzs;
typedef struct Numbers_0_Ipwo682_ariqv3zzs{
  NU16* first_0;
  NI64 count_0;
  NB8 lent_0;
  X60Qt_0_IApointerZSEAcdeclZAfalseZAR18_ariqv3zzs release_0;
  void* owner_0;}
Numbers_0_Ipwo682_ariqv3zzs;
typedef struct Numbers_0_Iyonsx01_ariqv3zzs{
  NU32* first_0;
  NI64 count_0;
  NB8 lent_0;
  X60Qt_0_IApointerZSEAcdeclZAfalseZAR18_ariqv3zzs release_0;
  void* owner_0;}
Numbers_0_Iyonsx01_ariqv3zzs;
typedef struct Numbers_0_Ikiqn6s1_ariqv3zzs{
  NU64* first_0;
  NI64 count_0;
  NB8 lent_0;
  X60Qt_0_IApointerZSEAcdeclZAfalseZAR18_ariqv3zzs release_0;
  void* owner_0;}
Numbers_0_Ikiqn6s1_ariqv3zzs;
typedef struct Numbers_0_Id2xy7l_ariqv3zzs{
  NF32* first_0;
  NI64 count_0;
  NB8 lent_0;
  X60Qt_0_IApointerZSEAcdeclZAfalseZAR18_ariqv3zzs release_0;
  void* owner_0;}
Numbers_0_Id2xy7l_ariqv3zzs;
typedef struct Numbers_0_I7tianu1_ariqv3zzs{
  NF64* first_0;
  NI64 count_0;
  NB8 lent_0;
  X60Qt_0_IApointerZSEAcdeclZAfalseZAR18_ariqv3zzs release_0;
  void* owner_0;}
Numbers_0_I7tianu1_ariqv3zzs;
typedef struct Buffer_Obj_0_bufycwoyy1{
  NB8 frozen_0;
  DType_0_dtyez3dct1 dtype_0;
  union {
    struct {
      Numbers_0_I7ro4cf1_ariqv3zzs b_0;}
    ;
    struct {
      Numbers_0_I3p523h_ariqv3zzs i8_0;}
    ;
    struct {
      Numbers_0_Iwwxxzg1_ariqv3zzs i16_0;}
    ;
    struct {
      Numbers_0_Ialug1c1_ariqv3zzs i32_0;}
    ;
    struct {
      Numbers_0_Iupjo531_ariqv3zzs i64_0;}
    ;
    struct {
      Numbers_0_Il34eg8_ariqv3zzs u8_0;}
    ;
    struct {
      Numbers_0_Ipwo682_ariqv3zzs u16_0;}
    ;
    struct {
      Numbers_0_Iyonsx01_ariqv3zzs u32_0;}
    ;
    struct {
      Numbers_0_Ikiqn6s1_ariqv3zzs u64_0;}
    ;
    struct {
      Numbers_0_Id2xy7l_ariqv3zzs f32_0;}
    ;
    struct {
      Numbers_0_I7tianu1_ariqv3zzs f64_0;}
    ;
    struct {
      }
    ;}
  ;}
Buffer_Obj_0_bufycwoyy1;
typedef struct X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs{
  NI r_00;
  Buffer_Obj_0_bufycwoyy1 d_00;}
X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs;
typedef NU8 StepKind_0_tap0nnptj1;

#define skHeld_0_tap0nnptj1 ((NU8)IL64(0))
#define skUnary_0_tap0nnptj1 ((NU8)IL64(1))
#define skBinary_0_tap0nnptj1 ((NU8)IL64(2))
#define skCast_0_tap0nnptj1 ((NU8)IL64(3))
#define skCall_0_tap0nnptj1 ((NU8)IL64(4))
typedef NU8 UnaryOp_0_opsouyxpu;

#define uNegative_0_opsouyxpu ((NU8)IL64(0))
#define uAbs_0_opsouyxpu ((NU8)IL64(1))
#define uSqrt_0_opsouyxpu ((NU8)IL64(2))
#define uFloor_0_opsouyxpu ((NU8)IL64(3))
#define uCeil_0_opsouyxpu ((NU8)IL64(4))
#define uTrunc_0_opsouyxpu ((NU8)IL64(5))
#define uExp_0_opsouyxpu ((NU8)IL64(6))
#define uLog_0_opsouyxpu ((NU8)IL64(7))
#define uSin_0_opsouyxpu ((NU8)IL64(8))
#define uCos_0_opsouyxpu ((NU8)IL64(9))
#define uLogicalNot_0_opsouyxpu ((NU8)IL64(10))
#define uRound_0_opsouyxpu ((NU8)IL64(11))
#define uIsnan_0_opsouyxpu ((NU8)IL64(12))
#define uIsfinite_0_opsouyxpu ((NU8)IL64(13))
#define uIsinf_0_opsouyxpu ((NU8)IL64(14))
#define uSignbit_0_opsouyxpu ((NU8)IL64(15))
#define uSign_0_opsouyxpu ((NU8)IL64(16))
#define uTan_0_opsouyxpu ((NU8)IL64(17))
#define uAsin_0_opsouyxpu ((NU8)IL64(18))
#define uAcos_0_opsouyxpu ((NU8)IL64(19))
#define uAtan_0_opsouyxpu ((NU8)IL64(20))
#define uSinh_0_opsouyxpu ((NU8)IL64(21))
#define uCosh_0_opsouyxpu ((NU8)IL64(22))
#define uTanh_0_opsouyxpu ((NU8)IL64(23))
#define uAsinh_0_opsouyxpu ((NU8)IL64(24))
#define uAcosh_0_opsouyxpu ((NU8)IL64(25))
#define uAtanh_0_opsouyxpu ((NU8)IL64(26))
#define uExpm1_0_opsouyxpu ((NU8)IL64(27))
#define uLog1p_0_opsouyxpu ((NU8)IL64(28))
#define uLog2_0_opsouyxpu ((NU8)IL64(29))
#define uLog10_0_opsouyxpu ((NU8)IL64(30))
#define uBitwiseInvert_0_opsouyxpu ((NU8)IL64(31))
#define uPositive_0_opsouyxpu ((NU8)IL64(32))
#define uReciprocal_0_opsouyxpu ((NU8)IL64(33))
#define uConj_0_opsouyxpu ((NU8)IL64(34))
#define uReal_0_opsouyxpu ((NU8)IL64(35))
#define uImag_0_opsouyxpu ((NU8)IL64(36))
typedef NU8 BinaryOp_0_opsouyxpu;

#define bAdd_0_opsouyxpu ((NU8)IL64(0))
#define bSubtract_0_opsouyxpu ((NU8)IL64(1))
#define bMultiply_0_opsouyxpu ((NU8)IL64(2))
#define bDivide_0_opsouyxpu ((NU8)IL64(3))
#define bFloorDivide_0_opsouyxpu ((NU8)IL64(4))
#define bRemainder_0_opsouyxpu ((NU8)IL64(5))
#define bEqual_0_opsouyxpu ((NU8)IL64(6))
#define bLess_0_opsouyxpu ((NU8)IL64(7))
#define bLessEqual_0_opsouyxpu ((NU8)IL64(8))
#define bLogicalAnd_0_opsouyxpu ((NU8)IL64(9))
#define bLogicalOr_0_opsouyxpu ((NU8)IL64(10))
#define bLogicalXor_0_opsouyxpu ((NU8)IL64(11))
#define bMaximum_0_opsouyxpu ((NU8)IL64(12))
#define bMinimum_0_opsouyxpu ((NU8)IL64(13))
#define bPow_0_opsouyxpu ((NU8)IL64(14))
#define bAtan2_0_opsouyxpu ((NU8)IL64(15))
#define bHypot_0_opsouyxpu ((NU8)IL64(16))
#define bLogaddexp_0_opsouyxpu ((NU8)IL64(17))
#define bCopysign_0_opsouyxpu ((NU8)IL64(18))
#define bNextafter_0_opsouyxpu ((NU8)IL64(19))
#define bBitwiseAnd_0_opsouyxpu ((NU8)IL64(20))
#define bBitwiseOr_0_opsouyxpu ((NU8)IL64(21))
#define bBitwiseXor_0_opsouyxpu ((NU8)IL64(22))
#define bBitwiseLeftShift_0_opsouyxpu ((NU8)IL64(23))
#define bBitwiseRightShift_0_opsouyxpu ((NU8)IL64(24))
#define bComplex_0_opsouyxpu ((NU8)IL64(25))
typedef NU8 Call_0_tap0nnptj1;

#define cSelect_0_tap0nnptj1 ((NU8)IL64(0))
#define cReduce_0_tap0nnptj1 ((NU8)IL64(1))
#define cScan_0_tap0nnptj1 ((NU8)IL64(2))
#define cJoin_0_tap0nnptj1 ((NU8)IL64(3))
#define cTake_0_tap0nnptj1 ((NU8)IL64(4))
#define cSort_0_tap0nnptj1 ((NU8)IL64(5))
#define cArgsort_0_tap0nnptj1 ((NU8)IL64(6))
#define cSearch_0_tap0nnptj1 ((NU8)IL64(7))
#define cMatrixProduct_0_tap0nnptj1 ((NU8)IL64(8))
#define cReshape_0_tap0nnptj1 ((NU8)IL64(9))
#define cPermute_0_tap0nnptj1 ((NU8)IL64(10))
#define cSlice_0_tap0nnptj1 ((NU8)IL64(11))
#define cPick_0_tap0nnptj1 ((NU8)IL64(12))
#define cDiagonal_0_tap0nnptj1 ((NU8)IL64(13))
#define cBroadcast_0_tap0nnptj1 ((NU8)IL64(14))
#define cReal_0_tap0nnptj1 ((NU8)IL64(15))
#define cImag_0_tap0nnptj1 ((NU8)IL64(16))
#define cWrite_0_tap0nnptj1 ((NU8)IL64(17))
#define cWriteWhere_0_tap0nnptj1 ((NU8)IL64(18))
#define cScatter_0_tap0nnptj1 ((NU8)IL64(19))
typedef NU8 ReduceOp_0_opsouyxpu;

#define rSum_0_opsouyxpu ((NU8)IL64(0))
#define rProd_0_opsouyxpu ((NU8)IL64(1))
#define rMax_0_opsouyxpu ((NU8)IL64(2))
#define rMin_0_opsouyxpu ((NU8)IL64(3))
#define rAny_0_opsouyxpu ((NU8)IL64(4))
#define rAll_0_opsouyxpu ((NU8)IL64(5))
#define rArgmax_0_opsouyxpu ((NU8)IL64(6))
#define rArgmin_0_opsouyxpu ((NU8)IL64(7))
typedef struct seq_0_Iyggxd91_tap0nnptj1{
  NI64 len_0;
  X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** data_0;}
seq_0_Iyggxd91_tap0nnptj1;
typedef struct Step_Obj_0_tap0nnptj1{
  StepKind_0_tap0nnptj1 kind_0;
  DType_0_dtyez3dct1 dtype_0;
  seq_0_Iotb7mc_alg6wab0a shape_0;
  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* held_0;
  UnaryOp_0_opsouyxpu unaryOp_0;
  BinaryOp_0_opsouyxpu binaryOp_0;
  Call_0_tap0nnptj1 call_0;
  seq_0_Iotb7mc_alg6wab0a ints_0;
  NB8 flag_0;
  ReduceOp_0_opsouyxpu fold_0;
  seq_0_I59hxbx_tap0nnptj1 path_0;
  seq_0_Iyggxd91_tap0nnptj1 inputs_0;
  NI64 depth_0;
  NI64 at_0;}
Step_Obj_0_tap0nnptj1;
typedef struct X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1{
  NI r_00;
  Step_Obj_0_tap0nnptj1 d_00;}
X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1;
typedef struct Reading_0_tap0nnptj1{
  Call_0_tap0nnptj1 call_0;
  seq_0_Iotb7mc_alg6wab0a ints_0;}
Reading_0_tap0nnptj1;
seq_0_Iotb7mc_alg6wab0a newSeq_1_Ifq0odo1X60Qbody_0_teskjhck21(NI64 sizeX60Qb_5);
static inline seq_0_Ixdx2fh1_alg6wab0a newSeqUninit_0_Im3cqd9X60Qbody_0_teskjhck21(NI64 sizeX60Qb_7);
seq_0_I99ua0k1_dra68ls39 atQ_0_Ivrirwn1_teskjhck21(X60Qt_0_IAarraySX41xisX2e0X2edra68ls39S2_teskjhck21 a_27);
seq_0_Ih8nqox1_dra68ls39 atQ_0_Ihqerio_teskjhck21(X60Qt_0_IAarraySX53tridedX2e0X2edra68ls39S3_teskjhck21 a_30);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_dra68ls39* dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_teskjhck21(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm* dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_dra68ls39 dest_0);
void eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_teskjhck21(X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* dest_0);
X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_teskjhck21(X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* src_0);
void eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** dest_0);
extern NI64 len_4_sysvq0asl(string_0_sysvq0asl s_38);
extern NC8 getQ_10_sysvq0asl(string_0_sysvq0asl s_65, NI64 i_17);
extern NC8 getQX60Qbody_10_sysvq0asl(string_0_sysvq0asl sX60Qb_65, NI64 iX60Qb_17);
extern seq_0_Iotb7mc_alg6wab0a atQ_0_I4zux501_tes7h07pm(X60Qt_0_IAarrayAiS64ZS8_fol00sf7x1 a_31);
static inline openArray_0_Ij9i6zj_alg6wab0a toOpenArray_1_I0f1kd4_ans73xenm(seq_0_Iotb7mc_alg6wab0a* s_13);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_0_Ib5h0g11_ask8eew22(openArray_0_Ij9i6zj_alg6wab0a x_11, Backend_0_dis5o5k5u1 backend_4);
extern __thread X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* exc_0_sysvq0asl;
extern void eQdestroy_1_Iez2nr5_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_7);
extern seq_0_Iotb7mc_alg6wab0a atQ_0_Igs0bam1_ans73xenm(X60Qt_0_IAarrayAiS64ZS2_ans73xenm a_21);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm reshape_1_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_24, seq_0_Iotb7mc_alg6wab0a shape_2);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm slice_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_29, NI64 axis_1, NI64 start_0, NI64 stop_0, NI64 step_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_dra68ls39 strided_0_dra68ls39(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_0);
extern NB8 eqQ_25_Iobtno91_con0ljxz8(seq_0_Iotb7mc_alg6wab0a x_44, seq_0_Iotb7mc_alg6wab0a y_14);
extern N_NOINLINE void __attribute__((noreturn)) failedAssertImpl_0_assy765wm(string_0_sysvq0asl msg_1);
extern seq_0_Iotb7mc_alg6wab0a atQ_0_Iq62prd_ans73xenm(X60Qt_0_IAarrayAiS64ZS1_ans73xenm a_18);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm memory_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_21);
static inline NI64 len_3_I12oavy1_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_15);
extern NB8 sharesMemory_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_20, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* b_9);
static inline void putQ_8_Ijgx1q61_bufycwoyy1(seq_0_Iotb7mc_alg6wab0a* s_11, NI64 i_6, NI64 elem_2);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 toInts_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_83);
static inline NI64* getQ_8_Ii9b88k_ans73xenm(seq_0_Iotb7mc_alg6wab0a* s_9, NI64 i_5);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_dra68ls39 drawText_1_dra68ls39(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_4, NB8 memory_3);
extern NB8 eqQ_21_sysvq0asl(string_0_sysvq0asl a_68, string_0_sysvq0asl b_18);
extern string_0_sysvq0asl newStringOfCap_0_sysvq0asl(NI64 len_8);
extern void add_2_sysvq0asl(string_0_sysvq0asl* s_61, string_0_sysvq0asl part_0);
extern seq_0_Izimvvd1_ans73xenm atQ_0_Imhg7lq1_ask8eew22(X60Qt_0_IAarrayAfS64ZS6_ask8eew22 a_14);
static inline openArray_0_I8jqt5c1_ask5c81m5 toOpenArray_1_I4quhor1_ask8eew22(seq_0_Izimvvd1_ans73xenm* s_3);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_0_I3vc22c1_ask8eew22(openArray_0_I8jqt5c1_ask5c81m5 x_8, Backend_0_dis5o5k5u1 backend_2);
extern void eQdestroy_1_Ittbaxj1_ans73xenm(seq_0_Izimvvd1_ans73xenm s_40);
extern void nimStrDestroy(string_0_sysvq0asl s_49);
extern string_0_sysvq0asl ampQ_3_sysvq0asl(string_0_sysvq0asl a_72, string_0_sysvq0asl b_22);
extern seq_0_Iflf8jf1_con0ljxz8 atQ_0_Imhhfzw1_tes8nmyke(X60Qt_0_IAarrayAboolZS2_tes0qtkz8 a_42);
static inline openArray_0_Ijejnmx1_funtz6gny toOpenArray_1_Im74yr11_priyr5l701(seq_0_Iflf8jf1_con0ljxz8* s_27);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_0_I7qwem5_tesbhq5v41(openArray_0_Ijejnmx1_funtz6gny x_21, Backend_0_dis5o5k5u1 backend_10);
extern void eQdestroy_1_I7a20g9_con0ljxz8(seq_0_Iflf8jf1_con0ljxz8 s_168);
extern seq_0_Iotb7mc_alg6wab0a atQ_0_Icox7x61_ask8eew22(X60Qt_0_IAarrayAiS64ZS3_ask8eew22 a_18);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm to_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_38, Backend_0_dis5o5k5u1 backend_2);
static inline seq_0_Iotb7mc_alg6wab0a newSeqUninit_0_I7whkjh1X60Qbody_0_dra68ls39(NI64 sizeX60Qb_8);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_dra68ls39 draw_3_dra68ls39(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_2, NB8 memory_1, NB8 header_1, NB8 notes_5, NB8 arrows_1, NB8 numbers_1, NI64 edge_2, seq_0_Iotb7mc_alg6wab0a mark_1, string_0_sysvq0asl legend_1, NB8 style_1);
extern DrawOptions_0_dra68ls39 drawOptions_0_dra68ls39(NB8 memory_0, NB8 numbers_0, NB8 style_0, NI64 sel_0, NB8 jumps_0, NB8 ghosts_0, NB8 arrows_0, NB8 notes_0, NB8 tap_0, Look_0_dra68ls39 look_0, string_0_sysvq0asl legend_0, NI64 edge_0, NB8 header_0, seq_0_Iotb7mc_alg6wab0a mark_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_dra68ls39 draw_2_dra68ls39(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_1, DrawOptions_0_dra68ls39* options_1);
extern void eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39(DrawOptions_0_dra68ls39* dest_0);
extern string_0_sysvq0asl withoutStyle_0_dra68ls39(string_0_sysvq0asl svg_0);
extern LongString_0_sysvq0asl const strlit_0_I5360499174155271677_dra68ls39;
extern string_0_sysvq0asl drawCss_0_dra68ls39(void);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm broadcastTo_1_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_32, seq_0_Iotb7mc_alg6wab0a shape_6);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 itemsReadBy_0_dra68ls39(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_3, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* view_0);
extern seq_0_Iotb7mc_alg6wab0a atQ_0_Ivb7rdr1_tap0nnptj1(X60Qt_0_IAarrayAiS64ZS4_tap0nnptj1 a_69);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm copy_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_4);
extern seq_0_Iotb7mc_alg6wab0a atQ_0_Ir0mnj3_teskd4h1p1(X60Qt_0_IAarrayAiS64ZS5_tes0qtkz8 a_39);
static inline void eQwasMoved_1_I5vdnla_alg6wab0a(seq_0_Ixdx2fh1_alg6wab0a* s_12);
extern void eQdestroy_1_Il80but_dra68ls39(seq_0_I99ua0k1_dra68ls39 s_98);
static inline void eQwasMoved_1_Iw1lg1o1_dra68ls39(seq_0_I99ua0k1_dra68ls39* s_99);
extern void eQdestroy_1_Ivioh0a_alg6wab0a(seq_0_Ixdx2fh1_alg6wab0a s_11);
extern seq_0_Iotb7mc_alg6wab0a headAndTail_0_dra68ls39(NI64 n_2, NI64 edge_1, seq_0_Iotb7mc_alg6wab0a between_0);
static inline void eQwasMoved_1_Ia0kll01_alg6wab0a(seq_0_Iotb7mc_alg6wab0a* s_8);
extern seq_0_Iysn62v1_con0ljxz8 atQ_0_Ivk17uy_tes0spfyb(X60Qt_0_IAarraySseqX2e0X2eX49otb7mcS2_cpuy20tdr1 a_14);
extern void eQdestroy_1_Il9fjhi1_con0ljxz8(seq_0_Iysn62v1_con0ljxz8 s_165);
static inline void eQwasMoved_1_I56ilcm1_con0ljxz8(seq_0_Iysn62v1_con0ljxz8* s_166);
extern seq_0_Iotb7mc_alg6wab0a atQ_0_I898dpt1_tes7afvkn1(X60Qt_0_IAarrayAiS64ZS6_tes7afvkn1 a_13);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_1_Ie0g99i1_tes0spfyb(openArray_0_Ij9i6zj_alg6wab0a x_14, DType_0_dtyez3dct1 dtype_8, Backend_0_dis5o5k5u1 backend_12);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm plusQ_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_1, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_1);
extern void eQwasmovedQ_SX53tridedX2e0X2edra68ls39_0_dra68ls39(Strided_0_dra68ls39* dest_0);
extern seq_0_Ixdx2fh1_alg6wab0a atQ_0_Ifpvyyi_dectcgkg81(X60Qt_0_IAarraySstringX2e0X2esysvq0aslS2_dectcgkg81 a_29);
extern string_0_sysvq0asl drawBeside_0_dra68ls39(seq_0_Ih8nqox1_dra68ls39 arrays_0, seq_0_Ixdx2fh1_alg6wab0a between_1, DrawOptions_0_dra68ls39* options_2);
extern void eQdestroy_1_I23jbh2_dra68ls39(seq_0_Ih8nqox1_dra68ls39 s_107);
static inline NI64 memSizeInBytes_0_Iqj0wsf_alg6wab0a(NI64 size_6);
extern void* alloc_1_sysvq0asl(NI64 size_32);
extern X60Qt_0_IAiS64ZSEAnimcallZAfalseZAR17_sysvq0asl oomHandler_0_sysvq0asl;
extern LongString_0_sysvq0asl const strlit_0_I17883998204239970631_alg6wab0a;
extern void eQdestroyQ_SX41xisX2e0X2edra68ls39_0_dra68ls39(Axis_0_dra68ls39* dest_0);
extern void eQdestroyQ_SX53tridedX2e0X2edra68ls39_0_dra68ls39(Strided_0_dra68ls39* dest_0);
static inline NB8 arcDec_0_sysvq0asl(NI64* memLoc_1);
extern void eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1(Array_Obj_0_dis5o5k5u1 dest_0);
extern void deallocFixed_0_sysvq0asl(void* p_30);
extern void eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1(Values_0_val65rcmq1* dest_0);
static inline void arcInc_0_sysvq0asl(NI64* memLoc_0);
extern N_NOINLINE void X60Qini_0_sysvq0asl(void);
extern N_NOINLINE void X60Qini_0_syn1lfpjv(void);
extern N_NOINLINE void X60Qini_0_vfsc9jn7(void);
extern N_NOINLINE void X60Qini_0_nifrvbbuv(void);
extern N_NOINLINE void X60Qini_0_nim09iemr(void);
extern N_NOINLINE void __attribute__((noreturn)) panic_0_sysvq0asl(string_0_sysvq0asl s_81);
extern LongString_0_sysvq0asl const strlit_0_I254376287442003950_bufycwoyy1;
extern LongString_0_sysvq0asl const strlit_0_I5800680306735620323_bufycwoyy1;
extern LongString_0_sysvq0asl const strlit_0_I12772532834582577562_ans73xenm;
extern LongString_0_sysvq0asl const strlit_0_I7548690297617547839_ans73xenm;
LongString_0_sysvq0asl const strlit_0_I7341518879177179200_teskjhck21 = {
  .fullLen_0 = IL64(42), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "shape (2, 2) of int64 on cpu\012  2  4\012  6  8"}
;
LongString_0_sysvq0asl const strlit_0_I12091739704917678316_teskjhck21 = {
  .fullLen_0 = IL64(51), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "memory: 8 items (^ marks the ones the array reads)\012"}
;
LongString_0_sysvq0asl const strlit_0_I6117907535162709605_teskjhck21 = {
  .fullLen_0 = IL64(25), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "  1  2  3  4  5  6  7  8\012"}
;
LongString_0_sysvq0asl const strlit_0_I15364009605256265469_teskjhck21 = {
  .fullLen_0 = IL64(25), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "     ^     ^     ^     ^\012"}
;
LongString_0_sysvq0asl const strlit_0_I16552513143911186006_teskjhck21 = {
  .fullLen_0 = IL64(33), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "strides (4, 2), starts at item 1\012"}
;
LongString_0_sysvq0asl const strlit_0_I12139224148986966926_teskjhck21 = {
  .fullLen_0 = IL64(29), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "shape (2, 2) of int64 on cpu\012"}
;
LongString_0_sysvq0asl const strlit_0_I7832491693892266231_teskjhck21 = {
  .fullLen_0 = IL64(29), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "shape (6,) of float64 on cpu\012"}
;
LongString_0_sysvq0asl const strlit_0_I14208831856358678086_teskjhck21 = {
  .fullLen_0 = IL64(42), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "    1.5   2.25     -3  100.5      0  12346"}
;
LongString_0_sysvq0asl const strlit_0_I2227508456943636454_teskjhck21 = {
  .fullLen_0 = IL64(51), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "memory: 2 items (^ marks the ones the array reads)\012"}
;
LongString_0_sysvq0asl const strlit_0_I8705692903898489402_teskjhck21 = {
  .fullLen_0 = IL64(77), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "  T  F\012  ^  ^\012strides (1,), starts at item 0\012shape (2,) of bool on cpu\012  T  F"}
;
LongString_0_sysvq0asl const strlit_0_I10117948440095369520_teskjhck21 = {
  .fullLen_0 = IL64(32), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "shape (2, 2, 2) of int64 on cpu\012"}
;
LongString_0_sysvq0asl const strlit_0_I18106345595703137718_teskjhck21 = {
  .fullLen_0 = IL64(47), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "axis 0: 0\012  1  2\012  3  4\012axis 0: 1\012  5  6\012  7  8"}
;
LongString_0_sysvq0asl const strlit_0_I82739412475244682_teskjhck21 = {
  .fullLen_0 = IL64(30), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "shape (2, 4) of int64 on tape\012"}
;
LongString_0_sysvq0asl const strlit_0_I559854914137942101_teskjhck21 = {
  .fullLen_0 = IL64(25), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "  1  2  3  4\012  5  6  7  8"}
;
LongString_0_sysvq0asl const strlit_0_I16753254276551098514_teskjhck21 = {
  .fullLen_0 = IL64(22), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "<svg class=\"arr alone\""}
;
LongString_0_sysvq0asl const strlit_0_I4061603929187801004_teskjhck21 = {
  .fullLen_0 = IL64(26), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "prefers-color-scheme: dark"}
;
LongString_0_sysvq0asl const strlit_0_I18326158874391898928_teskjhck21 = {
  .fullLen_0 = IL64(28), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "shape (2, 2) of int64 on cpu"}
;
LongString_0_sysvq0asl const strlit_0_I3315240378654744587_teskjhck21 = {
  .fullLen_0 = IL64(16), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "<g class=\"tile t"}
;
LongString_0_sysvq0asl const strlit_0_I15269803415117061041_teskjhck21 = {
  .fullLen_0 = IL64(9), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "goes down"}
;
LongString_0_sysvq0asl const strlit_0_I16816121873284711710_teskjhck21 = {
  .fullLen_0 = IL64(15), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "of int64 on cpu"}
;
LongString_0_sysvq0asl const strlit_0_I780376017277528851_teskjhck21 = {
  .fullLen_0 = IL64(36), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "axis 0 goes down, axis 1 goes across"}
;
LongString_0_sysvq0asl const strlit_0_I5772676134239007153_teskjhck21 = {
  .fullLen_0 = IL64(14), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "<g class=\"idle"}
;
LongString_0_sysvq0asl const strlit_0_I4075455517051581190_teskjhck21 = {
  .fullLen_0 = IL64(10), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = ">+4</text>"}
;
LongString_0_sysvq0asl const strlit_0_I8963535352876135264_teskjhck21 = {
  .fullLen_0 = IL64(10), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = ">+2</text>"}
;
LongString_0_sysvq0asl const strlit_0_I12935242097729847640_teskjhck21 = {
  .fullLen_0 = IL64(32), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "strides (4, 2), starts at item 1"}
;
LongString_0_sysvq0asl const strlit_0_I9073340620756228784_teskjhck21 = {
  .fullLen_0 = IL64(44), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "a tile in dashes is one the array steps over"}
;
LongString_0_sysvq0asl const strlit_0_I5493991303999193535_teskjhck21 = {
  .fullLen_0 = IL64(16), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "<svg class=\"arr\""}
;
LongString_0_sysvq0asl const strlit_0_I10673671858898567146_teskjhck21 = {
  .fullLen_0 = IL64(14), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = ".arr .t11 rect"}
;
LongString_0_sysvq0asl const strlit_0_I17018909782673499590_teskjhck21 = {
  .fullLen_0 = IL64(15), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "<g class=\"ghost"}
;
LongString_0_sysvq0asl const strlit_0_I7117914827685518484_teskjhck21 = {
  .fullLen_0 = IL64(19), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "<circle class=\"jump"}
;
LongString_0_sysvq0asl const strlit_0_I5778937704123868147_teskjhck21 = {
  .fullLen_0 = IL64(27), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "a tile in dashes is a ghost"}
;
LongString_0_sysvq0asl const strlit_0_I6265665611428012479_teskjhck21 = {
  .fullLen_0 = IL64(37), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "does not say how it keeps its numbers"}
;
LongString_0_sysvq0asl const strlit_0_I10237035648942614420_teskjhck21 = {
  .fullLen_0 = IL64(16), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "of int64 on tape"}
;
LongString_0_sysvq0asl const strlit_0_I12746203178297132096_teskjhck21 = {
  .fullLen_0 = IL64(36), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "axis 0: only the first of 2 is drawn"}
;
LongString_0_sysvq0asl const strlit_0_I457078727208332638_teskjhck21 = {
  .fullLen_0 = IL64(31), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "a grid for each step of axis 2,"}
;
LongString_0_sysvq0asl const strlit_0_I7997386771002997262_teskjhck21 = {
  .fullLen_0 = IL64(21), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "step of axis 1</text>"}
;
LongString_0_sysvq0asl const strlit_0_I2631761188496363954_teskjhck21 = {
  .fullLen_0 = IL64(31), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "rows go down, columns go across"}
;
LongString_0_sysvq0asl const strlit_0_I16149463197127595438_teskjhck21 = {
  .fullLen_0 = IL64(59), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "memory: items 0 to 23 and 59976 to 59999 of 60000 are drawn"}
;
LongString_0_sysvq0asl const strlit_0_I7987745932783107397_teskjhck21 = {
  .fullLen_0 = IL64(47), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "axis 0: 0 to 23 and 276 to 299 of 300 are drawn"}
;
LongString_0_sysvq0asl const strlit_0_I8631498086811914577_teskjhck21 = {
  .fullLen_0 = IL64(47), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "axis 1: 0 to 23 and 176 to 199 of 200 are drawn"}
;
LongString_0_sysvq0asl const strlit_0_I16672943010001951219_teskjhck21 = {
  .fullLen_0 = IL64(12), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "class=\"skip\""}
;
LongString_0_sysvq0asl const strlit_0_I9977464692256813471_teskjhck21 = {
  .fullLen_0 = IL64(46), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "axis 0: 0 to 2 and 297 to 299 of 300 are drawn"}
;
LongString_0_sysvq0asl const strlit_0_I12975707801110137653_teskjhck21 = {
  .fullLen_0 = IL64(58), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "axis 0: 0 to 1, 150 to 151 and 298 to 299 of 300 are drawn"}
;
LongString_0_sysvq0asl const strlit_0_I15008711830682054337_teskjhck21 = {
  .fullLen_0 = IL64(9), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "are drawn"}
;
LongString_0_sysvq0asl const strlit_0_I6917243995073328434_teskjhck21 = {
  .fullLen_0 = IL64(30), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "axis 1: 0 and 3 of 4 are drawn"}
;
LongString_0_sysvq0asl const strlit_0_I7440595182422768309_teskjhck21 = {
  .fullLen_0 = IL64(19), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "fill=\"rgb(255,0,0)\""}
;
LongString_0_sysvq0asl const strlit_0_I9306601105925040693_teskjhck21 = {
  .fullLen_0 = IL64(19), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "fill=\"rgb(0,0,255)\""}
;
LongString_0_sysvq0asl const strlit_0_I404296263343869216_teskjhck21 = {
  .fullLen_0 = IL64(16), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "<rect class=\"px\""}
;
LongString_0_sysvq0asl const strlit_0_I16202880308967620600_teskjhck21 = {
  .fullLen_0 = IL64(15), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "memory: 0 items"}
;
LongString_0_sysvq0asl const strlit_0_I15041252304600081885_teskjhck21 = {
  .fullLen_0 = IL64(12), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "class=\"sign\""}
;
LongString_0_sysvq0asl const strlit_0_I14926014962289486477_teskjhck21 = {
  .fullLen_0 = IL64(18), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "<g class=\"tile t11"}
;
NB8 X60QiniGuard_0_teskjhck21;
NI64 occurrences_0_teskjhck21(string_0_sysvq0asl s_0, string_0_sysvq0asl part_0){
  NI64 result_0;
  result_0 = IL64(0);
  NI64 at_0 = IL64(0);
  NI64 X60Qx_0 = len_4_sysvq0asl(part_0);
  NI64 X60Qx_1 = len_4_sysvq0asl(s_0);
  if  (((NI64)(at_0 + X60Qx_0)) <= X60Qx_1) {
    while  (NIM_TRUE) {
      {
        NB8 same_0 = NIM_TRUE;
        NI64 X60Qx_2 = len_4_sysvq0asl(part_0);
        {
          NI64 X60Qlf_0 = IL64(0);
          NI64 X60Qii_0 = X60Qlf_0;
          if  (X60Qii_0 < X60Qx_2) {
            while  (NIM_TRUE) {
              {
                {
                  NC8 X60Qii_2 = getQ_10_sysvq0asl(s_0, ((NI64)(at_0 + X60Qii_0)));
                  NC8 X60Qii_3 = getQX60Qbody_10_sysvq0asl(part_0, X60Qii_0);
                  if  ((!(X60Qii_2 == X60Qii_3))) {
                    {
                      same_0 = NIM_FALSE;
                      goto XC2QXB4Qlx_3;}}
                  ;}
                X60Qii_0 = ((NI64)(X60Qii_0 + IL64(1)));}
              if (!(X60Qii_0 < X60Qx_2)) break;}}
          ;
          X60Qii_1: ;}
        XC2QXB4Qlx_3: ;
        if  (same_0) {
          {
            result_0 = ((NI64)(result_0 + IL64(1)));
            NI64 X60Qx_5 = len_4_sysvq0asl(part_0);
            at_0 = ((NI64)(at_0 + X60Qx_5));}}
        else {
          {
            at_0 = ((NI64)(at_0 + IL64(1)));}}
        ;}
      X60Qx_0 = len_4_sysvq0asl(part_0);
      X60Qx_1 = len_4_sysvq0asl(s_0);
      if (!(((NI64)(at_0 + X60Qx_0)) <= X60Qx_1)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  return result_0;}
NB8 has_0_teskjhck21(string_0_sysvq0asl s_1, string_0_sysvq0asl part_1){
  NB8 result_2;
  NI64 X60Qx_6 = occurrences_0_teskjhck21(s_1, part_1);
  result_2 = (IL64(0) < X60Qx_6);
  return result_2;}
ErrorCode_0_sysvq0asl run_0_teskjhck21(void){
  seq_0_Iotb7mc_alg6wab0a X60Qx_7 = atQ_0_I4zux501_tes7h07pm((X60Qt_0_IAarrayAiS64ZS8_fol00sf7x1){
    .a = {
      IL64(1), IL64(2), IL64(3), IL64(4), IL64(5), IL64(6), IL64(7), IL64(8)}}
  );
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_8 = toOpenArray_1_I0f1kd4_ans73xenm((&X60Qx_7));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_9 = asarray_0_Ib5h0g11_ask8eew22(X60Qx_8, IL64(0));
  if  (X60Qx_9.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_0 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_9);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
    exc_0_sysvq0asl = X60QexitExc_0;
    return X60Qx_9.fld_0;}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_10 = atQ_0_Igs0bam1_ans73xenm((X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
    .a = {
      IL64(2), IL64(4)}}
  );
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm a_1 = reshape_1_bachjlq201(X60Qx_9.fld_1, X60Qx_10);
  if  (a_1.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_1 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(a_1);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_9);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
    exc_0_sysvq0asl = X60QexitExc_1;
    return a_1.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm odd_0 = slice_0_bachjlq201(a_1.fld_1, IL64(1), IL64(1), ((NI64)(IL64(-9223372036854775807) - IL64(1))), IL64(2));
  if  (odd_0.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_2 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(odd_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(a_1);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_9);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
    exc_0_sysvq0asl = X60QexitExc_2;
    return odd_0.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_dra68ls39 s_3 = strided_0_dra68ls39(odd_0.fld_1);
  if  (s_3.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_3 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21((&s_3));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(odd_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(a_1);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_9);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
    exc_0_sysvq0asl = X60QexitExc_3;
    return s_3.fld_0;}
  ;
  {
    if  ((!s_3.fld_1.viewed_0)) {
      {
        goto X60QL_12;}}
    ;
    {
      seq_0_Iotb7mc_alg6wab0a X60Qx_13 = atQ_0_Igs0bam1_ans73xenm((X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
        .a = {
          IL64(2), IL64(2)}}
      );
      NB8 X60Qx_14 = eqQ_25_Iobtno91_con0ljxz8(s_3.fld_1.shape_0, X60Qx_13);
      if  ((!X60Qx_14)) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_4 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_13);
          exc_0_sysvq0asl = X60QexitExc_4;
          goto X60QL_12;}}
      ;
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_13);}
    {
      seq_0_Iotb7mc_alg6wab0a X60Qx_15 = atQ_0_Igs0bam1_ans73xenm((X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
        .a = {
          IL64(4), IL64(2)}}
      );
      NB8 X60Qx_16 = eqQ_25_Iobtno91_con0ljxz8(s_3.fld_1.strides_0, X60Qx_15);
      if  ((!X60Qx_16)) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_5 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_15);
          exc_0_sysvq0asl = X60QexitExc_5;
          goto X60QL_12;}}
      ;
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_15);}
    if  (s_3.fld_1.offset_0 == IL64(1)) {
      {
        goto X60QL_11;}}
    ;
    X60QL_12: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );}
  X60QL_11: ;
  {
    seq_0_Iotb7mc_alg6wab0a X60Qx_19 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
      .a = {
        IL64(8)}}
    );
    NB8 X60Qx_20 = eqQ_25_Iobtno91_con0ljxz8(s_3.fld_1.memory_0.shape_0, X60Qx_19);
    if  ((!X60Qx_20)) {
      {
        goto X60QL_18;}}
    ;
    {
      seq_0_Iotb7mc_alg6wab0a X60Qx_21 = atQ_0_I4zux501_tes7h07pm((X60Qt_0_IAarrayAiS64ZS8_fol00sf7x1){
        .a = {
          ((NI64)IL64(1)), IL64(2), IL64(3), IL64(4), IL64(5), IL64(6), IL64(7), IL64(8)}}
      );
      NB8 X60Qx_22 = eqQ_25_Iobtno91_con0ljxz8(s_3.fld_1.memory_0.i_0, X60Qx_21);
      if  (X60Qx_22) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_6 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_21);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_19);
          exc_0_sysvq0asl = X60QexitExc_6;
          goto X60QL_17;}}
      ;
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_21);}
    X60QL_18: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_19);}
  X60QL_17: ;
  {
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm X60Qx_25 = memory_0_bachjlq201(odd_0.fld_1);
    if  (X60Qx_25.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_7 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_teskjhck21((&X60Qx_25));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21((&s_3));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(odd_0);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(a_1);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_10);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_9);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
      exc_0_sysvq0asl = X60QexitExc_7;
      return X60Qx_25.fld_0;}
    ;
    NI64 X60Qx_26 = len_3_I12oavy1_alg6wab0a(X60Qx_25.fld_1.i_0);
    if  ((!(X60Qx_26 == IL64(8)))) {
      {
        goto X60QL_24;}}
    ;
    {
      NB8 X60Qx_27 = sharesMemory_0_bachjlq201(odd_0.fld_1, a_1.fld_1);
      if  (X60Qx_27) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_8 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_teskjhck21((&X60Qx_25));
          exc_0_sysvq0asl = X60QexitExc_8;
          goto X60QL_23;}}
      ;}
    X60QL_24: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_teskjhck21((&X60Qx_25));}
  X60QL_23: ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm copyOfMemory_0 = memory_0_bachjlq201(a_1.fld_1);
  if  (copyOfMemory_0.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_9 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_teskjhck21((&copyOfMemory_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21((&s_3));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(odd_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(a_1);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_9);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
    exc_0_sysvq0asl = X60QexitExc_9;
    return copyOfMemory_0.fld_0;}
  ;
  putQ_8_Ijgx1q61_bufycwoyy1((&copyOfMemory_0.fld_1.i_0), IL64(0), IL64(99));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 X60Qx_28 = toInts_0_funtz6gny(a_1.fld_1);
  if  (X60Qx_28.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_10 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_28);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_teskjhck21((&copyOfMemory_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21((&s_3));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(odd_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(a_1);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_9);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
    exc_0_sysvq0asl = X60QexitExc_10;
    return X60Qx_28.fld_0;}
  ;
  NI64* X60Qx_29 = getQ_8_Ii9b88k_ans73xenm((&X60Qx_28.fld_1), IL64(0));
  if  ((!((*X60Qx_29) == IL64(1)))) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_dra68ls39 X60Qx_30 = drawText_1_dra68ls39(odd_0.fld_1, NIM_FALSE);
  if  (X60Qx_30.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_11 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_28);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_teskjhck21((&copyOfMemory_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21((&s_3));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(odd_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(a_1);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_9);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
    exc_0_sysvq0asl = X60QexitExc_11;
    return X60Qx_30.fld_0;}
  ;
  NB8 X60Qx_31 = eqQ_21_sysvq0asl(X60Qx_30.fld_1, (string_0_sysvq0asl){
    .bytes_0 = 2891422494116836350ull, .more_0 = (&strlit_0_I7341518879177179200_teskjhck21)}
  );
  if  ((!X60Qx_31)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_dra68ls39 X60Qx_32 = drawText_1_dra68ls39(odd_0.fld_1, NIM_TRUE);
  if  (X60Qx_32.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_12 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_28);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_teskjhck21((&copyOfMemory_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21((&s_3));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(odd_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(a_1);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_9);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
    exc_0_sysvq0asl = X60QexitExc_12;
    return X60Qx_32.fld_0;}
  ;
  string_0_sysvq0asl X60Qdc_1 = newStringOfCap_0_sysvq0asl(IL64(176));
  add_2_sysvq0asl((&X60Qdc_1), (string_0_sysvq0asl){
    .bytes_0 = 4213524749284109822ull, .more_0 = (&strlit_0_I12091739704917678316_teskjhck21)}
  );
  add_2_sysvq0asl((&X60Qdc_1), (string_0_sysvq0asl){
    .bytes_0 = 2319952080684458238ull, .more_0 = (&strlit_0_I6117907535162709605_teskjhck21)}
  );
  add_2_sysvq0asl((&X60Qdc_1), (string_0_sysvq0asl){
    .bytes_0 = 2332336979374514430ull, .more_0 = (&strlit_0_I15364009605256265469_teskjhck21)}
  );
  add_2_sysvq0asl((&X60Qdc_1), (string_0_sysvq0asl){
    .bytes_0 = 8315162691064067070ull, .more_0 = (&strlit_0_I16552513143911186006_teskjhck21)}
  );
  add_2_sysvq0asl((&X60Qdc_1), (string_0_sysvq0asl){
    .bytes_0 = 2891422494116836350ull, .more_0 = (&strlit_0_I12139224148986966926_teskjhck21)}
  );
  add_2_sysvq0asl((&X60Qdc_1), (string_0_sysvq0asl){
    .bytes_0 = 735247961820241927ull, .more_0 = NIM_NIL}
  );
  add_2_sysvq0asl((&X60Qdc_1), (string_0_sysvq0asl){
    .bytes_0 = 15797921414914054ull, .more_0 = NIM_NIL}
  );
  NB8 X60Qx_33 = eqQ_21_sysvq0asl(X60Qx_32.fld_1, X60Qdc_1);
  if  ((!X60Qx_33)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  seq_0_Izimvvd1_ans73xenm X60Qx_34 = atQ_0_Imhg7lq1_ask8eew22((X60Qt_0_IAarrayAfS64ZS6_ask8eew22){
    .a = {
      1.5, 2.25, -3.0, 100.5, 0.004, 12345.6}}
  );
  openArray_0_I8jqt5c1_ask5c81m5 X60Qx_35 = toOpenArray_1_I4quhor1_ask8eew22((&X60Qx_34));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_36 = asarray_0_I3vc22c1_ask8eew22(X60Qx_35, IL64(0));
  if  (X60Qx_36.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_13 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_36);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_34);
    nimStrDestroy(X60Qdc_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_28);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_teskjhck21((&copyOfMemory_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21((&s_3));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(odd_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(a_1);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_9);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
    exc_0_sysvq0asl = X60QexitExc_13;
    return X60Qx_36.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_dra68ls39 X60Qx_37 = drawText_1_dra68ls39(X60Qx_36.fld_1, NIM_FALSE);
  if  (X60Qx_37.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_14 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_36);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_34);
    nimStrDestroy(X60Qdc_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_28);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_teskjhck21((&copyOfMemory_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21((&s_3));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(odd_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(a_1);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_9);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
    exc_0_sysvq0asl = X60QexitExc_14;
    return X60Qx_37.fld_0;}
  ;
  string_0_sysvq0asl X60Qx_38 = ampQ_3_sysvq0asl((string_0_sysvq0asl){
    .bytes_0 = 2891422494116836350ull, .more_0 = (&strlit_0_I7832491693892266231_teskjhck21)}
  , (string_0_sysvq0asl){
    .bytes_0 = 3832054346986561790ull, .more_0 = (&strlit_0_I14208831856358678086_teskjhck21)}
  );
  NB8 X60Qx_39 = eqQ_21_sysvq0asl(X60Qx_37.fld_1, X60Qx_38);
  if  ((!X60Qx_39)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  seq_0_Iflf8jf1_con0ljxz8 X60Qx_40 = atQ_0_Imhhfzw1_tes8nmyke((X60Qt_0_IAarrayAboolZS2_tes0qtkz8){
    .a = {
      NIM_TRUE, NIM_FALSE}}
  );
  openArray_0_Ijejnmx1_funtz6gny X60Qx_41 = toOpenArray_1_Im74yr11_priyr5l701((&X60Qx_40));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_42 = asarray_0_I7qwem5_tesbhq5v41(X60Qx_41, IL64(0));
  if  (X60Qx_42.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_15 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_42);
    eQdestroy_1_I7a20g9_con0ljxz8(X60Qx_40);
    nimStrDestroy(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_36);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_34);
    nimStrDestroy(X60Qdc_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_28);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_teskjhck21((&copyOfMemory_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21((&s_3));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(odd_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(a_1);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_9);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
    exc_0_sysvq0asl = X60QexitExc_15;
    return X60Qx_42.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_dra68ls39 X60Qx_43 = drawText_1_dra68ls39(X60Qx_42.fld_1, NIM_TRUE);
  if  (X60Qx_43.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_16 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_43);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_42);
    eQdestroy_1_I7a20g9_con0ljxz8(X60Qx_40);
    nimStrDestroy(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_36);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_34);
    nimStrDestroy(X60Qdc_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_28);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_teskjhck21((&copyOfMemory_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21((&s_3));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(odd_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(a_1);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_9);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
    exc_0_sysvq0asl = X60QexitExc_16;
    return X60Qx_43.fld_0;}
  ;
  string_0_sysvq0asl X60Qx_44 = ampQ_3_sysvq0asl((string_0_sysvq0asl){
    .bytes_0 = 4213524749284109822ull, .more_0 = (&strlit_0_I2227508456943636454_teskjhck21)}
  , (string_0_sysvq0asl){
    .bytes_0 = 740314511971459326ull, .more_0 = (&strlit_0_I8705692903898489402_teskjhck21)}
  );
  NB8 X60Qx_45 = eqQ_21_sysvq0asl(X60Qx_43.fld_1, X60Qx_44);
  if  ((!X60Qx_45)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_46 = atQ_0_Icox7x61_ask8eew22((X60Qt_0_IAarrayAiS64ZS3_ask8eew22){
    .a = {
      IL64(2), IL64(2), IL64(2)}}
  );
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_47 = reshape_1_bachjlq201(a_1.fld_1, X60Qx_46);
  if  (X60Qx_47.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_17 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_47);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_46);
    nimStrDestroy(X60Qx_44);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_43);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_42);
    eQdestroy_1_I7a20g9_con0ljxz8(X60Qx_40);
    nimStrDestroy(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_36);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_34);
    nimStrDestroy(X60Qdc_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_28);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_teskjhck21((&copyOfMemory_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21((&s_3));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(odd_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(a_1);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_9);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
    exc_0_sysvq0asl = X60QexitExc_17;
    return X60Qx_47.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_dra68ls39 X60Qx_48 = drawText_1_dra68ls39(X60Qx_47.fld_1, NIM_FALSE);
  if  (X60Qx_48.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_18 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_47);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_46);
    nimStrDestroy(X60Qx_44);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_43);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_42);
    eQdestroy_1_I7a20g9_con0ljxz8(X60Qx_40);
    nimStrDestroy(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_36);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_34);
    nimStrDestroy(X60Qdc_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_28);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_teskjhck21((&copyOfMemory_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21((&s_3));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(odd_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(a_1);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_9);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
    exc_0_sysvq0asl = X60QexitExc_18;
    return X60Qx_48.fld_0;}
  ;
  string_0_sysvq0asl X60Qx_49 = ampQ_3_sysvq0asl((string_0_sysvq0asl){
    .bytes_0 = 2891422494116836350ull, .more_0 = (&strlit_0_I10117948440095369520_teskjhck21)}
  , (string_0_sysvq0asl){
    .bytes_0 = 4192886933144756734ull, .more_0 = (&strlit_0_I18106345595703137718_teskjhck21)}
  );
  NB8 X60Qx_50 = eqQ_21_sysvq0asl(X60Qx_48.fld_1, X60Qx_49);
  if  ((!X60Qx_50)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_51 = to_0_bachjlq201(a_1.fld_1, IL64(1));
  if  (X60Qx_51.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_19 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_51);
    nimStrDestroy(X60Qx_49);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_47);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_46);
    nimStrDestroy(X60Qx_44);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_43);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_42);
    eQdestroy_1_I7a20g9_con0ljxz8(X60Qx_40);
    nimStrDestroy(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_36);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_34);
    nimStrDestroy(X60Qdc_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_28);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_teskjhck21((&copyOfMemory_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21((&s_3));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(odd_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(a_1);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_9);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
    exc_0_sysvq0asl = X60QexitExc_19;
    return X60Qx_51.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_dra68ls39 X60Qx_52 = drawText_1_dra68ls39(X60Qx_51.fld_1, NIM_TRUE);
  if  (X60Qx_52.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_20 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_52);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_51);
    nimStrDestroy(X60Qx_49);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_47);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_46);
    nimStrDestroy(X60Qx_44);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_43);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_42);
    eQdestroy_1_I7a20g9_con0ljxz8(X60Qx_40);
    nimStrDestroy(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_36);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_34);
    nimStrDestroy(X60Qdc_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_28);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_teskjhck21((&copyOfMemory_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21((&s_3));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(odd_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(a_1);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_9);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
    exc_0_sysvq0asl = X60QexitExc_20;
    return X60Qx_52.fld_0;}
  ;
  string_0_sysvq0asl X60Qx_53 = ampQ_3_sysvq0asl((string_0_sysvq0asl){
    .bytes_0 = 2891422494116836350ull, .more_0 = (&strlit_0_I82739412475244682_teskjhck21)}
  , (string_0_sysvq0asl){
    .bytes_0 = 2319952080684458238ull, .more_0 = (&strlit_0_I559854914137942101_teskjhck21)}
  );
  NB8 X60Qx_54 = eqQ_21_sysvq0asl(X60Qx_52.fld_1, X60Qx_53);
  if  ((!X60Qx_54)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_55 = newSeqUninit_0_I7whkjh1X60Qbody_0_dra68ls39(IL64(0));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_dra68ls39 bare_0 = draw_3_dra68ls39(odd_0.fld_1, NIM_FALSE, NIM_TRUE, NIM_FALSE, NIM_TRUE, NIM_TRUE, IL64(0), X60Qx_55, (string_0_sysvq0asl){
    .bytes_0 = 0ull, .more_0 = NIM_NIL}
  , NIM_TRUE);
  if  (bare_0.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_21 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(bare_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_55);
    nimStrDestroy(X60Qx_53);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_52);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_51);
    nimStrDestroy(X60Qx_49);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_47);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_46);
    nimStrDestroy(X60Qx_44);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_43);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_42);
    eQdestroy_1_I7a20g9_con0ljxz8(X60Qx_40);
    nimStrDestroy(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_36);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_34);
    nimStrDestroy(X60Qdc_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_28);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_teskjhck21((&copyOfMemory_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21((&s_3));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(odd_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(a_1);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_9);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
    exc_0_sysvq0asl = X60QexitExc_21;
    return bare_0.fld_0;}
  ;
  {
    NB8 X60Qx_58 = has_0_teskjhck21(bare_0.fld_1, (string_0_sysvq0asl){
      .bytes_0 = 7810121807531556094ull, .more_0 = (&strlit_0_I16753254276551098514_teskjhck21)}
    );
    if  ((!X60Qx_58)) {
      {
        goto X60QL_57;}}
    ;
    {
      NB8 X60Qx_59 = has_0_teskjhck21(bare_0.fld_1, (string_0_sysvq0asl){
        .bytes_0 = 4496119071899859975ull, .more_0 = NIM_NIL}
      );
      if  ((!X60Qx_59)) {
        {
          goto X60QL_57;}}
      ;}
    {
      NB8 X60Qx_60 = has_0_teskjhck21(bare_0.fld_1, (string_0_sysvq0asl){
        .bytes_0 = 8318822952169795838ull, .more_0 = (&strlit_0_I4061603929187801004_teskjhck21)}
      );
      if  (X60Qx_60) {
        {
          goto X60QL_56;}}
      ;}
    X60QL_57: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );}
  X60QL_56: ;
  NB8 X60Qx_61 = has_0_teskjhck21(bare_0.fld_1, (string_0_sysvq0asl){
    .bytes_0 = 2891422494116836350ull, .more_0 = (&strlit_0_I18326158874391898928_teskjhck21)}
  );
  if  ((!X60Qx_61)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  {
    NI64 X60Qx_64 = occurrences_0_teskjhck21(bare_0.fld_1, (string_0_sysvq0asl){
      .bytes_0 = 8314045560103845118ull, .more_0 = (&strlit_0_I3315240378654744587_teskjhck21)}
    );
    if  ((!(X60Qx_64 == IL64(4)))) {
      {
        goto X60QL_63;}}
    ;
    {
      NB8 X60Qx_65 = has_0_teskjhck21(bare_0.fld_1, (string_0_sysvq0asl){
        .bytes_0 = 34184295084289286ull, .more_0 = NIM_NIL}
      );
      if  (X60Qx_65) {
        {
          goto X60QL_63;}}
      ;}
    {
      NB8 X60Qx_66 = has_0_teskjhck21(bare_0.fld_1, (string_0_sysvq0asl){
        .bytes_0 = 8315162691064066823ull, .more_0 = NIM_NIL}
      );
      if  ((!X60Qx_66)) {
        {
          goto X60QL_62;}}
      ;}
    X60QL_63: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );}
  X60QL_62: ;
  NB8 X60Qx_67 = has_0_teskjhck21(bare_0.fld_1, (string_0_sysvq0asl){
    .bytes_0 = 8026576115876194302ull, .more_0 = (&strlit_0_I15269803415117061041_teskjhck21)}
  );
  if  ((!(!X60Qx_67))) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_68 = newSeqUninit_0_I7whkjh1X60Qbody_0_dra68ls39(IL64(0));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_dra68ls39 X60Qx_69 = draw_3_dra68ls39(odd_0.fld_1, NIM_FALSE, NIM_FALSE, NIM_FALSE, NIM_TRUE, NIM_TRUE, IL64(0), X60Qx_68, (string_0_sysvq0asl){
    .bytes_0 = 0ull, .more_0 = NIM_NIL}
  , NIM_TRUE);
  if  (X60Qx_69.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_22 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_69);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(bare_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_55);
    nimStrDestroy(X60Qx_53);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_52);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_51);
    nimStrDestroy(X60Qx_49);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_47);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_46);
    nimStrDestroy(X60Qx_44);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_43);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_42);
    eQdestroy_1_I7a20g9_con0ljxz8(X60Qx_40);
    nimStrDestroy(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_36);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_34);
    nimStrDestroy(X60Qdc_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_28);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_teskjhck21((&copyOfMemory_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21((&s_3));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(odd_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(a_1);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_9);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
    exc_0_sysvq0asl = X60QexitExc_22;
    return X60Qx_69.fld_0;}
  ;
  NB8 X60Qx_70 = has_0_teskjhck21(X60Qx_69.fld_1, (string_0_sysvq0asl){
    .bytes_0 = 3923882573140750334ull, .more_0 = (&strlit_0_I16816121873284711710_teskjhck21)}
  );
  if  ((!(!X60Qx_70))) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_71 = newSeqUninit_0_I7whkjh1X60Qbody_0_dra68ls39(IL64(0));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_dra68ls39 X60Qx_72 = draw_3_dra68ls39(odd_0.fld_1, NIM_FALSE, NIM_TRUE, NIM_TRUE, NIM_TRUE, NIM_TRUE, IL64(0), X60Qx_71, (string_0_sysvq0asl){
    .bytes_0 = 0ull, .more_0 = NIM_NIL}
  , NIM_TRUE);
  if  (X60Qx_72.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_23 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_72);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_69);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(bare_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_55);
    nimStrDestroy(X60Qx_53);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_52);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_51);
    nimStrDestroy(X60Qx_49);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_47);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_46);
    nimStrDestroy(X60Qx_44);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_43);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_42);
    eQdestroy_1_I7a20g9_con0ljxz8(X60Qx_40);
    nimStrDestroy(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_36);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_34);
    nimStrDestroy(X60Qdc_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_28);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_teskjhck21((&copyOfMemory_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21((&s_3));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(odd_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(a_1);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_9);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
    exc_0_sysvq0asl = X60QexitExc_23;
    return X60Qx_72.fld_0;}
  ;
  NB8 X60Qx_73 = has_0_teskjhck21(X60Qx_72.fld_1, (string_0_sysvq0asl){
    .bytes_0 = 2319389488158630398ull, .more_0 = (&strlit_0_I780376017277528851_teskjhck21)}
  );
  if  ((!X60Qx_73)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_74 = newSeqUninit_0_I7whkjh1X60Qbody_0_dra68ls39(IL64(0));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_dra68ls39 X60Qx_75 = draw_3_dra68ls39(odd_0.fld_1, NIM_TRUE, NIM_TRUE, NIM_FALSE, NIM_TRUE, NIM_TRUE, IL64(1), X60Qx_74, (string_0_sysvq0asl){
    .bytes_0 = 0ull, .more_0 = NIM_NIL}
  , NIM_TRUE);
  if  (X60Qx_75.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_24 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_75);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_74);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_72);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_69);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(bare_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_55);
    nimStrDestroy(X60Qx_53);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_52);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_51);
    nimStrDestroy(X60Qx_49);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_47);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_46);
    nimStrDestroy(X60Qx_44);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_43);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_42);
    eQdestroy_1_I7a20g9_con0ljxz8(X60Qx_40);
    nimStrDestroy(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_36);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_34);
    nimStrDestroy(X60Qdc_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_28);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_teskjhck21((&copyOfMemory_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21((&s_3));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(odd_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(a_1);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_9);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
    exc_0_sysvq0asl = X60QexitExc_24;
    return X60Qx_75.fld_0;}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_76 = newSeqUninit_0_I7whkjh1X60Qbody_0_dra68ls39(IL64(0));
  DrawOptions_0_dra68ls39 X60Qx_77 = drawOptions_0_dra68ls39(NIM_TRUE, NIM_TRUE, NIM_TRUE, IL64(-1), NIM_TRUE, NIM_TRUE, NIM_TRUE, NIM_FALSE, NIM_FALSE, IL64(0), (string_0_sysvq0asl){
    .bytes_0 = 0ull, .more_0 = NIM_NIL}
  , IL64(1), NIM_TRUE, X60Qx_76);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_dra68ls39 X60Qx_78 = draw_2_dra68ls39(odd_0.fld_1, (&X60Qx_77));
  if  (X60Qx_78.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_25 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_78);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_77));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_76);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_75);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_74);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_72);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_69);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(bare_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_55);
    nimStrDestroy(X60Qx_53);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_52);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_51);
    nimStrDestroy(X60Qx_49);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_47);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_46);
    nimStrDestroy(X60Qx_44);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_43);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_42);
    eQdestroy_1_I7a20g9_con0ljxz8(X60Qx_40);
    nimStrDestroy(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_36);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_34);
    nimStrDestroy(X60Qdc_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_28);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_teskjhck21((&copyOfMemory_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21((&s_3));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(odd_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(a_1);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_9);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
    exc_0_sysvq0asl = X60QexitExc_25;
    return X60Qx_78.fld_0;}
  ;
  NB8 X60Qx_79 = eqQ_21_sysvq0asl(X60Qx_75.fld_1, X60Qx_78.fld_1);
  if  ((!X60Qx_79)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_80 = newSeqUninit_0_I7whkjh1X60Qbody_0_dra68ls39(IL64(0));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_dra68ls39 X60Qx_81 = draw_3_dra68ls39(odd_0.fld_1, NIM_TRUE, NIM_TRUE, NIM_FALSE, NIM_TRUE, NIM_TRUE, IL64(0), X60Qx_80, (string_0_sysvq0asl){
    .bytes_0 = 0ull, .more_0 = NIM_NIL}
  , NIM_TRUE);
  if  (X60Qx_81.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_26 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_81);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_80);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_78);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_77));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_76);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_75);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_74);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_72);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_69);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(bare_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_55);
    nimStrDestroy(X60Qx_53);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_52);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_51);
    nimStrDestroy(X60Qx_49);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_47);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_46);
    nimStrDestroy(X60Qx_44);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_43);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_42);
    eQdestroy_1_I7a20g9_con0ljxz8(X60Qx_40);
    nimStrDestroy(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_36);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_34);
    nimStrDestroy(X60Qdc_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_28);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_teskjhck21((&copyOfMemory_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21((&s_3));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(odd_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(a_1);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_9);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
    exc_0_sysvq0asl = X60QexitExc_26;
    return X60Qx_81.fld_0;}
  ;
  string_0_sysvq0asl X60Qx_82 = withoutStyle_0_dra68ls39(X60Qx_81.fld_1);
  seq_0_Iotb7mc_alg6wab0a X60Qx_83 = newSeqUninit_0_I7whkjh1X60Qbody_0_dra68ls39(IL64(0));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_dra68ls39 X60Qx_84 = draw_3_dra68ls39(odd_0.fld_1, NIM_TRUE, NIM_TRUE, NIM_FALSE, NIM_TRUE, NIM_TRUE, IL64(0), X60Qx_83, (string_0_sysvq0asl){
    .bytes_0 = 0ull, .more_0 = NIM_NIL}
  , NIM_FALSE);
  if  (X60Qx_84.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_27 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_84);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_83);
    nimStrDestroy(X60Qx_82);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_81);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_80);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_78);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_77));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_76);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_75);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_74);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_72);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_69);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(bare_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_55);
    nimStrDestroy(X60Qx_53);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_52);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_51);
    nimStrDestroy(X60Qx_49);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_47);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_46);
    nimStrDestroy(X60Qx_44);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_43);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_42);
    eQdestroy_1_I7a20g9_con0ljxz8(X60Qx_40);
    nimStrDestroy(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_36);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_34);
    nimStrDestroy(X60Qdc_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_28);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_teskjhck21((&copyOfMemory_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21((&s_3));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(odd_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(a_1);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_9);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
    exc_0_sysvq0asl = X60QexitExc_27;
    return X60Qx_84.fld_0;}
  ;
  NB8 X60Qx_85 = eqQ_21_sysvq0asl(X60Qx_82, X60Qx_84.fld_1);
  if  ((!X60Qx_85)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_86 = newSeqUninit_0_I7whkjh1X60Qbody_0_dra68ls39(IL64(0));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_dra68ls39 svg_0 = draw_3_dra68ls39(odd_0.fld_1, NIM_TRUE, NIM_TRUE, NIM_TRUE, NIM_TRUE, NIM_TRUE, IL64(0), X60Qx_86, (string_0_sysvq0asl){
    .bytes_0 = 0ull, .more_0 = NIM_NIL}
  , NIM_TRUE);
  if  (svg_0.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_28 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(svg_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_86);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_84);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_83);
    nimStrDestroy(X60Qx_82);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_81);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_80);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_78);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_77));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_76);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_75);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_74);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_72);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_69);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(bare_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_55);
    nimStrDestroy(X60Qx_53);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_52);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_51);
    nimStrDestroy(X60Qx_49);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_47);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_46);
    nimStrDestroy(X60Qx_44);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_43);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_42);
    eQdestroy_1_I7a20g9_con0ljxz8(X60Qx_40);
    nimStrDestroy(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_36);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_34);
    nimStrDestroy(X60Qdc_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_28);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_teskjhck21((&copyOfMemory_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21((&s_3));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(odd_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(a_1);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_9);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
    exc_0_sysvq0asl = X60QexitExc_28;
    return svg_0.fld_0;}
  ;
  NI64 X60Qx_87 = occurrences_0_teskjhck21(svg_0.fld_1, (string_0_sysvq0asl){
    .bytes_0 = 8314045560103845118ull, .more_0 = (&strlit_0_I5772676134239007153_teskjhck21)}
  );
  if  ((!(X60Qx_87 == IL64(4)))) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  NI64 X60Qx_88 = occurrences_0_teskjhck21(svg_0.fld_1, (string_0_sysvq0asl){
    .bytes_0 = 8314045560103845118ull, .more_0 = (&strlit_0_I3315240378654744587_teskjhck21)}
  );
  if  ((!(X60Qx_88 == ((NI64)(IL64(4) + IL64(4)))))) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  NI64 X60Qx_89 = occurrences_0_teskjhck21(svg_0.fld_1, (string_0_sysvq0asl){
    .bytes_0 = 7142823858069847294ull, .more_0 = (&strlit_0_I5360499174155271677_dra68ls39)}
  );
  if  ((!(X60Qx_89 == IL64(2)))) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  {
    NB8 X60Qx_92 = has_0_teskjhck21(svg_0.fld_1, (string_0_sysvq0asl){
      .bytes_0 = 7310520030748950270ull, .more_0 = (&strlit_0_I4075455517051581190_teskjhck21)}
    );
    if  ((!X60Qx_92)) {
      {
        goto X60QL_91;}}
    ;
    {
      NB8 X60Qx_93 = has_0_teskjhck21(svg_0.fld_1, (string_0_sysvq0asl){
        .bytes_0 = 7310520030715395838ull, .more_0 = (&strlit_0_I8963535352876135264_teskjhck21)}
      );
      if  (X60Qx_93) {
        {
          goto X60QL_90;}}
      ;}
    X60QL_91: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );}
  X60QL_90: ;
  NB8 X60Qx_94 = has_0_teskjhck21(svg_0.fld_1, (string_0_sysvq0asl){
    .bytes_0 = 8315162691064067070ull, .more_0 = (&strlit_0_I12935242097729847640_teskjhck21)}
  );
  if  ((!X60Qx_94)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  NB8 X60Qx_95 = has_0_teskjhck21(svg_0.fld_1, (string_0_sysvq0asl){
    .bytes_0 = 2319389488158630398ull, .more_0 = (&strlit_0_I780376017277528851_teskjhck21)}
  );
  if  ((!X60Qx_95)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  NB8 X60Qx_96 = has_0_teskjhck21(svg_0.fld_1, (string_0_sysvq0asl){
    .bytes_0 = 2334391182037115390ull, .more_0 = (&strlit_0_I9073340620756228784_teskjhck21)}
  );
  if  ((!X60Qx_96)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_97 = newSeqUninit_0_I7whkjh1X60Qbody_0_dra68ls39(IL64(0));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_dra68ls39 plain_0 = draw_3_dra68ls39(odd_0.fld_1, NIM_TRUE, NIM_TRUE, NIM_FALSE, NIM_TRUE, NIM_TRUE, IL64(0), X60Qx_97, (string_0_sysvq0asl){
    .bytes_0 = 0ull, .more_0 = NIM_NIL}
  , NIM_FALSE);
  if  (plain_0.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_29 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(plain_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_97);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(svg_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_86);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_84);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_83);
    nimStrDestroy(X60Qx_82);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_81);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_80);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_78);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_77));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_76);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_75);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_74);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_72);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_69);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(bare_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_55);
    nimStrDestroy(X60Qx_53);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_52);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_51);
    nimStrDestroy(X60Qx_49);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_47);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_46);
    nimStrDestroy(X60Qx_44);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_43);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_42);
    eQdestroy_1_I7a20g9_con0ljxz8(X60Qx_40);
    nimStrDestroy(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_36);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_34);
    nimStrDestroy(X60Qdc_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_28);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_teskjhck21((&copyOfMemory_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21((&s_3));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(odd_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(a_1);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_9);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
    exc_0_sysvq0asl = X60QexitExc_29;
    return plain_0.fld_0;}
  ;
  {
    NB8 X60Qx_100 = has_0_teskjhck21(plain_0.fld_1, (string_0_sysvq0asl){
      .bytes_0 = 7810121807531556094ull, .more_0 = (&strlit_0_I5493991303999193535_teskjhck21)}
    );
    if  ((!X60Qx_100)) {
      {
        goto X60QL_99;}}
    ;
    {
      NB8 X60Qx_101 = has_0_teskjhck21(plain_0.fld_1, (string_0_sysvq0asl){
        .bytes_0 = 4496119071899859975ull, .more_0 = NIM_NIL}
      );
      if  (X60Qx_101) {
        {
          goto X60QL_99;}}
      ;}
    {
      NB8 X60Qx_102 = has_0_teskjhck21(plain_0.fld_1, (string_0_sysvq0asl){
        .bytes_0 = 8961ull, .more_0 = NIM_NIL}
      );
      if  ((!X60Qx_102)) {
        {
          goto X60QL_98;}}
      ;}
    X60QL_99: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );}
  X60QL_98: ;
  {
    string_0_sysvq0asl X60Qx_105 = drawCss_0_dra68ls39();
    NB8 X60Qx_106 = has_0_teskjhck21(X60Qx_105, (string_0_sysvq0asl){
      .bytes_0 = 8371664433245662974ull, .more_0 = (&strlit_0_I10673671858898567146_teskjhck21)}
    );
    if  ((!X60Qx_106)) {
      {
        goto X60QL_104;}}
    ;
    {
      string_0_sysvq0asl X60Qx_107 = drawCss_0_dra68ls39();
      NB8 X60Qx_108 = has_0_teskjhck21(X60Qx_107, (string_0_sysvq0asl){
        .bytes_0 = 8961ull, .more_0 = NIM_NIL}
      );
      if  ((!X60Qx_108)) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_30 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          nimStrDestroy(X60Qx_107);
          nimStrDestroy(X60Qx_105);
          exc_0_sysvq0asl = X60QexitExc_30;
          goto X60QL_103;}}
      ;
      nimStrDestroy(X60Qx_107);}
    X60QL_104: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );
    nimStrDestroy(X60Qx_105);}
  X60QL_103: ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_109 = atQ_0_Icox7x61_ask8eew22((X60Qt_0_IAarrayAiS64ZS3_ask8eew22){
    .a = {
      IL64(1), IL64(2), IL64(3)}}
  );
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_110 = toOpenArray_1_I0f1kd4_ans73xenm((&X60Qx_109));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_111 = asarray_0_Ib5h0g11_ask8eew22(X60Qx_110, IL64(0));
  if  (X60Qx_111.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_31 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_111);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_109);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(plain_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_97);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(svg_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_86);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_84);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_83);
    nimStrDestroy(X60Qx_82);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_81);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_80);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_78);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_77));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_76);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_75);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_74);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_72);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_69);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(bare_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_55);
    nimStrDestroy(X60Qx_53);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_52);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_51);
    nimStrDestroy(X60Qx_49);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_47);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_46);
    nimStrDestroy(X60Qx_44);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_43);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_42);
    eQdestroy_1_I7a20g9_con0ljxz8(X60Qx_40);
    nimStrDestroy(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_36);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_34);
    nimStrDestroy(X60Qdc_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_28);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_teskjhck21((&copyOfMemory_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21((&s_3));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(odd_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(a_1);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_9);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
    exc_0_sysvq0asl = X60QexitExc_31;
    return X60Qx_111.fld_0;}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_112 = atQ_0_Igs0bam1_ans73xenm((X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
    .a = {
      IL64(3), IL64(3)}}
  );
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_113 = broadcastTo_1_bachjlq201(X60Qx_111.fld_1, X60Qx_112);
  if  (X60Qx_113.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_32 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_113);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_112);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_111);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_109);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(plain_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_97);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(svg_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_86);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_84);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_83);
    nimStrDestroy(X60Qx_82);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_81);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_80);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_78);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_77));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_76);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_75);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_74);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_72);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_69);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(bare_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_55);
    nimStrDestroy(X60Qx_53);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_52);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_51);
    nimStrDestroy(X60Qx_49);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_47);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_46);
    nimStrDestroy(X60Qx_44);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_43);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_42);
    eQdestroy_1_I7a20g9_con0ljxz8(X60Qx_40);
    nimStrDestroy(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_36);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_34);
    nimStrDestroy(X60Qdc_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_28);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_teskjhck21((&copyOfMemory_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21((&s_3));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(odd_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(a_1);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_9);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
    exc_0_sysvq0asl = X60QexitExc_32;
    return X60Qx_113.fld_0;}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_114 = newSeqUninit_0_I7whkjh1X60Qbody_0_dra68ls39(IL64(0));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_dra68ls39 wide_0 = draw_3_dra68ls39(X60Qx_113.fld_1, NIM_TRUE, NIM_TRUE, NIM_TRUE, NIM_TRUE, NIM_TRUE, IL64(0), X60Qx_114, (string_0_sysvq0asl){
    .bytes_0 = 0ull, .more_0 = NIM_NIL}
  , NIM_TRUE);
  if  (wide_0.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_33 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(wide_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_114);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_113);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_112);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_111);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_109);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(plain_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_97);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(svg_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_86);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_84);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_83);
    nimStrDestroy(X60Qx_82);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_81);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_80);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_78);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_77));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_76);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_75);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_74);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_72);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_69);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(bare_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_55);
    nimStrDestroy(X60Qx_53);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_52);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_51);
    nimStrDestroy(X60Qx_49);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_47);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_46);
    nimStrDestroy(X60Qx_44);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_43);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_42);
    eQdestroy_1_I7a20g9_con0ljxz8(X60Qx_40);
    nimStrDestroy(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_36);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_34);
    nimStrDestroy(X60Qdc_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_28);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_teskjhck21((&copyOfMemory_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21((&s_3));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(odd_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(a_1);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_9);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
    exc_0_sysvq0asl = X60QexitExc_33;
    return wide_0.fld_0;}
  ;
  {
    NI64 X60Qx_117 = occurrences_0_teskjhck21(wide_0.fld_1, (string_0_sysvq0asl){
      .bytes_0 = 8314045560103845118ull, .more_0 = (&strlit_0_I17018909782673499590_teskjhck21)}
    );
    if  ((!(X60Qx_117 == IL64(6)))) {
      {
        goto X60QL_116;}}
    ;
    {
      NI64 X60Qx_118 = occurrences_0_teskjhck21(wide_0.fld_1, (string_0_sysvq0asl){
        .bytes_0 = 7308325638361005310ull, .more_0 = (&strlit_0_I7117914827685518484_teskjhck21)}
      );
      if  (X60Qx_118 == IL64(1)) {
        {
          goto X60QL_115;}}
      ;}
    X60QL_116: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );}
  X60QL_115: ;
  NB8 X60Qx_119 = has_0_teskjhck21(wide_0.fld_1, (string_0_sysvq0asl){
    .bytes_0 = 2334391182037115390ull, .more_0 = (&strlit_0_I5778937704123868147_teskjhck21)}
  );
  if  ((!X60Qx_119)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_120 = newSeqUninit_0_I7whkjh1X60Qbody_0_dra68ls39(IL64(0));
  DrawOptions_0_dra68ls39 X60Qx_121 = drawOptions_0_dra68ls39(NIM_TRUE, NIM_TRUE, NIM_TRUE, IL64(5), NIM_TRUE, NIM_TRUE, NIM_TRUE, NIM_FALSE, NIM_FALSE, IL64(0), (string_0_sysvq0asl){
    .bytes_0 = 0ull, .more_0 = NIM_NIL}
  , IL64(0), NIM_TRUE, X60Qx_120);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_dra68ls39 X60Qx_122 = draw_2_dra68ls39(a_1.fld_1, (&X60Qx_121));
  if  (X60Qx_122.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_34 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_122);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_121));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_120);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(wide_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_114);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_113);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_112);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_111);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_109);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(plain_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_97);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(svg_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_86);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_84);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_83);
    nimStrDestroy(X60Qx_82);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_81);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_80);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_78);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_77));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_76);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_75);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_74);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_72);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_69);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(bare_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_55);
    nimStrDestroy(X60Qx_53);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_52);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_51);
    nimStrDestroy(X60Qx_49);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_47);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_46);
    nimStrDestroy(X60Qx_44);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_43);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_42);
    eQdestroy_1_I7a20g9_con0ljxz8(X60Qx_40);
    nimStrDestroy(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_36);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_34);
    nimStrDestroy(X60Qdc_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_28);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_teskjhck21((&copyOfMemory_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21((&s_3));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(odd_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(a_1);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_9);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
    exc_0_sysvq0asl = X60QexitExc_34;
    return X60Qx_122.fld_0;}
  ;
  NI64 X60Qx_123 = occurrences_0_teskjhck21(X60Qx_122.fld_1, (string_0_sysvq0asl){
    .bytes_0 = 37848953856005ull, .more_0 = NIM_NIL}
  );
  if  ((!(X60Qx_123 == IL64(2)))) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 X60Qx_124 = itemsReadBy_0_dra68ls39(a_1.fld_1, odd_0.fld_1);
  if  (X60Qx_124.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_35 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_124);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_122);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_121));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_120);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(wide_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_114);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_113);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_112);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_111);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_109);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(plain_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_97);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(svg_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_86);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_84);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_83);
    nimStrDestroy(X60Qx_82);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_81);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_80);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_78);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_77));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_76);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_75);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_74);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_72);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_69);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(bare_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_55);
    nimStrDestroy(X60Qx_53);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_52);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_51);
    nimStrDestroy(X60Qx_49);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_47);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_46);
    nimStrDestroy(X60Qx_44);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_43);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_42);
    eQdestroy_1_I7a20g9_con0ljxz8(X60Qx_40);
    nimStrDestroy(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_36);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_34);
    nimStrDestroy(X60Qdc_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_28);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_teskjhck21((&copyOfMemory_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21((&s_3));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(odd_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(a_1);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_9);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
    exc_0_sysvq0asl = X60QexitExc_35;
    return X60Qx_124.fld_0;}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_125 = atQ_0_Ivb7rdr1_tap0nnptj1((X60Qt_0_IAarrayAiS64ZS4_tap0nnptj1){
    .a = {
      IL64(1), IL64(3), IL64(5), IL64(7)}}
  );
  NB8 X60Qx_126 = eqQ_25_Iobtno91_con0ljxz8(X60Qx_124.fld_1, X60Qx_125);
  if  ((!X60Qx_126)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 X60Qx_127 = itemsReadBy_0_dra68ls39(a_1.fld_1, odd_0.fld_1);
  if  (X60Qx_127.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_36 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_127);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_125);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_124);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_122);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_121));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_120);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(wide_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_114);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_113);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_112);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_111);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_109);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(plain_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_97);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(svg_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_86);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_84);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_83);
    nimStrDestroy(X60Qx_82);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_81);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_80);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_78);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_77));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_76);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_75);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_74);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_72);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_69);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(bare_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_55);
    nimStrDestroy(X60Qx_53);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_52);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_51);
    nimStrDestroy(X60Qx_49);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_47);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_46);
    nimStrDestroy(X60Qx_44);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_43);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_42);
    eQdestroy_1_I7a20g9_con0ljxz8(X60Qx_40);
    nimStrDestroy(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_36);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_34);
    nimStrDestroy(X60Qdc_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_28);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_teskjhck21((&copyOfMemory_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21((&s_3));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(odd_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(a_1);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_9);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
    exc_0_sysvq0asl = X60QexitExc_36;
    return X60Qx_127.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_dra68ls39 X60Qx_128 = draw_3_dra68ls39(a_1.fld_1, NIM_FALSE, NIM_TRUE, NIM_FALSE, NIM_TRUE, NIM_TRUE, IL64(0), X60Qx_127.fld_1, (string_0_sysvq0asl){
    .bytes_0 = 0ull, .more_0 = NIM_NIL}
  , NIM_TRUE);
  if  (X60Qx_128.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_37 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_128);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_127);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_125);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_124);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_122);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_121));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_120);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(wide_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_114);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_113);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_112);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_111);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_109);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(plain_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_97);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(svg_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_86);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_84);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_83);
    nimStrDestroy(X60Qx_82);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_81);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_80);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_78);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_77));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_76);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_75);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_74);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_72);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_69);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(bare_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_55);
    nimStrDestroy(X60Qx_53);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_52);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_51);
    nimStrDestroy(X60Qx_49);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_47);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_46);
    nimStrDestroy(X60Qx_44);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_43);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_42);
    eQdestroy_1_I7a20g9_con0ljxz8(X60Qx_40);
    nimStrDestroy(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_36);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_34);
    nimStrDestroy(X60Qdc_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_28);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_teskjhck21((&copyOfMemory_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21((&s_3));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(odd_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(a_1);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_9);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
    exc_0_sysvq0asl = X60QexitExc_37;
    return X60Qx_128.fld_0;}
  ;
  NI64 X60Qx_129 = occurrences_0_teskjhck21(X60Qx_128.fld_1, (string_0_sysvq0asl){
    .bytes_0 = 37848953856005ull, .more_0 = NIM_NIL}
  );
  if  ((!(X60Qx_129 == IL64(4)))) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 X60Qx_130 = itemsReadBy_0_dra68ls39(a_1.fld_1, odd_0.fld_1);
  if  (X60Qx_130.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_38 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_130);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_128);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_127);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_125);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_124);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_122);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_121));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_120);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(wide_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_114);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_113);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_112);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_111);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_109);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(plain_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_97);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(svg_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_86);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_84);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_83);
    nimStrDestroy(X60Qx_82);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_81);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_80);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_78);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_77));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_76);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_75);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_74);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_72);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_69);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(bare_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_55);
    nimStrDestroy(X60Qx_53);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_52);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_51);
    nimStrDestroy(X60Qx_49);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_47);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_46);
    nimStrDestroy(X60Qx_44);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_43);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_42);
    eQdestroy_1_I7a20g9_con0ljxz8(X60Qx_40);
    nimStrDestroy(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_36);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_34);
    nimStrDestroy(X60Qdc_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_28);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_teskjhck21((&copyOfMemory_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21((&s_3));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(odd_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(a_1);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_9);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
    exc_0_sysvq0asl = X60QexitExc_38;
    return X60Qx_130.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_dra68ls39 X60Qx_131 = draw_3_dra68ls39(a_1.fld_1, NIM_TRUE, NIM_TRUE, NIM_FALSE, NIM_TRUE, NIM_TRUE, IL64(0), X60Qx_130.fld_1, (string_0_sysvq0asl){
    .bytes_0 = 0ull, .more_0 = NIM_NIL}
  , NIM_TRUE);
  if  (X60Qx_131.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_39 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_131);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_130);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_128);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_127);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_125);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_124);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_122);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_121));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_120);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(wide_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_114);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_113);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_112);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_111);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_109);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(plain_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_97);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(svg_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_86);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_84);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_83);
    nimStrDestroy(X60Qx_82);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_81);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_80);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_78);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_77));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_76);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_75);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_74);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_72);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_69);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(bare_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_55);
    nimStrDestroy(X60Qx_53);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_52);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_51);
    nimStrDestroy(X60Qx_49);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_47);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_46);
    nimStrDestroy(X60Qx_44);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_43);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_42);
    eQdestroy_1_I7a20g9_con0ljxz8(X60Qx_40);
    nimStrDestroy(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_36);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_34);
    nimStrDestroy(X60Qdc_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_28);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_teskjhck21((&copyOfMemory_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21((&s_3));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(odd_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(a_1);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_9);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
    exc_0_sysvq0asl = X60QexitExc_39;
    return X60Qx_131.fld_0;}
  ;
  NI64 X60Qx_132 = occurrences_0_teskjhck21(X60Qx_131.fld_1, (string_0_sysvq0asl){
    .bytes_0 = 37848953856005ull, .more_0 = NIM_NIL}
  );
  if  ((!(X60Qx_132 == IL64(8)))) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  NB8 failed_0 = NIM_FALSE;
  ErrorCode_0_sysvq0asl X60Qcode_2;
  {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_133 = copy_0_bachjlq201(odd_0.fld_1);
      if  (X60Qx_133.fld_0) {
        X60Qcode_2 = X60Qx_133.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_40 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_133);
        exc_0_sysvq0asl = X60QexitExc_40;
        goto X60Qexlab_0;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 X60Qx_134 = itemsReadBy_0_dra68ls39(a_1.fld_1, X60Qx_133.fld_1);
      if  (X60Qx_134.fld_0) {
        X60Qcode_2 = X60Qx_134.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_41 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_134);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_133);
        exc_0_sysvq0asl = X60QexitExc_41;
        goto X60Qexlab_0;}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_134);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_133);}}
  goto X60Qexend_1;
  X60Qexlab_0: ;
  {
    {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_2 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_teskjhck21(exc_0_sysvq0asl);
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_teskjhck21(exc_0_sysvq0asl);
      exc_0_sysvq0asl = NIM_NIL;
      if  ((!(X60Qerr_2 != NIM_NIL))) {
        goto XC2QXB4Qcl_3;}
      ;
      XC2QXB4Qcz_4: ;
      NB8 X60Qxc_0;
      Rtti_0_sysvq0asl* X60QvtableTemp_0;
      if  (((void*)X60Qerr_2) == NIM_NIL) {
        X60Qxc_0 = NIM_TRUE;}
      else {
        X60QvtableTemp_0 = (*X60Qerr_2).d_00.Q.vt_00;
        NB8 X60Qxc_1;
        if  (IL64(2) < (*X60QvtableTemp_0).dl_0) {
          X60Qxc_1 = ((*X60QvtableTemp_0).dy_0[IL64(2)] == 3844623395ull);}
        else {
          X60Qxc_1 = NIM_FALSE;}
        ;
        X60Qxc_0 = X60Qxc_1;}
      ;
      if  ((!X60Qxc_0)) {
        goto XC2QXB4Qcl_3;}
      ;
      XC2QXB4Qct_1: ;
      {
        failed_0 = NIM_TRUE;}
      goto XC2QXB4Qce_2;
      XC2QXB4Qcl_3: ;
      {
        eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_teskjhck21(exc_0_sysvq0asl);
        exc_0_sysvq0asl = X60Qerr_2;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_42 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_131);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_130);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_128);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_127);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_125);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_124);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_122);
        eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_121));
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_120);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(wide_0);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_114);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_113);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_112);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_111);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_109);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(plain_0);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_97);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(svg_0);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_86);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_84);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_83);
        nimStrDestroy(X60Qx_82);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_81);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_80);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_78);
        eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_77));
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_76);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_75);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_74);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_72);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_69);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(bare_0);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_55);
        nimStrDestroy(X60Qx_53);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_52);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_51);
        nimStrDestroy(X60Qx_49);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_48);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_47);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_46);
        nimStrDestroy(X60Qx_44);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_43);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_42);
        eQdestroy_1_I7a20g9_con0ljxz8(X60Qx_40);
        nimStrDestroy(X60Qx_38);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_37);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_36);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_34);
        nimStrDestroy(X60Qdc_1);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_32);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_30);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_28);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_teskjhck21((&copyOfMemory_0));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21((&s_3));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(odd_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(a_1);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_10);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_9);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
        exc_0_sysvq0asl = X60QexitExc_42;
        return X60Qcode_2;}
      XC2QXB4Qce_2: ;
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_teskjhck21(X60Qerr_2);}}
  X60Qexend_1: ;
  if  ((!failed_0)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_135 = to_0_bachjlq201(a_1.fld_1, IL64(1));
  if  (X60Qx_135.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_43 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_135);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_131);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_130);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_128);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_127);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_125);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_124);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_122);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_121));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_120);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(wide_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_114);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_113);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_112);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_111);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_109);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(plain_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_97);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(svg_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_86);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_84);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_83);
    nimStrDestroy(X60Qx_82);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_81);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_80);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_78);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_77));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_76);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_75);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_74);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_72);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_69);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(bare_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_55);
    nimStrDestroy(X60Qx_53);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_52);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_51);
    nimStrDestroy(X60Qx_49);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_47);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_46);
    nimStrDestroy(X60Qx_44);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_43);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_42);
    eQdestroy_1_I7a20g9_con0ljxz8(X60Qx_40);
    nimStrDestroy(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_36);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_34);
    nimStrDestroy(X60Qdc_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_28);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_teskjhck21((&copyOfMemory_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21((&s_3));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(odd_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(a_1);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_9);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
    exc_0_sysvq0asl = X60QexitExc_43;
    return X60Qx_135.fld_0;}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_136 = newSeqUninit_0_I7whkjh1X60Qbody_0_dra68ls39(IL64(0));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_dra68ls39 taped_0 = draw_3_dra68ls39(X60Qx_135.fld_1, NIM_TRUE, NIM_TRUE, NIM_FALSE, NIM_TRUE, NIM_TRUE, IL64(0), X60Qx_136, (string_0_sysvq0asl){
    .bytes_0 = 0ull, .more_0 = NIM_NIL}
  , NIM_TRUE);
  if  (taped_0.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_44 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(taped_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_136);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_135);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_131);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_130);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_128);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_127);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_125);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_124);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_122);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_121));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_120);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(wide_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_114);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_113);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_112);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_111);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_109);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(plain_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_97);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(svg_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_86);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_84);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_83);
    nimStrDestroy(X60Qx_82);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_81);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_80);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_78);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_77));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_76);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_75);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_74);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_72);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_69);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(bare_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_55);
    nimStrDestroy(X60Qx_53);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_52);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_51);
    nimStrDestroy(X60Qx_49);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_47);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_46);
    nimStrDestroy(X60Qx_44);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_43);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_42);
    eQdestroy_1_I7a20g9_con0ljxz8(X60Qx_40);
    nimStrDestroy(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_36);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_34);
    nimStrDestroy(X60Qdc_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_28);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_teskjhck21((&copyOfMemory_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21((&s_3));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(odd_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(a_1);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_9);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
    exc_0_sysvq0asl = X60QexitExc_44;
    return taped_0.fld_0;}
  ;
  {
    NI64 X60Qx_139 = occurrences_0_teskjhck21(taped_0.fld_1, (string_0_sysvq0asl){
      .bytes_0 = 8314045560103845118ull, .more_0 = (&strlit_0_I3315240378654744587_teskjhck21)}
    );
    if  ((!(X60Qx_139 == IL64(8)))) {
      {
        goto X60QL_138;}}
    ;
    {
      NB8 X60Qx_140 = has_0_teskjhck21(taped_0.fld_1, (string_0_sysvq0asl){
        .bytes_0 = 8029390865643300094ull, .more_0 = (&strlit_0_I6265665611428012479_teskjhck21)}
      );
      if  (X60Qx_140) {
        {
          goto X60QL_137;}}
      ;}
    X60QL_138: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );}
  X60QL_137: ;
  NB8 X60Qx_141 = has_0_teskjhck21(taped_0.fld_1, (string_0_sysvq0asl){
    .bytes_0 = 3923882573140750334ull, .more_0 = (&strlit_0_I10237035648942614420_teskjhck21)}
  );
  if  ((!X60Qx_141)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_142 = newSeq_1_Ifq0odo1X60Qbody_0_teskjhck21(((NI64)(((NI64)(((NI64)(((NI64)(IL64(2) * IL64(2))) * IL64(3))) * IL64(2))) * IL64(2))));
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_143 = toOpenArray_1_I0f1kd4_ans73xenm((&X60Qx_142));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_144 = asarray_0_Ib5h0g11_ask8eew22(X60Qx_143, IL64(0));
  if  (X60Qx_144.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_45 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_144);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_142);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(taped_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_136);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_135);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_131);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_130);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_128);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_127);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_125);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_124);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_122);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_121));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_120);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(wide_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_114);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_113);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_112);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_111);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_109);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(plain_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_97);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(svg_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_86);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_84);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_83);
    nimStrDestroy(X60Qx_82);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_81);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_80);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_78);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_77));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_76);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_75);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_74);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_72);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_69);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(bare_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_55);
    nimStrDestroy(X60Qx_53);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_52);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_51);
    nimStrDestroy(X60Qx_49);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_47);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_46);
    nimStrDestroy(X60Qx_44);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_43);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_42);
    eQdestroy_1_I7a20g9_con0ljxz8(X60Qx_40);
    nimStrDestroy(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_36);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_34);
    nimStrDestroy(X60Qdc_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_28);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_teskjhck21((&copyOfMemory_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21((&s_3));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(odd_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(a_1);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_9);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
    exc_0_sysvq0asl = X60QexitExc_45;
    return X60Qx_144.fld_0;}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_145 = atQ_0_Ir0mnj3_teskd4h1p1((X60Qt_0_IAarrayAiS64ZS5_tes0qtkz8){
    .a = {
      IL64(2), IL64(2), IL64(3), IL64(2), IL64(2)}}
  );
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm many_0 = reshape_1_bachjlq201(X60Qx_144.fld_1, X60Qx_145);
  if  (many_0.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_46 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(many_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_145);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_144);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_142);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(taped_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_136);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_135);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_131);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_130);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_128);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_127);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_125);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_124);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_122);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_121));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_120);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(wide_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_114);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_113);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_112);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_111);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_109);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(plain_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_97);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(svg_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_86);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_84);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_83);
    nimStrDestroy(X60Qx_82);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_81);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_80);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_78);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_77));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_76);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_75);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_74);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_72);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_69);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(bare_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_55);
    nimStrDestroy(X60Qx_53);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_52);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_51);
    nimStrDestroy(X60Qx_49);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_47);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_46);
    nimStrDestroy(X60Qx_44);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_43);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_42);
    eQdestroy_1_I7a20g9_con0ljxz8(X60Qx_40);
    nimStrDestroy(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_36);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_34);
    nimStrDestroy(X60Qdc_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_28);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_teskjhck21((&copyOfMemory_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21((&s_3));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(odd_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(a_1);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_9);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
    exc_0_sysvq0asl = X60QexitExc_46;
    return many_0.fld_0;}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_146 = newSeqUninit_0_I7whkjh1X60Qbody_0_dra68ls39(IL64(0));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_dra68ls39 drawn_0 = draw_3_dra68ls39(many_0.fld_1, NIM_FALSE, NIM_TRUE, NIM_TRUE, NIM_TRUE, NIM_TRUE, IL64(0), X60Qx_146, (string_0_sysvq0asl){
    .bytes_0 = 0ull, .more_0 = NIM_NIL}
  , NIM_TRUE);
  if  (drawn_0.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_47 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(drawn_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_146);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(many_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_145);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_144);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_142);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(taped_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_136);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_135);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_131);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_130);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_128);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_127);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_125);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_124);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_122);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_121));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_120);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(wide_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_114);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_113);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_112);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_111);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_109);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(plain_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_97);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(svg_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_86);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_84);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_83);
    nimStrDestroy(X60Qx_82);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_81);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_80);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_78);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_77));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_76);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_75);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_74);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_72);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_69);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(bare_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_55);
    nimStrDestroy(X60Qx_53);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_52);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_51);
    nimStrDestroy(X60Qx_49);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_47);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_46);
    nimStrDestroy(X60Qx_44);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_43);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_42);
    eQdestroy_1_I7a20g9_con0ljxz8(X60Qx_40);
    nimStrDestroy(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_36);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_34);
    nimStrDestroy(X60Qdc_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_28);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_teskjhck21((&copyOfMemory_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21((&s_3));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(odd_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(a_1);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_9);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
    exc_0_sysvq0asl = X60QexitExc_47;
    return drawn_0.fld_0;}
  ;
  NI64 X60Qx_147 = occurrences_0_teskjhck21(drawn_0.fld_1, (string_0_sysvq0asl){
    .bytes_0 = 8314045560103845118ull, .more_0 = (&strlit_0_I3315240378654744587_teskjhck21)}
  );
  if  ((!(X60Qx_147 == ((NI64)(((NI64)(((NI64)(IL64(2) * IL64(3))) * IL64(2))) * IL64(2)))))) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  NB8 X60Qx_148 = has_0_teskjhck21(drawn_0.fld_1, (string_0_sysvq0asl){
    .bytes_0 = 4192886933144756734ull, .more_0 = (&strlit_0_I12746203178297132096_teskjhck21)}
  );
  if  ((!X60Qx_148)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  {
    NB8 X60Qx_151 = has_0_teskjhck21(drawn_0.fld_1, (string_0_sysvq0asl){
      .bytes_0 = 2334106446962123262ull, .more_0 = (&strlit_0_I457078727208332638_teskjhck21)}
    );
    if  ((!X60Qx_151)) {
      {
        goto X60QL_150;}}
    ;
    {
      NB8 X60Qx_152 = has_0_teskjhck21(drawn_0.fld_1, (string_0_sysvq0asl){
        .bytes_0 = 7381153981394088958ull, .more_0 = (&strlit_0_I7997386771002997262_teskjhck21)}
      );
      if  (X60Qx_152) {
        {
          goto X60QL_149;}}
      ;}
    X60QL_150: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );}
  X60QL_149: ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_153 = newSeqUninit_0_I7whkjh1X60Qbody_0_dra68ls39(IL64(0));
  DrawOptions_0_dra68ls39 named_0 = drawOptions_0_dra68ls39(NIM_FALSE, NIM_TRUE, NIM_TRUE, IL64(-1), NIM_TRUE, NIM_TRUE, NIM_TRUE, NIM_TRUE, NIM_FALSE, IL64(0), (string_0_sysvq0asl){
    .bytes_0 = 0ull, .more_0 = NIM_NIL}
  , IL64(0), NIM_TRUE, X60Qx_153);
  seq_0_Ixdx2fh1_alg6wab0a X60Qx_154 = newSeqUninit_0_Im3cqd9X60Qbody_0_teskjhck21(IL64(0));
  seq_0_Ixdx2fh1_alg6wab0a X60Qx_155 = newSeqUninit_0_Im3cqd9X60Qbody_0_teskjhck21(IL64(0));
  seq_0_Ixdx2fh1_alg6wab0a X60Qtmp_0 = X60Qx_154;
  eQwasMoved_1_I5vdnla_alg6wab0a((&X60Qx_154));
  seq_0_Ixdx2fh1_alg6wab0a X60Qtmp_1 = X60Qx_155;
  eQwasMoved_1_I5vdnla_alg6wab0a((&X60Qx_155));
  seq_0_I99ua0k1_dra68ls39 X60Qx_156 = atQ_0_Ivrirwn1_teskjhck21((X60Qt_0_IAarraySX41xisX2e0X2edra68ls39S2_teskjhck21){
    .a = {
      (Axis_0_dra68ls39){
        .name_0 = (string_0_sysvq0asl){
          .bytes_0 = 495925031428ull, .more_0 = NIM_NIL}
        , .one_0 = (string_0_sysvq0asl){
          .bytes_0 = 2003792387ull, .more_0 = NIM_NIL}
        , .labels_0 = X60Qtmp_0}
      , (Axis_0_dra68ls39){
        .name_0 = (string_0_sysvq0asl){
          .bytes_0 = 8317705912897725191ull, .more_0 = NIM_NIL}
        , .one_0 = (string_0_sysvq0asl){
          .bytes_0 = 31082598536012550ull, .more_0 = NIM_NIL}
        , .labels_0 = X60Qtmp_1}}}
  );
  seq_0_I99ua0k1_dra68ls39* X60Qlhs_2 = (&named_0.axes_0);
  eQdestroy_1_Il80but_dra68ls39((*X60Qlhs_2));
  (*X60Qlhs_2) = X60Qx_156;
  eQwasMoved_1_Iw1lg1o1_dra68ls39((&X60Qx_156));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_dra68ls39 X60Qx_157 = draw_2_dra68ls39(a_1.fld_1, (&named_0));
  if  (X60Qx_157.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_48 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_157);
    eQdestroy_1_Il80but_dra68ls39(X60Qx_156);
    eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_155);
    eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_154);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&named_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_153);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(drawn_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_146);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(many_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_145);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_144);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_142);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(taped_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_136);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_135);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_131);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_130);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_128);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_127);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_125);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_124);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_122);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_121));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_120);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(wide_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_114);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_113);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_112);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_111);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_109);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(plain_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_97);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(svg_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_86);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_84);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_83);
    nimStrDestroy(X60Qx_82);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_81);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_80);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_78);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_77));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_76);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_75);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_74);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_72);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_69);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(bare_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_55);
    nimStrDestroy(X60Qx_53);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_52);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_51);
    nimStrDestroy(X60Qx_49);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_47);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_46);
    nimStrDestroy(X60Qx_44);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_43);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_42);
    eQdestroy_1_I7a20g9_con0ljxz8(X60Qx_40);
    nimStrDestroy(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_36);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_34);
    nimStrDestroy(X60Qdc_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_28);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_teskjhck21((&copyOfMemory_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21((&s_3));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(odd_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(a_1);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_9);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
    exc_0_sysvq0asl = X60QexitExc_48;
    return X60Qx_157.fld_0;}
  ;
  NB8 X60Qx_158 = has_0_teskjhck21(X60Qx_157.fld_1, (string_0_sysvq0asl){
    .bytes_0 = 8027420541108318974ull, .more_0 = (&strlit_0_I2631761188496363954_teskjhck21)}
  );
  if  ((!X60Qx_158)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_159 = newSeq_1_Ifq0odo1X60Qbody_0_teskjhck21(((NI64)(IL64(300) * IL64(200))));
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_160 = toOpenArray_1_I0f1kd4_ans73xenm((&X60Qx_159));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_161 = asarray_0_Ib5h0g11_ask8eew22(X60Qx_160, IL64(0));
  if  (X60Qx_161.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_49 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_161);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_159);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_157);
    eQdestroy_1_Il80but_dra68ls39(X60Qx_156);
    eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_155);
    eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_154);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&named_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_153);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(drawn_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_146);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(many_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_145);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_144);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_142);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(taped_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_136);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_135);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_131);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_130);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_128);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_127);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_125);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_124);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_122);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_121));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_120);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(wide_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_114);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_113);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_112);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_111);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_109);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(plain_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_97);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(svg_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_86);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_84);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_83);
    nimStrDestroy(X60Qx_82);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_81);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_80);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_78);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_77));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_76);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_75);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_74);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_72);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_69);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(bare_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_55);
    nimStrDestroy(X60Qx_53);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_52);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_51);
    nimStrDestroy(X60Qx_49);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_47);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_46);
    nimStrDestroy(X60Qx_44);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_43);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_42);
    eQdestroy_1_I7a20g9_con0ljxz8(X60Qx_40);
    nimStrDestroy(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_36);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_34);
    nimStrDestroy(X60Qdc_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_28);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_teskjhck21((&copyOfMemory_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21((&s_3));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(odd_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(a_1);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_9);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
    exc_0_sysvq0asl = X60QexitExc_49;
    return X60Qx_161.fld_0;}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_162 = atQ_0_Igs0bam1_ans73xenm((X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
    .a = {
      IL64(300), IL64(200)}}
  );
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_163 = reshape_1_bachjlq201(X60Qx_161.fld_1, X60Qx_162);
  if  (X60Qx_163.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_50 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_163);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_162);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_161);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_159);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_157);
    eQdestroy_1_Il80but_dra68ls39(X60Qx_156);
    eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_155);
    eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_154);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&named_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_153);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(drawn_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_146);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(many_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_145);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_144);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_142);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(taped_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_136);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_135);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_131);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_130);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_128);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_127);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_125);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_124);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_122);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_121));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_120);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(wide_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_114);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_113);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_112);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_111);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_109);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(plain_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_97);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(svg_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_86);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_84);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_83);
    nimStrDestroy(X60Qx_82);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_81);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_80);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_78);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_77));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_76);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_75);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_74);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_72);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_69);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(bare_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_55);
    nimStrDestroy(X60Qx_53);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_52);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_51);
    nimStrDestroy(X60Qx_49);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_47);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_46);
    nimStrDestroy(X60Qx_44);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_43);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_42);
    eQdestroy_1_I7a20g9_con0ljxz8(X60Qx_40);
    nimStrDestroy(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_36);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_34);
    nimStrDestroy(X60Qdc_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_28);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_teskjhck21((&copyOfMemory_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21((&s_3));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(odd_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(a_1);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_9);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
    exc_0_sysvq0asl = X60QexitExc_50;
    return X60Qx_163.fld_0;}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_164 = newSeqUninit_0_I7whkjh1X60Qbody_0_dra68ls39(IL64(0));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_dra68ls39 large_0 = draw_3_dra68ls39(X60Qx_163.fld_1, NIM_TRUE, NIM_TRUE, NIM_FALSE, NIM_TRUE, NIM_TRUE, IL64(0), X60Qx_164, (string_0_sysvq0asl){
    .bytes_0 = 0ull, .more_0 = NIM_NIL}
  , NIM_TRUE);
  if  (large_0.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_51 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(large_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_164);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_163);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_162);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_161);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_159);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_157);
    eQdestroy_1_Il80but_dra68ls39(X60Qx_156);
    eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_155);
    eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_154);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&named_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_153);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(drawn_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_146);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(many_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_145);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_144);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_142);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(taped_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_136);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_135);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_131);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_130);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_128);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_127);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_125);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_124);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_122);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_121));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_120);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(wide_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_114);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_113);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_112);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_111);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_109);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(plain_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_97);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(svg_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_86);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_84);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_83);
    nimStrDestroy(X60Qx_82);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_81);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_80);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_78);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_77));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_76);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_75);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_74);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_72);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_69);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(bare_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_55);
    nimStrDestroy(X60Qx_53);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_52);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_51);
    nimStrDestroy(X60Qx_49);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_47);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_46);
    nimStrDestroy(X60Qx_44);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_43);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_42);
    eQdestroy_1_I7a20g9_con0ljxz8(X60Qx_40);
    nimStrDestroy(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_36);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_34);
    nimStrDestroy(X60Qdc_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_28);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_teskjhck21((&copyOfMemory_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21((&s_3));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(odd_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(a_1);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_9);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
    exc_0_sysvq0asl = X60QexitExc_51;
    return large_0.fld_0;}
  ;
  NB8 X60Qx_165 = has_0_teskjhck21(large_0.fld_1, (string_0_sysvq0asl){
    .bytes_0 = 4213524749284109822ull, .more_0 = (&strlit_0_I16149463197127595438_teskjhck21)}
  );
  if  ((!X60Qx_165)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  NB8 X60Qx_166 = has_0_teskjhck21(large_0.fld_1, (string_0_sysvq0asl){
    .bytes_0 = 4192886933144756734ull, .more_0 = (&strlit_0_I7987745932783107397_teskjhck21)}
  );
  if  ((!X60Qx_166)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  NB8 X60Qx_167 = has_0_teskjhck21(large_0.fld_1, (string_0_sysvq0asl){
    .bytes_0 = 4193168408121467390ull, .more_0 = (&strlit_0_I8631498086811914577_teskjhck21)}
  );
  if  ((!X60Qx_167)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  NI64 X60Qx_168 = occurrences_0_teskjhck21(large_0.fld_1, (string_0_sysvq0asl){
    .bytes_0 = 8314045560103845118ull, .more_0 = (&strlit_0_I3315240378654744587_teskjhck21)}
  );
  if  ((!(X60Qx_168 == ((NI64)(((NI64)(IL64(48) * IL64(48))) + IL64(48)))))) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  NI64 X60Qx_169 = occurrences_0_teskjhck21(large_0.fld_1, (string_0_sysvq0asl){
    .bytes_0 = 2467255110261826558ull, .more_0 = (&strlit_0_I16672943010001951219_teskjhck21)}
  );
  if  ((!(IL64(3) <= X60Qx_169))) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_170 = newSeq_1_Ifq0odo1X60Qbody_0_teskjhck21(((NI64)(IL64(300) * IL64(200))));
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_171 = toOpenArray_1_I0f1kd4_ans73xenm((&X60Qx_170));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_172 = asarray_0_Ib5h0g11_ask8eew22(X60Qx_171, IL64(0));
  if  (X60Qx_172.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_52 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_172);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_170);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(large_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_164);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_163);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_162);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_161);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_159);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_157);
    eQdestroy_1_Il80but_dra68ls39(X60Qx_156);
    eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_155);
    eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_154);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&named_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_153);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(drawn_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_146);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(many_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_145);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_144);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_142);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(taped_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_136);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_135);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_131);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_130);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_128);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_127);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_125);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_124);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_122);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_121));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_120);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(wide_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_114);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_113);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_112);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_111);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_109);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(plain_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_97);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(svg_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_86);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_84);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_83);
    nimStrDestroy(X60Qx_82);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_81);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_80);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_78);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_77));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_76);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_75);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_74);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_72);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_69);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(bare_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_55);
    nimStrDestroy(X60Qx_53);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_52);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_51);
    nimStrDestroy(X60Qx_49);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_47);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_46);
    nimStrDestroy(X60Qx_44);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_43);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_42);
    eQdestroy_1_I7a20g9_con0ljxz8(X60Qx_40);
    nimStrDestroy(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_36);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_34);
    nimStrDestroy(X60Qdc_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_28);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_teskjhck21((&copyOfMemory_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21((&s_3));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(odd_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(a_1);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_9);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
    exc_0_sysvq0asl = X60QexitExc_52;
    return X60Qx_172.fld_0;}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_173 = atQ_0_Igs0bam1_ans73xenm((X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
    .a = {
      IL64(300), IL64(200)}}
  );
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm big_0 = reshape_1_bachjlq201(X60Qx_172.fld_1, X60Qx_173);
  if  (big_0.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_53 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(big_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_173);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_172);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_170);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(large_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_164);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_163);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_162);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_161);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_159);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_157);
    eQdestroy_1_Il80but_dra68ls39(X60Qx_156);
    eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_155);
    eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_154);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&named_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_153);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(drawn_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_146);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(many_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_145);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_144);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_142);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(taped_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_136);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_135);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_131);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_130);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_128);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_127);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_125);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_124);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_122);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_121));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_120);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(wide_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_114);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_113);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_112);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_111);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_109);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(plain_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_97);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(svg_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_86);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_84);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_83);
    nimStrDestroy(X60Qx_82);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_81);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_80);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_78);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_77));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_76);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_75);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_74);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_72);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_69);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(bare_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_55);
    nimStrDestroy(X60Qx_53);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_52);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_51);
    nimStrDestroy(X60Qx_49);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_47);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_46);
    nimStrDestroy(X60Qx_44);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_43);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_42);
    eQdestroy_1_I7a20g9_con0ljxz8(X60Qx_40);
    nimStrDestroy(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_36);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_34);
    nimStrDestroy(X60Qdc_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_28);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_teskjhck21((&copyOfMemory_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21((&s_3));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(odd_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(a_1);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_9);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
    exc_0_sysvq0asl = X60QexitExc_53;
    return big_0.fld_0;}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_174 = newSeqUninit_0_I7whkjh1X60Qbody_0_dra68ls39(IL64(0));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_dra68ls39 edges_0 = draw_3_dra68ls39(big_0.fld_1, NIM_FALSE, NIM_TRUE, NIM_FALSE, NIM_TRUE, NIM_TRUE, IL64(3), X60Qx_174, (string_0_sysvq0asl){
    .bytes_0 = 0ull, .more_0 = NIM_NIL}
  , NIM_TRUE);
  if  (edges_0.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_54 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(edges_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_174);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(big_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_173);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_172);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_170);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(large_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_164);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_163);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_162);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_161);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_159);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_157);
    eQdestroy_1_Il80but_dra68ls39(X60Qx_156);
    eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_155);
    eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_154);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&named_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_153);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(drawn_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_146);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(many_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_145);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_144);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_142);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(taped_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_136);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_135);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_131);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_130);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_128);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_127);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_125);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_124);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_122);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_121));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_120);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(wide_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_114);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_113);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_112);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_111);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_109);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(plain_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_97);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(svg_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_86);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_84);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_83);
    nimStrDestroy(X60Qx_82);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_81);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_80);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_78);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_77));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_76);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_75);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_74);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_72);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_69);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(bare_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_55);
    nimStrDestroy(X60Qx_53);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_52);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_51);
    nimStrDestroy(X60Qx_49);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_47);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_46);
    nimStrDestroy(X60Qx_44);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_43);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_42);
    eQdestroy_1_I7a20g9_con0ljxz8(X60Qx_40);
    nimStrDestroy(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_36);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_34);
    nimStrDestroy(X60Qdc_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_28);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_teskjhck21((&copyOfMemory_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21((&s_3));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(odd_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(a_1);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_9);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
    exc_0_sysvq0asl = X60QexitExc_54;
    return edges_0.fld_0;}
  ;
  NI64 X60Qx_175 = occurrences_0_teskjhck21(edges_0.fld_1, (string_0_sysvq0asl){
    .bytes_0 = 8314045560103845118ull, .more_0 = (&strlit_0_I3315240378654744587_teskjhck21)}
  );
  if  ((!(X60Qx_175 == ((NI64)(IL64(6) * IL64(6)))))) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  NB8 X60Qx_176 = has_0_teskjhck21(edges_0.fld_1, (string_0_sysvq0asl){
    .bytes_0 = 4192886933144756734ull, .more_0 = (&strlit_0_I9977464692256813471_teskjhck21)}
  );
  if  ((!X60Qx_176)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  {
    seq_0_Iotb7mc_alg6wab0a X60Qx_179 = newSeqUninit_0_I7whkjh1X60Qbody_0_dra68ls39(IL64(0));
    seq_0_Iotb7mc_alg6wab0a X60Qx_180 = headAndTail_0_dra68ls39(IL64(10), IL64(2), X60Qx_179);
    seq_0_Iotb7mc_alg6wab0a X60Qx_181 = atQ_0_Ivb7rdr1_tap0nnptj1((X60Qt_0_IAarrayAiS64ZS4_tap0nnptj1){
      .a = {
        IL64(0), IL64(1), IL64(8), IL64(9)}}
    );
    NB8 X60Qx_182 = eqQ_25_Iobtno91_con0ljxz8(X60Qx_180, X60Qx_181);
    if  ((!X60Qx_182)) {
      {
        goto X60QL_178;}}
    ;
    {
      seq_0_Iotb7mc_alg6wab0a X60Qx_183 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
        .a = {
          IL64(5)}}
      );
      seq_0_Iotb7mc_alg6wab0a X60Qx_184 = headAndTail_0_dra68ls39(IL64(10), IL64(2), X60Qx_183);
      seq_0_Iotb7mc_alg6wab0a X60Qx_185 = atQ_0_Ir0mnj3_teskd4h1p1((X60Qt_0_IAarrayAiS64ZS5_tes0qtkz8){
        .a = {
          IL64(0), IL64(1), IL64(5), IL64(8), IL64(9)}}
      );
      NB8 X60Qx_186 = eqQ_25_Iobtno91_con0ljxz8(X60Qx_184, X60Qx_185);
      if  (X60Qx_186) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_55 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_185);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_184);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_183);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_181);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_180);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_179);
          exc_0_sysvq0asl = X60QexitExc_55;
          goto X60QL_177;}}
      ;
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_185);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_184);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_183);}
    X60QL_178: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_181);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_180);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_179);}
  X60QL_177: ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_187 = newSeqUninit_0_I7whkjh1X60Qbody_0_dra68ls39(IL64(0));
  seq_0_Iotb7mc_alg6wab0a X60Qx_188 = headAndTail_0_dra68ls39(IL64(3), IL64(2), X60Qx_187);
  seq_0_Iotb7mc_alg6wab0a X60Qx_189 = atQ_0_Icox7x61_ask8eew22((X60Qt_0_IAarrayAiS64ZS3_ask8eew22){
    .a = {
      IL64(0), IL64(1), IL64(2)}}
  );
  NB8 X60Qx_190 = eqQ_25_Iobtno91_con0ljxz8(X60Qx_188, X60Qx_189);
  if  ((!X60Qx_190)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_191 = newSeqUninit_0_I7whkjh1X60Qbody_0_dra68ls39(IL64(0));
  DrawOptions_0_dra68ls39 between_0 = drawOptions_0_dra68ls39(NIM_FALSE, NIM_TRUE, NIM_TRUE, IL64(-1), NIM_TRUE, NIM_TRUE, NIM_TRUE, NIM_FALSE, NIM_FALSE, IL64(0), (string_0_sysvq0asl){
    .bytes_0 = 0ull, .more_0 = NIM_NIL}
  , IL64(0), NIM_TRUE, X60Qx_191);
  seq_0_Iotb7mc_alg6wab0a X60Qx_192 = atQ_0_Igs0bam1_ans73xenm((X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
    .a = {
      IL64(150), IL64(151)}}
  );
  seq_0_Iotb7mc_alg6wab0a X60Qx_193 = headAndTail_0_dra68ls39(IL64(300), IL64(2), X60Qx_192);
  seq_0_Iotb7mc_alg6wab0a X60Qx_194 = newSeqUninit_0_I7whkjh1X60Qbody_0_dra68ls39(IL64(0));
  seq_0_Iotb7mc_alg6wab0a X60Qx_195 = headAndTail_0_dra68ls39(IL64(200), IL64(3), X60Qx_194);
  seq_0_Iotb7mc_alg6wab0a X60Qtmp_3 = X60Qx_193;
  eQwasMoved_1_Ia0kll01_alg6wab0a((&X60Qx_193));
  seq_0_Iotb7mc_alg6wab0a X60Qtmp_4 = X60Qx_195;
  eQwasMoved_1_Ia0kll01_alg6wab0a((&X60Qx_195));
  seq_0_Iysn62v1_con0ljxz8 X60Qx_196 = atQ_0_Ivk17uy_tes0spfyb((X60Qt_0_IAarraySseqX2e0X2eX49otb7mcS2_cpuy20tdr1){
    .a = {
      X60Qtmp_3, X60Qtmp_4}}
  );
  seq_0_Iysn62v1_con0ljxz8* X60Qlhs_5 = (&between_0.keep_0);
  eQdestroy_1_Il9fjhi1_con0ljxz8((*X60Qlhs_5));
  (*X60Qlhs_5) = X60Qx_196;
  eQwasMoved_1_I56ilcm1_con0ljxz8((&X60Qx_196));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_dra68ls39 kept_0 = draw_2_dra68ls39(big_0.fld_1, (&between_0));
  if  (kept_0.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_56 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(kept_0);
    eQdestroy_1_Il9fjhi1_con0ljxz8(X60Qx_196);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_195);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_194);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_193);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_192);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&between_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_191);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_189);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_188);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_187);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(edges_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_174);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(big_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_173);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_172);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_170);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(large_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_164);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_163);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_162);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_161);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_159);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_157);
    eQdestroy_1_Il80but_dra68ls39(X60Qx_156);
    eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_155);
    eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_154);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&named_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_153);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(drawn_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_146);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(many_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_145);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_144);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_142);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(taped_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_136);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_135);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_131);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_130);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_128);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_127);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_125);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_124);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_122);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_121));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_120);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(wide_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_114);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_113);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_112);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_111);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_109);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(plain_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_97);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(svg_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_86);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_84);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_83);
    nimStrDestroy(X60Qx_82);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_81);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_80);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_78);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_77));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_76);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_75);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_74);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_72);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_69);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(bare_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_55);
    nimStrDestroy(X60Qx_53);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_52);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_51);
    nimStrDestroy(X60Qx_49);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_47);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_46);
    nimStrDestroy(X60Qx_44);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_43);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_42);
    eQdestroy_1_I7a20g9_con0ljxz8(X60Qx_40);
    nimStrDestroy(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_36);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_34);
    nimStrDestroy(X60Qdc_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_28);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_teskjhck21((&copyOfMemory_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21((&s_3));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(odd_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(a_1);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_9);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
    exc_0_sysvq0asl = X60QexitExc_56;
    return kept_0.fld_0;}
  ;
  NI64 X60Qx_197 = occurrences_0_teskjhck21(kept_0.fld_1, (string_0_sysvq0asl){
    .bytes_0 = 8314045560103845118ull, .more_0 = (&strlit_0_I3315240378654744587_teskjhck21)}
  );
  if  ((!(X60Qx_197 == ((NI64)(IL64(6) * IL64(6)))))) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  NB8 X60Qx_198 = has_0_teskjhck21(kept_0.fld_1, (string_0_sysvq0asl){
    .bytes_0 = 4192886933144756734ull, .more_0 = (&strlit_0_I12975707801110137653_teskjhck21)}
  );
  if  ((!X60Qx_198)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_199 = newSeqUninit_0_I7whkjh1X60Qbody_0_dra68ls39(IL64(0));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_dra68ls39 X60Qx_200 = draw_3_dra68ls39(a_1.fld_1, NIM_FALSE, NIM_TRUE, NIM_FALSE, NIM_TRUE, NIM_TRUE, IL64(2), X60Qx_199, (string_0_sysvq0asl){
    .bytes_0 = 0ull, .more_0 = NIM_NIL}
  , NIM_TRUE);
  if  (X60Qx_200.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_57 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_200);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_199);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(kept_0);
    eQdestroy_1_Il9fjhi1_con0ljxz8(X60Qx_196);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_195);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_194);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_193);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_192);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&between_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_191);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_189);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_188);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_187);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(edges_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_174);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(big_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_173);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_172);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_170);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(large_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_164);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_163);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_162);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_161);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_159);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_157);
    eQdestroy_1_Il80but_dra68ls39(X60Qx_156);
    eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_155);
    eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_154);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&named_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_153);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(drawn_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_146);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(many_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_145);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_144);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_142);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(taped_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_136);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_135);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_131);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_130);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_128);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_127);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_125);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_124);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_122);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_121));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_120);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(wide_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_114);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_113);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_112);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_111);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_109);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(plain_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_97);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(svg_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_86);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_84);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_83);
    nimStrDestroy(X60Qx_82);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_81);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_80);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_78);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_77));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_76);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_75);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_74);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_72);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_69);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(bare_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_55);
    nimStrDestroy(X60Qx_53);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_52);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_51);
    nimStrDestroy(X60Qx_49);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_47);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_46);
    nimStrDestroy(X60Qx_44);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_43);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_42);
    eQdestroy_1_I7a20g9_con0ljxz8(X60Qx_40);
    nimStrDestroy(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_36);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_34);
    nimStrDestroy(X60Qdc_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_28);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_teskjhck21((&copyOfMemory_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21((&s_3));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(odd_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(a_1);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_9);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
    exc_0_sysvq0asl = X60QexitExc_57;
    return X60Qx_200.fld_0;}
  ;
  NB8 X60Qx_201 = has_0_teskjhck21(X60Qx_200.fld_1, (string_0_sysvq0asl){
    .bytes_0 = 7021784859327750654ull, .more_0 = (&strlit_0_I15008711830682054337_teskjhck21)}
  );
  if  ((!(!X60Qx_201))) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_202 = newSeqUninit_0_I7whkjh1X60Qbody_0_dra68ls39(IL64(0));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_dra68ls39 X60Qx_203 = draw_3_dra68ls39(a_1.fld_1, NIM_FALSE, NIM_TRUE, NIM_FALSE, NIM_TRUE, NIM_TRUE, IL64(1), X60Qx_202, (string_0_sysvq0asl){
    .bytes_0 = 0ull, .more_0 = NIM_NIL}
  , NIM_TRUE);
  if  (X60Qx_203.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_58 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_203);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_202);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_200);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_199);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(kept_0);
    eQdestroy_1_Il9fjhi1_con0ljxz8(X60Qx_196);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_195);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_194);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_193);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_192);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&between_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_191);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_189);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_188);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_187);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(edges_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_174);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(big_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_173);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_172);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_170);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(large_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_164);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_163);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_162);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_161);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_159);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_157);
    eQdestroy_1_Il80but_dra68ls39(X60Qx_156);
    eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_155);
    eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_154);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&named_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_153);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(drawn_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_146);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(many_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_145);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_144);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_142);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(taped_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_136);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_135);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_131);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_130);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_128);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_127);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_125);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_124);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_122);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_121));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_120);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(wide_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_114);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_113);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_112);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_111);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_109);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(plain_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_97);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(svg_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_86);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_84);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_83);
    nimStrDestroy(X60Qx_82);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_81);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_80);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_78);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_77));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_76);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_75);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_74);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_72);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_69);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(bare_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_55);
    nimStrDestroy(X60Qx_53);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_52);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_51);
    nimStrDestroy(X60Qx_49);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_47);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_46);
    nimStrDestroy(X60Qx_44);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_43);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_42);
    eQdestroy_1_I7a20g9_con0ljxz8(X60Qx_40);
    nimStrDestroy(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_36);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_34);
    nimStrDestroy(X60Qdc_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_28);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_teskjhck21((&copyOfMemory_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21((&s_3));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(odd_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(a_1);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_9);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
    exc_0_sysvq0asl = X60QexitExc_58;
    return X60Qx_203.fld_0;}
  ;
  NB8 X60Qx_204 = has_0_teskjhck21(X60Qx_203.fld_1, (string_0_sysvq0asl){
    .bytes_0 = 4193168408121467390ull, .more_0 = (&strlit_0_I6917243995073328434_teskjhck21)}
  );
  if  ((!X60Qx_204)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_dra68ls39 words_0 = drawText_1_dra68ls39(big_0.fld_1, NIM_FALSE);
  if  (words_0.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_59 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(words_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_203);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_202);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_200);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_199);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(kept_0);
    eQdestroy_1_Il9fjhi1_con0ljxz8(X60Qx_196);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_195);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_194);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_193);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_192);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&between_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_191);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_189);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_188);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_187);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(edges_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_174);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(big_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_173);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_172);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_170);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(large_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_164);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_163);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_162);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_161);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_159);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_157);
    eQdestroy_1_Il80but_dra68ls39(X60Qx_156);
    eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_155);
    eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_154);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&named_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_153);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(drawn_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_146);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(many_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_145);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_144);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_142);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(taped_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_136);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_135);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_131);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_130);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_128);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_127);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_125);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_124);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_122);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_121));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_120);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(wide_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_114);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_113);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_112);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_111);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_109);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(plain_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_97);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(svg_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_86);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_84);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_83);
    nimStrDestroy(X60Qx_82);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_81);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_80);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_78);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_77));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_76);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_75);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_74);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_72);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_69);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(bare_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_55);
    nimStrDestroy(X60Qx_53);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_52);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_51);
    nimStrDestroy(X60Qx_49);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_47);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_46);
    nimStrDestroy(X60Qx_44);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_43);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_42);
    eQdestroy_1_I7a20g9_con0ljxz8(X60Qx_40);
    nimStrDestroy(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_36);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_34);
    nimStrDestroy(X60Qdc_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_28);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_teskjhck21((&copyOfMemory_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21((&s_3));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(odd_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(a_1);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_9);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
    exc_0_sysvq0asl = X60QexitExc_59;
    return words_0.fld_0;}
  ;
  {
    NB8 X60Qx_207 = has_0_teskjhck21(words_0.fld_1, (string_0_sysvq0asl){
      .bytes_0 = 774778371ull, .more_0 = NIM_NIL}
    );
    if  ((!X60Qx_207)) {
      {
        goto X60QL_206;}}
    ;
    {
      NI64 X60Qx_208 = occurrences_0_teskjhck21(words_0.fld_1, (string_0_sysvq0asl){
        .bytes_0 = 2561ull, .more_0 = NIM_NIL}
      );
      if  (X60Qx_208 < IL64(30)) {
        {
          goto X60QL_205;}}
      ;}
    X60QL_206: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );}
  X60QL_205: ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_209 = newSeqUninit_0_I7whkjh1X60Qbody_0_dra68ls39(IL64(0));
  DrawOptions_0_dra68ls39 colour_0 = drawOptions_0_dra68ls39(NIM_FALSE, NIM_TRUE, NIM_TRUE, IL64(-1), NIM_TRUE, NIM_TRUE, NIM_TRUE, NIM_FALSE, NIM_FALSE, IL64(2), (string_0_sysvq0asl){
    .bytes_0 = 0ull, .more_0 = NIM_NIL}
  , IL64(0), NIM_TRUE, X60Qx_209);
  seq_0_Iotb7mc_alg6wab0a X60Qx_210 = atQ_0_I898dpt1_tes7afvkn1((X60Qt_0_IAarrayAiS64ZS6_tes7afvkn1){
    .a = {
      IL64(255), IL64(0), IL64(0), IL64(0), IL64(0), IL64(255)}}
  );
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_211 = toOpenArray_1_I0f1kd4_ans73xenm((&X60Qx_210));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_212 = asarray_1_Ie0g99i1_tes0spfyb(X60Qx_211, IL64(5), IL64(0));
  if  (X60Qx_212.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_60 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_212);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_210);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&colour_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_209);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(words_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_203);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_202);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_200);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_199);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(kept_0);
    eQdestroy_1_Il9fjhi1_con0ljxz8(X60Qx_196);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_195);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_194);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_193);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_192);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&between_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_191);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_189);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_188);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_187);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(edges_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_174);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(big_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_173);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_172);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_170);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(large_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_164);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_163);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_162);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_161);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_159);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_157);
    eQdestroy_1_Il80but_dra68ls39(X60Qx_156);
    eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_155);
    eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_154);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&named_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_153);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(drawn_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_146);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(many_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_145);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_144);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_142);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(taped_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_136);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_135);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_131);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_130);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_128);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_127);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_125);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_124);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_122);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_121));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_120);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(wide_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_114);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_113);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_112);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_111);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_109);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(plain_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_97);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(svg_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_86);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_84);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_83);
    nimStrDestroy(X60Qx_82);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_81);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_80);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_78);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_77));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_76);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_75);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_74);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_72);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_69);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(bare_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_55);
    nimStrDestroy(X60Qx_53);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_52);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_51);
    nimStrDestroy(X60Qx_49);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_47);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_46);
    nimStrDestroy(X60Qx_44);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_43);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_42);
    eQdestroy_1_I7a20g9_con0ljxz8(X60Qx_40);
    nimStrDestroy(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_36);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_34);
    nimStrDestroy(X60Qdc_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_28);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_teskjhck21((&copyOfMemory_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21((&s_3));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(odd_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(a_1);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_9);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
    exc_0_sysvq0asl = X60QexitExc_60;
    return X60Qx_212.fld_0;}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_213 = atQ_0_Icox7x61_ask8eew22((X60Qt_0_IAarrayAiS64ZS3_ask8eew22){
    .a = {
      IL64(1), IL64(2), IL64(3)}}
  );
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_214 = reshape_1_bachjlq201(X60Qx_212.fld_1, X60Qx_213);
  if  (X60Qx_214.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_61 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_214);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_213);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_212);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_210);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&colour_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_209);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(words_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_203);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_202);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_200);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_199);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(kept_0);
    eQdestroy_1_Il9fjhi1_con0ljxz8(X60Qx_196);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_195);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_194);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_193);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_192);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&between_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_191);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_189);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_188);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_187);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(edges_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_174);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(big_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_173);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_172);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_170);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(large_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_164);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_163);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_162);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_161);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_159);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_157);
    eQdestroy_1_Il80but_dra68ls39(X60Qx_156);
    eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_155);
    eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_154);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&named_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_153);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(drawn_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_146);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(many_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_145);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_144);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_142);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(taped_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_136);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_135);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_131);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_130);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_128);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_127);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_125);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_124);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_122);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_121));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_120);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(wide_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_114);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_113);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_112);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_111);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_109);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(plain_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_97);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(svg_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_86);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_84);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_83);
    nimStrDestroy(X60Qx_82);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_81);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_80);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_78);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_77));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_76);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_75);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_74);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_72);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_69);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(bare_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_55);
    nimStrDestroy(X60Qx_53);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_52);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_51);
    nimStrDestroy(X60Qx_49);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_47);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_46);
    nimStrDestroy(X60Qx_44);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_43);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_42);
    eQdestroy_1_I7a20g9_con0ljxz8(X60Qx_40);
    nimStrDestroy(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_36);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_34);
    nimStrDestroy(X60Qdc_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_28);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_teskjhck21((&copyOfMemory_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21((&s_3));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(odd_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(a_1);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_9);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
    exc_0_sysvq0asl = X60QexitExc_61;
    return X60Qx_214.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_dra68ls39 pixels_0 = draw_2_dra68ls39(X60Qx_214.fld_1, (&colour_0));
  if  (pixels_0.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_62 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(pixels_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_214);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_213);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_212);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_210);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&colour_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_209);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(words_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_203);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_202);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_200);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_199);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(kept_0);
    eQdestroy_1_Il9fjhi1_con0ljxz8(X60Qx_196);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_195);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_194);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_193);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_192);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&between_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_191);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_189);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_188);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_187);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(edges_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_174);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(big_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_173);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_172);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_170);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(large_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_164);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_163);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_162);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_161);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_159);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_157);
    eQdestroy_1_Il80but_dra68ls39(X60Qx_156);
    eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_155);
    eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_154);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&named_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_153);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(drawn_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_146);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(many_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_145);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_144);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_142);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(taped_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_136);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_135);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_131);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_130);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_128);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_127);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_125);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_124);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_122);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_121));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_120);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(wide_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_114);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_113);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_112);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_111);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_109);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(plain_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_97);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(svg_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_86);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_84);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_83);
    nimStrDestroy(X60Qx_82);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_81);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_80);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_78);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_77));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_76);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_75);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_74);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_72);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_69);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(bare_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_55);
    nimStrDestroy(X60Qx_53);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_52);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_51);
    nimStrDestroy(X60Qx_49);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_47);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_46);
    nimStrDestroy(X60Qx_44);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_43);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_42);
    eQdestroy_1_I7a20g9_con0ljxz8(X60Qx_40);
    nimStrDestroy(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_36);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_34);
    nimStrDestroy(X60Qdc_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_28);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_teskjhck21((&copyOfMemory_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21((&s_3));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(odd_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(a_1);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_9);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
    exc_0_sysvq0asl = X60QexitExc_62;
    return pixels_0.fld_0;}
  ;
  {
    NB8 X60Qx_217 = has_0_teskjhck21(pixels_0.fld_1, (string_0_sysvq0asl){
      .bytes_0 = 8224203405416556286ull, .more_0 = (&strlit_0_I7440595182422768309_teskjhck21)}
    );
    if  ((!X60Qx_217)) {
      {
        goto X60QL_216;}}
    ;
    {
      NB8 X60Qx_218 = has_0_teskjhck21(pixels_0.fld_1, (string_0_sysvq0asl){
        .bytes_0 = 8224203405416556286ull, .more_0 = (&strlit_0_I9306601105925040693_teskjhck21)}
      );
      if  (X60Qx_218) {
        {
          goto X60QL_215;}}
      ;}
    X60QL_216: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );}
  X60QL_215: ;
  NI64 X60Qx_219 = occurrences_0_teskjhck21(pixels_0.fld_1, (string_0_sysvq0asl){
    .bytes_0 = 7142836979262176510ull, .more_0 = (&strlit_0_I404296263343869216_teskjhck21)}
  );
  if  ((!(X60Qx_219 == IL64(2)))) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_220 = newSeq_1_Ifq0odo1X60Qbody_0_teskjhck21(IL64(0));
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_221 = toOpenArray_1_I0f1kd4_ans73xenm((&X60Qx_220));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_222 = asarray_0_Ib5h0g11_ask8eew22(X60Qx_221, IL64(0));
  if  (X60Qx_222.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_63 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_222);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_220);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(pixels_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_214);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_213);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_212);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_210);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&colour_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_209);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(words_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_203);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_202);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_200);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_199);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(kept_0);
    eQdestroy_1_Il9fjhi1_con0ljxz8(X60Qx_196);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_195);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_194);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_193);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_192);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&between_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_191);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_189);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_188);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_187);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(edges_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_174);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(big_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_173);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_172);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_170);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(large_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_164);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_163);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_162);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_161);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_159);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_157);
    eQdestroy_1_Il80but_dra68ls39(X60Qx_156);
    eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_155);
    eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_154);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&named_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_153);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(drawn_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_146);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(many_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_145);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_144);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_142);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(taped_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_136);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_135);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_131);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_130);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_128);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_127);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_125);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_124);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_122);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_121));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_120);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(wide_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_114);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_113);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_112);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_111);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_109);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(plain_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_97);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(svg_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_86);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_84);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_83);
    nimStrDestroy(X60Qx_82);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_81);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_80);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_78);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_77));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_76);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_75);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_74);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_72);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_69);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(bare_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_55);
    nimStrDestroy(X60Qx_53);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_52);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_51);
    nimStrDestroy(X60Qx_49);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_47);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_46);
    nimStrDestroy(X60Qx_44);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_43);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_42);
    eQdestroy_1_I7a20g9_con0ljxz8(X60Qx_40);
    nimStrDestroy(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_36);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_34);
    nimStrDestroy(X60Qdc_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_28);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_teskjhck21((&copyOfMemory_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21((&s_3));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(odd_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(a_1);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_9);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
    exc_0_sysvq0asl = X60QexitExc_63;
    return X60Qx_222.fld_0;}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_223 = newSeqUninit_0_I7whkjh1X60Qbody_0_dra68ls39(IL64(0));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_dra68ls39 X60Qx_224 = draw_3_dra68ls39(X60Qx_222.fld_1, NIM_TRUE, NIM_TRUE, NIM_FALSE, NIM_TRUE, NIM_TRUE, IL64(0), X60Qx_223, (string_0_sysvq0asl){
    .bytes_0 = 0ull, .more_0 = NIM_NIL}
  , NIM_TRUE);
  if  (X60Qx_224.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_64 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_224);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_223);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_222);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_220);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(pixels_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_214);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_213);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_212);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_210);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&colour_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_209);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(words_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_203);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_202);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_200);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_199);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(kept_0);
    eQdestroy_1_Il9fjhi1_con0ljxz8(X60Qx_196);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_195);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_194);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_193);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_192);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&between_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_191);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_189);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_188);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_187);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(edges_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_174);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(big_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_173);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_172);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_170);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(large_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_164);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_163);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_162);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_161);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_159);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_157);
    eQdestroy_1_Il80but_dra68ls39(X60Qx_156);
    eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_155);
    eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_154);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&named_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_153);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(drawn_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_146);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(many_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_145);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_144);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_142);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(taped_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_136);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_135);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_131);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_130);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_128);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_127);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_125);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_124);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_122);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_121));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_120);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(wide_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_114);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_113);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_112);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_111);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_109);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(plain_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_97);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(svg_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_86);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_84);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_83);
    nimStrDestroy(X60Qx_82);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_81);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_80);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_78);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_77));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_76);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_75);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_74);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_72);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_69);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(bare_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_55);
    nimStrDestroy(X60Qx_53);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_52);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_51);
    nimStrDestroy(X60Qx_49);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_47);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_46);
    nimStrDestroy(X60Qx_44);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_43);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_42);
    eQdestroy_1_I7a20g9_con0ljxz8(X60Qx_40);
    nimStrDestroy(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_36);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_34);
    nimStrDestroy(X60Qdc_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_28);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_teskjhck21((&copyOfMemory_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21((&s_3));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(odd_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(a_1);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_9);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
    exc_0_sysvq0asl = X60QexitExc_64;
    return X60Qx_224.fld_0;}
  ;
  NB8 X60Qx_225 = has_0_teskjhck21(X60Qx_224.fld_1, (string_0_sysvq0asl){
    .bytes_0 = 4213524749284109822ull, .more_0 = (&strlit_0_I16202880308967620600_teskjhck21)}
  );
  if  ((!X60Qx_225)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_226 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
    .a = {
      IL64(7)}}
  );
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_227 = toOpenArray_1_I0f1kd4_ans73xenm((&X60Qx_226));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_228 = asarray_0_Ib5h0g11_ask8eew22(X60Qx_227, IL64(0));
  if  (X60Qx_228.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_65 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_228);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_226);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_224);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_223);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_222);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_220);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(pixels_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_214);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_213);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_212);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_210);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&colour_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_209);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(words_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_203);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_202);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_200);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_199);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(kept_0);
    eQdestroy_1_Il9fjhi1_con0ljxz8(X60Qx_196);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_195);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_194);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_193);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_192);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&between_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_191);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_189);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_188);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_187);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(edges_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_174);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(big_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_173);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_172);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_170);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(large_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_164);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_163);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_162);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_161);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_159);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_157);
    eQdestroy_1_Il80but_dra68ls39(X60Qx_156);
    eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_155);
    eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_154);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&named_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_153);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(drawn_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_146);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(many_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_145);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_144);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_142);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(taped_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_136);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_135);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_131);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_130);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_128);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_127);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_125);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_124);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_122);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_121));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_120);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(wide_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_114);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_113);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_112);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_111);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_109);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(plain_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_97);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(svg_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_86);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_84);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_83);
    nimStrDestroy(X60Qx_82);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_81);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_80);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_78);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_77));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_76);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_75);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_74);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_72);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_69);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(bare_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_55);
    nimStrDestroy(X60Qx_53);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_52);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_51);
    nimStrDestroy(X60Qx_49);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_47);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_46);
    nimStrDestroy(X60Qx_44);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_43);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_42);
    eQdestroy_1_I7a20g9_con0ljxz8(X60Qx_40);
    nimStrDestroy(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_36);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_34);
    nimStrDestroy(X60Qdc_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_28);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_teskjhck21((&copyOfMemory_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21((&s_3));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(odd_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(a_1);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_9);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
    exc_0_sysvq0asl = X60QexitExc_65;
    return X60Qx_228.fld_0;}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_229 = newSeq_1_Ifq0odo1X60Qbody_0_teskjhck21(IL64(0));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_230 = reshape_1_bachjlq201(X60Qx_228.fld_1, X60Qx_229);
  if  (X60Qx_230.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_66 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_230);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_229);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_228);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_226);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_224);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_223);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_222);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_220);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(pixels_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_214);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_213);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_212);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_210);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&colour_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_209);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(words_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_203);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_202);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_200);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_199);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(kept_0);
    eQdestroy_1_Il9fjhi1_con0ljxz8(X60Qx_196);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_195);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_194);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_193);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_192);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&between_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_191);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_189);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_188);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_187);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(edges_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_174);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(big_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_173);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_172);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_170);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(large_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_164);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_163);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_162);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_161);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_159);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_157);
    eQdestroy_1_Il80but_dra68ls39(X60Qx_156);
    eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_155);
    eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_154);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&named_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_153);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(drawn_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_146);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(many_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_145);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_144);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_142);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(taped_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_136);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_135);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_131);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_130);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_128);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_127);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_125);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_124);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_122);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_121));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_120);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(wide_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_114);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_113);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_112);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_111);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_109);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(plain_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_97);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(svg_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_86);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_84);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_83);
    nimStrDestroy(X60Qx_82);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_81);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_80);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_78);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_77));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_76);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_75);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_74);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_72);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_69);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(bare_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_55);
    nimStrDestroy(X60Qx_53);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_52);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_51);
    nimStrDestroy(X60Qx_49);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_47);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_46);
    nimStrDestroy(X60Qx_44);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_43);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_42);
    eQdestroy_1_I7a20g9_con0ljxz8(X60Qx_40);
    nimStrDestroy(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_36);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_34);
    nimStrDestroy(X60Qdc_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_28);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_teskjhck21((&copyOfMemory_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21((&s_3));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(odd_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(a_1);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_9);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
    exc_0_sysvq0asl = X60QexitExc_66;
    return X60Qx_230.fld_0;}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_231 = newSeqUninit_0_I7whkjh1X60Qbody_0_dra68ls39(IL64(0));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_dra68ls39 X60Qx_232 = draw_3_dra68ls39(X60Qx_230.fld_1, NIM_FALSE, NIM_TRUE, NIM_FALSE, NIM_TRUE, NIM_TRUE, IL64(0), X60Qx_231, (string_0_sysvq0asl){
    .bytes_0 = 0ull, .more_0 = NIM_NIL}
  , NIM_TRUE);
  if  (X60Qx_232.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_67 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_232);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_231);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_230);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_229);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_228);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_226);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_224);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_223);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_222);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_220);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(pixels_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_214);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_213);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_212);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_210);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&colour_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_209);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(words_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_203);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_202);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_200);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_199);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(kept_0);
    eQdestroy_1_Il9fjhi1_con0ljxz8(X60Qx_196);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_195);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_194);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_193);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_192);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&between_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_191);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_189);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_188);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_187);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(edges_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_174);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(big_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_173);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_172);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_170);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(large_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_164);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_163);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_162);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_161);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_159);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_157);
    eQdestroy_1_Il80but_dra68ls39(X60Qx_156);
    eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_155);
    eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_154);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&named_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_153);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(drawn_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_146);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(many_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_145);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_144);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_142);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(taped_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_136);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_135);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_131);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_130);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_128);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_127);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_125);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_124);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_122);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_121));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_120);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(wide_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_114);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_113);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_112);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_111);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_109);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(plain_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_97);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(svg_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_86);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_84);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_83);
    nimStrDestroy(X60Qx_82);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_81);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_80);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_78);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_77));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_76);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_75);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_74);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_72);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_69);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(bare_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_55);
    nimStrDestroy(X60Qx_53);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_52);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_51);
    nimStrDestroy(X60Qx_49);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_47);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_46);
    nimStrDestroy(X60Qx_44);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_43);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_42);
    eQdestroy_1_I7a20g9_con0ljxz8(X60Qx_40);
    nimStrDestroy(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_36);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_34);
    nimStrDestroy(X60Qdc_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_28);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_teskjhck21((&copyOfMemory_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21((&s_3));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(odd_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(a_1);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_9);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
    exc_0_sysvq0asl = X60QexitExc_67;
    return X60Qx_232.fld_0;}
  ;
  NI64 X60Qx_233 = occurrences_0_teskjhck21(X60Qx_232.fld_1, (string_0_sysvq0asl){
    .bytes_0 = 8314045560103845118ull, .more_0 = (&strlit_0_I3315240378654744587_teskjhck21)}
  );
  if  ((!(X60Qx_233 == IL64(1)))) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_234 = atQ_0_Icox7x61_ask8eew22((X60Qt_0_IAarrayAiS64ZS3_ask8eew22){
    .a = {
      IL64(0), IL64(10), IL64(20)}}
  );
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_235 = toOpenArray_1_I0f1kd4_ans73xenm((&X60Qx_234));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_236 = asarray_0_Ib5h0g11_ask8eew22(X60Qx_235, IL64(0));
  if  (X60Qx_236.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_68 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_236);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_234);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_232);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_231);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_230);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_229);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_228);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_226);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_224);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_223);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_222);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_220);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(pixels_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_214);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_213);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_212);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_210);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&colour_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_209);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(words_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_203);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_202);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_200);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_199);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(kept_0);
    eQdestroy_1_Il9fjhi1_con0ljxz8(X60Qx_196);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_195);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_194);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_193);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_192);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&between_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_191);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_189);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_188);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_187);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(edges_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_174);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(big_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_173);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_172);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_170);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(large_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_164);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_163);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_162);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_161);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_159);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_157);
    eQdestroy_1_Il80but_dra68ls39(X60Qx_156);
    eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_155);
    eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_154);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&named_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_153);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(drawn_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_146);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(many_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_145);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_144);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_142);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(taped_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_136);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_135);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_131);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_130);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_128);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_127);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_125);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_124);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_122);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_121));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_120);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(wide_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_114);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_113);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_112);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_111);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_109);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(plain_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_97);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(svg_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_86);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_84);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_83);
    nimStrDestroy(X60Qx_82);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_81);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_80);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_78);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_77));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_76);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_75);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_74);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_72);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_69);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(bare_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_55);
    nimStrDestroy(X60Qx_53);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_52);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_51);
    nimStrDestroy(X60Qx_49);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_47);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_46);
    nimStrDestroy(X60Qx_44);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_43);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_42);
    eQdestroy_1_I7a20g9_con0ljxz8(X60Qx_40);
    nimStrDestroy(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_36);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_34);
    nimStrDestroy(X60Qdc_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_28);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_teskjhck21((&copyOfMemory_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21((&s_3));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(odd_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(a_1);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_9);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
    exc_0_sysvq0asl = X60QexitExc_68;
    return X60Qx_236.fld_0;}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_237 = atQ_0_Igs0bam1_ans73xenm((X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
    .a = {
      IL64(3), IL64(1)}}
  );
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm column_0 = reshape_1_bachjlq201(X60Qx_236.fld_1, X60Qx_237);
  if  (column_0.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_69 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(column_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_237);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_236);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_234);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_232);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_231);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_230);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_229);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_228);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_226);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_224);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_223);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_222);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_220);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(pixels_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_214);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_213);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_212);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_210);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&colour_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_209);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(words_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_203);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_202);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_200);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_199);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(kept_0);
    eQdestroy_1_Il9fjhi1_con0ljxz8(X60Qx_196);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_195);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_194);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_193);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_192);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&between_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_191);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_189);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_188);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_187);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(edges_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_174);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(big_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_173);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_172);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_170);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(large_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_164);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_163);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_162);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_161);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_159);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_157);
    eQdestroy_1_Il80but_dra68ls39(X60Qx_156);
    eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_155);
    eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_154);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&named_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_153);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(drawn_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_146);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(many_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_145);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_144);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_142);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(taped_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_136);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_135);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_131);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_130);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_128);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_127);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_125);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_124);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_122);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_121));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_120);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(wide_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_114);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_113);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_112);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_111);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_109);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(plain_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_97);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(svg_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_86);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_84);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_83);
    nimStrDestroy(X60Qx_82);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_81);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_80);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_78);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_77));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_76);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_75);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_74);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_72);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_69);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(bare_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_55);
    nimStrDestroy(X60Qx_53);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_52);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_51);
    nimStrDestroy(X60Qx_49);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_47);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_46);
    nimStrDestroy(X60Qx_44);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_43);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_42);
    eQdestroy_1_I7a20g9_con0ljxz8(X60Qx_40);
    nimStrDestroy(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_36);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_34);
    nimStrDestroy(X60Qdc_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_28);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_teskjhck21((&copyOfMemory_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21((&s_3));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(odd_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(a_1);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_9);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
    exc_0_sysvq0asl = X60QexitExc_69;
    return column_0.fld_0;}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_238 = atQ_0_Icox7x61_ask8eew22((X60Qt_0_IAarrayAiS64ZS3_ask8eew22){
    .a = {
      IL64(1), IL64(2), IL64(3)}}
  );
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_239 = toOpenArray_1_I0f1kd4_ans73xenm((&X60Qx_238));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm row_0 = asarray_0_Ib5h0g11_ask8eew22(X60Qx_239, IL64(0));
  if  (row_0.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_70 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(row_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_238);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(column_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_237);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_236);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_234);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_232);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_231);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_230);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_229);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_228);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_226);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_224);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_223);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_222);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_220);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(pixels_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_214);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_213);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_212);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_210);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&colour_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_209);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(words_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_203);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_202);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_200);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_199);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(kept_0);
    eQdestroy_1_Il9fjhi1_con0ljxz8(X60Qx_196);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_195);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_194);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_193);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_192);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&between_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_191);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_189);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_188);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_187);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(edges_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_174);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(big_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_173);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_172);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_170);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(large_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_164);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_163);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_162);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_161);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_159);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_157);
    eQdestroy_1_Il80but_dra68ls39(X60Qx_156);
    eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_155);
    eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_154);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&named_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_153);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(drawn_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_146);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(many_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_145);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_144);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_142);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(taped_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_136);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_135);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_131);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_130);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_128);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_127);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_125);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_124);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_122);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_121));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_120);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(wide_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_114);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_113);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_112);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_111);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_109);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(plain_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_97);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(svg_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_86);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_84);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_83);
    nimStrDestroy(X60Qx_82);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_81);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_80);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_78);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_77));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_76);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_75);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_74);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_72);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_69);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(bare_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_55);
    nimStrDestroy(X60Qx_53);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_52);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_51);
    nimStrDestroy(X60Qx_49);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_47);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_46);
    nimStrDestroy(X60Qx_44);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_43);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_42);
    eQdestroy_1_I7a20g9_con0ljxz8(X60Qx_40);
    nimStrDestroy(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_36);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_34);
    nimStrDestroy(X60Qdc_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_28);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_teskjhck21((&copyOfMemory_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21((&s_3));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(odd_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(a_1);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_9);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
    exc_0_sysvq0asl = X60QexitExc_70;
    return row_0.fld_0;}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_240 = atQ_0_Igs0bam1_ans73xenm((X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
    .a = {
      IL64(3), IL64(3)}}
  );
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_241 = broadcastTo_1_bachjlq201(column_0.fld_1, X60Qx_240);
  if  (X60Qx_241.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_71 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_241);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_240);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(row_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_238);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(column_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_237);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_236);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_234);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_232);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_231);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_230);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_229);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_228);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_226);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_224);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_223);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_222);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_220);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(pixels_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_214);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_213);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_212);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_210);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&colour_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_209);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(words_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_203);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_202);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_200);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_199);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(kept_0);
    eQdestroy_1_Il9fjhi1_con0ljxz8(X60Qx_196);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_195);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_194);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_193);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_192);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&between_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_191);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_189);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_188);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_187);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(edges_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_174);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(big_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_173);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_172);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_170);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(large_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_164);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_163);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_162);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_161);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_159);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_157);
    eQdestroy_1_Il80but_dra68ls39(X60Qx_156);
    eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_155);
    eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_154);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&named_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_153);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(drawn_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_146);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(many_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_145);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_144);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_142);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(taped_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_136);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_135);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_131);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_130);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_128);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_127);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_125);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_124);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_122);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_121));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_120);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(wide_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_114);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_113);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_112);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_111);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_109);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(plain_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_97);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(svg_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_86);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_84);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_83);
    nimStrDestroy(X60Qx_82);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_81);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_80);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_78);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_77));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_76);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_75);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_74);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_72);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_69);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(bare_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_55);
    nimStrDestroy(X60Qx_53);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_52);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_51);
    nimStrDestroy(X60Qx_49);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_47);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_46);
    nimStrDestroy(X60Qx_44);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_43);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_42);
    eQdestroy_1_I7a20g9_con0ljxz8(X60Qx_40);
    nimStrDestroy(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_36);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_34);
    nimStrDestroy(X60Qdc_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_28);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_teskjhck21((&copyOfMemory_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21((&s_3));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(odd_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(a_1);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_9);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
    exc_0_sysvq0asl = X60QexitExc_71;
    return X60Qx_241.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_dra68ls39 X60Qx_242 = strided_0_dra68ls39(X60Qx_241.fld_1);
  if  (X60Qx_242.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_72 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21((&X60Qx_242));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_241);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_240);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(row_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_238);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(column_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_237);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_236);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_234);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_232);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_231);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_230);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_229);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_228);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_226);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_224);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_223);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_222);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_220);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(pixels_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_214);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_213);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_212);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_210);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&colour_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_209);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(words_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_203);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_202);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_200);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_199);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(kept_0);
    eQdestroy_1_Il9fjhi1_con0ljxz8(X60Qx_196);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_195);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_194);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_193);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_192);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&between_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_191);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_189);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_188);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_187);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(edges_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_174);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(big_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_173);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_172);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_170);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(large_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_164);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_163);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_162);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_161);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_159);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_157);
    eQdestroy_1_Il80but_dra68ls39(X60Qx_156);
    eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_155);
    eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_154);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&named_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_153);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(drawn_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_146);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(many_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_145);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_144);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_142);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(taped_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_136);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_135);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_131);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_130);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_128);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_127);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_125);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_124);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_122);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_121));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_120);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(wide_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_114);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_113);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_112);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_111);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_109);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(plain_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_97);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(svg_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_86);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_84);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_83);
    nimStrDestroy(X60Qx_82);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_81);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_80);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_78);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_77));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_76);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_75);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_74);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_72);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_69);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(bare_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_55);
    nimStrDestroy(X60Qx_53);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_52);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_51);
    nimStrDestroy(X60Qx_49);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_47);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_46);
    nimStrDestroy(X60Qx_44);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_43);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_42);
    eQdestroy_1_I7a20g9_con0ljxz8(X60Qx_40);
    nimStrDestroy(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_36);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_34);
    nimStrDestroy(X60Qdc_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_28);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_teskjhck21((&copyOfMemory_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21((&s_3));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(odd_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(a_1);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_9);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
    exc_0_sysvq0asl = X60QexitExc_72;
    return X60Qx_242.fld_0;}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_243 = atQ_0_Igs0bam1_ans73xenm((X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
    .a = {
      IL64(3), IL64(3)}}
  );
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_244 = broadcastTo_1_bachjlq201(row_0.fld_1, X60Qx_243);
  if  (X60Qx_244.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_73 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_244);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_243);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21((&X60Qx_242));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_241);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_240);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(row_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_238);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(column_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_237);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_236);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_234);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_232);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_231);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_230);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_229);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_228);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_226);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_224);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_223);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_222);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_220);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(pixels_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_214);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_213);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_212);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_210);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&colour_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_209);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(words_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_203);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_202);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_200);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_199);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(kept_0);
    eQdestroy_1_Il9fjhi1_con0ljxz8(X60Qx_196);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_195);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_194);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_193);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_192);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&between_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_191);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_189);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_188);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_187);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(edges_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_174);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(big_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_173);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_172);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_170);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(large_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_164);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_163);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_162);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_161);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_159);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_157);
    eQdestroy_1_Il80but_dra68ls39(X60Qx_156);
    eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_155);
    eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_154);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&named_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_153);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(drawn_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_146);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(many_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_145);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_144);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_142);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(taped_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_136);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_135);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_131);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_130);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_128);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_127);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_125);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_124);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_122);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_121));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_120);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(wide_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_114);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_113);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_112);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_111);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_109);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(plain_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_97);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(svg_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_86);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_84);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_83);
    nimStrDestroy(X60Qx_82);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_81);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_80);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_78);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_77));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_76);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_75);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_74);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_72);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_69);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(bare_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_55);
    nimStrDestroy(X60Qx_53);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_52);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_51);
    nimStrDestroy(X60Qx_49);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_47);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_46);
    nimStrDestroy(X60Qx_44);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_43);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_42);
    eQdestroy_1_I7a20g9_con0ljxz8(X60Qx_40);
    nimStrDestroy(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_36);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_34);
    nimStrDestroy(X60Qdc_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_28);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_teskjhck21((&copyOfMemory_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21((&s_3));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(odd_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(a_1);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_9);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
    exc_0_sysvq0asl = X60QexitExc_73;
    return X60Qx_244.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_dra68ls39 X60Qx_245 = strided_0_dra68ls39(X60Qx_244.fld_1);
  if  (X60Qx_245.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_74 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21((&X60Qx_245));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_244);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_243);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21((&X60Qx_242));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_241);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_240);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(row_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_238);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(column_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_237);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_236);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_234);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_232);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_231);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_230);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_229);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_228);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_226);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_224);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_223);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_222);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_220);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(pixels_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_214);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_213);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_212);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_210);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&colour_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_209);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(words_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_203);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_202);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_200);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_199);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(kept_0);
    eQdestroy_1_Il9fjhi1_con0ljxz8(X60Qx_196);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_195);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_194);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_193);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_192);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&between_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_191);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_189);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_188);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_187);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(edges_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_174);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(big_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_173);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_172);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_170);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(large_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_164);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_163);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_162);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_161);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_159);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_157);
    eQdestroy_1_Il80but_dra68ls39(X60Qx_156);
    eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_155);
    eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_154);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&named_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_153);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(drawn_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_146);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(many_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_145);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_144);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_142);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(taped_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_136);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_135);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_131);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_130);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_128);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_127);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_125);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_124);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_122);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_121));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_120);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(wide_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_114);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_113);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_112);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_111);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_109);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(plain_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_97);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(svg_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_86);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_84);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_83);
    nimStrDestroy(X60Qx_82);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_81);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_80);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_78);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_77));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_76);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_75);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_74);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_72);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_69);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(bare_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_55);
    nimStrDestroy(X60Qx_53);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_52);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_51);
    nimStrDestroy(X60Qx_49);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_47);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_46);
    nimStrDestroy(X60Qx_44);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_43);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_42);
    eQdestroy_1_I7a20g9_con0ljxz8(X60Qx_40);
    nimStrDestroy(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_36);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_34);
    nimStrDestroy(X60Qdc_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_28);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_teskjhck21((&copyOfMemory_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21((&s_3));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(odd_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(a_1);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_9);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
    exc_0_sysvq0asl = X60QexitExc_74;
    return X60Qx_245.fld_0;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_6 = column_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21((&column_0.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_7 = row_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21((&row_0.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_246 = plusQ_0_opeox9hqg(X60Qtmp_6, X60Qtmp_7);
  if  (X60Qx_246.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_75 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_246);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21((&X60Qx_245));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_244);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_243);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21((&X60Qx_242));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_241);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_240);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(row_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_238);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(column_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_237);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_236);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_234);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_232);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_231);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_230);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_229);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_228);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_226);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_224);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_223);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_222);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_220);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(pixels_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_214);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_213);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_212);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_210);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&colour_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_209);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(words_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_203);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_202);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_200);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_199);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(kept_0);
    eQdestroy_1_Il9fjhi1_con0ljxz8(X60Qx_196);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_195);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_194);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_193);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_192);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&between_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_191);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_189);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_188);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_187);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(edges_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_174);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(big_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_173);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_172);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_170);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(large_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_164);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_163);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_162);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_161);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_159);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_157);
    eQdestroy_1_Il80but_dra68ls39(X60Qx_156);
    eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_155);
    eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_154);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&named_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_153);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(drawn_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_146);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(many_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_145);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_144);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_142);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(taped_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_136);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_135);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_131);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_130);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_128);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_127);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_125);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_124);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_122);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_121));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_120);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(wide_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_114);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_113);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_112);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_111);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_109);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(plain_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_97);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(svg_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_86);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_84);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_83);
    nimStrDestroy(X60Qx_82);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_81);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_80);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_78);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_77));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_76);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_75);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_74);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_72);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_69);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(bare_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_55);
    nimStrDestroy(X60Qx_53);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_52);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_51);
    nimStrDestroy(X60Qx_49);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_47);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_46);
    nimStrDestroy(X60Qx_44);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_43);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_42);
    eQdestroy_1_I7a20g9_con0ljxz8(X60Qx_40);
    nimStrDestroy(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_36);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_34);
    nimStrDestroy(X60Qdc_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_28);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_teskjhck21((&copyOfMemory_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21((&s_3));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(odd_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(a_1);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_9);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
    exc_0_sysvq0asl = X60QexitExc_75;
    return X60Qx_246.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_dra68ls39 X60Qx_247 = strided_0_dra68ls39(X60Qx_246.fld_1);
  if  (X60Qx_247.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_76 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21((&X60Qx_247));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_246);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21((&X60Qx_245));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_244);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_243);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21((&X60Qx_242));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_241);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_240);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(row_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_238);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(column_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_237);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_236);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_234);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_232);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_231);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_230);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_229);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_228);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_226);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_224);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_223);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_222);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_220);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(pixels_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_214);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_213);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_212);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_210);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&colour_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_209);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(words_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_203);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_202);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_200);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_199);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(kept_0);
    eQdestroy_1_Il9fjhi1_con0ljxz8(X60Qx_196);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_195);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_194);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_193);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_192);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&between_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_191);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_189);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_188);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_187);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(edges_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_174);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(big_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_173);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_172);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_170);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(large_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_164);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_163);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_162);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_161);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_159);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_157);
    eQdestroy_1_Il80but_dra68ls39(X60Qx_156);
    eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_155);
    eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_154);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&named_0));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_153);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(drawn_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_146);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(many_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_145);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_144);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_142);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(taped_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_136);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_135);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_131);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_130);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_128);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_127);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_125);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_124);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_122);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_121));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_120);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(wide_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_114);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_113);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_112);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_111);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_109);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(plain_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_97);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(svg_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_86);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_84);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_83);
    nimStrDestroy(X60Qx_82);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_81);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_80);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_78);
    eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_77));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_76);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_75);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_74);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_72);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_69);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(bare_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_55);
    nimStrDestroy(X60Qx_53);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_52);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_51);
    nimStrDestroy(X60Qx_49);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_48);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_47);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_46);
    nimStrDestroy(X60Qx_44);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_43);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_42);
    eQdestroy_1_I7a20g9_con0ljxz8(X60Qx_40);
    nimStrDestroy(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_36);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_34);
    nimStrDestroy(X60Qdc_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_28);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_teskjhck21((&copyOfMemory_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21((&s_3));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(odd_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(a_1);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_9);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
    exc_0_sysvq0asl = X60QexitExc_76;
    return X60Qx_247.fld_0;}
  ;
  Strided_0_dra68ls39 X60Qtmp_8 = X60Qx_242.fld_1;
  eQwasmovedQ_SX53tridedX2e0X2edra68ls39_0_dra68ls39((&X60Qx_242.fld_1));
  Strided_0_dra68ls39 X60Qtmp_9 = X60Qx_245.fld_1;
  eQwasmovedQ_SX53tridedX2e0X2edra68ls39_0_dra68ls39((&X60Qx_245.fld_1));
  Strided_0_dra68ls39 X60Qtmp_10 = X60Qx_247.fld_1;
  eQwasmovedQ_SX53tridedX2e0X2edra68ls39_0_dra68ls39((&X60Qx_247.fld_1));
  seq_0_Ih8nqox1_dra68ls39 X60Qx_248 = atQ_0_Ihqerio_teskjhck21((X60Qt_0_IAarraySX53tridedX2e0X2edra68ls39S3_teskjhck21){
    .a = {
      X60Qtmp_8, X60Qtmp_9, X60Qtmp_10}}
  );
  seq_0_Ixdx2fh1_alg6wab0a X60Qx_249 = atQ_0_Ifpvyyi_dectcgkg81((X60Qt_0_IAarraySstringX2e0X2esysvq0aslS2_dectcgkg81){
    .a = {
      (string_0_sysvq0asl){
        .bytes_0 = 11009ull, .more_0 = NIM_NIL}
      , (string_0_sysvq0asl){
        .bytes_0 = 15617ull, .more_0 = NIM_NIL}}}
  );
  seq_0_Iotb7mc_alg6wab0a X60Qx_250 = newSeqUninit_0_I7whkjh1X60Qbody_0_dra68ls39(IL64(0));
  DrawOptions_0_dra68ls39 X60Qx_251 = drawOptions_0_dra68ls39(NIM_FALSE, NIM_TRUE, NIM_TRUE, IL64(-1), NIM_TRUE, NIM_TRUE, NIM_TRUE, NIM_FALSE, NIM_FALSE, IL64(0), (string_0_sysvq0asl){
    .bytes_0 = 0ull, .more_0 = NIM_NIL}
  , IL64(0), NIM_TRUE, X60Qx_250);
  string_0_sysvq0asl beside_0 = drawBeside_0_dra68ls39(X60Qx_248, X60Qx_249, (&X60Qx_251));
  {
    NI64 X60Qx_254 = occurrences_0_teskjhck21(beside_0, (string_0_sysvq0asl){
      .bytes_0 = 2467255110261826558ull, .more_0 = (&strlit_0_I15041252304600081885_teskjhck21)}
    );
    if  ((!(X60Qx_254 == IL64(2)))) {
      {
        goto X60QL_253;}}
    ;
    {
      NI64 X60Qx_255 = occurrences_0_teskjhck21(beside_0, (string_0_sysvq0asl){
        .bytes_0 = 8314045560103845118ull, .more_0 = (&strlit_0_I17018909782673499590_teskjhck21)}
      );
      if  (X60Qx_255 == IL64(12)) {
        {
          goto X60QL_252;}}
      ;}
    X60QL_253: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );}
  X60QL_252: ;
  NI64 X60Qx_256 = occurrences_0_teskjhck21(beside_0, (string_0_sysvq0asl){
    .bytes_0 = 8314045560103845118ull, .more_0 = (&strlit_0_I14926014962289486477_teskjhck21)}
  );
  if  ((!(X60Qx_256 == IL64(1)))) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_77 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  nimStrDestroy(beside_0);
  eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_251));
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_250);
  eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_249);
  eQdestroy_1_I23jbh2_dra68ls39(X60Qx_248);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21((&X60Qx_247));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_246);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21((&X60Qx_245));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_244);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_243);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21((&X60Qx_242));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_241);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_240);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(row_0);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_238);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(column_0);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_237);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_236);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_234);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_232);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_231);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_230);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_229);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_228);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_226);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_224);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_223);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_222);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_220);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(pixels_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_214);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_213);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_212);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_210);
  eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&colour_0));
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_209);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(words_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_203);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_202);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_200);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_199);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(kept_0);
  eQdestroy_1_Il9fjhi1_con0ljxz8(X60Qx_196);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_195);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_194);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_193);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_192);
  eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&between_0));
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_191);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_189);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_188);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_187);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(edges_0);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_174);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(big_0);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_173);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_172);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_170);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(large_0);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_164);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_163);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_162);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_161);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_159);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_157);
  eQdestroy_1_Il80but_dra68ls39(X60Qx_156);
  eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_155);
  eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_154);
  eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&named_0));
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_153);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(drawn_0);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_146);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(many_0);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_145);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_144);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_142);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(taped_0);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_136);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_135);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_131);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_130);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_128);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_127);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_125);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_124);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_122);
  eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_121));
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_120);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(wide_0);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_114);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_113);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_112);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_111);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_109);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(plain_0);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_97);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(svg_0);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_86);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_84);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_83);
  nimStrDestroy(X60Qx_82);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_81);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_80);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_78);
  eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_77));
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_76);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_75);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_74);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_72);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_71);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_69);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_68);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(bare_0);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_55);
  nimStrDestroy(X60Qx_53);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_52);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_51);
  nimStrDestroy(X60Qx_49);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_48);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_47);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_46);
  nimStrDestroy(X60Qx_44);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_43);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_42);
  eQdestroy_1_I7a20g9_con0ljxz8(X60Qx_40);
  nimStrDestroy(X60Qx_38);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_37);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_36);
  eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_34);
  nimStrDestroy(X60Qdc_1);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_32);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qx_30);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qx_28);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_teskjhck21((&copyOfMemory_0));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21((&s_3));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(odd_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(a_1);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_10);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qx_9);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
  exc_0_sysvq0asl = X60QexitExc_77;
  return IL64(0);}
seq_0_Iotb7mc_alg6wab0a newSeq_1_Ifq0odo1X60Qbody_0_teskjhck21(NI64 sizeX60Qb_5){
  seq_0_Iotb7mc_alg6wab0a result_38;
  if  (sizeX60Qb_5 == IL64(0)) {
    result_38 = (seq_0_Iotb7mc_alg6wab0a){
      .len_0 = sizeX60Qb_5, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_0 = memSizeInBytes_0_Iqj0wsf_alg6wab0a(sizeX60Qb_5);
    void* X60Qx_270 = alloc_1_sysvq0asl(memSize_0);
    result_38 = (seq_0_Iotb7mc_alg6wab0a){
      .len_0 = sizeX60Qb_5, .data_0 = ((NI64*)X60Qx_270)}
    ;
    if  ((!(result_38.data_0 == NIM_NIL))) {
      NI64 i_13 = IL64(0);
      if  (i_13 < sizeX60Qb_5) {
        while  (NIM_TRUE) {
          result_38.data_0[i_13] = ((NI64)IL64(0));
          i_13 = ((NI64)(i_13 + IL64(1)));
          if (!(i_13 < sizeX60Qb_5)) break;}}
      ;
      XC2QXB4Qlx_1: ;}
    else {
      result_38.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_0);}
    ;}
  ;
  return result_38;}
static inline seq_0_Ixdx2fh1_alg6wab0a newSeqUninit_0_Im3cqd9X60Qbody_0_teskjhck21(NI64 sizeX60Qb_7){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Ixdx2fh1_alg6wab0a result_40;
  if  (sizeX60Qb_7 == IL64(0)) {
    result_40 = (seq_0_Ixdx2fh1_alg6wab0a){
      .len_0 = sizeX60Qb_7, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_1;
    {
      {
        NI64 X60QconstRefTempX60Qh_226;
        LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qb_7, sizeof(string_0_sysvq0asl), &X60QconstRefTempX60Qh_226);
        memSize_1 = X60QconstRefTempX60Qh_226;
        if  (LENGC_OVF_) {
          goto XC2QXB4QctX60Qh_228;}
        ;
        XC2QXB4QczX60Qh_227: ;
        if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qb_7))) {
          goto XC2QXB4QceX60Qh_229;}
        ;
        XC2QXB4QctX60Qh_228: ;
        {
          memSize_1 = ((NI64)IL64(9223372036854775807));}
        XC2QXB4QceX60Qh_229: ;
        returnLabelX60Qh_230: ;}}
    void* X60Qx_271 = alloc_1_sysvq0asl(memSize_1);
    result_40 = (seq_0_Ixdx2fh1_alg6wab0a){
      .len_0 = sizeX60Qb_7, .data_0 = ((string_0_sysvq0asl*)X60Qx_271)}
    ;
    if  ((!(result_40.data_0 == NIM_NIL))) {
      string_0_sysvq0asl X60Qx_272 = (string_0_sysvq0asl){
        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
      ;}
    else {
      result_40.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_1);}
    ;}
  ;
  return result_40;}
seq_0_I99ua0k1_dra68ls39 atQ_0_Ivrirwn1_teskjhck21(X60Qt_0_IAarraySX41xisX2e0X2edra68ls39S2_teskjhck21 a_27){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_I99ua0k1_dra68ls39 result_41;
  {
    NI64 sizeX60QbX60Qh_244 = ((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1)));
    {
      if  (sizeX60QbX60Qh_244 == IL64(0)) {
        result_41 = (seq_0_I99ua0k1_dra68ls39){
          .len_0 = sizeX60QbX60Qh_244, .data_0 = NIM_NIL}
        ;}
      else {
        NI64 memSizeX60Qh_246;
        {
          {
            NI64 X60QconstRefTempX60Qh_252;
            LENGC_OVF_ = __builtin_mul_overflow(sizeX60QbX60Qh_244, sizeof(Axis_0_dra68ls39), &X60QconstRefTempX60Qh_252);
            memSizeX60Qh_246 = X60QconstRefTempX60Qh_252;
            if  (LENGC_OVF_) {
              goto XC2QXB4QctX60Qh_254;}
            ;
            XC2QXB4QczX60Qh_253: ;
            if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60QbX60Qh_244))) {
              goto XC2QXB4QceX60Qh_255;}
            ;
            XC2QXB4QctX60Qh_254: ;
            {
              memSizeX60Qh_246 = ((NI64)IL64(9223372036854775807));}
            XC2QXB4QceX60Qh_255: ;
            returnLabelX60Qh_256: ;}}
        void* X60QxX60Qh_247 = alloc_1_sysvq0asl(memSizeX60Qh_246);
        result_41 = (seq_0_I99ua0k1_dra68ls39){
          .len_0 = sizeX60QbX60Qh_244, .data_0 = ((Axis_0_dra68ls39*)X60QxX60Qh_247)}
        ;
        if  ((!(result_41.data_0 == NIM_NIL))) {
          string_0_sysvq0asl X60QxX60Qh_248 = (string_0_sysvq0asl){
            .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
          ;}
        else {
          result_41.len_0 = IL64(0);
          oomHandler_0_sysvq0asl(memSizeX60Qh_246);}
        ;}
      ;
      returnLabelX60Qh_249: ;}}
  if  ((!(result_41.data_0 == NIM_NIL))) {
    NI64 i_15 = IL64(0);
    if  (i_15 < ((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))) {
      while  (NIM_TRUE) {
        result_41.data_0[i_15] = a_27.a[((NI)((NI64)(i_15 + ((NI64)((NI64)IL64(0))))))];
        i_15 = ((NI64)(i_15 + IL64(1)));
        if (!(i_15 < ((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1))))) break;}}
    ;
    XC2QXB4Qlx_1: ;}
  else {
    {
      {
        NI idxX60Qh_258 = IL64(0);
        if  (idxX60Qh_258 < IL64(2)) {
          while  (NIM_TRUE) {
            eQdestroyQ_SX41xisX2e0X2edra68ls39_0_dra68ls39((&(*(&a_27)).a[idxX60Qh_258]));
            idxX60Qh_258 = ((NI)(idxX60Qh_258 + IL64(1)));
            if (!(idxX60Qh_258 < IL64(2))) break;}}
        ;
        XC2QXB4QlxX60Qh_259: ;
        returnLabelX60Qh_260: ;}}}
  ;
  return result_41;}
seq_0_Ih8nqox1_dra68ls39 atQ_0_Ihqerio_teskjhck21(X60Qt_0_IAarraySX53tridedX2e0X2edra68ls39S3_teskjhck21 a_30){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Ih8nqox1_dra68ls39 result_45;
  {
    NI64 sizeX60QbX60Qh_317 = ((NI64)(((NI64)(((NI64)((NI64)IL64(2))) - ((NI64)((NI64)IL64(0))))) + IL64(1)));
    {
      if  (sizeX60QbX60Qh_317 == IL64(0)) {
        result_45 = (seq_0_Ih8nqox1_dra68ls39){
          .len_0 = sizeX60QbX60Qh_317, .data_0 = NIM_NIL}
        ;}
      else {
        NI64 memSizeX60Qh_319;
        {
          {
            NI64 X60QconstRefTempX60Qh_325;
            LENGC_OVF_ = __builtin_mul_overflow(sizeX60QbX60Qh_317, sizeof(Strided_0_dra68ls39), &X60QconstRefTempX60Qh_325);
            memSizeX60Qh_319 = X60QconstRefTempX60Qh_325;
            if  (LENGC_OVF_) {
              goto XC2QXB4QctX60Qh_327;}
            ;
            XC2QXB4QczX60Qh_326: ;
            if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60QbX60Qh_317))) {
              goto XC2QXB4QceX60Qh_328;}
            ;
            XC2QXB4QctX60Qh_327: ;
            {
              memSizeX60Qh_319 = ((NI64)IL64(9223372036854775807));}
            XC2QXB4QceX60Qh_328: ;
            returnLabelX60Qh_329: ;}}
        void* X60QxX60Qh_320 = alloc_1_sysvq0asl(memSizeX60Qh_319);
        result_45 = (seq_0_Ih8nqox1_dra68ls39){
          .len_0 = sizeX60QbX60Qh_317, .data_0 = ((Strided_0_dra68ls39*)X60QxX60Qh_320)}
        ;
        if  ((!(result_45.data_0 == NIM_NIL))) {
          string_0_sysvq0asl X60QxX60Qh_321 = (string_0_sysvq0asl){
            .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
          ;}
        else {
          result_45.len_0 = IL64(0);
          oomHandler_0_sysvq0asl(memSizeX60Qh_319);}
        ;}
      ;
      returnLabelX60Qh_322: ;}}
  if  ((!(result_45.data_0 == NIM_NIL))) {
    NI64 i_18 = IL64(0);
    if  (i_18 < ((NI64)(((NI64)(((NI64)((NI64)IL64(2))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))) {
      while  (NIM_TRUE) {
        result_45.data_0[i_18] = a_30.a[((NI)((NI64)(i_18 + ((NI64)((NI64)IL64(0))))))];
        i_18 = ((NI64)(i_18 + IL64(1)));
        if (!(i_18 < ((NI64)(((NI64)(((NI64)((NI64)IL64(2))) - ((NI64)((NI64)IL64(0))))) + IL64(1))))) break;}}
    ;
    XC2QXB4Qlx_1: ;}
  else {
    {
      {
        NI idxX60Qh_331 = IL64(0);
        if  (idxX60Qh_331 < IL64(3)) {
          while  (NIM_TRUE) {
            eQdestroyQ_SX53tridedX2e0X2edra68ls39_0_dra68ls39((&(*(&a_30)).a[idxX60Qh_331]));
            idxX60Qh_331 = ((NI)(idxX60Qh_331 + IL64(1)));
            if (!(idxX60Qh_331 < IL64(3))) break;}}
        ;
        XC2QXB4QlxX60Qh_332: ;
        returnLabelX60Qh_333: ;}}}
  ;
  return result_45;}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_958 = dest_0.fld_1;
    {
      if  (destX60Qh_958) {
        NB8 X60QxX60Qh_959 = arcDec_0_sysvq0asl((&(*destX60Qh_958).r_00));
        if  (X60QxX60Qh_959) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_958).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_958);}
        ;}
      ;
      returnLabelX60Qh_960: ;}}}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_teskjhck21(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_dra68ls39* dest_0){
  eQdestroyQ_SX53tridedX2e0X2edra68ls39_0_dra68ls39((&(*dest_0).fld_1));}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_teskjhck21(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm* dest_0){
  eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*dest_0).fld_1));}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_teskjhck21(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 dest_0){
  eQdestroy_1_Iez2nr5_alg6wab0a(dest_0.fld_1);}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_0_teskjhck21(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_dra68ls39 dest_0){
  nimStrDestroy(dest_0.fld_1);}
void eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_teskjhck21(X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* dest_0){
  if  (dest_0) {
    NB8 X60Qx_0 = arcDec_0_sysvq0asl((&(*dest_0).r_00));
    if  (X60Qx_0) {
      Exception_0_sysvq0asl* X60QvtableTemp_1 = (&(*dest_0).d_00);
      ((X60Qt_0_ISX45xceptionX2e0X2esysvq0aslSEAnimcallZAfalseZAR39_ask8eew22)(*(*X60QvtableTemp_1).Q.vt_00).mt_0[IL64(0)])((&(*X60QvtableTemp_1)));
      deallocFixed_0_sysvq0asl(dest_0);}
    ;}
  ;}
X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_teskjhck21(X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* src_0){
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* dest_0;
  if  (src_0) {
    arcInc_0_sysvq0asl((&(*src_0).r_00));}
  ;
  dest_0 = src_0;
  return dest_0;}
void eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_teskjhck21(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** dest_0){
  (*dest_0) = NIM_NIL;}
N_NOINLINE void X60Qini_0_teskjhck21(void){
  if (X60QiniGuard_0_teskjhck21){
    return;}
  X60QiniGuard_0_teskjhck21 = NIM_TRUE;
  X60Qini_0_sysvq0asl();
  X60Qini_0_syn1lfpjv();
  X60Qini_0_vfsc9jn7();
  X60Qini_0_nifrvbbuv();
  X60Qini_0_nim09iemr();
  ErrorCode_0_sysvq0asl X60Qcode_3;
  {
    {
      ErrorCode_0_sysvq0asl X60QcanRaise_2 = run_0_teskjhck21();
      if  (X60QcanRaise_2) {
        X60Qcode_3 = X60QcanRaise_2;
        goto X60Qexlab_0;}
      ;}}
  goto X60Qexend_1;
  X60Qexlab_0: ;
  {
    {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_3 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_teskjhck21(exc_0_sysvq0asl);
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_teskjhck21(exc_0_sysvq0asl);
      exc_0_sysvq0asl = NIM_NIL;
      X60Qt_0_IArefSX41rrayX45rrorX2eX4fbjX2e0X2efaignbvsy1_ask8eew22* e_0 = ((X60Qt_0_IArefSX41rrayX45rrorX2eX4fbjX2e0X2efaignbvsy1_ask8eew22*)X60Qerr_3);
      if  ((!NIM_FALSE)) {
        {
          failedAssertImpl_0_assy765wm((*e_0).d_00.Q.msg_0);}}
      ;
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_teskjhck21(X60Qerr_3);}}
  X60Qexend_1: ;}
static inline openArray_0_Ij9i6zj_alg6wab0a toOpenArray_1_I0f1kd4_ans73xenm(seq_0_Iotb7mc_alg6wab0a* s_13){
  openArray_0_Ij9i6zj_alg6wab0a result_42;
  NI64* X60Qx_193;
  {
    {
      X60Qx_193 = (*s_13).data_0;
      returnLabelX60Qh_1166: ;}}
  result_42 = (openArray_0_Ij9i6zj_alg6wab0a){
    .a_0 = X60Qx_193, .len_0 = (*s_13).len_0}
  ;
  return result_42;}
static inline NI64 len_3_I12oavy1_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_15){
  NI64 result_13;
  result_13 = s_15.len_0;
  return result_13;}
static inline void putQ_8_Ijgx1q61_bufycwoyy1(seq_0_Iotb7mc_alg6wab0a* s_11, NI64 i_6, NI64 elem_2){
  if  ((!(i_6 < (*s_11).len_0))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I254376287442003950_bufycwoyy1)}
    );}
  ;
  if  ((!(IL64(0) <= i_6))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I5800680306735620323_bufycwoyy1)}
    );}
  ;
  {
    {
      (*s_11).data_0[i_6] = elem_2;
      returnLabelX60Qh_1131: ;}}}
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
static inline openArray_0_I8jqt5c1_ask5c81m5 toOpenArray_1_I4quhor1_ask8eew22(seq_0_Izimvvd1_ans73xenm* s_3){
  openArray_0_I8jqt5c1_ask5c81m5 result_11;
  NF64* X60Qx_344;
  {
    {
      X60Qx_344 = (*s_3).data_0;
      returnLabelX60Qh_10372: ;}}
  result_11 = (openArray_0_I8jqt5c1_ask5c81m5){
    .a_0 = X60Qx_344, .len_0 = (*s_3).len_0}
  ;
  return result_11;}
static inline openArray_0_Ijejnmx1_funtz6gny toOpenArray_1_Im74yr11_priyr5l701(seq_0_Iflf8jf1_con0ljxz8* s_27){
  openArray_0_Ijejnmx1_funtz6gny result_31;
  NB8* X60Qx_20;
  {
    {
      X60Qx_20 = (*s_27).data_0;
      returnLabelX60Qh_135: ;}}
  result_31 = (openArray_0_Ijejnmx1_funtz6gny){
    .a_0 = X60Qx_20, .len_0 = (*s_27).len_0}
  ;
  return result_31;}
static inline seq_0_Iotb7mc_alg6wab0a newSeqUninit_0_I7whkjh1X60Qbody_0_dra68ls39(NI64 sizeX60Qb_8){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Iotb7mc_alg6wab0a result_57;
  if  (sizeX60Qb_8 == IL64(0)) {
    result_57 = (seq_0_Iotb7mc_alg6wab0a){
      .len_0 = sizeX60Qb_8, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_0;
    {
      {
        NI64 X60QconstRefTempX60Qh_430;
        LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qb_8, sizeof(NI64), &X60QconstRefTempX60Qh_430);
        memSize_0 = X60QconstRefTempX60Qh_430;
        if  (LENGC_OVF_) {
          goto XC2QXB4QctX60Qh_432;}
        ;
        XC2QXB4QczX60Qh_431: ;
        if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qb_8))) {
          goto XC2QXB4QceX60Qh_433;}
        ;
        XC2QXB4QctX60Qh_432: ;
        {
          memSize_0 = ((NI64)IL64(9223372036854775807));}
        XC2QXB4QceX60Qh_433: ;
        returnLabelX60Qh_434: ;}}
    void* X60Qx_632 = alloc_1_sysvq0asl(memSize_0);
    result_57 = (seq_0_Iotb7mc_alg6wab0a){
      .len_0 = sizeX60Qb_8, .data_0 = ((NI64*)X60Qx_632)}
    ;
    if  ((!(result_57.data_0 == NIM_NIL))) {
      string_0_sysvq0asl X60Qx_633 = (string_0_sysvq0asl){
        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
      ;}
    else {
      result_57.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_0);}
    ;}
  ;
  return result_57;}
static inline void eQwasMoved_1_I5vdnla_alg6wab0a(seq_0_Ixdx2fh1_alg6wab0a* s_12){
  (*s_12).len_0 = IL64(0);
  (*s_12).data_0 = NIM_NIL;}
static inline void eQwasMoved_1_Iw1lg1o1_dra68ls39(seq_0_I99ua0k1_dra68ls39* s_99){
  (*s_99).len_0 = IL64(0);
  (*s_99).data_0 = NIM_NIL;}
static inline void eQwasMoved_1_Ia0kll01_alg6wab0a(seq_0_Iotb7mc_alg6wab0a* s_8){
  (*s_8).len_0 = IL64(0);
  (*s_8).data_0 = NIM_NIL;}
static inline void eQwasMoved_1_I56ilcm1_con0ljxz8(seq_0_Iysn62v1_con0ljxz8* s_166){
  (*s_166).len_0 = IL64(0);
  (*s_166).data_0 = NIM_NIL;}
static inline NI64 memSizeInBytes_0_Iqj0wsf_alg6wab0a(NI64 size_6){
  NB8 LENGC_OVF_ = NIM_FALSE;
  NI64 result_21;
  NI64 X60QconstRefTemp_0;
  LENGC_OVF_ = __builtin_mul_overflow(size_6, sizeof(NI64), &X60QconstRefTemp_0);
  result_21 = X60QconstRefTemp_0;
  if  (LENGC_OVF_) {
    goto XC2QXB4Qct_1;}
  ;
  XC2QXB4Qcz_3: ;
  if  ((!(((NI64)IL64(4611686018427387903)) < size_6))) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qct_1: ;
  {
    result_21 = ((NI64)IL64(9223372036854775807));}
  XC2QXB4Qce_2: ;
  return result_21;}
static inline NB8 arcDec_0_sysvq0asl(NI64* memLoc_1){
  NB8 result_232;
  NI64 X60Qx_238 = __atomic_load_n((&(*memLoc_1)), __ATOMIC_ACQUIRE);
  if  (X60Qx_238 == IL64(0)) {
    {
      result_232 = NIM_TRUE;}}
  else {
    {
      NI64 X60Qx_239 = __atomic_sub_fetch((&(*memLoc_1)), IL64(1), __ATOMIC_SEQ_CST);
      result_232 = (X60Qx_239 < IL64(0));}}
  ;
  return result_232;}
static inline void arcInc_0_sysvq0asl(NI64* memLoc_0){
  NI64 X60Qx_237 = __atomic_add_fetch((&(*memLoc_0)), IL64(1), __ATOMIC_SEQ_CST);}
