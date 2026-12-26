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
LongString_0_sysvq0asl const strlit_0_I5497945281785286992_squb48q7x = {
  .fullLen_0 = IL64(17308), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "narry-reference 1\012numpy 2.5.5\012function square\012case float64/edges-and-random\012tol 0\012in x float64 137 : 0000000000000000 8000000000000000 3ff0000000000000 bff0000000000000 3fb999999999999a 3fe0000000000000 3ff8000000000000 4004000000000000 c004000000000000 4008000000000000 3fd5555555555555 400921fb54442d18 4005bf0a8b145769 7fefffffffffffff ffefffffffffffff 0010000000000000 0000000000000001 3cb0000000000000 3ff0000000000001 4330000000000000 4330000000000002 7ff0000000000000 fff0000000000000 7ff8000000000000 3ff6a1d1bfa9bc6e bff00a2ab5c9ae70 3ff936855300107a bff0ef9ee215d83e bff0d3f049c7df88 bff292eb4b80a538 3fdb008998979f70 3ff756f3004049d2 bfb7b1281cd6a980 bffffc3c81ac5f36 3fef0e89691bfb1c bfec96ab5c1a7030 3fff3e6867de63b8 bfc5e0b395768de0 bff2f8ae088e4fac bfe3e3e31cd10f8c bfe12e8fb63b168c bffd1189516ee5c0 3feba1e78a5deb9c 3fe2b3c5d11c35ac 3eb7d237e6ee54b0 412614a97e90841a 403028c5b2c39416 410106c81411e6c7 4107bd8ca2188cf4 c2735cee5899d171 c218782ce9663da8 412cba1eca8f4ae1 bf259a1df7843052 3dfebe86ef401784 c20bc9fe24b2049c c1558e60432c44f3 c1d923520d760c9d c276c73fea91461e c098d0e06db23768 40d0442aab476b10 bfc3ba75da2e8a40 bda14b9dfe67cd4d be83d8b6ed1bd56d c0677738258e42fb 3fe85ba53282319a 3fdec9aac3ff91d8 3fdb17ef181888d4 3fe1a31302dc569e 3fe1e0e5c241b2ec 3fe664b5e4c1f7fa 3feec4005770e536 bfb59184cd839100 bfd0ca1d67080d9c 3fba2611bacc9e80 3fd8efe4dc7c669c bfcbed4e6b0001b8 bfd02e34fb7df8dc 3fe092b2d8bfdde2 bfb5241a8d3e3170 bfe9a8f9e5ae1348 3fe49371f939a0fe bfed956b284fbd08 bfeee210a28a1a08 3fe2dd0bbe964a42 3fcac680104ad448 bfa46908a9cc68e0 bfec185e08dc9d8e 3fda8b5d4f1cbeac 3ff00000716f288e 3ff00353f2f01e0c 3ffe7ff1721ab72c 401a4dde47341cb7 3ff000001603666f 3ff0006d63d6e668 3ff7f400edd992d2 4024359446228ab4 3ff000000726aad5 3ff000f2d7c1b738 3ff2de6ff5555a8c 40005ac9a7309a8c bd58209ab9bc28cb be3c5e5fa254f8de 3f0cac788a0e8cb0 bf73780f78006727 3d5d83ad79bf39d8 3e3d60d60021a4f4 3ef13ae11308a313 3f839a0fc343953c bd2605d695224c7c be386a9157ba22d7 3f18dac0ff527955 3f70556e7409ea33 c0370ae6d4d96582 c02a635cc18ac1a2 c0112b7ed777206c bfff0dcad27e14f0 c03ce51e4129a4ff c035cfba8e02aa9d c03d98a92b26f3d1 4038285c5f8fc844 bfeed61342cdeb40 c0379abb4b25ab60 c02742131db0383e c033bd49169eb756 4000000000000000 4010000000000000 4020000000000000 4090000000000000 3fd0000000000000 4024000000000000 4059000000000000 408f400000000000 412e848000000000 3f50624dd2f1a9fc 403b000000000000 4054000000000000 c054000000000000\012out float64 137 : 0000000000000000 0000000000000000 3ff0000000000000 3ff0000000000000 3f847ae147ae147c 3fd0000000000000 4002000000000000 4019000000000000 4019000000000000 4022000000000000 3fbc71c71c71c71c 4023bd3cc9be45de 401d8e64b8d4ddad 7ff0000000000000 7ff0000000000000 0000000000000000 0000000000000000 3970000000000000 3ff0000000000002 4670000000000000 4670000000000004 7ff0000000000000 7ff0000000000000 7ff8000000000000 400001b2b380d324 3ff0145be1689b6e 4003dd8d35d3b4be 3ff1ed4264f7bac2 3ff1b2d7f3425d78 3ff58fd67d879acc 3fc6c8e833cf8277 400105e991b30f7b 3f818a7e6d65e28e 400ff87974aabba8 3fee2430d6303c5b 3fe98a714b435d93 400e8163ff26036e 3f9dea2b148fd1a1 3ff67ea0adae6905 3fd8b9e92d59f2e6 3fd27378e2a03527 400a67d27fccc855 3fe7dc69e1ea26ac 3fd5dc60fa3407f8 3d81bb955a0f3a2a 425e78eccacd5a28 407051f34b8fc3ee 42121e6c0a7b0dad 42219cdcf0a81a2c 44f76ed1d546c820 4442b606af2ee3ca 4269c9f0688b259f 3e5d2a5b2acfcfae 3c0d89ab652a3fe4 442821d7e67bcad5 42bd0aaf9f3fadf3 43c3bf5731584af4 450036d085fcd995 41433ea410436123 41b08977c1b07f8f 3f985354dda354ee 3b52b2151be5c1eb 3d189e29c64f6a58 40e1351cdff655f9 3fe28a7e42a7600f 3fcd9f171c4cb339 3fc6f0755f567a2b 3fd3710679851840 3fd3fa416aee1d96 3fdf576e1ed4b6f6 3fed94312822d5ac 3f7d132816d4968f 3fb19e33f4afaea4 3f855e0a19b1fa44 3fc36eddb3bce803 3fa85f5426e11e06 3fb05cef68517833 3fd12aa6b9428b7b 3f7bef172a6ae98d 3fe49382be6b26c1 3fda75ebb07f74e1 3feb598be85ec2f7 3fedce1c3bc37542 3fd63d48414bbdc5 3fa6675f6d43b957 3f5a09472a3851e7 3fe8aab71da3b2b7 3fc604d6943e142b 3ff00000e2de5440 3ff006a89713cd07 400d11e441898bca 40459f46af735605 3ff000002c06ccfc 3ff000daca99af8f 4001ee05e413fff5 405986a61b05124b 3ff000000e4d55ad 3ff001e5bde93871 3ff640904de776fe 4010b79674e7975b 3ac231094ef9d56b 3c89263daf0c35cb 3e29b174832ba05d 3ef7b0a9a517ef8d 3acb38c844abd4b4 3c8af8a8e9d4e69a 3df28df6f49a8090 3f1803b0df3eded5 3a5e50103b796288 3c82a13ce9108961 3e434df8e91e7988 3ef0aca5109f3c90 408097af88bea307 4065c2ab417be2a6 40326ce3c790d21e 400e22bee9a4d5e2 408a175d6b2a1f7b 407dbbd2a860af85 408b5f8ae8cedbfd 40823cbd77513a73 3fedb6fc3eeb3322 408169596b01a7e4 4060e783e993331e 40785a4ce5bd37a0 4010000000000000 4030000000000000 4050000000000000 4130000000000000 3fb0000000000000 4059000000000000 40c3880000000000 412e848000000000 426d1a94a2000000 3eb0c6f7a0b5ed8d 4086c80000000000 40b9000000000000 40b9000000000000\012case float32/edges-and-random\012tol 0\012in x float32 137 : 00000000 80000000 3f800000 bf800000 3dcccccd 3f000000 3fc00000 40200000 c0200000 40400000 3eaaaaab 40490fdb 402df854 7f7fffff ff7fffff 00800000 00000001 34000000 3f800001 4b000000 4b000002 7f800000 ff800000 7fc00000 bea3995b bfdb72e3 bf88d892 3e37a342 bfe005f0 bfba877e 3f53e6af bf5ac503 3e0f1d3f 3f9b0816 be055357 bfa493e2 3ea0a0f5 bedf315f bf0cde2a 3ffdb7d9 bf55c025 bfae107d bf74bbe0 3fabf58c b281c81b 488189b7 c1c47558 d026987a 4695b778 44bb1223 3244ca3a 341d2b07 cec1f11e cb82f777 c11b7a5d 4325b9a2 cf125664 3af78809 344051e2 b4167603 3bb2afec 41d7ff8d b40f1d00 b053f72b beabfc12 3efd48d3 3f63cdb5 beed72d0 3f720b23 befe93f7 3ece390b bf4bd20f 3f01ac97 bf061bc0 bf6dba18 3ecf38b9 3f05cae8 bf6f49ed 3ebf80e5 bdbaa713 3f0a518d 3f4df59d 3f5e9c2a 3f60e5ff 3f792eed bf2963fe 3a75cdfd be5ce33d 3f800004 3f801000 3ffc07af 4058346d 3f800007 3f800795 3fed7791 3fe745c2 3f800004 3f8005b1 3ff148be 411fd50e ab11396c 3221754e b8b86357 bab032f8 aafeb008 31691a3e 376bed13 bbb5c32f 2ad11b15 b181b6fa b87125bc 3bce0d8f c196aefc bfa05e61 c190d443 41a55f35 41c5170d c1d749ef 4062f689 c1decc28 c0ff3d93 bfb204d5 40ae695b c144245a 40000000 40800000 41000000 44800000 3e800000 41200000 42c80000 447a0000 49742400 3a83126f 41d80000 42a00000 c2a00000\012out float32 137 : 00000000 00000000 3f800000 3f800000 3c23d70b 3e800000 40100000 40c80000 40c80000 41100000 3de38e3a 411de9e7 40ec7325 7f800000 7f800000 00000000 00000000 28800000 3f800002 56800000 56800004 7f800000 7f800000 7fc00000 3dd1194b 403c1dc4 3f924da5 3d03bad0 40440a64 4007e92b 3f2f6614 3f3af421 3ca0035f 3fbbc596 3c8adf67 3fd39b9e 3dc9932f 3e42970d 3e9b077d 407b74e7 3f32794e 3fecb4d6 3f69f6ad 3fe703e9 2583968f 51831829 4416c3e5 60d8d432 4daf1e2a 4a08b380 25174649 28c0fb9c 5e12ed72 57860088 42bcdace 46d691a3 5ea74d4e 366f57ca 29107aed 28b0dd04 37f9723a 44363f3e 28a002d3 212f8160 3de71570 3e7a9906 3f4ab674 3e5c3dc9 3f64d90f 3e7d29f4 3e261fda 3f2246d0 3e835ec9 3e8c8220 3f5cc218 3e27bcc8 3e8bd8ec 3f5fab1e 3e0f4197 3c081735 3e95780c 3f25b349 3f419338 3f45934d 3f728c52 3ee02a59 356c03ec 3d3e975b 3f800008 3f802002 40781f21 41369883 3f80000e 3f800f2a 405c469a 4050eef7 3f800008 3f800b62 40636a0a 42c794b1 16a4c432 24cba984 3204cef4 35f28c3e 167d61c9 235440c8 2f596d1c 38010d95 162acd3b 238373d5 31632812 3825d9d3 43b1630e 3fc8ec38 43a3def7 43d5a7bb 4417bc7c 44350d45 41493837 4441e6b8 427e7bba 3ff79571 41eda6c6 431647af 40800000 41800000 42800000 49800000 3d800000 42c80000 461c4000 49742400 5368d4a5 358637be 44364000 45c80000 45c80000\012case int8/edges-and-random\012tol 0\012in x int8 32 : 0 1 2 3 7 10 127 126 63 -1 -2 -3 -7 -10 -128 -127 -84 -29 11 35 -82 9 -69 -80 113 22 106 -36 -5 106 -88 60\012out int8 32 : 0 1 4 9 49 100 1 4 -127 1 4 9 49 100 0 1 -112 73 121 -55 68 81 -103 0 -31 -28 -28 16 25 -28 64 16\012case int16/edges-and-random\012tol 0\012in x int16 32 : 0 1 2 3 7 10 32767 32766 16383 -1 -2 -3 -7 -10 -32768 -32767 95 -13 42 28 83 7 96 -18 696 -19602 16815 29460 -1581 -21668 -15596 -4920\012out int16 32 : 0 1 4 9 49 100 1 4 -32767 1 4 9 49 100 0 1 9025 169 1764 784 6889 49 9216 324 25664 836 21921 -1648 9193 2320 31120 23616\012case int32/edges-and-random\012tol 0\012in x int32 32 : 0 1 2 3 7 10 2147483647 2147483646 1073741823 -1 -2 -3 -7 -10 -2147483648 -2147483647 27 79 -45 -72 -30 93 43 13 2077225764 -267188032 -2040726877 -832927588 -2076223692 1105315320 1402797765 940067632\012out int32 32 : 0 1 4 9 49 100 1 4 -2147483647 1 4 9 49 100 0 1 729 6241 2025 5184 900 8649 1849 169 -1289396976 1288474624 -1098202167 1721114384 -1454611824 -2029543360 1000571801 -921360128\012case int64/edges-and-random\012tol 0\012in x int64 32 : 0 1 2 3 7 10 9223372036854775807 9223372036854775806 4611686018427387903 -1 -2 -3 -7 -10 -9223372036854775808 -9223372036854775807 77 -24 60 43 -71 -94 62 -43 1375592186919864862 23690464129098702 2969234821691483433 3924717289196767102 952204423799833892 3247021597699038812 990623088980745520 4152274136511100768\012out int64 32 : 0 1 4 9 49 100 1 4 -9223372036854775807 1 4 9 49 100 0 1 5929 576 3600 1849 5041 8836 3844 1849 6838935068620184452 -3083940125631579708 -4134240487275175791 -3656441114797858300 8435138121116577040 -1606344044658577136 -8667056007114135296 3430346669445243904\012case uint8/edges-and-random\012tol 0\012in x uint8 25 : 0 1 2 3 7 10 255 254 127 58 17 31 83 26 24 16 7 184 223 4 21 133 168 63 97\012out uint8 25 : 0 1 4 9 49 100 1 4 1 36 33 193 233 164 64 0 49 64 65 16 185 25 64 129 193\012case uint16/edges-and-random\012tol 0\012in x uint16 25 : 0 1 2 3 7 10 65535 65534 32767 67 42 8 86 96 64 97 68 1089 19672 52450 55303 37217 11864 37876 1560\012out uint16 25 : 0 1 4 9 49 100 1 4 1 4489 1764 64 7396 9216 4096 9409 4624 6273 63040 63364 53297 1729 48704 8336 8768\012case uint32/edges-and-random\012tol 0\012in x uint32 25 : 0 1 2 3 7 10 4294967295 4294967294 2147483647 50 59 77 22 92 18 35 59 3872603644 1828387500 2269400809 165126430 2337753222 3188606756 1075801085 171112912\012out uint32 25 : 0 1 4 9 49 100 1 4 1 2500 3481 5929 484 8464 324 1225 3481 208277520 2909037456 3256537105 566935428 3818890788 1270152464 3570628617 3372632320\012case uint64/edges-and-random\012tol 0\012in x uint64 25 : 0 1 2 3 7 10 18446744073709551615 18446744073709551614 9223372036854775807 65 2 23 35 7 25 75 94 2818024760549019087 1591451137247348730 473796454270006890 6347570878210737730 779234684503397560 2264406908458089370 3170028243807291605 6977927629216905908\012out uint64 25 : 0 1 4 9 49 100 1 4 1 4225 4 529 1225 49 625 5625 8836 10797741848603372897 3424336200998297636 18063764849863549924 8504209667560122628 11195495347853804608 8629208762118199460 13517869412734566713 13825040142895156880\012case complex128/hard\012tol 0\012in x complex128 4 : 3ff0000000000001 3ff0000000000000 7ff0000000000000 0000000000000000 6974e718d7d7625a 6974e718d7d7625a 3ff0000000000000 3ff0000000000000\012out complex128 4 : 3cc0000000000000 4000000000000001 7ff0000000000000 fff8000000000000 fff8000000000000 7ff0000000000000 0000000000000000 4000000000000000\012case complex128/random\012tol 0\012in x complex128 60 : bfeee39e21df0d3c bfdadf1cb8a48220 3ff816f977408bd8 bff38e4a966c9d28 3ff7a12a0e173692 bfc1b3b57451efb0 bfe2d739d3eec03c bfe34736327936e4 bff5508646414264 bfee1f4ac9d277bc bfe9137c4635de48 3ff3978b8b25415e bfc1aaab9fbb16e0 3fdef411f74406b8 bf99122ce9131800 bffdd530a40f121e bfff85bf10e8fe66 bff3743eaf4715b6 3ff28ad8ef2443b4 bff26fd1a616ac00 3ff8b5bcafe9ca9e 3fe57c4d9814ed74 bfce608ca274cd60 3ff048e0f91260f2 bfdce804b0532900 bffb80164f0d599c 3ffcdf90d83f390e bfd59546a4369020 bfe7cdcb07b5ba34 bfe2962722808444 3fc0dc012b2eee30 bfe65ee2b77335d4 bfdc8c7cee768e38 3fd9606880b64c90 bfed8a0e108eaf8c 3ff9054cdd851b24 bff893923b6201e6 3fdc0dee4bfa5848 bfc58d22698b8260 bff97048e9cffd00 bffe0da35e1490dc bffdb0c33e97f210 bfd1904266afd468 bffcfbf5de4f5912 bff88d06d76af124 3ff0fcd906a1abf2 bff9b644469481ae bfdabc67782aa578 bfb0e97955913380 3fde436ebce251f0 bff79c6e481a1366 3fe4b839bbd2ec74 3fef8cca5983f124 bff6137cf7b20a04 bff9c369ca2fa53a bfdce1de209f0390 3fc21928e28b6b40 bfd3c979af96e1f8 bfb89b2a7e75b460 bfed55ba03941bd8 bfe9c6b544d184b8 bff0edd767351576 bfd4baa1a2480940 bfba498c1f30e620 bfde334046ca9d00 bff42cf5169dfea0 bfde7e8bfc048940 3ff011fbf7cd3c20 3febbff1f02f4c44 3fd1df22e7326ce8 3ff04a14fc99f838 3fd35811cd3c6368 bfdc82f9d1e0fe20 bfee8a31fb58efd4 bfc40de168eb7be0 3fda05e03390a248 bff02f2cde78d02a 3ffb13fb930babba 3ff71c4e2798ec38 bfb8265023b4c240 3ff89e62d8887242 3fe1a6007af54dd4 3fcee3bb73a410d0 bff77a01a6e3f10c bffcf7ac32fb4156 bfbda9a614e486e0 3ff528b27ecb1456 bfcbcc5464794a20 3fdb4b80d168b930 3ff6d72219c9727a bfd02efce702f568 bffb093ab57fed1a 3fd921d50572af58 3ff4be2ea21cc52a 3fa1a127c2b0e240 3ff789b2618bcc7c bfb60edf1a759ea0 bffe495a2587d61e bfe39946201e0874 bff1e464651740da bfd32a6765cda990 3fe5a65b9f4702fc bfc179368c634b10 bff62c6b34ed1746 3ff59adb2ec3a49c 3ff253aae5ae2db4 bfe047f6adf8dfc8 3ffa81c0efa8daa6 bfddae04aeb87ae0 bfa08567ecb4b200 bf426e828fccc000 bfef7d7d23aeaf18 3feb61099ce730d0 3f9cffb37c2a6e80 3ff02d02040469be bff7387cecb464bc 3ff553fbdd5c257e 3ff099ad4129eca6 3ffdb047f810ddda 3ff4a905a2b9c6be\012out complex128 60 : 3fe82cf2fcf39016 3fe9f04e6ae73c31 3fe8bc55a0deec46 c00d7184705bb4e4 40014bac9b8fe7c7 bfda24a3b06b7fdb bf90acc69cd89840 3fe6b36f8e1a7401 3fec6f20a320f701 40041055b495bb88 bfec548f870d95a0 bffeb4a62b91e16f bfcb80ae1a705796 bfc116c02d8f6ff7 c00bceba322559bd 3fb75f7fc9f50756 400339a07a5ed776 401329ec06734772 3f8f3beb2ec4a780 c0055dca44305c7a 3ffef2c1fca1769e 4000973ff9588768 bfef58b91e962bfe bfdeeaea3be22ead c006005cb06590a3 3ff8d7782e738b3d 4009246d16a46842 bff37967c5903e81 3fcba54aee311ff4 3feba6e7f1081e87 bfde2ae4f58ccca1 bfc7927d071c708f 3fa561f6ab9d84cc bfd6a3c44c82a0d6 bff97e4b6a0fdebe c00718bf837fc6be 4001567d71d8af8b bff58bd2eb479e92 c003feed3dd81526 3fe121e1f5eb8988 3fb5acbad33acbc0 401be25e6dacb9e9 c009a6711747663c 3fefd1092a6011cd 3ff3a2a1c1c47cba c00a110106058491 4003437101371361 3ff57b796db0d93c bfcc0ffbaef9cee8 bfaffd0a394f46f9 3ffc228017312f9b bffe936600d22ffc bfedd02b4e8d707a c005c401eb7639e8 40031ce6aeebe43c 3ff740d566b0a9dd bfb35a392285f75c bfb661c6438692b5 bfea98980e6276a3 3fc68e89b4220234 bfde1f5f16c2b8d0 3ffb45dfa64564ac 3fb8280f72858f8c 3fb10747d94c5b6e bff5e0d5b7edd150 3ff30a75f25c6ea9 bfe9044992beb3bc bfeea0d2aa3d0895 3fe5919d5b87b90e 3fdefef0d4129c55 3fee3ea015757521 3fe3b1a27f0d19e3 bfe6cb9f35805e1f 3feb35eb929d274b bfc2053575de1d67 bfc04ef5d1f25b4b bffd74a5302dc059 c00b63d235812b24 40009e8fbc5b53c5 bfd170e61b0e9abe 400081b4cc302d64 3ffb27b504c8a3c5 c000c1ee3bddf102 bfe6a9748dfe0dc3 400a1d6b46bde49a 3fdada066b57e501 3ffb3a0cd822f399 bfe26171da279552 bffdb1e6fac011f5 3ff37b68efaea5f6 c00654a19d5b1058 3feb58a09600a6f3 bff86ca915acf2e3 3ff04a82a42c1d3c c0014dd35608c83b 3fb9ef6198a6b022 c00c9afcb0fa3427 3fd4e0813974efbf bfec03419fc06f74 3ff5ea9da333e41f bfd78e28b4814c61 bfd9eeed6654aa90 bffe6e4d792d0b3c 3fd8372d6b744147 3fe05cc8319046d2 4008bf30a91b13c8 c003e2c1848749f3 bffaf8f962fe00be 3fcb64fc7f438d0b 3f9ea57bfcf8f217 bfeefd0de6d58e8c 3f5223563d8b9013 3fe766549dbbce43 3fa8cfaf3eeeb5d8 bff158abf36f45a7 c00779ceb8f2447f 3fe66a1edd021c86 400620d5e8c141f6 3ffc691375f24e55 40132afd31a4aa59\012case complex64/hard\012tol 0\012in x complex64 4 : 3f800001 3f800000 7f800000 00000000 69045951 69045951 3f800000 3f800000\012out complex64 4 : 34800000 40000001 7f800000 ffc00000 ffc00000 7f800000 00000000 40000000\012case complex64/random\012tol 0\012in x complex64 60 : 3d19ac3c be75d33b 3f6c2081 3f8e7315 3ffb6cde bf949f05 bf4ada28 bfd14aa4 bfd110a1 bdd20428 3e5a6dfd 3fba1cf9 bf08a490 bf95145e 3f396b62 bfc2ed29 bf7056b8 bfa81c71 be969f3e bfe2c33c bfd23eb1 bfa924c3 3d992ba8 3ff842f9 3fb91c04 3ed209f6 3fbcd55a bf1599aa bf572f45 bfc16dd0 beabd75e bf87c7e7 bfa147ab 3eaea58d bf0cc8b9 3f809353 3fb49378 bfc0ad29 bf85b46e bf11cef4 bf90ac9b bec46618 bf8b62f4 be867fa5 3d14681a bf0c604b bfcbae76 3dbbec14 bfa540a0 3f8d3fef bf5ccf4b be95e710 bfa107a3 bf84ca09 3f245ea3 3f548289 bff7f5d9 bf961578 3fac724b 3eb2c056 be892829 3f174870 3fb52869 bfcf71fe bf83379a 3f7cbe8c 3eec9f48 3fffaf3c 3f2f3049 3fa1cc58 bf84cf67 beb44eef bfde2e3a 3fb9d66e bf98cb21 3f5344f6 3ea27cbc be8741ea bfe29fea 3ff38620 bef46220 bf81d9d0 bf9da53c 3f97bb4e bf828e39 bfdcd714 3f2acf7e bf6c23e3 bf9f5b4a bc285827 bfed4c7c bf1b72b1 bf4bfd0e be87a01c bf27d684 3df2db30 bf90f149 be37b0b5 3f9f9ee3 bf75dabc be928f90 bf30f561 3fe7b082 3fb898b9 bfdec6b8 bfaa5cf9 3fe60ac9 bfb49e50 3ff1032e 3f3955cc 3f5dcfd2 bf214e33 3facee70 3f0c0d4e 3ecbc351 3faa2138 3e7007f1 3ff5ca7c bf18d592 bfedb9e5\012out complex64 60 : bd664a08 bc9390a2 bec68714 4003642e 4020a66a c091f71e c002ebb6 4025d740 402a0fdd 3eab8309 c004649f 3f1ecca2 bf8929cc 3f9f254e bfe5b26c c00d2f26 bf57f2a8 401dd39c c043535b 3f856b73 3f73a56e 408ae994 c070662f 3e948a5d 3ff62877 3f97e02f 3feaddfe bfdcb30d bfc9dd4e 402296f1 bf819db5 3f364984 3fbc51c3 bf5c0e04 bf34e278 bf8d6ac3 be8d23ec c087e8bf 3f4447ce 3f984e92 3f90afb6 3f5dfbb2 3f8ef3fa 3f127697 be9946dc bd22c181 40218433 be958445 3ee5e70c c0365bbb 3f28833f 3f014bf4 3f01a68c 40270e0b be8dbe22 3f88722f 40182f2a 40915ed9 3fd8b98f 3f70d210 be8e0f10 bea21aff bf1f9d84 c092cc57 3d9c00e8 c0018c67 c071b330 3fec54a1 bf9093ce 3fdd7269 3f73da62 3f3b158f 3f67b258 c0a14982 3f3e6ca2 bffc312a 3cfd5c24 be2bb33b bef84950 c0d79487 bf4d2227 3f77eac0 3de4b2e0 c03adf9c bff7db3c 40613fd1 becfb3e9 bf9d8f3a 3fc66197 3cd19590 40445daf 4010179f 3f1094be 3ed8240e 3ed4e00f be1f387d 3fa0023a 3ed0010f 3f21fe9b c0194b72 becab098 3eca9e5c 3f99283e 40a71116 3fa0fb49 409440de 3f9e90bf c0a24dd8 40415bb6 402e7c12 3eb51a0a bf8bc375 3fc35342 3fbd36c4 bfcdda5a 3f876a25 c06878f5 3f667574 c045f225 400decb3\012"}
;
string_0_sysvq0asl const squareCases_0_squb48q7x = {
  .bytes_0 = 8227365626727984894ull, .more_0 = (&strlit_0_I5497945281785286992_squb48q7x)}
;
