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
typedef struct X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm;
typedef struct Index_0_braz3ue8c Index_0_braz3ue8c;
typedef struct LongString_0_sysvq0asl LongString_0_sysvq0asl;
typedef struct X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1 X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1;
typedef struct X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1;
typedef struct Rtti_0_sysvq0asl Rtti_0_sysvq0asl;
typedef struct X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs;
typedef struct X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1;
typedef struct Reading_0_tap0nnptj1 Reading_0_tap0nnptj1;
typedef struct seq_0_I2o7qlg1_ans73xenm{
  NI64 len_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** data_0;}
seq_0_I2o7qlg1_ans73xenm;
typedef struct openArray_0_Iud7g38_ans73xenm{
  Index_0_braz3ue8c* a_0;
  NI64 len_0;}
openArray_0_Iud7g38_ans73xenm;
typedef struct HSlice_0_I51gfm81_ask5c81m5{
  NI64 a_0;
  NI64 b_0;}
HSlice_0_I51gfm81_ask5c81m5;
typedef struct seq_0_Iotb7mc_alg6wab0a{
  NI64 len_0;
  NI64* data_0;}
seq_0_Iotb7mc_alg6wab0a;
typedef struct openArray_0_Ij9i6zj_alg6wab0a{
  NI64* a_0;
  NI64 len_0;}
openArray_0_Ij9i6zj_alg6wab0a;
typedef struct HSlice_0_Ii5kgy01_ans73xenm{
  NI64 a_0;
  NI64 b_0;}
HSlice_0_Ii5kgy01_ans73xenm;
typedef struct openArray_0_I8jqt5c1_ask5c81m5{
  NF64* a_0;
  NI64 len_0;}
openArray_0_I8jqt5c1_ask5c81m5;
typedef struct HSlice_0_I6e0t4q1_ans73xenm{
  NI64 a_0;
  NI64 b_0;}
HSlice_0_I6e0t4q1_ans73xenm;
typedef struct seq_0_Ibk2mnh_ask5c81m5{
  NI64 len_0;
  Index_0_braz3ue8c* data_0;}
seq_0_Ibk2mnh_ask5c81m5;
typedef struct Complex_0_Ilfacl51_ask5c81m5{
  NF64 re_0;
  NF64 im_0;}
Complex_0_Ilfacl51_ask5c81m5;
typedef struct string_0_sysvq0asl{
  NU64 bytes_0;
  LongString_0_sysvq0asl* more_0;}
string_0_sysvq0asl;
typedef struct X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5{
  string_0_sysvq0asl fld_0;
  string_0_sysvq0asl fld_1;}
X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5;
typedef struct X60Qt_0_IAarrayAtupleSstringX2e0X2esysvq0aslSR12ZS1_ask5c81m5{
  X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5 a[IL64(1)];}
X60Qt_0_IAarrayAtupleSstringX2e0X2esysvq0aslSR12ZS1_ask5c81m5;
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
typedef struct Exception_0_sysvq0asl{
  RootObj_0_sysvq0asl Q;
  string_0_sysvq0asl msg_0;}
Exception_0_sysvq0asl;
typedef struct X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm{
  NI r_00;
  Exception_0_sysvq0asl d_00;}
X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm;
typedef NU8 IndexKind_0_braz3ue8c;

#define ikOne_0_braz3ue8c ((NU8)IL64(0))
#define ikRange_0_braz3ue8c ((NU8)IL64(1))
#define ikWhole_0_braz3ue8c ((NU8)IL64(2))
#define ikNewAxis_0_braz3ue8c ((NU8)IL64(3))
#define ikRest_0_braz3ue8c ((NU8)IL64(4))
#define ikArray_0_braz3ue8c ((NU8)IL64(5))
typedef NU8 IndexWay_0_braz3ue8c;

#define wayAlone_0_braz3ue8c ((NU8)IL64(0))
#define wayPairs_0_braz3ue8c ((NU8)IL64(1))
#define wayBlock_0_braz3ue8c ((NU8)IL64(2))
typedef struct Index_0_braz3ue8c{
  IndexKind_0_braz3ue8c kind_0;
  NI64 first_0;
  NI64 last_0;
  NI64 step_0;
  NB8 firstFromEnd_0;
  NB8 lastFromEnd_0;
  NB8 firstOpen_0;
  NB8 lastOpen_0;
  IndexWay_0_braz3ue8c way_0;
  seq_0_I2o7qlg1_ans73xenm by_0;}
Index_0_braz3ue8c;
typedef struct X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm{
  Index_0_braz3ue8c a[IL64(2)];}
X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm;
typedef struct X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS3_ask5c81m5{
  Index_0_braz3ue8c a[IL64(3)];}
X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS3_ask5c81m5;
typedef struct X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm{
  Index_0_braz3ue8c a[IL64(1)];}
X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_ask5c81m5{
  ErrorCode_0_sysvq0asl fld_0;
  Index_0_braz3ue8c fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_ask5c81m5;
typedef struct X60Qt_0_IAarrayAiS64ZS2_ans73xenm{
  NI64 a[IL64(2)];}
X60Qt_0_IAarrayAiS64ZS2_ans73xenm;
typedef struct X60Qt_0_IAarrayAfS64ZS2_ask5c81m5{
  NF64 a[IL64(2)];}
X60Qt_0_IAarrayAfS64ZS2_ask5c81m5;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5{
  ErrorCode_0_sysvq0asl fld_0;
  NI64 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5;
typedef struct LongString_0_sysvq0asl{
  NI64 fullLen_0;
  NI64 rc_0;
  NI64 capImpl_0;
  NC8 data_0[];}
LongString_0_sysvq0asl;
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
typedef struct Rtti_0_sysvq0asl{
  NI64 dl_0;
  NU32* dy_0;
  void* mt_0[];}
Rtti_0_sysvq0asl;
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
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm dest_0);
void eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** dest_0);
X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* src_0);
void eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_ask5c81m5* dest_0);
extern LongString_0_sysvq0asl const strlit_0_I13587488174169350997_ask5c81m5;
extern LongString_0_sysvq0asl const strlit_0_I8473739888674716479_ask5c81m5;
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm minusQ_7_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_0);
extern __thread X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* exc_0_sysvq0asl;
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm exp_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_8);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm plusQ_4_opeox9hqg(NI64 x1_5, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_5);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm slashQ_4_opeox9hqg(NI64 x1_26, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_26);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm log_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_9);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm starQ_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_15, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_15);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm minusQ_4_opeox9hqg(NI64 x1_12, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_12);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm plusQ_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_1, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm mean_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_135, NB8 keepdims_26);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm XE2QX88QX99Q_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_86, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_86);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm T_5_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_95);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm minusQ_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_8, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_8);
extern seq_0_Iotb7mc_alg6wab0a shape_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_2);
static inline NI64* getQ_8_Ii9b88k_ans73xenm(seq_0_Iotb7mc_alg6wab0a* s_9, NI64 i_5);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm slashQ_2_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_24, NI64 x2_24);
extern void eQdestroy_1_Iez2nr5_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_7);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm copy_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_4);
extern ErrorCode_0_sysvq0asl inPlace_0_opeox9hqg(BinaryOp_0_opsouyxpu op_5, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_92, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_90);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm starQ_2_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_17, NI64 x2_17);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm roofQ_2_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_41, NI64 x2_41);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm max_1_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_122, NI64 axis_16, NB8 keepdims_14);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm sum_1_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_110, NI64 axis_8, NB8 keepdims_2);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm slashQ_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_22, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_22);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm max_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_121, NB8 keepdims_13);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm sum_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_109, NB8 keepdims_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm mean_1_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_136, NI64 axis_24, NB8 keepdims_27);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm std_1_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_143, NI64 axis_28, NF64 correction_5, NB8 keepdims_34);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm min_1_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_125, NI64 axis_18, NB8 keepdims_17);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm sqrt_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_7);
extern Index_0_braz3ue8c specialIndex_0_braz3ue8c(IndexKind_0_braz3ue8c kind_0);
extern Index_0_braz3ue8c toIndex_6_braz3ue8c(Index_0_braz3ue8c* i_2);
static inline openArray_0_Iud7g38_ans73xenm toOpenArray_0_Ipcspu61_ans73xenm(X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm* x_6);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm index_0_braz3ue8c(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_4, openArray_0_Iud7g38_ans73xenm indices_6);
extern void eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c(Index_0_braz3ue8c* dest_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm starQ_4_opeox9hqg(NI64 x1_19, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_19);
static inline openArray_0_Iud7g38_ans73xenm toOpenArray_0_Ibw81pp_ask5c81m5(X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS3_ask5c81m5* x_15);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm cumulativeSum_1_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_149, NB8 includeInitial_1);
extern Index_0_braz3ue8c startingAt_0_braz3ue8c(NI64 first_0);
static inline openArray_0_Iud7g38_ans73xenm toOpenArray_0_Injszpv1_ans73xenm(X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm* x_8);
extern NI64 before_1_braz3ue8c(NI64 last_1);
extern Index_0_braz3ue8c upTo_1_braz3ue8c(NI64 last_3);
extern ErrorCode_0_sysvq0asl assign_0_braz3ue8c(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_12, openArray_0_Iud7g38_ans73xenm indices_11, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* value_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm slashQ_1_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_23, NF64 x2_23);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm maximum_3_witlvx8bf(NI64 x1_95, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_95);
static inline void arcInc_0_sysvq0asl(NI64* memLoc_0);
static inline NB8 arcDec_0_sysvq0asl(NI64* memLoc_1);
extern void eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1(Array_Obj_0_dis5o5k5u1 dest_0);
extern void deallocFixed_0_sysvq0asl(void* p_30);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm clip_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_30, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* min_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* max_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm eqQ_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_46, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_46);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm arange_5_funtz6gny(NI64 stop_6, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* like_17);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm astype_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_10, DType_0_dtyez3dct1 to_0, NB8 copy_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm argmax_1_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_172, NI64 axis_49, NB8 keepdims_42);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm argmin_1_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_174, NI64 axis_50, NB8 keepdims_44);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm solve_0_deceqey121(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_1, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_1);
static inline HSlice_0_I51gfm81_ask5c81m5 ___1_Ie6gtbz_ask5c81m5(NI64 a_8, NI64 b_4);
extern Index_0_braz3ue8c toIndex_5_braz3ue8c(HSlice_0_I51gfm81_ask5c81m5 s_3);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_ask5c81m5 stepped_0_braz3ue8c(Index_0_braz3ue8c* i_5, NI64 step_0);
extern Index_0_braz3ue8c toIndex_1_braz3ue8c(NI64 i_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm ltQ_2_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_57, NI64 x2_57);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_ask5c81m5 toIndex_7_braz3ue8c(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* i_3);
extern ErrorCode_0_sysvq0asl assign_2_braz3ue8c(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_16, openArray_0_Iud7g38_ans73xenm indices_14, NI64 value_5);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm ltQ_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_55, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_55);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm zerosLike_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_71);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm where_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* condition_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_24, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_24);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm ltQ_1_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_56, NF64 x2_56);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm not_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_2);
extern ErrorCode_0_sysvq0asl updatePart_1_opeox9hqg(BinaryOp_0_opsouyxpu op_10, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_2, openArray_0_Iud7g38_ans73xenm indices_2, NF64 x2_96);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm leQ_4_opeox9hqg(NI64 x1_64, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_64);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm minusQ_2_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_10, NI64 x2_10);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm isfinite_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_38);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm countNonzero_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_145, NB8 keepdims_36);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm eqQ_2_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_48, NI64 x2_48);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm ltQ_4_opeox9hqg(NI64 x1_59, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_59);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm argsort_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_4, NI64 axis_8, NB8 descending_1, NB8 stable_1);
extern seq_0_Iotb7mc_alg6wab0a atQ_0_Igs0bam1_ans73xenm(X60Qt_0_IAarrayAiS64ZS2_ans73xenm a_21);
static inline openArray_0_Ij9i6zj_alg6wab0a toOpenArray_1_I0f1kd4_ans73xenm(seq_0_Iotb7mc_alg6wab0a* s_13);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_ask5c81m5 toIndex_8_braz3ue8c(openArray_0_Ij9i6zj_alg6wab0a i_4);
extern seq_0_Ibk2mnh_ask5c81m5 inBlock_0_braz3ue8c(openArray_0_Iud7g38_ans73xenm indices_10);
static inline openArray_0_Iud7g38_ans73xenm toOpenArray_1_I0nobbw_ask5c81m5(seq_0_Ibk2mnh_ask5c81m5* s_9);
extern void eQdestroy_1_I6ixxdt1_ask5c81m5(seq_0_Ibk2mnh_ask5c81m5 s_37);
extern Backend_0_dis5o5k5u1 backend_1_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm arange_3_funtz6gny(NI64 stop_4, Backend_0_dis5o5k5u1 backend_37);
extern seq_0_Ibk2mnh_ask5c81m5 inPairs_0_braz3ue8c(openArray_0_Iud7g38_ans73xenm indices_9);
static inline HSlice_0_Ii5kgy01_ans73xenm ___1_It2rgl21_ans73xenm(NI64 a_20, NI64 b_5);
extern Index_0_braz3ue8c toIndex_3_braz3ue8c(HSlice_0_Ii5kgy01_ans73xenm s_1);
static inline openArray_0_I8jqt5c1_ask5c81m5 toOpenArray_0_I4t9o4d_ask5c81m5(X60Qt_0_IAarrayAfS64ZS2_ask5c81m5* x_17);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_2_I1fyjng_ask5c81m5(openArray_0_I8jqt5c1_ask5c81m5 x_18, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* like_1);
extern NI64 ndim_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_91);
static inline HSlice_0_I6e0t4q1_ans73xenm ___1_If4noih_ans73xenm(NI64 a_13, NI64 b_3);
extern Index_0_braz3ue8c toIndex_2_braz3ue8c(HSlice_0_I6e0t4q1_ans73xenm s_0);
extern ErrorCode_0_sysvq0asl assign_1_braz3ue8c(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_15, openArray_0_Iud7g38_ans73xenm indices_13, NF64 value_4);
extern Complex_0_Ilfacl51_ask5c81m5 X27Qj_0_comvc20t91(string_0_sysvq0asl digits_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm starQ_6_opeox9hqg(Complex_0_Ilfacl51_ask5c81m5 x1_21, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_21);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm abs_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_3);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 toInt_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_89);
extern Complex_0_Ilfacl51_ask5c81m5 starQ_1_comvc20t91(Complex_0_Ilfacl51_ask5c81m5 a_12, NF64 b_11);
extern NI64 size_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_92);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm conj_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_35);
extern NB8 eqQ_21_sysvq0asl(string_0_sysvq0asl a_68, string_0_sysvq0asl b_18);
extern LongString_0_sysvq0asl const strlit_0_I6197347480899321818_ask5c81m5;
extern LongString_0_sysvq0asl const strlit_0_I4953109534709556725_ask5c81m5;
extern LongString_0_sysvq0asl const strlit_0_I16373492165619406032_ask5c81m5;
extern LongString_0_sysvq0asl const strlit_0_I13892352448835061979_ask5c81m5;
extern LongString_0_sysvq0asl const strlit_0_I12057755062797827321_ask5c81m5;
extern N_NOINLINE void __attribute__((noreturn)) panic_0_sysvq0asl(string_0_sysvq0asl s_81);
extern LongString_0_sysvq0asl const strlit_0_I12772532834582577562_ans73xenm;
extern LongString_0_sysvq0asl const strlit_0_I7548690297617547839_ans73xenm;
extern LongString_0_sysvq0asl const strlit_0_I10216917912601904045_ask5c81m5;
extern LongString_0_sysvq0asl const strlit_0_I3678064330700924259_ask5c81m5;
extern LongString_0_sysvq0asl const strlit_0_I15105443308597125182_ask5c81m5;
extern LongString_0_sysvq0asl const strlit_0_I12962063992145673112_ask5c81m5;
extern LongString_0_sysvq0asl const strlit_0_I15012052514327662151_ask5c81m5;
extern LongString_0_sysvq0asl const strlit_0_I495591592244679483_ask5c81m5;
extern LongString_0_sysvq0asl const strlit_0_I8728202281138272202_ask5c81m5;
extern LongString_0_sysvq0asl const strlit_0_I4745561472862360158_ask5c81m5;
extern LongString_0_sysvq0asl const strlit_0_I4437392148863580127_ask5c81m5;
extern LongString_0_sysvq0asl const strlit_0_I12776076735259759917_ask5c81m5;
extern LongString_0_sysvq0asl const strlit_0_I4932984758844727841_ask5c81m5;
extern LongString_0_sysvq0asl const strlit_0_I729451922777933134_ask5c81m5;
extern LongString_0_sysvq0asl const strlit_0_I325214212585257896_ask5c81m5;
extern LongString_0_sysvq0asl const strlit_0_I9411970449297982715_ask5c81m5;
extern LongString_0_sysvq0asl const strlit_0_I13871799003849920114_ask5c81m5;
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm maximum_1_witlvx8bf(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_93, NI64 x2_93);
extern LongString_0_sysvq0asl const strlit_0_I10819035596826617044_ask5c81m5;
extern LongString_0_sysvq0asl const strlit_0_I7410581200264856537_ask5c81m5;
static inline X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** getQ_8_I9q6vih1_ask5c81m5(seq_0_I2o7qlg1_ans73xenm* s_12, NI64 i_4);
extern LongString_0_sysvq0asl const strlit_0_I17924262596340080068_ask5c81m5;
extern LongString_0_sysvq0asl const strlit_0_I4555628805564711903_ask5c81m5;
extern LongString_0_sysvq0asl const strlit_0_I3784232928476833903_ask5c81m5;
extern LongString_0_sysvq0asl const strlit_0_I13642481264996146936_ask5c81m5;
extern LongString_0_sysvq0asl const strlit_0_I14503247744295576629_ask5c81m5;
extern LongString_0_sysvq0asl const strlit_0_I17775328857368721800_ask5c81m5;
extern LongString_0_sysvq0asl const strlit_0_I11421947641901220724_ask5c81m5;
extern LongString_0_sysvq0asl const strlit_0_I5757491271862760354_ask5c81m5;
extern LongString_0_sysvq0asl const strlit_0_I11498967034697033154_ask5c81m5;
extern LongString_0_sysvq0asl const strlit_0_I4235461102375508935_ask5c81m5;
extern LongString_0_sysvq0asl const strlit_0_I550923357473416490_ask5c81m5;
extern LongString_0_sysvq0asl const strlit_0_I844724105126484862_ask5c81m5;
extern LongString_0_sysvq0asl const strlit_0_I13327303268826365167_ask5c81m5;
extern LongString_0_sysvq0asl const strlit_0_I17842200177714750026_ask5c81m5;
extern LongString_0_sysvq0asl const strlit_0_I16921417761792993021_ask5c81m5;
extern LongString_0_sysvq0asl const strlit_0_I15276636990159547515_ask5c81m5;
extern LongString_0_sysvq0asl const strlit_0_I14233189015006567903_ask5c81m5;
extern LongString_0_sysvq0asl const strlit_0_I17181789286163710481_ask5c81m5;
extern LongString_0_sysvq0asl const strlit_0_I9212717336341805128_ask5c81m5;
extern LongString_0_sysvq0asl const strlit_0_I13423234851222374989_ask5c81m5;
extern LongString_0_sysvq0asl const strlit_0_I18347334328296443791_ask5c81m5;
extern LongString_0_sysvq0asl const strlit_0_I15266394043176375604_ask5c81m5;
extern LongString_0_sysvq0asl const strlit_0_I10618703621117503299_ask5c81m5;
extern LongString_0_sysvq0asl const strlit_0_I14926568295006831331_ask5c81m5;
extern LongString_0_sysvq0asl const strlit_0_I14366797017747274170_ask5c81m5;
extern LongString_0_sysvq0asl const strlit_0_I16579561696852965149_ask5c81m5;
extern LongString_0_sysvq0asl const strlit_0_I14405336538099958516_ask5c81m5;
extern LongString_0_sysvq0asl const strlit_0_I177949459607885851_ask5c81m5;
extern LongString_0_sysvq0asl const strlit_0_I7625129425270222749_ask5c81m5;
X60Qt_0_IAarrayAtupleSstringX2e0X2esysvq0aslSR12ZS1_ask5c81m5 const notYet_0_for7lxic31 = {
  .a = {
    {
      .fld_0 = {
        .bytes_0 = 3273661084428758526ull, .more_0 = (&strlit_0_I13587488174169350997_ask5c81m5)}
      , .fld_1 = {
        .bytes_0 = 7019251881018941950ull, .more_0 = (&strlit_0_I8473739888674716479_ask5c81m5)}}}}
