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
typedef struct TallyArray_0_talxns6pf1 TallyArray_0_talxns6pf1;
typedef struct X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs;
typedef struct Rtti_0_sysvq0asl Rtti_0_sysvq0asl;
typedef struct LongString_0_sysvq0asl LongString_0_sysvq0asl;
typedef struct TallyArray_0_talxns6pf1{
  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* inner_0;
  NI64 asked_0;}
TallyArray_0_talxns6pf1;
typedef struct seq_0_Iotb7mc_alg6wab0a{
  NI64 len_0;
  NI64* data_0;}
seq_0_Iotb7mc_alg6wab0a;
typedef struct openArray_0_Ij9i6zj_alg6wab0a{
  NI64* a_0;
  NI64 len_0;}
openArray_0_Ij9i6zj_alg6wab0a;
typedef struct seq_0_In3r4xp_dis5o5k5u1{
  NI64 len_0;
  TallyArray_0_talxns6pf1* data_0;}
seq_0_In3r4xp_dis5o5k5u1;
typedef struct seq_0_Ivxj9fw_bufycwoyy1{
  NI64 len_0;
  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** data_0;}
seq_0_Ivxj9fw_bufycwoyy1;
typedef struct openArray_0_Icskuul1_talxns6pf1{
  TallyArray_0_talxns6pf1* a_0;
  NI64 len_0;}
openArray_0_Icskuul1_talxns6pf1;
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
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1{
  ErrorCode_0_sysvq0asl fld_0;
  TallyArray_0_talxns6pf1 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1{
  ErrorCode_0_sysvq0asl fld_0;
  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1;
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
typedef N_NIMCALL_PTR(void,  X60Qt_0_IAiS64ZSEAnimcallZAfalseZAR17_sysvq0asl)(NI64);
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
typedef struct LongString_0_sysvq0asl{
  NI64 fullLen_0;
  NI64 rc_0;
  NI64 capImpl_0;
  NC8 data_0[];}
LongString_0_sysvq0asl;
void eQwasmovedQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(TallyArray_0_talxns6pf1* dest_0);
X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* eQdupQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_talxns6pf1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* src_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_talxns6pf1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 dest_0);
extern X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* emptyCpuArray_0_cpuy20tdr1(void);
extern DType_0_dtyez3dct1 dtype_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_0);
extern seq_0_Iotb7mc_alg6wab0a shape_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_1);
extern ErrorCode_0_sysvq0asl load_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** a_2, Values_0_val65rcmq1* v_0);
extern void eQwasmovedQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1(Values_0_val65rcmq1* dest_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm values_1_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_3);
extern __thread X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* exc_0_sysvq0asl;
extern void eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1(Values_0_val65rcmq1* dest_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 copy_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_4);
static inline NB8 arcDec_0_sysvq0asl(NI64* memLoc_1);
extern void eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1(CpuArray_Obj_0_bufycwoyy1* dest_0);
extern void deallocFixed_0_sysvq0asl(void* p_30);
static inline void arcInc_0_sysvq0asl(NI64* memLoc_0);
extern ErrorCode_0_sysvq0asl fill_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** a_32, DType_0_dtyez3dct1 dtype_0, seq_0_Iotb7mc_alg6wab0a shape_3, Scalar_0_scaaox7jj* s_2);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 unary_0_cpuy20tdr1(UnaryOp_0_opsouyxpu op_1, X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_7);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 binary_0_cpuy20tdr1(BinaryOp_0_opsouyxpu op_4, X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_12, X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* b_2);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 astype_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_13, DType_0_dtyez3dct1 to_0, NB8 copy_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 select_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* c_5, X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_33, X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* b_7);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53calarX2e0X2escaaox7jj_bachjlq201 item_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_15, openArray_0_Ij9i6zj_alg6wab0a index_1);
extern ErrorCode_0_sysvq0asl setItem_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** a_18, openArray_0_Ij9i6zj_alg6wab0a index_2, Scalar_0_scaaox7jj* s_1);
extern ErrorCode_0_sysvq0asl write_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** a_24, X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* b_5);
extern ErrorCode_0_sysvq0asl scatter_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** a_42, X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* places_1, NI64 axis_8, NI64 axes_3, X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* b_12);
extern NB8 writeable_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_16);
extern void lock_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** a_17);
extern seq_0_Iotb7mc_alg6wab0a strides_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_19);
extern NI64 offset_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_20);
extern NB8 sharesMemory_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_22, X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* b_3);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm memory_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_21);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 reshape_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_26, seq_0_Iotb7mc_alg6wab0a shape_1, CopyMode_0_shahzjeb5 mode_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 permute_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_27, seq_0_Iotb7mc_alg6wab0a axes_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 slice_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_28, NI64 axis_0, NI64 start_0, NI64 stop_0, NI64 step_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 pick_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_29, NI64 axis_1, NI64 at_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 broadcastTo_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_30, seq_0_Iotb7mc_alg6wab0a shape_2);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 diagonal_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_31, NI64 offset_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 reduce_0_cpuy20tdr1(ReduceOp_0_opsouyxpu op_8, X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_36, seq_0_Iotb7mc_alg6wab0a axes_1, NB8 keepdims_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 scan_0_cpuy20tdr1(ReduceOp_0_opsouyxpu op_9, X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_37, NI64 axis_4);
extern NI64 allocatedSize_0_sysvq0asl(void* p_29);
static inline NI64 recalcCap_0_sysvq0asl(NI64 oldCap_0, NI64 addedElements_0);
extern void* realloc_1_sysvq0asl(void* p_27, NI64 size_34);
extern X60Qt_0_IAiS64ZSEAnimcallZAfalseZAR17_sysvq0asl oomHandler_0_sysvq0asl;
static inline void seqFenceExit_0_sysvq0asl(NB8 fenced_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 join_0_cpuy20tdr1(seq_0_Ivxj9fw_bufycwoyy1 parts_0, NI64 axis_5);
extern void dealloc_1_sysvq0asl(void* p_28);
extern void eQdestroy_1_I14zl9l1_bufycwoyy1(seq_0_Ivxj9fw_bufycwoyy1 s_35);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 take_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_39, X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* indices_0, NI64 axis_6);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 sort_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_43, NI64 axis_9, NB8 descending_1);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 argsort_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_44, NI64 axis_10, NB8 descending_2);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 search_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_45, X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* probes_0, NB8 right_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 matrixProduct_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_46, X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* b_13);
extern ErrorCode_0_sysvq0asl writeWhere_0_cpuy20tdr1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** a_34, X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* mask_0, X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* b_8);
NU16 const tallyCapabilities_0_talxns6pf1 = ((NU16)255ull);
TallyArray_0_talxns6pf1 emptyTallyArray_0_talxns6pf1(void){
  TallyArray_0_talxns6pf1 result_0;
  {
    {
      {
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_3 = (&(*(&result_0)).inner_0);
        {
          (*destX60Qh_3) = NIM_NIL;
          returnLabelX60Qh_4: ;}}
      returnLabelX60Qh_2: ;}}
  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60Qx_0 = emptyCpuArray_0_cpuy20tdr1();
  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60Qtmp_0 = X60Qx_0;
  result_0 = (TallyArray_0_talxns6pf1){
    .inner_0 = X60Qtmp_0, .asked_0 = IL64(0)}
  ;
  return result_0;}
NI64 upTo_0_talxns6pf1(NI64 asked_0){
  NI64 result_1;
  NI64 X60Qx_1;
  if  (((NI64)IL64(1000000)) < asked_0) {
    {
      X60Qx_1 = ((NI64)IL64(1000000));}}
  else {
    {
      X60Qx_1 = asked_0;}}
  ;
  result_1 = X60Qx_1;
  return result_1;}
DType_0_dtyez3dct1 dtype_0_talxns6pf1(TallyArray_0_talxns6pf1 a_0){
  DType_0_dtyez3dct1 result_3;
  result_3 = dtype_0_cpuy20tdr1(a_0.inner_0);
  return result_3;}
seq_0_Iotb7mc_alg6wab0a shape_0_talxns6pf1(TallyArray_0_talxns6pf1 a_1){
  seq_0_Iotb7mc_alg6wab0a result_4;
  {
    {
      (*(&result_4)).len_0 = IL64(0);
      (*(&result_4)).data_0 = NIM_NIL;
      returnLabelX60Qh_17: ;}}
  result_4 = shape_0_cpuy20tdr1(a_1.inner_0);
  return result_4;}
ErrorCode_0_sysvq0asl load_0_talxns6pf1(TallyArray_0_talxns6pf1* a_2, Values_0_val65rcmq1* v_0){
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = load_0_cpuy20tdr1((&(*a_2).inner_0), (&(*v_0)));
  if  (X60QcanRaise_0) {
    return X60QcanRaise_0;}
  ;
  (*a_2).asked_0 = IL64(0);
  return IL64(0);}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm values_1_talxns6pf1(TallyArray_0_talxns6pf1 a_3){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm result_5;
  {
    {
      eQwasmovedQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&result_5)).fld_1));
      returnLabelX60Qh_19: ;}}
  result_5.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm X60QcanRaise_0 = values_1_cpuy20tdr1(a_3.inner_0);
  if  (X60QcanRaise_0.fld_0) {
    result_5.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_0 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&X60QcanRaise_0)).fld_1));
        returnLabelX60Qh_21: ;}}
    exc_0_sysvq0asl = X60QexitExc_0;
    return result_5;}
  ;
  Values_0_val65rcmq1* X60Qlhs_1 = (&result_5.fld_1);
  eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*X60Qlhs_1)));
  (*X60Qlhs_1) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_1 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&X60QcanRaise_0)).fld_1));
      returnLabelX60Qh_23: ;}}
  exc_0_sysvq0asl = X60QexitExc_1;
  return result_5;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 copy_0_talxns6pf1(TallyArray_0_talxns6pf1 a_4){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 result_6;
  {
    {
      {
        TallyArray_0_talxns6pf1* destX60Qh_26 = (&(*(&result_6)).fld_1);
        {
          {
            X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_28 = (&(*destX60Qh_26).inner_0);
            {
              (*destX60Qh_28) = NIM_NIL;
              returnLabelX60Qh_29: ;}}
          returnLabelX60Qh_27: ;}}
      returnLabelX60Qh_25: ;}}
  result_6.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 X60Qx_3 = copy_0_cpuy20tdr1(a_4.inner_0);
  if  (X60Qx_3.fld_0) {
    result_6.fld_0 = X60Qx_3.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_2 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_32 = X60Qx_3.fld_1;
          {
            if  (destX60Qh_32) {
              NB8 X60QxX60Qh_33 = arcDec_0_sysvq0asl((&(*destX60Qh_32).r_00));
              if  (X60QxX60Qh_33) {
                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_32).d_00));
                deallocFixed_0_sysvq0asl(destX60Qh_32);}
              ;}
            ;
            returnLabelX60Qh_34: ;}}
        returnLabelX60Qh_31: ;}}
    exc_0_sysvq0asl = X60QexitExc_2;
    return result_6;}
  ;
  TallyArray_0_talxns6pf1* X60Qlhs_2 = (&result_6.fld_1);
  {
    TallyArray_0_talxns6pf1 destX60Qh_35 = (*X60Qlhs_2);
    {
      {
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_37 = destX60Qh_35.inner_0;
        {
          if  (destX60Qh_37) {
            NB8 X60QxX60Qh_38 = arcDec_0_sysvq0asl((&(*destX60Qh_37).r_00));
            if  (X60QxX60Qh_38) {
              eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_37).d_00));
              deallocFixed_0_sysvq0asl(destX60Qh_37);}
            ;}
          ;
          returnLabelX60Qh_39: ;}}
      returnLabelX60Qh_36: ;}}
  TallyArray_0_talxns6pf1 X60Qxc_1;
  {
    X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* innerX60Qh_40 = X60Qx_3.fld_1;
    NI64 askedX60Qh_41 = a_4.asked_0;
    {
      {
        {
          {
            X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_48 = (&(*(&X60Qxc_1)).inner_0);
            {
              (*destX60Qh_48) = NIM_NIL;
              returnLabelX60Qh_49: ;}}
          returnLabelX60Qh_47: ;}}
      NI64 X60QxX60Qh_43;
      {
        {
          if  (((NI64)IL64(1000000)) < ((NI64)(askedX60Qh_41 + IL64(1)))) {
            {
              X60QxX60Qh_43 = ((NI64)IL64(1000000));}}
          else {
            {
              X60QxX60Qh_43 = ((NI64)(askedX60Qh_41 + IL64(1)));}}
          ;
          returnLabelX60Qh_53: ;}}
      X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60QxcX60Qh_44;
      {
        {
          if  (innerX60Qh_40) {
            arcInc_0_sysvq0asl((&(*innerX60Qh_40).r_00));}
          ;
          X60QxcX60Qh_44 = innerX60Qh_40;
          returnLabelX60Qh_56: ;}}
      X60Qxc_1 = (TallyArray_0_talxns6pf1){
        .inner_0 = X60QxcX60Qh_44, .asked_0 = X60QxX60Qh_43}
      ;
      returnLabelX60Qh_45: ;}}
  (*X60Qlhs_2) = X60Qxc_1;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_3 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_59 = X60Qx_3.fld_1;
        {
          if  (destX60Qh_59) {
            NB8 X60QxX60Qh_60 = arcDec_0_sysvq0asl((&(*destX60Qh_59).r_00));
            if  (X60QxX60Qh_60) {
              eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_59).d_00));
              deallocFixed_0_sysvq0asl(destX60Qh_59);}
            ;}
          ;
          returnLabelX60Qh_61: ;}}
      returnLabelX60Qh_58: ;}}
  exc_0_sysvq0asl = X60QexitExc_3;
  return result_6;}
