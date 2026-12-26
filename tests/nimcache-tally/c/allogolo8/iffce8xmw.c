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
LongString_0_sysvq0asl const strlit_0_I7770390889638413770_iffce8xmw = {
  .fullLen_0 = IL64(32745), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "narry-reference 1\012numpy 2.5.5\012function ifftshift\012case float64/1/axes-all\012tol 0\012in x float64 1 : 3fe05759cce61e64\012arg axes none\012out float64 1 : 3fe05759cce61e64\012case float64/1/axes-axis0\012tol 0\012in x float64 1 : 3fe05759cce61e64\012arg axes int 0\012out float64 1 : 3fe05759cce61e64\012case float64/1/axes-axis-1\012tol 0\012in x float64 1 : 3fe05759cce61e64\012arg axes int -1\012out float64 1 : 3fe05759cce61e64\012case float64/1/axes-axes0\012tol 0\012in x float64 1 : 3fe05759cce61e64\012arg axes ints 0\012out float64 1 : 3fe05759cce61e64\012case float64/4/axes-all\012tol 0\012in x float64 4 : 3fd891dd426b1860 bfb301c3f04db3c0 3fe154c1c2a80db0 bffe2344d4e3fce6\012arg axes none\012out float64 4 : 3fe154c1c2a80db0 bffe2344d4e3fce6 3fd891dd426b1860 bfb301c3f04db3c0\012case float64/4/axes-axis0\012tol 0\012in x float64 4 : 3fd891dd426b1860 bfb301c3f04db3c0 3fe154c1c2a80db0 bffe2344d4e3fce6\012arg axes int 0\012out float64 4 : 3fe154c1c2a80db0 bffe2344d4e3fce6 3fd891dd426b1860 bfb301c3f04db3c0\012case float64/4/axes-axis-1\012tol 0\012in x float64 4 : 3fd891dd426b1860 bfb301c3f04db3c0 3fe154c1c2a80db0 bffe2344d4e3fce6\012arg axes int -1\012out float64 4 : 3fe154c1c2a80db0 bffe2344d4e3fce6 3fd891dd426b1860 bfb301c3f04db3c0\012case float64/4/axes-axes0\012tol 0\012in x float64 4 : 3fd891dd426b1860 bfb301c3f04db3c0 3fe154c1c2a80db0 bffe2344d4e3fce6\012arg axes ints 0\012out float64 4 : 3fe154c1c2a80db0 bffe2344d4e3fce6 3fd891dd426b1860 bfb301c3f04db3c0\012case float64/5/axes-all\012tol 0\012in x float64 5 : bff79e58ec1af154 bff34dffcd99b0d2 bfcfd92cf1477a60 bff4c35f09bca928 3fc67373ecd0b560\012arg axes none\012out float64 5 : bfcfd92cf1477a60 bff4c35f09bca928 3fc67373ecd0b560 bff79e58ec1af154 bff34dffcd99b0d2\012case float64/5/axes-axis0\012tol 0\012in x float64 5 : bff79e58ec1af154 bff34dffcd99b0d2 bfcfd92cf1477a60 bff4c35f09bca928 3fc67373ecd0b560\012arg axes int 0\012out float64 5 : bfcfd92cf1477a60 bff4c35f09bca928 3fc67373ecd0b560 bff79e58ec1af154 bff34dffcd99b0d2\012case float64/5/axes-axis-1\012tol 0\012in x float64 5 : bff79e58ec1af154 bff34dffcd99b0d2 bfcfd92cf1477a60 bff4c35f09bca928 3fc67373ecd0b560\012arg axes int -1\012out float64 5 : bfcfd92cf1477a60 bff4c35f09bca928 3fc67373ecd0b560 bff79e58ec1af154 bff34dffcd99b0d2\012case float64/5/axes-axes0\012tol 0\012in x float64 5 : bff79e58ec1af154 bff34dffcd99b0d2 bfcfd92cf1477a60 bff4c35f09bca928 3fc67373ecd0b560\012arg axes ints 0\012out float64 5 : bfcfd92cf1477a60 bff4c35f09bca928 3fc67373ecd0b560 bff79e58ec1af154 bff34dffcd99b0d2\012case float64/3x4/axes-all\012tol 0\012in x float64 3,4 : 3fd5e6b280c686f8 bfdb9124d3cd9640 bfa5c67e91fa58c0 3ff8dc95466d1694 bfb703a9d684e300 3ff3ec7404429506 bfdcc69f11e3dcb0 bff27a7232004880 bffe3904506eec3e 3ff3f12351759e9e bff7e8c0dd8438ee bffdd32a082df186\012arg axes none\012out float64 3,4 : bfdcc69f11e3dcb0 bff27a7232004880 bfb703a9d684e300 3ff3ec7404429506 bff7e8c0dd8438ee bffdd32a082df186 bffe3904506eec3e 3ff3f12351759e9e bfa5c67e91fa58c0 3ff8dc95466d1694 3fd5e6b280c686f8 bfdb9124d3cd9640\012case float64/3x4/axes-axis0\012tol 0\012in x float64 3,4 : 3fd5e6b280c686f8 bfdb9124d3cd9640 bfa5c67e91fa58c0 3ff8dc95466d1694 bfb703a9d684e300 3ff3ec7404429506 bfdcc69f11e3dcb0 bff27a7232004880 bffe3904506eec3e 3ff3f12351759e9e bff7e8c0dd8438ee bffdd32a082df186\012arg axes int 0\012out float64 3,4 : bfb703a9d684e300 3ff3ec7404429506 bfdcc69f11e3dcb0 bff27a7232004880 bffe3904506eec3e 3ff3f12351759e9e bff7e8c0dd8438ee bffdd32a082df186 3fd5e6b280c686f8 bfdb9124d3cd9640 bfa5c67e91fa58c0 3ff8dc95466d1694\012case float64/3x4/axes-axis-1\012tol 0\012in x float64 3,4 : 3fd5e6b280c686f8 bfdb9124d3cd9640 bfa5c67e91fa58c0 3ff8dc95466d1694 bfb703a9d684e300 3ff3ec7404429506 bfdcc69f11e3dcb0 bff27a7232004880 bffe3904506eec3e 3ff3f12351759e9e bff7e8c0dd8438ee bffdd32a082df186\012arg axes int -1\012out float64 3,4 : bfa5c67e91fa58c0 3ff8dc95466d1694 3fd5e6b280c686f8 bfdb9124d3cd9640 bfdcc69f11e3dcb0 bff27a7232004880 bfb703a9d684e300 3ff3ec7404429506 bff7e8c0dd8438ee bffdd32a082df186 bffe3904506eec3e 3ff3f12351759e9e\012case float64/3x4/axes-axes0\012tol 0\012in x float64 3,4 : 3fd5e6b280c686f8 bfdb9124d3cd9640 bfa5c67e91fa58c0 3ff8dc95466d1694 bfb703a9d684e300 3ff3ec7404429506 bfdcc69f11e3dcb0 bff27a7232004880 bffe3904506eec3e 3ff3f12351759e9e bff7e8c0dd8438ee bffdd32a082df186\012arg axes ints 0\012out float64 3,4 : bfb703a9d684e300 3ff3ec7404429506 bfdcc69f11e3dcb0 bff27a7232004880 bffe3904506eec3e 3ff3f12351759e9e bff7e8c0dd8438ee bffdd32a082df186 3fd5e6b280c686f8 bfdb9124d3cd9640 bfa5c67e91fa58c0 3ff8dc95466d1694\012case float64/3x4/axes-axes0+1\012tol 0\012in x float64 3,4 : 3fd5e6b280c686f8 bfdb9124d3cd9640 bfa5c67e91fa58c0 3ff8dc95466d1694 bfb703a9d684e300 3ff3ec7404429506 bfdcc69f11e3dcb0 bff27a7232004880 bffe3904506eec3e 3ff3f12351759e9e bff7e8c0dd8438ee bffdd32a082df186\012arg axes ints 0,1\012out float64 3,4 : bfdcc69f11e3dcb0 bff27a7232004880 bfb703a9d684e300 3ff3ec7404429506 bff7e8c0dd8438ee bffdd32a082df186 bffe3904506eec3e 3ff3f12351759e9e bfa5c67e91fa58c0 3ff8dc95466d1694 3fd5e6b280c686f8 bfdb9124d3cd9640\012case float64/2x3x5/axes-all\012tol 0\012in x float64 2,3,5 : 3fecdb5175115784 bff2c1818a0c9456 bfe5a49f7c4da2cc 3ff3e6af94db60ac 3f72c2ec4f157400 3ff0af9276926b36 3fc4b31072d7ac40 3fb8ed8fe23045e0 3fd66e245a4eba80 3fefb6f269dfe20c 3fb7dff6c0f4cb60 bffb514948bfbe24 3ff44ef8876cc572 3ff9730a2873e3ee 3ff86f70dcc6719e bffe657572639a4a 3ff62855f5db9388 3fd14204094ab018 bfe647b09fb6262c 3fd6166736090580 bffce54a1bdf0768 3fc538619fe0eb40 bff07c458f6a502c bfd4a67a6ab729e8 3fdb9ade76007348 3fb7ff2c73ae1560 3fe9af53d32c8da4 bfea5e68e5f0d9e0 bff8ab4706c6977e bfed55c81389bea4\012arg axes none\012out float64 2,3,5 : bff07c458f6a502c bfd4a67a6ab729e8 3fdb9ade76007348 bffce54a1bdf0768 3fc538619fe0eb40 bfea5e68e5f0d9e0 bff8ab4706c6977e bfed55c81389bea4 3fb7ff2c73ae1560 3fe9af53d32c8da4 3fd14204094ab018 bfe647b09fb6262c 3fd6166736090580 bffe657572639a4a 3ff62855f5db9388 3fb8ed8fe23045e0 3fd66e245a4eba80 3fefb6f269dfe20c 3ff0af9276926b36 3fc4b31072d7ac40 3ff44ef8876cc572 3ff9730a2873e3ee 3ff86f70dcc6719e 3fb7dff6c0f4cb60 bffb514948bfbe24 bfe5a49f7c4da2cc 3ff3e6af94db60ac 3f72c2ec4f157400 3fecdb5175115784 bff2c1818a0c9456\012case float64/2x3x5/axes-axis0\012tol 0\012in x float64 2,3,5 : 3fecdb5175115784 bff2c1818a0c9456 bfe5a49f7c4da2cc 3ff3e6af94db60ac 3f72c2ec4f157400 3ff0af9276926b36 3fc4b31072d7ac40 3fb8ed8fe23045e0 3fd66e245a4eba80 3fefb6f269dfe20c 3fb7dff6c0f4cb60 bffb514948bfbe24 3ff44ef8876cc572 3ff9730a2873e3ee 3ff86f70dcc6719e bffe657572639a4a 3ff62855f5db9388 3fd14204094ab018 bfe647b09fb6262c 3fd6166736090580 bffce54a1bdf0768 3fc538619fe0eb40 bff07c458f6a502c bfd4a67a6ab729e8 3fdb9ade76007348 3fb7ff2c73ae1560 3fe9af53d32c8da4 bfea5e68e5f0d9e0 bff8ab4706c6977e bfed55c81389bea4\012arg axes int 0\012out float64 2,3,5 : bffe657572639a4a 3ff62855f5db9388 3fd14204094ab018 bfe647b09fb6262c 3fd6166736090580 bffce54a1bdf0768 3fc538619fe0eb40 bff07c458f6a502c bfd4a67a6ab729e8 3fdb9ade76007348 3fb7ff2c73ae1560 3fe9af53d32c8da4 bfea5e68e5f0d9e0 bff8ab4706c6977e bfed55c81389bea4 3fecdb5175115784 bff2c1818a0c9456 bfe5a49f7c4da2cc 3ff3e6af94db60ac 3f72c2ec4f157400 3ff0af9276926b36 3fc4b31072d7ac40 3fb8ed8fe23045e0 3fd66e245a4eba80 3fefb6f269dfe20c 3fb7dff6c0f4cb60 bffb514948bfbe24 3ff44ef8876cc572 3ff9730a2873e3ee 3ff86f70dcc6719e\012case float64/2x3x5/axes-axis-1\012tol 0\012in x float64 2,3,5 : 3fecdb5175115784 bff2c1818a0c9456 bfe5a49f7c4da2cc 3ff3e6af94db60ac 3f72c2ec4f157400 3ff0af9276926b36 3fc4b31072d7ac40 3fb8ed8fe23045e0 3fd66e245a4eba80 3fefb6f269dfe20c 3fb7dff6c0f4cb60 bffb514948bfbe24 3ff44ef8876cc572 3ff9730a2873e3ee 3ff86f70dcc6719e bffe657572639a4a 3ff62855f5db9388 3fd14204094ab018 bfe647b09fb6262c 3fd6166736090580 bffce54a1bdf0768 3fc538619fe0eb40 bff07c458f6a502c bfd4a67a6ab729e8 3fdb9ade76007348 3fb7ff2c73ae1560 3fe9af53d32c8da4 bfea5e68e5f0d9e0 bff8ab4706c6977e bfed55c81389bea4\012arg axes int -1\012out float64 2,3,5 : bfe5a49f7c4da2cc 3ff3e6af94db60ac 3f72c2ec4f157400 3fecdb5175115784 bff2c1818a0c9456 3fb8ed8fe23045e0 3fd66e245a4eba80 3fefb6f269dfe20c 3ff0af9276926b36 3fc4b31072d7ac40 3ff44ef8876cc572 3ff9730a2873e3ee 3ff86f70dcc6719e 3fb7dff6c0f4cb60 bffb514948bfbe24 3fd14204094ab018 bfe647b09fb6262c 3fd6166736090580 bffe657572639a4a 3ff62855f5db9388 bff07c458f6a502c bfd4a67a6ab729e8 3fdb9ade76007348 bffce54a1bdf0768 3fc538619fe0eb40 bfea5e68e5f0d9e0 bff8ab4706c6977e bfed55c81389bea4 3fb7ff2c73ae1560 3fe9af53d32c8da4\012case float64/2x3x5/axes-axes0\012tol 0\012in x float64 2,3,5 : 3fecdb5175115784 bff2c1818a0c9456 bfe5a49f7c4da2cc 3ff3e6af94db60ac 3f72c2ec4f157400 3ff0af9276926b36 3fc4b31072d7ac40 3fb8ed8fe23045e0 3fd66e245a4eba80 3fefb6f269dfe20c 3fb7dff6c0f4cb60 bffb514948bfbe24 3ff44ef8876cc572 3ff9730a2873e3ee 3ff86f70dcc6719e bffe657572639a4a 3ff62855f5db9388 3fd14204094ab018 bfe647b09fb6262c 3fd6166736090580 bffce54a1bdf0768 3fc538619fe0eb40 bff07c458f6a502c bfd4a67a6ab729e8 3fdb9ade76007348 3fb7ff2c73ae1560 3fe9af53d32c8da4 bfea5e68e5f0d9e0 bff8ab4706c6977e bfed55c81389bea4\012arg axes ints 0\012out float64 2,3,5 : bffe657572639a4a 3ff62855f5db9388 3fd14204094ab018 bfe647b09fb6262c 3fd6166736090580 bffce54a1bdf0768 3fc538619fe0eb40 bff07c458f6a502c bfd4a67a6ab729e8 3fdb9ade76007348 3fb7ff2c73ae1560 3fe9af53d32c8da4 bfea5e68e5f0d9e0 bff8ab4706c6977e bfed55c81389bea4 3fecdb5175115784 bff2c1818a0c9456 bfe5a49f7c4da2cc 3ff3e6af94db60ac 3f72c2ec4f157400 3ff0af9276926b36 3fc4b31072d7ac40 3fb8ed8fe23045e0 3fd66e245a4eba80 3fefb6f269dfe20c 3fb7dff6c0f4cb60 bffb514948bfbe24 3ff44ef8876cc572 3ff9730a2873e3ee 3ff86f70dcc6719e\012case float64/2x3x5/axes-axes0+1\012tol 0\012in x float64 2,3,5 : 3fecdb5175115784 bff2c1818a0c9456 bfe5a49f7c4da2cc 3ff3e6af94db60ac 3f72c2ec4f157400 3ff0af9276926b36 3fc4b31072d7ac40 3fb8ed8fe23045e0 3fd66e245a4eba80 3fefb6f269dfe20c 3fb7dff6c0f4cb60 bffb514948bfbe24 3ff44ef8876cc572 3ff9730a2873e3ee 3ff86f70dcc6719e bffe657572639a4a 3ff62855f5db9388 3fd14204094ab018 bfe647b09fb6262c 3fd6166736090580 bffce54a1bdf0768 3fc538619fe0eb40 bff07c458f6a502c bfd4a67a6ab729e8 3fdb9ade76007348 3fb7ff2c73ae1560 3fe9af53d32c8da4 bfea5e68e5f0d9e0 bff8ab4706c6977e bfed55c81389bea4\012arg axes ints 0,1\012out float64 2,3,5 : bffce54a1bdf0768 3fc538619fe0eb40 bff07c458f6a502c bfd4a67a6ab729e8 3fdb9ade76007348 3fb7ff2c73ae1560 3fe9af53d32c8da4 bfea5e68e5f0d9e0 bff8ab4706c6977e bfed55c81389bea4 bffe657572639a4a 3ff62855f5db9388 3fd14204094ab018 bfe647b09fb6262c 3fd6166736090580 3ff0af9276926b36 3fc4b31072d7ac40 3fb8ed8fe23045e0 3fd66e245a4eba80 3fefb6f269dfe20c 3fb7dff6c0f4cb60 bffb514948bfbe24 3ff44ef8876cc572 3ff9730a2873e3ee 3ff86f70dcc6719e 3fecdb5175115784 bff2c1818a0c9456 bfe5a49f7c4da2cc 3ff3e6af94db60ac 3f72c2ec4f157400\012case float64/2x3x5/axes-axes2+0\012tol 0\012in x float64 2,3,5 : 3fecdb5175115784 bff2c1818a0c9456 bfe5a49f7c4da2cc 3ff3e6af94db60ac 3f72c2ec4f157400 3ff0af9276926b36 3fc4b31072d7ac40 3fb8ed8fe23045e0 3fd66e245a4eba80 3fefb6f269dfe20c 3fb7dff6c0f4cb60 bffb514948bfbe24 3ff44ef8876cc572 3ff9730a2873e3ee 3ff86f70dcc6719e bffe657572639a4a 3ff62855f5db9388 3fd14204094ab018 bfe647b09fb6262c 3fd6166736090580 bffce54a1bdf0768 3fc538619fe0eb40 bff07c458f6a502c bfd4a67a6ab729e8 3fdb9ade76007348 3fb7ff2c73ae1560 3fe9af53d32c8da4 bfea5e68e5f0d9e0 bff8ab4706c6977e bfed55c81389bea4\012arg axes ints 2,0\012out float64 2,3,5 : 3fd14204094ab018 bfe647b09fb6262c 3fd6166736090580 bffe657572639a4a 3ff62855f5db9388 bff07c458f6a502c bfd4a67a6ab729e8 3fdb9ade76007348 bffce54a1bdf0768 3fc538619fe0eb40 bfea5e68e5f0d9e0 bff8ab4706c6977e bfed55c81389bea4 3fb7ff2c73ae1560 3fe9af53d32c8da4 bfe5a49f7c4da2cc 3ff3e6af94db60ac 3f72c2ec4f157400 3fecdb5175115784 bff2c1818a0c9456 3fb8ed8fe23045e0 3fd66e245a4eba80 3fefb6f269dfe20c 3ff0af9276926b36 3fc4b31072d7ac40 3ff44ef8876cc572 3ff9730a2873e3ee 3ff86f70dcc6719e 3fb7dff6c0f4cb60 bffb514948bfbe24\012case float64/0x3/axes-all\012tol 0\012in x float64 0,3 :\012arg axes none\012out float64 0,3 :\012case float64/0x3/axes-axis0\012tol 0\012in x float64 0,3 :\012arg axes int 0\012out float64 0,3 :\012case float64/0x3/axes-axis-1\012tol 0\012in x float64 0,3 :\012arg axes int -1\012out float64 0,3 :\012case float64/0x3/axes-axes0\012tol 0\012in x float64 0,3 :\012arg axes ints 0\012out float64 0,3 :\012case float64/0x3/axes-axes0+1\012tol 0\012in x float64 0,3 :\012arg axes ints 0,1\012out float64 0,3 :\012case int32/1/axes-all\012tol 0\012in x int32 1 : 2147483647\012arg axes none\012out int32 1 : 2147483647\012case int32/1/axes-axis0\012tol 0\012in x int32 1 : 2147483647\012arg axes int 0\012out int32 1 : 2147483647\012case int32/1/axes-axis-1\012tol 0\012in x int32 1 : 2147483647\012arg axes int -1\012out int32 1 : 2147483647\012case int32/1/axes-axes0\012tol 0\012in x int32 1 : 2147483647\012arg axes ints 0\012out int32 1 : 2147483647\012case int32/4/axes-all\012tol 0\012in x int32 4 : 2147483647 -2147483648 -87 51\012arg axes none\012out int32 4 : -87 51 2147483647 -2147483648\012case int32/4/axes-axis0\012tol 0\012in x int32 4 : 2147483647 -2147483648 -87 51\012arg axes int 0\012out int32 4 : -87 51 2147483647 -2147483648\012case int32/4/axes-axis-1\012tol 0\012in x int32 4 : 2147483647 -2147483648 -87 51\012arg axes int -1\012out int32 4 : -87 51 2147483647 -2147483648\012case int32/4/axes-axes0\012tol 0\012in x int32 4 : 2147483647 -2147483648 -87 51\012arg axes ints 0\012out int32 4 : -87 51 2147483647 -2147483648\012case int32/5/axes-all\012tol 0\012in x int32 5 : 2147483647 -2147483648 97 46 54\012arg axes none\012out int32 5 : 97 46 54 2147483647 -2147483648\012case int32/5/axes-axis0\012tol 0\012in x int32 5 : 2147483647 -2147483648 97 46 54\012arg axes int 0\012out int32 5 : 97 46 54 2147483647 -2147483648\012case int32/5/axes-axis-1\012tol 0\012in x int32 5 : 2147483647 -2147483648 97 46 54\012arg axes int -1\012out int32 5 : 97 46 54 2147483647 -2147483648\012case int32/5/axes-axes0\012tol 0\012in x int32 5 : 2147483647 -2147483648 97 46 54\012arg axes ints 0\012out int32 5 : 97 46 54 2147483647 -2147483648\012case int32/3x4/axes-all\012tol 0\012in x int32 3,4 : 2147483647 -2147483648 -37 -40 -26 -74 55 42 -71 -88 71 -65\012arg axes none\012out int32 3,4 : 55 42 -26 -74 71 -65 -71 -88 -37 -40 2147483647 -2147483648\012case int32/3x4/axes-axis0\012tol 0\012in x int32 3,4 : 2147483647 -2147483648 -37 -40 -26 -74 55 42 -71 -88 71 -65\012arg axes int 0\012out int32 3,4 : -26 -74 55 42 -71 -88 71 -65 2147483647 -2147483648 -37 -40\012case int32/3x4/axes-axis-1\012tol 0\012in x int32 3,4 : 2147483647 -2147483648 -37 -40 -26 -74 55 42 -71 -88 71 -65\012arg axes int -1\012out int32 3,4 : -37 -40 2147483647 -2147483648 55 42 -26 -74 71 -65 -71 -88\012case int32/3x4/axes-axes0\012tol 0\012in x int32 3,4 : 2147483647 -2147483648 -37 -40 -26 -74 55 42 -71 -88 71 -65\012arg axes ints 0\012out int32 3,4 : -26 -74 55 42 -71 -88 71 -65 2147483647 -2147483648 -37 -40\012case int32/3x4/axes-axes0+1\012tol 0\012in x int32 3,4 : 2147483647 -2147483648 -37 -40 -26 -74 55 42 -71 -88 71 -65\012arg axes ints 0,1\012out int32 3,4 : 55 42 -26 -74 71 -65 -71 -88 -37 -40 2147483647 -2147483648\012case int32/2x3x5/axes-all\012tol 0\012in x int32 2,3,5 : 2147483647 -2147483648 -97 2 -6 60 85 46 -42 -55 -12 -50 62 47 -100 -10 81 97 18 -45 -67 -96 100 92 -30 -46 -88 35 -81 -91\012arg axes none\012out int32 2,3,5 : 100 92 -30 -67 -96 35 -81 -91 -46 -88 97 18 -45 -10 81 46 -42 -55 60 85 62 47 -100 -12 -50 -97 2 -6 2147483647 -2147483648\012case int32/2x3x5/axes-axis0\012tol 0\012in x int32 2,3,5 : 2147483647 -2147483648 -97 2 -6 60 85 46 -42 -55 -12 -50 62 47 -100 -10 81 97 18 -45 -67 -96 100 92 -30 -46 -88 35 -81 -91\012arg axes int 0\012out int32 2,3,5 : -10 81 97 18 -45 -67 -96 100 92 -30 -46 -88 35 -81 -91 2147483647 -2147483648 -97 2 -6 60 85 46 -42 -55 -12 -50 62 47 -100\012case int32/2x3x5/axes-axis-1\012tol 0\012in x int32 2,3,5 : 2147483647 -2147483648 -97 2 -6 60 85 46 -42 -55 -12 -50 62 47 -100 -10 81 97 18 -45 -67 -96 100 92 -30 -46 -88 35 -81 -91\012arg axes int -1\012out int32 2,3,5 : -97 2 -6 2147483647 -2147483648 46 -42 -55 60 85 62 47 -100 -12 -50 97 18 -45 -10 81 100 92 -30 -67 -96 35 -81 -91 -46 -88\012case int32/2x3x5/axes-axes0\012tol 0\012in x int32 2,3,5 : 2147483647 -2147483648 -97 2 -6 60 85 46 -42 -55 -12 -50 62 47 -100 -10 81 97 18 -45 -67 -96 100 92 -30 -46 -88 35 -81 -91\012arg axes ints 0\012out int32 2,3,5 : -10 81 97 18 -45 -67 -96 100 92 -30 -46 -88 35 -81 -91 2147483647 -2147483648 -97 2 -6 60 85 46 -42 -55 -12 -50 62 47 -100\012case int32/2x3x5/axes-axes0+1\012tol 0\012in x int32 2,3,5 : 2147483647 -2147483648 -97 2 -6 60 85 46 -42 -55 -12 -50 62 47 -100 -10 81 97 18 -45 -67 -96 100 92 -30 -46 -88 35 -81 -91\012arg axes ints 0,1\012out int32 2,3,5 : -67 -96 100 92 -30 -46 -88 35 -81 -91 -10 81 97 18 -45 60 85 46 -42 -55 -12 -50 62 47 -100 2147483647 -2147483648 -97 2 -6\012case int32/2x3x5/axes-axes2+0\012tol 0\012in x int32 2,3,5 : 2147483647 -2147483648 -97 2 -6 60 85 46 -42 -55 -12 -50 62 47 -100 -10 81 97 18 -45 -67 -96 100 92 -30 -46 -88 35 -81 -91\012arg axes ints 2,0\012out int32 2,3,5 : 97 18 -45 -10 81 100 92 -30 -67 -96 35 -81 -91 -46 -88 -97 2 -6 2147483647 -2147483648 46 -42 -55 60 85 62 47 -100 -12 -50\012case int32/0x3/axes-all\012tol 0\012in x int32 0,3 :\012arg axes none\012out int32 0,3 :\012case int32/0x3/axes-axis0\012tol 0\012in x int32 0,3 :\012arg axes int 0\012out int32 0,3 :\012case int32/0x3/axes-axis-1\012tol 0\012in x int32 0,3 :\012arg axes int -1\012out int32 0,3 :\012case int32/0x3/axes-axes0\012tol 0\012in x int32 0,3 :\012arg axes ints 0\012out int32 0,3 :\012case int32/0x3/axes-axes0+1\012tol 0\012in x int32 0,3 :\012arg axes ints 0,1\012out int32 0,3 :\012case bool/1/axes-all\012tol 0\012in x bool 1 : 0\012arg axes none\012out bool 1 : 0\012case bool/1/axes-axis0\012tol 0\012in x bool 1 : 0\012arg axes int 0\012out bool 1 : 0\012case bool/1/axes-axis-1\012tol 0\012in x bool 1 : 0\012arg axes int -1\012out bool 1 : 0\012case bool/1/axes-axes0\012tol 0\012in x bool 1 : 0\012arg axes ints 0\012out bool 1 : 0\012case bool/4/axes-all\012tol 0\012in x bool 4 : 0 0 1 1\012arg axes none\012out bool 4 : 1 1 0 0\012case bool/4/axes-axis0\012tol 0\012in x bool 4 : 0 0 1 1\012arg axes int 0\012out bool 4 : 1 1 0 0\012case bool/4/axes-axis-1\012tol 0\012in x bool 4 : 0 0 1 1\012arg axes int -1\012out bool 4 : 1 1 0 0\012case bool/4/axes-axes0\012tol 0\012in x bool 4 : 0 0 1 1\012arg axes ints 0\012out bool 4 : 1 1 0 0\012case bool/5/axes-all\012tol 0\012in x bool 5 : 0 1 1 1 0\012arg axes none\012out bool 5 : 1 1 0 0 1\012case bool/5/axes-axis0\012tol 0\012in x bool 5 : 0 1 1 1 0\012arg axes int 0\012out bool 5 : 1 1 0 0 1\012case bool/5/axes-axis-1\012tol 0\012in x bool 5 : 0 1 1 1 0\012arg axes int -1\012out bool 5 : 1 1 0 0 1\012case bool/5/axes-axes0\012tol 0\012in x bool 5 : 0 1 1 1 0\012arg axes ints 0\012out bool 5 : 1 1 0 0 1\012case bool/3x4/axes-all\012tol 0\012in x bool 3,4 : 1 1 1 1 0 0 0 1 0 1 0 1\012arg axes none\012out bool 3,4 : 0 1 0 0 0 1 0 1 1 1 1 1\012case bool/3x4/axes-axis0\012tol 0\012in x bool 3,4 : 1 1 1 1 0 0 0 1 0 1 0 1\012arg axes int 0\012out bool 3,4 : 0 0 0 1 0 1 0 1 1 1 1 1\012case bool/3x4/axes-axis-1\012tol 0\012in x bool 3,4 : 1 1 1 1 0 0 0 1 0 1 0 1\012arg axes int -1\012out bool 3,4 : 1 1 1 1 0 1 0 0 0 1 0 1\012case bool/3x4/axes-axes0\012tol 0\012in x bool 3,4 : 1 1 1 1 0 0 0 1 0 1 0 1\012arg axes ints 0\012out bool 3,4 : 0 0 0 1 0 1 0 1 1 1 1 1\012case bool/3x4/axes-axes0+1\012tol 0\012in x bool 3,4 : 1 1 1 1 0 0 0 1 0 1 0 1\012arg axes ints 0,1\012out bool 3,4 : 0 1 0 0 0 1 0 1 1 1 1 1\012case bool/2x3x5/axes-all\012tol 0\012in x bool 2,3,5 : 0 0 1 1 1 0 0 0 1 0 0 0 0 1 0 0 0 0 0 0 0 0 0 1 0 0 1 1 0 0\012arg axes none\012out bool 2,3,5 : 0 1 0 0 0 1 0 0 0 1 0 0 0 0 0 0 1 0 0 0 0 1 0 0 0 1 1 1 0 0\012case bool/2x3x5/axes-axis0\012tol 0\012in x bool 2,3,5 : 0 0 1 1 1 0 0 0 1 0 0 0 0 1 0 0 0 0 0 0 0 0 0 1 0 0 1 1 0 0\012arg axes int 0\012out bool 2,3,5 : 0 0 0 0 0 0 0 0 1 0 0 1 1 0 0 0 0 1 1 1 0 0 0 1 0 0 0 0 1 0\012case bool/2x3x5/axes-axis-1\012tol 0\012in x bool 2,3,5 : 0 0 1 1 1 0 0 0 1 0 0 0 0 1 0 0 0 0 0 0 0 0 0 1 0 0 1 1 0 0\012arg axes int -1\012out bool 2,3,5 : 1 1 1 0 0 0 1 0 0 0 0 1 0 0 0 0 0 0 0 0 0 1 0 0 0 1 0 0 0 1\012case bool/2x3x5/axes-axes0\012tol 0\012in x bool 2,3,5 : 0 0 1 1 1 0 0 0 1 0 0 0 0 1 0 0 0 0 0 0 0 0 0 1 0 0 1 1 0 0\012arg axes ints 0\012out bool 2,3,5 : 0 0 0 0 0 0 0 0 1 0 0 1 1 0 0 0 0 1 1 1 0 0 0 1 0 0 0 0 1 0\012case bool/2x3x5/axes-axes0+1\012tol 0\012in x bool 2,3,5 : 0 0 1 1 1 0 0 0 1 0 0 0 0 1 0 0 0 0 0 0 0 0 0 1 0 0 1 1 0 0\012arg axes ints 0,1\012out bool 2,3,5 : 0 0 0 1 0 0 1 1 0 0 0 0 0 0 0 0 0 0 1 0 0 0 0 1 0 0 0 1 1 1\012case bool/2x3x5/axes-axes2+0\012tol 0\012in x bool 2,3,5 : 0 0 1 1 1 0 0 0 1 0 0 0 0 1 0 0 0 0 0 0 0 0 0 1 0 0 1 1 0 0\012arg axes ints 2,0\012out bool 2,3,5 : 0 0 0 0 0 0 1 0 0 0 1 0 0 0 1 1 1 1 0 0 0 1 0 0 0 0 1 0 0 0\012case bool/0x3/axes-all\012tol 0\012in x bool 0,3 :\012arg axes none\012out bool 0,3 :\012case bool/0x3/axes-axis0\012tol 0\012in x bool 0,3 :\012arg axes int 0\012out bool 0,3 :\012case bool/0x3/axes-axis-1\012tol 0\012in x bool 0,3 :\012arg axes int -1\012out bool 0,3 :\012case bool/0x3/axes-axes0\012tol 0\012in x bool 0,3 :\012arg axes ints 0\012out bool 0,3 :\012case bool/0x3/axes-axes0+1\012tol 0\012in x bool 0,3 :\012arg axes ints 0,1\012out bool 0,3 :\012case complex64/1/axes-all\012tol 0\012in x complex64 1 : 3fdc22d7 3e32665a\012arg axes none\012out complex64 1 : 3fdc22d7 3e32665a\012case complex64/1/axes-axis0\012tol 0\012in x complex64 1 : 3fdc22d7 3e32665a\012arg axes int 0\012out complex64 1 : 3fdc22d7 3e32665a\012case complex64/1/axes-axis-1\012tol 0\012in x complex64 1 : 3fdc22d7 3e32665a\012arg axes int -1\012out complex64 1 : 3fdc22d7 3e32665a\012case complex64/1/axes-axes0\012tol 0\012in x complex64 1 : 3fdc22d7 3e32665a\012arg axes ints 0\012out complex64 1 : 3fdc22d7 3e32665a\012case complex64/4/axes-all\012tol 0\012in x complex64 4 : 3f61b5e1 3ff998db 3f8ff1ce bf4b89a4 3ebb78bf 3c1ba59b 3fe1e32b 3fdcc4b5\012arg axes none\012out complex64 4 : 3ebb78bf 3c1ba59b 3fe1e32b 3fdcc4b5 3f61b5e1 3ff998db 3f8ff1ce bf4b89a4\012case complex64/4/axes-axis0\012tol 0\012in x complex64 4 : 3f61b5e1 3ff998db 3f8ff1ce bf4b89a4 3ebb78bf 3c1ba59b 3fe1e32b 3fdcc4b5\012arg axes int 0\012out complex64 4 : 3ebb78bf 3c1ba59b 3fe1e32b 3fdcc4b5 3f61b5e1 3ff998db 3f8ff1ce bf4b89a4\012case complex64/4/axes-axis-1\012tol 0\012in x complex64 4 : 3f61b5e1 3ff998db 3f8ff1ce bf4b89a4 3ebb78bf 3c1ba59b 3fe1e32b 3fdcc4b5\012arg axes int -1\012out complex64 4 : 3ebb78bf 3c1ba59b 3fe1e32b 3fdcc4b5 3f61b5e1 3ff998db 3f8ff1ce bf4b89a4\012case complex64/4/axes-axes0\012tol 0\012in x complex64 4 : 3f61b5e1 3ff998db 3f8ff1ce bf4b89a4 3ebb78bf 3c1ba59b 3fe1e32b 3fdcc4b5\012arg axes ints 0\012out complex64 4 : 3ebb78bf 3c1ba59b 3fe1e32b 3fdcc4b5 3f61b5e1 3ff998db 3f8ff1ce bf4b89a4\012case complex64/5/axes-all\012tol 0\012in x complex64 5 : bfa901c8 3f89d19a bf8bb71a bf972783 bf5bd405 bfd1a43a 3fc138ab bfea689a 3f0c5e26 3f0b3281\012arg axes none\012out complex64 5 : bf5bd405 bfd1a43a 3fc138ab bfea689a 3f0c5e26 3f0b3281 bfa901c8 3f89d19a bf8bb71a bf972783\012case complex64/5/axes-axis0\012tol 0\012in x complex64 5 : bfa901c8 3f89d19a bf8bb71a bf972783 bf5bd405 bfd1a43a 3fc138ab bfea689a 3f0c5e26 3f0b3281\012arg axes int 0\012out complex64 5 : bf5bd405 bfd1a43a 3fc138ab bfea689a 3f0c5e26 3f0b3281 bfa901c8 3f89d19a bf8bb71a bf972783\012case complex64/5/axes-axis-1\012tol 0\012in x complex64 5 : bfa901c8 3f89d19a bf8bb71a bf972783 bf5bd405 bfd1a43a 3fc138ab bfea689a 3f0c5e26 3f0b3281\012arg axes int -1\012out complex64 5 : bf5bd405 bfd1a43a 3fc138ab bfea689a 3f0c5e26 3f0b3281 bfa901c8 3f89d19a bf8bb71a bf972783\012case complex64/5/axes-axes0\012tol 0\012in x complex64 5 : bfa901c8 3f89d19a bf8bb71a bf972783 bf5bd405 bfd1a43a 3fc138ab bfea689a 3f0c5e26 3f0b3281\012arg axes ints 0\012out complex64 5 : bf5bd405 bfd1a43a 3fc138ab bfea689a 3f0c5e26 3f0b3281 bfa901c8 3f89d19a bf8bb71a bf972783\012case complex64/3x4/axes-all\012tol 0\012in x complex64 3,4 : bed5715a 3fa6e4af 3fcab9b7 befba523 bf17fa21 bf316c2f 3fd59f81 3fa4e245 bd961ec6 bfcaeb29 bf49f2e9 bf5bfec5 3ff85a69 3eae5e91 bf47a6eb 3fd661d5 be6c57f2 3f82b99e bffeda76 bf0037ea 3f592187 bfa517ea bef668bd bff3ba97\012arg axes none\012out complex64 3,4 : 3ff85a69 3eae5e91 bf47a6eb 3fd661d5 bd961ec6 bfcaeb29 bf49f2e9 bf5bfec5 3f592187 bfa517ea bef668bd bff3ba97 be6c57f2 3f82b99e bffeda76 bf0037ea bf17fa21 bf316c2f 3fd59f81 3fa4e245 bed5715a 3fa6e4af 3fcab9b7 befba523\012case complex64/3x4/axes-axis0\012tol 0\012in x complex64 3,4 : bed5715a 3fa6e4af 3fcab9b7 befba523 bf17fa21 bf316c2f 3fd59f81 3fa4e245 bd961ec6 bfcaeb29 bf49f2e9 bf5bfec5 3ff85a69 3eae5e91 bf47a6eb 3fd661d5 be6c57f2 3f82b99e bffeda76 bf0037ea 3f592187 bfa517ea bef668bd bff3ba97\012arg axes int 0\012out complex64 3,4 : bd961ec6 bfcaeb29 bf49f2e9 bf5bfec5 3ff85a69 3eae5e91 bf47a6eb 3fd661d5 be6c57f2 3f82b99e bffeda76 bf0037ea 3f592187 bfa517ea bef668bd bff3ba97 bed5715a 3fa6e4af 3fcab9b7 befba523 bf17fa21 bf316c2f 3fd59f81 3fa4e245\012case complex64/3x4/axes-axis-1\012tol 0\012in x complex64 3,4 : bed5715a 3fa6e4af 3fcab9b7 befba523 bf17fa21 bf316c2f 3fd59f81 3fa4e245 bd961ec6 bfcaeb29 bf49f2e9 bf5bfec5 3ff85a69 3eae5e91 bf47a6eb 3fd661d5 be6c57f2 3f82b99e bffeda76 bf0037ea 3f592187 bfa517ea bef668bd bff3ba97\012arg axes int -1\012out complex64 3,4 : bf17fa21 bf316c2f 3fd59f81 3fa4e245 bed5715a 3fa6e4af 3fcab9b7 befba523 3ff85a69 3eae5e91 bf47a6eb 3fd661d5 bd961ec6 bfcaeb29 bf49f2e9 bf5bfec5 3f592187 bfa517ea bef668bd bff3ba97 be6c57f2 3f82b99e bffeda76 bf0037ea\012case complex64/3x4/axes-axes0\012tol 0\012in x complex64 3,4 : bed5715a 3fa6e4af 3fcab9b7 befba523 bf17fa21 bf316c2f 3fd59f81 3fa4e245 bd961ec6 bfcaeb29 bf49f2e9 bf5bfec5 3ff85a69 3eae5e91 bf47a6eb 3fd661d5 be6c57f2 3f82b99e bffeda76 bf0037ea 3f592187 bfa517ea bef668bd bff3ba97\012arg axes ints 0\012out complex64 3,4 : bd961ec6 bfcaeb29 bf49f2e9 bf5bfec5 3ff85a69 3eae5e91 bf47a6eb 3fd661d5 be6c57f2 3f82b99e bffeda76 bf0037ea 3f592187 bfa517ea bef668bd bff3ba97 bed5715a 3fa6e4af 3fcab9b7 befba523 bf17fa21 bf316c2f 3fd59f81 3fa4e245\012case complex64/3x4/axes-axes0+1\012tol 0\012in x complex64 3,4 : bed5715a 3fa6e4af 3fcab9b7 befba523 bf17fa21 bf316c2f 3fd59f81 3fa4e245 bd961ec6 bfcaeb29 bf49f2e9 bf5bfec5 3ff85a69 3eae5e91 bf47a6eb 3fd661d5 be6c57f2 3f82b99e bffeda76 bf0037ea 3f592187 bfa517ea bef668bd bff3ba97\012arg axes ints 0,1\012out complex64 3,4 : 3ff85a69 3eae5e91 bf47a6eb 3fd661d5 bd961ec6 bfcaeb29 bf49f2e9 bf5bfec5 3f592187 bfa517ea bef668bd bff3ba97 be6c57f2 3f82b99e bffeda76 bf0037ea bf17fa21 bf316c2f 3fd59f81 3fa4e245 bed5715a 3fa6e4af 3fcab9b7 befba523\012case complex64/2x3x5/axes-all\012tol 0\012in x complex64 2,3,5 : bf1aa2ff bf2e66f6 3fcd4e9b 3e826055 bff84153 3fc41526 bf930a06 3ee58215 3fea76b3 beb32e19 3f82fffb 3f57ba79 3fa3677c bf0ce8b6 be4a3e01 3f27ae23 bfb0ac5f 3ff299c5 bf861f05 3fcd43d6 3f905ce1 3f021a0d 3fbf144d 3d7e2aee bf34f7c4 3e6b6ff3 bfa50f6e bf54e6b1 bfe82750 3d62b69a 3f97d86a bf24ce7b bf02201f 3fcb303a 3eddce52 bfbd8afe bf1acd8d bfae8526 bf105da3 3c660bb1 bf2d7eaf 3d22d169 bff58914 3f6008a2 3e661a9c 3dd2214e bd68ade3 3f21d6ce bfd5e88a be3506b3 bf8ce924 be62e7b1 3e60f1ce bf8dfac1 bf2ac2ba bed8c87a 3fa26214 3fac4f42 bf8ba88a bf3cb518\012arg axes none\012out complex64 2,3,5 : 3e661a9c 3dd2214e bd68ade3 3f21d6ce bfd5e88a be3506b3 bf2d7eaf 3d22d169 bff58914 3f6008a2 bf2ac2ba bed8c87a 3fa26214 3fac4f42 bf8ba88a bf3cb518 bf8ce924 be62e7b1 3e60f1ce bf8dfac1 3eddce52 bfbd8afe bf1acd8d bfae8526 bf105da3 3c660bb1 3f97d86a bf24ce7b bf02201f 3fcb303a be4a3e01 3f27ae23 bfb0ac5f 3ff299c5 bf861f05 3fcd43d6 3f82fffb 3f57ba79 3fa3677c bf0ce8b6 bf34f7c4 3e6b6ff3 bfa50f6e bf54e6b1 bfe82750 3d62b69a 3f905ce1 3f021a0d 3fbf144d 3d7e2aee bff84153 3fc41526 bf930a06 3ee58215 3fea76b3 beb32e19 bf1aa2ff bf2e66f6 3fcd4e9b 3e826055\012case complex64/2x3x5/axes-axis0\012tol 0\012in x complex64 2,3,5 : bf1aa2ff bf2e66f6 3fcd4e9b 3e826055 bff84153 3fc41526 bf930a06 3ee58215 3fea76b3 beb32e19 3f82fffb 3f57ba79 3fa3677c bf0ce8b6 be4a3e01 3f27ae23 bfb0ac5f 3ff299c5 bf861f05 3fcd43d6 3f905ce1 3f021a0d 3fbf144d 3d7e2aee bf34f7c4 3e6b6ff3 bfa50f6e bf54e6b1 bfe82750 3d62b69a 3f97d86a bf24ce7b bf02201f 3fcb303a 3eddce52 bfbd8afe bf1acd8d bfae8526 bf105da3 3c660bb1 bf2d7eaf 3d22d169 bff58914 3f6008a2 3e661a9c 3dd2214e bd68ade3 3f21d6ce bfd5e88a be3506b3 bf8ce924 be62e7b1 3e60f1ce bf8dfac1 bf2ac2ba bed8c87a 3fa26214 3fac4f42 bf8ba88a bf3cb518\012arg axes int 0\012out complex64 2,3,5 : 3f97d86a bf24ce7b bf02201f 3fcb303a 3eddce52 bfbd8afe bf1acd8d bfae8526 bf105da3 3c660bb1 bf2d7eaf 3d22d169 bff58914 3f6008a2 3e661a9c 3dd2214e bd68ade3 3f21d6ce bfd5e88a be3506b3 bf8ce924 be62e7b1 3e60f1ce bf8dfac1 bf2ac2ba bed8c87a 3fa26214 3fac4f42 bf8ba88a bf3cb518 bf1aa2ff bf2e66f6 3fcd4e9b 3e826055 bff84153 3fc41526 bf930a06 3ee58215 3fea76b3 beb32e19 3f82fffb 3f57ba79 3fa3677c bf0ce8b6 be4a3e01 3f27ae23 bfb0ac5f 3ff299c5 bf861f05 3fcd43d6 3f905ce1 3f021a0d 3fbf144d 3d7e2aee bf34f7c4 3e6b6ff3 bfa50f6e bf54e6b1 bfe82750 3d62b69a\012case complex64/2x3x5/axes-axis-1\012tol 0\012in x complex64 2,3,5 : bf1aa2ff bf2e66f6 3fcd4e9b 3e826055 bff84153 3fc41526 bf930a06 3ee58215 3fea76b3 beb32e19 3f82fffb 3f57ba79 3fa3677c bf0ce8b6 be4a3e01 3f27ae23 bfb0ac5f 3ff299c5 bf861f05 3fcd43d6 3f905ce1 3f021a0d 3fbf144d 3d7e2aee bf34f7c4 3e6b6ff3 bfa50f6e bf54e6b1 bfe82750 3d62b69a 3f97d86a bf24ce7b bf02201f 3fcb303a 3eddce52 bfbd8afe bf1acd8d bfae8526 bf105da3 3c660bb1 bf2d7eaf 3d22d169 bff58914 3f6008a2 3e661a9c 3dd2214e bd68ade3 3f21d6ce bfd5e88a be3506b3 bf8ce924 be62e7b1 3e60f1ce bf8dfac1 bf2ac2ba bed8c87a 3fa26214 3fac4f42 bf8ba88a bf3cb518\012arg axes int -1\012out complex64 2,3,5 : bff84153 3fc41526 bf930a06 3ee58215 3fea76b3 beb32e19 bf1aa2ff bf2e66f6 3fcd4e9b 3e826055 be4a3e01 3f27ae23 bfb0ac5f 3ff299c5 bf861f05 3fcd43d6 3f82fffb 3f57ba79 3fa3677c bf0ce8b6 bf34f7c4 3e6b6ff3 bfa50f6e bf54e6b1 bfe82750 3d62b69a 3f905ce1 3f021a0d 3fbf144d 3d7e2aee 3eddce52 bfbd8afe bf1acd8d bfae8526 bf105da3 3c660bb1 3f97d86a bf24ce7b bf02201f 3fcb303a 3e661a9c 3dd2214e bd68ade3 3f21d6ce bfd5e88a be3506b3 bf2d7eaf 3d22d169 bff58914 3f6008a2 bf2ac2ba bed8c87a 3fa26214 3fac4f42 bf8ba88a bf3cb518 bf8ce924 be62e7b1 3e60f1ce bf8dfac1\012case complex64/2x3x5/axes-axes0\012tol 0\012in x complex64 2,3,5 : bf1aa2ff bf2e66f6 3fcd4e9b 3e826055 bff84153 3fc41526 bf930a06 3ee58215 3fea76b3 beb32e19 3f82fffb 3f57ba79 3fa3677c bf0ce8b6 be4a3e01 3f27ae23 bfb0ac5f 3ff299c5 bf861f05 3fcd43d6 3f905ce1 3f021a0d 3fbf144d 3d7e2aee bf34f7c4 3e6b6ff3 bfa50f6e bf54e6b1 bfe82750 3d62b69a 3f97d86a bf24ce7b bf02201f 3fcb303a 3eddce52 bfbd8afe bf1acd8d bfae8526 bf105da3 3c660bb1 bf2d7eaf 3d22d169 bff58914 3f6008a2 3e661a9c 3dd2214e bd68ade3 3f21d6ce bfd5e88a be3506b3 bf8ce924 be62e7b1 3e60f1ce bf8dfac1 bf2ac2ba bed8c87a 3fa26214 3fac4f42 bf8ba88a bf3cb518\012arg axes ints 0\012out complex64 2,3,5 : 3f97d86a bf24ce7b bf02201f 3fcb303a 3eddce52 bfbd8afe bf1acd8d bfae8526 bf105da3 3c660bb1 bf2d7eaf 3d22d169 bff58914 3f6008a2 3e661a9c 3dd2214e bd68ade3 3f21d6ce bfd5e88a be3506b3 bf8ce924 be62e7b1 3e60f1ce bf8dfac1 bf2ac2ba bed8c87a 3fa26214 3fac4f42 bf8ba88a bf3cb518 bf1aa2ff bf2e66f6 3fcd4e9b 3e826055 bff84153 3fc41526 bf930a06 3ee58215 3fea76b3 beb32e19 3f82fffb 3f57ba79 3fa3677c bf0ce8b6 be4a3e01 3f27ae23 bfb0ac5f 3ff299c5 bf861f05 3fcd43d6 3f905ce1 3f021a0d 3fbf144d 3d7e2aee bf34f7c4 3e6b6ff3 bfa50f6e bf54e6b1 bfe82750 3d62b69a\012case complex64/2x3x5/axes-axes0+1\012tol 0\012in x complex64 2,3,5 : bf1aa2ff bf2e66f6 3fcd4e9b 3e826055 bff84153 3fc41526 bf930a06 3ee58215 3fea76b3 beb32e19 3f82fffb 3f57ba79 3fa3677c bf0ce8b6 be4a3e01 3f27ae23 bfb0ac5f 3ff299c5 bf861f05 3fcd43d6 3f905ce1 3f021a0d 3fbf144d 3d7e2aee bf34f7c4 3e6b6ff3 bfa50f6e bf54e6b1 bfe82750 3d62b69a 3f97d86a bf24ce7b bf02201f 3fcb303a 3eddce52 bfbd8afe bf1acd8d bfae8526 bf105da3 3c660bb1 bf2d7eaf 3d22d169 bff58914 3f6008a2 3e661a9c 3dd2214e bd68ade3 3f21d6ce bfd5e88a be3506b3 bf8ce924 be62e7b1 3e60f1ce bf8dfac1 bf2ac2ba bed8c87a 3fa26214 3fac4f42 bf8ba88a bf3cb518\012arg axes ints 0,1\012out complex64 2,3,5 : bf2d7eaf 3d22d169 bff58914 3f6008a2 3e661a9c 3dd2214e bd68ade3 3f21d6ce bfd5e88a be3506b3 bf8ce924 be62e7b1 3e60f1ce bf8dfac1 bf2ac2ba bed8c87a 3fa26214 3fac4f42 bf8ba88a bf3cb518 3f97d86a bf24ce7b bf02201f 3fcb303a 3eddce52 bfbd8afe bf1acd8d bfae8526 bf105da3 3c660bb1 3f82fffb 3f57ba79 3fa3677c bf0ce8b6 be4a3e01 3f27ae23 bfb0ac5f 3ff299c5 bf861f05 3fcd43d6 3f905ce1 3f021a0d 3fbf144d 3d7e2aee bf34f7c4 3e6b6ff3 bfa50f6e bf54e6b1 bfe82750 3d62b69a bf1aa2ff bf2e66f6 3fcd4e9b 3e826055 bff84153 3fc41526 bf930a06 3ee58215 3fea76b3 beb32e19\012case complex64/2x3x5/axes-axes2+0\012tol 0\012in x complex64 2,3,5 : bf1aa2ff bf2e66f6 3fcd4e9b 3e826055 bff84153 3fc41526 bf930a06 3ee58215 3fea76b3 beb32e19 3f82fffb 3f57ba79 3fa3677c bf0ce8b6 be4a3e01 3f27ae23 bfb0ac5f 3ff299c5 bf861f05 3fcd43d6 3f905ce1 3f021a0d 3fbf144d 3d7e2aee bf34f7c4 3e6b6ff3 bfa50f6e bf54e6b1 bfe82750 3d62b69a 3f97d86a bf24ce7b bf02201f 3fcb303a 3eddce52 bfbd8afe bf1acd8d bfae8526 bf105da3 3c660bb1 bf2d7eaf 3d22d169 bff58914 3f6008a2 3e661a9c 3dd2214e bd68ade3 3f21d6ce bfd5e88a be3506b3 bf8ce924 be62e7b1 3e60f1ce bf8dfac1 bf2ac2ba bed8c87a 3fa26214 3fac4f42 bf8ba88a bf3cb518\012arg axes ints 2,0\012out complex64 2,3,5 : 3eddce52 bfbd8afe bf1acd8d bfae8526 bf105da3 3c660bb1 3f97d86a bf24ce7b bf02201f 3fcb303a 3e661a9c 3dd2214e bd68ade3 3f21d6ce bfd5e88a be3506b3 bf2d7eaf 3d22d169 bff58914 3f6008a2 bf2ac2ba bed8c87a 3fa26214 3fac4f42 bf8ba88a bf3cb518 bf8ce924 be62e7b1 3e60f1ce bf8dfac1 bff84153 3fc41526 bf930a06 3ee58215 3fea76b3 beb32e19 bf1aa2ff bf2e66f6 3fcd4e9b 3e826055 be4a3e01 3f27ae23 bfb0ac5f 3ff299c5 bf861f05 3fcd43d6 3f82fffb 3f57ba79 3fa3677c bf0ce8b6 bf34f7c4 3e6b6ff3 bfa50f6e bf54e6b1 bfe82750 3d62b69a 3f905ce1 3f021a0d 3fbf144d 3d7e2aee\012case complex64/0x3/axes-all\012tol 0\012in x complex64 0,3 :\012arg axes none\012out complex64 0,3 :\012case complex64/0x3/axes-axis0\012tol 0\012in x complex64 0,3 :\012arg axes int 0\012out complex64 0,3 :\012case complex64/0x3/axes-axis-1\012tol 0\012in x complex64 0,3 :\012arg axes int -1\012out complex64 0,3 :\012case complex64/0x3/axes-axes0\012tol 0\012in x complex64 0,3 :\012arg axes ints 0\012out complex64 0,3 :\012case complex64/0x3/axes-axes0+1\012tol 0\012in x complex64 0,3 :\012arg axes ints 0,1\012out complex64 0,3 :\012"}
;
string_0_sysvq0asl const ifftshiftCases_0_iffce8xmw = {
  .bytes_0 = 8227365626727984894ull, .more_0 = (&strlit_0_I7770390889638413770_iffce8xmw)}
;
