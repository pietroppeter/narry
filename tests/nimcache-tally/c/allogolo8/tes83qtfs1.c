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
typedef struct X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs;
typedef struct Rtti_0_sysvq0asl Rtti_0_sysvq0asl;
typedef struct LongString_0_sysvq0asl LongString_0_sysvq0asl;
typedef struct X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1 X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1;
typedef struct X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1;
typedef struct X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm;
typedef struct Exception_0_sysvq0asl Exception_0_sysvq0asl;
typedef struct ArrayError_Obj_0_faignbvsy1 ArrayError_Obj_0_faignbvsy1;
typedef struct X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1;
typedef struct Reading_0_tap0nnptj1 Reading_0_tap0nnptj1;
typedef struct Bare_0_tes83qtfs1{
  NI64 n_0;}
Bare_0_tes83qtfs1;
typedef struct seq_0_Iotb7mc_alg6wab0a{
  NI64 len_0;
  NI64* data_0;}
seq_0_Iotb7mc_alg6wab0a;
typedef struct seq_0_Izimvvd1_ans73xenm{
  NI64 len_0;
  NF64* data_0;}
seq_0_Izimvvd1_ans73xenm;
typedef struct openArray_0_I8jqt5c1_ask5c81m5{
  NF64* a_0;
  NI64 len_0;}
openArray_0_I8jqt5c1_ask5c81m5;
typedef struct openArray_0_Ij9i6zj_alg6wab0a{
  NI64* a_0;
  NI64 len_0;}
openArray_0_Ij9i6zj_alg6wab0a;
typedef struct Complex_0_Ilfacl51_ask5c81m5{
  NF64 re_0;
  NF64 im_0;}
Complex_0_Ilfacl51_ask5c81m5;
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
typedef struct X60Qt_0_IAarrayAiS64ZS1_ans73xenm{
  NI64 a[IL64(1)];}
X60Qt_0_IAarrayAiS64ZS1_ans73xenm;
typedef struct X60Qt_0_IAarrayAfS64ZS3_ask8eew22{
  NF64 a[IL64(3)];}
X60Qt_0_IAarrayAfS64ZS3_ask8eew22;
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
typedef struct X60Qt_0_IAarrayAiS64ZS3_ask8eew22{
  NI64 a[IL64(3)];}
X60Qt_0_IAarrayAiS64ZS3_ask8eew22;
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
typedef struct X60Qt_0_IAarrayAiS64ZS2_ans73xenm{
  NI64 a[IL64(2)];}
X60Qt_0_IAarrayAiS64ZS2_ans73xenm;
typedef struct X60Qt_0_IAarrayAfS64ZS1_ask8eew22{
  NF64 a[IL64(1)];}
X60Qt_0_IAarrayAfS64ZS1_ask8eew22;
typedef struct X60Qt_0_IAarrayAfS64ZS2_ask5c81m5{
  NF64 a[IL64(2)];}
