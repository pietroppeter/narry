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
typedef struct RefCase_0_ref3e1grm1 RefCase_0_ref3e1grm1;
typedef struct X60Qt_0_IAarrayAfS64ZS2_ask5c81m5 X60Qt_0_IAarrayAfS64ZS2_ask5c81m5;
typedef struct Index_0_braz3ue8c Index_0_braz3ue8c;
typedef struct string_0_sysvq0asl string_0_sysvq0asl;
typedef struct X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1 X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1;
typedef struct X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1;
typedef struct Rtti_0_sysvq0asl Rtti_0_sysvq0asl;
typedef struct LongString_0_sysvq0asl LongString_0_sysvq0asl;
typedef struct X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm;
typedef struct Exception_0_sysvq0asl Exception_0_sysvq0asl;
typedef struct ArrayError_Obj_0_faignbvsy1 ArrayError_Obj_0_faignbvsy1;
typedef struct RefArg_0_ref3e1grm1 RefArg_0_ref3e1grm1;
typedef struct X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs;
typedef struct X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1;
typedef struct Reading_0_tap0nnptj1 Reading_0_tap0nnptj1;
typedef struct openArray_0_Is78vjs1_con0ljxz8{
  RefCase_0_ref3e1grm1* a_0;
  NI64 len_0;}
openArray_0_Is78vjs1_con0ljxz8;
typedef struct openArray_0_If5caa5_tes5qf0171{
  X60Qt_0_IAarrayAfS64ZS2_ask5c81m5* a_0;
  NI64 len_0;}
openArray_0_If5caa5_tes5qf0171;
typedef struct openArray_0_I8jqt5c1_ask5c81m5{
  NF64* a_0;
  NI64 len_0;}
openArray_0_I8jqt5c1_ask5c81m5;
typedef struct HSlice_0_I6e0t4q1_ans73xenm{
  NI64 a_0;
  NI64 b_0;}
HSlice_0_I6e0t4q1_ans73xenm;
typedef struct openArray_0_Iud7g38_ans73xenm{
  Index_0_braz3ue8c* a_0;
  NI64 len_0;}
openArray_0_Iud7g38_ans73xenm;
typedef struct openArray_0_Ijejnmx1_funtz6gny{
  NB8* a_0;
  NI64 len_0;}
openArray_0_Ijejnmx1_funtz6gny;
typedef struct seq_0_Iotb7mc_alg6wab0a{
  NI64 len_0;
  NI64* data_0;}
seq_0_Iotb7mc_alg6wab0a;
typedef struct openArray_0_Ij9i6zj_alg6wab0a{
  NI64* a_0;
  NI64 len_0;}
openArray_0_Ij9i6zj_alg6wab0a;
typedef struct seq_0_Ixdx2fh1_alg6wab0a{
  NI64 len_0;
  string_0_sysvq0asl* data_0;}
seq_0_Ixdx2fh1_alg6wab0a;
typedef struct seq_0_Ikibori_con0ljxz8{
  NI64 len_0;
  RefCase_0_ref3e1grm1* data_0;}
seq_0_Ikibori_con0ljxz8;
typedef struct seq_0_Izimvvd1_ans73xenm{
  NI64 len_0;
  NF64* data_0;}
seq_0_Izimvvd1_ans73xenm;
typedef struct Complex_0_Ilfacl51_ask5c81m5{
  NF64 re_0;
  NF64 im_0;}
