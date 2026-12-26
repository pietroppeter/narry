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
LongString_0_sysvq0asl const strlit_0_I12127753957984499155_routwt9eb = {
  .fullLen_0 = IL64(18519), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "narry-reference 1\012numpy 2.5.5\012function round\012case int8/edges-and-random\012tol 0\012in x int8 32 : 0 1 2 3 7 10 127 126 63 -1 -2 -3 -7 -10 -128 -127 -45 69 -55 40 -6 45 -89 77 114 -44 -76 79 0 50 116 -98\012out int8 32 : 0 1 2 3 7 10 127 126 63 -1 -2 -3 -7 -10 -128 -127 -45 69 -55 40 -6 45 -89 77 114 -44 -76 79 0 50 116 -98\012case int16/edges-and-random\012tol 0\012in x int16 32 : 0 1 2 3 7 10 32767 32766 16383 -1 -2 -3 -7 -10 -32768 -32767 -91 91 -13 -50 -39 -34 -95 67 18204 -354 -18540 21866 18560 32628 -13140 -9721\012out int16 32 : 0 1 2 3 7 10 32767 32766 16383 -1 -2 -3 -7 -10 -32768 -32767 -91 91 -13 -50 -39 -34 -95 67 18204 -354 -18540 21866 18560 32628 -13140 -9721\012case int32/edges-and-random\012tol 0\012in x int32 32 : 0 1 2 3 7 10 2147483647 2147483646 1073741823 -1 -2 -3 -7 -10 -2147483648 -2147483647 65 -49 19 28 -88 -7 60 -23 1937925353 -1088531720 326149123 -460838066 1587305004 -1398829107 -1702199708 -1691010602\012out int32 32 : 0 1 2 3 7 10 2147483647 2147483646 1073741823 -1 -2 -3 -7 -10 -2147483648 -2147483647 65 -49 19 28 -88 -7 60 -23 1937925353 -1088531720 326149123 -460838066 1587305004 -1398829107 -1702199708 -1691010602\012case int64/edges-and-random\012tol 0\012in x int64 32 : 0 1 2 3 7 10 9223372036854775807 9223372036854775806 4611686018427387903 -1 -2 -3 -7 -10 -9223372036854775808 -9223372036854775807 84 -70 -13 96 -46 16 -92 17 2582196851610288440 1375841933802045000 4290616844174175284 1262870535859202900 102503197718027832 423598437245628866 486645455224362980 1397286771483660491\012out int64 32 : 0 1 2 3 7 10 9223372036854775807 9223372036854775806 4611686018427387903 -1 -2 -3 -7 -10 -9223372036854775808 -9223372036854775807 84 -70 -13 96 -46 16 -92 17 2582196851610288440 1375841933802045000 4290616844174175284 1262870535859202900 102503197718027832 423598437245628866 486645455224362980 1397286771483660491\012case uint8/edges-and-random\012tol 0\012in x uint8 25 : 0 1 2 3 7 10 255 254 127 88 68 29 37 16 47 2 55 63 72 56 146 216 213 136 19\012out uint8 25 : 0 1 2 3 7 10 255 254 127 88 68 29 37 16 47 2 55 63 72 56 146 216 213 136 19\012case uint16/edges-and-random\012tol 0\012in x uint16 25 : 0 1 2 3 7 10 65535 65534 32767 7 52 85 26 64 41 77 3 37140 24590 39871 17608 59843 26364 36071 22692\012out uint16 25 : 0 1 2 3 7 10 65535 65534 32767 7 52 85 26 64 41 77 3 37140 24590 39871 17608 59843 26364 36071 22692\012case uint32/edges-and-random\012tol 0\012in x uint32 25 : 0 1 2 3 7 10 4294967295 4294967294 2147483647 51 93 75 35 82 50 57 50 75171048 4068588557 959674533 804806986 4115198212 3163919618 3945165202 1025188004\012out uint32 25 : 0 1 2 3 7 10 4294967295 4294967294 2147483647 51 93 75 35 82 50 57 50 75171048 4068588557 959674533 804806986 4115198212 3163919618 3945165202 1025188004\012case uint64/edges-and-random\012tol 0\012in x uint64 25 : 0 1 2 3 7 10 18446744073709551615 18446744073709551614 9223372036854775807 86 4 99 99 96 37 5 39 6580947119042590 85695601216670088 1798988333092572246 5158981427352971400 2148454930158105192 3252403262378797218 3734479648886388008 1490742944566557460\012out uint64 25 : 0 1 2 3 7 10 18446744073709551615 18446744073709551614 9223372036854775807 86 4 99 99 96 37 5 39 6580947119042590 85695601216670088 1798988333092572246 5158981427352971400 2148454930158105192 3252403262378797218 3734479648886388008 1490742944566557460\012case float32/halves\012tol 0\012in x float32 17 : 3f000000 3fc00000 40200000 40600000 bf000000 bfc00000 c0200000 3f000000 be4ccccd 3e4ccccd 59800000 7f800000 ff800000 4b000000 4affffff 3f333333 bf333333\012out float32 17 : 00000000 40000000 40000000 40800000 80000000 c0000000 c0000000 00000000 80000000 00000000 59800000 7f800000 ff800000 4b000000 4b000000 3f800000 bf800000\012case float32/edges-and-random\012tol 0\012in x float32 48 : 00000000 80000000 3f800000 bf800000 3dcccccd 3f000000 3fc00000 40200000 c0200000 40400000 3eaaaaab 40490fdb 402df854 7f7fffff ff7fffff 00800000 00000001 34000000 3f800001 4b000000 4b000002 7f800000 ff800000 7fc00000 bdd07fe1 bf8e6277 3ef10e00 bf308254 bf1cb3b7 becd8eb6 bfe80580 3e12a2c7 3fcc7b2a 3faac062 3f84a3a6 bfbbea60 4b9360bb c190f6a9 2a961b77 2f0995c3 44779909 c968e3a9 51594aa5 bcc42411 388cb23d aec43b9e b106375d d3d87365\012out float32 48 : 00000000 80000000 3f800000 bf800000 00000000 00000000 40000000 40000000 c0000000 40400000 00000000 40400000 40400000 7f7fffff ff7fffff 00000000 00000000 00000000 3f800000 4b000000 4b000002 7f800000 ff800000 7fc00000 80000000 bf800000 00000000 bf800000 bf800000 80000000 c0000000 00000000 40000000 3f800000 3f800000 bf800000 4b9360bb c1900000 00000000 00000000 44778000 c968e3b0 51594aa5 80000000 00000000 80000000 80000000 d3d87365\012case float64/halves\012tol 0\012in x float64 17 : 3fe0000000000000 3ff8000000000000 4004000000000000 400c000000000000 bfe0000000000000 bff8000000000000 c004000000000000 3fdfffffffffffff bfc999999999999a 3fc999999999999a 4330000000000000 7e37e43c8800759c fe37e43c8800759c 4160000010000000 415fffffe0000000 3fe6666666666666 bfe6666666666666\012out float64 17 : 0000000000000000 4000000000000000 4000000000000000 4010000000000000 8000000000000000 c000000000000000 c000000000000000 0000000000000000 8000000000000000 0000000000000000 4330000000000000 7e37e43c8800759c fe37e43c8800759c 4160000000000000 4160000000000000 3ff0000000000000 bff0000000000000\012case float64/edges-and-random\012tol 0\012in x float64 48 : 0000000000000000 8000000000000000 3ff0000000000000 bff0000000000000 3fb999999999999a 3fe0000000000000 3ff8000000000000 4004000000000000 c004000000000000 4008000000000000 3fd5555555555555 400921fb54442d18 4005bf0a8b145769 7fefffffffffffff ffefffffffffffff 0010000000000000 0000000000000001 3cb0000000000000 3ff0000000000001 4330000000000000 4330000000000002 7ff0000000000000 fff0000000000000 7ff8000000000000 bffede2183f938e8 3fe9326b36c6f890 bff7adfae41b6272 3fd72d13e7dfdd58 3ff6e6e7c97193a8 bff508f0b5cd8834 bfea981ea201065c 3ffbf715a5caeb22 3fe7fc913e396628 3fc666acf884b530 3fed31b967ea8ef8 bff15a9fc4988e2e 41a6f864640a3695 413464746a167377 3f638b07fb2f9ef6 4217c488878d85af c03220734fd6bebe 40eede6920058f67 bef1b6e87f01a396 c19605489392d103 3fba3592e888d03a bea41b32fdf2674d c16fbe2a43afadfa bebed1eb4aac65e6\012out float64 48 : 0000000000000000 8000000000000000 3ff0000000000000 bff0000000000000 0000000000000000 0000000000000000 4000000000000000 4000000000000000 c000000000000000 4008000000000000 0000000000000000 4008000000000000 4008000000000000 7fefffffffffffff ffefffffffffffff 0000000000000000 0000000000000000 0000000000000000 3ff0000000000000 4330000000000000 4330000000000002 7ff0000000000000 fff0000000000000 7ff8000000000000 c000000000000000 3ff0000000000000 bff0000000000000 0000000000000000 3ff0000000000000 bff0000000000000 bff0000000000000 4000000000000000 3ff0000000000000 0000000000000000 3ff0000000000000 bff0000000000000 41a6f86464000000 4134647400000000 0000000000000000 4217c488878c0000 c032000000000000 40eede6000000000 8000000000000000 c196054894000000 0000000000000000 8000000000000000 c16fbe2a40000000 8000000000000000\012case complex128/random\012tol 0\012in x complex128 60 : bfeee39e21df0d3c bfdadf1cb8a48220 3ff816f977408bd8 bff38e4a966c9d28 3ff7a12a0e173692 bfc1b3b57451efb0 bfe2d739d3eec03c bfe34736327936e4 bff5508646414264 bfee1f4ac9d277bc bfe9137c4635de48 3ff3978b8b25415e bfc1aaab9fbb16e0 3fdef411f74406b8 bf99122ce9131800 bffdd530a40f121e bfff85bf10e8fe66 bff3743eaf4715b6 3ff28ad8ef2443b4 bff26fd1a616ac00 3ff8b5bcafe9ca9e 3fe57c4d9814ed74 bfce608ca274cd60 3ff048e0f91260f2 bfdce804b0532900 bffb80164f0d599c 3ffcdf90d83f390e bfd59546a4369020 bfe7cdcb07b5ba34 bfe2962722808444 3fc0dc012b2eee30 bfe65ee2b77335d4 bfdc8c7cee768e38 3fd9606880b64c90 bfed8a0e108eaf8c 3ff9054cdd851b24 bff893923b6201e6 3fdc0dee4bfa5848 bfc58d22698b8260 bff97048e9cffd00 bffe0da35e1490dc bffdb0c33e97f210 bfd1904266afd468 bffcfbf5de4f5912 bff88d06d76af124 3ff0fcd906a1abf2 bff9b644469481ae bfdabc67782aa578 bfb0e97955913380 3fde436ebce251f0 bff79c6e481a1366 3fe4b839bbd2ec74 3fef8cca5983f124 bff6137cf7b20a04 bff9c369ca2fa53a bfdce1de209f0390 3fc21928e28b6b40 bfd3c979af96e1f8 bfb89b2a7e75b460 bfed55ba03941bd8 bfe9c6b544d184b8 bff0edd767351576 bfd4baa1a2480940 bfba498c1f30e620 bfde334046ca9d00 bff42cf5169dfea0 bfde7e8bfc048940 3ff011fbf7cd3c20 3febbff1f02f4c44 3fd1df22e7326ce8 3ff04a14fc99f838 3fd35811cd3c6368 bfdc82f9d1e0fe20 bfee8a31fb58efd4 bfc40de168eb7be0 3fda05e03390a248 bff02f2cde78d02a 3ffb13fb930babba 3ff71c4e2798ec38 bfb8265023b4c240 3ff89e62d8887242 3fe1a6007af54dd4 3fcee3bb73a410d0 bff77a01a6e3f10c bffcf7ac32fb4156 bfbda9a614e486e0 3ff528b27ecb1456 bfcbcc5464794a20 3fdb4b80d168b930 3ff6d72219c9727a bfd02efce702f568 bffb093ab57fed1a 3fd921d50572af58 3ff4be2ea21cc52a 3fa1a127c2b0e240 3ff789b2618bcc7c bfb60edf1a759ea0 bffe495a2587d61e bfe39946201e0874 bff1e464651740da bfd32a6765cda990 3fe5a65b9f4702fc bfc179368c634b10 bff62c6b34ed1746 3ff59adb2ec3a49c 3ff253aae5ae2db4 bfe047f6adf8dfc8 3ffa81c0efa8daa6 bfddae04aeb87ae0 bfa08567ecb4b200 bf426e828fccc000 bfef7d7d23aeaf18 3feb61099ce730d0 3f9cffb37c2a6e80 3ff02d02040469be bff7387cecb464bc 3ff553fbdd5c257e 3ff099ad4129eca6 3ffdb047f810ddda 3ff4a905a2b9c6be\012out complex128 60 : bff0000000000000 8000000000000000 4000000000000000 bff0000000000000 3ff0000000000000 8000000000000000 bff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000 bff0000000000000 3ff0000000000000 8000000000000000 0000000000000000 8000000000000000 c000000000000000 c000000000000000 bff0000000000000 3ff0000000000000 bff0000000000000 4000000000000000 3ff0000000000000 8000000000000000 3ff0000000000000 8000000000000000 c000000000000000 4000000000000000 8000000000000000 bff0000000000000 bff0000000000000 0000000000000000 bff0000000000000 8000000000000000 0000000000000000 bff0000000000000 4000000000000000 c000000000000000 0000000000000000 8000000000000000 c000000000000000 c000000000000000 c000000000000000 8000000000000000 c000000000000000 c000000000000000 3ff0000000000000 c000000000000000 8000000000000000 8000000000000000 0000000000000000 bff0000000000000 3ff0000000000000 3ff0000000000000 bff0000000000000 c000000000000000 8000000000000000 0000000000000000 8000000000000000 8000000000000000 bff0000000000000 bff0000000000000 bff0000000000000 8000000000000000 8000000000000000 8000000000000000 bff0000000000000 8000000000000000 3ff0000000000000 3ff0000000000000 0000000000000000 3ff0000000000000 0000000000000000 8000000000000000 bff0000000000000 8000000000000000 0000000000000000 bff0000000000000 4000000000000000 3ff0000000000000 8000000000000000 4000000000000000 3ff0000000000000 0000000000000000 bff0000000000000 c000000000000000 8000000000000000 3ff0000000000000 8000000000000000 0000000000000000 3ff0000000000000 8000000000000000 c000000000000000 0000000000000000 3ff0000000000000 0000000000000000 3ff0000000000000 8000000000000000 c000000000000000 bff0000000000000 bff0000000000000 8000000000000000 3ff0000000000000 8000000000000000 bff0000000000000 3ff0000000000000 3ff0000000000000 bff0000000000000 4000000000000000 8000000000000000 8000000000000000 8000000000000000 bff0000000000000 3ff0000000000000 0000000000000000 3ff0000000000000 bff0000000000000 3ff0000000000000 3ff0000000000000 4000000000000000 3ff0000000000000\012case complex128/edges\012tol 0\012in x complex128 49 : 0000000000000000 0000000000000000 0000000000000000 8000000000000000 0000000000000000 3ff0000000000000 0000000000000000 bff8000000000000 0000000000000000 7ff0000000000000 0000000000000000 fff0000000000000 0000000000000000 7ff8000000000000 8000000000000000 0000000000000000 8000000000000000 8000000000000000 8000000000000000 3ff0000000000000 8000000000000000 bff8000000000000 8000000000000000 7ff0000000000000 8000000000000000 fff0000000000000 8000000000000000 7ff8000000000000 3ff0000000000000 0000000000000000 3ff0000000000000 8000000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000 bff8000000000000 3ff0000000000000 7ff0000000000000 3ff0000000000000 fff0000000000000 3ff0000000000000 7ff8000000000000 bff8000000000000 0000000000000000 bff8000000000000 8000000000000000 bff8000000000000 3ff0000000000000 bff8000000000000 bff8000000000000 bff8000000000000 7ff0000000000000 bff8000000000000 fff0000000000000 bff8000000000000 7ff8000000000000 7ff0000000000000 0000000000000000 7ff0000000000000 8000000000000000 7ff0000000000000 3ff0000000000000 7ff0000000000000 bff8000000000000 7ff0000000000000 7ff0000000000000 7ff0000000000000 fff0000000000000 7ff0000000000000 7ff8000000000000 fff0000000000000 0000000000000000 fff0000000000000 8000000000000000 fff0000000000000 3ff0000000000000 fff0000000000000 bff8000000000000 fff0000000000000 7ff0000000000000 fff0000000000000 fff0000000000000 fff0000000000000 7ff8000000000000 7ff8000000000000 0000000000000000 7ff8000000000000 8000000000000000 7ff8000000000000 3ff0000000000000 7ff8000000000000 bff8000000000000 7ff8000000000000 7ff0000000000000 7ff8000000000000 fff0000000000000 7ff8000000000000 7ff8000000000000\012out complex128 49 : 0000000000000000 0000000000000000 0000000000000000 8000000000000000 0000000000000000 3ff0000000000000 0000000000000000 c000000000000000 0000000000000000 7ff0000000000000 0000000000000000 fff0000000000000 0000000000000000 7ff8000000000000 8000000000000000 0000000000000000 8000000000000000 8000000000000000 8000000000000000 3ff0000000000000 8000000000000000 c000000000000000 8000000000000000 7ff0000000000000 8000000000000000 fff0000000000000 8000000000000000 7ff8000000000000 3ff0000000000000 0000000000000000 3ff0000000000000 8000000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000 c000000000000000 3ff0000000000000 7ff0000000000000 3ff0000000000000 fff0000000000000 3ff0000000000000 7ff8000000000000 c000000000000000 0000000000000000 c000000000000000 8000000000000000 c000000000000000 3ff0000000000000 c000000000000000 c000000000000000 c000000000000000 7ff0000000000000 c000000000000000 fff0000000000000 c000000000000000 7ff8000000000000 7ff0000000000000 0000000000000000 7ff0000000000000 8000000000000000 7ff0000000000000 3ff0000000000000 7ff0000000000000 c000000000000000 7ff0000000000000 7ff0000000000000 7ff0000000000000 fff0000000000000 7ff0000000000000 7ff8000000000000 fff0000000000000 0000000000000000 fff0000000000000 8000000000000000 fff0000000000000 3ff0000000000000 fff0000000000000 c000000000000000 fff0000000000000 7ff0000000000000 fff0000000000000 fff0000000000000 fff0000000000000 7ff8000000000000 7ff8000000000000 0000000000000000 7ff8000000000000 8000000000000000 7ff8000000000000 3ff0000000000000 7ff8000000000000 c000000000000000 7ff8000000000000 7ff0000000000000 7ff8000000000000 fff0000000000000 7ff8000000000000 7ff8000000000000\012case complex64/random\012tol 0\012in x complex64 60 : 3d19ac3c be75d33b 3f6c2081 3f8e7315 3ffb6cde bf949f05 bf4ada28 bfd14aa4 bfd110a1 bdd20428 3e5a6dfd 3fba1cf9 bf08a490 bf95145e 3f396b62 bfc2ed29 bf7056b8 bfa81c71 be969f3e bfe2c33c bfd23eb1 bfa924c3 3d992ba8 3ff842f9 3fb91c04 3ed209f6 3fbcd55a bf1599aa bf572f45 bfc16dd0 beabd75e bf87c7e7 bfa147ab 3eaea58d bf0cc8b9 3f809353 3fb49378 bfc0ad29 bf85b46e bf11cef4 bf90ac9b bec46618 bf8b62f4 be867fa5 3d14681a bf0c604b bfcbae76 3dbbec14 bfa540a0 3f8d3fef bf5ccf4b be95e710 bfa107a3 bf84ca09 3f245ea3 3f548289 bff7f5d9 bf961578 3fac724b 3eb2c056 be892829 3f174870 3fb52869 bfcf71fe bf83379a 3f7cbe8c 3eec9f48 3fffaf3c 3f2f3049 3fa1cc58 bf84cf67 beb44eef bfde2e3a 3fb9d66e bf98cb21 3f5344f6 3ea27cbc be8741ea bfe29fea 3ff38620 bef46220 bf81d9d0 bf9da53c 3f97bb4e bf828e39 bfdcd714 3f2acf7e bf6c23e3 bf9f5b4a bc285827 bfed4c7c bf1b72b1 bf4bfd0e be87a01c bf27d684 3df2db30 bf90f149 be37b0b5 3f9f9ee3 bf75dabc be928f90 bf30f561 3fe7b082 3fb898b9 bfdec6b8 bfaa5cf9 3fe60ac9 bfb49e50 3ff1032e 3f3955cc 3f5dcfd2 bf214e33 3facee70 3f0c0d4e 3ecbc351 3faa2138 3e7007f1 3ff5ca7c bf18d592 bfedb9e5\012out complex64 60 : 00000000 80000000 3f800000 3f800000 40000000 bf800000 bf800000 c0000000 c0000000 80000000 00000000 3f800000 bf800000 bf800000 3f800000 c0000000 bf800000 bf800000 80000000 c0000000 c0000000 bf800000 00000000 40000000 3f800000 00000000 3f800000 bf800000 bf800000 c0000000 80000000 bf800000 bf800000 00000000 bf800000 3f800000 3f800000 c0000000 bf800000 bf800000 bf800000 80000000 bf800000 80000000 00000000 bf800000 c0000000 00000000 bf800000 3f800000 bf800000 80000000 bf800000 bf800000 3f800000 3f800000 c0000000 bf800000 3f800000 00000000 80000000 3f800000 3f800000 c0000000 bf800000 3f800000 00000000 40000000 3f800000 3f800000 bf800000 80000000 c0000000 3f800000 bf800000 3f800000 00000000 80000000 c0000000 40000000 80000000 bf800000 bf800000 3f800000 bf800000 c0000000 3f800000 bf800000 bf800000 80000000 c0000000 bf800000 bf800000 80000000 bf800000 00000000 bf800000 80000000 3f800000 bf800000 80000000 bf800000 40000000 3f800000 c0000000 bf800000 40000000 bf800000 40000000 3f800000 3f800000 bf800000 3f800000 3f800000 00000000 3f800000 00000000 40000000 bf800000 c0000000\012case complex64/edges\012tol 0\012in x complex64 49 : 00000000 00000000 00000000 80000000 00000000 3f800000 00000000 bfc00000 00000000 7f800000 00000000 ff800000 00000000 7fc00000 80000000 00000000 80000000 80000000 80000000 3f800000 80000000 bfc00000 80000000 7f800000 80000000 ff800000 80000000 7fc00000 3f800000 00000000 3f800000 80000000 3f800000 3f800000 3f800000 bfc00000 3f800000 7f800000 3f800000 ff800000 3f800000 7fc00000 bfc00000 00000000 bfc00000 80000000 bfc00000 3f800000 bfc00000 bfc00000 bfc00000 7f800000 bfc00000 ff800000 bfc00000 7fc00000 7f800000 00000000 7f800000 80000000 7f800000 3f800000 7f800000 bfc00000 7f800000 7f800000 7f800000 ff800000 7f800000 7fc00000 ff800000 00000000 ff800000 80000000 ff800000 3f800000 ff800000 bfc00000 ff800000 7f800000 ff800000 ff800000 ff800000 7fc00000 7fc00000 00000000 7fc00000 80000000 7fc00000 3f800000 7fc00000 bfc00000 7fc00000 7f800000 7fc00000 ff800000 7fc00000 7fc00000\012out complex64 49 : 00000000 00000000 00000000 80000000 00000000 3f800000 00000000 c0000000 00000000 7f800000 00000000 ff800000 00000000 7fc00000 80000000 00000000 80000000 80000000 80000000 3f800000 80000000 c0000000 80000000 7f800000 80000000 ff800000 80000000 7fc00000 3f800000 00000000 3f800000 80000000 3f800000 3f800000 3f800000 c0000000 3f800000 7f800000 3f800000 ff800000 3f800000 7fc00000 c0000000 00000000 c0000000 80000000 c0000000 3f800000 c0000000 c0000000 c0000000 7f800000 c0000000 ff800000 c0000000 7fc00000 7f800000 00000000 7f800000 80000000 7f800000 3f800000 7f800000 c0000000 7f800000 7f800000 7f800000 ff800000 7f800000 7fc00000 ff800000 00000000 ff800000 80000000 ff800000 3f800000 ff800000 c0000000 ff800000 7f800000 ff800000 ff800000 ff800000 7fc00000 7fc00000 00000000 7fc00000 80000000 7fc00000 3f800000 7fc00000 c0000000 7fc00000 7f800000 7fc00000 ff800000 7fc00000 7fc00000\012"}
;
string_0_sysvq0asl const roundCases_0_routwt9eb = {
  .bytes_0 = 8227365626727984894ull, .more_0 = (&strlit_0_I12127753957984499155_routwt9eb)}
;
