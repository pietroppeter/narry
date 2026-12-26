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
typedef struct Index_0_braz3ue8c Index_0_braz3ue8c;
typedef struct X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm;
typedef struct X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1 X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1;
typedef struct X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1;
typedef struct Rtti_0_sysvq0asl Rtti_0_sysvq0asl;
typedef struct LongString_0_sysvq0asl LongString_0_sysvq0asl;
typedef struct Exception_0_sysvq0asl Exception_0_sysvq0asl;
typedef struct ArrayError_Obj_0_faignbvsy1 ArrayError_Obj_0_faignbvsy1;
typedef struct X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs;
typedef struct X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1;
typedef struct Reading_0_tap0nnptj1 Reading_0_tap0nnptj1;
typedef struct seq_0_Izimvvd1_ans73xenm{
  NI64 len_0;
  NF64* data_0;}
seq_0_Izimvvd1_ans73xenm;
typedef struct openArray_0_I8jqt5c1_ask5c81m5{
  NF64* a_0;
  NI64 len_0;}
openArray_0_I8jqt5c1_ask5c81m5;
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
typedef struct openArray_0_Io5vg5v1_con0ljxz8{
  DType_0_dtyez3dct1* a_0;
  NI64 len_0;}
openArray_0_Io5vg5v1_con0ljxz8;
typedef struct HSlice_0_I6e0t4q1_ans73xenm{
  NI64 a_0;
  NI64 b_0;}
HSlice_0_I6e0t4q1_ans73xenm;
typedef struct openArray_0_Iud7g38_ans73xenm{
  Index_0_braz3ue8c* a_0;
  NI64 len_0;}
openArray_0_Iud7g38_ans73xenm;
typedef struct seq_0_Iotb7mc_alg6wab0a{
  NI64 len_0;
  NI64* data_0;}
seq_0_Iotb7mc_alg6wab0a;
typedef struct openArray_0_Ij9i6zj_alg6wab0a{
  NI64* a_0;
  NI64 len_0;}
openArray_0_Ij9i6zj_alg6wab0a;
typedef struct openArray_0_Ilo3aqy1_ans73xenm{
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** a_0;
  NI64 len_0;}
openArray_0_Ilo3aqy1_ans73xenm;
typedef struct seq_0_I0u83w21_con0ljxz8{
  NI64 len_0;
  DType_0_dtyez3dct1* data_0;}
seq_0_I0u83w21_con0ljxz8;
typedef NU8 Backend_0_dis5o5k5u1;

#define bkCpu_0_dis5o5k5u1 ((NU8)IL64(0))
#define bkTape_0_dis5o5k5u1 ((NU8)IL64(1))
#define bkTally_0_dis5o5k5u1 ((NU8)IL64(2))
typedef struct seq_0_Iyy66dy_limlgyv5e1{
  NI64 len_0;
  Backend_0_dis5o5k5u1* data_0;}
seq_0_Iyy66dy_limlgyv5e1;
typedef struct Complex_0_Ilfacl51_ask5c81m5{
  NF64 re_0;
  NF64 im_0;}
Complex_0_Ilfacl51_ask5c81m5;
typedef struct X60Qt_0_IAarrayAfS64ZS15_tes7h07pm{
  NF64 a[IL64(15)];}
X60Qt_0_IAarrayAfS64ZS15_tes7h07pm;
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
typedef struct X60Qt_0_IAarraySX44X54ypeX2e0X2edtyez3dct1S2_dtyez3dct1{
  DType_0_dtyez3dct1 a[IL64(2)];}
X60Qt_0_IAarraySX44X54ypeX2e0X2edtyez3dct1S2_dtyez3dct1;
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
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5{
  ErrorCode_0_sysvq0asl fld_0;
  NI64 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5;
typedef struct X60Qt_0_IAarrayAiS64ZS4_tap0nnptj1{
  NI64 a[IL64(4)];}
X60Qt_0_IAarrayAiS64ZS4_tap0nnptj1;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22{
  ErrorCode_0_sysvq0asl fld_0;
  NB8 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22;
typedef struct FloatInfo_0_limlgyv5e1{
  DType_0_dtyez3dct1 dtype_0;
  NI64 bits_0;
  NF64 eps_0;
  NF64 max_0;
  NF64 min_0;
  NF64 smallestNormal_0;}
FloatInfo_0_limlgyv5e1;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46loatX49nfoX2e0X2elimlgyv5e1_con0ljxz8{
  ErrorCode_0_sysvq0asl fld_0;
  FloatInfo_0_limlgyv5e1 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46loatX49nfoX2e0X2elimlgyv5e1_con0ljxz8;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm{
  ErrorCode_0_sysvq0asl fld_0;
  NF64 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm;
typedef struct Scalar_0_scaaox7jj{
  DType_0_dtyez3dct1 dtype_0;
  NF64 f_0;
  NF64 im_0;
  NI64 i_0;
  NU64 u_0;}
Scalar_0_scaaox7jj;
typedef struct IntInfo_0_limlgyv5e1{
  DType_0_dtyez3dct1 dtype_0;
  NI64 bits_0;
  Scalar_0_scaaox7jj max_0;
  Scalar_0_scaaox7jj min_0;}
IntInfo_0_limlgyv5e1;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ntX49nfoX2e0X2elimlgyv5e1_con0ljxz8{
  ErrorCode_0_sysvq0asl fld_0;
  IntInfo_0_limlgyv5e1 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ntX49nfoX2e0X2elimlgyv5e1_con0ljxz8;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX490u83w21_con0ljxz8{
  ErrorCode_0_sysvq0asl fld_0;
  seq_0_I0u83w21_con0ljxz8 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX490u83w21_con0ljxz8;
typedef struct X60Qt_0_IAarrayAiS64ZS2_ans73xenm{
  NI64 a[IL64(2)];}
X60Qt_0_IAarrayAiS64ZS2_ans73xenm;
typedef struct X60Qt_0_IAarrayAfS64ZS1_ask8eew22{
  NF64 a[IL64(1)];}
X60Qt_0_IAarrayAfS64ZS1_ask8eew22;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44X54ypeX2e0X2edtyez3dct1_cheybldiy1{
  ErrorCode_0_sysvq0asl fld_0;
  DType_0_dtyez3dct1 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44X54ypeX2e0X2edtyez3dct1_cheybldiy1;
typedef struct X60Qt_0_IAarrayAiS64ZS1_ans73xenm{
  NI64 a[IL64(1)];}
X60Qt_0_IAarrayAiS64ZS1_ans73xenm;
typedef struct X60Qt_0_IAarrayArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZS3_elef3abwb1{
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a[IL64(3)];}
X60Qt_0_IAarrayArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZS3_elef3abwb1;
typedef struct X60Qt_0_IAarraySX44X54ypeX2e0X2edtyez3dct1S3_tes7h07pm{
  DType_0_dtyez3dct1 a[IL64(3)];}
X60Qt_0_IAarraySX44X54ypeX2e0X2edtyez3dct1S3_tes7h07pm;
typedef struct X60Qt_0_IAarrayAiS64ZS3_ask8eew22{
  NI64 a[IL64(3)];}
X60Qt_0_IAarrayAiS64ZS3_ask8eew22;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_ask5c81m5{
  ErrorCode_0_sysvq0asl fld_0;
  Index_0_braz3ue8c fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_ask5c81m5;
typedef struct X60Qt_0_IAarrayAiS64ZS8_fol00sf7x1{
  NI64 a[IL64(8)];}
X60Qt_0_IAarrayAiS64ZS8_fol00sf7x1;
typedef struct X60Qt_0_IAarrayAfS64ZS6_ask8eew22{
  NF64 a[IL64(6)];}
X60Qt_0_IAarrayAfS64ZS6_ask8eew22;
typedef struct X60Qt_0_IAarrayAfS64ZS8_fol00sf7x1{
  NF64 a[IL64(8)];}
X60Qt_0_IAarrayAfS64ZS8_fol00sf7x1;
typedef struct X60Qt_0_IAarrayAfS64ZS11_tes7h07pm{
  NF64 a[IL64(11)];}
X60Qt_0_IAarrayAfS64ZS11_tes7h07pm;
typedef struct X60Qt_0_IAarrayAfS64ZS4_deci2zzl5{
  NF64 a[IL64(4)];}
X60Qt_0_IAarrayAfS64ZS4_deci2zzl5;
typedef struct X60Qt_0_IAarrayAfS64ZS2_ask5c81m5{
  NF64 a[IL64(2)];}
X60Qt_0_IAarrayAfS64ZS2_ask5c81m5;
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
typedef struct NamespaceInfo_0_limlgyv5e1{
  }
NamespaceInfo_0_limlgyv5e1;
typedef struct Rtti_0_sysvq0asl{
  NI64 dl_0;
  NU32* dy_0;
  void* mt_0[];}
Rtti_0_sysvq0asl;
typedef struct DefaultDTypes_0_limlgyv5e1{
  DType_0_dtyez3dct1 realFloating_0;
  DType_0_dtyez3dct1 complexFloating_0;
  DType_0_dtyez3dct1 integral_0;
  DType_0_dtyez3dct1 indexing_0;}
DefaultDTypes_0_limlgyv5e1;
typedef struct NamespaceCapabilities_0_limlgyv5e1{
  NB8 booleanIndexing_0;
  NB8 dataDependentShapes_0;
  NI64 maxDimensions_0;}
NamespaceCapabilities_0_limlgyv5e1;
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
seq_0_Izimvvd1_ans73xenm atQ_0_Iezwz181_tes7h07pm(X60Qt_0_IAarrayAfS64ZS15_tes7h07pm a_17);
static inline seq_0_Iotb7mc_alg6wab0a newSeqUninit_0_I7whkjh1X60Qbody_0_tes7h07pm(NI64 sizeX60Qb_2);
static inline openArray_0_Io5vg5v1_con0ljxz8 toOpenArray_0_I6tpv8c1_tes7h07pm(X60Qt_0_IAarraySX44X54ypeX2e0X2edtyez3dct1S3_tes7h07pm* x_23);
seq_0_Iotb7mc_alg6wab0a atQ_0_I4zux501_tes7h07pm(X60Qt_0_IAarrayAiS64ZS8_fol00sf7x1 a_31);
seq_0_Izimvvd1_ans73xenm atQ_0_I9aosd6_tes7h07pm(X60Qt_0_IAarrayAfS64ZS11_tes7h07pm a_34);
static inline DType_0_dtyez3dct1* getQ_11_I6o965cX60Qbody_0_tes7h07pm(openArray_0_Io5vg5v1_con0ljxz8 xX60Qb_28, NI64 idxX60Qb_1);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm dest_0);
void eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0);
void eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** dest_0);
X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* src_0);
void eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7h07pm(X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* dest_0);
X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7h07pm(X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* src_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX490u83w21_0_tes7h07pm(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX490u83w21_con0ljxz8 dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_tes7h07pm(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_ask5c81m5* dest_0);
static inline openArray_0_I8jqt5c1_ask5c81m5 toOpenArray_1_I4quhor1_ask8eew22(seq_0_Izimvvd1_ans73xenm* s_3);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_0_I3vc22c1_ask8eew22(openArray_0_I8jqt5c1_ask5c81m5 x_8, Backend_0_dis5o5k5u1 backend_2);
extern __thread X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* exc_0_sysvq0asl;
extern void eQdestroy_1_Ittbaxj1_ans73xenm(seq_0_Izimvvd1_ans73xenm s_40);
extern NB8 held_0_defnmf4di(DType_0_dtyez3dct1 d_0, Backend_0_dis5o5k5u1 b_0);
static inline openArray_0_Io5vg5v1_con0ljxz8 toOpenArray_0_Iqbmvbh1_dtyez3dct1(X60Qt_0_IAarraySX44X54ypeX2e0X2edtyez3dct1S2_dtyez3dct1* x_2);
static inline NI64 len_6_Ianlwwu_con0ljxz8(openArray_0_Io5vg5v1_con0ljxz8 a_67);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm to_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_38, Backend_0_dis5o5k5u1 backend_2);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm astype_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_10, DType_0_dtyez3dct1 to_0, NB8 copy_0);
extern string_0_sysvq0asl dollarQ_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_39);
extern NB8 eqQ_21_sysvq0asl(string_0_sysvq0asl a_68, string_0_sysvq0asl b_18);
extern N_NOINLINE void __attribute__((noreturn)) failedAssertImpl_0_assy765wm(string_0_sysvq0asl msg_1);
extern void nimStrDestroy(string_0_sysvq0asl s_49);
extern string_0_sysvq0asl ampQ_3_sysvq0asl(string_0_sysvq0asl a_72, string_0_sysvq0asl b_22);
static inline HSlice_0_I6e0t4q1_ans73xenm ___1_If4noih_ans73xenm(NI64 a_13, NI64 b_3);
extern Index_0_braz3ue8c toIndex_2_braz3ue8c(HSlice_0_I6e0t4q1_ans73xenm s_0);
static inline openArray_0_Iud7g38_ans73xenm toOpenArray_0_Injszpv1_ans73xenm(X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm* x_8);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm index_0_braz3ue8c(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_4, openArray_0_Iud7g38_ans73xenm indices_6);
extern void eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c(Index_0_braz3ue8c* dest_0);
static inline void nimStrWasMoved(string_0_sysvq0asl* s_48);
extern NI64 len_4_sysvq0asl(string_0_sysvq0asl s_38);
extern string_0_sysvq0asl newStringOfCap_0_sysvq0asl(NI64 len_8);
extern void add_2_sysvq0asl(string_0_sysvq0asl* s_61, string_0_sysvq0asl part_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm sum_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_109, NB8 keepdims_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 toInt_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_89);
extern NamespaceInfo_0_limlgyv5e1 arrayNamespaceInfo_0_limlgyv5e1(void);
extern seq_0_I0u83w21_con0ljxz8 dtypes_1_limlgyv5e1(NamespaceInfo_0_limlgyv5e1 info_6, Backend_0_dis5o5k5u1 device_1);
static inline openArray_0_Io5vg5v1_con0ljxz8 toOpenArray_1_I25wsd_con0ljxz8(seq_0_I0u83w21_con0ljxz8* s_62);
extern NB8 canCast_0_dtyez3dct1(DType_0_dtyez3dct1 source_0, DType_0_dtyez3dct1 to_0);
extern seq_0_Iotb7mc_alg6wab0a atQ_0_Ivb7rdr1_tap0nnptj1(X60Qt_0_IAarrayAiS64ZS4_tap0nnptj1 a_69);
static inline openArray_0_Ij9i6zj_alg6wab0a toOpenArray_1_I0f1kd4_ans73xenm(seq_0_Iotb7mc_alg6wab0a* s_13);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_0_Ib5h0g11_ask8eew22(openArray_0_Ij9i6zj_alg6wab0a x_11, Backend_0_dis5o5k5u1 backend_4);
extern void eQdestroy_1_Iez2nr5_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_7);
extern void eQdestroy_1_Iiy3zyh_con0ljxz8(seq_0_I0u83w21_con0ljxz8 s_162);
extern NB8 isComplex_0_dtyez3dct1(DType_0_dtyez3dct1 d_6);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm real_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_33);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm eqQ_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_46, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_46);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm all_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_130, NB8 keepdims_22);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22 toBool_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_90);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46loatX49nfoX2e0X2elimlgyv5e1_con0ljxz8 finfo_0_limlgyv5e1(DType_0_dtyez3dct1 dtype_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm ones_4_funtz6gny(NI64 n_4, DType_0_dtyez3dct1 dtype_12, Backend_0_dis5o5k5u1 backend_21);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm plusQ_1_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_2, NF64 x2_2);
extern Index_0_braz3ue8c toIndex_0_braz3ue8c(NI64 i_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm toFloat_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_87);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_4_funtz6gny(NF64 x_52, DType_0_dtyez3dct1 dtype_3, Backend_0_dis5o5k5u1 backend_6);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm starQ_1_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_16, NF64 x2_16);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm isfinite_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_38);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm zeros_4_funtz6gny(NI64 n_1, DType_0_dtyez3dct1 dtype_10, Backend_0_dis5o5k5u1 backend_17);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46loatX49nfoX2e0X2elimlgyv5e1_con0ljxz8 finfo_1_limlgyv5e1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ntX49nfoX2e0X2elimlgyv5e1_con0ljxz8 iinfo_0_limlgyv5e1(DType_0_dtyez3dct1 dtype_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX490u83w21_con0ljxz8 dtypes_3_limlgyv5e1(NamespaceInfo_0_limlgyv5e1 info_8, string_0_sysvq0asl kind_0, Backend_0_dis5o5k5u1 device_3);
extern LongString_0_sysvq0asl const strlit_0_I13196312720609178253_con0ljxz8;
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm filled_0_bachjlq201(DType_0_dtyez3dct1 dtype_0, seq_0_Iotb7mc_alg6wab0a shape_7, Scalar_0_scaaox7jj* s_1, Backend_0_dis5o5k5u1 backend_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm plusQ_2_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_3, NI64 x2_3);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ntX49nfoX2e0X2elimlgyv5e1_con0ljxz8 iinfo_1_limlgyv5e1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_1);
extern NI64 bits_0_dtyez3dct1(DType_0_dtyez3dct1 d_2);
extern seq_0_Iotb7mc_alg6wab0a atQ_0_Igs0bam1_ans73xenm(X60Qt_0_IAarrayAiS64ZS2_ans73xenm a_21);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_1_Ie0g99i1_tes0spfyb(openArray_0_Ij9i6zj_alg6wab0a x_14, DType_0_dtyez3dct1 dtype_8, Backend_0_dis5o5k5u1 backend_12);
extern seq_0_Izimvvd1_ans73xenm atQ_0_Ijmawcr1_ask8eew22(X60Qt_0_IAarrayAfS64ZS1_ask8eew22 a_12);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_1_Iun5roa1_tes0spfyb(openArray_0_I8jqt5c1_ask5c81m5 x_18, DType_0_dtyez3dct1 dtype_11, Backend_0_dis5o5k5u1 backend_16);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44X54ypeX2e0X2edtyez3dct1_cheybldiy1 resultType_0_limlgyv5e1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* b_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44X54ypeX2e0X2edtyez3dct1_cheybldiy1 resultType_1_limlgyv5e1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_1, DType_0_dtyez3dct1 b_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44X54ypeX2e0X2edtyez3dct1_cheybldiy1 resultType_2_limlgyv5e1(DType_0_dtyez3dct1 a_2, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* b_2);
extern DType_0_dtyez3dct1 resultType_10_limlgyv5e1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_9, NI64 number_6);
extern DType_0_dtyez3dct1 dtype_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_1);
extern DType_0_dtyez3dct1 resultType_8_limlgyv5e1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_7, NF64 number_4);
extern DType_0_dtyez3dct1 resultType_11_limlgyv5e1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_10, NB8 number_7);
extern seq_0_Iotb7mc_alg6wab0a atQ_0_Iq62prd_ans73xenm(X60Qt_0_IAarrayAiS64ZS1_ans73xenm a_18);
static inline openArray_0_Ilo3aqy1_ans73xenm toOpenArray_0_I4jpusc_funtz6gny(X60Qt_0_IAarrayArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZS3_elef3abwb1* x_194);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44X54ypeX2e0X2edtyez3dct1_cheybldiy1 resultType_3_limlgyv5e1(openArray_0_Ilo3aqy1_ans73xenm arrays_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44X54ypeX2e0X2edtyez3dct1_cheybldiy1 resultType_1_dtyez3dct1(openArray_0_Io5vg5v1_con0ljxz8 dtypes_1);
extern NB8 canCast_0_limlgyv5e1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* source_0, DType_0_dtyez3dct1 to_0);
extern seq_0_Iotb7mc_alg6wab0a atQ_0_Icox7x61_ask8eew22(X60Qt_0_IAarrayAiS64ZS3_ask8eew22 a_18);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm sum_3_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_112, DType_0_dtyez3dct1 dtype_30, NB8 keepdims_4);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm ones_0_funtz6gny(openArray_0_Ij9i6zj_alg6wab0a shape_3, Backend_0_dis5o5k5u1 backend_18);
extern seq_0_Iotb7mc_alg6wab0a shape_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_2);
extern NB8 eqQ_25_Iobtno91_con0ljxz8(seq_0_Iotb7mc_alg6wab0a x_44, seq_0_Iotb7mc_alg6wab0a y_14);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm argsort_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_4, NI64 axis_8, NB8 descending_1, NB8 stable_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_ask5c81m5 toIndex_7_braz3ue8c(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* i_3);
extern ErrorCode_0_sysvq0asl assign_2_braz3ue8c(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_16, openArray_0_Iud7g38_ans73xenm indices_14, NI64 value_5);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_3_funtz6gny(NF64 x_51, Backend_0_dis5o5k5u1 backend_5);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_6_funtz6gny(NI64 x_54, Backend_0_dis5o5k5u1 backend_7);
extern Backend_0_dis5o5k5u1 defaultDevice_0_limlgyv5e1(NamespaceInfo_0_limlgyv5e1 info_3);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm zeros_3_funtz6gny(NI64 n_0, Backend_0_dis5o5k5u1 backend_16);
extern Backend_0_dis5o5k5u1 backend_1_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_0);
extern seq_0_Iyy66dy_limlgyv5e1 devices_0_limlgyv5e1(NamespaceInfo_0_limlgyv5e1 info_4);
static inline NI64 len_3_Ikvxtte_limlgyv5e1(seq_0_Iyy66dy_limlgyv5e1 s_27);
extern void eQdestroy_1_Ipz6n7o_limlgyv5e1(seq_0_Iyy66dy_limlgyv5e1 s_20);
extern DefaultDTypes_0_limlgyv5e1 defaultDtypes_0_limlgyv5e1(NamespaceInfo_0_limlgyv5e1 info_5, Backend_0_dis5o5k5u1 device_0);
static inline NI64 len_3_Itxs3cp_con0ljxz8(seq_0_I0u83w21_con0ljxz8 s_59);
extern LongString_0_sysvq0asl const strlit_0_I14554550160193792651_con0ljxz8;
extern NI64 ndim_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_91);
extern NamespaceCapabilities_0_limlgyv5e1 capabilities_0_limlgyv5e1(NamespaceInfo_0_limlgyv5e1 info_2);
extern seq_0_Izimvvd1_ans73xenm atQ_0_Imhg7lq1_ask8eew22(X60Qt_0_IAarrayAfS64ZS6_ask8eew22 a_14);
extern seq_0_Izimvvd1_ans73xenm atQ_0_Ivo41kb1_tes0spfyb(X60Qt_0_IAarrayAfS64ZS8_fol00sf7x1 a_22);
extern seq_0_Izimvvd1_ans73xenm atQ_0_I4v3lrz_deci2zzl5(X60Qt_0_IAarrayAfS64ZS4_deci2zzl5 a_33);
extern seq_0_Izimvvd1_ans73xenm atQ_0_Iob1gro_ask8eew22(X60Qt_0_IAarrayAfS64ZS2_ask5c81m5 a_23);
extern Scalar_0_scaaox7jj scalar_0_scaaox7jj(NF64 x_0, DType_0_dtyez3dct1 dtype_0);
extern string_0_sysvq0asl dollarQ_0_scaaox7jj(Scalar_0_scaaox7jj* s_4);
extern NC8* readRawData_0_sysvq0asl(string_0_sysvq0asl* s_44, NI64 start_1);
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
LongString_0_sysvq0asl const strlit_0_I14345547961275528160_tes7h07pm = {
  .fullLen_0 = IL64(73), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "[0, 1, -1, 127, 127, -128, -128, 127, -128, 127, -128, 127, 127, -128, 0]"}