Complex_0_Ilfacl51_ask5c81m5;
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
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22{
  ErrorCode_0_sysvq0asl fld_0;
  NB8 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm{
  ErrorCode_0_sysvq0asl fld_0;
  NF64 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm;
typedef struct LinearRegression_0_linvt8yul{
  NB8 fitIntercept_0;
  NF64 tol_0;}
LinearRegression_0_linvt8yul;
typedef struct FittedLinearRegression_0_linvt8yul{
  LinearRegression_0_linvt8yul settings_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* coef_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* intercept_0;
  NI64 rank_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* singular_0;}
FittedLinearRegression_0_linvt8yul;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_linvt8yul{
  ErrorCode_0_sysvq0asl fld_0;
  FittedLinearRegression_0_linvt8yul fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_linvt8yul;
typedef NU8 SvdSolver_0_pcahx4ucm;

#define autoSolver_0_pcahx4ucm ((NU8)IL64(0))
#define fullSvd_0_pcahx4ucm ((NU8)IL64(1))
#define covarianceEigh_0_pcahx4ucm ((NU8)IL64(2))
typedef struct PCA_0_pcahx4ucm{
  NI64 nComponents_0;
  NF64 share_0;
  NB8 whiten_0;
  SvdSolver_0_pcahx4ucm svdSolver_0;}
PCA_0_pcahx4ucm;
typedef struct FittedPCA_0_pcahx4ucm{
  PCA_0_pcahx4ucm settings_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* components_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* explainedVariance_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* explainedVarianceRatio_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* singularValues_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* mean_0;
  NF64 noiseVariance_0;
  NI64 nComponents_0;
  SvdSolver_0_pcahx4ucm svdSolver_0;}
FittedPCA_0_pcahx4ucm;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_pcahx4ucm{
  ErrorCode_0_sysvq0asl fld_0;
  FittedPCA_0_pcahx4ucm fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_pcahx4ucm;
typedef struct X60Qt_0_IAarrayAfS64ZS2_ask5c81m5{
  NF64 a[IL64(2)];}
X60Qt_0_IAarrayAfS64ZS2_ask5c81m5;
typedef struct X60Qt_0_IAarrayAR0AfS64ZS2ZS4_tesyxaktm1{
  X60Qt_0_IAarrayAfS64ZS2_ask5c81m5 a[IL64(4)];}
X60Qt_0_IAarrayAR0AfS64ZS2ZS4_tesyxaktm1;
typedef struct X60Qt_0_IAarrayAfS64ZS4_deci2zzl5{
  NF64 a[IL64(4)];}
X60Qt_0_IAarrayAfS64ZS4_deci2zzl5;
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
typedef struct seq_0_I2o7qlg1_ans73xenm{
  NI64 len_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** data_0;}
seq_0_I2o7qlg1_ans73xenm;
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
typedef struct X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm{
  Index_0_braz3ue8c a[IL64(1)];}
X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm;
typedef struct X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm{
  Index_0_braz3ue8c a[IL64(2)];}
X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm;
typedef struct X60Qt_0_IAarrayAboolZS2_tes0qtkz8{
  NB8 a[IL64(2)];}
X60Qt_0_IAarrayAboolZS2_tes0qtkz8;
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
typedef struct seq_0_I0tuylb_ans73xenm{
  NI64 len_0;
  RefArg_0_ref3e1grm1* data_0;}
seq_0_I0tuylb_ans73xenm;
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
typedef struct RefFile_0_ref3e1grm1{
  string_0_sysvq0asl numpy_0;
  string_0_sysvq0asl scipy_0;
  string_0_sysvq0asl scikitLearn_0;
  string_0_sysvq0asl function_0;
  seq_0_Ikibori_con0ljxz8 cases_0;
  seq_0_Ixdx2fh1_alg6wab0a problems_0;}
RefFile_0_ref3e1grm1;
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
typedef struct Rtti_0_sysvq0asl{
  NI64 dl_0;
  NU32* dy_0;
  void* mt_0[];}
Rtti_0_sysvq0asl;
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
static inline openArray_0_If5caa5_tes5qf0171 toOpenArray_0_I46fd3u1_tesyxaktm1(X60Qt_0_IAarrayAR0AfS64ZS2ZS4_tesyxaktm1* x_14);
static inline RefCase_0_ref3e1grm1* getQ_11_Iq4ir5q1X60Qbody_0_tesyxaktm1(openArray_0_Is78vjs1_con0ljxz8 xX60Qb_26, NI64 idxX60Qb_2);
static inline NB8* getQ_11_IutxhhpX60Qbody_0_tesyxaktm1(openArray_0_Ijejnmx1_funtz6gny xX60Qb_31, NI64 idxX60Qb_3);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm dest_0);
X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* src_0);
void eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_0_tesyxaktm1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_linvt8yul* dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_0_tesyxaktm1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_pcahx4ucm* dest_0);
void eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0);
void eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesyxaktm1(X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* dest_0);
X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesyxaktm1(X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* src_0);
extern seq_0_Iotb7mc_alg6wab0a shape_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_2);
extern NB8 eqQ_25_Iobtno91_con0ljxz8(seq_0_Iotb7mc_alg6wab0a x_44, seq_0_Iotb7mc_alg6wab0a y_14);
extern DType_0_dtyez3dct1 dtype_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_1);
extern __thread X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* exc_0_sysvq0asl;
extern void eQdestroy_1_Iez2nr5_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_7);
extern string_0_sysvq0asl dollarQ_10_Ivupm3n_elef3abwb1(seq_0_Iotb7mc_alg6wab0a x_30);
extern string_0_sysvq0asl name_0_dtyez3dct1(DType_0_dtyez3dct1 d_0);
extern NI64 len_4_sysvq0asl(string_0_sysvq0asl s_38);
extern string_0_sysvq0asl newStringOfCap_0_sysvq0asl(NI64 len_8);
extern void add_2_sysvq0asl(string_0_sysvq0asl* s_61, string_0_sysvq0asl part_0);
extern void write_0_syn1lfpjv(X60Qt_0_IArefSX46ileX4fbjX2e0X2esyn1lfpjv_fil5gtkhy* f_6, string_0_sysvq0asl s_0);
extern X60Qt_0_IArefSX46ileX4fbjX2e0X2esyn1lfpjv_fil5gtkhy* stdout_0_syn1lfpjv;
extern void write_7_syn1lfpjv(X60Qt_0_IArefSX46ileX4fbjX2e0X2esyn1lfpjv_fil5gtkhy* f_13, NC8 c_0);
extern N_NOINLINE void __attribute__((noreturn)) failedAssertImpl_0_assy765wm(string_0_sysvq0asl msg_1);
extern void nimStrDestroy(string_0_sysvq0asl s_49);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm minusQ_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_8, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_8);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm abs_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_3);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm slashQ_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_22, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_22);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm leQ_1_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_61, NF64 x2_61);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm all_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_130, NB8 keepdims_22);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22 toBool_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_90);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm max_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_121, NB8 keepdims_13);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm toFloat_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_87);
extern string_0_sysvq0asl dollarQ_8_sysvq0asl(NF64 x_412);
extern Backend_0_dis5o5k5u1 backend_1_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_3_funtz6gny(NF64 x_51, Backend_0_dis5o5k5u1 backend_5);
static inline NB8 arcDec_0_sysvq0asl(NI64* memLoc_1);
extern void eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1(Array_Obj_0_dis5o5k5u1 dest_0);
extern void deallocFixed_0_sysvq0asl(void* p_30);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm astype_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_10, DType_0_dtyez3dct1 to_0, NB8 copy_0);
extern RefFile_0_ref3e1grm1 parseReference_0_ref3e1grm1(string_0_sysvq0asl text_0);
extern string_0_sysvq0asl const linearRegressionCases_0_linoermpj;
static inline NI64 len_3_Ixq6taz_alg6wab0a(seq_0_Ixdx2fh1_alg6wab0a s_17);
static inline NI64 len_3_Iiitoqm1_con0ljxz8(seq_0_Ikibori_con0ljxz8 s_89);
static inline openArray_0_Is78vjs1_con0ljxz8 toOpenArray_1_I95j6tz_con0ljxz8(seq_0_Ikibori_con0ljxz8* s_87);
static inline NI64 len_6_Ijtdt35_con0ljxz8(openArray_0_Is78vjs1_con0ljxz8 a_74);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm given_0_ans73xenm(RefCase_0_ref3e1grm1* c_0, string_0_sysvq0asl name_0, Backend_0_dis5o5k5u1 backend_1);
extern void eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1(RefFile_0_ref3e1grm1* dest_0);
extern NB8 eqQ_21_sysvq0asl(string_0_sysvq0asl a_68, string_0_sysvq0asl b_18);
extern LongString_0_sysvq0asl const strlit_0_I16844499617123814129_tesj9bdp71;
extern LinearRegression_0_linvt8yul linearRegression_0_linvt8yul(NB8 fitIntercept_0, NF64 tol_0);
extern RefArg_0_ref3e1grm1 arg_0_ref3e1grm1(RefCase_0_ref3e1grm1* c_3, string_0_sysvq0asl name_3);
extern LongString_0_sysvq0asl const strlit_0_I14737178648630953418_tesj9bdp71;
extern void eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1(RefArg_0_ref3e1grm1* dest_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_linvt8yul fit_0_linvt8yul(LinearRegression_0_linvt8yul s_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* y_0);
extern RefArray_0_ref3e1grm1 answer_0_ref3e1grm1(RefCase_0_ref3e1grm1* c_5, string_0_sysvq0asl name_5);
static inline NF64* getQ_8_Icpmxdm_ans73xenm(seq_0_Izimvvd1_ans73xenm* s_5, NI64 i_3);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm wanted_0_ans73xenm(RefCase_0_ref3e1grm1* c_2, string_0_sysvq0asl name_1, Backend_0_dis5o5k5u1 backend_3);
extern void eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1(RefArray_0_ref3e1grm1* dest_0);
static inline NI64* getQ_8_Ii9b88k_ans73xenm(seq_0_Iotb7mc_alg6wab0a* s_9, NI64 i_5);
extern LongString_0_sysvq0asl const strlit_0_I8109438712584922037_ans73xenm;
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm vectorNorm_0_lin4r0h4e(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_7, NF64 ord_1, NB8 keepdims_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm predict_0_linvt8yul(FittedLinearRegression_0_linvt8yul* m_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X_1);
extern LongString_0_sysvq0asl const strlit_0_I3321167643848816501_tes6ki73k1;
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm score_0_linvt8yul(FittedLinearRegression_0_linvt8yul* m_1, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X_2, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* y_1);
static inline NF64 abs_1_sysvq0asl(NF64 x_378);
extern NB8 hasArg_0_ref3e1grm1(RefCase_0_ref3e1grm1* c_2, string_0_sysvq0asl name_2);
extern PCA_0_pcahx4ucm pca_1_pcahx4ucm(NI64 nComponents_0, NB8 whiten_0, SvdSolver_0_pcahx4ucm svdSolver_0);
extern PCA_0_pcahx4ucm pca_2_pcahx4ucm(NF64 share_0, NB8 whiten_1, SvdSolver_0_pcahx4ucm svdSolver_1);
extern string_0_sysvq0asl const pcaCases_0_pcaup8pj61;
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_pcahx4ucm fit_0_pcahx4ucm(PCA_0_pcahx4ucm s_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X_0);
extern string_0_sysvq0asl answerText_0_ref3e1grm1(RefCase_0_ref3e1grm1* c_6, string_0_sysvq0asl name_6);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm starQ_1_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_16, NF64 x2_16);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm expandDims_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_96, NI64 axis_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm plusQ_1_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_2, NF64 x2_2);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm slashQ_3_opeox9hqg(NF64 x1_25, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_25);
extern LongString_0_sysvq0asl const strlit_0_I13525506450448731334_tesj9bdp71;
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm transform_0_pcahx4ucm(FittedPCA_0_pcahx4ucm* m_1, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm inverseTransform_0_pcahx4ucm(FittedPCA_0_pcahx4ucm* m_2, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* Z_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_0_I72g21y_tes5qf0171(openArray_0_If5caa5_tes5qf0171 x_28, Backend_0_dis5o5k5u1 backend_15);
static inline openArray_0_I8jqt5c1_ask5c81m5 toOpenArray_0_I93cc16_tesv63m331(X60Qt_0_IAarrayAfS64ZS4_deci2zzl5* x_55);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_0_I3vc22c1_ask8eew22(openArray_0_I8jqt5c1_ask5c81m5 x_8, Backend_0_dis5o5k5u1 backend_2);
static inline HSlice_0_I6e0t4q1_ans73xenm ___1_If4noih_ans73xenm(NI64 a_13, NI64 b_3);
extern Index_0_braz3ue8c toIndex_2_braz3ue8c(HSlice_0_I6e0t4q1_ans73xenm s_0);
static inline openArray_0_Iud7g38_ans73xenm toOpenArray_0_Injszpv1_ans73xenm(X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm* x_8);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm index_0_braz3ue8c(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_4, openArray_0_Iud7g38_ans73xenm indices_6);
extern void eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c(Index_0_braz3ue8c* dest_0);
extern Index_0_braz3ue8c specialIndex_0_braz3ue8c(IndexKind_0_braz3ue8c kind_0);
extern Index_0_braz3ue8c toIndex_0_braz3ue8c(NI64 i_0);
static inline openArray_0_Iud7g38_ans73xenm toOpenArray_0_Ipcspu61_ans73xenm(X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm* x_6);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm slashQ_1_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_23, NF64 x2_23);
static inline openArray_0_Ijejnmx1_funtz6gny toOpenArray_0_Ivuqig1_tes0qtkz8(X60Qt_0_IAarrayAboolZS2_tes0qtkz8* x_19);
static inline NI64 len_6_Ilkl1th1_funtz6gny(openArray_0_Ijejnmx1_funtz6gny a_50);
extern NB8 held_0_defnmf4di(DType_0_dtyez3dct1 d_0, Backend_0_dis5o5k5u1 b_0);
static inline void arcInc_0_sysvq0asl(NI64* memLoc_0);
extern void eQdestroyQ_SX46ittedX4cinearX52egressionX2e0X2elinvt8yul_0_linvt8yul(FittedLinearRegression_0_linvt8yul* dest_0);
extern void eQdestroyQ_SX46ittedX50X43X41X2e0X2epcahx4ucm_0_pcahx4ucm(FittedPCA_0_pcahx4ucm* dest_0);
extern N_NOINLINE void X60Qini_0_sysvq0asl(void);
extern N_NOINLINE void X60Qini_0_syn1lfpjv(void);
extern N_NOINLINE void X60Qini_0_vfsc9jn7(void);
extern N_NOINLINE void X60Qini_0_nifrvbbuv(void);
extern N_NOINLINE void X60Qini_0_nim09iemr(void);
extern N_NOINLINE void X60Qini_0_jud0a8e9p1(void);
extern string_0_sysvq0asl ampQ_3_sysvq0asl(string_0_sysvq0asl a_72, string_0_sysvq0asl b_22);
extern N_NOINLINE void __attribute__((noreturn)) panic_0_sysvq0asl(string_0_sysvq0asl s_81);
extern LongString_0_sysvq0asl const strlit_0_I12772532834582577562_ans73xenm;
extern LongString_0_sysvq0asl const strlit_0_I7548690297617547839_ans73xenm;
LongString_0_sysvq0asl const strlit_0_I15017303058647739809_tesyxaktm1 = {
  .fullLen_0 = IL64(22), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " times what is allowed"}
;
LongString_0_sysvq0asl const strlit_0_I6127251367635080197_tesyxaktm1 = {
  .fullLen_0 = IL64(9), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "exactCoef"}
;
LongString_0_sysvq0asl const strlit_0_I16502983349733164178_tesyxaktm1 = {
  .fullLen_0 = IL64(14), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "exactIntercept"}
;
LongString_0_sysvq0asl const strlit_0_I4634210609768824224_tesyxaktm1 = {
  .fullLen_0 = IL64(8), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "singular"}
;
LongString_0_sysvq0asl const strlit_0_I16063658859029721652_tesyxaktm1 = {
  .fullLen_0 = IL64(15), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "covariance_eigh"}
;
LongString_0_sysvq0asl const strlit_0_I7990612802294136219_tesyxaktm1 = {
  .fullLen_0 = IL64(9), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "svdSolver"}
;
LongString_0_sysvq0asl const strlit_0_I11106408254101124013_tesyxaktm1 = {
  .fullLen_0 = IL64(11), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "nComponents"}
;
LongString_0_sysvq0asl const strlit_0_I3692641766716307760_tesyxaktm1 = {
  .fullLen_0 = IL64(15), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "exactComponents"}
;
LongString_0_sysvq0asl const strlit_0_I4787172155217353737_tesyxaktm1 = {
  .fullLen_0 = IL64(10), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "components"}
;
LongString_0_sysvq0asl const strlit_0_I11311946109196657495_tesyxaktm1 = {
  .fullLen_0 = IL64(19), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "exactSingularValues"}
;
LongString_0_sysvq0asl const strlit_0_I7084693840635047782_tesyxaktm1 = {
  .fullLen_0 = IL64(14), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "singularValues"}
;
LongString_0_sysvq0asl const strlit_0_I5821085457348317661_tesyxaktm1 = {
  .fullLen_0 = IL64(22), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "explainedVarianceRatio"}
;
LongString_0_sysvq0asl const strlit_0_I6318496915469299970_tesyxaktm1 = {
  .fullLen_0 = IL64(13), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "noiseVariance"}
;
LongString_0_sysvq0asl const strlit_0_I14182860111513457818_tesyxaktm1 = {
  .fullLen_0 = IL64(11), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "transformed"}
;
NB8 X60QiniGuard_0_tesyxaktm1;
ErrorCode_0_sysvq0asl near_0_tesyxaktm1(RefCase_0_ref3e1grm1* c_0, string_0_sysvq0asl what_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* got_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* want_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* within_0){
  {
    seq_0_Iotb7mc_alg6wab0a X60Qx_2 = shape_0_bachjlq201(got_0);
    seq_0_Iotb7mc_alg6wab0a X60Qx_3 = shape_0_bachjlq201(want_0);
    NB8 X60Qx_4 = eqQ_25_Iobtno91_con0ljxz8(X60Qx_2, X60Qx_3);
    if  ((!X60Qx_4)) {
      {
        goto X60QL_1;}}
    ;
    {
      DType_0_dtyez3dct1 X60Qx_5 = dtype_0_bachjlq201(got_0);
      DType_0_dtyez3dct1 X60Qx_6 = dtype_0_bachjlq201(want_0);
      if  (X60Qx_5 == X60Qx_6) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_0 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_3);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_2);
          exc_0_sysvq0asl = X60QexitExc_0;
          goto X60QL_0;}}
      ;}
    X60QL_1: ;
    seq_0_Iotb7mc_alg6wab0a X60Qx_7 = shape_0_bachjlq201(got_0);
    string_0_sysvq0asl X60Qdc_1 = dollarQ_10_Ivupm3n_elef3abwb1(X60Qx_7);
    DType_0_dtyez3dct1 X60Qx_8 = dtype_0_bachjlq201(got_0);
    string_0_sysvq0asl X60Qdc_2 = name_0_dtyez3dct1(X60Qx_8);
    seq_0_Iotb7mc_alg6wab0a X60Qx_9 = shape_0_bachjlq201(want_0);
    string_0_sysvq0asl X60Qdc_3 = dollarQ_10_Ivupm3n_elef3abwb1(X60Qx_9);
    DType_0_dtyez3dct1 X60Qx_10 = dtype_0_bachjlq201(want_0);
    string_0_sysvq0asl X60Qdc_4 = name_0_dtyez3dct1(X60Qx_10);
    NI64 X60Qx_11 = len_4_sysvq0asl((*c_0).label_0);
    NI64 X60Qx_12 = len_4_sysvq0asl(what_0);
    NI64 X60Qx_13 = len_4_sysvq0asl(X60Qdc_1);
    NI64 X60Qx_14 = len_4_sysvq0asl(X60Qdc_2);
    NI64 X60Qx_15 = len_4_sysvq0asl(X60Qdc_3);
    NI64 X60Qx_16 = len_4_sysvq0asl(X60Qdc_4);
    string_0_sysvq0asl X60Qdc_5 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(((NI64)(((NI64)(((NI64)(((NI64)(X60Qx_11 + X60Qx_12)) + X60Qx_13)) + X60Qx_14)) + X60Qx_15)) + X60Qx_16)) + IL64(17))));
    add_2_sysvq0asl((&X60Qdc_5), (string_0_sysvq0asl){
      .bytes_0 = 9097699891758342ull, .more_0 = NIM_NIL}
    );
    add_2_sysvq0asl((&X60Qdc_5), (*c_0).label_0);
    add_2_sysvq0asl((&X60Qdc_5), (string_0_sysvq0asl){
      .bytes_0 = 8193ull, .more_0 = NIM_NIL}
    );
    add_2_sysvq0asl((&X60Qdc_5), what_0);
    add_2_sysvq0asl((&X60Qdc_5), (string_0_sysvq0asl){
      .bytes_0 = 2112002ull, .more_0 = NIM_NIL}
    );
    add_2_sysvq0asl((&X60Qdc_5), X60Qdc_1);
    add_2_sysvq0asl((&X60Qdc_5), (string_0_sysvq0asl){
      .bytes_0 = 8193ull, .more_0 = NIM_NIL}
    );
    add_2_sysvq0asl((&X60Qdc_5), X60Qdc_2);
    add_2_sysvq0asl((&X60Qdc_5), (string_0_sysvq0asl){
      .bytes_0 = 9135221192535046ull, .more_0 = NIM_NIL}
    );
    add_2_sysvq0asl((&X60Qdc_5), X60Qdc_3);
    add_2_sysvq0asl((&X60Qdc_5), (string_0_sysvq0asl){
      .bytes_0 = 8193ull, .more_0 = NIM_NIL}
    );
    add_2_sysvq0asl((&X60Qdc_5), X60Qdc_4);
    write_0_syn1lfpjv(stdout_0_syn1lfpjv, X60Qdc_5);
    write_7_syn1lfpjv(stdout_0_syn1lfpjv, (NC8)'\012');
    if  ((!NIM_FALSE)) {
      {
        failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
          .bytes_0 = 0ull, .more_0 = NIM_NIL}
        );}}
    ;
    nimStrDestroy(X60Qdc_5);
    nimStrDestroy(X60Qdc_4);
    nimStrDestroy(X60Qdc_3);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_9);
    nimStrDestroy(X60Qdc_2);
    nimStrDestroy(X60Qdc_1);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_7);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_3);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_2);}
  X60QL_0: ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_0 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(got_0);
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_1 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(want_0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_17 = minusQ_0_opeox9hqg(X60Qxc_0, X60Qxc_1);
  if  (X60Qx_17.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_1 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_17);
    exc_0_sysvq0asl = X60QexitExc_1;
    return X60Qx_17.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_18 = abs_0_funtz6gny(X60Qx_17.fld_1);
  if  (X60Qx_18.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_2 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_18);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_17);
    exc_0_sysvq0asl = X60QexitExc_2;
    return X60Qx_18.fld_0;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_0 = X60Qx_18.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1((&X60Qx_18.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_2 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(within_0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm off_0 = slashQ_0_opeox9hqg(X60Qtmp_0, X60Qxc_2);
  if  (off_0.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_3 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(off_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_18);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_17);
    exc_0_sysvq0asl = X60QexitExc_3;
    return off_0.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_19 = leQ_1_opeox9hqg(off_0.fld_1, 1.0);
  if  (X60Qx_19.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_4 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_19);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(off_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_18);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_17);
    exc_0_sysvq0asl = X60QexitExc_4;
    return X60Qx_19.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_20 = all_0_funtz6gny(X60Qx_19.fld_1, NIM_FALSE);
  if  (X60Qx_20.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_5 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_20);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_19);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(off_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_18);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_17);
    exc_0_sysvq0asl = X60QexitExc_5;
    return X60Qx_20.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22 X60Qx_21 = toBool_0_funtz6gny(X60Qx_20.fld_1);
  if  (X60Qx_21.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_6 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_20);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_19);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(off_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_18);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_17);
    exc_0_sysvq0asl = X60QexitExc_6;
    return X60Qx_21.fld_0;}
  ;
  if  ((!X60Qx_21.fld_1)) {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_22 = max_0_funtz6gny(off_0.fld_1, NIM_FALSE);
      if  (X60Qx_22.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_7 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_22);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_20);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_19);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(off_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_18);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_17);
        exc_0_sysvq0asl = X60QexitExc_7;
        return X60Qx_22.fld_0;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qx_23 = toFloat_0_funtz6gny(X60Qx_22.fld_1);
      if  (X60Qx_23.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_8 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_22);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_20);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_19);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(off_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_18);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_17);
        exc_0_sysvq0asl = X60QexitExc_8;
        return X60Qx_23.fld_0;}
      ;
      string_0_sysvq0asl X60Qdc_6 = dollarQ_8_sysvq0asl(X60Qx_23.fld_1);
      NI64 X60Qx_24 = len_4_sysvq0asl((*c_0).label_0);
      NI64 X60Qx_25 = len_4_sysvq0asl(what_0);
      NI64 X60Qx_26 = len_4_sysvq0asl(X60Qdc_6);
      string_0_sysvq0asl X60Qdc_7 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(((NI64)(X60Qx_24 + X60Qx_25)) + X60Qx_26)) + IL64(31))));
      add_2_sysvq0asl((&X60Qdc_7), (string_0_sysvq0asl){
        .bytes_0 = 9097699891758342ull, .more_0 = NIM_NIL}
      );
      add_2_sysvq0asl((&X60Qdc_7), (*c_0).label_0);
      add_2_sysvq0asl((&X60Qdc_7), (string_0_sysvq0asl){
        .bytes_0 = 8193ull, .more_0 = NIM_NIL}
      );
      add_2_sysvq0asl((&X60Qdc_7), what_0);
      add_2_sysvq0asl((&X60Qdc_7), (string_0_sysvq0asl){
        .bytes_0 = 2112002ull, .more_0 = NIM_NIL}
      );
      add_2_sysvq0asl((&X60Qdc_7), X60Qdc_6);
      add_2_sysvq0asl((&X60Qdc_7), (string_0_sysvq0asl){
        .bytes_0 = 2338324152130478334ull, .more_0 = (&strlit_0_I15017303058647739809_tesyxaktm1)}
      );
      write_0_syn1lfpjv(stdout_0_syn1lfpjv, X60Qdc_7);
      write_7_syn1lfpjv(stdout_0_syn1lfpjv, (NC8)'\012');
      if  ((!NIM_FALSE)) {
        {
          failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
            .bytes_0 = 0ull, .more_0 = NIM_NIL}
          );}}
      ;
      nimStrDestroy(X60Qdc_7);
      nimStrDestroy(X60Qdc_6);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_22);}}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_9 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_20);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_19);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(off_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_18);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_17);
  exc_0_sysvq0asl = X60QexitExc_9;
  return IL64(0);}
ErrorCode_0_sysvq0asl near_1_tesyxaktm1(RefCase_0_ref3e1grm1* c_1, string_0_sysvq0asl what_1, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* got_1, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* want_1, NF64 within_1){
  Backend_0_dis5o5k5u1 X60Qx_27 = backend_1_bachjlq201(got_1);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_28 = asarray_3_funtz6gny(within_1, X60Qx_27);
  if  (X60Qx_28.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_10 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3 = X60Qx_28.fld_1;
          {
            if  (destX60Qh_3) {
              NB8 X60QxX60Qh_4 = arcDec_0_sysvq0asl((&(*destX60Qh_3).r_00));
              if  (X60QxX60Qh_4) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_3).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_3);}
              ;}
            ;
            returnLabelX60Qh_5: ;}}
        returnLabelX60Qh_2: ;}}
    exc_0_sysvq0asl = X60QexitExc_10;
    return X60Qx_28.fld_0;}
  ;
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = near_0_tesyxaktm1((&(*c_1)), what_1, got_1, want_1, X60Qx_28.fld_1);
  if  (X60QcanRaise_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_11 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_8 = X60Qx_28.fld_1;
          {
            if  (destX60Qh_8) {
              NB8 X60QxX60Qh_9 = arcDec_0_sysvq0asl((&(*destX60Qh_8).r_00));
              if  (X60QxX60Qh_9) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_8).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_8);}
              ;}
            ;
            returnLabelX60Qh_10: ;}}
        returnLabelX60Qh_7: ;}}
    exc_0_sysvq0asl = X60QexitExc_11;
    return X60QcanRaise_0;}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_12 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_13 = X60Qx_28.fld_1;
        {
          if  (destX60Qh_13) {
            NB8 X60QxX60Qh_14 = arcDec_0_sysvq0asl((&(*destX60Qh_13).r_00));
            if  (X60QxX60Qh_14) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_13).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_13);}
            ;}
          ;
          returnLabelX60Qh_15: ;}}
      returnLabelX60Qh_12: ;}}
  exc_0_sysvq0asl = X60QexitExc_12;
  return IL64(0);}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm largest_0_tesyxaktm1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm result_0;
  result_0.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_29 = astype_0_bachjlq201(x_0, IL64(10), NIM_TRUE);
  if  (X60Qx_29.fld_0) {
    result_0.fld_0 = X60Qx_29.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_13 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_29);
    exc_0_sysvq0asl = X60QexitExc_13;
    return result_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_30 = abs_0_funtz6gny(X60Qx_29.fld_1);
  if  (X60Qx_30.fld_0) {
    result_0.fld_0 = X60Qx_30.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_14 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_29);
    exc_0_sysvq0asl = X60QexitExc_14;
    return result_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_31 = max_0_funtz6gny(X60Qx_30.fld_1, NIM_FALSE);
  if  (X60Qx_31.fld_0) {
    result_0.fld_0 = X60Qx_31.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_15 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_31);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_29);
    exc_0_sysvq0asl = X60QexitExc_15;
    return result_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60QcanRaise_0 = toFloat_0_funtz6gny(X60Qx_31.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_0.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_16 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_31);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_30);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_29);
    exc_0_sysvq0asl = X60QexitExc_16;
    return result_0;}
  ;
  result_0.fld_1 = X60QcanRaise_0.fld_1;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_17 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_31);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_30);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_29);
  exc_0_sysvq0asl = X60QexitExc_17;
  return result_0;}
