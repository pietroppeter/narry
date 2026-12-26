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
typedef struct X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1 X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1;
typedef struct X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1;
typedef struct Rtti_0_sysvq0asl Rtti_0_sysvq0asl;
typedef struct LongString_0_sysvq0asl LongString_0_sysvq0asl;
typedef struct X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs;
typedef struct X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1;
typedef struct Reading_0_tap0nnptj1 Reading_0_tap0nnptj1;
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
typedef struct Picked_0_braz3ue8c{
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* part_0;
  seq_0_I2o7qlg1_ans73xenm by_0;
  NI64 at_0;
  NI64 axes_0;}
Picked_0_braz3ue8c;
typedef struct HSlice_0_I6e0t4q1_ans73xenm{
  NI64 a_0;
  NI64 b_0;}
HSlice_0_I6e0t4q1_ans73xenm;
typedef struct HSlice_0_Ii5kgy01_ans73xenm{
  NI64 a_0;
  NI64 b_0;}
HSlice_0_Ii5kgy01_ans73xenm;
typedef struct HSlice_0_Inp0feh1_braz3ue8c{
  NI64 a_0;
  NI64 b_0;}
HSlice_0_Inp0feh1_braz3ue8c;
typedef struct HSlice_0_I51gfm81_ask5c81m5{
  NI64 a_0;
  NI64 b_0;}
HSlice_0_I51gfm81_ask5c81m5;
typedef struct openArray_0_Ij9i6zj_alg6wab0a{
  NI64* a_0;
  NI64 len_0;}
openArray_0_Ij9i6zj_alg6wab0a;
typedef struct openArray_0_Iud7g38_ans73xenm{
  Index_0_braz3ue8c* a_0;
  NI64 len_0;}
openArray_0_Iud7g38_ans73xenm;
typedef struct seq_0_Ibk2mnh_ask5c81m5{
  NI64 len_0;
  Index_0_braz3ue8c* data_0;}
seq_0_Ibk2mnh_ask5c81m5;
typedef struct openArray_0_Ilo3aqy1_ans73xenm{
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** a_0;
  NI64 len_0;}
openArray_0_Ilo3aqy1_ans73xenm;
typedef struct Complex_0_Ilfacl51_ask5c81m5{
  NF64 re_0;
  NF64 im_0;}
Complex_0_Ilfacl51_ask5c81m5;
typedef struct seq_0_Iotb7mc_alg6wab0a{
  NI64 len_0;
  NI64* data_0;}
seq_0_Iotb7mc_alg6wab0a;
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
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_ask5c81m5{
  ErrorCode_0_sysvq0asl fld_0;
  Index_0_braz3ue8c fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_ask5c81m5;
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
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5{
  ErrorCode_0_sysvq0asl fld_0;
  NI64 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5;
typedef struct X60Qt_0_IAarrayArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZS1_braz3ue8c{
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a[IL64(1)];}
X60Qt_0_IAarrayArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZS1_braz3ue8c;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm{
  ErrorCode_0_sysvq0asl fld_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49bk2mnh_braz3ue8c{
  ErrorCode_0_sysvq0asl fld_0;
  seq_0_Ibk2mnh_ask5c81m5 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49bk2mnh_braz3ue8c;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX57ayX2e0X2ebraz3ue8c_braz3ue8c{
  ErrorCode_0_sysvq0asl fld_0;
  IndexWay_0_braz3ue8c fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX57ayX2e0X2ebraz3ue8c_braz3ue8c;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX492o7qlg1_ask8eew22{
  ErrorCode_0_sysvq0asl fld_0;
  seq_0_I2o7qlg1_ans73xenm fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX492o7qlg1_ask8eew22;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX50ickedX2e0X2ebraz3ue8c_braz3ue8c{
  ErrorCode_0_sysvq0asl fld_0;
  Picked_0_braz3ue8c fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX50ickedX2e0X2ebraz3ue8c_braz3ue8c;
typedef struct X60Qt_0_IAarrayAiS64ZS1_ans73xenm{
  NI64 a[IL64(1)];}
X60Qt_0_IAarrayAiS64ZS1_ans73xenm;
typedef struct X60Qt_0_IAarrayAiS64ZS0_braz3ue8c{
  NI64 a[IL64(0)];}
X60Qt_0_IAarrayAiS64ZS0_braz3ue8c;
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
typedef struct Scalar_0_scaaox7jj{
  DType_0_dtyez3dct1 dtype_0;
  NF64 f_0;
  NF64 im_0;
  NI64 i_0;
  NU64 u_0;}
Scalar_0_scaaox7jj;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53calarX2e0X2escaaox7jj_bachjlq201{
  ErrorCode_0_sysvq0asl fld_0;
  Scalar_0_scaaox7jj fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53calarX2e0X2escaaox7jj_bachjlq201;
typedef struct LongString_0_sysvq0asl{
  NI64 fullLen_0;
  NI64 rc_0;
  NI64 capImpl_0;
  NC8 data_0[];}
LongString_0_sysvq0asl;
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
typedef NU8 DKind_0_dtyez3dct1;

#define dkBool_0_dtyez3dct1 ((NU8)IL64(0))
#define dkSigned_0_dtyez3dct1 ((NU8)IL64(1))
#define dkUnsigned_0_dtyez3dct1 ((NU8)IL64(2))
#define dkFloat_0_dtyez3dct1 ((NU8)IL64(3))
#define dkComplex_0_dtyez3dct1 ((NU8)IL64(4))
typedef N_NIMCALL_PTR(void,  X60Qt_0_IAiS64ZSEAnimcallZAfalseZAR17_sysvq0asl)(NI64);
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
static inline seq_0_I2o7qlg1_ans73xenm newSeqUninit_0_I0qr8ziX60Qbody_0_braz3ue8c(NI64 sizeX60Qb_3);
seq_0_I2o7qlg1_ans73xenm atQ_0_Ivxdlj81_braz3ue8c(X60Qt_0_IAarrayArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZS1_braz3ue8c a_43);
static inline seq_0_Iotb7mc_alg6wab0a newSeqUninit_0_I7whkjh1X60Qbody_0_braz3ue8c(NI64 sizeX60Qb_5);
string_0_sysvq0asl dollarQ_6_Iubkifn_braz3ue8c(NI64 x_9);
static inline NI64* getQ_8_Ii9b88kX60Qbody_0_braz3ue8c(seq_0_Iotb7mc_alg6wab0a* sX60Qb_25, NI64 iX60Qb_44);
static inline seq_0_Ibk2mnh_ask5c81m5 newSeqUninit_0_Ibdmzd91X60Qbody_0_braz3ue8c(NI64 sizeX60Qb_7);
static inline X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** getQ_8_I9q6vih1X60Qbody_0_braz3ue8c(seq_0_I2o7qlg1_ans73xenm* sX60Qb_26, NI64 iX60Qb_45);
static inline void add_0_Iziluo9_braz3ue8c(seq_0_Ibk2mnh_ask5c81m5* s_27, Index_0_braz3ue8c elem_4);
static inline NI64* getQ_11_I07krrj1X60Qbody_0_braz3ue8c(openArray_0_Ij9i6zj_alg6wab0a xX60Qb_10, NI64 idxX60Qb_3);
static inline X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** getQ_11_IbvctcsX60Qbody_0_braz3ue8c(openArray_0_Ilo3aqy1_ans73xenm xX60Qb_11, NI64 idxX60Qb_4);
static inline openArray_0_Ij9i6zj_alg6wab0a toOpenArray_0_I00u0s71_braz3ue8c(X60Qt_0_IAarrayAiS64ZS0_braz3ue8c* x_12);
static inline Index_0_braz3ue8c* getQ_11_Ipbuhzo1X60Qbody_0_braz3ue8c(openArray_0_Iud7g38_ans73xenm xX60Qb_15, NI64 idxX60Qb_5);
void eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c(Index_0_braz3ue8c* dest_0);
void eQwasmovedQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c(Index_0_braz3ue8c* dest_0);
Index_0_braz3ue8c eQdupQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c(Index_0_braz3ue8c* src_0);
void eQdestroyQ_SX50ickedX2e0X2ebraz3ue8c_0_braz3ue8c(Picked_0_braz3ue8c* dest_0);
void eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0);
void eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** dest_0);
X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* src_0);
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_ask5c81m5* dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_ask5c81m5* dest_0);
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0);
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49bk2mnh_0_braz3ue8c(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49bk2mnh_braz3ue8c* dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX492o7qlg1_0_braz3ue8c(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX492o7qlg1_ask8eew22 dest_0);
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX50ickedX2e0X2ebraz3ue8c_0_braz3ue8c(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX50ickedX2e0X2ebraz3ue8c_braz3ue8c* dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49bk2mnh_0_braz3ue8c(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49bk2mnh_braz3ue8c dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX50ickedX2e0X2ebraz3ue8c_0_braz3ue8c(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX50ickedX2e0X2ebraz3ue8c_braz3ue8c* dest_0);
extern DType_0_dtyez3dct1 dtype_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_1);
extern NB8 isInteger_0_dtyez3dct1(DType_0_dtyez3dct1 d_3);
extern string_0_sysvq0asl name_0_dtyez3dct1(DType_0_dtyez3dct1 d_0);
extern NI64 len_4_sysvq0asl(string_0_sysvq0asl s_38);
extern string_0_sysvq0asl newStringOfCap_0_sysvq0asl(NI64 len_8);
extern void add_2_sysvq0asl(string_0_sysvq0asl* s_61, string_0_sysvq0asl part_0);
extern ErrorCode_0_sysvq0asl fail_0_faignbvsy1(string_0_sysvq0asl msg_0);
extern __thread X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* exc_0_sysvq0asl;
extern void nimStrDestroy(string_0_sysvq0asl s_49);
extern NI64 ndim_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_91);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 toInt_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_89);
extern NI64 allocatedSize_0_sysvq0asl(void* p_29);
static inline NI64 recalcCap_0_sysvq0asl(NI64 oldCap_0, NI64 addedElements_0);
extern void* realloc_1_sysvq0asl(void* p_27, NI64 size_34);
extern X60Qt_0_IAiS64ZSEAnimcallZAfalseZAR17_sysvq0asl oomHandler_0_sysvq0asl;
static inline void seqFenceExit_0_sysvq0asl(NB8 fenced_0);
extern DType_0_dtyez3dct1 heldByLists_1_funtz6gny(void);
extern DType_0_dtyez3dct1 fitted_0_defnmf4di(DType_0_dtyez3dct1 d_1, Backend_0_dis5o5k5u1 b_1);
extern Values_0_val65rcmq1 noNumbersYet_0_funtz6gny(DType_0_dtyez3dct1 dtype_0);
extern ErrorCode_0_sysvq0asl gatherLists_0_I6neukk_ask8eew22(Values_0_val65rcmq1* v_6, openArray_0_Ij9i6zj_alg6wab0a x_19, NI64 axis_3);
extern void eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1(Values_0_val65rcmq1* dest_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm arrayOfGathered_0_funtz6gny(Values_0_val65rcmq1* v_5, Backend_0_dis5o5k5u1 backend_1);
extern void eQdestroy_1_Iez2nr5_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_7);
static inline NB8 arcDec_0_sysvq0asl(NI64* memLoc_1);
extern void eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1(Array_Obj_0_dis5o5k5u1 dest_0);
extern void deallocFixed_0_sysvq0asl(void* p_30);
extern void dealloc_1_sysvq0asl(void* p_28);
extern seq_0_Iotb7mc_alg6wab0a shape_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_2);
static inline NI64 len_6_Iq00o2l_ans73xenm(openArray_0_Iud7g38_ans73xenm a_23);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm expandDims_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_96, NI64 axis_1);
static inline NI64 len_3_I12oavy1_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_15);
static inline void nimStrWasMoved(string_0_sysvq0asl* s_48);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm pick_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_30, NI64 axis_2, NI64 at_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm slice_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_29, NI64 axis_1, NI64 start_0, NI64 stop_0, NI64 step_0);
extern string_0_sysvq0asl ampQ_3_sysvq0asl(string_0_sysvq0asl a_72, string_0_sysvq0asl b_22);
extern void eQdestroy_1_I6ixxdt1_ask5c81m5(seq_0_Ibk2mnh_ask5c81m5 s_37);
static inline X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** getQ_8_I9q6vih1_ask5c81m5(seq_0_I2o7qlg1_ans73xenm* s_12, NI64 i_4);
static inline NI64 len_6_I1j98r6_ans73xenm(openArray_0_Ij9i6zj_alg6wab0a a_25);
static inline NI64* getQ_11_I07krrj1_bachjlq201(openArray_0_Ij9i6zj_alg6wab0a x_8, NI64 idx_3);
static inline X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** getQ_11_Ibvctcs_bachjlq201(openArray_0_Ilo3aqy1_ans73xenm x_7, NI64 idx_2);
extern void eQdestroy_1_Iqer3mv1_ans73xenm(seq_0_I2o7qlg1_ans73xenm s_34);
extern NI64 size_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_92);
static inline NI64* getQ_8_Ii9b88k_ans73xenm(seq_0_Iotb7mc_alg6wab0a* s_9, NI64 i_5);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX492o7qlg1_ask8eew22 nonzero_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_175);
static inline void add_0_I4rzua9_ask8eew22(seq_0_I2o7qlg1_ans73xenm* s_6, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* elem_1);
extern Backend_0_dis5o5k5u1 backend_1_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm arange_3_funtz6gny(NI64 stop_4, Backend_0_dis5o5k5u1 backend_37);
static inline NI64 len_3_Imm3s7b_ans73xenm(seq_0_I2o7qlg1_ans73xenm s_18);
static inline void eQwasMoved_1_I1eslkg_ans73xenm(seq_0_I2o7qlg1_ans73xenm* s_35);
static inline openArray_0_Ij9i6zj_alg6wab0a toOpenArray_1_I0f1kd4_ans73xenm(seq_0_Iotb7mc_alg6wab0a* s_13);
static inline void add_0_I8fahwb_ask5c81m5(seq_0_Iotb7mc_alg6wab0a* s_18, NI64 elem_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm reshape_1_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_24, seq_0_Iotb7mc_alg6wab0a shape_2);
static inline openArray_0_Iud7g38_ans73xenm toOpenArray_1_I0nobbw_ask5c81m5(seq_0_Ibk2mnh_ask5c81m5* s_9);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm astype_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_10, DType_0_dtyez3dct1 to_0, NB8 copy_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm to_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_38, Backend_0_dis5o5k5u1 backend_2);
extern seq_0_I2o7qlg1_ans73xenm eQdup_1_Imeqq6_ans73xenm(seq_0_I2o7qlg1_ans73xenm a_30);
static inline openArray_0_Ilo3aqy1_ans73xenm toOpenArray_1_Ih0z3b6_ans73xenm(seq_0_I2o7qlg1_ans73xenm* s_10);
static inline NI64 len_6_I9p49p5_ans73xenm(openArray_0_Ilo3aqy1_ans73xenm a_24);
extern seq_0_Iotb7mc_alg6wab0a atQ_0_Iq62prd_ans73xenm(X60Qt_0_IAarrayAiS64ZS1_ans73xenm a_18);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm take_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_1, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* indices_0, NI64 axis_5);
extern Scalar_0_scaaox7jj scalar_1_scaaox7jj(NI64 x_1, DType_0_dtyez3dct1 dtype_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm filled_0_bachjlq201(DType_0_dtyez3dct1 dtype_0, seq_0_Iotb7mc_alg6wab0a shape_7, Scalar_0_scaaox7jj* s_1, Backend_0_dis5o5k5u1 backend_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm multiply_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_3, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_3);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm add_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_1, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm takeWhere_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_2, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* mask_1, NI64 axis_6);
static inline NB8 seqFenceEnter_0_Ilzwzrs1_ans73xenm(void);
extern ErrorCode_0_sysvq0asl writeWhere_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_14, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* mask_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* b_7);
extern NB8 has_0_bachjlq201(Backend_0_dis5o5k5u1 b_1, Capability_0_connwz6a8 c_0);
extern string_0_sysvq0asl name_0_bachjlq201(Backend_0_dis5o5k5u1 b_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm countNonzero_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_145, NB8 keepdims_36);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53calarX2e0X2escaaox7jj_bachjlq201 item_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_11, openArray_0_Ij9i6zj_alg6wab0a index_0);
extern seq_0_Iotb7mc_alg6wab0a rowStrides_0_shahzjeb5(seq_0_Iotb7mc_alg6wab0a shape_0);
extern seq_0_Iotb7mc_alg6wab0a broadcastStrides_0_shahzjeb5(seq_0_Iotb7mc_alg6wab0a shape_2, seq_0_Iotb7mc_alg6wab0a strides_1, seq_0_Iotb7mc_alg6wab0a to_0, NB8* ok_1);
extern string_0_sysvq0asl shapeText_0_val65rcmq1(seq_0_Iotb7mc_alg6wab0a shape_2);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm broadcastTo_1_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_32, seq_0_Iotb7mc_alg6wab0a shape_6);
extern ErrorCode_0_sysvq0asl scatter_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_15, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* places_0, NI64 axis_0, NI64 axes_0, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* b_8);
extern DKind_0_dtyez3dct1 kind_0_dtyez3dct1(DType_0_dtyez3dct1 d_1);
extern ErrorCode_0_sysvq0asl write_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_13, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* b_6);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53calarX2e0X2escaaox7jj_bachjlq201 fit_0_scaaox7jj(Scalar_0_scaaox7jj* s_5, DType_0_dtyez3dct1 to_0);
extern Scalar_0_scaaox7jj scalar_0_scaaox7jj(NF64 x_0, DType_0_dtyez3dct1 dtype_0);
extern Scalar_0_scaaox7jj scalar_3_scaaox7jj(Complex_0_Ilfacl51_ask5c81m5 x_3, DType_0_dtyez3dct1 dtype_2);
extern Scalar_0_scaaox7jj scalar_2_scaaox7jj(NB8 x_2);
extern void* alloc_1_sysvq0asl(NI64 size_32);
extern LongString_0_sysvq0asl const strlit_0_I17883998204239970631_alg6wab0a;
extern void addInt_0_sysvq0asl(string_0_sysvq0asl* s_0, NI64 x_266);
static inline void arcInc_0_sysvq0asl(NI64* memLoc_0);
extern N_NOINLINE void __attribute__((noreturn)) panic_0_sysvq0asl(string_0_sysvq0asl s_81);
extern LongString_0_sysvq0asl const strlit_0_I12772532834582577562_ans73xenm;
extern LongString_0_sysvq0asl const strlit_0_I7548690297617547839_ans73xenm;
extern LongString_0_sysvq0asl const strlit_0_I1217903439175288556_ans73xenm;
extern LongString_0_sysvq0asl const strlit_0_I15481615969907068260_ans73xenm;
LongString_0_sysvq0asl const strlit_0_I4926112548351830644_braz3ue8c = {
  .fullLen_0 = IL64(12), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "an array of "}
;
LongString_0_sysvq0asl const strlit_0_I7410513190281506005_braz3ue8c = {
  .fullLen_0 = IL64(57), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " between the brackets: it takes bools, which are a mask, "}
;
LongString_0_sysvq0asl const strlit_0_I18096566669511751834_braz3ue8c = {
  .fullLen_0 = IL64(32), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "or integers, which are positions"}
;
LongString_0_sysvq0asl const strlit_0_I5292681608362154005_braz3ue8c = {
  .fullLen_0 = IL64(32), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "a step of 0 between the brackets"}
;
LongString_0_sysvq0asl const strlit_0_I7776204038212384009_braz3ue8c = {
  .fullLen_0 = IL64(63), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "a step after one index: a step goes after a range, or after `_`"}
;
LongString_0_sysvq0asl const strlit_0_I4177768645950287729_braz3ue8c = {
  .fullLen_0 = IL64(54), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "too many indices between the brackets for an array of "}
;
LongString_0_sysvq0asl const strlit_0_I6865939194692388332_braz3ue8c = {
  .fullLen_0 = IL64(58), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = ": a negative number is not an index between the brackets. "}
;
LongString_0_sysvq0asl const strlit_0_I12239943125331215610_braz3ue8c = {
  .fullLen_0 = IL64(19), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "The last item is ^1"}
;
LongString_0_sysvq0asl const strlit_0_I8895070043032488675_braz3ue8c = {
  .fullLen_0 = IL64(40), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " is out of bounds for an axis of length "}
;
LongString_0_sysvq0asl const strlit_0_I3507429074702582651_braz3ue8c = {
  .fullLen_0 = IL64(75), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "a negative number is not an index between the brackets. The last item is ^1"}
;
LongString_0_sysvq0asl const strlit_0_I6185024702672101595_braz3ue8c = {
  .fullLen_0 = IL64(10), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "the range "}
;
LongString_0_sysvq0asl const strlit_0_I12078017025710048371_braz3ue8c = {
  .fullLen_0 = IL64(76), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "two ellipses between the brackets: only one can stand for the axes not named"}
;
LongString_0_sysvq0asl const strlit_0_I10279902246601307160_braz3ue8c = {
  .fullLen_0 = IL64(90), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "two arrays between the brackets can mean two things. For the items (rows[0], columns[0]), "}
;
LongString_0_sysvq0asl const strlit_0_I4497650860374534068_braz3ue8c = {
  .fullLen_0 = IL64(91), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "(rows[1], columns[1]) and so on, write a.pointsAt(rows, columns), and setPointsAt to write "}
;
LongString_0_sysvq0asl const strlit_0_I18166633361038740098_braz3ue8c = {
  .fullLen_0 = IL64(85), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "them. For every row with every column, write a.blockAt(rows, columns), and setBlockAt"}
;
LongString_0_sysvq0asl const strlit_0_I13002383845512608497_braz3ue8c = {
  .fullLen_0 = IL64(82), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "an axis kept between an array of positions and another index: take them one after "}
;
LongString_0_sysvq0asl const strlit_0_I13868238118289878344_braz3ue8c = {
  .fullLen_0 = IL64(80), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "the other, as in a[0][_, rows], or write a.blockAt(rows, _, columns) for a block"}
;
LongString_0_sysvq0asl const strlit_0_I15223262050613787815_braz3ue8c = {
  .fullLen_0 = IL64(10), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "a mask of "}
;
LongString_0_sysvq0asl const strlit_0_I3432707995447991491_braz3ue8c = {
  .fullLen_0 = IL64(45), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " axes in a block: it takes a mask of one axis"}
;
LongString_0_sysvq0asl const strlit_0_I14393957179250563525_braz3ue8c = {
  .fullLen_0 = IL64(17), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "a mask of length "}
;
LongString_0_sysvq0asl const strlit_0_I5333024260538514483_braz3ue8c = {
  .fullLen_0 = IL64(22), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " on an axis of length "}
;
LongString_0_sysvq0asl const strlit_0_I10583079335903799690_braz3ue8c = {
  .fullLen_0 = IL64(83), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "a mask does not go in pairs with another array: a.blockAt(mask, columns) takes the "}
;
LongString_0_sysvq0asl const strlit_0_I7535471756064840189_braz3ue8c = {
  .fullLen_0 = IL64(42), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "columns of the rows where the mask is true"}
;
LongString_0_sysvq0asl const strlit_0_I16583345011897724715_braz3ue8c = {
  .fullLen_0 = IL64(86), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "a write into what an array between the brackets picked: that is a copy, and the write "}
;
LongString_0_sysvq0asl const strlit_0_I1706903170231583315_braz3ue8c = {
  .fullLen_0 = IL64(62), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "would be lost. Write through one pair of brackets, a[mask] = x"}
;
LongString_0_sysvq0asl const strlit_0_I11613069508154359972_braz3ue8c = {
  .fullLen_0 = IL64(12), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "the backend "}
;
LongString_0_sysvq0asl const strlit_0_I1246438941386197903_braz3ue8c = {
  .fullLen_0 = IL64(44), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " takes one value through a mask between the "}
;
LongString_0_sysvq0asl const strlit_0_I6928227720984598840_braz3ue8c = {
  .fullLen_0 = IL64(67), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "brackets, and no other write: `where(mask, x, a)` gives a new array"}
;
LongString_0_sysvq0asl const strlit_0_I9540211060480533340_braz3ue8c = {
  .fullLen_0 = IL64(12), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "a mask with "}
;
LongString_0_sysvq0asl const strlit_0_I5812133975942669632_braz3ue8c = {
  .fullLen_0 = IL64(34), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "the positions between the brackets"}
;
LongString_0_sysvq0asl const strlit_0_I14862990813465229031_braz3ue8c = {
  .fullLen_0 = IL64(15), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " picks a shape "}
;
LongString_0_sysvq0asl const strlit_0_I5503986970393211197_braz3ue8c = {
  .fullLen_0 = IL64(32), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = ", and the values have the shape "}
;
LongString_0_sysvq0asl const strlit_0_I17315126524248070429_braz3ue8c = {
  .fullLen_0 = IL64(8), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "writing "}
;
LongString_0_sysvq0asl const strlit_0_I14803565864370819106_braz3ue8c = {
  .fullLen_0 = IL64(18), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " into an array of "}
;
LongString_0_sysvq0asl const strlit_0_I5166777746981474550_braz3ue8c = {
  .fullLen_0 = IL64(63), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " would lose the fractions: convert the value first, with astype"}
;
LongString_0_sysvq0asl const strlit_0_I15726085547407459543_braz3ue8c = {
  .fullLen_0 = IL64(47), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "assignWhere takes one mask between the brackets"}