;
LongString_0_sysvq0asl const strlit_0_I14539909181218486321_tes7h07pm = {
  .fullLen_0 = IL64(57), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "[0, 1, 0, 127, 128, 0, 0, 255, 0, 255, 0, 255, 255, 0, 0]"}
;
LongString_0_sysvq0asl const strlit_0_I16803456754022504593_tes7h07pm = {
  .fullLen_0 = IL64(65), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "[0, 1, 0, 127, 128, 0, 0, 65535, 0, 65535, 0, 65535, 65535, 0, 0]"}
;
LongString_0_sysvq0asl const strlit_0_I4180813959436564153_tes7h07pm = {
  .fullLen_0 = IL64(70), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "[0, 1, -1, 127, 128, -128, -129, 2147483647, -2147483648, 2147483647, "}
;
LongString_0_sysvq0asl const strlit_0_I1640310234766741222_tes7h07pm = {
  .fullLen_0 = IL64(52), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "-2147483648, 2147483647, 2147483647, -2147483648, 0]"}
;
LongString_0_sysvq0asl const strlit_0_I10092292330086313791_tes7h07pm = {
  .fullLen_0 = IL64(85), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "[0, 1, 0, 127, 128, 0, 0, 3000000000, 0, 4294967295, 0, 4294967295, 4294967295, 0, 0]"}
;
LongString_0_sysvq0asl const strlit_0_I1521001066966738537_tes7h07pm = {
  .fullLen_0 = IL64(69), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "[3000000000, -3000000000, 9223372036854775807, -9223372036854775808, "}
;
LongString_0_sysvq0asl const strlit_0_I14274137779281728778_tes7h07pm = {
  .fullLen_0 = IL64(66), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "9223372036854775807, 9223372036854775807, -9223372036854775808, 0]"}
;
LongString_0_sysvq0asl const strlit_0_I8123817516463211246_tes7h07pm = {
  .fullLen_0 = IL64(52), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "0, 18446744073709551615, 18446744073709551615, 0, 0]"}
;
LongString_0_sysvq0asl const strlit_0_I2543398435076998568_tes7h07pm = {
  .fullLen_0 = IL64(22), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "10000000000000000000, "}
;
LongString_0_sysvq0asl const strlit_0_I6895947120537599032_tes7h07pm = {
  .fullLen_0 = IL64(21), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "9999999980506447872, "}
;
LongString_0_sysvq0asl const strlit_0_I8909228462539449971_tes7h07pm = {
  .fullLen_0 = IL64(11), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "[7, 10, 20]"}
;
LongString_0_sysvq0asl const strlit_0_I9644346122236002485_tes7h07pm = {
  .fullLen_0 = IL64(11), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "[10, 20, 7]"}
;
LongString_0_sysvq0asl const strlit_0_I12922761316236058509_tes7h07pm = {
  .fullLen_0 = IL64(57), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "[0.000001, 0.000000125, 0.0000001, 9.9e-8, 1e-8, 1.5e-10]"}
;
LongString_0_sysvq0asl const strlit_0_I3554400992188979058_tes7h07pm = {
  .fullLen_0 = IL64(116), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "[1000000000000000.0, 10000000000000000.0, 99999999999999980.0, 1e+17, 1.2345678901234568e+17, 1.5e+20, 1e+21, 1e+22]"}
;
LongString_0_sysvq0asl const strlit_0_I15971620507949778680_tes7h07pm = {
  .fullLen_0 = IL64(78), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "[0.0, -0.0, 1.0, -1.5, 100.0, 0.1, 120.25, 0.3333333333333333, nan, inf, -inf]"}
;
LongString_0_sysvq0asl const strlit_0_I4114848605634787314_tes7h07pm = {
  .fullLen_0 = IL64(70), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "[1.7976931348623157e+308, 2.2250738585072014e-308, 5e-324, -0.0000001]"}
;
LongString_0_sysvq0asl const strlit_0_I17158227878648685062_tes7h07pm = {
  .fullLen_0 = IL64(48), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "[0.10000000149011612, 0.00000010000000116860974]"}
