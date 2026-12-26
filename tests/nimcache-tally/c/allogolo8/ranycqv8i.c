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
typedef struct Rtti_0_sysvq0asl Rtti_0_sysvq0asl;
typedef struct LongString_0_sysvq0asl LongString_0_sysvq0asl;
typedef struct X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8 X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8;
typedef struct X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1 X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1;
typedef struct X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1;
typedef struct X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm;
typedef struct X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs;
typedef struct X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1;
typedef struct Reading_0_tap0nnptj1 Reading_0_tap0nnptj1;
typedef struct seq_0_Igsxz3n_proukbwr2{
  NI64 len_0;
  NU32* data_0;}
seq_0_Igsxz3n_proukbwr2;
typedef struct RandomState_Obj_0_ranycqv8i{
  seq_0_Igsxz3n_proukbwr2 key_0;
  NI64 pos_0;
  NB8 hasGauss_0;
  NF64 gauss_0;}
RandomState_Obj_0_ranycqv8i;
typedef struct Pieces_0_ranycqv8i{
  NU32 buf_0;
  NI64 left_0;}
Pieces_0_ranycqv8i;
typedef struct Nothing_0_ranycqv8i{
  }
Nothing_0_ranycqv8i;
typedef struct openArray_0_Ij9i6zj_alg6wab0a{
  NI64* a_0;
  NI64 len_0;}
openArray_0_Ij9i6zj_alg6wab0a;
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
typedef struct seq_0_Ijmiee61_con0ljxz8{
  NI64 len_0;
  NU64* data_0;}
seq_0_Ijmiee61_con0ljxz8;
typedef struct X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8{
  NI r_00;
  RandomState_Obj_0_ranycqv8i d_00;}
X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8;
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
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8{
  ErrorCode_0_sysvq0asl fld_0;
  X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5{
  ErrorCode_0_sysvq0asl fld_0;
  NI64 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5;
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
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm{
  ErrorCode_0_sysvq0asl fld_0;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm;
typedef struct X60Qt_0_IAarrayAiS64ZS1_ans73xenm{
  NI64 a[IL64(1)];}
X60Qt_0_IAarrayAiS64ZS1_ans73xenm;
typedef struct X60Qt_0_IAarrayAiS64ZS2_ans73xenm{
  NI64 a[IL64(2)];}
X60Qt_0_IAarrayAiS64ZS2_ans73xenm;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm{
  ErrorCode_0_sysvq0asl fld_0;
  NF64 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm;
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
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49zimvvd1_fou1hvkhq{
  ErrorCode_0_sysvq0asl fld_0;
  seq_0_Izimvvd1_ans73xenm fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49zimvvd1_fou1hvkhq;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201{
  ErrorCode_0_sysvq0asl fld_0;
  seq_0_Iotb7mc_alg6wab0a fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201;
typedef struct LongString_0_sysvq0asl{
  NI64 fullLen_0;
  NI64 rc_0;
  NI64 capImpl_0;
  NC8 data_0[];}
LongString_0_sysvq0asl;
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
typedef struct Rtti_0_sysvq0asl{
  NI64 dl_0;
  NU32* dy_0;
  void* mt_0[];}
Rtti_0_sysvq0asl;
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
static inline void putQ_8_Ikew20y_ranycqv8i(seq_0_Igsxz3n_proukbwr2* s_19, NI64 i_9, NU32 elem_7);
seq_0_Igsxz3n_proukbwr2 newSeq_1_I0pmh1mX60Qbody_0_ranycqv8i(NI64 sizeX60Qb_33);
static inline seq_0_Iotb7mc_alg6wab0a newSeqUninit_0_I7whkjh1X60Qbody_0_ranycqv8i(NI64 sizeX60Qb_36);
seq_0_Izimvvd1_ans73xenm newSeq_1_I8d2i0y1X60Qbody_0_ranycqv8i(NI64 sizeX60Qb_39);
static inline NF64* getQ_8_IcpmxdmX60Qbody_0_ranycqv8i(seq_0_Izimvvd1_ans73xenm* sX60Qb_36, NI64 iX60Qb_20);
static inline seq_0_Izimvvd1_ans73xenm newSeqUninit_0_I02czk9X60Qbody_0_ranycqv8i(NI64 sizeX60Qb_41);
static inline NI64* getQ_11_I07krrj1X60Qbody_0_ranycqv8i(openArray_0_Ij9i6zj_alg6wab0a xX60Qb_18, NI64 idxX60Qb_2);
static inline NF64* getQ_11_In0lw1jX60Qbody_0_ranycqv8i(openArray_0_I8jqt5c1_ask5c81m5 xX60Qb_19, NI64 idxX60Qb_3);
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm dest_0);
void eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0);
void eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** dest_0);
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_ranycqv8i(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm* dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_ranycqv8i(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm* dest_0);
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49zimvvd1_0_ranycqv8i(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49zimvvd1_fou1hvkhq* dest_0);
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_ranycqv8i(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201* dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_ranycqv8i(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49zimvvd1_0_ranycqv8i(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49zimvvd1_fou1hvkhq dest_0);
static inline NU32* getQ_8_I1luqda1_proukbwr2(seq_0_Igsxz3n_proukbwr2* s_52, NI64 i_87);
static inline NI64 len_3_I3cga53_proukbwr2(seq_0_Igsxz3n_proukbwr2 s_53);
static inline NI64 nimCheckDiv(NI64 d_0);
extern NF64 ln_1_exphgqim9(NF64 x_3);
static inline void nimStrWasMoved(string_0_sysvq0asl* s_48);
extern void addInt_0_sysvq0asl(string_0_sysvq0asl* s_0, NI64 x_266);
extern string_0_sysvq0asl ampQ_3_sysvq0asl(string_0_sysvq0asl a_72, string_0_sysvq0asl b_22);
extern ErrorCode_0_sysvq0asl fail_0_faignbvsy1(string_0_sysvq0asl msg_0);
extern __thread X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* exc_0_sysvq0asl;
extern void nimStrDestroy(string_0_sysvq0asl s_49);
static inline NB8 arcDec_0_sysvq0asl(NI64* memLoc_1);
extern void dealloc_1_sysvq0asl(void* p_28);
static inline void seqFenceExit_0_sysvq0asl(NB8 fenced_0);
extern void deallocFixed_0_sysvq0asl(void* p_30);
extern void* allocFixed_0_sysvq0asl(NI64 size_35);
extern N_NOINLINE void __attribute__((noreturn)) panicOutOfMem_0_sysvq0asl(void);
extern NI64 allocatedSize_0_sysvq0asl(void* p_29);
static inline NI64 recalcCap_0_sysvq0asl(NI64 oldCap_0, NI64 addedElements_0);
extern void* realloc_1_sysvq0asl(void* p_27, NI64 size_34);
extern X60Qt_0_IAiS64ZSEAnimcallZAfalseZAR17_sysvq0asl oomHandler_0_sysvq0asl;
static inline NI64 len_6_I1j98r6_ans73xenm(openArray_0_Ij9i6zj_alg6wab0a a_25);
extern seq_0_Iotb7mc_alg6wab0a atQ_2_Ia7a1h51_bachjlq201(openArray_0_Ij9i6zj_alg6wab0a a_43);
extern string_0_sysvq0asl shapeText_0_val65rcmq1(seq_0_Iotb7mc_alg6wab0a shape_2);
extern void eQdestroy_1_Iez2nr5_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_7);
extern Values_0_val65rcmq1 emptyValues_0_val65rcmq1(DType_0_dtyez3dct1 dtype_0, seq_0_Iotb7mc_alg6wab0a shape_1);
static inline void add_0_Irfqsxp_con0ljxz8(seq_0_Izimvvd1_ans73xenm* s_55, NF64 elem_14);
extern ErrorCode_0_sysvq0asl settled_0_defnmf4di(Values_0_val65rcmq1* v_0, Backend_0_dis5o5k5u1 b_3);
extern void eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1(Values_0_val65rcmq1* dest_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm asarray_0_bachjlq201(Values_0_val65rcmq1* v_0, Backend_0_dis5o5k5u1 backend_0);
extern seq_0_Iotb7mc_alg6wab0a atQ_0_Iq62prd_ans73xenm(X60Qt_0_IAarrayAiS64ZS1_ans73xenm a_18);
extern void eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1(Array_Obj_0_dis5o5k5u1 dest_0);
extern seq_0_Iotb7mc_alg6wab0a atQ_0_Igs0bam1_ans73xenm(X60Qt_0_IAarrayAiS64ZS2_ans73xenm a_21);
extern string_0_sysvq0asl dollarQ_8_sysvq0asl(NF64 x_412);
extern NI64 len_4_sysvq0asl(string_0_sysvq0asl s_38);
extern string_0_sysvq0asl newStringOfCap_0_sysvq0asl(NI64 len_8);
extern void add_2_sysvq0asl(string_0_sysvq0asl* s_61, string_0_sysvq0asl part_0);
extern DKind_0_dtyez3dct1 kind_0_dtyez3dct1(DType_0_dtyez3dct1 d_1);
extern string_0_sysvq0asl name_0_dtyez3dct1(DType_0_dtyez3dct1 d_0);
extern string_0_sysvq0asl dollarQ_6_Iubkifn_braz3ue8c(NI64 x_9);
static inline openArray_0_Ij9i6zj_alg6wab0a toOpenArray_1_I0f1kd4_ans73xenm(seq_0_Iotb7mc_alg6wab0a* s_13);
extern NI64 bits_0_dtyez3dct1(DType_0_dtyez3dct1 d_2);
static inline void add_0_I388oob1_con0ljxz8(seq_0_Ijmiee61_con0ljxz8* s_57, NU64 elem_15);
static inline void add_0_I8fahwb_ask5c81m5(seq_0_Iotb7mc_alg6wab0a* s_18, NI64 elem_1);
extern N_NOINLINE void __attribute__((noreturn)) panic_0_sysvq0asl(string_0_sysvq0asl s_81);
extern LongString_0_sysvq0asl const strlit_0_I12772532834582577562_ans73xenm;
extern LongString_0_sysvq0asl const strlit_0_I7548690297617547839_ans73xenm;
extern LongString_0_sysvq0asl const strlit_0_I18379272799612419387_alg6wab0a;
extern void* alloc_1_sysvq0asl(NI64 size_32);
extern LongString_0_sysvq0asl const strlit_0_I17883998204239970631_alg6wab0a;
static inline void eQwasMoved_1_Ia0kll01_alg6wab0a(seq_0_Iotb7mc_alg6wab0a* s_8);
extern seq_0_Iotb7mc_alg6wab0a newSeq_1_Ifq0odo1_bufycwoyy1(NI64 size_4);
static inline void putQ_8_Ijgx1q61_bufycwoyy1(seq_0_Iotb7mc_alg6wab0a* s_11, NI64 i_6, NI64 elem_2);
static inline NI64* getQ_8_Ii9b88k_ans73xenm(seq_0_Iotb7mc_alg6wab0a* s_9, NI64 i_5);
static inline NI64 len_3_I12oavy1_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_15);
extern LongString_0_sysvq0asl const strlit_0_I5662283399885705083_cpuy20tdr1;
extern LongString_0_sysvq0asl const strlit_0_I13062269031966029943_bufycwoyy1;
extern seq_0_Iotb7mc_alg6wab0a shape_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_2);
extern Backend_0_dis5o5k5u1 backend_1_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm take_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_1, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* indices_0, NI64 axis_5);
extern NB8 has_0_bachjlq201(Backend_0_dis5o5k5u1 b_1, Capability_0_connwz6a8 c_0);
extern string_0_sysvq0asl name_0_bachjlq201(Backend_0_dis5o5k5u1 b_0);
extern ErrorCode_0_sysvq0asl write_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_13, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* b_6);
static inline void eQwasMoved_1_Iu8y1ro1_ans73xenm(seq_0_Izimvvd1_ans73xenm* s_41);
static inline NI64 len_3_I9o6asf_ans73xenm(seq_0_Izimvvd1_ans73xenm s_49);
static inline void putQ_8_I2kr6wk1_con0ljxz8(seq_0_Izimvvd1_ans73xenm* s_78, NI64 i_22, NF64 elem_20);
static inline NF64* getQ_8_Icpmxdm_ans73xenm(seq_0_Izimvvd1_ans73xenm* s_5, NI64 i_3);
extern DType_0_dtyez3dct1 dtype_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_1);
extern NB8 isRealFloat_0_dtyez3dct1(DType_0_dtyez3dct1 d_5);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm values_1_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_3);
extern void eQdestroy_1_Ittbaxj1_ans73xenm(seq_0_Izimvvd1_ans73xenm s_40);
static inline openArray_0_I8jqt5c1_ask5c81m5 toOpenArray_1_I4quhor1_ask8eew22(seq_0_Izimvvd1_ans73xenm* s_3);
static inline NI64 len_6_Ikw51oq1_ask5c81m5(openArray_0_I8jqt5c1_ask5c81m5 a_16);
static inline NF64 abs_1_sysvq0asl(NF64 x_378);
extern seq_0_Izimvvd1_ans73xenm eQdup_1_Imfj8kj_ans73xenm(seq_0_Izimvvd1_ans73xenm a_32);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm reshape_1_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_24, seq_0_Iotb7mc_alg6wab0a shape_2);
extern LongString_0_sysvq0asl const strlit_0_I254376287442003950_bufycwoyy1;
extern LongString_0_sysvq0asl const strlit_0_I5800680306735620323_bufycwoyy1;
static inline NI64 memSizeInBytes_0_Ioqvae11_proukbwr2(NI64 size_36);
static inline NI64 memSizeInBytes_0_I9xmoo4_ans73xenm(NI64 size_14);
extern void eQwasmovedQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1(Values_0_val65rcmq1* dest_0);
extern LongString_0_sysvq0asl const strlit_0_I6183454302388661071_sysvq0asl;
LongString_0_sysvq0asl const strlit_0_I8896465218306060886_ranycqv8i = {
  .fullLen_0 = IL64(40), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "a seed is between 0 and 4294967295, not "}
;
LongString_0_sysvq0asl const strlit_0_I3063674712092736528_ranycqv8i = {
  .fullLen_0 = IL64(42), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "a seed of several numbers has at least one"}
;
LongString_0_sysvq0asl const strlit_0_I15359062854869403851_ranycqv8i = {
  .fullLen_0 = IL64(31), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "a size has no negative length: "}
;
LongString_0_sysvq0asl const strlit_0_I13091523095294780883_ranycqv8i = {
  .fullLen_0 = IL64(13), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "uniform from "}
;
LongString_0_sysvq0asl const strlit_0_I4140434696781982635_ranycqv8i = {
  .fullLen_0 = IL64(25), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = ": the range is not finite"}
;
LongString_0_sysvq0asl const strlit_0_I7505034842912139185_ranycqv8i = {
  .fullLen_0 = IL64(27), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "normal with a deviation of "}
;
LongString_0_sysvq0asl const strlit_0_I16921628980435281619_ranycqv8i = {
  .fullLen_0 = IL64(27), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "exponential with a mean of "}
;
LongString_0_sysvq0asl const strlit_0_I8419337785263198666_ranycqv8i = {
  .fullLen_0 = IL64(33), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "randint draws whole numbers, not "}
;
LongString_0_sysvq0asl const strlit_0_I15256372487990745599_ranycqv8i = {
  .fullLen_0 = IL64(13), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "randint from "}
;
LongString_0_sysvq0asl const strlit_0_I12788739478940006543_ranycqv8i = {
  .fullLen_0 = IL64(22), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = ": nothing to draw from"}
;
LongString_0_sysvq0asl const strlit_0_I8472344905349019349_ranycqv8i = {
  .fullLen_0 = IL64(9), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "randint: "}
;
LongString_0_sysvq0asl const strlit_0_I3588778874149125168_ranycqv8i = {
  .fullLen_0 = IL64(15), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " is below what "}
;
LongString_0_sysvq0asl const strlit_0_I16144464460338440272_ranycqv8i = {
  .fullLen_0 = IL64(15), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " is above what "}
;
LongString_0_sysvq0asl const strlit_0_I9635382188367122187_ranycqv8i = {
  .fullLen_0 = IL64(38), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "a permutation of an array with no axis"}
;
LongString_0_sysvq0asl const strlit_0_I10502163895743341876_ranycqv8i = {
  .fullLen_0 = IL64(34), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "a shuffle of an array with no axis"}
;
LongString_0_sysvq0asl const strlit_0_I7709824859394004137_ranycqv8i = {
  .fullLen_0 = IL64(37), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "shuffle writes in place: the backend "}
;
LongString_0_sysvq0asl const strlit_0_I16796022141919860127_ranycqv8i = {
  .fullLen_0 = IL64(15), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " is not indexed"}
;
LongString_0_sysvq0asl const strlit_0_I5610750931921815993_ranycqv8i = {
  .fullLen_0 = IL64(22), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "choice: p has one axis"}
;
LongString_0_sysvq0asl const strlit_0_I3738826220522838900_ranycqv8i = {
  .fullLen_0 = IL64(14), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "choice: p has "}
;
LongString_0_sysvq0asl const strlit_0_I1184648170512133088_ranycqv8i = {
  .fullLen_0 = IL64(13), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " numbers for "}
;
LongString_0_sysvq0asl const strlit_0_I1353882733178113669_ranycqv8i = {
  .fullLen_0 = IL64(15), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " to choose from"}
;
LongString_0_sysvq0asl const strlit_0_I15100922345616599206_ranycqv8i = {
  .fullLen_0 = IL64(28), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "choice: p holds floats, not "}
;
LongString_0_sysvq0asl const strlit_0_I18031592629966011020_ranycqv8i = {
  .fullLen_0 = IL64(21), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "choice: p holds a NaN"}
;
LongString_0_sysvq0asl const strlit_0_I12174191620856602813_ranycqv8i = {
  .fullLen_0 = IL64(33), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "choice: p holds a negative number"}
;
LongString_0_sysvq0asl const strlit_0_I16296366044798277207_ranycqv8i = {
  .fullLen_0 = IL64(27), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "choice: p does not sum to 1"}
;
LongString_0_sysvq0asl const strlit_0_I15148604776594857537_ranycqv8i = {
  .fullLen_0 = IL64(30), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "choice: nothing to choose from"}
;
LongString_0_sysvq0asl const strlit_0_I16675370180367913548_ranycqv8i = {
  .fullLen_0 = IL64(8), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "choice: "}
;
LongString_0_sysvq0asl const strlit_0_I2223950127171045839_ranycqv8i = {
  .fullLen_0 = IL64(22), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " different ones among "}
;
LongString_0_sysvq0asl const strlit_0_I13739658185177438614_ranycqv8i = {
  .fullLen_0 = IL64(45), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "choice: p has fewer numbers above 0 than the "}
;
LongString_0_sysvq0asl const strlit_0_I2106178211906464246_ranycqv8i = {
  .fullLen_0 = IL64(10), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " asked for"}
;
LongString_0_sysvq0asl const strlit_0_I15691394814157838669_ranycqv8i = {
  .fullLen_0 = IL64(45), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "choice: the array to choose from has one axis"}
;
void seedWord_0_ranycqv8i(X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* rng_0, NU32 seed_0){
  NU32 s_0 = seed_0;
  NI64 k_0 = IL64(0);
  if  (k_0 < ((NI64)IL64(624))) {
    while  (NIM_TRUE) {
      {
        putQ_8_Ikew20y_ranycqv8i((&(*rng_0).d_00.key_0), k_0, s_0);
        s_0 = ((NU32)(((NU32)(((NU32)1812433253ull) * ((NU32)(s_0 ^ ((NU32)(s_0 >> IL64(30))))))) + ((NU32)((NI64)(k_0 + IL64(1))))));
        k_0 = ((NI64)(k_0 + IL64(1)));}
      if (!(k_0 < ((NI64)IL64(624)))) break;}}
  ;
  XC2QXB4Qlx_1: ;
  (*rng_0).d_00.pos_0 = ((NI64)IL64(624));
  (*rng_0).d_00.hasGauss_0 = NIM_FALSE;
  (*rng_0).d_00.gauss_0 = 0.0;}
void seedWords_0_ranycqv8i(X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* rng_1, seq_0_Igsxz3n_proukbwr2 words_0){
  putQ_8_Ikew20y_ranycqv8i((&(*rng_1).d_00.key_0), IL64(0), ((NU32)19650218ull));
  NI64 k_1 = IL64(1);
  if  (k_1 < ((NI64)IL64(624))) {
    while  (NIM_TRUE) {
      {
        NU32* X60Qx_0 = getQ_8_I1luqda1_proukbwr2((&(*rng_1).d_00.key_0), ((NI64)(k_1 - IL64(1))));
        NU32* X60Qx_1 = getQ_8_I1luqda1_proukbwr2((&(*rng_1).d_00.key_0), ((NI64)(k_1 - IL64(1))));
        putQ_8_Ikew20y_ranycqv8i((&(*rng_1).d_00.key_0), k_1, ((NU32)(((NU32)(((NU32)1812433253ull) * ((NU32)((*X60Qx_0) ^ ((NU32)((*X60Qx_1) >> IL64(30))))))) + ((NU32)k_1))));
        k_1 = ((NI64)(k_1 + IL64(1)));}
      if (!(k_1 < ((NI64)IL64(624)))) break;}}
  ;
  XC2QXB4Qlx_1: ;
  NI64 i_2 = IL64(1);
  NI64 j_0 = IL64(0);
  NI64 left_0 = ((NI64)IL64(624));
  NI64 X60Qx_2 = len_3_I3cga53_proukbwr2(words_0);
  if  (left_0 < X60Qx_2) {
    {
      left_0 = len_3_I3cga53_proukbwr2(words_0);}}
  ;
  if  (IL64(0) < left_0) {
    while  (NIM_TRUE) {
      {
        NU32* X60Qx_3 = getQ_8_I1luqda1_proukbwr2((&(*rng_1).d_00.key_0), i_2);
        NU32* X60Qx_4 = getQ_8_I1luqda1_proukbwr2((&(*rng_1).d_00.key_0), ((NI64)(i_2 - IL64(1))));
        NU32* X60Qx_5 = getQ_8_I1luqda1_proukbwr2((&(*rng_1).d_00.key_0), ((NI64)(i_2 - IL64(1))));
        NU32* X60Qx_6 = getQ_8_I1luqda1_proukbwr2((&words_0), j_0);
        putQ_8_Ikew20y_ranycqv8i((&(*rng_1).d_00.key_0), i_2, ((NU32)(((NU32)(((NU32)((*X60Qx_3) ^ ((NU32)(((NU32)((*X60Qx_4) ^ ((NU32)((*X60Qx_5) >> IL64(30))))) * ((NU32)1664525ull))))) + (*X60Qx_6))) + ((NU32)j_0))));
        i_2 = ((NI64)(i_2 + IL64(1)));
        j_0 = ((NI64)(j_0 + IL64(1)));
        if  (((NI64)IL64(624)) <= i_2) {
          {
            NU32* X60Qx_7 = getQ_8_I1luqda1_proukbwr2((&(*rng_1).d_00.key_0), ((NI64)(((NI64)IL64(624)) - IL64(1))));
            putQ_8_Ikew20y_ranycqv8i((&(*rng_1).d_00.key_0), IL64(0), (*X60Qx_7));
            i_2 = IL64(1);}}
        ;
        NI64 X60Qx_8 = len_3_I3cga53_proukbwr2(words_0);
        if  (X60Qx_8 <= j_0) {
          {
            j_0 = IL64(0);}}
        ;
        left_0 = ((NI64)(left_0 - IL64(1)));}
      if (!(IL64(0) < left_0)) break;}}
  ;
  XC2QXB4Qlx_3: ;
  left_0 = ((NI64)(((NI64)IL64(624)) - IL64(1)));
  if  (IL64(0) < left_0) {
    while  (NIM_TRUE) {
      {
        NU32* X60Qx_9 = getQ_8_I1luqda1_proukbwr2((&(*rng_1).d_00.key_0), i_2);
        NU32* X60Qx_10 = getQ_8_I1luqda1_proukbwr2((&(*rng_1).d_00.key_0), ((NI64)(i_2 - IL64(1))));
        NU32* X60Qx_11 = getQ_8_I1luqda1_proukbwr2((&(*rng_1).d_00.key_0), ((NI64)(i_2 - IL64(1))));
        putQ_8_Ikew20y_ranycqv8i((&(*rng_1).d_00.key_0), i_2, ((NU32)(((NU32)((*X60Qx_9) ^ ((NU32)(((NU32)((*X60Qx_10) ^ ((NU32)((*X60Qx_11) >> IL64(30))))) * ((NU32)1566083941ull))))) - ((NU32)i_2))));
        i_2 = ((NI64)(i_2 + IL64(1)));
        if  (((NI64)IL64(624)) <= i_2) {
          {
            NU32* X60Qx_12 = getQ_8_I1luqda1_proukbwr2((&(*rng_1).d_00.key_0), ((NI64)(((NI64)IL64(624)) - IL64(1))));
            putQ_8_Ikew20y_ranycqv8i((&(*rng_1).d_00.key_0), IL64(0), (*X60Qx_12));
            i_2 = IL64(1);}}
        ;
        left_0 = ((NI64)(left_0 - IL64(1)));}
      if (!(IL64(0) < left_0)) break;}}
  ;
  XC2QXB4Qlx_5: ;
  putQ_8_Ikew20y_ranycqv8i((&(*rng_1).d_00.key_0), IL64(0), ((NU32)2147483648ull));
  (*rng_1).d_00.pos_0 = ((NI64)IL64(624));
  (*rng_1).d_00.hasGauss_0 = NIM_FALSE;
  (*rng_1).d_00.gauss_0 = 0.0;}
NU32 twist_0_ranycqv8i(NU32 u_0, NU32 v_0, NU32 far_0){
  NU32 result_1;
  NU32 y_0 = ((NU32)(((NU32)(u_0 & ((NU32)2147483648ull))) | ((NU32)(v_0 & ((NU32)2147483647ull)))));
  result_1 = ((NU32)(far_0 ^ ((NU32)(y_0 >> IL64(1)))));
  if  ((!(((NU32)(y_0 & ((NU32)1ull))) == ((NU32)0ull)))) {
    {
      result_1 = ((NU32)(result_1 ^ ((NU32)2567483615ull)));}}
  ;
  return result_1;}
void remake_0_ranycqv8i(X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* rng_2){
  NI64 i_3 = IL64(0);
  if  (i_3 < ((NI64)(((NI64)IL64(624)) - ((NI64)IL64(397))))) {
    while  (NIM_TRUE) {
      {
        NU32* X60Qx_13 = getQ_8_I1luqda1_proukbwr2((&(*rng_2).d_00.key_0), i_3);
        NU32* X60Qx_14 = getQ_8_I1luqda1_proukbwr2((&(*rng_2).d_00.key_0), ((NI64)(i_3 + IL64(1))));
        NU32* X60Qx_15 = getQ_8_I1luqda1_proukbwr2((&(*rng_2).d_00.key_0), ((NI64)(i_3 + ((NI64)IL64(397)))));
        NU32 X60Qx_16 = twist_0_ranycqv8i((*X60Qx_13), (*X60Qx_14), (*X60Qx_15));
        putQ_8_Ikew20y_ranycqv8i((&(*rng_2).d_00.key_0), i_3, X60Qx_16);
        i_3 = ((NI64)(i_3 + IL64(1)));}
      if (!(i_3 < ((NI64)(((NI64)IL64(624)) - ((NI64)IL64(397)))))) break;}}
  ;
  XC2QXB4Qlx_1: ;
  if  (i_3 < ((NI64)(((NI64)IL64(624)) - IL64(1)))) {
    while  (NIM_TRUE) {
      {
        NU32* X60Qx_17 = getQ_8_I1luqda1_proukbwr2((&(*rng_2).d_00.key_0), i_3);
        NU32* X60Qx_18 = getQ_8_I1luqda1_proukbwr2((&(*rng_2).d_00.key_0), ((NI64)(i_3 + IL64(1))));
        NU32* X60Qx_19 = getQ_8_I1luqda1_proukbwr2((&(*rng_2).d_00.key_0), ((NI64)(((NI64)(i_3 + ((NI64)IL64(397)))) - ((NI64)IL64(624)))));
        NU32 X60Qx_20 = twist_0_ranycqv8i((*X60Qx_17), (*X60Qx_18), (*X60Qx_19));
        putQ_8_Ikew20y_ranycqv8i((&(*rng_2).d_00.key_0), i_3, X60Qx_20);
        i_3 = ((NI64)(i_3 + IL64(1)));}
      if (!(i_3 < ((NI64)(((NI64)IL64(624)) - IL64(1))))) break;}}
  ;
  XC2QXB4Qlx_3: ;
  NU32* X60Qx_21 = getQ_8_I1luqda1_proukbwr2((&(*rng_2).d_00.key_0), ((NI64)(((NI64)IL64(624)) - IL64(1))));
  NU32* X60Qx_22 = getQ_8_I1luqda1_proukbwr2((&(*rng_2).d_00.key_0), IL64(0));
  NU32* X60Qx_23 = getQ_8_I1luqda1_proukbwr2((&(*rng_2).d_00.key_0), ((NI64)(((NI64)IL64(397)) - IL64(1))));
  NU32 X60Qx_24 = twist_0_ranycqv8i((*X60Qx_21), (*X60Qx_22), (*X60Qx_23));
  putQ_8_Ikew20y_ranycqv8i((&(*rng_2).d_00.key_0), ((NI64)(((NI64)IL64(624)) - IL64(1))), X60Qx_24);
  (*rng_2).d_00.pos_0 = IL64(0);}
NU32 next32_0_ranycqv8i(X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* rng_3){
  NU32 result_2;
  if  ((*rng_3).d_00.pos_0 == ((NI64)IL64(624))) {
    {
      remake_0_ranycqv8i(rng_3);}}
  ;
  NU32* X60Qx_25 = getQ_8_I1luqda1_proukbwr2((&(*rng_3).d_00.key_0), (*rng_3).d_00.pos_0);
  NU32 y_1 = (*X60Qx_25);
  (*rng_3).d_00.pos_0 = ((NI64)((*rng_3).d_00.pos_0 + IL64(1)));
  y_1 = ((NU32)(y_1 ^ ((NU32)(y_1 >> IL64(11)))));
  y_1 = ((NU32)(y_1 ^ ((NU32)(((NU32)(y_1 << IL64(7))) & ((NU32)2636928640ull)))));
  y_1 = ((NU32)(y_1 ^ ((NU32)(((NU32)(y_1 << IL64(15))) & ((NU32)4022730752ull)))));
  y_1 = ((NU32)(y_1 ^ ((NU32)(y_1 >> IL64(18)))));
  result_2 = y_1;
  return result_2;}
NU64 next64_0_ranycqv8i(X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* rng_4){
  NU64 result_3;
  NU32 X60Qx_26 = next32_0_ranycqv8i(rng_4);
  NU64 high_14 = ((NU64)X60Qx_26);
  NU32 X60Qx_27 = next32_0_ranycqv8i(rng_4);
  NU64 low_12 = ((NU64)X60Qx_27);
  result_3 = ((NU64)(((NU64)(high_14 << IL64(32))) | low_12));
  return result_3;}
NF64 nextFloat_0_ranycqv8i(X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* rng_5){
  NF64 result_4;
  NU32 X60Qx_28 = next32_0_ranycqv8i(rng_5);
  NU32 a_7 = ((NU32)(X60Qx_28 >> IL64(5)));
  NU32 X60Qx_29 = next32_0_ranycqv8i(rng_5);
  NU32 b_0 = ((NU32)(X60Qx_29 >> IL64(6)));
  result_4 = ((NF64)(((NF64)(((NF64)(((NF64)a_7) * 67108864.0)) + ((NF64)b_0))) / 9007199254740992.0));
  return result_4;}
