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
LongString_0_sysvq0asl const strlit_0_I8165142839545115295_cosl916zf = {
  .fullLen_0 = IL64(14476), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "narry-reference 1\012numpy 2.5.5\012function cosh\012case float64/edges-and-random\012tol 2\012in x float64 137 : 0000000000000000 8000000000000000 3ff0000000000000 bff0000000000000 3fb999999999999a 3fe0000000000000 3ff8000000000000 4004000000000000 c004000000000000 4008000000000000 3fd5555555555555 400921fb54442d18 4005bf0a8b145769 7fefffffffffffff ffefffffffffffff 0010000000000000 0000000000000001 3cb0000000000000 3ff0000000000001 4330000000000000 4330000000000002 7ff0000000000000 fff0000000000000 7ff8000000000000 3ff6a1d1bfa9bc6e bff00a2ab5c9ae70 3ff936855300107a bff0ef9ee215d83e bff0d3f049c7df88 bff292eb4b80a538 3fdb008998979f70 3ff756f3004049d2 bfb7b1281cd6a980 bffffc3c81ac5f36 3fef0e89691bfb1c bfec96ab5c1a7030 3fff3e6867de63b8 bfc5e0b395768de0 bff2f8ae088e4fac bfe3e3e31cd10f8c bfe12e8fb63b168c bffd1189516ee5c0 3feba1e78a5deb9c 3fe2b3c5d11c35ac 3eb7d237e6ee54b0 412614a97e90841a 403028c5b2c39416 410106c81411e6c7 4107bd8ca2188cf4 c2735cee5899d171 c218782ce9663da8 412cba1eca8f4ae1 bf259a1df7843052 3dfebe86ef401784 c20bc9fe24b2049c c1558e60432c44f3 c1d923520d760c9d c276c73fea91461e c098d0e06db23768 40d0442aab476b10 bfc3ba75da2e8a40 bda14b9dfe67cd4d be83d8b6ed1bd56d c0677738258e42fb 3fe85ba53282319a 3fdec9aac3ff91d8 3fdb17ef181888d4 3fe1a31302dc569e 3fe1e0e5c241b2ec 3fe664b5e4c1f7fa 3feec4005770e536 bfb59184cd839100 bfd0ca1d67080d9c 3fba2611bacc9e80 3fd8efe4dc7c669c bfcbed4e6b0001b8 bfd02e34fb7df8dc 3fe092b2d8bfdde2 bfb5241a8d3e3170 bfe9a8f9e5ae1348 3fe49371f939a0fe bfed956b284fbd08 bfeee210a28a1a08 3fe2dd0bbe964a42 3fcac680104ad448 bfa46908a9cc68e0 bfec185e08dc9d8e 3fda8b5d4f1cbeac 3ff00000716f288e 3ff00353f2f01e0c 3ffe7ff1721ab72c 401a4dde47341cb7 3ff000001603666f 3ff0006d63d6e668 3ff7f400edd992d2 4024359446228ab4 3ff000000726aad5 3ff000f2d7c1b738 3ff2de6ff5555a8c 40005ac9a7309a8c bd58209ab9bc28cb be3c5e5fa254f8de 3f0cac788a0e8cb0 bf73780f78006727 3d5d83ad79bf39d8 3e3d60d60021a4f4 3ef13ae11308a313 3f839a0fc343953c bd2605d695224c7c be386a9157ba22d7 3f18dac0ff527955 3f70556e7409ea33 c0370ae6d4d96582 c02a635cc18ac1a2 c0112b7ed777206c bfff0dcad27e14f0 c03ce51e4129a4ff c035cfba8e02aa9d c03d98a92b26f3d1 4038285c5f8fc844 bfeed61342cdeb40 c0379abb4b25ab60 c02742131db0383e c033bd49169eb756 4000000000000000 4010000000000000 4020000000000000 4090000000000000 3fd0000000000000 4024000000000000 4059000000000000 408f400000000000 412e848000000000 3f50624dd2f1a9fc 403b000000000000 4054000000000000 c054000000000000\012out float64 137 : 3ff0000000000000 3ff0000000000000 3ff8b07551d9f550 3ff8b07551d9f550 3ff0147f40224b38 3ff20ac1862ae8d0 4002d1bc21e22022 40188776e4b30aa3 40188776e4b30aa3 402422a497d6185e 3ff0e5ab9d68e233 40272f147fee4000 401e70c4a4f41684 7ff0000000000000 7ff0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000 3ff8b07551d9f552 7ff0000000000000 7ff0000000000000 7ff0000000000000 7ff0000000000000 7ff8000000000000 40016e14eb59f932 3ff8bc6d03e8e112 40042a7ed6ff7d40 3ff9d50a3cc1db8f 3ff9b21a50c47ecb 3ffc0c1fe3bafa4e 3ff171ff2505739b 400221cf37caca54 3ff0118db3289d98 400e1227a8a57483 3ff8254cb3525cf9 3ff6d2444befc2e2 400cc2633fca5cd2 3ff03bf9a8f58431 3ffca0dd7d2715a3 3ff3310b293435a6 3ff25cc191140fca 4009421f885778c4 3ff658627f0c7d8f 3ff2cfb015de785c 3ff00000000011bc 7ff0000000000000 4153e009d402f545 7ff0000000000000 7ff0000000000000 7ff0000000000000 7ff0000000000000 7ff0000000000000 3ff0000003a54b66 3ff0000000000000 7ff0000000000000 7ff0000000000000 7ff0000000000000 7ff0000000000000 7ff0000000000000 7ff0000000000000 3ff030bf56865ea8 3ff0000000000000 3ff0000000000031 50cc756d2eaf2cae 3ff4dd093ddb6434 3ff1e32761c30a0a 3ff1748af98940a8 3ff27e098eeb9dc4 3ff29015d16397ea 3ff4148813bb6523 3ff7fb6f20ddda2c 3ff00e8bc7bde672 3ff08dc107189082 3ff01562cc06a5f1 3ff13ae204930d35 3ff061e079673258 3ff0839a5c81b729 3ff231b87736617e 3ff00df993e79bec 3ff56cf895095672 3ff36c51936f8fbb 3ff756a95e20cf9f 3ff80c4252e3808c 3ff2dc82261ed972 3ff059f144a8a440 3ff003414524718a 3ff692bac9748b08 3ff16561bb8f2d87 3ff8b075d728d244 3ff8b45f10bad91f 400b8163dfb2283b 40766d90148b9883 3ff8b0756bb8b005 3ff8b0f5e2404244 4002c4fbd554901b 40c7e2190c848ba8 3ff8b0755a415c57 3ff8b192c0950fed 3ffc7a1403af19b9 400f69ee4fb2402a 3ff0000000000000 3ff0000000000000 3ff000000066c5d2 3ff0000bd85648b2 3ff0000000000000 3ff0000000000000 3ff00000000946fc 3ff000300779c5e5 3ff0000000000000 3ff0000000000000 3ff000000134df8e 3ff00008565341ab 41f2f0d5f7d474d6 411064a0f0427da1 40424a4e593bacfa 400c6ef803827978 4279c0be030c864f 41d61ea18e91c475 4289f6f7781220b6 420ce1fb10928327 3ff8058a05794c7c 42009c28febf42ff 40eb6b9cef5394e7 41a648ad3fdfa81d 400e18fa0df2d9bc 403b4ee858de3e80 409749eaa93f4e76 7ff0000000000000 3ff080ab05ca6146 40c5829dd053712d 48e3494a9b171bf5 7ff0000000000000 7ff0000000000000 3ff000008637bdc2 424ef822f7f6731d 47155779b984f3eb 47155779b984f3eb\012case float32/edges-and-random\012tol 2\012in x float32 137 : 00000000 80000000 3f800000 bf800000 3dcccccd 3f000000 3fc00000 40200000 c0200000 40400000 3eaaaaab 40490fdb 402df854 7f7fffff ff7fffff 00800000 00000001 34000000 3f800001 4b000000 4b000002 7f800000 ff800000 7fc00000 bea3995b bfdb72e3 bf88d892 3e37a342 bfe005f0 bfba877e 3f53e6af bf5ac503 3e0f1d3f 3f9b0816 be055357 bfa493e2 3ea0a0f5 bedf315f bf0cde2a 3ffdb7d9 bf55c025 bfae107d bf74bbe0 3fabf58c b281c81b 488189b7 c1c47558 d026987a 4695b778 44bb1223 3244ca3a 341d2b07 cec1f11e cb82f777 c11b7a5d 4325b9a2 cf125664 3af78809 344051e2 b4167603 3bb2afec 41d7ff8d b40f1d00 b053f72b beabfc12 3efd48d3 3f63cdb5 beed72d0 3f720b23 befe93f7 3ece390b bf4bd20f 3f01ac97 bf061bc0 bf6dba18 3ecf38b9 3f05cae8 bf6f49ed 3ebf80e5 bdbaa713 3f0a518d 3f4df59d 3f5e9c2a 3f60e5ff 3f792eed bf2963fe 3a75cdfd be5ce33d 3f800004 3f801000 3ffc07af 4058346d 3f800007 3f800795 3fed7791 3fe745c2 3f800004 3f8005b1 3ff148be 411fd50e ab11396c 3221754e b8b86357 bab032f8 aafeb008 31691a3e 376bed13 bbb5c32f 2ad11b15 b181b6fa b87125bc 3bce0d8f c196aefc bfa05e61 c190d443 41a55f35 41c5170d c1d749ef 4062f689 c1decc28 c0ff3d93 bfb204d5 40ae695b c144245a 40000000 40800000 41000000 44800000 3e800000 41200000 42c80000 447a0000 49742400 3a83126f 41d80000 42a00000 c2a00000\012out float32 137 : 3f800000 3f800000 3fc583ab 3fc583ab 3f80a3fb 3f90560d 40168de1 40c43bb8 40c43bb8 41211524 3f872d5d 413978a5 40f38624 7f800000 7f800000 3f800000 3f800000 3f800000 3fc583ad 7f800000 7f800000 7f800000 7f800000 7fc00000 3f869713 40377a0c 3fd063e8 3f821055 403dbd8c 4010dd99 3fae6945 3fb1a727 3f81408c 3fe9f07c 3f811623 3ff9351c 3f8659df 3f8c5b0f 3f93df63 406cae3c 3faf458b 4004e08d 3fbf1561 4002fad3 3f800000 7f800000 50ac4a17 7f800000 7f800000 7f800000 3f800000 3f800000 7f800000 7f800000 4601b72c 7f800000 7f800000 3f80000f 3f800000 3f800000 3f80007d 5277b32f 3f800000 3f800000 3f874a1e 3f8ffc02 3fb61ca1 3f8e037a 3fbd9a5e 3f9026c5 3f8a861f 3faac20c 3f90c683 3f91f809 3fbb4575 3f8aa0a2 3f91e1e8 3fbc1bda 3f890ef3 3f808830 3f932481 3fabb552 3fb38567 3fb4a74b 3fc19412 3f9d0edd 3f800004 3f82fd53 3fc583b0 3fc5967a 4069b227 416ad102 3fc583b4 3fc58c95 40519541 40482a9b 3fc583b0 3fc58a5c 4057a0e9 462a4977 3f800000 3f800000 3f800000 3f800008 3f800000 3f800000 3f800000 3f800081 3f800000 3f800000 3f800000 3f8000a6 4c90631a 3ff24f51 4c0ae9b3 4de2634d 50ba71d1 5262adfe 418ada9b 5310de6c 44b5f0ad 400889ea 42e8d8b1 47cde70e 4070c7d0 41da7744 44ba4f55 7f800000 3f840559 462c14ef 7f800000 7f800000 7f800000 3f800004 5277c117 78aabbce 78aabbce\012case complex128/hard\012tol 0\012whole 4\012in x complex128 6 : 4086300000000000 3ff0000000000000 c086300000000000 3ff0000000000000 0000000000000000 7ff0000000000000 7ff0000000000000 0000000000000000 7ff0000000000000 3ff0000000000000 3ff0000000000000 7ff0000000000000\012out complex128 6 : 7fd57c636cf4f5f8 7fe0bb2c7615833c 7fd57c636cf4f5f8 ffe0bb2c7615833c fff8000000000000 0000000000000000 7ff0000000000000 0000000000000000 7ff0000000000000 7ff0000000000000 fff8000000000000 7ff8000000000000\012case complex128/random\012tol 0\012whole 4\012in x complex128 60 : bfeee39e21df0d3c bfdadf1cb8a48220 3ff816f977408bd8 bff38e4a966c9d28 3ff7a12a0e173692 bfc1b3b57451efb0 bfe2d739d3eec03c bfe34736327936e4 bff5508646414264 bfee1f4ac9d277bc bfe9137c4635de48 3ff3978b8b25415e bfc1aaab9fbb16e0 3fdef411f74406b8 bf99122ce9131800 bffdd530a40f121e bfff85bf10e8fe66 bff3743eaf4715b6 3ff28ad8ef2443b4 bff26fd1a616ac00 3ff8b5bcafe9ca9e 3fe57c4d9814ed74 bfce608ca274cd60 3ff048e0f91260f2 bfdce804b0532900 bffb80164f0d599c 3ffcdf90d83f390e bfd59546a4369020 bfe7cdcb07b5ba34 bfe2962722808444 3fc0dc012b2eee30 bfe65ee2b77335d4 bfdc8c7cee768e38 3fd9606880b64c90 bfed8a0e108eaf8c 3ff9054cdd851b24 bff893923b6201e6 3fdc0dee4bfa5848 bfc58d22698b8260 bff97048e9cffd00 bffe0da35e1490dc bffdb0c33e97f210 bfd1904266afd468 bffcfbf5de4f5912 bff88d06d76af124 3ff0fcd906a1abf2 bff9b644469481ae bfdabc67782aa578 bfb0e97955913380 3fde436ebce251f0 bff79c6e481a1366 3fe4b839bbd2ec74 3fef8cca5983f124 bff6137cf7b20a04 bff9c369ca2fa53a bfdce1de209f0390 3fc21928e28b6b40 bfd3c979af96e1f8 bfb89b2a7e75b460 bfed55ba03941bd8 bfe9c6b544d184b8 bff0edd767351576 bfd4baa1a2480940 bfba498c1f30e620 bfde334046ca9d00 bff42cf5169dfea0 bfde7e8bfc048940 3ff011fbf7cd3c20 3febbff1f02f4c44 3fd1df22e7326ce8 3ff04a14fc99f838 3fd35811cd3c6368 bfdc82f9d1e0fe20 bfee8a31fb58efd4 bfc40de168eb7be0 3fda05e03390a248 bff02f2cde78d02a 3ffb13fb930babba 3ff71c4e2798ec38 bfb8265023b4c240 3ff89e62d8887242 3fe1a6007af54dd4 3fcee3bb73a410d0 bff77a01a6e3f10c bffcf7ac32fb4156 bfbda9a614e486e0 3ff528b27ecb1456 bfcbcc5464794a20 3fdb4b80d168b930 3ff6d72219c9727a bfd02efce702f568 bffb093ab57fed1a 3fd921d50572af58 3ff4be2ea21cc52a 3fa1a127c2b0e240 3ff789b2618bcc7c bfb60edf1a759ea0 bffe495a2587d61e bfe39946201e0874 bff1e464651740da bfd32a6765cda990 3fe5a65b9f4702fc bfc179368c634b10 bff62c6b34ed1746 3ff59adb2ec3a49c 3ff253aae5ae2db4 bfe047f6adf8dfc8 3ffa81c0efa8daa6 bfddae04aeb87ae0 bfa08567ecb4b200 bf426e828fccc000 bfef7d7d23aeaf18 3feb61099ce730d0 3f9cffb37c2a6e80 3ff02d02040469be bff7387cecb464bc 3ff553fbdd5c257e 3ff099ad4129eca6 3ffdb047f810ddda 3ff4a905a2b9c6be\012out complex128 60 : 3ff5f656f8032c93 3fdd47ca0304a056 3fe9d75b8ff91d32 c0001bff9a507a70 400241012874fcce bfd24f8828585976 3fef11f1cd4e010f 3fd69b90049b05f3 3ff316dbdf526e88 3ff6cc0d0867c529 3fdcbda52954b7c5 bfea13a7c68db2c3 3fec999b4d67bd80 bfb07b8c7c9c0d30 bfd289560f4fc92c 3f97ffdc9bd0f7d6 3ff4536afef17b91 400a604effdd8649 3fe6c263f66dba4e bff4ff5bf6fc5927 3ffeae764b565788 3ff6411055aa27a8 3fe1488d3b82cea3 bfca17c0bb9ed321 bfc4d4600b79980a 3fdd928c2cffb187 40078fbf40f41278 bfef4da4a5367f02 3ff14031cd99bd4d 3fdc99951dc0f71b 3fe8b4e54810628a bfb5c2e8f288e9d2 3ff040626f03817f bfc6ca2c0867be13 3f84e59fb721d25c bff0f53fe40652e2 40019b59e88e79a2 bfee17339eb036f8 bf93da49685b6503 3fc5a639b5981a14 bfee1adb2bc9482e 400887660486c789 bfcfabe3105ce4ae 3fd145a2ceb62181 3ff2ed1eca18e815 bffee5e5e318ffa6 4002f7f263af6884 3fef136ade478c70 3fec8cfc4d098ffa bf9ed4fdb5820efb 3ffd5e6aafb2789d bff400f440b5b302 3fd28d88def63ca2 bff21f3ed26946fa 4002bb20a722d377 3ff0c2d7e046147d 3feec9b7a1de916e bfa619bc2abecbad 3fe38f4e47964ce3 3fb38ec36506321b 3fe5126a0e493e59 3fe8f87bd218de3d 3ff0c2039736b77f 3fa14c1bd96b4878 3fd5b9d25c952fa5 3fddd778306b7cf1 3fe3285923ddb70b bfdab789c4aa9aba 3ff588e9cbd3e8ce 3fd149b7e8167962 3ff7e60d520d7ef7 3fd6ec8758ed1589 3fe45dc6299e4fe8 3fd80a8e2fff491c 3fedc09e858db9bd bfafdafff0dd3d55 bfc82ab5c4753a6d bff2f2aa8ae508c1 4001d244804d6d35 bfc8227f987612c2 40009a2594cb4938 3ff2a0939a0400bb 3fbb39a27de4f230 bfcf05f94dbc6ff4 4008f06cd19a2827 3fd602e2a6ee9a94 3fff65a4ea6085ed bfd8095c556735c4 3fc3f6bc43c533cf 3fdbd77a16f8a9b4 bfbf5b92d51916c2 3fd03db086ab7b17 3fd2b1b1b074eaa4 3fd8d197a6163a23 3fb97d9d02f4f737 3fa18ba3e39c63f0 bfd455f52ccfec45 3fb4f313d720e106 3fe0b301b419aef7 3fe2bfac7f8767cb 3fea142180c604ef bfc85c299bf51942 3fc7c23f21e087f0 3fc13a978e80199c 3feb300a5dcf33b7 3ffa3ac095df6d23 bfb8dcda546afe6d bfe0ee180287f623 3ff1be075ad331f0 3f8fc052713c0a13 3fe1b76987e10037 3f3eb2be00cc2f45 3ff636a9cf77cc13 3f9bf28b499fd9aa 3fc7bf11293ba649 bff2f08993143c96 3ff07ee1d9967db6 3ff84f5e1149736c 3fecebe66fb07e2f 4007fc867a8c03ec\012case complex64/hard\012tol 0\012whole 4\012in x complex64 6 : 42b20000 3f800000 c2b20000 3f800000 00000000 7f800000 7f800000 00000000 7f800000 3f800000 3f800000 7f800000\012out complex64 6 : 7eb67e35 7f0e1ba6 7eb67e35 ff0e1ba6 ffc00000 00000000 7f800000 00000000 7f800000 7f800000 ffc00000 7fc00000\012case complex64/random\012tol 0\012whole 4\012in x complex64 60 : 3d19ac3c be75d33b 3f6c2081 3f8e7315 3ffb6cde bf949f05 bf4ada28 bfd14aa4 bfd110a1 bdd20428 3e5a6dfd 3fba1cf9 bf08a490 bf95145e 3f396b62 bfc2ed29 bf7056b8 bfa81c71 be969f3e bfe2c33c bfd23eb1 bfa924c3 3d992ba8 3ff842f9 3fb91c04 3ed209f6 3fbcd55a bf1599aa bf572f45 bfc16dd0 beabd75e bf87c7e7 bfa147ab 3eaea58d bf0cc8b9 3f809353 3fb49378 bfc0ad29 bf85b46e bf11cef4 bf90ac9b bec46618 bf8b62f4 be867fa5 3d14681a bf0c604b bfcbae76 3dbbec14 bfa540a0 3f8d3fef bf5ccf4b be95e710 bfa107a3 bf84ca09 3f245ea3 3f548289 bff7f5d9 bf961578 3fac724b 3eb2c056 be892829 3f174870 3fb52869 bfcf71fe bf83379a 3f7cbe8c 3eec9f48 3fffaf3c 3f2f3049 3fa1cc58 bf84cf67 beb44eef bfde2e3a 3fb9d66e bf98cb21 3f5344f6 3ea27cbc be8741ea bfe29fea 3ff38620 bef46220 bf81d9d0 bf9da53c 3f97bb4e bf828e39 bfdcd714 3f2acf7e bf6c23e3 bf9f5b4a bc285827 bfed4c7c bf1b72b1 bf4bfd0e be87a01c bf27d684 3df2db30 bf90f149 be37b0b5 3f9f9ee3 bf75dabc be928f90 bf30f561 3fe7b082 3fb898b9 bfdec6b8 bfaa5cf9 3fe60ac9 bfb49e50 3ff1032e 3f3955cc 3f5dcfd2 bf214e33 3facee70 3f0c0d4e 3ecbc351 3faa2138 3e7007f1 3ff5ca7c bf18d592 bfedb9e5\012out complex64 60 : 3f78d56c bc122f9c 3f24d2c6 3f732305 3fb954d7 c04d268a bdaf19aa 3f604acf 402938f0 3e811463 3df41625 3e5a9736 3ee7c37d 3f039327 3d7a0810 bf49d475 3ec024aa 3f860c7e be5520cd 3e95bbf4 3f295ecc 401a44ec beb910c3 3d8f01f1 40038833 3f4cc696 3ff59814 bf924b81 3da7c60c 3f710174 3f04149d 3e98cdeb 3fe5bc3e bf0acfe2 3f1ea536 bef9c5ba 3e11919d bff631fa 3fac25a0 3f2be5b3 3fcaf082 3f04dd5f 3fcc6edf 3eaf2512 3f5a9c67 bc9ac155 4022f272 be5ccb05 3f61891f bfc01374 3fab09d7 3e8fdc23 3f777cd1 3fb23e66 3f519807 3f01d098 3fafcfe6 40486cec 3ff6f9c5 3f1d0d1b 3f5c4251 be1aab12 bdde9667 bff7ae9f 3f5de157 bf81b7d6 beeaf4c4 3edf26ee 3ec03d4d 3f345ae2 3fbed4a7 3ed9ef86 3eb1b1aa c02eaa45 3f9c656a bf8ce35c 3f81d586 bdac92b6 bf7bf639 c02c903f 3f16e1eb 3ed77fe0 3f32ee02 bfb9ead9 be76ee5f 3f988f56 3f3e4df3 bf127a08 3ff0ad8c 3c860990 402be6f9 3fe36e88 3fa4dfa6 3e6cf4eb 3f9b68eb bdaa797c 3fd7b2d2 3e7e06f9 3f8a35a0 bfa76dc4 3f4d5f46 3e3d6d25 3ece0e48 403cbd68 3f32a3d6 402bb894 3efc5ced c0395ab7 402137f4 400815c2 3f90bb27 bf13acde 3fe13716 3f6fddb4 3e845c22 3ecb1b2d beb4228e 3e63985c beab36d7 3f1b7900\012"}
;
string_0_sysvq0asl const coshCases_0_cosl916zf = {
  .bytes_0 = 8227365626727984894ull, .more_0 = (&strlit_0_I8165142839545115295_cosl916zf)}
;