ErrorCode_0_sysvq0asl testLines_0_tesyxaktm1(Backend_0_dis5o5k5u1 backend_0){
  RefFile_0_ref3e1grm1 file_0 = parseReference_0_ref3e1grm1(linearRegressionCases_0_linoermpj);
  {
    NI64 X60Qx_34 = len_3_Ixq6taz_alg6wab0a(file_0.problems_0);
    if  ((!(X60Qx_34 == IL64(0)))) {
      {
        goto X60QL_33;}}
    ;
    {
      NI64 X60Qx_35 = len_3_Iiitoqm1_con0ljxz8(file_0.cases_0);
      if  (X60Qx_35 == IL64(11)) {
        {
          goto X60QL_32;}}
      ;}
    X60QL_33: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );}
  X60QL_32: ;
  openArray_0_Is78vjs1_con0ljxz8 X60Qx_36 = toOpenArray_1_I95j6tz_con0ljxz8((&file_0.cases_0));
  {
    NI64 X60Qii_0 = IL64(0);
    NI64 X60Qii_1 = len_6_Ijtdt35_con0ljxz8(X60Qx_36);
    if  (X60Qii_0 < X60Qii_1) {
      while  (NIM_TRUE) {
        {
          RefCase_0_ref3e1grm1* X60Qii_2 = getQ_11_Iq4ir5q1X60Qbody_0_tesyxaktm1(X60Qx_36, X60Qii_0);
          {
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_4 = given_0_ans73xenm((&(*X60Qii_2)), (string_0_sysvq0asl){
              .bytes_0 = 22529ull, .more_0 = NIM_NIL}
            , backend_0);
            if  (X60Qii_4.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_18 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_4);
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
              exc_0_sysvq0asl = X60QexitExc_18;
              return X60Qii_4.fld_0;}
            ;
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_5 = given_0_ans73xenm((&(*X60Qii_2)), (string_0_sysvq0asl){
              .bytes_0 = 30977ull, .more_0 = NIM_NIL}
            , backend_0);
            if  (X60Qii_5.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_19 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_5);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_4);
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
              exc_0_sysvq0asl = X60QexitExc_19;
              return X60Qii_5.fld_0;}
            ;
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_6 = given_0_ans73xenm((&(*X60Qii_2)), (string_0_sysvq0asl){
              .bytes_0 = 2003136003ull, .more_0 = NIM_NIL}
            , backend_0);
            if  (X60Qii_6.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_20 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_6);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_5);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_4);
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
              exc_0_sysvq0asl = X60QexitExc_20;
              return X60Qii_6.fld_0;}
            ;
            LinearRegression_0_linvt8yul X60Qii_7;
            NB8 X60Qii_8 = eqQ_21_sysvq0asl((*X60Qii_2).label_0, (string_0_sysvq0asl){
              .bytes_0 = 7310309144499413502ull, .more_0 = (&strlit_0_I16844499617123814129_tesj9bdp71)}
            );
            if  (X60Qii_8) {
              {
                LinearRegression_0_linvt8yul X60Qii_9 = linearRegression_0_linvt8yul(NIM_TRUE, 0.1);
                X60Qii_7 = X60Qii_9;}}
            else {
              {
                RefArg_0_ref3e1grm1 X60Qii_10 = arg_0_ref3e1grm1((&(*X60Qii_2)), (string_0_sysvq0asl){
                  .bytes_0 = 7310589356893890302ull, .more_0 = (&strlit_0_I14737178648630953418_tesj9bdp71)}
                );
                LinearRegression_0_linvt8yul X60Qii_11 = linearRegression_0_linvt8yul(X60Qii_10.boolValue_0, 0.000001);
                X60Qii_7 = X60Qii_11;
                eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_10));}}
            ;
            LinearRegression_0_linvt8yul X60Qii_12 = X60Qii_7;
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_linvt8yul X60Qii_13 = fit_0_linvt8yul(X60Qii_12, X60Qii_4.fld_1, X60Qii_5.fld_1);
            if  (X60Qii_13.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_21 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_0_tesyxaktm1((&X60Qii_13));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_6);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_5);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_4);
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
              exc_0_sysvq0asl = X60QexitExc_21;
              return X60Qii_13.fld_0;}
            ;
            RefArray_0_ref3e1grm1 X60Qii_14 = answer_0_ref3e1grm1((&(*X60Qii_2)), (string_0_sysvq0asl){
              .bytes_0 = 114776045089285ull, .more_0 = NIM_NIL}
            );
            NF64* X60Qii_15 = getQ_8_Icpmxdm_ans73xenm((&X60Qii_14.f_0), IL64(0));
            NF64 X60Qii_16 = ((NF64)(((NF64)1.7763568394002505e-15) * (*X60Qii_15)));
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_17 = wanted_0_ans73xenm((&(*X60Qii_2)), (string_0_sysvq0asl){
              .bytes_0 = 8017379731835479550ull, .more_0 = (&strlit_0_I6127251367635080197_tesyxaktm1)}
            , backend_0);
            if  (X60Qii_17.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_22 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_17);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_14));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_0_tesyxaktm1((&X60Qii_13));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_6);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_5);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_4);
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
              exc_0_sysvq0asl = X60QexitExc_22;
              return X60Qii_17.fld_0;}
            ;
            ErrorCode_0_sysvq0asl X60QcanRaise_0 = near_1_tesyxaktm1((&(*X60Qii_2)), (string_0_sysvq0asl){
              .bytes_0 = 439788462852ull, .more_0 = NIM_NIL}
            , X60Qii_13.fld_1.coef_0, X60Qii_17.fld_1, X60Qii_16);
            if  (X60QcanRaise_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_23 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_17);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_14));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_0_tesyxaktm1((&X60Qii_13));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_6);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_5);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_4);
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
              exc_0_sysvq0asl = X60QexitExc_23;
              return X60QcanRaise_0;}
            ;
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_18 = wanted_0_ans73xenm((&(*X60Qii_2)), (string_0_sysvq0asl){
              .bytes_0 = 7947010987657815550ull, .more_0 = (&strlit_0_I16502983349733164178_tesyxaktm1)}
            , backend_0);
            if  (X60Qii_18.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_24 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_18);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_17);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_14));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_0_tesyxaktm1((&X60Qii_13));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_6);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_5);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_4);
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
              exc_0_sysvq0asl = X60QexitExc_24;
              return X60Qii_18.fld_0;}
            ;
            seq_0_Iotb7mc_alg6wab0a X60Qii_19 = shape_0_bachjlq201(X60Qii_4.fld_1);
            NI64* X60Qii_20 = getQ_8_Ii9b88k_ans73xenm((&X60Qii_19), IL64(1));
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qii_21 = largest_0_tesyxaktm1(X60Qii_4.fld_1);
            if  (X60Qii_21.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_25 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_19);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_18);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_17);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_14));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_0_tesyxaktm1((&X60Qii_13));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_6);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_5);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_4);
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
              exc_0_sysvq0asl = X60QexitExc_25;
              return X60Qii_21.fld_0;}
            ;
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qii_22 = largest_0_tesyxaktm1(X60Qii_5.fld_1);
            if  (X60Qii_22.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_26 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_19);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_18);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_17);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_14));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_0_tesyxaktm1((&X60Qii_13));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_6);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_5);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_4);
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
              exc_0_sysvq0asl = X60QexitExc_26;
              return X60Qii_22.fld_0;}
            ;
            ErrorCode_0_sysvq0asl X60QcanRaise_1 = near_1_tesyxaktm1((&(*X60Qii_2)), (string_0_sysvq0asl){
              .bytes_0 = 7305808800595732990ull, .more_0 = (&strlit_0_I8109438712584922037_ans73xenm)}
            , X60Qii_13.fld_1.intercept_0, X60Qii_18.fld_1, ((NF64)(((NF64)(X60Qii_16 * ((NF64)(1.0 + ((NF64)(((NF64)(*X60Qii_20)) * X60Qii_21.fld_1)))))) + ((NF64)(((NF64)1.7763568394002505e-15) * X60Qii_22.fld_1)))));
            if  (X60QcanRaise_1) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_27 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_19);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_18);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_17);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_14));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_0_tesyxaktm1((&X60Qii_13));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_6);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_5);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_4);
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
              exc_0_sysvq0asl = X60QexitExc_27;
              return X60QcanRaise_1;}
            ;
            RefArray_0_ref3e1grm1 X60Qii_23 = answer_0_ref3e1grm1((&(*X60Qii_2)), (string_0_sysvq0asl){
              .bytes_0 = 461413380612ull, .more_0 = NIM_NIL}
            );
            NI64* X60Qii_24 = getQ_8_Ii9b88k_ans73xenm((&X60Qii_23.i_0), IL64(0));
            if  ((!(X60Qii_13.fld_1.rank_0 == (*X60Qii_24)))) {
              {
                failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
                  .bytes_0 = 0ull, .more_0 = NIM_NIL}
                );}}
            ;
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_25 = wanted_0_ans73xenm((&(*X60Qii_2)), (string_0_sysvq0asl){
              .bytes_0 = 7020115006258246654ull, .more_0 = (&strlit_0_I4634210609768824224_tesyxaktm1)}
            , backend_0);
            if  (X60Qii_25.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_28 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_25);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_23));
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_19);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_18);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_17);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_14));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_0_tesyxaktm1((&X60Qii_13));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_6);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_5);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_4);
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
              exc_0_sysvq0asl = X60QexitExc_28;
              return X60Qii_25.fld_0;}
            ;
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_26 = astype_0_bachjlq201(X60Qii_4.fld_1, IL64(10), NIM_TRUE);
            if  (X60Qii_26.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_29 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_26);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_25);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_23));
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_19);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_18);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_17);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_14));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_0_tesyxaktm1((&X60Qii_13));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_6);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_5);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_4);
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
              exc_0_sysvq0asl = X60QexitExc_29;
              return X60Qii_26.fld_0;}
            ;
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_27 = vectorNorm_0_lin4r0h4e(X60Qii_26.fld_1, 2.0, NIM_FALSE);
            if  (X60Qii_27.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_30 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_27);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_26);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_25);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_23));
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_19);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_18);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_17);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_14));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_0_tesyxaktm1((&X60Qii_13));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_6);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_5);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_4);
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
              exc_0_sysvq0asl = X60QexitExc_30;
              return X60Qii_27.fld_0;}
            ;
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qii_28 = toFloat_0_funtz6gny(X60Qii_27.fld_1);
            if  (X60Qii_28.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_31 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_27);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_26);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_25);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_23));
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_19);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_18);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_17);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_14));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_0_tesyxaktm1((&X60Qii_13));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_6);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_5);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_4);
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
              exc_0_sysvq0asl = X60QexitExc_31;
              return X60Qii_28.fld_0;}
            ;
            ErrorCode_0_sysvq0asl X60QcanRaise_2 = near_1_tesyxaktm1((&(*X60Qii_2)), (string_0_sysvq0asl){
              .bytes_0 = 7020115006258246654ull, .more_0 = (&strlit_0_I4634210609768824224_tesyxaktm1)}
            , X60Qii_13.fld_1.singular_0, X60Qii_25.fld_1, ((NF64)(((NF64)1.4210854715202004e-14) * X60Qii_28.fld_1)));
            if  (X60QcanRaise_2) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_32 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_27);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_26);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_25);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_23));
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_19);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_18);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_17);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_14));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_0_tesyxaktm1((&X60Qii_13));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_6);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_5);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_4);
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
              exc_0_sysvq0asl = X60QexitExc_32;
              return X60QcanRaise_2;}
            ;
            seq_0_Iotb7mc_alg6wab0a X60Qii_29 = shape_0_bachjlq201(X60Qii_4.fld_1);
            NI64* X60Qii_30 = getQ_8_Ii9b88k_ans73xenm((&X60Qii_29), IL64(1));
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qii_31 = largest_0_tesyxaktm1(X60Qii_4.fld_1);
            if  (X60Qii_31.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_33 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_29);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_27);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_26);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_25);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_23));
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_19);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_18);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_17);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_14));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_0_tesyxaktm1((&X60Qii_13));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_6);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_5);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_4);
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
              exc_0_sysvq0asl = X60QexitExc_33;
              return X60Qii_31.fld_0;}
            ;
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qii_32 = largest_0_tesyxaktm1(X60Qii_6.fld_1);
            if  (X60Qii_32.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_34 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_29);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_27);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_26);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_25);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_23));
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_19);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_18);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_17);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_14));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_0_tesyxaktm1((&X60Qii_13));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_6);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_5);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_4);
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
              exc_0_sysvq0asl = X60QexitExc_34;
              return X60Qii_32.fld_0;}
            ;
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qii_33 = largest_0_tesyxaktm1(X60Qii_5.fld_1);
            if  (X60Qii_33.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_35 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_29);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_27);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_26);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_25);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_23));
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_19);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_18);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_17);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_14));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_0_tesyxaktm1((&X60Qii_13));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_6);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_5);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_4);
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
              exc_0_sysvq0asl = X60QexitExc_35;
              return X60Qii_33.fld_0;}
            ;
            NF64 X60Qii_34 = ((NF64)(((NF64)(((NF64)(2.0 * X60Qii_16)) * ((NF64)(1.0 + ((NF64)(((NF64)(*X60Qii_30)) * ((NF64)(X60Qii_31.fld_1 + X60Qii_32.fld_1)))))))) + ((NF64)(((NF64)3.552713678800501e-15) * X60Qii_33.fld_1))));
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_35 = predict_0_linvt8yul((&X60Qii_13.fld_1), X60Qii_6.fld_1);
            if  (X60Qii_35.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_36 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_35);
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_29);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_27);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_26);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_25);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_23));
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_19);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_18);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_17);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_14));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_0_tesyxaktm1((&X60Qii_13));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_6);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_5);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_4);
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
              exc_0_sysvq0asl = X60QexitExc_36;
              return X60Qii_35.fld_0;}
            ;
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_36 = wanted_0_ans73xenm((&(*X60Qii_2)), (string_0_sysvq0asl){
              .bytes_0 = 8386662811013640446ull, .more_0 = (&strlit_0_I3321167643848816501_tes6ki73k1)}
            , backend_0);
            if  (X60Qii_36.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_37 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_36);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_35);
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_29);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_27);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_26);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_25);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_23));
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_19);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_18);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_17);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_14));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_0_tesyxaktm1((&X60Qii_13));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_6);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_5);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_4);
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
              exc_0_sysvq0asl = X60QexitExc_37;
              return X60Qii_36.fld_0;}
            ;
            ErrorCode_0_sysvq0asl X60QcanRaise_3 = near_1_tesyxaktm1((&(*X60Qii_2)), (string_0_sysvq0asl){
              .bytes_0 = 8386662811013640446ull, .more_0 = (&strlit_0_I3321167643848816501_tes6ki73k1)}
            , X60Qii_35.fld_1, X60Qii_36.fld_1, X60Qii_34);
            if  (X60QcanRaise_3) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_38 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_36);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_35);
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_29);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_27);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_26);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_25);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_23));
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_19);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_18);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_17);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_14));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_0_tesyxaktm1((&X60Qii_13));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_6);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_5);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_4);
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
              exc_0_sysvq0asl = X60QexitExc_38;
              return X60QcanRaise_3;}
            ;
            RefArray_0_ref3e1grm1 X60Qii_37 = answer_0_ref3e1grm1((&(*X60Qii_2)), (string_0_sysvq0asl){
              .bytes_0 = 111542169465605ull, .more_0 = NIM_NIL}
            );
            NF64* X60Qii_38 = getQ_8_Icpmxdm_ans73xenm((&X60Qii_37.f_0), IL64(0));
            NF64 X60Qii_39 = (*X60Qii_38);
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qii_40 = score_0_linvt8yul((&X60Qii_13.fld_1), X60Qii_4.fld_1, X60Qii_5.fld_1);
            if  (X60Qii_40.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_39 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_37));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_36);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_35);
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_29);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_27);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_26);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_25);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_23));
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_19);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_18);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_17);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_14));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_0_tesyxaktm1((&X60Qii_13));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_6);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_5);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_4);
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
              exc_0_sysvq0asl = X60QexitExc_39;
              return X60Qii_40.fld_0;}
            ;
            NF64 X60Qii_41 = abs_1_sysvq0asl(((NF64)(X60Qii_40.fld_1 - X60Qii_39)));
            if  ((!(X60Qii_41 <= 1e-12))) {
              {
                failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
                  .bytes_0 = 0ull, .more_0 = NIM_NIL}
                );}}
            ;
            eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_37));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_36);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_35);
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_29);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_27);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_26);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_25);
            eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_23));
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_19);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_18);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_17);
            eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_14));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_0_tesyxaktm1((&X60Qii_13));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_6);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_5);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_4);}
          X60Qii_0 = ((NI64)(X60Qii_0 + IL64(1)));}
        X60Qii_1 = len_6_Ijtdt35_con0ljxz8(X60Qx_36);
        if (!(X60Qii_0 < X60Qii_1)) break;}}
    ;
    X60Qii_3: ;}
  XC2QXB4Qlx_1: ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_40 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
  exc_0_sysvq0asl = X60QexitExc_40;
  return IL64(0);}