;
NB8 X60QiniGuard_0_tes7h07pm;
ErrorCode_0_sysvq0asl casts_0_tes7h07pm(void){
  seq_0_Izimvvd1_ans73xenm X60Qx_0 = atQ_0_Iezwz181_tes7h07pm((X60Qt_0_IAarrayAfS64ZS15_tes7h07pm){
    .a = {
      0.0, 1.9, -1.9, 127.9, 128.0, -128.9, -129.0, 3000000000.0, -3000000000.0, 1e+19, -1e+19, 1e+300, INF, ((NF64)- INF), NAN}}
  );
  openArray_0_I8jqt5c1_ask5c81m5 X60Qx_1 = toOpenArray_1_I4quhor1_ask8eew22((&X60Qx_0));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm x_0 = asarray_0_I3vc22c1_ask8eew22(X60Qx_1, IL64(0));
  if  (x_0.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_0 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(x_0);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_0);
    exc_0_sysvq0asl = X60QexitExc_0;
    return x_0.fld_0;}
  ;
  {
    Backend_0_dis5o5k5u1 X60Qii_0 = IL64(0);
    while  (NIM_TRUE) {
      {
        {
          NB8 X60Qii_2 = held_0_defnmf4di(IL64(4), X60Qii_0);
          if  ((!X60Qii_2)) {
            {
              goto X60Qii_48;}}
          ;
          X60Qt_0_IAarraySX44X54ypeX2e0X2edtyez3dct1S2_dtyez3dct1 X60QconstRefTemp_0 = (X60Qt_0_IAarraySX44X54ypeX2e0X2edtyez3dct1S2_dtyez3dct1){
            .a = {
              IL64(10), IL64(9)}}
          ;
          openArray_0_Io5vg5v1_con0ljxz8 X60Qii_3 = toOpenArray_0_Iqbmvbh1_dtyez3dct1((&X60QconstRefTemp_0));
          {
            NI64 X60Qii_49 = IL64(0);
            NI64 X60Qii_50 = len_6_Ianlwwu_con0ljxz8(X60Qii_3);
            if  (X60Qii_49 < X60Qii_50) {
              while  (NIM_TRUE) {
                {
                  DType_0_dtyez3dct1* X60Qii_51 = getQ_11_I6o965cX60Qbody_0_tes7h07pm(X60Qii_3, X60Qii_49);
                  {
                    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_53 = to_0_bachjlq201(x_0.fld_1, X60Qii_0);
                    if  (X60Qii_53.fld_0) {
                      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_1 = exc_0_sysvq0asl;
                      exc_0_sysvq0asl = NIM_NIL;
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_53);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(x_0);
                      eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_0);
                      exc_0_sysvq0asl = X60QexitExc_1;
                      return X60Qii_53.fld_0;}
                    ;
                    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_54 = astype_0_bachjlq201(X60Qii_53.fld_1, (*X60Qii_51), NIM_TRUE);
                    if  (X60Qii_54.fld_0) {
                      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_2 = exc_0_sysvq0asl;
                      exc_0_sysvq0asl = NIM_NIL;
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_54);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_53);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(x_0);
                      eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_0);
                      exc_0_sysvq0asl = X60QexitExc_2;
                      return X60Qii_54.fld_0;}
                    ;
                    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_55 = astype_0_bachjlq201(X60Qii_54.fld_1, IL64(1), NIM_TRUE);
                    if  (X60Qii_55.fld_0) {
                      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_3 = exc_0_sysvq0asl;
                      exc_0_sysvq0asl = NIM_NIL;
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_55);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_54);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_53);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(x_0);
                      eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_0);
                      exc_0_sysvq0asl = X60QexitExc_3;
                      return X60Qii_55.fld_0;}
                    ;
                    string_0_sysvq0asl X60Qii_56 = dollarQ_0_bachjlq201(X60Qii_55.fld_1);
                    NB8 X60Qii_57 = eqQ_21_sysvq0asl(X60Qii_56, (string_0_sysvq0asl){
                      .bytes_0 = 2318281922439044094ull, .more_0 = (&strlit_0_I14345547961275528160_tes7h07pm)}
                    );
                    if  ((!X60Qii_57)) {
                      {
                        failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
                          .bytes_0 = 0ull, .more_0 = NIM_NIL}
                        );}}
                    ;
                    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_58 = astype_0_bachjlq201(X60Qii_54.fld_1, IL64(5), NIM_TRUE);
                    if  (X60Qii_58.fld_0) {
                      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_4 = exc_0_sysvq0asl;
                      exc_0_sysvq0asl = NIM_NIL;
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_58);
                      nimStrDestroy(X60Qii_56);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_55);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_54);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_53);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(x_0);
                      eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_0);
                      exc_0_sysvq0asl = X60QexitExc_4;
                      return X60Qii_58.fld_0;}
                    ;
                    string_0_sysvq0asl X60Qii_59 = dollarQ_0_bachjlq201(X60Qii_58.fld_1);
                    NB8 X60Qii_60 = eqQ_21_sysvq0asl(X60Qii_59, (string_0_sysvq0asl){
                      .bytes_0 = 2318281922439044094ull, .more_0 = (&strlit_0_I14539909181218486321_tes7h07pm)}
                    );
                    if  ((!X60Qii_60)) {
                      {
                        failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
                          .bytes_0 = 0ull, .more_0 = NIM_NIL}
                        );}}
                    ;
                    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_61 = astype_0_bachjlq201(X60Qii_54.fld_1, IL64(6), NIM_TRUE);
                    if  (X60Qii_61.fld_0) {
                      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_5 = exc_0_sysvq0asl;
                      exc_0_sysvq0asl = NIM_NIL;
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_61);
                      nimStrDestroy(X60Qii_59);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_58);
                      nimStrDestroy(X60Qii_56);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_55);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_54);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_53);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(x_0);
                      eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_0);
                      exc_0_sysvq0asl = X60QexitExc_5;
                      return X60Qii_61.fld_0;}
                    ;
                    string_0_sysvq0asl X60Qii_62 = dollarQ_0_bachjlq201(X60Qii_61.fld_1);
                    NB8 X60Qii_63 = eqQ_21_sysvq0asl(X60Qii_62, (string_0_sysvq0asl){
                      .bytes_0 = 2318281922439044094ull, .more_0 = (&strlit_0_I16803456754022504593_tes7h07pm)}
                    );
                    if  ((!X60Qii_63)) {
                      {
                        failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
                          .bytes_0 = 0ull, .more_0 = NIM_NIL}
                        );}}
                    ;
                    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_64 = astype_0_bachjlq201(X60Qii_54.fld_1, IL64(3), NIM_TRUE);
                    if  (X60Qii_64.fld_0) {
                      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_6 = exc_0_sysvq0asl;
                      exc_0_sysvq0asl = NIM_NIL;
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_64);
                      nimStrDestroy(X60Qii_62);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_61);
                      nimStrDestroy(X60Qii_59);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_58);
                      nimStrDestroy(X60Qii_56);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_55);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_54);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_53);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(x_0);
                      eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_0);
                      exc_0_sysvq0asl = X60QexitExc_6;
                      return X60Qii_64.fld_0;}
                    ;
                    string_0_sysvq0asl X60Qii_65 = dollarQ_0_bachjlq201(X60Qii_64.fld_1);
                    string_0_sysvq0asl X60Qii_66 = ampQ_3_sysvq0asl((string_0_sysvq0asl){
                      .bytes_0 = 2318281922439044094ull, .more_0 = (&strlit_0_I4180813959436564153_tes7h07pm)}
                    , (string_0_sysvq0asl){
                      .bytes_0 = 4049922662216117758ull, .more_0 = (&strlit_0_I1640310234766741222_tes7h07pm)}
                    );
                    NB8 X60Qii_67 = eqQ_21_sysvq0asl(X60Qii_65, X60Qii_66);
                    if  ((!X60Qii_67)) {
                      {
                        failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
                          .bytes_0 = 0ull, .more_0 = NIM_NIL}
                        );}}
                    ;
                    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_68 = astype_0_bachjlq201(X60Qii_54.fld_1, IL64(7), NIM_TRUE);
                    if  (X60Qii_68.fld_0) {
                      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_7 = exc_0_sysvq0asl;
                      exc_0_sysvq0asl = NIM_NIL;
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_68);
                      nimStrDestroy(X60Qii_66);
                      nimStrDestroy(X60Qii_65);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_64);
                      nimStrDestroy(X60Qii_62);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_61);
                      nimStrDestroy(X60Qii_59);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_58);
                      nimStrDestroy(X60Qii_56);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_55);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_54);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_53);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(x_0);
                      eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_0);
                      exc_0_sysvq0asl = X60QexitExc_7;
                      return X60Qii_68.fld_0;}
                    ;
                    string_0_sysvq0asl X60Qii_69 = dollarQ_0_bachjlq201(X60Qii_68.fld_1);
                    NB8 X60Qii_70 = eqQ_21_sysvq0asl(X60Qii_69, (string_0_sysvq0asl){
                      .bytes_0 = 2318281922439044094ull, .more_0 = (&strlit_0_I10092292330086313791_tes7h07pm)}
                    );
                    if  ((!X60Qii_70)) {
                      {
                        failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
                          .bytes_0 = 0ull, .more_0 = NIM_NIL}
                        );}}
                    ;
                    HSlice_0_I6e0t4q1_ans73xenm X60Qii_71 = ___1_If4noih_ans73xenm(IL64(7), IL64(14));
                    Index_0_braz3ue8c X60Qii_72 = toIndex_2_braz3ue8c(X60Qii_71);
                    X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm X60QconstRefTemp_1 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm){
                      .a = {
                        X60Qii_72}}
                    ;
                    openArray_0_Iud7g38_ans73xenm X60Qii_73 = toOpenArray_0_Injszpv1_ans73xenm((&X60QconstRefTemp_1));
                    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_74 = index_0_braz3ue8c(X60Qii_54.fld_1, X60Qii_73);
                    if  (X60Qii_74.fld_0) {
                      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_8 = exc_0_sysvq0asl;
                      exc_0_sysvq0asl = NIM_NIL;
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_74);
                      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_72));
                      nimStrDestroy(X60Qii_69);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_68);
                      nimStrDestroy(X60Qii_66);
                      nimStrDestroy(X60Qii_65);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_64);
                      nimStrDestroy(X60Qii_62);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_61);
                      nimStrDestroy(X60Qii_59);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_58);
                      nimStrDestroy(X60Qii_56);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_55);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_54);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_53);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(x_0);
                      eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_0);
                      exc_0_sysvq0asl = X60QexitExc_8;
                      return X60Qii_74.fld_0;}
                    ;
                    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_75 = astype_0_bachjlq201(X60Qii_74.fld_1, IL64(4), NIM_TRUE);
                    if  (X60Qii_75.fld_0) {
                      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_9 = exc_0_sysvq0asl;
                      exc_0_sysvq0asl = NIM_NIL;
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_75);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_74);
                      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_72));
                      nimStrDestroy(X60Qii_69);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_68);
                      nimStrDestroy(X60Qii_66);
                      nimStrDestroy(X60Qii_65);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_64);
                      nimStrDestroy(X60Qii_62);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_61);
                      nimStrDestroy(X60Qii_59);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_58);
                      nimStrDestroy(X60Qii_56);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_55);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_54);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_53);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(x_0);
                      eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_0);
                      exc_0_sysvq0asl = X60QexitExc_9;
                      return X60Qii_75.fld_0;}
                    ;
                    string_0_sysvq0asl X60Qii_76 = dollarQ_0_bachjlq201(X60Qii_75.fld_1);
                    string_0_sysvq0asl X60Qii_77 = ampQ_3_sysvq0asl((string_0_sysvq0asl){
                      .bytes_0 = 3472328296227888126ull, .more_0 = (&strlit_0_I1521001066966738537_tes7h07pm)}
                    , (string_0_sysvq0asl){
                      .bytes_0 = 3618417120593983998ull, .more_0 = (&strlit_0_I14274137779281728778_tes7h07pm)}
                    );
                    NB8 X60Qii_78 = eqQ_21_sysvq0asl(X60Qii_76, X60Qii_77);
                    if  ((!X60Qii_78)) {
                      {
                        failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
                          .bytes_0 = 0ull, .more_0 = NIM_NIL}
                        );}}
                    ;
                    HSlice_0_I6e0t4q1_ans73xenm X60Qii_79 = ___1_If4noih_ans73xenm(IL64(9), IL64(14));
                    Index_0_braz3ue8c X60Qii_80 = toIndex_2_braz3ue8c(X60Qii_79);
                    X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm X60QconstRefTemp_2 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm){
                      .a = {
                        X60Qii_80}}
                    ;
                    openArray_0_Iud7g38_ans73xenm X60Qii_81 = toOpenArray_0_Injszpv1_ans73xenm((&X60QconstRefTemp_2));
                    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_82 = index_0_braz3ue8c(X60Qii_54.fld_1, X60Qii_81);
                    if  (X60Qii_82.fld_0) {
                      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_10 = exc_0_sysvq0asl;
                      exc_0_sysvq0asl = NIM_NIL;
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_82);
                      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_80));
                      nimStrDestroy(X60Qii_77);
                      nimStrDestroy(X60Qii_76);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_75);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_74);
                      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_72));
                      nimStrDestroy(X60Qii_69);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_68);
                      nimStrDestroy(X60Qii_66);
                      nimStrDestroy(X60Qii_65);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_64);
                      nimStrDestroy(X60Qii_62);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_61);
                      nimStrDestroy(X60Qii_59);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_58);
                      nimStrDestroy(X60Qii_56);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_55);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_54);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_53);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(x_0);
                      eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_0);
                      exc_0_sysvq0asl = X60QexitExc_10;
                      return X60Qii_82.fld_0;}
                    ;
                    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_83 = astype_0_bachjlq201(X60Qii_82.fld_1, IL64(8), NIM_TRUE);
                    if  (X60Qii_83.fld_0) {
                      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_11 = exc_0_sysvq0asl;
                      exc_0_sysvq0asl = NIM_NIL;
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_83);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_82);
                      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_80));
                      nimStrDestroy(X60Qii_77);
                      nimStrDestroy(X60Qii_76);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_75);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_74);
                      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_72));
                      nimStrDestroy(X60Qii_69);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_68);
                      nimStrDestroy(X60Qii_66);
                      nimStrDestroy(X60Qii_65);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_64);
                      nimStrDestroy(X60Qii_62);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_61);
                      nimStrDestroy(X60Qii_59);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_58);
                      nimStrDestroy(X60Qii_56);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_55);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_54);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_53);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(x_0);
                      eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_0);
                      exc_0_sysvq0asl = X60QexitExc_11;
                      return X60Qii_83.fld_0;}
                    ;
                    string_0_sysvq0asl X60Qii_84 = dollarQ_0_bachjlq201(X60Qii_83.fld_1);
                    string_0_sysvq0asl X60Qii_85 = (string_0_sysvq0asl){
                      .bytes_0 = 3761693372405526782ull, .more_0 = (&strlit_0_I8123817516463211246_tes7h07pm)}
                    ;
                    string_0_sysvq0asl X60Qii_86;
                    nimStrWasMoved((&X60Qii_86));
                    if  ((*X60Qii_51) == IL64(10)) {
                      {
                        X60Qii_86 = (string_0_sysvq0asl){
                          .bytes_0 = 3472328296227680766ull, .more_0 = (&strlit_0_I2543398435076998568_tes7h07pm)}
                        ;}}
                    else {
                      {
                        X60Qii_86 = (string_0_sysvq0asl){
                          .bytes_0 = 4123389851770370558ull, .more_0 = (&strlit_0_I6895947120537599032_tes7h07pm)}
                        ;}}
                    ;
                    string_0_sysvq0asl X60Qii_87 = X60Qii_86;
                    nimStrWasMoved((&X60Qii_86));
                    NI64 X60Qii_88 = len_4_sysvq0asl(X60Qii_87);
                    NI64 X60Qii_89 = len_4_sysvq0asl(X60Qii_85);
                    string_0_sysvq0asl X60Qii_90 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qii_88 + X60Qii_89)) + IL64(1))));
                    add_2_sysvq0asl((&X60Qii_90), (string_0_sysvq0asl){
                      .bytes_0 = 23297ull, .more_0 = NIM_NIL}
                    );
                    add_2_sysvq0asl((&X60Qii_90), X60Qii_87);
                    add_2_sysvq0asl((&X60Qii_90), X60Qii_85);
                    NB8 X60Qii_91 = eqQ_21_sysvq0asl(X60Qii_84, X60Qii_90);
                    if  ((!X60Qii_91)) {
                      {
                        failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
                          .bytes_0 = 0ull, .more_0 = NIM_NIL}
                        );}}
                    ;
                    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_92 = astype_0_bachjlq201(X60Qii_54.fld_1, IL64(0), NIM_TRUE);
                    if  (X60Qii_92.fld_0) {
                      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_12 = exc_0_sysvq0asl;
                      exc_0_sysvq0asl = NIM_NIL;
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_92);
                      nimStrDestroy(X60Qii_90);
                      nimStrDestroy(X60Qii_87);
                      nimStrDestroy(X60Qii_86);
                      nimStrDestroy(X60Qii_85);
                      nimStrDestroy(X60Qii_84);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_83);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_82);
                      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_80));
                      nimStrDestroy(X60Qii_77);
                      nimStrDestroy(X60Qii_76);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_75);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_74);
                      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_72));
                      nimStrDestroy(X60Qii_69);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_68);
                      nimStrDestroy(X60Qii_66);
                      nimStrDestroy(X60Qii_65);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_64);
                      nimStrDestroy(X60Qii_62);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_61);
                      nimStrDestroy(X60Qii_59);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_58);
                      nimStrDestroy(X60Qii_56);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_55);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_54);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_53);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(x_0);
                      eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_0);
                      exc_0_sysvq0asl = X60QexitExc_12;
                      return X60Qii_92.fld_0;}
                    ;
                    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_93 = sum_0_funtz6gny(X60Qii_92.fld_1, NIM_FALSE);
                    if  (X60Qii_93.fld_0) {
                      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_13 = exc_0_sysvq0asl;
                      exc_0_sysvq0asl = NIM_NIL;
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_93);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_92);
                      nimStrDestroy(X60Qii_90);
                      nimStrDestroy(X60Qii_87);
                      nimStrDestroy(X60Qii_86);
                      nimStrDestroy(X60Qii_85);
                      nimStrDestroy(X60Qii_84);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_83);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_82);
                      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_80));
                      nimStrDestroy(X60Qii_77);
                      nimStrDestroy(X60Qii_76);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_75);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_74);
                      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_72));
                      nimStrDestroy(X60Qii_69);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_68);
                      nimStrDestroy(X60Qii_66);
                      nimStrDestroy(X60Qii_65);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_64);
                      nimStrDestroy(X60Qii_62);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_61);
                      nimStrDestroy(X60Qii_59);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_58);
                      nimStrDestroy(X60Qii_56);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_55);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_54);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_53);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(x_0);
                      eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_0);
                      exc_0_sysvq0asl = X60QexitExc_13;
                      return X60Qii_93.fld_0;}
                    ;
                    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 X60Qii_94 = toInt_0_funtz6gny(X60Qii_93.fld_1);
                    if  (X60Qii_94.fld_0) {
                      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_14 = exc_0_sysvq0asl;
                      exc_0_sysvq0asl = NIM_NIL;
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_93);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_92);
                      nimStrDestroy(X60Qii_90);
                      nimStrDestroy(X60Qii_87);
                      nimStrDestroy(X60Qii_86);
                      nimStrDestroy(X60Qii_85);
                      nimStrDestroy(X60Qii_84);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_83);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_82);
                      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_80));
                      nimStrDestroy(X60Qii_77);
                      nimStrDestroy(X60Qii_76);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_75);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_74);
                      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_72));
                      nimStrDestroy(X60Qii_69);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_68);
                      nimStrDestroy(X60Qii_66);
                      nimStrDestroy(X60Qii_65);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_64);
                      nimStrDestroy(X60Qii_62);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_61);
                      nimStrDestroy(X60Qii_59);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_58);
                      nimStrDestroy(X60Qii_56);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_55);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_54);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_53);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(x_0);
                      eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_0);
                      exc_0_sysvq0asl = X60QexitExc_14;
                      return X60Qii_94.fld_0;}
                    ;
                    if  ((!(X60Qii_94.fld_1 == IL64(14)))) {
                      {
                        failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
                          .bytes_0 = 0ull, .more_0 = NIM_NIL}
                        );}}
                    ;
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_93);
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_92);
                    nimStrDestroy(X60Qii_90);
                    nimStrDestroy(X60Qii_87);
                    nimStrDestroy(X60Qii_86);
                    nimStrDestroy(X60Qii_85);
                    nimStrDestroy(X60Qii_84);
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_83);
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_82);
                    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_80));
                    nimStrDestroy(X60Qii_77);
                    nimStrDestroy(X60Qii_76);
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_75);
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_74);
                    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_72));
                    nimStrDestroy(X60Qii_69);
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_68);
                    nimStrDestroy(X60Qii_66);
                    nimStrDestroy(X60Qii_65);
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_64);
                    nimStrDestroy(X60Qii_62);
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_61);
                    nimStrDestroy(X60Qii_59);
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_58);
                    nimStrDestroy(X60Qii_56);
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_55);
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_54);
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_53);}
                  X60Qii_49 = ((NI64)(X60Qii_49 + IL64(1)));}
                X60Qii_50 = len_6_Ianlwwu_con0ljxz8(X60Qii_3);
                if (!(X60Qii_49 < X60Qii_50)) break;}}
            ;
            X60Qii_52: ;}
          X60Qii_47: ;}
        X60Qii_48: ;}
      if  (X60Qii_0 == IL64(2)) {
        {
          goto X60Qii_1;}}
      ;
      X60Qii_0 = ((Backend_0_dis5o5k5u1)(X60Qii_0 + ((Backend_0_dis5o5k5u1)IL64(1))));}
    X60Qii_1: ;}
  XC2QXB4Qlx_1: ;
  NamespaceInfo_0_limlgyv5e1 X60Qx_41 = arrayNamespaceInfo_0_limlgyv5e1();
  seq_0_I0u83w21_con0ljxz8 X60Qx_42 = dtypes_1_limlgyv5e1(X60Qx_41, IL64(0));
  openArray_0_Io5vg5v1_con0ljxz8 X60Qx_43 = toOpenArray_1_I25wsd_con0ljxz8((&X60Qx_42));
  {
    NI64 X60Qii_95 = IL64(0);
    NI64 X60Qii_96 = len_6_Ianlwwu_con0ljxz8(X60Qx_43);
    if  (X60Qii_95 < X60Qii_96) {
      while  (NIM_TRUE) {
        {
          DType_0_dtyez3dct1* X60Qii_97 = getQ_11_I6o965cX60Qbody_0_tes7h07pm(X60Qx_43, X60Qii_95);
          {
            NamespaceInfo_0_limlgyv5e1 X60Qii_99 = arrayNamespaceInfo_0_limlgyv5e1();
            seq_0_I0u83w21_con0ljxz8 X60Qii_100 = dtypes_1_limlgyv5e1(X60Qii_99, IL64(0));
            openArray_0_Io5vg5v1_con0ljxz8 X60Qii_101 = toOpenArray_1_I25wsd_con0ljxz8((&X60Qii_100));
            {
              NI64 X60Qii_117 = IL64(0);
              NI64 X60Qii_118 = len_6_Ianlwwu_con0ljxz8(X60Qii_101);
              if  (X60Qii_117 < X60Qii_118) {
                while  (NIM_TRUE) {
                  {
                    DType_0_dtyez3dct1* X60Qii_119 = getQ_11_I6o965cX60Qbody_0_tes7h07pm(X60Qii_101, X60Qii_117);
                    {
                      NB8 X60Qii_121 = canCast_0_dtyez3dct1((*X60Qii_97), (*X60Qii_119));
                      if  (X60Qii_121) {
                        {
                          seq_0_Iotb7mc_alg6wab0a X60Qii_122 = atQ_0_Ivb7rdr1_tap0nnptj1((X60Qt_0_IAarrayAiS64ZS4_tap0nnptj1){
                            .a = {
                              IL64(0), IL64(1), IL64(1), IL64(0)}}
                          );
                          openArray_0_Ij9i6zj_alg6wab0a X60Qii_123 = toOpenArray_1_I0f1kd4_ans73xenm((&X60Qii_122));
                          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_124 = asarray_0_Ib5h0g11_ask8eew22(X60Qii_123, IL64(0));
                          if  (X60Qii_124.fld_0) {
                            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_15 = exc_0_sysvq0asl;
                            exc_0_sysvq0asl = NIM_NIL;
                            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_124);
                            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_122);
                            eQdestroy_1_Iiy3zyh_con0ljxz8(X60Qii_100);
                            eQdestroy_1_Iiy3zyh_con0ljxz8(X60Qx_42);
                            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(x_0);
                            eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_0);
                            exc_0_sysvq0asl = X60QexitExc_15;
                            return X60Qii_124.fld_0;}
                          ;
                          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_125 = astype_0_bachjlq201(X60Qii_124.fld_1, (*X60Qii_97), NIM_TRUE);
                          if  (X60Qii_125.fld_0) {
                            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_16 = exc_0_sysvq0asl;
                            exc_0_sysvq0asl = NIM_NIL;
                            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_125);
                            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_124);
                            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_122);
                            eQdestroy_1_Iiy3zyh_con0ljxz8(X60Qii_100);
                            eQdestroy_1_Iiy3zyh_con0ljxz8(X60Qx_42);
                            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(x_0);
                            eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_0);
                            exc_0_sysvq0asl = X60QexitExc_16;
                            return X60Qii_125.fld_0;}
                          ;
                          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_126 = astype_0_bachjlq201(X60Qii_125.fld_1, (*X60Qii_119), NIM_TRUE);
                          if  (X60Qii_126.fld_0) {
                            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_17 = exc_0_sysvq0asl;
                            exc_0_sysvq0asl = NIM_NIL;
                            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_126);
                            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_125);
                            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_124);
                            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_122);
                            eQdestroy_1_Iiy3zyh_con0ljxz8(X60Qii_100);
                            eQdestroy_1_Iiy3zyh_con0ljxz8(X60Qx_42);
                            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(x_0);
                            eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_0);
                            exc_0_sysvq0asl = X60QexitExc_17;
                            return X60Qii_126.fld_0;}
                          ;
                          {
                            NB8 X60Qii_127 = isComplex_0_dtyez3dct1((*X60Qii_119));
                            if  ((!X60Qii_127)) {
                              {
                                goto X60Qii_129;}}
                            ;
                            {
                              NB8 X60Qii_128 = isComplex_0_dtyez3dct1((*X60Qii_97));
                              if  (X60Qii_128) {
                                {
                                  goto X60Qii_129;}}
                              ;}
                            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = real_0_funtz6gny(X60Qii_126.fld_1);
                            if  (X60QcanRaise_0.fld_0) {
                              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_18 = exc_0_sysvq0asl;
                              exc_0_sysvq0asl = NIM_NIL;
                              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60QcanRaise_0);
                              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_126);
                              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_125);
                              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_124);
                              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_122);
                              eQdestroy_1_Iiy3zyh_con0ljxz8(X60Qii_100);
                              eQdestroy_1_Iiy3zyh_con0ljxz8(X60Qx_42);
                              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(x_0);
                              eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_0);
                              exc_0_sysvq0asl = X60QexitExc_18;
                              return X60QcanRaise_0.fld_0;}
                            ;
                            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_0 = (&X60Qii_126.fld_1);
                            eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm((*X60Qlhs_0));
                            (*X60Qlhs_0) = X60QcanRaise_0.fld_1;
                            eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm((&X60QcanRaise_0.fld_1));
                            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60QcanRaise_0);}
                          X60Qii_129: ;
                          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_130 = astype_0_bachjlq201(X60Qii_126.fld_1, (*X60Qii_97), NIM_TRUE);
                          if  (X60Qii_130.fld_0) {
                            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_19 = exc_0_sysvq0asl;
                            exc_0_sysvq0asl = NIM_NIL;
                            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_130);
                            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_126);
                            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_125);
                            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_124);
                            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_122);
                            eQdestroy_1_Iiy3zyh_con0ljxz8(X60Qii_100);
                            eQdestroy_1_Iiy3zyh_con0ljxz8(X60Qx_42);
                            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(x_0);
                            eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_0);
                            exc_0_sysvq0asl = X60QexitExc_19;
                            return X60Qii_130.fld_0;}
                          ;
                          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_131 = eqQ_0_opeox9hqg(X60Qii_130.fld_1, X60Qii_125.fld_1);
                          if  (X60Qii_131.fld_0) {
                            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_20 = exc_0_sysvq0asl;
                            exc_0_sysvq0asl = NIM_NIL;
                            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_131);
                            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_130);
                            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_126);
                            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_125);
                            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_124);
                            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_122);
                            eQdestroy_1_Iiy3zyh_con0ljxz8(X60Qii_100);
                            eQdestroy_1_Iiy3zyh_con0ljxz8(X60Qx_42);
                            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(x_0);
                            eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_0);
                            exc_0_sysvq0asl = X60QexitExc_20;
                            return X60Qii_131.fld_0;}
                          ;
                          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_132 = all_0_funtz6gny(X60Qii_131.fld_1, NIM_FALSE);
                          if  (X60Qii_132.fld_0) {
                            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_21 = exc_0_sysvq0asl;
                            exc_0_sysvq0asl = NIM_NIL;
                            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_132);
                            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_131);
                            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_130);
                            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_126);
                            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_125);
                            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_124);
                            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_122);
                            eQdestroy_1_Iiy3zyh_con0ljxz8(X60Qii_100);
                            eQdestroy_1_Iiy3zyh_con0ljxz8(X60Qx_42);
                            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(x_0);
                            eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_0);
                            exc_0_sysvq0asl = X60QexitExc_21;
                            return X60Qii_132.fld_0;}
                          ;
                          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22 X60Qii_133 = toBool_0_funtz6gny(X60Qii_132.fld_1);
                          if  (X60Qii_133.fld_0) {
                            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_22 = exc_0_sysvq0asl;
                            exc_0_sysvq0asl = NIM_NIL;
                            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_132);
                            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_131);
                            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_130);
                            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_126);
                            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_125);
                            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_124);
                            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_122);
                            eQdestroy_1_Iiy3zyh_con0ljxz8(X60Qii_100);
                            eQdestroy_1_Iiy3zyh_con0ljxz8(X60Qx_42);
                            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(x_0);
                            eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_0);
                            exc_0_sysvq0asl = X60QexitExc_22;
                            return X60Qii_133.fld_0;}
                          ;
                          if  ((!X60Qii_133.fld_1)) {
                            {
                              failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
                                .bytes_0 = 0ull, .more_0 = NIM_NIL}
                              );}}
                          ;
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_132);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_131);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_130);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_126);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_125);
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_124);
                          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_122);}}
                      ;}
                    X60Qii_117 = ((NI64)(X60Qii_117 + IL64(1)));}
                  X60Qii_118 = len_6_Ianlwwu_con0ljxz8(X60Qii_101);
                  if (!(X60Qii_117 < X60Qii_118)) break;}}
              ;
              X60Qii_120: ;}
            X60Qii_116: ;
            eQdestroy_1_Iiy3zyh_con0ljxz8(X60Qii_100);}
          X60Qii_95 = ((NI64)(X60Qii_95 + IL64(1)));}
        X60Qii_96 = len_6_Ianlwwu_con0ljxz8(X60Qx_43);
        if (!(X60Qii_95 < X60Qii_96)) break;}}
    ;
    X60Qii_98: ;}
  XC2QXB4Qlx_5: ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_23 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroy_1_Iiy3zyh_con0ljxz8(X60Qx_42);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(x_0);
  eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_0);
  exc_0_sysvq0asl = X60QexitExc_23;
  return IL64(0);}
