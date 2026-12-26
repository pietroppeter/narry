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
LongString_0_sysvq0asl const strlit_0_I11779533413191610080_tenwq6u3m1 = {
  .fullLen_0 = IL64(55464), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "narry-reference 1\012numpy 2.5.5\012function tensordot\012case int8/whole/3x4+3x4/2\012tol 0\012in x1 int8 3,4 : 127 -128 -22 7 64 5 -76 -10 -34 -16 14 71\012in x2 int8 3,4 : 127 -128 -20 20 -59 -33 65 -46 -66 -43 -47 7\012arg axes int 2\012out int8 - : 51\012case int8/whole/2x3x4+3x4x5/2\012tol 0\012in x1 int8 2,3,4 : 127 -128 -26 -26 95 70 25 -64 -89 73 -31 -87 64 67 -24 -46 -18 25 -44 45 16 -44 9 65\012in x2 int8 3,4,5 : 127 -128 -3 53 -50 -49 -53 -37 46 2 -28 23 6 42 -75 -14 -58 6 97 -86 18 36 -7 -42 -12 -33 -67 92 86 50 76 -56 55 -1 100 7 56 52 -93 -8 -30 69 39 17 11 -48 -62 -88 13 5 -58 -90 -72 -14 -58 -42 -33 72 3 81\012arg axes int 2\012out int8 2,5 : 35 -110 82 -69 -95 107 55 103 50 -1\012case int8/whole/2x3+3x4/1\012tol 0\012in x1 int8 2,3 : 127 -128 -16 -76 -38 -57\012in x2 int8 3,4 : 127 -128 4 79 27 87 -74 -8 -12 -78 73 76\012arg axes int 1\012out int8 2,4 : 65 -32 108 113 -10 116 -117 -48\012case int8/whole/2x3+4/0\012tol 0\012in x1 int8 2,3 : 127 -128 55 -76 75 66\012in x2 int8 4 : 127 -128 -60 20\012arg axes int 0\012out int8 2,3,4 : 1 -128 60 -20 -128 0 0 0 73 -128 28 76 76 0 -48 16 53 -128 108 -36 -66 0 -120 40\012case int8/whole/3+3/1\012tol 0\012in x1 int8 3 : 127 -128 52\012in x2 int8 3 : 127 -128 23\012arg axes int 1\012out int8 - : -83\012case int8/whole/scalar+2x2/0\012tol 0\012in x1 int8 - : 127\012in x2 int8 2,2 : 127 -128 -99 -19\012arg axes int 0\012out int8 2,2 : 1 -128 -29 -109\012case int8/whole/2x3x4+4x3x5/((1,2),(1,0))\012tol 0\012in x1 int8 2,3,4 : 127 -128 -10 56 -100 24 -73 -32 67 75 81 -14 -35 28 50 -78 -68 -40 59 87 -69 89 34 29\012in x2 int8 4,3,5 : 127 -128 -38 -10 71 88 34 53 -61 98 -86 71 84 22 30 8 64 16 8 -57 -20 0 77 96 28 15 5 61 18 -29 -27 -34 20 15 -88 -47 -28 -39 95 -55 -4 -38 -24 -90 36 -44 -77 10 -3 -65 31 -90 13 -56 -13 63 -2 -10 0 35\012arg axes1 ints 1,2\012arg axes2 ints 1,0\012out int8 2,5 : -29 18 96 23 109 25 -108 95 -121 -63\012case int8/whole/2x3x4+5x3/((1,),(-1,))\012tol 0\012in x1 int8 2,3,4 : 127 -128 -82 -18 -93 99 -1 94 -24 -52 57 -78 -99 97 45 98 -74 92 46 88 65 -64 69 -98\012in x2 int8 5,3 : 127 -128 51 -96 -99 -35 56 99 -4 -47 59 31 -79 -37 42\012arg axes1 ints 1\012arg axes2 ints -1\012out int8 2,4,5 : -71 -97 49 88 80 -92 -45 25 5 -87 45 88 -55 -70 -51 -120 16 -94 -122 44 -42 -37 -74 -2 -23 95 -52 -52 -91 69 18 -25 -114 -78 -55 24 -98 0 108 -10\012case int8/whole/3x4x2+4x2x3/((-1,0),(1,2))\012tol 0\012in x1 int8 3,4,2 : 127 -128 -80 62 -12 85 27 -49 27 -97 -59 -61 -71 -26 -78 68 -97 -25 -35 -54 53 36 -64 78\012in x2 int8 4,2,3 : 127 -128 97 18 -70 -86 -1 76 -15 -82 93 39 -31 -17 89 83 -49 -79 81 93 -6 -34 -70 76\012arg axes1 ints -1,0\012arg axes2 ints 1,2\012out int8 4,4 : -84 40 -29 94 -69 -102 -31 125 -97 -83 5 -83 -25 -59 -80 -57\012case int8/whole/2x0+0x3/1\012tol 0\012in x1 int8 2,0 :\012in x2 int8 0,3 :\012arg axes int 1\012out int8 2,3 : 0 0 0 0 0 0\012case int8/whole/0x2+2x3/1\012tol 0\012in x1 int8 0,2 :\012in x2 int8 2,3 : 127 -128 5 -54 80 43\012arg axes int 1\012out int8 0,3 :\012case int8/whole/2x3+4x5/((),())\012tol 0\012in x1 int8 2,3 : 127 -128 -6 69 48 58\012in x2 int8 4,5 : 127 -128 50 -55 23 -28 63 -8 -26 -40 -55 -24 56 -70 19 -41 71 17 14 -94\012arg axes1 ints -\012arg axes2 ints -\012out int8 2,3,4,5 : 1 -128 -50 -73 105 28 65 8 26 40 -73 24 -56 70 109 -87 57 111 -14 94 -128 0 0 -128 -128 0 -128 0 0 0 -128 0 0 0 -128 -128 -128 -128 0 0 6 0 -44 74 118 -88 -122 48 -100 -16 74 -112 -80 -92 -114 -10 86 -102 -84 52 59 -128 122 45 51 116 -5 -40 -2 56 45 -120 24 34 31 -13 35 -107 -58 -86 -48 0 96 -80 80 -64 -48 -128 32 -128 -80 -128 -128 -32 -112 80 80 48 -96 96 -58 0 84 -118 54 -88 70 48 28 -16 -118 -112 -80 36 78 -74 22 -38 44 -76\012case int64/whole/3x4+3x4/2\012tol 0\012in x1 int64 3,4 : 9223372036854775807 -9223372036854775808 -29 -14 -48 68 83 -55 54 -7 -70 -11\012in x2 int64 3,4 : 9223372036854775807 -9223372036854775808 -18 93 25 -89 -83 94 99 58 95 62\012arg axes int 2\012out int64 - : -22482\012case int64/whole/2x3x4+3x4x5/2\012tol 0\012in x1 int64 2,3,4 : 9223372036854775807 -9223372036854775808 27 -68 66 52 57 62 78 -12 67 16 49 -55 -1 -63 -19 43 22 41 66 53 -6 69\012in x2 int64 3,4,5 : 9223372036854775807 -9223372036854775808 2 50 47 -14 30 12 41 59 99 -64 15 16 -37 -32 -88 94 -42 27 90 42 4 -89 68 6 -31 63 54 12 61 -3 -51 -17 100 -29 99 54 -73 100 -55 -42 7 7 30 8 -75 -93 54 -32 30 -6 -69 -63 -67 -33 -35 -7 -62 21\012arg axes int 2\012out int64 2,5 : 9877 -9223372036854767763 -5081 9223372036854765170 12701 9223372036854771484 9223372036854772502 -7310 2895 5053\012case int64/whole/2x3+3x4/1\012tol 0\012in x1 int64 2,3 : 9223372036854775807 -9223372036854775808 -46 98 -9 49\012in x2 int64 3,4 : 9223372036854775807 -9223372036854775808 -15 62 67 80 -44 3 -99 21 61 -62\012arg axes int 1\012out int64 2,4 : -9223372036854771253 9223372036854774842 9223372036854773017 -9223372036854773018 -5552 309 1915 3011\012case int64/whole/2x3+4/0\012tol 0\012in x1 int64 2,3 : 9223372036854775807 -9223372036854775808 -62 -53 -98 51\012in x2 int64 4 : 9223372036854775807 -9223372036854775808 37 -34\012arg axes int 0\012out int64 2,3,4 : 1 -9223372036854775808 9223372036854775771 34 -9223372036854775808 0 -9223372036854775808 0 62 0 -2294 2108 -9223372036854775755 -9223372036854775808 -1961 1802 98 0 -3626 3332 9223372036854775757 -9223372036854775808 1887 -1734\012case int64/whole/3+3/1\012tol 0\012in x1 int64 3 : 9223372036854775807 -9223372036854775808 88\012in x2 int64 3 : 9223372036854775807 -9223372036854775808 -51\012arg axes int 1\012out int64 - : -4487\012case int64/whole/scalar+2x2/0\012tol 0\012in x1 int64 - : 9223372036854775807\012in x2 int64 2,2 : 9223372036854775807 -9223372036854775808 -13 -52\012arg axes int 0\012out int64 2,2 : 1 -9223372036854775808 -9223372036854775795 52\012case int64/whole/2x3x4+4x3x5/((1,2),(1,0))\012tol 0\012in x1 int64 2,3,4 : 9223372036854775807 -9223372036854775808 -87 -94 72 -74 -1 -54 -34 37 17 58 75 -44 -38 91 -71 21 -42 -69 56 -66 -71 4\012in x2 int64 4,3,5 : 9223372036854775807 -9223372036854775808 -24 31 -10 46 15 -78 -94 -34 -64 -89 84 43 -6 32 72 49 22 -73 14 99 51 57 -27 -8 -87 -24 67 95 18 -61 -36 -96 100 -71 89 65 36 89 31 60 -19 -71 50 -46 29 66 6 -64 -7 -49 28 8 23 -75 68 -95 69 -90\012arg axes1 ints 1,2\012arg axes2 ints 1,0\012out int64 2,5 : 3541 -9223372036854772145 9223372036854752216 -9223372036854775693 9223372036854770702 9223372036854764391 9223372036854775024 12622 14661 -21156\012case int64/whole/2x3x4+5x3/((1,),(-1,))\012tol 0\012in x1 int64 2,3,4 : 9223372036854775807 -9223372036854775808 -10 15 4 -54 -88 -92 91 -67 54 -51 86 10 -72 0 62 -28 -30 -21 -30 14 52 96\012in x2 int64 5,3 : 9223372036854775807 -9223372036854775808 -91 2 -82 48 -71 95 -19 -42 44 67 33 79 -51\012arg axes1 ints 1\012arg axes2 ints -1\012out int64 2,4,5 : -8280 4038 9223372036854774530 6315 9223372036854771450 -9223372036854769711 1212 9223372036854771951 -6865 9223372036854774959 -4904 9788 -8676 166 -10036 -9223372036854771182 5126 -8836 -8095 -4172 2644 -6352 354 -2894 9266 -1284 2988 -3636 -714 -2596 -4660 4812 1274 5188 -7398 9223372036854767072 6330 -3819 5508 -6555\012case int64/whole/3x4x2+4x2x3/((-1,0),(1,2))\012tol 0\012in x1 int64 3,4,2 : 9223372036854775807 -9223372036854775808 82 90 36 -30 67 -75 -65 38 73 -60 98 16 4 -43 -86 26 90 42 -14 72 -39 9\012in x2 int64 4,2,3 : 9223372036854775807 -9223372036854775808 -90 41 25 -28 53 47 -80 -87 16 -68 6 84 -100 -45 -96 -38 42 40 33 53 80 76\012arg axes1 ints -1,0\012arg axes2 ints 1,2\012out int64 4,4 : 7963 2612 9223372036854774306 9223372036854775344 9223372036854768640 -11069 -2262 12496 -1622 5604 6926 10132 9223372036854774849 12084 11799 -5044\012case int64/whole/2x0+0x3/1\012tol 0\012in x1 int64 2,0 :\012in x2 int64 0,3 :\012arg axes int 1\012out int64 2,3 : 0 0 0 0 0 0\012case int64/whole/0x2+2x3/1\012tol 0\012in x1 int64 0,2 :\012in x2 int64 2,3 : 9223372036854775807 -9223372036854775808 -65 -97 76 -82\012arg axes int 1\012out int64 0,3 :\012case int64/whole/2x3+4x5/((),())\012tol 0\012in x1 int64 2,3 : 9223372036854775807 -9223372036854775808 12 87 -12 -63\012in x2 int64 4,5 : 9223372036854775807 -9223372036854775808 99 57 -82 12 57 -34 97 78 -47 87 -33 63 -1 4 -68 38 13 -59\012arg axes1 ints -\012arg axes2 ints -\012out int64 2,3,4,5 : 1 -9223372036854775808 9223372036854775709 9223372036854775751 82 -12 9223372036854775751 34 9223372036854775711 -78 -9223372036854775761 9223372036854775721 -9223372036854775775 9223372036854775745 -9223372036854775807 -4 68 -38 9223372036854775795 -9223372036854775749 -9223372036854775808 0 -9223372036854775808 -9223372036854775808 0 0 -9223372036854775808 0 -9223372036854775808 0 -9223372036854775808 -9223372036854775808 -9223372036854775808 -9223372036854775808 -9223372036854775808 0 0 0 -9223372036854775808 -9223372036854775808 -12 0 1188 684 -984 144 684 -408 1164 936 -564 1044 -396 756 -12 48 -816 456 156 -708 9223372036854775721 -9223372036854775808 8613 4959 -7134 1044 4959 -2958 8439 6786 -4089 7569 -2871 5481 -87 348 -5916 3306 1131 -5133 12 0 -1188 -684 984 -144 -684 408 -1164 -936 564 -1044 396 -756 12 -48 816 -456 -156 708 -9223372036854775745 -9223372036854775808 -6237 -3591 5166 -756 -3591 2142 -6111 -4914 2961 -5481 2079 -3969 63 -252 4284 -2394 -819 3717\012case uint8/whole/3x4+3x4/2\012tol 0\012in x1 uint8 3,4 : 255 0 36 28 78 35 55 82 16 94 59 19\012in x2 uint8 3,4 : 255 0 38 84 63 98 53 74 19 51 58 37\012arg axes int 2\012out uint8 - : 63\012case uint8/whole/2x3x4+3x4x5/2\012tol 0\012in x1 uint8 2,3,4 : 255 0 64 65 22 12 63 60 18 100 6 38 96 94 52 17 89 71 56 70 90 89 6 78\012in x2 uint8 3,4,5 : 255 0 35 85 40 36 7 26 92 47 6 23 12 89 34 43 45 66 69 48 95 45 22 95 64 87 82 58 67 11 5 74 7 67 39 61 78 66 74 89 63 78 13 77 32 57 8 71 28 9 99 71 71 68 5 51 97 76 5 71\012arg axes int 2\012out uint8 2,5 : 199 13 4 67 109 172 142 225 189 166\012case uint8/whole/2x3+3x4/1\012tol 0\012in x1 uint8 2,3 : 255 0 78 59 97 37\012in x2 uint8 3,4 : 255 0 3 95 99 62 74 59 18 5 13 47\012arg axes int 1\012out uint8 2,4 : 125 134 243 243 226 55 156 11\012case uint8/whole/2x3+4/0\012tol 0\012in x1 uint8 2,3 : 255 0 78 39 90 31\012in x2 uint8 4 : 255 0 0 64\012arg axes int 0\012out uint8 2,3,4 : 1 0 0 192 0 0 0 0 178 0 0 128 217 0 0 192 166 0 0 128 225 0 0 192\012case uint8/whole/3+3/1\012tol 0\012in x1 uint8 3 : 255 0 7\012in x2 uint8 3 : 255 0 84\012arg axes int 1\012out uint8 - : 77\012case uint8/whole/scalar+2x2/0\012tol 0\012in x1 uint8 - : 255\012in x2 uint8 2,2 : 255 0 20 62\012arg axes int 0\012out uint8 2,2 : 1 0 236 194\012case uint8/whole/2x3x4+4x3x5/((1,2),(1,0))\012tol 0\012in x1 uint8 2,3,4 : 255 0 61 72 38 63 96 8 55 14 28 54 12 98 87 89 94 29 41 78 83 99 65 4\012in x2 uint8 4,3,5 : 255 0 66 2 42 85 57 2 39 84 34 6 48 92 88 25 11 2 58 36 17 53 5 5 95 18 68 77 9 96 13 75 28 45 80 94 85 19 57 3 0 29 54 68 57 14 40 12 84 44 1 23 73 63 63 85 96 56 32 44\012arg axes1 ints 1,2\012arg axes2 ints 1,0\012out uint8 2,5 : 87 166 247 38 227 158 68 15 20 85\012case uint8/whole/2x3x4+5x3/((1,),(-1,))\012tol 0\012in x1 uint8 2,3,4 : 255 0 75 11 88 71 45 91 98 58 61 8 35 37 62 6 56 38 82 13 17 30 12 12\012in x2 uint8 5,3 : 255 0 59 37 7 83 61 70 91 100 53 30 76 95 52\012arg axes1 ints 1\012arg axes2 ints -1\012out uint8 2,4,5 : 151 9 169 80 68 94 191 8 127 33 196 217 220 195 91 205 172 89 19 169 200 26 178 66 160 197 29 223 214 46 134 24 118 154 70 190 29 64 113 11\012case uint8/whole/3x4x2+4x2x3/((-1,0),(1,2))\012tol 0\012in x1 uint8 3,4,2 : 255 0 61 85 11 76 24 60 15 18 67 36 12 74 13 24 31 26 19 34 62 49 4 69\012in x2 uint8 4,2,3 : 255 0 93 95 1 72 18 22 60 93 82 66 91 83 64 97 42 31 5 95 67 33 58 84\012arg axes1 ints -1,0\012arg axes2 ints 1,2\012out uint8 4,4 : 166 244 92 69 233 173 99 76 193 72 44 137 32 4 198 39\012case uint8/whole/2x0+0x3/1\012tol 0\012in x1 uint8 2,0 :\012in x2 uint8 0,3 :\012arg axes int 1\012out uint8 2,3 : 0 0 0 0 0 0\012case uint8/whole/0x2+2x3/1\012tol 0\012in x1 uint8 0,2 :\012in x2 uint8 2,3 : 255 0 71 4 45 27\012arg axes int 1\012out uint8 0,3 :\012case uint8/whole/2x3+4x5/((),())\012tol 0\012in x1 uint8 2,3 : 255 0 10 42 24 22\012in x2 uint8 4,5 : 255 0 12 88 95 96 93 53 75 28 42 26 2 16 67 19 6 57 72 26\012arg axes1 ints -\012arg axes2 ints -\012out uint8 2,3,4,5 : 1 0 244 168 161 160 163 203 181 228 214 230 254 240 189 237 250 199 184 230 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 246 0 120 112 182 192 162 18 238 24 164 4 20 160 158 190 60 58 208 4 214 0 248 112 150 192 66 178 78 152 228 68 84 160 254 30 252 90 208 68 232 0 32 64 232 0 184 248 8 160 240 112 48 128 72 200 144 88 192 112 234 0 8 144 42 64 254 142 114 104 156 60 44 96 194 162 132 230 48 60\012case uint64/whole/3x4+3x4/2\012tol 0\012in x1 uint64 3,4 : 18446744073709551615 0 49 1 60 57 19 83 39 80 65 56\012in x2 uint64 3,4 : 18446744073709551615 0 8 64 49 64 27 42 74 15 65 90\012arg axes int 2\012out uint64 - : 24395\012case uint64/whole/2x3x4+3x4x5/2\012tol 0\012in x1 uint64 2,3,4 : 18446744073709551615 0 65 95 23 48 64 98 71 37 15 61 79 34 65 17 41 12 74 100 75 4 71 79\012in x2 uint64 3,4,5 : 18446744073709551615 0 68 84 80 35 23 8 46 30 100 61 7 70 45 26 71 92 94 92 37 54 32 51 33 77 57 86 49 71 27 65 90 99 59 60 68 3 81 15 23 58 84 40 72 85 77 90 73 11 2 66 58 17 78 88 61 30 81 77\012arg axes int 2\012out uint64 2,5 : 31302 37190 32039 41932 32384 27651 34625 30115 43351 36965\012case uint64/whole/2x3+3x4/1\012tol 0\012in x1 uint64 2,3 : 18446744073709551615 0 84 68 82 79\012in x2 uint64 3,4 : 18446744073709551615 0 58 87 1 63 31 96 97 84 27 4\012arg axes int 1\012out uint64 2,4 : 8149 7056 2210 249 7677 11802 8619 14104\012case uint64/whole/2x3+4/0\012tol 0\012in x1 uint64 2,3 : 18446744073709551615 0 65 89 14 49\012in x2 uint64 4 : 18446744073709551615 0 26 42\012arg axes int 0\012out uint64 2,3,4 : 1 0 18446744073709551590 18446744073709551574 0 0 0 0 18446744073709551551 0 1690 2730 18446744073709551527 0 2314 3738 18446744073709551602 0 364 588 18446744073709551567 0 1274 2058\012case uint64/whole/3+3/1\012tol 0\012in x1 uint64 3 : 18446744073709551615 0 76\012in x2 uint64 3 : 18446744073709551615 0 52\012arg axes int 1\012out uint64 - : 3953\012case uint64/whole/scalar+2x2/0\012tol 0\012in x1 uint64 - : 18446744073709551615\012in x2 uint64 2,2 : 18446744073709551615 0 39 8\012arg axes int 0\012out uint64 2,2 : 1 0 18446744073709551577 18446744073709551608\012case uint64/whole/2x3x4+4x3x5/((1,2),(1,0))\012tol 0\012in x1 uint64 2,3,4 : 18446744073709551615 0 36 89 97 33 8 96 77 59 26 37 76 46 94 60 19 48 5 11 2 52 67 3\012in x2 uint64 4,3,5 : 18446744073709551615 0 14 75 78 72 13 64 31 69 13 79 55 95 45 53 48 34 86 64 23 75 18 96 72 72 6 47 45 73 84 83 12 78 14 24 95 77 42 86 42 48 66 59 87 0 62 54 14 73 32 63 25 11 96 25 18 87 99 61\012arg axes1 ints 1,2\012arg axes2 ints 1,0\012out uint64 2,5 : 21298 27401 26985 26713 38187 19861 22485 16973 30136 30719\012case uint64/whole/2x3x4+5x3/((1,),(-1,))\012tol 0\012in x1 uint64 2,3,4 : 18446744073709551615 0 40 1 56 90 28 42 58 45 87 60 82 95 88 93 9 0 53 76 3 73 45 9\012in x2 uint64 5,3 : 18446744073709551615 0 90 69 37 43 31 95 36 40 48 48 42 18 41\012arg axes1 ints 1\012arg axes2 ints -1\012out uint64 2,4,5 : 5221 4497 7377 5432 3344 4050 5265 10170 6480 3465 7790 7537 7032 7120 5751 5399 4203 6181 4936 3258 188 6120 3505 3856 3729 6475 9694 5573 7304 6983 3962 9968 9383 8224 6495 717 9616 10427 7800 5643\012case uint64/whole/3x4x2+4x2x3/((-1,0),(1,2))\012tol 0\012in x1 uint64 3,4,2 : 18446744073709551615 0 59 98 18 81 12 7 38 83 26 16 7 6 75 86 54 71 16 87 56 50 58 13\012in x2 uint64 4,2,3 : 18446744073709551615 0 10 25 64 40 19 54 18 51 98 13 68 88 72 86 11 85 7 63 2 48 87 66\012arg axes1 ints -1,0\012arg axes2 ints 1,2\012out uint64 4,4 : 8693 12062 14112 14402 7055 10510 23451 13921 4951 7097 17154 8389 6767 14276 14245 13601\012case uint64/whole/2x0+0x3/1\012tol 0\012in x1 uint64 2,0 :\012in x2 uint64 0,3 :\012arg axes int 1\012out uint64 2,3 : 0 0 0 0 0 0\012case uint64/whole/0x2+2x3/1\012tol 0\012in x1 uint64 0,2 :\012in x2 uint64 2,3 : 18446744073709551615 0 51 82 93 2\012arg axes int 1\012out uint64 0,3 :\012case uint64/whole/2x3+4x5/((),())\012tol 0\012in x1 uint64 2,3 : 18446744073709551615 0 41 44 88 12\012in x2 uint64 4,5 : 18446744073709551615 0 20 88 72 38 53 79 19 42 82 67 27 6 76 90 95 4 17 84\012arg axes1 ints -\012arg axes2 ints -\012out uint64 2,3,4,5 : 1 0 18446744073709551596 18446744073709551528 18446744073709551544 18446744073709551578 18446744073709551563 18446744073709551537 18446744073709551597 18446744073709551574 18446744073709551534 18446744073709551549 18446744073709551589 18446744073709551610 18446744073709551540 18446744073709551526 18446744073709551521 18446744073709551612 18446744073709551599 18446744073709551532 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 18446744073709551575 0 820 3608 2952 1558 2173 3239 779 1722 3362 2747 1107 246 3116 3690 3895 164 697 3444 18446744073709551572 0 880 3872 3168 1672 2332 3476 836 1848 3608 2948 1188 264 3344 3960 4180 176 748 3696 18446744073709551528 0 1760 7744 6336 3344 4664 6952 1672 3696 7216 5896 2376 528 6688 7920 8360 352 1496 7392 18446744073709551604 0 240 1056 864 456 636 948 228 504 984 804 324 72 912 1080 1140 48 204 1008\012case bool/whole/3x4+3x4/2\012tol 0\012in x1 bool 3,4 : 1 1 1 0 1 1 0 1 0 1 0 0\012in x2 bool 3,4 : 0 0 0 0 0 0 1 0 0 1 0 0\012arg axes int 2\012out bool - : 1\012case bool/whole/2x3x4+3x4x5/2\012tol 0\012in x1 bool 2,3,4 : 1 0 1 1 1 0 0 1 1 0 0 1 0 1 0 0 0 1 0 1 1 1 1 1\012in x2 bool 3,4,5 : 1 0 1 1 0 1 1 0 1 0 1 0 1 1 1 1 0 0 1 1 1 0 1 0 1 0 0 0 0 0 1 0 0 0 1 0 1 0 0 0 1 0 1 0 0 1 0 1 0 0 0 0 1 0 1 0 1 0 0 0\012arg axes int 2\012out bool 2,5 : 1 1 1 1 1 1 1 1 1 1\012case bool/whole/2x3+3x4/1\012tol 0\012in x1 bool 2,3 : 1 0 1 0 0 1\012in x2 bool 3,4 : 1 0 0 0 0 0 1 1 0 0 1 1\012arg axes int 1\012out bool 2,4 : 1 0 1 1 0 0 1 1\012case bool/whole/2x3+4/0\012tol 0\012in x1 bool 2,3 : 0 1 0 0 0 1\012in x2 bool 4 : 0 1 1 1\012arg axes int 0\012out bool 2,3,4 : 0 0 0 0 0 1 1 1 0 0 0 0 0 0 0 0 0 0 0 0 0 1 1 1\012case bool/whole/3+3/1\012tol 0\012in x1 bool 3 : 0 0 0\012in x2 bool 3 : 1 1 1\012arg axes int 1\012out bool - : 0\012case bool/whole/scalar+2x2/0\012tol 0\012in x1 bool - : 0\012in x2 bool 2,2 : 0 0 1 1\012arg axes int 0\012out bool 2,2 : 0 0 0 0\012case bool/whole/2x3x4+4x3x5/((1,2),(1,0))\012tol 0\012in x1 bool 2,3,4 : 1 0 1 0 0 1 1 1 0 1 1 1 0 1 0 0 0 1 1 1 0 1 1 1\012in x2 bool 4,3,5 : 0 0 1 0 0 1 1 0 0 1 1 0 0 0 1 0 0 0 1 1 1 0 1 1 1 0 0 1 0 0 1 1 0 0 0 1 0 1 1 1 1 1 0 0 1 0 0 0 0 1 0 0 0 1 1 0 1 0 1 1\012arg axes1 ints 1,2\012arg axes2 ints 1,0\012out bool 2,5 : 1 1 1 1 1 1 1 1 1 1\012case bool/whole/2x3x4+5x3/((1,),(-1,))\012tol 0\012in x1 bool 2,3,4 : 0 1 1 0 1 1 0 0 1 1 0 0 0 0 0 0 1 0 0 0 0 1 0 0\012in x2 bool 5,3 : 1 0 0 1 1 1 1 1 1 0 1 1 0 0 1\012arg axes1 ints 1\012arg axes2 ints -1\012out bool 2,4,5 : 0 1 1 1 1 1 1 1 1 1 1 1 1 0 0 0 0 0 0 0 0 1 1 1 0 0 1 1 1 1 0 0 0 0 0 0 0 0 0 0\012case bool/whole/3x4x2+4x2x3/((-1,0),(1,2))\012tol 0\012in x1 bool 3,4,2 : 0 1 0 1 0 1 1 0 0 0 0 0 0 1 1 1 1 1 1 0 0 1 1 1\012in x2 bool 4,2,3 : 1 1 0 0 0 0 0 1 1 0 1 1 0 0 0 0 1 1 0 0 1 1 1 1\012arg axes1 ints -1,0\012arg axes2 ints 1,2\012out bool 4,4 : 0 1 1 1 0 1 0 1 0 1 1 1 1 1 1 1\012case bool/whole/2x0+0x3/1\012tol 0\012in x1 bool 2,0 :\012in x2 bool 0,3 :\012arg axes int 1\012out bool 2,3 : 0 0 0 0 0 0\012case bool/whole/0x2+2x3/1\012tol 0\012in x1 bool 0,2 :\012in x2 bool 2,3 : 1 0 0 0 1 0\012arg axes int 1\012out bool 0,3 :\012case bool/whole/2x3+4x5/((),())\012tol 0\012in x1 bool 2,3 : 1 1 0 1 1 1\012in x2 bool 4,5 : 0 1 0 0 0 1 0 0 1 1 0 1 0 1 0 1 0 1 0 1\012arg axes1 ints -\012arg axes2 ints -\012out bool 2,3,4,5 : 0 1 0 0 0 1 0 0 1 1 0 1 0 1 0 1 0 1 0 1 0 1 0 0 0 1 0 0 1 1 0 1 0 1 0 1 0 1 0 1 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 1 0 0 0 1 0 0 1 1 0 1 0 1 0 1 0 1 0 1 0 1 0 0 0 1 0 0 1 1 0 1 0 1 0 1 0 1 0 1 0 1 0 0 0 1 0 0 1 1 0 1 0 1 0 1 0 1 0 1\012case float32/whole/3x4+3x4/2\012tol 0\012in x1 float32 3,4 : 42fe0000 c3000000 42440000 42820000 41880000 429a0000 c25c0000 c2280000 3f800000 c2200000 42960000 42a40000\012in x2 float32 3,4 : 42fe0000 c3000000 c2860000 c0a00000 41a00000 425c0000 42400000 c2920000 41f00000 41980000 c2900000 c26c0000\012arg axes int 2\012out float32 - : 46b33400\012case float32/whole/2x3x4+3x4x5/2\012tol 0\012in x1 float32 2,3,4 : 42fe0000 c3000000 42700000 40400000 42300000 41c80000 c2380000 41f00000 420c0000 429c0000 c2a20000 40400000 c2540000 c2c40000 42140000 40c00000 42be0000 c2a20000 42a40000 42540000 429c0000 42580000 c2780000 c2a60000\012in x2 float32 3,4,5 : 42fe0000 c3000000 429c0000 c1f00000 42b60000 428e0000 42bc0000 42600000 41f80000 41980000 42960000 42b60000 c2380000 c2860000 42900000 c2c40000 42640000 c2c00000 c2ae0000 c1a80000 c2a60000 42900000 c1000000 41200000 40800000 42140000 40400000 42980000 c2a80000 c2580000 c1300000 c22c0000 40c00000 42c60000 42ac0000 c1600000 c28a0000 c2600000 41800000 c0c00000 c2200000 429e0000 c1e80000 42040000 c2100000 c2c80000 42a20000 c23c0000 42a80000 428a0000 c2840000 41200000 c2440000 c2300000 41500000 c2780000 41980000 42ba0000 c2580000 42880000\012arg axes int 2\012out float32 2,5 : 458eb000 c62ea000 c48fe000 c5d0e000 46314400 c6b61c00 460d2800 c6f06a00 46cfbe00 44e22000\012case float32/whole/2x3+3x4/1\012tol 0\012in x1 float32 2,3 : 42fe0000 c3000000 42860000 c0400000 c1c80000 c2a20000\012in x2 float32 3,4 : 42fe0000 c3000000 c2980000 c0000000 42380000 c2900000 41f80000 c1500000 c2920000 c2780000 41c80000 c25c0000\012arg axes int 1\012out float32 2,4 : 45a73000 c62ee800 c63aa400 c50e3000 4588f000 45e13000 c520c000 45959000\012case float32/whole/2x3+4/0\012tol 0\012in x1 float32 2,3 : 42fe0000 c3000000 42440000 c2740000 c29a0000 42340000\012in x2 float32 4 : 42fe0000 c3000000 42880000 40400000\012arg axes int 0\012out float32 2,3,4 : 467c0400 c67e0000 4606f000 43be8000 c67e0000 46800000 c6080000 c3c00000 45c27800 c5c40000 45504000 43130000 c5f21800 45f40000 c581a000 c3370000 c618cc00 461a0000 c5a3a000 c3670000 45b29800 c5b40000 453f4000 43070000\012case float32/whole/3+3/1\012tol 0\012in x1 float32 3 : 42fe0000 c3000000 c2ae0000\012in x2 float32 3 : 42fe0000 c3000000 c27c0000\012arg axes int 1\012out float32 - : 47146a00\012case float32/whole/scalar+2x2/0\012tol 0\012in x1 float32 - : 42fe0000\012in x2 float32 2,2 : 42fe0000 c3000000 42880000 c24c0000\012arg axes int 0\012out float32 2,2 : 467c0400 c67e0000 4606f000 c5ca6800\012case float32/whole/2x3x4+4x3x5/((1,2),(1,0))\012tol 0\012in x1 float32 2,3,4 : 42fe0000 c3000000 c2b40000 42140000 c2600000 428a0000 c2280000 41300000 c28a0000 c2440000 427c0000 c2a20000 c1a00000 42820000 42140000 40400000 c2b80000 c2200000 42200000 425c0000 c2300000 42b40000 c2240000 c1f00000\012in x2 float32 4,3,5 : 42fe0000 c3000000 c27c0000 41400000 c1200000 41c80000 c2820000 42500000 c2a40000 42100000 c27c0000 42ba0000 424c0000 42aa0000 41980000 41600000 41300000 42c60000 c1900000 c2860000 41b00000 c2960000 42180000 c2a00000 42b80000 c2b00000 c28c0000 c2000000 c1a80000 42400000 c1f00000 41500000 42b00000 41c00000 c2860000 42080000 c1500000 41f00000 c2200000 c2600000 41600000 42600000 c2b00000 c2080000 c2340000 c2780000 c1800000 41500000 42a80000 42920000 429a0000 40a00000 42a60000 c1f80000 41b00000 42980000 42740000 c2be0000 41600000 42b80000\012arg axes1 ints 1,2\012arg axes2 ints 1,0\012out float32 2,5 : 468a0200 c6c17000 c6df0a00 c536d000 460cd400 c6050400 c501b000 46382400 451d1000 c6397000\012case float32/whole/2x3x4+5x3/((1,),(-1,))\012tol 0\012in x1 float32 2,3,4 : 42fe0000 c3000000 41300000 40e00000 c2600000 41a00000 42080000 c2b40000 c2aa0000 42340000 c2b20000 42780000 c1a80000 c1a00000 c1880000 41600000 c0e00000 c1c00000 c1c00000 41880000 426c0000 42400000 41a00000 420c0000\012in x2 float32 5,3 : 42fe0000 c3000000 c28a0000 c22c0000 c2080000 40a00000 42ac0000 c2980000 42640000 40e00000 c2380000 c1880000 3f800000 41f80000 c2b60000\012arg axes1 ints 1\012arg axes2 ints -1\012out float32 2,4,5 : 46e3d400 c578e000 46217400 45997000 45bf7000 c6ab4200 459dc800 c61bac00 c5215000 c5613000 45472000 c501a000 c5d1b800 41d00000 460f3000 45fe1800 453fd000 462b8000 4543f000 c603a400 c5b69000 44b38000 45029000 c44f0000 c5af3800 c52dc000 44ef8000 45318000 43140000 c5a06000 c3e98000 44cde000 44bbc000 44214000 c5215000 c52fd000 c47b4000 44ee6000 c49fe000 c5254000\012case float32/whole/3x4x2+4x2x3/((-1,0),(1,2))\012tol 0\012in x1 float32 3,4,2 : 42fe0000 c3000000 42c20000 41980000 42900000 426c0000 42920000 c2540000 c0800000 c2500000 42600000 c1a00000 c1880000 423c0000 42580000 42c80000 c26c0000 c2a40000 42700000 42900000 42540000 40400000 41700000 3f800000\012in x2 float32 4,2,3 : 42fe0000 c3000000 427c0000 c0000000 42ae0000 428a0000 42340000 c2240000 42a80000 c1c00000 41e80000 41d00000 c29a0000 c1600000 421c0000 c0000000 41f00000 41c80000 42040000 42740000 42c40000 42080000 42ba0000 c22c0000\012arg axes1 ints -1,0\012arg axes2 ints 1,2\012out float32 4,4 : 453b6000 43b18000 c6704800 c5ea4800 463d6400 45f84800 c5947800 45ffd800 46932a00 46037800 c4ea0000 4647b400 463e4c00 45cc0800 c5265000 46649000\012case float32/whole/2x0+0x3/1\012tol 0\012in x1 float32 2,0 :\012in x2 float32 0,3 :\012arg axes int 1\012out float32 2,3 : 00000000 00000000 00000000 00000000 00000000 00000000\012case float32/whole/0x2+2x3/1\012tol 0\012in x1 float32 0,2 :\012in x2 float32 2,3 : 42fe0000 c3000000 42c00000 41a00000 41f80000 42840000\012arg axes int 1\012out float32 0,3 :\012case float32/whole/2x3+4x5/((),())\012tol 0\012in x1 float32 2,3 : 42fe0000 c3000000 c2840000 42600000 c1f80000 c2380000\012in x2 float32 4,5 : 42fe0000 c3000000 c1c80000 c1500000 40a00000 41e00000 41f80000 c2200000 42ba0000 41100000 42a80000 42600000 41d00000 c1c80000 41500000 c1f00000 00000000 42800000 c1000000 c2860000\012arg axes1 ints -\012arg axes2 ints -\012out float32 2,3,4,5 : 467c0400 c67e0000 c5467000 c4ce6000 441ec000 455e4000 45761000 c59ec000 46388c00 448ee000 4626b000 45de4000 454e6000 c5467000 44ce6000 c56e2000 00000000 45fe0000 c47e0000 c604f400 c67e0000 46800000 45480000 44d00000 c4200000 c5600000 c5780000 45a00000 c63a0000 c4900000 c6280000 c5e00000 c5500000 45480000 c4d00000 45700000 00000000 c6000000 44800000 46060000 c602f800 46040000 44ce4000 44568000 c3a50000 c4e70000 c4ffc000 45250000 c5bfd000 c4148000 c5ad4000 c5670000 c4d68000 44ce4000 c4568000 44f78000 00000000 c5840000 44040000 458a3000 45de4000 c5e00000 c4af0000 c4360000 438c0000 44c40000 44d90000 c50c0000 45a2c000 43fc0000 45930000 45440000 44b60000 c4af0000 44360000 c4d20000 00000000 45600000 c3e00000 c56a8000 c5761000 45780000 4441c000 43c98000 c31b0000 c4590000 c4704000 449b0000 c5343000 c38b8000 c522c000 c4d90000 c4498000 4441c000 c3c98000 44688000 00000000 c4f80000 43780000 4501d000 c5b69000 45b80000 448fc000 44158000 c3660000 c4a10000 c4b24000 44e60000 c585b000 c3cf0000 c5718000 c5210000 c4958000 448fc000 c4158000 44ac8000 00000000 c5380000 43b80000 4540a000\012case float32/positive/3x4+3x4/2\012tol 4\012in x1 float32 3,4 : 3f78780d 3f40d7e7 3fbeacd0 3f045542 3f44e4c5 3fbe7627 3f20e9d1 3fb631d7 3f91ea90 3f282252 3f1345d7 3f6d102d\012in x2 float32 3,4 : 3f8f4f84 3f1bc034 3fb128d6 3f7609e5 3f905a25 3f70f01f 3f4d1645 3fb1cb9e 3fa740ee 3fa79a6a 3fa1f3c2 3f1de5b9\012arg axes int 2\012out float32 - : 4148029e\012case float32/positive/2x3x4+3x4x5/2\012tol 4\012in x1 float32 2,3,4 : 3f933450 3f3266ad 3fbf4164 3f14849f 3fabfa12 3f9c8eac 3f1ed670 3f4a88c6 3f52dae9 3f61e500 3f591c34 3f876317 3fba6c9f 3f1d87fb 3f91428a 3f695999 3f0dbb46 3faf6fc3 3f713875 3f3007f7 3f7f695a 3f44fb6d 3fade906 3fb21cc3\012in x2 float32 3,4,5 : 3f919191 3f81d091 3f6ea0b3 3f8a4704 3f903096 3f36ef78 3f9f15a2 3f6f4b41 3fadd900 3fa84ccf 3f1e4174 3fba757f 3f86c3f4 3f0d449f 3f1763c7 3f189de9 3fa80343 3f405ef9 3f8ac98f 3f9860cc 3f3b00e1 3f5751a7 3fa452f5 3f5eacf5 3f24e4e0 3f14dde1 3f45d38a 3f2bc69e 3fa16183 3f14e20d 3f2d49f0 3f9d54f9 3fba385b 3facaf70 3f73b0df 3f261cd6 3f73bd6c 3f96dca0 3fb5c341 3f621df2 3f85892b 3fa8359e 3f52cdad 3fb5ab1a 3f5d5927 3fb81d2f 3fbdaee9 3f71c9db 3f048d8d 3faa297c 3f9bec97 3f98dc33 3f8b9c8c 3f088600 3fb990a4 3f09e3c7 3f9050e3 3f95bcfd 3f5e83c6 3f25d08c\012arg axes int 2\012out float32 2,5 : 4116ecbc 41528339 413c9860 4134facd 41273b69 4122dbfb 416126d8 41448488 4143abfd 4139edeb\012case float32/positive/2x3+3x4/1\012tol 4\012in x1 float32 2,3 : 3f9978b2 3f9f841a 3facbcfe 3fac29ae 3fbafc7c 3f34057b\012in x2 float32 3,4 : 3f39da14 3f38f621 3f801983 3fa7fc4b 3f92ace5 3f047c07 3f813e8d 3f8da74b 3f92105a 3f6eaad1 3f7a8dba 3f92d963\012arg axes int 1\012out float32 2,4 : 4075a95e 40313d55 4071dc48 409007ba 405cfbfb 4018896f 4060992b 4086090f\012case float32/positive/2x3+4/0\012tol 4\012in x1 float32 2,3 : 3f9aecef 3f3a2873 3f12a806 3fbffe79 3f092e5b 3f965725\012in x2 float32 4 : 3f8e064a 3f2604c4 3f33981a 3f893795\012arg axes int 0\012out float32 2,3,4 : 3fabe676 3f48f10b 3f595f6f 3fa614de 3f4e8e05 3ef17363 3f0298e3 3f479021 3f22b99b 3ebe375e 3ecdc53e 3f1d3785 3fd507bd 3f79052b 3f86b101 3fcdd1bc 3f18362a 3eb1ed3a 3ec079d6 3f130f2f 3fa6d010 3f42fe9d 3f52f084 3fa12a8e\012case float32/positive/3+3/1\012tol 4\012in x1 float32 3 : 3f874524 3f2058eb 3f8a010e\012in x2 float32 3 : 3fb9e2be 3f7f8074 3f6e3321\012arg axes int 1\012out float32 - : 404a6f4e\012case float32/positive/scalar+2x2/0\012tol 4\012in x1 float32 - : 3f203778\012in x2 float32 2,2 : 3f4b9b02 3f32fefe 3fa45387 3f24ccdf\012arg axes int 0\012out float32 2,2 : 3efed9fe 3ee00c4f 3f4daf9f 3ece4781\012case float32/positive/2x3x4+4x3x5/((1,2),(1,0))\012tol 4\012in x1 float32 2,3,4 : 3fa065db 3fb337d7 3fb448cd 3fabd5db 3f0b29fc 3f6ae98e 3f55432f 3f3a5081 3f9c4ece 3f5fc624 3f549a0e 3f43beee 3f91878a 3f2f1c5d 3f9bc5f2 3f8e7055 3f5ed1a3 3f606fe3 3fb35bad 3f9d2f10 3f0a718f 3fb35f32 3f03cbf8 3fa1e8f7\012in x2 float32 4,3,5 : 3f610c2a 3f9b9ad5 3f288437 3f8d3e8a 3f891fbc 3f4f0cc2 3f9b1a0b 3f9f66a3 3f911a76 3fbbf757 3f6fae61 3fbb253a 3fa4efb9 3fac3c49 3f79cb1a 3f9a89d7 3f8a8e54 3f2f59d4 3f854955 3f4703cc 3f40c4b5 3f1a246f 3f3dff54 3f0f53dc 3f8534f6 3f1aa6be 3f95e1b9 3f2770dc 3f5ce604 3f48af4f 3f90f667 3f1963bf 3f5a2303 3fb306ca 3fa660df 3f0b0779 3f880e06 3fabcf8d 3f9610ff 3f8303ee 3f51552a 3f4e9fa1 3f851246 3f56a44a 3fa10519 3f812acd 3f8c45ba 3fba77d4 3f6e725c 3fb30590 3f534c4c 3fbc0f07 3fbeecaa 3f1c4444 3f91d940 3f2395ba 3f4387b9 3f192b73 3fa4b082 3f86f502\012arg axes1 ints 1,2\012arg axes2 ints 1,0\012out float32 2,5 : 412c3c23 41495556 413f7b93 414b0881 4154d598 4120c1fd 414c2bb9 4143a455 414924a8 4158500b\012case float32/positive/2x3x4+5x3/((1,),(-1,))\012tol 4\012in x1 float32 2,3,4 : 3f75a34d 3fad559c 3f76c633 3fa834a9 3f915fcf 3f26b9a7 3faf1099 3f662a50 3f328769 3f4eabd4 3f1e6c0b 3f860d68 3fbbc4a3 3f984776 3f0cb07c 3f257d65 3f6d58b8 3f3d5a17 3f784d3c 3f30c6d8 3f1ff666 3f53fea6 3f12e2a0 3f88f80b\012in x2 float32 5,3 : 3f6fabeb 3fb5121c 3f977d05 3f490403 3f2e31c3 3f6572d0 3fbd3666 3f26384e 3f2b947c 3f8ea205 3f48450a 3f008321 3f979180 3f8e3ace 3f9fa312\012arg axes1 ints 1\012arg axes2 ints -1\012out float32 2,4,5 : 405523a7 4009aec1 4027e2ee 4013b2d6 405125ea 40494055 400eb937 403dce76 401b1ea2 405560d5 406474db 400f8074 402e9388 401d1af1 405bb603 406f7689 4025446c 404e9b7e 402c6122 40771e8d 405b29d3 4015f010 404c1c9a 402b1c86 4062fa89 4048f8e7 400b7fba 4032cf26 40147b5a 4050db89 4024339a 3fcd8a11 3fe9d1d4 3fd460dc 401c6c21 40364d8b 3ff7e118 4007c0e4 3fe61bfb 40378245\012case float32/positive/3x4x2+4x2x3/((-1,0),(1,2))\012tol 4\012in x1 float32 3,4,2 : 3fae984d 3f04764a 3fa8e92e 3f896b37 3fa1f0da 3f3ec417 3f6dbe59 3f8eed61 3f882b04 3f3b7084 3f46d2ce 3fb8aa86 3f16190c 3fa6428b 3f8157b5 3f88958f 3f718d12 3f95be4e 3f262d85 3f418986 3f277af2 3f3999a6 3f9270ef 3f273b0a\012in x2 float32 4,2,3 : 3f93c8c3 3f640d59 3f88dcf7 3f9f8d49 3f79a602 3f75d9e5 3fb84abd 3f8ce1ee 3f80ad3c 3f8d9fe3 3f082fd2 3f7b5757 3f0d67d7 3f8b3e67 3f973ec0 3f0e7de7 3fbe8284 3f2a5cbb 3f644b02 3faceaca 3f037025 3f6a0dfa 3fbe9f8e 3f28cc8b\012arg axes1 ints -1,0\012arg axes2 ints 1,2\012out float32 4,4 : 40c071f0 40c6348d 40a5d212 40af215b 40cc2ea2 40c35ba3 40b2d6e9 40c602dc 40b2610a 40ab4273 409e15d5 40ab32a0 40c82d00 40c167a2 40b378a5 40ba48f7\012case float32/positive/2x0+0x3/1\012tol 4\012in x1 float32 2,0 :\012in x2 float32 0,3 :\012arg axes int 1\012out float32 2,3 : 00000000 00000000 00000000 00000000 00000000 00000000\012case float32/positive/0x2+2x3/1\012tol 4\012in x1 float32 0,2 :\012in x2 float32 2,3 : 3fa6a35d 3f0a506d 3f9a15a8 3f7ee605 3f51b323 3f1947fd\012arg axes int 1\012out float32 0,3 :\012case float32/positive/2x3+4x5/((),())\012tol 4\012in x1 float32 2,3 : 3f6d2b7a 3f8794dd 3f3b1fca 3f547c8f 3f1178c5 3f4ea060\012in x2 float32 4,5 : 3fa56f02 3f1b1ee5 3f8744b6 3f8ee9f7 3f67e0d3 3fb67e33 3f41216c 3f7efb98 3f88fa6f 3f55c45f 3f900e8c 3f9fbe83 3fa31e6a 3f210c43 3f448518 3f01c598 3f3f94df 3f26a2da 3f87b399 3f860fc1\012arg axes1 ints -\012arg axes2 ints -\012out float32 2,3,4,5 : 3f9943dd 3f0fb5f2 3f7aa32b 3f8466df 3f56d285 3fa911d3 3f32ecbe 3f6c3a39 3f7dce38 3f460b1a 3f8575ef 3f93fe80 3f971edc 3f1533b4 3f361097 3ef073f0 3f317d5c 3f1a6111 3f7b70a1 3f7866b4 3faf3b7a 3f244efd 3f8f47c9 3f9760f8 3f759ccb 3fc14d57 3f4c91dc 3f870af3 3f91176f 3f626db8 3f9896e1 3fa934b6 3facc7c9 3f2a963b 3f5028ed 3f097553 3f4aedd2 3f30818e 3f8fbd3d 3f8e0087 3f71d943 3ee2c5a9 3f45bffa 3f50ed4d 3f297e05 3f8564d9 3f0d2b65 3f3a6172 3f483fe3 3f1c40fd 3f529907 3f698800 3f6e76f2 3eeb6fe9 3f0fa5a0 3ebdb6e7 3f0c0989 3ef39b4d 3f466215 3f43fc4f 3f89506c 3f00c10f 3f608d6f 3f6d3e93 3f407701 3f97794d 3f204da6 3f53a46a 3f636413 3f316ea1 3f6f2447 3f84977e 3f87648e 3f05ac83 3f231dd6 3ed76d8c 3f1f0480 3f0a4ff0 3f614583 3f5e8c8d 3f3c03d7 3eb04b5b 3f19bb77 3f226be1 3f03c3bb 3f4f6725 3edb7e15 3f10e4cb 3f1bacef 3ef2f225 3f23b866 3f358c89 3f39625c 3eb707d7 3edf5830 3e937c47 3ed9bb67 3ebd61b4 3f1a397d 3f185c56 3f8586f7 3efa6814 3f5a5c10 3f66b399 3f3b282d 3f934be0 3f1be1e2 3f4dce31 3f5d1eaa 3f2c89ef 3f688be8 3f80ef60 3f83a8a9 3f01fcc2 3f1e9e36 3ed17c99 3f1aa1d0 3f067f70 3f5b0f11 3f586953\012case float64/whole/3x4+3x4/2\012tol 0\012in x1 float64 3,4 : 405fc00000000000 c060000000000000 4048000000000000 c02a000000000000 c04c800000000000 403a000000000000 c058400000000000 c037000000000000 4057800000000000 4057c00000000000 402e000000000000 4039000000000000\012in x2 float64 3,4 : 405fc00000000000 c060000000000000 c053000000000000 4047800000000000 4057800000000000 403c000000000000 4046000000000000 c043000000000000 c03d000000000000 c052400000000000 c030000000000000 4026000000000000\012arg axes int 2\012out float64 - : 40c4b60000000000\012case float64/whole/2x3x4+3x4x5/2\012tol 0\012in x1 float64 2,3,4 : 405fc00000000000 c060000000000000 4008000000000000 4014000000000000 404d000000000000 c018000000000000 4034000000000000 c058400000000000 4039000000000000 c02c000000000000 404d800000000000 4033000000000000 4034000000000000 4059000000000000 c02a000000000000 c048000000000000 c053800000000000 c04f000000000000 c020000000000000 404c800000000000 c052400000000000 c04c800000000000 401c000000000000 c049000000000000\012in x2 float64 3,4,5 : 405fc00000000000 c060000000000000 404a800000000000 403e000000000000 404d000000000000 4050000000000000 c053400000000000 4054000000000000 c057800000000000 c057400000000000 4041800000000000 c010000000000000 c040000000000000 c045800000000000 4053400000000000 4045000000000000 c000000000000000 c049000000000000 c038000000000000 c045800000000000 c056c00000000000 4047800000000000 404f000000000000 c022000000000000 c041000000000000 0000000000000000 4050c00000000000 c050c00000000000 c03c000000000000 4047800000000000 4037000000000000 c04b000000000000 c03e000000000000 403d000000000000 4053800000000000 4055400000000000 c049000000000000 4032000000000000 4010000000000000 4037000000000000 c050000000000000 c014000000000000 c022000000000000 c058800000000000 4043800000000000 c056000000000000 4055000000000000 4030000000000000 404e000000000000 c056800000000000 c044000000000000 4033000000000000 c018000000000000 4022000000000000 c049800000000000 c052400000000000 4053400000000000 c050400000000000 4049800000000000 4054000000000000\012arg axes int 2\012out float64 2,5 : c0c16f0000000000 408dd80000000000 c0b0910000000000 40caa48000000000 40d0b4c000000000 40de8d8000000000 c0dbd28000000000 40ce1a8000000000 c0aaa00000000000 c0c10b0000000000\012case float64/whole/2x3+3x4/1\012tol 0\012in x1 float64 2,3 : 405fc00000000000 c060000000000000 c053000000000000 c018000000000000 c04c800000000000 4052800000000000\012in x2 float64 3,4 : 405fc00000000000 c060000000000000 c055800000000000 c052400000000000 c033000000000000 4054c00000000000 4057c00000000000 4054800000000000 4030000000000000 c010000000000000 c050c00000000000 c042000000000000\012arg axes int 1\012out float64 2,4 : 40d0f04000000000 c0d9f40000000000 c0d1918000000000 c0d0a1c000000000 4097840000000000 c0b0a30000000000 c0c3408000000000 c0baf40000000000\012case float64/whole/2x3+4/0\012tol 0\012in x1 float64 2,3 : 405fc00000000000 c060000000000000 c058000000000000 4046000000000000 4057c00000000000 4046000000000000\012in x2 float64 4 : 405fc00000000000 c060000000000000 c014000000000000 403a000000000000\012arg axes int 0\012out float64 2,3,4 : 40cf808000000000 c0cfc00000000000 c083d80000000000 40a9cc0000000000 c0cfc00000000000 40d0000000000000 4084000000000000 c0aa000000000000 c0c7d00000000000 40c8000000000000 407e000000000000 c0a3800000000000 40b5d40000000000 c0b6000000000000 c06b800000000000 4091e00000000000 40c7908000000000 c0c7c00000000000 c07db00000000000 40a34c0000000000 40b5d40000000000 c0b6000000000000 c06b800000000000 4091e00000000000\012case float64/whole/3+3/1\012tol 0\012in x1 float64 3 : 405fc00000000000 c060000000000000 c04d000000000000\012in x2 float64 3 : 405fc00000000000 c060000000000000 c056800000000000\012arg axes int 1\012out float64 - : 40e26ca000000000\012case float64/whole/scalar+2x2/0\012tol 0\012in x1 float64 - : 405fc00000000000\012in x2 float64 2,2 : 405fc00000000000 c060000000000000 c04c000000000000 c052400000000000\012arg axes int 0\012out float64 2,2 : 40cf808000000000 c0cfc00000000000 c0bbc80000000000 c0c21b8000000000\012case float64/whole/2x3x4+4x3x5/((1,2),(1,0))\012tol 0\012in x1 float64 2,3,4 : 405fc00000000000 c060000000000000 4049000000000000 4055400000000000 4039000000000000 c020000000000000 c04b800000000000 c03b000000000000 c04a800000000000 4044000000000000 4054800000000000 4052400000000000 c057000000000000 404e000000000000 c040800000000000 c051c00000000000 402a000000000000 4050800000000000 4053800000000000 c054c00000000000 402e000000000000 c020000000000000 4037000000000000 c02e000000000000\012in x2 float64 4,3,5 : 405fc00000000000 c060000000000000 c028000000000000 c04a000000000000 c052800000000000 c04d000000000000 4056c00000000000 c042000000000000 c043800000000000 4052400000000000 4050c00000000000 402e000000000000 c02c000000000000 c055800000000000 4046800000000000 c026000000000000 4058800000000000 4008000000000000 4055000000000000 c01c000000000000 c053400000000000 4054c00000000000 4008000000000000 c042000000000000 4038000000000000 4057000000000000 4058400000000000 c056c00000000000 403b000000000000 c031000000000000 c057c00000000000 0000000000000000 4052000000000000 4043000000000000 c04a800000000000 c038000000000000 c055000000000000 c041000000000000 c058400000000000 404a800000000000 4057000000000000 4026000000000000 c020000000000000 4057000000000000 4044800000000000 4000000000000000 4051c00000000000 404c800000000000 402e000000000000 4051000000000000 4051400000000000 c048000000000000 4054000000000000 4045000000000000 4056c00000000000 c051800000000000 4008000000000000 4050400000000000 4000000000000000 404e800000000000\012arg axes1 ints 1,2\012arg axes2 ints 1,0\012out float64 2,5 : 40cb9f8000000000 c0c58c0000000000 40b9720000000000 40a4ca0000000000 c0b1090000000000 c0d2e5c000000000 40cff68000000000 c0cdf70000000000 c0b6da0000000000 40a97c0000000000\012case float64/whole/2x3x4+5x3/((1,),(-1,))\012tol 0\012in x1 float64 2,3,4 : 405fc00000000000 c060000000000000 c03e000000000000 c055c00000000000 4050c00000000000 4040000000000000 c024000000000000 c043800000000000 4031000000000000 c052800000000000 4055800000000000 c055400000000000 c040000000000000 4020000000000000 4053c00000000000 c036000000000000 c055400000000000 c043000000000000 c048000000000000 c04a000000000000 4042800000000000 4030000000000000 4031000000000000 c008000000000000\012in x2 float64 5,3 : 405fc00000000000 c060000000000000 c04d000000000000 4036000000000000 4033000000000000 403c000000000000 4037000000000000 4054400000000000 4058000000000000 404a000000000000 c026000000000000 c058c00000000000 c028000000000000 c054c00000000000 4028000000000000\012arg axes1 ints 1\012arg axes2 ints -1\012out float64 2,4,5 : 40b9a70000000000 40b1bf0000000000 40c37e0000000000 40b0580000000000 c0bae10000000000 c0cf5e0000000000 c0b0b80000000000 c0bd200000000000 4073e00000000000 c09f600000000000 c0bd5e0000000000 4098580000000000 40ba640000000000 c0c3760000000000 40a15c0000000000 c0919c0000000000 c0b3ab0000000000 c0ca040000000000 40b0e00000000000 40a97a0000000000 40b23e0000000000 c0940c0000000000 c0afca0000000000 c0b1280000000000 40becb0000000000 40b3580000000000 c058800000000000 c095380000000000 c087700000000000 40a9640000000000 40cdab8000000000 4094580000000000 c07b700000000000 40a7120000000000 40a9500000000000 40af880000000000 c098500000000000 c0b38e0000000000 c071300000000000 40b1c00000000000\012case float64/whole/3x4x2+4x2x3/((-1,0),(1,2))\012tol 0\012in x1 float64 3,4,2 : 405fc00000000000 c060000000000000 c048000000000000 403e000000000000 c010000000000000 c04a800000000000 c044800000000000 c04a000000000000 4042000000000000 c02a000000000000 c020000000000000 c020000000000000 c055800000000000 c051400000000000 c022000000000000 c04d800000000000 c053800000000000 c040800000000000 c043800000000000 c03b000000000000 403f000000000000 4028000000000000 4036000000000000 c034000000000000\012in x2 float64 4,2,3 : 405fc00000000000 c060000000000000 4046000000000000 c010000000000000 4044000000000000 404e800000000000 c03d000000000000 c042800000000000 4048800000000000 4058c00000000000 c051400000000000 402c000000000000 c010000000000000 403a000000000000 c058000000000000 4040800000000000 c056c00000000000 404a800000000000 c056400000000000 4057c00000000000 4059000000000000 403d000000000000 c02c000000000000 4051400000000000\012arg axes1 ints -1,0\012arg axes2 ints 1,2\012out float64 4,4 : 40b7b40000000000 c0d4948000000000 40a86c0000000000 c0d4fc8000000000 c0c1558000000000 40a6d20000000000 40af5e0000000000 c093d40000000000 40c3a00000000000 40b1930000000000 c03e000000000000 c0b1690000000000 c0b93b0000000000 40936c0000000000 4079b00000000000 40a6e80000000000\012case float64/whole/2x0+0x3/1\012tol 0\012in x1 float64 2,0 :\012in x2 float64 0,3 :\012arg axes int 1\012out float64 2,3 : 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000\012case float64/whole/0x2+2x3/1\012tol 0\012in x1 float64 0,2 :\012in x2 float64 2,3 : 405fc00000000000 c060000000000000 4041800000000000 c040000000000000 404c800000000000 4052c00000000000\012arg axes int 1\012out float64 0,3 :\012case float64/whole/2x3+4x5/((),())\012tol 0\012in x1 float64 2,3 : 405fc00000000000 c060000000000000 4055000000000000 c020000000000000 c049800000000000 4055c00000000000\012in x2 float64 4,5 : 405fc00000000000 c060000000000000 c040800000000000 4050000000000000 4058400000000000 bff0000000000000 c03c000000000000 c04b800000000000 c035000000000000 c020000000000000 c055400000000000 c04b800000000000 4054400000000000 c053c00000000000 4048000000000000 4020000000000000 4040000000000000 4045000000000000 c04a000000000000 4054800000000000\012arg axes1 ints -\012arg axes2 ints -\012out float64 2,3,4,5 : 40cf808000000000 c0cfc00000000000 c0b05f0000000000 40bfc00000000000 40c80f8000000000 c05fc00000000000 c0abc80000000000 c0bb490000000000 c0a4d60000000000 c08fc00000000000 c0c5158000000000 c0bb490000000000 40c4178000000000 c0c3988000000000 40b7d00000000000 408fc00000000000 40afc00000000000 40b4d60000000000 c0b9cc0000000000 40c4570000000000 c0cfc00000000000 40d0000000000000 40b0800000000000 c0c0000000000000 c0c8400000000000 4060000000000000 40ac000000000000 40bb800000000000 40a5000000000000 4090000000000000 40c5400000000000 40bb800000000000 c0c4400000000000 40c3c00000000000 c0b8000000000000 c090000000000000 c0b0000000000000 c0b5000000000000 40ba000000000000 c0c4800000000000 40c4d60000000000 c0c5000000000000 c0a5a80000000000 40b5000000000000 40bfd40000000000 c055000000000000 c0a2600000000000 c0b20c0000000000 c09b900000000000 c085000000000000 c0bbe40000000000 c0b20c0000000000 40ba940000000000 c0b9ec0000000000 40af800000000000 4085000000000000 40a5000000000000 40ab900000000000 c0b1100000000000 40bae80000000000 c08fc00000000000 4090000000000000 4070800000000000 c080000000000000 c088400000000000 4020000000000000 406c000000000000 407b800000000000 4065000000000000 4050000000000000 4085400000000000 407b800000000000 c084400000000000 4083c00000000000 c078000000000000 c050000000000000 c070000000000000 c075000000000000 407a000000000000 c084800000000000 c0b94d0000000000 40b9800000000000 409a4c0000000000 c0a9800000000000 c0b3530000000000 4049800000000000 4096500000000000 40a5ea0000000000 4090bc0000000000 4079800000000000 40b0ef0000000000 40a5ea0000000000 c0b0230000000000 40af7a0000000000 c0a3200000000000 c079800000000000 c099800000000000 c0a0bc0000000000 40a4b80000000000 c0b0560000000000 40c5948000000000 c0c5c00000000000 c0a66e0000000000 40b5c00000000000 40c07b8000000000 c055c00000000000 c0a3080000000000 c0b2b10000000000 c09c8c0000000000 c085c00000000000 c0bce30000000000 c0b2b10000000000 40bb870000000000 c0bad90000000000 40b0500000000000 4085c00000000000 40a5c00000000000 40ac8c0000000000 c0b1ac0000000000 40bbde0000000000\012case float64/positive/3x4+3x4/2\012tol 4\012in x1 float64 3,4 : 3fec0df710bfc1f1 3fe2ba3c353b0c8b 3fe7b5b8a9378f14 3ff2c12ad50a64bc 3feb8b94ca20e440 3ff105e1d81378b8 3fe7cd3853ef8439 3ff21857fd65ae28 3ff530c86451c64a 3ff609737adbdf02 3ff5b5ccb35d7747 3ff619152bde05b6\012in x2 float64 3,4 : 3ff198fb79729c02 3ff5d972dbb763f2 3ff6cc9dfc92a71c 3ff66ad445754a20 3ff4997acbb2dfda 3ff0c521bd99be85 3fe1e8d3ae8a7b54 3ff1cc04fbef547c 3ff42ecb220069ce 3fe633b8d5d537b1 3fef05b49da41628 3ff35f1f4f6600e4\012arg axes int 2\012out float64 - : 402bf228a1902641\012case float64/positive/2x3x4+3x4x5/2\012tol 4\012in x1 float64 2,3,4 : 3fec8fec7fd8a5fa 3ff5ca8e02120a72 3fec69770889f16e 3ff690df183ab27c 3fec5b4eb4bd65b1 3fec5bd55e00fd0f 3fe5b8abf2fa583b 3ff55bb0c2cf85ae 3fe9e2eb373ea4cb 3ff15049c880817c 3ff7db96af745531 3ff516b9c6f5fd5e 3fee8e82aae38c9a 3fe226a48943b571 3fecda9fdfde1f8f 3fec07f1c35796c9 3fe692355d023f53 3ff1f79f3eda5824 3fe46e00ab6ca6b8 3ff6b4dd8b1a68bd 3fe8a0f09d214672 3ff5697f03d67d25 3fe55672c416b098 3fe8e13bf7da30ae\012in x2 float64 3,4,5 : 3ff713a41b828fa8 3ff00bb1a0534cce 3fea646e5c7b17fa 3ff6bb62090cfcd4 3febd54e38a3e498 3ff59a00951a1bf8 3fe4824b9c899db4 3ff06ba0c0876386 3ff59327fa373c75 3fe74e37e9974ac8 3ff433d951f822aa 3fe23e967592aa44 3ff44c702cc74a8c 3ff06e52f26cf55b 3ff2e5adf7a82c04 3fe0ca098fc319dc 3ff794f3f5b96e97 3ff0b978ae979545 3ff059ab2a3cd914 3ff173deb083c014 3fe52df8d54432fd 3fe62d9b31e7bb8b 3fe69319e0566ada 3fe71654ca8a1b4c 3fec3a7b7846130c 3ff1f78c93ac8e46 3ff5334ae598b8fa 3fe00ed450f87629 3ff1535506276e72 3ff696f1560fc837 3fee919c695328a2 3fe20ff28baf795c 3ff08015c5dc652d 3ff18e6c713be01e 3ff64bf523a54678 3ff5d4d1a85ba066 3fec131bba5145ab 3fe9083cc8f0d44a 3ff6813363ef74f1 3fec623c0ce0a3eb 3ff5a0a8967ea54a 3fee8898f80c3fb7 3ff62ebeeecf9685 3ff39faecf367b6f 3fe21b2e9fcba174 3fe145df046a97f7 3fe2b6b27b647154 3ff027286cdf54e0 3fe6f67831517425 3ff3cbc62bb50d50 3ff005ffcea310e2 3fe96033ea555147 3fe89a1b891f35c1 3fe3410a74f39572 3ff2c59cdb679aa4 3fe2732d892b513a 3fe216b36e272578 3fe7a96e3c9c3a82 3fee01217b898bba 3fe9666f9b9e9d9d\012arg axes int 2\012out float64 2,5 : 4029f05d017a88c6 40260e39b3ff9ccf 4027c4676f0fa675 402b295188a20df8 402a3881f567f551 4025c9bcdb429a7f 40226337e29568bf 402387716e7a5574 4026cc1a6ecb7aa4 402638cc6b189c15\012case float64/positive/2x3+3x4/1\012tol 4\012in x1 float64 2,3 : 3fe53098cf1ea92a 3ff0b1710d610a60 3fe3f7c6a26b40f5 3fe652158423fcf8 3ff614e7c38a9802 3fef216a7c878cde\012in x2 float64 3,4 : 3ff6db56c8871dff 3fede68f27d5acb8 3ff0f9c78c8bf026 3fe47e235487e4cd 3fedc7a6e865ec1c 3ff7a83463eed648 3ff19d488781ee82 3fe89cf6a8af9482 3fe2db1566d7fb89 3ff06b82dfdec81e 3fe555f5986882ca 3ff43168015667a3\012arg axes int 1\012out float64 2,4 : 400246d33f9c86ea 400669f289d7f23f 40022339403b61ac 40001ccd089373f0 4006d50d8122bc6f 400d868bf76b64f3 400743a976ae8d6f 4005e34abf375809\012case float64/positive/2x3+4/0\012tol 4\012in x1 float64 2,3 : 3ff3e2a93124415a 3fed06176064c03e 3ff107e10ec8fba6 3ff0a0a09fb987d7 3fe390d35dfdda14 3ff4689ea539d266\012in x2 float64 4 : 3fe2f4db32aea7c4 3ff7b6e9e00787b3 3fe363b820217245 3fefe8cef8c49101\012arg axes int 0\012out float64 2,3,4 : 3fe78f4f58df6535 3ffd79282661927a 3fe8191837c3b6f4 3ff3d43fcff75827 3fe13182681f95de 3ff5824791c8551b 3fe1960fb9b8e168 3fecf10e87b46f35 3fe42d7eaa8e9608 3ff93e06167cd1ee 3fe4a37ffee9ac71 3ff0fb894d1c61b8 3fe3b32a10768783 3ff8a4fd14a743b4 3fe4265ff823cd68 3ff09493b28ec0f2 3fd72e5a6d5e33be 3fecffdd3a64de3f 3fd7b5ec443c4bc1 3fe382a54be29e93 3fe82e0585d9eb82 3ffe3fb46b631e2c 3fe8bb6e95ef528b 3ff459d42e635973\012case float64/positive/3+3/1\012tol 4\012in x1 float64 3 : 3fe95cfedb37253b 3ff47816a9c3a1c8 3fe8db1ea1dfbc9a\012in x2 float64 3 : 3fe6ee6fb8d987fb 3fe48781ac69970e 3fe2b26f916fc6b3\012arg axes int 1\012out float64 - : 3ffd7b1ed0feb5ee\012case float64/positive/scalar+2x2/0\012tol 4\012in x1 float64 - : 3fe4fcbe2c23ffe7\012in x2 float64 2,2 : 3fe08299a7c4344e 3ff5d602fed8ba0a 3fed001cdbcd0454 3fef21f60eb8e3e2\012arg axes int 0\012out float64 2,2 : 3fd5a80d42348821 3feca471f75df9ee 3fe3051f454f3200 3fe46b1e3f7e2e4a\012case float64/positive/2x3x4+4x3x5/((1,2),(1,0))\012tol 4\012in x1 float64 2,3,4 : 3ff68a153470fb46 3ff2a1cde074a514 3ff34d9207fd5590 3ff6bdb89620a4f0 3ff4f1f6bf37f830 3ff08b478b206c40 3fe1ed4dcf14c04a 3ff47fef904e9af8 3fea6f78edc9d4b2 3ff5eb3863076535 3ff3b7690c6aefd8 3fef71ab4e7389f9 3ff2f18a6afa04d6 3fed8bcb7555ab42 3ff11aa21a6d4986 3fe083463e093932 3ff621ee7f216728 3fe4c202114933ac 3fe77be4c40373c6 3ff4c067025d7b0e 3fe341d50c422fe0 3fecd7b126d687b3 3fe3d7448d888f97 3ff227b6dac8c1c9\012in x2 float64 4,3,5 : 3fe0cb212e789191 3fe13baf5e8ae9e4 3feb1585a21a33c0 3fe85219591abca4 3ff640a1689ef85a 3fecfc6ddef5b776 3ff642814e057e60 3ff5ae1e75706812 3fe07033e64153c8 3ff0a78c6661d46a 3ff1431a434fedbd 3ff04e0f461fc632 3fed56aa01cb73ba 3ff4c2d98fa5b00b 3ff0e88755a22126 3fef9dbc77eacec5 3fedb8bf8508f888 3fe1e98f1b66801a 3ff080af5578a31c 3fe0e5dab24c3671 3fe4112e600f6364 3fe3315550493e44 3ff5c1b8fd7fc8ae 3fe56e2954aa178a 3ff7fc617433e502 3fe86b7653d6af06 3ff316418454f126 3fef91ee991840bf 3ff5055e40312cc3 3fe21681fa40bc9b 3fe207bed39079db 3ff3a5d2a2b05bea 3ff402e5de87288c 3ff52c89bf2a71c9 3ff48f9eb8423601 3ff106d28dc2d55c 3feccb79d8023201 3fea36ea6ac0b1be 3fe7b0e2b78081e4 3ff02d9f75fe7616 3fe9be028a90dda6 3fe4e9c97ee6f6f1 3ff2b9be246e91ba 3fe284f4abd4fdc5 3feb1ad60ded2f29 3fee42416f958da6 3fe35b5ca18ba62f 3ff275eef9d023de 3ff160c347d429b8 3fe50e5befde9070 3ff4212b746271a2 3fe0aa97c807d688 3ff719f604047336 3fe233b9141a3cc0 3fee54eca036fba2 3fe892c052cfc4c2 3ff29d358c77cb29 3fe227f8ff1351c6 3fefaac8d9dbf6f0 3fe7a69c26c3449e\012arg axes1 ints 1,2\012arg axes2 ints 1,0\012out float64 2,5 : 402746dd15071af5 4028701025ae43e3 402d2e35d46aa2e7 4028f4a5b26a8dd5 402a576554c43c23 4022ce9aedefcc90 40245dcfdaf3b3b2 4026fbe390781773 40236679259acbe4 40257b1cc33f2c64\012case float64/positive/2x3x4+5x3/((1,),(-1,))\012tol 4\012in x1 float64 2,3,4 : 3ff6aaee4b9000d4 3fe29db009c40726 3ff0c9e44ea1470c 3fef82071824f3c4 3ff6c244087dd8e2 3fee673e5fbd3ecd 3fe12f8716de080b 3ff11e2947840ea8 3ff50727f6f2b222 3fee2164a1be8e39 3fe1c605e5cb2912 3fee56d91a919135 3ff7dbfb13d48dc5 3febe97a4bc8fcb2 3ff043fc9bae9e30 3ff4aba8e97ce138 3fe43c38daa6b5da 3ff37fc08847c353 3ff461638c4c0e08 3ff1f32cdd460bca 3ff35fc97ae85317 3fee642df1321193 3fef89795f8e4f79 3ff5dc912f5b2982\012in x2 float64 5,3 : 3ff790bd1723adde 3febc23860b22e74 3ff63cb2626f7af8 3fe6bde730f6d314 3ff4d2439f6eb0c4 3feb6c1646e0b04d 3ff45ba03aa0150f 3ff3fdc912f0f31e 3fe080f9dc6f5b6e 3fe8fb8b91a609f0 3ff16ce1ffee8d3e 3fe27e7daa751252 3fe95fe734b31a42 3ff1ec2296c07fd2 3ff7523fddda8d14\012arg axes1 ints 1\012arg axes2 ints -1\012out float64 2,4,5 : 4014969b11fbc961 400fdf825143abcb 401107df1dd0528f 400b51684deb8689 4012878997418a94 4007eabbf806092d 4003a75bbf299cd1 40034dacca91af4f 400043c54739d7e6 40072f11c5142e86 40064413206a098a 3ffeba9e2a317d69 4002572c5238f9cd 3ffb99f0012ec240 4001f20f84c2a9e0 400d9148bc72f63b 40073c5c61e0dfef 4008a0d5b997fff3 4003dac316719a60 400ae38b3f1a378f 4011b604d49d1565 40075cd84318004a 400a7eea0fe2fb4d 40046bec64c64b14 400d3efbd8ff6b83 400d4b5bcfae9209 4008284d989f2725 4008fa90334142df 400474f7452d2c30 400b87544fd7f8af 400fc6894861d8da 4009cc0bd9685ba7 400b257c049692f4 40060101b330cb91 400d5afebd3f40a3 401319859074c044 400c643e8ac90a94 400e006a0a408348 4008291ef8675319 40111732a6e425a3\012case float64/positive/3x4x2+4x2x3/((-1,0),(1,2))\012tol 4\012in x1 float64 3,4,2 : 3fe49aa4c177bada 3ff75ed69e97547e 3fe7af40b47b060e 3fe3d5f94a7027d7 3ff2f168dd7e1c50 3ff25d3f696a6e1a 3ff62b17f6a12367 3fe69d0d69040781 3ff11766c0bfb1a4 3fe387adc6dae7e4 3feadef6c561f695 3ff0960dc08fb218 3ff563ba6dc7c4ee 3fe055fe45973142 3fe87ad4dcb54563 3fed545fbf93de3b 3feeb64751e73ec4 3ff560079a83dcdc 3fe982c99f68dfc4 3ff119235d7ab390 3ff318d063db51fa 3ff02ebe1026be7a 3ff5ba9db4bd2d56 3fed4e6007a96d41\012in x2 float64 4,2,3 : 3fe4b021aa7ab7ea 3fe9fc4aab35691a 3fe28a78ecb0376a 3fe0f530f3a415ae 3fe11184e60c389f 3fe2140ac3f3b941 3ff6067232c8ff3e 3fe13a8c8727f83d 3fee820537be2fd8 3fe204b93a5d6cc7 3fe72d30b123a062 3ff21f463c171afc 3ff72aeddd5ff9ac 3ff403d2a4965246 3ff5a08d6e409492 3fed4cc162adf80f 3ff76f6afca38202 3fea5243ad332f68 3ff6fc1f1cb6e0a5 3febf3d3329cb087 3ff086dccee42d14 3fe08ce30b951183 3ff01a4faee85244 3ff63ae5f676d95f\012arg axes1 ints -1,0\012arg axes2 ints 1,2\012out float64 4,4 : 400d8d8748f49fc7 40149dcac31697c7 401b9595659200bb 40184d08b1f66489 4008dc0a8aaf94c9 40122a3453c1fa6d 4018a89ce4b6342e 4015e01b7c3380c4 400ff4af116047db 401698971051187f 401e85a8f6a9051b 401a74c57165f12c 400d79fea9037373 4016da02f3ff1337 401e2aa9bb52dcf2 401a7ca5dfb07429\012case float64/positive/2x0+0x3/1\012tol 4\012in x1 float64 2,0 :\012in x2 float64 0,3 :\012arg axes int 1\012out float64 2,3 : 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000\012case float64/positive/0x2+2x3/1\012tol 4\012in x1 float64 0,2 :\012in x2 float64 2,3 : 3fe49f57bf920d18 3fe4b5bb0009c6af 3fe036dccfe30c41 3feec3850ed33b08 3ff462daf8c10c64 3ff1f7b27832c0d4\012arg axes int 1\012out float64 0,3 :\012case float64/positive/2x3+4x5/((),())\012tol 4\012in x1 float64 2,3 : 3ff64ff851e934b6 3ff65fec193a55e9 3ff05a3f734bb092 3ff118a4e18c8637 3ff2ef585d488195 3ff248bfddd6e278\012in x2 float64 4,5 : 3ff6b1568a8bfa48 3ff5f5431dbe08da 3ff6ee1bc5ce9e40 3fec10f029b4b83a 3ff6c0364b397b5f 3ff4adf3c83f25c2 3ff3f0ea58cf7234 3fe65c95da6f9f0d 3fed8c7b129cc7c0 3ff2fa3539ca64c0 3ff54f1a81871ec9 3ff7505acb4421cc 3fec6e1172c6350b 3ff46c125823dc0e 3fe8102b98326fd6 3ff7077f30e4405c 3ff59e71cdb02e22 3fe11eb0f96d02a9 3ff02e127c7a2ef6 3fe2e8a5cc0e6407\012arg axes1 ints -\012arg axes2 ints -\012out float64 2,3,4,5 : 3fffa542cab6761d 3ffe9efc0e422338 3ffffa01b92ee360 3ff391c8b8afe181 3fffba00cb44b056 3ffcd68b092436fc 3ffbceed3b7a6643 3fef2f123dcd6029 3ff49a6cb8fe7bb4 3ffa76e31da3e93b 3ffdb745bc2b3980 40004181b6519c0e 3ff3d2b857c8a3b9 3ffc7aabc76d9bbe 3ff0c7409f2c90a8 40000eb4a8aa2920 3ffe25ea534b0431 3fe7dfc494216f46 3ff6903803623711 3fea5e66220a8d09 3fffbbe2cbdb66bc 3ffeb4e08ba3230c 4000086f2891efda 3ff39fc678b3a86d 3fffd0afa0cdcc42 3ffceb293132c704 3ffbe2ceea7e4d40 3fef455dbefef937 3ff4a927ad825223 3ffa89ced3faa4b8 3ffdcc848fdb1db9 40004d20fc492bc2 3ff3e0e484df80cf 3ffc8f08405e89a2 3ff0d33f8448850b 40001a2f9ca7f13a 3ffe3b7841ac83aa 3fe7f0d6316f99a4 3ff6a059b9febcd9 3fea7140565d54bf 3ff731560f2206e6 3ff6711dcb384d4b 3ff76f7210d08424 3fecaf3ebd8f784a 3ff74089b5678d34 3ff522984579893b 3ff46164934fa880 3fe6dab7530d9cda 3fee332674f7901b 3ff3653fe7212f9a 3ff5c74bf7a57152 3ff7d3db3e60d7ee 3fed0e6d532e1efb 3ff4df433c0540a0 3fe897e5fa7c4181 3ff78964afcee841 3ff61862c97e5e4b 3fe17f41811e72c1 3ff08955ce76d7c3 3fe3534d6cf8a352 3ff83f5fcea0b70b 3ff776697bc05160 3ff8804ef7aeb3f1 3fedfd39cdd0ef3d 3ff84f4474413890 3ff618ad0cf60f1b 3ff54eafdc5eb19b 3fe7e4d08918a068 3fef92c5fcdb05f7 3ff447136d6483fd 3ff6c4de689516b2 3ff8e9494072ad0c 3fee60bc9d17210d 3ff5d2480cc975f0 3fe9b63e8c0f76e4 3ff89b6fb4373f4c 3ff719a55e1035b1 3fe24afa7e65e7d1 3ff149df7c5003e2 3fe4344ffcb2793f 3ffadaf7ac3c9b51 3ff9fc6460f84bcf 3ffb22e2a0abdaf4 3ff09b73199269ce 3ffaec91e57347f5 3ff8790ae013d65a 3ff7995471c3936c 3fea76ab13c4246f 3ff17c080a20dfea 3ff6755e2adc0374 3ff937c11cf4f802 3ffb972732c903dc 3ff0d28e6470ff50 3ff82b13bea28a54 3fec7a277ba4fd58 3ffb40ee426a965c 3ff995a630d38473 3fe442a018c5c49a 3ff325de5be7a063 3fe660961ff61d8d 3ff9eeaf80e845d1 3ff917c27fbf6a63 3ffa3421b3daf202 3ff009557b7e69b5 3ff9ffaedaebca3f 3ff7a1b90592bfa5 3ff6c9b2e2e1ff92 3fe98dd55f5c9180 3ff0e2327ab946c4 3ff5afc562820050 3ff859e150be1aa6 3ffaa4674fba35ef 3ff03e8bede0f2a6 3ff7566fdaf6f901 3feb7f9a5e1090a8 3ffa5124fc27fa3d 3ff8b48c46b13138 3fe3905e80bb8856 3ff27d66258bf52d 3fe59bb42f0d0a96\012case mixed/int8+float32\012tol 0\012in x1 int8 2,3 : 127 -128 51 -17 19 97\012in x2 float32 2,3 : 42fe0000 c3000000 41100000 422c0000 42c00000 c1b80000\012out float32 - : 46f8b400\012"}
;
string_0_sysvq0asl const tensordotCases_0_tenwq6u3m1 = {
  .bytes_0 = 8227365626727984894ull, .more_0 = (&strlit_0_I11779533413191610080_tenwq6u3m1)}
;