SvdSolver_0_pcahx4ucm solverNamed_0_tesyxaktm1(string_0_sysvq0asl s_0){
  SvdSolver_0_pcahx4ucm result_4;
  SvdSolver_0_pcahx4ucm X60Qx_66;
  NB8 X60Qx_67 = eqQ_21_sysvq0asl(s_0, (string_0_sysvq0asl){
    .bytes_0 = 465676101124ull, .more_0 = NIM_NIL}
  );
  if  (X60Qx_67) {
    {
      X60Qx_66 = IL64(1);}}
  else {
    {
      NB8 X60Qx_68 = eqQ_21_sysvq0asl(s_0, (string_0_sysvq0asl){
        .bytes_0 = 7019267257158034430ull, .more_0 = (&strlit_0_I16063658859029721652_tesyxaktm1)}
      );
      if  (X60Qx_68) {
        {
          X60Qx_66 = IL64(2);}}
      else {
        {
          X60Qx_66 = IL64(0);}}
      ;}}
  ;
  result_4 = X60Qx_66;
  return result_4;}
PCA_0_pcahx4ucm settingsOf_0_tesyxaktm1(RefCase_0_ref3e1grm1* c_2){
  PCA_0_pcahx4ucm result_5;
  NB8 X60Qx_69;
  NB8 X60Qx_70 = hasArg_0_ref3e1grm1((&(*c_2)), (string_0_sysvq0asl){
    .bytes_0 = 31073798097237766ull, .more_0 = NIM_NIL}
  );
  if  (X60Qx_70) {
    {
      RefArg_0_ref3e1grm1 X60Qx_71 = arg_0_ref3e1grm1((&(*c_2)), (string_0_sysvq0asl){
        .bytes_0 = 31073798097237766ull, .more_0 = NIM_NIL}
      );
      X60Qx_69 = X60Qx_71.boolValue_0;
      eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_71));}}
  else {
    {
      X60Qx_69 = NIM_FALSE;}}
  ;
  NB8 whiten_0 = X60Qx_69;
  SvdSolver_0_pcahx4ucm X60Qx_72;
  NB8 X60Qx_73 = hasArg_0_ref3e1grm1((&(*c_2)), (string_0_sysvq0asl){
    .bytes_0 = 8533317797918700542ull, .more_0 = (&strlit_0_I7990612802294136219_tesyxaktm1)}
  );
  if  (X60Qx_73) {
    {
      RefArg_0_ref3e1grm1 X60Qx_74 = arg_0_ref3e1grm1((&(*c_2)), (string_0_sysvq0asl){
        .bytes_0 = 8533317797918700542ull, .more_0 = (&strlit_0_I7990612802294136219_tesyxaktm1)}
      );
      SvdSolver_0_pcahx4ucm X60Qx_75 = solverNamed_0_tesyxaktm1(X60Qx_74.str_0);
      X60Qx_72 = X60Qx_75;
      eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_74));}}
  else {
    {
      X60Qx_72 = IL64(0);}}
  ;
  SvdSolver_0_pcahx4ucm solver_0 = X60Qx_72;
  result_5 = pca_1_pcahx4ucm(IL64(0), whiten_0, solver_0);
  NB8 X60Qx_76 = hasArg_0_ref3e1grm1((&(*c_2)), (string_0_sysvq0asl){
    .bytes_0 = 7957702681907392254ull, .more_0 = (&strlit_0_I11106408254101124013_tesyxaktm1)}
  );
  if  (X60Qx_76) {
    {
      RefArg_0_ref3e1grm1 X60Qx_77 = arg_0_ref3e1grm1((&(*c_2)), (string_0_sysvq0asl){
        .bytes_0 = 7957702681907392254ull, .more_0 = (&strlit_0_I11106408254101124013_tesyxaktm1)}
      );
      NB8 X60Qx_78 = eqQ_21_sysvq0asl(X60Qx_77.kind_0, (string_0_sysvq0asl){
        .bytes_0 = 127961830024709ull, .more_0 = NIM_NIL}
      );
      if  (X60Qx_78) {
        {
          RefArg_0_ref3e1grm1 X60Qx_79 = arg_0_ref3e1grm1((&(*c_2)), (string_0_sysvq0asl){
            .bytes_0 = 7957702681907392254ull, .more_0 = (&strlit_0_I11106408254101124013_tesyxaktm1)}
          );
          result_5 = pca_2_pcahx4ucm(X60Qx_79.floatValue_0, whiten_0, solver_0);
          eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_79));}}
      else {
        {
          RefArg_0_ref3e1grm1 X60Qx_80 = arg_0_ref3e1grm1((&(*c_2)), (string_0_sysvq0asl){
            .bytes_0 = 7957702681907392254ull, .more_0 = (&strlit_0_I11106408254101124013_tesyxaktm1)}
          );
          result_5 = pca_1_pcahx4ucm(X60Qx_80.intValue_0, whiten_0, solver_0);
          eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_80));}}
      ;
      eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_77));}}
  ;
  return result_5;}