ErrorCode_0_sysvq0asl limits_1_tes7h07pm(void){
  X60Qt_0_IAarraySX44X54ypeX2e0X2edtyez3dct1S2_dtyez3dct1 X60QconstRefTemp_0 = (X60Qt_0_IAarraySX44X54ypeX2e0X2edtyez3dct1S2_dtyez3dct1){
    .a = {
      IL64(9), IL64(10)}}
  ;
  openArray_0_Io5vg5v1_con0ljxz8 X60Qx_58 = toOpenArray_0_Iqbmvbh1_dtyez3dct1((&X60QconstRefTemp_0));
  {
    NI64 X60Qii_134 = IL64(0);
    NI64 X60Qii_135 = len_6_Ianlwwu_con0ljxz8(X60Qx_58);
    if  (X60Qii_134 < X60Qii_135) {
      while  (NIM_TRUE) {
        {
          DType_0_dtyez3dct1* X60Qii_136 = getQ_11_I6o965cX60Qbody_0_tes7h07pm(X60Qx_58, X60Qii_134);
          {
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46loatX49nfoX2e0X2elimlgyv5e1_con0ljxz8 X60Qii_138 = finfo_0_limlgyv5e1((*X60Qii_136));
            if  (X60Qii_138.fld_0) {
              return X60Qii_138.fld_0;}
            ;
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_139 = ones_4_funtz6gny(IL64(1), (*X60Qii_136), IL64(0));
            if  (X60Qii_139.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_24 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_139);
              exc_0_sysvq0asl = X60QexitExc_24;
              return X60Qii_139.fld_0;}
            ;
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_0 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_139.fld_1);
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_140 = plusQ_1_opeox9hqg(X60Qxc_0, X60Qii_138.fld_1.eps_0);
            if  (X60Qii_140.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_25 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_140);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_139);
              exc_0_sysvq0asl = X60QexitExc_25;
              return X60Qii_140.fld_0;}
            ;
            Index_0_braz3ue8c X60Qii_141 = toIndex_0_braz3ue8c(IL64(0));
            X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm X60QconstRefTemp_1 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm){
              .a = {
                X60Qii_141}}
            ;
            openArray_0_Iud7g38_ans73xenm X60Qii_142 = toOpenArray_0_Injszpv1_ans73xenm((&X60QconstRefTemp_1));
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_143 = index_0_braz3ue8c(X60Qii_140.fld_1, X60Qii_142);
            if  (X60Qii_143.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_26 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_143);
              eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_141));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_140);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_139);
              exc_0_sysvq0asl = X60QexitExc_26;
              return X60Qii_143.fld_0;}
            ;
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qii_144 = toFloat_0_funtz6gny(X60Qii_143.fld_1);
            if  (X60Qii_144.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_27 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_143);
              eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_141));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_140);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_139);
              exc_0_sysvq0asl = X60QexitExc_27;
              return X60Qii_144.fld_0;}
            ;
            if  ((!(1.0 < X60Qii_144.fld_1))) {
              {
                failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
                  .bytes_0 = 0ull, .more_0 = NIM_NIL}
                );}}
            ;
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_1 = X60Qii_139.fld_1;
            eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm((&X60Qii_139.fld_1));
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_145 = plusQ_1_opeox9hqg(X60Qtmp_1, ((NF64)(X60Qii_138.fld_1.eps_0 / 2.0)));
            if  (X60Qii_145.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_28 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_145);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_143);
              eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_141));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_140);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_139);
              exc_0_sysvq0asl = X60QexitExc_28;
              return X60Qii_145.fld_0;}
            ;
            Index_0_braz3ue8c X60Qii_146 = toIndex_0_braz3ue8c(IL64(0));
            X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm X60QconstRefTemp_2 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm){
              .a = {
                X60Qii_146}}
            ;
            openArray_0_Iud7g38_ans73xenm X60Qii_147 = toOpenArray_0_Injszpv1_ans73xenm((&X60QconstRefTemp_2));
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_148 = index_0_braz3ue8c(X60Qii_145.fld_1, X60Qii_147);
            if  (X60Qii_148.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_29 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_148);
              eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_146));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_145);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_143);
              eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_141));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_140);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_139);
              exc_0_sysvq0asl = X60QexitExc_29;
              return X60Qii_148.fld_0;}
            ;
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qii_149 = toFloat_0_funtz6gny(X60Qii_148.fld_1);
            if  (X60Qii_149.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_30 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_148);
              eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_146));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_145);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_143);
              eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_141));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_140);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_139);
              exc_0_sysvq0asl = X60QexitExc_30;
              return X60Qii_149.fld_0;}
            ;
            if  ((!(X60Qii_149.fld_1 == 1.0))) {
              {
                failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
                  .bytes_0 = 0ull, .more_0 = NIM_NIL}
                );}}
            ;
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_150 = asarray_4_funtz6gny(X60Qii_138.fld_1.max_0, (*X60Qii_136), IL64(0));
            if  (X60Qii_150.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_31 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_150);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_148);
              eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_146));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_145);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_143);
              eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_141));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_140);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_139);
              exc_0_sysvq0asl = X60QexitExc_31;
              return X60Qii_150.fld_0;}
            ;
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_2 = X60Qii_150.fld_1;
            eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm((&X60Qii_150.fld_1));
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_151 = starQ_1_opeox9hqg(X60Qtmp_2, 2.0);
            if  (X60Qii_151.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_32 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_151);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_150);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_148);
              eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_146));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_145);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_143);
              eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_141));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_140);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_139);
              exc_0_sysvq0asl = X60QexitExc_32;
              return X60Qii_151.fld_0;}
            ;
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_152 = isfinite_0_funtz6gny(X60Qii_151.fld_1);
            if  (X60Qii_152.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_33 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_152);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_151);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_150);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_148);
              eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_146));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_145);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_143);
              eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_141));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_140);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_139);
              exc_0_sysvq0asl = X60QexitExc_33;
              return X60Qii_152.fld_0;}
            ;
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22 X60Qii_153 = toBool_0_funtz6gny(X60Qii_152.fld_1);
            if  (X60Qii_153.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_34 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_152);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_151);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_150);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_148);
              eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_146));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_145);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_143);
              eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_141));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_140);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_139);
              exc_0_sysvq0asl = X60QexitExc_34;
              return X60Qii_153.fld_0;}
            ;
            if  ((!(!X60Qii_153.fld_1))) {
              {
                failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
                  .bytes_0 = 0ull, .more_0 = NIM_NIL}
                );}}
            ;
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_154 = zeros_4_funtz6gny(IL64(3), (*X60Qii_136), IL64(0));
            if  (X60Qii_154.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_35 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_154);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_152);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_151);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_150);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_148);
              eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_146));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_145);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_143);
              eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_141));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_140);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_139);
              exc_0_sysvq0asl = X60QexitExc_35;
              return X60Qii_154.fld_0;}
            ;
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46loatX49nfoX2e0X2elimlgyv5e1_con0ljxz8 X60Qii_155 = finfo_1_limlgyv5e1(X60Qii_154.fld_1);
            if  (X60Qii_155.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_36 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_154);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_152);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_151);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_150);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_148);
              eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_146));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_145);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_143);
              eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_141));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_140);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_139);
              exc_0_sysvq0asl = X60QexitExc_36;
              return X60Qii_155.fld_0;}
            ;
            if  ((!(X60Qii_155.fld_1.max_0 == X60Qii_138.fld_1.max_0))) {
              {
                failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
                  .bytes_0 = 0ull, .more_0 = NIM_NIL}
                );}}
            ;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_154);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_152);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_151);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_150);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_148);
            eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_146));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_145);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_143);
            eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qii_141));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_140);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_139);}
          X60Qii_134 = ((NI64)(X60Qii_134 + IL64(1)));}
        X60Qii_135 = len_6_Ianlwwu_con0ljxz8(X60Qx_58);
        if (!(X60Qii_134 < X60Qii_135)) break;}}
    ;
    X60Qii_137: ;}
  XC2QXB4Qlx_1: ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46loatX49nfoX2e0X2elimlgyv5e1_con0ljxz8 X60Qx_75 = finfo_0_limlgyv5e1(IL64(12));
  if  (X60Qx_75.fld_0) {
    return X60Qx_75.fld_0;}
  ;
  if  ((!(X60Qx_75.fld_1.dtype_0 == IL64(10)))) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  {
    NB8 failed_0 = NIM_FALSE;
    ErrorCode_0_sysvq0asl X60Qcode_3;
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46loatX49nfoX2e0X2elimlgyv5e1_con0ljxz8 X60Qx_78 = finfo_0_limlgyv5e1(IL64(1));
        if  (X60Qx_78.fld_0) {
          X60Qcode_3 = X60Qx_78.fld_0;
          goto X60Qexlab_0;}
        ;}}
    goto X60Qexend_1;
    X60Qexlab_0: ;
    {
      {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_3 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7h07pm(exc_0_sysvq0asl);
        eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7h07pm(exc_0_sysvq0asl);
        exc_0_sysvq0asl = NIM_NIL;
        if  ((!(X60Qerr_3 != NIM_NIL))) {
          goto XC2QXB4Qcl_5;}
        ;
        XC2QXB4Qcz_6: ;
        NB8 X60Qxc_1;
        Rtti_0_sysvq0asl* X60QvtableTemp_0;
        if  (((void*)X60Qerr_3) == NIM_NIL) {
          X60Qxc_1 = NIM_TRUE;}
        else {
          X60QvtableTemp_0 = (*X60Qerr_3).d_00.Q.vt_00;
          NB8 X60Qxc_2;
          if  (IL64(2) < (*X60QvtableTemp_0).dl_0) {
            X60Qxc_2 = ((*X60QvtableTemp_0).dy_0[IL64(2)] == 3844623395ull);}
          else {
            X60Qxc_2 = NIM_FALSE;}
          ;
          X60Qxc_1 = X60Qxc_2;}
        ;
        if  ((!X60Qxc_1)) {
          goto XC2QXB4Qcl_5;}
        ;
        XC2QXB4Qct_3: ;
        {
          failed_0 = NIM_TRUE;}
        goto XC2QXB4Qce_4;
        XC2QXB4Qcl_5: ;
        {
          eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7h07pm(exc_0_sysvq0asl);
          exc_0_sysvq0asl = X60Qerr_3;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_37 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          exc_0_sysvq0asl = X60QexitExc_37;
          return X60Qcode_3;}
        XC2QXB4Qce_4: ;
        eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7h07pm(X60Qerr_3);}}
    X60Qexend_1: ;
    if  ((!failed_0)) {
      {
        goto X60QL_77;}}
    ;
    {
      NB8 failed_1 = NIM_FALSE;
      ErrorCode_0_sysvq0asl X60Qcode_4;
      {
        {
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46loatX49nfoX2e0X2elimlgyv5e1_con0ljxz8 X60Qx_79 = finfo_0_limlgyv5e1(IL64(0));
          if  (X60Qx_79.fld_0) {
            X60Qcode_4 = X60Qx_79.fld_0;
            goto X60Qexlab_2;}
          ;}}
      goto X60Qexend_3;
      X60Qexlab_2: ;
      {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_4 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7h07pm(exc_0_sysvq0asl);
          eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7h07pm(exc_0_sysvq0asl);
          exc_0_sysvq0asl = NIM_NIL;
          if  ((!(X60Qerr_4 != NIM_NIL))) {
            goto XC2QXB4Qcl_9;}
          ;
          XC2QXB4Qcz_10: ;
          NB8 X60Qxc_3;
          Rtti_0_sysvq0asl* X60QvtableTemp_1;
          if  (((void*)X60Qerr_4) == NIM_NIL) {
            X60Qxc_3 = NIM_TRUE;}
          else {
            X60QvtableTemp_1 = (*X60Qerr_4).d_00.Q.vt_00;
            NB8 X60Qxc_4;
            if  (IL64(2) < (*X60QvtableTemp_1).dl_0) {
              X60Qxc_4 = ((*X60QvtableTemp_1).dy_0[IL64(2)] == 3844623395ull);}
            else {
              X60Qxc_4 = NIM_FALSE;}
            ;
            X60Qxc_3 = X60Qxc_4;}
          ;
          if  ((!X60Qxc_3)) {
            goto XC2QXB4Qcl_9;}
          ;
          XC2QXB4Qct_7: ;
          {
            failed_1 = NIM_TRUE;}
          goto XC2QXB4Qce_8;
          XC2QXB4Qcl_9: ;
          {
            eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7h07pm(exc_0_sysvq0asl);
            exc_0_sysvq0asl = X60Qerr_4;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_38 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            exc_0_sysvq0asl = X60QexitExc_38;
            return X60Qcode_4;}
          XC2QXB4Qce_8: ;
          eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7h07pm(X60Qerr_4);}}
      X60Qexend_3: ;
      if  ((!failed_1)) {
        {
          goto X60QL_77;}}
      ;}
    {
      NB8 failed_2 = NIM_FALSE;
      ErrorCode_0_sysvq0asl X60Qcode_5;
      {
        {
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ntX49nfoX2e0X2elimlgyv5e1_con0ljxz8 X60Qx_80 = iinfo_0_limlgyv5e1(IL64(10));
          if  (X60Qx_80.fld_0) {
            X60Qcode_5 = X60Qx_80.fld_0;
            goto X60Qexlab_4;}
          ;}}
      goto X60Qexend_5;
      X60Qexlab_4: ;
      {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_5 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7h07pm(exc_0_sysvq0asl);
          eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7h07pm(exc_0_sysvq0asl);
          exc_0_sysvq0asl = NIM_NIL;
          if  ((!(X60Qerr_5 != NIM_NIL))) {
            goto XC2QXB4Qcl_13;}
          ;
          XC2QXB4Qcz_14: ;
          NB8 X60Qxc_5;
          Rtti_0_sysvq0asl* X60QvtableTemp_2;
          if  (((void*)X60Qerr_5) == NIM_NIL) {
            X60Qxc_5 = NIM_TRUE;}
          else {
            X60QvtableTemp_2 = (*X60Qerr_5).d_00.Q.vt_00;
            NB8 X60Qxc_6;
            if  (IL64(2) < (*X60QvtableTemp_2).dl_0) {
              X60Qxc_6 = ((*X60QvtableTemp_2).dy_0[IL64(2)] == 3844623395ull);}
            else {
              X60Qxc_6 = NIM_FALSE;}
            ;
            X60Qxc_5 = X60Qxc_6;}
          ;
          if  ((!X60Qxc_5)) {
            goto XC2QXB4Qcl_13;}
          ;
          XC2QXB4Qct_11: ;
          {
            failed_2 = NIM_TRUE;}
          goto XC2QXB4Qce_12;
          XC2QXB4Qcl_13: ;
          {
            eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7h07pm(exc_0_sysvq0asl);
            exc_0_sysvq0asl = X60Qerr_5;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_39 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            exc_0_sysvq0asl = X60QexitExc_39;
            return X60Qcode_5;}
          XC2QXB4Qce_12: ;
          eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7h07pm(X60Qerr_5);}}
      X60Qexend_5: ;
      if  ((!failed_2)) {
        {
          goto X60QL_77;}}
      ;}
    {
      NB8 failed_3 = NIM_FALSE;
      ErrorCode_0_sysvq0asl X60Qcode_6;
      {
        {
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ntX49nfoX2e0X2elimlgyv5e1_con0ljxz8 X60Qx_81 = iinfo_0_limlgyv5e1(IL64(0));
          if  (X60Qx_81.fld_0) {
            X60Qcode_6 = X60Qx_81.fld_0;
            goto X60Qexlab_6;}
          ;}}
      goto X60Qexend_7;
      X60Qexlab_6: ;
      {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_6 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7h07pm(exc_0_sysvq0asl);
          eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7h07pm(exc_0_sysvq0asl);
          exc_0_sysvq0asl = NIM_NIL;
          if  ((!(X60Qerr_6 != NIM_NIL))) {
            goto XC2QXB4Qcl_17;}
          ;
          XC2QXB4Qcz_18: ;
          NB8 X60Qxc_7;
          Rtti_0_sysvq0asl* X60QvtableTemp_3;
          if  (((void*)X60Qerr_6) == NIM_NIL) {
            X60Qxc_7 = NIM_TRUE;}
          else {
            X60QvtableTemp_3 = (*X60Qerr_6).d_00.Q.vt_00;
            NB8 X60Qxc_8;
            if  (IL64(2) < (*X60QvtableTemp_3).dl_0) {
              X60Qxc_8 = ((*X60QvtableTemp_3).dy_0[IL64(2)] == 3844623395ull);}
            else {
              X60Qxc_8 = NIM_FALSE;}
            ;
            X60Qxc_7 = X60Qxc_8;}
          ;
          if  ((!X60Qxc_7)) {
            goto XC2QXB4Qcl_17;}
          ;
          XC2QXB4Qct_15: ;
          {
            failed_3 = NIM_TRUE;}
          goto XC2QXB4Qce_16;
          XC2QXB4Qcl_17: ;
          {
            eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7h07pm(exc_0_sysvq0asl);
            exc_0_sysvq0asl = X60Qerr_6;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_40 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            exc_0_sysvq0asl = X60QexitExc_40;
            return X60Qcode_6;}
          XC2QXB4Qce_16: ;
          eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7h07pm(X60Qerr_6);}}
      X60Qexend_7: ;
      if  (failed_3) {
        {
          goto X60QL_76;}}
      ;}
    X60QL_77: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );}
  X60QL_76: ;
  NamespaceInfo_0_limlgyv5e1 X60Qx_82 = arrayNamespaceInfo_0_limlgyv5e1();
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX490u83w21_con0ljxz8 X60Qx_83 = dtypes_3_limlgyv5e1(X60Qx_82, (string_0_sysvq0asl){
    .bytes_0 = 7021788454466775550ull, .more_0 = (&strlit_0_I13196312720609178253_con0ljxz8)}
  , IL64(0));
  if  (X60Qx_83.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_41 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX490u83w21_0_tes7h07pm(X60Qx_83);
    exc_0_sysvq0asl = X60QexitExc_41;
    return X60Qx_83.fld_0;}
  ;
  openArray_0_Io5vg5v1_con0ljxz8 X60Qx_84 = toOpenArray_1_I25wsd_con0ljxz8((&X60Qx_83.fld_1));
  {
    NI64 X60Qii_156 = IL64(0);
    NI64 X60Qii_157 = len_6_Ianlwwu_con0ljxz8(X60Qx_84);
    if  (X60Qii_156 < X60Qii_157) {
      while  (NIM_TRUE) {
        {
          DType_0_dtyez3dct1* X60Qii_158 = getQ_11_I6o965cX60Qbody_0_tes7h07pm(X60Qx_84, X60Qii_156);
          {
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ntX49nfoX2e0X2elimlgyv5e1_con0ljxz8 X60Qii_160 = iinfo_0_limlgyv5e1((*X60Qii_158));
            if  (X60Qii_160.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_42 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX490u83w21_0_tes7h07pm(X60Qx_83);
              exc_0_sysvq0asl = X60QexitExc_42;
              return X60Qii_160.fld_0;}
            ;
            seq_0_Iotb7mc_alg6wab0a X60Qii_161 = newSeqUninit_0_I7whkjh1X60Qbody_0_tes7h07pm(IL64(0));
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_162 = filled_0_bachjlq201((*X60Qii_158), X60Qii_161, (&X60Qii_160.fld_1.max_0), IL64(0));
            if  (X60Qii_162.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_43 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_162);
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_161);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX490u83w21_0_tes7h07pm(X60Qx_83);
              exc_0_sysvq0asl = X60QexitExc_43;
              return X60Qii_162.fld_0;}
            ;
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_9 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_162.fld_1);
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_163 = plusQ_2_opeox9hqg(X60Qxc_9, IL64(1));
            if  (X60Qii_163.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_44 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_163);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_162);
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_161);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX490u83w21_0_tes7h07pm(X60Qx_83);
              exc_0_sysvq0asl = X60QexitExc_44;
              return X60Qii_163.fld_0;}
            ;
            seq_0_Iotb7mc_alg6wab0a X60Qii_164 = newSeqUninit_0_I7whkjh1X60Qbody_0_tes7h07pm(IL64(0));
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_165 = filled_0_bachjlq201((*X60Qii_158), X60Qii_164, (&X60Qii_160.fld_1.min_0), IL64(0));
            if  (X60Qii_165.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_45 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_165);
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_164);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_163);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_162);
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_161);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX490u83w21_0_tes7h07pm(X60Qx_83);
              exc_0_sysvq0asl = X60QexitExc_45;
              return X60Qii_165.fld_0;}
            ;
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_166 = eqQ_0_opeox9hqg(X60Qii_163.fld_1, X60Qii_165.fld_1);
            if  (X60Qii_166.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_46 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_166);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_165);
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_164);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_163);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_162);
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_161);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX490u83w21_0_tes7h07pm(X60Qx_83);
              exc_0_sysvq0asl = X60QexitExc_46;
              return X60Qii_166.fld_0;}
            ;
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22 X60Qii_167 = toBool_0_funtz6gny(X60Qii_166.fld_1);
            if  (X60Qii_167.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_47 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_166);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_165);
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_164);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_163);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_162);
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_161);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX490u83w21_0_tes7h07pm(X60Qx_83);
              exc_0_sysvq0asl = X60QexitExc_47;
              return X60Qii_167.fld_0;}
            ;
            if  ((!X60Qii_167.fld_1)) {
              {
                failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
                  .bytes_0 = 0ull, .more_0 = NIM_NIL}
                );}}
            ;
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ntX49nfoX2e0X2elimlgyv5e1_con0ljxz8 X60Qii_168 = iinfo_1_limlgyv5e1(X60Qii_162.fld_1);
            if  (X60Qii_168.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_48 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_166);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_165);
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_164);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_163);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_162);
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_161);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX490u83w21_0_tes7h07pm(X60Qx_83);
              exc_0_sysvq0asl = X60QexitExc_48;
              return X60Qii_168.fld_0;}
            ;
            NI64 X60Qii_169 = bits_0_dtyez3dct1((*X60Qii_158));
            if  ((!(X60Qii_168.fld_1.bits_0 == X60Qii_169))) {
              {
                failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
                  .bytes_0 = 0ull, .more_0 = NIM_NIL}
                );}}
            ;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_166);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_165);
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_164);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_163);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_162);
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_161);}
          X60Qii_156 = ((NI64)(X60Qii_156 + IL64(1)));}
        X60Qii_157 = len_6_Ianlwwu_con0ljxz8(X60Qx_84);
        if (!(X60Qii_156 < X60Qii_157)) break;}}
    ;
    X60Qii_159: ;}
  XC2QXB4Qlx_19: ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_49 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX490u83w21_0_tes7h07pm(X60Qx_83);
  exc_0_sysvq0asl = X60QexitExc_49;
  return IL64(0);}