;
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm sigmoid_0_for7lxic31(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* z_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_1;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&result_1));
  result_1.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_1 = minusQ_7_opeox9hqg(z_0);
  if  (X60Qx_1.fld_0) {
    result_1.fld_0 = X60Qx_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_3 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_1);
    exc_0_sysvq0asl = X60QexitExc_3;
    return result_1;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_2 = exp_0_funtz6gny(X60Qx_1.fld_1);
  if  (X60Qx_2.fld_0) {
    result_1.fld_0 = X60Qx_2.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_4 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_2);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_1);
    exc_0_sysvq0asl = X60QexitExc_4;
    return result_1;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_2 = X60Qx_2.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60Qx_2.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_3 = plusQ_4_opeox9hqg(IL64(1), X60Qtmp_2);
  if  (X60Qx_3.fld_0) {
    result_1.fld_0 = X60Qx_3.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_5 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_3);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_2);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_1);
    exc_0_sysvq0asl = X60QexitExc_5;
    return result_1;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_3 = X60Qx_3.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60Qx_3.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = slashQ_4_opeox9hqg(IL64(1), X60Qtmp_3);
  if  (X60QcanRaise_0.fld_0) {
    result_1.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_6 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_3);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_2);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_1);
    exc_0_sysvq0asl = X60QexitExc_6;
    return result_1;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_4 = (&result_1.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_4));
  (*X60Qlhs_4) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_7 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_3);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_2);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_1);
  exc_0_sysvq0asl = X60QexitExc_7;
  return result_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm logLoss_0_for7lxic31(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* y_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* p_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_2;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&result_2));
  result_2.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_4 = log_0_funtz6gny(p_0);
  if  (X60Qx_4.fld_0) {
    result_2.fld_0 = X60Qx_4.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_8 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_4);
    exc_0_sysvq0asl = X60QexitExc_8;
    return result_2;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_5 = X60Qx_4.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60Qx_4.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_1 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(y_0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_5 = starQ_0_opeox9hqg(X60Qxc_1, X60Qtmp_5);
  if  (X60Qx_5.fld_0) {
    result_2.fld_0 = X60Qx_5.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_9 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_5);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_4);
    exc_0_sysvq0asl = X60QexitExc_9;
    return result_2;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_2 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(y_0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_6 = minusQ_4_opeox9hqg(IL64(1), X60Qxc_2);
  if  (X60Qx_6.fld_0) {
    result_2.fld_0 = X60Qx_6.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_10 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_6);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_5);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_4);
    exc_0_sysvq0asl = X60QexitExc_10;
    return result_2;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_3 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(p_0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_7 = minusQ_4_opeox9hqg(IL64(1), X60Qxc_3);
  if  (X60Qx_7.fld_0) {
    result_2.fld_0 = X60Qx_7.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_11 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_7);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_6);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_5);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_4);
    exc_0_sysvq0asl = X60QexitExc_11;
    return result_2;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_8 = log_0_funtz6gny(X60Qx_7.fld_1);
  if  (X60Qx_8.fld_0) {
    result_2.fld_0 = X60Qx_8.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_12 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_8);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_7);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_6);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_5);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_4);
    exc_0_sysvq0asl = X60QexitExc_12;
    return result_2;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_6 = X60Qx_6.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60Qx_6.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_7 = X60Qx_8.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60Qx_8.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_9 = starQ_0_opeox9hqg(X60Qtmp_6, X60Qtmp_7);
  if  (X60Qx_9.fld_0) {
    result_2.fld_0 = X60Qx_9.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_13 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_9);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_8);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_7);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_6);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_5);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_4);
    exc_0_sysvq0asl = X60QexitExc_13;
    return result_2;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_8 = X60Qx_5.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60Qx_5.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_9 = X60Qx_9.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60Qx_9.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_10 = plusQ_0_opeox9hqg(X60Qtmp_8, X60Qtmp_9);
  if  (X60Qx_10.fld_0) {
    result_2.fld_0 = X60Qx_10.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_14 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_9);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_8);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_7);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_6);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_5);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_4);
    exc_0_sysvq0asl = X60QexitExc_14;
    return result_2;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_11 = mean_0_funtz6gny(X60Qx_10.fld_1, NIM_FALSE);
  if  (X60Qx_11.fld_0) {
    result_2.fld_0 = X60Qx_11.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_15 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_11);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_9);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_8);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_7);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_6);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_5);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_4);
    exc_0_sysvq0asl = X60QexitExc_15;
    return result_2;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = minusQ_7_opeox9hqg(X60Qx_11.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_2.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_16 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_11);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_10);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_9);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_8);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_7);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_6);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_5);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_4);
    exc_0_sysvq0asl = X60QexitExc_16;
    return result_2;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_10 = (&result_2.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_10));
  (*X60Qlhs_10) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_17 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_11);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_10);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_9);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_8);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_7);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_6);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_5);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_4);
  exc_0_sysvq0asl = X60QexitExc_17;
  return result_2;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm logisticGradient_0_for7lxic31(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X_1, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* y_1, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* w_1){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_3;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&result_3));
  result_3.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_12 = XE2QX88QX99Q_0_opeox9hqg(X_1, w_1);
  if  (X60Qx_12.fld_0) {
    result_3.fld_0 = X60Qx_12.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_18 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_12);
    exc_0_sysvq0asl = X60QexitExc_18;
    return result_3;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_13 = minusQ_7_opeox9hqg(X60Qx_12.fld_1);
  if  (X60Qx_13.fld_0) {
    result_3.fld_0 = X60Qx_13.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_19 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_13);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_12);
    exc_0_sysvq0asl = X60QexitExc_19;
    return result_3;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_14 = exp_0_funtz6gny(X60Qx_13.fld_1);
  if  (X60Qx_14.fld_0) {
    result_3.fld_0 = X60Qx_14.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_20 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_14);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_13);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_12);
    exc_0_sysvq0asl = X60QexitExc_20;
    return result_3;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_11 = X60Qx_14.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60Qx_14.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_15 = plusQ_4_opeox9hqg(IL64(1), X60Qtmp_11);
  if  (X60Qx_15.fld_0) {
    result_3.fld_0 = X60Qx_15.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_21 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_15);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_14);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_13);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_12);
    exc_0_sysvq0asl = X60QexitExc_21;
    return result_3;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_12 = X60Qx_15.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60Qx_15.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm p_3 = slashQ_4_opeox9hqg(IL64(1), X60Qtmp_12);
  if  (p_3.fld_0) {
    result_3.fld_0 = p_3.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_22 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(p_3);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_15);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_14);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_13);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_12);
    exc_0_sysvq0asl = X60QexitExc_22;
    return result_3;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_16 = T_5_funtz6gny(X_1);
  if  (X60Qx_16.fld_0) {
    result_3.fld_0 = X60Qx_16.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_23 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_16);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(p_3);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_15);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_14);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_13);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_12);
    exc_0_sysvq0asl = X60QexitExc_23;
    return result_3;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_13 = p_3.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&p_3.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_4 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(y_1);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_17 = minusQ_0_opeox9hqg(X60Qtmp_13, X60Qxc_4);
  if  (X60Qx_17.fld_0) {
    result_3.fld_0 = X60Qx_17.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_24 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_17);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_16);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(p_3);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_15);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_14);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_13);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_12);
    exc_0_sysvq0asl = X60QexitExc_24;
    return result_3;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_18 = XE2QX88QX99Q_0_opeox9hqg(X60Qx_16.fld_1, X60Qx_17.fld_1);
  if  (X60Qx_18.fld_0) {
    result_3.fld_0 = X60Qx_18.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_25 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_18);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_17);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_16);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(p_3);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_15);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_14);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_13);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_12);
    exc_0_sysvq0asl = X60QexitExc_25;
    return result_3;}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_19 = shape_0_bachjlq201(y_1);
  NI64* X60Qx_20 = getQ_8_Ii9b88k_ans73xenm((&X60Qx_19), IL64(0));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_14 = X60Qx_18.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60Qx_18.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = slashQ_2_opeox9hqg(X60Qtmp_14, (*X60Qx_20));
  if  (X60QcanRaise_0.fld_0) {
    result_3.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_26 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_19);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_18);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_17);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_16);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(p_3);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_15);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_14);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_13);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_12);
    exc_0_sysvq0asl = X60QexitExc_26;
    return result_3;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_15 = (&result_3.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_15));
  (*X60Qlhs_15) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_27 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_19);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_18);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_17);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_16);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(p_3);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_15);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_14);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_13);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_12);
  exc_0_sysvq0asl = X60QexitExc_27;
  return result_3;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm gradientStep_0_for7lxic31(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* w_2, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* grad_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* rate_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_4;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&result_4));
  result_4.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = copy_0_bachjlq201(w_2);
  if  (X60QcanRaise_0.fld_0) {
    result_4.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_28 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
    exc_0_sysvq0asl = X60QexitExc_28;
    return result_4;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_16 = (&result_4.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_16));
  (*X60Qlhs_16) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_5 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(rate_0);
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_6 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(grad_0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_21 = starQ_0_opeox9hqg(X60Qxc_5, X60Qxc_6);
  if  (X60Qx_21.fld_0) {
    result_4.fld_0 = X60Qx_21.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_29 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_21);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
    exc_0_sysvq0asl = X60QexitExc_29;
    return result_4;}
  ;
  ErrorCode_0_sysvq0asl X60QcanRaise_1 = inPlace_0_opeox9hqg(IL64(1), result_4.fld_1, X60Qx_21.fld_1);
  if  (X60QcanRaise_1) {
    result_4.fld_0 = X60QcanRaise_1;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_30 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_21);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
    exc_0_sysvq0asl = X60QexitExc_30;
    return result_4;}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_31 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_21);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
  exc_0_sysvq0asl = X60QexitExc_31;
  return result_4;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm leastSquaresStep_0_for7lxic31(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X_2, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* y_2, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* w_3, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* rate_1){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_5;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&result_5));
  result_5.fld_0 = IL64(0);
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_7 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(rate_1);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_22 = starQ_2_opeox9hqg(X60Qxc_7, IL64(2));
  if  (X60Qx_22.fld_0) {
    result_5.fld_0 = X60Qx_22.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_32 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_22);
    exc_0_sysvq0asl = X60QexitExc_32;
    return result_5;}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_23 = shape_0_bachjlq201(y_2);
  NI64* X60Qx_24 = getQ_8_Ii9b88k_ans73xenm((&X60Qx_23), IL64(0));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_17 = X60Qx_22.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60Qx_22.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_25 = slashQ_2_opeox9hqg(X60Qtmp_17, (*X60Qx_24));
  if  (X60Qx_25.fld_0) {
    result_5.fld_0 = X60Qx_25.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_33 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_25);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_23);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_22);
    exc_0_sysvq0asl = X60QexitExc_33;
    return result_5;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_26 = T_5_funtz6gny(X_2);
  if  (X60Qx_26.fld_0) {
    result_5.fld_0 = X60Qx_26.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_34 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_26);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_25);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_23);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_22);
    exc_0_sysvq0asl = X60QexitExc_34;
    return result_5;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_18 = X60Qx_25.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60Qx_25.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_19 = X60Qx_26.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60Qx_26.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_27 = starQ_0_opeox9hqg(X60Qtmp_18, X60Qtmp_19);
  if  (X60Qx_27.fld_0) {
    result_5.fld_0 = X60Qx_27.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_35 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_27);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_26);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_25);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_23);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_22);
    exc_0_sysvq0asl = X60QexitExc_35;
    return result_5;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_28 = XE2QX88QX99Q_0_opeox9hqg(X_2, w_3);
  if  (X60Qx_28.fld_0) {
    result_5.fld_0 = X60Qx_28.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_36 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_28);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_27);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_26);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_25);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_23);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_22);
    exc_0_sysvq0asl = X60QexitExc_36;
    return result_5;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_20 = X60Qx_28.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60Qx_28.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_8 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(y_2);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_29 = minusQ_0_opeox9hqg(X60Qtmp_20, X60Qxc_8);
  if  (X60Qx_29.fld_0) {
    result_5.fld_0 = X60Qx_29.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_37 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_29);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_28);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_27);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_26);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_25);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_23);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_22);
    exc_0_sysvq0asl = X60QexitExc_37;
    return result_5;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_30 = XE2QX88QX99Q_0_opeox9hqg(X60Qx_27.fld_1, X60Qx_29.fld_1);
  if  (X60Qx_30.fld_0) {
    result_5.fld_0 = X60Qx_30.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_38 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_29);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_28);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_27);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_26);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_25);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_23);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_22);
    exc_0_sysvq0asl = X60QexitExc_38;
    return result_5;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_21 = X60Qx_30.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60Qx_30.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_9 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(w_3);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = minusQ_0_opeox9hqg(X60Qxc_9, X60Qtmp_21);
  if  (X60QcanRaise_0.fld_0) {
    result_5.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_39 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_29);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_28);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_27);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_26);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_25);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_23);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_22);
    exc_0_sysvq0asl = X60QexitExc_39;
    return result_5;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_22 = (&result_5.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_22));
  (*X60Qlhs_22) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_40 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_30);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_29);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_28);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_27);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_26);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_25);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_23);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_22);
  exc_0_sysvq0asl = X60QexitExc_40;
  return result_5;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm meanSquaredError_0_for7lxic31(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* y_3, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* pred_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_6;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&result_6));
  result_6.fld_0 = IL64(0);
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_10 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(y_3);
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_11 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(pred_0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_31 = minusQ_0_opeox9hqg(X60Qxc_10, X60Qxc_11);
  if  (X60Qx_31.fld_0) {
    result_6.fld_0 = X60Qx_31.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_41 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_31);
    exc_0_sysvq0asl = X60QexitExc_41;
    return result_6;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_32 = roofQ_2_opeox9hqg(X60Qx_31.fld_1, IL64(2));
  if  (X60Qx_32.fld_0) {
    result_6.fld_0 = X60Qx_32.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_42 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_31);
    exc_0_sysvq0asl = X60QexitExc_42;
    return result_6;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = mean_0_funtz6gny(X60Qx_32.fld_1, NIM_FALSE);
  if  (X60QcanRaise_0.fld_0) {
    result_6.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_43 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_32);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_31);
    exc_0_sysvq0asl = X60QexitExc_43;
    return result_6;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_23 = (&result_6.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_23));
  (*X60Qlhs_23) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_44 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_32);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_31);
  exc_0_sysvq0asl = X60QexitExc_44;
  return result_6;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm softmax_0_for7lxic31(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* Z_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_7;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&result_7));
  result_7.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_33 = max_1_funtz6gny(Z_0, IL64(1), NIM_TRUE);
  if  (X60Qx_33.fld_0) {
    result_7.fld_0 = X60Qx_33.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_45 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_33);
    exc_0_sysvq0asl = X60QexitExc_45;
    return result_7;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_24 = X60Qx_33.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60Qx_33.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_12 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(Z_0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_34 = minusQ_0_opeox9hqg(X60Qxc_12, X60Qtmp_24);
  if  (X60Qx_34.fld_0) {
    result_7.fld_0 = X60Qx_34.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_46 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_34);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_33);
    exc_0_sysvq0asl = X60QexitExc_46;
    return result_7;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm e_0 = exp_0_funtz6gny(X60Qx_34.fld_1);
  if  (e_0.fld_0) {
    result_7.fld_0 = e_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_47 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(e_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_34);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_33);
    exc_0_sysvq0asl = X60QexitExc_47;
    return result_7;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_35 = sum_1_funtz6gny(e_0.fld_1, IL64(1), NIM_TRUE);
  if  (X60Qx_35.fld_0) {
    result_7.fld_0 = X60Qx_35.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_48 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_35);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(e_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_34);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_33);
    exc_0_sysvq0asl = X60QexitExc_48;
    return result_7;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_25 = e_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&e_0.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_26 = X60Qx_35.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60Qx_35.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = slashQ_0_opeox9hqg(X60Qtmp_25, X60Qtmp_26);
  if  (X60QcanRaise_0.fld_0) {
    result_7.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_49 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_35);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(e_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_34);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_33);
    exc_0_sysvq0asl = X60QexitExc_49;
    return result_7;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_27 = (&result_7.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_27));
  (*X60Qlhs_27) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_50 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_35);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(e_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_34);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_33);
  exc_0_sysvq0asl = X60QexitExc_50;
  return result_7;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm logsumexp_0_for7lxic31(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_8;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&result_8));
  result_8.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm m_0 = max_0_funtz6gny(a_0, NIM_FALSE);
  if  (m_0.fld_0) {
    result_8.fld_0 = m_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_51 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(m_0);
    exc_0_sysvq0asl = X60QexitExc_51;
    return result_8;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_13 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(a_0);
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_14 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(m_0.fld_1);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_36 = minusQ_0_opeox9hqg(X60Qxc_13, X60Qxc_14);
  if  (X60Qx_36.fld_0) {
    result_8.fld_0 = X60Qx_36.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_52 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_36);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(m_0);
    exc_0_sysvq0asl = X60QexitExc_52;
    return result_8;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_37 = exp_0_funtz6gny(X60Qx_36.fld_1);
  if  (X60Qx_37.fld_0) {
    result_8.fld_0 = X60Qx_37.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_53 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_36);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(m_0);
    exc_0_sysvq0asl = X60QexitExc_53;
    return result_8;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_38 = sum_0_funtz6gny(X60Qx_37.fld_1, NIM_FALSE);
  if  (X60Qx_38.fld_0) {
    result_8.fld_0 = X60Qx_38.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_54 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_36);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(m_0);
    exc_0_sysvq0asl = X60QexitExc_54;
    return result_8;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_39 = log_0_funtz6gny(X60Qx_38.fld_1);
  if  (X60Qx_39.fld_0) {
    result_8.fld_0 = X60Qx_39.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_55 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_39);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_36);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(m_0);
    exc_0_sysvq0asl = X60QexitExc_55;
    return result_8;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_28 = m_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&m_0.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_29 = X60Qx_39.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60Qx_39.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = plusQ_0_opeox9hqg(X60Qtmp_28, X60Qtmp_29);
  if  (X60QcanRaise_0.fld_0) {
    result_8.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_56 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_39);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_38);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_37);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_36);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(m_0);
    exc_0_sysvq0asl = X60QexitExc_56;
    return result_8;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_30 = (&result_8.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_30));
  (*X60Qlhs_30) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_57 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_39);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_38);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_37);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_36);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(m_0);
  exc_0_sysvq0asl = X60QexitExc_57;
  return result_8;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm standardize_0_for7lxic31(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X_3){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_9;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&result_9));
  result_9.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_40 = mean_1_funtz6gny(X_3, IL64(0), NIM_FALSE);
  if  (X60Qx_40.fld_0) {
    result_9.fld_0 = X60Qx_40.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_58 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_40);
    exc_0_sysvq0asl = X60QexitExc_58;
    return result_9;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_31 = X60Qx_40.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60Qx_40.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_15 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X_3);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_41 = minusQ_0_opeox9hqg(X60Qxc_15, X60Qtmp_31);
  if  (X60Qx_41.fld_0) {
    result_9.fld_0 = X60Qx_41.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_59 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_41);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_40);
    exc_0_sysvq0asl = X60QexitExc_59;
    return result_9;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_42 = std_1_funtz6gny(X_3, IL64(0), 0.0, NIM_FALSE);
  if  (X60Qx_42.fld_0) {
    result_9.fld_0 = X60Qx_42.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_60 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_42);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_41);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_40);
    exc_0_sysvq0asl = X60QexitExc_60;
    return result_9;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_32 = X60Qx_41.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60Qx_41.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_33 = X60Qx_42.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60Qx_42.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = slashQ_0_opeox9hqg(X60Qtmp_32, X60Qtmp_33);
  if  (X60QcanRaise_0.fld_0) {
    result_9.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_61 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_42);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_41);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_40);
    exc_0_sysvq0asl = X60QexitExc_61;
    return result_9;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_34 = (&result_9.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_34));
  (*X60Qlhs_34) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_62 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_42);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_41);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_40);
  exc_0_sysvq0asl = X60QexitExc_62;
  return result_9;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm minMax_0_for7lxic31(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X_4){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_10;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&result_10));
  result_10.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm low_0 = min_1_funtz6gny(X_4, IL64(0), NIM_FALSE);
  if  (low_0.fld_0) {
    result_10.fld_0 = low_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_63 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(low_0);
    exc_0_sysvq0asl = X60QexitExc_63;
    return result_10;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_16 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X_4);
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_17 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(low_0.fld_1);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_43 = minusQ_0_opeox9hqg(X60Qxc_16, X60Qxc_17);
  if  (X60Qx_43.fld_0) {
    result_10.fld_0 = X60Qx_43.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_64 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_43);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(low_0);
    exc_0_sysvq0asl = X60QexitExc_64;
    return result_10;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_44 = max_1_funtz6gny(X_4, IL64(0), NIM_FALSE);
  if  (X60Qx_44.fld_0) {
    result_10.fld_0 = X60Qx_44.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_65 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_44);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_43);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(low_0);
    exc_0_sysvq0asl = X60QexitExc_65;
    return result_10;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_35 = X60Qx_44.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60Qx_44.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_36 = low_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&low_0.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_45 = minusQ_0_opeox9hqg(X60Qtmp_35, X60Qtmp_36);
  if  (X60Qx_45.fld_0) {
    result_10.fld_0 = X60Qx_45.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_66 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_45);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_44);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_43);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(low_0);
    exc_0_sysvq0asl = X60QexitExc_66;
    return result_10;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_37 = X60Qx_43.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60Qx_43.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_38 = X60Qx_45.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60Qx_45.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = slashQ_0_opeox9hqg(X60Qtmp_37, X60Qtmp_38);
  if  (X60QcanRaise_0.fld_0) {
    result_10.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_67 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_45);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_44);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_43);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(low_0);
    exc_0_sysvq0asl = X60QexitExc_67;
    return result_10;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_39 = (&result_10.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_39));
  (*X60Qlhs_39) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_68 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_45);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_44);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_43);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(low_0);
  exc_0_sysvq0asl = X60QexitExc_68;
  return result_10;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm normalizeRows_0_for7lxic31(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X_5){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_11;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&result_11));
  result_11.fld_0 = IL64(0);
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_18 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X_5);
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_19 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X_5);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_46 = starQ_0_opeox9hqg(X60Qxc_18, X60Qxc_19);
  if  (X60Qx_46.fld_0) {
    result_11.fld_0 = X60Qx_46.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_69 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_46);
    exc_0_sysvq0asl = X60QexitExc_69;
    return result_11;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_47 = sum_1_funtz6gny(X60Qx_46.fld_1, IL64(1), NIM_FALSE);
  if  (X60Qx_47.fld_0) {
    result_11.fld_0 = X60Qx_47.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_70 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_47);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_46);
    exc_0_sysvq0asl = X60QexitExc_70;
    return result_11;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm norms_0 = sqrt_0_funtz6gny(X60Qx_47.fld_1);
  if  (norms_0.fld_0) {
    result_11.fld_0 = norms_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_71 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(norms_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_47);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_46);
    exc_0_sysvq0asl = X60QexitExc_71;
    return result_11;}
  ;
  Index_0_braz3ue8c X60Qx_48 = specialIndex_0_braz3ue8c(IL64(2));
  Index_0_braz3ue8c X60Qx_49 = specialIndex_0_braz3ue8c(IL64(3));
  Index_0_braz3ue8c X60Qx_50 = toIndex_6_braz3ue8c((&X60Qx_49));
  X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm X60QconstRefTemp_0 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm){
    .a = {
      X60Qx_48, X60Qx_50}}
  ;
  openArray_0_Iud7g38_ans73xenm X60Qx_51 = toOpenArray_0_Ipcspu61_ans73xenm((&X60QconstRefTemp_0));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_52 = index_0_braz3ue8c(norms_0.fld_1, X60Qx_51);
  if  (X60Qx_52.fld_0) {
    result_11.fld_0 = X60Qx_52.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_72 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_52);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_50));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_49));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_48));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(norms_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_47);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_46);
    exc_0_sysvq0asl = X60QexitExc_72;
    return result_11;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_40 = X60Qx_52.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60Qx_52.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_20 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X_5);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = slashQ_0_opeox9hqg(X60Qxc_20, X60Qtmp_40);
  if  (X60QcanRaise_0.fld_0) {
    result_11.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_73 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_52);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_50));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_49));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_48));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(norms_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_47);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_46);
    exc_0_sysvq0asl = X60QexitExc_73;
    return result_11;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_41 = (&result_11.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_41));
  (*X60Qlhs_41) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_74 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_52);
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_50));
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_49));
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_48));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(norms_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_47);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_46);
  exc_0_sysvq0asl = X60QexitExc_74;
  return result_11;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm distancesExpanded_0_for7lxic31(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X_6, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* Y_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_13;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&result_13));
  result_13.fld_0 = IL64(0);
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_21 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X_6);
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_22 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X_6);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_53 = starQ_0_opeox9hqg(X60Qxc_21, X60Qxc_22);
  if  (X60Qx_53.fld_0) {
    result_13.fld_0 = X60Qx_53.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_75 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_53);
    exc_0_sysvq0asl = X60QexitExc_75;
    return result_13;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_54 = sum_1_funtz6gny(X60Qx_53.fld_1, IL64(1), NIM_FALSE);
  if  (X60Qx_54.fld_0) {
    result_13.fld_0 = X60Qx_54.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_76 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_54);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_53);
    exc_0_sysvq0asl = X60QexitExc_76;
    return result_13;}
  ;
  Index_0_braz3ue8c X60Qx_55 = specialIndex_0_braz3ue8c(IL64(2));
  Index_0_braz3ue8c X60Qx_56 = specialIndex_0_braz3ue8c(IL64(3));
  Index_0_braz3ue8c X60Qx_57 = toIndex_6_braz3ue8c((&X60Qx_56));
  X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm X60QconstRefTemp_0 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm){
    .a = {
      X60Qx_55, X60Qx_57}}
  ;
  openArray_0_Iud7g38_ans73xenm X60Qx_58 = toOpenArray_0_Ipcspu61_ans73xenm((&X60QconstRefTemp_0));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm XX_0 = index_0_braz3ue8c(X60Qx_54.fld_1, X60Qx_58);
  if  (XX_0.fld_0) {
    result_13.fld_0 = XX_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_77 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(XX_0);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_57));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_56));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_55));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_54);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_53);
    exc_0_sysvq0asl = X60QexitExc_77;
    return result_13;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_23 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(Y_0);
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_24 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(Y_0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_59 = starQ_0_opeox9hqg(X60Qxc_23, X60Qxc_24);
  if  (X60Qx_59.fld_0) {
    result_13.fld_0 = X60Qx_59.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_78 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_59);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(XX_0);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_57));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_56));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_55));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_54);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_53);
    exc_0_sysvq0asl = X60QexitExc_78;
    return result_13;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_60 = sum_1_funtz6gny(X60Qx_59.fld_1, IL64(1), NIM_FALSE);
  if  (X60Qx_60.fld_0) {
    result_13.fld_0 = X60Qx_60.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_79 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_60);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_59);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(XX_0);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_57));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_56));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_55));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_54);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_53);
    exc_0_sysvq0asl = X60QexitExc_79;
    return result_13;}
  ;
  Index_0_braz3ue8c X60Qx_61 = specialIndex_0_braz3ue8c(IL64(3));
  Index_0_braz3ue8c X60Qx_62 = toIndex_6_braz3ue8c((&X60Qx_61));
  Index_0_braz3ue8c X60Qx_63 = specialIndex_0_braz3ue8c(IL64(2));
  X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm X60QconstRefTemp_1 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm){
    .a = {
      X60Qx_62, X60Qx_63}}
  ;
  openArray_0_Iud7g38_ans73xenm X60Qx_64 = toOpenArray_0_Ipcspu61_ans73xenm((&X60QconstRefTemp_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm YY_0 = index_0_braz3ue8c(X60Qx_60.fld_1, X60Qx_64);
  if  (YY_0.fld_0) {
    result_13.fld_0 = YY_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_80 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(YY_0);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_63));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_62));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_61));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_60);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_59);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(XX_0);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_57));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_56));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_55));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_54);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_53);
    exc_0_sysvq0asl = X60QexitExc_80;
    return result_13;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_25 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X_6);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_65 = starQ_4_opeox9hqg(IL64(2), X60Qxc_25);
  if  (X60Qx_65.fld_0) {
    result_13.fld_0 = X60Qx_65.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_81 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_65);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(YY_0);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_63));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_62));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_61));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_60);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_59);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(XX_0);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_57));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_56));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_55));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_54);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_53);
    exc_0_sysvq0asl = X60QexitExc_81;
    return result_13;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_66 = T_5_funtz6gny(Y_0);
  if  (X60Qx_66.fld_0) {
    result_13.fld_0 = X60Qx_66.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_82 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_66);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_65);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(YY_0);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_63));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_62));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_61));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_60);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_59);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(XX_0);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_57));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_56));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_55));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_54);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_53);
    exc_0_sysvq0asl = X60QexitExc_82;
    return result_13;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_67 = XE2QX88QX99Q_0_opeox9hqg(X60Qx_65.fld_1, X60Qx_66.fld_1);
  if  (X60Qx_67.fld_0) {
    result_13.fld_0 = X60Qx_67.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_83 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_67);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_66);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_65);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(YY_0);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_63));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_62));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_61));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_60);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_59);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(XX_0);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_57));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_56));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_55));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_54);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_53);
    exc_0_sysvq0asl = X60QexitExc_83;
    return result_13;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_42 = XX_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&XX_0.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_43 = X60Qx_67.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60Qx_67.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_68 = minusQ_0_opeox9hqg(X60Qtmp_42, X60Qtmp_43);
  if  (X60Qx_68.fld_0) {
    result_13.fld_0 = X60Qx_68.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_84 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_68);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_67);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_66);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_65);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(YY_0);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_63));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_62));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_61));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_60);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_59);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(XX_0);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_57));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_56));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_55));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_54);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_53);
    exc_0_sysvq0asl = X60QexitExc_84;
    return result_13;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_44 = X60Qx_68.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60Qx_68.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_45 = YY_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&YY_0.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = plusQ_0_opeox9hqg(X60Qtmp_44, X60Qtmp_45);
  if  (X60QcanRaise_0.fld_0) {
    result_13.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_85 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_68);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_67);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_66);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_65);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(YY_0);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_63));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_62));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_61));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_60);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_59);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(XX_0);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_57));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_56));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_55));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_54);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_53);
    exc_0_sysvq0asl = X60QexitExc_85;
    return result_13;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_46 = (&result_13.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_46));
  (*X60Qlhs_46) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_86 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_68);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_67);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_66);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_65);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(YY_0);
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_63));
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_62));
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_61));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_60);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_59);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(XX_0);
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_57));
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_56));
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_55));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_54);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_53);
  exc_0_sysvq0asl = X60QexitExc_86;
  return result_13;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm distancesBroadcast_0_for7lxic31(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X_7, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* Y_1){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_14;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&result_14));
  result_14.fld_0 = IL64(0);
  Index_0_braz3ue8c X60Qx_69 = specialIndex_0_braz3ue8c(IL64(2));
  Index_0_braz3ue8c X60Qx_70 = specialIndex_0_braz3ue8c(IL64(3));
  Index_0_braz3ue8c X60Qx_71 = toIndex_6_braz3ue8c((&X60Qx_70));
  Index_0_braz3ue8c X60Qx_72 = specialIndex_0_braz3ue8c(IL64(2));
  X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS3_ask5c81m5 X60QconstRefTemp_0 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS3_ask5c81m5){
    .a = {
      X60Qx_69, X60Qx_71, X60Qx_72}}
  ;
  openArray_0_Iud7g38_ans73xenm X60Qx_73 = toOpenArray_0_Ibw81pp_ask5c81m5((&X60QconstRefTemp_0));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_74 = index_0_braz3ue8c(X_7, X60Qx_73);
  if  (X60Qx_74.fld_0) {
    result_14.fld_0 = X60Qx_74.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_87 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_74);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_72));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_71));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_70));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_69));
    exc_0_sysvq0asl = X60QexitExc_87;
    return result_14;}
  ;
  Index_0_braz3ue8c X60Qx_75 = specialIndex_0_braz3ue8c(IL64(3));
  Index_0_braz3ue8c X60Qx_76 = toIndex_6_braz3ue8c((&X60Qx_75));
  Index_0_braz3ue8c X60Qx_77 = specialIndex_0_braz3ue8c(IL64(2));
  Index_0_braz3ue8c X60Qx_78 = specialIndex_0_braz3ue8c(IL64(2));
  X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS3_ask5c81m5 X60QconstRefTemp_1 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS3_ask5c81m5){
    .a = {
      X60Qx_76, X60Qx_77, X60Qx_78}}
  ;
  openArray_0_Iud7g38_ans73xenm X60Qx_79 = toOpenArray_0_Ibw81pp_ask5c81m5((&X60QconstRefTemp_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_80 = index_0_braz3ue8c(Y_1, X60Qx_79);
  if  (X60Qx_80.fld_0) {
    result_14.fld_0 = X60Qx_80.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_88 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_80);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_78));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_77));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_76));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_75));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_74);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_72));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_71));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_70));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_69));
    exc_0_sysvq0asl = X60QexitExc_88;
    return result_14;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_47 = X60Qx_74.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60Qx_74.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_48 = X60Qx_80.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60Qx_80.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_81 = minusQ_0_opeox9hqg(X60Qtmp_47, X60Qtmp_48);
  if  (X60Qx_81.fld_0) {
    result_14.fld_0 = X60Qx_81.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_89 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_81);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_80);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_78));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_77));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_76));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_75));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_74);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_72));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_71));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_70));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_69));
    exc_0_sysvq0asl = X60QexitExc_89;
    return result_14;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_82 = roofQ_2_opeox9hqg(X60Qx_81.fld_1, IL64(2));
  if  (X60Qx_82.fld_0) {
    result_14.fld_0 = X60Qx_82.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_90 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_82);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_81);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_80);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_78));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_77));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_76));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_75));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_74);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_72));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_71));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_70));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_69));
    exc_0_sysvq0asl = X60QexitExc_90;
    return result_14;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_83 = sum_1_funtz6gny(X60Qx_82.fld_1, IL64(-1), NIM_FALSE);
  if  (X60Qx_83.fld_0) {
    result_14.fld_0 = X60Qx_83.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_91 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_83);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_82);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_81);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_80);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_78));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_77));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_76));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_75));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_74);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_72));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_71));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_70));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_69));
    exc_0_sysvq0asl = X60QexitExc_91;
    return result_14;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = sqrt_0_funtz6gny(X60Qx_83.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_14.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_92 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_83);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_82);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_81);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_80);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_78));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_77));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_76));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_75));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_74);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_72));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_71));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_70));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_69));
    exc_0_sysvq0asl = X60QexitExc_92;
    return result_14;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_49 = (&result_14.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_49));
  (*X60Qlhs_49) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_93 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_83);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_82);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_81);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_80);
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_78));
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_77));
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_76));
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_75));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_74);
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_72));
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_71));
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_70));
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_69));
  exc_0_sysvq0asl = X60QexitExc_93;
  return result_14;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm rbfKernel_0_for7lxic31(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* D_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* gamma_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_16;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&result_16));
  result_16.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_84 = minusQ_7_opeox9hqg(gamma_0);
  if  (X60Qx_84.fld_0) {
    result_16.fld_0 = X60Qx_84.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_94 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_84);
    exc_0_sysvq0asl = X60QexitExc_94;
    return result_16;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_50 = X60Qx_84.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60Qx_84.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_26 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(D_0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_85 = starQ_0_opeox9hqg(X60Qtmp_50, X60Qxc_26);
  if  (X60Qx_85.fld_0) {
    result_16.fld_0 = X60Qx_85.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_95 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_85);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_84);
    exc_0_sysvq0asl = X60QexitExc_95;
    return result_16;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = exp_0_funtz6gny(X60Qx_85.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_16.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_96 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_85);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_84);
    exc_0_sysvq0asl = X60QexitExc_96;
    return result_16;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_51 = (&result_16.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_51));
  (*X60Qlhs_51) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_97 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_85);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_84);
  exc_0_sysvq0asl = X60QexitExc_97;
  return result_16;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm cosineSimilarity_0_for7lxic31(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X_8, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* Y_2){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_17;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&result_17));
  result_17.fld_0 = IL64(0);
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_27 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X_8);
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_28 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X_8);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_86 = starQ_0_opeox9hqg(X60Qxc_27, X60Qxc_28);
  if  (X60Qx_86.fld_0) {
    result_17.fld_0 = X60Qx_86.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_98 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_86);
    exc_0_sysvq0asl = X60QexitExc_98;
    return result_17;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_87 = sum_1_funtz6gny(X60Qx_86.fld_1, IL64(1), NIM_FALSE);
  if  (X60Qx_87.fld_0) {
    result_17.fld_0 = X60Qx_87.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_99 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_87);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_86);
    exc_0_sysvq0asl = X60QexitExc_99;
    return result_17;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm nx_0 = sqrt_0_funtz6gny(X60Qx_87.fld_1);
  if  (nx_0.fld_0) {
    result_17.fld_0 = nx_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_100 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(nx_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_87);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_86);
    exc_0_sysvq0asl = X60QexitExc_100;
    return result_17;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_29 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(Y_2);
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_30 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(Y_2);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_88 = starQ_0_opeox9hqg(X60Qxc_29, X60Qxc_30);
  if  (X60Qx_88.fld_0) {
    result_17.fld_0 = X60Qx_88.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_101 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_88);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(nx_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_87);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_86);
    exc_0_sysvq0asl = X60QexitExc_101;
    return result_17;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_89 = sum_1_funtz6gny(X60Qx_88.fld_1, IL64(1), NIM_FALSE);
  if  (X60Qx_89.fld_0) {
    result_17.fld_0 = X60Qx_89.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_102 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_89);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_88);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(nx_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_87);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_86);
    exc_0_sysvq0asl = X60QexitExc_102;
    return result_17;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm ny_0 = sqrt_0_funtz6gny(X60Qx_89.fld_1);
  if  (ny_0.fld_0) {
    result_17.fld_0 = ny_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_103 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(ny_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_89);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_88);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(nx_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_87);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_86);
    exc_0_sysvq0asl = X60QexitExc_103;
    return result_17;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_90 = T_5_funtz6gny(Y_2);
  if  (X60Qx_90.fld_0) {
    result_17.fld_0 = X60Qx_90.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_104 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_90);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(ny_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_89);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_88);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(nx_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_87);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_86);
    exc_0_sysvq0asl = X60QexitExc_104;
    return result_17;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_91 = XE2QX88QX99Q_0_opeox9hqg(X_8, X60Qx_90.fld_1);
  if  (X60Qx_91.fld_0) {
    result_17.fld_0 = X60Qx_91.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_105 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_91);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_90);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(ny_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_89);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_88);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(nx_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_87);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_86);
    exc_0_sysvq0asl = X60QexitExc_105;
    return result_17;}
  ;
  Index_0_braz3ue8c X60Qx_92 = specialIndex_0_braz3ue8c(IL64(2));
  Index_0_braz3ue8c X60Qx_93 = specialIndex_0_braz3ue8c(IL64(3));
  Index_0_braz3ue8c X60Qx_94 = toIndex_6_braz3ue8c((&X60Qx_93));
  X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm X60QconstRefTemp_0 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm){
    .a = {
      X60Qx_92, X60Qx_94}}
  ;
  openArray_0_Iud7g38_ans73xenm X60Qx_95 = toOpenArray_0_Ipcspu61_ans73xenm((&X60QconstRefTemp_0));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_96 = index_0_braz3ue8c(nx_0.fld_1, X60Qx_95);
  if  (X60Qx_96.fld_0) {
    result_17.fld_0 = X60Qx_96.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_106 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_96);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_94));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_93));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_92));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_91);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_90);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(ny_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_89);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_88);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(nx_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_87);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_86);
    exc_0_sysvq0asl = X60QexitExc_106;
    return result_17;}
  ;
  Index_0_braz3ue8c X60Qx_97 = specialIndex_0_braz3ue8c(IL64(3));
  Index_0_braz3ue8c X60Qx_98 = toIndex_6_braz3ue8c((&X60Qx_97));
  Index_0_braz3ue8c X60Qx_99 = specialIndex_0_braz3ue8c(IL64(2));
  X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm X60QconstRefTemp_1 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm){
    .a = {
      X60Qx_98, X60Qx_99}}
  ;
  openArray_0_Iud7g38_ans73xenm X60Qx_100 = toOpenArray_0_Ipcspu61_ans73xenm((&X60QconstRefTemp_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_101 = index_0_braz3ue8c(ny_0.fld_1, X60Qx_100);
  if  (X60Qx_101.fld_0) {
    result_17.fld_0 = X60Qx_101.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_107 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_101);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_99));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_98));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_97));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_96);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_94));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_93));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_92));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_91);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_90);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(ny_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_89);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_88);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(nx_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_87);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_86);
    exc_0_sysvq0asl = X60QexitExc_107;
    return result_17;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_52 = X60Qx_96.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60Qx_96.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_53 = X60Qx_101.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60Qx_101.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_102 = starQ_0_opeox9hqg(X60Qtmp_52, X60Qtmp_53);
  if  (X60Qx_102.fld_0) {
    result_17.fld_0 = X60Qx_102.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_108 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_102);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_101);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_99));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_98));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_97));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_96);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_94));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_93));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_92));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_91);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_90);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(ny_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_89);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_88);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(nx_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_87);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_86);
    exc_0_sysvq0asl = X60QexitExc_108;
    return result_17;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_54 = X60Qx_91.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60Qx_91.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_55 = X60Qx_102.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60Qx_102.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = slashQ_0_opeox9hqg(X60Qtmp_54, X60Qtmp_55);
  if  (X60QcanRaise_0.fld_0) {
    result_17.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_109 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_102);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_101);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_99));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_98));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_97));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_96);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_94));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_93));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_92));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_91);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_90);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(ny_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_89);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_88);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(nx_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_87);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_86);
    exc_0_sysvq0asl = X60QexitExc_109;
    return result_17;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_56 = (&result_17.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_56));
  (*X60Qlhs_56) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_110 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_102);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_101);
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_99));
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_98));
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_97));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_96);
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_94));
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_93));
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_92));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_91);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_90);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(ny_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_89);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_88);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(nx_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_87);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_86);
  exc_0_sysvq0asl = X60QexitExc_110;
  return result_17;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm covariance_0_for7lxic31(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X_9){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_18;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&result_18));
  result_18.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_103 = mean_1_funtz6gny(X_9, IL64(0), NIM_FALSE);
  if  (X60Qx_103.fld_0) {
    result_18.fld_0 = X60Qx_103.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_111 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_103);
    exc_0_sysvq0asl = X60QexitExc_111;
    return result_18;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_57 = X60Qx_103.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60Qx_103.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_31 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X_9);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm Xc_0 = minusQ_0_opeox9hqg(X60Qxc_31, X60Qtmp_57);
  if  (Xc_0.fld_0) {
    result_18.fld_0 = Xc_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_112 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(Xc_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_103);
    exc_0_sysvq0asl = X60QexitExc_112;
    return result_18;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_104 = T_5_funtz6gny(Xc_0.fld_1);
  if  (X60Qx_104.fld_0) {
    result_18.fld_0 = X60Qx_104.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_113 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_104);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(Xc_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_103);
    exc_0_sysvq0asl = X60QexitExc_113;
    return result_18;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_105 = XE2QX88QX99Q_0_opeox9hqg(X60Qx_104.fld_1, Xc_0.fld_1);
  if  (X60Qx_105.fld_0) {
    result_18.fld_0 = X60Qx_105.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_114 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_105);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_104);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(Xc_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_103);
    exc_0_sysvq0asl = X60QexitExc_114;
    return result_18;}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_106 = shape_0_bachjlq201(X_9);
  NI64* X60Qx_107 = getQ_8_Ii9b88k_ans73xenm((&X60Qx_106), IL64(0));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_58 = X60Qx_105.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60Qx_105.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = slashQ_2_opeox9hqg(X60Qtmp_58, ((NI64)((*X60Qx_107) - IL64(1))));
  if  (X60QcanRaise_0.fld_0) {
    result_18.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_115 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_106);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_105);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_104);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(Xc_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_103);
    exc_0_sysvq0asl = X60QexitExc_115;
    return result_18;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_59 = (&result_18.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_59));
  (*X60Qlhs_59) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_116 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_106);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_105);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_104);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(Xc_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_103);
  exc_0_sysvq0asl = X60QexitExc_116;
  return result_18;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm movingAverage_0_for7lxic31(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_1){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_19;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&result_19));
  result_19.fld_0 = IL64(0);
  NI64 n_1 = IL64(3);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm c_0 = cumulativeSum_1_funtz6gny(a_1, NIM_FALSE);
  if  (c_0.fld_0) {
    result_19.fld_0 = c_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_117 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(c_0);
    exc_0_sysvq0asl = X60QexitExc_117;
    return result_19;}
  ;
  Index_0_braz3ue8c X60Qx_108 = startingAt_0_braz3ue8c(n_1);
  X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm X60QconstRefTemp_0 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm){
    .a = {
      X60Qx_108}}
  ;
  openArray_0_Iud7g38_ans73xenm X60Qx_109 = toOpenArray_0_Injszpv1_ans73xenm((&X60QconstRefTemp_0));
  Index_0_braz3ue8c X60Qx_110 = startingAt_0_braz3ue8c(n_1);
  X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm X60QconstRefTemp_1 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm){
    .a = {
      X60Qx_110}}
  ;
  openArray_0_Iud7g38_ans73xenm X60Qx_111 = toOpenArray_0_Injszpv1_ans73xenm((&X60QconstRefTemp_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_112 = index_0_braz3ue8c(c_0.fld_1, X60Qx_111);
  if  (X60Qx_112.fld_0) {
    result_19.fld_0 = X60Qx_112.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_118 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_112);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_110));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_108));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(c_0);
    exc_0_sysvq0asl = X60QexitExc_118;
    return result_19;}
  ;
  NI64 X60Qx_113 = before_1_braz3ue8c(n_1);
  Index_0_braz3ue8c X60Qx_114 = upTo_1_braz3ue8c(X60Qx_113);
  X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm X60QconstRefTemp_2 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm){
    .a = {
      X60Qx_114}}
  ;
  openArray_0_Iud7g38_ans73xenm X60Qx_115 = toOpenArray_0_Injszpv1_ans73xenm((&X60QconstRefTemp_2));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_116 = index_0_braz3ue8c(c_0.fld_1, X60Qx_115);
  if  (X60Qx_116.fld_0) {
    result_19.fld_0 = X60Qx_116.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_119 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_116);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_114));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_112);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_110));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_108));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(c_0);
    exc_0_sysvq0asl = X60QexitExc_119;
    return result_19;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_60 = X60Qx_112.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60Qx_112.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_61 = X60Qx_116.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60Qx_116.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_117 = minusQ_0_opeox9hqg(X60Qtmp_60, X60Qtmp_61);
  if  (X60Qx_117.fld_0) {
    result_19.fld_0 = X60Qx_117.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_120 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_117);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_116);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_114));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_112);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_110));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_108));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(c_0);
    exc_0_sysvq0asl = X60QexitExc_120;
    return result_19;}
  ;
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = assign_0_braz3ue8c(c_0.fld_1, X60Qx_109, X60Qx_117.fld_1);
  if  (X60QcanRaise_0) {
    result_19.fld_0 = X60QcanRaise_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_121 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_117);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_116);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_114));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_112);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_110));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_108));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(c_0);
    exc_0_sysvq0asl = X60QexitExc_121;
    return result_19;}
  ;
  Index_0_braz3ue8c X60Qx_118 = startingAt_0_braz3ue8c(((NI64)(n_1 - IL64(1))));
  X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm X60QconstRefTemp_3 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm){
    .a = {
      X60Qx_118}}
  ;
  openArray_0_Iud7g38_ans73xenm X60Qx_119 = toOpenArray_0_Injszpv1_ans73xenm((&X60QconstRefTemp_3));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_120 = index_0_braz3ue8c(c_0.fld_1, X60Qx_119);
  if  (X60Qx_120.fld_0) {
    result_19.fld_0 = X60Qx_120.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_122 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_120);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_118));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_117);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_116);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_114));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_112);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_110));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_108));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(c_0);
    exc_0_sysvq0asl = X60QexitExc_122;
    return result_19;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_62 = X60Qx_120.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60Qx_120.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = slashQ_2_opeox9hqg(X60Qtmp_62, n_1);
  if  (X60QcanRaise_1.fld_0) {
    result_19.fld_0 = X60QcanRaise_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_123 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_1);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_120);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_118));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_117);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_116);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_114));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_112);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_110));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_108));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(c_0);
    exc_0_sysvq0asl = X60QexitExc_123;
    return result_19;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_63 = (&result_19.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_63));
  (*X60Qlhs_63) = X60QcanRaise_1.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_1.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_124 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_1);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_120);
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_118));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_117);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_116);
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_114));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_112);
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_110));
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_108));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(c_0);
  exc_0_sysvq0asl = X60QexitExc_124;
  return result_19;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm trapezoid_0_for7lxic31(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* y_4){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_21;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&result_21));
  result_21.fld_0 = IL64(0);
  Index_0_braz3ue8c X60Qx_121 = startingAt_0_braz3ue8c(IL64(1));
  X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm X60QconstRefTemp_0 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm){
    .a = {
      X60Qx_121}}
  ;
  openArray_0_Iud7g38_ans73xenm X60Qx_122 = toOpenArray_0_Injszpv1_ans73xenm((&X60QconstRefTemp_0));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_123 = index_0_braz3ue8c(x_0, X60Qx_122);
  if  (X60Qx_123.fld_0) {
    result_21.fld_0 = X60Qx_123.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_125 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_123);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_121));
    exc_0_sysvq0asl = X60QexitExc_125;
    return result_21;}
  ;
  Index_0_braz3ue8c X60Qx_124 = upTo_1_braz3ue8c(IL64(2));
  X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm X60QconstRefTemp_1 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm){
    .a = {
      X60Qx_124}}
  ;
  openArray_0_Iud7g38_ans73xenm X60Qx_125 = toOpenArray_0_Injszpv1_ans73xenm((&X60QconstRefTemp_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_126 = index_0_braz3ue8c(x_0, X60Qx_125);
  if  (X60Qx_126.fld_0) {
    result_21.fld_0 = X60Qx_126.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_126 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_126);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_124));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_123);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_121));
    exc_0_sysvq0asl = X60QexitExc_126;
    return result_21;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_64 = X60Qx_123.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60Qx_123.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_65 = X60Qx_126.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60Qx_126.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm d_0 = minusQ_0_opeox9hqg(X60Qtmp_64, X60Qtmp_65);
  if  (d_0.fld_0) {
    result_21.fld_0 = d_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_127 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(d_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_126);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_124));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_123);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_121));
    exc_0_sysvq0asl = X60QexitExc_127;
    return result_21;}
  ;
  Index_0_braz3ue8c X60Qx_127 = startingAt_0_braz3ue8c(IL64(1));
  X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm X60QconstRefTemp_2 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm){
    .a = {
      X60Qx_127}}
  ;
  openArray_0_Iud7g38_ans73xenm X60Qx_128 = toOpenArray_0_Injszpv1_ans73xenm((&X60QconstRefTemp_2));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_129 = index_0_braz3ue8c(y_4, X60Qx_128);
  if  (X60Qx_129.fld_0) {
    result_21.fld_0 = X60Qx_129.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_128 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_129);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_127));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(d_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_126);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_124));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_123);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_121));
    exc_0_sysvq0asl = X60QexitExc_128;
    return result_21;}
  ;
  Index_0_braz3ue8c X60Qx_130 = upTo_1_braz3ue8c(IL64(2));
  X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm X60QconstRefTemp_3 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm){
    .a = {
      X60Qx_130}}
  ;
  openArray_0_Iud7g38_ans73xenm X60Qx_131 = toOpenArray_0_Injszpv1_ans73xenm((&X60QconstRefTemp_3));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_132 = index_0_braz3ue8c(y_4, X60Qx_131);
  if  (X60Qx_132.fld_0) {
    result_21.fld_0 = X60Qx_132.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_129 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_132);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_130));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_129);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_127));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(d_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_126);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_124));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_123);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_121));
    exc_0_sysvq0asl = X60QexitExc_129;
    return result_21;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_66 = X60Qx_129.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60Qx_129.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_67 = X60Qx_132.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60Qx_132.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_133 = plusQ_0_opeox9hqg(X60Qtmp_66, X60Qtmp_67);
  if  (X60Qx_133.fld_0) {
    result_21.fld_0 = X60Qx_133.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_130 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_133);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_132);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_130));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_129);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_127));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(d_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_126);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_124));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_123);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_121));
    exc_0_sysvq0asl = X60QexitExc_130;
    return result_21;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_68 = d_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&d_0.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_69 = X60Qx_133.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60Qx_133.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_134 = starQ_0_opeox9hqg(X60Qtmp_68, X60Qtmp_69);
  if  (X60Qx_134.fld_0) {
    result_21.fld_0 = X60Qx_134.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_131 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_134);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_133);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_132);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_130));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_129);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_127));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(d_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_126);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_124));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_123);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_121));
    exc_0_sysvq0asl = X60QexitExc_131;
    return result_21;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_70 = X60Qx_134.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60Qx_134.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_135 = slashQ_1_opeox9hqg(X60Qtmp_70, 2.0);
  if  (X60Qx_135.fld_0) {
    result_21.fld_0 = X60Qx_135.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_132 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_135);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_134);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_133);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_132);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_130));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_129);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_127));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(d_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_126);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_124));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_123);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_121));
    exc_0_sysvq0asl = X60QexitExc_132;
    return result_21;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = sum_0_funtz6gny(X60Qx_135.fld_1, NIM_FALSE);
  if  (X60QcanRaise_0.fld_0) {
    result_21.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_133 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_135);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_134);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_133);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_132);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_130));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_129);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_127));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(d_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_126);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_124));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_123);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_121));
    exc_0_sysvq0asl = X60QexitExc_133;
    return result_21;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_71 = (&result_21.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_71));
  (*X60Qlhs_71) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_134 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_135);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_134);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_133);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_132);
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_130));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_129);
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_127));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(d_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_126);
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_124));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_123);
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_121));
  exc_0_sysvq0asl = X60QexitExc_134;
  return result_21;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm centralDifference_0_for7lxic31(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* f_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* h_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_22;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&result_22));
  result_22.fld_0 = IL64(0);
  Index_0_braz3ue8c X60Qx_136 = startingAt_0_braz3ue8c(IL64(2));
  X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm X60QconstRefTemp_0 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm){
    .a = {
      X60Qx_136}}
  ;
  openArray_0_Iud7g38_ans73xenm X60Qx_137 = toOpenArray_0_Injszpv1_ans73xenm((&X60QconstRefTemp_0));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_138 = index_0_braz3ue8c(f_0, X60Qx_137);
  if  (X60Qx_138.fld_0) {
    result_22.fld_0 = X60Qx_138.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_135 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_138);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_136));
    exc_0_sysvq0asl = X60QexitExc_135;
    return result_22;}
  ;
  Index_0_braz3ue8c X60Qx_139 = upTo_1_braz3ue8c(IL64(3));
  X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm X60QconstRefTemp_1 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm){
    .a = {
      X60Qx_139}}
  ;
  openArray_0_Iud7g38_ans73xenm X60Qx_140 = toOpenArray_0_Injszpv1_ans73xenm((&X60QconstRefTemp_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_141 = index_0_braz3ue8c(f_0, X60Qx_140);
  if  (X60Qx_141.fld_0) {
    result_22.fld_0 = X60Qx_141.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_136 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_141);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_139));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_138);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_136));
    exc_0_sysvq0asl = X60QexitExc_136;
    return result_22;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_72 = X60Qx_138.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60Qx_138.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_73 = X60Qx_141.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60Qx_141.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_142 = minusQ_0_opeox9hqg(X60Qtmp_72, X60Qtmp_73);
  if  (X60Qx_142.fld_0) {
    result_22.fld_0 = X60Qx_142.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_137 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_142);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_141);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_139));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_138);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_136));
    exc_0_sysvq0asl = X60QexitExc_137;
    return result_22;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_32 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(h_0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_143 = starQ_4_opeox9hqg(IL64(2), X60Qxc_32);
  if  (X60Qx_143.fld_0) {
    result_22.fld_0 = X60Qx_143.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_138 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_143);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_142);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_141);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_139));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_138);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_136));
    exc_0_sysvq0asl = X60QexitExc_138;
    return result_22;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_74 = X60Qx_142.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60Qx_142.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_75 = X60Qx_143.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60Qx_143.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = slashQ_0_opeox9hqg(X60Qtmp_74, X60Qtmp_75);
  if  (X60QcanRaise_0.fld_0) {
    result_22.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_139 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_143);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_142);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_141);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_139));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_138);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_136));
    exc_0_sysvq0asl = X60QexitExc_139;
    return result_22;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_76 = (&result_22.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_76));
  (*X60Qlhs_76) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_140 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_143);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_142);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_141);
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_139));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_138);
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_136));
  exc_0_sysvq0asl = X60QexitExc_140;
  return result_22;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm hingeLoss_0_for7lxic31(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* y_5, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* z_2){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_24;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&result_24));
  result_24.fld_0 = IL64(0);
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_33 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(y_5);
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_34 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(z_2);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_144 = starQ_0_opeox9hqg(X60Qxc_33, X60Qxc_34);
  if  (X60Qx_144.fld_0) {
    result_24.fld_0 = X60Qx_144.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_143 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_144);
    exc_0_sysvq0asl = X60QexitExc_143;
    return result_24;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_78 = X60Qx_144.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60Qx_144.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_145 = minusQ_4_opeox9hqg(IL64(1), X60Qtmp_78);
  if  (X60Qx_145.fld_0) {
    result_24.fld_0 = X60Qx_145.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_144 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_145);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_144);
    exc_0_sysvq0asl = X60QexitExc_144;
    return result_24;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_146 = maximum_3_witlvx8bf(IL64(0), X60Qx_145.fld_1);
  if  (X60Qx_146.fld_0) {
    result_24.fld_0 = X60Qx_146.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_145 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_146);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_145);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_144);
    exc_0_sysvq0asl = X60QexitExc_145;
    return result_24;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = mean_0_funtz6gny(X60Qx_146.fld_1, NIM_FALSE);
  if  (X60QcanRaise_0.fld_0) {
    result_24.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_146 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_146);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_145);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_144);
    exc_0_sysvq0asl = X60QexitExc_146;
    return result_24;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_79 = (&result_24.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_79));
  (*X60Qlhs_79) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_147 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_146);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_145);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_144);
  exc_0_sysvq0asl = X60QexitExc_147;
  return result_24;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm clipProbabilities_0_for7lxic31(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* p_1, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* eps_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_25;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_61 = (&(*(&result_25)).fld_1);
        {
          (*destX60Qh_61) = NIM_NIL;
          returnLabelX60Qh_62: ;}}
      returnLabelX60Qh_60: ;}}
  result_25.fld_0 = IL64(0);
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_35;
  {
    {
      if  (eps_0) {
        arcInc_0_sysvq0asl((&(*eps_0).r_00));}
      ;
      X60Qxc_35 = eps_0;
      returnLabelX60Qh_65: ;}}
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_147 = minusQ_4_opeox9hqg(IL64(1), X60Qxc_35);
  if  (X60Qx_147.fld_0) {
    result_25.fld_0 = X60Qx_147.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_148 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_68 = X60Qx_147.fld_1;
          {
            if  (destX60Qh_68) {
              NB8 X60QxX60Qh_69 = arcDec_0_sysvq0asl((&(*destX60Qh_68).r_00));
              if  (X60QxX60Qh_69) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_68).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_68);}
              ;}
            ;
            returnLabelX60Qh_70: ;}}
        returnLabelX60Qh_67: ;}}
    exc_0_sysvq0asl = X60QexitExc_148;
    return result_25;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = clip_0_funtz6gny(p_1, eps_0, X60Qx_147.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_25.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_149 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_73 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_73) {
              NB8 X60QxX60Qh_74 = arcDec_0_sysvq0asl((&(*destX60Qh_73).r_00));
              if  (X60QxX60Qh_74) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_73).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_73);}
              ;}
            ;
            returnLabelX60Qh_75: ;}}
        returnLabelX60Qh_72: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_78 = X60Qx_147.fld_1;
          {
            if  (destX60Qh_78) {
              NB8 X60QxX60Qh_79 = arcDec_0_sysvq0asl((&(*destX60Qh_78).r_00));
              if  (X60QxX60Qh_79) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_78).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_78);}
              ;}
            ;
            returnLabelX60Qh_80: ;}}
        returnLabelX60Qh_77: ;}}
    exc_0_sysvq0asl = X60QexitExc_149;
    return result_25;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_80 = (&result_25.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_81 = (*X60Qlhs_80);
    {
      if  (destX60Qh_81) {
        NB8 X60QxX60Qh_82 = arcDec_0_sysvq0asl((&(*destX60Qh_81).r_00));
        if  (X60QxX60Qh_82) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_81).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_81);}
        ;}
      ;
      returnLabelX60Qh_83: ;}}
  (*X60Qlhs_80) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_84 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_84) = NIM_NIL;
      returnLabelX60Qh_85: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_150 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_88 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_88) {
            NB8 X60QxX60Qh_89 = arcDec_0_sysvq0asl((&(*destX60Qh_88).r_00));
            if  (X60QxX60Qh_89) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_88).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_88);}
            ;}
          ;
          returnLabelX60Qh_90: ;}}
      returnLabelX60Qh_87: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_93 = X60Qx_147.fld_1;
        {
          if  (destX60Qh_93) {
            NB8 X60QxX60Qh_94 = arcDec_0_sysvq0asl((&(*destX60Qh_93).r_00));
            if  (X60QxX60Qh_94) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_93).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_93);}
            ;}
          ;
          returnLabelX60Qh_95: ;}}
      returnLabelX60Qh_92: ;}}
  exc_0_sysvq0asl = X60QexitExc_150;
  return result_25;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm accuracy_0_for7lxic31(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* y_6, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* pred_1){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_26;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_98 = (&(*(&result_26)).fld_1);
        {
          (*destX60Qh_98) = NIM_NIL;
          returnLabelX60Qh_99: ;}}
      returnLabelX60Qh_97: ;}}
  result_26.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_148 = eqQ_0_opeox9hqg(y_6, pred_1);
  if  (X60Qx_148.fld_0) {
    result_26.fld_0 = X60Qx_148.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_151 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_102 = X60Qx_148.fld_1;
          {
            if  (destX60Qh_102) {
              NB8 X60QxX60Qh_103 = arcDec_0_sysvq0asl((&(*destX60Qh_102).r_00));
              if  (X60QxX60Qh_103) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_102).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_102);}
              ;}
            ;
            returnLabelX60Qh_104: ;}}
        returnLabelX60Qh_101: ;}}
    exc_0_sysvq0asl = X60QexitExc_151;
    return result_26;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = mean_0_funtz6gny(X60Qx_148.fld_1, NIM_FALSE);
  if  (X60QcanRaise_0.fld_0) {
    result_26.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_152 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_107 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_107) {
              NB8 X60QxX60Qh_108 = arcDec_0_sysvq0asl((&(*destX60Qh_107).r_00));
              if  (X60QxX60Qh_108) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_107).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_107);}
              ;}
            ;
            returnLabelX60Qh_109: ;}}
        returnLabelX60Qh_106: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_112 = X60Qx_148.fld_1;
          {
            if  (destX60Qh_112) {
              NB8 X60QxX60Qh_113 = arcDec_0_sysvq0asl((&(*destX60Qh_112).r_00));
              if  (X60QxX60Qh_113) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_112).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_112);}
              ;}
            ;
            returnLabelX60Qh_114: ;}}
        returnLabelX60Qh_111: ;}}
    exc_0_sysvq0asl = X60QexitExc_152;
    return result_26;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_81 = (&result_26.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_115 = (*X60Qlhs_81);
    {
      if  (destX60Qh_115) {
        NB8 X60QxX60Qh_116 = arcDec_0_sysvq0asl((&(*destX60Qh_115).r_00));
        if  (X60QxX60Qh_116) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_115).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_115);}
        ;}
      ;
      returnLabelX60Qh_117: ;}}
  (*X60Qlhs_81) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_118 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_118) = NIM_NIL;
      returnLabelX60Qh_119: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_153 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_122 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_122) {
            NB8 X60QxX60Qh_123 = arcDec_0_sysvq0asl((&(*destX60Qh_122).r_00));
            if  (X60QxX60Qh_123) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_122).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_122);}
            ;}
          ;
          returnLabelX60Qh_124: ;}}
      returnLabelX60Qh_121: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_127 = X60Qx_148.fld_1;
        {
          if  (destX60Qh_127) {
            NB8 X60QxX60Qh_128 = arcDec_0_sysvq0asl((&(*destX60Qh_127).r_00));
            if  (X60QxX60Qh_128) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_127).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_127);}
            ;}
          ;
          returnLabelX60Qh_129: ;}}
      returnLabelX60Qh_126: ;}}
  exc_0_sysvq0asl = X60QexitExc_153;
  return result_26;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm oneHot_0_for7lxic31(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* y_7){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_27;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&result_27));
  result_27.fld_0 = IL64(0);
  Index_0_braz3ue8c X60Qx_149 = specialIndex_0_braz3ue8c(IL64(2));
  Index_0_braz3ue8c X60Qx_150 = specialIndex_0_braz3ue8c(IL64(3));
  Index_0_braz3ue8c X60Qx_151 = toIndex_6_braz3ue8c((&X60Qx_150));
  X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm X60QconstRefTemp_0 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm){
    .a = {
      X60Qx_149, X60Qx_151}}
  ;
  openArray_0_Iud7g38_ans73xenm X60Qx_152 = toOpenArray_0_Ipcspu61_ans73xenm((&X60QconstRefTemp_0));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_153 = index_0_braz3ue8c(y_7, X60Qx_152);
  if  (X60Qx_153.fld_0) {
    result_27.fld_0 = X60Qx_153.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_154 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_153);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_151));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_150));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_149));
    exc_0_sysvq0asl = X60QexitExc_154;
    return result_27;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_154 = arange_5_funtz6gny(IL64(3), y_7);
  if  (X60Qx_154.fld_0) {
    result_27.fld_0 = X60Qx_154.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_155 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_154);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_153);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_151));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_150));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_149));
    exc_0_sysvq0asl = X60QexitExc_155;
    return result_27;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_155 = eqQ_0_opeox9hqg(X60Qx_153.fld_1, X60Qx_154.fld_1);
  if  (X60Qx_155.fld_0) {
    result_27.fld_0 = X60Qx_155.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_156 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_155);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_154);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_153);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_151));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_150));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_149));
    exc_0_sysvq0asl = X60QexitExc_156;
    return result_27;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = astype_0_bachjlq201(X60Qx_155.fld_1, IL64(10), NIM_TRUE);
  if  (X60QcanRaise_0.fld_0) {
    result_27.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_157 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_155);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_154);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_153);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_151));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_150));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_149));
    exc_0_sysvq0asl = X60QexitExc_157;
    return result_27;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_82 = (&result_27.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_82));
  (*X60Qlhs_82) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_158 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_155);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_154);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_153);
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_151));
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_150));
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_149));
  exc_0_sysvq0asl = X60QexitExc_158;
  return result_27;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm predictClass_0_for7lxic31(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* P_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_28;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_132 = (&(*(&result_28)).fld_1);
        {
          (*destX60Qh_132) = NIM_NIL;
          returnLabelX60Qh_133: ;}}
      returnLabelX60Qh_131: ;}}
  result_28.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = argmax_1_funtz6gny(P_0, IL64(1), NIM_FALSE);
  if  (X60QcanRaise_0.fld_0) {
    result_28.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_159 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_136 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_136) {
              NB8 X60QxX60Qh_137 = arcDec_0_sysvq0asl((&(*destX60Qh_136).r_00));
              if  (X60QxX60Qh_137) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_136).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_136);}
              ;}
            ;
            returnLabelX60Qh_138: ;}}
        returnLabelX60Qh_135: ;}}
    exc_0_sysvq0asl = X60QexitExc_159;
    return result_28;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_83 = (&result_28.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_139 = (*X60Qlhs_83);
    {
      if  (destX60Qh_139) {
        NB8 X60QxX60Qh_140 = arcDec_0_sysvq0asl((&(*destX60Qh_139).r_00));
        if  (X60QxX60Qh_140) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_139).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_139);}
        ;}
      ;
      returnLabelX60Qh_141: ;}}
  (*X60Qlhs_83) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_142 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_142) = NIM_NIL;
      returnLabelX60Qh_143: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_160 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_146 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_146) {
            NB8 X60QxX60Qh_147 = arcDec_0_sysvq0asl((&(*destX60Qh_146).r_00));
            if  (X60QxX60Qh_147) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_146).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_146);}
            ;}
          ;
          returnLabelX60Qh_148: ;}}
      returnLabelX60Qh_145: ;}}
  exc_0_sysvq0asl = X60QexitExc_160;
  return result_28;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm nearestCentre_0_for7lxic31(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X_10, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* C_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_29;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&result_29));
  result_29.fld_0 = IL64(0);
  Index_0_braz3ue8c X60Qx_156 = specialIndex_0_braz3ue8c(IL64(2));
  Index_0_braz3ue8c X60Qx_157 = specialIndex_0_braz3ue8c(IL64(3));
  Index_0_braz3ue8c X60Qx_158 = toIndex_6_braz3ue8c((&X60Qx_157));
  Index_0_braz3ue8c X60Qx_159 = specialIndex_0_braz3ue8c(IL64(2));
  X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS3_ask5c81m5 X60QconstRefTemp_0 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS3_ask5c81m5){
    .a = {
      X60Qx_156, X60Qx_158, X60Qx_159}}
  ;
  openArray_0_Iud7g38_ans73xenm X60Qx_160 = toOpenArray_0_Ibw81pp_ask5c81m5((&X60QconstRefTemp_0));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_161 = index_0_braz3ue8c(X_10, X60Qx_160);
  if  (X60Qx_161.fld_0) {
    result_29.fld_0 = X60Qx_161.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_161 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_161);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_159));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_158));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_157));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_156));
    exc_0_sysvq0asl = X60QexitExc_161;
    return result_29;}
  ;
  Index_0_braz3ue8c X60Qx_162 = specialIndex_0_braz3ue8c(IL64(3));
  Index_0_braz3ue8c X60Qx_163 = toIndex_6_braz3ue8c((&X60Qx_162));
  Index_0_braz3ue8c X60Qx_164 = specialIndex_0_braz3ue8c(IL64(2));
  Index_0_braz3ue8c X60Qx_165 = specialIndex_0_braz3ue8c(IL64(2));
  X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS3_ask5c81m5 X60QconstRefTemp_1 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS3_ask5c81m5){
    .a = {
      X60Qx_163, X60Qx_164, X60Qx_165}}
  ;
  openArray_0_Iud7g38_ans73xenm X60Qx_166 = toOpenArray_0_Ibw81pp_ask5c81m5((&X60QconstRefTemp_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_167 = index_0_braz3ue8c(C_0, X60Qx_166);
  if  (X60Qx_167.fld_0) {
    result_29.fld_0 = X60Qx_167.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_162 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_167);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_165));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_164));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_163));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_162));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_161);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_159));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_158));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_157));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_156));
    exc_0_sysvq0asl = X60QexitExc_162;
    return result_29;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_84 = X60Qx_161.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60Qx_161.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_85 = X60Qx_167.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60Qx_167.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_168 = minusQ_0_opeox9hqg(X60Qtmp_84, X60Qtmp_85);
  if  (X60Qx_168.fld_0) {
    result_29.fld_0 = X60Qx_168.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_163 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_168);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_167);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_165));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_164));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_163));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_162));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_161);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_159));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_158));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_157));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_156));
    exc_0_sysvq0asl = X60QexitExc_163;
    return result_29;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_169 = roofQ_2_opeox9hqg(X60Qx_168.fld_1, IL64(2));
  if  (X60Qx_169.fld_0) {
    result_29.fld_0 = X60Qx_169.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_164 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_169);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_168);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_167);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_165));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_164));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_163));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_162));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_161);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_159));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_158));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_157));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_156));
    exc_0_sysvq0asl = X60QexitExc_164;
    return result_29;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_170 = sum_1_funtz6gny(X60Qx_169.fld_1, IL64(-1), NIM_FALSE);
  if  (X60Qx_170.fld_0) {
    result_29.fld_0 = X60Qx_170.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_165 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_170);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_169);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_168);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_167);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_165));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_164));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_163));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_162));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_161);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_159));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_158));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_157));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_156));
    exc_0_sysvq0asl = X60QexitExc_165;
    return result_29;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = argmin_1_funtz6gny(X60Qx_170.fld_1, IL64(1), NIM_FALSE);
  if  (X60QcanRaise_0.fld_0) {
    result_29.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_166 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_170);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_169);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_168);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_167);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_165));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_164));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_163));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_162));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_161);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_159));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_158));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_157));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_156));
    exc_0_sysvq0asl = X60QexitExc_166;
    return result_29;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_86 = (&result_29.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_86));
  (*X60Qlhs_86) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_167 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_170);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_169);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_168);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_167);
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_165));
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_164));
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_163));
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_162));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_161);
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_159));
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_158));
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_157));
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_156));
  exc_0_sysvq0asl = X60QexitExc_167;
  return result_29;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm powerIteration_0_for7lxic31(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* A_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* v_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_30;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&result_30));
  result_30.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm u_0 = XE2QX88QX99Q_0_opeox9hqg(A_0, v_0);
  if  (u_0.fld_0) {
    result_30.fld_0 = u_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_168 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(u_0);
    exc_0_sysvq0asl = X60QexitExc_168;
    return result_30;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_171 = XE2QX88QX99Q_0_opeox9hqg(u_0.fld_1, u_0.fld_1);
  if  (X60Qx_171.fld_0) {
    result_30.fld_0 = X60Qx_171.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_169 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_171);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(u_0);
    exc_0_sysvq0asl = X60QexitExc_169;
    return result_30;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_172 = sqrt_0_funtz6gny(X60Qx_171.fld_1);
  if  (X60Qx_172.fld_0) {
    result_30.fld_0 = X60Qx_172.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_170 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_172);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_171);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(u_0);
    exc_0_sysvq0asl = X60QexitExc_170;
    return result_30;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_87 = u_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&u_0.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_88 = X60Qx_172.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60Qx_172.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = slashQ_0_opeox9hqg(X60Qtmp_87, X60Qtmp_88);
  if  (X60QcanRaise_0.fld_0) {
    result_30.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_171 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_172);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_171);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(u_0);
    exc_0_sysvq0asl = X60QexitExc_171;
    return result_30;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_89 = (&result_30.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_89));
  (*X60Qlhs_89) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_172 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_172);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_171);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(u_0);
  exc_0_sysvq0asl = X60QexitExc_172;
  return result_30;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm normalEquations_0_for7lxic31(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X_11, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* y_8){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_31;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&result_31));
  result_31.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_173 = T_5_funtz6gny(X_11);
  if  (X60Qx_173.fld_0) {
    result_31.fld_0 = X60Qx_173.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_173 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_173);
    exc_0_sysvq0asl = X60QexitExc_173;
    return result_31;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_174 = XE2QX88QX99Q_0_opeox9hqg(X60Qx_173.fld_1, X_11);
  if  (X60Qx_174.fld_0) {
    result_31.fld_0 = X60Qx_174.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_174 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_174);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_173);
    exc_0_sysvq0asl = X60QexitExc_174;
    return result_31;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_175 = T_5_funtz6gny(X_11);
  if  (X60Qx_175.fld_0) {
    result_31.fld_0 = X60Qx_175.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_175 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_175);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_174);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_173);
    exc_0_sysvq0asl = X60QexitExc_175;
    return result_31;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_176 = XE2QX88QX99Q_0_opeox9hqg(X60Qx_175.fld_1, y_8);
  if  (X60Qx_176.fld_0) {
    result_31.fld_0 = X60Qx_176.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_176 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_176);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_175);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_174);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_173);
    exc_0_sysvq0asl = X60QexitExc_176;
    return result_31;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = solve_0_deceqey121(X60Qx_174.fld_1, X60Qx_176.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_31.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_177 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_176);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_175);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_174);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_173);
    exc_0_sysvq0asl = X60QexitExc_177;
    return result_31;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_90 = (&result_31.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_90));
  (*X60Qlhs_90) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_178 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_176);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_175);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_174);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_173);
  exc_0_sysvq0asl = X60QexitExc_178;
  return result_31;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm conjugateGradientStep_0_for7lxic31(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* A_1, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_1, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* r_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* p_2){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_32;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&result_32));
  result_32.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_177 = XE2QX88QX99Q_0_opeox9hqg(r_0, r_0);
  if  (X60Qx_177.fld_0) {
    result_32.fld_0 = X60Qx_177.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_179 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_177);
    exc_0_sysvq0asl = X60QexitExc_179;
    return result_32;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_178 = XE2QX88QX99Q_0_opeox9hqg(p_2, A_1);
  if  (X60Qx_178.fld_0) {
    result_32.fld_0 = X60Qx_178.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_180 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_178);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_177);
    exc_0_sysvq0asl = X60QexitExc_180;
    return result_32;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_179 = XE2QX88QX99Q_0_opeox9hqg(X60Qx_178.fld_1, p_2);
  if  (X60Qx_179.fld_0) {
    result_32.fld_0 = X60Qx_179.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_181 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_179);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_178);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_177);
    exc_0_sysvq0asl = X60QexitExc_181;
    return result_32;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_91 = X60Qx_177.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60Qx_177.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_92 = X60Qx_179.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60Qx_179.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm alpha_0 = slashQ_0_opeox9hqg(X60Qtmp_91, X60Qtmp_92);
  if  (alpha_0.fld_0) {
    result_32.fld_0 = alpha_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_182 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(alpha_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_179);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_178);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_177);
    exc_0_sysvq0asl = X60QexitExc_182;
    return result_32;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_93 = alpha_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&alpha_0.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_36 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(p_2);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_180 = starQ_0_opeox9hqg(X60Qtmp_93, X60Qxc_36);
  if  (X60Qx_180.fld_0) {
    result_32.fld_0 = X60Qx_180.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_183 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_180);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(alpha_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_179);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_178);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_177);
    exc_0_sysvq0asl = X60QexitExc_183;
    return result_32;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_94 = X60Qx_180.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60Qx_180.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_37 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(x_1);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = plusQ_0_opeox9hqg(X60Qxc_37, X60Qtmp_94);
  if  (X60QcanRaise_0.fld_0) {
    result_32.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_184 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_180);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(alpha_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_179);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_178);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_177);
    exc_0_sysvq0asl = X60QexitExc_184;
    return result_32;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_95 = (&result_32.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_95));
  (*X60Qlhs_95) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_185 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_180);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(alpha_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_179);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_178);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_177);
  exc_0_sysvq0asl = X60QexitExc_185;
  return result_32;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm reverseAndLast_0_for7lxic31(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_2){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_33;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&result_33));
  result_33.fld_0 = IL64(0);
  HSlice_0_I51gfm81_ask5c81m5 X60Qx_181 = ___1_Ie6gtbz_ask5c81m5(IL64(1), IL64(0));
  Index_0_braz3ue8c X60Qx_182 = toIndex_5_braz3ue8c(X60Qx_181);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_ask5c81m5 X60Qx_183 = stepped_0_braz3ue8c((&X60Qx_182), IL64(-1));
  if  (X60Qx_183.fld_0) {
    result_33.fld_0 = X60Qx_183.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_186 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_183));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_182));
    exc_0_sysvq0asl = X60QexitExc_186;
    return result_33;}
  ;
  X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm X60QconstRefTemp_0 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm){
    .a = {
      X60Qx_183.fld_1}}
  ;
  openArray_0_Iud7g38_ans73xenm X60Qx_184 = toOpenArray_0_Injszpv1_ans73xenm((&X60QconstRefTemp_0));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_185 = index_0_braz3ue8c(a_2, X60Qx_184);
  if  (X60Qx_185.fld_0) {
    result_33.fld_0 = X60Qx_185.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_187 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_185);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_183));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_182));
    exc_0_sysvq0asl = X60QexitExc_187;
    return result_33;}
  ;
  Index_0_braz3ue8c X60Qx_186 = toIndex_1_braz3ue8c(IL64(1));
  X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm X60QconstRefTemp_1 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm){
    .a = {
      X60Qx_186}}
  ;
  openArray_0_Iud7g38_ans73xenm X60Qx_187 = toOpenArray_0_Injszpv1_ans73xenm((&X60QconstRefTemp_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_188 = index_0_braz3ue8c(a_2, X60Qx_187);
  if  (X60Qx_188.fld_0) {
    result_33.fld_0 = X60Qx_188.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_188 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_188);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_186));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_185);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_183));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_182));
    exc_0_sysvq0asl = X60QexitExc_188;
    return result_33;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_96 = X60Qx_185.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60Qx_185.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_97 = X60Qx_188.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60Qx_188.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = minusQ_0_opeox9hqg(X60Qtmp_96, X60Qtmp_97);
  if  (X60QcanRaise_0.fld_0) {
    result_33.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_189 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_188);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_186));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_185);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_183));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_182));
    exc_0_sysvq0asl = X60QexitExc_189;
    return result_33;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_98 = (&result_33.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_98));
  (*X60Qlhs_98) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_190 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_188);
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_186));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_185);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_183));
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_182));
  exc_0_sysvq0asl = X60QexitExc_190;
  return result_33;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm everyOtherRow_0_for7lxic31(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X_12){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_34;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&result_34));
  result_34.fld_0 = IL64(0);
  Index_0_braz3ue8c X60Qx_189 = specialIndex_0_braz3ue8c(IL64(2));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_ask5c81m5 X60Qx_190 = stepped_0_braz3ue8c((&X60Qx_189), IL64(2));
  if  (X60Qx_190.fld_0) {
    result_34.fld_0 = X60Qx_190.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_191 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_190));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_189));
    exc_0_sysvq0asl = X60QexitExc_191;
    return result_34;}
  ;
  Index_0_braz3ue8c X60Qx_191 = startingAt_0_braz3ue8c(IL64(1));
  X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm X60QconstRefTemp_0 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm){
    .a = {
      X60Qx_190.fld_1, X60Qx_191}}
  ;
  openArray_0_Iud7g38_ans73xenm X60Qx_192 = toOpenArray_0_Ipcspu61_ans73xenm((&X60QconstRefTemp_0));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = index_0_braz3ue8c(X_12, X60Qx_192);
  if  (X60QcanRaise_0.fld_0) {
    result_34.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_192 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_191));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_190));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_189));
    exc_0_sysvq0asl = X60QexitExc_192;
    return result_34;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_99 = (&result_34.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_99));
  (*X60Qlhs_99) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_193 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_191));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_190));
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_189));
  exc_0_sysvq0asl = X60QexitExc_193;
  return result_34;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm reluMask_0_for7lxic31(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* z_3){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_35;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&result_35));
  result_35.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = copy_0_bachjlq201(z_3);
  if  (X60QcanRaise_0.fld_0) {
    result_35.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_194 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
    exc_0_sysvq0asl = X60QexitExc_194;
    return result_35;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_100 = (&result_35.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_100));
  (*X60Qlhs_100) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_0.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_193 = ltQ_2_opeox9hqg(result_35.fld_1, IL64(0));
  if  (X60Qx_193.fld_0) {
    result_35.fld_0 = X60Qx_193.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_195 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_193);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
    exc_0_sysvq0asl = X60QexitExc_195;
    return result_35;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_ask5c81m5 X60Qx_194 = toIndex_7_braz3ue8c(X60Qx_193.fld_1);
  if  (X60Qx_194.fld_0) {
    result_35.fld_0 = X60Qx_194.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_196 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_194));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_193);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
    exc_0_sysvq0asl = X60QexitExc_196;
    return result_35;}
  ;
  X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm X60QconstRefTemp_0 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm){
    .a = {
      X60Qx_194.fld_1}}
  ;
  openArray_0_Iud7g38_ans73xenm X60Qx_195 = toOpenArray_0_Injszpv1_ans73xenm((&X60QconstRefTemp_0));
  ErrorCode_0_sysvq0asl X60QcanRaise_1 = assign_2_braz3ue8c(result_35.fld_1, X60Qx_195, IL64(0));
  if  (X60QcanRaise_1) {
    result_35.fld_0 = X60QcanRaise_1;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_197 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_194));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_193);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
    exc_0_sysvq0asl = X60QexitExc_197;
    return result_35;}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_198 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_194));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_193);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
  exc_0_sysvq0asl = X60QexitExc_198;
  return result_35;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm floorSmall_0_for7lxic31(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* W_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* eps_1){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_36;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&result_36));
  result_36.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = copy_0_bachjlq201(W_0);
  if  (X60QcanRaise_0.fld_0) {
    result_36.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_199 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
    exc_0_sysvq0asl = X60QexitExc_199;
    return result_36;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_101 = (&result_36.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_101));
  (*X60Qlhs_101) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_0.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_196 = ltQ_0_opeox9hqg(result_36.fld_1, eps_1);
  if  (X60Qx_196.fld_0) {
    result_36.fld_0 = X60Qx_196.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_200 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_196);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
    exc_0_sysvq0asl = X60QexitExc_200;
    return result_36;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_ask5c81m5 X60Qx_197 = toIndex_7_braz3ue8c(X60Qx_196.fld_1);
  if  (X60Qx_197.fld_0) {
    result_36.fld_0 = X60Qx_197.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_201 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_197));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_196);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
    exc_0_sysvq0asl = X60QexitExc_201;
    return result_36;}
  ;
  X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm X60QconstRefTemp_0 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm){
    .a = {
      X60Qx_197.fld_1}}
  ;
  openArray_0_Iud7g38_ans73xenm X60Qx_198 = toOpenArray_0_Injszpv1_ans73xenm((&X60QconstRefTemp_0));
  ErrorCode_0_sysvq0asl X60QcanRaise_1 = assign_2_braz3ue8c(result_36.fld_1, X60Qx_198, IL64(0));
  if  (X60QcanRaise_1) {
    result_36.fld_0 = X60QcanRaise_1;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_202 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_197));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_196);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
    exc_0_sysvq0asl = X60QexitExc_202;
    return result_36;}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_203 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_197));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_196);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
  exc_0_sysvq0asl = X60QexitExc_203;
  return result_36;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm floorSmallRecorded_0_for7lxic31(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* W_1, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* eps_2){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_37;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&result_37));
  result_37.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_199 = ltQ_0_opeox9hqg(W_1, eps_2);
  if  (X60Qx_199.fld_0) {
    result_37.fld_0 = X60Qx_199.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_204 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_199);
    exc_0_sysvq0asl = X60QexitExc_204;
    return result_37;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_200 = zerosLike_0_funtz6gny(W_1);
  if  (X60Qx_200.fld_0) {
    result_37.fld_0 = X60Qx_200.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_205 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_200);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_199);
    exc_0_sysvq0asl = X60QexitExc_205;
    return result_37;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = where_0_funtz6gny(X60Qx_199.fld_1, X60Qx_200.fld_1, W_1);
  if  (X60QcanRaise_0.fld_0) {
    result_37.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_206 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_200);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_199);
    exc_0_sysvq0asl = X60QexitExc_206;
    return result_37;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_102 = (&result_37.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_102));
  (*X60Qlhs_102) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_207 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_200);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_199);
  exc_0_sysvq0asl = X60QexitExc_207;
  return result_37;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm stepGains_0_for7lxic31(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* gains_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* update_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* grad_1){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_38;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&result_38));
  result_38.fld_0 = IL64(0);
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_38 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(update_0);
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_39 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(grad_1);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_201 = starQ_0_opeox9hqg(X60Qxc_38, X60Qxc_39);
  if  (X60Qx_201.fld_0) {
    result_38.fld_0 = X60Qx_201.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_208 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_201);
    exc_0_sysvq0asl = X60QexitExc_208;
    return result_38;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm inc_0 = ltQ_1_opeox9hqg(X60Qx_201.fld_1, 0.0);
  if  (inc_0.fld_0) {
    result_38.fld_0 = inc_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_209 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(inc_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_201);
    exc_0_sysvq0asl = X60QexitExc_209;
    return result_38;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm dec_0 = not_0_opeox9hqg(inc_0.fld_1);
  if  (dec_0.fld_0) {
    result_38.fld_0 = dec_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_210 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(dec_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(inc_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_201);
    exc_0_sysvq0asl = X60QexitExc_210;
    return result_38;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = copy_0_bachjlq201(gains_0);
  if  (X60QcanRaise_0.fld_0) {
    result_38.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_211 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(dec_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(inc_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_201);
    exc_0_sysvq0asl = X60QexitExc_211;
    return result_38;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_103 = (&result_38.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_103));
  (*X60Qlhs_103) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_0.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_ask5c81m5 X60Qx_202 = toIndex_7_braz3ue8c(inc_0.fld_1);
  if  (X60Qx_202.fld_0) {
    result_38.fld_0 = X60Qx_202.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_212 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_202));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(dec_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(inc_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_201);
    exc_0_sysvq0asl = X60QexitExc_212;
    return result_38;}
  ;
  X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm X60QconstRefTemp_0 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm){
    .a = {
      X60Qx_202.fld_1}}
  ;
  openArray_0_Iud7g38_ans73xenm X60Qx_203 = toOpenArray_0_Injszpv1_ans73xenm((&X60QconstRefTemp_0));
  ErrorCode_0_sysvq0asl X60QcanRaise_1 = updatePart_1_opeox9hqg(IL64(0), result_38.fld_1, X60Qx_203, 0.2);
  if  (X60QcanRaise_1) {
    result_38.fld_0 = X60QcanRaise_1;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_213 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_202));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(dec_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(inc_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_201);
    exc_0_sysvq0asl = X60QexitExc_213;
    return result_38;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_ask5c81m5 X60Qx_204 = toIndex_7_braz3ue8c(dec_0.fld_1);
  if  (X60Qx_204.fld_0) {
    result_38.fld_0 = X60Qx_204.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_214 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_204));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_202));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(dec_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(inc_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_201);
    exc_0_sysvq0asl = X60QexitExc_214;
    return result_38;}
  ;
  X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm X60QconstRefTemp_1 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm){
    .a = {
      X60Qx_204.fld_1}}
  ;
  openArray_0_Iud7g38_ans73xenm X60Qx_205 = toOpenArray_0_Injszpv1_ans73xenm((&X60QconstRefTemp_1));
  ErrorCode_0_sysvq0asl X60QcanRaise_2 = updatePart_1_opeox9hqg(IL64(2), result_38.fld_1, X60Qx_205, 0.8);
  if  (X60QcanRaise_2) {
    result_38.fld_0 = X60QcanRaise_2;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_215 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_204));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_202));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(dec_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(inc_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_201);
    exc_0_sysvq0asl = X60QexitExc_215;
    return result_38;}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_216 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_204));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_202));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(dec_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(inc_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_201);
  exc_0_sysvq0asl = X60QexitExc_216;
  return result_38;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm twoBranches_0_for7lxic31(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_2){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_39;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&result_39));
  result_39.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm pos_0 = leQ_4_opeox9hqg(IL64(0), x_2);
  if  (pos_0.fld_0) {
    result_39.fld_0 = pos_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_217 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(pos_0);
    exc_0_sysvq0asl = X60QexitExc_217;
    return result_39;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm neg_0 = not_0_opeox9hqg(pos_0.fld_1);
  if  (neg_0.fld_0) {
    result_39.fld_0 = neg_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_218 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(neg_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(pos_0);
    exc_0_sysvq0asl = X60QexitExc_218;
    return result_39;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = zerosLike_0_funtz6gny(x_2);
  if  (X60QcanRaise_0.fld_0) {
    result_39.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_219 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(neg_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(pos_0);
    exc_0_sysvq0asl = X60QexitExc_219;
    return result_39;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_104 = (&result_39.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_104));
  (*X60Qlhs_104) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_0.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_ask5c81m5 X60Qx_206 = toIndex_7_braz3ue8c(pos_0.fld_1);
  if  (X60Qx_206.fld_0) {
    result_39.fld_0 = X60Qx_206.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_220 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_206));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(neg_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(pos_0);
    exc_0_sysvq0asl = X60QexitExc_220;
    return result_39;}
  ;
  X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm X60QconstRefTemp_0 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm){
    .a = {
      X60Qx_206.fld_1}}
  ;
  openArray_0_Iud7g38_ans73xenm X60Qx_207 = toOpenArray_0_Injszpv1_ans73xenm((&X60QconstRefTemp_0));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_ask5c81m5 X60Qx_208 = toIndex_7_braz3ue8c(pos_0.fld_1);
  if  (X60Qx_208.fld_0) {
    result_39.fld_0 = X60Qx_208.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_221 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_208));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_206));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(neg_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(pos_0);
    exc_0_sysvq0asl = X60QexitExc_221;
    return result_39;}
  ;
  X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm X60QconstRefTemp_1 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm){
    .a = {
      X60Qx_208.fld_1}}
  ;
  openArray_0_Iud7g38_ans73xenm X60Qx_209 = toOpenArray_0_Injszpv1_ans73xenm((&X60QconstRefTemp_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_210 = index_0_braz3ue8c(x_2, X60Qx_209);
  if  (X60Qx_210.fld_0) {
    result_39.fld_0 = X60Qx_210.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_222 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_210);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_208));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_206));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(neg_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(pos_0);
    exc_0_sysvq0asl = X60QexitExc_222;
    return result_39;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_211 = exp_0_funtz6gny(X60Qx_210.fld_1);
  if  (X60Qx_211.fld_0) {
    result_39.fld_0 = X60Qx_211.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_223 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_211);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_210);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_208));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_206));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(neg_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(pos_0);
    exc_0_sysvq0asl = X60QexitExc_223;
    return result_39;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_105 = X60Qx_211.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60Qx_211.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_212 = minusQ_2_opeox9hqg(X60Qtmp_105, IL64(1));
  if  (X60Qx_212.fld_0) {
    result_39.fld_0 = X60Qx_212.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_224 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_212);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_211);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_210);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_208));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_206));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(neg_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(pos_0);
    exc_0_sysvq0asl = X60QexitExc_224;
    return result_39;}
  ;
  ErrorCode_0_sysvq0asl X60QcanRaise_1 = assign_0_braz3ue8c(result_39.fld_1, X60Qx_207, X60Qx_212.fld_1);
  if  (X60QcanRaise_1) {
    result_39.fld_0 = X60QcanRaise_1;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_225 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_212);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_211);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_210);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_208));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_206));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(neg_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(pos_0);
    exc_0_sysvq0asl = X60QexitExc_225;
    return result_39;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_ask5c81m5 X60Qx_213 = toIndex_7_braz3ue8c(neg_0.fld_1);
  if  (X60Qx_213.fld_0) {
    result_39.fld_0 = X60Qx_213.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_226 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_213));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_212);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_211);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_210);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_208));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_206));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(neg_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(pos_0);
    exc_0_sysvq0asl = X60QexitExc_226;
    return result_39;}
  ;
  X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm X60QconstRefTemp_2 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm){
    .a = {
      X60Qx_213.fld_1}}
  ;
  openArray_0_Iud7g38_ans73xenm X60Qx_214 = toOpenArray_0_Injszpv1_ans73xenm((&X60QconstRefTemp_2));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_ask5c81m5 X60Qx_215 = toIndex_7_braz3ue8c(neg_0.fld_1);
  if  (X60Qx_215.fld_0) {
    result_39.fld_0 = X60Qx_215.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_227 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_215));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_213));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_212);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_211);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_210);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_208));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_206));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(neg_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(pos_0);
    exc_0_sysvq0asl = X60QexitExc_227;
    return result_39;}
  ;
  X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm X60QconstRefTemp_3 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm){
    .a = {
      X60Qx_215.fld_1}}
  ;
  openArray_0_Iud7g38_ans73xenm X60Qx_216 = toOpenArray_0_Injszpv1_ans73xenm((&X60QconstRefTemp_3));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_217 = index_0_braz3ue8c(x_2, X60Qx_216);
  if  (X60Qx_217.fld_0) {
    result_39.fld_0 = X60Qx_217.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_228 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_217);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_215));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_213));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_212);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_211);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_210);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_208));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_206));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(neg_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(pos_0);
    exc_0_sysvq0asl = X60QexitExc_228;
    return result_39;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_218 = minusQ_7_opeox9hqg(X60Qx_217.fld_1);
  if  (X60Qx_218.fld_0) {
    result_39.fld_0 = X60Qx_218.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_229 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_218);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_217);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_215));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_213));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_212);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_211);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_210);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_208));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_206));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(neg_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(pos_0);
    exc_0_sysvq0asl = X60QexitExc_229;
    return result_39;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_219 = exp_0_funtz6gny(X60Qx_218.fld_1);
  if  (X60Qx_219.fld_0) {
    result_39.fld_0 = X60Qx_219.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_230 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_219);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_218);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_217);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_215));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_213));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_212);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_211);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_210);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_208));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_206));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(neg_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(pos_0);
    exc_0_sysvq0asl = X60QexitExc_230;
    return result_39;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_106 = X60Qx_219.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60Qx_219.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_220 = minusQ_4_opeox9hqg(IL64(1), X60Qtmp_106);
  if  (X60Qx_220.fld_0) {
    result_39.fld_0 = X60Qx_220.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_231 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_220);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_219);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_218);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_217);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_215));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_213));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_212);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_211);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_210);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_208));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_206));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(neg_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(pos_0);
    exc_0_sysvq0asl = X60QexitExc_231;
    return result_39;}
  ;
  ErrorCode_0_sysvq0asl X60QcanRaise_2 = assign_0_braz3ue8c(result_39.fld_1, X60Qx_214, X60Qx_220.fld_1);
  if  (X60QcanRaise_2) {
    result_39.fld_0 = X60QcanRaise_2;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_232 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_220);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_219);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_218);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_217);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_215));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_213));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_212);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_211);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_210);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_208));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_206));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(neg_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(pos_0);
    exc_0_sysvq0asl = X60QexitExc_232;
    return result_39;}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_233 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_220);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_219);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_218);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_217);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_215));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_213));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_212);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_211);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_210);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_208));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_206));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(neg_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(pos_0);
  exc_0_sysvq0asl = X60QexitExc_233;
  return result_39;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm twoBranchesRecorded_0_for7lxic31(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_3){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_40;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&result_40));
  result_40.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_221 = leQ_4_opeox9hqg(IL64(0), x_3);
  if  (X60Qx_221.fld_0) {
    result_40.fld_0 = X60Qx_221.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_234 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_221);
    exc_0_sysvq0asl = X60QexitExc_234;
    return result_40;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_222 = exp_0_funtz6gny(x_3);
  if  (X60Qx_222.fld_0) {
    result_40.fld_0 = X60Qx_222.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_235 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_222);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_221);
    exc_0_sysvq0asl = X60QexitExc_235;
    return result_40;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_107 = X60Qx_222.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60Qx_222.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_223 = minusQ_2_opeox9hqg(X60Qtmp_107, IL64(1));
  if  (X60Qx_223.fld_0) {
    result_40.fld_0 = X60Qx_223.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_236 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_223);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_222);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_221);
    exc_0_sysvq0asl = X60QexitExc_236;
    return result_40;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_224 = minusQ_7_opeox9hqg(x_3);
  if  (X60Qx_224.fld_0) {
    result_40.fld_0 = X60Qx_224.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_237 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_224);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_223);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_222);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_221);
    exc_0_sysvq0asl = X60QexitExc_237;
    return result_40;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_225 = exp_0_funtz6gny(X60Qx_224.fld_1);
  if  (X60Qx_225.fld_0) {
    result_40.fld_0 = X60Qx_225.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_238 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_225);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_224);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_223);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_222);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_221);
    exc_0_sysvq0asl = X60QexitExc_238;
    return result_40;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_108 = X60Qx_225.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60Qx_225.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_226 = minusQ_4_opeox9hqg(IL64(1), X60Qtmp_108);
  if  (X60Qx_226.fld_0) {
    result_40.fld_0 = X60Qx_226.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_239 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_226);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_225);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_224);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_223);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_222);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_221);
    exc_0_sysvq0asl = X60QexitExc_239;
    return result_40;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = where_0_funtz6gny(X60Qx_221.fld_1, X60Qx_223.fld_1, X60Qx_226.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_40.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_240 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_226);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_225);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_224);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_223);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_222);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_221);
    exc_0_sysvq0asl = X60QexitExc_240;
    return result_40;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_109 = (&result_40.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_109));
  (*X60Qlhs_109) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_241 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_226);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_225);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_224);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_223);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_222);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_221);
  exc_0_sysvq0asl = X60QexitExc_241;
  return result_40;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm meanOfFinite_0_for7lxic31(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_4){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_41;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&result_41));
  result_41.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_227 = isfinite_0_funtz6gny(x_4);
  if  (X60Qx_227.fld_0) {
    result_41.fld_0 = X60Qx_227.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_242 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_227);
    exc_0_sysvq0asl = X60QexitExc_242;
    return result_41;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_ask5c81m5 X60Qx_228 = toIndex_7_braz3ue8c(X60Qx_227.fld_1);
  if  (X60Qx_228.fld_0) {
    result_41.fld_0 = X60Qx_228.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_243 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_228));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_227);
    exc_0_sysvq0asl = X60QexitExc_243;
    return result_41;}
  ;
  X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm X60QconstRefTemp_0 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm){
    .a = {
      X60Qx_228.fld_1}}
  ;
  openArray_0_Iud7g38_ans73xenm X60Qx_229 = toOpenArray_0_Injszpv1_ans73xenm((&X60QconstRefTemp_0));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_230 = index_0_braz3ue8c(x_4, X60Qx_229);
  if  (X60Qx_230.fld_0) {
    result_41.fld_0 = X60Qx_230.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_244 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_230);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_228));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_227);
    exc_0_sysvq0asl = X60QexitExc_244;
    return result_41;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = mean_0_funtz6gny(X60Qx_230.fld_1, NIM_FALSE);
  if  (X60QcanRaise_0.fld_0) {
    result_41.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_245 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_230);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_228));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_227);
    exc_0_sysvq0asl = X60QexitExc_245;
    return result_41;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_110 = (&result_41.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_110));
  (*X60Qlhs_110) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_246 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_230);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_228));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_227);
  exc_0_sysvq0asl = X60QexitExc_246;
  return result_41;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm meanOfFiniteRecorded_0_for7lxic31(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_5){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_42;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&result_42));
  result_42.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm ok_0 = isfinite_0_funtz6gny(x_5);
  if  (ok_0.fld_0) {
    result_42.fld_0 = ok_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_247 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(ok_0);
    exc_0_sysvq0asl = X60QexitExc_247;
    return result_42;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_231 = zerosLike_0_funtz6gny(x_5);
  if  (X60Qx_231.fld_0) {
    result_42.fld_0 = X60Qx_231.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_248 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_231);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(ok_0);
    exc_0_sysvq0asl = X60QexitExc_248;
    return result_42;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_232 = where_0_funtz6gny(ok_0.fld_1, x_5, X60Qx_231.fld_1);
  if  (X60Qx_232.fld_0) {
    result_42.fld_0 = X60Qx_232.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_249 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_232);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_231);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(ok_0);
    exc_0_sysvq0asl = X60QexitExc_249;
    return result_42;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_233 = sum_0_funtz6gny(X60Qx_232.fld_1, NIM_FALSE);
  if  (X60Qx_233.fld_0) {
    result_42.fld_0 = X60Qx_233.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_250 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_233);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_232);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_231);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(ok_0);
    exc_0_sysvq0asl = X60QexitExc_250;
    return result_42;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_234 = countNonzero_0_funtz6gny(ok_0.fld_1, NIM_FALSE);
  if  (X60Qx_234.fld_0) {
    result_42.fld_0 = X60Qx_234.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_251 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_234);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_233);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_232);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_231);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(ok_0);
    exc_0_sysvq0asl = X60QexitExc_251;
    return result_42;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_111 = X60Qx_233.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60Qx_233.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_112 = X60Qx_234.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60Qx_234.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = slashQ_0_opeox9hqg(X60Qtmp_111, X60Qtmp_112);
  if  (X60QcanRaise_0.fld_0) {
    result_42.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_252 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_234);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_233);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_232);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_231);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(ok_0);
    exc_0_sysvq0asl = X60QexitExc_252;
    return result_42;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_113 = (&result_42.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_113));
  (*X60Qlhs_113) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_253 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_234);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_233);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_232);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_231);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(ok_0);
  exc_0_sysvq0asl = X60QexitExc_253;
  return result_42;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm classMean_0_for7lxic31(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X_13, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* y_9){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_43;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&result_43));
  result_43.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_235 = eqQ_2_opeox9hqg(y_9, IL64(1));
  if  (X60Qx_235.fld_0) {
    result_43.fld_0 = X60Qx_235.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_254 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_235);
    exc_0_sysvq0asl = X60QexitExc_254;
    return result_43;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_ask5c81m5 X60Qx_236 = toIndex_7_braz3ue8c(X60Qx_235.fld_1);
  if  (X60Qx_236.fld_0) {
    result_43.fld_0 = X60Qx_236.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_255 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_236));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_235);
    exc_0_sysvq0asl = X60QexitExc_255;
    return result_43;}
  ;
  X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm X60QconstRefTemp_0 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm){
    .a = {
      X60Qx_236.fld_1}}
  ;
  openArray_0_Iud7g38_ans73xenm X60Qx_237 = toOpenArray_0_Injszpv1_ans73xenm((&X60QconstRefTemp_0));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_238 = index_0_braz3ue8c(X_13, X60Qx_237);
  if  (X60Qx_238.fld_0) {
    result_43.fld_0 = X60Qx_238.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_256 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_238);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_236));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_235);
    exc_0_sysvq0asl = X60QexitExc_256;
    return result_43;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = mean_1_funtz6gny(X60Qx_238.fld_1, IL64(0), NIM_FALSE);
  if  (X60QcanRaise_0.fld_0) {
    result_43.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_257 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_238);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_236));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_235);
    exc_0_sysvq0asl = X60QexitExc_257;
    return result_43;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_114 = (&result_43.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_114));
  (*X60Qlhs_114) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_258 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_238);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_236));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_235);
  exc_0_sysvq0asl = X60QexitExc_258;
  return result_43;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm binsInUse_0_for7lxic31(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* hits_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* total_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_44;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&result_44));
  result_44.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_239 = eqQ_2_opeox9hqg(total_0, IL64(0));
  if  (X60Qx_239.fld_0) {
    result_44.fld_0 = X60Qx_239.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_259 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_239);
    exc_0_sysvq0asl = X60QexitExc_259;
    return result_44;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm used_0 = not_0_opeox9hqg(X60Qx_239.fld_1);
  if  (used_0.fld_0) {
    result_44.fld_0 = used_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_260 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(used_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_239);
    exc_0_sysvq0asl = X60QexitExc_260;
    return result_44;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_ask5c81m5 X60Qx_240 = toIndex_7_braz3ue8c(used_0.fld_1);
  if  (X60Qx_240.fld_0) {
    result_44.fld_0 = X60Qx_240.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_261 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_240));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(used_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_239);
    exc_0_sysvq0asl = X60QexitExc_261;
    return result_44;}
  ;
  X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm X60QconstRefTemp_0 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm){
    .a = {
      X60Qx_240.fld_1}}
  ;
  openArray_0_Iud7g38_ans73xenm X60Qx_241 = toOpenArray_0_Injszpv1_ans73xenm((&X60QconstRefTemp_0));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_242 = index_0_braz3ue8c(hits_0, X60Qx_241);
  if  (X60Qx_242.fld_0) {
    result_44.fld_0 = X60Qx_242.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_262 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_242);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_240));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(used_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_239);
    exc_0_sysvq0asl = X60QexitExc_262;
    return result_44;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_ask5c81m5 X60Qx_243 = toIndex_7_braz3ue8c(used_0.fld_1);
  if  (X60Qx_243.fld_0) {
    result_44.fld_0 = X60Qx_243.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_263 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_243));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_242);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_240));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(used_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_239);
    exc_0_sysvq0asl = X60QexitExc_263;
    return result_44;}
  ;
  X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm X60QconstRefTemp_1 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm){
    .a = {
      X60Qx_243.fld_1}}
  ;
  openArray_0_Iud7g38_ans73xenm X60Qx_244 = toOpenArray_0_Injszpv1_ans73xenm((&X60QconstRefTemp_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_245 = index_0_braz3ue8c(total_0, X60Qx_244);
  if  (X60Qx_245.fld_0) {
    result_44.fld_0 = X60Qx_245.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_264 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_245);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_243));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_242);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_240));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(used_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_239);
    exc_0_sysvq0asl = X60QexitExc_264;
    return result_44;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_115 = X60Qx_242.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60Qx_242.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_116 = X60Qx_245.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60Qx_245.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = slashQ_0_opeox9hqg(X60Qtmp_115, X60Qtmp_116);
  if  (X60QcanRaise_0.fld_0) {
    result_44.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_265 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_245);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_243));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_242);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_240));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(used_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_239);
    exc_0_sysvq0asl = X60QexitExc_265;
    return result_44;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_117 = (&result_44.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_117));
  (*X60Qlhs_117) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_266 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_245);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_243));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_242);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_240));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(used_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_239);
  exc_0_sysvq0asl = X60QexitExc_266;
  return result_44;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm dropNullSpace_0_for7lxic31(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* V_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* w_4){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_45;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&result_45));
  result_45.fld_0 = IL64(0);
  Index_0_braz3ue8c X60Qx_246 = specialIndex_0_braz3ue8c(IL64(2));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_247 = ltQ_4_opeox9hqg(IL64(0), w_4);
  if  (X60Qx_247.fld_0) {
    result_45.fld_0 = X60Qx_247.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_267 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_247);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_246));
    exc_0_sysvq0asl = X60QexitExc_267;
    return result_45;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_ask5c81m5 X60Qx_248 = toIndex_7_braz3ue8c(X60Qx_247.fld_1);
  if  (X60Qx_248.fld_0) {
    result_45.fld_0 = X60Qx_248.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_268 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_248));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_247);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_246));
    exc_0_sysvq0asl = X60QexitExc_268;
    return result_45;}
  ;
  X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm X60QconstRefTemp_0 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm){
    .a = {
      X60Qx_246, X60Qx_248.fld_1}}
  ;
  openArray_0_Iud7g38_ans73xenm X60Qx_249 = toOpenArray_0_Ipcspu61_ans73xenm((&X60QconstRefTemp_0));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = index_0_braz3ue8c(V_0, X60Qx_249);
  if  (X60QcanRaise_0.fld_0) {
    result_45.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_269 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_248));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_247);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_246));
    exc_0_sysvq0asl = X60QexitExc_269;
    return result_45;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_118 = (&result_45.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_118));
  (*X60Qlhs_118) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_270 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_248));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_247);
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_246));
  exc_0_sysvq0asl = X60QexitExc_270;
  return result_45;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm sortEigenvectors_0_for7lxic31(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* V_1, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* w_5){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_46;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&result_46));
  result_46.fld_0 = IL64(0);
  Index_0_braz3ue8c X60Qx_250 = specialIndex_0_braz3ue8c(IL64(2));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_251 = argsort_0_bachjlq201(w_5, IL64(-1), NIM_FALSE, NIM_TRUE);
  if  (X60Qx_251.fld_0) {
    result_46.fld_0 = X60Qx_251.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_271 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_251);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_250));
    exc_0_sysvq0asl = X60QexitExc_271;
    return result_46;}
  ;
  Index_0_braz3ue8c X60Qx_252 = specialIndex_0_braz3ue8c(IL64(2));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_ask5c81m5 X60Qx_253 = stepped_0_braz3ue8c((&X60Qx_252), IL64(-1));
  if  (X60Qx_253.fld_0) {
    result_46.fld_0 = X60Qx_253.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_272 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_253));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_252));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_251);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_250));
    exc_0_sysvq0asl = X60QexitExc_272;
    return result_46;}
  ;
  X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm X60QconstRefTemp_0 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm){
    .a = {
      X60Qx_253.fld_1}}
  ;
  openArray_0_Iud7g38_ans73xenm X60Qx_254 = toOpenArray_0_Injszpv1_ans73xenm((&X60QconstRefTemp_0));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_255 = index_0_braz3ue8c(X60Qx_251.fld_1, X60Qx_254);
  if  (X60Qx_255.fld_0) {
    result_46.fld_0 = X60Qx_255.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_273 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_255);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_253));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_252));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_251);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_250));
    exc_0_sysvq0asl = X60QexitExc_273;
    return result_46;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_ask5c81m5 X60Qx_256 = toIndex_7_braz3ue8c(X60Qx_255.fld_1);
  if  (X60Qx_256.fld_0) {
    result_46.fld_0 = X60Qx_256.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_274 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_256));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_255);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_253));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_252));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_251);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_250));
    exc_0_sysvq0asl = X60QexitExc_274;
    return result_46;}
  ;
  X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm X60QconstRefTemp_1 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm){
    .a = {
      X60Qx_250, X60Qx_256.fld_1}}
  ;
  openArray_0_Iud7g38_ans73xenm X60Qx_257 = toOpenArray_0_Ipcspu61_ans73xenm((&X60QconstRefTemp_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = index_0_braz3ue8c(V_1, X60Qx_257);
  if  (X60QcanRaise_0.fld_0) {
    result_46.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_275 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_256));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_255);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_253));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_252));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_251);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_250));
    exc_0_sysvq0asl = X60QexitExc_275;
    return result_46;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_119 = (&result_46.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_119));
  (*X60Qlhs_119) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_276 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_256));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_255);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_253));
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_252));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_251);
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_250));
  exc_0_sysvq0asl = X60QexitExc_276;
  return result_46;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm decodeLabels_0_for7lxic31(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* classes_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* codes_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_47;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_151 = (&(*(&result_47)).fld_1);
        {
          (*destX60Qh_151) = NIM_NIL;
          returnLabelX60Qh_152: ;}}
      returnLabelX60Qh_150: ;}}
  result_47.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_ask5c81m5 X60Qx_258 = toIndex_7_braz3ue8c(codes_0);
  if  (X60Qx_258.fld_0) {
    result_47.fld_0 = X60Qx_258.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_277 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&(*(&X60Qx_258)).fld_1));
        returnLabelX60Qh_154: ;}}
    exc_0_sysvq0asl = X60QexitExc_277;
    return result_47;}
  ;
  X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm X60QconstRefTemp_0 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm){
    .a = {
      X60Qx_258.fld_1}}
  ;
  openArray_0_Iud7g38_ans73xenm X60Qx_259;
  {
    {
      if  (((NI64)(((NI64)(((NI64)((NI64)IL64(0))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
        {
          X60Qx_259 = (openArray_0_Iud7g38_ans73xenm){
            .a_0 = NIM_NIL, .len_0 = IL64(0)}
          ;}}
      else {
        {
          X60Qx_259 = (openArray_0_Iud7g38_ans73xenm){
            .a_0 = ((Index_0_braz3ue8c*)(&(*(&X60QconstRefTemp_0)))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(0))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
          ;}}
      ;
      returnLabelX60Qh_157: ;}}
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = index_0_braz3ue8c(classes_0, X60Qx_259);
  if  (X60QcanRaise_0.fld_0) {
    result_47.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_278 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_160 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_160) {
              NB8 X60QxX60Qh_161 = arcDec_0_sysvq0asl((&(*destX60Qh_160).r_00));
              if  (X60QxX60Qh_161) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_160).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_160);}
              ;}
            ;
            returnLabelX60Qh_162: ;}}
        returnLabelX60Qh_159: ;}}
    {
      {
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&(*(&X60Qx_258)).fld_1));
        returnLabelX60Qh_164: ;}}
    exc_0_sysvq0asl = X60QexitExc_278;
    return result_47;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_120 = (&result_47.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_165 = (*X60Qlhs_120);
    {
      if  (destX60Qh_165) {
        NB8 X60QxX60Qh_166 = arcDec_0_sysvq0asl((&(*destX60Qh_165).r_00));
        if  (X60QxX60Qh_166) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_165).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_165);}
        ;}
      ;
      returnLabelX60Qh_167: ;}}
  (*X60Qlhs_120) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_168 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_168) = NIM_NIL;
      returnLabelX60Qh_169: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_279 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_172 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_172) {
            NB8 X60QxX60Qh_173 = arcDec_0_sysvq0asl((&(*destX60Qh_172).r_00));
            if  (X60QxX60Qh_173) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_172).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_172);}
            ;}
          ;
          returnLabelX60Qh_174: ;}}
      returnLabelX60Qh_171: ;}}
  {
    {
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&(*(&X60Qx_258)).fld_1));
      returnLabelX60Qh_176: ;}}
  exc_0_sysvq0asl = X60QexitExc_279;
  return result_47;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm someColumns_0_for7lxic31(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X_14){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_48;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&result_48));
  result_48.fld_0 = IL64(0);
  Index_0_braz3ue8c X60Qx_260 = specialIndex_0_braz3ue8c(IL64(2));
  seq_0_Iotb7mc_alg6wab0a X60Qx_261 = atQ_0_Igs0bam1_ans73xenm((X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
    .a = {
      IL64(2), IL64(0)}}
  );
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_262 = toOpenArray_1_I0f1kd4_ans73xenm((&X60Qx_261));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_ask5c81m5 X60Qx_263 = toIndex_8_braz3ue8c(X60Qx_262);
  if  (X60Qx_263.fld_0) {
    result_48.fld_0 = X60Qx_263.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_280 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_263));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_261);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_260));
    exc_0_sysvq0asl = X60QexitExc_280;
    return result_48;}
  ;
  X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm X60QconstRefTemp_0 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm){
    .a = {
      X60Qx_260, X60Qx_263.fld_1}}
  ;
  openArray_0_Iud7g38_ans73xenm X60Qx_264 = toOpenArray_0_Ipcspu61_ans73xenm((&X60QconstRefTemp_0));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = index_0_braz3ue8c(X_14, X60Qx_264);
  if  (X60QcanRaise_0.fld_0) {
    result_48.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_281 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_263));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_261);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_260));
    exc_0_sysvq0asl = X60QexitExc_281;
    return result_48;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_121 = (&result_48.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_121));
  (*X60Qlhs_121) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_282 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_263));
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_261);
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_260));
  exc_0_sysvq0asl = X60QexitExc_282;
  return result_48;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm marginalCovariance_0_for7lxic31(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* C_1, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dims_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_50;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&result_50));
  result_50.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_ask5c81m5 X60Qx_265 = toIndex_7_braz3ue8c(dims_0);
  if  (X60Qx_265.fld_0) {
    result_50.fld_0 = X60Qx_265.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_283 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_265));
    exc_0_sysvq0asl = X60QexitExc_283;
    return result_50;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_ask5c81m5 X60Qx_266 = toIndex_7_braz3ue8c(dims_0);
  if  (X60Qx_266.fld_0) {
    result_50.fld_0 = X60Qx_266.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_284 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_266));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_265));
    exc_0_sysvq0asl = X60QexitExc_284;
    return result_50;}
  ;
  X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm X60QconstRefTemp_0 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm){
    .a = {
      X60Qx_265.fld_1, X60Qx_266.fld_1}}
  ;
  openArray_0_Iud7g38_ans73xenm X60Qx_267 = toOpenArray_0_Ipcspu61_ans73xenm((&X60QconstRefTemp_0));
  seq_0_Ibk2mnh_ask5c81m5 X60Qx_268 = inBlock_0_braz3ue8c(X60Qx_267);
  openArray_0_Iud7g38_ans73xenm X60Qx_269 = toOpenArray_1_I0nobbw_ask5c81m5((&X60Qx_268));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = index_0_braz3ue8c(C_1, X60Qx_269);
  if  (X60QcanRaise_0.fld_0) {
    result_50.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_285 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
    eQdestroy_1_I6ixxdt1_ask5c81m5(X60Qx_268);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_266));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_265));
    exc_0_sysvq0asl = X60QexitExc_285;
    return result_50;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_122 = (&result_50.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_122));
  (*X60Qlhs_122) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_286 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
  eQdestroy_1_I6ixxdt1_ask5c81m5(X60Qx_268);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_266));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_265));
  exc_0_sysvq0asl = X60QexitExc_286;
  return result_50;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm crossEntropy_0_for7lxic31(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* P_1, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* y_10){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_52;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&result_52));
  result_52.fld_0 = IL64(0);
  seq_0_Iotb7mc_alg6wab0a X60Qx_270 = shape_0_bachjlq201(P_1);
  NI64* X60Qx_271 = getQ_8_Ii9b88k_ans73xenm((&X60Qx_270), IL64(0));
  Backend_0_dis5o5k5u1 X60Qx_272 = backend_1_bachjlq201(P_1);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm rows_0 = arange_3_funtz6gny((*X60Qx_271), X60Qx_272);
  if  (rows_0.fld_0) {
    result_52.fld_0 = rows_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_287 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(rows_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_270);
    exc_0_sysvq0asl = X60QexitExc_287;
    return result_52;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_ask5c81m5 X60Qx_273 = toIndex_7_braz3ue8c(rows_0.fld_1);
  if  (X60Qx_273.fld_0) {
    result_52.fld_0 = X60Qx_273.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_288 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_273));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(rows_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_270);
    exc_0_sysvq0asl = X60QexitExc_288;
    return result_52;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_ask5c81m5 X60Qx_274 = toIndex_7_braz3ue8c(y_10);
  if  (X60Qx_274.fld_0) {
    result_52.fld_0 = X60Qx_274.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_289 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_274));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_273));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(rows_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_270);
    exc_0_sysvq0asl = X60QexitExc_289;
    return result_52;}
  ;
  X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm X60QconstRefTemp_0 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm){
    .a = {
      X60Qx_273.fld_1, X60Qx_274.fld_1}}
  ;
  openArray_0_Iud7g38_ans73xenm X60Qx_275 = toOpenArray_0_Ipcspu61_ans73xenm((&X60QconstRefTemp_0));
  seq_0_Ibk2mnh_ask5c81m5 X60Qx_276 = inPairs_0_braz3ue8c(X60Qx_275);
  openArray_0_Iud7g38_ans73xenm X60Qx_277 = toOpenArray_1_I0nobbw_ask5c81m5((&X60Qx_276));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_278 = index_0_braz3ue8c(P_1, X60Qx_277);
  if  (X60Qx_278.fld_0) {
    result_52.fld_0 = X60Qx_278.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_290 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_278);
    eQdestroy_1_I6ixxdt1_ask5c81m5(X60Qx_276);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_274));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_273));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(rows_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_270);
    exc_0_sysvq0asl = X60QexitExc_290;
    return result_52;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_279 = log_0_funtz6gny(X60Qx_278.fld_1);
  if  (X60Qx_279.fld_0) {
    result_52.fld_0 = X60Qx_279.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_291 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_279);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_278);
    eQdestroy_1_I6ixxdt1_ask5c81m5(X60Qx_276);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_274));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_273));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(rows_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_270);
    exc_0_sysvq0asl = X60QexitExc_291;
    return result_52;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_280 = mean_0_funtz6gny(X60Qx_279.fld_1, NIM_FALSE);
  if  (X60Qx_280.fld_0) {
    result_52.fld_0 = X60Qx_280.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_292 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_280);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_279);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_278);
    eQdestroy_1_I6ixxdt1_ask5c81m5(X60Qx_276);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_274));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_273));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(rows_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_270);
    exc_0_sysvq0asl = X60QexitExc_292;
    return result_52;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = minusQ_7_opeox9hqg(X60Qx_280.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_52.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_293 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_280);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_279);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_278);
    eQdestroy_1_I6ixxdt1_ask5c81m5(X60Qx_276);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_274));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_273));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(rows_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_270);
    exc_0_sysvq0asl = X60QexitExc_293;
    return result_52;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_123 = (&result_52.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_123));
  (*X60Qlhs_123) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_294 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_280);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_279);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_278);
  eQdestroy_1_I6ixxdt1_ask5c81m5(X60Qx_276);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_274));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_273));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(rows_0);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_270);
  exc_0_sysvq0asl = X60QexitExc_294;
  return result_52;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm responsibilities_0_for7lxic31(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* R_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* y_11){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_53;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&result_53));
  result_53.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = zerosLike_0_funtz6gny(R_0);
  if  (X60QcanRaise_0.fld_0) {
    result_53.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_295 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
    exc_0_sysvq0asl = X60QexitExc_295;
    return result_53;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_124 = (&result_53.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_124));
  (*X60Qlhs_124) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_0.fld_1));
  seq_0_Iotb7mc_alg6wab0a X60Qx_281 = shape_0_bachjlq201(R_0);
  NI64* X60Qx_282 = getQ_8_Ii9b88k_ans73xenm((&X60Qx_281), IL64(0));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_283 = arange_3_funtz6gny((*X60Qx_282), IL64(0));
  if  (X60Qx_283.fld_0) {
    result_53.fld_0 = X60Qx_283.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_296 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_283);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_281);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
    exc_0_sysvq0asl = X60QexitExc_296;
    return result_53;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_ask5c81m5 X60Qx_284 = toIndex_7_braz3ue8c(X60Qx_283.fld_1);
  if  (X60Qx_284.fld_0) {
    result_53.fld_0 = X60Qx_284.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_297 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_284));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_283);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_281);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
    exc_0_sysvq0asl = X60QexitExc_297;
    return result_53;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_ask5c81m5 X60Qx_285 = toIndex_7_braz3ue8c(y_11);
  if  (X60Qx_285.fld_0) {
    result_53.fld_0 = X60Qx_285.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_298 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_285));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_284));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_283);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_281);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
    exc_0_sysvq0asl = X60QexitExc_298;
    return result_53;}
  ;
  X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm X60QconstRefTemp_0 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm){
    .a = {
      X60Qx_284.fld_1, X60Qx_285.fld_1}}
  ;
  openArray_0_Iud7g38_ans73xenm X60Qx_286 = toOpenArray_0_Ipcspu61_ans73xenm((&X60QconstRefTemp_0));
  seq_0_Ibk2mnh_ask5c81m5 X60Qx_287 = inPairs_0_braz3ue8c(X60Qx_286);
  openArray_0_Iud7g38_ans73xenm X60Qx_288 = toOpenArray_1_I0nobbw_ask5c81m5((&X60Qx_287));
  ErrorCode_0_sysvq0asl X60QcanRaise_1 = assign_2_braz3ue8c(result_53.fld_1, X60Qx_288, IL64(1));
  if  (X60QcanRaise_1) {
    result_53.fld_0 = X60QcanRaise_1;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_299 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroy_1_I6ixxdt1_ask5c81m5(X60Qx_287);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_285));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_284));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_283);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_281);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
    exc_0_sysvq0asl = X60QexitExc_299;
    return result_53;}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_300 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroy_1_I6ixxdt1_ask5c81m5(X60Qx_287);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_285));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31((&X60Qx_284));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_283);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_281);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
  exc_0_sysvq0asl = X60QexitExc_300;
  return result_53;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm lastAxisSteps_0_for7lxic31(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* w_6){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_54;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&result_54));
  result_54.fld_0 = IL64(0);
  Index_0_braz3ue8c X60Qx_289 = specialIndex_0_braz3ue8c(IL64(4));
  Index_0_braz3ue8c X60Qx_290 = toIndex_6_braz3ue8c((&X60Qx_289));
  HSlice_0_Ii5kgy01_ans73xenm X60Qx_291 = ___1_It2rgl21_ans73xenm(IL64(1), IL64(1));
  Index_0_braz3ue8c X60Qx_292 = toIndex_3_braz3ue8c(X60Qx_291);
  X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm X60QconstRefTemp_0 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm){
    .a = {
      X60Qx_290, X60Qx_292}}
  ;
  openArray_0_Iud7g38_ans73xenm X60Qx_293 = toOpenArray_0_Ipcspu61_ans73xenm((&X60QconstRefTemp_0));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_294 = index_0_braz3ue8c(w_6, X60Qx_293);
  if  (X60Qx_294.fld_0) {
    result_54.fld_0 = X60Qx_294.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_301 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_294);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_292));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_290));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_289));
    exc_0_sysvq0asl = X60QexitExc_301;
    return result_54;}
  ;
  Index_0_braz3ue8c X60Qx_295 = specialIndex_0_braz3ue8c(IL64(4));
  Index_0_braz3ue8c X60Qx_296 = toIndex_6_braz3ue8c((&X60Qx_295));
  HSlice_0_Ii5kgy01_ans73xenm X60Qx_297 = ___1_It2rgl21_ans73xenm(IL64(0), IL64(2));
  Index_0_braz3ue8c X60Qx_298 = toIndex_3_braz3ue8c(X60Qx_297);
  X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm X60QconstRefTemp_1 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm){
    .a = {
      X60Qx_296, X60Qx_298}}
  ;
  openArray_0_Iud7g38_ans73xenm X60Qx_299 = toOpenArray_0_Ipcspu61_ans73xenm((&X60QconstRefTemp_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_300 = index_0_braz3ue8c(w_6, X60Qx_299);
  if  (X60Qx_300.fld_0) {
    result_54.fld_0 = X60Qx_300.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_302 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_300);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_298));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_296));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_295));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_294);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_292));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_290));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_289));
    exc_0_sysvq0asl = X60QexitExc_302;
    return result_54;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_125 = X60Qx_294.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60Qx_294.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_126 = X60Qx_300.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60Qx_300.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = minusQ_0_opeox9hqg(X60Qtmp_125, X60Qtmp_126);
  if  (X60QcanRaise_0.fld_0) {
    result_54.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_303 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_300);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_298));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_296));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_295));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_294);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_292));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_290));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_289));
    exc_0_sysvq0asl = X60QexitExc_303;
    return result_54;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_127 = (&result_54.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_127));
  (*X60Qlhs_127) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_304 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_300);
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_298));
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_296));
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_295));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_294);
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_292));
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_290));
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_289));
  exc_0_sysvq0asl = X60QexitExc_304;
  return result_54;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm columnsOfPoints_0_for7lxic31(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_6){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_55;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&result_55));
  result_55.fld_0 = IL64(0);
  Index_0_braz3ue8c X60Qx_301 = specialIndex_0_braz3ue8c(IL64(4));
  Index_0_braz3ue8c X60Qx_302 = toIndex_6_braz3ue8c((&X60Qx_301));
  Index_0_braz3ue8c X60Qx_303 = specialIndex_0_braz3ue8c(IL64(3));
  Index_0_braz3ue8c X60Qx_304 = toIndex_6_braz3ue8c((&X60Qx_303));
  X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm X60QconstRefTemp_0 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm){
    .a = {
      X60Qx_302, X60Qx_304}}
  ;
  openArray_0_Iud7g38_ans73xenm X60Qx_305 = toOpenArray_0_Ipcspu61_ans73xenm((&X60QconstRefTemp_0));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_306 = index_0_braz3ue8c(x_6, X60Qx_305);
  if  (X60Qx_306.fld_0) {
    result_55.fld_0 = X60Qx_306.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_305 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_306);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_304));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_303));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_302));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_301));
    exc_0_sysvq0asl = X60QexitExc_305;
    return result_55;}
  ;
  X60Qt_0_IAarrayAfS64ZS2_ask5c81m5 X60QconstRefTemp_1 = (X60Qt_0_IAarrayAfS64ZS2_ask5c81m5){
    .a = {
      1.0, 10.0}}
  ;
  openArray_0_I8jqt5c1_ask5c81m5 X60Qx_307 = toOpenArray_0_I4t9o4d_ask5c81m5((&X60QconstRefTemp_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_308 = asarray_2_I1fyjng_ask5c81m5(X60Qx_307, x_6);
  if  (X60Qx_308.fld_0) {
    result_55.fld_0 = X60Qx_308.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_306 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_308);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_306);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_304));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_303));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_302));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_301));
    exc_0_sysvq0asl = X60QexitExc_306;
    return result_55;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_128 = X60Qx_306.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60Qx_306.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_129 = X60Qx_308.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60Qx_308.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = starQ_0_opeox9hqg(X60Qtmp_128, X60Qtmp_129);
  if  (X60QcanRaise_0.fld_0) {
    result_55.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_307 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_308);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_306);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_304));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_303));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_302));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_301));
    exc_0_sysvq0asl = X60QexitExc_307;
    return result_55;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_130 = (&result_55.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_130));
  (*X60Qlhs_130) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_308 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_308);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_306);
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_304));
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_303));
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_302));
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_301));
  exc_0_sysvq0asl = X60QexitExc_308;
  return result_55;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm analyticSignal_0_for7lxic31(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* Xf_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_57;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&result_57));
  result_57.fld_0 = IL64(0);
  seq_0_Iotb7mc_alg6wab0a X60Qx_309 = shape_0_bachjlq201(Xf_0);
  NI64 X60Qx_310 = ndim_0_funtz6gny(Xf_0);
  NI64* X60Qx_311 = getQ_8_Ii9b88k_ans73xenm((&X60Qx_309), ((NI64)(X60Qx_310 - IL64(1))));
  NI64 n_2 = (*X60Qx_311);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = copy_0_bachjlq201(Xf_0);
  if  (X60QcanRaise_0.fld_0) {
    result_57.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_309 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_309);
    exc_0_sysvq0asl = X60QexitExc_309;
    return result_57;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_131 = (&result_57.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_131));
  (*X60Qlhs_131) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_0.fld_1));
  Index_0_braz3ue8c X60Qx_312 = specialIndex_0_braz3ue8c(IL64(4));
  Index_0_braz3ue8c X60Qx_313 = toIndex_6_braz3ue8c((&X60Qx_312));
  HSlice_0_I6e0t4q1_ans73xenm X60Qx_314 = ___1_If4noih_ans73xenm(IL64(1), ((NI64)(((NI64)(n_2 / IL64(2))) - IL64(1))));
  Index_0_braz3ue8c X60Qx_315 = toIndex_2_braz3ue8c(X60Qx_314);
  X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm X60QconstRefTemp_0 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm){
    .a = {
      X60Qx_313, X60Qx_315}}
  ;
  openArray_0_Iud7g38_ans73xenm X60Qx_316 = toOpenArray_0_Ipcspu61_ans73xenm((&X60QconstRefTemp_0));
  ErrorCode_0_sysvq0asl X60QcanRaise_1 = updatePart_1_opeox9hqg(IL64(2), result_57.fld_1, X60Qx_316, 2.0);
  if  (X60QcanRaise_1) {
    result_57.fld_0 = X60QcanRaise_1;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_310 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_315));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_313));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_312));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_309);
    exc_0_sysvq0asl = X60QexitExc_310;
    return result_57;}
  ;
  Index_0_braz3ue8c X60Qx_317 = specialIndex_0_braz3ue8c(IL64(4));
  Index_0_braz3ue8c X60Qx_318 = toIndex_6_braz3ue8c((&X60Qx_317));
  HSlice_0_Ii5kgy01_ans73xenm X60Qx_319 = ___1_It2rgl21_ans73xenm(((NI64)(((NI64)(n_2 / IL64(2))) + IL64(1))), IL64(1));
  Index_0_braz3ue8c X60Qx_320 = toIndex_3_braz3ue8c(X60Qx_319);
  X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm X60QconstRefTemp_1 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm){
    .a = {
      X60Qx_318, X60Qx_320}}
  ;
  openArray_0_Iud7g38_ans73xenm X60Qx_321 = toOpenArray_0_Ipcspu61_ans73xenm((&X60QconstRefTemp_1));
  ErrorCode_0_sysvq0asl X60QcanRaise_2 = assign_1_braz3ue8c(result_57.fld_1, X60Qx_321, 0.0);
  if  (X60QcanRaise_2) {
    result_57.fld_0 = X60QcanRaise_2;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_311 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_320));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_318));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_317));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_315));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_313));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_312));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_309);
    exc_0_sysvq0asl = X60QexitExc_311;
    return result_57;}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_312 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_320));
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_318));
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_317));
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_315));
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_313));
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_312));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_309);
  exc_0_sysvq0asl = X60QexitExc_312;
  return result_57;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm lowPass_0_for7lxic31(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* w_7){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_58;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&result_58));
  result_58.fld_0 = IL64(0);
  Complex_0_Ilfacl51_ask5c81m5 X60Qx_322 = X27Qj_0_comvc20t91((string_0_sysvq0asl){
    .bytes_0 = 12545ull, .more_0 = NIM_NIL}
  );
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm s_3 = starQ_6_opeox9hqg(X60Qx_322, w_7);
  if  (s_3.fld_0) {
    result_58.fld_0 = s_3.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_313 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(s_3);
    exc_0_sysvq0asl = X60QexitExc_313;
    return result_58;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_132 = s_3.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&s_3.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_323 = plusQ_4_opeox9hqg(IL64(1), X60Qtmp_132);
  if  (X60Qx_323.fld_0) {
    result_58.fld_0 = X60Qx_323.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_314 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_323);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(s_3);
    exc_0_sysvq0asl = X60QexitExc_314;
    return result_58;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_133 = X60Qx_323.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60Qx_323.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_324 = slashQ_4_opeox9hqg(IL64(1), X60Qtmp_133);
  if  (X60Qx_324.fld_0) {
    result_58.fld_0 = X60Qx_324.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_315 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_324);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_323);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(s_3);
    exc_0_sysvq0asl = X60QexitExc_315;
    return result_58;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = abs_0_funtz6gny(X60Qx_324.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_58.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_316 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_324);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_323);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(s_3);
    exc_0_sysvq0asl = X60QexitExc_316;
    return result_58;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_134 = (&result_58.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_134));
  (*X60Qlhs_134) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_317 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_324);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_323);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(s_3);
  exc_0_sysvq0asl = X60QexitExc_317;
  return result_58;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm rootsOfUnity_0_for7lxic31(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* n_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_59;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&result_59));
  result_59.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 X60Qx_325 = toInt_0_funtz6gny(n_0);
  if  (X60Qx_325.fld_0) {
    result_59.fld_0 = X60Qx_325.fld_0;
    return result_59;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm k_0 = arange_5_funtz6gny(X60Qx_325.fld_1, n_0);
  if  (k_0.fld_0) {
    result_59.fld_0 = k_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_318 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(k_0);
    exc_0_sysvq0asl = X60QexitExc_318;
    return result_59;}
  ;
  Complex_0_Ilfacl51_ask5c81m5 X60Qx_326 = X27Qj_0_comvc20t91((string_0_sysvq0asl){
    .bytes_0 = 12801ull, .more_0 = NIM_NIL}
  );
  Complex_0_Ilfacl51_ask5c81m5 X60Qx_327 = starQ_1_comvc20t91(X60Qx_326, 3.141592653589793);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_328 = starQ_6_opeox9hqg(X60Qx_327, k_0.fld_1);
  if  (X60Qx_328.fld_0) {
    result_59.fld_0 = X60Qx_328.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_319 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_328);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(k_0);
    exc_0_sysvq0asl = X60QexitExc_319;
    return result_59;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_135 = X60Qx_328.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60Qx_328.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_40 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(n_0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_329 = slashQ_0_opeox9hqg(X60Qtmp_135, X60Qxc_40);
  if  (X60Qx_329.fld_0) {
    result_59.fld_0 = X60Qx_329.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_320 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_329);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_328);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(k_0);
    exc_0_sysvq0asl = X60QexitExc_320;
    return result_59;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = exp_0_funtz6gny(X60Qx_329.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_59.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_321 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_329);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_328);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(k_0);
    exc_0_sysvq0asl = X60QexitExc_321;
    return result_59;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_136 = (&result_59.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_136));
  (*X60Qlhs_136) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_322 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_329);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_328);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(k_0);
  exc_0_sysvq0asl = X60QexitExc_322;
  return result_59;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm fourierByDefinition_0_for7lxic31(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_7){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_60;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&result_60));
  result_60.fld_0 = IL64(0);
  NI64 X60Qx_330 = size_0_funtz6gny(x_7);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm n_3 = arange_5_funtz6gny(X60Qx_330, x_7);
  if  (n_3.fld_0) {
    result_60.fld_0 = n_3.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_323 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(n_3);
    exc_0_sysvq0asl = X60QexitExc_323;
    return result_60;}
  ;
  Complex_0_Ilfacl51_ask5c81m5 X60Qx_331 = X27Qj_0_comvc20t91((string_0_sysvq0asl){
    .bytes_0 = 3288322ull, .more_0 = NIM_NIL}
  );
  Complex_0_Ilfacl51_ask5c81m5 X60Qx_332 = starQ_1_comvc20t91(X60Qx_331, 3.141592653589793);
  Index_0_braz3ue8c X60Qx_333 = specialIndex_0_braz3ue8c(IL64(2));
  Index_0_braz3ue8c X60Qx_334 = specialIndex_0_braz3ue8c(IL64(3));
  Index_0_braz3ue8c X60Qx_335 = toIndex_6_braz3ue8c((&X60Qx_334));
  X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm X60QconstRefTemp_0 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm){
    .a = {
      X60Qx_333, X60Qx_335}}
  ;
  openArray_0_Iud7g38_ans73xenm X60Qx_336 = toOpenArray_0_Ipcspu61_ans73xenm((&X60QconstRefTemp_0));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_337 = index_0_braz3ue8c(n_3.fld_1, X60Qx_336);
  if  (X60Qx_337.fld_0) {
    result_60.fld_0 = X60Qx_337.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_324 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_337);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_335));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_334));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_333));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(n_3);
    exc_0_sysvq0asl = X60QexitExc_324;
    return result_60;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_137 = X60Qx_337.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60Qx_337.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_138 = n_3.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&n_3.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_338 = starQ_0_opeox9hqg(X60Qtmp_137, X60Qtmp_138);
  if  (X60Qx_338.fld_0) {
    result_60.fld_0 = X60Qx_338.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_325 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_338);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_337);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_335));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_334));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_333));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(n_3);
    exc_0_sysvq0asl = X60QexitExc_325;
    return result_60;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_339 = starQ_6_opeox9hqg(X60Qx_332, X60Qx_338.fld_1);
  if  (X60Qx_339.fld_0) {
    result_60.fld_0 = X60Qx_339.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_326 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_339);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_338);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_337);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_335));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_334));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_333));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(n_3);
    exc_0_sysvq0asl = X60QexitExc_326;
    return result_60;}
  ;
  NI64 X60Qx_340 = size_0_funtz6gny(x_7);
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_139 = X60Qx_339.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60Qx_339.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_341 = slashQ_2_opeox9hqg(X60Qtmp_139, X60Qx_340);
  if  (X60Qx_341.fld_0) {
    result_60.fld_0 = X60Qx_341.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_327 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_341);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_339);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_338);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_337);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_335));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_334));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_333));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(n_3);
    exc_0_sysvq0asl = X60QexitExc_327;
    return result_60;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm turns_0 = exp_0_funtz6gny(X60Qx_341.fld_1);
  if  (turns_0.fld_0) {
    result_60.fld_0 = turns_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_328 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(turns_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_341);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_339);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_338);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_337);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_335));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_334));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_333));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(n_3);
    exc_0_sysvq0asl = X60QexitExc_328;
    return result_60;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_140 = turns_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&turns_0.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_41 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(x_7);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_342 = starQ_0_opeox9hqg(X60Qtmp_140, X60Qxc_41);
  if  (X60Qx_342.fld_0) {
    result_60.fld_0 = X60Qx_342.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_329 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_342);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(turns_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_341);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_339);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_338);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_337);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_335));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_334));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_333));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(n_3);
    exc_0_sysvq0asl = X60QexitExc_329;
    return result_60;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = sum_1_funtz6gny(X60Qx_342.fld_1, IL64(1), NIM_FALSE);
  if  (X60QcanRaise_0.fld_0) {
    result_60.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_330 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_342);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(turns_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_341);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_339);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_338);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_337);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_335));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_334));
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_333));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(n_3);
    exc_0_sysvq0asl = X60QexitExc_330;
    return result_60;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_141 = (&result_60.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_141));
  (*X60Qlhs_141) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_331 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_342);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(turns_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_341);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_339);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_338);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_337);
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_335));
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_334));
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_333));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(n_3);
  exc_0_sysvq0asl = X60QexitExc_331;
  return result_60;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm crossSpectrum_0_for7lxic31(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X_15, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* Y_3){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_61;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&result_61));
  result_61.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_343 = conj_0_funtz6gny(X_15);
  if  (X60Qx_343.fld_0) {
    result_61.fld_0 = X60Qx_343.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_332 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_343);
    exc_0_sysvq0asl = X60QexitExc_332;
    return result_61;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_142 = X60Qx_343.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60Qx_343.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_42 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(Y_3);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_344 = starQ_0_opeox9hqg(X60Qtmp_142, X60Qxc_42);
  if  (X60Qx_344.fld_0) {
    result_61.fld_0 = X60Qx_344.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_333 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_344);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_343);
    exc_0_sysvq0asl = X60QexitExc_333;
    return result_61;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = mean_1_funtz6gny(X60Qx_344.fld_1, IL64(0), NIM_FALSE);
  if  (X60QcanRaise_0.fld_0) {
    result_61.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_334 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_344);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_343);
    exc_0_sysvq0asl = X60QexitExc_334;
    return result_61;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_143 = (&result_61.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_143));
  (*X60Qlhs_143) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_335 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_344);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qx_343);
  exc_0_sysvq0asl = X60QexitExc_335;
  return result_61;}