ErrorCode_0_sysvq0asl testDirections_0_tesyxaktm1(Backend_0_dis5o5k5u1 backend_1){
  RefFile_0_ref3e1grm1 file_1 = parseReference_0_ref3e1grm1(pcaCases_0_pcaup8pj61);
  {
    NI64 X60Qx_83 = len_3_Ixq6taz_alg6wab0a(file_1.problems_0);
    if  ((!(X60Qx_83 == IL64(0)))) {
      {
        goto X60QL_82;}}
    ;
    {
      NI64 X60Qx_84 = len_3_Iiitoqm1_con0ljxz8(file_1.cases_0);
      if  (X60Qx_84 == IL64(11)) {
        {
          goto X60QL_81;}}
      ;}
    X60QL_82: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );}
  X60QL_81: ;
  openArray_0_Is78vjs1_con0ljxz8 X60Qx_85 = toOpenArray_1_I95j6tz_con0ljxz8((&file_1.cases_0));
  {
    NI64 X60Qii_42 = IL64(0);
    NI64 X60Qii_43 = len_6_Ijtdt35_con0ljxz8(X60Qx_85);
    if  (X60Qii_42 < X60Qii_43) {
      while  (NIM_TRUE) {
        {
          RefCase_0_ref3e1grm1* X60Qii_44 = getQ_11_Iq4ir5q1X60Qbody_0_tesyxaktm1(X60Qx_85, X60Qii_42);
          {
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_46 = given_0_ans73xenm((&(*X60Qii_44)), (string_0_sysvq0asl){
              .bytes_0 = 22529ull, .more_0 = NIM_NIL}
            , backend_1);
            if  (X60Qii_46.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_41 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_46);
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_1));
              exc_0_sysvq0asl = X60QexitExc_41;
              return X60Qii_46.fld_0;}
            ;
            PCA_0_pcahx4ucm X60Qii_47 = settingsOf_0_tesyxaktm1((&(*X60Qii_44)));
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_pcahx4ucm X60Qii_48 = fit_0_pcahx4ucm(X60Qii_47, X60Qii_46.fld_1);
            if  (X60Qii_48.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_42 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_0_tesyxaktm1((&X60Qii_48));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_46);
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_1));
              exc_0_sysvq0asl = X60QexitExc_42;
              return X60Qii_48.fld_0;}
            ;
            {
              RefArray_0_ref3e1grm1 X60Qii_49 = answer_0_ref3e1grm1((&(*X60Qii_44)), (string_0_sysvq0asl){
                .bytes_0 = 28161ull, .more_0 = NIM_NIL}
              );
              NI64* X60Qii_50 = getQ_8_Ii9b88k_ans73xenm((&X60Qii_49.i_0), IL64(0));
              if  ((!(X60Qii_48.fld_1.nComponents_0 == (*X60Qii_50)))) {
                {
                  goto X60Qii_53;}}
              ;
              {
                string_0_sysvq0asl X60Qii_51 = answerText_0_ref3e1grm1((&(*X60Qii_44)), (string_0_sysvq0asl){
                  .bytes_0 = 32199706644804358ull, .more_0 = NIM_NIL}
                );
                SvdSolver_0_pcahx4ucm X60Qii_52 = solverNamed_0_tesyxaktm1(X60Qii_51);
                if  (X60Qii_48.fld_1.svdSolver_0 == X60Qii_52) {
                  {
                    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_43 = exc_0_sysvq0asl;
                    exc_0_sysvq0asl = NIM_NIL;
                    nimStrDestroy(X60Qii_51);
                    eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_49));
                    exc_0_sysvq0asl = X60QexitExc_43;
                    goto X60Qii_54;}}
                ;
                nimStrDestroy(X60Qii_51);}
              X60Qii_53: ;
              failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
                .bytes_0 = 0ull, .more_0 = NIM_NIL}
              );
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_49));}
            X60Qii_54: ;
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_55 = wanted_0_ans73xenm((&(*X60Qii_44)), (string_0_sysvq0asl){
              .bytes_0 = 114776045089285ull, .more_0 = NIM_NIL}
            , backend_1);
            if  (X60Qii_55.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_44 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_55);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_0_tesyxaktm1((&X60Qii_48));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_46);
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_1));
              exc_0_sysvq0asl = X60QexitExc_44;
              return X60Qii_55.fld_0;}
            ;
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_1 = X60Qii_55.fld_1;
            eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1((&X60Qii_55.fld_1));
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_56 = starQ_1_opeox9hqg(X60Qtmp_1, ((NF64)1.7763568394002505e-15));
            if  (X60Qii_56.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_45 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_56);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_55);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_0_tesyxaktm1((&X60Qii_48));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_46);
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_1));
              exc_0_sysvq0asl = X60QexitExc_45;
              return X60Qii_56.fld_0;}
            ;
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_57 = vectorNorm_0_lin4r0h4e(X60Qii_46.fld_1, 2.0, NIM_FALSE);
            if  (X60Qii_57.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_46 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_57);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_56);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_55);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_0_tesyxaktm1((&X60Qii_48));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_46);
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_1));
              exc_0_sysvq0asl = X60QexitExc_46;
              return X60Qii_57.fld_0;}
            ;
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qii_58 = toFloat_0_funtz6gny(X60Qii_57.fld_1);
            if  (X60Qii_58.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_47 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_57);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_56);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_55);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_0_tesyxaktm1((&X60Qii_48));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_46);
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_1));
              exc_0_sysvq0asl = X60QexitExc_47;
              return X60Qii_58.fld_0;}
            ;
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_59 = wanted_0_ans73xenm((&(*X60Qii_44)), (string_0_sysvq0asl){
              .bytes_0 = 8017379731835479550ull, .more_0 = (&strlit_0_I3692641766716307760_tesyxaktm1)}
            , backend_1);
            if  (X60Qii_59.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_48 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_59);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_57);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_56);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_55);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_0_tesyxaktm1((&X60Qii_48));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_46);
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_1));
              exc_0_sysvq0asl = X60QexitExc_48;
              return X60Qii_59.fld_0;}
            ;
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_60 = expandDims_0_funtz6gny(X60Qii_56.fld_1, IL64(1));
            if  (X60Qii_60.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_49 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_60);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_59);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_57);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_56);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_55);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_0_tesyxaktm1((&X60Qii_48));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_46);
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_1));
              exc_0_sysvq0asl = X60QexitExc_49;
              return X60Qii_60.fld_0;}
            ;
            ErrorCode_0_sysvq0asl X60QcanRaise_0 = near_0_tesyxaktm1((&(*X60Qii_44)), (string_0_sysvq0asl){
              .bytes_0 = 7308901773931930622ull, .more_0 = (&strlit_0_I4787172155217353737_tesyxaktm1)}
            , X60Qii_48.fld_1.components_0, X60Qii_59.fld_1, X60Qii_60.fld_1);
            if  (X60QcanRaise_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_50 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_60);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_59);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_57);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_56);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_55);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_0_tesyxaktm1((&X60Qii_48));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_46);
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_1));
              exc_0_sysvq0asl = X60QexitExc_50;
              return X60QcanRaise_0;}
            ;
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_61 = wanted_0_ans73xenm((&(*X60Qii_44)), (string_0_sysvq0asl){
              .bytes_0 = 7589537767235282430ull, .more_0 = (&strlit_0_I11311946109196657495_tesyxaktm1)}
            , backend_1);
            if  (X60Qii_61.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_51 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_61);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_60);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_59);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_57);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_56);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_55);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_0_tesyxaktm1((&X60Qii_48));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_46);
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_1));
              exc_0_sysvq0asl = X60QexitExc_51;
              return X60Qii_61.fld_0;}
            ;
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qii_62;
            eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1((&X60Qii_62));
            if  (X60Qii_48.fld_1.svdSolver_0 == IL64(1)) {
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_3 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_61.fld_1);
                X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_63 = starQ_1_opeox9hqg(X60Qxc_3, 0.0);
                if  (X60Qii_63.fld_0) {
                  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_52 = exc_0_sysvq0asl;
                  exc_0_sysvq0asl = NIM_NIL;
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_63);
                  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_62);
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_61);
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_60);
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_59);
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_57);
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_56);
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_55);
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_0_tesyxaktm1((&X60Qii_48));
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_46);
                  eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_1));
                  exc_0_sysvq0asl = X60QexitExc_52;
                  return X60Qii_63.fld_0;}
                ;
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_2 = X60Qii_63.fld_1;
                eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1((&X60Qii_63.fld_1));
                X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_64 = plusQ_1_opeox9hqg(X60Qtmp_2, ((NF64)(((NF64)7.105427357601002e-15) * X60Qii_58.fld_1)));
                if  (X60Qii_64.fld_0) {
                  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_53 = exc_0_sysvq0asl;
                  exc_0_sysvq0asl = NIM_NIL;
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_64);
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_63);
                  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_62);
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_61);
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_60);
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_59);
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_57);
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_56);
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_55);
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_0_tesyxaktm1((&X60Qii_48));
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_46);
                  eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_1));
                  exc_0_sysvq0asl = X60QexitExc_53;
                  return X60Qii_64.fld_0;}
                ;
                X60Qii_62 = X60Qii_64.fld_1;
                eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1((&X60Qii_64.fld_1));
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_64);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_63);}}
            else {
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_4 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_61.fld_1);
                X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_65 = slashQ_3_opeox9hqg(((NF64)(((NF64)(((NF64)7.105427357601002e-15) * X60Qii_58.fld_1)) * X60Qii_58.fld_1)), X60Qxc_4);
                if  (X60Qii_65.fld_0) {
                  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_54 = exc_0_sysvq0asl;
                  exc_0_sysvq0asl = NIM_NIL;
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_65);
                  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_62);
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_61);
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_60);
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_59);
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_57);
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_56);
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_55);
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_0_tesyxaktm1((&X60Qii_48));
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_46);
                  eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_1));
                  exc_0_sysvq0asl = X60QexitExc_54;
                  return X60Qii_65.fld_0;}
                ;
                X60Qii_62 = X60Qii_65.fld_1;
                eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1((&X60Qii_65.fld_1));
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_65);}}
            ;
            ErrorCode_0_sysvq0asl X60QcanRaise_1 = near_0_tesyxaktm1((&(*X60Qii_44)), (string_0_sysvq0asl){
              .bytes_0 = 7020115006258246654ull, .more_0 = (&strlit_0_I7084693840635047782_tesyxaktm1)}
            , X60Qii_48.fld_1.singularValues_0, X60Qii_61.fld_1, X60Qii_62);
            if  (X60QcanRaise_1) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_55 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_62);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_61);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_60);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_59);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_57);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_56);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_55);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_0_tesyxaktm1((&X60Qii_48));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_46);
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_1));
              exc_0_sysvq0asl = X60QexitExc_55;
              return X60QcanRaise_1;}
            ;
            NF64 X60Qii_66 = ((NF64)(((NF64)(((NF64)1.4210854715202004e-14) * X60Qii_58.fld_1)) * X60Qii_58.fld_1));
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_67 = wanted_0_ans73xenm((&(*X60Qii_44)), (string_0_sysvq0asl){
              .bytes_0 = 7955997335097992702ull, .more_0 = (&strlit_0_I13525506450448731334_tesj9bdp71)}
            , backend_1);
            if  (X60Qii_67.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_56 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_67);
              eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_62);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_61);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_60);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_59);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_57);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_56);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_55);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_0_tesyxaktm1((&X60Qii_48));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_46);
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_1));
              exc_0_sysvq0asl = X60QexitExc_56;
              return X60Qii_67.fld_0;}
            ;
            ErrorCode_0_sysvq0asl X60QcanRaise_2 = near_1_tesyxaktm1((&(*X60Qii_44)), (string_0_sysvq0asl){
              .bytes_0 = 7955997335097992702ull, .more_0 = (&strlit_0_I13525506450448731334_tesj9bdp71)}
            , X60Qii_48.fld_1.explainedVariance_0, X60Qii_67.fld_1, X60Qii_66);
            if  (X60QcanRaise_2) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_57 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_67);
              eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_62);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_61);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_60);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_59);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_57);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_56);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_55);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_0_tesyxaktm1((&X60Qii_48));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_46);
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_1));
              exc_0_sysvq0asl = X60QexitExc_57;
              return X60QcanRaise_2;}
            ;
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_68 = wanted_0_ans73xenm((&(*X60Qii_44)), (string_0_sysvq0asl){
              .bytes_0 = 7955997335097992702ull, .more_0 = (&strlit_0_I5821085457348317661_tesyxaktm1)}
            , backend_1);
            if  (X60Qii_68.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_58 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_68);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_67);
              eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_62);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_61);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_60);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_59);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_57);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_56);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_55);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_0_tesyxaktm1((&X60Qii_48));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_46);
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_1));
              exc_0_sysvq0asl = X60QexitExc_58;
              return X60Qii_68.fld_0;}
            ;
            ErrorCode_0_sysvq0asl X60QcanRaise_3 = near_1_tesyxaktm1((&(*X60Qii_44)), (string_0_sysvq0asl){
              .bytes_0 = 7955997335097992702ull, .more_0 = (&strlit_0_I5821085457348317661_tesyxaktm1)}
            , X60Qii_48.fld_1.explainedVarianceRatio_0, X60Qii_68.fld_1, 1e-13);
            if  (X60QcanRaise_3) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_59 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_68);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_67);
              eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_62);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_61);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_60);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_59);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_57);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_56);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_55);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_0_tesyxaktm1((&X60Qii_48));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_46);
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_1));
              exc_0_sysvq0asl = X60QexitExc_59;
              return X60QcanRaise_3;}
            ;
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_69 = wanted_0_ans73xenm((&(*X60Qii_44)), (string_0_sysvq0asl){
              .bytes_0 = 474080439556ull, .more_0 = NIM_NIL}
            , backend_1);
            if  (X60Qii_69.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_60 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_69);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_68);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_67);
              eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_62);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_61);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_60);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_59);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_57);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_56);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_55);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_0_tesyxaktm1((&X60Qii_48));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_46);
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_1));
              exc_0_sysvq0asl = X60QexitExc_60;
              return X60Qii_69.fld_0;}
            ;
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qii_70 = largest_0_tesyxaktm1(X60Qii_46.fld_1);
            if  (X60Qii_70.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_61 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_69);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_68);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_67);
              eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_62);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_61);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_60);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_59);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_57);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_56);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_55);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_0_tesyxaktm1((&X60Qii_48));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_46);
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_1));
              exc_0_sysvq0asl = X60QexitExc_61;
              return X60Qii_70.fld_0;}
            ;
            ErrorCode_0_sysvq0asl X60QcanRaise_4 = near_1_tesyxaktm1((&(*X60Qii_44)), (string_0_sysvq0asl){
              .bytes_0 = 474080439556ull, .more_0 = NIM_NIL}
            , X60Qii_48.fld_1.mean_0, X60Qii_69.fld_1, ((NF64)(((NF64)8.881784197001252e-16) * X60Qii_70.fld_1)));
            if  (X60QcanRaise_4) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_62 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_69);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_68);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_67);
              eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_62);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_61);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_60);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_59);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_57);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_56);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_55);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_0_tesyxaktm1((&X60Qii_48));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_46);
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_1));
              exc_0_sysvq0asl = X60QexitExc_62;
              return X60QcanRaise_4;}
            ;
            RefArray_0_ref3e1grm1 X60Qii_71 = answer_0_ref3e1grm1((&(*X60Qii_44)), (string_0_sysvq0asl){
              .bytes_0 = 7013905016040681214ull, .more_0 = (&strlit_0_I6318496915469299970_tesyxaktm1)}
            );
            NF64* X60Qii_72 = getQ_8_Icpmxdm_ans73xenm((&X60Qii_71.f_0), IL64(0));
            NF64 X60Qii_73 = abs_1_sysvq0asl(((NF64)(X60Qii_48.fld_1.noiseVariance_0 - (*X60Qii_72))));
            if  ((!(X60Qii_73 <= X60Qii_66))) {
              {
                failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
                  .bytes_0 = 0ull, .more_0 = NIM_NIL}
                );}}
            ;
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_74 = given_0_ans73xenm((&(*X60Qii_44)), (string_0_sysvq0asl){
              .bytes_0 = 2003136003ull, .more_0 = NIM_NIL}
            , backend_1);
            if  (X60Qii_74.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_63 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_74);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_71));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_69);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_68);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_67);
              eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_62);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_61);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_60);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_59);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_57);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_56);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_55);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_0_tesyxaktm1((&X60Qii_48));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_46);
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_1));
              exc_0_sysvq0asl = X60QexitExc_63;
              return X60Qii_74.fld_0;}
            ;
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_75 = transform_0_pcahx4ucm((&X60Qii_48.fld_1), X60Qii_74.fld_1);
            if  (X60Qii_75.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_64 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_75);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_74);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_71));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_69);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_68);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_67);
              eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_62);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_61);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_60);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_59);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_57);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_56);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_55);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_0_tesyxaktm1((&X60Qii_48));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_46);
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_1));
              exc_0_sysvq0asl = X60QexitExc_64;
              return X60Qii_75.fld_0;}
            ;
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_76 = wanted_0_ans73xenm((&(*X60Qii_44)), (string_0_sysvq0asl){
              .bytes_0 = 8027230303752975614ull, .more_0 = (&strlit_0_I14182860111513457818_tesyxaktm1)}
            , backend_1);
            if  (X60Qii_76.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_65 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_76);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_75);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_74);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_71));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_69);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_68);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_67);
              eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_62);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_61);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_60);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_59);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_57);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_56);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_55);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_0_tesyxaktm1((&X60Qii_48));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_46);
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_1));
              exc_0_sysvq0asl = X60QexitExc_65;
              return X60Qii_76.fld_0;}
            ;
            ErrorCode_0_sysvq0asl X60QcanRaise_5 = near_1_tesyxaktm1((&(*X60Qii_44)), (string_0_sysvq0asl){
              .bytes_0 = 8027230303752975614ull, .more_0 = (&strlit_0_I14182860111513457818_tesyxaktm1)}
            , X60Qii_75.fld_1, X60Qii_76.fld_1, ((NF64)(1e-12 * X60Qii_58.fld_1)));
            if  (X60QcanRaise_5) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_66 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_76);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_75);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_74);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_71));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_69);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_68);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_67);
              eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_62);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_61);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_60);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_59);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_57);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_56);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_55);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_0_tesyxaktm1((&X60Qii_48));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_46);
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_1));
              exc_0_sysvq0asl = X60QexitExc_66;
              return X60QcanRaise_5;}
            ;
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_77 = inverseTransform_0_pcahx4ucm((&X60Qii_48.fld_1), X60Qii_75.fld_1);
            if  (X60Qii_77.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_67 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_77);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_76);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_75);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_74);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_71));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_69);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_68);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_67);
              eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_62);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_61);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_60);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_59);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_57);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_56);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_55);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_0_tesyxaktm1((&X60Qii_48));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_46);
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_1));
              exc_0_sysvq0asl = X60QexitExc_67;
              return X60Qii_77.fld_0;}
            ;
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_78 = wanted_0_ans73xenm((&(*X60Qii_44)), (string_0_sysvq0asl){
              .bytes_0 = 461228827140ull, .more_0 = NIM_NIL}
            , backend_1);
            if  (X60Qii_78.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_68 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_78);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_77);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_76);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_75);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_74);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_71));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_69);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_68);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_67);
              eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_62);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_61);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_60);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_59);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_57);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_56);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_55);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_0_tesyxaktm1((&X60Qii_48));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_46);
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_1));
              exc_0_sysvq0asl = X60QexitExc_68;
              return X60Qii_78.fld_0;}
            ;
            ErrorCode_0_sysvq0asl X60QcanRaise_6 = near_1_tesyxaktm1((&(*X60Qii_44)), (string_0_sysvq0asl){
              .bytes_0 = 461228827140ull, .more_0 = NIM_NIL}
            , X60Qii_77.fld_1, X60Qii_78.fld_1, ((NF64)(1e-12 * X60Qii_58.fld_1)));
            if  (X60QcanRaise_6) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_69 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_78);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_77);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_76);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_75);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_74);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_71));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_69);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_68);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_67);
              eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_62);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_61);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_60);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_59);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_57);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_56);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_55);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_0_tesyxaktm1((&X60Qii_48));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_46);
              eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_1));
              exc_0_sysvq0asl = X60QexitExc_69;
              return X60QcanRaise_6;}
            ;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_78);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_77);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_76);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_75);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_74);
            eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_71));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_69);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_68);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_67);
            eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_62);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_61);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_60);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_59);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_57);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_56);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_55);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_0_tesyxaktm1((&X60Qii_48));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_46);}
          X60Qii_42 = ((NI64)(X60Qii_42 + IL64(1)));}
        X60Qii_43 = len_6_Ijtdt35_con0ljxz8(X60Qx_85);
        if (!(X60Qii_42 < X60Qii_43)) break;}}
    ;
    X60Qii_45: ;}
  XC2QXB4Qlx_1: ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_70 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_1));
  exc_0_sysvq0asl = X60QexitExc_70;
  return IL64(0);}