;
Index_0_braz3ue8c specialIndex_0_braz3ue8c(IndexKind_0_braz3ue8c kind_0){
  Index_0_braz3ue8c result_0;
  {
    {
      {
        seq_0_I2o7qlg1_ans73xenm* sX60Qh_3 = (&(*(&result_0)).by_0);
        {
          (*sX60Qh_3).len_0 = IL64(0);
          (*sX60Qh_3).data_0 = NIM_NIL;
          returnLabelX60Qh_4: ;}}
      returnLabelX60Qh_2: ;}}
  seq_0_I2o7qlg1_ans73xenm X60Qx_0;
  {
    {
      X60Qx_0 = (seq_0_I2o7qlg1_ans73xenm){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_10: ;}}
  seq_0_I2o7qlg1_ans73xenm X60Qtmp_0 = X60Qx_0;
  result_0 = (Index_0_braz3ue8c){
    .kind_0 = kind_0, .first_0 = IL64(0), .last_0 = IL64(0), .step_0 = IL64(1), .firstFromEnd_0 = NIM_FALSE, .lastFromEnd_0 = NIM_FALSE, .firstOpen_0 = NIM_FALSE, .lastOpen_0 = NIM_FALSE, .way_0 = IL64(0), .by_0 = X60Qtmp_0}
  ;
  return result_0;}
Index_0_braz3ue8c toIndex_0_braz3ue8c(NI64 i_0){
  Index_0_braz3ue8c result_1;
  {
    {
      {
        seq_0_I2o7qlg1_ans73xenm* sX60Qh_20 = (&(*(&result_1)).by_0);
        {
          (*sX60Qh_20).len_0 = IL64(0);
          (*sX60Qh_20).data_0 = NIM_NIL;
          returnLabelX60Qh_21: ;}}
      returnLabelX60Qh_19: ;}}
  seq_0_I2o7qlg1_ans73xenm X60Qx_1;
  {
    {
      X60Qx_1 = (seq_0_I2o7qlg1_ans73xenm){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_27: ;}}
  seq_0_I2o7qlg1_ans73xenm X60Qtmp_1 = X60Qx_1;
  result_1 = (Index_0_braz3ue8c){
    .kind_0 = IL64(0), .first_0 = i_0, .last_0 = IL64(0), .step_0 = IL64(1), .firstFromEnd_0 = NIM_FALSE, .lastFromEnd_0 = NIM_FALSE, .firstOpen_0 = NIM_FALSE, .lastOpen_0 = NIM_FALSE, .way_0 = IL64(0), .by_0 = X60Qtmp_1}
  ;
  return result_1;}
Index_0_braz3ue8c toIndex_1_braz3ue8c(NI64 i_1){
  Index_0_braz3ue8c result_2;
  {
    {
      {
        seq_0_I2o7qlg1_ans73xenm* sX60Qh_37 = (&(*(&result_2)).by_0);
        {
          (*sX60Qh_37).len_0 = IL64(0);
          (*sX60Qh_37).data_0 = NIM_NIL;
          returnLabelX60Qh_38: ;}}
      returnLabelX60Qh_36: ;}}
  seq_0_I2o7qlg1_ans73xenm X60Qx_2;
  {
    {
      X60Qx_2 = (seq_0_I2o7qlg1_ans73xenm){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_44: ;}}
  seq_0_I2o7qlg1_ans73xenm X60Qtmp_2 = X60Qx_2;
  result_2 = (Index_0_braz3ue8c){
    .kind_0 = IL64(0), .first_0 = i_1, .last_0 = IL64(0), .step_0 = IL64(1), .firstFromEnd_0 = NIM_TRUE, .lastFromEnd_0 = NIM_FALSE, .firstOpen_0 = NIM_FALSE, .lastOpen_0 = NIM_FALSE, .way_0 = IL64(0), .by_0 = X60Qtmp_2}
  ;
  return result_2;}
Index_0_braz3ue8c toIndex_2_braz3ue8c(HSlice_0_I6e0t4q1_ans73xenm s_0){
  Index_0_braz3ue8c result_3;
  {
    {
      {
        seq_0_I2o7qlg1_ans73xenm* sX60Qh_54 = (&(*(&result_3)).by_0);
        {
          (*sX60Qh_54).len_0 = IL64(0);
          (*sX60Qh_54).data_0 = NIM_NIL;
          returnLabelX60Qh_55: ;}}
      returnLabelX60Qh_53: ;}}
  seq_0_I2o7qlg1_ans73xenm X60Qx_3;
  {
    {
      X60Qx_3 = (seq_0_I2o7qlg1_ans73xenm){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_61: ;}}
  seq_0_I2o7qlg1_ans73xenm X60Qtmp_3 = X60Qx_3;
  result_3 = (Index_0_braz3ue8c){
    .kind_0 = IL64(1), .first_0 = s_0.a_0, .last_0 = s_0.b_0, .step_0 = IL64(1), .firstFromEnd_0 = NIM_FALSE, .lastFromEnd_0 = NIM_FALSE, .firstOpen_0 = NIM_FALSE, .lastOpen_0 = NIM_FALSE, .way_0 = IL64(0), .by_0 = X60Qtmp_3}
  ;
  return result_3;}
Index_0_braz3ue8c toIndex_3_braz3ue8c(HSlice_0_Ii5kgy01_ans73xenm s_1){
  Index_0_braz3ue8c result_4;
  {
    {
      {
        seq_0_I2o7qlg1_ans73xenm* sX60Qh_71 = (&(*(&result_4)).by_0);
        {
          (*sX60Qh_71).len_0 = IL64(0);
          (*sX60Qh_71).data_0 = NIM_NIL;
          returnLabelX60Qh_72: ;}}
      returnLabelX60Qh_70: ;}}
  seq_0_I2o7qlg1_ans73xenm X60Qx_4;
  {
    {
      X60Qx_4 = (seq_0_I2o7qlg1_ans73xenm){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_78: ;}}
  seq_0_I2o7qlg1_ans73xenm X60Qtmp_4 = X60Qx_4;
  result_4 = (Index_0_braz3ue8c){
    .kind_0 = IL64(1), .first_0 = s_1.a_0, .last_0 = s_1.b_0, .step_0 = IL64(1), .firstFromEnd_0 = NIM_FALSE, .lastFromEnd_0 = NIM_TRUE, .firstOpen_0 = NIM_FALSE, .lastOpen_0 = NIM_FALSE, .way_0 = IL64(0), .by_0 = X60Qtmp_4}
  ;
  return result_4;}
Index_0_braz3ue8c toIndex_4_braz3ue8c(HSlice_0_Inp0feh1_braz3ue8c s_2){
  Index_0_braz3ue8c result_5;
  {
    {
      {
        seq_0_I2o7qlg1_ans73xenm* sX60Qh_88 = (&(*(&result_5)).by_0);
        {
          (*sX60Qh_88).len_0 = IL64(0);
          (*sX60Qh_88).data_0 = NIM_NIL;
          returnLabelX60Qh_89: ;}}
      returnLabelX60Qh_87: ;}}
  seq_0_I2o7qlg1_ans73xenm X60Qx_5;
  {
    {
      X60Qx_5 = (seq_0_I2o7qlg1_ans73xenm){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_95: ;}}
  seq_0_I2o7qlg1_ans73xenm X60Qtmp_5 = X60Qx_5;
  result_5 = (Index_0_braz3ue8c){
    .kind_0 = IL64(1), .first_0 = s_2.a_0, .last_0 = s_2.b_0, .step_0 = IL64(1), .firstFromEnd_0 = NIM_TRUE, .lastFromEnd_0 = NIM_TRUE, .firstOpen_0 = NIM_FALSE, .lastOpen_0 = NIM_FALSE, .way_0 = IL64(0), .by_0 = X60Qtmp_5}
  ;
  return result_5;}
Index_0_braz3ue8c toIndex_5_braz3ue8c(HSlice_0_I51gfm81_ask5c81m5 s_3){
  Index_0_braz3ue8c result_6;
  {
    {
      {
        seq_0_I2o7qlg1_ans73xenm* sX60Qh_105 = (&(*(&result_6)).by_0);
        {
          (*sX60Qh_105).len_0 = IL64(0);
          (*sX60Qh_105).data_0 = NIM_NIL;
          returnLabelX60Qh_106: ;}}
      returnLabelX60Qh_104: ;}}
  seq_0_I2o7qlg1_ans73xenm X60Qx_6;
  {
    {
      X60Qx_6 = (seq_0_I2o7qlg1_ans73xenm){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_112: ;}}
  seq_0_I2o7qlg1_ans73xenm X60Qtmp_6 = X60Qx_6;
  result_6 = (Index_0_braz3ue8c){
    .kind_0 = IL64(1), .first_0 = s_3.a_0, .last_0 = s_3.b_0, .step_0 = IL64(1), .firstFromEnd_0 = NIM_TRUE, .lastFromEnd_0 = NIM_FALSE, .firstOpen_0 = NIM_FALSE, .lastOpen_0 = NIM_FALSE, .way_0 = IL64(0), .by_0 = X60Qtmp_6}
  ;
  return result_6;}
Index_0_braz3ue8c toIndex_6_braz3ue8c(Index_0_braz3ue8c* i_2){
  Index_0_braz3ue8c result_7;
  {
    {
      {
        seq_0_I2o7qlg1_ans73xenm* sX60Qh_122 = (&(*(&result_7)).by_0);
        {
          (*sX60Qh_122).len_0 = IL64(0);
          (*sX60Qh_122).data_0 = NIM_NIL;
          returnLabelX60Qh_123: ;}}
      returnLabelX60Qh_121: ;}}
  result_7 = eQdupQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&(*i_2)));
  return result_7;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_ask5c81m5 toIndex_7_braz3ue8c(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* i_3){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_ask5c81m5 result_8;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&result_8));
  result_8.fld_0 = IL64(0);
  {
    DType_0_dtyez3dct1 X60Qx_8 = dtype_0_bachjlq201(i_3);
    if  (X60Qx_8 == IL64(0)) {
      {
        goto X60QL_7;}}
    ;
    {
      DType_0_dtyez3dct1 X60Qx_9 = dtype_0_bachjlq201(i_3);
      NB8 X60Qx_10 = isInteger_0_dtyez3dct1(X60Qx_9);
      if  (X60Qx_10) {
        {
          goto X60QL_7;}}
      ;}
    DType_0_dtyez3dct1 X60Qx_11 = dtype_0_bachjlq201(i_3);
    string_0_sysvq0asl X60Qdc_1 = name_0_dtyez3dct1(X60Qx_11);
    NI64 X60Qx_12 = len_4_sysvq0asl(X60Qdc_1);
    string_0_sysvq0asl X60Qdc_2 = newStringOfCap_0_sysvq0asl(((NI64)(X60Qx_12 + IL64(101))));
    add_2_sysvq0asl((&X60Qdc_2), (string_0_sysvq0asl){
      .bytes_0 = 7021800530505523710ull, .more_0 = (&strlit_0_I4926112548351830644_braz3ue8c)}
    );
    add_2_sysvq0asl((&X60Qdc_2), X60Qdc_1);
    add_2_sysvq0asl((&X60Qdc_2), (string_0_sysvq0asl){
      .bytes_0 = 7306377312279339262ull, .more_0 = (&strlit_0_I7410513190281506005_braz3ue8c)}
    );
    add_2_sysvq0asl((&X60Qdc_2), (string_0_sysvq0asl){
      .bytes_0 = 7310589492924149758ull, .more_0 = (&strlit_0_I18096566669511751834_braz3ue8c)}
    );
    ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qdc_2);
    if  (X60QcanRaise_0) {
      result_8.fld_0 = X60QcanRaise_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_0 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      nimStrDestroy(X60Qdc_2);
      nimStrDestroy(X60Qdc_1);
      exc_0_sysvq0asl = X60QexitExc_0;
      return result_8;}
    ;
    nimStrDestroy(X60Qdc_2);
    nimStrDestroy(X60Qdc_1);}
  X60QL_7: ;
  {
    DType_0_dtyez3dct1 X60Qx_15 = dtype_0_bachjlq201(i_3);
    if  (X60Qx_15 == IL64(0)) {
      {
        goto X60QL_14;}}
    ;
    {
      NI64 X60Qx_16 = ndim_0_funtz6gny(i_3);
      if  ((!(X60Qx_16 == IL64(0)))) {
        {
          goto X60QL_14;}}
      ;}
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 X60Qx_17 = toInt_0_funtz6gny(i_3);
    if  (X60Qx_17.fld_0) {
      result_8.fld_0 = X60Qx_17.fld_0;
      return result_8;}
    ;
    Index_0_braz3ue8c* X60Qlhs_7 = (&result_8.fld_1);
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&(*X60Qlhs_7)));
    Index_0_braz3ue8c X60Qxc_0 = toIndex_0_braz3ue8c(X60Qx_17.fld_1);
    (*X60Qlhs_7) = X60Qxc_0;}
  goto X60QL_13;
  X60QL_14: ;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_1 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(i_3);
    seq_0_I2o7qlg1_ans73xenm X60Qx_18 = atQ_0_Ivxdlj81_braz3ue8c((X60Qt_0_IAarrayArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZS1_braz3ue8c){
      .a = {
        X60Qxc_1}}
    );
    Index_0_braz3ue8c* X60Qlhs_8 = (&result_8.fld_1);
    seq_0_I2o7qlg1_ans73xenm X60Qtmp_9 = X60Qx_18;
    eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&(*X60Qlhs_8)));
    (*X60Qlhs_8) = (Index_0_braz3ue8c){
      .kind_0 = IL64(5), .first_0 = IL64(0), .last_0 = IL64(0), .step_0 = IL64(1), .firstFromEnd_0 = NIM_FALSE, .lastFromEnd_0 = NIM_FALSE, .firstOpen_0 = NIM_FALSE, .lastOpen_0 = NIM_FALSE, .way_0 = IL64(0), .by_0 = X60Qtmp_9}
    ;}
  X60QL_13: ;
  return result_8;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_ask5c81m5 toIndex_8_braz3ue8c(openArray_0_Ij9i6zj_alg6wab0a i_4){
  NB8 LENGC_OVF_ = NIM_FALSE;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_ask5c81m5 result_9;
  {
    {
      {
        Index_0_braz3ue8c* destX60Qh_126 = (&(*(&result_9)).fld_1);
        {
          {
            seq_0_I2o7qlg1_ans73xenm* sX60Qh_128 = (&(*destX60Qh_126).by_0);
            {
              (*sX60Qh_128).len_0 = IL64(0);
              (*sX60Qh_128).data_0 = NIM_NIL;
              returnLabelX60Qh_129: ;}}
          returnLabelX60Qh_127: ;}}
      returnLabelX60Qh_125: ;}}
  result_9.fld_0 = IL64(0);
  seq_0_Iotb7mc_alg6wab0a list_0;
  {
    {
      list_0 = (seq_0_Iotb7mc_alg6wab0a){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_135: ;}}
  {
    NI64 X60Qii_0 = IL64(0);
    NI64 X60Qii_1;
    {
      {
        X60Qii_1 = i_4.len_0;
        returnLabelX60Qh_145: ;}}
    if  (X60Qii_0 < X60Qii_1) {
      while  (NIM_TRUE) {
        {
          NI64* X60Qii_2;
          {
            {
              X60Qii_2 = (&i_4.a_0[X60Qii_0]);
              returnLabelX60Qh_149: ;}}
          {
            {
              NI64 elemX60Qh_151 = (*X60Qii_2);
              {
                NB8 fencedX60Qh_152;
                {
                  {
                    fencedX60Qh_152 = NIM_FALSE;
                    returnLabelX60Qh_161: ;}}
                NI64 LX60Qh_153 = (*(&list_0)).len_0;
                {
                  NI64 X60QxX60Qh_154;
                  {
                    seq_0_Iotb7mc_alg6wab0a sX60Qh_162 = (*(&list_0));
                    {
                      if  ((!(sX60Qh_162.data_0 == NIM_NIL))) {
                        {
                          NI64 X60QxX60Qh_165 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_162.data_0)));
                          X60QxX60Qh_154 = X60QxX60Qh_165;}}
                      else {
                        {
                          X60QxX60Qh_154 = IL64(0);}}
                      ;
                      returnLabelX60Qh_166: ;}}
                  if  ((!(X60QxX60Qh_154 < ((NI64)(((NI64)(LX60Qh_153 * sizeof(NI64))) + sizeof(NI64)))))) {
                    goto X60QLX60Qh_156;}
                  ;
                  {
                    NB8 X60QxX60Qh_155;
                    {
                      {
                        NI64 X60QxX60Qh_170;
                        {
                          seq_0_Iotb7mc_alg6wab0a sX60Qh_177 = (*(&list_0));
                          {
                            if  ((!(sX60Qh_177.data_0 == NIM_NIL))) {
                              {
                                NI64 X60QxX60Qh_180 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_177.data_0)));
                                X60QxX60Qh_170 = X60QxX60Qh_180;}}
                            else {
                              {
                                X60QxX60Qh_170 = IL64(0);}}
                            ;
                            returnLabelX60Qh_181: ;}}
                        NI64 oldCapX60Qh_171 = ((NI64)_Qlengc_sdiv64(X60QxX60Qh_170, sizeof(NI64)));
                        NI64 newCapX60Qh_172 = recalcCap_0_sysvq0asl(oldCapX60Qh_171, IL64(1));
                        NI64 memSizeX60Qh_173;
                        {
                          {
                            NI64 X60QconstRefTempX60Qh_184;
                            LENGC_OVF_ = __builtin_mul_overflow(newCapX60Qh_172, sizeof(NI64), &X60QconstRefTempX60Qh_184);
                            memSizeX60Qh_173 = X60QconstRefTempX60Qh_184;
                            if  (LENGC_OVF_) {
                              goto XC2QXB4QctX60Qh_186;}
                            ;
                            XC2QXB4QczX60Qh_185: ;
                            if  ((!(((NI64)IL64(4611686018427387903)) < newCapX60Qh_172))) {
                              goto XC2QXB4QceX60Qh_187;}
                            ;
                            XC2QXB4QctX60Qh_186: ;
                            {
                              memSizeX60Qh_173 = ((NI64)IL64(9223372036854775807));}
                            XC2QXB4QceX60Qh_187: ;
                            returnLabelX60Qh_188: ;}}
                        void* X60QxX60Qh_174 = realloc_1_sysvq0asl(((void*)((void*)(*(&list_0)).data_0)), memSizeX60Qh_173);
                        NI64* pX60Qh_175 = ((NI64*)X60QxX60Qh_174);
                        if  (pX60Qh_175 == NIM_NIL) {
                          oomHandler_0_sysvq0asl(memSizeX60Qh_173);
                          X60QxX60Qh_155 = NIM_FALSE;}
                        else {
                          (*(&list_0)).data_0 = pX60Qh_175;
                          X60QxX60Qh_155 = NIM_TRUE;}
                        ;
                        returnLabelX60Qh_176: ;}}
                    if  (X60QxX60Qh_155) {
                      goto X60QLX60Qh_156;}
                    ;}
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_152);}
                goto X60QLX60Qh_158;
                X60QLX60Qh_156: ;
                {
                  (*(&list_0)).data_0[LX60Qh_153] = elemX60Qh_151;
                  NI64* X60QdesugarX60Qh_157 = (&(*(&list_0)).len_0);
                  (*X60QdesugarX60Qh_157) = ((NI64)((*X60QdesugarX60Qh_157) + IL64(1)));
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_152);}
                X60QLX60Qh_158: ;
                returnLabelX60Qh_159: ;}}}
          X60Qii_0 = ((NI64)(X60Qii_0 + IL64(1)));}
        {
          {
            X60Qii_1 = i_4.len_0;
            returnLabelX60Qh_191: ;}}
        if (!(X60Qii_0 < X60Qii_1)) break;}}
    ;
    X60Qii_3: ;}
  XC2QXB4Qlx_1: ;
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_19;
  {
    {
      NI64* X60QxX60Qh_194;
      {
        {
          X60QxX60Qh_194 = (*(&list_0)).data_0;
          returnLabelX60Qh_198: ;}}
      X60Qx_19 = (openArray_0_Ij9i6zj_alg6wab0a){
        .a_0 = X60QxX60Qh_194, .len_0 = (*(&list_0)).len_0}
      ;
      returnLabelX60Qh_195: ;}}
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_20;
  {
    {
      {
        {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_211 = (&(*(&X60Qx_20)).fld_1);
            {
              (*destX60Qh_211) = NIM_NIL;
              returnLabelX60Qh_212: ;}}
          returnLabelX60Qh_210: ;}}
      X60Qx_20.fld_0 = IL64(0);
      DType_0_dtyez3dct1 X60QxX60Qh_202 = heldByLists_1_funtz6gny();
      DType_0_dtyez3dct1 X60QxX60Qh_203 = fitted_0_defnmf4di(X60QxX60Qh_202, IL64(0));
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaiseX60Qh_204;
      {
        {
          {
            {
              eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c((&(*(&X60QcanRaiseX60Qh_204)).fld_1));
              returnLabelX60Qh_226: ;}}
          X60QcanRaiseX60Qh_204.fld_0 = IL64(0);
          Values_0_val65rcmq1 gatheredX60Qh_217 = noNumbersYet_0_funtz6gny(X60QxX60Qh_203);
          ErrorCode_0_sysvq0asl X60QcanRaiseX60Qh_218 = gatherLists_0_I6neukk_ask8eew22((&gatheredX60Qh_217), X60Qx_19, IL64(0));
          if  (X60QcanRaiseX60Qh_218) {
            X60QcanRaiseX60Qh_204.fld_0 = X60QcanRaiseX60Qh_218;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_219 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&gatheredX60Qh_217));
            exc_0_sysvq0asl = X60QexitExcX60Qh_219;
            goto returnLabelX60Qh_224;}
          ;
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaiseX60Qh_220 = arrayOfGathered_0_funtz6gny((&gatheredX60Qh_217), IL64(0));
          if  (X60QcanRaiseX60Qh_220.fld_0) {
            X60QcanRaiseX60Qh_204.fld_0 = X60QcanRaiseX60Qh_220.fld_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_221 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60QcanRaiseX60Qh_220);
            eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&gatheredX60Qh_217));
            exc_0_sysvq0asl = X60QexitExcX60Qh_221;
            goto returnLabelX60Qh_224;}
          ;
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60QlhsX60Qh_222 = (&X60QcanRaiseX60Qh_204.fld_1);
          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c((*X60QlhsX60Qh_222));
          (*X60QlhsX60Qh_222) = X60QcanRaiseX60Qh_220.fld_1;
          eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c((&X60QcanRaiseX60Qh_220.fld_1));
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_223 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60QcanRaiseX60Qh_220);
          eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&gatheredX60Qh_217));
          exc_0_sysvq0asl = X60QexitExcX60Qh_223;
          returnLabelX60Qh_224: ;}}
      if  (X60QcanRaiseX60Qh_204.fld_0) {
        X60Qx_20.fld_0 = X60QcanRaiseX60Qh_204.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_205 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60QcanRaiseX60Qh_204);
        exc_0_sysvq0asl = X60QexitExcX60Qh_205;
        goto returnLabelX60Qh_208;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60QlhsX60Qh_206 = (&X60Qx_20.fld_1);
      eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c((*X60QlhsX60Qh_206));
      (*X60QlhsX60Qh_206) = X60QcanRaiseX60Qh_204.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c((&X60QcanRaiseX60Qh_204.fld_1));
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_207 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60QcanRaiseX60Qh_204);
      exc_0_sysvq0asl = X60QexitExcX60Qh_207;
      returnLabelX60Qh_208: ;}}
  if  (X60Qx_20.fld_0) {
    result_9.fld_0 = X60Qx_20.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_1 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60Qx_20);
    eQdestroy_1_Iez2nr5_alg6wab0a(list_0);
    exc_0_sysvq0asl = X60QexitExc_1;
    return result_9;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_ask5c81m5 X60QcanRaise_0 = toIndex_7_braz3ue8c(X60Qx_20.fld_1);
  if  (X60QcanRaise_0.fld_0) {
    result_9.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_2 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60QcanRaise_0));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60Qx_20);
    eQdestroy_1_Iez2nr5_alg6wab0a(list_0);
    exc_0_sysvq0asl = X60QexitExc_2;
    return result_9;}
  ;
  Index_0_braz3ue8c* X60Qlhs_10 = (&result_9.fld_1);
  eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&(*X60Qlhs_10)));
  (*X60Qlhs_10) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_3 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&X60QcanRaise_0));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60Qx_20);
  eQdestroy_1_Iez2nr5_alg6wab0a(list_0);
  exc_0_sysvq0asl = X60QexitExc_3;
  return result_9;}
NI64 before_0_braz3ue8c(NI64 last_0){
  NI64 result_11;
  result_11 = ((NI64)(last_0 - IL64(1)));
  return result_11;}
NI64 before_1_braz3ue8c(NI64 last_1){
  NI64 result_12;
  result_12 = ((NI64)((NI64)(last_1 + IL64(1))));
  return result_12;}