ErrorCode_0_sysvq0asl fill_0_talxns6pf1(TallyArray_0_talxns6pf1* a_5, DType_0_dtyez3dct1 dtype_0, seq_0_Iotb7mc_alg6wab0a shape_0, Scalar_0_scaaox7jj* s_0){
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = fill_0_cpuy20tdr1((&(*a_5).inner_0), dtype_0, shape_0, (&(*s_0)));
  if  (X60QcanRaise_0) {
    return X60QcanRaise_0;}
  ;
  (*a_5).asked_0 = IL64(0);
  return IL64(0);}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 unary_0_talxns6pf1(UnaryOp_0_opsouyxpu op_0, TallyArray_0_talxns6pf1 a_6){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 result_7;
  {
    {
      {
        TallyArray_0_talxns6pf1* destX60Qh_64 = (&(*(&result_7)).fld_1);
        {
          {
            X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_66 = (&(*destX60Qh_64).inner_0);
            {
              (*destX60Qh_66) = NIM_NIL;
              returnLabelX60Qh_67: ;}}
          returnLabelX60Qh_65: ;}}
      returnLabelX60Qh_63: ;}}
  result_7.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 X60Qx_4 = unary_0_cpuy20tdr1(op_0, a_6.inner_0);
  if  (X60Qx_4.fld_0) {
    result_7.fld_0 = X60Qx_4.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_4 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_70 = X60Qx_4.fld_1;
          {
            if  (destX60Qh_70) {
              NB8 X60QxX60Qh_71 = arcDec_0_sysvq0asl((&(*destX60Qh_70).r_00));
              if  (X60QxX60Qh_71) {
                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_70).d_00));
                deallocFixed_0_sysvq0asl(destX60Qh_70);}
              ;}
            ;
            returnLabelX60Qh_72: ;}}
        returnLabelX60Qh_69: ;}}
    exc_0_sysvq0asl = X60QexitExc_4;
    return result_7;}
  ;
  TallyArray_0_talxns6pf1* X60Qlhs_3 = (&result_7.fld_1);
  {
    TallyArray_0_talxns6pf1 destX60Qh_73 = (*X60Qlhs_3);
    {
      {
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_75 = destX60Qh_73.inner_0;
        {
          if  (destX60Qh_75) {
            NB8 X60QxX60Qh_76 = arcDec_0_sysvq0asl((&(*destX60Qh_75).r_00));
            if  (X60QxX60Qh_76) {
              eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_75).d_00));
              deallocFixed_0_sysvq0asl(destX60Qh_75);}
            ;}
          ;
          returnLabelX60Qh_77: ;}}
      returnLabelX60Qh_74: ;}}
  TallyArray_0_talxns6pf1 X60Qxc_2;
  {
    X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* innerX60Qh_78 = X60Qx_4.fld_1;
    NI64 askedX60Qh_79 = a_6.asked_0;
    {
      {
        {
          {
            X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_86 = (&(*(&X60Qxc_2)).inner_0);
            {
              (*destX60Qh_86) = NIM_NIL;
              returnLabelX60Qh_87: ;}}
          returnLabelX60Qh_85: ;}}
      NI64 X60QxX60Qh_81;
      {
        {
          if  (((NI64)IL64(1000000)) < ((NI64)(askedX60Qh_79 + IL64(1)))) {
            {
              X60QxX60Qh_81 = ((NI64)IL64(1000000));}}
          else {
            {
              X60QxX60Qh_81 = ((NI64)(askedX60Qh_79 + IL64(1)));}}
          ;
          returnLabelX60Qh_91: ;}}
      X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60QxcX60Qh_82;
      {
        {
          if  (innerX60Qh_78) {
            arcInc_0_sysvq0asl((&(*innerX60Qh_78).r_00));}
          ;
          X60QxcX60Qh_82 = innerX60Qh_78;
          returnLabelX60Qh_94: ;}}
      X60Qxc_2 = (TallyArray_0_talxns6pf1){
        .inner_0 = X60QxcX60Qh_82, .asked_0 = X60QxX60Qh_81}
      ;
      returnLabelX60Qh_83: ;}}
  (*X60Qlhs_3) = X60Qxc_2;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_5 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_97 = X60Qx_4.fld_1;
        {
          if  (destX60Qh_97) {
            NB8 X60QxX60Qh_98 = arcDec_0_sysvq0asl((&(*destX60Qh_97).r_00));
            if  (X60QxX60Qh_98) {
              eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_97).d_00));
              deallocFixed_0_sysvq0asl(destX60Qh_97);}
            ;}
          ;
          returnLabelX60Qh_99: ;}}
      returnLabelX60Qh_96: ;}}
  exc_0_sysvq0asl = X60QexitExc_5;
  return result_7;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 binary_0_talxns6pf1(BinaryOp_0_opsouyxpu op_1, TallyArray_0_talxns6pf1 a_7, TallyArray_0_talxns6pf1 b_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 result_8;
  {
    {
      {
        TallyArray_0_talxns6pf1* destX60Qh_102 = (&(*(&result_8)).fld_1);
        {
          {
            X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_104 = (&(*destX60Qh_102).inner_0);
            {
              (*destX60Qh_104) = NIM_NIL;
              returnLabelX60Qh_105: ;}}
          returnLabelX60Qh_103: ;}}
      returnLabelX60Qh_101: ;}}
  result_8.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 X60Qx_5 = binary_0_cpuy20tdr1(op_1, a_7.inner_0, b_0.inner_0);
  if  (X60Qx_5.fld_0) {
    result_8.fld_0 = X60Qx_5.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_6 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_108 = X60Qx_5.fld_1;
          {
            if  (destX60Qh_108) {
              NB8 X60QxX60Qh_109 = arcDec_0_sysvq0asl((&(*destX60Qh_108).r_00));
              if  (X60QxX60Qh_109) {
                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_108).d_00));
                deallocFixed_0_sysvq0asl(destX60Qh_108);}
              ;}
            ;
            returnLabelX60Qh_110: ;}}
        returnLabelX60Qh_107: ;}}
    exc_0_sysvq0asl = X60QexitExc_6;
    return result_8;}
  ;
  TallyArray_0_talxns6pf1* X60Qlhs_4 = (&result_8.fld_1);
  {
    TallyArray_0_talxns6pf1 destX60Qh_111 = (*X60Qlhs_4);
    {
      {
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_113 = destX60Qh_111.inner_0;
        {
          if  (destX60Qh_113) {
            NB8 X60QxX60Qh_114 = arcDec_0_sysvq0asl((&(*destX60Qh_113).r_00));
            if  (X60QxX60Qh_114) {
              eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_113).d_00));
              deallocFixed_0_sysvq0asl(destX60Qh_113);}
            ;}
          ;
          returnLabelX60Qh_115: ;}}
      returnLabelX60Qh_112: ;}}
  TallyArray_0_talxns6pf1 X60Qxc_3;
  {
    X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* innerX60Qh_116 = X60Qx_5.fld_1;
    NI64 askedX60Qh_117 = ((NI64)(a_7.asked_0 + b_0.asked_0));
    {
      {
        {
          {
            X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_124 = (&(*(&X60Qxc_3)).inner_0);
            {
              (*destX60Qh_124) = NIM_NIL;
              returnLabelX60Qh_125: ;}}
          returnLabelX60Qh_123: ;}}
      NI64 X60QxX60Qh_119;
      {
        {
          if  (((NI64)IL64(1000000)) < ((NI64)(askedX60Qh_117 + IL64(1)))) {
            {
              X60QxX60Qh_119 = ((NI64)IL64(1000000));}}
          else {
            {
              X60QxX60Qh_119 = ((NI64)(askedX60Qh_117 + IL64(1)));}}
          ;
          returnLabelX60Qh_129: ;}}
      X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60QxcX60Qh_120;
      {
        {
          if  (innerX60Qh_116) {
            arcInc_0_sysvq0asl((&(*innerX60Qh_116).r_00));}
          ;
          X60QxcX60Qh_120 = innerX60Qh_116;
          returnLabelX60Qh_132: ;}}
      X60Qxc_3 = (TallyArray_0_talxns6pf1){
        .inner_0 = X60QxcX60Qh_120, .asked_0 = X60QxX60Qh_119}
      ;
      returnLabelX60Qh_121: ;}}
  (*X60Qlhs_4) = X60Qxc_3;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_7 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_135 = X60Qx_5.fld_1;
        {
          if  (destX60Qh_135) {
            NB8 X60QxX60Qh_136 = arcDec_0_sysvq0asl((&(*destX60Qh_135).r_00));
            if  (X60QxX60Qh_136) {
              eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_135).d_00));
              deallocFixed_0_sysvq0asl(destX60Qh_135);}
            ;}
          ;
          returnLabelX60Qh_137: ;}}
      returnLabelX60Qh_134: ;}}
  exc_0_sysvq0asl = X60QexitExc_7;
  return result_8;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 astype_0_talxns6pf1(TallyArray_0_talxns6pf1 a_8, DType_0_dtyez3dct1 to_0, NB8 copy_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 result_9;
  {
    {
      {
        TallyArray_0_talxns6pf1* destX60Qh_140 = (&(*(&result_9)).fld_1);
        {
          {
            X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_142 = (&(*destX60Qh_140).inner_0);
            {
              (*destX60Qh_142) = NIM_NIL;
              returnLabelX60Qh_143: ;}}
          returnLabelX60Qh_141: ;}}
      returnLabelX60Qh_139: ;}}
  result_9.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 X60Qx_6 = astype_0_cpuy20tdr1(a_8.inner_0, to_0, copy_0);
  if  (X60Qx_6.fld_0) {
    result_9.fld_0 = X60Qx_6.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_8 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_146 = X60Qx_6.fld_1;
          {
            if  (destX60Qh_146) {
              NB8 X60QxX60Qh_147 = arcDec_0_sysvq0asl((&(*destX60Qh_146).r_00));
              if  (X60QxX60Qh_147) {
                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_146).d_00));
                deallocFixed_0_sysvq0asl(destX60Qh_146);}
              ;}
            ;
            returnLabelX60Qh_148: ;}}
        returnLabelX60Qh_145: ;}}
    exc_0_sysvq0asl = X60QexitExc_8;
    return result_9;}
  ;
  TallyArray_0_talxns6pf1* X60Qlhs_5 = (&result_9.fld_1);
  {
    TallyArray_0_talxns6pf1 destX60Qh_149 = (*X60Qlhs_5);
    {
      {
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_151 = destX60Qh_149.inner_0;
        {
          if  (destX60Qh_151) {
            NB8 X60QxX60Qh_152 = arcDec_0_sysvq0asl((&(*destX60Qh_151).r_00));
            if  (X60QxX60Qh_152) {
              eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_151).d_00));
              deallocFixed_0_sysvq0asl(destX60Qh_151);}
            ;}
          ;
          returnLabelX60Qh_153: ;}}
      returnLabelX60Qh_150: ;}}
  TallyArray_0_talxns6pf1 X60Qxc_4;
  {
    X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* innerX60Qh_154 = X60Qx_6.fld_1;
    NI64 askedX60Qh_155 = a_8.asked_0;
    {
      {
        {
          {
            X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_162 = (&(*(&X60Qxc_4)).inner_0);
            {
              (*destX60Qh_162) = NIM_NIL;
              returnLabelX60Qh_163: ;}}
          returnLabelX60Qh_161: ;}}
      NI64 X60QxX60Qh_157;
      {
        {
          if  (((NI64)IL64(1000000)) < ((NI64)(askedX60Qh_155 + IL64(1)))) {
            {
              X60QxX60Qh_157 = ((NI64)IL64(1000000));}}
          else {
            {
              X60QxX60Qh_157 = ((NI64)(askedX60Qh_155 + IL64(1)));}}
          ;
          returnLabelX60Qh_167: ;}}
      X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60QxcX60Qh_158;
      {
        {
          if  (innerX60Qh_154) {
            arcInc_0_sysvq0asl((&(*innerX60Qh_154).r_00));}
          ;
          X60QxcX60Qh_158 = innerX60Qh_154;
          returnLabelX60Qh_170: ;}}
      X60Qxc_4 = (TallyArray_0_talxns6pf1){
        .inner_0 = X60QxcX60Qh_158, .asked_0 = X60QxX60Qh_157}
      ;
      returnLabelX60Qh_159: ;}}
  (*X60Qlhs_5) = X60Qxc_4;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_9 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_173 = X60Qx_6.fld_1;
        {
          if  (destX60Qh_173) {
            NB8 X60QxX60Qh_174 = arcDec_0_sysvq0asl((&(*destX60Qh_173).r_00));
            if  (X60QxX60Qh_174) {
              eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_173).d_00));
              deallocFixed_0_sysvq0asl(destX60Qh_173);}
            ;}
          ;
          returnLabelX60Qh_175: ;}}
      returnLabelX60Qh_172: ;}}
  exc_0_sysvq0asl = X60QexitExc_9;
  return result_9;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 select_0_talxns6pf1(TallyArray_0_talxns6pf1 c_0, TallyArray_0_talxns6pf1 a_9, TallyArray_0_talxns6pf1 b_1){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 result_10;
  {
    {
      {
        TallyArray_0_talxns6pf1* destX60Qh_178 = (&(*(&result_10)).fld_1);
        {
          {
            X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_180 = (&(*destX60Qh_178).inner_0);
            {
              (*destX60Qh_180) = NIM_NIL;
              returnLabelX60Qh_181: ;}}
          returnLabelX60Qh_179: ;}}
      returnLabelX60Qh_177: ;}}
  result_10.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 X60Qx_7 = select_0_cpuy20tdr1(c_0.inner_0, a_9.inner_0, b_1.inner_0);
  if  (X60Qx_7.fld_0) {
    result_10.fld_0 = X60Qx_7.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_10 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_184 = X60Qx_7.fld_1;
          {
            if  (destX60Qh_184) {
              NB8 X60QxX60Qh_185 = arcDec_0_sysvq0asl((&(*destX60Qh_184).r_00));
              if  (X60QxX60Qh_185) {
                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_184).d_00));
                deallocFixed_0_sysvq0asl(destX60Qh_184);}
              ;}
            ;
            returnLabelX60Qh_186: ;}}
        returnLabelX60Qh_183: ;}}
    exc_0_sysvq0asl = X60QexitExc_10;
    return result_10;}
  ;
  TallyArray_0_talxns6pf1* X60Qlhs_6 = (&result_10.fld_1);
  {
    TallyArray_0_talxns6pf1 destX60Qh_187 = (*X60Qlhs_6);
    {
      {
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_189 = destX60Qh_187.inner_0;
        {
          if  (destX60Qh_189) {
            NB8 X60QxX60Qh_190 = arcDec_0_sysvq0asl((&(*destX60Qh_189).r_00));
            if  (X60QxX60Qh_190) {
              eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_189).d_00));
              deallocFixed_0_sysvq0asl(destX60Qh_189);}
            ;}
          ;
          returnLabelX60Qh_191: ;}}
      returnLabelX60Qh_188: ;}}
  TallyArray_0_talxns6pf1 X60Qxc_5;
  {
    X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* innerX60Qh_192 = X60Qx_7.fld_1;
    NI64 askedX60Qh_193 = ((NI64)(((NI64)(c_0.asked_0 + a_9.asked_0)) + b_1.asked_0));
    {
      {
        {
          {
            X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_200 = (&(*(&X60Qxc_5)).inner_0);
            {
              (*destX60Qh_200) = NIM_NIL;
              returnLabelX60Qh_201: ;}}
          returnLabelX60Qh_199: ;}}
      NI64 X60QxX60Qh_195;
      {
        {
          if  (((NI64)IL64(1000000)) < ((NI64)(askedX60Qh_193 + IL64(1)))) {
            {
              X60QxX60Qh_195 = ((NI64)IL64(1000000));}}
          else {
            {
              X60QxX60Qh_195 = ((NI64)(askedX60Qh_193 + IL64(1)));}}
          ;
          returnLabelX60Qh_205: ;}}
      X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60QxcX60Qh_196;
      {
        {
          if  (innerX60Qh_192) {
            arcInc_0_sysvq0asl((&(*innerX60Qh_192).r_00));}
          ;
          X60QxcX60Qh_196 = innerX60Qh_192;
          returnLabelX60Qh_208: ;}}
      X60Qxc_5 = (TallyArray_0_talxns6pf1){
        .inner_0 = X60QxcX60Qh_196, .asked_0 = X60QxX60Qh_195}
      ;
      returnLabelX60Qh_197: ;}}
  (*X60Qlhs_6) = X60Qxc_5;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_11 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_211 = X60Qx_7.fld_1;
        {
          if  (destX60Qh_211) {
            NB8 X60QxX60Qh_212 = arcDec_0_sysvq0asl((&(*destX60Qh_211).r_00));
            if  (X60QxX60Qh_212) {
              eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_211).d_00));
              deallocFixed_0_sysvq0asl(destX60Qh_211);}
            ;}
          ;
          returnLabelX60Qh_213: ;}}
      returnLabelX60Qh_210: ;}}
  exc_0_sysvq0asl = X60QexitExc_11;
  return result_10;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53calarX2e0X2escaaox7jj_bachjlq201 item_0_talxns6pf1(TallyArray_0_talxns6pf1 a_10, openArray_0_Ij9i6zj_alg6wab0a index_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53calarX2e0X2escaaox7jj_bachjlq201 result_11;
  result_11.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53calarX2e0X2escaaox7jj_bachjlq201 X60QcanRaise_0 = item_0_cpuy20tdr1(a_10.inner_0, index_0);
  if  (X60QcanRaise_0.fld_0) {
    result_11.fld_0 = X60QcanRaise_0.fld_0;
    return result_11;}
  ;
  result_11.fld_1 = X60QcanRaise_0.fld_1;
  return result_11;}