ErrorCode_0_sysvq0asl testManners_0_tesyxaktm1(Backend_0_dis5o5k5u1 backend_2){
  X60Qt_0_IAarrayAR0AfS64ZS2ZS4_tesyxaktm1 X60QconstRefTemp_0 = (X60Qt_0_IAarrayAR0AfS64ZS2ZS4_tesyxaktm1){
    .a = {
      (X60Qt_0_IAarrayAfS64ZS2_ask5c81m5){
        .a = {
          0.0, 1.0}}
      , (X60Qt_0_IAarrayAfS64ZS2_ask5c81m5){
        .a = {
          1.0, 3.0}}
      , (X60Qt_0_IAarrayAfS64ZS2_ask5c81m5){
        .a = {
          2.0, 5.5}}
      , (X60Qt_0_IAarrayAfS64ZS2_ask5c81m5){
        .a = {
          3.0, 7.0}}}}
  ;
  openArray_0_If5caa5_tes5qf0171 X60Qx_112 = toOpenArray_0_I46fd3u1_tesyxaktm1((&X60QconstRefTemp_0));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X_2 = asarray_0_I72g21y_tes5qf0171(X60Qx_112, backend_2);
  if  (X_2.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_71 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X_2);
    exc_0_sysvq0asl = X60QexitExc_71;
    return X_2.fld_0;}
  ;
  X60Qt_0_IAarrayAfS64ZS4_deci2zzl5 X60QconstRefTemp_1 = (X60Qt_0_IAarrayAfS64ZS4_deci2zzl5){
    .a = {
      1.0, 2.0, 3.0, 4.5}}
  ;
  openArray_0_I8jqt5c1_ask5c81m5 X60Qx_113 = toOpenArray_0_I93cc16_tesv63m331((&X60QconstRefTemp_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm y_2 = asarray_0_I3vc22c1_ask8eew22(X60Qx_113, backend_2);
  if  (y_2.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_72 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(y_2);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X_2);
    exc_0_sysvq0asl = X60QexitExc_72;
    return y_2.fld_0;}
  ;
  LinearRegression_0_linvt8yul line_0 = linearRegression_0_linvt8yul(NIM_TRUE, 0.000001);
  NB8 failed_0 = NIM_FALSE;
  ErrorCode_0_sysvq0asl X60Qcode_8;
  {
    {
      HSlice_0_I6e0t4q1_ans73xenm X60Qx_114 = ___1_If4noih_ans73xenm(IL64(0), IL64(2));
      Index_0_braz3ue8c X60Qx_115 = toIndex_2_braz3ue8c(X60Qx_114);
      X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm X60QconstRefTemp_2 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm){
        .a = {
          X60Qx_115}}
      ;
      openArray_0_Iud7g38_ans73xenm X60Qx_116 = toOpenArray_0_Injszpv1_ans73xenm((&X60QconstRefTemp_2));
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_117 = index_0_braz3ue8c(y_2.fld_1, X60Qx_116);
      if  (X60Qx_117.fld_0) {
        X60Qcode_8 = X60Qx_117.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_73 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_117);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_115));
        exc_0_sysvq0asl = X60QexitExc_73;
        goto X60Qexlab_0;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_linvt8yul X60Qx_118 = fit_0_linvt8yul(line_0, X_2.fld_1, X60Qx_117.fld_1);
      if  (X60Qx_118.fld_0) {
        X60Qcode_8 = X60Qx_118.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_74 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_0_tesyxaktm1((&X60Qx_118));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_117);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_115));
        exc_0_sysvq0asl = X60QexitExc_74;
        goto X60Qexlab_0;}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_0_tesyxaktm1((&X60Qx_118));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_117);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_115));}}
  goto X60Qexend_1;
  X60Qexlab_0: ;
  {
    {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_8 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesyxaktm1(exc_0_sysvq0asl);
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesyxaktm1(exc_0_sysvq0asl);
      exc_0_sysvq0asl = NIM_NIL;
      if  ((!(X60Qerr_8 != NIM_NIL))) {
        goto XC2QXB4Qcl_3;}
      ;
      XC2QXB4Qcz_4: ;
      NB8 X60Qxc_5;
      Rtti_0_sysvq0asl* X60QvtableTemp_0;
      if  (((void*)X60Qerr_8) == NIM_NIL) {
        X60Qxc_5 = NIM_TRUE;}
      else {
        X60QvtableTemp_0 = (*X60Qerr_8).d_00.Q.vt_00;
        NB8 X60Qxc_6;
        if  (IL64(2) < (*X60QvtableTemp_0).dl_0) {
          X60Qxc_6 = ((*X60QvtableTemp_0).dy_0[IL64(2)] == 3844623395ull);}
        else {
          X60Qxc_6 = NIM_FALSE;}
        ;
        X60Qxc_5 = X60Qxc_6;}
      ;
      if  ((!X60Qxc_5)) {
        goto XC2QXB4Qcl_3;}
      ;
      XC2QXB4Qct_1: ;
      {
        failed_0 = NIM_TRUE;}
      goto XC2QXB4Qce_2;
      XC2QXB4Qcl_3: ;
      {
        eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesyxaktm1(exc_0_sysvq0asl);
        exc_0_sysvq0asl = X60Qerr_8;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_75 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(y_2);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X_2);
        exc_0_sysvq0asl = X60QexitExc_75;
        return X60Qcode_8;}
      XC2QXB4Qce_2: ;
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesyxaktm1(X60Qerr_8);}}
  X60Qexend_1: ;
  if  ((!failed_0)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  NB8 failed_1 = NIM_FALSE;
  ErrorCode_0_sysvq0asl X60Qcode_9;
  {
    {
      Index_0_braz3ue8c X60Qx_119 = specialIndex_0_braz3ue8c(IL64(2));
      Index_0_braz3ue8c X60Qx_120 = toIndex_0_braz3ue8c(IL64(0));
      X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm X60QconstRefTemp_3 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm){
        .a = {
          X60Qx_119, X60Qx_120}}
      ;
      openArray_0_Iud7g38_ans73xenm X60Qx_121 = toOpenArray_0_Ipcspu61_ans73xenm((&X60QconstRefTemp_3));
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_122 = index_0_braz3ue8c(X_2.fld_1, X60Qx_121);
      if  (X60Qx_122.fld_0) {
        X60Qcode_9 = X60Qx_122.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_76 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_122);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_120));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_119));
        exc_0_sysvq0asl = X60QexitExc_76;
        goto X60Qexlab_2;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_linvt8yul X60Qx_123 = fit_0_linvt8yul(line_0, X60Qx_122.fld_1, y_2.fld_1);
      if  (X60Qx_123.fld_0) {
        X60Qcode_9 = X60Qx_123.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_77 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_0_tesyxaktm1((&X60Qx_123));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_122);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_120));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_119));
        exc_0_sysvq0asl = X60QexitExc_77;
        goto X60Qexlab_2;}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_0_tesyxaktm1((&X60Qx_123));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_122);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_120));
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_119));}}
  goto X60Qexend_3;
  X60Qexlab_2: ;
  {
    {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_9 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesyxaktm1(exc_0_sysvq0asl);
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesyxaktm1(exc_0_sysvq0asl);
      exc_0_sysvq0asl = NIM_NIL;
      if  ((!(X60Qerr_9 != NIM_NIL))) {
        goto XC2QXB4Qcl_7;}
      ;
      XC2QXB4Qcz_8: ;
      NB8 X60Qxc_7;
      Rtti_0_sysvq0asl* X60QvtableTemp_1;
      if  (((void*)X60Qerr_9) == NIM_NIL) {
        X60Qxc_7 = NIM_TRUE;}
      else {
        X60QvtableTemp_1 = (*X60Qerr_9).d_00.Q.vt_00;
        NB8 X60Qxc_8;
        if  (IL64(2) < (*X60QvtableTemp_1).dl_0) {
          X60Qxc_8 = ((*X60QvtableTemp_1).dy_0[IL64(2)] == 3844623395ull);}
        else {
          X60Qxc_8 = NIM_FALSE;}
        ;
        X60Qxc_7 = X60Qxc_8;}
      ;
      if  ((!X60Qxc_7)) {
        goto XC2QXB4Qcl_7;}
      ;
      XC2QXB4Qct_5: ;
      {
        failed_1 = NIM_TRUE;}
      goto XC2QXB4Qce_6;
      XC2QXB4Qcl_7: ;
      {
        eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesyxaktm1(exc_0_sysvq0asl);
        exc_0_sysvq0asl = X60Qerr_9;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_78 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(y_2);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X_2);
        exc_0_sysvq0asl = X60QexitExc_78;
        return X60Qcode_9;}
      XC2QXB4Qce_6: ;
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesyxaktm1(X60Qerr_9);}}
  X60Qexend_3: ;
  if  ((!failed_1)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  NB8 failed_2 = NIM_FALSE;
  ErrorCode_0_sysvq0asl X60Qcode_10;
  {
    {
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_9 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X_2.fld_1);
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_124 = slashQ_1_opeox9hqg(X60Qxc_9, 0.0);
      if  (X60Qx_124.fld_0) {
        X60Qcode_10 = X60Qx_124.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_79 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_124);
        exc_0_sysvq0asl = X60QexitExc_79;
        goto X60Qexlab_4;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_linvt8yul X60Qx_125 = fit_0_linvt8yul(line_0, X60Qx_124.fld_1, y_2.fld_1);
      if  (X60Qx_125.fld_0) {
        X60Qcode_10 = X60Qx_125.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_80 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_0_tesyxaktm1((&X60Qx_125));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_124);
        exc_0_sysvq0asl = X60QexitExc_80;
        goto X60Qexlab_4;}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_0_tesyxaktm1((&X60Qx_125));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_124);}}
  goto X60Qexend_5;
  X60Qexlab_4: ;
  {
    {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_10 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesyxaktm1(exc_0_sysvq0asl);
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesyxaktm1(exc_0_sysvq0asl);
      exc_0_sysvq0asl = NIM_NIL;
      if  ((!(X60Qerr_10 != NIM_NIL))) {
        goto XC2QXB4Qcl_11;}
      ;
      XC2QXB4Qcz_12: ;
      NB8 X60Qxc_10;
      Rtti_0_sysvq0asl* X60QvtableTemp_2;
      if  (((void*)X60Qerr_10) == NIM_NIL) {
        X60Qxc_10 = NIM_TRUE;}
      else {
        X60QvtableTemp_2 = (*X60Qerr_10).d_00.Q.vt_00;
        NB8 X60Qxc_11;
        if  (IL64(2) < (*X60QvtableTemp_2).dl_0) {
          X60Qxc_11 = ((*X60QvtableTemp_2).dy_0[IL64(2)] == 3844623395ull);}
        else {
          X60Qxc_11 = NIM_FALSE;}
        ;
        X60Qxc_10 = X60Qxc_11;}
      ;
      if  ((!X60Qxc_10)) {
        goto XC2QXB4Qcl_11;}
      ;
      XC2QXB4Qct_9: ;
      {
        failed_2 = NIM_TRUE;}
      goto XC2QXB4Qce_10;
      XC2QXB4Qcl_11: ;
      {
        eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesyxaktm1(exc_0_sysvq0asl);
        exc_0_sysvq0asl = X60Qerr_10;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_81 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(y_2);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X_2);
        exc_0_sysvq0asl = X60QexitExc_81;
        return X60Qcode_10;}
      XC2QXB4Qce_10: ;
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesyxaktm1(X60Qerr_10);}}
  X60Qexend_5: ;
  if  ((!failed_2)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  NB8 failed_3 = NIM_FALSE;
  ErrorCode_0_sysvq0asl X60Qcode_11;
  {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_linvt8yul X60Qx_126 = fit_0_linvt8yul(line_0, X_2.fld_1, y_2.fld_1);
      if  (X60Qx_126.fld_0) {
        X60Qcode_11 = X60Qx_126.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_82 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_0_tesyxaktm1((&X60Qx_126));
        exc_0_sysvq0asl = X60QexitExc_82;
        goto X60Qexlab_6;}
      ;
      Index_0_braz3ue8c X60Qx_127 = specialIndex_0_braz3ue8c(IL64(2));
      HSlice_0_I6e0t4q1_ans73xenm X60Qx_128 = ___1_If4noih_ans73xenm(IL64(0), IL64(0));
      Index_0_braz3ue8c X60Qx_129 = toIndex_2_braz3ue8c(X60Qx_128);
      X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm X60QconstRefTemp_4 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm){
        .a = {
          X60Qx_127, X60Qx_129}}
      ;
      openArray_0_Iud7g38_ans73xenm X60Qx_130 = toOpenArray_0_Ipcspu61_ans73xenm((&X60QconstRefTemp_4));
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_131 = index_0_braz3ue8c(X_2.fld_1, X60Qx_130);
      if  (X60Qx_131.fld_0) {
        X60Qcode_11 = X60Qx_131.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_83 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_131);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_129));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_127));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_0_tesyxaktm1((&X60Qx_126));
        exc_0_sysvq0asl = X60QexitExc_83;
        goto X60Qexlab_6;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_132 = predict_0_linvt8yul((&X60Qx_126.fld_1), X60Qx_131.fld_1);
      if  (X60Qx_132.fld_0) {
        X60Qcode_11 = X60Qx_132.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_84 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_132);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_131);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_129));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_127));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_0_tesyxaktm1((&X60Qx_126));
        exc_0_sysvq0asl = X60QexitExc_84;
        goto X60Qexlab_6;}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_132);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_131);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_129));
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_127));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_0_tesyxaktm1((&X60Qx_126));}}
  goto X60Qexend_7;
  X60Qexlab_6: ;
  {
    {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_11 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesyxaktm1(exc_0_sysvq0asl);
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesyxaktm1(exc_0_sysvq0asl);
      exc_0_sysvq0asl = NIM_NIL;
      if  ((!(X60Qerr_11 != NIM_NIL))) {
        goto XC2QXB4Qcl_15;}
      ;
      XC2QXB4Qcz_16: ;
      NB8 X60Qxc_12;
      Rtti_0_sysvq0asl* X60QvtableTemp_3;
      if  (((void*)X60Qerr_11) == NIM_NIL) {
        X60Qxc_12 = NIM_TRUE;}
      else {
        X60QvtableTemp_3 = (*X60Qerr_11).d_00.Q.vt_00;
        NB8 X60Qxc_13;
        if  (IL64(2) < (*X60QvtableTemp_3).dl_0) {
          X60Qxc_13 = ((*X60QvtableTemp_3).dy_0[IL64(2)] == 3844623395ull);}
        else {
          X60Qxc_13 = NIM_FALSE;}
        ;
        X60Qxc_12 = X60Qxc_13;}
      ;
      if  ((!X60Qxc_12)) {
        goto XC2QXB4Qcl_15;}
      ;
      XC2QXB4Qct_13: ;
      {
        failed_3 = NIM_TRUE;}
      goto XC2QXB4Qce_14;
      XC2QXB4Qcl_15: ;
      {
        eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesyxaktm1(exc_0_sysvq0asl);
        exc_0_sysvq0asl = X60Qerr_11;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_85 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(y_2);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X_2);
        exc_0_sysvq0asl = X60QexitExc_85;
        return X60Qcode_11;}
      XC2QXB4Qce_14: ;
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesyxaktm1(X60Qerr_11);}}
  X60Qexend_7: ;
  if  ((!failed_3)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  NB8 failed_4 = NIM_FALSE;
  ErrorCode_0_sysvq0asl X60Qcode_12;
  {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_linvt8yul X60Qx_133 = fit_0_linvt8yul(line_0, X_2.fld_1, y_2.fld_1);
      if  (X60Qx_133.fld_0) {
        X60Qcode_12 = X60Qx_133.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_86 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_0_tesyxaktm1((&X60Qx_133));
        exc_0_sysvq0asl = X60QexitExc_86;
        goto X60Qexlab_8;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_134 = expandDims_0_funtz6gny(y_2.fld_1, IL64(1));
      if  (X60Qx_134.fld_0) {
        X60Qcode_12 = X60Qx_134.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_87 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_134);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_0_tesyxaktm1((&X60Qx_133));
        exc_0_sysvq0asl = X60QexitExc_87;
        goto X60Qexlab_8;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qx_135 = score_0_linvt8yul((&X60Qx_133.fld_1), X_2.fld_1, X60Qx_134.fld_1);
      if  (X60Qx_135.fld_0) {
        X60Qcode_12 = X60Qx_135.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_88 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_134);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_0_tesyxaktm1((&X60Qx_133));
        exc_0_sysvq0asl = X60QexitExc_88;
        goto X60Qexlab_8;}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_134);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_0_tesyxaktm1((&X60Qx_133));}}
  goto X60Qexend_9;
  X60Qexlab_8: ;
  {
    {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_12 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesyxaktm1(exc_0_sysvq0asl);
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesyxaktm1(exc_0_sysvq0asl);
      exc_0_sysvq0asl = NIM_NIL;
      if  ((!(X60Qerr_12 != NIM_NIL))) {
        goto XC2QXB4Qcl_19;}
      ;
      XC2QXB4Qcz_20: ;
      NB8 X60Qxc_14;
      Rtti_0_sysvq0asl* X60QvtableTemp_4;
      if  (((void*)X60Qerr_12) == NIM_NIL) {
        X60Qxc_14 = NIM_TRUE;}
      else {
        X60QvtableTemp_4 = (*X60Qerr_12).d_00.Q.vt_00;
        NB8 X60Qxc_15;
        if  (IL64(2) < (*X60QvtableTemp_4).dl_0) {
          X60Qxc_15 = ((*X60QvtableTemp_4).dy_0[IL64(2)] == 3844623395ull);}
        else {
          X60Qxc_15 = NIM_FALSE;}
        ;
        X60Qxc_14 = X60Qxc_15;}
      ;
      if  ((!X60Qxc_14)) {
        goto XC2QXB4Qcl_19;}
      ;
      XC2QXB4Qct_17: ;
      {
        failed_4 = NIM_TRUE;}
      goto XC2QXB4Qce_18;
      XC2QXB4Qcl_19: ;
      {
        eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesyxaktm1(exc_0_sysvq0asl);
        exc_0_sysvq0asl = X60Qerr_12;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_89 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(y_2);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X_2);
        exc_0_sysvq0asl = X60QexitExc_89;
        return X60Qcode_12;}
      XC2QXB4Qce_18: ;
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesyxaktm1(X60Qerr_12);}}
  X60Qexend_9: ;
  if  ((!failed_4)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_16 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(y_2.fld_1);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_136 = starQ_1_opeox9hqg(X60Qxc_16, 0.0);
  if  (X60Qx_136.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_90 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_136);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(y_2);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X_2);
    exc_0_sysvq0asl = X60QexitExc_90;
    return X60Qx_136.fld_0;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_3 = X60Qx_136.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1((&X60Qx_136.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_137 = plusQ_1_opeox9hqg(X60Qtmp_3, 2.0);
  if  (X60Qx_137.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_91 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_137);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_136);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(y_2);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X_2);
    exc_0_sysvq0asl = X60QexitExc_91;
    return X60Qx_137.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_linvt8yul X60Qx_138 = fit_0_linvt8yul(line_0, X_2.fld_1, X60Qx_137.fld_1);
  if  (X60Qx_138.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_92 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_0_tesyxaktm1((&X60Qx_138));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_137);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_136);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(y_2);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X_2);
    exc_0_sysvq0asl = X60QexitExc_92;
    return X60Qx_138.fld_0;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_17 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(y_2.fld_1);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_139 = starQ_1_opeox9hqg(X60Qxc_17, 0.0);
  if  (X60Qx_139.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_93 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_139);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_0_tesyxaktm1((&X60Qx_138));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_137);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_136);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(y_2);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X_2);
    exc_0_sysvq0asl = X60QexitExc_93;
    return X60Qx_139.fld_0;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_4 = X60Qx_139.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1((&X60Qx_139.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_140 = plusQ_1_opeox9hqg(X60Qtmp_4, 2.0);
  if  (X60Qx_140.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_94 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_140);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_139);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_0_tesyxaktm1((&X60Qx_138));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_137);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_136);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(y_2);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X_2);
    exc_0_sysvq0asl = X60QexitExc_94;
    return X60Qx_140.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qx_141 = score_0_linvt8yul((&X60Qx_138.fld_1), X_2.fld_1, X60Qx_140.fld_1);
  if  (X60Qx_141.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_95 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_140);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_139);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_0_tesyxaktm1((&X60Qx_138));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_137);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_136);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(y_2);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X_2);
    exc_0_sysvq0asl = X60QexitExc_95;
    return X60Qx_141.fld_0;}
  ;
  if  ((!(X60Qx_141.fld_1 == 1.0))) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  NB8 failed_5 = NIM_FALSE;
  ErrorCode_0_sysvq0asl X60Qcode_13;
  {
    {
      PCA_0_pcahx4ucm X60Qx_142 = pca_1_pcahx4ucm(IL64(3), NIM_FALSE, IL64(0));
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_pcahx4ucm X60Qx_143 = fit_0_pcahx4ucm(X60Qx_142, X_2.fld_1);
      if  (X60Qx_143.fld_0) {
        X60Qcode_13 = X60Qx_143.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_96 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_0_tesyxaktm1((&X60Qx_143));
        exc_0_sysvq0asl = X60QexitExc_96;
        goto X60Qexlab_10;}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_0_tesyxaktm1((&X60Qx_143));}}
  goto X60Qexend_11;
  X60Qexlab_10: ;
  {
    {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_13 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesyxaktm1(exc_0_sysvq0asl);
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesyxaktm1(exc_0_sysvq0asl);
      exc_0_sysvq0asl = NIM_NIL;
      if  ((!(X60Qerr_13 != NIM_NIL))) {
        goto XC2QXB4Qcl_23;}
      ;
      XC2QXB4Qcz_24: ;
      NB8 X60Qxc_18;
      Rtti_0_sysvq0asl* X60QvtableTemp_5;
      if  (((void*)X60Qerr_13) == NIM_NIL) {
        X60Qxc_18 = NIM_TRUE;}
      else {
        X60QvtableTemp_5 = (*X60Qerr_13).d_00.Q.vt_00;
        NB8 X60Qxc_19;
        if  (IL64(2) < (*X60QvtableTemp_5).dl_0) {
          X60Qxc_19 = ((*X60QvtableTemp_5).dy_0[IL64(2)] == 3844623395ull);}
        else {
          X60Qxc_19 = NIM_FALSE;}
        ;
        X60Qxc_18 = X60Qxc_19;}
      ;
      if  ((!X60Qxc_18)) {
        goto XC2QXB4Qcl_23;}
      ;
      XC2QXB4Qct_21: ;
      {
        failed_5 = NIM_TRUE;}
      goto XC2QXB4Qce_22;
      XC2QXB4Qcl_23: ;
      {
        eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesyxaktm1(exc_0_sysvq0asl);
        exc_0_sysvq0asl = X60Qerr_13;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_97 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_140);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_139);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_0_tesyxaktm1((&X60Qx_138));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_137);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_136);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(y_2);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X_2);
        exc_0_sysvq0asl = X60QexitExc_97;
        return X60Qcode_13;}
      XC2QXB4Qce_22: ;
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesyxaktm1(X60Qerr_13);}}
  X60Qexend_11: ;
  if  ((!failed_5)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  NB8 failed_6 = NIM_FALSE;
  ErrorCode_0_sysvq0asl X60Qcode_14;
  {
    {
      PCA_0_pcahx4ucm X60Qx_144 = pca_2_pcahx4ucm(1.5, NIM_FALSE, IL64(0));
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_pcahx4ucm X60Qx_145 = fit_0_pcahx4ucm(X60Qx_144, X_2.fld_1);
      if  (X60Qx_145.fld_0) {
        X60Qcode_14 = X60Qx_145.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_98 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_0_tesyxaktm1((&X60Qx_145));
        exc_0_sysvq0asl = X60QexitExc_98;
        goto X60Qexlab_12;}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_0_tesyxaktm1((&X60Qx_145));}}
  goto X60Qexend_13;
  X60Qexlab_12: ;
  {
    {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_14 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesyxaktm1(exc_0_sysvq0asl);
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesyxaktm1(exc_0_sysvq0asl);
      exc_0_sysvq0asl = NIM_NIL;
      if  ((!(X60Qerr_14 != NIM_NIL))) {
        goto XC2QXB4Qcl_27;}
      ;
      XC2QXB4Qcz_28: ;
      NB8 X60Qxc_20;
      Rtti_0_sysvq0asl* X60QvtableTemp_6;
      if  (((void*)X60Qerr_14) == NIM_NIL) {
        X60Qxc_20 = NIM_TRUE;}
      else {
        X60QvtableTemp_6 = (*X60Qerr_14).d_00.Q.vt_00;
        NB8 X60Qxc_21;
        if  (IL64(2) < (*X60QvtableTemp_6).dl_0) {
          X60Qxc_21 = ((*X60QvtableTemp_6).dy_0[IL64(2)] == 3844623395ull);}
        else {
          X60Qxc_21 = NIM_FALSE;}
        ;
        X60Qxc_20 = X60Qxc_21;}
      ;
      if  ((!X60Qxc_20)) {
        goto XC2QXB4Qcl_27;}
      ;
      XC2QXB4Qct_25: ;
      {
        failed_6 = NIM_TRUE;}
      goto XC2QXB4Qce_26;
      XC2QXB4Qcl_27: ;
      {
        eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesyxaktm1(exc_0_sysvq0asl);
        exc_0_sysvq0asl = X60Qerr_14;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_99 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_140);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_139);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_0_tesyxaktm1((&X60Qx_138));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_137);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_136);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(y_2);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X_2);
        exc_0_sysvq0asl = X60QexitExc_99;
        return X60Qcode_14;}
      XC2QXB4Qce_26: ;
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesyxaktm1(X60Qerr_14);}}
  X60Qexend_13: ;
  if  ((!failed_6)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  NB8 failed_7 = NIM_FALSE;
  ErrorCode_0_sysvq0asl X60Qcode_15;
  {
    {
      PCA_0_pcahx4ucm X60Qx_146 = pca_1_pcahx4ucm(IL64(0), NIM_FALSE, IL64(0));
      HSlice_0_I6e0t4q1_ans73xenm X60Qx_147 = ___1_If4noih_ans73xenm(IL64(0), IL64(0));
      Index_0_braz3ue8c X60Qx_148 = toIndex_2_braz3ue8c(X60Qx_147);
      Index_0_braz3ue8c X60Qx_149 = specialIndex_0_braz3ue8c(IL64(2));
      X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm X60QconstRefTemp_5 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm){
        .a = {
          X60Qx_148, X60Qx_149}}
      ;
      openArray_0_Iud7g38_ans73xenm X60Qx_150 = toOpenArray_0_Ipcspu61_ans73xenm((&X60QconstRefTemp_5));
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_151 = index_0_braz3ue8c(X_2.fld_1, X60Qx_150);
      if  (X60Qx_151.fld_0) {
        X60Qcode_15 = X60Qx_151.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_100 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_151);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_149));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_148));
        exc_0_sysvq0asl = X60QexitExc_100;
        goto X60Qexlab_14;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_pcahx4ucm X60Qx_152 = fit_0_pcahx4ucm(X60Qx_146, X60Qx_151.fld_1);
      if  (X60Qx_152.fld_0) {
        X60Qcode_15 = X60Qx_152.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_101 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_0_tesyxaktm1((&X60Qx_152));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_151);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_149));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_148));
        exc_0_sysvq0asl = X60QexitExc_101;
        goto X60Qexlab_14;}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_0_tesyxaktm1((&X60Qx_152));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_151);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_149));
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_148));}}
  goto X60Qexend_15;
  X60Qexlab_14: ;
  {
    {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_15 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesyxaktm1(exc_0_sysvq0asl);
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesyxaktm1(exc_0_sysvq0asl);
      exc_0_sysvq0asl = NIM_NIL;
      if  ((!(X60Qerr_15 != NIM_NIL))) {
        goto XC2QXB4Qcl_31;}
      ;
      XC2QXB4Qcz_32: ;
      NB8 X60Qxc_22;
      Rtti_0_sysvq0asl* X60QvtableTemp_7;
      if  (((void*)X60Qerr_15) == NIM_NIL) {
        X60Qxc_22 = NIM_TRUE;}
      else {
        X60QvtableTemp_7 = (*X60Qerr_15).d_00.Q.vt_00;
        NB8 X60Qxc_23;
        if  (IL64(2) < (*X60QvtableTemp_7).dl_0) {
          X60Qxc_23 = ((*X60QvtableTemp_7).dy_0[IL64(2)] == 3844623395ull);}
        else {
          X60Qxc_23 = NIM_FALSE;}
        ;
        X60Qxc_22 = X60Qxc_23;}
      ;
      if  ((!X60Qxc_22)) {
        goto XC2QXB4Qcl_31;}
      ;
      XC2QXB4Qct_29: ;
      {
        failed_7 = NIM_TRUE;}
      goto XC2QXB4Qce_30;
      XC2QXB4Qcl_31: ;
      {
        eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesyxaktm1(exc_0_sysvq0asl);
        exc_0_sysvq0asl = X60Qerr_15;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_102 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_140);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_139);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_0_tesyxaktm1((&X60Qx_138));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_137);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_136);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(y_2);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X_2);
        exc_0_sysvq0asl = X60QexitExc_102;
        return X60Qcode_15;}
      XC2QXB4Qce_30: ;
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesyxaktm1(X60Qerr_15);}}
  X60Qexend_15: ;
  if  ((!failed_7)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  NB8 failed_8 = NIM_FALSE;
  ErrorCode_0_sysvq0asl X60Qcode_16;
  {
    {
      PCA_0_pcahx4ucm X60Qx_153 = pca_1_pcahx4ucm(IL64(1), NIM_FALSE, IL64(0));
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_pcahx4ucm X60Qx_154 = fit_0_pcahx4ucm(X60Qx_153, X_2.fld_1);
      if  (X60Qx_154.fld_0) {
        X60Qcode_16 = X60Qx_154.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_103 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_0_tesyxaktm1((&X60Qx_154));
        exc_0_sysvq0asl = X60QexitExc_103;
        goto X60Qexlab_16;}
      ;
      Index_0_braz3ue8c X60Qx_155 = specialIndex_0_braz3ue8c(IL64(2));
      HSlice_0_I6e0t4q1_ans73xenm X60Qx_156 = ___1_If4noih_ans73xenm(IL64(0), IL64(0));
      Index_0_braz3ue8c X60Qx_157 = toIndex_2_braz3ue8c(X60Qx_156);
      X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm X60QconstRefTemp_6 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS2_ans73xenm){
        .a = {
          X60Qx_155, X60Qx_157}}
      ;
      openArray_0_Iud7g38_ans73xenm X60Qx_158 = toOpenArray_0_Ipcspu61_ans73xenm((&X60QconstRefTemp_6));
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_159 = index_0_braz3ue8c(X_2.fld_1, X60Qx_158);
      if  (X60Qx_159.fld_0) {
        X60Qcode_16 = X60Qx_159.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_104 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_159);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_157));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_155));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_0_tesyxaktm1((&X60Qx_154));
        exc_0_sysvq0asl = X60QexitExc_104;
        goto X60Qexlab_16;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_160 = transform_0_pcahx4ucm((&X60Qx_154.fld_1), X60Qx_159.fld_1);
      if  (X60Qx_160.fld_0) {
        X60Qcode_16 = X60Qx_160.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_105 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_160);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_159);
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_157));
        eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_155));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_0_tesyxaktm1((&X60Qx_154));
        exc_0_sysvq0asl = X60QexitExc_105;
        goto X60Qexlab_16;}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_160);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_159);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_157));
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_155));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_0_tesyxaktm1((&X60Qx_154));}}
  goto X60Qexend_17;
  X60Qexlab_16: ;
  {
    {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_16 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesyxaktm1(exc_0_sysvq0asl);
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesyxaktm1(exc_0_sysvq0asl);
      exc_0_sysvq0asl = NIM_NIL;
      if  ((!(X60Qerr_16 != NIM_NIL))) {
        goto XC2QXB4Qcl_35;}
      ;
      XC2QXB4Qcz_36: ;
      NB8 X60Qxc_24;
      Rtti_0_sysvq0asl* X60QvtableTemp_8;
      if  (((void*)X60Qerr_16) == NIM_NIL) {
        X60Qxc_24 = NIM_TRUE;}
      else {
        X60QvtableTemp_8 = (*X60Qerr_16).d_00.Q.vt_00;
        NB8 X60Qxc_25;
        if  (IL64(2) < (*X60QvtableTemp_8).dl_0) {
          X60Qxc_25 = ((*X60QvtableTemp_8).dy_0[IL64(2)] == 3844623395ull);}
        else {
          X60Qxc_25 = NIM_FALSE;}
        ;
        X60Qxc_24 = X60Qxc_25;}
      ;
      if  ((!X60Qxc_24)) {
        goto XC2QXB4Qcl_35;}
      ;
      XC2QXB4Qct_33: ;
      {
        failed_8 = NIM_TRUE;}
      goto XC2QXB4Qce_34;
      XC2QXB4Qcl_35: ;
      {
        eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesyxaktm1(exc_0_sysvq0asl);
        exc_0_sysvq0asl = X60Qerr_16;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_106 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_140);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_139);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_0_tesyxaktm1((&X60Qx_138));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_137);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_136);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(y_2);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X_2);
        exc_0_sysvq0asl = X60QexitExc_106;
        return X60Qcode_16;}
      XC2QXB4Qce_34: ;
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesyxaktm1(X60Qerr_16);}}
  X60Qexend_17: ;
  if  ((!failed_8)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  X60Qt_0_IAarrayAboolZS2_tes0qtkz8 X60QconstRefTemp_7 = (X60Qt_0_IAarrayAboolZS2_tes0qtkz8){
    .a = {
      NIM_FALSE, NIM_TRUE}}
  ;
  openArray_0_Ijejnmx1_funtz6gny X60Qx_161 = toOpenArray_0_Ivuqig1_tes0qtkz8((&X60QconstRefTemp_7));
  {
    NI64 X60Qii_79 = IL64(0);
    NI64 X60Qii_80 = len_6_Ilkl1th1_funtz6gny(X60Qx_161);
    if  (X60Qii_79 < X60Qii_80) {
      while  (NIM_TRUE) {
        {
          NB8* X60Qii_81 = getQ_11_IutxhhpX60Qbody_0_tesyxaktm1(X60Qx_161, X60Qii_79);
          {
            PCA_0_pcahx4ucm X60Qii_83 = pca_1_pcahx4ucm(IL64(0), (*X60Qii_81), IL64(0));
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_pcahx4ucm X60Qii_84 = fit_0_pcahx4ucm(X60Qii_83, X_2.fld_1);
            if  (X60Qii_84.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_107 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_0_tesyxaktm1((&X60Qii_84));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_140);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_139);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_0_tesyxaktm1((&X60Qx_138));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_137);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_136);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(y_2);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X_2);
              exc_0_sysvq0asl = X60QexitExc_107;
              return X60Qii_84.fld_0;}
            ;
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_85 = transform_0_pcahx4ucm((&X60Qii_84.fld_1), X_2.fld_1);
            if  (X60Qii_85.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_108 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_85);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_0_tesyxaktm1((&X60Qii_84));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_140);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_139);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_0_tesyxaktm1((&X60Qx_138));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_137);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_136);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(y_2);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X_2);
              exc_0_sysvq0asl = X60QexitExc_108;
              return X60Qii_85.fld_0;}
            ;
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_86 = inverseTransform_0_pcahx4ucm((&X60Qii_84.fld_1), X60Qii_85.fld_1);
            if  (X60Qii_86.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_109 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_86);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_85);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_0_tesyxaktm1((&X60Qii_84));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_140);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_139);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_0_tesyxaktm1((&X60Qx_138));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_137);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_136);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(y_2);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X_2);
              exc_0_sysvq0asl = X60QexitExc_109;
              return X60Qii_86.fld_0;}
            ;
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_5 = X60Qii_86.fld_1;
            eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1((&X60Qii_86.fld_1));
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_26 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X_2.fld_1);
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_87 = minusQ_0_opeox9hqg(X60Qtmp_5, X60Qxc_26);
            if  (X60Qii_87.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_110 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_87);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_86);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_85);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_0_tesyxaktm1((&X60Qii_84));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_140);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_139);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_0_tesyxaktm1((&X60Qx_138));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_137);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_136);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(y_2);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X_2);
              exc_0_sysvq0asl = X60QexitExc_110;
              return X60Qii_87.fld_0;}
            ;
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_88 = abs_0_funtz6gny(X60Qii_87.fld_1);
            if  (X60Qii_88.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_111 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_88);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_87);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_86);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_85);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_0_tesyxaktm1((&X60Qii_84));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_140);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_139);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_0_tesyxaktm1((&X60Qx_138));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_137);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_136);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(y_2);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X_2);
              exc_0_sysvq0asl = X60QexitExc_111;
              return X60Qii_88.fld_0;}
            ;
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_89 = max_0_funtz6gny(X60Qii_88.fld_1, NIM_FALSE);
            if  (X60Qii_89.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_112 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_89);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_88);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_87);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_86);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_85);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_0_tesyxaktm1((&X60Qii_84));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_140);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_139);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_0_tesyxaktm1((&X60Qx_138));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_137);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_136);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(y_2);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X_2);
              exc_0_sysvq0asl = X60QexitExc_112;
              return X60Qii_89.fld_0;}
            ;
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qii_90 = toFloat_0_funtz6gny(X60Qii_89.fld_1);
            if  (X60Qii_90.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_113 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_89);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_88);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_87);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_86);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_85);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_0_tesyxaktm1((&X60Qii_84));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_140);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_139);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_0_tesyxaktm1((&X60Qx_138));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_137);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_136);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(y_2);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X_2);
              exc_0_sysvq0asl = X60QexitExc_113;
              return X60Qii_90.fld_0;}
            ;
            if  ((!(X60Qii_90.fld_1 < 1e-14))) {
              {
                failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
                  .bytes_0 = 0ull, .more_0 = NIM_NIL}
                );}}
            ;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_89);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_88);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_87);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_86);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qii_85);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_0_tesyxaktm1((&X60Qii_84));}
          X60Qii_79 = ((NI64)(X60Qii_79 + IL64(1)));}
        X60Qii_80 = len_6_Ilkl1th1_funtz6gny(X60Qx_161);
        if (!(X60Qii_79 < X60Qii_80)) break;}}
    ;
    X60Qii_82: ;}
  XC2QXB4Qlx_37: ;
  PCA_0_pcahx4ucm X60Qx_169 = pca_1_pcahx4ucm(IL64(0), NIM_FALSE, IL64(0));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_170 = astype_0_bachjlq201(X_2.fld_1, IL64(9), NIM_TRUE);
  if  (X60Qx_170.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_114 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_170);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_140);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_139);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_0_tesyxaktm1((&X60Qx_138));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_137);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_136);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(y_2);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X_2);
    exc_0_sysvq0asl = X60QexitExc_114;
    return X60Qx_170.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_pcahx4ucm X60Qx_171 = fit_0_pcahx4ucm(X60Qx_169, X60Qx_170.fld_1);
  if  (X60Qx_171.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_115 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_0_tesyxaktm1((&X60Qx_171));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_170);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_140);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_139);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_0_tesyxaktm1((&X60Qx_138));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_137);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_136);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(y_2);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X_2);
    exc_0_sysvq0asl = X60QexitExc_115;
    return X60Qx_171.fld_0;}
  ;
  DType_0_dtyez3dct1 X60Qx_172 = dtype_0_bachjlq201(X60Qx_171.fld_1.components_0);
  if  ((!(X60Qx_172 == IL64(9)))) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_173 = astype_0_bachjlq201(X_2.fld_1, IL64(9), NIM_TRUE);
  if  (X60Qx_173.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_116 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_173);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_0_tesyxaktm1((&X60Qx_171));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_170);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_140);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_139);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_0_tesyxaktm1((&X60Qx_138));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_137);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_136);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(y_2);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X_2);
    exc_0_sysvq0asl = X60QexitExc_116;
    return X60Qx_173.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_linvt8yul X60Qx_174 = fit_0_linvt8yul(line_0, X60Qx_173.fld_1, y_2.fld_1);
  if  (X60Qx_174.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_117 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_0_tesyxaktm1((&X60Qx_174));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_173);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_0_tesyxaktm1((&X60Qx_171));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_170);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_140);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_139);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_0_tesyxaktm1((&X60Qx_138));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_137);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_136);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(y_2);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X_2);
    exc_0_sysvq0asl = X60QexitExc_117;
    return X60Qx_174.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_175 = astype_0_bachjlq201(X_2.fld_1, IL64(9), NIM_TRUE);
  if  (X60Qx_175.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_118 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_175);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_0_tesyxaktm1((&X60Qx_174));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_173);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_0_tesyxaktm1((&X60Qx_171));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_170);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_140);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_139);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_0_tesyxaktm1((&X60Qx_138));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_137);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_136);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(y_2);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X_2);
    exc_0_sysvq0asl = X60QexitExc_118;
    return X60Qx_175.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_176 = predict_0_linvt8yul((&X60Qx_174.fld_1), X60Qx_175.fld_1);
  if  (X60Qx_176.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_119 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_176);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_175);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_0_tesyxaktm1((&X60Qx_174));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_173);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_0_tesyxaktm1((&X60Qx_171));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_170);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_140);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_139);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_0_tesyxaktm1((&X60Qx_138));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_137);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_136);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(y_2);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X_2);
    exc_0_sysvq0asl = X60QexitExc_119;
    return X60Qx_176.fld_0;}
  ;
  DType_0_dtyez3dct1 X60Qx_177 = dtype_0_bachjlq201(X60Qx_176.fld_1);
  if  ((!(X60Qx_177 == IL64(9)))) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_120 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_176);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_175);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_0_tesyxaktm1((&X60Qx_174));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_173);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_0_tesyxaktm1((&X60Qx_171));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_170);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_140);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_139);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_0_tesyxaktm1((&X60Qx_138));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_137);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qx_136);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(y_2);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X_2);
  exc_0_sysvq0asl = X60QexitExc_120;
  return IL64(0);}
