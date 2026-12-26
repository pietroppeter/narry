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
typedef struct LongString_0_sysvq0asl LongString_0_sysvq0asl;
typedef struct LongString_0_sysvq0asl{
  NI64 fullLen_0;
  NI64 rc_0;
  NI64 capImpl_0;
  NC8 data_0[];}
LongString_0_sysvq0asl;
typedef struct string_0_sysvq0asl{
  NU64 bytes_0;
  LongString_0_sysvq0asl* more_0;}
string_0_sysvq0asl;
LongString_0_sysvq0asl const strlit_0_I17635501588136072355_whepogcrf = {
  .fullLen_0 = IL64(40893), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "narry-reference 1\012numpy 2.5.5\012function where\012case bool/3x4\012tol 0\012in condition bool 3,4 : 1 0 1 1 0 1 1 1 1 1 0 0\012in x1 bool 3,4 : 0 1 1 1 1 1 0 1 0 1 0 1\012in x2 bool 3,4 : 0 1 1 1 0 0 1 1 0 0 1 0\012out bool 3,4 : 0 1 1 1 0 1 0 1 0 1 1 0\012case bool/broadcast-values\012tol 0\012in condition bool 3,4 : 1 0 1 1 0 1 1 1 1 1 0 0\012in x1 bool 3,1 : 0 1 0\012in x2 bool 4 : 0 1 1 1\012out bool 3,4 : 0 1 0 0 0 1 1 1 0 0 1 1\012case bool/broadcast-condition\012tol 0\012in condition bool 4 : 1 0 1 1\012in x1 bool 3,4 : 0 1 1 1 1 1 0 1 0 1 0 1\012in x2 bool - : 0\012out bool 3,4 : 0 0 1 1 1 0 0 1 0 0 0 1\012case bool/all-broadcast\012tol 0\012in condition bool 3,1 : 1 0 1\012in x1 bool 4 : 0 1 1 1\012in x2 bool 1,1 : 0\012out bool 3,4 : 0 1 1 1 0 0 0 0 0 1 1 1\012case bool/transposed\012tol 0\012in condition bool 4,3 : 1 0 1 0 1 1 1 1 0 1 1 0\012in x1 bool 4,3 : 0 1 0 1 1 1 1 0 0 1 1 1\012in x2 bool 4,3 : 1 1 0 1 1 1 1 0 0 0 0 0\012out bool 4,3 : 0 1 0 1 1 1 1 0 0 1 1 0\012case int8/3x4\012tol 0\012in condition bool 3,4 : 1 1 0 1 0 0 1 0 0 0 1 0\012in x1 int8 3,4 : 127 -128 100 -93 -30 -96 70 70 95 -75 -78 18\012in x2 int8 3,4 : 127 -128 40 39 60 7 -91 -53 -27 48 59 -63\012out int8 3,4 : 127 -128 40 -93 60 7 70 -53 -27 48 -78 -63\012case int8/broadcast-values\012tol 0\012in condition bool 3,4 : 1 1 0 1 0 0 1 0 0 0 1 0\012in x1 int8 3,1 : 127 -30 95\012in x2 int8 4 : 127 -128 40 39\012out int8 3,4 : 127 127 40 127 127 -128 -30 39 127 -128 95 39\012case int8/broadcast-condition\012tol 0\012in condition bool 4 : 1 1 0 1\012in x1 int8 3,4 : 127 -128 100 -93 -30 -96 70 70 95 -75 -78 18\012in x2 int8 - : 127\012out int8 3,4 : 127 -128 127 -93 -30 -96 127 70 95 -75 127 18\012case int8/all-broadcast\012tol 0\012in condition bool 3,1 : 1 0 0\012in x1 int8 4 : 127 -128 100 -93\012in x2 int8 1,1 : 127\012out int8 3,4 : 127 -128 100 -93 127 127 127 127 127 127 127 127\012case int8/transposed\012tol 0\012in condition bool 4,3 : 1 0 0 1 0 0 0 1 1 1 0 0\012in x1 int8 4,3 : 127 -30 95 -128 -96 -75 100 70 -78 -93 70 18\012in x2 int8 4,3 : 39 -53 -63 40 -91 59 -128 7 48 127 60 -27\012out int8 4,3 : 127 -53 -63 -128 -91 59 -128 70 -78 -93 60 -27\012case int16/3x4\012tol 0\012in condition bool 3,4 : 1 0 0 1 0 1 0 1 1 0 1 0\012in x1 int16 3,4 : 32767 -32768 -6 40 -100 41 -58 33 17 -10 37 65\012in x2 int16 3,4 : 32767 -32768 -84 39 65 -65 48 -50 52 83 -12 59\012out int16 3,4 : 32767 -32768 -84 40 65 41 48 33 17 83 37 59\012case int16/broadcast-values\012tol 0\012in condition bool 3,4 : 1 0 0 1 0 1 0 1 1 0 1 0\012in x1 int16 3,1 : 32767 -100 17\012in x2 int16 4 : 32767 -32768 -84 39\012out int16 3,4 : 32767 -32768 -84 32767 32767 -100 -84 -100 17 -32768 17 39\012case int16/broadcast-condition\012tol 0\012in condition bool 4 : 1 0 0 1\012in x1 int16 3,4 : 32767 -32768 -6 40 -100 41 -58 33 17 -10 37 65\012in x2 int16 - : 32767\012out int16 3,4 : 32767 32767 32767 40 -100 32767 32767 33 17 32767 32767 65\012case int16/all-broadcast\012tol 0\012in condition bool 3,1 : 1 0 1\012in x1 int16 4 : 32767 -32768 -6 40\012in x2 int16 1,1 : 32767\012out int16 3,4 : 32767 -32768 -6 40 32767 32767 32767 32767 32767 -32768 -6 40\012case int16/transposed\012tol 0\012in condition bool 4,3 : 1 0 1 0 1 0 0 0 1 1 1 0\012in x1 int16 4,3 : 32767 -100 17 -32768 41 -10 -6 -58 37 40 33 65\012in x2 int16 4,3 : 39 -50 59 -84 48 -12 -32768 -65 83 32767 65 52\012out int16 4,3 : 32767 -50 17 -84 41 -12 -32768 -65 37 40 33 52\012case int32/3x4\012tol 0\012in condition bool 3,4 : 1 1 0 1 1 0 0 1 0 1 1 1\012in x1 int32 3,4 : 2147483647 -2147483648 31 77 -66 -57 13 2 95 44 -93 -84\012in x2 int32 3,4 : 2147483647 -2147483648 33 -66 -87 35 -21 79 -47 1 -47 76\012out int32 3,4 : 2147483647 -2147483648 33 77 -66 35 -21 2 -47 44 -93 -84\012case int32/broadcast-values\012tol 0\012in condition bool 3,4 : 1 1 0 1 1 0 0 1 0 1 1 1\012in x1 int32 3,1 : 2147483647 -66 95\012in x2 int32 4 : 2147483647 -2147483648 33 -66\012out int32 3,4 : 2147483647 2147483647 33 2147483647 -66 -2147483648 33 -66 2147483647 95 95 95\012case int32/broadcast-condition\012tol 0\012in condition bool 4 : 1 1 0 1\012in x1 int32 3,4 : 2147483647 -2147483648 31 77 -66 -57 13 2 95 44 -93 -84\012in x2 int32 - : 2147483647\012out int32 3,4 : 2147483647 -2147483648 2147483647 77 -66 -57 2147483647 2 95 44 2147483647 -84\012case int32/all-broadcast\012tol 0\012in condition bool 3,1 : 1 1 0\012in x1 int32 4 : 2147483647 -2147483648 31 77\012in x2 int32 1,1 : 2147483647\012out int32 3,4 : 2147483647 -2147483648 31 77 2147483647 -2147483648 31 77 2147483647 2147483647 2147483647 2147483647\012case int32/transposed\012tol 0\012in condition bool 4,3 : 1 1 0 1 0 1 0 0 1 1 1 1\012in x1 int32 4,3 : 2147483647 -66 95 -2147483648 -57 44 31 13 -93 77 2 -84\012in x2 int32 4,3 : -66 79 76 33 -21 -47 -2147483648 35 1 2147483647 -87 -47\012out int32 4,3 : 2147483647 -66 76 -2147483648 -21 44 -2147483648 35 -93 77 2 -84\012case int64/3x4\012tol 0\012in condition bool 3,4 : 1 0 1 0 1 0 1 1 0 1 0 1\012in x1 int64 3,4 : 9223372036854775807 -9223372036854775808 -43 73 20 -34 72 97 -39 -99 -91 24\012in x2 int64 3,4 : 9223372036854775807 -9223372036854775808 -53 37 -89 72 68 -74 52 -18 10 27\012out int64 3,4 : 9223372036854775807 -9223372036854775808 -43 37 20 72 72 97 52 -99 10 24\012case int64/broadcast-values\012tol 0\012in condition bool 3,4 : 1 0 1 0 1 0 1 1 0 1 0 1\012in x1 int64 3,1 : 9223372036854775807 20 -39\012in x2 int64 4 : 9223372036854775807 -9223372036854775808 -53 37\012out int64 3,4 : 9223372036854775807 -9223372036854775808 9223372036854775807 37 20 -9223372036854775808 20 20 9223372036854775807 -39 -53 -39\012case int64/broadcast-condition\012tol 0\012in condition bool 4 : 1 0 1 0\012in x1 int64 3,4 : 9223372036854775807 -9223372036854775808 -43 73 20 -34 72 97 -39 -99 -91 24\012in x2 int64 - : 9223372036854775807\012out int64 3,4 : 9223372036854775807 9223372036854775807 -43 9223372036854775807 20 9223372036854775807 72 9223372036854775807 -39 9223372036854775807 -91 9223372036854775807\012case int64/all-broadcast\012tol 0\012in condition bool 3,1 : 1 1 0\012in x1 int64 4 : 9223372036854775807 -9223372036854775808 -43 73\012in x2 int64 1,1 : 9223372036854775807\012out int64 3,4 : 9223372036854775807 -9223372036854775808 -43 73 9223372036854775807 -9223372036854775808 -43 73 9223372036854775807 9223372036854775807 9223372036854775807 9223372036854775807\012case int64/transposed\012tol 0\012in condition bool 4,3 : 1 1 0 0 0 1 1 1 0 0 1 1\012in x1 int64 4,3 : 9223372036854775807 20 -39 -9223372036854775808 -34 -99 -43 72 -91 73 97 24\012in x2 int64 4,3 : 37 -74 27 -53 68 10 -9223372036854775808 72 -18 9223372036854775807 -89 52\012out int64 4,3 : 9223372036854775807 20 27 -53 68 -99 -43 72 -18 9223372036854775807 97 24\012case uint8/3x4\012tol 0\012in condition bool 3,4 : 1 0 1 1 1 1 0 0 0 0 0 0\012in x1 uint8 3,4 : 255 0 49 39 2 37 1 54 87 82 60 78\012in x2 uint8 3,4 : 255 0 69 62 21 38 30 63 31 40 41 72\012out uint8 3,4 : 255 0 49 39 2 37 30 63 31 40 41 72\012case uint8/broadcast-values\012tol 0\012in condition bool 3,4 : 1 0 1 1 1 1 0 0 0 0 0 0\012in x1 uint8 3,1 : 255 2 87\012in x2 uint8 4 : 255 0 69 62\012out uint8 3,4 : 255 0 255 255 2 2 69 62 255 0 69 62\012case uint8/broadcast-condition\012tol 0\012in condition bool 4 : 1 0 1 1\012in x1 uint8 3,4 : 255 0 49 39 2 37 1 54 87 82 60 78\012in x2 uint8 - : 255\012out uint8 3,4 : 255 255 49 39 2 255 1 54 87 255 60 78\012case uint8/all-broadcast\012tol 0\012in condition bool 3,1 : 1 1 0\012in x1 uint8 4 : 255 0 49 39\012in x2 uint8 1,1 : 255\012out uint8 3,4 : 255 0 49 39 255 0 49 39 255 255 255 255\012case uint8/transposed\012tol 0\012in condition bool 4,3 : 1 1 0 0 1 0 1 0 0 1 0 0\012in x1 uint8 4,3 : 255 2 87 0 37 82 49 1 60 39 54 78\012in x2 uint8 4,3 : 62 63 72 69 30 41 0 38 40 255 21 31\012out uint8 4,3 : 255 2 72 69 37 41 49 38 40 39 21 31\012case uint16/3x4\012tol 0\012in condition bool 3,4 : 1 0 0 0 1 1 1 0 1 1 1 1\012in x1 uint16 3,4 : 65535 0 80 65 2 46 88 55 70 98 63 88\012in x2 uint16 3,4 : 65535 0 77 52 5 54 0 65 11 65 75 93\012out uint16 3,4 : 65535 0 77 52 2 46 88 65 70 98 63 88\012case uint16/broadcast-values\012tol 0\012in condition bool 3,4 : 1 0 0 0 1 1 1 0 1 1 1 1\012in x1 uint16 3,1 : 65535 2 70\012in x2 uint16 4 : 65535 0 77 52\012out uint16 3,4 : 65535 0 77 52 2 2 2 52 70 70 70 70\012case uint16/broadcast-condition\012tol 0\012in condition bool 4 : 1 0 0 0\012in x1 uint16 3,4 : 65535 0 80 65 2 46 88 55 70 98 63 88\012in x2 uint16 - : 65535\012out uint16 3,4 : 65535 65535 65535 65535 2 65535 65535 65535 70 65535 65535 65535\012case uint16/all-broadcast\012tol 0\012in condition bool 3,1 : 1 1 1\012in x1 uint16 4 : 65535 0 80 65\012in x2 uint16 1,1 : 65535\012out uint16 3,4 : 65535 0 80 65 65535 0 80 65 65535 0 80 65\012case uint16/transposed\012tol 0\012in condition bool 4,3 : 1 1 1 0 1 1 0 1 1 0 0 1\012in x1 uint16 4,3 : 65535 2 70 0 46 98 80 88 63 65 55 88\012in x2 uint16 4,3 : 52 65 93 77 0 75 0 54 65 65535 5 11\012out uint16 4,3 : 65535 2 70 77 46 98 0 88 63 65535 5 88\012case uint32/3x4\012tol 0\012in condition bool 3,4 : 0 0 1 1 1 1 1 1 0 1 1 1\012in x1 uint32 3,4 : 4294967295 0 26 60 48 2 74 78 15 2 39 15\012in x2 uint32 3,4 : 4294967295 0 46 55 100 89 32 64 36 39 55 4\012out uint32 3,4 : 4294967295 0 26 60 48 2 74 78 36 2 39 15\012case uint32/broadcast-values\012tol 0\012in condition bool 3,4 : 0 0 1 1 1 1 1 1 0 1 1 1\012in x1 uint32 3,1 : 4294967295 48 15\012in x2 uint32 4 : 4294967295 0 46 55\012out uint32 3,4 : 4294967295 0 4294967295 4294967295 48 48 48 48 4294967295 15 15 15\012case uint32/broadcast-condition\012tol 0\012in condition bool 4 : 0 0 1 1\012in x1 uint32 3,4 : 4294967295 0 26 60 48 2 74 78 15 2 39 15\012in x2 uint32 - : 4294967295\012out uint32 3,4 : 4294967295 4294967295 26 60 4294967295 4294967295 74 78 4294967295 4294967295 39 15\012case uint32/all-broadcast\012tol 0\012in condition bool 3,1 : 0 1 0\012in x1 uint32 4 : 4294967295 0 26 60\012in x2 uint32 1,1 : 4294967295\012out uint32 3,4 : 4294967295 4294967295 4294967295 4294967295 4294967295 0 26 60 4294967295 4294967295 4294967295 4294967295\012case uint32/transposed\012tol 0\012in condition bool 4,3 : 0 1 0 0 1 1 1 1 1 1 1 1\012in x1 uint32 4,3 : 4294967295 48 15 0 2 2 26 74 39 60 78 15\012in x2 uint32 4,3 : 55 64 4 46 32 55 0 89 39 4294967295 100 36\012out uint32 4,3 : 55 48 4 46 2 2 26 74 39 60 78 15\012case uint64/3x4\012tol 0\012in condition bool 3,4 : 1 1 1 1 0 0 1 0 1 1 0 0\012in x1 uint64 3,4 : 18446744073709551615 0 87 99 66 37 53 49 51 55 84 58\012in x2 uint64 3,4 : 18446744073709551615 0 91 63 82 18 48 29 74 87 51 27\012out uint64 3,4 : 18446744073709551615 0 87 99 82 18 53 29 51 55 51 27\012case uint64/broadcast-values\012tol 0\012in condition bool 3,4 : 1 1 1 1 0 0 1 0 1 1 0 0\012in x1 uint64 3,1 : 18446744073709551615 66 51\012in x2 uint64 4 : 18446744073709551615 0 91 63\012out uint64 3,4 : 18446744073709551615 18446744073709551615 18446744073709551615 18446744073709551615 18446744073709551615 0 66 63 51 51 91 63\012case uint64/broadcast-condition\012tol 0\012in condition bool 4 : 1 1 1 1\012in x1 uint64 3,4 : 18446744073709551615 0 87 99 66 37 53 49 51 55 84 58\012in x2 uint64 - : 18446744073709551615\012out uint64 3,4 : 18446744073709551615 0 87 99 66 37 53 49 51 55 84 58\012case uint64/all-broadcast\012tol 0\012in condition bool 3,1 : 1 0 1\012in x1 uint64 4 : 18446744073709551615 0 87 99\012in x2 uint64 1,1 : 18446744073709551615\012out uint64 3,4 : 18446744073709551615 0 87 99 18446744073709551615 18446744073709551615 18446744073709551615 18446744073709551615 18446744073709551615 0 87 99\012case uint64/transposed\012tol 0\012in condition bool 4,3 : 1 0 1 1 0 1 1 1 0 1 0 0\012in x1 uint64 4,3 : 18446744073709551615 66 51 0 37 55 87 53 84 99 49 58\012in x2 uint64 4,3 : 63 29 27 91 48 51 0 18 87 18446744073709551615 82 74\012out uint64 4,3 : 18446744073709551615 29 51 0 48 55 87 53 87 99 82 74\012case float32/3x4\012tol 0\012in condition bool 3,4 : 0 0 0 1 1 0 1 0 0 1 0 0\012in x1 float32 3,4 : 3f9c4f74 3f896865 bdc6d9dc bfa84dad bf7b2317 bf5745e3 bff9780e be3b6170 3fb7430d 3fed8c82 3f847111 bf556356\012in x2 float32 3,4 : 3f9f8955 bec2f094 3efa13f5 beacf980 bfa29da0 bf989b05 3e4ea391 bf3fc965 3f0cc566 3f84c16d 3da2ab35 bf9897e7\012out float32 3,4 : 3f9f8955 bec2f094 3efa13f5 bfa84dad bf7b2317 bf989b05 bff9780e bf3fc965 3f0cc566 3fed8c82 3da2ab35 bf9897e7\012case float32/broadcast-values\012tol 0\012in condition bool 3,4 : 0 0 0 1 1 0 1 0 0 1 0 0\012in x1 float32 3,1 : 3f9c4f74 bf7b2317 3fb7430d\012in x2 float32 4 : 3f9f8955 bec2f094 3efa13f5 beacf980\012out float32 3,4 : 3f9f8955 bec2f094 3efa13f5 3f9c4f74 bf7b2317 bec2f094 bf7b2317 beacf980 3f9f8955 3fb7430d 3efa13f5 beacf980\012case float32/broadcast-condition\012tol 0\012in condition bool 4 : 0 0 0 1\012in x1 float32 3,4 : 3f9c4f74 3f896865 bdc6d9dc bfa84dad bf7b2317 bf5745e3 bff9780e be3b6170 3fb7430d 3fed8c82 3f847111 bf556356\012in x2 float32 - : 3f9f8955\012out float32 3,4 : 3f9f8955 3f9f8955 3f9f8955 bfa84dad 3f9f8955 3f9f8955 3f9f8955 be3b6170 3f9f8955 3f9f8955 3f9f8955 bf556356\012case float32/all-broadcast\012tol 0\012in condition bool 3,1 : 0 1 0\012in x1 float32 4 : 3f9c4f74 3f896865 bdc6d9dc bfa84dad\012in x2 float32 1,1 : 3f9f8955\012out float32 3,4 : 3f9f8955 3f9f8955 3f9f8955 3f9f8955 3f9c4f74 3f896865 bdc6d9dc bfa84dad 3f9f8955 3f9f8955 3f9f8955 3f9f8955\012case float32/transposed\012tol 0\012in condition bool 4,3 : 0 1 0 0 0 1 0 1 0 1 0 0\012in x1 float32 4,3 : 3f9c4f74 bf7b2317 3fb7430d 3f896865 bf5745e3 3fed8c82 bdc6d9dc bff9780e 3f847111 bfa84dad be3b6170 bf556356\012in x2 float32 4,3 : beacf980 bf3fc965 bf9897e7 3efa13f5 3e4ea391 3da2ab35 bec2f094 bf989b05 3f84c16d 3f9f8955 bfa29da0 3f0cc566\012out float32 4,3 : beacf980 bf7b2317 bf9897e7 3efa13f5 3e4ea391 3fed8c82 bec2f094 bff9780e 3f84c16d bfa84dad bfa29da0 3f0cc566\012case float64/3x4\012tol 0\012in condition bool 3,4 : 1 0 0 0 1 0 0 0 1 0 0 1\012in x1 float64 3,4 : bff139600c311fe4 bfd7bcb09e9556d8 3ffe956273b98592 bfafb55334774500 bfa60b5d2c32dfc0 bfe36bd5d7108e28 3fe28acccfb936e0 bfe6f8cf2bd426e4 3fefd939cd8046f4 3fe301a92c0b1a2c bfcbab5b07b3fbc0 3fbac29e29e57260\012in x2 float64 3,4 : 3ffc85a00126bda0 bfdd509e1e65be40 3fdf4c38f7c1ac38 bfee41426f5b6d00 bffaa975fa696000 3ff07c62752140bc 3fcc65dd0375d5a0 bff2469449689d88 3fea9a49e7817ee0 3fe789196cf1e2a0 bfe83a857b62e004 3ff82500db89d4f8\012out float64 3,4 : bff139600c311fe4 bfdd509e1e65be40 3fdf4c38f7c1ac38 bfee41426f5b6d00 bfa60b5d2c32dfc0 3ff07c62752140bc 3fcc65dd0375d5a0 bff2469449689d88 3fefd939cd8046f4 3fe789196cf1e2a0 bfe83a857b62e004 3fbac29e29e57260\012case float64/broadcast-values\012tol 0\012in condition bool 3,4 : 1 0 0 0 1 0 0 0 1 0 0 1\012in x1 float64 3,1 : bff139600c311fe4 bfa60b5d2c32dfc0 3fefd939cd8046f4\012in x2 float64 4 : 3ffc85a00126bda0 bfdd509e1e65be40 3fdf4c38f7c1ac38 bfee41426f5b6d00\012out float64 3,4 : bff139600c311fe4 bfdd509e1e65be40 3fdf4c38f7c1ac38 bfee41426f5b6d00 bfa60b5d2c32dfc0 bfdd509e1e65be40 3fdf4c38f7c1ac38 bfee41426f5b6d00 3fefd939cd8046f4 bfdd509e1e65be40 3fdf4c38f7c1ac38 3fefd939cd8046f4\012case float64/broadcast-condition\012tol 0\012in condition bool 4 : 1 0 0 0\012in x1 float64 3,4 : bff139600c311fe4 bfd7bcb09e9556d8 3ffe956273b98592 bfafb55334774500 bfa60b5d2c32dfc0 bfe36bd5d7108e28 3fe28acccfb936e0 bfe6f8cf2bd426e4 3fefd939cd8046f4 3fe301a92c0b1a2c bfcbab5b07b3fbc0 3fbac29e29e57260\012in x2 float64 - : 3ffc85a00126bda0\012out float64 3,4 : bff139600c311fe4 3ffc85a00126bda0 3ffc85a00126bda0 3ffc85a00126bda0 bfa60b5d2c32dfc0 3ffc85a00126bda0 3ffc85a00126bda0 3ffc85a00126bda0 3fefd939cd8046f4 3ffc85a00126bda0 3ffc85a00126bda0 3ffc85a00126bda0\012case float64/all-broadcast\012tol 0\012in condition bool 3,1 : 1 1 1\012in x1 float64 4 : bff139600c311fe4 bfd7bcb09e9556d8 3ffe956273b98592 bfafb55334774500\012in x2 float64 1,1 : 3ffc85a00126bda0\012out float64 3,4 : bff139600c311fe4 bfd7bcb09e9556d8 3ffe956273b98592 bfafb55334774500 bff139600c311fe4 bfd7bcb09e9556d8 3ffe956273b98592 bfafb55334774500 bff139600c311fe4 bfd7bcb09e9556d8 3ffe956273b98592 bfafb55334774500\012case float64/transposed\012tol 0\012in condition bool 4,3 : 1 1 1 0 0 0 0 0 0 0 0 1\012in x1 float64 4,3 : bff139600c311fe4 bfa60b5d2c32dfc0 3fefd939cd8046f4 bfd7bcb09e9556d8 bfe36bd5d7108e28 3fe301a92c0b1a2c 3ffe956273b98592 3fe28acccfb936e0 bfcbab5b07b3fbc0 bfafb55334774500 bfe6f8cf2bd426e4 3fbac29e29e57260\012in x2 float64 4,3 : bfee41426f5b6d00 bff2469449689d88 3ff82500db89d4f8 3fdf4c38f7c1ac38 3fcc65dd0375d5a0 bfe83a857b62e004 bfdd509e1e65be40 3ff07c62752140bc 3fe789196cf1e2a0 3ffc85a00126bda0 bffaa975fa696000 3fea9a49e7817ee0\012out float64 4,3 : bff139600c311fe4 bfa60b5d2c32dfc0 3fefd939cd8046f4 3fdf4c38f7c1ac38 3fcc65dd0375d5a0 bfe83a857b62e004 bfdd509e1e65be40 3ff07c62752140bc 3fe789196cf1e2a0 3ffc85a00126bda0 bffaa975fa696000 3fbac29e29e57260\012case mixed/int8+float32\012tol 0\012in condition bool 3 : 1 0 1\012in x1 int8 3 : 127 -128 -6\012in x2 float32 3 : bfb8dfa4 3f1ac2e3 3eb75c0a\012out float32 3 : 42fe0000 3f1ac2e3 c0c00000\012case mixed/bool+uint8\012tol 0\012in condition bool 3 : 1 0 1\012in x1 bool 3 : 1 1 0\012in x2 uint8 3 : 255 0 27\012out uint8 3 : 1 0 0\012case empty\012tol 0\012in condition bool 0,3 :\012in x1 float64 0,3 :\012in x2 float64 3 : 0000000000000000 0000000000000000 0000000000000000\012out float64 0,3 :\012case number/bool/array-3\012tol 0\012in condition bool 3,4 : 1 0 1 1 0 1 1 1 1 1 0 0\012in x1 bool 3,4 : 0 1 1 1 1 1 0 1 0 1 0 1\012arg x2 int 3\012out int64 3,4 : 0 3 1 1 3 1 0 1 0 1 3 3\012case number/bool/3-array\012tol 0\012in condition bool 3,4 : 1 0 1 1 0 1 1 1 1 1 0 0\012arg x1 int 3\012in x2 bool 3,4 : 0 1 1 1 1 1 0 1 0 1 0 1\012out int64 3,4 : 3 1 3 3 1 3 3 3 3 3 0 1\012case number/bool/array-0.3\012tol 0\012in condition bool 3,4 : 1 0 1 1 0 1 1 1 1 1 0 0\012in x1 bool 3,4 : 0 1 1 1 1 1 0 1 0 1 0 1\012arg x2 float 3fd3333333333333\012out float64 3,4 : 0000000000000000 3fd3333333333333 3ff0000000000000 3ff0000000000000 3fd3333333333333 3ff0000000000000 0000000000000000 3ff0000000000000 0000000000000000 3ff0000000000000 3fd3333333333333 3fd3333333333333\012case number/bool/0.3-array\012tol 0\012in condition bool 3,4 : 1 0 1 1 0 1 1 1 1 1 0 0\012arg x1 float 3fd3333333333333\012in x2 bool 3,4 : 0 1 1 1 1 1 0 1 0 1 0 1\012out float64 3,4 : 3fd3333333333333 3ff0000000000000 3fd3333333333333 3fd3333333333333 3ff0000000000000 3fd3333333333333 3fd3333333333333 3fd3333333333333 3fd3333333333333 3fd3333333333333 0000000000000000 3ff0000000000000\012case number/bool/array-True\012tol 0\012in condition bool 3,4 : 1 0 1 1 0 1 1 1 1 1 0 0\012in x1 bool 3,4 : 0 1 1 1 1 1 0 1 0 1 0 1\012arg x2 bool 1\012out bool 3,4 : 0 1 1 1 1 1 0 1 0 1 1 1\012case number/bool/True-array\012tol 0\012in condition bool 3,4 : 1 0 1 1 0 1 1 1 1 1 0 0\012arg x1 bool 1\012in x2 bool 3,4 : 0 1 1 1 1 1 0 1 0 1 0 1\012out bool 3,4 : 1 1 1 1 1 1 1 1 1 1 0 1\012case number/int8/array-3\012tol 0\012in condition bool 3,4 : 1 1 0 1 0 0 1 0 0 0 1 0\012in x1 int8 3,4 : 127 -128 100 -93 -30 -96 70 70 95 -75 -78 18\012arg x2 int 3\012out int8 3,4 : 127 -128 3 -93 3 3 70 3 3 3 -78 3\012case number/int8/3-array\012tol 0\012in condition bool 3,4 : 1 1 0 1 0 0 1 0 0 0 1 0\012arg x1 int 3\012in x2 int8 3,4 : 127 -128 100 -93 -30 -96 70 70 95 -75 -78 18\012out int8 3,4 : 3 3 100 3 -30 -96 3 70 95 -75 3 18\012case number/int8/array-0.3\012tol 0\012in condition bool 3,4 : 1 1 0 1 0 0 1 0 0 0 1 0\012in x1 int8 3,4 : 127 -128 100 -93 -30 -96 70 70 95 -75 -78 18\012arg x2 float 3fd3333333333333\012out float64 3,4 : 405fc00000000000 c060000000000000 3fd3333333333333 c057400000000000 3fd3333333333333 3fd3333333333333 4051800000000000 3fd3333333333333 3fd3333333333333 3fd3333333333333 c053800000000000 3fd3333333333333\012case number/int8/0.3-array\012tol 0\012in condition bool 3,4 : 1 1 0 1 0 0 1 0 0 0 1 0\012arg x1 float 3fd3333333333333\012in x2 int8 3,4 : 127 -128 100 -93 -30 -96 70 70 95 -75 -78 18\012out float64 3,4 : 3fd3333333333333 3fd3333333333333 4059000000000000 3fd3333333333333 c03e000000000000 c058000000000000 3fd3333333333333 4051800000000000 4057c00000000000 c052c00000000000 3fd3333333333333 4032000000000000\012case number/int8/array-True\012tol 0\012in condition bool 3,4 : 1 1 0 1 0 0 1 0 0 0 1 0\012in x1 int8 3,4 : 127 -128 100 -93 -30 -96 70 70 95 -75 -78 18\012arg x2 bool 1\012out int8 3,4 : 127 -128 1 -93 1 1 70 1 1 1 -78 1\012case number/int8/True-array\012tol 0\012in condition bool 3,4 : 1 1 0 1 0 0 1 0 0 0 1 0\012arg x1 bool 1\012in x2 int8 3,4 : 127 -128 100 -93 -30 -96 70 70 95 -75 -78 18\012out int8 3,4 : 1 1 100 1 -30 -96 1 70 95 -75 1 18\012case number/int16/array-3\012tol 0\012in condition bool 3,4 : 1 0 0 1 0 1 0 1 1 0 1 0\012in x1 int16 3,4 : 32767 -32768 -6 40 -100 41 -58 33 17 -10 37 65\012arg x2 int 3\012out int16 3,4 : 32767 3 3 40 3 41 3 33 17 3 37 3\012case number/int16/3-array\012tol 0\012in condition bool 3,4 : 1 0 0 1 0 1 0 1 1 0 1 0\012arg x1 int 3\012in x2 int16 3,4 : 32767 -32768 -6 40 -100 41 -58 33 17 -10 37 65\012out int16 3,4 : 3 -32768 -6 3 -100 3 -58 3 3 -10 3 65\012case number/int16/array-0.3\012tol 0\012in condition bool 3,4 : 1 0 0 1 0 1 0 1 1 0 1 0\012in x1 int16 3,4 : 32767 -32768 -6 40 -100 41 -58 33 17 -10 37 65\012arg x2 float 3fd3333333333333\012out float64 3,4 : 40dfffc000000000 3fd3333333333333 3fd3333333333333 4044000000000000 3fd3333333333333 4044800000000000 3fd3333333333333 4040800000000000 4031000000000000 3fd3333333333333 4042800000000000 3fd3333333333333\012case number/int16/0.3-array\012tol 0\012in condition bool 3,4 : 1 0 0 1 0 1 0 1 1 0 1 0\012arg x1 float 3fd3333333333333\012in x2 int16 3,4 : 32767 -32768 -6 40 -100 41 -58 33 17 -10 37 65\012out float64 3,4 : 3fd3333333333333 c0e0000000000000 c018000000000000 3fd3333333333333 c059000000000000 3fd3333333333333 c04d000000000000 3fd3333333333333 3fd3333333333333 c024000000000000 3fd3333333333333 4050400000000000\012case number/int16/array-True\012tol 0\012in condition bool 3,4 : 1 0 0 1 0 1 0 1 1 0 1 0\012in x1 int16 3,4 : 32767 -32768 -6 40 -100 41 -58 33 17 -10 37 65\012arg x2 bool 1\012out int16 3,4 : 32767 1 1 40 1 41 1 33 17 1 37 1\012case number/int16/True-array\012tol 0\012in condition bool 3,4 : 1 0 0 1 0 1 0 1 1 0 1 0\012arg x1 bool 1\012in x2 int16 3,4 : 32767 -32768 -6 40 -100 41 -58 33 17 -10 37 65\012out int16 3,4 : 1 -32768 -6 1 -100 1 -58 1 1 -10 1 65\012case number/int32/array-3\012tol 0\012in condition bool 3,4 : 1 1 0 1 1 0 0 1 0 1 1 1\012in x1 int32 3,4 : 2147483647 -2147483648 31 77 -66 -57 13 2 95 44 -93 -84\012arg x2 int 3\012out int32 3,4 : 2147483647 -2147483648 3 77 -66 3 3 2 3 44 -93 -84\012case number/int32/3-array\012tol 0\012in condition bool 3,4 : 1 1 0 1 1 0 0 1 0 1 1 1\012arg x1 int 3\012in x2 int32 3,4 : 2147483647 -2147483648 31 77 -66 -57 13 2 95 44 -93 -84\012out int32 3,4 : 3 3 31 3 3 -57 13 3 95 3 3 3\012case number/int32/array-0.3\012tol 0\012in condition bool 3,4 : 1 1 0 1 1 0 0 1 0 1 1 1\012in x1 int32 3,4 : 2147483647 -2147483648 31 77 -66 -57 13 2 95 44 -93 -84\012arg x2 float 3fd3333333333333\012out float64 3,4 : 41dfffffffc00000 c1e0000000000000 3fd3333333333333 4053400000000000 c050800000000000 3fd3333333333333 3fd3333333333333 4000000000000000 3fd3333333333333 4046000000000000 c057400000000000 c055000000000000\012case number/int32/0.3-array\012tol 0\012in condition bool 3,4 : 1 1 0 1 1 0 0 1 0 1 1 1\012arg x1 float 3fd3333333333333\012in x2 int32 3,4 : 2147483647 -2147483648 31 77 -66 -57 13 2 95 44 -93 -84\012out float64 3,4 : 3fd3333333333333 3fd3333333333333 403f000000000000 3fd3333333333333 3fd3333333333333 c04c800000000000 402a000000000000 3fd3333333333333 4057c00000000000 3fd3333333333333 3fd3333333333333 3fd3333333333333\012case number/int32/array-True\012tol 0\012in condition bool 3,4 : 1 1 0 1 1 0 0 1 0 1 1 1\012in x1 int32 3,4 : 2147483647 -2147483648 31 77 -66 -57 13 2 95 44 -93 -84\012arg x2 bool 1\012out int32 3,4 : 2147483647 -2147483648 1 77 -66 1 1 2 1 44 -93 -84\012case number/int32/True-array\012tol 0\012in condition bool 3,4 : 1 1 0 1 1 0 0 1 0 1 1 1\012arg x1 bool 1\012in x2 int32 3,4 : 2147483647 -2147483648 31 77 -66 -57 13 2 95 44 -93 -84\012out int32 3,4 : 1 1 31 1 1 -57 13 1 95 1 1 1\012case number/int64/array-3\012tol 0\012in condition bool 3,4 : 1 0 1 0 1 0 1 1 0 1 0 1\012in x1 int64 3,4 : 9223372036854775807 -9223372036854775808 -43 73 20 -34 72 97 -39 -99 -91 24\012arg x2 int 3\012out int64 3,4 : 9223372036854775807 3 -43 3 20 3 72 97 3 -99 3 24\012case number/int64/3-array\012tol 0\012in condition bool 3,4 : 1 0 1 0 1 0 1 1 0 1 0 1\012arg x1 int 3\012in x2 int64 3,4 : 9223372036854775807 -9223372036854775808 -43 73 20 -34 72 97 -39 -99 -91 24\012out int64 3,4 : 3 -9223372036854775808 3 73 3 -34 3 3 -39 3 -91 3\012case number/int64/array-0.3\012tol 0\012in condition bool 3,4 : 1 0 1 0 1 0 1 1 0 1 0 1\012in x1 int64 3,4 : 9223372036854775807 -9223372036854775808 -43 73 20 -34 72 97 -39 -99 -91 24\012arg x2 float 3fd3333333333333\012out float64 3,4 : 43e0000000000000 3fd3333333333333 c045800000000000 3fd3333333333333 4034000000000000 3fd3333333333333 4052000000000000 4058400000000000 3fd3333333333333 c058c00000000000 3fd3333333333333 4038000000000000\012case number/int64/0.3-array\012tol 0\012in condition bool 3,4 : 1 0 1 0 1 0 1 1 0 1 0 1\012arg x1 float 3fd3333333333333\012in x2 int64 3,4 : 9223372036854775807 -9223372036854775808 -43 73 20 -34 72 97 -39 -99 -91 24\012out float64 3,4 : 3fd3333333333333 c3e0000000000000 3fd3333333333333 4052400000000000 3fd3333333333333 c041000000000000 3fd3333333333333 3fd3333333333333 c043800000000000 3fd3333333333333 c056c00000000000 3fd3333333333333\012case number/int64/array-True\012tol 0\012in condition bool 3,4 : 1 0 1 0 1 0 1 1 0 1 0 1\012in x1 int64 3,4 : 9223372036854775807 -9223372036854775808 -43 73 20 -34 72 97 -39 -99 -91 24\012arg x2 bool 1\012out int64 3,4 : 9223372036854775807 1 -43 1 20 1 72 97 1 -99 1 24\012case number/int64/True-array\012tol 0\012in condition bool 3,4 : 1 0 1 0 1 0 1 1 0 1 0 1\012arg x1 bool 1\012in x2 int64 3,4 : 9223372036854775807 -9223372036854775808 -43 73 20 -34 72 97 -39 -99 -91 24\012out int64 3,4 : 1 -9223372036854775808 1 73 1 -34 1 1 -39 1 -91 1\012case number/uint8/array-3\012tol 0\012in condition bool 3,4 : 1 0 1 1 1 1 0 0 0 0 0 0\012in x1 uint8 3,4 : 255 0 49 39 2 37 1 54 87 82 60 78\012arg x2 int 3\012out uint8 3,4 : 255 3 49 39 2 37 3 3 3 3 3 3\012case number/uint8/3-array\012tol 0\012in condition bool 3,4 : 1 0 1 1 1 1 0 0 0 0 0 0\012arg x1 int 3\012in x2 uint8 3,4 : 255 0 49 39 2 37 1 54 87 82 60 78\012out uint8 3,4 : 3 0 3 3 3 3 1 54 87 82 60 78\012case number/uint8/array-0.3\012tol 0\012in condition bool 3,4 : 1 0 1 1 1 1 0 0 0 0 0 0\012in x1 uint8 3,4 : 255 0 49 39 2 37 1 54 87 82 60 78\012arg x2 float 3fd3333333333333\012out float64 3,4 : 406fe00000000000 3fd3333333333333 4048800000000000 4043800000000000 4000000000000000 4042800000000000 3fd3333333333333 3fd3333333333333 3fd3333333333333 3fd3333333333333 3fd3333333333333 3fd3333333333333\012case number/uint8/0.3-array\012tol 0\012in condition bool 3,4 : 1 0 1 1 1 1 0 0 0 0 0 0\012arg x1 float 3fd3333333333333\012in x2 uint8 3,4 : 255 0 49 39 2 37 1 54 87 82 60 78\012out float64 3,4 : 3fd3333333333333 0000000000000000 3fd3333333333333 3fd3333333333333 3fd3333333333333 3fd3333333333333 3ff0000000000000 404b000000000000 4055c00000000000 4054800000000000 404e000000000000 4053800000000000\012case number/uint8/array-True\012tol 0\012in condition bool 3,4 : 1 0 1 1 1 1 0 0 0 0 0 0\012in x1 uint8 3,4 : 255 0 49 39 2 37 1 54 87 82 60 78\012arg x2 bool 1\012out uint8 3,4 : 255 1 49 39 2 37 1 1 1 1 1 1\012case number/uint8/True-array\012tol 0\012in condition bool 3,4 : 1 0 1 1 1 1 0 0 0 0 0 0\012arg x1 bool 1\012in x2 uint8 3,4 : 255 0 49 39 2 37 1 54 87 82 60 78\012out uint8 3,4 : 1 0 1 1 1 1 1 54 87 82 60 78\012case number/uint16/array-3\012tol 0\012in condition bool 3,4 : 1 0 0 0 1 1 1 0 1 1 1 1\012in x1 uint16 3,4 : 65535 0 80 65 2 46 88 55 70 98 63 88\012arg x2 int 3\012out uint16 3,4 : 65535 3 3 3 2 46 88 3 70 98 63 88\012case number/uint16/3-array\012tol 0\012in condition bool 3,4 : 1 0 0 0 1 1 1 0 1 1 1 1\012arg x1 int 3\012in x2 uint16 3,4 : 65535 0 80 65 2 46 88 55 70 98 63 88\012out uint16 3,4 : 3 0 80 65 3 3 3 55 3 3 3 3\012case number/uint16/array-0.3\012tol 0\012in condition bool 3,4 : 1 0 0 0 1 1 1 0 1 1 1 1\012in x1 uint16 3,4 : 65535 0 80 65 2 46 88 55 70 98 63 88\012arg x2 float 3fd3333333333333\012out float64 3,4 : 40efffe000000000 3fd3333333333333 3fd3333333333333 3fd3333333333333 4000000000000000 4047000000000000 4056000000000000 3fd3333333333333 4051800000000000 4058800000000000 404f800000000000 4056000000000000\012case number/uint16/0.3-array\012tol 0\012in condition bool 3,4 : 1 0 0 0 1 1 1 0 1 1 1 1\012arg x1 float 3fd3333333333333\012in x2 uint16 3,4 : 65535 0 80 65 2 46 88 55 70 98 63 88\012out float64 3,4 : 3fd3333333333333 0000000000000000 4054000000000000 4050400000000000 3fd3333333333333 3fd3333333333333 3fd3333333333333 404b800000000000 3fd3333333333333 3fd3333333333333 3fd3333333333333 3fd3333333333333\012case number/uint16/array-True\012tol 0\012in condition bool 3,4 : 1 0 0 0 1 1 1 0 1 1 1 1\012in x1 uint16 3,4 : 65535 0 80 65 2 46 88 55 70 98 63 88\012arg x2 bool 1\012out uint16 3,4 : 65535 1 1 1 2 46 88 1 70 98 63 88\012case number/uint16/True-array\012tol 0\012in condition bool 3,4 : 1 0 0 0 1 1 1 0 1 1 1 1\012arg x1 bool 1\012in x2 uint16 3,4 : 65535 0 80 65 2 46 88 55 70 98 63 88\012out uint16 3,4 : 1 0 80 65 1 1 1 55 1 1 1 1\012case number/uint32/array-3\012tol 0\012in condition bool 3,4 : 0 0 1 1 1 1 1 1 0 1 1 1\012in x1 uint32 3,4 : 4294967295 0 26 60 48 2 74 78 15 2 39 15\012arg x2 int 3\012out uint32 3,4 : 3 3 26 60 48 2 74 78 3 2 39 15\012case number/uint32/3-array\012tol 0\012in condition bool 3,4 : 0 0 1 1 1 1 1 1 0 1 1 1\012arg x1 int 3\012in x2 uint32 3,4 : 4294967295 0 26 60 48 2 74 78 15 2 39 15\012out uint32 3,4 : 4294967295 0 3 3 3 3 3 3 15 3 3 3\012case number/uint32/array-0.3\012tol 0\012in condition bool 3,4 : 0 0 1 1 1 1 1 1 0 1 1 1\012in x1 uint32 3,4 : 4294967295 0 26 60 48 2 74 78 15 2 39 15\012arg x2 float 3fd3333333333333\012out float64 3,4 : 3fd3333333333333 3fd3333333333333 403a000000000000 404e000000000000 4048000000000000 4000000000000000 4052800000000000 4053800000000000 3fd3333333333333 4000000000000000 4043800000000000 402e000000000000\012case number/uint32/0.3-array\012tol 0\012in condition bool 3,4 : 0 0 1 1 1 1 1 1 0 1 1 1\012arg x1 float 3fd3333333333333\012in x2 uint32 3,4 : 4294967295 0 26 60 48 2 74 78 15 2 39 15\012out float64 3,4 : 41efffffffe00000 0000000000000000 3fd3333333333333 3fd3333333333333 3fd3333333333333 3fd3333333333333 3fd3333333333333 3fd3333333333333 402e000000000000 3fd3333333333333 3fd3333333333333 3fd3333333333333\012case number/uint32/array-True\012tol 0\012in condition bool 3,4 : 0 0 1 1 1 1 1 1 0 1 1 1\012in x1 uint32 3,4 : 4294967295 0 26 60 48 2 74 78 15 2 39 15\012arg x2 bool 1\012out uint32 3,4 : 1 1 26 60 48 2 74 78 1 2 39 15\012case number/uint32/True-array\012tol 0\012in condition bool 3,4 : 0 0 1 1 1 1 1 1 0 1 1 1\012arg x1 bool 1\012in x2 uint32 3,4 : 4294967295 0 26 60 48 2 74 78 15 2 39 15\012out uint32 3,4 : 4294967295 0 1 1 1 1 1 1 15 1 1 1\012case number/uint64/array-3\012tol 0\012in condition bool 3,4 : 1 1 1 1 0 0 1 0 1 1 0 0\012in x1 uint64 3,4 : 18446744073709551615 0 87 99 66 37 53 49 51 55 84 58\012arg x2 int 3\012out uint64 3,4 : 18446744073709551615 0 87 99 3 3 53 3 51 55 3 3\012case number/uint64/3-array\012tol 0\012in condition bool 3,4 : 1 1 1 1 0 0 1 0 1 1 0 0\012arg x1 int 3\012in x2 uint64 3,4 : 18446744073709551615 0 87 99 66 37 53 49 51 55 84 58\012out uint64 3,4 : 3 3 3 3 66 37 3 49 3 3 84 58\012case number/uint64/array-0.3\012tol 0\012in condition bool 3,4 : 1 1 1 1 0 0 1 0 1 1 0 0\012in x1 uint64 3,4 : 18446744073709551615 0 87 99 66 37 53 49 51 55 84 58\012arg x2 float 3fd3333333333333\012out float64 3,4 : 43f0000000000000 0000000000000000 4055c00000000000 4058c00000000000 3fd3333333333333 3fd3333333333333 404a800000000000 3fd3333333333333 4049800000000000 404b800000000000 3fd3333333333333 3fd3333333333333\012case number/uint64/0.3-array\012tol 0\012in condition bool 3,4 : 1 1 1 1 0 0 1 0 1 1 0 0\012arg x1 float 3fd3333333333333\012in x2 uint64 3,4 : 18446744073709551615 0 87 99 66 37 53 49 51 55 84 58\012out float64 3,4 : 3fd3333333333333 3fd3333333333333 3fd3333333333333 3fd3333333333333 4050800000000000 4042800000000000 3fd3333333333333 4048800000000000 3fd3333333333333 3fd3333333333333 4055000000000000 404d000000000000\012case number/uint64/array-True\012tol 0\012in condition bool 3,4 : 1 1 1 1 0 0 1 0 1 1 0 0\012in x1 uint64 3,4 : 18446744073709551615 0 87 99 66 37 53 49 51 55 84 58\012arg x2 bool 1\012out uint64 3,4 : 18446744073709551615 0 87 99 1 1 53 1 51 55 1 1\012case number/uint64/True-array\012tol 0\012in condition bool 3,4 : 1 1 1 1 0 0 1 0 1 1 0 0\012arg x1 bool 1\012in x2 uint64 3,4 : 18446744073709551615 0 87 99 66 37 53 49 51 55 84 58\012out uint64 3,4 : 1 1 1 1 66 37 1 49 1 1 84 58\012case number/float32/array-3\012tol 0\012in condition bool 3,4 : 0 0 0 1 1 0 1 0 0 1 0 0\012in x1 float32 3,4 : 3f9c4f74 3f896865 bdc6d9dc bfa84dad bf7b2317 bf5745e3 bff9780e be3b6170 3fb7430d 3fed8c82 3f847111 bf556356\012arg x2 int 3\012out float32 3,4 : 40400000 40400000 40400000 bfa84dad bf7b2317 40400000 bff9780e 40400000 40400000 3fed8c82 40400000 40400000\012case number/float32/3-array\012tol 0\012in condition bool 3,4 : 0 0 0 1 1 0 1 0 0 1 0 0\012arg x1 int 3\012in x2 float32 3,4 : 3f9c4f74 3f896865 bdc6d9dc bfa84dad bf7b2317 bf5745e3 bff9780e be3b6170 3fb7430d 3fed8c82 3f847111 bf556356\012out float32 3,4 : 3f9c4f74 3f896865 bdc6d9dc 40400000 40400000 bf5745e3 40400000 be3b6170 3fb7430d 40400000 3f847111 bf556356\012case number/float32/array-0.3\012tol 0\012in condition bool 3,4 : 0 0 0 1 1 0 1 0 0 1 0 0\012in x1 float32 3,4 : 3f9c4f74 3f896865 bdc6d9dc bfa84dad bf7b2317 bf5745e3 bff9780e be3b6170 3fb7430d 3fed8c82 3f847111 bf556356\012arg x2 float 3fd3333333333333\012out float32 3,4 : 3e99999a 3e99999a 3e99999a bfa84dad bf7b2317 3e99999a bff9780e 3e99999a 3e99999a 3fed8c82 3e99999a 3e99999a\012case number/float32/0.3-array\012tol 0\012in condition bool 3,4 : 0 0 0 1 1 0 1 0 0 1 0 0\012arg x1 float 3fd3333333333333\012in x2 float32 3,4 : 3f9c4f74 3f896865 bdc6d9dc bfa84dad bf7b2317 bf5745e3 bff9780e be3b6170 3fb7430d 3fed8c82 3f847111 bf556356\012out float32 3,4 : 3f9c4f74 3f896865 bdc6d9dc 3e99999a 3e99999a bf5745e3 3e99999a be3b6170 3fb7430d 3e99999a 3f847111 bf556356\012case number/float32/array-True\012tol 0\012in condition bool 3,4 : 0 0 0 1 1 0 1 0 0 1 0 0\012in x1 float32 3,4 : 3f9c4f74 3f896865 bdc6d9dc bfa84dad bf7b2317 bf5745e3 bff9780e be3b6170 3fb7430d 3fed8c82 3f847111 bf556356\012arg x2 bool 1\012out float32 3,4 : 3f800000 3f800000 3f800000 bfa84dad bf7b2317 3f800000 bff9780e 3f800000 3f800000 3fed8c82 3f800000 3f800000\012case number/float32/True-array\012tol 0\012in condition bool 3,4 : 0 0 0 1 1 0 1 0 0 1 0 0\012arg x1 bool 1\012in x2 float32 3,4 : 3f9c4f74 3f896865 bdc6d9dc bfa84dad bf7b2317 bf5745e3 bff9780e be3b6170 3fb7430d 3fed8c82 3f847111 bf556356\012out float32 3,4 : 3f9c4f74 3f896865 bdc6d9dc 3f800000 3f800000 bf5745e3 3f800000 be3b6170 3fb7430d 3f800000 3f847111 bf556356\012case number/float64/array-3\012tol 0\012in condition bool 3,4 : 1 0 0 0 1 0 0 0 1 0 0 1\012in x1 float64 3,4 : bff139600c311fe4 bfd7bcb09e9556d8 3ffe956273b98592 bfafb55334774500 bfa60b5d2c32dfc0 bfe36bd5d7108e28 3fe28acccfb936e0 bfe6f8cf2bd426e4 3fefd939cd8046f4 3fe301a92c0b1a2c bfcbab5b07b3fbc0 3fbac29e29e57260\012arg x2 int 3\012out float64 3,4 : bff139600c311fe4 4008000000000000 4008000000000000 4008000000000000 bfa60b5d2c32dfc0 4008000000000000 4008000000000000 4008000000000000 3fefd939cd8046f4 4008000000000000 4008000000000000 3fbac29e29e57260\012case number/float64/3-array\012tol 0\012in condition bool 3,4 : 1 0 0 0 1 0 0 0 1 0 0 1\012arg x1 int 3\012in x2 float64 3,4 : bff139600c311fe4 bfd7bcb09e9556d8 3ffe956273b98592 bfafb55334774500 bfa60b5d2c32dfc0 bfe36bd5d7108e28 3fe28acccfb936e0 bfe6f8cf2bd426e4 3fefd939cd8046f4 3fe301a92c0b1a2c bfcbab5b07b3fbc0 3fbac29e29e57260\012out float64 3,4 : 4008000000000000 bfd7bcb09e9556d8 3ffe956273b98592 bfafb55334774500 4008000000000000 bfe36bd5d7108e28 3fe28acccfb936e0 bfe6f8cf2bd426e4 4008000000000000 3fe301a92c0b1a2c bfcbab5b07b3fbc0 4008000000000000\012case number/float64/array-0.3\012tol 0\012in condition bool 3,4 : 1 0 0 0 1 0 0 0 1 0 0 1\012in x1 float64 3,4 : bff139600c311fe4 bfd7bcb09e9556d8 3ffe956273b98592 bfafb55334774500 bfa60b5d2c32dfc0 bfe36bd5d7108e28 3fe28acccfb936e0 bfe6f8cf2bd426e4 3fefd939cd8046f4 3fe301a92c0b1a2c bfcbab5b07b3fbc0 3fbac29e29e57260\012arg x2 float 3fd3333333333333\012out float64 3,4 : bff139600c311fe4 3fd3333333333333 3fd3333333333333 3fd3333333333333 bfa60b5d2c32dfc0 3fd3333333333333 3fd3333333333333 3fd3333333333333 3fefd939cd8046f4 3fd3333333333333 3fd3333333333333 3fbac29e29e57260\012case number/float64/0.3-array\012tol 0\012in condition bool 3,4 : 1 0 0 0 1 0 0 0 1 0 0 1\012arg x1 float 3fd3333333333333\012in x2 float64 3,4 : bff139600c311fe4 bfd7bcb09e9556d8 3ffe956273b98592 bfafb55334774500 bfa60b5d2c32dfc0 bfe36bd5d7108e28 3fe28acccfb936e0 bfe6f8cf2bd426e4 3fefd939cd8046f4 3fe301a92c0b1a2c bfcbab5b07b3fbc0 3fbac29e29e57260\012out float64 3,4 : 3fd3333333333333 bfd7bcb09e9556d8 3ffe956273b98592 bfafb55334774500 3fd3333333333333 bfe36bd5d7108e28 3fe28acccfb936e0 bfe6f8cf2bd426e4 3fd3333333333333 3fe301a92c0b1a2c bfcbab5b07b3fbc0 3fd3333333333333\012case number/float64/array-True\012tol 0\012in condition bool 3,4 : 1 0 0 0 1 0 0 0 1 0 0 1\012in x1 float64 3,4 : bff139600c311fe4 bfd7bcb09e9556d8 3ffe956273b98592 bfafb55334774500 bfa60b5d2c32dfc0 bfe36bd5d7108e28 3fe28acccfb936e0 bfe6f8cf2bd426e4 3fefd939cd8046f4 3fe301a92c0b1a2c bfcbab5b07b3fbc0 3fbac29e29e57260\012arg x2 bool 1\012out float64 3,4 : bff139600c311fe4 3ff0000000000000 3ff0000000000000 3ff0000000000000 bfa60b5d2c32dfc0 3ff0000000000000 3ff0000000000000 3ff0000000000000 3fefd939cd8046f4 3ff0000000000000 3ff0000000000000 3fbac29e29e57260\012case number/float64/True-array\012tol 0\012in condition bool 3,4 : 1 0 0 0 1 0 0 0 1 0 0 1\012arg x1 bool 1\012in x2 float64 3,4 : bff139600c311fe4 bfd7bcb09e9556d8 3ffe956273b98592 bfafb55334774500 bfa60b5d2c32dfc0 bfe36bd5d7108e28 3fe28acccfb936e0 bfe6f8cf2bd426e4 3fefd939cd8046f4 3fe301a92c0b1a2c bfcbab5b07b3fbc0 3fbac29e29e57260\012out float64 3,4 : 3ff0000000000000 bfd7bcb09e9556d8 3ffe956273b98592 bfafb55334774500 3ff0000000000000 bfe36bd5d7108e28 3fe28acccfb936e0 bfe6f8cf2bd426e4 3ff0000000000000 3fe301a92c0b1a2c bfcbab5b07b3fbc0 3ff0000000000000\012case number/1-0\012tol 0\012in condition bool 3,4 : 1 0 0 0 1 0 0 0 1 0 0 1\012arg x1 int 1\012arg x2 int 0\012out int64 3,4 : 1 0 0 0 1 0 0 0 1 0 0 1\012case number/1.5--0.0\012tol 0\012in condition bool 3,4 : 1 0 0 0 1 0 0 0 1 0 0 1\012arg x1 float 3ff8000000000000\012arg x2 float 8000000000000000\012out float64 3,4 : 3ff8000000000000 8000000000000000 8000000000000000 8000000000000000 3ff8000000000000 8000000000000000 8000000000000000 8000000000000000 3ff8000000000000 8000000000000000 8000000000000000 3ff8000000000000\012case number/True-False\012tol 0\012in condition bool 3,4 : 1 0 0 0 1 0 0 0 1 0 0 1\012arg x1 bool 1\012arg x2 bool 0\012out bool 3,4 : 1 0 0 0 1 0 0 0 1 0 0 1\012case complex128/3x4\012tol 0\012in condition bool 3,4 : 0 1 1 0 1 1 1 1 0 1 0 1\012in x1 complex128 3,4 : bff439a4e199abe6 bfceecfc02d08ee0 3ff7e9cb0e76bd0c 3ff3426ae2981ec6 3fe5b803f8d8817c bffa80de59fcb540 bffec34a412bab28 bfe2c67cc57f5e20 3fff0380d523151a bfe8fcddeab5069c 3fee4e33bd8043a4 3fbcbd8ab0bf0b00 3fd36238b7a70a50 bfea7bff18446804 3ff7e137e58624d4 3fff4fec2a19619c bfff971de15a2810 bff1ac7825631ea0 3fe9a315a6c5cabc 3ffa7e69a802da04 bfee4bceb7a2aa0c bfccf34b8bc0cb30 3ff2e63c5506c6ac 3fdb6288f8edeaa8\012in x2 complex128 3,4 : bff96abe317136e4 bff8a54073fcdc1a bff3079e4faa10f8 3fbdd2b8ea79dbc0 bfed998678d1166c 3fe23565561c6c0c 3fee56cd487cb914 bfe2b32c392ffe98 3ffe0b2e7a694b60 3fd67544bdf3f3c0 3ff6a50087bc40fa bff8c2f00f5181a6 bff0abd4624ee396 3fe2d3b2acd0c350 bfdd35df626c7c08 bfbd1c88919a92c0 3fc098748a77ace0 bffbc0930a1b5ad2 3fd22ea0edaab440 3fd8f26fe04700e0 3ff8c4f273f2e328 3fdaee3bc53d1c78 3ffec63444d51d3c bffbba9c126e4d68\012out complex128 3,4 : bff96abe317136e4 bff8a54073fcdc1a 3ff7e9cb0e76bd0c 3ff3426ae2981ec6 3fe5b803f8d8817c bffa80de59fcb540 3fee56cd487cb914 bfe2b32c392ffe98 3fff0380d523151a bfe8fcddeab5069c 3fee4e33bd8043a4 3fbcbd8ab0bf0b00 3fd36238b7a70a50 bfea7bff18446804 3ff7e137e58624d4 3fff4fec2a19619c 3fc098748a77ace0 bffbc0930a1b5ad2 3fe9a315a6c5cabc 3ffa7e69a802da04 3ff8c4f273f2e328 3fdaee3bc53d1c78 3ff2e63c5506c6ac 3fdb6288f8edeaa8\012case complex128/broadcast\012tol 0\012in condition bool 4 : 0 1 1 0\012in x1 complex128 3,4 : bff439a4e199abe6 bfceecfc02d08ee0 3ff7e9cb0e76bd0c 3ff3426ae2981ec6 3fe5b803f8d8817c bffa80de59fcb540 bffec34a412bab28 bfe2c67cc57f5e20 3fff0380d523151a bfe8fcddeab5069c 3fee4e33bd8043a4 3fbcbd8ab0bf0b00 3fd36238b7a70a50 bfea7bff18446804 3ff7e137e58624d4 3fff4fec2a19619c bfff971de15a2810 bff1ac7825631ea0 3fe9a315a6c5cabc 3ffa7e69a802da04 bfee4bceb7a2aa0c bfccf34b8bc0cb30 3ff2e63c5506c6ac 3fdb6288f8edeaa8\012in x2 complex128 3,1 : bff96abe317136e4 bff8a54073fcdc1a 3ffe0b2e7a694b60 3fd67544bdf3f3c0 3fc098748a77ace0 bffbc0930a1b5ad2\012out complex128 3,4 : bff96abe317136e4 bff8a54073fcdc1a 3ff7e9cb0e76bd0c 3ff3426ae2981ec6 3fe5b803f8d8817c bffa80de59fcb540 bff96abe317136e4 bff8a54073fcdc1a 3ffe0b2e7a694b60 3fd67544bdf3f3c0 3fee4e33bd8043a4 3fbcbd8ab0bf0b00 3fd36238b7a70a50 bfea7bff18446804 3ffe0b2e7a694b60 3fd67544bdf3f3c0 3fc098748a77ace0 bffbc0930a1b5ad2 3fe9a315a6c5cabc 3ffa7e69a802da04 bfee4bceb7a2aa0c bfccf34b8bc0cb30 3fc098748a77ace0 bffbc0930a1b5ad2\012case complex64/3x4\012tol 0\012in condition bool 3,4 : 0 1 1 0 1 1 0 0 1 0 1 0\012in x1 complex64 3,4 : bd6fe614 bfe8fa4f 3fc0f64e bfa6164d 3f13ea0a 3f4effdd bffe0346 bf459c5a 3ff3f099 bcc0bb5e 3fb76861 bf7af12f bfdc2314 bfc148e0 bf619fc7 3ea32246 3eb4b6ca bee408f0 bf8da10c bfbe1633 3efeba2a 3e5bba0c bec92707 bd5d5990\012in x2 complex64 3,4 : 3e82177b bee0f7d8 3ed10cc3 3f72a8a7 3faec34d bfc01ce6 3f25f0f1 be5c0396 3fc53f3f be183e1c bfce4adb bf84740b 3fb5634e bf1fcf80 3f303a77 3ff89788 3f1a25b3 be817555 bf8c16f9 bf5b06e9 bf516576 3f9de8fb 3f49c10d bfe44d96\012out complex64 3,4 : 3e82177b bee0f7d8 3fc0f64e bfa6164d 3f13ea0a 3f4effdd 3f25f0f1 be5c0396 3ff3f099 bcc0bb5e 3fb76861 bf7af12f 3fb5634e bf1fcf80 3f303a77 3ff89788 3eb4b6ca bee408f0 bf8c16f9 bf5b06e9 3efeba2a 3e5bba0c 3f49c10d bfe44d96\012case complex64/broadcast\012tol 0\012in condition bool 4 : 0 1 1 0\012in x1 complex64 3,4 : bd6fe614 bfe8fa4f 3fc0f64e bfa6164d 3f13ea0a 3f4effdd bffe0346 bf459c5a 3ff3f099 bcc0bb5e 3fb76861 bf7af12f bfdc2314 bfc148e0 bf619fc7 3ea32246 3eb4b6ca bee408f0 bf8da10c bfbe1633 3efeba2a 3e5bba0c bec92707 bd5d5990\012in x2 complex64 3,1 : 3e82177b bee0f7d8 3fc53f3f be183e1c 3f1a25b3 be817555\012out complex64 3,4 : 3e82177b bee0f7d8 3fc0f64e bfa6164d 3f13ea0a 3f4effdd 3e82177b bee0f7d8 3fc53f3f be183e1c 3fb76861 bf7af12f bfdc2314 bfc148e0 3fc53f3f be183e1c 3f1a25b3 be817555 bf8da10c bfbe1633 3efeba2a 3e5bba0c 3f1a25b3 be817555\012"}
;
string_0_sysvq0asl const whereCases_0_whepogcrf = {
  .bytes_0 = 8227365626727984894ull, .more_0 = (&strlit_0_I17635501588136072355_whepogcrf)}
;