ErrorCode_0_sysvq0asl setItem_0_talxns6pf1(TallyArray_0_talxns6pf1* a_11, openArray_0_Ij9i6zj_alg6wab0a index_1, Scalar_0_scaaox7jj* s_1){
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = setItem_0_cpuy20tdr1((&(*a_11).inner_0), index_1, (&(*s_1)));
  if  (X60QcanRaise_0) {
    return X60QcanRaise_0;}
  ;
  NI64 X60Qx_8;
  {
    NI64 askedX60Qh_214 = ((NI64)((*a_11).asked_0 + IL64(1)));
    {
      if  (((NI64)IL64(1000000)) < askedX60Qh_214) {
        {
          X60Qx_8 = ((NI64)IL64(1000000));}}
      else {
        {
          X60Qx_8 = askedX60Qh_214;}}
      ;
      returnLabelX60Qh_217: ;}}
  (*a_11).asked_0 = X60Qx_8;
  return IL64(0);}
ErrorCode_0_sysvq0asl write_0_talxns6pf1(TallyArray_0_talxns6pf1* a_12, TallyArray_0_talxns6pf1 b_2){
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = write_0_cpuy20tdr1((&(*a_12).inner_0), b_2.inner_0);
  if  (X60QcanRaise_0) {
    return X60QcanRaise_0;}
  ;
  NI64 X60Qx_9;
  {
    NI64 askedX60Qh_218 = ((NI64)(((NI64)((*a_12).asked_0 + b_2.asked_0)) + IL64(1)));
    {
      if  (((NI64)IL64(1000000)) < askedX60Qh_218) {
        {
          X60Qx_9 = ((NI64)IL64(1000000));}}
      else {
        {
          X60Qx_9 = askedX60Qh_218;}}
      ;
      returnLabelX60Qh_221: ;}}
  (*a_12).asked_0 = X60Qx_9;
  return IL64(0);}
ErrorCode_0_sysvq0asl scatter_0_talxns6pf1(TallyArray_0_talxns6pf1* a_13, TallyArray_0_talxns6pf1 places_0, NI64 axis_0, NI64 axes_0, TallyArray_0_talxns6pf1 b_3){
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = scatter_0_cpuy20tdr1((&(*a_13).inner_0), places_0.inner_0, axis_0, axes_0, b_3.inner_0);
  if  (X60QcanRaise_0) {
    return X60QcanRaise_0;}
  ;
  NI64 X60Qx_10;
  {
    NI64 askedX60Qh_222 = ((NI64)(((NI64)(((NI64)((*a_13).asked_0 + places_0.asked_0)) + b_3.asked_0)) + IL64(1)));
    {
      if  (((NI64)IL64(1000000)) < askedX60Qh_222) {
        {
          X60Qx_10 = ((NI64)IL64(1000000));}}
      else {
        {
          X60Qx_10 = askedX60Qh_222;}}
      ;
      returnLabelX60Qh_225: ;}}
  (*a_13).asked_0 = X60Qx_10;
  return IL64(0);}
NB8 writeable_0_talxns6pf1(TallyArray_0_talxns6pf1 a_14){
  NB8 result_12;
  result_12 = writeable_0_cpuy20tdr1(a_14.inner_0);
  return result_12;}
void lock_0_talxns6pf1(TallyArray_0_talxns6pf1* a_15){
  lock_0_cpuy20tdr1((&(*a_15).inner_0));}
seq_0_Iotb7mc_alg6wab0a strides_0_talxns6pf1(TallyArray_0_talxns6pf1 a_16){
  seq_0_Iotb7mc_alg6wab0a result_13;
  {
    {
      (*(&result_13)).len_0 = IL64(0);
      (*(&result_13)).data_0 = NIM_NIL;
      returnLabelX60Qh_227: ;}}
  result_13 = strides_0_cpuy20tdr1(a_16.inner_0);
  return result_13;}
NI64 offset_0_talxns6pf1(TallyArray_0_talxns6pf1 a_17){
  NI64 result_14;
  result_14 = offset_0_cpuy20tdr1(a_17.inner_0);
  return result_14;}