NU32 below32_0_ranycqv8i(X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* rng_6, NU32 span_0){
  NU32 result_5;
  if  (span_0 == ((NU32)0ull)) {
    {
      return ((NU32)0ull);}}
  ;
  NU32 mask_0 = span_0;
  mask_0 = ((NU32)(mask_0 | ((NU32)(mask_0 >> IL64(1)))));
  mask_0 = ((NU32)(mask_0 | ((NU32)(mask_0 >> IL64(2)))));
  mask_0 = ((NU32)(mask_0 | ((NU32)(mask_0 >> IL64(4)))));
  mask_0 = ((NU32)(mask_0 | ((NU32)(mask_0 >> IL64(8)))));
  mask_0 = ((NU32)(mask_0 | ((NU32)(mask_0 >> IL64(16)))));
  NU32 X60Qx_30 = next32_0_ranycqv8i(rng_6);
  result_5 = ((NU32)(X60Qx_30 & mask_0));
  if  (span_0 < result_5) {
    while  (NIM_TRUE) {
      {
        NU32 X60Qx_31 = next32_0_ranycqv8i(rng_6);
        result_5 = ((NU32)(X60Qx_31 & mask_0));}
      if (!(span_0 < result_5)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  return result_5;}
NU64 below64_0_ranycqv8i(X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* rng_7, NU64 span_1){
  NU64 result_6;
  if  (span_1 <= ((NU64)4294967295ull)) {
    {
      NU32 X60Qx_32 = below32_0_ranycqv8i(rng_7, ((NU32)span_1));
      return ((NU64)X60Qx_32);}}
  ;
  NU64 mask_1 = span_1;
  mask_1 = ((NU64)(mask_1 | ((NU64)(mask_1 >> IL64(1)))));
  mask_1 = ((NU64)(mask_1 | ((NU64)(mask_1 >> IL64(2)))));
  mask_1 = ((NU64)(mask_1 | ((NU64)(mask_1 >> IL64(4)))));
  mask_1 = ((NU64)(mask_1 | ((NU64)(mask_1 >> IL64(8)))));
  mask_1 = ((NU64)(mask_1 | ((NU64)(mask_1 >> IL64(16)))));
  mask_1 = ((NU64)(mask_1 | ((NU64)(mask_1 >> IL64(32)))));
  NU64 X60Qx_33 = next64_0_ranycqv8i(rng_7);
  result_6 = ((NU64)(X60Qx_33 & mask_1));
  if  (span_1 < result_6) {
    while  (NIM_TRUE) {
      {
        NU64 X60Qx_34 = next64_0_ranycqv8i(rng_7);
        result_6 = ((NU64)(X60Qx_34 & mask_1));}
      if (!(span_1 < result_6)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  return result_6;}
NI64 belowInt_0_ranycqv8i(X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* rng_8, NI64 span_2){
  NI64 result_7;
  NU64 X60Qx_35 = below64_0_ranycqv8i(rng_8, ((NU64)span_2));
  result_7 = ((NI64)X60Qx_35);
  return result_7;}
NU32 piece_0_ranycqv8i(X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* rng_9, Pieces_0_ranycqv8i* p_0, NI64 bits_0){
  NU32 result_8;
  if  ((*p_0).left_0 == IL64(0)) {
    {
      NU32 X60Qx_36 = next32_0_ranycqv8i(rng_9);
      (*p_0).buf_0 = X60Qx_36;
      NI64 X60Qxc_0 = nimCheckDiv(((NI64)bits_0));
      (*p_0).left_0 = ((NI64)(((NI64)_Qlengc_sdiv64(IL64(32), ((NI64)X60Qxc_0))) - IL64(1)));}}
  else {
    {
      (*p_0).buf_0 = ((NU32)((*p_0).buf_0 >> bits_0));
      (*p_0).left_0 = ((NI64)((*p_0).left_0 - IL64(1)));}}
  ;
  result_8 = ((NU32)((*p_0).buf_0 & ((NU32)(((NU32)(((NU32)1ull) << bits_0)) - ((NU32)1ull)))));
  return result_8;}
NU32 belowPiece_0_ranycqv8i(X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* rng_10, Pieces_0_ranycqv8i* p_1, NI64 bits_1, NU32 span_3){
  NU32 result_9;
  if  (span_3 == ((NU32)0ull)) {
    {
      return ((NU32)0ull);}}
  ;
  if  (bits_1 == IL64(1)) {
    {
      NU32 X60Qx_37 = piece_0_ranycqv8i(rng_10, p_1, IL64(1));
      return X60Qx_37;}}
  ;
  NU32 mask_2 = span_3;
  mask_2 = ((NU32)(mask_2 | ((NU32)(mask_2 >> IL64(1)))));
  mask_2 = ((NU32)(mask_2 | ((NU32)(mask_2 >> IL64(2)))));
  mask_2 = ((NU32)(mask_2 | ((NU32)(mask_2 >> IL64(4)))));
  mask_2 = ((NU32)(mask_2 | ((NU32)(mask_2 >> IL64(8)))));
  NU32 X60Qx_38 = piece_0_ranycqv8i(rng_10, p_1, bits_1);
  result_9 = ((NU32)(X60Qx_38 & mask_2));
  if  (span_3 < result_9) {
    while  (NIM_TRUE) {
      {
        NU32 X60Qx_39 = piece_0_ranycqv8i(rng_10, p_1, bits_1);
        result_9 = ((NU32)(X60Qx_39 & mask_2));}
      if (!(span_3 < result_9)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  return result_9;}
NF64 nextGauss_0_ranycqv8i(X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* rng_11){
  NF64 result_10;
  if  ((*rng_11).d_00.hasGauss_0) {
    {
      result_10 = (*rng_11).d_00.gauss_0;
      (*rng_11).d_00.hasGauss_0 = NIM_FALSE;
      (*rng_11).d_00.gauss_0 = 0.0;}}
  else {
    {
      NF64 x1_0 = 0.0;
      NF64 x2_0 = 0.0;
      NF64 r2_0 = 0.0;
      while  (NIM_TRUE) {
        NF64 X60Qx_40 = nextFloat_0_ranycqv8i(rng_11);
        x1_0 = ((NF64)(((NF64)(2.0 * X60Qx_40)) - 1.0));
        NF64 X60Qx_41 = nextFloat_0_ranycqv8i(rng_11);
        x2_0 = ((NF64)(((NF64)(2.0 * X60Qx_41)) - 1.0));
        r2_0 = ((NF64)(((NF64)(x1_0 * x1_0)) + ((NF64)(x2_0 * x2_0))));
        if  ((!(r2_0 < 1.0))) {
          goto XC2QXB4Qce_4;}
        ;
        XC2QXB4Qcz_5: ;
        if  (r2_0 == 0.0) {
          goto XC2QXB4Qce_4;}
        ;
        XC2QXB4Qct_3: ;
        {
          goto XC2QXB4Qlx_1;}
        XC2QXB4Qce_4: ;}
      XC2QXB4Qlx_1: ;
      NF64 X60Qx_42 = ln_1_exphgqim9(r2_0);
      NF64 f_0 = __builtin_sqrt(((NF64)(((NF64)(-2.0 * X60Qx_42)) / r2_0)));
      (*rng_11).d_00.gauss_0 = ((NF64)(f_0 * x1_0));
      (*rng_11).d_00.hasGauss_0 = NIM_TRUE;
      result_10 = ((NF64)(f_0 * x2_0));}}
  ;
  return result_10;}
ErrorCode_0_sysvq0asl seed_0_ranycqv8i(X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* rng_12, NI64 seed_1){
  if  (seed_1 < IL64(0)) {
    goto XC2QXB4Qct_1;}
  ;
  XC2QXB4Qcz_3: ;
  if  ((!(((NI64)IL64(4294967295)) < seed_1))) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qct_1: ;
  {
    string_0_sysvq0asl X60Qx_44;
    {
      {
        nimStrWasMoved((&X60Qx_44));
        X60Qx_44 = (string_0_sysvq0asl){
          .bytes_0 = 0ull, .more_0 = NIM_NIL}
        ;
        addInt_0_sysvq0asl((&X60Qx_44), seed_1);
        returnLabelX60Qh_5: ;}}
    string_0_sysvq0asl X60Qx_45 = ampQ_3_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 2334101993282363902ull, .more_0 = (&strlit_0_I8896465218306060886_ranycqv8i)}
    , X60Qx_44);
    ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qx_45);
    if  (X60QcanRaise_0) {
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_0 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      nimStrDestroy(X60Qx_45);
      nimStrDestroy(X60Qx_44);
      exc_0_sysvq0asl = X60QexitExc_0;
      return X60QcanRaise_0;}
    ;
    nimStrDestroy(X60Qx_45);
    nimStrDestroy(X60Qx_44);}
  XC2QXB4Qce_2: ;
  seedWord_0_ranycqv8i(rng_12, ((NU32)seed_1));
  return IL64(0);}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8 randomState_0_ranycqv8i(NI64 seed_2){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8 result_12;
  {
    {
      {
        X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8** destX60Qh_8 = (&(*(&result_12)).fld_1);
        {
          (*destX60Qh_8) = NIM_NIL;
          returnLabelX60Qh_9: ;}}
      returnLabelX60Qh_7: ;}}
  result_12.fld_0 = IL64(0);
  X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8** X60Qlhs_2 = (&result_12.fld_1);
  {
    X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* destX60Qh_10 = (*X60Qlhs_2);
    {
      if  (destX60Qh_10) {
        NB8 X60QxX60Qh_11 = arcDec_0_sysvq0asl((&(*destX60Qh_10).r_00));
        if  (X60QxX60Qh_11) {
          {
            RandomState_Obj_0_ranycqv8i* destX60Qh_13 = (&(*destX60Qh_10).d_00);
            {
              {
                seq_0_Igsxz3n_proukbwr2 sX60Qh_15 = (*destX60Qh_13).key_0;
                {
                  if  ((!(sX60Qh_15.data_0 == NIM_NIL))) {
                    {
                      NI64 iX60Qh_16 = IL64(0);
                      XC2QXB4QlxX60Qh_17: ;
                      NB8 fencedX60Qh_18;
                      {
                        {
                          fencedX60Qh_18 = NIM_FALSE;
                          returnLabelX60Qh_21: ;}}
                      dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_15.data_0)));
                      seqFenceExit_0_sysvq0asl(fencedX60Qh_18);}}
                  ;
                  returnLabelX60Qh_19: ;}}
              returnLabelX60Qh_14: ;}}
          deallocFixed_0_sysvq0asl(destX60Qh_10);}
        ;}
      ;
      returnLabelX60Qh_12: ;}}
  X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* X60Qxc_2;
  {
    {
      {
        {
          (*(&X60Qxc_2)) = NIM_NIL;
          returnLabelX60Qh_29: ;}}
      seq_0_Igsxz3n_proukbwr2 X60QxX60Qh_23 = newSeq_1_I0pmh1mX60Qbody_0_ranycqv8i(((NI64)IL64(624)));
      seq_0_Igsxz3n_proukbwr2 X60QtmpX60Qh_24 = X60QxX60Qh_23;
      void* X60QxcX60Qh_25 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8));
      X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* X60QtmpX60Qh_26 = ((X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8*)X60QxcX60Qh_25);
      if  (X60QtmpX60Qh_26 == NIM_NIL) {
        panicOutOfMem_0_sysvq0asl();}
      ;
      (*X60QtmpX60Qh_26) = (X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8){
        .r_00 = IL64(0), .d_00 = (RandomState_Obj_0_ranycqv8i){
          .key_0 = X60QtmpX60Qh_24, .pos_0 = ((NI64)IL64(624)), .hasGauss_0 = NIM_FALSE, .gauss_0 = 0.0}}
      ;
      X60Qxc_2 = X60QtmpX60Qh_26;
      returnLabelX60Qh_27: ;}}
  (*X60Qlhs_2) = X60Qxc_2;
  ErrorCode_0_sysvq0asl X60QcanRaise_0;
  {
    X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* rngX60Qh_30 = result_12.fld_1;
    {
      if  (seed_2 < IL64(0)) {
        goto XC2QXB4QctX60Qh_33;}
      ;
      XC2QXB4QczX60Qh_32: ;
      if  ((!(((NI64)IL64(4294967295)) < seed_2))) {
        goto XC2QXB4QceX60Qh_38;}
      ;
      XC2QXB4QctX60Qh_33: ;
      {
        string_0_sysvq0asl X60QxX60Qh_34;
        {
          {
            nimStrWasMoved((&X60QxX60Qh_34));
            X60QxX60Qh_34 = (string_0_sysvq0asl){
              .bytes_0 = 0ull, .more_0 = NIM_NIL}
            ;
            addInt_0_sysvq0asl((&X60QxX60Qh_34), seed_2);
            returnLabelX60Qh_42: ;}}
        string_0_sysvq0asl X60QxX60Qh_35 = ampQ_3_sysvq0asl((string_0_sysvq0asl){
          .bytes_0 = 2334101993282363902ull, .more_0 = (&strlit_0_I8896465218306060886_ranycqv8i)}
        , X60QxX60Qh_34);
        ErrorCode_0_sysvq0asl X60QcanRaiseX60Qh_36 = fail_0_faignbvsy1(X60QxX60Qh_35);
        if  (X60QcanRaiseX60Qh_36) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_37 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          nimStrDestroy(X60QxX60Qh_35);
          nimStrDestroy(X60QxX60Qh_34);
          exc_0_sysvq0asl = X60QexitExcX60Qh_37;
          X60QcanRaise_0 = X60QcanRaiseX60Qh_36;
          goto returnLabelX60Qh_39;}
        ;
        nimStrDestroy(X60QxX60Qh_35);
        nimStrDestroy(X60QxX60Qh_34);}
      XC2QXB4QceX60Qh_38: ;
      seedWord_0_ranycqv8i(rngX60Qh_30, ((NU32)seed_2));
      X60QcanRaise_0 = IL64(0);
      returnLabelX60Qh_39: ;}}
  if  (X60QcanRaise_0) {
    result_12.fld_0 = X60QcanRaise_0;
    return result_12;}
  ;
  return result_12;}
X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* randomState_1_ranycqv8i(NU32 seed_3){
  X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* result_13;
  {
    {
      (*(&result_13)) = NIM_NIL;
      returnLabelX60Qh_44: ;}}
  {
    {
      {
        {
          (*(&result_13)) = NIM_NIL;
          returnLabelX60Qh_52: ;}}
      seq_0_Igsxz3n_proukbwr2 X60QxX60Qh_46 = newSeq_1_I0pmh1mX60Qbody_0_ranycqv8i(((NI64)IL64(624)));
      seq_0_Igsxz3n_proukbwr2 X60QtmpX60Qh_47 = X60QxX60Qh_46;
      void* X60QxcX60Qh_48 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8));
      X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* X60QtmpX60Qh_49 = ((X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8*)X60QxcX60Qh_48);
      if  (X60QtmpX60Qh_49 == NIM_NIL) {
        panicOutOfMem_0_sysvq0asl();}
      ;
      (*X60QtmpX60Qh_49) = (X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8){
        .r_00 = IL64(0), .d_00 = (RandomState_Obj_0_ranycqv8i){
          .key_0 = X60QtmpX60Qh_47, .pos_0 = ((NI64)IL64(624)), .hasGauss_0 = NIM_FALSE, .gauss_0 = 0.0}}
      ;
      result_13 = X60QtmpX60Qh_49;
      returnLabelX60Qh_50: ;}}
  seedWord_0_ranycqv8i(result_13, seed_3);
  return result_13;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8 randomState_2_ranycqv8i(openArray_0_Ij9i6zj_alg6wab0a seed_4){
  NB8 LENGC_OVF_ = NIM_FALSE;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8 result_14;
  {
    {
      {
        X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8** destX60Qh_55 = (&(*(&result_14)).fld_1);
        {
          (*destX60Qh_55) = NIM_NIL;
          returnLabelX60Qh_56: ;}}
      returnLabelX60Qh_54: ;}}
  result_14.fld_0 = IL64(0);
  NI64 X60Qx_46;
  {
    {
      X60Qx_46 = seed_4.len_0;
      returnLabelX60Qh_59: ;}}
  if  (X60Qx_46 == IL64(0)) {
    {
      ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1((string_0_sysvq0asl){
        .bytes_0 = 2334101993282363902ull, .more_0 = (&strlit_0_I3063674712092736528_ranycqv8i)}
      );
      if  (X60QcanRaise_0) {
        result_14.fld_0 = X60QcanRaise_0;
        return result_14;}
      ;}}
  ;
  seq_0_Igsxz3n_proukbwr2 words_1;
  {
    {
      words_1 = (seq_0_Igsxz3n_proukbwr2){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_65: ;}}
  {
    NI64 X60Qii_0 = IL64(0);
    NI64 X60Qii_1;
    {
      {
        X60Qii_1 = seed_4.len_0;
        returnLabelX60Qh_75: ;}}
    if  (X60Qii_0 < X60Qii_1) {
      while  (NIM_TRUE) {
        {
          NI64* X60Qii_2;
          {
            {
              X60Qii_2 = (&seed_4.a_0[X60Qii_0]);
              returnLabelX60Qh_79: ;}}
          {
            if  ((*X60Qii_2) < IL64(0)) {
              goto X60Qii_5;}
            ;
            X60Qii_4: ;
            if  ((!(((NI64)IL64(4294967295)) < (*X60Qii_2)))) {
              goto X60Qii_8;}
            ;
            X60Qii_5: ;
            {
              string_0_sysvq0asl X60Qii_6;
              {
                NI64 xX60Qh_80 = (*X60Qii_2);
                {
                  nimStrWasMoved((&X60Qii_6));
                  X60Qii_6 = (string_0_sysvq0asl){
                    .bytes_0 = 0ull, .more_0 = NIM_NIL}
                  ;
                  addInt_0_sysvq0asl((&X60Qii_6), xX60Qh_80);
                  returnLabelX60Qh_82: ;}}
              string_0_sysvq0asl X60Qii_7 = ampQ_3_sysvq0asl((string_0_sysvq0asl){
                .bytes_0 = 2334101993282363902ull, .more_0 = (&strlit_0_I8896465218306060886_ranycqv8i)}
              , X60Qii_6);
              ErrorCode_0_sysvq0asl X60QcanRaise_1 = fail_0_faignbvsy1(X60Qii_7);
              if  (X60QcanRaise_1) {
                result_14.fld_0 = X60QcanRaise_1;
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_1 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                nimStrDestroy(X60Qii_7);
                nimStrDestroy(X60Qii_6);
                {
                  {
                    if  ((!(words_1.data_0 == NIM_NIL))) {
                      {
                        NI64 iX60Qh_84 = IL64(0);
                        XC2QXB4QlxX60Qh_85: ;
                        NB8 fencedX60Qh_86;
                        {
                          {
                            fencedX60Qh_86 = NIM_FALSE;
                            returnLabelX60Qh_89: ;}}
                        dealloc_1_sysvq0asl(((void*)((void*)words_1.data_0)));
                        seqFenceExit_0_sysvq0asl(fencedX60Qh_86);}}
                    ;
                    returnLabelX60Qh_87: ;}}
                exc_0_sysvq0asl = X60QexitExc_1;
                return result_14;}
              ;
              nimStrDestroy(X60Qii_7);
              nimStrDestroy(X60Qii_6);}
            X60Qii_8: ;
            {
              NU32 elemX60Qh_91 = ((NU32)(*X60Qii_2));
              {
                NB8 fencedX60Qh_92;
                {
                  {
                    fencedX60Qh_92 = NIM_FALSE;
                    returnLabelX60Qh_101: ;}}
                NI64 LX60Qh_93 = (*(&words_1)).len_0;
                {
                  NI64 X60QxX60Qh_94;
                  {
                    seq_0_Igsxz3n_proukbwr2 sX60Qh_102 = (*(&words_1));
                    {
                      if  ((!(sX60Qh_102.data_0 == NIM_NIL))) {
                        {
                          NI64 X60QxX60Qh_105 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_102.data_0)));
                          X60QxX60Qh_94 = X60QxX60Qh_105;}}
                      else {
                        {
                          X60QxX60Qh_94 = IL64(0);}}
                      ;
                      returnLabelX60Qh_106: ;}}
                  if  ((!(X60QxX60Qh_94 < ((NI64)(((NI64)(LX60Qh_93 * sizeof(NU32))) + sizeof(NU32)))))) {
                    goto X60QLX60Qh_96;}
                  ;
                  {
                    NB8 X60QxX60Qh_95;
                    {
                      {
                        NI64 X60QxX60Qh_110;
                        {
                          seq_0_Igsxz3n_proukbwr2 sX60Qh_117 = (*(&words_1));
                          {
                            if  ((!(sX60Qh_117.data_0 == NIM_NIL))) {
                              {
                                NI64 X60QxX60Qh_120 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_117.data_0)));
                                X60QxX60Qh_110 = X60QxX60Qh_120;}}
                            else {
                              {
                                X60QxX60Qh_110 = IL64(0);}}
                            ;
                            returnLabelX60Qh_121: ;}}
                        NI64 oldCapX60Qh_111 = ((NI64)_Qlengc_sdiv64(X60QxX60Qh_110, sizeof(NU32)));
                        NI64 newCapX60Qh_112 = recalcCap_0_sysvq0asl(oldCapX60Qh_111, IL64(1));
                        NI64 memSizeX60Qh_113;
                        {
                          {
                            NI64 X60QconstRefTempX60Qh_124;
                            LENGC_OVF_ = __builtin_mul_overflow(newCapX60Qh_112, sizeof(NU32), &X60QconstRefTempX60Qh_124);
                            memSizeX60Qh_113 = X60QconstRefTempX60Qh_124;
                            if  (LENGC_OVF_) {
                              goto XC2QXB4QctX60Qh_126;}
                            ;
                            XC2QXB4QczX60Qh_125: ;
                            if  ((!(((NI64)IL64(4611686018427387903)) < newCapX60Qh_112))) {
                              goto XC2QXB4QceX60Qh_127;}
                            ;
                            XC2QXB4QctX60Qh_126: ;
                            {
                              memSizeX60Qh_113 = ((NI64)IL64(9223372036854775807));}
                            XC2QXB4QceX60Qh_127: ;
                            returnLabelX60Qh_128: ;}}
                        void* X60QxX60Qh_114 = realloc_1_sysvq0asl(((void*)((void*)(*(&words_1)).data_0)), memSizeX60Qh_113);
                        NU32* pX60Qh_115 = ((NU32*)X60QxX60Qh_114);
                        if  (pX60Qh_115 == NIM_NIL) {
                          oomHandler_0_sysvq0asl(memSizeX60Qh_113);
                          X60QxX60Qh_95 = NIM_FALSE;}
                        else {
                          (*(&words_1)).data_0 = pX60Qh_115;
                          X60QxX60Qh_95 = NIM_TRUE;}
                        ;
                        returnLabelX60Qh_116: ;}}
                    if  (X60QxX60Qh_95) {
                      goto X60QLX60Qh_96;}
                    ;}
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_92);}
                goto X60QLX60Qh_98;
                X60QLX60Qh_96: ;
                {
                  (*(&words_1)).data_0[LX60Qh_93] = elemX60Qh_91;
                  NI64* X60QdesugarX60Qh_97 = (&(*(&words_1)).len_0);
                  (*X60QdesugarX60Qh_97) = ((NI64)((*X60QdesugarX60Qh_97) + IL64(1)));
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_92);}
                X60QLX60Qh_98: ;
                returnLabelX60Qh_99: ;}}}
          X60Qii_0 = ((NI64)(X60Qii_0 + IL64(1)));}
        {
          {
            X60Qii_1 = seed_4.len_0;
            returnLabelX60Qh_131: ;}}
        if (!(X60Qii_0 < X60Qii_1)) break;}}
    ;
    X60Qii_3: ;}
  XC2QXB4Qlx_1: ;
  X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8** X60Qlhs_3 = (&result_14.fld_1);
  {
    X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* destX60Qh_132 = (*X60Qlhs_3);
    {
      if  (destX60Qh_132) {
        NB8 X60QxX60Qh_133 = arcDec_0_sysvq0asl((&(*destX60Qh_132).r_00));
        if  (X60QxX60Qh_133) {
          {
            RandomState_Obj_0_ranycqv8i* destX60Qh_135 = (&(*destX60Qh_132).d_00);
            {
              {
                seq_0_Igsxz3n_proukbwr2 sX60Qh_137 = (*destX60Qh_135).key_0;
                {
                  if  ((!(sX60Qh_137.data_0 == NIM_NIL))) {
                    {
                      NI64 iX60Qh_138 = IL64(0);
                      XC2QXB4QlxX60Qh_139: ;
                      NB8 fencedX60Qh_140;
                      {
                        {
                          fencedX60Qh_140 = NIM_FALSE;
                          returnLabelX60Qh_143: ;}}
                      dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_137.data_0)));
                      seqFenceExit_0_sysvq0asl(fencedX60Qh_140);}}
                  ;
                  returnLabelX60Qh_141: ;}}
              returnLabelX60Qh_136: ;}}
          deallocFixed_0_sysvq0asl(destX60Qh_132);}
        ;}
      ;
      returnLabelX60Qh_134: ;}}
  X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* X60Qxc_3;
  {
    {
      {
        {
          (*(&X60Qxc_3)) = NIM_NIL;
          returnLabelX60Qh_151: ;}}
      seq_0_Igsxz3n_proukbwr2 X60QxX60Qh_145 = newSeq_1_I0pmh1mX60Qbody_0_ranycqv8i(((NI64)IL64(624)));
      seq_0_Igsxz3n_proukbwr2 X60QtmpX60Qh_146 = X60QxX60Qh_145;
      void* X60QxcX60Qh_147 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8));
      X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* X60QtmpX60Qh_148 = ((X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8*)X60QxcX60Qh_147);
      if  (X60QtmpX60Qh_148 == NIM_NIL) {
        panicOutOfMem_0_sysvq0asl();}
      ;
      (*X60QtmpX60Qh_148) = (X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8){
        .r_00 = IL64(0), .d_00 = (RandomState_Obj_0_ranycqv8i){
          .key_0 = X60QtmpX60Qh_146, .pos_0 = ((NI64)IL64(624)), .hasGauss_0 = NIM_FALSE, .gauss_0 = 0.0}}
      ;
      X60Qxc_3 = X60QtmpX60Qh_148;
      returnLabelX60Qh_149: ;}}
  (*X60Qlhs_3) = X60Qxc_3;
  seedWords_0_ranycqv8i(result_14.fld_1, words_1);
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_2 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      if  ((!(words_1.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_153 = IL64(0);
          XC2QXB4QlxX60Qh_154: ;
          NB8 fencedX60Qh_155;
          {
            {
              fencedX60Qh_155 = NIM_FALSE;
              returnLabelX60Qh_158: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)words_1.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_155);}}
      ;
      returnLabelX60Qh_156: ;}}
  exc_0_sysvq0asl = X60QexitExc_2;
  return result_14;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 count_0_ranycqv8i(openArray_0_Ij9i6zj_alg6wab0a shape_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 result_16;
  result_16.fld_0 = IL64(0);
  result_16.fld_1 = IL64(1);
  {
    NI64 X60Qii_9 = IL64(0);
    NI64 X60Qii_10 = len_6_I1j98r6_ans73xenm(shape_0);
    if  (X60Qii_9 < X60Qii_10) {
      while  (NIM_TRUE) {
        {
          NI64* X60Qii_11 = getQ_11_I07krrj1X60Qbody_0_ranycqv8i(shape_0, X60Qii_9);
          {
            if  ((*X60Qii_11) < IL64(0)) {
              {
                seq_0_Iotb7mc_alg6wab0a X60Qii_13 = atQ_2_Ia7a1h51_bachjlq201(shape_0);
                string_0_sysvq0asl X60Qii_14 = shapeText_0_val65rcmq1(X60Qii_13);
                string_0_sysvq0asl X60Qii_15 = ampQ_3_sysvq0asl((string_0_sysvq0asl){
                  .bytes_0 = 2334406575183127038ull, .more_0 = (&strlit_0_I15359062854869403851_ranycqv8i)}
                , X60Qii_14);
                ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qii_15);
                if  (X60QcanRaise_0) {
                  result_16.fld_0 = X60QcanRaise_0;
                  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_3 = exc_0_sysvq0asl;
                  exc_0_sysvq0asl = NIM_NIL;
                  nimStrDestroy(X60Qii_15);
                  nimStrDestroy(X60Qii_14);
                  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_13);
                  exc_0_sysvq0asl = X60QexitExc_3;
                  return result_16;}
                ;
                nimStrDestroy(X60Qii_15);
                nimStrDestroy(X60Qii_14);
                eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_13);}}
            ;
            result_16.fld_1 = ((NI64)(result_16.fld_1 * (*X60Qii_11)));}
          X60Qii_9 = ((NI64)(X60Qii_9 + IL64(1)));}
        X60Qii_10 = len_6_I1j98r6_ans73xenm(shape_0);
        if (!(X60Qii_9 < X60Qii_10)) break;}}
    ;
    X60Qii_12: ;}
  XC2QXB4Qlx_1: ;
  return result_16;}
