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
LongString_0_sysvq0asl const strlit_0_I11258110608050795048_mat0xq8rf1 = {
  .fullLen_0 = IL64(12678), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "narry-reference 1\012numpy 2.5.5\012function matrix_rank\012case no-rows\012in x float64 0,3 :\012answer out int64 - : 0\012end\012case no-columns\012in x float64 4,0 :\012answer out int64 - : 0\012end\012case one-number\012in x float64 1,1 : c008000000000000\012answer out int64 - : 1\012end\012case one-row\012in x float64 1,3 : 4008000000000000 0000000000000000 4010000000000000\012answer out int64 - : 1\012end\012case one-column\012in x float64 3,1 : 4008000000000000 0000000000000000 c010000000000000\012answer out int64 - : 1\012end\012case zeros\012in x float64 4,3 : 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000\012answer out int64 - : 0\012end\012case identity\012in x float64 4,4 : 3ff0000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 3ff0000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 3ff0000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 3ff0000000000000\012answer out int64 - : 4\012end\012case two-rows-alike\012in x float64 3,3 : 3ff0000000000000 4000000000000000 4008000000000000 3ff0000000000000 4000000000000000 4008000000000000 4000000000000000 4014000000000000 4018000000000000\012answer out int64 - : 2\012end\012case column-of-zeros\012in x float64 4,3 : 0000000000000000 3ff0000000000000 4000000000000000 0000000000000000 4008000000000000 4010000000000000 0000000000000000 4014000000000000 4018000000000000 0000000000000000 401c000000000000 4020000000000000\012answer out int64 - : 2\012end\012case ones\012in x float64 5,3 : 3ff0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000\012answer out int64 - : 1\012end\012case all-values-equal\012in x float64 8,5 : bfeae8d5caf140f2 bfe419ac1639afde 3fc172b4c43875c3 3fdd472061e330ea bfeb9eca6b98970b 3fd435acf4951f27 bfb5bb5f83cced63 3ffb994d61d4958a bfcf959ed23728a8 bfe0ecfeb5abeec3 bfdc0e707e0363f9 3ff12482e795fb8a bf7bd364eee1e4df 3ff39982e8c8de2e bfe9e86ce0210173 3ff37c71cd5800c6 3fd042a69555f6f9 bfd79abcc9e24e1c 3fe7241da77714ae 3fc07b87f848f549 bfcd54683ad26dc3 3ff1d6395804647f bfb92505d79bba4a bfdfa51f97fead62 3fab5bd63c1d434f 3fd9837c4f312487 bfeb957716064f57 bfe85e1fe4cc7d39 bfa29e3397ff85a2 bff06aa286ec9591 bfc29e49bde90a07 bfe3ab901ce429c5 3fdb2b0472e331b3 3ff32420d56788ed 3ff06b2c236408f9 3ff2236261944eaf 3fc3074088d59558 3fd443b22fbd9a71 3fc5eab5349e3a36 bfdc3a95650e2aec\012answer out int64 - : 5\012end\012case huge\012in x float64 6,4 : fe3639e020400a78 fe1b7376b70ad98b fe2695dc8948fa00 fe2059ce37efaf15 7e3168c7dd28e9ce 7e43fd2cefe3e7fd fe4647e1b7d41585 7e418c1d0d0a9dec 7e2d7c9e56eb14a4 7e42b60b0378b35e 7e05a3d333d79352 fe33ecf9e709b7cd fe35ff977e871518 fe38f31078926678 fe40e79da1c3616c fe3a0542f10b243b fe28411984da8053 7e3da9aeaaf833c1 7e3013a79e2784f8 fe21a53a1c02d9ad 7e3421a774251c8a fe47ad040083d3c1 fe3e7022e68df628 7e44acf8cf5f20ab\012answer out int64 - : 4\012end\012case tiny\012in x float64 6,4 : 81a2fb41e9e8c509 81956b2cee1f2a9f 81a4b82d9662da6b 01b081b575f85712 818e7e88f0352896 019d5c8f2c543352 81a618595a9afe1e 01b3cfe01cee62e6 0189d73e0b52a527 81b437545574f905 81a223ffa1d66caa 81a8e3d680058556 81a01ce889b47ac0 01a6fe709a495cb8 81af507d4ad92112 01b0ebce481c4c30 0179d1d78a5f813c 81ad338cf9721efc 81974f133ce664cf 81ad08df708312a6 01aecbec50dc7884 01b4d134d0ebcd51 81a6e825abafc410 81b185695f8b94c5\012answer out int64 - : 4\012end\012case tall\012in x float64 30,5 : 3ffe7023b0a59948 bfca71ff9e4802f0 3ff081a8ce3a810e bffff3cfaa309b3a bfed2ef465856cb4 3ff435cb1e0724c0 bfeaee3077e53f4c bfe28d88176af350 3ff9e29c89df6ca8 3ffea9b52192b996 3ff3b7b1232ee728 3fe9a185af135ac8 3fe406e7bd7ae8a8 bfdf338b27181748 bfe1654bd38e5450 bfc4df207e991fc0 3ffe39830ee9d936 bfc58cae6cccae30 bfeaae1b4adf4180 bfff7076fc8c472c bfc92b185ebc0970 bfe1206795b7c19c 3fd0e7a4ff642070 bfd8000808826090 bfd97c1272b5fe18 bfed13e8568c16c4 bfdc91e727a402f0 3fe6e0c68336e854 bff18fd381e7ad36 3ffebc97f2cbf8ea 3fe451ce28652e5c bfeb19fafa735888 3ff81d6e97148cfc 3fc137ab00a13c50 3fd7f3a375dd4038 bfba4ab3315c8ce0 bff51dc0412b698a 3ffa2ab962d2f704 3fdc48729889a100 3fd0ded76269cb80 3fd5e60a7e3980a8 3ffed98312238388 3ff6d5c80e7a484a bfeb404c59de4de0 bfed4261f4aea434 bfd213e504f959b0 3fd9f8b1537b0a00 3f98ba38c9c79280 bfe5ac62af4d5fb0 bff388f2ad44d9ca 3fcaeb9f701fb0b0 3ff64fe880d8c6f6 3fdec5f5f077fdb0 3ff80461f99e860e bf81ad6f4cce1b00 bff7892765f1dd7a bfff89535a16805a bffc022d7efd4b58 bfe32a57d23435b8 3fe1b1be7ba54004 bfffd2845b7951ba 3ff90eacab2a0a1a 3fdd574b10c0b2b8 bff1a794ca1a8752 3fd1766e36a01d38 3ffa4fe9e1c7f384 3fcfcc6425310c40 bfe797d5af9fcb38 3fe4f0501ec41b00 bfe2d57ed46e1824 bff0489ca7e809d2 bff5d4d5f81383f6 3faba3cd94a89440 bff57730d999cbf0 3fa85765041ab5c0 3fecca65515b4860 bfd283f1a512ba78 3fe87b3e7f7197e8 3ffdc1c70e22a9a0 bfe1e03e05301838 3ffccd2b2dc7d9de bff847b342d6cd74 3ff16cad997ab4a6 3ff61213f8dac7ac 3ffd5b6e90bbf448 3ffdc830d7566282 3ff9b2244ce4b130 bfec37ef66ea82c0 3fe30b4488692870 bfe071728fa35864 bfe8a9904977a8d8 bfc2edb7bccb69c0 bfedbd6681436f80 3fcbe9dc980d4790 3ffa4f0fd9641b00 3fd2723830684b50 bfe8ddcf163ba568 3fe32735ec7c492c bfd651ea5f394420 bfd2bd237647b9c0 3ff2a4ded227ff08 3ff2ad31fa3d6c8e 3fe06f1bd9907498 bff7778291a2fc62 bfe6e156097d3954 3ffad875645da14e 3fdccfa6f39343b0 3ffcf165e0b436f2 3f9c93d4a58c1980 3ffe178a5dab717e 3fe60226e1c110c4 3fe9ab4ee97416b4 3fff95769f9aa94c 3ffcd5c155386778 bfcba1d2df4c46e0 3fe56211d556c62c 3fd1971cf60a0b38 3ffefe9d3539e826 bff301fd0a975422 bfe35d4848e67c14 3fd4e5678f42de40 3feb380b079d65a4 bffc84ee7656ddb4 bffb579ca3fdbe80 3ffb3bf8bffffe8a bfed8f9136d685f0 bffa332bf089aa60 3ff83a2db994a2e4 3ffa8b31f31f5a5e 3fe77c09ddf99118 3ffbfafc22f549d8 bff8c5d5e325c010 bff41ae12f41cde0 bff650b197b78ebe bfee5b49d4a13348 bff575f2d7591e4a bfe25fe5d7290e38 bfc9cdb0a8f749b0 3fdd585c7b6331a8 bfd123777c85ff58 bfbca008285364c0 3ffbcb88c5a223ac 3ff64578ed83e230 bfe9120894acf868 bff45cddf4825b4a bfff932f48408770 3ff278de651d6716 3ffb007828058a9e bfc27a587a4151b0 bfcab07f5f12c3c0\012answer out int64 - : 5\012end\012case wide\012in x float64 5,14 : bff2c6588006e746 3fe6a235c23d48c4 3ff7a4fb71aec8d4 3fc97e9bb4d06130 3feb42488c2ba73c 3ffe4282b9f2f17e bff100585b6e9f48 3ff055cf1560b5e4 bfd23ed86b0692a0 bffd4e7c83a73750 bff298af6954371a 3fee8a43a1787a38 bff456b61ee87bc2 3fd2a9bd8c5b8ae0 bfe439633f457dc4 3ffbe70f2dcb33c4 3ffcf3d520ca0e72 bff34eac4a2acb6a 3fe83dd7466b67f4 3ff76a4a3fdbaa0c bff0ebfedcfadf98 bfff2b28da9a6a2a bff19c6fa06f6ba2 bff4db4e2b985666 3fefcb81cbaf299c 3ff0d72365e0e7a8 bffc935b6290be08 bfe8d565520c2890 bff7343f9ae254ec 3fe4bdc0e47656ec 3fec79aca864c20c 3fff3c31c11a8e70 bffa5820df719a70 3ffd77b1311b5514 bff1fe08127e7bfe bfe665896170638c 3ff4fff0dc6f2ee0 3ff671c228bc43d4 bfe594e700194ee0 bffbcbd068e7d932 3fcf8504738fb810 3ff636bde81c8b6a 3fc72db0626cdfe0 bffab372f89d2c72 3fd51528b086d9b8 bffe5bee4a23f038 bf99454f0b1fb300 bfc1993f3ca4c4f0 3ff1250ede737ba2 3fe70f9da93a38e8 bfd31ea50941b7a8 bff78f04c522e462 bfe950681c13e25c 3ff50a1202231c1c bff02b2783ea3fce bff280b9e10a4208 bfe85e311295c784 bff1dbeee1fad258 bff5c9a598de79ee bffef9ff99e628f4 bff1aab148162388 bfa2e578245ba000 bfffa2a5799cc6e0 3fef10f15a602cec bff4f5a69d66ca8c 3ff12ee92ac9a2d0 3ff5aa8d0dded96e bfec7ed34568b2cc bfff48c74b8e1308 3ffe09cf17e73bbc\012answer out int64 - : 5\012end\012case square\012in x float64 12,12 : 3fe5b0ed2322d404 3ff48ed2e98ee1d0 3ff67b5cee47868c 3fd3b6d774257e50 bfccaed10960fbb0 bff8e987d658f806 3fdb3ef3bbd8c8b0 bfeb7b5f3c0afe24 bff28071a16f14d0 bff2458646770c58 bff41985c3bc7d70 3fd99429079c4268 3ffe4d4a9fb98c1e bff2156c252aa872 bfe6ccdb6b27a184 3ffd5361604ca326 bffe7dcd60ad38b8 3fc7d42be7bd36a0 3ffa9a273c939d84 bff3dc8f1d48f362 3ffca8088b6369d0 bffcace150474506 3ff99cdf5a826ba4 bfe65a135bd03f00 bfdb9adc83e9ec08 3ff0a2c1938d9dac bff5e1f35ee1bbc6 3fd6884fbaac12b8 3fb85311aebed760 3feb86997b5fda24 bfff4daceefb5088 3ff9176e766b324a 3fed9b638496c994 bfec5bd7a3238ca8 3ff273530bb61da6 3ff671bbcf063da4 bff0a3a7e8559df6 3fe2b7464cb0d6e0 3ff2091275b66800 3fbab67f2f209e60 bffb211cb111fa20 3ff98c0f84d3a86a 3feef12ff14a5754 bfed06d74a04d4f8 3ff9ff110d74e8f6 bfeb8275e30dfeb0 bff9670d5f44d7ac bfe3c0b709b06910 3ff938d09d4c0b98 bff1741943aa7faa 3ffdc9920573acb0 3ff3e05d0c991d38 3fee5131c84eb5b4 bffcad6def0dc716 3fd7dfe7ddde74e0 3fdd6003d00c6b90 3fd4e01f6cbfbb98 bffed0918726cd3c bfdf6b887264f2a0 3fc14f910593b490 3ff41266e2aaa0e8 3ff3ad740f0a4f6e bfe23a66f1a9de34 bffbef67851b8024 3fe8b37ddfe87b5c bfd38c635f0903c8 bff3b38746626d64 bfceb63e42b3e130 bfb9931d45034b80 bfe087aae585cec4 bff96712e886648e bff061ec737f7ac8 3ffe7a890ec3542c bfdc3cb6fa330168 bfefe1edc00b9a10 bffe4c30fe7bf3b4 bfc53d7afde64990 bffd945e3763e7e4 3feacf9bdaf13bdc bfe348a29cb46000 3fe6bb6e103151e0 bfe2345587fdfc74 3ff3642b1ad053be 3ff8a8ca1874730c bff1153be6fc468e bfcfa1c7e8817d50 3ff79eb28d690b3a 3fda410df2475568 bff3af1cd258496c bfed49af89bcb620 3ffa63a6d6598d60 3fd771ec363348d8 bf990e35d218b280 3ff2bb21e642dc0c 3ff62ed032cf03b2 3fffd462fa01de02 3ff247c12007cce2 3ff04d660471bd16 bfd9e8e38f1d8ff8 bfe019635cd93124 bfd73d78eaa14a08 3fc1b20da7043260 bfea7039c9216058 bfe090288b61d2b0 3feece5f1022a854 3ff9db7f217e0298 bfefd4b37a7ae838 bfe38634915e9c98 3ff69facdb6a328e bfeb5c8d4a987c44 3ff4abf357628536 3ffeaa51ffb7e5ba bff2039542b91580 bfc81b6e29ad5650 3ff68fe4f6d0a4d8 bfb48364eb630c80 3ffbd4f46661d256 3ffd7c3604dfc042 bfe840e84731aab4 bff872402d280eb2 bfd821acecd93d30 bfe53e618c3d7d8c bfedf7808aa77a18 bfe4b44dc0b0b5ec 3ff915a08f0b17f2 3fe61bad635ff66c 3fec74caf68142a0 3fd8ca67c76c6070 bff988217fb5d47a bfff3bcee37f36b2 bfdc08f7f2acc320 3feb69b8e81bc048 bffb13e14a3bf83c bfce5f4577d7b860 bffac2aac93896f4 3ffab00274ffb236 3fd794d614d7cf48 3fd23f5c912846c8 bfff3ce558bfac1c 3ff358d5d751daca 3ff97219e7193166 bfd7eb5e6782f360 3fc227b17cf8b860 3fc42df95cbafd30\012answer out int64 - : 12\012end\012case single-precision\012in x float32 9,6 : 3f5f746d bff4b08f bfcd1881 bf2757e8 3fc89bdf bff03862 3fcc40ff be975417 3fbc21a7 3fed6022 3dae9cd3 bf5ffb88 bf971367 bfd16e16 3d3e9c78 bf082170 3f1b6262 3e8736cb 3fd42ea7 be89c8fc 3f9c5195 3f483290 bf355992 3f402854 3d2cae5c be3407ae 3e988de4 3f5ac6bc 3f787bbe 3fe5ec3c be98976b 3fd74122 3f7d145f 3ed9f372 bf74cbfc 3ed23f52 bfd48bf2 bf8c4dbb 3fb78125 be78ceca bfa54073 bedd4f58 3f96ed47 bf8f0426 bfa23908 bf5f5bf7 3d1e7665 3ed01ac8 bf1ad869 bffbd147 3f56403b bfee15a2 bfd4dc12 3fe224ea\012answer out int64 - : 6\012end\012case complex\012in x complex128 6,4 : 3ff204de9cf774fc 3ffb3ce27b7e0ba4 3fe8a1e9026b4298 3ff8f06455165596 bfe4dabcd6868e60 3ff2be472b56efae 3fecbe83c2f0f6e8 3fda0c6090d26208 bfffe24da5eb6dce 3fce74b0c1529030 3ff10142ee4778d0 3fd7c69618285a10 3fbcfb3b12e4ca20 3fd1bd4d2459e1b8 3ff7718b0a1ccc20 bfe326c096b69a28 3ff03993935d31d0 3fcccc59611cea00 bfe264fb2aebc7a0 3ff2f4d8f8832ac8 3fef76facf400c8c 3ffbf2554fe9b27c bff374458aaa71e0 3ff93bead8e99b3e bfd4aeac22976380 3ff33c1153b46380 3ff7ddf73abbf1ec 3ffe9de8047ea5f4 bffa20c5760a978e 3ff8980aafe8c288 bffd3c49afb9624e 3ffb71642d4065dc 3fc399f12dba7120 bfb69c2c852e5f60 3ff392ccd06418a6 bfe4bf2d03881550 3fa441cdc0e6fa40 bff693c89ea6388e 3ff268d8edc364f8 3fffe5d146b24204 bffe574a333acf38 3fec15c47e28683c bfd601151e68bd88 3ff1e5631f20a230 bfe20ed3283cfed0 3fd5b79feca47c68 3fef90405017f3ec 3fe86fa3f949fddc\012answer out int64 - : 4\012end\012case complex-single-precision\012in x complex64 3,5 : be86a132 bff5c734 bfcba81a 3fa8e245 bd932a65 bf334072 bff7814c 3f1aab80 3fd4d444 bf4689cb bf3e5fff bfb01f62 bf78f666 bf1e47e3 3f43f0b7 bf857e67 3f96f044 3d8afe74 3f87cf92 3fa72f87 bfa72f96 3ff9f89c 3e88e6c4 3f649b9a bfb3591a bfb4f239 bfe27f04 bcec8596 3e9209cb bf5447aa\012answer out int64 - : 3\012end\012case stack\012in x float64 3,4,3 : 3fe9c00d7bed5750 3fd4b3a833c80410 bffe3d6e04900d08 bfdd10e1525f81f8 3fb9a1cbe0d281c0 3fe7bf3a28633730 bff44660a608a2a4 3ffcaa0ebcb0c584 3ffd637f0e7f2ede 3fffd10002588cbe 3ff48c5a8ec3178a bffd1413eb54c2d0 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 0000000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000 3ff0000000000000\012answer out int64 3 : 3 0 1\012end\012case stack-of-none\012in x float64 0,4,3 :\012answer out int64 0 :\012end\012case a-looser-limit\012in x float64 3,3 : 3ff0000000000000 0000000000000000 0000000000000000 0000000000000000 3f50624dd2f1a9fc 0000000000000000 0000000000000000 0000000000000000 3e112e0be826d695\012arg rtol float 3eb0c6f7a0b5ed8d\012answer out int64 - : 2\012end\012"}
;
string_0_sysvq0asl const matrixRankCases_0_mat0xq8rf1 = {
  .bytes_0 = 8227365626727984894ull, .more_0 = (&strlit_0_I11258110608050795048_mat0xq8rf1)}
;