NB8 sharesMemory_0_talxns6pf1(TallyArray_0_talxns6pf1 a_18, TallyArray_0_talxns6pf1 b_4){
  NB8 result_15;
  result_15 = sharesMemory_0_cpuy20tdr1(a_18.inner_0, b_4.inner_0);
  return result_15;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm memory_0_talxns6pf1(TallyArray_0_talxns6pf1 a_19){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm result_16;
  {
    {
      eQwasmovedQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&result_16)).fld_1));
      returnLabelX60Qh_229: ;}}
  result_16.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm X60QcanRaise_0 = memory_0_cpuy20tdr1(a_19.inner_0);
  if  (X60QcanRaise_0.fld_0) {
    result_16.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_12 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&X60QcanRaise_0)).fld_1));
        returnLabelX60Qh_231: ;}}
    exc_0_sysvq0asl = X60QexitExc_12;
    return result_16;}
  ;
  Values_0_val65rcmq1* X60Qlhs_7 = (&result_16.fld_1);
  eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*X60Qlhs_7)));
  (*X60Qlhs_7) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_13 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&X60QcanRaise_0)).fld_1));
      returnLabelX60Qh_233: ;}}
  exc_0_sysvq0asl = X60QexitExc_13;
  return result_16;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 reshape_0_talxns6pf1(TallyArray_0_talxns6pf1 a_20, seq_0_Iotb7mc_alg6wab0a shape_1, CopyMode_0_shahzjeb5 mode_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 result_17;
  {
    {
      {
        TallyArray_0_talxns6pf1* destX60Qh_236 = (&(*(&result_17)).fld_1);
        {
          {
            X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_238 = (&(*destX60Qh_236).inner_0);
            {
              (*destX60Qh_238) = NIM_NIL;
              returnLabelX60Qh_239: ;}}
          returnLabelX60Qh_237: ;}}
      returnLabelX60Qh_235: ;}}
  result_17.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 X60Qx_11 = reshape_0_cpuy20tdr1(a_20.inner_0, shape_1, mode_0);
  if  (X60Qx_11.fld_0) {
    result_17.fld_0 = X60Qx_11.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_14 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_242 = X60Qx_11.fld_1;
          {
            if  (destX60Qh_242) {
              NB8 X60QxX60Qh_243 = arcDec_0_sysvq0asl((&(*destX60Qh_242).r_00));
              if  (X60QxX60Qh_243) {
                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_242).d_00));
                deallocFixed_0_sysvq0asl(destX60Qh_242);}
              ;}
            ;
            returnLabelX60Qh_244: ;}}
        returnLabelX60Qh_241: ;}}
    exc_0_sysvq0asl = X60QexitExc_14;
    return result_17;}
  ;
  TallyArray_0_talxns6pf1* X60Qlhs_8 = (&result_17.fld_1);
  {
    TallyArray_0_talxns6pf1 destX60Qh_245 = (*X60Qlhs_8);
    {
      {
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_247 = destX60Qh_245.inner_0;
        {
          if  (destX60Qh_247) {
            NB8 X60QxX60Qh_248 = arcDec_0_sysvq0asl((&(*destX60Qh_247).r_00));
            if  (X60QxX60Qh_248) {
              eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_247).d_00));
              deallocFixed_0_sysvq0asl(destX60Qh_247);}
            ;}
          ;
          returnLabelX60Qh_249: ;}}
      returnLabelX60Qh_246: ;}}
  TallyArray_0_talxns6pf1 X60Qxc_6;
  {
    X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* innerX60Qh_250 = X60Qx_11.fld_1;
    NI64 askedX60Qh_251 = a_20.asked_0;
    {
      {
        {
          {
            X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_258 = (&(*(&X60Qxc_6)).inner_0);
            {
              (*destX60Qh_258) = NIM_NIL;
              returnLabelX60Qh_259: ;}}
          returnLabelX60Qh_257: ;}}
      NI64 X60QxX60Qh_253;
      {
        {
          if  (((NI64)IL64(1000000)) < ((NI64)(askedX60Qh_251 + IL64(1)))) {
            {
              X60QxX60Qh_253 = ((NI64)IL64(1000000));}}
          else {
            {
              X60QxX60Qh_253 = ((NI64)(askedX60Qh_251 + IL64(1)));}}
          ;
          returnLabelX60Qh_263: ;}}
      X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60QxcX60Qh_254;
      {
        {
          if  (innerX60Qh_250) {
            arcInc_0_sysvq0asl((&(*innerX60Qh_250).r_00));}
          ;
          X60QxcX60Qh_254 = innerX60Qh_250;
          returnLabelX60Qh_266: ;}}
      X60Qxc_6 = (TallyArray_0_talxns6pf1){
        .inner_0 = X60QxcX60Qh_254, .asked_0 = X60QxX60Qh_253}
      ;
      returnLabelX60Qh_255: ;}}
  (*X60Qlhs_8) = X60Qxc_6;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_15 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_269 = X60Qx_11.fld_1;
        {
          if  (destX60Qh_269) {
            NB8 X60QxX60Qh_270 = arcDec_0_sysvq0asl((&(*destX60Qh_269).r_00));
            if  (X60QxX60Qh_270) {
              eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_269).d_00));
              deallocFixed_0_sysvq0asl(destX60Qh_269);}
            ;}
          ;
          returnLabelX60Qh_271: ;}}
      returnLabelX60Qh_268: ;}}
  exc_0_sysvq0asl = X60QexitExc_15;
  return result_17;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 permute_0_talxns6pf1(TallyArray_0_talxns6pf1 a_21, seq_0_Iotb7mc_alg6wab0a axes_1){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 result_18;
  {
    {
      {
        TallyArray_0_talxns6pf1* destX60Qh_274 = (&(*(&result_18)).fld_1);
        {
          {
            X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_276 = (&(*destX60Qh_274).inner_0);
            {
              (*destX60Qh_276) = NIM_NIL;
              returnLabelX60Qh_277: ;}}
          returnLabelX60Qh_275: ;}}
      returnLabelX60Qh_273: ;}}
  result_18.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 X60Qx_12 = permute_0_cpuy20tdr1(a_21.inner_0, axes_1);
  if  (X60Qx_12.fld_0) {
    result_18.fld_0 = X60Qx_12.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_16 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_280 = X60Qx_12.fld_1;
          {
            if  (destX60Qh_280) {
              NB8 X60QxX60Qh_281 = arcDec_0_sysvq0asl((&(*destX60Qh_280).r_00));
              if  (X60QxX60Qh_281) {
                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_280).d_00));
                deallocFixed_0_sysvq0asl(destX60Qh_280);}
              ;}
            ;
            returnLabelX60Qh_282: ;}}
        returnLabelX60Qh_279: ;}}
    exc_0_sysvq0asl = X60QexitExc_16;
    return result_18;}
  ;
  TallyArray_0_talxns6pf1* X60Qlhs_9 = (&result_18.fld_1);
  {
    TallyArray_0_talxns6pf1 destX60Qh_283 = (*X60Qlhs_9);
    {
      {
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_285 = destX60Qh_283.inner_0;
        {
          if  (destX60Qh_285) {
            NB8 X60QxX60Qh_286 = arcDec_0_sysvq0asl((&(*destX60Qh_285).r_00));
            if  (X60QxX60Qh_286) {
              eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_285).d_00));
              deallocFixed_0_sysvq0asl(destX60Qh_285);}
            ;}
          ;
          returnLabelX60Qh_287: ;}}
      returnLabelX60Qh_284: ;}}
  TallyArray_0_talxns6pf1 X60Qxc_7;
  {
    X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* innerX60Qh_288 = X60Qx_12.fld_1;
    NI64 askedX60Qh_289 = a_21.asked_0;
    {
      {
        {
          {
            X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_296 = (&(*(&X60Qxc_7)).inner_0);
            {
              (*destX60Qh_296) = NIM_NIL;
              returnLabelX60Qh_297: ;}}
          returnLabelX60Qh_295: ;}}
      NI64 X60QxX60Qh_291;
      {
        {
          if  (((NI64)IL64(1000000)) < ((NI64)(askedX60Qh_289 + IL64(1)))) {
            {
              X60QxX60Qh_291 = ((NI64)IL64(1000000));}}
          else {
            {
              X60QxX60Qh_291 = ((NI64)(askedX60Qh_289 + IL64(1)));}}
          ;
          returnLabelX60Qh_301: ;}}
      X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60QxcX60Qh_292;
      {
        {
          if  (innerX60Qh_288) {
            arcInc_0_sysvq0asl((&(*innerX60Qh_288).r_00));}
          ;
          X60QxcX60Qh_292 = innerX60Qh_288;
          returnLabelX60Qh_304: ;}}
      X60Qxc_7 = (TallyArray_0_talxns6pf1){
        .inner_0 = X60QxcX60Qh_292, .asked_0 = X60QxX60Qh_291}
      ;
      returnLabelX60Qh_293: ;}}
  (*X60Qlhs_9) = X60Qxc_7;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_17 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_307 = X60Qx_12.fld_1;
        {
          if  (destX60Qh_307) {
            NB8 X60QxX60Qh_308 = arcDec_0_sysvq0asl((&(*destX60Qh_307).r_00));
            if  (X60QxX60Qh_308) {
              eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_307).d_00));
              deallocFixed_0_sysvq0asl(destX60Qh_307);}
            ;}
          ;
          returnLabelX60Qh_309: ;}}
      returnLabelX60Qh_306: ;}}
  exc_0_sysvq0asl = X60QexitExc_17;
  return result_18;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 slice_0_talxns6pf1(TallyArray_0_talxns6pf1 a_22, NI64 axis_1, NI64 start_0, NI64 stop_0, NI64 step_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 result_19;
  {
    {
      {
        TallyArray_0_talxns6pf1* destX60Qh_312 = (&(*(&result_19)).fld_1);
        {
          {
            X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_314 = (&(*destX60Qh_312).inner_0);
            {
              (*destX60Qh_314) = NIM_NIL;
              returnLabelX60Qh_315: ;}}
          returnLabelX60Qh_313: ;}}
      returnLabelX60Qh_311: ;}}
  result_19.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 X60Qx_13 = slice_0_cpuy20tdr1(a_22.inner_0, axis_1, start_0, stop_0, step_0);
  if  (X60Qx_13.fld_0) {
    result_19.fld_0 = X60Qx_13.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_18 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_318 = X60Qx_13.fld_1;
          {
            if  (destX60Qh_318) {
              NB8 X60QxX60Qh_319 = arcDec_0_sysvq0asl((&(*destX60Qh_318).r_00));
              if  (X60QxX60Qh_319) {
                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_318).d_00));
                deallocFixed_0_sysvq0asl(destX60Qh_318);}
              ;}
            ;
            returnLabelX60Qh_320: ;}}
        returnLabelX60Qh_317: ;}}
    exc_0_sysvq0asl = X60QexitExc_18;
    return result_19;}
  ;
  TallyArray_0_talxns6pf1* X60Qlhs_10 = (&result_19.fld_1);
  {
    TallyArray_0_talxns6pf1 destX60Qh_321 = (*X60Qlhs_10);
    {
      {
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_323 = destX60Qh_321.inner_0;
        {
          if  (destX60Qh_323) {
            NB8 X60QxX60Qh_324 = arcDec_0_sysvq0asl((&(*destX60Qh_323).r_00));
            if  (X60QxX60Qh_324) {
              eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_323).d_00));
              deallocFixed_0_sysvq0asl(destX60Qh_323);}
            ;}
          ;
          returnLabelX60Qh_325: ;}}
      returnLabelX60Qh_322: ;}}
  TallyArray_0_talxns6pf1 X60Qxc_8;
  {
    X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* innerX60Qh_326 = X60Qx_13.fld_1;
    NI64 askedX60Qh_327 = a_22.asked_0;
    {
      {
        {
          {
            X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_334 = (&(*(&X60Qxc_8)).inner_0);
            {
              (*destX60Qh_334) = NIM_NIL;
              returnLabelX60Qh_335: ;}}
          returnLabelX60Qh_333: ;}}
      NI64 X60QxX60Qh_329;
      {
        {
          if  (((NI64)IL64(1000000)) < ((NI64)(askedX60Qh_327 + IL64(1)))) {
            {
              X60QxX60Qh_329 = ((NI64)IL64(1000000));}}
          else {
            {
              X60QxX60Qh_329 = ((NI64)(askedX60Qh_327 + IL64(1)));}}
          ;
          returnLabelX60Qh_339: ;}}
      X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60QxcX60Qh_330;
      {
        {
          if  (innerX60Qh_326) {
            arcInc_0_sysvq0asl((&(*innerX60Qh_326).r_00));}
          ;
          X60QxcX60Qh_330 = innerX60Qh_326;
          returnLabelX60Qh_342: ;}}
      X60Qxc_8 = (TallyArray_0_talxns6pf1){
        .inner_0 = X60QxcX60Qh_330, .asked_0 = X60QxX60Qh_329}
      ;
      returnLabelX60Qh_331: ;}}
  (*X60Qlhs_10) = X60Qxc_8;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_19 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_345 = X60Qx_13.fld_1;
        {
          if  (destX60Qh_345) {
            NB8 X60QxX60Qh_346 = arcDec_0_sysvq0asl((&(*destX60Qh_345).r_00));
            if  (X60QxX60Qh_346) {
              eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_345).d_00));
              deallocFixed_0_sysvq0asl(destX60Qh_345);}
            ;}
          ;
          returnLabelX60Qh_347: ;}}
      returnLabelX60Qh_344: ;}}
  exc_0_sysvq0asl = X60QexitExc_19;
  return result_19;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 pick_0_talxns6pf1(TallyArray_0_talxns6pf1 a_23, NI64 axis_2, NI64 at_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 result_20;
  {
    {
      {
        TallyArray_0_talxns6pf1* destX60Qh_350 = (&(*(&result_20)).fld_1);
        {
          {
            X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_352 = (&(*destX60Qh_350).inner_0);
            {
              (*destX60Qh_352) = NIM_NIL;
              returnLabelX60Qh_353: ;}}
          returnLabelX60Qh_351: ;}}
      returnLabelX60Qh_349: ;}}
  result_20.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 X60Qx_14 = pick_0_cpuy20tdr1(a_23.inner_0, axis_2, at_0);
  if  (X60Qx_14.fld_0) {
    result_20.fld_0 = X60Qx_14.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_20 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_356 = X60Qx_14.fld_1;
          {
            if  (destX60Qh_356) {
              NB8 X60QxX60Qh_357 = arcDec_0_sysvq0asl((&(*destX60Qh_356).r_00));
              if  (X60QxX60Qh_357) {
                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_356).d_00));
                deallocFixed_0_sysvq0asl(destX60Qh_356);}
              ;}
            ;
            returnLabelX60Qh_358: ;}}
        returnLabelX60Qh_355: ;}}
    exc_0_sysvq0asl = X60QexitExc_20;
    return result_20;}
  ;
  TallyArray_0_talxns6pf1* X60Qlhs_11 = (&result_20.fld_1);
  {
    TallyArray_0_talxns6pf1 destX60Qh_359 = (*X60Qlhs_11);
    {
      {
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_361 = destX60Qh_359.inner_0;
        {
          if  (destX60Qh_361) {
            NB8 X60QxX60Qh_362 = arcDec_0_sysvq0asl((&(*destX60Qh_361).r_00));
            if  (X60QxX60Qh_362) {
              eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_361).d_00));
              deallocFixed_0_sysvq0asl(destX60Qh_361);}
            ;}
          ;
          returnLabelX60Qh_363: ;}}
      returnLabelX60Qh_360: ;}}
  TallyArray_0_talxns6pf1 X60Qxc_9;
  {
    X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* innerX60Qh_364 = X60Qx_14.fld_1;
    NI64 askedX60Qh_365 = a_23.asked_0;
    {
      {
        {
          {
            X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_372 = (&(*(&X60Qxc_9)).inner_0);
            {
              (*destX60Qh_372) = NIM_NIL;
              returnLabelX60Qh_373: ;}}
          returnLabelX60Qh_371: ;}}
      NI64 X60QxX60Qh_367;
      {
        {
          if  (((NI64)IL64(1000000)) < ((NI64)(askedX60Qh_365 + IL64(1)))) {
            {
              X60QxX60Qh_367 = ((NI64)IL64(1000000));}}
          else {
            {
              X60QxX60Qh_367 = ((NI64)(askedX60Qh_365 + IL64(1)));}}
          ;
          returnLabelX60Qh_377: ;}}
      X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60QxcX60Qh_368;
      {
        {
          if  (innerX60Qh_364) {
            arcInc_0_sysvq0asl((&(*innerX60Qh_364).r_00));}
          ;
          X60QxcX60Qh_368 = innerX60Qh_364;
          returnLabelX60Qh_380: ;}}
      X60Qxc_9 = (TallyArray_0_talxns6pf1){
        .inner_0 = X60QxcX60Qh_368, .asked_0 = X60QxX60Qh_367}
      ;
      returnLabelX60Qh_369: ;}}
  (*X60Qlhs_11) = X60Qxc_9;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_21 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_383 = X60Qx_14.fld_1;
        {
          if  (destX60Qh_383) {
            NB8 X60QxX60Qh_384 = arcDec_0_sysvq0asl((&(*destX60Qh_383).r_00));
            if  (X60QxX60Qh_384) {
              eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_383).d_00));
              deallocFixed_0_sysvq0asl(destX60Qh_383);}
            ;}
          ;
          returnLabelX60Qh_385: ;}}
      returnLabelX60Qh_382: ;}}
  exc_0_sysvq0asl = X60QexitExc_21;
  return result_20;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 broadcastTo_0_talxns6pf1(TallyArray_0_talxns6pf1 a_24, seq_0_Iotb7mc_alg6wab0a shape_2){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 result_21;
  {
    {
      {
        TallyArray_0_talxns6pf1* destX60Qh_388 = (&(*(&result_21)).fld_1);
        {
          {
            X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_390 = (&(*destX60Qh_388).inner_0);
            {
              (*destX60Qh_390) = NIM_NIL;
              returnLabelX60Qh_391: ;}}
          returnLabelX60Qh_389: ;}}
      returnLabelX60Qh_387: ;}}
  result_21.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 X60Qx_15 = broadcastTo_0_cpuy20tdr1(a_24.inner_0, shape_2);
  if  (X60Qx_15.fld_0) {
    result_21.fld_0 = X60Qx_15.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_22 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_394 = X60Qx_15.fld_1;
          {
            if  (destX60Qh_394) {
              NB8 X60QxX60Qh_395 = arcDec_0_sysvq0asl((&(*destX60Qh_394).r_00));
              if  (X60QxX60Qh_395) {
                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_394).d_00));
                deallocFixed_0_sysvq0asl(destX60Qh_394);}
              ;}
            ;
            returnLabelX60Qh_396: ;}}
        returnLabelX60Qh_393: ;}}
    exc_0_sysvq0asl = X60QexitExc_22;
    return result_21;}
  ;
  TallyArray_0_talxns6pf1* X60Qlhs_12 = (&result_21.fld_1);
  {
    TallyArray_0_talxns6pf1 destX60Qh_397 = (*X60Qlhs_12);
    {
      {
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_399 = destX60Qh_397.inner_0;
        {
          if  (destX60Qh_399) {
            NB8 X60QxX60Qh_400 = arcDec_0_sysvq0asl((&(*destX60Qh_399).r_00));
            if  (X60QxX60Qh_400) {
              eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_399).d_00));
              deallocFixed_0_sysvq0asl(destX60Qh_399);}
            ;}
          ;
          returnLabelX60Qh_401: ;}}
      returnLabelX60Qh_398: ;}}
  TallyArray_0_talxns6pf1 X60Qxc_10;
  {
    X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* innerX60Qh_402 = X60Qx_15.fld_1;
    NI64 askedX60Qh_403 = a_24.asked_0;
    {
      {
        {
          {
            X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_410 = (&(*(&X60Qxc_10)).inner_0);
            {
              (*destX60Qh_410) = NIM_NIL;
              returnLabelX60Qh_411: ;}}
          returnLabelX60Qh_409: ;}}
      NI64 X60QxX60Qh_405;
      {
        {
          if  (((NI64)IL64(1000000)) < ((NI64)(askedX60Qh_403 + IL64(1)))) {
            {
              X60QxX60Qh_405 = ((NI64)IL64(1000000));}}
          else {
            {
              X60QxX60Qh_405 = ((NI64)(askedX60Qh_403 + IL64(1)));}}
          ;
          returnLabelX60Qh_415: ;}}
      X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60QxcX60Qh_406;
      {
        {
          if  (innerX60Qh_402) {
            arcInc_0_sysvq0asl((&(*innerX60Qh_402).r_00));}
          ;
          X60QxcX60Qh_406 = innerX60Qh_402;
          returnLabelX60Qh_418: ;}}
      X60Qxc_10 = (TallyArray_0_talxns6pf1){
        .inner_0 = X60QxcX60Qh_406, .asked_0 = X60QxX60Qh_405}
      ;
      returnLabelX60Qh_407: ;}}
  (*X60Qlhs_12) = X60Qxc_10;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_23 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_421 = X60Qx_15.fld_1;
        {
          if  (destX60Qh_421) {
            NB8 X60QxX60Qh_422 = arcDec_0_sysvq0asl((&(*destX60Qh_421).r_00));
            if  (X60QxX60Qh_422) {
              eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_421).d_00));
              deallocFixed_0_sysvq0asl(destX60Qh_421);}
            ;}
          ;
          returnLabelX60Qh_423: ;}}
      returnLabelX60Qh_420: ;}}
  exc_0_sysvq0asl = X60QexitExc_23;
  return result_21;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 diagonal_0_talxns6pf1(TallyArray_0_talxns6pf1 a_25, NI64 offset_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 result_22;
  {
    {
      {
        TallyArray_0_talxns6pf1* destX60Qh_426 = (&(*(&result_22)).fld_1);
        {
          {
            X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_428 = (&(*destX60Qh_426).inner_0);
            {
              (*destX60Qh_428) = NIM_NIL;
              returnLabelX60Qh_429: ;}}
          returnLabelX60Qh_427: ;}}
      returnLabelX60Qh_425: ;}}
  result_22.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 X60Qx_16 = diagonal_0_cpuy20tdr1(a_25.inner_0, offset_0);
  if  (X60Qx_16.fld_0) {
    result_22.fld_0 = X60Qx_16.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_24 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_432 = X60Qx_16.fld_1;
          {
            if  (destX60Qh_432) {
              NB8 X60QxX60Qh_433 = arcDec_0_sysvq0asl((&(*destX60Qh_432).r_00));
              if  (X60QxX60Qh_433) {
                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_432).d_00));
                deallocFixed_0_sysvq0asl(destX60Qh_432);}
              ;}
            ;
            returnLabelX60Qh_434: ;}}
        returnLabelX60Qh_431: ;}}
    exc_0_sysvq0asl = X60QexitExc_24;
    return result_22;}
  ;
  TallyArray_0_talxns6pf1* X60Qlhs_13 = (&result_22.fld_1);
  {
    TallyArray_0_talxns6pf1 destX60Qh_435 = (*X60Qlhs_13);
    {
      {
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_437 = destX60Qh_435.inner_0;
        {
          if  (destX60Qh_437) {
            NB8 X60QxX60Qh_438 = arcDec_0_sysvq0asl((&(*destX60Qh_437).r_00));
            if  (X60QxX60Qh_438) {
              eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_437).d_00));
              deallocFixed_0_sysvq0asl(destX60Qh_437);}
            ;}
          ;
          returnLabelX60Qh_439: ;}}
      returnLabelX60Qh_436: ;}}
  TallyArray_0_talxns6pf1 X60Qxc_11;
  {
    X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* innerX60Qh_440 = X60Qx_16.fld_1;
    NI64 askedX60Qh_441 = a_25.asked_0;
    {
      {
        {
          {
            X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_448 = (&(*(&X60Qxc_11)).inner_0);
            {
              (*destX60Qh_448) = NIM_NIL;
              returnLabelX60Qh_449: ;}}
          returnLabelX60Qh_447: ;}}
      NI64 X60QxX60Qh_443;
      {
        {
          if  (((NI64)IL64(1000000)) < ((NI64)(askedX60Qh_441 + IL64(1)))) {
            {
              X60QxX60Qh_443 = ((NI64)IL64(1000000));}}
          else {
            {
              X60QxX60Qh_443 = ((NI64)(askedX60Qh_441 + IL64(1)));}}
          ;
          returnLabelX60Qh_453: ;}}
      X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60QxcX60Qh_444;
      {
        {
          if  (innerX60Qh_440) {
            arcInc_0_sysvq0asl((&(*innerX60Qh_440).r_00));}
          ;
          X60QxcX60Qh_444 = innerX60Qh_440;
          returnLabelX60Qh_456: ;}}
      X60Qxc_11 = (TallyArray_0_talxns6pf1){
        .inner_0 = X60QxcX60Qh_444, .asked_0 = X60QxX60Qh_443}
      ;
      returnLabelX60Qh_445: ;}}
  (*X60Qlhs_13) = X60Qxc_11;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_25 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_459 = X60Qx_16.fld_1;
        {
          if  (destX60Qh_459) {
            NB8 X60QxX60Qh_460 = arcDec_0_sysvq0asl((&(*destX60Qh_459).r_00));
            if  (X60QxX60Qh_460) {
              eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_459).d_00));
              deallocFixed_0_sysvq0asl(destX60Qh_459);}
            ;}
          ;
          returnLabelX60Qh_461: ;}}
      returnLabelX60Qh_458: ;}}
  exc_0_sysvq0asl = X60QexitExc_25;
  return result_22;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 reduce_0_talxns6pf1(ReduceOp_0_opsouyxpu op_2, TallyArray_0_talxns6pf1 a_26, seq_0_Iotb7mc_alg6wab0a axes_2, NB8 keepdims_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 result_23;
  {
    {
      {
        TallyArray_0_talxns6pf1* destX60Qh_464 = (&(*(&result_23)).fld_1);
        {
          {
            X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_466 = (&(*destX60Qh_464).inner_0);
            {
              (*destX60Qh_466) = NIM_NIL;
              returnLabelX60Qh_467: ;}}
          returnLabelX60Qh_465: ;}}
      returnLabelX60Qh_463: ;}}
  result_23.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 X60Qx_17 = reduce_0_cpuy20tdr1(op_2, a_26.inner_0, axes_2, keepdims_0);
  if  (X60Qx_17.fld_0) {
    result_23.fld_0 = X60Qx_17.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_26 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_470 = X60Qx_17.fld_1;
          {
            if  (destX60Qh_470) {
              NB8 X60QxX60Qh_471 = arcDec_0_sysvq0asl((&(*destX60Qh_470).r_00));
              if  (X60QxX60Qh_471) {
                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_470).d_00));
                deallocFixed_0_sysvq0asl(destX60Qh_470);}
              ;}
            ;
            returnLabelX60Qh_472: ;}}
        returnLabelX60Qh_469: ;}}
    exc_0_sysvq0asl = X60QexitExc_26;
    return result_23;}
  ;
  TallyArray_0_talxns6pf1* X60Qlhs_14 = (&result_23.fld_1);
  {
    TallyArray_0_talxns6pf1 destX60Qh_473 = (*X60Qlhs_14);
    {
      {
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_475 = destX60Qh_473.inner_0;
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
  TallyArray_0_talxns6pf1 X60Qxc_12;
  {
    X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* innerX60Qh_478 = X60Qx_17.fld_1;
    NI64 askedX60Qh_479 = a_26.asked_0;
    {
      {
        {
          {
            X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_486 = (&(*(&X60Qxc_12)).inner_0);
            {
              (*destX60Qh_486) = NIM_NIL;
              returnLabelX60Qh_487: ;}}
          returnLabelX60Qh_485: ;}}
      NI64 X60QxX60Qh_481;
      {
        {
          if  (((NI64)IL64(1000000)) < ((NI64)(askedX60Qh_479 + IL64(1)))) {
            {
              X60QxX60Qh_481 = ((NI64)IL64(1000000));}}
          else {
            {
              X60QxX60Qh_481 = ((NI64)(askedX60Qh_479 + IL64(1)));}}
          ;
          returnLabelX60Qh_491: ;}}
      X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60QxcX60Qh_482;
      {
        {
          if  (innerX60Qh_478) {
            arcInc_0_sysvq0asl((&(*innerX60Qh_478).r_00));}
          ;
          X60QxcX60Qh_482 = innerX60Qh_478;
          returnLabelX60Qh_494: ;}}
      X60Qxc_12 = (TallyArray_0_talxns6pf1){
        .inner_0 = X60QxcX60Qh_482, .asked_0 = X60QxX60Qh_481}
      ;
      returnLabelX60Qh_483: ;}}
  (*X60Qlhs_14) = X60Qxc_12;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_27 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_497 = X60Qx_17.fld_1;
        {
          if  (destX60Qh_497) {
            NB8 X60QxX60Qh_498 = arcDec_0_sysvq0asl((&(*destX60Qh_497).r_00));
            if  (X60QxX60Qh_498) {
              eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_497).d_00));
              deallocFixed_0_sysvq0asl(destX60Qh_497);}
            ;}
          ;
          returnLabelX60Qh_499: ;}}
      returnLabelX60Qh_496: ;}}
  exc_0_sysvq0asl = X60QexitExc_27;
  return result_23;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 scan_0_talxns6pf1(ReduceOp_0_opsouyxpu op_3, TallyArray_0_talxns6pf1 a_27, NI64 axis_3){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 result_24;
  {
    {
      {
        TallyArray_0_talxns6pf1* destX60Qh_502 = (&(*(&result_24)).fld_1);
        {
          {
            X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_504 = (&(*destX60Qh_502).inner_0);
            {
              (*destX60Qh_504) = NIM_NIL;
              returnLabelX60Qh_505: ;}}
          returnLabelX60Qh_503: ;}}
      returnLabelX60Qh_501: ;}}
  result_24.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 X60Qx_18 = scan_0_cpuy20tdr1(op_3, a_27.inner_0, axis_3);
  if  (X60Qx_18.fld_0) {
    result_24.fld_0 = X60Qx_18.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_28 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_508 = X60Qx_18.fld_1;
          {
            if  (destX60Qh_508) {
              NB8 X60QxX60Qh_509 = arcDec_0_sysvq0asl((&(*destX60Qh_508).r_00));
              if  (X60QxX60Qh_509) {
                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_508).d_00));
                deallocFixed_0_sysvq0asl(destX60Qh_508);}
              ;}
            ;
            returnLabelX60Qh_510: ;}}
        returnLabelX60Qh_507: ;}}
    exc_0_sysvq0asl = X60QexitExc_28;
    return result_24;}
  ;
  TallyArray_0_talxns6pf1* X60Qlhs_15 = (&result_24.fld_1);
  {
    TallyArray_0_talxns6pf1 destX60Qh_511 = (*X60Qlhs_15);
    {
      {
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_513 = destX60Qh_511.inner_0;
        {
          if  (destX60Qh_513) {
            NB8 X60QxX60Qh_514 = arcDec_0_sysvq0asl((&(*destX60Qh_513).r_00));
            if  (X60QxX60Qh_514) {
              eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_513).d_00));
              deallocFixed_0_sysvq0asl(destX60Qh_513);}
            ;}
          ;
          returnLabelX60Qh_515: ;}}
      returnLabelX60Qh_512: ;}}
  TallyArray_0_talxns6pf1 X60Qxc_13;
  {
    X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* innerX60Qh_516 = X60Qx_18.fld_1;
    NI64 askedX60Qh_517 = a_27.asked_0;
    {
      {
        {
          {
            X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_524 = (&(*(&X60Qxc_13)).inner_0);
            {
              (*destX60Qh_524) = NIM_NIL;
              returnLabelX60Qh_525: ;}}
          returnLabelX60Qh_523: ;}}
      NI64 X60QxX60Qh_519;
      {
        {
          if  (((NI64)IL64(1000000)) < ((NI64)(askedX60Qh_517 + IL64(1)))) {
            {
              X60QxX60Qh_519 = ((NI64)IL64(1000000));}}
          else {
            {
              X60QxX60Qh_519 = ((NI64)(askedX60Qh_517 + IL64(1)));}}
          ;
          returnLabelX60Qh_529: ;}}
      X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60QxcX60Qh_520;
      {
        {
          if  (innerX60Qh_516) {
            arcInc_0_sysvq0asl((&(*innerX60Qh_516).r_00));}
          ;
          X60QxcX60Qh_520 = innerX60Qh_516;
          returnLabelX60Qh_532: ;}}
      X60Qxc_13 = (TallyArray_0_talxns6pf1){
        .inner_0 = X60QxcX60Qh_520, .asked_0 = X60QxX60Qh_519}
      ;
      returnLabelX60Qh_521: ;}}
  (*X60Qlhs_15) = X60Qxc_13;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_29 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_535 = X60Qx_18.fld_1;
        {
          if  (destX60Qh_535) {
            NB8 X60QxX60Qh_536 = arcDec_0_sysvq0asl((&(*destX60Qh_535).r_00));
            if  (X60QxX60Qh_536) {
              eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_535).d_00));
              deallocFixed_0_sysvq0asl(destX60Qh_535);}
            ;}
          ;
          returnLabelX60Qh_537: ;}}
      returnLabelX60Qh_534: ;}}
  exc_0_sysvq0asl = X60QexitExc_29;
  return result_24;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 join_0_talxns6pf1(seq_0_In3r4xp_dis5o5k5u1 parts_0, NI64 axis_4){
  NB8 LENGC_OVF_ = NIM_FALSE;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 result_25;
  {
    {
      {
        TallyArray_0_talxns6pf1* destX60Qh_540 = (&(*(&result_25)).fld_1);
        {
          {
            X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_542 = (&(*destX60Qh_540).inner_0);
            {
              (*destX60Qh_542) = NIM_NIL;
              returnLabelX60Qh_543: ;}}
          returnLabelX60Qh_541: ;}}
      returnLabelX60Qh_539: ;}}
  result_25.fld_0 = IL64(0);
  seq_0_Ivxj9fw_bufycwoyy1 inner_1;
  {
    {
      inner_1 = (seq_0_Ivxj9fw_bufycwoyy1){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_549: ;}}
  NI64 asked_2 = IL64(0);
  openArray_0_Icskuul1_talxns6pf1 X60Qx_19;
  {
    {
      TallyArray_0_talxns6pf1* X60QxX60Qh_559;
      {
        {
          X60QxX60Qh_559 = (*(&parts_0)).data_0;
          returnLabelX60Qh_563: ;}}
      X60Qx_19 = (openArray_0_Icskuul1_talxns6pf1){
        .a_0 = X60QxX60Qh_559, .len_0 = (*(&parts_0)).len_0}
      ;
      returnLabelX60Qh_560: ;}}
  {
    NI64 X60Qii_0 = IL64(0);
    NI64 X60Qii_1;
    {
      {
        X60Qii_1 = X60Qx_19.len_0;
        returnLabelX60Qh_566: ;}}
    if  (X60Qii_0 < X60Qii_1) {
      while  (NIM_TRUE) {
        {
          TallyArray_0_talxns6pf1* X60Qii_2;
          {
            {
              X60Qii_2 = (&X60Qx_19.a_0[X60Qii_0]);
              returnLabelX60Qh_570: ;}}
          {
            X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60Qxc_14;
            {
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* srcX60Qh_571 = (*X60Qii_2).inner_0;
              {
                if  (srcX60Qh_571) {
                  arcInc_0_sysvq0asl((&(*srcX60Qh_571).r_00));}
                ;
                X60Qxc_14 = srcX60Qh_571;
                returnLabelX60Qh_573: ;}}
            {
              {
                NB8 fencedX60Qh_576;
                {
                  {
                    fencedX60Qh_576 = NIM_FALSE;
                    returnLabelX60Qh_585: ;}}
                NI64 LX60Qh_577 = (*(&inner_1)).len_0;
                {
                  NI64 X60QxX60Qh_578;
                  {
                    seq_0_Ivxj9fw_bufycwoyy1 sX60Qh_586 = (*(&inner_1));
                    {
                      if  ((!(sX60Qh_586.data_0 == NIM_NIL))) {
                        {
                          NI64 X60QxX60Qh_589 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_586.data_0)));
                          X60QxX60Qh_578 = X60QxX60Qh_589;}}
                      else {
                        {
                          X60QxX60Qh_578 = IL64(0);}}
                      ;
                      returnLabelX60Qh_590: ;}}
                  if  ((!(X60QxX60Qh_578 < ((NI64)(((NI64)(LX60Qh_577 * sizeof(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1*))) + sizeof(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1*)))))) {
                    goto X60QLX60Qh_580;}
                  ;
                  {
                    NB8 X60QxX60Qh_579;
                    {
                      {
                        NI64 X60QxX60Qh_594;
                        {
                          seq_0_Ivxj9fw_bufycwoyy1 sX60Qh_601 = (*(&inner_1));
                          {
                            if  ((!(sX60Qh_601.data_0 == NIM_NIL))) {
                              {
                                NI64 X60QxX60Qh_604 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_601.data_0)));
                                X60QxX60Qh_594 = X60QxX60Qh_604;}}
                            else {
                              {
                                X60QxX60Qh_594 = IL64(0);}}
                            ;
                            returnLabelX60Qh_605: ;}}
                        NI64 oldCapX60Qh_595 = ((NI64)_Qlengc_sdiv64(X60QxX60Qh_594, sizeof(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1*)));
                        NI64 newCapX60Qh_596 = recalcCap_0_sysvq0asl(oldCapX60Qh_595, IL64(1));
                        NI64 memSizeX60Qh_597;
                        {
                          {
                            NI64 X60QconstRefTempX60Qh_608;
                            LENGC_OVF_ = __builtin_mul_overflow(newCapX60Qh_596, sizeof(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1*), &X60QconstRefTempX60Qh_608);
                            memSizeX60Qh_597 = X60QconstRefTempX60Qh_608;
                            if  (LENGC_OVF_) {
                              goto XC2QXB4QctX60Qh_610;}
                            ;
                            XC2QXB4QczX60Qh_609: ;
                            if  ((!(((NI64)IL64(4611686018427387903)) < newCapX60Qh_596))) {
                              goto XC2QXB4QceX60Qh_611;}
                            ;
                            XC2QXB4QctX60Qh_610: ;
                            {
                              memSizeX60Qh_597 = ((NI64)IL64(9223372036854775807));}
                            XC2QXB4QceX60Qh_611: ;
                            returnLabelX60Qh_612: ;}}
                        void* X60QxX60Qh_598 = realloc_1_sysvq0asl(((void*)((void*)(*(&inner_1)).data_0)), memSizeX60Qh_597);
                        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** pX60Qh_599 = ((X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1**)X60QxX60Qh_598);
                        if  (pX60Qh_599 == NIM_NIL) {
                          oomHandler_0_sysvq0asl(memSizeX60Qh_597);
                          X60QxX60Qh_579 = NIM_FALSE;}
                        else {
                          (*(&inner_1)).data_0 = pX60Qh_599;
                          X60QxX60Qh_579 = NIM_TRUE;}
                        ;
                        returnLabelX60Qh_600: ;}}
                    if  (X60QxX60Qh_579) {
                      goto X60QLX60Qh_580;}
                    ;}
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_576);
                  {
                    {
                      if  (X60Qxc_14) {
                        NB8 X60QxX60Qh_614 = arcDec_0_sysvq0asl((&(*X60Qxc_14).r_00));
                        if  (X60QxX60Qh_614) {
                          eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*X60Qxc_14).d_00));
                          deallocFixed_0_sysvq0asl(X60Qxc_14);}
                        ;}
                      ;
                      returnLabelX60Qh_615: ;}}}
                goto X60QLX60Qh_582;
                X60QLX60Qh_580: ;
                {
                  (*(&inner_1)).data_0[LX60Qh_577] = X60Qxc_14;
                  NI64* X60QdesugarX60Qh_581 = (&(*(&inner_1)).len_0);
                  (*X60QdesugarX60Qh_581) = ((NI64)((*X60QdesugarX60Qh_581) + IL64(1)));
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_576);}
                X60QLX60Qh_582: ;
                returnLabelX60Qh_583: ;}}
            asked_2 = ((NI64)(asked_2 + (*X60Qii_2).asked_0));}
          X60Qii_0 = ((NI64)(X60Qii_0 + IL64(1)));}
        {
          {
            X60Qii_1 = X60Qx_19.len_0;
            returnLabelX60Qh_618: ;}}
        if (!(X60Qii_0 < X60Qii_1)) break;}}
    ;
    X60Qii_3: ;}
  XC2QXB4Qlx_1: ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 X60Qx_20 = join_0_cpuy20tdr1(inner_1, axis_4);
  if  (X60Qx_20.fld_0) {
    result_25.fld_0 = X60Qx_20.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_30 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_621 = X60Qx_20.fld_1;
          {
            if  (destX60Qh_621) {
              NB8 X60QxX60Qh_622 = arcDec_0_sysvq0asl((&(*destX60Qh_621).r_00));
              if  (X60QxX60Qh_622) {
                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_621).d_00));
                deallocFixed_0_sysvq0asl(destX60Qh_621);}
              ;}
            ;
            returnLabelX60Qh_623: ;}}
        returnLabelX60Qh_620: ;}}
    {
      {
        if  ((!(inner_1.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_625 = IL64(0);
            if  (iX60Qh_625 < inner_1.len_0) {
              while  (NIM_TRUE) {
                {
                  {
                    X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_629 = inner_1.data_0[iX60Qh_625];
                    {
                      if  (destX60Qh_629) {
                        NB8 X60QxX60Qh_630 = arcDec_0_sysvq0asl((&(*destX60Qh_629).r_00));
                        if  (X60QxX60Qh_630) {
                          eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_629).d_00));
                          deallocFixed_0_sysvq0asl(destX60Qh_629);}
                        ;}
                      ;
                      returnLabelX60Qh_631: ;}}
                  iX60Qh_625 = ((NI64)(iX60Qh_625 + IL64(1)));}
                if (!(iX60Qh_625 < inner_1.len_0)) break;}}
            ;
            XC2QXB4QlxX60Qh_626: ;
            NB8 fencedX60Qh_627;
            {
              {
                fencedX60Qh_627 = NIM_FALSE;
                returnLabelX60Qh_633: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)inner_1.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_627);}}
        ;
        returnLabelX60Qh_628: ;}}
    exc_0_sysvq0asl = X60QexitExc_30;
    return result_25;}
  ;
  TallyArray_0_talxns6pf1* X60Qlhs_16 = (&result_25.fld_1);
  {
    TallyArray_0_talxns6pf1 destX60Qh_634 = (*X60Qlhs_16);
    {
      {
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_636 = destX60Qh_634.inner_0;
        {
          if  (destX60Qh_636) {
            NB8 X60QxX60Qh_637 = arcDec_0_sysvq0asl((&(*destX60Qh_636).r_00));
            if  (X60QxX60Qh_637) {
              eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_636).d_00));
              deallocFixed_0_sysvq0asl(destX60Qh_636);}
            ;}
          ;
          returnLabelX60Qh_638: ;}}
      returnLabelX60Qh_635: ;}}
  TallyArray_0_talxns6pf1 X60Qxc_15;
  {
    X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* innerX60Qh_639 = X60Qx_20.fld_1;
    {
      eQwasmovedQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1((&X60Qxc_15));
      NI64 X60QxX60Qh_642 = upTo_0_talxns6pf1(((NI64)(asked_2 + IL64(1))));
      X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60QxcX60Qh_643 = eQdupQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_talxns6pf1(innerX60Qh_639);
      X60Qxc_15 = (TallyArray_0_talxns6pf1){
        .inner_0 = X60QxcX60Qh_643, .asked_0 = X60QxX60Qh_642}
      ;
      returnLabelX60Qh_644: ;}}
  (*X60Qlhs_16) = X60Qxc_15;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_31 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_talxns6pf1(X60Qx_20);
  eQdestroy_1_I14zl9l1_bufycwoyy1(inner_1);
  exc_0_sysvq0asl = X60QexitExc_31;
  return result_25;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 take_0_talxns6pf1(TallyArray_0_talxns6pf1 a_28, TallyArray_0_talxns6pf1 indices_0, NI64 axis_5){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 result_27;
  {
    {
      {
        TallyArray_0_talxns6pf1* destX60Qh_647 = (&(*(&result_27)).fld_1);
        {
          {
            X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_649 = (&(*destX60Qh_647).inner_0);
            {
              (*destX60Qh_649) = NIM_NIL;
              returnLabelX60Qh_650: ;}}
          returnLabelX60Qh_648: ;}}
      returnLabelX60Qh_646: ;}}
  result_27.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 X60Qx_21 = take_0_cpuy20tdr1(a_28.inner_0, indices_0.inner_0, axis_5);
  if  (X60Qx_21.fld_0) {
    result_27.fld_0 = X60Qx_21.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_32 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_653 = X60Qx_21.fld_1;
          {
            if  (destX60Qh_653) {
              NB8 X60QxX60Qh_654 = arcDec_0_sysvq0asl((&(*destX60Qh_653).r_00));
              if  (X60QxX60Qh_654) {
                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_653).d_00));
                deallocFixed_0_sysvq0asl(destX60Qh_653);}
              ;}
            ;
            returnLabelX60Qh_655: ;}}
        returnLabelX60Qh_652: ;}}
    exc_0_sysvq0asl = X60QexitExc_32;
    return result_27;}
  ;
  TallyArray_0_talxns6pf1* X60Qlhs_17 = (&result_27.fld_1);
  {
    TallyArray_0_talxns6pf1 destX60Qh_656 = (*X60Qlhs_17);
    {
      {
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_658 = destX60Qh_656.inner_0;
        {
          if  (destX60Qh_658) {
            NB8 X60QxX60Qh_659 = arcDec_0_sysvq0asl((&(*destX60Qh_658).r_00));
            if  (X60QxX60Qh_659) {
              eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_658).d_00));
              deallocFixed_0_sysvq0asl(destX60Qh_658);}
            ;}
          ;
          returnLabelX60Qh_660: ;}}
      returnLabelX60Qh_657: ;}}
  TallyArray_0_talxns6pf1 X60Qxc_16;
  {
    X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* innerX60Qh_661 = X60Qx_21.fld_1;
    NI64 askedX60Qh_662 = ((NI64)(a_28.asked_0 + indices_0.asked_0));
    {
      {
        {
          {
            X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_669 = (&(*(&X60Qxc_16)).inner_0);
            {
              (*destX60Qh_669) = NIM_NIL;
              returnLabelX60Qh_670: ;}}
          returnLabelX60Qh_668: ;}}
      NI64 X60QxX60Qh_664;
      {
        {
          if  (((NI64)IL64(1000000)) < ((NI64)(askedX60Qh_662 + IL64(1)))) {
            {
              X60QxX60Qh_664 = ((NI64)IL64(1000000));}}
          else {
            {
              X60QxX60Qh_664 = ((NI64)(askedX60Qh_662 + IL64(1)));}}
          ;
          returnLabelX60Qh_674: ;}}
      X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60QxcX60Qh_665;
      {
        {
          if  (innerX60Qh_661) {
            arcInc_0_sysvq0asl((&(*innerX60Qh_661).r_00));}
          ;
          X60QxcX60Qh_665 = innerX60Qh_661;
          returnLabelX60Qh_677: ;}}
      X60Qxc_16 = (TallyArray_0_talxns6pf1){
        .inner_0 = X60QxcX60Qh_665, .asked_0 = X60QxX60Qh_664}
      ;
      returnLabelX60Qh_666: ;}}
  (*X60Qlhs_17) = X60Qxc_16;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_33 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_680 = X60Qx_21.fld_1;
        {
          if  (destX60Qh_680) {
            NB8 X60QxX60Qh_681 = arcDec_0_sysvq0asl((&(*destX60Qh_680).r_00));
            if  (X60QxX60Qh_681) {
              eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_680).d_00));
              deallocFixed_0_sysvq0asl(destX60Qh_680);}
            ;}
          ;
          returnLabelX60Qh_682: ;}}
      returnLabelX60Qh_679: ;}}
  exc_0_sysvq0asl = X60QexitExc_33;
  return result_27;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 sort_0_talxns6pf1(TallyArray_0_talxns6pf1 a_29, NI64 axis_6, NB8 descending_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 result_28;
  {
    {
      {
        TallyArray_0_talxns6pf1* destX60Qh_685 = (&(*(&result_28)).fld_1);
        {
          {
            X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_687 = (&(*destX60Qh_685).inner_0);
            {
              (*destX60Qh_687) = NIM_NIL;
              returnLabelX60Qh_688: ;}}
          returnLabelX60Qh_686: ;}}
      returnLabelX60Qh_684: ;}}
  result_28.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 X60Qx_22 = sort_0_cpuy20tdr1(a_29.inner_0, axis_6, descending_0);
  if  (X60Qx_22.fld_0) {
    result_28.fld_0 = X60Qx_22.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_34 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_691 = X60Qx_22.fld_1;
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
    exc_0_sysvq0asl = X60QexitExc_34;
    return result_28;}
  ;
  TallyArray_0_talxns6pf1* X60Qlhs_18 = (&result_28.fld_1);
  {
    TallyArray_0_talxns6pf1 destX60Qh_694 = (*X60Qlhs_18);
    {
      {
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_696 = destX60Qh_694.inner_0;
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
  TallyArray_0_talxns6pf1 X60Qxc_17;
  {
    X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* innerX60Qh_699 = X60Qx_22.fld_1;
    NI64 askedX60Qh_700 = a_29.asked_0;
    {
      {
        {
          {
            X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_707 = (&(*(&X60Qxc_17)).inner_0);
            {
              (*destX60Qh_707) = NIM_NIL;
              returnLabelX60Qh_708: ;}}
          returnLabelX60Qh_706: ;}}
      NI64 X60QxX60Qh_702;
      {
        {
          if  (((NI64)IL64(1000000)) < ((NI64)(askedX60Qh_700 + IL64(1)))) {
            {
              X60QxX60Qh_702 = ((NI64)IL64(1000000));}}
          else {
            {
              X60QxX60Qh_702 = ((NI64)(askedX60Qh_700 + IL64(1)));}}
          ;
          returnLabelX60Qh_712: ;}}
      X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60QxcX60Qh_703;
      {
        {
          if  (innerX60Qh_699) {
            arcInc_0_sysvq0asl((&(*innerX60Qh_699).r_00));}
          ;
          X60QxcX60Qh_703 = innerX60Qh_699;
          returnLabelX60Qh_715: ;}}
      X60Qxc_17 = (TallyArray_0_talxns6pf1){
        .inner_0 = X60QxcX60Qh_703, .asked_0 = X60QxX60Qh_702}
      ;
      returnLabelX60Qh_704: ;}}
  (*X60Qlhs_18) = X60Qxc_17;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_35 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_718 = X60Qx_22.fld_1;
        {
          if  (destX60Qh_718) {
            NB8 X60QxX60Qh_719 = arcDec_0_sysvq0asl((&(*destX60Qh_718).r_00));
            if  (X60QxX60Qh_719) {
              eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_718).d_00));
              deallocFixed_0_sysvq0asl(destX60Qh_718);}
            ;}
          ;
          returnLabelX60Qh_720: ;}}
      returnLabelX60Qh_717: ;}}
  exc_0_sysvq0asl = X60QexitExc_35;
  return result_28;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 argsort_0_talxns6pf1(TallyArray_0_talxns6pf1 a_30, NI64 axis_7, NB8 descending_1){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 result_29;
  {
    {
      {
        TallyArray_0_talxns6pf1* destX60Qh_723 = (&(*(&result_29)).fld_1);
        {
          {
            X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_725 = (&(*destX60Qh_723).inner_0);
            {
              (*destX60Qh_725) = NIM_NIL;
              returnLabelX60Qh_726: ;}}
          returnLabelX60Qh_724: ;}}
      returnLabelX60Qh_722: ;}}
  result_29.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 X60Qx_23 = argsort_0_cpuy20tdr1(a_30.inner_0, axis_7, descending_1);
  if  (X60Qx_23.fld_0) {
    result_29.fld_0 = X60Qx_23.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_36 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_729 = X60Qx_23.fld_1;
          {
            if  (destX60Qh_729) {
              NB8 X60QxX60Qh_730 = arcDec_0_sysvq0asl((&(*destX60Qh_729).r_00));
              if  (X60QxX60Qh_730) {
                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_729).d_00));
                deallocFixed_0_sysvq0asl(destX60Qh_729);}
              ;}
            ;
            returnLabelX60Qh_731: ;}}
        returnLabelX60Qh_728: ;}}
    exc_0_sysvq0asl = X60QexitExc_36;
    return result_29;}
  ;
  TallyArray_0_talxns6pf1* X60Qlhs_19 = (&result_29.fld_1);
  {
    TallyArray_0_talxns6pf1 destX60Qh_732 = (*X60Qlhs_19);
    {
      {
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_734 = destX60Qh_732.inner_0;
        {
          if  (destX60Qh_734) {
            NB8 X60QxX60Qh_735 = arcDec_0_sysvq0asl((&(*destX60Qh_734).r_00));
            if  (X60QxX60Qh_735) {
              eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_734).d_00));
              deallocFixed_0_sysvq0asl(destX60Qh_734);}
            ;}
          ;
          returnLabelX60Qh_736: ;}}
      returnLabelX60Qh_733: ;}}
  TallyArray_0_talxns6pf1 X60Qxc_18;
  {
    X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* innerX60Qh_737 = X60Qx_23.fld_1;
    NI64 askedX60Qh_738 = a_30.asked_0;
    {
      {
        {
          {
            X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_745 = (&(*(&X60Qxc_18)).inner_0);
            {
              (*destX60Qh_745) = NIM_NIL;
              returnLabelX60Qh_746: ;}}
          returnLabelX60Qh_744: ;}}
      NI64 X60QxX60Qh_740;
      {
        {
          if  (((NI64)IL64(1000000)) < ((NI64)(askedX60Qh_738 + IL64(1)))) {
            {
              X60QxX60Qh_740 = ((NI64)IL64(1000000));}}
          else {
            {
              X60QxX60Qh_740 = ((NI64)(askedX60Qh_738 + IL64(1)));}}
          ;
          returnLabelX60Qh_750: ;}}
      X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60QxcX60Qh_741;
      {
        {
          if  (innerX60Qh_737) {
            arcInc_0_sysvq0asl((&(*innerX60Qh_737).r_00));}
          ;
          X60QxcX60Qh_741 = innerX60Qh_737;
          returnLabelX60Qh_753: ;}}
      X60Qxc_18 = (TallyArray_0_talxns6pf1){
        .inner_0 = X60QxcX60Qh_741, .asked_0 = X60QxX60Qh_740}
      ;
      returnLabelX60Qh_742: ;}}
  (*X60Qlhs_19) = X60Qxc_18;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_37 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_756 = X60Qx_23.fld_1;
        {
          if  (destX60Qh_756) {
            NB8 X60QxX60Qh_757 = arcDec_0_sysvq0asl((&(*destX60Qh_756).r_00));
            if  (X60QxX60Qh_757) {
              eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_756).d_00));
              deallocFixed_0_sysvq0asl(destX60Qh_756);}
            ;}
          ;
          returnLabelX60Qh_758: ;}}
      returnLabelX60Qh_755: ;}}
  exc_0_sysvq0asl = X60QexitExc_37;
  return result_29;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 search_0_talxns6pf1(TallyArray_0_talxns6pf1 a_31, TallyArray_0_talxns6pf1 probes_0, NB8 right_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 result_30;
  {
    {
      {
        TallyArray_0_talxns6pf1* destX60Qh_761 = (&(*(&result_30)).fld_1);
        {
          {
            X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_763 = (&(*destX60Qh_761).inner_0);
            {
              (*destX60Qh_763) = NIM_NIL;
              returnLabelX60Qh_764: ;}}
          returnLabelX60Qh_762: ;}}
      returnLabelX60Qh_760: ;}}
  result_30.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 X60Qx_24 = search_0_cpuy20tdr1(a_31.inner_0, probes_0.inner_0, right_0);
  if  (X60Qx_24.fld_0) {
    result_30.fld_0 = X60Qx_24.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_38 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_767 = X60Qx_24.fld_1;
          {
            if  (destX60Qh_767) {
              NB8 X60QxX60Qh_768 = arcDec_0_sysvq0asl((&(*destX60Qh_767).r_00));
              if  (X60QxX60Qh_768) {
                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_767).d_00));
                deallocFixed_0_sysvq0asl(destX60Qh_767);}
              ;}
            ;
            returnLabelX60Qh_769: ;}}
        returnLabelX60Qh_766: ;}}
    exc_0_sysvq0asl = X60QexitExc_38;
    return result_30;}
  ;
  TallyArray_0_talxns6pf1* X60Qlhs_20 = (&result_30.fld_1);
  {
    TallyArray_0_talxns6pf1 destX60Qh_770 = (*X60Qlhs_20);
    {
      {
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_772 = destX60Qh_770.inner_0;
        {
          if  (destX60Qh_772) {
            NB8 X60QxX60Qh_773 = arcDec_0_sysvq0asl((&(*destX60Qh_772).r_00));
            if  (X60QxX60Qh_773) {
              eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_772).d_00));
              deallocFixed_0_sysvq0asl(destX60Qh_772);}
            ;}
          ;
          returnLabelX60Qh_774: ;}}
      returnLabelX60Qh_771: ;}}
  TallyArray_0_talxns6pf1 X60Qxc_19;
  {
    X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* innerX60Qh_775 = X60Qx_24.fld_1;
    NI64 askedX60Qh_776 = ((NI64)(a_31.asked_0 + probes_0.asked_0));
    {
      {
        {
          {
            X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_783 = (&(*(&X60Qxc_19)).inner_0);
            {
              (*destX60Qh_783) = NIM_NIL;
              returnLabelX60Qh_784: ;}}
          returnLabelX60Qh_782: ;}}
      NI64 X60QxX60Qh_778;
      {
        {
          if  (((NI64)IL64(1000000)) < ((NI64)(askedX60Qh_776 + IL64(1)))) {
            {
              X60QxX60Qh_778 = ((NI64)IL64(1000000));}}
          else {
            {
              X60QxX60Qh_778 = ((NI64)(askedX60Qh_776 + IL64(1)));}}
          ;
          returnLabelX60Qh_788: ;}}
      X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60QxcX60Qh_779;
      {
        {
          if  (innerX60Qh_775) {
            arcInc_0_sysvq0asl((&(*innerX60Qh_775).r_00));}
          ;
          X60QxcX60Qh_779 = innerX60Qh_775;
          returnLabelX60Qh_791: ;}}
      X60Qxc_19 = (TallyArray_0_talxns6pf1){
        .inner_0 = X60QxcX60Qh_779, .asked_0 = X60QxX60Qh_778}
      ;
      returnLabelX60Qh_780: ;}}
  (*X60Qlhs_20) = X60Qxc_19;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_39 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_794 = X60Qx_24.fld_1;
        {
          if  (destX60Qh_794) {
            NB8 X60QxX60Qh_795 = arcDec_0_sysvq0asl((&(*destX60Qh_794).r_00));
            if  (X60QxX60Qh_795) {
              eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_794).d_00));
              deallocFixed_0_sysvq0asl(destX60Qh_794);}
            ;}
          ;
          returnLabelX60Qh_796: ;}}
      returnLabelX60Qh_793: ;}}
  exc_0_sysvq0asl = X60QexitExc_39;
  return result_30;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 matrixProduct_0_talxns6pf1(TallyArray_0_talxns6pf1 a_32, TallyArray_0_talxns6pf1 b_5){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX54allyX41rrayX2e0X2etalxns6pf1_dis5o5k5u1 result_31;
  {
    {
      {
        TallyArray_0_talxns6pf1* destX60Qh_799 = (&(*(&result_31)).fld_1);
        {
          {
            X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_801 = (&(*destX60Qh_799).inner_0);
            {
              (*destX60Qh_801) = NIM_NIL;
              returnLabelX60Qh_802: ;}}
          returnLabelX60Qh_800: ;}}
      returnLabelX60Qh_798: ;}}
  result_31.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 X60Qx_25 = matrixProduct_0_cpuy20tdr1(a_32.inner_0, b_5.inner_0);
  if  (X60Qx_25.fld_0) {
    result_31.fld_0 = X60Qx_25.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_40 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_805 = X60Qx_25.fld_1;
          {
            if  (destX60Qh_805) {
              NB8 X60QxX60Qh_806 = arcDec_0_sysvq0asl((&(*destX60Qh_805).r_00));
              if  (X60QxX60Qh_806) {
                eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_805).d_00));
                deallocFixed_0_sysvq0asl(destX60Qh_805);}
              ;}
            ;
            returnLabelX60Qh_807: ;}}
        returnLabelX60Qh_804: ;}}
    exc_0_sysvq0asl = X60QexitExc_40;
    return result_31;}
  ;
  TallyArray_0_talxns6pf1* X60Qlhs_21 = (&result_31.fld_1);
  {
    TallyArray_0_talxns6pf1 destX60Qh_808 = (*X60Qlhs_21);
    {
      {
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_810 = destX60Qh_808.inner_0;
        {
          if  (destX60Qh_810) {
            NB8 X60QxX60Qh_811 = arcDec_0_sysvq0asl((&(*destX60Qh_810).r_00));
            if  (X60QxX60Qh_811) {
              eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_810).d_00));
              deallocFixed_0_sysvq0asl(destX60Qh_810);}
            ;}
          ;
          returnLabelX60Qh_812: ;}}
      returnLabelX60Qh_809: ;}}
  TallyArray_0_talxns6pf1 X60Qxc_20;
  {
    X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* innerX60Qh_813 = X60Qx_25.fld_1;
    NI64 askedX60Qh_814 = ((NI64)(a_32.asked_0 + b_5.asked_0));
    {
      {
        {
          {
            X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_821 = (&(*(&X60Qxc_20)).inner_0);
            {
              (*destX60Qh_821) = NIM_NIL;
              returnLabelX60Qh_822: ;}}
          returnLabelX60Qh_820: ;}}
      NI64 X60QxX60Qh_816;
      {
        {
          if  (((NI64)IL64(1000000)) < ((NI64)(askedX60Qh_814 + IL64(1)))) {
            {
              X60QxX60Qh_816 = ((NI64)IL64(1000000));}}
          else {
            {
              X60QxX60Qh_816 = ((NI64)(askedX60Qh_814 + IL64(1)));}}
          ;
          returnLabelX60Qh_826: ;}}
      X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60QxcX60Qh_817;
      {
        {
          if  (innerX60Qh_813) {
            arcInc_0_sysvq0asl((&(*innerX60Qh_813).r_00));}
          ;
          X60QxcX60Qh_817 = innerX60Qh_813;
          returnLabelX60Qh_829: ;}}
      X60Qxc_20 = (TallyArray_0_talxns6pf1){
        .inner_0 = X60QxcX60Qh_817, .asked_0 = X60QxX60Qh_816}
      ;
      returnLabelX60Qh_818: ;}}
  (*X60Qlhs_21) = X60Qxc_20;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_41 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_832 = X60Qx_25.fld_1;
        {
          if  (destX60Qh_832) {
            NB8 X60QxX60Qh_833 = arcDec_0_sysvq0asl((&(*destX60Qh_832).r_00));
            if  (X60QxX60Qh_833) {
              eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_832).d_00));
              deallocFixed_0_sysvq0asl(destX60Qh_832);}
            ;}
          ;
          returnLabelX60Qh_834: ;}}
      returnLabelX60Qh_831: ;}}
  exc_0_sysvq0asl = X60QexitExc_41;
  return result_31;}