NF64 randomSample_0_ranycqv8i(X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* rng_13){
  NF64 result_17;
  {
    {
      NU32 X60QxX60Qh_161 = next32_0_ranycqv8i(rng_13);
      NU32 aX60Qh_162 = ((NU32)(X60QxX60Qh_161 >> IL64(5)));
      NU32 X60QxX60Qh_163 = next32_0_ranycqv8i(rng_13);
      NU32 bX60Qh_164 = ((NU32)(X60QxX60Qh_163 >> IL64(6)));
      result_17 = ((NF64)(((NF64)(((NF64)(((NF64)aX60Qh_162) * 67108864.0)) + ((NF64)bX60Qh_164))) / 9007199254740992.0));
      returnLabelX60Qh_165: ;}}
  return result_17;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm randomSample_1_ranycqv8i(X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* rng_14, openArray_0_Ij9i6zj_alg6wab0a size_0, Backend_0_dis5o5k5u1 backend_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_18;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i((&result_18));
  result_18.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 n_5 = count_0_ranycqv8i(size_0);
  if  (n_5.fld_0) {
    result_18.fld_0 = n_5.fld_0;
    return result_18;}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_52 = atQ_2_Ia7a1h51_bachjlq201(size_0);
  Values_0_val65rcmq1 v_1 = emptyValues_0_val65rcmq1(IL64(10), X60Qx_52);
  NI64 k_2 = IL64(0);
  if  (k_2 < n_5.fld_1) {
    while  (NIM_TRUE) {
      {
        NF64 X60Qx_53 = nextFloat_0_ranycqv8i(rng_14);
        add_0_Irfqsxp_con0ljxz8((&v_1.f_0), X60Qx_53);
        k_2 = ((NI64)(k_2 + IL64(1)));}
      if (!(k_2 < n_5.fld_1)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = settled_0_defnmf4di((&v_1), backend_0);
  if  (X60QcanRaise_0) {
    result_18.fld_0 = X60QcanRaise_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_4 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&v_1));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_52);
    exc_0_sysvq0asl = X60QexitExc_4;
    return result_18;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = asarray_0_bachjlq201((&v_1), backend_0);
  if  (X60QcanRaise_1.fld_0) {
    result_18.fld_0 = X60QcanRaise_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_5 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i(X60QcanRaise_1);
    eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&v_1));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_52);
    exc_0_sysvq0asl = X60QexitExc_5;
    return result_18;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_4 = (&result_18.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i((*X60Qlhs_4));
  (*X60Qlhs_4) = X60QcanRaise_1.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i((&X60QcanRaise_1.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_6 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i(X60QcanRaise_1);
  eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&v_1));
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_52);
  exc_0_sysvq0asl = X60QexitExc_6;
  return result_18;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm randomSample_2_ranycqv8i(X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* rng_15, NI64 size_1, Backend_0_dis5o5k5u1 backend_1){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_19;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_168 = (&(*(&result_19)).fld_1);
        {
          (*destX60Qh_168) = NIM_NIL;
          returnLabelX60Qh_169: ;}}
      returnLabelX60Qh_167: ;}}
  result_19.fld_0 = IL64(0);
  seq_0_Iotb7mc_alg6wab0a X60Qx_54 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
    .a = {
      size_1}}
  );
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_55;
  {
    {
      NI64* X60QxX60Qh_172;
      {
        {
          X60QxX60Qh_172 = (*(&X60Qx_54)).data_0;
          returnLabelX60Qh_176: ;}}
      X60Qx_55 = (openArray_0_Ij9i6zj_alg6wab0a){
        .a_0 = X60QxX60Qh_172, .len_0 = (*(&X60Qx_54)).len_0}
      ;
      returnLabelX60Qh_173: ;}}
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = randomSample_1_ranycqv8i(rng_15, X60Qx_55, backend_1);
  if  (X60QcanRaise_0.fld_0) {
    result_19.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_7 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_179 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_179) {
              NB8 X60QxX60Qh_180 = arcDec_0_sysvq0asl((&(*destX60Qh_179).r_00));
              if  (X60QxX60Qh_180) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_179).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_179);}
              ;}
            ;
            returnLabelX60Qh_181: ;}}
        returnLabelX60Qh_178: ;}}
    {
      {
        if  ((!(X60Qx_54.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_183 = IL64(0);
            XC2QXB4QlxX60Qh_184: ;
            NB8 fencedX60Qh_185;
            {
              {
                fencedX60Qh_185 = NIM_FALSE;
                returnLabelX60Qh_188: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_54.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_185);}}
        ;
        returnLabelX60Qh_186: ;}}
    exc_0_sysvq0asl = X60QexitExc_7;
    return result_19;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_5 = (&result_19.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_189 = (*X60Qlhs_5);
    {
      if  (destX60Qh_189) {
        NB8 X60QxX60Qh_190 = arcDec_0_sysvq0asl((&(*destX60Qh_189).r_00));
        if  (X60QxX60Qh_190) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_189).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_189);}
        ;}
      ;
      returnLabelX60Qh_191: ;}}
  (*X60Qlhs_5) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_192 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_192) = NIM_NIL;
      returnLabelX60Qh_193: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_8 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_196 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_196) {
            NB8 X60QxX60Qh_197 = arcDec_0_sysvq0asl((&(*destX60Qh_196).r_00));
            if  (X60QxX60Qh_197) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_196).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_196);}
            ;}
          ;
          returnLabelX60Qh_198: ;}}
      returnLabelX60Qh_195: ;}}
  {
    {
      if  ((!(X60Qx_54.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_200 = IL64(0);
          XC2QXB4QlxX60Qh_201: ;
          NB8 fencedX60Qh_202;
          {
            {
              fencedX60Qh_202 = NIM_FALSE;
              returnLabelX60Qh_205: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)X60Qx_54.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_202);}}
      ;
      returnLabelX60Qh_203: ;}}
  exc_0_sysvq0asl = X60QexitExc_8;
  return result_19;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm rand_1_ranycqv8i(X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* rng_17, NI64 n_0, Backend_0_dis5o5k5u1 backend_2){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_22;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_215 = (&(*(&result_22)).fld_1);
        {
          (*destX60Qh_215) = NIM_NIL;
          returnLabelX60Qh_216: ;}}
      returnLabelX60Qh_214: ;}}
  result_22.fld_0 = IL64(0);
  seq_0_Iotb7mc_alg6wab0a X60Qx_56 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
    .a = {
      n_0}}
  );
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_57;
  {
    {
      NI64* X60QxX60Qh_219;
      {
        {
          X60QxX60Qh_219 = (*(&X60Qx_56)).data_0;
          returnLabelX60Qh_223: ;}}
      X60Qx_57 = (openArray_0_Ij9i6zj_alg6wab0a){
        .a_0 = X60QxX60Qh_219, .len_0 = (*(&X60Qx_56)).len_0}
      ;
      returnLabelX60Qh_220: ;}}
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = randomSample_1_ranycqv8i(rng_17, X60Qx_57, backend_2);
  if  (X60QcanRaise_0.fld_0) {
    result_22.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_9 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_226 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_226) {
              NB8 X60QxX60Qh_227 = arcDec_0_sysvq0asl((&(*destX60Qh_226).r_00));
              if  (X60QxX60Qh_227) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_226).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_226);}
              ;}
            ;
            returnLabelX60Qh_228: ;}}
        returnLabelX60Qh_225: ;}}
    {
      {
        if  ((!(X60Qx_56.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_230 = IL64(0);
            XC2QXB4QlxX60Qh_231: ;
            NB8 fencedX60Qh_232;
            {
              {
                fencedX60Qh_232 = NIM_FALSE;
                returnLabelX60Qh_235: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_56.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_232);}}
        ;
        returnLabelX60Qh_233: ;}}
    exc_0_sysvq0asl = X60QexitExc_9;
    return result_22;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_6 = (&result_22.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_236 = (*X60Qlhs_6);
    {
      if  (destX60Qh_236) {
        NB8 X60QxX60Qh_237 = arcDec_0_sysvq0asl((&(*destX60Qh_236).r_00));
        if  (X60QxX60Qh_237) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_236).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_236);}
        ;}
      ;
      returnLabelX60Qh_238: ;}}
  (*X60Qlhs_6) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_239 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_239) = NIM_NIL;
      returnLabelX60Qh_240: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_10 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_243 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_243) {
            NB8 X60QxX60Qh_244 = arcDec_0_sysvq0asl((&(*destX60Qh_243).r_00));
            if  (X60QxX60Qh_244) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_243).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_243);}
            ;}
          ;
          returnLabelX60Qh_245: ;}}
      returnLabelX60Qh_242: ;}}
  {
    {
      if  ((!(X60Qx_56.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_247 = IL64(0);
          XC2QXB4QlxX60Qh_248: ;
          NB8 fencedX60Qh_249;
          {
            {
              fencedX60Qh_249 = NIM_FALSE;
              returnLabelX60Qh_252: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)X60Qx_56.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_249);}}
      ;
      returnLabelX60Qh_250: ;}}
  exc_0_sysvq0asl = X60QexitExc_10;
  return result_22;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm rand_2_ranycqv8i(X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* rng_18, NI64 rows_0, NI64 columns_0, Backend_0_dis5o5k5u1 backend_3){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_23;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_255 = (&(*(&result_23)).fld_1);
        {
          (*destX60Qh_255) = NIM_NIL;
          returnLabelX60Qh_256: ;}}
      returnLabelX60Qh_254: ;}}
  result_23.fld_0 = IL64(0);
  seq_0_Iotb7mc_alg6wab0a X60Qx_58 = atQ_0_Igs0bam1_ans73xenm((X60Qt_0_IAarrayAiS64ZS2_ans73xenm){
    .a = {
      rows_0, columns_0}}
  );
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_59;
  {
    {
      NI64* X60QxX60Qh_259;
      {
        {
          X60QxX60Qh_259 = (*(&X60Qx_58)).data_0;
          returnLabelX60Qh_263: ;}}
      X60Qx_59 = (openArray_0_Ij9i6zj_alg6wab0a){
        .a_0 = X60QxX60Qh_259, .len_0 = (*(&X60Qx_58)).len_0}
      ;
      returnLabelX60Qh_260: ;}}
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = randomSample_1_ranycqv8i(rng_18, X60Qx_59, backend_3);
  if  (X60QcanRaise_0.fld_0) {
    result_23.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_11 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_266 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_266) {
              NB8 X60QxX60Qh_267 = arcDec_0_sysvq0asl((&(*destX60Qh_266).r_00));
              if  (X60QxX60Qh_267) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_266).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_266);}
              ;}
            ;
            returnLabelX60Qh_268: ;}}
        returnLabelX60Qh_265: ;}}
    {
      {
        if  ((!(X60Qx_58.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_270 = IL64(0);
            XC2QXB4QlxX60Qh_271: ;
            NB8 fencedX60Qh_272;
            {
              {
                fencedX60Qh_272 = NIM_FALSE;
                returnLabelX60Qh_275: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_58.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_272);}}
        ;
        returnLabelX60Qh_273: ;}}
    exc_0_sysvq0asl = X60QexitExc_11;
    return result_23;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_7 = (&result_23.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_276 = (*X60Qlhs_7);
    {
      if  (destX60Qh_276) {
        NB8 X60QxX60Qh_277 = arcDec_0_sysvq0asl((&(*destX60Qh_276).r_00));
        if  (X60QxX60Qh_277) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_276).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_276);}
        ;}
      ;
      returnLabelX60Qh_278: ;}}
  (*X60Qlhs_7) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_279 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_279) = NIM_NIL;
      returnLabelX60Qh_280: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_12 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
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
      returnLabelX60Qh_282: ;}}
  {
    {
      if  ((!(X60Qx_58.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_287 = IL64(0);
          XC2QXB4QlxX60Qh_288: ;
          NB8 fencedX60Qh_289;
          {
            {
              fencedX60Qh_289 = NIM_FALSE;
              returnLabelX60Qh_292: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)X60Qx_58.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_289);}}
      ;
      returnLabelX60Qh_290: ;}}
  exc_0_sysvq0asl = X60QexitExc_12;
  return result_23;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm rand_3_ranycqv8i(X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* rng_19, openArray_0_Ij9i6zj_alg6wab0a shape_1, Backend_0_dis5o5k5u1 backend_4){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_24;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_295 = (&(*(&result_24)).fld_1);
        {
          (*destX60Qh_295) = NIM_NIL;
          returnLabelX60Qh_296: ;}}
      returnLabelX60Qh_294: ;}}
  result_24.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = randomSample_1_ranycqv8i(rng_19, shape_1, backend_4);
  if  (X60QcanRaise_0.fld_0) {
    result_24.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_13 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_299 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_299) {
              NB8 X60QxX60Qh_300 = arcDec_0_sysvq0asl((&(*destX60Qh_299).r_00));
              if  (X60QxX60Qh_300) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_299).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_299);}
              ;}
            ;
            returnLabelX60Qh_301: ;}}
        returnLabelX60Qh_298: ;}}
    exc_0_sysvq0asl = X60QexitExc_13;
    return result_24;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_8 = (&result_24.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_302 = (*X60Qlhs_8);
    {
      if  (destX60Qh_302) {
        NB8 X60QxX60Qh_303 = arcDec_0_sysvq0asl((&(*destX60Qh_302).r_00));
        if  (X60QxX60Qh_303) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_302).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_302);}
        ;}
      ;
      returnLabelX60Qh_304: ;}}
  (*X60Qlhs_8) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_305 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_305) = NIM_NIL;
      returnLabelX60Qh_306: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_14 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_309 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_309) {
            NB8 X60QxX60Qh_310 = arcDec_0_sysvq0asl((&(*destX60Qh_309).r_00));
            if  (X60QxX60Qh_310) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_309).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_309);}
            ;}
          ;
          returnLabelX60Qh_311: ;}}
      returnLabelX60Qh_308: ;}}
  exc_0_sysvq0asl = X60QexitExc_14;
  return result_24;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm uniform_0_ranycqv8i(X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* rng_20, NF64 low_0, NF64 high_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm result_25;
  result_25.fld_0 = IL64(0);
  NF64 range_0 = ((NF64)(high_0 - low_0));
  if  ((!(range_0 == range_0))) {
    goto XC2QXB4Qct_1;}
  ;
  XC2QXB4Qcz_3: ;
  if  (((NF64)(range_0 - range_0)) == 0.0) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qct_1: ;
  {
    string_0_sysvq0asl X60Qdc_1 = dollarQ_8_sysvq0asl(low_0);
    string_0_sysvq0asl X60Qdc_2 = dollarQ_8_sysvq0asl(high_0);
    NI64 X60Qx_60 = len_4_sysvq0asl(X60Qdc_1);
    NI64 X60Qx_61 = len_4_sysvq0asl(X60Qdc_2);
    string_0_sysvq0asl X60Qdc_3 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qx_60 + X60Qx_61)) + IL64(42))));
    add_2_sysvq0asl((&X60Qdc_3), (string_0_sysvq0asl){
      .bytes_0 = 7886488383125353982ull, .more_0 = (&strlit_0_I13091523095294780883_ranycqv8i)}
    );
    add_2_sysvq0asl((&X60Qdc_3), X60Qdc_1);
    add_2_sysvq0asl((&X60Qdc_3), (string_0_sysvq0asl){
      .bytes_0 = 139308834820ull, .more_0 = NIM_NIL}
    );
    add_2_sysvq0asl((&X60Qdc_3), X60Qdc_2);
    add_2_sysvq0asl((&X60Qdc_3), (string_0_sysvq0asl){
      .bytes_0 = 8223684418877799166ull, .more_0 = (&strlit_0_I4140434696781982635_ranycqv8i)}
    );
    ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qdc_3);
    if  (X60QcanRaise_0) {
      result_25.fld_0 = X60QcanRaise_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_15 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      nimStrDestroy(X60Qdc_3);
      nimStrDestroy(X60Qdc_2);
      nimStrDestroy(X60Qdc_1);
      exc_0_sysvq0asl = X60QexitExc_15;
      return result_25;}
    ;
    nimStrDestroy(X60Qdc_3);
    nimStrDestroy(X60Qdc_2);
    nimStrDestroy(X60Qdc_1);}
  XC2QXB4Qce_2: ;
  NF64 X60Qx_62;
  {
    {
      NU32 X60QxX60Qh_314 = next32_0_ranycqv8i(rng_20);
      NU32 aX60Qh_315 = ((NU32)(X60QxX60Qh_314 >> IL64(5)));
      NU32 X60QxX60Qh_316 = next32_0_ranycqv8i(rng_20);
      NU32 bX60Qh_317 = ((NU32)(X60QxX60Qh_316 >> IL64(6)));
      X60Qx_62 = ((NF64)(((NF64)(((NF64)(((NF64)aX60Qh_315) * 67108864.0)) + ((NF64)bX60Qh_317))) / 9007199254740992.0));
      returnLabelX60Qh_318: ;}}
  result_25.fld_1 = ((NF64)(low_0 + ((NF64)(range_0 * X60Qx_62))));
  return result_25;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm uniform_1_ranycqv8i(X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* rng_21, NF64 low_1, NF64 high_1, openArray_0_Ij9i6zj_alg6wab0a size_2, Backend_0_dis5o5k5u1 backend_5){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_26;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i((&result_26));
  result_26.fld_0 = IL64(0);
  NF64 range_1 = ((NF64)(high_1 - low_1));
  if  ((!(range_1 == range_1))) {
    goto XC2QXB4Qct_1;}
  ;
  XC2QXB4Qcz_3: ;
  if  (((NF64)(range_1 - range_1)) == 0.0) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qct_1: ;
  {
    string_0_sysvq0asl X60Qdc_4 = dollarQ_8_sysvq0asl(low_1);
    string_0_sysvq0asl X60Qdc_5 = dollarQ_8_sysvq0asl(high_1);
    NI64 X60Qx_63 = len_4_sysvq0asl(X60Qdc_4);
    NI64 X60Qx_64 = len_4_sysvq0asl(X60Qdc_5);
    string_0_sysvq0asl X60Qdc_6 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qx_63 + X60Qx_64)) + IL64(42))));
    add_2_sysvq0asl((&X60Qdc_6), (string_0_sysvq0asl){
      .bytes_0 = 7886488383125353982ull, .more_0 = (&strlit_0_I13091523095294780883_ranycqv8i)}
    );
    add_2_sysvq0asl((&X60Qdc_6), X60Qdc_4);
    add_2_sysvq0asl((&X60Qdc_6), (string_0_sysvq0asl){
      .bytes_0 = 139308834820ull, .more_0 = NIM_NIL}
    );
    add_2_sysvq0asl((&X60Qdc_6), X60Qdc_5);
    add_2_sysvq0asl((&X60Qdc_6), (string_0_sysvq0asl){
      .bytes_0 = 8223684418877799166ull, .more_0 = (&strlit_0_I4140434696781982635_ranycqv8i)}
    );
    ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qdc_6);
    if  (X60QcanRaise_0) {
      result_26.fld_0 = X60QcanRaise_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_16 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      nimStrDestroy(X60Qdc_6);
      nimStrDestroy(X60Qdc_5);
      nimStrDestroy(X60Qdc_4);
      exc_0_sysvq0asl = X60QexitExc_16;
      return result_26;}
    ;
    nimStrDestroy(X60Qdc_6);
    nimStrDestroy(X60Qdc_5);
    nimStrDestroy(X60Qdc_4);}
  XC2QXB4Qce_2: ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 n_6 = count_0_ranycqv8i(size_2);
  if  (n_6.fld_0) {
    result_26.fld_0 = n_6.fld_0;
    return result_26;}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_65 = atQ_2_Ia7a1h51_bachjlq201(size_2);
  Values_0_val65rcmq1 v_2 = emptyValues_0_val65rcmq1(IL64(10), X60Qx_65);
  NI64 k_3 = IL64(0);
  if  (k_3 < n_6.fld_1) {
    while  (NIM_TRUE) {
      {
        NF64 X60Qx_66 = nextFloat_0_ranycqv8i(rng_21);
        add_0_Irfqsxp_con0ljxz8((&v_2.f_0), ((NF64)(low_1 + ((NF64)(range_1 * X60Qx_66)))));
        k_3 = ((NI64)(k_3 + IL64(1)));}
      if (!(k_3 < n_6.fld_1)) break;}}
  ;
  XC2QXB4Qlx_4: ;
  ErrorCode_0_sysvq0asl X60QcanRaise_1 = settled_0_defnmf4di((&v_2), backend_5);
  if  (X60QcanRaise_1) {
    result_26.fld_0 = X60QcanRaise_1;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_17 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&v_2));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_65);
    exc_0_sysvq0asl = X60QexitExc_17;
    return result_26;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_2 = asarray_0_bachjlq201((&v_2), backend_5);
  if  (X60QcanRaise_2.fld_0) {
    result_26.fld_0 = X60QcanRaise_2.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_18 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i(X60QcanRaise_2);
    eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&v_2));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_65);
    exc_0_sysvq0asl = X60QexitExc_18;
    return result_26;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_9 = (&result_26.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i((*X60Qlhs_9));
  (*X60Qlhs_9) = X60QcanRaise_2.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i((&X60QcanRaise_2.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_19 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i(X60QcanRaise_2);
  eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&v_2));
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_65);
  exc_0_sysvq0asl = X60QexitExc_19;
  return result_26;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm uniform_2_ranycqv8i(X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* rng_22, NF64 low_2, NF64 high_2, NI64 size_3, Backend_0_dis5o5k5u1 backend_6){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_27;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_321 = (&(*(&result_27)).fld_1);
        {
          (*destX60Qh_321) = NIM_NIL;
          returnLabelX60Qh_322: ;}}
      returnLabelX60Qh_320: ;}}
  result_27.fld_0 = IL64(0);
  seq_0_Iotb7mc_alg6wab0a X60Qx_67 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
    .a = {
      size_3}}
  );
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_68;
  {
    {
      NI64* X60QxX60Qh_325;
      {
        {
          X60QxX60Qh_325 = (*(&X60Qx_67)).data_0;
          returnLabelX60Qh_329: ;}}
      X60Qx_68 = (openArray_0_Ij9i6zj_alg6wab0a){
        .a_0 = X60QxX60Qh_325, .len_0 = (*(&X60Qx_67)).len_0}
      ;
      returnLabelX60Qh_326: ;}}
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = uniform_1_ranycqv8i(rng_22, low_2, high_2, X60Qx_68, backend_6);
  if  (X60QcanRaise_0.fld_0) {
    result_27.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_20 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_332 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_332) {
              NB8 X60QxX60Qh_333 = arcDec_0_sysvq0asl((&(*destX60Qh_332).r_00));
              if  (X60QxX60Qh_333) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_332).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_332);}
              ;}
            ;
            returnLabelX60Qh_334: ;}}
        returnLabelX60Qh_331: ;}}
    {
      {
        if  ((!(X60Qx_67.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_336 = IL64(0);
            XC2QXB4QlxX60Qh_337: ;
            NB8 fencedX60Qh_338;
            {
              {
                fencedX60Qh_338 = NIM_FALSE;
                returnLabelX60Qh_341: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_67.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_338);}}
        ;
        returnLabelX60Qh_339: ;}}
    exc_0_sysvq0asl = X60QexitExc_20;
    return result_27;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_10 = (&result_27.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_342 = (*X60Qlhs_10);
    {
      if  (destX60Qh_342) {
        NB8 X60QxX60Qh_343 = arcDec_0_sysvq0asl((&(*destX60Qh_342).r_00));
        if  (X60QxX60Qh_343) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_342).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_342);}
        ;}
      ;
      returnLabelX60Qh_344: ;}}
  (*X60Qlhs_10) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_345 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_345) = NIM_NIL;
      returnLabelX60Qh_346: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_21 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_349 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_349) {
            NB8 X60QxX60Qh_350 = arcDec_0_sysvq0asl((&(*destX60Qh_349).r_00));
            if  (X60QxX60Qh_350) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_349).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_349);}
            ;}
          ;
          returnLabelX60Qh_351: ;}}
      returnLabelX60Qh_348: ;}}
  {
    {
      if  ((!(X60Qx_67.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_353 = IL64(0);
          XC2QXB4QlxX60Qh_354: ;
          NB8 fencedX60Qh_355;
          {
            {
              fencedX60Qh_355 = NIM_FALSE;
              returnLabelX60Qh_358: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)X60Qx_67.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_355);}}
      ;
      returnLabelX60Qh_356: ;}}
  exc_0_sysvq0asl = X60QexitExc_21;
  return result_27;}
NF64 standardNormal_0_ranycqv8i(X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* rng_23){
  NF64 result_28;
  result_28 = nextGauss_0_ranycqv8i(rng_23);
  return result_28;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm standardNormal_1_ranycqv8i(X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* rng_24, openArray_0_Ij9i6zj_alg6wab0a size_4, Backend_0_dis5o5k5u1 backend_7){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_29;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i((&result_29));
  result_29.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 n_7 = count_0_ranycqv8i(size_4);
  if  (n_7.fld_0) {
    result_29.fld_0 = n_7.fld_0;
    return result_29;}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_69 = atQ_2_Ia7a1h51_bachjlq201(size_4);
  Values_0_val65rcmq1 v_3 = emptyValues_0_val65rcmq1(IL64(10), X60Qx_69);
  NI64 k_4 = IL64(0);
  if  (k_4 < n_7.fld_1) {
    while  (NIM_TRUE) {
      {
        NF64 X60Qx_70 = nextGauss_0_ranycqv8i(rng_24);
        add_0_Irfqsxp_con0ljxz8((&v_3.f_0), X60Qx_70);
        k_4 = ((NI64)(k_4 + IL64(1)));}
      if (!(k_4 < n_7.fld_1)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = settled_0_defnmf4di((&v_3), backend_7);
  if  (X60QcanRaise_0) {
    result_29.fld_0 = X60QcanRaise_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_22 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&v_3));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_69);
    exc_0_sysvq0asl = X60QexitExc_22;
    return result_29;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = asarray_0_bachjlq201((&v_3), backend_7);
  if  (X60QcanRaise_1.fld_0) {
    result_29.fld_0 = X60QcanRaise_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_23 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i(X60QcanRaise_1);
    eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&v_3));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_69);
    exc_0_sysvq0asl = X60QexitExc_23;
    return result_29;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_11 = (&result_29.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i((*X60Qlhs_11));
  (*X60Qlhs_11) = X60QcanRaise_1.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i((&X60QcanRaise_1.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_24 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i(X60QcanRaise_1);
  eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&v_3));
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_69);
  exc_0_sysvq0asl = X60QexitExc_24;
  return result_29;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm standardNormal_2_ranycqv8i(X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* rng_25, NI64 size_5, Backend_0_dis5o5k5u1 backend_8){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_30;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_361 = (&(*(&result_30)).fld_1);
        {
          (*destX60Qh_361) = NIM_NIL;
          returnLabelX60Qh_362: ;}}
      returnLabelX60Qh_360: ;}}
  result_30.fld_0 = IL64(0);
  seq_0_Iotb7mc_alg6wab0a X60Qx_71 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
    .a = {
      size_5}}
  );
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_72;
  {
    {
      NI64* X60QxX60Qh_365;
      {
        {
          X60QxX60Qh_365 = (*(&X60Qx_71)).data_0;
          returnLabelX60Qh_369: ;}}
      X60Qx_72 = (openArray_0_Ij9i6zj_alg6wab0a){
        .a_0 = X60QxX60Qh_365, .len_0 = (*(&X60Qx_71)).len_0}
      ;
      returnLabelX60Qh_366: ;}}
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = standardNormal_1_ranycqv8i(rng_25, X60Qx_72, backend_8);
  if  (X60QcanRaise_0.fld_0) {
    result_30.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_25 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_372 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_372) {
              NB8 X60QxX60Qh_373 = arcDec_0_sysvq0asl((&(*destX60Qh_372).r_00));
              if  (X60QxX60Qh_373) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_372).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_372);}
              ;}
            ;
            returnLabelX60Qh_374: ;}}
        returnLabelX60Qh_371: ;}}
    {
      {
        if  ((!(X60Qx_71.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_376 = IL64(0);
            XC2QXB4QlxX60Qh_377: ;
            NB8 fencedX60Qh_378;
            {
              {
                fencedX60Qh_378 = NIM_FALSE;
                returnLabelX60Qh_381: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_71.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_378);}}
        ;
        returnLabelX60Qh_379: ;}}
    exc_0_sysvq0asl = X60QexitExc_25;
    return result_30;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_12 = (&result_30.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_382 = (*X60Qlhs_12);
    {
      if  (destX60Qh_382) {
        NB8 X60QxX60Qh_383 = arcDec_0_sysvq0asl((&(*destX60Qh_382).r_00));
        if  (X60QxX60Qh_383) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_382).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_382);}
        ;}
      ;
      returnLabelX60Qh_384: ;}}
  (*X60Qlhs_12) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_385 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_385) = NIM_NIL;
      returnLabelX60Qh_386: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_26 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_389 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_389) {
            NB8 X60QxX60Qh_390 = arcDec_0_sysvq0asl((&(*destX60Qh_389).r_00));
            if  (X60QxX60Qh_390) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_389).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_389);}
            ;}
          ;
          returnLabelX60Qh_391: ;}}
      returnLabelX60Qh_388: ;}}
  {
    {
      if  ((!(X60Qx_71.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_393 = IL64(0);
          XC2QXB4QlxX60Qh_394: ;
          NB8 fencedX60Qh_395;
          {
            {
              fencedX60Qh_395 = NIM_FALSE;
              returnLabelX60Qh_398: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)X60Qx_71.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_395);}}
      ;
      returnLabelX60Qh_396: ;}}
  exc_0_sysvq0asl = X60QexitExc_26;
  return result_30;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm randn_3_ranycqv8i(X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* rng_29, openArray_0_Ij9i6zj_alg6wab0a shape_2, Backend_0_dis5o5k5u1 backend_11){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_34;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_481 = (&(*(&result_34)).fld_1);
        {
          (*destX60Qh_481) = NIM_NIL;
          returnLabelX60Qh_482: ;}}
      returnLabelX60Qh_480: ;}}
  result_34.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = standardNormal_1_ranycqv8i(rng_29, shape_2, backend_11);
  if  (X60QcanRaise_0.fld_0) {
    result_34.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_31 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_485 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_485) {
              NB8 X60QxX60Qh_486 = arcDec_0_sysvq0asl((&(*destX60Qh_485).r_00));
              if  (X60QxX60Qh_486) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_485).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_485);}
              ;}
            ;
            returnLabelX60Qh_487: ;}}
        returnLabelX60Qh_484: ;}}
    exc_0_sysvq0asl = X60QexitExc_31;
    return result_34;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_15 = (&result_34.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_488 = (*X60Qlhs_15);
    {
      if  (destX60Qh_488) {
        NB8 X60QxX60Qh_489 = arcDec_0_sysvq0asl((&(*destX60Qh_488).r_00));
        if  (X60QxX60Qh_489) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_488).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_488);}
        ;}
      ;
      returnLabelX60Qh_490: ;}}
  (*X60Qlhs_15) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_491 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_491) = NIM_NIL;
      returnLabelX60Qh_492: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_32 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_495 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_495) {
            NB8 X60QxX60Qh_496 = arcDec_0_sysvq0asl((&(*destX60Qh_495).r_00));
            if  (X60QxX60Qh_496) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_495).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_495);}
            ;}
          ;
          returnLabelX60Qh_497: ;}}
      returnLabelX60Qh_494: ;}}
  exc_0_sysvq0asl = X60QexitExc_32;
  return result_34;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm normal_0_ranycqv8i(X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* rng_30, NF64 loc_0, NF64 scale_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm result_35;
  result_35.fld_0 = IL64(0);
  if  (scale_0 < 0.0) {
    goto XC2QXB4Qct_1;}
  ;
  XC2QXB4Qcz_3: ;
  if  (scale_0 == scale_0) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qct_1: ;
  {
    string_0_sysvq0asl X60Qx_77 = dollarQ_8_sysvq0asl(scale_0);
    string_0_sysvq0asl X60Qx_78 = ampQ_3_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 2336349429397679870ull, .more_0 = (&strlit_0_I7505034842912139185_ranycqv8i)}
    , X60Qx_77);
    ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qx_78);
    if  (X60QcanRaise_0) {
      result_35.fld_0 = X60QcanRaise_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_33 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      nimStrDestroy(X60Qx_78);
      nimStrDestroy(X60Qx_77);
      exc_0_sysvq0asl = X60QexitExc_33;
      return result_35;}
    ;
    nimStrDestroy(X60Qx_78);
    nimStrDestroy(X60Qx_77);}
  XC2QXB4Qce_2: ;
  NF64 X60Qx_79 = nextGauss_0_ranycqv8i(rng_30);
  result_35.fld_1 = ((NF64)(loc_0 + ((NF64)(scale_0 * X60Qx_79))));
  return result_35;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm normal_1_ranycqv8i(X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* rng_31, NF64 loc_1, NF64 scale_1, openArray_0_Ij9i6zj_alg6wab0a size_6, Backend_0_dis5o5k5u1 backend_12){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_36;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i((&result_36));
  result_36.fld_0 = IL64(0);
  if  (scale_1 < 0.0) {
    goto XC2QXB4Qct_1;}
  ;
  XC2QXB4Qcz_3: ;
  if  (scale_1 == scale_1) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qct_1: ;
  {
    string_0_sysvq0asl X60Qx_80 = dollarQ_8_sysvq0asl(scale_1);
    string_0_sysvq0asl X60Qx_81 = ampQ_3_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 2336349429397679870ull, .more_0 = (&strlit_0_I7505034842912139185_ranycqv8i)}
    , X60Qx_80);
    ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qx_81);
    if  (X60QcanRaise_0) {
      result_36.fld_0 = X60QcanRaise_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_34 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      nimStrDestroy(X60Qx_81);
      nimStrDestroy(X60Qx_80);
      exc_0_sysvq0asl = X60QexitExc_34;
      return result_36;}
    ;
    nimStrDestroy(X60Qx_81);
    nimStrDestroy(X60Qx_80);}
  XC2QXB4Qce_2: ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 n_8 = count_0_ranycqv8i(size_6);
  if  (n_8.fld_0) {
    result_36.fld_0 = n_8.fld_0;
    return result_36;}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_82 = atQ_2_Ia7a1h51_bachjlq201(size_6);
  Values_0_val65rcmq1 v_4 = emptyValues_0_val65rcmq1(IL64(10), X60Qx_82);
  NI64 k_5 = IL64(0);
  if  (k_5 < n_8.fld_1) {
    while  (NIM_TRUE) {
      {
        NF64 X60Qx_83 = nextGauss_0_ranycqv8i(rng_31);
        add_0_Irfqsxp_con0ljxz8((&v_4.f_0), ((NF64)(loc_1 + ((NF64)(scale_1 * X60Qx_83)))));
        k_5 = ((NI64)(k_5 + IL64(1)));}
      if (!(k_5 < n_8.fld_1)) break;}}
  ;
  XC2QXB4Qlx_4: ;
  ErrorCode_0_sysvq0asl X60QcanRaise_1 = settled_0_defnmf4di((&v_4), backend_12);
  if  (X60QcanRaise_1) {
    result_36.fld_0 = X60QcanRaise_1;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_35 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&v_4));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_82);
    exc_0_sysvq0asl = X60QexitExc_35;
    return result_36;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_2 = asarray_0_bachjlq201((&v_4), backend_12);
  if  (X60QcanRaise_2.fld_0) {
    result_36.fld_0 = X60QcanRaise_2.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_36 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i(X60QcanRaise_2);
    eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&v_4));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_82);
    exc_0_sysvq0asl = X60QexitExc_36;
    return result_36;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_16 = (&result_36.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i((*X60Qlhs_16));
  (*X60Qlhs_16) = X60QcanRaise_2.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i((&X60QcanRaise_2.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_37 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i(X60QcanRaise_2);
  eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&v_4));
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_82);
  exc_0_sysvq0asl = X60QexitExc_37;
  return result_36;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm normal_2_ranycqv8i(X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* rng_32, NF64 loc_2, NF64 scale_2, NI64 size_7, Backend_0_dis5o5k5u1 backend_13){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_37;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_500 = (&(*(&result_37)).fld_1);
        {
          (*destX60Qh_500) = NIM_NIL;
          returnLabelX60Qh_501: ;}}
      returnLabelX60Qh_499: ;}}
  result_37.fld_0 = IL64(0);
  seq_0_Iotb7mc_alg6wab0a X60Qx_84 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
    .a = {
      size_7}}
  );
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_85;
  {
    {
      NI64* X60QxX60Qh_504;
      {
        {
          X60QxX60Qh_504 = (*(&X60Qx_84)).data_0;
          returnLabelX60Qh_508: ;}}
      X60Qx_85 = (openArray_0_Ij9i6zj_alg6wab0a){
        .a_0 = X60QxX60Qh_504, .len_0 = (*(&X60Qx_84)).len_0}
      ;
      returnLabelX60Qh_505: ;}}
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = normal_1_ranycqv8i(rng_32, loc_2, scale_2, X60Qx_85, backend_13);
  if  (X60QcanRaise_0.fld_0) {
    result_37.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_38 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_511 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_511) {
              NB8 X60QxX60Qh_512 = arcDec_0_sysvq0asl((&(*destX60Qh_511).r_00));
              if  (X60QxX60Qh_512) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_511).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_511);}
              ;}
            ;
            returnLabelX60Qh_513: ;}}
        returnLabelX60Qh_510: ;}}
    {
      {
        if  ((!(X60Qx_84.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_515 = IL64(0);
            XC2QXB4QlxX60Qh_516: ;
            NB8 fencedX60Qh_517;
            {
              {
                fencedX60Qh_517 = NIM_FALSE;
                returnLabelX60Qh_520: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_84.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_517);}}
        ;
        returnLabelX60Qh_518: ;}}
    exc_0_sysvq0asl = X60QexitExc_38;
    return result_37;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_17 = (&result_37.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_521 = (*X60Qlhs_17);
    {
      if  (destX60Qh_521) {
        NB8 X60QxX60Qh_522 = arcDec_0_sysvq0asl((&(*destX60Qh_521).r_00));
        if  (X60QxX60Qh_522) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_521).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_521);}
        ;}
      ;
      returnLabelX60Qh_523: ;}}
  (*X60Qlhs_17) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_524 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_524) = NIM_NIL;
      returnLabelX60Qh_525: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_39 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_528 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_528) {
            NB8 X60QxX60Qh_529 = arcDec_0_sysvq0asl((&(*destX60Qh_528).r_00));
            if  (X60QxX60Qh_529) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_528).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_528);}
            ;}
          ;
          returnLabelX60Qh_530: ;}}
      returnLabelX60Qh_527: ;}}
  {
    {
      if  ((!(X60Qx_84.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_532 = IL64(0);
          XC2QXB4QlxX60Qh_533: ;
          NB8 fencedX60Qh_534;
          {
            {
              fencedX60Qh_534 = NIM_FALSE;
              returnLabelX60Qh_537: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)X60Qx_84.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_534);}}
      ;
      returnLabelX60Qh_535: ;}}
  exc_0_sysvq0asl = X60QexitExc_39;
  return result_37;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm exponential_1_ranycqv8i(X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* rng_33, NF64 scale_3){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAfS64_ans73xenm result_38;
  result_38.fld_0 = IL64(0);
  if  (scale_3 < 0.0) {
    goto XC2QXB4Qct_1;}
  ;
  XC2QXB4Qcz_3: ;
  if  (scale_3 == scale_3) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qct_1: ;
  {
    string_0_sysvq0asl X60Qx_86 = dollarQ_8_sysvq0asl(scale_3);
    string_0_sysvq0asl X60Qx_87 = ampQ_3_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 7954885741727213054ull, .more_0 = (&strlit_0_I16921628980435281619_ranycqv8i)}
    , X60Qx_86);
    ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qx_87);
    if  (X60QcanRaise_0) {
      result_38.fld_0 = X60QcanRaise_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_40 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      nimStrDestroy(X60Qx_87);
      nimStrDestroy(X60Qx_86);
      exc_0_sysvq0asl = X60QexitExc_40;
      return result_38;}
    ;
    nimStrDestroy(X60Qx_87);
    nimStrDestroy(X60Qx_86);}
  XC2QXB4Qce_2: ;
  NF64 X60Qx_88;
  {
    {
      NU32 X60QxX60Qh_540 = next32_0_ranycqv8i(rng_33);
      NU32 aX60Qh_541 = ((NU32)(X60QxX60Qh_540 >> IL64(5)));
      NU32 X60QxX60Qh_542 = next32_0_ranycqv8i(rng_33);
      NU32 bX60Qh_543 = ((NU32)(X60QxX60Qh_542 >> IL64(6)));
      X60Qx_88 = ((NF64)(((NF64)(((NF64)(((NF64)aX60Qh_541) * 67108864.0)) + ((NF64)bX60Qh_543))) / 9007199254740992.0));
      returnLabelX60Qh_544: ;}}
  NF64 X60Qx_89 = ln_1_exphgqim9(((NF64)(1.0 - X60Qx_88)));
  result_38.fld_1 = ((NF64)(scale_3 * ((NF64)- X60Qx_89)));
  return result_38;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm exponential_2_ranycqv8i(X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* rng_34, NF64 scale_4, openArray_0_Ij9i6zj_alg6wab0a size_8, Backend_0_dis5o5k5u1 backend_14){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_39;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i((&result_39));
  result_39.fld_0 = IL64(0);
  if  (scale_4 < 0.0) {
    goto XC2QXB4Qct_1;}
  ;
  XC2QXB4Qcz_3: ;
  if  (scale_4 == scale_4) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qct_1: ;
  {
    string_0_sysvq0asl X60Qx_90 = dollarQ_8_sysvq0asl(scale_4);
    string_0_sysvq0asl X60Qx_91 = ampQ_3_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 7954885741727213054ull, .more_0 = (&strlit_0_I16921628980435281619_ranycqv8i)}
    , X60Qx_90);
    ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qx_91);
    if  (X60QcanRaise_0) {
      result_39.fld_0 = X60QcanRaise_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_41 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      nimStrDestroy(X60Qx_91);
      nimStrDestroy(X60Qx_90);
      exc_0_sysvq0asl = X60QexitExc_41;
      return result_39;}
    ;
    nimStrDestroy(X60Qx_91);
    nimStrDestroy(X60Qx_90);}
  XC2QXB4Qce_2: ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 n_9 = count_0_ranycqv8i(size_8);
  if  (n_9.fld_0) {
    result_39.fld_0 = n_9.fld_0;
    return result_39;}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_92 = atQ_2_Ia7a1h51_bachjlq201(size_8);
  Values_0_val65rcmq1 v_5 = emptyValues_0_val65rcmq1(IL64(10), X60Qx_92);
  NI64 k_6 = IL64(0);
  if  (k_6 < n_9.fld_1) {
    while  (NIM_TRUE) {
      {
        NF64 X60Qx_93 = nextFloat_0_ranycqv8i(rng_34);
        NF64 X60Qx_94 = ln_1_exphgqim9(((NF64)(1.0 - X60Qx_93)));
        add_0_Irfqsxp_con0ljxz8((&v_5.f_0), ((NF64)(scale_4 * ((NF64)- X60Qx_94))));
        k_6 = ((NI64)(k_6 + IL64(1)));}
      if (!(k_6 < n_9.fld_1)) break;}}
  ;
  XC2QXB4Qlx_4: ;
  ErrorCode_0_sysvq0asl X60QcanRaise_1 = settled_0_defnmf4di((&v_5), backend_14);
  if  (X60QcanRaise_1) {
    result_39.fld_0 = X60QcanRaise_1;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_42 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&v_5));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_92);
    exc_0_sysvq0asl = X60QexitExc_42;
    return result_39;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_2 = asarray_0_bachjlq201((&v_5), backend_14);
  if  (X60QcanRaise_2.fld_0) {
    result_39.fld_0 = X60QcanRaise_2.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_43 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i(X60QcanRaise_2);
    eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&v_5));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_92);
    exc_0_sysvq0asl = X60QexitExc_43;
    return result_39;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_18 = (&result_39.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i((*X60Qlhs_18));
  (*X60Qlhs_18) = X60QcanRaise_2.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i((&X60QcanRaise_2.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_44 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i(X60QcanRaise_2);
  eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&v_5));
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_92);
  exc_0_sysvq0asl = X60QexitExc_44;
  return result_39;}