ErrorCode_0_sysvq0asl types_0_tes7h07pm(void){
  seq_0_Iotb7mc_alg6wab0a X60Qx_93 = atQ_0_Igs0bam1_ans73xenm((X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
    .a = {
      IL64(1), IL64(2)}}
  );
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_94 = toOpenArray_1_I0f1kd4_ans73xenm((&X60Qx_93));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm a_5 = asarray_1_Ie0g99i1_tes0spfyb(X60Qx_94, IL64(1), IL64(0));
  if  (a_5.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_50 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(a_5);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_93);
    exc_0_sysvq0asl = X60QexitExc_50;
    return a_5.fld_0;}
  ;
  seq_0_Izimvvd1_ans73xenm X60Qx_95 = atQ_0_Ijmawcr1_ask8eew22((X60Qt_0_IAarrayAfS64ZS1_ask8eew22){
    .a = {
      0.5}}
  );
  openArray_0_I8jqt5c1_ask5c81m5 X60Qx_96 = toOpenArray_1_I4quhor1_ask8eew22((&X60Qx_95));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm x_6 = asarray_1_Iun5roa1_tes0spfyb(X60Qx_96, IL64(9), IL64(0));
  if  (x_6.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_51 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(x_6);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_95);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(a_5);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_93);
    exc_0_sysvq0asl = X60QexitExc_51;
    return x_6.fld_0;}
  ;
  {
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44X54ypeX2e0X2edtyez3dct1_cheybldiy1 X60Qx_99 = resultType_0_limlgyv5e1(a_5.fld_1, x_6.fld_1);
    if  (X60Qx_99.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_52 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(x_6);
      eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_95);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(a_5);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_93);
      exc_0_sysvq0asl = X60QexitExc_52;
      return X60Qx_99.fld_0;}
    ;
    if  ((!(X60Qx_99.fld_1 == IL64(9)))) {
      {
        goto X60QL_98;}}
    ;
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44X54ypeX2e0X2edtyez3dct1_cheybldiy1 X60Qx_100 = resultType_1_limlgyv5e1(a_5.fld_1, IL64(3));
      if  (X60Qx_100.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_53 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(x_6);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_95);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(a_5);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_93);
        exc_0_sysvq0asl = X60QexitExc_53;
        return X60Qx_100.fld_0;}
      ;
      if  ((!(X60Qx_100.fld_1 == IL64(3)))) {
        {
          goto X60QL_98;}}
      ;}
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44X54ypeX2e0X2edtyez3dct1_cheybldiy1 X60Qx_101 = resultType_2_limlgyv5e1(IL64(3), x_6.fld_1);
      if  (X60Qx_101.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_54 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(x_6);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_95);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(a_5);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_93);
        exc_0_sysvq0asl = X60QexitExc_54;
        return X60Qx_101.fld_0;}
      ;
      if  (X60Qx_101.fld_1 == IL64(10)) {
        {
          goto X60QL_97;}}
      ;}
    X60QL_98: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );}
  X60QL_97: ;
  {
    DType_0_dtyez3dct1 X60Qx_104 = resultType_10_limlgyv5e1(a_5.fld_1, IL64(1));
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_10 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(a_5.fld_1);
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_105 = plusQ_2_opeox9hqg(X60Qxc_10, IL64(1));
    if  (X60Qx_105.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_55 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_105);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(x_6);
      eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_95);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(a_5);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_93);
      exc_0_sysvq0asl = X60QexitExc_55;
      return X60Qx_105.fld_0;}
    ;
    DType_0_dtyez3dct1 X60Qx_106 = dtype_0_bachjlq201(X60Qx_105.fld_1);
    if  ((!(X60Qx_104 == X60Qx_106))) {
      {
        goto X60QL_103;}}
    ;
    {
      DType_0_dtyez3dct1 X60Qx_107 = resultType_8_limlgyv5e1(a_5.fld_1, 0.5);
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_11 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(a_5.fld_1);
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_108 = plusQ_1_opeox9hqg(X60Qxc_11, 0.5);
      if  (X60Qx_108.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_56 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_108);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_105);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(x_6);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_95);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(a_5);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_93);
        exc_0_sysvq0asl = X60QexitExc_56;
        return X60Qx_108.fld_0;}
      ;
      DType_0_dtyez3dct1 X60Qx_109 = dtype_0_bachjlq201(X60Qx_108.fld_1);
      if  ((!(X60Qx_107 == X60Qx_109))) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_57 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_108);
          exc_0_sysvq0asl = X60QexitExc_57;
          goto X60QL_103;}}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_108);}
    {
      DType_0_dtyez3dct1 X60Qx_110 = resultType_8_limlgyv5e1(x_6.fld_1, 0.5);
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_12 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(x_6.fld_1);
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_111 = plusQ_1_opeox9hqg(X60Qxc_12, 0.5);
      if  (X60Qx_111.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_58 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_111);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_105);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(x_6);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_95);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(a_5);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_93);
        exc_0_sysvq0asl = X60QexitExc_58;
        return X60Qx_111.fld_0;}
      ;
      DType_0_dtyez3dct1 X60Qx_112 = dtype_0_bachjlq201(X60Qx_111.fld_1);
      if  (X60Qx_110 == X60Qx_112) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_59 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_111);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_105);
          exc_0_sysvq0asl = X60QexitExc_59;
          goto X60QL_102;}}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_111);}
    X60QL_103: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_105);}
  X60QL_102: ;
  {
    DType_0_dtyez3dct1 X60Qx_115 = resultType_11_limlgyv5e1(a_5.fld_1, NIM_TRUE);
    if  ((!(X60Qx_115 == IL64(1)))) {
      {
        goto X60QL_114;}}
    ;
    {
      DType_0_dtyez3dct1 X60Qx_116 = resultType_10_limlgyv5e1(x_6.fld_1, IL64(1));
      if  (X60Qx_116 == IL64(9)) {
        {
          goto X60QL_113;}}
      ;}
    X60QL_114: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );}
  X60QL_113: ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_117 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
    .a = {
      IL64(1)}}
  );
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_118 = toOpenArray_1_I0f1kd4_ans73xenm((&X60Qx_117));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_119 = asarray_1_Ie0g99i1_tes0spfyb(X60Qx_118, IL64(6), IL64(0));
  if  (X60Qx_119.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_60 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_119);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_117);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(x_6);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_95);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(a_5);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_93);
    exc_0_sysvq0asl = X60QexitExc_60;
    return X60Qx_119.fld_0;}
  ;
  X60Qt_0_IAarrayArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZS3_elef3abwb1 X60QconstRefTemp_0 = (X60Qt_0_IAarrayArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZS3_elef3abwb1){
    .a = {
      a_5.fld_1, X60Qx_119.fld_1, x_6.fld_1}}
  ;
  openArray_0_Ilo3aqy1_ans73xenm X60Qx_120 = toOpenArray_0_I4jpusc_funtz6gny((&X60QconstRefTemp_0));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44X54ypeX2e0X2edtyez3dct1_cheybldiy1 X60Qx_121 = resultType_3_limlgyv5e1(X60Qx_120);
  if  (X60Qx_121.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_61 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_119);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_117);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(x_6);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_95);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(a_5);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_93);
    exc_0_sysvq0asl = X60QexitExc_61;
    return X60Qx_121.fld_0;}
  ;
  if  ((!(X60Qx_121.fld_1 == IL64(9)))) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  X60Qt_0_IAarraySX44X54ypeX2e0X2edtyez3dct1S3_tes7h07pm X60QconstRefTemp_1 = (X60Qt_0_IAarraySX44X54ypeX2e0X2edtyez3dct1S3_tes7h07pm){
    .a = {
      IL64(8), IL64(1), IL64(9)}}
  ;
  openArray_0_Io5vg5v1_con0ljxz8 X60Qx_122 = toOpenArray_0_I6tpv8c1_tes7h07pm((&X60QconstRefTemp_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44X54ypeX2e0X2edtyez3dct1_cheybldiy1 X60Qx_123 = resultType_1_dtyez3dct1(X60Qx_122);
  if  (X60Qx_123.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_62 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_119);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_117);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(x_6);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_95);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(a_5);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_93);
    exc_0_sysvq0asl = X60QexitExc_62;
    return X60Qx_123.fld_0;}
  ;
  if  ((!(X60Qx_123.fld_1 == IL64(10)))) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  {
    NB8 failed_4 = NIM_FALSE;
    ErrorCode_0_sysvq0asl X60Qcode_7;
    {
      {
        X60Qt_0_IAarraySX44X54ypeX2e0X2edtyez3dct1S2_dtyez3dct1 X60QconstRefTemp_2 = (X60Qt_0_IAarraySX44X54ypeX2e0X2edtyez3dct1S2_dtyez3dct1){
          .a = {
            IL64(8), IL64(1)}}
        ;
        openArray_0_Io5vg5v1_con0ljxz8 X60Qx_126 = toOpenArray_0_Iqbmvbh1_dtyez3dct1((&X60QconstRefTemp_2));
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44X54ypeX2e0X2edtyez3dct1_cheybldiy1 X60Qx_127 = resultType_1_dtyez3dct1(X60Qx_126);
        if  (X60Qx_127.fld_0) {
          X60Qcode_7 = X60Qx_127.fld_0;
          goto X60Qexlab_0;}
        ;}}
    goto X60Qexend_1;
    X60Qexlab_0: ;
    {
      {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_7 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7h07pm(exc_0_sysvq0asl);
        eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7h07pm(exc_0_sysvq0asl);
        exc_0_sysvq0asl = NIM_NIL;
        if  ((!(X60Qerr_7 != NIM_NIL))) {
          goto XC2QXB4Qcl_3;}
        ;
        XC2QXB4Qcz_4: ;
        NB8 X60Qxc_13;
        Rtti_0_sysvq0asl* X60QvtableTemp_4;
        if  (((void*)X60Qerr_7) == NIM_NIL) {
          X60Qxc_13 = NIM_TRUE;}
        else {
          X60QvtableTemp_4 = (*X60Qerr_7).d_00.Q.vt_00;
          NB8 X60Qxc_14;
          if  (IL64(2) < (*X60QvtableTemp_4).dl_0) {
            X60Qxc_14 = ((*X60QvtableTemp_4).dy_0[IL64(2)] == 3844623395ull);}
          else {
            X60Qxc_14 = NIM_FALSE;}
          ;
          X60Qxc_13 = X60Qxc_14;}
        ;
        if  ((!X60Qxc_13)) {
          goto XC2QXB4Qcl_3;}
        ;
        XC2QXB4Qct_1: ;
        {
          failed_4 = NIM_TRUE;}
        goto XC2QXB4Qce_2;
        XC2QXB4Qcl_3: ;
        {
          eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7h07pm(exc_0_sysvq0asl);
          exc_0_sysvq0asl = X60Qerr_7;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_63 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_119);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_117);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(x_6);
          eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_95);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(a_5);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_93);
          exc_0_sysvq0asl = X60QexitExc_63;
          return X60Qcode_7;}
        XC2QXB4Qce_2: ;
        eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7h07pm(X60Qerr_7);}}
    X60Qexend_1: ;
    if  ((!failed_4)) {
      {
        goto X60QL_125;}}
    ;
    {
      NB8 failed_5 = NIM_FALSE;
      ErrorCode_0_sysvq0asl X60Qcode_8;
      {
        {
          X60Qt_0_IAarraySX44X54ypeX2e0X2edtyez3dct1S3_tes7h07pm X60QconstRefTemp_3 = (X60Qt_0_IAarraySX44X54ypeX2e0X2edtyez3dct1S3_tes7h07pm){
            .a = {
              IL64(8), IL64(0), IL64(4)}}
          ;
          openArray_0_Io5vg5v1_con0ljxz8 X60Qx_128 = toOpenArray_0_I6tpv8c1_tes7h07pm((&X60QconstRefTemp_3));
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX44X54ypeX2e0X2edtyez3dct1_cheybldiy1 X60Qx_129 = resultType_1_dtyez3dct1(X60Qx_128);
          if  (X60Qx_129.fld_0) {
            X60Qcode_8 = X60Qx_129.fld_0;
            goto X60Qexlab_2;}
          ;}}
      goto X60Qexend_3;
      X60Qexlab_2: ;
      {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_8 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7h07pm(exc_0_sysvq0asl);
          eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7h07pm(exc_0_sysvq0asl);
          exc_0_sysvq0asl = NIM_NIL;
          if  ((!(X60Qerr_8 != NIM_NIL))) {
            goto XC2QXB4Qcl_7;}
          ;
          XC2QXB4Qcz_8: ;
          NB8 X60Qxc_15;
          Rtti_0_sysvq0asl* X60QvtableTemp_5;
          if  (((void*)X60Qerr_8) == NIM_NIL) {
            X60Qxc_15 = NIM_TRUE;}
          else {
            X60QvtableTemp_5 = (*X60Qerr_8).d_00.Q.vt_00;
            NB8 X60Qxc_16;
            if  (IL64(2) < (*X60QvtableTemp_5).dl_0) {
              X60Qxc_16 = ((*X60QvtableTemp_5).dy_0[IL64(2)] == 3844623395ull);}
            else {
              X60Qxc_16 = NIM_FALSE;}
            ;
            X60Qxc_15 = X60Qxc_16;}
          ;
          if  ((!X60Qxc_15)) {
            goto XC2QXB4Qcl_7;}
          ;
          XC2QXB4Qct_5: ;
          {
            failed_5 = NIM_TRUE;}
          goto XC2QXB4Qce_6;
          XC2QXB4Qcl_7: ;
          {
            eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7h07pm(exc_0_sysvq0asl);
            exc_0_sysvq0asl = X60Qerr_8;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_64 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_119);
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_117);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(x_6);
            eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_95);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(a_5);
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_93);
            exc_0_sysvq0asl = X60QexitExc_64;
            return X60Qcode_8;}
          XC2QXB4Qce_6: ;
          eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7h07pm(X60Qerr_8);}}
      X60Qexend_3: ;
      if  (failed_5) {
        {
          goto X60QL_124;}}
      ;}
    X60QL_125: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );}
  X60QL_124: ;
  {
    NB8 X60Qx_132 = canCast_0_limlgyv5e1(a_5.fld_1, IL64(2));
    if  ((!X60Qx_132)) {
      {
        goto X60QL_131;}}
    ;
    {
      NB8 X60Qx_133 = canCast_0_limlgyv5e1(a_5.fld_1, IL64(5));
      if  (X60Qx_133) {
        {
          goto X60QL_131;}}
      ;}
    {
      NB8 X60Qx_134 = canCast_0_dtyez3dct1(IL64(4), IL64(8));
      if  ((!X60Qx_134)) {
        {
          goto X60QL_130;}}
      ;}
    X60QL_131: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );}
  X60QL_130: ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_65 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_119);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_117);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(x_6);
  eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_95);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(a_5);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_93);
  exc_0_sysvq0asl = X60QexitExc_65;
  return IL64(0);}
ErrorCode_0_sysvq0asl folds_0_tes7h07pm(void){
  seq_0_Iotb7mc_alg6wab0a X60Qx_135 = atQ_0_Icox7x61_ask8eew22((X60Qt_0_IAarrayAiS64ZS3_ask8eew22){
    .a = {
      IL64(100), IL64(100), IL64(100)}}
  );
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_136 = toOpenArray_1_I0f1kd4_ans73xenm((&X60Qx_135));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm small_0 = asarray_1_Ie0g99i1_tes0spfyb(X60Qx_136, IL64(1), IL64(0));
  if  (small_0.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_66 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(small_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_135);
    exc_0_sysvq0asl = X60QexitExc_66;
    return small_0.fld_0;}
  ;
  {
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_139 = sum_3_funtz6gny(small_0.fld_1, IL64(1), NIM_FALSE);
    if  (X60Qx_139.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_67 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_139);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(small_0);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_135);
      exc_0_sysvq0asl = X60QexitExc_67;
      return X60Qx_139.fld_0;}
    ;
    DType_0_dtyez3dct1 X60Qx_140 = dtype_0_bachjlq201(X60Qx_139.fld_1);
    if  ((!(X60Qx_140 == IL64(1)))) {
      {
        goto X60QL_138;}}
    ;
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_141 = sum_3_funtz6gny(small_0.fld_1, IL64(1), NIM_FALSE);
      if  (X60Qx_141.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_68 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_141);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_139);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(small_0);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_135);
        exc_0_sysvq0asl = X60QexitExc_68;
        return X60Qx_141.fld_0;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 X60Qx_142 = toInt_0_funtz6gny(X60Qx_141.fld_1);
      if  (X60Qx_142.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_69 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_141);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_139);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(small_0);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_135);
        exc_0_sysvq0asl = X60QexitExc_69;
        return X60Qx_142.fld_0;}
      ;
      if  (X60Qx_142.fld_1 == IL64(44)) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_70 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_141);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_139);
          exc_0_sysvq0asl = X60QexitExc_70;
          goto X60QL_137;}}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_141);}
    X60QL_138: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_139);}
  X60QL_137: ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_143 = atQ_0_Igs0bam1_ans73xenm((X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
    .a = {
      IL64(100), IL64(100)}}
  );
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_144 = toOpenArray_1_I0f1kd4_ans73xenm((&X60Qx_143));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_145 = ones_0_funtz6gny(X60Qx_144, IL64(0));
  if  (X60Qx_145.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_71 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_145);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_143);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(small_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_135);
    exc_0_sysvq0asl = X60QexitExc_71;
    return X60Qx_145.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_146 = sum_3_funtz6gny(X60Qx_145.fld_1, IL64(9), NIM_TRUE);
  if  (X60Qx_146.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_72 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_146);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_145);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_143);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(small_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_135);
    exc_0_sysvq0asl = X60QexitExc_72;
    return X60Qx_146.fld_0;}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_147 = shape_0_bachjlq201(X60Qx_146.fld_1);
  seq_0_Iotb7mc_alg6wab0a X60Qx_148 = atQ_0_Igs0bam1_ans73xenm((X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
    .a = {
      IL64(1), IL64(1)}}
  );
  NB8 X60Qx_149 = eqQ_25_Iobtno91_con0ljxz8(X60Qx_147, X60Qx_148);
  if  ((!X60Qx_149)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_150 = atQ_0_Igs0bam1_ans73xenm((X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
    .a = {
      IL64(100), IL64(100)}}
  );
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_151 = toOpenArray_1_I0f1kd4_ans73xenm((&X60Qx_150));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_152 = ones_0_funtz6gny(X60Qx_151, IL64(0));
  if  (X60Qx_152.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_73 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_152);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_150);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_148);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_147);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_146);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_145);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_143);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(small_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_135);
    exc_0_sysvq0asl = X60QexitExc_73;
    return X60Qx_152.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_153 = sum_3_funtz6gny(X60Qx_152.fld_1, IL64(9), NIM_FALSE);
  if  (X60Qx_153.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_74 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_153);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_152);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_150);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_148);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_147);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_146);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_145);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_143);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(small_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_135);
    exc_0_sysvq0asl = X60QexitExc_74;
    return X60Qx_153.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qx_154 = toFloat_0_funtz6gny(X60Qx_153.fld_1);
  if  (X60Qx_154.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_75 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_153);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_152);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_150);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_148);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_147);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_146);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_145);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_143);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(small_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_135);
    exc_0_sysvq0asl = X60QexitExc_75;
    return X60Qx_154.fld_0;}
  ;
  if  ((!(X60Qx_154.fld_1 == 10000.0))) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_76 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_153);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_152);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_150);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_148);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_147);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_146);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_145);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_143);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(small_0);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_135);
  exc_0_sysvq0asl = X60QexitExc_76;
  return IL64(0);}
