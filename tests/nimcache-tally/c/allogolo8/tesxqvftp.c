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
typedef struct RefArg_0_ref3e1grm1 RefArg_0_ref3e1grm1;
typedef struct X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm;
typedef struct string_0_sysvq0asl string_0_sysvq0asl;
typedef struct LongString_0_sysvq0asl LongString_0_sysvq0asl;
typedef struct Rtti_0_sysvq0asl Rtti_0_sysvq0asl;
typedef struct X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1 X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1;
typedef struct X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1;
typedef struct Exception_0_sysvq0asl Exception_0_sysvq0asl;
typedef struct ArrayError_Obj_0_faignbvsy1 ArrayError_Obj_0_faignbvsy1;
typedef struct X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs;
typedef struct X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1;
typedef struct Reading_0_tap0nnptj1 Reading_0_tap0nnptj1;
typedef struct openArray_0_Ihfaw761_con0ljxz8{
  X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5* a_0;
  NI64 len_0;}
openArray_0_Ihfaw761_con0ljxz8;
typedef struct openArray_0_Is78vjs1_con0ljxz8{
  RefCase_0_ref3e1grm1* a_0;
  NI64 len_0;}
openArray_0_Is78vjs1_con0ljxz8;
typedef struct openArray_0_I3bzrjr1_ans73xenm{
  RefArg_0_ref3e1grm1* a_0;
  NI64 len_0;}
openArray_0_I3bzrjr1_ans73xenm;
typedef struct seq_0_I2o7qlg1_ans73xenm{
  NI64 len_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** data_0;}
seq_0_I2o7qlg1_ans73xenm;
typedef struct openArray_0_Ig73pnk_alg6wab0a{
  string_0_sysvq0asl* a_0;
  NI64 len_0;}
openArray_0_Ig73pnk_alg6wab0a;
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
typedef struct string_0_sysvq0asl{
  NU64 bytes_0;
  LongString_0_sysvq0asl* more_0;}
string_0_sysvq0asl;
typedef struct X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5{
  string_0_sysvq0asl fld_0;
  string_0_sysvq0asl fld_1;}
X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5;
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
typedef struct Values_0_val65rcmq1{
  DType_0_dtyez3dct1 dtype_0;
  seq_0_Iotb7mc_alg6wab0a shape_0;
  seq_0_Izimvvd1_ans73xenm f_0;
  seq_0_Iotb7mc_alg6wab0a i_0;
  seq_0_Ijmiee61_con0ljxz8 u_0;}