ErrorCode_0_sysvq0asl main_0_tesyxaktm1(void){
  {
    Backend_0_dis5o5k5u1 X60Qii_91 = IL64(0);
    while  (NIM_TRUE) {
      {
        {
          NB8 X60Qii_93 = held_0_defnmf4di(IL64(10), X60Qii_91);
          if  ((!X60Qii_93)) {
            {
              goto X60Qii_94;}}
          ;
          ErrorCode_0_sysvq0asl X60QcanRaise_0 = testLines_0_tesyxaktm1(X60Qii_91);
          if  (X60QcanRaise_0) {
            return X60QcanRaise_0;}
          ;
          ErrorCode_0_sysvq0asl X60QcanRaise_1 = testDirections_0_tesyxaktm1(X60Qii_91);
          if  (X60QcanRaise_1) {
            return X60QcanRaise_1;}
          ;
          ErrorCode_0_sysvq0asl X60QcanRaise_2 = testManners_0_tesyxaktm1(X60Qii_91);
          if  (X60QcanRaise_2) {
            return X60QcanRaise_2;}
          ;}
        X60Qii_94: ;}
      if  (X60Qii_91 == IL64(2)) {
        {
          goto X60Qii_92;}}
      ;
      X60Qii_91 = ((Backend_0_dis5o5k5u1)(X60Qii_91 + ((Backend_0_dis5o5k5u1)IL64(1))));}
    X60Qii_92: ;}
  XC2QXB4Qlx_1: ;
  return IL64(0);}