Index_0_braz3ue8c startingAt_0_braz3ue8c(NI64 first_0){
  Index_0_braz3ue8c result_13;
  {
    {
      {
        seq_0_I2o7qlg1_ans73xenm* sX60Qh_229 = (&(*(&result_13)).by_0);
        {
          (*sX60Qh_229).len_0 = IL64(0);
          (*sX60Qh_229).data_0 = NIM_NIL;
          returnLabelX60Qh_230: ;}}
      returnLabelX60Qh_228: ;}}
  seq_0_I2o7qlg1_ans73xenm X60Qx_21;
  {
    {
      X60Qx_21 = (seq_0_I2o7qlg1_ans73xenm){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_236: ;}}
  seq_0_I2o7qlg1_ans73xenm X60Qtmp_11 = X60Qx_21;
  result_13 = (Index_0_braz3ue8c){
    .kind_0 = IL64(1), .first_0 = first_0, .last_0 = IL64(0), .step_0 = IL64(1), .firstFromEnd_0 = NIM_FALSE, .lastFromEnd_0 = NIM_FALSE, .firstOpen_0 = NIM_FALSE, .lastOpen_0 = NIM_TRUE, .way_0 = IL64(0), .by_0 = X60Qtmp_11}
  ;
  return result_13;}
Index_0_braz3ue8c startingAt_1_braz3ue8c(NI64 first_1){
  Index_0_braz3ue8c result_14;
  {
    {
      {
        seq_0_I2o7qlg1_ans73xenm* sX60Qh_246 = (&(*(&result_14)).by_0);
        {
          (*sX60Qh_246).len_0 = IL64(0);
          (*sX60Qh_246).data_0 = NIM_NIL;
          returnLabelX60Qh_247: ;}}
      returnLabelX60Qh_245: ;}}
  seq_0_I2o7qlg1_ans73xenm X60Qx_22;
  {
    {
      X60Qx_22 = (seq_0_I2o7qlg1_ans73xenm){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_253: ;}}
  seq_0_I2o7qlg1_ans73xenm X60Qtmp_12 = X60Qx_22;
  result_14 = (Index_0_braz3ue8c){
    .kind_0 = IL64(1), .first_0 = first_1, .last_0 = IL64(0), .step_0 = IL64(1), .firstFromEnd_0 = NIM_TRUE, .lastFromEnd_0 = NIM_FALSE, .firstOpen_0 = NIM_FALSE, .lastOpen_0 = NIM_TRUE, .way_0 = IL64(0), .by_0 = X60Qtmp_12}
  ;
  return result_14;}
Index_0_braz3ue8c upTo_0_braz3ue8c(NI64 last_2){
  Index_0_braz3ue8c result_15;
  {
    {
      {
        seq_0_I2o7qlg1_ans73xenm* sX60Qh_263 = (&(*(&result_15)).by_0);
        {
          (*sX60Qh_263).len_0 = IL64(0);
          (*sX60Qh_263).data_0 = NIM_NIL;
          returnLabelX60Qh_264: ;}}
      returnLabelX60Qh_262: ;}}
  seq_0_I2o7qlg1_ans73xenm X60Qx_23;
  {
    {
      X60Qx_23 = (seq_0_I2o7qlg1_ans73xenm){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_270: ;}}
  seq_0_I2o7qlg1_ans73xenm X60Qtmp_13 = X60Qx_23;
  result_15 = (Index_0_braz3ue8c){
    .kind_0 = IL64(1), .first_0 = IL64(0), .last_0 = last_2, .step_0 = IL64(1), .firstFromEnd_0 = NIM_FALSE, .lastFromEnd_0 = NIM_FALSE, .firstOpen_0 = NIM_TRUE, .lastOpen_0 = NIM_FALSE, .way_0 = IL64(0), .by_0 = X60Qtmp_13}
  ;
  return result_15;}
Index_0_braz3ue8c upTo_1_braz3ue8c(NI64 last_3){
  Index_0_braz3ue8c result_16;
  {
    {
      {
        seq_0_I2o7qlg1_ans73xenm* sX60Qh_280 = (&(*(&result_16)).by_0);
        {
          (*sX60Qh_280).len_0 = IL64(0);
          (*sX60Qh_280).data_0 = NIM_NIL;
          returnLabelX60Qh_281: ;}}
      returnLabelX60Qh_279: ;}}
  seq_0_I2o7qlg1_ans73xenm X60Qx_24;
  {
    {
      X60Qx_24 = (seq_0_I2o7qlg1_ans73xenm){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_287: ;}}
  seq_0_I2o7qlg1_ans73xenm X60Qtmp_14 = X60Qx_24;
  result_16 = (Index_0_braz3ue8c){
    .kind_0 = IL64(1), .first_0 = IL64(0), .last_0 = last_3, .step_0 = IL64(1), .firstFromEnd_0 = NIM_FALSE, .lastFromEnd_0 = NIM_TRUE, .firstOpen_0 = NIM_TRUE, .lastOpen_0 = NIM_FALSE, .way_0 = IL64(0), .by_0 = X60Qtmp_14}
  ;
  return result_16;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_ask5c81m5 stepped_0_braz3ue8c(Index_0_braz3ue8c* i_5, NI64 step_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_ask5c81m5 result_17;
  {
    {
      {
        Index_0_braz3ue8c* destX60Qh_297 = (&(*(&result_17)).fld_1);
        {
          {
            seq_0_I2o7qlg1_ans73xenm* sX60Qh_299 = (&(*destX60Qh_297).by_0);
            {
              (*sX60Qh_299).len_0 = IL64(0);
              (*sX60Qh_299).data_0 = NIM_NIL;
              returnLabelX60Qh_300: ;}}
          returnLabelX60Qh_298: ;}}
      returnLabelX60Qh_296: ;}}
  result_17.fld_0 = IL64(0);
  if  (step_0 == IL64(0)) {
    {
      ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1((string_0_sysvq0asl){
        .bytes_0 = 2337479757427401214ull, .more_0 = (&strlit_0_I5292681608362154005_braz3ue8c)}
      );
      if  (X60QcanRaise_0) {
        result_17.fld_0 = X60QcanRaise_0;
        return result_17;}
      ;}}
  ;
  if  ((*i_5).kind_0 == IL64(1)) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qcz_3: ;
  if  ((*i_5).kind_0 == IL64(2)) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qct_1: ;
  {
    ErrorCode_0_sysvq0asl X60QcanRaise_1 = fail_0_faignbvsy1((string_0_sysvq0asl){
      .bytes_0 = 2337479757427401214ull, .more_0 = (&strlit_0_I7776204038212384009_braz3ue8c)}
    );
    if  (X60QcanRaise_1) {
      result_17.fld_0 = X60QcanRaise_1;
      return result_17;}
    ;}
  XC2QXB4Qce_2: ;
  Index_0_braz3ue8c* X60Qlhs_15 = (&result_17.fld_1);
  {
    Index_0_braz3ue8c* destX60Qh_301 = (&(*X60Qlhs_15));
    {
      {
        seq_0_I2o7qlg1_ans73xenm sX60Qh_303 = (*destX60Qh_301).by_0;
        {
          if  ((!(sX60Qh_303.data_0 == NIM_NIL))) {
            {
              NI64 iX60Qh_304 = IL64(0);
              if  (iX60Qh_304 < sX60Qh_303.len_0) {
                while  (NIM_TRUE) {
                  {
                    {
                      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_308 = sX60Qh_303.data_0[iX60Qh_304];
                      {
                        if  (destX60Qh_308) {
                          NB8 X60QxX60Qh_309 = arcDec_0_sysvq0asl((&(*destX60Qh_308).r_00));
                          if  (X60QxX60Qh_309) {
                            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_308).d_00);
                            deallocFixed_0_sysvq0asl(destX60Qh_308);}
                          ;}
                        ;
                        returnLabelX60Qh_310: ;}}
                    iX60Qh_304 = ((NI64)(iX60Qh_304 + IL64(1)));}
                  if (!(iX60Qh_304 < sX60Qh_303.len_0)) break;}}
              ;
              XC2QXB4QlxX60Qh_305: ;
              NB8 fencedX60Qh_306;
              {
                {
                  fencedX60Qh_306 = NIM_FALSE;
                  returnLabelX60Qh_312: ;}}
              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_303.data_0)));
              seqFenceExit_0_sysvq0asl(fencedX60Qh_306);}}
          ;
          returnLabelX60Qh_307: ;}}
      returnLabelX60Qh_302: ;}}
  Index_0_braz3ue8c X60Qxc_2 = eQdupQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&(*i_5)));
  (*X60Qlhs_15) = X60Qxc_2;
  result_17.fld_1.step_0 = step_0;
  return result_17;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm plainIndex_0_braz3ue8c(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_0, openArray_0_Iud7g38_ans73xenm indices_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_18;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c((&result_18));
  result_18.fld_0 = IL64(0);
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_16 = (&result_18.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c((*X60Qlhs_16));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_3 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(a_0);
  (*X60Qlhs_16) = X60Qxc_3;
  seq_0_Iotb7mc_alg6wab0a lengths_0 = shape_0_bachjlq201(a_0);
  NI64 axis_0 = IL64(0);
  NI64 own_0 = IL64(0);
  {
    NI64 X60Qii_4 = IL64(0);
    NI64 X60Qii_5 = len_6_Iq00o2l_ans73xenm(indices_0);
    if  (X60Qii_4 < X60Qii_5) {
      while  (NIM_TRUE) {
        {
          Index_0_braz3ue8c* X60Qii_6 = getQ_11_Ipbuhzo1X60Qbody_0_braz3ue8c(indices_0, X60Qii_4);
          {
            {
              if  ((*X60Qii_6).kind_0 == IL64(3)) {
                {
                  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = expandDims_0_funtz6gny(result_18.fld_1, axis_0);
                  if  (X60QcanRaise_0.fld_0) {
                    result_18.fld_0 = X60QcanRaise_0.fld_0;
                    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_4 = exc_0_sysvq0asl;
                    exc_0_sysvq0asl = NIM_NIL;
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60QcanRaise_0);
                    eQdestroy_1_Iez2nr5_alg6wab0a(lengths_0);
                    exc_0_sysvq0asl = X60QexitExc_4;
                    return result_18;}
                  ;
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_17 = (&result_18.fld_1);
                  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c((*X60Qlhs_17));
                  (*X60Qlhs_17) = X60QcanRaise_0.fld_1;
                  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c((&X60QcanRaise_0.fld_1));
                  axis_0 = ((NI64)(axis_0 + IL64(1)));
                  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_5 = exc_0_sysvq0asl;
                  exc_0_sysvq0asl = NIM_NIL;
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60QcanRaise_0);
                  exc_0_sysvq0asl = X60QexitExc_5;
                  goto X60Qii_72;}}
              ;
              NI64 X60Qii_8 = len_3_I12oavy1_alg6wab0a(lengths_0);
              if  (X60Qii_8 <= own_0) {
                {
                  NI64 X60Qii_9 = len_3_I12oavy1_alg6wab0a(lengths_0);
                  string_0_sysvq0asl X60Qii_10 = dollarQ_6_Iubkifn_braz3ue8c(X60Qii_9);
                  NI64 X60Qii_11 = len_4_sysvq0asl(X60Qii_10);
                  string_0_sysvq0asl X60Qii_12 = newStringOfCap_0_sysvq0asl(((NI64)(X60Qii_11 + IL64(59))));
                  add_2_sysvq0asl((&X60Qii_12), (string_0_sysvq0asl){
                    .bytes_0 = 7953758402988963070ull, .more_0 = (&strlit_0_I4177768645950287729_braz3ue8c)}
                  );
                  add_2_sysvq0asl((&X60Qii_12), X60Qii_10);
                  add_2_sysvq0asl((&X60Qii_12), (string_0_sysvq0asl){
                    .bytes_0 = 126879648522245ull, .more_0 = NIM_NIL}
                  );
                  ErrorCode_0_sysvq0asl X60QcanRaise_1 = fail_0_faignbvsy1(X60Qii_12);
                  if  (X60QcanRaise_1) {
                    result_18.fld_0 = X60QcanRaise_1;
                    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_6 = exc_0_sysvq0asl;
                    exc_0_sysvq0asl = NIM_NIL;
                    nimStrDestroy(X60Qii_12);
                    nimStrDestroy(X60Qii_10);
                    eQdestroy_1_Iez2nr5_alg6wab0a(lengths_0);
                    exc_0_sysvq0asl = X60QexitExc_6;
                    return result_18;}
                  ;
                  nimStrDestroy(X60Qii_12);
                  nimStrDestroy(X60Qii_10);}}
              ;
              NI64* X60Qii_13 = getQ_8_Ii9b88kX60Qbody_0_braz3ue8c((&lengths_0), own_0);
              NI64 X60Qii_14 = (*X60Qii_13);
              own_0 = ((NI64)(own_0 + IL64(1)));
              switch ((*X60Qii_6).kind_0){
                case IL64(0):
                {
                  {
                    if  ((*X60Qii_6).first_0 < IL64(0)) {
                      {
                        string_0_sysvq0asl X60Qii_15 = dollarQ_6_Iubkifn_braz3ue8c((*X60Qii_6).first_0);
                        NI64 X60Qii_16 = len_4_sysvq0asl(X60Qii_15);
                        string_0_sysvq0asl X60Qii_17 = newStringOfCap_0_sysvq0asl(((NI64)(X60Qii_16 + IL64(83))));
                        add_2_sysvq0asl((&X60Qii_17), (string_0_sysvq0asl){
                          .bytes_0 = 9139576126728454ull, .more_0 = NIM_NIL}
                        );
                        add_2_sysvq0asl((&X60Qii_17), X60Qii_15);
                        add_2_sysvq0asl((&X60Qii_17), (string_0_sysvq0asl){
                          .bytes_0 = 7450482243901864702ull, .more_0 = (&strlit_0_I6865939194692388332_braz3ue8c)}
                        );
                        add_2_sysvq0asl((&X60Qii_17), (string_0_sysvq0asl){
                          .bytes_0 = 8314045273498735870ull, .more_0 = (&strlit_0_I12239943125331215610_braz3ue8c)}
                        );
                        ErrorCode_0_sysvq0asl X60QcanRaise_2 = fail_0_faignbvsy1(X60Qii_17);
                        if  (X60QcanRaise_2) {
                          result_18.fld_0 = X60QcanRaise_2;
                          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_7 = exc_0_sysvq0asl;
                          exc_0_sysvq0asl = NIM_NIL;
                          nimStrDestroy(X60Qii_17);
                          nimStrDestroy(X60Qii_15);
                          eQdestroy_1_Iez2nr5_alg6wab0a(lengths_0);
                          exc_0_sysvq0asl = X60QexitExc_7;
                          return result_18;}
                        ;
                        nimStrDestroy(X60Qii_17);
                        nimStrDestroy(X60Qii_15);}}
                    ;
                    NI64 X60Qii_18;
                    if  ((*X60Qii_6).firstFromEnd_0) {
                      {
                        X60Qii_18 = ((NI64)(X60Qii_14 - (*X60Qii_6).first_0));}}
                    else {
                      {
                        X60Qii_18 = (*X60Qii_6).first_0;}}
                    ;
                    NI64 X60Qii_19 = X60Qii_18;
                    if  (X60Qii_19 < IL64(0)) {
                      goto X60Qii_21;}
                    ;
                    X60Qii_20: ;
                    if  ((!(X60Qii_14 <= X60Qii_19))) {
                      goto X60Qii_30;}
                    ;
                    X60Qii_21: ;
                    {
                      string_0_sysvq0asl X60Qii_22;
                      nimStrWasMoved((&X60Qii_22));
                      if  ((*X60Qii_6).firstFromEnd_0) {
                        {
                          X60Qii_22 = (string_0_sysvq0asl){
                            .bytes_0 = 24065ull, .more_0 = NIM_NIL}
                          ;}}
                      else {
                        {
                          X60Qii_22 = (string_0_sysvq0asl){
                            .bytes_0 = 0ull, .more_0 = NIM_NIL}
                          ;}}
                      ;
                      string_0_sysvq0asl X60Qii_23 = X60Qii_22;
                      nimStrWasMoved((&X60Qii_22));
                      string_0_sysvq0asl X60Qii_24 = dollarQ_6_Iubkifn_braz3ue8c((*X60Qii_6).first_0);
                      string_0_sysvq0asl X60Qii_25 = dollarQ_6_Iubkifn_braz3ue8c(X60Qii_14);
                      NI64 X60Qii_26 = len_4_sysvq0asl(X60Qii_23);
                      NI64 X60Qii_27 = len_4_sysvq0asl(X60Qii_24);
                      NI64 X60Qii_28 = len_4_sysvq0asl(X60Qii_25);
                      string_0_sysvq0asl X60Qii_29 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(((NI64)(X60Qii_26 + X60Qii_27)) + X60Qii_28)) + IL64(46))));
                      add_2_sysvq0asl((&X60Qii_29), (string_0_sysvq0asl){
                        .bytes_0 = 9139576126728454ull, .more_0 = NIM_NIL}
                      );
                      add_2_sysvq0asl((&X60Qii_29), X60Qii_23);
                      add_2_sysvq0asl((&X60Qii_29), X60Qii_24);
                      add_2_sysvq0asl((&X60Qii_29), (string_0_sysvq0asl){
                        .bytes_0 = 8391735665840693502ull, .more_0 = (&strlit_0_I8895070043032488675_braz3ue8c)}
                      );
                      add_2_sysvq0asl((&X60Qii_29), X60Qii_25);
                      ErrorCode_0_sysvq0asl X60QcanRaise_3 = fail_0_faignbvsy1(X60Qii_29);
                      if  (X60QcanRaise_3) {
                        result_18.fld_0 = X60QcanRaise_3;
                        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_8 = exc_0_sysvq0asl;
                        exc_0_sysvq0asl = NIM_NIL;
                        nimStrDestroy(X60Qii_29);
                        nimStrDestroy(X60Qii_25);
                        nimStrDestroy(X60Qii_24);
                        nimStrDestroy(X60Qii_23);
                        nimStrDestroy(X60Qii_22);
                        eQdestroy_1_Iez2nr5_alg6wab0a(lengths_0);
                        exc_0_sysvq0asl = X60QexitExc_8;
                        return result_18;}
                      ;
                      nimStrDestroy(X60Qii_29);
                      nimStrDestroy(X60Qii_25);
                      nimStrDestroy(X60Qii_24);
                      nimStrDestroy(X60Qii_23);
                      nimStrDestroy(X60Qii_22);}
                    X60Qii_30: ;
                    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_4 = pick_0_bachjlq201(result_18.fld_1, axis_0, X60Qii_19);
                    if  (X60QcanRaise_4.fld_0) {
                      result_18.fld_0 = X60QcanRaise_4.fld_0;
                      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_9 = exc_0_sysvq0asl;
                      exc_0_sysvq0asl = NIM_NIL;
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60QcanRaise_4);
                      eQdestroy_1_Iez2nr5_alg6wab0a(lengths_0);
                      exc_0_sysvq0asl = X60QexitExc_9;
                      return result_18;}
                    ;
                    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_18 = (&result_18.fld_1);
                    eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c((*X60Qlhs_18));
                    (*X60Qlhs_18) = X60QcanRaise_4.fld_1;
                    eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c((&X60QcanRaise_4.fld_1));
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60QcanRaise_4);}}
                break;
                case IL64(2):
                {
                  {
                    if  ((!((*X60Qii_6).step_0 == IL64(1)))) {
                      {
                        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_5 = slice_0_bachjlq201(result_18.fld_1, axis_0, ((NI64)(IL64(-9223372036854775807) - IL64(1))), ((NI64)(IL64(-9223372036854775807) - IL64(1))), (*X60Qii_6).step_0);
                        if  (X60QcanRaise_5.fld_0) {
                          result_18.fld_0 = X60QcanRaise_5.fld_0;
                          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_10 = exc_0_sysvq0asl;
                          exc_0_sysvq0asl = NIM_NIL;
                          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60QcanRaise_5);
                          eQdestroy_1_Iez2nr5_alg6wab0a(lengths_0);
                          exc_0_sysvq0asl = X60QexitExc_10;
                          return result_18;}
                        ;
                        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_19 = (&result_18.fld_1);
                        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c((*X60Qlhs_19));
                        (*X60Qlhs_19) = X60QcanRaise_5.fld_1;
                        eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c((&X60QcanRaise_5.fld_1));
                        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60QcanRaise_5);}}
                    ;
                    axis_0 = ((NI64)(axis_0 + IL64(1)));}}
                break;
                case IL64(1):
                {
                  {
                    if  ((*X60Qii_6).first_0 < IL64(0)) {
                      goto X60Qii_34;}
                    ;
                    X60Qii_31: ;
                    if  ((*X60Qii_6).last_0 < IL64(-1)) {
                      goto X60Qii_34;}
                    ;
                    X60Qii_32: ;
                    if  ((!(*X60Qii_6).lastFromEnd_0)) {
                      goto X60Qii_35;}
                    ;
                    X60Qii_33: ;
                    if  ((!((*X60Qii_6).last_0 < IL64(0)))) {
                      goto X60Qii_35;}
                    ;
                    X60Qii_34: ;
                    {
                      ErrorCode_0_sysvq0asl X60QcanRaise_6 = fail_0_faignbvsy1((string_0_sysvq0asl){
                        .bytes_0 = 8386097666477548030ull, .more_0 = (&strlit_0_I3507429074702582651_braz3ue8c)}
                      );
                      if  (X60QcanRaise_6) {
                        result_18.fld_0 = X60QcanRaise_6;
                        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_11 = exc_0_sysvq0asl;
                        exc_0_sysvq0asl = NIM_NIL;
                        eQdestroy_1_Iez2nr5_alg6wab0a(lengths_0);
                        exc_0_sysvq0asl = X60QexitExc_11;
                        return result_18;}
                      ;}
                    X60Qii_35: ;
                    NI64 X60Qii_36;
                    if  ((*X60Qii_6).firstFromEnd_0) {
                      {
                        X60Qii_36 = ((NI64)(X60Qii_14 - (*X60Qii_6).first_0));}}
                    else {
                      {
                        X60Qii_36 = (*X60Qii_6).first_0;}}
                    ;
                    NI64 X60Qii_37 = X60Qii_36;
                    NI64 X60Qii_38;
                    if  ((*X60Qii_6).lastFromEnd_0) {
                      {
                        X60Qii_38 = ((NI64)(X60Qii_14 - (*X60Qii_6).last_0));}}
                    else {
                      {
                        X60Qii_38 = (*X60Qii_6).last_0;}}
                    ;
                    NI64 X60Qii_39 = X60Qii_38;
                    if  ((*X60Qii_6).firstOpen_0) {
                      {
                        NI64 X60Qii_40;
                        if  (IL64(0) < (*X60Qii_6).step_0) {
                          {
                            X60Qii_40 = IL64(0);}}
                        else {
                          {
                            X60Qii_40 = ((NI64)(X60Qii_14 - IL64(1)));}}
                        ;
                        X60Qii_37 = X60Qii_40;}}
                    ;
                    if  ((*X60Qii_6).lastOpen_0) {
                      {
                        NI64 X60Qii_41;
                        if  (IL64(0) < (*X60Qii_6).step_0) {
                          {
                            X60Qii_41 = ((NI64)(X60Qii_14 - IL64(1)));}}
                        else {
                          {
                            X60Qii_41 = IL64(0);}}
                        ;
                        X60Qii_39 = X60Qii_41;}}
                    ;
                    string_0_sysvq0asl X60Qii_42;
                    nimStrWasMoved((&X60Qii_42));
                    if  ((*X60Qii_6).firstOpen_0) {
                      {
                        X60Qii_42 = (string_0_sysvq0asl){
                          .bytes_0 = 24321ull, .more_0 = NIM_NIL}
                        ;}}
                    else {
                      {
                        if  ((*X60Qii_6).firstFromEnd_0) {
                          {
                            string_0_sysvq0asl X60Qii_43 = dollarQ_6_Iubkifn_braz3ue8c((*X60Qii_6).first_0);
                            string_0_sysvq0asl X60Qii_44 = ampQ_3_sysvq0asl((string_0_sysvq0asl){
                              .bytes_0 = 24065ull, .more_0 = NIM_NIL}
                            , X60Qii_43);
                            X60Qii_42 = X60Qii_44;
                            nimStrDestroy(X60Qii_43);}}
                        else {
                          {
                            string_0_sysvq0asl X60Qii_45 = dollarQ_6_Iubkifn_braz3ue8c((*X60Qii_6).first_0);
                            X60Qii_42 = X60Qii_45;}}
                        ;}}
                    ;
                    string_0_sysvq0asl X60Qii_46 = ampQ_3_sysvq0asl(X60Qii_42, (string_0_sysvq0asl){
                      .bytes_0 = 138213728260ull, .more_0 = NIM_NIL}
                    );
                    string_0_sysvq0asl X60Qii_47;
                    nimStrWasMoved((&X60Qii_47));
                    if  ((*X60Qii_6).lastOpen_0) {
                      {
                        X60Qii_47 = (string_0_sysvq0asl){
                          .bytes_0 = 24321ull, .more_0 = NIM_NIL}
                        ;}}
                    else {
                      {
                        if  ((*X60Qii_6).lastFromEnd_0) {
                          {
                            string_0_sysvq0asl X60Qii_48 = dollarQ_6_Iubkifn_braz3ue8c((*X60Qii_6).last_0);
                            string_0_sysvq0asl X60Qii_49 = ampQ_3_sysvq0asl((string_0_sysvq0asl){
                              .bytes_0 = 24065ull, .more_0 = NIM_NIL}
                            , X60Qii_48);
                            X60Qii_47 = X60Qii_49;
                            nimStrDestroy(X60Qii_48);}}
                        else {
                          {
                            string_0_sysvq0asl X60Qii_50 = dollarQ_6_Iubkifn_braz3ue8c((*X60Qii_6).last_0);
                            X60Qii_47 = X60Qii_50;}}
                        ;}}
                    ;
                    string_0_sysvq0asl X60Qii_51 = ampQ_3_sysvq0asl(X60Qii_46, X60Qii_47);
                    if  (IL64(0) < (*X60Qii_6).step_0) {
                      {
                        if  (X60Qii_37 < IL64(0)) {
                          goto X60Qii_55;}
                        ;
                        X60Qii_52: ;
                        if  (X60Qii_14 < X60Qii_37) {
                          goto X60Qii_55;}
                        ;
                        X60Qii_53: ;
                        if  (X60Qii_39 < IL64(-1)) {
                          goto X60Qii_55;}
                        ;
                        X60Qii_54: ;
                        if  ((!(X60Qii_14 <= X60Qii_39))) {
                          goto X60Qii_60;}
                        ;
                        X60Qii_55: ;
                        {
                          string_0_sysvq0asl X60Qii_56 = dollarQ_6_Iubkifn_braz3ue8c(X60Qii_14);
                          NI64 X60Qii_57 = len_4_sysvq0asl(X60Qii_51);
                          NI64 X60Qii_58 = len_4_sysvq0asl(X60Qii_56);
                          string_0_sysvq0asl X60Qii_59 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qii_57 + X60Qii_58)) + IL64(50))));
                          add_2_sysvq0asl((&X60Qii_59), (string_0_sysvq0asl){
                            .bytes_0 = 7953763900378871038ull, .more_0 = (&strlit_0_I6185024702672101595_braz3ue8c)}
                          );
                          add_2_sysvq0asl((&X60Qii_59), X60Qii_51);
                          add_2_sysvq0asl((&X60Qii_59), (string_0_sysvq0asl){
                            .bytes_0 = 8391735665840693502ull, .more_0 = (&strlit_0_I8895070043032488675_braz3ue8c)}
                          );
                          add_2_sysvq0asl((&X60Qii_59), X60Qii_56);
                          ErrorCode_0_sysvq0asl X60QcanRaise_7 = fail_0_faignbvsy1(X60Qii_59);
                          if  (X60QcanRaise_7) {
                            result_18.fld_0 = X60QcanRaise_7;
                            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_12 = exc_0_sysvq0asl;
                            exc_0_sysvq0asl = NIM_NIL;
                            nimStrDestroy(X60Qii_59);
                            nimStrDestroy(X60Qii_56);
                            nimStrDestroy(X60Qii_51);
                            nimStrDestroy(X60Qii_47);
                            nimStrDestroy(X60Qii_46);
                            nimStrDestroy(X60Qii_42);
                            eQdestroy_1_Iez2nr5_alg6wab0a(lengths_0);
                            exc_0_sysvq0asl = X60QexitExc_12;
                            return result_18;}
                          ;
                          nimStrDestroy(X60Qii_59);
                          nimStrDestroy(X60Qii_56);}
                        X60Qii_60: ;
                        if  (X60Qii_39 < X60Qii_37) {
                          {
                            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_8 = slice_0_bachjlq201(result_18.fld_1, axis_0, IL64(0), IL64(0), IL64(1));
                            if  (X60QcanRaise_8.fld_0) {
                              result_18.fld_0 = X60QcanRaise_8.fld_0;
                              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_13 = exc_0_sysvq0asl;
                              exc_0_sysvq0asl = NIM_NIL;
                              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60QcanRaise_8);
                              nimStrDestroy(X60Qii_51);
                              nimStrDestroy(X60Qii_47);
                              nimStrDestroy(X60Qii_46);
                              nimStrDestroy(X60Qii_42);
                              eQdestroy_1_Iez2nr5_alg6wab0a(lengths_0);
                              exc_0_sysvq0asl = X60QexitExc_13;
                              return result_18;}
                            ;
                            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_20 = (&result_18.fld_1);
                            eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c((*X60Qlhs_20));
                            (*X60Qlhs_20) = X60QcanRaise_8.fld_1;
                            eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c((&X60QcanRaise_8.fld_1));
                            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60QcanRaise_8);}}
                        else {
                          {
                            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_9 = slice_0_bachjlq201(result_18.fld_1, axis_0, X60Qii_37, ((NI64)(X60Qii_39 + IL64(1))), (*X60Qii_6).step_0);
                            if  (X60QcanRaise_9.fld_0) {
                              result_18.fld_0 = X60QcanRaise_9.fld_0;
                              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_14 = exc_0_sysvq0asl;
                              exc_0_sysvq0asl = NIM_NIL;
                              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60QcanRaise_9);
                              nimStrDestroy(X60Qii_51);
                              nimStrDestroy(X60Qii_47);
                              nimStrDestroy(X60Qii_46);
                              nimStrDestroy(X60Qii_42);
                              eQdestroy_1_Iez2nr5_alg6wab0a(lengths_0);
                              exc_0_sysvq0asl = X60QexitExc_14;
                              return result_18;}
                            ;
                            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_21 = (&result_18.fld_1);
                            eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c((*X60Qlhs_21));
                            (*X60Qlhs_21) = X60QcanRaise_9.fld_1;
                            eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c((&X60QcanRaise_9.fld_1));
                            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60QcanRaise_9);}}
                        ;}}
                    else {
                      {
                        if  (X60Qii_39 < IL64(0)) {
                          goto X60Qii_64;}
                        ;
                        X60Qii_61: ;
                        if  (X60Qii_14 < X60Qii_39) {
                          goto X60Qii_64;}
                        ;
                        X60Qii_62: ;
                        if  (X60Qii_37 < IL64(-1)) {
                          goto X60Qii_64;}
                        ;
                        X60Qii_63: ;
                        if  ((!(X60Qii_14 <= X60Qii_37))) {
                          goto X60Qii_71;}
                        ;
                        X60Qii_64: ;
                        {
                          string_0_sysvq0asl X60Qii_65 = dollarQ_6_Iubkifn_braz3ue8c((*X60Qii_6).step_0);
                          string_0_sysvq0asl X60Qii_66 = dollarQ_6_Iubkifn_braz3ue8c(X60Qii_14);
                          NI64 X60Qii_67 = len_4_sysvq0asl(X60Qii_51);
                          NI64 X60Qii_68 = len_4_sysvq0asl(X60Qii_65);
                          NI64 X60Qii_69 = len_4_sysvq0asl(X60Qii_66);
                          string_0_sysvq0asl X60Qii_70 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(((NI64)(X60Qii_67 + X60Qii_68)) + X60Qii_69)) + IL64(53))));
                          add_2_sysvq0asl((&X60Qii_70), (string_0_sysvq0asl){
                            .bytes_0 = 7953763900378871038ull, .more_0 = (&strlit_0_I6185024702672101595_braz3ue8c)}
                          );
                          add_2_sysvq0asl((&X60Qii_70), X60Qii_51);
                          add_2_sysvq0asl((&X60Qii_70), (string_0_sysvq0asl){
                            .bytes_0 = 545005571ull, .more_0 = NIM_NIL}
                          );
                          add_2_sysvq0asl((&X60Qii_70), X60Qii_65);
                          add_2_sysvq0asl((&X60Qii_70), (string_0_sysvq0asl){
                            .bytes_0 = 8391735665840693502ull, .more_0 = (&strlit_0_I8895070043032488675_braz3ue8c)}
                          );
                          add_2_sysvq0asl((&X60Qii_70), X60Qii_66);
                          ErrorCode_0_sysvq0asl X60QcanRaise_10 = fail_0_faignbvsy1(X60Qii_70);
                          if  (X60QcanRaise_10) {
                            result_18.fld_0 = X60QcanRaise_10;
                            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_15 = exc_0_sysvq0asl;
                            exc_0_sysvq0asl = NIM_NIL;
                            nimStrDestroy(X60Qii_70);
                            nimStrDestroy(X60Qii_66);
                            nimStrDestroy(X60Qii_65);
                            nimStrDestroy(X60Qii_51);
                            nimStrDestroy(X60Qii_47);
                            nimStrDestroy(X60Qii_46);
                            nimStrDestroy(X60Qii_42);
                            eQdestroy_1_Iez2nr5_alg6wab0a(lengths_0);
                            exc_0_sysvq0asl = X60QexitExc_15;
                            return result_18;}
                          ;
                          nimStrDestroy(X60Qii_70);
                          nimStrDestroy(X60Qii_66);
                          nimStrDestroy(X60Qii_65);}
                        X60Qii_71: ;
                        if  (X60Qii_37 < X60Qii_39) {
                          {
                            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_11 = slice_0_bachjlq201(result_18.fld_1, axis_0, IL64(0), IL64(0), IL64(1));
                            if  (X60QcanRaise_11.fld_0) {
                              result_18.fld_0 = X60QcanRaise_11.fld_0;
                              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_16 = exc_0_sysvq0asl;
                              exc_0_sysvq0asl = NIM_NIL;
                              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60QcanRaise_11);
                              nimStrDestroy(X60Qii_51);
                              nimStrDestroy(X60Qii_47);
                              nimStrDestroy(X60Qii_46);
                              nimStrDestroy(X60Qii_42);
                              eQdestroy_1_Iez2nr5_alg6wab0a(lengths_0);
                              exc_0_sysvq0asl = X60QexitExc_16;
                              return result_18;}
                            ;
                            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_22 = (&result_18.fld_1);
                            eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c((*X60Qlhs_22));
                            (*X60Qlhs_22) = X60QcanRaise_11.fld_1;
                            eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c((&X60QcanRaise_11.fld_1));
                            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60QcanRaise_11);}}
                        else {
                          {
                            if  (X60Qii_39 == IL64(0)) {
                              {
                                X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_12 = slice_0_bachjlq201(result_18.fld_1, axis_0, X60Qii_37, ((NI64)(IL64(-9223372036854775807) - IL64(1))), (*X60Qii_6).step_0);
                                if  (X60QcanRaise_12.fld_0) {
                                  result_18.fld_0 = X60QcanRaise_12.fld_0;
                                  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_17 = exc_0_sysvq0asl;
                                  exc_0_sysvq0asl = NIM_NIL;
                                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60QcanRaise_12);
                                  nimStrDestroy(X60Qii_51);
                                  nimStrDestroy(X60Qii_47);
                                  nimStrDestroy(X60Qii_46);
                                  nimStrDestroy(X60Qii_42);
                                  eQdestroy_1_Iez2nr5_alg6wab0a(lengths_0);
                                  exc_0_sysvq0asl = X60QexitExc_17;
                                  return result_18;}
                                ;
                                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_23 = (&result_18.fld_1);
                                eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c((*X60Qlhs_23));
                                (*X60Qlhs_23) = X60QcanRaise_12.fld_1;
                                eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c((&X60QcanRaise_12.fld_1));
                                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60QcanRaise_12);}}
                            else {
                              {
                                X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_13 = slice_0_bachjlq201(result_18.fld_1, axis_0, X60Qii_37, ((NI64)(X60Qii_39 - IL64(1))), (*X60Qii_6).step_0);
                                if  (X60QcanRaise_13.fld_0) {
                                  result_18.fld_0 = X60QcanRaise_13.fld_0;
                                  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_18 = exc_0_sysvq0asl;
                                  exc_0_sysvq0asl = NIM_NIL;
                                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60QcanRaise_13);
                                  nimStrDestroy(X60Qii_51);
                                  nimStrDestroy(X60Qii_47);
                                  nimStrDestroy(X60Qii_46);
                                  nimStrDestroy(X60Qii_42);
                                  eQdestroy_1_Iez2nr5_alg6wab0a(lengths_0);
                                  exc_0_sysvq0asl = X60QexitExc_18;
                                  return result_18;}
                                ;
                                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_24 = (&result_18.fld_1);
                                eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c((*X60Qlhs_24));
                                (*X60Qlhs_24) = X60QcanRaise_13.fld_1;
                                eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c((&X60QcanRaise_13.fld_1));
                                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60QcanRaise_13);}}
                            ;}}
                        ;}}
                    ;
                    axis_0 = ((NI64)(axis_0 + IL64(1)));
                    nimStrDestroy(X60Qii_51);
                    nimStrDestroy(X60Qii_47);
                    nimStrDestroy(X60Qii_46);
                    nimStrDestroy(X60Qii_42);}}
                break;
                case IL64(3):
                case IL64(4):
                case IL64(5):
                {
                  {
                    }}
                break;}}
            X60Qii_72: ;}
          X60Qii_4 = ((NI64)(X60Qii_4 + IL64(1)));}
        X60Qii_5 = len_6_Iq00o2l_ans73xenm(indices_0);
        if (!(X60Qii_4 < X60Qii_5)) break;}}
    ;
    X60Qii_7: ;}
  XC2QXB4Qlx_1: ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_19 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroy_1_Iez2nr5_alg6wab0a(lengths_0);
  exc_0_sysvq0asl = X60QexitExc_19;
  return result_18;}
NB8 isMask_0_braz3ue8c(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_1){
  NB8 result_20;
  DType_0_dtyez3dct1 X60Qx_53 = dtype_0_bachjlq201(a_1);
  result_20 = (X60Qx_53 == IL64(0));
  return result_20;}