Values_0_val65rcmq1;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm{
  ErrorCode_0_sysvq0asl fld_0;
  Values_0_val65rcmq1 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm;
typedef struct ArrayError_Obj_0_faignbvsy1{
  Exception_0_sysvq0asl Q;}
ArrayError_Obj_0_faignbvsy1;
typedef struct X60Qt_0_IArefSX41rrayX45rrorX2eX4fbjX2e0X2efaignbvsy1_ask8eew22{
  NI r_00;
  ArrayError_Obj_0_faignbvsy1 d_00;}
X60Qt_0_IArefSX41rrayX45rrorX2eX4fbjX2e0X2efaignbvsy1_ask8eew22;
typedef struct X60Qt_0_IAarrayAtupleSstringX2e0X2esysvq0aslSR12ZS1_ask5c81m5{
  X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5 a[IL64(1)];}
X60Qt_0_IAarrayAtupleSstringX2e0X2esysvq0aslSR12ZS1_ask5c81m5;
typedef N_NIMCALL_PTR(void,  X60Qt_0_ISX45xceptionX2e0X2esysvq0aslSEAnimcallZAfalseZAR39_ask8eew22)(Exception_0_sysvq0asl*);
typedef N_NIMCALL_PTR(void,  X60Qt_0_ISX41rrayX45rrorX2eX4fbjX2e0X2efaignbvsy1SEAnimcallZAfalseZAR51_ask8eew22)(ArrayError_Obj_0_faignbvsy1*);
typedef struct LongString_0_sysvq0asl{
  NI64 fullLen_0;
  NI64 rc_0;
  NI64 capImpl_0;
  NC8 data_0[];}
LongString_0_sysvq0asl;
typedef struct RefArray_0_ref3e1grm1{
  string_0_sysvq0asl dtype_0;
  seq_0_Iotb7mc_alg6wab0a shape_0;
  seq_0_Izimvvd1_ans73xenm f_0;
  seq_0_Iotb7mc_alg6wab0a i_0;
  seq_0_Ijmiee61_con0ljxz8 u_0;}
RefArray_0_ref3e1grm1;
typedef struct RefFile_0_ref3e1grm1{
  string_0_sysvq0asl numpy_0;
  string_0_sysvq0asl scipy_0;
  string_0_sysvq0asl scikitLearn_0;
  string_0_sysvq0asl function_0;
  seq_0_Ikibori_con0ljxz8 cases_0;
  seq_0_Ixdx2fh1_alg6wab0a problems_0;}
RefFile_0_ref3e1grm1;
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
typedef struct Verdict_0_ref3e1grm1{
  NB8 ok_0;
  NI64 elements_0;
  NI64 differing_0;
  NI64 notSameBits_0;
  NF64 maxUlp_0;
  seq_0_Ixdx2fh1_alg6wab0a messages_0;}
Verdict_0_ref3e1grm1;
typedef struct Rtti_0_sysvq0asl{
  NI64 dl_0;
  NU32* dy_0;
  void* mt_0[];}
Rtti_0_sysvq0asl;
typedef NU8 Capability_0_connwz6a8;

#define capElementwise_0_connwz6a8 ((NU8)IL64(0))
#define capIndexed_0_connwz6a8 ((NU8)IL64(1))
#define capViews_0_connwz6a8 ((NU8)IL64(2))
#define capShaped_0_connwz6a8 ((NU8)IL64(3))
#define capReduced_0_connwz6a8 ((NU8)IL64(4))
#define capArranged_0_connwz6a8 ((NU8)IL64(5))
#define capMultiplied_0_connwz6a8 ((NU8)IL64(6))
#define capMasked_0_connwz6a8 ((NU8)IL64(7))
#define capReused_0_connwz6a8 ((NU8)IL64(8))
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
static inline seq_0_I2o7qlg1_ans73xenm newSeqUninit_0_I0qr8ziX60Qbody_0_tesxqvftp(NI64 sizeX60Qb_1);
static inline RefCase_0_ref3e1grm1* getQ_11_Iq4ir5q1X60Qbody_0_tesxqvftp(openArray_0_Is78vjs1_con0ljxz8 xX60Qb_9, NI64 idxX60Qb_5);
static inline RefArg_0_ref3e1grm1* getQ_11_I668hfhX60Qbody_0_tesxqvftp(openArray_0_I3bzrjr1_ans73xenm xX60Qb_10, NI64 idxX60Qb_6);
static inline string_0_sysvq0asl* getQ_11_IggvztrX60Qbody_0_tesxqvftp(openArray_0_Ig73pnk_alg6wab0a xX60Qb_11, NI64 idxX60Qb_7);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesxqvftp(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm dest_0);
void eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesxqvftp(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tesxqvftp(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm* dest_0);
extern void eQwasmovedQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1(Values_0_val65rcmq1* dest_0);
extern DType_0_dtyez3dct1 dtypeNamed_0_dtyez3dct1(string_0_sysvq0asl s_0, NB8* ok_0);
extern Values_0_val65rcmq1 emptyValues_0_val65rcmq1(DType_0_dtyez3dct1 dtype_0, seq_0_Iotb7mc_alg6wab0a shape_1);
extern void eQdestroy_1_Ittbaxj1_ans73xenm(seq_0_Izimvvd1_ans73xenm s_40);
extern seq_0_Izimvvd1_ans73xenm eQdup_1_Imfj8kj_ans73xenm(seq_0_Izimvvd1_ans73xenm a_32);
extern void eQdestroy_1_Iez2nr5_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_7);
extern seq_0_Iotb7mc_alg6wab0a eQdup_1_Is27omc_alg6wab0a(seq_0_Iotb7mc_alg6wab0a a_11);
extern void eQdestroy_1_Ic8bbvt1_con0ljxz8(seq_0_Ijmiee61_con0ljxz8 s_159);
extern seq_0_Ijmiee61_con0ljxz8 eQdup_1_Iwccgs4_con0ljxz8(seq_0_Ijmiee61_con0ljxz8 a_91);
extern void eQwasmovedQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1(RefArray_0_ref3e1grm1* dest_0);
extern string_0_sysvq0asl name_0_dtyez3dct1(DType_0_dtyez3dct1 d_0);
extern X60Qt_0_IAarrayAtupleSstringX2e0X2esysvq0aslSR12ZS1_ask5c81m5 const notYet_0_for7lxic31;
extern NB8 eqQ_21_sysvq0asl(string_0_sysvq0asl a_68, string_0_sysvq0asl b_18);
extern RefFile_0_ref3e1grm1 parseReference_0_ref3e1grm1(string_0_sysvq0asl text_0);
extern string_0_sysvq0asl const formulaCases_0_fora5p9u11;
static inline NI64 len_3_Ixq6taz_alg6wab0a(seq_0_Ixdx2fh1_alg6wab0a s_17);
extern N_NOINLINE void __attribute__((noreturn)) failedAssertImpl_0_assy765wm(string_0_sysvq0asl msg_1);
static inline openArray_0_Is78vjs1_con0ljxz8 toOpenArray_1_I95j6tz_con0ljxz8(seq_0_Ikibori_con0ljxz8* s_87);
static inline NI64 len_6_Ijtdt35_con0ljxz8(openArray_0_Is78vjs1_con0ljxz8 a_74);
extern NB8 writes_0_for7lxic31(string_0_sysvq0asl name_0);
extern NB8 has_0_bachjlq201(Backend_0_dis5o5k5u1 b_1, Capability_0_connwz6a8 c_0);
extern NB8 held_0_defnmf4di(DType_0_dtyez3dct1 d_0, Backend_0_dis5o5k5u1 b_0);
extern LongString_0_sysvq0asl const strlit_0_I16579561696852965149_ask5c81m5;
extern LongString_0_sysvq0asl const strlit_0_I14405336538099958516_ask5c81m5;
extern LongString_0_sysvq0asl const strlit_0_I177949459607885851_ask5c81m5;
static inline openArray_0_I3bzrjr1_ans73xenm toOpenArray_1_I66pqs6_ans73xenm(seq_0_I0tuylb_ans73xenm* s_6);
static inline NI64 len_6_Iix9xc91_ans73xenm(openArray_0_I3bzrjr1_ans73xenm a_22);
extern DType_0_dtyez3dct1 fitted_0_defnmf4di(DType_0_dtyez3dct1 d_1, Backend_0_dis5o5k5u1 b_1);
extern ErrorCode_0_sysvq0asl settled_0_defnmf4di(Values_0_val65rcmq1* v_0, Backend_0_dis5o5k5u1 b_3);
extern __thread X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* exc_0_sysvq0asl;
extern void eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1(Values_0_val65rcmq1* dest_0);
extern void eQdestroy_1_Iqer3mv1_ans73xenm(seq_0_I2o7qlg1_ans73xenm s_34);
extern void eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1(RefFile_0_ref3e1grm1* dest_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_0_bachjlq201(Values_0_val65rcmq1* v_0, Backend_0_dis5o5k5u1 backend_0);
static inline void add_0_I4rzua9_ask8eew22(seq_0_I2o7qlg1_ans73xenm* s_6, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* elem_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm compute_0_for7lxic31(string_0_sysvq0asl name_1, seq_0_I2o7qlg1_ans73xenm x_8, NB8* known_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm values_1_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_3);
extern void nimStrDestroy(string_0_sysvq0asl s_49);
static inline string_0_sysvq0asl nimStrDup(string_0_sysvq0asl s_51);
extern NB8 isFloatDtype_0_ref3e1grm1(string_0_sysvq0asl dtype_0);
extern NF64 apart_0_ref3e1grm1(RefArray_0_ref3e1grm1* got_2, RefArray_0_ref3e1grm1* want_1);
extern Verdict_0_ref3e1grm1 compare_0_ref3e1grm1(RefCase_0_ref3e1grm1* c_7, RefArray_0_ref3e1grm1* got_1);
extern void eQdestroyQ_SX56erdictX2e0X2eref3e1grm1_0_ref3e1grm1(Verdict_0_ref3e1grm1* dest_0);
extern string_0_sysvq0asl dollarQ_8_sysvq0asl(NF64 x_412);
extern NI64 len_4_sysvq0asl(string_0_sysvq0asl s_38);
extern string_0_sysvq0asl newStringOfCap_0_sysvq0asl(NI64 len_8);
extern void add_2_sysvq0asl(string_0_sysvq0asl* s_61, string_0_sysvq0asl part_0);
extern void write_0_syn1lfpjv(X60Qt_0_IArefSX46ileX4fbjX2e0X2esyn1lfpjv_fil5gtkhy* f_6, string_0_sysvq0asl s_0);
extern X60Qt_0_IArefSX46ileX4fbjX2e0X2esyn1lfpjv_fil5gtkhy* stdout_0_syn1lfpjv;
extern void write_7_syn1lfpjv(X60Qt_0_IArefSX46ileX4fbjX2e0X2esyn1lfpjv_fil5gtkhy* f_13, NC8 c_0);
extern void eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1(RefArray_0_ref3e1grm1* dest_0);
static inline openArray_0_Ig73pnk_alg6wab0a toOpenArray_1_I6b60gk1_con0ljxz8(seq_0_Ixdx2fh1_alg6wab0a* s_84);
static inline NI64 len_6_Igv2wyu1_con0ljxz8(openArray_0_Ig73pnk_alg6wab0a a_73);
extern string_0_sysvq0asl ampQ_3_sysvq0asl(string_0_sysvq0asl a_72, string_0_sysvq0asl b_22);
extern string_0_sysvq0asl dollarQ_6_Iubkifn_braz3ue8c(NI64 x_9);
extern void* alloc_1_sysvq0asl(NI64 size_32);
extern LongString_0_sysvq0asl const strlit_0_I17883998204239970631_alg6wab0a;
extern X60Qt_0_IAiS64ZSEAnimcallZAfalseZAR17_sysvq0asl oomHandler_0_sysvq0asl;
static inline NB8 arcDec_0_sysvq0asl(NI64* memLoc_1);
extern void eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1(Array_Obj_0_dis5o5k5u1 dest_0);
extern void deallocFixed_0_sysvq0asl(void* p_30);
static inline void arcInc_0_sysvq0asl(NI64* memLoc_0);
extern N_NOINLINE void X60Qini_0_sysvq0asl(void);
extern N_NOINLINE void X60Qini_0_syn1lfpjv(void);
extern N_NOINLINE void X60Qini_0_vfsc9jn7(void);
extern N_NOINLINE void X60Qini_0_nifrvbbuv(void);
extern N_NOINLINE void X60Qini_0_nim09iemr(void);
extern NI64 allocatedSize_0_sysvq0asl(void* p_29);
static inline NI64 recalcCap_0_sysvq0asl(NI64 oldCap_0, NI64 addedElements_0);
extern void* realloc_1_sysvq0asl(void* p_27, NI64 size_34);
static inline void seqFenceExit_0_sysvq0asl(NB8 fenced_0);
LongString_0_sysvq0asl const strlit_0_I2367019411392870144_tesxqvftp = {
  .fullLen_0 = IL64(21), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "formulas in 32 bits: "}
;
LongString_0_sysvq0asl const strlit_0_I18211585425588838305_tesxqvftp = {
  .fullLen_0 = IL64(13), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " away at most"}
;
NB8 X60QiniGuard_0_tesxqvftp;
Values_0_val65rcmq1 toValues_0_tesxqvftp(RefArray_0_ref3e1grm1* a_0, NB8* ok_0){
  Values_0_val65rcmq1 result_0;
  eQwasmovedQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&result_0));
  DType_0_dtyez3dct1 X60Qx_0 = dtypeNamed_0_dtyez3dct1((*a_0).dtype_0, ok_0);
  result_0 = emptyValues_0_val65rcmq1(X60Qx_0, (*a_0).shape_0);
  seq_0_Izimvvd1_ans73xenm* X60Qlhs_0 = (&result_0.f_0);
  eQdestroy_1_Ittbaxj1_ans73xenm((*X60Qlhs_0));
  seq_0_Izimvvd1_ans73xenm X60Qxc_0 = eQdup_1_Imfj8kj_ans73xenm((*a_0).f_0);
  (*X60Qlhs_0) = X60Qxc_0;
  seq_0_Iotb7mc_alg6wab0a* X60Qlhs_1 = (&result_0.i_0);
  eQdestroy_1_Iez2nr5_alg6wab0a((*X60Qlhs_1));
  seq_0_Iotb7mc_alg6wab0a X60Qxc_1 = eQdup_1_Is27omc_alg6wab0a((*a_0).i_0);
  (*X60Qlhs_1) = X60Qxc_1;
  seq_0_Ijmiee61_con0ljxz8* X60Qlhs_2 = (&result_0.u_0);
  eQdestroy_1_Ic8bbvt1_con0ljxz8((*X60Qlhs_2));
  seq_0_Ijmiee61_con0ljxz8 X60Qxc_2 = eQdup_1_Iwccgs4_con0ljxz8((*a_0).u_0);
  (*X60Qlhs_2) = X60Qxc_2;
  return result_0;}
RefArray_0_ref3e1grm1 toRef_0_tesxqvftp(Values_0_val65rcmq1* v_0){
  RefArray_0_ref3e1grm1 result_1;
  eQwasmovedQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&result_1));
  string_0_sysvq0asl X60Qx_1 = name_0_dtyez3dct1((*v_0).dtype_0);
  string_0_sysvq0asl X60Qtmp_3 = X60Qx_1;
  seq_0_Iotb7mc_alg6wab0a X60Qxc_3 = eQdup_1_Is27omc_alg6wab0a((*v_0).shape_0);
  seq_0_Izimvvd1_ans73xenm X60Qxc_4 = eQdup_1_Imfj8kj_ans73xenm((*v_0).f_0);
  seq_0_Iotb7mc_alg6wab0a X60Qxc_5 = eQdup_1_Is27omc_alg6wab0a((*v_0).i_0);
  seq_0_Ijmiee61_con0ljxz8 X60Qxc_6 = eQdup_1_Iwccgs4_con0ljxz8((*v_0).u_0);
  result_1 = (RefArray_0_ref3e1grm1){
    .dtype_0 = X60Qtmp_3, .shape_0 = X60Qxc_3, .f_0 = X60Qxc_4, .i_0 = X60Qxc_5, .u_0 = X60Qxc_6}
  ;
  return result_1;}
