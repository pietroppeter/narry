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
typedef struct X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1 X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1;
typedef struct X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1;
typedef struct X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm;
typedef struct TapeArray_0_tap0nnptj1 TapeArray_0_tap0nnptj1;
typedef struct TallyArray_0_talxns6pf1 TallyArray_0_talxns6pf1;
typedef struct X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs;
typedef struct Rtti_0_sysvq0asl Rtti_0_sysvq0asl;
typedef struct LongString_0_sysvq0asl LongString_0_sysvq0asl;
typedef struct X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1;
typedef struct Reading_0_tap0nnptj1 Reading_0_tap0nnptj1;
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
typedef struct Nothing_0_dis5o5k5u1{
  }
Nothing_0_dis5o5k5u1;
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
typedef struct seq_0_Ivxj9fw_bufycwoyy1{
  NI64 len_0;
  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** data_0;}
seq_0_Ivxj9fw_bufycwoyy1;
typedef struct seq_0_Ic0k024_dis5o5k5u1{
  NI64 len_0;
  TapeArray_0_tap0nnptj1* data_0;}
seq_0_Ic0k024_dis5o5k5u1;
typedef struct seq_0_In3r4xp_dis5o5k5u1{
  NI64 len_0;
  TallyArray_0_talxns6pf1* data_0;}
seq_0_In3r4xp_dis5o5k5u1;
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
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1{
  ErrorCode_0_sysvq0asl fld_0;
  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1{
  ErrorCode_0_sysvq0asl fld_0;
  TapeArray_0_tap0nnptj1 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1{
  ErrorCode_0_sysvq0asl fld_0;
  TallyArray_0_talxns6pf1 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm{
  ErrorCode_0_sysvq0asl fld_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm;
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
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201{
  ErrorCode_0_sysvq0asl fld_0;
  seq_0_Iotb7mc_alg6wab0a fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5{
  ErrorCode_0_sysvq0asl fld_0;
  NI64 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5;
typedef struct X60Qt_0_IAarrayAiS64ZS1_ans73xenm{
  NI64 a[IL64(1)];}
X60Qt_0_IAarrayAiS64ZS1_ans73xenm;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22{
  ErrorCode_0_sysvq0asl fld_0;
  NB8 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22;
typedef struct LongString_0_sysvq0asl{
  NI64 fullLen_0;
  NI64 rc_0;
  NI64 capImpl_0;
  NC8 data_0[];}
LongString_0_sysvq0asl;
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
typedef NU8 CopyMode_0_shahzjeb5;

#define copyIfNeeded_0_shahzjeb5 ((NU8)IL64(0))
#define copyAlways_0_shahzjeb5 ((NU8)IL64(1))
#define copyNever_0_shahzjeb5 ((NU8)IL64(2))
typedef NU8 ReduceOp_0_opsouyxpu;

#define rSum_0_opsouyxpu ((NU8)IL64(0))
#define rProd_0_opsouyxpu ((NU8)IL64(1))
#define rMax_0_opsouyxpu ((NU8)IL64(2))
#define rMin_0_opsouyxpu ((NU8)IL64(3))
#define rAny_0_opsouyxpu ((NU8)IL64(4))
#define rAll_0_opsouyxpu ((NU8)IL64(5))
#define rArgmax_0_opsouyxpu ((NU8)IL64(6))
#define rArgmin_0_opsouyxpu ((NU8)IL64(7))
typedef NU8 Place_0_opsouyxpu;

#define onNew_0_opsouyxpu ((NU8)IL64(0))
#define onFirst_0_opsouyxpu ((NU8)IL64(1))
#define onSecond_0_opsouyxpu ((NU8)IL64(2))
typedef N_NIMCALL_PTR(void,  X60Qt_0_IAiS64ZSEAnimcallZAfalseZAR17_sysvq0asl)(NI64);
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
typedef struct Rtti_0_sysvq0asl{
  NI64 dl_0;
  NU32* dy_0;
  void* mt_0[];}
Rtti_0_sysvq0asl;
typedef NU8 StepKind_0_tap0nnptj1;

#define skHeld_0_tap0nnptj1 ((NU8)IL64(0))
#define skUnary_0_tap0nnptj1 ((NU8)IL64(1))
#define skBinary_0_tap0nnptj1 ((NU8)IL64(2))
#define skCast_0_tap0nnptj1 ((NU8)IL64(3))
#define skCall_0_tap0nnptj1 ((NU8)IL64(4))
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
ErrorCode_0_sysvq0asl loadOn_0_Iuy8u2v_dis5o5k5u1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** a_185, Values_0_val65rcmq1* v_5);
ErrorCode_0_sysvq0asl loadOn_0_Is5n8mr_dis5o5k5u1(TapeArray_0_tap0nnptj1* a_186, Values_0_val65rcmq1* v_6);
ErrorCode_0_sysvq0asl loadOn_0_I5h3k9b1_dis5o5k5u1(TallyArray_0_talxns6pf1* a_187, Values_0_val65rcmq1* v_7);
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm valuesOn_0_Is2ial_dis5o5k5u1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_188);
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm valuesOn_0_Iyaurw01_dis5o5k5u1(TapeArray_0_tap0nnptj1 a_189);
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm valuesOn_0_Ig8an4i_dis5o5k5u1(TallyArray_0_talxns6pf1 a_190);
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 binaryOn_0_I449q1_dis5o5k5u1(BinaryOp_0_opsouyxpu op_29, X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_200, X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* b_47);
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 binaryOn_0_I7bo8qw1_dis5o5k5u1(BinaryOp_0_opsouyxpu op_30, TapeArray_0_tap0nnptj1 a_201, TapeArray_0_tap0nnptj1 b_48);
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 binaryOn_0_I2d2cqn1_dis5o5k5u1(BinaryOp_0_opsouyxpu op_31, TallyArray_0_talxns6pf1 a_202, TallyArray_0_talxns6pf1 b_49);
static inline X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** getQ_11_IbvctcsX60Qbody_0_dis5o5k5u1(openArray_0_Ilo3aqy1_ans73xenm xX60Qb_3, NI64 idxX60Qb_1);
static inline seq_0_Ic0k024_dis5o5k5u1 newSeqUninit_0_Illrp9m1X60Qbody_0_dis5o5k5u1(NI64 sizeX60Qb_8);
static inline void add_0_Idytz9b1_dis5o5k5u1(seq_0_Ic0k024_dis5o5k5u1* s_21, TapeArray_0_tap0nnptj1 elem_4);
static inline seq_0_In3r4xp_dis5o5k5u1 newSeqUninit_0_I8hgb291X60Qbody_0_dis5o5k5u1(NI64 sizeX60Qb_10);
static inline void add_0_I53umzr_dis5o5k5u1(seq_0_In3r4xp_dis5o5k5u1* s_23, TallyArray_0_talxns6pf1 elem_5);
void eQdestroy_1_I0b3ajt_dis5o5k5u1(seq_0_Ic0k024_dis5o5k5u1 s_48);
void eQdestroy_1_Iwkysof1_dis5o5k5u1(seq_0_In3r4xp_dis5o5k5u1 s_52);
void eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1(Array_Obj_0_dis5o5k5u1 dest_0);
void eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_dis5o5k5u1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* dest_0);
void eQwasmovedQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_dis5o5k5u1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** dest_0);
void eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0);
void eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** dest_0);
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0);
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_dis5o5k5u1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm* dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_dis5o5k5u1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm* dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_dis5o5k5u1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_0_dis5o5k5u1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_dis5o5k5u1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm dest_0);
static inline void nimStrWasMoved(string_0_sysvq0asl* s_48);
extern NU16 const cpuCapabilities_0_cpuy20tdr1;
extern NU16 const tapeCapabilities_0_tap0nnptj1;
extern NU16 const tallyCapabilities_0_talxns6pf1;
extern NI64 len_4_sysvq0asl(string_0_sysvq0asl s_38);
extern string_0_sysvq0asl newStringOfCap_0_sysvq0asl(NI64 len_8);
extern void add_2_sysvq0asl(string_0_sysvq0asl* s_61, string_0_sysvq0asl part_0);
extern LongString_0_sysvq0asl const strlit_0_I11613069508154359972_braz3ue8c;
extern LongString_0_sysvq0asl const strlit_0_I13796189872163357092_defnmf4di;
extern ErrorCode_0_sysvq0asl fail_0_faignbvsy1(string_0_sysvq0asl msg_0);
extern __thread X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* exc_0_sysvq0asl;
extern void nimStrDestroy(string_0_sysvq0asl s_49);
static inline NB8 arcDec_0_sysvq0asl(NI64* memLoc_1);
extern void eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1(CpuArray_Obj_0_bufycwoyy1* dest_0);
extern void deallocFixed_0_sysvq0asl(void* p_30);
static inline void arcInc_0_sysvq0asl(NI64* memLoc_0);
extern void* allocFixed_0_sysvq0asl(NI64 size_35);
extern N_NOINLINE void __attribute__((noreturn)) panicOutOfMem_0_sysvq0asl(void);
extern void eQwasmovedQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(TallyArray_0_talxns6pf1* dest_0);
extern void eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(TallyArray_0_talxns6pf1 dest_0);
extern TallyArray_0_talxns6pf1 eQdupQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(TallyArray_0_talxns6pf1 src_0);
extern DType_0_dtyez3dct1 dtype_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_0);
extern DType_0_dtyez3dct1 dtype_0_tap0nnptj1(TapeArray_0_tap0nnptj1 a_0);
extern DType_0_dtyez3dct1 dtype_0_talxns6pf1(TallyArray_0_talxns6pf1 a_0);
extern seq_0_Iotb7mc_alg6wab0a shape_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_1);
extern seq_0_Iotb7mc_alg6wab0a shape_0_tap0nnptj1(TapeArray_0_tap0nnptj1 a_1);
extern seq_0_Iotb7mc_alg6wab0a shape_0_talxns6pf1(TallyArray_0_talxns6pf1 a_1);
extern X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* emptyCpuArray_0_cpuy20tdr1(void);
extern TapeArray_0_tap0nnptj1 emptyTapeArray_0_tap0nnptj1(void);
extern void eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(TapeArray_0_tap0nnptj1* dest_0);
extern void eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(TapeArray_0_tap0nnptj1 dest_0);
extern TallyArray_0_talxns6pf1 emptyTallyArray_0_talxns6pf1(void);
extern void eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1(Values_0_val65rcmq1* dest_0);
extern void eQwasmovedQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1(Values_0_val65rcmq1* dest_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 copy_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_4);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 copy_0_tap0nnptj1(TapeArray_0_tap0nnptj1 a_10);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 copy_0_talxns6pf1(TallyArray_0_talxns6pf1 a_4);
extern ErrorCode_0_sysvq0asl fill_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** a_32, DType_0_dtyez3dct1 dtype_0, seq_0_Iotb7mc_alg6wab0a shape_3, Scalar_0_scaaox7jj* s_2);
extern ErrorCode_0_sysvq0asl fill_0_tap0nnptj1(TapeArray_0_tap0nnptj1* a_12, DType_0_dtyez3dct1 dtype_4, seq_0_Iotb7mc_alg6wab0a shape_5, Scalar_0_scaaox7jj* s_4);
extern ErrorCode_0_sysvq0asl fill_0_talxns6pf1(TallyArray_0_talxns6pf1* a_5, DType_0_dtyez3dct1 dtype_0, seq_0_Iotb7mc_alg6wab0a shape_0, Scalar_0_scaaox7jj* s_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 unary_0_cpuy20tdr1(UnaryOp_0_opsouyxpu op_1, X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_7);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 unary_0_tap0nnptj1(UnaryOp_0_opsouyxpu op_0, TapeArray_0_tap0nnptj1 a_8);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 unary_0_talxns6pf1(UnaryOp_0_opsouyxpu op_0, TallyArray_0_talxns6pf1 a_6);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 astype_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_13, DType_0_dtyez3dct1 to_0, NB8 copy_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 astype_0_tap0nnptj1(TapeArray_0_tap0nnptj1 a_11, DType_0_dtyez3dct1 to_0, NB8 copy_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 astype_0_talxns6pf1(TallyArray_0_talxns6pf1 a_8, DType_0_dtyez3dct1 to_0, NB8 copy_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 select_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* c_5, X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_33, X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* b_7);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 select_0_tap0nnptj1(TapeArray_0_tap0nnptj1 c_0, TapeArray_0_tap0nnptj1 a_13, TapeArray_0_tap0nnptj1 b_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 select_0_talxns6pf1(TallyArray_0_talxns6pf1 c_0, TallyArray_0_talxns6pf1 a_9, TallyArray_0_talxns6pf1 b_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53calarX2e0X2escaaox7jj_bachjlq201 item_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_15, openArray_0_Ij9i6zj_alg6wab0a index_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53calarX2e0X2escaaox7jj_bachjlq201 item_0_tap0nnptj1(TapeArray_0_tap0nnptj1 a_34, openArray_0_Ij9i6zj_alg6wab0a index_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53calarX2e0X2escaaox7jj_bachjlq201 item_0_talxns6pf1(TallyArray_0_talxns6pf1 a_10, openArray_0_Ij9i6zj_alg6wab0a index_0);
extern ErrorCode_0_sysvq0asl setItem_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** a_18, openArray_0_Ij9i6zj_alg6wab0a index_2, Scalar_0_scaaox7jj* s_1);
extern ErrorCode_0_sysvq0asl setItem_0_tap0nnptj1(TapeArray_0_tap0nnptj1* a_35, openArray_0_Ij9i6zj_alg6wab0a index_1, Scalar_0_scaaox7jj* s_5);
extern ErrorCode_0_sysvq0asl setItem_0_talxns6pf1(TallyArray_0_talxns6pf1* a_11, openArray_0_Ij9i6zj_alg6wab0a index_1, Scalar_0_scaaox7jj* s_1);
extern ErrorCode_0_sysvq0asl write_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** a_24, X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* b_5);
extern ErrorCode_0_sysvq0asl write_0_tap0nnptj1(TapeArray_0_tap0nnptj1* a_31, TapeArray_0_tap0nnptj1 b_4);
extern ErrorCode_0_sysvq0asl write_0_talxns6pf1(TallyArray_0_talxns6pf1* a_12, TallyArray_0_talxns6pf1 b_2);
extern ErrorCode_0_sysvq0asl scatter_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** a_42, X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* places_1, NI64 axis_8, NI64 axes_3, X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* b_12);
extern ErrorCode_0_sysvq0asl scatter_0_tap0nnptj1(TapeArray_0_tap0nnptj1* a_33, TapeArray_0_tap0nnptj1 places_0, NI64 axis_7, NI64 axes_2, TapeArray_0_tap0nnptj1 b_6);
extern ErrorCode_0_sysvq0asl scatter_0_talxns6pf1(TallyArray_0_talxns6pf1* a_13, TallyArray_0_talxns6pf1 places_0, NI64 axis_0, NI64 axes_0, TallyArray_0_talxns6pf1 b_3);
extern NB8 writeable_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_16);
extern NB8 writeable_0_tap0nnptj1(TapeArray_0_tap0nnptj1 a_27);
extern NB8 writeable_0_talxns6pf1(TallyArray_0_talxns6pf1 a_14);
extern void lock_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** a_17);
extern void lock_0_tap0nnptj1(TapeArray_0_tap0nnptj1* a_28);
extern void lock_0_talxns6pf1(TallyArray_0_talxns6pf1* a_15);
extern void dealloc_1_sysvq0asl(void* p_28);
static inline void seqFenceExit_0_sysvq0asl(NB8 fenced_0);
extern seq_0_Iotb7mc_alg6wab0a strides_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_19);
extern seq_0_Iotb7mc_alg6wab0a strides_0_talxns6pf1(TallyArray_0_talxns6pf1 a_16);
extern NI64 offset_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_20);
extern NI64 offset_0_talxns6pf1(TallyArray_0_talxns6pf1 a_17);
extern NB8 sharesMemory_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_22, X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* b_3);
extern NB8 sharesMemory_0_talxns6pf1(TallyArray_0_talxns6pf1 a_18, TallyArray_0_talxns6pf1 b_4);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm memory_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_21);
extern seq_0_Iotb7mc_alg6wab0a atQ_0_Iq62prd_ans73xenm(X60Qt_0_IAarrayAiS64ZS1_ans73xenm a_18);
extern Values_0_val65rcmq1 emptyValues_0_val65rcmq1(DType_0_dtyez3dct1 dtype_0, seq_0_Iotb7mc_alg6wab0a shape_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm memory_0_talxns6pf1(TallyArray_0_talxns6pf1 a_19);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 reshape_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_26, seq_0_Iotb7mc_alg6wab0a shape_1, CopyMode_0_shahzjeb5 mode_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 reshape_0_tap0nnptj1(TapeArray_0_tap0nnptj1 a_21, seq_0_Iotb7mc_alg6wab0a shape_6, CopyMode_0_shahzjeb5 mode_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 reshape_0_talxns6pf1(TallyArray_0_talxns6pf1 a_20, seq_0_Iotb7mc_alg6wab0a shape_1, CopyMode_0_shahzjeb5 mode_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 permute_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_27, seq_0_Iotb7mc_alg6wab0a axes_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 permute_0_tap0nnptj1(TapeArray_0_tap0nnptj1 a_22, seq_0_Iotb7mc_alg6wab0a axes_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 permute_0_talxns6pf1(TallyArray_0_talxns6pf1 a_21, seq_0_Iotb7mc_alg6wab0a axes_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 slice_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_28, NI64 axis_0, NI64 start_0, NI64 stop_0, NI64 step_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 slice_0_tap0nnptj1(TapeArray_0_tap0nnptj1 a_23, NI64 axis_5, NI64 start_0, NI64 stop_0, NI64 step_2);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 slice_0_talxns6pf1(TallyArray_0_talxns6pf1 a_22, NI64 axis_1, NI64 start_0, NI64 stop_0, NI64 step_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 pick_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_29, NI64 axis_1, NI64 at_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 pick_0_tap0nnptj1(TapeArray_0_tap0nnptj1 a_24, NI64 axis_6, NI64 at_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 pick_0_talxns6pf1(TallyArray_0_talxns6pf1 a_23, NI64 axis_2, NI64 at_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 broadcastTo_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_30, seq_0_Iotb7mc_alg6wab0a shape_2);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 broadcastTo_0_tap0nnptj1(TapeArray_0_tap0nnptj1 a_26, seq_0_Iotb7mc_alg6wab0a shape_7);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 broadcastTo_0_talxns6pf1(TallyArray_0_talxns6pf1 a_24, seq_0_Iotb7mc_alg6wab0a shape_2);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 diagonal_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_31, NI64 offset_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 diagonal_0_tap0nnptj1(TapeArray_0_tap0nnptj1 a_25, NI64 offset_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 diagonal_0_talxns6pf1(TallyArray_0_talxns6pf1 a_25, NI64 offset_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 reduce_0_cpuy20tdr1(ReduceOp_0_opsouyxpu op_8, X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_36, seq_0_Iotb7mc_alg6wab0a axes_1, NB8 keepdims_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 reduce_0_tap0nnptj1(ReduceOp_0_opsouyxpu op_2, TapeArray_0_tap0nnptj1 a_14, seq_0_Iotb7mc_alg6wab0a axes_0, NB8 keepdims_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 reduce_0_talxns6pf1(ReduceOp_0_opsouyxpu op_2, TallyArray_0_talxns6pf1 a_26, seq_0_Iotb7mc_alg6wab0a axes_2, NB8 keepdims_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 scan_0_cpuy20tdr1(ReduceOp_0_opsouyxpu op_9, X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_37, NI64 axis_4);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 scan_0_tap0nnptj1(ReduceOp_0_opsouyxpu op_3, TapeArray_0_tap0nnptj1 a_15, NI64 axis_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 scan_0_talxns6pf1(ReduceOp_0_opsouyxpu op_3, TallyArray_0_talxns6pf1 a_27, NI64 axis_3);
extern N_NOINLINE void __attribute__((noreturn)) panic_0_sysvq0asl(string_0_sysvq0asl s_81);
extern LongString_0_sysvq0asl const strlit_0_I1217903439175288556_ans73xenm;
extern LongString_0_sysvq0asl const strlit_0_I15481615969907068260_ans73xenm;
extern NI64 allocatedSize_0_sysvq0asl(void* p_29);
static inline NI64 recalcCap_0_sysvq0asl(NI64 oldCap_0, NI64 addedElements_0);
extern void* realloc_1_sysvq0asl(void* p_27, NI64 size_34);
extern X60Qt_0_IAiS64ZSEAnimcallZAfalseZAR17_sysvq0asl oomHandler_0_sysvq0asl;
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 join_0_cpuy20tdr1(seq_0_Ivxj9fw_bufycwoyy1 parts_0, NI64 axis_5);
extern void eQdestroy_1_I14zl9l1_bufycwoyy1(seq_0_Ivxj9fw_bufycwoyy1 s_35);
static inline NI64 len_6_I9p49p5_ans73xenm(openArray_0_Ilo3aqy1_ans73xenm a_24);
extern TapeArray_0_tap0nnptj1 eQdupQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(TapeArray_0_tap0nnptj1 src_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 join_0_tap0nnptj1(seq_0_Ic0k024_dis5o5k5u1 parts_0, NI64 axis_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 join_0_talxns6pf1(seq_0_In3r4xp_dis5o5k5u1 parts_0, NI64 axis_4);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 take_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_39, X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* indices_0, NI64 axis_6);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 take_0_tap0nnptj1(TapeArray_0_tap0nnptj1 a_16, TapeArray_0_tap0nnptj1 indices_0, NI64 axis_2);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 take_0_talxns6pf1(TallyArray_0_talxns6pf1 a_28, TallyArray_0_talxns6pf1 indices_0, NI64 axis_5);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 sort_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_43, NI64 axis_9, NB8 descending_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 sort_0_tap0nnptj1(TapeArray_0_tap0nnptj1 a_17, NI64 axis_3, NB8 descending_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 sort_0_talxns6pf1(TallyArray_0_talxns6pf1 a_29, NI64 axis_6, NB8 descending_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 argsort_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_44, NI64 axis_10, NB8 descending_2);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 argsort_0_tap0nnptj1(TapeArray_0_tap0nnptj1 a_18, NI64 axis_4, NB8 descending_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 argsort_0_talxns6pf1(TallyArray_0_talxns6pf1 a_30, NI64 axis_7, NB8 descending_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 search_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_45, X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* probes_0, NB8 right_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 search_0_tap0nnptj1(TapeArray_0_tap0nnptj1 a_19, TapeArray_0_tap0nnptj1 probes_0, NB8 right_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 search_0_talxns6pf1(TallyArray_0_talxns6pf1 a_31, TallyArray_0_talxns6pf1 probes_0, NB8 right_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 matrixProduct_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_46, X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* b_13);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 matrixProduct_0_tap0nnptj1(TapeArray_0_tap0nnptj1 a_20, TapeArray_0_tap0nnptj1 b_2);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 matrixProduct_0_talxns6pf1(TallyArray_0_talxns6pf1 a_32, TallyArray_0_talxns6pf1 b_5);
extern ErrorCode_0_sysvq0asl writeWhere_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** a_34, X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* mask_0, X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* b_8);
extern ErrorCode_0_sysvq0asl writeWhere_0_tap0nnptj1(TapeArray_0_tap0nnptj1* a_32, TapeArray_0_tap0nnptj1 mask_0, TapeArray_0_tap0nnptj1 b_5);
extern ErrorCode_0_sysvq0asl writeWhere_0_talxns6pf1(TallyArray_0_talxns6pf1* a_33, TallyArray_0_talxns6pf1 mask_0, TallyArray_0_talxns6pf1 b_6);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 binaryOver_0_cpuy20tdr1(BinaryOp_0_opsouyxpu op_3, X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_11, X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* b_1, NB8 first_0, NB8 second_0, Place_0_opsouyxpu* place_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22 update_0_cpuy20tdr1(BinaryOp_0_opsouyxpu op_5, X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** a_25, X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* b_6);
extern ErrorCode_0_sysvq0asl load_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** a_2, Values_0_val65rcmq1* v_0);
extern ErrorCode_0_sysvq0asl load_0_tap0nnptj1(TapeArray_0_tap0nnptj1* a_2, Values_0_val65rcmq1* v_0);
extern ErrorCode_0_sysvq0asl load_0_talxns6pf1(TallyArray_0_talxns6pf1* a_2, Values_0_val65rcmq1* v_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm values_1_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_3);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm values_1_tap0nnptj1(TapeArray_0_tap0nnptj1 a_5);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm values_1_talxns6pf1(TallyArray_0_talxns6pf1 a_3);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 binary_0_cpuy20tdr1(BinaryOp_0_opsouyxpu op_4, X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_12, X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* b_2);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 binary_0_tap0nnptj1(BinaryOp_0_opsouyxpu op_1, TapeArray_0_tap0nnptj1 a_9, TapeArray_0_tap0nnptj1 b_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 binary_0_talxns6pf1(BinaryOp_0_opsouyxpu op_1, TallyArray_0_talxns6pf1 a_7, TallyArray_0_talxns6pf1 b_0);
extern void* alloc_1_sysvq0asl(NI64 size_32);
extern LongString_0_sysvq0asl const strlit_0_I17883998204239970631_alg6wab0a;
LongString_0_sysvq0asl const strlit_0_I10240799317896002901_dis5o5k5u1 = {
  .fullLen_0 = IL64(24), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "an array on the backend "}
;
LongString_0_sysvq0asl const strlit_0_I16346575948974197821_dis5o5k5u1 = {
  .fullLen_0 = IL64(14), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " is not on cpu"}
;
LongString_0_sysvq0asl const strlit_0_I12485150905701187313_dis5o5k5u1 = {
  .fullLen_0 = IL64(16), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " is not on tally"}
;
string_0_sysvq0asl nameAt_0_dis5o5k5u1(Backend_0_dis5o5k5u1 b_9){
  string_0_sysvq0asl result_29;
  nimStrWasMoved((&result_29));
  switch (b_9){
    case IL64(0):
    {
      {
        result_29 = (string_0_sysvq0asl){
          .bytes_0 = 1970299651ull, .more_0 = NIM_NIL}
        ;}}
    break;
    case IL64(1):
    {
      {
        result_29 = (string_0_sysvq0asl){
          .bytes_0 = 435677131780ull, .more_0 = NIM_NIL}
        ;}}
    break;
    case IL64(2):
    {
      {
        result_29 = (string_0_sysvq0asl){
          .bytes_0 = 133506581754885ull, .more_0 = NIM_NIL}
        ;}}
    break;}
  return result_29;}
NU16 dtypesAt_0_dis5o5k5u1(Backend_0_dis5o5k5u1 b_10){
  NU16 result_30;
  switch (b_10){
    case IL64(0):
    {
      {
        result_30 = ((NU16)8191ull);}}
    break;
    case IL64(1):
    {
      {
        result_30 = ((NU16)8191ull);}}
    break;
    case IL64(2):
    {
      {
        result_30 = ((NU16)8191ull);}}
    break;}
  return result_30;}
NB8 hasAt_0_dis5o5k5u1(Backend_0_dis5o5k5u1 b_11, Capability_0_connwz6a8 c_1){
  NB8 result_31;
  switch (b_11){
    case IL64(0):
    {
      {
        NU64 X60Qdesugar_0 = ((NU)c_1);
        result_31 = (((NU16)(cpuCapabilities_0_cpuy20tdr1 & ((NU16)(((NU16)IL64(1)) << ((NU)(X60Qdesugar_0 & 15ull)))))) != 0ull);}}
    break;
    case IL64(1):
    {
      {
        NU64 X60Qdesugar_1 = ((NU)c_1);
        result_31 = (((NU16)(tapeCapabilities_0_tap0nnptj1 & ((NU16)(((NU16)IL64(1)) << ((NU)(X60Qdesugar_1 & 15ull)))))) != 0ull);}}
    break;
    case IL64(2):
    {
      {
        NU64 X60Qdesugar_2 = ((NU)c_1);
        result_31 = (((NU16)(tallyCapabilities_0_talxns6pf1 & ((NU16)(((NU16)IL64(1)) << ((NU)(X60Qdesugar_2 & 15ull)))))) != 0ull);}}
    break;}
  return result_31;}
Backend_0_dis5o5k5u1 backendAt_0_dis5o5k5u1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_37){
  Backend_0_dis5o5k5u1 result_32;
  result_32 = (*a_37).d_00.bk_0;
  return result_32;}
ErrorCode_0_sysvq0asl lacks_0_dis5o5k5u1(Backend_0_dis5o5k5u1 b_12, string_0_sysvq0asl what_0){
  string_0_sysvq0asl X60Qdc_1 = nameAt_0_dis5o5k5u1(b_12);
  NI64 X60Qx_0 = len_4_sysvq0asl(X60Qdc_1);
  NI64 X60Qx_1 = len_4_sysvq0asl(what_0);
  string_0_sysvq0asl X60Qdc_2 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qx_0 + X60Qx_1)) + IL64(20))));
  add_2_sysvq0asl((&X60Qdc_2), (string_0_sysvq0asl){
    .bytes_0 = 7161112773775619326ull, .more_0 = (&strlit_0_I11613069508154359972_braz3ue8c)}
  );
  add_2_sysvq0asl((&X60Qdc_2), X60Qdc_1);
  add_2_sysvq0asl((&X60Qdc_2), (string_0_sysvq0asl){
    .bytes_0 = 8029390865575715070ull, .more_0 = (&strlit_0_I13796189872163357092_defnmf4di)}
  );
  add_2_sysvq0asl((&X60Qdc_2), what_0);
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qdc_2);
  if  (X60QcanRaise_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_0 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    nimStrDestroy(X60Qdc_2);
    nimStrDestroy(X60Qdc_1);
    exc_0_sysvq0asl = X60QexitExc_0;
    return X60QcanRaise_0;}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_1 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  nimStrDestroy(X60Qdc_2);
  nimStrDestroy(X60Qdc_1);
  exc_0_sysvq0asl = X60QexitExc_1;
  return IL64(0);}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 own_0_dis5o5k5u1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_38){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 result_33;
  {
    {
      {
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_3 = (&(*(&result_33)).fld_1);
        {
          (*destX60Qh_3) = NIM_NIL;
          returnLabelX60Qh_4: ;}}
      returnLabelX60Qh_2: ;}}
  result_33.fld_0 = IL64(0);
  if  ((!((*a_38).d_00.bk_0 == IL64(0)))) {
    {
      string_0_sysvq0asl X60Qdc_3;
      {
        Backend_0_dis5o5k5u1 bX60Qh_5 = (*a_38).d_00.bk_0;
        {
          nimStrWasMoved((&X60Qdc_3));
          switch (bX60Qh_5){
            case IL64(0):
            {
              {
                X60Qdc_3 = (string_0_sysvq0asl){
                  .bytes_0 = 1970299651ull, .more_0 = NIM_NIL}
                ;}}
            break;
            case IL64(1):
            {
              {
                X60Qdc_3 = (string_0_sysvq0asl){
                  .bytes_0 = 435677131780ull, .more_0 = NIM_NIL}
                ;}}
            break;
            case IL64(2):
            {
              {
                X60Qdc_3 = (string_0_sysvq0asl){
                  .bytes_0 = 133506581754885ull, .more_0 = NIM_NIL}
                ;}}
            break;}
          returnLabelX60Qh_7: ;}}
      NI64 X60Qx_2 = len_4_sysvq0asl(X60Qdc_3);
      string_0_sysvq0asl X60Qdc_4 = newStringOfCap_0_sysvq0asl(((NI64)(X60Qx_2 + IL64(38))));
      add_2_sysvq0asl((&X60Qdc_4), (string_0_sysvq0asl){
        .bytes_0 = 7021800530505523710ull, .more_0 = (&strlit_0_I10240799317896002901_dis5o5k5u1)}
      );
      add_2_sysvq0asl((&X60Qdc_4), X60Qdc_3);
      add_2_sysvq0asl((&X60Qdc_4), (string_0_sysvq0asl){
        .bytes_0 = 8390045716468801790ull, .more_0 = (&strlit_0_I16346575948974197821_dis5o5k5u1)}
      );
      ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qdc_4);
      if  (X60QcanRaise_0) {
        result_33.fld_0 = X60QcanRaise_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_2 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        nimStrDestroy(X60Qdc_4);
        nimStrDestroy(X60Qdc_3);
        exc_0_sysvq0asl = X60QexitExc_2;
        return result_33;}
      ;
      nimStrDestroy(X60Qdc_4);
      nimStrDestroy(X60Qdc_3);}}
  ;
  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60Qlhs_0 = (&result_33.fld_1);
  {
    X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_8 = (*X60Qlhs_0);
    {
      if  (destX60Qh_8) {
        NB8 X60QxX60Qh_9 = arcDec_0_sysvq0asl((&(*destX60Qh_8).r_00));
        if  (X60QxX60Qh_9) {
          eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_8).d_00));
          deallocFixed_0_sysvq0asl(destX60Qh_8);}
        ;}
      ;
      returnLabelX60Qh_10: ;}}
  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60Qxc_0;
  {
    X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* srcX60Qh_11 = (*a_38).d_00.cpu_0;
    {
      if  (srcX60Qh_11) {
        arcInc_0_sysvq0asl((&(*srcX60Qh_11).r_00));}
      ;
      X60Qxc_0 = srcX60Qh_11;
      returnLabelX60Qh_13: ;}}
  (*X60Qlhs_0) = X60Qxc_0;
  return result_33;}
X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* asarray_1_dis5o5k5u1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* own_0){
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* result_34;
  {
    {
      (*(&result_34)) = NIM_NIL;
      returnLabelX60Qh_15: ;}}
  void* X60Qxc_1 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_1 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*)X60Qxc_1);
  if  (X60Qtmp_1 == NIM_NIL) {
    panicOutOfMem_0_sysvq0asl();}
  ;
  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60Qxc_2;
  {
    {
      if  (own_0) {
        arcInc_0_sysvq0asl((&(*own_0).r_00));}
      ;
      X60Qxc_2 = own_0;
      returnLabelX60Qh_18: ;}}
  (*X60Qtmp_1) = (X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
    .r_00 = IL64(0), .d_00 = (Array_Obj_0_dis5o5k5u1){
      .bk_0 = IL64(0), .cpu_0 = X60Qxc_2}}
  ;
  result_34 = X60Qtmp_1;
  return result_34;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 own_2_dis5o5k5u1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_40){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 result_37;
  {
    {
      eQwasmovedQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1((&(*(&result_37)).fld_1));
      returnLabelX60Qh_27: ;}}
  result_37.fld_0 = IL64(0);
  if  ((!((*a_40).d_00.bk_0 == IL64(2)))) {
    {
      string_0_sysvq0asl X60Qdc_7;
      {
        Backend_0_dis5o5k5u1 bX60Qh_28 = (*a_40).d_00.bk_0;
        {
          nimStrWasMoved((&X60Qdc_7));
          switch (bX60Qh_28){
            case IL64(0):
            {
              {
                X60Qdc_7 = (string_0_sysvq0asl){
                  .bytes_0 = 1970299651ull, .more_0 = NIM_NIL}
                ;}}
            break;
            case IL64(1):
            {
              {
                X60Qdc_7 = (string_0_sysvq0asl){
                  .bytes_0 = 435677131780ull, .more_0 = NIM_NIL}
                ;}}
            break;
            case IL64(2):
            {
              {
                X60Qdc_7 = (string_0_sysvq0asl){
                  .bytes_0 = 133506581754885ull, .more_0 = NIM_NIL}
                ;}}
            break;}
          returnLabelX60Qh_30: ;}}
      NI64 X60Qx_4 = len_4_sysvq0asl(X60Qdc_7);
      string_0_sysvq0asl X60Qdc_8 = newStringOfCap_0_sysvq0asl(((NI64)(X60Qx_4 + IL64(40))));
      add_2_sysvq0asl((&X60Qdc_8), (string_0_sysvq0asl){
        .bytes_0 = 7021800530505523710ull, .more_0 = (&strlit_0_I10240799317896002901_dis5o5k5u1)}
      );
      add_2_sysvq0asl((&X60Qdc_8), X60Qdc_7);
      add_2_sysvq0asl((&X60Qdc_8), (string_0_sysvq0asl){
        .bytes_0 = 8390045716468801790ull, .more_0 = (&strlit_0_I12485150905701187313_dis5o5k5u1)}
      );
      ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qdc_8);
      if  (X60QcanRaise_0) {
        result_37.fld_0 = X60QcanRaise_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_4 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        nimStrDestroy(X60Qdc_8);
        nimStrDestroy(X60Qdc_7);
        exc_0_sysvq0asl = X60QexitExc_4;
        return result_37;}
      ;
      nimStrDestroy(X60Qdc_8);
      nimStrDestroy(X60Qdc_7);}}
  ;
  TallyArray_0_talxns6pf1* X60Qlhs_4 = (&result_37.fld_1);
  eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1((*X60Qlhs_4));
  TallyArray_0_talxns6pf1 X60Qxc_6 = eQdupQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1((*a_40).d_00.tally_0);
  (*X60Qlhs_4) = X60Qxc_6;
  return result_37;}
DType_0_dtyez3dct1 dtypeAt_0_dis5o5k5u1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_41){
  DType_0_dtyez3dct1 result_39;
  switch ((*a_41).d_00.bk_0){
    case IL64(0):
    {
      {
        {
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* aX60Qh_33 = (*a_41).d_00.cpu_0;
          {
            result_39 = dtype_0_cpuy20tdr1(aX60Qh_33);
            returnLabelX60Qh_35: ;}}}}
    break;
    case IL64(1):
    {
      {
        {
          TapeArray_0_tap0nnptj1 aX60Qh_36 = (*a_41).d_00.tape_0;
          {
            result_39 = dtype_0_tap0nnptj1(aX60Qh_36);
            returnLabelX60Qh_38: ;}}}}
    break;
    case IL64(2):
    {
      {
        {
          TallyArray_0_talxns6pf1 aX60Qh_39 = (*a_41).d_00.tally_0;
          {
            result_39 = dtype_0_talxns6pf1(aX60Qh_39);
            returnLabelX60Qh_41: ;}}}}
    break;}
  return result_39;}
seq_0_Iotb7mc_alg6wab0a shapeAt_0_dis5o5k5u1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_45){
  seq_0_Iotb7mc_alg6wab0a result_40;
  {
    {
      (*(&result_40)).len_0 = IL64(0);
      (*(&result_40)).data_0 = NIM_NIL;
      returnLabelX60Qh_43: ;}}
  switch ((*a_45).d_00.bk_0){
    case IL64(0):
    {
      {
        {
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* aX60Qh_44 = (*a_45).d_00.cpu_0;
          {
            {
              {
                (*(&result_40)).len_0 = IL64(0);
                (*(&result_40)).data_0 = NIM_NIL;
                returnLabelX60Qh_48: ;}}
            result_40 = shape_0_cpuy20tdr1(aX60Qh_44);
            returnLabelX60Qh_46: ;}}}}
    break;
    case IL64(1):
    {
      {
        {
          TapeArray_0_tap0nnptj1 aX60Qh_49 = (*a_45).d_00.tape_0;
          {
            {
              {
                (*(&result_40)).len_0 = IL64(0);
                (*(&result_40)).data_0 = NIM_NIL;
                returnLabelX60Qh_53: ;}}
            result_40 = shape_0_tap0nnptj1(aX60Qh_49);
            returnLabelX60Qh_51: ;}}}}
    break;
    case IL64(2):
    {
      {
        {
          TallyArray_0_talxns6pf1 aX60Qh_54 = (*a_45).d_00.tally_0;
          {
            {
              {
                (*(&result_40)).len_0 = IL64(0);
                (*(&result_40)).data_0 = NIM_NIL;
                returnLabelX60Qh_58: ;}}
            result_40 = shape_0_talxns6pf1(aX60Qh_54);
            returnLabelX60Qh_56: ;}}}}
    break;}
  return result_40;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm loadAt_0_dis5o5k5u1(Values_0_val65rcmq1* v_1, Backend_0_dis5o5k5u1 b_13){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_41;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((&result_41));
  result_41.fld_0 = IL64(0);
  switch (b_13){
    case IL64(0):
    {
      {
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60Qx_5 = emptyCpuArray_0_cpuy20tdr1();
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_6 = (&result_41.fld_1);
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60Qtmp_8 = X60Qx_5;
        eQwasmovedQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_dis5o5k5u1((&X60Qx_5));
        void* X60Qxc_9 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm));
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_7 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*)X60Qxc_9);
        if  (X60Qtmp_7 == NIM_NIL) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_5 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_dis5o5k5u1(X60Qx_5);
          exc_0_sysvq0asl = X60QexitExc_5;
          return (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
            .fld_0 = IL64(8), .fld_1 = result_41.fld_1}
          ;}
        ;
        (*X60Qtmp_7) = (X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
          .r_00 = IL64(0), .d_00 = (Array_Obj_0_dis5o5k5u1){
            .bk_0 = IL64(0), .cpu_0 = X60Qtmp_8}}
        ;
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*X60Qlhs_6));
        (*X60Qlhs_6) = X60Qtmp_7;
        ErrorCode_0_sysvq0asl X60QcanRaise_0 = loadOn_0_Iuy8u2v_dis5o5k5u1((&(*result_41.fld_1).d_00.cpu_0), (&(*v_1)));
        if  (X60QcanRaise_0) {
          result_41.fld_0 = X60QcanRaise_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_6 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_dis5o5k5u1(X60Qx_5);
          exc_0_sysvq0asl = X60QexitExc_6;
          return result_41;}
        ;
        eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_dis5o5k5u1(X60Qx_5);}}
    break;
    case IL64(1):
    {
      {
        TapeArray_0_tap0nnptj1 X60Qx_6 = emptyTapeArray_0_tap0nnptj1();
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_9 = (&result_41.fld_1);
        TapeArray_0_tap0nnptj1 X60Qtmp_11 = X60Qx_6;
        eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&X60Qx_6));
        void* X60Qxc_10 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm));
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_10 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*)X60Qxc_10);
        if  (X60Qtmp_10 == NIM_NIL) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_7 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qx_6);
          exc_0_sysvq0asl = X60QexitExc_7;
          return (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
            .fld_0 = IL64(8), .fld_1 = result_41.fld_1}
          ;}
        ;
        (*X60Qtmp_10) = (X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
          .r_00 = IL64(0), .d_00 = (Array_Obj_0_dis5o5k5u1){
            .bk_0 = IL64(1), .tape_0 = X60Qtmp_11}}
        ;
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*X60Qlhs_9));
        (*X60Qlhs_9) = X60Qtmp_10;
        ErrorCode_0_sysvq0asl X60QcanRaise_1 = loadOn_0_Is5n8mr_dis5o5k5u1((&(*result_41.fld_1).d_00.tape_0), (&(*v_1)));
        if  (X60QcanRaise_1) {
          result_41.fld_0 = X60QcanRaise_1;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_8 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qx_6);
          exc_0_sysvq0asl = X60QexitExc_8;
          return result_41;}
        ;
        eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qx_6);}}
    break;
    case IL64(2):
    {
      {
        TallyArray_0_talxns6pf1 X60Qx_7 = emptyTallyArray_0_talxns6pf1();
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_12 = (&result_41.fld_1);
        TallyArray_0_talxns6pf1 X60Qtmp_14 = X60Qx_7;
        eQwasmovedQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1((&X60Qx_7));
        void* X60Qxc_11 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm));
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_13 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*)X60Qxc_11);
        if  (X60Qtmp_13 == NIM_NIL) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_9 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(X60Qx_7);
          exc_0_sysvq0asl = X60QexitExc_9;
          return (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
            .fld_0 = IL64(8), .fld_1 = result_41.fld_1}
          ;}
        ;
        (*X60Qtmp_13) = (X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
          .r_00 = IL64(0), .d_00 = (Array_Obj_0_dis5o5k5u1){
            .bk_0 = IL64(2), .tally_0 = X60Qtmp_14}}
        ;
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*X60Qlhs_12));
        (*X60Qlhs_12) = X60Qtmp_13;
        ErrorCode_0_sysvq0asl X60QcanRaise_2 = loadOn_0_I5h3k9b1_dis5o5k5u1((&(*result_41.fld_1).d_00.tally_0), (&(*v_1)));
        if  (X60QcanRaise_2) {
          result_41.fld_0 = X60QcanRaise_2;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_10 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(X60Qx_7);
          exc_0_sysvq0asl = X60QexitExc_10;
          return result_41;}
        ;
        eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(X60Qx_7);}}
    break;}
  return result_41;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm valuesAt_0_dis5o5k5u1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_52){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm result_42;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_dis5o5k5u1((&result_42));
  result_42.fld_0 = IL64(0);
  switch ((*a_52).d_00.bk_0){
    case IL64(0):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm X60QcanRaise_0 = valuesOn_0_Is2ial_dis5o5k5u1((*a_52).d_00.cpu_0);
        if  (X60QcanRaise_0.fld_0) {
          result_42.fld_0 = X60QcanRaise_0.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_11 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_dis5o5k5u1((&X60QcanRaise_0));
          exc_0_sysvq0asl = X60QexitExc_11;
          return result_42;}
        ;
        Values_0_val65rcmq1* X60Qlhs_15 = (&result_42.fld_1);
        eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*X60Qlhs_15)));
        (*X60Qlhs_15) = X60QcanRaise_0.fld_1;
        eQwasmovedQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&X60QcanRaise_0.fld_1));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_dis5o5k5u1((&X60QcanRaise_0));}}
    break;
    case IL64(1):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm X60QcanRaise_1 = valuesOn_0_Iyaurw01_dis5o5k5u1((*a_52).d_00.tape_0);
        if  (X60QcanRaise_1.fld_0) {
          result_42.fld_0 = X60QcanRaise_1.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_12 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_dis5o5k5u1((&X60QcanRaise_1));
          exc_0_sysvq0asl = X60QexitExc_12;
          return result_42;}
        ;
        Values_0_val65rcmq1* X60Qlhs_16 = (&result_42.fld_1);
        eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*X60Qlhs_16)));
        (*X60Qlhs_16) = X60QcanRaise_1.fld_1;
        eQwasmovedQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&X60QcanRaise_1.fld_1));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_dis5o5k5u1((&X60QcanRaise_1));}}
    break;
    case IL64(2):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm X60QcanRaise_2 = valuesOn_0_Ig8an4i_dis5o5k5u1((*a_52).d_00.tally_0);
        if  (X60QcanRaise_2.fld_0) {
          result_42.fld_0 = X60QcanRaise_2.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_13 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_dis5o5k5u1((&X60QcanRaise_2));
          exc_0_sysvq0asl = X60QexitExc_13;
          return result_42;}
        ;
        Values_0_val65rcmq1* X60Qlhs_17 = (&result_42.fld_1);
        eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*X60Qlhs_17)));
        (*X60Qlhs_17) = X60QcanRaise_2.fld_1;
        eQwasmovedQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&X60QcanRaise_2.fld_1));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_dis5o5k5u1((&X60QcanRaise_2));}}
    break;}
  return result_42;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm copyAt_0_dis5o5k5u1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_56){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_43;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_61 = (&(*(&result_43)).fld_1);
        {
          (*destX60Qh_61) = NIM_NIL;
          returnLabelX60Qh_62: ;}}
      returnLabelX60Qh_60: ;}}
  result_43.fld_0 = IL64(0);
  switch ((*a_56).d_00.bk_0){
    case IL64(0):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 made_0;
        {
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* aX60Qh_63 = (*a_56).d_00.cpu_0;
          {
            {
              {
                {
                  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_72 = (&(*(&made_0)).fld_1);
                  {
                    (*destX60Qh_72) = NIM_NIL;
                    returnLabelX60Qh_73: ;}}
                returnLabelX60Qh_71: ;}}
            made_0.fld_0 = IL64(0);
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 X60QcanRaiseX60Qh_65 = copy_0_cpuy20tdr1(aX60Qh_63);
            if  (X60QcanRaiseX60Qh_65.fld_0) {
              made_0.fld_0 = X60QcanRaiseX60Qh_65.fld_0;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_66 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              {
                {
                  {
                    X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_76 = X60QcanRaiseX60Qh_65.fld_1;
                    {
                      if  (destX60Qh_76) {
                        NB8 X60QxX60Qh_77 = arcDec_0_sysvq0asl((&(*destX60Qh_76).r_00));
                        if  (X60QxX60Qh_77) {
                          eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_76).d_00));
                          deallocFixed_0_sysvq0asl(destX60Qh_76);}
                        ;}
                      ;
                      returnLabelX60Qh_78: ;}}
                  returnLabelX60Qh_75: ;}}
              exc_0_sysvq0asl = X60QexitExcX60Qh_66;
              goto returnLabelX60Qh_69;}
            ;
            X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60QlhsX60Qh_67 = (&made_0.fld_1);
            {
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_79 = (*X60QlhsX60Qh_67);
              {
                if  (destX60Qh_79) {
                  NB8 X60QxX60Qh_80 = arcDec_0_sysvq0asl((&(*destX60Qh_79).r_00));
                  if  (X60QxX60Qh_80) {
                    eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_79).d_00));
                    deallocFixed_0_sysvq0asl(destX60Qh_79);}
                  ;}
                ;
                returnLabelX60Qh_81: ;}}
            (*X60QlhsX60Qh_67) = X60QcanRaiseX60Qh_65.fld_1;
            {
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_82 = (&X60QcanRaiseX60Qh_65.fld_1);
              {
                (*destX60Qh_82) = NIM_NIL;
                returnLabelX60Qh_83: ;}}
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_68 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                {
                  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_86 = X60QcanRaiseX60Qh_65.fld_1;
                  {
                    if  (destX60Qh_86) {
                      NB8 X60QxX60Qh_87 = arcDec_0_sysvq0asl((&(*destX60Qh_86).r_00));
                      if  (X60QxX60Qh_87) {
                        eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_86).d_00));
                        deallocFixed_0_sysvq0asl(destX60Qh_86);}
                      ;}
                    ;
                    returnLabelX60Qh_88: ;}}
                returnLabelX60Qh_85: ;}}
            exc_0_sysvq0asl = X60QexitExcX60Qh_68;
            returnLabelX60Qh_69: ;}}
        if  (made_0.fld_0) {
          result_43.fld_0 = made_0.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_14 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              {
                X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_91 = made_0.fld_1;
                {
                  if  (destX60Qh_91) {
                    NB8 X60QxX60Qh_92 = arcDec_0_sysvq0asl((&(*destX60Qh_91).r_00));
                    if  (X60QxX60Qh_92) {
                      eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_91).d_00));
                      deallocFixed_0_sysvq0asl(destX60Qh_91);}
                    ;}
                  ;
                  returnLabelX60Qh_93: ;}}
              returnLabelX60Qh_90: ;}}
          exc_0_sysvq0asl = X60QexitExc_14;
          return result_43;}
        ;
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_18 = (&result_43.fld_1);
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60Qtmp_20 = made_0.fld_1;
        {
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_94 = (&made_0.fld_1);
          {
            (*destX60Qh_94) = NIM_NIL;
            returnLabelX60Qh_95: ;}}
        void* X60Qxc_12 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm));
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_19 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*)X60Qxc_12);
        if  (X60Qtmp_19 == NIM_NIL) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_15 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              {
                X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_98 = made_0.fld_1;
                {
                  if  (destX60Qh_98) {
                    NB8 X60QxX60Qh_99 = arcDec_0_sysvq0asl((&(*destX60Qh_98).r_00));
                    if  (X60QxX60Qh_99) {
                      eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_98).d_00));
                      deallocFixed_0_sysvq0asl(destX60Qh_98);}
                    ;}
                  ;
                  returnLabelX60Qh_100: ;}}
              returnLabelX60Qh_97: ;}}
          exc_0_sysvq0asl = X60QexitExc_15;
          return (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
            .fld_0 = IL64(8), .fld_1 = result_43.fld_1}
          ;}
        ;
        (*X60Qtmp_19) = (X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
          .r_00 = IL64(0), .d_00 = (Array_Obj_0_dis5o5k5u1){
            .bk_0 = IL64(0), .cpu_0 = X60Qtmp_20}}
        ;
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_101 = (*X60Qlhs_18);
          {
            if  (destX60Qh_101) {
              NB8 X60QxX60Qh_102 = arcDec_0_sysvq0asl((&(*destX60Qh_101).r_00));
              if  (X60QxX60Qh_102) {
                {
                  Array_Obj_0_dis5o5k5u1 destX60Qh_104 = (*destX60Qh_101).d_00;
                  {
                    switch (destX60Qh_104.bk_0){
                      case IL64(0):
                      {
                        {
                          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_106 = destX60Qh_104.cpu_0;
                          {
                            if  (destX60Qh_106) {
                              NB8 X60QxX60Qh_107 = arcDec_0_sysvq0asl((&(*destX60Qh_106).r_00));
                              if  (X60QxX60Qh_107) {
                                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_106).d_00));
                                deallocFixed_0_sysvq0asl(destX60Qh_106);}
                              ;}
                            ;
                            returnLabelX60Qh_108: ;}}}
                      break;
                      case IL64(1):
                      {
                        eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_104.tape_0);}
                      break;
                      case IL64(2):
                      {
                        eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(destX60Qh_104.tally_0);}
                      break;}
                    returnLabelX60Qh_105: ;}}
                deallocFixed_0_sysvq0asl(destX60Qh_101);}
              ;}
            ;
            returnLabelX60Qh_103: ;}}
        (*X60Qlhs_18) = X60Qtmp_19;
        {
          {
            {
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_111 = made_0.fld_1;
              {
                if  (destX60Qh_111) {
                  NB8 X60QxX60Qh_112 = arcDec_0_sysvq0asl((&(*destX60Qh_111).r_00));
                  if  (X60QxX60Qh_112) {
                    eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_111).d_00));
                    deallocFixed_0_sysvq0asl(destX60Qh_111);}
                  ;}
                ;
                returnLabelX60Qh_113: ;}}
            returnLabelX60Qh_110: ;}}}}
    break;
    case IL64(1):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 made_1;
        {
          TapeArray_0_tap0nnptj1 aX60Qh_114 = (*a_56).d_00.tape_0;
          {
            {
              {
                eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&(*(&made_1)).fld_1));
                returnLabelX60Qh_122: ;}}
            made_1.fld_0 = IL64(0);
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 X60QcanRaiseX60Qh_116 = copy_0_tap0nnptj1(aX60Qh_114);
            if  (X60QcanRaiseX60Qh_116.fld_0) {
              made_1.fld_0 = X60QcanRaiseX60Qh_116.fld_0;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_117 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              {
                {
                  eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60QcanRaiseX60Qh_116.fld_1);
                  returnLabelX60Qh_124: ;}}
              exc_0_sysvq0asl = X60QexitExcX60Qh_117;
              goto returnLabelX60Qh_120;}
            ;
            TapeArray_0_tap0nnptj1* X60QlhsX60Qh_118 = (&made_1.fld_1);
            eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((*X60QlhsX60Qh_118));
            (*X60QlhsX60Qh_118) = X60QcanRaiseX60Qh_116.fld_1;
            eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&X60QcanRaiseX60Qh_116.fld_1));
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_119 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60QcanRaiseX60Qh_116.fld_1);
                returnLabelX60Qh_126: ;}}
            exc_0_sysvq0asl = X60QexitExcX60Qh_119;
            returnLabelX60Qh_120: ;}}
        if  (made_1.fld_0) {
          result_43.fld_0 = made_1.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_16 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(made_1.fld_1);
              returnLabelX60Qh_128: ;}}
          exc_0_sysvq0asl = X60QexitExc_16;
          return result_43;}
        ;
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_21 = (&result_43.fld_1);
        TapeArray_0_tap0nnptj1 X60Qtmp_23 = made_1.fld_1;
        eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&made_1.fld_1));
        void* X60Qxc_13 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm));
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_22 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*)X60Qxc_13);
        if  (X60Qtmp_22 == NIM_NIL) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_17 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(made_1.fld_1);
              returnLabelX60Qh_130: ;}}
          exc_0_sysvq0asl = X60QexitExc_17;
          return (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
            .fld_0 = IL64(8), .fld_1 = result_43.fld_1}
          ;}
        ;
        (*X60Qtmp_22) = (X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
          .r_00 = IL64(0), .d_00 = (Array_Obj_0_dis5o5k5u1){
            .bk_0 = IL64(1), .tape_0 = X60Qtmp_23}}
        ;
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_131 = (*X60Qlhs_21);
          {
            if  (destX60Qh_131) {
              NB8 X60QxX60Qh_132 = arcDec_0_sysvq0asl((&(*destX60Qh_131).r_00));
              if  (X60QxX60Qh_132) {
                {
                  Array_Obj_0_dis5o5k5u1 destX60Qh_134 = (*destX60Qh_131).d_00;
                  {
                    switch (destX60Qh_134.bk_0){
                      case IL64(0):
                      {
                        {
                          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_136 = destX60Qh_134.cpu_0;
                          {
                            if  (destX60Qh_136) {
                              NB8 X60QxX60Qh_137 = arcDec_0_sysvq0asl((&(*destX60Qh_136).r_00));
                              if  (X60QxX60Qh_137) {
                                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_136).d_00));
                                deallocFixed_0_sysvq0asl(destX60Qh_136);}
                              ;}
                            ;
                            returnLabelX60Qh_138: ;}}}
                      break;
                      case IL64(1):
                      {
                        eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_134.tape_0);}
                      break;
                      case IL64(2):
                      {
                        eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(destX60Qh_134.tally_0);}
                      break;}
                    returnLabelX60Qh_135: ;}}
                deallocFixed_0_sysvq0asl(destX60Qh_131);}
              ;}
            ;
            returnLabelX60Qh_133: ;}}
        (*X60Qlhs_21) = X60Qtmp_22;
        {
          {
            eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(made_1.fld_1);
            returnLabelX60Qh_140: ;}}}}
    break;
    case IL64(2):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 made_2;
        {
          TallyArray_0_talxns6pf1 aX60Qh_141 = (*a_56).d_00.tally_0;
          {
            {
              {
                eQwasmovedQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1((&(*(&made_2)).fld_1));
                returnLabelX60Qh_149: ;}}
            made_2.fld_0 = IL64(0);
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 X60QcanRaiseX60Qh_143 = copy_0_talxns6pf1(aX60Qh_141);
            if  (X60QcanRaiseX60Qh_143.fld_0) {
              made_2.fld_0 = X60QcanRaiseX60Qh_143.fld_0;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_144 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              {
                {
                  eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(X60QcanRaiseX60Qh_143.fld_1);
                  returnLabelX60Qh_151: ;}}
              exc_0_sysvq0asl = X60QexitExcX60Qh_144;
              goto returnLabelX60Qh_147;}
            ;
            TallyArray_0_talxns6pf1* X60QlhsX60Qh_145 = (&made_2.fld_1);
            eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1((*X60QlhsX60Qh_145));
            (*X60QlhsX60Qh_145) = X60QcanRaiseX60Qh_143.fld_1;
            eQwasmovedQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1((&X60QcanRaiseX60Qh_143.fld_1));
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_146 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(X60QcanRaiseX60Qh_143.fld_1);
                returnLabelX60Qh_153: ;}}
            exc_0_sysvq0asl = X60QexitExcX60Qh_146;
            returnLabelX60Qh_147: ;}}
        if  (made_2.fld_0) {
          result_43.fld_0 = made_2.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_18 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(made_2.fld_1);
              returnLabelX60Qh_155: ;}}
          exc_0_sysvq0asl = X60QexitExc_18;
          return result_43;}
        ;
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_24 = (&result_43.fld_1);
        TallyArray_0_talxns6pf1 X60Qtmp_26 = made_2.fld_1;
        eQwasmovedQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1((&made_2.fld_1));
        void* X60Qxc_14 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm));
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_25 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*)X60Qxc_14);
        if  (X60Qtmp_25 == NIM_NIL) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_19 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(made_2.fld_1);
              returnLabelX60Qh_157: ;}}
          exc_0_sysvq0asl = X60QexitExc_19;
          return (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
            .fld_0 = IL64(8), .fld_1 = result_43.fld_1}
          ;}
        ;
        (*X60Qtmp_25) = (X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
          .r_00 = IL64(0), .d_00 = (Array_Obj_0_dis5o5k5u1){
            .bk_0 = IL64(2), .tally_0 = X60Qtmp_26}}
        ;
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_158 = (*X60Qlhs_24);
          {
            if  (destX60Qh_158) {
              NB8 X60QxX60Qh_159 = arcDec_0_sysvq0asl((&(*destX60Qh_158).r_00));
              if  (X60QxX60Qh_159) {
                {
                  Array_Obj_0_dis5o5k5u1 destX60Qh_161 = (*destX60Qh_158).d_00;
                  {
                    switch (destX60Qh_161.bk_0){
                      case IL64(0):
                      {
                        {
                          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_163 = destX60Qh_161.cpu_0;
                          {
                            if  (destX60Qh_163) {
                              NB8 X60QxX60Qh_164 = arcDec_0_sysvq0asl((&(*destX60Qh_163).r_00));
                              if  (X60QxX60Qh_164) {
                                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_163).d_00));
                                deallocFixed_0_sysvq0asl(destX60Qh_163);}
                              ;}
                            ;
                            returnLabelX60Qh_165: ;}}}
                      break;
                      case IL64(1):
                      {
                        eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_161.tape_0);}
                      break;
                      case IL64(2):
                      {
                        eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(destX60Qh_161.tally_0);}
                      break;}
                    returnLabelX60Qh_162: ;}}
                deallocFixed_0_sysvq0asl(destX60Qh_158);}
              ;}
            ;
            returnLabelX60Qh_160: ;}}
        (*X60Qlhs_24) = X60Qtmp_25;
        {
          {
            eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(made_2.fld_1);
            returnLabelX60Qh_167: ;}}}}
    break;}
  return result_43;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm toCpuAt_0_dis5o5k5u1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_60){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_44;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_170 = (&(*(&result_44)).fld_1);
        {
          (*destX60Qh_170) = NIM_NIL;
          returnLabelX60Qh_171: ;}}
      returnLabelX60Qh_169: ;}}
  result_44.fld_0 = IL64(0);
  switch ((*a_60).d_00.bk_0){
    case IL64(0):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm X60Qx_8 = valuesAt_0_dis5o5k5u1(a_60);
        if  (X60Qx_8.fld_0) {
          result_44.fld_0 = X60Qx_8.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_20 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&X60Qx_8)).fld_1));
              returnLabelX60Qh_173: ;}}
          exc_0_sysvq0asl = X60QexitExc_20;
          return result_44;}
        ;
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = loadAt_0_dis5o5k5u1((&X60Qx_8.fld_1), IL64(0));
        if  (X60QcanRaise_0.fld_0) {
          result_44.fld_0 = X60QcanRaise_0.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_21 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_176 = X60QcanRaise_0.fld_1;
                {
                  if  (destX60Qh_176) {
                    NB8 X60QxX60Qh_177 = arcDec_0_sysvq0asl((&(*destX60Qh_176).r_00));
                    if  (X60QxX60Qh_177) {
                      {
                        Array_Obj_0_dis5o5k5u1 destX60Qh_179 = (*destX60Qh_176).d_00;
                        {
                          switch (destX60Qh_179.bk_0){
                            case IL64(0):
                            {
                              {
                                X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_181 = destX60Qh_179.cpu_0;
                                {
                                  if  (destX60Qh_181) {
                                    NB8 X60QxX60Qh_182 = arcDec_0_sysvq0asl((&(*destX60Qh_181).r_00));
                                    if  (X60QxX60Qh_182) {
                                      eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_181).d_00));
                                      deallocFixed_0_sysvq0asl(destX60Qh_181);}
                                    ;}
                                  ;
                                  returnLabelX60Qh_183: ;}}}
                            break;
                            case IL64(1):
                            {
                              eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_179.tape_0);}
                            break;
                            case IL64(2):
                            {
                              eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(destX60Qh_179.tally_0);}
                            break;}
                          returnLabelX60Qh_180: ;}}
                      deallocFixed_0_sysvq0asl(destX60Qh_176);}
                    ;}
                  ;
                  returnLabelX60Qh_178: ;}}
              returnLabelX60Qh_175: ;}}
          {
            {
              eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&X60Qx_8)).fld_1));
              returnLabelX60Qh_185: ;}}
          exc_0_sysvq0asl = X60QexitExc_21;
          return result_44;}
        ;
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_27 = (&result_44.fld_1);
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_186 = (*X60Qlhs_27);
          {
            if  (destX60Qh_186) {
              NB8 X60QxX60Qh_187 = arcDec_0_sysvq0asl((&(*destX60Qh_186).r_00));
              if  (X60QxX60Qh_187) {
                {
                  Array_Obj_0_dis5o5k5u1 destX60Qh_189 = (*destX60Qh_186).d_00;
                  {
                    switch (destX60Qh_189.bk_0){
                      case IL64(0):
                      {
                        {
                          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_191 = destX60Qh_189.cpu_0;
                          {
                            if  (destX60Qh_191) {
                              NB8 X60QxX60Qh_192 = arcDec_0_sysvq0asl((&(*destX60Qh_191).r_00));
                              if  (X60QxX60Qh_192) {
                                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_191).d_00));
                                deallocFixed_0_sysvq0asl(destX60Qh_191);}
                              ;}
                            ;
                            returnLabelX60Qh_193: ;}}}
                      break;
                      case IL64(1):
                      {
                        eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_189.tape_0);}
                      break;
                      case IL64(2):
                      {
                        eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(destX60Qh_189.tally_0);}
                      break;}
                    returnLabelX60Qh_190: ;}}
                deallocFixed_0_sysvq0asl(destX60Qh_186);}
              ;}
            ;
            returnLabelX60Qh_188: ;}}
        (*X60Qlhs_27) = X60QcanRaise_0.fld_1;
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_194 = (&X60QcanRaise_0.fld_1);
          {
            (*destX60Qh_194) = NIM_NIL;
            returnLabelX60Qh_195: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_198 = X60QcanRaise_0.fld_1;
              {
                if  (destX60Qh_198) {
                  NB8 X60QxX60Qh_199 = arcDec_0_sysvq0asl((&(*destX60Qh_198).r_00));
                  if  (X60QxX60Qh_199) {
                    {
                      Array_Obj_0_dis5o5k5u1 destX60Qh_201 = (*destX60Qh_198).d_00;
                      {
                        switch (destX60Qh_201.bk_0){
                          case IL64(0):
                          {
                            {
                              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_203 = destX60Qh_201.cpu_0;
                              {
                                if  (destX60Qh_203) {
                                  NB8 X60QxX60Qh_204 = arcDec_0_sysvq0asl((&(*destX60Qh_203).r_00));
                                  if  (X60QxX60Qh_204) {
                                    eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_203).d_00));
                                    deallocFixed_0_sysvq0asl(destX60Qh_203);}
                                  ;}
                                ;
                                returnLabelX60Qh_205: ;}}}
                          break;
                          case IL64(1):
                          {
                            eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_201.tape_0);}
                          break;
                          case IL64(2):
                          {
                            eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(destX60Qh_201.tally_0);}
                          break;}
                        returnLabelX60Qh_202: ;}}
                    deallocFixed_0_sysvq0asl(destX60Qh_198);}
                  ;}
                ;
                returnLabelX60Qh_200: ;}}
            returnLabelX60Qh_197: ;}}
        {
          {
            eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&X60Qx_8)).fld_1));
            returnLabelX60Qh_207: ;}}}}
    break;
    case IL64(1):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm X60Qx_9 = valuesAt_0_dis5o5k5u1(a_60);
        if  (X60Qx_9.fld_0) {
          result_44.fld_0 = X60Qx_9.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_22 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&X60Qx_9)).fld_1));
              returnLabelX60Qh_209: ;}}
          exc_0_sysvq0asl = X60QexitExc_22;
          return result_44;}
        ;
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = loadAt_0_dis5o5k5u1((&X60Qx_9.fld_1), IL64(0));
        if  (X60QcanRaise_1.fld_0) {
          result_44.fld_0 = X60QcanRaise_1.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_23 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_212 = X60QcanRaise_1.fld_1;
                {
                  if  (destX60Qh_212) {
                    NB8 X60QxX60Qh_213 = arcDec_0_sysvq0asl((&(*destX60Qh_212).r_00));
                    if  (X60QxX60Qh_213) {
                      {
                        Array_Obj_0_dis5o5k5u1 destX60Qh_215 = (*destX60Qh_212).d_00;
                        {
                          switch (destX60Qh_215.bk_0){
                            case IL64(0):
                            {
                              {
                                X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_217 = destX60Qh_215.cpu_0;
                                {
                                  if  (destX60Qh_217) {
                                    NB8 X60QxX60Qh_218 = arcDec_0_sysvq0asl((&(*destX60Qh_217).r_00));
                                    if  (X60QxX60Qh_218) {
                                      eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_217).d_00));
                                      deallocFixed_0_sysvq0asl(destX60Qh_217);}
                                    ;}
                                  ;
                                  returnLabelX60Qh_219: ;}}}
                            break;
                            case IL64(1):
                            {
                              eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_215.tape_0);}
                            break;
                            case IL64(2):
                            {
                              eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(destX60Qh_215.tally_0);}
                            break;}
                          returnLabelX60Qh_216: ;}}
                      deallocFixed_0_sysvq0asl(destX60Qh_212);}
                    ;}
                  ;
                  returnLabelX60Qh_214: ;}}
              returnLabelX60Qh_211: ;}}
          {
            {
              eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&X60Qx_9)).fld_1));
              returnLabelX60Qh_221: ;}}
          exc_0_sysvq0asl = X60QexitExc_23;
          return result_44;}
        ;
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_28 = (&result_44.fld_1);
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_222 = (*X60Qlhs_28);
          {
            if  (destX60Qh_222) {
              NB8 X60QxX60Qh_223 = arcDec_0_sysvq0asl((&(*destX60Qh_222).r_00));
              if  (X60QxX60Qh_223) {
                {
                  Array_Obj_0_dis5o5k5u1 destX60Qh_225 = (*destX60Qh_222).d_00;
                  {
                    switch (destX60Qh_225.bk_0){
                      case IL64(0):
                      {
                        {
                          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_227 = destX60Qh_225.cpu_0;
                          {
                            if  (destX60Qh_227) {
                              NB8 X60QxX60Qh_228 = arcDec_0_sysvq0asl((&(*destX60Qh_227).r_00));
                              if  (X60QxX60Qh_228) {
                                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_227).d_00));
                                deallocFixed_0_sysvq0asl(destX60Qh_227);}
                              ;}
                            ;
                            returnLabelX60Qh_229: ;}}}
                      break;
                      case IL64(1):
                      {
                        eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_225.tape_0);}
                      break;
                      case IL64(2):
                      {
                        eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(destX60Qh_225.tally_0);}
                      break;}
                    returnLabelX60Qh_226: ;}}
                deallocFixed_0_sysvq0asl(destX60Qh_222);}
              ;}
            ;
            returnLabelX60Qh_224: ;}}
        (*X60Qlhs_28) = X60QcanRaise_1.fld_1;
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_230 = (&X60QcanRaise_1.fld_1);
          {
            (*destX60Qh_230) = NIM_NIL;
            returnLabelX60Qh_231: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_234 = X60QcanRaise_1.fld_1;
              {
                if  (destX60Qh_234) {
                  NB8 X60QxX60Qh_235 = arcDec_0_sysvq0asl((&(*destX60Qh_234).r_00));
                  if  (X60QxX60Qh_235) {
                    {
                      Array_Obj_0_dis5o5k5u1 destX60Qh_237 = (*destX60Qh_234).d_00;
                      {
                        switch (destX60Qh_237.bk_0){
                          case IL64(0):
                          {
                            {
                              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_239 = destX60Qh_237.cpu_0;
                              {
                                if  (destX60Qh_239) {
                                  NB8 X60QxX60Qh_240 = arcDec_0_sysvq0asl((&(*destX60Qh_239).r_00));
                                  if  (X60QxX60Qh_240) {
                                    eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_239).d_00));
                                    deallocFixed_0_sysvq0asl(destX60Qh_239);}
                                  ;}
                                ;
                                returnLabelX60Qh_241: ;}}}
                          break;
                          case IL64(1):
                          {
                            eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_237.tape_0);}
                          break;
                          case IL64(2):
                          {
                            eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(destX60Qh_237.tally_0);}
                          break;}
                        returnLabelX60Qh_238: ;}}
                    deallocFixed_0_sysvq0asl(destX60Qh_234);}
                  ;}
                ;
                returnLabelX60Qh_236: ;}}
            returnLabelX60Qh_233: ;}}
        {
          {
            eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&X60Qx_9)).fld_1));
            returnLabelX60Qh_243: ;}}}}
    break;
    case IL64(2):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm X60Qx_10 = valuesAt_0_dis5o5k5u1(a_60);
        if  (X60Qx_10.fld_0) {
          result_44.fld_0 = X60Qx_10.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_24 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&X60Qx_10)).fld_1));
              returnLabelX60Qh_245: ;}}
          exc_0_sysvq0asl = X60QexitExc_24;
          return result_44;}
        ;
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_2 = loadAt_0_dis5o5k5u1((&X60Qx_10.fld_1), IL64(0));
        if  (X60QcanRaise_2.fld_0) {
          result_44.fld_0 = X60QcanRaise_2.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_25 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_248 = X60QcanRaise_2.fld_1;
                {
                  if  (destX60Qh_248) {
                    NB8 X60QxX60Qh_249 = arcDec_0_sysvq0asl((&(*destX60Qh_248).r_00));
                    if  (X60QxX60Qh_249) {
                      {
                        Array_Obj_0_dis5o5k5u1 destX60Qh_251 = (*destX60Qh_248).d_00;
                        {
                          switch (destX60Qh_251.bk_0){
                            case IL64(0):
                            {
                              {
                                X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_253 = destX60Qh_251.cpu_0;
                                {
                                  if  (destX60Qh_253) {
                                    NB8 X60QxX60Qh_254 = arcDec_0_sysvq0asl((&(*destX60Qh_253).r_00));
                                    if  (X60QxX60Qh_254) {
                                      eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_253).d_00));
                                      deallocFixed_0_sysvq0asl(destX60Qh_253);}
                                    ;}
                                  ;
                                  returnLabelX60Qh_255: ;}}}
                            break;
                            case IL64(1):
                            {
                              eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_251.tape_0);}
                            break;
                            case IL64(2):
                            {
                              eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(destX60Qh_251.tally_0);}
                            break;}
                          returnLabelX60Qh_252: ;}}
                      deallocFixed_0_sysvq0asl(destX60Qh_248);}
                    ;}
                  ;
                  returnLabelX60Qh_250: ;}}
              returnLabelX60Qh_247: ;}}
          {
            {
              eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&X60Qx_10)).fld_1));
              returnLabelX60Qh_257: ;}}
          exc_0_sysvq0asl = X60QexitExc_25;
          return result_44;}
        ;
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_29 = (&result_44.fld_1);
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_258 = (*X60Qlhs_29);
          {
            if  (destX60Qh_258) {
              NB8 X60QxX60Qh_259 = arcDec_0_sysvq0asl((&(*destX60Qh_258).r_00));
              if  (X60QxX60Qh_259) {
                {
                  Array_Obj_0_dis5o5k5u1 destX60Qh_261 = (*destX60Qh_258).d_00;
                  {
                    switch (destX60Qh_261.bk_0){
                      case IL64(0):
                      {
                        {
                          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_263 = destX60Qh_261.cpu_0;
                          {
                            if  (destX60Qh_263) {
                              NB8 X60QxX60Qh_264 = arcDec_0_sysvq0asl((&(*destX60Qh_263).r_00));
                              if  (X60QxX60Qh_264) {
                                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_263).d_00));
                                deallocFixed_0_sysvq0asl(destX60Qh_263);}
                              ;}
                            ;
                            returnLabelX60Qh_265: ;}}}
                      break;
                      case IL64(1):
                      {
                        eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_261.tape_0);}
                      break;
                      case IL64(2):
                      {
                        eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(destX60Qh_261.tally_0);}
                      break;}
                    returnLabelX60Qh_262: ;}}
                deallocFixed_0_sysvq0asl(destX60Qh_258);}
              ;}
            ;
            returnLabelX60Qh_260: ;}}
        (*X60Qlhs_29) = X60QcanRaise_2.fld_1;
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_266 = (&X60QcanRaise_2.fld_1);
          {
            (*destX60Qh_266) = NIM_NIL;
            returnLabelX60Qh_267: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_270 = X60QcanRaise_2.fld_1;
              {
                if  (destX60Qh_270) {
                  NB8 X60QxX60Qh_271 = arcDec_0_sysvq0asl((&(*destX60Qh_270).r_00));
                  if  (X60QxX60Qh_271) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_270).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_270);}
                  ;}
                ;
                returnLabelX60Qh_272: ;}}
            returnLabelX60Qh_269: ;}}
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_dis5o5k5u1((&X60Qx_10));}}
    break;}
  return result_44;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm fromCpuAt_0_dis5o5k5u1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_61, Backend_0_dis5o5k5u1 b_14){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_45;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_275 = (&(*(&result_45)).fld_1);
        {
          (*destX60Qh_275) = NIM_NIL;
          returnLabelX60Qh_276: ;}}
      returnLabelX60Qh_274: ;}}
  result_45.fld_0 = IL64(0);
  switch (b_14){
    case IL64(0):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm X60Qx_11 = valuesAt_0_dis5o5k5u1(a_61);
        if  (X60Qx_11.fld_0) {
          result_45.fld_0 = X60Qx_11.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_26 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&X60Qx_11)).fld_1));
              returnLabelX60Qh_278: ;}}
          exc_0_sysvq0asl = X60QexitExc_26;
          return result_45;}
        ;
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = loadAt_0_dis5o5k5u1((&X60Qx_11.fld_1), IL64(0));
        if  (X60QcanRaise_0.fld_0) {
          result_45.fld_0 = X60QcanRaise_0.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_27 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_281 = X60QcanRaise_0.fld_1;
                {
                  if  (destX60Qh_281) {
                    NB8 X60QxX60Qh_282 = arcDec_0_sysvq0asl((&(*destX60Qh_281).r_00));
                    if  (X60QxX60Qh_282) {
                      {
                        Array_Obj_0_dis5o5k5u1 destX60Qh_284 = (*destX60Qh_281).d_00;
                        {
                          switch (destX60Qh_284.bk_0){
                            case IL64(0):
                            {
                              {
                                X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_286 = destX60Qh_284.cpu_0;
                                {
                                  if  (destX60Qh_286) {
                                    NB8 X60QxX60Qh_287 = arcDec_0_sysvq0asl((&(*destX60Qh_286).r_00));
                                    if  (X60QxX60Qh_287) {
                                      eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_286).d_00));
                                      deallocFixed_0_sysvq0asl(destX60Qh_286);}
                                    ;}
                                  ;
                                  returnLabelX60Qh_288: ;}}}
                            break;
                            case IL64(1):
                            {
                              eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_284.tape_0);}
                            break;
                            case IL64(2):
                            {
                              eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(destX60Qh_284.tally_0);}
                            break;}
                          returnLabelX60Qh_285: ;}}
                      deallocFixed_0_sysvq0asl(destX60Qh_281);}
                    ;}
                  ;
                  returnLabelX60Qh_283: ;}}
              returnLabelX60Qh_280: ;}}
          {
            {
              eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&X60Qx_11)).fld_1));
              returnLabelX60Qh_290: ;}}
          exc_0_sysvq0asl = X60QexitExc_27;
          return result_45;}
        ;
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_30 = (&result_45.fld_1);
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_291 = (*X60Qlhs_30);
          {
            if  (destX60Qh_291) {
              NB8 X60QxX60Qh_292 = arcDec_0_sysvq0asl((&(*destX60Qh_291).r_00));
              if  (X60QxX60Qh_292) {
                {
                  Array_Obj_0_dis5o5k5u1 destX60Qh_294 = (*destX60Qh_291).d_00;
                  {
                    switch (destX60Qh_294.bk_0){
                      case IL64(0):
                      {
                        {
                          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_296 = destX60Qh_294.cpu_0;
                          {
                            if  (destX60Qh_296) {
                              NB8 X60QxX60Qh_297 = arcDec_0_sysvq0asl((&(*destX60Qh_296).r_00));
                              if  (X60QxX60Qh_297) {
                                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_296).d_00));
                                deallocFixed_0_sysvq0asl(destX60Qh_296);}
                              ;}
                            ;
                            returnLabelX60Qh_298: ;}}}
                      break;
                      case IL64(1):
                      {
                        eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_294.tape_0);}
                      break;
                      case IL64(2):
                      {
                        eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(destX60Qh_294.tally_0);}
                      break;}
                    returnLabelX60Qh_295: ;}}
                deallocFixed_0_sysvq0asl(destX60Qh_291);}
              ;}
            ;
            returnLabelX60Qh_293: ;}}
        (*X60Qlhs_30) = X60QcanRaise_0.fld_1;
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_299 = (&X60QcanRaise_0.fld_1);
          {
            (*destX60Qh_299) = NIM_NIL;
            returnLabelX60Qh_300: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_303 = X60QcanRaise_0.fld_1;
              {
                if  (destX60Qh_303) {
                  NB8 X60QxX60Qh_304 = arcDec_0_sysvq0asl((&(*destX60Qh_303).r_00));
                  if  (X60QxX60Qh_304) {
                    {
                      Array_Obj_0_dis5o5k5u1 destX60Qh_306 = (*destX60Qh_303).d_00;
                      {
                        switch (destX60Qh_306.bk_0){
                          case IL64(0):
                          {
                            {
                              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_308 = destX60Qh_306.cpu_0;
                              {
                                if  (destX60Qh_308) {
                                  NB8 X60QxX60Qh_309 = arcDec_0_sysvq0asl((&(*destX60Qh_308).r_00));
                                  if  (X60QxX60Qh_309) {
                                    eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_308).d_00));
                                    deallocFixed_0_sysvq0asl(destX60Qh_308);}
                                  ;}
                                ;
                                returnLabelX60Qh_310: ;}}}
                          break;
                          case IL64(1):
                          {
                            eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_306.tape_0);}
                          break;
                          case IL64(2):
                          {
                            eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(destX60Qh_306.tally_0);}
                          break;}
                        returnLabelX60Qh_307: ;}}
                    deallocFixed_0_sysvq0asl(destX60Qh_303);}
                  ;}
                ;
                returnLabelX60Qh_305: ;}}
            returnLabelX60Qh_302: ;}}
        {
          {
            eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&X60Qx_11)).fld_1));
            returnLabelX60Qh_312: ;}}}}
    break;
    case IL64(1):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm X60Qx_12 = valuesAt_0_dis5o5k5u1(a_61);
        if  (X60Qx_12.fld_0) {
          result_45.fld_0 = X60Qx_12.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_28 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&X60Qx_12)).fld_1));
              returnLabelX60Qh_314: ;}}
          exc_0_sysvq0asl = X60QexitExc_28;
          return result_45;}
        ;
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = loadAt_0_dis5o5k5u1((&X60Qx_12.fld_1), IL64(1));
        if  (X60QcanRaise_1.fld_0) {
          result_45.fld_0 = X60QcanRaise_1.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_29 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_317 = X60QcanRaise_1.fld_1;
                {
                  if  (destX60Qh_317) {
                    NB8 X60QxX60Qh_318 = arcDec_0_sysvq0asl((&(*destX60Qh_317).r_00));
                    if  (X60QxX60Qh_318) {
                      {
                        Array_Obj_0_dis5o5k5u1 destX60Qh_320 = (*destX60Qh_317).d_00;
                        {
                          switch (destX60Qh_320.bk_0){
                            case IL64(0):
                            {
                              {
                                X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_322 = destX60Qh_320.cpu_0;
                                {
                                  if  (destX60Qh_322) {
                                    NB8 X60QxX60Qh_323 = arcDec_0_sysvq0asl((&(*destX60Qh_322).r_00));
                                    if  (X60QxX60Qh_323) {
                                      eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_322).d_00));
                                      deallocFixed_0_sysvq0asl(destX60Qh_322);}
                                    ;}
                                  ;
                                  returnLabelX60Qh_324: ;}}}
                            break;
                            case IL64(1):
                            {
                              eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_320.tape_0);}
                            break;
                            case IL64(2):
                            {
                              eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(destX60Qh_320.tally_0);}
                            break;}
                          returnLabelX60Qh_321: ;}}
                      deallocFixed_0_sysvq0asl(destX60Qh_317);}
                    ;}
                  ;
                  returnLabelX60Qh_319: ;}}
              returnLabelX60Qh_316: ;}}
          {
            {
              eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&X60Qx_12)).fld_1));
              returnLabelX60Qh_326: ;}}
          exc_0_sysvq0asl = X60QexitExc_29;
          return result_45;}
        ;
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_31 = (&result_45.fld_1);
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_327 = (*X60Qlhs_31);
          {
            if  (destX60Qh_327) {
              NB8 X60QxX60Qh_328 = arcDec_0_sysvq0asl((&(*destX60Qh_327).r_00));
              if  (X60QxX60Qh_328) {
                {
                  Array_Obj_0_dis5o5k5u1 destX60Qh_330 = (*destX60Qh_327).d_00;
                  {
                    switch (destX60Qh_330.bk_0){
                      case IL64(0):
                      {
                        {
                          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_332 = destX60Qh_330.cpu_0;
                          {
                            if  (destX60Qh_332) {
                              NB8 X60QxX60Qh_333 = arcDec_0_sysvq0asl((&(*destX60Qh_332).r_00));
                              if  (X60QxX60Qh_333) {
                                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_332).d_00));
                                deallocFixed_0_sysvq0asl(destX60Qh_332);}
                              ;}
                            ;
                            returnLabelX60Qh_334: ;}}}
                      break;
                      case IL64(1):
                      {
                        eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_330.tape_0);}
                      break;
                      case IL64(2):
                      {
                        eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(destX60Qh_330.tally_0);}
                      break;}
                    returnLabelX60Qh_331: ;}}
                deallocFixed_0_sysvq0asl(destX60Qh_327);}
              ;}
            ;
            returnLabelX60Qh_329: ;}}
        (*X60Qlhs_31) = X60QcanRaise_1.fld_1;
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_335 = (&X60QcanRaise_1.fld_1);
          {
            (*destX60Qh_335) = NIM_NIL;
            returnLabelX60Qh_336: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_339 = X60QcanRaise_1.fld_1;
              {
                if  (destX60Qh_339) {
                  NB8 X60QxX60Qh_340 = arcDec_0_sysvq0asl((&(*destX60Qh_339).r_00));
                  if  (X60QxX60Qh_340) {
                    {
                      Array_Obj_0_dis5o5k5u1 destX60Qh_342 = (*destX60Qh_339).d_00;
                      {
                        switch (destX60Qh_342.bk_0){
                          case IL64(0):
                          {
                            {
                              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_344 = destX60Qh_342.cpu_0;
                              {
                                if  (destX60Qh_344) {
                                  NB8 X60QxX60Qh_345 = arcDec_0_sysvq0asl((&(*destX60Qh_344).r_00));
                                  if  (X60QxX60Qh_345) {
                                    eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_344).d_00));
                                    deallocFixed_0_sysvq0asl(destX60Qh_344);}
                                  ;}
                                ;
                                returnLabelX60Qh_346: ;}}}
                          break;
                          case IL64(1):
                          {
                            eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_342.tape_0);}
                          break;
                          case IL64(2):
                          {
                            eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(destX60Qh_342.tally_0);}
                          break;}
                        returnLabelX60Qh_343: ;}}
                    deallocFixed_0_sysvq0asl(destX60Qh_339);}
                  ;}
                ;
                returnLabelX60Qh_341: ;}}
            returnLabelX60Qh_338: ;}}
        {
          {
            eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&X60Qx_12)).fld_1));
            returnLabelX60Qh_348: ;}}}}
    break;
    case IL64(2):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm X60Qx_13 = valuesAt_0_dis5o5k5u1(a_61);
        if  (X60Qx_13.fld_0) {
          result_45.fld_0 = X60Qx_13.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_30 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&X60Qx_13)).fld_1));
              returnLabelX60Qh_350: ;}}
          exc_0_sysvq0asl = X60QexitExc_30;
          return result_45;}
        ;
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_2 = loadAt_0_dis5o5k5u1((&X60Qx_13.fld_1), IL64(2));
        if  (X60QcanRaise_2.fld_0) {
          result_45.fld_0 = X60QcanRaise_2.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_31 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_353 = X60QcanRaise_2.fld_1;
                {
                  if  (destX60Qh_353) {
                    NB8 X60QxX60Qh_354 = arcDec_0_sysvq0asl((&(*destX60Qh_353).r_00));
                    if  (X60QxX60Qh_354) {
                      {
                        Array_Obj_0_dis5o5k5u1 destX60Qh_356 = (*destX60Qh_353).d_00;
                        {
                          switch (destX60Qh_356.bk_0){
                            case IL64(0):
                            {
                              {
                                X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_358 = destX60Qh_356.cpu_0;
                                {
                                  if  (destX60Qh_358) {
                                    NB8 X60QxX60Qh_359 = arcDec_0_sysvq0asl((&(*destX60Qh_358).r_00));
                                    if  (X60QxX60Qh_359) {
                                      eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_358).d_00));
                                      deallocFixed_0_sysvq0asl(destX60Qh_358);}
                                    ;}
                                  ;
                                  returnLabelX60Qh_360: ;}}}
                            break;
                            case IL64(1):
                            {
                              eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_356.tape_0);}
                            break;
                            case IL64(2):
                            {
                              eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(destX60Qh_356.tally_0);}
                            break;}
                          returnLabelX60Qh_357: ;}}
                      deallocFixed_0_sysvq0asl(destX60Qh_353);}
                    ;}
                  ;
                  returnLabelX60Qh_355: ;}}
              returnLabelX60Qh_352: ;}}
          {
            {
              eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&X60Qx_13)).fld_1));
              returnLabelX60Qh_362: ;}}
          exc_0_sysvq0asl = X60QexitExc_31;
          return result_45;}
        ;
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_32 = (&result_45.fld_1);
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_363 = (*X60Qlhs_32);
          {
            if  (destX60Qh_363) {
              NB8 X60QxX60Qh_364 = arcDec_0_sysvq0asl((&(*destX60Qh_363).r_00));
              if  (X60QxX60Qh_364) {
                {
                  Array_Obj_0_dis5o5k5u1 destX60Qh_366 = (*destX60Qh_363).d_00;
                  {
                    switch (destX60Qh_366.bk_0){
                      case IL64(0):
                      {
                        {
                          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_368 = destX60Qh_366.cpu_0;
                          {
                            if  (destX60Qh_368) {
                              NB8 X60QxX60Qh_369 = arcDec_0_sysvq0asl((&(*destX60Qh_368).r_00));
                              if  (X60QxX60Qh_369) {
                                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_368).d_00));
                                deallocFixed_0_sysvq0asl(destX60Qh_368);}
                              ;}
                            ;
                            returnLabelX60Qh_370: ;}}}
                      break;
                      case IL64(1):
                      {
                        eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_366.tape_0);}
                      break;
                      case IL64(2):
                      {
                        eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(destX60Qh_366.tally_0);}
                      break;}
                    returnLabelX60Qh_367: ;}}
                deallocFixed_0_sysvq0asl(destX60Qh_363);}
              ;}
            ;
            returnLabelX60Qh_365: ;}}
        (*X60Qlhs_32) = X60QcanRaise_2.fld_1;
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_371 = (&X60QcanRaise_2.fld_1);
          {
            (*destX60Qh_371) = NIM_NIL;
            returnLabelX60Qh_372: ;}}
        {
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_375 = X60QcanRaise_2.fld_1;
              {
                if  (destX60Qh_375) {
                  NB8 X60QxX60Qh_376 = arcDec_0_sysvq0asl((&(*destX60Qh_375).r_00));
                  if  (X60QxX60Qh_376) {
                    eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_375).d_00);
                    deallocFixed_0_sysvq0asl(destX60Qh_375);}
                  ;}
                ;
                returnLabelX60Qh_377: ;}}
            returnLabelX60Qh_374: ;}}
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_dis5o5k5u1((&X60Qx_13));}}
    break;}
  return result_45;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm filledAt_0_dis5o5k5u1(DType_0_dtyez3dct1 dtype_2, seq_0_Iotb7mc_alg6wab0a shape_3, Scalar_0_scaaox7jj* s_2, Backend_0_dis5o5k5u1 b_15){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_46;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_380 = (&(*(&result_46)).fld_1);
        {
          (*destX60Qh_380) = NIM_NIL;
          returnLabelX60Qh_381: ;}}
      returnLabelX60Qh_379: ;}}
  result_46.fld_0 = IL64(0);
  switch (b_15){
    case IL64(0):
    {
      {
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60Qx_14 = emptyCpuArray_0_cpuy20tdr1();
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_33 = (&result_46.fld_1);
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60Qtmp_35 = X60Qx_14;
        {
          {
            (*(&X60Qx_14)) = NIM_NIL;
            returnLabelX60Qh_383: ;}}
        void* X60Qxc_15 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm));
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_34 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*)X60Qxc_15);
        if  (X60Qtmp_34 == NIM_NIL) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_32 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              if  (X60Qx_14) {
                NB8 X60QxX60Qh_385 = arcDec_0_sysvq0asl((&(*X60Qx_14).r_00));
                if  (X60QxX60Qh_385) {
                  eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*X60Qx_14).d_00));
                  deallocFixed_0_sysvq0asl(X60Qx_14);}
                ;}
              ;
              returnLabelX60Qh_386: ;}}
          exc_0_sysvq0asl = X60QexitExc_32;
          return (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
            .fld_0 = IL64(8), .fld_1 = result_46.fld_1}
          ;}
        ;
        (*X60Qtmp_34) = (X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
          .r_00 = IL64(0), .d_00 = (Array_Obj_0_dis5o5k5u1){
            .bk_0 = IL64(0), .cpu_0 = X60Qtmp_35}}
        ;
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_387 = (*X60Qlhs_33);
          {
            if  (destX60Qh_387) {
              NB8 X60QxX60Qh_388 = arcDec_0_sysvq0asl((&(*destX60Qh_387).r_00));
              if  (X60QxX60Qh_388) {
                {
                  Array_Obj_0_dis5o5k5u1 destX60Qh_390 = (*destX60Qh_387).d_00;
                  {
                    switch (destX60Qh_390.bk_0){
                      case IL64(0):
                      {
                        {
                          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_392 = destX60Qh_390.cpu_0;
                          {
                            if  (destX60Qh_392) {
                              NB8 X60QxX60Qh_393 = arcDec_0_sysvq0asl((&(*destX60Qh_392).r_00));
                              if  (X60QxX60Qh_393) {
                                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_392).d_00));
                                deallocFixed_0_sysvq0asl(destX60Qh_392);}
                              ;}
                            ;
                            returnLabelX60Qh_394: ;}}}
                      break;
                      case IL64(1):
                      {
                        eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_390.tape_0);}
                      break;
                      case IL64(2):
                      {
                        eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(destX60Qh_390.tally_0);}
                      break;}
                    returnLabelX60Qh_391: ;}}
                deallocFixed_0_sysvq0asl(destX60Qh_387);}
              ;}
            ;
            returnLabelX60Qh_389: ;}}
        (*X60Qlhs_33) = X60Qtmp_34;
        ErrorCode_0_sysvq0asl X60QcanRaise_0;
        {
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** aX60Qh_395 = (&(*result_46.fld_1).d_00.cpu_0);
          Scalar_0_scaaox7jj* sX60Qh_398 = (&(*s_2));
          {
            ErrorCode_0_sysvq0asl X60QcanRaiseX60Qh_399 = fill_0_cpuy20tdr1(aX60Qh_395, dtype_2, shape_3, (&(*sX60Qh_398)));
            if  (X60QcanRaiseX60Qh_399) {
              X60QcanRaise_0 = X60QcanRaiseX60Qh_399;
              goto returnLabelX60Qh_400;}
            ;
            X60QcanRaise_0 = IL64(0);
            returnLabelX60Qh_400: ;}}
        if  (X60QcanRaise_0) {
          result_46.fld_0 = X60QcanRaise_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_33 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              if  (X60Qx_14) {
                NB8 X60QxX60Qh_402 = arcDec_0_sysvq0asl((&(*X60Qx_14).r_00));
                if  (X60QxX60Qh_402) {
                  eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*X60Qx_14).d_00));
                  deallocFixed_0_sysvq0asl(X60Qx_14);}
                ;}
              ;
              returnLabelX60Qh_403: ;}}
          exc_0_sysvq0asl = X60QexitExc_33;
          return result_46;}
        ;
        {
          {
            if  (X60Qx_14) {
              NB8 X60QxX60Qh_405 = arcDec_0_sysvq0asl((&(*X60Qx_14).r_00));
              if  (X60QxX60Qh_405) {
                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*X60Qx_14).d_00));
                deallocFixed_0_sysvq0asl(X60Qx_14);}
              ;}
            ;
            returnLabelX60Qh_406: ;}}}}
    break;
    case IL64(1):
    {
      {
        TapeArray_0_tap0nnptj1 X60Qx_15 = emptyTapeArray_0_tap0nnptj1();
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_36 = (&result_46.fld_1);
        TapeArray_0_tap0nnptj1 X60Qtmp_38 = X60Qx_15;
        eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&X60Qx_15));
        void* X60Qxc_16 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm));
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_37 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*)X60Qxc_16);
        if  (X60Qtmp_37 == NIM_NIL) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_34 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qx_15);
          exc_0_sysvq0asl = X60QexitExc_34;
          return (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
            .fld_0 = IL64(8), .fld_1 = result_46.fld_1}
          ;}
        ;
        (*X60Qtmp_37) = (X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
          .r_00 = IL64(0), .d_00 = (Array_Obj_0_dis5o5k5u1){
            .bk_0 = IL64(1), .tape_0 = X60Qtmp_38}}
        ;
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_407 = (*X60Qlhs_36);
          {
            if  (destX60Qh_407) {
              NB8 X60QxX60Qh_408 = arcDec_0_sysvq0asl((&(*destX60Qh_407).r_00));
              if  (X60QxX60Qh_408) {
                {
                  Array_Obj_0_dis5o5k5u1 destX60Qh_410 = (*destX60Qh_407).d_00;
                  {
                    switch (destX60Qh_410.bk_0){
                      case IL64(0):
                      {
                        {
                          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_412 = destX60Qh_410.cpu_0;
                          {
                            if  (destX60Qh_412) {
                              NB8 X60QxX60Qh_413 = arcDec_0_sysvq0asl((&(*destX60Qh_412).r_00));
                              if  (X60QxX60Qh_413) {
                                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_412).d_00));
                                deallocFixed_0_sysvq0asl(destX60Qh_412);}
                              ;}
                            ;
                            returnLabelX60Qh_414: ;}}}
                      break;
                      case IL64(1):
                      {
                        eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_410.tape_0);}
                      break;
                      case IL64(2):
                      {
                        eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(destX60Qh_410.tally_0);}
                      break;}
                    returnLabelX60Qh_411: ;}}
                deallocFixed_0_sysvq0asl(destX60Qh_407);}
              ;}
            ;
            returnLabelX60Qh_409: ;}}
        (*X60Qlhs_36) = X60Qtmp_37;
        ErrorCode_0_sysvq0asl X60QcanRaise_1;
        {
          TapeArray_0_tap0nnptj1* aX60Qh_415 = (&(*result_46.fld_1).d_00.tape_0);
          Scalar_0_scaaox7jj* sX60Qh_418 = (&(*s_2));
          {
            ErrorCode_0_sysvq0asl X60QcanRaiseX60Qh_419 = fill_0_tap0nnptj1(aX60Qh_415, dtype_2, shape_3, (&(*sX60Qh_418)));
            if  (X60QcanRaiseX60Qh_419) {
              X60QcanRaise_1 = X60QcanRaiseX60Qh_419;
              goto returnLabelX60Qh_420;}
            ;
            X60QcanRaise_1 = IL64(0);
            returnLabelX60Qh_420: ;}}
        if  (X60QcanRaise_1) {
          result_46.fld_0 = X60QcanRaise_1;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_35 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qx_15);
          exc_0_sysvq0asl = X60QexitExc_35;
          return result_46;}
        ;
        eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qx_15);}}
    break;
    case IL64(2):
    {
      {
        TallyArray_0_talxns6pf1 X60Qx_16 = emptyTallyArray_0_talxns6pf1();
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_39 = (&result_46.fld_1);
        TallyArray_0_talxns6pf1 X60Qtmp_41 = X60Qx_16;
        eQwasmovedQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1((&X60Qx_16));
        void* X60Qxc_17 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm));
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_40 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*)X60Qxc_17);
        if  (X60Qtmp_40 == NIM_NIL) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_36 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(X60Qx_16);
          exc_0_sysvq0asl = X60QexitExc_36;
          return (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
            .fld_0 = IL64(8), .fld_1 = result_46.fld_1}
          ;}
        ;
        (*X60Qtmp_40) = (X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
          .r_00 = IL64(0), .d_00 = (Array_Obj_0_dis5o5k5u1){
            .bk_0 = IL64(2), .tally_0 = X60Qtmp_41}}
        ;
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_421 = (*X60Qlhs_39);
          {
            if  (destX60Qh_421) {
              NB8 X60QxX60Qh_422 = arcDec_0_sysvq0asl((&(*destX60Qh_421).r_00));
              if  (X60QxX60Qh_422) {
                {
                  Array_Obj_0_dis5o5k5u1 destX60Qh_424 = (*destX60Qh_421).d_00;
                  {
                    switch (destX60Qh_424.bk_0){
                      case IL64(0):
                      {
                        {
                          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_426 = destX60Qh_424.cpu_0;
                          {
                            if  (destX60Qh_426) {
                              NB8 X60QxX60Qh_427 = arcDec_0_sysvq0asl((&(*destX60Qh_426).r_00));
                              if  (X60QxX60Qh_427) {
                                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_426).d_00));
                                deallocFixed_0_sysvq0asl(destX60Qh_426);}
                              ;}
                            ;
                            returnLabelX60Qh_428: ;}}}
                      break;
                      case IL64(1):
                      {
                        eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_424.tape_0);}
                      break;
                      case IL64(2):
                      {
                        eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(destX60Qh_424.tally_0);}
                      break;}
                    returnLabelX60Qh_425: ;}}
                deallocFixed_0_sysvq0asl(destX60Qh_421);}
              ;}
            ;
            returnLabelX60Qh_423: ;}}
        (*X60Qlhs_39) = X60Qtmp_40;
        ErrorCode_0_sysvq0asl X60QcanRaise_2;
        {
          TallyArray_0_talxns6pf1* aX60Qh_429 = (&(*result_46.fld_1).d_00.tally_0);
          Scalar_0_scaaox7jj* sX60Qh_432 = (&(*s_2));
          {
            ErrorCode_0_sysvq0asl X60QcanRaiseX60Qh_433 = fill_0_talxns6pf1(aX60Qh_429, dtype_2, shape_3, (&(*sX60Qh_432)));
            if  (X60QcanRaiseX60Qh_433) {
              X60QcanRaise_2 = X60QcanRaiseX60Qh_433;
              goto returnLabelX60Qh_434;}
            ;
            X60QcanRaise_2 = IL64(0);
            returnLabelX60Qh_434: ;}}
        if  (X60QcanRaise_2) {
          result_46.fld_0 = X60QcanRaise_2;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_37 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(X60Qx_16);
          exc_0_sysvq0asl = X60QexitExc_37;
          return result_46;}
        ;
        eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(X60Qx_16);}}
    break;}
  return result_46;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm unaryAt_0_dis5o5k5u1(UnaryOp_0_opsouyxpu op_6, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_65){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_47;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_437 = (&(*(&result_47)).fld_1);
        {
          (*destX60Qh_437) = NIM_NIL;
          returnLabelX60Qh_438: ;}}
      returnLabelX60Qh_436: ;}}
  result_47.fld_0 = IL64(0);
  switch ((*a_65).d_00.bk_0){
    case IL64(0):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 made_3;
        {
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* aX60Qh_440 = (*a_65).d_00.cpu_0;
          {
            {
              {
                {
                  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_449 = (&(*(&made_3)).fld_1);
                  {
                    (*destX60Qh_449) = NIM_NIL;
                    returnLabelX60Qh_450: ;}}
                returnLabelX60Qh_448: ;}}
            made_3.fld_0 = IL64(0);
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 X60QcanRaiseX60Qh_442 = unary_0_cpuy20tdr1(op_6, aX60Qh_440);
            if  (X60QcanRaiseX60Qh_442.fld_0) {
              made_3.fld_0 = X60QcanRaiseX60Qh_442.fld_0;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_443 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              {
                {
                  {
                    X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_453 = X60QcanRaiseX60Qh_442.fld_1;
                    {
                      if  (destX60Qh_453) {
                        NB8 X60QxX60Qh_454 = arcDec_0_sysvq0asl((&(*destX60Qh_453).r_00));
                        if  (X60QxX60Qh_454) {
                          eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_453).d_00));
                          deallocFixed_0_sysvq0asl(destX60Qh_453);}
                        ;}
                      ;
                      returnLabelX60Qh_455: ;}}
                  returnLabelX60Qh_452: ;}}
              exc_0_sysvq0asl = X60QexitExcX60Qh_443;
              goto returnLabelX60Qh_446;}
            ;
            X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60QlhsX60Qh_444 = (&made_3.fld_1);
            {
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_456 = (*X60QlhsX60Qh_444);
              {
                if  (destX60Qh_456) {
                  NB8 X60QxX60Qh_457 = arcDec_0_sysvq0asl((&(*destX60Qh_456).r_00));
                  if  (X60QxX60Qh_457) {
                    eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_456).d_00));
                    deallocFixed_0_sysvq0asl(destX60Qh_456);}
                  ;}
                ;
                returnLabelX60Qh_458: ;}}
            (*X60QlhsX60Qh_444) = X60QcanRaiseX60Qh_442.fld_1;
            {
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_459 = (&X60QcanRaiseX60Qh_442.fld_1);
              {
                (*destX60Qh_459) = NIM_NIL;
                returnLabelX60Qh_460: ;}}
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_445 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                {
                  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_463 = X60QcanRaiseX60Qh_442.fld_1;
                  {
                    if  (destX60Qh_463) {
                      NB8 X60QxX60Qh_464 = arcDec_0_sysvq0asl((&(*destX60Qh_463).r_00));
                      if  (X60QxX60Qh_464) {
                        eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_463).d_00));
                        deallocFixed_0_sysvq0asl(destX60Qh_463);}
                      ;}
                    ;
                    returnLabelX60Qh_465: ;}}
                returnLabelX60Qh_462: ;}}
            exc_0_sysvq0asl = X60QexitExcX60Qh_445;
            returnLabelX60Qh_446: ;}}
        if  (made_3.fld_0) {
          result_47.fld_0 = made_3.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_38 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              {
                X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_468 = made_3.fld_1;
                {
                  if  (destX60Qh_468) {
                    NB8 X60QxX60Qh_469 = arcDec_0_sysvq0asl((&(*destX60Qh_468).r_00));
                    if  (X60QxX60Qh_469) {
                      eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_468).d_00));
                      deallocFixed_0_sysvq0asl(destX60Qh_468);}
                    ;}
                  ;
                  returnLabelX60Qh_470: ;}}
              returnLabelX60Qh_467: ;}}
          exc_0_sysvq0asl = X60QexitExc_38;
          return result_47;}
        ;
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_42 = (&result_47.fld_1);
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60Qtmp_44 = made_3.fld_1;
        {
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_471 = (&made_3.fld_1);
          {
            (*destX60Qh_471) = NIM_NIL;
            returnLabelX60Qh_472: ;}}
        void* X60Qxc_18 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm));
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_43 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*)X60Qxc_18);
        if  (X60Qtmp_43 == NIM_NIL) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_39 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              {
                X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_475 = made_3.fld_1;
                {
                  if  (destX60Qh_475) {
                    NB8 X60QxX60Qh_476 = arcDec_0_sysvq0asl((&(*destX60Qh_475).r_00));
                    if  (X60QxX60Qh_476) {
                      eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_475).d_00));
                      deallocFixed_0_sysvq0asl(destX60Qh_475);}
                    ;}
                  ;
                  returnLabelX60Qh_477: ;}}
              returnLabelX60Qh_474: ;}}
          exc_0_sysvq0asl = X60QexitExc_39;
          return (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
            .fld_0 = IL64(8), .fld_1 = result_47.fld_1}
          ;}
        ;
        (*X60Qtmp_43) = (X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
          .r_00 = IL64(0), .d_00 = (Array_Obj_0_dis5o5k5u1){
            .bk_0 = IL64(0), .cpu_0 = X60Qtmp_44}}
        ;
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_478 = (*X60Qlhs_42);
          {
            if  (destX60Qh_478) {
              NB8 X60QxX60Qh_479 = arcDec_0_sysvq0asl((&(*destX60Qh_478).r_00));
              if  (X60QxX60Qh_479) {
                {
                  Array_Obj_0_dis5o5k5u1 destX60Qh_481 = (*destX60Qh_478).d_00;
                  {
                    switch (destX60Qh_481.bk_0){
                      case IL64(0):
                      {
                        {
                          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_483 = destX60Qh_481.cpu_0;
                          {
                            if  (destX60Qh_483) {
                              NB8 X60QxX60Qh_484 = arcDec_0_sysvq0asl((&(*destX60Qh_483).r_00));
                              if  (X60QxX60Qh_484) {
                                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_483).d_00));
                                deallocFixed_0_sysvq0asl(destX60Qh_483);}
                              ;}
                            ;
                            returnLabelX60Qh_485: ;}}}
                      break;
                      case IL64(1):
                      {
                        eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_481.tape_0);}
                      break;
                      case IL64(2):
                      {
                        eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(destX60Qh_481.tally_0);}
                      break;}
                    returnLabelX60Qh_482: ;}}
                deallocFixed_0_sysvq0asl(destX60Qh_478);}
              ;}
            ;
            returnLabelX60Qh_480: ;}}
        (*X60Qlhs_42) = X60Qtmp_43;
        {
          {
            {
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_488 = made_3.fld_1;
              {
                if  (destX60Qh_488) {
                  NB8 X60QxX60Qh_489 = arcDec_0_sysvq0asl((&(*destX60Qh_488).r_00));
                  if  (X60QxX60Qh_489) {
                    eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_488).d_00));
                    deallocFixed_0_sysvq0asl(destX60Qh_488);}
                  ;}
                ;
                returnLabelX60Qh_490: ;}}
            returnLabelX60Qh_487: ;}}}}
    break;
    case IL64(1):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 made_4;
        {
          TapeArray_0_tap0nnptj1 aX60Qh_492 = (*a_65).d_00.tape_0;
          {
            {
              {
                eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&(*(&made_4)).fld_1));
                returnLabelX60Qh_500: ;}}
            made_4.fld_0 = IL64(0);
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 X60QcanRaiseX60Qh_494 = unary_0_tap0nnptj1(op_6, aX60Qh_492);
            if  (X60QcanRaiseX60Qh_494.fld_0) {
              made_4.fld_0 = X60QcanRaiseX60Qh_494.fld_0;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_495 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              {
                {
                  eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60QcanRaiseX60Qh_494.fld_1);
                  returnLabelX60Qh_502: ;}}
              exc_0_sysvq0asl = X60QexitExcX60Qh_495;
              goto returnLabelX60Qh_498;}
            ;
            TapeArray_0_tap0nnptj1* X60QlhsX60Qh_496 = (&made_4.fld_1);
            eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((*X60QlhsX60Qh_496));
            (*X60QlhsX60Qh_496) = X60QcanRaiseX60Qh_494.fld_1;
            eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&X60QcanRaiseX60Qh_494.fld_1));
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_497 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60QcanRaiseX60Qh_494.fld_1);
                returnLabelX60Qh_504: ;}}
            exc_0_sysvq0asl = X60QexitExcX60Qh_497;
            returnLabelX60Qh_498: ;}}
        if  (made_4.fld_0) {
          result_47.fld_0 = made_4.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_40 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(made_4.fld_1);
              returnLabelX60Qh_506: ;}}
          exc_0_sysvq0asl = X60QexitExc_40;
          return result_47;}
        ;
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_45 = (&result_47.fld_1);
        TapeArray_0_tap0nnptj1 X60Qtmp_47 = made_4.fld_1;
        eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&made_4.fld_1));
        void* X60Qxc_19 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm));
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_46 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*)X60Qxc_19);
        if  (X60Qtmp_46 == NIM_NIL) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_41 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(made_4.fld_1);
              returnLabelX60Qh_508: ;}}
          exc_0_sysvq0asl = X60QexitExc_41;
          return (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
            .fld_0 = IL64(8), .fld_1 = result_47.fld_1}
          ;}
        ;
        (*X60Qtmp_46) = (X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
          .r_00 = IL64(0), .d_00 = (Array_Obj_0_dis5o5k5u1){
            .bk_0 = IL64(1), .tape_0 = X60Qtmp_47}}
        ;
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_509 = (*X60Qlhs_45);
          {
            if  (destX60Qh_509) {
              NB8 X60QxX60Qh_510 = arcDec_0_sysvq0asl((&(*destX60Qh_509).r_00));
              if  (X60QxX60Qh_510) {
                {
                  Array_Obj_0_dis5o5k5u1 destX60Qh_512 = (*destX60Qh_509).d_00;
                  {
                    switch (destX60Qh_512.bk_0){
                      case IL64(0):
                      {
                        {
                          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_514 = destX60Qh_512.cpu_0;
                          {
                            if  (destX60Qh_514) {
                              NB8 X60QxX60Qh_515 = arcDec_0_sysvq0asl((&(*destX60Qh_514).r_00));
                              if  (X60QxX60Qh_515) {
                                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_514).d_00));
                                deallocFixed_0_sysvq0asl(destX60Qh_514);}
                              ;}
                            ;
                            returnLabelX60Qh_516: ;}}}
                      break;
                      case IL64(1):
                      {
                        eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_512.tape_0);}
                      break;
                      case IL64(2):
                      {
                        eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(destX60Qh_512.tally_0);}
                      break;}
                    returnLabelX60Qh_513: ;}}
                deallocFixed_0_sysvq0asl(destX60Qh_509);}
              ;}
            ;
            returnLabelX60Qh_511: ;}}
        (*X60Qlhs_45) = X60Qtmp_46;
        {
          {
            eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(made_4.fld_1);
            returnLabelX60Qh_518: ;}}}}
    break;
    case IL64(2):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 made_5;
        {
          TallyArray_0_talxns6pf1 aX60Qh_520 = (*a_65).d_00.tally_0;
          {
            {
              {
                eQwasmovedQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1((&(*(&made_5)).fld_1));
                returnLabelX60Qh_528: ;}}
            made_5.fld_0 = IL64(0);
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 X60QcanRaiseX60Qh_522 = unary_0_talxns6pf1(op_6, aX60Qh_520);
            if  (X60QcanRaiseX60Qh_522.fld_0) {
              made_5.fld_0 = X60QcanRaiseX60Qh_522.fld_0;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_523 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              {
                {
                  eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(X60QcanRaiseX60Qh_522.fld_1);
                  returnLabelX60Qh_530: ;}}
              exc_0_sysvq0asl = X60QexitExcX60Qh_523;
              goto returnLabelX60Qh_526;}
            ;
            TallyArray_0_talxns6pf1* X60QlhsX60Qh_524 = (&made_5.fld_1);
            eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1((*X60QlhsX60Qh_524));
            (*X60QlhsX60Qh_524) = X60QcanRaiseX60Qh_522.fld_1;
            eQwasmovedQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1((&X60QcanRaiseX60Qh_522.fld_1));
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_525 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(X60QcanRaiseX60Qh_522.fld_1);
                returnLabelX60Qh_532: ;}}
            exc_0_sysvq0asl = X60QexitExcX60Qh_525;
            returnLabelX60Qh_526: ;}}
        if  (made_5.fld_0) {
          result_47.fld_0 = made_5.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_42 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(made_5.fld_1);
              returnLabelX60Qh_534: ;}}
          exc_0_sysvq0asl = X60QexitExc_42;
          return result_47;}
        ;
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_48 = (&result_47.fld_1);
        TallyArray_0_talxns6pf1 X60Qtmp_50 = made_5.fld_1;
        eQwasmovedQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1((&made_5.fld_1));
        void* X60Qxc_20 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm));
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_49 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*)X60Qxc_20);
        if  (X60Qtmp_49 == NIM_NIL) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_43 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(made_5.fld_1);
              returnLabelX60Qh_536: ;}}
          exc_0_sysvq0asl = X60QexitExc_43;
          return (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
            .fld_0 = IL64(8), .fld_1 = result_47.fld_1}
          ;}
        ;
        (*X60Qtmp_49) = (X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
          .r_00 = IL64(0), .d_00 = (Array_Obj_0_dis5o5k5u1){
            .bk_0 = IL64(2), .tally_0 = X60Qtmp_50}}
        ;
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_537 = (*X60Qlhs_48);
          {
            if  (destX60Qh_537) {
              NB8 X60QxX60Qh_538 = arcDec_0_sysvq0asl((&(*destX60Qh_537).r_00));
              if  (X60QxX60Qh_538) {
                {
                  Array_Obj_0_dis5o5k5u1 destX60Qh_540 = (*destX60Qh_537).d_00;
                  {
                    switch (destX60Qh_540.bk_0){
                      case IL64(0):
                      {
                        {
                          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_542 = destX60Qh_540.cpu_0;
                          {
                            if  (destX60Qh_542) {
                              NB8 X60QxX60Qh_543 = arcDec_0_sysvq0asl((&(*destX60Qh_542).r_00));
                              if  (X60QxX60Qh_543) {
                                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_542).d_00));
                                deallocFixed_0_sysvq0asl(destX60Qh_542);}
                              ;}
                            ;
                            returnLabelX60Qh_544: ;}}}
                      break;
                      case IL64(1):
                      {
                        eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_540.tape_0);}
                      break;
                      case IL64(2):
                      {
                        eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(destX60Qh_540.tally_0);}
                      break;}
                    returnLabelX60Qh_541: ;}}
                deallocFixed_0_sysvq0asl(destX60Qh_537);}
              ;}
            ;
            returnLabelX60Qh_539: ;}}
        (*X60Qlhs_48) = X60Qtmp_49;
        {
          {
            eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(made_5.fld_1);
            returnLabelX60Qh_546: ;}}}}
    break;}
  return result_47;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm binaryAt_0_dis5o5k5u1(BinaryOp_0_opsouyxpu op_10, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_69, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* b_16){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_48;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((&result_48));
  result_48.fld_0 = IL64(0);
  switch ((*a_69).d_00.bk_0){
    case IL64(0):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 made_6 = binaryOn_0_I449q1_dis5o5k5u1(op_10, (*a_69).d_00.cpu_0, (*b_16).d_00.cpu_0);
        if  (made_6.fld_0) {
          result_48.fld_0 = made_6.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_44 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_dis5o5k5u1(made_6);
          exc_0_sysvq0asl = X60QexitExc_44;
          return result_48;}
        ;
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_51 = (&result_48.fld_1);
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60Qtmp_53 = made_6.fld_1;
        eQwasmovedQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_dis5o5k5u1((&made_6.fld_1));
        void* X60Qxc_21 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm));
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_52 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*)X60Qxc_21);
        if  (X60Qtmp_52 == NIM_NIL) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_45 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_dis5o5k5u1(made_6);
          exc_0_sysvq0asl = X60QexitExc_45;
          return (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
            .fld_0 = IL64(8), .fld_1 = result_48.fld_1}
          ;}
        ;
        (*X60Qtmp_52) = (X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
          .r_00 = IL64(0), .d_00 = (Array_Obj_0_dis5o5k5u1){
            .bk_0 = IL64(0), .cpu_0 = X60Qtmp_53}}
        ;
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*X60Qlhs_51));
        (*X60Qlhs_51) = X60Qtmp_52;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_dis5o5k5u1(made_6);}}
    break;
    case IL64(1):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 made_7 = binaryOn_0_I7bo8qw1_dis5o5k5u1(op_10, (*a_69).d_00.tape_0, (*b_16).d_00.tape_0);
        if  (made_7.fld_0) {
          result_48.fld_0 = made_7.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_46 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_0_dis5o5k5u1(made_7);
          exc_0_sysvq0asl = X60QexitExc_46;
          return result_48;}
        ;
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_54 = (&result_48.fld_1);
        TapeArray_0_tap0nnptj1 X60Qtmp_56 = made_7.fld_1;
        eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&made_7.fld_1));
        void* X60Qxc_22 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm));
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_55 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*)X60Qxc_22);
        if  (X60Qtmp_55 == NIM_NIL) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_47 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_0_dis5o5k5u1(made_7);
          exc_0_sysvq0asl = X60QexitExc_47;
          return (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
            .fld_0 = IL64(8), .fld_1 = result_48.fld_1}
          ;}
        ;
        (*X60Qtmp_55) = (X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
          .r_00 = IL64(0), .d_00 = (Array_Obj_0_dis5o5k5u1){
            .bk_0 = IL64(1), .tape_0 = X60Qtmp_56}}
        ;
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*X60Qlhs_54));
        (*X60Qlhs_54) = X60Qtmp_55;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_0_dis5o5k5u1(made_7);}}
    break;
    case IL64(2):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 made_8 = binaryOn_0_I2d2cqn1_dis5o5k5u1(op_10, (*a_69).d_00.tally_0, (*b_16).d_00.tally_0);
        if  (made_8.fld_0) {
          result_48.fld_0 = made_8.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_48 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_dis5o5k5u1(made_8);
          exc_0_sysvq0asl = X60QexitExc_48;
          return result_48;}
        ;
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_57 = (&result_48.fld_1);
        TallyArray_0_talxns6pf1 X60Qtmp_59 = made_8.fld_1;
        eQwasmovedQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1((&made_8.fld_1));
        void* X60Qxc_23 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm));
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_58 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*)X60Qxc_23);
        if  (X60Qtmp_58 == NIM_NIL) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_49 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_dis5o5k5u1(made_8);
          exc_0_sysvq0asl = X60QexitExc_49;
          return (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
            .fld_0 = IL64(8), .fld_1 = result_48.fld_1}
          ;}
        ;
        (*X60Qtmp_58) = (X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
          .r_00 = IL64(0), .d_00 = (Array_Obj_0_dis5o5k5u1){
            .bk_0 = IL64(2), .tally_0 = X60Qtmp_59}}
        ;
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*X60Qlhs_57));
        (*X60Qlhs_57) = X60Qtmp_58;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_dis5o5k5u1(made_8);}}
    break;}
  return result_48;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm astypeAt_0_dis5o5k5u1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_73, DType_0_dtyez3dct1 to_1, NB8 copy_2){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_49;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_549 = (&(*(&result_49)).fld_1);
        {
          (*destX60Qh_549) = NIM_NIL;
          returnLabelX60Qh_550: ;}}
      returnLabelX60Qh_548: ;}}
  result_49.fld_0 = IL64(0);
  switch ((*a_73).d_00.bk_0){
    case IL64(0):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 made_9;
        {
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* aX60Qh_551 = (*a_73).d_00.cpu_0;
          {
            {
              {
                {
                  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_562 = (&(*(&made_9)).fld_1);
                  {
                    (*destX60Qh_562) = NIM_NIL;
                    returnLabelX60Qh_563: ;}}
                returnLabelX60Qh_561: ;}}
            made_9.fld_0 = IL64(0);
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 X60QcanRaiseX60Qh_555 = astype_0_cpuy20tdr1(aX60Qh_551, to_1, copy_2);
            if  (X60QcanRaiseX60Qh_555.fld_0) {
              made_9.fld_0 = X60QcanRaiseX60Qh_555.fld_0;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_556 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              {
                {
                  {
                    X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_566 = X60QcanRaiseX60Qh_555.fld_1;
                    {
                      if  (destX60Qh_566) {
                        NB8 X60QxX60Qh_567 = arcDec_0_sysvq0asl((&(*destX60Qh_566).r_00));
                        if  (X60QxX60Qh_567) {
                          eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_566).d_00));
                          deallocFixed_0_sysvq0asl(destX60Qh_566);}
                        ;}
                      ;
                      returnLabelX60Qh_568: ;}}
                  returnLabelX60Qh_565: ;}}
              exc_0_sysvq0asl = X60QexitExcX60Qh_556;
              goto returnLabelX60Qh_559;}
            ;
            X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60QlhsX60Qh_557 = (&made_9.fld_1);
            {
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_569 = (*X60QlhsX60Qh_557);
              {
                if  (destX60Qh_569) {
                  NB8 X60QxX60Qh_570 = arcDec_0_sysvq0asl((&(*destX60Qh_569).r_00));
                  if  (X60QxX60Qh_570) {
                    eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_569).d_00));
                    deallocFixed_0_sysvq0asl(destX60Qh_569);}
                  ;}
                ;
                returnLabelX60Qh_571: ;}}
            (*X60QlhsX60Qh_557) = X60QcanRaiseX60Qh_555.fld_1;
            {
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_572 = (&X60QcanRaiseX60Qh_555.fld_1);
              {
                (*destX60Qh_572) = NIM_NIL;
                returnLabelX60Qh_573: ;}}
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_558 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                {
                  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_576 = X60QcanRaiseX60Qh_555.fld_1;
                  {
                    if  (destX60Qh_576) {
                      NB8 X60QxX60Qh_577 = arcDec_0_sysvq0asl((&(*destX60Qh_576).r_00));
                      if  (X60QxX60Qh_577) {
                        eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_576).d_00));
                        deallocFixed_0_sysvq0asl(destX60Qh_576);}
                      ;}
                    ;
                    returnLabelX60Qh_578: ;}}
                returnLabelX60Qh_575: ;}}
            exc_0_sysvq0asl = X60QexitExcX60Qh_558;
            returnLabelX60Qh_559: ;}}
        if  (made_9.fld_0) {
          result_49.fld_0 = made_9.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_50 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              {
                X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_581 = made_9.fld_1;
                {
                  if  (destX60Qh_581) {
                    NB8 X60QxX60Qh_582 = arcDec_0_sysvq0asl((&(*destX60Qh_581).r_00));
                    if  (X60QxX60Qh_582) {
                      eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_581).d_00));
                      deallocFixed_0_sysvq0asl(destX60Qh_581);}
                    ;}
                  ;
                  returnLabelX60Qh_583: ;}}
              returnLabelX60Qh_580: ;}}
          exc_0_sysvq0asl = X60QexitExc_50;
          return result_49;}
        ;
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_60 = (&result_49.fld_1);
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60Qtmp_62 = made_9.fld_1;
        {
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_584 = (&made_9.fld_1);
          {
            (*destX60Qh_584) = NIM_NIL;
            returnLabelX60Qh_585: ;}}
        void* X60Qxc_24 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm));
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_61 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*)X60Qxc_24);
        if  (X60Qtmp_61 == NIM_NIL) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_51 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              {
                X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_588 = made_9.fld_1;
                {
                  if  (destX60Qh_588) {
                    NB8 X60QxX60Qh_589 = arcDec_0_sysvq0asl((&(*destX60Qh_588).r_00));
                    if  (X60QxX60Qh_589) {
                      eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_588).d_00));
                      deallocFixed_0_sysvq0asl(destX60Qh_588);}
                    ;}
                  ;
                  returnLabelX60Qh_590: ;}}
              returnLabelX60Qh_587: ;}}
          exc_0_sysvq0asl = X60QexitExc_51;
          return (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
            .fld_0 = IL64(8), .fld_1 = result_49.fld_1}
          ;}
        ;
        (*X60Qtmp_61) = (X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
          .r_00 = IL64(0), .d_00 = (Array_Obj_0_dis5o5k5u1){
            .bk_0 = IL64(0), .cpu_0 = X60Qtmp_62}}
        ;
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_591 = (*X60Qlhs_60);
          {
            if  (destX60Qh_591) {
              NB8 X60QxX60Qh_592 = arcDec_0_sysvq0asl((&(*destX60Qh_591).r_00));
              if  (X60QxX60Qh_592) {
                {
                  Array_Obj_0_dis5o5k5u1 destX60Qh_594 = (*destX60Qh_591).d_00;
                  {
                    switch (destX60Qh_594.bk_0){
                      case IL64(0):
                      {
                        {
                          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_596 = destX60Qh_594.cpu_0;
                          {
                            if  (destX60Qh_596) {
                              NB8 X60QxX60Qh_597 = arcDec_0_sysvq0asl((&(*destX60Qh_596).r_00));
                              if  (X60QxX60Qh_597) {
                                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_596).d_00));
                                deallocFixed_0_sysvq0asl(destX60Qh_596);}
                              ;}
                            ;
                            returnLabelX60Qh_598: ;}}}
                      break;
                      case IL64(1):
                      {
                        eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_594.tape_0);}
                      break;
                      case IL64(2):
                      {
                        eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(destX60Qh_594.tally_0);}
                      break;}
                    returnLabelX60Qh_595: ;}}
                deallocFixed_0_sysvq0asl(destX60Qh_591);}
              ;}
            ;
            returnLabelX60Qh_593: ;}}
        (*X60Qlhs_60) = X60Qtmp_61;
        {
          {
            {
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_601 = made_9.fld_1;
              {
                if  (destX60Qh_601) {
                  NB8 X60QxX60Qh_602 = arcDec_0_sysvq0asl((&(*destX60Qh_601).r_00));
                  if  (X60QxX60Qh_602) {
                    eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_601).d_00));
                    deallocFixed_0_sysvq0asl(destX60Qh_601);}
                  ;}
                ;
                returnLabelX60Qh_603: ;}}
            returnLabelX60Qh_600: ;}}}}
    break;
    case IL64(1):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 made_10;
        {
          TapeArray_0_tap0nnptj1 aX60Qh_604 = (*a_73).d_00.tape_0;
          {
            {
              {
                eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&(*(&made_10)).fld_1));
                returnLabelX60Qh_614: ;}}
            made_10.fld_0 = IL64(0);
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 X60QcanRaiseX60Qh_608 = astype_0_tap0nnptj1(aX60Qh_604, to_1, copy_2);
            if  (X60QcanRaiseX60Qh_608.fld_0) {
              made_10.fld_0 = X60QcanRaiseX60Qh_608.fld_0;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_609 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              {
                {
                  eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60QcanRaiseX60Qh_608.fld_1);
                  returnLabelX60Qh_616: ;}}
              exc_0_sysvq0asl = X60QexitExcX60Qh_609;
              goto returnLabelX60Qh_612;}
            ;
            TapeArray_0_tap0nnptj1* X60QlhsX60Qh_610 = (&made_10.fld_1);
            eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((*X60QlhsX60Qh_610));
            (*X60QlhsX60Qh_610) = X60QcanRaiseX60Qh_608.fld_1;
            eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&X60QcanRaiseX60Qh_608.fld_1));
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_611 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60QcanRaiseX60Qh_608.fld_1);
                returnLabelX60Qh_618: ;}}
            exc_0_sysvq0asl = X60QexitExcX60Qh_611;
            returnLabelX60Qh_612: ;}}
        if  (made_10.fld_0) {
          result_49.fld_0 = made_10.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_52 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(made_10.fld_1);
              returnLabelX60Qh_620: ;}}
          exc_0_sysvq0asl = X60QexitExc_52;
          return result_49;}
        ;
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_63 = (&result_49.fld_1);
        TapeArray_0_tap0nnptj1 X60Qtmp_65 = made_10.fld_1;
        eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&made_10.fld_1));
        void* X60Qxc_25 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm));
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_64 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*)X60Qxc_25);
        if  (X60Qtmp_64 == NIM_NIL) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_53 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(made_10.fld_1);
              returnLabelX60Qh_622: ;}}
          exc_0_sysvq0asl = X60QexitExc_53;
          return (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
            .fld_0 = IL64(8), .fld_1 = result_49.fld_1}
          ;}
        ;
        (*X60Qtmp_64) = (X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
          .r_00 = IL64(0), .d_00 = (Array_Obj_0_dis5o5k5u1){
            .bk_0 = IL64(1), .tape_0 = X60Qtmp_65}}
        ;
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_623 = (*X60Qlhs_63);
          {
            if  (destX60Qh_623) {
              NB8 X60QxX60Qh_624 = arcDec_0_sysvq0asl((&(*destX60Qh_623).r_00));
              if  (X60QxX60Qh_624) {
                {
                  Array_Obj_0_dis5o5k5u1 destX60Qh_626 = (*destX60Qh_623).d_00;
                  {
                    switch (destX60Qh_626.bk_0){
                      case IL64(0):
                      {
                        {
                          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_628 = destX60Qh_626.cpu_0;
                          {
                            if  (destX60Qh_628) {
                              NB8 X60QxX60Qh_629 = arcDec_0_sysvq0asl((&(*destX60Qh_628).r_00));
                              if  (X60QxX60Qh_629) {
                                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_628).d_00));
                                deallocFixed_0_sysvq0asl(destX60Qh_628);}
                              ;}
                            ;
                            returnLabelX60Qh_630: ;}}}
                      break;
                      case IL64(1):
                      {
                        eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_626.tape_0);}
                      break;
                      case IL64(2):
                      {
                        eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(destX60Qh_626.tally_0);}
                      break;}
                    returnLabelX60Qh_627: ;}}
                deallocFixed_0_sysvq0asl(destX60Qh_623);}
              ;}
            ;
            returnLabelX60Qh_625: ;}}
        (*X60Qlhs_63) = X60Qtmp_64;
        {
          {
            eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(made_10.fld_1);
            returnLabelX60Qh_632: ;}}}}
    break;
    case IL64(2):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 made_11;
        {
          TallyArray_0_talxns6pf1 aX60Qh_633 = (*a_73).d_00.tally_0;
          {
            {
              {
                eQwasmovedQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1((&(*(&made_11)).fld_1));
                returnLabelX60Qh_643: ;}}
            made_11.fld_0 = IL64(0);
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 X60QcanRaiseX60Qh_637 = astype_0_talxns6pf1(aX60Qh_633, to_1, copy_2);
            if  (X60QcanRaiseX60Qh_637.fld_0) {
              made_11.fld_0 = X60QcanRaiseX60Qh_637.fld_0;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_638 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              {
                {
                  eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(X60QcanRaiseX60Qh_637.fld_1);
                  returnLabelX60Qh_645: ;}}
              exc_0_sysvq0asl = X60QexitExcX60Qh_638;
              goto returnLabelX60Qh_641;}
            ;
            TallyArray_0_talxns6pf1* X60QlhsX60Qh_639 = (&made_11.fld_1);
            eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1((*X60QlhsX60Qh_639));
            (*X60QlhsX60Qh_639) = X60QcanRaiseX60Qh_637.fld_1;
            eQwasmovedQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1((&X60QcanRaiseX60Qh_637.fld_1));
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_640 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(X60QcanRaiseX60Qh_637.fld_1);
                returnLabelX60Qh_647: ;}}
            exc_0_sysvq0asl = X60QexitExcX60Qh_640;
            returnLabelX60Qh_641: ;}}
        if  (made_11.fld_0) {
          result_49.fld_0 = made_11.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_54 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(made_11.fld_1);
              returnLabelX60Qh_649: ;}}
          exc_0_sysvq0asl = X60QexitExc_54;
          return result_49;}
        ;
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_66 = (&result_49.fld_1);
        TallyArray_0_talxns6pf1 X60Qtmp_68 = made_11.fld_1;
        eQwasmovedQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1((&made_11.fld_1));
        void* X60Qxc_26 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm));
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_67 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*)X60Qxc_26);
        if  (X60Qtmp_67 == NIM_NIL) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_55 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(made_11.fld_1);
              returnLabelX60Qh_651: ;}}
          exc_0_sysvq0asl = X60QexitExc_55;
          return (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
            .fld_0 = IL64(8), .fld_1 = result_49.fld_1}
          ;}
        ;
        (*X60Qtmp_67) = (X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
          .r_00 = IL64(0), .d_00 = (Array_Obj_0_dis5o5k5u1){
            .bk_0 = IL64(2), .tally_0 = X60Qtmp_68}}
        ;
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_652 = (*X60Qlhs_66);
          {
            if  (destX60Qh_652) {
              NB8 X60QxX60Qh_653 = arcDec_0_sysvq0asl((&(*destX60Qh_652).r_00));
              if  (X60QxX60Qh_653) {
                {
                  Array_Obj_0_dis5o5k5u1 destX60Qh_655 = (*destX60Qh_652).d_00;
                  {
                    switch (destX60Qh_655.bk_0){
                      case IL64(0):
                      {
                        {
                          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_657 = destX60Qh_655.cpu_0;
                          {
                            if  (destX60Qh_657) {
                              NB8 X60QxX60Qh_658 = arcDec_0_sysvq0asl((&(*destX60Qh_657).r_00));
                              if  (X60QxX60Qh_658) {
                                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_657).d_00));
                                deallocFixed_0_sysvq0asl(destX60Qh_657);}
                              ;}
                            ;
                            returnLabelX60Qh_659: ;}}}
                      break;
                      case IL64(1):
                      {
                        eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_655.tape_0);}
                      break;
                      case IL64(2):
                      {
                        eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(destX60Qh_655.tally_0);}
                      break;}
                    returnLabelX60Qh_656: ;}}
                deallocFixed_0_sysvq0asl(destX60Qh_652);}
              ;}
            ;
            returnLabelX60Qh_654: ;}}
        (*X60Qlhs_66) = X60Qtmp_67;
        {
          {
            eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(made_11.fld_1);
            returnLabelX60Qh_661: ;}}}}
    break;}
  return result_49;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm selectAt_0_dis5o5k5u1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* c_2, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_77, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* b_20){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_50;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_664 = (&(*(&result_50)).fld_1);
        {
          (*destX60Qh_664) = NIM_NIL;
          returnLabelX60Qh_665: ;}}
      returnLabelX60Qh_663: ;}}
  result_50.fld_0 = IL64(0);
  switch ((*a_77).d_00.bk_0){
    case IL64(0):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 made_12;
        {
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* cX60Qh_666 = (*c_2).d_00.cpu_0;
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* aX60Qh_667 = (*a_77).d_00.cpu_0;
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* bX60Qh_668 = (*b_20).d_00.cpu_0;
          {
            {
              {
                {
                  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_677 = (&(*(&made_12)).fld_1);
                  {
                    (*destX60Qh_677) = NIM_NIL;
                    returnLabelX60Qh_678: ;}}
                returnLabelX60Qh_676: ;}}
            made_12.fld_0 = IL64(0);
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 X60QcanRaiseX60Qh_670 = select_0_cpuy20tdr1(cX60Qh_666, aX60Qh_667, bX60Qh_668);
            if  (X60QcanRaiseX60Qh_670.fld_0) {
              made_12.fld_0 = X60QcanRaiseX60Qh_670.fld_0;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_671 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              {
                {
                  {
                    X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_681 = X60QcanRaiseX60Qh_670.fld_1;
                    {
                      if  (destX60Qh_681) {
                        NB8 X60QxX60Qh_682 = arcDec_0_sysvq0asl((&(*destX60Qh_681).r_00));
                        if  (X60QxX60Qh_682) {
                          eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_681).d_00));
                          deallocFixed_0_sysvq0asl(destX60Qh_681);}
                        ;}
                      ;
                      returnLabelX60Qh_683: ;}}
                  returnLabelX60Qh_680: ;}}
              exc_0_sysvq0asl = X60QexitExcX60Qh_671;
              goto returnLabelX60Qh_674;}
            ;
            X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60QlhsX60Qh_672 = (&made_12.fld_1);
            {
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_684 = (*X60QlhsX60Qh_672);
              {
                if  (destX60Qh_684) {
                  NB8 X60QxX60Qh_685 = arcDec_0_sysvq0asl((&(*destX60Qh_684).r_00));
                  if  (X60QxX60Qh_685) {
                    eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_684).d_00));
                    deallocFixed_0_sysvq0asl(destX60Qh_684);}
                  ;}
                ;
                returnLabelX60Qh_686: ;}}
            (*X60QlhsX60Qh_672) = X60QcanRaiseX60Qh_670.fld_1;
            {
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_687 = (&X60QcanRaiseX60Qh_670.fld_1);
              {
                (*destX60Qh_687) = NIM_NIL;
                returnLabelX60Qh_688: ;}}
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_673 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                {
                  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_691 = X60QcanRaiseX60Qh_670.fld_1;
                  {
                    if  (destX60Qh_691) {
                      NB8 X60QxX60Qh_692 = arcDec_0_sysvq0asl((&(*destX60Qh_691).r_00));
                      if  (X60QxX60Qh_692) {
                        eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_691).d_00));
                        deallocFixed_0_sysvq0asl(destX60Qh_691);}
                      ;}
                    ;
                    returnLabelX60Qh_693: ;}}
                returnLabelX60Qh_690: ;}}
            exc_0_sysvq0asl = X60QexitExcX60Qh_673;
            returnLabelX60Qh_674: ;}}
        if  (made_12.fld_0) {
          result_50.fld_0 = made_12.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_56 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              {
                X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_696 = made_12.fld_1;
                {
                  if  (destX60Qh_696) {
                    NB8 X60QxX60Qh_697 = arcDec_0_sysvq0asl((&(*destX60Qh_696).r_00));
                    if  (X60QxX60Qh_697) {
                      eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_696).d_00));
                      deallocFixed_0_sysvq0asl(destX60Qh_696);}
                    ;}
                  ;
                  returnLabelX60Qh_698: ;}}
              returnLabelX60Qh_695: ;}}
          exc_0_sysvq0asl = X60QexitExc_56;
          return result_50;}
        ;
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_69 = (&result_50.fld_1);
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60Qtmp_71 = made_12.fld_1;
        {
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_699 = (&made_12.fld_1);
          {
            (*destX60Qh_699) = NIM_NIL;
            returnLabelX60Qh_700: ;}}
        void* X60Qxc_27 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm));
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_70 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*)X60Qxc_27);
        if  (X60Qtmp_70 == NIM_NIL) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_57 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              {
                X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_703 = made_12.fld_1;
                {
                  if  (destX60Qh_703) {
                    NB8 X60QxX60Qh_704 = arcDec_0_sysvq0asl((&(*destX60Qh_703).r_00));
                    if  (X60QxX60Qh_704) {
                      eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_703).d_00));
                      deallocFixed_0_sysvq0asl(destX60Qh_703);}
                    ;}
                  ;
                  returnLabelX60Qh_705: ;}}
              returnLabelX60Qh_702: ;}}
          exc_0_sysvq0asl = X60QexitExc_57;
          return (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
            .fld_0 = IL64(8), .fld_1 = result_50.fld_1}
          ;}
        ;
        (*X60Qtmp_70) = (X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
          .r_00 = IL64(0), .d_00 = (Array_Obj_0_dis5o5k5u1){
            .bk_0 = IL64(0), .cpu_0 = X60Qtmp_71}}
        ;
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_706 = (*X60Qlhs_69);
          {
            if  (destX60Qh_706) {
              NB8 X60QxX60Qh_707 = arcDec_0_sysvq0asl((&(*destX60Qh_706).r_00));
              if  (X60QxX60Qh_707) {
                {
                  Array_Obj_0_dis5o5k5u1 destX60Qh_709 = (*destX60Qh_706).d_00;
                  {
                    switch (destX60Qh_709.bk_0){
                      case IL64(0):
                      {
                        {
                          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_711 = destX60Qh_709.cpu_0;
                          {
                            if  (destX60Qh_711) {
                              NB8 X60QxX60Qh_712 = arcDec_0_sysvq0asl((&(*destX60Qh_711).r_00));
                              if  (X60QxX60Qh_712) {
                                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_711).d_00));
                                deallocFixed_0_sysvq0asl(destX60Qh_711);}
                              ;}
                            ;
                            returnLabelX60Qh_713: ;}}}
                      break;
                      case IL64(1):
                      {
                        eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_709.tape_0);}
                      break;
                      case IL64(2):
                      {
                        eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(destX60Qh_709.tally_0);}
                      break;}
                    returnLabelX60Qh_710: ;}}
                deallocFixed_0_sysvq0asl(destX60Qh_706);}
              ;}
            ;
            returnLabelX60Qh_708: ;}}
        (*X60Qlhs_69) = X60Qtmp_70;
        {
          {
            {
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_716 = made_12.fld_1;
              {
                if  (destX60Qh_716) {
                  NB8 X60QxX60Qh_717 = arcDec_0_sysvq0asl((&(*destX60Qh_716).r_00));
                  if  (X60QxX60Qh_717) {
                    eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_716).d_00));
                    deallocFixed_0_sysvq0asl(destX60Qh_716);}
                  ;}
                ;
                returnLabelX60Qh_718: ;}}
            returnLabelX60Qh_715: ;}}}}
    break;
    case IL64(1):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 made_13;
        {
          TapeArray_0_tap0nnptj1 cX60Qh_719 = (*c_2).d_00.tape_0;
          TapeArray_0_tap0nnptj1 aX60Qh_720 = (*a_77).d_00.tape_0;
          TapeArray_0_tap0nnptj1 bX60Qh_721 = (*b_20).d_00.tape_0;
          {
            {
              {
                eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&(*(&made_13)).fld_1));
                returnLabelX60Qh_729: ;}}
            made_13.fld_0 = IL64(0);
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 X60QcanRaiseX60Qh_723 = select_0_tap0nnptj1(cX60Qh_719, aX60Qh_720, bX60Qh_721);
            if  (X60QcanRaiseX60Qh_723.fld_0) {
              made_13.fld_0 = X60QcanRaiseX60Qh_723.fld_0;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_724 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              {
                {
                  eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60QcanRaiseX60Qh_723.fld_1);
                  returnLabelX60Qh_731: ;}}
              exc_0_sysvq0asl = X60QexitExcX60Qh_724;
              goto returnLabelX60Qh_727;}
            ;
            TapeArray_0_tap0nnptj1* X60QlhsX60Qh_725 = (&made_13.fld_1);
            eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((*X60QlhsX60Qh_725));
            (*X60QlhsX60Qh_725) = X60QcanRaiseX60Qh_723.fld_1;
            eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&X60QcanRaiseX60Qh_723.fld_1));
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_726 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60QcanRaiseX60Qh_723.fld_1);
                returnLabelX60Qh_733: ;}}
            exc_0_sysvq0asl = X60QexitExcX60Qh_726;
            returnLabelX60Qh_727: ;}}
        if  (made_13.fld_0) {
          result_50.fld_0 = made_13.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_58 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(made_13.fld_1);
              returnLabelX60Qh_735: ;}}
          exc_0_sysvq0asl = X60QexitExc_58;
          return result_50;}
        ;
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_72 = (&result_50.fld_1);
        TapeArray_0_tap0nnptj1 X60Qtmp_74 = made_13.fld_1;
        eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&made_13.fld_1));
        void* X60Qxc_28 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm));
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_73 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*)X60Qxc_28);
        if  (X60Qtmp_73 == NIM_NIL) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_59 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(made_13.fld_1);
              returnLabelX60Qh_737: ;}}
          exc_0_sysvq0asl = X60QexitExc_59;
          return (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
            .fld_0 = IL64(8), .fld_1 = result_50.fld_1}
          ;}
        ;
        (*X60Qtmp_73) = (X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
          .r_00 = IL64(0), .d_00 = (Array_Obj_0_dis5o5k5u1){
            .bk_0 = IL64(1), .tape_0 = X60Qtmp_74}}
        ;
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_738 = (*X60Qlhs_72);
          {
            if  (destX60Qh_738) {
              NB8 X60QxX60Qh_739 = arcDec_0_sysvq0asl((&(*destX60Qh_738).r_00));
              if  (X60QxX60Qh_739) {
                {
                  Array_Obj_0_dis5o5k5u1 destX60Qh_741 = (*destX60Qh_738).d_00;
                  {
                    switch (destX60Qh_741.bk_0){
                      case IL64(0):
                      {
                        {
                          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_743 = destX60Qh_741.cpu_0;
                          {
                            if  (destX60Qh_743) {
                              NB8 X60QxX60Qh_744 = arcDec_0_sysvq0asl((&(*destX60Qh_743).r_00));
                              if  (X60QxX60Qh_744) {
                                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_743).d_00));
                                deallocFixed_0_sysvq0asl(destX60Qh_743);}
                              ;}
                            ;
                            returnLabelX60Qh_745: ;}}}
                      break;
                      case IL64(1):
                      {
                        eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_741.tape_0);}
                      break;
                      case IL64(2):
                      {
                        eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(destX60Qh_741.tally_0);}
                      break;}
                    returnLabelX60Qh_742: ;}}
                deallocFixed_0_sysvq0asl(destX60Qh_738);}
              ;}
            ;
            returnLabelX60Qh_740: ;}}
        (*X60Qlhs_72) = X60Qtmp_73;
        {
          {
            eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(made_13.fld_1);
            returnLabelX60Qh_747: ;}}}}
    break;
    case IL64(2):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 made_14;
        {
          TallyArray_0_talxns6pf1 cX60Qh_748 = (*c_2).d_00.tally_0;
          TallyArray_0_talxns6pf1 aX60Qh_749 = (*a_77).d_00.tally_0;
          TallyArray_0_talxns6pf1 bX60Qh_750 = (*b_20).d_00.tally_0;
          {
            {
              {
                eQwasmovedQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1((&(*(&made_14)).fld_1));
                returnLabelX60Qh_758: ;}}
            made_14.fld_0 = IL64(0);
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 X60QcanRaiseX60Qh_752 = select_0_talxns6pf1(cX60Qh_748, aX60Qh_749, bX60Qh_750);
            if  (X60QcanRaiseX60Qh_752.fld_0) {
              made_14.fld_0 = X60QcanRaiseX60Qh_752.fld_0;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_753 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              {
                {
                  eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(X60QcanRaiseX60Qh_752.fld_1);
                  returnLabelX60Qh_760: ;}}
              exc_0_sysvq0asl = X60QexitExcX60Qh_753;
              goto returnLabelX60Qh_756;}
            ;
            TallyArray_0_talxns6pf1* X60QlhsX60Qh_754 = (&made_14.fld_1);
            eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1((*X60QlhsX60Qh_754));
            (*X60QlhsX60Qh_754) = X60QcanRaiseX60Qh_752.fld_1;
            eQwasmovedQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1((&X60QcanRaiseX60Qh_752.fld_1));
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_755 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(X60QcanRaiseX60Qh_752.fld_1);
                returnLabelX60Qh_762: ;}}
            exc_0_sysvq0asl = X60QexitExcX60Qh_755;
            returnLabelX60Qh_756: ;}}
        if  (made_14.fld_0) {
          result_50.fld_0 = made_14.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_60 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(made_14.fld_1);
              returnLabelX60Qh_764: ;}}
          exc_0_sysvq0asl = X60QexitExc_60;
          return result_50;}
        ;
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_75 = (&result_50.fld_1);
        TallyArray_0_talxns6pf1 X60Qtmp_77 = made_14.fld_1;
        eQwasmovedQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1((&made_14.fld_1));
        void* X60Qxc_29 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm));
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_76 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*)X60Qxc_29);
        if  (X60Qtmp_76 == NIM_NIL) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_61 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(made_14.fld_1);
              returnLabelX60Qh_766: ;}}
          exc_0_sysvq0asl = X60QexitExc_61;
          return (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
            .fld_0 = IL64(8), .fld_1 = result_50.fld_1}
          ;}
        ;
        (*X60Qtmp_76) = (X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
          .r_00 = IL64(0), .d_00 = (Array_Obj_0_dis5o5k5u1){
            .bk_0 = IL64(2), .tally_0 = X60Qtmp_77}}
        ;
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_767 = (*X60Qlhs_75);
          {
            if  (destX60Qh_767) {
              NB8 X60QxX60Qh_768 = arcDec_0_sysvq0asl((&(*destX60Qh_767).r_00));
              if  (X60QxX60Qh_768) {
                {
                  Array_Obj_0_dis5o5k5u1 destX60Qh_770 = (*destX60Qh_767).d_00;
                  {
                    switch (destX60Qh_770.bk_0){
                      case IL64(0):
                      {
                        {
                          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_772 = destX60Qh_770.cpu_0;
                          {
                            if  (destX60Qh_772) {
                              NB8 X60QxX60Qh_773 = arcDec_0_sysvq0asl((&(*destX60Qh_772).r_00));
                              if  (X60QxX60Qh_773) {
                                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_772).d_00));
                                deallocFixed_0_sysvq0asl(destX60Qh_772);}
                              ;}
                            ;
                            returnLabelX60Qh_774: ;}}}
                      break;
                      case IL64(1):
                      {
                        eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_770.tape_0);}
                      break;
                      case IL64(2):
                      {
                        eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(destX60Qh_770.tally_0);}
                      break;}
                    returnLabelX60Qh_771: ;}}
                deallocFixed_0_sysvq0asl(destX60Qh_767);}
              ;}
            ;
            returnLabelX60Qh_769: ;}}
        (*X60Qlhs_75) = X60Qtmp_76;
        {
          {
            eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(made_14.fld_1);
            returnLabelX60Qh_776: ;}}}}
    break;}
  return result_50;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53calarX2e0X2escaaox7jj_bachjlq201 itemAt_0_dis5o5k5u1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_81, openArray_0_Ij9i6zj_alg6wab0a index_2){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53calarX2e0X2escaaox7jj_bachjlq201 result_51;
  result_51.fld_0 = IL64(0);
  switch ((*a_81).d_00.bk_0){
    case IL64(0):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53calarX2e0X2escaaox7jj_bachjlq201 X60QcanRaise_0;
        {
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* aX60Qh_777 = (*a_81).d_00.cpu_0;
          {
            X60QcanRaise_0.fld_0 = IL64(0);
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53calarX2e0X2escaaox7jj_bachjlq201 X60QcanRaiseX60Qh_780 = item_0_cpuy20tdr1(aX60Qh_777, index_2);
            if  (X60QcanRaiseX60Qh_780.fld_0) {
              X60QcanRaise_0.fld_0 = X60QcanRaiseX60Qh_780.fld_0;
              goto returnLabelX60Qh_781;}
            ;
            X60QcanRaise_0.fld_1 = X60QcanRaiseX60Qh_780.fld_1;
            returnLabelX60Qh_781: ;}}
        if  (X60QcanRaise_0.fld_0) {
          result_51.fld_0 = X60QcanRaise_0.fld_0;
          return result_51;}
        ;
        result_51.fld_1 = X60QcanRaise_0.fld_1;}}
    break;
    case IL64(1):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53calarX2e0X2escaaox7jj_bachjlq201 X60QcanRaise_1;
        {
          TapeArray_0_tap0nnptj1 aX60Qh_782 = (*a_81).d_00.tape_0;
          {
            X60QcanRaise_1.fld_0 = IL64(0);
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53calarX2e0X2escaaox7jj_bachjlq201 X60QcanRaiseX60Qh_785 = item_0_tap0nnptj1(aX60Qh_782, index_2);
            if  (X60QcanRaiseX60Qh_785.fld_0) {
              X60QcanRaise_1.fld_0 = X60QcanRaiseX60Qh_785.fld_0;
              goto returnLabelX60Qh_786;}
            ;
            X60QcanRaise_1.fld_1 = X60QcanRaiseX60Qh_785.fld_1;
            returnLabelX60Qh_786: ;}}
        if  (X60QcanRaise_1.fld_0) {
          result_51.fld_0 = X60QcanRaise_1.fld_0;
          return result_51;}
        ;
        result_51.fld_1 = X60QcanRaise_1.fld_1;}}
    break;
    case IL64(2):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53calarX2e0X2escaaox7jj_bachjlq201 X60QcanRaise_2;
        {
          TallyArray_0_talxns6pf1 aX60Qh_787 = (*a_81).d_00.tally_0;
          {
            X60QcanRaise_2.fld_0 = IL64(0);
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53calarX2e0X2escaaox7jj_bachjlq201 X60QcanRaiseX60Qh_790 = item_0_talxns6pf1(aX60Qh_787, index_2);
            if  (X60QcanRaiseX60Qh_790.fld_0) {
              X60QcanRaise_2.fld_0 = X60QcanRaiseX60Qh_790.fld_0;
              goto returnLabelX60Qh_791;}
            ;
            X60QcanRaise_2.fld_1 = X60QcanRaiseX60Qh_790.fld_1;
            returnLabelX60Qh_791: ;}}
        if  (X60QcanRaise_2.fld_0) {
          result_51.fld_0 = X60QcanRaise_2.fld_0;
          return result_51;}
        ;
        result_51.fld_1 = X60QcanRaise_2.fld_1;}}
    break;}
  return result_51;}
ErrorCode_0_sysvq0asl setItemAt_0_dis5o5k5u1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_85, openArray_0_Ij9i6zj_alg6wab0a index_6, Scalar_0_scaaox7jj* s_6){
  switch ((*a_85).d_00.bk_0){
    case IL64(0):
    {
      {
        ErrorCode_0_sysvq0asl X60QcanRaise_0;
        {
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** aX60Qh_792 = (&(*a_85).d_00.cpu_0);
          Scalar_0_scaaox7jj* sX60Qh_794 = (&(*s_6));
          {
            ErrorCode_0_sysvq0asl X60QcanRaiseX60Qh_795 = setItem_0_cpuy20tdr1(aX60Qh_792, index_6, (&(*sX60Qh_794)));
            if  (X60QcanRaiseX60Qh_795) {
              X60QcanRaise_0 = X60QcanRaiseX60Qh_795;
              goto returnLabelX60Qh_796;}
            ;
            X60QcanRaise_0 = IL64(0);
            returnLabelX60Qh_796: ;}}
        if  (X60QcanRaise_0) {
          return X60QcanRaise_0;}
        ;}}
    break;
    case IL64(1):
    {
      {
        ErrorCode_0_sysvq0asl X60QcanRaise_1;
        {
          TapeArray_0_tap0nnptj1* aX60Qh_797 = (&(*a_85).d_00.tape_0);
          Scalar_0_scaaox7jj* sX60Qh_799 = (&(*s_6));
          {
            ErrorCode_0_sysvq0asl X60QcanRaiseX60Qh_800 = setItem_0_tap0nnptj1(aX60Qh_797, index_6, (&(*sX60Qh_799)));
            if  (X60QcanRaiseX60Qh_800) {
              X60QcanRaise_1 = X60QcanRaiseX60Qh_800;
              goto returnLabelX60Qh_801;}
            ;
            X60QcanRaise_1 = IL64(0);
            returnLabelX60Qh_801: ;}}
        if  (X60QcanRaise_1) {
          return X60QcanRaise_1;}
        ;}}
    break;
    case IL64(2):
    {
      {
        ErrorCode_0_sysvq0asl X60QcanRaise_2;
        {
          TallyArray_0_talxns6pf1* aX60Qh_802 = (&(*a_85).d_00.tally_0);
          Scalar_0_scaaox7jj* sX60Qh_804 = (&(*s_6));
          {
            ErrorCode_0_sysvq0asl X60QcanRaiseX60Qh_805 = setItem_0_talxns6pf1(aX60Qh_802, index_6, (&(*sX60Qh_804)));
            if  (X60QcanRaiseX60Qh_805) {
              X60QcanRaise_2 = X60QcanRaiseX60Qh_805;
              goto returnLabelX60Qh_806;}
            ;
            X60QcanRaise_2 = IL64(0);
            returnLabelX60Qh_806: ;}}
        if  (X60QcanRaise_2) {
          return X60QcanRaise_2;}
        ;}}
    break;}
  return IL64(0);}
ErrorCode_0_sysvq0asl writeAt_0_dis5o5k5u1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_89, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* b_24){
  switch ((*a_89).d_00.bk_0){
    case IL64(0):
    {
      {
        ErrorCode_0_sysvq0asl X60QcanRaise_0;
        {
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** aX60Qh_807 = (&(*a_89).d_00.cpu_0);
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* bX60Qh_808 = (*b_24).d_00.cpu_0;
          {
            ErrorCode_0_sysvq0asl X60QcanRaiseX60Qh_809 = write_0_cpuy20tdr1(aX60Qh_807, bX60Qh_808);
            if  (X60QcanRaiseX60Qh_809) {
              X60QcanRaise_0 = X60QcanRaiseX60Qh_809;
              goto returnLabelX60Qh_810;}
            ;
            X60QcanRaise_0 = IL64(0);
            returnLabelX60Qh_810: ;}}
        if  (X60QcanRaise_0) {
          return X60QcanRaise_0;}
        ;}}
    break;
    case IL64(1):
    {
      {
        ErrorCode_0_sysvq0asl X60QcanRaise_1;
        {
          TapeArray_0_tap0nnptj1* aX60Qh_811 = (&(*a_89).d_00.tape_0);
          TapeArray_0_tap0nnptj1 bX60Qh_812 = (*b_24).d_00.tape_0;
          {
            ErrorCode_0_sysvq0asl X60QcanRaiseX60Qh_813 = write_0_tap0nnptj1(aX60Qh_811, bX60Qh_812);
            if  (X60QcanRaiseX60Qh_813) {
              X60QcanRaise_1 = X60QcanRaiseX60Qh_813;
              goto returnLabelX60Qh_814;}
            ;
            X60QcanRaise_1 = IL64(0);
            returnLabelX60Qh_814: ;}}
        if  (X60QcanRaise_1) {
          return X60QcanRaise_1;}
        ;}}
    break;
    case IL64(2):
    {
      {
        ErrorCode_0_sysvq0asl X60QcanRaise_2;
        {
          TallyArray_0_talxns6pf1* aX60Qh_815 = (&(*a_89).d_00.tally_0);
          TallyArray_0_talxns6pf1 bX60Qh_816 = (*b_24).d_00.tally_0;
          {
            ErrorCode_0_sysvq0asl X60QcanRaiseX60Qh_817 = write_0_talxns6pf1(aX60Qh_815, bX60Qh_816);
            if  (X60QcanRaiseX60Qh_817) {
              X60QcanRaise_2 = X60QcanRaiseX60Qh_817;
              goto returnLabelX60Qh_818;}
            ;
            X60QcanRaise_2 = IL64(0);
            returnLabelX60Qh_818: ;}}
        if  (X60QcanRaise_2) {
          return X60QcanRaise_2;}
        ;}}
    break;}
  return IL64(0);}
ErrorCode_0_sysvq0asl scatterAt_0_dis5o5k5u1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_93, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* places_1, NI64 axis_7, NI64 axes_3, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* b_28){
  switch ((*a_93).d_00.bk_0){
    case IL64(0):
    {
      {
        ErrorCode_0_sysvq0asl X60QcanRaise_0;
        {
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** aX60Qh_819 = (&(*a_93).d_00.cpu_0);
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* placesX60Qh_820 = (*places_1).d_00.cpu_0;
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* bX60Qh_823 = (*b_28).d_00.cpu_0;
          {
            ErrorCode_0_sysvq0asl X60QcanRaiseX60Qh_824 = scatter_0_cpuy20tdr1(aX60Qh_819, placesX60Qh_820, axis_7, axes_3, bX60Qh_823);
            if  (X60QcanRaiseX60Qh_824) {
              X60QcanRaise_0 = X60QcanRaiseX60Qh_824;
              goto returnLabelX60Qh_825;}
            ;
            X60QcanRaise_0 = IL64(0);
            returnLabelX60Qh_825: ;}}
        if  (X60QcanRaise_0) {
          return X60QcanRaise_0;}
        ;}}
    break;
    case IL64(1):
    {
      {
        ErrorCode_0_sysvq0asl X60QcanRaise_1;
        {
          TapeArray_0_tap0nnptj1* aX60Qh_826 = (&(*a_93).d_00.tape_0);
          TapeArray_0_tap0nnptj1 placesX60Qh_827 = (*places_1).d_00.tape_0;
          TapeArray_0_tap0nnptj1 bX60Qh_830 = (*b_28).d_00.tape_0;
          {
            ErrorCode_0_sysvq0asl X60QcanRaiseX60Qh_831 = scatter_0_tap0nnptj1(aX60Qh_826, placesX60Qh_827, axis_7, axes_3, bX60Qh_830);
            if  (X60QcanRaiseX60Qh_831) {
              X60QcanRaise_1 = X60QcanRaiseX60Qh_831;
              goto returnLabelX60Qh_832;}
            ;
            X60QcanRaise_1 = IL64(0);
            returnLabelX60Qh_832: ;}}
        if  (X60QcanRaise_1) {
          return X60QcanRaise_1;}
        ;}}
    break;
    case IL64(2):
    {
      {
        ErrorCode_0_sysvq0asl X60QcanRaise_2;
        {
          TallyArray_0_talxns6pf1* aX60Qh_833 = (&(*a_93).d_00.tally_0);
          TallyArray_0_talxns6pf1 placesX60Qh_834 = (*places_1).d_00.tally_0;
          TallyArray_0_talxns6pf1 bX60Qh_837 = (*b_28).d_00.tally_0;
          {
            ErrorCode_0_sysvq0asl X60QcanRaiseX60Qh_838 = scatter_0_talxns6pf1(aX60Qh_833, placesX60Qh_834, axis_7, axes_3, bX60Qh_837);
            if  (X60QcanRaiseX60Qh_838) {
              X60QcanRaise_2 = X60QcanRaiseX60Qh_838;
              goto returnLabelX60Qh_839;}
            ;
            X60QcanRaise_2 = IL64(0);
            returnLabelX60Qh_839: ;}}
        if  (X60QcanRaise_2) {
          return X60QcanRaise_2;}
        ;}}
    break;}
  return IL64(0);}
NB8 writeableAt_0_dis5o5k5u1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_97){
  NB8 result_52;
  switch ((*a_97).d_00.bk_0){
    case IL64(0):
    {
      {
        {
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* aX60Qh_840 = (*a_97).d_00.cpu_0;
          {
            result_52 = writeable_0_cpuy20tdr1(aX60Qh_840);
            returnLabelX60Qh_842: ;}}}}
    break;
    case IL64(1):
    {
      {
        {
          TapeArray_0_tap0nnptj1 aX60Qh_843 = (*a_97).d_00.tape_0;
          {
            result_52 = writeable_0_tap0nnptj1(aX60Qh_843);
            returnLabelX60Qh_845: ;}}}}
    break;
    case IL64(2):
    {
      {
        {
          TallyArray_0_talxns6pf1 aX60Qh_846 = (*a_97).d_00.tally_0;
          {
            result_52 = writeable_0_talxns6pf1(aX60Qh_846);
            returnLabelX60Qh_848: ;}}}}
    break;}
  return result_52;}
void lockAt_0_dis5o5k5u1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_101){
  switch ((*a_101).d_00.bk_0){
    case IL64(0):
    {
      {
        {
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** aX60Qh_849 = (&(*a_101).d_00.cpu_0);
          {
            lock_0_cpuy20tdr1(aX60Qh_849);
            returnLabelX60Qh_850: ;}}}}
    break;
    case IL64(1):
    {
      {
        {
          TapeArray_0_tap0nnptj1* aX60Qh_851 = (&(*a_101).d_00.tape_0);
          {
            lock_0_tap0nnptj1(aX60Qh_851);
            returnLabelX60Qh_852: ;}}}}
    break;
    case IL64(2):
    {
      {
        {
          TallyArray_0_talxns6pf1* aX60Qh_853 = (&(*a_101).d_00.tally_0);
          {
            lock_0_talxns6pf1(aX60Qh_853);
            returnLabelX60Qh_854: ;}}}}
    break;}}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 stridesAt_0_dis5o5k5u1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_105){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 result_53;
  {
    {
      {
        seq_0_Iotb7mc_alg6wab0a* sX60Qh_857 = (&(*(&result_53)).fld_1);
        {
          (*sX60Qh_857).len_0 = IL64(0);
          (*sX60Qh_857).data_0 = NIM_NIL;
          returnLabelX60Qh_858: ;}}
      returnLabelX60Qh_856: ;}}
  result_53.fld_0 = IL64(0);
  switch ((*a_105).d_00.bk_0){
    case IL64(0):
    {
      {
        seq_0_Iotb7mc_alg6wab0a* X60Qlhs_78 = (&result_53.fld_1);
        {
          seq_0_Iotb7mc_alg6wab0a sX60Qh_859 = (*X60Qlhs_78);
          {
            if  ((!(sX60Qh_859.data_0 == NIM_NIL))) {
              {
                NI64 iX60Qh_860 = IL64(0);
                XC2QXB4QlxX60Qh_861: ;
                NB8 fencedX60Qh_862;
                {
                  {
                    fencedX60Qh_862 = NIM_FALSE;
                    returnLabelX60Qh_865: ;}}
                dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_859.data_0)));
                seqFenceExit_0_sysvq0asl(fencedX60Qh_862);}}
            ;
            returnLabelX60Qh_863: ;}}
        seq_0_Iotb7mc_alg6wab0a X60Qxc_30;
        {
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* aX60Qh_866 = (*a_105).d_00.cpu_0;
          {
            {
              {
                (*(&X60Qxc_30)).len_0 = IL64(0);
                (*(&X60Qxc_30)).data_0 = NIM_NIL;
                returnLabelX60Qh_870: ;}}
            X60Qxc_30 = strides_0_cpuy20tdr1(aX60Qh_866);
            returnLabelX60Qh_868: ;}}
        (*X60Qlhs_78) = X60Qxc_30;}}
    break;
    case IL64(1):
    {
      {
        seq_0_Iotb7mc_alg6wab0a* X60Qlhs_79 = (&result_53.fld_1);
        {
          seq_0_Iotb7mc_alg6wab0a sX60Qh_871 = (*X60Qlhs_79);
          {
            if  ((!(sX60Qh_871.data_0 == NIM_NIL))) {
              {
                NI64 iX60Qh_872 = IL64(0);
                XC2QXB4QlxX60Qh_873: ;
                NB8 fencedX60Qh_874;
                {
                  {
                    fencedX60Qh_874 = NIM_FALSE;
                    returnLabelX60Qh_877: ;}}
                dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_871.data_0)));
                seqFenceExit_0_sysvq0asl(fencedX60Qh_874);}}
            ;
            returnLabelX60Qh_875: ;}}
        seq_0_Iotb7mc_alg6wab0a X60Qxc_31;
        {
          {
            X60Qxc_31 = (seq_0_Iotb7mc_alg6wab0a){
              .len_0 = IL64(0), .data_0 = NIM_NIL}
            ;
            returnLabelX60Qh_883: ;}}
        (*X60Qlhs_79) = X60Qxc_31;
        ErrorCode_0_sysvq0asl X60QcanRaise_0 = lacks_0_dis5o5k5u1(IL64(1), (string_0_sysvq0asl){
          .bytes_0 = 8315162691064066823ull, .more_0 = NIM_NIL}
        );
        if  (X60QcanRaise_0) {
          result_53.fld_0 = X60QcanRaise_0;
          return result_53;}
        ;}}
    break;
    case IL64(2):
    {
      {
        seq_0_Iotb7mc_alg6wab0a* X60Qlhs_80 = (&result_53.fld_1);
        {
          seq_0_Iotb7mc_alg6wab0a sX60Qh_891 = (*X60Qlhs_80);
          {
            if  ((!(sX60Qh_891.data_0 == NIM_NIL))) {
              {
                NI64 iX60Qh_892 = IL64(0);
                XC2QXB4QlxX60Qh_893: ;
                NB8 fencedX60Qh_894;
                {
                  {
                    fencedX60Qh_894 = NIM_FALSE;
                    returnLabelX60Qh_897: ;}}
                dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_891.data_0)));
                seqFenceExit_0_sysvq0asl(fencedX60Qh_894);}}
            ;
            returnLabelX60Qh_895: ;}}
        seq_0_Iotb7mc_alg6wab0a X60Qxc_32;
        {
          TallyArray_0_talxns6pf1 aX60Qh_898 = (*a_105).d_00.tally_0;
          {
            {
              {
                (*(&X60Qxc_32)).len_0 = IL64(0);
                (*(&X60Qxc_32)).data_0 = NIM_NIL;
                returnLabelX60Qh_902: ;}}
            X60Qxc_32 = strides_0_talxns6pf1(aX60Qh_898);
            returnLabelX60Qh_900: ;}}
        (*X60Qlhs_80) = X60Qxc_32;}}
    break;}
  return result_53;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 offsetAt_0_dis5o5k5u1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_108){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 result_54;
  result_54.fld_0 = IL64(0);
  switch ((*a_108).d_00.bk_0){
    case IL64(0):
    {
      {
        NI64 X60Qxc_33;
        {
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* aX60Qh_903 = (*a_108).d_00.cpu_0;
          {
            X60Qxc_33 = offset_0_cpuy20tdr1(aX60Qh_903);
            returnLabelX60Qh_905: ;}}
        result_54.fld_1 = X60Qxc_33;}}
    break;
    case IL64(1):
    {
      {
        result_54.fld_1 = IL64(0);
        ErrorCode_0_sysvq0asl X60QcanRaise_0 = lacks_0_dis5o5k5u1(IL64(1), (string_0_sysvq0asl){
          .bytes_0 = 8315162691064066823ull, .more_0 = NIM_NIL}
        );
        if  (X60QcanRaise_0) {
          result_54.fld_0 = X60QcanRaise_0;
          return result_54;}
        ;}}
    break;
    case IL64(2):
    {
      {
        NI64 X60Qxc_34;
        {
          TallyArray_0_talxns6pf1 aX60Qh_906 = (*a_108).d_00.tally_0;
          {
            X60Qxc_34 = offset_0_talxns6pf1(aX60Qh_906);
            returnLabelX60Qh_908: ;}}
        result_54.fld_1 = X60Qxc_34;}}
    break;}
  return result_54;}
NB8 sharesMemoryAt_0_dis5o5k5u1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_111, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* b_32){
  NB8 result_55;
  switch ((*a_111).d_00.bk_0){
    case IL64(0):
    {
      {
        {
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* aX60Qh_909 = (*a_111).d_00.cpu_0;
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* bX60Qh_910 = (*b_32).d_00.cpu_0;
          {
            result_55 = sharesMemory_0_cpuy20tdr1(aX60Qh_909, bX60Qh_910);
            returnLabelX60Qh_912: ;}}}}
    break;
    case IL64(1):
    {
      {
        result_55 = NIM_FALSE;}}
    break;
    case IL64(2):
    {
      {
        {
          TallyArray_0_talxns6pf1 aX60Qh_913 = (*a_111).d_00.tally_0;
          TallyArray_0_talxns6pf1 bX60Qh_914 = (*b_32).d_00.tally_0;
          {
            result_55 = sharesMemory_0_talxns6pf1(aX60Qh_913, bX60Qh_914);
            returnLabelX60Qh_916: ;}}}}
    break;}
  return result_55;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm memoryAt_0_dis5o5k5u1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_114){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm result_56;
  {
    {
      eQwasmovedQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&result_56)).fld_1));
      returnLabelX60Qh_918: ;}}
  result_56.fld_0 = IL64(0);
  switch ((*a_114).d_00.bk_0){
    case IL64(0):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm X60QcanRaise_0;
        {
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* aX60Qh_919 = (*a_114).d_00.cpu_0;
          {
            {
              {
                eQwasmovedQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&X60QcanRaise_0)).fld_1));
                returnLabelX60Qh_927: ;}}
            X60QcanRaise_0.fld_0 = IL64(0);
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm X60QcanRaiseX60Qh_921 = memory_0_cpuy20tdr1(aX60Qh_919);
            if  (X60QcanRaiseX60Qh_921.fld_0) {
              X60QcanRaise_0.fld_0 = X60QcanRaiseX60Qh_921.fld_0;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_922 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              {
                {
                  eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&X60QcanRaiseX60Qh_921)).fld_1));
                  returnLabelX60Qh_929: ;}}
              exc_0_sysvq0asl = X60QexitExcX60Qh_922;
              goto returnLabelX60Qh_925;}
            ;
            Values_0_val65rcmq1* X60QlhsX60Qh_923 = (&X60QcanRaise_0.fld_1);
            eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*X60QlhsX60Qh_923)));
            (*X60QlhsX60Qh_923) = X60QcanRaiseX60Qh_921.fld_1;
            eQwasmovedQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&X60QcanRaiseX60Qh_921.fld_1));
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_924 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&X60QcanRaiseX60Qh_921)).fld_1));
                returnLabelX60Qh_931: ;}}
            exc_0_sysvq0asl = X60QexitExcX60Qh_924;
            returnLabelX60Qh_925: ;}}
        if  (X60QcanRaise_0.fld_0) {
          result_56.fld_0 = X60QcanRaise_0.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_62 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&X60QcanRaise_0)).fld_1));
              returnLabelX60Qh_933: ;}}
          exc_0_sysvq0asl = X60QexitExc_62;
          return result_56;}
        ;
        Values_0_val65rcmq1* X60Qlhs_81 = (&result_56.fld_1);
        eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*X60Qlhs_81)));
        (*X60Qlhs_81) = X60QcanRaise_0.fld_1;
        eQwasmovedQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&X60QcanRaise_0.fld_1));
        {
          {
            eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&X60QcanRaise_0)).fld_1));
            returnLabelX60Qh_935: ;}}}}
    break;
    case IL64(1):
    {
      {
        DType_0_dtyez3dct1 X60Qx_17;
        {
          TapeArray_0_tap0nnptj1 aX60Qh_936 = (*a_114).d_00.tape_0;
          {
            X60Qx_17 = dtype_0_tap0nnptj1(aX60Qh_936);
            returnLabelX60Qh_938: ;}}
        seq_0_Iotb7mc_alg6wab0a X60Qx_18 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
          .a = {
            IL64(0)}}
        );
        Values_0_val65rcmq1* X60Qlhs_82 = (&result_56.fld_1);
        eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*X60Qlhs_82)));
        Values_0_val65rcmq1 X60Qxc_35 = emptyValues_0_val65rcmq1(X60Qx_17, X60Qx_18);
        (*X60Qlhs_82) = X60Qxc_35;
        ErrorCode_0_sysvq0asl X60QcanRaise_1 = lacks_0_dis5o5k5u1(IL64(1), (string_0_sysvq0asl){
          .bytes_0 = 8315162691064066823ull, .more_0 = NIM_NIL}
        );
        if  (X60QcanRaise_1) {
          result_56.fld_0 = X60QcanRaise_1;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_63 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              if  ((!(X60Qx_18.data_0 == NIM_NIL))) {
                {
                  NI64 iX60Qh_940 = IL64(0);
                  XC2QXB4QlxX60Qh_941: ;
                  NB8 fencedX60Qh_942;
                  {
                    {
                      fencedX60Qh_942 = NIM_FALSE;
                      returnLabelX60Qh_945: ;}}
                  dealloc_1_sysvq0asl(((void*)((void*)X60Qx_18.data_0)));
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_942);}}
              ;
              returnLabelX60Qh_943: ;}}
          exc_0_sysvq0asl = X60QexitExc_63;
          return result_56;}
        ;
        {
          {
            if  ((!(X60Qx_18.data_0 == NIM_NIL))) {
              {
                NI64 iX60Qh_947 = IL64(0);
                XC2QXB4QlxX60Qh_948: ;
                NB8 fencedX60Qh_949;
                {
                  {
                    fencedX60Qh_949 = NIM_FALSE;
                    returnLabelX60Qh_952: ;}}
                dealloc_1_sysvq0asl(((void*)((void*)X60Qx_18.data_0)));
                seqFenceExit_0_sysvq0asl(fencedX60Qh_949);}}
            ;
            returnLabelX60Qh_950: ;}}}}
    break;
    case IL64(2):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm X60QcanRaise_2;
        {
          TallyArray_0_talxns6pf1 aX60Qh_953 = (*a_114).d_00.tally_0;
          {
            {
              {
                eQwasmovedQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&X60QcanRaise_2)).fld_1));
                returnLabelX60Qh_961: ;}}
            X60QcanRaise_2.fld_0 = IL64(0);
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm X60QcanRaiseX60Qh_955 = memory_0_talxns6pf1(aX60Qh_953);
            if  (X60QcanRaiseX60Qh_955.fld_0) {
              X60QcanRaise_2.fld_0 = X60QcanRaiseX60Qh_955.fld_0;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_956 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              {
                {
                  eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&X60QcanRaiseX60Qh_955)).fld_1));
                  returnLabelX60Qh_963: ;}}
              exc_0_sysvq0asl = X60QexitExcX60Qh_956;
              goto returnLabelX60Qh_959;}
            ;
            Values_0_val65rcmq1* X60QlhsX60Qh_957 = (&X60QcanRaise_2.fld_1);
            eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*X60QlhsX60Qh_957)));
            (*X60QlhsX60Qh_957) = X60QcanRaiseX60Qh_955.fld_1;
            eQwasmovedQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&X60QcanRaiseX60Qh_955.fld_1));
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_958 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&X60QcanRaiseX60Qh_955)).fld_1));
                returnLabelX60Qh_965: ;}}
            exc_0_sysvq0asl = X60QexitExcX60Qh_958;
            returnLabelX60Qh_959: ;}}
        if  (X60QcanRaise_2.fld_0) {
          result_56.fld_0 = X60QcanRaise_2.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_64 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&X60QcanRaise_2)).fld_1));
              returnLabelX60Qh_967: ;}}
          exc_0_sysvq0asl = X60QexitExc_64;
          return result_56;}
        ;
        Values_0_val65rcmq1* X60Qlhs_83 = (&result_56.fld_1);
        eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*X60Qlhs_83)));
        (*X60Qlhs_83) = X60QcanRaise_2.fld_1;
        eQwasmovedQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&X60QcanRaise_2.fld_1));
        {
          {
            eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&X60QcanRaise_2)).fld_1));
            returnLabelX60Qh_969: ;}}}}
    break;}
  return result_56;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm reshapeAt_0_dis5o5k5u1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_118, seq_0_Iotb7mc_alg6wab0a shape_7, CopyMode_0_shahzjeb5 mode_1){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_57;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_972 = (&(*(&result_57)).fld_1);
        {
          (*destX60Qh_972) = NIM_NIL;
          returnLabelX60Qh_973: ;}}
      returnLabelX60Qh_971: ;}}
  result_57.fld_0 = IL64(0);
  switch ((*a_118).d_00.bk_0){
    case IL64(0):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 made_15;
        {
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* aX60Qh_974 = (*a_118).d_00.cpu_0;
          {
            {
              {
                {
                  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_985 = (&(*(&made_15)).fld_1);
                  {
                    (*destX60Qh_985) = NIM_NIL;
                    returnLabelX60Qh_986: ;}}
                returnLabelX60Qh_984: ;}}
            made_15.fld_0 = IL64(0);
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 X60QcanRaiseX60Qh_978 = reshape_0_cpuy20tdr1(aX60Qh_974, shape_7, mode_1);
            if  (X60QcanRaiseX60Qh_978.fld_0) {
              made_15.fld_0 = X60QcanRaiseX60Qh_978.fld_0;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_979 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              {
                {
                  {
                    X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_989 = X60QcanRaiseX60Qh_978.fld_1;
                    {
                      if  (destX60Qh_989) {
                        NB8 X60QxX60Qh_990 = arcDec_0_sysvq0asl((&(*destX60Qh_989).r_00));
                        if  (X60QxX60Qh_990) {
                          eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_989).d_00));
                          deallocFixed_0_sysvq0asl(destX60Qh_989);}
                        ;}
                      ;
                      returnLabelX60Qh_991: ;}}
                  returnLabelX60Qh_988: ;}}
              exc_0_sysvq0asl = X60QexitExcX60Qh_979;
              goto returnLabelX60Qh_982;}
            ;
            X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60QlhsX60Qh_980 = (&made_15.fld_1);
            {
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_992 = (*X60QlhsX60Qh_980);
              {
                if  (destX60Qh_992) {
                  NB8 X60QxX60Qh_993 = arcDec_0_sysvq0asl((&(*destX60Qh_992).r_00));
                  if  (X60QxX60Qh_993) {
                    eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_992).d_00));
                    deallocFixed_0_sysvq0asl(destX60Qh_992);}
                  ;}
                ;
                returnLabelX60Qh_994: ;}}
            (*X60QlhsX60Qh_980) = X60QcanRaiseX60Qh_978.fld_1;
            {
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_995 = (&X60QcanRaiseX60Qh_978.fld_1);
              {
                (*destX60Qh_995) = NIM_NIL;
                returnLabelX60Qh_996: ;}}
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_981 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                {
                  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_999 = X60QcanRaiseX60Qh_978.fld_1;
                  {
                    if  (destX60Qh_999) {
                      NB8 X60QxX60Qh_1000 = arcDec_0_sysvq0asl((&(*destX60Qh_999).r_00));
                      if  (X60QxX60Qh_1000) {
                        eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_999).d_00));
                        deallocFixed_0_sysvq0asl(destX60Qh_999);}
                      ;}
                    ;
                    returnLabelX60Qh_1001: ;}}
                returnLabelX60Qh_998: ;}}
            exc_0_sysvq0asl = X60QexitExcX60Qh_981;
            returnLabelX60Qh_982: ;}}
        if  (made_15.fld_0) {
          result_57.fld_0 = made_15.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_65 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              {
                X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_1004 = made_15.fld_1;
                {
                  if  (destX60Qh_1004) {
                    NB8 X60QxX60Qh_1005 = arcDec_0_sysvq0asl((&(*destX60Qh_1004).r_00));
                    if  (X60QxX60Qh_1005) {
                      eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_1004).d_00));
                      deallocFixed_0_sysvq0asl(destX60Qh_1004);}
                    ;}
                  ;
                  returnLabelX60Qh_1006: ;}}
              returnLabelX60Qh_1003: ;}}
          exc_0_sysvq0asl = X60QexitExc_65;
          return result_57;}
        ;
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_84 = (&result_57.fld_1);
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60Qtmp_86 = made_15.fld_1;
        {
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_1007 = (&made_15.fld_1);
          {
            (*destX60Qh_1007) = NIM_NIL;
            returnLabelX60Qh_1008: ;}}
        void* X60Qxc_36 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm));
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_85 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*)X60Qxc_36);
        if  (X60Qtmp_85 == NIM_NIL) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_66 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              {
                X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_1011 = made_15.fld_1;
                {
                  if  (destX60Qh_1011) {
                    NB8 X60QxX60Qh_1012 = arcDec_0_sysvq0asl((&(*destX60Qh_1011).r_00));
                    if  (X60QxX60Qh_1012) {
                      eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_1011).d_00));
                      deallocFixed_0_sysvq0asl(destX60Qh_1011);}
                    ;}
                  ;
                  returnLabelX60Qh_1013: ;}}
              returnLabelX60Qh_1010: ;}}
          exc_0_sysvq0asl = X60QexitExc_66;
          return (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
            .fld_0 = IL64(8), .fld_1 = result_57.fld_1}
          ;}
        ;
        (*X60Qtmp_85) = (X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
          .r_00 = IL64(0), .d_00 = (Array_Obj_0_dis5o5k5u1){
            .bk_0 = IL64(0), .cpu_0 = X60Qtmp_86}}
        ;
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1014 = (*X60Qlhs_84);
          {
            if  (destX60Qh_1014) {
              NB8 X60QxX60Qh_1015 = arcDec_0_sysvq0asl((&(*destX60Qh_1014).r_00));
              if  (X60QxX60Qh_1015) {
                {
                  Array_Obj_0_dis5o5k5u1 destX60Qh_1017 = (*destX60Qh_1014).d_00;
                  {
                    switch (destX60Qh_1017.bk_0){
                      case IL64(0):
                      {
                        {
                          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_1019 = destX60Qh_1017.cpu_0;
                          {
                            if  (destX60Qh_1019) {
                              NB8 X60QxX60Qh_1020 = arcDec_0_sysvq0asl((&(*destX60Qh_1019).r_00));
                              if  (X60QxX60Qh_1020) {
                                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_1019).d_00));
                                deallocFixed_0_sysvq0asl(destX60Qh_1019);}
                              ;}
                            ;
                            returnLabelX60Qh_1021: ;}}}
                      break;
                      case IL64(1):
                      {
                        eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_1017.tape_0);}
                      break;
                      case IL64(2):
                      {
                        eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(destX60Qh_1017.tally_0);}
                      break;}
                    returnLabelX60Qh_1018: ;}}
                deallocFixed_0_sysvq0asl(destX60Qh_1014);}
              ;}
            ;
            returnLabelX60Qh_1016: ;}}
        (*X60Qlhs_84) = X60Qtmp_85;
        {
          {
            {
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_1024 = made_15.fld_1;
              {
                if  (destX60Qh_1024) {
                  NB8 X60QxX60Qh_1025 = arcDec_0_sysvq0asl((&(*destX60Qh_1024).r_00));
                  if  (X60QxX60Qh_1025) {
                    eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_1024).d_00));
                    deallocFixed_0_sysvq0asl(destX60Qh_1024);}
                  ;}
                ;
                returnLabelX60Qh_1026: ;}}
            returnLabelX60Qh_1023: ;}}}}
    break;
    case IL64(1):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 made_16;
        {
          TapeArray_0_tap0nnptj1 aX60Qh_1027 = (*a_118).d_00.tape_0;
          {
            {
              {
                eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&(*(&made_16)).fld_1));
                returnLabelX60Qh_1037: ;}}
            made_16.fld_0 = IL64(0);
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 X60QcanRaiseX60Qh_1031 = reshape_0_tap0nnptj1(aX60Qh_1027, shape_7, mode_1);
            if  (X60QcanRaiseX60Qh_1031.fld_0) {
              made_16.fld_0 = X60QcanRaiseX60Qh_1031.fld_0;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_1032 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              {
                {
                  eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60QcanRaiseX60Qh_1031.fld_1);
                  returnLabelX60Qh_1039: ;}}
              exc_0_sysvq0asl = X60QexitExcX60Qh_1032;
              goto returnLabelX60Qh_1035;}
            ;
            TapeArray_0_tap0nnptj1* X60QlhsX60Qh_1033 = (&made_16.fld_1);
            eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((*X60QlhsX60Qh_1033));
            (*X60QlhsX60Qh_1033) = X60QcanRaiseX60Qh_1031.fld_1;
            eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&X60QcanRaiseX60Qh_1031.fld_1));
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_1034 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60QcanRaiseX60Qh_1031.fld_1);
                returnLabelX60Qh_1041: ;}}
            exc_0_sysvq0asl = X60QexitExcX60Qh_1034;
            returnLabelX60Qh_1035: ;}}
        if  (made_16.fld_0) {
          result_57.fld_0 = made_16.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_67 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(made_16.fld_1);
              returnLabelX60Qh_1043: ;}}
          exc_0_sysvq0asl = X60QexitExc_67;
          return result_57;}
        ;
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_87 = (&result_57.fld_1);
        TapeArray_0_tap0nnptj1 X60Qtmp_89 = made_16.fld_1;
        eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&made_16.fld_1));
        void* X60Qxc_37 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm));
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_88 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*)X60Qxc_37);
        if  (X60Qtmp_88 == NIM_NIL) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_68 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(made_16.fld_1);
              returnLabelX60Qh_1045: ;}}
          exc_0_sysvq0asl = X60QexitExc_68;
          return (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
            .fld_0 = IL64(8), .fld_1 = result_57.fld_1}
          ;}
        ;
        (*X60Qtmp_88) = (X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
          .r_00 = IL64(0), .d_00 = (Array_Obj_0_dis5o5k5u1){
            .bk_0 = IL64(1), .tape_0 = X60Qtmp_89}}
        ;
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1046 = (*X60Qlhs_87);
          {
            if  (destX60Qh_1046) {
              NB8 X60QxX60Qh_1047 = arcDec_0_sysvq0asl((&(*destX60Qh_1046).r_00));
              if  (X60QxX60Qh_1047) {
                {
                  Array_Obj_0_dis5o5k5u1 destX60Qh_1049 = (*destX60Qh_1046).d_00;
                  {
                    switch (destX60Qh_1049.bk_0){
                      case IL64(0):
                      {
                        {
                          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_1051 = destX60Qh_1049.cpu_0;
                          {
                            if  (destX60Qh_1051) {
                              NB8 X60QxX60Qh_1052 = arcDec_0_sysvq0asl((&(*destX60Qh_1051).r_00));
                              if  (X60QxX60Qh_1052) {
                                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_1051).d_00));
                                deallocFixed_0_sysvq0asl(destX60Qh_1051);}
                              ;}
                            ;
                            returnLabelX60Qh_1053: ;}}}
                      break;
                      case IL64(1):
                      {
                        eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_1049.tape_0);}
                      break;
                      case IL64(2):
                      {
                        eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(destX60Qh_1049.tally_0);}
                      break;}
                    returnLabelX60Qh_1050: ;}}
                deallocFixed_0_sysvq0asl(destX60Qh_1046);}
              ;}
            ;
            returnLabelX60Qh_1048: ;}}
        (*X60Qlhs_87) = X60Qtmp_88;
        {
          {
            eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(made_16.fld_1);
            returnLabelX60Qh_1055: ;}}}}
    break;
    case IL64(2):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 made_17;
        {
          TallyArray_0_talxns6pf1 aX60Qh_1056 = (*a_118).d_00.tally_0;
          {
            {
              {
                eQwasmovedQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1((&(*(&made_17)).fld_1));
                returnLabelX60Qh_1066: ;}}
            made_17.fld_0 = IL64(0);
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 X60QcanRaiseX60Qh_1060 = reshape_0_talxns6pf1(aX60Qh_1056, shape_7, mode_1);
            if  (X60QcanRaiseX60Qh_1060.fld_0) {
              made_17.fld_0 = X60QcanRaiseX60Qh_1060.fld_0;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_1061 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              {
                {
                  eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(X60QcanRaiseX60Qh_1060.fld_1);
                  returnLabelX60Qh_1068: ;}}
              exc_0_sysvq0asl = X60QexitExcX60Qh_1061;
              goto returnLabelX60Qh_1064;}
            ;
            TallyArray_0_talxns6pf1* X60QlhsX60Qh_1062 = (&made_17.fld_1);
            eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1((*X60QlhsX60Qh_1062));
            (*X60QlhsX60Qh_1062) = X60QcanRaiseX60Qh_1060.fld_1;
            eQwasmovedQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1((&X60QcanRaiseX60Qh_1060.fld_1));
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_1063 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(X60QcanRaiseX60Qh_1060.fld_1);
                returnLabelX60Qh_1070: ;}}
            exc_0_sysvq0asl = X60QexitExcX60Qh_1063;
            returnLabelX60Qh_1064: ;}}
        if  (made_17.fld_0) {
          result_57.fld_0 = made_17.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_69 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(made_17.fld_1);
              returnLabelX60Qh_1072: ;}}
          exc_0_sysvq0asl = X60QexitExc_69;
          return result_57;}
        ;
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_90 = (&result_57.fld_1);
        TallyArray_0_talxns6pf1 X60Qtmp_92 = made_17.fld_1;
        eQwasmovedQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1((&made_17.fld_1));
        void* X60Qxc_38 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm));
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_91 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*)X60Qxc_38);
        if  (X60Qtmp_91 == NIM_NIL) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_70 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(made_17.fld_1);
              returnLabelX60Qh_1074: ;}}
          exc_0_sysvq0asl = X60QexitExc_70;
          return (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
            .fld_0 = IL64(8), .fld_1 = result_57.fld_1}
          ;}
        ;
        (*X60Qtmp_91) = (X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
          .r_00 = IL64(0), .d_00 = (Array_Obj_0_dis5o5k5u1){
            .bk_0 = IL64(2), .tally_0 = X60Qtmp_92}}
        ;
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1075 = (*X60Qlhs_90);
          {
            if  (destX60Qh_1075) {
              NB8 X60QxX60Qh_1076 = arcDec_0_sysvq0asl((&(*destX60Qh_1075).r_00));
              if  (X60QxX60Qh_1076) {
                {
                  Array_Obj_0_dis5o5k5u1 destX60Qh_1078 = (*destX60Qh_1075).d_00;
                  {
                    switch (destX60Qh_1078.bk_0){
                      case IL64(0):
                      {
                        {
                          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_1080 = destX60Qh_1078.cpu_0;
                          {
                            if  (destX60Qh_1080) {
                              NB8 X60QxX60Qh_1081 = arcDec_0_sysvq0asl((&(*destX60Qh_1080).r_00));
                              if  (X60QxX60Qh_1081) {
                                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_1080).d_00));
                                deallocFixed_0_sysvq0asl(destX60Qh_1080);}
                              ;}
                            ;
                            returnLabelX60Qh_1082: ;}}}
                      break;
                      case IL64(1):
                      {
                        eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_1078.tape_0);}
                      break;
                      case IL64(2):
                      {
                        eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(destX60Qh_1078.tally_0);}
                      break;}
                    returnLabelX60Qh_1079: ;}}
                deallocFixed_0_sysvq0asl(destX60Qh_1075);}
              ;}
            ;
            returnLabelX60Qh_1077: ;}}
        (*X60Qlhs_90) = X60Qtmp_91;
        {
          {
            eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(made_17.fld_1);
            returnLabelX60Qh_1084: ;}}}}
    break;}
  return result_57;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm permuteAt_0_dis5o5k5u1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_122, seq_0_Iotb7mc_alg6wab0a axes_7){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_58;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1087 = (&(*(&result_58)).fld_1);
        {
          (*destX60Qh_1087) = NIM_NIL;
          returnLabelX60Qh_1088: ;}}
      returnLabelX60Qh_1086: ;}}
  result_58.fld_0 = IL64(0);
  switch ((*a_122).d_00.bk_0){
    case IL64(0):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 made_18;
        {
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* aX60Qh_1089 = (*a_122).d_00.cpu_0;
          {
            {
              {
                {
                  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_1099 = (&(*(&made_18)).fld_1);
                  {
                    (*destX60Qh_1099) = NIM_NIL;
                    returnLabelX60Qh_1100: ;}}
                returnLabelX60Qh_1098: ;}}
            made_18.fld_0 = IL64(0);
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 X60QcanRaiseX60Qh_1092 = permute_0_cpuy20tdr1(aX60Qh_1089, axes_7);
            if  (X60QcanRaiseX60Qh_1092.fld_0) {
              made_18.fld_0 = X60QcanRaiseX60Qh_1092.fld_0;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_1093 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              {
                {
                  {
                    X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_1103 = X60QcanRaiseX60Qh_1092.fld_1;
                    {
                      if  (destX60Qh_1103) {
                        NB8 X60QxX60Qh_1104 = arcDec_0_sysvq0asl((&(*destX60Qh_1103).r_00));
                        if  (X60QxX60Qh_1104) {
                          eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_1103).d_00));
                          deallocFixed_0_sysvq0asl(destX60Qh_1103);}
                        ;}
                      ;
                      returnLabelX60Qh_1105: ;}}
                  returnLabelX60Qh_1102: ;}}
              exc_0_sysvq0asl = X60QexitExcX60Qh_1093;
              goto returnLabelX60Qh_1096;}
            ;
            X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60QlhsX60Qh_1094 = (&made_18.fld_1);
            {
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_1106 = (*X60QlhsX60Qh_1094);
              {
                if  (destX60Qh_1106) {
                  NB8 X60QxX60Qh_1107 = arcDec_0_sysvq0asl((&(*destX60Qh_1106).r_00));
                  if  (X60QxX60Qh_1107) {
                    eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_1106).d_00));
                    deallocFixed_0_sysvq0asl(destX60Qh_1106);}
                  ;}
                ;
                returnLabelX60Qh_1108: ;}}
            (*X60QlhsX60Qh_1094) = X60QcanRaiseX60Qh_1092.fld_1;
            {
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_1109 = (&X60QcanRaiseX60Qh_1092.fld_1);
              {
                (*destX60Qh_1109) = NIM_NIL;
                returnLabelX60Qh_1110: ;}}
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_1095 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                {
                  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_1113 = X60QcanRaiseX60Qh_1092.fld_1;
                  {
                    if  (destX60Qh_1113) {
                      NB8 X60QxX60Qh_1114 = arcDec_0_sysvq0asl((&(*destX60Qh_1113).r_00));
                      if  (X60QxX60Qh_1114) {
                        eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_1113).d_00));
                        deallocFixed_0_sysvq0asl(destX60Qh_1113);}
                      ;}
                    ;
                    returnLabelX60Qh_1115: ;}}
                returnLabelX60Qh_1112: ;}}
            exc_0_sysvq0asl = X60QexitExcX60Qh_1095;
            returnLabelX60Qh_1096: ;}}
        if  (made_18.fld_0) {
          result_58.fld_0 = made_18.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_71 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              {
                X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_1118 = made_18.fld_1;
                {
                  if  (destX60Qh_1118) {
                    NB8 X60QxX60Qh_1119 = arcDec_0_sysvq0asl((&(*destX60Qh_1118).r_00));
                    if  (X60QxX60Qh_1119) {
                      eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_1118).d_00));
                      deallocFixed_0_sysvq0asl(destX60Qh_1118);}
                    ;}
                  ;
                  returnLabelX60Qh_1120: ;}}
              returnLabelX60Qh_1117: ;}}
          exc_0_sysvq0asl = X60QexitExc_71;
          return result_58;}
        ;
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_93 = (&result_58.fld_1);
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60Qtmp_95 = made_18.fld_1;
        {
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_1121 = (&made_18.fld_1);
          {
            (*destX60Qh_1121) = NIM_NIL;
            returnLabelX60Qh_1122: ;}}
        void* X60Qxc_39 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm));
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_94 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*)X60Qxc_39);
        if  (X60Qtmp_94 == NIM_NIL) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_72 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              {
                X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_1125 = made_18.fld_1;
                {
                  if  (destX60Qh_1125) {
                    NB8 X60QxX60Qh_1126 = arcDec_0_sysvq0asl((&(*destX60Qh_1125).r_00));
                    if  (X60QxX60Qh_1126) {
                      eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_1125).d_00));
                      deallocFixed_0_sysvq0asl(destX60Qh_1125);}
                    ;}
                  ;
                  returnLabelX60Qh_1127: ;}}
              returnLabelX60Qh_1124: ;}}
          exc_0_sysvq0asl = X60QexitExc_72;
          return (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
            .fld_0 = IL64(8), .fld_1 = result_58.fld_1}
          ;}
        ;
        (*X60Qtmp_94) = (X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
          .r_00 = IL64(0), .d_00 = (Array_Obj_0_dis5o5k5u1){
            .bk_0 = IL64(0), .cpu_0 = X60Qtmp_95}}
        ;
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1128 = (*X60Qlhs_93);
          {
            if  (destX60Qh_1128) {
              NB8 X60QxX60Qh_1129 = arcDec_0_sysvq0asl((&(*destX60Qh_1128).r_00));
              if  (X60QxX60Qh_1129) {
                {
                  Array_Obj_0_dis5o5k5u1 destX60Qh_1131 = (*destX60Qh_1128).d_00;
                  {
                    switch (destX60Qh_1131.bk_0){
                      case IL64(0):
                      {
                        {
                          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_1133 = destX60Qh_1131.cpu_0;
                          {
                            if  (destX60Qh_1133) {
                              NB8 X60QxX60Qh_1134 = arcDec_0_sysvq0asl((&(*destX60Qh_1133).r_00));
                              if  (X60QxX60Qh_1134) {
                                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_1133).d_00));
                                deallocFixed_0_sysvq0asl(destX60Qh_1133);}
                              ;}
                            ;
                            returnLabelX60Qh_1135: ;}}}
                      break;
                      case IL64(1):
                      {
                        eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_1131.tape_0);}
                      break;
                      case IL64(2):
                      {
                        eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(destX60Qh_1131.tally_0);}
                      break;}
                    returnLabelX60Qh_1132: ;}}
                deallocFixed_0_sysvq0asl(destX60Qh_1128);}
              ;}
            ;
            returnLabelX60Qh_1130: ;}}
        (*X60Qlhs_93) = X60Qtmp_94;
        {
          {
            {
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_1138 = made_18.fld_1;
              {
                if  (destX60Qh_1138) {
                  NB8 X60QxX60Qh_1139 = arcDec_0_sysvq0asl((&(*destX60Qh_1138).r_00));
                  if  (X60QxX60Qh_1139) {
                    eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_1138).d_00));
                    deallocFixed_0_sysvq0asl(destX60Qh_1138);}
                  ;}
                ;
                returnLabelX60Qh_1140: ;}}
            returnLabelX60Qh_1137: ;}}}}
    break;
    case IL64(1):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 made_19;
        {
          TapeArray_0_tap0nnptj1 aX60Qh_1141 = (*a_122).d_00.tape_0;
          {
            {
              {
                eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&(*(&made_19)).fld_1));
                returnLabelX60Qh_1150: ;}}
            made_19.fld_0 = IL64(0);
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 X60QcanRaiseX60Qh_1144 = permute_0_tap0nnptj1(aX60Qh_1141, axes_7);
            if  (X60QcanRaiseX60Qh_1144.fld_0) {
              made_19.fld_0 = X60QcanRaiseX60Qh_1144.fld_0;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_1145 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              {
                {
                  eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60QcanRaiseX60Qh_1144.fld_1);
                  returnLabelX60Qh_1152: ;}}
              exc_0_sysvq0asl = X60QexitExcX60Qh_1145;
              goto returnLabelX60Qh_1148;}
            ;
            TapeArray_0_tap0nnptj1* X60QlhsX60Qh_1146 = (&made_19.fld_1);
            eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((*X60QlhsX60Qh_1146));
            (*X60QlhsX60Qh_1146) = X60QcanRaiseX60Qh_1144.fld_1;
            eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&X60QcanRaiseX60Qh_1144.fld_1));
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_1147 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60QcanRaiseX60Qh_1144.fld_1);
                returnLabelX60Qh_1154: ;}}
            exc_0_sysvq0asl = X60QexitExcX60Qh_1147;
            returnLabelX60Qh_1148: ;}}
        if  (made_19.fld_0) {
          result_58.fld_0 = made_19.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_73 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(made_19.fld_1);
              returnLabelX60Qh_1156: ;}}
          exc_0_sysvq0asl = X60QexitExc_73;
          return result_58;}
        ;
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_96 = (&result_58.fld_1);
        TapeArray_0_tap0nnptj1 X60Qtmp_98 = made_19.fld_1;
        eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&made_19.fld_1));
        void* X60Qxc_40 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm));
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_97 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*)X60Qxc_40);
        if  (X60Qtmp_97 == NIM_NIL) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_74 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(made_19.fld_1);
              returnLabelX60Qh_1158: ;}}
          exc_0_sysvq0asl = X60QexitExc_74;
          return (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
            .fld_0 = IL64(8), .fld_1 = result_58.fld_1}
          ;}
        ;
        (*X60Qtmp_97) = (X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
          .r_00 = IL64(0), .d_00 = (Array_Obj_0_dis5o5k5u1){
            .bk_0 = IL64(1), .tape_0 = X60Qtmp_98}}
        ;
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1159 = (*X60Qlhs_96);
          {
            if  (destX60Qh_1159) {
              NB8 X60QxX60Qh_1160 = arcDec_0_sysvq0asl((&(*destX60Qh_1159).r_00));
              if  (X60QxX60Qh_1160) {
                {
                  Array_Obj_0_dis5o5k5u1 destX60Qh_1162 = (*destX60Qh_1159).d_00;
                  {
                    switch (destX60Qh_1162.bk_0){
                      case IL64(0):
                      {
                        {
                          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_1164 = destX60Qh_1162.cpu_0;
                          {
                            if  (destX60Qh_1164) {
                              NB8 X60QxX60Qh_1165 = arcDec_0_sysvq0asl((&(*destX60Qh_1164).r_00));
                              if  (X60QxX60Qh_1165) {
                                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_1164).d_00));
                                deallocFixed_0_sysvq0asl(destX60Qh_1164);}
                              ;}
                            ;
                            returnLabelX60Qh_1166: ;}}}
                      break;
                      case IL64(1):
                      {
                        eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_1162.tape_0);}
                      break;
                      case IL64(2):
                      {
                        eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(destX60Qh_1162.tally_0);}
                      break;}
                    returnLabelX60Qh_1163: ;}}
                deallocFixed_0_sysvq0asl(destX60Qh_1159);}
              ;}
            ;
            returnLabelX60Qh_1161: ;}}
        (*X60Qlhs_96) = X60Qtmp_97;
        {
          {
            eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(made_19.fld_1);
            returnLabelX60Qh_1168: ;}}}}
    break;
    case IL64(2):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 made_20;
        {
          TallyArray_0_talxns6pf1 aX60Qh_1169 = (*a_122).d_00.tally_0;
          {
            {
              {
                eQwasmovedQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1((&(*(&made_20)).fld_1));
                returnLabelX60Qh_1178: ;}}
            made_20.fld_0 = IL64(0);
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 X60QcanRaiseX60Qh_1172 = permute_0_talxns6pf1(aX60Qh_1169, axes_7);
            if  (X60QcanRaiseX60Qh_1172.fld_0) {
              made_20.fld_0 = X60QcanRaiseX60Qh_1172.fld_0;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_1173 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              {
                {
                  eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(X60QcanRaiseX60Qh_1172.fld_1);
                  returnLabelX60Qh_1180: ;}}
              exc_0_sysvq0asl = X60QexitExcX60Qh_1173;
              goto returnLabelX60Qh_1176;}
            ;
            TallyArray_0_talxns6pf1* X60QlhsX60Qh_1174 = (&made_20.fld_1);
            eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1((*X60QlhsX60Qh_1174));
            (*X60QlhsX60Qh_1174) = X60QcanRaiseX60Qh_1172.fld_1;
            eQwasmovedQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1((&X60QcanRaiseX60Qh_1172.fld_1));
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_1175 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(X60QcanRaiseX60Qh_1172.fld_1);
                returnLabelX60Qh_1182: ;}}
            exc_0_sysvq0asl = X60QexitExcX60Qh_1175;
            returnLabelX60Qh_1176: ;}}
        if  (made_20.fld_0) {
          result_58.fld_0 = made_20.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_75 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(made_20.fld_1);
              returnLabelX60Qh_1184: ;}}
          exc_0_sysvq0asl = X60QexitExc_75;
          return result_58;}
        ;
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_99 = (&result_58.fld_1);
        TallyArray_0_talxns6pf1 X60Qtmp_101 = made_20.fld_1;
        eQwasmovedQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1((&made_20.fld_1));
        void* X60Qxc_41 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm));
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_100 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*)X60Qxc_41);
        if  (X60Qtmp_100 == NIM_NIL) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_76 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(made_20.fld_1);
              returnLabelX60Qh_1186: ;}}
          exc_0_sysvq0asl = X60QexitExc_76;
          return (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
            .fld_0 = IL64(8), .fld_1 = result_58.fld_1}
          ;}
        ;
        (*X60Qtmp_100) = (X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
          .r_00 = IL64(0), .d_00 = (Array_Obj_0_dis5o5k5u1){
            .bk_0 = IL64(2), .tally_0 = X60Qtmp_101}}
        ;
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1187 = (*X60Qlhs_99);
          {
            if  (destX60Qh_1187) {
              NB8 X60QxX60Qh_1188 = arcDec_0_sysvq0asl((&(*destX60Qh_1187).r_00));
              if  (X60QxX60Qh_1188) {
                {
                  Array_Obj_0_dis5o5k5u1 destX60Qh_1190 = (*destX60Qh_1187).d_00;
                  {
                    switch (destX60Qh_1190.bk_0){
                      case IL64(0):
                      {
                        {
                          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_1192 = destX60Qh_1190.cpu_0;
                          {
                            if  (destX60Qh_1192) {
                              NB8 X60QxX60Qh_1193 = arcDec_0_sysvq0asl((&(*destX60Qh_1192).r_00));
                              if  (X60QxX60Qh_1193) {
                                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_1192).d_00));
                                deallocFixed_0_sysvq0asl(destX60Qh_1192);}
                              ;}
                            ;
                            returnLabelX60Qh_1194: ;}}}
                      break;
                      case IL64(1):
                      {
                        eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_1190.tape_0);}
                      break;
                      case IL64(2):
                      {
                        eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(destX60Qh_1190.tally_0);}
                      break;}
                    returnLabelX60Qh_1191: ;}}
                deallocFixed_0_sysvq0asl(destX60Qh_1187);}
              ;}
            ;
            returnLabelX60Qh_1189: ;}}
        (*X60Qlhs_99) = X60Qtmp_100;
        {
          {
            eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(made_20.fld_1);
            returnLabelX60Qh_1196: ;}}}}
    break;}
  return result_58;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm sliceAt_0_dis5o5k5u1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_126, NI64 axis_11, NI64 start_1, NI64 stop_1, NI64 step_1){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_59;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1199 = (&(*(&result_59)).fld_1);
        {
          (*destX60Qh_1199) = NIM_NIL;
          returnLabelX60Qh_1200: ;}}
      returnLabelX60Qh_1198: ;}}
  result_59.fld_0 = IL64(0);
  switch ((*a_126).d_00.bk_0){
    case IL64(0):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 made_21;
        {
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* aX60Qh_1201 = (*a_126).d_00.cpu_0;
          {
            {
              {
                {
                  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_1214 = (&(*(&made_21)).fld_1);
                  {
                    (*destX60Qh_1214) = NIM_NIL;
                    returnLabelX60Qh_1215: ;}}
                returnLabelX60Qh_1213: ;}}
            made_21.fld_0 = IL64(0);
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 X60QcanRaiseX60Qh_1207 = slice_0_cpuy20tdr1(aX60Qh_1201, axis_11, start_1, stop_1, step_1);
            if  (X60QcanRaiseX60Qh_1207.fld_0) {
              made_21.fld_0 = X60QcanRaiseX60Qh_1207.fld_0;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_1208 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              {
                {
                  {
                    X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_1218 = X60QcanRaiseX60Qh_1207.fld_1;
                    {
                      if  (destX60Qh_1218) {
                        NB8 X60QxX60Qh_1219 = arcDec_0_sysvq0asl((&(*destX60Qh_1218).r_00));
                        if  (X60QxX60Qh_1219) {
                          eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_1218).d_00));
                          deallocFixed_0_sysvq0asl(destX60Qh_1218);}
                        ;}
                      ;
                      returnLabelX60Qh_1220: ;}}
                  returnLabelX60Qh_1217: ;}}
              exc_0_sysvq0asl = X60QexitExcX60Qh_1208;
              goto returnLabelX60Qh_1211;}
            ;
            X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60QlhsX60Qh_1209 = (&made_21.fld_1);
            {
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_1221 = (*X60QlhsX60Qh_1209);
              {
                if  (destX60Qh_1221) {
                  NB8 X60QxX60Qh_1222 = arcDec_0_sysvq0asl((&(*destX60Qh_1221).r_00));
                  if  (X60QxX60Qh_1222) {
                    eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_1221).d_00));
                    deallocFixed_0_sysvq0asl(destX60Qh_1221);}
                  ;}
                ;
                returnLabelX60Qh_1223: ;}}
            (*X60QlhsX60Qh_1209) = X60QcanRaiseX60Qh_1207.fld_1;
            {
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_1224 = (&X60QcanRaiseX60Qh_1207.fld_1);
              {
                (*destX60Qh_1224) = NIM_NIL;
                returnLabelX60Qh_1225: ;}}
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_1210 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                {
                  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_1228 = X60QcanRaiseX60Qh_1207.fld_1;
                  {
                    if  (destX60Qh_1228) {
                      NB8 X60QxX60Qh_1229 = arcDec_0_sysvq0asl((&(*destX60Qh_1228).r_00));
                      if  (X60QxX60Qh_1229) {
                        eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_1228).d_00));
                        deallocFixed_0_sysvq0asl(destX60Qh_1228);}
                      ;}
                    ;
                    returnLabelX60Qh_1230: ;}}
                returnLabelX60Qh_1227: ;}}
            exc_0_sysvq0asl = X60QexitExcX60Qh_1210;
            returnLabelX60Qh_1211: ;}}
        if  (made_21.fld_0) {
          result_59.fld_0 = made_21.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_77 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              {
                X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_1233 = made_21.fld_1;
                {
                  if  (destX60Qh_1233) {
                    NB8 X60QxX60Qh_1234 = arcDec_0_sysvq0asl((&(*destX60Qh_1233).r_00));
                    if  (X60QxX60Qh_1234) {
                      eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_1233).d_00));
                      deallocFixed_0_sysvq0asl(destX60Qh_1233);}
                    ;}
                  ;
                  returnLabelX60Qh_1235: ;}}
              returnLabelX60Qh_1232: ;}}
          exc_0_sysvq0asl = X60QexitExc_77;
          return result_59;}
        ;
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_102 = (&result_59.fld_1);
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60Qtmp_104 = made_21.fld_1;
        {
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_1236 = (&made_21.fld_1);
          {
            (*destX60Qh_1236) = NIM_NIL;
            returnLabelX60Qh_1237: ;}}
        void* X60Qxc_42 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm));
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_103 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*)X60Qxc_42);
        if  (X60Qtmp_103 == NIM_NIL) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_78 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              {
                X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_1240 = made_21.fld_1;
                {
                  if  (destX60Qh_1240) {
                    NB8 X60QxX60Qh_1241 = arcDec_0_sysvq0asl((&(*destX60Qh_1240).r_00));
                    if  (X60QxX60Qh_1241) {
                      eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_1240).d_00));
                      deallocFixed_0_sysvq0asl(destX60Qh_1240);}
                    ;}
                  ;
                  returnLabelX60Qh_1242: ;}}
              returnLabelX60Qh_1239: ;}}
          exc_0_sysvq0asl = X60QexitExc_78;
          return (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
            .fld_0 = IL64(8), .fld_1 = result_59.fld_1}
          ;}
        ;
        (*X60Qtmp_103) = (X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
          .r_00 = IL64(0), .d_00 = (Array_Obj_0_dis5o5k5u1){
            .bk_0 = IL64(0), .cpu_0 = X60Qtmp_104}}
        ;
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1243 = (*X60Qlhs_102);
          {
            if  (destX60Qh_1243) {
              NB8 X60QxX60Qh_1244 = arcDec_0_sysvq0asl((&(*destX60Qh_1243).r_00));
              if  (X60QxX60Qh_1244) {
                {
                  Array_Obj_0_dis5o5k5u1 destX60Qh_1246 = (*destX60Qh_1243).d_00;
                  {
                    switch (destX60Qh_1246.bk_0){
                      case IL64(0):
                      {
                        {
                          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_1248 = destX60Qh_1246.cpu_0;
                          {
                            if  (destX60Qh_1248) {
                              NB8 X60QxX60Qh_1249 = arcDec_0_sysvq0asl((&(*destX60Qh_1248).r_00));
                              if  (X60QxX60Qh_1249) {
                                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_1248).d_00));
                                deallocFixed_0_sysvq0asl(destX60Qh_1248);}
                              ;}
                            ;
                            returnLabelX60Qh_1250: ;}}}
                      break;
                      case IL64(1):
                      {
                        eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_1246.tape_0);}
                      break;
                      case IL64(2):
                      {
                        eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(destX60Qh_1246.tally_0);}
                      break;}
                    returnLabelX60Qh_1247: ;}}
                deallocFixed_0_sysvq0asl(destX60Qh_1243);}
              ;}
            ;
            returnLabelX60Qh_1245: ;}}
        (*X60Qlhs_102) = X60Qtmp_103;
        {
          {
            {
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_1253 = made_21.fld_1;
              {
                if  (destX60Qh_1253) {
                  NB8 X60QxX60Qh_1254 = arcDec_0_sysvq0asl((&(*destX60Qh_1253).r_00));
                  if  (X60QxX60Qh_1254) {
                    eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_1253).d_00));
                    deallocFixed_0_sysvq0asl(destX60Qh_1253);}
                  ;}
                ;
                returnLabelX60Qh_1255: ;}}
            returnLabelX60Qh_1252: ;}}}}
    break;
    case IL64(1):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 made_22;
        {
          TapeArray_0_tap0nnptj1 aX60Qh_1256 = (*a_126).d_00.tape_0;
          {
            {
              {
                eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&(*(&made_22)).fld_1));
                returnLabelX60Qh_1268: ;}}
            made_22.fld_0 = IL64(0);
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 X60QcanRaiseX60Qh_1262 = slice_0_tap0nnptj1(aX60Qh_1256, axis_11, start_1, stop_1, step_1);
            if  (X60QcanRaiseX60Qh_1262.fld_0) {
              made_22.fld_0 = X60QcanRaiseX60Qh_1262.fld_0;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_1263 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              {
                {
                  eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60QcanRaiseX60Qh_1262.fld_1);
                  returnLabelX60Qh_1270: ;}}
              exc_0_sysvq0asl = X60QexitExcX60Qh_1263;
              goto returnLabelX60Qh_1266;}
            ;
            TapeArray_0_tap0nnptj1* X60QlhsX60Qh_1264 = (&made_22.fld_1);
            eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((*X60QlhsX60Qh_1264));
            (*X60QlhsX60Qh_1264) = X60QcanRaiseX60Qh_1262.fld_1;
            eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&X60QcanRaiseX60Qh_1262.fld_1));
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_1265 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60QcanRaiseX60Qh_1262.fld_1);
                returnLabelX60Qh_1272: ;}}
            exc_0_sysvq0asl = X60QexitExcX60Qh_1265;
            returnLabelX60Qh_1266: ;}}
        if  (made_22.fld_0) {
          result_59.fld_0 = made_22.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_79 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(made_22.fld_1);
              returnLabelX60Qh_1274: ;}}
          exc_0_sysvq0asl = X60QexitExc_79;
          return result_59;}
        ;
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_105 = (&result_59.fld_1);
        TapeArray_0_tap0nnptj1 X60Qtmp_107 = made_22.fld_1;
        eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&made_22.fld_1));
        void* X60Qxc_43 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm));
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_106 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*)X60Qxc_43);
        if  (X60Qtmp_106 == NIM_NIL) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_80 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(made_22.fld_1);
              returnLabelX60Qh_1276: ;}}
          exc_0_sysvq0asl = X60QexitExc_80;
          return (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
            .fld_0 = IL64(8), .fld_1 = result_59.fld_1}
          ;}
        ;
        (*X60Qtmp_106) = (X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
          .r_00 = IL64(0), .d_00 = (Array_Obj_0_dis5o5k5u1){
            .bk_0 = IL64(1), .tape_0 = X60Qtmp_107}}
        ;
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1277 = (*X60Qlhs_105);
          {
            if  (destX60Qh_1277) {
              NB8 X60QxX60Qh_1278 = arcDec_0_sysvq0asl((&(*destX60Qh_1277).r_00));
              if  (X60QxX60Qh_1278) {
                {
                  Array_Obj_0_dis5o5k5u1 destX60Qh_1280 = (*destX60Qh_1277).d_00;
                  {
                    switch (destX60Qh_1280.bk_0){
                      case IL64(0):
                      {
                        {
                          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_1282 = destX60Qh_1280.cpu_0;
                          {
                            if  (destX60Qh_1282) {
                              NB8 X60QxX60Qh_1283 = arcDec_0_sysvq0asl((&(*destX60Qh_1282).r_00));
                              if  (X60QxX60Qh_1283) {
                                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_1282).d_00));
                                deallocFixed_0_sysvq0asl(destX60Qh_1282);}
                              ;}
                            ;
                            returnLabelX60Qh_1284: ;}}}
                      break;
                      case IL64(1):
                      {
                        eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_1280.tape_0);}
                      break;
                      case IL64(2):
                      {
                        eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(destX60Qh_1280.tally_0);}
                      break;}
                    returnLabelX60Qh_1281: ;}}
                deallocFixed_0_sysvq0asl(destX60Qh_1277);}
              ;}
            ;
            returnLabelX60Qh_1279: ;}}
        (*X60Qlhs_105) = X60Qtmp_106;
        {
          {
            eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(made_22.fld_1);
            returnLabelX60Qh_1286: ;}}}}
    break;
    case IL64(2):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 made_23;
        {
          TallyArray_0_talxns6pf1 aX60Qh_1287 = (*a_126).d_00.tally_0;
          {
            {
              {
                eQwasmovedQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1((&(*(&made_23)).fld_1));
                returnLabelX60Qh_1299: ;}}
            made_23.fld_0 = IL64(0);
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 X60QcanRaiseX60Qh_1293 = slice_0_talxns6pf1(aX60Qh_1287, axis_11, start_1, stop_1, step_1);
            if  (X60QcanRaiseX60Qh_1293.fld_0) {
              made_23.fld_0 = X60QcanRaiseX60Qh_1293.fld_0;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_1294 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              {
                {
                  eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(X60QcanRaiseX60Qh_1293.fld_1);
                  returnLabelX60Qh_1301: ;}}
              exc_0_sysvq0asl = X60QexitExcX60Qh_1294;
              goto returnLabelX60Qh_1297;}
            ;
            TallyArray_0_talxns6pf1* X60QlhsX60Qh_1295 = (&made_23.fld_1);
            eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1((*X60QlhsX60Qh_1295));
            (*X60QlhsX60Qh_1295) = X60QcanRaiseX60Qh_1293.fld_1;
            eQwasmovedQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1((&X60QcanRaiseX60Qh_1293.fld_1));
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_1296 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(X60QcanRaiseX60Qh_1293.fld_1);
                returnLabelX60Qh_1303: ;}}
            exc_0_sysvq0asl = X60QexitExcX60Qh_1296;
            returnLabelX60Qh_1297: ;}}
        if  (made_23.fld_0) {
          result_59.fld_0 = made_23.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_81 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(made_23.fld_1);
              returnLabelX60Qh_1305: ;}}
          exc_0_sysvq0asl = X60QexitExc_81;
          return result_59;}
        ;
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_108 = (&result_59.fld_1);
        TallyArray_0_talxns6pf1 X60Qtmp_110 = made_23.fld_1;
        eQwasmovedQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1((&made_23.fld_1));
        void* X60Qxc_44 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm));
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_109 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*)X60Qxc_44);
        if  (X60Qtmp_109 == NIM_NIL) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_82 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(made_23.fld_1);
              returnLabelX60Qh_1307: ;}}
          exc_0_sysvq0asl = X60QexitExc_82;
          return (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
            .fld_0 = IL64(8), .fld_1 = result_59.fld_1}
          ;}
        ;
        (*X60Qtmp_109) = (X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
          .r_00 = IL64(0), .d_00 = (Array_Obj_0_dis5o5k5u1){
            .bk_0 = IL64(2), .tally_0 = X60Qtmp_110}}
        ;
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1308 = (*X60Qlhs_108);
          {
            if  (destX60Qh_1308) {
              NB8 X60QxX60Qh_1309 = arcDec_0_sysvq0asl((&(*destX60Qh_1308).r_00));
              if  (X60QxX60Qh_1309) {
                {
                  Array_Obj_0_dis5o5k5u1 destX60Qh_1311 = (*destX60Qh_1308).d_00;
                  {
                    switch (destX60Qh_1311.bk_0){
                      case IL64(0):
                      {
                        {
                          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_1313 = destX60Qh_1311.cpu_0;
                          {
                            if  (destX60Qh_1313) {
                              NB8 X60QxX60Qh_1314 = arcDec_0_sysvq0asl((&(*destX60Qh_1313).r_00));
                              if  (X60QxX60Qh_1314) {
                                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_1313).d_00));
                                deallocFixed_0_sysvq0asl(destX60Qh_1313);}
                              ;}
                            ;
                            returnLabelX60Qh_1315: ;}}}
                      break;
                      case IL64(1):
                      {
                        eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_1311.tape_0);}
                      break;
                      case IL64(2):
                      {
                        eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(destX60Qh_1311.tally_0);}
                      break;}
                    returnLabelX60Qh_1312: ;}}
                deallocFixed_0_sysvq0asl(destX60Qh_1308);}
              ;}
            ;
            returnLabelX60Qh_1310: ;}}
        (*X60Qlhs_108) = X60Qtmp_109;
        {
          {
            eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(made_23.fld_1);
            returnLabelX60Qh_1317: ;}}}}
    break;}
  return result_59;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm pickAt_0_dis5o5k5u1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_130, NI64 axis_15, NI64 at_1){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_60;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1320 = (&(*(&result_60)).fld_1);
        {
          (*destX60Qh_1320) = NIM_NIL;
          returnLabelX60Qh_1321: ;}}
      returnLabelX60Qh_1319: ;}}
  result_60.fld_0 = IL64(0);
  switch ((*a_130).d_00.bk_0){
    case IL64(0):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 made_24;
        {
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* aX60Qh_1322 = (*a_130).d_00.cpu_0;
          {
            {
              {
                {
                  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_1333 = (&(*(&made_24)).fld_1);
                  {
                    (*destX60Qh_1333) = NIM_NIL;
                    returnLabelX60Qh_1334: ;}}
                returnLabelX60Qh_1332: ;}}
            made_24.fld_0 = IL64(0);
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 X60QcanRaiseX60Qh_1326 = pick_0_cpuy20tdr1(aX60Qh_1322, axis_15, at_1);
            if  (X60QcanRaiseX60Qh_1326.fld_0) {
              made_24.fld_0 = X60QcanRaiseX60Qh_1326.fld_0;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_1327 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              {
                {
                  {
                    X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_1337 = X60QcanRaiseX60Qh_1326.fld_1;
                    {
                      if  (destX60Qh_1337) {
                        NB8 X60QxX60Qh_1338 = arcDec_0_sysvq0asl((&(*destX60Qh_1337).r_00));
                        if  (X60QxX60Qh_1338) {
                          eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_1337).d_00));
                          deallocFixed_0_sysvq0asl(destX60Qh_1337);}
                        ;}
                      ;
                      returnLabelX60Qh_1339: ;}}
                  returnLabelX60Qh_1336: ;}}
              exc_0_sysvq0asl = X60QexitExcX60Qh_1327;
              goto returnLabelX60Qh_1330;}
            ;
            X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60QlhsX60Qh_1328 = (&made_24.fld_1);
            {
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_1340 = (*X60QlhsX60Qh_1328);
              {
                if  (destX60Qh_1340) {
                  NB8 X60QxX60Qh_1341 = arcDec_0_sysvq0asl((&(*destX60Qh_1340).r_00));
                  if  (X60QxX60Qh_1341) {
                    eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_1340).d_00));
                    deallocFixed_0_sysvq0asl(destX60Qh_1340);}
                  ;}
                ;
                returnLabelX60Qh_1342: ;}}
            (*X60QlhsX60Qh_1328) = X60QcanRaiseX60Qh_1326.fld_1;
            {
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_1343 = (&X60QcanRaiseX60Qh_1326.fld_1);
              {
                (*destX60Qh_1343) = NIM_NIL;
                returnLabelX60Qh_1344: ;}}
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_1329 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                {
                  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_1347 = X60QcanRaiseX60Qh_1326.fld_1;
                  {
                    if  (destX60Qh_1347) {
                      NB8 X60QxX60Qh_1348 = arcDec_0_sysvq0asl((&(*destX60Qh_1347).r_00));
                      if  (X60QxX60Qh_1348) {
                        eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_1347).d_00));
                        deallocFixed_0_sysvq0asl(destX60Qh_1347);}
                      ;}
                    ;
                    returnLabelX60Qh_1349: ;}}
                returnLabelX60Qh_1346: ;}}
            exc_0_sysvq0asl = X60QexitExcX60Qh_1329;
            returnLabelX60Qh_1330: ;}}
        if  (made_24.fld_0) {
          result_60.fld_0 = made_24.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_83 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              {
                X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_1352 = made_24.fld_1;
                {
                  if  (destX60Qh_1352) {
                    NB8 X60QxX60Qh_1353 = arcDec_0_sysvq0asl((&(*destX60Qh_1352).r_00));
                    if  (X60QxX60Qh_1353) {
                      eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_1352).d_00));
                      deallocFixed_0_sysvq0asl(destX60Qh_1352);}
                    ;}
                  ;
                  returnLabelX60Qh_1354: ;}}
              returnLabelX60Qh_1351: ;}}
          exc_0_sysvq0asl = X60QexitExc_83;
          return result_60;}
        ;
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_111 = (&result_60.fld_1);
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60Qtmp_113 = made_24.fld_1;
        {
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_1355 = (&made_24.fld_1);
          {
            (*destX60Qh_1355) = NIM_NIL;
            returnLabelX60Qh_1356: ;}}
        void* X60Qxc_45 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm));
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_112 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*)X60Qxc_45);
        if  (X60Qtmp_112 == NIM_NIL) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_84 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              {
                X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_1359 = made_24.fld_1;
                {
                  if  (destX60Qh_1359) {
                    NB8 X60QxX60Qh_1360 = arcDec_0_sysvq0asl((&(*destX60Qh_1359).r_00));
                    if  (X60QxX60Qh_1360) {
                      eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_1359).d_00));
                      deallocFixed_0_sysvq0asl(destX60Qh_1359);}
                    ;}
                  ;
                  returnLabelX60Qh_1361: ;}}
              returnLabelX60Qh_1358: ;}}
          exc_0_sysvq0asl = X60QexitExc_84;
          return (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
            .fld_0 = IL64(8), .fld_1 = result_60.fld_1}
          ;}
        ;
        (*X60Qtmp_112) = (X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
          .r_00 = IL64(0), .d_00 = (Array_Obj_0_dis5o5k5u1){
            .bk_0 = IL64(0), .cpu_0 = X60Qtmp_113}}
        ;
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1362 = (*X60Qlhs_111);
          {
            if  (destX60Qh_1362) {
              NB8 X60QxX60Qh_1363 = arcDec_0_sysvq0asl((&(*destX60Qh_1362).r_00));
              if  (X60QxX60Qh_1363) {
                {
                  Array_Obj_0_dis5o5k5u1 destX60Qh_1365 = (*destX60Qh_1362).d_00;
                  {
                    switch (destX60Qh_1365.bk_0){
                      case IL64(0):
                      {
                        {
                          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_1367 = destX60Qh_1365.cpu_0;
                          {
                            if  (destX60Qh_1367) {
                              NB8 X60QxX60Qh_1368 = arcDec_0_sysvq0asl((&(*destX60Qh_1367).r_00));
                              if  (X60QxX60Qh_1368) {
                                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_1367).d_00));
                                deallocFixed_0_sysvq0asl(destX60Qh_1367);}
                              ;}
                            ;
                            returnLabelX60Qh_1369: ;}}}
                      break;
                      case IL64(1):
                      {
                        eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_1365.tape_0);}
                      break;
                      case IL64(2):
                      {
                        eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(destX60Qh_1365.tally_0);}
                      break;}
                    returnLabelX60Qh_1366: ;}}
                deallocFixed_0_sysvq0asl(destX60Qh_1362);}
              ;}
            ;
            returnLabelX60Qh_1364: ;}}
        (*X60Qlhs_111) = X60Qtmp_112;
        {
          {
            {
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_1372 = made_24.fld_1;
              {
                if  (destX60Qh_1372) {
                  NB8 X60QxX60Qh_1373 = arcDec_0_sysvq0asl((&(*destX60Qh_1372).r_00));
                  if  (X60QxX60Qh_1373) {
                    eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_1372).d_00));
                    deallocFixed_0_sysvq0asl(destX60Qh_1372);}
                  ;}
                ;
                returnLabelX60Qh_1374: ;}}
            returnLabelX60Qh_1371: ;}}}}
    break;
    case IL64(1):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 made_25;
        {
          TapeArray_0_tap0nnptj1 aX60Qh_1375 = (*a_130).d_00.tape_0;
          {
            {
              {
                eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&(*(&made_25)).fld_1));
                returnLabelX60Qh_1385: ;}}
            made_25.fld_0 = IL64(0);
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 X60QcanRaiseX60Qh_1379 = pick_0_tap0nnptj1(aX60Qh_1375, axis_15, at_1);
            if  (X60QcanRaiseX60Qh_1379.fld_0) {
              made_25.fld_0 = X60QcanRaiseX60Qh_1379.fld_0;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_1380 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              {
                {
                  eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60QcanRaiseX60Qh_1379.fld_1);
                  returnLabelX60Qh_1387: ;}}
              exc_0_sysvq0asl = X60QexitExcX60Qh_1380;
              goto returnLabelX60Qh_1383;}
            ;
            TapeArray_0_tap0nnptj1* X60QlhsX60Qh_1381 = (&made_25.fld_1);
            eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((*X60QlhsX60Qh_1381));
            (*X60QlhsX60Qh_1381) = X60QcanRaiseX60Qh_1379.fld_1;
            eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&X60QcanRaiseX60Qh_1379.fld_1));
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_1382 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60QcanRaiseX60Qh_1379.fld_1);
                returnLabelX60Qh_1389: ;}}
            exc_0_sysvq0asl = X60QexitExcX60Qh_1382;
            returnLabelX60Qh_1383: ;}}
        if  (made_25.fld_0) {
          result_60.fld_0 = made_25.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_85 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(made_25.fld_1);
              returnLabelX60Qh_1391: ;}}
          exc_0_sysvq0asl = X60QexitExc_85;
          return result_60;}
        ;
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_114 = (&result_60.fld_1);
        TapeArray_0_tap0nnptj1 X60Qtmp_116 = made_25.fld_1;
        eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&made_25.fld_1));
        void* X60Qxc_46 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm));
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_115 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*)X60Qxc_46);
        if  (X60Qtmp_115 == NIM_NIL) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_86 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(made_25.fld_1);
              returnLabelX60Qh_1393: ;}}
          exc_0_sysvq0asl = X60QexitExc_86;
          return (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
            .fld_0 = IL64(8), .fld_1 = result_60.fld_1}
          ;}
        ;
        (*X60Qtmp_115) = (X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
          .r_00 = IL64(0), .d_00 = (Array_Obj_0_dis5o5k5u1){
            .bk_0 = IL64(1), .tape_0 = X60Qtmp_116}}
        ;
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1394 = (*X60Qlhs_114);
          {
            if  (destX60Qh_1394) {
              NB8 X60QxX60Qh_1395 = arcDec_0_sysvq0asl((&(*destX60Qh_1394).r_00));
              if  (X60QxX60Qh_1395) {
                {
                  Array_Obj_0_dis5o5k5u1 destX60Qh_1397 = (*destX60Qh_1394).d_00;
                  {
                    switch (destX60Qh_1397.bk_0){
                      case IL64(0):
                      {
                        {
                          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_1399 = destX60Qh_1397.cpu_0;
                          {
                            if  (destX60Qh_1399) {
                              NB8 X60QxX60Qh_1400 = arcDec_0_sysvq0asl((&(*destX60Qh_1399).r_00));
                              if  (X60QxX60Qh_1400) {
                                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_1399).d_00));
                                deallocFixed_0_sysvq0asl(destX60Qh_1399);}
                              ;}
                            ;
                            returnLabelX60Qh_1401: ;}}}
                      break;
                      case IL64(1):
                      {
                        eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_1397.tape_0);}
                      break;
                      case IL64(2):
                      {
                        eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(destX60Qh_1397.tally_0);}
                      break;}
                    returnLabelX60Qh_1398: ;}}
                deallocFixed_0_sysvq0asl(destX60Qh_1394);}
              ;}
            ;
            returnLabelX60Qh_1396: ;}}
        (*X60Qlhs_114) = X60Qtmp_115;
        {
          {
            eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(made_25.fld_1);
            returnLabelX60Qh_1403: ;}}}}
    break;
    case IL64(2):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 made_26;
        {
          TallyArray_0_talxns6pf1 aX60Qh_1404 = (*a_130).d_00.tally_0;
          {
            {
              {
                eQwasmovedQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1((&(*(&made_26)).fld_1));
                returnLabelX60Qh_1414: ;}}
            made_26.fld_0 = IL64(0);
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 X60QcanRaiseX60Qh_1408 = pick_0_talxns6pf1(aX60Qh_1404, axis_15, at_1);
            if  (X60QcanRaiseX60Qh_1408.fld_0) {
              made_26.fld_0 = X60QcanRaiseX60Qh_1408.fld_0;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_1409 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              {
                {
                  eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(X60QcanRaiseX60Qh_1408.fld_1);
                  returnLabelX60Qh_1416: ;}}
              exc_0_sysvq0asl = X60QexitExcX60Qh_1409;
              goto returnLabelX60Qh_1412;}
            ;
            TallyArray_0_talxns6pf1* X60QlhsX60Qh_1410 = (&made_26.fld_1);
            eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1((*X60QlhsX60Qh_1410));
            (*X60QlhsX60Qh_1410) = X60QcanRaiseX60Qh_1408.fld_1;
            eQwasmovedQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1((&X60QcanRaiseX60Qh_1408.fld_1));
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_1411 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(X60QcanRaiseX60Qh_1408.fld_1);
                returnLabelX60Qh_1418: ;}}
            exc_0_sysvq0asl = X60QexitExcX60Qh_1411;
            returnLabelX60Qh_1412: ;}}
        if  (made_26.fld_0) {
          result_60.fld_0 = made_26.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_87 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(made_26.fld_1);
              returnLabelX60Qh_1420: ;}}
          exc_0_sysvq0asl = X60QexitExc_87;
          return result_60;}
        ;
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_117 = (&result_60.fld_1);
        TallyArray_0_talxns6pf1 X60Qtmp_119 = made_26.fld_1;
        eQwasmovedQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1((&made_26.fld_1));
        void* X60Qxc_47 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm));
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_118 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*)X60Qxc_47);
        if  (X60Qtmp_118 == NIM_NIL) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_88 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(made_26.fld_1);
              returnLabelX60Qh_1422: ;}}
          exc_0_sysvq0asl = X60QexitExc_88;
          return (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
            .fld_0 = IL64(8), .fld_1 = result_60.fld_1}
          ;}
        ;
        (*X60Qtmp_118) = (X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
          .r_00 = IL64(0), .d_00 = (Array_Obj_0_dis5o5k5u1){
            .bk_0 = IL64(2), .tally_0 = X60Qtmp_119}}
        ;
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1423 = (*X60Qlhs_117);
          {
            if  (destX60Qh_1423) {
              NB8 X60QxX60Qh_1424 = arcDec_0_sysvq0asl((&(*destX60Qh_1423).r_00));
              if  (X60QxX60Qh_1424) {
                {
                  Array_Obj_0_dis5o5k5u1 destX60Qh_1426 = (*destX60Qh_1423).d_00;
                  {
                    switch (destX60Qh_1426.bk_0){
                      case IL64(0):
                      {
                        {
                          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_1428 = destX60Qh_1426.cpu_0;
                          {
                            if  (destX60Qh_1428) {
                              NB8 X60QxX60Qh_1429 = arcDec_0_sysvq0asl((&(*destX60Qh_1428).r_00));
                              if  (X60QxX60Qh_1429) {
                                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_1428).d_00));
                                deallocFixed_0_sysvq0asl(destX60Qh_1428);}
                              ;}
                            ;
                            returnLabelX60Qh_1430: ;}}}
                      break;
                      case IL64(1):
                      {
                        eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_1426.tape_0);}
                      break;
                      case IL64(2):
                      {
                        eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(destX60Qh_1426.tally_0);}
                      break;}
                    returnLabelX60Qh_1427: ;}}
                deallocFixed_0_sysvq0asl(destX60Qh_1423);}
              ;}
            ;
            returnLabelX60Qh_1425: ;}}
        (*X60Qlhs_117) = X60Qtmp_118;
        {
          {
            eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(made_26.fld_1);
            returnLabelX60Qh_1432: ;}}}}
    break;}
  return result_60;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm broadcastToAt_0_dis5o5k5u1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_134, seq_0_Iotb7mc_alg6wab0a shape_11){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_61;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1435 = (&(*(&result_61)).fld_1);
        {
          (*destX60Qh_1435) = NIM_NIL;
          returnLabelX60Qh_1436: ;}}
      returnLabelX60Qh_1434: ;}}
  result_61.fld_0 = IL64(0);
  switch ((*a_134).d_00.bk_0){
    case IL64(0):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 made_27;
        {
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* aX60Qh_1437 = (*a_134).d_00.cpu_0;
          {
            {
              {
                {
                  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_1447 = (&(*(&made_27)).fld_1);
                  {
                    (*destX60Qh_1447) = NIM_NIL;
                    returnLabelX60Qh_1448: ;}}
                returnLabelX60Qh_1446: ;}}
            made_27.fld_0 = IL64(0);
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 X60QcanRaiseX60Qh_1440 = broadcastTo_0_cpuy20tdr1(aX60Qh_1437, shape_11);
            if  (X60QcanRaiseX60Qh_1440.fld_0) {
              made_27.fld_0 = X60QcanRaiseX60Qh_1440.fld_0;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_1441 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              {
                {
                  {
                    X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_1451 = X60QcanRaiseX60Qh_1440.fld_1;
                    {
                      if  (destX60Qh_1451) {
                        NB8 X60QxX60Qh_1452 = arcDec_0_sysvq0asl((&(*destX60Qh_1451).r_00));
                        if  (X60QxX60Qh_1452) {
                          eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_1451).d_00));
                          deallocFixed_0_sysvq0asl(destX60Qh_1451);}
                        ;}
                      ;
                      returnLabelX60Qh_1453: ;}}
                  returnLabelX60Qh_1450: ;}}
              exc_0_sysvq0asl = X60QexitExcX60Qh_1441;
              goto returnLabelX60Qh_1444;}
            ;
            X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60QlhsX60Qh_1442 = (&made_27.fld_1);
            {
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_1454 = (*X60QlhsX60Qh_1442);
              {
                if  (destX60Qh_1454) {
                  NB8 X60QxX60Qh_1455 = arcDec_0_sysvq0asl((&(*destX60Qh_1454).r_00));
                  if  (X60QxX60Qh_1455) {
                    eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_1454).d_00));
                    deallocFixed_0_sysvq0asl(destX60Qh_1454);}
                  ;}
                ;
                returnLabelX60Qh_1456: ;}}
            (*X60QlhsX60Qh_1442) = X60QcanRaiseX60Qh_1440.fld_1;
            {
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_1457 = (&X60QcanRaiseX60Qh_1440.fld_1);
              {
                (*destX60Qh_1457) = NIM_NIL;
                returnLabelX60Qh_1458: ;}}
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_1443 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                {
                  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_1461 = X60QcanRaiseX60Qh_1440.fld_1;
                  {
                    if  (destX60Qh_1461) {
                      NB8 X60QxX60Qh_1462 = arcDec_0_sysvq0asl((&(*destX60Qh_1461).r_00));
                      if  (X60QxX60Qh_1462) {
                        eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_1461).d_00));
                        deallocFixed_0_sysvq0asl(destX60Qh_1461);}
                      ;}
                    ;
                    returnLabelX60Qh_1463: ;}}
                returnLabelX60Qh_1460: ;}}
            exc_0_sysvq0asl = X60QexitExcX60Qh_1443;
            returnLabelX60Qh_1444: ;}}
        if  (made_27.fld_0) {
          result_61.fld_0 = made_27.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_89 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              {
                X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_1466 = made_27.fld_1;
                {
                  if  (destX60Qh_1466) {
                    NB8 X60QxX60Qh_1467 = arcDec_0_sysvq0asl((&(*destX60Qh_1466).r_00));
                    if  (X60QxX60Qh_1467) {
                      eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_1466).d_00));
                      deallocFixed_0_sysvq0asl(destX60Qh_1466);}
                    ;}
                  ;
                  returnLabelX60Qh_1468: ;}}
              returnLabelX60Qh_1465: ;}}
          exc_0_sysvq0asl = X60QexitExc_89;
          return result_61;}
        ;
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_120 = (&result_61.fld_1);
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60Qtmp_122 = made_27.fld_1;
        {
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_1469 = (&made_27.fld_1);
          {
            (*destX60Qh_1469) = NIM_NIL;
            returnLabelX60Qh_1470: ;}}
        void* X60Qxc_48 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm));
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_121 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*)X60Qxc_48);
        if  (X60Qtmp_121 == NIM_NIL) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_90 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              {
                X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_1473 = made_27.fld_1;
                {
                  if  (destX60Qh_1473) {
                    NB8 X60QxX60Qh_1474 = arcDec_0_sysvq0asl((&(*destX60Qh_1473).r_00));
                    if  (X60QxX60Qh_1474) {
                      eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_1473).d_00));
                      deallocFixed_0_sysvq0asl(destX60Qh_1473);}
                    ;}
                  ;
                  returnLabelX60Qh_1475: ;}}
              returnLabelX60Qh_1472: ;}}
          exc_0_sysvq0asl = X60QexitExc_90;
          return (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
            .fld_0 = IL64(8), .fld_1 = result_61.fld_1}
          ;}
        ;
        (*X60Qtmp_121) = (X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
          .r_00 = IL64(0), .d_00 = (Array_Obj_0_dis5o5k5u1){
            .bk_0 = IL64(0), .cpu_0 = X60Qtmp_122}}
        ;
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1476 = (*X60Qlhs_120);
          {
            if  (destX60Qh_1476) {
              NB8 X60QxX60Qh_1477 = arcDec_0_sysvq0asl((&(*destX60Qh_1476).r_00));
              if  (X60QxX60Qh_1477) {
                {
                  Array_Obj_0_dis5o5k5u1 destX60Qh_1479 = (*destX60Qh_1476).d_00;
                  {
                    switch (destX60Qh_1479.bk_0){
                      case IL64(0):
                      {
                        {
                          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_1481 = destX60Qh_1479.cpu_0;
                          {
                            if  (destX60Qh_1481) {
                              NB8 X60QxX60Qh_1482 = arcDec_0_sysvq0asl((&(*destX60Qh_1481).r_00));
                              if  (X60QxX60Qh_1482) {
                                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_1481).d_00));
                                deallocFixed_0_sysvq0asl(destX60Qh_1481);}
                              ;}
                            ;
                            returnLabelX60Qh_1483: ;}}}
                      break;
                      case IL64(1):
                      {
                        eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_1479.tape_0);}
                      break;
                      case IL64(2):
                      {
                        eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(destX60Qh_1479.tally_0);}
                      break;}
                    returnLabelX60Qh_1480: ;}}
                deallocFixed_0_sysvq0asl(destX60Qh_1476);}
              ;}
            ;
            returnLabelX60Qh_1478: ;}}
        (*X60Qlhs_120) = X60Qtmp_121;
        {
          {
            {
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_1486 = made_27.fld_1;
              {
                if  (destX60Qh_1486) {
                  NB8 X60QxX60Qh_1487 = arcDec_0_sysvq0asl((&(*destX60Qh_1486).r_00));
                  if  (X60QxX60Qh_1487) {
                    eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_1486).d_00));
                    deallocFixed_0_sysvq0asl(destX60Qh_1486);}
                  ;}
                ;
                returnLabelX60Qh_1488: ;}}
            returnLabelX60Qh_1485: ;}}}}
    break;
    case IL64(1):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 made_28;
        {
          TapeArray_0_tap0nnptj1 aX60Qh_1489 = (*a_134).d_00.tape_0;
          {
            {
              {
                eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&(*(&made_28)).fld_1));
                returnLabelX60Qh_1498: ;}}
            made_28.fld_0 = IL64(0);
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 X60QcanRaiseX60Qh_1492 = broadcastTo_0_tap0nnptj1(aX60Qh_1489, shape_11);
            if  (X60QcanRaiseX60Qh_1492.fld_0) {
              made_28.fld_0 = X60QcanRaiseX60Qh_1492.fld_0;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_1493 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              {
                {
                  eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60QcanRaiseX60Qh_1492.fld_1);
                  returnLabelX60Qh_1500: ;}}
              exc_0_sysvq0asl = X60QexitExcX60Qh_1493;
              goto returnLabelX60Qh_1496;}
            ;
            TapeArray_0_tap0nnptj1* X60QlhsX60Qh_1494 = (&made_28.fld_1);
            eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((*X60QlhsX60Qh_1494));
            (*X60QlhsX60Qh_1494) = X60QcanRaiseX60Qh_1492.fld_1;
            eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&X60QcanRaiseX60Qh_1492.fld_1));
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_1495 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60QcanRaiseX60Qh_1492.fld_1);
                returnLabelX60Qh_1502: ;}}
            exc_0_sysvq0asl = X60QexitExcX60Qh_1495;
            returnLabelX60Qh_1496: ;}}
        if  (made_28.fld_0) {
          result_61.fld_0 = made_28.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_91 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(made_28.fld_1);
              returnLabelX60Qh_1504: ;}}
          exc_0_sysvq0asl = X60QexitExc_91;
          return result_61;}
        ;
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_123 = (&result_61.fld_1);
        TapeArray_0_tap0nnptj1 X60Qtmp_125 = made_28.fld_1;
        eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&made_28.fld_1));
        void* X60Qxc_49 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm));
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_124 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*)X60Qxc_49);
        if  (X60Qtmp_124 == NIM_NIL) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_92 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(made_28.fld_1);
              returnLabelX60Qh_1506: ;}}
          exc_0_sysvq0asl = X60QexitExc_92;
          return (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
            .fld_0 = IL64(8), .fld_1 = result_61.fld_1}
          ;}
        ;
        (*X60Qtmp_124) = (X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
          .r_00 = IL64(0), .d_00 = (Array_Obj_0_dis5o5k5u1){
            .bk_0 = IL64(1), .tape_0 = X60Qtmp_125}}
        ;
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1507 = (*X60Qlhs_123);
          {
            if  (destX60Qh_1507) {
              NB8 X60QxX60Qh_1508 = arcDec_0_sysvq0asl((&(*destX60Qh_1507).r_00));
              if  (X60QxX60Qh_1508) {
                {
                  Array_Obj_0_dis5o5k5u1 destX60Qh_1510 = (*destX60Qh_1507).d_00;
                  {
                    switch (destX60Qh_1510.bk_0){
                      case IL64(0):
                      {
                        {
                          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_1512 = destX60Qh_1510.cpu_0;
                          {
                            if  (destX60Qh_1512) {
                              NB8 X60QxX60Qh_1513 = arcDec_0_sysvq0asl((&(*destX60Qh_1512).r_00));
                              if  (X60QxX60Qh_1513) {
                                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_1512).d_00));
                                deallocFixed_0_sysvq0asl(destX60Qh_1512);}
                              ;}
                            ;
                            returnLabelX60Qh_1514: ;}}}
                      break;
                      case IL64(1):
                      {
                        eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_1510.tape_0);}
                      break;
                      case IL64(2):
                      {
                        eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(destX60Qh_1510.tally_0);}
                      break;}
                    returnLabelX60Qh_1511: ;}}
                deallocFixed_0_sysvq0asl(destX60Qh_1507);}
              ;}
            ;
            returnLabelX60Qh_1509: ;}}
        (*X60Qlhs_123) = X60Qtmp_124;
        {
          {
            eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(made_28.fld_1);
            returnLabelX60Qh_1516: ;}}}}
    break;
    case IL64(2):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 made_29;
        {
          TallyArray_0_talxns6pf1 aX60Qh_1517 = (*a_134).d_00.tally_0;
          {
            {
              {
                eQwasmovedQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1((&(*(&made_29)).fld_1));
                returnLabelX60Qh_1526: ;}}
            made_29.fld_0 = IL64(0);
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 X60QcanRaiseX60Qh_1520 = broadcastTo_0_talxns6pf1(aX60Qh_1517, shape_11);
            if  (X60QcanRaiseX60Qh_1520.fld_0) {
              made_29.fld_0 = X60QcanRaiseX60Qh_1520.fld_0;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_1521 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              {
                {
                  eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(X60QcanRaiseX60Qh_1520.fld_1);
                  returnLabelX60Qh_1528: ;}}
              exc_0_sysvq0asl = X60QexitExcX60Qh_1521;
              goto returnLabelX60Qh_1524;}
            ;
            TallyArray_0_talxns6pf1* X60QlhsX60Qh_1522 = (&made_29.fld_1);
            eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1((*X60QlhsX60Qh_1522));
            (*X60QlhsX60Qh_1522) = X60QcanRaiseX60Qh_1520.fld_1;
            eQwasmovedQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1((&X60QcanRaiseX60Qh_1520.fld_1));
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_1523 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(X60QcanRaiseX60Qh_1520.fld_1);
                returnLabelX60Qh_1530: ;}}
            exc_0_sysvq0asl = X60QexitExcX60Qh_1523;
            returnLabelX60Qh_1524: ;}}
        if  (made_29.fld_0) {
          result_61.fld_0 = made_29.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_93 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(made_29.fld_1);
              returnLabelX60Qh_1532: ;}}
          exc_0_sysvq0asl = X60QexitExc_93;
          return result_61;}
        ;
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_126 = (&result_61.fld_1);
        TallyArray_0_talxns6pf1 X60Qtmp_128 = made_29.fld_1;
        eQwasmovedQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1((&made_29.fld_1));
        void* X60Qxc_50 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm));
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_127 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*)X60Qxc_50);
        if  (X60Qtmp_127 == NIM_NIL) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_94 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(made_29.fld_1);
              returnLabelX60Qh_1534: ;}}
          exc_0_sysvq0asl = X60QexitExc_94;
          return (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
            .fld_0 = IL64(8), .fld_1 = result_61.fld_1}
          ;}
        ;
        (*X60Qtmp_127) = (X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
          .r_00 = IL64(0), .d_00 = (Array_Obj_0_dis5o5k5u1){
            .bk_0 = IL64(2), .tally_0 = X60Qtmp_128}}
        ;
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1535 = (*X60Qlhs_126);
          {
            if  (destX60Qh_1535) {
              NB8 X60QxX60Qh_1536 = arcDec_0_sysvq0asl((&(*destX60Qh_1535).r_00));
              if  (X60QxX60Qh_1536) {
                {
                  Array_Obj_0_dis5o5k5u1 destX60Qh_1538 = (*destX60Qh_1535).d_00;
                  {
                    switch (destX60Qh_1538.bk_0){
                      case IL64(0):
                      {
                        {
                          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_1540 = destX60Qh_1538.cpu_0;
                          {
                            if  (destX60Qh_1540) {
                              NB8 X60QxX60Qh_1541 = arcDec_0_sysvq0asl((&(*destX60Qh_1540).r_00));
                              if  (X60QxX60Qh_1541) {
                                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_1540).d_00));
                                deallocFixed_0_sysvq0asl(destX60Qh_1540);}
                              ;}
                            ;
                            returnLabelX60Qh_1542: ;}}}
                      break;
                      case IL64(1):
                      {
                        eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_1538.tape_0);}
                      break;
                      case IL64(2):
                      {
                        eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(destX60Qh_1538.tally_0);}
                      break;}
                    returnLabelX60Qh_1539: ;}}
                deallocFixed_0_sysvq0asl(destX60Qh_1535);}
              ;}
            ;
            returnLabelX60Qh_1537: ;}}
        (*X60Qlhs_126) = X60Qtmp_127;
        {
          {
            eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(made_29.fld_1);
            returnLabelX60Qh_1544: ;}}}}
    break;}
  return result_61;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm diagonalAt_0_dis5o5k5u1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_138, NI64 offset_1){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_62;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1547 = (&(*(&result_62)).fld_1);
        {
          (*destX60Qh_1547) = NIM_NIL;
          returnLabelX60Qh_1548: ;}}
      returnLabelX60Qh_1546: ;}}
  result_62.fld_0 = IL64(0);
  switch ((*a_138).d_00.bk_0){
    case IL64(0):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 made_30;
        {
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* aX60Qh_1549 = (*a_138).d_00.cpu_0;
          {
            {
              {
                {
                  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_1559 = (&(*(&made_30)).fld_1);
                  {
                    (*destX60Qh_1559) = NIM_NIL;
                    returnLabelX60Qh_1560: ;}}
                returnLabelX60Qh_1558: ;}}
            made_30.fld_0 = IL64(0);
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 X60QcanRaiseX60Qh_1552 = diagonal_0_cpuy20tdr1(aX60Qh_1549, offset_1);
            if  (X60QcanRaiseX60Qh_1552.fld_0) {
              made_30.fld_0 = X60QcanRaiseX60Qh_1552.fld_0;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_1553 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              {
                {
                  {
                    X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_1563 = X60QcanRaiseX60Qh_1552.fld_1;
                    {
                      if  (destX60Qh_1563) {
                        NB8 X60QxX60Qh_1564 = arcDec_0_sysvq0asl((&(*destX60Qh_1563).r_00));
                        if  (X60QxX60Qh_1564) {
                          eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_1563).d_00));
                          deallocFixed_0_sysvq0asl(destX60Qh_1563);}
                        ;}
                      ;
                      returnLabelX60Qh_1565: ;}}
                  returnLabelX60Qh_1562: ;}}
              exc_0_sysvq0asl = X60QexitExcX60Qh_1553;
              goto returnLabelX60Qh_1556;}
            ;
            X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60QlhsX60Qh_1554 = (&made_30.fld_1);
            {
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_1566 = (*X60QlhsX60Qh_1554);
              {
                if  (destX60Qh_1566) {
                  NB8 X60QxX60Qh_1567 = arcDec_0_sysvq0asl((&(*destX60Qh_1566).r_00));
                  if  (X60QxX60Qh_1567) {
                    eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_1566).d_00));
                    deallocFixed_0_sysvq0asl(destX60Qh_1566);}
                  ;}
                ;
                returnLabelX60Qh_1568: ;}}
            (*X60QlhsX60Qh_1554) = X60QcanRaiseX60Qh_1552.fld_1;
            {
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_1569 = (&X60QcanRaiseX60Qh_1552.fld_1);
              {
                (*destX60Qh_1569) = NIM_NIL;
                returnLabelX60Qh_1570: ;}}
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_1555 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                {
                  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_1573 = X60QcanRaiseX60Qh_1552.fld_1;
                  {
                    if  (destX60Qh_1573) {
                      NB8 X60QxX60Qh_1574 = arcDec_0_sysvq0asl((&(*destX60Qh_1573).r_00));
                      if  (X60QxX60Qh_1574) {
                        eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_1573).d_00));
                        deallocFixed_0_sysvq0asl(destX60Qh_1573);}
                      ;}
                    ;
                    returnLabelX60Qh_1575: ;}}
                returnLabelX60Qh_1572: ;}}
            exc_0_sysvq0asl = X60QexitExcX60Qh_1555;
            returnLabelX60Qh_1556: ;}}
        if  (made_30.fld_0) {
          result_62.fld_0 = made_30.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_95 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              {
                X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_1578 = made_30.fld_1;
                {
                  if  (destX60Qh_1578) {
                    NB8 X60QxX60Qh_1579 = arcDec_0_sysvq0asl((&(*destX60Qh_1578).r_00));
                    if  (X60QxX60Qh_1579) {
                      eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_1578).d_00));
                      deallocFixed_0_sysvq0asl(destX60Qh_1578);}
                    ;}
                  ;
                  returnLabelX60Qh_1580: ;}}
              returnLabelX60Qh_1577: ;}}
          exc_0_sysvq0asl = X60QexitExc_95;
          return result_62;}
        ;
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_129 = (&result_62.fld_1);
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60Qtmp_131 = made_30.fld_1;
        {
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_1581 = (&made_30.fld_1);
          {
            (*destX60Qh_1581) = NIM_NIL;
            returnLabelX60Qh_1582: ;}}
        void* X60Qxc_51 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm));
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_130 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*)X60Qxc_51);
        if  (X60Qtmp_130 == NIM_NIL) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_96 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              {
                X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_1585 = made_30.fld_1;
                {
                  if  (destX60Qh_1585) {
                    NB8 X60QxX60Qh_1586 = arcDec_0_sysvq0asl((&(*destX60Qh_1585).r_00));
                    if  (X60QxX60Qh_1586) {
                      eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_1585).d_00));
                      deallocFixed_0_sysvq0asl(destX60Qh_1585);}
                    ;}
                  ;
                  returnLabelX60Qh_1587: ;}}
              returnLabelX60Qh_1584: ;}}
          exc_0_sysvq0asl = X60QexitExc_96;
          return (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
            .fld_0 = IL64(8), .fld_1 = result_62.fld_1}
          ;}
        ;
        (*X60Qtmp_130) = (X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
          .r_00 = IL64(0), .d_00 = (Array_Obj_0_dis5o5k5u1){
            .bk_0 = IL64(0), .cpu_0 = X60Qtmp_131}}
        ;
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1588 = (*X60Qlhs_129);
          {
            if  (destX60Qh_1588) {
              NB8 X60QxX60Qh_1589 = arcDec_0_sysvq0asl((&(*destX60Qh_1588).r_00));
              if  (X60QxX60Qh_1589) {
                {
                  Array_Obj_0_dis5o5k5u1 destX60Qh_1591 = (*destX60Qh_1588).d_00;
                  {
                    switch (destX60Qh_1591.bk_0){
                      case IL64(0):
                      {
                        {
                          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_1593 = destX60Qh_1591.cpu_0;
                          {
                            if  (destX60Qh_1593) {
                              NB8 X60QxX60Qh_1594 = arcDec_0_sysvq0asl((&(*destX60Qh_1593).r_00));
                              if  (X60QxX60Qh_1594) {
                                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_1593).d_00));
                                deallocFixed_0_sysvq0asl(destX60Qh_1593);}
                              ;}
                            ;
                            returnLabelX60Qh_1595: ;}}}
                      break;
                      case IL64(1):
                      {
                        eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_1591.tape_0);}
                      break;
                      case IL64(2):
                      {
                        eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(destX60Qh_1591.tally_0);}
                      break;}
                    returnLabelX60Qh_1592: ;}}
                deallocFixed_0_sysvq0asl(destX60Qh_1588);}
              ;}
            ;
            returnLabelX60Qh_1590: ;}}
        (*X60Qlhs_129) = X60Qtmp_130;
        {
          {
            {
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_1598 = made_30.fld_1;
              {
                if  (destX60Qh_1598) {
                  NB8 X60QxX60Qh_1599 = arcDec_0_sysvq0asl((&(*destX60Qh_1598).r_00));
                  if  (X60QxX60Qh_1599) {
                    eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_1598).d_00));
                    deallocFixed_0_sysvq0asl(destX60Qh_1598);}
                  ;}
                ;
                returnLabelX60Qh_1600: ;}}
            returnLabelX60Qh_1597: ;}}}}
    break;
    case IL64(1):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 made_31;
        {
          TapeArray_0_tap0nnptj1 aX60Qh_1601 = (*a_138).d_00.tape_0;
          {
            {
              {
                eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&(*(&made_31)).fld_1));
                returnLabelX60Qh_1610: ;}}
            made_31.fld_0 = IL64(0);
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 X60QcanRaiseX60Qh_1604 = diagonal_0_tap0nnptj1(aX60Qh_1601, offset_1);
            if  (X60QcanRaiseX60Qh_1604.fld_0) {
              made_31.fld_0 = X60QcanRaiseX60Qh_1604.fld_0;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_1605 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              {
                {
                  eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60QcanRaiseX60Qh_1604.fld_1);
                  returnLabelX60Qh_1612: ;}}
              exc_0_sysvq0asl = X60QexitExcX60Qh_1605;
              goto returnLabelX60Qh_1608;}
            ;
            TapeArray_0_tap0nnptj1* X60QlhsX60Qh_1606 = (&made_31.fld_1);
            eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((*X60QlhsX60Qh_1606));
            (*X60QlhsX60Qh_1606) = X60QcanRaiseX60Qh_1604.fld_1;
            eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&X60QcanRaiseX60Qh_1604.fld_1));
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_1607 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60QcanRaiseX60Qh_1604.fld_1);
                returnLabelX60Qh_1614: ;}}
            exc_0_sysvq0asl = X60QexitExcX60Qh_1607;
            returnLabelX60Qh_1608: ;}}
        if  (made_31.fld_0) {
          result_62.fld_0 = made_31.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_97 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(made_31.fld_1);
              returnLabelX60Qh_1616: ;}}
          exc_0_sysvq0asl = X60QexitExc_97;
          return result_62;}
        ;
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_132 = (&result_62.fld_1);
        TapeArray_0_tap0nnptj1 X60Qtmp_134 = made_31.fld_1;
        eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&made_31.fld_1));
        void* X60Qxc_52 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm));
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_133 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*)X60Qxc_52);
        if  (X60Qtmp_133 == NIM_NIL) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_98 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(made_31.fld_1);
              returnLabelX60Qh_1618: ;}}
          exc_0_sysvq0asl = X60QexitExc_98;
          return (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
            .fld_0 = IL64(8), .fld_1 = result_62.fld_1}
          ;}
        ;
        (*X60Qtmp_133) = (X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
          .r_00 = IL64(0), .d_00 = (Array_Obj_0_dis5o5k5u1){
            .bk_0 = IL64(1), .tape_0 = X60Qtmp_134}}
        ;
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1619 = (*X60Qlhs_132);
          {
            if  (destX60Qh_1619) {
              NB8 X60QxX60Qh_1620 = arcDec_0_sysvq0asl((&(*destX60Qh_1619).r_00));
              if  (X60QxX60Qh_1620) {
                {
                  Array_Obj_0_dis5o5k5u1 destX60Qh_1622 = (*destX60Qh_1619).d_00;
                  {
                    switch (destX60Qh_1622.bk_0){
                      case IL64(0):
                      {
                        {
                          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_1624 = destX60Qh_1622.cpu_0;
                          {
                            if  (destX60Qh_1624) {
                              NB8 X60QxX60Qh_1625 = arcDec_0_sysvq0asl((&(*destX60Qh_1624).r_00));
                              if  (X60QxX60Qh_1625) {
                                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_1624).d_00));
                                deallocFixed_0_sysvq0asl(destX60Qh_1624);}
                              ;}
                            ;
                            returnLabelX60Qh_1626: ;}}}
                      break;
                      case IL64(1):
                      {
                        eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_1622.tape_0);}
                      break;
                      case IL64(2):
                      {
                        eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(destX60Qh_1622.tally_0);}
                      break;}
                    returnLabelX60Qh_1623: ;}}
                deallocFixed_0_sysvq0asl(destX60Qh_1619);}
              ;}
            ;
            returnLabelX60Qh_1621: ;}}
        (*X60Qlhs_132) = X60Qtmp_133;
        {
          {
            eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(made_31.fld_1);
            returnLabelX60Qh_1628: ;}}}}
    break;
    case IL64(2):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 made_32;
        {
          TallyArray_0_talxns6pf1 aX60Qh_1629 = (*a_138).d_00.tally_0;
          {
            {
              {
                eQwasmovedQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1((&(*(&made_32)).fld_1));
                returnLabelX60Qh_1638: ;}}
            made_32.fld_0 = IL64(0);
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 X60QcanRaiseX60Qh_1632 = diagonal_0_talxns6pf1(aX60Qh_1629, offset_1);
            if  (X60QcanRaiseX60Qh_1632.fld_0) {
              made_32.fld_0 = X60QcanRaiseX60Qh_1632.fld_0;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_1633 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              {
                {
                  eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(X60QcanRaiseX60Qh_1632.fld_1);
                  returnLabelX60Qh_1640: ;}}
              exc_0_sysvq0asl = X60QexitExcX60Qh_1633;
              goto returnLabelX60Qh_1636;}
            ;
            TallyArray_0_talxns6pf1* X60QlhsX60Qh_1634 = (&made_32.fld_1);
            eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1((*X60QlhsX60Qh_1634));
            (*X60QlhsX60Qh_1634) = X60QcanRaiseX60Qh_1632.fld_1;
            eQwasmovedQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1((&X60QcanRaiseX60Qh_1632.fld_1));
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_1635 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(X60QcanRaiseX60Qh_1632.fld_1);
                returnLabelX60Qh_1642: ;}}
            exc_0_sysvq0asl = X60QexitExcX60Qh_1635;
            returnLabelX60Qh_1636: ;}}
        if  (made_32.fld_0) {
          result_62.fld_0 = made_32.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_99 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(made_32.fld_1);
              returnLabelX60Qh_1644: ;}}
          exc_0_sysvq0asl = X60QexitExc_99;
          return result_62;}
        ;
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_135 = (&result_62.fld_1);
        TallyArray_0_talxns6pf1 X60Qtmp_137 = made_32.fld_1;
        eQwasmovedQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1((&made_32.fld_1));
        void* X60Qxc_53 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm));
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_136 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*)X60Qxc_53);
        if  (X60Qtmp_136 == NIM_NIL) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_100 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(made_32.fld_1);
              returnLabelX60Qh_1646: ;}}
          exc_0_sysvq0asl = X60QexitExc_100;
          return (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
            .fld_0 = IL64(8), .fld_1 = result_62.fld_1}
          ;}
        ;
        (*X60Qtmp_136) = (X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
          .r_00 = IL64(0), .d_00 = (Array_Obj_0_dis5o5k5u1){
            .bk_0 = IL64(2), .tally_0 = X60Qtmp_137}}
        ;
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1647 = (*X60Qlhs_135);
          {
            if  (destX60Qh_1647) {
              NB8 X60QxX60Qh_1648 = arcDec_0_sysvq0asl((&(*destX60Qh_1647).r_00));
              if  (X60QxX60Qh_1648) {
                {
                  Array_Obj_0_dis5o5k5u1 destX60Qh_1650 = (*destX60Qh_1647).d_00;
                  {
                    switch (destX60Qh_1650.bk_0){
                      case IL64(0):
                      {
                        {
                          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_1652 = destX60Qh_1650.cpu_0;
                          {
                            if  (destX60Qh_1652) {
                              NB8 X60QxX60Qh_1653 = arcDec_0_sysvq0asl((&(*destX60Qh_1652).r_00));
                              if  (X60QxX60Qh_1653) {
                                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_1652).d_00));
                                deallocFixed_0_sysvq0asl(destX60Qh_1652);}
                              ;}
                            ;
                            returnLabelX60Qh_1654: ;}}}
                      break;
                      case IL64(1):
                      {
                        eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_1650.tape_0);}
                      break;
                      case IL64(2):
                      {
                        eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(destX60Qh_1650.tally_0);}
                      break;}
                    returnLabelX60Qh_1651: ;}}
                deallocFixed_0_sysvq0asl(destX60Qh_1647);}
              ;}
            ;
            returnLabelX60Qh_1649: ;}}
        (*X60Qlhs_135) = X60Qtmp_136;
        {
          {
            eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(made_32.fld_1);
            returnLabelX60Qh_1656: ;}}}}
    break;}
  return result_62;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm reduceAt_0_dis5o5k5u1(ReduceOp_0_opsouyxpu op_14, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_142, seq_0_Iotb7mc_alg6wab0a axes_11, NB8 keepdims_1){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_63;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1659 = (&(*(&result_63)).fld_1);
        {
          (*destX60Qh_1659) = NIM_NIL;
          returnLabelX60Qh_1660: ;}}
      returnLabelX60Qh_1658: ;}}
  result_63.fld_0 = IL64(0);
  switch ((*a_142).d_00.bk_0){
    case IL64(0):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 made_33;
        {
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* aX60Qh_1662 = (*a_142).d_00.cpu_0;
          {
            {
              {
                {
                  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_1673 = (&(*(&made_33)).fld_1);
                  {
                    (*destX60Qh_1673) = NIM_NIL;
                    returnLabelX60Qh_1674: ;}}
                returnLabelX60Qh_1672: ;}}
            made_33.fld_0 = IL64(0);
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 X60QcanRaiseX60Qh_1666 = reduce_0_cpuy20tdr1(op_14, aX60Qh_1662, axes_11, keepdims_1);
            if  (X60QcanRaiseX60Qh_1666.fld_0) {
              made_33.fld_0 = X60QcanRaiseX60Qh_1666.fld_0;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_1667 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              {
                {
                  {
                    X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_1677 = X60QcanRaiseX60Qh_1666.fld_1;
                    {
                      if  (destX60Qh_1677) {
                        NB8 X60QxX60Qh_1678 = arcDec_0_sysvq0asl((&(*destX60Qh_1677).r_00));
                        if  (X60QxX60Qh_1678) {
                          eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_1677).d_00));
                          deallocFixed_0_sysvq0asl(destX60Qh_1677);}
                        ;}
                      ;
                      returnLabelX60Qh_1679: ;}}
                  returnLabelX60Qh_1676: ;}}
              exc_0_sysvq0asl = X60QexitExcX60Qh_1667;
              goto returnLabelX60Qh_1670;}
            ;
            X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60QlhsX60Qh_1668 = (&made_33.fld_1);
            {
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_1680 = (*X60QlhsX60Qh_1668);
              {
                if  (destX60Qh_1680) {
                  NB8 X60QxX60Qh_1681 = arcDec_0_sysvq0asl((&(*destX60Qh_1680).r_00));
                  if  (X60QxX60Qh_1681) {
                    eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_1680).d_00));
                    deallocFixed_0_sysvq0asl(destX60Qh_1680);}
                  ;}
                ;
                returnLabelX60Qh_1682: ;}}
            (*X60QlhsX60Qh_1668) = X60QcanRaiseX60Qh_1666.fld_1;
            {
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_1683 = (&X60QcanRaiseX60Qh_1666.fld_1);
              {
                (*destX60Qh_1683) = NIM_NIL;
                returnLabelX60Qh_1684: ;}}
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_1669 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                {
                  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_1687 = X60QcanRaiseX60Qh_1666.fld_1;
                  {
                    if  (destX60Qh_1687) {
                      NB8 X60QxX60Qh_1688 = arcDec_0_sysvq0asl((&(*destX60Qh_1687).r_00));
                      if  (X60QxX60Qh_1688) {
                        eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_1687).d_00));
                        deallocFixed_0_sysvq0asl(destX60Qh_1687);}
                      ;}
                    ;
                    returnLabelX60Qh_1689: ;}}
                returnLabelX60Qh_1686: ;}}
            exc_0_sysvq0asl = X60QexitExcX60Qh_1669;
            returnLabelX60Qh_1670: ;}}
        if  (made_33.fld_0) {
          result_63.fld_0 = made_33.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_101 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              {
                X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_1692 = made_33.fld_1;
                {
                  if  (destX60Qh_1692) {
                    NB8 X60QxX60Qh_1693 = arcDec_0_sysvq0asl((&(*destX60Qh_1692).r_00));
                    if  (X60QxX60Qh_1693) {
                      eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_1692).d_00));
                      deallocFixed_0_sysvq0asl(destX60Qh_1692);}
                    ;}
                  ;
                  returnLabelX60Qh_1694: ;}}
              returnLabelX60Qh_1691: ;}}
          exc_0_sysvq0asl = X60QexitExc_101;
          return result_63;}
        ;
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_138 = (&result_63.fld_1);
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60Qtmp_140 = made_33.fld_1;
        {
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_1695 = (&made_33.fld_1);
          {
            (*destX60Qh_1695) = NIM_NIL;
            returnLabelX60Qh_1696: ;}}
        void* X60Qxc_54 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm));
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_139 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*)X60Qxc_54);
        if  (X60Qtmp_139 == NIM_NIL) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_102 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              {
                X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_1699 = made_33.fld_1;
                {
                  if  (destX60Qh_1699) {
                    NB8 X60QxX60Qh_1700 = arcDec_0_sysvq0asl((&(*destX60Qh_1699).r_00));
                    if  (X60QxX60Qh_1700) {
                      eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_1699).d_00));
                      deallocFixed_0_sysvq0asl(destX60Qh_1699);}
                    ;}
                  ;
                  returnLabelX60Qh_1701: ;}}
              returnLabelX60Qh_1698: ;}}
          exc_0_sysvq0asl = X60QexitExc_102;
          return (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
            .fld_0 = IL64(8), .fld_1 = result_63.fld_1}
          ;}
        ;
        (*X60Qtmp_139) = (X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
          .r_00 = IL64(0), .d_00 = (Array_Obj_0_dis5o5k5u1){
            .bk_0 = IL64(0), .cpu_0 = X60Qtmp_140}}
        ;
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1702 = (*X60Qlhs_138);
          {
            if  (destX60Qh_1702) {
              NB8 X60QxX60Qh_1703 = arcDec_0_sysvq0asl((&(*destX60Qh_1702).r_00));
              if  (X60QxX60Qh_1703) {
                {
                  Array_Obj_0_dis5o5k5u1 destX60Qh_1705 = (*destX60Qh_1702).d_00;
                  {
                    switch (destX60Qh_1705.bk_0){
                      case IL64(0):
                      {
                        {
                          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_1707 = destX60Qh_1705.cpu_0;
                          {
                            if  (destX60Qh_1707) {
                              NB8 X60QxX60Qh_1708 = arcDec_0_sysvq0asl((&(*destX60Qh_1707).r_00));
                              if  (X60QxX60Qh_1708) {
                                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_1707).d_00));
                                deallocFixed_0_sysvq0asl(destX60Qh_1707);}
                              ;}
                            ;
                            returnLabelX60Qh_1709: ;}}}
                      break;
                      case IL64(1):
                      {
                        eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_1705.tape_0);}
                      break;
                      case IL64(2):
                      {
                        eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(destX60Qh_1705.tally_0);}
                      break;}
                    returnLabelX60Qh_1706: ;}}
                deallocFixed_0_sysvq0asl(destX60Qh_1702);}
              ;}
            ;
            returnLabelX60Qh_1704: ;}}
        (*X60Qlhs_138) = X60Qtmp_139;
        {
          {
            {
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_1712 = made_33.fld_1;
              {
                if  (destX60Qh_1712) {
                  NB8 X60QxX60Qh_1713 = arcDec_0_sysvq0asl((&(*destX60Qh_1712).r_00));
                  if  (X60QxX60Qh_1713) {
                    eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_1712).d_00));
                    deallocFixed_0_sysvq0asl(destX60Qh_1712);}
                  ;}
                ;
                returnLabelX60Qh_1714: ;}}
            returnLabelX60Qh_1711: ;}}}}
    break;
    case IL64(1):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 made_34;
        {
          TapeArray_0_tap0nnptj1 aX60Qh_1716 = (*a_142).d_00.tape_0;
          {
            {
              {
                eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&(*(&made_34)).fld_1));
                returnLabelX60Qh_1726: ;}}
            made_34.fld_0 = IL64(0);
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 X60QcanRaiseX60Qh_1720 = reduce_0_tap0nnptj1(op_14, aX60Qh_1716, axes_11, keepdims_1);
            if  (X60QcanRaiseX60Qh_1720.fld_0) {
              made_34.fld_0 = X60QcanRaiseX60Qh_1720.fld_0;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_1721 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              {
                {
                  eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60QcanRaiseX60Qh_1720.fld_1);
                  returnLabelX60Qh_1728: ;}}
              exc_0_sysvq0asl = X60QexitExcX60Qh_1721;
              goto returnLabelX60Qh_1724;}
            ;
            TapeArray_0_tap0nnptj1* X60QlhsX60Qh_1722 = (&made_34.fld_1);
            eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((*X60QlhsX60Qh_1722));
            (*X60QlhsX60Qh_1722) = X60QcanRaiseX60Qh_1720.fld_1;
            eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&X60QcanRaiseX60Qh_1720.fld_1));
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_1723 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60QcanRaiseX60Qh_1720.fld_1);
                returnLabelX60Qh_1730: ;}}
            exc_0_sysvq0asl = X60QexitExcX60Qh_1723;
            returnLabelX60Qh_1724: ;}}
        if  (made_34.fld_0) {
          result_63.fld_0 = made_34.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_103 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(made_34.fld_1);
              returnLabelX60Qh_1732: ;}}
          exc_0_sysvq0asl = X60QexitExc_103;
          return result_63;}
        ;
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_141 = (&result_63.fld_1);
        TapeArray_0_tap0nnptj1 X60Qtmp_143 = made_34.fld_1;
        eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&made_34.fld_1));
        void* X60Qxc_55 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm));
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_142 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*)X60Qxc_55);
        if  (X60Qtmp_142 == NIM_NIL) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_104 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(made_34.fld_1);
              returnLabelX60Qh_1734: ;}}
          exc_0_sysvq0asl = X60QexitExc_104;
          return (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
            .fld_0 = IL64(8), .fld_1 = result_63.fld_1}
          ;}
        ;
        (*X60Qtmp_142) = (X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
          .r_00 = IL64(0), .d_00 = (Array_Obj_0_dis5o5k5u1){
            .bk_0 = IL64(1), .tape_0 = X60Qtmp_143}}
        ;
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1735 = (*X60Qlhs_141);
          {
            if  (destX60Qh_1735) {
              NB8 X60QxX60Qh_1736 = arcDec_0_sysvq0asl((&(*destX60Qh_1735).r_00));
              if  (X60QxX60Qh_1736) {
                {
                  Array_Obj_0_dis5o5k5u1 destX60Qh_1738 = (*destX60Qh_1735).d_00;
                  {
                    switch (destX60Qh_1738.bk_0){
                      case IL64(0):
                      {
                        {
                          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_1740 = destX60Qh_1738.cpu_0;
                          {
                            if  (destX60Qh_1740) {
                              NB8 X60QxX60Qh_1741 = arcDec_0_sysvq0asl((&(*destX60Qh_1740).r_00));
                              if  (X60QxX60Qh_1741) {
                                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_1740).d_00));
                                deallocFixed_0_sysvq0asl(destX60Qh_1740);}
                              ;}
                            ;
                            returnLabelX60Qh_1742: ;}}}
                      break;
                      case IL64(1):
                      {
                        eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_1738.tape_0);}
                      break;
                      case IL64(2):
                      {
                        eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(destX60Qh_1738.tally_0);}
                      break;}
                    returnLabelX60Qh_1739: ;}}
                deallocFixed_0_sysvq0asl(destX60Qh_1735);}
              ;}
            ;
            returnLabelX60Qh_1737: ;}}
        (*X60Qlhs_141) = X60Qtmp_142;
        {
          {
            eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(made_34.fld_1);
            returnLabelX60Qh_1744: ;}}}}
    break;
    case IL64(2):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 made_35;
        {
          TallyArray_0_talxns6pf1 aX60Qh_1746 = (*a_142).d_00.tally_0;
          {
            {
              {
                eQwasmovedQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1((&(*(&made_35)).fld_1));
                returnLabelX60Qh_1756: ;}}
            made_35.fld_0 = IL64(0);
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 X60QcanRaiseX60Qh_1750 = reduce_0_talxns6pf1(op_14, aX60Qh_1746, axes_11, keepdims_1);
            if  (X60QcanRaiseX60Qh_1750.fld_0) {
              made_35.fld_0 = X60QcanRaiseX60Qh_1750.fld_0;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_1751 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              {
                {
                  eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(X60QcanRaiseX60Qh_1750.fld_1);
                  returnLabelX60Qh_1758: ;}}
              exc_0_sysvq0asl = X60QexitExcX60Qh_1751;
              goto returnLabelX60Qh_1754;}
            ;
            TallyArray_0_talxns6pf1* X60QlhsX60Qh_1752 = (&made_35.fld_1);
            eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1((*X60QlhsX60Qh_1752));
            (*X60QlhsX60Qh_1752) = X60QcanRaiseX60Qh_1750.fld_1;
            eQwasmovedQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1((&X60QcanRaiseX60Qh_1750.fld_1));
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_1753 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(X60QcanRaiseX60Qh_1750.fld_1);
                returnLabelX60Qh_1760: ;}}
            exc_0_sysvq0asl = X60QexitExcX60Qh_1753;
            returnLabelX60Qh_1754: ;}}
        if  (made_35.fld_0) {
          result_63.fld_0 = made_35.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_105 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(made_35.fld_1);
              returnLabelX60Qh_1762: ;}}
          exc_0_sysvq0asl = X60QexitExc_105;
          return result_63;}
        ;
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_144 = (&result_63.fld_1);
        TallyArray_0_talxns6pf1 X60Qtmp_146 = made_35.fld_1;
        eQwasmovedQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1((&made_35.fld_1));
        void* X60Qxc_56 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm));
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_145 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*)X60Qxc_56);
        if  (X60Qtmp_145 == NIM_NIL) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_106 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(made_35.fld_1);
              returnLabelX60Qh_1764: ;}}
          exc_0_sysvq0asl = X60QexitExc_106;
          return (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
            .fld_0 = IL64(8), .fld_1 = result_63.fld_1}
          ;}
        ;
        (*X60Qtmp_145) = (X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
          .r_00 = IL64(0), .d_00 = (Array_Obj_0_dis5o5k5u1){
            .bk_0 = IL64(2), .tally_0 = X60Qtmp_146}}
        ;
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1765 = (*X60Qlhs_144);
          {
            if  (destX60Qh_1765) {
              NB8 X60QxX60Qh_1766 = arcDec_0_sysvq0asl((&(*destX60Qh_1765).r_00));
              if  (X60QxX60Qh_1766) {
                {
                  Array_Obj_0_dis5o5k5u1 destX60Qh_1768 = (*destX60Qh_1765).d_00;
                  {
                    switch (destX60Qh_1768.bk_0){
                      case IL64(0):
                      {
                        {
                          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_1770 = destX60Qh_1768.cpu_0;
                          {
                            if  (destX60Qh_1770) {
                              NB8 X60QxX60Qh_1771 = arcDec_0_sysvq0asl((&(*destX60Qh_1770).r_00));
                              if  (X60QxX60Qh_1771) {
                                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_1770).d_00));
                                deallocFixed_0_sysvq0asl(destX60Qh_1770);}
                              ;}
                            ;
                            returnLabelX60Qh_1772: ;}}}
                      break;
                      case IL64(1):
                      {
                        eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_1768.tape_0);}
                      break;
                      case IL64(2):
                      {
                        eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(destX60Qh_1768.tally_0);}
                      break;}
                    returnLabelX60Qh_1769: ;}}
                deallocFixed_0_sysvq0asl(destX60Qh_1765);}
              ;}
            ;
            returnLabelX60Qh_1767: ;}}
        (*X60Qlhs_144) = X60Qtmp_145;
        {
          {
            eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(made_35.fld_1);
            returnLabelX60Qh_1774: ;}}}}
    break;}
  return result_63;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm scanAt_0_dis5o5k5u1(ReduceOp_0_opsouyxpu op_18, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_146, NI64 axis_19){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_64;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1777 = (&(*(&result_64)).fld_1);
        {
          (*destX60Qh_1777) = NIM_NIL;
          returnLabelX60Qh_1778: ;}}
      returnLabelX60Qh_1776: ;}}
  result_64.fld_0 = IL64(0);
  switch ((*a_146).d_00.bk_0){
    case IL64(0):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 made_36;
        {
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* aX60Qh_1780 = (*a_146).d_00.cpu_0;
          {
            {
              {
                {
                  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_1790 = (&(*(&made_36)).fld_1);
                  {
                    (*destX60Qh_1790) = NIM_NIL;
                    returnLabelX60Qh_1791: ;}}
                returnLabelX60Qh_1789: ;}}
            made_36.fld_0 = IL64(0);
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 X60QcanRaiseX60Qh_1783 = scan_0_cpuy20tdr1(op_18, aX60Qh_1780, axis_19);
            if  (X60QcanRaiseX60Qh_1783.fld_0) {
              made_36.fld_0 = X60QcanRaiseX60Qh_1783.fld_0;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_1784 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              {
                {
                  {
                    X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_1794 = X60QcanRaiseX60Qh_1783.fld_1;
                    {
                      if  (destX60Qh_1794) {
                        NB8 X60QxX60Qh_1795 = arcDec_0_sysvq0asl((&(*destX60Qh_1794).r_00));
                        if  (X60QxX60Qh_1795) {
                          eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_1794).d_00));
                          deallocFixed_0_sysvq0asl(destX60Qh_1794);}
                        ;}
                      ;
                      returnLabelX60Qh_1796: ;}}
                  returnLabelX60Qh_1793: ;}}
              exc_0_sysvq0asl = X60QexitExcX60Qh_1784;
              goto returnLabelX60Qh_1787;}
            ;
            X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60QlhsX60Qh_1785 = (&made_36.fld_1);
            {
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_1797 = (*X60QlhsX60Qh_1785);
              {
                if  (destX60Qh_1797) {
                  NB8 X60QxX60Qh_1798 = arcDec_0_sysvq0asl((&(*destX60Qh_1797).r_00));
                  if  (X60QxX60Qh_1798) {
                    eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_1797).d_00));
                    deallocFixed_0_sysvq0asl(destX60Qh_1797);}
                  ;}
                ;
                returnLabelX60Qh_1799: ;}}
            (*X60QlhsX60Qh_1785) = X60QcanRaiseX60Qh_1783.fld_1;
            {
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_1800 = (&X60QcanRaiseX60Qh_1783.fld_1);
              {
                (*destX60Qh_1800) = NIM_NIL;
                returnLabelX60Qh_1801: ;}}
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_1786 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                {
                  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_1804 = X60QcanRaiseX60Qh_1783.fld_1;
                  {
                    if  (destX60Qh_1804) {
                      NB8 X60QxX60Qh_1805 = arcDec_0_sysvq0asl((&(*destX60Qh_1804).r_00));
                      if  (X60QxX60Qh_1805) {
                        eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_1804).d_00));
                        deallocFixed_0_sysvq0asl(destX60Qh_1804);}
                      ;}
                    ;
                    returnLabelX60Qh_1806: ;}}
                returnLabelX60Qh_1803: ;}}
            exc_0_sysvq0asl = X60QexitExcX60Qh_1786;
            returnLabelX60Qh_1787: ;}}
        if  (made_36.fld_0) {
          result_64.fld_0 = made_36.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_107 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              {
                X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_1809 = made_36.fld_1;
                {
                  if  (destX60Qh_1809) {
                    NB8 X60QxX60Qh_1810 = arcDec_0_sysvq0asl((&(*destX60Qh_1809).r_00));
                    if  (X60QxX60Qh_1810) {
                      eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_1809).d_00));
                      deallocFixed_0_sysvq0asl(destX60Qh_1809);}
                    ;}
                  ;
                  returnLabelX60Qh_1811: ;}}
              returnLabelX60Qh_1808: ;}}
          exc_0_sysvq0asl = X60QexitExc_107;
          return result_64;}
        ;
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_147 = (&result_64.fld_1);
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60Qtmp_149 = made_36.fld_1;
        {
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_1812 = (&made_36.fld_1);
          {
            (*destX60Qh_1812) = NIM_NIL;
            returnLabelX60Qh_1813: ;}}
        void* X60Qxc_57 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm));
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_148 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*)X60Qxc_57);
        if  (X60Qtmp_148 == NIM_NIL) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_108 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              {
                X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_1816 = made_36.fld_1;
                {
                  if  (destX60Qh_1816) {
                    NB8 X60QxX60Qh_1817 = arcDec_0_sysvq0asl((&(*destX60Qh_1816).r_00));
                    if  (X60QxX60Qh_1817) {
                      eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_1816).d_00));
                      deallocFixed_0_sysvq0asl(destX60Qh_1816);}
                    ;}
                  ;
                  returnLabelX60Qh_1818: ;}}
              returnLabelX60Qh_1815: ;}}
          exc_0_sysvq0asl = X60QexitExc_108;
          return (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
            .fld_0 = IL64(8), .fld_1 = result_64.fld_1}
          ;}
        ;
        (*X60Qtmp_148) = (X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
          .r_00 = IL64(0), .d_00 = (Array_Obj_0_dis5o5k5u1){
            .bk_0 = IL64(0), .cpu_0 = X60Qtmp_149}}
        ;
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1819 = (*X60Qlhs_147);
          {
            if  (destX60Qh_1819) {
              NB8 X60QxX60Qh_1820 = arcDec_0_sysvq0asl((&(*destX60Qh_1819).r_00));
              if  (X60QxX60Qh_1820) {
                {
                  Array_Obj_0_dis5o5k5u1 destX60Qh_1822 = (*destX60Qh_1819).d_00;
                  {
                    switch (destX60Qh_1822.bk_0){
                      case IL64(0):
                      {
                        {
                          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_1824 = destX60Qh_1822.cpu_0;
                          {
                            if  (destX60Qh_1824) {
                              NB8 X60QxX60Qh_1825 = arcDec_0_sysvq0asl((&(*destX60Qh_1824).r_00));
                              if  (X60QxX60Qh_1825) {
                                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_1824).d_00));
                                deallocFixed_0_sysvq0asl(destX60Qh_1824);}
                              ;}
                            ;
                            returnLabelX60Qh_1826: ;}}}
                      break;
                      case IL64(1):
                      {
                        eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_1822.tape_0);}
                      break;
                      case IL64(2):
                      {
                        eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(destX60Qh_1822.tally_0);}
                      break;}
                    returnLabelX60Qh_1823: ;}}
                deallocFixed_0_sysvq0asl(destX60Qh_1819);}
              ;}
            ;
            returnLabelX60Qh_1821: ;}}
        (*X60Qlhs_147) = X60Qtmp_148;
        {
          {
            {
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_1829 = made_36.fld_1;
              {
                if  (destX60Qh_1829) {
                  NB8 X60QxX60Qh_1830 = arcDec_0_sysvq0asl((&(*destX60Qh_1829).r_00));
                  if  (X60QxX60Qh_1830) {
                    eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_1829).d_00));
                    deallocFixed_0_sysvq0asl(destX60Qh_1829);}
                  ;}
                ;
                returnLabelX60Qh_1831: ;}}
            returnLabelX60Qh_1828: ;}}}}
    break;
    case IL64(1):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 made_37;
        {
          TapeArray_0_tap0nnptj1 aX60Qh_1833 = (*a_146).d_00.tape_0;
          {
            {
              {
                eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&(*(&made_37)).fld_1));
                returnLabelX60Qh_1842: ;}}
            made_37.fld_0 = IL64(0);
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 X60QcanRaiseX60Qh_1836 = scan_0_tap0nnptj1(op_18, aX60Qh_1833, axis_19);
            if  (X60QcanRaiseX60Qh_1836.fld_0) {
              made_37.fld_0 = X60QcanRaiseX60Qh_1836.fld_0;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_1837 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              {
                {
                  eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60QcanRaiseX60Qh_1836.fld_1);
                  returnLabelX60Qh_1844: ;}}
              exc_0_sysvq0asl = X60QexitExcX60Qh_1837;
              goto returnLabelX60Qh_1840;}
            ;
            TapeArray_0_tap0nnptj1* X60QlhsX60Qh_1838 = (&made_37.fld_1);
            eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((*X60QlhsX60Qh_1838));
            (*X60QlhsX60Qh_1838) = X60QcanRaiseX60Qh_1836.fld_1;
            eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&X60QcanRaiseX60Qh_1836.fld_1));
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_1839 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60QcanRaiseX60Qh_1836.fld_1);
                returnLabelX60Qh_1846: ;}}
            exc_0_sysvq0asl = X60QexitExcX60Qh_1839;
            returnLabelX60Qh_1840: ;}}
        if  (made_37.fld_0) {
          result_64.fld_0 = made_37.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_109 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(made_37.fld_1);
              returnLabelX60Qh_1848: ;}}
          exc_0_sysvq0asl = X60QexitExc_109;
          return result_64;}
        ;
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_150 = (&result_64.fld_1);
        TapeArray_0_tap0nnptj1 X60Qtmp_152 = made_37.fld_1;
        eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&made_37.fld_1));
        void* X60Qxc_58 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm));
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_151 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*)X60Qxc_58);
        if  (X60Qtmp_151 == NIM_NIL) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_110 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(made_37.fld_1);
              returnLabelX60Qh_1850: ;}}
          exc_0_sysvq0asl = X60QexitExc_110;
          return (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
            .fld_0 = IL64(8), .fld_1 = result_64.fld_1}
          ;}
        ;
        (*X60Qtmp_151) = (X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
          .r_00 = IL64(0), .d_00 = (Array_Obj_0_dis5o5k5u1){
            .bk_0 = IL64(1), .tape_0 = X60Qtmp_152}}
        ;
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1851 = (*X60Qlhs_150);
          {
            if  (destX60Qh_1851) {
              NB8 X60QxX60Qh_1852 = arcDec_0_sysvq0asl((&(*destX60Qh_1851).r_00));
              if  (X60QxX60Qh_1852) {
                {
                  Array_Obj_0_dis5o5k5u1 destX60Qh_1854 = (*destX60Qh_1851).d_00;
                  {
                    switch (destX60Qh_1854.bk_0){
                      case IL64(0):
                      {
                        {
                          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_1856 = destX60Qh_1854.cpu_0;
                          {
                            if  (destX60Qh_1856) {
                              NB8 X60QxX60Qh_1857 = arcDec_0_sysvq0asl((&(*destX60Qh_1856).r_00));
                              if  (X60QxX60Qh_1857) {
                                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_1856).d_00));
                                deallocFixed_0_sysvq0asl(destX60Qh_1856);}
                              ;}
                            ;
                            returnLabelX60Qh_1858: ;}}}
                      break;
                      case IL64(1):
                      {
                        eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_1854.tape_0);}
                      break;
                      case IL64(2):
                      {
                        eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(destX60Qh_1854.tally_0);}
                      break;}
                    returnLabelX60Qh_1855: ;}}
                deallocFixed_0_sysvq0asl(destX60Qh_1851);}
              ;}
            ;
            returnLabelX60Qh_1853: ;}}
        (*X60Qlhs_150) = X60Qtmp_151;
        {
          {
            eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(made_37.fld_1);
            returnLabelX60Qh_1860: ;}}}}
    break;
    case IL64(2):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 made_38;
        {
          TallyArray_0_talxns6pf1 aX60Qh_1862 = (*a_146).d_00.tally_0;
          {
            {
              {
                eQwasmovedQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1((&(*(&made_38)).fld_1));
                returnLabelX60Qh_1871: ;}}
            made_38.fld_0 = IL64(0);
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 X60QcanRaiseX60Qh_1865 = scan_0_talxns6pf1(op_18, aX60Qh_1862, axis_19);
            if  (X60QcanRaiseX60Qh_1865.fld_0) {
              made_38.fld_0 = X60QcanRaiseX60Qh_1865.fld_0;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_1866 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              {
                {
                  eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(X60QcanRaiseX60Qh_1865.fld_1);
                  returnLabelX60Qh_1873: ;}}
              exc_0_sysvq0asl = X60QexitExcX60Qh_1866;
              goto returnLabelX60Qh_1869;}
            ;
            TallyArray_0_talxns6pf1* X60QlhsX60Qh_1867 = (&made_38.fld_1);
            eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1((*X60QlhsX60Qh_1867));
            (*X60QlhsX60Qh_1867) = X60QcanRaiseX60Qh_1865.fld_1;
            eQwasmovedQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1((&X60QcanRaiseX60Qh_1865.fld_1));
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_1868 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(X60QcanRaiseX60Qh_1865.fld_1);
                returnLabelX60Qh_1875: ;}}
            exc_0_sysvq0asl = X60QexitExcX60Qh_1868;
            returnLabelX60Qh_1869: ;}}
        if  (made_38.fld_0) {
          result_64.fld_0 = made_38.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_111 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(made_38.fld_1);
              returnLabelX60Qh_1877: ;}}
          exc_0_sysvq0asl = X60QexitExc_111;
          return result_64;}
        ;
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_153 = (&result_64.fld_1);
        TallyArray_0_talxns6pf1 X60Qtmp_155 = made_38.fld_1;
        eQwasmovedQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1((&made_38.fld_1));
        void* X60Qxc_59 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm));
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_154 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*)X60Qxc_59);
        if  (X60Qtmp_154 == NIM_NIL) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_112 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(made_38.fld_1);
              returnLabelX60Qh_1879: ;}}
          exc_0_sysvq0asl = X60QexitExc_112;
          return (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
            .fld_0 = IL64(8), .fld_1 = result_64.fld_1}
          ;}
        ;
        (*X60Qtmp_154) = (X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
          .r_00 = IL64(0), .d_00 = (Array_Obj_0_dis5o5k5u1){
            .bk_0 = IL64(2), .tally_0 = X60Qtmp_155}}
        ;
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1880 = (*X60Qlhs_153);
          {
            if  (destX60Qh_1880) {
              NB8 X60QxX60Qh_1881 = arcDec_0_sysvq0asl((&(*destX60Qh_1880).r_00));
              if  (X60QxX60Qh_1881) {
                {
                  Array_Obj_0_dis5o5k5u1 destX60Qh_1883 = (*destX60Qh_1880).d_00;
                  {
                    switch (destX60Qh_1883.bk_0){
                      case IL64(0):
                      {
                        {
                          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_1885 = destX60Qh_1883.cpu_0;
                          {
                            if  (destX60Qh_1885) {
                              NB8 X60QxX60Qh_1886 = arcDec_0_sysvq0asl((&(*destX60Qh_1885).r_00));
                              if  (X60QxX60Qh_1886) {
                                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_1885).d_00));
                                deallocFixed_0_sysvq0asl(destX60Qh_1885);}
                              ;}
                            ;
                            returnLabelX60Qh_1887: ;}}}
                      break;
                      case IL64(1):
                      {
                        eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_1883.tape_0);}
                      break;
                      case IL64(2):
                      {
                        eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(destX60Qh_1883.tally_0);}
                      break;}
                    returnLabelX60Qh_1884: ;}}
                deallocFixed_0_sysvq0asl(destX60Qh_1880);}
              ;}
            ;
            returnLabelX60Qh_1882: ;}}
        (*X60Qlhs_153) = X60Qtmp_154;
        {
          {
            eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(made_38.fld_1);
            returnLabelX60Qh_1889: ;}}}}
    break;}
  return result_64;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm joinAt_0_dis5o5k5u1(openArray_0_Ilo3aqy1_ans73xenm parts_0, NI64 axis_23){
  NB8 LENGC_OVF_ = NIM_FALSE;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_65;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1892 = (&(*(&result_65)).fld_1);
        {
          (*destX60Qh_1892) = NIM_NIL;
          returnLabelX60Qh_1893: ;}}
      returnLabelX60Qh_1891: ;}}
  result_65.fld_0 = IL64(0);
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qx_19;
  {
    {
      if  ((!(IL64(0) <= IL64(0)))) {
        panic_0_sysvq0asl((string_0_sysvq0asl){
          .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I1217903439175288556_ans73xenm)}
        );}
      ;
      if  ((!(IL64(0) < parts_0.len_0))) {
        panic_0_sysvq0asl((string_0_sysvq0asl){
          .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I15481615969907068260_ans73xenm)}
        );}
      ;
      {
        {
          X60Qx_19 = (&parts_0.a_0[IL64(0)]);
          returnLabelX60Qh_1901: ;}}
      returnLabelX60Qh_1897: ;}}
  switch ((*(*X60Qx_19)).d_00.bk_0){
    case IL64(0):
    {
      {
        seq_0_Ivxj9fw_bufycwoyy1 own_3;
        {
          {
            own_3 = (seq_0_Ivxj9fw_bufycwoyy1){
              .len_0 = IL64(0), .data_0 = NIM_NIL}
            ;
            returnLabelX60Qh_1907: ;}}
        {
          NI64 X60Qii_0 = IL64(0);
          NI64 X60Qii_1;
          {
            {
              X60Qii_1 = parts_0.len_0;
              returnLabelX60Qh_1917: ;}}
          if  (X60Qii_0 < X60Qii_1) {
            while  (NIM_TRUE) {
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qii_2;
                {
                  {
                    X60Qii_2 = (&parts_0.a_0[X60Qii_0]);
                    returnLabelX60Qh_1921: ;}}
                {
                  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60Qxc_60;
                  {
                    X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* srcX60Qh_1922 = (*(*X60Qii_2)).d_00.cpu_0;
                    {
                      if  (srcX60Qh_1922) {
                        arcInc_0_sysvq0asl((&(*srcX60Qh_1922).r_00));}
                      ;
                      X60Qxc_60 = srcX60Qh_1922;
                      returnLabelX60Qh_1924: ;}}
                  {
                    {
                      NB8 fencedX60Qh_1927;
                      {
                        {
                          fencedX60Qh_1927 = NIM_FALSE;
                          returnLabelX60Qh_1936: ;}}
                      NI64 LX60Qh_1928 = (*(&own_3)).len_0;
                      {
                        NI64 X60QxX60Qh_1929;
                        {
                          seq_0_Ivxj9fw_bufycwoyy1 sX60Qh_1937 = (*(&own_3));
                          {
                            if  ((!(sX60Qh_1937.data_0 == NIM_NIL))) {
                              {
                                NI64 X60QxX60Qh_1940 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_1937.data_0)));
                                X60QxX60Qh_1929 = X60QxX60Qh_1940;}}
                            else {
                              {
                                X60QxX60Qh_1929 = IL64(0);}}
                            ;
                            returnLabelX60Qh_1941: ;}}
                        if  ((!(X60QxX60Qh_1929 < ((NI64)(((NI64)(LX60Qh_1928 * sizeof(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1*))) + sizeof(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1*)))))) {
                          goto X60QLX60Qh_1931;}
                        ;
                        {
                          NB8 X60QxX60Qh_1930;
                          {
                            {
                              NI64 X60QxX60Qh_1945;
                              {
                                seq_0_Ivxj9fw_bufycwoyy1 sX60Qh_1952 = (*(&own_3));
                                {
                                  if  ((!(sX60Qh_1952.data_0 == NIM_NIL))) {
                                    {
                                      NI64 X60QxX60Qh_1955 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_1952.data_0)));
                                      X60QxX60Qh_1945 = X60QxX60Qh_1955;}}
                                  else {
                                    {
                                      X60QxX60Qh_1945 = IL64(0);}}
                                  ;
                                  returnLabelX60Qh_1956: ;}}
                              NI64 oldCapX60Qh_1946 = ((NI64)_Qlengc_sdiv64(X60QxX60Qh_1945, sizeof(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1*)));
                              NI64 newCapX60Qh_1947 = recalcCap_0_sysvq0asl(oldCapX60Qh_1946, IL64(1));
                              NI64 memSizeX60Qh_1948;
                              {
                                {
                                  NI64 X60QconstRefTempX60Qh_1959;
                                  LENGC_OVF_ = __builtin_mul_overflow(newCapX60Qh_1947, sizeof(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1*), &X60QconstRefTempX60Qh_1959);
                                  memSizeX60Qh_1948 = X60QconstRefTempX60Qh_1959;
                                  if  (LENGC_OVF_) {
                                    goto XC2QXB4QctX60Qh_1961;}
                                  ;
                                  XC2QXB4QczX60Qh_1960: ;
                                  if  ((!(((NI64)IL64(4611686018427387903)) < newCapX60Qh_1947))) {
                                    goto XC2QXB4QceX60Qh_1962;}
                                  ;
                                  XC2QXB4QctX60Qh_1961: ;
                                  {
                                    memSizeX60Qh_1948 = ((NI64)IL64(9223372036854775807));}
                                  XC2QXB4QceX60Qh_1962: ;
                                  returnLabelX60Qh_1963: ;}}
                              void* X60QxX60Qh_1949 = realloc_1_sysvq0asl(((void*)((void*)(*(&own_3)).data_0)), memSizeX60Qh_1948);
                              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** pX60Qh_1950 = ((X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1**)X60QxX60Qh_1949);
                              if  (pX60Qh_1950 == NIM_NIL) {
                                oomHandler_0_sysvq0asl(memSizeX60Qh_1948);
                                X60QxX60Qh_1930 = NIM_FALSE;}
                              else {
                                (*(&own_3)).data_0 = pX60Qh_1950;
                                X60QxX60Qh_1930 = NIM_TRUE;}
                              ;
                              returnLabelX60Qh_1951: ;}}
                          if  (X60QxX60Qh_1930) {
                            goto X60QLX60Qh_1931;}
                          ;}
                        seqFenceExit_0_sysvq0asl(fencedX60Qh_1927);
                        {
                          {
                            if  (X60Qxc_60) {
                              NB8 X60QxX60Qh_1965 = arcDec_0_sysvq0asl((&(*X60Qxc_60).r_00));
                              if  (X60QxX60Qh_1965) {
                                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*X60Qxc_60).d_00));
                                deallocFixed_0_sysvq0asl(X60Qxc_60);}
                              ;}
                            ;
                            returnLabelX60Qh_1966: ;}}}
                      goto X60QLX60Qh_1933;
                      X60QLX60Qh_1931: ;
                      {
                        (*(&own_3)).data_0[LX60Qh_1928] = X60Qxc_60;
                        NI64* X60QdesugarX60Qh_1932 = (&(*(&own_3)).len_0);
                        (*X60QdesugarX60Qh_1932) = ((NI64)((*X60QdesugarX60Qh_1932) + IL64(1)));
                        seqFenceExit_0_sysvq0asl(fencedX60Qh_1927);}
                      X60QLX60Qh_1933: ;
                      returnLabelX60Qh_1934: ;}}}
                X60Qii_0 = ((NI64)(X60Qii_0 + IL64(1)));}
              {
                {
                  X60Qii_1 = parts_0.len_0;
                  returnLabelX60Qh_1969: ;}}
              if (!(X60Qii_0 < X60Qii_1)) break;}}
          ;
          X60Qii_3: ;}
        XC2QXB4Qlx_1: ;
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 made_39 = join_0_cpuy20tdr1(own_3, axis_23);
        if  (made_39.fld_0) {
          result_65.fld_0 = made_39.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_113 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              {
                X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_1972 = made_39.fld_1;
                {
                  if  (destX60Qh_1972) {
                    NB8 X60QxX60Qh_1973 = arcDec_0_sysvq0asl((&(*destX60Qh_1972).r_00));
                    if  (X60QxX60Qh_1973) {
                      eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_1972).d_00));
                      deallocFixed_0_sysvq0asl(destX60Qh_1972);}
                    ;}
                  ;
                  returnLabelX60Qh_1974: ;}}
              returnLabelX60Qh_1971: ;}}
          {
            {
              if  ((!(own_3.data_0 == NIM_NIL))) {
                {
                  NI64 iX60Qh_1976 = IL64(0);
                  if  (iX60Qh_1976 < own_3.len_0) {
                    while  (NIM_TRUE) {
                      {
                        {
                          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_1980 = own_3.data_0[iX60Qh_1976];
                          {
                            if  (destX60Qh_1980) {
                              NB8 X60QxX60Qh_1981 = arcDec_0_sysvq0asl((&(*destX60Qh_1980).r_00));
                              if  (X60QxX60Qh_1981) {
                                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_1980).d_00));
                                deallocFixed_0_sysvq0asl(destX60Qh_1980);}
                              ;}
                            ;
                            returnLabelX60Qh_1982: ;}}
                        iX60Qh_1976 = ((NI64)(iX60Qh_1976 + IL64(1)));}
                      if (!(iX60Qh_1976 < own_3.len_0)) break;}}
                  ;
                  XC2QXB4QlxX60Qh_1977: ;
                  NB8 fencedX60Qh_1978;
                  {
                    {
                      fencedX60Qh_1978 = NIM_FALSE;
                      returnLabelX60Qh_1984: ;}}
                  dealloc_1_sysvq0asl(((void*)((void*)own_3.data_0)));
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_1978);}}
              ;
              returnLabelX60Qh_1979: ;}}
          exc_0_sysvq0asl = X60QexitExc_113;
          return result_65;}
        ;
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_156 = (&result_65.fld_1);
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60Qtmp_158 = made_39.fld_1;
        {
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_1985 = (&made_39.fld_1);
          {
            (*destX60Qh_1985) = NIM_NIL;
            returnLabelX60Qh_1986: ;}}
        void* X60Qxc_61 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm));
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_157 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*)X60Qxc_61);
        if  (X60Qtmp_157 == NIM_NIL) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_114 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              {
                X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_1989 = made_39.fld_1;
                {
                  if  (destX60Qh_1989) {
                    NB8 X60QxX60Qh_1990 = arcDec_0_sysvq0asl((&(*destX60Qh_1989).r_00));
                    if  (X60QxX60Qh_1990) {
                      eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_1989).d_00));
                      deallocFixed_0_sysvq0asl(destX60Qh_1989);}
                    ;}
                  ;
                  returnLabelX60Qh_1991: ;}}
              returnLabelX60Qh_1988: ;}}
          eQdestroy_1_I14zl9l1_bufycwoyy1(own_3);
          exc_0_sysvq0asl = X60QexitExc_114;
          return (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
            .fld_0 = IL64(8), .fld_1 = result_65.fld_1}
          ;}
        ;
        (*X60Qtmp_157) = (X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
          .r_00 = IL64(0), .d_00 = (Array_Obj_0_dis5o5k5u1){
            .bk_0 = IL64(0), .cpu_0 = X60Qtmp_158}}
        ;
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*X60Qlhs_156));
        (*X60Qlhs_156) = X60Qtmp_157;
        {
          {
            eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_dis5o5k5u1(made_39.fld_1);
            returnLabelX60Qh_1993: ;}}
        eQdestroy_1_I14zl9l1_bufycwoyy1(own_3);}}
    break;
    case IL64(1):
    {
      {
        seq_0_Ic0k024_dis5o5k5u1 own_4 = newSeqUninit_0_Illrp9m1X60Qbody_0_dis5o5k5u1(IL64(0));
        {
          NI64 X60Qii_4 = IL64(0);
          NI64 X60Qii_5 = len_6_I9p49p5_ans73xenm(parts_0);
          if  (X60Qii_4 < X60Qii_5) {
            while  (NIM_TRUE) {
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qii_6 = getQ_11_IbvctcsX60Qbody_0_dis5o5k5u1(parts_0, X60Qii_4);
                {
                  TapeArray_0_tap0nnptj1 X60Qxc_62 = eQdupQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((*(*X60Qii_6)).d_00.tape_0);
                  add_0_Idytz9b1_dis5o5k5u1((&own_4), X60Qxc_62);}
                X60Qii_4 = ((NI64)(X60Qii_4 + IL64(1)));}
              X60Qii_5 = len_6_I9p49p5_ans73xenm(parts_0);
              if (!(X60Qii_4 < X60Qii_5)) break;}}
          ;
          X60Qii_7: ;}
        XC2QXB4Qlx_3: ;
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 made_40 = join_0_tap0nnptj1(own_4, axis_23);
        if  (made_40.fld_0) {
          result_65.fld_0 = made_40.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_115 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(made_40.fld_1);
              returnLabelX60Qh_1995: ;}}
          eQdestroy_1_I0b3ajt_dis5o5k5u1(own_4);
          exc_0_sysvq0asl = X60QexitExc_115;
          return result_65;}
        ;
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_159 = (&result_65.fld_1);
        TapeArray_0_tap0nnptj1 X60Qtmp_161 = made_40.fld_1;
        eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&made_40.fld_1));
        void* X60Qxc_63 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm));
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_160 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*)X60Qxc_63);
        if  (X60Qtmp_160 == NIM_NIL) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_116 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_0_dis5o5k5u1(made_40);
          eQdestroy_1_I0b3ajt_dis5o5k5u1(own_4);
          exc_0_sysvq0asl = X60QexitExc_116;
          return (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
            .fld_0 = IL64(8), .fld_1 = result_65.fld_1}
          ;}
        ;
        (*X60Qtmp_160) = (X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
          .r_00 = IL64(0), .d_00 = (Array_Obj_0_dis5o5k5u1){
            .bk_0 = IL64(1), .tape_0 = X60Qtmp_161}}
        ;
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*X60Qlhs_159));
        (*X60Qlhs_159) = X60Qtmp_160;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_0_dis5o5k5u1(made_40);
        eQdestroy_1_I0b3ajt_dis5o5k5u1(own_4);}}
    break;
    case IL64(2):
    {
      {
        seq_0_In3r4xp_dis5o5k5u1 own_5 = newSeqUninit_0_I8hgb291X60Qbody_0_dis5o5k5u1(IL64(0));
        {
          NI64 X60Qii_8 = IL64(0);
          NI64 X60Qii_9 = len_6_I9p49p5_ans73xenm(parts_0);
          if  (X60Qii_8 < X60Qii_9) {
            while  (NIM_TRUE) {
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qii_10 = getQ_11_IbvctcsX60Qbody_0_dis5o5k5u1(parts_0, X60Qii_8);
                {
                  TallyArray_0_talxns6pf1 X60Qxc_64 = eQdupQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1((*(*X60Qii_10)).d_00.tally_0);
                  add_0_I53umzr_dis5o5k5u1((&own_5), X60Qxc_64);}
                X60Qii_8 = ((NI64)(X60Qii_8 + IL64(1)));}
              X60Qii_9 = len_6_I9p49p5_ans73xenm(parts_0);
              if (!(X60Qii_8 < X60Qii_9)) break;}}
          ;
          X60Qii_11: ;}
        XC2QXB4Qlx_5: ;
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 made_41 = join_0_talxns6pf1(own_5, axis_23);
        if  (made_41.fld_0) {
          result_65.fld_0 = made_41.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_117 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_dis5o5k5u1(made_41);
          eQdestroy_1_Iwkysof1_dis5o5k5u1(own_5);
          exc_0_sysvq0asl = X60QexitExc_117;
          return result_65;}
        ;
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_162 = (&result_65.fld_1);
        TallyArray_0_talxns6pf1 X60Qtmp_164 = made_41.fld_1;
        eQwasmovedQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1((&made_41.fld_1));
        void* X60Qxc_65 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm));
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_163 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*)X60Qxc_65);
        if  (X60Qtmp_163 == NIM_NIL) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_118 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_dis5o5k5u1(made_41);
          eQdestroy_1_Iwkysof1_dis5o5k5u1(own_5);
          exc_0_sysvq0asl = X60QexitExc_118;
          return (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
            .fld_0 = IL64(8), .fld_1 = result_65.fld_1}
          ;}
        ;
        (*X60Qtmp_163) = (X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
          .r_00 = IL64(0), .d_00 = (Array_Obj_0_dis5o5k5u1){
            .bk_0 = IL64(2), .tally_0 = X60Qtmp_164}}
        ;
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*X60Qlhs_162));
        (*X60Qlhs_162) = X60Qtmp_163;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_dis5o5k5u1(made_41);
        eQdestroy_1_Iwkysof1_dis5o5k5u1(own_5);}}
    break;}
  return result_65;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm takeAt_0_dis5o5k5u1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_151, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* indices_1, NI64 axis_24){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_66;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1998 = (&(*(&result_66)).fld_1);
        {
          (*destX60Qh_1998) = NIM_NIL;
          returnLabelX60Qh_1999: ;}}
      returnLabelX60Qh_1997: ;}}
  result_66.fld_0 = IL64(0);
  switch ((*a_151).d_00.bk_0){
    case IL64(0):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 made_42;
        {
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* aX60Qh_2000 = (*a_151).d_00.cpu_0;
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* indicesX60Qh_2001 = (*indices_1).d_00.cpu_0;
          {
            {
              {
                {
                  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_2011 = (&(*(&made_42)).fld_1);
                  {
                    (*destX60Qh_2011) = NIM_NIL;
                    returnLabelX60Qh_2012: ;}}
                returnLabelX60Qh_2010: ;}}
            made_42.fld_0 = IL64(0);
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 X60QcanRaiseX60Qh_2004 = take_0_cpuy20tdr1(aX60Qh_2000, indicesX60Qh_2001, axis_24);
            if  (X60QcanRaiseX60Qh_2004.fld_0) {
              made_42.fld_0 = X60QcanRaiseX60Qh_2004.fld_0;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_2005 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              {
                {
                  {
                    X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_2015 = X60QcanRaiseX60Qh_2004.fld_1;
                    {
                      if  (destX60Qh_2015) {
                        NB8 X60QxX60Qh_2016 = arcDec_0_sysvq0asl((&(*destX60Qh_2015).r_00));
                        if  (X60QxX60Qh_2016) {
                          eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_2015).d_00));
                          deallocFixed_0_sysvq0asl(destX60Qh_2015);}
                        ;}
                      ;
                      returnLabelX60Qh_2017: ;}}
                  returnLabelX60Qh_2014: ;}}
              exc_0_sysvq0asl = X60QexitExcX60Qh_2005;
              goto returnLabelX60Qh_2008;}
            ;
            X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60QlhsX60Qh_2006 = (&made_42.fld_1);
            {
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_2018 = (*X60QlhsX60Qh_2006);
              {
                if  (destX60Qh_2018) {
                  NB8 X60QxX60Qh_2019 = arcDec_0_sysvq0asl((&(*destX60Qh_2018).r_00));
                  if  (X60QxX60Qh_2019) {
                    eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_2018).d_00));
                    deallocFixed_0_sysvq0asl(destX60Qh_2018);}
                  ;}
                ;
                returnLabelX60Qh_2020: ;}}
            (*X60QlhsX60Qh_2006) = X60QcanRaiseX60Qh_2004.fld_1;
            {
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_2021 = (&X60QcanRaiseX60Qh_2004.fld_1);
              {
                (*destX60Qh_2021) = NIM_NIL;
                returnLabelX60Qh_2022: ;}}
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_2007 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                {
                  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_2025 = X60QcanRaiseX60Qh_2004.fld_1;
                  {
                    if  (destX60Qh_2025) {
                      NB8 X60QxX60Qh_2026 = arcDec_0_sysvq0asl((&(*destX60Qh_2025).r_00));
                      if  (X60QxX60Qh_2026) {
                        eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_2025).d_00));
                        deallocFixed_0_sysvq0asl(destX60Qh_2025);}
                      ;}
                    ;
                    returnLabelX60Qh_2027: ;}}
                returnLabelX60Qh_2024: ;}}
            exc_0_sysvq0asl = X60QexitExcX60Qh_2007;
            returnLabelX60Qh_2008: ;}}
        if  (made_42.fld_0) {
          result_66.fld_0 = made_42.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_119 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              {
                X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_2030 = made_42.fld_1;
                {
                  if  (destX60Qh_2030) {
                    NB8 X60QxX60Qh_2031 = arcDec_0_sysvq0asl((&(*destX60Qh_2030).r_00));
                    if  (X60QxX60Qh_2031) {
                      eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_2030).d_00));
                      deallocFixed_0_sysvq0asl(destX60Qh_2030);}
                    ;}
                  ;
                  returnLabelX60Qh_2032: ;}}
              returnLabelX60Qh_2029: ;}}
          exc_0_sysvq0asl = X60QexitExc_119;
          return result_66;}
        ;
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_165 = (&result_66.fld_1);
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60Qtmp_167 = made_42.fld_1;
        {
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_2033 = (&made_42.fld_1);
          {
            (*destX60Qh_2033) = NIM_NIL;
            returnLabelX60Qh_2034: ;}}
        void* X60Qxc_66 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm));
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_166 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*)X60Qxc_66);
        if  (X60Qtmp_166 == NIM_NIL) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_120 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              {
                X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_2037 = made_42.fld_1;
                {
                  if  (destX60Qh_2037) {
                    NB8 X60QxX60Qh_2038 = arcDec_0_sysvq0asl((&(*destX60Qh_2037).r_00));
                    if  (X60QxX60Qh_2038) {
                      eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_2037).d_00));
                      deallocFixed_0_sysvq0asl(destX60Qh_2037);}
                    ;}
                  ;
                  returnLabelX60Qh_2039: ;}}
              returnLabelX60Qh_2036: ;}}
          exc_0_sysvq0asl = X60QexitExc_120;
          return (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
            .fld_0 = IL64(8), .fld_1 = result_66.fld_1}
          ;}
        ;
        (*X60Qtmp_166) = (X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
          .r_00 = IL64(0), .d_00 = (Array_Obj_0_dis5o5k5u1){
            .bk_0 = IL64(0), .cpu_0 = X60Qtmp_167}}
        ;
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2040 = (*X60Qlhs_165);
          {
            if  (destX60Qh_2040) {
              NB8 X60QxX60Qh_2041 = arcDec_0_sysvq0asl((&(*destX60Qh_2040).r_00));
              if  (X60QxX60Qh_2041) {
                {
                  Array_Obj_0_dis5o5k5u1 destX60Qh_2043 = (*destX60Qh_2040).d_00;
                  {
                    switch (destX60Qh_2043.bk_0){
                      case IL64(0):
                      {
                        {
                          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_2045 = destX60Qh_2043.cpu_0;
                          {
                            if  (destX60Qh_2045) {
                              NB8 X60QxX60Qh_2046 = arcDec_0_sysvq0asl((&(*destX60Qh_2045).r_00));
                              if  (X60QxX60Qh_2046) {
                                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_2045).d_00));
                                deallocFixed_0_sysvq0asl(destX60Qh_2045);}
                              ;}
                            ;
                            returnLabelX60Qh_2047: ;}}}
                      break;
                      case IL64(1):
                      {
                        eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_2043.tape_0);}
                      break;
                      case IL64(2):
                      {
                        eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(destX60Qh_2043.tally_0);}
                      break;}
                    returnLabelX60Qh_2044: ;}}
                deallocFixed_0_sysvq0asl(destX60Qh_2040);}
              ;}
            ;
            returnLabelX60Qh_2042: ;}}
        (*X60Qlhs_165) = X60Qtmp_166;
        {
          {
            {
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_2050 = made_42.fld_1;
              {
                if  (destX60Qh_2050) {
                  NB8 X60QxX60Qh_2051 = arcDec_0_sysvq0asl((&(*destX60Qh_2050).r_00));
                  if  (X60QxX60Qh_2051) {
                    eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_2050).d_00));
                    deallocFixed_0_sysvq0asl(destX60Qh_2050);}
                  ;}
                ;
                returnLabelX60Qh_2052: ;}}
            returnLabelX60Qh_2049: ;}}}}
    break;
    case IL64(1):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 made_43;
        {
          TapeArray_0_tap0nnptj1 aX60Qh_2053 = (*a_151).d_00.tape_0;
          TapeArray_0_tap0nnptj1 indicesX60Qh_2054 = (*indices_1).d_00.tape_0;
          {
            {
              {
                eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&(*(&made_43)).fld_1));
                returnLabelX60Qh_2063: ;}}
            made_43.fld_0 = IL64(0);
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 X60QcanRaiseX60Qh_2057 = take_0_tap0nnptj1(aX60Qh_2053, indicesX60Qh_2054, axis_24);
            if  (X60QcanRaiseX60Qh_2057.fld_0) {
              made_43.fld_0 = X60QcanRaiseX60Qh_2057.fld_0;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_2058 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              {
                {
                  eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60QcanRaiseX60Qh_2057.fld_1);
                  returnLabelX60Qh_2065: ;}}
              exc_0_sysvq0asl = X60QexitExcX60Qh_2058;
              goto returnLabelX60Qh_2061;}
            ;
            TapeArray_0_tap0nnptj1* X60QlhsX60Qh_2059 = (&made_43.fld_1);
            eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((*X60QlhsX60Qh_2059));
            (*X60QlhsX60Qh_2059) = X60QcanRaiseX60Qh_2057.fld_1;
            eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&X60QcanRaiseX60Qh_2057.fld_1));
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_2060 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60QcanRaiseX60Qh_2057.fld_1);
                returnLabelX60Qh_2067: ;}}
            exc_0_sysvq0asl = X60QexitExcX60Qh_2060;
            returnLabelX60Qh_2061: ;}}
        if  (made_43.fld_0) {
          result_66.fld_0 = made_43.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_121 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(made_43.fld_1);
              returnLabelX60Qh_2069: ;}}
          exc_0_sysvq0asl = X60QexitExc_121;
          return result_66;}
        ;
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_168 = (&result_66.fld_1);
        TapeArray_0_tap0nnptj1 X60Qtmp_170 = made_43.fld_1;
        eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&made_43.fld_1));
        void* X60Qxc_67 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm));
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_169 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*)X60Qxc_67);
        if  (X60Qtmp_169 == NIM_NIL) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_122 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(made_43.fld_1);
              returnLabelX60Qh_2071: ;}}
          exc_0_sysvq0asl = X60QexitExc_122;
          return (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
            .fld_0 = IL64(8), .fld_1 = result_66.fld_1}
          ;}
        ;
        (*X60Qtmp_169) = (X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
          .r_00 = IL64(0), .d_00 = (Array_Obj_0_dis5o5k5u1){
            .bk_0 = IL64(1), .tape_0 = X60Qtmp_170}}
        ;
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2072 = (*X60Qlhs_168);
          {
            if  (destX60Qh_2072) {
              NB8 X60QxX60Qh_2073 = arcDec_0_sysvq0asl((&(*destX60Qh_2072).r_00));
              if  (X60QxX60Qh_2073) {
                {
                  Array_Obj_0_dis5o5k5u1 destX60Qh_2075 = (*destX60Qh_2072).d_00;
                  {
                    switch (destX60Qh_2075.bk_0){
                      case IL64(0):
                      {
                        {
                          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_2077 = destX60Qh_2075.cpu_0;
                          {
                            if  (destX60Qh_2077) {
                              NB8 X60QxX60Qh_2078 = arcDec_0_sysvq0asl((&(*destX60Qh_2077).r_00));
                              if  (X60QxX60Qh_2078) {
                                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_2077).d_00));
                                deallocFixed_0_sysvq0asl(destX60Qh_2077);}
                              ;}
                            ;
                            returnLabelX60Qh_2079: ;}}}
                      break;
                      case IL64(1):
                      {
                        eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_2075.tape_0);}
                      break;
                      case IL64(2):
                      {
                        eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(destX60Qh_2075.tally_0);}
                      break;}
                    returnLabelX60Qh_2076: ;}}
                deallocFixed_0_sysvq0asl(destX60Qh_2072);}
              ;}
            ;
            returnLabelX60Qh_2074: ;}}
        (*X60Qlhs_168) = X60Qtmp_169;
        {
          {
            eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(made_43.fld_1);
            returnLabelX60Qh_2081: ;}}}}
    break;
    case IL64(2):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 made_44;
        {
          TallyArray_0_talxns6pf1 aX60Qh_2082 = (*a_151).d_00.tally_0;
          TallyArray_0_talxns6pf1 indicesX60Qh_2083 = (*indices_1).d_00.tally_0;
          {
            {
              {
                eQwasmovedQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1((&(*(&made_44)).fld_1));
                returnLabelX60Qh_2092: ;}}
            made_44.fld_0 = IL64(0);
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 X60QcanRaiseX60Qh_2086 = take_0_talxns6pf1(aX60Qh_2082, indicesX60Qh_2083, axis_24);
            if  (X60QcanRaiseX60Qh_2086.fld_0) {
              made_44.fld_0 = X60QcanRaiseX60Qh_2086.fld_0;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_2087 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              {
                {
                  eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(X60QcanRaiseX60Qh_2086.fld_1);
                  returnLabelX60Qh_2094: ;}}
              exc_0_sysvq0asl = X60QexitExcX60Qh_2087;
              goto returnLabelX60Qh_2090;}
            ;
            TallyArray_0_talxns6pf1* X60QlhsX60Qh_2088 = (&made_44.fld_1);
            eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1((*X60QlhsX60Qh_2088));
            (*X60QlhsX60Qh_2088) = X60QcanRaiseX60Qh_2086.fld_1;
            eQwasmovedQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1((&X60QcanRaiseX60Qh_2086.fld_1));
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_2089 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(X60QcanRaiseX60Qh_2086.fld_1);
                returnLabelX60Qh_2096: ;}}
            exc_0_sysvq0asl = X60QexitExcX60Qh_2089;
            returnLabelX60Qh_2090: ;}}
        if  (made_44.fld_0) {
          result_66.fld_0 = made_44.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_123 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(made_44.fld_1);
              returnLabelX60Qh_2098: ;}}
          exc_0_sysvq0asl = X60QexitExc_123;
          return result_66;}
        ;
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_171 = (&result_66.fld_1);
        TallyArray_0_talxns6pf1 X60Qtmp_173 = made_44.fld_1;
        eQwasmovedQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1((&made_44.fld_1));
        void* X60Qxc_68 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm));
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_172 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*)X60Qxc_68);
        if  (X60Qtmp_172 == NIM_NIL) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_124 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(made_44.fld_1);
              returnLabelX60Qh_2100: ;}}
          exc_0_sysvq0asl = X60QexitExc_124;
          return (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
            .fld_0 = IL64(8), .fld_1 = result_66.fld_1}
          ;}
        ;
        (*X60Qtmp_172) = (X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
          .r_00 = IL64(0), .d_00 = (Array_Obj_0_dis5o5k5u1){
            .bk_0 = IL64(2), .tally_0 = X60Qtmp_173}}
        ;
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2101 = (*X60Qlhs_171);
          {
            if  (destX60Qh_2101) {
              NB8 X60QxX60Qh_2102 = arcDec_0_sysvq0asl((&(*destX60Qh_2101).r_00));
              if  (X60QxX60Qh_2102) {
                {
                  Array_Obj_0_dis5o5k5u1 destX60Qh_2104 = (*destX60Qh_2101).d_00;
                  {
                    switch (destX60Qh_2104.bk_0){
                      case IL64(0):
                      {
                        {
                          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_2106 = destX60Qh_2104.cpu_0;
                          {
                            if  (destX60Qh_2106) {
                              NB8 X60QxX60Qh_2107 = arcDec_0_sysvq0asl((&(*destX60Qh_2106).r_00));
                              if  (X60QxX60Qh_2107) {
                                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_2106).d_00));
                                deallocFixed_0_sysvq0asl(destX60Qh_2106);}
                              ;}
                            ;
                            returnLabelX60Qh_2108: ;}}}
                      break;
                      case IL64(1):
                      {
                        eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_2104.tape_0);}
                      break;
                      case IL64(2):
                      {
                        eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(destX60Qh_2104.tally_0);}
                      break;}
                    returnLabelX60Qh_2105: ;}}
                deallocFixed_0_sysvq0asl(destX60Qh_2101);}
              ;}
            ;
            returnLabelX60Qh_2103: ;}}
        (*X60Qlhs_171) = X60Qtmp_172;
        {
          {
            eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(made_44.fld_1);
            returnLabelX60Qh_2110: ;}}}}
    break;}
  return result_66;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm sortAt_0_dis5o5k5u1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_155, NI64 axis_28, NB8 descending_2){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_67;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2113 = (&(*(&result_67)).fld_1);
        {
          (*destX60Qh_2113) = NIM_NIL;
          returnLabelX60Qh_2114: ;}}
      returnLabelX60Qh_2112: ;}}
  result_67.fld_0 = IL64(0);
  switch ((*a_155).d_00.bk_0){
    case IL64(0):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 made_45;
        {
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* aX60Qh_2115 = (*a_155).d_00.cpu_0;
          {
            {
              {
                {
                  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_2126 = (&(*(&made_45)).fld_1);
                  {
                    (*destX60Qh_2126) = NIM_NIL;
                    returnLabelX60Qh_2127: ;}}
                returnLabelX60Qh_2125: ;}}
            made_45.fld_0 = IL64(0);
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 X60QcanRaiseX60Qh_2119 = sort_0_cpuy20tdr1(aX60Qh_2115, axis_28, descending_2);
            if  (X60QcanRaiseX60Qh_2119.fld_0) {
              made_45.fld_0 = X60QcanRaiseX60Qh_2119.fld_0;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_2120 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              {
                {
                  {
                    X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_2130 = X60QcanRaiseX60Qh_2119.fld_1;
                    {
                      if  (destX60Qh_2130) {
                        NB8 X60QxX60Qh_2131 = arcDec_0_sysvq0asl((&(*destX60Qh_2130).r_00));
                        if  (X60QxX60Qh_2131) {
                          eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_2130).d_00));
                          deallocFixed_0_sysvq0asl(destX60Qh_2130);}
                        ;}
                      ;
                      returnLabelX60Qh_2132: ;}}
                  returnLabelX60Qh_2129: ;}}
              exc_0_sysvq0asl = X60QexitExcX60Qh_2120;
              goto returnLabelX60Qh_2123;}
            ;
            X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60QlhsX60Qh_2121 = (&made_45.fld_1);
            {
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_2133 = (*X60QlhsX60Qh_2121);
              {
                if  (destX60Qh_2133) {
                  NB8 X60QxX60Qh_2134 = arcDec_0_sysvq0asl((&(*destX60Qh_2133).r_00));
                  if  (X60QxX60Qh_2134) {
                    eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_2133).d_00));
                    deallocFixed_0_sysvq0asl(destX60Qh_2133);}
                  ;}
                ;
                returnLabelX60Qh_2135: ;}}
            (*X60QlhsX60Qh_2121) = X60QcanRaiseX60Qh_2119.fld_1;
            {
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_2136 = (&X60QcanRaiseX60Qh_2119.fld_1);
              {
                (*destX60Qh_2136) = NIM_NIL;
                returnLabelX60Qh_2137: ;}}
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_2122 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                {
                  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_2140 = X60QcanRaiseX60Qh_2119.fld_1;
                  {
                    if  (destX60Qh_2140) {
                      NB8 X60QxX60Qh_2141 = arcDec_0_sysvq0asl((&(*destX60Qh_2140).r_00));
                      if  (X60QxX60Qh_2141) {
                        eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_2140).d_00));
                        deallocFixed_0_sysvq0asl(destX60Qh_2140);}
                      ;}
                    ;
                    returnLabelX60Qh_2142: ;}}
                returnLabelX60Qh_2139: ;}}
            exc_0_sysvq0asl = X60QexitExcX60Qh_2122;
            returnLabelX60Qh_2123: ;}}
        if  (made_45.fld_0) {
          result_67.fld_0 = made_45.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_125 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              {
                X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_2145 = made_45.fld_1;
                {
                  if  (destX60Qh_2145) {
                    NB8 X60QxX60Qh_2146 = arcDec_0_sysvq0asl((&(*destX60Qh_2145).r_00));
                    if  (X60QxX60Qh_2146) {
                      eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_2145).d_00));
                      deallocFixed_0_sysvq0asl(destX60Qh_2145);}
                    ;}
                  ;
                  returnLabelX60Qh_2147: ;}}
              returnLabelX60Qh_2144: ;}}
          exc_0_sysvq0asl = X60QexitExc_125;
          return result_67;}
        ;
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_174 = (&result_67.fld_1);
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60Qtmp_176 = made_45.fld_1;
        {
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_2148 = (&made_45.fld_1);
          {
            (*destX60Qh_2148) = NIM_NIL;
            returnLabelX60Qh_2149: ;}}
        void* X60Qxc_69 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm));
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_175 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*)X60Qxc_69);
        if  (X60Qtmp_175 == NIM_NIL) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_126 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              {
                X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_2152 = made_45.fld_1;
                {
                  if  (destX60Qh_2152) {
                    NB8 X60QxX60Qh_2153 = arcDec_0_sysvq0asl((&(*destX60Qh_2152).r_00));
                    if  (X60QxX60Qh_2153) {
                      eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_2152).d_00));
                      deallocFixed_0_sysvq0asl(destX60Qh_2152);}
                    ;}
                  ;
                  returnLabelX60Qh_2154: ;}}
              returnLabelX60Qh_2151: ;}}
          exc_0_sysvq0asl = X60QexitExc_126;
          return (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
            .fld_0 = IL64(8), .fld_1 = result_67.fld_1}
          ;}
        ;
        (*X60Qtmp_175) = (X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
          .r_00 = IL64(0), .d_00 = (Array_Obj_0_dis5o5k5u1){
            .bk_0 = IL64(0), .cpu_0 = X60Qtmp_176}}
        ;
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2155 = (*X60Qlhs_174);
          {
            if  (destX60Qh_2155) {
              NB8 X60QxX60Qh_2156 = arcDec_0_sysvq0asl((&(*destX60Qh_2155).r_00));
              if  (X60QxX60Qh_2156) {
                {
                  Array_Obj_0_dis5o5k5u1 destX60Qh_2158 = (*destX60Qh_2155).d_00;
                  {
                    switch (destX60Qh_2158.bk_0){
                      case IL64(0):
                      {
                        {
                          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_2160 = destX60Qh_2158.cpu_0;
                          {
                            if  (destX60Qh_2160) {
                              NB8 X60QxX60Qh_2161 = arcDec_0_sysvq0asl((&(*destX60Qh_2160).r_00));
                              if  (X60QxX60Qh_2161) {
                                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_2160).d_00));
                                deallocFixed_0_sysvq0asl(destX60Qh_2160);}
                              ;}
                            ;
                            returnLabelX60Qh_2162: ;}}}
                      break;
                      case IL64(1):
                      {
                        eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_2158.tape_0);}
                      break;
                      case IL64(2):
                      {
                        eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(destX60Qh_2158.tally_0);}
                      break;}
                    returnLabelX60Qh_2159: ;}}
                deallocFixed_0_sysvq0asl(destX60Qh_2155);}
              ;}
            ;
            returnLabelX60Qh_2157: ;}}
        (*X60Qlhs_174) = X60Qtmp_175;
        {
          {
            {
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_2165 = made_45.fld_1;
              {
                if  (destX60Qh_2165) {
                  NB8 X60QxX60Qh_2166 = arcDec_0_sysvq0asl((&(*destX60Qh_2165).r_00));
                  if  (X60QxX60Qh_2166) {
                    eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_2165).d_00));
                    deallocFixed_0_sysvq0asl(destX60Qh_2165);}
                  ;}
                ;
                returnLabelX60Qh_2167: ;}}
            returnLabelX60Qh_2164: ;}}}}
    break;
    case IL64(1):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 made_46;
        {
          TapeArray_0_tap0nnptj1 aX60Qh_2168 = (*a_155).d_00.tape_0;
          {
            {
              {
                eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&(*(&made_46)).fld_1));
                returnLabelX60Qh_2178: ;}}
            made_46.fld_0 = IL64(0);
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 X60QcanRaiseX60Qh_2172 = sort_0_tap0nnptj1(aX60Qh_2168, axis_28, descending_2);
            if  (X60QcanRaiseX60Qh_2172.fld_0) {
              made_46.fld_0 = X60QcanRaiseX60Qh_2172.fld_0;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_2173 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              {
                {
                  eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60QcanRaiseX60Qh_2172.fld_1);
                  returnLabelX60Qh_2180: ;}}
              exc_0_sysvq0asl = X60QexitExcX60Qh_2173;
              goto returnLabelX60Qh_2176;}
            ;
            TapeArray_0_tap0nnptj1* X60QlhsX60Qh_2174 = (&made_46.fld_1);
            eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((*X60QlhsX60Qh_2174));
            (*X60QlhsX60Qh_2174) = X60QcanRaiseX60Qh_2172.fld_1;
            eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&X60QcanRaiseX60Qh_2172.fld_1));
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_2175 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60QcanRaiseX60Qh_2172.fld_1);
                returnLabelX60Qh_2182: ;}}
            exc_0_sysvq0asl = X60QexitExcX60Qh_2175;
            returnLabelX60Qh_2176: ;}}
        if  (made_46.fld_0) {
          result_67.fld_0 = made_46.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_127 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(made_46.fld_1);
              returnLabelX60Qh_2184: ;}}
          exc_0_sysvq0asl = X60QexitExc_127;
          return result_67;}
        ;
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_177 = (&result_67.fld_1);
        TapeArray_0_tap0nnptj1 X60Qtmp_179 = made_46.fld_1;
        eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&made_46.fld_1));
        void* X60Qxc_70 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm));
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_178 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*)X60Qxc_70);
        if  (X60Qtmp_178 == NIM_NIL) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_128 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(made_46.fld_1);
              returnLabelX60Qh_2186: ;}}
          exc_0_sysvq0asl = X60QexitExc_128;
          return (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
            .fld_0 = IL64(8), .fld_1 = result_67.fld_1}
          ;}
        ;
        (*X60Qtmp_178) = (X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
          .r_00 = IL64(0), .d_00 = (Array_Obj_0_dis5o5k5u1){
            .bk_0 = IL64(1), .tape_0 = X60Qtmp_179}}
        ;
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2187 = (*X60Qlhs_177);
          {
            if  (destX60Qh_2187) {
              NB8 X60QxX60Qh_2188 = arcDec_0_sysvq0asl((&(*destX60Qh_2187).r_00));
              if  (X60QxX60Qh_2188) {
                {
                  Array_Obj_0_dis5o5k5u1 destX60Qh_2190 = (*destX60Qh_2187).d_00;
                  {
                    switch (destX60Qh_2190.bk_0){
                      case IL64(0):
                      {
                        {
                          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_2192 = destX60Qh_2190.cpu_0;
                          {
                            if  (destX60Qh_2192) {
                              NB8 X60QxX60Qh_2193 = arcDec_0_sysvq0asl((&(*destX60Qh_2192).r_00));
                              if  (X60QxX60Qh_2193) {
                                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_2192).d_00));
                                deallocFixed_0_sysvq0asl(destX60Qh_2192);}
                              ;}
                            ;
                            returnLabelX60Qh_2194: ;}}}
                      break;
                      case IL64(1):
                      {
                        eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_2190.tape_0);}
                      break;
                      case IL64(2):
                      {
                        eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(destX60Qh_2190.tally_0);}
                      break;}
                    returnLabelX60Qh_2191: ;}}
                deallocFixed_0_sysvq0asl(destX60Qh_2187);}
              ;}
            ;
            returnLabelX60Qh_2189: ;}}
        (*X60Qlhs_177) = X60Qtmp_178;
        {
          {
            eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(made_46.fld_1);
            returnLabelX60Qh_2196: ;}}}}
    break;
    case IL64(2):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 made_47;
        {
          TallyArray_0_talxns6pf1 aX60Qh_2197 = (*a_155).d_00.tally_0;
          {
            {
              {
                eQwasmovedQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1((&(*(&made_47)).fld_1));
                returnLabelX60Qh_2207: ;}}
            made_47.fld_0 = IL64(0);
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 X60QcanRaiseX60Qh_2201 = sort_0_talxns6pf1(aX60Qh_2197, axis_28, descending_2);
            if  (X60QcanRaiseX60Qh_2201.fld_0) {
              made_47.fld_0 = X60QcanRaiseX60Qh_2201.fld_0;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_2202 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              {
                {
                  eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(X60QcanRaiseX60Qh_2201.fld_1);
                  returnLabelX60Qh_2209: ;}}
              exc_0_sysvq0asl = X60QexitExcX60Qh_2202;
              goto returnLabelX60Qh_2205;}
            ;
            TallyArray_0_talxns6pf1* X60QlhsX60Qh_2203 = (&made_47.fld_1);
            eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1((*X60QlhsX60Qh_2203));
            (*X60QlhsX60Qh_2203) = X60QcanRaiseX60Qh_2201.fld_1;
            eQwasmovedQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1((&X60QcanRaiseX60Qh_2201.fld_1));
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_2204 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(X60QcanRaiseX60Qh_2201.fld_1);
                returnLabelX60Qh_2211: ;}}
            exc_0_sysvq0asl = X60QexitExcX60Qh_2204;
            returnLabelX60Qh_2205: ;}}
        if  (made_47.fld_0) {
          result_67.fld_0 = made_47.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_129 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(made_47.fld_1);
              returnLabelX60Qh_2213: ;}}
          exc_0_sysvq0asl = X60QexitExc_129;
          return result_67;}
        ;
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_180 = (&result_67.fld_1);
        TallyArray_0_talxns6pf1 X60Qtmp_182 = made_47.fld_1;
        eQwasmovedQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1((&made_47.fld_1));
        void* X60Qxc_71 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm));
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_181 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*)X60Qxc_71);
        if  (X60Qtmp_181 == NIM_NIL) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_130 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(made_47.fld_1);
              returnLabelX60Qh_2215: ;}}
          exc_0_sysvq0asl = X60QexitExc_130;
          return (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
            .fld_0 = IL64(8), .fld_1 = result_67.fld_1}
          ;}
        ;
        (*X60Qtmp_181) = (X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
          .r_00 = IL64(0), .d_00 = (Array_Obj_0_dis5o5k5u1){
            .bk_0 = IL64(2), .tally_0 = X60Qtmp_182}}
        ;
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2216 = (*X60Qlhs_180);
          {
            if  (destX60Qh_2216) {
              NB8 X60QxX60Qh_2217 = arcDec_0_sysvq0asl((&(*destX60Qh_2216).r_00));
              if  (X60QxX60Qh_2217) {
                {
                  Array_Obj_0_dis5o5k5u1 destX60Qh_2219 = (*destX60Qh_2216).d_00;
                  {
                    switch (destX60Qh_2219.bk_0){
                      case IL64(0):
                      {
                        {
                          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_2221 = destX60Qh_2219.cpu_0;
                          {
                            if  (destX60Qh_2221) {
                              NB8 X60QxX60Qh_2222 = arcDec_0_sysvq0asl((&(*destX60Qh_2221).r_00));
                              if  (X60QxX60Qh_2222) {
                                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_2221).d_00));
                                deallocFixed_0_sysvq0asl(destX60Qh_2221);}
                              ;}
                            ;
                            returnLabelX60Qh_2223: ;}}}
                      break;
                      case IL64(1):
                      {
                        eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_2219.tape_0);}
                      break;
                      case IL64(2):
                      {
                        eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(destX60Qh_2219.tally_0);}
                      break;}
                    returnLabelX60Qh_2220: ;}}
                deallocFixed_0_sysvq0asl(destX60Qh_2216);}
              ;}
            ;
            returnLabelX60Qh_2218: ;}}
        (*X60Qlhs_180) = X60Qtmp_181;
        {
          {
            eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(made_47.fld_1);
            returnLabelX60Qh_2225: ;}}}}
    break;}
  return result_67;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm argsortAt_0_dis5o5k5u1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_159, NI64 axis_32, NB8 descending_6){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_68;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2228 = (&(*(&result_68)).fld_1);
        {
          (*destX60Qh_2228) = NIM_NIL;
          returnLabelX60Qh_2229: ;}}
      returnLabelX60Qh_2227: ;}}
  result_68.fld_0 = IL64(0);
  switch ((*a_159).d_00.bk_0){
    case IL64(0):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 made_48;
        {
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* aX60Qh_2230 = (*a_159).d_00.cpu_0;
          {
            {
              {
                {
                  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_2241 = (&(*(&made_48)).fld_1);
                  {
                    (*destX60Qh_2241) = NIM_NIL;
                    returnLabelX60Qh_2242: ;}}
                returnLabelX60Qh_2240: ;}}
            made_48.fld_0 = IL64(0);
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 X60QcanRaiseX60Qh_2234 = argsort_0_cpuy20tdr1(aX60Qh_2230, axis_32, descending_6);
            if  (X60QcanRaiseX60Qh_2234.fld_0) {
              made_48.fld_0 = X60QcanRaiseX60Qh_2234.fld_0;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_2235 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              {
                {
                  {
                    X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_2245 = X60QcanRaiseX60Qh_2234.fld_1;
                    {
                      if  (destX60Qh_2245) {
                        NB8 X60QxX60Qh_2246 = arcDec_0_sysvq0asl((&(*destX60Qh_2245).r_00));
                        if  (X60QxX60Qh_2246) {
                          eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_2245).d_00));
                          deallocFixed_0_sysvq0asl(destX60Qh_2245);}
                        ;}
                      ;
                      returnLabelX60Qh_2247: ;}}
                  returnLabelX60Qh_2244: ;}}
              exc_0_sysvq0asl = X60QexitExcX60Qh_2235;
              goto returnLabelX60Qh_2238;}
            ;
            X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60QlhsX60Qh_2236 = (&made_48.fld_1);
            {
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_2248 = (*X60QlhsX60Qh_2236);
              {
                if  (destX60Qh_2248) {
                  NB8 X60QxX60Qh_2249 = arcDec_0_sysvq0asl((&(*destX60Qh_2248).r_00));
                  if  (X60QxX60Qh_2249) {
                    eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_2248).d_00));
                    deallocFixed_0_sysvq0asl(destX60Qh_2248);}
                  ;}
                ;
                returnLabelX60Qh_2250: ;}}
            (*X60QlhsX60Qh_2236) = X60QcanRaiseX60Qh_2234.fld_1;
            {
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_2251 = (&X60QcanRaiseX60Qh_2234.fld_1);
              {
                (*destX60Qh_2251) = NIM_NIL;
                returnLabelX60Qh_2252: ;}}
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_2237 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                {
                  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_2255 = X60QcanRaiseX60Qh_2234.fld_1;
                  {
                    if  (destX60Qh_2255) {
                      NB8 X60QxX60Qh_2256 = arcDec_0_sysvq0asl((&(*destX60Qh_2255).r_00));
                      if  (X60QxX60Qh_2256) {
                        eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_2255).d_00));
                        deallocFixed_0_sysvq0asl(destX60Qh_2255);}
                      ;}
                    ;
                    returnLabelX60Qh_2257: ;}}
                returnLabelX60Qh_2254: ;}}
            exc_0_sysvq0asl = X60QexitExcX60Qh_2237;
            returnLabelX60Qh_2238: ;}}
        if  (made_48.fld_0) {
          result_68.fld_0 = made_48.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_131 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              {
                X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_2260 = made_48.fld_1;
                {
                  if  (destX60Qh_2260) {
                    NB8 X60QxX60Qh_2261 = arcDec_0_sysvq0asl((&(*destX60Qh_2260).r_00));
                    if  (X60QxX60Qh_2261) {
                      eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_2260).d_00));
                      deallocFixed_0_sysvq0asl(destX60Qh_2260);}
                    ;}
                  ;
                  returnLabelX60Qh_2262: ;}}
              returnLabelX60Qh_2259: ;}}
          exc_0_sysvq0asl = X60QexitExc_131;
          return result_68;}
        ;
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_183 = (&result_68.fld_1);
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60Qtmp_185 = made_48.fld_1;
        {
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_2263 = (&made_48.fld_1);
          {
            (*destX60Qh_2263) = NIM_NIL;
            returnLabelX60Qh_2264: ;}}
        void* X60Qxc_72 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm));
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_184 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*)X60Qxc_72);
        if  (X60Qtmp_184 == NIM_NIL) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_132 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              {
                X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_2267 = made_48.fld_1;
                {
                  if  (destX60Qh_2267) {
                    NB8 X60QxX60Qh_2268 = arcDec_0_sysvq0asl((&(*destX60Qh_2267).r_00));
                    if  (X60QxX60Qh_2268) {
                      eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_2267).d_00));
                      deallocFixed_0_sysvq0asl(destX60Qh_2267);}
                    ;}
                  ;
                  returnLabelX60Qh_2269: ;}}
              returnLabelX60Qh_2266: ;}}
          exc_0_sysvq0asl = X60QexitExc_132;
          return (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
            .fld_0 = IL64(8), .fld_1 = result_68.fld_1}
          ;}
        ;
        (*X60Qtmp_184) = (X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
          .r_00 = IL64(0), .d_00 = (Array_Obj_0_dis5o5k5u1){
            .bk_0 = IL64(0), .cpu_0 = X60Qtmp_185}}
        ;
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2270 = (*X60Qlhs_183);
          {
            if  (destX60Qh_2270) {
              NB8 X60QxX60Qh_2271 = arcDec_0_sysvq0asl((&(*destX60Qh_2270).r_00));
              if  (X60QxX60Qh_2271) {
                {
                  Array_Obj_0_dis5o5k5u1 destX60Qh_2273 = (*destX60Qh_2270).d_00;
                  {
                    switch (destX60Qh_2273.bk_0){
                      case IL64(0):
                      {
                        {
                          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_2275 = destX60Qh_2273.cpu_0;
                          {
                            if  (destX60Qh_2275) {
                              NB8 X60QxX60Qh_2276 = arcDec_0_sysvq0asl((&(*destX60Qh_2275).r_00));
                              if  (X60QxX60Qh_2276) {
                                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_2275).d_00));
                                deallocFixed_0_sysvq0asl(destX60Qh_2275);}
                              ;}
                            ;
                            returnLabelX60Qh_2277: ;}}}
                      break;
                      case IL64(1):
                      {
                        eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_2273.tape_0);}
                      break;
                      case IL64(2):
                      {
                        eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(destX60Qh_2273.tally_0);}
                      break;}
                    returnLabelX60Qh_2274: ;}}
                deallocFixed_0_sysvq0asl(destX60Qh_2270);}
              ;}
            ;
            returnLabelX60Qh_2272: ;}}
        (*X60Qlhs_183) = X60Qtmp_184;
        {
          {
            {
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_2280 = made_48.fld_1;
              {
                if  (destX60Qh_2280) {
                  NB8 X60QxX60Qh_2281 = arcDec_0_sysvq0asl((&(*destX60Qh_2280).r_00));
                  if  (X60QxX60Qh_2281) {
                    eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_2280).d_00));
                    deallocFixed_0_sysvq0asl(destX60Qh_2280);}
                  ;}
                ;
                returnLabelX60Qh_2282: ;}}
            returnLabelX60Qh_2279: ;}}}}
    break;
    case IL64(1):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 made_49;
        {
          TapeArray_0_tap0nnptj1 aX60Qh_2283 = (*a_159).d_00.tape_0;
          {
            {
              {
                eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&(*(&made_49)).fld_1));
                returnLabelX60Qh_2293: ;}}
            made_49.fld_0 = IL64(0);
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 X60QcanRaiseX60Qh_2287 = argsort_0_tap0nnptj1(aX60Qh_2283, axis_32, descending_6);
            if  (X60QcanRaiseX60Qh_2287.fld_0) {
              made_49.fld_0 = X60QcanRaiseX60Qh_2287.fld_0;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_2288 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              {
                {
                  eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60QcanRaiseX60Qh_2287.fld_1);
                  returnLabelX60Qh_2295: ;}}
              exc_0_sysvq0asl = X60QexitExcX60Qh_2288;
              goto returnLabelX60Qh_2291;}
            ;
            TapeArray_0_tap0nnptj1* X60QlhsX60Qh_2289 = (&made_49.fld_1);
            eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((*X60QlhsX60Qh_2289));
            (*X60QlhsX60Qh_2289) = X60QcanRaiseX60Qh_2287.fld_1;
            eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&X60QcanRaiseX60Qh_2287.fld_1));
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_2290 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60QcanRaiseX60Qh_2287.fld_1);
                returnLabelX60Qh_2297: ;}}
            exc_0_sysvq0asl = X60QexitExcX60Qh_2290;
            returnLabelX60Qh_2291: ;}}
        if  (made_49.fld_0) {
          result_68.fld_0 = made_49.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_133 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(made_49.fld_1);
              returnLabelX60Qh_2299: ;}}
          exc_0_sysvq0asl = X60QexitExc_133;
          return result_68;}
        ;
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_186 = (&result_68.fld_1);
        TapeArray_0_tap0nnptj1 X60Qtmp_188 = made_49.fld_1;
        eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&made_49.fld_1));
        void* X60Qxc_73 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm));
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_187 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*)X60Qxc_73);
        if  (X60Qtmp_187 == NIM_NIL) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_134 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(made_49.fld_1);
              returnLabelX60Qh_2301: ;}}
          exc_0_sysvq0asl = X60QexitExc_134;
          return (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
            .fld_0 = IL64(8), .fld_1 = result_68.fld_1}
          ;}
        ;
        (*X60Qtmp_187) = (X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
          .r_00 = IL64(0), .d_00 = (Array_Obj_0_dis5o5k5u1){
            .bk_0 = IL64(1), .tape_0 = X60Qtmp_188}}
        ;
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2302 = (*X60Qlhs_186);
          {
            if  (destX60Qh_2302) {
              NB8 X60QxX60Qh_2303 = arcDec_0_sysvq0asl((&(*destX60Qh_2302).r_00));
              if  (X60QxX60Qh_2303) {
                {
                  Array_Obj_0_dis5o5k5u1 destX60Qh_2305 = (*destX60Qh_2302).d_00;
                  {
                    switch (destX60Qh_2305.bk_0){
                      case IL64(0):
                      {
                        {
                          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_2307 = destX60Qh_2305.cpu_0;
                          {
                            if  (destX60Qh_2307) {
                              NB8 X60QxX60Qh_2308 = arcDec_0_sysvq0asl((&(*destX60Qh_2307).r_00));
                              if  (X60QxX60Qh_2308) {
                                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_2307).d_00));
                                deallocFixed_0_sysvq0asl(destX60Qh_2307);}
                              ;}
                            ;
                            returnLabelX60Qh_2309: ;}}}
                      break;
                      case IL64(1):
                      {
                        eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_2305.tape_0);}
                      break;
                      case IL64(2):
                      {
                        eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(destX60Qh_2305.tally_0);}
                      break;}
                    returnLabelX60Qh_2306: ;}}
                deallocFixed_0_sysvq0asl(destX60Qh_2302);}
              ;}
            ;
            returnLabelX60Qh_2304: ;}}
        (*X60Qlhs_186) = X60Qtmp_187;
        {
          {
            eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(made_49.fld_1);
            returnLabelX60Qh_2311: ;}}}}
    break;
    case IL64(2):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 made_50;
        {
          TallyArray_0_talxns6pf1 aX60Qh_2312 = (*a_159).d_00.tally_0;
          {
            {
              {
                eQwasmovedQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1((&(*(&made_50)).fld_1));
                returnLabelX60Qh_2322: ;}}
            made_50.fld_0 = IL64(0);
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 X60QcanRaiseX60Qh_2316 = argsort_0_talxns6pf1(aX60Qh_2312, axis_32, descending_6);
            if  (X60QcanRaiseX60Qh_2316.fld_0) {
              made_50.fld_0 = X60QcanRaiseX60Qh_2316.fld_0;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_2317 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              {
                {
                  eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(X60QcanRaiseX60Qh_2316.fld_1);
                  returnLabelX60Qh_2324: ;}}
              exc_0_sysvq0asl = X60QexitExcX60Qh_2317;
              goto returnLabelX60Qh_2320;}
            ;
            TallyArray_0_talxns6pf1* X60QlhsX60Qh_2318 = (&made_50.fld_1);
            eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1((*X60QlhsX60Qh_2318));
            (*X60QlhsX60Qh_2318) = X60QcanRaiseX60Qh_2316.fld_1;
            eQwasmovedQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1((&X60QcanRaiseX60Qh_2316.fld_1));
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_2319 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(X60QcanRaiseX60Qh_2316.fld_1);
                returnLabelX60Qh_2326: ;}}
            exc_0_sysvq0asl = X60QexitExcX60Qh_2319;
            returnLabelX60Qh_2320: ;}}
        if  (made_50.fld_0) {
          result_68.fld_0 = made_50.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_135 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(made_50.fld_1);
              returnLabelX60Qh_2328: ;}}
          exc_0_sysvq0asl = X60QexitExc_135;
          return result_68;}
        ;
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_189 = (&result_68.fld_1);
        TallyArray_0_talxns6pf1 X60Qtmp_191 = made_50.fld_1;
        eQwasmovedQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1((&made_50.fld_1));
        void* X60Qxc_74 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm));
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_190 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*)X60Qxc_74);
        if  (X60Qtmp_190 == NIM_NIL) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_136 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(made_50.fld_1);
              returnLabelX60Qh_2330: ;}}
          exc_0_sysvq0asl = X60QexitExc_136;
          return (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
            .fld_0 = IL64(8), .fld_1 = result_68.fld_1}
          ;}
        ;
        (*X60Qtmp_190) = (X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
          .r_00 = IL64(0), .d_00 = (Array_Obj_0_dis5o5k5u1){
            .bk_0 = IL64(2), .tally_0 = X60Qtmp_191}}
        ;
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2331 = (*X60Qlhs_189);
          {
            if  (destX60Qh_2331) {
              NB8 X60QxX60Qh_2332 = arcDec_0_sysvq0asl((&(*destX60Qh_2331).r_00));
              if  (X60QxX60Qh_2332) {
                {
                  Array_Obj_0_dis5o5k5u1 destX60Qh_2334 = (*destX60Qh_2331).d_00;
                  {
                    switch (destX60Qh_2334.bk_0){
                      case IL64(0):
                      {
                        {
                          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_2336 = destX60Qh_2334.cpu_0;
                          {
                            if  (destX60Qh_2336) {
                              NB8 X60QxX60Qh_2337 = arcDec_0_sysvq0asl((&(*destX60Qh_2336).r_00));
                              if  (X60QxX60Qh_2337) {
                                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_2336).d_00));
                                deallocFixed_0_sysvq0asl(destX60Qh_2336);}
                              ;}
                            ;
                            returnLabelX60Qh_2338: ;}}}
                      break;
                      case IL64(1):
                      {
                        eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_2334.tape_0);}
                      break;
                      case IL64(2):
                      {
                        eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(destX60Qh_2334.tally_0);}
                      break;}
                    returnLabelX60Qh_2335: ;}}
                deallocFixed_0_sysvq0asl(destX60Qh_2331);}
              ;}
            ;
            returnLabelX60Qh_2333: ;}}
        (*X60Qlhs_189) = X60Qtmp_190;
        {
          {
            eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(made_50.fld_1);
            returnLabelX60Qh_2340: ;}}}}
    break;}
  return result_68;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm searchAt_0_dis5o5k5u1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_163, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* probes_1, NB8 right_1){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_69;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2343 = (&(*(&result_69)).fld_1);
        {
          (*destX60Qh_2343) = NIM_NIL;
          returnLabelX60Qh_2344: ;}}
      returnLabelX60Qh_2342: ;}}
  result_69.fld_0 = IL64(0);
  switch ((*a_163).d_00.bk_0){
    case IL64(0):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 made_51;
        {
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* aX60Qh_2345 = (*a_163).d_00.cpu_0;
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* probesX60Qh_2346 = (*probes_1).d_00.cpu_0;
          {
            {
              {
                {
                  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_2356 = (&(*(&made_51)).fld_1);
                  {
                    (*destX60Qh_2356) = NIM_NIL;
                    returnLabelX60Qh_2357: ;}}
                returnLabelX60Qh_2355: ;}}
            made_51.fld_0 = IL64(0);
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 X60QcanRaiseX60Qh_2349 = search_0_cpuy20tdr1(aX60Qh_2345, probesX60Qh_2346, right_1);
            if  (X60QcanRaiseX60Qh_2349.fld_0) {
              made_51.fld_0 = X60QcanRaiseX60Qh_2349.fld_0;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_2350 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              {
                {
                  {
                    X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_2360 = X60QcanRaiseX60Qh_2349.fld_1;
                    {
                      if  (destX60Qh_2360) {
                        NB8 X60QxX60Qh_2361 = arcDec_0_sysvq0asl((&(*destX60Qh_2360).r_00));
                        if  (X60QxX60Qh_2361) {
                          eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_2360).d_00));
                          deallocFixed_0_sysvq0asl(destX60Qh_2360);}
                        ;}
                      ;
                      returnLabelX60Qh_2362: ;}}
                  returnLabelX60Qh_2359: ;}}
              exc_0_sysvq0asl = X60QexitExcX60Qh_2350;
              goto returnLabelX60Qh_2353;}
            ;
            X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60QlhsX60Qh_2351 = (&made_51.fld_1);
            {
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_2363 = (*X60QlhsX60Qh_2351);
              {
                if  (destX60Qh_2363) {
                  NB8 X60QxX60Qh_2364 = arcDec_0_sysvq0asl((&(*destX60Qh_2363).r_00));
                  if  (X60QxX60Qh_2364) {
                    eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_2363).d_00));
                    deallocFixed_0_sysvq0asl(destX60Qh_2363);}
                  ;}
                ;
                returnLabelX60Qh_2365: ;}}
            (*X60QlhsX60Qh_2351) = X60QcanRaiseX60Qh_2349.fld_1;
            {
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_2366 = (&X60QcanRaiseX60Qh_2349.fld_1);
              {
                (*destX60Qh_2366) = NIM_NIL;
                returnLabelX60Qh_2367: ;}}
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_2352 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                {
                  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_2370 = X60QcanRaiseX60Qh_2349.fld_1;
                  {
                    if  (destX60Qh_2370) {
                      NB8 X60QxX60Qh_2371 = arcDec_0_sysvq0asl((&(*destX60Qh_2370).r_00));
                      if  (X60QxX60Qh_2371) {
                        eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_2370).d_00));
                        deallocFixed_0_sysvq0asl(destX60Qh_2370);}
                      ;}
                    ;
                    returnLabelX60Qh_2372: ;}}
                returnLabelX60Qh_2369: ;}}
            exc_0_sysvq0asl = X60QexitExcX60Qh_2352;
            returnLabelX60Qh_2353: ;}}
        if  (made_51.fld_0) {
          result_69.fld_0 = made_51.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_137 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              {
                X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_2375 = made_51.fld_1;
                {
                  if  (destX60Qh_2375) {
                    NB8 X60QxX60Qh_2376 = arcDec_0_sysvq0asl((&(*destX60Qh_2375).r_00));
                    if  (X60QxX60Qh_2376) {
                      eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_2375).d_00));
                      deallocFixed_0_sysvq0asl(destX60Qh_2375);}
                    ;}
                  ;
                  returnLabelX60Qh_2377: ;}}
              returnLabelX60Qh_2374: ;}}
          exc_0_sysvq0asl = X60QexitExc_137;
          return result_69;}
        ;
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_192 = (&result_69.fld_1);
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60Qtmp_194 = made_51.fld_1;
        {
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_2378 = (&made_51.fld_1);
          {
            (*destX60Qh_2378) = NIM_NIL;
            returnLabelX60Qh_2379: ;}}
        void* X60Qxc_75 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm));
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_193 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*)X60Qxc_75);
        if  (X60Qtmp_193 == NIM_NIL) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_138 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              {
                X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_2382 = made_51.fld_1;
                {
                  if  (destX60Qh_2382) {
                    NB8 X60QxX60Qh_2383 = arcDec_0_sysvq0asl((&(*destX60Qh_2382).r_00));
                    if  (X60QxX60Qh_2383) {
                      eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_2382).d_00));
                      deallocFixed_0_sysvq0asl(destX60Qh_2382);}
                    ;}
                  ;
                  returnLabelX60Qh_2384: ;}}
              returnLabelX60Qh_2381: ;}}
          exc_0_sysvq0asl = X60QexitExc_138;
          return (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
            .fld_0 = IL64(8), .fld_1 = result_69.fld_1}
          ;}
        ;
        (*X60Qtmp_193) = (X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
          .r_00 = IL64(0), .d_00 = (Array_Obj_0_dis5o5k5u1){
            .bk_0 = IL64(0), .cpu_0 = X60Qtmp_194}}
        ;
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2385 = (*X60Qlhs_192);
          {
            if  (destX60Qh_2385) {
              NB8 X60QxX60Qh_2386 = arcDec_0_sysvq0asl((&(*destX60Qh_2385).r_00));
              if  (X60QxX60Qh_2386) {
                {
                  Array_Obj_0_dis5o5k5u1 destX60Qh_2388 = (*destX60Qh_2385).d_00;
                  {
                    switch (destX60Qh_2388.bk_0){
                      case IL64(0):
                      {
                        {
                          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_2390 = destX60Qh_2388.cpu_0;
                          {
                            if  (destX60Qh_2390) {
                              NB8 X60QxX60Qh_2391 = arcDec_0_sysvq0asl((&(*destX60Qh_2390).r_00));
                              if  (X60QxX60Qh_2391) {
                                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_2390).d_00));
                                deallocFixed_0_sysvq0asl(destX60Qh_2390);}
                              ;}
                            ;
                            returnLabelX60Qh_2392: ;}}}
                      break;
                      case IL64(1):
                      {
                        eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_2388.tape_0);}
                      break;
                      case IL64(2):
                      {
                        eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(destX60Qh_2388.tally_0);}
                      break;}
                    returnLabelX60Qh_2389: ;}}
                deallocFixed_0_sysvq0asl(destX60Qh_2385);}
              ;}
            ;
            returnLabelX60Qh_2387: ;}}
        (*X60Qlhs_192) = X60Qtmp_193;
        {
          {
            {
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_2395 = made_51.fld_1;
              {
                if  (destX60Qh_2395) {
                  NB8 X60QxX60Qh_2396 = arcDec_0_sysvq0asl((&(*destX60Qh_2395).r_00));
                  if  (X60QxX60Qh_2396) {
                    eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_2395).d_00));
                    deallocFixed_0_sysvq0asl(destX60Qh_2395);}
                  ;}
                ;
                returnLabelX60Qh_2397: ;}}
            returnLabelX60Qh_2394: ;}}}}
    break;
    case IL64(1):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 made_52;
        {
          TapeArray_0_tap0nnptj1 aX60Qh_2398 = (*a_163).d_00.tape_0;
          TapeArray_0_tap0nnptj1 probesX60Qh_2399 = (*probes_1).d_00.tape_0;
          {
            {
              {
                eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&(*(&made_52)).fld_1));
                returnLabelX60Qh_2408: ;}}
            made_52.fld_0 = IL64(0);
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 X60QcanRaiseX60Qh_2402 = search_0_tap0nnptj1(aX60Qh_2398, probesX60Qh_2399, right_1);
            if  (X60QcanRaiseX60Qh_2402.fld_0) {
              made_52.fld_0 = X60QcanRaiseX60Qh_2402.fld_0;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_2403 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              {
                {
                  eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60QcanRaiseX60Qh_2402.fld_1);
                  returnLabelX60Qh_2410: ;}}
              exc_0_sysvq0asl = X60QexitExcX60Qh_2403;
              goto returnLabelX60Qh_2406;}
            ;
            TapeArray_0_tap0nnptj1* X60QlhsX60Qh_2404 = (&made_52.fld_1);
            eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((*X60QlhsX60Qh_2404));
            (*X60QlhsX60Qh_2404) = X60QcanRaiseX60Qh_2402.fld_1;
            eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&X60QcanRaiseX60Qh_2402.fld_1));
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_2405 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60QcanRaiseX60Qh_2402.fld_1);
                returnLabelX60Qh_2412: ;}}
            exc_0_sysvq0asl = X60QexitExcX60Qh_2405;
            returnLabelX60Qh_2406: ;}}
        if  (made_52.fld_0) {
          result_69.fld_0 = made_52.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_139 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(made_52.fld_1);
              returnLabelX60Qh_2414: ;}}
          exc_0_sysvq0asl = X60QexitExc_139;
          return result_69;}
        ;
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_195 = (&result_69.fld_1);
        TapeArray_0_tap0nnptj1 X60Qtmp_197 = made_52.fld_1;
        eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&made_52.fld_1));
        void* X60Qxc_76 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm));
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_196 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*)X60Qxc_76);
        if  (X60Qtmp_196 == NIM_NIL) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_140 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(made_52.fld_1);
              returnLabelX60Qh_2416: ;}}
          exc_0_sysvq0asl = X60QexitExc_140;
          return (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
            .fld_0 = IL64(8), .fld_1 = result_69.fld_1}
          ;}
        ;
        (*X60Qtmp_196) = (X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
          .r_00 = IL64(0), .d_00 = (Array_Obj_0_dis5o5k5u1){
            .bk_0 = IL64(1), .tape_0 = X60Qtmp_197}}
        ;
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2417 = (*X60Qlhs_195);
          {
            if  (destX60Qh_2417) {
              NB8 X60QxX60Qh_2418 = arcDec_0_sysvq0asl((&(*destX60Qh_2417).r_00));
              if  (X60QxX60Qh_2418) {
                {
                  Array_Obj_0_dis5o5k5u1 destX60Qh_2420 = (*destX60Qh_2417).d_00;
                  {
                    switch (destX60Qh_2420.bk_0){
                      case IL64(0):
                      {
                        {
                          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_2422 = destX60Qh_2420.cpu_0;
                          {
                            if  (destX60Qh_2422) {
                              NB8 X60QxX60Qh_2423 = arcDec_0_sysvq0asl((&(*destX60Qh_2422).r_00));
                              if  (X60QxX60Qh_2423) {
                                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_2422).d_00));
                                deallocFixed_0_sysvq0asl(destX60Qh_2422);}
                              ;}
                            ;
                            returnLabelX60Qh_2424: ;}}}
                      break;
                      case IL64(1):
                      {
                        eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_2420.tape_0);}
                      break;
                      case IL64(2):
                      {
                        eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(destX60Qh_2420.tally_0);}
                      break;}
                    returnLabelX60Qh_2421: ;}}
                deallocFixed_0_sysvq0asl(destX60Qh_2417);}
              ;}
            ;
            returnLabelX60Qh_2419: ;}}
        (*X60Qlhs_195) = X60Qtmp_196;
        {
          {
            eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(made_52.fld_1);
            returnLabelX60Qh_2426: ;}}}}
    break;
    case IL64(2):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 made_53;
        {
          TallyArray_0_talxns6pf1 aX60Qh_2427 = (*a_163).d_00.tally_0;
          TallyArray_0_talxns6pf1 probesX60Qh_2428 = (*probes_1).d_00.tally_0;
          {
            {
              {
                eQwasmovedQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1((&(*(&made_53)).fld_1));
                returnLabelX60Qh_2437: ;}}
            made_53.fld_0 = IL64(0);
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 X60QcanRaiseX60Qh_2431 = search_0_talxns6pf1(aX60Qh_2427, probesX60Qh_2428, right_1);
            if  (X60QcanRaiseX60Qh_2431.fld_0) {
              made_53.fld_0 = X60QcanRaiseX60Qh_2431.fld_0;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_2432 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              {
                {
                  eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(X60QcanRaiseX60Qh_2431.fld_1);
                  returnLabelX60Qh_2439: ;}}
              exc_0_sysvq0asl = X60QexitExcX60Qh_2432;
              goto returnLabelX60Qh_2435;}
            ;
            TallyArray_0_talxns6pf1* X60QlhsX60Qh_2433 = (&made_53.fld_1);
            eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1((*X60QlhsX60Qh_2433));
            (*X60QlhsX60Qh_2433) = X60QcanRaiseX60Qh_2431.fld_1;
            eQwasmovedQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1((&X60QcanRaiseX60Qh_2431.fld_1));
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_2434 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(X60QcanRaiseX60Qh_2431.fld_1);
                returnLabelX60Qh_2441: ;}}
            exc_0_sysvq0asl = X60QexitExcX60Qh_2434;
            returnLabelX60Qh_2435: ;}}
        if  (made_53.fld_0) {
          result_69.fld_0 = made_53.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_141 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(made_53.fld_1);
              returnLabelX60Qh_2443: ;}}
          exc_0_sysvq0asl = X60QexitExc_141;
          return result_69;}
        ;
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_198 = (&result_69.fld_1);
        TallyArray_0_talxns6pf1 X60Qtmp_200 = made_53.fld_1;
        eQwasmovedQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1((&made_53.fld_1));
        void* X60Qxc_77 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm));
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_199 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*)X60Qxc_77);
        if  (X60Qtmp_199 == NIM_NIL) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_142 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(made_53.fld_1);
              returnLabelX60Qh_2445: ;}}
          exc_0_sysvq0asl = X60QexitExc_142;
          return (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
            .fld_0 = IL64(8), .fld_1 = result_69.fld_1}
          ;}
        ;
        (*X60Qtmp_199) = (X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
          .r_00 = IL64(0), .d_00 = (Array_Obj_0_dis5o5k5u1){
            .bk_0 = IL64(2), .tally_0 = X60Qtmp_200}}
        ;
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2446 = (*X60Qlhs_198);
          {
            if  (destX60Qh_2446) {
              NB8 X60QxX60Qh_2447 = arcDec_0_sysvq0asl((&(*destX60Qh_2446).r_00));
              if  (X60QxX60Qh_2447) {
                {
                  Array_Obj_0_dis5o5k5u1 destX60Qh_2449 = (*destX60Qh_2446).d_00;
                  {
                    switch (destX60Qh_2449.bk_0){
                      case IL64(0):
                      {
                        {
                          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_2451 = destX60Qh_2449.cpu_0;
                          {
                            if  (destX60Qh_2451) {
                              NB8 X60QxX60Qh_2452 = arcDec_0_sysvq0asl((&(*destX60Qh_2451).r_00));
                              if  (X60QxX60Qh_2452) {
                                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_2451).d_00));
                                deallocFixed_0_sysvq0asl(destX60Qh_2451);}
                              ;}
                            ;
                            returnLabelX60Qh_2453: ;}}}
                      break;
                      case IL64(1):
                      {
                        eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_2449.tape_0);}
                      break;
                      case IL64(2):
                      {
                        eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(destX60Qh_2449.tally_0);}
                      break;}
                    returnLabelX60Qh_2450: ;}}
                deallocFixed_0_sysvq0asl(destX60Qh_2446);}
              ;}
            ;
            returnLabelX60Qh_2448: ;}}
        (*X60Qlhs_198) = X60Qtmp_199;
        {
          {
            eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(made_53.fld_1);
            returnLabelX60Qh_2455: ;}}}}
    break;}
  return result_69;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm matrixProductAt_0_dis5o5k5u1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_167, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* b_35){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_70;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2458 = (&(*(&result_70)).fld_1);
        {
          (*destX60Qh_2458) = NIM_NIL;
          returnLabelX60Qh_2459: ;}}
      returnLabelX60Qh_2457: ;}}
  result_70.fld_0 = IL64(0);
  switch ((*a_167).d_00.bk_0){
    case IL64(0):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 made_54;
        {
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* aX60Qh_2460 = (*a_167).d_00.cpu_0;
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* bX60Qh_2461 = (*b_35).d_00.cpu_0;
          {
            {
              {
                {
                  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_2470 = (&(*(&made_54)).fld_1);
                  {
                    (*destX60Qh_2470) = NIM_NIL;
                    returnLabelX60Qh_2471: ;}}
                returnLabelX60Qh_2469: ;}}
            made_54.fld_0 = IL64(0);
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 X60QcanRaiseX60Qh_2463 = matrixProduct_0_cpuy20tdr1(aX60Qh_2460, bX60Qh_2461);
            if  (X60QcanRaiseX60Qh_2463.fld_0) {
              made_54.fld_0 = X60QcanRaiseX60Qh_2463.fld_0;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_2464 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              {
                {
                  {
                    X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_2474 = X60QcanRaiseX60Qh_2463.fld_1;
                    {
                      if  (destX60Qh_2474) {
                        NB8 X60QxX60Qh_2475 = arcDec_0_sysvq0asl((&(*destX60Qh_2474).r_00));
                        if  (X60QxX60Qh_2475) {
                          eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_2474).d_00));
                          deallocFixed_0_sysvq0asl(destX60Qh_2474);}
                        ;}
                      ;
                      returnLabelX60Qh_2476: ;}}
                  returnLabelX60Qh_2473: ;}}
              exc_0_sysvq0asl = X60QexitExcX60Qh_2464;
              goto returnLabelX60Qh_2467;}
            ;
            X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60QlhsX60Qh_2465 = (&made_54.fld_1);
            {
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_2477 = (*X60QlhsX60Qh_2465);
              {
                if  (destX60Qh_2477) {
                  NB8 X60QxX60Qh_2478 = arcDec_0_sysvq0asl((&(*destX60Qh_2477).r_00));
                  if  (X60QxX60Qh_2478) {
                    eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_2477).d_00));
                    deallocFixed_0_sysvq0asl(destX60Qh_2477);}
                  ;}
                ;
                returnLabelX60Qh_2479: ;}}
            (*X60QlhsX60Qh_2465) = X60QcanRaiseX60Qh_2463.fld_1;
            {
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_2480 = (&X60QcanRaiseX60Qh_2463.fld_1);
              {
                (*destX60Qh_2480) = NIM_NIL;
                returnLabelX60Qh_2481: ;}}
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_2466 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                {
                  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_2484 = X60QcanRaiseX60Qh_2463.fld_1;
                  {
                    if  (destX60Qh_2484) {
                      NB8 X60QxX60Qh_2485 = arcDec_0_sysvq0asl((&(*destX60Qh_2484).r_00));
                      if  (X60QxX60Qh_2485) {
                        eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_2484).d_00));
                        deallocFixed_0_sysvq0asl(destX60Qh_2484);}
                      ;}
                    ;
                    returnLabelX60Qh_2486: ;}}
                returnLabelX60Qh_2483: ;}}
            exc_0_sysvq0asl = X60QexitExcX60Qh_2466;
            returnLabelX60Qh_2467: ;}}
        if  (made_54.fld_0) {
          result_70.fld_0 = made_54.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_143 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              {
                X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_2489 = made_54.fld_1;
                {
                  if  (destX60Qh_2489) {
                    NB8 X60QxX60Qh_2490 = arcDec_0_sysvq0asl((&(*destX60Qh_2489).r_00));
                    if  (X60QxX60Qh_2490) {
                      eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_2489).d_00));
                      deallocFixed_0_sysvq0asl(destX60Qh_2489);}
                    ;}
                  ;
                  returnLabelX60Qh_2491: ;}}
              returnLabelX60Qh_2488: ;}}
          exc_0_sysvq0asl = X60QexitExc_143;
          return result_70;}
        ;
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_201 = (&result_70.fld_1);
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60Qtmp_203 = made_54.fld_1;
        {
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_2492 = (&made_54.fld_1);
          {
            (*destX60Qh_2492) = NIM_NIL;
            returnLabelX60Qh_2493: ;}}
        void* X60Qxc_78 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm));
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_202 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*)X60Qxc_78);
        if  (X60Qtmp_202 == NIM_NIL) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_144 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              {
                X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_2496 = made_54.fld_1;
                {
                  if  (destX60Qh_2496) {
                    NB8 X60QxX60Qh_2497 = arcDec_0_sysvq0asl((&(*destX60Qh_2496).r_00));
                    if  (X60QxX60Qh_2497) {
                      eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_2496).d_00));
                      deallocFixed_0_sysvq0asl(destX60Qh_2496);}
                    ;}
                  ;
                  returnLabelX60Qh_2498: ;}}
              returnLabelX60Qh_2495: ;}}
          exc_0_sysvq0asl = X60QexitExc_144;
          return (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
            .fld_0 = IL64(8), .fld_1 = result_70.fld_1}
          ;}
        ;
        (*X60Qtmp_202) = (X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
          .r_00 = IL64(0), .d_00 = (Array_Obj_0_dis5o5k5u1){
            .bk_0 = IL64(0), .cpu_0 = X60Qtmp_203}}
        ;
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2499 = (*X60Qlhs_201);
          {
            if  (destX60Qh_2499) {
              NB8 X60QxX60Qh_2500 = arcDec_0_sysvq0asl((&(*destX60Qh_2499).r_00));
              if  (X60QxX60Qh_2500) {
                {
                  Array_Obj_0_dis5o5k5u1 destX60Qh_2502 = (*destX60Qh_2499).d_00;
                  {
                    switch (destX60Qh_2502.bk_0){
                      case IL64(0):
                      {
                        {
                          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_2504 = destX60Qh_2502.cpu_0;
                          {
                            if  (destX60Qh_2504) {
                              NB8 X60QxX60Qh_2505 = arcDec_0_sysvq0asl((&(*destX60Qh_2504).r_00));
                              if  (X60QxX60Qh_2505) {
                                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_2504).d_00));
                                deallocFixed_0_sysvq0asl(destX60Qh_2504);}
                              ;}
                            ;
                            returnLabelX60Qh_2506: ;}}}
                      break;
                      case IL64(1):
                      {
                        eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_2502.tape_0);}
                      break;
                      case IL64(2):
                      {
                        eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(destX60Qh_2502.tally_0);}
                      break;}
                    returnLabelX60Qh_2503: ;}}
                deallocFixed_0_sysvq0asl(destX60Qh_2499);}
              ;}
            ;
            returnLabelX60Qh_2501: ;}}
        (*X60Qlhs_201) = X60Qtmp_202;
        {
          {
            {
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_2509 = made_54.fld_1;
              {
                if  (destX60Qh_2509) {
                  NB8 X60QxX60Qh_2510 = arcDec_0_sysvq0asl((&(*destX60Qh_2509).r_00));
                  if  (X60QxX60Qh_2510) {
                    eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_2509).d_00));
                    deallocFixed_0_sysvq0asl(destX60Qh_2509);}
                  ;}
                ;
                returnLabelX60Qh_2511: ;}}
            returnLabelX60Qh_2508: ;}}}}
    break;
    case IL64(1):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 made_55;
        {
          TapeArray_0_tap0nnptj1 aX60Qh_2512 = (*a_167).d_00.tape_0;
          TapeArray_0_tap0nnptj1 bX60Qh_2513 = (*b_35).d_00.tape_0;
          {
            {
              {
                eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&(*(&made_55)).fld_1));
                returnLabelX60Qh_2521: ;}}
            made_55.fld_0 = IL64(0);
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 X60QcanRaiseX60Qh_2515 = matrixProduct_0_tap0nnptj1(aX60Qh_2512, bX60Qh_2513);
            if  (X60QcanRaiseX60Qh_2515.fld_0) {
              made_55.fld_0 = X60QcanRaiseX60Qh_2515.fld_0;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_2516 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              {
                {
                  eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60QcanRaiseX60Qh_2515.fld_1);
                  returnLabelX60Qh_2523: ;}}
              exc_0_sysvq0asl = X60QexitExcX60Qh_2516;
              goto returnLabelX60Qh_2519;}
            ;
            TapeArray_0_tap0nnptj1* X60QlhsX60Qh_2517 = (&made_55.fld_1);
            eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((*X60QlhsX60Qh_2517));
            (*X60QlhsX60Qh_2517) = X60QcanRaiseX60Qh_2515.fld_1;
            eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&X60QcanRaiseX60Qh_2515.fld_1));
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_2518 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60QcanRaiseX60Qh_2515.fld_1);
                returnLabelX60Qh_2525: ;}}
            exc_0_sysvq0asl = X60QexitExcX60Qh_2518;
            returnLabelX60Qh_2519: ;}}
        if  (made_55.fld_0) {
          result_70.fld_0 = made_55.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_145 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(made_55.fld_1);
              returnLabelX60Qh_2527: ;}}
          exc_0_sysvq0asl = X60QexitExc_145;
          return result_70;}
        ;
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_204 = (&result_70.fld_1);
        TapeArray_0_tap0nnptj1 X60Qtmp_206 = made_55.fld_1;
        eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&made_55.fld_1));
        void* X60Qxc_79 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm));
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_205 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*)X60Qxc_79);
        if  (X60Qtmp_205 == NIM_NIL) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_146 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(made_55.fld_1);
              returnLabelX60Qh_2529: ;}}
          exc_0_sysvq0asl = X60QexitExc_146;
          return (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
            .fld_0 = IL64(8), .fld_1 = result_70.fld_1}
          ;}
        ;
        (*X60Qtmp_205) = (X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
          .r_00 = IL64(0), .d_00 = (Array_Obj_0_dis5o5k5u1){
            .bk_0 = IL64(1), .tape_0 = X60Qtmp_206}}
        ;
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2530 = (*X60Qlhs_204);
          {
            if  (destX60Qh_2530) {
              NB8 X60QxX60Qh_2531 = arcDec_0_sysvq0asl((&(*destX60Qh_2530).r_00));
              if  (X60QxX60Qh_2531) {
                {
                  Array_Obj_0_dis5o5k5u1 destX60Qh_2533 = (*destX60Qh_2530).d_00;
                  {
                    switch (destX60Qh_2533.bk_0){
                      case IL64(0):
                      {
                        {
                          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_2535 = destX60Qh_2533.cpu_0;
                          {
                            if  (destX60Qh_2535) {
                              NB8 X60QxX60Qh_2536 = arcDec_0_sysvq0asl((&(*destX60Qh_2535).r_00));
                              if  (X60QxX60Qh_2536) {
                                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_2535).d_00));
                                deallocFixed_0_sysvq0asl(destX60Qh_2535);}
                              ;}
                            ;
                            returnLabelX60Qh_2537: ;}}}
                      break;
                      case IL64(1):
                      {
                        eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_2533.tape_0);}
                      break;
                      case IL64(2):
                      {
                        eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(destX60Qh_2533.tally_0);}
                      break;}
                    returnLabelX60Qh_2534: ;}}
                deallocFixed_0_sysvq0asl(destX60Qh_2530);}
              ;}
            ;
            returnLabelX60Qh_2532: ;}}
        (*X60Qlhs_204) = X60Qtmp_205;
        {
          {
            eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(made_55.fld_1);
            returnLabelX60Qh_2539: ;}}}}
    break;
    case IL64(2):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 made_56;
        {
          TallyArray_0_talxns6pf1 aX60Qh_2540 = (*a_167).d_00.tally_0;
          TallyArray_0_talxns6pf1 bX60Qh_2541 = (*b_35).d_00.tally_0;
          {
            {
              {
                eQwasmovedQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1((&(*(&made_56)).fld_1));
                returnLabelX60Qh_2549: ;}}
            made_56.fld_0 = IL64(0);
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 X60QcanRaiseX60Qh_2543 = matrixProduct_0_talxns6pf1(aX60Qh_2540, bX60Qh_2541);
            if  (X60QcanRaiseX60Qh_2543.fld_0) {
              made_56.fld_0 = X60QcanRaiseX60Qh_2543.fld_0;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_2544 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              {
                {
                  eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(X60QcanRaiseX60Qh_2543.fld_1);
                  returnLabelX60Qh_2551: ;}}
              exc_0_sysvq0asl = X60QexitExcX60Qh_2544;
              goto returnLabelX60Qh_2547;}
            ;
            TallyArray_0_talxns6pf1* X60QlhsX60Qh_2545 = (&made_56.fld_1);
            eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1((*X60QlhsX60Qh_2545));
            (*X60QlhsX60Qh_2545) = X60QcanRaiseX60Qh_2543.fld_1;
            eQwasmovedQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1((&X60QcanRaiseX60Qh_2543.fld_1));
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_2546 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(X60QcanRaiseX60Qh_2543.fld_1);
                returnLabelX60Qh_2553: ;}}
            exc_0_sysvq0asl = X60QexitExcX60Qh_2546;
            returnLabelX60Qh_2547: ;}}
        if  (made_56.fld_0) {
          result_70.fld_0 = made_56.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_147 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(made_56.fld_1);
              returnLabelX60Qh_2555: ;}}
          exc_0_sysvq0asl = X60QexitExc_147;
          return result_70;}
        ;
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_207 = (&result_70.fld_1);
        TallyArray_0_talxns6pf1 X60Qtmp_209 = made_56.fld_1;
        eQwasmovedQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1((&made_56.fld_1));
        void* X60Qxc_80 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm));
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_208 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*)X60Qxc_80);
        if  (X60Qtmp_208 == NIM_NIL) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_148 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(made_56.fld_1);
              returnLabelX60Qh_2557: ;}}
          exc_0_sysvq0asl = X60QexitExc_148;
          return (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
            .fld_0 = IL64(8), .fld_1 = result_70.fld_1}
          ;}
        ;
        (*X60Qtmp_208) = (X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
          .r_00 = IL64(0), .d_00 = (Array_Obj_0_dis5o5k5u1){
            .bk_0 = IL64(2), .tally_0 = X60Qtmp_209}}
        ;
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2558 = (*X60Qlhs_207);
          {
            if  (destX60Qh_2558) {
              NB8 X60QxX60Qh_2559 = arcDec_0_sysvq0asl((&(*destX60Qh_2558).r_00));
              if  (X60QxX60Qh_2559) {
                {
                  Array_Obj_0_dis5o5k5u1 destX60Qh_2561 = (*destX60Qh_2558).d_00;
                  {
                    switch (destX60Qh_2561.bk_0){
                      case IL64(0):
                      {
                        {
                          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_2563 = destX60Qh_2561.cpu_0;
                          {
                            if  (destX60Qh_2563) {
                              NB8 X60QxX60Qh_2564 = arcDec_0_sysvq0asl((&(*destX60Qh_2563).r_00));
                              if  (X60QxX60Qh_2564) {
                                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_2563).d_00));
                                deallocFixed_0_sysvq0asl(destX60Qh_2563);}
                              ;}
                            ;
                            returnLabelX60Qh_2565: ;}}}
                      break;
                      case IL64(1):
                      {
                        eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_2561.tape_0);}
                      break;
                      case IL64(2):
                      {
                        eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(destX60Qh_2561.tally_0);}
                      break;}
                    returnLabelX60Qh_2562: ;}}
                deallocFixed_0_sysvq0asl(destX60Qh_2558);}
              ;}
            ;
            returnLabelX60Qh_2560: ;}}
        (*X60Qlhs_207) = X60Qtmp_208;
        {
          {
            eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(made_56.fld_1);
            returnLabelX60Qh_2567: ;}}}}
    break;}
  return result_70;}
ErrorCode_0_sysvq0asl writeWhereAt_0_dis5o5k5u1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_171, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* mask_1, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* b_39){
  switch ((*a_171).d_00.bk_0){
    case IL64(0):
    {
      {
        ErrorCode_0_sysvq0asl X60QcanRaise_0;
        {
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** aX60Qh_2568 = (&(*a_171).d_00.cpu_0);
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* maskX60Qh_2569 = (*mask_1).d_00.cpu_0;
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* bX60Qh_2570 = (*b_39).d_00.cpu_0;
          {
            ErrorCode_0_sysvq0asl X60QcanRaiseX60Qh_2571 = writeWhere_0_cpuy20tdr1(aX60Qh_2568, maskX60Qh_2569, bX60Qh_2570);
            if  (X60QcanRaiseX60Qh_2571) {
              X60QcanRaise_0 = X60QcanRaiseX60Qh_2571;
              goto returnLabelX60Qh_2572;}
            ;
            X60QcanRaise_0 = IL64(0);
            returnLabelX60Qh_2572: ;}}
        if  (X60QcanRaise_0) {
          return X60QcanRaise_0;}
        ;}}
    break;
    case IL64(1):
    {
      {
        ErrorCode_0_sysvq0asl X60QcanRaise_1;
        {
          TapeArray_0_tap0nnptj1* aX60Qh_2573 = (&(*a_171).d_00.tape_0);
          TapeArray_0_tap0nnptj1 maskX60Qh_2574 = (*mask_1).d_00.tape_0;
          TapeArray_0_tap0nnptj1 bX60Qh_2575 = (*b_39).d_00.tape_0;
          {
            ErrorCode_0_sysvq0asl X60QcanRaiseX60Qh_2576 = writeWhere_0_tap0nnptj1(aX60Qh_2573, maskX60Qh_2574, bX60Qh_2575);
            if  (X60QcanRaiseX60Qh_2576) {
              X60QcanRaise_1 = X60QcanRaiseX60Qh_2576;
              goto returnLabelX60Qh_2577;}
            ;
            X60QcanRaise_1 = IL64(0);
            returnLabelX60Qh_2577: ;}}
        if  (X60QcanRaise_1) {
          return X60QcanRaise_1;}
        ;}}
    break;
    case IL64(2):
    {
      {
        ErrorCode_0_sysvq0asl X60QcanRaise_2;
        {
          TallyArray_0_talxns6pf1* aX60Qh_2578 = (&(*a_171).d_00.tally_0);
          TallyArray_0_talxns6pf1 maskX60Qh_2579 = (*mask_1).d_00.tally_0;
          TallyArray_0_talxns6pf1 bX60Qh_2580 = (*b_39).d_00.tally_0;
          {
            ErrorCode_0_sysvq0asl X60QcanRaiseX60Qh_2581 = writeWhere_0_talxns6pf1(aX60Qh_2578, maskX60Qh_2579, bX60Qh_2580);
            if  (X60QcanRaiseX60Qh_2581) {
              X60QcanRaise_2 = X60QcanRaiseX60Qh_2581;
              goto returnLabelX60Qh_2582;}
            ;
            X60QcanRaise_2 = IL64(0);
            returnLabelX60Qh_2582: ;}}
        if  (X60QcanRaise_2) {
          return X60QcanRaise_2;}
        ;}}
    break;}
  return IL64(0);}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm binaryOverAt_0_dis5o5k5u1(BinaryOp_0_opsouyxpu op_22, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_175, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* b_43, NB8 first_1, NB8 second_1){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_71;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2585 = (&(*(&result_71)).fld_1);
        {
          (*destX60Qh_2585) = NIM_NIL;
          returnLabelX60Qh_2586: ;}}
      returnLabelX60Qh_2584: ;}}
  result_71.fld_0 = IL64(0);
  switch ((*a_175).d_00.bk_0){
    case IL64(0):
    {
      {
        Place_0_opsouyxpu place_1 = IL64(0);
        NB8 X60Qx_20;
        if  (first_1) {
          {
            NB8 X60Qx_21;
            {
              {
                X60Qx_21 = ((*((NI64*)a_175)) == IL64(0));
                returnLabelX60Qh_2589: ;}}
            X60Qx_20 = X60Qx_21;}}
        else {
          {
            X60Qx_20 = NIM_FALSE;}}
        ;
        NB8 X60Qx_22;
        if  (second_1) {
          {
            NB8 X60Qx_23;
            {
              {
                X60Qx_23 = ((*((NI64*)b_43)) == IL64(0));
                returnLabelX60Qh_2592: ;}}
            X60Qx_22 = X60Qx_23;}}
        else {
          {
            X60Qx_22 = NIM_FALSE;}}
        ;
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 own_6;
        {
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* aX60Qh_2594 = (*a_175).d_00.cpu_0;
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* bX60Qh_2595 = (*b_43).d_00.cpu_0;
          {
            {
              {
                {
                  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_2607 = (&(*(&own_6)).fld_1);
                  {
                    (*destX60Qh_2607) = NIM_NIL;
                    returnLabelX60Qh_2608: ;}}
                returnLabelX60Qh_2606: ;}}
            own_6.fld_0 = IL64(0);
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 X60QcanRaiseX60Qh_2600 = binaryOver_0_cpuy20tdr1(op_22, aX60Qh_2594, bX60Qh_2595, X60Qx_20, X60Qx_22, (&place_1));
            if  (X60QcanRaiseX60Qh_2600.fld_0) {
              own_6.fld_0 = X60QcanRaiseX60Qh_2600.fld_0;
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_2601 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              {
                {
                  {
                    X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_2611 = X60QcanRaiseX60Qh_2600.fld_1;
                    {
                      if  (destX60Qh_2611) {
                        NB8 X60QxX60Qh_2612 = arcDec_0_sysvq0asl((&(*destX60Qh_2611).r_00));
                        if  (X60QxX60Qh_2612) {
                          eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_2611).d_00));
                          deallocFixed_0_sysvq0asl(destX60Qh_2611);}
                        ;}
                      ;
                      returnLabelX60Qh_2613: ;}}
                  returnLabelX60Qh_2610: ;}}
              exc_0_sysvq0asl = X60QexitExcX60Qh_2601;
              goto returnLabelX60Qh_2604;}
            ;
            X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60QlhsX60Qh_2602 = (&own_6.fld_1);
            {
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_2614 = (*X60QlhsX60Qh_2602);
              {
                if  (destX60Qh_2614) {
                  NB8 X60QxX60Qh_2615 = arcDec_0_sysvq0asl((&(*destX60Qh_2614).r_00));
                  if  (X60QxX60Qh_2615) {
                    eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_2614).d_00));
                    deallocFixed_0_sysvq0asl(destX60Qh_2614);}
                  ;}
                ;
                returnLabelX60Qh_2616: ;}}
            (*X60QlhsX60Qh_2602) = X60QcanRaiseX60Qh_2600.fld_1;
            {
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_2617 = (&X60QcanRaiseX60Qh_2600.fld_1);
              {
                (*destX60Qh_2617) = NIM_NIL;
                returnLabelX60Qh_2618: ;}}
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_2603 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            {
              {
                {
                  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_2621 = X60QcanRaiseX60Qh_2600.fld_1;
                  {
                    if  (destX60Qh_2621) {
                      NB8 X60QxX60Qh_2622 = arcDec_0_sysvq0asl((&(*destX60Qh_2621).r_00));
                      if  (X60QxX60Qh_2622) {
                        eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_2621).d_00));
                        deallocFixed_0_sysvq0asl(destX60Qh_2621);}
                      ;}
                    ;
                    returnLabelX60Qh_2623: ;}}
                returnLabelX60Qh_2620: ;}}
            exc_0_sysvq0asl = X60QexitExcX60Qh_2603;
            returnLabelX60Qh_2604: ;}}
        if  (own_6.fld_0) {
          result_71.fld_0 = own_6.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_149 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              {
                X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_2626 = own_6.fld_1;
                {
                  if  (destX60Qh_2626) {
                    NB8 X60QxX60Qh_2627 = arcDec_0_sysvq0asl((&(*destX60Qh_2626).r_00));
                    if  (X60QxX60Qh_2627) {
                      eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_2626).d_00));
                      deallocFixed_0_sysvq0asl(destX60Qh_2626);}
                    ;}
                  ;
                  returnLabelX60Qh_2628: ;}}
              returnLabelX60Qh_2625: ;}}
          exc_0_sysvq0asl = X60QexitExc_149;
          return result_71;}
        ;
        switch (place_1){
          case IL64(0):
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_210 = (&result_71.fld_1);
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60Qtmp_212 = own_6.fld_1;
              {
                X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_2629 = (&own_6.fld_1);
                {
                  (*destX60Qh_2629) = NIM_NIL;
                  returnLabelX60Qh_2630: ;}}
              void* X60Qxc_81 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm));
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_211 = ((X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm*)X60Qxc_81);
              if  (X60Qtmp_211 == NIM_NIL) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_150 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                {
                  {
                    {
                      X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_2633 = own_6.fld_1;
                      {
                        if  (destX60Qh_2633) {
                          NB8 X60QxX60Qh_2634 = arcDec_0_sysvq0asl((&(*destX60Qh_2633).r_00));
                          if  (X60QxX60Qh_2634) {
                            eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_2633).d_00));
                            deallocFixed_0_sysvq0asl(destX60Qh_2633);}
                          ;}
                        ;
                        returnLabelX60Qh_2635: ;}}
                    returnLabelX60Qh_2632: ;}}
                exc_0_sysvq0asl = X60QexitExc_150;
                return (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
                  .fld_0 = IL64(8), .fld_1 = result_71.fld_1}
                ;}
              ;
              (*X60Qtmp_211) = (X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm){
                .r_00 = IL64(0), .d_00 = (Array_Obj_0_dis5o5k5u1){
                  .bk_0 = IL64(0), .cpu_0 = X60Qtmp_212}}
              ;
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2636 = (*X60Qlhs_210);
                {
                  if  (destX60Qh_2636) {
                    NB8 X60QxX60Qh_2637 = arcDec_0_sysvq0asl((&(*destX60Qh_2636).r_00));
                    if  (X60QxX60Qh_2637) {
                      {
                        Array_Obj_0_dis5o5k5u1 destX60Qh_2639 = (*destX60Qh_2636).d_00;
                        {
                          switch (destX60Qh_2639.bk_0){
                            case IL64(0):
                            {
                              {
                                X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_2641 = destX60Qh_2639.cpu_0;
                                {
                                  if  (destX60Qh_2641) {
                                    NB8 X60QxX60Qh_2642 = arcDec_0_sysvq0asl((&(*destX60Qh_2641).r_00));
                                    if  (X60QxX60Qh_2642) {
                                      eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_2641).d_00));
                                      deallocFixed_0_sysvq0asl(destX60Qh_2641);}
                                    ;}
                                  ;
                                  returnLabelX60Qh_2643: ;}}}
                            break;
                            case IL64(1):
                            {
                              eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_2639.tape_0);}
                            break;
                            case IL64(2):
                            {
                              eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(destX60Qh_2639.tally_0);}
                            break;}
                          returnLabelX60Qh_2640: ;}}
                      deallocFixed_0_sysvq0asl(destX60Qh_2636);}
                    ;}
                  ;
                  returnLabelX60Qh_2638: ;}}
              (*X60Qlhs_210) = X60Qtmp_211;}}
          break;
          case IL64(1):
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_213 = (&result_71.fld_1);
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2644 = (*X60Qlhs_213);
                {
                  if  (destX60Qh_2644) {
                    NB8 X60QxX60Qh_2645 = arcDec_0_sysvq0asl((&(*destX60Qh_2644).r_00));
                    if  (X60QxX60Qh_2645) {
                      {
                        Array_Obj_0_dis5o5k5u1 destX60Qh_2647 = (*destX60Qh_2644).d_00;
                        {
                          switch (destX60Qh_2647.bk_0){
                            case IL64(0):
                            {
                              {
                                X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_2649 = destX60Qh_2647.cpu_0;
                                {
                                  if  (destX60Qh_2649) {
                                    NB8 X60QxX60Qh_2650 = arcDec_0_sysvq0asl((&(*destX60Qh_2649).r_00));
                                    if  (X60QxX60Qh_2650) {
                                      eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_2649).d_00));
                                      deallocFixed_0_sysvq0asl(destX60Qh_2649);}
                                    ;}
                                  ;
                                  returnLabelX60Qh_2651: ;}}}
                            break;
                            case IL64(1):
                            {
                              eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_2647.tape_0);}
                            break;
                            case IL64(2):
                            {
                              eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(destX60Qh_2647.tally_0);}
                            break;}
                          returnLabelX60Qh_2648: ;}}
                      deallocFixed_0_sysvq0asl(destX60Qh_2644);}
                    ;}
                  ;
                  returnLabelX60Qh_2646: ;}}
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_82;
              {
                {
                  if  (a_175) {
                    arcInc_0_sysvq0asl((&(*a_175).r_00));}
                  ;
                  X60Qxc_82 = a_175;
                  returnLabelX60Qh_2654: ;}}
              (*X60Qlhs_213) = X60Qxc_82;}}
          break;
          case IL64(2):
          {
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_214 = (&result_71.fld_1);
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2655 = (*X60Qlhs_214);
                {
                  if  (destX60Qh_2655) {
                    NB8 X60QxX60Qh_2656 = arcDec_0_sysvq0asl((&(*destX60Qh_2655).r_00));
                    if  (X60QxX60Qh_2656) {
                      {
                        Array_Obj_0_dis5o5k5u1 destX60Qh_2658 = (*destX60Qh_2655).d_00;
                        {
                          switch (destX60Qh_2658.bk_0){
                            case IL64(0):
                            {
                              {
                                X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_2660 = destX60Qh_2658.cpu_0;
                                {
                                  if  (destX60Qh_2660) {
                                    NB8 X60QxX60Qh_2661 = arcDec_0_sysvq0asl((&(*destX60Qh_2660).r_00));
                                    if  (X60QxX60Qh_2661) {
                                      eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_2660).d_00));
                                      deallocFixed_0_sysvq0asl(destX60Qh_2660);}
                                    ;}
                                  ;
                                  returnLabelX60Qh_2662: ;}}}
                            break;
                            case IL64(1):
                            {
                              eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_2658.tape_0);}
                            break;
                            case IL64(2):
                            {
                              eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(destX60Qh_2658.tally_0);}
                            break;}
                          returnLabelX60Qh_2659: ;}}
                      deallocFixed_0_sysvq0asl(destX60Qh_2655);}
                    ;}
                  ;
                  returnLabelX60Qh_2657: ;}}
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_83;
              {
                {
                  if  (b_43) {
                    arcInc_0_sysvq0asl((&(*b_43).r_00));}
                  ;
                  X60Qxc_83 = b_43;
                  returnLabelX60Qh_2665: ;}}
              (*X60Qlhs_214) = X60Qxc_83;}}
          break;}
        {
          {
            {
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_2668 = own_6.fld_1;
              {
                if  (destX60Qh_2668) {
                  NB8 X60QxX60Qh_2669 = arcDec_0_sysvq0asl((&(*destX60Qh_2668).r_00));
                  if  (X60QxX60Qh_2669) {
                    eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_2668).d_00));
                    deallocFixed_0_sysvq0asl(destX60Qh_2668);}
                  ;}
                ;
                returnLabelX60Qh_2670: ;}}
            returnLabelX60Qh_2667: ;}}}}
    break;
    case IL64(1):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = binaryAt_0_dis5o5k5u1(op_22, a_175, b_43);
        if  (X60QcanRaise_0.fld_0) {
          result_71.fld_0 = X60QcanRaise_0.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_151 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              {
                X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2673 = X60QcanRaise_0.fld_1;
                {
                  if  (destX60Qh_2673) {
                    NB8 X60QxX60Qh_2674 = arcDec_0_sysvq0asl((&(*destX60Qh_2673).r_00));
                    if  (X60QxX60Qh_2674) {
                      {
                        Array_Obj_0_dis5o5k5u1 destX60Qh_2676 = (*destX60Qh_2673).d_00;
                        {
                          switch (destX60Qh_2676.bk_0){
                            case IL64(0):
                            {
                              {
                                X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_2678 = destX60Qh_2676.cpu_0;
                                {
                                  if  (destX60Qh_2678) {
                                    NB8 X60QxX60Qh_2679 = arcDec_0_sysvq0asl((&(*destX60Qh_2678).r_00));
                                    if  (X60QxX60Qh_2679) {
                                      eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_2678).d_00));
                                      deallocFixed_0_sysvq0asl(destX60Qh_2678);}
                                    ;}
                                  ;
                                  returnLabelX60Qh_2680: ;}}}
                            break;
                            case IL64(1):
                            {
                              eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_2676.tape_0);}
                            break;
                            case IL64(2):
                            {
                              eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(destX60Qh_2676.tally_0);}
                            break;}
                          returnLabelX60Qh_2677: ;}}
                      deallocFixed_0_sysvq0asl(destX60Qh_2673);}
                    ;}
                  ;
                  returnLabelX60Qh_2675: ;}}
              returnLabelX60Qh_2672: ;}}
          exc_0_sysvq0asl = X60QexitExc_151;
          return result_71;}
        ;
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_215 = (&result_71.fld_1);
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2681 = (*X60Qlhs_215);
          {
            if  (destX60Qh_2681) {
              NB8 X60QxX60Qh_2682 = arcDec_0_sysvq0asl((&(*destX60Qh_2681).r_00));
              if  (X60QxX60Qh_2682) {
                {
                  Array_Obj_0_dis5o5k5u1 destX60Qh_2684 = (*destX60Qh_2681).d_00;
                  {
                    switch (destX60Qh_2684.bk_0){
                      case IL64(0):
                      {
                        {
                          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_2686 = destX60Qh_2684.cpu_0;
                          {
                            if  (destX60Qh_2686) {
                              NB8 X60QxX60Qh_2687 = arcDec_0_sysvq0asl((&(*destX60Qh_2686).r_00));
                              if  (X60QxX60Qh_2687) {
                                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_2686).d_00));
                                deallocFixed_0_sysvq0asl(destX60Qh_2686);}
                              ;}
                            ;
                            returnLabelX60Qh_2688: ;}}}
                      break;
                      case IL64(1):
                      {
                        eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_2684.tape_0);}
                      break;
                      case IL64(2):
                      {
                        eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(destX60Qh_2684.tally_0);}
                      break;}
                    returnLabelX60Qh_2685: ;}}
                deallocFixed_0_sysvq0asl(destX60Qh_2681);}
              ;}
            ;
            returnLabelX60Qh_2683: ;}}
        (*X60Qlhs_215) = X60QcanRaise_0.fld_1;
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2689 = (&X60QcanRaise_0.fld_1);
          {
            (*destX60Qh_2689) = NIM_NIL;
            returnLabelX60Qh_2690: ;}}
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1(X60QcanRaise_0);}}
    break;
    case IL64(2):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = binaryAt_0_dis5o5k5u1(op_22, a_175, b_43);
        if  (X60QcanRaise_1.fld_0) {
          result_71.fld_0 = X60QcanRaise_1.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_152 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1(X60QcanRaise_1);
          exc_0_sysvq0asl = X60QexitExc_152;
          return result_71;}
        ;
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_216 = (&result_71.fld_1);
        eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*X60Qlhs_216));
        (*X60Qlhs_216) = X60QcanRaise_1.fld_1;
        eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((&X60QcanRaise_1.fld_1));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1(X60QcanRaise_1);}}
    break;}
  return result_71;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22 updateAt_0_dis5o5k5u1(BinaryOp_0_opsouyxpu op_24, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_177, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* b_45){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22 result_72;
  result_72.fld_0 = IL64(0);
  switch ((*a_177).d_00.bk_0){
    case IL64(0):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22 X60QcanRaise_0;
        {
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** aX60Qh_2692 = (&(*a_177).d_00.cpu_0);
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* bX60Qh_2693 = (*b_45).d_00.cpu_0;
          {
            X60QcanRaise_0.fld_0 = IL64(0);
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAbool_ask8eew22 X60QcanRaiseX60Qh_2695 = update_0_cpuy20tdr1(op_24, aX60Qh_2692, bX60Qh_2693);
            if  (X60QcanRaiseX60Qh_2695.fld_0) {
              X60QcanRaise_0.fld_0 = X60QcanRaiseX60Qh_2695.fld_0;
              goto returnLabelX60Qh_2696;}
            ;
            X60QcanRaise_0.fld_1 = X60QcanRaiseX60Qh_2695.fld_1;
            returnLabelX60Qh_2696: ;}}
        if  (X60QcanRaise_0.fld_0) {
          result_72.fld_0 = X60QcanRaise_0.fld_0;
          return result_72;}
        ;
        result_72.fld_1 = X60QcanRaise_0.fld_1;}}
    break;
    case IL64(1):
    {
      {
        result_72.fld_1 = NIM_FALSE;}}
    break;
    case IL64(2):
    {
      {
        result_72.fld_1 = NIM_FALSE;}}
    break;}
  return result_72;}
ErrorCode_0_sysvq0asl loadOn_0_Iuy8u2v_dis5o5k5u1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** a_185, Values_0_val65rcmq1* v_5){
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = load_0_cpuy20tdr1(a_185, (&(*v_5)));
  if  (X60QcanRaise_0) {
    return X60QcanRaise_0;}
  ;
  return IL64(0);}
ErrorCode_0_sysvq0asl loadOn_0_Is5n8mr_dis5o5k5u1(TapeArray_0_tap0nnptj1* a_186, Values_0_val65rcmq1* v_6){
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = load_0_tap0nnptj1(a_186, (&(*v_6)));
  if  (X60QcanRaise_0) {
    return X60QcanRaise_0;}
  ;
  return IL64(0);}
ErrorCode_0_sysvq0asl loadOn_0_I5h3k9b1_dis5o5k5u1(TallyArray_0_talxns6pf1* a_187, Values_0_val65rcmq1* v_7){
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = load_0_talxns6pf1(a_187, (&(*v_7)));
  if  (X60QcanRaise_0) {
    return X60QcanRaise_0;}
  ;
  return IL64(0);}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm valuesOn_0_Is2ial_dis5o5k5u1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_188){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm result_79;
  {
    {
      eQwasmovedQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&result_79)).fld_1));
      returnLabelX60Qh_2704: ;}}
  result_79.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm X60QcanRaise_0 = values_1_cpuy20tdr1(a_188);
  if  (X60QcanRaise_0.fld_0) {
    result_79.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_153 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&X60QcanRaise_0)).fld_1));
        returnLabelX60Qh_2706: ;}}
    exc_0_sysvq0asl = X60QexitExc_153;
    return result_79;}
  ;
  Values_0_val65rcmq1* X60Qlhs_217 = (&result_79.fld_1);
  eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*X60Qlhs_217)));
  (*X60Qlhs_217) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_154 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&X60QcanRaise_0)).fld_1));
      returnLabelX60Qh_2708: ;}}
  exc_0_sysvq0asl = X60QexitExc_154;
  return result_79;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm valuesOn_0_Iyaurw01_dis5o5k5u1(TapeArray_0_tap0nnptj1 a_189){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm result_80;
  {
    {
      eQwasmovedQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&result_80)).fld_1));
      returnLabelX60Qh_2710: ;}}
  result_80.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm X60QcanRaise_0 = values_1_tap0nnptj1(a_189);
  if  (X60QcanRaise_0.fld_0) {
    result_80.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_155 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&X60QcanRaise_0)).fld_1));
        returnLabelX60Qh_2712: ;}}
    exc_0_sysvq0asl = X60QexitExc_155;
    return result_80;}
  ;
  Values_0_val65rcmq1* X60Qlhs_218 = (&result_80.fld_1);
  eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*X60Qlhs_218)));
  (*X60Qlhs_218) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_156 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&X60QcanRaise_0)).fld_1));
      returnLabelX60Qh_2714: ;}}
  exc_0_sysvq0asl = X60QexitExc_156;
  return result_80;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm valuesOn_0_Ig8an4i_dis5o5k5u1(TallyArray_0_talxns6pf1 a_190){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm result_81;
  {
    {
      eQwasmovedQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&result_81)).fld_1));
      returnLabelX60Qh_2716: ;}}
  result_81.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm X60QcanRaise_0 = values_1_talxns6pf1(a_190);
  if  (X60QcanRaise_0.fld_0) {
    result_81.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_157 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&X60QcanRaise_0)).fld_1));
        returnLabelX60Qh_2718: ;}}
    exc_0_sysvq0asl = X60QexitExc_157;
    return result_81;}
  ;
  Values_0_val65rcmq1* X60Qlhs_219 = (&result_81.fld_1);
  eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*X60Qlhs_219)));
  (*X60Qlhs_219) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_158 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&X60QcanRaise_0)).fld_1));
      returnLabelX60Qh_2720: ;}}
  exc_0_sysvq0asl = X60QexitExc_158;
  return result_81;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 binaryOn_0_I449q1_dis5o5k5u1(BinaryOp_0_opsouyxpu op_29, X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_200, X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* b_47){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 result_88;
  {
    {
      {
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_2785 = (&(*(&result_88)).fld_1);
        {
          (*destX60Qh_2785) = NIM_NIL;
          returnLabelX60Qh_2786: ;}}
      returnLabelX60Qh_2784: ;}}
  result_88.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 X60QcanRaise_0 = binary_0_cpuy20tdr1(op_29, a_200, b_47);
  if  (X60QcanRaise_0.fld_0) {
    result_88.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_171 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_2789 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_2789) {
              NB8 X60QxX60Qh_2790 = arcDec_0_sysvq0asl((&(*destX60Qh_2789).r_00));
              if  (X60QxX60Qh_2790) {
                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_2789).d_00));
                deallocFixed_0_sysvq0asl(destX60Qh_2789);}
              ;}
            ;
            returnLabelX60Qh_2791: ;}}
        returnLabelX60Qh_2788: ;}}
    exc_0_sysvq0asl = X60QexitExc_171;
    return result_88;}
  ;
  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60Qlhs_226 = (&result_88.fld_1);
  {
    X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_2792 = (*X60Qlhs_226);
    {
      if  (destX60Qh_2792) {
        NB8 X60QxX60Qh_2793 = arcDec_0_sysvq0asl((&(*destX60Qh_2792).r_00));
        if  (X60QxX60Qh_2793) {
          eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_2792).d_00));
          deallocFixed_0_sysvq0asl(destX60Qh_2792);}
        ;}
      ;
      returnLabelX60Qh_2794: ;}}
  (*X60Qlhs_226) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_2795 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_2795) = NIM_NIL;
      returnLabelX60Qh_2796: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_172 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_2799 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_2799) {
            NB8 X60QxX60Qh_2800 = arcDec_0_sysvq0asl((&(*destX60Qh_2799).r_00));
            if  (X60QxX60Qh_2800) {
              eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_2799).d_00));
              deallocFixed_0_sysvq0asl(destX60Qh_2799);}
            ;}
          ;
          returnLabelX60Qh_2801: ;}}
      returnLabelX60Qh_2798: ;}}
  exc_0_sysvq0asl = X60QexitExc_172;
  return result_88;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 binaryOn_0_I7bo8qw1_dis5o5k5u1(BinaryOp_0_opsouyxpu op_30, TapeArray_0_tap0nnptj1 a_201, TapeArray_0_tap0nnptj1 b_48){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 result_89;
  {
    {
      eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&(*(&result_89)).fld_1));
      returnLabelX60Qh_2803: ;}}
  result_89.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 X60QcanRaise_0 = binary_0_tap0nnptj1(op_30, a_201, b_48);
  if  (X60QcanRaise_0.fld_0) {
    result_89.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_173 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60QcanRaise_0.fld_1);
        returnLabelX60Qh_2805: ;}}
    exc_0_sysvq0asl = X60QexitExc_173;
    return result_89;}
  ;
  TapeArray_0_tap0nnptj1* X60Qlhs_227 = (&result_89.fld_1);
  eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((*X60Qlhs_227));
  (*X60Qlhs_227) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_174 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60QcanRaise_0.fld_1);
      returnLabelX60Qh_2807: ;}}
  exc_0_sysvq0asl = X60QexitExc_174;
  return result_89;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 binaryOn_0_I2d2cqn1_dis5o5k5u1(BinaryOp_0_opsouyxpu op_31, TallyArray_0_talxns6pf1 a_202, TallyArray_0_talxns6pf1 b_49){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 result_90;
  {
    {
      eQwasmovedQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1((&(*(&result_90)).fld_1));
      returnLabelX60Qh_2809: ;}}
  result_90.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 X60QcanRaise_0 = binary_0_talxns6pf1(op_31, a_202, b_49);
  if  (X60QcanRaise_0.fld_0) {
    result_90.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_175 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(X60QcanRaise_0.fld_1);
        returnLabelX60Qh_2811: ;}}
    exc_0_sysvq0asl = X60QexitExc_175;
    return result_90;}
  ;
  TallyArray_0_talxns6pf1* X60Qlhs_228 = (&result_90.fld_1);
  eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1((*X60Qlhs_228));
  (*X60Qlhs_228) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_176 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(X60QcanRaise_0.fld_1);
      returnLabelX60Qh_2813: ;}}
  exc_0_sysvq0asl = X60QexitExc_176;
  return result_90;}
static inline X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** getQ_11_IbvctcsX60Qbody_0_dis5o5k5u1(openArray_0_Ilo3aqy1_ans73xenm xX60Qb_3, NI64 idxX60Qb_1){
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** result_137;
  result_137 = (&xX60Qb_3.a_0[idxX60Qb_1]);
  return result_137;}
static inline void add_0_Ic8rmeh_dis5o5k5u1(seq_0_Ivxj9fw_bufycwoyy1* s_19, X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* elem_3){
  NB8 LENGC_OVF_ = NIM_FALSE;
  NB8 fenced_0;
  {
    {
      fenced_0 = NIM_FALSE;
      returnLabelX60Qh_3198: ;}}
  NI64 L_0 = (*s_19).len_0;
  {
    NI64 X60Qx_32;
    {
      seq_0_Ivxj9fw_bufycwoyy1 sX60Qh_3199 = (*s_19);
      {
        if  ((!(sX60Qh_3199.data_0 == NIM_NIL))) {
          {
            NI64 X60QxX60Qh_3202 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_3199.data_0)));
            X60Qx_32 = X60QxX60Qh_3202;}}
        else {
          {
            X60Qx_32 = IL64(0);}}
        ;
        returnLabelX60Qh_3203: ;}}
    if  ((!(X60Qx_32 < ((NI64)(((NI64)(L_0 * sizeof(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1*))) + sizeof(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1*)))))) {
      goto X60QL_31;}
    ;
    {
      NB8 X60Qx_33;
      {
        {
          NI64 X60QxX60Qh_3207;
          {
            seq_0_Ivxj9fw_bufycwoyy1 sX60Qh_3214 = (*s_19);
            {
              if  ((!(sX60Qh_3214.data_0 == NIM_NIL))) {
                {
                  NI64 X60QxX60Qh_3217 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_3214.data_0)));
                  X60QxX60Qh_3207 = X60QxX60Qh_3217;}}
              else {
                {
                  X60QxX60Qh_3207 = IL64(0);}}
              ;
              returnLabelX60Qh_3218: ;}}
          NI64 oldCapX60Qh_3208 = ((NI64)_Qlengc_sdiv64(X60QxX60Qh_3207, sizeof(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1*)));
          NI64 newCapX60Qh_3209 = recalcCap_0_sysvq0asl(oldCapX60Qh_3208, IL64(1));
          NI64 memSizeX60Qh_3210;
          {
            {
              NI64 X60QconstRefTempX60Qh_3221;
              LENGC_OVF_ = __builtin_mul_overflow(newCapX60Qh_3209, sizeof(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1*), &X60QconstRefTempX60Qh_3221);
              memSizeX60Qh_3210 = X60QconstRefTempX60Qh_3221;
              if  (LENGC_OVF_) {
                goto XC2QXB4QctX60Qh_3223;}
              ;
              XC2QXB4QczX60Qh_3222: ;
              if  ((!(((NI64)IL64(4611686018427387903)) < newCapX60Qh_3209))) {
                goto XC2QXB4QceX60Qh_3224;}
              ;
              XC2QXB4QctX60Qh_3223: ;
              {
                memSizeX60Qh_3210 = ((NI64)IL64(9223372036854775807));}
              XC2QXB4QceX60Qh_3224: ;
              returnLabelX60Qh_3225: ;}}
          void* X60QxX60Qh_3211 = realloc_1_sysvq0asl(((void*)((void*)(*s_19).data_0)), memSizeX60Qh_3210);
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** pX60Qh_3212 = ((X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1**)X60QxX60Qh_3211);
          if  (pX60Qh_3212 == NIM_NIL) {
            oomHandler_0_sysvq0asl(memSizeX60Qh_3210);
            X60Qx_33 = NIM_FALSE;}
          else {
            (*s_19).data_0 = pX60Qh_3212;
            X60Qx_33 = NIM_TRUE;}
          ;
          returnLabelX60Qh_3213: ;}}
      if  (X60Qx_33) {
        goto X60QL_31;}
      ;}
    seqFenceExit_0_sysvq0asl(fenced_0);
    {
      {
        if  (elem_3) {
          NB8 X60QxX60Qh_3227 = arcDec_0_sysvq0asl((&(*elem_3).r_00));
          if  (X60QxX60Qh_3227) {
            eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*elem_3).d_00));
            deallocFixed_0_sysvq0asl(elem_3);}
          ;}
        ;
        returnLabelX60Qh_3228: ;}}}
  goto X60QL_30;
  X60QL_31: ;
  {
    (*s_19).data_0[L_0] = elem_3;
    NI64* X60Qdesugar_3 = (&(*s_19).len_0);
    (*X60Qdesugar_3) = ((NI64)((*X60Qdesugar_3) + IL64(1)));
    seqFenceExit_0_sysvq0asl(fenced_0);}
  X60QL_30: ;}
static inline seq_0_Ic0k024_dis5o5k5u1 newSeqUninit_0_Illrp9m1X60Qbody_0_dis5o5k5u1(NI64 sizeX60Qb_8){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Ic0k024_dis5o5k5u1 result_140;
  if  (sizeX60Qb_8 == IL64(0)) {
    result_140 = (seq_0_Ic0k024_dis5o5k5u1){
      .len_0 = sizeX60Qb_8, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_2;
    {
      {
        NI64 X60QconstRefTempX60Qh_3231;
        LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qb_8, sizeof(TapeArray_0_tap0nnptj1), &X60QconstRefTempX60Qh_3231);
        memSize_2 = X60QconstRefTempX60Qh_3231;
        if  (LENGC_OVF_) {
          goto XC2QXB4QctX60Qh_3233;}
        ;
        XC2QXB4QczX60Qh_3232: ;
        if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qb_8))) {
          goto XC2QXB4QceX60Qh_3234;}
        ;
        XC2QXB4QctX60Qh_3233: ;
        {
          memSize_2 = ((NI64)IL64(9223372036854775807));}
        XC2QXB4QceX60Qh_3234: ;
        returnLabelX60Qh_3235: ;}}
    void* X60Qx_34 = alloc_1_sysvq0asl(memSize_2);
    result_140 = (seq_0_Ic0k024_dis5o5k5u1){
      .len_0 = sizeX60Qb_8, .data_0 = ((TapeArray_0_tap0nnptj1*)X60Qx_34)}
    ;
    if  ((!(result_140.data_0 == NIM_NIL))) {
      string_0_sysvq0asl X60Qx_35 = (string_0_sysvq0asl){
        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
      ;}
    else {
      result_140.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_2);}
    ;}
  ;
  return result_140;}
static inline void add_0_Idytz9b1_dis5o5k5u1(seq_0_Ic0k024_dis5o5k5u1* s_21, TapeArray_0_tap0nnptj1 elem_4){
  NB8 LENGC_OVF_ = NIM_FALSE;
  NB8 fenced_1;
  {
    {
      fenced_1 = NIM_FALSE;
      returnLabelX60Qh_3250: ;}}
  NI64 L_1 = (*s_21).len_0;
  {
    NI64 X60Qx_38;
    {
      seq_0_Ic0k024_dis5o5k5u1 sX60Qh_3251 = (*s_21);
      {
        if  ((!(sX60Qh_3251.data_0 == NIM_NIL))) {
          {
            NI64 X60QxX60Qh_3254 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_3251.data_0)));
            X60Qx_38 = X60QxX60Qh_3254;}}
        else {
          {
            X60Qx_38 = IL64(0);}}
        ;
        returnLabelX60Qh_3255: ;}}
    if  ((!(X60Qx_38 < ((NI64)(((NI64)(L_1 * sizeof(TapeArray_0_tap0nnptj1))) + sizeof(TapeArray_0_tap0nnptj1)))))) {
      goto X60QL_37;}
    ;
    {
      NB8 X60Qx_39;
      {
        {
          NI64 X60QxX60Qh_3259;
          {
            seq_0_Ic0k024_dis5o5k5u1 sX60Qh_3266 = (*s_21);
            {
              if  ((!(sX60Qh_3266.data_0 == NIM_NIL))) {
                {
                  NI64 X60QxX60Qh_3269 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_3266.data_0)));
                  X60QxX60Qh_3259 = X60QxX60Qh_3269;}}
              else {
                {
                  X60QxX60Qh_3259 = IL64(0);}}
              ;
              returnLabelX60Qh_3270: ;}}
          NI64 oldCapX60Qh_3260 = ((NI64)_Qlengc_sdiv64(X60QxX60Qh_3259, sizeof(TapeArray_0_tap0nnptj1)));
          NI64 newCapX60Qh_3261 = recalcCap_0_sysvq0asl(oldCapX60Qh_3260, IL64(1));
          NI64 memSizeX60Qh_3262;
          {
            {
              NI64 X60QconstRefTempX60Qh_3273;
              LENGC_OVF_ = __builtin_mul_overflow(newCapX60Qh_3261, sizeof(TapeArray_0_tap0nnptj1), &X60QconstRefTempX60Qh_3273);
              memSizeX60Qh_3262 = X60QconstRefTempX60Qh_3273;
              if  (LENGC_OVF_) {
                goto XC2QXB4QctX60Qh_3275;}
              ;
              XC2QXB4QczX60Qh_3274: ;
              if  ((!(((NI64)IL64(4611686018427387903)) < newCapX60Qh_3261))) {
                goto XC2QXB4QceX60Qh_3276;}
              ;
              XC2QXB4QctX60Qh_3275: ;
              {
                memSizeX60Qh_3262 = ((NI64)IL64(9223372036854775807));}
              XC2QXB4QceX60Qh_3276: ;
              returnLabelX60Qh_3277: ;}}
          void* X60QxX60Qh_3263 = realloc_1_sysvq0asl(((void*)((void*)(*s_21).data_0)), memSizeX60Qh_3262);
          TapeArray_0_tap0nnptj1* pX60Qh_3264 = ((TapeArray_0_tap0nnptj1*)X60QxX60Qh_3263);
          if  (pX60Qh_3264 == NIM_NIL) {
            oomHandler_0_sysvq0asl(memSizeX60Qh_3262);
            X60Qx_39 = NIM_FALSE;}
          else {
            (*s_21).data_0 = pX60Qh_3264;
            X60Qx_39 = NIM_TRUE;}
          ;
          returnLabelX60Qh_3265: ;}}
      if  (X60Qx_39) {
        goto X60QL_37;}
      ;}
    seqFenceExit_0_sysvq0asl(fenced_1);
    eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(elem_4);}
  goto X60QL_36;
  X60QL_37: ;
  {
    (*s_21).data_0[L_1] = elem_4;
    NI64* X60Qdesugar_4 = (&(*s_21).len_0);
    (*X60Qdesugar_4) = ((NI64)((*X60Qdesugar_4) + IL64(1)));
    seqFenceExit_0_sysvq0asl(fenced_1);}
  X60QL_36: ;}
static inline seq_0_In3r4xp_dis5o5k5u1 newSeqUninit_0_I8hgb291X60Qbody_0_dis5o5k5u1(NI64 sizeX60Qb_10){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_In3r4xp_dis5o5k5u1 result_141;
  if  (sizeX60Qb_10 == IL64(0)) {
    result_141 = (seq_0_In3r4xp_dis5o5k5u1){
      .len_0 = sizeX60Qb_10, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_3;
    {
      {
        NI64 X60QconstRefTempX60Qh_3280;
        LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qb_10, sizeof(TallyArray_0_talxns6pf1), &X60QconstRefTempX60Qh_3280);
        memSize_3 = X60QconstRefTempX60Qh_3280;
        if  (LENGC_OVF_) {
          goto XC2QXB4QctX60Qh_3282;}
        ;
        XC2QXB4QczX60Qh_3281: ;
        if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qb_10))) {
          goto XC2QXB4QceX60Qh_3283;}
        ;
        XC2QXB4QctX60Qh_3282: ;
        {
          memSize_3 = ((NI64)IL64(9223372036854775807));}
        XC2QXB4QceX60Qh_3283: ;
        returnLabelX60Qh_3284: ;}}
    void* X60Qx_40 = alloc_1_sysvq0asl(memSize_3);
    result_141 = (seq_0_In3r4xp_dis5o5k5u1){
      .len_0 = sizeX60Qb_10, .data_0 = ((TallyArray_0_talxns6pf1*)X60Qx_40)}
    ;
    if  ((!(result_141.data_0 == NIM_NIL))) {
      string_0_sysvq0asl X60Qx_41 = (string_0_sysvq0asl){
        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
      ;}
    else {
      result_141.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_3);}
    ;}
  ;
  return result_141;}
static inline void add_0_I53umzr_dis5o5k5u1(seq_0_In3r4xp_dis5o5k5u1* s_23, TallyArray_0_talxns6pf1 elem_5){
  NB8 LENGC_OVF_ = NIM_FALSE;
  NB8 fenced_2;
  {
    {
      fenced_2 = NIM_FALSE;
      returnLabelX60Qh_3299: ;}}
  NI64 L_2 = (*s_23).len_0;
  {
    NI64 X60Qx_44;
    {
      seq_0_In3r4xp_dis5o5k5u1 sX60Qh_3300 = (*s_23);
      {
        if  ((!(sX60Qh_3300.data_0 == NIM_NIL))) {
          {
            NI64 X60QxX60Qh_3303 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_3300.data_0)));
            X60Qx_44 = X60QxX60Qh_3303;}}
        else {
          {
            X60Qx_44 = IL64(0);}}
        ;
        returnLabelX60Qh_3304: ;}}
    if  ((!(X60Qx_44 < ((NI64)(((NI64)(L_2 * sizeof(TallyArray_0_talxns6pf1))) + sizeof(TallyArray_0_talxns6pf1)))))) {
      goto X60QL_43;}
    ;
    {
      NB8 X60Qx_45;
      {
        {
          NI64 X60QxX60Qh_3308;
          {
            seq_0_In3r4xp_dis5o5k5u1 sX60Qh_3315 = (*s_23);
            {
              if  ((!(sX60Qh_3315.data_0 == NIM_NIL))) {
                {
                  NI64 X60QxX60Qh_3318 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_3315.data_0)));
                  X60QxX60Qh_3308 = X60QxX60Qh_3318;}}
              else {
                {
                  X60QxX60Qh_3308 = IL64(0);}}
              ;
              returnLabelX60Qh_3319: ;}}
          NI64 oldCapX60Qh_3309 = ((NI64)_Qlengc_sdiv64(X60QxX60Qh_3308, sizeof(TallyArray_0_talxns6pf1)));
          NI64 newCapX60Qh_3310 = recalcCap_0_sysvq0asl(oldCapX60Qh_3309, IL64(1));
          NI64 memSizeX60Qh_3311;
          {
            {
              NI64 X60QconstRefTempX60Qh_3322;
              LENGC_OVF_ = __builtin_mul_overflow(newCapX60Qh_3310, sizeof(TallyArray_0_talxns6pf1), &X60QconstRefTempX60Qh_3322);
              memSizeX60Qh_3311 = X60QconstRefTempX60Qh_3322;
              if  (LENGC_OVF_) {
                goto XC2QXB4QctX60Qh_3324;}
              ;
              XC2QXB4QczX60Qh_3323: ;
              if  ((!(((NI64)IL64(4611686018427387903)) < newCapX60Qh_3310))) {
                goto XC2QXB4QceX60Qh_3325;}
              ;
              XC2QXB4QctX60Qh_3324: ;
              {
                memSizeX60Qh_3311 = ((NI64)IL64(9223372036854775807));}
              XC2QXB4QceX60Qh_3325: ;
              returnLabelX60Qh_3326: ;}}
          void* X60QxX60Qh_3312 = realloc_1_sysvq0asl(((void*)((void*)(*s_23).data_0)), memSizeX60Qh_3311);
          TallyArray_0_talxns6pf1* pX60Qh_3313 = ((TallyArray_0_talxns6pf1*)X60QxX60Qh_3312);
          if  (pX60Qh_3313 == NIM_NIL) {
            oomHandler_0_sysvq0asl(memSizeX60Qh_3311);
            X60Qx_45 = NIM_FALSE;}
          else {
            (*s_23).data_0 = pX60Qh_3313;
            X60Qx_45 = NIM_TRUE;}
          ;
          returnLabelX60Qh_3314: ;}}
      if  (X60Qx_45) {
        goto X60QL_43;}
      ;}
    seqFenceExit_0_sysvq0asl(fenced_2);
    eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(elem_5);}
  goto X60QL_42;
  X60QL_43: ;
  {
    (*s_23).data_0[L_2] = elem_5;
    NI64* X60Qdesugar_5 = (&(*s_23).len_0);
    (*X60Qdesugar_5) = ((NI64)((*X60Qdesugar_5) + IL64(1)));
    seqFenceExit_0_sysvq0asl(fenced_2);}
  X60QL_42: ;}
void eQdestroy_1_I0b3ajt_dis5o5k5u1(seq_0_Ic0k024_dis5o5k5u1 s_48){
  if  ((!(s_48.data_0 == NIM_NIL))) {
    {
      NI64 i_8 = IL64(0);
      if  (i_8 < s_48.len_0) {
        while  (NIM_TRUE) {
          {
            eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(s_48.data_0[i_8]);
            i_8 = ((NI64)(i_8 + IL64(1)));}
          if (!(i_8 < s_48.len_0)) break;}}
      ;
      XC2QXB4Qlx_1: ;
      NB8 fenced_7;
      {
        {
          fenced_7 = NIM_FALSE;
          returnLabelX60Qh_3584: ;}}
      dealloc_1_sysvq0asl(((void*)((void*)s_48.data_0)));
      seqFenceExit_0_sysvq0asl(fenced_7);}}
  ;}
void eQdestroy_1_Iwkysof1_dis5o5k5u1(seq_0_In3r4xp_dis5o5k5u1 s_52){
  if  ((!(s_52.data_0 == NIM_NIL))) {
    {
      NI64 i_11 = IL64(0);
      if  (i_11 < s_52.len_0) {
        while  (NIM_TRUE) {
          {
            eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(s_52.data_0[i_11]);
            i_11 = ((NI64)(i_11 + IL64(1)));}
          if (!(i_11 < s_52.len_0)) break;}}
      ;
      XC2QXB4Qlx_1: ;
      NB8 fenced_9;
      {
        {
          fenced_9 = NIM_FALSE;
          returnLabelX60Qh_3604: ;}}
      dealloc_1_sysvq0asl(((void*)((void*)s_52.data_0)));
      seqFenceExit_0_sysvq0asl(fenced_9);}}
  ;}
void eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1(Array_Obj_0_dis5o5k5u1 dest_0){
  switch (dest_0.bk_0){
    case IL64(0):
    {
      {
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_3623 = dest_0.cpu_0;
        {
          if  (destX60Qh_3623) {
            NB8 X60QxX60Qh_3624 = arcDec_0_sysvq0asl((&(*destX60Qh_3623).r_00));
            if  (X60QxX60Qh_3624) {
              eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_3623).d_00));
              deallocFixed_0_sysvq0asl(destX60Qh_3623);}
            ;}
          ;
          returnLabelX60Qh_3625: ;}}}
    break;
    case IL64(1):
    {
      eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(dest_0.tape_0);}
    break;
    case IL64(2):
    {
      eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(dest_0.tally_0);}
    break;}}
void eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_dis5o5k5u1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* dest_0){
  if  (dest_0) {
    NB8 X60Qx_85 = arcDec_0_sysvq0asl((&(*dest_0).r_00));
    if  (X60Qx_85) {
      eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*dest_0).d_00));
      deallocFixed_0_sysvq0asl(dest_0);}
    ;}
  ;}
void eQwasmovedQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_dis5o5k5u1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** dest_0){
  (*dest_0) = NIM_NIL;}
void eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0){
  if  (dest_0) {
    NB8 X60Qx_86 = arcDec_0_sysvq0asl((&(*dest_0).r_00));
    if  (X60Qx_86) {
      {
        Array_Obj_0_dis5o5k5u1 destX60Qh_3671 = (*dest_0).d_00;
        {
          switch (destX60Qh_3671.bk_0){
            case IL64(0):
            {
              {
                X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_3673 = destX60Qh_3671.cpu_0;
                {
                  if  (destX60Qh_3673) {
                    NB8 X60QxX60Qh_3674 = arcDec_0_sysvq0asl((&(*destX60Qh_3673).r_00));
                    if  (X60QxX60Qh_3674) {
                      eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_3673).d_00));
                      deallocFixed_0_sysvq0asl(destX60Qh_3673);}
                    ;}
                  ;
                  returnLabelX60Qh_3675: ;}}}
            break;
            case IL64(1):
            {
              eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_3671.tape_0);}
            break;
            case IL64(2):
            {
              eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(destX60Qh_3671.tally_0);}
            break;}
          returnLabelX60Qh_3672: ;}}
      deallocFixed_0_sysvq0asl(dest_0);}
    ;}
  ;}
void eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** dest_0){
  (*dest_0) = NIM_NIL;}
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_3678 = (&(*dest_0).fld_1);
    {
      (*destX60Qh_3678) = NIM_NIL;
      returnLabelX60Qh_3679: ;}}}
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_dis5o5k5u1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm* dest_0){
  eQwasmovedQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*dest_0).fld_1));}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_dis5o5k5u1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm* dest_0){
  eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*dest_0).fld_1));}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_dis5o5k5u1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 dest_0){
  {
    X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_3680 = dest_0.fld_1;
    {
      if  (destX60Qh_3680) {
        NB8 X60QxX60Qh_3681 = arcDec_0_sysvq0asl((&(*destX60Qh_3680).r_00));
        if  (X60QxX60Qh_3681) {
          eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_3680).d_00));
          deallocFixed_0_sysvq0asl(destX60Qh_3680);}
        ;}
      ;
      returnLabelX60Qh_3682: ;}}}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_0_dis5o5k5u1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54apeX41rrayX2e0X2etap0nnptj1_dis5o5k5u1 dest_0){
  eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(dest_0.fld_1);}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_0_dis5o5k5u1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 dest_0){
  eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(dest_0.fld_1);}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_3683 = dest_0.fld_1;
    {
      if  (destX60Qh_3683) {
        NB8 X60QxX60Qh_3684 = arcDec_0_sysvq0asl((&(*destX60Qh_3683).r_00));
        if  (X60QxX60Qh_3684) {
          {
            Array_Obj_0_dis5o5k5u1 destX60Qh_3686 = (*destX60Qh_3683).d_00;
            {
              switch (destX60Qh_3686.bk_0){
                case IL64(0):
                {
                  {
                    X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_3688 = destX60Qh_3686.cpu_0;
                    {
                      if  (destX60Qh_3688) {
                        NB8 X60QxX60Qh_3689 = arcDec_0_sysvq0asl((&(*destX60Qh_3688).r_00));
                        if  (X60QxX60Qh_3689) {
                          eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_3688).d_00));
                          deallocFixed_0_sysvq0asl(destX60Qh_3688);}
                        ;}
                      ;
                      returnLabelX60Qh_3690: ;}}}
                break;
                case IL64(1):
                {
                  eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(destX60Qh_3686.tape_0);}
                break;
                case IL64(2):
                {
                  eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(destX60Qh_3686.tally_0);}
                break;}
              returnLabelX60Qh_3687: ;}}
          deallocFixed_0_sysvq0asl(destX60Qh_3683);}
        ;}
      ;
      returnLabelX60Qh_3685: ;}}}
static inline void nimStrWasMoved(string_0_sysvq0asl* s_48){
  (*s_48).bytes_0 = ((NU64)IL64(0));}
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
static inline NI64 len_6_I9p49p5_ans73xenm(openArray_0_Ilo3aqy1_ans73xenm a_24){
  NI64 result_63;
  result_63 = a_24.len_0;
  return result_63;}