NB8 picksItems_0_braz3ue8c(openArray_0_Iud7g38_ans73xenm indices_1){
  NB8 result_21;
  result_21 = NIM_FALSE;
  {
    NI64 X60Qii_73 = IL64(0);
    NI64 X60Qii_74;
    {
      {
        X60Qii_74 = indices_1.len_0;
        returnLabelX60Qh_315: ;}}
    if  (X60Qii_73 < X60Qii_74) {
      while  (NIM_TRUE) {
        {
          Index_0_braz3ue8c* X60Qii_75;
          {
            {
              X60Qii_75 = (&indices_1.a_0[X60Qii_73]);
              returnLabelX60Qh_319: ;}}
          {
            if  ((*X60Qii_75).kind_0 == IL64(5)) {
              {
                result_21 = NIM_TRUE;}}
            ;}
          X60Qii_73 = ((NI64)(X60Qii_73 + IL64(1)));}
        {
          {
            X60Qii_74 = indices_1.len_0;
            returnLabelX60Qh_322: ;}}
        if (!(X60Qii_73 < X60Qii_74)) break;}}
    ;
    X60Qii_76: ;}
  XC2QXB4Qlx_1: ;
  return result_21;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49bk2mnh_braz3ue8c spelledOut_0_braz3ue8c(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_2, openArray_0_Iud7g38_ans73xenm indices_2){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49bk2mnh_braz3ue8c result_22;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49bk2mnh_0_braz3ue8c((&result_22));
  result_22.fld_0 = IL64(0);
  seq_0_Ibk2mnh_ask5c81m5* X60Qlhs_25 = (&result_22.fld_1);
  eQdestroy_1_I6ixxdt1_ask5c81m5((*X60Qlhs_25));
  seq_0_Ibk2mnh_ask5c81m5 X60Qxc_4 = newSeqUninit_0_Ibdmzd91X60Qbody_0_braz3ue8c(IL64(0));
  (*X60Qlhs_25) = X60Qxc_4;
  NI64 used_0 = IL64(0);
  NI64 dots_0 = IL64(0);
  {
    NI64 X60Qii_77 = IL64(0);
    NI64 X60Qii_78 = len_6_Iq00o2l_ans73xenm(indices_2);
    if  (X60Qii_77 < X60Qii_78) {
      while  (NIM_TRUE) {
        {
          Index_0_braz3ue8c* X60Qii_79 = getQ_11_Ipbuhzo1X60Qbody_0_braz3ue8c(indices_2, X60Qii_77);
          {
            switch ((*X60Qii_79).kind_0){
              case IL64(4):
              {
                {
                  dots_0 = ((NI64)(dots_0 + IL64(1)));}}
              break;
              case IL64(3):
              {
                {
                  }}
              break;
              case IL64(5):
              {
                {
                  NI64 X60Qii_81;
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qii_82 = getQ_8_I9q6vih1_ask5c81m5((&(*X60Qii_79).by_0), IL64(0));
                  NB8 X60Qii_83 = isMask_0_braz3ue8c((*X60Qii_82));
                  if  (X60Qii_83) {
                    {
                      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qii_84 = getQ_8_I9q6vih1_ask5c81m5((&(*X60Qii_79).by_0), IL64(0));
                      NI64 X60Qii_85 = ndim_0_funtz6gny((*X60Qii_84));
                      X60Qii_81 = X60Qii_85;}}
                  else {
                    {
                      X60Qii_81 = IL64(1);}}
                  ;
                  used_0 = ((NI64)(used_0 + X60Qii_81));}}
              break;
              case IL64(0):
              case IL64(1):
              case IL64(2):
              {
                {
                  used_0 = ((NI64)(used_0 + IL64(1)));}}
              break;}}
          X60Qii_77 = ((NI64)(X60Qii_77 + IL64(1)));}
        X60Qii_78 = len_6_Iq00o2l_ans73xenm(indices_2);
        if (!(X60Qii_77 < X60Qii_78)) break;}}
    ;
    X60Qii_80: ;}
  XC2QXB4Qlx_1: ;
  if  (IL64(1) < dots_0) {
    {
      ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1((string_0_sysvq0asl){
        .bytes_0 = 7812730643564426494ull, .more_0 = (&strlit_0_I12078017025710048371_braz3ue8c)}
      );
      if  (X60QcanRaise_0) {
        result_22.fld_0 = X60QcanRaise_0;
        return result_22;}
      ;}}
  ;
  NI64 X60Qx_59 = ndim_0_funtz6gny(a_2);
  if  (X60Qx_59 < used_0) {
    {
      NI64 X60Qx_60 = ndim_0_funtz6gny(a_2);
      string_0_sysvq0asl X60Qdc_16 = dollarQ_6_Iubkifn_braz3ue8c(X60Qx_60);
      NI64 X60Qx_61 = len_4_sysvq0asl(X60Qdc_16);
      string_0_sysvq0asl X60Qdc_17 = newStringOfCap_0_sysvq0asl(((NI64)(X60Qx_61 + IL64(59))));
      add_2_sysvq0asl((&X60Qdc_17), (string_0_sysvq0asl){
        .bytes_0 = 7953758402988963070ull, .more_0 = (&strlit_0_I4177768645950287729_braz3ue8c)}
      );
      add_2_sysvq0asl((&X60Qdc_17), X60Qdc_16);
      add_2_sysvq0asl((&X60Qdc_17), (string_0_sysvq0asl){
        .bytes_0 = 126879648522245ull, .more_0 = NIM_NIL}
      );
      ErrorCode_0_sysvq0asl X60QcanRaise_1 = fail_0_faignbvsy1(X60Qdc_17);
      if  (X60QcanRaise_1) {
        result_22.fld_0 = X60QcanRaise_1;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_20 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        nimStrDestroy(X60Qdc_17);
        nimStrDestroy(X60Qdc_16);
        exc_0_sysvq0asl = X60QexitExc_20;
        return result_22;}
      ;
      nimStrDestroy(X60Qdc_17);
      nimStrDestroy(X60Qdc_16);}}
  ;
  {
    NI64 X60Qii_86 = IL64(0);
    NI64 X60Qii_87 = len_6_Iq00o2l_ans73xenm(indices_2);
    if  (X60Qii_86 < X60Qii_87) {
      while  (NIM_TRUE) {
        {
          Index_0_braz3ue8c* X60Qii_88 = getQ_11_Ipbuhzo1X60Qbody_0_braz3ue8c(indices_2, X60Qii_86);
          {
            if  ((*X60Qii_88).kind_0 == IL64(4)) {
              {
                NI64 X60Qii_90 = ndim_0_funtz6gny(a_2);
                NI64 X60Qii_91 = ((NI64)(X60Qii_90 - used_0));
                if  (IL64(0) < X60Qii_91) {
                  while  (NIM_TRUE) {
                    {
                      Index_0_braz3ue8c X60Qii_92 = specialIndex_0_braz3ue8c(IL64(2));
                      Index_0_braz3ue8c X60Qtmp_26 = X60Qii_92;
                      add_0_Iziluo9_braz3ue8c((&result_22.fld_1), X60Qtmp_26);
                      X60Qii_91 = ((NI64)(X60Qii_91 - IL64(1)));}
                    if (!(IL64(0) < X60Qii_91)) break;}}
                ;
                X60Qii_93: ;}}
            else {
              {
                Index_0_braz3ue8c X60Qxc_5 = eQdupQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&(*X60Qii_88)));
                add_0_Iziluo9_braz3ue8c((&result_22.fld_1), X60Qxc_5);}}
            ;}
          X60Qii_86 = ((NI64)(X60Qii_86 + IL64(1)));}
        X60Qii_87 = len_6_Iq00o2l_ans73xenm(indices_2);
        if (!(X60Qii_86 < X60Qii_87)) break;}}
    ;
    X60Qii_89: ;}
  XC2QXB4Qlx_3: ;
  return result_22;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX57ayX2e0X2ebraz3ue8c_braz3ue8c wayOf_0_braz3ue8c(openArray_0_Iud7g38_ans73xenm indices_3){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX57ayX2e0X2ebraz3ue8c_braz3ue8c result_23;
  result_23.fld_0 = IL64(0);
  result_23.fld_1 = IL64(0);
  NI64 arrays_0 = IL64(0);
  {
    NI64 X60Qii_94 = IL64(0);
    NI64 X60Qii_95 = len_6_Iq00o2l_ans73xenm(indices_3);
    if  (X60Qii_94 < X60Qii_95) {
      while  (NIM_TRUE) {
        {
          Index_0_braz3ue8c* X60Qii_96 = getQ_11_Ipbuhzo1X60Qbody_0_braz3ue8c(indices_3, X60Qii_94);
          {
            if  ((*X60Qii_96).kind_0 == IL64(5)) {
              {
                arrays_0 = ((NI64)(arrays_0 + IL64(1)));
                result_23.fld_1 = (*X60Qii_96).way_0;}}
            ;}
          X60Qii_94 = ((NI64)(X60Qii_94 + IL64(1)));}
        X60Qii_95 = len_6_Iq00o2l_ans73xenm(indices_3);
        if (!(X60Qii_94 < X60Qii_95)) break;}}
    ;
    X60Qii_97: ;}
  XC2QXB4Qlx_1: ;
  if  (arrays_0 < IL64(2)) {
    {
      result_23.fld_1 = IL64(0);}}
  else {
    {
      if  (result_23.fld_1 == IL64(0)) {
        {
          string_0_sysvq0asl X60Qdc_18 = newStringOfCap_0_sysvq0asl(IL64(266));
          add_2_sysvq0asl((&X60Qdc_18), (string_0_sysvq0asl){
            .bytes_0 = 8246760659605746942ull, .more_0 = (&strlit_0_I10279902246601307160_braz3ue8c)}
          );
          add_2_sysvq0asl((&X60Qdc_18), (string_0_sysvq0asl){
            .bytes_0 = 3556563287547193598ull, .more_0 = (&strlit_0_I4497650860374534068_braz3ue8c)}
          );
          add_2_sysvq0asl((&X60Qdc_18), (string_0_sysvq0asl){
            .bytes_0 = 5053089829297353982ull, .more_0 = (&strlit_0_I18166633361038740098_braz3ue8c)}
          );
          ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qdc_18);
          if  (X60QcanRaise_0) {
            result_23.fld_0 = X60QcanRaise_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_21 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            nimStrDestroy(X60Qdc_18);
            exc_0_sysvq0asl = X60QexitExc_21;
            return result_23;}
          ;
          nimStrDestroy(X60Qdc_18);}}
      ;}}
  ;
  return result_23;}
ErrorCode_0_sysvq0asl refuseApart_0_braz3ue8c(openArray_0_Iud7g38_ans73xenm indices_4){
  NI64 last_5 = IL64(-1);
  NI64 k_18 = IL64(0);
  {
    NI64 X60Qii_98 = IL64(0);
    NI64 X60Qii_99 = len_6_Iq00o2l_ans73xenm(indices_4);
    if  (X60Qii_98 < X60Qii_99) {
      while  (NIM_TRUE) {
        {
          Index_0_braz3ue8c* X60Qii_100 = getQ_11_Ipbuhzo1X60Qbody_0_braz3ue8c(indices_4, X60Qii_98);
          {
            if  ((*X60Qii_100).kind_0 == IL64(5)) {
              goto X60Qii_103;}
            ;
            X60Qii_102: ;
            if  ((!((*X60Qii_100).kind_0 == IL64(0)))) {
              goto X60Qii_108;}
            ;
            X60Qii_103: ;
            {
              if  ((!(IL64(0) <= last_5))) {
                goto X60Qii_107;}
              ;
              X60Qii_104: ;
              if  (last_5 == ((NI64)(k_18 - IL64(1)))) {
                goto X60Qii_107;}
              ;
              X60Qii_105: ;
              {
                string_0_sysvq0asl X60Qii_106 = ampQ_3_sysvq0asl((string_0_sysvq0asl){
                  .bytes_0 = 8316310545467597310ull, .more_0 = (&strlit_0_I13002383845512608497_braz3ue8c)}
                , (string_0_sysvq0asl){
                  .bytes_0 = 7526763062173922558ull, .more_0 = (&strlit_0_I13868238118289878344_braz3ue8c)}
                );
                ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qii_106);
                if  (X60QcanRaise_0) {
                  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_22 = exc_0_sysvq0asl;
                  exc_0_sysvq0asl = NIM_NIL;
                  nimStrDestroy(X60Qii_106);
                  exc_0_sysvq0asl = X60QexitExc_22;
                  return X60QcanRaise_0;}
                ;
                nimStrDestroy(X60Qii_106);}
              X60Qii_107: ;
              last_5 = k_18;}
            X60Qii_108: ;
            k_18 = ((NI64)(k_18 + IL64(1)));}
          X60Qii_98 = ((NI64)(X60Qii_98 + IL64(1)));}
        X60Qii_99 = len_6_Iq00o2l_ans73xenm(indices_4);
        if (!(X60Qii_98 < X60Qii_99)) break;}}
    ;
    X60Qii_101: ;}
  XC2QXB4Qlx_1: ;
  return IL64(0);}