NI64 lowest_0_ranycqv8i(DType_0_dtyez3dct1 dtype_0){
  NI64 result_41;
  switch (dtype_0){
    case IL64(1):
    {
      {
        result_41 = ((NI64)IL64(-128));}}
    break;
    case IL64(2):
    {
      {
        result_41 = ((NI64)IL64(-32768));}}
    break;
    case IL64(3):
    {
      {
        result_41 = ((NI64)IL64(-2147483648));}}
    break;
    case IL64(4):
    {
      {
        result_41 = ((NI64)(IL64(-9223372036854775807) - IL64(1)));}}
    break;
    default:
    {
      {
        result_41 = ((NI64)IL64(0));}}
    break;}
  return result_41;}
NI64 endOf_0_ranycqv8i(DType_0_dtyez3dct1 dtype_1){
  NI64 result_42;
  switch (dtype_1){
    case IL64(0):
    {
      {
        result_42 = ((NI64)IL64(2));}}
    break;
    case IL64(1):
    {
      {
        result_42 = ((NI64)IL64(128));}}
    break;
    case IL64(2):
    {
      {
        result_42 = ((NI64)IL64(32768));}}
    break;
    case IL64(3):
    {
      {
        result_42 = ((NI64)IL64(2147483648));}}
    break;
    case IL64(5):
    {
      {
        result_42 = ((NI64)IL64(256));}}
    break;
    case IL64(6):
    {
      {
        result_42 = ((NI64)IL64(65536));}}
    break;
    case IL64(7):
    {
      {
        result_42 = ((NI64)IL64(4294967296));}}
    break;
    default:
    {
      {
        result_42 = ((NI64)IL64(9223372036854775807));}}
    break;}
  return result_42;}
NU64 spanOf_0_ranycqv8i(NI64 low_3, NI64 high_3){
  NU64 result_43;
  if  ((!(low_3 < ((NI64)IL64(0))))) {
    goto XC2QXB4Qcl_3;}
  ;
  XC2QXB4Qcz_4: ;
  if  ((!(((NI64)IL64(0)) < high_3))) {
    goto XC2QXB4Qcl_3;}
  ;
  XC2QXB4Qct_1: ;
  {
    result_43 = ((NU64)(((NU64)(((NU64)((NI64)(high_3 - ((NI64)IL64(1))))) + ((NU64)((NI64)- ((NI64)(low_3 + ((NI64)IL64(1)))))))) + ((NU64)1ull)));}
  goto XC2QXB4Qce_2;
  XC2QXB4Qcl_3: ;
  {
    result_43 = ((NU64)((NI64)(((NI64)(high_3 - ((NI64)IL64(1)))) - low_3)));}
  XC2QXB4Qce_2: ;
  return result_43;}
NI64 shifted_0_ranycqv8i(NI64 low_4, NU64 value_0){
  NI64 result_44;
  if  (low_4 < ((NI64)IL64(0))) {
    {
      NU64 below_0 = ((NU64)((NI64)- ((NI64)(low_4 + ((NI64)IL64(1))))));
      if  (below_0 < value_0) {
        {
          result_44 = ((NI64)((NU64)(((NU64)(value_0 - below_0)) - ((NU64)1ull))));}}
      else {
        {
          result_44 = ((NI64)(low_4 + ((NI64)value_0)));}}
      ;}}
  else {
    {
      result_44 = ((NI64)(low_4 + ((NI64)value_0)));}}
  ;
  return result_44;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm integers_0_ranycqv8i(X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* rng_36, NI64 low_5, NI64 high_4, seq_0_Iotb7mc_alg6wab0a size_10, DType_0_dtyez3dct1 dtype_2){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm result_45;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_ranycqv8i((&result_45));
  result_45.fld_0 = IL64(0);
  DKind_0_dtyez3dct1 k_7 = kind_0_dtyez3dct1(dtype_2);
  if  (k_7 == IL64(0)) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qcz_4: ;
  if  (k_7 == IL64(1)) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qcz_3: ;
  if  (k_7 == IL64(2)) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qct_1: ;
  {
    string_0_sysvq0asl X60Qx_97 = name_0_dtyez3dct1(dtype_2);
    string_0_sysvq0asl X60Qx_98 = ampQ_3_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 8389759035907339006ull, .more_0 = (&strlit_0_I8419337785263198666_ranycqv8i)}
    , X60Qx_97);
    ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qx_98);
    if  (X60QcanRaise_0) {
      result_45.fld_0 = X60QcanRaise_0;
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_47 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      nimStrDestroy(X60Qx_98);
      nimStrDestroy(X60Qx_97);
      exc_0_sysvq0asl = X60QexitExc_47;
      return result_45;}
    ;
    nimStrDestroy(X60Qx_98);
    nimStrDestroy(X60Qx_97);}
  XC2QXB4Qce_2: ;
  if  (high_4 <= low_5) {
    {
      string_0_sysvq0asl X60Qdc_7 = dollarQ_6_Iubkifn_braz3ue8c(low_5);
      string_0_sysvq0asl X60Qdc_8 = dollarQ_6_Iubkifn_braz3ue8c(high_4);
      NI64 X60Qx_99 = len_4_sysvq0asl(X60Qdc_7);
      NI64 X60Qx_100 = len_4_sysvq0asl(X60Qdc_8);
      string_0_sysvq0asl X60Qdc_9 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qx_99 + X60Qx_100)) + IL64(39))));
      add_2_sysvq0asl((&X60Qdc_9), (string_0_sysvq0asl){
        .bytes_0 = 8389759035907339006ull, .more_0 = (&strlit_0_I15256372487990745599_ranycqv8i)}
      );
      add_2_sysvq0asl((&X60Qdc_9), X60Qdc_7);
      add_2_sysvq0asl((&X60Qdc_9), (string_0_sysvq0asl){
        .bytes_0 = 139308834820ull, .more_0 = NIM_NIL}
      );
      add_2_sysvq0asl((&X60Qdc_9), X60Qdc_8);
      add_2_sysvq0asl((&X60Qdc_9), (string_0_sysvq0asl){
        .bytes_0 = 7595448793498139390ull, .more_0 = (&strlit_0_I12788739478940006543_ranycqv8i)}
      );
      ErrorCode_0_sysvq0asl X60QcanRaise_1 = fail_0_faignbvsy1(X60Qdc_9);
      if  (X60QcanRaise_1) {
        result_45.fld_0 = X60QcanRaise_1;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_48 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        nimStrDestroy(X60Qdc_9);
        nimStrDestroy(X60Qdc_8);
        nimStrDestroy(X60Qdc_7);
        exc_0_sysvq0asl = X60QexitExc_48;
        return result_45;}
      ;
      nimStrDestroy(X60Qdc_9);
      nimStrDestroy(X60Qdc_8);
      nimStrDestroy(X60Qdc_7);}}
  ;
  NI64 X60Qx_101 = lowest_0_ranycqv8i(dtype_2);
  if  (low_5 < X60Qx_101) {
    {
      string_0_sysvq0asl X60Qdc_10 = dollarQ_6_Iubkifn_braz3ue8c(low_5);
      string_0_sysvq0asl X60Qdc_11 = name_0_dtyez3dct1(dtype_2);
      NI64 X60Qx_102 = len_4_sysvq0asl(X60Qdc_10);
      NI64 X60Qx_103 = len_4_sysvq0asl(X60Qdc_11);
      string_0_sysvq0asl X60Qdc_12 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qx_102 + X60Qx_103)) + IL64(30))));
      add_2_sysvq0asl((&X60Qdc_12), (string_0_sysvq0asl){
        .bytes_0 = 8389759035907339006ull, .more_0 = (&strlit_0_I8472344905349019349_ranycqv8i)}
      );
      add_2_sysvq0asl((&X60Qdc_12), X60Qdc_10);
      add_2_sysvq0asl((&X60Qdc_12), (string_0_sysvq0asl){
        .bytes_0 = 7810757020258738430ull, .more_0 = (&strlit_0_I3588778874149125168_ranycqv8i)}
      );
      add_2_sysvq0asl((&X60Qdc_12), X60Qdc_11);
      add_2_sysvq0asl((&X60Qdc_12), (string_0_sysvq0asl){
        .bytes_0 = 32480039210065926ull, .more_0 = NIM_NIL}
      );
      ErrorCode_0_sysvq0asl X60QcanRaise_2 = fail_0_faignbvsy1(X60Qdc_12);
      if  (X60QcanRaise_2) {
        result_45.fld_0 = X60QcanRaise_2;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_49 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        nimStrDestroy(X60Qdc_12);
        nimStrDestroy(X60Qdc_11);
        nimStrDestroy(X60Qdc_10);
        exc_0_sysvq0asl = X60QexitExc_49;
        return result_45;}
      ;
      nimStrDestroy(X60Qdc_12);
      nimStrDestroy(X60Qdc_11);
      nimStrDestroy(X60Qdc_10);}}
  ;
  NI64 X60Qx_104 = endOf_0_ranycqv8i(dtype_2);
  if  (X60Qx_104 < high_4) {
    {
      string_0_sysvq0asl X60Qdc_13 = dollarQ_6_Iubkifn_braz3ue8c(high_4);
      string_0_sysvq0asl X60Qdc_14 = name_0_dtyez3dct1(dtype_2);
      NI64 X60Qx_105 = len_4_sysvq0asl(X60Qdc_13);
      NI64 X60Qx_106 = len_4_sysvq0asl(X60Qdc_14);
      string_0_sysvq0asl X60Qdc_15 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qx_105 + X60Qx_106)) + IL64(30))));
      add_2_sysvq0asl((&X60Qdc_15), (string_0_sysvq0asl){
        .bytes_0 = 8389759035907339006ull, .more_0 = (&strlit_0_I8472344905349019349_ranycqv8i)}
      );
      add_2_sysvq0asl((&X60Qdc_15), X60Qdc_13);
      add_2_sysvq0asl((&X60Qdc_15), (string_0_sysvq0asl){
        .bytes_0 = 8026084277930762494ull, .more_0 = (&strlit_0_I16144464460338440272_ranycqv8i)}
      );
      add_2_sysvq0asl((&X60Qdc_15), X60Qdc_14);
      add_2_sysvq0asl((&X60Qdc_15), (string_0_sysvq0asl){
        .bytes_0 = 32480039210065926ull, .more_0 = NIM_NIL}
      );
      ErrorCode_0_sysvq0asl X60QcanRaise_3 = fail_0_faignbvsy1(X60Qdc_15);
      if  (X60QcanRaise_3) {
        result_45.fld_0 = X60QcanRaise_3;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_50 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        nimStrDestroy(X60Qdc_15);
        nimStrDestroy(X60Qdc_14);
        nimStrDestroy(X60Qdc_13);
        exc_0_sysvq0asl = X60QexitExc_50;
        return result_45;}
      ;
      nimStrDestroy(X60Qdc_15);
      nimStrDestroy(X60Qdc_14);
      nimStrDestroy(X60Qdc_13);}}
  ;
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_107 = toOpenArray_1_I0f1kd4_ans73xenm((&size_10));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 n_10 = count_0_ranycqv8i(X60Qx_107);
  if  (n_10.fld_0) {
    result_45.fld_0 = n_10.fld_0;
    return result_45;}
  ;
  NU64 span_4 = spanOf_0_ranycqv8i(low_5, high_4);
  NI64 width_0 = bits_0_dtyez3dct1(dtype_2);
  Pieces_0_ranycqv8i pieces_0 = (Pieces_0_ranycqv8i){
    .buf_0 = ((NU32)0ull), .left_0 = IL64(0)}
  ;
  Values_0_val65rcmq1* X60Qlhs_20 = (&result_45.fld_1);
  eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*X60Qlhs_20)));
  Values_0_val65rcmq1 X60Qxc_4 = emptyValues_0_val65rcmq1(dtype_2, size_10);
  (*X60Qlhs_20) = X60Qxc_4;
  NI64 done_0 = IL64(0);
  if  (done_0 < n_10.fld_1) {
    while  (NIM_TRUE) {
      {
        NU64 value_1 = ((NU64)0ull);
        if  (k_7 == IL64(0)) {
          {
            NU32 X60Qx_108 = belowPiece_0_ranycqv8i(rng_36, (&pieces_0), IL64(1), ((NU32)span_4));
            value_1 = ((NU64)X60Qx_108);}}
        else {
          {
            if  (width_0 == IL64(8)) {
              {
                NU32 X60Qx_109 = belowPiece_0_ranycqv8i(rng_36, (&pieces_0), IL64(8), ((NU32)span_4));
                value_1 = ((NU64)X60Qx_109);}}
            else {
              {
                if  (width_0 == IL64(16)) {
                  {
                    NU32 X60Qx_110 = belowPiece_0_ranycqv8i(rng_36, (&pieces_0), IL64(16), ((NU32)span_4));
                    value_1 = ((NU64)X60Qx_110);}}
                else {
                  {
                    value_1 = below64_0_ranycqv8i(rng_36, span_4);}}
                ;}}
            ;}}
        ;
        if  (k_7 == IL64(2)) {
          {
            add_0_I388oob1_con0ljxz8((&result_45.fld_1.u_0), ((NU64)(((NU64)low_5) + value_1)));}}
        else {
          {
            NI64 X60Qx_111 = shifted_0_ranycqv8i(low_5, value_1);
            add_0_I8fahwb_ask5c81m5((&result_45.fld_1.i_0), X60Qx_111);}}
        ;
        done_0 = ((NI64)(done_0 + IL64(1)));}
      if (!(done_0 < n_10.fld_1)) break;}}
  ;
  XC2QXB4Qlx_5: ;
  return result_45;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 randint_0_ranycqv8i(X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* rng_37, NI64 low_6, NI64 high_5){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 result_46;
  result_46.fld_0 = IL64(0);
  seq_0_Iotb7mc_alg6wab0a X60Qx_112;
  {
    {
      X60Qx_112 = (seq_0_Iotb7mc_alg6wab0a){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_590: ;}}
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm v_6 = integers_0_ranycqv8i(rng_37, low_6, high_5, X60Qx_112, IL64(4));
  if  (v_6.fld_0) {
    result_46.fld_0 = v_6.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_51 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&v_6)).fld_1));
        returnLabelX60Qh_599: ;}}
    {
      {
        if  ((!(X60Qx_112.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_601 = IL64(0);
            XC2QXB4QlxX60Qh_602: ;
            NB8 fencedX60Qh_603;
            {
              {
                fencedX60Qh_603 = NIM_FALSE;
                returnLabelX60Qh_606: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_112.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_603);}}
        ;
        returnLabelX60Qh_604: ;}}
    exc_0_sysvq0asl = X60QexitExc_51;
    return result_46;}
  ;
  NI64* X60Qx_113;
  {
    seq_0_Iotb7mc_alg6wab0a* sX60Qh_607 = (&v_6.fld_1.i_0);
    {
      if  ((!(IL64(0) < (*sX60Qh_607).len_0))) {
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
          X60Qx_113 = (&(*(&(*sX60Qh_607))).data_0[IL64(0)]);
          returnLabelX60Qh_614: ;}}
      returnLabelX60Qh_610: ;}}
  result_46.fld_1 = (*X60Qx_113);
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_52 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&v_6)).fld_1));
      returnLabelX60Qh_616: ;}}
  {
    {
      if  ((!(X60Qx_112.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_618 = IL64(0);
          XC2QXB4QlxX60Qh_619: ;
          NB8 fencedX60Qh_620;
          {
            {
              fencedX60Qh_620 = NIM_FALSE;
              returnLabelX60Qh_623: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)X60Qx_112.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_620);}}
      ;
      returnLabelX60Qh_621: ;}}
  exc_0_sysvq0asl = X60QexitExc_52;
  return result_46;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 randint_1_ranycqv8i(X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* rng_38, NI64 high_6){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 result_47;
  result_47.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 X60QcanRaise_0;
  {
    {
      X60QcanRaise_0.fld_0 = IL64(0);
      seq_0_Iotb7mc_alg6wab0a X60QxX60Qh_628;
      {
        {
          X60QxX60Qh_628 = (seq_0_Iotb7mc_alg6wab0a){
            .len_0 = IL64(0), .data_0 = NIM_NIL}
          ;
          returnLabelX60Qh_639: ;}}
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm vX60Qh_629 = integers_0_ranycqv8i(rng_38, IL64(0), high_6, X60QxX60Qh_628, IL64(4));
      if  (vX60Qh_629.fld_0) {
        X60QcanRaise_0.fld_0 = vX60Qh_629.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_630 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&vX60Qh_629)).fld_1));
            returnLabelX60Qh_648: ;}}
        {
          {
            if  ((!(X60QxX60Qh_628.data_0 == NIM_NIL))) {
              {
                NI64 iX60Qh_650 = IL64(0);
                XC2QXB4QlxX60Qh_651: ;
                NB8 fencedX60Qh_652;
                {
                  {
                    fencedX60Qh_652 = NIM_FALSE;
                    returnLabelX60Qh_655: ;}}
                dealloc_1_sysvq0asl(((void*)((void*)X60QxX60Qh_628.data_0)));
                seqFenceExit_0_sysvq0asl(fencedX60Qh_652);}}
            ;
            returnLabelX60Qh_653: ;}}
        exc_0_sysvq0asl = X60QexitExcX60Qh_630;
        goto returnLabelX60Qh_633;}
      ;
      NI64* X60QxX60Qh_631;
      {
        seq_0_Iotb7mc_alg6wab0a* sX60Qh_656 = (&vX60Qh_629.fld_1.i_0);
        {
          if  ((!(IL64(0) < (*sX60Qh_656).len_0))) {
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
              X60QxX60Qh_631 = (&(*(&(*sX60Qh_656))).data_0[IL64(0)]);
              returnLabelX60Qh_663: ;}}
          returnLabelX60Qh_659: ;}}
      X60QcanRaise_0.fld_1 = (*X60QxX60Qh_631);
      X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_632 = exc_0_sysvq0asl;
      exc_0_sysvq0asl = NIM_NIL;
      {
        {
          eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&vX60Qh_629)).fld_1));
          returnLabelX60Qh_665: ;}}
      {
        {
          if  ((!(X60QxX60Qh_628.data_0 == NIM_NIL))) {
            {
              NI64 iX60Qh_667 = IL64(0);
              XC2QXB4QlxX60Qh_668: ;
              NB8 fencedX60Qh_669;
              {
                {
                  fencedX60Qh_669 = NIM_FALSE;
                  returnLabelX60Qh_672: ;}}
              dealloc_1_sysvq0asl(((void*)((void*)X60QxX60Qh_628.data_0)));
              seqFenceExit_0_sysvq0asl(fencedX60Qh_669);}}
          ;
          returnLabelX60Qh_670: ;}}
      exc_0_sysvq0asl = X60QexitExcX60Qh_632;
      returnLabelX60Qh_633: ;}}
  if  (X60QcanRaise_0.fld_0) {
    result_47.fld_0 = X60QcanRaise_0.fld_0;
    return result_47;}
  ;
  result_47.fld_1 = X60QcanRaise_0.fld_1;
  return result_47;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm randint_2_ranycqv8i(X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* rng_39, NI64 low_7, NI64 high_7, openArray_0_Ij9i6zj_alg6wab0a size_11, Backend_0_dis5o5k5u1 backend_16){
  NB8 LENGC_OVF_ = NIM_FALSE;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_48;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_675 = (&(*(&result_48)).fld_1);
        {
          (*destX60Qh_675) = NIM_NIL;
          returnLabelX60Qh_676: ;}}
      returnLabelX60Qh_674: ;}}
  result_48.fld_0 = IL64(0);
  seq_0_Iotb7mc_alg6wab0a X60Qx_114;
  {
    {
      {
        NI64 sizeX60Qh_686 = size_11.len_0;
        {
          if  ((!(IL64(0) <= sizeX60Qh_686))) {
            panic_0_sysvq0asl((string_0_sysvq0asl){
              .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I18379272799612419387_alg6wab0a)}
            );}
          ;
          {
            {
              if  (sizeX60Qh_686 == IL64(0)) {
                X60Qx_114 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = sizeX60Qh_686, .data_0 = NIM_NIL}
                ;}
              else {
                NI64 memSizeX60Qh_691;
                {
                  {
                    NI64 X60QconstRefTempX60Qh_697;
                    LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qh_686, sizeof(NI64), &X60QconstRefTempX60Qh_697);
                    memSizeX60Qh_691 = X60QconstRefTempX60Qh_697;
                    if  (LENGC_OVF_) {
                      goto XC2QXB4QctX60Qh_699;}
                    ;
                    XC2QXB4QczX60Qh_698: ;
                    if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qh_686))) {
                      goto XC2QXB4QceX60Qh_700;}
                    ;
                    XC2QXB4QctX60Qh_699: ;
                    {
                      memSizeX60Qh_691 = ((NI64)IL64(9223372036854775807));}
                    XC2QXB4QceX60Qh_700: ;
                    returnLabelX60Qh_701: ;}}
                void* X60QxX60Qh_692 = alloc_1_sysvq0asl(memSizeX60Qh_691);
                X60Qx_114 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = sizeX60Qh_686, .data_0 = ((NI64*)X60QxX60Qh_692)}
                ;
                if  ((!(X60Qx_114.data_0 == NIM_NIL))) {
                  string_0_sysvq0asl X60QxX60Qh_693 = (string_0_sysvq0asl){
                    .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
                  ;}
                else {
                  X60Qx_114.len_0 = IL64(0);
                  oomHandler_0_sysvq0asl(memSizeX60Qh_691);}
                ;}
              ;
              returnLabelX60Qh_694: ;}}
          returnLabelX60Qh_688: ;}}
      if  ((!(X60Qx_114.data_0 == NIM_NIL))) {
        NI64 X60QxX60Qh_679;
        {
          {
            NI64 X60QxX60Qh_704;
            {
              {
                X60QxX60Qh_704 = size_11.len_0;
                returnLabelX60Qh_708: ;}}
            X60QxX60Qh_679 = ((NI64)(X60QxX60Qh_704 - IL64(1)));
            returnLabelX60Qh_705: ;}}
        {
          NI64 X60QlfX60Qh_680 = IL64(0);
          NI64 X60QiiX60Qh_681 = X60QlfX60Qh_680;
          if  (X60QiiX60Qh_681 <= X60QxX60Qh_679) {
            while  (NIM_TRUE) {
              {
                NI64* X60QiiX60Qh_682;
                {
                  {
                    X60QiiX60Qh_682 = (&size_11.a_0[X60QiiX60Qh_681]);
                    returnLabelX60Qh_712: ;}}
                X60Qx_114.data_0[X60QiiX60Qh_681] = (*X60QiiX60Qh_682);}
              X60QiiX60Qh_681 = ((NI64)(X60QiiX60Qh_681 + IL64(1)));
              if (!(X60QiiX60Qh_681 <= X60QxX60Qh_679)) break;}}
          ;
          X60QiiX60Qh_683: ;}
        XC2QXB4QlxX60Qh_684: ;}
      ;
      returnLabelX60Qh_685: ;}}
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm v_7 = integers_0_ranycqv8i(rng_39, low_7, high_7, X60Qx_114, IL64(4));
  if  (v_7.fld_0) {
    result_48.fld_0 = v_7.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_53 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&v_7)).fld_1));
        returnLabelX60Qh_714: ;}}
    {
      {
        if  ((!(X60Qx_114.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_716 = IL64(0);
            XC2QXB4QlxX60Qh_717: ;
            NB8 fencedX60Qh_718;
            {
              {
                fencedX60Qh_718 = NIM_FALSE;
                returnLabelX60Qh_721: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_114.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_718);}}
        ;
        returnLabelX60Qh_719: ;}}
    exc_0_sysvq0asl = X60QexitExc_53;
    return result_48;}
  ;
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = settled_0_defnmf4di((&v_7.fld_1), backend_16);
  if  (X60QcanRaise_0) {
    result_48.fld_0 = X60QcanRaise_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_54 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&v_7)).fld_1));
        returnLabelX60Qh_723: ;}}
    {
      {
        if  ((!(X60Qx_114.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_725 = IL64(0);
            XC2QXB4QlxX60Qh_726: ;
            NB8 fencedX60Qh_727;
            {
              {
                fencedX60Qh_727 = NIM_FALSE;
                returnLabelX60Qh_730: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_114.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_727);}}
        ;
        returnLabelX60Qh_728: ;}}
    exc_0_sysvq0asl = X60QexitExc_54;
    return result_48;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = asarray_0_bachjlq201((&v_7.fld_1), backend_16);
  if  (X60QcanRaise_1.fld_0) {
    result_48.fld_0 = X60QcanRaise_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_55 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_733 = X60QcanRaise_1.fld_1;
          {
            if  (destX60Qh_733) {
              NB8 X60QxX60Qh_734 = arcDec_0_sysvq0asl((&(*destX60Qh_733).r_00));
              if  (X60QxX60Qh_734) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_733).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_733);}
              ;}
            ;
            returnLabelX60Qh_735: ;}}
        returnLabelX60Qh_732: ;}}
    {
      {
        eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&v_7)).fld_1));
        returnLabelX60Qh_737: ;}}
    {
      {
        if  ((!(X60Qx_114.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_739 = IL64(0);
            XC2QXB4QlxX60Qh_740: ;
            NB8 fencedX60Qh_741;
            {
              {
                fencedX60Qh_741 = NIM_FALSE;
                returnLabelX60Qh_744: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_114.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_741);}}
        ;
        returnLabelX60Qh_742: ;}}
    exc_0_sysvq0asl = X60QexitExc_55;
    return result_48;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_21 = (&result_48.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_745 = (*X60Qlhs_21);
    {
      if  (destX60Qh_745) {
        NB8 X60QxX60Qh_746 = arcDec_0_sysvq0asl((&(*destX60Qh_745).r_00));
        if  (X60QxX60Qh_746) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_745).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_745);}
        ;}
      ;
      returnLabelX60Qh_747: ;}}
  (*X60Qlhs_21) = X60QcanRaise_1.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_748 = (&X60QcanRaise_1.fld_1);
    {
      (*destX60Qh_748) = NIM_NIL;
      returnLabelX60Qh_749: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_56 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_752 = X60QcanRaise_1.fld_1;
        {
          if  (destX60Qh_752) {
            NB8 X60QxX60Qh_753 = arcDec_0_sysvq0asl((&(*destX60Qh_752).r_00));
            if  (X60QxX60Qh_753) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_752).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_752);}
            ;}
          ;
          returnLabelX60Qh_754: ;}}
      returnLabelX60Qh_751: ;}}
  {
    {
      eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&v_7)).fld_1));
      returnLabelX60Qh_756: ;}}
  {
    {
      if  ((!(X60Qx_114.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_758 = IL64(0);
          XC2QXB4QlxX60Qh_759: ;
          NB8 fencedX60Qh_760;
          {
            {
              fencedX60Qh_760 = NIM_FALSE;
              returnLabelX60Qh_763: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)X60Qx_114.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_760);}}
      ;
      returnLabelX60Qh_761: ;}}
  exc_0_sysvq0asl = X60QexitExc_56;
  return result_48;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm randint_3_ranycqv8i(X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* rng_40, NI64 low_8, NI64 high_8, openArray_0_Ij9i6zj_alg6wab0a size_12, DType_0_dtyez3dct1 dtype_3, Backend_0_dis5o5k5u1 backend_17){
  NB8 LENGC_OVF_ = NIM_FALSE;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_49;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_766 = (&(*(&result_49)).fld_1);
        {
          (*destX60Qh_766) = NIM_NIL;
          returnLabelX60Qh_767: ;}}
      returnLabelX60Qh_765: ;}}
  result_49.fld_0 = IL64(0);
  seq_0_Iotb7mc_alg6wab0a X60Qx_115;
  {
    {
      {
        NI64 sizeX60Qh_777 = size_12.len_0;
        {
          if  ((!(IL64(0) <= sizeX60Qh_777))) {
            panic_0_sysvq0asl((string_0_sysvq0asl){
              .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I18379272799612419387_alg6wab0a)}
            );}
          ;
          {
            {
              if  (sizeX60Qh_777 == IL64(0)) {
                X60Qx_115 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = sizeX60Qh_777, .data_0 = NIM_NIL}
                ;}
              else {
                NI64 memSizeX60Qh_782;
                {
                  {
                    NI64 X60QconstRefTempX60Qh_788;
                    LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qh_777, sizeof(NI64), &X60QconstRefTempX60Qh_788);
                    memSizeX60Qh_782 = X60QconstRefTempX60Qh_788;
                    if  (LENGC_OVF_) {
                      goto XC2QXB4QctX60Qh_790;}
                    ;
                    XC2QXB4QczX60Qh_789: ;
                    if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qh_777))) {
                      goto XC2QXB4QceX60Qh_791;}
                    ;
                    XC2QXB4QctX60Qh_790: ;
                    {
                      memSizeX60Qh_782 = ((NI64)IL64(9223372036854775807));}
                    XC2QXB4QceX60Qh_791: ;
                    returnLabelX60Qh_792: ;}}
                void* X60QxX60Qh_783 = alloc_1_sysvq0asl(memSizeX60Qh_782);
                X60Qx_115 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = sizeX60Qh_777, .data_0 = ((NI64*)X60QxX60Qh_783)}
                ;
                if  ((!(X60Qx_115.data_0 == NIM_NIL))) {
                  string_0_sysvq0asl X60QxX60Qh_784 = (string_0_sysvq0asl){
                    .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
                  ;}
                else {
                  X60Qx_115.len_0 = IL64(0);
                  oomHandler_0_sysvq0asl(memSizeX60Qh_782);}
                ;}
              ;
              returnLabelX60Qh_785: ;}}
          returnLabelX60Qh_779: ;}}
      if  ((!(X60Qx_115.data_0 == NIM_NIL))) {
        NI64 X60QxX60Qh_770;
        {
          {
            NI64 X60QxX60Qh_795;
            {
              {
                X60QxX60Qh_795 = size_12.len_0;
                returnLabelX60Qh_799: ;}}
            X60QxX60Qh_770 = ((NI64)(X60QxX60Qh_795 - IL64(1)));
            returnLabelX60Qh_796: ;}}
        {
          NI64 X60QlfX60Qh_771 = IL64(0);
          NI64 X60QiiX60Qh_772 = X60QlfX60Qh_771;
          if  (X60QiiX60Qh_772 <= X60QxX60Qh_770) {
            while  (NIM_TRUE) {
              {
                NI64* X60QiiX60Qh_773;
                {
                  {
                    X60QiiX60Qh_773 = (&size_12.a_0[X60QiiX60Qh_772]);
                    returnLabelX60Qh_803: ;}}
                X60Qx_115.data_0[X60QiiX60Qh_772] = (*X60QiiX60Qh_773);}
              X60QiiX60Qh_772 = ((NI64)(X60QiiX60Qh_772 + IL64(1)));
              if (!(X60QiiX60Qh_772 <= X60QxX60Qh_770)) break;}}
          ;
          X60QiiX60Qh_774: ;}
        XC2QXB4QlxX60Qh_775: ;}
      ;
      returnLabelX60Qh_776: ;}}
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm X60Qx_116 = integers_0_ranycqv8i(rng_40, low_8, high_8, X60Qx_115, dtype_3);
  if  (X60Qx_116.fld_0) {
    result_49.fld_0 = X60Qx_116.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_57 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&X60Qx_116)).fld_1));
        returnLabelX60Qh_805: ;}}
    {
      {
        if  ((!(X60Qx_115.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_807 = IL64(0);
            XC2QXB4QlxX60Qh_808: ;
            NB8 fencedX60Qh_809;
            {
              {
                fencedX60Qh_809 = NIM_FALSE;
                returnLabelX60Qh_812: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_115.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_809);}}
        ;
        returnLabelX60Qh_810: ;}}
    exc_0_sysvq0asl = X60QexitExc_57;
    return result_49;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = asarray_0_bachjlq201((&X60Qx_116.fld_1), backend_17);
  if  (X60QcanRaise_0.fld_0) {
    result_49.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_58 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_815 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_815) {
              NB8 X60QxX60Qh_816 = arcDec_0_sysvq0asl((&(*destX60Qh_815).r_00));
              if  (X60QxX60Qh_816) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_815).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_815);}
              ;}
            ;
            returnLabelX60Qh_817: ;}}
        returnLabelX60Qh_814: ;}}
    {
      {
        eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&X60Qx_116)).fld_1));
        returnLabelX60Qh_819: ;}}
    {
      {
        if  ((!(X60Qx_115.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_821 = IL64(0);
            XC2QXB4QlxX60Qh_822: ;
            NB8 fencedX60Qh_823;
            {
              {
                fencedX60Qh_823 = NIM_FALSE;
                returnLabelX60Qh_826: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_115.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_823);}}
        ;
        returnLabelX60Qh_824: ;}}
    exc_0_sysvq0asl = X60QexitExc_58;
    return result_49;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_22 = (&result_49.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_827 = (*X60Qlhs_22);
    {
      if  (destX60Qh_827) {
        NB8 X60QxX60Qh_828 = arcDec_0_sysvq0asl((&(*destX60Qh_827).r_00));
        if  (X60QxX60Qh_828) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_827).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_827);}
        ;}
      ;
      returnLabelX60Qh_829: ;}}
  (*X60Qlhs_22) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_830 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_830) = NIM_NIL;
      returnLabelX60Qh_831: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_59 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_834 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_834) {
            NB8 X60QxX60Qh_835 = arcDec_0_sysvq0asl((&(*destX60Qh_834).r_00));
            if  (X60QxX60Qh_835) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_834).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_834);}
            ;}
          ;
          returnLabelX60Qh_836: ;}}
      returnLabelX60Qh_833: ;}}
  {
    {
      eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&X60Qx_116)).fld_1));
      returnLabelX60Qh_838: ;}}
  {
    {
      if  ((!(X60Qx_115.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_840 = IL64(0);
          XC2QXB4QlxX60Qh_841: ;
          NB8 fencedX60Qh_842;
          {
            {
              fencedX60Qh_842 = NIM_FALSE;
              returnLabelX60Qh_845: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)X60Qx_115.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_842);}}
      ;
      returnLabelX60Qh_843: ;}}
  exc_0_sysvq0asl = X60QexitExc_59;
  return result_49;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm randint_4_ranycqv8i(X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* rng_41, NI64 low_9, NI64 high_9, NI64 size_13, Backend_0_dis5o5k5u1 backend_18){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_50;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_848 = (&(*(&result_50)).fld_1);
        {
          (*destX60Qh_848) = NIM_NIL;
          returnLabelX60Qh_849: ;}}
      returnLabelX60Qh_847: ;}}
  result_50.fld_0 = IL64(0);
  seq_0_Iotb7mc_alg6wab0a X60Qx_117 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
    .a = {
      size_13}}
  );
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm v_8 = integers_0_ranycqv8i(rng_41, low_9, high_9, X60Qx_117, IL64(4));
  if  (v_8.fld_0) {
    result_50.fld_0 = v_8.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_60 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&v_8)).fld_1));
        returnLabelX60Qh_851: ;}}
    {
      {
        if  ((!(X60Qx_117.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_853 = IL64(0);
            XC2QXB4QlxX60Qh_854: ;
            NB8 fencedX60Qh_855;
            {
              {
                fencedX60Qh_855 = NIM_FALSE;
                returnLabelX60Qh_858: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_117.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_855);}}
        ;
        returnLabelX60Qh_856: ;}}
    exc_0_sysvq0asl = X60QexitExc_60;
    return result_50;}
  ;
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = settled_0_defnmf4di((&v_8.fld_1), backend_18);
  if  (X60QcanRaise_0) {
    result_50.fld_0 = X60QcanRaise_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_61 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&v_8)).fld_1));
        returnLabelX60Qh_860: ;}}
    {
      {
        if  ((!(X60Qx_117.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_862 = IL64(0);
            XC2QXB4QlxX60Qh_863: ;
            NB8 fencedX60Qh_864;
            {
              {
                fencedX60Qh_864 = NIM_FALSE;
                returnLabelX60Qh_867: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_117.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_864);}}
        ;
        returnLabelX60Qh_865: ;}}
    exc_0_sysvq0asl = X60QexitExc_61;
    return result_50;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = asarray_0_bachjlq201((&v_8.fld_1), backend_18);
  if  (X60QcanRaise_1.fld_0) {
    result_50.fld_0 = X60QcanRaise_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_62 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_870 = X60QcanRaise_1.fld_1;
          {
            if  (destX60Qh_870) {
              NB8 X60QxX60Qh_871 = arcDec_0_sysvq0asl((&(*destX60Qh_870).r_00));
              if  (X60QxX60Qh_871) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_870).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_870);}
              ;}
            ;
            returnLabelX60Qh_872: ;}}
        returnLabelX60Qh_869: ;}}
    {
      {
        eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&v_8)).fld_1));
        returnLabelX60Qh_874: ;}}
    {
      {
        if  ((!(X60Qx_117.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_876 = IL64(0);
            XC2QXB4QlxX60Qh_877: ;
            NB8 fencedX60Qh_878;
            {
              {
                fencedX60Qh_878 = NIM_FALSE;
                returnLabelX60Qh_881: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_117.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_878);}}
        ;
        returnLabelX60Qh_879: ;}}
    exc_0_sysvq0asl = X60QexitExc_62;
    return result_50;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_23 = (&result_50.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_882 = (*X60Qlhs_23);
    {
      if  (destX60Qh_882) {
        NB8 X60QxX60Qh_883 = arcDec_0_sysvq0asl((&(*destX60Qh_882).r_00));
        if  (X60QxX60Qh_883) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_882).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_882);}
        ;}
      ;
      returnLabelX60Qh_884: ;}}
  (*X60Qlhs_23) = X60QcanRaise_1.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_885 = (&X60QcanRaise_1.fld_1);
    {
      (*destX60Qh_885) = NIM_NIL;
      returnLabelX60Qh_886: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_63 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_889 = X60QcanRaise_1.fld_1;
        {
          if  (destX60Qh_889) {
            NB8 X60QxX60Qh_890 = arcDec_0_sysvq0asl((&(*destX60Qh_889).r_00));
            if  (X60QxX60Qh_890) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_889).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_889);}
            ;}
          ;
          returnLabelX60Qh_891: ;}}
      returnLabelX60Qh_888: ;}}
  {
    {
      eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&v_8)).fld_1));
      returnLabelX60Qh_893: ;}}
  {
    {
      if  ((!(X60Qx_117.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_895 = IL64(0);
          XC2QXB4QlxX60Qh_896: ;
          NB8 fencedX60Qh_897;
          {
            {
              fencedX60Qh_897 = NIM_FALSE;
              returnLabelX60Qh_900: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)X60Qx_117.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_897);}}
      ;
      returnLabelX60Qh_898: ;}}
  exc_0_sysvq0asl = X60QexitExc_63;
  return result_50;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm randint_5_ranycqv8i(X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* rng_42, NI64 low_10, NI64 high_10, NI64 size_14, DType_0_dtyez3dct1 dtype_4, Backend_0_dis5o5k5u1 backend_19){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_51;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_903 = (&(*(&result_51)).fld_1);
        {
          (*destX60Qh_903) = NIM_NIL;
          returnLabelX60Qh_904: ;}}
      returnLabelX60Qh_902: ;}}
  result_51.fld_0 = IL64(0);
  seq_0_Iotb7mc_alg6wab0a X60Qx_118 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
    .a = {
      size_14}}
  );
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm X60Qx_119 = integers_0_ranycqv8i(rng_42, low_10, high_10, X60Qx_118, dtype_4);
  if  (X60Qx_119.fld_0) {
    result_51.fld_0 = X60Qx_119.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_64 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&X60Qx_119)).fld_1));
        returnLabelX60Qh_906: ;}}
    {
      {
        if  ((!(X60Qx_118.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_908 = IL64(0);
            XC2QXB4QlxX60Qh_909: ;
            NB8 fencedX60Qh_910;
            {
              {
                fencedX60Qh_910 = NIM_FALSE;
                returnLabelX60Qh_913: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_118.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_910);}}
        ;
        returnLabelX60Qh_911: ;}}
    exc_0_sysvq0asl = X60QexitExc_64;
    return result_51;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = asarray_0_bachjlq201((&X60Qx_119.fld_1), backend_19);
  if  (X60QcanRaise_0.fld_0) {
    result_51.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_65 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_916 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_916) {
              NB8 X60QxX60Qh_917 = arcDec_0_sysvq0asl((&(*destX60Qh_916).r_00));
              if  (X60QxX60Qh_917) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_916).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_916);}
              ;}
            ;
            returnLabelX60Qh_918: ;}}
        returnLabelX60Qh_915: ;}}
    {
      {
        eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&X60Qx_119)).fld_1));
        returnLabelX60Qh_920: ;}}
    {
      {
        if  ((!(X60Qx_118.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_922 = IL64(0);
            XC2QXB4QlxX60Qh_923: ;
            NB8 fencedX60Qh_924;
            {
              {
                fencedX60Qh_924 = NIM_FALSE;
                returnLabelX60Qh_927: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_118.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_924);}}
        ;
        returnLabelX60Qh_925: ;}}
    exc_0_sysvq0asl = X60QexitExc_65;
    return result_51;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_24 = (&result_51.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_928 = (*X60Qlhs_24);
    {
      if  (destX60Qh_928) {
        NB8 X60QxX60Qh_929 = arcDec_0_sysvq0asl((&(*destX60Qh_928).r_00));
        if  (X60QxX60Qh_929) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_928).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_928);}
        ;}
      ;
      returnLabelX60Qh_930: ;}}
  (*X60Qlhs_24) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_931 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_931) = NIM_NIL;
      returnLabelX60Qh_932: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_66 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_935 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_935) {
            NB8 X60QxX60Qh_936 = arcDec_0_sysvq0asl((&(*destX60Qh_935).r_00));
            if  (X60QxX60Qh_936) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_935).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_935);}
            ;}
          ;
          returnLabelX60Qh_937: ;}}
      returnLabelX60Qh_934: ;}}
  {
    {
      eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&X60Qx_119)).fld_1));
      returnLabelX60Qh_939: ;}}
  {
    {
      if  ((!(X60Qx_118.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_941 = IL64(0);
          XC2QXB4QlxX60Qh_942: ;
          NB8 fencedX60Qh_943;
          {
            {
              fencedX60Qh_943 = NIM_FALSE;
              returnLabelX60Qh_946: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)X60Qx_118.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_943);}}
      ;
      returnLabelX60Qh_944: ;}}
  exc_0_sysvq0asl = X60QexitExc_66;
  return result_51;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm randint_6_ranycqv8i(X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* rng_43, NI64 high_11, openArray_0_Ij9i6zj_alg6wab0a size_15, Backend_0_dis5o5k5u1 backend_20){
  NB8 LENGC_OVF_ = NIM_FALSE;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_52;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_949 = (&(*(&result_52)).fld_1);
        {
          (*destX60Qh_949) = NIM_NIL;
          returnLabelX60Qh_950: ;}}
      returnLabelX60Qh_948: ;}}
  result_52.fld_0 = IL64(0);
  seq_0_Iotb7mc_alg6wab0a X60Qx_120;
  {
    {
      {
        NI64 sizeX60Qh_960 = size_15.len_0;
        {
          if  ((!(IL64(0) <= sizeX60Qh_960))) {
            panic_0_sysvq0asl((string_0_sysvq0asl){
              .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I18379272799612419387_alg6wab0a)}
            );}
          ;
          {
            {
              if  (sizeX60Qh_960 == IL64(0)) {
                X60Qx_120 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = sizeX60Qh_960, .data_0 = NIM_NIL}
                ;}
              else {
                NI64 memSizeX60Qh_965;
                {
                  {
                    NI64 X60QconstRefTempX60Qh_971;
                    LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qh_960, sizeof(NI64), &X60QconstRefTempX60Qh_971);
                    memSizeX60Qh_965 = X60QconstRefTempX60Qh_971;
                    if  (LENGC_OVF_) {
                      goto XC2QXB4QctX60Qh_973;}
                    ;
                    XC2QXB4QczX60Qh_972: ;
                    if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qh_960))) {
                      goto XC2QXB4QceX60Qh_974;}
                    ;
                    XC2QXB4QctX60Qh_973: ;
                    {
                      memSizeX60Qh_965 = ((NI64)IL64(9223372036854775807));}
                    XC2QXB4QceX60Qh_974: ;
                    returnLabelX60Qh_975: ;}}
                void* X60QxX60Qh_966 = alloc_1_sysvq0asl(memSizeX60Qh_965);
                X60Qx_120 = (seq_0_Iotb7mc_alg6wab0a){
                  .len_0 = sizeX60Qh_960, .data_0 = ((NI64*)X60QxX60Qh_966)}
                ;
                if  ((!(X60Qx_120.data_0 == NIM_NIL))) {
                  string_0_sysvq0asl X60QxX60Qh_967 = (string_0_sysvq0asl){
                    .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
                  ;}
                else {
                  X60Qx_120.len_0 = IL64(0);
                  oomHandler_0_sysvq0asl(memSizeX60Qh_965);}
                ;}
              ;
              returnLabelX60Qh_968: ;}}
          returnLabelX60Qh_962: ;}}
      if  ((!(X60Qx_120.data_0 == NIM_NIL))) {
        NI64 X60QxX60Qh_953;
        {
          {
            NI64 X60QxX60Qh_978;
            {
              {
                X60QxX60Qh_978 = size_15.len_0;
                returnLabelX60Qh_982: ;}}
            X60QxX60Qh_953 = ((NI64)(X60QxX60Qh_978 - IL64(1)));
            returnLabelX60Qh_979: ;}}
        {
          NI64 X60QlfX60Qh_954 = IL64(0);
          NI64 X60QiiX60Qh_955 = X60QlfX60Qh_954;
          if  (X60QiiX60Qh_955 <= X60QxX60Qh_953) {
            while  (NIM_TRUE) {
              {
                NI64* X60QiiX60Qh_956;
                {
                  {
                    X60QiiX60Qh_956 = (&size_15.a_0[X60QiiX60Qh_955]);
                    returnLabelX60Qh_986: ;}}
                X60Qx_120.data_0[X60QiiX60Qh_955] = (*X60QiiX60Qh_956);}
              X60QiiX60Qh_955 = ((NI64)(X60QiiX60Qh_955 + IL64(1)));
              if (!(X60QiiX60Qh_955 <= X60QxX60Qh_953)) break;}}
          ;
          X60QiiX60Qh_957: ;}
        XC2QXB4QlxX60Qh_958: ;}
      ;
      returnLabelX60Qh_959: ;}}
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm v_9 = integers_0_ranycqv8i(rng_43, ((NI64)IL64(0)), high_11, X60Qx_120, IL64(4));
  if  (v_9.fld_0) {
    result_52.fld_0 = v_9.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_67 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&v_9)).fld_1));
        returnLabelX60Qh_988: ;}}
    {
      {
        if  ((!(X60Qx_120.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_990 = IL64(0);
            XC2QXB4QlxX60Qh_991: ;
            NB8 fencedX60Qh_992;
            {
              {
                fencedX60Qh_992 = NIM_FALSE;
                returnLabelX60Qh_995: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_120.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_992);}}
        ;
        returnLabelX60Qh_993: ;}}
    exc_0_sysvq0asl = X60QexitExc_67;
    return result_52;}
  ;
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = settled_0_defnmf4di((&v_9.fld_1), backend_20);
  if  (X60QcanRaise_0) {
    result_52.fld_0 = X60QcanRaise_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_68 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&v_9)).fld_1));
        returnLabelX60Qh_997: ;}}
    {
      {
        if  ((!(X60Qx_120.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_999 = IL64(0);
            XC2QXB4QlxX60Qh_1000: ;
            NB8 fencedX60Qh_1001;
            {
              {
                fencedX60Qh_1001 = NIM_FALSE;
                returnLabelX60Qh_1004: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_120.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_1001);}}
        ;
        returnLabelX60Qh_1002: ;}}
    exc_0_sysvq0asl = X60QexitExc_68;
    return result_52;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = asarray_0_bachjlq201((&v_9.fld_1), backend_20);
  if  (X60QcanRaise_1.fld_0) {
    result_52.fld_0 = X60QcanRaise_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_69 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1007 = X60QcanRaise_1.fld_1;
          {
            if  (destX60Qh_1007) {
              NB8 X60QxX60Qh_1008 = arcDec_0_sysvq0asl((&(*destX60Qh_1007).r_00));
              if  (X60QxX60Qh_1008) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1007).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1007);}
              ;}
            ;
            returnLabelX60Qh_1009: ;}}
        returnLabelX60Qh_1006: ;}}
    {
      {
        eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&v_9)).fld_1));
        returnLabelX60Qh_1011: ;}}
    {
      {
        if  ((!(X60Qx_120.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_1013 = IL64(0);
            XC2QXB4QlxX60Qh_1014: ;
            NB8 fencedX60Qh_1015;
            {
              {
                fencedX60Qh_1015 = NIM_FALSE;
                returnLabelX60Qh_1018: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_120.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_1015);}}
        ;
        returnLabelX60Qh_1016: ;}}
    exc_0_sysvq0asl = X60QexitExc_69;
    return result_52;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_25 = (&result_52.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1019 = (*X60Qlhs_25);
    {
      if  (destX60Qh_1019) {
        NB8 X60QxX60Qh_1020 = arcDec_0_sysvq0asl((&(*destX60Qh_1019).r_00));
        if  (X60QxX60Qh_1020) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1019).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1019);}
        ;}
      ;
      returnLabelX60Qh_1021: ;}}
  (*X60Qlhs_25) = X60QcanRaise_1.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1022 = (&X60QcanRaise_1.fld_1);
    {
      (*destX60Qh_1022) = NIM_NIL;
      returnLabelX60Qh_1023: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_70 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1026 = X60QcanRaise_1.fld_1;
        {
          if  (destX60Qh_1026) {
            NB8 X60QxX60Qh_1027 = arcDec_0_sysvq0asl((&(*destX60Qh_1026).r_00));
            if  (X60QxX60Qh_1027) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1026).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1026);}
            ;}
          ;
          returnLabelX60Qh_1028: ;}}
      returnLabelX60Qh_1025: ;}}
  {
    {
      eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*(&v_9)).fld_1));
      returnLabelX60Qh_1030: ;}}
  {
    {
      if  ((!(X60Qx_120.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_1032 = IL64(0);
          XC2QXB4QlxX60Qh_1033: ;
          NB8 fencedX60Qh_1034;
          {
            {
              fencedX60Qh_1034 = NIM_FALSE;
              returnLabelX60Qh_1037: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)X60Qx_120.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_1034);}}
      ;
      returnLabelX60Qh_1035: ;}}
  exc_0_sysvq0asl = X60QexitExc_70;
  return result_52;}
