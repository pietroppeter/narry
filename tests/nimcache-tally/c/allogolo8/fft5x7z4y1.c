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
LongString_0_sysvq0asl const strlit_0_I13398603125080040165_fft5x7z4y1 = {
  .fullLen_0 = IL64(32694), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "narry-reference 1\012numpy 2.5.5\012function fftshift\012case float64/1/axes-all\012tol 0\012in x float64 1 : bfe951df303425c8\012arg axes none\012out float64 1 : bfe951df303425c8\012case float64/1/axes-axis0\012tol 0\012in x float64 1 : bfe951df303425c8\012arg axes int 0\012out float64 1 : bfe951df303425c8\012case float64/1/axes-axis-1\012tol 0\012in x float64 1 : bfe951df303425c8\012arg axes int -1\012out float64 1 : bfe951df303425c8\012case float64/1/axes-axes0\012tol 0\012in x float64 1 : bfe951df303425c8\012arg axes ints 0\012out float64 1 : bfe951df303425c8\012case float64/4/axes-all\012tol 0\012in x float64 4 : bfc4aa36f4e6f000 3fd1b20cf681e6f8 3fd67a7d465712c8 3fc8a4916145b5a0\012arg axes none\012out float64 4 : 3fd67a7d465712c8 3fc8a4916145b5a0 bfc4aa36f4e6f000 3fd1b20cf681e6f8\012case float64/4/axes-axis0\012tol 0\012in x float64 4 : bfc4aa36f4e6f000 3fd1b20cf681e6f8 3fd67a7d465712c8 3fc8a4916145b5a0\012arg axes int 0\012out float64 4 : 3fd67a7d465712c8 3fc8a4916145b5a0 bfc4aa36f4e6f000 3fd1b20cf681e6f8\012case float64/4/axes-axis-1\012tol 0\012in x float64 4 : bfc4aa36f4e6f000 3fd1b20cf681e6f8 3fd67a7d465712c8 3fc8a4916145b5a0\012arg axes int -1\012out float64 4 : 3fd67a7d465712c8 3fc8a4916145b5a0 bfc4aa36f4e6f000 3fd1b20cf681e6f8\012case float64/4/axes-axes0\012tol 0\012in x float64 4 : bfc4aa36f4e6f000 3fd1b20cf681e6f8 3fd67a7d465712c8 3fc8a4916145b5a0\012arg axes ints 0\012out float64 4 : 3fd67a7d465712c8 3fc8a4916145b5a0 bfc4aa36f4e6f000 3fd1b20cf681e6f8\012case float64/5/axes-all\012tol 0\012in x float64 5 : bfe6d7fcf98743b8 3ff965fa05a30aec 3fee1400e196ba98 3febe905008029fc bff66a9818bc1628\012arg axes none\012out float64 5 : 3febe905008029fc bff66a9818bc1628 bfe6d7fcf98743b8 3ff965fa05a30aec 3fee1400e196ba98\012case float64/5/axes-axis0\012tol 0\012in x float64 5 : bfe6d7fcf98743b8 3ff965fa05a30aec 3fee1400e196ba98 3febe905008029fc bff66a9818bc1628\012arg axes int 0\012out float64 5 : 3febe905008029fc bff66a9818bc1628 bfe6d7fcf98743b8 3ff965fa05a30aec 3fee1400e196ba98\012case float64/5/axes-axis-1\012tol 0\012in x float64 5 : bfe6d7fcf98743b8 3ff965fa05a30aec 3fee1400e196ba98 3febe905008029fc bff66a9818bc1628\012arg axes int -1\012out float64 5 : 3febe905008029fc bff66a9818bc1628 bfe6d7fcf98743b8 3ff965fa05a30aec 3fee1400e196ba98\012case float64/5/axes-axes0\012tol 0\012in x float64 5 : bfe6d7fcf98743b8 3ff965fa05a30aec 3fee1400e196ba98 3febe905008029fc bff66a9818bc1628\012arg axes ints 0\012out float64 5 : 3febe905008029fc bff66a9818bc1628 bfe6d7fcf98743b8 3ff965fa05a30aec 3fee1400e196ba98\012case float64/3x4/axes-all\012tol 0\012in x float64 3,4 : 3fe478dbcd566354 3ff77f0ef6964330 bff7a90c609c6840 3fde612387ccd728 3ff71d27116e60d6 bff33f5ae2146858 bfe7756a8a4e7e24 3fe2866c613319a4 bff4cf75c4af9d04 bff34e0b7012a7ee bfb0d000ec6bb720 bfd08200f3340230\012arg axes none\012out float64 3,4 : bfb0d000ec6bb720 bfd08200f3340230 bff4cf75c4af9d04 bff34e0b7012a7ee bff7a90c609c6840 3fde612387ccd728 3fe478dbcd566354 3ff77f0ef6964330 bfe7756a8a4e7e24 3fe2866c613319a4 3ff71d27116e60d6 bff33f5ae2146858\012case float64/3x4/axes-axis0\012tol 0\012in x float64 3,4 : 3fe478dbcd566354 3ff77f0ef6964330 bff7a90c609c6840 3fde612387ccd728 3ff71d27116e60d6 bff33f5ae2146858 bfe7756a8a4e7e24 3fe2866c613319a4 bff4cf75c4af9d04 bff34e0b7012a7ee bfb0d000ec6bb720 bfd08200f3340230\012arg axes int 0\012out float64 3,4 : bff4cf75c4af9d04 bff34e0b7012a7ee bfb0d000ec6bb720 bfd08200f3340230 3fe478dbcd566354 3ff77f0ef6964330 bff7a90c609c6840 3fde612387ccd728 3ff71d27116e60d6 bff33f5ae2146858 bfe7756a8a4e7e24 3fe2866c613319a4\012case float64/3x4/axes-axis-1\012tol 0\012in x float64 3,4 : 3fe478dbcd566354 3ff77f0ef6964330 bff7a90c609c6840 3fde612387ccd728 3ff71d27116e60d6 bff33f5ae2146858 bfe7756a8a4e7e24 3fe2866c613319a4 bff4cf75c4af9d04 bff34e0b7012a7ee bfb0d000ec6bb720 bfd08200f3340230\012arg axes int -1\012out float64 3,4 : bff7a90c609c6840 3fde612387ccd728 3fe478dbcd566354 3ff77f0ef6964330 bfe7756a8a4e7e24 3fe2866c613319a4 3ff71d27116e60d6 bff33f5ae2146858 bfb0d000ec6bb720 bfd08200f3340230 bff4cf75c4af9d04 bff34e0b7012a7ee\012case float64/3x4/axes-axes0\012tol 0\012in x float64 3,4 : 3fe478dbcd566354 3ff77f0ef6964330 bff7a90c609c6840 3fde612387ccd728 3ff71d27116e60d6 bff33f5ae2146858 bfe7756a8a4e7e24 3fe2866c613319a4 bff4cf75c4af9d04 bff34e0b7012a7ee bfb0d000ec6bb720 bfd08200f3340230\012arg axes ints 0\012out float64 3,4 : bff4cf75c4af9d04 bff34e0b7012a7ee bfb0d000ec6bb720 bfd08200f3340230 3fe478dbcd566354 3ff77f0ef6964330 bff7a90c609c6840 3fde612387ccd728 3ff71d27116e60d6 bff33f5ae2146858 bfe7756a8a4e7e24 3fe2866c613319a4\012case float64/3x4/axes-axes0+1\012tol 0\012in x float64 3,4 : 3fe478dbcd566354 3ff77f0ef6964330 bff7a90c609c6840 3fde612387ccd728 3ff71d27116e60d6 bff33f5ae2146858 bfe7756a8a4e7e24 3fe2866c613319a4 bff4cf75c4af9d04 bff34e0b7012a7ee bfb0d000ec6bb720 bfd08200f3340230\012arg axes ints 0,1\012out float64 3,4 : bfb0d000ec6bb720 bfd08200f3340230 bff4cf75c4af9d04 bff34e0b7012a7ee bff7a90c609c6840 3fde612387ccd728 3fe478dbcd566354 3ff77f0ef6964330 bfe7756a8a4e7e24 3fe2866c613319a4 3ff71d27116e60d6 bff33f5ae2146858\012case float64/2x3x5/axes-all\012tol 0\012in x float64 2,3,5 : bff8acf55c9f7a7e bff60b29f6f58778 3fe07829fd0b0150 bff0c0b857a590ac bffc9167ce258b1c 3ff7f1e41167db18 bfdcf0c838820cd8 3fff842b032214d2 bfd2dfe8158346c8 bff9428c302c04b8 bfe11ffe5e16d26c 3ff1b8237b45b092 3fe5120508d652f8 3fdd80828bf2be78 bff385726f11bb7e bfef7b6804019d08 bffb20a5b4cdc1de 3fe8c7ef419af91c bfcfa16a086b6fc0 3ff28db8a19424d8 3fd122e720ba48c0 3ffc9c8b91bed0d0 3fe5a9e83ebe3320 3ff6216d503274d0 3ffe65a431d3fd9c bfcee2ce2e401aa0 3fe8ce929840d2b0 3fcbc807302f0bc0 bfc4e16f5ac49500 bffdc9beeaa1c1a6\012arg axes none\012out float64 2,3,5 : bfc4e16f5ac49500 bffdc9beeaa1c1a6 bfcee2ce2e401aa0 3fe8ce929840d2b0 3fcbc807302f0bc0 bfcfa16a086b6fc0 3ff28db8a19424d8 bfef7b6804019d08 bffb20a5b4cdc1de 3fe8c7ef419af91c 3ff6216d503274d0 3ffe65a431d3fd9c 3fd122e720ba48c0 3ffc9c8b91bed0d0 3fe5a9e83ebe3320 3fdd80828bf2be78 bff385726f11bb7e bfe11ffe5e16d26c 3ff1b8237b45b092 3fe5120508d652f8 bff0c0b857a590ac bffc9167ce258b1c bff8acf55c9f7a7e bff60b29f6f58778 3fe07829fd0b0150 bfd2dfe8158346c8 bff9428c302c04b8 3ff7f1e41167db18 bfdcf0c838820cd8 3fff842b032214d2\012case float64/2x3x5/axes-axis0\012tol 0\012in x float64 2,3,5 : bff8acf55c9f7a7e bff60b29f6f58778 3fe07829fd0b0150 bff0c0b857a590ac bffc9167ce258b1c 3ff7f1e41167db18 bfdcf0c838820cd8 3fff842b032214d2 bfd2dfe8158346c8 bff9428c302c04b8 bfe11ffe5e16d26c 3ff1b8237b45b092 3fe5120508d652f8 3fdd80828bf2be78 bff385726f11bb7e bfef7b6804019d08 bffb20a5b4cdc1de 3fe8c7ef419af91c bfcfa16a086b6fc0 3ff28db8a19424d8 3fd122e720ba48c0 3ffc9c8b91bed0d0 3fe5a9e83ebe3320 3ff6216d503274d0 3ffe65a431d3fd9c bfcee2ce2e401aa0 3fe8ce929840d2b0 3fcbc807302f0bc0 bfc4e16f5ac49500 bffdc9beeaa1c1a6\012arg axes int 0\012out float64 2,3,5 : bfef7b6804019d08 bffb20a5b4cdc1de 3fe8c7ef419af91c bfcfa16a086b6fc0 3ff28db8a19424d8 3fd122e720ba48c0 3ffc9c8b91bed0d0 3fe5a9e83ebe3320 3ff6216d503274d0 3ffe65a431d3fd9c bfcee2ce2e401aa0 3fe8ce929840d2b0 3fcbc807302f0bc0 bfc4e16f5ac49500 bffdc9beeaa1c1a6 bff8acf55c9f7a7e bff60b29f6f58778 3fe07829fd0b0150 bff0c0b857a590ac bffc9167ce258b1c 3ff7f1e41167db18 bfdcf0c838820cd8 3fff842b032214d2 bfd2dfe8158346c8 bff9428c302c04b8 bfe11ffe5e16d26c 3ff1b8237b45b092 3fe5120508d652f8 3fdd80828bf2be78 bff385726f11bb7e\012case float64/2x3x5/axes-axis-1\012tol 0\012in x float64 2,3,5 : bff8acf55c9f7a7e bff60b29f6f58778 3fe07829fd0b0150 bff0c0b857a590ac bffc9167ce258b1c 3ff7f1e41167db18 bfdcf0c838820cd8 3fff842b032214d2 bfd2dfe8158346c8 bff9428c302c04b8 bfe11ffe5e16d26c 3ff1b8237b45b092 3fe5120508d652f8 3fdd80828bf2be78 bff385726f11bb7e bfef7b6804019d08 bffb20a5b4cdc1de 3fe8c7ef419af91c bfcfa16a086b6fc0 3ff28db8a19424d8 3fd122e720ba48c0 3ffc9c8b91bed0d0 3fe5a9e83ebe3320 3ff6216d503274d0 3ffe65a431d3fd9c bfcee2ce2e401aa0 3fe8ce929840d2b0 3fcbc807302f0bc0 bfc4e16f5ac49500 bffdc9beeaa1c1a6\012arg axes int -1\012out float64 2,3,5 : bff0c0b857a590ac bffc9167ce258b1c bff8acf55c9f7a7e bff60b29f6f58778 3fe07829fd0b0150 bfd2dfe8158346c8 bff9428c302c04b8 3ff7f1e41167db18 bfdcf0c838820cd8 3fff842b032214d2 3fdd80828bf2be78 bff385726f11bb7e bfe11ffe5e16d26c 3ff1b8237b45b092 3fe5120508d652f8 bfcfa16a086b6fc0 3ff28db8a19424d8 bfef7b6804019d08 bffb20a5b4cdc1de 3fe8c7ef419af91c 3ff6216d503274d0 3ffe65a431d3fd9c 3fd122e720ba48c0 3ffc9c8b91bed0d0 3fe5a9e83ebe3320 bfc4e16f5ac49500 bffdc9beeaa1c1a6 bfcee2ce2e401aa0 3fe8ce929840d2b0 3fcbc807302f0bc0\012case float64/2x3x5/axes-axes0\012tol 0\012in x float64 2,3,5 : bff8acf55c9f7a7e bff60b29f6f58778 3fe07829fd0b0150 bff0c0b857a590ac bffc9167ce258b1c 3ff7f1e41167db18 bfdcf0c838820cd8 3fff842b032214d2 bfd2dfe8158346c8 bff9428c302c04b8 bfe11ffe5e16d26c 3ff1b8237b45b092 3fe5120508d652f8 3fdd80828bf2be78 bff385726f11bb7e bfef7b6804019d08 bffb20a5b4cdc1de 3fe8c7ef419af91c bfcfa16a086b6fc0 3ff28db8a19424d8 3fd122e720ba48c0 3ffc9c8b91bed0d0 3fe5a9e83ebe3320 3ff6216d503274d0 3ffe65a431d3fd9c bfcee2ce2e401aa0 3fe8ce929840d2b0 3fcbc807302f0bc0 bfc4e16f5ac49500 bffdc9beeaa1c1a6\012arg axes ints 0\012out float64 2,3,5 : bfef7b6804019d08 bffb20a5b4cdc1de 3fe8c7ef419af91c bfcfa16a086b6fc0 3ff28db8a19424d8 3fd122e720ba48c0 3ffc9c8b91bed0d0 3fe5a9e83ebe3320 3ff6216d503274d0 3ffe65a431d3fd9c bfcee2ce2e401aa0 3fe8ce929840d2b0 3fcbc807302f0bc0 bfc4e16f5ac49500 bffdc9beeaa1c1a6 bff8acf55c9f7a7e bff60b29f6f58778 3fe07829fd0b0150 bff0c0b857a590ac bffc9167ce258b1c 3ff7f1e41167db18 bfdcf0c838820cd8 3fff842b032214d2 bfd2dfe8158346c8 bff9428c302c04b8 bfe11ffe5e16d26c 3ff1b8237b45b092 3fe5120508d652f8 3fdd80828bf2be78 bff385726f11bb7e\012case float64/2x3x5/axes-axes0+1\012tol 0\012in x float64 2,3,5 : bff8acf55c9f7a7e bff60b29f6f58778 3fe07829fd0b0150 bff0c0b857a590ac bffc9167ce258b1c 3ff7f1e41167db18 bfdcf0c838820cd8 3fff842b032214d2 bfd2dfe8158346c8 bff9428c302c04b8 bfe11ffe5e16d26c 3ff1b8237b45b092 3fe5120508d652f8 3fdd80828bf2be78 bff385726f11bb7e bfef7b6804019d08 bffb20a5b4cdc1de 3fe8c7ef419af91c bfcfa16a086b6fc0 3ff28db8a19424d8 3fd122e720ba48c0 3ffc9c8b91bed0d0 3fe5a9e83ebe3320 3ff6216d503274d0 3ffe65a431d3fd9c bfcee2ce2e401aa0 3fe8ce929840d2b0 3fcbc807302f0bc0 bfc4e16f5ac49500 bffdc9beeaa1c1a6\012arg axes ints 0,1\012out float64 2,3,5 : bfcee2ce2e401aa0 3fe8ce929840d2b0 3fcbc807302f0bc0 bfc4e16f5ac49500 bffdc9beeaa1c1a6 bfef7b6804019d08 bffb20a5b4cdc1de 3fe8c7ef419af91c bfcfa16a086b6fc0 3ff28db8a19424d8 3fd122e720ba48c0 3ffc9c8b91bed0d0 3fe5a9e83ebe3320 3ff6216d503274d0 3ffe65a431d3fd9c bfe11ffe5e16d26c 3ff1b8237b45b092 3fe5120508d652f8 3fdd80828bf2be78 bff385726f11bb7e bff8acf55c9f7a7e bff60b29f6f58778 3fe07829fd0b0150 bff0c0b857a590ac bffc9167ce258b1c 3ff7f1e41167db18 bfdcf0c838820cd8 3fff842b032214d2 bfd2dfe8158346c8 bff9428c302c04b8\012case float64/2x3x5/axes-axes2+0\012tol 0\012in x float64 2,3,5 : bff8acf55c9f7a7e bff60b29f6f58778 3fe07829fd0b0150 bff0c0b857a590ac bffc9167ce258b1c 3ff7f1e41167db18 bfdcf0c838820cd8 3fff842b032214d2 bfd2dfe8158346c8 bff9428c302c04b8 bfe11ffe5e16d26c 3ff1b8237b45b092 3fe5120508d652f8 3fdd80828bf2be78 bff385726f11bb7e bfef7b6804019d08 bffb20a5b4cdc1de 3fe8c7ef419af91c bfcfa16a086b6fc0 3ff28db8a19424d8 3fd122e720ba48c0 3ffc9c8b91bed0d0 3fe5a9e83ebe3320 3ff6216d503274d0 3ffe65a431d3fd9c bfcee2ce2e401aa0 3fe8ce929840d2b0 3fcbc807302f0bc0 bfc4e16f5ac49500 bffdc9beeaa1c1a6\012arg axes ints 2,0\012out float64 2,3,5 : bfcfa16a086b6fc0 3ff28db8a19424d8 bfef7b6804019d08 bffb20a5b4cdc1de 3fe8c7ef419af91c 3ff6216d503274d0 3ffe65a431d3fd9c 3fd122e720ba48c0 3ffc9c8b91bed0d0 3fe5a9e83ebe3320 bfc4e16f5ac49500 bffdc9beeaa1c1a6 bfcee2ce2e401aa0 3fe8ce929840d2b0 3fcbc807302f0bc0 bff0c0b857a590ac bffc9167ce258b1c bff8acf55c9f7a7e bff60b29f6f58778 3fe07829fd0b0150 bfd2dfe8158346c8 bff9428c302c04b8 3ff7f1e41167db18 bfdcf0c838820cd8 3fff842b032214d2 3fdd80828bf2be78 bff385726f11bb7e bfe11ffe5e16d26c 3ff1b8237b45b092 3fe5120508d652f8\012case float64/0x3/axes-all\012tol 0\012in x float64 0,3 :\012arg axes none\012out float64 0,3 :\012case float64/0x3/axes-axis0\012tol 0\012in x float64 0,3 :\012arg axes int 0\012out float64 0,3 :\012case float64/0x3/axes-axis-1\012tol 0\012in x float64 0,3 :\012arg axes int -1\012out float64 0,3 :\012case float64/0x3/axes-axes0\012tol 0\012in x float64 0,3 :\012arg axes ints 0\012out float64 0,3 :\012case float64/0x3/axes-axes0+1\012tol 0\012in x float64 0,3 :\012arg axes ints 0,1\012out float64 0,3 :\012case int32/1/axes-all\012tol 0\012in x int32 1 : 2147483647\012arg axes none\012out int32 1 : 2147483647\012case int32/1/axes-axis0\012tol 0\012in x int32 1 : 2147483647\012arg axes int 0\012out int32 1 : 2147483647\012case int32/1/axes-axis-1\012tol 0\012in x int32 1 : 2147483647\012arg axes int -1\012out int32 1 : 2147483647\012case int32/1/axes-axes0\012tol 0\012in x int32 1 : 2147483647\012arg axes ints 0\012out int32 1 : 2147483647\012case int32/4/axes-all\012tol 0\012in x int32 4 : 2147483647 -2147483648 -28 -21\012arg axes none\012out int32 4 : -28 -21 2147483647 -2147483648\012case int32/4/axes-axis0\012tol 0\012in x int32 4 : 2147483647 -2147483648 -28 -21\012arg axes int 0\012out int32 4 : -28 -21 2147483647 -2147483648\012case int32/4/axes-axis-1\012tol 0\012in x int32 4 : 2147483647 -2147483648 -28 -21\012arg axes int -1\012out int32 4 : -28 -21 2147483647 -2147483648\012case int32/4/axes-axes0\012tol 0\012in x int32 4 : 2147483647 -2147483648 -28 -21\012arg axes ints 0\012out int32 4 : -28 -21 2147483647 -2147483648\012case int32/5/axes-all\012tol 0\012in x int32 5 : 2147483647 -2147483648 -73 36 96\012arg axes none\012out int32 5 : 36 96 2147483647 -2147483648 -73\012case int32/5/axes-axis0\012tol 0\012in x int32 5 : 2147483647 -2147483648 -73 36 96\012arg axes int 0\012out int32 5 : 36 96 2147483647 -2147483648 -73\012case int32/5/axes-axis-1\012tol 0\012in x int32 5 : 2147483647 -2147483648 -73 36 96\012arg axes int -1\012out int32 5 : 36 96 2147483647 -2147483648 -73\012case int32/5/axes-axes0\012tol 0\012in x int32 5 : 2147483647 -2147483648 -73 36 96\012arg axes ints 0\012out int32 5 : 36 96 2147483647 -2147483648 -73\012case int32/3x4/axes-all\012tol 0\012in x int32 3,4 : 2147483647 -2147483648 -45 8 -37 48 -20 -28 19 -41 99 14\012arg axes none\012out int32 3,4 : 99 14 19 -41 -45 8 2147483647 -2147483648 -20 -28 -37 48\012case int32/3x4/axes-axis0\012tol 0\012in x int32 3,4 : 2147483647 -2147483648 -45 8 -37 48 -20 -28 19 -41 99 14\012arg axes int 0\012out int32 3,4 : 19 -41 99 14 2147483647 -2147483648 -45 8 -37 48 -20 -28\012case int32/3x4/axes-axis-1\012tol 0\012in x int32 3,4 : 2147483647 -2147483648 -45 8 -37 48 -20 -28 19 -41 99 14\012arg axes int -1\012out int32 3,4 : -45 8 2147483647 -2147483648 -20 -28 -37 48 99 14 19 -41\012case int32/3x4/axes-axes0\012tol 0\012in x int32 3,4 : 2147483647 -2147483648 -45 8 -37 48 -20 -28 19 -41 99 14\012arg axes ints 0\012out int32 3,4 : 19 -41 99 14 2147483647 -2147483648 -45 8 -37 48 -20 -28\012case int32/3x4/axes-axes0+1\012tol 0\012in x int32 3,4 : 2147483647 -2147483648 -45 8 -37 48 -20 -28 19 -41 99 14\012arg axes ints 0,1\012out int32 3,4 : 99 14 19 -41 -45 8 2147483647 -2147483648 -20 -28 -37 48\012case int32/2x3x5/axes-all\012tol 0\012in x int32 2,3,5 : 2147483647 -2147483648 -37 -48 -98 69 69 66 -30 -71 -9 -89 17 -43 -80 -7 2 -19 -87 91 30 -5 -13 86 -52 -22 41 97 -51 58\012arg axes none\012out int32 2,3,5 : -51 58 -22 41 97 -87 91 -7 2 -19 86 -52 30 -5 -13 -43 -80 -9 -89 17 -48 -98 2147483647 -2147483648 -37 -30 -71 69 69 66\012case int32/2x3x5/axes-axis0\012tol 0\012in x int32 2,3,5 : 2147483647 -2147483648 -37 -48 -98 69 69 66 -30 -71 -9 -89 17 -43 -80 -7 2 -19 -87 91 30 -5 -13 86 -52 -22 41 97 -51 58\012arg axes int 0\012out int32 2,3,5 : -7 2 -19 -87 91 30 -5 -13 86 -52 -22 41 97 -51 58 2147483647 -2147483648 -37 -48 -98 69 69 66 -30 -71 -9 -89 17 -43 -80\012case int32/2x3x5/axes-axis-1\012tol 0\012in x int32 2,3,5 : 2147483647 -2147483648 -37 -48 -98 69 69 66 -30 -71 -9 -89 17 -43 -80 -7 2 -19 -87 91 30 -5 -13 86 -52 -22 41 97 -51 58\012arg axes int -1\012out int32 2,3,5 : -48 -98 2147483647 -2147483648 -37 -30 -71 69 69 66 -43 -80 -9 -89 17 -87 91 -7 2 -19 86 -52 30 -5 -13 -51 58 -22 41 97\012case int32/2x3x5/axes-axes0\012tol 0\012in x int32 2,3,5 : 2147483647 -2147483648 -37 -48 -98 69 69 66 -30 -71 -9 -89 17 -43 -80 -7 2 -19 -87 91 30 -5 -13 86 -52 -22 41 97 -51 58\012arg axes ints 0\012out int32 2,3,5 : -7 2 -19 -87 91 30 -5 -13 86 -52 -22 41 97 -51 58 2147483647 -2147483648 -37 -48 -98 69 69 66 -30 -71 -9 -89 17 -43 -80\012case int32/2x3x5/axes-axes0+1\012tol 0\012in x int32 2,3,5 : 2147483647 -2147483648 -37 -48 -98 69 69 66 -30 -71 -9 -89 17 -43 -80 -7 2 -19 -87 91 30 -5 -13 86 -52 -22 41 97 -51 58\012arg axes ints 0,1\012out int32 2,3,5 : -22 41 97 -51 58 -7 2 -19 -87 91 30 -5 -13 86 -52 -9 -89 17 -43 -80 2147483647 -2147483648 -37 -48 -98 69 69 66 -30 -71\012case int32/2x3x5/axes-axes2+0\012tol 0\012in x int32 2,3,5 : 2147483647 -2147483648 -37 -48 -98 69 69 66 -30 -71 -9 -89 17 -43 -80 -7 2 -19 -87 91 30 -5 -13 86 -52 -22 41 97 -51 58\012arg axes ints 2,0\012out int32 2,3,5 : -87 91 -7 2 -19 86 -52 30 -5 -13 -51 58 -22 41 97 -48 -98 2147483647 -2147483648 -37 -30 -71 69 69 66 -43 -80 -9 -89 17\012case int32/0x3/axes-all\012tol 0\012in x int32 0,3 :\012arg axes none\012out int32 0,3 :\012case int32/0x3/axes-axis0\012tol 0\012in x int32 0,3 :\012arg axes int 0\012out int32 0,3 :\012case int32/0x3/axes-axis-1\012tol 0\012in x int32 0,3 :\012arg axes int -1\012out int32 0,3 :\012case int32/0x3/axes-axes0\012tol 0\012in x int32 0,3 :\012arg axes ints 0\012out int32 0,3 :\012case int32/0x3/axes-axes0+1\012tol 0\012in x int32 0,3 :\012arg axes ints 0,1\012out int32 0,3 :\012case bool/1/axes-all\012tol 0\012in x bool 1 : 1\012arg axes none\012out bool 1 : 1\012case bool/1/axes-axis0\012tol 0\012in x bool 1 : 1\012arg axes int 0\012out bool 1 : 1\012case bool/1/axes-axis-1\012tol 0\012in x bool 1 : 1\012arg axes int -1\012out bool 1 : 1\012case bool/1/axes-axes0\012tol 0\012in x bool 1 : 1\012arg axes ints 0\012out bool 1 : 1\012case bool/4/axes-all\012tol 0\012in x bool 4 : 1 1 0 0\012arg axes none\012out bool 4 : 0 0 1 1\012case bool/4/axes-axis0\012tol 0\012in x bool 4 : 1 1 0 0\012arg axes int 0\012out bool 4 : 0 0 1 1\012case bool/4/axes-axis-1\012tol 0\012in x bool 4 : 1 1 0 0\012arg axes int -1\012out bool 4 : 0 0 1 1\012case bool/4/axes-axes0\012tol 0\012in x bool 4 : 1 1 0 0\012arg axes ints 0\012out bool 4 : 0 0 1 1\012case bool/5/axes-all\012tol 0\012in x bool 5 : 1 1 1 0 0\012arg axes none\012out bool 5 : 0 0 1 1 1\012case bool/5/axes-axis0\012tol 0\012in x bool 5 : 1 1 1 0 0\012arg axes int 0\012out bool 5 : 0 0 1 1 1\012case bool/5/axes-axis-1\012tol 0\012in x bool 5 : 1 1 1 0 0\012arg axes int -1\012out bool 5 : 0 0 1 1 1\012case bool/5/axes-axes0\012tol 0\012in x bool 5 : 1 1 1 0 0\012arg axes ints 0\012out bool 5 : 0 0 1 1 1\012case bool/3x4/axes-all\012tol 0\012in x bool 3,4 : 1 1 1 1 0 1 0 0 0 0 1 1\012arg axes none\012out bool 3,4 : 1 1 0 0 1 1 1 1 0 0 0 1\012case bool/3x4/axes-axis0\012tol 0\012in x bool 3,4 : 1 1 1 1 0 1 0 0 0 0 1 1\012arg axes int 0\012out bool 3,4 : 0 0 1 1 1 1 1 1 0 1 0 0\012case bool/3x4/axes-axis-1\012tol 0\012in x bool 3,4 : 1 1 1 1 0 1 0 0 0 0 1 1\012arg axes int -1\012out bool 3,4 : 1 1 1 1 0 0 0 1 1 1 0 0\012case bool/3x4/axes-axes0\012tol 0\012in x bool 3,4 : 1 1 1 1 0 1 0 0 0 0 1 1\012arg axes ints 0\012out bool 3,4 : 0 0 1 1 1 1 1 1 0 1 0 0\012case bool/3x4/axes-axes0+1\012tol 0\012in x bool 3,4 : 1 1 1 1 0 1 0 0 0 0 1 1\012arg axes ints 0,1\012out bool 3,4 : 1 1 0 0 1 1 1 1 0 0 0 1\012case bool/2x3x5/axes-all\012tol 0\012in x bool 2,3,5 : 1 0 1 0 0 0 1 1 1 0 0 1 0 1 1 1 1 1 1 0 1 0 0 1 1 1 0 0 1 1\012arg axes none\012out bool 2,3,5 : 1 1 1 0 0 1 0 1 1 1 1 1 1 0 0 1 1 0 1 0 0 0 1 0 1 1 0 0 1 1\012case bool/2x3x5/axes-axis0\012tol 0\012in x bool 2,3,5 : 1 0 1 0 0 0 1 1 1 0 0 1 0 1 1 1 1 1 1 0 1 0 0 1 1 1 0 0 1 1\012arg axes int 0\012out bool 2,3,5 : 1 1 1 1 0 1 0 0 1 1 1 0 0 1 1 1 0 1 0 0 0 1 1 1 0 0 1 0 1 1\012case bool/2x3x5/axes-axis-1\012tol 0\012in x bool 2,3,5 : 1 0 1 0 0 0 1 1 1 0 0 1 0 1 1 1 1 1 1 0 1 0 0 1 1 1 0 0 1 1\012arg axes int -1\012out bool 2,3,5 : 0 0 1 0 1 1 0 0 1 1 1 1 0 1 0 1 0 1 1 1 1 1 1 0 0 1 1 1 0 0\012case bool/2x3x5/axes-axes0\012tol 0\012in x bool 2,3,5 : 1 0 1 0 0 0 1 1 1 0 0 1 0 1 1 1 1 1 1 0 1 0 0 1 1 1 0 0 1 1\012arg axes ints 0\012out bool 2,3,5 : 1 1 1 1 0 1 0 0 1 1 1 0 0 1 1 1 0 1 0 0 0 1 1 1 0 0 1 0 1 1\012case bool/2x3x5/axes-axes0+1\012tol 0\012in x bool 2,3,5 : 1 0 1 0 0 0 1 1 1 0 0 1 0 1 1 1 1 1 1 0 1 0 0 1 1 1 0 0 1 1\012arg axes ints 0,1\012out bool 2,3,5 : 1 0 0 1 1 1 1 1 1 0 1 0 0 1 1 0 1 0 1 1 1 0 1 0 0 0 1 1 1 0\012case bool/2x3x5/axes-axes2+0\012tol 0\012in x bool 2,3,5 : 1 0 1 0 0 0 1 1 1 0 0 1 0 1 1 1 1 1 1 0 1 0 0 1 1 1 0 0 1 1\012arg axes ints 2,0\012out bool 2,3,5 : 1 0 1 1 1 1 1 1 0 0 1 1 1 0 0 0 0 1 0 1 1 0 0 1 1 1 1 0 1 0\012case bool/0x3/axes-all\012tol 0\012in x bool 0,3 :\012arg axes none\012out bool 0,3 :\012case bool/0x3/axes-axis0\012tol 0\012in x bool 0,3 :\012arg axes int 0\012out bool 0,3 :\012case bool/0x3/axes-axis-1\012tol 0\012in x bool 0,3 :\012arg axes int -1\012out bool 0,3 :\012case bool/0x3/axes-axes0\012tol 0\012in x bool 0,3 :\012arg axes ints 0\012out bool 0,3 :\012case bool/0x3/axes-axes0+1\012tol 0\012in x bool 0,3 :\012arg axes ints 0,1\012out bool 0,3 :\012case complex64/1/axes-all\012tol 0\012in x complex64 1 : bffa2e24 3fa164af\012arg axes none\012out complex64 1 : bffa2e24 3fa164af\012case complex64/1/axes-axis0\012tol 0\012in x complex64 1 : bffa2e24 3fa164af\012arg axes int 0\012out complex64 1 : bffa2e24 3fa164af\012case complex64/1/axes-axis-1\012tol 0\012in x complex64 1 : bffa2e24 3fa164af\012arg axes int -1\012out complex64 1 : bffa2e24 3fa164af\012case complex64/1/axes-axes0\012tol 0\012in x complex64 1 : bffa2e24 3fa164af\012arg axes ints 0\012out complex64 1 : bffa2e24 3fa164af\012case complex64/4/axes-all\012tol 0\012in x complex64 4 : bf9ee220 bf6fe5c6 3e903b1f bfee7138 3fa2b650 3ff3befe 3e34d9c7 3e3c5ab8\012arg axes none\012out complex64 4 : 3fa2b650 3ff3befe 3e34d9c7 3e3c5ab8 bf9ee220 bf6fe5c6 3e903b1f bfee7138\012case complex64/4/axes-axis0\012tol 0\012in x complex64 4 : bf9ee220 bf6fe5c6 3e903b1f bfee7138 3fa2b650 3ff3befe 3e34d9c7 3e3c5ab8\012arg axes int 0\012out complex64 4 : 3fa2b650 3ff3befe 3e34d9c7 3e3c5ab8 bf9ee220 bf6fe5c6 3e903b1f bfee7138\012case complex64/4/axes-axis-1\012tol 0\012in x complex64 4 : bf9ee220 bf6fe5c6 3e903b1f bfee7138 3fa2b650 3ff3befe 3e34d9c7 3e3c5ab8\012arg axes int -1\012out complex64 4 : 3fa2b650 3ff3befe 3e34d9c7 3e3c5ab8 bf9ee220 bf6fe5c6 3e903b1f bfee7138\012case complex64/4/axes-axes0\012tol 0\012in x complex64 4 : bf9ee220 bf6fe5c6 3e903b1f bfee7138 3fa2b650 3ff3befe 3e34d9c7 3e3c5ab8\012arg axes ints 0\012out complex64 4 : 3fa2b650 3ff3befe 3e34d9c7 3e3c5ab8 bf9ee220 bf6fe5c6 3e903b1f bfee7138\012case complex64/5/axes-all\012tol 0\012in x complex64 5 : be2e44fc 3e9c8e74 bd06d2e6 bfeaa849 3f1bbb1a 3fc3353d 3e19aa60 bf8c1d67 3fd68fad bf5cc629\012arg axes none\012out complex64 5 : 3e19aa60 bf8c1d67 3fd68fad bf5cc629 be2e44fc 3e9c8e74 bd06d2e6 bfeaa849 3f1bbb1a 3fc3353d\012case complex64/5/axes-axis0\012tol 0\012in x complex64 5 : be2e44fc 3e9c8e74 bd06d2e6 bfeaa849 3f1bbb1a 3fc3353d 3e19aa60 bf8c1d67 3fd68fad bf5cc629\012arg axes int 0\012out complex64 5 : 3e19aa60 bf8c1d67 3fd68fad bf5cc629 be2e44fc 3e9c8e74 bd06d2e6 bfeaa849 3f1bbb1a 3fc3353d\012case complex64/5/axes-axis-1\012tol 0\012in x complex64 5 : be2e44fc 3e9c8e74 bd06d2e6 bfeaa849 3f1bbb1a 3fc3353d 3e19aa60 bf8c1d67 3fd68fad bf5cc629\012arg axes int -1\012out complex64 5 : 3e19aa60 bf8c1d67 3fd68fad bf5cc629 be2e44fc 3e9c8e74 bd06d2e6 bfeaa849 3f1bbb1a 3fc3353d\012case complex64/5/axes-axes0\012tol 0\012in x complex64 5 : be2e44fc 3e9c8e74 bd06d2e6 bfeaa849 3f1bbb1a 3fc3353d 3e19aa60 bf8c1d67 3fd68fad bf5cc629\012arg axes ints 0\012out complex64 5 : 3e19aa60 bf8c1d67 3fd68fad bf5cc629 be2e44fc 3e9c8e74 bd06d2e6 bfeaa849 3f1bbb1a 3fc3353d\012case complex64/3x4/axes-all\012tol 0\012in x complex64 3,4 : bf97a1d8 bfbc716d 3f820b33 3fe18496 bed0f015 beb4aab1 bfe19bcb 3fedc468 3fb64c58 3fa9d138 3f209e94 3d696323 3e48f481 bf18c057 bef2711e bf82fe25 3e9346fb bf2a7301 bfe9a61b bf6bbd0e 3fe018b4 3f19cf58 3e4109fd 3f55a0db\012arg axes none\012out complex64 3,4 : 3fe018b4 3f19cf58 3e4109fd 3f55a0db 3e9346fb bf2a7301 bfe9a61b bf6bbd0e bed0f015 beb4aab1 bfe19bcb 3fedc468 bf97a1d8 bfbc716d 3f820b33 3fe18496 3e48f481 bf18c057 bef2711e bf82fe25 3fb64c58 3fa9d138 3f209e94 3d696323\012case complex64/3x4/axes-axis0\012tol 0\012in x complex64 3,4 : bf97a1d8 bfbc716d 3f820b33 3fe18496 bed0f015 beb4aab1 bfe19bcb 3fedc468 3fb64c58 3fa9d138 3f209e94 3d696323 3e48f481 bf18c057 bef2711e bf82fe25 3e9346fb bf2a7301 bfe9a61b bf6bbd0e 3fe018b4 3f19cf58 3e4109fd 3f55a0db\012arg axes int 0\012out complex64 3,4 : 3e9346fb bf2a7301 bfe9a61b bf6bbd0e 3fe018b4 3f19cf58 3e4109fd 3f55a0db bf97a1d8 bfbc716d 3f820b33 3fe18496 bed0f015 beb4aab1 bfe19bcb 3fedc468 3fb64c58 3fa9d138 3f209e94 3d696323 3e48f481 bf18c057 bef2711e bf82fe25\012case complex64/3x4/axes-axis-1\012tol 0\012in x complex64 3,4 : bf97a1d8 bfbc716d 3f820b33 3fe18496 bed0f015 beb4aab1 bfe19bcb 3fedc468 3fb64c58 3fa9d138 3f209e94 3d696323 3e48f481 bf18c057 bef2711e bf82fe25 3e9346fb bf2a7301 bfe9a61b bf6bbd0e 3fe018b4 3f19cf58 3e4109fd 3f55a0db\012arg axes int -1\012out complex64 3,4 : bed0f015 beb4aab1 bfe19bcb 3fedc468 bf97a1d8 bfbc716d 3f820b33 3fe18496 3e48f481 bf18c057 bef2711e bf82fe25 3fb64c58 3fa9d138 3f209e94 3d696323 3fe018b4 3f19cf58 3e4109fd 3f55a0db 3e9346fb bf2a7301 bfe9a61b bf6bbd0e\012case complex64/3x4/axes-axes0\012tol 0\012in x complex64 3,4 : bf97a1d8 bfbc716d 3f820b33 3fe18496 bed0f015 beb4aab1 bfe19bcb 3fedc468 3fb64c58 3fa9d138 3f209e94 3d696323 3e48f481 bf18c057 bef2711e bf82fe25 3e9346fb bf2a7301 bfe9a61b bf6bbd0e 3fe018b4 3f19cf58 3e4109fd 3f55a0db\012arg axes ints 0\012out complex64 3,4 : 3e9346fb bf2a7301 bfe9a61b bf6bbd0e 3fe018b4 3f19cf58 3e4109fd 3f55a0db bf97a1d8 bfbc716d 3f820b33 3fe18496 bed0f015 beb4aab1 bfe19bcb 3fedc468 3fb64c58 3fa9d138 3f209e94 3d696323 3e48f481 bf18c057 bef2711e bf82fe25\012case complex64/3x4/axes-axes0+1\012tol 0\012in x complex64 3,4 : bf97a1d8 bfbc716d 3f820b33 3fe18496 bed0f015 beb4aab1 bfe19bcb 3fedc468 3fb64c58 3fa9d138 3f209e94 3d696323 3e48f481 bf18c057 bef2711e bf82fe25 3e9346fb bf2a7301 bfe9a61b bf6bbd0e 3fe018b4 3f19cf58 3e4109fd 3f55a0db\012arg axes ints 0,1\012out complex64 3,4 : 3fe018b4 3f19cf58 3e4109fd 3f55a0db 3e9346fb bf2a7301 bfe9a61b bf6bbd0e bed0f015 beb4aab1 bfe19bcb 3fedc468 bf97a1d8 bfbc716d 3f820b33 3fe18496 3e48f481 bf18c057 bef2711e bf82fe25 3fb64c58 3fa9d138 3f209e94 3d696323\012case complex64/2x3x5/axes-all\012tol 0\012in x complex64 2,3,5 : bfc26bc7 bf29394f bfb5b617 3fc45987 3ff6ff95 bfaa7cf4 3fec9114 3ec47946 3fad628e beae73f7 bfc68cf1 3fc4b2a9 3fd1cdde bdfe6d3c 3f29e42e bff693ed 3fa3e0c2 bfec3a34 3f492fd3 bdf26761 3f872e1b 3f09ffeb 3d2bf0b0 3e9b93f9 bfe13076 3efe2283 3f5c5659 bfc8d52d 3faea78c 3fac6396 3eb48598 3f8e65a1 bf93c07a 3ffe5418 3fb21a7c 3f46043e bfca9c56 3fc29d1b bfdfacd1 bff96e53 3f0f9530 bf265645 3e4478e5 bdbcdf1a 3fdf74ed 3cea0383 bd3850f4 bfffaed3 3f839058 bf5a1d5b bf2894c7 3ffb31d9 bf9294c1 bfbbbad3 3fe7fb0f 3feb80a9 bf1ee348 bff0e7df bfa13236 3fd9133c\012arg axes none\012out complex64 2,3,5 : bf1ee348 bff0e7df bfa13236 3fd9133c bf2894c7 3ffb31d9 bf9294c1 bfbbbad3 3fe7fb0f 3feb80a9 bfca9c56 3fc29d1b bfdfacd1 bff96e53 3eb48598 3f8e65a1 bf93c07a 3ffe5418 3fb21a7c 3f46043e bd3850f4 bfffaed3 3f839058 bf5a1d5b 3f0f9530 bf265645 3e4478e5 bdbcdf1a 3fdf74ed 3cea0383 3f5c5659 bfc8d52d 3faea78c 3fac6396 3f872e1b 3f09ffeb 3d2bf0b0 3e9b93f9 bfe13076 3efe2283 3fec9114 3ec47946 3fad628e beae73f7 bfc26bc7 bf29394f bfb5b617 3fc45987 3ff6ff95 bfaa7cf4 3fa3e0c2 bfec3a34 3f492fd3 bdf26761 bfc68cf1 3fc4b2a9 3fd1cdde bdfe6d3c 3f29e42e bff693ed\012case complex64/2x3x5/axes-axis0\012tol 0\012in x complex64 2,3,5 : bfc26bc7 bf29394f bfb5b617 3fc45987 3ff6ff95 bfaa7cf4 3fec9114 3ec47946 3fad628e beae73f7 bfc68cf1 3fc4b2a9 3fd1cdde bdfe6d3c 3f29e42e bff693ed 3fa3e0c2 bfec3a34 3f492fd3 bdf26761 3f872e1b 3f09ffeb 3d2bf0b0 3e9b93f9 bfe13076 3efe2283 3f5c5659 bfc8d52d 3faea78c 3fac6396 3eb48598 3f8e65a1 bf93c07a 3ffe5418 3fb21a7c 3f46043e bfca9c56 3fc29d1b bfdfacd1 bff96e53 3f0f9530 bf265645 3e4478e5 bdbcdf1a 3fdf74ed 3cea0383 bd3850f4 bfffaed3 3f839058 bf5a1d5b bf2894c7 3ffb31d9 bf9294c1 bfbbbad3 3fe7fb0f 3feb80a9 bf1ee348 bff0e7df bfa13236 3fd9133c\012arg axes int 0\012out complex64 2,3,5 : 3eb48598 3f8e65a1 bf93c07a 3ffe5418 3fb21a7c 3f46043e bfca9c56 3fc29d1b bfdfacd1 bff96e53 3f0f9530 bf265645 3e4478e5 bdbcdf1a 3fdf74ed 3cea0383 bd3850f4 bfffaed3 3f839058 bf5a1d5b bf2894c7 3ffb31d9 bf9294c1 bfbbbad3 3fe7fb0f 3feb80a9 bf1ee348 bff0e7df bfa13236 3fd9133c bfc26bc7 bf29394f bfb5b617 3fc45987 3ff6ff95 bfaa7cf4 3fec9114 3ec47946 3fad628e beae73f7 bfc68cf1 3fc4b2a9 3fd1cdde bdfe6d3c 3f29e42e bff693ed 3fa3e0c2 bfec3a34 3f492fd3 bdf26761 3f872e1b 3f09ffeb 3d2bf0b0 3e9b93f9 bfe13076 3efe2283 3f5c5659 bfc8d52d 3faea78c 3fac6396\012case complex64/2x3x5/axes-axis-1\012tol 0\012in x complex64 2,3,5 : bfc26bc7 bf29394f bfb5b617 3fc45987 3ff6ff95 bfaa7cf4 3fec9114 3ec47946 3fad628e beae73f7 bfc68cf1 3fc4b2a9 3fd1cdde bdfe6d3c 3f29e42e bff693ed 3fa3e0c2 bfec3a34 3f492fd3 bdf26761 3f872e1b 3f09ffeb 3d2bf0b0 3e9b93f9 bfe13076 3efe2283 3f5c5659 bfc8d52d 3faea78c 3fac6396 3eb48598 3f8e65a1 bf93c07a 3ffe5418 3fb21a7c 3f46043e bfca9c56 3fc29d1b bfdfacd1 bff96e53 3f0f9530 bf265645 3e4478e5 bdbcdf1a 3fdf74ed 3cea0383 bd3850f4 bfffaed3 3f839058 bf5a1d5b bf2894c7 3ffb31d9 bf9294c1 bfbbbad3 3fe7fb0f 3feb80a9 bf1ee348 bff0e7df bfa13236 3fd9133c\012arg axes int -1\012out complex64 2,3,5 : 3fec9114 3ec47946 3fad628e beae73f7 bfc26bc7 bf29394f bfb5b617 3fc45987 3ff6ff95 bfaa7cf4 3fa3e0c2 bfec3a34 3f492fd3 bdf26761 bfc68cf1 3fc4b2a9 3fd1cdde bdfe6d3c 3f29e42e bff693ed 3f5c5659 bfc8d52d 3faea78c 3fac6396 3f872e1b 3f09ffeb 3d2bf0b0 3e9b93f9 bfe13076 3efe2283 bfca9c56 3fc29d1b bfdfacd1 bff96e53 3eb48598 3f8e65a1 bf93c07a 3ffe5418 3fb21a7c 3f46043e bd3850f4 bfffaed3 3f839058 bf5a1d5b 3f0f9530 bf265645 3e4478e5 bdbcdf1a 3fdf74ed 3cea0383 bf1ee348 bff0e7df bfa13236 3fd9133c bf2894c7 3ffb31d9 bf9294c1 bfbbbad3 3fe7fb0f 3feb80a9\012case complex64/2x3x5/axes-axes0\012tol 0\012in x complex64 2,3,5 : bfc26bc7 bf29394f bfb5b617 3fc45987 3ff6ff95 bfaa7cf4 3fec9114 3ec47946 3fad628e beae73f7 bfc68cf1 3fc4b2a9 3fd1cdde bdfe6d3c 3f29e42e bff693ed 3fa3e0c2 bfec3a34 3f492fd3 bdf26761 3f872e1b 3f09ffeb 3d2bf0b0 3e9b93f9 bfe13076 3efe2283 3f5c5659 bfc8d52d 3faea78c 3fac6396 3eb48598 3f8e65a1 bf93c07a 3ffe5418 3fb21a7c 3f46043e bfca9c56 3fc29d1b bfdfacd1 bff96e53 3f0f9530 bf265645 3e4478e5 bdbcdf1a 3fdf74ed 3cea0383 bd3850f4 bfffaed3 3f839058 bf5a1d5b bf2894c7 3ffb31d9 bf9294c1 bfbbbad3 3fe7fb0f 3feb80a9 bf1ee348 bff0e7df bfa13236 3fd9133c\012arg axes ints 0\012out complex64 2,3,5 : 3eb48598 3f8e65a1 bf93c07a 3ffe5418 3fb21a7c 3f46043e bfca9c56 3fc29d1b bfdfacd1 bff96e53 3f0f9530 bf265645 3e4478e5 bdbcdf1a 3fdf74ed 3cea0383 bd3850f4 bfffaed3 3f839058 bf5a1d5b bf2894c7 3ffb31d9 bf9294c1 bfbbbad3 3fe7fb0f 3feb80a9 bf1ee348 bff0e7df bfa13236 3fd9133c bfc26bc7 bf29394f bfb5b617 3fc45987 3ff6ff95 bfaa7cf4 3fec9114 3ec47946 3fad628e beae73f7 bfc68cf1 3fc4b2a9 3fd1cdde bdfe6d3c 3f29e42e bff693ed 3fa3e0c2 bfec3a34 3f492fd3 bdf26761 3f872e1b 3f09ffeb 3d2bf0b0 3e9b93f9 bfe13076 3efe2283 3f5c5659 bfc8d52d 3faea78c 3fac6396\012case complex64/2x3x5/axes-axes0+1\012tol 0\012in x complex64 2,3,5 : bfc26bc7 bf29394f bfb5b617 3fc45987 3ff6ff95 bfaa7cf4 3fec9114 3ec47946 3fad628e beae73f7 bfc68cf1 3fc4b2a9 3fd1cdde bdfe6d3c 3f29e42e bff693ed 3fa3e0c2 bfec3a34 3f492fd3 bdf26761 3f872e1b 3f09ffeb 3d2bf0b0 3e9b93f9 bfe13076 3efe2283 3f5c5659 bfc8d52d 3faea78c 3fac6396 3eb48598 3f8e65a1 bf93c07a 3ffe5418 3fb21a7c 3f46043e bfca9c56 3fc29d1b bfdfacd1 bff96e53 3f0f9530 bf265645 3e4478e5 bdbcdf1a 3fdf74ed 3cea0383 bd3850f4 bfffaed3 3f839058 bf5a1d5b bf2894c7 3ffb31d9 bf9294c1 bfbbbad3 3fe7fb0f 3feb80a9 bf1ee348 bff0e7df bfa13236 3fd9133c\012arg axes ints 0,1\012out complex64 2,3,5 : bf2894c7 3ffb31d9 bf9294c1 bfbbbad3 3fe7fb0f 3feb80a9 bf1ee348 bff0e7df bfa13236 3fd9133c 3eb48598 3f8e65a1 bf93c07a 3ffe5418 3fb21a7c 3f46043e bfca9c56 3fc29d1b bfdfacd1 bff96e53 3f0f9530 bf265645 3e4478e5 bdbcdf1a 3fdf74ed 3cea0383 bd3850f4 bfffaed3 3f839058 bf5a1d5b 3f872e1b 3f09ffeb 3d2bf0b0 3e9b93f9 bfe13076 3efe2283 3f5c5659 bfc8d52d 3faea78c 3fac6396 bfc26bc7 bf29394f bfb5b617 3fc45987 3ff6ff95 bfaa7cf4 3fec9114 3ec47946 3fad628e beae73f7 bfc68cf1 3fc4b2a9 3fd1cdde bdfe6d3c 3f29e42e bff693ed 3fa3e0c2 bfec3a34 3f492fd3 bdf26761\012case complex64/2x3x5/axes-axes2+0\012tol 0\012in x complex64 2,3,5 : bfc26bc7 bf29394f bfb5b617 3fc45987 3ff6ff95 bfaa7cf4 3fec9114 3ec47946 3fad628e beae73f7 bfc68cf1 3fc4b2a9 3fd1cdde bdfe6d3c 3f29e42e bff693ed 3fa3e0c2 bfec3a34 3f492fd3 bdf26761 3f872e1b 3f09ffeb 3d2bf0b0 3e9b93f9 bfe13076 3efe2283 3f5c5659 bfc8d52d 3faea78c 3fac6396 3eb48598 3f8e65a1 bf93c07a 3ffe5418 3fb21a7c 3f46043e bfca9c56 3fc29d1b bfdfacd1 bff96e53 3f0f9530 bf265645 3e4478e5 bdbcdf1a 3fdf74ed 3cea0383 bd3850f4 bfffaed3 3f839058 bf5a1d5b bf2894c7 3ffb31d9 bf9294c1 bfbbbad3 3fe7fb0f 3feb80a9 bf1ee348 bff0e7df bfa13236 3fd9133c\012arg axes ints 2,0\012out complex64 2,3,5 : bfca9c56 3fc29d1b bfdfacd1 bff96e53 3eb48598 3f8e65a1 bf93c07a 3ffe5418 3fb21a7c 3f46043e bd3850f4 bfffaed3 3f839058 bf5a1d5b 3f0f9530 bf265645 3e4478e5 bdbcdf1a 3fdf74ed 3cea0383 bf1ee348 bff0e7df bfa13236 3fd9133c bf2894c7 3ffb31d9 bf9294c1 bfbbbad3 3fe7fb0f 3feb80a9 3fec9114 3ec47946 3fad628e beae73f7 bfc26bc7 bf29394f bfb5b617 3fc45987 3ff6ff95 bfaa7cf4 3fa3e0c2 bfec3a34 3f492fd3 bdf26761 bfc68cf1 3fc4b2a9 3fd1cdde bdfe6d3c 3f29e42e bff693ed 3f5c5659 bfc8d52d 3faea78c 3fac6396 3f872e1b 3f09ffeb 3d2bf0b0 3e9b93f9 bfe13076 3efe2283\012case complex64/0x3/axes-all\012tol 0\012in x complex64 0,3 :\012arg axes none\012out complex64 0,3 :\012case complex64/0x3/axes-axis0\012tol 0\012in x complex64 0,3 :\012arg axes int 0\012out complex64 0,3 :\012case complex64/0x3/axes-axis-1\012tol 0\012in x complex64 0,3 :\012arg axes int -1\012out complex64 0,3 :\012case complex64/0x3/axes-axes0\012tol 0\012in x complex64 0,3 :\012arg axes ints 0\012out complex64 0,3 :\012case complex64/0x3/axes-axes0+1\012tol 0\012in x complex64 0,3 :\012arg axes ints 0,1\012out complex64 0,3 :\012"}
;
string_0_sysvq0asl const fftshiftCases_0_fft5x7z4y1 = {
  .bytes_0 = 8227365626727984894ull, .more_0 = (&strlit_0_I13398603125080040165_fft5x7z4y1)}
;