ErrorCode_0_sysvq0asl crossing_0_braz3ue8c(Picked_0_braz3ue8c* p_0, openArray_0_Ilo3aqy1_ans73xenm by_0, openArray_0_Ij9i6zj_alg6wab0a at_0){
  seq_0_I2o7qlg1_ans73xenm lists_0 = newSeqUninit_0_I0qr8ziX60Qbody_0_braz3ue8c(IL64(0));
  seq_0_Iotb7mc_alg6wab0a s_10 = shape_0_bachjlq201((*p_0).part_0);
  NI64 X60Qx_65 = len_6_I1j98r6_ans73xenm(at_0);
  NI64* X60Qx_66 = getQ_11_I07krrj1_bachjlq201(at_0, ((NI64)(X60Qx_65 - IL64(1))));
  NI64 final_0 = (*X60Qx_66);
  NI64 axis_1 = (*p_0).at_0;
  NI64 next_0 = IL64(0);
  if  (axis_1 <= final_0) {
    while  (NIM_TRUE) {
      {
        NI64* X60Qx_67 = getQ_11_I07krrj1_bachjlq201(at_0, next_0);
        if  ((*X60Qx_67) == axis_1) {
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_68 = getQ_11_Ibvctcs_bachjlq201(by_0, next_0);
            NB8 X60Qx_69 = isMask_0_braz3ue8c((*X60Qx_68));
            if  (X60Qx_69) {
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_70 = getQ_11_Ibvctcs_bachjlq201(by_0, next_0);
                NI64 X60Qx_71 = ndim_0_funtz6gny((*X60Qx_70));
                if  ((!(X60Qx_71 == IL64(1)))) {
                  {
                    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_72 = getQ_11_Ibvctcs_bachjlq201(by_0, next_0);
                    NI64 X60Qx_73 = ndim_0_funtz6gny((*X60Qx_72));
                    string_0_sysvq0asl X60Qdc_19 = dollarQ_6_Iubkifn_braz3ue8c(X60Qx_73);
                    NI64 X60Qx_74 = len_4_sysvq0asl(X60Qdc_19);
                    string_0_sysvq0asl X60Qdc_20 = newStringOfCap_0_sysvq0asl(((NI64)(X60Qx_74 + IL64(55))));
                    add_2_sysvq0asl((&X60Qdc_20), (string_0_sysvq0asl){
                      .bytes_0 = 2336087694001594878ull, .more_0 = (&strlit_0_I15223262050613787815_braz3ue8c)}
                    );
                    add_2_sysvq0asl((&X60Qdc_20), X60Qdc_19);
                    add_2_sysvq0asl((&X60Qdc_20), (string_0_sysvq0asl){
                      .bytes_0 = 7575181452885696766ull, .more_0 = (&strlit_0_I3432707995447991491_braz3ue8c)}
                    );
                    ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qdc_20);
                    if  (X60QcanRaise_0) {
                      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_23 = exc_0_sysvq0asl;
                      exc_0_sysvq0asl = NIM_NIL;
                      nimStrDestroy(X60Qdc_20);
                      nimStrDestroy(X60Qdc_19);
                      eQdestroy_1_Iez2nr5_alg6wab0a(s_10);
                      eQdestroy_1_Iqer3mv1_ans73xenm(lists_0);
                      exc_0_sysvq0asl = X60QexitExc_23;
                      return X60QcanRaise_0;}
                    ;
                    nimStrDestroy(X60Qdc_20);
                    nimStrDestroy(X60Qdc_19);}}
                ;
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_75 = getQ_11_Ibvctcs_bachjlq201(by_0, next_0);
                NI64 X60Qx_76 = size_0_funtz6gny((*X60Qx_75));
                NI64* X60Qx_77 = getQ_8_Ii9b88k_ans73xenm((&s_10), axis_1);
                if  ((!(X60Qx_76 == (*X60Qx_77)))) {
                  {
                    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_78 = getQ_11_Ibvctcs_bachjlq201(by_0, next_0);
                    NI64 X60Qx_79 = size_0_funtz6gny((*X60Qx_78));
                    string_0_sysvq0asl X60Qdc_21 = dollarQ_6_Iubkifn_braz3ue8c(X60Qx_79);
                    NI64* X60Qx_80 = getQ_8_Ii9b88k_ans73xenm((&s_10), axis_1);
                    string_0_sysvq0asl X60Qdc_22 = dollarQ_6_Iubkifn_braz3ue8c((*X60Qx_80));
                    NI64 X60Qx_81 = len_4_sysvq0asl(X60Qdc_21);
                    NI64 X60Qx_82 = len_4_sysvq0asl(X60Qdc_22);
                    string_0_sysvq0asl X60Qdc_23 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qx_81 + X60Qx_82)) + IL64(39))));
                    add_2_sysvq0asl((&X60Qdc_23), (string_0_sysvq0asl){
                      .bytes_0 = 2336087694001594878ull, .more_0 = (&strlit_0_I14393957179250563525_braz3ue8c)}
                    );
                    add_2_sysvq0asl((&X60Qdc_23), X60Qdc_21);
                    add_2_sysvq0asl((&X60Qdc_23), (string_0_sysvq0asl){
                      .bytes_0 = 2336912048571490558ull, .more_0 = (&strlit_0_I5333024260538514483_braz3ue8c)}
                    );
                    add_2_sysvq0asl((&X60Qdc_23), X60Qdc_22);
                    ErrorCode_0_sysvq0asl X60QcanRaise_1 = fail_0_faignbvsy1(X60Qdc_23);
                    if  (X60QcanRaise_1) {
                      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_24 = exc_0_sysvq0asl;
                      exc_0_sysvq0asl = NIM_NIL;
                      nimStrDestroy(X60Qdc_23);
                      nimStrDestroy(X60Qdc_22);
                      nimStrDestroy(X60Qdc_21);
                      eQdestroy_1_Iez2nr5_alg6wab0a(s_10);
                      eQdestroy_1_Iqer3mv1_ans73xenm(lists_0);
                      exc_0_sysvq0asl = X60QexitExc_24;
                      return X60QcanRaise_1;}
                    ;
                    nimStrDestroy(X60Qdc_23);
                    nimStrDestroy(X60Qdc_22);
                    nimStrDestroy(X60Qdc_21);}}
                ;
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_83 = getQ_11_Ibvctcs_bachjlq201(by_0, next_0);
                X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX492o7qlg1_ask8eew22 X60Qx_84 = nonzero_0_funtz6gny((*X60Qx_83));
                if  (X60Qx_84.fld_0) {
                  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_25 = exc_0_sysvq0asl;
                  exc_0_sysvq0asl = NIM_NIL;
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX492o7qlg1_0_braz3ue8c(X60Qx_84);
                  eQdestroy_1_Iez2nr5_alg6wab0a(s_10);
                  eQdestroy_1_Iqer3mv1_ans73xenm(lists_0);
                  exc_0_sysvq0asl = X60QexitExc_25;
                  return X60Qx_84.fld_0;}
                ;
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_85 = getQ_8_I9q6vih1_ask5c81m5((&X60Qx_84.fld_1), IL64(0));
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_6 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c((*X60Qx_85));
                add_0_I4rzua9_ask8eew22((&lists_0), X60Qxc_6);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX492o7qlg1_0_braz3ue8c(X60Qx_84);}}
            else {
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_86 = getQ_11_Ibvctcs_bachjlq201(by_0, next_0);
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_7 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c((*X60Qx_86));
                add_0_I4rzua9_ask8eew22((&lists_0), X60Qxc_7);}}
            ;
            next_0 = ((NI64)(next_0 + IL64(1)));}}
        else {
          {
            NI64* X60Qx_87 = getQ_8_Ii9b88k_ans73xenm((&s_10), axis_1);
            Backend_0_dis5o5k5u1 X60Qx_88 = backend_1_bachjlq201((*p_0).part_0);
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_89 = arange_3_funtz6gny((*X60Qx_87), X60Qx_88);
            if  (X60Qx_89.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_26 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60Qx_89);
              eQdestroy_1_Iez2nr5_alg6wab0a(s_10);
              eQdestroy_1_Iqer3mv1_ans73xenm(lists_0);
              exc_0_sysvq0asl = X60QexitExc_26;
              return X60Qx_89.fld_0;}
            ;
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_27 = X60Qx_89.fld_1;
            eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c((&X60Qx_89.fld_1));
            add_0_I4rzua9_ask8eew22((&lists_0), X60Qtmp_27);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60Qx_89);}}
        ;
        axis_1 = ((NI64)(axis_1 + IL64(1)));}
      if (!(axis_1 <= final_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  NI64 X60Qx_90 = len_3_Imm3s7b_ans73xenm(lists_0);
  (*p_0).axes_0 = X60Qx_90;
  seq_0_I2o7qlg1_ans73xenm X60Qx_91 = newSeqUninit_0_I0qr8ziX60Qbody_0_braz3ue8c(IL64(0));
  seq_0_I2o7qlg1_ans73xenm* X60Qlhs_28 = (&(*p_0).by_0);
  eQdestroy_1_Iqer3mv1_ans73xenm((*X60Qlhs_28));
  (*X60Qlhs_28) = X60Qx_91;
  eQwasMoved_1_I1eslkg_ans73xenm((&X60Qx_91));
  NI64 k_19 = IL64(0);
  NI64 X60Qx_92 = len_3_Imm3s7b_ans73xenm(lists_0);
  if  (k_19 < X60Qx_92) {
    while  (NIM_TRUE) {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_93 = getQ_8_I9q6vih1X60Qbody_0_braz3ue8c((&lists_0), k_19);
        seq_0_Iotb7mc_alg6wab0a longer_0 = shape_0_bachjlq201((*X60Qx_93));
        NI64 after_0 = ((NI64)(k_19 + IL64(1)));
        NI64 X60Qx_94 = len_3_Imm3s7b_ans73xenm(lists_0);
        if  (after_0 < X60Qx_94) {
          while  (NIM_TRUE) {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_95 = getQ_8_I9q6vih1X60Qbody_0_braz3ue8c((&lists_0), after_0);
              seq_0_Iotb7mc_alg6wab0a X60Qx_96 = shape_0_bachjlq201((*X60Qx_95));
              openArray_0_Ij9i6zj_alg6wab0a X60Qx_97 = toOpenArray_1_I0f1kd4_ans73xenm((&X60Qx_96));
              {
                NI64 X60Qii_109 = IL64(0);
                NI64 X60Qii_110 = len_6_I1j98r6_ans73xenm(X60Qx_97);
                if  (X60Qii_109 < X60Qii_110) {
                  while  (NIM_TRUE) {
                    {
                      NI64* X60Qii_111 = getQ_11_I07krrj1X60Qbody_0_braz3ue8c(X60Qx_97, X60Qii_109);
                      {
                        add_0_I8fahwb_ask5c81m5((&longer_0), IL64(1));}
                      X60Qii_109 = ((NI64)(X60Qii_109 + IL64(1)));}
                    X60Qii_110 = len_6_I1j98r6_ans73xenm(X60Qx_97);
                    if (!(X60Qii_109 < X60Qii_110)) break;}}
                ;
                X60Qii_112: ;}
              XC2QXB4Qlx_7: ;
              after_0 = ((NI64)(after_0 + IL64(1)));
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_96);}
            X60Qx_94 = len_3_Imm3s7b_ans73xenm(lists_0);
            if (!(after_0 < X60Qx_94)) break;}}
        ;
        XC2QXB4Qlx_5: ;
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_98 = getQ_8_I9q6vih1X60Qbody_0_braz3ue8c((&lists_0), k_19);
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_99 = reshape_1_bachjlq201((*X60Qx_98), longer_0);
        if  (X60Qx_99.fld_0) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_27 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60Qx_99);
          eQdestroy_1_Iez2nr5_alg6wab0a(longer_0);
          eQdestroy_1_Iqer3mv1_ans73xenm(X60Qx_91);
          eQdestroy_1_Iez2nr5_alg6wab0a(s_10);
          eQdestroy_1_Iqer3mv1_ans73xenm(lists_0);
          exc_0_sysvq0asl = X60QexitExc_27;
          return X60Qx_99.fld_0;}
        ;
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_29 = X60Qx_99.fld_1;
        eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c((&X60Qx_99.fld_1));
        add_0_I4rzua9_ask8eew22((&(*p_0).by_0), X60Qtmp_29);
        k_19 = ((NI64)(k_19 + IL64(1)));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60Qx_99);
        eQdestroy_1_Iez2nr5_alg6wab0a(longer_0);}
      X60Qx_92 = len_3_Imm3s7b_ans73xenm(lists_0);
      if (!(k_19 < X60Qx_92)) break;}}
  ;
  XC2QXB4Qlx_3: ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_28 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroy_1_Iqer3mv1_ans73xenm(X60Qx_91);
  eQdestroy_1_Iez2nr5_alg6wab0a(s_10);
  eQdestroy_1_Iqer3mv1_ans73xenm(lists_0);
  exc_0_sysvq0asl = X60QexitExc_28;
  return IL64(0);}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX50ickedX2e0X2ebraz3ue8c_braz3ue8c picked_0_braz3ue8c(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_3, openArray_0_Iud7g38_ans73xenm indices_5){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX50ickedX2e0X2ebraz3ue8c_braz3ue8c result_26;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX50ickedX2e0X2ebraz3ue8c_0_braz3ue8c((&result_26));
  result_26.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX57ayX2e0X2ebraz3ue8c_braz3ue8c way_1 = wayOf_0_braz3ue8c(indices_5);
  if  (way_1.fld_0) {
    result_26.fld_0 = way_1.fld_0;
    return result_26;}
  ;
  if  ((!(way_1.fld_1 == IL64(2)))) {
    {
      ErrorCode_0_sysvq0asl X60QcanRaise_0 = refuseApart_0_braz3ue8c(indices_5);
      if  (X60QcanRaise_0) {
        result_26.fld_0 = X60QcanRaise_0;
        return result_26;}
      ;}}
  ;
  seq_0_Ibk2mnh_ask5c81m5 plain_0 = newSeqUninit_0_Ibdmzd91X60Qbody_0_braz3ue8c(IL64(0));
  seq_0_I2o7qlg1_ans73xenm X60Qx_100 = newSeqUninit_0_I0qr8ziX60Qbody_0_braz3ue8c(IL64(0));
  Picked_0_braz3ue8c* X60Qlhs_30 = (&result_26.fld_1);
  seq_0_I2o7qlg1_ans73xenm X60Qtmp_31 = X60Qx_100;
  eQwasMoved_1_I1eslkg_ans73xenm((&X60Qx_100));
  eQdestroyQ_SX50ickedX2e0X2ebraz3ue8c_0_braz3ue8c((&(*X60Qlhs_30)));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_8 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(a_3);
  (*X60Qlhs_30) = (Picked_0_braz3ue8c){
    .part_0 = X60Qxc_8, .by_0 = X60Qtmp_31, .at_0 = IL64(0), .axes_0 = IL64(0)}
  ;
  NI64 axis_2 = IL64(0);
  seq_0_Iotb7mc_alg6wab0a at_2 = newSeqUninit_0_I7whkjh1X60Qbody_0_braz3ue8c(IL64(0));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49bk2mnh_braz3ue8c X60Qx_101 = spelledOut_0_braz3ue8c(a_3, indices_5);
  if  (X60Qx_101.fld_0) {
    result_26.fld_0 = X60Qx_101.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_29 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49bk2mnh_0_braz3ue8c(X60Qx_101);
    eQdestroy_1_Iez2nr5_alg6wab0a(at_2);
    eQdestroy_1_Iqer3mv1_ans73xenm(X60Qx_100);
    eQdestroy_1_I6ixxdt1_ask5c81m5(plain_0);
    exc_0_sysvq0asl = X60QexitExc_29;
    return result_26;}
  ;
  openArray_0_Iud7g38_ans73xenm X60Qx_102 = toOpenArray_1_I0nobbw_ask5c81m5((&X60Qx_101.fld_1));
  {
    NI64 X60Qii_113 = IL64(0);
    NI64 X60Qii_114 = len_6_Iq00o2l_ans73xenm(X60Qx_102);
    if  (X60Qii_113 < X60Qii_114) {
      while  (NIM_TRUE) {
        {
          Index_0_braz3ue8c* X60Qii_115 = getQ_11_Ipbuhzo1X60Qbody_0_braz3ue8c(X60Qx_102, X60Qii_113);
          {
            if  ((*X60Qii_115).kind_0 == IL64(5)) {
              {
                NI64 X60Qii_117 = len_3_Imm3s7b_ans73xenm(result_26.fld_1.by_0);
                if  (X60Qii_117 == IL64(0)) {
                  {
                    result_26.fld_1.at_0 = axis_2;}}
                ;
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qii_118;
                eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c((&X60Qii_118));
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qii_119 = getQ_8_I9q6vih1_ask5c81m5((&(*X60Qii_115).by_0), IL64(0));
                Backend_0_dis5o5k5u1 X60Qii_120 = backend_1_bachjlq201((*X60Qii_119));
                Backend_0_dis5o5k5u1 X60Qii_121 = backend_1_bachjlq201(a_3);
                if  (X60Qii_120 == X60Qii_121) {
                  {
                    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qii_122 = getQ_8_I9q6vih1_ask5c81m5((&(*X60Qii_115).by_0), IL64(0));
                    X60Qii_118 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c((*X60Qii_122));}}
                else {
                  {
                    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qii_123 = getQ_8_I9q6vih1_ask5c81m5((&(*X60Qii_115).by_0), IL64(0));
                    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qii_124 = getQ_8_I9q6vih1_ask5c81m5((&(*X60Qii_115).by_0), IL64(0));
                    DType_0_dtyez3dct1 X60Qii_125 = dtype_0_bachjlq201((*X60Qii_124));
                    Backend_0_dis5o5k5u1 X60Qii_126 = backend_1_bachjlq201(a_3);
                    DType_0_dtyez3dct1 X60Qii_127 = fitted_0_defnmf4di(X60Qii_125, X60Qii_126);
                    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_128 = astype_0_bachjlq201((*X60Qii_123), X60Qii_127, NIM_FALSE);
                    if  (X60Qii_128.fld_0) {
                      result_26.fld_0 = X60Qii_128.fld_0;
                      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_30 = exc_0_sysvq0asl;
                      exc_0_sysvq0asl = NIM_NIL;
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60Qii_128);
                      eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60Qii_118);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49bk2mnh_0_braz3ue8c(X60Qx_101);
                      eQdestroy_1_Iez2nr5_alg6wab0a(at_2);
                      eQdestroy_1_Iqer3mv1_ans73xenm(X60Qx_100);
                      eQdestroy_1_I6ixxdt1_ask5c81m5(plain_0);
                      exc_0_sysvq0asl = X60QexitExc_30;
                      return result_26;}
                    ;
                    Backend_0_dis5o5k5u1 X60Qii_129 = backend_1_bachjlq201(a_3);
                    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_130 = to_0_bachjlq201(X60Qii_128.fld_1, X60Qii_129);
                    if  (X60Qii_130.fld_0) {
                      result_26.fld_0 = X60Qii_130.fld_0;
                      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_31 = exc_0_sysvq0asl;
                      exc_0_sysvq0asl = NIM_NIL;
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60Qii_130);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60Qii_128);
                      eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60Qii_118);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49bk2mnh_0_braz3ue8c(X60Qx_101);
                      eQdestroy_1_Iez2nr5_alg6wab0a(at_2);
                      eQdestroy_1_Iqer3mv1_ans73xenm(X60Qx_100);
                      eQdestroy_1_I6ixxdt1_ask5c81m5(plain_0);
                      exc_0_sysvq0asl = X60QexitExc_31;
                      return result_26;}
                    ;
                    X60Qii_118 = X60Qii_130.fld_1;
                    eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c((&X60Qii_130.fld_1));
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60Qii_130);
                    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60Qii_128);}}
                ;
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qii_131 = X60Qii_118;
                NI64 X60Qii_132;
                NB8 X60Qii_133 = isMask_0_braz3ue8c(X60Qii_131);
                if  (X60Qii_133) {
                  {
                    NI64 X60Qii_134 = ndim_0_funtz6gny(X60Qii_131);
                    X60Qii_132 = X60Qii_134;}}
                else {
                  {
                    X60Qii_132 = IL64(1);}}
                ;
                NI64 X60Qii_135 = X60Qii_132;
                NI64 X60Qii_136 = IL64(0);
                if  (X60Qii_136 < X60Qii_135) {
                  while  (NIM_TRUE) {
                    {
                      Index_0_braz3ue8c X60Qii_137 = specialIndex_0_braz3ue8c(IL64(2));
                      Index_0_braz3ue8c X60Qtmp_32 = X60Qii_137;
                      add_0_Iziluo9_braz3ue8c((&plain_0), X60Qtmp_32);
                      X60Qii_136 = ((NI64)(X60Qii_136 + IL64(1)));}
                    if (!(X60Qii_136 < X60Qii_135)) break;}}
                ;
                X60Qii_138: ;
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_33 = X60Qii_131;
                add_0_I4rzua9_ask8eew22((&result_26.fld_1.by_0), X60Qtmp_33);
                add_0_I8fahwb_ask5c81m5((&at_2), axis_2);
                result_26.fld_1.axes_0 = ((NI64)(result_26.fld_1.axes_0 + X60Qii_135));
                axis_2 = ((NI64)(axis_2 + X60Qii_135));}}
            else {
              {
                Index_0_braz3ue8c X60Qxc_9 = eQdupQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&(*X60Qii_115)));
                add_0_Iziluo9_braz3ue8c((&plain_0), X60Qxc_9);
                if  ((!((*X60Qii_115).kind_0 == IL64(0)))) {
                  {
                    axis_2 = ((NI64)(axis_2 + IL64(1)));}}
                ;}}
            ;}
          X60Qii_113 = ((NI64)(X60Qii_113 + IL64(1)));}
        X60Qii_114 = len_6_Iq00o2l_ans73xenm(X60Qx_102);
        if (!(X60Qii_113 < X60Qii_114)) break;}}
    ;
    X60Qii_116: ;}
  XC2QXB4Qlx_1: ;
  openArray_0_Iud7g38_ans73xenm X60Qx_121 = toOpenArray_1_I0nobbw_ask5c81m5((&plain_0));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_122 = plainIndex_0_braz3ue8c(a_3, X60Qx_121);
  if  (X60Qx_122.fld_0) {
    result_26.fld_0 = X60Qx_122.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_32 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60Qx_122);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49bk2mnh_0_braz3ue8c(X60Qx_101);
    eQdestroy_1_Iez2nr5_alg6wab0a(at_2);
    eQdestroy_1_Iqer3mv1_ans73xenm(X60Qx_100);
    eQdestroy_1_I6ixxdt1_ask5c81m5(plain_0);
    exc_0_sysvq0asl = X60QexitExc_32;
    return result_26;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_34 = (&result_26.fld_1.part_0);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c((*X60Qlhs_34));
  (*X60Qlhs_34) = X60Qx_122.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c((&X60Qx_122.fld_1));
  if  (way_1.fld_1 == IL64(2)) {
    {
      seq_0_I2o7qlg1_ans73xenm by_2 = eQdup_1_Imeqq6_ans73xenm(result_26.fld_1.by_0);
      openArray_0_Ilo3aqy1_ans73xenm X60Qx_123 = toOpenArray_1_Ih0z3b6_ans73xenm((&by_2));
      openArray_0_Ij9i6zj_alg6wab0a X60Qx_124 = toOpenArray_1_I0f1kd4_ans73xenm((&at_2));
      ErrorCode_0_sysvq0asl X60QcanRaise_1 = crossing_0_braz3ue8c((&result_26.fld_1), X60Qx_123, X60Qx_124);
      if  (X60QcanRaise_1) {
        result_26.fld_0 = X60QcanRaise_1;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_33 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroy_1_Iqer3mv1_ans73xenm(by_2);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60Qx_122);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49bk2mnh_0_braz3ue8c(X60Qx_101);
        eQdestroy_1_Iez2nr5_alg6wab0a(at_2);
        eQdestroy_1_Iqer3mv1_ans73xenm(X60Qx_100);
        eQdestroy_1_I6ixxdt1_ask5c81m5(plain_0);
        exc_0_sysvq0asl = X60QexitExc_33;
        return result_26;}
      ;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_34 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroy_1_Iqer3mv1_ans73xenm(by_2);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60Qx_122);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49bk2mnh_0_braz3ue8c(X60Qx_101);
      eQdestroy_1_Iez2nr5_alg6wab0a(at_2);
      eQdestroy_1_Iqer3mv1_ans73xenm(X60Qx_100);
      eQdestroy_1_I6ixxdt1_ask5c81m5(plain_0);
      exc_0_sysvq0asl = X60QexitExc_34;
      return result_26;}}
  ;
  openArray_0_Ilo3aqy1_ans73xenm X60Qx_125 = toOpenArray_1_Ih0z3b6_ans73xenm((&result_26.fld_1.by_0));
  {
    NI64 X60Qii_139 = IL64(0);
    NI64 X60Qii_140 = len_6_I9p49p5_ans73xenm(X60Qx_125);
    if  (X60Qii_139 < X60Qii_140) {
      while  (NIM_TRUE) {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qii_141 = getQ_11_IbvctcsX60Qbody_0_braz3ue8c(X60Qx_125, X60Qii_139);
          {
            NB8 X60Qii_143 = isMask_0_braz3ue8c((*X60Qii_141));
            if  (X60Qii_143) {
              {
                NI64 X60Qii_144 = len_3_Imm3s7b_ans73xenm(result_26.fld_1.by_0);
                if  (IL64(1) < X60Qii_144) {
                  {
                    string_0_sysvq0asl X60Qii_145 = ampQ_3_sysvq0asl((string_0_sysvq0asl){
                      .bytes_0 = 2336087694001594878ull, .more_0 = (&strlit_0_I10583079335903799690_braz3ue8c)}
                    , (string_0_sysvq0asl){
                      .bytes_0 = 8317705912897725438ull, .more_0 = (&strlit_0_I7535471756064840189_braz3ue8c)}
                    );
                    ErrorCode_0_sysvq0asl X60QcanRaise_2 = fail_0_faignbvsy1(X60Qii_145);
                    if  (X60QcanRaise_2) {
                      result_26.fld_0 = X60QcanRaise_2;
                      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_35 = exc_0_sysvq0asl;
                      exc_0_sysvq0asl = NIM_NIL;
                      nimStrDestroy(X60Qii_145);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60Qx_122);
                      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49bk2mnh_0_braz3ue8c(X60Qx_101);
                      eQdestroy_1_Iez2nr5_alg6wab0a(at_2);
                      eQdestroy_1_Iqer3mv1_ans73xenm(X60Qx_100);
                      eQdestroy_1_I6ixxdt1_ask5c81m5(plain_0);
                      exc_0_sysvq0asl = X60QexitExc_35;
                      return result_26;}
                    ;
                    nimStrDestroy(X60Qii_145);}}
                ;
                seq_0_Iotb7mc_alg6wab0a X60Qii_146 = shape_0_bachjlq201(result_26.fld_1.part_0);
                NI64 X60Qii_147 = IL64(0);
                seq_0_Iotb7mc_alg6wab0a X60Qii_148 = shape_0_bachjlq201((*X60Qii_141));
                openArray_0_Ij9i6zj_alg6wab0a X60Qii_149 = toOpenArray_1_I0f1kd4_ans73xenm((&X60Qii_148));
                {
                  NI64 X60Qii_159 = IL64(0);
                  NI64 X60Qii_160 = len_6_I1j98r6_ans73xenm(X60Qii_149);
                  if  (X60Qii_159 < X60Qii_160) {
                    while  (NIM_TRUE) {
                      {
                        NI64* X60Qii_161 = getQ_11_I07krrj1X60Qbody_0_braz3ue8c(X60Qii_149, X60Qii_159);
                        {
                          NI64* X60Qii_163 = getQ_8_Ii9b88k_ans73xenm((&X60Qii_146), ((NI64)(result_26.fld_1.at_0 + X60Qii_147)));
                          if  ((!((*X60Qii_161) == (*X60Qii_163)))) {
                            {
                              string_0_sysvq0asl X60Qii_164 = dollarQ_6_Iubkifn_braz3ue8c((*X60Qii_161));
                              NI64* X60Qii_165 = getQ_8_Ii9b88k_ans73xenm((&X60Qii_146), ((NI64)(result_26.fld_1.at_0 + X60Qii_147)));
                              string_0_sysvq0asl X60Qii_166 = dollarQ_6_Iubkifn_braz3ue8c((*X60Qii_165));
                              NI64 X60Qii_167 = len_4_sysvq0asl(X60Qii_164);
                              NI64 X60Qii_168 = len_4_sysvq0asl(X60Qii_166);
                              string_0_sysvq0asl X60Qii_169 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qii_167 + X60Qii_168)) + IL64(39))));
                              add_2_sysvq0asl((&X60Qii_169), (string_0_sysvq0asl){
                                .bytes_0 = 2336087694001594878ull, .more_0 = (&strlit_0_I14393957179250563525_braz3ue8c)}
                              );
                              add_2_sysvq0asl((&X60Qii_169), X60Qii_164);
                              add_2_sysvq0asl((&X60Qii_169), (string_0_sysvq0asl){
                                .bytes_0 = 2336912048571490558ull, .more_0 = (&strlit_0_I5333024260538514483_braz3ue8c)}
                              );
                              add_2_sysvq0asl((&X60Qii_169), X60Qii_166);
                              ErrorCode_0_sysvq0asl X60QcanRaise_3 = fail_0_faignbvsy1(X60Qii_169);
                              if  (X60QcanRaise_3) {
                                result_26.fld_0 = X60QcanRaise_3;
                                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_36 = exc_0_sysvq0asl;
                                exc_0_sysvq0asl = NIM_NIL;
                                nimStrDestroy(X60Qii_169);
                                nimStrDestroy(X60Qii_166);
                                nimStrDestroy(X60Qii_164);
                                eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_148);
                                eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_146);
                                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60Qx_122);
                                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49bk2mnh_0_braz3ue8c(X60Qx_101);
                                eQdestroy_1_Iez2nr5_alg6wab0a(at_2);
                                eQdestroy_1_Iqer3mv1_ans73xenm(X60Qx_100);
                                eQdestroy_1_I6ixxdt1_ask5c81m5(plain_0);
                                exc_0_sysvq0asl = X60QexitExc_36;
                                return result_26;}
                              ;
                              nimStrDestroy(X60Qii_169);
                              nimStrDestroy(X60Qii_166);
                              nimStrDestroy(X60Qii_164);}}
                          ;
                          X60Qii_147 = ((NI64)(X60Qii_147 + IL64(1)));}
                        X60Qii_159 = ((NI64)(X60Qii_159 + IL64(1)));}
                      X60Qii_160 = len_6_I1j98r6_ans73xenm(X60Qii_149);
                      if (!(X60Qii_159 < X60Qii_160)) break;}}
                  ;
                  X60Qii_162: ;}
                X60Qii_158: ;
                eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_148);
                eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_146);}}
            ;}
          X60Qii_139 = ((NI64)(X60Qii_139 + IL64(1)));}
        X60Qii_140 = len_6_I9p49p5_ans73xenm(X60Qx_125);
        if (!(X60Qii_139 < X60Qii_140)) break;}}
    ;
    X60Qii_142: ;}
  XC2QXB4Qlx_5: ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_37 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60Qx_122);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49bk2mnh_0_braz3ue8c(X60Qx_101);
  eQdestroy_1_Iez2nr5_alg6wab0a(at_2);
  eQdestroy_1_Iqer3mv1_ans73xenm(X60Qx_100);
  eQdestroy_1_I6ixxdt1_ask5c81m5(plain_0);
  exc_0_sysvq0asl = X60QexitExc_37;
  return result_26;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm places_0_braz3ue8c(Picked_0_braz3ue8c* p_1){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_29;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c((&result_29));
  result_29.fld_0 = IL64(0);
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_135 = getQ_8_I9q6vih1_ask5c81m5((&(*p_1).by_0), IL64(0));
  NB8 X60Qx_136 = isMask_0_braz3ue8c((*X60Qx_135));
  if  (X60Qx_136) {
    {
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_137 = getQ_8_I9q6vih1_ask5c81m5((&(*p_1).by_0), IL64(0));
      seq_0_Iotb7mc_alg6wab0a X60Qx_138 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
        .a = {
          IL64(-1)}}
      );
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_139 = reshape_1_bachjlq201((*X60Qx_137), X60Qx_138);
      if  (X60Qx_139.fld_0) {
        result_29.fld_0 = X60Qx_139.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_38 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60Qx_139);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_138);
        exc_0_sysvq0asl = X60QexitExc_38;
        return result_29;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_35 = X60Qx_139.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c((&X60Qx_139.fld_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(result_29);
      result_29 = (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
        .fld_0 = IL64(0), .fld_1 = X60Qtmp_35}
      ;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_39 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60Qx_139);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_138);
      exc_0_sysvq0asl = X60QexitExc_39;
      return result_29;}}
  ;
  NI64 X60Qx_140 = len_3_Imm3s7b_ans73xenm((*p_1).by_0);
  if  (X60Qx_140 == IL64(1)) {
    {
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_141 = getQ_8_I9q6vih1X60Qbody_0_braz3ue8c((&(*p_1).by_0), IL64(0));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(result_29);
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_10 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c((*X60Qx_141));
      result_29 = (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
        .fld_0 = IL64(0), .fld_1 = X60Qxc_10}
      ;
      return result_29;}}
  ;
  seq_0_Iotb7mc_alg6wab0a s_16 = shape_0_bachjlq201((*p_1).part_0);
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_142 = getQ_8_I9q6vih1_ask5c81m5((&(*p_1).by_0), IL64(0));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_36 = (&result_29.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c((*X60Qlhs_36));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_11 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c((*X60Qx_142));
  (*X60Qlhs_36) = X60Qxc_11;
  NI64 k_22 = IL64(0);
  openArray_0_Ilo3aqy1_ans73xenm X60Qx_143 = toOpenArray_1_Ih0z3b6_ans73xenm((&(*p_1).by_0));
  {
    NI64 X60Qii_170 = IL64(0);
    NI64 X60Qii_171 = len_6_I9p49p5_ans73xenm(X60Qx_143);
    if  (X60Qii_170 < X60Qii_171) {
      while  (NIM_TRUE) {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qii_172 = getQ_11_IbvctcsX60Qbody_0_braz3ue8c(X60Qx_143, X60Qii_170);
          {
            NI64* X60Qii_174 = getQ_8_Ii9b88k_ans73xenm((&s_16), ((NI64)((*p_1).at_0 + k_22)));
            NI64 X60Qii_175 = (*X60Qii_174);
            Backend_0_dis5o5k5u1 X60Qii_176 = backend_1_bachjlq201((*X60Qii_172));
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_177 = arange_3_funtz6gny(X60Qii_175, X60Qii_176);
            if  (X60Qii_177.fld_0) {
              result_29.fld_0 = X60Qii_177.fld_0;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_40 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60Qii_177);
              eQdestroy_1_Iez2nr5_alg6wab0a(s_16);
              exc_0_sysvq0asl = X60QexitExc_40;
              return result_29;}
            ;
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_178 = take_0_bachjlq201(X60Qii_177.fld_1, (*X60Qii_172), IL64(0));
            if  (X60Qii_178.fld_0) {
              result_29.fld_0 = X60Qii_178.fld_0;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_41 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60Qii_178);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60Qii_177);
              eQdestroy_1_Iez2nr5_alg6wab0a(s_16);
              exc_0_sysvq0asl = X60QexitExc_41;
              return result_29;}
            ;
            if  (k_22 == IL64(0)) {
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_37 = (&result_29.fld_1);
                eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c((*X60Qlhs_37));
                (*X60Qlhs_37) = X60Qii_178.fld_1;
                eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c((&X60Qii_178.fld_1));}}
            else {
              {
                Backend_0_dis5o5k5u1 X60Qii_179 = backend_1_bachjlq201((*X60Qii_172));
                DType_0_dtyez3dct1 X60Qii_180 = fitted_0_defnmf4di(IL64(4), X60Qii_179);
                seq_0_Iotb7mc_alg6wab0a X60Qii_181 = newSeqUninit_0_I7whkjh1X60Qbody_0_braz3ue8c(IL64(0));
                Scalar_0_scaaox7jj X60Qii_182 = scalar_1_scaaox7jj(X60Qii_175, IL64(4));
                Backend_0_dis5o5k5u1 X60Qii_183 = backend_1_bachjlq201((*X60Qii_172));
                X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_184 = filled_0_bachjlq201(X60Qii_180, X60Qii_181, (&X60Qii_182), X60Qii_183);
                if  (X60Qii_184.fld_0) {
                  result_29.fld_0 = X60Qii_184.fld_0;
                  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_42 = exc_0_sysvq0asl;
                  exc_0_sysvq0asl = NIM_NIL;
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60Qii_184);
                  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_181);
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60Qii_178);
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60Qii_177);
                  eQdestroy_1_Iez2nr5_alg6wab0a(s_16);
                  exc_0_sysvq0asl = X60QexitExc_42;
                  return result_29;}
                ;
                X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_185 = multiply_0_funtz6gny(result_29.fld_1, X60Qii_184.fld_1);
                if  (X60Qii_185.fld_0) {
                  result_29.fld_0 = X60Qii_185.fld_0;
                  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_43 = exc_0_sysvq0asl;
                  exc_0_sysvq0asl = NIM_NIL;
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60Qii_185);
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60Qii_184);
                  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_181);
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60Qii_178);
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60Qii_177);
                  eQdestroy_1_Iez2nr5_alg6wab0a(s_16);
                  exc_0_sysvq0asl = X60QexitExc_43;
                  return result_29;}
                ;
                X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = add_0_funtz6gny(X60Qii_185.fld_1, X60Qii_178.fld_1);
                if  (X60QcanRaise_0.fld_0) {
                  result_29.fld_0 = X60QcanRaise_0.fld_0;
                  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_44 = exc_0_sysvq0asl;
                  exc_0_sysvq0asl = NIM_NIL;
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60QcanRaise_0);
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60Qii_185);
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60Qii_184);
                  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_181);
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60Qii_178);
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60Qii_177);
                  eQdestroy_1_Iez2nr5_alg6wab0a(s_16);
                  exc_0_sysvq0asl = X60QexitExc_44;
                  return result_29;}
                ;
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_38 = (&result_29.fld_1);
                eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c((*X60Qlhs_38));
                (*X60Qlhs_38) = X60QcanRaise_0.fld_1;
                eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c((&X60QcanRaise_0.fld_1));
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60QcanRaise_0);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60Qii_185);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60Qii_184);
                eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_181);}}
            ;
            k_22 = ((NI64)(k_22 + IL64(1)));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60Qii_178);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60Qii_177);}
          X60Qii_170 = ((NI64)(X60Qii_170 + IL64(1)));}
        X60Qii_171 = len_6_I9p49p5_ans73xenm(X60Qx_143);
        if (!(X60Qii_170 < X60Qii_171)) break;}}
    ;
    X60Qii_173: ;}
  XC2QXB4Qlx_1: ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_45 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroy_1_Iez2nr5_alg6wab0a(s_16);
  exc_0_sysvq0asl = X60QexitExc_45;
  return result_29;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm took_0_braz3ue8c(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_0, Picked_0_braz3ue8c* p_2){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_30;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c((&result_30));
  result_30.fld_0 = IL64(0);
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_154 = getQ_8_I9q6vih1_ask5c81m5((&(*p_2).by_0), IL64(0));
  NB8 X60Qx_155 = isMask_0_braz3ue8c((*X60Qx_154));
  if  (X60Qx_155) {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_156 = places_0_braz3ue8c((&(*p_2)));
      if  (X60Qx_156.fld_0) {
        result_30.fld_0 = X60Qx_156.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_46 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60Qx_156);
        exc_0_sysvq0asl = X60QexitExc_46;
        return result_30;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = takeWhere_0_bachjlq201(x_0, X60Qx_156.fld_1, (*p_2).at_0);
      if  (X60QcanRaise_0.fld_0) {
        result_30.fld_0 = X60QcanRaise_0.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_47 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60QcanRaise_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60Qx_156);
        exc_0_sysvq0asl = X60QexitExc_47;
        return result_30;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_39 = (&result_30.fld_1);
      eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c((*X60Qlhs_39));
      (*X60Qlhs_39) = X60QcanRaise_0.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c((&X60QcanRaise_0.fld_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60QcanRaise_0);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60Qx_156);}}
  else {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_157 = places_0_braz3ue8c((&(*p_2)));
      if  (X60Qx_157.fld_0) {
        result_30.fld_0 = X60Qx_157.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_48 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60Qx_157);
        exc_0_sysvq0asl = X60QexitExc_48;
        return result_30;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = take_0_bachjlq201(x_0, X60Qx_157.fld_1, (*p_2).at_0);
      if  (X60QcanRaise_1.fld_0) {
        result_30.fld_0 = X60QcanRaise_1.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_49 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60QcanRaise_1);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60Qx_157);
        exc_0_sysvq0asl = X60QexitExc_49;
        return result_30;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_40 = (&result_30.fld_1);
      eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c((*X60Qlhs_40));
      (*X60Qlhs_40) = X60QcanRaise_1.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c((&X60QcanRaise_1.fld_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60QcanRaise_1);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60Qx_157);}}
  ;
  return result_30;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm read_0_braz3ue8c(Picked_0_braz3ue8c* p_3){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_31;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c((&result_31));
  result_31.fld_0 = IL64(0);
  seq_0_Iotb7mc_alg6wab0a s_17 = shape_0_bachjlq201((*p_3).part_0);
  if  ((*p_3).axes_0 == IL64(1)) {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_158 = took_0_braz3ue8c((*p_3).part_0, (&(*p_3)));
      if  (X60Qx_158.fld_0) {
        result_31.fld_0 = X60Qx_158.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_50 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60Qx_158);
        eQdestroy_1_Iez2nr5_alg6wab0a(s_17);
        exc_0_sysvq0asl = X60QexitExc_50;
        return result_31;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_41 = X60Qx_158.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c((&X60Qx_158.fld_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(result_31);
      result_31 = (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
        .fld_0 = IL64(0), .fld_1 = X60Qtmp_41}
      ;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_51 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60Qx_158);
      eQdestroy_1_Iez2nr5_alg6wab0a(s_17);
      exc_0_sysvq0asl = X60QexitExc_51;
      return result_31;}}
  ;
  seq_0_Iotb7mc_alg6wab0a one_0 = newSeqUninit_0_I7whkjh1X60Qbody_0_braz3ue8c(IL64(0));
  NI64 n_6 = IL64(1);
  NI64 k_23 = IL64(0);
  if  (k_23 < (*p_3).at_0) {
    while  (NIM_TRUE) {
      {
        NI64* X60Qx_159 = getQ_8_Ii9b88k_ans73xenm((&s_17), k_23);
        add_0_I8fahwb_ask5c81m5((&one_0), (*X60Qx_159));
        k_23 = ((NI64)(k_23 + IL64(1)));}
      if (!(k_23 < (*p_3).at_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  if  (k_23 < ((NI64)((*p_3).at_0 + (*p_3).axes_0))) {
    while  (NIM_TRUE) {
      {
        NI64* X60Qx_160 = getQ_8_Ii9b88k_ans73xenm((&s_17), k_23);
        n_6 = ((NI64)(n_6 * (*X60Qx_160)));
        k_23 = ((NI64)(k_23 + IL64(1)));}
      if (!(k_23 < ((NI64)((*p_3).at_0 + (*p_3).axes_0)))) break;}}
  ;
  XC2QXB4Qlx_3: ;
  add_0_I8fahwb_ask5c81m5((&one_0), n_6);
  NI64 X60Qx_161 = len_3_I12oavy1_alg6wab0a(s_17);
  if  (k_23 < X60Qx_161) {
    while  (NIM_TRUE) {
      {
        NI64* X60Qx_162 = getQ_8_Ii9b88kX60Qbody_0_braz3ue8c((&s_17), k_23);
        add_0_I8fahwb_ask5c81m5((&one_0), (*X60Qx_162));
        k_23 = ((NI64)(k_23 + IL64(1)));}
      X60Qx_161 = len_3_I12oavy1_alg6wab0a(s_17);
      if (!(k_23 < X60Qx_161)) break;}}
  ;
  XC2QXB4Qlx_5: ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_163 = reshape_1_bachjlq201((*p_3).part_0, one_0);
  if  (X60Qx_163.fld_0) {
    result_31.fld_0 = X60Qx_163.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_52 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60Qx_163);
    eQdestroy_1_Iez2nr5_alg6wab0a(one_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(s_17);
    exc_0_sysvq0asl = X60QexitExc_52;
    return result_31;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = took_0_braz3ue8c(X60Qx_163.fld_1, (&(*p_3)));
  if  (X60QcanRaise_0.fld_0) {
    result_31.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_53 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60QcanRaise_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60Qx_163);
    eQdestroy_1_Iez2nr5_alg6wab0a(one_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(s_17);
    exc_0_sysvq0asl = X60QexitExc_53;
    return result_31;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_42 = (&result_31.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c((*X60Qlhs_42));
  (*X60Qlhs_42) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_54 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60QcanRaise_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60Qx_163);
  eQdestroy_1_Iez2nr5_alg6wab0a(one_0);
  eQdestroy_1_Iez2nr5_alg6wab0a(s_17);
  exc_0_sysvq0asl = X60QexitExc_54;
  return result_31;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm index_0_braz3ue8c(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_4, openArray_0_Iud7g38_ans73xenm indices_6){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_32;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c((&result_32));
  result_32.fld_0 = IL64(0);
  NB8 plain_1 = NIM_TRUE;
  {
    NI64 X60Qii_186 = IL64(0);
    NI64 X60Qii_187 = len_6_Iq00o2l_ans73xenm(indices_6);
    if  (X60Qii_186 < X60Qii_187) {
      while  (NIM_TRUE) {
        {
          Index_0_braz3ue8c* X60Qii_188 = getQ_11_Ipbuhzo1X60Qbody_0_braz3ue8c(indices_6, X60Qii_186);
          {
            if  ((*X60Qii_188).kind_0 == IL64(4)) {
              goto X60Qii_191;}
            ;
            X60Qii_190: ;
            if  ((!((*X60Qii_188).kind_0 == IL64(5)))) {
              goto X60Qii_192;}
            ;
            X60Qii_191: ;
            {
              plain_1 = NIM_FALSE;}
            X60Qii_192: ;}
          X60Qii_186 = ((NI64)(X60Qii_186 + IL64(1)));}
        X60Qii_187 = len_6_Iq00o2l_ans73xenm(indices_6);
        if (!(X60Qii_186 < X60Qii_187)) break;}}
    ;
    X60Qii_189: ;}
  XC2QXB4Qlx_1: ;
  if  (plain_1) {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = plainIndex_0_braz3ue8c(a_4, indices_6);
      if  (X60QcanRaise_0.fld_0) {
        result_32.fld_0 = X60QcanRaise_0.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_55 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60QcanRaise_0);
        exc_0_sysvq0asl = X60QexitExc_55;
        return result_32;}
      ;
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_43 = (&result_32.fld_1);
      eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c((*X60Qlhs_43));
      (*X60Qlhs_43) = X60QcanRaise_0.fld_1;
      eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c((&X60QcanRaise_0.fld_1));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60QcanRaise_0);}}
  else {
    {
      NB8 X60Qx_164 = picksItems_0_braz3ue8c(indices_6);
      if  (X60Qx_164) {
        {
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX50ickedX2e0X2ebraz3ue8c_braz3ue8c X60Qx_165 = picked_0_braz3ue8c(a_4, indices_6);
          if  (X60Qx_165.fld_0) {
            result_32.fld_0 = X60Qx_165.fld_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_56 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX50ickedX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_165));
            exc_0_sysvq0asl = X60QexitExc_56;
            return result_32;}
          ;
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = read_0_braz3ue8c((&X60Qx_165.fld_1));
          if  (X60QcanRaise_1.fld_0) {
            result_32.fld_0 = X60QcanRaise_1.fld_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_57 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60QcanRaise_1);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX50ickedX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_165));
            exc_0_sysvq0asl = X60QexitExc_57;
            return result_32;}
          ;
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_44 = (&result_32.fld_1);
          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c((*X60Qlhs_44));
          (*X60Qlhs_44) = X60QcanRaise_1.fld_1;
          eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c((&X60QcanRaise_1.fld_1));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60QcanRaise_1);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX50ickedX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_165));}}
      else {
        {
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49bk2mnh_braz3ue8c X60Qx_166 = spelledOut_0_braz3ue8c(a_4, indices_6);
          if  (X60Qx_166.fld_0) {
            result_32.fld_0 = X60Qx_166.fld_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_58 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49bk2mnh_0_braz3ue8c(X60Qx_166);
            exc_0_sysvq0asl = X60QexitExc_58;
            return result_32;}
          ;
          openArray_0_Iud7g38_ans73xenm X60Qx_167 = toOpenArray_1_I0nobbw_ask5c81m5((&X60Qx_166.fld_1));
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_2 = plainIndex_0_braz3ue8c(a_4, X60Qx_167);
          if  (X60QcanRaise_2.fld_0) {
            result_32.fld_0 = X60QcanRaise_2.fld_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_59 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60QcanRaise_2);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49bk2mnh_0_braz3ue8c(X60Qx_166);
            exc_0_sysvq0asl = X60QexitExc_59;
            return result_32;}
          ;
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_45 = (&result_32.fld_1);
          eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c((*X60Qlhs_45));
          (*X60Qlhs_45) = X60QcanRaise_2.fld_1;
          eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c((&X60QcanRaise_2.fld_1));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60QcanRaise_2);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49bk2mnh_0_braz3ue8c(X60Qx_166);}}
      ;}}
  ;
  return result_32;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm placeToWrite_0_braz3ue8c(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_5, openArray_0_Iud7g38_ans73xenm indices_7){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_33;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_325 = (&(*(&result_33)).fld_1);
        {
          (*destX60Qh_325) = NIM_NIL;
          returnLabelX60Qh_326: ;}}
      returnLabelX60Qh_324: ;}}
  result_33.fld_0 = IL64(0);
  NB8 X60Qx_168;
  {
    {
      X60Qx_168 = NIM_FALSE;
      {
        NI64 X60QiiX60Qh_329 = IL64(0);
        NI64 X60QiiX60Qh_330;
        {
          {
            X60QiiX60Qh_330 = indices_7.len_0;
            returnLabelX60Qh_337: ;}}
        if  (X60QiiX60Qh_329 < X60QiiX60Qh_330) {
          while  (NIM_TRUE) {
            {
              Index_0_braz3ue8c* X60QiiX60Qh_331;
              {
                {
                  X60QiiX60Qh_331 = (&indices_7.a_0[X60QiiX60Qh_329]);
                  returnLabelX60Qh_341: ;}}
              {
                if  ((*X60QiiX60Qh_331).kind_0 == IL64(5)) {
                  {
                    X60Qx_168 = NIM_TRUE;}}
                ;}
              X60QiiX60Qh_329 = ((NI64)(X60QiiX60Qh_329 + IL64(1)));}
            {
              {
                X60QiiX60Qh_330 = indices_7.len_0;
                returnLabelX60Qh_344: ;}}
            if (!(X60QiiX60Qh_329 < X60QiiX60Qh_330)) break;}}
        ;
        X60QiiX60Qh_332: ;}
      XC2QXB4QlxX60Qh_333: ;
      returnLabelX60Qh_334: ;}}
  if  (X60Qx_168) {
    {
      string_0_sysvq0asl X60Qx_169 = ampQ_3_sysvq0asl((string_0_sysvq0asl){
        .bytes_0 = 7310584035474956798ull, .more_0 = (&strlit_0_I16583345011897724715_braz3ue8c)}
      , (string_0_sysvq0asl){
        .bytes_0 = 7070761831961163774ull, .more_0 = (&strlit_0_I1706903170231583315_braz3ue8c)}
      );
      ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qx_169);
      if  (X60QcanRaise_0) {
        result_33.fld_0 = X60QcanRaise_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_60 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        nimStrDestroy(X60Qx_169);
        exc_0_sysvq0asl = X60QexitExc_60;
        return result_33;}
      ;
      nimStrDestroy(X60Qx_169);}}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = index_0_braz3ue8c(a_5, indices_7);
  if  (X60QcanRaise_1.fld_0) {
    result_33.fld_0 = X60QcanRaise_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_61 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_347 = X60QcanRaise_1.fld_1;
          {
            if  (destX60Qh_347) {
              NB8 X60QxX60Qh_348 = arcDec_0_sysvq0asl((&(*destX60Qh_347).r_00));
              if  (X60QxX60Qh_348) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_347).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_347);}
              ;}
            ;
            returnLabelX60Qh_349: ;}}
        returnLabelX60Qh_346: ;}}
    exc_0_sysvq0asl = X60QexitExc_61;
    return result_33;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_46 = (&result_33.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_350 = (*X60Qlhs_46);
    {
      if  (destX60Qh_350) {
        NB8 X60QxX60Qh_351 = arcDec_0_sysvq0asl((&(*destX60Qh_350).r_00));
        if  (X60QxX60Qh_351) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_350).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_350);}
        ;}
      ;
      returnLabelX60Qh_352: ;}}
  (*X60Qlhs_46) = X60QcanRaise_1.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_353 = (&X60QcanRaise_1.fld_1);
    {
      (*destX60Qh_353) = NIM_NIL;
      returnLabelX60Qh_354: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_62 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_357 = X60QcanRaise_1.fld_1;
        {
          if  (destX60Qh_357) {
            NB8 X60QxX60Qh_358 = arcDec_0_sysvq0asl((&(*destX60Qh_357).r_00));
            if  (X60QxX60Qh_358) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_357).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_357);}
            ;}
          ;
          returnLabelX60Qh_359: ;}}
      returnLabelX60Qh_356: ;}}
  exc_0_sysvq0asl = X60QexitExc_62;
  return result_33;}