seq_0_Iotb7mc_alg6wab0a order_0_ranycqv8i(X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* rng_45, NI64 n_2){
  seq_0_Iotb7mc_alg6wab0a result_54;
  eQwasMoved_1_Ia0kll01_alg6wab0a((&result_54));
  result_54 = newSeq_1_Ifq0odo1_bufycwoyy1(n_2);
  NI64 k_8 = IL64(0);
  if  (k_8 < n_2) {
    while  (NIM_TRUE) {
      {
        putQ_8_Ijgx1q61_bufycwoyy1((&result_54), k_8, k_8);
        k_8 = ((NI64)(k_8 + IL64(1)));}
      if (!(k_8 < n_2)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  NI64 i_6 = ((NI64)(n_2 - IL64(1)));
  if  (IL64(1) <= i_6) {
    while  (NIM_TRUE) {
      {
        NI64 j_1 = belowInt_0_ranycqv8i(rng_45, i_6);
        NI64* X60Qx_123 = getQ_8_Ii9b88k_ans73xenm((&result_54), i_6);
        NI64 t_0 = (*X60Qx_123);
        NI64* X60Qx_124 = getQ_8_Ii9b88k_ans73xenm((&result_54), j_1);
        putQ_8_Ijgx1q61_bufycwoyy1((&result_54), i_6, (*X60Qx_124));
        putQ_8_Ijgx1q61_bufycwoyy1((&result_54), j_1, t_0);
        i_6 = ((NI64)(i_6 - IL64(1)));}
      if (!(IL64(1) <= i_6)) break;}}
  ;
  XC2QXB4Qlx_3: ;
  return result_54;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm indexArray_0_ranycqv8i(seq_0_Iotb7mc_alg6wab0a places_0, Backend_0_dis5o5k5u1 backend_22){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_55;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i((&result_55));
  result_55.fld_0 = IL64(0);
  NI64 X60Qx_125 = len_3_I12oavy1_alg6wab0a(places_0);
  seq_0_Iotb7mc_alg6wab0a X60Qx_126 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
    .a = {
      X60Qx_125}}
  );
  Values_0_val65rcmq1 v_10 = emptyValues_0_val65rcmq1(IL64(4), X60Qx_126);
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_127 = toOpenArray_1_I0f1kd4_ans73xenm((&places_0));
  {
    NI64 X60Qii_16 = IL64(0);
    NI64 X60Qii_17 = len_6_I1j98r6_ans73xenm(X60Qx_127);
    if  (X60Qii_16 < X60Qii_17) {
      while  (NIM_TRUE) {
        {
          NI64* X60Qii_18 = getQ_11_I07krrj1X60Qbody_0_ranycqv8i(X60Qx_127, X60Qii_16);
          {
            add_0_I8fahwb_ask5c81m5((&v_10.i_0), (*X60Qii_18));}
          X60Qii_16 = ((NI64)(X60Qii_16 + IL64(1)));}
        X60Qii_17 = len_6_I1j98r6_ans73xenm(X60Qx_127);
        if (!(X60Qii_16 < X60Qii_17)) break;}}
    ;
    X60Qii_19: ;}
  XC2QXB4Qlx_1: ;
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = settled_0_defnmf4di((&v_10), backend_22);
  if  (X60QcanRaise_0) {
    result_55.fld_0 = X60QcanRaise_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_74 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&v_10));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_126);
    exc_0_sysvq0asl = X60QexitExc_74;
    return result_55;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = asarray_0_bachjlq201((&v_10), backend_22);
  if  (X60QcanRaise_1.fld_0) {
    result_55.fld_0 = X60QcanRaise_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_75 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i(X60QcanRaise_1);
    eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&v_10));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_126);
    exc_0_sysvq0asl = X60QexitExc_75;
    return result_55;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_27 = (&result_55.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i((*X60Qlhs_27));
  (*X60Qlhs_27) = X60QcanRaise_1.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i((&X60QcanRaise_1.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_76 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i(X60QcanRaise_1);
  eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&v_10));
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_126);
  exc_0_sysvq0asl = X60QexitExc_76;
  return result_55;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm permutation_0_ranycqv8i(X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* rng_46, NI64 n_3, Backend_0_dis5o5k5u1 backend_23){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_57;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1122 = (&(*(&result_57)).fld_1);
        {
          (*destX60Qh_1122) = NIM_NIL;
          returnLabelX60Qh_1123: ;}}
      returnLabelX60Qh_1121: ;}}
  result_57.fld_0 = IL64(0);
  if  (n_3 < IL64(0)) {
    {
      string_0_sysvq0asl X60Qdc_16;
      {
        {
          nimStrWasMoved((&X60Qdc_16));
          X60Qdc_16 = (string_0_sysvq0asl){
            .bytes_0 = 0ull, .more_0 = NIM_NIL}
          ;
          addInt_0_sysvq0asl((&X60Qdc_16), n_3);
          returnLabelX60Qh_1126: ;}}
      NI64 X60Qx_128 = len_4_sysvq0asl(X60Qdc_16);
      string_0_sysvq0asl X60Qdc_17 = newStringOfCap_0_sysvq0asl(((NI64)(X60Qx_128 + IL64(25))));
      add_2_sysvq0asl((&X60Qdc_17), (string_0_sysvq0asl){
        .bytes_0 = 8461545054897463806ull, .more_0 = (&strlit_0_I5662283399885705083_cpuy20tdr1)}
      );
      add_2_sysvq0asl((&X60Qdc_17), X60Qdc_16);
      add_2_sysvq0asl((&X60Qdc_17), (string_0_sysvq0asl){
        .bytes_0 = 8243102915232669950ull, .more_0 = (&strlit_0_I13062269031966029943_bufycwoyy1)}
      );
      ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qdc_17);
      if  (X60QcanRaise_0) {
        result_57.fld_0 = X60QcanRaise_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_77 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        nimStrDestroy(X60Qdc_17);
        nimStrDestroy(X60Qdc_16);
        exc_0_sysvq0asl = X60QexitExc_77;
        return result_57;}
      ;
      nimStrDestroy(X60Qdc_17);
      nimStrDestroy(X60Qdc_16);}}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_129 = order_0_ranycqv8i(rng_46, n_3);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = indexArray_0_ranycqv8i(X60Qx_129, backend_23);
  if  (X60QcanRaise_1.fld_0) {
    result_57.fld_0 = X60QcanRaise_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_78 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1129 = X60QcanRaise_1.fld_1;
          {
            if  (destX60Qh_1129) {
              NB8 X60QxX60Qh_1130 = arcDec_0_sysvq0asl((&(*destX60Qh_1129).r_00));
              if  (X60QxX60Qh_1130) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1129).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1129);}
              ;}
            ;
            returnLabelX60Qh_1131: ;}}
        returnLabelX60Qh_1128: ;}}
    {
      {
        if  ((!(X60Qx_129.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_1133 = IL64(0);
            XC2QXB4QlxX60Qh_1134: ;
            NB8 fencedX60Qh_1135;
            {
              {
                fencedX60Qh_1135 = NIM_FALSE;
                returnLabelX60Qh_1138: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_129.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_1135);}}
        ;
        returnLabelX60Qh_1136: ;}}
    exc_0_sysvq0asl = X60QexitExc_78;
    return result_57;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_28 = (&result_57.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1139 = (*X60Qlhs_28);
    {
      if  (destX60Qh_1139) {
        NB8 X60QxX60Qh_1140 = arcDec_0_sysvq0asl((&(*destX60Qh_1139).r_00));
        if  (X60QxX60Qh_1140) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1139).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1139);}
        ;}
      ;
      returnLabelX60Qh_1141: ;}}
  (*X60Qlhs_28) = X60QcanRaise_1.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1142 = (&X60QcanRaise_1.fld_1);
    {
      (*destX60Qh_1142) = NIM_NIL;
      returnLabelX60Qh_1143: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_79 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1146 = X60QcanRaise_1.fld_1;
        {
          if  (destX60Qh_1146) {
            NB8 X60QxX60Qh_1147 = arcDec_0_sysvq0asl((&(*destX60Qh_1146).r_00));
            if  (X60QxX60Qh_1147) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1146).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1146);}
            ;}
          ;
          returnLabelX60Qh_1148: ;}}
      returnLabelX60Qh_1145: ;}}
  {
    {
      if  ((!(X60Qx_129.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_1150 = IL64(0);
          XC2QXB4QlxX60Qh_1151: ;
          NB8 fencedX60Qh_1152;
          {
            {
              fencedX60Qh_1152 = NIM_FALSE;
              returnLabelX60Qh_1155: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)X60Qx_129.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_1152);}}
      ;
      returnLabelX60Qh_1153: ;}}
  exc_0_sysvq0asl = X60QexitExc_79;
  return result_57;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm permutation_1_ranycqv8i(X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* rng_47, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_58;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1158 = (&(*(&result_58)).fld_1);
        {
          (*destX60Qh_1158) = NIM_NIL;
          returnLabelX60Qh_1159: ;}}
      returnLabelX60Qh_1157: ;}}
  result_58.fld_0 = IL64(0);
  seq_0_Iotb7mc_alg6wab0a s_13 = shape_0_bachjlq201(x_0);
  NI64 X60Qx_130;
  {
    {
      X60Qx_130 = s_13.len_0;
      returnLabelX60Qh_1162: ;}}
  if  (X60Qx_130 == IL64(0)) {
    {
      ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1((string_0_sysvq0asl){
        .bytes_0 = 8461545054897463806ull, .more_0 = (&strlit_0_I9635382188367122187_ranycqv8i)}
      );
      if  (X60QcanRaise_0) {
        result_58.fld_0 = X60QcanRaise_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_80 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            if  ((!(s_13.data_0 == NIM_NIL))) {
              {
                NI64 iX60Qh_1164 = IL64(0);
                XC2QXB4QlxX60Qh_1165: ;
                NB8 fencedX60Qh_1166;
                {
                  {
                    fencedX60Qh_1166 = NIM_FALSE;
                    returnLabelX60Qh_1169: ;}}
                dealloc_1_sysvq0asl(((void*)((void*)s_13.data_0)));
                seqFenceExit_0_sysvq0asl(fencedX60Qh_1166);}}
            ;
            returnLabelX60Qh_1167: ;}}
        exc_0_sysvq0asl = X60QexitExc_80;
        return result_58;}
      ;}}
  ;
  NI64* X60Qx_131;
  {
    {
      X60Qx_131 = (&(*(&s_13)).data_0[IL64(0)]);
      returnLabelX60Qh_1173: ;}}
  seq_0_Iotb7mc_alg6wab0a X60Qx_132 = order_0_ranycqv8i(rng_47, (*X60Qx_131));
  Backend_0_dis5o5k5u1 X60Qx_133 = backend_1_bachjlq201(x_0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_134 = indexArray_0_ranycqv8i(X60Qx_132, X60Qx_133);
  if  (X60Qx_134.fld_0) {
    result_58.fld_0 = X60Qx_134.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_81 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1176 = X60Qx_134.fld_1;
          {
            if  (destX60Qh_1176) {
              NB8 X60QxX60Qh_1177 = arcDec_0_sysvq0asl((&(*destX60Qh_1176).r_00));
              if  (X60QxX60Qh_1177) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1176).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1176);}
              ;}
            ;
            returnLabelX60Qh_1178: ;}}
        returnLabelX60Qh_1175: ;}}
    {
      {
        if  ((!(X60Qx_132.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_1180 = IL64(0);
            XC2QXB4QlxX60Qh_1181: ;
            NB8 fencedX60Qh_1182;
            {
              {
                fencedX60Qh_1182 = NIM_FALSE;
                returnLabelX60Qh_1185: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_132.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_1182);}}
        ;
        returnLabelX60Qh_1183: ;}}
    {
      {
        if  ((!(s_13.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_1187 = IL64(0);
            XC2QXB4QlxX60Qh_1188: ;
            NB8 fencedX60Qh_1189;
            {
              {
                fencedX60Qh_1189 = NIM_FALSE;
                returnLabelX60Qh_1192: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)s_13.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_1189);}}
        ;
        returnLabelX60Qh_1190: ;}}
    exc_0_sysvq0asl = X60QexitExc_81;
    return result_58;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_1 = take_0_bachjlq201(x_0, X60Qx_134.fld_1, IL64(0));
  if  (X60QcanRaise_1.fld_0) {
    result_58.fld_0 = X60QcanRaise_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_82 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1195 = X60QcanRaise_1.fld_1;
          {
            if  (destX60Qh_1195) {
              NB8 X60QxX60Qh_1196 = arcDec_0_sysvq0asl((&(*destX60Qh_1195).r_00));
              if  (X60QxX60Qh_1196) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1195).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1195);}
              ;}
            ;
            returnLabelX60Qh_1197: ;}}
        returnLabelX60Qh_1194: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1200 = X60Qx_134.fld_1;
          {
            if  (destX60Qh_1200) {
              NB8 X60QxX60Qh_1201 = arcDec_0_sysvq0asl((&(*destX60Qh_1200).r_00));
              if  (X60QxX60Qh_1201) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1200).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1200);}
              ;}
            ;
            returnLabelX60Qh_1202: ;}}
        returnLabelX60Qh_1199: ;}}
    {
      {
        if  ((!(X60Qx_132.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_1204 = IL64(0);
            XC2QXB4QlxX60Qh_1205: ;
            NB8 fencedX60Qh_1206;
            {
              {
                fencedX60Qh_1206 = NIM_FALSE;
                returnLabelX60Qh_1209: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_132.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_1206);}}
        ;
        returnLabelX60Qh_1207: ;}}
    {
      {
        if  ((!(s_13.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_1211 = IL64(0);
            XC2QXB4QlxX60Qh_1212: ;
            NB8 fencedX60Qh_1213;
            {
              {
                fencedX60Qh_1213 = NIM_FALSE;
                returnLabelX60Qh_1216: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)s_13.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_1213);}}
        ;
        returnLabelX60Qh_1214: ;}}
    exc_0_sysvq0asl = X60QexitExc_82;
    return result_58;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_29 = (&result_58.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1217 = (*X60Qlhs_29);
    {
      if  (destX60Qh_1217) {
        NB8 X60QxX60Qh_1218 = arcDec_0_sysvq0asl((&(*destX60Qh_1217).r_00));
        if  (X60QxX60Qh_1218) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1217).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1217);}
        ;}
      ;
      returnLabelX60Qh_1219: ;}}
  (*X60Qlhs_29) = X60QcanRaise_1.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1220 = (&X60QcanRaise_1.fld_1);
    {
      (*destX60Qh_1220) = NIM_NIL;
      returnLabelX60Qh_1221: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_83 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1224 = X60QcanRaise_1.fld_1;
        {
          if  (destX60Qh_1224) {
            NB8 X60QxX60Qh_1225 = arcDec_0_sysvq0asl((&(*destX60Qh_1224).r_00));
            if  (X60QxX60Qh_1225) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1224).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1224);}
            ;}
          ;
          returnLabelX60Qh_1226: ;}}
      returnLabelX60Qh_1223: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1229 = X60Qx_134.fld_1;
        {
          if  (destX60Qh_1229) {
            NB8 X60QxX60Qh_1230 = arcDec_0_sysvq0asl((&(*destX60Qh_1229).r_00));
            if  (X60QxX60Qh_1230) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1229).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1229);}
            ;}
          ;
          returnLabelX60Qh_1231: ;}}
      returnLabelX60Qh_1228: ;}}
  {
    {
      if  ((!(X60Qx_132.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_1233 = IL64(0);
          XC2QXB4QlxX60Qh_1234: ;
          NB8 fencedX60Qh_1235;
          {
            {
              fencedX60Qh_1235 = NIM_FALSE;
              returnLabelX60Qh_1238: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)X60Qx_132.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_1235);}}
      ;
      returnLabelX60Qh_1236: ;}}
  {
    {
      if  ((!(s_13.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_1240 = IL64(0);
          XC2QXB4QlxX60Qh_1241: ;
          NB8 fencedX60Qh_1242;
          {
            {
              fencedX60Qh_1242 = NIM_FALSE;
              returnLabelX60Qh_1245: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)s_13.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_1242);}}
      ;
      returnLabelX60Qh_1243: ;}}
  exc_0_sysvq0asl = X60QexitExc_83;
  return result_58;}
ErrorCode_0_sysvq0asl shuffle_0_ranycqv8i(X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* rng_48, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_1){
  seq_0_Iotb7mc_alg6wab0a s_14 = shape_0_bachjlq201(x_1);
  NI64 X60Qx_135;
  {
    {
      X60Qx_135 = s_14.len_0;
      returnLabelX60Qh_1248: ;}}
  if  (X60Qx_135 == IL64(0)) {
    {
      ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1((string_0_sysvq0asl){
        .bytes_0 = 7378714130961687038ull, .more_0 = (&strlit_0_I10502163895743341876_ranycqv8i)}
      );
      if  (X60QcanRaise_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_84 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            if  ((!(s_14.data_0 == NIM_NIL))) {
              {
                NI64 iX60Qh_1250 = IL64(0);
                XC2QXB4QlxX60Qh_1251: ;
                NB8 fencedX60Qh_1252;
                {
                  {
                    fencedX60Qh_1252 = NIM_FALSE;
                    returnLabelX60Qh_1255: ;}}
                dealloc_1_sysvq0asl(((void*)((void*)s_14.data_0)));
                seqFenceExit_0_sysvq0asl(fencedX60Qh_1252);}}
            ;
            returnLabelX60Qh_1253: ;}}
        exc_0_sysvq0asl = X60QexitExc_84;
        return X60QcanRaise_0;}
      ;}}
  ;
  Backend_0_dis5o5k5u1 X60Qx_136 = backend_1_bachjlq201(x_1);
  NB8 X60Qx_137 = has_0_bachjlq201(X60Qx_136, IL64(1));
  if  ((!X60Qx_137)) {
    {
      Backend_0_dis5o5k5u1 X60Qx_138 = backend_1_bachjlq201(x_1);
      string_0_sysvq0asl X60Qdc_18 = name_0_bachjlq201(X60Qx_138);
      NI64 X60Qx_139 = len_4_sysvq0asl(X60Qdc_18);
      string_0_sysvq0asl X60Qdc_19 = newStringOfCap_0_sysvq0asl(((NI64)(X60Qx_139 + IL64(52))));
      add_2_sysvq0asl((&X60Qdc_19), (string_0_sysvq0asl){
        .bytes_0 = 7308328885557949438ull, .more_0 = (&strlit_0_I7709824859394004137_ranycqv8i)}
      );
      add_2_sysvq0asl((&X60Qdc_19), X60Qdc_18);
      add_2_sysvq0asl((&X60Qdc_19), (string_0_sysvq0asl){
        .bytes_0 = 8390045716468801790ull, .more_0 = (&strlit_0_I16796022141919860127_ranycqv8i)}
      );
      ErrorCode_0_sysvq0asl X60QcanRaise_1 = fail_0_faignbvsy1(X60Qdc_19);
      if  (X60QcanRaise_1) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_85 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        nimStrDestroy(X60Qdc_19);
        nimStrDestroy(X60Qdc_18);
        {
          {
            if  ((!(s_14.data_0 == NIM_NIL))) {
              {
                NI64 iX60Qh_1257 = IL64(0);
                XC2QXB4QlxX60Qh_1258: ;
                NB8 fencedX60Qh_1259;
                {
                  {
                    fencedX60Qh_1259 = NIM_FALSE;
                    returnLabelX60Qh_1262: ;}}
                dealloc_1_sysvq0asl(((void*)((void*)s_14.data_0)));
                seqFenceExit_0_sysvq0asl(fencedX60Qh_1259);}}
            ;
            returnLabelX60Qh_1260: ;}}
        exc_0_sysvq0asl = X60QexitExc_85;
        return X60QcanRaise_1;}
      ;
      nimStrDestroy(X60Qdc_19);
      nimStrDestroy(X60Qdc_18);}}
  ;
  NI64* X60Qx_140;
  {
    {
      X60Qx_140 = (&(*(&s_14)).data_0[IL64(0)]);
      returnLabelX60Qh_1266: ;}}
  seq_0_Iotb7mc_alg6wab0a X60Qx_141 = order_0_ranycqv8i(rng_48, (*X60Qx_140));
  Backend_0_dis5o5k5u1 X60Qx_142 = backend_1_bachjlq201(x_1);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_143 = indexArray_0_ranycqv8i(X60Qx_141, X60Qx_142);
  if  (X60Qx_143.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_86 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1269 = X60Qx_143.fld_1;
          {
            if  (destX60Qh_1269) {
              NB8 X60QxX60Qh_1270 = arcDec_0_sysvq0asl((&(*destX60Qh_1269).r_00));
              if  (X60QxX60Qh_1270) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1269).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1269);}
              ;}
            ;
            returnLabelX60Qh_1271: ;}}
        returnLabelX60Qh_1268: ;}}
    {
      {
        if  ((!(X60Qx_141.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_1273 = IL64(0);
            XC2QXB4QlxX60Qh_1274: ;
            NB8 fencedX60Qh_1275;
            {
              {
                fencedX60Qh_1275 = NIM_FALSE;
                returnLabelX60Qh_1278: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_141.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_1275);}}
        ;
        returnLabelX60Qh_1276: ;}}
    {
      {
        if  ((!(s_14.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_1280 = IL64(0);
            XC2QXB4QlxX60Qh_1281: ;
            NB8 fencedX60Qh_1282;
            {
              {
                fencedX60Qh_1282 = NIM_FALSE;
                returnLabelX60Qh_1285: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)s_14.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_1282);}}
        ;
        returnLabelX60Qh_1283: ;}}
    exc_0_sysvq0asl = X60QexitExc_86;
    return X60Qx_143.fld_0;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_144 = take_0_bachjlq201(x_1, X60Qx_143.fld_1, IL64(0));
  if  (X60Qx_144.fld_0) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_87 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1288 = X60Qx_144.fld_1;
          {
            if  (destX60Qh_1288) {
              NB8 X60QxX60Qh_1289 = arcDec_0_sysvq0asl((&(*destX60Qh_1288).r_00));
              if  (X60QxX60Qh_1289) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1288).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1288);}
              ;}
            ;
            returnLabelX60Qh_1290: ;}}
        returnLabelX60Qh_1287: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1293 = X60Qx_143.fld_1;
          {
            if  (destX60Qh_1293) {
              NB8 X60QxX60Qh_1294 = arcDec_0_sysvq0asl((&(*destX60Qh_1293).r_00));
              if  (X60QxX60Qh_1294) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1293).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1293);}
              ;}
            ;
            returnLabelX60Qh_1295: ;}}
        returnLabelX60Qh_1292: ;}}
    {
      {
        if  ((!(X60Qx_141.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_1297 = IL64(0);
            XC2QXB4QlxX60Qh_1298: ;
            NB8 fencedX60Qh_1299;
            {
              {
                fencedX60Qh_1299 = NIM_FALSE;
                returnLabelX60Qh_1302: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_141.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_1299);}}
        ;
        returnLabelX60Qh_1300: ;}}
    {
      {
        if  ((!(s_14.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_1304 = IL64(0);
            XC2QXB4QlxX60Qh_1305: ;
            NB8 fencedX60Qh_1306;
            {
              {
                fencedX60Qh_1306 = NIM_FALSE;
                returnLabelX60Qh_1309: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)s_14.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_1306);}}
        ;
        returnLabelX60Qh_1307: ;}}
    exc_0_sysvq0asl = X60QexitExc_87;
    return X60Qx_144.fld_0;}
  ;
  ErrorCode_0_sysvq0asl X60QcanRaise_2 = write_0_bachjlq201(x_1, X60Qx_144.fld_1);
  if  (X60QcanRaise_2) {
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_88 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1312 = X60Qx_144.fld_1;
          {
            if  (destX60Qh_1312) {
              NB8 X60QxX60Qh_1313 = arcDec_0_sysvq0asl((&(*destX60Qh_1312).r_00));
              if  (X60QxX60Qh_1313) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1312).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1312);}
              ;}
            ;
            returnLabelX60Qh_1314: ;}}
        returnLabelX60Qh_1311: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1317 = X60Qx_143.fld_1;
          {
            if  (destX60Qh_1317) {
              NB8 X60QxX60Qh_1318 = arcDec_0_sysvq0asl((&(*destX60Qh_1317).r_00));
              if  (X60QxX60Qh_1318) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1317).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1317);}
              ;}
            ;
            returnLabelX60Qh_1319: ;}}
        returnLabelX60Qh_1316: ;}}
    {
      {
        if  ((!(X60Qx_141.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_1321 = IL64(0);
            XC2QXB4QlxX60Qh_1322: ;
            NB8 fencedX60Qh_1323;
            {
              {
                fencedX60Qh_1323 = NIM_FALSE;
                returnLabelX60Qh_1326: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_141.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_1323);}}
        ;
        returnLabelX60Qh_1324: ;}}
    {
      {
        if  ((!(s_14.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_1328 = IL64(0);
            XC2QXB4QlxX60Qh_1329: ;
            NB8 fencedX60Qh_1330;
            {
              {
                fencedX60Qh_1330 = NIM_FALSE;
                returnLabelX60Qh_1333: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)s_14.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_1330);}}
        ;
        returnLabelX60Qh_1331: ;}}
    exc_0_sysvq0asl = X60QexitExc_88;
    return X60QcanRaise_2;}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_89 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1336 = X60Qx_144.fld_1;
        {
          if  (destX60Qh_1336) {
            NB8 X60QxX60Qh_1337 = arcDec_0_sysvq0asl((&(*destX60Qh_1336).r_00));
            if  (X60QxX60Qh_1337) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1336).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1336);}
            ;}
          ;
          returnLabelX60Qh_1338: ;}}
      returnLabelX60Qh_1335: ;}}
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1341 = X60Qx_143.fld_1;
        {
          if  (destX60Qh_1341) {
            NB8 X60QxX60Qh_1342 = arcDec_0_sysvq0asl((&(*destX60Qh_1341).r_00));
            if  (X60QxX60Qh_1342) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1341).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1341);}
            ;}
          ;
          returnLabelX60Qh_1343: ;}}
      returnLabelX60Qh_1340: ;}}
  {
    {
      if  ((!(X60Qx_141.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_1345 = IL64(0);
          XC2QXB4QlxX60Qh_1346: ;
          NB8 fencedX60Qh_1347;
          {
            {
              fencedX60Qh_1347 = NIM_FALSE;
              returnLabelX60Qh_1350: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)X60Qx_141.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_1347);}}
      ;
      returnLabelX60Qh_1348: ;}}
  {
    {
      if  ((!(s_14.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_1352 = IL64(0);
          XC2QXB4QlxX60Qh_1353: ;
          NB8 fencedX60Qh_1354;
          {
            {
              fencedX60Qh_1354 = NIM_FALSE;
              returnLabelX60Qh_1357: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)s_14.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_1354);}}
      ;
      returnLabelX60Qh_1355: ;}}
  exc_0_sysvq0asl = X60QexitExc_89;
  return IL64(0);}
seq_0_Izimvvd1_ans73xenm runningTotal_0_ranycqv8i(seq_0_Izimvvd1_ans73xenm p_2){
  seq_0_Izimvvd1_ans73xenm result_59;
  eQwasMoved_1_Iu8y1ro1_ans73xenm((&result_59));
  NI64 X60Qx_145 = len_3_I9o6asf_ans73xenm(p_2);
  result_59 = newSeq_1_I8d2i0y1X60Qbody_0_ranycqv8i(X60Qx_145);
  NF64 total_0 = 0.0;
  NI64 k_9 = IL64(0);
  NI64 X60Qx_146 = len_3_I9o6asf_ans73xenm(p_2);
  if  (k_9 < X60Qx_146) {
    while  (NIM_TRUE) {
      {
        NF64* X60Qx_147 = getQ_8_IcpmxdmX60Qbody_0_ranycqv8i((&p_2), k_9);
        total_0 = ((NF64)(total_0 + (*X60Qx_147)));
        putQ_8_I2kr6wk1_con0ljxz8((&result_59), k_9, total_0);
        k_9 = ((NI64)(k_9 + IL64(1)));}
      X60Qx_146 = len_3_I9o6asf_ans73xenm(p_2);
      if (!(k_9 < X60Qx_146)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  k_9 = IL64(0);
  NI64 X60Qx_148 = len_3_I9o6asf_ans73xenm(p_2);
  if  (k_9 < X60Qx_148) {
    while  (NIM_TRUE) {
      {
        NF64* X60Qx_149 = getQ_8_Icpmxdm_ans73xenm((&result_59), k_9);
        putQ_8_I2kr6wk1_con0ljxz8((&result_59), k_9, ((NF64)((*X60Qx_149) / total_0)));
        k_9 = ((NI64)(k_9 + IL64(1)));}
      X60Qx_148 = len_3_I9o6asf_ans73xenm(p_2);
      if (!(k_9 < X60Qx_148)) break;}}
  ;
  XC2QXB4Qlx_3: ;
  return result_59;}
NI64 placeIn_0_ranycqv8i(seq_0_Izimvvd1_ans73xenm cdf_0, NF64 x_2){
  NI64 result_61;
  NI64 lo_0 = IL64(0);
  NI64 hi_0;
  {
    {
      hi_0 = cdf_0.len_0;
      returnLabelX60Qh_1360: ;}}
  if  (lo_0 < hi_0) {
    while  (NIM_TRUE) {
      {
        NI64 mid_0 = ((NI64)(((NI64)(lo_0 + hi_0)) / IL64(2)));
        NF64* X60Qx_150;
        {
          {
            if  ((!(mid_0 < (*(&cdf_0)).len_0))) {
              panic_0_sysvq0asl((string_0_sysvq0asl){
                .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
              );}
            ;
            if  ((!(IL64(0) <= mid_0))) {
              panic_0_sysvq0asl((string_0_sysvq0asl){
                .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
              );}
            ;
            {
              {
                X60Qx_150 = (&(*(&(*(&cdf_0)))).data_0[mid_0]);
                returnLabelX60Qh_1368: ;}}
            returnLabelX60Qh_1364: ;}}
        if  ((*X60Qx_150) <= x_2) {
          {
            lo_0 = ((NI64)(mid_0 + IL64(1)));}}
        else {
          {
            hi_0 = mid_0;}}
        ;}
      if (!(lo_0 < hi_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  result_61 = lo_0;
  return result_61;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49zimvvd1_fou1hvkhq checked_0_ranycqv8i(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* p_3, NI64 population_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49zimvvd1_fou1hvkhq result_62;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49zimvvd1_0_ranycqv8i((&result_62));
  result_62.fld_0 = IL64(0);
  seq_0_Iotb7mc_alg6wab0a X60Qx_151 = shape_0_bachjlq201(p_3);
  NI64 X60Qx_152 = len_3_I12oavy1_alg6wab0a(X60Qx_151);
  if  ((!(X60Qx_152 == IL64(1)))) {
    {
      ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1((string_0_sysvq0asl){
        .bytes_0 = 4207878731339424766ull, .more_0 = (&strlit_0_I5610750931921815993_ranycqv8i)}
      );
      if  (X60QcanRaise_0) {
        result_62.fld_0 = X60QcanRaise_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_90 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_151);
        exc_0_sysvq0asl = X60QexitExc_90;
        return result_62;}
      ;}}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_153 = shape_0_bachjlq201(p_3);
  NI64* X60Qx_154 = getQ_8_Ii9b88k_ans73xenm((&X60Qx_153), IL64(0));
  if  ((!((*X60Qx_154) == population_0))) {
    {
      seq_0_Iotb7mc_alg6wab0a X60Qx_155 = shape_0_bachjlq201(p_3);
      NI64* X60Qx_156 = getQ_8_Ii9b88k_ans73xenm((&X60Qx_155), IL64(0));
      string_0_sysvq0asl X60Qdc_20 = dollarQ_6_Iubkifn_braz3ue8c((*X60Qx_156));
      string_0_sysvq0asl X60Qdc_21 = dollarQ_6_Iubkifn_braz3ue8c(population_0);
      NI64 X60Qx_157 = len_4_sysvq0asl(X60Qdc_20);
      NI64 X60Qx_158 = len_4_sysvq0asl(X60Qdc_21);
      string_0_sysvq0asl X60Qdc_22 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qx_157 + X60Qx_158)) + IL64(42))));
      add_2_sysvq0asl((&X60Qdc_22), (string_0_sysvq0asl){
        .bytes_0 = 4207878731339424766ull, .more_0 = (&strlit_0_I3738826220522838900_ranycqv8i)}
      );
      add_2_sysvq0asl((&X60Qdc_22), X60Qdc_20);
      add_2_sysvq0asl((&X60Qdc_22), (string_0_sysvq0asl){
        .bytes_0 = 8243102915232669950ull, .more_0 = (&strlit_0_I1184648170512133088_ranycqv8i)}
      );
      add_2_sysvq0asl((&X60Qdc_22), X60Qdc_21);
      add_2_sysvq0asl((&X60Qdc_22), (string_0_sysvq0asl){
        .bytes_0 = 8027775326747894014ull, .more_0 = (&strlit_0_I1353882733178113669_ranycqv8i)}
      );
      ErrorCode_0_sysvq0asl X60QcanRaise_1 = fail_0_faignbvsy1(X60Qdc_22);
      if  (X60QcanRaise_1) {
        result_62.fld_0 = X60QcanRaise_1;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_91 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        nimStrDestroy(X60Qdc_22);
        nimStrDestroy(X60Qdc_21);
        nimStrDestroy(X60Qdc_20);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_155);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_153);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_151);
        exc_0_sysvq0asl = X60QexitExc_91;
        return result_62;}
      ;
      nimStrDestroy(X60Qdc_22);
      nimStrDestroy(X60Qdc_21);
      nimStrDestroy(X60Qdc_20);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_155);}}
  ;
  DType_0_dtyez3dct1 X60Qx_159 = dtype_0_bachjlq201(p_3);
  NB8 X60Qx_160 = isRealFloat_0_dtyez3dct1(X60Qx_159);
  if  ((!X60Qx_160)) {
    {
      DType_0_dtyez3dct1 X60Qx_161 = dtype_0_bachjlq201(p_3);
      string_0_sysvq0asl X60Qx_162 = name_0_dtyez3dct1(X60Qx_161);
      string_0_sysvq0asl X60Qx_163 = ampQ_3_sysvq0asl((string_0_sysvq0asl){
        .bytes_0 = 4207878731339424766ull, .more_0 = (&strlit_0_I15100922345616599206_ranycqv8i)}
      , X60Qx_162);
      ErrorCode_0_sysvq0asl X60QcanRaise_2 = fail_0_faignbvsy1(X60Qx_163);
      if  (X60QcanRaise_2) {
        result_62.fld_0 = X60QcanRaise_2;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_92 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        nimStrDestroy(X60Qx_163);
        nimStrDestroy(X60Qx_162);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_153);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_151);
        exc_0_sysvq0asl = X60QexitExc_92;
        return result_62;}
      ;
      nimStrDestroy(X60Qx_163);
      nimStrDestroy(X60Qx_162);}}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm X60Qx_164 = values_1_bachjlq201(p_3);
  if  (X60Qx_164.fld_0) {
    result_62.fld_0 = X60Qx_164.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_93 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_ranycqv8i((&X60Qx_164));
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_153);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_151);
    exc_0_sysvq0asl = X60QexitExc_93;
    return result_62;}
  ;
  seq_0_Izimvvd1_ans73xenm* X60Qlhs_30 = (&result_62.fld_1);
  eQdestroy_1_Ittbaxj1_ans73xenm((*X60Qlhs_30));
  (*X60Qlhs_30) = X60Qx_164.fld_1.f_0;
  eQwasMoved_1_Iu8y1ro1_ans73xenm((&X60Qx_164.fld_1.f_0));
  NF64 sum_0 = 0.0;
  NF64 carry_0 = 0.0;
  openArray_0_I8jqt5c1_ask5c81m5 X60Qx_165 = toOpenArray_1_I4quhor1_ask8eew22((&result_62.fld_1));
  {
    NI64 X60Qii_20 = IL64(0);
    NI64 X60Qii_21 = len_6_Ikw51oq1_ask5c81m5(X60Qx_165);
    if  (X60Qii_20 < X60Qii_21) {
      while  (NIM_TRUE) {
        {
          NF64* X60Qii_22 = getQ_11_In0lw1jX60Qbody_0_ranycqv8i(X60Qx_165, X60Qii_20);
          {
            if  ((!((*X60Qii_22) == (*X60Qii_22)))) {
              {
                ErrorCode_0_sysvq0asl X60QcanRaise_3 = fail_0_faignbvsy1((string_0_sysvq0asl){
                  .bytes_0 = 4207878731339424766ull, .more_0 = (&strlit_0_I18031592629966011020_ranycqv8i)}
                );
                if  (X60QcanRaise_3) {
                  result_62.fld_0 = X60QcanRaise_3;
                  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_94 = exc_0_sysvq0asl;
                  exc_0_sysvq0asl = NIM_NIL;
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_ranycqv8i((&X60Qx_164));
                  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_153);
                  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_151);
                  exc_0_sysvq0asl = X60QexitExc_94;
                  return result_62;}
                ;}}
            ;
            if  ((*X60Qii_22) < 0.0) {
              {
                ErrorCode_0_sysvq0asl X60QcanRaise_4 = fail_0_faignbvsy1((string_0_sysvq0asl){
                  .bytes_0 = 4207878731339424766ull, .more_0 = (&strlit_0_I12174191620856602813_ranycqv8i)}
                );
                if  (X60QcanRaise_4) {
                  result_62.fld_0 = X60QcanRaise_4;
                  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_95 = exc_0_sysvq0asl;
                  exc_0_sysvq0asl = NIM_NIL;
                  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_ranycqv8i((&X60Qx_164));
                  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_153);
                  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_151);
                  exc_0_sysvq0asl = X60QexitExc_95;
                  return result_62;}
                ;}}
            ;
            NF64 X60Qii_24 = ((NF64)((*X60Qii_22) - carry_0));
            NF64 X60Qii_25 = ((NF64)(sum_0 + X60Qii_24));
            carry_0 = ((NF64)(((NF64)(X60Qii_25 - sum_0)) - X60Qii_24));
            sum_0 = X60Qii_25;}
          X60Qii_20 = ((NI64)(X60Qii_20 + IL64(1)));}
        X60Qii_21 = len_6_Ikw51oq1_ask5c81m5(X60Qx_165);
        if (!(X60Qii_20 < X60Qii_21)) break;}}
    ;
    X60Qii_23: ;}
  XC2QXB4Qlx_1: ;
  NF64 X60Qx_166 = abs_1_sysvq0asl(((NF64)(sum_0 - 1.0)));
  if  (1.4901161193847656e-8 < X60Qx_166) {
    {
      ErrorCode_0_sysvq0asl X60QcanRaise_5 = fail_0_faignbvsy1((string_0_sysvq0asl){
        .bytes_0 = 4207878731339424766ull, .more_0 = (&strlit_0_I16296366044798277207_ranycqv8i)}
      );
      if  (X60QcanRaise_5) {
        result_62.fld_0 = X60QcanRaise_5;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_96 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_ranycqv8i((&X60Qx_164));
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_153);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_151);
        exc_0_sysvq0asl = X60QexitExc_96;
        return result_62;}
      ;}}
  ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_97 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_ranycqv8i((&X60Qx_164));
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_153);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_151);
  exc_0_sysvq0asl = X60QexitExc_97;
  return result_62;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 chosen_0_ranycqv8i(X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* rng_49, NI64 population_1, NI64 wanted_0, NB8 replace_0, seq_0_Izimvvd1_ans73xenm p_4, NB8 withP_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 result_64;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_ranycqv8i((&result_64));
  result_64.fld_0 = IL64(0);
  if  ((!(population_1 <= IL64(0)))) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qcz_3: ;
  if  (wanted_0 == IL64(0)) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qct_1: ;
  {
    ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1((string_0_sysvq0asl){
      .bytes_0 = 4207878731339424766ull, .more_0 = (&strlit_0_I15148604776594857537_ranycqv8i)}
    );
    if  (X60QcanRaise_0) {
      result_64.fld_0 = X60QcanRaise_0;
      return result_64;}
    ;}
  XC2QXB4Qce_2: ;
  seq_0_Iotb7mc_alg6wab0a* X60Qlhs_31 = (&result_64.fld_1);
  eQdestroy_1_Iez2nr5_alg6wab0a((*X60Qlhs_31));
  seq_0_Iotb7mc_alg6wab0a X60Qxc_5 = newSeqUninit_0_I7whkjh1X60Qbody_0_ranycqv8i(IL64(0));
  (*X60Qlhs_31) = X60Qxc_5;
  if  (replace_0) {
    {
      if  (withP_0) {
        {
          seq_0_Izimvvd1_ans73xenm cdf_1 = runningTotal_0_ranycqv8i(p_4);
          NI64 k_10 = IL64(0);
          if  (k_10 < wanted_0) {
            while  (NIM_TRUE) {
              {
                NF64 X60Qx_167 = nextFloat_0_ranycqv8i(rng_49);
                NI64 X60Qx_168 = placeIn_0_ranycqv8i(cdf_1, X60Qx_167);
                add_0_I8fahwb_ask5c81m5((&result_64.fld_1), X60Qx_168);
                k_10 = ((NI64)(k_10 + IL64(1)));}
              if (!(k_10 < wanted_0)) break;}}
          ;
          XC2QXB4Qlx_4: ;
          eQdestroy_1_Ittbaxj1_ans73xenm(cdf_1);}}
      else {
        {
          NI64 k_11 = IL64(0);
          if  (k_11 < wanted_0) {
            while  (NIM_TRUE) {
              {
                NU64 X60Qx_169 = below64_0_ranycqv8i(rng_49, ((NU64)((NI64)(population_1 - IL64(1)))));
                add_0_I8fahwb_ask5c81m5((&result_64.fld_1), ((NI64)X60Qx_169));
                k_11 = ((NI64)(k_11 + IL64(1)));}
              if (!(k_11 < wanted_0)) break;}}
          ;
          XC2QXB4Qlx_6: ;}}
      ;}}
  else {
    {
      if  (population_1 < wanted_0) {
        {
          string_0_sysvq0asl X60Qdc_23 = dollarQ_6_Iubkifn_braz3ue8c(wanted_0);
          string_0_sysvq0asl X60Qdc_24 = dollarQ_6_Iubkifn_braz3ue8c(population_1);
          NI64 X60Qx_170 = len_4_sysvq0asl(X60Qdc_23);
          NI64 X60Qx_171 = len_4_sysvq0asl(X60Qdc_24);
          string_0_sysvq0asl X60Qdc_25 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qx_170 + X60Qx_171)) + IL64(30))));
          add_2_sysvq0asl((&X60Qdc_25), (string_0_sysvq0asl){
            .bytes_0 = 4207878731339424766ull, .more_0 = (&strlit_0_I16675370180367913548_ranycqv8i)}
          );
          add_2_sysvq0asl((&X60Qdc_25), X60Qdc_23);
          add_2_sysvq0asl((&X60Qdc_25), (string_0_sysvq0asl){
            .bytes_0 = 8243107283012428030ull, .more_0 = (&strlit_0_I2223950127171045839_ranycqv8i)}
          );
          add_2_sysvq0asl((&X60Qdc_25), X60Qdc_24);
          ErrorCode_0_sysvq0asl X60QcanRaise_1 = fail_0_faignbvsy1(X60Qdc_25);
          if  (X60QcanRaise_1) {
            result_64.fld_0 = X60QcanRaise_1;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_98 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            nimStrDestroy(X60Qdc_25);
            nimStrDestroy(X60Qdc_24);
            nimStrDestroy(X60Qdc_23);
            exc_0_sysvq0asl = X60QexitExc_98;
            return result_64;}
          ;
          nimStrDestroy(X60Qdc_25);
          nimStrDestroy(X60Qdc_24);
          nimStrDestroy(X60Qdc_23);}}
      ;
      if  (withP_0) {
        {
          NI64 positive_0 = IL64(0);
          openArray_0_I8jqt5c1_ask5c81m5 X60Qx_172 = toOpenArray_1_I4quhor1_ask8eew22((&p_4));
          {
            NI64 X60Qii_26 = IL64(0);
            NI64 X60Qii_27 = len_6_Ikw51oq1_ask5c81m5(X60Qx_172);
            if  (X60Qii_26 < X60Qii_27) {
              while  (NIM_TRUE) {
                {
                  NF64* X60Qii_28 = getQ_11_In0lw1jX60Qbody_0_ranycqv8i(X60Qx_172, X60Qii_26);
                  {
                    if  (0.0 < (*X60Qii_28)) {
                      {
                        positive_0 = ((NI64)(positive_0 + IL64(1)));}}
                    ;}
                  X60Qii_26 = ((NI64)(X60Qii_26 + IL64(1)));}
                X60Qii_27 = len_6_Ikw51oq1_ask5c81m5(X60Qx_172);
                if (!(X60Qii_26 < X60Qii_27)) break;}}
            ;
            X60Qii_29: ;}
          XC2QXB4Qlx_8: ;
          if  (positive_0 < wanted_0) {
            {
              string_0_sysvq0asl X60Qdc_26 = dollarQ_6_Iubkifn_braz3ue8c(wanted_0);
              NI64 X60Qx_173 = len_4_sysvq0asl(X60Qdc_26);
              string_0_sysvq0asl X60Qdc_27 = newStringOfCap_0_sysvq0asl(((NI64)(X60Qx_173 + IL64(55))));
              add_2_sysvq0asl((&X60Qdc_27), (string_0_sysvq0asl){
                .bytes_0 = 4207878731339424766ull, .more_0 = (&strlit_0_I13739658185177438614_ranycqv8i)}
              );
              add_2_sysvq0asl((&X60Qdc_27), X60Qdc_26);
              add_2_sysvq0asl((&X60Qdc_27), (string_0_sysvq0asl){
                .bytes_0 = 2334102019056410878ull, .more_0 = (&strlit_0_I2106178211906464246_ranycqv8i)}
              );
              ErrorCode_0_sysvq0asl X60QcanRaise_2 = fail_0_faignbvsy1(X60Qdc_27);
              if  (X60QcanRaise_2) {
                result_64.fld_0 = X60QcanRaise_2;
                X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_99 = exc_0_sysvq0asl;
                exc_0_sysvq0asl = NIM_NIL;
                nimStrDestroy(X60Qdc_27);
                nimStrDestroy(X60Qdc_26);
                exc_0_sysvq0asl = X60QexitExc_99;
                return result_64;}
              ;
              nimStrDestroy(X60Qdc_27);
              nimStrDestroy(X60Qdc_26);}}
          ;
          seq_0_Izimvvd1_ans73xenm weights_0 = eQdup_1_Imfj8kj_ans73xenm(p_4);
          NI64 X60Qx_174 = len_3_I12oavy1_alg6wab0a(result_64.fld_1);
          if  (X60Qx_174 < wanted_0) {
            while  (NIM_TRUE) {
              {
                seq_0_Izimvvd1_ans73xenm draws_0 = newSeqUninit_0_I02czk9X60Qbody_0_ranycqv8i(IL64(0));
                NI64 k_12 = len_3_I12oavy1_alg6wab0a(result_64.fld_1);
                if  (k_12 < wanted_0) {
                  while  (NIM_TRUE) {
                    {
                      NF64 X60Qx_175 = nextFloat_0_ranycqv8i(rng_49);
                      add_0_Irfqsxp_con0ljxz8((&draws_0), X60Qx_175);
                      k_12 = ((NI64)(k_12 + IL64(1)));}
                    if (!(k_12 < wanted_0)) break;}}
                ;
                XC2QXB4Qlx_12: ;
                openArray_0_Ij9i6zj_alg6wab0a X60Qx_176 = toOpenArray_1_I0f1kd4_ans73xenm((&result_64.fld_1));
                {
                  NI64 X60Qii_30 = IL64(0);
                  NI64 X60Qii_31 = len_6_I1j98r6_ans73xenm(X60Qx_176);
                  if  (X60Qii_30 < X60Qii_31) {
                    while  (NIM_TRUE) {
                      {
                        NI64* X60Qii_32 = getQ_11_I07krrj1X60Qbody_0_ranycqv8i(X60Qx_176, X60Qii_30);
                        {
                          putQ_8_I2kr6wk1_con0ljxz8((&weights_0), (*X60Qii_32), 0.0);}
                        X60Qii_30 = ((NI64)(X60Qii_30 + IL64(1)));}
                      X60Qii_31 = len_6_I1j98r6_ans73xenm(X60Qx_176);
                      if (!(X60Qii_30 < X60Qii_31)) break;}}
                  ;
                  X60Qii_33: ;}
                XC2QXB4Qlx_14: ;
                seq_0_Izimvvd1_ans73xenm cdf_2 = runningTotal_0_ranycqv8i(weights_0);
                seq_0_Iotb7mc_alg6wab0a fresh_0 = newSeqUninit_0_I7whkjh1X60Qbody_0_ranycqv8i(IL64(0));
                openArray_0_I8jqt5c1_ask5c81m5 X60Qx_177 = toOpenArray_1_I4quhor1_ask8eew22((&draws_0));
                {
                  NI64 X60Qii_34 = IL64(0);
                  NI64 X60Qii_35 = len_6_Ikw51oq1_ask5c81m5(X60Qx_177);
                  if  (X60Qii_34 < X60Qii_35) {
                    while  (NIM_TRUE) {
                      {
                        NF64* X60Qii_36 = getQ_11_In0lw1jX60Qbody_0_ranycqv8i(X60Qx_177, X60Qii_34);
                        {
                          NI64 X60Qii_38 = placeIn_0_ranycqv8i(cdf_2, (*X60Qii_36));
                          NB8 X60Qii_39 = NIM_FALSE;
                          openArray_0_Ij9i6zj_alg6wab0a X60Qii_40 = toOpenArray_1_I0f1kd4_ans73xenm((&fresh_0));
                          {
                            NI64 X60Qii_43 = IL64(0);
                            NI64 X60Qii_44 = len_6_I1j98r6_ans73xenm(X60Qii_40);
                            if  (X60Qii_43 < X60Qii_44) {
                              while  (NIM_TRUE) {
                                {
                                  NI64* X60Qii_45 = getQ_11_I07krrj1X60Qbody_0_ranycqv8i(X60Qii_40, X60Qii_43);
                                  {
                                    if  ((*X60Qii_45) == X60Qii_38) {
                                      {
                                        X60Qii_39 = NIM_TRUE;}}
                                    ;}
                                  X60Qii_43 = ((NI64)(X60Qii_43 + IL64(1)));}
                                X60Qii_44 = len_6_I1j98r6_ans73xenm(X60Qii_40);
                                if (!(X60Qii_43 < X60Qii_44)) break;}}
                            ;
                            X60Qii_46: ;}
                          X60Qii_42: ;
                          if  ((!X60Qii_39)) {
                            {
                              add_0_I8fahwb_ask5c81m5((&fresh_0), X60Qii_38);}}
                          ;}
                        X60Qii_34 = ((NI64)(X60Qii_34 + IL64(1)));}
                      X60Qii_35 = len_6_Ikw51oq1_ask5c81m5(X60Qx_177);
                      if (!(X60Qii_34 < X60Qii_35)) break;}}
                  ;
                  X60Qii_37: ;}
                XC2QXB4Qlx_16: ;
                openArray_0_Ij9i6zj_alg6wab0a X60Qx_179 = toOpenArray_1_I0f1kd4_ans73xenm((&fresh_0));
                {
                  NI64 X60Qii_47 = IL64(0);
                  NI64 X60Qii_48 = len_6_I1j98r6_ans73xenm(X60Qx_179);
                  if  (X60Qii_47 < X60Qii_48) {
                    while  (NIM_TRUE) {
                      {
                        NI64* X60Qii_49 = getQ_11_I07krrj1X60Qbody_0_ranycqv8i(X60Qx_179, X60Qii_47);
                        {
                          add_0_I8fahwb_ask5c81m5((&result_64.fld_1), (*X60Qii_49));}
                        X60Qii_47 = ((NI64)(X60Qii_47 + IL64(1)));}
                      X60Qii_48 = len_6_I1j98r6_ans73xenm(X60Qx_179);
                      if (!(X60Qii_47 < X60Qii_48)) break;}}
                  ;
                  X60Qii_50: ;}
                XC2QXB4Qlx_20: ;
                eQdestroy_1_Iez2nr5_alg6wab0a(fresh_0);
                eQdestroy_1_Ittbaxj1_ans73xenm(cdf_2);
                eQdestroy_1_Ittbaxj1_ans73xenm(draws_0);}
              X60Qx_174 = len_3_I12oavy1_alg6wab0a(result_64.fld_1);
              if (!(X60Qx_174 < wanted_0)) break;}}
          ;
          XC2QXB4Qlx_10: ;
          eQdestroy_1_Ittbaxj1_ans73xenm(weights_0);}}
      else {
        {
          seq_0_Iotb7mc_alg6wab0a all_0 = order_0_ranycqv8i(rng_49, population_1);
          NI64 k_13 = IL64(0);
          if  (k_13 < wanted_0) {
            while  (NIM_TRUE) {
              {
                NI64* X60Qx_180 = getQ_8_Ii9b88k_ans73xenm((&all_0), k_13);
                add_0_I8fahwb_ask5c81m5((&result_64.fld_1), (*X60Qx_180));
                k_13 = ((NI64)(k_13 + IL64(1)));}
              if (!(k_13 < wanted_0)) break;}}
          ;
          XC2QXB4Qlx_22: ;
          eQdestroy_1_Iez2nr5_alg6wab0a(all_0);}}
      ;}}
  ;
  return result_64;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 choice_0_ranycqv8i(X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* rng_50, NI64 a_0, NB8 replace_1){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 result_65;
  result_65.fld_0 = IL64(0);
  seq_0_Izimvvd1_ans73xenm X60Qx_181;
  {
    {
      X60Qx_181 = (seq_0_Izimvvd1_ans73xenm){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_1374: ;}}
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 X60Qx_182 = chosen_0_ranycqv8i(rng_50, a_0, IL64(1), replace_1, X60Qx_181, NIM_FALSE);
  if  (X60Qx_182.fld_0) {
    result_65.fld_0 = X60Qx_182.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_100 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          seq_0_Iotb7mc_alg6wab0a sX60Qh_1384 = X60Qx_182.fld_1;
          {
            if  ((!(sX60Qh_1384.data_0 == NIM_NIL))) {
              {
                NI64 iX60Qh_1385 = IL64(0);
                XC2QXB4QlxX60Qh_1386: ;
                NB8 fencedX60Qh_1387;
                {
                  {
                    fencedX60Qh_1387 = NIM_FALSE;
                    returnLabelX60Qh_1390: ;}}
                dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1384.data_0)));
                seqFenceExit_0_sysvq0asl(fencedX60Qh_1387);}}
            ;
            returnLabelX60Qh_1388: ;}}
        returnLabelX60Qh_1383: ;}}
    {
      {
        if  ((!(X60Qx_181.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_1392 = IL64(0);
            XC2QXB4QlxX60Qh_1393: ;
            NB8 fencedX60Qh_1394;
            {
              {
                fencedX60Qh_1394 = NIM_FALSE;
                returnLabelX60Qh_1397: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_181.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_1394);}}
        ;
        returnLabelX60Qh_1395: ;}}
    exc_0_sysvq0asl = X60QexitExc_100;
    return result_65;}
  ;
  NI64* X60Qx_183;
  {
    seq_0_Iotb7mc_alg6wab0a* sX60Qh_1398 = (&X60Qx_182.fld_1);
    {
      if  ((!(IL64(0) < (*sX60Qh_1398).len_0))) {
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
          X60Qx_183 = (&(*(&(*sX60Qh_1398))).data_0[IL64(0)]);
          returnLabelX60Qh_1405: ;}}
      returnLabelX60Qh_1401: ;}}
  result_65.fld_1 = (*X60Qx_183);
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_101 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        seq_0_Iotb7mc_alg6wab0a sX60Qh_1408 = X60Qx_182.fld_1;
        {
          if  ((!(sX60Qh_1408.data_0 == NIM_NIL))) {
            {
              NI64 iX60Qh_1409 = IL64(0);
              XC2QXB4QlxX60Qh_1410: ;
              NB8 fencedX60Qh_1411;
              {
                {
                  fencedX60Qh_1411 = NIM_FALSE;
                  returnLabelX60Qh_1414: ;}}
              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1408.data_0)));
              seqFenceExit_0_sysvq0asl(fencedX60Qh_1411);}}
          ;
          returnLabelX60Qh_1412: ;}}
      returnLabelX60Qh_1407: ;}}
  {
    {
      if  ((!(X60Qx_181.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_1416 = IL64(0);
          XC2QXB4QlxX60Qh_1417: ;
          NB8 fencedX60Qh_1418;
          {
            {
              fencedX60Qh_1418 = NIM_FALSE;
              returnLabelX60Qh_1421: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)X60Qx_181.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_1418);}}
      ;
      returnLabelX60Qh_1419: ;}}
  exc_0_sysvq0asl = X60QexitExc_101;
  return result_65;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 choice_1_ranycqv8i(X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* rng_51, NI64 a_1, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* p_5, NB8 replace_2){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 result_66;
  result_66.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49zimvvd1_fou1hvkhq X60Qx_184 = checked_0_ranycqv8i(p_5, a_1);
  if  (X60Qx_184.fld_0) {
    result_66.fld_0 = X60Qx_184.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_102 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          seq_0_Izimvvd1_ans73xenm sX60Qh_1424 = X60Qx_184.fld_1;
          {
            if  ((!(sX60Qh_1424.data_0 == NIM_NIL))) {
              {
                NI64 iX60Qh_1425 = IL64(0);
                XC2QXB4QlxX60Qh_1426: ;
                NB8 fencedX60Qh_1427;
                {
                  {
                    fencedX60Qh_1427 = NIM_FALSE;
                    returnLabelX60Qh_1430: ;}}
                dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1424.data_0)));
                seqFenceExit_0_sysvq0asl(fencedX60Qh_1427);}}
            ;
            returnLabelX60Qh_1428: ;}}
        returnLabelX60Qh_1423: ;}}
    exc_0_sysvq0asl = X60QexitExc_102;
    return result_66;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 X60Qx_185 = chosen_0_ranycqv8i(rng_51, a_1, IL64(1), replace_2, X60Qx_184.fld_1, NIM_TRUE);
  if  (X60Qx_185.fld_0) {
    result_66.fld_0 = X60Qx_185.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_103 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          seq_0_Iotb7mc_alg6wab0a sX60Qh_1433 = X60Qx_185.fld_1;
          {
            if  ((!(sX60Qh_1433.data_0 == NIM_NIL))) {
              {
                NI64 iX60Qh_1434 = IL64(0);
                XC2QXB4QlxX60Qh_1435: ;
                NB8 fencedX60Qh_1436;
                {
                  {
                    fencedX60Qh_1436 = NIM_FALSE;
                    returnLabelX60Qh_1439: ;}}
                dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1433.data_0)));
                seqFenceExit_0_sysvq0asl(fencedX60Qh_1436);}}
            ;
            returnLabelX60Qh_1437: ;}}
        returnLabelX60Qh_1432: ;}}
    {
      {
        {
          seq_0_Izimvvd1_ans73xenm sX60Qh_1442 = X60Qx_184.fld_1;
          {
            if  ((!(sX60Qh_1442.data_0 == NIM_NIL))) {
              {
                NI64 iX60Qh_1443 = IL64(0);
                XC2QXB4QlxX60Qh_1444: ;
                NB8 fencedX60Qh_1445;
                {
                  {
                    fencedX60Qh_1445 = NIM_FALSE;
                    returnLabelX60Qh_1448: ;}}
                dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1442.data_0)));
                seqFenceExit_0_sysvq0asl(fencedX60Qh_1445);}}
            ;
            returnLabelX60Qh_1446: ;}}
        returnLabelX60Qh_1441: ;}}
    exc_0_sysvq0asl = X60QexitExc_103;
    return result_66;}
  ;
  NI64* X60Qx_186;
  {
    seq_0_Iotb7mc_alg6wab0a* sX60Qh_1449 = (&X60Qx_185.fld_1);
    {
      if  ((!(IL64(0) < (*sX60Qh_1449).len_0))) {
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
          X60Qx_186 = (&(*(&(*sX60Qh_1449))).data_0[IL64(0)]);
          returnLabelX60Qh_1456: ;}}
      returnLabelX60Qh_1452: ;}}
  result_66.fld_1 = (*X60Qx_186);
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_104 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        seq_0_Iotb7mc_alg6wab0a sX60Qh_1459 = X60Qx_185.fld_1;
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
      returnLabelX60Qh_1458: ;}}
  {
    {
      {
        seq_0_Izimvvd1_ans73xenm sX60Qh_1468 = X60Qx_184.fld_1;
        {
          if  ((!(sX60Qh_1468.data_0 == NIM_NIL))) {
            {
              NI64 iX60Qh_1469 = IL64(0);
              XC2QXB4QlxX60Qh_1470: ;
              NB8 fencedX60Qh_1471;
              {
                {
                  fencedX60Qh_1471 = NIM_FALSE;
                  returnLabelX60Qh_1474: ;}}
              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1468.data_0)));
              seqFenceExit_0_sysvq0asl(fencedX60Qh_1471);}}
          ;
          returnLabelX60Qh_1472: ;}}
      returnLabelX60Qh_1467: ;}}
  exc_0_sysvq0asl = X60QexitExc_104;
  return result_66;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm choice_2_ranycqv8i(X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* rng_52, NI64 a_2, openArray_0_Ij9i6zj_alg6wab0a size_17, NB8 replace_3, Backend_0_dis5o5k5u1 backend_24){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_67;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i((&result_67));
  result_67.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 X60Qx_187 = count_0_ranycqv8i(size_17);
  if  (X60Qx_187.fld_0) {
    result_67.fld_0 = X60Qx_187.fld_0;
    return result_67;}
  ;
  seq_0_Izimvvd1_ans73xenm X60Qx_188 = newSeqUninit_0_I02czk9X60Qbody_0_ranycqv8i(IL64(0));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 X60Qx_189 = chosen_0_ranycqv8i(rng_52, a_2, X60Qx_187.fld_1, replace_3, X60Qx_188, NIM_FALSE);
  if  (X60Qx_189.fld_0) {
    result_67.fld_0 = X60Qx_189.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_105 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_ranycqv8i(X60Qx_189);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_188);
    exc_0_sysvq0asl = X60QexitExc_105;
    return result_67;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_190 = indexArray_0_ranycqv8i(X60Qx_189.fld_1, backend_24);
  if  (X60Qx_190.fld_0) {
    result_67.fld_0 = X60Qx_190.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_106 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i(X60Qx_190);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_ranycqv8i(X60Qx_189);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_188);
    exc_0_sysvq0asl = X60QexitExc_106;
    return result_67;}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_191 = atQ_2_Ia7a1h51_bachjlq201(size_17);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = reshape_1_bachjlq201(X60Qx_190.fld_1, X60Qx_191);
  if  (X60QcanRaise_0.fld_0) {
    result_67.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_107 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i(X60QcanRaise_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_191);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i(X60Qx_190);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_ranycqv8i(X60Qx_189);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_188);
    exc_0_sysvq0asl = X60QexitExc_107;
    return result_67;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_32 = (&result_67.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i((*X60Qlhs_32));
  (*X60Qlhs_32) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_108 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i(X60QcanRaise_0);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_191);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i(X60Qx_190);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_ranycqv8i(X60Qx_189);
  eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_188);
  exc_0_sysvq0asl = X60QexitExc_108;
  return result_67;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm choice_3_ranycqv8i(X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* rng_53, NI64 a_3, openArray_0_Ij9i6zj_alg6wab0a size_18, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* p_6, NB8 replace_4){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_68;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i((&result_68));
  result_68.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 X60Qx_192 = count_0_ranycqv8i(size_18);
  if  (X60Qx_192.fld_0) {
    result_68.fld_0 = X60Qx_192.fld_0;
    return result_68;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49zimvvd1_fou1hvkhq X60Qx_193 = checked_0_ranycqv8i(p_6, a_3);
  if  (X60Qx_193.fld_0) {
    result_68.fld_0 = X60Qx_193.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_109 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49zimvvd1_0_ranycqv8i(X60Qx_193);
    exc_0_sysvq0asl = X60QexitExc_109;
    return result_68;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 X60Qx_194 = chosen_0_ranycqv8i(rng_53, a_3, X60Qx_192.fld_1, replace_4, X60Qx_193.fld_1, NIM_TRUE);
  if  (X60Qx_194.fld_0) {
    result_68.fld_0 = X60Qx_194.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_110 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_ranycqv8i(X60Qx_194);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49zimvvd1_0_ranycqv8i(X60Qx_193);
    exc_0_sysvq0asl = X60QexitExc_110;
    return result_68;}
  ;
  Backend_0_dis5o5k5u1 X60Qx_195 = backend_1_bachjlq201(p_6);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_196 = indexArray_0_ranycqv8i(X60Qx_194.fld_1, X60Qx_195);
  if  (X60Qx_196.fld_0) {
    result_68.fld_0 = X60Qx_196.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_111 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i(X60Qx_196);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_ranycqv8i(X60Qx_194);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49zimvvd1_0_ranycqv8i(X60Qx_193);
    exc_0_sysvq0asl = X60QexitExc_111;
    return result_68;}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_197 = atQ_2_Ia7a1h51_bachjlq201(size_18);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = reshape_1_bachjlq201(X60Qx_196.fld_1, X60Qx_197);
  if  (X60QcanRaise_0.fld_0) {
    result_68.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_112 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i(X60QcanRaise_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_197);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i(X60Qx_196);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_ranycqv8i(X60Qx_194);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49zimvvd1_0_ranycqv8i(X60Qx_193);
    exc_0_sysvq0asl = X60QexitExc_112;
    return result_68;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_33 = (&result_68.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i((*X60Qlhs_33));
  (*X60Qlhs_33) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_113 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i(X60QcanRaise_0);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_197);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i(X60Qx_196);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_ranycqv8i(X60Qx_194);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49zimvvd1_0_ranycqv8i(X60Qx_193);
  exc_0_sysvq0asl = X60QexitExc_113;
  return result_68;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm choice_4_ranycqv8i(X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* rng_54, NI64 a_4, NI64 size_19, NB8 replace_5, Backend_0_dis5o5k5u1 backend_25){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_69;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1477 = (&(*(&result_69)).fld_1);
        {
          (*destX60Qh_1477) = NIM_NIL;
          returnLabelX60Qh_1478: ;}}
      returnLabelX60Qh_1476: ;}}
  result_69.fld_0 = IL64(0);
  seq_0_Iotb7mc_alg6wab0a X60Qx_198 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
    .a = {
      size_19}}
  );
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_199;
  {
    {
      NI64* X60QxX60Qh_1481;
      {
        {
          X60QxX60Qh_1481 = (*(&X60Qx_198)).data_0;
          returnLabelX60Qh_1485: ;}}
      X60Qx_199 = (openArray_0_Ij9i6zj_alg6wab0a){
        .a_0 = X60QxX60Qh_1481, .len_0 = (*(&X60Qx_198)).len_0}
      ;
      returnLabelX60Qh_1482: ;}}
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = choice_2_ranycqv8i(rng_54, a_4, X60Qx_199, replace_5, backend_25);
  if  (X60QcanRaise_0.fld_0) {
    result_69.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_114 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1488 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_1488) {
              NB8 X60QxX60Qh_1489 = arcDec_0_sysvq0asl((&(*destX60Qh_1488).r_00));
              if  (X60QxX60Qh_1489) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1488).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1488);}
              ;}
            ;
            returnLabelX60Qh_1490: ;}}
        returnLabelX60Qh_1487: ;}}
    {
      {
        if  ((!(X60Qx_198.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_1492 = IL64(0);
            XC2QXB4QlxX60Qh_1493: ;
            NB8 fencedX60Qh_1494;
            {
              {
                fencedX60Qh_1494 = NIM_FALSE;
                returnLabelX60Qh_1497: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_198.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_1494);}}
        ;
        returnLabelX60Qh_1495: ;}}
    exc_0_sysvq0asl = X60QexitExc_114;
    return result_69;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_34 = (&result_69.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1498 = (*X60Qlhs_34);
    {
      if  (destX60Qh_1498) {
        NB8 X60QxX60Qh_1499 = arcDec_0_sysvq0asl((&(*destX60Qh_1498).r_00));
        if  (X60QxX60Qh_1499) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1498).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1498);}
        ;}
      ;
      returnLabelX60Qh_1500: ;}}
  (*X60Qlhs_34) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1501 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_1501) = NIM_NIL;
      returnLabelX60Qh_1502: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_115 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1505 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_1505) {
            NB8 X60QxX60Qh_1506 = arcDec_0_sysvq0asl((&(*destX60Qh_1505).r_00));
            if  (X60QxX60Qh_1506) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1505).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1505);}
            ;}
          ;
          returnLabelX60Qh_1507: ;}}
      returnLabelX60Qh_1504: ;}}
  {
    {
      if  ((!(X60Qx_198.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_1509 = IL64(0);
          XC2QXB4QlxX60Qh_1510: ;
          NB8 fencedX60Qh_1511;
          {
            {
              fencedX60Qh_1511 = NIM_FALSE;
              returnLabelX60Qh_1514: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)X60Qx_198.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_1511);}}
      ;
      returnLabelX60Qh_1512: ;}}
  exc_0_sysvq0asl = X60QexitExc_115;
  return result_69;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm choice_5_ranycqv8i(X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* rng_55, NI64 a_5, NI64 size_20, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* p_7, NB8 replace_6){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_70;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1517 = (&(*(&result_70)).fld_1);
        {
          (*destX60Qh_1517) = NIM_NIL;
          returnLabelX60Qh_1518: ;}}
      returnLabelX60Qh_1516: ;}}
  result_70.fld_0 = IL64(0);
  seq_0_Iotb7mc_alg6wab0a X60Qx_200 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
    .a = {
      size_20}}
  );
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_201;
  {
    {
      NI64* X60QxX60Qh_1521;
      {
        {
          X60QxX60Qh_1521 = (*(&X60Qx_200)).data_0;
          returnLabelX60Qh_1525: ;}}
      X60Qx_201 = (openArray_0_Ij9i6zj_alg6wab0a){
        .a_0 = X60QxX60Qh_1521, .len_0 = (*(&X60Qx_200)).len_0}
      ;
      returnLabelX60Qh_1522: ;}}
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = choice_3_ranycqv8i(rng_55, a_5, X60Qx_201, p_7, replace_6);
  if  (X60QcanRaise_0.fld_0) {
    result_70.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_116 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1528 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_1528) {
              NB8 X60QxX60Qh_1529 = arcDec_0_sysvq0asl((&(*destX60Qh_1528).r_00));
              if  (X60QxX60Qh_1529) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1528).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1528);}
              ;}
            ;
            returnLabelX60Qh_1530: ;}}
        returnLabelX60Qh_1527: ;}}
    {
      {
        if  ((!(X60Qx_200.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_1532 = IL64(0);
            XC2QXB4QlxX60Qh_1533: ;
            NB8 fencedX60Qh_1534;
            {
              {
                fencedX60Qh_1534 = NIM_FALSE;
                returnLabelX60Qh_1537: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_200.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_1534);}}
        ;
        returnLabelX60Qh_1535: ;}}
    exc_0_sysvq0asl = X60QexitExc_116;
    return result_70;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_35 = (&result_70.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1538 = (*X60Qlhs_35);
    {
      if  (destX60Qh_1538) {
        NB8 X60QxX60Qh_1539 = arcDec_0_sysvq0asl((&(*destX60Qh_1538).r_00));
        if  (X60QxX60Qh_1539) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1538).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1538);}
        ;}
      ;
      returnLabelX60Qh_1540: ;}}
  (*X60Qlhs_35) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1541 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_1541) = NIM_NIL;
      returnLabelX60Qh_1542: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_117 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1545 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_1545) {
            NB8 X60QxX60Qh_1546 = arcDec_0_sysvq0asl((&(*destX60Qh_1545).r_00));
            if  (X60QxX60Qh_1546) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1545).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1545);}
            ;}
          ;
          returnLabelX60Qh_1547: ;}}
      returnLabelX60Qh_1544: ;}}
  {
    {
      if  ((!(X60Qx_200.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_1549 = IL64(0);
          XC2QXB4QlxX60Qh_1550: ;
          NB8 fencedX60Qh_1551;
          {
            {
              fencedX60Qh_1551 = NIM_FALSE;
              returnLabelX60Qh_1554: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)X60Qx_200.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_1551);}}
      ;
      returnLabelX60Qh_1552: ;}}
  exc_0_sysvq0asl = X60QexitExc_117;
  return result_70;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 among_0_ranycqv8i(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_3){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 result_71;
  result_71.fld_0 = IL64(0);
  seq_0_Iotb7mc_alg6wab0a X60Qx_202 = shape_0_bachjlq201(x_3);
  NI64 X60Qx_203 = len_3_I12oavy1_alg6wab0a(X60Qx_202);
  if  ((!(X60Qx_203 == IL64(1)))) {
    {
      ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1((string_0_sysvq0asl){
        .bytes_0 = 4207878731339424766ull, .more_0 = (&strlit_0_I15691394814157838669_ranycqv8i)}
      );
      if  (X60QcanRaise_0) {
        result_71.fld_0 = X60QcanRaise_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_118 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_202);
        exc_0_sysvq0asl = X60QexitExc_118;
        return result_71;}
      ;}}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_204 = shape_0_bachjlq201(x_3);
  NI64* X60Qx_205 = getQ_8_Ii9b88k_ans73xenm((&X60Qx_204), IL64(0));
  result_71.fld_1 = (*X60Qx_205);
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_119 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_204);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_202);
  exc_0_sysvq0asl = X60QexitExc_119;
  return result_71;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm choice_6_ranycqv8i(X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* rng_56, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_4, NB8 replace_7){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_72;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1557 = (&(*(&result_72)).fld_1);
        {
          (*destX60Qh_1557) = NIM_NIL;
          returnLabelX60Qh_1558: ;}}
      returnLabelX60Qh_1556: ;}}
  result_72.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 X60Qx_206 = among_0_ranycqv8i(x_4);
  if  (X60Qx_206.fld_0) {
    result_72.fld_0 = X60Qx_206.fld_0;
    return result_72;}
  ;
  seq_0_Izimvvd1_ans73xenm X60Qx_207;
  {
    {
      X60Qx_207 = (seq_0_Izimvvd1_ans73xenm){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_1564: ;}}
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 places_1 = chosen_0_ranycqv8i(rng_56, X60Qx_206.fld_1, IL64(1), replace_7, X60Qx_207, NIM_FALSE);
  if  (places_1.fld_0) {
    result_72.fld_0 = places_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_120 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          seq_0_Iotb7mc_alg6wab0a sX60Qh_1574 = places_1.fld_1;
          {
            if  ((!(sX60Qh_1574.data_0 == NIM_NIL))) {
              {
                NI64 iX60Qh_1575 = IL64(0);
                XC2QXB4QlxX60Qh_1576: ;
                NB8 fencedX60Qh_1577;
                {
                  {
                    fencedX60Qh_1577 = NIM_FALSE;
                    returnLabelX60Qh_1580: ;}}
                dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1574.data_0)));
                seqFenceExit_0_sysvq0asl(fencedX60Qh_1577);}}
            ;
            returnLabelX60Qh_1578: ;}}
        returnLabelX60Qh_1573: ;}}
    {
      {
        if  ((!(X60Qx_207.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_1582 = IL64(0);
            XC2QXB4QlxX60Qh_1583: ;
            NB8 fencedX60Qh_1584;
            {
              {
                fencedX60Qh_1584 = NIM_FALSE;
                returnLabelX60Qh_1587: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_207.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_1584);}}
        ;
        returnLabelX60Qh_1585: ;}}
    exc_0_sysvq0asl = X60QexitExc_120;
    return result_72;}
  ;
  Backend_0_dis5o5k5u1 X60Qx_208 = backend_1_bachjlq201(x_4);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_209 = indexArray_0_ranycqv8i(places_1.fld_1, X60Qx_208);
  if  (X60Qx_209.fld_0) {
    result_72.fld_0 = X60Qx_209.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_121 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1590 = X60Qx_209.fld_1;
          {
            if  (destX60Qh_1590) {
              NB8 X60QxX60Qh_1591 = arcDec_0_sysvq0asl((&(*destX60Qh_1590).r_00));
              if  (X60QxX60Qh_1591) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1590).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1590);}
              ;}
            ;
            returnLabelX60Qh_1592: ;}}
        returnLabelX60Qh_1589: ;}}
    {
      {
        {
          seq_0_Iotb7mc_alg6wab0a sX60Qh_1595 = places_1.fld_1;
          {
            if  ((!(sX60Qh_1595.data_0 == NIM_NIL))) {
              {
                NI64 iX60Qh_1596 = IL64(0);
                XC2QXB4QlxX60Qh_1597: ;
                NB8 fencedX60Qh_1598;
                {
                  {
                    fencedX60Qh_1598 = NIM_FALSE;
                    returnLabelX60Qh_1601: ;}}
                dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1595.data_0)));
                seqFenceExit_0_sysvq0asl(fencedX60Qh_1598);}}
            ;
            returnLabelX60Qh_1599: ;}}
        returnLabelX60Qh_1594: ;}}
    {
      {
        if  ((!(X60Qx_207.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_1603 = IL64(0);
            XC2QXB4QlxX60Qh_1604: ;
            NB8 fencedX60Qh_1605;
            {
              {
                fencedX60Qh_1605 = NIM_FALSE;
                returnLabelX60Qh_1608: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_207.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_1605);}}
        ;
        returnLabelX60Qh_1606: ;}}
    exc_0_sysvq0asl = X60QexitExc_121;
    return result_72;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_210 = take_0_bachjlq201(x_4, X60Qx_209.fld_1, IL64(0));
  if  (X60Qx_210.fld_0) {
    result_72.fld_0 = X60Qx_210.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_122 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1611 = X60Qx_210.fld_1;
          {
            if  (destX60Qh_1611) {
              NB8 X60QxX60Qh_1612 = arcDec_0_sysvq0asl((&(*destX60Qh_1611).r_00));
              if  (X60QxX60Qh_1612) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1611).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1611);}
              ;}
            ;
            returnLabelX60Qh_1613: ;}}
        returnLabelX60Qh_1610: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1616 = X60Qx_209.fld_1;
          {
            if  (destX60Qh_1616) {
              NB8 X60QxX60Qh_1617 = arcDec_0_sysvq0asl((&(*destX60Qh_1616).r_00));
              if  (X60QxX60Qh_1617) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1616).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1616);}
              ;}
            ;
            returnLabelX60Qh_1618: ;}}
        returnLabelX60Qh_1615: ;}}
    {
      {
        {
          seq_0_Iotb7mc_alg6wab0a sX60Qh_1621 = places_1.fld_1;
          {
            if  ((!(sX60Qh_1621.data_0 == NIM_NIL))) {
              {
                NI64 iX60Qh_1622 = IL64(0);
                XC2QXB4QlxX60Qh_1623: ;
                NB8 fencedX60Qh_1624;
                {
                  {
                    fencedX60Qh_1624 = NIM_FALSE;
                    returnLabelX60Qh_1627: ;}}
                dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1621.data_0)));
                seqFenceExit_0_sysvq0asl(fencedX60Qh_1624);}}
            ;
            returnLabelX60Qh_1625: ;}}
        returnLabelX60Qh_1620: ;}}
    {
      {
        if  ((!(X60Qx_207.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_1629 = IL64(0);
            XC2QXB4QlxX60Qh_1630: ;
            NB8 fencedX60Qh_1631;
            {
              {
                fencedX60Qh_1631 = NIM_FALSE;
                returnLabelX60Qh_1634: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_207.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_1631);}}
        ;
        returnLabelX60Qh_1632: ;}}
    exc_0_sysvq0asl = X60QexitExc_122;
    return result_72;}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_211;
  {
    {
      X60Qx_211 = (seq_0_Iotb7mc_alg6wab0a){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_1640: ;}}
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = reshape_1_bachjlq201(X60Qx_210.fld_1, X60Qx_211);
  if  (X60QcanRaise_0.fld_0) {
    result_72.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_123 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1650 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_1650) {
              NB8 X60QxX60Qh_1651 = arcDec_0_sysvq0asl((&(*destX60Qh_1650).r_00));
              if  (X60QxX60Qh_1651) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1650).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1650);}
              ;}
            ;
            returnLabelX60Qh_1652: ;}}
        returnLabelX60Qh_1649: ;}}
    {
      {
        if  ((!(X60Qx_211.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_1654 = IL64(0);
            XC2QXB4QlxX60Qh_1655: ;
            NB8 fencedX60Qh_1656;
            {
              {
                fencedX60Qh_1656 = NIM_FALSE;
                returnLabelX60Qh_1659: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_211.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_1656);}}
        ;
        returnLabelX60Qh_1657: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1662 = X60Qx_210.fld_1;
          {
            if  (destX60Qh_1662) {
              NB8 X60QxX60Qh_1663 = arcDec_0_sysvq0asl((&(*destX60Qh_1662).r_00));
              if  (X60QxX60Qh_1663) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1662).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1662);}
              ;}
            ;
            returnLabelX60Qh_1664: ;}}
        returnLabelX60Qh_1661: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1667 = X60Qx_209.fld_1;
          {
            if  (destX60Qh_1667) {
              NB8 X60QxX60Qh_1668 = arcDec_0_sysvq0asl((&(*destX60Qh_1667).r_00));
              if  (X60QxX60Qh_1668) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1667).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1667);}
              ;}
            ;
            returnLabelX60Qh_1669: ;}}
        returnLabelX60Qh_1666: ;}}
    {
      {
        eQdestroy_1_Iez2nr5_alg6wab0a(places_1.fld_1);
        returnLabelX60Qh_1671: ;}}
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_207);
    exc_0_sysvq0asl = X60QexitExc_123;
    return result_72;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_36 = (&result_72.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i((*X60Qlhs_36));
  (*X60Qlhs_36) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_124 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i(X60QcanRaise_0);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_211);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i(X60Qx_210);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i(X60Qx_209);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_ranycqv8i(places_1);
  eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_207);
  exc_0_sysvq0asl = X60QexitExc_124;
  return result_72;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm choice_7_ranycqv8i(X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* rng_57, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_5, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* p_8, NB8 replace_8){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_73;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1674 = (&(*(&result_73)).fld_1);
        {
          (*destX60Qh_1674) = NIM_NIL;
          returnLabelX60Qh_1675: ;}}
      returnLabelX60Qh_1673: ;}}
  result_73.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 X60Qx_212 = among_0_ranycqv8i(x_5);
  if  (X60Qx_212.fld_0) {
    result_73.fld_0 = X60Qx_212.fld_0;
    return result_73;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 X60Qx_213 = among_0_ranycqv8i(x_5);
  if  (X60Qx_213.fld_0) {
    result_73.fld_0 = X60Qx_213.fld_0;
    return result_73;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49zimvvd1_fou1hvkhq X60Qx_214 = checked_0_ranycqv8i(p_8, X60Qx_213.fld_1);
  if  (X60Qx_214.fld_0) {
    result_73.fld_0 = X60Qx_214.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_125 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          seq_0_Izimvvd1_ans73xenm sX60Qh_1678 = X60Qx_214.fld_1;
          {
            if  ((!(sX60Qh_1678.data_0 == NIM_NIL))) {
              {
                NI64 iX60Qh_1679 = IL64(0);
                XC2QXB4QlxX60Qh_1680: ;
                NB8 fencedX60Qh_1681;
                {
                  {
                    fencedX60Qh_1681 = NIM_FALSE;
                    returnLabelX60Qh_1684: ;}}
                dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1678.data_0)));
                seqFenceExit_0_sysvq0asl(fencedX60Qh_1681);}}
            ;
            returnLabelX60Qh_1682: ;}}
        returnLabelX60Qh_1677: ;}}
    exc_0_sysvq0asl = X60QexitExc_125;
    return result_73;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 places_2 = chosen_0_ranycqv8i(rng_57, X60Qx_212.fld_1, IL64(1), replace_8, X60Qx_214.fld_1, NIM_TRUE);
  if  (places_2.fld_0) {
    result_73.fld_0 = places_2.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_126 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          seq_0_Iotb7mc_alg6wab0a sX60Qh_1687 = places_2.fld_1;
          {
            if  ((!(sX60Qh_1687.data_0 == NIM_NIL))) {
              {
                NI64 iX60Qh_1688 = IL64(0);
                XC2QXB4QlxX60Qh_1689: ;
                NB8 fencedX60Qh_1690;
                {
                  {
                    fencedX60Qh_1690 = NIM_FALSE;
                    returnLabelX60Qh_1693: ;}}
                dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1687.data_0)));
                seqFenceExit_0_sysvq0asl(fencedX60Qh_1690);}}
            ;
            returnLabelX60Qh_1691: ;}}
        returnLabelX60Qh_1686: ;}}
    {
      {
        {
          seq_0_Izimvvd1_ans73xenm sX60Qh_1696 = X60Qx_214.fld_1;
          {
            if  ((!(sX60Qh_1696.data_0 == NIM_NIL))) {
              {
                NI64 iX60Qh_1697 = IL64(0);
                XC2QXB4QlxX60Qh_1698: ;
                NB8 fencedX60Qh_1699;
                {
                  {
                    fencedX60Qh_1699 = NIM_FALSE;
                    returnLabelX60Qh_1702: ;}}
                dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1696.data_0)));
                seqFenceExit_0_sysvq0asl(fencedX60Qh_1699);}}
            ;
            returnLabelX60Qh_1700: ;}}
        returnLabelX60Qh_1695: ;}}
    exc_0_sysvq0asl = X60QexitExc_126;
    return result_73;}
  ;
  Backend_0_dis5o5k5u1 X60Qx_215 = backend_1_bachjlq201(x_5);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_216 = indexArray_0_ranycqv8i(places_2.fld_1, X60Qx_215);
  if  (X60Qx_216.fld_0) {
    result_73.fld_0 = X60Qx_216.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_127 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1705 = X60Qx_216.fld_1;
          {
            if  (destX60Qh_1705) {
              NB8 X60QxX60Qh_1706 = arcDec_0_sysvq0asl((&(*destX60Qh_1705).r_00));
              if  (X60QxX60Qh_1706) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1705).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1705);}
              ;}
            ;
            returnLabelX60Qh_1707: ;}}
        returnLabelX60Qh_1704: ;}}
    {
      {
        {
          seq_0_Iotb7mc_alg6wab0a sX60Qh_1710 = places_2.fld_1;
          {
            if  ((!(sX60Qh_1710.data_0 == NIM_NIL))) {
              {
                NI64 iX60Qh_1711 = IL64(0);
                XC2QXB4QlxX60Qh_1712: ;
                NB8 fencedX60Qh_1713;
                {
                  {
                    fencedX60Qh_1713 = NIM_FALSE;
                    returnLabelX60Qh_1716: ;}}
                dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1710.data_0)));
                seqFenceExit_0_sysvq0asl(fencedX60Qh_1713);}}
            ;
            returnLabelX60Qh_1714: ;}}
        returnLabelX60Qh_1709: ;}}
    {
      {
        {
          seq_0_Izimvvd1_ans73xenm sX60Qh_1719 = X60Qx_214.fld_1;
          {
            if  ((!(sX60Qh_1719.data_0 == NIM_NIL))) {
              {
                NI64 iX60Qh_1720 = IL64(0);
                XC2QXB4QlxX60Qh_1721: ;
                NB8 fencedX60Qh_1722;
                {
                  {
                    fencedX60Qh_1722 = NIM_FALSE;
                    returnLabelX60Qh_1725: ;}}
                dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1719.data_0)));
                seqFenceExit_0_sysvq0asl(fencedX60Qh_1722);}}
            ;
            returnLabelX60Qh_1723: ;}}
        returnLabelX60Qh_1718: ;}}
    exc_0_sysvq0asl = X60QexitExc_127;
    return result_73;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_217 = take_0_bachjlq201(x_5, X60Qx_216.fld_1, IL64(0));
  if  (X60Qx_217.fld_0) {
    result_73.fld_0 = X60Qx_217.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_128 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1728 = X60Qx_217.fld_1;
          {
            if  (destX60Qh_1728) {
              NB8 X60QxX60Qh_1729 = arcDec_0_sysvq0asl((&(*destX60Qh_1728).r_00));
              if  (X60QxX60Qh_1729) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1728).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1728);}
              ;}
            ;
            returnLabelX60Qh_1730: ;}}
        returnLabelX60Qh_1727: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1733 = X60Qx_216.fld_1;
          {
            if  (destX60Qh_1733) {
              NB8 X60QxX60Qh_1734 = arcDec_0_sysvq0asl((&(*destX60Qh_1733).r_00));
              if  (X60QxX60Qh_1734) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1733).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1733);}
              ;}
            ;
            returnLabelX60Qh_1735: ;}}
        returnLabelX60Qh_1732: ;}}
    {
      {
        {
          seq_0_Iotb7mc_alg6wab0a sX60Qh_1738 = places_2.fld_1;
          {
            if  ((!(sX60Qh_1738.data_0 == NIM_NIL))) {
              {
                NI64 iX60Qh_1739 = IL64(0);
                XC2QXB4QlxX60Qh_1740: ;
                NB8 fencedX60Qh_1741;
                {
                  {
                    fencedX60Qh_1741 = NIM_FALSE;
                    returnLabelX60Qh_1744: ;}}
                dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1738.data_0)));
                seqFenceExit_0_sysvq0asl(fencedX60Qh_1741);}}
            ;
            returnLabelX60Qh_1742: ;}}
        returnLabelX60Qh_1737: ;}}
    {
      {
        {
          seq_0_Izimvvd1_ans73xenm sX60Qh_1747 = X60Qx_214.fld_1;
          {
            if  ((!(sX60Qh_1747.data_0 == NIM_NIL))) {
              {
                NI64 iX60Qh_1748 = IL64(0);
                XC2QXB4QlxX60Qh_1749: ;
                NB8 fencedX60Qh_1750;
                {
                  {
                    fencedX60Qh_1750 = NIM_FALSE;
                    returnLabelX60Qh_1753: ;}}
                dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1747.data_0)));
                seqFenceExit_0_sysvq0asl(fencedX60Qh_1750);}}
            ;
            returnLabelX60Qh_1751: ;}}
        returnLabelX60Qh_1746: ;}}
    exc_0_sysvq0asl = X60QexitExc_128;
    return result_73;}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_218;
  {
    {
      X60Qx_218 = (seq_0_Iotb7mc_alg6wab0a){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_1759: ;}}
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = reshape_1_bachjlq201(X60Qx_217.fld_1, X60Qx_218);
  if  (X60QcanRaise_0.fld_0) {
    result_73.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_129 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1769 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_1769) {
              NB8 X60QxX60Qh_1770 = arcDec_0_sysvq0asl((&(*destX60Qh_1769).r_00));
              if  (X60QxX60Qh_1770) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1769).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1769);}
              ;}
            ;
            returnLabelX60Qh_1771: ;}}
        returnLabelX60Qh_1768: ;}}
    {
      {
        if  ((!(X60Qx_218.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_1773 = IL64(0);
            XC2QXB4QlxX60Qh_1774: ;
            NB8 fencedX60Qh_1775;
            {
              {
                fencedX60Qh_1775 = NIM_FALSE;
                returnLabelX60Qh_1778: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_218.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_1775);}}
        ;
        returnLabelX60Qh_1776: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1781 = X60Qx_217.fld_1;
          {
            if  (destX60Qh_1781) {
              NB8 X60QxX60Qh_1782 = arcDec_0_sysvq0asl((&(*destX60Qh_1781).r_00));
              if  (X60QxX60Qh_1782) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1781).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1781);}
              ;}
            ;
            returnLabelX60Qh_1783: ;}}
        returnLabelX60Qh_1780: ;}}
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1786 = X60Qx_216.fld_1;
          {
            if  (destX60Qh_1786) {
              NB8 X60QxX60Qh_1787 = arcDec_0_sysvq0asl((&(*destX60Qh_1786).r_00));
              if  (X60QxX60Qh_1787) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1786).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1786);}
              ;}
            ;
            returnLabelX60Qh_1788: ;}}
        returnLabelX60Qh_1785: ;}}
    {
      {
        {
          seq_0_Iotb7mc_alg6wab0a sX60Qh_1791 = places_2.fld_1;
          {
            if  ((!(sX60Qh_1791.data_0 == NIM_NIL))) {
              {
                NI64 iX60Qh_1792 = IL64(0);
                XC2QXB4QlxX60Qh_1793: ;
                NB8 fencedX60Qh_1794;
                {
                  {
                    fencedX60Qh_1794 = NIM_FALSE;
                    returnLabelX60Qh_1797: ;}}
                dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1791.data_0)));
                seqFenceExit_0_sysvq0asl(fencedX60Qh_1794);}}
            ;
            returnLabelX60Qh_1795: ;}}
        returnLabelX60Qh_1790: ;}}
    {
      {
        eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_214.fld_1);
        returnLabelX60Qh_1799: ;}}
    exc_0_sysvq0asl = X60QexitExc_129;
    return result_73;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_37 = (&result_73.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i((*X60Qlhs_37));
  (*X60Qlhs_37) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1800 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_1800) = NIM_NIL;
      returnLabelX60Qh_1801: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_130 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i(X60QcanRaise_0);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_218);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i(X60Qx_217);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i(X60Qx_216);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_ranycqv8i(places_2);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49zimvvd1_0_ranycqv8i(X60Qx_214);
  exc_0_sysvq0asl = X60QexitExc_130;
  return result_73;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm choice_8_ranycqv8i(X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* rng_58, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_6, openArray_0_Ij9i6zj_alg6wab0a size_21, NB8 replace_9){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_74;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i((&result_74));
  result_74.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 X60Qx_219 = among_0_ranycqv8i(x_6);
  if  (X60Qx_219.fld_0) {
    result_74.fld_0 = X60Qx_219.fld_0;
    return result_74;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 X60Qx_220 = count_0_ranycqv8i(size_21);
  if  (X60Qx_220.fld_0) {
    result_74.fld_0 = X60Qx_220.fld_0;
    return result_74;}
  ;
  seq_0_Izimvvd1_ans73xenm X60Qx_221 = newSeqUninit_0_I02czk9X60Qbody_0_ranycqv8i(IL64(0));
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 places_3 = chosen_0_ranycqv8i(rng_58, X60Qx_219.fld_1, X60Qx_220.fld_1, replace_9, X60Qx_221, NIM_FALSE);
  if  (places_3.fld_0) {
    result_74.fld_0 = places_3.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_131 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_ranycqv8i(places_3);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_221);
    exc_0_sysvq0asl = X60QexitExc_131;
    return result_74;}
  ;
  Backend_0_dis5o5k5u1 X60Qx_222 = backend_1_bachjlq201(x_6);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_223 = indexArray_0_ranycqv8i(places_3.fld_1, X60Qx_222);
  if  (X60Qx_223.fld_0) {
    result_74.fld_0 = X60Qx_223.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_132 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i(X60Qx_223);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_ranycqv8i(places_3);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_221);
    exc_0_sysvq0asl = X60QexitExc_132;
    return result_74;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_224 = take_0_bachjlq201(x_6, X60Qx_223.fld_1, IL64(0));
  if  (X60Qx_224.fld_0) {
    result_74.fld_0 = X60Qx_224.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_133 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i(X60Qx_224);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i(X60Qx_223);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_ranycqv8i(places_3);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_221);
    exc_0_sysvq0asl = X60QexitExc_133;
    return result_74;}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_225 = atQ_2_Ia7a1h51_bachjlq201(size_21);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = reshape_1_bachjlq201(X60Qx_224.fld_1, X60Qx_225);
  if  (X60QcanRaise_0.fld_0) {
    result_74.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_134 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i(X60QcanRaise_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_225);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i(X60Qx_224);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i(X60Qx_223);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_ranycqv8i(places_3);
    eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_221);
    exc_0_sysvq0asl = X60QexitExc_134;
    return result_74;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_38 = (&result_74.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i((*X60Qlhs_38));
  (*X60Qlhs_38) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_135 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i(X60QcanRaise_0);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_225);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i(X60Qx_224);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i(X60Qx_223);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_ranycqv8i(places_3);
  eQdestroy_1_Ittbaxj1_ans73xenm(X60Qx_221);
  exc_0_sysvq0asl = X60QexitExc_135;
  return result_74;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm choice_9_ranycqv8i(X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* rng_59, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_7, openArray_0_Ij9i6zj_alg6wab0a size_22, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* p_9, NB8 replace_10){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_75;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i((&result_75));
  result_75.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 X60Qx_226 = among_0_ranycqv8i(x_7);
  if  (X60Qx_226.fld_0) {
    result_75.fld_0 = X60Qx_226.fld_0;
    return result_75;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 X60Qx_227 = count_0_ranycqv8i(size_22);
  if  (X60Qx_227.fld_0) {
    result_75.fld_0 = X60Qx_227.fld_0;
    return result_75;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 X60Qx_228 = among_0_ranycqv8i(x_7);
  if  (X60Qx_228.fld_0) {
    result_75.fld_0 = X60Qx_228.fld_0;
    return result_75;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49zimvvd1_fou1hvkhq X60Qx_229 = checked_0_ranycqv8i(p_9, X60Qx_228.fld_1);
  if  (X60Qx_229.fld_0) {
    result_75.fld_0 = X60Qx_229.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_136 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49zimvvd1_0_ranycqv8i(X60Qx_229);
    exc_0_sysvq0asl = X60QexitExc_136;
    return result_75;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 places_4 = chosen_0_ranycqv8i(rng_59, X60Qx_226.fld_1, X60Qx_227.fld_1, replace_10, X60Qx_229.fld_1, NIM_TRUE);
  if  (places_4.fld_0) {
    result_75.fld_0 = places_4.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_137 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_ranycqv8i(places_4);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49zimvvd1_0_ranycqv8i(X60Qx_229);
    exc_0_sysvq0asl = X60QexitExc_137;
    return result_75;}
  ;
  Backend_0_dis5o5k5u1 X60Qx_230 = backend_1_bachjlq201(x_7);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_231 = indexArray_0_ranycqv8i(places_4.fld_1, X60Qx_230);
  if  (X60Qx_231.fld_0) {
    result_75.fld_0 = X60Qx_231.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_138 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i(X60Qx_231);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_ranycqv8i(places_4);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49zimvvd1_0_ranycqv8i(X60Qx_229);
    exc_0_sysvq0asl = X60QexitExc_138;
    return result_75;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60Qx_232 = take_0_bachjlq201(x_7, X60Qx_231.fld_1, IL64(0));
  if  (X60Qx_232.fld_0) {
    result_75.fld_0 = X60Qx_232.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_139 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i(X60Qx_232);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i(X60Qx_231);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_ranycqv8i(places_4);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49zimvvd1_0_ranycqv8i(X60Qx_229);
    exc_0_sysvq0asl = X60QexitExc_139;
    return result_75;}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_233 = atQ_2_Ia7a1h51_bachjlq201(size_22);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = reshape_1_bachjlq201(X60Qx_232.fld_1, X60Qx_233);
  if  (X60QcanRaise_0.fld_0) {
    result_75.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_140 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i(X60QcanRaise_0);
    eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_233);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i(X60Qx_232);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i(X60Qx_231);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_ranycqv8i(places_4);
    eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49zimvvd1_0_ranycqv8i(X60Qx_229);
    exc_0_sysvq0asl = X60QexitExc_140;
    return result_75;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_39 = (&result_75.fld_1);
  eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i((*X60Qlhs_39));
  (*X60Qlhs_39) = X60QcanRaise_0.fld_1;
  eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i((&X60QcanRaise_0.fld_1));
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_141 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i(X60QcanRaise_0);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_233);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i(X60Qx_232);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i(X60Qx_231);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_ranycqv8i(places_4);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49zimvvd1_0_ranycqv8i(X60Qx_229);
  exc_0_sysvq0asl = X60QexitExc_141;
  return result_75;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm choice_10_ranycqv8i(X60Qt_0_IArefSX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_con0ljxz8* rng_60, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* x_8, NI64 size_23, NB8 replace_11){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm result_76;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1804 = (&(*(&result_76)).fld_1);
        {
          (*destX60Qh_1804) = NIM_NIL;
          returnLabelX60Qh_1805: ;}}
      returnLabelX60Qh_1803: ;}}
  result_76.fld_0 = IL64(0);
  seq_0_Iotb7mc_alg6wab0a X60Qx_234 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
    .a = {
      size_23}}
  );
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_235;
  {
    {
      NI64* X60QxX60Qh_1808;
      {
        {
          X60QxX60Qh_1808 = (*(&X60Qx_234)).data_0;
          returnLabelX60Qh_1812: ;}}
      X60Qx_235 = (openArray_0_Ij9i6zj_alg6wab0a){
        .a_0 = X60QxX60Qh_1808, .len_0 = (*(&X60Qx_234)).len_0}
      ;
      returnLabelX60Qh_1809: ;}}
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm X60QcanRaise_0 = choice_8_ranycqv8i(rng_60, x_8, X60Qx_235, replace_11);
  if  (X60QcanRaise_0.fld_0) {
    result_76.fld_0 = X60QcanRaise_0.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_142 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1815 = X60QcanRaise_0.fld_1;
          {
            if  (destX60Qh_1815) {
              NB8 X60QxX60Qh_1816 = arcDec_0_sysvq0asl((&(*destX60Qh_1815).r_00));
              if  (X60QxX60Qh_1816) {
                eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1815).d_00);
                deallocFixed_0_sysvq0asl(destX60Qh_1815);}
              ;}
            ;
            returnLabelX60Qh_1817: ;}}
        returnLabelX60Qh_1814: ;}}
    {
      {
        if  ((!(X60Qx_234.data_0 == NIM_NIL))) {
          {
            NI64 iX60Qh_1819 = IL64(0);
            XC2QXB4QlxX60Qh_1820: ;
            NB8 fencedX60Qh_1821;
            {
              {
                fencedX60Qh_1821 = NIM_FALSE;
                returnLabelX60Qh_1824: ;}}
            dealloc_1_sysvq0asl(((void*)((void*)X60Qx_234.data_0)));
            seqFenceExit_0_sysvq0asl(fencedX60Qh_1821);}}
        ;
        returnLabelX60Qh_1822: ;}}
    exc_0_sysvq0asl = X60QexitExc_142;
    return result_76;}
  ;
  X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** X60Qlhs_40 = (&result_76.fld_1);
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1825 = (*X60Qlhs_40);
    {
      if  (destX60Qh_1825) {
        NB8 X60QxX60Qh_1826 = arcDec_0_sysvq0asl((&(*destX60Qh_1825).r_00));
        if  (X60QxX60Qh_1826) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1825).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_1825);}
        ;}
      ;
      returnLabelX60Qh_1827: ;}}
  (*X60Qlhs_40) = X60QcanRaise_0.fld_1;
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_1828 = (&X60QcanRaise_0.fld_1);
    {
      (*destX60Qh_1828) = NIM_NIL;
      returnLabelX60Qh_1829: ;}}
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_143 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_1832 = X60QcanRaise_0.fld_1;
        {
          if  (destX60Qh_1832) {
            NB8 X60QxX60Qh_1833 = arcDec_0_sysvq0asl((&(*destX60Qh_1832).r_00));
            if  (X60QxX60Qh_1833) {
              eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_1832).d_00);
              deallocFixed_0_sysvq0asl(destX60Qh_1832);}
            ;}
          ;
          returnLabelX60Qh_1834: ;}}
      returnLabelX60Qh_1831: ;}}
  {
    {
      if  ((!(X60Qx_234.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_1836 = IL64(0);
          XC2QXB4QlxX60Qh_1837: ;
          NB8 fencedX60Qh_1838;
          {
            {
              fencedX60Qh_1838 = NIM_FALSE;
              returnLabelX60Qh_1841: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)X60Qx_234.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_1838);}}
      ;
      returnLabelX60Qh_1839: ;}}
  exc_0_sysvq0asl = X60QexitExc_143;
  return result_76;}