X60Qt_0_IAarrayAfS64ZS2_ask5c81m5;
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
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm{
  ErrorCode_0_sysvq0asl fld_0;
  NF64 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201{
  ErrorCode_0_sysvq0asl fld_0;
  seq_0_Iotb7mc_alg6wab0a fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5{
  ErrorCode_0_sysvq0asl fld_0;
  NI64 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5;
typedef struct ArrayError_Obj_0_faignbvsy1{
  Exception_0_sysvq0asl Q;}
ArrayError_Obj_0_faignbvsy1;
typedef struct X60Qt_0_IArefSX41rrayX45rrorX2eX4fbjX2e0X2efaignbvsy1_ask8eew22{
  NI r_00;
  ArrayError_Obj_0_faignbvsy1 d_00;}
X60Qt_0_IArefSX41rrayX45rrorX2eX4fbjX2e0X2efaignbvsy1_ask8eew22;
typedef N_NIMCALL_PTR(void,  X60Qt_0_ISX45xceptionX2e0X2esysvq0aslSEAnimcallZAfalseZAR39_ask8eew22)(Exception_0_sysvq0asl*);
typedef N_NIMCALL_PTR(void,  X60Qt_0_ISX41rrayX45rrorX2eX4fbjX2e0X2efaignbvsy1SEAnimcallZAfalseZAR51_ask8eew22)(ArrayError_Obj_0_faignbvsy1*);
typedef struct Rtti_0_sysvq0asl{
  NI64 dl_0;
  NU32* dy_0;
  void* mt_0[];}
Rtti_0_sysvq0asl;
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
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm dest_0);
void eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** dest_0);
X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* src_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm* dest_0);
void eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes83qtfs1(X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* dest_0);
X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes83qtfs1(X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* src_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_tes83qtfs1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 dest_0);
extern NB8 held_0_defnmf4di(DType_0_dtyez3dct1 d_0, Backend_0_dis5o5k5u1 b_0);
extern seq_0_Izimvvd1_ans73xenm atQ_0_Iay5ndd_ask8eew22(X60Qt_0_IAarrayAfS64ZS3_ask8eew22 a_24);
static inline openArray_0_I8jqt5c1_ask5c81m5 toOpenArray_1_I4quhor1_ask8eew22(seq_0_Izimvvd1_ans73xenm* s_3);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_1_Iun5roa1_tes0spfyb(openArray_0_I8jqt5c1_ask5c81m5 x_18, DType_0_dtyez3dct1 dtype_11, Backend_0_dis5o5k5u1 backend_16);
extern __thread X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* exc_0_sysvq0asl;
extern void eQdestroy_1_Ittbaxj1_ans73xenm(seq_0_Izimvvd1_ans73xenm s_40);
extern seq_0_Iotb7mc_alg6wab0a atQ_0_Icox7x61_ask8eew22(X60Qt_0_IAarrayAiS64ZS3_ask8eew22 a_18);
static inline openArray_0_Ij9i6zj_alg6wab0a toOpenArray_1_I0f1kd4_ans73xenm(seq_0_Iotb7mc_alg6wab0a* s_13);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_1_Ie0g99i1_tes0spfyb(openArray_0_Ij9i6zj_alg6wab0a x_14, DType_0_dtyez3dct1 dtype_8, Backend_0_dis5o5k5u1 backend_12);
extern void eQdestroy_1_Iez2nr5_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_7);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm sqrt_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_7);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm plusQ_0_opeox9hqg(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_1, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_1);
extern Backend_0_dis5o5k5u1 backend_1_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_0);
extern N_NOINLINE void __attribute__((noreturn)) failedAssertImpl_0_assy765wm(string_0_sysvq0asl msg_1);
extern DType_0_dtyez3dct1 dtype_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_1);
extern seq_0_Iotb7mc_alg6wab0a shape_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_2);
static inline NI64 len_3_I12oavy1_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_15);
static inline NI64* getQ_8_Ii9b88k_ans73xenm(seq_0_Iotb7mc_alg6wab0a* s_9, NI64 i_5);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm values_1_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_3);
static inline NF64* getQ_8_Icpmxdm_ans73xenm(seq_0_Izimvvd1_ans73xenm* s_5, NI64 i_3);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm less_0_funtz6gny(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x1_16, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x2_16);
extern seq_0_Iotb7mc_alg6wab0a atQ_0_Igs0bam1_ans73xenm(X60Qt_0_IAarrayAiS64ZS2_ans73xenm a_21);
extern seq_0_Izimvvd1_ans73xenm atQ_0_Ijmawcr1_ask8eew22(X60Qt_0_IAarrayAfS64ZS1_ask8eew22 a_12);
extern seq_0_Izimvvd1_ans73xenm atQ_0_Iob1gro_ask8eew22(X60Qt_0_IAarrayAfS64ZS2_ask5c81m5 a_23);
extern seq_0_Iotb7mc_alg6wab0a atQ_0_Iq62prd_ans73xenm(X60Qt_0_IAarrayAiS64ZS1_ans73xenm a_18);
extern NB8 has_0_bachjlq201(Backend_0_dis5o5k5u1 b_1, Capability_0_connwz6a8 c_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_0_I3vc22c1_ask8eew22(openArray_0_I8jqt5c1_ask5c81m5 x_8, Backend_0_dis5o5k5u1 backend_2);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53calarX2e0X2escaaox7jj_bachjlq201 item_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_11, openArray_0_Ij9i6zj_alg6wab0a index_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm toFloat_0_scaaox7jj(Scalar_0_scaaox7jj* s_0);
extern Scalar_0_scaaox7jj scalar_0_scaaox7jj(NF64 x_0, DType_0_dtyez3dct1 dtype_0);
extern ErrorCode_0_sysvq0asl setItem_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** a_12, openArray_0_Ij9i6zj_alg6wab0a index_1, Scalar_0_scaaox7jj* s_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm to_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_38, Backend_0_dis5o5k5u1 backend_2);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm reshape_1_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_24, seq_0_Iotb7mc_alg6wab0a shape_2);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm slice_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_29, NI64 axis_1, NI64 start_0, NI64 stop_0, NI64 step_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm permuteDims_1_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_28, seq_0_Iotb7mc_alg6wab0a axes_2);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm broadcastTo_1_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_32, seq_0_Iotb7mc_alg6wab0a shape_6);
extern NI64 len_0_val65rcmq1(Values_0_val65rcmq1* v_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 strides_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_18);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 offset_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_19);
extern NB8 writeable_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_16);
extern NB8 sharesMemory_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_20, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* b_9);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm copy_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_4);
static inline NB8 arcDec_0_sysvq0asl(NI64* memLoc_1);
extern void eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1(CpuArray_Obj_0_bufycwoyy1* dest_0);
extern void deallocFixed_0_sysvq0asl(void* p_30);
extern void eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1(Array_Obj_0_dis5o5k5u1 dest_0);
static inline void arcInc_0_sysvq0asl(NI64* memLoc_0);
extern void eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1(Values_0_val65rcmq1* dest_0);
extern N_NOINLINE void X60Qini_0_sysvq0asl(void);
extern N_NOINLINE void X60Qini_0_syn1lfpjv(void);
extern N_NOINLINE void X60Qini_0_vfsc9jn7(void);
extern N_NOINLINE void X60Qini_0_nifrvbbuv(void);
extern N_NOINLINE void X60Qini_0_nim09iemr(void);
extern X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* emptyCpuArray_0_cpuy20tdr1(void);
extern TapeArray_0_tap0nnptj1 emptyTapeArray_0_tap0nnptj1(void);
extern void eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(TapeArray_0_tap0nnptj1 dest_0);
extern N_NOINLINE void __attribute__((noreturn)) panic_0_sysvq0asl(string_0_sysvq0asl s_81);
extern LongString_0_sysvq0asl const strlit_0_I12772532834582577562_ans73xenm;
extern LongString_0_sysvq0asl const strlit_0_I7548690297617547839_ans73xenm;
NB8 X60QiniGuard_0_tes83qtfs1;
ErrorCode_0_sysvq0asl main_0_tes83qtfs1(void){
  {
    Backend_0_dis5o5k5u1 X60Qii_0 = IL64(0);
    while  (NIM_TRUE) {
      {
        {
          NB8 X60Qii_2 = held_0_defnmf4di(IL64(10), X60Qii_0);
          if  ((!X60Qii_2)) {
            {
              goto X60Qii_96;}}
          ;
          seq_0_Izimvvd1_ans73xenm X60Qii_3 = atQ_0_Iay5ndd_ask8eew22((X60Qt_0_IAarrayAfS64ZS3_ask8eew22){
            .a = {
              1.0, 4.0, 9.0}}
          );
          openArray_0_I8jqt5c1_ask5c81m5 X60Qii_4 = toOpenArray_1_I4quhor1_ask8eew22((&X60Qii_3));
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_5 = asarray_1_Iun5roa1_tes0spfyb(X60Qii_4, IL64(10), X60Qii_0);
          if  (X60Qii_5.fld_0) {
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_10 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_5);
            eQdestroy_1_Ittbaxj1_ans73xenm(X60Qii_3);
            exc_0_sysvq0asl = X60QexitExc_10;
            return X60Qii_5.fld_0;}
          ;
          seq_0_Iotb7mc_alg6wab0a X60Qii_6 = atQ_0_Icox7x61_ask8eew22((X60Qt_0_IAarrayAiS64ZS3_ask8eew22){
            .a = {
              IL64(1), IL64(2), IL64(3)}}
          );
          openArray_0_Ij9i6zj_alg6wab0a X60Qii_7 = toOpenArray_1_I0f1kd4_ans73xenm((&X60Qii_6));
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_8 = asarray_1_Ie0g99i1_tes0spfyb(X60Qii_7, IL64(3), X60Qii_0);
          if  (X60Qii_8.fld_0) {
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_11 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_8);
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_6);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_5);
            eQdestroy_1_Ittbaxj1_ans73xenm(X60Qii_3);
            exc_0_sysvq0asl = X60QexitExc_11;
            return X60Qii_8.fld_0;}
          ;
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_9 = sqrt_0_funtz6gny(X60Qii_5.fld_1);
          if  (X60Qii_9.fld_0) {
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_12 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_9);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_8);
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_6);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_5);
            eQdestroy_1_Ittbaxj1_ans73xenm(X60Qii_3);
            exc_0_sysvq0asl = X60QexitExc_12;
            return X60Qii_9.fld_0;}
          ;
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_0 = X60Qii_9.fld_1;
          eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1((&X60Qii_9.fld_1));
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_0 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_8.fld_1);
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_10 = plusQ_0_opeox9hqg(X60Qtmp_0, X60Qxc_0);
          if  (X60Qii_10.fld_0) {
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_13 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_10);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_9);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_8);
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_6);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_5);
            eQdestroy_1_Ittbaxj1_ans73xenm(X60Qii_3);
            exc_0_sysvq0asl = X60QexitExc_13;
            return X60Qii_10.fld_0;}
          ;
          Backend_0_dis5o5k5u1 X60Qii_11 = backend_1_bachjlq201(X60Qii_10.fld_1);
          if  ((!(X60Qii_11 == X60Qii_0))) {
            {
              failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
                .bytes_0 = 0ull, .more_0 = NIM_NIL}
              );}}
          ;
          DType_0_dtyez3dct1 X60Qii_12 = dtype_0_bachjlq201(X60Qii_10.fld_1);
          if  ((!(X60Qii_12 == IL64(10)))) {
            {
              failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
                .bytes_0 = 0ull, .more_0 = NIM_NIL}
              );}}
          ;
          {
            seq_0_Iotb7mc_alg6wab0a X60Qii_13 = shape_0_bachjlq201(X60Qii_10.fld_1);
            NI64 X60Qii_14 = len_3_I12oavy1_alg6wab0a(X60Qii_13);
            if  ((!(X60Qii_14 == IL64(1)))) {
              {
                goto X60Qii_17;}}
            ;
            {
              seq_0_Iotb7mc_alg6wab0a X60Qii_15 = shape_0_bachjlq201(X60Qii_10.fld_1);
              NI64* X60Qii_16 = getQ_8_Ii9b88k_ans73xenm((&X60Qii_15), IL64(0));
              if  ((*X60Qii_16) == IL64(3)) {
                {
                  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_14 = exc_0_sysvq0asl;
                  exc_0_sysvq0asl = NIM_NIL;
                  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_15);
                  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_13);
                  exc_0_sysvq0asl = X60QexitExc_14;
                  goto X60Qii_18;}}
              ;
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_15);}
            X60Qii_17: ;
            failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
              .bytes_0 = 0ull, .more_0 = NIM_NIL}
            );
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_13);}
          X60Qii_18: ;
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm X60Qii_19 = values_1_bachjlq201(X60Qii_10.fld_1);
          if  (X60Qii_19.fld_0) {
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_15 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qii_19));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_10);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_9);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_8);
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_6);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_5);
            eQdestroy_1_Ittbaxj1_ans73xenm(X60Qii_3);
            exc_0_sysvq0asl = X60QexitExc_15;
            return X60Qii_19.fld_0;}
          ;
          {
            NF64* X60Qii_20 = getQ_8_Icpmxdm_ans73xenm((&X60Qii_19.fld_1.f_0), IL64(0));
            if  ((!((*X60Qii_20) == 2.0))) {
              {
                goto X60Qii_23;}}
            ;
            {
              NF64* X60Qii_21 = getQ_8_Icpmxdm_ans73xenm((&X60Qii_19.fld_1.f_0), IL64(1));
              if  ((!((*X60Qii_21) == 4.0))) {
                {
                  goto X60Qii_23;}}
              ;}
            {
              NF64* X60Qii_22 = getQ_8_Icpmxdm_ans73xenm((&X60Qii_19.fld_1.f_0), IL64(2));
              if  ((*X60Qii_22) == 6.0) {
                {
                  goto X60Qii_24;}}
              ;}
            X60Qii_23: ;
            failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
              .bytes_0 = 0ull, .more_0 = NIM_NIL}
            );}
          X60Qii_24: ;
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_25 = less_0_funtz6gny(X60Qii_5.fld_1, X60Qii_10.fld_1);
          if  (X60Qii_25.fld_0) {
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_16 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_25);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qii_19));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_10);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_9);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_8);
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_6);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_5);
            eQdestroy_1_Ittbaxj1_ans73xenm(X60Qii_3);
            exc_0_sysvq0asl = X60QexitExc_16;
            return X60Qii_25.fld_0;}
          ;
          {
            DType_0_dtyez3dct1 X60Qii_26 = dtype_0_bachjlq201(X60Qii_25.fld_1);
            if  ((!(X60Qii_26 == IL64(0)))) {
              {
                goto X60Qii_31;}}
            ;
            {
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm X60Qii_27 = values_1_bachjlq201(X60Qii_25.fld_1);
              if  (X60Qii_27.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_17 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qii_27));
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_25);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qii_19));
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_10);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_9);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_8);
                eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_6);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_5);
                eQdestroy_1_Ittbaxj1_ans73xenm(X60Qii_3);
                exc_0_sysvq0asl = X60QexitExc_17;
                return X60Qii_27.fld_0;}
              ;
              NI64* X60Qii_28 = getQ_8_Ii9b88k_ans73xenm((&X60Qii_27.fld_1.i_0), IL64(0));
              if  ((!((*X60Qii_28) == IL64(1)))) {
                {
                  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_18 = exc_0_sysvq0asl;
                  exc_0_sysvq0asl = NIM_NIL;
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qii_27));
                  exc_0_sysvq0asl = X60QexitExc_18;
                  goto X60Qii_31;}}
              ;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qii_27));}
            {
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm X60Qii_29 = values_1_bachjlq201(X60Qii_25.fld_1);
              if  (X60Qii_29.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_19 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qii_29));
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_25);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qii_19));
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_10);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_9);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_8);
                eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_6);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_5);
                eQdestroy_1_Ittbaxj1_ans73xenm(X60Qii_3);
                exc_0_sysvq0asl = X60QexitExc_19;
                return X60Qii_29.fld_0;}
              ;
              NI64* X60Qii_30 = getQ_8_Ii9b88k_ans73xenm((&X60Qii_29.fld_1.i_0), IL64(2));
              if  ((*X60Qii_30) == IL64(0)) {
                {
                  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_20 = exc_0_sysvq0asl;
                  exc_0_sysvq0asl = NIM_NIL;
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qii_29));
                  exc_0_sysvq0asl = X60QexitExc_20;
                  goto X60Qii_32;}}
              ;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qii_29));}
            X60Qii_31: ;
            failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
              .bytes_0 = 0ull, .more_0 = NIM_NIL}
            );}
          X60Qii_32: ;
          {
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm X60Qii_33 = values_1_bachjlq201(X60Qii_5.fld_1);
            if  (X60Qii_33.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_21 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qii_33));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_25);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qii_19));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_10);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_9);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_8);
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_6);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_5);
              eQdestroy_1_Ittbaxj1_ans73xenm(X60Qii_3);
              exc_0_sysvq0asl = X60QexitExc_21;
              return X60Qii_33.fld_0;}
            ;
            NF64* X60Qii_34 = getQ_8_Icpmxdm_ans73xenm((&X60Qii_33.fld_1.f_0), IL64(1));
            if  ((!((*X60Qii_34) == 4.0))) {
              {
                goto X60Qii_37;}}
            ;
            {
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm X60Qii_35 = values_1_bachjlq201(X60Qii_8.fld_1);
              if  (X60Qii_35.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_22 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qii_35));
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qii_33));
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_25);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qii_19));
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_10);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_9);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_8);
                eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_6);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_5);
                eQdestroy_1_Ittbaxj1_ans73xenm(X60Qii_3);
                exc_0_sysvq0asl = X60QexitExc_22;
                return X60Qii_35.fld_0;}
              ;
              NI64* X60Qii_36 = getQ_8_Ii9b88k_ans73xenm((&X60Qii_35.fld_1.i_0), IL64(2));
              if  ((*X60Qii_36) == IL64(3)) {
                {
                  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_23 = exc_0_sysvq0asl;
                  exc_0_sysvq0asl = NIM_NIL;
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qii_35));
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qii_33));
                  exc_0_sysvq0asl = X60QexitExc_23;
                  goto X60Qii_38;}}
              ;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qii_35));}
            X60Qii_37: ;
            failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
              .bytes_0 = 0ull, .more_0 = NIM_NIL}
            );
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qii_33));}
          X60Qii_38: ;
          seq_0_Iotb7mc_alg6wab0a X60Qii_39 = atQ_0_Igs0bam1_ans73xenm((X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
            .a = {
              IL64(127), IL64(-128)}}
          );
          openArray_0_Ij9i6zj_alg6wab0a X60Qii_40 = toOpenArray_1_I0f1kd4_ans73xenm((&X60Qii_39));
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_41 = asarray_1_Ie0g99i1_tes0spfyb(X60Qii_40, IL64(1), X60Qii_0);
          if  (X60Qii_41.fld_0) {
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_24 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_41);
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_39);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_25);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qii_19));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_10);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_9);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_8);
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_6);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_5);
            eQdestroy_1_Ittbaxj1_ans73xenm(X60Qii_3);
            exc_0_sysvq0asl = X60QexitExc_24;
            return X60Qii_41.fld_0;}
          ;
          seq_0_Iotb7mc_alg6wab0a X60Qii_42 = atQ_0_Igs0bam1_ans73xenm((X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
            .a = {
              IL64(1), IL64(-1)}}
          );
          openArray_0_Ij9i6zj_alg6wab0a X60Qii_43 = toOpenArray_1_I0f1kd4_ans73xenm((&X60Qii_42));
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_44 = asarray_1_Ie0g99i1_tes0spfyb(X60Qii_43, IL64(1), X60Qii_0);
          if  (X60Qii_44.fld_0) {
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_25 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_44);
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_42);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_41);
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_39);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_25);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qii_19));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_10);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_9);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_8);
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_6);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_5);
            eQdestroy_1_Ittbaxj1_ans73xenm(X60Qii_3);
            exc_0_sysvq0asl = X60QexitExc_25;
            return X60Qii_44.fld_0;}
          ;
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_1 = X60Qii_41.fld_1;
          eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1((&X60Qii_41.fld_1));
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_2 = X60Qii_44.fld_1;
          eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1((&X60Qii_44.fld_1));
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_45 = plusQ_0_opeox9hqg(X60Qtmp_1, X60Qtmp_2);
          if  (X60Qii_45.fld_0) {
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_26 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_45);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_44);
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_42);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_41);
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_39);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_25);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qii_19));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_10);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_9);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_8);
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_6);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_5);
            eQdestroy_1_Ittbaxj1_ans73xenm(X60Qii_3);
            exc_0_sysvq0asl = X60QexitExc_26;
            return X60Qii_45.fld_0;}
          ;
          {
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm X60Qii_46 = values_1_bachjlq201(X60Qii_45.fld_1);
            if  (X60Qii_46.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_27 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qii_46));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_45);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_44);
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_42);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_41);
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_39);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_25);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qii_19));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_10);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_9);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_8);
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_6);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_5);
              eQdestroy_1_Ittbaxj1_ans73xenm(X60Qii_3);
              exc_0_sysvq0asl = X60QexitExc_27;
              return X60Qii_46.fld_0;}
            ;
            NI64* X60Qii_47 = getQ_8_Ii9b88k_ans73xenm((&X60Qii_46.fld_1.i_0), IL64(0));
            if  ((!((*X60Qii_47) == IL64(-128)))) {
              {
                goto X60Qii_50;}}
            ;
            {
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm X60Qii_48 = values_1_bachjlq201(X60Qii_45.fld_1);
              if  (X60Qii_48.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_28 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qii_48));
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qii_46));
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_45);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_44);
                eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_42);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_41);
                eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_39);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_25);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qii_19));
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_10);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_9);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_8);
                eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_6);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_5);
                eQdestroy_1_Ittbaxj1_ans73xenm(X60Qii_3);
                exc_0_sysvq0asl = X60QexitExc_28;
                return X60Qii_48.fld_0;}
              ;
              NI64* X60Qii_49 = getQ_8_Ii9b88k_ans73xenm((&X60Qii_48.fld_1.i_0), IL64(1));
              if  ((*X60Qii_49) == IL64(127)) {
                {
                  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_29 = exc_0_sysvq0asl;
                  exc_0_sysvq0asl = NIM_NIL;
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qii_48));
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qii_46));
                  exc_0_sysvq0asl = X60QexitExc_29;
                  goto X60Qii_51;}}
              ;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qii_48));}
            X60Qii_50: ;
            failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
              .bytes_0 = 0ull, .more_0 = NIM_NIL}
            );
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qii_46));}
          X60Qii_51: ;
          seq_0_Izimvvd1_ans73xenm X60Qii_52 = atQ_0_Ijmawcr1_ask8eew22((X60Qt_0_IAarrayAfS64ZS1_ask8eew22){
            .a = {
              10.0}}
          );
          openArray_0_I8jqt5c1_ask5c81m5 X60Qii_53 = toOpenArray_1_I4quhor1_ask8eew22((&X60Qii_52));
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_54 = asarray_1_Iun5roa1_tes0spfyb(X60Qii_53, IL64(10), X60Qii_0);
          if  (X60Qii_54.fld_0) {
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_30 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_54);
            eQdestroy_1_Ittbaxj1_ans73xenm(X60Qii_52);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_45);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_44);
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_42);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_41);
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_39);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_25);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qii_19));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_10);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_9);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_8);
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_6);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_5);
            eQdestroy_1_Ittbaxj1_ans73xenm(X60Qii_3);
            exc_0_sysvq0asl = X60QexitExc_30;
            return X60Qii_54.fld_0;}
          ;
          {
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_1 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_5.fld_1);
            X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_2 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_54.fld_1);
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_55 = plusQ_0_opeox9hqg(X60Qxc_1, X60Qxc_2);
            if  (X60Qii_55.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_31 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_55);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_54);
              eQdestroy_1_Ittbaxj1_ans73xenm(X60Qii_52);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_45);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_44);
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_42);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_41);
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_39);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_25);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qii_19));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_10);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_9);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_8);
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_6);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_5);
              eQdestroy_1_Ittbaxj1_ans73xenm(X60Qii_3);
              exc_0_sysvq0asl = X60QexitExc_31;
              return X60Qii_55.fld_0;}
            ;
            X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm X60Qii_56 = values_1_bachjlq201(X60Qii_55.fld_1);
            if  (X60Qii_56.fld_0) {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_32 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qii_56));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_55);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_54);
              eQdestroy_1_Ittbaxj1_ans73xenm(X60Qii_52);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_45);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_44);
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_42);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_41);
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_39);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_25);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qii_19));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_10);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_9);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_8);
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_6);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_5);
              eQdestroy_1_Ittbaxj1_ans73xenm(X60Qii_3);
              exc_0_sysvq0asl = X60QexitExc_32;
              return X60Qii_56.fld_0;}
            ;
            NF64* X60Qii_57 = getQ_8_Icpmxdm_ans73xenm((&X60Qii_56.fld_1.f_0), IL64(2));
            if  ((!((*X60Qii_57) == 19.0))) {
              {
                goto X60Qii_61;}}
            ;
            {
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_3 = X60Qii_54.fld_1;
              eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1((&X60Qii_54.fld_1));
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_3 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_5.fld_1);
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_58 = plusQ_0_opeox9hqg(X60Qtmp_3, X60Qxc_3);
              if  (X60Qii_58.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_33 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_58);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qii_56));
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_55);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_54);
                eQdestroy_1_Ittbaxj1_ans73xenm(X60Qii_52);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_45);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_44);
                eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_42);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_41);
                eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_39);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_25);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qii_19));
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_10);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_9);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_8);
                eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_6);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_5);
                eQdestroy_1_Ittbaxj1_ans73xenm(X60Qii_3);
                exc_0_sysvq0asl = X60QexitExc_33;
                return X60Qii_58.fld_0;}
              ;
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm X60Qii_59 = values_1_bachjlq201(X60Qii_58.fld_1);
              if  (X60Qii_59.fld_0) {
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_34 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qii_59));
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_58);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qii_56));
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_55);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_54);
                eQdestroy_1_Ittbaxj1_ans73xenm(X60Qii_52);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_45);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_44);
                eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_42);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_41);
                eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_39);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_25);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qii_19));
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_10);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_9);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_8);
                eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_6);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_5);
                eQdestroy_1_Ittbaxj1_ans73xenm(X60Qii_3);
                exc_0_sysvq0asl = X60QexitExc_34;
                return X60Qii_59.fld_0;}
              ;
              NF64* X60Qii_60 = getQ_8_Icpmxdm_ans73xenm((&X60Qii_59.fld_1.f_0), IL64(0));
              if  ((*X60Qii_60) == 11.0) {
                {
                  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_35 = exc_0_sysvq0asl;
                  exc_0_sysvq0asl = NIM_NIL;
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qii_59));
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_58);
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qii_56));
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_55);
                  exc_0_sysvq0asl = X60QexitExc_35;
                  goto X60Qii_62;}}
              ;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qii_59));
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_58);}
            X60Qii_61: ;
            failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
              .bytes_0 = 0ull, .more_0 = NIM_NIL}
            );
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qii_56));
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_55);}
          X60Qii_62: ;
          NB8 X60Qii_63 = NIM_FALSE;
          ErrorCode_0_sysvq0asl X60Qii_68;
          {
            {
              seq_0_Izimvvd1_ans73xenm X60Qii_64 = atQ_0_Iob1gro_ask8eew22((X60Qt_0_IAarrayAfS64ZS2_ask5c81m5){
                .a = {
                  1.0, 2.0}}
              );
              openArray_0_I8jqt5c1_ask5c81m5 X60Qii_65 = toOpenArray_1_I4quhor1_ask8eew22((&X60Qii_64));
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_66 = asarray_1_Iun5roa1_tes0spfyb(X60Qii_65, IL64(10), X60Qii_0);
              if  (X60Qii_66.fld_0) {
                X60Qii_68 = X60Qii_66.fld_0;
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_36 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_66);
                eQdestroy_1_Ittbaxj1_ans73xenm(X60Qii_64);
                exc_0_sysvq0asl = X60QexitExc_36;
                goto X60Qexlab_0;}
              ;
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_4 = X60Qii_5.fld_1;
              eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1((&X60Qii_5.fld_1));
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_5 = X60Qii_66.fld_1;
              eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1((&X60Qii_66.fld_1));
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_67 = plusQ_0_opeox9hqg(X60Qtmp_4, X60Qtmp_5);
              if  (X60Qii_67.fld_0) {
                X60Qii_68 = X60Qii_67.fld_0;
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_37 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_67);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_66);
                eQdestroy_1_Ittbaxj1_ans73xenm(X60Qii_64);
                exc_0_sysvq0asl = X60QexitExc_37;
                goto X60Qexlab_0;}
              ;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_67);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_66);
              eQdestroy_1_Ittbaxj1_ans73xenm(X60Qii_64);}}
          goto X60Qexend_1;
          X60Qexlab_0: ;
          {
            {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qii_69 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes83qtfs1(exc_0_sysvq0asl);
              eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes83qtfs1(exc_0_sysvq0asl);
              exc_0_sysvq0asl = NIM_NIL;
              if  ((!(X60Qii_69 != NIM_NIL))) {
                goto X60Qii_72;}
              ;
              X60Qii_70: ;
              NB8 X60Qxc_4;
              Rtti_0_sysvq0asl* X60QvtableTemp_0;
              if  (((void*)X60Qii_69) == NIM_NIL) {
                X60Qxc_4 = NIM_TRUE;}
              else {
                X60QvtableTemp_0 = (*X60Qii_69).d_00.Q.vt_00;
                NB8 X60Qxc_5;
                if  (IL64(2) < (*X60QvtableTemp_0).dl_0) {
                  X60Qxc_5 = ((*X60QvtableTemp_0).dy_0[IL64(2)] == 3844623395ull);}
                else {
                  X60Qxc_5 = NIM_FALSE;}
                ;
                X60Qxc_4 = X60Qxc_5;}
              ;
              if  ((!X60Qxc_4)) {
                goto X60Qii_72;}
              ;
              X60Qii_71: ;
              {
                X60Qii_63 = NIM_TRUE;}
              goto X60Qii_73;
              X60Qii_72: ;
              {
                eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes83qtfs1(exc_0_sysvq0asl);
                exc_0_sysvq0asl = X60Qii_69;
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_38 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_54);
                eQdestroy_1_Ittbaxj1_ans73xenm(X60Qii_52);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_45);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_44);
                eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_42);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_41);
                eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_39);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_25);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qii_19));
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_10);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_9);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_8);
                eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_6);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_5);
                eQdestroy_1_Ittbaxj1_ans73xenm(X60Qii_3);
                exc_0_sysvq0asl = X60QexitExc_38;
                return X60Qii_68;}
              X60Qii_73: ;
              eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes83qtfs1(X60Qii_69);}}
          X60Qexend_1: ;
          if  ((!X60Qii_63)) {
            {
              failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
                .bytes_0 = 0ull, .more_0 = NIM_NIL}
              );}}
          ;
          NB8 X60Qii_74 = NIM_FALSE;
          ErrorCode_0_sysvq0asl X60Qii_76;
          {
            {
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_75 = sqrt_0_funtz6gny(X60Qii_8.fld_1);
              if  (X60Qii_75.fld_0) {
                X60Qii_76 = X60Qii_75.fld_0;
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_39 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_75);
                exc_0_sysvq0asl = X60QexitExc_39;
                goto X60Qexlab_2;}
              ;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_75);}}
          goto X60Qexend_3;
          X60Qexlab_2: ;
          {
            {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qii_77 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes83qtfs1(exc_0_sysvq0asl);
              eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes83qtfs1(exc_0_sysvq0asl);
              exc_0_sysvq0asl = NIM_NIL;
              if  ((!(X60Qii_77 != NIM_NIL))) {
                goto X60Qii_80;}
              ;
              X60Qii_78: ;
              NB8 X60Qxc_6;
              Rtti_0_sysvq0asl* X60QvtableTemp_1;
              if  (((void*)X60Qii_77) == NIM_NIL) {
                X60Qxc_6 = NIM_TRUE;}
              else {
                X60QvtableTemp_1 = (*X60Qii_77).d_00.Q.vt_00;
                NB8 X60Qxc_7;
                if  (IL64(2) < (*X60QvtableTemp_1).dl_0) {
                  X60Qxc_7 = ((*X60QvtableTemp_1).dy_0[IL64(2)] == 3844623395ull);}
                else {
                  X60Qxc_7 = NIM_FALSE;}
                ;
                X60Qxc_6 = X60Qxc_7;}
              ;
              if  ((!X60Qxc_6)) {
                goto X60Qii_80;}
              ;
              X60Qii_79: ;
              {
                X60Qii_74 = NIM_TRUE;}
              goto X60Qii_81;
              X60Qii_80: ;
              {
                eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes83qtfs1(exc_0_sysvq0asl);
                exc_0_sysvq0asl = X60Qii_77;
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_40 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_54);
                eQdestroy_1_Ittbaxj1_ans73xenm(X60Qii_52);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_45);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_44);
                eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_42);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_41);
                eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_39);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_25);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qii_19));
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_10);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_9);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_8);
                eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_6);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_5);
                eQdestroy_1_Ittbaxj1_ans73xenm(X60Qii_3);
                exc_0_sysvq0asl = X60QexitExc_40;
                return X60Qii_76;}
              X60Qii_81: ;
              eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes83qtfs1(X60Qii_77);}}
          X60Qexend_3: ;
          if  ((!X60Qii_74)) {
            {
              failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
                .bytes_0 = 0ull, .more_0 = NIM_NIL}
              );}}
          ;
          NB8 X60Qii_82 = NIM_FALSE;
          ErrorCode_0_sysvq0asl X60Qii_90;
          {
            {
              seq_0_Iotb7mc_alg6wab0a X60Qii_83 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
                .a = {
                  IL64(1)}}
              );
              openArray_0_Ij9i6zj_alg6wab0a X60Qii_84 = toOpenArray_1_I0f1kd4_ans73xenm((&X60Qii_83));
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_85 = asarray_1_Ie0g99i1_tes0spfyb(X60Qii_84, IL64(8), X60Qii_0);
              if  (X60Qii_85.fld_0) {
                X60Qii_90 = X60Qii_85.fld_0;
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_41 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_85);
                eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_83);
                exc_0_sysvq0asl = X60QexitExc_41;
                goto X60Qexlab_4;}
              ;
              seq_0_Iotb7mc_alg6wab0a X60Qii_86 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
                .a = {
                  IL64(1)}}
              );
              openArray_0_Ij9i6zj_alg6wab0a X60Qii_87 = toOpenArray_1_I0f1kd4_ans73xenm((&X60Qii_86));
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_88 = asarray_1_Ie0g99i1_tes0spfyb(X60Qii_87, IL64(4), X60Qii_0);
              if  (X60Qii_88.fld_0) {
                X60Qii_90 = X60Qii_88.fld_0;
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_42 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_88);
                eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_86);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_85);
                eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_83);
                exc_0_sysvq0asl = X60QexitExc_42;
                goto X60Qexlab_4;}
              ;
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_6 = X60Qii_85.fld_1;
              eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1((&X60Qii_85.fld_1));
              X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_7 = X60Qii_88.fld_1;
              eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1((&X60Qii_88.fld_1));
              X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qii_89 = plusQ_0_opeox9hqg(X60Qtmp_6, X60Qtmp_7);
              if  (X60Qii_89.fld_0) {
                X60Qii_90 = X60Qii_89.fld_0;
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_43 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_89);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_88);
                eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_86);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_85);
                eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_83);
                exc_0_sysvq0asl = X60QexitExc_43;
                goto X60Qexlab_4;}
              ;
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_89);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_88);
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_86);
              eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_85);
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_83);}}
          goto X60Qexend_5;
          X60Qexlab_4: ;
          {
            {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qii_91 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes83qtfs1(exc_0_sysvq0asl);
              eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes83qtfs1(exc_0_sysvq0asl);
              exc_0_sysvq0asl = NIM_NIL;
              if  ((!(X60Qii_91 != NIM_NIL))) {
                goto X60Qii_94;}
              ;
              X60Qii_92: ;
              NB8 X60Qxc_8;
              Rtti_0_sysvq0asl* X60QvtableTemp_2;
              if  (((void*)X60Qii_91) == NIM_NIL) {
                X60Qxc_8 = NIM_TRUE;}
              else {
                X60QvtableTemp_2 = (*X60Qii_91).d_00.Q.vt_00;
                NB8 X60Qxc_9;
                if  (IL64(2) < (*X60QvtableTemp_2).dl_0) {
                  X60Qxc_9 = ((*X60QvtableTemp_2).dy_0[IL64(2)] == 3844623395ull);}
                else {
                  X60Qxc_9 = NIM_FALSE;}
                ;
                X60Qxc_8 = X60Qxc_9;}
              ;
              if  ((!X60Qxc_8)) {
                goto X60Qii_94;}
              ;
              X60Qii_93: ;
              {
                X60Qii_82 = NIM_TRUE;}
              goto X60Qii_95;
              X60Qii_94: ;
              {
                eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes83qtfs1(exc_0_sysvq0asl);
                exc_0_sysvq0asl = X60Qii_91;
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_44 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_54);
                eQdestroy_1_Ittbaxj1_ans73xenm(X60Qii_52);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_45);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_44);
                eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_42);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_41);
                eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_39);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_25);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qii_19));
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_10);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_9);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_8);
                eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_6);
                eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_5);
                eQdestroy_1_Ittbaxj1_ans73xenm(X60Qii_3);
                exc_0_sysvq0asl = X60QexitExc_44;
                return X60Qii_90;}
              X60Qii_95: ;
              eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes83qtfs1(X60Qii_91);}}
          X60Qexend_5: ;
          if  ((!X60Qii_82)) {
            {
              failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
                .bytes_0 = 0ull, .more_0 = NIM_NIL}
              );}}
          ;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_54);
          eQdestroy_1_Ittbaxj1_ans73xenm(X60Qii_52);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_45);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_44);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_42);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_41);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_39);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_25);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qii_19));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_10);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_9);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_8);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_6);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qii_5);
          eQdestroy_1_Ittbaxj1_ans73xenm(X60Qii_3);}
        X60Qii_96: ;}
      if  (X60Qii_0 == IL64(2)) {
        {
          goto X60Qii_1;}}
      ;
      X60Qii_0 = ((Backend_0_dis5o5k5u1)(X60Qii_0 + ((Backend_0_dis5o5k5u1)IL64(1))));}
    X60Qii_1: ;}
  XC2QXB4Qlx_1: ;
  {
    NB8 X60Qx_118 = has_0_bachjlq201(IL64(0), IL64(1));
    if  ((!X60Qx_118)) {
      {
        goto X60QL_117;}}
    ;
    {
      NB8 X60Qx_119 = has_0_bachjlq201(IL64(1), IL64(1));
      if  (X60Qx_119) {
        {
          goto X60QL_116;}}
      ;}
    X60QL_117: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );}
  X60QL_116: ;
  {
    NB8 X60Qx_122 = has_0_bachjlq201(IL64(0), IL64(2));
    if  ((!X60Qx_122)) {
      {
        goto X60QL_121;}}
    ;
    {
      NB8 X60Qx_123 = has_0_bachjlq201(IL64(1), IL64(2));
      if  ((!X60Qx_123)) {
        {
          goto X60QL_120;}}
      ;}
    X60QL_121: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );}
  X60QL_120: ;
  {
    Backend_0_dis5o5k5u1 X60Qii_97 = IL64(0);
    while  (NIM_TRUE) {
      {
        {
          NB8 X60Qii_99 = has_0_bachjlq201(X60Qii_97, IL64(0));
          if  ((!X60Qii_99)) {
            {
              goto X60Qii_102;}}
          ;
          {
            NB8 X60Qii_100 = has_0_bachjlq201(X60Qii_97, IL64(3));
            if  ((!X60Qii_100)) {
              {
                goto X60Qii_102;}}
            ;}
          {
            NB8 X60Qii_101 = has_0_bachjlq201(X60Qii_97, IL64(4));
            if  (X60Qii_101) {
              {
                goto X60Qii_103;}}
            ;}
          X60Qii_102: ;
          failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
            .bytes_0 = 0ull, .more_0 = NIM_NIL}
          );}
        X60Qii_103: ;
        {
          NB8 X60Qii_104 = has_0_bachjlq201(X60Qii_97, IL64(5));
          if  ((!X60Qii_104)) {
            {
              goto X60Qii_106;}}
          ;
          {
            NB8 X60Qii_105 = has_0_bachjlq201(X60Qii_97, IL64(6));
            if  (X60Qii_105) {
              {
                goto X60Qii_107;}}
            ;}
          X60Qii_106: ;
          failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
            .bytes_0 = 0ull, .more_0 = NIM_NIL}
          );}
        X60Qii_107: ;}
      if  (X60Qii_97 == IL64(2)) {
        {
          goto X60Qii_98;}}
      ;
      X60Qii_97 = ((Backend_0_dis5o5k5u1)(X60Qii_97 + ((Backend_0_dis5o5k5u1)IL64(1))));}
    X60Qii_98: ;}
  XC2QXB4Qlx_15: ;
  seq_0_Izimvvd1_ans73xenm X60Qx_133 = atQ_0_Iay5ndd_ask8eew22((X60Qt_0_IAarrayAfS64ZS3_ask8eew22){
    .a = {
      1.0, 2.0, 3.0}}
  );
  openArray_0_I8jqt5c1_ask5c81m5 X60Qx_134 = toOpenArray_1_I4quhor1_ask8eew22((&X60Qx_133));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm t_0 = asarray_0_I3vc22c1_ask8eew22(X60Qx_134, IL64(0));
  if  (t_0.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_45 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(t_0);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_133);
    exc_0_sysvq0asl = X60QexitExc_45;
    return t_0.fld_0;}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_135 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
    .a = {
      IL64(1)}}
  );
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_136 = toOpenArray_1_I0f1kd4_ans73xenm((&X60Qx_135));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53calarX2e0X2escaaox7jj_bachjlq201 X60Qx_137 = item_0_bachjlq201(t_0.fld_1, X60Qx_136);
  if  (X60Qx_137.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_46 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_135);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(t_0);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_133);
    exc_0_sysvq0asl = X60QexitExc_46;
    return X60Qx_137.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qx_138 = toFloat_0_scaaox7jj((&X60Qx_137.fld_1));
  if  (X60Qx_138.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_47 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_135);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(t_0);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_133);
    exc_0_sysvq0asl = X60QexitExc_47;
    return X60Qx_138.fld_0;}
  ;
  if  ((!(X60Qx_138.fld_1 == 2.0))) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_139 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
    .a = {
      IL64(1)}}
  );
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_140 = toOpenArray_1_I0f1kd4_ans73xenm((&X60Qx_139));
  Scalar_0_scaaox7jj X60Qx_141 = scalar_0_scaaox7jj(20.0, IL64(10));
  ErrorCode_0_sysvq0asl X60QcanRaise_6 = setItem_0_bachjlq201((&t_0.fld_1), X60Qx_140, (&X60Qx_141));
  if  (X60QcanRaise_6) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_48 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_139);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_135);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(t_0);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_133);
    exc_0_sysvq0asl = X60QexitExc_48;
    return X60QcanRaise_6;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm X60Qx_142 = values_1_bachjlq201(t_0.fld_1);
  if  (X60Qx_142.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_49 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qx_142));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_139);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_135);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(t_0);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_133);
    exc_0_sysvq0asl = X60QexitExc_49;
    return X60Qx_142.fld_0;}
  ;
  NF64* X60Qx_143 = getQ_8_Icpmxdm_ans73xenm((&X60Qx_142.fld_1.f_0), IL64(1));
  if  ((!((*X60Qx_143) == 20.0))) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  NB8 failed_3 = NIM_FALSE;
  ErrorCode_0_sysvq0asl X60Qcode_4;
  {
    {
      seq_0_Iotb7mc_alg6wab0a X60Qx_144 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
        .a = {
          IL64(3)}}
      );
      openArray_0_Ij9i6zj_alg6wab0a X60Qx_145 = toOpenArray_1_I0f1kd4_ans73xenm((&X60Qx_144));
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53calarX2e0X2escaaox7jj_bachjlq201 X60Qx_146 = item_0_bachjlq201(t_0.fld_1, X60Qx_145);
      if  (X60Qx_146.fld_0) {
        X60Qcode_4 = X60Qx_146.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_50 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_144);
        exc_0_sysvq0asl = X60QexitExc_50;
        goto X60Qexlab_7;}
      ;
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_144);}}
  goto X60Qexend_8;
  X60Qexlab_7: ;
  {
    {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_4 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes83qtfs1(exc_0_sysvq0asl);
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes83qtfs1(exc_0_sysvq0asl);
      exc_0_sysvq0asl = NIM_NIL;
      if  ((!(X60Qerr_4 != NIM_NIL))) {
        goto XC2QXB4Qcl_19;}
      ;
      XC2QXB4Qcz_20: ;
      NB8 X60Qxc_10;
      Rtti_0_sysvq0asl* X60QvtableTemp_3;
      if  (((void*)X60Qerr_4) == NIM_NIL) {
        X60Qxc_10 = NIM_TRUE;}
      else {
        X60QvtableTemp_3 = (*X60Qerr_4).d_00.Q.vt_00;
        NB8 X60Qxc_11;
        if  (IL64(2) < (*X60QvtableTemp_3).dl_0) {
          X60Qxc_11 = ((*X60QvtableTemp_3).dy_0[IL64(2)] == 3844623395ull);}
        else {
          X60Qxc_11 = NIM_FALSE;}
        ;
        X60Qxc_10 = X60Qxc_11;}
      ;
      if  ((!X60Qxc_10)) {
        goto XC2QXB4Qcl_19;}
      ;
      XC2QXB4Qct_17: ;
      {
        failed_3 = NIM_TRUE;}
      goto XC2QXB4Qce_18;
      XC2QXB4Qcl_19: ;
      {
        eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes83qtfs1(exc_0_sysvq0asl);
        exc_0_sysvq0asl = X60Qerr_4;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_51 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qx_142));
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_139);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_135);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(t_0);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_133);
        exc_0_sysvq0asl = X60QexitExc_51;
        return X60Qcode_4;}
      XC2QXB4Qce_18: ;
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes83qtfs1(X60Qerr_4);}}
  X60Qexend_8: ;
  if  ((!failed_3)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm onTape_0 = to_0_bachjlq201(t_0.fld_1, IL64(1));
  if  (onTape_0.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_52 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(onTape_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qx_142));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_139);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_135);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(t_0);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_133);
    exc_0_sysvq0asl = X60QexitExc_52;
    return onTape_0.fld_0;}
  ;
  {
    Backend_0_dis5o5k5u1 X60Qx_149 = backend_1_bachjlq201(onTape_0.fld_1);
    if  ((!(X60Qx_149 == IL64(1)))) {
      {
        goto X60QL_148;}}
    ;
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm X60Qx_150 = values_1_bachjlq201(onTape_0.fld_1);
      if  (X60Qx_150.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_53 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qx_150));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(onTape_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qx_142));
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_139);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_135);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(t_0);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_133);
        exc_0_sysvq0asl = X60QexitExc_53;
        return X60Qx_150.fld_0;}
      ;
      NF64* X60Qx_151 = getQ_8_Icpmxdm_ans73xenm((&X60Qx_150.fld_1.f_0), IL64(1));
      if  ((*X60Qx_151) == 20.0) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_54 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qx_150));
          exc_0_sysvq0asl = X60QexitExc_54;
          goto X60QL_147;}}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qx_150));}
    X60QL_148: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );}
  X60QL_147: ;
  {
    seq_0_Iotb7mc_alg6wab0a X60Qx_154 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
      .a = {
        IL64(-1)}}
    );
    openArray_0_Ij9i6zj_alg6wab0a X60Qx_155 = toOpenArray_1_I0f1kd4_ans73xenm((&X60Qx_154));
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53calarX2e0X2escaaox7jj_bachjlq201 X60Qx_156 = item_0_bachjlq201(onTape_0.fld_1, X60Qx_155);
    if  (X60Qx_156.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_55 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_154);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(onTape_0);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qx_142));
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_139);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_135);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(t_0);
      eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_133);
      exc_0_sysvq0asl = X60QexitExc_55;
      return X60Qx_156.fld_0;}
    ;
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm X60Qx_157 = toFloat_0_scaaox7jj((&X60Qx_156.fld_1));
    if  (X60Qx_157.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_56 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_154);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(onTape_0);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qx_142));
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_139);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_135);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(t_0);
      eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_133);
      exc_0_sysvq0asl = X60QexitExc_56;
      return X60Qx_157.fld_0;}
    ;
    if  ((!(X60Qx_157.fld_1 == 3.0))) {
      {
        goto X60QL_153;}}
    ;
    {
      NB8 failed_4 = NIM_FALSE;
      ErrorCode_0_sysvq0asl X60Qcode_5;
      {
        {
          seq_0_Iotb7mc_alg6wab0a X60Qx_158 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
            .a = {
              IL64(3)}}
          );
          openArray_0_Ij9i6zj_alg6wab0a X60Qx_159 = toOpenArray_1_I0f1kd4_ans73xenm((&X60Qx_158));
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53calarX2e0X2escaaox7jj_bachjlq201 X60Qx_160 = item_0_bachjlq201(onTape_0.fld_1, X60Qx_159);
          if  (X60Qx_160.fld_0) {
            X60Qcode_5 = X60Qx_160.fld_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_57 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_158);
            exc_0_sysvq0asl = X60QexitExc_57;
            goto X60Qexlab_9;}
          ;
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_158);}}
      goto X60Qexend_10;
      X60Qexlab_9: ;
      {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_5 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes83qtfs1(exc_0_sysvq0asl);
          eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes83qtfs1(exc_0_sysvq0asl);
          exc_0_sysvq0asl = NIM_NIL;
          if  ((!(X60Qerr_5 != NIM_NIL))) {
            goto XC2QXB4Qcl_23;}
          ;
          XC2QXB4Qcz_24: ;
          NB8 X60Qxc_12;
          Rtti_0_sysvq0asl* X60QvtableTemp_4;
          if  (((void*)X60Qerr_5) == NIM_NIL) {
            X60Qxc_12 = NIM_TRUE;}
          else {
            X60QvtableTemp_4 = (*X60Qerr_5).d_00.Q.vt_00;
            NB8 X60Qxc_13;
            if  (IL64(2) < (*X60QvtableTemp_4).dl_0) {
              X60Qxc_13 = ((*X60QvtableTemp_4).dy_0[IL64(2)] == 3844623395ull);}
            else {
              X60Qxc_13 = NIM_FALSE;}
            ;
            X60Qxc_12 = X60Qxc_13;}
          ;
          if  ((!X60Qxc_12)) {
            goto XC2QXB4Qcl_23;}
          ;
          XC2QXB4Qct_21: ;
          {
            failed_4 = NIM_TRUE;}
          goto XC2QXB4Qce_22;
          XC2QXB4Qcl_23: ;
          {
            eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes83qtfs1(exc_0_sysvq0asl);
            exc_0_sysvq0asl = X60Qerr_5;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_58 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_154);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(onTape_0);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qx_142));
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_139);
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_135);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(t_0);
            eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_133);
            exc_0_sysvq0asl = X60QexitExc_58;
            return X60Qcode_5;}
          XC2QXB4Qce_22: ;
          eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes83qtfs1(X60Qerr_5);}}
      X60Qexend_10: ;
      if  ((!failed_4)) {
        {
          goto X60QL_153;}}
      ;}
    {
      NB8 failed_5 = NIM_FALSE;
      ErrorCode_0_sysvq0asl X60Qcode_6;
      {
        {
          seq_0_Iotb7mc_alg6wab0a X60Qx_161 = atQ_0_Igs0bam1_ans73xenm((X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
            .a = {
              IL64(0), IL64(0)}}
          );
          openArray_0_Ij9i6zj_alg6wab0a X60Qx_162 = toOpenArray_1_I0f1kd4_ans73xenm((&X60Qx_161));
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53calarX2e0X2escaaox7jj_bachjlq201 X60Qx_163 = item_0_bachjlq201(onTape_0.fld_1, X60Qx_162);
          if  (X60Qx_163.fld_0) {
            X60Qcode_6 = X60Qx_163.fld_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_59 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_161);
            exc_0_sysvq0asl = X60QexitExc_59;
            goto X60Qexlab_11;}
          ;
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_161);}}
      goto X60Qexend_12;
      X60Qexlab_11: ;
      {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_6 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes83qtfs1(exc_0_sysvq0asl);
          eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes83qtfs1(exc_0_sysvq0asl);
          exc_0_sysvq0asl = NIM_NIL;
          if  ((!(X60Qerr_6 != NIM_NIL))) {
            goto XC2QXB4Qcl_27;}
          ;
          XC2QXB4Qcz_28: ;
          NB8 X60Qxc_14;
          Rtti_0_sysvq0asl* X60QvtableTemp_5;
          if  (((void*)X60Qerr_6) == NIM_NIL) {
            X60Qxc_14 = NIM_TRUE;}
          else {
            X60QvtableTemp_5 = (*X60Qerr_6).d_00.Q.vt_00;
            NB8 X60Qxc_15;
            if  (IL64(2) < (*X60QvtableTemp_5).dl_0) {
              X60Qxc_15 = ((*X60QvtableTemp_5).dy_0[IL64(2)] == 3844623395ull);}
            else {
              X60Qxc_15 = NIM_FALSE;}
            ;
            X60Qxc_14 = X60Qxc_15;}
          ;
          if  ((!X60Qxc_14)) {
            goto XC2QXB4Qcl_27;}
          ;
          XC2QXB4Qct_25: ;
          {
            failed_5 = NIM_TRUE;}
          goto XC2QXB4Qce_26;
          XC2QXB4Qcl_27: ;
          {
            eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes83qtfs1(exc_0_sysvq0asl);
            exc_0_sysvq0asl = X60Qerr_6;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_60 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_154);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(onTape_0);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qx_142));
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_139);
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_135);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(t_0);
            eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_133);
            exc_0_sysvq0asl = X60QexitExc_60;
            return X60Qcode_6;}
          XC2QXB4Qce_26: ;
          eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes83qtfs1(X60Qerr_6);}}
      X60Qexend_12: ;
      if  (failed_5) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_61 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_154);
          exc_0_sysvq0asl = X60QexitExc_61;
          goto X60QL_152;}}
      ;}
    X60QL_153: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_154);}
  X60QL_152: ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_164 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
    .a = {
      IL64(-1)}}
  );
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_165 = toOpenArray_1_I0f1kd4_ans73xenm((&X60Qx_164));
  Scalar_0_scaaox7jj X60Qx_166 = scalar_0_scaaox7jj(30.0, IL64(10));
  ErrorCode_0_sysvq0asl X60QcanRaise_13 = setItem_0_bachjlq201((&onTape_0.fld_1), X60Qx_165, (&X60Qx_166));
  if  (X60QcanRaise_13) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_62 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_164);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(onTape_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qx_142));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_139);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_135);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(t_0);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_133);
    exc_0_sysvq0asl = X60QexitExc_62;
    return X60QcanRaise_13;}
  ;
  {
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm X60Qx_169 = values_1_bachjlq201(onTape_0.fld_1);
    if  (X60Qx_169.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_63 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qx_169));
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_164);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(onTape_0);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qx_142));
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_139);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_135);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(t_0);
      eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_133);
      exc_0_sysvq0asl = X60QexitExc_63;
      return X60Qx_169.fld_0;}
    ;
    NF64* X60Qx_170 = getQ_8_Icpmxdm_ans73xenm((&X60Qx_169.fld_1.f_0), IL64(2));
    if  ((!((*X60Qx_170) == 30.0))) {
      {
        goto X60QL_168;}}
    ;
    {
      NB8 failed_6 = NIM_FALSE;
      ErrorCode_0_sysvq0asl X60Qcode_7;
      {
        {
          seq_0_Iotb7mc_alg6wab0a X60Qx_171 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
            .a = {
              IL64(-4)}}
          );
          openArray_0_Ij9i6zj_alg6wab0a X60Qx_172 = toOpenArray_1_I0f1kd4_ans73xenm((&X60Qx_171));
          Scalar_0_scaaox7jj X60Qx_173 = scalar_0_scaaox7jj(1.0, IL64(10));
          ErrorCode_0_sysvq0asl X60QcanRaise_16 = setItem_0_bachjlq201((&onTape_0.fld_1), X60Qx_172, (&X60Qx_173));
          if  (X60QcanRaise_16) {
            X60Qcode_7 = X60QcanRaise_16;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_64 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_171);
            exc_0_sysvq0asl = X60QexitExc_64;
            goto X60Qexlab_14;}
          ;
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_171);}}
      goto X60Qexend_15;
      X60Qexlab_14: ;
      {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_7 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes83qtfs1(exc_0_sysvq0asl);
          eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes83qtfs1(exc_0_sysvq0asl);
          exc_0_sysvq0asl = NIM_NIL;
          if  ((!(X60Qerr_7 != NIM_NIL))) {
            goto XC2QXB4Qcl_31;}
          ;
          XC2QXB4Qcz_32: ;
          NB8 X60Qxc_16;
          Rtti_0_sysvq0asl* X60QvtableTemp_6;
          if  (((void*)X60Qerr_7) == NIM_NIL) {
            X60Qxc_16 = NIM_TRUE;}
          else {
            X60QvtableTemp_6 = (*X60Qerr_7).d_00.Q.vt_00;
            NB8 X60Qxc_17;
            if  (IL64(2) < (*X60QvtableTemp_6).dl_0) {
              X60Qxc_17 = ((*X60QvtableTemp_6).dy_0[IL64(2)] == 3844623395ull);}
            else {
              X60Qxc_17 = NIM_FALSE;}
            ;
            X60Qxc_16 = X60Qxc_17;}
          ;
          if  ((!X60Qxc_16)) {
            goto XC2QXB4Qcl_31;}
          ;
          XC2QXB4Qct_29: ;
          {
            failed_6 = NIM_TRUE;}
          goto XC2QXB4Qce_30;
          XC2QXB4Qcl_31: ;
          {
            eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes83qtfs1(exc_0_sysvq0asl);
            exc_0_sysvq0asl = X60Qerr_7;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_65 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qx_169));
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_164);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(onTape_0);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qx_142));
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_139);
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_135);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(t_0);
            eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_133);
            exc_0_sysvq0asl = X60QexitExc_65;
            return X60Qcode_7;}
          XC2QXB4Qce_30: ;
          eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes83qtfs1(X60Qerr_7);}}
      X60Qexend_15: ;
      if  (failed_6) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_66 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qx_169));
          exc_0_sysvq0asl = X60QexitExc_66;
          goto X60QL_167;}}
      ;}
    X60QL_168: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qx_169));}
  X60QL_167: ;
  {
    seq_0_Iotb7mc_alg6wab0a X60Qx_176 = atQ_0_Igs0bam1_ans73xenm((X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
      .a = {
        IL64(3), IL64(1)}}
    );
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_177 = reshape_1_bachjlq201(onTape_0.fld_1, X60Qx_176);
    if  (X60Qx_177.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_67 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qx_177);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_176);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_164);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(onTape_0);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qx_142));
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_139);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_135);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(t_0);
      eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_133);
      exc_0_sysvq0asl = X60QexitExc_67;
      return X60Qx_177.fld_0;}
    ;
    seq_0_Iotb7mc_alg6wab0a X60Qx_178 = shape_0_bachjlq201(X60Qx_177.fld_1);
    NI64 X60Qx_179 = len_3_I12oavy1_alg6wab0a(X60Qx_178);
    if  ((!(X60Qx_179 == IL64(2)))) {
      {
        goto X60QL_175;}}
    ;
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_180 = slice_0_bachjlq201(onTape_0.fld_1, IL64(0), IL64(1), ((NI64)(IL64(-9223372036854775807) - IL64(1))), IL64(1));
      if  (X60Qx_180.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_68 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qx_180);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_178);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qx_177);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_176);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_164);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(onTape_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qx_142));
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_139);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_135);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(t_0);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_133);
        exc_0_sysvq0asl = X60QexitExc_68;
        return X60Qx_180.fld_0;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm X60Qx_181 = values_1_bachjlq201(X60Qx_180.fld_1);
      if  (X60Qx_181.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_69 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qx_181));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qx_180);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_178);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qx_177);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_176);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_164);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(onTape_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qx_142));
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_139);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_135);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(t_0);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_133);
        exc_0_sysvq0asl = X60QexitExc_69;
        return X60Qx_181.fld_0;}
      ;
      NF64* X60Qx_182 = getQ_8_Icpmxdm_ans73xenm((&X60Qx_181.fld_1.f_0), IL64(0));
      if  ((*X60Qx_182) == 20.0) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_70 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qx_181));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qx_180);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_178);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qx_177);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_176);
          exc_0_sysvq0asl = X60QexitExc_70;
          goto X60QL_174;}}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qx_181));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qx_180);}
    X60QL_175: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_178);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qx_177);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_176);}
  X60QL_174: ;
  {
    seq_0_Iotb7mc_alg6wab0a X60Qx_185 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
      .a = {
        IL64(0)}}
    );
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_186 = permuteDims_1_bachjlq201(onTape_0.fld_1, X60Qx_185);
    if  (X60Qx_186.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_71 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qx_186);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_185);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_164);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(onTape_0);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qx_142));
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_139);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_135);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(t_0);
      eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_133);
      exc_0_sysvq0asl = X60QexitExc_71;
      return X60Qx_186.fld_0;}
    ;
    X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm X60Qx_187 = values_1_bachjlq201(X60Qx_186.fld_1);
    if  (X60Qx_187.fld_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_72 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qx_187));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qx_186);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_185);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_164);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(onTape_0);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qx_142));
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_139);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_135);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(t_0);
      eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_133);
      exc_0_sysvq0asl = X60QexitExc_72;
      return X60Qx_187.fld_0;}
    ;
    NF64* X60Qx_188 = getQ_8_Icpmxdm_ans73xenm((&X60Qx_187.fld_1.f_0), IL64(1));
    if  ((!((*X60Qx_188) == 20.0))) {
      {
        goto X60QL_184;}}
    ;
    {
      seq_0_Iotb7mc_alg6wab0a X60Qx_189 = atQ_0_Igs0bam1_ans73xenm((X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
        .a = {
          IL64(2), IL64(3)}}
      );
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_190 = broadcastTo_1_bachjlq201(onTape_0.fld_1, X60Qx_189);
      if  (X60Qx_190.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_73 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qx_190);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_189);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qx_187));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qx_186);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_185);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_164);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(onTape_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qx_142));
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_139);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_135);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(t_0);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_133);
        exc_0_sysvq0asl = X60QexitExc_73;
        return X60Qx_190.fld_0;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm X60Qx_191 = values_1_bachjlq201(X60Qx_190.fld_1);
      if  (X60Qx_191.fld_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_74 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qx_191));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qx_190);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_189);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qx_187));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qx_186);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_185);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_164);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(onTape_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qx_142));
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_139);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_135);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(t_0);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_133);
        exc_0_sysvq0asl = X60QexitExc_74;
        return X60Qx_191.fld_0;}
      ;
      NI64 X60Qx_192 = len_0_val65rcmq1((&X60Qx_191.fld_1));
      if  (X60Qx_192 == IL64(6)) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_75 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qx_191));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qx_190);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_189);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qx_187));
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qx_186);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_185);
          exc_0_sysvq0asl = X60QexitExc_75;
          goto X60QL_183;}}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qx_191));
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qx_190);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_189);}
    X60QL_184: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qx_187));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qx_186);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_185);}
  X60QL_183: ;
  {
    NB8 failed_7 = NIM_FALSE;
    ErrorCode_0_sysvq0asl X60Qcode_8;
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 X60Qx_195 = strides_0_bachjlq201(onTape_0.fld_1);
        if  (X60Qx_195.fld_0) {
          X60Qcode_8 = X60Qx_195.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_76 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_tes83qtfs1(X60Qx_195);
          exc_0_sysvq0asl = X60QexitExc_76;
          goto X60Qexlab_17;}
        ;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_tes83qtfs1(X60Qx_195);}}
    goto X60Qexend_18;
    X60Qexlab_17: ;
    {
      {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_8 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes83qtfs1(exc_0_sysvq0asl);
        eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes83qtfs1(exc_0_sysvq0asl);
        exc_0_sysvq0asl = NIM_NIL;
        if  ((!(X60Qerr_8 != NIM_NIL))) {
          goto XC2QXB4Qcl_35;}
        ;
        XC2QXB4Qcz_36: ;
        NB8 X60Qxc_18;
        Rtti_0_sysvq0asl* X60QvtableTemp_7;
        if  (((void*)X60Qerr_8) == NIM_NIL) {
          X60Qxc_18 = NIM_TRUE;}
        else {
          X60QvtableTemp_7 = (*X60Qerr_8).d_00.Q.vt_00;
          NB8 X60Qxc_19;
          if  (IL64(2) < (*X60QvtableTemp_7).dl_0) {
            X60Qxc_19 = ((*X60QvtableTemp_7).dy_0[IL64(2)] == 3844623395ull);}
          else {
            X60Qxc_19 = NIM_FALSE;}
          ;
          X60Qxc_18 = X60Qxc_19;}
        ;
        if  ((!X60Qxc_18)) {
          goto XC2QXB4Qcl_35;}
        ;
        XC2QXB4Qct_33: ;
        {
          failed_7 = NIM_TRUE;}
        goto XC2QXB4Qce_34;
        XC2QXB4Qcl_35: ;
        {
          eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes83qtfs1(exc_0_sysvq0asl);
          exc_0_sysvq0asl = X60Qerr_8;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_77 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_164);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(onTape_0);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qx_142));
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_139);
          eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_135);
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(t_0);
          eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_133);
          exc_0_sysvq0asl = X60QexitExc_77;
          return X60Qcode_8;}
        XC2QXB4Qce_34: ;
        eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes83qtfs1(X60Qerr_8);}}
    X60Qexend_18: ;
    if  ((!failed_7)) {
      {
        goto X60QL_194;}}
    ;
    {
      NB8 failed_8 = NIM_FALSE;
      ErrorCode_0_sysvq0asl X60Qcode_9;
      {
        {
          X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 X60Qx_196 = offset_0_bachjlq201(onTape_0.fld_1);
          if  (X60Qx_196.fld_0) {
            X60Qcode_9 = X60Qx_196.fld_0;
            goto X60Qexlab_19;}
          ;}}
      goto X60Qexend_20;
      X60Qexlab_19: ;
      {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_9 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes83qtfs1(exc_0_sysvq0asl);
          eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes83qtfs1(exc_0_sysvq0asl);
          exc_0_sysvq0asl = NIM_NIL;
          if  ((!(X60Qerr_9 != NIM_NIL))) {
            goto XC2QXB4Qcl_39;}
          ;
          XC2QXB4Qcz_40: ;
          NB8 X60Qxc_20;
          Rtti_0_sysvq0asl* X60QvtableTemp_8;
          if  (((void*)X60Qerr_9) == NIM_NIL) {
            X60Qxc_20 = NIM_TRUE;}
          else {
            X60QvtableTemp_8 = (*X60Qerr_9).d_00.Q.vt_00;
            NB8 X60Qxc_21;
            if  (IL64(2) < (*X60QvtableTemp_8).dl_0) {
              X60Qxc_21 = ((*X60QvtableTemp_8).dy_0[IL64(2)] == 3844623395ull);}
            else {
              X60Qxc_21 = NIM_FALSE;}
            ;
            X60Qxc_20 = X60Qxc_21;}
          ;
          if  ((!X60Qxc_20)) {
            goto XC2QXB4Qcl_39;}
          ;
          XC2QXB4Qct_37: ;
          {
            failed_8 = NIM_TRUE;}
          goto XC2QXB4Qce_38;
          XC2QXB4Qcl_39: ;
          {
            eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes83qtfs1(exc_0_sysvq0asl);
            exc_0_sysvq0asl = X60Qerr_9;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_78 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_164);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(onTape_0);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qx_142));
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_139);
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_135);
            eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(t_0);
            eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_133);
            exc_0_sysvq0asl = X60QexitExc_78;
            return X60Qcode_9;}
          XC2QXB4Qce_38: ;
          eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes83qtfs1(X60Qerr_9);}}
      X60Qexend_20: ;
      if  (failed_8) {
        {
          goto X60QL_193;}}
      ;}
    X60QL_194: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );}
  X60QL_193: ;
  {
    NB8 X60Qx_199 = writeable_0_bachjlq201(onTape_0.fld_1);
    if  ((!X60Qx_199)) {
      {
        goto X60QL_198;}}
    ;
    {
      NB8 X60Qx_200 = sharesMemory_0_bachjlq201(onTape_0.fld_1, onTape_0.fld_1);
      if  ((!X60Qx_200)) {
        {
          goto X60QL_197;}}
      ;}
    X60QL_198: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );}
  X60QL_197: ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_201 = copy_0_bachjlq201(onTape_0.fld_1);
  if  (X60Qx_201.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_79 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qx_201);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_164);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(onTape_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qx_142));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_139);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_135);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(t_0);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_133);
    exc_0_sysvq0asl = X60QexitExc_79;
    return X60Qx_201.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm X60Qx_202 = values_1_bachjlq201(X60Qx_201.fld_1);
  if  (X60Qx_202.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_80 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qx_202));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qx_201);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_164);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(onTape_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qx_142));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_139);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_135);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(t_0);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_133);
    exc_0_sysvq0asl = X60QexitExc_80;
    return X60Qx_202.fld_0;}
  ;
  NF64* X60Qx_203 = getQ_8_Icpmxdm_ans73xenm((&X60Qx_202.fld_1.f_0), IL64(1));
  if  ((!((*X60Qx_203) == 20.0))) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  NB8 failed_9 = NIM_FALSE;
  ErrorCode_0_sysvq0asl X60Qcode_10;
  {
    {
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_22 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(t_0.fld_1);
      X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qxc_23 = eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(onTape_0.fld_1);
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_204 = plusQ_0_opeox9hqg(X60Qxc_22, X60Qxc_23);
      if  (X60Qx_204.fld_0) {
        X60Qcode_10 = X60Qx_204.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_81 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qx_204);
        exc_0_sysvq0asl = X60QexitExc_81;
        goto X60Qexlab_21;}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qx_204);}}
  goto X60Qexend_22;
  X60Qexlab_21: ;
  {
    {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_10 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes83qtfs1(exc_0_sysvq0asl);
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes83qtfs1(exc_0_sysvq0asl);
      exc_0_sysvq0asl = NIM_NIL;
      if  ((!(X60Qerr_10 != NIM_NIL))) {
        goto XC2QXB4Qcl_43;}
      ;
      XC2QXB4Qcz_44: ;
      NB8 X60Qxc_24;
      Rtti_0_sysvq0asl* X60QvtableTemp_9;
      if  (((void*)X60Qerr_10) == NIM_NIL) {
        X60Qxc_24 = NIM_TRUE;}
      else {
        X60QvtableTemp_9 = (*X60Qerr_10).d_00.Q.vt_00;
        NB8 X60Qxc_25;
        if  (IL64(2) < (*X60QvtableTemp_9).dl_0) {
          X60Qxc_25 = ((*X60QvtableTemp_9).dy_0[IL64(2)] == 3844623395ull);}
        else {
          X60Qxc_25 = NIM_FALSE;}
        ;
        X60Qxc_24 = X60Qxc_25;}
      ;
      if  ((!X60Qxc_24)) {
        goto XC2QXB4Qcl_43;}
      ;
      XC2QXB4Qct_41: ;
      {
        failed_9 = NIM_TRUE;}
      goto XC2QXB4Qce_42;
      XC2QXB4Qcl_43: ;
      {
        eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes83qtfs1(exc_0_sysvq0asl);
        exc_0_sysvq0asl = X60Qerr_10;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_82 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qx_202));
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qx_201);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_164);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(onTape_0);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qx_142));
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_139);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_135);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(t_0);
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_133);
        exc_0_sysvq0asl = X60QexitExc_82;
        return X60Qcode_10;}
      XC2QXB4Qce_42: ;
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes83qtfs1(X60Qerr_10);}}
  X60Qexend_22: ;
  if  ((!failed_9)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_205 = to_0_bachjlq201(onTape_0.fld_1, IL64(0));
  if  (X60Qx_205.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_83 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qx_205);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qx_202));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qx_201);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_164);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(onTape_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qx_142));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_139);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_135);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(t_0);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_133);
    exc_0_sysvq0asl = X60QexitExc_83;
    return X60Qx_205.fld_0;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_8 = t_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1((&t_0.fld_1));
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* X60Qtmp_9 = X60Qx_205.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1((&X60Qx_205.fld_1));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_206 = plusQ_0_opeox9hqg(X60Qtmp_8, X60Qtmp_9);
  if  (X60Qx_206.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_84 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qx_206);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qx_205);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qx_202));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qx_201);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_164);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(onTape_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qx_142));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_139);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_135);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(t_0);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_133);
    exc_0_sysvq0asl = X60QexitExc_84;
    return X60Qx_206.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm X60Qx_207 = values_1_bachjlq201(X60Qx_206.fld_1);
  if  (X60Qx_207.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_85 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qx_207));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qx_206);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qx_205);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qx_202));
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qx_201);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_164);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(onTape_0);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qx_142));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_139);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_135);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(t_0);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_133);
    exc_0_sysvq0asl = X60QexitExc_85;
    return X60Qx_207.fld_0;}
  ;
  NF64* X60Qx_208 = getQ_8_Icpmxdm_ans73xenm((&X60Qx_207.fld_1.f_0), IL64(1));
  if  ((!((*X60Qx_208) == 40.0))) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_86 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qx_207));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qx_206);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qx_205);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qx_202));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qx_201);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_164);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(onTape_0);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1((&X60Qx_142));
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_139);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_135);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(t_0);
  eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_133);
  exc_0_sysvq0asl = X60QexitExc_86;
  return IL64(0);}