seq_0_Ibk2mnh_ask5c81m5 inPairs_0_braz3ue8c(openArray_0_Iud7g38_ans73xenm indices_9){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Ibk2mnh_ask5c81m5 result_35;
  {
    {
      (*(&result_35)).len_0 = IL64(0);
      (*(&result_35)).data_0 = NIM_NIL;
      returnLabelX60Qh_437: ;}}
  {
    {
      {
        {
          (*(&result_35)).len_0 = IL64(0);
          (*(&result_35)).data_0 = NIM_NIL;
          returnLabelX60Qh_450: ;}}
      {
        {
          result_35 = (seq_0_Ibk2mnh_ask5c81m5){
            .len_0 = IL64(0), .data_0 = NIM_NIL}
          ;
          returnLabelX60Qh_456: ;}}
      {
        NI64 X60QiiX60Qh_441 = IL64(0);
        NI64 X60QiiX60Qh_442;
        {
          {
            X60QiiX60Qh_442 = indices_9.len_0;
            returnLabelX60Qh_466: ;}}
        if  (X60QiiX60Qh_441 < X60QiiX60Qh_442) {
          while  (NIM_TRUE) {
            {
              Index_0_braz3ue8c* X60QiiX60Qh_443;
              {
                {
                  X60QiiX60Qh_443 = (&indices_9.a_0[X60QiiX60Qh_441]);
                  returnLabelX60Qh_470: ;}}
              {
                Index_0_braz3ue8c X60QiiX60Qh_444 = eQdupQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&(*X60QiiX60Qh_443)));
                X60QiiX60Qh_444.way_0 = IL64(1);
                Index_0_braz3ue8c X60QtmpX60Qh_445 = X60QiiX60Qh_444;
                {
                  Index_0_braz3ue8c elemX60Qh_472 = X60QtmpX60Qh_445;
                  {
                    NB8 fencedX60Qh_473;
                    {
                      {
                        fencedX60Qh_473 = NIM_FALSE;
                        returnLabelX60Qh_482: ;}}
                    NI64 LX60Qh_474 = (*(&result_35)).len_0;
                    {
                      NI64 X60QxX60Qh_475;
                      {
                        seq_0_Ibk2mnh_ask5c81m5 sX60Qh_483 = (*(&result_35));
                        {
                          if  ((!(sX60Qh_483.data_0 == NIM_NIL))) {
                            {
                              NI64 X60QxX60Qh_486 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_483.data_0)));
                              X60QxX60Qh_475 = X60QxX60Qh_486;}}
                          else {
                            {
                              X60QxX60Qh_475 = IL64(0);}}
                          ;
                          returnLabelX60Qh_487: ;}}
                      if  ((!(X60QxX60Qh_475 < ((NI64)(((NI64)(LX60Qh_474 * sizeof(Index_0_braz3ue8c))) + sizeof(Index_0_braz3ue8c)))))) {
                        goto X60QLX60Qh_477;}
                      ;
                      {
                        NB8 X60QxX60Qh_476;
                        {
                          {
                            NI64 X60QxX60Qh_491;
                            {
                              seq_0_Ibk2mnh_ask5c81m5 sX60Qh_498 = (*(&result_35));
                              {
                                if  ((!(sX60Qh_498.data_0 == NIM_NIL))) {
                                  {
                                    NI64 X60QxX60Qh_501 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_498.data_0)));
                                    X60QxX60Qh_491 = X60QxX60Qh_501;}}
                                else {
                                  {
                                    X60QxX60Qh_491 = IL64(0);}}
                                ;
                                returnLabelX60Qh_502: ;}}
                            NI64 oldCapX60Qh_492 = ((NI64)_Qlengc_sdiv64(X60QxX60Qh_491, sizeof(Index_0_braz3ue8c)));
                            NI64 newCapX60Qh_493 = recalcCap_0_sysvq0asl(oldCapX60Qh_492, IL64(1));
                            NI64 memSizeX60Qh_494;
                            {
                              {
                                NI64 X60QconstRefTempX60Qh_505;
                                LENGC_OVF_ = __builtin_mul_overflow(newCapX60Qh_493, sizeof(Index_0_braz3ue8c), &X60QconstRefTempX60Qh_505);
                                memSizeX60Qh_494 = X60QconstRefTempX60Qh_505;
                                if  (LENGC_OVF_) {
                                  goto XC2QXB4QctX60Qh_507;}
                                ;
                                XC2QXB4QczX60Qh_506: ;
                                if  ((!(((NI64)IL64(4611686018427387903)) < newCapX60Qh_493))) {
                                  goto XC2QXB4QceX60Qh_508;}
                                ;
                                XC2QXB4QctX60Qh_507: ;
                                {
                                  memSizeX60Qh_494 = ((NI64)IL64(9223372036854775807));}
                                XC2QXB4QceX60Qh_508: ;
                                returnLabelX60Qh_509: ;}}
                            void* X60QxX60Qh_495 = realloc_1_sysvq0asl(((void*)((void*)(*(&result_35)).data_0)), memSizeX60Qh_494);
                            Index_0_braz3ue8c* pX60Qh_496 = ((Index_0_braz3ue8c*)X60QxX60Qh_495);
                            if  (pX60Qh_496 == NIM_NIL) {
                              oomHandler_0_sysvq0asl(memSizeX60Qh_494);
                              X60QxX60Qh_476 = NIM_FALSE;}
                            else {
                              (*(&result_35)).data_0 = pX60Qh_496;
                              X60QxX60Qh_476 = NIM_TRUE;}
                            ;
                            returnLabelX60Qh_497: ;}}
                        if  (X60QxX60Qh_476) {
                          goto X60QLX60Qh_477;}
                        ;}
                      seqFenceExit_0_sysvq0asl(fencedX60Qh_473);
                      {
                        {
                          {
                            seq_0_I2o7qlg1_ans73xenm sX60Qh_512 = (*(&elemX60Qh_472)).by_0;
                            {
                              if  ((!(sX60Qh_512.data_0 == NIM_NIL))) {
                                {
                                  NI64 iX60Qh_513 = IL64(0);
                                  if  (iX60Qh_513 < sX60Qh_512.len_0) {
                                    while  (NIM_TRUE) {
                                      {
                                        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(sX60Qh_512.data_0[iX60Qh_513]);
                                        iX60Qh_513 = ((NI64)(iX60Qh_513 + IL64(1)));}
                                      if (!(iX60Qh_513 < sX60Qh_512.len_0)) break;}}
                                  ;
                                  XC2QXB4QlxX60Qh_514: ;
                                  NB8 fencedX60Qh_515 = seqFenceEnter_0_Ilzwzrs1_ans73xenm();
                                  dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_512.data_0)));
                                  seqFenceExit_0_sysvq0asl(fencedX60Qh_515);}}
                              ;
                              returnLabelX60Qh_516: ;}}
                          returnLabelX60Qh_511: ;}}}
                    goto X60QLX60Qh_479;
                    X60QLX60Qh_477: ;
                    {
                      (*(&result_35)).data_0[LX60Qh_474] = elemX60Qh_472;
                      NI64* X60QdesugarX60Qh_478 = (&(*(&result_35)).len_0);
                      (*X60QdesugarX60Qh_478) = ((NI64)((*X60QdesugarX60Qh_478) + IL64(1)));
                      seqFenceExit_0_sysvq0asl(fencedX60Qh_473);}
                    X60QLX60Qh_479: ;
                    returnLabelX60Qh_480: ;}}}
              X60QiiX60Qh_441 = ((NI64)(X60QiiX60Qh_441 + IL64(1)));}
            {
              {
                X60QiiX60Qh_442 = indices_9.len_0;
                returnLabelX60Qh_519: ;}}
            if (!(X60QiiX60Qh_441 < X60QiiX60Qh_442)) break;}}
        ;
        X60QiiX60Qh_446: ;}
      XC2QXB4QlxX60Qh_447: ;
      returnLabelX60Qh_448: ;}}
  return result_35;}
seq_0_Ibk2mnh_ask5c81m5 inBlock_0_braz3ue8c(openArray_0_Iud7g38_ans73xenm indices_10){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Ibk2mnh_ask5c81m5 result_36;
  {
    {
      (*(&result_36)).len_0 = IL64(0);
      (*(&result_36)).data_0 = NIM_NIL;
      returnLabelX60Qh_521: ;}}
  {
    {
      {
        {
          (*(&result_36)).len_0 = IL64(0);
          (*(&result_36)).data_0 = NIM_NIL;
          returnLabelX60Qh_534: ;}}
      {
        {
          result_36 = (seq_0_Ibk2mnh_ask5c81m5){
            .len_0 = IL64(0), .data_0 = NIM_NIL}
          ;
          returnLabelX60Qh_540: ;}}
      {
        NI64 X60QiiX60Qh_525 = IL64(0);
        NI64 X60QiiX60Qh_526;
        {
          {
            X60QiiX60Qh_526 = indices_10.len_0;
            returnLabelX60Qh_550: ;}}
        if  (X60QiiX60Qh_525 < X60QiiX60Qh_526) {
          while  (NIM_TRUE) {
            {
              Index_0_braz3ue8c* X60QiiX60Qh_527;
              {
                {
                  X60QiiX60Qh_527 = (&indices_10.a_0[X60QiiX60Qh_525]);
                  returnLabelX60Qh_554: ;}}
              {
                Index_0_braz3ue8c X60QiiX60Qh_528 = eQdupQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c((&(*X60QiiX60Qh_527)));
                X60QiiX60Qh_528.way_0 = IL64(2);
                Index_0_braz3ue8c X60QtmpX60Qh_529 = X60QiiX60Qh_528;
                {
                  Index_0_braz3ue8c elemX60Qh_556 = X60QtmpX60Qh_529;
                  {
                    NB8 fencedX60Qh_557;
                    {
                      {
                        fencedX60Qh_557 = NIM_FALSE;
                        returnLabelX60Qh_566: ;}}
                    NI64 LX60Qh_558 = (*(&result_36)).len_0;
                    {
                      NI64 X60QxX60Qh_559;
                      {
                        seq_0_Ibk2mnh_ask5c81m5 sX60Qh_567 = (*(&result_36));
                        {
                          if  ((!(sX60Qh_567.data_0 == NIM_NIL))) {
                            {
                              NI64 X60QxX60Qh_570 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_567.data_0)));
                              X60QxX60Qh_559 = X60QxX60Qh_570;}}
                          else {
                            {
                              X60QxX60Qh_559 = IL64(0);}}
                          ;
                          returnLabelX60Qh_571: ;}}
                      if  ((!(X60QxX60Qh_559 < ((NI64)(((NI64)(LX60Qh_558 * sizeof(Index_0_braz3ue8c))) + sizeof(Index_0_braz3ue8c)))))) {
                        goto X60QLX60Qh_561;}
                      ;
                      {
                        NB8 X60QxX60Qh_560;
                        {
                          {
                            NI64 X60QxX60Qh_575;
                            {
                              seq_0_Ibk2mnh_ask5c81m5 sX60Qh_582 = (*(&result_36));
                              {
                                if  ((!(sX60Qh_582.data_0 == NIM_NIL))) {
                                  {
                                    NI64 X60QxX60Qh_585 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_582.data_0)));
                                    X60QxX60Qh_575 = X60QxX60Qh_585;}}
                                else {
                                  {
                                    X60QxX60Qh_575 = IL64(0);}}
                                ;
                                returnLabelX60Qh_586: ;}}
                            NI64 oldCapX60Qh_576 = ((NI64)_Qlengc_sdiv64(X60QxX60Qh_575, sizeof(Index_0_braz3ue8c)));
                            NI64 newCapX60Qh_577 = recalcCap_0_sysvq0asl(oldCapX60Qh_576, IL64(1));
                            NI64 memSizeX60Qh_578;
                            {
                              {
                                NI64 X60QconstRefTempX60Qh_589;
                                LENGC_OVF_ = __builtin_mul_overflow(newCapX60Qh_577, sizeof(Index_0_braz3ue8c), &X60QconstRefTempX60Qh_589);
                                memSizeX60Qh_578 = X60QconstRefTempX60Qh_589;
                                if  (LENGC_OVF_) {
                                  goto XC2QXB4QctX60Qh_591;}
                                ;
                                XC2QXB4QczX60Qh_590: ;
                                if  ((!(((NI64)IL64(4611686018427387903)) < newCapX60Qh_577))) {
                                  goto XC2QXB4QceX60Qh_592;}
                                ;
                                XC2QXB4QctX60Qh_591: ;
                                {
                                  memSizeX60Qh_578 = ((NI64)IL64(9223372036854775807));}
                                XC2QXB4QceX60Qh_592: ;
                                returnLabelX60Qh_593: ;}}
                            void* X60QxX60Qh_579 = realloc_1_sysvq0asl(((void*)((void*)(*(&result_36)).data_0)), memSizeX60Qh_578);
                            Index_0_braz3ue8c* pX60Qh_580 = ((Index_0_braz3ue8c*)X60QxX60Qh_579);
                            if  (pX60Qh_580 == NIM_NIL) {
                              oomHandler_0_sysvq0asl(memSizeX60Qh_578);
                              X60QxX60Qh_560 = NIM_FALSE;}
                            else {
                              (*(&result_36)).data_0 = pX60Qh_580;
                              X60QxX60Qh_560 = NIM_TRUE;}
                            ;
                            returnLabelX60Qh_581: ;}}
                        if  (X60QxX60Qh_560) {
                          goto X60QLX60Qh_561;}
                        ;}
                      seqFenceExit_0_sysvq0asl(fencedX60Qh_557);
                      {
                        {
                          {
                            seq_0_I2o7qlg1_ans73xenm sX60Qh_596 = (*(&elemX60Qh_556)).by_0;
                            {
                              if  ((!(sX60Qh_596.data_0 == NIM_NIL))) {
                                {
                                  NI64 iX60Qh_597 = IL64(0);
                                  if  (iX60Qh_597 < sX60Qh_596.len_0) {
                                    while  (NIM_TRUE) {
                                      {
                                        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(sX60Qh_596.data_0[iX60Qh_597]);
                                        iX60Qh_597 = ((NI64)(iX60Qh_597 + IL64(1)));}
                                      if (!(iX60Qh_597 < sX60Qh_596.len_0)) break;}}
                                  ;
                                  XC2QXB4QlxX60Qh_598: ;
                                  NB8 fencedX60Qh_599 = seqFenceEnter_0_Ilzwzrs1_ans73xenm();
                                  dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_596.data_0)));
                                  seqFenceExit_0_sysvq0asl(fencedX60Qh_599);}}
                              ;
                              returnLabelX60Qh_600: ;}}
                          returnLabelX60Qh_595: ;}}}
                    goto X60QLX60Qh_563;
                    X60QLX60Qh_561: ;
                    {
                      (*(&result_36)).data_0[LX60Qh_558] = elemX60Qh_556;
                      NI64* X60QdesugarX60Qh_562 = (&(*(&result_36)).len_0);
                      (*X60QdesugarX60Qh_562) = ((NI64)((*X60QdesugarX60Qh_562) + IL64(1)));
                      seqFenceExit_0_sysvq0asl(fencedX60Qh_557);}
                    X60QLX60Qh_563: ;
                    returnLabelX60Qh_564: ;}}}
              X60QiiX60Qh_525 = ((NI64)(X60QiiX60Qh_525 + IL64(1)));}
            {
              {
                X60QiiX60Qh_526 = indices_10.len_0;
                returnLabelX60Qh_603: ;}}
            if (!(X60QiiX60Qh_525 < X60QiiX60Qh_526)) break;}}
        ;
        X60QiiX60Qh_530: ;}
      XC2QXB4QlxX60Qh_531: ;
      returnLabelX60Qh_532: ;}}
  return result_36;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm maskOver_0_braz3ue8c(Picked_0_braz3ue8c* p_4){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_37;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c((&result_37));
  result_37.fld_0 = IL64(0);
  seq_0_Iotb7mc_alg6wab0a s_18 = newSeqUninit_0_I7whkjh1X60Qbody_0_braz3ue8c(IL64(0));
  NI64 k_24 = IL64(0);
  if  (k_24 < (*p_4).at_0) {
    while  (NIM_TRUE) {
      {
        add_0_I8fahwb_ask5c81m5((&s_18), IL64(1));
        k_24 = ((NI64)(k_24 + IL64(1)));}
      if (!(k_24 < (*p_4).at_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_170 = getQ_8_I9q6vih1_ask5c81m5((&(*p_4).by_0), IL64(0));
  seq_0_Iotb7mc_alg6wab0a X60Qx_171 = shape_0_bachjlq201((*X60Qx_170));
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_172 = toOpenArray_1_I0f1kd4_ans73xenm((&X60Qx_171));
  {
    NI64 X60Qii_198 = IL64(0);
    NI64 X60Qii_199 = len_6_I1j98r6_ans73xenm(X60Qx_172);
    if  (X60Qii_198 < X60Qii_199) {
      while  (NIM_TRUE) {
        {
          NI64* X60Qii_200 = getQ_11_I07krrj1X60Qbody_0_braz3ue8c(X60Qx_172, X60Qii_198);
          {
            add_0_I8fahwb_ask5c81m5((&s_18), (*X60Qii_200));}
          X60Qii_198 = ((NI64)(X60Qii_198 + IL64(1)));}
        X60Qii_199 = len_6_I1j98r6_ans73xenm(X60Qx_172);
        if (!(X60Qii_198 < X60Qii_199)) break;}}
    ;
    X60Qii_201: ;}
  XC2QXB4Qlx_3: ;
  NI64 X60Qx_173 = len_3_I12oavy1_alg6wab0a(s_18);
  NI64 X60Qx_174 = ndim_0_funtz6gny((*p_4).part_0);
  if  (X60Qx_173 < X60Qx_174) {
    while  (NIM_TRUE) {
      {
        add_0_I8fahwb_ask5c81m5((&s_18), IL64(1));}
      X60Qx_173 = len_3_I12oavy1_alg6wab0a(s_18);
      X60Qx_174 = ndim_0_funtz6gny((*p_4).part_0);
      if (!(X60Qx_173 < X60Qx_174)) break;}}
  ;
  XC2QXB4Qlx_5: ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_175 = getQ_8_I9q6vih1_ask5c81m5((&(*p_4).by_0), IL64(0));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = reshape_1_bachjlq201((*X60Qx_175), s_18);
  if  (X60QcanRaise_0.fld_0) {
    result_37.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_63 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60QcanRaise_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_171);
    eQdestroy_1_Iez2nr5_alg6wab0a(s_18);
    exc_0_sysvq0asl = X60QexitExc_63;
    return result_37;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_48 = (&result_37.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c((*X60Qlhs_48));
  (*X60Qlhs_48) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_64 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60QcanRaise_0);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_171);
  eQdestroy_1_Iez2nr5_alg6wab0a(s_18);
  exc_0_sysvq0asl = X60QexitExc_64;
  return result_37;}
ErrorCode_0_sysvq0asl writePicked_0_braz3ue8c(Picked_0_braz3ue8c* p_5, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* value_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_177 = getQ_8_I9q6vih1_ask5c81m5((&(*p_5).by_0), IL64(0));
    NB8 X60Qx_178 = isMask_0_braz3ue8c((*X60Qx_177));
    if  ((!X60Qx_178)) {
      {
        goto X60QL_176;}}
    ;
    {
      NI64 X60Qx_179 = ndim_0_funtz6gny(value_0);
      if  ((!(X60Qx_179 == IL64(0)))) {
        {
          goto X60QL_176;}}
      ;}
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_180 = maskOver_0_braz3ue8c((&(*p_5)));
    if  (X60Qx_180.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_65 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60Qx_180);
      exc_0_sysvq0asl = X60QexitExc_65;
      return X60Qx_180.fld_0;}
    ;
    ErrorCode_0_sysvq0asl X60QcanRaise_0 = writeWhere_0_bachjlq201((*p_5).part_0, X60Qx_180.fld_1, value_0);
    if  (X60QcanRaise_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_66 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60Qx_180);
      exc_0_sysvq0asl = X60QexitExc_66;
      return X60QcanRaise_0;}
    ;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_67 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60Qx_180);
    exc_0_sysvq0asl = X60QexitExc_67;
    return IL64(0);}
  X60QL_176: ;
  Backend_0_dis5o5k5u1 X60Qx_181 = backend_1_bachjlq201((*p_5).part_0);
  NB8 X60Qx_182 = has_0_bachjlq201(X60Qx_181, IL64(1));
  if  ((!X60Qx_182)) {
    {
      Backend_0_dis5o5k5u1 X60Qx_183 = backend_1_bachjlq201((*p_5).part_0);
      string_0_sysvq0asl X60Qdc_27 = name_0_bachjlq201(X60Qx_183);
      NI64 X60Qx_184 = len_4_sysvq0asl(X60Qdc_27);
      string_0_sysvq0asl X60Qdc_28 = newStringOfCap_0_sysvq0asl(((NI64)(X60Qx_184 + IL64(123))));
      add_2_sysvq0asl((&X60Qdc_28), (string_0_sysvq0asl){
        .bytes_0 = 7161112773775619326ull, .more_0 = (&strlit_0_I11613069508154359972_braz3ue8c)}
      );
      add_2_sysvq0asl((&X60Qdc_28), X60Qdc_27);
      add_2_sysvq0asl((&X60Qdc_28), (string_0_sysvq0asl){
        .bytes_0 = 2338324143406326014ull, .more_0 = (&strlit_0_I1246438941386197903_braz3ue8c)}
      );
      add_2_sysvq0asl((&X60Qdc_28), (string_0_sysvq0asl){
        .bytes_0 = 8387227955628237566ull, .more_0 = (&strlit_0_I6928227720984598840_braz3ue8c)}
      );
      ErrorCode_0_sysvq0asl X60QcanRaise_1 = fail_0_faignbvsy1(X60Qdc_28);
      if  (X60QcanRaise_1) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_68 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        nimStrDestroy(X60Qdc_28);
        nimStrDestroy(X60Qdc_27);
        exc_0_sysvq0asl = X60QexitExc_68;
        return X60QcanRaise_1;}
      ;
      nimStrDestroy(X60Qdc_28);
      nimStrDestroy(X60Qdc_27);}}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm at_3 = places_0_braz3ue8c((&(*p_5)));
  if  (at_3.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_69 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(at_3);
    exc_0_sysvq0asl = X60QexitExc_69;
    return at_3.fld_0;}
  ;
  seq_0_Iotb7mc_alg6wab0a s_19 = shape_0_bachjlq201((*p_5).part_0);
  seq_0_Iotb7mc_alg6wab0a want_0 = newSeqUninit_0_I7whkjh1X60Qbody_0_braz3ue8c(IL64(0));
  NI64 k_25 = IL64(0);
  if  (k_25 < (*p_5).at_0) {
    while  (NIM_TRUE) {
      {
        NI64* X60Qx_185 = getQ_8_Ii9b88k_ans73xenm((&s_19), k_25);
        add_0_I8fahwb_ask5c81m5((&want_0), (*X60Qx_185));
        k_25 = ((NI64)(k_25 + IL64(1)));}
      if (!(k_25 < (*p_5).at_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_186 = getQ_8_I9q6vih1_ask5c81m5((&(*p_5).by_0), IL64(0));
  NB8 X60Qx_187 = isMask_0_braz3ue8c((*X60Qx_186));
  if  (X60Qx_187) {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_188 = countNonzero_0_funtz6gny(at_3.fld_1, NIM_FALSE);
      if  (X60Qx_188.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_70 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60Qx_188);
        eQdestroy_1_Iez2nr5_alg6wab0a(want_0);
        eQdestroy_1_Iez2nr5_alg6wab0a(s_19);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(at_3);
        exc_0_sysvq0asl = X60QexitExc_70;
        return X60Qx_188.fld_0;}
      ;
      X60Qt_0_IAarrayAiS64ZS0_braz3ue8c X60QconstRefTemp_0 = (X60Qt_0_IAarrayAiS64ZS0_braz3ue8c){
        .a = {
          }}
      ;
      openArray_0_Ij9i6zj_alg6wab0a X60Qx_189 = toOpenArray_0_I00u0s71_braz3ue8c((&X60QconstRefTemp_0));
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53calarX2e0X2escaaox7jj_bachjlq201 X60Qx_190 = item_0_bachjlq201(X60Qx_188.fld_1, X60Qx_189);
      if  (X60Qx_190.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_71 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60Qx_188);
        eQdestroy_1_Iez2nr5_alg6wab0a(want_0);
        eQdestroy_1_Iez2nr5_alg6wab0a(s_19);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(at_3);
        exc_0_sysvq0asl = X60QexitExc_71;
        return X60Qx_190.fld_0;}
      ;
      add_0_I8fahwb_ask5c81m5((&want_0), ((NI64)X60Qx_190.fld_1.i_0));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60Qx_188);}}
  else {
    {
      seq_0_Iotb7mc_alg6wab0a X60Qx_191 = shape_0_bachjlq201(at_3.fld_1);
      openArray_0_Ij9i6zj_alg6wab0a X60Qx_192 = toOpenArray_1_I0f1kd4_ans73xenm((&X60Qx_191));
      {
        NI64 X60Qii_202 = IL64(0);
        NI64 X60Qii_203 = len_6_I1j98r6_ans73xenm(X60Qx_192);
        if  (X60Qii_202 < X60Qii_203) {
          while  (NIM_TRUE) {
            {
              NI64* X60Qii_204 = getQ_11_I07krrj1X60Qbody_0_braz3ue8c(X60Qx_192, X60Qii_202);
              {
                add_0_I8fahwb_ask5c81m5((&want_0), (*X60Qii_204));}
              X60Qii_202 = ((NI64)(X60Qii_202 + IL64(1)));}
            X60Qii_203 = len_6_I1j98r6_ans73xenm(X60Qx_192);
            if (!(X60Qii_202 < X60Qii_203)) break;}}
        ;
        X60Qii_205: ;}
      XC2QXB4Qlx_3: ;
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_191);}}
  ;
  k_25 = ((NI64)((*p_5).at_0 + (*p_5).axes_0));
  NI64 X60Qx_193 = len_3_I12oavy1_alg6wab0a(s_19);
  if  (k_25 < X60Qx_193) {
    while  (NIM_TRUE) {
      {
        NI64* X60Qx_194 = getQ_8_Ii9b88k_ans73xenm((&s_19), k_25);
        add_0_I8fahwb_ask5c81m5((&want_0), (*X60Qx_194));
        k_25 = ((NI64)(k_25 + IL64(1)));}
      X60Qx_193 = len_3_I12oavy1_alg6wab0a(s_19);
      if (!(k_25 < X60Qx_193)) break;}}
  ;
  XC2QXB4Qlx_5: ;
  NB8 fits_0 = NIM_FALSE;
  seq_0_Iotb7mc_alg6wab0a X60Qx_195 = shape_0_bachjlq201(value_0);
  seq_0_Iotb7mc_alg6wab0a X60Qx_196 = shape_0_bachjlq201(value_0);
  seq_0_Iotb7mc_alg6wab0a X60Qx_197 = rowStrides_0_shahzjeb5(X60Qx_196);
  seq_0_Iotb7mc_alg6wab0a X60Qx_198 = broadcastStrides_0_shahzjeb5(X60Qx_195, X60Qx_197, want_0, (&fits_0));
  if  ((!fits_0)) {
    {
      string_0_sysvq0asl X60Qx_199;
      nimStrWasMoved((&X60Qx_199));
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_200 = getQ_8_I9q6vih1_ask5c81m5((&(*p_5).by_0), IL64(0));
      NB8 X60Qx_201 = isMask_0_braz3ue8c((*X60Qx_200));
      if  (X60Qx_201) {
        {
          NI64* X60Qx_202 = getQ_8_Ii9b88k_ans73xenm((&want_0), (*p_5).at_0);
          string_0_sysvq0asl X60Qdc_29 = dollarQ_6_Iubkifn_braz3ue8c((*X60Qx_202));
          NI64 X60Qx_203 = len_4_sysvq0asl(X60Qdc_29);
          string_0_sysvq0asl X60Qdc_30 = newStringOfCap_0_sysvq0asl(((NI64)(X60Qx_203 + IL64(18))));
          add_2_sysvq0asl((&X60Qdc_30), (string_0_sysvq0asl){
            .bytes_0 = 2336087694001594878ull, .more_0 = (&strlit_0_I9540211060480533340_braz3ue8c)}
          );
          add_2_sysvq0asl((&X60Qdc_30), X60Qdc_29);
          add_2_sysvq0asl((&X60Qdc_30), (string_0_sysvq0asl){
            .bytes_0 = 32481177427517446ull, .more_0 = NIM_NIL}
          );
          X60Qx_199 = X60Qdc_30;
          nimStrDestroy(X60Qdc_29);}}
      else {
        {
          X60Qx_199 = (string_0_sysvq0asl){
            .bytes_0 = 8317990321219204350ull, .more_0 = (&strlit_0_I5812133975942669632_braz3ue8c)}
          ;}}
      ;
      string_0_sysvq0asl X60Qdc_31 = X60Qx_199;
      nimStrWasMoved((&X60Qx_199));
      string_0_sysvq0asl X60Qdc_32 = shapeText_0_val65rcmq1(want_0);
      seq_0_Iotb7mc_alg6wab0a X60Qx_204 = shape_0_bachjlq201(value_0);
      string_0_sysvq0asl X60Qdc_33 = shapeText_0_val65rcmq1(X60Qx_204);
      NI64 X60Qx_205 = len_4_sysvq0asl(X60Qdc_31);
      NI64 X60Qx_206 = len_4_sysvq0asl(X60Qdc_32);
      NI64 X60Qx_207 = len_4_sysvq0asl(X60Qdc_33);
      string_0_sysvq0asl X60Qdc_34 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(((NI64)(X60Qx_205 + X60Qx_206)) + X60Qx_207)) + IL64(47))));
      add_2_sysvq0asl((&X60Qdc_34), X60Qdc_31);
      add_2_sysvq0asl((&X60Qdc_34), (string_0_sysvq0asl){
        .bytes_0 = 2338330706250309886ull, .more_0 = (&strlit_0_I14862990813465229031_braz3ue8c)}
      );
      add_2_sysvq0asl((&X60Qdc_34), X60Qdc_32);
      add_2_sysvq0asl((&X60Qdc_34), (string_0_sysvq0asl){
        .bytes_0 = 8367798532893060350ull, .more_0 = (&strlit_0_I5503986970393211197_braz3ue8c)}
      );
      add_2_sysvq0asl((&X60Qdc_34), X60Qdc_33);
      ErrorCode_0_sysvq0asl X60QcanRaise_2 = fail_0_faignbvsy1(X60Qdc_34);
      if  (X60QcanRaise_2) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_72 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        nimStrDestroy(X60Qdc_34);
        nimStrDestroy(X60Qdc_33);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_204);
        nimStrDestroy(X60Qdc_32);
        nimStrDestroy(X60Qdc_31);
        nimStrDestroy(X60Qx_199);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_198);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_197);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_196);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_195);
        eQdestroy_1_Iez2nr5_alg6wab0a(want_0);
        eQdestroy_1_Iez2nr5_alg6wab0a(s_19);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(at_3);
        exc_0_sysvq0asl = X60QexitExc_72;
        return X60QcanRaise_2;}
      ;
      nimStrDestroy(X60Qdc_34);
      nimStrDestroy(X60Qdc_33);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_204);
      nimStrDestroy(X60Qdc_32);
      nimStrDestroy(X60Qdc_31);
      nimStrDestroy(X60Qx_199);}}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_208 = broadcastTo_1_bachjlq201(value_0, want_0);
  if  (X60Qx_208.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_73 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60Qx_208);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_198);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_197);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_196);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_195);
    eQdestroy_1_Iez2nr5_alg6wab0a(want_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(s_19);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(at_3);
    exc_0_sysvq0asl = X60QexitExc_73;
    return X60Qx_208.fld_0;}
  ;
  ErrorCode_0_sysvq0asl X60QcanRaise_3 = scatter_0_bachjlq201((*p_5).part_0, at_3.fld_1, (*p_5).at_0, (*p_5).axes_0, X60Qx_208.fld_1);
  if  (X60QcanRaise_3) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_74 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60Qx_208);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_198);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_197);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_196);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_195);
    eQdestroy_1_Iez2nr5_alg6wab0a(want_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(s_19);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(at_3);
    exc_0_sysvq0asl = X60QexitExc_74;
    return X60QcanRaise_3;}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_75 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60Qx_208);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_198);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_197);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_196);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_195);
  eQdestroy_1_Iez2nr5_alg6wab0a(want_0);
  eQdestroy_1_Iez2nr5_alg6wab0a(s_19);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(at_3);
  exc_0_sysvq0asl = X60QexitExc_75;
  return IL64(0);}