ErrorCode_0_sysvq0asl indices_0_tes7h07pm(void){
  seq_0_Iotb7mc_alg6wab0a X60Qx_155 = atQ_0_Icox7x61_ask8eew22((X60Qt_0_IAarrayAiS64ZS3_ask8eew22){
    .a = {
      IL64(30), IL64(10), IL64(20)}}
  );
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_156 = toOpenArray_1_I0f1kd4_ans73xenm((&X60Qx_155));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm a_10 = asarray_0_Ib5h0g11_ask8eew22(X60Qx_156, IL64(0));
  if  (a_10.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_77 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(a_10);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_155);
    exc_0_sysvq0asl = X60QexitExc_77;
    return a_10.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm order_0 = argsort_0_bachjlq201(a_10.fld_1, IL64(-1), NIM_FALSE, NIM_TRUE);
  if  (order_0.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_78 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(order_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(a_10);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_155);
    exc_0_sysvq0asl = X60QexitExc_78;
    return order_0.fld_0;}
  ;
  Index_0_braz3ue8c X60Qx_157 = toIndex_0_braz3ue8c(IL64(0));
  X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm X60QconstRefTemp_0 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm){
    .a = {
      X60Qx_157}}
  ;
  openArray_0_Iud7g38_ans73xenm X60Qx_158 = toOpenArray_0_Injszpv1_ans73xenm((&X60QconstRefTemp_0));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_159 = index_0_braz3ue8c(order_0.fld_1, X60Qx_158);
  if  (X60Qx_159.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_79 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_159);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_157));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(order_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(a_10);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_155);
    exc_0_sysvq0asl = X60QexitExc_79;
    return X60Qx_159.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_ask5c81m5 X60Qx_160 = toIndex_7_braz3ue8c(X60Qx_159.fld_1);
  if  (X60Qx_160.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_80 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_tes7h07pm((&X60Qx_160));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_159);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_157));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(order_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(a_10);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_155);
    exc_0_sysvq0asl = X60QexitExc_80;
    return X60Qx_160.fld_0;}
  ;
  X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm X60QconstRefTemp_1 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm){
    .a = {
      X60Qx_160.fld_1}}
  ;
  openArray_0_Iud7g38_ans73xenm X60Qx_161 = toOpenArray_0_Injszpv1_ans73xenm((&X60QconstRefTemp_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_162 = index_0_braz3ue8c(a_10.fld_1, X60Qx_161);
  if  (X60Qx_162.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_81 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_162);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_tes7h07pm((&X60Qx_160));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_159);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_157));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(order_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(a_10);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_155);
    exc_0_sysvq0asl = X60QexitExc_81;
    return X60Qx_162.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 X60Qx_163 = toInt_0_funtz6gny(X60Qx_162.fld_1);
  if  (X60Qx_163.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_82 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_162);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_tes7h07pm((&X60Qx_160));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_159);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_157));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(order_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(a_10);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_155);
    exc_0_sysvq0asl = X60QexitExc_82;
    return X60Qx_163.fld_0;}
  ;
  if  ((!(X60Qx_163.fld_1 == IL64(10)))) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  Index_0_braz3ue8c X60Qx_164 = toIndex_0_braz3ue8c(IL64(2));
  X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm X60QconstRefTemp_2 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm){
    .a = {
      X60Qx_164}}
  ;
  openArray_0_Iud7g38_ans73xenm X60Qx_165 = toOpenArray_0_Injszpv1_ans73xenm((&X60QconstRefTemp_2));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_166 = index_0_braz3ue8c(order_0.fld_1, X60Qx_165);
  if  (X60Qx_166.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_83 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_166);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_164));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_162);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_tes7h07pm((&X60Qx_160));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_159);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_157));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(order_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(a_10);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_155);
    exc_0_sysvq0asl = X60QexitExc_83;
    return X60Qx_166.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_ask5c81m5 X60Qx_167 = toIndex_7_braz3ue8c(X60Qx_166.fld_1);
  if  (X60Qx_167.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_84 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_tes7h07pm((&X60Qx_167));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_166);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_164));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_162);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_tes7h07pm((&X60Qx_160));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_159);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_157));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(order_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(a_10);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_155);
    exc_0_sysvq0asl = X60QexitExc_84;
    return X60Qx_167.fld_0;}
  ;
  X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm X60QconstRefTemp_3 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm){
    .a = {
      X60Qx_167.fld_1}}
  ;
  openArray_0_Iud7g38_ans73xenm X60Qx_168 = toOpenArray_0_Injszpv1_ans73xenm((&X60QconstRefTemp_3));
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = assign_2_braz3ue8c(a_10.fld_1, X60Qx_168, IL64(7));
  if  (X60QcanRaise_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_85 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_tes7h07pm((&X60Qx_167));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_166);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_164));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_162);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_tes7h07pm((&X60Qx_160));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_159);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_157));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(order_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(a_10);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_155);
    exc_0_sysvq0asl = X60QexitExc_85;
    return X60QcanRaise_0;}
  ;
  string_0_sysvq0asl X60Qx_169 = dollarQ_0_bachjlq201(a_10.fld_1);
  NB8 X60Qx_170 = eqQ_21_sysvq0asl(X60Qx_169, (string_0_sysvq0asl){
    .bytes_0 = 3184098950801480702ull, .more_0 = (&strlit_0_I8909228462539449971_tes7h07pm)}
  );
  if  ((!X60Qx_170)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  {
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_ask5c81m5 X60Qx_173 = toIndex_7_braz3ue8c(order_0.fld_1);
    if  (X60Qx_173.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_86 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_tes7h07pm((&X60Qx_173));
      nimStrDestroy(X60Qx_169);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_tes7h07pm((&X60Qx_167));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_166);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_164));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_162);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_tes7h07pm((&X60Qx_160));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_159);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_157));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(order_0);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(a_10);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_155);
      exc_0_sysvq0asl = X60QexitExc_86;
      return X60Qx_173.fld_0;}
    ;
    X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm X60QconstRefTemp_4 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm){
      .a = {
        X60Qx_173.fld_1}}
    ;
    openArray_0_Iud7g38_ans73xenm X60Qx_174 = toOpenArray_0_Injszpv1_ans73xenm((&X60QconstRefTemp_4));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_175 = index_0_braz3ue8c(a_10.fld_1, X60Qx_174);
    if  (X60Qx_175.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_87 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_175);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_tes7h07pm((&X60Qx_173));
      nimStrDestroy(X60Qx_169);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_tes7h07pm((&X60Qx_167));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_166);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_164));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_162);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_tes7h07pm((&X60Qx_160));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_159);
      eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_157));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(order_0);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(a_10);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_155);
      exc_0_sysvq0asl = X60QexitExc_87;
      return X60Qx_175.fld_0;}
    ;
    string_0_sysvq0asl X60Qx_176 = dollarQ_0_bachjlq201(X60Qx_175.fld_1);
    NB8 X60Qx_177 = eqQ_21_sysvq0asl(X60Qx_176, (string_0_sysvq0asl){
      .bytes_0 = 3472873636815264766ull, .more_0 = (&strlit_0_I9644346122236002485_tes7h07pm)}
    );
    if  ((!X60Qx_177)) {
      {
        goto X60QL_172;}}
    ;
    {
      NB8 failed_6 = NIM_FALSE;
      ErrorCode_0_sysvq0asl X60Qcode_9;
      {
        {
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_178 = asarray_3_funtz6gny(1.0, IL64(0));
          if  (X60Qx_178.fld_0) {
            X60Qcode_9 = X60Qx_178.fld_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_88 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_178);
            exc_0_sysvq0asl = X60QexitExc_88;
            goto X60Qexlab_1;}
          ;
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_ask5c81m5 X60Qx_179 = toIndex_7_braz3ue8c(X60Qx_178.fld_1);
          if  (X60Qx_179.fld_0) {
            X60Qcode_9 = X60Qx_179.fld_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_89 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_tes7h07pm((&X60Qx_179));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_178);
            exc_0_sysvq0asl = X60QexitExc_89;
            goto X60Qexlab_1;}
          ;
          X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm X60QconstRefTemp_5 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm){
            .a = {
              X60Qx_179.fld_1}}
          ;
          openArray_0_Iud7g38_ans73xenm X60Qx_180 = toOpenArray_0_Injszpv1_ans73xenm((&X60QconstRefTemp_5));
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_181 = index_0_braz3ue8c(a_10.fld_1, X60Qx_180);
          if  (X60Qx_181.fld_0) {
            X60Qcode_9 = X60Qx_181.fld_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_90 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_181);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_tes7h07pm((&X60Qx_179));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_178);
            exc_0_sysvq0asl = X60QexitExc_90;
            goto X60Qexlab_1;}
          ;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_181);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_tes7h07pm((&X60Qx_179));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_178);}}
      goto X60Qexend_2;
      X60Qexlab_1: ;
      {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_9 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7h07pm(exc_0_sysvq0asl);
          eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7h07pm(exc_0_sysvq0asl);
          exc_0_sysvq0asl = NIM_NIL;
          if  ((!(X60Qerr_9 != NIM_NIL))) {
            goto XC2QXB4Qcl_3;}
          ;
          XC2QXB4Qcz_4: ;
          NB8 X60Qxc_17;
          Rtti_0_sysvq0asl* X60QvtableTemp_6;
          if  (((void*)X60Qerr_9) == NIM_NIL) {
            X60Qxc_17 = NIM_TRUE;}
          else {
            X60QvtableTemp_6 = (*X60Qerr_9).d_00.Q.vt_00;
            NB8 X60Qxc_18;
            if  (IL64(2) < (*X60QvtableTemp_6).dl_0) {
              X60Qxc_18 = ((*X60QvtableTemp_6).dy_0[IL64(2)] == 3844623395ull);}
            else {
              X60Qxc_18 = NIM_FALSE;}
            ;
            X60Qxc_17 = X60Qxc_18;}
          ;
          if  ((!X60Qxc_17)) {
            goto XC2QXB4Qcl_3;}
          ;
          XC2QXB4Qct_1: ;
          {
            failed_6 = NIM_TRUE;}
          goto XC2QXB4Qce_2;
          XC2QXB4Qcl_3: ;
          {
            eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7h07pm(exc_0_sysvq0asl);
            exc_0_sysvq0asl = X60Qerr_9;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_91 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            nimStrDestroy(X60Qx_176);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_175);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_tes7h07pm((&X60Qx_173));
            nimStrDestroy(X60Qx_169);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_tes7h07pm((&X60Qx_167));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_166);
            eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_164));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_162);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_tes7h07pm((&X60Qx_160));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_159);
            eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_157));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(order_0);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(a_10);
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_155);
            exc_0_sysvq0asl = X60QexitExc_91;
            return X60Qcode_9;}
          XC2QXB4Qce_2: ;
          eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7h07pm(X60Qerr_9);}}
      X60Qexend_2: ;
      if  ((!failed_6)) {
        {
          goto X60QL_172;}}
      ;}
    {
      NB8 failed_7 = NIM_FALSE;
      ErrorCode_0_sysvq0asl X60Qcode_10;
      {
        {
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_182 = asarray_6_funtz6gny(IL64(-1), IL64(0));
          if  (X60Qx_182.fld_0) {
            X60Qcode_10 = X60Qx_182.fld_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_92 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_182);
            exc_0_sysvq0asl = X60QexitExc_92;
            goto X60Qexlab_3;}
          ;
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_ask5c81m5 X60Qx_183 = toIndex_7_braz3ue8c(X60Qx_182.fld_1);
          if  (X60Qx_183.fld_0) {
            X60Qcode_10 = X60Qx_183.fld_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_93 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_tes7h07pm((&X60Qx_183));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_182);
            exc_0_sysvq0asl = X60QexitExc_93;
            goto X60Qexlab_3;}
          ;
          X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm X60QconstRefTemp_6 = (X60Qt_0_IAarraySX49ndexX2e0X2ebraz3ue8cS1_ans73xenm){
            .a = {
              X60Qx_183.fld_1}}
          ;
          openArray_0_Iud7g38_ans73xenm X60Qx_184 = toOpenArray_0_Injszpv1_ans73xenm((&X60QconstRefTemp_6));
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_185 = index_0_braz3ue8c(a_10.fld_1, X60Qx_184);
          if  (X60Qx_185.fld_0) {
            X60Qcode_10 = X60Qx_185.fld_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_94 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_185);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_tes7h07pm((&X60Qx_183));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_182);
            exc_0_sysvq0asl = X60QexitExc_94;
            goto X60Qexlab_3;}
          ;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_185);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_tes7h07pm((&X60Qx_183));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_182);}}
      goto X60Qexend_4;
      X60Qexlab_3: ;
      {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_10 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7h07pm(exc_0_sysvq0asl);
          eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7h07pm(exc_0_sysvq0asl);
          exc_0_sysvq0asl = NIM_NIL;
          if  ((!(X60Qerr_10 != NIM_NIL))) {
            goto XC2QXB4Qcl_7;}
          ;
          XC2QXB4Qcz_8: ;
          NB8 X60Qxc_19;
          Rtti_0_sysvq0asl* X60QvtableTemp_7;
          if  (((void*)X60Qerr_10) == NIM_NIL) {
            X60Qxc_19 = NIM_TRUE;}
          else {
            X60QvtableTemp_7 = (*X60Qerr_10).d_00.Q.vt_00;
            NB8 X60Qxc_20;
            if  (IL64(2) < (*X60QvtableTemp_7).dl_0) {
              X60Qxc_20 = ((*X60QvtableTemp_7).dy_0[IL64(2)] == 3844623395ull);}
            else {
              X60Qxc_20 = NIM_FALSE;}
            ;
            X60Qxc_19 = X60Qxc_20;}
          ;
          if  ((!X60Qxc_19)) {
            goto XC2QXB4Qcl_7;}
          ;
          XC2QXB4Qct_5: ;
          {
            failed_7 = NIM_TRUE;}
          goto XC2QXB4Qce_6;
          XC2QXB4Qcl_7: ;
          {
            eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7h07pm(exc_0_sysvq0asl);
            exc_0_sysvq0asl = X60Qerr_10;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_95 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            nimStrDestroy(X60Qx_176);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_175);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_tes7h07pm((&X60Qx_173));
            nimStrDestroy(X60Qx_169);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_tes7h07pm((&X60Qx_167));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_166);
            eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_164));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_162);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_tes7h07pm((&X60Qx_160));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_159);
            eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_157));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(order_0);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(a_10);
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_155);
            exc_0_sysvq0asl = X60QexitExc_95;
            return X60Qcode_10;}
          XC2QXB4Qce_6: ;
          eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7h07pm(X60Qerr_10);}}
      X60Qexend_4: ;
      if  (failed_7) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_96 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          nimStrDestroy(X60Qx_176);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_175);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_tes7h07pm((&X60Qx_173));
          exc_0_sysvq0asl = X60QexitExc_96;
          goto X60QL_171;}}
      ;}
    X60QL_172: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );
    nimStrDestroy(X60Qx_176);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_175);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_tes7h07pm((&X60Qx_173));}
  X60QL_171: ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_97 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  nimStrDestroy(X60Qx_169);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_tes7h07pm((&X60Qx_167));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_166);
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_164));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_162);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_tes7h07pm((&X60Qx_160));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_159);
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_157));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(order_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(a_10);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_155);
  exc_0_sysvq0asl = X60QexitExc_97;
  return IL64(0);}