NB8 isStored_0_I0jnwgb1_tes83qtfs1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_41){
  NB8 result_17;
  result_17 = NIM_TRUE;
  return result_17;}
NB8 isElementwise_0_I55174n_tes83qtfs1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_42){
  NB8 result_18;
  result_18 = NIM_TRUE;
  return result_18;}
NB8 isIndexed_0_I54xzjp_tes83qtfs1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_43){
  NB8 result_19;
  result_19 = NIM_TRUE;
  return result_19;}
NB8 isViewed_0_Iww2rd31_tes83qtfs1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_44){
  NB8 result_20;
  result_20 = NIM_TRUE;
  return result_20;}
NB8 isShaped_0_Isqilah_tes83qtfs1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_45){
  NB8 result_21;
  result_21 = NIM_TRUE;
  return result_21;}
NB8 isReduced_0_Ijiblns1_tes83qtfs1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_46){
  NB8 result_22;
  result_22 = NIM_TRUE;
  return result_22;}
NB8 isArranged_0_Idrremm_tes83qtfs1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_47){
  NB8 result_23;
  result_23 = NIM_TRUE;
  return result_23;}
NB8 isMultiplied_0_Iels40s_tes83qtfs1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_48){
  NB8 result_24;
  result_24 = NIM_TRUE;
  return result_24;}
