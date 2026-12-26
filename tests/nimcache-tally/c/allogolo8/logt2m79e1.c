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
LongString_0_sysvq0asl const strlit_0_I9790731104948969463_logt2m79e1 = {
  .fullLen_0 = IL64(14165), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "narry-reference 1\012numpy 2.5.5\012function log10\012case float64/edges-and-random\012tol 2\012in x float64 137 : 0000000000000000 8000000000000000 3ff0000000000000 bff0000000000000 3fb999999999999a 3fe0000000000000 3ff8000000000000 4004000000000000 c004000000000000 4008000000000000 3fd5555555555555 400921fb54442d18 4005bf0a8b145769 7fefffffffffffff ffefffffffffffff 0010000000000000 0000000000000001 3cb0000000000000 3ff0000000000001 4330000000000000 4330000000000002 7ff0000000000000 fff0000000000000 7ff8000000000000 3ff6a1d1bfa9bc6e bff00a2ab5c9ae70 3ff936855300107a bff0ef9ee215d83e bff0d3f049c7df88 bff292eb4b80a538 3fdb008998979f70 3ff756f3004049d2 bfb7b1281cd6a980 bffffc3c81ac5f36 3fef0e89691bfb1c bfec96ab5c1a7030 3fff3e6867de63b8 bfc5e0b395768de0 bff2f8ae088e4fac bfe3e3e31cd10f8c bfe12e8fb63b168c bffd1189516ee5c0 3feba1e78a5deb9c 3fe2b3c5d11c35ac 3eb7d237e6ee54b0 412614a97e90841a 403028c5b2c39416 410106c81411e6c7 4107bd8ca2188cf4 c2735cee5899d171 c218782ce9663da8 412cba1eca8f4ae1 bf259a1df7843052 3dfebe86ef401784 c20bc9fe24b2049c c1558e60432c44f3 c1d923520d760c9d c276c73fea91461e c098d0e06db23768 40d0442aab476b10 bfc3ba75da2e8a40 bda14b9dfe67cd4d be83d8b6ed1bd56d c0677738258e42fb 3fe85ba53282319a 3fdec9aac3ff91d8 3fdb17ef181888d4 3fe1a31302dc569e 3fe1e0e5c241b2ec 3fe664b5e4c1f7fa 3feec4005770e536 bfb59184cd839100 bfd0ca1d67080d9c 3fba2611bacc9e80 3fd8efe4dc7c669c bfcbed4e6b0001b8 bfd02e34fb7df8dc 3fe092b2d8bfdde2 bfb5241a8d3e3170 bfe9a8f9e5ae1348 3fe49371f939a0fe bfed956b284fbd08 bfeee210a28a1a08 3fe2dd0bbe964a42 3fcac680104ad448 bfa46908a9cc68e0 bfec185e08dc9d8e 3fda8b5d4f1cbeac 3ff00000716f288e 3ff00353f2f01e0c 3ffe7ff1721ab72c 401a4dde47341cb7 3ff000001603666f 3ff0006d63d6e668 3ff7f400edd992d2 4024359446228ab4 3ff000000726aad5 3ff000f2d7c1b738 3ff2de6ff5555a8c 40005ac9a7309a8c bd58209ab9bc28cb be3c5e5fa254f8de 3f0cac788a0e8cb0 bf73780f78006727 3d5d83ad79bf39d8 3e3d60d60021a4f4 3ef13ae11308a313 3f839a0fc343953c bd2605d695224c7c be386a9157ba22d7 3f18dac0ff527955 3f70556e7409ea33 c0370ae6d4d96582 c02a635cc18ac1a2 c0112b7ed777206c bfff0dcad27e14f0 c03ce51e4129a4ff c035cfba8e02aa9d c03d98a92b26f3d1 4038285c5f8fc844 bfeed61342cdeb40 c0379abb4b25ab60 c02742131db0383e c033bd49169eb756 4000000000000000 4010000000000000 4020000000000000 4090000000000000 3fd0000000000000 4024000000000000 4059000000000000 408f400000000000 412e848000000000 3f50624dd2f1a9fc 403b000000000000 4054000000000000 c054000000000000\012out float64 137 : fff0000000000000 fff0000000000000 0000000000000000 fff8000000000000 bff0000000000000 bfd34413509f79ff 3fc68a288b60b7fc 3fd977d95ec10c02 fff8000000000000 3fde8927964fd5fd bfde8927964fd5fd 3fdfd14db31ba3bb 3fdbcb7b1526e50e 40734413509f79ff fff8000000000000 c0733a7146f72a42 c07434e6420f4374 c02f4e9f6303263e 3c9bcb7b1526e50d 402f4e9f6303263e 402f4e9f6303263e 7ff0000000000000 fff8000000000000 7ff8000000000000 3fc347064fced8a8 fff8000000000000 3fc947d01bdd788d fff8000000000000 fff8000000000000 fff8000000000000 bfd7fc6f7ca6a3c2 3fc4fd1be160dd1b fff8000000000000 fff8000000000000 bf8a9c5534497e59 fff8000000000000 3fd299e799d2fb9a fff8000000000000 fff8000000000000 fff8000000000000 fff8000000000000 fff8000000000000 bfb050a8a02143a2 bfcddb58a68e7888 c017641a61ce3ed9 40177017112e0c7b 3ff355b1efe135cc 401493fbc30ae52a 401527cfc21aeeae fff8000000000000 fff8000000000000 4017e51c4816a0f6 fff8000000000000 c022b2d98bacab5e fff8000000000000 fff8000000000000 fff8000000000000 fff8000000000000 fff8000000000000 4010e2e7fd60cfe7 fff8000000000000 fff8000000000000 fff8000000000000 fff8000000000000 bfbe56936001d598 bfd456dd96c6e313 bfd7e4648e194753 bfd08ef37e966842 bfd02e2eb9ec1e6f bfc3d805529690a0 bf917e82be795e47 fff8000000000000 fff8000000000000 bfefb48ca99d74d1 bfda328860aac525 fff8000000000000 fff8000000000000 bfd249b0f9fa0493 fff8000000000000 fff8000000000000 bfc88c926e1d2bfa fff8000000000000 fff8000000000000 bfcd61318db9cab8 bfe5be408c62f67b fff8000000000000 fff8000000000000 bfd876151dd26a42 3e88a1c594840f6f 3f371d8b51119a40 3fd1ee6a3aed1b3b 3fea2cc438f89a7f 3e631ed89defa27a 3f07c0a3a9830645 3fc66e5843199f61 3ff01284c26a3ed9 3e48d863bd9a5450 3f1a5cff379965dd 3fb2561d56f18576 3fd3e01140634b4e fff8000000000000 fff8000000000000 c0110c6043537f4b fff8000000000000 c028c1338a486ac4 c0205472310218b6 c013232365898496 c00026fb43104e30 fff8000000000000 fff8000000000000 c01017b0a393f25c c00331b70e177d96 fff8000000000000 fff8000000000000 fff8000000000000 fff8000000000000 fff8000000000000 fff8000000000000 fff8000000000000 3ff620fe20ddde49 fff8000000000000 fff8000000000000 fff8000000000000 fff8000000000000 3fd34413509f79ff 3fe34413509f79ff 3fece61cf8ef36fe 4008151824c7587f bfe34413509f79ff 3ff0000000000000 4000000000000000 4008000000000000 4018000000000000 c008000000000000 3ff6e6ddb0bbe07e 3ffe730e7c779b7f fff8000000000000\012case float32/edges-and-random\012tol 2\012in x float32 137 : 00000000 80000000 3f800000 bf800000 3dcccccd 3f000000 3fc00000 40200000 c0200000 40400000 3eaaaaab 40490fdb 402df854 7f7fffff ff7fffff 00800000 00000001 34000000 3f800001 4b000000 4b000002 7f800000 ff800000 7fc00000 bea3995b bfdb72e3 bf88d892 3e37a342 bfe005f0 bfba877e 3f53e6af bf5ac503 3e0f1d3f 3f9b0816 be055357 bfa493e2 3ea0a0f5 bedf315f bf0cde2a 3ffdb7d9 bf55c025 bfae107d bf74bbe0 3fabf58c b281c81b 488189b7 c1c47558 d026987a 4695b778 44bb1223 3244ca3a 341d2b07 cec1f11e cb82f777 c11b7a5d 4325b9a2 cf125664 3af78809 344051e2 b4167603 3bb2afec 41d7ff8d b40f1d00 b053f72b beabfc12 3efd48d3 3f63cdb5 beed72d0 3f720b23 befe93f7 3ece390b bf4bd20f 3f01ac97 bf061bc0 bf6dba18 3ecf38b9 3f05cae8 bf6f49ed 3ebf80e5 bdbaa713 3f0a518d 3f4df59d 3f5e9c2a 3f60e5ff 3f792eed bf2963fe 3a75cdfd be5ce33d 3f800004 3f801000 3ffc07af 4058346d 3f800007 3f800795 3fed7791 3fe745c2 3f800004 3f8005b1 3ff148be 411fd50e ab11396c 3221754e b8b86357 bab032f8 aafeb008 31691a3e 376bed13 bbb5c32f 2ad11b15 b181b6fa b87125bc 3bce0d8f c196aefc bfa05e61 c190d443 41a55f35 41c5170d c1d749ef 4062f689 c1decc28 c0ff3d93 bfb204d5 40ae695b c144245a 40000000 40800000 41000000 44800000 3e800000 41200000 42c80000 447a0000 49742400 3a83126f 41d80000 42a00000 c2a00000\012out float32 137 : ff800000 ff800000 00000000 ffc00000 bf800000 be9a209b 3e345145 3ecbbecc ffc00000 3ef4493e bef4493d 3efe8a6f 3ede5bd9 421a209b ffc00000 c217b819 c23369f4 c0dd8edf 335e5bd7 40dd8edf 40dd8edf 7f800000 ffc00000 7fc00000 ffc00000 ffc00000 ffc00000 bf3f1003 ffc00000 ffc00000 bda82793 ffc00000 bf5ac830 3daa6a1e ffc00000 ffc00000 bf00e1e3 ffc00000 ffc00000 3e9822f1 ffc00000 ffc00000 ffc00000 3e034ae3 ffc00000 40ad8f2c ffc00000 ffc00000 40890a15 404b34c7 c0fe1cd0 c0dab485 ffc00000 ffc00000 ffc00000 400e0a76 ffc00000 c02e540b c0d7e669 ffc00000 c010dad6 3fb736d1 ffc00000 ffc00000 ffc00000 be9c7fa7 bd4f954c ffc00000 bcc77263 ffc00000 beca34b1 ffc00000 be973ce5 ffc00000 ffc00000 bec921ac be90491f ffc00000 bedaabf9 ffc00000 be88e359 bdc17359 bd789b99 bd666a21 bc40098c ffc00000 c041c9ef ffc00000 345e5bd5 395e4df3 3e96a6ee 3f0757ed 34c29058 38d2b78e 3e896add 3e838a3c 345e5bd5 389e2d93 3e8cf697 3f7fe225 ffc00000 c1006e6e ffc00000 ffc00000 ffc00000 c1078336 c09b4320 ffc00000 c146e1b5 ffc00000 ffc00000 c00ce4e8 ffc00000 ffc00000 ffc00000 3fa85e1a 3fb21f1f ffc00000 3f0cbe11 ffc00000 ffc00000 ffc00000 3f3c865e ffc00000 3e9a209b 3f1a209b 3f6730e8 4040a8c2 bf1a209b 3f800000 40000001 40400001 40c00001 c0400001 3fb736ee 3ff39874 ffc00000\012case complex128/hard\012tol 0\012whole 4\012in x complex128 3 : 408f400000000000 0000000000000000 c08f400000000000 8000000000000000 0000000000000000 0000000000000000\012out complex128 3 : 4008000000000000 0000000000000000 4008000000000000 bff5d47c4cb2fba0 fff0000000000000 0000000000000000\012case complex128/random\012tol 0\012whole 4\012in x complex128 60 : bfeee39e21df0d3c bfdadf1cb8a48220 3ff816f977408bd8 bff38e4a966c9d28 3ff7a12a0e173692 bfc1b3b57451efb0 bfe2d739d3eec03c bfe34736327936e4 bff5508646414264 bfee1f4ac9d277bc bfe9137c4635de48 3ff3978b8b25415e bfc1aaab9fbb16e0 3fdef411f74406b8 bf99122ce9131800 bffdd530a40f121e bfff85bf10e8fe66 bff3743eaf4715b6 3ff28ad8ef2443b4 bff26fd1a616ac00 3ff8b5bcafe9ca9e 3fe57c4d9814ed74 bfce608ca274cd60 3ff048e0f91260f2 bfdce804b0532900 bffb80164f0d599c 3ffcdf90d83f390e bfd59546a4369020 bfe7cdcb07b5ba34 bfe2962722808444 3fc0dc012b2eee30 bfe65ee2b77335d4 bfdc8c7cee768e38 3fd9606880b64c90 bfed8a0e108eaf8c 3ff9054cdd851b24 bff893923b6201e6 3fdc0dee4bfa5848 bfc58d22698b8260 bff97048e9cffd00 bffe0da35e1490dc bffdb0c33e97f210 bfd1904266afd468 bffcfbf5de4f5912 bff88d06d76af124 3ff0fcd906a1abf2 bff9b644469481ae bfdabc67782aa578 bfb0e97955913380 3fde436ebce251f0 bff79c6e481a1366 3fe4b839bbd2ec74 3fef8cca5983f124 bff6137cf7b20a04 bff9c369ca2fa53a bfdce1de209f0390 3fc21928e28b6b40 bfd3c979af96e1f8 bfb89b2a7e75b460 bfed55ba03941bd8 bfe9c6b544d184b8 bff0edd767351576 bfd4baa1a2480940 bfba498c1f30e620 bfde334046ca9d00 bff42cf5169dfea0 bfde7e8bfc048940 3ff011fbf7cd3c20 3febbff1f02f4c44 3fd1df22e7326ce8 3ff04a14fc99f838 3fd35811cd3c6368 bfdc82f9d1e0fe20 bfee8a31fb58efd4 bfc40de168eb7be0 3fda05e03390a248 bff02f2cde78d02a 3ffb13fb930babba 3ff71c4e2798ec38 bfb8265023b4c240 3ff89e62d8887242 3fe1a6007af54dd4 3fcee3bb73a410d0 bff77a01a6e3f10c bffcf7ac32fb4156 bfbda9a614e486e0 3ff528b27ecb1456 bfcbcc5464794a20 3fdb4b80d168b930 3ff6d72219c9727a bfd02efce702f568 bffb093ab57fed1a 3fd921d50572af58 3ff4be2ea21cc52a 3fa1a127c2b0e240 3ff789b2618bcc7c bfb60edf1a759ea0 bffe495a2587d61e bfe39946201e0874 bff1e464651740da bfd32a6765cda990 3fe5a65b9f4702fc bfc179368c634b10 bff62c6b34ed1746 3ff59adb2ec3a49c 3ff253aae5ae2db4 bfe047f6adf8dfc8 3ffa81c0efa8daa6 bfddae04aeb87ae0 bfa08567ecb4b200 bf426e828fccc000 bfef7d7d23aeaf18 3feb61099ce730d0 3f9cffb37c2a6e80 3ff02d02040469be bff7387cecb464bc 3ff553fbdd5c257e 3ff099ad4129eca6 3ffdb047f810ddda 3ff4a905a2b9c6be\012out complex128 60 : 3f96d13d66dd1785 bff2faa550faa48c 3fd268a0656df9cd bfd2f3f7e865d07c 3fc5eae853287cd6 bfa4c30939a4d723 bfb3122c70f32344 bff04af37bc7d801 3fcb3337941f74c4 bff18e36bf5aaf8f 3fc4ccbc4c67d417 3fedbdd9b079d9df bfd31a245a3604bd 3fe9b17d29ed1c2e 3fd151b12882b5ac bfe6033317315eab 3fd7553ac8a34f23 bff1fce304f88691 3fcb4e328774a026 bfd5c02b88d2979e 3fccf8dabb2cf5ea 3fc6cc2fd4e29827 3f939d8fe10b1ce9 3fe9037dbfa55894 3fcff6c1d5370a32 bfe966b956e4a0b7 3fd0e299a644e852 bfb48a3f5bedac4f bf99bc5a87d1fb05 bff1393586869a9b bfc2ee47e29a9b7a bfe33df07d1e7d60 bfccb1006f7f8d20 3ff0c7e2f96da090 3fd0950b90c22590 3fed3daa56f3347d 3fca09081fe863e8 3ff3e5fa59e1606f 3fca15f5150323c4 bfe74bd8a46936df 3fdafc916a799246 bff06a2a8edcf977 3fd0d47b20aa6a79 bfe7eb633b55f80e 3fd156675b38f8a5 3ff19fbeba609aee 3fcc3002ccefce5f bff410121dcc14da bfd48c52eb7dc99b 3fe7c254564b864c 3fca86731e8ee6e2 3ff2f4f7520eaef7 3fcd5c4ebde2fb52 bfda6a3fc43fb869 3fcc9528935b6289 bff3ee6689f4e847 bfddfce2f137c992 bfdfbcec95b5c15e bfa21ed9da116848 bfe748283345fc7e 3fbfb0480a9d1999 bfeedf7c6ea389da bfde00e1b3539bd9 bff3b25a621afada 3fc08886e0ba5deb bfeace744ccd2987 3fa78a8f5ef63452 3febfc641f585554 bfa4b7fd5e17a88c 3fc15159f92b42d1 3f9ac0f3b343f890 3fc00af3ad23df67 3f970ff532298ea7 bfebe6439c2d0eb2 bfd716c032a8905f 3feaf0f8bc25384b 3fd2de68977dccdf 3fed511bb22ffa56 3fc48f0745f9bb01 bf9d00dc65853067 3fcb5067b2b099c2 3fc321df5ae2d795 3fc60e485e957635 bfe390891ef782a2 3fd08e2f190c5b30 bff562cafc4f130e 3fc0468ed58b1f07 bfb218b9840283c7 3fc629b7184f9baa 3fe1cb9d43b6aad1 3fcdc6e72c44f66a bfe7e4f8cf880c79 3fc0df2d7dc92d9f 3fe1be18fbe4ef8d 3fc5795d58374e39 3fe5813aa4aeb581 3fd1c3dad7e40ed3 bfe676521c246132 3fbb029b1e04e3fe bfeccb280f1535e8 bfc0bf828a39d3ef 3feb9f04c19e7767 3fc26868d2aa48f3 bfe731cfb2a450df 3fcfc31b101401c0 3fd38daae4429b28 3fce9151b09d7dae 3fe9f894274a4ed9 bfd54a7a95089ecc bff558e8dc509584 bf7c916a523a7d1c bfe5d684e6332d75 bfb14745fdeb728e 3f8d6db0fc1f0b07 3fcfb33aedd25229 bfdabf8ff5e70e73 3fcd2485f4c324ef 3fd26217fda27540 3fd6aba6dceea843 3fd0e5fba7b82a0b\012case complex64/hard\012tol 0\012whole 4\012in x complex64 3 : 447a0000 00000000 c47a0000 80000000 00000000 00000000\012out complex64 3 : 40400000 00000000 40400000 bfaea3e3 ff800000 00000000\012case complex64/random\012tol 0\012whole 4\012in x complex64 60 : 3d19ac3c be75d33b 3f6c2081 3f8e7315 3ffb6cde bf949f05 bf4ada28 bfd14aa4 bfd110a1 bdd20428 3e5a6dfd 3fba1cf9 bf08a490 bf95145e 3f396b62 bfc2ed29 bf7056b8 bfa81c71 be969f3e bfe2c33c bfd23eb1 bfa924c3 3d992ba8 3ff842f9 3fb91c04 3ed209f6 3fbcd55a bf1599aa bf572f45 bfc16dd0 beabd75e bf87c7e7 bfa147ab 3eaea58d bf0cc8b9 3f809353 3fb49378 bfc0ad29 bf85b46e bf11cef4 bf90ac9b bec46618 bf8b62f4 be867fa5 3d14681a bf0c604b bfcbae76 3dbbec14 bfa540a0 3f8d3fef bf5ccf4b be95e710 bfa107a3 bf84ca09 3f245ea3 3f548289 bff7f5d9 bf961578 3fac724b 3eb2c056 be892829 3f174870 3fb52869 bfcf71fe bf83379a 3f7cbe8c 3eec9f48 3fffaf3c 3f2f3049 3fa1cc58 bf84cf67 beb44eef bfde2e3a 3fb9d66e bf98cb21 3f5344f6 3ea27cbc be8741ea bfe29fea 3ff38620 bef46220 bf81d9d0 bf9da53c 3f97bb4e bf828e39 bfdcd714 3f2acf7e bf6c23e3 bf9f5b4a bc285827 bfed4c7c bf1b72b1 bf4bfd0e be87a01c bf27d684 3df2db30 bf90f149 be37b0b5 3f9f9ee3 bf75dabc be928f90 bf30f561 3fe7b082 3fb898b9 bfdec6b8 bfaa5cf9 3fe60ac9 bfb49e50 3ff1032e 3f3955cc 3f5dcfd2 bf214e33 3facee70 3f0c0d4e 3ecbc351 3faa2138 3e7007f1 3ff5ca7c bf18d592 bfedb9e5\012out complex64 60 : bf1d4b89 bf1d6779 3e23d6c2 3ec364ec 3eb76f6c be6d6acb 3e84c971 bf60cfc2 3e5b0f4d bfab2793 3e2b3423 3f1e71f5 3ddc6076 bf5e6aae 3e6863b9 befa907a 3e5501af bf73a378 3e822f73 bf40ef73 3ea5d54b bf88faa5 3e9377a6 3f2a5aeb 3e3545eb 3df5d8ab 3e4d54b2 be27ba2d 3e738e53 bf6713b3 3d3dd512 bf50b571 3ded0339 3f9ff178 3d7126bb 3f665490 3ea106e7 beb5d8a3 3d9a8a4f bf92e3cf 3d9d6571 bf9c73bf 3d49e7dd bfa17b44 be851ecf bf274dfb 3e4f5251 3fab702d 3e6b8e9e 3f875318 bd260f24 bf9c7305 3e5972c1 bf884e8b 3cabb881 3ecae3d1 3eb5bc90 bf906225 3e1300d1 3de1870b be406069 3f5df56d 3eaa6130 bebda8b2 3e1cf55e 3f84068e 3e9fa68c 3f155cc1 3e215c43 3eeef21a 3d2299e6 bf9c7362 3eb59762 3f87eb29 3e259c0d 3f8d0390 bec4acfd be9a5c72 3ed45f6d 3f80fb9c 3d4b6801 bf5f88c6 3e6e6e46 3f840ae8 3e9a9992 bf69ffe5 3d66a789 bed208d3 3dc2eb0b bfae2e70 3e9496f7 bf9d0b70 bd9b6317 bf9ccc97 be3497a2 3fa4b172 3d732bec bfa5e80c 3e49ba0c be91ec8a be01060e bf5a4a5b 3eba9656 3e95978f 3eae6952 bf8a590e 3eb7bf38 be9401cb 3e9c0ab4 3e233dc0 3cf52864 be8bcf74 3e278ffe 3e2b1b4c 3e11a0b7 3f0e4b89 3e92b905 3f21229f 3e9497af bf51380e\012"}
;
string_0_sysvq0asl const log10Cases_0_logt2m79e1 = {
  .bytes_0 = 8227365626727984894ull, .more_0 = (&strlit_0_I9790731104948969463_logt2m79e1)}
;