static inline openArray_0_If5caa5_tes5qf0171 toOpenArray_0_I46fd3u1_tesyxaktm1(X60Qt_0_IAarrayAR0AfS64ZS2ZS4_tesyxaktm1* x_14){
  openArray_0_If5caa5_tes5qf0171 result_28;
  if  (((NI64)(((NI64)(((NI64)((NI64)IL64(3))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
    {
      result_28 = (openArray_0_If5caa5_tes5qf0171){
        .a_0 = NIM_NIL, .len_0 = IL64(0)}
      ;}}
  else {
    {
      result_28 = (openArray_0_If5caa5_tes5qf0171){
        .a_0 = ((X60Qt_0_IAarrayAfS64ZS2_ask5c81m5*)(&(*x_14))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(3))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
      ;}}
  ;
  return result_28;}
static inline RefCase_0_ref3e1grm1* getQ_11_Iq4ir5q1X60Qbody_0_tesyxaktm1(openArray_0_Is78vjs1_con0ljxz8 xX60Qb_26, NI64 idxX60Qb_2){
  RefCase_0_ref3e1grm1* result_62;
  result_62 = (&xX60Qb_26.a_0[idxX60Qb_2]);
  return result_62;}
static inline NB8* getQ_11_IutxhhpX60Qbody_0_tesyxaktm1(openArray_0_Ijejnmx1_funtz6gny xX60Qb_31, NI64 idxX60Qb_3){
  NB8* result_78;
  result_78 = (&xX60Qb_31.a_0[idxX60Qb_3]);
  return result_78;}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_575 = dest_0.fld_1;
    {
      if  (destX60Qh_575) {
        NB8 X60QxX60Qh_576 = arcDec_0_sysvq0asl((&(*destX60Qh_575).r_00));
        if  (X60QxX60Qh_576) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_575).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_575);}
        ;}
      ;
      returnLabelX60Qh_577: ;}}}
X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* src_0){
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0;
  if  (src_0) {
    arcInc_0_sysvq0asl((&(*src_0).r_00));}
  ;
  dest_0 = src_0;
  return dest_0;}
void eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** dest_0){
  (*dest_0) = NIM_NIL;}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_0_tesyxaktm1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX4cinearX52egressionX2e0X2elinvt8yul_linvt8yul* dest_0){
  eQdestroyQ_SX46ittedX4cinearX52egressionX2e0X2elinvt8yul_0_linvt8yul((&(*dest_0).fld_1));}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_0_tesyxaktm1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46ittedX50X43X41X2e0X2epcahx4ucm_pcahx4ucm* dest_0){
  eQdestroyQ_SX46ittedX50X43X41X2e0X2epcahx4ucm_0_pcahx4ucm((&(*dest_0).fld_1));}
void eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesyxaktm1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0){
  if  (dest_0) {
    NB8 X60Qx_0 = arcDec_0_sysvq0asl((&(*dest_0).r_00));
    if  (X60Qx_0) {
      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*dest_0).d_00);
      deallocFixed_0_sysvq0asl(dest_0);}
    ;}
  ;}
void eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesyxaktm1(X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* dest_0){
  if  (dest_0) {
    NB8 X60Qx_1 = arcDec_0_sysvq0asl((&(*dest_0).r_00));
    if  (X60Qx_1) {
      Exception_0_sysvq0asl* X60QvtableTemp_9 = (&(*dest_0).d_00);
      ((X60Qt_0_ISX45xceptionX2e0X2esysvq0aslSEAnimcallZAfalseZAR39_ask8eew22)(*(*X60QvtableTemp_9).Q.vt_00).mt_0[IL64(0)])((&(*X60QvtableTemp_9)));
      deallocFixed_0_sysvq0asl(dest_0);}
    ;}
  ;}
X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesyxaktm1(X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* src_0){
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* dest_0;
  if  (src_0) {
    arcInc_0_sysvq0asl((&(*src_0).r_00));}
  ;
  dest_0 = src_0;
  return dest_0;}
N_NOINLINE void X60Qini_0_tesyxaktm1(void){
  if (X60QiniGuard_0_tesyxaktm1){
    return;}
  X60QiniGuard_0_tesyxaktm1 = NIM_TRUE;
  X60Qini_0_sysvq0asl();
  X60Qini_0_syn1lfpjv();
  X60Qini_0_vfsc9jn7();
  X60Qini_0_nifrvbbuv();
  X60Qini_0_nim09iemr();
  X60Qini_0_jud0a8e9p1();
  ErrorCode_0_sysvq0asl X60Qcode_17;
  {
    {
      ErrorCode_0_sysvq0asl X60QcanRaise_2 = main_0_tesyxaktm1();
      if  (X60QcanRaise_2) {
        X60Qcode_17 = X60QcanRaise_2;
        goto X60Qexlab_0;}
      ;}}
  goto X60Qexend_1;
  X60Qexlab_0: ;
  {
    {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_17 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesyxaktm1(exc_0_sysvq0asl);
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesyxaktm1(exc_0_sysvq0asl);
      exc_0_sysvq0asl = NIM_NIL;
      X60Qt_0_IArefSX41rrayX45rrorX2eX4fbjX2e0X2efaignbvsy1_ask8eew22* e_0 = ((X60Qt_0_IArefSX41rrayX45rrorX2eX4fbjX2e0X2efaignbvsy1_ask8eew22*)X60Qerr_17);
      string_0_sysvq0asl X60Qx_179 = ampQ_3_sysvq0asl((string_0_sysvq0asl){
        .bytes_0 = 9097699891758342ull, .more_0 = NIM_NIL}
      , (*e_0).d_00.Q.msg_0);
      write_0_syn1lfpjv(stdout_0_syn1lfpjv, X60Qx_179);
      write_7_syn1lfpjv(stdout_0_syn1lfpjv, (NC8)'\012');
      if  ((!NIM_FALSE)) {
        {
          failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
            .bytes_0 = 0ull, .more_0 = NIM_NIL}
          );}}
      ;
      nimStrDestroy(X60Qx_179);
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesyxaktm1(X60Qerr_17);}}
  X60Qexend_1: ;}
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
static inline NI64 len_3_Ixq6taz_alg6wab0a(seq_0_Ixdx2fh1_alg6wab0a s_17){
  NI64 result_18;
  result_18 = s_17.len_0;
  return result_18;}
static inline NI64 len_3_Iiitoqm1_con0ljxz8(seq_0_Ikibori_con0ljxz8 s_89){
  NI64 result_149;
  result_149 = s_89.len_0;
  return result_149;}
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
static inline openArray_0_I8jqt5c1_ask5c81m5 toOpenArray_0_I93cc16_tesv63m331(X60Qt_0_IAarrayAfS64ZS4_deci2zzl5* x_55){
  openArray_0_I8jqt5c1_ask5c81m5 result_86;
  if  (((NI64)(((NI64)(((NI64)((NI64)IL64(3))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
    {
      result_86 = (openArray_0_I8jqt5c1_ask5c81m5){
        .a_0 = NIM_NIL, .len_0 = IL64(0)}
      ;}}
  else {
    {
      result_86 = (openArray_0_I8jqt5c1_ask5c81m5){
        .a_0 = ((NF64*)(&(*x_55))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(3))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
      ;}}
  ;
  return result_86;}
static inline HSlice_0_I6e0t4q1_ans73xenm ___1_If4noih_ans73xenm(NI64 a_13, NI64 b_3){
  HSlice_0_I6e0t4q1_ans73xenm result_25;
  result_25 = (HSlice_0_I6e0t4q1_ans73xenm){
    .a_0 = a_13, .b_0 = b_3}
  ;
  return result_25;}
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
static inline openArray_0_Ijejnmx1_funtz6gny toOpenArray_0_Ivuqig1_tes0qtkz8(X60Qt_0_IAarrayAboolZS2_tes0qtkz8* x_19){
  openArray_0_Ijejnmx1_funtz6gny result_34;
  if  (((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
    {
      result_34 = (openArray_0_Ijejnmx1_funtz6gny){
        .a_0 = NIM_NIL, .len_0 = IL64(0)}
      ;}}
  else {
    {
      result_34 = (openArray_0_Ijejnmx1_funtz6gny){
        .a_0 = ((NB8*)(&(*x_19))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
      ;}}
  ;
  return result_34;}
static inline NI64 len_6_Ilkl1th1_funtz6gny(openArray_0_Ijejnmx1_funtz6gny a_50){
  NI64 result_391;
  result_391 = a_50.len_0;
  return result_391;}
static inline void arcInc_0_sysvq0asl(NI64* memLoc_0){
  NI64 X60Qx_237 = __atomic_add_fetch((&(*memLoc_0)), IL64(1), __ATOMIC_SEQ_CST);}
