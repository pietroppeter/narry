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
LongString_0_sysvq0asl const strlit_0_I1269622968513103912_sinqlu869 = {
  .fullLen_0 = IL64(10467), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "narry-reference 1\012numpy 2.5.5\012function sin\012case float64/edges-and-random\012tol 2\012in x float64 64 : 0000000000000000 8000000000000000 3ff0000000000000 bff0000000000000 3fb999999999999a 3fe0000000000000 3ff8000000000000 4004000000000000 c004000000000000 4008000000000000 3fd5555555555555 400921fb54442d18 4005bf0a8b145769 7fefffffffffffff ffefffffffffffff 0010000000000000 0000000000000001 3cb0000000000000 3ff0000000000001 4330000000000000 4330000000000002 7ff0000000000000 fff0000000000000 7ff8000000000000 bff2c19893996fc2 3fa2c7a0e6245680 bfda0f78b6e99eb8 bff5cd12157f88ce 3ff5145405fe1d74 bfe53a6090fc3fb4 bff233e397daff42 bfe46187386be074 bff9b9bfab27152c bfe1567db63649ec bfa35fd2e1669980 3fc7f41d08d6d510 bfe232c278895a64 bff70991350f511e bff7a5d3c52dc1d0 3fdc7a3a92533a00 3fd3c0cfb061af18 3fd97d289d68d0b0 3ffa9c5c2b2034c4 3fee35dbc04e07bc 40f5c0ffed3c6216 3e1a3bbe9a82d3f7 420ceb53eeaaf6f3 423f40f363ac1153 41faad27f5268dac 3e726714bea7d02c 3f65f3c091bc24cd c1fc367974c33a88 3e846d30b1a6d590 c03784dceef4de56 c229bf7e5074ce3d 3eabcd72d1694345 409cca3c7cc15d31 c058d1eb64477675 bd52fdcf196c5cb8 bd7ea750162cc611 c02134336b81c856 bf6e9eddf4cf1fcd 3f05fc48a19a1c23 c1323423075ada31\012out float64 64 : 0000000000000000 8000000000000000 3feaed548f090cee bfeaed548f090cee 3fb98eaecb8bcb2c 3fdeaee8744b05f0 3fefeb7a9b2c6d8b 3fe326af0dcfcab1 bfe326af0dcfcab1 3fc210386db6d55b 3fd4f0c2068a80c6 3ca1a62633145c07 3fda4a3d9c2131df 3f7452fc98b34e97 bf7452fc98b34e97 0010000000000000 0000000000000001 3cb0000000000000 3feaed548f090cef 3febf996908bb506 bfe9c50116c55934 fff8000000000000 fff8000000000000 7ff8000000000000 bfed7e01f4f720f5 3fa2c68cf29fb180 bfd958a185e1a0c2 bfef4f09f5f1f4a1 3feefa87d5100d29 bfe3b4793bc25e2c bfed0b874c8336af bfe307ddf9db8fe4 bfeffa6096d7d623 bfe0807facb3a97d bfa35ea3e27ec34e 3fc7d062738606c1 bfe13bab91c65fc9 bfefb9d9e73fa1ba bfefdcbe23e80355 3fdb8c08bc2610df 3fd370e82e2c4512 3fd8d20638c96817 3fefdd123a999c26 3fe9eb25ad15ded5 3feae0163e3e9638 3e1a3bbe9a82d3f7 3fe082e0973a2462 bfef0aa69f790dac 3fe22afc27a36b80 3e726714bea7d028 3f65f3bed8f4e5d7 bfef8dbccb0f3c2a 3e846d30b1a6d57a 3feff87219f106be bf9d04cc32124d5a 3eabcd72d1693fc6 3fefff14c195d3ea 3fee60974e6df6a6 bd52fdcf196c5cb8 bd7ea750162cc611 bfe7754cf9d34819 bf6e9ed9488a8aa6 3f05fc48a17e6f83 bfd605967905a5f0\012case float32/edges-and-random\012tol 2\012in x float32 64 : 00000000 80000000 3f800000 bf800000 3dcccccd 3f000000 3fc00000 40200000 c0200000 40400000 3eaaaaab 40490fdb 402df854 7f7fffff ff7fffff 00800000 00000001 34000000 3f800001 4b000000 4b000002 7f800000 ff800000 7fc00000 3fa7ee79 bf4d0db8 3fcdca9f 3fcf4e30 bfa2b584 3fc9ecd6 3f7cffbf 3dfe43c6 bdf32c0f 3ee97a23 bf2ad1aa bf23c931 3f1789ee bf67ca8b bd50814d bf8d9ff6 bfc85101 bff46e7f 3fe77dc8 3fbf5b98 2bc47a18 abb99e11 ce41a7c8 35898a6a 51fad032 d0a99a86 3103db73 c442e0c2 2d6b7d89 b1f49755 ce9e69b0 bc542d43 d36e13cc 392cf20c 2c202305 481c6804 c72ef575 459bbfaf 4d5f7745 d3aa0d40\012out float32 64 : 00000000 80000000 3f576aa5 bf576aa5 3dcc7577 3ef57744 3f7f5bd5 3f193579 bf193579 3e1081c3 3ea78611 b3bbbd2e 3ed251ef bf0599b3 3f0599b3 00800000 00000001 34000000 3f576aa6 3edd4fa3 bf7ff5a4 ffc00000 ffc00000 7fc00000 3f7778fb bf37d1db 3f7fd345 3f7fb20e bf74980e 3f7ffe82 3f55c7c6 3dfd9caf bdf299e3 3ee17815 bf1e6c20 bf18d6b1 3f0ed7b6 bf4964bc bd506a40 bf64e484 bf7ffee3 bf7171fe 3f78cccf 3f7f43c0 2bc47a18 abb99e11 3f40a651 35898a6a bedd2b71 3e1f39d5 3103db73 bec5e6d7 2d6b7d89 b1f49755 becde956 bc542bbe 3f6107c4 392cf20c 2c202305 3f7ec41d be68e1b1 3f7c0833 bf17253f 3f7a4b18\012case complex128/hard\012tol 0\012whole 4\012in x complex128 4 : 3ff0000000000000 4086300000000000 3ff0000000000000 c086300000000000 7ff0000000000000 0000000000000000 0000000000000000 7ff0000000000000\012out complex128 4 : 7fe0bb2c7615833c 7fd57c636cf4f5f8 7fe0bb2c7615833c ffd57c636cf4f5f8 fff8000000000000 0000000000000000 0000000000000000 7ff0000000000000\012case complex128/random\012tol 0\012whole 4\012in x complex128 60 : bfeee39e21df0d3c bfdadf1cb8a48220 3ff816f977408bd8 bff38e4a966c9d28 3ff7a12a0e173692 bfc1b3b57451efb0 bfe2d739d3eec03c bfe34736327936e4 bff5508646414264 bfee1f4ac9d277bc bfe9137c4635de48 3ff3978b8b25415e bfc1aaab9fbb16e0 3fdef411f74406b8 bf99122ce9131800 bffdd530a40f121e bfff85bf10e8fe66 bff3743eaf4715b6 3ff28ad8ef2443b4 bff26fd1a616ac00 3ff8b5bcafe9ca9e 3fe57c4d9814ed74 bfce608ca274cd60 3ff048e0f91260f2 bfdce804b0532900 bffb80164f0d599c 3ffcdf90d83f390e bfd59546a4369020 bfe7cdcb07b5ba34 bfe2962722808444 3fc0dc012b2eee30 bfe65ee2b77335d4 bfdc8c7cee768e38 3fd9606880b64c90 bfed8a0e108eaf8c 3ff9054cdd851b24 bff893923b6201e6 3fdc0dee4bfa5848 bfc58d22698b8260 bff97048e9cffd00 bffe0da35e1490dc bffdb0c33e97f210 bfd1904266afd468 bffcfbf5de4f5912 bff88d06d76af124 3ff0fcd906a1abf2 bff9b644469481ae bfdabc67782aa578 bfb0e97955913380 3fde436ebce251f0 bff79c6e481a1366 3fe4b839bbd2ec74 3fef8cca5983f124 bff6137cf7b20a04 bff9c369ca2fa53a bfdce1de209f0390 3fc21928e28b6b40 bfd3c979af96e1f8 bfb89b2a7e75b460 bfed55ba03941bd8 bfe9c6b544d184b8 bff0edd767351576 bfd4baa1a2480940 bfba498c1f30e620 bfde334046ca9d00 bff42cf5169dfea0 bfde7e8bfc048940 3ff011fbf7cd3c20 3febbff1f02f4c44 3fd1df22e7326ce8 3ff04a14fc99f838 3fd35811cd3c6368 bfdc82f9d1e0fe20 bfee8a31fb58efd4 bfc40de168eb7be0 3fda05e03390a248 bff02f2cde78d02a 3ffb13fb930babba 3ff71c4e2798ec38 bfb8265023b4c240 3ff89e62d8887242 3fe1a6007af54dd4 3fcee3bb73a410d0 bff77a01a6e3f10c bffcf7ac32fb4156 bfbda9a614e486e0 3ff528b27ecb1456 bfcbcc5464794a20 3fdb4b80d168b930 3ff6d72219c9727a bfd02efce702f568 bffb093ab57fed1a 3fd921d50572af58 3ff4be2ea21cc52a 3fa1a127c2b0e240 3ff789b2618bcc7c bfb60edf1a759ea0 bffe495a2587d61e bfe39946201e0874 bff1e464651740da bfd32a6765cda990 3fe5a65b9f4702fc bfc179368c634b10 bff62c6b34ed1746 3ff59adb2ec3a49c 3ff253aae5ae2db4 bfe047f6adf8dfc8 3ffa81c0efa8daa6 bfddae04aeb87ae0 bfa08567ecb4b200 bf426e828fccc000 bfef7d7d23aeaf18 3feb61099ce730d0 3f9cffb37c2a6e80 3ff02d02040469be bff7387cecb464bc 3ff553fbdd5c257e 3ff099ad4129eca6 3ffdb047f810ddda 3ff4a905a2b9c6be\012out complex128 60 : bfecaa07d9cdbb12 bfcf7f0efa4c59b0 3ffd73bdcf8fbcad bfb9d98a964165c1 3ff014fefe905621 bf8aa7b8870426a6 bfe518308c1fb7c7 bfe1050aece35e3d bff6f54d77a44062 bfd0704ef18df997 bff4df6d047ef3a3 3ff19da0197d1cb5 bfc3b5f6d8033261 3fdfde4cec4196fc bfb4b4df6b0c03de c0092f4661fd0b81 bffb0c2d6affe958 3fe32439343a6470 3ff98587a7e42ec4 bfe240c9770a21b5 3ff3bcb41af37993 3f939041f40e878c bfd7893f2e699956 3ff2b4c1900df2ad bff419fb3f614c1c c0036d9f137e0d18 3ff0754f2344222d 3fb46192a80a7476 bfe96d7274b92973 bfdceb07c6dc3a2c 3fc516ac33f1cf82 bfe80724ab478c73 bfddcf7bca26e48c 3fd77f8016331c97 bfffcfb63fbddcbf 3ff60bf53067aa91 bff18d2661c21c73 3f901b98d2d3a533 bfdb6322570ba0b9 c002881e3e88b9c9 c008fab3b4539c39 3fee385d6722beac bfeb3e4eb736ecaf c006ef03983c0abf bff9e174f7e95fa5 3fa7b155a7b45510 bff167b652828347 3f8fdff0b1b8139c bfb2d317e27f943f 3fdf55dd5f71bdef bff3627f696c17c2 3fb0dd1e5d2d094e 3ffc2f99dbea1cdd bff070acd090109b bff1a4b5d4f79888 3f92d524b27b8ec9 3fc2e83326d71ede bfd3e733b3ed66a3 bfc1d14453424f53 bff0bb748b0cdfb8 bff29f93825030c0 bfec15424c4655b3 bfd479d956580a0d bfb8f6db4a8cc1c0 bfebb9ed1623720c bff7205f788bd05c bfe6b92e85d10580 3ff0ce2c5546e1b2 3fe95b97f0211639 3fc76d4554d77152 3fec7d28e41c68aa 3fc49f2913673fbb bfe48f54ca582185 bfefeff5e3668676 bfc5a56b04e22609 3fda6b1accc46180 c0030afd1c431a5d 3ff646e713289fb4 3fefe2d8b68f990b bf88637a5c2dab11 3ff27c7143976a03 3f931327eac58cfe 3fe1779dc5bad8f1 bfffe7339aff74ea bfef4b525d69345f 3f9c3a8c48af145b 3fefc0a3084ffc56 bfab8c564b96cf08 3fed2d5b902bd17f 3ffc9cd10f9b0956 bfe66d57e79d7153 c00444c1ac0b8e61 3fe80f9ae7f9d212 3ff9007c02603acd 3fb432ca5af91d3d 40007ce96b22272c bfd2b258bc1c59bd c009db1450b87921 bfef25f400b5acf8 bff1e3471682a351 bfd75e704ca5dd4f 3fe64d0ae117cf90 bfd280291107863c bffdb4ac08ffc4f9 3ffb06447cca5fc3 3fd3c6a8a39f2d74 bff52bad9313de07 4001a52ec7299315 bfdca4688e87363c bf9d8ebb2f2bd225 bf4c199e26fb4267 bff269890c766cab 3fe82b1fedae9bd8 3f9304e2795dd927 3ffe8641bf4c5839 bff12381ad86ef24 3ff8b27ca3c19716 3fd29a3a615a6512 3ffe09c87244a5f4 bfde39b83895bf12\012case complex64/hard\012tol 0\012whole 4\012in x complex64 4 : 3f800000 42b20000 3f800000 c2b20000 7f800000 00000000 00000000 7f800000\012out complex64 4 : 7f0e1ba6 7eb67e35 7f0e1ba6 feb67e35 ffc00000 00000000 00000000 7f800000\012case complex64/random\012tol 0\012whole 4\012in x complex64 60 : 3d19ac3c be75d33b 3f6c2081 3f8e7315 3ffb6cde bf949f05 bf4ada28 bfd14aa4 bfd110a1 bdd20428 3e5a6dfd 3fba1cf9 bf08a490 bf95145e 3f396b62 bfc2ed29 bf7056b8 bfa81c71 be969f3e bfe2c33c bfd23eb1 bfa924c3 3d992ba8 3ff842f9 3fb91c04 3ed209f6 3fbcd55a bf1599aa bf572f45 bfc16dd0 beabd75e bf87c7e7 bfa147ab 3eaea58d bf0cc8b9 3f809353 3fb49378 bfc0ad29 bf85b46e bf11cef4 bf90ac9b bec46618 bf8b62f4 be867fa5 3d14681a bf0c604b bfcbae76 3dbbec14 bfa540a0 3f8d3fef bf5ccf4b be95e710 bfa107a3 bf84ca09 3f245ea3 3f548289 bff7f5d9 bf961578 3fac724b 3eb2c056 be892829 3f174870 3fb52869 bfcf71fe bf83379a 3f7cbe8c 3eec9f48 3fffaf3c 3f2f3049 3fa1cc58 bf84cf67 beb44eef bfde2e3a 3fb9d66e bf98cb21 3f5344f6 3ea27cbc be8741ea bfe29fea 3ff38620 bef46220 bf81d9d0 bf9da53c 3f97bb4e bf828e39 bfdcd714 3f2acf7e bf6c23e3 bf9f5b4a bc285827 bfed4c7c bf1b72b1 bf4bfd0e be87a01c bf27d684 3df2db30 bf90f149 be37b0b5 3f9f9ee3 bf75dabc be928f90 bf30f561 3fe7b082 3fb898b9 bfdec6b8 bfaa5cf9 3fe60ac9 bfb49e50 3ff1032e 3f3955cc 3f5dcfd2 bf214e33 3facee70 3f0c0d4e 3ecbc351 3faa2138 3e7007f1 3ff5ca7c bf18d592 bfedb9e5\012out complex64 60 : 3d1e15cb be7804ba 3fabfe53 3f51d770 3fcf45f0 3f0d591c bff2a79e bfddc3c7 bf806c14 3bd253b7 3ef4a037 3ffd1cfc bf6508a3 bf9f6424 3fcbb2b0 bfd156cb bfcdea8c bf826d10 bf608d56 c02edf7c c0002abf 3dff9590 3e87ccb6 40595e55 3f89d851 3d56c81a 3f95cc6f bd718b93 bfe29cda bfb80df0 bf085ff9 bf99a37e bf8106c5 3dd9ce98 bf4f2a1c 3f810143 401557d8 beaec0e3 bf81204a be9a8545 bf78ce02 be2ba245 bf6ab9ad bdfc3069 3d2b3ed4 bf136bac bf808328 baf67704 bfcdd87c 3ebda8d8 bf4ad2ec be45d336 bfc16bcf bec25b68 3f513b4d 3f3e6bd1 bfd381aa 3f05ed17 3f847fb9 3da1c1d5 be9fe1f4 3f1a871d 40261b43 bec0a312 bfa735e0 3f198add 3fd634fe 404f3cec 3f9aa3af 3fa18669 bf6a4619 be3b1dbd c00e352d bea9bc35 bfa1e2a4 3eaddc6f 3ea56190 be8200c7 c056e824 bf266aee bf377d9d bf8829fc bfd7ec31 3efcab4d c01df0cd bfb618cf 3f66ba1f bf54f1f0 bf728b46 bb578b4d bf9244a0 3e388f42 bf3d89a1 be3fd2c0 bf1d2b29 3dc0f4ef bf6b86c0 bd9ccc70 3fb5bf16 beb59bca beb480d8 bf379a7e 400ad90e bef24a07 bfff6904 3e982812 400777fb 3edd9eb5 3f9b2884 be780ea0 3f6b1b17 bedf0076 3f90161b 3e004fdd 3f4888d9 3fcf440c 3f4f315a 404fca75 bfec1907 c02566ca\012"}
;
string_0_sysvq0asl const sinCases_0_sinqlu869 = {
  .bytes_0 = 8227365626727984894ull, .more_0 = (&strlit_0_I1269622968513103912_sinqlu869)}
;