ErrorCode_0_sysvq0asl assign_0_braz3ue8c(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_12, openArray_0_Iud7g38_ans73xenm indices_11, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* value_1){
  {
    DType_0_dtyez3dct1 X60Qx_210 = dtype_0_bachjlq201(value_1);
    DKind_0_dtyez3dct1 X60Qx_211 = kind_0_dtyez3dct1(X60Qx_210);
    if  ((!(X60Qx_211 == IL64(3)))) {
      {
        goto X60QL_209;}}
    ;
    {
      DType_0_dtyez3dct1 X60Qx_213 = dtype_0_bachjlq201(a_12);
      DKind_0_dtyez3dct1 X60Qx_214 = kind_0_dtyez3dct1(X60Qx_213);
      if  (X60Qx_214 == IL64(1)) {
        {
          goto X60QL_212;}}
      ;}
    {
      DType_0_dtyez3dct1 X60Qx_215 = dtype_0_bachjlq201(a_12);
      DKind_0_dtyez3dct1 X60Qx_216 = kind_0_dtyez3dct1(X60Qx_215);
      if  ((!(X60Qx_216 == IL64(2)))) {
        {
          goto X60QL_209;}}
      ;}
    X60QL_212: ;
    DType_0_dtyez3dct1 X60Qx_217 = dtype_0_bachjlq201(value_1);
    string_0_sysvq0asl X60Qdc_35 = name_0_dtyez3dct1(X60Qx_217);
    DType_0_dtyez3dct1 X60Qx_218 = dtype_0_bachjlq201(a_12);
    string_0_sysvq0asl X60Qdc_36 = name_0_dtyez3dct1(X60Qx_218);
    NI64 X60Qx_219 = len_4_sysvq0asl(X60Qdc_35);
    NI64 X60Qx_220 = len_4_sysvq0asl(X60Qdc_36);
    string_0_sysvq0asl X60Qdc_37 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qx_219 + X60Qx_220)) + IL64(89))));
    add_2_sysvq0asl((&X60Qdc_37), (string_0_sysvq0asl){
      .bytes_0 = 7453010382050981886ull, .more_0 = (&strlit_0_I17315126524248070429_braz3ue8c)}
    );
    add_2_sysvq0asl((&X60Qdc_37), X60Qdc_35);
    add_2_sysvq0asl((&X60Qdc_37), (string_0_sysvq0asl){
      .bytes_0 = 6998716366793023742ull, .more_0 = (&strlit_0_I14803565864370819106_braz3ue8c)}
    );
    add_2_sysvq0asl((&X60Qdc_37), X60Qdc_36);
    add_2_sysvq0asl((&X60Qdc_37), (string_0_sysvq0asl){
      .bytes_0 = 2334109758521811198ull, .more_0 = (&strlit_0_I5166777746981474550_braz3ue8c)}
    );
    ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qdc_37);
    if  (X60QcanRaise_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_76 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      nimStrDestroy(X60Qdc_37);
      nimStrDestroy(X60Qdc_36);
      nimStrDestroy(X60Qdc_35);
      exc_0_sysvq0asl = X60QexitExc_76;
      return X60QcanRaise_0;}
    ;
    nimStrDestroy(X60Qdc_37);
    nimStrDestroy(X60Qdc_36);
    nimStrDestroy(X60Qdc_35);}
  X60QL_209: ;
  DType_0_dtyez3dct1 X60Qx_221 = dtype_0_bachjlq201(a_12);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm given_0 = astype_0_bachjlq201(value_1, X60Qx_221, NIM_FALSE);
  if  (given_0.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_77 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(given_0);
    exc_0_sysvq0asl = X60QexitExc_77;
    return given_0.fld_0;}
  ;
  NB8 X60Qx_222 = picksItems_0_braz3ue8c(indices_11);
  if  (X60Qx_222) {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX50ickedX2e0X2ebraz3ue8c_braz3ue8c X60Qx_223 = picked_0_braz3ue8c(a_12, indices_11);
      if  (X60Qx_223.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_78 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX50ickedX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_223));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(given_0);
        exc_0_sysvq0asl = X60QexitExc_78;
        return X60Qx_223.fld_0;}
      ;
      ErrorCode_0_sysvq0asl X60QcanRaise_1 = writePicked_0_braz3ue8c((&X60Qx_223.fld_1), given_0.fld_1);
      if  (X60QcanRaise_1) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_79 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX50ickedX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_223));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(given_0);
        exc_0_sysvq0asl = X60QexitExc_79;
        return X60QcanRaise_1;}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX50ickedX2e0X2ebraz3ue8c_0_braz3ue8c((&X60Qx_223));}}
  else {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_224 = index_0_braz3ue8c(a_12, indices_11);
      if  (X60Qx_224.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_80 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60Qx_224);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(given_0);
        exc_0_sysvq0asl = X60QexitExc_80;
        return X60Qx_224.fld_0;}
      ;
      ErrorCode_0_sysvq0asl X60QcanRaise_2 = write_0_bachjlq201(X60Qx_224.fld_1, given_0.fld_1);
      if  (X60QcanRaise_2) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_81 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60Qx_224);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(given_0);
        exc_0_sysvq0asl = X60QexitExc_81;
        return X60QcanRaise_2;}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60Qx_224);}}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_82 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(given_0);
  exc_0_sysvq0asl = X60QexitExc_82;
  return IL64(0);}
ErrorCode_0_sysvq0asl assignWhere_0_braz3ue8c(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_13, openArray_0_Iud7g38_ans73xenm indices_12, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* value_2){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX50ickedX2e0X2ebraz3ue8c_braz3ue8c p_6 = picked_0_braz3ue8c(a_13, indices_12);
  if  (p_6.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_83 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          Picked_0_braz3ue8c* destX60Qh_606 = (&(*(&p_6)).fld_1);
          {
            {
              seq_0_I2o7qlg1_ans73xenm sX60Qh_608 = (*destX60Qh_606).by_0;
              {
                if  ((!(sX60Qh_608.data_0 == NIM_NIL))) {
                  {
                    NI64 iX60Qh_609 = IL64(0);
                    if  (iX60Qh_609 < sX60Qh_608.len_0) {
                      while  (NIM_TRUE) {
                        {
                          {
                            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_613 = sX60Qh_608.data_0[iX60Qh_609];
                            {
                              if  (destX60Qh_613) {
                                NB8 X60QxX60Qh_614 = arcDec_0_sysvq0asl((&(*destX60Qh_613).r_00));
                                if  (X60QxX60Qh_614) {
                                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_613).d_00);
                                  deallocFixed_0_sysvq0asl(destX60Qh_613);}
                                ;}
                              ;
                              returnLabelX60Qh_615: ;}}
                          iX60Qh_609 = ((NI64)(iX60Qh_609 + IL64(1)));}
                        if (!(iX60Qh_609 < sX60Qh_608.len_0)) break;}}
                    ;
                    XC2QXB4QlxX60Qh_610: ;
                    NB8 fencedX60Qh_611;
                    {
                      {
                        fencedX60Qh_611 = NIM_FALSE;
                        returnLabelX60Qh_617: ;}}
                    dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_608.data_0)));
                    seqFenceExit_0_sysvq0asl(fencedX60Qh_611);}}
                ;
                returnLabelX60Qh_612: ;}}
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_618 = (*destX60Qh_606).part_0;
              {
                if  (destX60Qh_618) {
                  NB8 X60QxX60Qh_619 = arcDec_0_sysvq0asl((&(*destX60Qh_618).r_00));
                  if  (X60QxX60Qh_619) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_618).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_618);}
                  ;}
                ;
                returnLabelX60Qh_620: ;}}
            returnLabelX60Qh_607: ;}}
        returnLabelX60Qh_605: ;}}
    exc_0_sysvq0asl = X60QexitExc_83;
    return p_6.fld_0;}
  ;
  {
    NI64 X60Qx_227;
    {
      {
        X60Qx_227 = p_6.fld_1.by_0.len_0;
        returnLabelX60Qh_623: ;}}
    if  ((!(X60Qx_227 == IL64(1)))) {
      {
        goto X60QL_226;}}
    ;
    {
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_228;
      {
        {
          X60Qx_228 = (&(*(&p_6.fld_1.by_0)).data_0[IL64(0)]);
          returnLabelX60Qh_627: ;}}
      NB8 X60Qx_229;
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* aX60Qh_628 = (*X60Qx_228);
        {
          DType_0_dtyez3dct1 X60QxX60Qh_630 = dtype_0_bachjlq201(aX60Qh_628);
          X60Qx_229 = (X60QxX60Qh_630 == IL64(0));
          returnLabelX60Qh_631: ;}}
      if  (X60Qx_229) {
        {
          goto X60QL_225;}}
      ;}
    X60QL_226: ;
    ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1((string_0_sysvq0asl){
      .bytes_0 = 6300086631344071166ull, .more_0 = (&strlit_0_I15726085547407459543_braz3ue8c)}
    );
    if  (X60QcanRaise_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_84 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      {
        {
          {
            Picked_0_braz3ue8c* destX60Qh_634 = (&(*(&p_6)).fld_1);
            {
              {
                seq_0_I2o7qlg1_ans73xenm sX60Qh_636 = (*destX60Qh_634).by_0;
                {
                  if  ((!(sX60Qh_636.data_0 == NIM_NIL))) {
                    {
                      NI64 iX60Qh_637 = IL64(0);
                      if  (iX60Qh_637 < sX60Qh_636.len_0) {
                        while  (NIM_TRUE) {
                          {
                            {
                              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_641 = sX60Qh_636.data_0[iX60Qh_637];
                              {
                                if  (destX60Qh_641) {
                                  NB8 X60QxX60Qh_642 = arcDec_0_sysvq0asl((&(*destX60Qh_641).r_00));
                                  if  (X60QxX60Qh_642) {
                                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_641).d_00);
                                    deallocFixed_0_sysvq0asl(destX60Qh_641);}
                                  ;}
                                ;
                                returnLabelX60Qh_643: ;}}
                            iX60Qh_637 = ((NI64)(iX60Qh_637 + IL64(1)));}
                          if (!(iX60Qh_637 < sX60Qh_636.len_0)) break;}}
                      ;
                      XC2QXB4QlxX60Qh_638: ;
                      NB8 fencedX60Qh_639;
                      {
                        {
                          fencedX60Qh_639 = NIM_FALSE;
                          returnLabelX60Qh_645: ;}}
                      dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_636.data_0)));
                      seqFenceExit_0_sysvq0asl(fencedX60Qh_639);}}
                  ;
                  returnLabelX60Qh_640: ;}}
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_646 = (*destX60Qh_634).part_0;
                {
                  if  (destX60Qh_646) {
                    NB8 X60QxX60Qh_647 = arcDec_0_sysvq0asl((&(*destX60Qh_646).r_00));
                    if  (X60QxX60Qh_647) {
                      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_646).d_00);
                      deallocFixed_0_sysvq0asl(destX60Qh_646);}
                    ;}
                  ;
                  returnLabelX60Qh_648: ;}}
              returnLabelX60Qh_635: ;}}
          returnLabelX60Qh_633: ;}}
      exc_0_sysvq0asl = X60QexitExc_84;
      return X60QcanRaise_0;}
    ;}
  X60QL_225: ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_230 = maskOver_0_braz3ue8c((&p_6.fld_1));
  if  (X60Qx_230.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_85 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_651 = X60Qx_230.fld_1;
          {
            if  (destX60Qh_651) {
              NB8 X60QxX60Qh_652 = arcDec_0_sysvq0asl((&(*destX60Qh_651).r_00));
              if  (X60QxX60Qh_652) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_651).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_651);}
              ;}
            ;
            returnLabelX60Qh_653: ;}}
        returnLabelX60Qh_650: ;}}
    {
      {
        {
          Picked_0_braz3ue8c* destX60Qh_656 = (&(*(&p_6)).fld_1);
          {
            {
              seq_0_I2o7qlg1_ans73xenm sX60Qh_658 = (*destX60Qh_656).by_0;
              {
                if  ((!(sX60Qh_658.data_0 == NIM_NIL))) {
                  {
                    NI64 iX60Qh_659 = IL64(0);
                    if  (iX60Qh_659 < sX60Qh_658.len_0) {
                      while  (NIM_TRUE) {
                        {
                          {
                            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_663 = sX60Qh_658.data_0[iX60Qh_659];
                            {
                              if  (destX60Qh_663) {
                                NB8 X60QxX60Qh_664 = arcDec_0_sysvq0asl((&(*destX60Qh_663).r_00));
                                if  (X60QxX60Qh_664) {
                                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_663).d_00);
                                  deallocFixed_0_sysvq0asl(destX60Qh_663);}
                                ;}
                              ;
                              returnLabelX60Qh_665: ;}}
                          iX60Qh_659 = ((NI64)(iX60Qh_659 + IL64(1)));}
                        if (!(iX60Qh_659 < sX60Qh_658.len_0)) break;}}
                    ;
                    XC2QXB4QlxX60Qh_660: ;
                    NB8 fencedX60Qh_661;
                    {
                      {
                        fencedX60Qh_661 = NIM_FALSE;
                        returnLabelX60Qh_667: ;}}
                    dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_658.data_0)));
                    seqFenceExit_0_sysvq0asl(fencedX60Qh_661);}}
                ;
                returnLabelX60Qh_662: ;}}
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_668 = (*destX60Qh_656).part_0;
              {
                if  (destX60Qh_668) {
                  NB8 X60QxX60Qh_669 = arcDec_0_sysvq0asl((&(*destX60Qh_668).r_00));
                  if  (X60QxX60Qh_669) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_668).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_668);}
                  ;}
                ;
                returnLabelX60Qh_670: ;}}
            returnLabelX60Qh_657: ;}}
        returnLabelX60Qh_655: ;}}
    exc_0_sysvq0asl = X60QexitExc_85;
    return X60Qx_230.fld_0;}
  ;
  DType_0_dtyez3dct1 X60Qx_231 = dtype_0_bachjlq201(a_13);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_232 = astype_0_bachjlq201(value_2, X60Qx_231, NIM_FALSE);
  if  (X60Qx_232.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_86 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_673 = X60Qx_232.fld_1;
          {
            if  (destX60Qh_673) {
              NB8 X60QxX60Qh_674 = arcDec_0_sysvq0asl((&(*destX60Qh_673).r_00));
              if  (X60QxX60Qh_674) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_673).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_673);}
              ;}
            ;
            returnLabelX60Qh_675: ;}}
        returnLabelX60Qh_672: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_678 = X60Qx_230.fld_1;
          {
            if  (destX60Qh_678) {
              NB8 X60QxX60Qh_679 = arcDec_0_sysvq0asl((&(*destX60Qh_678).r_00));
              if  (X60QxX60Qh_679) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_678).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_678);}
              ;}
            ;
            returnLabelX60Qh_680: ;}}
        returnLabelX60Qh_677: ;}}
    {
      {
        {
          Picked_0_braz3ue8c* destX60Qh_683 = (&(*(&p_6)).fld_1);
          {
            {
              seq_0_I2o7qlg1_ans73xenm sX60Qh_685 = (*destX60Qh_683).by_0;
              {
                if  ((!(sX60Qh_685.data_0 == NIM_NIL))) {
                  {
                    NI64 iX60Qh_686 = IL64(0);
                    if  (iX60Qh_686 < sX60Qh_685.len_0) {
                      while  (NIM_TRUE) {
                        {
                          {
                            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_690 = sX60Qh_685.data_0[iX60Qh_686];
                            {
                              if  (destX60Qh_690) {
                                NB8 X60QxX60Qh_691 = arcDec_0_sysvq0asl((&(*destX60Qh_690).r_00));
                                if  (X60QxX60Qh_691) {
                                  eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_690).d_00);
                                  deallocFixed_0_sysvq0asl(destX60Qh_690);}
                                ;}
                              ;
                              returnLabelX60Qh_692: ;}}
                          iX60Qh_686 = ((NI64)(iX60Qh_686 + IL64(1)));}
                        if (!(iX60Qh_686 < sX60Qh_685.len_0)) break;}}
                    ;
                    XC2QXB4QlxX60Qh_687: ;
                    NB8 fencedX60Qh_688;
                    {
                      {
                        fencedX60Qh_688 = NIM_FALSE;
                        returnLabelX60Qh_694: ;}}
                    dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_685.data_0)));
                    seqFenceExit_0_sysvq0asl(fencedX60Qh_688);}}
                ;
                returnLabelX60Qh_689: ;}}
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_695 = (*destX60Qh_683).part_0;
              {
                if  (destX60Qh_695) {
                  NB8 X60QxX60Qh_696 = arcDec_0_sysvq0asl((&(*destX60Qh_695).r_00));
                  if  (X60QxX60Qh_696) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_695).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_695);}
                  ;}
                ;
                returnLabelX60Qh_697: ;}}
            returnLabelX60Qh_684: ;}}
        returnLabelX60Qh_682: ;}}
    exc_0_sysvq0asl = X60QexitExc_86;
    return X60Qx_232.fld_0;}
  ;
  ErrorCode_0_sysvq0asl X60QcanRaise_1 = writeWhere_0_bachjlq201(p_6.fld_1.part_0, X60Qx_230.fld_1, X60Qx_232.fld_1);
  if  (X60QcanRaise_1) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_87 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_700 = X60Qx_232.fld_1;
          {
            if  (destX60Qh_700) {
              NB8 X60QxX60Qh_701 = arcDec_0_sysvq0asl((&(*destX60Qh_700).r_00));
              if  (X60QxX60Qh_701) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_700).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_700);}
              ;}
            ;
            returnLabelX60Qh_702: ;}}
        returnLabelX60Qh_699: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_705 = X60Qx_230.fld_1;
          {
            if  (destX60Qh_705) {
              NB8 X60QxX60Qh_706 = arcDec_0_sysvq0asl((&(*destX60Qh_705).r_00));
              if  (X60QxX60Qh_706) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_705).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_705);}
              ;}
            ;
            returnLabelX60Qh_707: ;}}
        returnLabelX60Qh_704: ;}}
    {
      {
        eQdestroyQ_SX50ickedX2e0X2ebraz3ue8c_0_braz3ue8c((&(*(&p_6)).fld_1));
        returnLabelX60Qh_709: ;}}
    exc_0_sysvq0asl = X60QexitExc_87;
    return X60QcanRaise_1;}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_88 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60Qx_232.fld_1);
      returnLabelX60Qh_711: ;}}
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60Qx_230);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX50ickedX2e0X2ebraz3ue8c_0_braz3ue8c((&p_6));
  exc_0_sysvq0asl = X60QexitExc_88;
  return IL64(0);}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm single_0_braz3ue8c(Scalar_0_scaaox7jj* value_3, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_14){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_39;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c((&result_39));
  result_39.fld_0 = IL64(0);
  DType_0_dtyez3dct1 X60Qx_233 = dtype_0_bachjlq201(a_14);
  seq_0_Iotb7mc_alg6wab0a X60Qx_234 = newSeqUninit_0_I7whkjh1X60Qbody_0_braz3ue8c(IL64(0));
  DType_0_dtyez3dct1 X60Qx_235 = dtype_0_bachjlq201(a_14);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53calarX2e0X2escaaox7jj_bachjlq201 X60Qx_236 = fit_0_scaaox7jj((&(*value_3)), X60Qx_235);
  if  (X60Qx_236.fld_0) {
    result_39.fld_0 = X60Qx_236.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_89 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_234);
    exc_0_sysvq0asl = X60QexitExc_89;
    return result_39;}
  ;
  Backend_0_dis5o5k5u1 X60Qx_237 = backend_1_bachjlq201(a_14);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = filled_0_bachjlq201(X60Qx_233, X60Qx_234, (&X60Qx_236.fld_1), X60Qx_237);
  if  (X60QcanRaise_0.fld_0) {
    result_39.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_90 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60QcanRaise_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_234);
    exc_0_sysvq0asl = X60QexitExc_90;
    return result_39;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_49 = (&result_39.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c((*X60Qlhs_49));
  (*X60Qlhs_49) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_91 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60QcanRaise_0);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_234);
  exc_0_sysvq0asl = X60QexitExc_91;
  return result_39;}
ErrorCode_0_sysvq0asl assign_1_braz3ue8c(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_15, openArray_0_Iud7g38_ans73xenm indices_13, NF64 value_4){
  Scalar_0_scaaox7jj X60Qx_238 = scalar_0_scaaox7jj(value_4, IL64(10));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_239 = single_0_braz3ue8c((&X60Qx_238), a_15);
  if  (X60Qx_239.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_92 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_714 = X60Qx_239.fld_1;
          {
            if  (destX60Qh_714) {
              NB8 X60QxX60Qh_715 = arcDec_0_sysvq0asl((&(*destX60Qh_714).r_00));
              if  (X60QxX60Qh_715) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_714).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_714);}
              ;}
            ;
            returnLabelX60Qh_716: ;}}
        returnLabelX60Qh_713: ;}}
    exc_0_sysvq0asl = X60QexitExc_92;
    return X60Qx_239.fld_0;}
  ;
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = assign_0_braz3ue8c(a_15, indices_13, X60Qx_239.fld_1);
  if  (X60QcanRaise_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_93 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_719 = X60Qx_239.fld_1;
          {
            if  (destX60Qh_719) {
              NB8 X60QxX60Qh_720 = arcDec_0_sysvq0asl((&(*destX60Qh_719).r_00));
              if  (X60QxX60Qh_720) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_719).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_719);}
              ;}
            ;
            returnLabelX60Qh_721: ;}}
        returnLabelX60Qh_718: ;}}
    exc_0_sysvq0asl = X60QexitExc_93;
    return X60QcanRaise_0;}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_94 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_724 = X60Qx_239.fld_1;
        {
          if  (destX60Qh_724) {
            NB8 X60QxX60Qh_725 = arcDec_0_sysvq0asl((&(*destX60Qh_724).r_00));
            if  (X60QxX60Qh_725) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_724).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_724);}
            ;}
          ;
          returnLabelX60Qh_726: ;}}
      returnLabelX60Qh_723: ;}}
  exc_0_sysvq0asl = X60QexitExc_94;
  return IL64(0);}
ErrorCode_0_sysvq0asl assign_2_braz3ue8c(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_16, openArray_0_Iud7g38_ans73xenm indices_14, NI64 value_5){
  Scalar_0_scaaox7jj X60Qx_240 = scalar_1_scaaox7jj(value_5, IL64(4));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_241 = single_0_braz3ue8c((&X60Qx_240), a_16);
  if  (X60Qx_241.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_95 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_729 = X60Qx_241.fld_1;
          {
            if  (destX60Qh_729) {
              NB8 X60QxX60Qh_730 = arcDec_0_sysvq0asl((&(*destX60Qh_729).r_00));
              if  (X60QxX60Qh_730) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_729).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_729);}
              ;}
            ;
            returnLabelX60Qh_731: ;}}
        returnLabelX60Qh_728: ;}}
    exc_0_sysvq0asl = X60QexitExc_95;
    return X60Qx_241.fld_0;}
  ;
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = assign_0_braz3ue8c(a_16, indices_14, X60Qx_241.fld_1);
  if  (X60QcanRaise_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_96 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_734 = X60Qx_241.fld_1;
          {
            if  (destX60Qh_734) {
              NB8 X60QxX60Qh_735 = arcDec_0_sysvq0asl((&(*destX60Qh_734).r_00));
              if  (X60QxX60Qh_735) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_734).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_734);}
              ;}
            ;
            returnLabelX60Qh_736: ;}}
        returnLabelX60Qh_733: ;}}
    exc_0_sysvq0asl = X60QexitExc_96;
    return X60QcanRaise_0;}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_97 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_739 = X60Qx_241.fld_1;
        {
          if  (destX60Qh_739) {
            NB8 X60QxX60Qh_740 = arcDec_0_sysvq0asl((&(*destX60Qh_739).r_00));
            if  (X60QxX60Qh_740) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_739).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_739);}
            ;}
          ;
          returnLabelX60Qh_741: ;}}
      returnLabelX60Qh_738: ;}}
  exc_0_sysvq0asl = X60QexitExc_97;
  return IL64(0);}
ErrorCode_0_sysvq0asl assign_3_braz3ue8c(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_17, openArray_0_Iud7g38_ans73xenm indices_15, Complex_0_Ilfacl51_ask5c81m5 value_6){
  Scalar_0_scaaox7jj X60Qx_242 = scalar_3_scaaox7jj(value_6, IL64(12));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_243 = single_0_braz3ue8c((&X60Qx_242), a_17);
  if  (X60Qx_243.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_98 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_744 = X60Qx_243.fld_1;
          {
            if  (destX60Qh_744) {
              NB8 X60QxX60Qh_745 = arcDec_0_sysvq0asl((&(*destX60Qh_744).r_00));
              if  (X60QxX60Qh_745) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_744).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_744);}
              ;}
            ;
            returnLabelX60Qh_746: ;}}
        returnLabelX60Qh_743: ;}}
    exc_0_sysvq0asl = X60QexitExc_98;
    return X60Qx_243.fld_0;}
  ;
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = assign_0_braz3ue8c(a_17, indices_15, X60Qx_243.fld_1);
  if  (X60QcanRaise_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_99 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_749 = X60Qx_243.fld_1;
          {
            if  (destX60Qh_749) {
              NB8 X60QxX60Qh_750 = arcDec_0_sysvq0asl((&(*destX60Qh_749).r_00));
              if  (X60QxX60Qh_750) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_749).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_749);}
              ;}
            ;
            returnLabelX60Qh_751: ;}}
        returnLabelX60Qh_748: ;}}
    exc_0_sysvq0asl = X60QexitExc_99;
    return X60QcanRaise_0;}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_100 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_754 = X60Qx_243.fld_1;
        {
          if  (destX60Qh_754) {
            NB8 X60QxX60Qh_755 = arcDec_0_sysvq0asl((&(*destX60Qh_754).r_00));
            if  (X60QxX60Qh_755) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_754).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_754);}
            ;}
          ;
          returnLabelX60Qh_756: ;}}
      returnLabelX60Qh_753: ;}}
  exc_0_sysvq0asl = X60QexitExc_100;
  return IL64(0);}
ErrorCode_0_sysvq0asl assign_4_braz3ue8c(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_18, openArray_0_Iud7g38_ans73xenm indices_16, NB8 value_7){
  Scalar_0_scaaox7jj X60Qx_244 = scalar_2_scaaox7jj(value_7);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_245 = single_0_braz3ue8c((&X60Qx_244), a_18);
  if  (X60Qx_245.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_101 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_759 = X60Qx_245.fld_1;
          {
            if  (destX60Qh_759) {
              NB8 X60QxX60Qh_760 = arcDec_0_sysvq0asl((&(*destX60Qh_759).r_00));
              if  (X60QxX60Qh_760) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_759).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_759);}
              ;}
            ;
            returnLabelX60Qh_761: ;}}
        returnLabelX60Qh_758: ;}}
    exc_0_sysvq0asl = X60QexitExc_101;
    return X60Qx_245.fld_0;}
  ;
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = assign_0_braz3ue8c(a_18, indices_16, X60Qx_245.fld_1);
  if  (X60QcanRaise_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_102 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_764 = X60Qx_245.fld_1;
          {
            if  (destX60Qh_764) {
              NB8 X60QxX60Qh_765 = arcDec_0_sysvq0asl((&(*destX60Qh_764).r_00));
              if  (X60QxX60Qh_765) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_764).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_764);}
              ;}
            ;
            returnLabelX60Qh_766: ;}}
        returnLabelX60Qh_763: ;}}
    exc_0_sysvq0asl = X60QexitExc_102;
    return X60QcanRaise_0;}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_103 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_769 = X60Qx_245.fld_1;
        {
          if  (destX60Qh_769) {
            NB8 X60QxX60Qh_770 = arcDec_0_sysvq0asl((&(*destX60Qh_769).r_00));
            if  (X60QxX60Qh_770) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_769).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_769);}
            ;}
          ;
          returnLabelX60Qh_771: ;}}
      returnLabelX60Qh_768: ;}}
  exc_0_sysvq0asl = X60QexitExc_103;
  return IL64(0);}
static inline seq_0_I2o7qlg1_ans73xenm newSeqUninit_0_I0qr8ziX60Qbody_0_braz3ue8c(NI64 sizeX60Qb_3){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_I2o7qlg1_ans73xenm result_40;
  if  (sizeX60Qb_3 == IL64(0)) {
    result_40 = (seq_0_I2o7qlg1_ans73xenm){
      .len_0 = sizeX60Qb_3, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_0;
    {
      {
        NI64 X60QconstRefTempX60Qh_774;
        LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qb_3, sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*), &X60QconstRefTempX60Qh_774);
        memSize_0 = X60QconstRefTempX60Qh_774;
        if  (LENGC_OVF_) {
          goto XC2QXB4QctX60Qh_776;}
        ;
        XC2QXB4QczX60Qh_775: ;
        if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qb_3))) {
          goto XC2QXB4QceX60Qh_777;}
        ;
        XC2QXB4QctX60Qh_776: ;
        {
          memSize_0 = ((NI64)IL64(9223372036854775807));}
        XC2QXB4QceX60Qh_777: ;
        returnLabelX60Qh_778: ;}}
    void* X60Qx_246 = alloc_1_sysvq0asl(memSize_0);
    result_40 = (seq_0_I2o7qlg1_ans73xenm){
      .len_0 = sizeX60Qb_3, .data_0 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm**)X60Qx_246)}
    ;
    if  ((!(result_40.data_0 == NIM_NIL))) {
      string_0_sysvq0asl X60Qx_247 = (string_0_sysvq0asl){
        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
      ;}
    else {
      result_40.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_0);}
    ;}
  ;
  return result_40;}