ErrorCode_0_sysvq0asl inspection_0_tes7h07pm(void){
  NamespaceInfo_0_limlgyv5e1 info_2 = arrayNamespaceInfo_0_limlgyv5e1();
  {
    Backend_0_dis5o5k5u1 X60Qx_188 = defaultDevice_0_limlgyv5e1(info_2);
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_189 = zeros_3_funtz6gny(IL64(1), IL64(0));
    if  (X60Qx_189.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_98 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_189);
      exc_0_sysvq0asl = X60QexitExc_98;
      return X60Qx_189.fld_0;}
    ;
    Backend_0_dis5o5k5u1 X60Qx_190 = backend_1_bachjlq201(X60Qx_189.fld_1);
    if  ((!(X60Qx_188 == X60Qx_190))) {
      {
        goto X60QL_187;}}
    ;
    {
      seq_0_Iyy66dy_limlgyv5e1 X60Qx_191 = devices_0_limlgyv5e1(info_2);
      NI64 X60Qx_192 = len_3_Ikvxtte_limlgyv5e1(X60Qx_191);
      if  (X60Qx_192 == ((NI64)(((NI64)IL64(2)) + IL64(1)))) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_99 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroy_1_Ipz6n7o_limlgyv5e1(X60Qx_191);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_189);
          exc_0_sysvq0asl = X60QexitExc_99;
          goto X60QL_186;}}
      ;
      eQdestroy_1_Ipz6n7o_limlgyv5e1(X60Qx_191);}
    X60QL_187: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_189);}
  X60QL_186: ;
  DefaultDTypes_0_limlgyv5e1 d_2 = defaultDtypes_0_limlgyv5e1(info_2, IL64(0));
  {
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_195 = zeros_3_funtz6gny(IL64(1), IL64(0));
    if  (X60Qx_195.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_100 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_195);
      exc_0_sysvq0asl = X60QexitExc_100;
      return X60Qx_195.fld_0;}
    ;
    DType_0_dtyez3dct1 X60Qx_196 = dtype_0_bachjlq201(X60Qx_195.fld_1);
    if  ((!(X60Qx_196 == d_2.realFloating_0))) {
      {
        goto X60QL_194;}}
    ;
    {
      seq_0_Iotb7mc_alg6wab0a X60Qx_197 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
        .a = {
          IL64(1)}}
      );
      openArray_0_Ij9i6zj_alg6wab0a X60Qx_198 = toOpenArray_1_I0f1kd4_ans73xenm((&X60Qx_197));
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_199 = asarray_0_Ib5h0g11_ask8eew22(X60Qx_198, IL64(0));
      if  (X60Qx_199.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_101 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_199);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_197);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_195);
        exc_0_sysvq0asl = X60QexitExc_101;
        return X60Qx_199.fld_0;}
      ;
      DType_0_dtyez3dct1 X60Qx_200 = dtype_0_bachjlq201(X60Qx_199.fld_1);
      if  ((!(X60Qx_200 == d_2.integral_0))) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_102 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_199);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_197);
          exc_0_sysvq0asl = X60QexitExc_102;
          goto X60QL_194;}}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_199);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_197);}
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_201 = zeros_3_funtz6gny(IL64(2), IL64(0));
      if  (X60Qx_201.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_103 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_201);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_195);
        exc_0_sysvq0asl = X60QexitExc_103;
        return X60Qx_201.fld_0;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_202 = argsort_0_bachjlq201(X60Qx_201.fld_1, IL64(-1), NIM_FALSE, NIM_TRUE);
      if  (X60Qx_202.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_104 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_202);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_201);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_195);
        exc_0_sysvq0asl = X60QexitExc_104;
        return X60Qx_202.fld_0;}
      ;
      DType_0_dtyez3dct1 X60Qx_203 = dtype_0_bachjlq201(X60Qx_202.fld_1);
      if  (X60Qx_203 == d_2.indexing_0) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_105 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_202);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_201);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_195);
          exc_0_sysvq0asl = X60QexitExc_105;
          goto X60QL_193;}}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_202);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_201);}
    X60QL_194: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_195);}
  X60QL_193: ;
  {
    seq_0_I0u83w21_con0ljxz8 X60Qx_206 = dtypes_1_limlgyv5e1(info_2, IL64(0));
    NI64 X60Qx_207 = len_3_Itxs3cp_con0ljxz8(X60Qx_206);
    if  ((!(X60Qx_207 == IL64(13)))) {
      {
        goto X60QL_205;}}
    ;
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX490u83w21_con0ljxz8 X60Qx_208 = dtypes_3_limlgyv5e1(info_2, (string_0_sysvq0asl){
        .bytes_0 = 8675459487327282174ull, .more_0 = (&strlit_0_I14554550160193792651_con0ljxz8)}
      , IL64(0));
      if  (X60Qx_208.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_106 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX490u83w21_0_tes7h07pm(X60Qx_208);
        eQdestroy_1_Iiy3zyh_con0ljxz8(X60Qx_206);
        exc_0_sysvq0asl = X60QexitExc_106;
        return X60Qx_208.fld_0;}
      ;
      NI64 X60Qx_209 = len_3_Itxs3cp_con0ljxz8(X60Qx_208.fld_1);
      if  ((!(X60Qx_209 == IL64(2)))) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_107 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX490u83w21_0_tes7h07pm(X60Qx_208);
          exc_0_sysvq0asl = X60QexitExc_107;
          goto X60QL_205;}}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX490u83w21_0_tes7h07pm(X60Qx_208);}
    {
      NB8 failed_8 = NIM_FALSE;
      ErrorCode_0_sysvq0asl X60Qcode_11;
      {
        {
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX490u83w21_con0ljxz8 X60Qx_210 = dtypes_3_limlgyv5e1(info_2, (string_0_sysvq0asl){
            .bytes_0 = 32199620762627590ull, .more_0 = NIM_NIL}
          , IL64(0));
          if  (X60Qx_210.fld_0) {
            X60Qcode_11 = X60Qx_210.fld_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_108 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX490u83w21_0_tes7h07pm(X60Qx_210);
            exc_0_sysvq0asl = X60QexitExc_108;
            goto X60Qexlab_0;}
          ;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX490u83w21_0_tes7h07pm(X60Qx_210);}}
      goto X60Qexend_1;
      X60Qexlab_0: ;
      {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_11 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7h07pm(exc_0_sysvq0asl);
          eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7h07pm(exc_0_sysvq0asl);
          exc_0_sysvq0asl = NIM_NIL;
          if  ((!(X60Qerr_11 != NIM_NIL))) {
            goto XC2QXB4Qcl_3;}
          ;
          XC2QXB4Qcz_4: ;
          NB8 X60Qxc_21;
          Rtti_0_sysvq0asl* X60QvtableTemp_8;
          if  (((void*)X60Qerr_11) == NIM_NIL) {
            X60Qxc_21 = NIM_TRUE;}
          else {
            X60QvtableTemp_8 = (*X60Qerr_11).d_00.Q.vt_00;
            NB8 X60Qxc_22;
            if  (IL64(2) < (*X60QvtableTemp_8).dl_0) {
              X60Qxc_22 = ((*X60QvtableTemp_8).dy_0[IL64(2)] == 3844623395ull);}
            else {
              X60Qxc_22 = NIM_FALSE;}
            ;
            X60Qxc_21 = X60Qxc_22;}
          ;
          if  ((!X60Qxc_21)) {
            goto XC2QXB4Qcl_3;}
          ;
          XC2QXB4Qct_1: ;
          {
            failed_8 = NIM_TRUE;}
          goto XC2QXB4Qce_2;
          XC2QXB4Qcl_3: ;
          {
            eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7h07pm(exc_0_sysvq0asl);
            exc_0_sysvq0asl = X60Qerr_11;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_109 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroy_1_Iiy3zyh_con0ljxz8(X60Qx_206);
            exc_0_sysvq0asl = X60QexitExc_109;
            return X60Qcode_11;}
          XC2QXB4Qce_2: ;
          eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7h07pm(X60Qerr_11);}}
      X60Qexend_1: ;
      if  (failed_8) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_110 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroy_1_Iiy3zyh_con0ljxz8(X60Qx_206);
          exc_0_sysvq0asl = X60QexitExc_110;
          goto X60QL_204;}}
      ;}
    X60QL_205: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );
    eQdestroy_1_Iiy3zyh_con0ljxz8(X60Qx_206);}
  X60QL_204: ;
  {
    DType_0_dtyez3dct1 X60Qii_170 = IL64(0);
    while  (NIM_TRUE) {
      {
        NB8 X60Qii_172 = NIM_FALSE;
        seq_0_I0u83w21_con0ljxz8 X60Qii_173 = dtypes_1_limlgyv5e1(info_2, IL64(0));
        openArray_0_Io5vg5v1_con0ljxz8 X60Qii_174 = toOpenArray_1_I25wsd_con0ljxz8((&X60Qii_173));
        {
          NI64 X60Qii_187 = IL64(0);
          NI64 X60Qii_188 = len_6_Ianlwwu_con0ljxz8(X60Qii_174);
          if  (X60Qii_187 < X60Qii_188) {
            while  (NIM_TRUE) {
              {
                DType_0_dtyez3dct1* X60Qii_189 = getQ_11_I6o965cX60Qbody_0_tes7h07pm(X60Qii_174, X60Qii_187);
                {
                  if  ((*X60Qii_189) == X60Qii_170) {
                    {
                      X60Qii_172 = NIM_TRUE;}}
                  ;}
                X60Qii_187 = ((NI64)(X60Qii_187 + IL64(1)));}
              X60Qii_188 = len_6_Ianlwwu_con0ljxz8(X60Qii_174);
              if (!(X60Qii_187 < X60Qii_188)) break;}}
          ;
          X60Qii_190: ;}
        X60Qii_176: ;
        if  (X60Qii_172) {
          {
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_177 = zeros_4_funtz6gny(IL64(1), X60Qii_170, IL64(0));
            if  (X60Qii_177.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_111 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_177);
              eQdestroy_1_Iiy3zyh_con0ljxz8(X60Qii_173);
              exc_0_sysvq0asl = X60QexitExc_111;
              return X60Qii_177.fld_0;}
            ;
            DType_0_dtyez3dct1 X60Qii_178 = dtype_0_bachjlq201(X60Qii_177.fld_1);
            if  ((!(X60Qii_178 == X60Qii_170))) {
              {
                failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
                  .bytes_0 = 0ull, .more_0 = NIM_NIL}
                );}}
            ;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_177);}}
        else {
          {
            NB8 X60Qii_179 = NIM_FALSE;
            ErrorCode_0_sysvq0asl X60Qii_181;
            {
              {
                X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_180 = zeros_4_funtz6gny(IL64(1), X60Qii_170, IL64(0));
                if  (X60Qii_180.fld_0) {
                  X60Qii_181 = X60Qii_180.fld_0;
                  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_112 = exc_0_sysvq0asl;
                  exc_0_sysvq0asl = NIM_NIL;
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_180);
                  exc_0_sysvq0asl = X60QexitExc_112;
                  goto X60Qexlab_2;}
                ;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qii_180);}}
            goto X60Qexend_3;
            X60Qexlab_2: ;
            {
              {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qii_182 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7h07pm(exc_0_sysvq0asl);
                eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7h07pm(exc_0_sysvq0asl);
                exc_0_sysvq0asl = NIM_NIL;
                if  ((!(X60Qii_182 != NIM_NIL))) {
                  goto X60Qii_185;}
                ;
                X60Qii_183: ;
                NB8 X60Qxc_23;
                Rtti_0_sysvq0asl* X60QvtableTemp_9;
                if  (((void*)X60Qii_182) == NIM_NIL) {
                  X60Qxc_23 = NIM_TRUE;}
                else {
                  X60QvtableTemp_9 = (*X60Qii_182).d_00.Q.vt_00;
                  NB8 X60Qxc_24;
                  if  (IL64(2) < (*X60QvtableTemp_9).dl_0) {
                    X60Qxc_24 = ((*X60QvtableTemp_9).dy_0[IL64(2)] == 3844623395ull);}
                  else {
                    X60Qxc_24 = NIM_FALSE;}
                  ;
                  X60Qxc_23 = X60Qxc_24;}
                ;
                if  ((!X60Qxc_23)) {
                  goto X60Qii_185;}
                ;
                X60Qii_184: ;
                {
                  X60Qii_179 = NIM_TRUE;}
                goto X60Qii_186;
                X60Qii_185: ;
                {
                  eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7h07pm(exc_0_sysvq0asl);
                  exc_0_sysvq0asl = X60Qii_182;
                  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_113 = exc_0_sysvq0asl;
                  exc_0_sysvq0asl = NIM_NIL;
                  eQdestroy_1_Iiy3zyh_con0ljxz8(X60Qii_173);
                  exc_0_sysvq0asl = X60QexitExc_113;
                  return X60Qii_181;}
                X60Qii_186: ;
                eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7h07pm(X60Qii_182);}}
            X60Qexend_3: ;
            if  ((!X60Qii_179)) {
              {
                failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
                  .bytes_0 = 0ull, .more_0 = NIM_NIL}
                );}}
            ;}}
        ;
        eQdestroy_1_Iiy3zyh_con0ljxz8(X60Qii_173);}
      if  (X60Qii_170 == IL64(12)) {
        {
          goto X60Qii_171;}}
      ;
      X60Qii_170 = ((DType_0_dtyez3dct1)(X60Qii_170 + ((DType_0_dtyez3dct1)IL64(1))));}
    X60Qii_171: ;}
  XC2QXB4Qlx_5: ;
  {
    seq_0_Iotb7mc_alg6wab0a X60Qx_218 = atQ_0_I4zux501_tes7h07pm((X60Qt_0_IAarrayAiS64ZS8_fol00sf7x1){
      .a = {
        IL64(2), IL64(2), IL64(2), IL64(2), IL64(2), IL64(2), IL64(2), IL64(2)}}
    );
    openArray_0_Ij9i6zj_alg6wab0a X60Qx_219 = toOpenArray_1_I0f1kd4_ans73xenm((&X60Qx_218));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_220 = ones_0_funtz6gny(X60Qx_219, IL64(0));
    if  (X60Qx_220.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_114 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_220);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_218);
      exc_0_sysvq0asl = X60QexitExc_114;
      return X60Qx_220.fld_0;}
    ;
    NI64 X60Qx_221 = ndim_0_funtz6gny(X60Qx_220.fld_1);
    if  ((!(X60Qx_221 == IL64(8)))) {
      {
        goto X60QL_217;}}
    ;
    {
      NamespaceCapabilities_0_limlgyv5e1 X60Qx_222 = capabilities_0_limlgyv5e1(info_2);
      if  (X60Qx_222.maxDimensions_0 == IL64(-1)) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_115 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_220);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_218);
          exc_0_sysvq0asl = X60QexitExc_115;
          goto X60QL_216;}}
      ;}
    X60QL_217: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_220);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_218);}
  X60QL_216: ;
  if  ((!NIM_TRUE)) {
    goto XC2QXB4Qct_13;}
  ;
  XC2QXB4Qcz_15: ;
  if  (NIM_TRUE) {
    goto XC2QXB4Qce_14;}
  ;
  XC2QXB4Qct_13: ;
  {
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );}
  XC2QXB4Qce_14: ;
  return IL64(0);}
ErrorCode_0_sysvq0asl text_0_tes7h07pm(void){
  seq_0_Izimvvd1_ans73xenm X60Qx_223 = atQ_0_Imhg7lq1_ask8eew22((X60Qt_0_IAarrayAfS64ZS6_ask8eew22){
    .a = {
      0.000001, 0.000000125, 0.0000001, 9.9e-8, 1e-8, 1.5e-10}}
  );
  openArray_0_I8jqt5c1_ask5c81m5 X60Qx_224 = toOpenArray_1_I4quhor1_ask8eew22((&X60Qx_223));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_225 = asarray_0_I3vc22c1_ask8eew22(X60Qx_224, IL64(0));
  if  (X60Qx_225.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_116 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_225);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_223);
    exc_0_sysvq0asl = X60QexitExc_116;
    return X60Qx_225.fld_0;}
  ;
  string_0_sysvq0asl X60Qx_226 = dollarQ_0_bachjlq201(X60Qx_225.fld_1);
  NB8 X60Qx_227 = eqQ_21_sysvq0asl(X60Qx_226, (string_0_sysvq0asl){
    .bytes_0 = 3472328296194137086ull, .more_0 = (&strlit_0_I12922761316236058509_tes7h07pm)}
  );
  if  ((!X60Qx_227)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  seq_0_Izimvvd1_ans73xenm X60Qx_228 = atQ_0_Ivo41kb1_tes0spfyb((X60Qt_0_IAarrayAfS64ZS8_fol00sf7x1){
    .a = {
      1000000000000000.0, 10000000000000000.0, 99999999999999980.0, 1e+17, 1.2345678901234568e+17, 1.5e+20, 1e+21, 1e+22}}
  );
  openArray_0_I8jqt5c1_ask5c81m5 X60Qx_229 = toOpenArray_1_I4quhor1_ask8eew22((&X60Qx_228));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_230 = asarray_0_I3vc22c1_ask8eew22(X60Qx_229, IL64(0));
  if  (X60Qx_230.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_117 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_230);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_228);
    nimStrDestroy(X60Qx_226);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_225);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_223);
    exc_0_sysvq0asl = X60QexitExc_117;
    return X60Qx_230.fld_0;}
  ;
  string_0_sysvq0asl X60Qx_231 = dollarQ_0_bachjlq201(X60Qx_230.fld_1);
  NB8 X60Qx_232 = eqQ_21_sysvq0asl(X60Qx_231, (string_0_sysvq0asl){
    .bytes_0 = 3472328296227757054ull, .more_0 = (&strlit_0_I3554400992188979058_tes7h07pm)}
  );
  if  ((!X60Qx_232)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  seq_0_Izimvvd1_ans73xenm X60Qx_233 = atQ_0_I9aosd6_tes7h07pm((X60Qt_0_IAarrayAfS64ZS11_tes7h07pm){
    .a = {
      0.0, -0.0, 1.0, -1.5, 100.0, 0.1, 120.25, ((NF64)0.3333333333333333), NAN, INF, ((NF64)- INF)}}
  );
  openArray_0_I8jqt5c1_ask5c81m5 X60Qx_234 = toOpenArray_1_I4quhor1_ask8eew22((&X60Qx_233));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_235 = asarray_0_I3vc22c1_ask8eew22(X60Qx_234, IL64(0));
  if  (X60Qx_235.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_118 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_235);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_233);
    nimStrDestroy(X60Qx_231);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_230);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_228);
    nimStrDestroy(X60Qx_226);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_225);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_223);
    exc_0_sysvq0asl = X60QexitExc_118;
    return X60Qx_235.fld_0;}
  ;
  string_0_sysvq0asl X60Qx_236 = dollarQ_0_bachjlq201(X60Qx_235.fld_1);
  NB8 X60Qx_237 = eqQ_21_sysvq0asl(X60Qx_236, (string_0_sysvq0asl){
    .bytes_0 = 3251647516406471678ull, .more_0 = (&strlit_0_I15971620507949778680_tes7h07pm)}
  );
  if  ((!X60Qx_237)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46loatX49nfoX2e0X2elimlgyv5e1_con0ljxz8 X60Qx_238 = finfo_0_limlgyv5e1(IL64(10));
  if  (X60Qx_238.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_119 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    nimStrDestroy(X60Qx_236);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_235);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_233);
    nimStrDestroy(X60Qx_231);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_230);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_228);
    nimStrDestroy(X60Qx_226);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_225);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_223);
    exc_0_sysvq0asl = X60QexitExc_119;
    return X60Qx_238.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX46loatX49nfoX2e0X2elimlgyv5e1_con0ljxz8 X60Qx_239 = finfo_0_limlgyv5e1(IL64(10));
  if  (X60Qx_239.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_120 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    nimStrDestroy(X60Qx_236);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_235);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_233);
    nimStrDestroy(X60Qx_231);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_230);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_228);
    nimStrDestroy(X60Qx_226);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_225);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_223);
    exc_0_sysvq0asl = X60QexitExc_120;
    return X60Qx_239.fld_0;}
  ;
  seq_0_Izimvvd1_ans73xenm X60Qx_240 = atQ_0_I4v3lrz_deci2zzl5((X60Qt_0_IAarrayAfS64ZS4_deci2zzl5){
    .a = {
      X60Qx_238.fld_1.max_0, X60Qx_239.fld_1.smallestNormal_0, 5e-324, -0.0000001}}
  );
  openArray_0_I8jqt5c1_ask5c81m5 X60Qx_241 = toOpenArray_1_I4quhor1_ask8eew22((&X60Qx_240));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_242 = asarray_0_I3vc22c1_ask8eew22(X60Qx_241, IL64(0));
  if  (X60Qx_242.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_121 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_242);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_240);
    nimStrDestroy(X60Qx_236);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_235);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_233);
    nimStrDestroy(X60Qx_231);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_230);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_228);
    nimStrDestroy(X60Qx_226);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_225);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_223);
    exc_0_sysvq0asl = X60QexitExc_121;
    return X60Qx_242.fld_0;}
  ;
  string_0_sysvq0asl X60Qx_243 = dollarQ_0_bachjlq201(X60Qx_242.fld_1);
  NB8 X60Qx_244 = eqQ_21_sysvq0asl(X60Qx_243, (string_0_sysvq0asl){
    .bytes_0 = 3906654110928165886ull, .more_0 = (&strlit_0_I4114848605634787314_tes7h07pm)}
  );
  if  ((!X60Qx_244)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  seq_0_Izimvvd1_ans73xenm X60Qx_245 = atQ_0_Iob1gro_ask8eew22((X60Qt_0_IAarrayAfS64ZS2_ask5c81m5){
    .a = {
      0.1, 0.0000001}}
  );
  openArray_0_I8jqt5c1_ask5c81m5 X60Qx_246 = toOpenArray_1_I4quhor1_ask8eew22((&X60Qx_245));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_247 = asarray_1_Iun5roa1_tes0spfyb(X60Qx_246, IL64(9), IL64(0));
  if  (X60Qx_247.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_122 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_247);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_245);
    nimStrDestroy(X60Qx_243);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_242);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_240);
    nimStrDestroy(X60Qx_236);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_235);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_233);
    nimStrDestroy(X60Qx_231);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_230);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_228);
    nimStrDestroy(X60Qx_226);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_225);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_223);
    exc_0_sysvq0asl = X60QexitExc_122;
    return X60Qx_247.fld_0;}
  ;
  string_0_sysvq0asl X60Qx_248 = dollarQ_0_bachjlq201(X60Qx_247.fld_1);
  NB8 X60Qx_249 = eqQ_21_sysvq0asl(X60Qx_248, (string_0_sysvq0asl){
    .bytes_0 = 3472328300489104382ull, .more_0 = (&strlit_0_I17158227878648685062_tes7h07pm)}
  );
  if  ((!X60Qx_249)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  Scalar_0_scaaox7jj X60Qx_250 = scalar_0_scaaox7jj(1e+20, IL64(10));
  string_0_sysvq0asl X60Qx_251 = dollarQ_0_scaaox7jj((&X60Qx_250));
  NB8 X60Qx_252 = eqQ_21_sysvq0asl(X60Qx_251, (string_0_sysvq0asl){
    .bytes_0 = 52992034550021ull, .more_0 = NIM_NIL}
  );
  if  ((!X60Qx_252)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  NI64 seed_0 = ((NI64)IL64(1));
  NI64 sum_0 = IL64(0);
  NI64 k_0 = IL64(0);
  if  (k_0 < IL64(20000)) {
    while  (NIM_TRUE) {
      {
        seed_0 = ((NI64)(((NI64)(seed_0 * ((NI64)IL64(16807)))) % ((NI64)IL64(2147483647))));
        NF64 x_11 = ((NF64)seed_0);
        seed_0 = ((NI64)(((NI64)(seed_0 * ((NI64)IL64(16807)))) % ((NI64)IL64(2147483647))));
        x_11 = ((NF64)(x_11 + ((NF64)(((NF64)seed_0) / 2147483648.0))));
        NI64 twos_0 = ((NI64)(((NI64)((NI64)(seed_0 % ((NI64)IL64(140))))) - IL64(90)));
        if  (IL64(0) < twos_0) {
          while  (NIM_TRUE) {
            {
              x_11 = ((NF64)(x_11 * 2.0));
              twos_0 = ((NI64)(twos_0 - IL64(1)));}
            if (!(IL64(0) < twos_0)) break;}}
        ;
        XC2QXB4Qlx_3: ;
        if  (twos_0 < IL64(0)) {
          while  (NIM_TRUE) {
            {
              x_11 = ((NF64)(x_11 / 2.0));
              twos_0 = ((NI64)(twos_0 + IL64(1)));}
            if (!(twos_0 < IL64(0))) break;}}
        ;
        XC2QXB4Qlx_5: ;
        Scalar_0_scaaox7jj X60Qx_253 = scalar_0_scaaox7jj(x_11, IL64(10));
        string_0_sysvq0asl X60Qx_254 = dollarQ_0_scaaox7jj((&X60Qx_253));
        {
          NI64 X60Qii_191 = len_4_sysvq0asl(X60Qx_254);
          if  (IL64(0) < X60Qii_191) {
            {
              NC8* X60Qii_192 = readRawData_0_sysvq0asl((&X60Qx_254), IL64(0));
              NI64 X60Qii_193 = IL64(0);
              if  (X60Qii_193 < X60Qii_191) {
                while  (NIM_TRUE) {
                  {
                    NC8 X60Qii_195 = X60Qii_192[X60Qii_193];
                    {
                      sum_0 = ((NI64)(((NI64)(((NI64)(sum_0 * IL64(31))) + ((NI64)X60Qii_195))) % IL64(1000003)));}
                    X60Qii_193 = ((NI64)(X60Qii_193 + IL64(1)));}
                  if (!(X60Qii_193 < X60Qii_191)) break;}}
              ;
              X60Qii_194: ;}}
          ;}
        XC2QXB4Qlx_7: ;
        k_0 = ((NI64)(k_0 + IL64(1)));
        nimStrDestroy(X60Qx_254);}
      if (!(k_0 < IL64(20000))) break;}}
  ;
  XC2QXB4Qlx_1: ;
  if  ((!(sum_0 == IL64(281898)))) {
    {
      string_0_sysvq0asl X60Qx_255 = dollarQ_6_Iubkifn_braz3ue8c(sum_0);
      failedAssertImpl_0_assy765wm(X60Qx_255);
      nimStrDestroy(X60Qx_255);}}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_123 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  nimStrDestroy(X60Qx_251);
  nimStrDestroy(X60Qx_248);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_247);
  eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_245);
  nimStrDestroy(X60Qx_243);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_242);
  eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_240);
  nimStrDestroy(X60Qx_236);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_235);
  eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_233);
  nimStrDestroy(X60Qx_231);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_230);
  eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_228);
  nimStrDestroy(X60Qx_226);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qx_225);
  eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_223);
  exc_0_sysvq0asl = X60QexitExc_123;
  return IL64(0);}