NB8 waits_0_tesxqvftp(string_0_sysvq0asl name_0){
  NB8 result_2;
  result_2 = NIM_FALSE;
  openArray_0_Ihfaw761_con0ljxz8 X60Qx_2;
  {
    {
      if  (((NI64)(((NI64)(((NI64)((NI64)IL64(0))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
        {
          X60Qx_2 = (openArray_0_Ihfaw761_con0ljxz8){
            .a_0 = NIM_NIL, .len_0 = IL64(0)}
          ;}}
      else {
        {
          X60Qx_2 = (openArray_0_Ihfaw761_con0ljxz8){
            .a_0 = ((X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5*)(&(*(&notYet_0_for7lxic31)))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(0))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
          ;}}
      ;
      returnLabelX60Qh_3: ;}}
  {
    NI64 X60Qii_0 = IL64(0);
    NI64 X60Qii_1;
    {
      {
        X60Qii_1 = X60Qx_2.len_0;
        returnLabelX60Qh_6: ;}}
    if  (X60Qii_0 < X60Qii_1) {
      while  (NIM_TRUE) {
        {
          X60Qt_0_IAtupleSstringX2e0X2esysvq0aslSR6_ask5c81m5* X60Qii_2;
          {
            {
              X60Qii_2 = (&X60Qx_2.a_0[X60Qii_0]);
              returnLabelX60Qh_10: ;}}
          {
            NB8 X60Qii_4 = eqQ_21_sysvq0asl((*X60Qii_2).fld_0, name_0);
            if  (X60Qii_4) {
              {
                result_2 = NIM_TRUE;}}
            ;}
          X60Qii_0 = ((NI64)(X60Qii_0 + IL64(1)));}
        {
          {
            X60Qii_1 = X60Qx_2.len_0;
            returnLabelX60Qh_13: ;}}
        if (!(X60Qii_0 < X60Qii_1)) break;}}
    ;
    X60Qii_3: ;}
  XC2QXB4Qlx_1: ;
  return result_2;}
ErrorCode_0_sysvq0asl main_0_tesxqvftp(void){
  RefFile_0_ref3e1grm1 file_0 = parseReference_0_ref3e1grm1(formulaCases_0_fora5p9u11);
  NI64 X60Qx_4 = len_3_Ixq6taz_alg6wab0a(file_0.problems_0);
  if  ((!(X60Qx_4 == IL64(0)))) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  NI64 written_0 = IL64(0);
  NI64 waiting_0 = IL64(0);
  NF64 farthest_0 = 0.0;
  NF64 halfFarthest_0 = 0.0;
  NI64 halves_0 = IL64(0);
  openArray_0_Is78vjs1_con0ljxz8 X60Qx_5 = toOpenArray_1_I95j6tz_con0ljxz8((&file_0.cases_0));
  {
    NI64 X60Qii_5 = IL64(0);
    NI64 X60Qii_6 = len_6_Ijtdt35_con0ljxz8(X60Qx_5);
    if  (X60Qii_5 < X60Qii_6) {
      while  (NIM_TRUE) {
        {
          RefCase_0_ref3e1grm1* X60Qii_7 = getQ_11_Iq4ir5q1X60Qbody_0_tesxqvftp(X60Qx_5, X60Qii_5);
          {
            NB8 X60Qii_9 = NIM_TRUE;
            {
              Backend_0_dis5o5k5u1 X60Qii_79 = IL64(0);
              while  (NIM_TRUE) {
                {
                  {
                    {
                      NB8 X60Qii_81 = writes_0_for7lxic31((*X60Qii_7).label_0);
                      if  ((!X60Qii_81)) {
                        {
                          goto X60Qii_83;}}
                      ;
                      {
                        NB8 X60Qii_82 = has_0_bachjlq201(X60Qii_79, IL64(1));
                        if  (X60Qii_82) {
                          {
                            goto X60Qii_83;}}
                        ;}
                      goto X60Qii_147;}
                    X60Qii_83: ;
                    {
                      NB8 X60Qii_84 = held_0_defnmf4di(IL64(10), X60Qii_79);
                      if  (X60Qii_84) {
                        {
                          goto X60Qii_86;}}
                      ;
                      {
                        NB8 X60Qii_85 = eqQ_21_sysvq0asl((*X60Qii_7).label_0, (string_0_sysvq0asl){
                          .bytes_0 = 8390039174999076615ull, .more_0 = NIM_NIL}
                        );
                        if  ((!X60Qii_85)) {
                          {
                            goto X60Qii_86;}}
                        ;}
                      goto X60Qii_147;}
                    X60Qii_86: ;
                    {
                      NB8 X60Qii_87 = held_0_defnmf4di(IL64(11), X60Qii_79);
                      if  (X60Qii_87) {
                        {
                          goto X60Qii_92;}}
                      ;
                      {
                        NB8 X60Qii_88 = eqQ_21_sysvq0asl((*X60Qii_7).label_0, (string_0_sysvq0asl){
                          .bytes_0 = 8314049727682276606ull, .more_0 = (&strlit_0_I16579561696852965149_ask5c81m5)}
                        );
                        if  (X60Qii_88) {
                          {
                            goto X60Qii_91;}}
                        ;}
                      {
                        NB8 X60Qii_89 = eqQ_21_sysvq0asl((*X60Qii_7).label_0, (string_0_sysvq0asl){
                          .bytes_0 = 8011186256084955902ull, .more_0 = (&strlit_0_I14405336538099958516_ask5c81m5)}
                        );
                        if  (X60Qii_89) {
                          {
                            goto X60Qii_91;}}
                        ;}
                      {
                        NB8 X60Qii_90 = eqQ_21_sysvq0asl((*X60Qii_7).label_0, (string_0_sysvq0asl){
                          .bytes_0 = 8243110633288984318ull, .more_0 = (&strlit_0_I177949459607885851_ask5c81m5)}
                        );
                        if  ((!X60Qii_90)) {
                          {
                            goto X60Qii_92;}}
                        ;}
                      X60Qii_91: ;
                      goto X60Qii_147;}
                    X60Qii_92: ;
                    NB8 X60Qii_93 = NIM_TRUE;
                    NB8 X60Qii_94 = NIM_TRUE;
                    openArray_0_I3bzrjr1_ans73xenm X60Qii_95 = toOpenArray_1_I66pqs6_ans73xenm((&(*X60Qii_7).args_0));
                    {
                      NI64 X60Qii_148 = IL64(0);
                      NI64 X60Qii_149 = len_6_Iix9xc91_ans73xenm(X60Qii_95);
                      if  (X60Qii_148 < X60Qii_149) {
                        while  (NIM_TRUE) {
                          {
                            RefArg_0_ref3e1grm1* X60Qii_150 = getQ_11_I668hfhX60Qbody_0_tesxqvftp(X60Qii_95, X60Qii_148);
                            {
                              NB8 X60Qii_152;
                              if  (X60Qii_94) {
                                {
                                  DType_0_dtyez3dct1 X60Qii_153 = dtypeNamed_0_dtyez3dct1((*X60Qii_150).arr_0.dtype_0, (&X60Qii_93));
                                  DType_0_dtyez3dct1 X60Qii_154 = fitted_0_defnmf4di(X60Qii_153, X60Qii_79);
                                  NB8 X60Qii_155 = held_0_defnmf4di(X60Qii_154, X60Qii_79);
                                  X60Qii_152 = X60Qii_155;}}
                              else {
                                {
                                  X60Qii_152 = NIM_FALSE;}}
                              ;
                              X60Qii_94 = X60Qii_152;}
                            X60Qii_148 = ((NI64)(X60Qii_148 + IL64(1)));}
                          X60Qii_149 = len_6_Iix9xc91_ans73xenm(X60Qii_95);
                          if (!(X60Qii_148 < X60Qii_149)) break;}}
                      ;
                      X60Qii_151: ;}
                    X60Qii_101: ;
                    if  ((!X60Qii_94)) {
                      {
                        goto X60Qii_147;}}
                    ;
                    seq_0_I2o7qlg1_ans73xenm X60Qii_102 = newSeqUninit_0_I0qr8ziX60Qbody_0_tesxqvftp(IL64(0));
                    openArray_0_I3bzrjr1_ans73xenm X60Qii_103 = toOpenArray_1_I66pqs6_ans73xenm((&(*X60Qii_7).args_0));
                    {
                      NI64 X60Qii_156 = IL64(0);
                      NI64 X60Qii_157 = len_6_Iix9xc91_ans73xenm(X60Qii_103);
                      if  (X60Qii_156 < X60Qii_157) {
                        while  (NIM_TRUE) {
                          {
                            RefArg_0_ref3e1grm1* X60Qii_158 = getQ_11_I668hfhX60Qbody_0_tesxqvftp(X60Qii_103, X60Qii_156);
                            {
                              Values_0_val65rcmq1 X60Qii_160 = toValues_0_tesxqvftp((&(*X60Qii_158).arr_0), (&X60Qii_93));
                              ErrorCode_0_sysvq0asl X60QcanRaise_0 = settled_0_defnmf4di((&X60Qii_160), X60Qii_79);
                              if  (X60QcanRaise_0) {
                                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_0 = exc_0_sysvq0asl;
                                exc_0_sysvq0asl = NIM_NIL;
                                eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&X60Qii_160));
                                eQdestroy_1_Iqer3mv1_ans73xenm(X60Qii_102);
                                eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
                                exc_0_sysvq0asl = X60QexitExc_0;
                                return X60QcanRaise_0;}
                              ;
                              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_161 = asarray_0_bachjlq201((&X60Qii_160), X60Qii_79);
                              if  (X60Qii_161.fld_0) {
                                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_1 = exc_0_sysvq0asl;
                                exc_0_sysvq0asl = NIM_NIL;
                                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesxqvftp(X60Qii_161);
                                eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&X60Qii_160));
                                eQdestroy_1_Iqer3mv1_ans73xenm(X60Qii_102);
                                eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
                                exc_0_sysvq0asl = X60QexitExc_1;
                                return X60Qii_161.fld_0;}
                              ;
                              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_4 = X60Qii_161.fld_1;
                              eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesxqvftp((&X60Qii_161.fld_1));
                              add_0_I4rzua9_ask8eew22((&X60Qii_102), X60Qtmp_4);
                              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesxqvftp(X60Qii_161);
                              eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&X60Qii_160));}
                            X60Qii_156 = ((NI64)(X60Qii_156 + IL64(1)));}
                          X60Qii_157 = len_6_Iix9xc91_ans73xenm(X60Qii_103);
                          if (!(X60Qii_156 < X60Qii_157)) break;}}
                      ;
                      X60Qii_159: ;}
                    X60Qii_107: ;
                    if  ((!X60Qii_93)) {
                      {
                        failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
                          .bytes_0 = 0ull, .more_0 = NIM_NIL}
                        );}}
                    ;
                    NB8 X60Qii_108 = NIM_FALSE;
                    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_109 = compute_0_for7lxic31((*X60Qii_7).label_0, X60Qii_102, (&X60Qii_108));
                    if  (X60Qii_109.fld_0) {
                      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_2 = exc_0_sysvq0asl;
                      exc_0_sysvq0asl = NIM_NIL;
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesxqvftp(X60Qii_109);
                      eQdestroy_1_Iqer3mv1_ans73xenm(X60Qii_102);
                      eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
                      exc_0_sysvq0asl = X60QexitExc_2;
                      return X60Qii_109.fld_0;}
                    ;
                    {
                      if  ((!X60Qii_108)) {
                        {
                          goto X60Qii_127;}}
                      ;
                      {
                        NB8 X60Qii_110 = held_0_defnmf4di(IL64(10), X60Qii_79);
                        if  (X60Qii_110) {
                          {
                            goto X60Qii_127;}}
                        ;}
                      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm X60Qii_111 = values_1_bachjlq201(X60Qii_109.fld_1);
                      if  (X60Qii_111.fld_0) {
                        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_3 = exc_0_sysvq0asl;
                        exc_0_sysvq0asl = NIM_NIL;
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tesxqvftp((&X60Qii_111));
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesxqvftp(X60Qii_109);
                        eQdestroy_1_Iqer3mv1_ans73xenm(X60Qii_102);
                        eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
                        exc_0_sysvq0asl = X60QexitExc_3;
                        return X60Qii_111.fld_0;}
                      ;
                      RefArray_0_ref3e1grm1 X60Qii_112 = toRef_0_tesxqvftp((&X60Qii_111.fld_1));
                      DType_0_dtyez3dct1 X60Qii_113 = dtypeNamed_0_dtyez3dct1((*X60Qii_7).expected_0.dtype_0, (&X60Qii_93));
                      DType_0_dtyez3dct1 X60Qii_114 = fitted_0_defnmf4di(X60Qii_113, X60Qii_79);
                      string_0_sysvq0asl X60Qii_115 = name_0_dtyez3dct1(X60Qii_114);
                      NB8 X60Qii_116 = eqQ_21_sysvq0asl(X60Qii_115, X60Qii_112.dtype_0);
                      if  ((!X60Qii_116)) {
                        {
                          failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
                            .bytes_0 = 0ull, .more_0 = NIM_NIL}
                          );}}
                      ;
                      string_0_sysvq0asl* X60Qlhs_5 = (&X60Qii_112.dtype_0);
                      nimStrDestroy((*X60Qlhs_5));
                      string_0_sysvq0asl X60Qxc_7 = nimStrDup((*X60Qii_7).expected_0.dtype_0);
                      (*X60Qlhs_5) = X60Qxc_7;
                      NF64 X60Qii_117;
                      NB8 X60Qii_118 = isFloatDtype_0_ref3e1grm1(X60Qii_112.dtype_0);
                      if  (X60Qii_118) {
                        {
                          NF64 X60Qii_119 = apart_0_ref3e1grm1((&X60Qii_112), (&(*X60Qii_7).expected_0));
                          X60Qii_117 = X60Qii_119;}}
                      else {
                        {
                          Verdict_0_ref3e1grm1 X60Qii_120 = compare_0_ref3e1grm1((&(*X60Qii_7)), (&X60Qii_112));
                          X60Qii_117 = ((NF64)(!X60Qii_120.ok_0));
                          eQdestroyQ_SX56erdictX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_120));}}
                      ;
                      NF64 X60Qii_121 = X60Qii_117;
                      if  (NIM_FALSE) {
                        {
                          string_0_sysvq0asl X60Qii_122 = nimStrDup((*X60Qii_7).label_0);
                          string_0_sysvq0asl X60Qii_123 = dollarQ_8_sysvq0asl(X60Qii_121);
                          NI64 X60Qii_124 = len_4_sysvq0asl(X60Qii_122);
                          NI64 X60Qii_125 = len_4_sysvq0asl(X60Qii_123);
                          string_0_sysvq0asl X60Qii_126 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qii_124 + X60Qii_125)) + IL64(1))));
                          add_2_sysvq0asl((&X60Qii_126), X60Qii_122);
                          add_2_sysvq0asl((&X60Qii_126), (string_0_sysvq0asl){
                            .bytes_0 = 8193ull, .more_0 = NIM_NIL}
                          );
                          add_2_sysvq0asl((&X60Qii_126), X60Qii_123);
                          write_0_syn1lfpjv(stdout_0_syn1lfpjv, X60Qii_126);
                          write_7_syn1lfpjv(stdout_0_syn1lfpjv, (NC8)'\012');
                          nimStrDestroy(X60Qii_126);
                          nimStrDestroy(X60Qii_123);
                          nimStrDestroy(X60Qii_122);}}
                      ;
                      halves_0 = ((NI64)(halves_0 + IL64(1)));
                      if  (halfFarthest_0 < X60Qii_121) {
                        {
                          halfFarthest_0 = X60Qii_121;}}
                      ;
                      nimStrDestroy(X60Qii_115);
                      eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_112));
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tesxqvftp((&X60Qii_111));}
                    goto X60Qii_146;
                    X60Qii_127: ;
                    {
                      if  ((!X60Qii_108)) {
                        {
                          goto X60Qii_144;}}
                      ;
                      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm X60Qii_128 = values_1_bachjlq201(X60Qii_109.fld_1);
                      if  (X60Qii_128.fld_0) {
                        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_4 = exc_0_sysvq0asl;
                        exc_0_sysvq0asl = NIM_NIL;
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tesxqvftp((&X60Qii_128));
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesxqvftp(X60Qii_109);
                        eQdestroy_1_Iqer3mv1_ans73xenm(X60Qii_102);
                        eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
                        exc_0_sysvq0asl = X60QexitExc_4;
                        return X60Qii_128.fld_0;}
                      ;
                      RefArray_0_ref3e1grm1 X60Qii_129 = toRef_0_tesxqvftp((&X60Qii_128.fld_1));
                      Verdict_0_ref3e1grm1 X60Qii_130 = compare_0_ref3e1grm1((&(*X60Qii_7)), (&X60Qii_129));
                      if  ((!X60Qii_130.ok_0)) {
                        {
                          openArray_0_Ig73pnk_alg6wab0a X60Qii_131 = toOpenArray_1_I6b60gk1_con0ljxz8((&X60Qii_130.messages_0));
                          {
                            NI64 X60Qii_162 = IL64(0);
                            NI64 X60Qii_163 = len_6_Igv2wyu1_con0ljxz8(X60Qii_131);
                            if  (X60Qii_162 < X60Qii_163) {
                              while  (NIM_TRUE) {
                                {
                                  string_0_sysvq0asl* X60Qii_164 = getQ_11_IggvztrX60Qbody_0_tesxqvftp(X60Qii_131, X60Qii_162);
                                  {
                                    string_0_sysvq0asl X60Qii_166 = ampQ_3_sysvq0asl((string_0_sysvq0asl){
                                      .bytes_0 = 9097699891758342ull, .more_0 = NIM_NIL}
                                    , (*X60Qii_164));
                                    write_0_syn1lfpjv(stdout_0_syn1lfpjv, X60Qii_166);
                                    write_7_syn1lfpjv(stdout_0_syn1lfpjv, (NC8)'\012');
                                    nimStrDestroy(X60Qii_166);}
                                  X60Qii_162 = ((NI64)(X60Qii_162 + IL64(1)));}
                                X60Qii_163 = len_6_Igv2wyu1_con0ljxz8(X60Qii_131);
                                if (!(X60Qii_162 < X60Qii_163)) break;}}
                            ;
                            X60Qii_165: ;}
                          X60Qii_134: ;}}
                      ;
                      if  ((!NIM_FALSE)) {
                        goto X60Qii_142;}
                      ;
                      X60Qii_135: ;
                      if  ((!X60Qii_9)) {
                        goto X60Qii_142;}
                      ;
                      X60Qii_136: ;
                      {
                        string_0_sysvq0asl X60Qii_137 = nimStrDup((*X60Qii_7).label_0);
                        string_0_sysvq0asl X60Qii_138 = dollarQ_8_sysvq0asl(X60Qii_130.maxUlp_0);
                        NI64 X60Qii_139 = len_4_sysvq0asl(X60Qii_137);
                        NI64 X60Qii_140 = len_4_sysvq0asl(X60Qii_138);
                        string_0_sysvq0asl X60Qii_141 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qii_139 + X60Qii_140)) + IL64(1))));
                        add_2_sysvq0asl((&X60Qii_141), X60Qii_137);
                        add_2_sysvq0asl((&X60Qii_141), (string_0_sysvq0asl){
                          .bytes_0 = 8193ull, .more_0 = NIM_NIL}
                        );
                        add_2_sysvq0asl((&X60Qii_141), X60Qii_138);
                        write_0_syn1lfpjv(stdout_0_syn1lfpjv, X60Qii_141);
                        write_7_syn1lfpjv(stdout_0_syn1lfpjv, (NC8)'\012');
                        nimStrDestroy(X60Qii_141);
                        nimStrDestroy(X60Qii_138);
                        nimStrDestroy(X60Qii_137);}
                      X60Qii_142: ;
                      if  ((!X60Qii_130.ok_0)) {
                        {
                          failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
                            .bytes_0 = 0ull, .more_0 = NIM_NIL}
                          );}}
                      ;
                      if  (farthest_0 < X60Qii_130.maxUlp_0) {
                        {
                          farthest_0 = X60Qii_130.maxUlp_0;}}
                      ;
                      NB8 X60Qii_143 = waits_0_tesxqvftp((*X60Qii_7).label_0);
                      if  ((!(!X60Qii_143))) {
                        {
                          failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
                            .bytes_0 = 0ull, .more_0 = NIM_NIL}
                          );}}
                      ;
                      if  (X60Qii_9) {
                        {
                          written_0 = ((NI64)(written_0 + IL64(1)));}}
                      ;
                      eQdestroyQ_SX56erdictX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_130));
                      eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_129));
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tesxqvftp((&X60Qii_128));}
                    goto X60Qii_146;
                    X60Qii_144: ;
                    {
                      NB8 X60Qii_145 = waits_0_tesxqvftp((*X60Qii_7).label_0);
                      if  ((!X60Qii_145)) {
                        {
                          failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
                            .bytes_0 = 0ull, .more_0 = NIM_NIL}
                          );}}
                      ;
                      if  (X60Qii_9) {
                        {
                          waiting_0 = ((NI64)(waiting_0 + IL64(1)));}}
                      ;}
                    X60Qii_146: ;
                    X60Qii_9 = NIM_FALSE;
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesxqvftp(X60Qii_109);
                    eQdestroy_1_Iqer3mv1_ans73xenm(X60Qii_102);}
                  X60Qii_147: ;}
                if  (X60Qii_79 == IL64(2)) {
                  {
                    goto X60Qii_80;}}
                ;
                X60Qii_79 = ((Backend_0_dis5o5k5u1)(X60Qii_79 + ((Backend_0_dis5o5k5u1)IL64(1))));}
              X60Qii_80: ;}
            X60Qii_78: ;}
          X60Qii_5 = ((NI64)(X60Qii_5 + IL64(1)));}
        X60Qii_6 = len_6_Ijtdt35_con0ljxz8(X60Qx_5);
        if (!(X60Qii_5 < X60Qii_6)) break;}}
    ;
    X60Qii_8: ;}
  XC2QXB4Qlx_1: ;
  if  (IL64(0) < halves_0) {
    {
      string_0_sysvq0asl X60Qdc_7 = dollarQ_6_Iubkifn_braz3ue8c(halves_0);
      string_0_sysvq0asl X60Qdc_8 = dollarQ_8_sysvq0asl(halfFarthest_0);
      NI64 X60Qx_48 = len_4_sysvq0asl(X60Qdc_7);
      NI64 X60Qx_49 = len_4_sysvq0asl(X60Qdc_8);
      string_0_sysvq0asl X60Qdc_9 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qx_48 + X60Qx_49)) + IL64(36))));
      add_2_sysvq0asl((&X60Qdc_9), (string_0_sysvq0asl){
        .bytes_0 = 7020115032095549182ull, .more_0 = (&strlit_0_I2367019411392870144_tesxqvftp)}
      );
      add_2_sysvq0asl((&X60Qdc_9), X60Qdc_7);
      add_2_sysvq0asl((&X60Qdc_9), (string_0_sysvq0asl){
        .bytes_0 = 2108418ull, .more_0 = NIM_NIL}
      );
      add_2_sysvq0asl((&X60Qdc_9), X60Qdc_8);
      add_2_sysvq0asl((&X60Qdc_9), (string_0_sysvq0asl){
        .bytes_0 = 6998727280455393534ull, .more_0 = (&strlit_0_I18211585425588838305_tesxqvftp)}
      );
      write_0_syn1lfpjv(stdout_0_syn1lfpjv, X60Qdc_9);
      write_7_syn1lfpjv(stdout_0_syn1lfpjv, (NC8)'\012');
      nimStrDestroy(X60Qdc_9);
      nimStrDestroy(X60Qdc_8);
      nimStrDestroy(X60Qdc_7);}}
  ;
  if  ((!(halfFarthest_0 < 0.000001))) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  if  ((!(written_0 == IL64(56)))) {
    goto XC2QXB4Qct_14;}
  ;
  XC2QXB4Qcz_17: ;
  if  ((!(waiting_0 == IL64(1)))) {
    goto XC2QXB4Qct_14;}
  ;
  XC2QXB4Qcz_16: ;
  if  (((NI64)(((NI64)(((NI64)((NI64)IL64(0))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == waiting_0) {
    goto XC2QXB4Qce_15;}
  ;
  XC2QXB4Qct_14: ;
  {
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );}
  XC2QXB4Qce_15: ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_5 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_SX52efX46ileX2e0X2eref3e1grm1_0_ref3e1grm1((&file_0));
  exc_0_sysvq0asl = X60QexitExc_5;
  return IL64(0);}
static inline seq_0_I2o7qlg1_ans73xenm newSeqUninit_0_I0qr8ziX60Qbody_0_tesxqvftp(NI64 sizeX60Qb_1){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_I2o7qlg1_ans73xenm result_25;
  if  (sizeX60Qb_1 == IL64(0)) {
    result_25 = (seq_0_I2o7qlg1_ans73xenm){
      .len_0 = sizeX60Qb_1, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_0;
    {
      {
        NI64 X60QconstRefTempX60Qh_22;
        LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qb_1, sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*), &X60QconstRefTempX60Qh_22);
        memSize_0 = X60QconstRefTempX60Qh_22;
        if  (LENGC_OVF_) {
          goto XC2QXB4QctX60Qh_24;}
        ;
        XC2QXB4QczX60Qh_23: ;
        if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qb_1))) {
          goto XC2QXB4QceX60Qh_25;}
        ;
        XC2QXB4QctX60Qh_24: ;
        {
          memSize_0 = ((NI64)IL64(9223372036854775807));}
        XC2QXB4QceX60Qh_25: ;
        returnLabelX60Qh_26: ;}}
    void* X60Qx_59 = alloc_1_sysvq0asl(memSize_0);
    result_25 = (seq_0_I2o7qlg1_ans73xenm){
      .len_0 = sizeX60Qb_1, .data_0 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm**)X60Qx_59)}
    ;
    if  ((!(result_25.data_0 == NIM_NIL))) {
      string_0_sysvq0asl X60Qx_60 = (string_0_sysvq0asl){
        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
      ;}
    else {
      result_25.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_0);}
    ;}
  ;
  return result_25;}
