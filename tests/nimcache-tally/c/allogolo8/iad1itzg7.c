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
LongString_0_sysvq0asl const strlit_0_I15376344520618235868_iad1itzg7 = {
  .fullLen_0 = IL64(57441), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "narry-reference 1\012numpy 2.5.5\012function iadd\012case float64/3x4\012tol 0\012in x1 float64 3,4 : bfccb21002dcbf90 3fefd8d54946ff80 3ffde6e5a1d8efd0 3ff9c7db332ef526 3ffc855f7f3cf63c 3fd334b8ff2432b0 3ff31481261e9d0c bff755712aec7de0 3ff899cc67b58be6 bff12709fac520f8 3ff68e630c0a87e2 bfb9e0fe47baa4a0\012arg view str whole\012in x2 float64 3,4 : bfe455afc506df6c bff5209776b86a2e 3ffa5d4f740babce bff1d66514004f34 bfcd375572316570 bfca9a0b5352a150 bffaf5303a14bbe0 3ff142a9ec166fcc bff899d01cbf4cb8 3ffa11a2a51c30d6 bffa401784601dda bffcc09db61151e0\012out float64 3,4 : bfeb8233c5be0f50 bfd4d0b34853a9b8 400c221a8af24dcf 3fdfc5d87cba97c8 3ff8de74d0f6c98e 3fb79ecd55eb8820 bfdf82bc4fd87b50 bfd84b1cfb583850 becda84e06900000 3fe1d53154ae1fbc bfcd8da3c2acafc0 bffe5ead9a8cfc2a\012case float64/3x4-row\012tol 0\012in x1 float64 3,4 : bfccb21002dcbf90 3fefd8d54946ff80 3ffde6e5a1d8efd0 3ff9c7db332ef526 3ffc855f7f3cf63c 3fd334b8ff2432b0 3ff31481261e9d0c bff755712aec7de0 3ff899cc67b58be6 bff12709fac520f8 3ff68e630c0a87e2 bfb9e0fe47baa4a0\012arg view str whole\012in x2 float64 4 : bff3215f3125c90e bfeb3730b1d3ed08 3ffda9d7cebd4742 3fe137613460ebb4\012out float64 3,4 : bff6b7a131816100 3fc286925dcc49e0 400dc85eb84b1b89 400131c5e6afb580 3fe2c8009c2e5a5c bfe19cd43241d3b0 40085f2c7a6df227 bfed73812178100c 3fd5e1b4da3f0b60 bffec2a253af177c 400a1c1d6d63e792 3fdbf682d6d32e40\012case float64/3x4-number\012tol 0\012in x1 float64 3,4 : bfccb21002dcbf90 3fefd8d54946ff80 3ffde6e5a1d8efd0 3ff9c7db332ef526 3ffc855f7f3cf63c 3fd334b8ff2432b0 3ff31481261e9d0c bff755712aec7de0 3ff899cc67b58be6 bff12709fac520f8 3ff68e630c0a87e2 bfb9e0fe47baa4a0\012arg view str whole\012arg x2 int 3\012out float64 3,4 : 400634deffd23407 400ff6355251bfe0 401379b968763bf4 401271f6cccbbd4a 40132157dfcf3d8f 400a66971fe48656 4010c5204987a743 3ff8aa8ed5138220 4012267319ed62fa 3ffed8f6053adf08 4011a398c302a1f8 400730f80dc22adb\012case float64/3x4-reversed\012tol 0\012in x1 float64 3,4 : bfccb21002dcbf90 3fefd8d54946ff80 3ffde6e5a1d8efd0 3ff9c7db332ef526 3ffc855f7f3cf63c 3fd334b8ff2432b0 3ff31481261e9d0c bff755712aec7de0 3ff899cc67b58be6 bff12709fac520f8 3ff68e630c0a87e2 bfb9e0fe47baa4a0\012arg view str reversed\012in x2 float64 3,4 : bfe455afc506df6c bff5209776b86a2e 3ffa5d4f740babce bff1d66514004f34 bfcd375572316570 bfca9a0b5352a150 bffaf5303a14bbe0 3ff142a9ec166fcc bff899d01cbf4cb8 3ffa11a2a51c30d6 bffa401784601dda bffcc09db61151e0\012out float64 3,4 : 3fecdde90a643860 c00323d0b8bec593 400875d9400b19d8 bff37474f87bf97e 3ff8de74d0f6c98e 3fb79ecd55eb8820 bfdf82bc4fd87b50 bfd84b1cfb583850 bffc30121d1ae4aa 4004ff06a4dfd84b 3fcd3670ebc68fb0 bfc7c6141712e5d0\012case float64/3x4-every-second-number\012tol 0\012in x1 float64 3,4 : bfccb21002dcbf90 3fefd8d54946ff80 3ffde6e5a1d8efd0 3ff9c7db332ef526 3ffc855f7f3cf63c 3fd334b8ff2432b0 3ff31481261e9d0c bff755712aec7de0 3ff899cc67b58be6 bff12709fac520f8 3ff68e630c0a87e2 bfb9e0fe47baa4a0\012arg view str every-second\012arg x2 int 3\012out float64 2,4 : 400634deffd23407 400ff6355251bfe0 401379b968763bf4 401271f6cccbbd4a 4012267319ed62fa 3ffed8f6053adf08 4011a398c302a1f8 400730f80dc22adb\012case float32/3x4\012tol 0\012in x1 float32 3,4 : 3d8eec10 3e22c493 bf3045e8 bfc28629 bfefd1b4 bfe199e4 3f1b6a0a 3f51a810 3fcb751c bf22bc74 3e820269 bf49d8ec\012arg view str whole\012in x2 float32 3,4 : 3e97140f bf8c23cc 3f7123a6 bf2f7e12 3fb9f63f bfcf93d4 3e709ec7 bc061f38 3f3f9305 3f3c8eb2 bfff14f5 3fbb596f\012out float32 3,4 : 3ebacf13 bf6f9673 3e81bb7c c00d2299 bed76dd4 c05896dc 3f5791bc 3f4f8f93 40159f4f 3dce91f0 bfde945b 3f2cd9f2\012case float32/3x4-row\012tol 0\012in x1 float32 3,4 : 3d8eec10 3e22c493 bf3045e8 bfc28629 bfefd1b4 bfe199e4 3f1b6a0a 3f51a810 3fcb751c bf22bc74 3e820269 bf49d8ec\012arg view str whole\012in x2 float32 4 : 3f51176e 3fb81f22 3f025f8e 3fa90ab6\012out float32 3,4 : 3f62f4f0 3fcc77b4 be379968 be4bdb98 bf8745fd bea5eb08 3f8ee4cc 4008ef5f 401a006a 3f4d81d0 3f4360c2 3f083c80\012case float32/3x4-number\012tol 0\012in x1 float32 3,4 : 3d8eec10 3e22c493 bf3045e8 bfc28629 bfefd1b4 bfe199e4 3f1b6a0a 3f51a810 3fcb751c bf22bc74 3e820269 bf49d8ec\012arg view str whole\012arg x2 int 3\012out float32 3,4 : 40447760 404a2c49 4013ee86 3fbd79d7 3f902e4c 3f9e661c 4066da82 40746a04 4092dd47 401750e3 4050404d 400d89c5\012case float32/3x4-reversed\012tol 0\012in x1 float32 3,4 : 3d8eec10 3e22c493 bf3045e8 bfc28629 bfefd1b4 bfe199e4 3f1b6a0a 3f51a810 3fcb751c bf22bc74 3e820269 bf49d8ec\012arg view str reversed\012in x2 float32 3,4 : 3e97140f bf8c23cc 3f7123a6 bf2f7e12 3fb9f63f bfcf93d4 3e709ec7 bc061f38 3f3f9305 3f3c8eb2 bfff14f5 3fbb596f\012out float32 3,4 : 3ff13a20 bfdd8206 3f99126d bfbcab7f bed76dd4 c05896dc 3f5791bc 3f4f8f93 3f517087 3f653fd7 c02b9bf4 bd659740\012case float32/3x4-every-second-number\012tol 0\012in x1 float32 3,4 : 3d8eec10 3e22c493 bf3045e8 bfc28629 bfefd1b4 bfe199e4 3f1b6a0a 3f51a810 3fcb751c bf22bc74 3e820269 bf49d8ec\012arg view str every-second\012arg x2 int 3\012out float32 2,4 : 40447760 404a2c49 4013ee86 3fbd79d7 4092dd47 401750e3 4050404d 400d89c5\012case int8/3x4\012tol 0\012in x1 int8 3,4 : 127 -128 37 65 -96 90 66 -74 -85 46 82 -32\012arg view str whole\012in x2 int8 3,4 : 127 -128 13 -2 -27 87 84 80 92 82 -81 -61\012out int8 3,4 : -2 0 50 63 -123 -79 -106 6 7 -128 1 -93\012case int8/3x4-row\012tol 0\012in x1 int8 3,4 : 127 -128 37 65 -96 90 66 -74 -85 46 82 -32\012arg view str whole\012in x2 int8 4 : 127 -128 -8 -61\012out int8 3,4 : -2 0 29 4 31 -38 58 121 42 -82 74 -93\012case int8/3x4-number\012tol 0\012in x1 int8 3,4 : 127 -128 37 65 -96 90 66 -74 -85 46 82 -32\012arg view str whole\012arg x2 int 3\012out int8 3,4 : -126 -125 40 68 -93 93 69 -71 -82 49 85 -29\012case int8/3x4-reversed\012tol 0\012in x1 int8 3,4 : 127 -128 37 65 -96 90 66 -74 -85 46 82 -32\012arg view str reversed\012in x2 int8 3,4 : 127 -128 13 -2 -27 87 84 80 92 82 -81 -61\012out int8 3,4 : 42 -82 95 -34 -123 -79 -106 6 -37 -46 -44 4\012case int8/3x4-every-second-number\012tol 0\012in x1 int8 3,4 : 127 -128 37 65 -96 90 66 -74 -85 46 82 -32\012arg view str every-second\012arg x2 int 3\012out int8 2,4 : -126 -125 40 68 -82 49 85 -29\012case int64/3x4\012tol 0\012in x1 int64 3,4 : 9223372036854775807 -9223372036854775808 91 8 69 31 77 -26 -67 41 48 90\012arg view str whole\012in x2 int64 3,4 : 9223372036854775807 -9223372036854775808 -11 40 -16 46 -84 68 39 5 -55 -70\012out int64 3,4 : -2 0 80 48 53 77 -7 42 -28 46 -7 20\012case int64/3x4-row\012tol 0\012in x1 int64 3,4 : 9223372036854775807 -9223372036854775808 91 8 69 31 77 -26 -67 41 48 90\012arg view str whole\012in x2 int64 4 : 9223372036854775807 -9223372036854775808 93 63\012out int64 3,4 : -2 0 184 71 -9223372036854775740 -9223372036854775777 170 37 9223372036854775740 -9223372036854775767 141 153\012case int64/3x4-number\012tol 0\012in x1 int64 3,4 : 9223372036854775807 -9223372036854775808 91 8 69 31 77 -26 -67 41 48 90\012arg view str whole\012arg x2 int 3\012out int64 3,4 : -9223372036854775806 -9223372036854775805 94 11 72 34 80 -23 -64 44 51 93\012case int64/3x4-reversed\012tol 0\012in x1 int64 3,4 : 9223372036854775807 -9223372036854775808 91 8 69 31 77 -26 -67 41 48 90\012arg view str reversed\012in x2 int64 3,4 : 9223372036854775807 -9223372036854775808 -11 40 -16 46 -84 68 39 5 -55 -70\012out int64 3,4 : 9223372036854775740 -9223372036854775767 37 130 53 77 -7 42 -9223372036854775770 -9223372036854775803 36 -62\012case int64/3x4-every-second-number\012tol 0\012in x1 int64 3,4 : 9223372036854775807 -9223372036854775808 91 8 69 31 77 -26 -67 41 48 90\012arg view str every-second\012arg x2 int 3\012out int64 2,4 : -9223372036854775806 -9223372036854775805 94 11 -64 44 51 93\012case uint8/3x4\012tol 0\012in x1 uint8 3,4 : 255 0 73 35 51 78 53 67 31 80 53 61\012arg view str whole\012in x2 uint8 3,4 : 255 0 28 9 69 63 93 32 66 11 65 28\012out uint8 3,4 : 254 0 101 44 120 141 146 99 97 91 118 89\012case uint8/3x4-row\012tol 0\012in x1 uint8 3,4 : 255 0 73 35 51 78 53 67 31 80 53 61\012arg view str whole\012in x2 uint8 4 : 255 0 79 5\012out uint8 3,4 : 254 0 152 40 50 78 132 72 30 80 132 66\012case uint8/3x4-number\012tol 0\012in x1 uint8 3,4 : 255 0 73 35 51 78 53 67 31 80 53 61\012arg view str whole\012arg x2 int 3\012out uint8 3,4 : 2 3 76 38 54 81 56 70 34 83 56 64\012case uint8/3x4-reversed\012tol 0\012in x1 uint8 3,4 : 255 0 73 35 51 78 53 67 31 80 53 61\012arg view str reversed\012in x2 uint8 3,4 : 255 0 28 9 69 63 93 32 66 11 65 28\012out uint8 3,4 : 30 80 81 70 120 141 146 99 65 11 138 63\012case uint8/3x4-every-second-number\012tol 0\012in x1 uint8 3,4 : 255 0 73 35 51 78 53 67 31 80 53 61\012arg view str every-second\012arg x2 int 3\012out uint8 2,4 : 2 3 76 38 34 83 56 64\012case uint64/3x4\012tol 0\012in x1 uint64 3,4 : 18446744073709551615 0 68 13 3 41 66 69 73 30 78 76\012arg view str whole\012in x2 uint64 3,4 : 18446744073709551615 0 10 47 77 83 69 2 0 20 99 11\012out uint64 3,4 : 18446744073709551614 0 78 60 80 124 135 71 73 50 177 87\012case uint64/3x4-row\012tol 0\012in x1 uint64 3,4 : 18446744073709551615 0 68 13 3 41 66 69 73 30 78 76\012arg view str whole\012in x2 uint64 4 : 18446744073709551615 0 32 94\012out uint64 3,4 : 18446744073709551614 0 100 107 2 41 98 163 72 30 110 170\012case uint64/3x4-number\012tol 0\012in x1 uint64 3,4 : 18446744073709551615 0 68 13 3 41 66 69 73 30 78 76\012arg view str whole\012arg x2 int 3\012out uint64 3,4 : 2 3 71 16 6 44 69 72 76 33 81 79\012case uint64/3x4-reversed\012tol 0\012in x1 uint64 3,4 : 18446744073709551615 0 68 13 3 41 66 69 73 30 78 76\012arg view str reversed\012in x2 uint64 3,4 : 18446744073709551615 0 10 47 77 83 69 2 0 20 99 11\012out uint64 3,4 : 72 30 88 123 80 124 135 71 18446744073709551615 20 167 24\012case uint64/3x4-every-second-number\012tol 0\012in x1 uint64 3,4 : 18446744073709551615 0 68 13 3 41 66 69 73 30 78 76\012arg view str every-second\012arg x2 int 3\012out uint64 2,4 : 2 3 71 16 76 33 81 79\012case mixed/int8+=int64\012tol 0\012in x1 int8 12 : 127 -128 46 69 89 95 86 -95 99 -86 -56 -16\012arg view str whole\012in x2 int64 12 : 9223372036854775807 -9223372036854775808 8 39 38 8 38 15 -79 -90 56 -96\012out int8 12 : 126 -128 54 108 127 103 124 -80 20 80 0 -112\012case mixed/int8+=uint8\012tol 0\012in x1 int8 12 : 127 -128 67 -90 -2 56 -43 51 -5 -9 38 -15\012arg view str whole\012in x2 uint8 12 : 255 0 22 88 100 78 73 86 64 24 63 74\012out int8 12 : 126 -128 89 -2 98 -122 30 -119 59 15 101 59\012case mixed/float32+=float64\012tol 0\012in x1 float32 12 : 3f820639 3f979573 be393cae be8a7e2c bf080ba6 3f6003e4 bac6f3e8 3f6fea4d bf51bf8b 3e93709a bf0570dd bf8f1c79\012arg view str whole\012in x2 float64 12 : bffe0314c699e300 3ff2044a21f53f00 bfefb5dbe294f6a0 bff4315ef9bbc734 bff866441642123c 3fc468342ee60b00 3fe795ce0bfebd04 bfe615b247422ff8 bfe5b457b3602590 bfe41820806a3be8 bffd44bf2ce05574 3fe6468d91d077cc\012out float32 12 : bf5c24da 4013dbe2 bf95ff05 bfc42a83 c0039bfa 3f846a26 3f3c4af6 3e7cf2eb bfbfb124 beae116e c0166f34 bed8090b\012case mixed/float32+=int64\012tol 0\012in x1 float32 12 : 3f4dbaef be1b5a64 3f8cbf1a bf4ab1de 3f8871ea bfa872ab 3d37c6a4 bf06e37e bf82c181 3f5aa55a 3f4f182e 3f19cccf\012arg view str whole\012in x2 int64 12 : 9223372036854775807 -9223372036854775808 -11 99 -5 -78 33 63 78 11 -69 -18\012out float32 12 : 5f000000 df000000 c11e681d 42c46a9c c07bc70b c29ea1cb 42042df2 4279e472 4299f4fa 413daa56 c28861d0 c18b319a\012case mixed/int64+=bool\012tol 0\012in x1 int64 12 : 9223372036854775807 -9223372036854775808 37 92 -81 -90 -7 -69 -27 61 1 21\012arg view str whole\012in x2 bool 12 : 0 0 1 0 0 0 1 0 0 0 0 0\012out int64 12 : 9223372036854775807 -9223372036854775808 38 92 -81 -90 -6 -69 -27 61 1 21\012case mixed/uint8+=uint64\012tol 0\012in x1 uint8 12 : 255 0 3 95 38 75 80 96 46 73 95 69\012arg view str whole\012in x2 uint64 12 : 18446744073709551615 0 80 56 13 20 9 78 30 8 13 74\012out uint8 12 : 254 0 83 151 51 95 89 174 76 81 108 143\012case mixed/float64+=uint64\012tol 0\012in x1 float64 12 : 3ff986714dbf5dba 3fdb596c6cb0e710 3fe531b9a36374d8 bfcdc6392cd39730 3ff40c0b4075fe82 3ffe8587fb4422fa 3fa412220bc81240 3fdfff720934b588 3fdaeeaa4bd051f8 3ff9300e1871d2d0 3ff7216663e9393e 3fe3a288e0963ef0\012arg view str whole\012in x2 uint64 12 : 18446744073709551615 0 38 99 4 65 19 24 61 13 64 63\012out float64 12 : 43f0000000000000 3fdb596c6cb0e710 404354c6e68d8dd3 4058b11ce3699634 40150302d01d7fa0 4050ba161fed108c 40330a091105e409 40387ffdc824d2d6 404eb5dd5497a0a4 402d2601c30e3a5a 40505c85998fa4e5 404fce8a238258fc\012case mixed/int16+=uint32\012tol 0\012in x1 int16 12 : 32767 -32768 -35 99 -24 97 -27 41 41 -96 97 -15\012arg view str whole\012in x2 uint32 12 : 4294967295 0 56 61 90 57 92 68 54 60 34 16\012out int16 12 : 32766 -32768 21 160 66 154 65 109 95 -36 131 1\012case int16/scalar/a#0/number\012tol 0\012in x int16 - : 32767\012arg index str a\012in a bool - : 1\012arg x2 int 3\012out int16 - : -32766\012case int16/scalar/a#0/each\012tol 0\012in x int16 - : 32767\012arg index str a\012in a bool - : 1\012in x2 int16 1 : 32767\012out int16 - : -2\012case int16/scalar/a#1/number\012tol 0\012in x int16 - : 32767\012arg index str a\012in a bool - : 0\012arg x2 int 3\012out int16 - : 32767\012case int16/scalar/a#1/each\012tol 0\012in x int16 - : 32767\012arg index str a\012in a bool - : 0\012in x2 int16 0 :\012out int16 - : 32767\012case int16/7/a#0/number\012tol 0\012in x int16 7 : 32767 -32768 -75 14 87 -93 68\012arg index str a\012in a bool 7 : 1 1 1 1 1 1 0\012arg x2 int 3\012out int16 7 : -32766 -32765 -72 17 90 -90 68\012case int16/7/a#0/each\012tol 0\012in x int16 7 : 32767 -32768 -75 14 87 -93 68\012arg index str a\012in a bool 7 : 1 1 1 1 1 1 0\012in x2 int16 6 : 32767 -32768 -37 -44 38 -59\012out int16 7 : -2 0 -112 -30 125 -152 68\012case int16/7/a#1/number\012tol 0\012in x int16 7 : 32767 -32768 -75 14 87 -93 68\012arg index str a\012in a bool 7 : 0 0 0 0 0 0 0\012arg x2 int 3\012out int16 7 : 32767 -32768 -75 14 87 -93 68\012case int16/7/a#1/each\012tol 0\012in x int16 7 : 32767 -32768 -75 14 87 -93 68\012arg index str a\012in a bool 7 : 0 0 0 0 0 0 0\012in x2 int16 0 :\012out int16 7 : 32767 -32768 -75 14 87 -93 68\012case int16/7/a#2/number\012tol 0\012in x int16 7 : 32767 -32768 -75 14 87 -93 68\012arg index str a\012in a bool 7 : 1 1 1 1 1 1 1\012arg x2 int 3\012out int16 7 : -32766 -32765 -72 17 90 -90 71\012case int16/7/a#2/each\012tol 0\012in x int16 7 : 32767 -32768 -75 14 87 -93 68\012arg index str a\012in a bool 7 : 1 1 1 1 1 1 1\012in x2 int16 7 : 32767 -32768 26 77 -41 -91 18\012out int16 7 : -2 0 -49 91 46 -184 86\012case int16/7/a#3/number\012tol 0\012in x int16 7 : 32767 -32768 -75 14 87 -93 68\012arg index str a\012in a int64 4 : 2 0 0 -1\012arg x2 int 3\012out int16 7 : -32766 -32768 -72 14 87 -93 71\012case int16/7/a#3/each\012tol 0\012in x int16 7 : 32767 -32768 -75 14 87 -93 68\012arg index str a\012in a int64 4 : 2 0 0 -1\012in x2 int16 4 : 32767 -32768 28 46\012out int16 7 : -32741 -32768 32692 14 87 -93 114\012case int16/7/a#4/number\012tol 0\012in x int16 7 : 32767 -32768 -75 14 87 -93 68\012arg index str a\012in a int64 2,2 : 0 1 6 -7\012arg x2 int 3\012out int16 7 : -32766 -32765 -75 14 87 -93 71\012case int16/7/a#4/each\012tol 0\012in x int16 7 : 32767 -32768 -75 14 87 -93 68\012arg index str a\012in a int64 2,2 : 0 1 6 -7\012in x2 int16 2,2 : 32767 -32768 46 70\012out int16 7 : -32699 0 -75 14 87 -93 114\012case int16/7/a#5/number\012tol 0\012in x int16 7 : 32767 -32768 -75 14 87 -93 68\012arg index str a\012in a uint8 2 : 6 1\012arg x2 int 3\012out int16 7 : 32767 -32765 -75 14 87 -93 71\012case int16/7/a#5/each\012tol 0\012in x int16 7 : 32767 -32768 -75 14 87 -93 68\012arg index str a\012in a uint8 2 : 6 1\012in x2 int16 2 : 32767 -32768\012out int16 7 : 32767 0 -75 14 87 -93 -32701\012case int16/7/a#6/number\012tol 0\012in x int16 7 : 32767 -32768 -75 14 87 -93 68\012arg index str a\012in a int64 0 :\012arg x2 int 3\012out int16 7 : 32767 -32768 -75 14 87 -93 68\012case int16/7/a#6/each\012tol 0\012in x int16 7 : 32767 -32768 -75 14 87 -93 68\012arg index str a\012in a int64 0 :\012in x2 int16 0 :\012out int16 7 : 32767 -32768 -75 14 87 -93 68\012case int16/7/new,a#7/number\012tol 0\012in x int16 7 : 32767 -32768 -75 14 87 -93 68\012arg index str new,a\012in a int64 2 : 3 1\012arg x2 int 3\012out int16 7 : 32767 -32765 -75 17 87 -93 68\012case int16/7/new,a#7/each\012tol 0\012in x int16 7 : 32767 -32768 -75 14 87 -93 68\012arg index str new,a\012in a int64 2 : 3 1\012in x2 int16 1,2 : 32767 -32768\012out int16 7 : 32767 0 -75 -32755 87 -93 68\012case int16/7/a,new#8/number\012tol 0\012in x int16 7 : 32767 -32768 -75 14 87 -93 68\012arg index str a,new\012in a bool 7 : 1 1 0 1 1 0 1\012arg x2 int 3\012out int16 7 : -32766 -32765 -75 17 90 -93 71\012case int16/7/a,new#8/each\012tol 0\012in x int16 7 : 32767 -32768 -75 14 87 -93 68\012arg index str a,new\012in a bool 7 : 1 1 0 1 1 0 1\012in x2 int16 5,1 : 32767 -32768 -87 -84 16\012out int16 7 : -2 0 -75 -73 3 -93 84\012case int16/7/rest,a#9/number\012tol 0\012in x int16 7 : 32767 -32768 -75 14 87 -93 68\012arg index str rest,a\012in a int64 2 : 5 5\012arg x2 int 3\012out int16 7 : 32767 -32768 -75 14 87 -90 68\012case int16/7/rest,a#9/each\012tol 0\012in x int16 7 : 32767 -32768 -75 14 87 -93 68\012arg index str rest,a\012in a int64 2 : 5 5\012in x2 int16 2 : 32767 -32768\012out int16 7 : 32767 -32768 -75 14 87 32675 68\012case int16/3x4/a#0/number\012tol 0\012in x int16 3,4 : 32767 -32768 -27 -66 -80 20 -1 100 -96 6 83 64\012arg index str a\012in a bool 3,4 : 1 0 1 0 0 1 1 1 1 1 1 0\012arg x2 int 3\012out int16 3,4 : -32766 -32768 -24 -66 -80 23 2 103 -93 9 86 64\012case int16/3x4/a#0/each\012tol 0\012in x int16 3,4 : 32767 -32768 -27 -66 -80 20 -1 100 -96 6 83 64\012arg index str a\012in a bool 3,4 : 1 0 1 0 0 1 1 1 1 1 1 0\012in x2 int16 8 : 32767 -32768 -37 -44 38 -59 -34 4\012out int16 3,4 : -2 -32768 32741 -66 -80 -17 -45 138 -155 -28 87 64\012case int16/3x4/a#1/number\012tol 0\012in x int16 3,4 : 32767 -32768 -27 -66 -80 20 -1 100 -96 6 83 64\012arg index str a\012in a bool 3 : 1 1 1\012arg x2 int 3\012out int16 3,4 : -32766 -32765 -24 -63 -77 23 2 103 -93 9 86 67\012case int16/3x4/a#1/each\012tol 0\012in x int16 3,4 : 32767 -32768 -27 -66 -80 20 -1 100 -96 6 83 64\012arg index str a\012in a bool 3 : 1 1 1\012in x2 int16 3,4 : 32767 -32768 68 8 -65 -50 21 -21 21 -77 -34 -40\012out int16 3,4 : -2 0 41 -58 -145 -30 20 79 -75 -71 49 24\012case int16/3x4/_,a#2/number\012tol 0\012in x int16 3,4 : 32767 -32768 -27 -66 -80 20 -1 100 -96 6 83 64\012arg index str _,a\012in a bool 4 : 1 0 1 1\012arg x2 int 3\012out int16 3,4 : -32766 -32768 -24 -63 -77 20 2 103 -93 6 86 67\012case int16/3x4/_,a#2/each\012tol 0\012in x int16 3,4 : 32767 -32768 -27 -66 -80 20 -1 100 -96 6 83 64\012arg index str _,a\012in a bool 4 : 1 0 1 1\012in x2 int16 3,3 : 32767 -32768 26 77 -41 -91 18 19 -57\012out int16 3,4 : -2 -32768 32741 -40 -3 20 -42 9 -78 6 102 7\012case int16/3x4/1,a#3/number\012tol 0\012in x int16 3,4 : 32767 -32768 -27 -66 -80 20 -1 100 -96 6 83 64\012arg index str 1,a\012in a bool 4 : 1 0 1 1\012arg x2 int 3\012out int16 3,4 : 32767 -32768 -27 -66 -77 20 2 103 -96 6 83 64\012case int16/3x4/1,a#3/each\012tol 0\012in x int16 3,4 : 32767 -32768 -27 -66 -80 20 -1 100 -96 6 83 64\012arg index str 1,a\012in a bool 4 : 1 0 1 1\012in x2 int16 3 : 32767 -32768 28\012out int16 3,4 : 32767 -32768 -27 -66 32687 20 32767 128 -96 6 83 64\012case int16/3x4/a,^1#4/number\012tol 0\012in x int16 3,4 : 32767 -32768 -27 -66 -80 20 -1 100 -96 6 83 64\012arg index str a,^1\012in a bool 3 : 1 1 1\012arg x2 int 3\012out int16 3,4 : 32767 -32768 -27 -63 -80 20 -1 103 -96 6 83 67\012case int16/3x4/a,^1#4/each\012tol 0\012in x int16 3,4 : 32767 -32768 -27 -66 -80 20 -1 100 -96 6 83 64\012arg index str a,^1\012in a bool 3 : 1 1 1\012in x2 int16 3 : 32767 -32768 46\012out int16 3,4 : 32767 -32768 -27 32701 -80 20 -1 -32668 -96 6 83 110\012case int16/3x4/0..1,a#5/number\012tol 0\012in x int16 3,4 : 32767 -32768 -27 -66 -80 20 -1 100 -96 6 83 64\012arg index str 0..1,a\012in a bool 4 : 1 0 1 1\012arg x2 int 3\012out int16 3,4 : -32766 -32768 -24 -63 -77 20 2 103 -96 6 83 64\012case int16/3x4/0..1,a#5/each\012tol 0\012in x int16 3,4 : 32767 -32768 -27 -66 -80 20 -1 100 -96 6 83 64\012arg index str 0..1,a\012in a bool 4 : 1 0 1 1\012in x2 int16 2,3 : 32767 -32768 44 67 6 -30\012out int16 3,4 : -2 -32768 32741 -22 -13 20 5 70 -96 6 83 64\012case int16/3x4/a,_|2#6/number\012tol 0\012in x int16 3,4 : 32767 -32768 -27 -66 -80 20 -1 100 -96 6 83 64\012arg index str a,_|2\012in a bool 3 : 1 1 1\012arg x2 int 3\012out int16 3,4 : -32766 -32768 -24 -66 -77 20 2 100 -93 6 86 64\012case int16/3x4/a,_|2#6/each\012tol 0\012in x int16 3,4 : 32767 -32768 -27 -66 -80 20 -1 100 -96 6 83 64\012arg index str a,_|2\012in a bool 3 : 1 1 1\012in x2 int16 3,2 : 32767 -32768 92 -72 68 67\012out int16 3,4 : -2 -32768 32741 -66 12 20 -73 100 -28 6 150 64\012case int16/3x4/a#7/number\012tol 0\012in x int16 3,4 : 32767 -32768 -27 -66 -80 20 -1 100 -96 6 83 64\012arg index str a\012in a bool 3,4 : 0 0 0 0 0 0 0 0 0 0 0 0\012arg x2 int 3\012out int16 3,4 : 32767 -32768 -27 -66 -80 20 -1 100 -96 6 83 64\012case int16/3x4/a#7/each\012tol 0\012in x int16 3,4 : 32767 -32768 -27 -66 -80 20 -1 100 -96 6 83 64\012arg index str a\012in a bool 3,4 : 0 0 0 0 0 0 0 0 0 0 0 0\012in x2 int16 0 :\012out int16 3,4 : 32767 -32768 -27 -66 -80 20 -1 100 -96 6 83 64\012case int16/3x4/a#8/number\012tol 0\012in x int16 3,4 : 32767 -32768 -27 -66 -80 20 -1 100 -96 6 83 64\012arg index str a\012in a int64 2 : 2 0\012arg x2 int 3\012out int16 3,4 : -32766 -32765 -24 -63 -80 20 -1 100 -93 9 86 67\012case int16/3x4/a#8/each\012tol 0\012in x int16 3,4 : 32767 -32768 -27 -66 -80 20 -1 100 -96 6 83 64\012arg index str a\012in a int64 2 : 2 0\012in x2 int16 2,4 : 32767 -32768 -87 -84 16 39 -82 -87\012out int16 3,4 : -32753 -32729 -109 -153 -80 20 -1 100 32671 -32762 -4 -20\012case int16/3x4/a#9/number\012tol 0\012in x int16 3,4 : 32767 -32768 -27 -66 -80 20 -1 100 -96 6 83 64\012arg index str a\012in a int64 4 : -1 0 2 2\012arg x2 int 3\012out int16 3,4 : -32766 -32765 -24 -63 -80 20 -1 100 -93 9 86 67\012case int16/3x4/a#9/each\012tol 0\012in x int16 3,4 : 32767 -32768 -27 -66 -80 20 -1 100 -96 6 83 64\012arg index str a\012in a int64 4 : -1 0 2 2\012in x2 int16 4,4 : 32767 -32768 15 23 -14 17 -35 36 -64 55 -76 94 15 -96 32 59\012out int16 3,4 : 32753 -32751 -62 -30 -80 20 -1 100 -81 -90 115 123\012case int16/3x4/_,a#10/number\012tol 0\012in x int16 3,4 : 32767 -32768 -27 -66 -80 20 -1 100 -96 6 83 64\012arg index str _,a\012in a int64 3 : 3 -4 1\012arg x2 int 3\012out int16 3,4 : -32766 -32765 -27 -63 -77 23 -1 103 -93 9 83 67\012case int16/3x4/_,a#10/each\012tol 0\012in x int16 3,4 : 32767 -32768 -27 -66 -80 20 -1 100 -96 6 83 64\012arg index str _,a\012in a int64 3 : 3 -4 1\012in x2 int16 3,3 : 32767 -32768 64 -14 -47 26 -16 -14 -8\012out int16 3,4 : -1 -32704 -27 32701 -127 46 -1 86 -110 -2 83 48\012case int16/3x4/_|-1,a#11/number\012tol 0\012in x int16 3,4 : 32767 -32768 -27 -66 -80 20 -1 100 -96 6 83 64\012arg index str _|-1,a\012in a int64 2 : 0 3\012arg x2 int 3\012out int16 3,4 : -32766 -32768 -27 -63 -77 20 -1 103 -93 6 83 67\012case int16/3x4/_|-1,a#11/each\012tol 0\012in x int16 3,4 : 32767 -32768 -27 -66 -80 20 -1 100 -96 6 83 64\012arg index str _|-1,a\012in a int64 2 : 0 3\012in x2 int16 3,2 : 32767 -32768 32 84 56 51\012out int16 3,4 : -32713 -32768 -27 -15 -48 20 -1 184 32671 6 83 -32704\012case int16/3x4/1,a#12/number\012tol 0\012in x int16 3,4 : 32767 -32768 -27 -66 -80 20 -1 100 -96 6 83 64\012arg index str 1,a\012in a int64 3 : 3 3 0\012arg x2 int 3\012out int16 3,4 : 32767 -32768 -27 -66 -77 20 -1 103 -96 6 83 64\012case int16/3x4/1,a#12/each\012tol 0\012in x int16 3,4 : 32767 -32768 -27 -66 -80 20 -1 100 -96 6 83 64\012arg index str 1,a\012in a int64 3 : 3 3 0\012in x2 int16 3 : 32767 -32768 92\012out int16 3,4 : 32767 -32768 -27 -66 12 20 -1 -32668 -96 6 83 64\012case int16/3x4/a,2#13/number\012tol 0\012in x int16 3,4 : 32767 -32768 -27 -66 -80 20 -1 100 -96 6 83 64\012arg index str a,2\012in a int64 2 : 2 -1\012arg x2 int 3\012out int16 3,4 : 32767 -32768 -27 -66 -80 20 -1 100 -96 6 86 64\012case int16/3x4/a,2#13/each\012tol 0\012in x int16 3,4 : 32767 -32768 -27 -66 -80 20 -1 100 -96 6 83 64\012arg index str a,2\012in a int64 2 : 2 -1\012in x2 int16 2 : 32767 -32768\012out int16 3,4 : 32767 -32768 -27 -66 -80 20 -1 100 -96 6 -32685 64\012case int16/3x4/a,1..2#14/number\012tol 0\012in x int16 3,4 : 32767 -32768 -27 -66 -80 20 -1 100 -96 6 83 64\012arg index str a,1..2\012in a int64 2 : 1 0\012arg x2 int 3\012out int16 3,4 : 32767 -32765 -24 -66 -80 23 2 100 -96 6 83 64\012case int16/3x4/a,1..2#14/each\012tol 0\012in x int16 3,4 : 32767 -32768 -27 -66 -80 20 -1 100 -96 6 83 64\012arg index str a,1..2\012in a int64 2 : 1 0\012in x2 int16 2,2 : 32767 -32768 -85 -23\012out int16 3,4 : 32767 32683 -50 -66 -80 -32749 32767 100 -96 6 83 64\012case int16/3x4/_,a#15/number\012tol 0\012in x int16 3,4 : 32767 -32768 -27 -66 -80 20 -1 100 -96 6 83 64\012arg index str _,a\012in a int64 2,2 : 0 1 2 3\012arg x2 int 3\012out int16 3,4 : -32766 -32765 -24 -63 -77 23 2 103 -93 9 86 67\012case int16/3x4/_,a#15/each\012tol 0\012in x int16 3,4 : 32767 -32768 -27 -66 -80 20 -1 100 -96 6 83 64\012arg index str _,a\012in a int64 2,2 : 0 1 2 3\012in x2 int16 3,2,2 : 32767 -32768 65 84 32 63 87 -1 -93 40 60 32\012out int16 3,4 : -2 0 38 18 -48 83 86 99 -189 46 143 96\012case int16/3x4/a,b#16/number\012tol 0\012in x int16 3,4 : 32767 -32768 -27 -66 -80 20 -1 100 -96 6 83 64\012arg index str a,b\012in a int64 3 : 0 2 1\012in b int64 3 : 1 -1 0\012arg x2 int 3\012out int16 3,4 : 32767 -32765 -27 -66 -77 20 -1 100 -96 6 83 67\012case int16/3x4/a,b#16/each\012tol 0\012in x int16 3,4 : 32767 -32768 -27 -66 -80 20 -1 100 -96 6 83 64\012arg index str a,b\012in a int64 3 : 0 2 1\012in b int64 3 : 1 -1 0\012in x2 int16 3 : 32767 -32768 85\012out int16 3,4 : 32767 -1 -27 -66 5 20 -1 100 -96 6 83 -32704\012case int16/3x4/a,b#17/number\012tol 0\012in x int16 3,4 : 32767 -32768 -27 -66 -80 20 -1 100 -96 6 83 64\012arg index str a,b\012in a int64 2,1 : 0 -1\012in b int64 2 : 1 3\012arg x2 int 3\012out int16 3,4 : 32767 -32765 -27 -63 -80 20 -1 100 -96 9 83 67\012case int16/3x4/a,b#17/each\012tol 0\012in x int16 3,4 : 32767 -32768 -27 -66 -80 20 -1 100 -96 6 83 64\012arg index str a,b\012in a int64 2,1 : 0 -1\012in b int64 2 : 1 3\012in x2 int16 2,2 : 32767 -32768 -55 -57\012out int16 3,4 : 32767 -1 -27 32702 -80 20 -1 100 -96 -49 83 7\012case int16/3x4/a,b#18/number\012tol 0\012in x int16 3,4 : 32767 -32768 -27 -66 -80 20 -1 100 -96 6 83 64\012arg index str a,b\012in a int64 1 : 2\012in b int64 4 : 0 1 2 3\012arg x2 int 3\012out int16 3,4 : 32767 -32768 -27 -66 -80 20 -1 100 -93 9 86 67\012case int16/3x4/a,b#18/each\012tol 0\012in x int16 3,4 : 32767 -32768 -27 -66 -80 20 -1 100 -96 6 83 64\012arg index str a,b\012in a int64 1 : 2\012in b int64 4 : 0 1 2 3\012in x2 int16 4 : 32767 -32768 72 42\012out int16 3,4 : 32767 -32768 -27 -66 -80 20 -1 100 32671 -32762 155 106\012case int16/3x4/b,a#19/number\012tol 0\012in x int16 3,4 : 32767 -32768 -27 -66 -80 20 -1 100 -96 6 83 64\012arg index str b,a\012in a int64 2 : 0 1\012in b int64 2 : 2 2\012arg x2 int 3\012out int16 3,4 : 32767 -32768 -27 -66 -80 20 -1 100 -93 9 83 64\012case int16/3x4/b,a#19/each\012tol 0\012in x int16 3,4 : 32767 -32768 -27 -66 -80 20 -1 100 -96 6 83 64\012arg index str b,a\012in a int64 2 : 0 1\012in b int64 2 : 2 2\012in x2 int16 2 : 32767 -32768\012out int16 3,4 : 32767 -32768 -27 -66 -80 20 -1 100 32671 -32762 83 64\012case int16/3x4/a,b,new#20/number\012tol 0\012in x int16 3,4 : 32767 -32768 -27 -66 -80 20 -1 100 -96 6 83 64\012arg index str a,b,new\012in a int64 2 : 0 2\012in b int64 2 : 1 3\012arg x2 int 3\012out int16 3,4 : 32767 -32765 -27 -66 -80 20 -1 100 -96 6 83 67\012case int16/3x4/a,b,new#20/each\012tol 0\012in x int16 3,4 : 32767 -32768 -27 -66 -80 20 -1 100 -96 6 83 64\012arg index str a,b,new\012in a int64 2 : 0 2\012in b int64 2 : 1 3\012in x2 int16 2,1 : 32767 -32768\012out int16 3,4 : 32767 -1 -27 -66 -80 20 -1 100 -96 6 83 -32704\012case int16/3x4/rest,a#21/number\012tol 0\012in x int16 3,4 : 32767 -32768 -27 -66 -80 20 -1 100 -96 6 83 64\012arg index str rest,a\012in a int64 2 : 1 2\012arg x2 int 3\012out int16 3,4 : 32767 -32765 -24 -66 -80 23 2 100 -96 9 86 64\012case int16/3x4/rest,a#21/each\012tol 0\012in x int16 3,4 : 32767 -32768 -27 -66 -80 20 -1 100 -96 6 83 64\012arg index str rest,a\012in a int64 2 : 1 2\012in x2 int16 3,2 : 32767 -32768 -66 7 -10 36\012out int16 3,4 : 32767 -1 32741 -66 -80 -46 6 100 -96 -4 119 64\012case int16/3x4/a,rest#22/number\012tol 0\012in x int16 3,4 : 32767 -32768 -27 -66 -80 20 -1 100 -96 6 83 64\012arg index str a,rest\012in a bool 3 : 1 1 1\012arg x2 int 3\012out int16 3,4 : -32766 -32765 -24 -63 -77 23 2 103 -93 9 86 67\012case int16/3x4/a,rest#22/each\012tol 0\012in x int16 3,4 : 32767 -32768 -27 -66 -80 20 -1 100 -96 6 83 64\012arg index str a,rest\012in a bool 3 : 1 1 1\012in x2 int16 3,4 : 32767 -32768 -92 74 -37 -50 10 58 -38 -12 17 -27\012out int16 3,4 : -2 0 -119 8 -117 -30 9 158 -134 -6 100 37\012case int16/2x3x4/a#0/number\012tol 0\012in x int16 2,3,4 : 32767 -32768 1 76 -5 75 -71 -20 -84 46 88 73 4 -90 99 -8 -43 -17 97 77 36 -47 33 -14\012arg index str a\012in a bool 2,3,4 : 1 1 0 1 1 0 0 0 0 0 1 1 1 0 0 1 1 1 1 0 0 0 0 1\012arg x2 int 3\012out int16 2,3,4 : -32766 -32765 1 79 -2 75 -71 -20 -84 46 91 76 7 -90 99 -5 -40 -14 100 77 36 -47 33 -11\012case int16/2x3x4/a#0/each\012tol 0\012in x int16 2,3,4 : 32767 -32768 1 76 -5 75 -71 -20 -84 46 88 73 4 -90 99 -8 -43 -17 97 77 36 -47 33 -14\012arg index str a\012in a bool 2,3,4 : 1 1 0 1 1 0 0 0 0 0 1 1 1 0 0 1 1 1 1 0 0 0 0 1\012in x2 int16 12 : 32767 -32768 -37 -44 38 -59 -34 4 -71 13 -48 0\012out int16 2,3,4 : -2 0 1 39 -49 75 -71 -20 -84 46 126 14 -30 -90 99 -4 -114 -4 49 77 36 -47 33 -14\012case int16/2x3x4/a#1/number\012tol 0\012in x int16 2,3,4 : 32767 -32768 1 76 -5 75 -71 -20 -84 46 88 73 4 -90 99 -8 -43 -17 97 77 36 -47 33 -14\012arg index str a\012in a bool 2,3 : 1 0 0 1 0 0\012arg x2 int 3\012out int16 2,3,4 : -32766 -32765 4 79 -5 75 -71 -20 -84 46 88 73 7 -87 102 -5 -43 -17 97 77 36 -47 33 -14\012case int16/2x3x4/a#1/each\012tol 0\012in x int16 2,3,4 : 32767 -32768 1 76 -5 75 -71 -20 -84 46 88 73 4 -90 99 -8 -43 -17 97 77 36 -47 33 -14\012arg index str a\012in a bool 2,3 : 1 0 0 1 0 0\012in x2 int16 2,4 : 32767 -32768 68 8 -65 -50 21 -21\012out int16 2,3,4 : -2 0 69 84 -5 75 -71 -20 -84 46 88 73 -61 -140 120 -29 -43 -17 97 77 36 -47 33 -14\012case int16/2x3x4/_,a#2/number\012tol 0\012in x int16 2,3,4 : 32767 -32768 1 76 -5 75 -71 -20 -84 46 88 73 4 -90 99 -8 -43 -17 97 77 36 -47 33 -14\012arg index str _,a\012in a bool 3,4 : 0 0 0 1 1 0 1 0 1 1 0 0\012arg x2 int 3\012out int16 2,3,4 : 32767 -32768 1 79 -2 75 -68 -20 -81 49 88 73 4 -90 99 -5 -40 -17 100 77 39 -44 33 -14\012case int16/2x3x4/_,a#2/each\012tol 0\012in x int16 2,3,4 : 32767 -32768 1 76 -5 75 -71 -20 -84 46 88 73 4 -90 99 -8 -43 -17 97 77 36 -47 33 -14\012arg index str _,a\012in a bool 3,4 : 0 0 0 1 1 0 1 0 1 1 0 0\012in x2 int16 2,5 : 32767 -32768 26 77 -41 -91 18 19 -57 26\012out int16 2,3,4 : 32767 -32768 1 -32693 32763 75 -45 -20 -7 5 88 73 4 -90 99 -99 -25 -17 116 77 -21 -21 33 -14\012case int16/2x3x4/1,a#3/number\012tol 0\012in x int16 2,3,4 : 32767 -32768 1 76 -5 75 -71 -20 -84 46 88 73 4 -90 99 -8 -43 -17 97 77 36 -47 33 -14\012arg index str 1,a\012in a bool 3,4 : 0 0 0 1 1 0 1 0 1 1 0 0\012arg x2 int 3\012out int16 2,3,4 : 32767 -32768 1 76 -5 75 -71 -20 -84 46 88 73 4 -90 99 -5 -40 -17 100 77 39 -44 33 -14\012case int16/2x3x4/1,a#3/each\012tol 0\012in x int16 2,3,4 : 32767 -32768 1 76 -5 75 -71 -20 -84 46 88 73 4 -90 99 -8 -43 -17 97 77 36 -47 33 -14\012arg index str 1,a\012in a bool 3,4 : 0 0 0 1 1 0 1 0 1 1 0 0\012in x2 int16 5 : 32767 -32768 28 46 98\012out int16 2,3,4 : 32767 -32768 1 76 -5 75 -71 -20 -84 46 88 73 4 -90 99 32759 32725 -17 125 77 82 51 33 -14\012case int16/2x3x4/a,0#4/number\012tol 0\012in x int16 2,3,4 : 32767 -32768 1 76 -5 75 -71 -20 -84 46 88 73 4 -90 99 -8 -43 -17 97 77 36 -47 33 -14\012arg index str a,0\012in a bool 2,3 : 1 0 0 1 0 0\012arg x2 int 3\012out int16 2,3,4 : -32766 -32768 1 76 -5 75 -71 -20 -84 46 88 73 7 -90 99 -8 -43 -17 97 77 36 -47 33 -14\012case int16/2x3x4/a,0#4/each\012tol 0\012in x int16 2,3,4 : 32767 -32768 1 76 -5 75 -71 -20 -84 46 88 73 4 -90 99 -8 -43 -17 97 77 36 -47 33 -14\012arg index str a,0\012in a bool 2,3 : 1 0 0 1 0 0\012in x2 int16 2 : 32767 -32768\012out int16 2,3,4 : -2 -32768 1 76 -5 75 -71 -20 -84 46 88 73 -32764 -90 99 -8 -43 -17 97 77 36 -47 33 -14\012case int16/2x3x4/_,a#5/number\012tol 0\012in x int16 2,3,4 : 32767 -32768 1 76 -5 75 -71 -20 -84 46 88 73 4 -90 99 -8 -43 -17 97 77 36 -47 33 -14\012arg index str _,a\012in a bool 3 : 0 1 0\012arg x2 int 3\012out int16 2,3,4 : 32767 -32768 1 76 -2 78 -68 -17 -84 46 88 73 4 -90 99 -8 -40 -14 100 80 36 -47 33 -14\012case int16/2x3x4/_,a#5/each\012tol 0\012in x int16 2,3,4 : 32767 -32768 1 76 -5 75 -71 -20 -84 46 88 73 4 -90 99 -8 -43 -17 97 77 36 -47 33 -14\012arg index str _,a\012in a bool 3 : 0 1 0\012in x2 int16 2,1,4 : 32767 -32768 44 67 6 -30 76 -58\012out int16 2,3,4 : 32767 -32768 1 76 32762 -32693 -27 47 -84 46 88 73 4 -90 99 -8 -37 -47 173 19 36 -47 33 -14\012case int16/2x3x4/_,a,1..2#6/number\012tol 0\012in x int16 2,3,4 : 32767 -32768 1 76 -5 75 -71 -20 -84 46 88 73 4 -90 99 -8 -43 -17 97 77 36 -47 33 -14\012arg index str _,a,1..2\012in a bool 3 : 0 1 0\012arg x2 int 3\012out int16 2,3,4 : 32767 -32768 1 76 -5 78 -68 -20 -84 46 88 73 4 -90 99 -8 -43 -14 100 77 36 -47 33 -14\012case int16/2x3x4/_,a,1..2#6/each\012tol 0\012in x int16 2,3,4 : 32767 -32768 1 76 -5 75 -71 -20 -84 46 88 73 4 -90 99 -8 -43 -17 97 77 36 -47 33 -14\012arg index str _,a,1..2\012in a bool 3 : 0 1 0\012in x2 int16 2,1,2 : 32767 -32768 92 -72\012out int16 2,3,4 : 32767 -32768 1 76 -5 -32694 32697 -20 -84 46 88 73 4 -90 99 -8 -43 75 25 77 36 -47 33 -14\012case int16/2x3x4/rest,a#7/number\012tol 0\012in x int16 2,3,4 : 32767 -32768 1 76 -5 75 -71 -20 -84 46 88 73 4 -90 99 -8 -43 -17 97 77 36 -47 33 -14\012arg index str rest,a\012in a bool 4 : 0 1 0 0\012arg x2 int 3\012out int16 2,3,4 : 32767 -32765 1 76 -5 78 -71 -20 -84 49 88 73 4 -87 99 -8 -43 -14 97 77 36 -44 33 -14\012case int16/2x3x4/rest,a#7/each\012tol 0\012in x int16 2,3,4 : 32767 -32768 1 76 -5 75 -71 -20 -84 46 88 73 4 -90 99 -8 -43 -17 97 77 36 -47 33 -14\012arg index str rest,a\012in a bool 4 : 0 1 0 0\012in x2 int16 2,3,1 : 32767 -32768 82 -87 -99 16\012out int16 2,3,4 : 32767 -1 1 76 -5 -32693 -71 -20 -84 128 88 73 4 -177 99 -8 -43 -116 97 77 36 -31 33 -14\012case int16/2x3x4/a#8/number\012tol 0\012in x int16 2,3,4 : 32767 -32768 1 76 -5 75 -71 -20 -84 46 88 73 4 -90 99 -8 -43 -17 97 77 36 -47 33 -14\012arg index str a\012in a int64 3 : 1 0 1\012arg x2 int 3\012out int16 2,3,4 : -32766 -32765 4 79 -2 78 -68 -17 -81 49 91 76 7 -87 102 -5 -40 -14 100 80 39 -44 36 -11\012case int16/2x3x4/a#8/each\012tol 0\012in x int16 2,3,4 : 32767 -32768 1 76 -5 75 -71 -20 -84 46 88 73 4 -90 99 -8 -43 -17 97 77 36 -47 33 -14\012arg index str a\012in a int64 3 : 1 0 1\012in x2 int16 3,3,4 : 32767 -32768 -87 -84 16 39 -82 -87 63 -37 -87 -80 -3 -62 86 -76 -37 -77 38 -22 -97 82 64 -53 -73 -1 26 65 -96 -33 -54 35 -15 -79 -1 18\012out int16 2,3,4 : 32764 32706 87 0 -42 -2 -33 -42 -181 128 152 20 -69 -91 125 57 -139 -50 43 112 21 -126 32 4\012case int16/2x3x4/_,a#9/number\012tol 0\012in x int16 2,3,4 : 32767 -32768 1 76 -5 75 -71 -20 -84 46 88 73 4 -90 99 -8 -43 -17 97 77 36 -47 33 -14\012arg index str _,a\012in a int64 2 : 2 -3\012arg x2 int 3\012out int16 2,3,4 : -32766 -32765 4 79 -5 75 -71 -20 -81 49 91 76 7 -87 102 -5 -43 -17 97 77 39 -44 36 -11\012case int16/2x3x4/_,a#9/each\012tol 0\012in x int16 2,3,4 : 32767 -32768 1 76 -5 75 -71 -20 -84 46 88 73 4 -90 99 -8 -43 -17 97 77 36 -47 33 -14\012arg index str _,a\012in a int64 2 : 2 -3\012in x2 int16 2,2,4 : 32767 -32768 15 23 -14 17 -35 36 -64 55 -76 94 15 -96 32 59\012out int16 2,3,4 : 32753 -32751 -34 112 -5 75 -71 -20 32683 -32722 103 96 19 -186 131 51 -43 -17 97 77 -28 8 -43 80\012case int16/2x3x4/rest,a#10/number\012tol 0\012in x int16 2,3,4 : 32767 -32768 1 76 -5 75 -71 -20 -84 46 88 73 4 -90 99 -8 -43 -17 97 77 36 -47 33 -14\012arg index str rest,a\012in a int64 2 : 3 0\012arg x2 int 3\012out int16 2,3,4 : -32766 -32768 1 79 -2 75 -71 -17 -81 46 88 76 7 -90 99 -5 -40 -17 97 80 39 -47 33 -11\012case int16/2x3x4/rest,a#10/each\012tol 0\012in x int16 2,3,4 : 32767 -32768 1 76 -5 75 -71 -20 -84 46 88 73 4 -90 99 -8 -43 -17 97 77 36 -47 33 -14\012arg index str rest,a\012in a int64 2 : 3 0\012in x2 int16 2,3,2 : 32767 -32768 64 -14 -47 26 -16 -14 -8 -38 -96 -65\012out int16 2,3,4 : -1 -32768 1 -32693 -19 75 -71 44 -58 46 88 26 -10 -90 99 -24 -81 -17 97 69 -29 -47 33 -110\012case int16/2x3x4/a,b#11/number\012tol 0\012in x int16 2,3,4 : 32767 -32768 1 76 -5 75 -71 -20 -84 46 88 73 4 -90 99 -8 -43 -17 97 77 36 -47 33 -14\012arg index str a,b\012in a int64 2 : 0 1\012in b int64 2 : 2 -1\012arg x2 int 3\012out int16 2,3,4 : 32767 -32768 1 76 -5 75 -71 -20 -81 49 91 76 4 -90 99 -8 -43 -17 97 77 39 -44 36 -11\012case int16/2x3x4/a,b#11/each\012tol 0\012in x int16 2,3,4 : 32767 -32768 1 76 -5 75 -71 -20 -84 46 88 73 4 -90 99 -8 -43 -17 97 77 36 -47 33 -14\012arg index str a,b\012in a int64 2 : 0 1\012in b int64 2 : 2 -1\012in x2 int16 2,4 : 32767 -32768 32 84 56 51 -16 -46\012out int16 2,3,4 : 32767 -32768 1 76 -5 75 -71 -20 32683 -32722 120 157 4 -90 99 -8 -43 -17 97 77 92 4 17 -60\012case int16/2x3x4/_,a,b#12/number\012tol 0\012in x int16 2,3,4 : 32767 -32768 1 76 -5 75 -71 -20 -84 46 88 73 4 -90 99 -8 -43 -17 97 77 36 -47 33 -14\012arg index str _,a,b\012in a int64 3 : 0 2 2\012in b int64 3 : 3 -2 0\012arg x2 int 3\012out int16 2,3,4 : 32767 -32768 1 79 -5 75 -71 -20 -81 46 91 73 4 -90 99 -5 -43 -17 97 77 39 -47 36 -14\012case int16/2x3x4/_,a,b#12/each\012tol 0\012in x int16 2,3,4 : 32767 -32768 1 76 -5 75 -71 -20 -84 46 88 73 4 -90 99 -8 -43 -17 97 77 36 -47 33 -14\012arg index str _,a,b\012in a int64 3 : 0 2 2\012in b int64 3 : 3 -2 0\012in x2 int16 2,3 : 32767 -32768 92 -84 -31 82\012out int16 2,3,4 : 32767 -32768 1 -32693 -5 75 -71 -20 8 46 -32680 73 4 -90 99 -92 -43 -17 97 77 118 -47 2 -14\012case int16/2x3x4/1,a,b#13/number\012tol 0\012in x int16 2,3,4 : 32767 -32768 1 76 -5 75 -71 -20 -84 46 88 73 4 -90 99 -8 -43 -17 97 77 36 -47 33 -14\012arg index str 1,a,b\012in a int64 2 : 0 2\012in b int64 2 : 3 3\012arg x2 int 3\012out int16 2,3,4 : 32767 -32768 1 76 -5 75 -71 -20 -84 46 88 73 4 -90 99 -5 -43 -17 97 77 36 -47 33 -11\012case int16/2x3x4/1,a,b#13/each\012tol 0\012in x int16 2,3,4 : 32767 -32768 1 76 -5 75 -71 -20 -84 46 88 73 4 -90 99 -8 -43 -17 97 77 36 -47 33 -14\012arg index str 1,a,b\012in a int64 2 : 0 2\012in b int64 2 : 3 3\012in x2 int16 2 : 32767 -32768\012out int16 2,3,4 : 32767 -32768 1 76 -5 75 -71 -20 -84 46 88 73 4 -90 99 32759 -43 -17 97 77 36 -47 33 32754\012case int16/2x3x4/_,a,^1#14/number\012tol 0\012in x int16 2,3,4 : 32767 -32768 1 76 -5 75 -71 -20 -84 46 88 73 4 -90 99 -8 -43 -17 97 77 36 -47 33 -14\012arg index str _,a,^1\012in a int64 2 : 2 0\012arg x2 int 3\012out int16 2,3,4 : 32767 -32768 1 79 -5 75 -71 -20 -84 46 88 76 4 -90 99 -5 -43 -17 97 77 36 -47 33 -11\012case int16/2x3x4/_,a,^1#14/each\012tol 0\012in x int16 2,3,4 : 32767 -32768 1 76 -5 75 -71 -20 -84 46 88 73 4 -90 99 -8 -43 -17 97 77 36 -47 33 -14\012arg index str _,a,^1\012in a int64 2 : 2 0\012in x2 int16 2,2 : 32767 -32768 -85 -23\012out int16 2,3,4 : 32767 -32768 1 -32692 -5 75 -71 -20 -84 46 88 -32696 4 -90 99 -31 -43 -17 97 77 36 -47 33 -99\012case int16/2x3x4/0..0,a,b#15/number\012tol 0\012in x int16 2,3,4 : 32767 -32768 1 76 -5 75 -71 -20 -84 46 88 73 4 -90 99 -8 -43 -17 97 77 36 -47 33 -14\012arg index str 0..0,a,b\012in a int64 2 : 1 1\012in b int64 2,1 : 0 3\012arg x2 int 3\012out int16 2,3,4 : 32767 -32768 1 76 -2 75 -71 -17 -84 46 88 73 4 -90 99 -8 -43 -17 97 77 36 -47 33 -14\012case int16/2x3x4/0..0,a,b#15/each\012tol 0\012in x int16 2,3,4 : 32767 -32768 1 76 -5 75 -71 -20 -84 46 88 73 4 -90 99 -8 -43 -17 97 77 36 -47 33 -14\012arg index str 0..0,a,b\012in a int64 2 : 1 1\012in b int64 2,1 : 0 3\012in x2 int16 1,2,2 : 32767 -32768 65 84\012out int16 2,3,4 : 32767 -32768 1 76 32763 75 -71 64 -84 46 88 73 4 -90 99 -8 -43 -17 97 77 36 -47 33 -14\012case int16/2x3x4/a,b,_|-1#16/number\012tol 0\012in x int16 2,3,4 : 32767 -32768 1 76 -5 75 -71 -20 -84 46 88 73 4 -90 99 -8 -43 -17 97 77 36 -47 33 -14\012arg index str a,b,_|-1\012in a int64 2 : 1 0\012in b int64 2 : 0 2\012arg x2 int 3\012out int16 2,3,4 : 32767 -32768 1 76 -5 75 -71 -20 -81 49 91 76 7 -87 102 -5 -43 -17 97 77 36 -47 33 -14\012case int16/2x3x4/a,b,_|-1#16/each\012tol 0\012in x int16 2,3,4 : 32767 -32768 1 76 -5 75 -71 -20 -84 46 88 73 4 -90 99 -8 -43 -17 97 77 36 -47 33 -14\012arg index str a,b,_|-1\012in a int64 2 : 1 0\012in b int64 2 : 0 2\012in x2 int16 2,4 : 32767 -32768 85 51 -89 98 65 32\012out int16 2,3,4 : 32767 -32768 1 76 -5 75 -71 -20 -52 111 186 -16 55 -5 -32669 32759 -43 -17 97 77 36 -47 33 -14\012case int16/2x3x4/rest,1,a#17/number\012tol 0\012in x int16 2,3,4 : 32767 -32768 1 76 -5 75 -71 -20 -84 46 88 73 4 -90 99 -8 -43 -17 97 77 36 -47 33 -14\012arg index str rest,1,a\012in a int64 2 : 0 3\012arg x2 int 3\012out int16 2,3,4 : 32767 -32768 1 76 -2 75 -71 -17 -84 46 88 73 4 -90 99 -8 -40 -17 97 80 36 -47 33 -14\012case int16/2x3x4/rest,1,a#17/each\012tol 0\012in x int16 2,3,4 : 32767 -32768 1 76 -5 75 -71 -20 -84 46 88 73 4 -90 99 -8 -43 -17 97 77 36 -47 33 -14\012arg index str rest,1,a\012in a int64 2 : 0 3\012in x2 int16 2,2 : 32767 -32768 -55 -57\012out int16 2,3,4 : 32767 -32768 1 76 32762 75 -71 32748 -84 46 88 73 4 -90 99 -8 -98 -17 97 20 36 -47 33 -14\012case int16/2x3x4/rest#18/number\012tol 0\012in x int16 2,3,4 : 32767 -32768 1 76 -5 75 -71 -20 -84 46 88 73 4 -90 99 -8 -43 -17 97 77 36 -47 33 -14\012arg index str rest\012arg x2 int 3\012out int16 2,3,4 : -32766 -32765 4 79 -2 78 -68 -17 -81 49 91 76 7 -87 102 -5 -40 -14 100 80 39 -44 36 -11\012case int16/2x3x4/rest#18/each\012tol 0\012in x int16 2,3,4 : 32767 -32768 1 76 -5 75 -71 -20 -84 46 88 73 4 -90 99 -8 -43 -17 97 77 36 -47 33 -14\012arg index str rest\012in x2 int16 2,3,4 : 32767 -32768 72 42 39 8 62 -91 79 76 -13 -25 50 42 -74 -9 43 -8 52 -42 -45 -66 60 97\012out int16 2,3,4 : -2 0 73 118 34 83 -9 -111 -5 122 75 48 54 -48 25 -17 0 -25 149 35 -9 -113 93 83\012case int16/2x3x4/rest,0#19/number\012tol 0\012in x int16 2,3,4 : 32767 -32768 1 76 -5 75 -71 -20 -84 46 88 73 4 -90 99 -8 -43 -17 97 77 36 -47 33 -14\012arg index str rest,0\012arg x2 int 3\012out int16 2,3,4 : -32766 -32768 1 76 -2 75 -71 -20 -81 46 88 73 7 -90 99 -8 -40 -17 97 77 39 -47 33 -14\012case int16/2x3x4/rest,0#19/each\012tol 0\012in x int16 2,3,4 : 32767 -32768 1 76 -5 75 -71 -20 -84 46 88 73 4 -90 99 -8 -43 -17 97 77 36 -47 33 -14\012arg index str rest,0\012in x2 int16 2,3 : 32767 -32768 37 88 -57 32\012out int16 2,3,4 : -2 -32768 1 76 32763 75 -71 -20 -47 46 88 73 92 -90 99 -8 -100 -17 97 77 68 -47 33 -14\012case int16/2x3x4/0,rest,^1#20/number\012tol 0\012in x int16 2,3,4 : 32767 -32768 1 76 -5 75 -71 -20 -84 46 88 73 4 -90 99 -8 -43 -17 97 77 36 -47 33 -14\012arg index str 0,rest,^1\012arg x2 int 3\012out int16 2,3,4 : 32767 -32768 1 79 -5 75 -71 -17 -84 46 88 76 4 -90 99 -8 -43 -17 97 77 36 -47 33 -14\012case int16/2x3x4/0,rest,^1#20/each\012tol 0\012in x int16 2,3,4 : 32767 -32768 1 76 -5 75 -71 -20 -84 46 88 73 4 -90 99 -8 -43 -17 97 77 36 -47 33 -14\012arg index str 0,rest,^1\012in x2 int16 3 : 32767 -32768 19\012out int16 2,3,4 : 32767 -32768 1 -32693 -5 75 -71 32748 -84 46 88 92 4 -90 99 -8 -43 -17 97 77 36 -47 33 -14\012case int16/2x3x4/rest,new#21/number\012tol 0\012in x int16 2,3,4 : 32767 -32768 1 76 -5 75 -71 -20 -84 46 88 73 4 -90 99 -8 -43 -17 97 77 36 -47 33 -14\012arg index str rest,new\012arg x2 int 3\012out int16 2,3,4 : -32766 -32765 4 79 -2 78 -68 -17 -81 49 91 76 7 -87 102 -5 -40 -14 100 80 39 -44 36 -11\012case int16/2x3x4/rest,new#21/each\012tol 0\012in x int16 2,3,4 : 32767 -32768 1 76 -5 75 -71 -20 -84 46 88 73 4 -90 99 -8 -43 -17 97 77 36 -47 33 -14\012arg index str rest,new\012in x2 int16 2,3,4,1 : 32767 -32768 -66 7 -10 36 0 42 -93 -84 -38 -84 -22 58 59 43 -84 -94 45 -80 96 -79 -37 83\012out int16 2,3,4 : -2 0 -65 83 -15 111 -71 22 -177 -38 50 -11 -18 -32 158 35 -127 -111 142 -3 132 -126 -4 69\012case int16/2x3x4/1,rest#22/number\012tol 0\012in x int16 2,3,4 : 32767 -32768 1 76 -5 75 -71 -20 -84 46 88 73 4 -90 99 -8 -43 -17 97 77 36 -47 33 -14\012arg index str 1,rest\012arg x2 int 3\012out int16 2,3,4 : 32767 -32768 1 76 -5 75 -71 -20 -84 46 88 73 7 -87 102 -5 -40 -14 100 80 39 -44 36 -11\012case int16/2x3x4/1,rest#22/each\012tol 0\012in x int16 2,3,4 : 32767 -32768 1 76 -5 75 -71 -20 -84 46 88 73 4 -90 99 -8 -43 -17 97 77 36 -47 33 -14\012arg index str 1,rest\012in x2 int16 3,4 : 32767 -32768 -92 74 -37 -50 10 58 -38 -12 17 -27\012out int16 2,3,4 : 32767 -32768 1 76 -5 75 -71 -20 -84 46 88 73 -32765 32678 7 66 -80 -67 107 135 -2 -59 50 -41\012case int16/2x3x4/_,1,2,rest#23/number\012tol 0\012in x int16 2,3,4 : 32767 -32768 1 76 -5 75 -71 -20 -84 46 88 73 4 -90 99 -8 -43 -17 97 77 36 -47 33 -14\012arg index str _,1,2,rest\012arg x2 int 3\012out int16 2,3,4 : 32767 -32768 1 76 -5 75 -68 -20 -84 46 88 73 4 -90 99 -8 -43 -17 100 77 36 -47 33 -14\012case int16/2x3x4/_,1,2,rest#23/each\012tol 0\012in x int16 2,3,4 : 32767 -32768 1 76 -5 75 -71 -20 -84 46 88 73 4 -90 99 -8 -43 -17 97 77 36 -47 33 -14\012arg index str _,1,2,rest\012in x2 int16 2 : 32767 -32768\012out int16 2,3,4 : 32767 -32768 1 76 -5 75 32696 -20 -84 46 88 73 4 -90 99 -8 -43 -17 -32671 77 36 -47 33 -14\012case complex128/3x4-whole-complex\012tol 0\012in x1 complex128 3,4 : bff439a4e199abe6 bfceecfc02d08ee0 3ff7e9cb0e76bd0c 3ff3426ae2981ec6 3fe5b803f8d8817c bffa80de59fcb540 bffec34a412bab28 bfe2c67cc57f5e20 3fff0380d523151a bfe8fcddeab5069c 3fee4e33bd8043a4 3fbcbd8ab0bf0b00 3fd36238b7a70a50 bfea7bff18446804 3ff7e137e58624d4 3fff4fec2a19619c bfff971de15a2810 bff1ac7825631ea0 3fe9a315a6c5cabc 3ffa7e69a802da04 bfee4bceb7a2aa0c bfccf34b8bc0cb30 3ff2e63c5506c6ac 3fdb6288f8edeaa8\012arg view str whole\012arg x2 complex 3fe0000000000000 c000000000000000\012out complex128 3,4 : bfe87349c33357cc c001eecfc02d08ee 3fffe9cb0e76bd0c bfe97b2a3acfc274 3ff2dc01fc6c40be c00d406f2cfe5aa0 bff6c34a412bab28 c004b19f315fd788 400381c06a918a8d c0063f377aad41a7 3ff72719dec021d2 bffe342754f40f50 3fe9b11c5bd38528 c0069effc6111a01 3fffe137e58624d4 bfa6027abcd3cc80 bff7971de15a2810 c008d63c12b18f50 3ff4d18ad362e55e bfd606595ff497f0 bfdc979d6f455418 c001cf34b8bc0cb3 3ffae63c5506c6ac bff9275dc1c48556\012case complex128/3x4-whole-real\012tol 0\012in x1 complex128 3,4 : bff439a4e199abe6 bfceecfc02d08ee0 3ff7e9cb0e76bd0c 3ff3426ae2981ec6 3fe5b803f8d8817c bffa80de59fcb540 bffec34a412bab28 bfe2c67cc57f5e20 3fff0380d523151a bfe8fcddeab5069c 3fee4e33bd8043a4 3fbcbd8ab0bf0b00 3fd36238b7a70a50 bfea7bff18446804 3ff7e137e58624d4 3fff4fec2a19619c bfff971de15a2810 bff1ac7825631ea0 3fe9a315a6c5cabc 3ffa7e69a802da04 bfee4bceb7a2aa0c bfccf34b8bc0cb30 3ff2e63c5506c6ac 3fdb6288f8edeaa8\012arg view str whole\012arg x2 int 3\012out complex128 3,4 : 3ffbc65b1e66541a bfceecfc02d08ee0 4011fa72c39daf43 3ff3426ae2981ec6 400d6e00fe36205f bffa80de59fcb540 3ff13cb5bed454d8 bfe2c67cc57f5e20 4013c0e03548c546 bfe8fcddeab5069c 400f938cef6010e9 3fbcbd8ab0bf0b00 400a6c4716f4e14a bfea7bff18446804 4011f84df9618935 3fff4fec2a19619c 3ff068e21ea5d7f0 bff1ac7825631ea0 400e68c569b172af 3ffa7e69a802da04 40006d0c5217557d bfccf34b8bc0cb30 4010b98f1541b1ab 3fdb6288f8edeaa8\012case complex128/3x4-whole-array\012tol 0\012in x1 complex128 3,4 : bff439a4e199abe6 bfceecfc02d08ee0 3ff7e9cb0e76bd0c 3ff3426ae2981ec6 3fe5b803f8d8817c bffa80de59fcb540 bffec34a412bab28 bfe2c67cc57f5e20 3fff0380d523151a bfe8fcddeab5069c 3fee4e33bd8043a4 3fbcbd8ab0bf0b00 3fd36238b7a70a50 bfea7bff18446804 3ff7e137e58624d4 3fff4fec2a19619c bfff971de15a2810 bff1ac7825631ea0 3fe9a315a6c5cabc 3ffa7e69a802da04 bfee4bceb7a2aa0c bfccf34b8bc0cb30 3ff2e63c5506c6ac 3fdb6288f8edeaa8\012arg view str whole\012in x2 complex128 3,4 : bff96abe317136e4 bff8a54073fcdc1a bff3079e4faa10f8 3fbdd2b8ea79dbc0 bfed998678d1166c 3fe23565561c6c0c 3fee56cd487cb914 bfe2b32c392ffe98 3ffe0b2e7a694b60 3fd67544bdf3f3c0 3ff6a50087bc40fa bff8c2f00f5181a6 bff0abd4624ee396 3fe2d3b2acd0c350 bfdd35df626c7c08 bfbd1c88919a92c0 3fc098748a77ace0 bffbc0930a1b5ad2 3fd22ea0edaab440 3fd8f26fe04700e0 3ff8c4f273f2e328 3fdaee3bc53d1c78 3ffec63444d51d3c bffbba9c126e4d68\012out complex128 3,4 : c006d23189857165 bffc82dff456edf6 3fd388b2fb32b050 3ff51f96713fbc82 bfcf8609ffe253c0 bff1662baeee7f3a bfef2fc739da9d3c bff2bcd47f57ae5c 400e8757a7c6303d bfdb847717761978 4002e60d333e3166 bff6f717644590f6 bfe7a68c68ca4204 bfcea131adce92d0 3ff093c00ceb05d2 3ffd7e23a0ffb870 bffd840f500b3274 c006b68597bf3cb9 3ff15d330ecd926e 40005d82d00a4d1e 3fe33e1630431c44 3fc8e92bfeb96dc0 4008d6384cedf1f4 bff4e1f9d432d2be\012case complex128/3x4-reversed-complex\012tol 0\012in x1 complex128 3,4 : bff439a4e199abe6 bfceecfc02d08ee0 3ff7e9cb0e76bd0c 3ff3426ae2981ec6 3fe5b803f8d8817c bffa80de59fcb540 bffec34a412bab28 bfe2c67cc57f5e20 3fff0380d523151a bfe8fcddeab5069c 3fee4e33bd8043a4 3fbcbd8ab0bf0b00 3fd36238b7a70a50 bfea7bff18446804 3ff7e137e58624d4 3fff4fec2a19619c bfff971de15a2810 bff1ac7825631ea0 3fe9a315a6c5cabc 3ffa7e69a802da04 bfee4bceb7a2aa0c bfccf34b8bc0cb30 3ff2e63c5506c6ac 3fdb6288f8edeaa8\012arg view str reversed\012arg x2 complex 3fe0000000000000 c000000000000000\012out complex128 3,4 : bff7971de15a2810 c008d63c12b18f50 3ff4d18ad362e55e bfd606595ff497f0 bfdc979d6f455418 c001cf34b8bc0cb3 3ffae63c5506c6ac bff9275dc1c48556 400381c06a918a8d c0063f377aad41a7 3ff72719dec021d2 bffe342754f40f50 3fe9b11c5bd38528 c0069effc6111a01 3fffe137e58624d4 bfa6027abcd3cc80 bfe87349c33357cc c001eecfc02d08ee 3fffe9cb0e76bd0c bfe97b2a3acfc274 3ff2dc01fc6c40be c00d406f2cfe5aa0 bff6c34a412bab28 c004b19f315fd788\012case complex128/3x4-reversed-real\012tol 0\012in x1 complex128 3,4 : bff439a4e199abe6 bfceecfc02d08ee0 3ff7e9cb0e76bd0c 3ff3426ae2981ec6 3fe5b803f8d8817c bffa80de59fcb540 bffec34a412bab28 bfe2c67cc57f5e20 3fff0380d523151a bfe8fcddeab5069c 3fee4e33bd8043a4 3fbcbd8ab0bf0b00 3fd36238b7a70a50 bfea7bff18446804 3ff7e137e58624d4 3fff4fec2a19619c bfff971de15a2810 bff1ac7825631ea0 3fe9a315a6c5cabc 3ffa7e69a802da04 bfee4bceb7a2aa0c bfccf34b8bc0cb30 3ff2e63c5506c6ac 3fdb6288f8edeaa8\012arg view str reversed\012arg x2 int 3\012out complex128 3,4 : 3ff068e21ea5d7f0 bff1ac7825631ea0 400e68c569b172af 3ffa7e69a802da04 40006d0c5217557d bfccf34b8bc0cb30 4010b98f1541b1ab 3fdb6288f8edeaa8 4013c0e03548c546 bfe8fcddeab5069c 400f938cef6010e9 3fbcbd8ab0bf0b00 400a6c4716f4e14a bfea7bff18446804 4011f84df9618935 3fff4fec2a19619c 3ffbc65b1e66541a bfceecfc02d08ee0 4011fa72c39daf43 3ff3426ae2981ec6 400d6e00fe36205f bffa80de59fcb540 3ff13cb5bed454d8 bfe2c67cc57f5e20\012case complex128/3x4-reversed-array\012tol 0\012in x1 complex128 3,4 : bff439a4e199abe6 bfceecfc02d08ee0 3ff7e9cb0e76bd0c 3ff3426ae2981ec6 3fe5b803f8d8817c bffa80de59fcb540 bffec34a412bab28 bfe2c67cc57f5e20 3fff0380d523151a bfe8fcddeab5069c 3fee4e33bd8043a4 3fbcbd8ab0bf0b00 3fd36238b7a70a50 bfea7bff18446804 3ff7e137e58624d4 3fff4fec2a19619c bfff971de15a2810 bff1ac7825631ea0 3fe9a315a6c5cabc 3ffa7e69a802da04 bfee4bceb7a2aa0c bfccf34b8bc0cb30 3ff2e63c5506c6ac 3fdb6288f8edeaa8\012arg view str reversed\012in x2 complex128 3,4 : bff96abe317136e4 bff8a54073fcdc1a bff3079e4faa10f8 3fbdd2b8ea79dbc0 bfed998678d1166c 3fe23565561c6c0c 3fee56cd487cb914 bfe2b32c392ffe98 3ffe0b2e7a694b60 3fd67544bdf3f3c0 3ff6a50087bc40fa bff8c2f00f5181a6 bff0abd4624ee396 3fe2d3b2acd0c350 bfdd35df626c7c08 bfbd1c88919a92c0 3fc098748a77ace0 bffbc0930a1b5ad2 3fd22ea0edaab440 3fd8f26fe04700e0 3ff8c4f273f2e328 3fdaee3bc53d1c78 3ffec63444d51d3c bffbba9c126e4d68\012out complex128 3,4 : c00c80ee0965af7a c00528dc4caffd5d bfd8d84df11cae68 3ffc5b9536aa77c0 bffdf2aa9839e03c 3fd5f124e6587280 400108d17ca2919b bfc4079ef2e42510 400e8757a7c6303d bfdb847717761978 4002e60d333e3166 bff6f717644590f6 bfe7a68c68ca4204 bfcea131adce92d0 3ff093c00ceb05d2 3ffd7e23a0ffb870 bff22696504ab64a bfff9e328a756cae 3ffc757349e16a1c 3ff97f06daa9defe 4001d07a382f91f3 bff3c54f68ad6e22 3f47501d4b90a000 c0028eed3a96fe3c\012case complex128/3x4-every-second-complex\012tol 0\012in x1 complex128 3,4 : bff439a4e199abe6 bfceecfc02d08ee0 3ff7e9cb0e76bd0c 3ff3426ae2981ec6 3fe5b803f8d8817c bffa80de59fcb540 bffec34a412bab28 bfe2c67cc57f5e20 3fff0380d523151a bfe8fcddeab5069c 3fee4e33bd8043a4 3fbcbd8ab0bf0b00 3fd36238b7a70a50 bfea7bff18446804 3ff7e137e58624d4 3fff4fec2a19619c bfff971de15a2810 bff1ac7825631ea0 3fe9a315a6c5cabc 3ffa7e69a802da04 bfee4bceb7a2aa0c bfccf34b8bc0cb30 3ff2e63c5506c6ac 3fdb6288f8edeaa8\012arg view str every-second\012arg x2 complex 3fe0000000000000 c000000000000000\012out complex128 2,4 : bfe87349c33357cc c001eecfc02d08ee 3fffe9cb0e76bd0c bfe97b2a3acfc274 3ff2dc01fc6c40be c00d406f2cfe5aa0 bff6c34a412bab28 c004b19f315fd788 bff7971de15a2810 c008d63c12b18f50 3ff4d18ad362e55e bfd606595ff497f0 bfdc979d6f455418 c001cf34b8bc0cb3 3ffae63c5506c6ac bff9275dc1c48556\012case complex128/3x4-every-second-real\012tol 0\012in x1 complex128 3,4 : bff439a4e199abe6 bfceecfc02d08ee0 3ff7e9cb0e76bd0c 3ff3426ae2981ec6 3fe5b803f8d8817c bffa80de59fcb540 bffec34a412bab28 bfe2c67cc57f5e20 3fff0380d523151a bfe8fcddeab5069c 3fee4e33bd8043a4 3fbcbd8ab0bf0b00 3fd36238b7a70a50 bfea7bff18446804 3ff7e137e58624d4 3fff4fec2a19619c bfff971de15a2810 bff1ac7825631ea0 3fe9a315a6c5cabc 3ffa7e69a802da04 bfee4bceb7a2aa0c bfccf34b8bc0cb30 3ff2e63c5506c6ac 3fdb6288f8edeaa8\012arg view str every-second\012arg x2 int 3\012out complex128 2,4 : 3ffbc65b1e66541a bfceecfc02d08ee0 4011fa72c39daf43 3ff3426ae2981ec6 400d6e00fe36205f bffa80de59fcb540 3ff13cb5bed454d8 bfe2c67cc57f5e20 3ff068e21ea5d7f0 bff1ac7825631ea0 400e68c569b172af 3ffa7e69a802da04 40006d0c5217557d bfccf34b8bc0cb30 4010b98f1541b1ab 3fdb6288f8edeaa8\012case mixed/complex128+=float64\012tol 0\012in x1 complex128 3,4 : bff439a4e199abe6 bfceecfc02d08ee0 3ff7e9cb0e76bd0c 3ff3426ae2981ec6 3fe5b803f8d8817c bffa80de59fcb540 bffec34a412bab28 bfe2c67cc57f5e20 3fff0380d523151a bfe8fcddeab5069c 3fee4e33bd8043a4 3fbcbd8ab0bf0b00 3fd36238b7a70a50 bfea7bff18446804 3ff7e137e58624d4 3fff4fec2a19619c bfff971de15a2810 bff1ac7825631ea0 3fe9a315a6c5cabc 3ffa7e69a802da04 bfee4bceb7a2aa0c bfccf34b8bc0cb30 3ff2e63c5506c6ac 3fdb6288f8edeaa8\012arg view str whole\012in x2 float64 3,4 : bff96abe317136e4 bff3079e4faa10f8 bfed998678d1166c 3fee56cd487cb914 3ffe0b2e7a694b60 3ff6a50087bc40fa bff0abd4624ee396 bfdd35df626c7c08 3fc098748a77ace0 3fd22ea0edaab440 3ff8c4f273f2e328 3ffec63444d51d3c\012out complex128 3,4 : c006d23189857165 bfceecfc02d08ee0 3fd388b2fb32b050 3ff3426ae2981ec6 bfcf8609ffe253c0 bffa80de59fcb540 bfef2fc739da9d3c bfe2c67cc57f5e20 400e8757a7c6303d bfe8fcddeab5069c 4002e60d333e3166 3fbcbd8ab0bf0b00 bfe7a68c68ca4204 bfea7bff18446804 3ff093c00ceb05d2 3fff4fec2a19619c bffd840f500b3274 bff1ac7825631ea0 3ff15d330ecd926e 3ffa7e69a802da04 3fe33e1630431c44 bfccf34b8bc0cb30 4008d6384cedf1f4 3fdb6288f8edeaa8\012case complex64/3x4-whole-complex\012tol 0\012in x1 complex64 3,4 : bd6fe614 bfe8fa4f 3fc0f64e bfa6164d 3f13ea0a 3f4effdd bffe0346 bf459c5a 3ff3f099 bcc0bb5e 3fb76861 bf7af12f bfdc2314 bfc148e0 bf619fc7 3ea32246 3eb4b6ca bee408f0 bf8da10c bfbe1633 3efeba2a 3e5bba0c bec92707 bd5d5990\012arg view str whole\012arg x2 complex 3fe0000000000000 c000000000000000\012out complex64 3,4 : 3ee2033e c0747d28 40007b27 c0530b26 3f89f505 bf988012 bfbe0346 c0316716 4019f84c c0018177 3ff76861 c03ebc4c bf9c2314 c060a470 bec33f8e bfd7376e 3f5a5b65 c01c811e bf1b4218 c05f0b1a 3f7f5d15 bfe488be 3ddb63e4 c0037566\012case complex64/3x4-whole-real\012tol 0\012in x1 complex64 3,4 : bd6fe614 bfe8fa4f 3fc0f64e bfa6164d 3f13ea0a 3f4effdd bffe0346 bf459c5a 3ff3f099 bcc0bb5e 3fb76861 bf7af12f bfdc2314 bfc148e0 bf619fc7 3ea32246 3eb4b6ca bee408f0 bf8da10c bfbe1633 3efeba2a 3e5bba0c bec92707 bd5d5990\012arg view str whole\012arg x2 int 3\012out complex64 3,4 : 403c4068 bfe8fa4f 40903d94 bfa6164d 4064fa82 3f4effdd 3f81fcba bf459c5a 409cfc26 bcc0bb5e 408dda18 bf7af12f 3fa3dcec bfc148e0 4007980e 3ea32246 405696d9 bee408f0 3ff25ef4 bfbe1633 405fd745 3e5bba0c 4026db1f bd5d5990\012case complex64/3x4-whole-array\012tol 0\012in x1 complex64 3,4 : bd6fe614 bfe8fa4f 3fc0f64e bfa6164d 3f13ea0a 3f4effdd bffe0346 bf459c5a 3ff3f099 bcc0bb5e 3fb76861 bf7af12f bfdc2314 bfc148e0 bf619fc7 3ea32246 3eb4b6ca bee408f0 bf8da10c bfbe1633 3efeba2a 3e5bba0c bec92707 bd5d5990\012arg view str whole\012in x2 complex64 3,4 : 3e82177b bee0f7d8 3ed10cc3 3f72a8a7 3faec34d bfc01ce6 3f25f0f1 be5c0396 3fc53f3f be183e1c bfce4adb bf84740b 3fb5634e bf1fcf80 3f303a77 3ff89788 3f1a25b3 be817555 bf8c16f9 bf5b06e9 bf516576 3f9de8fb 3f49c10d bfe44d96\012out complex64 3,4 : 3e483571 c0109c22 3ff5397f beb307e6 3ff8b852 bf3139ef bfab0ace bf7c9d40 405c97ec be305588 be3713d0 c000f651 be9aff18 c0089850 be459540 4010b00d 3f748118 bf32bf22 c00cdc02 c015ccd4 bea410c2 3fb9603c 3eca5b13 bfeb3862\012case complex64/3x4-reversed-complex\012tol 0\012in x1 complex64 3,4 : bd6fe614 bfe8fa4f 3fc0f64e bfa6164d 3f13ea0a 3f4effdd bffe0346 bf459c5a 3ff3f099 bcc0bb5e 3fb76861 bf7af12f bfdc2314 bfc148e0 bf619fc7 3ea32246 3eb4b6ca bee408f0 bf8da10c bfbe1633 3efeba2a 3e5bba0c bec92707 bd5d5990\012arg view str reversed\012arg x2 complex 3fe0000000000000 c000000000000000\012out complex64 3,4 : 3f5a5b65 c01c811e bf1b4218 c05f0b1a 3f7f5d15 bfe488be 3ddb63e4 c0037566 4019f84c c0018177 3ff76861 c03ebc4c bf9c2314 c060a470 bec33f8e bfd7376e 3ee2033e c0747d28 40007b27 c0530b26 3f89f505 bf988012 bfbe0346 c0316716\012case complex64/3x4-reversed-real\012tol 0\012in x1 complex64 3,4 : bd6fe614 bfe8fa4f 3fc0f64e bfa6164d 3f13ea0a 3f4effdd bffe0346 bf459c5a 3ff3f099 bcc0bb5e 3fb76861 bf7af12f bfdc2314 bfc148e0 bf619fc7 3ea32246 3eb4b6ca bee408f0 bf8da10c bfbe1633 3efeba2a 3e5bba0c bec92707 bd5d5990\012arg view str reversed\012arg x2 int 3\012out complex64 3,4 : 405696d9 bee408f0 3ff25ef4 bfbe1633 405fd745 3e5bba0c 4026db1f bd5d5990 409cfc26 bcc0bb5e 408dda18 bf7af12f 3fa3dcec bfc148e0 4007980e 3ea32246 403c4068 bfe8fa4f 40903d94 bfa6164d 4064fa82 3f4effdd 3f81fcba bf459c5a\012case complex64/3x4-reversed-array\012tol 0\012in x1 complex64 3,4 : bd6fe614 bfe8fa4f 3fc0f64e bfa6164d 3f13ea0a 3f4effdd bffe0346 bf459c5a 3ff3f099 bcc0bb5e 3fb76861 bf7af12f bfdc2314 bfc148e0 bf619fc7 3ea32246 3eb4b6ca bee408f0 bf8da10c bfbe1633 3efeba2a 3e5bba0c bec92707 bd5d5990\012arg view str reversed\012in x2 complex64 3,4 : 3e82177b bee0f7d8 3ed10cc3 3f72a8a7 3faec34d bfc01ce6 3f25f0f1 be5c0396 3fc53f3f be183e1c bfce4adb bf84740b 3fb5634e bf1fcf80 3f303a77 3ff89788 3f1a25b3 be817555 bf8c16f9 bf5b06e9 bf516576 3f9de8fb 3f49c10d bfe44d96\012out complex64 3,4 : 3f1b6722 bf628064 bf32bbb6 bf0983bf 3fee71d8 bfa4a5a4 3e82badb be89acfd 405c97ec be305588 be3713d0 c000f651 be9aff18 c0089850 be459540 4010b00d 3f0b2752 c004abd2 3ed37d54 c009cce1 be75edb0 4002b475 bf9922c0 c0238de2\012case complex64/3x4-every-second-complex\012tol 0\012in x1 complex64 3,4 : bd6fe614 bfe8fa4f 3fc0f64e bfa6164d 3f13ea0a 3f4effdd bffe0346 bf459c5a 3ff3f099 bcc0bb5e 3fb76861 bf7af12f bfdc2314 bfc148e0 bf619fc7 3ea32246 3eb4b6ca bee408f0 bf8da10c bfbe1633 3efeba2a 3e5bba0c bec92707 bd5d5990\012arg view str every-second\012arg x2 complex 3fe0000000000000 c000000000000000\012out complex64 2,4 : 3ee2033e c0747d28 40007b27 c0530b26 3f89f505 bf988012 bfbe0346 c0316716 3f5a5b65 c01c811e bf1b4218 c05f0b1a 3f7f5d15 bfe488be 3ddb63e4 c0037566\012case complex64/3x4-every-second-real\012tol 0\012in x1 complex64 3,4 : bd6fe614 bfe8fa4f 3fc0f64e bfa6164d 3f13ea0a 3f4effdd bffe0346 bf459c5a 3ff3f099 bcc0bb5e 3fb76861 bf7af12f bfdc2314 bfc148e0 bf619fc7 3ea32246 3eb4b6ca bee408f0 bf8da10c bfbe1633 3efeba2a 3e5bba0c bec92707 bd5d5990\012arg view str every-second\012arg x2 int 3\012out complex64 2,4 : 403c4068 bfe8fa4f 40903d94 bfa6164d 4064fa82 3f4effdd 3f81fcba bf459c5a 405696d9 bee408f0 3ff25ef4 bfbe1633 405fd745 3e5bba0c 4026db1f bd5d5990\012case mixed/complex64+=float32\012tol 0\012in x1 complex64 3,4 : bd6fe614 bfe8fa4f 3fc0f64e bfa6164d 3f13ea0a 3f4effdd bffe0346 bf459c5a 3ff3f099 bcc0bb5e 3fb76861 bf7af12f bfdc2314 bfc148e0 bf619fc7 3ea32246 3eb4b6ca bee408f0 bf8da10c bfbe1633 3efeba2a 3e5bba0c bec92707 bd5d5990\012arg view str whole\012in x2 float32 3,4 : 3e82177b 3ed10cc3 3faec34d 3f25f0f1 3fc53f3f bfce4adb 3fb5634e 3f303a77 3f1a25b3 bf8c16f9 bf516576 3f49c10d\012out complex64 3,4 : 3e483571 bfe8fa4f 3ff5397f bfa6164d 3ff8b852 3f4effdd bfab0ace bf459c5a 405c97ec bcc0bb5e be3713d0 bf7af12f be9aff18 bfc148e0 be459540 3ea32246 3f748118 bee408f0 c00cdc02 bfbe1633 bea410c2 3e5bba0c 3eca5b13 bd5d5990\012"}
;
string_0_sysvq0asl const iaddCases_0_iad1itzg7 = {
  .bytes_0 = 8227365626727984894ull, .more_0 = (&strlit_0_I15376344520618235868_iad1itzg7)}
;