ErrorCode_0_sysvq0asl main_0_tes7h07pm(void){
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = casts_0_tes7h07pm();
  if  (X60QcanRaise_0) {
    return X60QcanRaise_0;}
  ;
  ErrorCode_0_sysvq0asl X60QcanRaise_1 = limits_1_tes7h07pm();
  if  (X60QcanRaise_1) {
    return X60QcanRaise_1;}
  ;
  ErrorCode_0_sysvq0asl X60QcanRaise_2 = types_0_tes7h07pm();
  if  (X60QcanRaise_2) {
    return X60QcanRaise_2;}
  ;
  ErrorCode_0_sysvq0asl X60QcanRaise_3 = folds_0_tes7h07pm();
  if  (X60QcanRaise_3) {
    return X60QcanRaise_3;}
  ;
  ErrorCode_0_sysvq0asl X60QcanRaise_4 = indices_0_tes7h07pm();
  if  (X60QcanRaise_4) {
    return X60QcanRaise_4;}
  ;
  ErrorCode_0_sysvq0asl X60QcanRaise_5 = inspection_0_tes7h07pm();
  if  (X60QcanRaise_5) {
    return X60QcanRaise_5;}
  ;
  ErrorCode_0_sysvq0asl X60QcanRaise_6 = text_0_tes7h07pm();
  if  (X60QcanRaise_6) {
    return X60QcanRaise_6;}
  ;
  return IL64(0);}
seq_0_Izimvvd1_ans73xenm atQ_0_Iezwz181_tes7h07pm(X60Qt_0_IAarrayAfS64ZS15_tes7h07pm a_17){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Izimvvd1_ans73xenm result_9;
  {
    NI64 sizeX60QbX60Qh_1 = ((NI64)(((NI64)(((NI64)((NI64)IL64(14))) - ((NI64)((NI64)IL64(0))))) + IL64(1)));
    {
      if  (sizeX60QbX60Qh_1 == IL64(0)) {
        result_9 = (seq_0_Izimvvd1_ans73xenm){
          .len_0 = sizeX60QbX60Qh_1, .data_0 = NIM_NIL}
        ;}
      else {
        NI64 memSizeX60Qh_3;
        {
          {
            NI64 X60QconstRefTempX60Qh_9;
            LENGC_OVF_ = __builtin_mul_overflow(sizeX60QbX60Qh_1, sizeof(NF64), &X60QconstRefTempX60Qh_9);
            memSizeX60Qh_3 = X60QconstRefTempX60Qh_9;
            if  (LENGC_OVF_) {
              goto XC2QXB4QctX60Qh_11;}
            ;
            XC2QXB4QczX60Qh_10: ;
            if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60QbX60Qh_1))) {
              goto XC2QXB4QceX60Qh_12;}
            ;
            XC2QXB4QctX60Qh_11: ;
            {
              memSizeX60Qh_3 = ((NI64)IL64(9223372036854775807));}
            XC2QXB4QceX60Qh_12: ;
            returnLabelX60Qh_13: ;}}
        void* X60QxX60Qh_4 = alloc_1_sysvq0asl(memSizeX60Qh_3);
        result_9 = (seq_0_Izimvvd1_ans73xenm){
          .len_0 = sizeX60QbX60Qh_1, .data_0 = ((NF64*)X60QxX60Qh_4)}
        ;
        if  ((!(result_9.data_0 == NIM_NIL))) {
          string_0_sysvq0asl X60QxX60Qh_5 = (string_0_sysvq0asl){
            .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
          ;}
        else {
          result_9.len_0 = IL64(0);
          oomHandler_0_sysvq0asl(memSizeX60Qh_3);}
        ;}
      ;
      returnLabelX60Qh_6: ;}}
  if  ((!(result_9.data_0 == NIM_NIL))) {
    NI64 i_0 = IL64(0);
    if  (i_0 < ((NI64)(((NI64)(((NI64)((NI64)IL64(14))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))) {
      while  (NIM_TRUE) {
        result_9.data_0[i_0] = a_17.a[((NI)((NI64)(i_0 + ((NI64)((NI64)IL64(0))))))];
        i_0 = ((NI64)(i_0 + IL64(1)));
        if (!(i_0 < ((NI64)(((NI64)(((NI64)((NI64)IL64(14))) - ((NI64)((NI64)IL64(0))))) + IL64(1))))) break;}}
    ;
    XC2QXB4Qlx_1: ;}
  else {
    }
  ;
  return result_9;}
static inline seq_0_Iotb7mc_alg6wab0a newSeqUninit_0_I7whkjh1X60Qbody_0_tes7h07pm(NI64 sizeX60Qb_2){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Iotb7mc_alg6wab0a result_35;
  if  (sizeX60Qb_2 == IL64(0)) {
    result_35 = (seq_0_Iotb7mc_alg6wab0a){
      .len_0 = sizeX60Qb_2, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_0;
    {
      {
        NI64 X60QconstRefTempX60Qh_38;
        LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qb_2, sizeof(NI64), &X60QconstRefTempX60Qh_38);
        memSize_0 = X60QconstRefTempX60Qh_38;
        if  (LENGC_OVF_) {
          goto XC2QXB4QctX60Qh_40;}
        ;
        XC2QXB4QczX60Qh_39: ;
        if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qb_2))) {
          goto XC2QXB4QceX60Qh_41;}
        ;
        XC2QXB4QctX60Qh_40: ;
        {
          memSize_0 = ((NI64)IL64(9223372036854775807));}
        XC2QXB4QceX60Qh_41: ;
        returnLabelX60Qh_42: ;}}
    void* X60Qx_265 = alloc_1_sysvq0asl(memSize_0);
    result_35 = (seq_0_Iotb7mc_alg6wab0a){
      .len_0 = sizeX60Qb_2, .data_0 = ((NI64*)X60Qx_265)}
    ;
    if  ((!(result_35.data_0 == NIM_NIL))) {
      string_0_sysvq0asl X60Qx_266 = (string_0_sysvq0asl){
        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
      ;}
    else {
      result_35.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_0);}
    ;}
  ;
  return result_35;}
static inline openArray_0_Io5vg5v1_con0ljxz8 toOpenArray_0_I6tpv8c1_tes7h07pm(X60Qt_0_IAarraySX44X54ypeX2e0X2edtyez3dct1S3_tes7h07pm* x_23){
  openArray_0_Io5vg5v1_con0ljxz8 result_46;
  if  (((NI64)(((NI64)(((NI64)((NI64)IL64(2))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
    {
      result_46 = (openArray_0_Io5vg5v1_con0ljxz8){
        .a_0 = NIM_NIL, .len_0 = IL64(0)}
      ;}}
  else {
    {
      result_46 = (openArray_0_Io5vg5v1_con0ljxz8){
        .a_0 = ((DType_0_dtyez3dct1*)(&(*x_23))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(2))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
      ;}}
  ;
  return result_46;}
seq_0_Iotb7mc_alg6wab0a atQ_0_I4zux501_tes7h07pm(X60Qt_0_IAarrayAiS64ZS8_fol00sf7x1 a_31){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Iotb7mc_alg6wab0a result_57;
  {
    NI64 sizeX60QbX60Qh_83 = ((NI64)(((NI64)(((NI64)((NI64)IL64(7))) - ((NI64)((NI64)IL64(0))))) + IL64(1)));
    {
      if  (sizeX60QbX60Qh_83 == IL64(0)) {
        result_57 = (seq_0_Iotb7mc_alg6wab0a){
          .len_0 = sizeX60QbX60Qh_83, .data_0 = NIM_NIL}
        ;}
      else {
        NI64 memSizeX60Qh_85;
        {
          {
            NI64 X60QconstRefTempX60Qh_91;
            LENGC_OVF_ = __builtin_mul_overflow(sizeX60QbX60Qh_83, sizeof(NI64), &X60QconstRefTempX60Qh_91);
            memSizeX60Qh_85 = X60QconstRefTempX60Qh_91;
            if  (LENGC_OVF_) {
              goto XC2QXB4QctX60Qh_93;}
            ;
            XC2QXB4QczX60Qh_92: ;
            if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60QbX60Qh_83))) {
              goto XC2QXB4QceX60Qh_94;}
            ;
            XC2QXB4QctX60Qh_93: ;
            {
              memSizeX60Qh_85 = ((NI64)IL64(9223372036854775807));}
            XC2QXB4QceX60Qh_94: ;
            returnLabelX60Qh_95: ;}}
        void* X60QxX60Qh_86 = alloc_1_sysvq0asl(memSizeX60Qh_85);
        result_57 = (seq_0_Iotb7mc_alg6wab0a){
          .len_0 = sizeX60QbX60Qh_83, .data_0 = ((NI64*)X60QxX60Qh_86)}
        ;
        if  ((!(result_57.data_0 == NIM_NIL))) {
          string_0_sysvq0asl X60QxX60Qh_87 = (string_0_sysvq0asl){
            .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
          ;}
        else {
          result_57.len_0 = IL64(0);
          oomHandler_0_sysvq0asl(memSizeX60Qh_85);}
        ;}
      ;
      returnLabelX60Qh_88: ;}}
  if  ((!(result_57.data_0 == NIM_NIL))) {
    NI64 i_9 = IL64(0);
    if  (i_9 < ((NI64)(((NI64)(((NI64)((NI64)IL64(7))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))) {
      while  (NIM_TRUE) {
        result_57.data_0[i_9] = a_31.a[((NI)((NI64)(i_9 + ((NI64)((NI64)IL64(0))))))];
        i_9 = ((NI64)(i_9 + IL64(1)));
        if (!(i_9 < ((NI64)(((NI64)(((NI64)((NI64)IL64(7))) - ((NI64)((NI64)IL64(0))))) + IL64(1))))) break;}}
    ;
    XC2QXB4Qlx_1: ;}
  else {
    }
  ;
  return result_57;}
seq_0_Izimvvd1_ans73xenm atQ_0_I9aosd6_tes7h07pm(X60Qt_0_IAarrayAfS64ZS11_tes7h07pm a_34){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Izimvvd1_ans73xenm result_60;
  {
    NI64 sizeX60QbX60Qh_122 = ((NI64)(((NI64)(((NI64)((NI64)IL64(10))) - ((NI64)((NI64)IL64(0))))) + IL64(1)));
    {
      if  (sizeX60QbX60Qh_122 == IL64(0)) {
        result_60 = (seq_0_Izimvvd1_ans73xenm){
          .len_0 = sizeX60QbX60Qh_122, .data_0 = NIM_NIL}
        ;}
      else {
        NI64 memSizeX60Qh_124;
        {
          {
            NI64 X60QconstRefTempX60Qh_130;
            LENGC_OVF_ = __builtin_mul_overflow(sizeX60QbX60Qh_122, sizeof(NF64), &X60QconstRefTempX60Qh_130);
            memSizeX60Qh_124 = X60QconstRefTempX60Qh_130;
            if  (LENGC_OVF_) {
              goto XC2QXB4QctX60Qh_132;}
            ;
            XC2QXB4QczX60Qh_131: ;
            if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60QbX60Qh_122))) {
              goto XC2QXB4QceX60Qh_133;}
            ;
            XC2QXB4QctX60Qh_132: ;
            {
              memSizeX60Qh_124 = ((NI64)IL64(9223372036854775807));}
            XC2QXB4QceX60Qh_133: ;
            returnLabelX60Qh_134: ;}}
        void* X60QxX60Qh_125 = alloc_1_sysvq0asl(memSizeX60Qh_124);
        result_60 = (seq_0_Izimvvd1_ans73xenm){
          .len_0 = sizeX60QbX60Qh_122, .data_0 = ((NF64*)X60QxX60Qh_125)}
        ;
        if  ((!(result_60.data_0 == NIM_NIL))) {
          string_0_sysvq0asl X60QxX60Qh_126 = (string_0_sysvq0asl){
            .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
          ;}
        else {
          result_60.len_0 = IL64(0);
          oomHandler_0_sysvq0asl(memSizeX60Qh_124);}
        ;}
      ;
      returnLabelX60Qh_127: ;}}
  if  ((!(result_60.data_0 == NIM_NIL))) {
    NI64 i_12 = IL64(0);
    if  (i_12 < ((NI64)(((NI64)(((NI64)((NI64)IL64(10))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))) {
      while  (NIM_TRUE) {
        result_60.data_0[i_12] = a_34.a[((NI)((NI64)(i_12 + ((NI64)((NI64)IL64(0))))))];
        i_12 = ((NI64)(i_12 + IL64(1)));
        if (!(i_12 < ((NI64)(((NI64)(((NI64)((NI64)IL64(10))) - ((NI64)((NI64)IL64(0))))) + IL64(1))))) break;}}
    ;
    XC2QXB4Qlx_1: ;}
  else {
    }
  ;
  return result_60;}
static inline DType_0_dtyez3dct1* getQ_11_I6o965cX60Qbody_0_tes7h07pm(openArray_0_Io5vg5v1_con0ljxz8 xX60Qb_28, NI64 idxX60Qb_1){
  DType_0_dtyez3dct1* result_76;
  result_76 = (&xX60Qb_28.a_0[idxX60Qb_1]);
  return result_76;}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_440 = dest_0.fld_1;
    {
      if  (destX60Qh_440) {
        NB8 X60QxX60Qh_441 = arcDec_0_sysvq0asl((&(*destX60Qh_440).r_00));
        if  (X60QxX60Qh_441) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_440).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_440);}
        ;}
      ;
      returnLabelX60Qh_442: ;}}}
void eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0){
  if  (dest_0) {
    NB8 X60Qx_0 = arcDec_0_sysvq0asl((&(*dest_0).r_00));
    if  (X60Qx_0) {
      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*dest_0).d_00);
      deallocFixed_0_sysvq0asl(dest_0);}
    ;}
  ;}
void eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** dest_0){
  (*dest_0) = NIM_NIL;}
X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes7h07pm(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* src_0){
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0;
  if  (src_0) {
    arcInc_0_sysvq0asl((&(*src_0).r_00));}
  ;
  dest_0 = src_0;
  return dest_0;}
void eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7h07pm(X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* dest_0){
  if  (dest_0) {
    NB8 X60Qx_1 = arcDec_0_sysvq0asl((&(*dest_0).r_00));
    if  (X60Qx_1) {
      Exception_0_sysvq0asl* X60QvtableTemp_10 = (&(*dest_0).d_00);
      ((X60Qt_0_ISX45xceptionX2e0X2esysvq0aslSEAnimcallZAfalseZAR39_ask8eew22)(*(*X60QvtableTemp_10).Q.vt_00).mt_0[IL64(0)])((&(*X60QvtableTemp_10)));
      deallocFixed_0_sysvq0asl(dest_0);}
    ;}
  ;}
X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7h07pm(X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* src_0){
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* dest_0;
  if  (src_0) {
    arcInc_0_sysvq0asl((&(*src_0).r_00));}
  ;
  dest_0 = src_0;
  return dest_0;}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX490u83w21_0_tes7h07pm(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX490u83w21_con0ljxz8 dest_0){
  eQdestroy_1_Iiy3zyh_con0ljxz8(dest_0.fld_1);}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_tes7h07pm(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_ask5c81m5* dest_0){
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&(*dest_0).fld_1));}
N_NOINLINE void X60Qini_0_tes7h07pm(void){
  if (X60QiniGuard_0_tes7h07pm){
    return;}
  X60QiniGuard_0_tes7h07pm = NIM_TRUE;
  X60Qini_0_sysvq0asl();
  X60Qini_0_syn1lfpjv();
  X60Qini_0_vfsc9jn7();
  X60Qini_0_nifrvbbuv();
  X60Qini_0_nim09iemr();
  ErrorCode_0_sysvq0asl X60Qcode_13;
  {
    {
      ErrorCode_0_sysvq0asl X60QcanRaise_2 = main_0_tes7h07pm();
      if  (X60QcanRaise_2) {
        X60Qcode_13 = X60QcanRaise_2;
        goto X60Qexlab_0;}
      ;}}
  goto X60Qexend_1;
  X60Qexlab_0: ;
  {
    {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_13 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7h07pm(exc_0_sysvq0asl);
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7h07pm(exc_0_sysvq0asl);
      exc_0_sysvq0asl = NIM_NIL;
      X60Qt_0_IArefSX41rrayX45rrorX2eX4fbjX2e0X2efaignbvsy1_ask8eew22* e_0 = ((X60Qt_0_IArefSX41rrayX45rrorX2eX4fbjX2e0X2efaignbvsy1_ask8eew22*)X60Qerr_13);
      if  ((!NIM_FALSE)) {
        {
          failedAssertImpl_0_assy765wm((*e_0).d_00.Q.msg_0);}}
      ;
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes7h07pm(X60Qerr_13);}}
  X60Qexend_1: ;}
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
static inline openArray_0_Io5vg5v1_con0ljxz8 toOpenArray_0_Iqbmvbh1_dtyez3dct1(X60Qt_0_IAarraySX44X54ypeX2e0X2edtyez3dct1S2_dtyez3dct1* x_2){
  openArray_0_Io5vg5v1_con0ljxz8 result_21;
  if  (((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
    {
      result_21 = (openArray_0_Io5vg5v1_con0ljxz8){
        .a_0 = NIM_NIL, .len_0 = IL64(0)}
      ;}}
  else {
    {
      result_21 = (openArray_0_Io5vg5v1_con0ljxz8){
        .a_0 = ((DType_0_dtyez3dct1*)(&(*x_2))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
      ;}}
  ;
  return result_21;}
static inline NI64 len_6_Ianlwwu_con0ljxz8(openArray_0_Io5vg5v1_con0ljxz8 a_67){
  NI64 result_191;
  result_191 = a_67.len_0;
  return result_191;}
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
static inline void nimStrWasMoved(string_0_sysvq0asl* s_48){
  (*s_48).bytes_0 = ((NU64)IL64(0));}
static inline openArray_0_Io5vg5v1_con0ljxz8 toOpenArray_1_I25wsd_con0ljxz8(seq_0_I0u83w21_con0ljxz8* s_62){
  openArray_0_Io5vg5v1_con0ljxz8 result_97;
  DType_0_dtyez3dct1* X60Qx_2207;
  {
    {
      X60Qx_2207 = (*s_62).data_0;
      returnLabelX60Qh_589: ;}}
  result_97 = (openArray_0_Io5vg5v1_con0ljxz8){
    .a_0 = X60Qx_2207, .len_0 = (*s_62).len_0}
  ;
  return result_97;}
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
static inline openArray_0_Ilo3aqy1_ans73xenm toOpenArray_0_I4jpusc_funtz6gny(X60Qt_0_IAarrayArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZS3_elef3abwb1* x_194){
  openArray_0_Ilo3aqy1_ans73xenm result_351;
  if  (((NI64)(((NI64)(((NI64)((NI64)IL64(2))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
    {
      result_351 = (openArray_0_Ilo3aqy1_ans73xenm){
        .a_0 = NIM_NIL, .len_0 = IL64(0)}
      ;}}
  else {
    {
      result_351 = (openArray_0_Ilo3aqy1_ans73xenm){
        .a_0 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm**)(&(*x_194))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(2))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
      ;}}
  ;
  return result_351;}
static inline NI64 len_3_Ikvxtte_limlgyv5e1(seq_0_Iyy66dy_limlgyv5e1 s_27){
  NI64 result_69;
  result_69 = s_27.len_0;
  return result_69;}
static inline NI64 len_3_Itxs3cp_con0ljxz8(seq_0_I0u83w21_con0ljxz8 s_59){
  NI64 result_94;
  result_94 = s_59.len_0;
  return result_94;}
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