static inline RefCase_0_ref3e1grm1* getQ_11_Iq4ir5q1X60Qbody_0_tesxqvftp(openArray_0_Is78vjs1_con0ljxz8 xX60Qb_9, NI64 idxX60Qb_5){
  RefCase_0_ref3e1grm1* result_42;
  result_42 = (&xX60Qb_9.a_0[idxX60Qb_5]);
  return result_42;}
static inline RefArg_0_ref3e1grm1* getQ_11_I668hfhX60Qbody_0_tesxqvftp(openArray_0_I3bzrjr1_ans73xenm xX60Qb_10, NI64 idxX60Qb_6){
  RefArg_0_ref3e1grm1* result_50;
  result_50 = (&xX60Qb_10.a_0[idxX60Qb_6]);
  return result_50;}
static inline string_0_sysvq0asl* getQ_11_IggvztrX60Qbody_0_tesxqvftp(openArray_0_Ig73pnk_alg6wab0a xX60Qb_11, NI64 idxX60Qb_7){
  string_0_sysvq0asl* result_59;
  result_59 = (&xX60Qb_11.a_0[idxX60Qb_7]);
  return result_59;}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesxqvftp(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_249 = dest_0.fld_1;
    {
      if  (destX60Qh_249) {
        NB8 X60QxX60Qh_250 = arcDec_0_sysvq0asl((&(*destX60Qh_249).r_00));
        if  (X60QxX60Qh_250) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_249).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_249);}
        ;}
      ;
      returnLabelX60Qh_251: ;}}}
void eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tesxqvftp(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** dest_0){
  (*dest_0) = NIM_NIL;}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tesxqvftp(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm* dest_0){
  eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*dest_0).fld_1));}
void eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesxqvftp(X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* dest_0){
  if  (dest_0) {
    NB8 X60Qx_0 = arcDec_0_sysvq0asl((&(*dest_0).r_00));
    if  (X60Qx_0) {
      Exception_0_sysvq0asl* X60QvtableTemp_0 = (&(*dest_0).d_00);
      ((X60Qt_0_ISX45xceptionX2e0X2esysvq0aslSEAnimcallZAfalseZAR39_ask8eew22)(*(*X60QvtableTemp_0).Q.vt_00).mt_0[IL64(0)])((&(*X60QvtableTemp_0)));
      deallocFixed_0_sysvq0asl(dest_0);}
    ;}
  ;}
X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesxqvftp(X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* src_0){
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* dest_0;
  if  (src_0) {
    arcInc_0_sysvq0asl((&(*src_0).r_00));}
  ;
  dest_0 = src_0;
  return dest_0;}
N_NOINLINE void X60Qini_0_tesxqvftp(void){
  if (X60QiniGuard_0_tesxqvftp){
    return;}
  X60QiniGuard_0_tesxqvftp = NIM_TRUE;
  X60Qini_0_sysvq0asl();
  X60Qini_0_syn1lfpjv();
  X60Qini_0_vfsc9jn7();
  X60Qini_0_nifrvbbuv();
  X60Qini_0_nim09iemr();
  ErrorCode_0_sysvq0asl X60Qcode_10;
  {
    {
      ErrorCode_0_sysvq0asl X60QcanRaise_2 = main_0_tesxqvftp();
      if  (X60QcanRaise_2) {
        X60Qcode_10 = X60QcanRaise_2;
        goto X60Qexlab_0;}
      ;}}
  goto X60Qexend_1;
  X60Qexlab_0: ;
  {
    {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_10 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesxqvftp(exc_0_sysvq0asl);
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesxqvftp(exc_0_sysvq0asl);
      exc_0_sysvq0asl = NIM_NIL;
      X60Qt_0_IArefSX41rrayX45rrorX2eX4fbjX2e0X2efaignbvsy1_ask8eew22* e_0 = ((X60Qt_0_IArefSX41rrayX45rrorX2eX4fbjX2e0X2efaignbvsy1_ask8eew22*)X60Qerr_10);
      string_0_sysvq0asl X60Qx_50 = ampQ_3_sysvq0asl((string_0_sysvq0asl){
        .bytes_0 = 9097699891758342ull, .more_0 = NIM_NIL}
      , (*e_0).d_00.Q.msg_0);
      write_0_syn1lfpjv(stdout_0_syn1lfpjv, X60Qx_50);
      write_7_syn1lfpjv(stdout_0_syn1lfpjv, (NC8)'\012');
      if  ((!NIM_FALSE)) {
        {
          failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
            .bytes_0 = 0ull, .more_0 = NIM_NIL}
          );}}
      ;
      nimStrDestroy(X60Qx_50);
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tesxqvftp(X60Qerr_10);}}
  X60Qexend_1: ;}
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
static inline openArray_0_I3bzrjr1_ans73xenm toOpenArray_1_I66pqs6_ans73xenm(seq_0_I0tuylb_ans73xenm* s_6){
  openArray_0_I3bzrjr1_ans73xenm result_20;
  RefArg_0_ref3e1grm1* X60Qx_189;
  {
    {
      X60Qx_189 = (*s_6).data_0;
      returnLabelX60Qh_1156: ;}}
  result_20 = (openArray_0_I3bzrjr1_ans73xenm){
    .a_0 = X60Qx_189, .len_0 = (*s_6).len_0}
  ;
  return result_20;}