static inline void putQ_8_Ikew20y_ranycqv8i(seq_0_Igsxz3n_proukbwr2* s_19, NI64 i_9, NU32 elem_7){
  if  ((!(i_9 < (*s_19).len_0))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I254376287442003950_bufycwoyy1)}
    );}
  ;
  if  ((!(IL64(0) <= i_9))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I5800680306735620323_bufycwoyy1)}
    );}
  ;
  {
    {
      (*s_19).data_0[i_9] = elem_7;
      returnLabelX60Qh_1885: ;}}}
seq_0_Igsxz3n_proukbwr2 newSeq_1_I0pmh1mX60Qbody_0_ranycqv8i(NI64 sizeX60Qb_33){
  seq_0_Igsxz3n_proukbwr2 result_82;
  if  (sizeX60Qb_33 == IL64(0)) {
    result_82 = (seq_0_Igsxz3n_proukbwr2){
      .len_0 = sizeX60Qb_33, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_0 = memSizeInBytes_0_Ioqvae11_proukbwr2(sizeX60Qb_33);
    void* X60Qx_238 = alloc_1_sysvq0asl(memSize_0);
    result_82 = (seq_0_Igsxz3n_proukbwr2){
      .len_0 = sizeX60Qb_33, .data_0 = ((NU32*)X60Qx_238)}
    ;
    if  ((!(result_82.data_0 == NIM_NIL))) {
      NI64 i_11 = IL64(0);
      if  (i_11 < sizeX60Qb_33) {
        while  (NIM_TRUE) {
          result_82.data_0[i_11] = ((NU32)0ull);
          i_11 = ((NI64)(i_11 + IL64(1)));
          if (!(i_11 < sizeX60Qb_33)) break;}}
      ;
      XC2QXB4Qlx_1: ;}
    else {
      result_82.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_0);}
    ;}
  ;
  return result_82;}
