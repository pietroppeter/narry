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
LongString_0_sysvq0asl const strlit_0_I7103575615734550827_ordmo475o = {
  .fullLen_0 = IL64(53085), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "numpy 2.5.5\012add | 1 1 1 3 / 3 2 1 0 / 1 -1 -1 1 | 1 17 2 3 / 0 1 2 3 / 1 1 1 1 | 102 6 3 1 | 4073c33333333333\012where | 34 2 2 / 2 1 0 / 2 1 2 | 17 1 2 / 1 2 0 / 1 1 1 | 17 1 2 / 1 2 0 / 1 1 -1 | 0 1 2 | 4031d89374bc6a80\012sum 0 | 9 2 2 / 0 1 2 / 1 -1 1 | 0 2 1 | 4032a2d0e5604189\012var 1 2 | 6 9 9 / 1 2 0 / -1 1 2 | 1 0 0 | 3fe87185d4f4db0f\012sqrt | 9 2 3 17 / 3 2 1 0 / -1 1 1 1 | 1 17 51 102 | 4083367f338c1ce9\012add | 1 9 9 / 0 1 2 / 1 1 -1 | 9 1 9 / 1 0 2 / 1 1 1 | 0 9 1 | 405488b439581061\012where | 6 5 1 / 0 2 1 / 2 1 -1 | 6 2 5 / 0 1 2 / 2 2 -1 | 17 1 2 / 2 0 1 / 2 1 1 | 85 5 1 | 40622ab020c49ba6\012sum 0 3 | 1 10 9 6 / 1 0 3 2 / 2 -1 2 1 | 0 0 1 0 | 4050eb74bc6a7efa\012var 0 | 5 9 2 / 1 2 0 / 1 2 -1 | 0 0 1 | 3fdab37ac9b82ad3\012sqrt | 2 17 / 1 0 / 1 1 | 1 17 | 4036817c815c7ae2\012add | 5 5 10 2 / 3 1 0 2 / 1 -1 1 2 | 10 1 5 1 / 1 0 3 2 / 1 2 1 1 | 1 10 50 2 | 40707028f5c28f5c\012where | 1 17 2 / 1 0 2 / 1 1 2 | 9 34 1 / 1 2 0 / 2 -1 1 | 1 17 9 / 1 0 2 / 1 1 1 | 9 0 1 | 4053b9fbe76c8b44\012sum 2 | 5 9 4 / 2 0 1 / 2 -1 1 | 1 2 0 | 404666872b020c49\012var 2 | 10 5 6 2 / 0 2 3 1 / 2 2 2 1 | 15 1 0 3 | 0000000000000000\012sqrt | 17 10 2 / 0 2 1 / 1 1 2 | 10 1 2 | 405c7cf24a7f3e90\012add | 2 1 17 5 / 2 1 3 0 / -1 1 1 2 | 17 5 1 5 / 0 2 3 1 / 1 1 -1 -1 | 25 0 1 5 | 407adce147ae147a\012where | 6 2 2 / 0 1 2 / 2 -1 1 | 1 2 2 / 0 1 2 / 1 1 -1 | 1 3 2 / 1 0 2 / 1 -1 1 | 4 2 1 | 4016000000000000\012sum | 18 2 9 / 0 1 2 / 2 2 1 | 9 0 1 | 4043451eb851eb85\012var 1 | 2 1 2 / 2 0 1 / -1 -1 -1 | 1 0 0 | 3fc2cfa05143bf72\012sqrt | 2 9 1 5 / 0 1 3 2 / 2 -1 1 1 | 0 5 1 0 | 403e5839967ecf27\012add | 9 9 / 0 1 / -1 1 | 9 18 / 0 1 / 1 2 | 9 1 | 40547570a3d70a3d\012where | 3 10 9 1 / 1 0 2 3 / 2 1 1 1 | 1 10 3 9 / 1 2 3 0 / 2 1 1 1 | 9 2 1 10 / 3 2 0 1 / 2 -1 1 2 | 27 9 1 0 | 4051b1cac083126e\012sum | 9 2 / 1 0 / 1 -1 | 1 2 | 4021c20c49ba5e35\012var 0 | 9 9 / 1 0 / -1 1 | 0 1 | 3fe852be1d907dfc\012sqrt | 5 5 17 9 / 0 1 2 3 / 1 1 1 -1 | 765 153 9 1 | 40a3fed5f9423e18\012add | 1 3 / 1 0 / 1 1 | 1 1 / 1 0 / 1 1 | 1 0 | 3ff8f1a9fbe76c8b\012where | 3 3 2 / 0 1 2 / 1 1 1 | 3 4 3 / 0 2 1 / 1 1 2 | 3 4 1 / 0 2 1 / 1 -1 2 | 6 2 1 | 4018fae147ae147a\012sum | 6 5 / 0 1 / 2 1 | 5 1 | 401f19999999999a\012var | 9 3 6 / 0 1 2 / 1 1 2 | 9 3 1 | 0000000000000000\012sqrt | 17 2 / 1 0 / 1 1 | 1 2 | 4036817c815c7ae2\012add | 1 1 3 1 / 3 2 0 1 / 1 -1 1 1 | 9 2 2 6 / 2 3 0 1 / -1 2 1 2 | 3 1 6 0 | 404ba49ba5e353f8\012where | 17 1 / 0 1 / 1 1 | 1 18 / 0 1 / 1 2 | 17 9 / 0 1 / 1 1 | 9 1 | 40521f1a9fbe76c9\012sum 1 | 9 1 / 1 0 / 1 1 | 0 0 | 401253f7ced91688\012var 0 1 2 3 | 1 2 9 17 / 0 2 3 1 / 1 -1 1 1 | 0 0 0 0 | 3fb5dbeb9cea5ddd\012sqrt | 3 10 5 3 / 2 1 0 3 / 1 2 1 1 | 3 15 75 1 | 4062ea9f5b583294\012add | 5 17 10 9 / 0 1 2 3 / 1 1 2 1 | 1 17 9 5 / 3 1 0 2 / 1 1 1 1 | 765 45 9 1 | 40ae1710624dd2f2\012where | 17 9 17 3 / 0 3 1 2 / -1 1 1 -1 | 17 17 2 6 / 1 3 2 0 / -1 2 2 1 | 9 17 17 3 / 2 3 0 1 / 1 1 1 1 | 459 1 51 3 | 40aebf1cac083127\012sum 0 2 | 2 9 17 / 0 1 2 / 1 1 -1 | 0 1 0 | 40634a1cac083126\012var 0 | 2 5 1 / 2 1 0 / 1 1 2 | 0 1 0 | 0000000000000000\012sqrt | 9 17 4 / 0 1 2 / 1 1 2 | 34 2 1 | 406977049c57f00f\012add | 9 5 / 1 0 / 1 -1 | 9 5 / 1 0 / 1 1 | 1 5 | 40471645a1cac084\012where | 5 3 1 / 0 1 2 / -1 1 1 | 1 6 5 / 2 1 0 / 1 2 -1 | 2 1 9 / 0 1 2 / 2 1 -1 | 27 9 1 | 4053403126e978d4\012sum 0 3 | 3 2 9 1 / 1 0 2 3 / 1 -1 1 1 | 0 9 1 0 | 403b40c49ba5e353\012var | 5 4 / 1 0 / 2 1 | 1 2 | 0000000000000000\012sqrt | 3 1 / 0 1 / -1 1 | 1 0 | 3ffc37ecdf3d768a\012add | 1 17 9 / 0 1 2 / 1 -1 1 | 1 9 17 / 0 2 1 / -1 -1 1 | 0 9 1 | 40635e76c8b43958\012where | 3 2 1 / 2 0 1 / -1 1 2 | 2 1 3 / 0 2 1 / 2 -1 1 | 1 2 1 / 0 1 2 / 1 2 -1 | 0 1 0 | 3feb645a1cac0831\012sum 0 2 | 10 2 17 / 0 1 2 / 2 2 1 | 0 0 0 | 40452e5604189374\012var 1 | 3 5 17 5 / 0 3 1 2 / -1 1 1 1 | 85 0 17 1 | 40338a8700babafc\012sqrt | 9 3 1 / 1 2 0 / 1 -1 1 | 1 0 3 | 403148fbc4bb9cb8\012add | 3 34 / 1 0 / 2 1 | 17 1 / 0 1 / 1 -1 | 1 17 | 404975604189374c\012where | 1 1 3 18 / 1 2 3 0 / 1 1 2 -1 | 1 1 18 1 / 3 1 2 0 / 1 1 2 1 | 3 1 9 1 / 3 0 2 1 / 1 1 -1 1 | 0 9 1 0 | 4028e147ae147ae1\012sum 1 | 3 4 / 1 0 / 2 1 | 1 0 | 4003c8b439581062\012var 0 1 2 | 17 9 1 / 0 1 2 / 1 1 1 | 0 0 0 | 3fb604b4499c65a6\012sqrt | 1 34 5 / 2 1 0 / 1 2 -1 | 1 5 0 | 404d2d08e135c2a6\012add | 2 9 9 3 / 0 3 1 2 / 1 -1 -1 1 | 2 9 2 9 / 2 0 3 1 / -1 2 -1 1 | 243 1 27 3 | 407ebfc28f5c28f6\012where | 2 2 3 1 / 1 3 2 0 / 2 1 -1 1 | 3 1 4 3 / 3 1 0 2 / 1 1 1 2 | 3 1 1 1 / 0 3 1 2 / -1 1 1 1 | 1 0 6 3 | 4021f2b020c49ba5\012sum | 9 34 3 5 / 1 0 3 2 / 2 1 -1 1 | 15 255 1 5 | 40920e072b020c4a\012var 1 | 9 1 18 / 2 0 1 / 2 1 1 | 1 0 0 | 3fe852a80e7a509b\012sqrt | 9 6 / 0 1 / 1 2 | 3 1 | 403117906c143494\012add | 1 9 5 17 / 0 1 2 3 / 1 -1 1 1 | 2 5 1 17 / 2 0 1 3 / -1 2 -1 1 | 0 85 17 1 | 408823c28f5c28f6\012where | 9 5 17 / 1 2 0 / 1 1 1 | 5 17 9 / 0 1 2 / 1 1 -1 | 9 17 5 / 2 1 0 / 1 1 1 | 153 9 1 | 407814a3d70a3d71\012sum 0 | 1 1 / 0 1 / 1 1 | 0 0 | 0000000000000000\012var | 2 3 / 0 1 / 2 1 | 0 1 | 0000000000000000\012sqrt | 2 3 / 1 0 / -1 1 | 1 3 | 400d08d709d9b591\012add | 9 3 2 / 0 1 2 / 1 1 1 | 2 1 9 / 2 1 0 / 1 1 -1 | 6 2 1 | 404af1eb851eb851\012where | 5 2 1 5 / 0 1 2 3 / 1 2 1 1 | 9 5 5 1 / 1 0 3 2 / 1 1 -1 -1 | 5 9 1 5 / 0 1 2 3 / 1 -1 -1 1 | 45 5 0 1 | 405cda2d0e56041a\012sum 1 2 | 5 3 2 / 2 0 1 / 1 1 -1 | 1 0 0 | 402e5916872b020c\012var 1 2 | 2 9 3 / 0 1 2 / 1 1 1 | 1 0 0 | 3fc66289f2b7644e\012sqrt | 17 5 3 17 / 0 1 2 3 / -1 1 -1 -1 | 255 51 17 1 | 40a6a9555921d278\012add | 17 2 1 / 1 0 2 / -1 1 1 | 17 1 1 / 2 0 1 / -1 1 -1 | 1 2 0 | 4040fed916872b03\012where | 1 3 9 / 2 0 1 / 1 -1 1 | 1 3 9 / 2 0 1 / -1 -1 -1 | 18 1 3 / 0 1 2 / 2 -1 1 | 3 0 1 | 4023deb851eb851e\012sum | 6 2 17 / 2 0 1 / 1 2 1 | 1 34 17 | 4049c1eb851eb852\012var | 17 5 3 / 1 2 0 / 1 1 -1 | 3 1 15 | 0000000000000000\012sqrt | 5 3 9 / 0 1 2 / -1 1 1 | 27 9 1 | 4056c3853cdc109a\012add | 1 1 5 1 / 2 0 3 1 / 1 1 1 1 | 5 1 10 1 / 2 0 3 1 / 2 1 1 1 | 1 5 0 0 | 4038a83126e978d4\012where | 3 2 3 / 0 1 2 / -1 2 1 | 3 3 4 / 1 2 0 / 1 2 1 | 3 1 3 / 0 1 2 / 1 -1 1 | 6 1 2 | 402043126e978d50\012sum 1 | 2 5 5 3 / 1 3 0 2 / 1 -1 1 1 | 5 0 25 1 | 405309eb851eb852\012var 0 2 | 6 2 17 / 2 0 1 / 1 2 1 | 0 1 0 | 3fd05d2743654323\012sqrt | 5 1 4 / 2 0 1 / 2 1 1 | 1 2 0 | 40180adb6873455f\012add | 3 2 5 17 / 2 3 1 0 / 1 1 1 -1 | 3 2 1 17 / 2 3 1 0 / -1 -1 1 1 | 17 1 85 170 | 408036126e978d50\012where | 1 9 1 / 1 0 2 / -1 1 1 | 6 1 1 / 2 1 0 / -1 -1 2 | 9 5 3 / 0 1 2 / -1 -1 -1 | 15 3 1 | 404d28d4fdf3b646\012sum 0 2 | 3 2 1 / 2 0 1 / 1 1 1 | 0 1 0 | 4006000000000000\012var 0 | 9 1 / 1 0 / 1 -1 | 0 1 | 0000000000000000\012sqrt | 3 2 9 / 2 1 0 / 1 1 1 | 1 9 18 | 4041fc199b7b501a\012add | 9 2 1 / 1 2 0 / 1 1 -1 | 2 5 9 / 0 1 2 / 1 -1 -1 | 45 9 1 | 4056a072b020c49c\012where | 1 3 1 / 1 2 0 / 1 1 -1 | 5 3 1 / 1 0 2 / 1 1 1 | 5 1 3 / 2 0 1 / 1 1 1 | 1 3 0 | 401c916872b020c5\012sum 0 1 | 17 5 3 / 1 2 0 / 1 1 1 | 0 0 1 | 40600dfbe76c8b44\012var 2 | 17 9 17 / 1 0 2 / 1 1 1 | 1 9 0 | 4029a1dac85eb662\012sqrt | 3 3 1 6 / 2 0 3 1 / -1 1 2 -1 | 0 9 1 3 | 403117906c143494\012add | 9 9 9 / 1 2 0 / -1 1 -1 | 18 9 9 / 0 1 2 / 2 1 1 | 81 9 1 | 4086f9f9db22d0e5\012where | 1 5 / 0 1 / 1 1 | 5 1 / 0 1 / 1 1 | 2 5 / 0 1 / 2 1 | 5 1 | 40230189374bc6a9\012sum 1 2 | 5 9 1 3 / 3 0 1 2 / 1 1 1 1 | 1 0 0 0 | 405144cccccccccd\012var 1 2 | 5 2 17 4 / 3 0 2 1 / 2 1 1 -1 | 1 0 0 2 | 3fd5bee5efae01f5\012sqrt | 1 2 18 / 0 1 2 / 1 2 2 | 0 0 1 | 4015f3d2bc61a202\012add | 5 5 1 1 / 3 1 2 0 / 1 -1 -1 1 | 2 1 5 10 / 0 3 1 2 / 1 2 -1 1 | 25 1 0 5 | 4048fa9fbe76c8b4\012where | 2 10 / 1 0 / 2 2 | 5 1 / 0 1 / 1 1 | 10 1 / 0 1 / 2 -1 | 1 0 | 3ffbdb22d0e56042\012sum | 17 5 / 0 1 / 1 1 | 5 1 | 404585e353f7ced9\012var 1 | 3 3 2 / 0 1 2 / 1 1 -1 | 2 0 1 | 3fdd31bd70df7e09\012sqrt | 5 1 17 9 / 2 1 0 3 / 1 1 1 1 | 9 0 153 1 | 407ff67ad3b506d0\012add | 5 3 1 / 2 0 1 / 1 1 1 | 1 10 3 / 0 1 2 / 1 2 1 | 0 3 1 | 402b43126e978d4f\012where | 2 1 / 1 0 / -1 1 | 1 2 / 0 1 / 1 1 | 1 2 / 0 1 / 1 1 | 0 1 | 3feb645a1cac0831\012sum 1 | 9 1 9 / 0 1 2 / 1 -1 1 | 9 0 1 | 404488b439581063\012var 1 | 9 17 / 0 1 / 1 1 | 1 0 | 3fe8561ab8d6568c\012sqrt | 2 17 1 / 0 1 2 / 1 1 1 | 17 1 0 | 4036817c815c7ae2\012add | 2 5 4 / 0 1 2 / 2 1 2 | 2 5 2 / 2 1 0 / 2 -1 1 | 0 2 1 | 4021916872b020c4\012where | 9 5 5 1 / 0 1 2 3 / 1 1 -1 -1 | 1 5 9 1 / 2 1 0 3 / 1 1 1 -1 | 9 1 5 2 / 0 2 1 3 / 1 1 1 2 | 25 5 1 0 | 405cdf2b020c49ba\012sum 3 | 2 17 9 3 / 2 0 1 3 / 1 1 1 1 | 1 153 9 0 | 407cf6353f7ced92\012var | 9 17 / 1 0 / 1 1 | 1 17 | 0000000000000000\012sqrt | 1 2 / 0 1 / 1 1 | 0 1 | 3fed9b42a6dd155f\012add | 2 1 9 / 2 1 0 / 1 -1 2 | 3 9 17 / 1 0 2 / 1 1 -1 | 17 153 1 | 407d13604189374c\012where | 2 1 2 1 / 0 1 2 3 / 1 -1 1 1 | 2 2 4 1 / 0 1 2 3 / -1 2 2 1 | 1 2 2 1 / 1 3 2 0 / 1 1 1 1 | 2 0 1 0 | 3ff30e5604189374\012sum 0 | 2 17 17 / 1 0 2 / -1 1 1 | 0 17 1 | 40723f74bc6a7efa\012var 0 1 | 10 17 10 5 / 0 1 2 3 / 2 1 2 -1 | 0 0 5 1 | 4000f14ab33d37c5\012sqrt | 9 9 1 / 0 1 2 / -1 1 1 | 9 1 0 | 404b193218403368\012add | 6 5 / 0 1 / 2 -1 | 1 2 / 0 1 / 1 2 | 5 1 | 401f19999999999b\012where | 1 5 / 0 1 / -1 1 | 5 2 / 1 0 / 2 -1 | 1 10 / 0 1 / -1 2 | 0 1 | 3fffc28f5c28f5c2\012sum 0 1 | 9 17 3 / 1 0 2 / 1 1 1 | 0 0 1 | 406cf0ed916872b0\012var 0 2 3 | 3 5 1 17 / 3 2 0 1 / 1 1 -1 1 | 0 0 0 0 | 3fb5c103cfb9c523\012sqrt | 17 5 1 2 / 0 2 3 1 / 1 1 1 -1 | 10 0 1 2 | 405c9a81da46d348\012add | 10 9 1 9 / 1 2 0 3 / 1 1 2 1 | 1 4 5 1 / 0 1 2 3 / 1 2 1 1 | 9 405 81 1 | 4087ff72b020c49c\012where | 9 17 2 3 / 2 1 0 3 / 1 1 1 1 | 2 1 2 3 / 0 1 2 3 / -1 1 2 1 | 1 1 3 9 / 1 0 3 2 / -1 1 1 1 | 3 6 102 1 | 407de6e147ae147b\012sum 1 2 3 | 5 5 17 4 / 0 1 3 2 / 1 1 2 -1 | 1 0 0 0 | 407ac37ced916874\012var | 5 1 / 0 1 / 1 1 | 1 0 | 0000000000000000\012sqrt | 4 5 5 / 0 1 2 / 2 1 -1 | 25 5 1 | 4040dfc43a16f05f\012add | 17 4 2 / 2 0 1 / 2 1 2 | 34 1 1 / 1 0 2 / -1 2 1 | 0 2 1 | 404043f7ced91688\012where | 1 10 / 1 0 / 2 1 | 1 5 / 0 1 / 1 1 | 5 5 / 1 0 / 1 1 | 1 5 | 40291604189374bd\012sum 0 1 | 5 3 / 1 0 / 1 1 | 0 0 | 401c916872b020c5\012var 2 | 2 4 3 3 / 2 1 0 3 / 1 2 1 -1 | 3 9 0 1 | 3ff2730fcf80dc34\012sqrt | 4 2 6 / 2 0 1 / 2 2 2 | 1 3 0 | 40097af5f91d8b76\012add | 9 5 / 1 0 / 1 1 | 1 2 / 1 0 / 2 1 | 1 5 | 40371645a1cac083\012where | 2 3 2 / 2 1 0 / 2 -1 2 | 3 2 2 / 1 0 2 / -1 -1 2 | 2 6 1 / 0 1 2 / 1 2 1 | 3 1 0 | 3ff76c8b43958106\012sum 0 2 | 3 5 2 / 0 1 2 / -1 1 2 | 0 1 0 | 401ce24dd2f1a9fc\012var 0 1 | 1 5 2 / 1 0 2 / 1 1 1 | 0 0 1 | 3fc4af75f9d746fa\012sqrt | 3 10 9 / 1 0 2 / 2 1 1 | 9 45 1 | 40566e46e6125e4e\012add | 34 34 17 / 0 1 2 / 2 2 1 | 17 2 17 / 2 1 0 / 1 2 1 | 289 17 1 | 40b3376872b020c4\012where | 9 1 1 1 / 1 2 3 0 / -1 1 1 -1 | 9 1 1 1 / 1 2 3 0 / 1 -1 1 1 | 1 9 1 1 / 3 0 2 1 / 1 1 1 1 | 0 0 0 1 | 401253f7ced91688\012sum 0 1 | 2 9 2 / 0 2 1 / 1 1 1 | 0 0 1 | 4032a2d0e560418a\012var 0 1 2 | 5 2 2 / 2 0 1 / -1 1 2 | 0 0 0 | 3fb506674d412666\012sqrt | 4 1 / 1 0 / 1 2 | 0 1 | 3fead497179dd7b6\012add | 1 17 1 / 1 2 0 / 1 1 1 | 1 1 9 / 0 1 2 / 1 -1 1 | 9 0 1 | 40633f126e978d50\012where | 2 6 5 / 2 1 0 / -1 2 1 | 5 6 1 / 0 1 2 / 1 2 1 | 1 2 1 / 1 0 2 / 2 1 1 | 3 1 15 | 401a916872b020c5\012sum | 2 9 17 / 1 0 2 / 1 2 1 | 17 0 1 | 40535e76c8b43958\012var 0 2 | 3 9 6 / 0 2 1 / 1 2 1 | 0 1 0 | 3fd06d87694a281f\012sqrt | 3 3 / 1 0 / 1 -1 | 1 3 | 40172e44d7f44253\012add | 5 2 1 34 / 3 1 2 0 / 2 2 1 -1 | 5 2 2 17 / 3 2 1 0 / 1 2 1 1 | 1 0 17 34 | 4064df3b645a1cac\012where | 1 5 / 0 1 / -1 1 | 5 10 / 0 1 / 1 2 | 5 5 / 0 1 / 1 1 | 5 1 | 4026a1cac083126f\012sum 0 1 | 3 6 / 0 1 / -1 2 | 0 0 | 401079db22d0e560\012var 1 2 | 17 17 1 / 1 2 0 / 1 -1 1 | 1 0 0 | 3ff6e59aaa0a84cd\012sqrt | 9 17 / 0 1 / 1 1 | 17 1 | 4059a2c6dde24ebc\012add | 17 9 2 / 2 0 1 / 2 1 -1 | 1 9 4 / 2 0 1 / 2 1 1 | 1 18 2 | 4072c024dd2f1aa0\012where | 2 6 1 / 1 2 0 / 2 1 -1 | 3 2 1 / 0 1 2 / 1 2 1 | 2 3 3 / 1 2 0 / -1 1 1 | 3 1 9 | 40259eb851eb851e\012sum 0 | 3 10 / 1 0 / 2 1 | 0 1 | 401ce24dd2f1a9fc\012var 0 1 | 34 1 1 / 0 1 2 / 2 1 1 | 0 0 0 | 3fb6917f6c1e3dba\012sqrt | 5 2 / 1 0 / -1 1 | 1 2 | 401a621bd1d2ab2e\012add | 1 1 1 / 1 2 0 / 1 1 -1 | 1 1 2 / 0 2 1 / 1 2 1 | 0 0 0 | 0000000000000000\012where | 1 2 2 1 / 0 2 1 3 / -1 -1 1 1 | 9 1 4 4 / 0 2 1 3 / 1 2 -1 2 | 2 4 2 1 / 3 0 2 1 / 1 1 1 2 | 8 4 1 2 | 4041789374bc6a7f\012sum 2 | 17 17 9 / 1 0 2 / 1 -1 1 | 1 17 0 | 40947d4395810624\012var 1 2 | 34 3 18 / 1 0 2 / 1 2 2 | 1 0 0 | 3fd0589fd1f1ba38\012sqrt | 3 9 9 / 1 0 2 / 1 1 -1 | 9 81 1 | 40645371d3157858\012add | 2 9 3 1 / 2 0 1 3 / 1 2 1 1 | 9 9 1 3 / 3 1 0 2 / 1 -1 -1 -1 | 1 3 27 0 | 406dd28f5c28f5c2\012where | 3 4 9 / 0 2 1 / 1 -1 2 | 18 3 1 / 1 0 2 / -1 2 1 | 2 9 3 / 2 1 0 / 1 1 1 | 18 1 9 | 4039ba1cac083127\012sum | 5 34 2 / 1 2 0 / 2 1 1 | 2 1 34 | 40558b4395810624\012var 1 | 5 34 9 / 1 0 2 / 2 1 1 | 9 0 1 | 4028ec2245244c66\012sqrt | 2 3 3 4 / 2 0 3 1 / 1 1 2 -1 | 2 18 1 6 | 4037e732cb531c4c\012add | 17 17 1 9 / 1 0 2 3 / 1 -1 1 1 | 9 34 9 17 / 3 1 0 2 / 1 2 1 -1 | 9 153 2601 1 | 40d70b9189374bc6\012where | 1 1 3 / 2 1 0 / 1 -1 1 | 1 3 1 / 1 2 0 / 1 1 1 | 1 17 1 / 0 2 1 / 1 1 1 | 17 0 1 | 40417a5e353f7cee\012sum | 4 2 / 1 0 / 1 2 | 1 2 | 3ff7f3b645a1cac1\012var 2 | 5 3 1 4 / 0 2 3 1 / 1 1 2 1 | 3 0 0 1 | 3fe80dfdef8487ba\012sqrt | 34 10 / 0 1 / 2 2 | 5 1 | 404d924025c9184c\012add | 1 5 1 / 1 2 0 / 1 -1 -1 | 1 5 10 / 2 1 0 / 2 1 1 | 1 5 0 | 4038a83126e978d4\012where | 10 2 10 5 / 1 2 3 0 / 1 2 1 2 | 2 5 5 5 / 0 3 1 2 / 1 1 1 1 | 5 2 5 5 / 1 2 0 3 / 1 1 1 1 | 125 25 5 1 | 405be178d4fdf3b7\012sum 0 1 | 1 5 / 1 0 / -1 1 | 0 0 | 40040c49ba5e353f\012var | 1 5 10 / 1 0 2 / 1 1 2 | 5 0 1 | 0000000000000000\012sqrt | 9 2 17 / 0 1 2 / 1 -1 -1 | 34 17 1 | 4069935762ceb088\012add | 2 2 9 / 2 0 1 / 1 2 1 | 2 1 9 / 1 2 0 / 1 -1 1 | 9 1 81 | 4063fa4dd2f1a9fb\012where | 1 2 1 / 1 0 2 / 1 1 1 | 4 34 2 / 0 2 1 / 2 2 2 | 1 17 2 / 2 0 1 / -1 1 -1 | 17 0 1 | 4032451eb851eb85\012sum 0 2 | 1 6 9 / 0 1 2 / 1 2 1 | 0 1 0 | 402a170a3d70a3d8\012var | 2 2 3 9 / 0 1 2 3 / 1 1 1 1 | 54 27 9 1 | 0000000000000000\012sqrt | 5 17 / 0 1 / 1 -1 | 17 1 | 404c7b7a9c6204ce\012add | 1 2 1 / 1 0 2 / -1 1 -1 | 17 2 3 / 1 2 0 / 1 1 -1 | 3 1 6 | 4058033333333333\012where | 3 2 / 1 0 / -1 1 | 2 1 / 0 1 / -1 1 | 3 1 / 1 0 / -1 1 | 1 2 | 4008f1a9fbe76c8b\012sum 0 | 9 5 9 / 1 2 0 / 1 -1 1 | 0 1 9 | 4069915810624dd3\012var 1 | 3 17 3 / 1 2 0 / 1 1 1 | 1 0 17 | 40062709beadc6a8\012sqrt | 1 3 2 / 0 1 2 / 1 1 1 | 0 2 1 | 400d08d709d9b591\012add | 34 3 / 0 1 / 2 1 | 2 17 / 1 0 / 1 2 | 3 1 | 4048d1cac083126f\012where | 9 17 17 / 2 1 0 / 1 1 1 | 17 17 9 / 0 1 2 / 1 1 1 | 17 17 9 / 0 1 2 / 1 -1 -1 | 153 9 1 | 4094783333333334\012sum | 2 17 17 / 0 1 2 / 1 -1 1 | 289 17 1 | 40723f74bc6a7efa\012var 2 | 2 9 1 / 0 1 2 / -1 1 1 | 9 1 0 | 0000000000000000\012sqrt | 2 4 2 / 0 1 2 / 1 2 1 | 4 2 1 | 401159f430f6b4ca\012add | 2 17 / 0 1 / 1 1 | 1 17 / 0 1 / 1 -1 | 17 1 | 4040fed916872b02\012where | 6 3 2 / 1 2 0 / -1 1 2 | 3 3 2 / 1 2 0 / 1 1 1 | 2 2 1 / 0 1 2 / 2 1 -1 | 2 1 6 | 401d8f5c28f5c290\012sum 0 | 18 17 3 / 1 0 2 / 1 2 -1 | 0 3 1 | 406ce0189374bc6a\012var 0 | 3 3 / 1 0 / 1 1 | 0 1 | 3fd2c816b45f8f0c\012sqrt | 5 9 3 2 / 0 1 2 3 / 1 1 1 2 | 27 3 1 0 | 40566c93b68e46ee\012add | 4 4 2 / 0 1 2 / 2 2 -1 | 2 2 2 / 0 1 2 / 1 1 -1 | 4 2 1 | 40202d916872b020\012where | 9 1 / 1 0 / 1 1 | 9 17 / 1 0 / 1 1 | 1 1 / 0 1 / -1 1 | 1 17 | 404600c49ba5e354\012sum | 17 9 17 / 0 2 1 / 1 -1 1 | 153 1 17 | 40947d4395810625\012var 1 2 | 5 17 1 17 / 0 1 2 3 / 1 1 1 1 | 17 0 0 1 | 401cad32d186c32b\012sqrt | 4 1 1 / 0 1 2 / 2 -1 1 | 1 0 0 | 3fead497179dd7b6\012add | 1 5 18 17 / 2 0 3 1 / 2 -1 1 -1 | 2 4 1 17 / 0 1 3 2 / 2 2 1 1 | 17 765 1 153 | 409828f9db22d0e6\012where | 2 6 34 / 2 1 0 / 2 2 2 | 2 3 17 / 2 0 1 / 1 2 -1 | 17 3 3 / 0 2 1 / 1 1 1 | 9 1 3 | 40532916872b020c\012sum 1 2 | 10 3 5 1 / 3 0 2 1 / 1 2 1 1 | 0 0 0 1 | 4043b126e978d4fe\012var 1 | 34 3 / 0 1 / 2 1 | 1 0 | 3ff20e925e0c3cae\012sqrt | 1 2 3 / 2 1 0 / -1 2 -1 | 1 0 0 | 3ffc37ecdf3d768a\012add | 5 3 1 / 1 0 2 / 1 -1 -1 | 5 2 6 / 2 0 1 / 2 1 2 | 1 3 0 | 402c21cac083126e\012where | 1 34 9 17 / 0 1 2 3 / 1 2 1 -1 | 17 18 1 1 / 3 0 1 2 / 1 1 2 -1 | 1 17 1 17 / 2 1 0 3 / 1 1 -1 1 | 0 153 17 1 | 40947a5c28f5c290\012sum 0 | 3 3 5 / 2 0 1 / 1 -1 1 | 0 3 1 | 40371645a1cac083\012var 0 2 | 34 18 17 / 0 1 2 / 2 2 1 | 0 1 0 | 3fe86959a132aecb\012sqrt | 3 5 6 5 / 0 2 3 1 / -1 2 -1 1 | 75 5 1 15 | 4062f350f7d998ca\012add | 3 3 1 / 0 1 2 / 1 1 1 | 3 5 1 / 0 2 1 / 1 1 1 | 15 5 1 | 40462b020c49ba5e\012where | 10 1 / 1 0 / 1 2 | 1 1 / 1 0 / -1 -1 | 1 5 / 0 1 / -1 -1 | 0 1 | 3fff4bc6a7ef9db2\012sum 0 1 | 5 9 3 / 2 1 0 / -1 -1 -1 | 0 0 1 | 405144cccccccccd\012var 1 | 9 1 2 / 0 1 2 / 1 -1 -1 | 2 0 1 | 0000000000000000\012sqrt | 4 1 1 34 / 3 0 2 1 / 2 2 1 1 | 1 17 0 0 | 4035fdc647dd331a\012add | 4 1 6 / 1 2 0 / -1 2 2 | 2 3 2 / 2 1 0 / 2 -1 1 | 0 1 3 | 4014e04189374bc7\012where | 1 5 1 9 / 0 3 1 2 / -1 1 1 1 | 1 5 1 9 / 3 0 1 2 / 1 1 -1 -1 | 9 2 9 1 / 0 2 1 3 / 1 1 2 1 | 9 1 81 0 | 40696eb851eb851e\012sum 1 2 | 9 3 4 / 0 1 2 / -1 1 2 | 1 0 0 | 403b4353f7ced916\012var 0 2 | 2 9 3 / 2 0 1 / -1 1 1 | 0 1 0 | 3fc66289f2b7644d\012sqrt | 2 34 17 / 0 1 2 / 1 2 1 | 289 17 1 | 407848dd0fbdcae2\012add | 1 17 2 / 0 1 2 / 1 1 2 | 2 1 17 / 0 2 1 / 2 1 1 | 0 1 0 | 4030472b020c49bb\012where | 9 3 2 2 / 2 1 0 3 / 2 1 1 2 | 2 1 9 1 / 0 1 2 3 / 2 1 1 1 | 1 3 9 2 / 0 1 2 3 / 1 1 1 2 | 0 9 1 0 | 402a147ae147ae14\012sum 2 | 2 10 5 / 1 0 2 / 2 1 -1 | 1 5 0 | 403ae5a1cac08313\012var 1 2 | 17 1 4 2 / 0 2 1 3 / -1 2 1 -1 | 2 0 0 1 | 4000caa5c5f7c676\012sqrt | 5 4 / 0 1 / 1 2 | 2 1 | 40180adb6873455f\012add | 6 1 / 0 1 / 2 -1 | 1 1 / 0 1 / 1 1 | 1 0 | 3ff199999999999a\012where | 17 17 / 0 1 / 1 1 | 17 34 / 1 0 / 2 1 | 34 17 / 0 1 / 2 1 | 17 1 | 40620d4fdf3b645a\012sum 0 | 5 3 10 / 0 1 2 / 1 1 2 | 0 5 1 | 4042e16872b020c6\012var 0 | 3 9 17 1 / 1 2 0 3 / -1 1 -1 1 | 0 1 17 0 | 4010eecee314f32c\012sqrt | 1 9 2 / 0 2 1 / 1 -1 1 | 0 1 2 | 40275c291b92625e\012add | 17 1 1 / 2 1 0 / 1 1 1 | 10 1 17 / 1 0 2 / 1 2 -1 | 0 17 1 | 4054c428f5c28f5b\012where | 5 9 3 / 1 2 0 / -1 -1 -1 | 1 9 5 / 1 0 2 / 1 1 1 | 2 3 9 / 2 1 0 / -1 1 2 | 15 1 3 | 4051376c8b439582\012sum | 10 5 17 / 0 1 2 / 2 1 1 | 85 17 1 | 406abd70a3d70a3e\012var 1 | 17 1 / 0 1 / 1 1 | 1 0 | 0000000000000000\012sqrt | 2 9 3 / 0 1 2 / 1 1 1 | 27 3 1 | 4041fc199b7b501a\012add | 5 3 1 5 / 0 3 1 2 / -1 1 1 1 | 3 10 3 10 / 1 3 0 2 / 2 2 1 1 | 45 1 15 5 | 406cf083126e978d\012where | 5 5 9 / 1 2 0 / 1 1 -1 | 9 5 5 / 1 0 2 / 1 1 1 | 5 9 5 / 0 1 2 / -1 1 -1 | 45 5 1 | 405cd8b439581062\012sum | 1 1 3 1 / 0 1 2 3 / -1 -1 1 -1 | 0 0 1 0 | 3ff8f1a9fbe76c8b\012var 0 2 | 9 2 5 / 2 0 1 / 1 -1 1 | 0 1 0 | 3fe6c0bb7185a94c\012sqrt | 6 5 / 0 1 / 2 1 | 5 1 | 4023f906179b81f6\012add | 2 5 1 / 1 2 0 / 1 1 2 | 5 1 34 / 0 2 1 / -1 2 1 | 17 1 0 | 405553a5e353f7cf\012where | 1 1 1 / 0 2 1 / 1 1 1 | 1 1 1 / 2 0 1 / -1 1 -1 | 17 1 1 / 0 1 2 / -1 1 -1 | 1 0 0 | 4020e7ef9db22d0e\012sum | 2 10 / 0 1 / 1 2 | 5 1 | 4011916872b020c4\012var | 18 1 1 / 0 1 2 / 2 1 1 | 1 0 0 | 0000000000000000\012sqrt | 4 3 2 / 0 1 2 / 2 1 1 | 6 2 1 | 401dbe9d2e0eef84\012add | 1 10 9 1 / 0 1 2 3 / -1 2 1 1 | 9 10 2 2 / 0 1 2 3 / 1 2 2 1 | 90 18 2 1 | 40895dc083126e98\012where | 3 1 34 9 / 2 3 0 1 / 2 1 -1 -1 | 17 1 3 1 / 0 1 2 3 / 1 -1 1 -1 | 1 1 3 2 / 3 0 2 1 / 2 1 1 1 | 27 1 9 0 | 4068fa5e353f7cee\012sum 1 | 17 17 / 0 1 / 1 1 | 1 0 | 40623b1a9fbe76c9\012var 0 1 | 34 2 5 / 1 0 2 / -1 2 -1 | 0 0 1 | 3fd3eb38badf372b\012sqrt | 17 6 2 1 / 3 1 0 2 / 1 2 1 1 | 0 2 6 1 | 40512d60dc2c69ec\012add | 2 1 / 0 1 / 1 1 | 9 1 / 1 0 / -1 1 | 9 1 | 4030de353f7ced91\012where | 17 9 1 1 / 1 3 2 0 / 1 1 -1 1 | 2 1 10 9 / 3 2 0 1 / 1 2 1 -1 | 10 2 9 17 / 2 0 1 3 / 1 2 1 1 | 17 306 153 1 | 4087e0f1a9fbe76d\012sum 2 | 5 17 2 / 0 1 2 / 1 1 2 | 17 1 0 | 40455a3d70a3d70a\012var | 1 3 2 / 0 1 2 / -1 -1 1 | 0 2 1 | 0000000000000000\012sqrt | 4 10 / 1 0 / 2 2 | 1 5 | 4018bca6f9864df4\012add | 1 2 2 1 / 0 1 2 3 / -1 1 2 1 | 4 1 1 4 / 0 3 2 1 / 2 2 1 1 | 2 1 0 0 | 400b20c49ba5e354\012where | 1 2 17 / 1 2 0 / 2 1 1 | 17 1 2 / 1 0 2 / 1 1 2 | 17 2 2 / 0 1 2 / 1 2 2 | 17 1 0 | 4061b5a9fbe76c8b\012sum 2 | 6 2 17 / 0 1 2 / 2 -1 1 | 2 1 0 | 4049c1eb851eb852\012var 2 | 3 3 3 / 1 2 0 / 1 1 1 | 3 1 0 | 3fe5e95e44a08a96\012sqrt | 9 10 2 17 / 0 2 1 3 / -1 2 2 1 | 85 0 17 1 | 407ff4f47c3567e6\012add | 5 2 / 1 0 / -1 -1 | 5 2 / 1 0 / 1 1 | 1 2 | 4024e45a1cac0831\012where | 4 2 1 / 1 2 0 / 1 1 2 | 2 2 1 / 1 2 0 / -1 1 1 | 2 1 2 / 2 1 0 / -1 1 1 | 1 0 2 | 4000df3b645a1cac\012sum 1 | 1 1 1 / 2 1 0 / 1 1 -1 | 0 0 0 | 0000000000000000\012var 0 1 | 5 3 3 / 2 0 1 / 1 1 1 | 0 0 1 | 3fcff349f73b651a\012sqrt | 2 5 3 / 1 2 0 / 1 1 2 | 3 1 0 | 4022d2578253999d\012add | 1 5 / 1 0 / 1 1 | 3 5 / 1 0 / -1 -1 | 1 5 | 402d51eb851eb853\012where | 1 9 2 1 / 0 2 3 1 / 1 2 1 -1 | 4 18 9 1 / 2 0 3 1 / 1 2 1 2 | 1 18 9 2 / 1 0 3 2 / 2 -1 2 1 | 9 81 0 1 | 4054a83126e978d4\012sum | 17 5 5 / 2 0 1 / -1 1 1 | 1 25 5 | 406ad26666666666\012var 0 | 9 18 / 1 0 / 2 1 | 0 1 | 3fe7dfb9bd2add48\012sqrt | 2 2 3 5 / 1 2 3 0 / 2 1 1 2 | 0 5 1 0 | 4022d2578253999d\012add | 17 1 5 17 / 0 1 2 3 / 1 -1 1 1 | 17 1 1 1 / 1 2 3 0 / -1 1 1 1 | 85 0 17 1 | 409699b22d0e5604\012where | 2 1 17 / 0 1 2 / 2 -1 1 | 6 17 1 / 0 2 1 / 2 1 1 | 1 1 17 / 0 1 2 / 1 1 1 | 17 0 1 | 40351eb851eb851f\012sum 2 | 2 1 3 / 2 0 1 / 1 2 1 | 1 0 0 | 3ff8f1a9fbe76c8b\012var 1 | 2 5 3 / 0 1 2 / -1 1 -1 | 3 0 1 | 3fdd56eccbc5bbb6\012sqrt | 2 2 / 1 0 / 1 1 | 1 2 | 40040accd2c0e870\012add | 5 1 9 / 1 2 0 / 1 1 1 | 5 2 9 / 1 2 0 / 1 1 1 | 9 1 18 | 4057124dd2f1a9fd\012where | 1 1 3 / 0 1 2 / 1 1 -1 | 5 2 1 / 0 1 2 / 1 2 1 | 1 1 1 / 0 1 2 / 1 1 -1 | 3 0 1 | 400fc28f5c28f5c3\012sum 0 | 34 2 9 34 / 0 2 1 3 / 2 1 -1 2 | 0 17 153 1 | 40a47b79db22d0e6\012var | 5 9 2 / 1 2 0 / -1 1 1 | 2 1 18 | 0000000000000000\012sqrt | 5 2 / 0 1 / 1 1 | 2 1 | 401a621bd1d2ab2e\012add | 2 3 34 2 / 3 0 2 1 / -1 1 2 1 | 3 2 1 2 / 1 3 2 0 / 1 1 1 1 | 102 51 1 17 | 4069b4ac083126ea\012where | 3 1 5 10 / 1 0 2 3 / 1 1 1 2 | 5 3 10 2 / 3 1 0 2 / 2 1 1 2 | 5 5 10 3 / 0 3 1 2 / -1 1 -1 2 | 75 25 5 1 | 40662ed916872b02\012sum | 3 18 / 0 1 / 1 2 | 9 1 | 4029547ae147ae15\012var | 3 2 2 / 0 1 2 / 1 2 1 | 2 0 1 | 0000000000000000\012sqrt | 17 5 / 0 1 / 1 1 | 5 1 | 404c7b7a9c6204d0\012add | 1 9 3 5 / 0 1 2 3 / 1 1 1 -1 | 17 1 3 5 / 0 1 2 3 / 1 -1 1 1 | 135 15 5 1 | 40a2346a7ef9db23\012where | 1 3 2 17 / 3 2 0 1 / 1 -1 -1 1 | 2 2 10 3 / 0 1 2 3 / 2 1 2 1 | 1 4 10 3 / 0 1 2 3 / -1 2 2 1 | 1 255 51 17 | 406f47ef9db22d0f\012sum 0 3 | 2 5 2 18 / 0 1 2 3 / -1 -1 1 2 | 0 2 1 0 | 4056875c28f5c28f\012var 0 2 | 17 9 17 / 0 1 2 / 1 1 1 | 0 1 0 | 3fe86de7facd29b3\012sqrt | 10 3 18 2 / 3 0 2 1 / 1 2 2 1 | 1 54 2 18 | 40668e2d38d81b33\012add | 9 2 34 / 1 2 0 / 1 2 -1 | 2 17 4 / 2 1 0 / 2 1 2 | 17 1 34 | 407326624dd2f1aa\012where | 5 3 / 0 1 / 1 1 | 5 6 / 0 1 / -1 2 | 5 3 / 0 1 / -1 -1 | 3 1 | 4020b74bc6a7ef9e\012sum 2 | 5 3 2 / 0 2 1 / -1 1 1 | 2 1 0 | 402e5916872b020c\012var 0 1 2 | 17 17 9 2 / 2 1 0 3 / 1 1 1 1 | 0 0 0 1 | 3fc5b7caf255c0e0\012sqrt | 6 3 3 2 / 2 1 3 0 / 1 1 2 2 | 1 3 0 9 | 40315a1ec1d0beea\012add | 1 1 2 / 2 1 0 / 1 1 1 | 18 3 2 / 2 0 1 / 1 2 -1 | 1 6 2 | 40496ccccccccccd\012where | 1 3 1 / 2 0 1 / 1 1 -1 | 5 3 3 / 2 0 1 / 1 1 1 | 5 2 1 / 1 0 2 / 2 1 -1 | 1 9 3 | 4034d4fdf3b645a3\012sum | 3 17 3 2 / 0 1 2 3 / 1 1 1 -1 | 102 6 2 1 | 40634a1cac083127\012var 0 1 2 | 5 10 5 / 1 2 0 / 2 1 1 | 0 0 0 | 3fb56a872d4e0307\012sqrt | 9 9 2 / 0 1 2 / 1 1 1 | 18 2 1 | 405b31973d76977e\012add | 18 3 1 2 / 0 1 2 3 / 2 -1 -1 2 | 9 1 3 1 / 0 1 2 3 / -1 1 -1 1 | 9 3 1 0 | 4053ba2d0e560419\012where | 9 2 1 9 / 1 0 3 2 / 2 1 1 1 | 9 2 1 9 / 1 3 0 2 / 2 -1 -1 1 | 9 17 9 1 / 3 2 0 1 / 1 1 1 -1 | 0 153 17 1 | 4084867ced916872\012sum 0 2 | 17 2 3 / 2 0 1 / 1 1 1 | 0 1 0 | 404a326e978d4fe0\012var 1 2 3 | 17 17 1 1 / 0 1 2 3 / 1 -1 -1 1 | 1 0 0 0 | 3ff6bb7f8e928754\012sqrt | 1 17 / 0 1 / 1 1 | 0 1 | 40260dfc263cdf61\012add | 1 6 / 0 1 / 1 2 | 3 2 / 1 0 / 2 1 | 0 1 | 400199999999999a\012where | 2 10 3 5 / 3 2 0 1 / 1 1 -1 2 | 3 5 2 10 / 3 0 2 1 / 2 1 1 1 | 3 2 5 5 / 3 0 1 2 / -1 1 1 1 | 1 50 25 5 | 40532f1a9fbe76c8\012sum | 3 4 3 / 0 1 2 / 1 2 1 | 6 3 1 | 401d947ae147ae14\012var 0 1 | 2 6 1 2 / 0 1 2 3 / 1 2 1 1 | 0 0 0 1 | 3fca1be976807801\012sqrt | 3 3 / 1 0 / 1 1 | 1 3 | 40172e44d7f44252\012add | 1 10 / 0 1 / 1 2 | 1 1 / 0 1 / 1 -1 | 0 1 | 3fffc28f5c28f5c3\012where | 17 5 9 3 / 3 2 1 0 / 1 -1 1 -1 | 3 9 5 17 / 0 1 2 3 / 1 1 1 -1 | 18 1 3 5 / 2 0 3 1 / 1 2 1 1 | 765 85 17 1 | 4091f4126e978d50\012sum 0 | 5 6 34 / 0 1 2 / -1 2 2 | 0 17 1 | 405fbe147ae147ae\012var 0 | 3 1 2 2 / 2 0 1 3 / 1 -1 1 -1 | 0 2 0 1 | 3fd5ceb13dfb0d52\012sqrt | 2 2 5 / 0 1 2 / -1 1 1 | 10 5 1 | 4029190a1dd09c5e\012add | 1 3 / 0 1 / 1 1 | 2 3 / 0 1 / 2 1 | 0 1 | 4008f1a9fbe76c8b\012where | 1 34 / 0 1 / 1 2 | 5 34 / 0 1 / 1 2 | 5 17 / 0 1 / -1 -1 | 17 1 | 4045349ba5e353f7\012sum 0 | 9 18 2 / 0 1 2 / 1 2 1 | 0 2 1 | 405484083126e978\012var 0 1 | 9 5 3 / 1 2 0 / 1 1 1 | 0 0 1 | 3fe8576297370a32\012sqrt | 5 1 / 0 1 / 1 1 | 1 0 | 40091533deec5da1\012add | 3 2 3 / 0 1 2 / 1 1 -1 | 4 3 3 / 1 0 2 / 1 2 1 | 6 3 1 | 40317916872b020c\012where | 1 1 10 2 / 1 2 0 3 / 1 2 1 1 | 2 2 5 1 / 0 2 1 3 / 2 -1 1 1 | 5 1 2 2 / 2 0 3 1 / 2 -1 1 -1 | 0 4 2 1 | 40204b4395810625\012sum | 1 1 2 / 1 0 2 / 1 1 1 | 0 0 1 | 3feb645a1cac0831\012var 2 | 5 9 2 / 2 1 0 / 1 -1 -1 | 1 2 0 | 3ff6299006c8c704\012sqrt | 17 17 2 / 1 2 0 / -1 2 1 | 1 0 17 | 40681daafbf99d76\012add | 1 3 2 / 2 1 0 / 2 1 1 | 1 17 1 / 0 2 1 / 1 -1 1 | 0 17 1 | 4046078d4fdf3b63\012where | 3 2 / 1 0 / 1 1 | 4 3 / 0 1 / 2 1 | 2 1 / 0 1 / 1 1 | 3 1 | 4006000000000000\012sum 2 | 3 2 2 / 2 1 0 / 2 -1 1 | 0 1 0 | 4003c8b439581062\012var 0 1 2 | 3 9 2 / 1 2 0 / 1 1 -1 | 0 0 0 | 3fb6932b9d5e9cb2\012sqrt | 2 9 2 4 / 2 1 3 0 / -1 1 2 -1 | 2 4 1 36 | 4047f862fd825b3f\012add | 9 17 1 3 / 1 3 0 2 / 1 1 -1 1 | 17 3 9 1 / 0 1 2 3 / 1 1 1 -1 | 27 9 1 0 | 407cf0ed916872b0\012where | 2 17 / 1 0 / 1 -1 | 2 17 / 1 0 / -1 1 | 17 2 / 0 1 / 1 1 | 2 1 | 40291f3b645a1cac\012sum 0 | 9 1 / 1 0 / 1 -1 | 0 1 | 401253f7ced91688\012var 1 2 | 1 2 5 2 / 0 1 3 2 / 1 -1 2 1 | 0 0 0 1 | 3fd41df548ecd8dc\012sqrt | 9 9 / 1 0 / 1 -1 | 1 9 | 404b193218403368\012add | 5 34 17 / 1 0 2 / 2 1 1 | 1 5 17 / 0 1 2 / 1 -1 1 | 17 289 1 | 4096d8353f7ced92\012where | 34 9 4 1 / 0 1 3 2 / 2 -1 -1 2 | 34 2 9 1 / 0 2 3 1 / 2 -1 1 1 | 17 9 18 2 / 0 1 2 3 / 1 1 2 1 | 162 18 2 1 | 4095cc4fdf3b645a\012sum | 2 2 / 0 1 / 1 2 | 1 0 | 3fe67ef9db22d0e5\012var 2 | 3 1 1 / 0 2 1 / -1 1 1 | 1 0 0 | 0000000000000000\012sqrt | 2 5 2 / 2 1 0 / -1 1 2 | 1 2 0 | 401a621bd1d2ab2e\012add | 1 10 2 / 1 0 2 / 2 1 2 | 10 2 1 / 0 1 2 / 2 1 -1 | 2 1 0 | 40201a9fbe76c8b4\012where | 1 10 2 / 2 0 1 / 2 -1 2 | 1 9 5 / 0 1 2 / 1 1 1 | 1 9 5 / 0 1 2 / 1 -1 1 | 0 5 1 | 40371645a1cac084\012sum 1 | 9 1 / 0 1 / 1 1 | 1 0 | 401253f7ced91688\012var 0 1 | 5 6 9 / 0 1 2 / 1 2 1 | 0 0 1 | 3fe84e926d8eb218\012sqrt | 17 1 2 / 2 1 0 / 2 -1 -1 | 0 0 1 | 40253030002a317c\012add | 1 3 3 / 0 2 1 / 1 1 1 | 3 3 17 / 2 0 1 / 1 1 -1 | 1 51 17 | 40636bd70a3d70a4\012where | 3 1 17 / 1 2 0 / -1 1 1 | 34 1 3 / 0 1 2 / 2 1 1 | 34 17 3 / 0 1 2 / 2 1 1 | 51 3 1 | 407a86d916872b02\012sum | 9 17 2 / 1 0 2 / -1 1 1 | 2 34 1 | 40634a1cac083127\012var 0 | 9 4 2 / 0 1 2 / 1 2 2 | 0 1 0 | 3fc5f2f0ac762d0c\012sqrt | 17 18 / 1 0 / 2 1 | 1 9 | 40595aa0a9e1588c\012add | 2 2 17 / 2 1 0 / -1 1 -1 | 2 17 2 / 1 0 2 / 1 -1 -1 | 2 34 1 | 4051716872b020c5\012where | 2 5 3 / 1 0 2 / -1 2 1 | 2 3 5 / 2 0 1 / 1 1 1 | 5 1 3 / 0 1 2 / 1 1 -1 | 3 15 1 | 4032cbc6a7ef9db3\012sum 0 1 2 | 17 3 5 17 / 1 3 0 2 / -1 1 1 1 | 0 0 0 1 | 40a111f8d4fdf3b5\012var 1 | 2 2 5 / 0 2 1 / 1 -1 2 | 1 0 0 | 3fc611d10dcf208f\012sqrt | 1 4 18 5 / 0 1 2 3 / 1 2 2 -1 | 0 45 5 1 | 404dd19452491cac\012add | 17 2 18 1 / 2 1 0 3 / 2 1 1 1 | 9 9 17 2 / 1 3 2 0 / 1 1 -1 1 | 34 1 2 306 | 40a59e916872b021\012where | 2 17 / 1 0 / 1 1 | 2 17 / 1 0 / -1 1 | 2 17 / 1 0 / 1 -1 | 1 17 | 403585a1cac08311\012sum | 3 9 10 / 2 0 1 / 2 1 1 | 1 45 5 | 4050e147ae147ae1\012var 0 | 10 1 / 1 0 / 1 2 | 0 1 | 0000000000000000\012sqrt | 10 1 5 5 / 2 1 3 0 / -1 1 1 2 | 5 0 1 25 | 4054d4bef182940c\012add | 1 1 5 10 / 0 3 1 2 / 1 2 1 1 | 5 1 1 1 / 1 0 3 2 / 1 -1 1 1 | 0 1 0 5 | 4038a83126e978d6\012where | 1 2 1 / 1 0 2 / -1 -1 -1 | 1 1 4 / 2 0 1 / 2 1 1 | 1 2 2 / 1 0 2 / 1 1 2 | 1 0 0 | 3fe67ef9db22d0e5\012sum | 3 1 18 / 1 2 0 / 1 2 1 | 0 1 9 | 4029547ae147ae15\012var | 5 3 3 / 0 1 2 / 1 -1 1 | 9 3 1 | 0000000000000000\012sqrt | 3 5 / 0 1 / 1 1 | 5 1 | 4022d2578253999d\012add | 2 2 1 5 / 2 1 3 0 / -1 2 1 1 | 17 2 5 1 / 1 0 2 3 / 2 1 1 1 | 0 10 1 5 | 40648722d0e56042\012where | 9 2 3 / 0 1 2 / 1 2 -1 | 9 1 3 / 0 1 2 / 1 1 1 | 9 1 6 / 0 1 2 / 1 1 2 | 3 0 1 | 402ad374bc6a7efa\012sum 0 1 2 | 1 10 17 / 0 1 2 / -1 2 1 | 0 0 0 | 4044666666666666\012var 0 | 5 1 / 0 1 / 1 1 | 0 0 | 3fb611d10dcf208f\012sqrt | 34 2 3 / 2 0 1 / -1 2 1 | 1 6 3 | 4050f457591d9b78\012add | 1 18 2 / 1 0 2 / 2 -1 2 | 9 1 9 / 2 1 0 / -1 1 1 | 1 0 9 | 4053b8b439581062\012where | 4 1 / 1 0 / 1 2 | 1 2 / 0 1 / 1 1 | 2 5 / 1 0 / -1 -1 | 1 5 | 401bfced916872b0\012sum | 9 17 5 / 0 1 2 / 1 -1 1 | 85 5 1 | 407810e560418937\012var 0 | 3 17 6 3 / 2 1 3 0 / 2 1 1 1 | 0 3 1 51 | 4015dc9a9d2e49d6\012sqrt | 1 9 / 0 1 / 1 1 | 0 1 | 40172e44d7f44252\012add | 1 17 2 / 0 1 2 / 1 1 1 | 1 17 2 / 0 1 2 / 1 -1 -1 | 0 2 1 | 404115c28f5c28f6\012where | 1 2 / 0 1 / 1 1 | 17 2 / 0 1 / -1 1 | 2 1 / 1 0 / 1 1 | 2 1 | 4022851eb851eb85\012sum 0 | 9 17 10 / 2 1 0 / 2 -1 -1 | 0 1 17 | 40780ac8b4395810\012var 2 | 2 5 18 / 2 1 0 / 2 -1 1 | 1 9 0 | 40059859ea57214d\012sqrt | 1 2 3 2 / 0 2 3 1 / 1 1 1 2 | 0 2 1 0 | 400d08d709d9b591\012add | 3 3 5 5 / 0 1 2 3 / -1 1 1 1 | 6 3 5 1 / 0 1 2 3 / 2 1 -1 1 | 75 25 5 1 | 406cefbe76c8b43a\012where | 17 1 2 2 / 0 2 3 1 / 1 2 1 -1 | 1 17 1 3 / 1 2 0 3 / 1 1 1 1 | 17 1 1 2 / 0 1 3 2 / 1 1 1 1 | 6 0 3 1 | 4047716872b020c7\012sum 1 | 1 3 2 / 0 1 2 / -1 1 -1 | 0 0 1 | 4006000000000000\012var 1 | 9 2 / 1 0 / 1 1 | 1 0 | 3fc57b67dc35fba9\012sqrt | 6 3 / 0 1 / 2 1 | 3 1 | 4015de63017b4866\012add | 1 17 2 2 / 3 2 1 0 / 2 2 -1 1 | 1 1 5 1 / 0 3 1 2 / 1 1 1 -1 | 0 0 5 1 | 4055625e353f7ced\012where | 6 1 17 / 2 0 1 / 1 2 1 | 3 10 17 / 2 0 1 / -1 1 2 | 6 34 2 / 1 0 2 / 2 2 2 | 1 85 17 | 4060c70a3d70a3d7\012sum 2 | 4 9 3 / 1 2 0 / 1 1 2 | 3 1 0 | 403ab4bc6a7ef9db\012var 0 1 | 2 9 5 / 2 0 1 / 1 1 1 | 0 0 1 | 3fe69e47c96d46d5\012sqrt | 9 17 2 / 2 0 1 / -1 1 1 | 1 34 2 | 4069935762ceb088\012add | 1 17 5 / 0 1 2 / 1 -1 1 | 17 1 5 / 0 1 2 / 1 1 1 | 85 5 1 | 4096de4189374bc6\012where | 9 2 1 9 / 3 2 1 0 / -1 1 2 1 | 3 5 18 1 / 3 1 0 2 / 1 1 1 2 | 3 1 5 9 / 1 2 0 3 / 1 1 1 1 | 1 81 405 9 | 408339395810624e\012sum 2 | 1 5 5 / 2 0 1 / 1 1 1 | 1 0 0 | 40293e76c8b43958\012var 1 2 3 | 3 5 17 9 / 0 1 2 3 / 1 1 1 1 | 1 0 0 0 | 3fd04a28f37311ca\012sqrt | 3 4 9 2 / 0 1 2 3 / -1 2 1 2 | 18 9 1 0 | 40416c02164ae65b\012add | 3 10 1 / 2 0 1 / 1 1 2 | 10 3 2 / 2 1 0 / 1 1 2 | 1 10 2 | 403d05a1cac08313\012where | 10 17 / 0 1 / 2 1 | 5 17 / 0 1 / -1 1 | 17 5 / 1 0 / 1 1 | 17 1 | 404498d4fdf3b647\012sum 1 2 | 9 5 17 / 1 0 2 / 1 1 1 | 1 0 0 | 407810e560418937\012var 1 | 2 9 / 0 1 / -1 1 | 1 0 | 3fc5be15f3d97bc3\012sqrt | 5 9 9 / 1 2 0 / 1 1 1 | 9 1 81 | 4070f2f1aa8f8c57\012add | 1 5 1 / 0 1 2 / 1 1 -1 | 1 5 9 / 0 1 2 / 1 -1 1 | 0 9 1 | 4046d20c49ba5e35\012where | 2 1 1 2 / 0 1 2 3 / 1 1 1 -1 | 2 2 1 2 / 0 1 2 3 / 1 1 1 1 | 2 1 1 1 / 0 1 2 3 / 1 1 1 1 | 4 2 0 1 | 40030e5604189375\012sum | 4 18 2 5 / 2 0 3 1 / 1 2 1 2 | 5 90 1 10 | 40571e04189374bc\012var | 17 9 / 0 1 / 1 1 | 9 1 | 0000000000000000\012sqrt | 3 17 / 1 0 / 1 1 | 1 17 | 40410fec0bb592eb\012add | 1 1 / 1 0 / -1 1 | 2 2 / 1 0 / 2 1 | 0 1 | 3fe67ef9db22d0e5\012where | 5 9 2 / 0 1 2 / -1 1 1 | 9 5 1 / 1 0 2 / -1 1 1 | 1 18 10 / 2 1 0 / 2 2 1 | 18 2 1 | 40478e353f7ced92\012sum 0 1 2 | 9 9 1 2 / 3 0 1 2 / 1 1 1 1 | 0 0 0 0 | 40549083126e978e\012var 0 1 2 | 17 9 2 / 1 2 0 / 1 2 -1 | 0 0 0 | 3fb5eab0e212655a\012sqrt | 17 3 3 9 / 1 3 2 0 / 1 1 -1 1 | 27 1 9 81 | 408cce7e68e5d297\012add | 2 1 1 1 / 3 2 1 0 / -1 1 1 1 | 4 2 1 17 / 1 2 3 0 / 2 1 1 2 | 0 0 1 17 | 403f2a3d70a3d70b\012where | 3 1 / 0 1 / -1 1 | 17 1 / 1 0 / -1 -1 | 17 3 / 1 0 / 1 -1 | 1 3 | 4039f6c8b4395810\012sum 0 1 | 2 17 9 4 / 1 3 2 0 / 1 2 1 1 | 0 0 1 9 | 40733753f7ced916\012var | 1 3 6 / 0 2 1 / 1 2 1 | 0 1 3 | 0000000000000000\012sqrt | 9 5 9 5 / 1 2 0 3 / 1 1 1 1 | 45 5 225 1 | 4095292616d12119\012add | 5 1 / 0 1 / 1 1 | 1 5 / 1 0 / 1 1 | 1 0 | 40140c49ba5e3540\012where | 10 17 17 / 0 1 2 / 2 1 1 | 5 2 1 / 0 1 2 / -1 2 1 | 5 17 17 / 0 1 2 / 1 -1 1 | 289 17 1 | 40846da9fbe76c8c\012sum 1 | 18 9 / 0 1 / 2 1 | 1 0 | 4043f1cac083126f\012var 1 | 2 3 5 / 0 1 2 / 1 -1 1 | 5 0 1 | 3fe6a37780c98f42\012sqrt | 2 2 / 0 1 / 1 2 | 1 0 | 3fead497179dd7b6\012add | 2 2 1 5 / 2 3 1 0 / 1 -1 -1 2 | 2 2 5 2 / 1 2 0 3 / 1 1 1 2 | 5 1 10 0 | 4033e8b439581062\012where | 2 17 / 1 0 / 1 2 | 5 17 / 1 0 / 1 1 | 1 1 / 0 1 / 1 1 | 1 17 | 40385a1cac083127\012sum 0 2 3 | 1 17 3 3 / 3 0 2 1 / 1 1 1 1 | 0 0 0 0 | 40535e76c8b43958\012var 1 | 2 3 17 / 2 1 0 / 1 1 1 | 1 0 17 | 4003659c242ee32a\012sqrt | 1 9 2 / 0 1 2 / -1 1 1 | 0 2 1 | 40275c291b92625e\012add | 18 9 2 / 0 1 2 / 2 1 1 | 18 9 2 / 0 1 2 / 2 1 1 | 18 2 1 | 4063e3d70a3d70a4\012where | 9 1 1 / 0 1 2 / 1 1 1 | 1 2 1 / 0 1 2 / -1 2 1 | 9 2 17 / 0 1 2 / 1 2 1 | 17 0 1 | 404090624dd2f1aa\012sum 1 2 | 18 17 3 / 2 0 1 / 1 2 -1 | 1 0 0 | 406ce0189374bc6a\012var 0 2 3 | 1 1 18 1 / 1 3 0 2 / -1 -1 -1 2 | 0 0 0 0 | 3fb69e08646a6c55\012sqrt | 5 2 10 / 2 0 1 / 2 1 1 | 1 10 5 | 4040764dcdde4808\012add | 5 1 5 / 2 1 0 / 1 1 -1 | 5 1 5 / 0 1 2 / 1 1 1 | 5 0 1 | 40393e76c8b43958\012where | 1 1 1 / 0 1 2 / 1 1 1 | 1 1 17 / 1 0 2 / 1 -1 1 | 17 1 1 / 1 2 0 / 1 1 1 | 0 0 1 | 4020e7ef9db22d0e\012sum 1 3 | 17 9 2 2 / 2 1 0 3 / 1 1 1 1 | 1 0 2 0 | 407351d70a3d70a3\012var | 1 5 17 / 2 0 1 / -1 1 1 | 1 0 17 | 0000000000000000\012sqrt | 2 9 3 2 / 2 0 1 3 / 1 1 1 2 | 1 27 3 0 | 40420334bb182057\012add | 17 1 / 0 1 / 1 1 | 1 17 / 1 0 / 1 -1 | 1 0 | 4030e7ef9db22d0e\012where | 9 1 5 / 2 0 1 / 1 1 1 | 5 1 2 / 0 2 1 / 1 2 1 | 2 1 1 / 1 0 2 / 1 2 1 | 1 5 0 | 402243126e978d4f\012sum 2 | 9 18 3 / 2 0 1 / 1 1 2 | 1 3 0 | 405eb84189374bc7\012var 0 2 | 5 4 5 17 / 2 0 1 3 / 1 1 2 1 | 0 17 0 1 | 401c4d775bd71654\012sqrt | 4 17 / 1 0 / 1 2 | 1 17 | 4036a559a92d1aa2\012add | 5 10 / 0 1 / 1 2 | 5 10 / 0 1 / 1 2 | 5 1 | 4038410624dd2f1b\012where | 17 1 / 0 1 / 1 -1 | 17 2 / 1 0 / 2 1 | 17 17 / 0 1 / 1 1 | 17 1 | 40611b851eb851ec\012sum 1 2 | 3 5 2 1 / 3 2 1 0 / 1 1 1 1 | 0 0 0 1 | 402e5916872b020c\012var 0 | 10 9 5 / 0 1 2 / 2 -1 1 | 0 5 1 | 400bb97d84e60354\012sqrt | 5 4 10 / 1 0 2 / 2 1 2 | 5 10 1 | 4041f59741c3889e\012add | 2 1 5 / 0 1 2 / 1 1 -1 | 2 5 1 / 0 2 1 / 1 1 1 | 5 0 1 | 4024e45a1cac0831\012where | 5 2 2 17 / 2 0 3 1 / 1 1 1 1 | 4 5 34 4 / 3 1 2 0 / 2 1 2 2 | 2 17 4 1 / 2 3 1 0 / 2 -1 1 1 | 17 68 1 34 | 4065312f1a9fbe76\012sum 3 | 3 9 2 34 / 0 1 2 3 / 1 1 1 2 | 18 2 1 0 | 407cea2d0e560419\012var 0 1 2 | 3 9 3 / 0 1 2 / 1 -1 1 | 0 0 0 | 3fb65c8b64e5e77b\012sqrt | 1 10 2 / 0 1 2 / -1 2 1 | 0 2 1 | 4017017cd9a8841c\012add | 5 9 17 / 0 1 2 / 1 1 -1 | 9 17 5 / 2 0 1 / 1 1 -1 | 153 17 1 | 408810e560418938\012where | 1 34 1 / 0 1 2 / 1 2 -1 | 4 2 9 / 0 1 2 / 2 2 1 | 9 2 17 / 1 2 0 / 2 1 1 | 153 1 17 | 40631d47ae147ae2\012sum | 17 1 2 17 / 0 1 2 3 / 1 1 1 1 | 34 0 17 1 | 40723f74bc6a7efa\012var | 9 4 3 / 0 2 1 / -1 1 2 | 6 1 3 | 0000000000000000\012sqrt | 1 5 9 / 2 1 0 / 1 1 1 | 1 9 0 | 403e5839967ecf28\012add | 4 34 1 1 / 2 3 1 0 / 1 -1 2 2 | 2 3 1 1 / 1 0 3 2 / 1 2 1 1 | 34 0 1 17 | 405986a7ef9db22c\012where | 1 1 2 / 1 2 0 / 1 1 1 | 34 2 1 / 2 1 0 / 1 1 2 | 2 2 17 / 1 0 2 / 2 1 1 | 0 17 1 | 4031774bc6a7ef9e\012sum | 1 3 2 / 2 1 0 / 1 1 1 | 1 2 0 | 4006000000000000\012var 1 | 5 2 10 / 1 0 2 / 2 1 2 | 0 0 1 | 3fd67f70f9675f8a\012sqrt | 1 9 / 0 1 / -1 1 | 0 1 | 40172e44d7f44252\012add | 1 2 2 / 1 0 2 / 1 1 2 | 1 2 1 / 0 2 1 / 1 1 2 | 1 0 0 | 3fe67ef9db22d0e5\012where | 5 9 6 / 0 1 2 / 1 1 2 | 9 5 3 / 1 0 2 / 1 1 -1 | 5 9 3 / 0 1 2 / -1 1 1 | 27 3 1 | 4050984189374bc6\012sum 0 | 5 17 5 / 0 2 1 / -1 1 1 | 0 1 5 | 406ad26666666668\012var 0 1 | 5 3 / 0 1 / 1 1 | 0 0 | 3fb8eae37b18a04d\012sqrt | 5 5 / 1 0 / 1 -1 | 1 5 | 403095bcd2236172\012add | 2 1 / 1 0 / 1 2 | 1 4 / 1 0 / 2 1 | 1 0 | 3fe67ef9db22d0e5\012where | 2 17 17 / 0 1 2 / 1 1 1 | 2 17 17 / 0 2 1 / 1 -1 1 | 2 17 17 / 0 1 2 / -1 1 1 | 289 17 1 | 4070a83d70a3d70a\012sum | 1 1 2 / 0 2 1 / 1 -1 1 | 0 1 0 | 3feb645a1cac0831\012var 2 | 2 34 2 / 0 1 2 / -1 2 1 | 17 1 0 | 3ff4351ce28ed5f1\012sqrt | 1 9 5 / 0 2 1 / 1 -1 1 | 0 1 5 | 403e5839967ecf28\012add | 1 9 1 1 / 3 1 2 0 / -1 1 -1 1 | 17 9 2 17 / 2 1 0 3 / 1 -1 1 1 | 17 34 306 1 | 40b496dcac083127\012where | 2 10 5 / 0 1 2 / -1 2 -1 | 1 2 10 / 0 1 2 / 1 2 2 | 5 5 1 / 2 0 1 / 1 -1 1 | 25 5 1 | 40363db22d0e5604\012sum 1 | 9 1 / 1 0 / 1 1 | 0 0 | 401253f7ced91688\012var 0 1 2 3 | 17 9 1 1 / 3 0 2 1 / 1 -1 1 -1 | 0 0 0 0 | 3fb604b4499c65a6\012sqrt | 17 18 18 17 / 0 1 2 3 / 1 2 2 1 | 1377 153 17 1 | 40ce987b267986a0\012add | 1 1 / 1 0 / 1 1 | 1 1 / 1 0 / 1 1 | 0 0 | 0000000000000000\012where | 6 1 / 0 1 / 2 1 | 6 9 / 0 1 / 2 1 | 6 9 / 0 1 / 2 -1 | 9 1 | 402a170a3d70a3d7\012sum | 18 1 3 / 0 1 2 / 2 1 -1 | 3 0 1 | 40278083126e978d\012var 0 1 | 1 17 1 / 0 1 2 / -1 1 1 | 0 0 0 | 3fb7046c45fe1fee\012sqrt | 10 1 / 1 0 / 1 2 | 0 1 | 40054a423cf629de\012add | 1 1 1 / 1 0 2 / 1 1 -1 | 1 5 9 / 0 1 2 / 1 1 1 | 0 9 1 | 40371645a1cac083\012where | 5 2 / 0 1 / 1 1 | 5 2 / 0 1 / -1 1 | 1 10 / 1 0 / 2 1 | 2 1 | 400fc28f5c28f5c2\012sum 0 1 2 3 | 2 2 9 5 / 1 0 2 3 / -1 2 1 -1 | 0 0 0 0 | 40470e5604189374\012var 2 | 5 5 3 1 / 3 2 1 0 / -1 1 1 -1 | 0 1 0 3 | 3ff2841ec89809cc\012sqrt | 1 1 17 / 0 1 2 / 1 1 1 | 0 0 1 | 40260dfc263cdf61\012add | 1 17 2 / 0 1 2 / 1 1 1 | 17 4 1 / 0 2 1 / 1 -1 2 | 34 2 1 | 40821ddf3b645a1d\012where | 2 10 2 / 0 2 1 / 1 1 2 | 5 2 2 / 2 1 0 / 2 1 1 | 2 2 5 / 0 1 2 / -1 1 1 | 10 5 1 | 4023f33333333333\012sum 1 | 1 5 4 / 0 2 1 / 1 2 -1 | 0 0 1 | 4011916872b020c5\012var 0 2 | 17 5 1 9 / 0 1 2 3 / 1 1 1 1 | 0 9 0 1 | 400e6fea3a3fb91e\012sqrt | 3 17 3 17 / 3 1 0 2 / -1 1 1 -1 | 1 51 867 17 | 409b32891e62fffb\012add | 10 4 9 / 0 1 2 / 2 2 -1 | 5 2 18 / 0 1 2 / -1 1 2 | 18 9 1 | 4055a449ba5e353f\012where | 9 5 17 / 0 1 2 / 1 1 1 | 9 1 17 / 0 1 2 / 1 1 1 | 18 5 1 / 0 1 2 / 2 1 1 | 85 17 1 | 40792970a3d70a3e\012sum | 5 2 34 / 0 1 2 / 1 2 2 | 17 0 1 | 40449eb851eb851f\012var 1 2 | 3 3 1 / 2 0 1 / 1 1 1 | 0 0 0 | 3fbb0117e111917c\012sqrt | 1 6 / 0 1 / -1 2 | 0 1 | 3ff77f19a425d63c\012add | 2 1 1 9 / 0 1 2 3 / 1 -1 1 1 | 2 2 9 2 / 0 1 3 2 / 1 1 1 1 | 36 18 1 2 | 405210e560418938\012where | 10 17 2 3 / 0 1 2 3 / 2 1 -1 -1 | 6 17 2 5 / 3 1 2 0 / 1 1 1 2 | 3 17 2 5 / 3 1 2 0 / 1 1 1 1 | 102 6 3 1 | 40701849ba5e3540\012sum | 5 10 / 0 1 / 1 2 | 5 1 | 4028410624dd2f1b\012var 2 | 5 2 1 / 1 2 0 / 2 1 1 | 0 0 0 | 3fb9ba3ca7503b82\012sqrt | 1 9 2 / 2 0 1 / 2 1 -1 | 0 0 1 | 4015f3d2bc61a201\012concat 0 | 5 1 / 0 1 / -1 1 | 1 3 / 1 0 / 1 1 | 1 0 | 4010428f5c28f5c3\012roll 4 0 | 17 9 / 0 1 / 1 -1 | 9 1 | 40535e76c8b43958\012concat 0 | 3 5 34 / 1 2 0 / 1 2 -1 | 1 3 17 / 0 2 1 / 1 1 1 | 17 5 3 / 1 0 2 / -1 1 1 | 51 3 1 | 4071a0e147ae147b\012roll -2 1 | 3 2 5 / 0 2 1 / 1 1 1 | 10 1 5 | 402e5916872b020c\012concat 0 | 2 6 34 / 1 2 0 / 2 2 1 | 17 2 2 / 2 0 1 / 1 1 1 | 5 17 4 / 0 1 2 / -1 -1 2 | 34 2 1 | 4065390e56041894\012roll 7 2 | 10 1 2 3 / 3 0 1 2 / -1 2 -1 2 | 1 3 0 0 | 4018c49ba5e353f7\012concat 1 | 1 17 5 / 1 2 0 / 1 1 -1 | 17 1 1 / 0 1 2 / -1 -1 1 | 1 17 1 / 1 2 0 / -1 1 -1 | 7 1 0 | 404df9db22d0e560\012roll -7 0 | 1 4 6 / 0 1 2 / -1 2 2 | 0 3 1 | 4005f7ced916872a\012concat 2 | 2 1 3 / 0 2 1 / -1 1 1 | 2 1 6 / 0 2 1 / 1 2 1 | 6 2 1 | 4014e45a1cac0832\012roll 7 1 | 2 3 10 1 / 1 3 0 2 / -1 -1 1 2 | 5 0 15 1 | 402c6872b020c49a\012concat 3 | 3 9 5 9 / 2 1 3 0 / 1 1 1 -1 | 18 18 9 5 / 3 1 0 2 / 1 2 2 1 | 108 540 12 1 | 40a313aa7ef9db23\012roll -8 3 | 2 3 1 17 / 2 3 1 0 / 1 1 1 -1 | 0 1 17 51 | 404a326e978d4fde\012concat 1 | 34 1 / 0 1 / 2 1 | 17 3 / 0 1 / 1 -1 | 17 1 / 0 1 / 1 1 | 5 1 | 40451645a1cac084\012roll 5 1 | 3 3 34 / 1 2 0 / -1 2 1 | 17 1 51 | 4053100000000000\012concat 3 | 1 2 5 2 / 2 0 3 1 / 1 1 2 2 | 1 5 10 1 / 1 0 3 2 / 1 -1 1 2 | 6 0 0 1 | 402c395810624dd3\012roll 6 2 | 17 9 9 / 0 1 2 / -1 1 -1 | 81 9 1 | 4085b48b43958106\012concat 1 | 3 6 2 / 2 1 0 / 1 2 1 | 3 2 6 / 1 0 2 / -1 -1 2 | 3 6 1 | 4031b8d4fdf3b645\012roll 2 1 | 2 5 1 / 0 1 2 / 1 1 1 | 5 1 0 | 4014e45a1cac0831\012concat 1 | 9 17 / 1 0 / -1 -1 | 17 6 / 0 1 / 1 2 | 17 10 / 0 1 / -1 2 | 17 1 | 406237a5e353f7ce\012roll -2 1 | 9 2 34 / 2 1 0 / 2 1 -1 | 1 17 34 | 406327df3b645a1d\012concat 0 | 1 3 2 2 / 1 2 0 3 / 1 1 1 1 | 2 2 1 3 / 3 1 2 0 / 1 -1 1 1 | 4 2 0 1 | 40282f1a9fbe76c8\012roll -5 2 | 1 10 17 / 1 0 2 / 2 1 -1 | 17 0 1 | 4044666666666666\012concat 0 | 17 1 34 10 / 3 2 1 0 / 2 2 1 1 | 1 17 17 2 / 3 1 0 2 / 1 1 1 1 | 1 119 0 7 | 408ff51eb851eb85\012roll 6 0 | 3 3 / 0 1 / 1 1 | 3 1 | 401253f7ced91688\012concat 1 | 3 2 9 17 / 3 1 0 2 / 1 1 1 1 | 17 9 3 3 / 0 3 2 1 / 1 1 1 1 | 17 5 3 9 / 0 1 2 3 / 1 -1 1 1 | 270 27 9 1 | 40a213b645a1cac0\012roll -5 0 | 9 17 / 1 0 / 1 1 | 1 17 | 40535e76c8b43958\012concat 3 | 3 2 2 5 / 1 0 2 3 / 2 -1 1 -1 | 3 3 2 1 / 3 1 2 0 / -1 1 1 1 | 10 1 2 3 / 1 3 2 0 / 1 -1 1 2 | 0 26 13 1 | 404413f7ced91687\012roll -5 1 | 9 9 / 0 1 / 1 1 | 9 1 | 404488b439581061\012concat 1 | 2 9 9 / 1 2 0 / -1 1 1 | 1 2 9 / 2 0 1 / 1 1 1 | 10 1 90 | 4056c8c49ba5e354\012roll -6 0 | 17 1 5 / 0 1 2 / 1 1 1 | 5 0 1 | 404585e353f7ced9\012concat 0 | 1 17 5 / 0 2 1 / 1 1 1 | 5 17 2 / 2 0 1 / 1 1 1 | 10 17 3 / 2 0 1 / 1 2 1 | 1 102 6 | 40700f89374bc6a8\012roll 0 0 | 18 9 17 2 / 1 2 3 0 / 1 1 1 2 | 34 2 1 306 | 4095ad2f1a9fbe77\012concat 0 | 2 6 / 0 1 / 1 2 | 3 1 / 1 0 / 1 1 | 18 3 / 0 1 / 2 1 | 3 1 | 402f90e560418937\012roll -3 0 | 2 6 5 34 / 0 2 1 3 / 1 1 2 2 | 255 17 85 1 | 407015851eb851ec\012concat 1 | 1 9 / 0 1 / 1 -1 | 1 9 / 0 1 / 1 1 | 0 1 | 402253f7ced91687\012roll 3 2 | 5 1 5 5 / 3 2 0 1 / -1 -1 1 -1 | 1 5 25 0 | 404fb22d0e560417\012concat 3 | 5 1 5 1 / 0 1 2 3 / 1 1 -1 -1 | 5 1 5 1 / 0 1 2 3 / 1 1 -1 1 | 10 0 2 1 | 40393e76c8b43957\012roll -4 3 | 5 6 17 3 / 0 1 2 3 / 1 2 1 -1 | 153 51 3 1 | 40780b2f1a9fbe76\012concat 1 | 9 2 / 0 1 / -1 1 | 9 5 / 0 1 / -1 1 | 7 1 | 403ff74bc6a7ef9e\012roll -6 2 | 6 5 5 / 0 1 2 / 2 1 1 | 25 5 1 | 40431e5604189374\012concat 0 | 2 5 3 / 0 1 2 / -1 1 1 | 3 10 5 / 1 2 0 / 2 1 1 | 15 3 1 | 404b5916872b020c\012roll -3 3 | 5 17 18 34 / 2 3 1 0 / 2 2 1 1 | 17 1 153 2601 | 40b9998872b020c5\012concat 1 | 5 5 5 / 0 1 2 / -1 1 1 | 5 5 5 / 2 1 0 / -1 1 1 | 50 5 1 | 405fb22d0e560418\012roll 2 1 | 9 3 / 0 1 / 1 1 | 3 1 | 4029c83126e978d5\012concat 0 | 2 9 / 0 1 / 1 1 | 10 9 / 0 1 / 2 1 | 9 1 | 403f224dd2f1a9fc\012roll 3 1 | 1 17 5 17 / 0 3 2 1 / 1 1 1 -1 | 0 1 17 85 | 4086bf5a1cac0831\012concat 2 | 10 10 1 / 2 1 0 / 1 2 2 | 1 9 10 / 0 2 1 / -1 2 1 | 1 5 5 / 0 2 1 / -1 1 -1 | 0 1 5 | 4048f5810624dd2f\012roll 8 1 | 5 3 1 / 0 1 2 / -1 1 1 | 3 1 0 | 401c916872b020c5\012concat 1 | 9 4 2 / 0 1 2 / 1 2 2 | 9 3 1 / 0 1 2 / 1 1 1 | 5 9 1 / 1 0 2 / 1 -1 -1 | 10 1 0 | 4046a147ae147ae2\012roll -1 1 | 10 2 2 / 1 0 2 / -1 2 -1 | 2 4 1 | 402408b439581062\012concat 1 | 3 2 9 6 / 2 0 1 3 / 1 1 1 2 | 1 9 2 3 / 1 0 2 3 / 1 1 -1 1 | 6 54 3 1 | 405b016872b020c5\012roll -2 0 | 3 2 4 / 0 1 2 / 1 1 2 | 4 2 1 | 401826e978d4fdf4\012concat 0 | 4 10 5 / 1 2 0 / 2 -1 2 | 5 18 2 / 1 0 2 / 2 -1 1 | 10 2 1 | 4051feb851eb851f\012roll -9 1 | 9 3 4 / 2 0 1 / 2 1 1 | 1 6 2 | 403b4353f7ced915\012concat 2 | 2 5 4 2 / 2 3 0 1 / 2 1 2 1 | 2 2 5 5 / 0 1 2 3 / -1 1 -1 1 | 60 30 5 1 | 404e6be76c8b4396\012roll -9 2 | 9 17 2 / 1 2 0 / -1 1 1 | 2 1 34 | 40634a1cac083127\012concat 0 | 1 10 / 1 0 / 2 1 | 1 2 / 0 1 / 1 2 | 1 0 | 3fffc28f5c28f5c3\012roll 9 2 | 5 34 9 / 0 2 1 / 1 1 2 | 153 1 9 | 40780ad916872b02\012concat 1 | 2 2 1 2 / 0 1 2 3 / 2 1 1 1 | 1 9 1 2 / 0 1 2 3 / 1 1 -1 -1 | 0 2 0 1 | 4025f9db22d0e560\012roll 1 2 | 1 1 18 / 2 0 1 / 2 -1 1 | 1 0 0 | 401079db22d0e560\012concat 1 | 3 34 2 18 / 0 3 1 2 / -1 2 2 1 | 2 17 9 3 / 3 2 1 0 / 1 1 1 1 | 612 1 36 18 | 408cef9fbe76c8b4\012roll -7 1 | 4 1 3 / 1 2 0 / 1 -1 2 | 0 1 3 | 400b20c49ba5e354\012concat 1 | 17 9 3 / 0 1 2 / 1 1 1 | 3 17 3 / 1 2 0 / 1 -1 1 | 17 1 3 / 0 1 2 / 1 -1 1 | 39 3 1 | 4074ee6a7ef9db23\012roll -2 2 | 17 5 17 / 0 1 2 / -1 1 1 | 85 17 1 | 4086bf5a1cac0831\012concat 2 | 2 1 3 / 0 1 2 / 2 1 1 | 1 1 10 / 1 0 2 / 1 1 2 | 1 1 9 / 0 1 2 / -1 1 -1 | 0 0 1 | 40204083126e978d\012roll 5 0 | 2 4 5 4 / 1 2 3 0 / 2 -1 2 2 | 10 2 1 0 | 402244189374bc69\012concat 1 | 3 1 / 1 0 / 1 1 | 2 9 / 0 1 / 2 1 | 0 1 | 401890624dd2f1aa\012roll -2 0 | 9 9 / 1 0 / 1 1 | 1 9 | 404488b439581062\012concat 1 | 5 18 5 / 0 1 2 / 1 2 1 | 5 4 10 / 0 1 2 / 1 2 2 | 55 5 1 | 4061ed26e978d4fe\012roll 6 1 | 5 17 / 0 1 / 1 1 | 17 1 | 404585e353f7ced9\012concat 2 | 4 5 10 9 / 0 3 2 1 / 2 1 2 1 | 5 2 9 9 / 1 3 2 0 / 1 1 1 1 | 2 18 1 5 / 0 1 2 3 / -1 2 -1 1 | 675 5 45 1 | 4085519ba5e353f8\012roll -2 0 | 10 17 / 0 1 / 2 -1 | 17 1 | 4044666666666665\012concat 2 | 9 9 5 / 1 2 0 / 1 -1 -1 | 3 5 9 / 2 1 0 / 1 1 -1 | 5 1 45 | 407119df3b645a1d\012roll -1 0 | 3 5 3 1 / 0 2 1 3 / -1 -1 1 -1 | 15 1 3 0 | 40371645a1cac084\012concat 2 | 1 5 2 / 0 1 2 / -1 -1 1 | 2 5 2 / 0 1 2 / 2 1 1 | 0 4 1 | 4024e45a1cac0832\012roll -9 1 | 17 34 / 1 0 / 2 1 | 1 17 | 40622c72b020c49c\012concat 1 | 18 1 / 1 0 / 1 2 | 1 3 / 0 1 / 1 1 | 0 1 | 4016b645a1cac083\012roll -5 1 | 1 5 / 1 0 / -1 1 | 1 0 | 40040c49ba5e353f\012concat 1 | 1 1 6 9 / 3 1 0 2 / -1 1 1 2 | 2 6 9 1 / 2 0 3 1 / -1 -1 1 2 | 1 27 0 9 | 4043866666666666\012roll 4 0 | 3 3 17 / 2 1 0 / 1 1 1 | 1 17 51 | 40535e76c8b43958\012concat 0 | 34 9 17 / 1 2 0 / 1 1 2 | 17 2 17 / 1 0 2 / -1 1 1 | 289 17 1 | 40990a3439581063\012roll 3 2 | 5 10 10 5 / 1 0 3 2 / 2 1 1 2 | 25 125 1 5 | 4073146a7ef9db23\012concat 0 | 17 2 / 1 0 / 1 1 | 9 17 / 0 1 / 1 1 | 9 17 / 0 1 / 1 1 | 17 1 | 4065812f1a9fbe76\012roll 1 2 | 3 3 2 / 1 0 2 / -1 1 1 | 2 6 1 | 4021c20c49ba5e35\012concat 0 | 5 1 / 0 1 / 1 -1 | 2 1 / 0 1 / 1 -1 | 1 0 | 400ae5604189374c\012roll -4 0 | 9 2 / 1 0 / -1 1 | 1 2 | 4021c20c49ba5e35\012concat 1 | 9 9 / 0 1 / 1 1 | 18 1 / 0 1 / 2 -1 | 10 1 | 404697ef9db22d0e\012roll 2 1 | 6 3 18 / 1 2 0 / -1 2 2 | 9 1 27 | 4043c0624dd2f1aa\012concat 1 | 2 17 5 3 / 0 2 3 1 / 1 -1 -1 -1 | 4 17 2 6 / 2 0 3 1 / 1 2 2 1 | 357 51 1 3 | 40766f3f7ced9168\012roll 6 3 | 1 3 5 2 / 0 1 2 3 / 1 1 1 1 | 0 10 2 1 | 402e5916872b020c\012concat 2 | 4 2 10 2 / 2 1 0 3 / 2 1 2 2 | 1 10 2 1 / 1 2 0 3 / 2 1 -1 1 | 2 1 10 0 | 402aaa7ef9db22d2\012roll 1 2 | 9 1 18 / 0 1 2 / -1 -1 2 | 9 0 1 | 4044622d0e560418\012concat 2 | 5 17 18 / 0 1 2 / 1 1 2 | 10 17 1 / 0 1 2 / 2 1 1 | 5 4 17 / 0 2 1 / -1 1 2 | 204 12 1 | 407fdf851eb851eb\012roll -4 1 | 9 2 9 / 0 1 2 / -1 1 1 | 18 9 1 | 40549083126e978e\012concat 3 | 5 9 1 17 / 0 3 2 1 / 1 1 1 -1 | 9 1 17 10 / 3 2 1 0 / 2 -1 1 1 | 306 1 0 17 | 40880dd70a3d70a4\012roll 5 0 | 17 34 / 0 1 / 1 2 | 17 1 | 40622c72b020c49c\012concat 3 | 1 5 1 5 / 2 1 0 3 / -1 1 1 1 | 1 5 2 18 / 0 1 2 3 / 1 1 2 2 | 0 14 0 1 | 4040f66666666667\012roll 3 0 | 17 10 / 0 1 / -1 2 | 5 1 | 40455a3d70a3d70a\012concat 2 | 5 2 34 3 / 3 2 0 1 / 1 2 -1 1 | 3 34 9 4 / 0 1 2 3 / 1 2 1 2 | 476 28 2 1 | 4086797ae147ae14\012roll -9 0 | 4 1 / 0 1 / 2 1 | 1 0 | 3fe67ef9db22d0e5\012concat 0 | 2 3 17 9 / 1 2 3 0 / 1 1 1 1 | 9 2 34 2 / 1 2 0 3 / -1 2 1 1 | 306 18 2 1 | 40881a0000000000\012roll 1 2 | 9 9 2 / 0 1 2 / 1 -1 1 | 18 2 1 | 40549083126e978c\012concat 0 | 5 9 17 5 / 0 3 2 1 / 1 -1 -1 1 | 18 17 3 5 / 2 3 1 0 / -1 -1 1 2 | 765 1 5 85 | 40a8193126e978d5\012roll 8 2 | 9 2 2 / 0 1 2 / 1 -1 1 | 4 2 1 | 4032a2d0e5604189\012concat 2 | 5 2 1 / 2 1 0 / 1 1 1 | 2 1 2 / 2 0 1 / 2 1 -1 | 0 1 2 | 4017b4395810624f\012roll -5 0 | 5 1 6 / 0 1 2 / -1 1 2 | 3 0 1 | 401ce24dd2f1a9fd\012concat 3 | 2 17 2 34 / 2 1 3 0 / 1 1 2 1 | 2 17 18 17 / 0 3 1 2 / 1 1 1 2 | 2 17 17 5 / 0 1 2 3 / 1 1 -1 1 | 4624 272 16 1 | 40b2345df3b645a2\012roll -3 1 | 2 34 2 / 0 1 2 / 2 2 2 | 0 1 0 | 40212c8b43958106\012concat 1 | 2 9 3 / 0 1 2 / 1 1 1 | 3 4 3 / 1 2 0 / 2 1 1 | 36 3 1 | 404152f1a9fbe76c\012roll -9 2 | 9 3 9 / 0 2 1 / 1 1 1 | 27 1 9 | 405ea3e76c8b4396\012concat 0 | 17 18 5 / 2 0 1 / 1 -1 2 | 2 17 9 / 0 1 2 / 2 1 1 | 1 54 6 | 407ce26e978d4fe0\012roll 9 3 | 34 5 1 3 / 0 1 2 3 / 2 1 -1 1 | 15 3 0 1 | 40600cb439581062\012concat 1 | 17 10 6 / 2 1 0 / 2 2 1 | 2 17 3 / 2 0 1 / 1 -1 1 | 18 3 17 / 1 0 2 / -1 2 -1 | 17 51 1 | 4079b08f5c28f5c2\012roll 0 0 | 5 34 3 6 / 0 1 3 2 / -1 2 2 1 | 153 9 1 3 | 40780ed4fdf3b645\012concat 2 | 2 2 9 / 1 2 0 / -1 1 1 | 9 1 4 / 2 0 1 / 2 1 -1 | 9 1 18 | 403b5020c49ba5e3\012roll 1 1 | 9 2 18 / 1 2 0 / 2 2 -1 | 0 1 9 | 4043b5810624dd2f\012concat 1 | 5 34 3 / 2 0 1 / -1 1 2 | 3 3 17 / 0 1 2 / 1 1 1 | 3 3 17 / 1 0 2 / 1 -1 1 | 187 17 1 | 4071954395810625\012roll 3 1 | 10 5 17 / 0 1 2 / 2 1 1 | 85 17 1 | 406abd70a3d70a3e\012concat 0 | 1 34 1 / 2 0 1 / 1 1 2 | 1 1 34 / 0 1 2 / 1 1 2 | 17 0 1 | 402f4ccccccccccd\012roll -9 1 | 34 3 3 5 / 3 0 2 1 / 1 2 -1 -1 | 1 45 5 15 | 40780b22d0e56042\012concat 0 | 10 5 / 0 1 / 2 1 | 5 2 / 1 0 / 2 1 | 1 5 / 0 1 / 1 1 | 5 1 | 403236c8b4395810\012roll -8 0 | 6 18 / 1 0 / 2 2 | 1 9 | 4029f22d0e560419\012concat 2 | 5 2 10 3 / 0 2 3 1 / 1 2 1 1 | 5 5 1 4 / 0 1 2 3 / 1 1 1 2 | 5 6 2 5 / 0 3 1 2 / 1 1 2 1 | 70 14 2 1 | 406642b020c49ba6\012roll 5 1 | 2 9 / 1 0 / 1 1 | 1 9 | 4021c20c49ba5e35\012concat 3 | 2 6 17 5 / 1 2 0 3 / 2 1 1 -1 | 2 17 1 6 / 3 1 0 2 / 2 1 1 -1 | 5 34 2 6 / 3 1 2 0 / 2 2 -1 -1 | 374 22 11 1 | 4081a49fbe76c8b4\012roll 3 2 | 9 3 3 / 2 1 0 / 1 1 -1 | 1 3 9 | 404488b439581062\012concat 0 | 6 9 / 0 1 / 2 1 | 2 9 / 0 1 / -1 1 | 6 9 / 0 1 / 2 1 | 9 1 | 40417c083126e978\012roll 4 0 | 17 18 / 0 1 / 1 2 | 9 1 | 4053100000000000\012concat 2 | 10 9 5 / 1 0 2 / -1 2 -1 | 9 10 2 / 0 1 2 / -1 2 1 | 35 7 1 | 4063fa76c8b43958\012roll 2 1 | 6 2 3 / 2 0 1 / 1 2 1 | 1 6 3 | 4020ff7ced916872\012concat 0 | 5 4 / 0 1 / 1 2 | 9 2 / 0 1 / 1 1 | 2 1 | 402a8ac083126e97\012roll 6 0 | 2 1 18 / 0 1 2 / 1 1 2 | 9 0 1 | 40215a9fbe76c8b4\012concat 1 | 1 5 / 0 1 / 1 1 | 1 1 / 0 1 / 1 -1 | 0 1 | 40040c49ba5e3540\012roll 6 0 | 9 2 9 / 1 2 0 / 2 1 -1 | 0 1 9 | 4043f1cac083126e\012concat 0 | 5 9 5 / 0 1 2 / 1 1 1 | 5 10 9 / 0 2 1 / 1 1 2 | 45 5 1 | 406c3b7ced916873\012roll 2 0 | 2 10 / 1 0 / 2 1 | 1 5 | 4011916872b020c5\012concat 1 | 1 2 9 / 0 2 1 / 1 1 1 | 2 1 9 / 1 2 0 / 1 -1 1 | 0 1 18 | 4031c20c49ba5e34\012roll 3 0 | 34 3 9 9 / 1 3 0 2 / 1 1 2 1 | 81 1 243 9 | 40a04305a1cac084\012concat 1 | 2 17 5 9 / 0 2 3 1 / 2 1 1 1 | 1 9 18 17 / 0 1 2 3 / 1 1 2 1 | 1 17 2 9 / 0 2 3 1 / -1 1 1 1 | 0 153 17 1 | 40934aef9db22d0e\012roll 2 1 | 1 3 17 / 2 1 0 / 1 1 -1 | 1 17 0 | 4039e5604189374d\012concat 1 | 1 17 3 / 2 0 1 / 1 -1 1 | 3 3 17 / 1 0 2 / 1 1 1 | 17 51 1 | 4059d7ced916872a\012roll -3 3 | 3 1 17 9 / 0 1 2 3 / 1 -1 1 1 | 153 0 9 1 | 406cf0ed916872b0\012concat 1 | 1 6 / 0 1 / 1 2 | 1 2 / 0 1 / -1 1 | 0 1 | 3fff4bc6a7ef9db2\012roll -5 0 | 9 2 2 / 0 2 1 / 1 -1 2 | 2 1 0 | 4022170a3d70a3d7\012concat 1 | 3 5 3 5 / 1 0 2 3 / 1 1 1 1 | 5 6 3 5 / 3 2 1 0 / 1 1 2 1 | 3 3 10 5 / 2 0 1 3 / 2 1 1 1 | 15 75 5 1 | 407561126e978d50\012roll -8 0 | 3 17 4 / 0 1 2 / 1 1 2 | 34 2 1 | 4049a7ced916872b\012concat 0 | 2 17 3 5 / 0 1 2 3 / -1 1 1 1 | 17 5 3 3 / 2 0 3 1 / 1 1 -1 1 | 5 6 1 17 / 2 3 1 0 / 1 1 2 1 | 255 15 5 1 | 4088072d0e560418\012roll 0 2 | 17 3 5 / 2 1 0 / 1 1 1 | 1 5 15 | 40600dfbe76c8b43\012concat 2 | 18 6 1 / 1 2 0 / 2 1 2 | 1 3 10 / 1 0 2 / 1 -1 2 | 14 0 1 | 4034a20c49ba5e35\012roll -4 2 | 17 9 5 / 0 2 1 / 1 1 -1 | 45 1 5 | 407810e560418937\012concat 0 | 5 2 / 0 1 / 1 1 | 2 3 / 1 0 / 1 1 | 2 1 | 401fe45a1cac0830\012roll 8 3 | 18 4 1 6 / 1 3 2 0 / 2 2 -1 2 | 3 1 0 6 | 40399126e978d4fd\012concat 1 | 1 9 / 0 1 / 1 1 | 3 1 / 1 0 / 1 -1 | 0 1 | 401890624dd2f1ab\012roll -9 2 | 5 6 2 17 / 0 1 2 3 / 1 2 1 1 | 102 34 17 1 | 407014d916872b02\012concat 1 | 9 3 1 9 / 3 2 1 0 / 1 1 1 1 | 9 5 3 9 / 0 1 2 3 / 1 -1 1 1 | 18 2 3 9 / 3 1 2 0 / -1 1 -1 2 | 216 27 9 1 | 408eab353f7ced92\012roll 5 0 | 9 5 / 1 0 / 1 1 | 1 5 | 40371645a1cac083\012concat 2 | 1 1 1 / 0 1 2 / -1 1 1 | 2 2 1 / 2 0 1 / -1 2 1 | 0 0 1 | 3feb645a1cac0831\012roll 7 0 | 1 5 2 / 0 1 2 / 1 1 2 | 0 1 0 | 3fffc28f5c28f5c3\012concat 0 | 1 9 / 0 1 / 1 -1 | 9 9 / 0 1 / 1 1 | 9 1 | 4046d33333333333\012roll -5 1 | 1 17 2 / 2 1 0 / 1 1 1 | 1 2 0 | 403115c28f5c28f6\012concat 1 | 9 3 / 1 0 / 1 1 | 3 3 / 0 1 / 1 1 | 3 2 / 0 1 / 1 1 | 14 1 | 40343916872b020c\012roll 2 0 | 34 1 9 / 0 1 2 / 2 1 1 | 9 0 1 | 40530322d0e56042\012concat 0 | 5 9 2 5 / 2 0 3 1 / 1 1 1 1 | 5 1 9 5 / 1 0 3 2 / 1 1 1 1 | 5 5 18 9 / 3 0 1 2 / 1 -1 1 2 | 45 540 9 1 | 4095374ccccccccc\012roll 0 0 | 3 17 / 0 1 / 1 -1 | 17 1 | 4039e5604189374c\012concat 0 | 18 5 9 / 0 1 2 / 2 1 1 | 9 5 1 / 2 1 0 / 1 1 1 | 45 9 1 | 406c4cfdf3b645a2\012roll 0 3 | 3 5 1 17 / 0 3 2 1 / 1 1 1 -1 | 85 1 0 17 | 40600dfbe76c8b44\012concat 3 | 2 9 10 1 / 3 2 1 0 / 1 2 1 2 | 1 18 1 5 / 0 3 1 2 / 1 1 2 -1 | 0 2 10 1 | 4047cc49ba5e353f\012roll 0 0 | 5 1 1 2 / 0 1 2 3 / 1 1 1 1 | 2 0 0 1 | 4014e45a1cac0832\012concat 0 | 1 3 9 6 / 3 0 1 2 / 2 1 -1 1 | 3 2 1 9 / 1 2 0 3 / 1 1 -1 1 | 9 1 3 9 / 0 1 2 3 / 1 1 1 -1 | 27 0 9 1 | 4067d2978d4fdf3b\012roll -2 1 | 5 17 2 / 0 1 2 / -1 1 2 | 17 1 0 | 40455a3d70a3d70b\012concat 0 | 6 3 2 / 2 0 1 / 2 2 1 | 3 3 18 / 2 1 0 / 2 1 -1 | 1 30 10 | 40465916872b020c\012roll 2 0 | 3 5 1 / 0 2 1 / -1 -1 1 | 5 0 1 | 401c916872b020c5\012concat 1 | 1 1 9 / 2 0 1 / -1 1 1 | 5 18 1 / 1 0 2 / 2 1 -1 | 9 1 3 / 0 2 1 / -1 1 1 | 9 1 0 | 40443851eb851eb8\012roll -5 1 | 2 5 / 1 0 / 1 1 | 1 5 | 4014e45a1cac0831\012concat 0 | 3 10 / 1 0 / 2 1 | 3 4 / 1 0 / 2 1 | 1 7 | 40236353f7ced916\012roll -8 1 | 17 17 17 / 0 1 2 / -1 1 1 | 289 17 1 | 40a35a147ae147ae\012concat 1 | 3 5 34 / 0 1 2 / 1 1 2 | 10 6 17 / 1 0 2 / 2 2 1 | 170 17 1 | 40705c4dd2f1a9fc\012roll 7 1 | 17 17 6 / 2 0 1 / 2 1 -1 | 1 51 3 | 407b4ca3d70a3d71\012concat 1 | 6 10 / 0 1 / 2 2 | 3 3 / 0 1 / -1 -1 | 8 1 | 40281eb851eb851f\012roll 2 1 | 5 1 34 3 / 2 3 1 0 / 2 1 1 -1 | 3 1 0 51 | 405f9820c49ba5e2\012concat 3 | 2 2 2 3 / 0 1 3 2 / -1 1 1 -1 | 2 4 5 6 / 0 1 3 2 / 1 2 2 1 | 6 1 4 2 / 2 3 0 1 / 2 1 2 1 | 48 24 1 3 | 40495df3b645a1ca\012roll 6 0 | 1 5 1 / 1 0 2 / 1 -1 1 | 1 0 0 | 40040c49ba5e3540\012concat 0 | 2 5 / 0 1 / -1 1 | 2 5 / 0 1 / 2 1 | 5 1 | 401eea7ef9db22d1\012roll -6 1 | 18 1 / 0 1 / 2 1 | 1 0 | 401079db22d0e560\012concat 2 | 2 9 3 / 0 1 2 / 1 -1 -1 | 18 9 4 / 2 0 1 / 2 2 1 | 108 12 1 | 405aaa5e353f7ced\012roll -1 0 | 9 3 6 / 0 2 1 / 1 2 1 | 9 1 3 | 4044622d0e560418\012concat 0 | 5 5 / 0 1 / 1 1 | 5 4 / 1 0 / 2 1 | 10 10 / 1 0 / 2 2 | 5 1 | 403f57ced916872b\012roll -1 1 | 34 2 3 / 0 2 1 / 2 -1 1 | 6 1 3 | 40497ccccccccccc\012concat 0 | 2 5 2 9 / 2 0 1 3 / 2 2 -1 1 | 5 2 5 18 / 0 1 2 3 / 1 2 1 2 | 5 1 5 9 / 0 1 2 3 / -1 1 -1 1 | 45 0 9 1 | 406f2d9999999999\012roll -5 3 | 5 18 1 17 / 1 2 0 3 / 2 1 1 1 | 17 0 153 1 | 40780ae978d4fdf4\012concat 0 | 17 3 / 1 0 / -1 1 | 34 9 / 1 0 / 1 2 | 17 1 / 1 0 / 1 1 | 1 13 | 405b9978d4fdf3b6\012roll 4 0 | 34 1 / 0 1 / 2 1 | 1 0 | 401f4ccccccccccd\012concat 1 | 2 34 / 1 0 / 2 2 | 2 17 / 1 0 / 1 1 | 1 17 | 4038e8f5c28f5c29\012roll -2 2 | 9 5 34 / 2 1 0 / 2 -1 1 | 1 17 85 | 40780ac8b4395810\012concat 1 | 2 3 17 / 1 0 2 / 1 1 1 | 3 6 34 / 0 1 2 / 1 2 2 | 85 17 1 | 40600d47ae147ae1\012roll -2 0 | 1 2 / 0 1 / 1 2 | 0 0 | 0000000000000000\012concat 1 | 17 9 9 / 0 1 2 / 1 1 1 | 10 18 17 / 2 0 1 / -1 2 2 | 126 9 1 | 4090da8d4fdf3b64\012roll -2 3 | 17 9 10 17 / 1 2 3 0 / 1 2 1 -1 | 85 17 1 765 | 40b9997e76c8b43a\012concat 2 | 2 3 2 / 1 0 2 / -1 1 -1 | 3 2 5 / 0 1 2 / 1 1 1 | 14 7 1 | 40353851eb851eb8\012roll 8 1 | 6 1 1 5 / 1 0 2 3 / -1 2 1 1 | 0 5 0 1 | 401f19999999999a\012"}
;
string_0_sysvq0asl const memoryOrders_0_ordmo475o = {
  .bytes_0 = 3612020424930848510ull, .more_0 = (&strlit_0_I7103575615734550827_ordmo475o)}
;