NB8 writes_0_for7lxic31(string_0_sysvq0asl name_0){
  NB8 result_62;
  NB8 X60Qx_345;
  {
    NB8 X60Qx_348 = eqQ_21_sysvq0asl(name_0, (string_0_sysvq0asl){
      .bytes_0 = 7954880196672382974ull, .more_0 = (&strlit_0_I6197347480899321818_ask5c81m5)}
    );
    if  (X60Qx_348) {
      {
        goto X60QL_346;}}
    ;
    {
      NB8 X60Qx_349 = eqQ_21_sysvq0asl(name_0, (string_0_sysvq0asl){
        .bytes_0 = 3271705053545590270ull, .more_0 = (&strlit_0_I4953109534709556725_ask5c81m5)}
      );
      if  (X60Qx_349) {
        {
          goto X60QL_346;}}
      ;}
    {
      NB8 X60Qx_350 = eqQ_21_sysvq0asl(name_0, (string_0_sysvq0asl){
        .bytes_0 = 7021782716307174654ull, .more_0 = (&strlit_0_I16373492165619406032_ask5c81m5)}
      );
      if  (X60Qx_350) {
        {
          goto X60QL_346;}}
      ;}
    {
      NB8 X60Qx_351 = eqQ_21_sysvq0asl(name_0, (string_0_sysvq0asl){
        .bytes_0 = 8317708090562933502ull, .more_0 = (&strlit_0_I13892352448835061979_ask5c81m5)}
      );
      if  (X60Qx_351) {
        {
          goto X60QL_346;}}
      ;}
    NB8 X60Qx_352 = eqQ_21_sysvq0asl(name_0, (string_0_sysvq0asl){
      .bytes_0 = 7598831977678922238ull, .more_0 = (&strlit_0_I12057755062797827321_ask5c81m5)}
    );
    X60Qx_345 = X60Qx_352;}
  goto X60QL_347;
  X60QL_346: ;
  X60Qx_345 = NIM_TRUE;
  X60QL_347: ;
  result_62 = X60Qx_345;
  return result_62;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm compute_0_for7lxic31(string_0_sysvq0asl name_1, seq_0_I2o7qlg1_ans73xenm x_8, NB8* known_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_63;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_179 = (&(*(&result_63)).fld_1);
        {
          (*destX60Qh_179) = NIM_NIL;
          returnLabelX60Qh_180: ;}}
      returnLabelX60Qh_178: ;}}
  result_63.fld_0 = IL64(0);
  (*known_0) = NIM_TRUE;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_353;
  {
    {
      if  ((!(IL64(0) < (*(&x_8)).len_0))) {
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
          X60Qx_353 = (&(*(&(*(&x_8)))).data_0[IL64(0)]);
          returnLabelX60Qh_188: ;}}
      returnLabelX60Qh_184: ;}}
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_144 = (&result_63.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_189 = (*X60Qlhs_144);
    {
      if  (destX60Qh_189) {
        NB8 X60QxX60Qh_190 = arcDec_0_sysvq0asl((&(*destX60Qh_189).r_00));
        if  (X60QxX60Qh_190) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_189).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_189);}
        ;}
      ;
      returnLabelX60Qh_191: ;}}
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_43;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* srcX60Qh_192 = (*X60Qx_353);
    {
      if  (srcX60Qh_192) {
        arcInc_0_sysvq0asl((&(*srcX60Qh_192).r_00));}
      ;
      X60Qxc_43 = srcX60Qh_192;
      returnLabelX60Qh_194: ;}}
  (*X60Qlhs_144) = X60Qxc_43;
  NB8 X60Qx_354 = eqQ_21_sysvq0asl(name_1, (string_0_sysvq0asl){
    .bytes_0 = 3274786967323766014ull, .more_0 = (&strlit_0_I10216917912601904045_ask5c81m5)}
  );
  if  (X60Qx_354) {
    {
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_355;
      {
        {
          if  ((!(IL64(0) < (*(&x_8)).len_0))) {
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
              X60Qx_355 = (&(*(&(*(&x_8)))).data_0[IL64(0)]);
              returnLabelX60Qh_202: ;}}
          returnLabelX60Qh_198: ;}}
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_356;
      {
        {
          if  ((!(IL64(1) < (*(&x_8)).len_0))) {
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
              X60Qx_356 = (&(*(&(*(&x_8)))).data_0[IL64(1)]);
              returnLabelX60Qh_210: ;}}
          returnLabelX60Qh_206: ;}}
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_357;
      {
        {
          if  ((!(IL64(2) < (*(&x_8)).len_0))) {
            panic_0_sysvq0asl((string_0_sysvq0asl){
              .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
            );}
          ;
          if  ((!(IL64(0) <= IL64(2)))) {
            panic_0_sysvq0asl((string_0_sysvq0asl){
              .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
            );}
          ;
          {
            {
              X60Qx_357 = (&(*(&(*(&x_8)))).data_0[IL64(2)]);
              returnLabelX60Qh_218: ;}}
          returnLabelX60Qh_214: ;}}
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0;
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* XX60Qh_219 = (*X60Qx_355);
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* wX60Qh_220 = (*X60Qx_356);
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* bX60Qh_221 = (*X60Qx_357);
        {
          {
            {
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_234 = (&(*(&X60QcanRaise_0)).fld_1);
                {
                  (*destX60Qh_234) = NIM_NIL;
                  returnLabelX60Qh_235: ;}}
              returnLabelX60Qh_233: ;}}
          X60QcanRaise_0.fld_0 = IL64(0);
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QxX60Qh_223 = XE2QX88QX99Q_0_opeox9hqg(XX60Qh_219, wX60Qh_220);
          if  (X60QxX60Qh_223.fld_0) {
            X60QcanRaise_0.fld_0 = X60QxX60Qh_223.fld_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_224 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_238 = X60QxX60Qh_223.fld_1;
                  {
                    if  (destX60Qh_238) {
                      NB8 X60QxX60Qh_239 = arcDec_0_sysvq0asl((&(*destX60Qh_238).r_00));
                      if  (X60QxX60Qh_239) {
                        eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_238).d_00);
                        deallocFixed_0_sysvq0asl(destX60Qh_238);}
                      ;}
                    ;
                    returnLabelX60Qh_240: ;}}
                returnLabelX60Qh_237: ;}}
            exc_0_sysvq0asl = X60QexitExcX60Qh_224;
            goto returnLabelX60Qh_231;}
          ;
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60QtmpX60Qh_225 = X60QxX60Qh_223.fld_1;
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_241 = (&X60QxX60Qh_223.fld_1);
            {
              (*destX60Qh_241) = NIM_NIL;
              returnLabelX60Qh_242: ;}}
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60QxcX60Qh_226;
          {
            {
              if  (bX60Qh_221) {
                arcInc_0_sysvq0asl((&(*bX60Qh_221).r_00));}
              ;
              X60QxcX60Qh_226 = bX60Qh_221;
              returnLabelX60Qh_245: ;}}
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaiseX60Qh_227 = plusQ_0_opeox9hqg(X60QtmpX60Qh_225, X60QxcX60Qh_226);
          if  (X60QcanRaiseX60Qh_227.fld_0) {
            X60QcanRaise_0.fld_0 = X60QcanRaiseX60Qh_227.fld_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_228 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_248 = X60QcanRaiseX60Qh_227.fld_1;
                  {
                    if  (destX60Qh_248) {
                      NB8 X60QxX60Qh_249 = arcDec_0_sysvq0asl((&(*destX60Qh_248).r_00));
                      if  (X60QxX60Qh_249) {
                        eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_248).d_00);
                        deallocFixed_0_sysvq0asl(destX60Qh_248);}
                      ;}
                    ;
                    returnLabelX60Qh_250: ;}}
                returnLabelX60Qh_247: ;}}
            {
              {
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_253 = X60QxX60Qh_223.fld_1;
                  {
                    if  (destX60Qh_253) {
                      NB8 X60QxX60Qh_254 = arcDec_0_sysvq0asl((&(*destX60Qh_253).r_00));
                      if  (X60QxX60Qh_254) {
                        eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_253).d_00);
                        deallocFixed_0_sysvq0asl(destX60Qh_253);}
                      ;}
                    ;
                    returnLabelX60Qh_255: ;}}
                returnLabelX60Qh_252: ;}}
            exc_0_sysvq0asl = X60QexitExcX60Qh_228;
            goto returnLabelX60Qh_231;}
          ;
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60QlhsX60Qh_229 = (&X60QcanRaise_0.fld_1);
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_256 = (*X60QlhsX60Qh_229);
            {
              if  (destX60Qh_256) {
                NB8 X60QxX60Qh_257 = arcDec_0_sysvq0asl((&(*destX60Qh_256).r_00));
                if  (X60QxX60Qh_257) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_256).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_256);}
                ;}
              ;
              returnLabelX60Qh_258: ;}}
          (*X60QlhsX60Qh_229) = X60QcanRaiseX60Qh_227.fld_1;
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_259 = (&X60QcanRaiseX60Qh_227.fld_1);
            {
              (*destX60Qh_259) = NIM_NIL;
              returnLabelX60Qh_260: ;}}
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_230 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_263 = X60QcanRaiseX60Qh_227.fld_1;
                {
                  if  (destX60Qh_263) {
                    NB8 X60QxX60Qh_264 = arcDec_0_sysvq0asl((&(*destX60Qh_263).r_00));
                    if  (X60QxX60Qh_264) {
                      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_263).d_00);
                      deallocFixed_0_sysvq0asl(destX60Qh_263);}
                    ;}
                  ;
                  returnLabelX60Qh_265: ;}}
              returnLabelX60Qh_262: ;}}
          {
            {
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_268 = X60QxX60Qh_223.fld_1;
                {
                  if  (destX60Qh_268) {
                    NB8 X60QxX60Qh_269 = arcDec_0_sysvq0asl((&(*destX60Qh_268).r_00));
                    if  (X60QxX60Qh_269) {
                      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_268).d_00);
                      deallocFixed_0_sysvq0asl(destX60Qh_268);}
                    ;}
                  ;
                  returnLabelX60Qh_270: ;}}
              returnLabelX60Qh_267: ;}}
          exc_0_sysvq0asl = X60QexitExcX60Qh_230;
          returnLabelX60Qh_231: ;}}
      if  (X60QcanRaise_0.fld_0) {
        result_63.fld_0 = X60QcanRaise_0.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_336 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_273 = X60QcanRaise_0.fld_1;
              {
                if  (destX60Qh_273) {
                  NB8 X60QxX60Qh_274 = arcDec_0_sysvq0asl((&(*destX60Qh_273).r_00));
                  if  (X60QxX60Qh_274) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_273).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_273);}
                  ;}
                ;
                returnLabelX60Qh_275: ;}}
            returnLabelX60Qh_272: ;}}
        exc_0_sysvq0asl = X60QexitExc_336;
        return result_63;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_145 = (&result_63.fld_1);
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_276 = (*X60Qlhs_145);
        {
          if  (destX60Qh_276) {
            NB8 X60QxX60Qh_277 = arcDec_0_sysvq0asl((&(*destX60Qh_276).r_00));
            if  (X60QxX60Qh_277) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_276).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_276);}
            ;}
          ;
          returnLabelX60Qh_278: ;}}
      (*X60Qlhs_145) = X60QcanRaise_0.fld_1;
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_279 = (&X60QcanRaise_0.fld_1);
        {
          (*destX60Qh_279) = NIM_NIL;
          returnLabelX60Qh_280: ;}}
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_283 = X60QcanRaise_0.fld_1;
            {
              if  (destX60Qh_283) {
                NB8 X60QxX60Qh_284 = arcDec_0_sysvq0asl((&(*destX60Qh_283).r_00));
                if  (X60QxX60Qh_284) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_283).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_283);}
                ;}
              ;
              returnLabelX60Qh_285: ;}}
          returnLabelX60Qh_282: ;}}}}
  else {
    {
      NB8 X60Qx_358 = eqQ_21_sysvq0asl(name_1, (string_0_sysvq0asl){
        .bytes_0 = 7235436792024494855ull, .more_0 = NIM_NIL}
      );
      if  (X60Qx_358) {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_359;
          {
            {
              if  ((!(IL64(0) < (*(&x_8)).len_0))) {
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
                  X60Qx_359 = (&(*(&(*(&x_8)))).data_0[IL64(0)]);
                  returnLabelX60Qh_293: ;}}
              returnLabelX60Qh_289: ;}}
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = sigmoid_0_for7lxic31((*X60Qx_359));
          if  (X60QcanRaise_1.fld_0) {
            result_63.fld_0 = X60QcanRaise_1.fld_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_337 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_296 = X60QcanRaise_1.fld_1;
                  {
                    if  (destX60Qh_296) {
                      NB8 X60QxX60Qh_297 = arcDec_0_sysvq0asl((&(*destX60Qh_296).r_00));
                      if  (X60QxX60Qh_297) {
                        eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_296).d_00);
                        deallocFixed_0_sysvq0asl(destX60Qh_296);}
                      ;}
                    ;
                    returnLabelX60Qh_298: ;}}
                returnLabelX60Qh_295: ;}}
            exc_0_sysvq0asl = X60QexitExc_337;
            return result_63;}
          ;
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_146 = (&result_63.fld_1);
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_299 = (*X60Qlhs_146);
            {
              if  (destX60Qh_299) {
                NB8 X60QxX60Qh_300 = arcDec_0_sysvq0asl((&(*destX60Qh_299).r_00));
                if  (X60QxX60Qh_300) {
                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_299).d_00);
                  deallocFixed_0_sysvq0asl(destX60Qh_299);}
                ;}
              ;
              returnLabelX60Qh_301: ;}}
          (*X60Qlhs_146) = X60QcanRaise_1.fld_1;
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_302 = (&X60QcanRaise_1.fld_1);
            {
              (*destX60Qh_302) = NIM_NIL;
              returnLabelX60Qh_303: ;}}
          {
            {
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_306 = X60QcanRaise_1.fld_1;
                {
                  if  (destX60Qh_306) {
                    NB8 X60QxX60Qh_307 = arcDec_0_sysvq0asl((&(*destX60Qh_306).r_00));
                    if  (X60QxX60Qh_307) {
                      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_306).d_00);
                      deallocFixed_0_sysvq0asl(destX60Qh_306);}
                    ;}
                  ;
                  returnLabelX60Qh_308: ;}}
              returnLabelX60Qh_305: ;}}}}
      else {
        {
          NB8 X60Qx_360 = eqQ_21_sysvq0asl(name_1, (string_0_sysvq0asl){
            .bytes_0 = 8317985979041279230ull, .more_0 = (&strlit_0_I3678064330700924259_ask5c81m5)}
          );
          if  (X60Qx_360) {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_361;
              {
                {
                  if  ((!(IL64(0) < (*(&x_8)).len_0))) {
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
                      X60Qx_361 = (&(*(&(*(&x_8)))).data_0[IL64(0)]);
                      returnLabelX60Qh_316: ;}}
                  returnLabelX60Qh_312: ;}}
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_362;
              {
                {
                  if  ((!(IL64(1) < (*(&x_8)).len_0))) {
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
                      X60Qx_362 = (&(*(&(*(&x_8)))).data_0[IL64(1)]);
                      returnLabelX60Qh_324: ;}}
                  returnLabelX60Qh_320: ;}}
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_2 = logLoss_0_for7lxic31((*X60Qx_361), (*X60Qx_362));
              if  (X60QcanRaise_2.fld_0) {
                result_63.fld_0 = X60QcanRaise_2.fld_0;
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_338 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                {
                  {
                    {
                      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_327 = X60QcanRaise_2.fld_1;
                      {
                        if  (destX60Qh_327) {
                          NB8 X60QxX60Qh_328 = arcDec_0_sysvq0asl((&(*destX60Qh_327).r_00));
                          if  (X60QxX60Qh_328) {
                            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_327).d_00);
                            deallocFixed_0_sysvq0asl(destX60Qh_327);}
                          ;}
                        ;
                        returnLabelX60Qh_329: ;}}
                    returnLabelX60Qh_326: ;}}
                exc_0_sysvq0asl = X60QexitExc_338;
                return result_63;}
              ;
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_147 = (&result_63.fld_1);
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_330 = (*X60Qlhs_147);
                {
                  if  (destX60Qh_330) {
                    NB8 X60QxX60Qh_331 = arcDec_0_sysvq0asl((&(*destX60Qh_330).r_00));
                    if  (X60QxX60Qh_331) {
                      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_330).d_00);
                      deallocFixed_0_sysvq0asl(destX60Qh_330);}
                    ;}
                  ;
                  returnLabelX60Qh_332: ;}}
              (*X60Qlhs_147) = X60QcanRaise_2.fld_1;
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_333 = (&X60QcanRaise_2.fld_1);
                {
                  (*destX60Qh_333) = NIM_NIL;
                  returnLabelX60Qh_334: ;}}
              {
                {
                  {
                    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_337 = X60QcanRaise_2.fld_1;
                    {
                      if  (destX60Qh_337) {
                        NB8 X60QxX60Qh_338 = arcDec_0_sysvq0asl((&(*destX60Qh_337).r_00));
                        if  (X60QxX60Qh_338) {
                          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_337).d_00);
                          deallocFixed_0_sysvq0asl(destX60Qh_337);}
                        ;}
                      ;
                      returnLabelX60Qh_339: ;}}
                  returnLabelX60Qh_336: ;}}}}
          else {
            {
              NB8 X60Qx_363 = eqQ_21_sysvq0asl(name_1, (string_0_sysvq0asl){
                .bytes_0 = 7598825367824985342ull, .more_0 = (&strlit_0_I15105443308597125182_ask5c81m5)}
              );
              if  (X60Qx_363) {
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_364;
                  {
                    {
                      if  ((!(IL64(0) < (*(&x_8)).len_0))) {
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
                          X60Qx_364 = (&(*(&(*(&x_8)))).data_0[IL64(0)]);
                          returnLabelX60Qh_347: ;}}
                      returnLabelX60Qh_343: ;}}
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_365;
                  {
                    {
                      if  ((!(IL64(1) < (*(&x_8)).len_0))) {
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
                          X60Qx_365 = (&(*(&(*(&x_8)))).data_0[IL64(1)]);
                          returnLabelX60Qh_355: ;}}
                      returnLabelX60Qh_351: ;}}
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_366;
                  {
                    {
                      if  ((!(IL64(2) < (*(&x_8)).len_0))) {
                        panic_0_sysvq0asl((string_0_sysvq0asl){
                          .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
                        );}
                      ;
                      if  ((!(IL64(0) <= IL64(2)))) {
                        panic_0_sysvq0asl((string_0_sysvq0asl){
                          .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
                        );}
                      ;
                      {
                        {
                          X60Qx_366 = (&(*(&(*(&x_8)))).data_0[IL64(2)]);
                          returnLabelX60Qh_363: ;}}
                      returnLabelX60Qh_359: ;}}
                  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_3 = logisticGradient_0_for7lxic31((*X60Qx_364), (*X60Qx_365), (*X60Qx_366));
                  if  (X60QcanRaise_3.fld_0) {
                    result_63.fld_0 = X60QcanRaise_3.fld_0;
                    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_339 = exc_0_sysvq0asl;
                    exc_0_sysvq0asl = NIM_NIL;
                    {
                      {
                        {
                          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_366 = X60QcanRaise_3.fld_1;
                          {
                            if  (destX60Qh_366) {
                              NB8 X60QxX60Qh_367 = arcDec_0_sysvq0asl((&(*destX60Qh_366).r_00));
                              if  (X60QxX60Qh_367) {
                                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_366).d_00);
                                deallocFixed_0_sysvq0asl(destX60Qh_366);}
                              ;}
                            ;
                            returnLabelX60Qh_368: ;}}
                        returnLabelX60Qh_365: ;}}
                    exc_0_sysvq0asl = X60QexitExc_339;
                    return result_63;}
                  ;
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_148 = (&result_63.fld_1);
                  {
                    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_369 = (*X60Qlhs_148);
                    {
                      if  (destX60Qh_369) {
                        NB8 X60QxX60Qh_370 = arcDec_0_sysvq0asl((&(*destX60Qh_369).r_00));
                        if  (X60QxX60Qh_370) {
                          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_369).d_00);
                          deallocFixed_0_sysvq0asl(destX60Qh_369);}
                        ;}
                      ;
                      returnLabelX60Qh_371: ;}}
                  (*X60Qlhs_148) = X60QcanRaise_3.fld_1;
                  {
                    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_372 = (&X60QcanRaise_3.fld_1);
                    {
                      (*destX60Qh_372) = NIM_NIL;
                      returnLabelX60Qh_373: ;}}
                  {
                    {
                      {
                        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_376 = X60QcanRaise_3.fld_1;
                        {
                          if  (destX60Qh_376) {
                            NB8 X60QxX60Qh_377 = arcDec_0_sysvq0asl((&(*destX60Qh_376).r_00));
                            if  (X60QxX60Qh_377) {
                              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_376).d_00);
                              deallocFixed_0_sysvq0asl(destX60Qh_376);}
                            ;}
                          ;
                          returnLabelX60Qh_378: ;}}
                      returnLabelX60Qh_375: ;}}}}
              else {
                {
                  NB8 X60Qx_367 = eqQ_21_sysvq0asl(name_1, (string_0_sysvq0asl){
                    .bytes_0 = 7954880196672382974ull, .more_0 = (&strlit_0_I6197347480899321818_ask5c81m5)}
                  );
                  if  (X60Qx_367) {
                    {
                      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_368;
                      {
                        {
                          if  ((!(IL64(0) < (*(&x_8)).len_0))) {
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
                              X60Qx_368 = (&(*(&(*(&x_8)))).data_0[IL64(0)]);
                              returnLabelX60Qh_386: ;}}
                          returnLabelX60Qh_382: ;}}
                      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_369;
                      {
                        {
                          if  ((!(IL64(1) < (*(&x_8)).len_0))) {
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
                              X60Qx_369 = (&(*(&(*(&x_8)))).data_0[IL64(1)]);
                              returnLabelX60Qh_394: ;}}
                          returnLabelX60Qh_390: ;}}
                      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_370;
                      {
                        {
                          if  ((!(IL64(2) < (*(&x_8)).len_0))) {
                            panic_0_sysvq0asl((string_0_sysvq0asl){
                              .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
                            );}
                          ;
                          if  ((!(IL64(0) <= IL64(2)))) {
                            panic_0_sysvq0asl((string_0_sysvq0asl){
                              .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
                            );}
                          ;
                          {
                            {
                              X60Qx_370 = (&(*(&(*(&x_8)))).data_0[IL64(2)]);
                              returnLabelX60Qh_402: ;}}
                          returnLabelX60Qh_398: ;}}
                      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_4 = gradientStep_0_for7lxic31((*X60Qx_368), (*X60Qx_369), (*X60Qx_370));
                      if  (X60QcanRaise_4.fld_0) {
                        result_63.fld_0 = X60QcanRaise_4.fld_0;
                        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_340 = exc_0_sysvq0asl;
                        exc_0_sysvq0asl = NIM_NIL;
                        {
                          {
                            {
                              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_405 = X60QcanRaise_4.fld_1;
                              {
                                if  (destX60Qh_405) {
                                  NB8 X60QxX60Qh_406 = arcDec_0_sysvq0asl((&(*destX60Qh_405).r_00));
                                  if  (X60QxX60Qh_406) {
                                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_405).d_00);
                                    deallocFixed_0_sysvq0asl(destX60Qh_405);}
                                  ;}
                                ;
                                returnLabelX60Qh_407: ;}}
                            returnLabelX60Qh_404: ;}}
                        exc_0_sysvq0asl = X60QexitExc_340;
                        return result_63;}
                      ;
                      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_149 = (&result_63.fld_1);
                      {
                        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_408 = (*X60Qlhs_149);
                        {
                          if  (destX60Qh_408) {
                            NB8 X60QxX60Qh_409 = arcDec_0_sysvq0asl((&(*destX60Qh_408).r_00));
                            if  (X60QxX60Qh_409) {
                              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_408).d_00);
                              deallocFixed_0_sysvq0asl(destX60Qh_408);}
                            ;}
                          ;
                          returnLabelX60Qh_410: ;}}
                      (*X60Qlhs_149) = X60QcanRaise_4.fld_1;
                      {
                        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_411 = (&X60QcanRaise_4.fld_1);
                        {
                          (*destX60Qh_411) = NIM_NIL;
                          returnLabelX60Qh_412: ;}}
                      {
                        {
                          {
                            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_415 = X60QcanRaise_4.fld_1;
                            {
                              if  (destX60Qh_415) {
                                NB8 X60QxX60Qh_416 = arcDec_0_sysvq0asl((&(*destX60Qh_415).r_00));
                                if  (X60QxX60Qh_416) {
                                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_415).d_00);
                                  deallocFixed_0_sysvq0asl(destX60Qh_415);}
                                ;}
                              ;
                              returnLabelX60Qh_417: ;}}
                          returnLabelX60Qh_414: ;}}}}
                  else {
                    {
                      NB8 X60Qx_371 = eqQ_21_sysvq0asl(name_1, (string_0_sysvq0asl){
                        .bytes_0 = 8299417727217790206ull, .more_0 = (&strlit_0_I12962063992145673112_ask5c81m5)}
                      );
                      if  (X60Qx_371) {
                        {
                          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_372;
                          {
                            {
                              if  ((!(IL64(0) < (*(&x_8)).len_0))) {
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
                                  X60Qx_372 = (&(*(&(*(&x_8)))).data_0[IL64(0)]);
                                  returnLabelX60Qh_425: ;}}
                              returnLabelX60Qh_421: ;}}
                          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_373;
                          {
                            {
                              if  ((!(IL64(1) < (*(&x_8)).len_0))) {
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
                                  X60Qx_373 = (&(*(&(*(&x_8)))).data_0[IL64(1)]);
                                  returnLabelX60Qh_433: ;}}
                              returnLabelX60Qh_429: ;}}
                          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_374;
                          {
                            {
                              if  ((!(IL64(2) < (*(&x_8)).len_0))) {
                                panic_0_sysvq0asl((string_0_sysvq0asl){
                                  .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
                                );}
                              ;
                              if  ((!(IL64(0) <= IL64(2)))) {
                                panic_0_sysvq0asl((string_0_sysvq0asl){
                                  .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
                                );}
                              ;
                              {
                                {
                                  X60Qx_374 = (&(*(&(*(&x_8)))).data_0[IL64(2)]);
                                  returnLabelX60Qh_441: ;}}
                              returnLabelX60Qh_437: ;}}
                          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_375;
                          {
                            {
                              if  ((!(IL64(3) < (*(&x_8)).len_0))) {
                                panic_0_sysvq0asl((string_0_sysvq0asl){
                                  .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
                                );}
                              ;
                              if  ((!(IL64(0) <= IL64(3)))) {
                                panic_0_sysvq0asl((string_0_sysvq0asl){
                                  .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
                                );}
                              ;
                              {
                                {
                                  X60Qx_375 = (&(*(&(*(&x_8)))).data_0[IL64(3)]);
                                  returnLabelX60Qh_449: ;}}
                              returnLabelX60Qh_445: ;}}
                          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_5 = leastSquaresStep_0_for7lxic31((*X60Qx_372), (*X60Qx_373), (*X60Qx_374), (*X60Qx_375));
                          if  (X60QcanRaise_5.fld_0) {
                            result_63.fld_0 = X60QcanRaise_5.fld_0;
                            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_341 = exc_0_sysvq0asl;
                            exc_0_sysvq0asl = NIM_NIL;
                            {
                              {
                                {
                                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_452 = X60QcanRaise_5.fld_1;
                                  {
                                    if  (destX60Qh_452) {
                                      NB8 X60QxX60Qh_453 = arcDec_0_sysvq0asl((&(*destX60Qh_452).r_00));
                                      if  (X60QxX60Qh_453) {
                                        eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_452).d_00);
                                        deallocFixed_0_sysvq0asl(destX60Qh_452);}
                                      ;}
                                    ;
                                    returnLabelX60Qh_454: ;}}
                                returnLabelX60Qh_451: ;}}
                            exc_0_sysvq0asl = X60QexitExc_341;
                            return result_63;}
                          ;
                          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_150 = (&result_63.fld_1);
                          {
                            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_455 = (*X60Qlhs_150);
                            {
                              if  (destX60Qh_455) {
                                NB8 X60QxX60Qh_456 = arcDec_0_sysvq0asl((&(*destX60Qh_455).r_00));
                                if  (X60QxX60Qh_456) {
                                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_455).d_00);
                                  deallocFixed_0_sysvq0asl(destX60Qh_455);}
                                ;}
                              ;
                              returnLabelX60Qh_457: ;}}
                          (*X60Qlhs_150) = X60QcanRaise_5.fld_1;
                          {
                            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_458 = (&X60QcanRaise_5.fld_1);
                            {
                              (*destX60Qh_458) = NIM_NIL;
                              returnLabelX60Qh_459: ;}}
                          {
                            {
                              {
                                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_462 = X60QcanRaise_5.fld_1;
                                {
                                  if  (destX60Qh_462) {
                                    NB8 X60QxX60Qh_463 = arcDec_0_sysvq0asl((&(*destX60Qh_462).r_00));
                                    if  (X60QxX60Qh_463) {
                                      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_462).d_00);
                                      deallocFixed_0_sysvq0asl(destX60Qh_462);}
                                    ;}
                                  ;
                                  returnLabelX60Qh_464: ;}}
                              returnLabelX60Qh_461: ;}}}}
                      else {
                        {
                          NB8 X60Qx_376 = eqQ_21_sysvq0asl(name_1, (string_0_sysvq0asl){
                            .bytes_0 = 8174927700711271934ull, .more_0 = (&strlit_0_I15012052514327662151_ask5c81m5)}
                          );
                          if  (X60Qx_376) {
                            {
                              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_377;
                              {
                                {
                                  if  ((!(IL64(0) < (*(&x_8)).len_0))) {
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
                                      X60Qx_377 = (&(*(&(*(&x_8)))).data_0[IL64(0)]);
                                      returnLabelX60Qh_472: ;}}
                                  returnLabelX60Qh_468: ;}}
                              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_378;
                              {
                                {
                                  if  ((!(IL64(1) < (*(&x_8)).len_0))) {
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
                                      X60Qx_378 = (&(*(&(*(&x_8)))).data_0[IL64(1)]);
                                      returnLabelX60Qh_480: ;}}
                                  returnLabelX60Qh_476: ;}}
                              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_6 = meanSquaredError_0_for7lxic31((*X60Qx_377), (*X60Qx_378));
                              if  (X60QcanRaise_6.fld_0) {
                                result_63.fld_0 = X60QcanRaise_6.fld_0;
                                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_342 = exc_0_sysvq0asl;
                                exc_0_sysvq0asl = NIM_NIL;
                                {
                                  {
                                    {
                                      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_483 = X60QcanRaise_6.fld_1;
                                      {
                                        if  (destX60Qh_483) {
                                          NB8 X60QxX60Qh_484 = arcDec_0_sysvq0asl((&(*destX60Qh_483).r_00));
                                          if  (X60QxX60Qh_484) {
                                            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_483).d_00);
                                            deallocFixed_0_sysvq0asl(destX60Qh_483);}
                                          ;}
                                        ;
                                        returnLabelX60Qh_485: ;}}
                                    returnLabelX60Qh_482: ;}}
                                exc_0_sysvq0asl = X60QexitExc_342;
                                return result_63;}
                              ;
                              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_151 = (&result_63.fld_1);
                              {
                                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_486 = (*X60Qlhs_151);
                                {
                                  if  (destX60Qh_486) {
                                    NB8 X60QxX60Qh_487 = arcDec_0_sysvq0asl((&(*destX60Qh_486).r_00));
                                    if  (X60QxX60Qh_487) {
                                      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_486).d_00);
                                      deallocFixed_0_sysvq0asl(destX60Qh_486);}
                                    ;}
                                  ;
                                  returnLabelX60Qh_488: ;}}
                              (*X60Qlhs_151) = X60QcanRaise_6.fld_1;
                              {
                                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_489 = (&X60QcanRaise_6.fld_1);
                                {
                                  (*destX60Qh_489) = NIM_NIL;
                                  returnLabelX60Qh_490: ;}}
                              {
                                {
                                  {
                                    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_493 = X60QcanRaise_6.fld_1;
                                    {
                                      if  (destX60Qh_493) {
                                        NB8 X60QxX60Qh_494 = arcDec_0_sysvq0asl((&(*destX60Qh_493).r_00));
                                        if  (X60QxX60Qh_494) {
                                          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_493).d_00);
                                          deallocFixed_0_sysvq0asl(destX60Qh_493);}
                                        ;}
                                      ;
                                      returnLabelX60Qh_495: ;}}
                                  returnLabelX60Qh_492: ;}}}}
                          else {
                            {
                              NB8 X60Qx_379 = eqQ_21_sysvq0asl(name_1, (string_0_sysvq0asl){
                                .bytes_0 = 8674334703994499847ull, .more_0 = NIM_NIL}
                              );
                              if  (X60Qx_379) {
                                {
                                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_380;
                                  {
                                    {
                                      if  ((!(IL64(0) < (*(&x_8)).len_0))) {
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
                                          X60Qx_380 = (&(*(&(*(&x_8)))).data_0[IL64(0)]);
                                          returnLabelX60Qh_503: ;}}
                                      returnLabelX60Qh_499: ;}}
                                  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_7 = softmax_0_for7lxic31((*X60Qx_380));
                                  if  (X60QcanRaise_7.fld_0) {
                                    result_63.fld_0 = X60QcanRaise_7.fld_0;
                                    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_343 = exc_0_sysvq0asl;
                                    exc_0_sysvq0asl = NIM_NIL;
                                    {
                                      {
                                        {
                                          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_506 = X60QcanRaise_7.fld_1;
                                          {
                                            if  (destX60Qh_506) {
                                              NB8 X60QxX60Qh_507 = arcDec_0_sysvq0asl((&(*destX60Qh_506).r_00));
                                              if  (X60QxX60Qh_507) {
                                                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_506).d_00);
                                                deallocFixed_0_sysvq0asl(destX60Qh_506);}
                                              ;}
                                            ;
                                            returnLabelX60Qh_508: ;}}
                                        returnLabelX60Qh_505: ;}}
                                    exc_0_sysvq0asl = X60QexitExc_343;
                                    return result_63;}
                                  ;
                                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_152 = (&result_63.fld_1);
                                  {
                                    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_509 = (*X60Qlhs_152);
                                    {
                                      if  (destX60Qh_509) {
                                        NB8 X60QxX60Qh_510 = arcDec_0_sysvq0asl((&(*destX60Qh_509).r_00));
                                        if  (X60QxX60Qh_510) {
                                          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_509).d_00);
                                          deallocFixed_0_sysvq0asl(destX60Qh_509);}
                                        ;}
                                      ;
                                      returnLabelX60Qh_511: ;}}
                                  (*X60Qlhs_152) = X60QcanRaise_7.fld_1;
                                  {
                                    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_512 = (&X60QcanRaise_7.fld_1);
                                    {
                                      (*destX60Qh_512) = NIM_NIL;
                                      returnLabelX60Qh_513: ;}}
                                  {
                                    {
                                      {
                                        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_516 = X60QcanRaise_7.fld_1;
                                        {
                                          if  (destX60Qh_516) {
                                            NB8 X60QxX60Qh_517 = arcDec_0_sysvq0asl((&(*destX60Qh_516).r_00));
                                            if  (X60QxX60Qh_517) {
                                              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_516).d_00);
                                              deallocFixed_0_sysvq0asl(destX60Qh_516);}
                                            ;}
                                          ;
                                          returnLabelX60Qh_518: ;}}
                                      returnLabelX60Qh_515: ;}}}}
                              else {
                                {
                                  NB8 X60Qx_381 = eqQ_21_sysvq0asl(name_1, (string_0_sysvq0asl){
                                    .bytes_0 = 7308626908809227518ull, .more_0 = (&strlit_0_I495591592244679483_ask5c81m5)}
                                  );
                                  if  (X60Qx_381) {
                                    {
                                      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_382;
                                      {
                                        {
                                          if  ((!(IL64(0) < (*(&x_8)).len_0))) {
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
                                              X60Qx_382 = (&(*(&(*(&x_8)))).data_0[IL64(0)]);
                                              returnLabelX60Qh_526: ;}}
                                          returnLabelX60Qh_522: ;}}
                                      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_8 = logsumexp_0_for7lxic31((*X60Qx_382));
                                      if  (X60QcanRaise_8.fld_0) {
                                        result_63.fld_0 = X60QcanRaise_8.fld_0;
                                        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_344 = exc_0_sysvq0asl;
                                        exc_0_sysvq0asl = NIM_NIL;
                                        {
                                          {
                                            {
                                              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_529 = X60QcanRaise_8.fld_1;
                                              {
                                                if  (destX60Qh_529) {
                                                  NB8 X60QxX60Qh_530 = arcDec_0_sysvq0asl((&(*destX60Qh_529).r_00));
                                                  if  (X60QxX60Qh_530) {
                                                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_529).d_00);
                                                    deallocFixed_0_sysvq0asl(destX60Qh_529);}
                                                  ;}
                                                ;
                                                returnLabelX60Qh_531: ;}}
                                            returnLabelX60Qh_528: ;}}
                                        exc_0_sysvq0asl = X60QexitExc_344;
                                        return result_63;}
                                      ;
                                      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_153 = (&result_63.fld_1);
                                      {
                                        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_532 = (*X60Qlhs_153);
                                        {
                                          if  (destX60Qh_532) {
                                            NB8 X60QxX60Qh_533 = arcDec_0_sysvq0asl((&(*destX60Qh_532).r_00));
                                            if  (X60QxX60Qh_533) {
                                              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_532).d_00);
                                              deallocFixed_0_sysvq0asl(destX60Qh_532);}
                                            ;}
                                          ;
                                          returnLabelX60Qh_534: ;}}
                                      (*X60Qlhs_153) = X60QcanRaise_8.fld_1;
                                      {
                                        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_535 = (&X60QcanRaise_8.fld_1);
                                        {
                                          (*destX60Qh_535) = NIM_NIL;
                                          returnLabelX60Qh_536: ;}}
                                      {
                                        {
                                          {
                                            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_539 = X60QcanRaise_8.fld_1;
                                            {
                                              if  (destX60Qh_539) {
                                                NB8 X60QxX60Qh_540 = arcDec_0_sysvq0asl((&(*destX60Qh_539).r_00));
                                                if  (X60QxX60Qh_540) {
                                                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_539).d_00);
                                                  deallocFixed_0_sysvq0asl(destX60Qh_539);}
                                                ;}
                                              ;
                                              returnLabelX60Qh_541: ;}}
                                          returnLabelX60Qh_538: ;}}}}
                                  else {
                                    {
                                      NB8 X60Qx_383 = eqQ_21_sysvq0asl(name_1, (string_0_sysvq0asl){
                                        .bytes_0 = 8241979218308920318ull, .more_0 = (&strlit_0_I8728202281138272202_ask5c81m5)}
                                      );
                                      if  (X60Qx_383) {
                                        {
                                          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_384;
                                          {
                                            {
                                              if  ((!(IL64(0) < (*(&x_8)).len_0))) {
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
                                                  X60Qx_384 = (&(*(&(*(&x_8)))).data_0[IL64(0)]);
                                                  returnLabelX60Qh_549: ;}}
                                              returnLabelX60Qh_545: ;}}
                                          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_9 = standardize_0_for7lxic31((*X60Qx_384));
                                          if  (X60QcanRaise_9.fld_0) {
                                            result_63.fld_0 = X60QcanRaise_9.fld_0;
                                            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_345 = exc_0_sysvq0asl;
                                            exc_0_sysvq0asl = NIM_NIL;
                                            {
                                              {
                                                {
                                                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_552 = X60QcanRaise_9.fld_1;
                                                  {
                                                    if  (destX60Qh_552) {
                                                      NB8 X60QxX60Qh_553 = arcDec_0_sysvq0asl((&(*destX60Qh_552).r_00));
                                                      if  (X60QxX60Qh_553) {
                                                        eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_552).d_00);
                                                        deallocFixed_0_sysvq0asl(destX60Qh_552);}
                                                      ;}
                                                    ;
                                                    returnLabelX60Qh_554: ;}}
                                                returnLabelX60Qh_551: ;}}
                                            exc_0_sysvq0asl = X60QexitExc_345;
                                            return result_63;}
                                          ;
                                          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_154 = (&result_63.fld_1);
                                          {
                                            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_555 = (*X60Qlhs_154);
                                            {
                                              if  (destX60Qh_555) {
                                                NB8 X60QxX60Qh_556 = arcDec_0_sysvq0asl((&(*destX60Qh_555).r_00));
                                                if  (X60QxX60Qh_556) {
                                                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_555).d_00);
                                                  deallocFixed_0_sysvq0asl(destX60Qh_555);}
                                                ;}
                                              ;
                                              returnLabelX60Qh_557: ;}}
                                          (*X60Qlhs_154) = X60QcanRaise_9.fld_1;
                                          {
                                            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_558 = (&X60QcanRaise_9.fld_1);
                                            {
                                              (*destX60Qh_558) = NIM_NIL;
                                              returnLabelX60Qh_559: ;}}
                                          {
                                            {
                                              {
                                                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_562 = X60QcanRaise_9.fld_1;
                                                {
                                                  if  (destX60Qh_562) {
                                                    NB8 X60QxX60Qh_563 = arcDec_0_sysvq0asl((&(*destX60Qh_562).r_00));
                                                    if  (X60QxX60Qh_563) {
                                                      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_562).d_00);
                                                      deallocFixed_0_sysvq0asl(destX60Qh_562);}
                                                    ;}
                                                  ;
                                                  returnLabelX60Qh_564: ;}}
                                              returnLabelX60Qh_561: ;}}}}
                                      else {
                                        {
                                          NB8 X60Qx_385 = eqQ_21_sysvq0asl(name_1, (string_0_sysvq0asl){
                                            .bytes_0 = 8674334399185644807ull, .more_0 = NIM_NIL}
                                          );
                                          if  (X60Qx_385) {
                                            {
                                              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_386;
                                              {
                                                {
                                                  if  ((!(IL64(0) < (*(&x_8)).len_0))) {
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
                                                      X60Qx_386 = (&(*(&(*(&x_8)))).data_0[IL64(0)]);
                                                      returnLabelX60Qh_572: ;}}
                                                  returnLabelX60Qh_568: ;}}
                                              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_10 = minMax_0_for7lxic31((*X60Qx_386));
                                              if  (X60QcanRaise_10.fld_0) {
                                                result_63.fld_0 = X60QcanRaise_10.fld_0;
                                                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_346 = exc_0_sysvq0asl;
                                                exc_0_sysvq0asl = NIM_NIL;
                                                {
                                                  {
                                                    {
                                                      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_575 = X60QcanRaise_10.fld_1;
                                                      {
                                                        if  (destX60Qh_575) {
                                                          NB8 X60QxX60Qh_576 = arcDec_0_sysvq0asl((&(*destX60Qh_575).r_00));
                                                          if  (X60QxX60Qh_576) {
                                                            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_575).d_00);
                                                            deallocFixed_0_sysvq0asl(destX60Qh_575);}
                                                          ;}
                                                        ;
                                                        returnLabelX60Qh_577: ;}}
                                                    returnLabelX60Qh_574: ;}}
                                                exc_0_sysvq0asl = X60QexitExc_346;
                                                return result_63;}
                                              ;
                                              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_155 = (&result_63.fld_1);
                                              {
                                                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_578 = (*X60Qlhs_155);
                                                {
                                                  if  (destX60Qh_578) {
                                                    NB8 X60QxX60Qh_579 = arcDec_0_sysvq0asl((&(*destX60Qh_578).r_00));
                                                    if  (X60QxX60Qh_579) {
                                                      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_578).d_00);
                                                      deallocFixed_0_sysvq0asl(destX60Qh_578);}
                                                    ;}
                                                  ;
                                                  returnLabelX60Qh_580: ;}}
                                              (*X60Qlhs_155) = X60QcanRaise_10.fld_1;
                                              {
                                                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_581 = (&X60QcanRaise_10.fld_1);
                                                {
                                                  (*destX60Qh_581) = NIM_NIL;
                                                  returnLabelX60Qh_582: ;}}
                                              {
                                                {
                                                  {
                                                    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_585 = X60QcanRaise_10.fld_1;
                                                    {
                                                      if  (destX60Qh_585) {
                                                        NB8 X60QxX60Qh_586 = arcDec_0_sysvq0asl((&(*destX60Qh_585).r_00));
                                                        if  (X60QxX60Qh_586) {
                                                          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_585).d_00);
                                                          deallocFixed_0_sysvq0asl(destX60Qh_585);}
                                                        ;}
                                                      ;
                                                      returnLabelX60Qh_587: ;}}
                                                  returnLabelX60Qh_584: ;}}}}
                                          else {
                                            {
                                              NB8 X60Qx_387 = eqQ_21_sysvq0asl(name_1, (string_0_sysvq0asl){
                                                .bytes_0 = 7596553794166419198ull, .more_0 = (&strlit_0_I4745561472862360158_ask5c81m5)}
                                              );
                                              if  (X60Qx_387) {
                                                {
                                                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_388;
                                                  {
                                                    {
                                                      if  ((!(IL64(0) < (*(&x_8)).len_0))) {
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
                                                          X60Qx_388 = (&(*(&(*(&x_8)))).data_0[IL64(0)]);
                                                          returnLabelX60Qh_595: ;}}
                                                      returnLabelX60Qh_591: ;}}
                                                  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_11 = normalizeRows_0_for7lxic31((*X60Qx_388));
                                                  if  (X60QcanRaise_11.fld_0) {
                                                    result_63.fld_0 = X60QcanRaise_11.fld_0;
                                                    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_347 = exc_0_sysvq0asl;
                                                    exc_0_sysvq0asl = NIM_NIL;
                                                    {
                                                      {
                                                        {
                                                          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_598 = X60QcanRaise_11.fld_1;
                                                          {
                                                            if  (destX60Qh_598) {
                                                              NB8 X60QxX60Qh_599 = arcDec_0_sysvq0asl((&(*destX60Qh_598).r_00));
                                                              if  (X60QxX60Qh_599) {
                                                                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_598).d_00);
                                                                deallocFixed_0_sysvq0asl(destX60Qh_598);}
                                                              ;}
                                                            ;
                                                            returnLabelX60Qh_600: ;}}
                                                        returnLabelX60Qh_597: ;}}
                                                    exc_0_sysvq0asl = X60QexitExc_347;
                                                    return result_63;}
                                                  ;
                                                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_156 = (&result_63.fld_1);
                                                  {
                                                    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_601 = (*X60Qlhs_156);
                                                    {
                                                      if  (destX60Qh_601) {
                                                        NB8 X60QxX60Qh_602 = arcDec_0_sysvq0asl((&(*destX60Qh_601).r_00));
                                                        if  (X60QxX60Qh_602) {
                                                          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_601).d_00);
                                                          deallocFixed_0_sysvq0asl(destX60Qh_601);}
                                                        ;}
                                                      ;
                                                      returnLabelX60Qh_603: ;}}
                                                  (*X60Qlhs_156) = X60QcanRaise_11.fld_1;
                                                  {
                                                    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_604 = (&X60QcanRaise_11.fld_1);
                                                    {
                                                      (*destX60Qh_604) = NIM_NIL;
                                                      returnLabelX60Qh_605: ;}}
                                                  {
                                                    {
                                                      {
                                                        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_608 = X60QcanRaise_11.fld_1;
                                                        {
                                                          if  (destX60Qh_608) {
                                                            NB8 X60QxX60Qh_609 = arcDec_0_sysvq0asl((&(*destX60Qh_608).r_00));
                                                            if  (X60QxX60Qh_609) {
                                                              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_608).d_00);
                                                              deallocFixed_0_sysvq0asl(destX60Qh_608);}
                                                            ;}
                                                          ;
                                                          returnLabelX60Qh_610: ;}}
                                                      returnLabelX60Qh_607: ;}}}}
                                              else {
                                                {
                                                  NB8 X60Qx_389 = eqQ_21_sysvq0asl(name_1, (string_0_sysvq0asl){
                                                    .bytes_0 = 7164771209973425406ull, .more_0 = (&strlit_0_I4437392148863580127_ask5c81m5)}
                                                  );
                                                  if  (X60Qx_389) {
                                                    {
                                                      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_390;
                                                      {
                                                        {
                                                          if  ((!(IL64(0) < (*(&x_8)).len_0))) {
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
                                                              X60Qx_390 = (&(*(&(*(&x_8)))).data_0[IL64(0)]);
                                                              returnLabelX60Qh_618: ;}}
                                                          returnLabelX60Qh_614: ;}}
                                                      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_391;
                                                      {
                                                        {
                                                          if  ((!(IL64(1) < (*(&x_8)).len_0))) {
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
                                                              X60Qx_391 = (&(*(&(*(&x_8)))).data_0[IL64(1)]);
                                                              returnLabelX60Qh_626: ;}}
                                                          returnLabelX60Qh_622: ;}}
                                                      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_12 = distancesExpanded_0_for7lxic31((*X60Qx_390), (*X60Qx_391));
                                                      if  (X60QcanRaise_12.fld_0) {
                                                        result_63.fld_0 = X60QcanRaise_12.fld_0;
                                                        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_348 = exc_0_sysvq0asl;
                                                        exc_0_sysvq0asl = NIM_NIL;
                                                        {
                                                          {
                                                            {
                                                              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_629 = X60QcanRaise_12.fld_1;
                                                              {
                                                                if  (destX60Qh_629) {
                                                                  NB8 X60QxX60Qh_630 = arcDec_0_sysvq0asl((&(*destX60Qh_629).r_00));
                                                                  if  (X60QxX60Qh_630) {
                                                                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_629).d_00);
                                                                    deallocFixed_0_sysvq0asl(destX60Qh_629);}
                                                                  ;}
                                                                ;
                                                                returnLabelX60Qh_631: ;}}
                                                            returnLabelX60Qh_628: ;}}
                                                        exc_0_sysvq0asl = X60QexitExc_348;
                                                        return result_63;}
                                                      ;
                                                      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_157 = (&result_63.fld_1);
                                                      {
                                                        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_632 = (*X60Qlhs_157);
                                                        {
                                                          if  (destX60Qh_632) {
                                                            NB8 X60QxX60Qh_633 = arcDec_0_sysvq0asl((&(*destX60Qh_632).r_00));
                                                            if  (X60QxX60Qh_633) {
                                                              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_632).d_00);
                                                              deallocFixed_0_sysvq0asl(destX60Qh_632);}
                                                            ;}
                                                          ;
                                                          returnLabelX60Qh_634: ;}}
                                                      (*X60Qlhs_157) = X60QcanRaise_12.fld_1;
                                                      {
                                                        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_635 = (&X60QcanRaise_12.fld_1);
                                                        {
                                                          (*destX60Qh_635) = NIM_NIL;
                                                          returnLabelX60Qh_636: ;}}
                                                      {
                                                        {
                                                          {
                                                            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_639 = X60QcanRaise_12.fld_1;
                                                            {
                                                              if  (destX60Qh_639) {
                                                                NB8 X60QxX60Qh_640 = arcDec_0_sysvq0asl((&(*destX60Qh_639).r_00));
                                                                if  (X60QxX60Qh_640) {
                                                                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_639).d_00);
                                                                  deallocFixed_0_sysvq0asl(destX60Qh_639);}
                                                                ;}
                                                              ;
                                                              returnLabelX60Qh_641: ;}}
                                                          returnLabelX60Qh_638: ;}}}}
                                                  else {
                                                    {
                                                      NB8 X60Qx_392 = eqQ_21_sysvq0asl(name_1, (string_0_sysvq0asl){
                                                        .bytes_0 = 7164771209973425406ull, .more_0 = (&strlit_0_I12776076735259759917_ask5c81m5)}
                                                      );
                                                      if  (X60Qx_392) {
                                                        {
                                                          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_393;
                                                          {
                                                            {
                                                              if  ((!(IL64(0) < (*(&x_8)).len_0))) {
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
                                                                  X60Qx_393 = (&(*(&(*(&x_8)))).data_0[IL64(0)]);
                                                                  returnLabelX60Qh_649: ;}}
                                                              returnLabelX60Qh_645: ;}}
                                                          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_394;
                                                          {
                                                            {
                                                              if  ((!(IL64(1) < (*(&x_8)).len_0))) {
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
                                                                  X60Qx_394 = (&(*(&(*(&x_8)))).data_0[IL64(1)]);
                                                                  returnLabelX60Qh_657: ;}}
                                                              returnLabelX60Qh_653: ;}}
                                                          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_13 = distancesBroadcast_0_for7lxic31((*X60Qx_393), (*X60Qx_394));
                                                          if  (X60QcanRaise_13.fld_0) {
                                                            result_63.fld_0 = X60QcanRaise_13.fld_0;
                                                            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_349 = exc_0_sysvq0asl;
                                                            exc_0_sysvq0asl = NIM_NIL;
                                                            {
                                                              {
                                                                {
                                                                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_660 = X60QcanRaise_13.fld_1;
                                                                  {
                                                                    if  (destX60Qh_660) {
                                                                      NB8 X60QxX60Qh_661 = arcDec_0_sysvq0asl((&(*destX60Qh_660).r_00));
                                                                      if  (X60QxX60Qh_661) {
                                                                        eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_660).d_00);
                                                                        deallocFixed_0_sysvq0asl(destX60Qh_660);}
                                                                      ;}
                                                                    ;
                                                                    returnLabelX60Qh_662: ;}}
                                                                returnLabelX60Qh_659: ;}}
                                                            exc_0_sysvq0asl = X60QexitExc_349;
                                                            return result_63;}
                                                          ;
                                                          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_158 = (&result_63.fld_1);
                                                          {
                                                            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_663 = (*X60Qlhs_158);
                                                            {
                                                              if  (destX60Qh_663) {
                                                                NB8 X60QxX60Qh_664 = arcDec_0_sysvq0asl((&(*destX60Qh_663).r_00));
                                                                if  (X60QxX60Qh_664) {
                                                                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_663).d_00);
                                                                  deallocFixed_0_sysvq0asl(destX60Qh_663);}
                                                                ;}
                                                              ;
                                                              returnLabelX60Qh_665: ;}}
                                                          (*X60Qlhs_158) = X60QcanRaise_13.fld_1;
                                                          {
                                                            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_666 = (&X60QcanRaise_13.fld_1);
                                                            {
                                                              (*destX60Qh_666) = NIM_NIL;
                                                              returnLabelX60Qh_667: ;}}
                                                          {
                                                            {
                                                              {
                                                                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_670 = X60QcanRaise_13.fld_1;
                                                                {
                                                                  if  (destX60Qh_670) {
                                                                    NB8 X60QxX60Qh_671 = arcDec_0_sysvq0asl((&(*destX60Qh_670).r_00));
                                                                    if  (X60QxX60Qh_671) {
                                                                      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_670).d_00);
                                                                      deallocFixed_0_sysvq0asl(destX60Qh_670);}
                                                                    ;}
                                                                  ;
                                                                  returnLabelX60Qh_672: ;}}
                                                              returnLabelX60Qh_669: ;}}}}
                                                      else {
                                                        {
                                                          NB8 X60Qx_395 = eqQ_21_sysvq0asl(name_1, (string_0_sysvq0asl){
                                                            .bytes_0 = 8243112535706989310ull, .more_0 = (&strlit_0_I4932984758844727841_ask5c81m5)}
                                                          );
                                                          if  (X60Qx_395) {
                                                            {
                                                              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_396;
                                                              {
                                                                {
                                                                  if  ((!(IL64(0) < (*(&x_8)).len_0))) {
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
                                                                      X60Qx_396 = (&(*(&(*(&x_8)))).data_0[IL64(0)]);
                                                                      returnLabelX60Qh_680: ;}}
                                                                  returnLabelX60Qh_676: ;}}
                                                              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_397;
                                                              {
                                                                {
                                                                  if  ((!(IL64(1) < (*(&x_8)).len_0))) {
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
                                                                      X60Qx_397 = (&(*(&(*(&x_8)))).data_0[IL64(1)]);
                                                                      returnLabelX60Qh_688: ;}}
                                                                  returnLabelX60Qh_684: ;}}
                                                              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_14 = rbfKernel_0_for7lxic31((*X60Qx_396), (*X60Qx_397));
                                                              if  (X60QcanRaise_14.fld_0) {
                                                                result_63.fld_0 = X60QcanRaise_14.fld_0;
                                                                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_350 = exc_0_sysvq0asl;
                                                                exc_0_sysvq0asl = NIM_NIL;
                                                                {
                                                                  {
                                                                    {
                                                                      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_691 = X60QcanRaise_14.fld_1;
                                                                      {
                                                                        if  (destX60Qh_691) {
                                                                          NB8 X60QxX60Qh_692 = arcDec_0_sysvq0asl((&(*destX60Qh_691).r_00));
                                                                          if  (X60QxX60Qh_692) {
                                                                            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_691).d_00);
                                                                            deallocFixed_0_sysvq0asl(destX60Qh_691);}
                                                                          ;}
                                                                        ;
                                                                        returnLabelX60Qh_693: ;}}
                                                                    returnLabelX60Qh_690: ;}}
                                                                exc_0_sysvq0asl = X60QexitExc_350;
                                                                return result_63;}
                                                              ;
                                                              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_159 = (&result_63.fld_1);
                                                              {
                                                                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_694 = (*X60Qlhs_159);
                                                                {
                                                                  if  (destX60Qh_694) {
                                                                    NB8 X60QxX60Qh_695 = arcDec_0_sysvq0asl((&(*destX60Qh_694).r_00));
                                                                    if  (X60QxX60Qh_695) {
                                                                      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_694).d_00);
                                                                      deallocFixed_0_sysvq0asl(destX60Qh_694);}
                                                                    ;}
                                                                  ;
                                                                  returnLabelX60Qh_696: ;}}
                                                              (*X60Qlhs_159) = X60QcanRaise_14.fld_1;
                                                              {
                                                                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_697 = (&X60QcanRaise_14.fld_1);
                                                                {
                                                                  (*destX60Qh_697) = NIM_NIL;
                                                                  returnLabelX60Qh_698: ;}}
                                                              {
                                                                {
                                                                  {
                                                                    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_701 = X60QcanRaise_14.fld_1;
                                                                    {
                                                                      if  (destX60Qh_701) {
                                                                        NB8 X60QxX60Qh_702 = arcDec_0_sysvq0asl((&(*destX60Qh_701).r_00));
                                                                        if  (X60QxX60Qh_702) {
                                                                          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_701).d_00);
                                                                          deallocFixed_0_sysvq0asl(destX60Qh_701);}
                                                                        ;}
                                                                      ;
                                                                      returnLabelX60Qh_703: ;}}
                                                                  returnLabelX60Qh_700: ;}}}}
                                                          else {
                                                            {
                                                              NB8 X60Qx_398 = eqQ_21_sysvq0asl(name_1, (string_0_sysvq0asl){
                                                                .bytes_0 = 3271142103541834750ull, .more_0 = (&strlit_0_I729451922777933134_ask5c81m5)}
                                                              );
                                                              if  (X60Qx_398) {
                                                                {
                                                                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_399;
                                                                  {
                                                                    {
                                                                      if  ((!(IL64(0) < (*(&x_8)).len_0))) {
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
                                                                          X60Qx_399 = (&(*(&(*(&x_8)))).data_0[IL64(0)]);
                                                                          returnLabelX60Qh_711: ;}}
                                                                      returnLabelX60Qh_707: ;}}
                                                                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_400;
                                                                  {
                                                                    {
                                                                      if  ((!(IL64(1) < (*(&x_8)).len_0))) {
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
                                                                          X60Qx_400 = (&(*(&(*(&x_8)))).data_0[IL64(1)]);
                                                                          returnLabelX60Qh_719: ;}}
                                                                      returnLabelX60Qh_715: ;}}
                                                                  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_15 = cosineSimilarity_0_for7lxic31((*X60Qx_399), (*X60Qx_400));
                                                                  if  (X60QcanRaise_15.fld_0) {
                                                                    result_63.fld_0 = X60QcanRaise_15.fld_0;
                                                                    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_351 = exc_0_sysvq0asl;
                                                                    exc_0_sysvq0asl = NIM_NIL;
                                                                    {
                                                                      {
                                                                        {
                                                                          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_722 = X60QcanRaise_15.fld_1;
                                                                          {
                                                                            if  (destX60Qh_722) {
                                                                              NB8 X60QxX60Qh_723 = arcDec_0_sysvq0asl((&(*destX60Qh_722).r_00));
                                                                              if  (X60QxX60Qh_723) {
                                                                                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_722).d_00);
                                                                                deallocFixed_0_sysvq0asl(destX60Qh_722);}
                                                                              ;}
                                                                            ;
                                                                            returnLabelX60Qh_724: ;}}
                                                                        returnLabelX60Qh_721: ;}}
                                                                    exc_0_sysvq0asl = X60QexitExc_351;
                                                                    return result_63;}
                                                                  ;
                                                                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_160 = (&result_63.fld_1);
                                                                  {
                                                                    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_725 = (*X60Qlhs_160);
                                                                    {
                                                                      if  (destX60Qh_725) {
                                                                        NB8 X60QxX60Qh_726 = arcDec_0_sysvq0asl((&(*destX60Qh_725).r_00));
                                                                        if  (X60QxX60Qh_726) {
                                                                          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_725).d_00);
                                                                          deallocFixed_0_sysvq0asl(destX60Qh_725);}
                                                                        ;}
                                                                      ;
                                                                      returnLabelX60Qh_727: ;}}
                                                                  (*X60Qlhs_160) = X60QcanRaise_15.fld_1;
                                                                  {
                                                                    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_728 = (&X60QcanRaise_15.fld_1);
                                                                    {
                                                                      (*destX60Qh_728) = NIM_NIL;
                                                                      returnLabelX60Qh_729: ;}}
                                                                  {
                                                                    {
                                                                      {
                                                                        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_732 = X60QcanRaise_15.fld_1;
                                                                        {
                                                                          if  (destX60Qh_732) {
                                                                            NB8 X60QxX60Qh_733 = arcDec_0_sysvq0asl((&(*destX60Qh_732).r_00));
                                                                            if  (X60QxX60Qh_733) {
                                                                              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_732).d_00);
                                                                              deallocFixed_0_sysvq0asl(destX60Qh_732);}
                                                                            ;}
                                                                          ;
                                                                          returnLabelX60Qh_734: ;}}
                                                                      returnLabelX60Qh_731: ;}}}}
                                                              else {
                                                                {
                                                                  NB8 X60Qx_401 = eqQ_21_sysvq0asl(name_1, (string_0_sysvq0asl){
                                                                    .bytes_0 = 7019267257158034430ull, .more_0 = (&strlit_0_I325214212585257896_ask5c81m5)}
                                                                  );
                                                                  if  (X60Qx_401) {
                                                                    {
                                                                      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_402;
                                                                      {
                                                                        {
                                                                          if  ((!(IL64(0) < (*(&x_8)).len_0))) {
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
                                                                              X60Qx_402 = (&(*(&(*(&x_8)))).data_0[IL64(0)]);
                                                                              returnLabelX60Qh_742: ;}}
                                                                          returnLabelX60Qh_738: ;}}
                                                                      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_16 = covariance_0_for7lxic31((*X60Qx_402));
                                                                      if  (X60QcanRaise_16.fld_0) {
                                                                        result_63.fld_0 = X60QcanRaise_16.fld_0;
                                                                        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_352 = exc_0_sysvq0asl;
                                                                        exc_0_sysvq0asl = NIM_NIL;
                                                                        {
                                                                          {
                                                                            {
                                                                              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_745 = X60QcanRaise_16.fld_1;
                                                                              {
                                                                                if  (destX60Qh_745) {
                                                                                  NB8 X60QxX60Qh_746 = arcDec_0_sysvq0asl((&(*destX60Qh_745).r_00));
                                                                                  if  (X60QxX60Qh_746) {
                                                                                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_745).d_00);
                                                                                    deallocFixed_0_sysvq0asl(destX60Qh_745);}
                                                                                  ;}
                                                                                ;
                                                                                returnLabelX60Qh_747: ;}}
                                                                            returnLabelX60Qh_744: ;}}
                                                                        exc_0_sysvq0asl = X60QexitExc_352;
                                                                        return result_63;}
                                                                      ;
                                                                      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_161 = (&result_63.fld_1);
                                                                      {
                                                                        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_748 = (*X60Qlhs_161);
                                                                        {
                                                                          if  (destX60Qh_748) {
                                                                            NB8 X60QxX60Qh_749 = arcDec_0_sysvq0asl((&(*destX60Qh_748).r_00));
                                                                            if  (X60QxX60Qh_749) {
                                                                              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_748).d_00);
                                                                              deallocFixed_0_sysvq0asl(destX60Qh_748);}
                                                                            ;}
                                                                          ;
                                                                          returnLabelX60Qh_750: ;}}
                                                                      (*X60Qlhs_161) = X60QcanRaise_16.fld_1;
                                                                      {
                                                                        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_751 = (&X60QcanRaise_16.fld_1);
                                                                        {
                                                                          (*destX60Qh_751) = NIM_NIL;
                                                                          returnLabelX60Qh_752: ;}}
                                                                      {
                                                                        {
                                                                          {
                                                                            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_755 = X60QcanRaise_16.fld_1;
                                                                            {
                                                                              if  (destX60Qh_755) {
                                                                                NB8 X60QxX60Qh_756 = arcDec_0_sysvq0asl((&(*destX60Qh_755).r_00));
                                                                                if  (X60QxX60Qh_756) {
                                                                                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_755).d_00);
                                                                                  deallocFixed_0_sysvq0asl(destX60Qh_755);}
                                                                                ;}
                                                                              ;
                                                                              returnLabelX60Qh_757: ;}}
                                                                          returnLabelX60Qh_754: ;}}}}
                                                                  else {
                                                                    {
                                                                      NB8 X60Qx_403 = eqQ_21_sysvq0asl(name_1, (string_0_sysvq0asl){
                                                                        .bytes_0 = 3271705053545590270ull, .more_0 = (&strlit_0_I4953109534709556725_ask5c81m5)}
                                                                      );
                                                                      if  (X60Qx_403) {
                                                                        {
                                                                          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_404;
                                                                          {
                                                                            {
                                                                              if  ((!(IL64(0) < (*(&x_8)).len_0))) {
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
                                                                                  X60Qx_404 = (&(*(&(*(&x_8)))).data_0[IL64(0)]);
                                                                                  returnLabelX60Qh_765: ;}}
                                                                              returnLabelX60Qh_761: ;}}
                                                                          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_17 = movingAverage_0_for7lxic31((*X60Qx_404));
                                                                          if  (X60QcanRaise_17.fld_0) {
                                                                            result_63.fld_0 = X60QcanRaise_17.fld_0;
                                                                            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_353 = exc_0_sysvq0asl;
                                                                            exc_0_sysvq0asl = NIM_NIL;
                                                                            {
                                                                              {
                                                                                {
                                                                                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_768 = X60QcanRaise_17.fld_1;
                                                                                  {
                                                                                    if  (destX60Qh_768) {
                                                                                      NB8 X60QxX60Qh_769 = arcDec_0_sysvq0asl((&(*destX60Qh_768).r_00));
                                                                                      if  (X60QxX60Qh_769) {
                                                                                        eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_768).d_00);
                                                                                        deallocFixed_0_sysvq0asl(destX60Qh_768);}
                                                                                      ;}
                                                                                    ;
                                                                                    returnLabelX60Qh_770: ;}}
                                                                                returnLabelX60Qh_767: ;}}
                                                                            exc_0_sysvq0asl = X60QexitExc_353;
                                                                            return result_63;}
                                                                          ;
                                                                          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_162 = (&result_63.fld_1);
                                                                          {
                                                                            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_771 = (*X60Qlhs_162);
                                                                            {
                                                                              if  (destX60Qh_771) {
                                                                                NB8 X60QxX60Qh_772 = arcDec_0_sysvq0asl((&(*destX60Qh_771).r_00));
                                                                                if  (X60QxX60Qh_772) {
                                                                                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_771).d_00);
                                                                                  deallocFixed_0_sysvq0asl(destX60Qh_771);}
                                                                                ;}
                                                                              ;
                                                                              returnLabelX60Qh_773: ;}}
                                                                          (*X60Qlhs_162) = X60QcanRaise_17.fld_1;
                                                                          {
                                                                            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_774 = (&X60QcanRaise_17.fld_1);
                                                                            {
                                                                              (*destX60Qh_774) = NIM_NIL;
                                                                              returnLabelX60Qh_775: ;}}
                                                                          {
                                                                            {
                                                                              {
                                                                                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_778 = X60QcanRaise_17.fld_1;
                                                                                {
                                                                                  if  (destX60Qh_778) {
                                                                                    NB8 X60QxX60Qh_779 = arcDec_0_sysvq0asl((&(*destX60Qh_778).r_00));
                                                                                    if  (X60QxX60Qh_779) {
                                                                                      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_778).d_00);
                                                                                      deallocFixed_0_sysvq0asl(destX60Qh_778);}
                                                                                    ;}
                                                                                  ;
                                                                                  returnLabelX60Qh_780: ;}}
                                                                              returnLabelX60Qh_777: ;}}}}
                                                                      else {
                                                                        {
                                                                          NB8 X60Qx_405 = eqQ_21_sysvq0asl(name_1, (string_0_sysvq0asl){
                                                                            .bytes_0 = 8032844418714334462ull, .more_0 = (&strlit_0_I9411970449297982715_ask5c81m5)}
                                                                          );
                                                                          if  (X60Qx_405) {
                                                                            {
                                                                              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_406;
                                                                              {
                                                                                {
                                                                                  if  ((!(IL64(0) < (*(&x_8)).len_0))) {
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
                                                                                      X60Qx_406 = (&(*(&(*(&x_8)))).data_0[IL64(0)]);
                                                                                      returnLabelX60Qh_788: ;}}
                                                                                  returnLabelX60Qh_784: ;}}
                                                                              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_407;
                                                                              {
                                                                                {
                                                                                  if  ((!(IL64(1) < (*(&x_8)).len_0))) {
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
                                                                                      X60Qx_407 = (&(*(&(*(&x_8)))).data_0[IL64(1)]);
                                                                                      returnLabelX60Qh_796: ;}}
                                                                                  returnLabelX60Qh_792: ;}}
                                                                              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_18 = trapezoid_0_for7lxic31((*X60Qx_406), (*X60Qx_407));
                                                                              if  (X60QcanRaise_18.fld_0) {
                                                                                result_63.fld_0 = X60QcanRaise_18.fld_0;
                                                                                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_354 = exc_0_sysvq0asl;
                                                                                exc_0_sysvq0asl = NIM_NIL;
                                                                                {
                                                                                  {
                                                                                    {
                                                                                      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_799 = X60QcanRaise_18.fld_1;
                                                                                      {
                                                                                        if  (destX60Qh_799) {
                                                                                          NB8 X60QxX60Qh_800 = arcDec_0_sysvq0asl((&(*destX60Qh_799).r_00));
                                                                                          if  (X60QxX60Qh_800) {
                                                                                            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_799).d_00);
                                                                                            deallocFixed_0_sysvq0asl(destX60Qh_799);}
                                                                                          ;}
                                                                                        ;
                                                                                        returnLabelX60Qh_801: ;}}
                                                                                    returnLabelX60Qh_798: ;}}
                                                                                exc_0_sysvq0asl = X60QexitExc_354;
                                                                                return result_63;}
                                                                              ;
                                                                              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_163 = (&result_63.fld_1);
                                                                              {
                                                                                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_802 = (*X60Qlhs_163);
                                                                                {
                                                                                  if  (destX60Qh_802) {
                                                                                    NB8 X60QxX60Qh_803 = arcDec_0_sysvq0asl((&(*destX60Qh_802).r_00));
                                                                                    if  (X60QxX60Qh_803) {
                                                                                      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_802).d_00);
                                                                                      deallocFixed_0_sysvq0asl(destX60Qh_802);}
                                                                                    ;}
                                                                                  ;
                                                                                  returnLabelX60Qh_804: ;}}
                                                                              (*X60Qlhs_163) = X60QcanRaise_18.fld_1;
                                                                              {
                                                                                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_805 = (&X60QcanRaise_18.fld_1);
                                                                                {
                                                                                  (*destX60Qh_805) = NIM_NIL;
                                                                                  returnLabelX60Qh_806: ;}}
                                                                              {
                                                                                {
                                                                                  {
                                                                                    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_809 = X60QcanRaise_18.fld_1;
                                                                                    {
                                                                                      if  (destX60Qh_809) {
                                                                                        NB8 X60QxX60Qh_810 = arcDec_0_sysvq0asl((&(*destX60Qh_809).r_00));
                                                                                        if  (X60QxX60Qh_810) {
                                                                                          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_809).d_00);
                                                                                          deallocFixed_0_sysvq0asl(destX60Qh_809);}
                                                                                        ;}
                                                                                      ;
                                                                                      returnLabelX60Qh_811: ;}}
                                                                                  returnLabelX60Qh_808: ;}}}}
                                                                          else {
                                                                            {
                                                                              NB8 X60Qx_408 = eqQ_21_sysvq0asl(name_1, (string_0_sysvq0asl){
                                                                                .bytes_0 = 7809649073231062014ull, .more_0 = (&strlit_0_I13871799003849920114_ask5c81m5)}
                                                                              );
                                                                              if  (X60Qx_408) {
                                                                                {
                                                                                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_409;
                                                                                  {
                                                                                    {
                                                                                      if  ((!(IL64(0) < (*(&x_8)).len_0))) {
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
                                                                                          X60Qx_409 = (&(*(&(*(&x_8)))).data_0[IL64(0)]);
                                                                                          returnLabelX60Qh_819: ;}}
                                                                                      returnLabelX60Qh_815: ;}}
                                                                                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_410;
                                                                                  {
                                                                                    {
                                                                                      if  ((!(IL64(1) < (*(&x_8)).len_0))) {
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
                                                                                          X60Qx_410 = (&(*(&(*(&x_8)))).data_0[IL64(1)]);
                                                                                          returnLabelX60Qh_827: ;}}
                                                                                      returnLabelX60Qh_823: ;}}
                                                                                  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_19 = centralDifference_0_for7lxic31((*X60Qx_409), (*X60Qx_410));
                                                                                  if  (X60QcanRaise_19.fld_0) {
                                                                                    result_63.fld_0 = X60QcanRaise_19.fld_0;
                                                                                    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_355 = exc_0_sysvq0asl;
                                                                                    exc_0_sysvq0asl = NIM_NIL;
                                                                                    {
                                                                                      {
                                                                                        {
                                                                                          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_830 = X60QcanRaise_19.fld_1;
                                                                                          {
                                                                                            if  (destX60Qh_830) {
                                                                                              NB8 X60QxX60Qh_831 = arcDec_0_sysvq0asl((&(*destX60Qh_830).r_00));
                                                                                              if  (X60QxX60Qh_831) {
                                                                                                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_830).d_00);
                                                                                                deallocFixed_0_sysvq0asl(destX60Qh_830);}
                                                                                              ;}
                                                                                            ;
                                                                                            returnLabelX60Qh_832: ;}}
                                                                                        returnLabelX60Qh_829: ;}}
                                                                                    exc_0_sysvq0asl = X60QexitExc_355;
                                                                                    return result_63;}
                                                                                  ;
                                                                                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_164 = (&result_63.fld_1);
                                                                                  {
                                                                                    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_833 = (*X60Qlhs_164);
                                                                                    {
                                                                                      if  (destX60Qh_833) {
                                                                                        NB8 X60QxX60Qh_834 = arcDec_0_sysvq0asl((&(*destX60Qh_833).r_00));
                                                                                        if  (X60QxX60Qh_834) {
                                                                                          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_833).d_00);
                                                                                          deallocFixed_0_sysvq0asl(destX60Qh_833);}
                                                                                        ;}
                                                                                      ;
                                                                                      returnLabelX60Qh_835: ;}}
                                                                                  (*X60Qlhs_164) = X60QcanRaise_19.fld_1;
                                                                                  {
                                                                                    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_836 = (&X60QcanRaise_19.fld_1);
                                                                                    {
                                                                                      (*destX60Qh_836) = NIM_NIL;
                                                                                      returnLabelX60Qh_837: ;}}
                                                                                  {
                                                                                    {
                                                                                      {
                                                                                        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_840 = X60QcanRaise_19.fld_1;
                                                                                        {
                                                                                          if  (destX60Qh_840) {
                                                                                            NB8 X60QxX60Qh_841 = arcDec_0_sysvq0asl((&(*destX60Qh_840).r_00));
                                                                                            if  (X60QxX60Qh_841) {
                                                                                              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_840).d_00);
                                                                                              deallocFixed_0_sysvq0asl(destX60Qh_840);}
                                                                                            ;}
                                                                                          ;
                                                                                          returnLabelX60Qh_842: ;}}
                                                                                      returnLabelX60Qh_839: ;}}}}
                                                                              else {
                                                                                {
                                                                                  NB8 X60Qx_411 = eqQ_21_sysvq0asl(name_1, (string_0_sysvq0asl){
                                                                                    .bytes_0 = 504329761284ull, .more_0 = NIM_NIL}
                                                                                  );
                                                                                  if  (X60Qx_411) {
                                                                                    {
                                                                                      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_412;
                                                                                      {
                                                                                        {
                                                                                          if  ((!(IL64(0) < (*(&x_8)).len_0))) {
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
                                                                                              X60Qx_412 = (&(*(&(*(&x_8)))).data_0[IL64(0)]);
                                                                                              returnLabelX60Qh_850: ;}}
                                                                                          returnLabelX60Qh_846: ;}}
                                                                                      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_20;
                                                                                      {
                                                                                        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* zX60Qh_851 = (*X60Qx_412);
                                                                                        {
                                                                                          {
                                                                                            {
                                                                                              {
                                                                                                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_860 = (&(*(&X60QcanRaise_20)).fld_1);
                                                                                                {
                                                                                                  (*destX60Qh_860) = NIM_NIL;
                                                                                                  returnLabelX60Qh_861: ;}}
                                                                                              returnLabelX60Qh_859: ;}}
                                                                                          X60QcanRaise_20.fld_0 = IL64(0);
                                                                                          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaiseX60Qh_853 = maximum_1_witlvx8bf(zX60Qh_851, IL64(0));
                                                                                          if  (X60QcanRaiseX60Qh_853.fld_0) {
                                                                                            X60QcanRaise_20.fld_0 = X60QcanRaiseX60Qh_853.fld_0;
                                                                                            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_854 = exc_0_sysvq0asl;
                                                                                            exc_0_sysvq0asl = NIM_NIL;
                                                                                            {
                                                                                              {
                                                                                                {
                                                                                                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_864 = X60QcanRaiseX60Qh_853.fld_1;
                                                                                                  {
                                                                                                    if  (destX60Qh_864) {
                                                                                                      NB8 X60QxX60Qh_865 = arcDec_0_sysvq0asl((&(*destX60Qh_864).r_00));
                                                                                                      if  (X60QxX60Qh_865) {
                                                                                                        eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_864).d_00);
                                                                                                        deallocFixed_0_sysvq0asl(destX60Qh_864);}
                                                                                                      ;}
                                                                                                    ;
                                                                                                    returnLabelX60Qh_866: ;}}
                                                                                                returnLabelX60Qh_863: ;}}
                                                                                            exc_0_sysvq0asl = X60QexitExcX60Qh_854;
                                                                                            goto returnLabelX60Qh_857;}
                                                                                          ;
                                                                                          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60QlhsX60Qh_855 = (&X60QcanRaise_20.fld_1);
                                                                                          {
                                                                                            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_867 = (*X60QlhsX60Qh_855);
                                                                                            {
                                                                                              if  (destX60Qh_867) {
                                                                                                NB8 X60QxX60Qh_868 = arcDec_0_sysvq0asl((&(*destX60Qh_867).r_00));
                                                                                                if  (X60QxX60Qh_868) {
                                                                                                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_867).d_00);
                                                                                                  deallocFixed_0_sysvq0asl(destX60Qh_867);}
                                                                                                ;}
                                                                                              ;
                                                                                              returnLabelX60Qh_869: ;}}
                                                                                          (*X60QlhsX60Qh_855) = X60QcanRaiseX60Qh_853.fld_1;
                                                                                          {
                                                                                            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_870 = (&X60QcanRaiseX60Qh_853.fld_1);
                                                                                            {
                                                                                              (*destX60Qh_870) = NIM_NIL;
                                                                                              returnLabelX60Qh_871: ;}}
                                                                                          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_856 = exc_0_sysvq0asl;
                                                                                          exc_0_sysvq0asl = NIM_NIL;
                                                                                          {
                                                                                            {
                                                                                              {
                                                                                                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_874 = X60QcanRaiseX60Qh_853.fld_1;
                                                                                                {
                                                                                                  if  (destX60Qh_874) {
                                                                                                    NB8 X60QxX60Qh_875 = arcDec_0_sysvq0asl((&(*destX60Qh_874).r_00));
                                                                                                    if  (X60QxX60Qh_875) {
                                                                                                      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_874).d_00);
                                                                                                      deallocFixed_0_sysvq0asl(destX60Qh_874);}
                                                                                                    ;}
                                                                                                  ;
                                                                                                  returnLabelX60Qh_876: ;}}
                                                                                              returnLabelX60Qh_873: ;}}
                                                                                          exc_0_sysvq0asl = X60QexitExcX60Qh_856;
                                                                                          returnLabelX60Qh_857: ;}}
                                                                                      if  (X60QcanRaise_20.fld_0) {
                                                                                        result_63.fld_0 = X60QcanRaise_20.fld_0;
                                                                                        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_356 = exc_0_sysvq0asl;
                                                                                        exc_0_sysvq0asl = NIM_NIL;
                                                                                        {
                                                                                          {
                                                                                            {
                                                                                              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_879 = X60QcanRaise_20.fld_1;
                                                                                              {
                                                                                                if  (destX60Qh_879) {
                                                                                                  NB8 X60QxX60Qh_880 = arcDec_0_sysvq0asl((&(*destX60Qh_879).r_00));
                                                                                                  if  (X60QxX60Qh_880) {
                                                                                                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_879).d_00);
                                                                                                    deallocFixed_0_sysvq0asl(destX60Qh_879);}
                                                                                                  ;}
                                                                                                ;
                                                                                                returnLabelX60Qh_881: ;}}
                                                                                            returnLabelX60Qh_878: ;}}
                                                                                        exc_0_sysvq0asl = X60QexitExc_356;
                                                                                        return result_63;}
                                                                                      ;
                                                                                      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_165 = (&result_63.fld_1);
                                                                                      {
                                                                                        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_882 = (*X60Qlhs_165);
                                                                                        {
                                                                                          if  (destX60Qh_882) {
                                                                                            NB8 X60QxX60Qh_883 = arcDec_0_sysvq0asl((&(*destX60Qh_882).r_00));
                                                                                            if  (X60QxX60Qh_883) {
                                                                                              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_882).d_00);
                                                                                              deallocFixed_0_sysvq0asl(destX60Qh_882);}
                                                                                            ;}
                                                                                          ;
                                                                                          returnLabelX60Qh_884: ;}}
                                                                                      (*X60Qlhs_165) = X60QcanRaise_20.fld_1;
                                                                                      {
                                                                                        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_885 = (&X60QcanRaise_20.fld_1);
                                                                                        {
                                                                                          (*destX60Qh_885) = NIM_NIL;
                                                                                          returnLabelX60Qh_886: ;}}
                                                                                      {
                                                                                        {
                                                                                          {
                                                                                            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_889 = X60QcanRaise_20.fld_1;
                                                                                            {
                                                                                              if  (destX60Qh_889) {
                                                                                                NB8 X60QxX60Qh_890 = arcDec_0_sysvq0asl((&(*destX60Qh_889).r_00));
                                                                                                if  (X60QxX60Qh_890) {
                                                                                                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_889).d_00);
                                                                                                  deallocFixed_0_sysvq0asl(destX60Qh_889);}
                                                                                                ;}
                                                                                              ;
                                                                                              returnLabelX60Qh_891: ;}}
                                                                                          returnLabelX60Qh_888: ;}}}}
                                                                                  else {
                                                                                    {
                                                                                      NB8 X60Qx_413 = eqQ_21_sysvq0asl(name_1, (string_0_sysvq0asl){
                                                                                        .bytes_0 = 7794998024956635390ull, .more_0 = (&strlit_0_I10819035596826617044_ask5c81m5)}
                                                                                      );
                                                                                      if  (X60Qx_413) {
                                                                                        {
                                                                                          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_414;
                                                                                          {
                                                                                            {
                                                                                              if  ((!(IL64(0) < (*(&x_8)).len_0))) {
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
                                                                                                  X60Qx_414 = (&(*(&(*(&x_8)))).data_0[IL64(0)]);
                                                                                                  returnLabelX60Qh_899: ;}}
                                                                                              returnLabelX60Qh_895: ;}}
                                                                                          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_415;
                                                                                          {
                                                                                            {
                                                                                              if  ((!(IL64(1) < (*(&x_8)).len_0))) {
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
                                                                                                  X60Qx_415 = (&(*(&(*(&x_8)))).data_0[IL64(1)]);
                                                                                                  returnLabelX60Qh_907: ;}}
                                                                                              returnLabelX60Qh_903: ;}}
                                                                                          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_21 = hingeLoss_0_for7lxic31((*X60Qx_414), (*X60Qx_415));
                                                                                          if  (X60QcanRaise_21.fld_0) {
                                                                                            result_63.fld_0 = X60QcanRaise_21.fld_0;
                                                                                            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_357 = exc_0_sysvq0asl;
                                                                                            exc_0_sysvq0asl = NIM_NIL;
                                                                                            {
                                                                                              {
                                                                                                {
                                                                                                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_910 = X60QcanRaise_21.fld_1;
                                                                                                  {
                                                                                                    if  (destX60Qh_910) {
                                                                                                      NB8 X60QxX60Qh_911 = arcDec_0_sysvq0asl((&(*destX60Qh_910).r_00));
                                                                                                      if  (X60QxX60Qh_911) {
                                                                                                        eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_910).d_00);
                                                                                                        deallocFixed_0_sysvq0asl(destX60Qh_910);}
                                                                                                      ;}
                                                                                                    ;
                                                                                                    returnLabelX60Qh_912: ;}}
                                                                                                returnLabelX60Qh_909: ;}}
                                                                                            exc_0_sysvq0asl = X60QexitExc_357;
                                                                                            return result_63;}
                                                                                          ;
                                                                                          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_166 = (&result_63.fld_1);
                                                                                          {
                                                                                            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_913 = (*X60Qlhs_166);
                                                                                            {
                                                                                              if  (destX60Qh_913) {
                                                                                                NB8 X60QxX60Qh_914 = arcDec_0_sysvq0asl((&(*destX60Qh_913).r_00));
                                                                                                if  (X60QxX60Qh_914) {
                                                                                                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_913).d_00);
                                                                                                  deallocFixed_0_sysvq0asl(destX60Qh_913);}
                                                                                                ;}
                                                                                              ;
                                                                                              returnLabelX60Qh_915: ;}}
                                                                                          (*X60Qlhs_166) = X60QcanRaise_21.fld_1;
                                                                                          {
                                                                                            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_916 = (&X60QcanRaise_21.fld_1);
                                                                                            {
                                                                                              (*destX60Qh_916) = NIM_NIL;
                                                                                              returnLabelX60Qh_917: ;}}
                                                                                          {
                                                                                            {
                                                                                              eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_21.fld_1);
                                                                                              returnLabelX60Qh_919: ;}}}}
                                                                                      else {
                                                                                        {
                                                                                          NB8 X60Qx_416 = eqQ_21_sysvq0asl(name_1, (string_0_sysvq0asl){
                                                                                            .bytes_0 = 8246140878543676414ull, .more_0 = (&strlit_0_I7410581200264856537_ask5c81m5)}
                                                                                          );
                                                                                          if  (X60Qx_416) {
                                                                                            {
                                                                                              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_417 = getQ_8_I9q6vih1_ask5c81m5((&x_8), IL64(0));
                                                                                              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_418 = getQ_8_I9q6vih1_ask5c81m5((&x_8), IL64(1));
                                                                                              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_22 = clipProbabilities_0_for7lxic31((*X60Qx_417), (*X60Qx_418));
                                                                                              if  (X60QcanRaise_22.fld_0) {
                                                                                                result_63.fld_0 = X60QcanRaise_22.fld_0;
                                                                                                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_358 = exc_0_sysvq0asl;
                                                                                                exc_0_sysvq0asl = NIM_NIL;
                                                                                                {
                                                                                                  {
                                                                                                    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_22.fld_1);
                                                                                                    returnLabelX60Qh_921: ;}}
                                                                                                exc_0_sysvq0asl = X60QexitExc_358;
                                                                                                return result_63;}
                                                                                              ;
                                                                                              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_167 = (&result_63.fld_1);
                                                                                              eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_167));
                                                                                              (*X60Qlhs_167) = X60QcanRaise_22.fld_1;
                                                                                              {
                                                                                                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_922 = (&X60QcanRaise_22.fld_1);
                                                                                                {
                                                                                                  (*destX60Qh_922) = NIM_NIL;
                                                                                                  returnLabelX60Qh_923: ;}}
                                                                                              {
                                                                                                {
                                                                                                  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_22.fld_1);
                                                                                                  returnLabelX60Qh_925: ;}}}}
                                                                                          else {
                                                                                            {
                                                                                              NB8 X60Qx_419 = eqQ_21_sysvq0asl(name_1, (string_0_sysvq0asl){
                                                                                                .bytes_0 = 7161130730999996926ull, .more_0 = (&strlit_0_I17924262596340080068_ask5c81m5)}
                                                                                              );
                                                                                              if  (X60Qx_419) {
                                                                                                {
                                                                                                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_420 = getQ_8_I9q6vih1_ask5c81m5((&x_8), IL64(0));
                                                                                                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_421 = getQ_8_I9q6vih1_ask5c81m5((&x_8), IL64(1));
                                                                                                  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_23 = accuracy_0_for7lxic31((*X60Qx_420), (*X60Qx_421));
                                                                                                  if  (X60QcanRaise_23.fld_0) {
                                                                                                    result_63.fld_0 = X60QcanRaise_23.fld_0;
                                                                                                    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_359 = exc_0_sysvq0asl;
                                                                                                    exc_0_sysvq0asl = NIM_NIL;
                                                                                                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_23);
                                                                                                    exc_0_sysvq0asl = X60QexitExc_359;
                                                                                                    return result_63;}
                                                                                                  ;
                                                                                                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_168 = (&result_63.fld_1);
                                                                                                  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_168));
                                                                                                  (*X60Qlhs_168) = X60QcanRaise_23.fld_1;
                                                                                                  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_23.fld_1));
                                                                                                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_23);}}
                                                                                              else {
                                                                                                {
                                                                                                  NB8 X60Qx_422 = eqQ_21_sysvq0asl(name_1, (string_0_sysvq0asl){
                                                                                                    .bytes_0 = 8390039174999076615ull, .more_0 = NIM_NIL}
                                                                                                  );
                                                                                                  if  (X60Qx_422) {
                                                                                                    {
                                                                                                      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_423 = getQ_8_I9q6vih1_ask5c81m5((&x_8), IL64(0));
                                                                                                      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_24 = oneHot_0_for7lxic31((*X60Qx_423));
                                                                                                      if  (X60QcanRaise_24.fld_0) {
                                                                                                        result_63.fld_0 = X60QcanRaise_24.fld_0;
                                                                                                        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_360 = exc_0_sysvq0asl;
                                                                                                        exc_0_sysvq0asl = NIM_NIL;
                                                                                                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_24);
                                                                                                        exc_0_sysvq0asl = X60QexitExc_360;
                                                                                                        return result_63;}
                                                                                                      ;
                                                                                                      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_169 = (&result_63.fld_1);
                                                                                                      eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_169));
                                                                                                      (*X60Qlhs_169) = X60QcanRaise_24.fld_1;
                                                                                                      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_24.fld_1));
                                                                                                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_24);}}
                                                                                                  else {
                                                                                                    {
                                                                                                      NB8 X60Qx_424 = eqQ_21_sysvq0asl(name_1, (string_0_sysvq0asl){
                                                                                                        .bytes_0 = 8386662811013640446ull, .more_0 = (&strlit_0_I4555628805564711903_ask5c81m5)}
                                                                                                      );
                                                                                                      if  (X60Qx_424) {
                                                                                                        {
                                                                                                          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_425 = getQ_8_I9q6vih1_ask5c81m5((&x_8), IL64(0));
                                                                                                          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_25 = predictClass_0_for7lxic31((*X60Qx_425));
                                                                                                          if  (X60QcanRaise_25.fld_0) {
                                                                                                            result_63.fld_0 = X60QcanRaise_25.fld_0;
                                                                                                            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_361 = exc_0_sysvq0asl;
                                                                                                            exc_0_sysvq0asl = NIM_NIL;
                                                                                                            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_25);
                                                                                                            exc_0_sysvq0asl = X60QexitExc_361;
                                                                                                            return result_63;}
                                                                                                          ;
                                                                                                          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_170 = (&result_63.fld_1);
                                                                                                          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_170));
                                                                                                          (*X60Qlhs_170) = X60QcanRaise_25.fld_1;
                                                                                                          eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_25.fld_1));
                                                                                                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_25);}}
                                                                                                      else {
                                                                                                        {
                                                                                                          NB8 X60Qx_426 = eqQ_21_sysvq0asl(name_1, (string_0_sysvq0asl){
                                                                                                            .bytes_0 = 8391162072656080638ull, .more_0 = (&strlit_0_I3784232928476833903_ask5c81m5)}
                                                                                                          );
                                                                                                          if  (X60Qx_426) {
                                                                                                            {
                                                                                                              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_427 = getQ_8_I9q6vih1_ask5c81m5((&x_8), IL64(0));
                                                                                                              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_428 = getQ_8_I9q6vih1_ask5c81m5((&x_8), IL64(1));
                                                                                                              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_26 = nearestCentre_0_for7lxic31((*X60Qx_427), (*X60Qx_428));
                                                                                                              if  (X60QcanRaise_26.fld_0) {
                                                                                                                result_63.fld_0 = X60QcanRaise_26.fld_0;
                                                                                                                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_362 = exc_0_sysvq0asl;
                                                                                                                exc_0_sysvq0asl = NIM_NIL;
                                                                                                                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_26);
                                                                                                                exc_0_sysvq0asl = X60QexitExc_362;
                                                                                                                return result_63;}
                                                                                                              ;
                                                                                                              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_171 = (&result_63.fld_1);
                                                                                                              eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_171));
                                                                                                              (*X60Qlhs_171) = X60QcanRaise_26.fld_1;
                                                                                                              eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_26.fld_1));
                                                                                                              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_26);}}
                                                                                                          else {
                                                                                                            {
                                                                                                              NB8 X60Qx_429 = eqQ_21_sysvq0asl(name_1, (string_0_sysvq0asl){
                                                                                                                .bytes_0 = 7578839528055468286ull, .more_0 = (&strlit_0_I13642481264996146936_ask5c81m5)}
                                                                                                              );
                                                                                                              if  (X60Qx_429) {
                                                                                                                {
                                                                                                                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_430 = getQ_8_I9q6vih1_ask5c81m5((&x_8), IL64(0));
                                                                                                                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_431 = getQ_8_I9q6vih1_ask5c81m5((&x_8), IL64(1));
                                                                                                                  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_27 = powerIteration_0_for7lxic31((*X60Qx_430), (*X60Qx_431));
                                                                                                                  if  (X60QcanRaise_27.fld_0) {
                                                                                                                    result_63.fld_0 = X60QcanRaise_27.fld_0;
                                                                                                                    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_363 = exc_0_sysvq0asl;
                                                                                                                    exc_0_sysvq0asl = NIM_NIL;
                                                                                                                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_27);
                                                                                                                    exc_0_sysvq0asl = X60QexitExc_363;
                                                                                                                    return result_63;}
                                                                                                                  ;
                                                                                                                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_172 = (&result_63.fld_1);
                                                                                                                  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_172));
                                                                                                                  (*X60Qlhs_172) = X60QcanRaise_27.fld_1;
                                                                                                                  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_27.fld_1));
                                                                                                                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_27);}}
                                                                                                              else {
                                                                                                                {
                                                                                                                  NB8 X60Qx_432 = eqQ_21_sysvq0asl(name_1, (string_0_sysvq0asl){
                                                                                                                    .bytes_0 = 7018707644259984382ull, .more_0 = (&strlit_0_I14503247744295576629_ask5c81m5)}
                                                                                                                  );
                                                                                                                  if  (X60Qx_432) {
                                                                                                                    {
                                                                                                                      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_433 = getQ_8_I9q6vih1_ask5c81m5((&x_8), IL64(0));
                                                                                                                      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_434 = getQ_8_I9q6vih1_ask5c81m5((&x_8), IL64(1));
                                                                                                                      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_435 = getQ_8_I9q6vih1_ask5c81m5((&x_8), IL64(2));
                                                                                                                      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_436 = getQ_8_I9q6vih1_ask5c81m5((&x_8), IL64(3));
                                                                                                                      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_28 = conjugateGradientStep_0_for7lxic31((*X60Qx_433), (*X60Qx_434), (*X60Qx_435), (*X60Qx_436));
                                                                                                                      if  (X60QcanRaise_28.fld_0) {
                                                                                                                        result_63.fld_0 = X60QcanRaise_28.fld_0;
                                                                                                                        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_364 = exc_0_sysvq0asl;
                                                                                                                        exc_0_sysvq0asl = NIM_NIL;
                                                                                                                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_28);
                                                                                                                        exc_0_sysvq0asl = X60QexitExc_364;
                                                                                                                        return result_63;}
                                                                                                                      ;
                                                                                                                      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_173 = (&result_63.fld_1);
                                                                                                                      eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_173));
                                                                                                                      (*X60Qlhs_173) = X60QcanRaise_28.fld_1;
                                                                                                                      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_28.fld_1));
                                                                                                                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_28);}}
                                                                                                                  else {
                                                                                                                    {
                                                                                                                      NB8 X60Qx_437 = eqQ_21_sysvq0asl(name_1, (string_0_sysvq0asl){
                                                                                                                        .bytes_0 = 3273098151890743038ull, .more_0 = (&strlit_0_I17775328857368721800_ask5c81m5)}
                                                                                                                      );
                                                                                                                      if  (X60Qx_437) {
                                                                                                                        {
                                                                                                                          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_438 = getQ_8_I9q6vih1_ask5c81m5((&x_8), IL64(0));
                                                                                                                          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_439 = getQ_8_I9q6vih1_ask5c81m5((&x_8), IL64(1));
                                                                                                                          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_29 = normalEquations_0_for7lxic31((*X60Qx_438), (*X60Qx_439));
                                                                                                                          if  (X60QcanRaise_29.fld_0) {
                                                                                                                            result_63.fld_0 = X60QcanRaise_29.fld_0;
                                                                                                                            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_365 = exc_0_sysvq0asl;
                                                                                                                            exc_0_sysvq0asl = NIM_NIL;
                                                                                                                            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_29);
                                                                                                                            exc_0_sysvq0asl = X60QexitExc_365;
                                                                                                                            return result_63;}
                                                                                                                          ;
                                                                                                                          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_174 = (&result_63.fld_1);
                                                                                                                          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_174));
                                                                                                                          (*X60Qlhs_174) = X60QcanRaise_29.fld_1;
                                                                                                                          eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_29.fld_1));
                                                                                                                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_29);}}
                                                                                                                      else {
                                                                                                                        {
                                                                                                                          NB8 X60Qx_440 = eqQ_21_sysvq0asl(name_1, (string_0_sysvq0asl){
                                                                                                                            .bytes_0 = 7310312400256070398ull, .more_0 = (&strlit_0_I11421947641901220724_ask5c81m5)}
                                                                                                                          );
                                                                                                                          if  (X60Qx_440) {
                                                                                                                            {
                                                                                                                              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_441 = getQ_8_I9q6vih1_ask5c81m5((&x_8), IL64(0));
                                                                                                                              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_30 = reverseAndLast_0_for7lxic31((*X60Qx_441));
                                                                                                                              if  (X60QcanRaise_30.fld_0) {
                                                                                                                                result_63.fld_0 = X60QcanRaise_30.fld_0;
                                                                                                                                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_366 = exc_0_sysvq0asl;
                                                                                                                                exc_0_sysvq0asl = NIM_NIL;
                                                                                                                                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_30);
                                                                                                                                exc_0_sysvq0asl = X60QexitExc_366;
                                                                                                                                return result_63;}
                                                                                                                              ;
                                                                                                                              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_175 = (&result_63.fld_1);
                                                                                                                              eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_175));
                                                                                                                              (*X60Qlhs_175) = X60QcanRaise_30.fld_1;
                                                                                                                              eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_30.fld_1));
                                                                                                                              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_30);}}
                                                                                                                          else {
                                                                                                                            {
                                                                                                                              NB8 X60Qx_442 = eqQ_21_sysvq0asl(name_1, (string_0_sysvq0asl){
                                                                                                                                .bytes_0 = 8011192844397471230ull, .more_0 = (&strlit_0_I5757491271862760354_ask5c81m5)}
                                                                                                                              );
                                                                                                                              if  (X60Qx_442) {
                                                                                                                                {
                                                                                                                                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_443 = getQ_8_I9q6vih1_ask5c81m5((&x_8), IL64(0));
                                                                                                                                  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_31 = everyOtherRow_0_for7lxic31((*X60Qx_443));
                                                                                                                                  if  (X60QcanRaise_31.fld_0) {
                                                                                                                                    result_63.fld_0 = X60QcanRaise_31.fld_0;
                                                                                                                                    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_367 = exc_0_sysvq0asl;
                                                                                                                                    exc_0_sysvq0asl = NIM_NIL;
                                                                                                                                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_31);
                                                                                                                                    exc_0_sysvq0asl = X60QexitExc_367;
                                                                                                                                    return result_63;}
                                                                                                                                  ;
                                                                                                                                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_176 = (&result_63.fld_1);
                                                                                                                                  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_176));
                                                                                                                                  (*X60Qlhs_176) = X60QcanRaise_31.fld_1;
                                                                                                                                  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_31.fld_1));
                                                                                                                                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_31);}}
                                                                                                                              else {
                                                                                                                                {
                                                                                                                                  NB8 X60Qx_444 = eqQ_21_sysvq0asl(name_1, (string_0_sysvq0asl){
                                                                                                                                    .bytes_0 = 7020317376493482750ull, .more_0 = (&strlit_0_I11498967034697033154_ask5c81m5)}
                                                                                                                                  );
                                                                                                                                  if  (X60Qx_444) {
                                                                                                                                    {
                                                                                                                                      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_445 = getQ_8_I9q6vih1_ask5c81m5((&x_8), IL64(0));
                                                                                                                                      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_32 = reluMask_0_for7lxic31((*X60Qx_445));
                                                                                                                                      if  (X60QcanRaise_32.fld_0) {
                                                                                                                                        result_63.fld_0 = X60QcanRaise_32.fld_0;
                                                                                                                                        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_368 = exc_0_sysvq0asl;
                                                                                                                                        exc_0_sysvq0asl = NIM_NIL;
                                                                                                                                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_32);
                                                                                                                                        exc_0_sysvq0asl = X60QexitExc_368;
                                                                                                                                        return result_63;}
                                                                                                                                      ;
                                                                                                                                      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_177 = (&result_63.fld_1);
                                                                                                                                      eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_177));
                                                                                                                                      (*X60Qlhs_177) = X60QcanRaise_32.fld_1;
                                                                                                                                      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_32.fld_1));
                                                                                                                                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_32);}}
                                                                                                                                  else {
                                                                                                                                    {
                                                                                                                                      NB8 X60Qx_446 = eqQ_21_sysvq0asl(name_1, (string_0_sysvq0asl){
                                                                                                                                        .bytes_0 = 8299415511250003710ull, .more_0 = (&strlit_0_I4235461102375508935_ask5c81m5)}
                                                                                                                                      );
                                                                                                                                      if  (X60Qx_446) {
                                                                                                                                        {
                                                                                                                                          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_447 = getQ_8_I9q6vih1_ask5c81m5((&x_8), IL64(0));
                                                                                                                                          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_448 = getQ_8_I9q6vih1_ask5c81m5((&x_8), IL64(1));
                                                                                                                                          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_33 = floorSmall_0_for7lxic31((*X60Qx_447), (*X60Qx_448));
                                                                                                                                          if  (X60QcanRaise_33.fld_0) {
                                                                                                                                            result_63.fld_0 = X60QcanRaise_33.fld_0;
                                                                                                                                            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_369 = exc_0_sysvq0asl;
                                                                                                                                            exc_0_sysvq0asl = NIM_NIL;
                                                                                                                                            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_33);
                                                                                                                                            exc_0_sysvq0asl = X60QexitExc_369;
                                                                                                                                            return result_63;}
                                                                                                                                          ;
                                                                                                                                          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_178 = (&result_63.fld_1);
                                                                                                                                          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_178));
                                                                                                                                          (*X60Qlhs_178) = X60QcanRaise_33.fld_1;
                                                                                                                                          eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_33.fld_1));
                                                                                                                                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_33);}}
                                                                                                                                      else {
                                                                                                                                        {
                                                                                                                                          NB8 X60Qx_449 = eqQ_21_sysvq0asl(name_1, (string_0_sysvq0asl){
                                                                                                                                            .bytes_0 = 8299415511250003710ull, .more_0 = (&strlit_0_I550923357473416490_ask5c81m5)}
                                                                                                                                          );
                                                                                                                                          if  (X60Qx_449) {
                                                                                                                                            {
                                                                                                                                              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_450 = getQ_8_I9q6vih1_ask5c81m5((&x_8), IL64(0));
                                                                                                                                              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_451 = getQ_8_I9q6vih1_ask5c81m5((&x_8), IL64(1));
                                                                                                                                              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_34 = floorSmallRecorded_0_for7lxic31((*X60Qx_450), (*X60Qx_451));
                                                                                                                                              if  (X60QcanRaise_34.fld_0) {
                                                                                                                                                result_63.fld_0 = X60QcanRaise_34.fld_0;
                                                                                                                                                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_370 = exc_0_sysvq0asl;
                                                                                                                                                exc_0_sysvq0asl = NIM_NIL;
                                                                                                                                                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_34);
                                                                                                                                                exc_0_sysvq0asl = X60QexitExc_370;
                                                                                                                                                return result_63;}
                                                                                                                                              ;
                                                                                                                                              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_179 = (&result_63.fld_1);
                                                                                                                                              eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_179));
                                                                                                                                              (*X60Qlhs_179) = X60QcanRaise_34.fld_1;
                                                                                                                                              eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_34.fld_1));
                                                                                                                                              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_34);}}
                                                                                                                                          else {
                                                                                                                                            {
                                                                                                                                              NB8 X60Qx_452 = eqQ_21_sysvq0asl(name_1, (string_0_sysvq0asl){
                                                                                                                                                .bytes_0 = 7018628505041925118ull, .more_0 = (&strlit_0_I844724105126484862_ask5c81m5)}
                                                                                                                                              );
                                                                                                                                              if  (X60Qx_452) {
                                                                                                                                                {
                                                                                                                                                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_453 = getQ_8_I9q6vih1_ask5c81m5((&x_8), IL64(0));
                                                                                                                                                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_454 = getQ_8_I9q6vih1_ask5c81m5((&x_8), IL64(1));
                                                                                                                                                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_455 = getQ_8_I9q6vih1_ask5c81m5((&x_8), IL64(2));
                                                                                                                                                  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_35 = stepGains_0_for7lxic31((*X60Qx_453), (*X60Qx_454), (*X60Qx_455));
                                                                                                                                                  if  (X60QcanRaise_35.fld_0) {
                                                                                                                                                    result_63.fld_0 = X60QcanRaise_35.fld_0;
                                                                                                                                                    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_371 = exc_0_sysvq0asl;
                                                                                                                                                    exc_0_sysvq0asl = NIM_NIL;
                                                                                                                                                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_35);
                                                                                                                                                    exc_0_sysvq0asl = X60QexitExc_371;
                                                                                                                                                    return result_63;}
                                                                                                                                                  ;
                                                                                                                                                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_180 = (&result_63.fld_1);
                                                                                                                                                  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_180));
                                                                                                                                                  (*X60Qlhs_180) = X60QcanRaise_35.fld_1;
                                                                                                                                                  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_35.fld_1));
                                                                                                                                                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_35);}}
                                                                                                                                              else {
                                                                                                                                                {
                                                                                                                                                  NB8 X60Qx_456 = eqQ_21_sysvq0asl(name_1, (string_0_sysvq0asl){
                                                                                                                                                    .bytes_0 = 7021782716307174654ull, .more_0 = (&strlit_0_I16373492165619406032_ask5c81m5)}
                                                                                                                                                  );
                                                                                                                                                  if  (X60Qx_456) {
                                                                                                                                                    {
                                                                                                                                                      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_457 = getQ_8_I9q6vih1_ask5c81m5((&x_8), IL64(0));
                                                                                                                                                      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_36 = twoBranches_0_for7lxic31((*X60Qx_457));
                                                                                                                                                      if  (X60QcanRaise_36.fld_0) {
                                                                                                                                                        result_63.fld_0 = X60QcanRaise_36.fld_0;
                                                                                                                                                        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_372 = exc_0_sysvq0asl;
                                                                                                                                                        exc_0_sysvq0asl = NIM_NIL;
                                                                                                                                                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_36);
                                                                                                                                                        exc_0_sysvq0asl = X60QexitExc_372;
                                                                                                                                                        return result_63;}
                                                                                                                                                      ;
                                                                                                                                                      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_181 = (&result_63.fld_1);
                                                                                                                                                      eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_181));
                                                                                                                                                      (*X60Qlhs_181) = X60QcanRaise_36.fld_1;
                                                                                                                                                      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_36.fld_1));
                                                                                                                                                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_36);}}
                                                                                                                                                  else {
                                                                                                                                                    {
                                                                                                                                                      NB8 X60Qx_458 = eqQ_21_sysvq0asl(name_1, (string_0_sysvq0asl){
                                                                                                                                                        .bytes_0 = 7021782716307174654ull, .more_0 = (&strlit_0_I13327303268826365167_ask5c81m5)}
                                                                                                                                                      );
                                                                                                                                                      if  (X60Qx_458) {
                                                                                                                                                        {
                                                                                                                                                          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_459 = getQ_8_I9q6vih1_ask5c81m5((&x_8), IL64(0));
                                                                                                                                                          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_37 = twoBranchesRecorded_0_for7lxic31((*X60Qx_459));
                                                                                                                                                          if  (X60QcanRaise_37.fld_0) {
                                                                                                                                                            result_63.fld_0 = X60QcanRaise_37.fld_0;
                                                                                                                                                            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_373 = exc_0_sysvq0asl;
                                                                                                                                                            exc_0_sysvq0asl = NIM_NIL;
                                                                                                                                                            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_37);
                                                                                                                                                            exc_0_sysvq0asl = X60QexitExc_373;
                                                                                                                                                            return result_63;}
                                                                                                                                                          ;
                                                                                                                                                          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_182 = (&result_63.fld_1);
                                                                                                                                                          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_182));
                                                                                                                                                          (*X60Qlhs_182) = X60QcanRaise_37.fld_1;
                                                                                                                                                          eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_37.fld_1));
                                                                                                                                                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_37);}}
                                                                                                                                                      else {
                                                                                                                                                        {
                                                                                                                                                          NB8 X60Qx_460 = eqQ_21_sysvq0asl(name_1, (string_0_sysvq0asl){
                                                                                                                                                            .bytes_0 = 7381168266387222014ull, .more_0 = (&strlit_0_I17842200177714750026_ask5c81m5)}
                                                                                                                                                          );
                                                                                                                                                          if  (X60Qx_460) {
                                                                                                                                                            {
                                                                                                                                                              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_461 = getQ_8_I9q6vih1_ask5c81m5((&x_8), IL64(0));
                                                                                                                                                              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_38 = meanOfFinite_0_for7lxic31((*X60Qx_461));
                                                                                                                                                              if  (X60QcanRaise_38.fld_0) {
                                                                                                                                                                result_63.fld_0 = X60QcanRaise_38.fld_0;
                                                                                                                                                                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_374 = exc_0_sysvq0asl;
                                                                                                                                                                exc_0_sysvq0asl = NIM_NIL;
                                                                                                                                                                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_38);
                                                                                                                                                                exc_0_sysvq0asl = X60QexitExc_374;
                                                                                                                                                                return result_63;}
                                                                                                                                                              ;
                                                                                                                                                              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_183 = (&result_63.fld_1);
                                                                                                                                                              eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_183));
                                                                                                                                                              (*X60Qlhs_183) = X60QcanRaise_38.fld_1;
                                                                                                                                                              eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_38.fld_1));
                                                                                                                                                              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_38);}}
                                                                                                                                                          else {
                                                                                                                                                            {
                                                                                                                                                              NB8 X60Qx_462 = eqQ_21_sysvq0asl(name_1, (string_0_sysvq0asl){
                                                                                                                                                                .bytes_0 = 7381168266387222014ull, .more_0 = (&strlit_0_I16921417761792993021_ask5c81m5)}
                                                                                                                                                              );
                                                                                                                                                              if  (X60Qx_462) {
                                                                                                                                                                {
                                                                                                                                                                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_463 = getQ_8_I9q6vih1_ask5c81m5((&x_8), IL64(0));
                                                                                                                                                                  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_39 = meanOfFiniteRecorded_0_for7lxic31((*X60Qx_463));
                                                                                                                                                                  if  (X60QcanRaise_39.fld_0) {
                                                                                                                                                                    result_63.fld_0 = X60QcanRaise_39.fld_0;
                                                                                                                                                                    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_375 = exc_0_sysvq0asl;
                                                                                                                                                                    exc_0_sysvq0asl = NIM_NIL;
                                                                                                                                                                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_39);
                                                                                                                                                                    exc_0_sysvq0asl = X60QexitExc_375;
                                                                                                                                                                    return result_63;}
                                                                                                                                                                  ;
                                                                                                                                                                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_184 = (&result_63.fld_1);
                                                                                                                                                                  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_184));
                                                                                                                                                                  (*X60Qlhs_184) = X60QcanRaise_39.fld_1;
                                                                                                                                                                  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_39.fld_1));
                                                                                                                                                                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_39);}}
                                                                                                                                                              else {
                                                                                                                                                                {
                                                                                                                                                                  NB8 X60Qx_464 = eqQ_21_sysvq0asl(name_1, (string_0_sysvq0asl){
                                                                                                                                                                    .bytes_0 = 7867071063479051262ull, .more_0 = (&strlit_0_I15276636990159547515_ask5c81m5)}
                                                                                                                                                                  );
                                                                                                                                                                  if  (X60Qx_464) {
                                                                                                                                                                    {
                                                                                                                                                                      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_465 = getQ_8_I9q6vih1_ask5c81m5((&x_8), IL64(0));
                                                                                                                                                                      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_466 = getQ_8_I9q6vih1_ask5c81m5((&x_8), IL64(1));
                                                                                                                                                                      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_40 = classMean_0_for7lxic31((*X60Qx_465), (*X60Qx_466));
                                                                                                                                                                      if  (X60QcanRaise_40.fld_0) {
                                                                                                                                                                        result_63.fld_0 = X60QcanRaise_40.fld_0;
                                                                                                                                                                        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_376 = exc_0_sysvq0asl;
                                                                                                                                                                        exc_0_sysvq0asl = NIM_NIL;
                                                                                                                                                                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_40);
                                                                                                                                                                        exc_0_sysvq0asl = X60QexitExc_376;
                                                                                                                                                                        return result_63;}
                                                                                                                                                                      ;
                                                                                                                                                                      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_185 = (&result_63.fld_1);
                                                                                                                                                                      eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_185));
                                                                                                                                                                      (*X60Qlhs_185) = X60QcanRaise_40.fld_1;
                                                                                                                                                                      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_40.fld_1));
                                                                                                                                                                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_40);}}
                                                                                                                                                                  else {
                                                                                                                                                                    {
                                                                                                                                                                      NB8 X60Qx_467 = eqQ_21_sysvq0asl(name_1, (string_0_sysvq0asl){
                                                                                                                                                                        .bytes_0 = 7955940190523581182ull, .more_0 = (&strlit_0_I14233189015006567903_ask5c81m5)}
                                                                                                                                                                      );
                                                                                                                                                                      if  (X60Qx_467) {
                                                                                                                                                                        {
                                                                                                                                                                          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_468 = getQ_8_I9q6vih1_ask5c81m5((&x_8), IL64(0));
                                                                                                                                                                          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_469 = getQ_8_I9q6vih1_ask5c81m5((&x_8), IL64(1));
                                                                                                                                                                          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_41 = binsInUse_0_for7lxic31((*X60Qx_468), (*X60Qx_469));
                                                                                                                                                                          if  (X60QcanRaise_41.fld_0) {
                                                                                                                                                                            result_63.fld_0 = X60QcanRaise_41.fld_0;
                                                                                                                                                                            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_377 = exc_0_sysvq0asl;
                                                                                                                                                                            exc_0_sysvq0asl = NIM_NIL;
                                                                                                                                                                            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_41);
                                                                                                                                                                            exc_0_sysvq0asl = X60QexitExc_377;
                                                                                                                                                                            return result_63;}
                                                                                                                                                                          ;
                                                                                                                                                                          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_186 = (&result_63.fld_1);
                                                                                                                                                                          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_186));
                                                                                                                                                                          (*X60Qlhs_186) = X60QcanRaise_41.fld_1;
                                                                                                                                                                          eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_41.fld_1));
                                                                                                                                                                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_41);}}
                                                                                                                                                                      else {
                                                                                                                                                                        {
                                                                                                                                                                          NB8 X60Qx_470 = eqQ_21_sysvq0asl(name_1, (string_0_sysvq0asl){
                                                                                                                                                                            .bytes_0 = 8461750710805095678ull, .more_0 = (&strlit_0_I17181789286163710481_ask5c81m5)}
                                                                                                                                                                          );
                                                                                                                                                                          if  (X60Qx_470) {
                                                                                                                                                                            {
                                                                                                                                                                              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_471 = getQ_8_I9q6vih1_ask5c81m5((&x_8), IL64(0));
                                                                                                                                                                              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_472 = getQ_8_I9q6vih1_ask5c81m5((&x_8), IL64(1));
                                                                                                                                                                              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_42 = dropNullSpace_0_for7lxic31((*X60Qx_471), (*X60Qx_472));
                                                                                                                                                                              if  (X60QcanRaise_42.fld_0) {
                                                                                                                                                                                result_63.fld_0 = X60QcanRaise_42.fld_0;
                                                                                                                                                                                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_378 = exc_0_sysvq0asl;
                                                                                                                                                                                exc_0_sysvq0asl = NIM_NIL;
                                                                                                                                                                                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_42);
                                                                                                                                                                                exc_0_sysvq0asl = X60QexitExc_378;
                                                                                                                                                                                return result_63;}
                                                                                                                                                                              ;
                                                                                                                                                                              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_187 = (&result_63.fld_1);
                                                                                                                                                                              eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_187));
                                                                                                                                                                              (*X60Qlhs_187) = X60QcanRaise_42.fld_1;
                                                                                                                                                                              eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_42.fld_1));
                                                                                                                                                                              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_42);}}
                                                                                                                                                                          else {
                                                                                                                                                                            {
                                                                                                                                                                              NB8 X60Qx_473 = eqQ_21_sysvq0asl(name_1, (string_0_sysvq0asl){
                                                                                                                                                                                .bytes_0 = 7594526324789572606ull, .more_0 = (&strlit_0_I9212717336341805128_ask5c81m5)}
                                                                                                                                                                              );
                                                                                                                                                                              if  (X60Qx_473) {
                                                                                                                                                                                {
                                                                                                                                                                                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_474 = getQ_8_I9q6vih1_ask5c81m5((&x_8), IL64(0));
                                                                                                                                                                                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_475 = getQ_8_I9q6vih1_ask5c81m5((&x_8), IL64(1));
                                                                                                                                                                                  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_43 = sortEigenvectors_0_for7lxic31((*X60Qx_474), (*X60Qx_475));
                                                                                                                                                                                  if  (X60QcanRaise_43.fld_0) {
                                                                                                                                                                                    result_63.fld_0 = X60QcanRaise_43.fld_0;
                                                                                                                                                                                    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_379 = exc_0_sysvq0asl;
                                                                                                                                                                                    exc_0_sysvq0asl = NIM_NIL;
                                                                                                                                                                                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_43);
                                                                                                                                                                                    exc_0_sysvq0asl = X60QexitExc_379;
                                                                                                                                                                                    return result_63;}
                                                                                                                                                                                  ;
                                                                                                                                                                                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_188 = (&result_63.fld_1);
                                                                                                                                                                                  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_188));
                                                                                                                                                                                  (*X60Qlhs_188) = X60QcanRaise_43.fld_1;
                                                                                                                                                                                  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_43.fld_1));
                                                                                                                                                                                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_43);}}
                                                                                                                                                                              else {
                                                                                                                                                                                {
                                                                                                                                                                                  NB8 X60Qx_476 = eqQ_21_sysvq0asl(name_1, (string_0_sysvq0asl){
                                                                                                                                                                                    .bytes_0 = 3271131133926270206ull, .more_0 = (&strlit_0_I13423234851222374989_ask5c81m5)}
                                                                                                                                                                                  );
                                                                                                                                                                                  if  (X60Qx_476) {
                                                                                                                                                                                    {
                                                                                                                                                                                      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_477 = getQ_8_I9q6vih1_ask5c81m5((&x_8), IL64(0));
                                                                                                                                                                                      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_478 = getQ_8_I9q6vih1_ask5c81m5((&x_8), IL64(1));
                                                                                                                                                                                      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_44 = decodeLabels_0_for7lxic31((*X60Qx_477), (*X60Qx_478));
                                                                                                                                                                                      if  (X60QcanRaise_44.fld_0) {
                                                                                                                                                                                        result_63.fld_0 = X60QcanRaise_44.fld_0;
                                                                                                                                                                                        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_380 = exc_0_sysvq0asl;
                                                                                                                                                                                        exc_0_sysvq0asl = NIM_NIL;
                                                                                                                                                                                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_44);
                                                                                                                                                                                        exc_0_sysvq0asl = X60QexitExc_380;
                                                                                                                                                                                        return result_63;}
                                                                                                                                                                                      ;
                                                                                                                                                                                      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_189 = (&result_63.fld_1);
                                                                                                                                                                                      eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_189));
                                                                                                                                                                                      (*X60Qlhs_189) = X60QcanRaise_44.fld_1;
                                                                                                                                                                                      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_44.fld_1));
                                                                                                                                                                                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_44);}}
                                                                                                                                                                                  else {
                                                                                                                                                                                    {
                                                                                                                                                                                      NB8 X60Qx_479 = eqQ_21_sysvq0asl(name_1, (string_0_sysvq0asl){
                                                                                                                                                                                        .bytes_0 = 8026308874555323390ull, .more_0 = (&strlit_0_I18347334328296443791_ask5c81m5)}
                                                                                                                                                                                      );
                                                                                                                                                                                      if  (X60Qx_479) {
                                                                                                                                                                                        {
                                                                                                                                                                                          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_480 = getQ_8_I9q6vih1_ask5c81m5((&x_8), IL64(0));
                                                                                                                                                                                          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_45 = someColumns_0_for7lxic31((*X60Qx_480));
                                                                                                                                                                                          if  (X60QcanRaise_45.fld_0) {
                                                                                                                                                                                            result_63.fld_0 = X60QcanRaise_45.fld_0;
                                                                                                                                                                                            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_381 = exc_0_sysvq0asl;
                                                                                                                                                                                            exc_0_sysvq0asl = NIM_NIL;
                                                                                                                                                                                            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_45);
                                                                                                                                                                                            exc_0_sysvq0asl = X60QexitExc_381;
                                                                                                                                                                                            return result_63;}
                                                                                                                                                                                          ;
                                                                                                                                                                                          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_190 = (&result_63.fld_1);
                                                                                                                                                                                          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_190));
                                                                                                                                                                                          (*X60Qlhs_190) = X60QcanRaise_45.fld_1;
                                                                                                                                                                                          eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_45.fld_1));
                                                                                                                                                                                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_45);}}
                                                                                                                                                                                      else {
                                                                                                                                                                                        {
                                                                                                                                                                                          NB8 X60Qx_481 = eqQ_21_sysvq0asl(name_1, (string_0_sysvq0asl){
                                                                                                                                                                                            .bytes_0 = 7020664762138717694ull, .more_0 = (&strlit_0_I15266394043176375604_ask5c81m5)}
                                                                                                                                                                                          );
                                                                                                                                                                                          if  (X60Qx_481) {
                                                                                                                                                                                            {
                                                                                                                                                                                              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_482 = getQ_8_I9q6vih1_ask5c81m5((&x_8), IL64(0));
                                                                                                                                                                                              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_483 = getQ_8_I9q6vih1_ask5c81m5((&x_8), IL64(1));
                                                                                                                                                                                              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_46 = marginalCovariance_0_for7lxic31((*X60Qx_482), (*X60Qx_483));
                                                                                                                                                                                              if  (X60QcanRaise_46.fld_0) {
                                                                                                                                                                                                result_63.fld_0 = X60QcanRaise_46.fld_0;
                                                                                                                                                                                                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_382 = exc_0_sysvq0asl;
                                                                                                                                                                                                exc_0_sysvq0asl = NIM_NIL;
                                                                                                                                                                                                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_46);
                                                                                                                                                                                                exc_0_sysvq0asl = X60QexitExc_382;
                                                                                                                                                                                                return result_63;}
                                                                                                                                                                                              ;
                                                                                                                                                                                              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_191 = (&result_63.fld_1);
                                                                                                                                                                                              eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_191));
                                                                                                                                                                                              (*X60Qlhs_191) = X60QcanRaise_46.fld_1;
                                                                                                                                                                                              eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_46.fld_1));
                                                                                                                                                                                              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_46);}}
                                                                                                                                                                                          else {
                                                                                                                                                                                            {
                                                                                                                                                                                              NB8 X60Qx_484 = eqQ_21_sysvq0asl(name_1, (string_0_sysvq0asl){
                                                                                                                                                                                                .bytes_0 = 7290610311410902014ull, .more_0 = (&strlit_0_I10618703621117503299_ask5c81m5)}
                                                                                                                                                                                              );
                                                                                                                                                                                              if  (X60Qx_484) {
                                                                                                                                                                                                {
                                                                                                                                                                                                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_485 = getQ_8_I9q6vih1_ask5c81m5((&x_8), IL64(0));
                                                                                                                                                                                                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_486 = getQ_8_I9q6vih1_ask5c81m5((&x_8), IL64(1));
                                                                                                                                                                                                  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_47 = crossEntropy_0_for7lxic31((*X60Qx_485), (*X60Qx_486));
                                                                                                                                                                                                  if  (X60QcanRaise_47.fld_0) {
                                                                                                                                                                                                    result_63.fld_0 = X60QcanRaise_47.fld_0;
                                                                                                                                                                                                    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_383 = exc_0_sysvq0asl;
                                                                                                                                                                                                    exc_0_sysvq0asl = NIM_NIL;
                                                                                                                                                                                                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_47);
                                                                                                                                                                                                    exc_0_sysvq0asl = X60QexitExc_383;
                                                                                                                                                                                                    return result_63;}
                                                                                                                                                                                                  ;
                                                                                                                                                                                                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_192 = (&result_63.fld_1);
                                                                                                                                                                                                  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_192));
                                                                                                                                                                                                  (*X60Qlhs_192) = X60QcanRaise_47.fld_1;
                                                                                                                                                                                                  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_47.fld_1));
                                                                                                                                                                                                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_47);}}
                                                                                                                                                                                              else {
                                                                                                                                                                                                {
                                                                                                                                                                                                  NB8 X60Qx_487 = eqQ_21_sysvq0asl(name_1, (string_0_sysvq0asl){
                                                                                                                                                                                                    .bytes_0 = 8317708090562933502ull, .more_0 = (&strlit_0_I13892352448835061979_ask5c81m5)}
                                                                                                                                                                                                  );
                                                                                                                                                                                                  if  (X60Qx_487) {
                                                                                                                                                                                                    {
                                                                                                                                                                                                      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_488 = getQ_8_I9q6vih1_ask5c81m5((&x_8), IL64(0));
                                                                                                                                                                                                      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_489 = getQ_8_I9q6vih1_ask5c81m5((&x_8), IL64(1));
                                                                                                                                                                                                      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_48 = responsibilities_0_for7lxic31((*X60Qx_488), (*X60Qx_489));
                                                                                                                                                                                                      if  (X60QcanRaise_48.fld_0) {
                                                                                                                                                                                                        result_63.fld_0 = X60QcanRaise_48.fld_0;
                                                                                                                                                                                                        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_384 = exc_0_sysvq0asl;
                                                                                                                                                                                                        exc_0_sysvq0asl = NIM_NIL;
                                                                                                                                                                                                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_48);
                                                                                                                                                                                                        exc_0_sysvq0asl = X60QexitExc_384;
                                                                                                                                                                                                        return result_63;}
                                                                                                                                                                                                      ;
                                                                                                                                                                                                      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_193 = (&result_63.fld_1);
                                                                                                                                                                                                      eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_193));
                                                                                                                                                                                                      (*X60Qlhs_193) = X60QcanRaise_48.fld_1;
                                                                                                                                                                                                      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_48.fld_1));
                                                                                                                                                                                                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_48);}}
                                                                                                                                                                                                  else {
                                                                                                                                                                                                    {
                                                                                                                                                                                                      NB8 X60Qx_490 = eqQ_21_sysvq0asl(name_1, (string_0_sysvq0asl){
                                                                                                                                                                                                        .bytes_0 = 8674264335467506942ull, .more_0 = (&strlit_0_I14926568295006831331_ask5c81m5)}
                                                                                                                                                                                                      );
                                                                                                                                                                                                      if  (X60Qx_490) {
                                                                                                                                                                                                        {
                                                                                                                                                                                                          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_491 = getQ_8_I9q6vih1_ask5c81m5((&x_8), IL64(0));
                                                                                                                                                                                                          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_49 = lastAxisSteps_0_for7lxic31((*X60Qx_491));
                                                                                                                                                                                                          if  (X60QcanRaise_49.fld_0) {
                                                                                                                                                                                                            result_63.fld_0 = X60QcanRaise_49.fld_0;
                                                                                                                                                                                                            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_385 = exc_0_sysvq0asl;
                                                                                                                                                                                                            exc_0_sysvq0asl = NIM_NIL;
                                                                                                                                                                                                            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_49);
                                                                                                                                                                                                            exc_0_sysvq0asl = X60QexitExc_385;
                                                                                                                                                                                                            return result_63;}
                                                                                                                                                                                                          ;
                                                                                                                                                                                                          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_194 = (&result_63.fld_1);
                                                                                                                                                                                                          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_194));
                                                                                                                                                                                                          (*X60Qlhs_194) = X60QcanRaise_49.fld_1;
                                                                                                                                                                                                          eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_49.fld_1));
                                                                                                                                                                                                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_49);}}
                                                                                                                                                                                                      else {
                                                                                                                                                                                                        {
                                                                                                                                                                                                          NB8 X60Qx_492 = eqQ_21_sysvq0asl(name_1, (string_0_sysvq0asl){
                                                                                                                                                                                                            .bytes_0 = 8317705912897725438ull, .more_0 = (&strlit_0_I14366797017747274170_ask5c81m5)}
                                                                                                                                                                                                          );
                                                                                                                                                                                                          if  (X60Qx_492) {
                                                                                                                                                                                                            {
                                                                                                                                                                                                              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_493 = getQ_8_I9q6vih1_ask5c81m5((&x_8), IL64(0));
                                                                                                                                                                                                              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_50 = columnsOfPoints_0_for7lxic31((*X60Qx_493));
                                                                                                                                                                                                              if  (X60QcanRaise_50.fld_0) {
                                                                                                                                                                                                                result_63.fld_0 = X60QcanRaise_50.fld_0;
                                                                                                                                                                                                                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_386 = exc_0_sysvq0asl;
                                                                                                                                                                                                                exc_0_sysvq0asl = NIM_NIL;
                                                                                                                                                                                                                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_50);
                                                                                                                                                                                                                exc_0_sysvq0asl = X60QexitExc_386;
                                                                                                                                                                                                                return result_63;}
                                                                                                                                                                                                              ;
                                                                                                                                                                                                              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_195 = (&result_63.fld_1);
                                                                                                                                                                                                              eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_195));
                                                                                                                                                                                                              (*X60Qlhs_195) = X60QcanRaise_50.fld_1;
                                                                                                                                                                                                              eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_50.fld_1));
                                                                                                                                                                                                              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_50);}}
                                                                                                                                                                                                          else {
                                                                                                                                                                                                            {
                                                                                                                                                                                                              NB8 X60Qx_494 = eqQ_21_sysvq0asl(name_1, (string_0_sysvq0asl){
                                                                                                                                                                                                                .bytes_0 = 7598831977678922238ull, .more_0 = (&strlit_0_I12057755062797827321_ask5c81m5)}
                                                                                                                                                                                                              );
                                                                                                                                                                                                              if  (X60Qx_494) {
                                                                                                                                                                                                                {
                                                                                                                                                                                                                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_495 = getQ_8_I9q6vih1_ask5c81m5((&x_8), IL64(0));
                                                                                                                                                                                                                  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_51 = analyticSignal_0_for7lxic31((*X60Qx_495));
                                                                                                                                                                                                                  if  (X60QcanRaise_51.fld_0) {
                                                                                                                                                                                                                    result_63.fld_0 = X60QcanRaise_51.fld_0;
                                                                                                                                                                                                                    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_387 = exc_0_sysvq0asl;
                                                                                                                                                                                                                    exc_0_sysvq0asl = NIM_NIL;
                                                                                                                                                                                                                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_51);
                                                                                                                                                                                                                    exc_0_sysvq0asl = X60QexitExc_387;
                                                                                                                                                                                                                    return result_63;}
                                                                                                                                                                                                                  ;
                                                                                                                                                                                                                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_196 = (&result_63.fld_1);
                                                                                                                                                                                                                  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_196));
                                                                                                                                                                                                                  (*X60Qlhs_196) = X60QcanRaise_51.fld_1;
                                                                                                                                                                                                                  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_51.fld_1));
                                                                                                                                                                                                                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_51);}}
                                                                                                                                                                                                              else {
                                                                                                                                                                                                                {
                                                                                                                                                                                                                  NB8 X60Qx_496 = eqQ_21_sysvq0asl(name_1, (string_0_sysvq0asl){
                                                                                                                                                                                                                    .bytes_0 = 8314049727682276606ull, .more_0 = (&strlit_0_I16579561696852965149_ask5c81m5)}
                                                                                                                                                                                                                  );
                                                                                                                                                                                                                  if  (X60Qx_496) {
                                                                                                                                                                                                                    {
                                                                                                                                                                                                                      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_497 = getQ_8_I9q6vih1_ask5c81m5((&x_8), IL64(0));
                                                                                                                                                                                                                      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_52 = lowPass_0_for7lxic31((*X60Qx_497));
                                                                                                                                                                                                                      if  (X60QcanRaise_52.fld_0) {
                                                                                                                                                                                                                        result_63.fld_0 = X60QcanRaise_52.fld_0;
                                                                                                                                                                                                                        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_388 = exc_0_sysvq0asl;
                                                                                                                                                                                                                        exc_0_sysvq0asl = NIM_NIL;
                                                                                                                                                                                                                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_52);
                                                                                                                                                                                                                        exc_0_sysvq0asl = X60QexitExc_388;
                                                                                                                                                                                                                        return result_63;}
                                                                                                                                                                                                                      ;
                                                                                                                                                                                                                      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_197 = (&result_63.fld_1);
                                                                                                                                                                                                                      eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_197));
                                                                                                                                                                                                                      (*X60Qlhs_197) = X60QcanRaise_52.fld_1;
                                                                                                                                                                                                                      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_52.fld_1));
                                                                                                                                                                                                                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_52);}}
                                                                                                                                                                                                                  else {
                                                                                                                                                                                                                    {
                                                                                                                                                                                                                      NB8 X60Qx_498 = eqQ_21_sysvq0asl(name_1, (string_0_sysvq0asl){
                                                                                                                                                                                                                        .bytes_0 = 8011186256084955902ull, .more_0 = (&strlit_0_I14405336538099958516_ask5c81m5)}
                                                                                                                                                                                                                      );
                                                                                                                                                                                                                      if  (X60Qx_498) {
                                                                                                                                                                                                                        {
                                                                                                                                                                                                                          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_499 = getQ_8_I9q6vih1_ask5c81m5((&x_8), IL64(0));
                                                                                                                                                                                                                          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_53 = rootsOfUnity_0_for7lxic31((*X60Qx_499));
                                                                                                                                                                                                                          if  (X60QcanRaise_53.fld_0) {
                                                                                                                                                                                                                            result_63.fld_0 = X60QcanRaise_53.fld_0;
                                                                                                                                                                                                                            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_389 = exc_0_sysvq0asl;
                                                                                                                                                                                                                            exc_0_sysvq0asl = NIM_NIL;
                                                                                                                                                                                                                            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_53);
                                                                                                                                                                                                                            exc_0_sysvq0asl = X60QexitExc_389;
                                                                                                                                                                                                                            return result_63;}
                                                                                                                                                                                                                          ;
                                                                                                                                                                                                                          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_198 = (&result_63.fld_1);
                                                                                                                                                                                                                          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_198));
                                                                                                                                                                                                                          (*X60Qlhs_198) = X60QcanRaise_53.fld_1;
                                                                                                                                                                                                                          eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_53.fld_1));
                                                                                                                                                                                                                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_53);}}
                                                                                                                                                                                                                      else {
                                                                                                                                                                                                                        {
                                                                                                                                                                                                                          NB8 X60Qx_500 = eqQ_21_sysvq0asl(name_1, (string_0_sysvq0asl){
                                                                                                                                                                                                                            .bytes_0 = 8243110633288984318ull, .more_0 = (&strlit_0_I177949459607885851_ask5c81m5)}
                                                                                                                                                                                                                          );
                                                                                                                                                                                                                          if  (X60Qx_500) {
                                                                                                                                                                                                                            {
                                                                                                                                                                                                                              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_501 = getQ_8_I9q6vih1_ask5c81m5((&x_8), IL64(0));
                                                                                                                                                                                                                              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_54 = fourierByDefinition_0_for7lxic31((*X60Qx_501));
                                                                                                                                                                                                                              if  (X60QcanRaise_54.fld_0) {
                                                                                                                                                                                                                                result_63.fld_0 = X60QcanRaise_54.fld_0;
                                                                                                                                                                                                                                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_390 = exc_0_sysvq0asl;
                                                                                                                                                                                                                                exc_0_sysvq0asl = NIM_NIL;
                                                                                                                                                                                                                                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_54);
                                                                                                                                                                                                                                exc_0_sysvq0asl = X60QexitExc_390;
                                                                                                                                                                                                                                return result_63;}
                                                                                                                                                                                                                              ;
                                                                                                                                                                                                                              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_199 = (&result_63.fld_1);
                                                                                                                                                                                                                              eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_199));
                                                                                                                                                                                                                              (*X60Qlhs_199) = X60QcanRaise_54.fld_1;
                                                                                                                                                                                                                              eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_54.fld_1));
                                                                                                                                                                                                                              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_54);}}
                                                                                                                                                                                                                          else {
                                                                                                                                                                                                                            {
                                                                                                                                                                                                                              NB8 X60Qx_502 = eqQ_21_sysvq0asl(name_1, (string_0_sysvq0asl){
                                                                                                                                                                                                                                .bytes_0 = 8299416627941893118ull, .more_0 = (&strlit_0_I7625129425270222749_ask5c81m5)}
                                                                                                                                                                                                                              );
                                                                                                                                                                                                                              if  (X60Qx_502) {
                                                                                                                                                                                                                                {
                                                                                                                                                                                                                                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_503 = getQ_8_I9q6vih1_ask5c81m5((&x_8), IL64(0));
                                                                                                                                                                                                                                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_504 = getQ_8_I9q6vih1_ask5c81m5((&x_8), IL64(1));
                                                                                                                                                                                                                                  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_55 = crossSpectrum_0_for7lxic31((*X60Qx_503), (*X60Qx_504));
                                                                                                                                                                                                                                  if  (X60QcanRaise_55.fld_0) {
                                                                                                                                                                                                                                    result_63.fld_0 = X60QcanRaise_55.fld_0;
                                                                                                                                                                                                                                    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_391 = exc_0_sysvq0asl;
                                                                                                                                                                                                                                    exc_0_sysvq0asl = NIM_NIL;
                                                                                                                                                                                                                                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_55);
                                                                                                                                                                                                                                    exc_0_sysvq0asl = X60QexitExc_391;
                                                                                                                                                                                                                                    return result_63;}
                                                                                                                                                                                                                                  ;
                                                                                                                                                                                                                                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_200 = (&result_63.fld_1);
                                                                                                                                                                                                                                  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((*X60Qlhs_200));
                                                                                                                                                                                                                                  (*X60Qlhs_200) = X60QcanRaise_55.fld_1;
                                                                                                                                                                                                                                  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31((&X60QcanRaise_55.fld_1));
                                                                                                                                                                                                                                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60QcanRaise_55);}}
                                                                                                                                                                                                                              else {
                                                                                                                                                                                                                                {
                                                                                                                                                                                                                                  (*known_0) = NIM_FALSE;}}
                                                                                                                                                                                                                              ;}}
                                                                                                                                                                                                                          ;}}
                                                                                                                                                                                                                      ;}}
                                                                                                                                                                                                                  ;}}
                                                                                                                                                                                                              ;}}
                                                                                                                                                                                                          ;}}
                                                                                                                                                                                                      ;}}
                                                                                                                                                                                                  ;}}
                                                                                                                                                                                              ;}}
                                                                                                                                                                                          ;}}
                                                                                                                                                                                      ;}}
                                                                                                                                                                                  ;}}
                                                                                                                                                                              ;}}
                                                                                                                                                                          ;}}
                                                                                                                                                                      ;}}
                                                                                                                                                                  ;}}
                                                                                                                                                              ;}}
                                                                                                                                                          ;}}
                                                                                                                                                      ;}}
                                                                                                                                                  ;}}
                                                                                                                                              ;}}
                                                                                                                                          ;}}
                                                                                                                                      ;}}
                                                                                                                                  ;}}
                                                                                                                              ;}}
                                                                                                                          ;}}
                                                                                                                      ;}}
                                                                                                                  ;}}
                                                                                                              ;}}
                                                                                                          ;}}
                                                                                                      ;}}
                                                                                                  ;}}
                                                                                              ;}}
                                                                                          ;}}
                                                                                      ;}}
                                                                                  ;}}
                                                                              ;}}
                                                                          ;}}
                                                                      ;}}
                                                                  ;}}
                                                              ;}}
                                                          ;}}
                                                      ;}}
                                                  ;}}
                                              ;}}
                                          ;}}
                                      ;}}
                                  ;}}
                              ;}}
                          ;}}
                      ;}}
                  ;}}
              ;}}
          ;}}
      ;}}
  ;
  return result_63;}
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1326 = (&(*dest_0).fld_1);
    {
      (*destX60Qh_1326) = NIM_NIL;
      returnLabelX60Qh_1327: ;}}}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1328 = dest_0.fld_1;
    {
      if  (destX60Qh_1328) {
        NB8 X60QxX60Qh_1329 = arcDec_0_sysvq0asl((&(*destX60Qh_1328).r_00));
        if  (X60QxX60Qh_1329) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1328).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1328);}
        ;}
      ;
      returnLabelX60Qh_1330: ;}}}
void eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** dest_0){
  (*dest_0) = NIM_NIL;}
X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* src_0){
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0;
  if  (src_0) {
    arcInc_0_sysvq0asl((&(*src_0).r_00));}
  ;
  dest_0 = src_0;
  return dest_0;}
void eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_for7lxic31(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0){
  if  (dest_0) {
    NB8 X60Qx_0 = arcDec_0_sysvq0asl((&(*dest_0).r_00));
    if  (X60Qx_0) {
      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*dest_0).d_00);
      deallocFixed_0_sysvq0asl(dest_0);}
    ;}
  ;}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_for7lxic31(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_ask5c81m5* dest_0){
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&(*dest_0).fld_1));}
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
static inline openArray_0_Iud7g38_ans73xenm toOpenArray_0_Ipcspu61_ans73xenm(X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm* x_6){
  openArray_0_Iud7g38_ans73xenm result_27;
  if  (((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
    {
      result_27 = (openArray_0_Iud7g38_ans73xenm){
        .a_0 = NIM_NIL, .len_0 = IL64(0)}
      ;}}
  else {
    {
      result_27 = (openArray_0_Iud7g38_ans73xenm){
        .a_0 = ((Index_0_braz3ue8c*)(&(*x_6))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
      ;}}
  ;
  return result_27;}
static inline openArray_0_Iud7g38_ans73xenm toOpenArray_0_Ibw81pp_ask5c81m5(X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS3_ask5c81m5* x_15){
  openArray_0_Iud7g38_ans73xenm result_70;
  if  (((NI64)(((NI64)(((NI64)((NI64)IL64(2))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
    {
      result_70 = (openArray_0_Iud7g38_ans73xenm){
        .a_0 = NIM_NIL, .len_0 = IL64(0)}
      ;}}
  else {
    {
      result_70 = (openArray_0_Iud7g38_ans73xenm){
        .a_0 = ((Index_0_braz3ue8c*)(&(*x_15))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(2))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
      ;}}
  ;
  return result_70;}
static inline openArray_0_Iud7g38_ans73xenm toOpenArray_0_Injszpv1_ans73xenm(X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm* x_8){
  openArray_0_Iud7g38_ans73xenm result_48;
  if  (((NI64)(((NI64)(((NI64)((NI64)IL64(0))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
    {
      result_48 = (openArray_0_Iud7g38_ans73xenm){
        .a_0 = NIM_NIL, .len_0 = IL64(0)}
      ;}}
  else {
    {
      result_48 = (openArray_0_Iud7g38_ans73xenm){
        .a_0 = ((Index_0_braz3ue8c*)(&(*x_8))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(0))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
      ;}}
  ;
  return result_48;}
static inline void arcInc_0_sysvq0asl(NI64* memLoc_0){
  NI64 X60Qx_237 = __atomic_add_fetch((&(*memLoc_0)), IL64(1), __ATOMIC_SEQ_CST);}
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
static inline HSlice_0_I51gfm81_ask5c81m5 ___1_Ie6gtbz_ask5c81m5(NI64 a_8, NI64 b_4){
  HSlice_0_I51gfm81_ask5c81m5 result_75;
  result_75 = (HSlice_0_I51gfm81_ask5c81m5){
    .a_0 = a_8, .b_0 = b_4}
  ;
  return result_75;}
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
static inline openArray_0_Iud7g38_ans73xenm toOpenArray_1_I0nobbw_ask5c81m5(seq_0_Ibk2mnh_ask5c81m5* s_9){
  openArray_0_Iud7g38_ans73xenm result_83;
  Index_0_braz3ue8c* X60Qx_645;
  {
    {
      X60Qx_645 = (*s_9).data_0;
      returnLabelX60Qh_948: ;}}
  result_83 = (openArray_0_Iud7g38_ans73xenm){
    .a_0 = X60Qx_645, .len_0 = (*s_9).len_0}
  ;
  return result_83;}
static inline HSlice_0_Ii5kgy01_ans73xenm ___1_It2rgl21_ans73xenm(NI64 a_20, NI64 b_5){
  HSlice_0_Ii5kgy01_ans73xenm result_46;
  result_46 = (HSlice_0_Ii5kgy01_ans73xenm){
    .a_0 = a_20, .b_0 = b_5}
  ;
  return result_46;}
static inline openArray_0_I8jqt5c1_ask5c81m5 toOpenArray_0_I4t9o4d_ask5c81m5(X60Qt_0_IAarrayAfS64ZS2_ask5c81m5* x_17){
  openArray_0_I8jqt5c1_ask5c81m5 result_88;
  if  (((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
    {
      result_88 = (openArray_0_I8jqt5c1_ask5c81m5){
        .a_0 = NIM_NIL, .len_0 = IL64(0)}
      ;}}
  else {
    {
      result_88 = (openArray_0_I8jqt5c1_ask5c81m5){
        .a_0 = ((NF64*)(&(*x_17))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
      ;}}
  ;
  return result_88;}
static inline HSlice_0_I6e0t4q1_ans73xenm ___1_If4noih_ans73xenm(NI64 a_13, NI64 b_3){
  HSlice_0_I6e0t4q1_ans73xenm result_25;
  result_25 = (HSlice_0_I6e0t4q1_ans73xenm){
    .a_0 = a_13, .b_0 = b_3}
  ;
  return result_25;}
static inline X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** getQ_8_I9q6vih1_ask5c81m5(seq_0_I2o7qlg1_ans73xenm* s_12, NI64 i_4){
  if  ((!(i_4 < (*s_12).len_0))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
    );}
  ;
  if  ((!(IL64(0) <= i_4))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
    );}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** resultX60Qwres_0;
  {
    {
      resultX60Qwres_0 = (&(*(&(*s_12))).data_0[i_4]);
      returnLabelX60Qh_1042: ;}}
  return resultX60Qwres_0;}