ErrorCode_0_sysvq0asl writeWhere_0_talxns6pf1(TallyArray_0_talxns6pf1* a_33, TallyArray_0_talxns6pf1 mask_0, TallyArray_0_talxns6pf1 b_6){
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = writeWhere_0_cpuy20tdr1((&(*a_33).inner_0), mask_0.inner_0, b_6.inner_0);
  if  (X60QcanRaise_0) {
    return X60QcanRaise_0;}
  ;
  NI64 X60Qx_26;
  {
    NI64 askedX60Qh_835 = ((NI64)(((NI64)(((NI64)((*a_33).asked_0 + mask_0.asked_0)) + b_6.asked_0)) + IL64(1)));
    {
      if  (((NI64)IL64(1000000)) < askedX60Qh_835) {
        {
          X60Qx_26 = ((NI64)IL64(1000000));}}
      else {
        {
          X60Qx_26 = askedX60Qh_835;}}
      ;
      returnLabelX60Qh_838: ;}}
  (*a_33).asked_0 = X60Qx_26;
  return IL64(0);}
void eQdestroyQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(TallyArray_0_talxns6pf1 dest_0){
  {
    X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_1028 = dest_0.inner_0;
    {
      if  (destX60Qh_1028) {
        NB8 X60QxX60Qh_1029 = arcDec_0_sysvq0asl((&(*destX60Qh_1028).r_00));
        if  (X60QxX60Qh_1029) {
          eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_1028).d_00));
          deallocFixed_0_sysvq0asl(destX60Qh_1028);}
        ;}
      ;
      returnLabelX60Qh_1030: ;}}}
void eQwasmovedQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(TallyArray_0_talxns6pf1* dest_0){
  {
    X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** destX60Qh_1031 = (&(*dest_0).inner_0);
    {
      (*destX60Qh_1031) = NIM_NIL;
      returnLabelX60Qh_1032: ;}}}
TallyArray_0_talxns6pf1 eQdupQ_SX54allyX41rrayX2e0X2etalxns6pf1_0_talxns6pf1(TallyArray_0_talxns6pf1 src_0){
  TallyArray_0_talxns6pf1 dest_0;
  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60Qx_63;
  {
    X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* srcX60Qh_1033 = src_0.inner_0;
    {
      if  (srcX60Qh_1033) {
        arcInc_0_sysvq0asl((&(*srcX60Qh_1033).r_00));}
      ;
      X60Qx_63 = srcX60Qh_1033;
      returnLabelX60Qh_1035: ;}}
  dest_0.inner_0 = X60Qx_63;
  dest_0.asked_0 = src_0.asked_0;
  return dest_0;}
X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* eQdupQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_talxns6pf1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* src_0){
  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* dest_0;
  if  (src_0) {
    arcInc_0_sysvq0asl((&(*src_0).r_00));}
  ;
  dest_0 = src_0;
  return dest_0;}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_talxns6pf1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_cpuy20tdr1 dest_0){
  {
    X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_1058 = dest_0.fld_1;
    {
      if  (destX60Qh_1058) {
        NB8 X60QxX60Qh_1059 = arcDec_0_sysvq0asl((&(*destX60Qh_1058).r_00));
        if  (X60QxX60Qh_1059) {
          eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_1058).d_00));
          deallocFixed_0_sysvq0asl(destX60Qh_1058);}
        ;}
      ;
      returnLabelX60Qh_1060: ;}}}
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