static inline seq_0_Iotb7mc_alg6wab0a newSeqUninit_0_I7whkjh1X60Qbody_0_ranycqv8i(NI64 sizeX60Qb_36){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Iotb7mc_alg6wab0a result_95;
  if  (sizeX60Qb_36 == IL64(0)) {
    result_95 = (seq_0_Iotb7mc_alg6wab0a){
      .len_0 = sizeX60Qb_36, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_2;
    {
      {
        NI64 X60QconstRefTempX60Qh_2058;
        LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qb_36, sizeof(NI64), &X60QconstRefTempX60Qh_2058);
        memSize_2 = X60QconstRefTempX60Qh_2058;
        if  (LENGC_OVF_) {
          goto XC2QXB4QctX60Qh_2060;}
        ;
        XC2QXB4QczX60Qh_2059: ;
        if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qb_36))) {
          goto XC2QXB4QceX60Qh_2061;}
        ;
        XC2QXB4QctX60Qh_2060: ;
        {
          memSize_2 = ((NI64)IL64(9223372036854775807));}
        XC2QXB4QceX60Qh_2061: ;
        returnLabelX60Qh_2062: ;}}
    void* X60Qx_262 = alloc_1_sysvq0asl(memSize_2);
    result_95 = (seq_0_Iotb7mc_alg6wab0a){
      .len_0 = sizeX60Qb_36, .data_0 = ((NI64*)X60Qx_262)}
    ;
    if  ((!(result_95.data_0 == NIM_NIL))) {
      string_0_sysvq0asl X60Qx_263 = (string_0_sysvq0asl){
        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
      ;}
    else {
      result_95.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_2);}
    ;}
  ;
  return result_95;}