NB8 isMasked_0_Iw33u56_tes83qtfs1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_49){
  NB8 result_25;
  result_25 = NIM_TRUE;
  return result_25;}
NB8 isReused_0_Iyti40k_tes83qtfs1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_50){
  NB8 result_26;
  result_26 = NIM_TRUE;
  return result_26;}
NB8 isStored_0_I3rcxxr_tes83qtfs1(TapeArray_0_tap0nnptj1 a_51){
  NB8 result_27;
  result_27 = NIM_TRUE;
  return result_27;}
NB8 isElementwise_0_I6uyv0x1_tes83qtfs1(TapeArray_0_tap0nnptj1 a_52){
  NB8 result_28;
  result_28 = NIM_TRUE;
  return result_28;}
NB8 isShaped_0_I479od51_tes83qtfs1(TapeArray_0_tap0nnptj1 a_53){
  NB8 result_29;
  result_29 = NIM_TRUE;
  return result_29;}
NB8 isReduced_0_Icb0diy1_tes83qtfs1(TapeArray_0_tap0nnptj1 a_54){
  NB8 result_30;
  result_30 = NIM_TRUE;
  return result_30;}
NB8 isArranged_0_I3vfr1h1_tes83qtfs1(TapeArray_0_tap0nnptj1 a_55){
  NB8 result_31;
  result_31 = NIM_TRUE;
  return result_31;}
