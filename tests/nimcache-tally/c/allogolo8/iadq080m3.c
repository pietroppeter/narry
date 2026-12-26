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
LongString_0_sysvq0asl const strlit_0_I14722335296349457956_iadq080m3 = {
  .fullLen_0 = IL64(19964), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "narry-reference 1\012numpy 2.5.5\012function iadd_block_at\012case float64/3x4/a,b#0/number\012tol 0\012in x float64 3,4 : 3ff4863223c95cf2 bfe3310e1fea57bc bfd9fef7d913e190 bff8f232e39808b0 bff91b33e99e65ce bff0f4abb7a2aad4 3fff70262cdbce38 bfc490ae41d96f10 3fc06deb424bcc90 bfe2343540e8f460 bfdad52b7a054c50 bffaf00ef8249b66\012arg index str a,b\012in a int64 2 : 2 0\012in b int64 3 : 3 0 1\012arg x2 int 7\012out float64 3,4 : 402090c644792b9e 401999de3c02b508 bfd9fef7d913e190 4015c3734719fdd4 bff91b33e99e65ce bff0f4abb7a2aad4 3fff70262cdbce38 bfc490ae41d96f10 401c836f5a125e64 4019b97957e2e174 bfdad52b7a054c50 401543fc41f6d926\012case float64/3x4/a,b#0/each\012tol 0\012in x float64 3,4 : 3ff4863223c95cf2 bfe3310e1fea57bc bfd9fef7d913e190 bff8f232e39808b0 bff91b33e99e65ce bff0f4abb7a2aad4 3fff70262cdbce38 bfc490ae41d96f10 3fc06deb424bcc90 bfe2343540e8f460 bfdad52b7a054c50 bffaf00ef8249b66\012arg index str a,b\012in a int64 2 : 2 0\012in b int64 3 : 3 0 1\012in x2 float64 2,3 : bfefcd1b0a2013e4 3febf167a1215930 bfd32c64b014ecf8 3ffe4dd15d4b5e72 3ff0ee9691fc11e4 3ffe3c9751fba1ac\012out float64 3,4 : 4002ba645ae2b76b 3ff4a410420675ce bfd9fef7d913e190 3fd56e79e6cd5708 bff91b33e99e65ce bff0f4abb7a2aad4 3fff70262cdbce38 bfc490ae41d96f10 3ff0067138da262a bfebca6798f36adc bfdad52b7a054c50 c0056b4e3e9a52ac\012case int16/3x4/a,b#0/number\012tol 0\012in x int16 3,4 : 32767 -32768 19 48 -10 -34 -66 -64 69 -76 -67 -81\012arg index str a,b\012in a int64 2 : 2 0\012in b int64 3 : 3 0 1\012arg x2 int 7\012out int16 3,4 : -32762 -32761 19 55 -10 -34 -66 -64 76 -69 -67 -74\012case int16/3x4/a,b#0/each\012tol 0\012in x int16 3,4 : 32767 -32768 19 48 -10 -34 -66 -64 69 -76 -67 -81\012arg index str a,b\012in a int64 2 : 2 0\012in b int64 3 : 3 0 1\012in x2 int16 2,3 : 32767 -32768 19 -9 51 -92\012out int16 3,4 : -32718 32676 19 39 -10 -34 -66 -64 -32699 -57 -67 32686\012case float64/3x4/a,b#1/number\012tol 0\012in x float64 3,4 : 3ff4863223c95cf2 bfe3310e1fea57bc bfd9fef7d913e190 bff8f232e39808b0 bff91b33e99e65ce bff0f4abb7a2aad4 3fff70262cdbce38 bfc490ae41d96f10 3fc06deb424bcc90 bfe2343540e8f460 bfdad52b7a054c50 bffaf00ef8249b66\012arg index str a,b\012in a int64 3 : 1 1 -1\012in b int64 2 : -4 2\012arg x2 int 7\012out float64 3,4 : 3ff4863223c95cf2 bfe3310e1fea57bc bfd9fef7d913e190 bff8f232e39808b0 4015b9330598668c bff0f4abb7a2aad4 4021ee04c59b79c7 bfc490ae41d96f10 401c836f5a125e64 bfe2343540e8f460 401a52ad485fab3b bffaf00ef8249b66\012case float64/3x4/a,b#1/each\012tol 0\012in x float64 3,4 : 3ff4863223c95cf2 bfe3310e1fea57bc bfd9fef7d913e190 bff8f232e39808b0 bff91b33e99e65ce bff0f4abb7a2aad4 3fff70262cdbce38 bfc490ae41d96f10 3fc06deb424bcc90 bfe2343540e8f460 bfdad52b7a054c50 bffaf00ef8249b66\012arg index str a,b\012in a int64 3 : 1 1 -1\012in b int64 2 : -4 2\012in x2 float64 3,2 : bffcd250ad00b542 bff21a58fb7c06d2 bff7748518fd24b6 3ff14a7139a9745c 3fa3286954c2e6c0 bfff809d30fa71ea\012out float64 3,4 : 3ff4863223c95cf2 bfe3310e1fea57bc bfd9fef7d913e190 bff8f232e39808b0 c00847dc814dc542 bff0f4abb7a2aad4 40085d4bb342a14a bfc490ae41d96f10 3fc53805977c8640 bfe2343540e8f460 c0031af407bde27f bffaf00ef8249b66\012case int16/3x4/a,b#1/number\012tol 0\012in x int16 3,4 : 32767 -32768 19 48 -10 -34 -66 -64 69 -76 -67 -81\012arg index str a,b\012in a int64 3 : 1 1 -1\012in b int64 2 : -4 2\012arg x2 int 7\012out int16 3,4 : 32767 -32768 19 48 -3 -34 -59 -64 76 -76 -60 -81\012case int16/3x4/a,b#1/each\012tol 0\012in x int16 3,4 : 32767 -32768 19 48 -10 -34 -66 -64 69 -76 -67 -81\012arg index str a,b\012in a int64 3 : 1 1 -1\012in b int64 2 : -4 2\012in x2 int16 3,2 : 32767 -32768 -58 -66 -27 87\012out int16 3,4 : 32767 -32768 19 48 -68 -34 -132 -64 42 -76 20 -81\012case float64/3x4/a,b#2/number\012tol 0\012in x float64 3,4 : 3ff4863223c95cf2 bfe3310e1fea57bc bfd9fef7d913e190 bff8f232e39808b0 bff91b33e99e65ce bff0f4abb7a2aad4 3fff70262cdbce38 bfc490ae41d96f10 3fc06deb424bcc90 bfe2343540e8f460 bfdad52b7a054c50 bffaf00ef8249b66\012arg index str a,b\012in a bool 3 : 1 0 1\012in b int64 2 : 1 2\012arg x2 int 7\012out float64 3,4 : 3ff4863223c95cf2 401999de3c02b508 401a6010826ec1e7 bff8f232e39808b0 bff91b33e99e65ce bff0f4abb7a2aad4 3fff70262cdbce38 bfc490ae41d96f10 3fc06deb424bcc90 4019b97957e2e174 401a52ad485fab3b bffaf00ef8249b66\012case float64/3x4/a,b#2/each\012tol 0\012in x float64 3,4 : 3ff4863223c95cf2 bfe3310e1fea57bc bfd9fef7d913e190 bff8f232e39808b0 bff91b33e99e65ce bff0f4abb7a2aad4 3fff70262cdbce38 bfc490ae41d96f10 3fc06deb424bcc90 bfe2343540e8f460 bfdad52b7a054c50 bffaf00ef8249b66\012arg index str a,b\012in a bool 3 : 1 0 1\012in b int64 2 : 1 2\012in x2 float64 2,2 : 3ff1132b9f0d408e bfca6fe7fe972790 bfe3ff85c1a9d2e4 3ff1b5497662785e\012out float64 3,4 : 3ff4863223c95cf2 3fddea923c6052c0 bfe39b75ec2fbaac bff8f232e39808b0 bff91b33e99e65ce bff0f4abb7a2aad4 3fff70262cdbce38 bfc490ae41d96f10 3fc06deb424bcc90 bff319dd814963a2 3fe5fffd2fc24a94 bffaf00ef8249b66\012case int16/3x4/a,b#2/number\012tol 0\012in x int16 3,4 : 32767 -32768 19 48 -10 -34 -66 -64 69 -76 -67 -81\012arg index str a,b\012in a bool 3 : 1 0 1\012in b int64 2 : 1 2\012arg x2 int 7\012out int16 3,4 : 32767 -32761 26 48 -10 -34 -66 -64 69 -69 -60 -81\012case int16/3x4/a,b#2/each\012tol 0\012in x int16 3,4 : 32767 -32768 19 48 -10 -34 -66 -64 69 -76 -67 -81\012arg index str a,b\012in a bool 3 : 1 0 1\012in b int64 2 : 1 2\012in x2 int16 2,2 : 32767 -32768 76 -59\012out int16 3,4 : 32767 -1 -32749 48 -10 -34 -66 -64 69 0 -126 -81\012case float64/3x4/a,b#3/number\012tol 0\012in x float64 3,4 : 3ff4863223c95cf2 bfe3310e1fea57bc bfd9fef7d913e190 bff8f232e39808b0 bff91b33e99e65ce bff0f4abb7a2aad4 3fff70262cdbce38 bfc490ae41d96f10 3fc06deb424bcc90 bfe2343540e8f460 bfdad52b7a054c50 bffaf00ef8249b66\012arg index str a,b\012in a bool 3 : 1 0 1\012in b bool 4 : 0 1 1 1\012arg x2 int 7\012out float64 3,4 : 3ff4863223c95cf2 401999de3c02b508 401a6010826ec1e7 4015c3734719fdd4 bff91b33e99e65ce bff0f4abb7a2aad4 3fff70262cdbce38 bfc490ae41d96f10 3fc06deb424bcc90 4019b97957e2e174 401a52ad485fab3b 401543fc41f6d926\012case float64/3x4/a,b#3/each\012tol 0\012in x float64 3,4 : 3ff4863223c95cf2 bfe3310e1fea57bc bfd9fef7d913e190 bff8f232e39808b0 bff91b33e99e65ce bff0f4abb7a2aad4 3fff70262cdbce38 bfc490ae41d96f10 3fc06deb424bcc90 bfe2343540e8f460 bfdad52b7a054c50 bffaf00ef8249b66\012arg index str a,b\012in a bool 3 : 1 0 1\012in b bool 4 : 0 1 1 1\012in x2 float64 2,3 : bfc57b504db22770 bfded0b593429e00 bff0f634f0e60210 bfec7ab9428847b8 bfe3f90461880608 3fc4ef6c0283d6c0\012out float64 3,4 : 3ff4863223c95cf2 bfe88fe23356e198 bfec67d6b62b3fc8 c004f433ea3f0560 bff91b33e99e65ce bff0f4abb7a2aad4 3fff70262cdbce38 bfc490ae41d96f10 3fc06deb424bcc90 bff7577741b89e0c bff0b1cd0f455618 bff8522177d4208e\012case int16/3x4/a,b#3/number\012tol 0\012in x int16 3,4 : 32767 -32768 19 48 -10 -34 -66 -64 69 -76 -67 -81\012arg index str a,b\012in a bool 3 : 1 0 1\012in b bool 4 : 0 1 1 1\012arg x2 int 7\012out int16 3,4 : 32767 -32761 26 55 -10 -34 -66 -64 69 -69 -60 -74\012case int16/3x4/a,b#3/each\012tol 0\012in x int16 3,4 : 32767 -32768 19 48 -10 -34 -66 -64 69 -76 -67 -81\012arg index str a,b\012in a bool 3 : 1 0 1\012in b bool 4 : 0 1 1 1\012in x2 int16 2,3 : 32767 -32768 -90 -80 67 20\012out int16 3,4 : 32767 -1 -32749 -42 -10 -34 -66 -64 69 -156 0 -61\012case float64/3x4/a,b#4/number\012tol 0\012in x float64 3,4 : 3ff4863223c95cf2 bfe3310e1fea57bc bfd9fef7d913e190 bff8f232e39808b0 bff91b33e99e65ce bff0f4abb7a2aad4 3fff70262cdbce38 bfc490ae41d96f10 3fc06deb424bcc90 bfe2343540e8f460 bfdad52b7a054c50 bffaf00ef8249b66\012arg index str a,b\012in a int64 0 :\012in b int64 2 : 1 2\012arg x2 int 7\012out float64 3,4 : 3ff4863223c95cf2 bfe3310e1fea57bc bfd9fef7d913e190 bff8f232e39808b0 bff91b33e99e65ce bff0f4abb7a2aad4 3fff70262cdbce38 bfc490ae41d96f10 3fc06deb424bcc90 bfe2343540e8f460 bfdad52b7a054c50 bffaf00ef8249b66\012case float64/3x4/a,b#4/each\012tol 0\012in x float64 3,4 : 3ff4863223c95cf2 bfe3310e1fea57bc bfd9fef7d913e190 bff8f232e39808b0 bff91b33e99e65ce bff0f4abb7a2aad4 3fff70262cdbce38 bfc490ae41d96f10 3fc06deb424bcc90 bfe2343540e8f460 bfdad52b7a054c50 bffaf00ef8249b66\012arg index str a,b\012in a int64 0 :\012in b int64 2 : 1 2\012in x2 float64 0,2 :\012out float64 3,4 : 3ff4863223c95cf2 bfe3310e1fea57bc bfd9fef7d913e190 bff8f232e39808b0 bff91b33e99e65ce bff0f4abb7a2aad4 3fff70262cdbce38 bfc490ae41d96f10 3fc06deb424bcc90 bfe2343540e8f460 bfdad52b7a054c50 bffaf00ef8249b66\012case int16/3x4/a,b#4/number\012tol 0\012in x int16 3,4 : 32767 -32768 19 48 -10 -34 -66 -64 69 -76 -67 -81\012arg index str a,b\012in a int64 0 :\012in b int64 2 : 1 2\012arg x2 int 7\012out int16 3,4 : 32767 -32768 19 48 -10 -34 -66 -64 69 -76 -67 -81\012case int16/3x4/a,b#4/each\012tol 0\012in x int16 3,4 : 32767 -32768 19 48 -10 -34 -66 -64 69 -76 -67 -81\012arg index str a,b\012in a int64 0 :\012in b int64 2 : 1 2\012in x2 int16 0,2 :\012out int16 3,4 : 32767 -32768 19 48 -10 -34 -66 -64 69 -76 -67 -81\012case float64/2x3x4/a,b#5/number\012tol 0\012in x float64 2,3,4 : 3ff94896ef89c2f0 bfeeaf64e66f3a34 3febc623284eeab4 3fe6e9bf1ab6d6d0 bffbd6572609b33c bfe24e3d2648efec bfe3fa5050a46f98 3fff3af931dbf446 bfe3e529f3613704 bfe2cce72c235438 3fd30080c31b76a0 bff46111e893ec84 3ff4fdf9de6aa548 bff79cf1e21b12b0 bfee80e3ff7816a4 bfe97466e2a7959c bff3bdcfe697b9f8 bfe0d0dbfab53f48 3fe468057fbdfeec bfefb7cf4d13ddc4 bfec1d0d9df33ef0 3fff1dc9e551f50a 3ff301a16baba4a8 3ffb18ed20e27030\012arg index str a,b\012in a int64 2 : 1 0\012in b int64 2 : 2 2\012arg x2 int 7\012out float64 2,3,4 : 3ff94896ef89c2f0 bfeeaf64e66f3a34 3febc623284eeab4 3fe6e9bf1ab6d6d0 bffbd6572609b33c bfe24e3d2648efec bfe3fa5050a46f98 3fff3af931dbf446 4019835ac193d920 4019a6631a7b9579 401d30080c31b76a 4016e7bb85db04df 3ff4fdf9de6aa548 bff79cf1e21b12b0 bfee80e3ff7816a4 bfe97466e2a7959c bff3bdcfe697b9f8 bfe0d0dbfab53f48 3fe468057fbdfeec bfefb7cf4d13ddc4 40187c5e4c419822 4021e3b93caa3ea1 402060342d757495 4021631da41c4e06\012case float64/2x3x4/a,b#5/each\012tol 0\012in x float64 2,3,4 : 3ff94896ef89c2f0 bfeeaf64e66f3a34 3febc623284eeab4 3fe6e9bf1ab6d6d0 bffbd6572609b33c bfe24e3d2648efec bfe3fa5050a46f98 3fff3af931dbf446 bfe3e529f3613704 bfe2cce72c235438 3fd30080c31b76a0 bff46111e893ec84 3ff4fdf9de6aa548 bff79cf1e21b12b0 bfee80e3ff7816a4 bfe97466e2a7959c bff3bdcfe697b9f8 bfe0d0dbfab53f48 3fe468057fbdfeec bfefb7cf4d13ddc4 bfec1d0d9df33ef0 3fff1dc9e551f50a 3ff301a16baba4a8 3ffb18ed20e27030\012arg index str a,b\012in a int64 2 : 1 0\012in b int64 2 : 2 2\012in x2 float64 2,2,4 : 3ff8739b68d93d44 3ff0ce6f57798bbc 3ffde103d3f4c230 3fe20b85d29a980c 3fe1c61fc4e350b4 bff79c98fb9af068 3ffe66c88408ccda 3fe4434709950c34 3fecaf2b9c96f5d0 bf9bbadb6aa86b80 bffd4e6f66ce11ee bfefc3a5bb5cc0f4 3ff637c9a909099c 3fd3cd7dda36aa48 3fff87f0e18b4ec4 3fc298333404cbb0\012out float64 2,3,4 : 3ff94896ef89c2f0 bfeeaf64e66f3a34 3febc623284eeab4 3fe6e9bf1ab6d6d0 bffbd6572609b33c bfe24e3d2648efec bfe3fa5050a46f98 3fff3af931dbf446 3fe88a695eb0dc34 bfd1cc507e0ffe28 4002240889291636 bff20e0b8213530e 3ff4fdf9de6aa548 bff79cf1e21b12b0 bfee80e3ff7816a4 bfe97466e2a7959c bff3bdcfe697b9f8 bfe0d0dbfab53f48 3fe468057fbdfeec bfefb7cf4d13ddc4 bfd4addbb21fdc78 3fde04c3a6dc1288 4008b434f7da38c1 40029d4852d67b25\012case int16/2x3x4/a,b#5/number\012tol 0\012in x int16 2,3,4 : 32767 -32768 62 -42 -11 -58 23 -54 -53 -74 -91 6 -76 -39 48 -59 -59 -72 3 -76 -7 47 -18 -92\012arg index str a,b\012in a int64 2 : 1 0\012in b int64 2 : 2 2\012arg x2 int 7\012out int16 2,3,4 : 32767 -32768 62 -42 -11 -58 23 -54 -46 -67 -84 13 -76 -39 48 -59 -59 -72 3 -76 0 54 -11 -85\012case int16/2x3x4/a,b#5/each\012tol 0\012in x int16 2,3,4 : 32767 -32768 62 -42 -11 -58 23 -54 -53 -74 -91 6 -76 -39 48 -59 -59 -72 3 -76 -7 47 -18 -92\012arg index str a,b\012in a int64 2 : 1 0\012in b int64 2 : 2 2\012in x2 int16 2,2,4 : 32767 -32768 81 -41 -87 50 98 96 26 -62 -87 -31 12 65 -42 63\012out int16 2,3,4 : 32767 -32768 62 -42 -11 -58 23 -54 -41 -9 -133 69 -76 -39 48 -59 -59 -72 3 -76 -94 97 80 4\012case float64/2x3x4/_,a,b#6/number\012tol 0\012in x float64 2,3,4 : 3ff94896ef89c2f0 bfeeaf64e66f3a34 3febc623284eeab4 3fe6e9bf1ab6d6d0 bffbd6572609b33c bfe24e3d2648efec bfe3fa5050a46f98 3fff3af931dbf446 bfe3e529f3613704 bfe2cce72c235438 3fd30080c31b76a0 bff46111e893ec84 3ff4fdf9de6aa548 bff79cf1e21b12b0 bfee80e3ff7816a4 bfe97466e2a7959c bff3bdcfe697b9f8 bfe0d0dbfab53f48 3fe468057fbdfeec bfefb7cf4d13ddc4 bfec1d0d9df33ef0 3fff1dc9e551f50a 3ff301a16baba4a8 3ffb18ed20e27030\012arg index str _,a,b\012in a int64 2 : 2 0\012in b int64 2 : 3 1\012arg x2 int 7\012out float64 2,3,4 : 3ff94896ef89c2f0 40182a13633218ba 3febc623284eeab4 401edd37e356dada bffbd6572609b33c bfe24e3d2648efec bfe3fa5050a46f98 3fff3af931dbf446 bfe3e529f3613704 4019a6631a7b9579 3fd30080c31b76a0 4016e7bb85db04df 3ff4fdf9de6aa548 401618c387793b54 bfee80e3ff7816a4 4018d17323ab0d4c bff3bdcfe697b9f8 bfe0d0dbfab53f48 3fe468057fbdfeec bfefb7cf4d13ddc4 bfec1d0d9df33ef0 4021e3b93caa3ea1 3ff301a16baba4a8 4021631da41c4e06\012case float64/2x3x4/_,a,b#6/each\012tol 0\012in x float64 2,3,4 : 3ff94896ef89c2f0 bfeeaf64e66f3a34 3febc623284eeab4 3fe6e9bf1ab6d6d0 bffbd6572609b33c bfe24e3d2648efec bfe3fa5050a46f98 3fff3af931dbf446 bfe3e529f3613704 bfe2cce72c235438 3fd30080c31b76a0 bff46111e893ec84 3ff4fdf9de6aa548 bff79cf1e21b12b0 bfee80e3ff7816a4 bfe97466e2a7959c bff3bdcfe697b9f8 bfe0d0dbfab53f48 3fe468057fbdfeec bfefb7cf4d13ddc4 bfec1d0d9df33ef0 3fff1dc9e551f50a 3ff301a16baba4a8 3ffb18ed20e27030\012arg index str _,a,b\012in a int64 2 : 2 0\012in b int64 2 : 3 1\012in x2 float64 2,2,2 : 3ff7735e74fd15e6 3fda0f6265443f70 3ffcc17f0c8d3a92 bff967241572fdba 3fe470b2e254e1f0 3ff8be0e2226d402 bffd9cff2b847d04 3fda267cd86df6e0\012out float64 2,3,4 : 3ff94896ef89c2f0 c0045f6b44554d6a 3febc623284eeab4 40041b2f4cf452fd bffbd6572609b33c bfe24e3d2648efec bfe3fa5050a46f98 3fff3af931dbf446 bfe3e529f3613704 bfc714d7e604d200 3fd30080c31b76a0 3fc8926463494b10 3ff4fdf9de6aa548 bff11352abff94f8 bfee80e3ff7816a4 c0052b994e6c23e9 bff3bdcfe697b9f8 bfe0d0dbfab53f48 3fe468057fbdfeec bfefb7cf4d13ddc4 bfec1d0d9df33ef0 400bedec03bc6486 3ff301a16baba4a8 4002a8a349067094\012case int16/2x3x4/_,a,b#6/number\012tol 0\012in x int16 2,3,4 : 32767 -32768 62 -42 -11 -58 23 -54 -53 -74 -91 6 -76 -39 48 -59 -59 -72 3 -76 -7 47 -18 -92\012arg index str _,a,b\012in a int64 2 : 2 0\012in b int64 2 : 3 1\012arg x2 int 7\012out int16 2,3,4 : 32767 -32761 62 -35 -11 -58 23 -54 -53 -67 -91 13 -76 -32 48 -52 -59 -72 3 -76 -7 54 -18 -85\012case int16/2x3x4/_,a,b#6/each\012tol 0\012in x int16 2,3,4 : 32767 -32768 62 -42 -11 -58 23 -54 -53 -74 -91 6 -76 -39 48 -59 -59 -72 3 -76 -7 47 -18 -92\012arg index str _,a,b\012in a int64 2 : 2 0\012in b int64 2 : 3 1\012in x2 int16 2,2,2 : 32767 -32768 25 -8 95 46 2 18\012out int16 2,3,4 : 32767 32760 62 -17 -11 -58 23 -54 -53 32694 -91 -32763 -76 -21 48 -57 -59 -72 3 -76 -7 93 -18 3\012case float64/2x3x4/a,_,b#7/number\012tol 0\012in x float64 2,3,4 : 3ff94896ef89c2f0 bfeeaf64e66f3a34 3febc623284eeab4 3fe6e9bf1ab6d6d0 bffbd6572609b33c bfe24e3d2648efec bfe3fa5050a46f98 3fff3af931dbf446 bfe3e529f3613704 bfe2cce72c235438 3fd30080c31b76a0 bff46111e893ec84 3ff4fdf9de6aa548 bff79cf1e21b12b0 bfee80e3ff7816a4 bfe97466e2a7959c bff3bdcfe697b9f8 bfe0d0dbfab53f48 3fe468057fbdfeec bfefb7cf4d13ddc4 bfec1d0d9df33ef0 3fff1dc9e551f50a 3ff301a16baba4a8 3ffb18ed20e27030\012arg index str a,_,b\012in a int64 3 : 1 0 1\012in b int64 2 : 0 3\012arg x2 int 7\012out float64 2,3,4 : 40212912ddf1385e bfeeaf64e66f3a34 3febc623284eeab4 401edd37e356dada 40150a6a367d9331 bfe24e3d2648efec bfe3fa5050a46f98 4021e75f263b7e89 4019835ac193d920 bfe2cce72c235438 3fd30080c31b76a0 4016e7bb85db04df 40209fbf3bcd54a9 bff79cf1e21b12b0 bfee80e3ff7816a4 4018d17323ab0d4c 4017108c065a1182 bfe0d0dbfab53f48 3fe468057fbdfeec 40180906165d8448 40187c5e4c419822 3fff1dc9e551f50a 3ff301a16baba4a8 4021631da41c4e06\012case float64/2x3x4/a,_,b#7/each\012tol 0\012in x float64 2,3,4 : 3ff94896ef89c2f0 bfeeaf64e66f3a34 3febc623284eeab4 3fe6e9bf1ab6d6d0 bffbd6572609b33c bfe24e3d2648efec bfe3fa5050a46f98 3fff3af931dbf446 bfe3e529f3613704 bfe2cce72c235438 3fd30080c31b76a0 bff46111e893ec84 3ff4fdf9de6aa548 bff79cf1e21b12b0 bfee80e3ff7816a4 bfe97466e2a7959c bff3bdcfe697b9f8 bfe0d0dbfab53f48 3fe468057fbdfeec bfefb7cf4d13ddc4 bfec1d0d9df33ef0 3fff1dc9e551f50a 3ff301a16baba4a8 3ffb18ed20e27030\012arg index str a,_,b\012in a int64 3 : 1 0 1\012in b int64 2 : 0 3\012in x2 float64 3,3,2 : bfc7591bef49ef80 bfe99582fb59e108 3fe042d5a6530cd8 bfdba511dc3e9bd8 3fc15b629434e8e0 3ff03398cbac5384 3ff2b0ed556b089e bff1058d79b74124 3ff762881c2d4f0e bfd7580fa9d50eb8 bfd097a429def238 3ffd50e1f73b909c 3fe970b591ff96bc bff935d3450baca0 bff75ae3bd53f6ee 3ffde2efc3d26c70 bfe69f9d2f20ebc4 3fed320a28ec4e30\012out float64 2,3,4 : 4005fcc2227a65c7 bfeeaf64e66f3a34 3febc623284eeab4 bfd642b7b16f56f0 bfd1cf3c277190b8 bfe24e3d2648efec bfe3fa5050a46f98 3ff964f54766b098 bfec30fc0850b020 bfe2cce72c235438 3fd30080c31b76a0 3fe1dfa01d4f4830 4000db2a53b53853 bff79cf1e21b12b0 bfee80e3ff7816a4 c002f8035b2fbbb7 c0058c59d1f5d873 bfe0d0dbfab53f48 3fe468057fbdfeec 3fec0e103a90fb1c bff95e55668a155a 3fff1dc9e551f50a 3ff301a16baba4a8 4004d8f91aac4ba4\012case int16/2x3x4/a,_,b#7/number\012tol 0\012in x int16 2,3,4 : 32767 -32768 62 -42 -11 -58 23 -54 -53 -74 -91 6 -76 -39 48 -59 -59 -72 3 -76 -7 47 -18 -92\012arg index str a,_,b\012in a int64 3 : 1 0 1\012in b int64 2 : 0 3\012arg x2 int 7\012out int16 2,3,4 : -32762 -32768 62 -35 -4 -58 23 -47 -46 -74 -91 13 -69 -39 48 -52 -52 -72 3 -69 0 47 -18 -85\012case int16/2x3x4/a,_,b#7/each\012tol 0\012in x int16 2,3,4 : 32767 -32768 62 -42 -11 -58 23 -54 -53 -74 -91 6 -76 -39 48 -59 -59 -72 3 -76 -7 47 -18 -92\012arg index str a,_,b\012in a int64 3 : 1 0 1\012in b int64 2 : 0 3\012in x2 int16 3,3,2 : 32767 -32768 -3 86 94 -58 81 -44 0 -47 56 -56 56 58 81 -24 17 39\012out int16 2,3,4 : -32688 -32768 62 -86 -11 -58 23 -101 3 -74 -91 -50 -20 -39 48 -1 22 -72 3 -100 10 47 -18 -53\012case float64/2x3x4/rest,a,b#8/number\012tol 0\012in x float64 2,3,4 : 3ff94896ef89c2f0 bfeeaf64e66f3a34 3febc623284eeab4 3fe6e9bf1ab6d6d0 bffbd6572609b33c bfe24e3d2648efec bfe3fa5050a46f98 3fff3af931dbf446 bfe3e529f3613704 bfe2cce72c235438 3fd30080c31b76a0 bff46111e893ec84 3ff4fdf9de6aa548 bff79cf1e21b12b0 bfee80e3ff7816a4 bfe97466e2a7959c bff3bdcfe697b9f8 bfe0d0dbfab53f48 3fe468057fbdfeec bfefb7cf4d13ddc4 bfec1d0d9df33ef0 3fff1dc9e551f50a 3ff301a16baba4a8 3ffb18ed20e27030\012arg index str rest,a,b\012in a int64 2 : 0 1\012in b bool 4 : 1 0 0 1\012arg x2 int 7\012out float64 2,3,4 : 40212912ddf1385e bfeeaf64e66f3a34 3febc623284eeab4 401edd37e356dada 40150a6a367d9331 bfe24e3d2648efec bfe3fa5050a46f98 4021e75f263b7e89 bfe3e529f3613704 bfe2cce72c235438 3fd30080c31b76a0 bff46111e893ec84 40209fbf3bcd54a9 bff79cf1e21b12b0 bfee80e3ff7816a4 4018d17323ab0d4c 4017108c065a1182 bfe0d0dbfab53f48 3fe468057fbdfeec 40180906165d8448 bfec1d0d9df33ef0 3fff1dc9e551f50a 3ff301a16baba4a8 3ffb18ed20e27030\012case float64/2x3x4/rest,a,b#8/each\012tol 0\012in x float64 2,3,4 : 3ff94896ef89c2f0 bfeeaf64e66f3a34 3febc623284eeab4 3fe6e9bf1ab6d6d0 bffbd6572609b33c bfe24e3d2648efec bfe3fa5050a46f98 3fff3af931dbf446 bfe3e529f3613704 bfe2cce72c235438 3fd30080c31b76a0 bff46111e893ec84 3ff4fdf9de6aa548 bff79cf1e21b12b0 bfee80e3ff7816a4 bfe97466e2a7959c bff3bdcfe697b9f8 bfe0d0dbfab53f48 3fe468057fbdfeec bfefb7cf4d13ddc4 bfec1d0d9df33ef0 3fff1dc9e551f50a 3ff301a16baba4a8 3ffb18ed20e27030\012arg index str rest,a,b\012in a int64 2 : 0 1\012in b bool 4 : 1 0 0 1\012in x2 float64 2,2,2 : 3ffce1a1743bc46c 3febd2f4c5626f18 3ff91c7b7996c9e8 bfefe297efbba130 3ffe807b39c6d41c bff0d66d9980e9ba 3ff948ae61b91146 bfefb771b5c9a1e8\012out float64 2,3,4 : 400b151c31e2c3ae bfeeaf64e66f3a34 3febc623284eeab4 3ff95e59f00ca2f4 bfc5cedd63974aa0 bfe24e3d2648efec bfe3fa5050a46f98 3fee935a73fc475c bfe3e529f3613704 bfe2cce72c235438 3fd30080c31b76a0 bff46111e893ec84 4009bf3a8c18bcb2 bff79cf1e21b12b0 bfee80e3ff7816a4 bffd90a10ad4b488 3fd62b79ec855d38 bfe0d0dbfab53f48 3fe468057fbdfeec bfffb7a0816ebfd6 bfec1d0d9df33ef0 3fff1dc9e551f50a 3ff301a16baba4a8 3ffb18ed20e27030\012case int16/2x3x4/rest,a,b#8/number\012tol 0\012in x int16 2,3,4 : 32767 -32768 62 -42 -11 -58 23 -54 -53 -74 -91 6 -76 -39 48 -59 -59 -72 3 -76 -7 47 -18 -92\012arg index str rest,a,b\012in a int64 2 : 0 1\012in b bool 4 : 1 0 0 1\012arg x2 int 7\012out int16 2,3,4 : -32762 -32768 62 -35 -4 -58 23 -47 -53 -74 -91 6 -69 -39 48 -52 -52 -72 3 -69 -7 47 -18 -92\012case int16/2x3x4/rest,a,b#8/each\012tol 0\012in x int16 2,3,4 : 32767 -32768 62 -42 -11 -58 23 -54 -53 -74 -91 6 -76 -39 48 -59 -59 -72 3 -76 -7 47 -18 -92\012arg index str rest,a,b\012in a int64 2 : 0 1\012in b bool 4 : 1 0 0 1\012in x2 int16 2,2,2 : 32767 -32768 14 74 -27 -35 42 -28\012out int16 2,3,4 : -2 -32768 62 32726 3 -58 23 20 -53 -74 -91 6 -103 -39 48 -94 -17 -72 3 -104 -7 47 -18 -92\012"}
;
string_0_sysvq0asl const iaddBlockAtCases_0_iadq080m3 = {
  .bytes_0 = 8227365626727984894ull, .more_0 = (&strlit_0_I14722335296349457956_iadq080m3)}
;
