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
LongString_0_sysvq0asl const strlit_0_I17652122827204855424_asimnp42o1 = {
  .fullLen_0 = IL64(14788), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "narry-reference 1\012numpy 2.5.5\012function asin\012case float64/edges-and-random\012tol 2\012in x float64 137 : 0000000000000000 8000000000000000 3ff0000000000000 bff0000000000000 3fb999999999999a 3fe0000000000000 3ff8000000000000 4004000000000000 c004000000000000 4008000000000000 3fd5555555555555 400921fb54442d18 4005bf0a8b145769 7fefffffffffffff ffefffffffffffff 0010000000000000 0000000000000001 3cb0000000000000 3ff0000000000001 4330000000000000 4330000000000002 7ff0000000000000 fff0000000000000 7ff8000000000000 3ff6a1d1bfa9bc6e bff00a2ab5c9ae70 3ff936855300107a bff0ef9ee215d83e bff0d3f049c7df88 bff292eb4b80a538 3fdb008998979f70 3ff756f3004049d2 bfb7b1281cd6a980 bffffc3c81ac5f36 3fef0e89691bfb1c bfec96ab5c1a7030 3fff3e6867de63b8 bfc5e0b395768de0 bff2f8ae088e4fac bfe3e3e31cd10f8c bfe12e8fb63b168c bffd1189516ee5c0 3feba1e78a5deb9c 3fe2b3c5d11c35ac 3eb7d237e6ee54b0 412614a97e90841a 403028c5b2c39416 410106c81411e6c7 4107bd8ca2188cf4 c2735cee5899d171 c218782ce9663da8 412cba1eca8f4ae1 bf259a1df7843052 3dfebe86ef401784 c20bc9fe24b2049c c1558e60432c44f3 c1d923520d760c9d c276c73fea91461e c098d0e06db23768 40d0442aab476b10 bfc3ba75da2e8a40 bda14b9dfe67cd4d be83d8b6ed1bd56d c0677738258e42fb 3fe85ba53282319a 3fdec9aac3ff91d8 3fdb17ef181888d4 3fe1a31302dc569e 3fe1e0e5c241b2ec 3fe664b5e4c1f7fa 3feec4005770e536 bfb59184cd839100 bfd0ca1d67080d9c 3fba2611bacc9e80 3fd8efe4dc7c669c bfcbed4e6b0001b8 bfd02e34fb7df8dc 3fe092b2d8bfdde2 bfb5241a8d3e3170 bfe9a8f9e5ae1348 3fe49371f939a0fe bfed956b284fbd08 bfeee210a28a1a08 3fe2dd0bbe964a42 3fcac680104ad448 bfa46908a9cc68e0 bfec185e08dc9d8e 3fda8b5d4f1cbeac 3ff00000716f288e 3ff00353f2f01e0c 3ffe7ff1721ab72c 401a4dde47341cb7 3ff000001603666f 3ff0006d63d6e668 3ff7f400edd992d2 4024359446228ab4 3ff000000726aad5 3ff000f2d7c1b738 3ff2de6ff5555a8c 40005ac9a7309a8c bd58209ab9bc28cb be3c5e5fa254f8de 3f0cac788a0e8cb0 bf73780f78006727 3d5d83ad79bf39d8 3e3d60d60021a4f4 3ef13ae11308a313 3f839a0fc343953c bd2605d695224c7c be386a9157ba22d7 3f18dac0ff527955 3f70556e7409ea33 c0370ae6d4d96582 c02a635cc18ac1a2 c0112b7ed777206c bfff0dcad27e14f0 c03ce51e4129a4ff c035cfba8e02aa9d c03d98a92b26f3d1 4038285c5f8fc844 bfeed61342cdeb40 c0379abb4b25ab60 c02742131db0383e c033bd49169eb756 4000000000000000 4010000000000000 4020000000000000 4090000000000000 3fd0000000000000 4024000000000000 4059000000000000 408f400000000000 412e848000000000 3f50624dd2f1a9fc 403b000000000000 4054000000000000 c054000000000000\012out float64 137 : 0000000000000000 8000000000000000 3ff921fb54442d18 bff921fb54442d18 3fb9a49276037884 3fe0c152382d7366 fff8000000000000 fff8000000000000 fff8000000000000 fff8000000000000 3fd5bfe34f051112 fff8000000000000 fff8000000000000 fff8000000000000 fff8000000000000 0010000000000000 0000000000000001 3cb0000000000000 fff8000000000000 fff8000000000000 fff8000000000000 fff8000000000000 fff8000000000000 7ff8000000000000 fff8000000000000 fff8000000000000 fff8000000000000 fff8000000000000 fff8000000000000 fff8000000000000 3fdbe0070b3444cd fff8000000000000 bfb7b9d9223c08c7 fff8000000000000 3ff53d0561f47107 bff1ad6c90fce085 fff8000000000000 bfc5fc55f5e40944 fff8000000000000 bfe576ba3053bdc4 bfe2233628d92247 fff8000000000000 3ff0acd58c5becf3 3fe3f9697bc7659e 3eb7d237e6ee5d7d fff8000000000000 fff8000000000000 fff8000000000000 fff8000000000000 fff8000000000000 fff8000000000000 fff8000000000000 bf259a1df92835e7 3dfebe86ef401784 fff8000000000000 fff8000000000000 fff8000000000000 fff8000000000000 fff8000000000000 fff8000000000000 bfc3ceac51f6beee bda14b9dfe67cd4d be83d8b6ed1bd581 fff8000000000000 3febaf3da76fc894 3fe00f40eeb49b6a 3fdbf9d7bca3253f 3fe2ae13c38f1642 3fe2f864cd689b56 3fe8cdb0ddcae62f 3ff4ac9b26ec4816 bfb598126e096e7b bfd0fd01bd1438b4 3fba31c3b13db311 3fd99d93fd3f1568 bfcc2747096e7941 bfd05ba7570f2016 3fe16bbffc43cd1b bfb52a4635f9ca26 bfedc615443ecfe1 3fe6595a33722646 bff2e007467f3001 bff4e497fd2be46e 3fe42c6420c13c65 3fcaf9800e0ec039 bfa46a6b30368314 bff1255542058731 3fdb5f060bda6672 fff8000000000000 fff8000000000000 fff8000000000000 fff8000000000000 fff8000000000000 fff8000000000000 fff8000000000000 fff8000000000000 fff8000000000000 fff8000000000000 fff8000000000000 fff8000000000000 bd58209ab9bc28cb be3c5e5fa254f8de 3f0cac788a4bf15c bf73781445f07dec 3d5d83ad79bf39d8 3e3d60d60021a4f4 3ef13ae1130bf798 3f839a23608c0db6 bd2605d695224c7c be386a9157ba22d7 3f18dac0fff268c3 3f7055714a52cdb4 fff8000000000000 fff8000000000000 fff8000000000000 fff8000000000000 fff8000000000000 fff8000000000000 fff8000000000000 fff8000000000000 bff4cdef32f1e540 fff8000000000000 fff8000000000000 fff8000000000000 fff8000000000000 fff8000000000000 fff8000000000000 fff8000000000000 3fd02be9ce0b87cd fff8000000000000 fff8000000000000 fff8000000000000 fff8000000000000 3f50624e00c1cb16 fff8000000000000 fff8000000000000 fff8000000000000\012case float32/edges-and-random\012tol 2\012in x float32 137 : 00000000 80000000 3f800000 bf800000 3dcccccd 3f000000 3fc00000 40200000 c0200000 40400000 3eaaaaab 40490fdb 402df854 7f7fffff ff7fffff 00800000 00000001 34000000 3f800001 4b000000 4b000002 7f800000 ff800000 7fc00000 bea3995b bfdb72e3 bf88d892 3e37a342 bfe005f0 bfba877e 3f53e6af bf5ac503 3e0f1d3f 3f9b0816 be055357 bfa493e2 3ea0a0f5 bedf315f bf0cde2a 3ffdb7d9 bf55c025 bfae107d bf74bbe0 3fabf58c b281c81b 488189b7 c1c47558 d026987a 4695b778 44bb1223 3244ca3a 341d2b07 cec1f11e cb82f777 c11b7a5d 4325b9a2 cf125664 3af78809 344051e2 b4167603 3bb2afec 41d7ff8d b40f1d00 b053f72b beabfc12 3efd48d3 3f63cdb5 beed72d0 3f720b23 befe93f7 3ece390b bf4bd20f 3f01ac97 bf061bc0 bf6dba18 3ecf38b9 3f05cae8 bf6f49ed 3ebf80e5 bdbaa713 3f0a518d 3f4df59d 3f5e9c2a 3f60e5ff 3f792eed bf2963fe 3a75cdfd be5ce33d 3f800004 3f801000 3ffc07af 4058346d 3f800007 3f800795 3fed7791 3fe745c2 3f800004 3f8005b1 3ff148be 411fd50e ab11396c 3221754e b8b86357 bab032f8 aafeb008 31691a3e 376bed13 bbb5c32f 2ad11b15 b181b6fa b87125bc 3bce0d8f c196aefc bfa05e61 c190d443 41a55f35 41c5170d c1d749ef 4062f689 c1decc28 c0ff3d93 bfb204d5 40ae695b c144245a 40000000 40800000 41000000 44800000 3e800000 41200000 42c80000 447a0000 49742400 3a83126f 41d80000 42a00000 c2a00000\012out float32 137 : 00000000 80000000 3fc90fdb bfc90fdb 3dcd2494 3f060a92 ffc00000 ffc00000 ffc00000 ffc00000 3eadff1b ffc00000 ffc00000 ffc00000 ffc00000 00800000 00000001 34000000 ffc00000 ffc00000 ffc00000 ffc00000 ffc00000 7fc00000 bea684ea ffc00000 ffc00000 3e38a2f6 ffc00000 ffc00000 3f799de7 bf832a04 3e0f9594 ffc00000 be05b484 ffc00000 3ea36345 bee6f1e3 bf152a9f ffc00000 bf7cf1e2 ffc00000 bfa2f260 ffc00000 b281c81b ffc00000 ffc00000 ffc00000 ffc00000 ffc00000 3244ca3a 341d2b07 ffc00000 ffc00000 ffc00000 ffc00000 ffc00000 3af78813 344051e2 b4167603 3bb2b026 ffc00000 b40f1d00 b053f72b beaf6526 3f0479ea 3f8c6b94 bef6e869 3f9e99f0 bf053896 3ed44006 bf6bc314 3f07fa8e bf0d2710 bf986825 3ed5577e 3f0cc834 bf9a8e8e 3ec44692 bdbae979 3f122011 3f6f546f 3f86f457 3f894f52 3fab750f bf391a75 3a75cdff be5ea338 ffc00000 ffc00000 ffc00000 ffc00000 ffc00000 ffc00000 ffc00000 ffc00000 ffc00000 ffc00000 ffc00000 ffc00000 ab11396c 3221754e b8b86357 bab032fb aafeb008 31691a3e 376bed13 bbb5c36c 2ad11b15 b181b6fa b87125bc 3bce0de8 ffc00000 ffc00000 ffc00000 ffc00000 ffc00000 ffc00000 ffc00000 ffc00000 ffc00000 ffc00000 ffc00000 ffc00000 ffc00000 ffc00000 ffc00000 ffc00000 3e815f4e ffc00000 ffc00000 ffc00000 ffc00000 3a831270 ffc00000 ffc00000 ffc00000\012case complex128/hard\012tol 0\012whole 4\012in x complex128 9 : 4000000000000000 0000000000000000 4000000000000000 8000000000000000 c000000000000000 0000000000000000 c000000000000000 8000000000000000 3ff0000000000000 0000000000000000 3ddb7cdfd9d7bdbb 0000000000000000 6974e718d7d7625a 6974e718d7d7625a 7ff0000000000000 3ff0000000000000 3fe0000000000000 3ddb7cdfd9d7bdbb\012out complex128 9 : 3ff921fb54442d18 3ff5124271980434 3ff921fb54442d18 bff5124271980434 bff921fb54442d18 3ff5124271980434 bff921fb54442d18 bff5124271980434 3ff921fb54442d18 0000000000000000 3ddb7cdfd9d7bdbb 0000000000000000 3fe921fb54442d18 407cd8e8678a909d 3ff921fb54442d18 7ff0000000000000 3fe0c152382d7366 3ddfbd7b90d4d7c2\012case complex128/random\012tol 0\012whole 4\012in x complex128 60 : bfeee39e21df0d3c bfdadf1cb8a48220 3ff816f977408bd8 bff38e4a966c9d28 3ff7a12a0e173692 bfc1b3b57451efb0 bfe2d739d3eec03c bfe34736327936e4 bff5508646414264 bfee1f4ac9d277bc bfe9137c4635de48 3ff3978b8b25415e bfc1aaab9fbb16e0 3fdef411f74406b8 bf99122ce9131800 bffdd530a40f121e bfff85bf10e8fe66 bff3743eaf4715b6 3ff28ad8ef2443b4 bff26fd1a616ac00 3ff8b5bcafe9ca9e 3fe57c4d9814ed74 bfce608ca274cd60 3ff048e0f91260f2 bfdce804b0532900 bffb80164f0d599c 3ffcdf90d83f390e bfd59546a4369020 bfe7cdcb07b5ba34 bfe2962722808444 3fc0dc012b2eee30 bfe65ee2b77335d4 bfdc8c7cee768e38 3fd9606880b64c90 bfed8a0e108eaf8c 3ff9054cdd851b24 bff893923b6201e6 3fdc0dee4bfa5848 bfc58d22698b8260 bff97048e9cffd00 bffe0da35e1490dc bffdb0c33e97f210 bfd1904266afd468 bffcfbf5de4f5912 bff88d06d76af124 3ff0fcd906a1abf2 bff9b644469481ae bfdabc67782aa578 bfb0e97955913380 3fde436ebce251f0 bff79c6e481a1366 3fe4b839bbd2ec74 3fef8cca5983f124 bff6137cf7b20a04 bff9c369ca2fa53a bfdce1de209f0390 3fc21928e28b6b40 bfd3c979af96e1f8 bfb89b2a7e75b460 bfed55ba03941bd8 bfe9c6b544d184b8 bff0edd767351576 bfd4baa1a2480940 bfba498c1f30e620 bfde334046ca9d00 bff42cf5169dfea0 bfde7e8bfc048940 3ff011fbf7cd3c20 3febbff1f02f4c44 3fd1df22e7326ce8 3ff04a14fc99f838 3fd35811cd3c6368 bfdc82f9d1e0fe20 bfee8a31fb58efd4 bfc40de168eb7be0 3fda05e03390a248 bff02f2cde78d02a 3ffb13fb930babba 3ff71c4e2798ec38 bfb8265023b4c240 3ff89e62d8887242 3fe1a6007af54dd4 3fcee3bb73a410d0 bff77a01a6e3f10c bffcf7ac32fb4156 bfbda9a614e486e0 3ff528b27ecb1456 bfcbcc5464794a20 3fdb4b80d168b930 3ff6d72219c9727a bfd02efce702f568 bffb093ab57fed1a 3fd921d50572af58 3ff4be2ea21cc52a 3fa1a127c2b0e240 3ff789b2618bcc7c bfb60edf1a759ea0 bffe495a2587d61e bfe39946201e0874 bff1e464651740da bfd32a6765cda990 3fe5a65b9f4702fc bfc179368c634b10 bff62c6b34ed1746 3ff59adb2ec3a49c 3ff253aae5ae2db4 bfe047f6adf8dfc8 3ffa81c0efa8daa6 bfddae04aeb87ae0 bfa08567ecb4b200 bf426e828fccc000 bfef7d7d23aeaf18 3feb61099ce730d0 3f9cffb37c2a6e80 3ff02d02040469be bff7387cecb464bc 3ff553fbdd5c257e 3ff099ad4129eca6 3ffdb047f810ddda 3ff4a905a2b9c6be\012out complex128 60 : bfed5d47982c36a2 bfe4a589cfd5f481 3fea4e814835207a bff592962d304c34 3ff71eea87e19430 bfee781266fc53a0 bfe032ec8746fb0f bfe49780512e58bf bfeb8bdfb52073c5 bff29d374ead2d1d bfde97c1e5a79438 3ff2031dca0ab6cc bfbfd7edaa49183d 3fde13412872fdad bf87b2c4c2e9611e bff61a504c8938fc bfef283198ec9662 bff8395335b13802 3fe64e7d86d0ed2d bff32453a073006a 3ff15585a61ea348 3ff2848eb4830dae bfc53c971f07672e 3fecebe47b567fe5 bfccc3731adf4ab5 bff5516c564292b5 3ff5a26ba203cf67 bff3989fcbf78ef0 bfe4a84531e0b779 bfe597b158f352ec 3fbba2cc815bb42b bfe4f7f19aba0dd1 bfdaf9a62ed8d78d 3fdb00948facffa7 bfde56c6817e3247 3ff546502c561d60 bff3970ef603b575 3ff12af06cd836eb bfb6e9b5a6d6752b bff3f3cd9b9def32 bfe82eda52193409 bffaa619d706eab1 bfc0e95c69e9c083 bff5d1ac8fdaaa8e bfec9bc9b80bb863 3ff4c65a37d77caa bff423b9af948d8b bff1d67cd174d264 bfae95fea83d788e 3fdd48e9d57fa690 bff1237ce3568b5c 3ff1c0459aa8127f 3fe177f9944ed036 bff41af891a6bc29 bff3cd0c61b9a4cb bff2047c0de68912 3fc15464bd22b61a bfd3a8bd0bcb42ab bfb221e5f807f014 bfea557fe871dcf8 bfe11177e300e605 bff08c488aa01eef bfd4fb65662d6837 bfbbb645a165eedb bfd28827b63a4e0e bff16885eea47fe2 bfd549e8429d920e 3fed996fd929b1ca 3fed1cd4ad2ae54c 3fdc309d0b917ddc 3ff0d9014f82bbdf 3fe27e48ad607c0b bfd4743fafa25779 bfec52b8dac02d55 bfc29d552de56853 3fd99c8aea38fe12 bfdf2e8e29af88de 3ff67b2d60ba13a2 3ff7b19f2e27f9a4 bfed545e8120817b 3ff26d92d5ef56ad 3ff1c9f76123872b 3fc157038fb520c7 bff2f20e66adab96 bff7e888243d5262 bff341148f732e33 3ff554ccea4e3b9a bfea6bc0b0b3f6fa 3fcf003130e7e105 3ff2da1fa4771e65 bfc06dc95032e39e bff4d7fa92f3ffd6 3fce6f799adbf42c 3ff19576f18c9b48 3f93d200c2a63c5c 3ff2dc524ecfd48e bfa4998481940449 bff65395bcd179ee bfd998ffb175151a bff0663898a27383 bfcfc1f0ea94350c 3fe4d4bc3f5636d2 bfb46d91c884a2dc bff21df3d35ab78f 3fe930c959fb68fc 3ff42d1baeb5f69b bfd0983f29879a02 3ff4ed17722d259a bfded6fedc2899a1 bfa2a3d911e5e499 bf3a46589eb015a2 bfebd78f1bd49139 3ff0635b089eecb6 3fabe24c48f2e079 3fe1497da0eddb4a bff4c019e27a2c44 3fea459d38033a21 3ff3506fb9669d94 3fed468134fd2fe8 3ff7ead9535fa11a\012case complex64/hard\012tol 0\012whole 4\012in x complex64 9 : 40000000 00000000 40000000 80000000 c0000000 00000000 c0000000 80000000 3f800000 00000000 358637bd 00000000 69045951 69045951 7f800000 3f800000 3f000000 358637bd\012out complex64 9 : 3fc90fdb 3fa89214 3fc90fdb bfa89214 bfc90fdb 3fa89214 bfc90fdb bfa89214 3fc90fdb 00000000 358637be 00000000 3f490fdb 426a6ada 3fc90fdb 7f800000 3f060a92 359afb36\012case complex64/random\012tol 0\012whole 4\012in x complex64 60 : 3d19ac3c be75d33b 3f6c2081 3f8e7315 3ffb6cde bf949f05 bf4ada28 bfd14aa4 bfd110a1 bdd20428 3e5a6dfd 3fba1cf9 bf08a490 bf95145e 3f396b62 bfc2ed29 bf7056b8 bfa81c71 be969f3e bfe2c33c bfd23eb1 bfa924c3 3d992ba8 3ff842f9 3fb91c04 3ed209f6 3fbcd55a bf1599aa bf572f45 bfc16dd0 beabd75e bf87c7e7 bfa147ab 3eaea58d bf0cc8b9 3f809353 3fb49378 bfc0ad29 bf85b46e bf11cef4 bf90ac9b bec46618 bf8b62f4 be867fa5 3d14681a bf0c604b bfcbae76 3dbbec14 bfa540a0 3f8d3fef bf5ccf4b be95e710 bfa107a3 bf84ca09 3f245ea3 3f548289 bff7f5d9 bf961578 3fac724b 3eb2c056 be892829 3f174870 3fb52869 bfcf71fe bf83379a 3f7cbe8c 3eec9f48 3fffaf3c 3f2f3049 3fa1cc58 bf84cf67 beb44eef bfde2e3a 3fb9d66e bf98cb21 3f5344f6 3ea27cbc be8741ea bfe29fea 3ff38620 bef46220 bf81d9d0 bf9da53c 3f97bb4e bf828e39 bfdcd714 3f2acf7e bf6c23e3 bf9f5b4a bc285827 bfed4c7c bf1b72b1 bf4bfd0e be87a01c bf27d684 3df2db30 bf90f149 be37b0b5 3f9f9ee3 bf75dabc be928f90 bf30f561 3fe7b082 3fb898b9 bfdec6b8 bfaa5cf9 3fe60ac9 bfb49e50 3ff1032e 3f3955cc 3f5dcfd2 bf214e33 3facee70 3f0c0d4e 3ecbc351 3faa2138 3e7007f1 3ff5ca7c bf18d592 bfedb9e5\012out complex64 60 : 3d15747f be73aeb0 3f15f4c4 3f8cca9c 3f7df4c0 bfbfa3b0 becc8c35 bfab48f4 bfbef01e bf89e050 3df6edc7 3f966609 beaf4256 bf850089 3ec59b74 bfa2cf92 bf0a0cb4 bf9b15c3 be136c35 bfac3d68 bf563faa bfb73b20 3d0c58b7 3fb55958 3f9b6d28 3f8003b3 3f8de39a bf8ad755 bee41e4e bfa4d9c1 be6a795d bf716d58 bf98502e 3f526af2 bec3c796 3f704b84 3f32171a bfb68862 bf633992 bf4f7efe bf89a1e2 bf3ce633 bf939944 bf1bf50e 3d022244 bf0636ae bfbf9b6e 3f858fae bf46ce8d 3f9c3bc7 bf656fe5 bee7fee2 bf495f59 bf96b4d0 3ef9597e 3f567afd bf7b00c2 bfbec15d 3f9c9eb3 3f664fc3 be6c95f2 3f132bc3 3f2a7bc3 bfbc3cf3 bf2f5d48 3f8811e0 3e51c014 3fbb1142 3ed38abd 3f902e40 bf83b816 bf237fcb bf5346f5 3fc0997e bf5859b4 3f85933e 3e9f1efe be8c4cf7 bf368777 3fd39180 bea9b805 bf6e959a bf385fc0 3f9e4dc2 bef7ede2 bfb5dc8a 3ef61cc0 bf68db32 bfc749f4 bf2fc2f1 bf9aa7fe bfa74a77 bf55b9da bec5225c bf346819 3e1ec296 bfa40c62 bf17f619 3f50008b bf91675b be7121a3 bf295ada 3f59f6ba 3fc3323c bf5db259 bfbbdce3 3f5b7d72 bfc17591 3f9401e6 3facb654 3f3986f6 bf43cbbe 3f8a3a6a 3f7d8dfc 3e72d52f 3f8f37d3 3ddd259a 3fb4cf1f be8e5e43 bfb4ce19\012"}
;
string_0_sysvq0asl const asinCases_0_asimnp42o1 = {
  .bytes_0 = 8227365626727984894ull, .more_0 = (&strlit_0_I17652122827204855424_asimnp42o1)}
;