NB8 isMultiplied_0_Irz5apr_tes83qtfs1(TapeArray_0_tap0nnptj1 a_56){
  NB8 result_32;
  result_32 = NIM_TRUE;
  return result_32;}
NB8 isMasked_0_Ihifd6u_tes83qtfs1(TapeArray_0_tap0nnptj1 a_57){
  NB8 result_33;
  result_33 = NIM_TRUE;
  return result_33;}
NB8 isStored_0_Iv754ck1_tes83qtfs1(Bare_0_tes83qtfs1 a_59){
  NB8 result_35;
  result_35 = NIM_TRUE;
  return result_35;}
void eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tes83qtfs1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* dest_0){
  if  (dest_0) {
    NB8 X60Qx_0 = arcDec_0_sysvq0asl((&(*dest_0).r_00));
    if  (X60Qx_0) {
      eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*dest_0).d_00));
      deallocFixed_0_sysvq0asl(dest_0);}
    ;}
  ;}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_364 = dest_0.fld_1;
    {
      if  (destX60Qh_364) {
        NB8 X60QxX60Qh_365 = arcDec_0_sysvq0asl((&(*destX60Qh_364).r_00));
        if  (X60QxX60Qh_365) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_364).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_364);}
        ;}
      ;
      returnLabelX60Qh_366: ;}}}
void eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** dest_0){
  (*dest_0) = NIM_NIL;}
X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* eQdupQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_tes83qtfs1(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* src_0){
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0;
  if  (src_0) {
    arcInc_0_sysvq0asl((&(*src_0).r_00));}
  ;
  dest_0 = src_0;
  return dest_0;}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_tes83qtfs1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm* dest_0){
  eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*dest_0).fld_1));}
void eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes83qtfs1(X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* dest_0){
  if  (dest_0) {
    NB8 X60Qx_1 = arcDec_0_sysvq0asl((&(*dest_0).r_00));
    if  (X60Qx_1) {
      Exception_0_sysvq0asl* X60QvtableTemp_10 = (&(*dest_0).d_00);
      ((X60Qt_0_ISX45xceptionX2e0X2esysvq0aslSEAnimcallZAfalseZAR39_ask8eew22)(*(*X60QvtableTemp_10).Q.vt_00).mt_0[IL64(0)])((&(*X60QvtableTemp_10)));
      deallocFixed_0_sysvq0asl(dest_0);}
    ;}
  ;}
X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes83qtfs1(X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* src_0){
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* dest_0;
  if  (src_0) {
    arcInc_0_sysvq0asl((&(*src_0).r_00));}
  ;
  dest_0 = src_0;
  return dest_0;}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_tes83qtfs1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 dest_0){
  eQdestroy_1_Iez2nr5_alg6wab0a(dest_0.fld_1);}