static inline NI64 len_6_Iix9xc91_ans73xenm(openArray_0_I3bzrjr1_ans73xenm a_22){
  NI64 result_52;
  result_52 = a_22.len_0;
  return result_52;}
static inline void add_0_I4rzua9_ask8eew22(seq_0_I2o7qlg1_ans73xenm* s_6, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* elem_1){
  NB8 LENGC_OVF_ = NIM_FALSE;
  NB8 fenced_0;
  {
    {
      fenced_0 = NIM_FALSE;
      returnLabelX60Qh_10374: ;}}
  NI64 L_0 = (*s_6).len_0;
  {
    NI64 X60Qx_349;
    {
      seq_0_I2o7qlg1_ans73xenm sX60Qh_10375 = (*s_6);
      {
        if  ((!(sX60Qh_10375.data_0 == NIM_NIL))) {
          {
            NI64 X60QxX60Qh_10378 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_10375.data_0)));
            X60Qx_349 = X60QxX60Qh_10378;}}
        else {
          {
            X60Qx_349 = IL64(0);}}
        ;
        returnLabelX60Qh_10379: ;}}
    if  ((!(X60Qx_349 < ((NI64)(((NI64)(L_0 * sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*))) + sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*)))))) {
      goto X60QL_348;}
    ;
    {
      NB8 X60Qx_350;
      {
        {
          NI64 X60QxX60Qh_10383;
          {
            seq_0_I2o7qlg1_ans73xenm sX60Qh_10390 = (*s_6);
            {
              if  ((!(sX60Qh_10390.data_0 == NIM_NIL))) {
                {
                  NI64 X60QxX60Qh_10393 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_10390.data_0)));
                  X60QxX60Qh_10383 = X60QxX60Qh_10393;}}
              else {
                {
                  X60QxX60Qh_10383 = IL64(0);}}
              ;
              returnLabelX60Qh_10394: ;}}
          NI64 oldCapX60Qh_10384 = ((NI64)_Qlengc_sdiv64(X60QxX60Qh_10383, sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*)));
          NI64 newCapX60Qh_10385 = recalcCap_0_sysvq0asl(oldCapX60Qh_10384, IL64(1));
          NI64 memSizeX60Qh_10386;
          {
            {
              NI64 X60QconstRefTempX60Qh_10397;
              LENGC_OVF_ = __builtin_mul_overflow(newCapX60Qh_10385, sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*), &X60QconstRefTempX60Qh_10397);
              memSizeX60Qh_10386 = X60QconstRefTempX60Qh_10397;
              if  (LENGC_OVF_) {
                goto XC2QXB4QctX60Qh_10399;}
              ;
              XC2QXB4QczX60Qh_10398: ;
              if  ((!(((NI64)IL64(4611686018427387903)) < newCapX60Qh_10385))) {
                goto XC2QXB4QceX60Qh_10400;}
              ;
              XC2QXB4QctX60Qh_10399: ;
              {
                memSizeX60Qh_10386 = ((NI64)IL64(9223372036854775807));}
              XC2QXB4QceX60Qh_10400: ;
              returnLabelX60Qh_10401: ;}}
          void* X60QxX60Qh_10387 = realloc_1_sysvq0asl(((void*)((void*)(*s_6).data_0)), memSizeX60Qh_10386);
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** pX60Qh_10388 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm**)X60QxX60Qh_10387);
          if  (pX60Qh_10388 == NIM_NIL) {
            oomHandler_0_sysvq0asl(memSizeX60Qh_10386);
            X60Qx_350 = NIM_FALSE;}
          else {
            (*s_6).data_0 = pX60Qh_10388;
            X60Qx_350 = NIM_TRUE;}
          ;
          returnLabelX60Qh_10389: ;}}
      if  (X60Qx_350) {
        goto X60QL_348;}
      ;}
    seqFenceExit_0_sysvq0asl(fenced_0);
    {
      {
        if  (elem_1) {
          NB8 X60QxX60Qh_10403 = arcDec_0_sysvq0asl((&(*elem_1).r_00));
          if  (X60QxX60Qh_10403) {
            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*elem_1).d_00);
            deallocFixed_0_sysvq0asl(elem_1);}
          ;}
        ;
        returnLabelX60Qh_10404: ;}}}
  goto X60QL_347;
  X60QL_348: ;
  {
    (*s_6).data_0[L_0] = elem_1;
    NI64* X60Qdesugar_0 = (&(*s_6).len_0);
    (*X60Qdesugar_0) = ((NI64)((*X60Qdesugar_0) + IL64(1)));
    seqFenceExit_0_sysvq0asl(fenced_0);}
  X60QL_347: ;}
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
