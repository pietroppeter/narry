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
LongString_0_sysvq0asl const strlit_0_I11263303880482156024_ranshiv1u1 = {
  .fullLen_0 = IL64(38281), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "narry-reference 1\012numpy 2.5.5\012function random_randint\012case 0/int64/0..10/9\012tol 0\012in seed uint32 - : 0\012in low int64 - : 0\012in high int64 - : 10\012arg size ints 9\012arg dtype str int64\012out int64 9 : 5 0 3 3 7 9 3 5 2\012case 0/int64/0..1/9\012tol 0\012in seed uint32 - : 0\012in low int64 - : 0\012in high int64 - : 1\012arg size ints 9\012arg dtype str int64\012out int64 9 : 0 0 0 0 0 0 0 0 0\012case 0/int64/-5..5/9\012tol 0\012in seed uint32 - : 0\012in low int64 - : -5\012in high int64 - : 5\012arg size ints 9\012arg dtype str int64\012out int64 9 : 0 -5 -2 -2 2 4 -2 0 -3\012case 0/int64/0..2147483648/9\012tol 0\012in seed uint32 - : 0\012in low int64 - : 0\012in high int64 - : 2147483648\012arg size ints 9\012arg dtype str int64\012out int64 9 : 209652396 398764591 924231285 1478610112 441365315 1537364731 192771779 1491434855 1819583497\012case 0/int64/0..4294967296/9\012tol 0\012in seed uint32 - : 0\012in low int64 - : 0\012in high int64 - : 4294967296\012arg size ints 9\012arg dtype str int64\012out int64 9 : 2357136044 2546248239 3071714933 3626093760 2588848963 3684848379 2340255427 3638918503 1819583497\012case 0/int64/0..4294967297/9\012tol 0\012in seed uint32 - : 0\012in low int64 - : 0\012in high int64 - : 4294967297\012arg size ints 9\012arg dtype str int64\012out int64 9 : 2546248239 1277901399 243580376 1171049868 2051556033 3488238119 1686997841 602801999 2034131043\012case 0/int64/-4611686018427387904..4611686018427387904/9\012tol 0\012in seed uint32 - : 0\012in low int64 - : -4611686018427387904\012in high int64 - : 4611686018427387904\012arg size ints 9\012arg dtype str int64\012out int64 9 : -3711235831533098449 -642142871786238784 -2716036421228801285 -3783737528391729817 3203365596207111891 -1920414613809735950 3460373255228701271 2615250280207662552 3941382327821454732\012case 0/int64/0..1000003/9\012tol 0\012in seed uint32 - : 0\012in low int64 - : 0\012in high int64 - : 1000003\012arg size ints 9\012arg dtype str int64\012out int64 9 : 985772 305711 435829 117952 963395 152315 882371 359783 304137\012case 0/int64/-9223372036854775808..9223372036854775807/9\012tol 0\012in seed uint32 - : 0\012in low int64 - : -9223372036854775808\012in high int64 - : 9223372036854775807\012arg size ints 9\012arg dtype str int64\012out int64 9 : 900450186894289455 3969543146641149120 1895649597198586619 827948490035658087 -1408320422220276013 2691271404617651954 -1151312763198686633 7226936298635050456 8553068346248842636\012case 0/int64/1099511627776..1099511627779/9\012tol 0\012in seed uint32 - : 0\012in low int64 - : 1099511627776\012in high int64 - : 1099511627779\012arg size ints 9\012arg dtype str int64\012out int64 9 : 1099511627776 1099511627777 1099511627776 1099511627777 1099511627777 1099511627778 1099511627776 1099511627778 1099511627776\012case 0/int64/7..8/9\012tol 0\012in seed uint32 - : 0\012in low int64 - : 7\012in high int64 - : 8\012arg size ints 9\012arg dtype str int64\012out int64 9 : 7 7 7 7 7 7 7 7 7\012case 0/int64/0..4294967295/9\012tol 0\012in seed uint32 - : 0\012in low int64 - : 0\012in high int64 - : 4294967295\012arg size ints 9\012arg dtype str int64\012out int64 9 : 2357136044 2546248239 3071714933 3626093760 2588848963 3684848379 2340255427 3638918503 1819583497\012case 0/int64/0..10/one\012tol 0\012in seed uint32 - : 0\012in low int64 - : 0\012in high int64 - : 10\012arg size none\012arg dtype str int64\012out int64 - : 5\012case 0/int64/0..10/3x4\012tol 0\012in seed uint32 - : 0\012in low int64 - : 0\012in high int64 - : 10\012arg size ints 3,4\012arg dtype str int64\012out int64 3,4 : 5 0 3 3 7 9 3 5 2 4 7 6\012case 0/int32/0..10/9\012tol 0\012in seed uint32 - : 0\012in low int64 - : 0\012in high int64 - : 10\012arg size ints 9\012arg dtype str int32\012out int32 9 : 5 0 3 3 7 9 3 5 2\012case 0/int32/-2147483648..2147483648/9\012tol 0\012in seed uint32 - : 0\012in low int64 - : -2147483648\012in high int64 - : 2147483648\012arg size ints 9\012arg dtype str int32\012out int32 9 : 209652396 398764591 924231285 1478610112 441365315 1537364731 192771779 1491434855 -327900151\012case 0/int32/-7..100/9\012tol 0\012in seed uint32 - : 0\012in low int64 - : -7\012in high int64 - : 100\012arg size ints 9\012arg dtype str int32\012out int32 9 : 37 40 57 60 60 96 2 76 14\012case 0/int32/0..2147483648/9\012tol 0\012in seed uint32 - : 0\012in low int64 - : 0\012in high int64 - : 2147483648\012arg size ints 9\012arg dtype str int32\012out int32 9 : 209652396 398764591 924231285 1478610112 441365315 1537364731 192771779 1491434855 1819583497\012case 0/int32/5..6/9\012tol 0\012in seed uint32 - : 0\012in low int64 - : 5\012in high int64 - : 6\012arg size ints 9\012arg dtype str int32\012out int32 9 : 5 5 5 5 5 5 5 5 5\012case 0/int32/0..10/one\012tol 0\012in seed uint32 - : 0\012in low int64 - : 0\012in high int64 - : 10\012arg size none\012arg dtype str int32\012out int32 - : 5\012case 0/int32/0..10/3x4\012tol 0\012in seed uint32 - : 0\012in low int64 - : 0\012in high int64 - : 10\012arg size ints 3,4\012arg dtype str int32\012out int32 3,4 : 5 0 3 3 7 9 3 5 2 4 7 6\012case 0/int16/0..10/9\012tol 0\012in seed uint32 - : 0\012in low int64 - : 0\012in high int64 - : 10\012arg size ints 9\012arg dtype str int16\012out int16 9 : 4 5 6 0 1 3 2 3 7\012case 0/int16/-32768..32768/9\012tol 0\012in seed uint32 - : 0\012in low int64 - : -32768\012in high int64 - : 32768\012arg size ints 9\012arg dtype str int16\012out int16 9 : -30036 3199 10799 6084 9845 14102 19648 22561 13123\012case 0/int16/-300..300/9\012tol 0\012in seed uint32 - : 0\012in low int64 - : -300\012in high int64 - : 300\012arg size ints 9\012arg dtype str int16\012out int16 9 : -173 259 -108 -267 290 59 -71 -291 -184\012case 0/int16/0..32768/9\012tol 0\012in seed uint32 - : 0\012in low int64 - : 0\012in high int64 - : 32768\012arg size ints 9\012arg dtype str int16\012out int16 9 : 2732 3199 10799 6084 9845 14102 19648 22561 13123\012case 0/int16/0..10/one\012tol 0\012in seed uint32 - : 0\012in low int64 - : 0\012in high int64 - : 10\012arg size none\012arg dtype str int16\012out int16 - : 4\012case 0/int16/0..10/3x4\012tol 0\012in seed uint32 - : 0\012in low int64 - : 0\012in high int64 - : 10\012arg size ints 3,4\012arg dtype str int16\012out int16 3,4 : 4 5 6 0 1 3 2 3 7 5 9 4\012case 0/int8/0..10/9\012tol 0\012in seed uint32 - : 0\012in low int64 - : 0\012in high int64 - : 10\012arg size ints 9\012arg dtype str int8\012out int8 9 : 4 7 5 6 6 7 0 1 8\012case 0/int8/-128..128/9\012tol 0\012in seed uint32 - : 0\012in low int64 - : -128\012in high int64 - : 128\012arg size ints 9\012arg dtype str int8\012out int8 9 : 44 -118 -1 12 -81 42 68 23 -11\012case 0/int8/-3..4/9\012tol 0\012in seed uint32 - : 0\012in low int64 - : -3\012in high int64 - : 4\012arg size ints 9\012arg dtype str int8\012out int8 9 : 1 -1 1 -1 1 2 3 3 -3\012case 0/int8/0..127/9\012tol 0\012in seed uint32 - : 0\012in low int64 - : 0\012in high int64 - : 127\012arg size ints 9\012arg dtype str int8\012out int8 9 : 44 10 12 47 42 68 23 117 38\012case 0/int8/0..10/one\012tol 0\012in seed uint32 - : 0\012in low int64 - : 0\012in high int64 - : 10\012arg size none\012arg dtype str int8\012out int8 - : 4\012case 0/int8/0..10/3x4\012tol 0\012in seed uint32 - : 0\012in low int64 - : 0\012in high int64 - : 10\012arg size ints 3,4\012arg dtype str int8\012out int8 3,4 : 4 7 5 6 6 7 0 1 8 3 3 2\012case 0/uint8/0..10/9\012tol 0\012in seed uint32 - : 0\012in low int64 - : 0\012in high int64 - : 10\012arg size ints 9\012arg dtype str uint8\012out uint8 9 : 4 7 5 6 6 7 0 1 8\012case 0/uint8/0..256/9\012tol 0\012in seed uint32 - : 0\012in low int64 - : 0\012in high int64 - : 256\012arg size ints 9\012arg dtype str uint8\012out uint8 9 : 172 10 127 140 47 170 196 151 117\012case 0/uint8/0..200/9\012tol 0\012in seed uint32 - : 0\012in low int64 - : 0\012in high int64 - : 200\012arg size ints 9\012arg dtype str uint8\012out uint8 9 : 172 10 127 140 47 170 196 151 117\012case 0/uint8/250..256/9\012tol 0\012in seed uint32 - : 0\012in low int64 - : 250\012in high int64 - : 256\012arg size ints 9\012arg dtype str uint8\012out uint8 9 : 254 252 254 252 254 255 250 254 251\012case 0/uint8/0..10/one\012tol 0\012in seed uint32 - : 0\012in low int64 - : 0\012in high int64 - : 10\012arg size none\012arg dtype str uint8\012out uint8 - : 4\012case 0/uint8/0..10/3x4\012tol 0\012in seed uint32 - : 0\012in low int64 - : 0\012in high int64 - : 10\012arg size ints 3,4\012arg dtype str uint8\012out uint8 3,4 : 4 7 5 6 6 7 0 1 8 3 3 2\012case 0/uint16/0..10/9\012tol 0\012in seed uint32 - : 0\012in low int64 - : 0\012in high int64 - : 10\012arg size ints 9\012arg dtype str uint16\012out uint16 9 : 4 5 6 0 1 3 2 3 7\012case 0/uint16/0..65536/9\012tol 0\012in seed uint32 - : 0\012in low int64 - : 0\012in high int64 - : 65536\012arg size ints 9\012arg dtype str uint16\012out uint16 9 : 2732 35967 43567 38852 42613 46870 52416 55329 45891\012case 0/uint16/0..50000/9\012tol 0\012in seed uint32 - : 0\012in low int64 - : 0\012in high int64 - : 50000\012arg size ints 9\012arg dtype str uint16\012out uint16 9 : 2732 35967 43567 38852 42613 46870 45891 39502 21243\012case 0/uint16/0..10/one\012tol 0\012in seed uint32 - : 0\012in low int64 - : 0\012in high int64 - : 10\012arg size none\012arg dtype str uint16\012out uint16 - : 4\012case 0/uint16/0..10/3x4\012tol 0\012in seed uint32 - : 0\012in low int64 - : 0\012in high int64 - : 10\012arg size ints 3,4\012arg dtype str uint16\012out uint16 3,4 : 4 5 6 0 1 3 2 3 7 5 9 4\012case 0/uint32/0..10/9\012tol 0\012in seed uint32 - : 0\012in low int64 - : 0\012in high int64 - : 10\012arg size ints 9\012arg dtype str uint32\012out uint32 9 : 5 0 3 3 7 9 3 5 2\012case 0/uint32/0..4294967296/9\012tol 0\012in seed uint32 - : 0\012in low int64 - : 0\012in high int64 - : 4294967296\012arg size ints 9\012arg dtype str uint32\012out uint32 9 : 2357136044 2546248239 3071714933 3626093760 2588848963 3684848379 2340255427 3638918503 1819583497\012case 0/uint32/0..3000000000/9\012tol 0\012in seed uint32 - : 0\012in low int64 - : 0\012in high int64 - : 3000000000\012arg size ints 9\012arg dtype str uint32\012out uint32 9 : 2357136044 2546248239 2588848963 2340255427 1819583497 2678185683 2774094101 1650906866 1879422756\012case 0/uint32/2147483648..4294967296/9\012tol 0\012in seed uint32 - : 0\012in low int64 - : 2147483648\012in high int64 - : 4294967296\012arg size ints 9\012arg dtype str uint32\012out uint32 9 : 2357136044 2546248239 3071714933 3626093760 2588848963 3684848379 2340255427 3638918503 3967067145\012case 0/uint32/0..10/one\012tol 0\012in seed uint32 - : 0\012in low int64 - : 0\012in high int64 - : 10\012arg size none\012arg dtype str uint32\012out uint32 - : 5\012case 0/uint32/0..10/3x4\012tol 0\012in seed uint32 - : 0\012in low int64 - : 0\012in high int64 - : 10\012arg size ints 3,4\012arg dtype str uint32\012out uint32 3,4 : 5 0 3 3 7 9 3 5 2 4 7 6\012case 0/uint64/0..10/9\012tol 0\012in seed uint32 - : 0\012in low int64 - : 0\012in high int64 - : 10\012arg size ints 9\012arg dtype str uint64\012out uint64 9 : 5 0 3 3 7 9 3 5 2\012case 0/uint64/0..8589934592/9\012tol 0\012in seed uint32 - : 0\012in low int64 - : 0\012in high int64 - : 8589934592\012arg size ints 9\012arg dtype str uint64\012out uint64 9 : 2546248239 7921061056 7979815675 7933885799 6973152979 5945874162 1277901399 243580376 1171049868\012case 0/uint64/0..9223372036854775807/9\012tol 0\012in seed uint32 - : 0\012in low int64 - : 0\012in high int64 - : 9223372036854775807\012arg size ints 9\012arg dtype str uint64\012out uint64 9 : 900450186894289455 3969543146641149120 1895649597198586619 827948490035658087 7815051614634499795 2691271404617651954 8072059273656089175 7226936298635050456 8553068346248842636\012case 0/uint64/4611686018427387904..4611686018427387909/9\012tol 0\012in seed uint32 - : 0\012in low int64 - : 4611686018427387904\012in high int64 - : 4611686018427387909\012arg size ints 9\012arg dtype str uint64\012out uint64 9 : 4611686018427387908 4611686018427387904 4611686018427387907 4611686018427387907 4611686018427387907 4611686018427387905 4611686018427387907 4611686018427387906 4611686018427387908\012case 0/uint64/0..10/one\012tol 0\012in seed uint32 - : 0\012in low int64 - : 0\012in high int64 - : 10\012arg size none\012arg dtype str uint64\012out uint64 - : 5\012case 0/uint64/0..10/3x4\012tol 0\012in seed uint32 - : 0\012in low int64 - : 0\012in high int64 - : 10\012arg size ints 3,4\012arg dtype str uint64\012out uint64 3,4 : 5 0 3 3 7 9 3 5 2 4 7 6\012case 0/bool/0..2/9\012tol 0\012in seed uint32 - : 0\012in low int64 - : 0\012in high int64 - : 2\012arg size ints 9\012arg dtype str bool\012out bool 9 : 0 0 1 1 0 1 0 1 0\012case 0/bool/0..1/9\012tol 0\012in seed uint32 - : 0\012in low int64 - : 0\012in high int64 - : 1\012arg size ints 9\012arg dtype str bool\012out bool 9 : 0 0 0 0 0 0 0 0 0\012case 0/bool/1..2/9\012tol 0\012in seed uint32 - : 0\012in low int64 - : 1\012in high int64 - : 2\012arg size ints 9\012arg dtype str bool\012out bool 9 : 1 1 1 1 1 1 1 1 1\012case 0/bool/0..2/one\012tol 0\012in seed uint32 - : 0\012in low int64 - : 0\012in high int64 - : 2\012arg size none\012arg dtype str bool\012out bool - : 0\012case 0/bool/0..2/3x4\012tol 0\012in seed uint32 - : 0\012in low int64 - : 0\012in high int64 - : 2\012arg size ints 3,4\012arg dtype str bool\012out bool 3,4 : 0 0 1 1 0 1 0 1 0 1 0 1\012case 42/int64/0..10/9\012tol 0\012in seed uint32 - : 42\012in low int64 - : 0\012in high int64 - : 10\012arg size ints 9\012arg dtype str int64\012out int64 9 : 6 3 7 4 6 9 2 6 7\012case 42/int64/0..1/9\012tol 0\012in seed uint32 - : 42\012in low int64 - : 0\012in high int64 - : 1\012arg size ints 9\012arg dtype str int64\012out int64 9 : 0 0 0 0 0 0 0 0 0\012case 42/int64/-5..5/9\012tol 0\012in seed uint32 - : 42\012in low int64 - : -5\012in high int64 - : 5\012arg size ints 9\012arg dtype str int64\012out int64 9 : 1 -2 2 -1 1 4 -3 1 2\012case 42/int64/0..2147483648/9\012tol 0\012in seed uint32 - : 42\012in low int64 - : 0\012in high int64 - : 2147483648\012arg size ints 9\012arg dtype str int64\012out int64 9 : 1608637542 1273642419 1935803228 787846414 996406378 1201263687 423734972 415968276 670094950\012case 42/int64/0..4294967296/9\012tol 0\012in seed uint32 - : 42\012in low int64 - : 0\012in high int64 - : 4294967296\012arg size ints 9\012arg dtype str int64\012out int64 9 : 1608637542 3421126067 4083286876 787846414 3143890026 3348747335 2571218620 2563451924 670094950\012case 42/int64/0..4294967297/9\012tol 0\012in seed uint32 - : 42\012in low int64 - : 0\012in high int64 - : 4294967297\012arg size ints 9\012arg dtype str int64\012out int64 9 : 3421126067 787846414 3348747335 2563451924 1914837113 429389014 1972458954 2652062880 2253890010\012case 42/int64/-4611686018427387904..4611686018427387904/9\012tol 0\012in seed uint32 - : 42\012in low int64 - : -4611686018427387904\012in high int64 - : 4611686018427387904\012arg size ints 9\012arg dtype str int64\012out int64 9 : 2297359619001564595 3702525538111689998 -332153208042826681 -2791758168952460268 -1733650121047795591 -1734094960886025002 -3540232508080564790 2143071682933157236 -2746443280927233177\012case 42/int64/0..1000003/9\012tol 0\012in seed uint32 - : 42\012in low int64 - : 0\012in high int64 - : 1000003\012arg size ints 9\012arg dtype str int64\012out int64 9 : 121958 671155 131932 365838 259178 644167 110268 732180 54886\012case 42/int64/-9223372036854775808..9223372036854775807/9\012tol 0\012in seed uint32 - : 42\012in low int64 - : -9223372036854775808\012in high int64 - : 9223372036854775807\012arg size ints 9\012arg dtype str int64\012out int64 9 : -2314326399425823309 8314211556539077902 4279532810384561223 1819927849474927636 -6345336139475183495 -6345780979313412906 -8151918526507952694 6754757701360545140 1865242737500154727\012case 42/int64/1099511627776..1099511627779/9\012tol 0\012in seed uint32 - : 42\012in low int64 - : 1099511627776\012in high int64 - : 1099511627779\012arg size ints 9\012arg dtype str int64\012out int64 9 : 1099511627778 1099511627776 1099511627778 1099511627778 1099511627776 1099511627776 1099511627778 1099511627777 1099511627778\012case 42/int64/7..8/9\012tol 0\012in seed uint32 - : 42\012in low int64 - : 7\012in high int64 - : 8\012arg size ints 9\012arg dtype str int64\012out int64 9 : 7 7 7 7 7 7 7 7 7\012case 42/int64/0..4294967295/9\012tol 0\012in seed uint32 - : 42\012in low int64 - : 0\012in high int64 - : 4294967295\012arg size ints 9\012arg dtype str int64\012out int64 9 : 1608637542 3421126067 4083286876 787846414 3143890026 3348747335 2571218620 2563451924 670094950\012case 42/int64/0..10/one\012tol 0\012in seed uint32 - : 42\012in low int64 - : 0\012in high int64 - : 10\012arg size none\012arg dtype str int64\012out int64 - : 6\012case 42/int64/0..10/3x4\012tol 0\012in seed uint32 - : 42\012in low int64 - : 0\012in high int64 - : 10\012arg size ints 3,4\012arg dtype str int64\012out int64 3,4 : 6 3 7 4 6 9 2 6 7 4 3 7\012case 42/int32/0..10/9\012tol 0\012in seed uint32 - : 42\012in low int64 - : 0\012in high int64 - : 10\012arg size ints 9\012arg dtype str int32\012out int32 9 : 6 3 7 4 6 9 2 6 7\012case 42/int32/-2147483648..2147483648/9\012tol 0\012in seed uint32 - : 42\012in low int64 - : -2147483648\012in high int64 - : 2147483648\012arg size ints 9\012arg dtype str int32\012out int32 9 : -538846106 1273642419 1935803228 -1359637234 996406378 1201263687 423734972 415968276 -1477388698\012case 42/int32/-7..100/9\012tol 0\012in seed uint32 - : 42\012in low int64 - : -7\012in high int64 - : 100\012arg size ints 9\012arg dtype str int32\012out int32 9 : 95 44 85 7 99 64 53 13 95\012case 42/int32/0..2147483648/9\012tol 0\012in seed uint32 - : 42\012in low int64 - : 0\012in high int64 - : 2147483648\012arg size ints 9\012arg dtype str int32\012out int32 9 : 1608637542 1273642419 1935803228 787846414 996406378 1201263687 423734972 415968276 670094950\012case 42/int32/5..6/9\012tol 0\012in seed uint32 - : 42\012in low int64 - : 5\012in high int64 - : 6\012arg size ints 9\012arg dtype str int32\012out int32 9 : 5 5 5 5 5 5 5 5 5\012case 42/int32/0..10/one\012tol 0\012in seed uint32 - : 42\012in low int64 - : 0\012in high int64 - : 10\012arg size none\012arg dtype str int32\012out int32 - : 6\012case 42/int32/0..10/3x4\012tol 0\012in seed uint32 - : 42\012in low int64 - : 0\012in high int64 - : 10\012arg size ints 3,4\012arg dtype str int32\012out int32 3,4 : 6 3 7 4 6 9 2 6 7 4 3 7\012case 42/int16/0..10/9\012tol 0\012in seed uint32 - : 42\012in low int64 - : 0\012in high int64 - : 10\012arg size ints 9\012arg dtype str int16\012out int16 9 : 6 1 3 2 5 3 7 9 1\012case 42/int16/-32768..32768/9\012tol 0\012in seed uint32 - : 42\012in low int64 - : -32768\012in high int64 - : 32768\012arg size ints 9\012arg dtype str int16\012out int16 9 : 23654 -8223 -16973 19434 -31908 29538 5390 -20747 29802\012case 42/int16/-300..300/9\012tol 0\012in seed uint32 - : 42\012in low int64 - : -300\012in high int64 - : 300\012arg size ints 9\012arg dtype str int16\012out int16 9 : -198 135 -30 -194 -229 21 -280 -97 -179\012case 42/int16/0..32768/9\012tol 0\012in seed uint32 - : 42\012in low int64 - : 0\012in high int64 - : 32768\012arg size ints 9\012arg dtype str int16\012out int16 9 : 23654 24545 15795 19434 860 29538 5390 12021 29802\012case 42/int16/0..10/one\012tol 0\012in seed uint32 - : 42\012in low int64 - : 0\012in high int64 - : 10\012arg size none\012arg dtype str int16\012out int16 - : 6\012case 42/int16/0..10/3x4\012tol 0\012in seed uint32 - : 42\012in low int64 - : 0\012in high int64 - : 10\012arg size ints 3,4\012arg dtype str int16\012out int16 3,4 : 6 1 3 2 5 3 7 9 1 4 6 0\012case 42/int8/0..10/9\012tol 0\012in seed uint32 - : 42\012in low int64 - : 0\012in high int64 - : 10\012arg size ints 9\012arg dtype str int8\012out int8 9 : 6 1 3 3 2 3 5 5 4\012case 42/int8/-128..128/9\012tol 0\012in seed uint32 - : 42\012in low int64 - : -128\012in high int64 - : 128\012arg size ints 9\012arg dtype str int8\012out int8 9 : -26 92 97 -33 51 -67 106 75 -36\012case 42/int8/-3..4/9\012tol 0\012in seed uint32 - : 42\012in low int64 - : -3\012in high int64 - : 4\012arg size ints 9\012arg dtype str int8\012out int8 9 : 3 1 -2 0 2 -1 0 1 0\012case 42/int8/0..127/9\012tol 0\012in seed uint32 - : 42\012in low int64 - : 0\012in high int64 - : 127\012arg size ints 9\012arg dtype str int8\012out int8 9 : 102 92 97 95 51 61 106 75 92\012case 42/int8/0..10/one\012tol 0\012in seed uint32 - : 42\012in low int64 - : 0\012in high int64 - : 10\012arg size none\012arg dtype str int8\012out int8 - : 6\012case 42/int8/0..10/3x4\012tol 0\012in seed uint32 - : 42\012in low int64 - : 0\012in high int64 - : 10\012arg size ints 3,4\012arg dtype str int8\012out int8 3,4 : 6 1 3 3 2 3 5 5 4 3 7 4\012case 42/uint8/0..10/9\012tol 0\012in seed uint32 - : 42\012in low int64 - : 0\012in high int64 - : 10\012arg size ints 9\012arg dtype str uint8\012out uint8 9 : 6 1 3 3 2 3 5 5 4\012case 42/uint8/0..256/9\012tol 0\012in seed uint32 - : 42\012in low int64 - : 0\012in high int64 - : 256\012arg size ints 9\012arg dtype str uint8\012out uint8 9 : 102 220 225 95 179 61 234 203 92\012case 42/uint8/0..200/9\012tol 0\012in seed uint32 - : 42\012in low int64 - : 0\012in high int64 - : 200\012arg size ints 9\012arg dtype str uint8\012out uint8 9 : 102 95 179 61 92 3 98 14 149\012case 42/uint8/250..256/9\012tol 0\012in seed uint32 - : 42\012in low int64 - : 250\012in high int64 - : 256\012arg size ints 9\012arg dtype str uint8\012out uint8 9 : 254 251 253 255 252 253 254 253 252\012case 42/uint8/0..10/one\012tol 0\012in seed uint32 - : 42\012in low int64 - : 0\012in high int64 - : 10\012arg size none\012arg dtype str uint8\012out uint8 - : 6\012case 42/uint8/0..10/3x4\012tol 0\012in seed uint32 - : 42\012in low int64 - : 0\012in high int64 - : 10\012arg size ints 3,4\012arg dtype str uint8\012out uint8 3,4 : 6 1 3 3 2 3 5 5 4 3 7 4\012case 42/uint16/0..10/9\012tol 0\012in seed uint32 - : 42\012in low int64 - : 0\012in high int64 - : 10\012arg size ints 9\012arg dtype str uint16\012out uint16 9 : 6 1 3 2 5 3 7 9 1\012case 42/uint16/0..65536/9\012tol 0\012in seed uint32 - : 42\012in low int64 - : 0\012in high int64 - : 65536\012arg size ints 9\012arg dtype str uint16\012out uint16 9 : 56422 24545 15795 52202 860 62306 38158 12021 62570\012case 42/uint16/0..50000/9\012tol 0\012in seed uint32 - : 42\012in low int64 - : 0\012in high int64 - : 50000\012arg size ints 9\012arg dtype str uint16\012out uint16 9 : 24545 15795 860 38158 12021 47971 44732 39233 11284\012case 42/uint16/0..10/one\012tol 0\012in seed uint32 - : 42\012in low int64 - : 0\012in high int64 - : 10\012arg size none\012arg dtype str uint16\012out uint16 - : 6\012case 42/uint16/0..10/3x4\012tol 0\012in seed uint32 - : 42\012in low int64 - : 0\012in high int64 - : 10\012arg size ints 3,4\012arg dtype str uint16\012out uint16 3,4 : 6 1 3 2 5 3 7 9 1 4 6 0\012case 42/uint32/0..10/9\012tol 0\012in seed uint32 - : 42\012in low int64 - : 0\012in high int64 - : 10\012arg size ints 9\012arg dtype str uint32\012out uint32 9 : 6 3 7 4 6 9 2 6 7\012case 42/uint32/0..4294967296/9\012tol 0\012in seed uint32 - : 42\012in low int64 - : 0\012in high int64 - : 4294967296\012arg size ints 9\012arg dtype str uint32\012out uint32 9 : 1608637542 3421126067 4083286876 787846414 3143890026 3348747335 2571218620 2563451924 670094950\012case 42/uint32/0..3000000000/9\012tol 0\012in seed uint32 - : 42\012in low int64 - : 0\012in high int64 - : 3000000000\012arg size ints 9\012arg dtype str uint32\012out uint32 9 : 1608637542 787846414 2571218620 2563451924 670094950 1914837113 669991378 429389014 249467210\012case 42/uint32/2147483648..4294967296/9\012tol 0\012in seed uint32 - : 42\012in low int64 - : 2147483648\012in high int64 - : 4294967296\012arg size ints 9\012arg dtype str uint32\012out uint32 9 : 3756121190 3421126067 4083286876 2935330062 3143890026 3348747335 2571218620 2563451924 2817578598\012case 42/uint32/0..10/one\012tol 0\012in seed uint32 - : 42\012in low int64 - : 0\012in high int64 - : 10\012arg size none\012arg dtype str uint32\012out uint32 - : 6\012case 42/uint32/0..10/3x4\012tol 0\012in seed uint32 - : 42\012in low int64 - : 0\012in high int64 - : 10\012arg size ints 3,4\012arg dtype str uint32\012out uint32 3,4 : 6 3 7 4 6 9 2 6 7 4 3 7\012case 42/uint64/0..10/9\012tol 0\012in seed uint32 - : 42\012in low int64 - : 0\012in high int64 - : 10\012arg size ints 9\012arg dtype str uint64\012out uint64 9 : 6 3 7 4 6 9 2 6 7\012case 42/uint64/0..8589934592/9\012tol 0\012in seed uint32 - : 42\012in low int64 - : 0\012in high int64 - : 8589934592\012arg size ints 9\012arg dtype str uint64\012out uint64 9 : 3421126067 787846414 3348747335 2563451924 1914837113 429389014 1972458954 5728234868 4908575591\012case 42/uint64/0..9223372036854775807/9\012tol 0\012in seed uint32 - : 42\012in low int64 - : 0\012in high int64 - : 9223372036854775807\012arg size ints 9\012arg dtype str uint64\012out uint64 9 : 6909045637428952499 8314211556539077902 4279532810384561223 1819927849474927636 2878035897379592313 2877591057541362902 1071453510346823114 6754757701360545140 1865242737500154727\012case 42/uint64/4611686018427387904..4611686018427387909/9\012tol 0\012in seed uint32 - : 42\012in low int64 - : 4611686018427387904\012in high int64 - : 4611686018427387909\012arg size ints 9\012arg dtype str uint64\012out uint64 9 : 4611686018427387907 4611686018427387908 4611686018427387906 4611686018427387908 4611686018427387908 4611686018427387905 4611686018427387906 4611686018427387906 4611686018427387906\012case 42/uint64/0..10/one\012tol 0\012in seed uint32 - : 42\012in low int64 - : 0\012in high int64 - : 10\012arg size none\012arg dtype str uint64\012out uint64 - : 6\012case 42/uint64/0..10/3x4\012tol 0\012in seed uint32 - : 42\012in low int64 - : 0\012in high int64 - : 10\012arg size ints 3,4\012arg dtype str uint64\012out uint64 3,4 : 6 3 7 4 6 9 2 6 7 4 3 7\012case 42/bool/0..2/9\012tol 0\012in seed uint32 - : 42\012in low int64 - : 0\012in high int64 - : 2\012arg size ints 9\012arg dtype str bool\012out bool 9 : 0 1 1 0 0 1 1 0 0\012case 42/bool/0..1/9\012tol 0\012in seed uint32 - : 42\012in low int64 - : 0\012in high int64 - : 1\012arg size ints 9\012arg dtype str bool\012out bool 9 : 0 0 0 0 0 0 0 0 0\012case 42/bool/1..2/9\012tol 0\012in seed uint32 - : 42\012in low int64 - : 1\012in high int64 - : 2\012arg size ints 9\012arg dtype str bool\012out bool 9 : 1 1 1 1 1 1 1 1 1\012case 42/bool/0..2/one\012tol 0\012in seed uint32 - : 42\012in low int64 - : 0\012in high int64 - : 2\012arg size none\012arg dtype str bool\012out bool - : 0\012case 42/bool/0..2/3x4\012tol 0\012in seed uint32 - : 42\012in low int64 - : 0\012in high int64 - : 2\012arg size ints 3,4\012arg dtype str bool\012out bool 3,4 : 0 1 1 0 0 1 1 0 0 0 1 1\012case array3/int64/0..10/9\012tol 0\012in seed int64 3 : 1 2 3\012in low int64 - : 0\012in high int64 - : 10\012arg size ints 9\012arg dtype str int64\012out int64 9 : 9 3 5 5 9 3 3 5 8\012case array3/int64/0..1/9\012tol 0\012in seed int64 3 : 1 2 3\012in low int64 - : 0\012in high int64 - : 1\012arg size ints 9\012arg dtype str int64\012out int64 9 : 0 0 0 0 0 0 0 0 0\012case array3/int64/-5..5/9\012tol 0\012in seed int64 3 : 1 2 3\012in low int64 - : -5\012in high int64 - : 5\012arg size ints 9\012arg dtype str int64\012out int64 9 : 4 -2 0 0 4 -2 -2 0 3\012case array3/int64/0..2147483648/9\012tol 0\012in seed int64 3 : 1 2 3\012in low int64 - : 0\012in high int64 - : 2147483648\012arg size ints 9\012arg dtype str int64\012out int64 9 : 471850590 1552691353 1660851139 392716381 2045850693 734748445 1707929498 1874344021 126555321\012case array3/int64/0..4294967296/9\012tol 0\012in seed int64 3 : 1 2 3\012in low int64 - : 0\012in high int64 - : 4294967296\012arg size ints 9\012arg dtype str int64\012out int64 9 : 2619334238 1552691353 3808334787 2540200029 2045850693 2882232093 3855413146 1874344021 126555321\012case array3/int64/0..4294967297/9\012tol 0\012in seed int64 3 : 1 2 3\012in low int64 - : 0\012in high int64 - : 4294967297\012arg size ints 9\012arg dtype str int64\012out int64 9 : 1552691353 1874344021 3831596684 1477131780 3024146607 3852602024 2324713707 2070086234 1925995436\012case array3/int64/-4611686018427387904..4611686018427387904/9\012tol 0\012in seed int64 3 : 1 2 3\012in low int64 - : -4611686018427387904\012in high int64 - : 4611686018427387904\012arg size ints 9\012arg dtype str int64\012out int64 9 : -2585103164226391911 2521615309642162269 4175175803388780317 2723815321230653525 -4068135051314152493 3010006938493748876 -2855617604256134813 3735393691652833576 -3030843503165096444\012case array3/int64/0..1000003/9\012tol 0\012in seed int64 3 : 1 2 3\012in low int64 - : 0\012in high int64 - : 1000003\012arg size ints 9\012arg dtype str int64\012out int64 9 : 798873 955331 548957 78917 745245 847770 538709 726201 703443\012case array3/int64/-9223372036854775808..9223372036854775807/9\012tol 0\012in seed int64 3 : 1 2 3\012in low int64 - : -9223372036854775808\012in high int64 - : 9223372036854775807\012arg size ints 9\012arg dtype str int64\012out int64 9 : 2026582854200995993 7133301328069550173 -436510215038607587 7335501339658041429 -8679821069741540397 7621692956921136780 1756068414171253091 8347079710080221480 1580842515262291460\012case array3/int64/1099511627776..1099511627779/9\012tol 0\012in seed int64 3 : 1 2 3\012in low int64 - : 1099511627776\012in high int64 - : 1099511627779\012arg size ints 9\012arg dtype str int64\012out int64 9 : 1099511627778 1099511627777 1099511627777 1099511627777 1099511627777 1099511627778 1099511627777 1099511627777 1099511627776\012case array3/int64/7..8/9\012tol 0\012in seed int64 3 : 1 2 3\012in low int64 - : 7\012in high int64 - : 8\012arg size ints 9\012arg dtype str int64\012out int64 9 : 7 7 7 7 7 7 7 7 7\012case array3/int64/0..4294967295/9\012tol 0\012in seed int64 3 : 1 2 3\012in low int64 - : 0\012in high int64 - : 4294967295\012arg size ints 9\012arg dtype str int64\012out int64 9 : 2619334238 1552691353 3808334787 2540200029 2045850693 2882232093 3855413146 1874344021 126555321\012case array3/int64/0..10/one\012tol 0\012in seed int64 3 : 1 2 3\012in low int64 - : 0\012in high int64 - : 10\012arg size none\012arg dtype str int64\012out int64 - : 9\012case array3/int64/0..10/3x4\012tol 0\012in seed int64 3 : 1 2 3\012in low int64 - : 0\012in high int64 - : 10\012arg size ints 3,4\012arg dtype str int64\012out int64 3,4 : 9 3 5 5 9 3 3 5 8 4 4 8\012case array3/int32/0..10/9\012tol 0\012in seed int64 3 : 1 2 3\012in low int64 - : 0\012in high int64 - : 10\012arg size ints 9\012arg dtype str int32\012out int32 9 : 9 3 5 5 9 3 3 5 8\012case array3/int32/-2147483648..2147483648/9\012tol 0\012in seed int64 3 : 1 2 3\012in low int64 - : -2147483648\012in high int64 - : 2147483648\012arg size ints 9\012arg dtype str int32\012out int32 9 : 471850590 -594792295 1660851139 392716381 -101632955 734748445 1707929498 -273139627 -2020928327\012case array3/int32/-7..100/9\012tol 0\012in seed int64 3 : 1 2 3\012in low int64 - : -7\012in high int64 - : 100\012arg size ints 9\012arg dtype str int32\012out int32 9 : 87 18 60 86 62 22 19 78 50\012case array3/int32/0..2147483648/9\012tol 0\012in seed int64 3 : 1 2 3\012in low int64 - : 0\012in high int64 - : 2147483648\012arg size ints 9\012arg dtype str int32\012out int32 9 : 471850590 1552691353 1660851139 392716381 2045850693 734748445 1707929498 1874344021 126555321\012case array3/int32/5..6/9\012tol 0\012in seed int64 3 : 1 2 3\012in low int64 - : 5\012in high int64 - : 6\012arg size ints 9\012arg dtype str int32\012out int32 9 : 5 5 5 5 5 5 5 5 5\012case array3/int32/0..10/one\012tol 0\012in seed int64 3 : 1 2 3\012in low int64 - : 0\012in high int64 - : 10\012arg size none\012arg dtype str int32\012out int32 - : 9\012case array3/int32/0..10/3x4\012tol 0\012in seed int64 3 : 1 2 3\012in low int64 - : 0\012in high int64 - : 10\012arg size ints 3,4\012arg dtype str int32\012out int32 3,4 : 9 3 5 5 9 3 3 5 8 4 4 8\012case array3/int16/0..10/9\012tol 0\012in seed int64 3 : 1 2 3\012in low int64 - : 0\012in high int64 - : 10\012arg size ints 9\012arg dtype str int16\012out int16 9 : 9 3 8 5 1 5 8 9 3\012case array3/int16/-32768..32768/9\012tol 0\012in seed int64 3 : 1 2 3\012in low int64 - : -32768\012in high int64 - : 32768\012arg size ints 9\012arg dtype str int16\012out int16 9 : 24158 7199 -20327 -9076 5059 25342 -8099 5992 -19387\012case array3/int16/-300..300/9\012tol 0\012in seed int64 3 : 1 2 3\012in low int64 - : -300\012in high int64 - : 300\012arg size ints 9\012arg dtype str int16\012out int16 9 : -269 -147 -160 -207 -231 197 160 -215 -115\012case array3/int16/0..32768/9\012tol 0\012in seed int64 3 : 1 2 3\012in low int64 - : 0\012in high int64 - : 32768\012arg size ints 9\012arg dtype str int16\012out int16 9 : 24158 7199 12441 23692 5059 25342 24669 5992 13381\012case array3/int16/0..10/one\012tol 0\012in seed int64 3 : 1 2 3\012in low int64 - : 0\012in high int64 - : 10\012arg size none\012arg dtype str int16\012out int16 - : 9\012case array3/int16/0..10/3x4\012tol 0\012in seed int64 3 : 1 2 3\012in low int64 - : 0\012in high int64 - : 10\012arg size ints 3,4\012arg dtype str int16\012out int16 3,4 : 9 3 8 5 1 5 8 9 3 5 1 3\012case array3/int8/0..10/9\012tol 0\012in seed int64 3 : 1 2 3\012in low int64 - : 0\012in high int64 - : 10\012arg size ints 9\012arg dtype str int8\012out int8 9 : 9 0 3 3 2 0 8 7 5\012case array3/int8/-128..128/9\012tol 0\012in seed int64 3 : 1 2 3\012in low int64 - : -128\012in high int64 - : 128\012arg size ints 9\012arg dtype str int8\012out int8 9 : -34 94 -97 28 25 -80 12 -36 67\012case array3/int8/-3..4/9\012tol 0\012in seed int64 3 : 1 2 3\012in low int64 - : -3\012in high int64 - : 4\012arg size ints 9\012arg dtype str int8\012out int8 9 : 3 3 1 -2 -3 1 1 0 0\012case array3/int8/0..127/9\012tol 0\012in seed int64 3 : 1 2 3\012in low int64 - : 0\012in high int64 - : 127\012arg size ints 9\012arg dtype str int8\012out int8 9 : 94 94 31 28 25 48 12 92 67\012case array3/int8/0..10/one\012tol 0\012in seed int64 3 : 1 2 3\012in low int64 - : 0\012in high int64 - : 10\012arg size none\012arg dtype str int8\012out int8 - : 9\012case array3/int8/0..10/3x4\012tol 0\012in seed int64 3 : 1 2 3\012in low int64 - : 0\012in high int64 - : 10\012arg size ints 3,4\012arg dtype str int8\012out int8 3,4 : 9 0 3 3 2 0 8 7 5 4 1 9\012case array3/uint8/0..10/9\012tol 0\012in seed int64 3 : 1 2 3\012in low int64 - : 0\012in high int64 - : 10\012arg size ints 9\012arg dtype str uint8\012out uint8 9 : 9 0 3 3 2 0 8 7 5\012case array3/uint8/0..256/9\012tol 0\012in seed int64 3 : 1 2 3\012in low int64 - : 0\012in high int64 - : 256\012arg size ints 9\012arg dtype str uint8\012out uint8 9 : 94 222 31 156 153 48 140 92 195\012case array3/uint8/0..200/9\012tol 0\012in seed int64 3 : 1 2 3\012in low int64 - : 0\012in high int64 - : 200\012arg size ints 9\012arg dtype str uint8\012out uint8 9 : 94 31 156 153 48 140 92 195 147\012case array3/uint8/250..256/9\012tol 0\012in seed int64 3 : 1 2 3\012in low int64 - : 250\012in high int64 - : 256\012arg size ints 9\012arg dtype str uint8\012out uint8 9 : 254 251 250 254 254 253 253 252 255\012case array3/uint8/0..10/one\012tol 0\012in seed int64 3 : 1 2 3\012in low int64 - : 0\012in high int64 - : 10\012arg size none\012arg dtype str uint8\012out uint8 - : 9\012case array3/uint8/0..10/3x4\012tol 0\012in seed int64 3 : 1 2 3\012in low int64 - : 0\012in high int64 - : 10\012arg size ints 3,4\012arg dtype str uint8\012out uint8 3,4 : 9 0 3 3 2 0 8 7 5 4 1 9\012case array3/uint16/0..10/9\012tol 0\012in seed int64 3 : 1 2 3\012in low int64 - : 0\012in high int64 - : 10\012arg size ints 9\012arg dtype str uint16\012out uint16 9 : 9 3 8 5 1 5 8 9 3\012case array3/uint16/0..65536/9\012tol 0\012in seed int64 3 : 1 2 3\012in low int64 - : 0\012in high int64 - : 65536\012arg size ints 9\012arg dtype str uint16\012out uint16 9 : 56926 39967 12441 23692 37827 58110 24669 38760 13381\012case array3/uint16/0..50000/9\012tol 0\012in seed int64 3 : 1 2 3\012in low int64 - : 0\012in high int64 - : 50000\012arg size ints 9\012arg dtype str uint16\012out uint16 9 : 39967 12441 23692 37827 24669 38760 13381 31217 24349\012case array3/uint16/0..10/one\012tol 0\012in seed int64 3 : 1 2 3\012in low int64 - : 0\012in high int64 - : 10\012arg size none\012arg dtype str uint16\012out uint16 - : 9\012case array3/uint16/0..10/3x4\012tol 0\012in seed int64 3 : 1 2 3\012in low int64 - : 0\012in high int64 - : 10\012arg size ints 3,4\012arg dtype str uint16\012out uint16 3,4 : 9 3 8 5 1 5 8 9 3 5 1 3\012case array3/uint32/0..10/9\012tol 0\012in seed int64 3 : 1 2 3\012in low int64 - : 0\012in high int64 - : 10\012arg size ints 9\012arg dtype str uint32\012out uint32 9 : 9 3 5 5 9 3 3 5 8\012case array3/uint32/0..4294967296/9\012tol 0\012in seed int64 3 : 1 2 3\012in low int64 - : 0\012in high int64 - : 4294967296\012arg size ints 9\012arg dtype str uint32\012out uint32 9 : 2619334238 1552691353 3808334787 2540200029 2045850693 2882232093 3855413146 1874344021 126555321\012case array3/uint32/0..3000000000/9\012tol 0\012in seed int64 3 : 1 2 3\012in low int64 - : 0\012in high int64 - : 3000000000\012arg size ints 9\012arg dtype str uint32\012out uint32 9 : 2619334238 1552691353 2540200029 2045850693 2882232093 1874344021 126555321 2283453395 2556350187\012case array3/uint32/2147483648..4294967296/9\012tol 0\012in seed int64 3 : 1 2 3\012in low int64 - : 2147483648\012in high int64 - : 4294967296\012arg size ints 9\012arg dtype str uint32\012out uint32 9 : 2619334238 3700175001 3808334787 2540200029 4193334341 2882232093 3855413146 4021827669 2274038969\012case array3/uint32/0..10/one\012tol 0\012in seed int64 3 : 1 2 3\012in low int64 - : 0\012in high int64 - : 10\012arg size none\012arg dtype str uint32\012out uint32 - : 9\012case array3/uint32/0..10/3x4\012tol 0\012in seed int64 3 : 1 2 3\012in low int64 - : 0\012in high int64 - : 10\012arg size ints 3,4\012arg dtype str uint32\012out uint32 3,4 : 9 3 5 5 9 3 3 5 8 4 4 8\012case array3/uint64/0..10/9\012tol 0\012in seed int64 3 : 1 2 3\012in low int64 - : 0\012in high int64 - : 10\012arg size ints 9\012arg dtype str uint64\012out uint64 9 : 9 3 5 5 9 3 3 5 8\012case array3/uint64/0..8589934592/9\012tol 0\012in seed int64 3 : 1 2 3\012in low int64 - : 0\012in high int64 - : 8589934592\012arg size ints 9\012arg dtype str uint64\012out uint64 9 : 1552691353 6835167325 7177199389 1874344021 6578420691 3831596684 5032511843 6563283240 1477131780\012case array3/uint64/0..9223372036854775807/9\012tol 0\012in seed int64 3 : 1 2 3\012in low int64 - : 0\012in high int64 - : 9223372036854775807\012arg size ints 9\012arg dtype str uint64\012out uint64 9 : 2026582854200995993 7133301328069550173 8786861821816168221 7335501339658041429 543550967113235411 7621692956921136780 1756068414171253091 8347079710080221480 1580842515262291460\012case array3/uint64/4611686018427387904..4611686018427387909/9\012tol 0\012in seed int64 3 : 1 2 3\012in low int64 - : 4611686018427387904\012in high int64 - : 4611686018427387909\012arg size ints 9\012arg dtype str uint64\012out uint64 9 : 4611686018427387905 4611686018427387907 4611686018427387906 4611686018427387905 4611686018427387907 4611686018427387908 4611686018427387908 4611686018427387907 4611686018427387907\012case array3/uint64/0..10/one\012tol 0\012in seed int64 3 : 1 2 3\012in low int64 - : 0\012in high int64 - : 10\012arg size none\012arg dtype str uint64\012out uint64 - : 9\012case array3/uint64/0..10/3x4\012tol 0\012in seed int64 3 : 1 2 3\012in low int64 - : 0\012in high int64 - : 10\012arg size ints 3,4\012arg dtype str uint64\012out uint64 3,4 : 9 3 5 5 9 3 3 5 8 4 4 8\012case array3/bool/0..2/9\012tol 0\012in seed int64 3 : 1 2 3\012in low int64 - : 0\012in high int64 - : 2\012arg size ints 9\012arg dtype str bool\012out bool 9 : 0 1 1 1 1 0 1 0 0\012case array3/bool/0..1/9\012tol 0\012in seed int64 3 : 1 2 3\012in low int64 - : 0\012in high int64 - : 1\012arg size ints 9\012arg dtype str bool\012out bool 9 : 0 0 0 0 0 0 0 0 0\012case array3/bool/1..2/9\012tol 0\012in seed int64 3 : 1 2 3\012in low int64 - : 1\012in high int64 - : 2\012arg size ints 9\012arg dtype str bool\012out bool 9 : 1 1 1 1 1 1 1 1 1\012case array3/bool/0..2/one\012tol 0\012in seed int64 3 : 1 2 3\012in low int64 - : 0\012in high int64 - : 2\012arg size none\012arg dtype str bool\012out bool - : 0\012case array3/bool/0..2/3x4\012tol 0\012in seed int64 3 : 1 2 3\012in low int64 - : 0\012in high int64 - : 2\012arg size ints 3,4\012arg dtype str bool\012out bool 3,4 : 0 1 1 1 1 0 1 0 0 1 1 1\012case 42/int64/0..10/700\012tol 0\012in seed uint32 - : 42\012in low int64 - : 0\012in high int64 - : 10\012arg size ints 700\012arg dtype str int64\012out int64 700 : 6 3 7 4 6 9 2 6 7 4 3 7 7 2 5 4 1 7 5 1 4 0 9 5 8 0 9 2 6 3 8 2 4 2 6 4 8 6 1 3 8 1 9 8 9 4 1 3 6 7 2 0 3 1 7 3 1 5 5 9 3 5 1 9 1 9 3 7 6 8 7 4 1 4 7 9 8 8 0 8 6 8 7 0 7 7 2 0 7 2 2 0 4 9 6 9 8 6 8 7 1 0 6 6 7 4 2 7 5 2 0 2 4 2 0 4 9 6 6 8 9 9 2 6 0 3 3 4 6 6 3 6 2 5 1 9 8 4 5 3 9 6 8 6 0 0 8 8 3 8 2 6 5 7 8 4 0 2 9 7 5 7 8 3 0 0 9 3 6 1 2 0 4 0 7 0 0 1 1 5 6 4 0 0 2 1 4 9 5 6 3 6 7 0 5 7 4 3 1 5 5 0 8 5 2 3 3 2 9 2 2 3 6 3 8 0 7 6 1 7 0 8 8 1 6 9 2 6 9 8 3 0 1 0 4 4 6 8 8 2 2 2 3 7 5 7 0 7 3 0 7 3 5 7 3 2 8 2 8 1 1 1 5 2 8 3 0 3 0 4 3 7 7 6 2 0 0 2 5 6 5 5 5 2 5 7 1 4 0 0 4 2 3 2 0 0 4 5 2 8 4 7 0 4 2 0 3 4 6 0 2 1 8 9 5 9 2 7 7 1 5 6 1 9 1 9 0 7 0 8 5 6 9 6 9 2 1 8 7 9 6 8 3 3 0 7 2 6 1 1 6 5 2 8 9 5 9 9 5 0 3 9 5 5 4 0 7 4 4 6 3 5 3 2 6 7 3 1 9 2 0 7 2 9 6 9 4 9 4 6 8 4 0 9 9 0 1 5 8 7 4 0 6 4 5 6 2 9 2 4 5 8 4 0 3 4 9 9 4 6 3 0 4 6 9 9 5 4 3 1 3 9 9 2 9 0 7 4 3 7 6 1 0 3 7 1 2 0 0 2 4 2 0 0 7 9 1 2 1 2 6 0 9 7 9 9 9 1 2 8 6 3 9 4 1 7 3 8 4 8 3 9 4 8 7 2 0 2 3 1 0 6 7 6 4 0 6 6 8 2 8 0 0 3 8 5 2 0 3 8 2 8 6 3 2 9 4 4 2 8 3 4 3 4 6 8 6 4 9 9 6 9 4 2 6 1 8 9 9 0 5 6 7 9 8 1 9 1 4 4 5 2 7 0 5 3 0 6 8 3 3 5 2 5 6 9 9 2 6 2 1 9 3 7 8 6 0 2 8 0 8 7 0 5 4 5 9 4 5 4 4 3 2 2 3 8 1 8 0 0 4 5 5 2 6 8 9 7 5 7 4 7 9 3 9 7 9 1 4 8 3 5 0 8 0 4 3 2 5 1 2 4 8 1 9 7 1 4 6 7 0 5 0 1 0 4 9 8 5 0 0 1 8 2 0 4 6 5 0 4 4 5 2 4 6 4 4 4 9 9 2 0 4 8 0 2 3 0 0 7 1 7 6 9 9 1 5 5 2 1 0 5 4 8 0 6 4 4 1 2\012case 42/uint8/0..200/50/after-bytes8:3,random_sample:1\012tol 0\012in seed uint32 - : 42\012arg before str bytes8:3,random_sample:1\012in low int64 - : 0\012in high int64 - : 200\012arg size ints 50\012arg dtype str uint8\012out uint8 50 : 106 99 187 71 153 199 188 174 65 153 20 44 152 102 39 121 24 34 114 65 39 151 25 74 145 14 85 145 117 87 184 189 116 109 85 99 172 153 103 146 36 151 62 68 181 130 160 160 166 149\012"}
;
string_0_sysvq0asl const randomRandintCases_0_ranshiv1u1 = {
  .bytes_0 = 8227365626727984894ull, .more_0 = (&strlit_0_I11263303880482156024_ranshiv1u1)}
;