seq_0_I2o7qlg1_ans73xenm atQ_0_Ivxdlj81_braz3ue8c(X60Qt_0_IAarrayArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1ZS1_braz3ue8c a_43){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_I2o7qlg1_ans73xenm result_41;
  {
    NI64 sizeX60QbX60Qh_792 = ((NI64)(((NI64)(((NI64)((NI64)IL64(0))) - ((NI64)((NI64)IL64(0))))) + IL64(1)));
    {
      if  (sizeX60QbX60Qh_792 == IL64(0)) {
        result_41 = (seq_0_I2o7qlg1_ans73xenm){
          .len_0 = sizeX60QbX60Qh_792, .data_0 = NIM_NIL}
        ;}
      else {
        NI64 memSizeX60Qh_794;
        {
          {
            NI64 X60QconstRefTempX60Qh_800;
            LENGC_OVF_ = __builtin_mul_overflow(sizeX60QbX60Qh_792, sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*), &X60QconstRefTempX60Qh_800);
            memSizeX60Qh_794 = X60QconstRefTempX60Qh_800;
            if  (LENGC_OVF_) {
              goto XC2QXB4QctX60Qh_802;}
            ;
            XC2QXB4QczX60Qh_801: ;
            if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60QbX60Qh_792))) {
              goto XC2QXB4QceX60Qh_803;}
            ;
            XC2QXB4QctX60Qh_802: ;
            {
              memSizeX60Qh_794 = ((NI64)IL64(9223372036854775807));}
            XC2QXB4QceX60Qh_803: ;
            returnLabelX60Qh_804: ;}}
        void* X60QxX60Qh_795 = alloc_1_sysvq0asl(memSizeX60Qh_794);
        result_41 = (seq_0_I2o7qlg1_ans73xenm){
          .len_0 = sizeX60QbX60Qh_792, .data_0 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm**)X60QxX60Qh_795)}
        ;
        if  ((!(result_41.data_0 == NIM_NIL))) {
          string_0_sysvq0asl X60QxX60Qh_796 = (string_0_sysvq0asl){
            .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
          ;}
        else {
          result_41.len_0 = IL64(0);
          oomHandler_0_sysvq0asl(memSizeX60Qh_794);}
        ;}
      ;
      returnLabelX60Qh_797: ;}}
  if  ((!(result_41.data_0 == NIM_NIL))) {
    NI64 i_41 = IL64(0);
    if  (i_41 < ((NI64)(((NI64)(((NI64)((NI64)IL64(0))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))) {
      while  (NIM_TRUE) {
        result_41.data_0[i_41] = a_43.a[((NI)((NI64)(i_41 + ((NI64)((NI64)IL64(0))))))];
        i_41 = ((NI64)(i_41 + IL64(1)));
        if (!(i_41 < ((NI64)(((NI64)(((NI64)((NI64)IL64(0))) - ((NI64)((NI64)IL64(0))))) + IL64(1))))) break;}}
    ;
    XC2QXB4Qlx_1: ;}
  else {
    {
      {
        NI idxX60Qh_806 = IL64(0);
        if  (idxX60Qh_806 < IL64(1)) {
          while  (NIM_TRUE) {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_809 = a_43.a[idxX60Qh_806];
              {
                if  (destX60Qh_809) {
                  NB8 X60QxX60Qh_810 = arcDec_0_sysvq0asl((&(*destX60Qh_809).r_00));
                  if  (X60QxX60Qh_810) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_809).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_809);}
                  ;}
                ;
                returnLabelX60Qh_811: ;}}
            idxX60Qh_806 = ((NI)(idxX60Qh_806 + IL64(1)));
            if (!(idxX60Qh_806 < IL64(1))) break;}}
        ;
        XC2QXB4QlxX60Qh_807: ;
        returnLabelX60Qh_808: ;}}}
  ;
  return result_41;}
static inline seq_0_Iotb7mc_alg6wab0a newSeqUninit_0_I7whkjh1X60Qbody_0_braz3ue8c(NI64 sizeX60Qb_5){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Iotb7mc_alg6wab0a result_42;
  if  (sizeX60Qb_5 == IL64(0)) {
    result_42 = (seq_0_Iotb7mc_alg6wab0a){
      .len_0 = sizeX60Qb_5, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_1;
    {
      {
        NI64 X60QconstRefTempX60Qh_814;
        LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qb_5, sizeof(NI64), &X60QconstRefTempX60Qh_814);
        memSize_1 = X60QconstRefTempX60Qh_814;
        if  (LENGC_OVF_) {
          goto XC2QXB4QctX60Qh_816;}
        ;
        XC2QXB4QczX60Qh_815: ;
        if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qb_5))) {
          goto XC2QXB4QceX60Qh_817;}
        ;
        XC2QXB4QctX60Qh_816: ;
        {
          memSize_1 = ((NI64)IL64(9223372036854775807));}
        XC2QXB4QceX60Qh_817: ;
        returnLabelX60Qh_818: ;}}
    void* X60Qx_248 = alloc_1_sysvq0asl(memSize_1);
    result_42 = (seq_0_Iotb7mc_alg6wab0a){
      .len_0 = sizeX60Qb_5, .data_0 = ((NI64*)X60Qx_248)}
    ;
    if  ((!(result_42.data_0 == NIM_NIL))) {
      string_0_sysvq0asl X60Qx_249 = (string_0_sysvq0asl){
        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
      ;}
    else {
      result_42.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_1);}
    ;}
  ;
  return result_42;}
string_0_sysvq0asl dollarQ_6_Iubkifn_braz3ue8c(NI64 x_9){
  string_0_sysvq0asl result_51;
  nimStrWasMoved((&result_51));
  result_51 = (string_0_sysvq0asl){
    .bytes_0 = 0ull, .more_0 = NIM_NIL}
  ;
  addInt_0_sysvq0asl((&result_51), x_9);
  return result_51;}
static inline NI64* getQ_8_Ii9b88kX60Qbody_0_braz3ue8c(seq_0_Iotb7mc_alg6wab0a* sX60Qb_25, NI64 iX60Qb_44){
  NI64* result_52;
  result_52 = (&(*sX60Qb_25).data_0[iX60Qb_44]);
  return result_52;}
static inline seq_0_Ibk2mnh_ask5c81m5 newSeqUninit_0_Ibdmzd91X60Qbody_0_braz3ue8c(NI64 sizeX60Qb_7){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Ibk2mnh_ask5c81m5 result_53;
  if  (sizeX60Qb_7 == IL64(0)) {
    result_53 = (seq_0_Ibk2mnh_ask5c81m5){
      .len_0 = sizeX60Qb_7, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_2;
    {
      {
        NI64 X60QconstRefTempX60Qh_960;
        LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qb_7, sizeof(Index_0_braz3ue8c), &X60QconstRefTempX60Qh_960);
        memSize_2 = X60QconstRefTempX60Qh_960;
        if  (LENGC_OVF_) {
          goto XC2QXB4QctX60Qh_962;}
        ;
        XC2QXB4QczX60Qh_961: ;
        if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qb_7))) {
          goto XC2QXB4QceX60Qh_963;}
        ;
        XC2QXB4QctX60Qh_962: ;
        {
          memSize_2 = ((NI64)IL64(9223372036854775807));}
        XC2QXB4QceX60Qh_963: ;
        returnLabelX60Qh_964: ;}}
    void* X60Qx_261 = alloc_1_sysvq0asl(memSize_2);
    result_53 = (seq_0_Ibk2mnh_ask5c81m5){
      .len_0 = sizeX60Qb_7, .data_0 = ((Index_0_braz3ue8c*)X60Qx_261)}
    ;
    if  ((!(result_53.data_0 == NIM_NIL))) {
      string_0_sysvq0asl X60Qx_262 = (string_0_sysvq0asl){
        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
      ;}
    else {
      result_53.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_2);}
    ;}
  ;
  return result_53;}
static inline X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** getQ_8_I9q6vih1X60Qbody_0_braz3ue8c(seq_0_I2o7qlg1_ans73xenm* sX60Qb_26, NI64 iX60Qb_45){
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** result_54;
  result_54 = (&(*sX60Qb_26).data_0[iX60Qb_45]);
  return result_54;}
static inline void add_0_Iziluo9_braz3ue8c(seq_0_Ibk2mnh_ask5c81m5* s_27, Index_0_braz3ue8c elem_4){
  NB8 LENGC_OVF_ = NIM_FALSE;
  NB8 fenced_1;
  {
    {
      fenced_1 = NIM_FALSE;
      returnLabelX60Qh_983: ;}}
  NI64 L_1 = (*s_27).len_0;
  {
    NI64 X60Qx_265;
    {
      seq_0_Ibk2mnh_ask5c81m5 sX60Qh_984 = (*s_27);
      {
        if  ((!(sX60Qh_984.data_0 == NIM_NIL))) {
          {
            NI64 X60QxX60Qh_987 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_984.data_0)));
            X60Qx_265 = X60QxX60Qh_987;}}
        else {
          {
            X60Qx_265 = IL64(0);}}
        ;
        returnLabelX60Qh_988: ;}}
    if  ((!(X60Qx_265 < ((NI64)(((NI64)(L_1 * sizeof(Index_0_braz3ue8c))) + sizeof(Index_0_braz3ue8c)))))) {
      goto X60QL_264;}
    ;
    {
      NB8 X60Qx_266;
      {
        {
          NI64 X60QxX60Qh_992;
          {
            seq_0_Ibk2mnh_ask5c81m5 sX60Qh_999 = (*s_27);
            {
              if  ((!(sX60Qh_999.data_0 == NIM_NIL))) {
                {
                  NI64 X60QxX60Qh_1002 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_999.data_0)));
                  X60QxX60Qh_992 = X60QxX60Qh_1002;}}
              else {
                {
                  X60QxX60Qh_992 = IL64(0);}}
              ;
              returnLabelX60Qh_1003: ;}}
          NI64 oldCapX60Qh_993 = ((NI64)_Qlengc_sdiv64(X60QxX60Qh_992, sizeof(Index_0_braz3ue8c)));
          NI64 newCapX60Qh_994 = recalcCap_0_sysvq0asl(oldCapX60Qh_993, IL64(1));
          NI64 memSizeX60Qh_995;
          {
            {
              NI64 X60QconstRefTempX60Qh_1006;
              LENGC_OVF_ = __builtin_mul_overflow(newCapX60Qh_994, sizeof(Index_0_braz3ue8c), &X60QconstRefTempX60Qh_1006);
              memSizeX60Qh_995 = X60QconstRefTempX60Qh_1006;
              if  (LENGC_OVF_) {
                goto XC2QXB4QctX60Qh_1008;}
              ;
              XC2QXB4QczX60Qh_1007: ;
              if  ((!(((NI64)IL64(4611686018427387903)) < newCapX60Qh_994))) {
                goto XC2QXB4QceX60Qh_1009;}
              ;
              XC2QXB4QctX60Qh_1008: ;
              {
                memSizeX60Qh_995 = ((NI64)IL64(9223372036854775807));}
              XC2QXB4QceX60Qh_1009: ;
              returnLabelX60Qh_1010: ;}}
          void* X60QxX60Qh_996 = realloc_1_sysvq0asl(((void*)((void*)(*s_27).data_0)), memSizeX60Qh_995);
          Index_0_braz3ue8c* pX60Qh_997 = ((Index_0_braz3ue8c*)X60QxX60Qh_996);
          if  (pX60Qh_997 == NIM_NIL) {
            oomHandler_0_sysvq0asl(memSizeX60Qh_995);
            X60Qx_266 = NIM_FALSE;}
          else {
            (*s_27).data_0 = pX60Qh_997;
            X60Qx_266 = NIM_TRUE;}
          ;
          returnLabelX60Qh_998: ;}}
      if  (X60Qx_266) {
        goto X60QL_264;}
      ;}
    seqFenceExit_0_sysvq0asl(fenced_1);
    {
      {
        {
          seq_0_I2o7qlg1_ans73xenm sX60Qh_1013 = (*(&elem_4)).by_0;
          {
            if  ((!(sX60Qh_1013.data_0 == NIM_NIL))) {
              {
                NI64 iX60Qh_1014 = IL64(0);
                if  (iX60Qh_1014 < sX60Qh_1013.len_0) {
                  while  (NIM_TRUE) {
                    {
                      {
                        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1018 = sX60Qh_1013.data_0[iX60Qh_1014];
                        {
                          if  (destX60Qh_1018) {
                            NB8 X60QxX60Qh_1019 = arcDec_0_sysvq0asl((&(*destX60Qh_1018).r_00));
                            if  (X60QxX60Qh_1019) {
                              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1018).d_00);
                              deallocFixed_0_sysvq0asl(destX60Qh_1018);}
                            ;}
                          ;
                          returnLabelX60Qh_1020: ;}}
                      iX60Qh_1014 = ((NI64)(iX60Qh_1014 + IL64(1)));}
                    if (!(iX60Qh_1014 < sX60Qh_1013.len_0)) break;}}
                ;
                XC2QXB4QlxX60Qh_1015: ;
                NB8 fencedX60Qh_1016;
                {
                  {
                    fencedX60Qh_1016 = NIM_FALSE;
                    returnLabelX60Qh_1022: ;}}
                dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1013.data_0)));
                seqFenceExit_0_sysvq0asl(fencedX60Qh_1016);}}
            ;
            returnLabelX60Qh_1017: ;}}
        returnLabelX60Qh_1012: ;}}}
  goto X60QL_263;
  X60QL_264: ;
  {
    (*s_27).data_0[L_1] = elem_4;
    NI64* X60Qdesugar_1 = (&(*s_27).len_0);
    (*X60Qdesugar_1) = ((NI64)((*X60Qdesugar_1) + IL64(1)));
    seqFenceExit_0_sysvq0asl(fenced_1);}
  X60QL_263: ;}
static inline NI64* getQ_11_I07krrj1X60Qbody_0_braz3ue8c(openArray_0_Ij9i6zj_alg6wab0a xX60Qb_10, NI64 idxX60Qb_3){
  NI64* result_58;
  result_58 = (&xX60Qb_10.a_0[idxX60Qb_3]);
  return result_58;}
static inline X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** getQ_11_IbvctcsX60Qbody_0_braz3ue8c(openArray_0_Ilo3aqy1_ans73xenm xX60Qb_11, NI64 idxX60Qb_4){
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** result_59;
  result_59 = (&xX60Qb_11.a_0[idxX60Qb_4]);
  return result_59;}
static inline openArray_0_Ij9i6zj_alg6wab0a toOpenArray_0_I00u0s71_braz3ue8c(X60Qt_0_IAarrayAiS64ZS0_braz3ue8c* x_12){
  openArray_0_Ij9i6zj_alg6wab0a result_73;
  if  (((NI64)(((NI64)(((NI64)((NI64)IL64(-1))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
    {
      result_73 = (openArray_0_Ij9i6zj_alg6wab0a){
        .a_0 = NIM_NIL, .len_0 = IL64(0)}
      ;}}
  else {
    {
      result_73 = (openArray_0_Ij9i6zj_alg6wab0a){
        .a_0 = ((NI64*)(&(*x_12))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(-1))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
      ;}}
  ;
  return result_73;}
static inline Index_0_braz3ue8c* getQ_11_Ipbuhzo1X60Qbody_0_braz3ue8c(openArray_0_Iud7g38_ans73xenm xX60Qb_15, NI64 idxX60Qb_5){
  Index_0_braz3ue8c* result_85;
  result_85 = (&xX60Qb_15.a_0[idxX60Qb_5]);
  return result_85;}
void eQdestroyQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c(Index_0_braz3ue8c* dest_0){
  {
    seq_0_I2o7qlg1_ans73xenm sX60Qh_1316 = (*dest_0).by_0;
    {
      if  ((!(sX60Qh_1316.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_1317 = IL64(0);
          if  (iX60Qh_1317 < sX60Qh_1316.len_0) {
            while  (NIM_TRUE) {
              {
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1321 = sX60Qh_1316.data_0[iX60Qh_1317];
                  {
                    if  (destX60Qh_1321) {
                      NB8 X60QxX60Qh_1322 = arcDec_0_sysvq0asl((&(*destX60Qh_1321).r_00));
                      if  (X60QxX60Qh_1322) {
                        eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1321).d_00);
                        deallocFixed_0_sysvq0asl(destX60Qh_1321);}
                      ;}
                    ;
                    returnLabelX60Qh_1323: ;}}
                iX60Qh_1317 = ((NI64)(iX60Qh_1317 + IL64(1)));}
              if (!(iX60Qh_1317 < sX60Qh_1316.len_0)) break;}}
          ;
          XC2QXB4QlxX60Qh_1318: ;
          NB8 fencedX60Qh_1319;
          {
            {
              fencedX60Qh_1319 = NIM_FALSE;
              returnLabelX60Qh_1325: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1316.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_1319);}}
      ;
      returnLabelX60Qh_1320: ;}}}
void eQwasmovedQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c(Index_0_braz3ue8c* dest_0){
  {
    seq_0_I2o7qlg1_ans73xenm* sX60Qh_1326 = (&(*dest_0).by_0);
    {
      (*sX60Qh_1326).len_0 = IL64(0);
      (*sX60Qh_1326).data_0 = NIM_NIL;
      returnLabelX60Qh_1327: ;}}}
Index_0_braz3ue8c eQdupQ_SX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c(Index_0_braz3ue8c* src_0){
  Index_0_braz3ue8c dest_0;
  dest_0.kind_0 = (*src_0).kind_0;
  dest_0.first_0 = (*src_0).first_0;
  dest_0.last_0 = (*src_0).last_0;
  dest_0.step_0 = (*src_0).step_0;
  dest_0.firstFromEnd_0 = (*src_0).firstFromEnd_0;
  dest_0.lastFromEnd_0 = (*src_0).lastFromEnd_0;
  dest_0.firstOpen_0 = (*src_0).firstOpen_0;
  dest_0.lastOpen_0 = (*src_0).lastOpen_0;
  dest_0.way_0 = (*src_0).way_0;
  seq_0_I2o7qlg1_ans73xenm X60Qx_304 = eQdup_1_Imeqq6_ans73xenm((*src_0).by_0);
  dest_0.by_0 = X60Qx_304;
  return dest_0;}
void eQdestroyQ_SX50ickedX2e0X2ebraz3ue8c_0_braz3ue8c(Picked_0_braz3ue8c* dest_0){
  {
    seq_0_I2o7qlg1_ans73xenm sX60Qh_1348 = (*dest_0).by_0;
    {
      if  ((!(sX60Qh_1348.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_1349 = IL64(0);
          if  (iX60Qh_1349 < sX60Qh_1348.len_0) {
            while  (NIM_TRUE) {
              {
                {
                  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1353 = sX60Qh_1348.data_0[iX60Qh_1349];
                  {
                    if  (destX60Qh_1353) {
                      NB8 X60QxX60Qh_1354 = arcDec_0_sysvq0asl((&(*destX60Qh_1353).r_00));
                      if  (X60QxX60Qh_1354) {
                        eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1353).d_00);
                        deallocFixed_0_sysvq0asl(destX60Qh_1353);}
                      ;}
                    ;
                    returnLabelX60Qh_1355: ;}}
                iX60Qh_1349 = ((NI64)(iX60Qh_1349 + IL64(1)));}
              if (!(iX60Qh_1349 < sX60Qh_1348.len_0)) break;}}
          ;
          XC2QXB4QlxX60Qh_1350: ;
          NB8 fencedX60Qh_1351;
          {
            {
              fencedX60Qh_1351 = NIM_FALSE;
              returnLabelX60Qh_1357: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1348.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_1351);}}
      ;
      returnLabelX60Qh_1352: ;}}
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1358 = (*dest_0).part_0;
    {
      if  (destX60Qh_1358) {
        NB8 X60QxX60Qh_1359 = arcDec_0_sysvq0asl((&(*destX60Qh_1358).r_00));
        if  (X60QxX60Qh_1359) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1358).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1358);}
        ;}
      ;
      returnLabelX60Qh_1360: ;}}}
void eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0){
  if  (dest_0) {
    NB8 X60Qx_307 = arcDec_0_sysvq0asl((&(*dest_0).r_00));
    if  (X60Qx_307) {
      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*dest_0).d_00);
      deallocFixed_0_sysvq0asl(dest_0);}
    ;}
  ;}
void eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** dest_0){
  (*dest_0) = NIM_NIL;}
X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* src_0){
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0;
  if  (src_0) {
    arcInc_0_sysvq0asl((&(*src_0).r_00));}
  ;
  dest_0 = src_0;
  return dest_0;}
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_ask5c81m5* dest_0){
  {
    Index_0_braz3ue8c* destX60Qh_1442 = (&(*dest_0).fld_1);
    {
      {
        seq_0_I2o7qlg1_ans73xenm* sX60Qh_1444 = (&(*destX60Qh_1442).by_0);
        {
          (*sX60Qh_1444).len_0 = IL64(0);
          (*sX60Qh_1444).data_0 = NIM_NIL;
          returnLabelX60Qh_1445: ;}}
      returnLabelX60Qh_1443: ;}}}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1446 = dest_0.fld_1;
    {
      if  (destX60Qh_1446) {
        NB8 X60QxX60Qh_1447 = arcDec_0_sysvq0asl((&(*destX60Qh_1446).r_00));
        if  (X60QxX60Qh_1447) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1446).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1446);}
        ;}
      ;
      returnLabelX60Qh_1448: ;}}}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_0_braz3ue8c(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX49ndexX2e0X2ebraz3ue8c_ask5c81m5* dest_0){
  {
    Index_0_braz3ue8c* destX60Qh_1449 = (&(*dest_0).fld_1);
    {
      {
        seq_0_I2o7qlg1_ans73xenm sX60Qh_1451 = (*destX60Qh_1449).by_0;
        {
          if  ((!(sX60Qh_1451.data_0 == NIM_NIL))) {
            {
              NI64 iX60Qh_1452 = IL64(0);
              if  (iX60Qh_1452 < sX60Qh_1451.len_0) {
                while  (NIM_TRUE) {
                  {
                    {
                      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1456 = sX60Qh_1451.data_0[iX60Qh_1452];
                      {
                        if  (destX60Qh_1456) {
                          NB8 X60QxX60Qh_1457 = arcDec_0_sysvq0asl((&(*destX60Qh_1456).r_00));
                          if  (X60QxX60Qh_1457) {
                            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1456).d_00);
                            deallocFixed_0_sysvq0asl(destX60Qh_1456);}
                          ;}
                        ;
                        returnLabelX60Qh_1458: ;}}
                    iX60Qh_1452 = ((NI64)(iX60Qh_1452 + IL64(1)));}
                  if (!(iX60Qh_1452 < sX60Qh_1451.len_0)) break;}}
              ;
              XC2QXB4QlxX60Qh_1453: ;
              NB8 fencedX60Qh_1454;
              {
                {
                  fencedX60Qh_1454 = NIM_FALSE;
                  returnLabelX60Qh_1460: ;}}
              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1451.data_0)));
              seqFenceExit_0_sysvq0asl(fencedX60Qh_1454);}}
          ;
          returnLabelX60Qh_1455: ;}}
      returnLabelX60Qh_1450: ;}}}
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_braz3ue8c(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1461 = (&(*dest_0).fld_1);
    {
      (*destX60Qh_1461) = NIM_NIL;
      returnLabelX60Qh_1462: ;}}}
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49bk2mnh_0_braz3ue8c(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49bk2mnh_braz3ue8c* dest_0){
  {
    seq_0_Ibk2mnh_ask5c81m5* sX60Qh_1463 = (&(*dest_0).fld_1);
    {
      (*sX60Qh_1463).len_0 = IL64(0);
      (*sX60Qh_1463).data_0 = NIM_NIL;
      returnLabelX60Qh_1464: ;}}}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX492o7qlg1_0_braz3ue8c(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX492o7qlg1_ask8eew22 dest_0){
  eQdestroy_1_Iqer3mv1_ans73xenm(dest_0.fld_1);}
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX50ickedX2e0X2ebraz3ue8c_0_braz3ue8c(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX50ickedX2e0X2ebraz3ue8c_braz3ue8c* dest_0){
  {
    Picked_0_braz3ue8c* destX60Qh_1465 = (&(*dest_0).fld_1);
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1467 = (&(*destX60Qh_1465).part_0);
        {
          (*destX60Qh_1467) = NIM_NIL;
          returnLabelX60Qh_1468: ;}}
      {
        seq_0_I2o7qlg1_ans73xenm* sX60Qh_1469 = (&(*destX60Qh_1465).by_0);
        {
          (*sX60Qh_1469).len_0 = IL64(0);
          (*sX60Qh_1469).data_0 = NIM_NIL;
          returnLabelX60Qh_1470: ;}}
      returnLabelX60Qh_1466: ;}}}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49bk2mnh_0_braz3ue8c(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49bk2mnh_braz3ue8c dest_0){
  {
    seq_0_Ibk2mnh_ask5c81m5 sX60Qh_1471 = dest_0.fld_1;
    {
      if  ((!(sX60Qh_1471.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_1472 = IL64(0);
          if  (iX60Qh_1472 < sX60Qh_1471.len_0) {
            while  (NIM_TRUE) {
              {
                {
                  Index_0_braz3ue8c* destX60Qh_1476 = (&sX60Qh_1471.data_0[iX60Qh_1472]);
                  {
                    {
                      seq_0_I2o7qlg1_ans73xenm sX60Qh_1478 = (*destX60Qh_1476).by_0;
                      {
                        if  ((!(sX60Qh_1478.data_0 == NIM_NIL))) {
                          {
                            NI64 iX60Qh_1479 = IL64(0);
                            if  (iX60Qh_1479 < sX60Qh_1478.len_0) {
                              while  (NIM_TRUE) {
                                {
                                  {
                                    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1483 = sX60Qh_1478.data_0[iX60Qh_1479];
                                    {
                                      if  (destX60Qh_1483) {
                                        NB8 X60QxX60Qh_1484 = arcDec_0_sysvq0asl((&(*destX60Qh_1483).r_00));
                                        if  (X60QxX60Qh_1484) {
                                          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1483).d_00);
                                          deallocFixed_0_sysvq0asl(destX60Qh_1483);}
                                        ;}
                                      ;
                                      returnLabelX60Qh_1485: ;}}
                                  iX60Qh_1479 = ((NI64)(iX60Qh_1479 + IL64(1)));}
                                if (!(iX60Qh_1479 < sX60Qh_1478.len_0)) break;}}
                            ;
                            XC2QXB4QlxX60Qh_1480: ;
                            NB8 fencedX60Qh_1481;
                            {
                              {
                                fencedX60Qh_1481 = NIM_FALSE;
                                returnLabelX60Qh_1487: ;}}
                            dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1478.data_0)));
                            seqFenceExit_0_sysvq0asl(fencedX60Qh_1481);}}
                        ;
                        returnLabelX60Qh_1482: ;}}
                    returnLabelX60Qh_1477: ;}}
                iX60Qh_1472 = ((NI64)(iX60Qh_1472 + IL64(1)));}
              if (!(iX60Qh_1472 < sX60Qh_1471.len_0)) break;}}
          ;
          XC2QXB4QlxX60Qh_1473: ;
          NB8 fencedX60Qh_1474;
          {
            {
              fencedX60Qh_1474 = NIM_FALSE;
              returnLabelX60Qh_1489: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1471.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_1474);}}
      ;
      returnLabelX60Qh_1475: ;}}}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX50ickedX2e0X2ebraz3ue8c_0_braz3ue8c(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX50ickedX2e0X2ebraz3ue8c_braz3ue8c* dest_0){
  {
    Picked_0_braz3ue8c* destX60Qh_1490 = (&(*dest_0).fld_1);
    {
      {
        seq_0_I2o7qlg1_ans73xenm sX60Qh_1492 = (*destX60Qh_1490).by_0;
        {
          if  ((!(sX60Qh_1492.data_0 == NIM_NIL))) {
            {
              NI64 iX60Qh_1493 = IL64(0);
              if  (iX60Qh_1493 < sX60Qh_1492.len_0) {
                while  (NIM_TRUE) {
                  {
                    {
                      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1497 = sX60Qh_1492.data_0[iX60Qh_1493];
                      {
                        if  (destX60Qh_1497) {
                          NB8 X60QxX60Qh_1498 = arcDec_0_sysvq0asl((&(*destX60Qh_1497).r_00));
                          if  (X60QxX60Qh_1498) {
                            eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1497).d_00);
                            deallocFixed_0_sysvq0asl(destX60Qh_1497);}
                          ;}
                        ;
                        returnLabelX60Qh_1499: ;}}
                    iX60Qh_1493 = ((NI64)(iX60Qh_1493 + IL64(1)));}
                  if (!(iX60Qh_1493 < sX60Qh_1492.len_0)) break;}}
              ;
              XC2QXB4QlxX60Qh_1494: ;
              NB8 fencedX60Qh_1495;
              {
                {
                  fencedX60Qh_1495 = NIM_FALSE;
                  returnLabelX60Qh_1501: ;}}
              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1492.data_0)));
              seqFenceExit_0_sysvq0asl(fencedX60Qh_1495);}}
          ;
          returnLabelX60Qh_1496: ;}}
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1502 = (*destX60Qh_1490).part_0;
        {
          if  (destX60Qh_1502) {
            NB8 X60QxX60Qh_1503 = arcDec_0_sysvq0asl((&(*destX60Qh_1502).r_00));
            if  (X60QxX60Qh_1503) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1502).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1502);}
            ;}
          ;
          returnLabelX60Qh_1504: ;}}
      returnLabelX60Qh_1491: ;}}}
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
static inline NI64 len_6_Iq00o2l_ans73xenm(openArray_0_Iud7g38_ans73xenm a_23){
  NI64 result_60;
  result_60 = a_23.len_0;
  return result_60;}
static inline NI64 len_3_I12oavy1_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_15){
  NI64 result_13;
  result_13 = s_15.len_0;
  return result_13;}
static inline void nimStrWasMoved(string_0_sysvq0asl* s_48){
  (*s_48).bytes_0 = ((NU64)IL64(0));}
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
static inline NI64 len_6_I1j98r6_ans73xenm(openArray_0_Ij9i6zj_alg6wab0a a_25){
  NI64 result_72;
  result_72 = a_25.len_0;
  return result_72;}
static inline NI64* getQ_11_I07krrj1_bachjlq201(openArray_0_Ij9i6zj_alg6wab0a x_8, NI64 idx_3){
  if  ((!(IL64(0) <= idx_3))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I1217903439175288556_ans73xenm)}
    );}
  ;
  if  ((!(idx_3 < x_8.len_0))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I15481615969907068260_ans73xenm)}
    );}
  ;
  NI64* resultX60Qwres_0;
  {
    {
      resultX60Qwres_0 = (&x_8.a_0[idx_3]);
      returnLabelX60Qh_976: ;}}
  return resultX60Qwres_0;}
static inline X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** getQ_11_Ibvctcs_bachjlq201(openArray_0_Ilo3aqy1_ans73xenm x_7, NI64 idx_2){
  if  ((!(IL64(0) <= idx_2))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I1217903439175288556_ans73xenm)}
    );}
  ;
  if  ((!(idx_2 < x_7.len_0))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I15481615969907068260_ans73xenm)}
    );}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** resultX60Qwres_0;
  {
    {
      resultX60Qwres_0 = (&x_7.a_0[idx_2]);
      returnLabelX60Qh_969: ;}}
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
static inline NI64 len_3_Imm3s7b_ans73xenm(seq_0_I2o7qlg1_ans73xenm s_18){
  NI64 result_67;
  result_67 = s_18.len_0;
  return result_67;}
static inline void eQwasMoved_1_I1eslkg_ans73xenm(seq_0_I2o7qlg1_ans73xenm* s_35){
  (*s_35).len_0 = IL64(0);
  (*s_35).data_0 = NIM_NIL;}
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
static inline openArray_0_Ilo3aqy1_ans73xenm toOpenArray_1_Ih0z3b6_ans73xenm(seq_0_I2o7qlg1_ans73xenm* s_10){
  openArray_0_Ilo3aqy1_ans73xenm result_37;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_192;
  {
    {
      X60Qx_192 = (*s_10).data_0;
      returnLabelX60Qh_1163: ;}}
  result_37 = (openArray_0_Ilo3aqy1_ans73xenm){
    .a_0 = X60Qx_192, .len_0 = (*s_10).len_0}
  ;
  return result_37;}
static inline NI64 len_6_I9p49p5_ans73xenm(openArray_0_Ilo3aqy1_ans73xenm a_24){
  NI64 result_63;
  result_63 = a_24.len_0;
  return result_63;}
static inline NB8 seqFenceEnter_0_Ilzwzrs1_ans73xenm(void){
  NB8 result_85;
  result_85 = NIM_FALSE;
  return result_85;}
static inline void arcInc_0_sysvq0asl(NI64* memLoc_0){
  NI64 X60Qx_237 = __atomic_add_fetch((&(*memLoc_0)), IL64(1), __ATOMIC_SEQ_CST);}