seq_0_Izimvvd1_ans73xenm newSeq_1_I8d2i0y1X60Qbody_0_ranycqv8i(NI64 sizeX60Qb_39){
  seq_0_Izimvvd1_ans73xenm result_104;
  if  (sizeX60Qb_39 == IL64(0)) {
    result_104 = (seq_0_Izimvvd1_ans73xenm){
      .len_0 = sizeX60Qb_39, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_4 = memSizeInBytes_0_I9xmoo4_ans73xenm(sizeX60Qb_39);
    void* X60Qx_265 = alloc_1_sysvq0asl(memSize_4);
    result_104 = (seq_0_Izimvvd1_ans73xenm){
      .len_0 = sizeX60Qb_39, .data_0 = ((NF64*)X60Qx_265)}
    ;
    if  ((!(result_104.data_0 == NIM_NIL))) {
      NI64 i_19 = IL64(0);
      if  (i_19 < sizeX60Qb_39) {
        while  (NIM_TRUE) {
          result_104.data_0[i_19] = ((NF64)0.0);
          i_19 = ((NI64)(i_19 + IL64(1)));
          if (!(i_19 < sizeX60Qb_39)) break;}}
      ;
      XC2QXB4Qlx_1: ;}
    else {
      result_104.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_4);}
    ;}
  ;
  return result_104;}
static inline NF64* getQ_8_IcpmxdmX60Qbody_0_ranycqv8i(seq_0_Izimvvd1_ans73xenm* sX60Qb_36, NI64 iX60Qb_20){
  NF64* result_105;
  result_105 = (&(*sX60Qb_36).data_0[iX60Qb_20]);
  return result_105;}
static inline seq_0_Izimvvd1_ans73xenm newSeqUninit_0_I02czk9X60Qbody_0_ranycqv8i(NI64 sizeX60Qb_41){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Izimvvd1_ans73xenm result_110;
  if  (sizeX60Qb_41 == IL64(0)) {
    result_110 = (seq_0_Izimvvd1_ans73xenm){
      .len_0 = sizeX60Qb_41, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_5;
    {
      {
        NI64 X60QconstRefTempX60Qh_2118;
        LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qb_41, sizeof(NF64), &X60QconstRefTempX60Qh_2118);
        memSize_5 = X60QconstRefTempX60Qh_2118;
        if  (LENGC_OVF_) {
          goto XC2QXB4QctX60Qh_2120;}
        ;
        XC2QXB4QczX60Qh_2119: ;
        if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qb_41))) {
          goto XC2QXB4QceX60Qh_2121;}
        ;
        XC2QXB4QctX60Qh_2120: ;
        {
          memSize_5 = ((NI64)IL64(9223372036854775807));}
        XC2QXB4QceX60Qh_2121: ;
        returnLabelX60Qh_2122: ;}}
    void* X60Qx_269 = alloc_1_sysvq0asl(memSize_5);
    result_110 = (seq_0_Izimvvd1_ans73xenm){
      .len_0 = sizeX60Qb_41, .data_0 = ((NF64*)X60Qx_269)}
    ;
    if  ((!(result_110.data_0 == NIM_NIL))) {
      string_0_sysvq0asl X60Qx_270 = (string_0_sysvq0asl){
        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
      ;}
    else {
      result_110.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_5);}
    ;}
  ;
  return result_110;}
static inline NI64* getQ_11_I07krrj1X60Qbody_0_ranycqv8i(openArray_0_Ij9i6zj_alg6wab0a xX60Qb_18, NI64 idxX60Qb_2){
  NI64* result_112;
  result_112 = (&xX60Qb_18.a_0[idxX60Qb_2]);
  return result_112;}
static inline NF64* getQ_11_In0lw1jX60Qbody_0_ranycqv8i(openArray_0_I8jqt5c1_ask5c81m5 xX60Qb_19, NI64 idxX60Qb_3){
  NF64* result_135;
  result_135 = (&xX60Qb_19.a_0[idxX60Qb_3]);
  return result_135;}
void eQdestroyQ_SX52andomX53tateX2eX4fbjX2e0X2eranycqv8i_0_ranycqv8i(RandomState_Obj_0_ranycqv8i* dest_0){
  {
    seq_0_Igsxz3n_proukbwr2 sX60Qh_2295 = (*dest_0).key_0;
    {
      if  ((!(sX60Qh_2295.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_2296 = IL64(0);
          XC2QXB4QlxX60Qh_2297: ;
          NB8 fencedX60Qh_2298;
          {
            {
              fencedX60Qh_2298 = NIM_FALSE;
              returnLabelX60Qh_2301: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_2295.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_2298);}}
      ;
      returnLabelX60Qh_2299: ;}}}
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** destX60Qh_2394 = (&(*dest_0).fld_1);
    {
      (*destX60Qh_2394) = NIM_NIL;
      returnLabelX60Qh_2395: ;}}}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm dest_0){
  {
    X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* destX60Qh_2396 = dest_0.fld_1;
    {
      if  (destX60Qh_2396) {
        NB8 X60QxX60Qh_2397 = arcDec_0_sysvq0asl((&(*destX60Qh_2396).r_00));
        if  (X60QxX60Qh_2397) {
          eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*destX60Qh_2396).d_00);
          deallocFixed_0_sysvq0asl(destX60Qh_2396);}
        ;}
      ;
      returnLabelX60Qh_2398: ;}}}
void eQdestroyQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* dest_0){
  if  (dest_0) {
    NB8 X60Qx_0 = arcDec_0_sysvq0asl((&(*dest_0).r_00));
    if  (X60Qx_0) {
      eQdestroyQ_SX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_dis5o5k5u1((*dest_0).d_00);
      deallocFixed_0_sysvq0asl(dest_0);}
    ;}
  ;}
void eQwasmovedQ_ArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_0_ranycqv8i(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm** dest_0){
  (*dest_0) = NIM_NIL;}
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_ranycqv8i(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm* dest_0){
  eQwasmovedQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*dest_0).fld_1));}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_ranycqv8i(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm* dest_0){
  eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*dest_0).fld_1));}
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49zimvvd1_0_ranycqv8i(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49zimvvd1_fou1hvkhq* dest_0){
  {
    seq_0_Izimvvd1_ans73xenm* sX60Qh_2399 = (&(*dest_0).fld_1);
    {
      (*sX60Qh_2399).len_0 = IL64(0);
      (*sX60Qh_2399).data_0 = NIM_NIL;
      returnLabelX60Qh_2400: ;}}}
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_ranycqv8i(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201* dest_0){
  {
    seq_0_Iotb7mc_alg6wab0a* sX60Qh_2401 = (&(*dest_0).fld_1);
    {
      (*sX60Qh_2401).len_0 = IL64(0);
      (*sX60Qh_2401).data_0 = NIM_NIL;
      returnLabelX60Qh_2402: ;}}}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_ranycqv8i(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 dest_0){
  {
    seq_0_Iotb7mc_alg6wab0a sX60Qh_2403 = dest_0.fld_1;
    {
      if  ((!(sX60Qh_2403.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_2404 = IL64(0);
          XC2QXB4QlxX60Qh_2405: ;
          NB8 fencedX60Qh_2406;
          {
            {
              fencedX60Qh_2406 = NIM_FALSE;
              returnLabelX60Qh_2409: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_2403.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_2406);}}
      ;
      returnLabelX60Qh_2407: ;}}}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49zimvvd1_0_ranycqv8i(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49zimvvd1_fou1hvkhq dest_0){
  {
    seq_0_Izimvvd1_ans73xenm sX60Qh_2410 = dest_0.fld_1;
    {
      if  ((!(sX60Qh_2410.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_2411 = IL64(0);
          XC2QXB4QlxX60Qh_2412: ;
          NB8 fencedX60Qh_2413;
          {
            {
              fencedX60Qh_2413 = NIM_FALSE;
              returnLabelX60Qh_2416: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_2410.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_2413);}}
      ;
      returnLabelX60Qh_2414: ;}}}
static inline NU32* getQ_8_I1luqda1_proukbwr2(seq_0_Igsxz3n_proukbwr2* s_52, NI64 i_87){
  if  ((!(i_87 < (*s_52).len_0))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
    );}
  ;
  if  ((!(IL64(0) <= i_87))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
    );}
  ;
  NU32* resultX60Qwres_0;
  {
    {
      resultX60Qwres_0 = (&(*(&(*s_52))).data_0[i_87]);
      returnLabelX60Qh_768: ;}}
  return resultX60Qwres_0;}
static inline NI64 len_3_I3cga53_proukbwr2(seq_0_Igsxz3n_proukbwr2 s_53){
  NI64 result_88;
  result_88 = s_53.len_0;
  return result_88;}
static inline NI64 nimCheckDiv(NI64 d_0){
  NI64 result_238;
  result_238 = d_0;
  if  (result_238 == ((NI64)IL64(0))) {
    {
      panic_0_sysvq0asl((string_0_sysvq0asl){
        .bytes_0 = 8028074707559998718ull, .more_0 = (&strlit_0_I6183454302388661071_sysvq0asl)}
      );}}
  ;
  return result_238;}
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
static inline NI64 len_6_I1j98r6_ans73xenm(openArray_0_Ij9i6zj_alg6wab0a a_25){
  NI64 result_72;
  result_72 = a_25.len_0;
  return result_72;}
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
static inline void eQwasMoved_1_Ia0kll01_alg6wab0a(seq_0_Iotb7mc_alg6wab0a* s_8){
  (*s_8).len_0 = IL64(0);
  (*s_8).data_0 = NIM_NIL;}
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
static inline NI64 len_3_I12oavy1_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_15){
  NI64 result_13;
  result_13 = s_15.len_0;
  return result_13;}
static inline void eQwasMoved_1_Iu8y1ro1_ans73xenm(seq_0_Izimvvd1_ans73xenm* s_41){
  (*s_41).len_0 = IL64(0);
  (*s_41).data_0 = NIM_NIL;}
static inline NI64 len_3_I9o6asf_ans73xenm(seq_0_Izimvvd1_ans73xenm s_49){
  NI64 result_89;
  result_89 = s_49.len_0;
  return result_89;}
static inline void putQ_8_I2kr6wk1_con0ljxz8(seq_0_Izimvvd1_ans73xenm* s_78, NI64 i_22, NF64 elem_20){
  if  ((!(i_22 < (*s_78).len_0))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I254376287442003950_bufycwoyy1)}
    );}
  ;
  if  ((!(IL64(0) <= i_22))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I5800680306735620323_bufycwoyy1)}
    );}
  ;
  {
    {
      (*s_78).data_0[i_22] = elem_20;
      returnLabelX60Qh_805: ;}}}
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
static inline NI64 len_6_Ikw51oq1_ask5c81m5(openArray_0_I8jqt5c1_ask5c81m5 a_16){
  NI64 result_110;
  result_110 = a_16.len_0;
  return result_110;}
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
static inline NI64 memSizeInBytes_0_Ioqvae11_proukbwr2(NI64 size_36){
  NB8 LENGC_OVF_ = NIM_FALSE;
  NI64 result_111;
  NI64 X60QconstRefTemp_0;
  LENGC_OVF_ = __builtin_mul_overflow(size_36, sizeof(NU32), &X60QconstRefTemp_0);
  result_111 = X60QconstRefTemp_0;
  if  (LENGC_OVF_) {
    goto XC2QXB4Qct_1;}
  ;
  XC2QXB4Qcz_3: ;
  if  ((!(((NI64)IL64(4611686018427387903)) < size_36))) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qct_1: ;
  {
    result_111 = ((NI64)IL64(9223372036854775807));}
  XC2QXB4Qce_2: ;
  return result_111;}
static inline NI64 memSizeInBytes_0_I9xmoo4_ans73xenm(NI64 size_14){
  NB8 LENGC_OVF_ = NIM_FALSE;
  NI64 result_96;
  NI64 X60QconstRefTemp_0;
  LENGC_OVF_ = __builtin_mul_overflow(size_14, sizeof(NF64), &X60QconstRefTemp_0);
  result_96 = X60QconstRefTemp_0;
  if  (LENGC_OVF_) {
    goto XC2QXB4Qct_1;}
  ;
  XC2QXB4Qcz_3: ;
  if  ((!(((NI64)IL64(4611686018427387903)) < size_14))) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qct_1: ;
  {
    result_96 = ((NI64)IL64(9223372036854775807));}
  XC2QXB4Qce_2: ;
  return result_96;}