N_NOINLINE void X60Qini_0_tes83qtfs1(void){
  if (X60QiniGuard_0_tes83qtfs1){
    return;}
  X60QiniGuard_0_tes83qtfs1 = NIM_TRUE;
  X60Qini_0_sysvq0asl();
  X60Qini_0_syn1lfpjv();
  X60Qini_0_vfsc9jn7();
  X60Qini_0_nifrvbbuv();
  X60Qini_0_nim09iemr();
  {
    X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60Qx_2 = emptyCpuArray_0_cpuy20tdr1();
    NB8 X60Qx_3 = isStored_0_I0jnwgb1_tes83qtfs1(X60Qx_2);
    if  ((!X60Qx_3)) {
      {
        goto X60QL_1;}}
    ;
    {
      X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60Qx_4 = emptyCpuArray_0_cpuy20tdr1();
      NB8 X60Qx_5 = isElementwise_0_I55174n_tes83qtfs1(X60Qx_4);
      if  ((!X60Qx_5)) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_0 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tes83qtfs1(X60Qx_4);
          exc_0_sysvq0asl = X60QexitExc_0;
          goto X60QL_1;}}
      ;
      eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tes83qtfs1(X60Qx_4);}
    {
      X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60Qx_6 = emptyCpuArray_0_cpuy20tdr1();
      NB8 X60Qx_7 = isIndexed_0_I54xzjp_tes83qtfs1(X60Qx_6);
      if  (X60Qx_7) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_1 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tes83qtfs1(X60Qx_6);
          eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tes83qtfs1(X60Qx_2);
          exc_0_sysvq0asl = X60QexitExc_1;
          goto X60QL_0;}}
      ;
      eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tes83qtfs1(X60Qx_6);}
    X60QL_1: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );
    eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tes83qtfs1(X60Qx_2);}
  X60QL_0: ;
  {
    X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60Qx_10 = emptyCpuArray_0_cpuy20tdr1();
    NB8 X60Qx_11 = isViewed_0_Iww2rd31_tes83qtfs1(X60Qx_10);
    if  ((!X60Qx_11)) {
      {
        goto X60QL_9;}}
    ;
    {
      X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60Qx_12 = emptyCpuArray_0_cpuy20tdr1();
      NB8 X60Qx_13 = isShaped_0_Isqilah_tes83qtfs1(X60Qx_12);
      if  ((!X60Qx_13)) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_2 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tes83qtfs1(X60Qx_12);
          exc_0_sysvq0asl = X60QexitExc_2;
          goto X60QL_9;}}
      ;
      eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tes83qtfs1(X60Qx_12);}
    {
      X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60Qx_14 = emptyCpuArray_0_cpuy20tdr1();
      NB8 X60Qx_15 = isReduced_0_Ijiblns1_tes83qtfs1(X60Qx_14);
      if  (X60Qx_15) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_3 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tes83qtfs1(X60Qx_14);
          eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tes83qtfs1(X60Qx_10);
          exc_0_sysvq0asl = X60QexitExc_3;
          goto X60QL_8;}}
      ;
      eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tes83qtfs1(X60Qx_14);}
    X60QL_9: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );
    eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tes83qtfs1(X60Qx_10);}
  X60QL_8: ;
  {
    X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60Qx_18 = emptyCpuArray_0_cpuy20tdr1();
    NB8 X60Qx_19 = isArranged_0_Idrremm_tes83qtfs1(X60Qx_18);
    if  ((!X60Qx_19)) {
      {
        goto X60QL_17;}}
    ;
    {
      X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60Qx_20 = emptyCpuArray_0_cpuy20tdr1();
      NB8 X60Qx_21 = isMultiplied_0_Iels40s_tes83qtfs1(X60Qx_20);
      if  ((!X60Qx_21)) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_4 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tes83qtfs1(X60Qx_20);
          exc_0_sysvq0asl = X60QexitExc_4;
          goto X60QL_17;}}
      ;
      eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tes83qtfs1(X60Qx_20);}
    {
      X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60Qx_22 = emptyCpuArray_0_cpuy20tdr1();
      NB8 X60Qx_23 = isMasked_0_Iw33u56_tes83qtfs1(X60Qx_22);
      if  (X60Qx_23) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_5 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tes83qtfs1(X60Qx_22);
          eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tes83qtfs1(X60Qx_18);
          exc_0_sysvq0asl = X60QexitExc_5;
          goto X60QL_16;}}
      ;
      eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tes83qtfs1(X60Qx_22);}
    X60QL_17: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );
    eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tes83qtfs1(X60Qx_18);}
  X60QL_16: ;
  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60Qx_24 = emptyCpuArray_0_cpuy20tdr1();
  NB8 X60Qx_25 = isReused_0_Iyti40k_tes83qtfs1(X60Qx_24);
  if  ((!X60Qx_25)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  {
    TapeArray_0_tap0nnptj1 X60Qx_28 = emptyTapeArray_0_tap0nnptj1();
    NB8 X60Qx_29 = isStored_0_I3rcxxr_tes83qtfs1(X60Qx_28);
    if  ((!X60Qx_29)) {
      {
        goto X60QL_27;}}
    ;
    {
      TapeArray_0_tap0nnptj1 X60Qx_30 = emptyTapeArray_0_tap0nnptj1();
      NB8 X60Qx_31 = isElementwise_0_I6uyv0x1_tes83qtfs1(X60Qx_30);
      if  (X60Qx_31) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_6 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qx_30);
          eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qx_28);
          exc_0_sysvq0asl = X60QexitExc_6;
          goto X60QL_26;}}
      ;
      eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qx_30);}
    X60QL_27: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );
    eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qx_28);}
  X60QL_26: ;
  {
    TapeArray_0_tap0nnptj1 X60Qx_34 = emptyTapeArray_0_tap0nnptj1();
    NB8 X60Qx_35 = isShaped_0_I479od51_tes83qtfs1(X60Qx_34);
    if  ((!X60Qx_35)) {
      {
        goto X60QL_33;}}
    ;
    {
      TapeArray_0_tap0nnptj1 X60Qx_36 = emptyTapeArray_0_tap0nnptj1();
      NB8 X60Qx_37 = isReduced_0_Icb0diy1_tes83qtfs1(X60Qx_36);
      if  (X60Qx_37) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_7 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qx_36);
          eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qx_34);
          exc_0_sysvq0asl = X60QexitExc_7;
          goto X60QL_32;}}
      ;
      eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qx_36);}
    X60QL_33: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );
    eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qx_34);}
  X60QL_32: ;
  {
    TapeArray_0_tap0nnptj1 X60Qx_40 = emptyTapeArray_0_tap0nnptj1();
    NB8 X60Qx_41 = isArranged_0_I3vfr1h1_tes83qtfs1(X60Qx_40);
    if  ((!X60Qx_41)) {
      {
        goto X60QL_39;}}
    ;
    {
      TapeArray_0_tap0nnptj1 X60Qx_42 = emptyTapeArray_0_tap0nnptj1();
      NB8 X60Qx_43 = isMultiplied_0_Irz5apr_tes83qtfs1(X60Qx_42);
      if  ((!X60Qx_43)) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_8 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qx_42);
          exc_0_sysvq0asl = X60QexitExc_8;
          goto X60QL_39;}}
      ;
      eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qx_42);}
    {
      TapeArray_0_tap0nnptj1 X60Qx_44 = emptyTapeArray_0_tap0nnptj1();
      NB8 X60Qx_45 = isMasked_0_Ihifd6u_tes83qtfs1(X60Qx_44);
      if  (X60Qx_45) {
        {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_9 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qx_44);
          eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qx_40);
          exc_0_sysvq0asl = X60QexitExc_9;
          goto X60QL_38;}}
      ;
      eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qx_44);}
    X60QL_39: ;
    failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    );
    eQdestroyQ_SX54apeX41rrayX2e0X2etap0nnptj1_0_tap0nnptj1(X60Qx_40);}
  X60QL_38: ;
  NB8 X60Qx_49 = isStored_0_Iv754ck1_tes83qtfs1((Bare_0_tes83qtfs1){
    .n_0 = IL64(3)}
  );
  if  ((!X60Qx_49)) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  ErrorCode_0_sysvq0asl X60Qcode_11;
  {
    {
      ErrorCode_0_sysvq0asl X60QcanRaise_2 = main_0_tes83qtfs1();
      if  (X60QcanRaise_2) {
        X60Qcode_11 = X60QcanRaise_2;
        goto X60Qexlab_0;}
      ;}}
  goto X60Qexend_1;
  X60Qexlab_0: ;
  {
    {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60Qerr_11 = eQdupQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes83qtfs1(exc_0_sysvq0asl);
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes83qtfs1(exc_0_sysvq0asl);
      exc_0_sysvq0asl = NIM_NIL;
      X60Qt_0_IArefSX41rrayX45rrorX2eX4fbjX2e0X2efaignbvsy1_ask8eew22* e_0 = ((X60Qt_0_IArefSX41rrayX45rrorX2eX4fbjX2e0X2efaignbvsy1_ask8eew22*)X60Qerr_11);
      if  ((!NIM_FALSE)) {
        {
          failedAssertImpl_0_assy765wm((*e_0).d_00.Q.msg_0);}}
      ;
      eQdestroyQ_ArefSX45xceptionX2e0X2esysvq0asl_0_tes83qtfs1(X60Qerr_11);}}
  X60Qexend_1: ;
  eQdestroyQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_tes83qtfs1(X60Qx_24);}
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
