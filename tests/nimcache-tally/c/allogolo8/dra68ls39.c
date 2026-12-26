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
typedef struct string_0_sysvq0asl string_0_sysvq0asl;
typedef struct Axis_0_dra68ls39 Axis_0_dra68ls39;
typedef struct seq_0_Iotb7mc_alg6wab0a seq_0_Iotb7mc_alg6wab0a;
typedef struct Strided_0_dra68ls39 Strided_0_dra68ls39;
typedef struct X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1 X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1;
typedef struct X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1;
typedef struct Rtti_0_sysvq0asl Rtti_0_sysvq0asl;
typedef struct X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs;
typedef struct X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1 X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1;
typedef struct Reading_0_tap0nnptj1 Reading_0_tap0nnptj1;
typedef NU8 DType_0_dtyez3dct1;

#define dtBool_0_dtyez3dct1 ((NU8)IL64(0))
#define dtInt8_0_dtyez3dct1 ((NU8)IL64(1))
#define dtInt16_0_dtyez3dct1 ((NU8)IL64(2))
#define dtInt32_0_dtyez3dct1 ((NU8)IL64(3))
#define dtInt64_0_dtyez3dct1 ((NU8)IL64(4))
#define dtUint8_0_dtyez3dct1 ((NU8)IL64(5))
#define dtUint16_0_dtyez3dct1 ((NU8)IL64(6))
#define dtUint32_0_dtyez3dct1 ((NU8)IL64(7))
#define dtUint64_0_dtyez3dct1 ((NU8)IL64(8))
#define dtFloat32_0_dtyez3dct1 ((NU8)IL64(9))
#define dtFloat64_0_dtyez3dct1 ((NU8)IL64(10))
#define dtComplex64_0_dtyez3dct1 ((NU8)IL64(11))
#define dtComplex128_0_dtyez3dct1 ((NU8)IL64(12))
typedef struct seq_0_Iotb7mc_alg6wab0a{
  NI64 len_0;
  NI64* data_0;}
seq_0_Iotb7mc_alg6wab0a;
typedef struct seq_0_Izimvvd1_ans73xenm{
  NI64 len_0;
  NF64* data_0;}
seq_0_Izimvvd1_ans73xenm;
typedef struct seq_0_Ijmiee61_con0ljxz8{
  NI64 len_0;
  NU64* data_0;}
seq_0_Ijmiee61_con0ljxz8;
typedef struct Values_0_val65rcmq1{
  DType_0_dtyez3dct1 dtype_0;
  seq_0_Iotb7mc_alg6wab0a shape_0;
  seq_0_Izimvvd1_ans73xenm f_0;
  seq_0_Iotb7mc_alg6wab0a i_0;
  seq_0_Ijmiee61_con0ljxz8 u_0;}
Values_0_val65rcmq1;
typedef struct string_0_sysvq0asl{
  NU64 bytes_0;
  LongString_0_sysvq0asl* more_0;}
string_0_sysvq0asl;
typedef struct Strided_0_dra68ls39{
  Values_0_val65rcmq1 memory_0;
  seq_0_Iotb7mc_alg6wab0a shape_0;
  seq_0_Iotb7mc_alg6wab0a strides_0;
  NI64 offset_0;
  NB8 viewed_0;
  string_0_sysvq0asl backend_0;}
Strided_0_dra68ls39;
typedef struct seq_0_Ixdx2fh1_alg6wab0a{
  NI64 len_0;
  string_0_sysvq0asl* data_0;}
seq_0_Ixdx2fh1_alg6wab0a;
typedef struct Axis_0_dra68ls39{
  string_0_sysvq0asl name_0;
  string_0_sysvq0asl one_0;
  seq_0_Ixdx2fh1_alg6wab0a labels_0;}
Axis_0_dra68ls39;
typedef NU8 Look_0_dra68ls39;

#define lkShade_0_dra68ls39 ((NU8)IL64(0))
#define lkGrey_0_dra68ls39 ((NU8)IL64(1))
#define lkColour_0_dra68ls39 ((NU8)IL64(2))
typedef struct seq_0_I99ua0k1_dra68ls39{
  NI64 len_0;
  Axis_0_dra68ls39* data_0;}
seq_0_I99ua0k1_dra68ls39;
typedef struct seq_0_Iysn62v1_con0ljxz8{
  NI64 len_0;
  seq_0_Iotb7mc_alg6wab0a* data_0;}
seq_0_Iysn62v1_con0ljxz8;
typedef struct DrawOptions_0_dra68ls39{
  NB8 header_0;
  NB8 memory_0;
  NB8 jumps_0;
  NB8 ghosts_0;
  NB8 arrows_0;
  NB8 numbers_0;
  NB8 notes_0;
  NB8 style_0;
  NI64 sel_0;
  seq_0_Iotb7mc_alg6wab0a mark_0;
  NB8 tap_0;
  seq_0_I99ua0k1_dra68ls39 axes_0;
  Look_0_dra68ls39 look_0;
  NI64 tint_0;
  NB8 tintByGrid_0;
  NF64 lo_0;
  NF64 hi_0;
  string_0_sysvq0asl legend_0;
  NI64 minTile_0;
  NI64 maxTiles_0;
  NI64 maxMemory_0;
  NI64 edge_0;
  seq_0_Iysn62v1_con0ljxz8 keep_0;}
DrawOptions_0_dra68ls39;
typedef struct seq_0_Iflf8jf1_con0ljxz8{
  NI64 len_0;
  NB8* data_0;}
seq_0_Iflf8jf1_con0ljxz8;
typedef struct Drawing_0_dra68ls39{
  string_0_sysvq0asl parts_0;
  NI64 height_0;
  seq_0_Ixdx2fh1_alg6wab0a musts_0;
  seq_0_Iflf8jf1_con0ljxz8 marked_0;
  seq_0_Iflf8jf1_con0ljxz8 markedAt_0;}
Drawing_0_dra68ls39;
typedef struct Plan_0_dra68ls39{
  NI64 g_0;
  NI64 first_0;
  NI64 cols_0;
  NI64 rows_0;
  NI64 grids_0;
  NI64 lines_0;
  seq_0_Iotb7mc_alg6wab0a cs_0;
  seq_0_Iotb7mc_alg6wab0a rs_0;
  seq_0_Iotb7mc_alg6wab0a gs_0;
  seq_0_Iotb7mc_alg6wab0a ls_0;
  NI64 perLine_0;
  NI64 t_0;
  NI64 inner_0;
  NB8 numbers_0;}
Plan_0_dra68ls39;
typedef struct seq_0_Ih8nqox1_dra68ls39{
  NI64 len_0;
  Strided_0_dra68ls39* data_0;}
seq_0_Ih8nqox1_dra68ls39;
typedef struct openArray_0_Ij9i6zj_alg6wab0a{
  NI64* a_0;
  NI64 len_0;}
openArray_0_Ij9i6zj_alg6wab0a;
typedef struct openArray_0_Ig73pnk_alg6wab0a{
  string_0_sysvq0asl* a_0;
  NI64 len_0;}
openArray_0_Ig73pnk_alg6wab0a;
typedef NU8 Backend_0_dis5o5k5u1;

#define bkCpu_0_dis5o5k5u1 ((NU8)IL64(0))
#define bkTape_0_dis5o5k5u1 ((NU8)IL64(1))
#define bkTally_0_dis5o5k5u1 ((NU8)IL64(2))
typedef struct TapeArray_0_tap0nnptj1{
  X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* place_0;}
TapeArray_0_tap0nnptj1;
typedef struct TallyArray_0_talxns6pf1{
  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* inner_0;
  NI64 asked_0;}
TallyArray_0_talxns6pf1;
typedef struct Array_Obj_0_dis5o5k5u1{
  Backend_0_dis5o5k5u1 bk_0;
  union {
    struct {
      X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* cpu_0;}
    ;
    struct {
      TapeArray_0_tap0nnptj1 tape_0;}
    ;
    struct {
      TallyArray_0_talxns6pf1 tally_0;}
    ;}
  ;}
Array_Obj_0_dis5o5k5u1;
typedef struct X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm{
  NI r_00;
  Array_Obj_0_dis5o5k5u1 d_00;}
X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm;
typedef NU8 ErrorCode_0_sysvq0asl;

#define Success_0_sysvq0asl ((NU8)IL64(0))
#define OverflowError_0_sysvq0asl ((NU8)IL64(1))
#define Failure_0_sysvq0asl ((NU8)IL64(2))
#define BugError_0_sysvq0asl ((NU8)IL64(3))
#define IndexError_0_sysvq0asl ((NU8)IL64(4))
#define RangeError_0_sysvq0asl ((NU8)IL64(5))
#define OverlapError_0_sysvq0asl ((NU8)IL64(6))
#define SyntaxError_0_sysvq0asl ((NU8)IL64(7))
#define OutOfMemError_0_sysvq0asl ((NU8)IL64(8))
#define DiskFullError_0_sysvq0asl ((NU8)IL64(9))
#define StackOverflow_0_sysvq0asl ((NU8)IL64(10))
#define IOError_0_sysvq0asl ((NU8)IL64(11))
#define ValueError_0_sysvq0asl ((NU8)IL64(12))
#define KeyError_0_sysvq0asl ((NU8)IL64(13))
#define EndOfStreamError_0_sysvq0asl ((NU8)IL64(14))
#define SkipError_0_sysvq0asl ((NU8)IL64(15))
#define FullError_0_sysvq0asl ((NU8)IL64(16))
#define EmptyError_0_sysvq0asl ((NU8)IL64(17))
#define BusyError_0_sysvq0asl ((NU8)IL64(18))
#define DeadResource_0_sysvq0asl ((NU8)IL64(19))
#define ResourceExhaustedError_0_sysvq0asl ((NU8)IL64(20))
#define DescriptorExhaustedError_0_sysvq0asl ((NU8)IL64(21))
#define PermissionDenied_0_sysvq0asl ((NU8)IL64(22))
#define RetryError_0_sysvq0asl ((NU8)IL64(23))
#define TimeoutError_0_sysvq0asl ((NU8)IL64(24))
#define InterruptedError_0_sysvq0asl ((NU8)IL64(25))
#define DeadlockError_0_sysvq0asl ((NU8)IL64(26))
#define LockedError_0_sysvq0asl ((NU8)IL64(27))
#define FormatMismatch_0_sysvq0asl ((NU8)IL64(28))
#define AlreadyConnected_0_sysvq0asl ((NU8)IL64(29))
#define AddressNotAvailable_0_sysvq0asl ((NU8)IL64(30))
#define AddressFamilyUnsupported_0_sysvq0asl ((NU8)IL64(31))
#define BadOperation_0_sysvq0asl ((NU8)IL64(32))
#define AbortedOperation_0_sysvq0asl ((NU8)IL64(33))
#define UnimplementedOperation_0_sysvq0asl ((NU8)IL64(34))
#define AlreadyInProgress_0_sysvq0asl ((NU8)IL64(35))
#define NameTooLong_0_sysvq0asl ((NU8)IL64(36))
#define NameExists_0_sysvq0asl ((NU8)IL64(37))
#define NameNotFound_0_sysvq0asl ((NU8)IL64(38))
#define ContentTooLong_0_sysvq0asl ((NU8)IL64(39))
#define BadDescriptor_0_sysvq0asl ((NU8)IL64(40))
#define BadExecutable_0_sysvq0asl ((NU8)IL64(41))
#define BadLink_0_sysvq0asl ((NU8)IL64(42))
#define BadProtocol_0_sysvq0asl ((NU8)IL64(43))
#define ProtocolError_0_sysvq0asl ((NU8)IL64(44))
#define ReadonlyProtection_0_sysvq0asl ((NU8)IL64(45))
#define SegFault_0_sysvq0asl ((NU8)IL64(46))
#define DiskCorruption_0_sysvq0asl ((NU8)IL64(47))
#define Disconnected_0_sysvq0asl ((NU8)IL64(48))
#define RefusedConnection_0_sysvq0asl ((NU8)IL64(49))
#define UnreachableHost_0_sysvq0asl ((NU8)IL64(50))
#define UnrecoverableState_0_sysvq0asl ((NU8)IL64(51))
#define AuthenticationRequired_0_sysvq0asl ((NU8)IL64(52))
#define RedirectError_0_sysvq0asl ((NU8)IL64(53))
#define Reserved1_0_sysvq0asl ((NU8)IL64(54))
#define Reserved2_0_sysvq0asl ((NU8)IL64(55))
#define Reserved3_0_sysvq0asl ((NU8)IL64(56))
#define Reserved4_0_sysvq0asl ((NU8)IL64(57))
#define Reserved5_0_sysvq0asl ((NU8)IL64(58))
#define Reserved6_0_sysvq0asl ((NU8)IL64(59))
#define Reserved7_0_sysvq0asl ((NU8)IL64(60))
#define Reserved8_0_sysvq0asl ((NU8)IL64(61))
#define Reserved9_0_sysvq0asl ((NU8)IL64(62))
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_dra68ls39{
  ErrorCode_0_sysvq0asl fld_0;
  Strided_0_dra68ls39 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_dra68ls39;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm{
  ErrorCode_0_sysvq0asl fld_0;
  Values_0_val65rcmq1 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm;
typedef struct RootObj_0_sysvq0asl{
  Rtti_0_sysvq0asl* vt_00;}
RootObj_0_sysvq0asl;
typedef struct Exception_0_sysvq0asl{
  RootObj_0_sysvq0asl Q;
  string_0_sysvq0asl msg_0;}
Exception_0_sysvq0asl;
typedef struct X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm{
  NI r_00;
  Exception_0_sysvq0asl d_00;}
X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201{
  ErrorCode_0_sysvq0asl fld_0;
  seq_0_Iotb7mc_alg6wab0a fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5{
  ErrorCode_0_sysvq0asl fld_0;
  NI64 fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5;
typedef struct X60Qt_0_IAarrayAiS64ZS1_ans73xenm{
  NI64 a[IL64(1)];}
X60Qt_0_IAarrayAiS64ZS1_ans73xenm;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_dra68ls39{
  ErrorCode_0_sysvq0asl fld_0;
  string_0_sysvq0asl fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_dra68ls39;
typedef struct LongString_0_sysvq0asl{
  NI64 fullLen_0;
  NI64 rc_0;
  NI64 capImpl_0;
  NC8 data_0[];}
LongString_0_sysvq0asl;
typedef NU8 DKind_0_dtyez3dct1;

#define dkBool_0_dtyez3dct1 ((NU8)IL64(0))
#define dkSigned_0_dtyez3dct1 ((NU8)IL64(1))
#define dkUnsigned_0_dtyez3dct1 ((NU8)IL64(2))
#define dkFloat_0_dtyez3dct1 ((NU8)IL64(3))
#define dkComplex_0_dtyez3dct1 ((NU8)IL64(4))
typedef struct Complex_0_Ilfacl51_ask5c81m5{
  NF64 re_0;
  NF64 im_0;}
Complex_0_Ilfacl51_ask5c81m5;
typedef NU8 Capability_0_connwz6a8;

#define capElementwise_0_connwz6a8 ((NU8)IL64(0))
#define capIndexed_0_connwz6a8 ((NU8)IL64(1))
#define capViews_0_connwz6a8 ((NU8)IL64(2))
#define capShaped_0_connwz6a8 ((NU8)IL64(3))
#define capReduced_0_connwz6a8 ((NU8)IL64(4))
#define capArranged_0_connwz6a8 ((NU8)IL64(5))
#define capMultiplied_0_connwz6a8 ((NU8)IL64(6))
#define capMasked_0_connwz6a8 ((NU8)IL64(7))
#define capReused_0_connwz6a8 ((NU8)IL64(8))
typedef N_NIMCALL_PTR(void,  X60Qt_0_IAiS64ZSEAnimcallZAfalseZAR17_sysvq0asl)(NI64);
typedef struct CpuArray_Obj_0_bufycwoyy1{
  X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* buf_0;
  DType_0_dtyez3dct1 dt_0;
  seq_0_Iotb7mc_alg6wab0a shape_0;
  seq_0_Iotb7mc_alg6wab0a strides_0;
  NI64 offset_0;
  NB8 readOnly_0;}
CpuArray_Obj_0_bufycwoyy1;
typedef struct X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1{
  NI r_00;
  CpuArray_Obj_0_bufycwoyy1 d_00;}
X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1;
typedef struct seq_0_Iztfini_tap0nnptj1{
  NI64 len_0;
  X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** data_0;}
seq_0_Iztfini_tap0nnptj1;
typedef struct seq_0_I59hxbx_tap0nnptj1{
  NI64 len_0;
  Reading_0_tap0nnptj1* data_0;}
seq_0_I59hxbx_tap0nnptj1;
typedef struct Place_Obj_0_tap0nnptj1{
  X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1* step_0;
  NI64 writes_0;
  NB8 locked_0;
  seq_0_Iztfini_tap0nnptj1 whole_0;
  seq_0_I59hxbx_tap0nnptj1 path_0;
  seq_0_Iotb7mc_alg6wab0a strides_0;
  NB8 stretched_0;
  NI64 seen_0;}
Place_Obj_0_tap0nnptj1;
typedef struct X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1{
  NI r_00;
  Place_Obj_0_tap0nnptj1 d_00;}
X60Qt_0_IArefSX50laceX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1;
typedef struct Rtti_0_sysvq0asl{
  NI64 dl_0;
  NU32* dy_0;
  void* mt_0[];}
Rtti_0_sysvq0asl;
typedef N_CDECL_PTR(void,  X60Qt_0_IApointerZSEAcdeclZAfalseZAR18_ariqv3zzs)(void*);
typedef struct Numbers_0_I7ro4cf1_ariqv3zzs{
  NB8* first_0;
  NI64 count_0;
  NB8 lent_0;
  X60Qt_0_IApointerZSEAcdeclZAfalseZAR18_ariqv3zzs release_0;
  void* owner_0;}
Numbers_0_I7ro4cf1_ariqv3zzs;
typedef struct Numbers_0_I3p523h_ariqv3zzs{
  NI8* first_0;
  NI64 count_0;
  NB8 lent_0;
  X60Qt_0_IApointerZSEAcdeclZAfalseZAR18_ariqv3zzs release_0;
  void* owner_0;}
Numbers_0_I3p523h_ariqv3zzs;
typedef struct Numbers_0_Iwwxxzg1_ariqv3zzs{
  NI16* first_0;
  NI64 count_0;
  NB8 lent_0;
  X60Qt_0_IApointerZSEAcdeclZAfalseZAR18_ariqv3zzs release_0;
  void* owner_0;}
Numbers_0_Iwwxxzg1_ariqv3zzs;
typedef struct Numbers_0_Ialug1c1_ariqv3zzs{
  NI32* first_0;
  NI64 count_0;
  NB8 lent_0;
  X60Qt_0_IApointerZSEAcdeclZAfalseZAR18_ariqv3zzs release_0;
  void* owner_0;}
Numbers_0_Ialug1c1_ariqv3zzs;
typedef struct Numbers_0_Iupjo531_ariqv3zzs{
  NI64* first_0;
  NI64 count_0;
  NB8 lent_0;
  X60Qt_0_IApointerZSEAcdeclZAfalseZAR18_ariqv3zzs release_0;
  void* owner_0;}
Numbers_0_Iupjo531_ariqv3zzs;
typedef struct Numbers_0_Il34eg8_ariqv3zzs{
  NU8* first_0;
  NI64 count_0;
  NB8 lent_0;
  X60Qt_0_IApointerZSEAcdeclZAfalseZAR18_ariqv3zzs release_0;
  void* owner_0;}
Numbers_0_Il34eg8_ariqv3zzs;
typedef struct Numbers_0_Ipwo682_ariqv3zzs{
  NU16* first_0;
  NI64 count_0;
  NB8 lent_0;
  X60Qt_0_IApointerZSEAcdeclZAfalseZAR18_ariqv3zzs release_0;
  void* owner_0;}
Numbers_0_Ipwo682_ariqv3zzs;
typedef struct Numbers_0_Iyonsx01_ariqv3zzs{
  NU32* first_0;
  NI64 count_0;
  NB8 lent_0;
  X60Qt_0_IApointerZSEAcdeclZAfalseZAR18_ariqv3zzs release_0;
  void* owner_0;}
Numbers_0_Iyonsx01_ariqv3zzs;
typedef struct Numbers_0_Ikiqn6s1_ariqv3zzs{
  NU64* first_0;
  NI64 count_0;
  NB8 lent_0;
  X60Qt_0_IApointerZSEAcdeclZAfalseZAR18_ariqv3zzs release_0;
  void* owner_0;}
Numbers_0_Ikiqn6s1_ariqv3zzs;
typedef struct Numbers_0_Id2xy7l_ariqv3zzs{
  NF32* first_0;
  NI64 count_0;
  NB8 lent_0;
  X60Qt_0_IApointerZSEAcdeclZAfalseZAR18_ariqv3zzs release_0;
  void* owner_0;}
Numbers_0_Id2xy7l_ariqv3zzs;
typedef struct Numbers_0_I7tianu1_ariqv3zzs{
  NF64* first_0;
  NI64 count_0;
  NB8 lent_0;
  X60Qt_0_IApointerZSEAcdeclZAfalseZAR18_ariqv3zzs release_0;
  void* owner_0;}
Numbers_0_I7tianu1_ariqv3zzs;
typedef struct Buffer_Obj_0_bufycwoyy1{
  NB8 frozen_0;
  DType_0_dtyez3dct1 dtype_0;
  union {
    struct {
      Numbers_0_I7ro4cf1_ariqv3zzs b_0;}
    ;
    struct {
      Numbers_0_I3p523h_ariqv3zzs i8_0;}
    ;
    struct {
      Numbers_0_Iwwxxzg1_ariqv3zzs i16_0;}
    ;
    struct {
      Numbers_0_Ialug1c1_ariqv3zzs i32_0;}
    ;
    struct {
      Numbers_0_Iupjo531_ariqv3zzs i64_0;}
    ;
    struct {
      Numbers_0_Il34eg8_ariqv3zzs u8_0;}
    ;
    struct {
      Numbers_0_Ipwo682_ariqv3zzs u16_0;}
    ;
    struct {
      Numbers_0_Iyonsx01_ariqv3zzs u32_0;}
    ;
    struct {
      Numbers_0_Ikiqn6s1_ariqv3zzs u64_0;}
    ;
    struct {
      Numbers_0_Id2xy7l_ariqv3zzs f32_0;}
    ;
    struct {
      Numbers_0_I7tianu1_ariqv3zzs f64_0;}
    ;
    struct {
      }
    ;}
  ;}
Buffer_Obj_0_bufycwoyy1;
typedef struct X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs{
  NI r_00;
  Buffer_Obj_0_bufycwoyy1 d_00;}
X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs;
typedef NU8 StepKind_0_tap0nnptj1;

#define skHeld_0_tap0nnptj1 ((NU8)IL64(0))
#define skUnary_0_tap0nnptj1 ((NU8)IL64(1))
#define skBinary_0_tap0nnptj1 ((NU8)IL64(2))
#define skCast_0_tap0nnptj1 ((NU8)IL64(3))
#define skCall_0_tap0nnptj1 ((NU8)IL64(4))
typedef NU8 UnaryOp_0_opsouyxpu;

#define uNegative_0_opsouyxpu ((NU8)IL64(0))
#define uAbs_0_opsouyxpu ((NU8)IL64(1))
#define uSqrt_0_opsouyxpu ((NU8)IL64(2))
#define uFloor_0_opsouyxpu ((NU8)IL64(3))
#define uCeil_0_opsouyxpu ((NU8)IL64(4))
#define uTrunc_0_opsouyxpu ((NU8)IL64(5))
#define uExp_0_opsouyxpu ((NU8)IL64(6))
#define uLog_0_opsouyxpu ((NU8)IL64(7))
#define uSin_0_opsouyxpu ((NU8)IL64(8))
#define uCos_0_opsouyxpu ((NU8)IL64(9))
#define uLogicalNot_0_opsouyxpu ((NU8)IL64(10))
#define uRound_0_opsouyxpu ((NU8)IL64(11))
#define uIsnan_0_opsouyxpu ((NU8)IL64(12))
#define uIsfinite_0_opsouyxpu ((NU8)IL64(13))
#define uIsinf_0_opsouyxpu ((NU8)IL64(14))
#define uSignbit_0_opsouyxpu ((NU8)IL64(15))
#define uSign_0_opsouyxpu ((NU8)IL64(16))
#define uTan_0_opsouyxpu ((NU8)IL64(17))
#define uAsin_0_opsouyxpu ((NU8)IL64(18))
#define uAcos_0_opsouyxpu ((NU8)IL64(19))
#define uAtan_0_opsouyxpu ((NU8)IL64(20))
#define uSinh_0_opsouyxpu ((NU8)IL64(21))
#define uCosh_0_opsouyxpu ((NU8)IL64(22))
#define uTanh_0_opsouyxpu ((NU8)IL64(23))
#define uAsinh_0_opsouyxpu ((NU8)IL64(24))
#define uAcosh_0_opsouyxpu ((NU8)IL64(25))
#define uAtanh_0_opsouyxpu ((NU8)IL64(26))
#define uExpm1_0_opsouyxpu ((NU8)IL64(27))
#define uLog1p_0_opsouyxpu ((NU8)IL64(28))
#define uLog2_0_opsouyxpu ((NU8)IL64(29))
#define uLog10_0_opsouyxpu ((NU8)IL64(30))
#define uBitwiseInvert_0_opsouyxpu ((NU8)IL64(31))
#define uPositive_0_opsouyxpu ((NU8)IL64(32))
#define uReciprocal_0_opsouyxpu ((NU8)IL64(33))
#define uConj_0_opsouyxpu ((NU8)IL64(34))
#define uReal_0_opsouyxpu ((NU8)IL64(35))
#define uImag_0_opsouyxpu ((NU8)IL64(36))
typedef NU8 BinaryOp_0_opsouyxpu;

#define bAdd_0_opsouyxpu ((NU8)IL64(0))
#define bSubtract_0_opsouyxpu ((NU8)IL64(1))
#define bMultiply_0_opsouyxpu ((NU8)IL64(2))
#define bDivide_0_opsouyxpu ((NU8)IL64(3))
#define bFloorDivide_0_opsouyxpu ((NU8)IL64(4))
#define bRemainder_0_opsouyxpu ((NU8)IL64(5))
#define bEqual_0_opsouyxpu ((NU8)IL64(6))
#define bLess_0_opsouyxpu ((NU8)IL64(7))
#define bLessEqual_0_opsouyxpu ((NU8)IL64(8))
#define bLogicalAnd_0_opsouyxpu ((NU8)IL64(9))
#define bLogicalOr_0_opsouyxpu ((NU8)IL64(10))
#define bLogicalXor_0_opsouyxpu ((NU8)IL64(11))
#define bMaximum_0_opsouyxpu ((NU8)IL64(12))
#define bMinimum_0_opsouyxpu ((NU8)IL64(13))
#define bPow_0_opsouyxpu ((NU8)IL64(14))
#define bAtan2_0_opsouyxpu ((NU8)IL64(15))
#define bHypot_0_opsouyxpu ((NU8)IL64(16))
#define bLogaddexp_0_opsouyxpu ((NU8)IL64(17))
#define bCopysign_0_opsouyxpu ((NU8)IL64(18))
#define bNextafter_0_opsouyxpu ((NU8)IL64(19))
#define bBitwiseAnd_0_opsouyxpu ((NU8)IL64(20))
#define bBitwiseOr_0_opsouyxpu ((NU8)IL64(21))
#define bBitwiseXor_0_opsouyxpu ((NU8)IL64(22))
#define bBitwiseLeftShift_0_opsouyxpu ((NU8)IL64(23))
#define bBitwiseRightShift_0_opsouyxpu ((NU8)IL64(24))
#define bComplex_0_opsouyxpu ((NU8)IL64(25))
typedef NU8 Call_0_tap0nnptj1;

#define cSelect_0_tap0nnptj1 ((NU8)IL64(0))
#define cReduce_0_tap0nnptj1 ((NU8)IL64(1))
#define cScan_0_tap0nnptj1 ((NU8)IL64(2))
#define cJoin_0_tap0nnptj1 ((NU8)IL64(3))
#define cTake_0_tap0nnptj1 ((NU8)IL64(4))
#define cSort_0_tap0nnptj1 ((NU8)IL64(5))
#define cArgsort_0_tap0nnptj1 ((NU8)IL64(6))
#define cSearch_0_tap0nnptj1 ((NU8)IL64(7))
#define cMatrixProduct_0_tap0nnptj1 ((NU8)IL64(8))
#define cReshape_0_tap0nnptj1 ((NU8)IL64(9))
#define cPermute_0_tap0nnptj1 ((NU8)IL64(10))
#define cSlice_0_tap0nnptj1 ((NU8)IL64(11))
#define cPick_0_tap0nnptj1 ((NU8)IL64(12))
#define cDiagonal_0_tap0nnptj1 ((NU8)IL64(13))
#define cBroadcast_0_tap0nnptj1 ((NU8)IL64(14))
#define cReal_0_tap0nnptj1 ((NU8)IL64(15))
#define cImag_0_tap0nnptj1 ((NU8)IL64(16))
#define cWrite_0_tap0nnptj1 ((NU8)IL64(17))
#define cWriteWhere_0_tap0nnptj1 ((NU8)IL64(18))
#define cScatter_0_tap0nnptj1 ((NU8)IL64(19))
typedef NU8 ReduceOp_0_opsouyxpu;

#define rSum_0_opsouyxpu ((NU8)IL64(0))
#define rProd_0_opsouyxpu ((NU8)IL64(1))
#define rMax_0_opsouyxpu ((NU8)IL64(2))
#define rMin_0_opsouyxpu ((NU8)IL64(3))
#define rAny_0_opsouyxpu ((NU8)IL64(4))
#define rAll_0_opsouyxpu ((NU8)IL64(5))
#define rArgmax_0_opsouyxpu ((NU8)IL64(6))
#define rArgmin_0_opsouyxpu ((NU8)IL64(7))
typedef struct seq_0_Iyggxd91_tap0nnptj1{
  NI64 len_0;
  X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1** data_0;}
seq_0_Iyggxd91_tap0nnptj1;
typedef struct Step_Obj_0_tap0nnptj1{
  StepKind_0_tap0nnptj1 kind_0;
  DType_0_dtyez3dct1 dtype_0;
  seq_0_Iotb7mc_alg6wab0a shape_0;
  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* held_0;
  UnaryOp_0_opsouyxpu unaryOp_0;
  BinaryOp_0_opsouyxpu binaryOp_0;
  Call_0_tap0nnptj1 call_0;
  seq_0_Iotb7mc_alg6wab0a ints_0;
  NB8 flag_0;
  ReduceOp_0_opsouyxpu fold_0;
  seq_0_I59hxbx_tap0nnptj1 path_0;
  seq_0_Iyggxd91_tap0nnptj1 inputs_0;
  NI64 depth_0;
  NI64 at_0;}
Step_Obj_0_tap0nnptj1;
typedef struct X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1{
  NI r_00;
  Step_Obj_0_tap0nnptj1 d_00;}
X60Qt_0_IArefSX53tepX2eX4fbjX2e0X2etap0nnptj1_tap0nnptj1;
typedef struct Reading_0_tap0nnptj1{
  Call_0_tap0nnptj1 call_0;
  seq_0_Iotb7mc_alg6wab0a ints_0;}
Reading_0_tap0nnptj1;
static inline seq_0_Iotb7mc_alg6wab0a newSeqUninit_0_I7whkjh1X60Qbody_0_dra68ls39(NI64 sizeX60Qb_8);
static inline seq_0_I99ua0k1_dra68ls39 newSeqUninit_0_I288m2dX60Qbody_0_dra68ls39(NI64 sizeX60Qb_10);
static inline seq_0_Iysn62v1_con0ljxz8 newSeqUninit_0_IsderpbX60Qbody_0_dra68ls39(NI64 sizeX60Qb_12);
static inline NI64* getQ_8_Ii9b88kX60Qbody_0_dra68ls39(seq_0_Iotb7mc_alg6wab0a* sX60Qb_42, NI64 iX60Qb_15);
seq_0_Iotb7mc_alg6wab0a newSeq_1_Ifq0odo1X60Qbody_0_dra68ls39(NI64 sizeX60Qb_16);
static inline void putQ_8_Ijgx1q61X60Qbody_0_dra68ls39(seq_0_Iotb7mc_alg6wab0a* sX60Qb_45, NI64 iX60Qb_21, NI64 elemX60Qb_5);
static inline NI64 len_3_I6oev821_dra68ls39(seq_0_I99ua0k1_dra68ls39 s_46);
static inline Axis_0_dra68ls39* getQ_8_Iug16xg1_dra68ls39(seq_0_I99ua0k1_dra68ls39* s_47, NI64 i_22);
static inline string_0_sysvq0asl* getQ_8_Io06vsh1X60Qbody_0_dra68ls39(seq_0_Ixdx2fh1_alg6wab0a* sX60Qb_49, NI64 iX60Qb_23);
static inline string_0_sysvq0asl* getQ_8_Io06vsh1_dra68ls39(seq_0_Ixdx2fh1_alg6wab0a* s_49, NI64 i_23);
static inline seq_0_Iotb7mc_alg6wab0a* getQ_8_Iiqbqix1X60Qbody_0_dra68ls39(seq_0_Iysn62v1_con0ljxz8* sX60Qb_55, NI64 iX60Qb_25);
static inline seq_0_Ixdx2fh1_alg6wab0a newSeqUninit_0_Im3cqd9X60Qbody_0_dra68ls39(NI64 sizeX60Qb_17);
static inline seq_0_Iflf8jf1_con0ljxz8 newSeqUninit_0_I5mozxi1X60Qbody_0_dra68ls39(NI64 sizeX60Qb_19);
static inline Strided_0_dra68ls39* getQ_8_IsanyccX60Qbody_0_dra68ls39(seq_0_Ih8nqox1_dra68ls39* sX60Qb_63, NI64 iX60Qb_29);
static inline NI64* getQ_11_I07krrj1X60Qbody_0_dra68ls39(openArray_0_Ij9i6zj_alg6wab0a xX60Qb_16, NI64 idxX60Qb_2);
static inline string_0_sysvq0asl* getQ_11_IggvztrX60Qbody_0_dra68ls39(openArray_0_Ig73pnk_alg6wab0a xX60Qb_17, NI64 idxX60Qb_3);
void eQdestroyQ_SX53tridedX2e0X2edra68ls39_0_dra68ls39(Strided_0_dra68ls39* dest_0);
void eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39(DrawOptions_0_dra68ls39* dest_0);
void eQwasmovedQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39(DrawOptions_0_dra68ls39* dest_0);
DrawOptions_0_dra68ls39 eQdupQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39(DrawOptions_0_dra68ls39* src_0);
void eQdestroyQ_SX44rawingX2e0X2edra68ls39_0_dra68ls39(Drawing_0_dra68ls39* dest_0);
void eQdestroyQ_SX50lanX2e0X2edra68ls39_0_dra68ls39(Plan_0_dra68ls39* dest_0);
void eQwasmovedQ_SX50lanX2e0X2edra68ls39_0_dra68ls39(Plan_0_dra68ls39* dest_0);
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_dra68ls39(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_dra68ls39* dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_dra68ls39(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm* dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_dra68ls39(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_dra68ls39(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_dra68ls39* dest_0);
extern seq_0_Iotb7mc_alg6wab0a eQdup_1_Is27omc_alg6wab0a(seq_0_Iotb7mc_alg6wab0a a_11);
static inline string_0_sysvq0asl nimStrDup(string_0_sysvq0asl s_51);
extern Backend_0_dis5o5k5u1 backend_1_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_0);
extern NB8 has_0_bachjlq201(Backend_0_dis5o5k5u1 b_1, Capability_0_connwz6a8 c_0);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm memory_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_21);
extern __thread X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* exc_0_sysvq0asl;
extern seq_0_Iotb7mc_alg6wab0a shape_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_2);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 strides_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_18);
extern void eQdestroy_1_Iez2nr5_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_7);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 offset_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_19);
extern string_0_sysvq0asl name_0_bachjlq201(Backend_0_dis5o5k5u1 b_0);
extern void eQwasmovedQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1(Values_0_val65rcmq1* dest_0);
static inline void eQwasMoved_1_Ia0kll01_alg6wab0a(seq_0_Iotb7mc_alg6wab0a* s_8);
extern X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm values_1_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_3);
extern NI64 size_0_val65rcmq1(seq_0_Iotb7mc_alg6wab0a shape_0);
extern seq_0_Iotb7mc_alg6wab0a atQ_0_Iq62prd_ans73xenm(X60Qt_0_IAarrayAiS64ZS1_ans73xenm a_18);
extern seq_0_Iotb7mc_alg6wab0a rowStrides_0_shahzjeb5(seq_0_Iotb7mc_alg6wab0a shape_0);
extern DKind_0_dtyez3dct1 kind_0_dtyez3dct1(DType_0_dtyez3dct1 d_1);
static inline NF64* getQ_8_Icpmxdm_ans73xenm(seq_0_Izimvvd1_ans73xenm* s_5, NI64 i_3);
static inline NI64* getQ_8_Ii9b88k_ans73xenm(seq_0_Iotb7mc_alg6wab0a* s_9, NI64 i_5);
static inline NU64* getQ_8_I8n4ets_con0ljxz8(seq_0_Ijmiee61_con0ljxz8* s_70, NI64 i_13);
extern Complex_0_Ilfacl51_ask5c81m5 complex_1_comvc20t91(NF64 re_0, NF64 im_0);
extern NF64 abs_0_comvc20t91(Complex_0_Ilfacl51_ask5c81m5 z_0);
static inline void nimStrWasMoved(string_0_sysvq0asl* s_48);
extern void nimStrDestroy(string_0_sysvq0asl s_49);
extern string_0_sysvq0asl dollarQ_6_Iubkifn_braz3ue8c(NI64 x_9);
extern string_0_sysvq0asl ampQ_3_sysvq0asl(string_0_sysvq0asl a_72, string_0_sysvq0asl b_22);
static inline NI64 nimCheckDiv(NI64 d_0);
extern NI64 len_4_sysvq0asl(string_0_sysvq0asl s_38);
extern NC8 getQX60Qbody_10_sysvq0asl(string_0_sysvq0asl sX60Qb_65, NI64 iX60Qb_17);
extern void setLen_1_sysvq0asl(string_0_sysvq0asl* s_64, NI64 newLen_16);
extern string_0_sysvq0asl dollarQ_7_Ix3x1fs_cpuy20tdr1(NU64 x_276);
extern NC8 getQ_10_sysvq0asl(string_0_sysvq0asl s_65, NI64 i_17);
extern string_0_sysvq0asl newStringOfCap_0_sysvq0asl(NI64 len_8);
extern void add_2_sysvq0asl(string_0_sysvq0asl* s_61, string_0_sysvq0asl part_0);
extern string_0_sysvq0asl shapeText_0_val65rcmq1(seq_0_Iotb7mc_alg6wab0a shape_2);
extern void addInt_0_sysvq0asl(string_0_sysvq0asl* s_0, NI64 x_266);
static inline NI64 len_3_I12oavy1_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_15);
static inline void eQwasMoved_1_Ibrk79b1_con0ljxz8(seq_0_Iflf8jf1_con0ljxz8* s_169);
extern seq_0_Iflf8jf1_con0ljxz8 newSeq_1_Ioabsx91_cpuy20tdr1(NI64 size_9);
static inline void putQ_8_Id8qcrh_cpuy20tdr1(seq_0_Iflf8jf1_con0ljxz8* s_34, NI64 i_121, NB8 elem_4);
static inline void putQ_8_Ijgx1q61_bufycwoyy1(seq_0_Iotb7mc_alg6wab0a* s_11, NI64 i_6, NI64 elem_2);
extern void add_1_sysvq0asl(string_0_sysvq0asl* s_60, NC8 c_15);
static inline NI64 len_3_Ixq6taz_alg6wab0a(seq_0_Ixdx2fh1_alg6wab0a s_17);
static inline openArray_0_Ij9i6zj_alg6wab0a toOpenArray_1_I0f1kd4_ans73xenm(seq_0_Iotb7mc_alg6wab0a* s_13);
static inline NI64 len_6_I1j98r6_ans73xenm(openArray_0_Ij9i6zj_alg6wab0a a_25);
static inline void add_0_I8fahwb_ask5c81m5(seq_0_Iotb7mc_alg6wab0a* s_18, NI64 elem_1);
static inline NI64 len_3_I3ob0m71_con0ljxz8(seq_0_Iysn62v1_con0ljxz8 s_65);
static inline void add_0_Ig6072n_cmdqs323n1(seq_0_Ixdx2fh1_alg6wab0a* s_1, string_0_sysvq0asl elem_1);
extern void eQdestroy_1_Ivioh0a_alg6wab0a(seq_0_Ixdx2fh1_alg6wab0a s_11);
static inline NI64 min_3_sysvq0asl(NI64 x_230, NI64 y_183);
static inline NI64 max_3_sysvq0asl(NI64 x_237, NI64 y_190);
static inline NB8* getQ_8_Ist65uy_cpuy20tdr1(seq_0_Iflf8jf1_con0ljxz8* s_33, NI64 i_120);
static inline NI64 len_3_I9hktyf_con0ljxz8(seq_0_Iflf8jf1_con0ljxz8 s_184);
extern void eQdestroy_1_I7a20g9_con0ljxz8(seq_0_Iflf8jf1_con0ljxz8 s_168);
extern NC8* readRawData_0_sysvq0asl(string_0_sysvq0asl* s_44, NI64 start_1);
static inline openArray_0_Ig73pnk_alg6wab0a toOpenArray_1_I6b60gk1_con0ljxz8(seq_0_Ixdx2fh1_alg6wab0a* s_84);
static inline NI64 len_6_Igv2wyu1_con0ljxz8(openArray_0_Ig73pnk_alg6wab0a a_73);
extern string_0_sysvq0asl name_0_dtyez3dct1(DType_0_dtyez3dct1 d_0);
static inline void eQwasMoved_1_I5vdnla_alg6wab0a(seq_0_Ixdx2fh1_alg6wab0a* s_12);
extern void dealloc_1_sysvq0asl(void* p_28);
static inline void seqFenceExit_0_sysvq0asl(NB8 fenced_0);
extern void eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1(Values_0_val65rcmq1* dest_0);
static inline NB8 seqFenceEnter_0_I3rm6rj_alg6wab0a(void);
extern NB8 sharesMemory_0_bachjlq201(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_20, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* b_9);
extern ErrorCode_0_sysvq0asl fail_0_faignbvsy1(string_0_sysvq0asl msg_0);
extern NI64 allocatedSize_0_sysvq0asl(void* p_29);
extern NB8 resize_0_Itn1ieo1_ask5c81m5(seq_0_Iotb7mc_alg6wab0a* dest_1, NI64 addedElements_1);
extern N_NOINLINE void __attribute__((noreturn)) panic_0_sysvq0asl(string_0_sysvq0asl s_81);
extern LongString_0_sysvq0asl const strlit_0_I254376287442003950_bufycwoyy1;
extern LongString_0_sysvq0asl const strlit_0_I5800680306735620323_bufycwoyy1;
extern NB8 eqQ_21_sysvq0asl(string_0_sysvq0asl a_68, string_0_sysvq0asl b_18);
extern void* alloc_1_sysvq0asl(NI64 size_32);
extern LongString_0_sysvq0asl const strlit_0_I17883998204239970631_alg6wab0a;
extern X60Qt_0_IAiS64ZSEAnimcallZAfalseZAR17_sysvq0asl oomHandler_0_sysvq0asl;
static inline NI64 memSizeInBytes_0_Iqj0wsf_alg6wab0a(NI64 size_6);
extern LongString_0_sysvq0asl const strlit_0_I12772532834582577562_ans73xenm;
extern LongString_0_sysvq0asl const strlit_0_I7548690297617547839_ans73xenm;
extern seq_0_Iysn62v1_con0ljxz8 eQdup_1_If72tui1_con0ljxz8(seq_0_Iysn62v1_con0ljxz8 a_93);
extern LongString_0_sysvq0asl const strlit_0_I6183454302388661071_sysvq0asl;
static inline NI64 recalcCap_0_sysvq0asl(NI64 oldCap_0, NI64 addedElements_0);
extern void* realloc_1_sysvq0asl(void* p_27, NI64 size_34);
LongString_0_sysvq0asl const strlit_0_I8286505208724326795_dra68ls39 = {
  .fullLen_0 = IL64(9), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "<text x=\""}
;
LongString_0_sysvq0asl const strlit_0_I2258087096005915906_dra68ls39 = {
  .fullLen_0 = IL64(9), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "\" class=\""}
;
LongString_0_sysvq0asl const strlit_0_I6531422551920124953_dra68ls39 = {
  .fullLen_0 = IL64(15), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "\" text-anchor=\""}
;
LongString_0_sysvq0asl const strlit_0_I5728741357479467259_dra68ls39 = {
  .fullLen_0 = IL64(10), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "<g class=\""}
;
LongString_0_sysvq0asl const strlit_0_I692200706187041562_dra68ls39 = {
  .fullLen_0 = IL64(10), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "><rect x=\""}
;
LongString_0_sysvq0asl const strlit_0_I7130542840215975762_dra68ls39 = {
  .fullLen_0 = IL64(9), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "\" width=\""}
;
LongString_0_sysvq0asl const strlit_0_I30479376772793439_dra68ls39 = {
  .fullLen_0 = IL64(10), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "\" height=\""}
;
LongString_0_sysvq0asl const strlit_0_I17952982912755445528_dra68ls39 = {
  .fullLen_0 = IL64(11), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " class=\"sm\""}
;
LongString_0_sysvq0asl const strlit_0_I3921712504687777972_dra68ls39 = {
  .fullLen_0 = IL64(23), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "\" text-anchor=\"middle\">"}
;
LongString_0_sysvq0asl const strlit_0_I8112794405812140026_dra68ls39 = {
  .fullLen_0 = IL64(18), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "<path class=\"axis "}
;
LongString_0_sysvq0asl const strlit_0_I9825531070888015371_dra68ls39 = {
  .fullLen_0 = IL64(18), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "<path class=\"head "}
;
LongString_0_sysvq0asl const strlit_0_I8092587443412505835_dra68ls39 = {
  .fullLen_0 = IL64(11), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "num on-dark"}
;
LongString_0_sysvq0asl const strlit_0_I3477257381795970341_dra68ls39 = {
  .fullLen_0 = IL64(12), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "num on-light"}
;
LongString_0_sysvq0asl const strlit_0_I3696326115629612195_dra68ls39 = {
  .fullLen_0 = IL64(13), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "step of axis "}
;
LongString_0_sysvq0asl const strlit_0_I14556918733753904788_dra68ls39 = {
  .fullLen_0 = IL64(8), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "memory: "}
;
LongString_0_sysvq0asl const strlit_0_I9804060632545723868_dra68ls39 = {
  .fullLen_0 = IL64(20), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "<circle class=\"jump "}
;
LongString_0_sysvq0asl const strlit_0_I17185930638417217788_dra68ls39 = {
  .fullLen_0 = IL64(9), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "\" r=\"7\"/>"}
;
LongString_0_sysvq0asl const strlit_0_I6098021035726628116_dra68ls39 = {
  .fullLen_0 = IL64(8), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "jumplab "}
;
LongString_0_sysvq0asl const strlit_0_I5360499174155271677_dra68ls39 = {
  .fullLen_0 = IL64(18), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "<path class=\"jump "}
;
LongString_0_sysvq0asl const strlit_0_I8528989394380909377_dra68ls39 = {
  .fullLen_0 = IL64(52), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "memory: a tile in dashes is one the array steps over"}
;
LongString_0_sysvq0asl const strlit_0_I5286501624013613048_dra68ls39 = {
  .fullLen_0 = IL64(14), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "memory: items "}
;
LongString_0_sysvq0asl const strlit_0_I2758615317579496807_dra68ls39 = {
  .fullLen_0 = IL64(10), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " are drawn"}
;
LongString_0_sysvq0asl const strlit_0_I7660991017256555843_dra68ls39 = {
  .fullLen_0 = IL64(8), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "strides "}
;
LongString_0_sysvq0asl const strlit_0_I9007181033407956696_dra68ls39 = {
  .fullLen_0 = IL64(17), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = ", starts at item "}
;
LongString_0_sysvq0asl const strlit_0_I7453655392030812643_dra68ls39 = {
  .fullLen_0 = IL64(19), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "<text class=\"axlab "}
;
LongString_0_sysvq0asl const strlit_0_I5667475679575432203_dra68ls39 = {
  .fullLen_0 = IL64(44), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "\" text-anchor=\"middle\" transform=\"translate("}
;
LongString_0_sysvq0asl const strlit_0_I2895125455851842620_dra68ls39 = {
  .fullLen_0 = IL64(15), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = ") rotate(-90)\">"}
;
LongString_0_sysvq0asl const strlit_0_I711766301507784251_dra68ls39 = {
  .fullLen_0 = IL64(8), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "cap line"}
;
LongString_0_sysvq0asl const strlit_0_I1609117478802348590_dra68ls39 = {
  .fullLen_0 = IL64(9), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " data-i=\""}
;
LongString_0_sysvq0asl const strlit_0_I17361668919018001410_dra68ls39 = {
  .fullLen_0 = IL64(23), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "<rect class=\"px\" fill=\""}
;
LongString_0_sysvq0asl const strlit_0_I4021187236431148688_dra68ls39 = {
  .fullLen_0 = IL64(22), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "<rect class=\"pick\" x=\""}
;
LongString_0_sysvq0asl const strlit_0_I7485467108615017228_dra68ls39 = {
  .fullLen_0 = IL64(16), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "a grid for each "}
;
LongString_0_sysvq0asl const strlit_0_I3162108737111447358_dra68ls39 = {
  .fullLen_0 = IL64(27), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = ", a line of grids for each "}
;
LongString_0_sysvq0asl const strlit_0_I3929205224170114903_dra68ls39 = {
  .fullLen_0 = IL64(23), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "a tile is a pixel: its "}
;
LongString_0_sysvq0asl const strlit_0_I864888619307769816_dra68ls39 = {
  .fullLen_0 = IL64(10), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " are mixed"}
;
LongString_0_sysvq0asl const strlit_0_I14036285033567079923_dra68ls39 = {
  .fullLen_0 = IL64(20), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = ": only the first of "}
;
LongString_0_sysvq0asl const strlit_0_I15384015437842412171_dra68ls39 = {
  .fullLen_0 = IL64(9), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " is drawn"}
;
LongString_0_sysvq0asl const strlit_0_I18388266883094391368_dra68ls39 = {
  .fullLen_0 = IL64(89), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "a tile in dashes is a ghost: it is not in memory, a stride of 0 reads its neighbour again"}
;
LongString_0_sysvq0asl const strlit_0_I5701722729803423029_dra68ls39 = {
  .fullLen_0 = IL64(1818), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = ".arr { max-width: 100%; height: auto; font-family: var(--arr-mono, ui-monospace, monospace); }\012.arr text { font-size: 11px; fill: var(--arr-ink); }\012.arr text.sm { font-size: 7.5px; }\012.arr .lab { font: 500 10.5px var(--arr-sans, system-ui, sans-serif); fill: var(--arr-muted); }\012.arr .pos { font-size: 8px; fill: var(--arr-muted); }\012.arr text.skip { font-size: 13px; fill: var(--arr-muted); }\012.arr .tile rect { stroke: var(--arr-line); stroke-width: .6; }\012.arr .idle rect { fill: none; stroke: var(--arr-faint); stroke-dasharray: 2 2.5; }\012.arr .idle text { fill: var(--arr-faint); }\012.arr .ghost rect { fill: none; stroke: var(--arr-line); stroke-dasharray: 3 2.5; }\012.arr .ghost text { fill: var(--arr-line); }\012.arr .sel rect { stroke: var(--arr-mark); stroke-width: 3.5; stroke-dasharray: none; }\012.arr .pick { fill: none; stroke: var(--arr-ink); stroke-width: 2; }\012.arr .axis, .arr .jump { fill: none; stroke-width: 1.6; stroke: var(--ax); }\012.arr .ax0 { --ax: var(--arr-ax0); --ax-text: var(--arr-ax0-text, var(--arr-ax0)); }\012.arr .ax1 { --ax: var(--arr-ax1); --ax-text: var(--arr-ax1-text, var(--arr-ax1)); }\012.arr .ax2 { --ax: var(--arr-ax2); --ax-text: var(--arr-ax2-text, var(--arr-ax2)); }\012.arr .head { fill: var(--ax); }\012.arr text.axlab, .arr text.jumplab { font: 600 10.5px var(--arr-sans, system-ui, sans-serif); fill: var(--ax-text); }\012.arr .px { stroke: none; }\012.arr .paper { fill: var(--arr-paper); }\012.arr .sign { font: 600 17px var(--arr-sans, system-ui, sans-serif); }\012.arr text.cap { font: 500 9.5px var(--arr-sans, system-ui, sans-serif); fill: var(--ax-text, var(--arr-muted)); }\012.arr text.cap.line { font-weight: 600; font-size: 10.5px; }\012.arr text.num { font-size: 9.5px; pointer-events: none; }\012.arr text.on-dark { fill: white; }\012.arr text.on-light { fill: black; }\012.arr [data-i] { cursor: pointer; }\012"}
;
LongString_0_sysvq0asl const strlit_0_I16435309534537960586_dra68ls39 = {
  .fullLen_0 = IL64(51), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " rect { fill: color-mix(in oklab, var(--arr-shade) "}
;
LongString_0_sysvq0asl const strlit_0_I1971836957496016269_dra68ls39 = {
  .fullLen_0 = IL64(24), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "%, var(--arr-paper)); }\012"}
;
LongString_0_sysvq0asl const strlit_0_I8167107891968634254_dra68ls39 = {
  .fullLen_0 = IL64(34), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " text { fill: var(--arr-paper); }\012"}
;
LongString_0_sysvq0asl const strlit_0_I11388433101869589247_dra68ls39 = {
  .fullLen_0 = IL64(98), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = ".arr.alone { --arr-paper: #ffffff; --arr-ink: #1d2126; --arr-muted: #5f6975; --arr-line: #98a1ad; "}
;
LongString_0_sysvq0asl const strlit_0_I11403714568520730389_dra68ls39 = {
  .fullLen_0 = IL64(105), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "--arr-faint: #b9c0c9; --arr-shade: #2a6fb0; --arr-mark: #e0a100; --arr-ax0: #7a3cc4; --arr-ax1: #1f6fb5; "}
;
LongString_0_sysvq0asl const strlit_0_I16666865368150462233_dra68ls39 = {
  .fullLen_0 = IL64(22), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "--arr-ax2: #1c7c46; }\012"}
;
LongString_0_sysvq0asl const strlit_0_I1871220155926155849_dra68ls39 = {
  .fullLen_0 = IL64(115), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "@media (prefers-color-scheme: dark) { .arr.alone { --arr-paper: #17191d; --arr-ink: #eceae4; --arr-muted: #a3abb6; "}
;
LongString_0_sysvq0asl const strlit_0_I7101312357862160899_dra68ls39 = {
  .fullLen_0 = IL64(106), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "--arr-line: #77808c; --arr-faint: #555d68; --arr-shade: #76b2ee; --arr-mark: #f0c030; --arr-ax0: #c09af5; "}
;
LongString_0_sysvq0asl const strlit_0_I12845664010558477178_dra68ls39 = {
  .fullLen_0 = IL64(44), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "--arr-ax1: #76b2ee; --arr-ax2: #6fcf97; } }\012"}
;
LongString_0_sysvq0asl const strlit_0_I6913261484269502951_dra68ls39 = {
  .fullLen_0 = IL64(15), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "<svg class=\"arr"}
;
LongString_0_sysvq0asl const strlit_0_I7706531293031466032_dra68ls39 = {
  .fullLen_0 = IL64(50), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "\" xmlns=\"http://www.w3.org/2000/svg\" viewBox=\"0 0 "}
;
LongString_0_sysvq0asl const strlit_0_I5042846683301899364_dra68ls39 = {
  .fullLen_0 = IL64(25), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "\" role=\"img\" aria-label=\""}
;
LongString_0_sysvq0asl const strlit_0_I12098852273233440173_dra68ls39 = {
  .fullLen_0 = IL64(35), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "</style><rect class=\"paper\" width=\""}
;
LongString_0_sysvq0asl const strlit_0_I11400589992867756741_dra68ls39 = {
  .fullLen_0 = IL64(70), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "this backend does not say how it keeps its numbers: no memory is drawn"}
;
LongString_0_sysvq0asl const strlit_0_I10100700499260186758_dra68ls39 = {
  .fullLen_0 = IL64(24), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " and the memory it reads"}
;
LongString_0_sysvq0asl const strlit_0_I5431948680588065163_dra68ls39 = {
  .fullLen_0 = IL64(18), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "An array of shape "}
;
LongString_0_sysvq0asl const strlit_0_I11830027860870768109_dra68ls39 = {
  .fullLen_0 = IL64(56), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "itemsReadBy: the second array is not a view of the first"}
;
LongString_0_sysvq0asl const strlit_0_I4457453039900930442_dra68ls39 = {
  .fullLen_0 = IL64(19), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "<rect class=\"paper\""}
;
LongString_0_sysvq0asl const strlit_0_I2760695334329661466_dra68ls39 = {
  .fullLen_0 = IL64(19), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "Arrays side by side"}
;
LongString_0_sysvq0asl const strlit_0_I78507639190496261_dra68ls39 = {
  .fullLen_0 = IL64(36), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " (^ marks the ones the array reads)\012"}
;
DrawOptions_0_dra68ls39 drawOptions_0_dra68ls39(NB8 memory_0, NB8 numbers_0, NB8 style_0, NI64 sel_0, NB8 jumps_0, NB8 ghosts_0, NB8 arrows_0, NB8 notes_0, NB8 tap_0, Look_0_dra68ls39 look_0, string_0_sysvq0asl legend_0, NI64 edge_0, NB8 header_0, seq_0_Iotb7mc_alg6wab0a mark_0){
  DrawOptions_0_dra68ls39 result_0;
  eQwasmovedQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&result_0));
  seq_0_I99ua0k1_dra68ls39 X60Qx_0 = newSeqUninit_0_I288m2dX60Qbody_0_dra68ls39(IL64(0));
  NI64 X60Qx_1;
  if  (numbers_0) {
    {
      X60Qx_1 = IL64(20);}}
  else {
    {
      X60Qx_1 = IL64(5);}}
  ;
  seq_0_Iysn62v1_con0ljxz8 X60Qx_2 = newSeqUninit_0_IsderpbX60Qbody_0_dra68ls39(IL64(0));
  seq_0_I99ua0k1_dra68ls39 X60Qtmp_0 = X60Qx_0;
  seq_0_Iysn62v1_con0ljxz8 X60Qtmp_1 = X60Qx_2;
  seq_0_Iotb7mc_alg6wab0a X60Qxc_0 = eQdup_1_Is27omc_alg6wab0a(mark_0);
  string_0_sysvq0asl X60Qxc_1 = nimStrDup(legend_0);
  result_0 = (DrawOptions_0_dra68ls39){
    .header_0 = header_0, .memory_0 = memory_0, .jumps_0 = jumps_0, .ghosts_0 = ghosts_0, .arrows_0 = arrows_0, .numbers_0 = numbers_0, .notes_0 = notes_0, .style_0 = style_0, .sel_0 = sel_0, .mark_0 = X60Qxc_0, .tap_0 = tap_0, .axes_0 = X60Qtmp_0, .look_0 = look_0, .tint_0 = IL64(-1), .tintByGrid_0 = NIM_FALSE, .lo_0 = 0.0, .hi_0 = 0.0, .legend_0 = X60Qxc_1, .minTile_0 = X60Qx_1, .maxTiles_0 = IL64(4096), .maxMemory_0 = IL64(48), .edge_0 = edge_0, .keep_0 = X60Qtmp_1}
  ;
  return result_0;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_dra68ls39 strided_0_dra68ls39(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_dra68ls39 result_1;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_dra68ls39((&result_1));
  result_1.fld_0 = IL64(0);
  Backend_0_dis5o5k5u1 X60Qx_3 = backend_1_bachjlq201(a_0);
  NB8 X60Qx_4 = has_0_bachjlq201(X60Qx_3, IL64(2));
  if  (X60Qx_4) {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm X60Qx_5 = memory_0_bachjlq201(a_0);
      if  (X60Qx_5.fld_0) {
        result_1.fld_0 = X60Qx_5.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_0 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_dra68ls39((&X60Qx_5));
        exc_0_sysvq0asl = X60QexitExc_0;
        return result_1;}
      ;
      seq_0_Iotb7mc_alg6wab0a X60Qx_6 = shape_0_bachjlq201(a_0);
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 X60Qx_7 = strides_0_bachjlq201(a_0);
      if  (X60Qx_7.fld_0) {
        result_1.fld_0 = X60Qx_7.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_1 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_dra68ls39(X60Qx_7);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_6);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_dra68ls39((&X60Qx_5));
        exc_0_sysvq0asl = X60QexitExc_1;
        return result_1;}
      ;
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslAiS64_ask5c81m5 X60Qx_8 = offset_0_bachjlq201(a_0);
      if  (X60Qx_8.fld_0) {
        result_1.fld_0 = X60Qx_8.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_2 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_dra68ls39(X60Qx_7);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_6);
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_dra68ls39((&X60Qx_5));
        exc_0_sysvq0asl = X60QexitExc_2;
        return result_1;}
      ;
      Backend_0_dis5o5k5u1 X60Qx_9 = backend_1_bachjlq201(a_0);
      string_0_sysvq0asl X60Qx_10 = name_0_bachjlq201(X60Qx_9);
      Strided_0_dra68ls39* X60Qlhs_2 = (&result_1.fld_1);
      Values_0_val65rcmq1 X60Qtmp_3 = X60Qx_5.fld_1;
      eQwasmovedQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&X60Qx_5.fld_1));
      seq_0_Iotb7mc_alg6wab0a X60Qtmp_4 = X60Qx_6;
      seq_0_Iotb7mc_alg6wab0a X60Qtmp_5 = X60Qx_7.fld_1;
      eQwasMoved_1_Ia0kll01_alg6wab0a((&X60Qx_7.fld_1));
      string_0_sysvq0asl X60Qtmp_6 = X60Qx_10;
      eQdestroyQ_SX53tridedX2e0X2edra68ls39_0_dra68ls39((&(*X60Qlhs_2)));
      (*X60Qlhs_2) = (Strided_0_dra68ls39){
        .memory_0 = X60Qtmp_3, .shape_0 = X60Qtmp_4, .strides_0 = X60Qtmp_5, .offset_0 = X60Qx_8.fld_1, .viewed_0 = NIM_TRUE, .backend_0 = X60Qtmp_6}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_dra68ls39(X60Qx_7);
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_dra68ls39((&X60Qx_5));}}
  else {
    {
      X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm v_5 = values_1_bachjlq201(a_0);
      if  (v_5.fld_0) {
        result_1.fld_0 = v_5.fld_0;
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_3 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_dra68ls39((&v_5));
        exc_0_sysvq0asl = X60QexitExc_3;
        return result_1;}
      ;
      seq_0_Iotb7mc_alg6wab0a s_15 = v_5.fld_1.shape_0;
      eQwasMoved_1_Ia0kll01_alg6wab0a((&v_5.fld_1.shape_0));
      NI64 X60Qx_11 = size_0_val65rcmq1(s_15);
      seq_0_Iotb7mc_alg6wab0a X60Qx_12 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
        .a = {
          X60Qx_11}}
      );
      seq_0_Iotb7mc_alg6wab0a* X60Qlhs_7 = (&v_5.fld_1.shape_0);
      eQdestroy_1_Iez2nr5_alg6wab0a((*X60Qlhs_7));
      (*X60Qlhs_7) = X60Qx_12;
      seq_0_Iotb7mc_alg6wab0a X60Qx_13 = rowStrides_0_shahzjeb5(s_15);
      Backend_0_dis5o5k5u1 X60Qx_14 = backend_1_bachjlq201(a_0);
      string_0_sysvq0asl X60Qx_15 = name_0_bachjlq201(X60Qx_14);
      Strided_0_dra68ls39* X60Qlhs_8 = (&result_1.fld_1);
      Values_0_val65rcmq1 X60Qtmp_9 = v_5.fld_1;
      eQwasmovedQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&v_5.fld_1));
      seq_0_Iotb7mc_alg6wab0a X60Qtmp_10 = s_15;
      seq_0_Iotb7mc_alg6wab0a X60Qtmp_11 = X60Qx_13;
      string_0_sysvq0asl X60Qtmp_12 = X60Qx_15;
      eQdestroyQ_SX53tridedX2e0X2edra68ls39_0_dra68ls39((&(*X60Qlhs_8)));
      (*X60Qlhs_8) = (Strided_0_dra68ls39){
        .memory_0 = X60Qtmp_9, .shape_0 = X60Qtmp_10, .strides_0 = X60Qtmp_11, .offset_0 = IL64(0), .viewed_0 = NIM_FALSE, .backend_0 = X60Qtmp_12}
      ;
      eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_dra68ls39((&v_5));}}
  ;
  return result_1;}
NI64 count_0_dra68ls39(Values_0_val65rcmq1* v_0){
  NI64 result_2;
  DKind_0_dtyez3dct1 X60Qx_16 = kind_0_dtyez3dct1((*v_0).dtype_0);
  switch (X60Qx_16){
    case IL64(3):
    {
      {
        {
          {
            result_2 = (*v_0).f_0.len_0;
            returnLabelX60Qh_3: ;}}}}
    break;
    case IL64(0):
    case IL64(1):
    {
      {
        {
          {
            result_2 = (*v_0).i_0.len_0;
            returnLabelX60Qh_6: ;}}}}
    break;
    case IL64(2):
    {
      {
        {
          {
            result_2 = (*v_0).u_0.len_0;
            returnLabelX60Qh_9: ;}}}}
    break;
    case IL64(4):
    {
      {
        NI64 X60Qx_17;
        {
          {
            X60Qx_17 = (*v_0).f_0.len_0;
            returnLabelX60Qh_12: ;}}
        result_2 = ((NI64)(X60Qx_17 / IL64(2)));}}
    break;}
  return result_2;}
NF64 number_0_dra68ls39(Values_0_val65rcmq1* v_1, NI64 k_0){
  NF64 result_6;
  DKind_0_dtyez3dct1 X60Qx_18 = kind_0_dtyez3dct1((*v_1).dtype_0);
  switch (X60Qx_18){
    case IL64(3):
    {
      {
        NF64* X60Qx_19 = getQ_8_Icpmxdm_ans73xenm((&(*v_1).f_0), k_0);
        result_6 = (*X60Qx_19);}}
    break;
    case IL64(0):
    case IL64(1):
    {
      {
        NI64* X60Qx_20 = getQ_8_Ii9b88k_ans73xenm((&(*v_1).i_0), k_0);
        result_6 = ((NF64)(*X60Qx_20));}}
    break;
    case IL64(2):
    {
      {
        NU64* X60Qx_21 = getQ_8_I8n4ets_con0ljxz8((&(*v_1).u_0), k_0);
        result_6 = ((NF64)(*X60Qx_21));}}
    break;
    case IL64(4):
    {
      {
        NF64* X60Qx_22 = getQ_8_Icpmxdm_ans73xenm((&(*v_1).f_0), ((NI64)(IL64(2) * k_0)));
        NF64* X60Qx_23 = getQ_8_Icpmxdm_ans73xenm((&(*v_1).f_0), ((NI64)(((NI64)(IL64(2) * k_0)) + IL64(1))));
        Complex_0_Ilfacl51_ask5c81m5 X60Qx_24 = complex_1_comvc20t91((*X60Qx_22), (*X60Qx_23));
        result_6 = abs_0_comvc20t91(X60Qx_24);}}
    break;}
  return result_6;}
NB8 isFinite_0_dra68ls39(NF64 x_0){
  NB8 result_7;
  NB8 X60Qx_25;
  if  (x_0 == x_0) {
    {
      X60Qx_25 = (((NF64)(x_0 - x_0)) == 0.0);}}
  else {
    {
      X60Qx_25 = NIM_FALSE;}}
  ;
  result_7 = X60Qx_25;
  return result_7;}
string_0_sysvq0asl digits_0_dra68ls39(NI64 n_0){
  string_0_sysvq0asl result_8;
  nimStrWasMoved((&result_8));
  result_8 = (string_0_sysvq0asl){
    .bytes_0 = 0ull, .more_0 = NIM_NIL}
  ;
  NI64 m_0 = n_0;
  if  (m_0 < ((NI64)IL64(0))) {
    {
      m_0 = ((NI64)- m_0);}}
  ;
  if  (m_0 == ((NI64)IL64(0))) {
    {
      nimStrDestroy(result_8);
      result_8 = (string_0_sysvq0asl){
        .bytes_0 = 12289ull, .more_0 = NIM_NIL}
      ;}}
  ;
  if  (((NI64)IL64(0)) < m_0) {
    while  (NIM_TRUE) {
      {
        string_0_sysvq0asl X60Qx_26 = dollarQ_6_Iubkifn_braz3ue8c(((NI64)((NI64)(m_0 % ((NI64)IL64(10))))));
        string_0_sysvq0asl X60Qlhs_13 = ampQ_3_sysvq0asl(X60Qx_26, result_8);
        nimStrDestroy(result_8);
        result_8 = X60Qlhs_13;
        m_0 = ((NI64)(m_0 / ((NI64)IL64(10))));
        nimStrDestroy(X60Qx_26);}
      if (!(((NI64)IL64(0)) < m_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  if  (n_0 < ((NI64)IL64(0))) {
    {
      string_0_sysvq0asl X60Qlhs_14 = ampQ_3_sysvq0asl((string_0_sysvq0asl){
        .bytes_0 = 11521ull, .more_0 = NIM_NIL}
      , result_8);
      nimStrDestroy(result_8);
      result_8 = X60Qlhs_14;}}
  ;
  return result_8;}
string_0_sysvq0asl floatLabel_0_dra68ls39(NF64 x_1){
  string_0_sysvq0asl result_9;
  nimStrWasMoved((&result_9));
  if  ((!(x_1 == x_1))) {
    {
      return (string_0_sysvq0asl){
        .bytes_0 = 1851878915ull, .more_0 = NIM_NIL}
      ;}}
  ;
  NB8 X60Qx_27 = isFinite_0_dra68ls39(x_1);
  if  ((!X60Qx_27)) {
    {
      string_0_sysvq0asl X60Qx_28;
      nimStrWasMoved((&X60Qx_28));
      if  (0.0 < x_1) {
        {
          X60Qx_28 = (string_0_sysvq0asl){
            .bytes_0 = 1718511875ull, .more_0 = NIM_NIL}
          ;}}
      else {
        {
          X60Qx_28 = (string_0_sysvq0asl){
            .bytes_0 = 439939050756ull, .more_0 = NIM_NIL}
          ;}}
      ;
      string_0_sysvq0asl X60Qtmp_15 = X60Qx_28;
      return X60Qtmp_15;}}
  ;
  NF64 X60Qx_29;
  if  (x_1 < 0.0) {
    {
      X60Qx_29 = ((NF64)- x_1);}}
  else {
    {
      X60Qx_29 = x_1;}}
  ;
  NF64 size_3 = X60Qx_29;
  if  (1000000000000000.0 <= size_3) {
    {
      string_0_sysvq0asl X60Qx_30;
      nimStrWasMoved((&X60Qx_30));
      if  (0.0 < x_1) {
        {
          X60Qx_30 = (string_0_sysvq0asl){
            .bytes_0 = 1734959619ull, .more_0 = NIM_NIL}
          ;}}
      else {
        {
          X60Qx_30 = (string_0_sysvq0asl){
            .bytes_0 = 444149673220ull, .more_0 = NIM_NIL}
          ;}}
      ;
      string_0_sysvq0asl X60Qtmp_16 = X60Qx_30;
      return X60Qtmp_16;}}
  ;
  NI64 X60Qx_31;
  if  (1000.0 <= size_3) {
    {
      X60Qx_31 = IL64(1);}}
  else {
    {
      if  (10.0 <= size_3) {
        {
          X60Qx_31 = IL64(10);}}
      else {
        {
          X60Qx_31 = IL64(100);}}
      ;}}
  ;
  NI64 places_0 = X60Qx_31;
  NI64 scaled_0 = ((NI64)((NF64)(((NF64)(size_3 * ((NF64)places_0))) + 0.5)));
  NI64 X60Qxc_2 = nimCheckDiv(((NI64)places_0));
  NI64 whole_0 = ((NI64)_Qlengc_sdiv64(scaled_0, ((NI64)X60Qxc_2)));
  NI64 X60Qxc_3 = nimCheckDiv(((NI64)places_0));
  NI64 rest_0 = ((NI64)_Qlengc_smod64(scaled_0, ((NI64)X60Qxc_3)));
  result_9 = digits_0_dra68ls39(whole_0);
  if  ((!(rest_0 == ((NI64)IL64(0))))) {
    {
      string_0_sysvq0asl text_0 = digits_0_dra68ls39(rest_0);
      if  ((!(places_0 == IL64(100)))) {
        goto XC2QXB4Qce_2;}
      ;
      XC2QXB4Qcz_3: ;
      if  ((!(rest_0 < ((NI64)IL64(10))))) {
        goto XC2QXB4Qce_2;}
      ;
      XC2QXB4Qct_1: ;
      {
        string_0_sysvq0asl X60Qlhs_17 = ampQ_3_sysvq0asl((string_0_sysvq0asl){
          .bytes_0 = 12289ull, .more_0 = NIM_NIL}
        , text_0);
        nimStrDestroy(text_0);
        text_0 = X60Qlhs_17;}
      XC2QXB4Qce_2: ;
      while  (NIM_TRUE) {
        NI64 X60Qx_34 = len_4_sysvq0asl(text_0);
        if  ((!(IL64(0) < X60Qx_34))) {
          {
            goto X60QL_33;}}
        ;
        {
          NI64 X60Qx_35 = len_4_sysvq0asl(text_0);
          NC8 X60Qx_36 = getQX60Qbody_10_sysvq0asl(text_0, ((NI64)(X60Qx_35 - IL64(1))));
          if  (X60Qx_36 == (NC8)'0') {
            {
              goto X60QL_32;}}
          ;}
        X60QL_33: ;
        goto XC2QXB4Qlx_4;
        X60QL_32: ;
        NI64 X60Qx_37 = len_4_sysvq0asl(text_0);
        setLen_1_sysvq0asl((&text_0), ((NI64)(X60Qx_37 - IL64(1))));}
      XC2QXB4Qlx_4: ;
      string_0_sysvq0asl X60Qx_38 = ampQ_3_sysvq0asl(result_9, (string_0_sysvq0asl){
        .bytes_0 = 11777ull, .more_0 = NIM_NIL}
      );
      string_0_sysvq0asl X60Qlhs_18 = ampQ_3_sysvq0asl(X60Qx_38, text_0);
      nimStrDestroy(result_9);
      result_9 = X60Qlhs_18;
      nimStrDestroy(X60Qx_38);
      nimStrDestroy(text_0);}}
  ;
  if  ((!(x_1 < 0.0))) {
    goto XC2QXB4Qce_7;}
  ;
  XC2QXB4Qcz_8: ;
  if  (scaled_0 == ((NI64)IL64(0))) {
    goto XC2QXB4Qce_7;}
  ;
  XC2QXB4Qct_6: ;
  {
    string_0_sysvq0asl X60Qlhs_19 = ampQ_3_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 11521ull, .more_0 = NIM_NIL}
    , result_9);
    nimStrDestroy(result_9);
    result_9 = X60Qlhs_19;}
  XC2QXB4Qce_7: ;
  return result_9;}
string_0_sysvq0asl label_0_dra68ls39(Values_0_val65rcmq1* v_2, NI64 k_1){
  string_0_sysvq0asl result_10;
  nimStrWasMoved((&result_10));
  DKind_0_dtyez3dct1 X60Qx_39 = kind_0_dtyez3dct1((*v_2).dtype_0);
  switch (X60Qx_39){
    case IL64(3):
    {
      {
        NF64* X60Qx_40 = getQ_8_Icpmxdm_ans73xenm((&(*v_2).f_0), k_1);
        result_10 = floatLabel_0_dra68ls39((*X60Qx_40));}}
    break;
    case IL64(0):
    {
      {
        string_0_sysvq0asl X60Qx_41;
        nimStrWasMoved((&X60Qx_41));
        NI64* X60Qx_42 = getQ_8_Ii9b88k_ans73xenm((&(*v_2).i_0), k_1);
        if  ((!((*X60Qx_42) == ((NI64)IL64(0))))) {
          {
            X60Qx_41 = (string_0_sysvq0asl){
              .bytes_0 = 21505ull, .more_0 = NIM_NIL}
            ;}}
        else {
          {
            X60Qx_41 = (string_0_sysvq0asl){
              .bytes_0 = 17921ull, .more_0 = NIM_NIL}
            ;}}
        ;
        result_10 = X60Qx_41;}}
    break;
    case IL64(1):
    {
      {
        NI64* X60Qx_43 = getQ_8_Ii9b88k_ans73xenm((&(*v_2).i_0), k_1);
        result_10 = dollarQ_6_Iubkifn_braz3ue8c((*X60Qx_43));}}
    break;
    case IL64(2):
    {
      {
        NU64* X60Qx_44 = getQ_8_I8n4ets_con0ljxz8((&(*v_2).u_0), k_1);
        result_10 = dollarQ_7_Ix3x1fs_cpuy20tdr1((*X60Qx_44));}}
    break;
    case IL64(4):
    {
      {
        NF64* X60Qx_45 = getQ_8_Icpmxdm_ans73xenm((&(*v_2).f_0), ((NI64)(((NI64)(IL64(2) * k_1)) + IL64(1))));
        string_0_sysvq0asl im_0 = floatLabel_0_dra68ls39((*X60Qx_45));
        NF64* X60Qx_46 = getQ_8_Icpmxdm_ans73xenm((&(*v_2).f_0), ((NI64)(IL64(2) * k_1)));
        string_0_sysvq0asl X60Qdc_1 = floatLabel_0_dra68ls39((*X60Qx_46));
        string_0_sysvq0asl X60Qx_47;
        nimStrWasMoved((&X60Qx_47));
        NC8 X60Qx_48 = getQ_10_sysvq0asl(im_0, IL64(0));
        if  (X60Qx_48 == (NC8)'-') {
          {
            X60Qx_47 = (string_0_sysvq0asl){
              .bytes_0 = 0ull, .more_0 = NIM_NIL}
            ;}}
        else {
          {
            X60Qx_47 = (string_0_sysvq0asl){
              .bytes_0 = 11009ull, .more_0 = NIM_NIL}
            ;}}
        ;
        string_0_sysvq0asl X60Qdc_2 = X60Qx_47;
        NI64 X60Qx_49 = len_4_sysvq0asl(X60Qdc_1);
        NI64 X60Qx_50 = len_4_sysvq0asl(X60Qdc_2);
        NI64 X60Qx_51 = len_4_sysvq0asl(im_0);
        string_0_sysvq0asl X60Qdc_3 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qx_49 + X60Qx_50)) + X60Qx_51)));
        add_2_sysvq0asl((&X60Qdc_3), X60Qdc_1);
        add_2_sysvq0asl((&X60Qdc_3), X60Qdc_2);
        add_2_sysvq0asl((&X60Qdc_3), im_0);
        result_10 = ampQ_3_sysvq0asl(X60Qdc_3, (string_0_sysvq0asl){
          .bytes_0 = 27137ull, .more_0 = NIM_NIL}
        );
        nimStrDestroy(X60Qdc_3);
        nimStrDestroy(X60Qdc_2);
        nimStrDestroy(X60Qdc_1);
        nimStrDestroy(im_0);}}
    break;}
  return result_10;}
void range_0_dra68ls39(Strided_0_dra68ls39* s_0, DrawOptions_0_dra68ls39* o_0, NF64* lo_0, NF64* hi_0){
  (*lo_0) = (*o_0).lo_0;
  (*hi_0) = (*o_0).hi_0;
  if  ((*lo_0) < (*hi_0)) {
    {
      return;}}
  ;
  (*lo_0) = 0.0;
  (*hi_0) = 0.0;
  NI64 X60Qx_52 = count_0_dra68ls39((&(*s_0).memory_0));
  {
    NI64 X60Qlf_0 = IL64(0);
    NI64 X60Qii_0 = X60Qlf_0;
    if  (X60Qii_0 < X60Qx_52) {
      while  (NIM_TRUE) {
        {
          {
            NF64 X60Qii_2 = number_0_dra68ls39((&(*s_0).memory_0), X60Qii_0);
            NB8 X60Qii_3 = isFinite_0_dra68ls39(X60Qii_2);
            if  (X60Qii_3) {
              {
                if  (X60Qii_2 < (*lo_0)) {
                  {
                    (*lo_0) = X60Qii_2;}}
                ;
                if  ((*hi_0) < X60Qii_2) {
                  {
                    (*hi_0) = X60Qii_2;}}
                ;}}
            ;}
          X60Qii_0 = ((NI64)(X60Qii_0 + IL64(1)));}
        if (!(X60Qii_0 < X60Qx_52)) break;}}
    ;
    X60Qii_1: ;}
  XC2QXB4Qlx_1: ;
  if  ((*hi_0) <= (*lo_0)) {
    {
      (*hi_0) = ((NF64)((*lo_0) + 1.0));}}
  ;}
NI64 level_0_dra68ls39(NF64 x_2, NF64 lo_1, NF64 hi_1){
  NI64 result_12;
  result_12 = IL64(0);
  NB8 X60Qx_54;
  {
    {
      if  (x_2 == x_2) {
        {
          X60Qx_54 = (((NF64)(x_2 - x_2)) == 0.0);}}
      else {
        {
          X60Qx_54 = NIM_FALSE;}}
      ;
      returnLabelX60Qh_16: ;}}
  if  (X60Qx_54) {
    {
      NF64 share_0 = ((NF64)(((NF64)(((NF64)(x_2 - lo_1)) * ((NF64)((NI64)(((NI64)IL64(12)) - IL64(1)))))) / ((NF64)(hi_1 - lo_1))));
      if  (((NF64)((NI64)(((NI64)IL64(12)) - IL64(1)))) <= share_0) {
        {
          result_12 = ((NI64)(((NI64)IL64(12)) - IL64(1)));}}
      else {
        {
          if  (0.0 < share_0) {
            {
              result_12 = ((NI64)share_0);}}
          ;}}
      ;}}
  ;
  return result_12;}
string_0_sysvq0asl tupleText_0_dra68ls39(seq_0_Iotb7mc_alg6wab0a s_1){
  string_0_sysvq0asl result_13;
  nimStrWasMoved((&result_13));
  result_13 = shapeText_0_val65rcmq1(s_1);
  NI64 X60Qx_55;
  {
    {
      X60Qx_55 = s_1.len_0;
      returnLabelX60Qh_19: ;}}
  if  (X60Qx_55 == IL64(1)) {
    {
      NI64* X60Qx_56;
      {
        {
          X60Qx_56 = (&(*(&s_1)).data_0[IL64(0)]);
          returnLabelX60Qh_23: ;}}
      string_0_sysvq0asl X60Qx_57;
      {
        NI64 xX60Qh_24 = (*X60Qx_56);
        {
          nimStrWasMoved((&X60Qx_57));
          X60Qx_57 = (string_0_sysvq0asl){
            .bytes_0 = 0ull, .more_0 = NIM_NIL}
          ;
          addInt_0_sysvq0asl((&X60Qx_57), xX60Qh_24);
          returnLabelX60Qh_26: ;}}
      string_0_sysvq0asl X60Qx_58 = ampQ_3_sysvq0asl((string_0_sysvq0asl){
        .bytes_0 = 10241ull, .more_0 = NIM_NIL}
      , X60Qx_57);
      nimStrDestroy(result_13);
      result_13 = ampQ_3_sysvq0asl(X60Qx_58, (string_0_sysvq0asl){
        .bytes_0 = 2698242ull, .more_0 = NIM_NIL}
      );
      nimStrDestroy(X60Qx_58);
      nimStrDestroy(X60Qx_57);}}
  ;
  return result_13;}
NI64 position_0_dra68ls39(Strided_0_dra68ls39* s_2, seq_0_Iotb7mc_alg6wab0a index_0){
  NI64 result_14;
  result_14 = (*s_2).offset_0;
  NI64 X60Qx_59 = len_3_I12oavy1_alg6wab0a(index_0);
  {
    NI64 X60Qlf_2 = IL64(0);
    NI64 X60Qii_4 = X60Qlf_2;
    if  (X60Qii_4 < X60Qx_59) {
      while  (NIM_TRUE) {
        {
          {
            NI64* X60Qii_6 = getQ_8_Ii9b88kX60Qbody_0_dra68ls39((&index_0), X60Qii_4);
            NI64* X60Qii_7 = getQ_8_Ii9b88k_ans73xenm((&(*s_2).strides_0), X60Qii_4);
            result_14 = ((NI64)(result_14 + ((NI64)((*X60Qii_6) * (*X60Qii_7)))));}
          X60Qii_4 = ((NI64)(X60Qii_4 + IL64(1)));}
        if (!(X60Qii_4 < X60Qx_59)) break;}}
    ;
    X60Qii_5: ;}
  XC2QXB4Qlx_1: ;
  return result_14;}
seq_0_Iflf8jf1_con0ljxz8 reads_0_dra68ls39(Strided_0_dra68ls39* s_3){
  seq_0_Iflf8jf1_con0ljxz8 result_15;
  eQwasMoved_1_Ibrk79b1_con0ljxz8((&result_15));
  NI64 n_5 = count_0_dra68ls39((&(*s_3).memory_0));
  result_15 = newSeq_1_Ioabsx91_cpuy20tdr1(n_5);
  NI64 total_0 = size_0_val65rcmq1((*s_3).shape_0);
  NI64 X60Qx_62 = len_3_I12oavy1_alg6wab0a((*s_3).shape_0);
  seq_0_Iotb7mc_alg6wab0a index_1 = newSeq_1_Ifq0odo1X60Qbody_0_dra68ls39(X60Qx_62);
  {
    NI64 X60Qlf_4 = IL64(0);
    NI64 X60Qii_8 = X60Qlf_4;
    if  (X60Qii_8 < total_0) {
      while  (NIM_TRUE) {
        {
          {
            NI64 X60Qii_10 = position_0_dra68ls39((&(*s_3)), index_1);
            if  ((!(IL64(0) <= X60Qii_10))) {
              goto X60Qii_13;}
            ;
            X60Qii_11: ;
            if  ((!(X60Qii_10 < n_5))) {
              goto X60Qii_13;}
            ;
            X60Qii_12: ;
            {
              putQ_8_Id8qcrh_cpuy20tdr1((&result_15), X60Qii_10, NIM_TRUE);}
            X60Qii_13: ;
            NI64 X60Qii_14 = len_3_I12oavy1_alg6wab0a((*s_3).shape_0);
            NI64 X60Qii_15 = ((NI64)(X60Qii_14 - IL64(1)));
            if  (IL64(0) <= X60Qii_15) {
              while  (NIM_TRUE) {
                {
                  NI64* X60Qii_16 = getQ_8_Ii9b88k_ans73xenm((&index_1), X60Qii_15);
                  putQ_8_Ijgx1q61_bufycwoyy1((&index_1), X60Qii_15, ((NI64)((*X60Qii_16) + IL64(1))));
                  NI64* X60Qii_17 = getQ_8_Ii9b88k_ans73xenm((&index_1), X60Qii_15);
                  NI64* X60Qii_18 = getQ_8_Ii9b88kX60Qbody_0_dra68ls39((&(*s_3).shape_0), X60Qii_15);
                  if  ((*X60Qii_17) < (*X60Qii_18)) {
                    {
                      goto X60Qii_19;}}
                  ;
                  putQ_8_Ijgx1q61_bufycwoyy1((&index_1), X60Qii_15, IL64(0));
                  X60Qii_15 = ((NI64)(X60Qii_15 - IL64(1)));}
                if (!(IL64(0) <= X60Qii_15)) break;}}
            ;
            X60Qii_19: ;}
          X60Qii_8 = ((NI64)(X60Qii_8 + IL64(1)));}
        if (!(X60Qii_8 < total_0)) break;}}
    ;
    X60Qii_9: ;}
  XC2QXB4Qlx_1: ;
  eQdestroy_1_Iez2nr5_alg6wab0a(index_1);
  return result_15;}
void text_0_dra68ls39(Drawing_0_dra68ls39* d_0, NI64 x_3, NI64 y_0, string_0_sysvq0asl s_4, string_0_sysvq0asl class_0, string_0_sysvq0asl anchor_0){
  string_0_sysvq0asl X60Qdc_4 = dollarQ_6_Iubkifn_braz3ue8c(x_3);
  string_0_sysvq0asl X60Qdc_5 = dollarQ_6_Iubkifn_braz3ue8c(y_0);
  NI64 X60Qx_67 = len_4_sysvq0asl(X60Qdc_4);
  NI64 X60Qx_68 = len_4_sysvq0asl(X60Qdc_5);
  NI64 X60Qx_69 = len_4_sysvq0asl(class_0);
  NI64 X60Qx_70 = len_4_sysvq0asl(anchor_0);
  NI64 X60Qx_71 = len_4_sysvq0asl(s_4);
  string_0_sysvq0asl X60Qdc_6 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(((NI64)(((NI64)(((NI64)(X60Qx_67 + X60Qx_68)) + X60Qx_69)) + X60Qx_70)) + X60Qx_71)) + IL64(47))));
  add_2_sysvq0asl((&X60Qdc_6), (string_0_sysvq0asl){
    .bytes_0 = 8656046544253107454ull, .more_0 = (&strlit_0_I8286505208724326795_dra68ls39)}
  );
  add_2_sysvq0asl((&X60Qdc_6), X60Qdc_4);
  add_2_sysvq0asl((&X60Qdc_6), (string_0_sysvq0asl){
    .bytes_0 = 37647420498437ull, .more_0 = NIM_NIL}
  );
  add_2_sysvq0asl((&X60Qdc_6), X60Qdc_5);
  add_2_sysvq0asl((&X60Qdc_6), (string_0_sysvq0asl){
    .bytes_0 = 8319100054830850814ull, .more_0 = (&strlit_0_I2258087096005915906_dra68ls39)}
  );
  add_2_sysvq0asl((&X60Qdc_6), class_0);
  add_2_sysvq0asl((&X60Qdc_6), (string_0_sysvq0asl){
    .bytes_0 = 3275375206140486398ull, .more_0 = (&strlit_0_I6531422551920124953_dra68ls39)}
  );
  add_2_sysvq0asl((&X60Qdc_6), anchor_0);
  add_2_sysvq0asl((&X60Qdc_6), (string_0_sysvq0asl){
    .bytes_0 = 4071938ull, .more_0 = NIM_NIL}
  );
  add_2_sysvq0asl((&X60Qdc_6), s_4);
  add_2_sysvq0asl((&X60Qdc_6), (string_0_sysvq0asl){
    .bytes_0 = 4500354304786250759ull, .more_0 = NIM_NIL}
  );
  add_2_sysvq0asl((&(*d_0).parts_0), X60Qdc_6);
  nimStrDestroy(X60Qdc_6);
  nimStrDestroy(X60Qdc_5);
  nimStrDestroy(X60Qdc_4);}
void tile_0_dra68ls39(Drawing_0_dra68ls39* d_1, NI64 x_4, NI64 y_1, NI64 side_0, string_0_sysvq0asl label_0, string_0_sysvq0asl class_1, string_0_sysvq0asl attrs_0){
  string_0_sysvq0asl X60Qdc_7 = dollarQ_6_Iubkifn_braz3ue8c(x_4);
  string_0_sysvq0asl X60Qdc_8 = dollarQ_6_Iubkifn_braz3ue8c(y_1);
  string_0_sysvq0asl X60Qdc_9 = dollarQ_6_Iubkifn_braz3ue8c(side_0);
  string_0_sysvq0asl X60Qdc_10 = dollarQ_6_Iubkifn_braz3ue8c(side_0);
  NI64 X60Qx_72 = len_4_sysvq0asl(class_1);
  NI64 X60Qx_73 = len_4_sysvq0asl(attrs_0);
  NI64 X60Qx_74 = len_4_sysvq0asl(X60Qdc_7);
  NI64 X60Qx_75 = len_4_sysvq0asl(X60Qdc_8);
  NI64 X60Qx_76 = len_4_sysvq0asl(X60Qdc_9);
  NI64 X60Qx_77 = len_4_sysvq0asl(X60Qdc_10);
  string_0_sysvq0asl X60Qdc_11 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(((NI64)(((NI64)(((NI64)(((NI64)(X60Qx_72 + X60Qx_73)) + X60Qx_74)) + X60Qx_75)) + X60Qx_76)) + X60Qx_77)) + IL64(48))));
  add_2_sysvq0asl((&X60Qdc_11), (string_0_sysvq0asl){
    .bytes_0 = 8314045560103845118ull, .more_0 = (&strlit_0_I5728741357479467259_dra68ls39)}
  );
  add_2_sysvq0asl((&X60Qdc_11), class_1);
  add_2_sysvq0asl((&X60Qdc_11), (string_0_sysvq0asl){
    .bytes_0 = 8705ull, .more_0 = NIM_NIL}
  );
  add_2_sysvq0asl((&X60Qdc_11), attrs_0);
  add_2_sysvq0asl((&X60Qdc_11), (string_0_sysvq0asl){
    .bytes_0 = 2338603393871527678ull, .more_0 = (&strlit_0_I692200706187041562_dra68ls39)}
  );
  add_2_sysvq0asl((&X60Qdc_11), X60Qdc_7);
  add_2_sysvq0asl((&X60Qdc_11), (string_0_sysvq0asl){
    .bytes_0 = 37647420498437ull, .more_0 = NIM_NIL}
  );
  add_2_sysvq0asl((&X60Qdc_11), X60Qdc_8);
  add_2_sysvq0asl((&X60Qdc_11), (string_0_sysvq0asl){
    .bytes_0 = 7526751281375879934ull, .more_0 = (&strlit_0_I7130542840215975762_dra68ls39)}
  );
  add_2_sysvq0asl((&X60Qdc_11), X60Qdc_9);
  add_2_sysvq0asl((&X60Qdc_11), (string_0_sysvq0asl){
    .bytes_0 = 7523097586805252862ull, .more_0 = (&strlit_0_I30479376772793439_dra68ls39)}
  );
  add_2_sysvq0asl((&X60Qdc_11), X60Qdc_10);
  add_2_sysvq0asl((&X60Qdc_11), (string_0_sysvq0asl){
    .bytes_0 = 1043276291ull, .more_0 = NIM_NIL}
  );
  add_2_sysvq0asl((&(*d_1).parts_0), X60Qdc_11);
  NI64 X60Qx_78 = len_4_sysvq0asl(label_0);
  if  (IL64(0) < X60Qx_78) {
    {
      string_0_sysvq0asl shown_0 = nimStrDup(label_0);
      string_0_sysvq0asl small_0 = (string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      ;
      NI64 X60Qx_79 = len_4_sysvq0asl(label_0);
      if  (IL64(3) < X60Qx_79) {
        {
          small_0 = (string_0_sysvq0asl){
            .bytes_0 = 4428009720902787326ull, .more_0 = (&strlit_0_I17952982912755445528_dra68ls39)}
          ;
          NI64 X60Qx_80 = len_4_sysvq0asl(label_0);
          if  (IL64(5) < X60Qx_80) {
            {
              nimStrDestroy(shown_0);
              shown_0 = (string_0_sysvq0asl){
                .bytes_0 = 0ull, .more_0 = NIM_NIL}
              ;
              {
                NI64 X60Qlf_6 = IL64(0);
                NI64 X60Qlf_7 = IL64(4);
                NI64 X60Qii_20 = X60Qlf_6;
                if  (X60Qii_20 < X60Qlf_7) {
                  while  (NIM_TRUE) {
                    {
                      {
                        NC8 X60Qii_22 = getQX60Qbody_10_sysvq0asl(label_0, X60Qii_20);
                        add_1_sysvq0asl((&shown_0), X60Qii_22);}
                      X60Qii_20 = ((NI64)(X60Qii_20 + IL64(1)));}
                    if (!(X60Qii_20 < X60Qlf_7)) break;}}
                ;
                X60Qii_21: ;}
              XC2QXB4Qlx_1: ;
              add_2_sysvq0asl((&shown_0), (string_0_sysvq0asl){
                .bytes_0 = 2793464323ull, .more_0 = NIM_NIL}
              );}}
          ;}}
      ;
      string_0_sysvq0asl X60Qdc_12 = dollarQ_6_Iubkifn_braz3ue8c(((NI64)(x_4 + ((NI64)(side_0 / IL64(2))))));
      string_0_sysvq0asl X60Qdc_13 = dollarQ_6_Iubkifn_braz3ue8c(((NI64)(((NI64)(y_1 + ((NI64)(side_0 / IL64(2))))) + IL64(4))));
      NI64 X60Qx_82 = len_4_sysvq0asl(small_0);
      NI64 X60Qx_83 = len_4_sysvq0asl(X60Qdc_12);
      NI64 X60Qx_84 = len_4_sysvq0asl(X60Qdc_13);
      NI64 X60Qx_85 = len_4_sysvq0asl(shown_0);
      string_0_sysvq0asl X60Qdc_14 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(((NI64)(((NI64)(X60Qx_82 + X60Qx_83)) + X60Qx_84)) + X60Qx_85)) + IL64(44))));
      add_2_sysvq0asl((&X60Qdc_14), (string_0_sysvq0asl){
        .bytes_0 = 128060447013893ull, .more_0 = NIM_NIL}
      );
      add_2_sysvq0asl((&X60Qdc_14), small_0);
      add_2_sysvq0asl((&X60Qdc_14), (string_0_sysvq0asl){
        .bytes_0 = 147060170756ull, .more_0 = NIM_NIL}
      );
      add_2_sysvq0asl((&X60Qdc_14), X60Qdc_12);
      add_2_sysvq0asl((&X60Qdc_14), (string_0_sysvq0asl){
        .bytes_0 = 37647420498437ull, .more_0 = NIM_NIL}
      );
      add_2_sysvq0asl((&X60Qdc_14), X60Qdc_13);
      add_2_sysvq0asl((&X60Qdc_14), (string_0_sysvq0asl){
        .bytes_0 = 3275375206140486398ull, .more_0 = (&strlit_0_I3921712504687777972_dra68ls39)}
      );
      add_2_sysvq0asl((&X60Qdc_14), shown_0);
      add_2_sysvq0asl((&X60Qdc_14), (string_0_sysvq0asl){
        .bytes_0 = 4500354304786250759ull, .more_0 = NIM_NIL}
      );
      add_2_sysvq0asl((&(*d_1).parts_0), X60Qdc_14);
      nimStrDestroy(X60Qdc_14);
      nimStrDestroy(X60Qdc_13);
      nimStrDestroy(X60Qdc_12);
      nimStrDestroy(small_0);
      nimStrDestroy(shown_0);}}
  ;
  add_2_sysvq0asl((&(*d_1).parts_0), (string_0_sysvq0asl){
    .bytes_0 = 268019121156ull, .more_0 = NIM_NIL}
  );
  nimStrDestroy(X60Qdc_11);
  nimStrDestroy(X60Qdc_10);
  nimStrDestroy(X60Qdc_9);
  nimStrDestroy(X60Qdc_8);
  nimStrDestroy(X60Qdc_7);}
void arrow_0_dra68ls39(Drawing_0_dra68ls39* d_2, NI64 x1_0, NI64 y1_0, NI64 x2_0, NI64 y2_0, string_0_sysvq0asl class_2){
  string_0_sysvq0asl X60Qdc_15 = dollarQ_6_Iubkifn_braz3ue8c(x1_0);
  string_0_sysvq0asl X60Qdc_16 = dollarQ_6_Iubkifn_braz3ue8c(y1_0);
  string_0_sysvq0asl X60Qdc_17 = dollarQ_6_Iubkifn_braz3ue8c(x2_0);
  string_0_sysvq0asl X60Qdc_18 = dollarQ_6_Iubkifn_braz3ue8c(y2_0);
  NI64 X60Qx_86 = len_4_sysvq0asl(class_2);
  NI64 X60Qx_87 = len_4_sysvq0asl(X60Qdc_15);
  NI64 X60Qx_88 = len_4_sysvq0asl(X60Qdc_16);
  NI64 X60Qx_89 = len_4_sysvq0asl(X60Qdc_17);
  NI64 X60Qx_90 = len_4_sysvq0asl(X60Qdc_18);
  string_0_sysvq0asl X60Qdc_19 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(((NI64)(((NI64)(((NI64)(X60Qx_86 + X60Qx_87)) + X60Qx_88)) + X60Qx_89)) + X60Qx_90)) + IL64(31))));
  add_2_sysvq0asl((&X60Qdc_19), (string_0_sysvq0asl){
    .bytes_0 = 7142823858069847294ull, .more_0 = (&strlit_0_I8112794405812140026_dra68ls39)}
  );
  add_2_sysvq0asl((&X60Qdc_19), class_2);
  add_2_sysvq0asl((&X60Qdc_19), (string_0_sysvq0asl){
    .bytes_0 = 21711220274897414ull, .more_0 = NIM_NIL}
  );
  add_2_sysvq0asl((&X60Qdc_19), X60Qdc_15);
  add_2_sysvq0asl((&X60Qdc_19), (string_0_sysvq0asl){
    .bytes_0 = 8193ull, .more_0 = NIM_NIL}
  );
  add_2_sysvq0asl((&X60Qdc_19), X60Qdc_16);
  add_2_sysvq0asl((&X60Qdc_19), (string_0_sysvq0asl){
    .bytes_0 = 4988930ull, .more_0 = NIM_NIL}
  );
  add_2_sysvq0asl((&X60Qdc_19), X60Qdc_17);
  add_2_sysvq0asl((&X60Qdc_19), (string_0_sysvq0asl){
    .bytes_0 = 8193ull, .more_0 = NIM_NIL}
  );
  add_2_sysvq0asl((&X60Qdc_19), X60Qdc_18);
  add_2_sysvq0asl((&X60Qdc_19), (string_0_sysvq0asl){
    .bytes_0 = 1043276291ull, .more_0 = NIM_NIL}
  );
  add_2_sysvq0asl((&(*d_2).parts_0), X60Qdc_19);
  if  (x1_0 == x2_0) {
    {
      string_0_sysvq0asl X60Qdc_20 = dollarQ_6_Iubkifn_braz3ue8c(((NI64)(x2_0 - IL64(3))));
      string_0_sysvq0asl X60Qdc_21 = dollarQ_6_Iubkifn_braz3ue8c(((NI64)(y2_0 - IL64(5))));
      string_0_sysvq0asl X60Qdc_22 = dollarQ_6_Iubkifn_braz3ue8c(x2_0);
      string_0_sysvq0asl X60Qdc_23 = dollarQ_6_Iubkifn_braz3ue8c(y2_0);
      string_0_sysvq0asl X60Qdc_24 = dollarQ_6_Iubkifn_braz3ue8c(((NI64)(x2_0 + IL64(3))));
      string_0_sysvq0asl X60Qdc_25 = dollarQ_6_Iubkifn_braz3ue8c(((NI64)(y2_0 - IL64(5))));
      NI64 X60Qx_91 = len_4_sysvq0asl(class_2);
      NI64 X60Qx_92 = len_4_sysvq0asl(X60Qdc_20);
      NI64 X60Qx_93 = len_4_sysvq0asl(X60Qdc_21);
      NI64 X60Qx_94 = len_4_sysvq0asl(X60Qdc_22);
      NI64 X60Qx_95 = len_4_sysvq0asl(X60Qdc_23);
      NI64 X60Qx_96 = len_4_sysvq0asl(X60Qdc_24);
      NI64 X60Qx_97 = len_4_sysvq0asl(X60Qdc_25);
      string_0_sysvq0asl X60Qdc_26 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(((NI64)(((NI64)(((NI64)(((NI64)(((NI64)(X60Qx_91 + X60Qx_92)) + X60Qx_93)) + X60Qx_94)) + X60Qx_95)) + X60Qx_96)) + X60Qx_97)) + IL64(36))));
      add_2_sysvq0asl((&X60Qdc_26), (string_0_sysvq0asl){
        .bytes_0 = 7142823858069847294ull, .more_0 = (&strlit_0_I9825531070888015371_dra68ls39)}
      );
      add_2_sysvq0asl((&X60Qdc_26), class_2);
      add_2_sysvq0asl((&X60Qdc_26), (string_0_sysvq0asl){
        .bytes_0 = 21711220274897414ull, .more_0 = NIM_NIL}
      );
      add_2_sysvq0asl((&X60Qdc_26), X60Qdc_20);
      add_2_sysvq0asl((&X60Qdc_26), (string_0_sysvq0asl){
        .bytes_0 = 8193ull, .more_0 = NIM_NIL}
      );
      add_2_sysvq0asl((&X60Qdc_26), X60Qdc_21);
      add_2_sysvq0asl((&X60Qdc_26), (string_0_sysvq0asl){
        .bytes_0 = 4988930ull, .more_0 = NIM_NIL}
      );
      add_2_sysvq0asl((&X60Qdc_26), X60Qdc_22);
      add_2_sysvq0asl((&X60Qdc_26), (string_0_sysvq0asl){
        .bytes_0 = 8193ull, .more_0 = NIM_NIL}
      );
      add_2_sysvq0asl((&X60Qdc_26), X60Qdc_23);
      add_2_sysvq0asl((&X60Qdc_26), (string_0_sysvq0asl){
        .bytes_0 = 4988930ull, .more_0 = NIM_NIL}
      );
      add_2_sysvq0asl((&X60Qdc_26), X60Qdc_24);
      add_2_sysvq0asl((&X60Qdc_26), (string_0_sysvq0asl){
        .bytes_0 = 8193ull, .more_0 = NIM_NIL}
      );
      add_2_sysvq0asl((&X60Qdc_26), X60Qdc_25);
      add_2_sysvq0asl((&X60Qdc_26), (string_0_sysvq0asl){
        .bytes_0 = 68372160716805ull, .more_0 = NIM_NIL}
      );
      add_2_sysvq0asl((&(*d_2).parts_0), X60Qdc_26);
      nimStrDestroy(X60Qdc_26);
      nimStrDestroy(X60Qdc_25);
      nimStrDestroy(X60Qdc_24);
      nimStrDestroy(X60Qdc_23);
      nimStrDestroy(X60Qdc_22);
      nimStrDestroy(X60Qdc_21);
      nimStrDestroy(X60Qdc_20);}}
  else {
    {
      string_0_sysvq0asl X60Qdc_27 = dollarQ_6_Iubkifn_braz3ue8c(((NI64)(x2_0 - IL64(5))));
      string_0_sysvq0asl X60Qdc_28 = dollarQ_6_Iubkifn_braz3ue8c(((NI64)(y2_0 - IL64(3))));
      string_0_sysvq0asl X60Qdc_29 = dollarQ_6_Iubkifn_braz3ue8c(x2_0);
      string_0_sysvq0asl X60Qdc_30 = dollarQ_6_Iubkifn_braz3ue8c(y2_0);
      string_0_sysvq0asl X60Qdc_31 = dollarQ_6_Iubkifn_braz3ue8c(((NI64)(x2_0 - IL64(5))));
      string_0_sysvq0asl X60Qdc_32 = dollarQ_6_Iubkifn_braz3ue8c(((NI64)(y2_0 + IL64(3))));
      NI64 X60Qx_98 = len_4_sysvq0asl(class_2);
      NI64 X60Qx_99 = len_4_sysvq0asl(X60Qdc_27);
      NI64 X60Qx_100 = len_4_sysvq0asl(X60Qdc_28);
      NI64 X60Qx_101 = len_4_sysvq0asl(X60Qdc_29);
      NI64 X60Qx_102 = len_4_sysvq0asl(X60Qdc_30);
      NI64 X60Qx_103 = len_4_sysvq0asl(X60Qdc_31);
      NI64 X60Qx_104 = len_4_sysvq0asl(X60Qdc_32);
      string_0_sysvq0asl X60Qdc_33 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(((NI64)(((NI64)(((NI64)(((NI64)(((NI64)(X60Qx_98 + X60Qx_99)) + X60Qx_100)) + X60Qx_101)) + X60Qx_102)) + X60Qx_103)) + X60Qx_104)) + IL64(36))));
      add_2_sysvq0asl((&X60Qdc_33), (string_0_sysvq0asl){
        .bytes_0 = 7142823858069847294ull, .more_0 = (&strlit_0_I9825531070888015371_dra68ls39)}
      );
      add_2_sysvq0asl((&X60Qdc_33), class_2);
      add_2_sysvq0asl((&X60Qdc_33), (string_0_sysvq0asl){
        .bytes_0 = 21711220274897414ull, .more_0 = NIM_NIL}
      );
      add_2_sysvq0asl((&X60Qdc_33), X60Qdc_27);
      add_2_sysvq0asl((&X60Qdc_33), (string_0_sysvq0asl){
        .bytes_0 = 8193ull, .more_0 = NIM_NIL}
      );
      add_2_sysvq0asl((&X60Qdc_33), X60Qdc_28);
      add_2_sysvq0asl((&X60Qdc_33), (string_0_sysvq0asl){
        .bytes_0 = 4988930ull, .more_0 = NIM_NIL}
      );
      add_2_sysvq0asl((&X60Qdc_33), X60Qdc_29);
      add_2_sysvq0asl((&X60Qdc_33), (string_0_sysvq0asl){
        .bytes_0 = 8193ull, .more_0 = NIM_NIL}
      );
      add_2_sysvq0asl((&X60Qdc_33), X60Qdc_30);
      add_2_sysvq0asl((&X60Qdc_33), (string_0_sysvq0asl){
        .bytes_0 = 4988930ull, .more_0 = NIM_NIL}
      );
      add_2_sysvq0asl((&X60Qdc_33), X60Qdc_31);
      add_2_sysvq0asl((&X60Qdc_33), (string_0_sysvq0asl){
        .bytes_0 = 8193ull, .more_0 = NIM_NIL}
      );
      add_2_sysvq0asl((&X60Qdc_33), X60Qdc_32);
      add_2_sysvq0asl((&X60Qdc_33), (string_0_sysvq0asl){
        .bytes_0 = 68372160716805ull, .more_0 = NIM_NIL}
      );
      add_2_sysvq0asl((&(*d_2).parts_0), X60Qdc_33);
      nimStrDestroy(X60Qdc_33);
      nimStrDestroy(X60Qdc_32);
      nimStrDestroy(X60Qdc_31);
      nimStrDestroy(X60Qdc_30);
      nimStrDestroy(X60Qdc_29);
      nimStrDestroy(X60Qdc_28);
      nimStrDestroy(X60Qdc_27);}}
  ;
  nimStrDestroy(X60Qdc_19);
  nimStrDestroy(X60Qdc_18);
  nimStrDestroy(X60Qdc_17);
  nimStrDestroy(X60Qdc_16);
  nimStrDestroy(X60Qdc_15);}
string_0_sysvq0asl signed_0_dra68ls39(NI64 n_1){
  string_0_sysvq0asl result_16;
  nimStrWasMoved((&result_16));
  string_0_sysvq0asl X60Qx_105;
  nimStrWasMoved((&X60Qx_105));
  if  (IL64(0) < n_1) {
    {
      string_0_sysvq0asl X60Qx_106;
      {
        {
          nimStrWasMoved((&X60Qx_106));
          X60Qx_106 = (string_0_sysvq0asl){
            .bytes_0 = 0ull, .more_0 = NIM_NIL}
          ;
          addInt_0_sysvq0asl((&X60Qx_106), n_1);
          returnLabelX60Qh_29: ;}}
      string_0_sysvq0asl X60Qx_107 = ampQ_3_sysvq0asl((string_0_sysvq0asl){
        .bytes_0 = 11009ull, .more_0 = NIM_NIL}
      , X60Qx_106);
      X60Qx_105 = X60Qx_107;
      nimStrDestroy(X60Qx_106);}}
  else {
    {
      string_0_sysvq0asl X60Qx_108;
      {
        {
          nimStrWasMoved((&X60Qx_108));
          X60Qx_108 = (string_0_sysvq0asl){
            .bytes_0 = 0ull, .more_0 = NIM_NIL}
          ;
          addInt_0_sysvq0asl((&X60Qx_108), n_1);
          returnLabelX60Qh_32: ;}}
      X60Qx_105 = X60Qx_108;}}
  ;
  result_16 = X60Qx_105;
  return result_16;}
string_0_sysvq0asl rgb_0_dra68ls39(NI64 r_0, NI64 g_0, NI64 b_0){
  string_0_sysvq0asl result_17;
  nimStrWasMoved((&result_17));
  string_0_sysvq0asl X60Qdc_34 = dollarQ_6_Iubkifn_braz3ue8c(r_0);
  string_0_sysvq0asl X60Qdc_35 = dollarQ_6_Iubkifn_braz3ue8c(g_0);
  string_0_sysvq0asl X60Qdc_36 = dollarQ_6_Iubkifn_braz3ue8c(b_0);
  NI64 X60Qx_109 = len_4_sysvq0asl(X60Qdc_34);
  NI64 X60Qx_110 = len_4_sysvq0asl(X60Qdc_35);
  NI64 X60Qx_111 = len_4_sysvq0asl(X60Qdc_36);
  string_0_sysvq0asl X60Qdc_37 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(((NI64)(X60Qx_109 + X60Qx_110)) + X60Qx_111)) + IL64(6))));
  add_2_sysvq0asl((&X60Qdc_37), (string_0_sysvq0asl){
    .bytes_0 = 173449638404ull, .more_0 = NIM_NIL}
  );
  add_2_sysvq0asl((&X60Qdc_37), X60Qdc_34);
  add_2_sysvq0asl((&X60Qdc_37), (string_0_sysvq0asl){
    .bytes_0 = 11265ull, .more_0 = NIM_NIL}
  );
  add_2_sysvq0asl((&X60Qdc_37), X60Qdc_35);
  add_2_sysvq0asl((&X60Qdc_37), (string_0_sysvq0asl){
    .bytes_0 = 11265ull, .more_0 = NIM_NIL}
  );
  add_2_sysvq0asl((&X60Qdc_37), X60Qdc_36);
  result_17 = ampQ_3_sysvq0asl(X60Qdc_37, (string_0_sysvq0asl){
    .bytes_0 = 10497ull, .more_0 = NIM_NIL}
  );
  nimStrDestroy(X60Qdc_37);
  nimStrDestroy(X60Qdc_36);
  nimStrDestroy(X60Qdc_35);
  nimStrDestroy(X60Qdc_34);
  return result_17;}
NI64 byte_0_dra68ls39(NF64 x_5){
  NI64 result_18;
  result_18 = IL64(0);
  if  (x_5 == x_5) {
    {
      if  (255.0 <= x_5) {
        {
          result_18 = IL64(255);}}
      else {
        {
          if  (0.0 < x_5) {
            {
              result_18 = ((NI64)x_5);}}
          ;}}
      ;}}
  ;
  return result_18;}
string_0_sysvq0asl tinted_0_dra68ls39(NI64 v_3, NI64 tint_0){
  string_0_sysvq0asl result_19;
  nimStrWasMoved((&result_19));
  switch (tint_0){
    case IL64(0):
    {
      {
        result_19 = rgb_0_dra68ls39(v_3, IL64(0), IL64(0));}}
    break;
    case IL64(1):
    {
      {
        result_19 = rgb_0_dra68ls39(IL64(0), v_3, IL64(0));}}
    break;
    case IL64(2):
    {
      {
        result_19 = rgb_0_dra68ls39(IL64(0), IL64(0), v_3);}}
    break;
    default:
    {
      {
        result_19 = rgb_0_dra68ls39(v_3, v_3, v_3);}}
    break;}
  return result_19;}
string_0_sysvq0asl numberClass_0_dra68ls39(NI64 v_4, NI64 tint_1){
  string_0_sysvq0asl result_20;
  nimStrWasMoved((&result_20));
  NI64 X60Qx_112;
  if  (tint_1 == IL64(2)) {
    {
      X60Qx_112 = ((NI64)(v_4 / IL64(4)));}}
  else {
    {
      if  (tint_1 == IL64(0)) {
        {
          X60Qx_112 = ((NI64)(v_4 / IL64(2)));}}
      else {
        {
          X60Qx_112 = v_4;}}
      ;}}
  ;
  NI64 seen_0 = X60Qx_112;
  string_0_sysvq0asl X60Qx_113;
  nimStrWasMoved((&X60Qx_113));
  if  (seen_0 < IL64(120)) {
    {
      X60Qx_113 = (string_0_sysvq0asl){
        .bytes_0 = 3273676164210978558ull, .more_0 = (&strlit_0_I8092587443412505835_dra68ls39)}
      ;}}
  else {
    {
      X60Qx_113 = (string_0_sysvq0asl){
        .bytes_0 = 3273676164210978558ull, .more_0 = (&strlit_0_I3477257381795970341_dra68ls39)}
      ;}}
  ;
  result_20 = X60Qx_113;
  return result_20;}
string_0_sysvq0asl axisName_0_dra68ls39(DrawOptions_0_dra68ls39* o_1, NI64 k_2){
  string_0_sysvq0asl result_21;
  nimStrWasMoved((&result_21));
  string_0_sysvq0asl X60Qx_114;
  nimStrWasMoved((&X60Qx_114));
  {
    NI64 X60Qx_117 = len_3_I6oev821_dra68ls39((*o_1).axes_0);
    if  ((!(k_2 < X60Qx_117))) {
      {
        goto X60QL_116;}}
    ;
    {
      Axis_0_dra68ls39* X60Qx_118 = getQ_8_Iug16xg1_dra68ls39((&(*o_1).axes_0), k_2);
      NI64 X60Qx_119 = len_4_sysvq0asl((*X60Qx_118).name_0);
      if  ((!(IL64(0) < X60Qx_119))) {
        {
          goto X60QL_116;}}
      ;}
    Axis_0_dra68ls39* X60Qx_120 = getQ_8_Iug16xg1_dra68ls39((&(*o_1).axes_0), k_2);
    X60Qx_114 = nimStrDup((*X60Qx_120).name_0);}
  goto X60QL_115;
  X60QL_116: ;
  {
    string_0_sysvq0asl X60Qx_121 = dollarQ_6_Iubkifn_braz3ue8c(k_2);
    string_0_sysvq0asl X60Qx_122 = ampQ_3_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 35680062824709ull, .more_0 = NIM_NIL}
    , X60Qx_121);
    nimStrDestroy(X60Qx_114);
    X60Qx_114 = X60Qx_122;
    nimStrDestroy(X60Qx_121);}
  X60QL_115: ;
  result_21 = X60Qx_114;
  return result_21;}
string_0_sysvq0asl axisOne_0_dra68ls39(DrawOptions_0_dra68ls39* o_2, NI64 k_3){
  string_0_sysvq0asl result_23;
  nimStrWasMoved((&result_23));
  string_0_sysvq0asl X60Qx_123;
  nimStrWasMoved((&X60Qx_123));
  {
    NI64 X60Qx_126 = len_3_I6oev821_dra68ls39((*o_2).axes_0);
    if  ((!(k_3 < X60Qx_126))) {
      {
        goto X60QL_125;}}
    ;
    {
      Axis_0_dra68ls39* X60Qx_127 = getQ_8_Iug16xg1_dra68ls39((&(*o_2).axes_0), k_3);
      NI64 X60Qx_128 = len_4_sysvq0asl((*X60Qx_127).one_0);
      if  ((!(IL64(0) < X60Qx_128))) {
        {
          goto X60QL_125;}}
      ;}
    Axis_0_dra68ls39* X60Qx_129 = getQ_8_Iug16xg1_dra68ls39((&(*o_2).axes_0), k_3);
    X60Qx_123 = nimStrDup((*X60Qx_129).one_0);}
  goto X60QL_124;
  X60QL_125: ;
  {
    string_0_sysvq0asl X60Qx_130 = dollarQ_6_Iubkifn_braz3ue8c(k_3);
    string_0_sysvq0asl X60Qx_131 = ampQ_3_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 7381153981394088958ull, .more_0 = (&strlit_0_I3696326115629612195_dra68ls39)}
    , X60Qx_130);
    nimStrDestroy(X60Qx_123);
    X60Qx_123 = X60Qx_131;
    nimStrDestroy(X60Qx_130);}
  X60QL_124: ;
  result_23 = X60Qx_123;
  return result_23;}
string_0_sysvq0asl stepName_0_dra68ls39(DrawOptions_0_dra68ls39* o_3, NI64 k_4, NI64 i_0){
  string_0_sysvq0asl result_24;
  nimStrWasMoved((&result_24));
  {
    NI64 X60Qx_134 = len_3_I6oev821_dra68ls39((*o_3).axes_0);
    if  ((!(k_4 < X60Qx_134))) {
      {
        goto X60QL_133;}}
    ;
    {
      Axis_0_dra68ls39* X60Qx_135 = getQ_8_Iug16xg1_dra68ls39((&(*o_3).axes_0), k_4);
      NI64 X60Qx_136 = len_3_Ixq6taz_alg6wab0a((*X60Qx_135).labels_0);
      if  ((!(i_0 < X60Qx_136))) {
        {
          goto X60QL_133;}}
      ;}
    Axis_0_dra68ls39* X60Qx_137 = getQ_8_Iug16xg1_dra68ls39((&(*o_3).axes_0), k_4);
    string_0_sysvq0asl* X60Qx_138 = getQ_8_Io06vsh1_dra68ls39((&(*X60Qx_137).labels_0), i_0);
    result_24 = nimStrDup((*X60Qx_138));}
  goto X60QL_132;
  X60QL_133: ;
  {
    NI64 X60Qx_140 = len_3_I6oev821_dra68ls39((*o_3).axes_0);
    if  ((!(k_4 < X60Qx_140))) {
      {
        goto X60QL_139;}}
    ;
    {
      Axis_0_dra68ls39* X60Qx_141 = getQ_8_Iug16xg1_dra68ls39((&(*o_3).axes_0), k_4);
      NI64 X60Qx_142 = len_4_sysvq0asl((*X60Qx_141).one_0);
      if  ((!(IL64(0) < X60Qx_142))) {
        {
          goto X60QL_139;}}
      ;}
    Axis_0_dra68ls39* X60Qx_143 = getQ_8_Iug16xg1_dra68ls39((&(*o_3).axes_0), k_4);
    string_0_sysvq0asl X60Qx_144 = ampQ_3_sysvq0asl((*X60Qx_143).one_0, (string_0_sysvq0asl){
      .bytes_0 = 8193ull, .more_0 = NIM_NIL}
    );
    string_0_sysvq0asl X60Qx_145 = dollarQ_6_Iubkifn_braz3ue8c(i_0);
    nimStrDestroy(result_24);
    result_24 = ampQ_3_sysvq0asl(X60Qx_144, X60Qx_145);
    nimStrDestroy(X60Qx_145);
    nimStrDestroy(X60Qx_144);}
  goto X60QL_132;
  X60QL_139: ;
  {
    string_0_sysvq0asl X60Qdc_38 = dollarQ_6_Iubkifn_braz3ue8c(k_4);
    NI64 X60Qx_146 = len_4_sysvq0asl(X60Qdc_38);
    string_0_sysvq0asl X60Qdc_39 = newStringOfCap_0_sysvq0asl(((NI64)(X60Qx_146 + IL64(7))));
    add_2_sysvq0asl((&X60Qdc_39), (string_0_sysvq0asl){
      .bytes_0 = 35680062824709ull, .more_0 = NIM_NIL}
    );
    add_2_sysvq0asl((&X60Qdc_39), X60Qdc_38);
    add_2_sysvq0asl((&X60Qdc_39), (string_0_sysvq0asl){
      .bytes_0 = 2112002ull, .more_0 = NIM_NIL}
    );
    string_0_sysvq0asl X60Qx_147 = dollarQ_6_Iubkifn_braz3ue8c(i_0);
    nimStrDestroy(result_24);
    result_24 = ampQ_3_sysvq0asl(X60Qdc_39, X60Qx_147);
    nimStrDestroy(X60Qx_147);
    nimStrDestroy(X60Qdc_39);
    nimStrDestroy(X60Qdc_38);}
  X60QL_132: ;
  return result_24;}
string_0_sysvq0asl goes_0_dra68ls39(DrawOptions_0_dra68ls39* o_4, NI64 k_5, string_0_sysvq0asl where_0){
  string_0_sysvq0asl result_26;
  nimStrWasMoved((&result_26));
  string_0_sysvq0asl X60Qx_148;
  nimStrWasMoved((&X60Qx_148));
  {
    NI64 X60Qx_151 = len_3_I6oev821_dra68ls39((*o_4).axes_0);
    if  ((!(k_5 < X60Qx_151))) {
      {
        goto X60QL_150;}}
    ;
    {
      Axis_0_dra68ls39* X60Qx_152 = getQ_8_Iug16xg1_dra68ls39((&(*o_4).axes_0), k_5);
      NI64 X60Qx_153 = len_4_sysvq0asl((*X60Qx_152).name_0);
      if  ((!(IL64(0) < X60Qx_153))) {
        {
          goto X60QL_150;}}
      ;}
    Axis_0_dra68ls39* X60Qx_154 = getQ_8_Iug16xg1_dra68ls39((&(*o_4).axes_0), k_5);
    string_0_sysvq0asl X60Qdc_40 = nimStrDup((*X60Qx_154).name_0);
    NI64 X60Qx_155 = len_4_sysvq0asl(X60Qdc_40);
    NI64 X60Qx_156 = len_4_sysvq0asl(where_0);
    string_0_sysvq0asl X60Qdc_41 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qx_155 + X60Qx_156)) + IL64(4))));
    add_2_sysvq0asl((&X60Qdc_41), X60Qdc_40);
    add_2_sysvq0asl((&X60Qdc_41), (string_0_sysvq0asl){
      .bytes_0 = 139307982852ull, .more_0 = NIM_NIL}
    );
    add_2_sysvq0asl((&X60Qdc_41), where_0);
    X60Qx_148 = X60Qdc_41;
    nimStrDestroy(X60Qdc_40);}
  goto X60QL_149;
  X60QL_150: ;
  {
    string_0_sysvq0asl X60Qdc_42 = dollarQ_6_Iubkifn_braz3ue8c(k_5);
    NI64 X60Qx_157 = len_4_sysvq0asl(X60Qdc_42);
    NI64 X60Qx_158 = len_4_sysvq0asl(where_0);
    string_0_sysvq0asl X60Qdc_43 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qx_157 + X60Qx_158)) + IL64(11))));
    add_2_sysvq0asl((&X60Qdc_43), (string_0_sysvq0asl){
      .bytes_0 = 35680062824709ull, .more_0 = NIM_NIL}
    );
    add_2_sysvq0asl((&X60Qdc_43), X60Qdc_42);
    add_2_sysvq0asl((&X60Qdc_43), (string_0_sysvq0asl){
      .bytes_0 = 9134078752661510ull, .more_0 = NIM_NIL}
    );
    add_2_sysvq0asl((&X60Qdc_43), where_0);
    nimStrDestroy(X60Qx_148);
    X60Qx_148 = X60Qdc_43;
    nimStrDestroy(X60Qdc_42);}
  X60QL_149: ;
  result_26 = X60Qx_148;
  return result_26;}
seq_0_Iotb7mc_alg6wab0a headAndTail_0_dra68ls39(NI64 n_2, NI64 edge_1, seq_0_Iotb7mc_alg6wab0a between_0){
  seq_0_Iotb7mc_alg6wab0a result_27;
  eQwasMoved_1_Ia0kll01_alg6wab0a((&result_27));
  result_27 = newSeqUninit_0_I7whkjh1X60Qbody_0_dra68ls39(IL64(0));
  {
    NI64 X60Qlf_9 = IL64(0);
    NI64 X60Qii_23 = X60Qlf_9;
    if  (X60Qii_23 < n_2) {
      while  (NIM_TRUE) {
        {
          {
            NB8 X60Qii_25;
            if  (X60Qii_23 < edge_1) {
              {
                X60Qii_25 = NIM_TRUE;}}
            else {
              {
                X60Qii_25 = (((NI64)(n_2 - edge_1)) <= X60Qii_23);}}
            ;
            NB8 X60Qii_26 = X60Qii_25;
            if  ((!X60Qii_26)) {
              {
                openArray_0_Ij9i6zj_alg6wab0a X60Qii_27 = toOpenArray_1_I0f1kd4_ans73xenm((&between_0));
                {
                  NI64 X60Qii_30 = IL64(0);
                  NI64 X60Qii_31 = len_6_I1j98r6_ans73xenm(X60Qii_27);
                  if  (X60Qii_30 < X60Qii_31) {
                    while  (NIM_TRUE) {
                      {
                        NI64* X60Qii_32 = getQ_11_I07krrj1X60Qbody_0_dra68ls39(X60Qii_27, X60Qii_30);
                        {
                          if  ((*X60Qii_32) == X60Qii_23) {
                            {
                              X60Qii_26 = NIM_TRUE;}}
                          ;}
                        X60Qii_30 = ((NI64)(X60Qii_30 + IL64(1)));}
                      X60Qii_31 = len_6_I1j98r6_ans73xenm(X60Qii_27);
                      if (!(X60Qii_30 < X60Qii_31)) break;}}
                  ;
                  X60Qii_33: ;}
                X60Qii_29: ;}}
            ;
            if  (X60Qii_26) {
              {
                add_0_I8fahwb_ask5c81m5((&result_27), X60Qii_23);}}
            ;}
          X60Qii_23 = ((NI64)(X60Qii_23 + IL64(1)));}
        if (!(X60Qii_23 < n_2)) break;}}
    ;
    X60Qii_24: ;}
  XC2QXB4Qlx_1: ;
  return result_27;}
seq_0_Iotb7mc_alg6wab0a chosen_0_dra68ls39(DrawOptions_0_dra68ls39* o_5, NI64 axis_0, NI64 n_3, NI64 budget_0){
  seq_0_Iotb7mc_alg6wab0a result_29;
  eQwasMoved_1_Ia0kll01_alg6wab0a((&result_29));
  result_29 = newSeqUninit_0_I7whkjh1X60Qbody_0_dra68ls39(IL64(0));
  {
    if  ((!(IL64(0) <= axis_0))) {
      {
        goto X60QL_161;}}
    ;
    {
      NI64 X60Qx_162 = len_3_I3ob0m71_con0ljxz8((*o_5).keep_0);
      if  ((!(axis_0 < X60Qx_162))) {
        {
          goto X60QL_161;}}
      ;}
    {
      seq_0_Iotb7mc_alg6wab0a* X60Qx_163 = getQ_8_Iiqbqix1X60Qbody_0_dra68ls39((&(*o_5).keep_0), axis_0);
      NI64 X60Qx_164 = len_3_I12oavy1_alg6wab0a((*X60Qx_163));
      if  ((!(IL64(0) < X60Qx_164))) {
        {
          goto X60QL_161;}}
      ;}
    seq_0_Iotb7mc_alg6wab0a* X60Qx_165 = getQ_8_Iiqbqix1X60Qbody_0_dra68ls39((&(*o_5).keep_0), axis_0);
    openArray_0_Ij9i6zj_alg6wab0a X60Qx_166 = toOpenArray_1_I0f1kd4_ans73xenm((&(*X60Qx_165)));
    {
      NI64 X60Qii_34 = IL64(0);
      NI64 X60Qii_35 = len_6_I1j98r6_ans73xenm(X60Qx_166);
      if  (X60Qii_34 < X60Qii_35) {
        while  (NIM_TRUE) {
          {
            NI64* X60Qii_36 = getQ_11_I07krrj1X60Qbody_0_dra68ls39(X60Qx_166, X60Qii_34);
            {
              {
                if  ((!(IL64(0) <= (*X60Qii_36)))) {
                  {
                    goto X60Qii_42;}}
                ;
                if  ((!((*X60Qii_36) < n_3))) {
                  {
                    goto X60Qii_42;}}
                ;
                {
                  NI64 X60Qii_38 = len_3_I12oavy1_alg6wab0a(result_29);
                  if  (X60Qii_38 == IL64(0)) {
                    {
                      goto X60Qii_41;}}
                  ;}
                {
                  NI64 X60Qii_39 = len_3_I12oavy1_alg6wab0a(result_29);
                  NI64* X60Qii_40 = getQ_8_Ii9b88kX60Qbody_0_dra68ls39((&result_29), ((NI64)(X60Qii_39 - IL64(1))));
                  if  ((!((*X60Qii_40) < (*X60Qii_36)))) {
                    {
                      goto X60Qii_42;}}
                  ;}
                X60Qii_41: ;
                add_0_I8fahwb_ask5c81m5((&result_29), (*X60Qii_36));}
              X60Qii_42: ;}
            X60Qii_34 = ((NI64)(X60Qii_34 + IL64(1)));}
          X60Qii_35 = len_6_I1j98r6_ans73xenm(X60Qx_166);
          if (!(X60Qii_34 < X60Qii_35)) break;}}
      ;
      X60Qii_37: ;}
    XC2QXB4Qlx_1: ;}
  X60QL_161: ;
  NI64 X60Qx_172 = len_3_I12oavy1_alg6wab0a(result_29);
  if  (X60Qx_172 == IL64(0)) {
    {
      if  ((!(IL64(0) < (*o_5).edge_0))) {
        goto XC2QXB4Qcl_5;}
      ;
      XC2QXB4Qcz_6: ;
      if  ((!(((NI64)(IL64(2) * (*o_5).edge_0)) < n_3))) {
        goto XC2QXB4Qcl_5;}
      ;
      XC2QXB4Qct_3: ;
      {
        seq_0_Iotb7mc_alg6wab0a X60Qx_173 = newSeqUninit_0_I7whkjh1X60Qbody_0_dra68ls39(IL64(0));
        eQdestroy_1_Iez2nr5_alg6wab0a(result_29);
        result_29 = headAndTail_0_dra68ls39(n_3, (*o_5).edge_0, X60Qx_173);
        eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_173);}
      goto XC2QXB4Qce_4;
      XC2QXB4Qcl_5: ;
      {
        if  (n_3 <= budget_0) {
          {
            seq_0_Iotb7mc_alg6wab0a X60Qx_174 = newSeqUninit_0_I7whkjh1X60Qbody_0_dra68ls39(IL64(0));
            eQdestroy_1_Iez2nr5_alg6wab0a(result_29);
            result_29 = headAndTail_0_dra68ls39(n_3, n_3, X60Qx_174);
            eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_174);}}
        else {
          {
            NI64 head_0 = ((NI64)(((NI64)(budget_0 + IL64(1))) / IL64(2)));
            {
              NI64 X60Qlf_17 = IL64(0);
              NI64 X60Qii_43 = X60Qlf_17;
              if  (X60Qii_43 < head_0) {
                while  (NIM_TRUE) {
                  {
                    {
                      add_0_I8fahwb_ask5c81m5((&result_29), X60Qii_43);}
                    X60Qii_43 = ((NI64)(X60Qii_43 + IL64(1)));}
                  if (!(X60Qii_43 < head_0)) break;}}
              ;
              X60Qii_44: ;}
            XC2QXB4Qlx_7: ;
            {
              NI64 X60Qlf_19 = ((NI64)(n_3 - ((NI64)(budget_0 - head_0))));
              NI64 X60Qii_45 = X60Qlf_19;
              if  (X60Qii_45 < n_3) {
                while  (NIM_TRUE) {
                  {
                    {
                      add_0_I8fahwb_ask5c81m5((&result_29), X60Qii_45);}
                    X60Qii_45 = ((NI64)(X60Qii_45 + IL64(1)));}
                  if (!(X60Qii_45 < n_3)) break;}}
              ;
              X60Qii_46: ;}
            XC2QXB4Qlx_9: ;}}
        ;}
      XC2QXB4Qce_4: ;}}
  ;
  return result_29;}
NI64 gaps_0_dra68ls39(seq_0_Iotb7mc_alg6wab0a steps_0){
  NI64 result_31;
  result_31 = IL64(0);
  NI64 X60Qx_175 = len_3_I12oavy1_alg6wab0a(steps_0);
  {
    NI64 X60Qlf_21 = IL64(1);
    NI64 X60Qii_47 = X60Qlf_21;
    if  (X60Qii_47 < X60Qx_175) {
      while  (NIM_TRUE) {
        {
          {
            NI64* X60Qii_49 = getQ_8_Ii9b88kX60Qbody_0_dra68ls39((&steps_0), X60Qii_47);
            NI64* X60Qii_50 = getQ_8_Ii9b88kX60Qbody_0_dra68ls39((&steps_0), ((NI64)(X60Qii_47 - IL64(1))));
            if  ((!((*X60Qii_49) == ((NI64)((*X60Qii_50) + IL64(1)))))) {
              {
                result_31 = ((NI64)(result_31 + IL64(1)));}}
            ;}
          X60Qii_47 = ((NI64)(X60Qii_47 + IL64(1)));}
        if (!(X60Qii_47 < X60Qx_175)) break;}}
    ;
    X60Qii_48: ;}
  XC2QXB4Qlx_1: ;
  return result_31;}
seq_0_Iotb7mc_alg6wab0a places_0_dra68ls39(seq_0_Iotb7mc_alg6wab0a steps_1, NI64 t_0){
  seq_0_Iotb7mc_alg6wab0a result_32;
  eQwasMoved_1_Ia0kll01_alg6wab0a((&result_32));
  NI64 X60Qx_178 = len_3_I12oavy1_alg6wab0a(steps_1);
  result_32 = newSeq_1_Ifq0odo1X60Qbody_0_dra68ls39(X60Qx_178);
  NI64 at_0 = IL64(0);
  NI64 X60Qx_179 = len_3_I12oavy1_alg6wab0a(steps_1);
  {
    NI64 X60Qlf_23 = IL64(0);
    NI64 X60Qii_51 = X60Qlf_23;
    if  (X60Qii_51 < X60Qx_179) {
      while  (NIM_TRUE) {
        {
          {
            {
              if  ((!(IL64(0) < X60Qii_51))) {
                {
                  goto X60Qii_55;}}
              ;
              {
                NI64* X60Qii_53 = getQ_8_Ii9b88kX60Qbody_0_dra68ls39((&steps_1), X60Qii_51);
                NI64* X60Qii_54 = getQ_8_Ii9b88kX60Qbody_0_dra68ls39((&steps_1), ((NI64)(X60Qii_51 - IL64(1))));
                if  ((*X60Qii_53) == ((NI64)((*X60Qii_54) + IL64(1)))) {
                  {
                    goto X60Qii_55;}}
                ;}
              at_0 = ((NI64)(at_0 + ((NI64)IL64(14))));}
            X60Qii_55: ;
            putQ_8_Ijgx1q61_bufycwoyy1((&result_32), X60Qii_51, at_0);
            at_0 = ((NI64)(at_0 + t_0));}
          X60Qii_51 = ((NI64)(X60Qii_51 + IL64(1)));}
        if (!(X60Qii_51 < X60Qx_179)) break;}}
    ;
    X60Qii_52: ;}
  XC2QXB4Qlx_1: ;
  return result_32;}
string_0_sysvq0asl runsText_0_dra68ls39(seq_0_Iotb7mc_alg6wab0a steps_2){
  string_0_sysvq0asl result_33;
  nimStrWasMoved((&result_33));
  result_33 = (string_0_sysvq0asl){
    .bytes_0 = 0ull, .more_0 = NIM_NIL}
  ;
  NI64 j_3 = IL64(0);
  seq_0_Ixdx2fh1_alg6wab0a parts_0 = newSeqUninit_0_Im3cqd9X60Qbody_0_dra68ls39(IL64(0));
  NI64 X60Qx_183 = len_3_I12oavy1_alg6wab0a(steps_2);
  if  (j_3 < X60Qx_183) {
    while  (NIM_TRUE) {
      {
        NI64 last_0 = j_3;
        while  (NIM_TRUE) {
          NI64 X60Qx_186 = len_3_I12oavy1_alg6wab0a(steps_2);
          if  ((!(((NI64)(last_0 + IL64(1))) < X60Qx_186))) {
            {
              goto X60QL_185;}}
          ;
          {
            NI64* X60Qx_187 = getQ_8_Ii9b88k_ans73xenm((&steps_2), ((NI64)(last_0 + IL64(1))));
            NI64* X60Qx_188 = getQ_8_Ii9b88k_ans73xenm((&steps_2), last_0);
            if  ((*X60Qx_187) == ((NI64)((*X60Qx_188) + IL64(1)))) {
              {
                goto X60QL_184;}}
            ;}
          X60QL_185: ;
          goto XC2QXB4Qlx_3;
          X60QL_184: ;
          last_0 = ((NI64)(last_0 + IL64(1)));}
        XC2QXB4Qlx_3: ;
        if  (last_0 == j_3) {
          {
            NI64* X60Qx_189 = getQ_8_Ii9b88k_ans73xenm((&steps_2), j_3);
            string_0_sysvq0asl X60Qx_190 = dollarQ_6_Iubkifn_braz3ue8c((*X60Qx_189));
            string_0_sysvq0asl X60Qtmp_20 = X60Qx_190;
            add_0_Ig6072n_cmdqs323n1((&parts_0), X60Qtmp_20);}}
        else {
          {
            NI64* X60Qx_191 = getQ_8_Ii9b88k_ans73xenm((&steps_2), j_3);
            string_0_sysvq0asl X60Qdc_44 = dollarQ_6_Iubkifn_braz3ue8c((*X60Qx_191));
            NI64* X60Qx_192 = getQ_8_Ii9b88k_ans73xenm((&steps_2), last_0);
            string_0_sysvq0asl X60Qdc_45 = dollarQ_6_Iubkifn_braz3ue8c((*X60Qx_192));
            NI64 X60Qx_193 = len_4_sysvq0asl(X60Qdc_44);
            NI64 X60Qx_194 = len_4_sysvq0asl(X60Qdc_45);
            string_0_sysvq0asl X60Qdc_46 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qx_193 + X60Qx_194)) + IL64(4))));
            add_2_sysvq0asl((&X60Qdc_46), X60Qdc_44);
            add_2_sysvq0asl((&X60Qdc_46), (string_0_sysvq0asl){
              .bytes_0 = 139308834820ull, .more_0 = NIM_NIL}
            );
            add_2_sysvq0asl((&X60Qdc_46), X60Qdc_45);
            string_0_sysvq0asl X60Qtmp_21 = X60Qdc_46;
            add_0_Ig6072n_cmdqs323n1((&parts_0), X60Qtmp_21);
            nimStrDestroy(X60Qdc_45);
            nimStrDestroy(X60Qdc_44);}}
        ;
        j_3 = ((NI64)(last_0 + IL64(1)));}
      X60Qx_183 = len_3_I12oavy1_alg6wab0a(steps_2);
      if (!(j_3 < X60Qx_183)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  NI64 X60Qx_195 = len_3_Ixq6taz_alg6wab0a(parts_0);
  {
    NI64 X60Qlf_25 = IL64(0);
    NI64 X60Qii_56 = X60Qlf_25;
    if  (X60Qii_56 < X60Qx_195) {
      while  (NIM_TRUE) {
        {
          {
            if  (IL64(0) < X60Qii_56) {
              {
                string_0_sysvq0asl X60Qii_58;
                nimStrWasMoved((&X60Qii_58));
                NI64 X60Qii_59 = len_3_Ixq6taz_alg6wab0a(parts_0);
                if  (X60Qii_56 == ((NI64)(X60Qii_59 - IL64(1)))) {
                  {
                    X60Qii_58 = (string_0_sysvq0asl){
                      .bytes_0 = 35615720677381ull, .more_0 = NIM_NIL}
                    ;}}
                else {
                  {
                    X60Qii_58 = (string_0_sysvq0asl){
                      .bytes_0 = 2108418ull, .more_0 = NIM_NIL}
                    ;}}
                ;
                add_2_sysvq0asl((&result_33), X60Qii_58);
                nimStrDestroy(X60Qii_58);}}
            ;
            string_0_sysvq0asl* X60Qii_60 = getQ_8_Io06vsh1X60Qbody_0_dra68ls39((&parts_0), X60Qii_56);
            add_2_sysvq0asl((&result_33), (*X60Qii_60));}
          X60Qii_56 = ((NI64)(X60Qii_56 + IL64(1)));}
        if (!(X60Qii_56 < X60Qx_195)) break;}}
    ;
    X60Qii_57: ;}
  XC2QXB4Qlx_5: ;
  eQdestroy_1_Ivioh0a_alg6wab0a(parts_0);
  return result_33;}
NB8 edgeOfRun_0_dra68ls39(seq_0_Iotb7mc_alg6wab0a steps_3, NI64 j_0){
  NB8 result_34;
  NB8 X60Qx_199;
  {
    if  (j_0 == IL64(0)) {
      {
        goto X60QL_200;}}
    ;
    {
      NI64 X60Qx_202 = len_3_I12oavy1_alg6wab0a(steps_3);
      if  (j_0 == ((NI64)(X60Qx_202 - IL64(1)))) {
        {
          goto X60QL_200;}}
      ;}
    {
      NI64* X60Qx_203 = getQ_8_Ii9b88k_ans73xenm((&steps_3), j_0);
      NI64* X60Qx_204 = getQ_8_Ii9b88k_ans73xenm((&steps_3), ((NI64)(j_0 - IL64(1))));
      if  ((!((*X60Qx_203) == ((NI64)((*X60Qx_204) + IL64(1)))))) {
        {
          goto X60QL_200;}}
      ;}
    NI64* X60Qx_205 = getQ_8_Ii9b88k_ans73xenm((&steps_3), ((NI64)(j_0 + IL64(1))));
    NI64* X60Qx_206 = getQ_8_Ii9b88k_ans73xenm((&steps_3), j_0);
    X60Qx_199 = (!((*X60Qx_205) == ((NI64)((*X60Qx_206) + IL64(1)))));}
  goto X60QL_201;
  X60QL_200: ;
  X60Qx_199 = NIM_TRUE;
  X60QL_201: ;
  result_34 = X60Qx_199;
  return result_34;}
NB8 isMarked_0_dra68ls39(Drawing_0_dra68ls39* d_3, NI64 ordinal_0){
  NB8 result_35;
  NB8 X60Qx_207;
  {
    if  ((!(IL64(0) <= ordinal_0))) {
      {
        goto X60QL_208;}}
    ;
    {
      NI64 X60Qx_210;
      {
        {
          X60Qx_210 = (*d_3).marked_0.len_0;
          returnLabelX60Qh_35: ;}}
      if  ((!(ordinal_0 < X60Qx_210))) {
        {
          goto X60QL_208;}}
      ;}
    NB8* X60Qx_211;
    {
      {
        X60Qx_211 = (&(*(&(*d_3).marked_0)).data_0[ordinal_0]);
        returnLabelX60Qh_39: ;}}
    X60Qx_207 = (*X60Qx_211);}
  goto X60QL_209;
  X60QL_208: ;
  X60Qx_207 = NIM_FALSE;
  X60QL_209: ;
  result_35 = X60Qx_207;
  return result_35;}
void drawMemory_0_dra68ls39(Drawing_0_dra68ls39* d_4, Strided_0_dra68ls39* s_5, DrawOptions_0_dra68ls39* o_6, NF64 lo_2, NF64 hi_2, seq_0_Ixdx2fh1_alg6wab0a* notes_1){
  NI64 n_6 = count_0_dra68ls39((&(*s_5).memory_0));
  seq_0_Iflf8jf1_con0ljxz8 used_0 = reads_0_dra68ls39((&(*s_5)));
  string_0_sysvq0asl X60Qdc_47 = dollarQ_6_Iubkifn_braz3ue8c(n_6);
  string_0_sysvq0asl X60Qx_212;
  nimStrWasMoved((&X60Qx_212));
  if  (n_6 == IL64(1)) {
    {
      X60Qx_212 = (string_0_sysvq0asl){
        .bytes_0 = 120282512171013ull, .more_0 = NIM_NIL}
      ;}}
  else {
    {
      X60Qx_212 = (string_0_sysvq0asl){
        .bytes_0 = 32489904833896454ull, .more_0 = NIM_NIL}
      ;}}
  ;
  string_0_sysvq0asl X60Qdc_48 = X60Qx_212;
  nimStrWasMoved((&X60Qx_212));
  NI64 X60Qx_213 = len_4_sysvq0asl(X60Qdc_47);
  NI64 X60Qx_214 = len_4_sysvq0asl(X60Qdc_48);
  string_0_sysvq0asl X60Qdc_49 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qx_213 + X60Qx_214)) + IL64(8))));
  add_2_sysvq0asl((&X60Qdc_49), (string_0_sysvq0asl){
    .bytes_0 = 4213524749284109822ull, .more_0 = (&strlit_0_I14556918733753904788_dra68ls39)}
  );
  add_2_sysvq0asl((&X60Qdc_49), X60Qdc_47);
  add_2_sysvq0asl((&X60Qdc_49), X60Qdc_48);
  text_0_dra68ls39(d_4, ((NI64)IL64(4)), ((NI64)((*d_4).height_0 + IL64(11))), X60Qdc_49, (string_0_sysvq0asl){
    .bytes_0 = 1650551811ull, .more_0 = NIM_NIL}
  , (string_0_sysvq0asl){
    .bytes_0 = 128034610115333ull, .more_0 = NIM_NIL}
  );
  NI64* X60Qdesugar_0 = (&(*d_4).height_0);
  (*X60Qdesugar_0) = ((NI64)((*X60Qdesugar_0) + IL64(18)));
  {
    if  ((!(*o_6).jumps_0)) {
      {
        goto X60QL_215;}}
    ;
    if  ((!(n_6 <= ((NI64)IL64(12))))) {
      {
        goto X60QL_215;}}
    ;
    {
      NI64 X60Qx_216 = size_0_val65rcmq1((*s_5).shape_0);
      if  ((!(IL64(0) < X60Qx_216))) {
        {
          goto X60QL_215;}}
      ;}
    NI64 base_0 = ((NI64)((*d_4).height_0 + IL64(40)));
    NB8 any_0 = NIM_FALSE;
    NI64 X60Qx_217 = len_3_I12oavy1_alg6wab0a((*s_5).shape_0);
    {
      NI64 X60Qlf_27 = IL64(0);
      NI64 X60Qii_61 = X60Qlf_27;
      if  (X60Qii_61 < X60Qx_217) {
        while  (NIM_TRUE) {
          {
            {
              {
                NI64* X60Qii_63 = getQ_8_Ii9b88kX60Qbody_0_dra68ls39((&(*s_5).shape_0), X60Qii_61);
                if  ((*X60Qii_63) < IL64(2)) {
                  {
                    goto X60Qii_118;}}
                ;
                any_0 = NIM_TRUE;
                NI64 X60Qii_64 = ((NI64)(((NI64)(((NI64)IL64(4)) + ((NI64)((*s_5).offset_0 * ((NI64)IL64(27)))))) + ((NI64)(((NI64)(((NI64)IL64(27)) - IL64(2))) / IL64(2)))));
                NI64* X60Qii_65 = getQ_8_Ii9b88k_ans73xenm((&(*s_5).strides_0), X60Qii_61);
                NI64 X60Qii_66 = (*X60Qii_65);
                string_0_sysvq0asl X60Qii_67 = dollarQ_6_Iubkifn_braz3ue8c(((NI64)(X60Qii_61 % IL64(3))));
                string_0_sysvq0asl X60Qii_68 = ampQ_3_sysvq0asl((string_0_sysvq0asl){
                  .bytes_0 = 7889154ull, .more_0 = NIM_NIL}
                , X60Qii_67);
                if  (X60Qii_66 == IL64(0)) {
                  {
                    string_0_sysvq0asl X60Qii_69 = dollarQ_6_Iubkifn_braz3ue8c(((NI64)(X60Qii_64 - IL64(5))));
                    string_0_sysvq0asl X60Qii_70 = dollarQ_6_Iubkifn_braz3ue8c(((NI64)(base_0 - IL64(10))));
                    NI64 X60Qii_71 = len_4_sysvq0asl(X60Qii_68);
                    NI64 X60Qii_72 = len_4_sysvq0asl(X60Qii_69);
                    NI64 X60Qii_73 = len_4_sysvq0asl(X60Qii_70);
                    string_0_sysvq0asl X60Qii_74 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(((NI64)(X60Qii_71 + X60Qii_72)) + X60Qii_73)) + IL64(41))));
                    add_2_sysvq0asl((&X60Qii_74), (string_0_sysvq0asl){
                      .bytes_0 = 7308325638361005310ull, .more_0 = (&strlit_0_I9804060632545723868_dra68ls39)}
                    );
                    add_2_sysvq0asl((&X60Qii_74), X60Qii_68);
                    add_2_sysvq0asl((&X60Qii_74), (string_0_sysvq0asl){
                      .bytes_0 = 9637736476582406ull, .more_0 = NIM_NIL}
                    );
                    add_2_sysvq0asl((&X60Qii_74), X60Qii_69);
                    add_2_sysvq0asl((&X60Qii_74), (string_0_sysvq0asl){
                      .bytes_0 = 9637740771549702ull, .more_0 = NIM_NIL}
                    );
                    add_2_sysvq0asl((&X60Qii_74), X60Qii_70);
                    add_2_sysvq0asl((&X60Qii_74), (string_0_sysvq0asl){
                      .bytes_0 = 2465476968311694078ull, .more_0 = (&strlit_0_I17185930638417217788_dra68ls39)}
                    );
                    add_2_sysvq0asl((&(*d_4).parts_0), X60Qii_74);
                    string_0_sysvq0asl X60Qii_75 = ampQ_3_sysvq0asl((string_0_sysvq0asl){
                      .bytes_0 = 7089066518586419966ull, .more_0 = (&strlit_0_I6098021035726628116_dra68ls39)}
                    , X60Qii_68);
                    text_0_dra68ls39(d_4, ((NI64)(X60Qii_64 - IL64(5))), ((NI64)(base_0 - IL64(20))), (string_0_sysvq0asl){
                      .bytes_0 = 12289ull, .more_0 = NIM_NIL}
                    , X60Qii_75, (string_0_sysvq0asl){
                      .bytes_0 = 28548151084936454ull, .more_0 = NIM_NIL}
                    );
                    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_4 = exc_0_sysvq0asl;
                    exc_0_sysvq0asl = NIM_NIL;
                    nimStrDestroy(X60Qii_75);
                    nimStrDestroy(X60Qii_74);
                    nimStrDestroy(X60Qii_70);
                    nimStrDestroy(X60Qii_69);
                    nimStrDestroy(X60Qii_68);
                    nimStrDestroy(X60Qii_67);
                    exc_0_sysvq0asl = X60QexitExc_4;
                    goto X60Qii_118;}}
                ;
                NI64 X60Qii_76 = IL64(0);
                {
                  NI64 X60Qlf_29 = IL64(0);
                  NI64 X60Qii_119 = X60Qlf_29;
                  if  (X60Qii_119 < X60Qii_61) {
                    while  (NIM_TRUE) {
                      {
                        {
                          {
                            NI64* X60Qii_121 = getQ_8_Ii9b88kX60Qbody_0_dra68ls39((&(*s_5).shape_0), X60Qii_119);
                            if  ((!(IL64(1) < (*X60Qii_121)))) {
                              {
                                goto X60Qii_123;}}
                            ;
                            {
                              NI64* X60Qii_122 = getQ_8_Ii9b88k_ans73xenm((&(*s_5).strides_0), X60Qii_119);
                              if  ((!((*X60Qii_122) == X60Qii_66))) {
                                {
                                  goto X60Qii_123;}}
                              ;}
                            X60Qii_76 = ((NI64)(X60Qii_76 + IL64(1)));}
                          X60Qii_123: ;}
                        X60Qii_119 = ((NI64)(X60Qii_119 + IL64(1)));}
                      if (!(X60Qii_119 < X60Qii_61)) break;}}
                  ;
                  X60Qii_120: ;}
                X60Qii_81: ;
                NI64 X60Qii_82 = ((NI64)(X60Qii_64 + ((NI64)(X60Qii_66 * ((NI64)IL64(27))))));
                NI64 X60Qii_83;
                if  (X60Qii_66 < IL64(0)) {
                  {
                    X60Qii_83 = ((NI64)- X60Qii_66);}}
                else {
                  {
                    X60Qii_83 = X60Qii_66;}}
                ;
                NI64 X60Qii_84 = X60Qii_83;
                NI64 X60Qii_85 = min_3_sysvq0asl(IL64(28), ((NI64)(IL64(9) + ((NI64)(IL64(3) * X60Qii_84)))));
                NI64 X60Qii_86 = ((NI64)(X60Qii_85 + ((NI64)(IL64(9) * X60Qii_76))));
                NI64 X60Qii_87 = ((NI64)(((NI64)(((NI64)(X60Qii_61 % IL64(3))) - IL64(1))) * IL64(3)));
                string_0_sysvq0asl X60Qii_88 = dollarQ_6_Iubkifn_braz3ue8c(((NI64)(X60Qii_64 + X60Qii_87)));
                string_0_sysvq0asl X60Qii_89 = dollarQ_6_Iubkifn_braz3ue8c(((NI64)(base_0 - IL64(2))));
                string_0_sysvq0asl X60Qii_90 = dollarQ_6_Iubkifn_braz3ue8c(((NI64)(((NI64)(X60Qii_64 + X60Qii_82)) / IL64(2))));
                string_0_sysvq0asl X60Qii_91 = dollarQ_6_Iubkifn_braz3ue8c(((NI64)(base_0 - ((NI64)(IL64(2) * X60Qii_86)))));
                string_0_sysvq0asl X60Qii_92 = dollarQ_6_Iubkifn_braz3ue8c(((NI64)(X60Qii_82 + X60Qii_87)));
                string_0_sysvq0asl X60Qii_93 = dollarQ_6_Iubkifn_braz3ue8c(((NI64)(base_0 - IL64(4))));
                NI64 X60Qii_94 = len_4_sysvq0asl(X60Qii_68);
                NI64 X60Qii_95 = len_4_sysvq0asl(X60Qii_88);
                NI64 X60Qii_96 = len_4_sysvq0asl(X60Qii_89);
                NI64 X60Qii_97 = len_4_sysvq0asl(X60Qii_90);
                NI64 X60Qii_98 = len_4_sysvq0asl(X60Qii_91);
                NI64 X60Qii_99 = len_4_sysvq0asl(X60Qii_92);
                NI64 X60Qii_100 = len_4_sysvq0asl(X60Qii_93);
                string_0_sysvq0asl X60Qii_101 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(((NI64)(((NI64)(((NI64)(((NI64)(((NI64)(X60Qii_94 + X60Qii_95)) + X60Qii_96)) + X60Qii_97)) + X60Qii_98)) + X60Qii_99)) + X60Qii_100)) + IL64(33))));
                add_2_sysvq0asl((&X60Qii_101), (string_0_sysvq0asl){
                  .bytes_0 = 7142823858069847294ull, .more_0 = (&strlit_0_I5360499174155271677_dra68ls39)}
                );
                add_2_sysvq0asl((&X60Qii_101), X60Qii_68);
                add_2_sysvq0asl((&X60Qii_101), (string_0_sysvq0asl){
                  .bytes_0 = 21711220274897414ull, .more_0 = NIM_NIL}
                );
                add_2_sysvq0asl((&X60Qii_101), X60Qii_88);
                add_2_sysvq0asl((&X60Qii_101), (string_0_sysvq0asl){
                  .bytes_0 = 8193ull, .more_0 = NIM_NIL}
                );
                add_2_sysvq0asl((&X60Qii_101), X60Qii_89);
                add_2_sysvq0asl((&X60Qii_101), (string_0_sysvq0asl){
                  .bytes_0 = 5316610ull, .more_0 = NIM_NIL}
                );
                add_2_sysvq0asl((&X60Qii_101), X60Qii_90);
                add_2_sysvq0asl((&X60Qii_101), (string_0_sysvq0asl){
                  .bytes_0 = 8193ull, .more_0 = NIM_NIL}
                );
                add_2_sysvq0asl((&X60Qii_101), X60Qii_91);
                add_2_sysvq0asl((&X60Qii_101), (string_0_sysvq0asl){
                  .bytes_0 = 8193ull, .more_0 = NIM_NIL}
                );
                add_2_sysvq0asl((&X60Qii_101), X60Qii_92);
                add_2_sysvq0asl((&X60Qii_101), (string_0_sysvq0asl){
                  .bytes_0 = 8193ull, .more_0 = NIM_NIL}
                );
                add_2_sysvq0asl((&X60Qii_101), X60Qii_93);
                add_2_sysvq0asl((&X60Qii_101), (string_0_sysvq0asl){
                  .bytes_0 = 1043276291ull, .more_0 = NIM_NIL}
                );
                add_2_sysvq0asl((&(*d_4).parts_0), X60Qii_101);
                string_0_sysvq0asl X60Qii_102 = dollarQ_6_Iubkifn_braz3ue8c(((NI64)(((NI64)(X60Qii_82 + X60Qii_87)) - IL64(3))));
                string_0_sysvq0asl X60Qii_103 = dollarQ_6_Iubkifn_braz3ue8c(((NI64)(base_0 - IL64(6))));
                string_0_sysvq0asl X60Qii_104 = dollarQ_6_Iubkifn_braz3ue8c(((NI64)(X60Qii_82 + X60Qii_87)));
                string_0_sysvq0asl X60Qii_105 = dollarQ_6_Iubkifn_braz3ue8c(((NI64)(base_0 - IL64(1))));
                string_0_sysvq0asl X60Qii_106 = dollarQ_6_Iubkifn_braz3ue8c(((NI64)(((NI64)(X60Qii_82 + X60Qii_87)) + IL64(3))));
                string_0_sysvq0asl X60Qii_107 = dollarQ_6_Iubkifn_braz3ue8c(((NI64)(base_0 - IL64(6))));
                NI64 X60Qii_108 = len_4_sysvq0asl(X60Qii_68);
                NI64 X60Qii_109 = len_4_sysvq0asl(X60Qii_102);
                NI64 X60Qii_110 = len_4_sysvq0asl(X60Qii_103);
                NI64 X60Qii_111 = len_4_sysvq0asl(X60Qii_104);
                NI64 X60Qii_112 = len_4_sysvq0asl(X60Qii_105);
                NI64 X60Qii_113 = len_4_sysvq0asl(X60Qii_106);
                NI64 X60Qii_114 = len_4_sysvq0asl(X60Qii_107);
                string_0_sysvq0asl X60Qii_115 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(((NI64)(((NI64)(((NI64)(((NI64)(((NI64)(X60Qii_108 + X60Qii_109)) + X60Qii_110)) + X60Qii_111)) + X60Qii_112)) + X60Qii_113)) + X60Qii_114)) + IL64(36))));
                add_2_sysvq0asl((&X60Qii_115), (string_0_sysvq0asl){
                  .bytes_0 = 7142823858069847294ull, .more_0 = (&strlit_0_I9825531070888015371_dra68ls39)}
                );
                add_2_sysvq0asl((&X60Qii_115), X60Qii_68);
                add_2_sysvq0asl((&X60Qii_115), (string_0_sysvq0asl){
                  .bytes_0 = 21711220274897414ull, .more_0 = NIM_NIL}
                );
                add_2_sysvq0asl((&X60Qii_115), X60Qii_102);
                add_2_sysvq0asl((&X60Qii_115), (string_0_sysvq0asl){
                  .bytes_0 = 8193ull, .more_0 = NIM_NIL}
                );
                add_2_sysvq0asl((&X60Qii_115), X60Qii_103);
                add_2_sysvq0asl((&X60Qii_115), (string_0_sysvq0asl){
                  .bytes_0 = 4988930ull, .more_0 = NIM_NIL}
                );
                add_2_sysvq0asl((&X60Qii_115), X60Qii_104);
                add_2_sysvq0asl((&X60Qii_115), (string_0_sysvq0asl){
                  .bytes_0 = 8193ull, .more_0 = NIM_NIL}
                );
                add_2_sysvq0asl((&X60Qii_115), X60Qii_105);
                add_2_sysvq0asl((&X60Qii_115), (string_0_sysvq0asl){
                  .bytes_0 = 4988930ull, .more_0 = NIM_NIL}
                );
                add_2_sysvq0asl((&X60Qii_115), X60Qii_106);
                add_2_sysvq0asl((&X60Qii_115), (string_0_sysvq0asl){
                  .bytes_0 = 8193ull, .more_0 = NIM_NIL}
                );
                add_2_sysvq0asl((&X60Qii_115), X60Qii_107);
                add_2_sysvq0asl((&X60Qii_115), (string_0_sysvq0asl){
                  .bytes_0 = 68372160716805ull, .more_0 = NIM_NIL}
                );
                add_2_sysvq0asl((&(*d_4).parts_0), X60Qii_115);
                string_0_sysvq0asl X60Qii_116 = signed_0_dra68ls39(X60Qii_66);
                string_0_sysvq0asl X60Qii_117 = ampQ_3_sysvq0asl((string_0_sysvq0asl){
                  .bytes_0 = 7089066518586419966ull, .more_0 = (&strlit_0_I6098021035726628116_dra68ls39)}
                , X60Qii_68);
                text_0_dra68ls39(d_4, ((NI64)(((NI64)(((NI64)(X60Qii_64 + X60Qii_82)) / IL64(2))) + X60Qii_87)), ((NI64)(((NI64)(base_0 - X60Qii_86)) - IL64(3))), X60Qii_116, X60Qii_117, (string_0_sysvq0asl){
                  .bytes_0 = 28548151084936454ull, .more_0 = NIM_NIL}
                );
                nimStrDestroy(X60Qii_117);
                nimStrDestroy(X60Qii_116);
                nimStrDestroy(X60Qii_115);
                nimStrDestroy(X60Qii_107);
                nimStrDestroy(X60Qii_106);
                nimStrDestroy(X60Qii_105);
                nimStrDestroy(X60Qii_104);
                nimStrDestroy(X60Qii_103);
                nimStrDestroy(X60Qii_102);
                nimStrDestroy(X60Qii_101);
                nimStrDestroy(X60Qii_93);
                nimStrDestroy(X60Qii_92);
                nimStrDestroy(X60Qii_91);
                nimStrDestroy(X60Qii_90);
                nimStrDestroy(X60Qii_89);
                nimStrDestroy(X60Qii_88);
                nimStrDestroy(X60Qii_68);
                nimStrDestroy(X60Qii_67);}
              X60Qii_118: ;}
            X60Qii_61 = ((NI64)(X60Qii_61 + IL64(1)));}
          if (!(X60Qii_61 < X60Qx_217)) break;}}
      ;
      X60Qii_62: ;}
    XC2QXB4Qlx_1: ;
    if  (any_0) {
      {
        NI64* X60Qdesugar_1 = (&(*d_4).height_0);
        (*X60Qdesugar_1) = ((NI64)((*X60Qdesugar_1) + IL64(42)));}}
    ;}
  X60QL_215: ;
  seq_0_Iotb7mc_alg6wab0a shown_1 = newSeqUninit_0_I7whkjh1X60Qbody_0_dra68ls39(IL64(0));
  if  (n_6 <= (*o_6).maxMemory_0) {
    {
      {
        NI64 X60Qlf_31 = IL64(0);
        NI64 X60Qii_124 = X60Qlf_31;
        if  (X60Qii_124 < n_6) {
          while  (NIM_TRUE) {
            {
              {
                add_0_I8fahwb_ask5c81m5((&shown_1), X60Qii_124);}
              X60Qii_124 = ((NI64)(X60Qii_124 + IL64(1)));}
            if (!(X60Qii_124 < n_6)) break;}}
        ;
        X60Qii_125: ;}
      XC2QXB4Qlx_5: ;}}
  else {
    {
      NI64 half_0 = max_3_sysvq0asl(((NI64)IL64(12)), ((NI64)(((NI64)(((NI64)((*o_6).maxMemory_0 / IL64(2))) / ((NI64)IL64(12)))) * ((NI64)IL64(12)))));
      seq_0_Iotb7mc_alg6wab0a X60Qx_246 = newSeqUninit_0_I7whkjh1X60Qbody_0_dra68ls39(IL64(0));
      shown_1 = headAndTail_0_dra68ls39(n_6, half_0, X60Qx_246);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_246);}}
  ;
  NB8 stepped_0 = NIM_FALSE;
  NI64 y_2 = (*d_4).height_0;
  NI64 X60Qx_247 = len_3_I12oavy1_alg6wab0a(shown_1);
  {
    NI64 X60Qlf_33 = IL64(0);
    NI64 X60Qii_126 = X60Qlf_33;
    if  (X60Qii_126 < X60Qx_247) {
      while  (NIM_TRUE) {
        {
          {
            NI64* X60Qii_128 = getQ_8_Ii9b88kX60Qbody_0_dra68ls39((&shown_1), X60Qii_126);
            NI64 X60Qii_129 = (*X60Qii_128);
            {
              if  ((!(IL64(0) < X60Qii_126))) {
                {
                  goto X60Qii_131;}}
              ;
              {
                NI64* X60Qii_130 = getQ_8_Ii9b88kX60Qbody_0_dra68ls39((&shown_1), ((NI64)(X60Qii_126 - IL64(1))));
                if  (X60Qii_129 == ((NI64)((*X60Qii_130) + IL64(1)))) {
                  {
                    goto X60Qii_131;}}
                ;}
              text_0_dra68ls39(d_4, ((NI64)(((NI64)IL64(4)) + ((NI64)(((NI64)(((NI64)IL64(12)) * ((NI64)IL64(27)))) / IL64(2))))), ((NI64)(y_2 + IL64(12))), (string_0_sysvq0asl){
                .bytes_0 = 2928402947ull, .more_0 = NIM_NIL}
              , (string_0_sysvq0asl){
                .bytes_0 = 482804986628ull, .more_0 = NIM_NIL}
              , (string_0_sysvq0asl){
                .bytes_0 = 28548151084936454ull, .more_0 = NIM_NIL}
              );
              y_2 = ((NI64)(y_2 + IL64(18)));}
            X60Qii_131: ;
            NI64 X60Qii_132 = ((NI64)(((NI64)IL64(4)) + ((NI64)(((NI64)(X60Qii_126 % ((NI64)IL64(12)))) * ((NI64)IL64(27))))));
            string_0_sysvq0asl X60Qii_133 = (string_0_sysvq0asl){
              .bytes_0 = 435610216708ull, .more_0 = NIM_NIL}
            ;
            NB8* X60Qii_134 = getQ_8_Ist65uy_cpuy20tdr1((&used_0), X60Qii_129);
            if  ((*X60Qii_134)) {
              {
                NF64 X60Qii_135 = number_0_dra68ls39((&(*s_5).memory_0), X60Qii_129);
                NI64 X60Qii_136 = level_0_dra68ls39(X60Qii_135, lo_2, hi_2);
                string_0_sysvq0asl X60Qii_137 = dollarQ_6_Iubkifn_braz3ue8c(X60Qii_136);
                nimStrDestroy(X60Qii_133);
                X60Qii_133 = ampQ_3_sysvq0asl((string_0_sysvq0asl){
                  .bytes_0 = 32686717281072134ull, .more_0 = NIM_NIL}
                , X60Qii_137);
                nimStrDestroy(X60Qii_137);}}
            else {
              {
                stepped_0 = NIM_TRUE;}}
            ;
            {
              NI64 X60Qii_138 = len_3_I9hktyf_con0ljxz8((*d_4).markedAt_0);
              if  ((!(X60Qii_129 < X60Qii_138))) {
                {
                  goto X60Qii_140;}}
              ;
              {
                NB8* X60Qii_139 = getQ_8_Ist65uy_cpuy20tdr1((&(*d_4).markedAt_0), X60Qii_129);
                if  ((!(*X60Qii_139))) {
                  {
                    goto X60Qii_140;}}
                ;}
              add_2_sysvq0asl((&X60Qii_133), (string_0_sysvq0asl){
                .bytes_0 = 465558511620ull, .more_0 = NIM_NIL}
              );}
            X60Qii_140: ;
            string_0_sysvq0asl X60Qii_141 = label_0_dra68ls39((&(*s_5).memory_0), X60Qii_129);
            tile_0_dra68ls39(d_4, X60Qii_132, y_2, ((NI64)(((NI64)IL64(27)) - IL64(2))), X60Qii_141, X60Qii_133, (string_0_sysvq0asl){
              .bytes_0 = 0ull, .more_0 = NIM_NIL}
            );
            string_0_sysvq0asl X60Qii_142 = dollarQ_6_Iubkifn_braz3ue8c(X60Qii_129);
            text_0_dra68ls39(d_4, ((NI64)(X60Qii_132 + ((NI64)(((NI64)(((NI64)IL64(27)) - IL64(2))) / IL64(2))))), ((NI64)(((NI64)(y_2 + ((NI64)IL64(27)))) + IL64(7))), X60Qii_142, (string_0_sysvq0asl){
              .bytes_0 = 1936683011ull, .more_0 = NIM_NIL}
            , (string_0_sysvq0asl){
              .bytes_0 = 28548151084936454ull, .more_0 = NIM_NIL}
            );
            {
              if  (((NI64)(X60Qii_126 % ((NI64)IL64(12)))) == ((NI64)(((NI64)IL64(12)) - IL64(1)))) {
                {
                  goto X60Qii_144;}}
              ;
              {
                NI64 X60Qii_143 = len_3_I12oavy1_alg6wab0a(shown_1);
                if  ((!(X60Qii_126 == ((NI64)(X60Qii_143 - IL64(1)))))) {
                  {
                    goto X60Qii_145;}}
                ;}
              X60Qii_144: ;
              y_2 = ((NI64)(((NI64)(y_2 + ((NI64)IL64(27)))) + IL64(12)));}
            X60Qii_145: ;
            nimStrDestroy(X60Qii_142);
            nimStrDestroy(X60Qii_141);
            nimStrDestroy(X60Qii_133);}
          X60Qii_126 = ((NI64)(X60Qii_126 + IL64(1)));}
        if (!(X60Qii_126 < X60Qx_247)) break;}}
    ;
    X60Qii_127: ;}
  XC2QXB4Qlx_7: ;
  (*d_4).height_0 = y_2;
  if  (stepped_0) {
    {
      add_0_Ig6072n_cmdqs323n1(notes_1, (string_0_sysvq0asl){
        .bytes_0 = 4213524749284109822ull, .more_0 = (&strlit_0_I8528989394380909377_dra68ls39)}
      );}}
  ;
  NI64 X60Qx_263 = len_3_I12oavy1_alg6wab0a(shown_1);
  if  (X60Qx_263 < n_6) {
    {
      string_0_sysvq0asl X60Qdc_67 = runsText_0_dra68ls39(shown_1);
      string_0_sysvq0asl X60Qdc_68 = dollarQ_6_Iubkifn_braz3ue8c(n_6);
      NI64 X60Qx_264 = len_4_sysvq0asl(X60Qdc_67);
      NI64 X60Qx_265 = len_4_sysvq0asl(X60Qdc_68);
      string_0_sysvq0asl X60Qdc_69 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qx_264 + X60Qx_265)) + IL64(28))));
      add_2_sysvq0asl((&X60Qdc_69), (string_0_sysvq0asl){
        .bytes_0 = 4213524749284109822ull, .more_0 = (&strlit_0_I5286501624013613048_dra68ls39)}
      );
      add_2_sysvq0asl((&X60Qdc_69), X60Qdc_67);
      add_2_sysvq0asl((&X60Qdc_69), (string_0_sysvq0asl){
        .bytes_0 = 139157512196ull, .more_0 = NIM_NIL}
      );
      add_2_sysvq0asl((&X60Qdc_69), X60Qdc_68);
      add_2_sysvq0asl((&X60Qdc_69), (string_0_sysvq0asl){
        .bytes_0 = 8242748838077604094ull, .more_0 = (&strlit_0_I2758615317579496807_dra68ls39)}
      );
      string_0_sysvq0asl X60Qtmp_22 = X60Qdc_69;
      add_0_Ig6072n_cmdqs323n1((&(*d_4).musts_0), X60Qtmp_22);
      nimStrDestroy(X60Qdc_68);
      nimStrDestroy(X60Qdc_67);}}
  ;
  NI64 X60Qx_266 = len_3_I12oavy1_alg6wab0a((*s_5).shape_0);
  if  (IL64(0) < X60Qx_266) {
    {
      string_0_sysvq0asl X60Qdc_70 = tupleText_0_dra68ls39((*s_5).strides_0);
      string_0_sysvq0asl X60Qdc_71 = dollarQ_6_Iubkifn_braz3ue8c((*s_5).offset_0);
      NI64 X60Qx_267 = len_4_sysvq0asl(X60Qdc_70);
      NI64 X60Qx_268 = len_4_sysvq0asl(X60Qdc_71);
      string_0_sysvq0asl X60Qdc_72 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qx_267 + X60Qx_268)) + IL64(25))));
      add_2_sysvq0asl((&X60Qdc_72), (string_0_sysvq0asl){
        .bytes_0 = 8315162691064067070ull, .more_0 = (&strlit_0_I7660991017256555843_dra68ls39)}
      );
      add_2_sysvq0asl((&X60Qdc_72), X60Qdc_70);
      add_2_sysvq0asl((&X60Qdc_72), (string_0_sysvq0asl){
        .bytes_0 = 8390876208520244478ull, .more_0 = (&strlit_0_I9007181033407956696_dra68ls39)}
      );
      add_2_sysvq0asl((&X60Qdc_72), X60Qdc_71);
      text_0_dra68ls39(d_4, ((NI64)IL64(4)), ((NI64)((*d_4).height_0 + IL64(9))), X60Qdc_72, (string_0_sysvq0asl){
        .bytes_0 = 1650551811ull, .more_0 = NIM_NIL}
      , (string_0_sysvq0asl){
        .bytes_0 = 128034610115333ull, .more_0 = NIM_NIL}
      );
      NI64* X60Qdesugar_2 = (&(*d_4).height_0);
      (*X60Qdesugar_2) = ((NI64)((*X60Qdesugar_2) + IL64(14)));
      nimStrDestroy(X60Qdc_72);
      nimStrDestroy(X60Qdc_71);
      nimStrDestroy(X60Qdc_70);}}
  ;
  eQdestroy_1_Iez2nr5_alg6wab0a(shown_1);
  nimStrDestroy(X60Qdc_49);
  nimStrDestroy(X60Qdc_48);
  nimStrDestroy(X60Qx_212);
  nimStrDestroy(X60Qdc_47);
  eQdestroy_1_I7a20g9_con0ljxz8(used_0);}
Plan_0_dra68ls39 plan_0_dra68ls39(Strided_0_dra68ls39* s_6, DrawOptions_0_dra68ls39* o_7, NI64 avail_0){
  Plan_0_dra68ls39 result_37;
  eQwasmovedQ_SX50lanX2e0X2edra68ls39_0_dra68ls39((&result_37));
  NI64 n_7 = len_3_I12oavy1_alg6wab0a((*s_6).shape_0);
  NB8 X60Qx_269;
  if  ((!((*o_7).look_0 == IL64(2)))) {
    goto XC2QXB4Qcl_3;}
  ;
  XC2QXB4Qcz_4: ;
  if  ((!(IL64(1) <= n_7))) {
    goto XC2QXB4Qcl_3;}
  ;
  XC2QXB4Qct_1: ;
  {
    NI64* X60Qx_270 = getQ_8_Ii9b88kX60Qbody_0_dra68ls39((&(*s_6).shape_0), ((NI64)(n_7 - IL64(1))));
    X60Qx_269 = (IL64(3) <= (*X60Qx_270));}
  goto XC2QXB4Qce_2;
  XC2QXB4Qcl_3: ;
  {
    X60Qx_269 = NIM_FALSE;}
  XC2QXB4Qce_2: ;
  NB8 pixel_0 = X60Qx_269;
  NI64 X60Qx_271;
  if  (pixel_0) {
    {
      X60Qx_271 = ((NI64)(n_7 - IL64(1)));}}
  else {
    {
      X60Qx_271 = n_7;}}
  ;
  NI64 g_1 = X60Qx_271;
  NI64 last_1 = g_1;
  if  (IL64(4) < g_1) {
    {
      g_1 = IL64(4);}}
  ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_272 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
    .a = {
      IL64(0)}}
  );
  seq_0_Iotb7mc_alg6wab0a X60Qx_273 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
    .a = {
      IL64(0)}}
  );
  seq_0_Iotb7mc_alg6wab0a X60Qx_274 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
    .a = {
      IL64(0)}}
  );
  seq_0_Iotb7mc_alg6wab0a X60Qx_275 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
    .a = {
      IL64(0)}}
  );
  seq_0_Iotb7mc_alg6wab0a X60Qtmp_23 = X60Qx_272;
  eQwasMoved_1_Ia0kll01_alg6wab0a((&X60Qx_272));
  seq_0_Iotb7mc_alg6wab0a X60Qtmp_24 = X60Qx_273;
  eQwasMoved_1_Ia0kll01_alg6wab0a((&X60Qx_273));
  seq_0_Iotb7mc_alg6wab0a X60Qtmp_25 = X60Qx_274;
  eQwasMoved_1_Ia0kll01_alg6wab0a((&X60Qx_274));
  seq_0_Iotb7mc_alg6wab0a X60Qtmp_26 = X60Qx_275;
  eQwasMoved_1_Ia0kll01_alg6wab0a((&X60Qx_275));
  result_37 = (Plan_0_dra68ls39){
    .g_0 = g_1, .first_0 = ((NI64)(last_1 - g_1)), .cols_0 = IL64(1), .rows_0 = IL64(1), .grids_0 = IL64(1), .lines_0 = IL64(1), .cs_0 = X60Qtmp_23, .rs_0 = X60Qtmp_24, .gs_0 = X60Qtmp_25, .ls_0 = X60Qtmp_26, .perLine_0 = IL64(1), .t_0 = ((NI64)IL64(27)), .inner_0 = ((NI64)(((NI64)IL64(27)) - IL64(2))), .numbers_0 = NIM_FALSE}
  ;
  if  (IL64(1) <= g_1) {
    {
      NI64* X60Qx_276 = getQ_8_Ii9b88kX60Qbody_0_dra68ls39((&(*s_6).shape_0), ((NI64)(last_1 - IL64(1))));
      result_37.cols_0 = (*X60Qx_276);}}
  ;
  if  (IL64(2) <= g_1) {
    {
      NI64* X60Qx_277 = getQ_8_Ii9b88kX60Qbody_0_dra68ls39((&(*s_6).shape_0), ((NI64)(last_1 - IL64(2))));
      result_37.rows_0 = (*X60Qx_277);}}
  ;
  if  (IL64(3) <= g_1) {
    {
      NI64* X60Qx_278 = getQ_8_Ii9b88kX60Qbody_0_dra68ls39((&(*s_6).shape_0), ((NI64)(last_1 - IL64(3))));
      result_37.grids_0 = (*X60Qx_278);}}
  ;
  if  (IL64(4) <= g_1) {
    {
      NI64* X60Qx_279 = getQ_8_Ii9b88kX60Qbody_0_dra68ls39((&(*s_6).shape_0), ((NI64)(last_1 - IL64(4))));
      result_37.lines_0 = (*X60Qx_279);}}
  ;
  NI64 dc_0 = min_3_sysvq0asl(result_37.cols_0, IL64(96));
  NI64 dr_0 = min_3_sysvq0asl(result_37.rows_0, IL64(96));
  NI64 dg_0 = min_3_sysvq0asl(result_37.grids_0, IL64(12));
  NI64 dl_0 = min_3_sysvq0asl(result_37.lines_0, IL64(6));
  if  ((*o_7).maxTiles_0 < ((NI64)(((NI64)(((NI64)(dc_0 * dr_0)) * dg_0)) * dl_0))) {
    while  (NIM_TRUE) {
      {
        if  ((!(IL64(2) < dg_0))) {
          goto XC2QXB4Qcl_9;}
        ;
        XC2QXB4Qcz_10: ;
        if  ((!(dl_0 <= dg_0))) {
          goto XC2QXB4Qcl_9;}
        ;
        XC2QXB4Qct_7: ;
        {
          dg_0 = ((NI64)(((NI64)(dg_0 + IL64(1))) / IL64(2)));}
        goto XC2QXB4Qce_8;
        XC2QXB4Qcl_9: ;
        {
          if  (IL64(2) < dl_0) {
            {
              dl_0 = ((NI64)(((NI64)(dl_0 + IL64(1))) / IL64(2)));}}
          else {
            {
              if  (dc_0 <= dr_0) {
                {
                  dr_0 = ((NI64)(((NI64)(dr_0 + IL64(1))) / IL64(2)));}}
              else {
                {
                  dc_0 = ((NI64)(((NI64)(dc_0 + IL64(1))) / IL64(2)));}}
              ;}}
          ;}
        XC2QXB4Qce_8: ;}
      if (!((*o_7).maxTiles_0 < ((NI64)(((NI64)(((NI64)(dc_0 * dr_0)) * dg_0)) * dl_0)))) break;}}
  ;
  XC2QXB4Qlx_5: ;
  seq_0_Iotb7mc_alg6wab0a X60Qx_280 = chosen_0_dra68ls39((&(*o_7)), ((NI64)(last_1 - IL64(1))), result_37.cols_0, dc_0);
  seq_0_Iotb7mc_alg6wab0a* X60Qlhs_27 = (&result_37.cs_0);
  seq_0_Iotb7mc_alg6wab0a X60Qlhs_28 = X60Qx_280;
  eQwasMoved_1_Ia0kll01_alg6wab0a((&X60Qx_280));
  eQdestroy_1_Iez2nr5_alg6wab0a((*X60Qlhs_27));
  (*X60Qlhs_27) = X60Qlhs_28;
  seq_0_Iotb7mc_alg6wab0a X60Qx_281 = chosen_0_dra68ls39((&(*o_7)), ((NI64)(last_1 - IL64(2))), result_37.rows_0, dr_0);
  seq_0_Iotb7mc_alg6wab0a* X60Qlhs_29 = (&result_37.rs_0);
  seq_0_Iotb7mc_alg6wab0a X60Qlhs_30 = X60Qx_281;
  eQwasMoved_1_Ia0kll01_alg6wab0a((&X60Qx_281));
  eQdestroy_1_Iez2nr5_alg6wab0a((*X60Qlhs_29));
  (*X60Qlhs_29) = X60Qlhs_30;
  seq_0_Iotb7mc_alg6wab0a X60Qx_282 = chosen_0_dra68ls39((&(*o_7)), ((NI64)(last_1 - IL64(3))), result_37.grids_0, dg_0);
  seq_0_Iotb7mc_alg6wab0a* X60Qlhs_31 = (&result_37.gs_0);
  seq_0_Iotb7mc_alg6wab0a X60Qlhs_32 = X60Qx_282;
  eQwasMoved_1_Ia0kll01_alg6wab0a((&X60Qx_282));
  eQdestroy_1_Iez2nr5_alg6wab0a((*X60Qlhs_31));
  (*X60Qlhs_31) = X60Qlhs_32;
  seq_0_Iotb7mc_alg6wab0a X60Qx_283 = chosen_0_dra68ls39((&(*o_7)), ((NI64)(last_1 - IL64(4))), result_37.lines_0, dl_0);
  seq_0_Iotb7mc_alg6wab0a* X60Qlhs_33 = (&result_37.ls_0);
  seq_0_Iotb7mc_alg6wab0a X60Qlhs_34 = X60Qx_283;
  eQwasMoved_1_Ia0kll01_alg6wab0a((&X60Qx_283));
  eQdestroy_1_Iez2nr5_alg6wab0a((*X60Qlhs_33));
  (*X60Qlhs_33) = X60Qlhs_34;
  NI64 X60Qx_284 = len_3_I12oavy1_alg6wab0a(result_37.gs_0);
  result_37.perLine_0 = X60Qx_284;
  NI64 X60Qx_285 = len_3_I12oavy1_alg6wab0a(result_37.cs_0);
  NI64 cols_0 = max_3_sysvq0asl(X60Qx_285, IL64(1));
  NI64 X60Qx_286 = gaps_0_dra68ls39(result_37.cs_0);
  NI64 X60Qx_287;
  NI64 X60Qx_288 = len_3_I12oavy1_alg6wab0a(result_37.rs_0);
  if  (X60Qx_288 < result_37.rows_0) {
    {
      X60Qx_287 = IL64(20);}}
  else {
    {
      X60Qx_287 = IL64(0);}}
  ;
  NI64 lost_0 = ((NI64)(((NI64)(X60Qx_286 * ((NI64)IL64(14)))) + X60Qx_287));
  NI64 X60Qx_289 = max_3_sysvq0asl(result_37.perLine_0, IL64(1));
  NI64 X60Qxc_4 = nimCheckDiv(((NI64)((NI64)(X60Qx_289 * cols_0))));
  NI64 t_1 = min_3_sysvq0asl(((NI64)IL64(27)), ((NI64)_Qlengc_sdiv64(((NI64)(((NI64)(avail_0 - ((NI64)(((NI64)(result_37.perLine_0 - IL64(1))) * ((NI64)IL64(8)))))) - ((NI64)(result_37.perLine_0 * lost_0)))), ((NI64)X60Qxc_4))));
  if  (g_1 == IL64(3)) {
    {
      while  (NIM_TRUE) {
        NI64 X60Qx_292 = min_3_sysvq0asl((*o_7).minTile_0, ((NI64)IL64(27)));
        if  ((!(t_1 < X60Qx_292))) {
          {
            goto X60QL_291;}}
        ;
        if  (IL64(1) < result_37.perLine_0) {
          {
            goto X60QL_290;}}
        ;
        X60QL_291: ;
        goto XC2QXB4Qlx_11;
        X60QL_290: ;
        result_37.perLine_0 = ((NI64)(((NI64)(result_37.perLine_0 + IL64(1))) / IL64(2)));
        NI64 X60Qxc_5 = nimCheckDiv(((NI64)((NI64)(result_37.perLine_0 * cols_0))));
        t_1 = min_3_sysvq0asl(((NI64)IL64(27)), ((NI64)_Qlengc_sdiv64(((NI64)(((NI64)(avail_0 - ((NI64)(((NI64)(result_37.perLine_0 - IL64(1))) * ((NI64)IL64(8)))))) - ((NI64)(result_37.perLine_0 * lost_0)))), ((NI64)X60Qxc_5))));}
      XC2QXB4Qlx_11: ;}}
  ;
  if  (t_1 < IL64(2)) {
    {
      t_1 = IL64(2);}}
  ;
  result_37.t_0 = t_1;
  NI64 X60Qx_293;
  if  (IL64(20) <= t_1) {
    {
      X60Qx_293 = ((NI64)(t_1 - IL64(2)));}}
  else {
    {
      if  (IL64(8) <= t_1) {
        {
          X60Qx_293 = ((NI64)(t_1 - IL64(1)));}}
      else {
        {
          X60Qx_293 = t_1;}}
      ;}}
  ;
  result_37.inner_0 = X60Qx_293;
  NB8 X60Qx_294;
  if  ((!(IL64(20) <= t_1))) {
    goto XC2QXB4Qcl_15;}
  ;
  XC2QXB4Qcz_16: ;
  if  (pixel_0) {
    goto XC2QXB4Qcl_15;}
  ;
  XC2QXB4Qct_13: ;
  {
    X60Qx_294 = (*o_7).numbers_0;}
  goto XC2QXB4Qce_14;
  XC2QXB4Qcl_15: ;
  {
    X60Qx_294 = NIM_FALSE;}
  XC2QXB4Qce_14: ;
  result_37.numbers_0 = X60Qx_294;
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_283);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_282);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_281);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_280);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_275);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_274);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_273);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_272);
  return result_37;}
NI64 drawGrid_0_dra68ls39(Drawing_0_dra68ls39* d_5, Strided_0_dra68ls39* s_7, DrawOptions_0_dra68ls39* o_8, NF64 lo_3, NF64 hi_3, NI64 x0_0, NI64 avail_1, NB8 centre_0, seq_0_Ixdx2fh1_alg6wab0a* notes_2){
  NI64 result_38;
  NI64 n_8 = len_3_I12oavy1_alg6wab0a((*s_7).shape_0);
  NB8 arrows_2 = (*o_8).arrows_0;
  NI64 X60Qx_295;
  if  ((!arrows_2)) {
    goto XC2QXB4Qcl_3;}
  ;
  XC2QXB4Qcz_4: ;
  if  ((!(IL64(2) <= n_8))) {
    goto XC2QXB4Qcl_3;}
  ;
  XC2QXB4Qct_1: ;
  {
    X60Qx_295 = IL64(24);}
  goto XC2QXB4Qce_2;
  XC2QXB4Qcl_3: ;
  {
    X60Qx_295 = IL64(0);}
  XC2QXB4Qce_2: ;
  NI64 padLeft_0 = X60Qx_295;
  Plan_0_dra68ls39 p_2 = plan_0_dra68ls39((&(*s_7)), (&(*o_8)), ((NI64)(avail_1 - padLeft_0)));
  NI64 g_2 = p_2.g_0;
  NI64 axCols_0 = ((NI64)(((NI64)(p_2.first_0 + g_2)) - IL64(1)));
  NI64 axRows_0 = ((NI64)(((NI64)(p_2.first_0 + g_2)) - IL64(2)));
  NI64 axGrids_0 = ((NI64)(((NI64)(p_2.first_0 + g_2)) - IL64(3)));
  NI64 axLines_0 = ((NI64)(((NI64)(p_2.first_0 + g_2)) - IL64(4)));
  NB8 X60Qx_296;
  if  ((!((*o_8).look_0 == IL64(2)))) {
    goto XC2QXB4Qcl_7;}
  ;
  XC2QXB4Qcz_8: ;
  if  ((!(IL64(1) <= n_8))) {
    goto XC2QXB4Qcl_7;}
  ;
  XC2QXB4Qct_5: ;
  {
    NI64* X60Qx_297 = getQ_8_Ii9b88kX60Qbody_0_dra68ls39((&(*s_7).shape_0), ((NI64)(n_8 - IL64(1))));
    X60Qx_296 = (IL64(3) <= (*X60Qx_297));}
  goto XC2QXB4Qce_6;
  XC2QXB4Qcl_7: ;
  {
    X60Qx_296 = NIM_FALSE;}
  XC2QXB4Qce_6: ;
  NB8 pixel_1 = X60Qx_296;
  seq_0_Iotb7mc_alg6wab0a xs_0 = places_0_dra68ls39(p_2.cs_0, p_2.t_0);
  seq_0_Iotb7mc_alg6wab0a ys_0 = places_0_dra68ls39(p_2.rs_0, p_2.t_0);
  NI64 X60Qx_298 = len_3_I12oavy1_alg6wab0a(p_2.cs_0);
  NB8 colsCut_0 = (X60Qx_298 < p_2.cols_0);
  NI64 X60Qx_299 = len_3_I12oavy1_alg6wab0a(p_2.rs_0);
  NB8 rowsCut_0 = (X60Qx_299 < p_2.rows_0);
  NI64 X60Qx_300 = len_3_I12oavy1_alg6wab0a(p_2.cs_0);
  NI64 X60Qx_301 = gaps_0_dra68ls39(p_2.cs_0);
  NI64 X60Qx_302;
  if  (rowsCut_0) {
    {
      X60Qx_302 = IL64(20);}}
  else {
    {
      X60Qx_302 = IL64(0);}}
  ;
  NI64 gridW_0 = ((NI64)(((NI64)(((NI64)(X60Qx_300 * p_2.t_0)) + ((NI64)(X60Qx_301 * ((NI64)IL64(14)))))) + X60Qx_302));
  NI64 X60Qx_303 = len_3_I12oavy1_alg6wab0a(p_2.rs_0);
  NI64 X60Qx_304 = gaps_0_dra68ls39(p_2.rs_0);
  NI64 X60Qx_305;
  if  (colsCut_0) {
    {
      X60Qx_305 = IL64(10);}}
  else {
    {
      X60Qx_305 = IL64(0);}}
  ;
  NI64 gridH_0 = ((NI64)(((NI64)(((NI64)(X60Qx_303 * p_2.t_0)) + ((NI64)(X60Qx_304 * ((NI64)IL64(14)))))) + X60Qx_305));
  NI64 across_0 = ((NI64)(((NI64)(p_2.perLine_0 * gridW_0)) + ((NI64)(((NI64)(p_2.perLine_0 - IL64(1))) * ((NI64)IL64(8))))));
  NI64 left_0 = ((NI64)(x0_0 + padLeft_0));
  if  ((!centre_0)) {
    goto XC2QXB4Qce_10;}
  ;
  XC2QXB4Qcz_11: ;
  if  ((!(across_0 < ((NI64)(avail_1 - padLeft_0))))) {
    goto XC2QXB4Qce_10;}
  ;
  XC2QXB4Qct_9: ;
  {
    left_0 = ((NI64)(left_0 + ((NI64)(((NI64)(((NI64)(avail_1 - padLeft_0)) - across_0)) / IL64(2)))));}
  XC2QXB4Qce_10: ;
  NI64 X60Qx_306;
  if  ((!arrows_2)) {
    goto XC2QXB4Qcl_14;}
  ;
  XC2QXB4Qcz_15: ;
  if  ((!(IL64(1) <= g_2))) {
    goto XC2QXB4Qcl_14;}
  ;
  XC2QXB4Qct_12: ;
  {
    X60Qx_306 = IL64(16);}
  goto XC2QXB4Qce_13;
  XC2QXB4Qcl_14: ;
  {
    X60Qx_306 = IL64(0);}
  XC2QXB4Qce_13: ;
  NI64 padTop_0 = X60Qx_306;
  NI64 X60Qx_307;
  if  (IL64(3) <= g_2) {
    {
      X60Qx_307 = IL64(13);}}
  else {
    {
      X60Qx_307 = IL64(0);}}
  ;
  NI64 caption_0 = X60Qx_307;
  NI64 X60Qx_308;
  if  (IL64(4) <= g_2) {
    {
      X60Qx_308 = IL64(15);}}
  else {
    {
      X60Qx_308 = IL64(0);}}
  ;
  NI64 heading_0 = X60Qx_308;
  NI64 X60Qx_309;
  if  (g_2 == IL64(3)) {
    {
      NI64 X60Qx_310 = len_3_I12oavy1_alg6wab0a(p_2.gs_0);
      NI64 X60Qxc_6 = nimCheckDiv(((NI64)p_2.perLine_0));
      X60Qx_309 = ((NI64)_Qlengc_sdiv64(((NI64)(((NI64)(X60Qx_310 + p_2.perLine_0)) - IL64(1))), ((NI64)X60Qxc_6)));}}
  else {
    {
      NI64 X60Qx_311 = len_3_I12oavy1_alg6wab0a(p_2.ls_0);
      X60Qx_309 = X60Qx_311;}}
  ;
  NI64 gridLines_0 = X60Qx_309;
  NI64 lineH_0 = ((NI64)(((NI64)(((NI64)(heading_0 + caption_0)) + gridH_0)) + IL64(8)));
  NI64 top_0 = ((NI64)((*d_5).height_0 + padTop_0));
  {
    if  ((!arrows_2)) {
      {
        goto X60QL_312;}}
    ;
    if  ((!(IL64(1) <= g_2))) {
      {
        goto X60QL_312;}}
    ;
    {
      NI64 X60Qx_313 = len_3_I12oavy1_alg6wab0a(p_2.cs_0);
      if  ((!(IL64(0) < X60Qx_313))) {
        {
          goto X60QL_312;}}
      ;}
    string_0_sysvq0asl X60Qx_314 = dollarQ_6_Iubkifn_braz3ue8c(((NI64)(axCols_0 % IL64(3))));
    string_0_sysvq0asl class_5 = ampQ_3_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 7889154ull, .more_0 = NIM_NIL}
    , X60Qx_314);
    NI64 y_3 = ((NI64)(top_0 - IL64(7)));
    NI64 reach_0 = min_3_sysvq0asl(((NI64)(gridW_0 - IL64(2))), IL64(40));
    arrow_0_dra68ls39(d_5, left_0, y_3, ((NI64)(left_0 + reach_0)), y_3, class_5);
    string_0_sysvq0asl X60Qx_315 = axisName_0_dra68ls39((&(*o_8)), axCols_0);
    string_0_sysvq0asl X60Qx_316 = ampQ_3_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 9115369825919238ull, .more_0 = NIM_NIL}
    , class_5);
    text_0_dra68ls39(d_5, ((NI64)(((NI64)(left_0 + reach_0)) + IL64(4))), ((NI64)(y_3 + IL64(4))), X60Qx_315, X60Qx_316, (string_0_sysvq0asl){
      .bytes_0 = 128034610115333ull, .more_0 = NIM_NIL}
    );
    nimStrDestroy(X60Qx_316);
    nimStrDestroy(X60Qx_315);
    nimStrDestroy(class_5);
    nimStrDestroy(X60Qx_314);}
  X60QL_312: ;
  {
    if  ((!arrows_2)) {
      {
        goto X60QL_317;}}
    ;
    if  ((!(IL64(2) <= g_2))) {
      {
        goto X60QL_317;}}
    ;
    {
      NI64 X60Qx_318 = len_3_I12oavy1_alg6wab0a(p_2.rs_0);
      if  ((!(IL64(0) < X60Qx_318))) {
        {
          goto X60QL_317;}}
      ;}
    string_0_sysvq0asl X60Qx_319 = dollarQ_6_Iubkifn_braz3ue8c(((NI64)(axRows_0 % IL64(3))));
    string_0_sysvq0asl class_6 = ampQ_3_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 7889154ull, .more_0 = NIM_NIL}
    , X60Qx_319);
    NI64 y_4 = ((NI64)(((NI64)(top_0 + heading_0)) + caption_0));
    NI64 reach_1 = min_3_sysvq0asl(((NI64)(gridH_0 - IL64(2))), IL64(40));
    arrow_0_dra68ls39(d_5, ((NI64)(left_0 - IL64(9))), y_4, ((NI64)(left_0 - IL64(9))), ((NI64)(y_4 + reach_1)), class_6);
    string_0_sysvq0asl X60Qdc_73 = dollarQ_6_Iubkifn_braz3ue8c(((NI64)(left_0 - IL64(14))));
    NI64 X60Qx_320 = max_3_sysvq0asl(((NI64)(reach_1 / IL64(2))), IL64(17));
    string_0_sysvq0asl X60Qdc_74 = dollarQ_6_Iubkifn_braz3ue8c(((NI64)(y_4 + X60Qx_320)));
    string_0_sysvq0asl X60Qdc_75 = axisName_0_dra68ls39((&(*o_8)), axRows_0);
    NI64 X60Qx_321 = len_4_sysvq0asl(class_6);
    NI64 X60Qx_322 = len_4_sysvq0asl(X60Qdc_73);
    NI64 X60Qx_323 = len_4_sysvq0asl(X60Qdc_74);
    NI64 X60Qx_324 = len_4_sysvq0asl(X60Qdc_75);
    string_0_sysvq0asl X60Qdc_76 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(((NI64)(((NI64)(X60Qx_321 + X60Qx_322)) + X60Qx_323)) + X60Qx_324)) + IL64(86))));
    add_2_sysvq0asl((&X60Qdc_76), (string_0_sysvq0asl){
      .bytes_0 = 7142837069456620798ull, .more_0 = (&strlit_0_I7453655392030812643_dra68ls39)}
    );
    add_2_sysvq0asl((&X60Qdc_76), class_6);
    add_2_sysvq0asl((&X60Qdc_76), (string_0_sysvq0asl){
      .bytes_0 = 3275375206140486398ull, .more_0 = (&strlit_0_I5667475679575432203_dra68ls39)}
    );
    add_2_sysvq0asl((&X60Qdc_76), X60Qdc_73);
    add_2_sysvq0asl((&X60Qdc_76), (string_0_sysvq0asl){
      .bytes_0 = 8193ull, .more_0 = NIM_NIL}
    );
    add_2_sysvq0asl((&X60Qdc_76), X60Qdc_74);
    add_2_sysvq0asl((&X60Qdc_76), (string_0_sysvq0asl){
      .bytes_0 = 8386112003145476606ull, .more_0 = (&strlit_0_I2895125455851842620_dra68ls39)}
    );
    add_2_sysvq0asl((&X60Qdc_76), X60Qdc_75);
    add_2_sysvq0asl((&X60Qdc_76), (string_0_sysvq0asl){
      .bytes_0 = 4500354304786250759ull, .more_0 = NIM_NIL}
    );
    add_2_sysvq0asl((&(*d_5).parts_0), X60Qdc_76);
    nimStrDestroy(X60Qdc_76);
    nimStrDestroy(X60Qdc_75);
    nimStrDestroy(X60Qdc_74);
    nimStrDestroy(X60Qdc_73);
    nimStrDestroy(class_6);
    nimStrDestroy(X60Qx_319);}
  X60QL_317: ;
  {
    NI64 X60Qlf_35 = IL64(0);
    NI64 X60Qii_146 = X60Qlf_35;
    if  (X60Qii_146 < gridLines_0) {
      while  (NIM_TRUE) {
        {
          {
            NI64 X60Qii_148 = ((NI64)(top_0 + ((NI64)(X60Qii_146 * lineH_0))));
            if  (IL64(4) <= g_2) {
              {
                NI64* X60Qii_149 = getQ_8_Ii9b88k_ans73xenm((&p_2.ls_0), X60Qii_146);
                string_0_sysvq0asl X60Qii_150 = stepName_0_dra68ls39((&(*o_8)), axLines_0, (*X60Qii_149));
                string_0_sysvq0asl X60Qii_151;
                nimStrWasMoved((&X60Qii_151));
                if  (arrows_2) {
                  {
                    string_0_sysvq0asl X60Qii_152 = dollarQ_6_Iubkifn_braz3ue8c(((NI64)(axLines_0 % IL64(3))));
                    string_0_sysvq0asl X60Qii_153 = ampQ_3_sysvq0asl((string_0_sysvq0asl){
                      .bytes_0 = 2019631107ull, .more_0 = NIM_NIL}
                    , X60Qii_152);
                    X60Qii_151 = X60Qii_153;
                    nimStrDestroy(X60Qii_152);}}
                else {
                  {
                    X60Qii_151 = (string_0_sysvq0asl){
                      .bytes_0 = 0ull, .more_0 = NIM_NIL}
                    ;}}
                ;
                string_0_sysvq0asl X60Qii_154 = ampQ_3_sysvq0asl((string_0_sysvq0asl){
                  .bytes_0 = 7956009103306875902ull, .more_0 = (&strlit_0_I711766301507784251_dra68ls39)}
                , X60Qii_151);
                text_0_dra68ls39(d_5, left_0, ((NI64)(X60Qii_148 + IL64(11))), X60Qii_150, X60Qii_154, (string_0_sysvq0asl){
                  .bytes_0 = 128034610115333ull, .more_0 = NIM_NIL}
                );
                nimStrDestroy(X60Qii_154);
                nimStrDestroy(X60Qii_151);
                nimStrDestroy(X60Qii_150);}}
            ;
            if  (IL64(3) <= g_2) {
              {
                {
                  NI64 X60Qlf_37 = IL64(0);
                  NI64 X60Qii_168 = X60Qlf_37;
                  if  (X60Qii_168 < p_2.perLine_0) {
                    while  (NIM_TRUE) {
                      {
                        {
                          NI64 X60Qii_170;
                          if  (g_2 == IL64(3)) {
                            {
                              X60Qii_170 = ((NI64)(((NI64)(X60Qii_146 * p_2.perLine_0)) + X60Qii_168));}}
                          else {
                            {
                              X60Qii_170 = X60Qii_168;}}
                          ;
                          NI64 X60Qii_171 = X60Qii_170;
                          NI64 X60Qii_172 = len_3_I12oavy1_alg6wab0a(p_2.gs_0);
                          if  (X60Qii_171 < X60Qii_172) {
                            {
                              NI64* X60Qii_173 = getQ_8_Ii9b88k_ans73xenm((&p_2.gs_0), X60Qii_171);
                              string_0_sysvq0asl X60Qii_174 = stepName_0_dra68ls39((&(*o_8)), axGrids_0, (*X60Qii_173));
                              NI64 X60Qii_175 = len_4_sysvq0asl(X60Qii_174);
                              if  (((NI64)(((NI64)(gridW_0 + ((NI64)IL64(8)))) - IL64(2))) < ((NI64)(X60Qii_175 * IL64(5)))) {
                                {
                                  NI64* X60Qii_176 = getQ_8_Ii9b88k_ans73xenm((&p_2.gs_0), X60Qii_171);
                                  nimStrDestroy(X60Qii_174);
                                  X60Qii_174 = dollarQ_6_Iubkifn_braz3ue8c((*X60Qii_176));}}
                              ;
                              string_0_sysvq0asl X60Qii_177;
                              nimStrWasMoved((&X60Qii_177));
                              if  (arrows_2) {
                                {
                                  string_0_sysvq0asl X60Qii_178 = dollarQ_6_Iubkifn_braz3ue8c(((NI64)(axGrids_0 % IL64(3))));
                                  string_0_sysvq0asl X60Qii_179 = ampQ_3_sysvq0asl((string_0_sysvq0asl){
                                    .bytes_0 = 2019631107ull, .more_0 = NIM_NIL}
                                  , X60Qii_178);
                                  X60Qii_177 = X60Qii_179;
                                  nimStrDestroy(X60Qii_178);}}
                              else {
                                {
                                  X60Qii_177 = (string_0_sysvq0asl){
                                    .bytes_0 = 0ull, .more_0 = NIM_NIL}
                                  ;}}
                              ;
                              string_0_sysvq0asl X60Qii_180 = ampQ_3_sysvq0asl((string_0_sysvq0asl){
                                .bytes_0 = 1885430531ull, .more_0 = NIM_NIL}
                              , X60Qii_177);
                              text_0_dra68ls39(d_5, ((NI64)(left_0 + ((NI64)(X60Qii_168 * ((NI64)(gridW_0 + ((NI64)IL64(8)))))))), ((NI64)(((NI64)(X60Qii_148 + heading_0)) + IL64(10))), X60Qii_174, X60Qii_180, (string_0_sysvq0asl){
                                .bytes_0 = 128034610115333ull, .more_0 = NIM_NIL}
                              );
                              nimStrDestroy(X60Qii_180);
                              nimStrDestroy(X60Qii_177);
                              nimStrDestroy(X60Qii_174);}}
                          ;}
                        X60Qii_168 = ((NI64)(X60Qii_168 + IL64(1)));}
                      if (!(X60Qii_168 < p_2.perLine_0)) break;}}
                  ;
                  X60Qii_169: ;}
                X60Qii_167: ;}}
            ;}
          X60Qii_146 = ((NI64)(X60Qii_146 + IL64(1)));}
        if (!(X60Qii_146 < gridLines_0)) break;}}
    ;
    X60Qii_147: ;}
  XC2QXB4Qlx_16: ;
  NI64 m_1 = count_0_dra68ls39((&(*s_7).memory_0));
  seq_0_Iotb7mc_alg6wab0a index_2 = newSeq_1_Ifq0odo1X60Qbody_0_dra68ls39(n_8);
  NB8 ghostly_0 = NIM_FALSE;
  NI64 X60Qx_340;
  if  (rowsCut_0) {
    {
      X60Qx_340 = IL64(20);}}
  else {
    {
      X60Qx_340 = IL64(0);}}
  ;
  NI64 tilesW_0 = ((NI64)(gridW_0 - X60Qx_340));
  NI64 X60Qx_341;
  if  (colsCut_0) {
    {
      X60Qx_341 = IL64(10);}}
  else {
    {
      X60Qx_341 = IL64(0);}}
  ;
  NI64 tilesH_0 = ((NI64)(gridH_0 - X60Qx_341));
  NI64 X60Qx_342 = len_3_I12oavy1_alg6wab0a(p_2.ls_0);
  {
    NI64 X60Qlf_39 = IL64(0);
    NI64 X60Qii_181 = X60Qlf_39;
    if  (X60Qii_181 < X60Qx_342) {
      while  (NIM_TRUE) {
        {
          {
            NI64 X60Qii_183 = len_3_I12oavy1_alg6wab0a(p_2.gs_0);
            {
              NI64 X60Qlf_41 = IL64(0);
              NI64 X60Qii_314 = X60Qlf_41;
              if  (X60Qii_314 < X60Qii_183) {
                while  (NIM_TRUE) {
                  {
                    {
                      NI64 X60Qii_316;
                      if  (g_2 == IL64(3)) {
                        {
                          NI64 X60Qxc_7 = nimCheckDiv(((NI64)p_2.perLine_0));
                          X60Qii_316 = ((NI64)_Qlengc_sdiv64(X60Qii_314, ((NI64)X60Qxc_7)));}}
                      else {
                        {
                          X60Qii_316 = X60Qii_181;}}
                      ;
                      NI64 X60Qii_317 = X60Qii_316;
                      NI64 X60Qii_318;
                      if  (g_2 == IL64(3)) {
                        {
                          NI64 X60Qxc_8 = nimCheckDiv(((NI64)p_2.perLine_0));
                          X60Qii_318 = ((NI64)_Qlengc_smod64(X60Qii_314, ((NI64)X60Qxc_8)));}}
                      else {
                        {
                          X60Qii_318 = X60Qii_314;}}
                      ;
                      NI64 X60Qii_319 = ((NI64)(left_0 + ((NI64)(X60Qii_318 * ((NI64)(gridW_0 + ((NI64)IL64(8))))))));
                      NI64 X60Qii_320 = ((NI64)(((NI64)(((NI64)(top_0 + ((NI64)(X60Qii_317 * lineH_0)))) + heading_0)) + caption_0));
                      NI64 X60Qii_321 = len_3_I12oavy1_alg6wab0a(p_2.cs_0);
                      {
                        NI64 X60Qlf_43 = IL64(0);
                        NI64 X60Qii_444 = X60Qlf_43;
                        if  (X60Qii_444 < X60Qii_321) {
                          while  (NIM_TRUE) {
                            {
                              {
                                {
                                  if  ((!(IL64(0) < X60Qii_444))) {
                                    {
                                      goto X60Qii_449;}}
                                  ;
                                  {
                                    NI64* X60Qii_446 = getQ_8_Ii9b88kX60Qbody_0_dra68ls39((&p_2.cs_0), X60Qii_444);
                                    NI64* X60Qii_447 = getQ_8_Ii9b88kX60Qbody_0_dra68ls39((&p_2.cs_0), ((NI64)(X60Qii_444 - IL64(1))));
                                    if  ((*X60Qii_446) == ((NI64)((*X60Qii_447) + IL64(1)))) {
                                      {
                                        goto X60Qii_449;}}
                                    ;}
                                  NI64* X60Qii_448 = getQ_8_Ii9b88k_ans73xenm((&xs_0), X60Qii_444);
                                  text_0_dra68ls39(d_5, ((NI64)(((NI64)(X60Qii_319 + (*X60Qii_448))) - ((NI64)(((NI64)IL64(14)) / IL64(2))))), ((NI64)(((NI64)(X60Qii_320 + ((NI64)(tilesH_0 / IL64(2))))) + IL64(4))), (string_0_sysvq0asl){
                                    .bytes_0 = 2945180163ull, .more_0 = NIM_NIL}
                                  , (string_0_sysvq0asl){
                                    .bytes_0 = 482804986628ull, .more_0 = NIM_NIL}
                                  , (string_0_sysvq0asl){
                                    .bytes_0 = 28548151084936454ull, .more_0 = NIM_NIL}
                                  );}
                                X60Qii_449: ;
                                {
                                  if  ((!colsCut_0)) {
                                    {
                                      goto X60Qii_454;}}
                                  ;
                                  {
                                    NB8 X60Qii_450 = edgeOfRun_0_dra68ls39(p_2.cs_0, X60Qii_444);
                                    if  ((!X60Qii_450)) {
                                      {
                                        goto X60Qii_454;}}
                                    ;}
                                  NI64* X60Qii_451 = getQ_8_Ii9b88k_ans73xenm((&xs_0), X60Qii_444);
                                  NI64* X60Qii_452 = getQ_8_Ii9b88kX60Qbody_0_dra68ls39((&p_2.cs_0), X60Qii_444);
                                  string_0_sysvq0asl X60Qii_453 = dollarQ_6_Iubkifn_braz3ue8c((*X60Qii_452));
                                  text_0_dra68ls39(d_5, ((NI64)(((NI64)(X60Qii_319 + (*X60Qii_451))) + ((NI64)(p_2.inner_0 / IL64(2))))), ((NI64)(((NI64)(X60Qii_320 + tilesH_0)) + IL64(8))), X60Qii_453, (string_0_sysvq0asl){
                                    .bytes_0 = 1936683011ull, .more_0 = NIM_NIL}
                                  , (string_0_sysvq0asl){
                                    .bytes_0 = 28548151084936454ull, .more_0 = NIM_NIL}
                                  );
                                  nimStrDestroy(X60Qii_453);}
                                X60Qii_454: ;}
                              X60Qii_444 = ((NI64)(X60Qii_444 + IL64(1)));}
                            if (!(X60Qii_444 < X60Qii_321)) break;}}
                        ;
                        X60Qii_445: ;}
                      X60Qii_332: ;
                      NI64 X60Qii_333 = len_3_I12oavy1_alg6wab0a(p_2.rs_0);
                      {
                        NI64 X60Qlf_45 = IL64(0);
                        NI64 X60Qii_455 = X60Qlf_45;
                        if  (X60Qii_455 < X60Qii_333) {
                          while  (NIM_TRUE) {
                            {
                              {
                                {
                                  if  ((!(IL64(0) < X60Qii_455))) {
                                    {
                                      goto X60Qii_460;}}
                                  ;
                                  {
                                    NI64* X60Qii_457 = getQ_8_Ii9b88kX60Qbody_0_dra68ls39((&p_2.rs_0), X60Qii_455);
                                    NI64* X60Qii_458 = getQ_8_Ii9b88kX60Qbody_0_dra68ls39((&p_2.rs_0), ((NI64)(X60Qii_455 - IL64(1))));
                                    if  ((*X60Qii_457) == ((NI64)((*X60Qii_458) + IL64(1)))) {
                                      {
                                        goto X60Qii_460;}}
                                    ;}
                                  NI64* X60Qii_459 = getQ_8_Ii9b88k_ans73xenm((&ys_0), X60Qii_455);
                                  text_0_dra68ls39(d_5, ((NI64)(X60Qii_319 + ((NI64)(tilesW_0 / IL64(2))))), ((NI64)(((NI64)(((NI64)(X60Qii_320 + (*X60Qii_459))) - ((NI64)(((NI64)IL64(14)) / IL64(2))))) + IL64(4))), (string_0_sysvq0asl){
                                    .bytes_0 = 2928402947ull, .more_0 = NIM_NIL}
                                  , (string_0_sysvq0asl){
                                    .bytes_0 = 482804986628ull, .more_0 = NIM_NIL}
                                  , (string_0_sysvq0asl){
                                    .bytes_0 = 28548151084936454ull, .more_0 = NIM_NIL}
                                  );}
                                X60Qii_460: ;
                                {
                                  if  ((!rowsCut_0)) {
                                    {
                                      goto X60Qii_465;}}
                                  ;
                                  {
                                    NB8 X60Qii_461 = edgeOfRun_0_dra68ls39(p_2.rs_0, X60Qii_455);
                                    if  ((!X60Qii_461)) {
                                      {
                                        goto X60Qii_465;}}
                                    ;}
                                  NI64* X60Qii_462 = getQ_8_Ii9b88k_ans73xenm((&ys_0), X60Qii_455);
                                  NI64* X60Qii_463 = getQ_8_Ii9b88kX60Qbody_0_dra68ls39((&p_2.rs_0), X60Qii_455);
                                  string_0_sysvq0asl X60Qii_464 = dollarQ_6_Iubkifn_braz3ue8c((*X60Qii_463));
                                  text_0_dra68ls39(d_5, ((NI64)(((NI64)(X60Qii_319 + tilesW_0)) + IL64(3))), ((NI64)(((NI64)(((NI64)(X60Qii_320 + (*X60Qii_462))) + ((NI64)(p_2.inner_0 / IL64(2))))) + IL64(3))), X60Qii_464, (string_0_sysvq0asl){
                                    .bytes_0 = 1936683011ull, .more_0 = NIM_NIL}
                                  , (string_0_sysvq0asl){
                                    .bytes_0 = 128034610115333ull, .more_0 = NIM_NIL}
                                  );
                                  nimStrDestroy(X60Qii_464);}
                                X60Qii_465: ;}
                              X60Qii_455 = ((NI64)(X60Qii_455 + IL64(1)));}
                            if (!(X60Qii_455 < X60Qii_333)) break;}}
                        ;
                        X60Qii_456: ;}
                      X60Qii_344: ;
                      NI64 X60Qii_345 = len_3_I12oavy1_alg6wab0a(p_2.rs_0);
                      {
                        NI64 X60Qlf_47 = IL64(0);
                        NI64 X60Qii_466 = X60Qlf_47;
                        if  (X60Qii_466 < X60Qii_345) {
                          while  (NIM_TRUE) {
                            {
                              {
                                NI64 X60Qii_468 = len_3_I12oavy1_alg6wab0a(p_2.cs_0);
                                {
                                  NI64 X60Qlf_49 = IL64(0);
                                  NI64 X60Qii_564 = X60Qlf_49;
                                  if  (X60Qii_564 < X60Qii_468) {
                                    while  (NIM_TRUE) {
                                      {
                                        {
                                          {
                                            NI64* X60Qii_566 = getQ_8_Ii9b88kX60Qbody_0_dra68ls39((&p_2.ls_0), X60Qii_181);
                                            NI64 X60Qii_567 = (*X60Qii_566);
                                            NI64* X60Qii_568 = getQ_8_Ii9b88kX60Qbody_0_dra68ls39((&p_2.gs_0), X60Qii_314);
                                            NI64 X60Qii_569 = (*X60Qii_568);
                                            NI64* X60Qii_570 = getQ_8_Ii9b88kX60Qbody_0_dra68ls39((&p_2.rs_0), X60Qii_466);
                                            NI64 X60Qii_571 = (*X60Qii_570);
                                            NI64* X60Qii_572 = getQ_8_Ii9b88kX60Qbody_0_dra68ls39((&p_2.cs_0), X60Qii_564);
                                            NI64 X60Qii_573 = (*X60Qii_572);
                                            if  (IL64(1) <= g_2) {
                                              {
                                                putQ_8_Ijgx1q61_bufycwoyy1((&index_2), axCols_0, X60Qii_573);}}
                                            ;
                                            if  (IL64(2) <= g_2) {
                                              {
                                                putQ_8_Ijgx1q61_bufycwoyy1((&index_2), axRows_0, X60Qii_571);}}
                                            ;
                                            if  (IL64(3) <= g_2) {
                                              {
                                                putQ_8_Ijgx1q61_bufycwoyy1((&index_2), axGrids_0, X60Qii_569);}}
                                            ;
                                            if  (IL64(4) <= g_2) {
                                              {
                                                putQ_8_Ijgx1q61_bufycwoyy1((&index_2), axLines_0, X60Qii_567);}}
                                            ;
                                            NI64 X60Qii_574 = position_0_dra68ls39((&(*s_7)), index_2);
                                            if  (X60Qii_574 < IL64(0)) {
                                              goto X60Qii_576;}
                                            ;
                                            X60Qii_575: ;
                                            if  ((!(m_1 <= X60Qii_574))) {
                                              goto X60Qii_577;}
                                            ;
                                            X60Qii_576: ;
                                            {
                                              goto X60Qii_658;}
                                            X60Qii_577: ;
                                            NI64 X60Qii_578 = ((NI64)(((NI64)(((NI64)(((NI64)(((NI64)(((NI64)(X60Qii_567 * p_2.grids_0)) + X60Qii_569)) * p_2.rows_0)) + X60Qii_571)) * p_2.cols_0)) + X60Qii_573));
                                            NI64* X60Qii_579 = getQ_8_Ii9b88k_ans73xenm((&xs_0), X60Qii_564);
                                            NI64 X60Qii_580 = ((NI64)(X60Qii_319 + (*X60Qii_579)));
                                            NI64* X60Qii_581 = getQ_8_Ii9b88k_ans73xenm((&ys_0), X60Qii_466);
                                            NI64 X60Qii_582 = ((NI64)(X60Qii_320 + (*X60Qii_581)));
                                            string_0_sysvq0asl X60Qii_583;
                                            nimStrWasMoved((&X60Qii_583));
                                            if  ((*o_8).tap_0) {
                                              {
                                                string_0_sysvq0asl X60Qii_584 = dollarQ_6_Iubkifn_braz3ue8c(X60Qii_578);
                                                NI64 X60Qii_585 = len_4_sysvq0asl(X60Qii_584);
                                                string_0_sysvq0asl X60Qii_586 = newStringOfCap_0_sysvq0asl(((NI64)(X60Qii_585 + IL64(10))));
                                                add_2_sysvq0asl((&X60Qii_586), (string_0_sysvq0asl){
                                                  .bytes_0 = 7578820900412465406ull, .more_0 = (&strlit_0_I1609117478802348590_dra68ls39)}
                                                );
                                                add_2_sysvq0asl((&X60Qii_586), X60Qii_584);
                                                add_2_sysvq0asl((&X60Qii_586), (string_0_sysvq0asl){
                                                  .bytes_0 = 8705ull, .more_0 = NIM_NIL}
                                                );
                                                X60Qii_583 = X60Qii_586;
                                                nimStrDestroy(X60Qii_584);}}
                                            else {
                                              {
                                                X60Qii_583 = (string_0_sysvq0asl){
                                                  .bytes_0 = 0ull, .more_0 = NIM_NIL}
                                                ;}}
                                            ;
                                            string_0_sysvq0asl X60Qii_587 = X60Qii_583;
                                            nimStrWasMoved((&X60Qii_583));
                                            string_0_sysvq0asl X60Qii_588 = dollarQ_6_Iubkifn_braz3ue8c(X60Qii_580);
                                            string_0_sysvq0asl X60Qii_589 = dollarQ_6_Iubkifn_braz3ue8c(X60Qii_582);
                                            string_0_sysvq0asl X60Qii_590 = dollarQ_6_Iubkifn_braz3ue8c(p_2.inner_0);
                                            string_0_sysvq0asl X60Qii_591 = dollarQ_6_Iubkifn_braz3ue8c(p_2.inner_0);
                                            NI64 X60Qii_592 = len_4_sysvq0asl(X60Qii_588);
                                            NI64 X60Qii_593 = len_4_sysvq0asl(X60Qii_589);
                                            NI64 X60Qii_594 = len_4_sysvq0asl(X60Qii_590);
                                            NI64 X60Qii_595 = len_4_sysvq0asl(X60Qii_591);
                                            string_0_sysvq0asl X60Qii_596 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(((NI64)(((NI64)(X60Qii_592 + X60Qii_593)) + X60Qii_594)) + X60Qii_595)) + IL64(28))));
                                            add_2_sysvq0asl((&X60Qii_596), (string_0_sysvq0asl){
                                              .bytes_0 = 147060170756ull, .more_0 = NIM_NIL}
                                            );
                                            add_2_sysvq0asl((&X60Qii_596), X60Qii_588);
                                            add_2_sysvq0asl((&X60Qii_596), (string_0_sysvq0asl){
                                              .bytes_0 = 37647420498437ull, .more_0 = NIM_NIL}
                                            );
                                            add_2_sysvq0asl((&X60Qii_596), X60Qii_589);
                                            add_2_sysvq0asl((&X60Qii_596), (string_0_sysvq0asl){
                                              .bytes_0 = 7526751281375879934ull, .more_0 = (&strlit_0_I7130542840215975762_dra68ls39)}
                                            );
                                            add_2_sysvq0asl((&X60Qii_596), X60Qii_590);
                                            add_2_sysvq0asl((&X60Qii_596), (string_0_sysvq0asl){
                                              .bytes_0 = 7523097586805252862ull, .more_0 = (&strlit_0_I30479376772793439_dra68ls39)}
                                            );
                                            add_2_sysvq0asl((&X60Qii_596), X60Qii_591);
                                            string_0_sysvq0asl X60Qii_597 = ampQ_3_sysvq0asl(X60Qii_596, (string_0_sysvq0asl){
                                              .bytes_0 = 8705ull, .more_0 = NIM_NIL}
                                            );
                                            NB8 X60Qii_598 = NIM_FALSE;
                                            if  ((*o_8).ghosts_0) {
                                              {
                                                {
                                                  NI64 X60Qlf_51 = IL64(0);
                                                  NI64 X60Qii_659 = X60Qlf_51;
                                                  if  (X60Qii_659 < n_8) {
                                                    while  (NIM_TRUE) {
                                                      {
                                                        {
                                                          {
                                                            NI64* X60Qii_661 = getQ_8_Ii9b88k_ans73xenm((&(*s_7).strides_0), X60Qii_659);
                                                            if  ((!((*X60Qii_661) == IL64(0)))) {
                                                              {
                                                                goto X60Qii_663;}}
                                                            ;
                                                            {
                                                              NI64* X60Qii_662 = getQ_8_Ii9b88k_ans73xenm((&index_2), X60Qii_659);
                                                              if  ((!(IL64(0) < (*X60Qii_662)))) {
                                                                {
                                                                  goto X60Qii_663;}}
                                                              ;}
                                                            X60Qii_598 = NIM_TRUE;}
                                                          X60Qii_663: ;}
                                                        X60Qii_659 = ((NI64)(X60Qii_659 + IL64(1)));}
                                                      if (!(X60Qii_659 < n_8)) break;}}
                                                  ;
                                                  X60Qii_660: ;}
                                                X60Qii_603: ;}}
                                            ;
                                            switch ((*o_8).look_0){
                                              case IL64(2):
                                              {
                                                {
                                                  if  (pixel_1) {
                                                    {
                                                      NI64* X60Qii_604 = getQ_8_Ii9b88k_ans73xenm((&(*s_7).strides_0), ((NI64)(n_8 - IL64(1))));
                                                      NI64 X60Qii_605 = (*X60Qii_604);
                                                      if  ((!(IL64(0) <= ((NI64)(X60Qii_574 + ((NI64)(IL64(2) * X60Qii_605))))))) {
                                                        goto X60Qii_619;}
                                                      ;
                                                      X60Qii_606: ;
                                                      if  ((!(((NI64)(X60Qii_574 + ((NI64)(IL64(2) * X60Qii_605)))) < m_1))) {
                                                        goto X60Qii_619;}
                                                      ;
                                                      X60Qii_607: ;
                                                      {
                                                        NF64 X60Qii_608 = number_0_dra68ls39((&(*s_7).memory_0), X60Qii_574);
                                                        NI64 X60Qii_609 = byte_0_dra68ls39(X60Qii_608);
                                                        NF64 X60Qii_610 = number_0_dra68ls39((&(*s_7).memory_0), ((NI64)(X60Qii_574 + X60Qii_605)));
                                                        NI64 X60Qii_611 = byte_0_dra68ls39(X60Qii_610);
                                                        NF64 X60Qii_612 = number_0_dra68ls39((&(*s_7).memory_0), ((NI64)(X60Qii_574 + ((NI64)(IL64(2) * X60Qii_605)))));
                                                        NI64 X60Qii_613 = byte_0_dra68ls39(X60Qii_612);
                                                        string_0_sysvq0asl X60Qii_614 = rgb_0_dra68ls39(X60Qii_609, X60Qii_611, X60Qii_613);
                                                        NI64 X60Qii_615 = len_4_sysvq0asl(X60Qii_614);
                                                        NI64 X60Qii_616 = len_4_sysvq0asl(X60Qii_597);
                                                        NI64 X60Qii_617 = len_4_sysvq0asl(X60Qii_587);
                                                        string_0_sysvq0asl X60Qii_618 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(((NI64)(X60Qii_615 + X60Qii_616)) + X60Qii_617)) + IL64(26))));
                                                        add_2_sysvq0asl((&X60Qii_618), (string_0_sysvq0asl){
                                                          .bytes_0 = 7142836979262176510ull, .more_0 = (&strlit_0_I17361668919018001410_dra68ls39)}
                                                        );
                                                        add_2_sysvq0asl((&X60Qii_618), X60Qii_614);
                                                        add_2_sysvq0asl((&X60Qii_618), (string_0_sysvq0asl){
                                                          .bytes_0 = 8705ull, .more_0 = NIM_NIL}
                                                        );
                                                        add_2_sysvq0asl((&X60Qii_618), X60Qii_597);
                                                        add_2_sysvq0asl((&X60Qii_618), X60Qii_587);
                                                        add_2_sysvq0asl((&X60Qii_618), (string_0_sysvq0asl){
                                                          .bytes_0 = 4075266ull, .more_0 = NIM_NIL}
                                                        );
                                                        add_2_sysvq0asl((&(*d_5).parts_0), X60Qii_618);
                                                        nimStrDestroy(X60Qii_618);
                                                        nimStrDestroy(X60Qii_614);}
                                                      X60Qii_619: ;}}
                                                  else {
                                                    {
                                                      NF64 X60Qii_620 = number_0_dra68ls39((&(*s_7).memory_0), X60Qii_574);
                                                      NI64 X60Qii_621 = byte_0_dra68ls39(X60Qii_620);
                                                      string_0_sysvq0asl X60Qii_622 = rgb_0_dra68ls39(X60Qii_621, X60Qii_621, X60Qii_621);
                                                      NI64 X60Qii_623 = len_4_sysvq0asl(X60Qii_622);
                                                      NI64 X60Qii_624 = len_4_sysvq0asl(X60Qii_597);
                                                      NI64 X60Qii_625 = len_4_sysvq0asl(X60Qii_587);
                                                      string_0_sysvq0asl X60Qii_626 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(((NI64)(X60Qii_623 + X60Qii_624)) + X60Qii_625)) + IL64(26))));
                                                      add_2_sysvq0asl((&X60Qii_626), (string_0_sysvq0asl){
                                                        .bytes_0 = 7142836979262176510ull, .more_0 = (&strlit_0_I17361668919018001410_dra68ls39)}
                                                      );
                                                      add_2_sysvq0asl((&X60Qii_626), X60Qii_622);
                                                      add_2_sysvq0asl((&X60Qii_626), (string_0_sysvq0asl){
                                                        .bytes_0 = 8705ull, .more_0 = NIM_NIL}
                                                      );
                                                      add_2_sysvq0asl((&X60Qii_626), X60Qii_597);
                                                      add_2_sysvq0asl((&X60Qii_626), X60Qii_587);
                                                      add_2_sysvq0asl((&X60Qii_626), (string_0_sysvq0asl){
                                                        .bytes_0 = 4075266ull, .more_0 = NIM_NIL}
                                                      );
                                                      add_2_sysvq0asl((&(*d_5).parts_0), X60Qii_626);
                                                      nimStrDestroy(X60Qii_626);
                                                      nimStrDestroy(X60Qii_622);}}
                                                  ;}}
                                              break;
                                              case IL64(1):
                                              {
                                                {
                                                  NF64 X60Qii_627 = number_0_dra68ls39((&(*s_7).memory_0), X60Qii_574);
                                                  NI64 X60Qii_628 = byte_0_dra68ls39(X60Qii_627);
                                                  NI64 X60Qii_629;
                                                  if  ((*o_8).tintByGrid_0) {
                                                    {
                                                      X60Qii_629 = X60Qii_569;}}
                                                  else {
                                                    {
                                                      X60Qii_629 = (*o_8).tint_0;}}
                                                  ;
                                                  NI64 X60Qii_630 = X60Qii_629;
                                                  string_0_sysvq0asl X60Qii_631 = tinted_0_dra68ls39(X60Qii_628, X60Qii_630);
                                                  NI64 X60Qii_632 = len_4_sysvq0asl(X60Qii_631);
                                                  NI64 X60Qii_633 = len_4_sysvq0asl(X60Qii_597);
                                                  NI64 X60Qii_634 = len_4_sysvq0asl(X60Qii_587);
                                                  string_0_sysvq0asl X60Qii_635 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(((NI64)(X60Qii_632 + X60Qii_633)) + X60Qii_634)) + IL64(26))));
                                                  add_2_sysvq0asl((&X60Qii_635), (string_0_sysvq0asl){
                                                    .bytes_0 = 7142836979262176510ull, .more_0 = (&strlit_0_I17361668919018001410_dra68ls39)}
                                                  );
                                                  add_2_sysvq0asl((&X60Qii_635), X60Qii_631);
                                                  add_2_sysvq0asl((&X60Qii_635), (string_0_sysvq0asl){
                                                    .bytes_0 = 8705ull, .more_0 = NIM_NIL}
                                                  );
                                                  add_2_sysvq0asl((&X60Qii_635), X60Qii_597);
                                                  add_2_sysvq0asl((&X60Qii_635), X60Qii_587);
                                                  add_2_sysvq0asl((&X60Qii_635), (string_0_sysvq0asl){
                                                    .bytes_0 = 4075266ull, .more_0 = NIM_NIL}
                                                  );
                                                  add_2_sysvq0asl((&(*d_5).parts_0), X60Qii_635);
                                                  if  (p_2.numbers_0) {
                                                    {
                                                      string_0_sysvq0asl X60Qii_636 = dollarQ_6_Iubkifn_braz3ue8c(X60Qii_628);
                                                      string_0_sysvq0asl X60Qii_637 = numberClass_0_dra68ls39(X60Qii_628, X60Qii_630);
                                                      text_0_dra68ls39(d_5, ((NI64)(X60Qii_580 + ((NI64)(p_2.inner_0 / IL64(2))))), ((NI64)(((NI64)(X60Qii_582 + ((NI64)(p_2.inner_0 / IL64(2))))) + IL64(3))), X60Qii_636, X60Qii_637, (string_0_sysvq0asl){
                                                        .bytes_0 = 28548151084936454ull, .more_0 = NIM_NIL}
                                                      );
                                                      nimStrDestroy(X60Qii_637);
                                                      nimStrDestroy(X60Qii_636);}}
                                                  ;
                                                  nimStrDestroy(X60Qii_635);
                                                  nimStrDestroy(X60Qii_631);}}
                                              break;
                                              case IL64(0):
                                              {
                                                {
                                                  NF64 X60Qii_638 = number_0_dra68ls39((&(*s_7).memory_0), X60Qii_574);
                                                  NI64 X60Qii_639 = level_0_dra68ls39(X60Qii_638, lo_3, hi_3);
                                                  string_0_sysvq0asl X60Qii_640 = dollarQ_6_Iubkifn_braz3ue8c(X60Qii_639);
                                                  string_0_sysvq0asl X60Qii_641 = ampQ_3_sysvq0asl((string_0_sysvq0asl){
                                                    .bytes_0 = 32686717281072134ull, .more_0 = NIM_NIL}
                                                  , X60Qii_640);
                                                  if  (X60Qii_598) {
                                                    {
                                                      nimStrDestroy(X60Qii_641);
                                                      X60Qii_641 = (string_0_sysvq0asl){
                                                        .bytes_0 = 128039139174149ull, .more_0 = NIM_NIL}
                                                      ;
                                                      ghostly_0 = NIM_TRUE;}}
                                                  ;
                                                  {
                                                    NB8 X60Qii_642 = isMarked_0_dra68ls39((&(*d_5)), X60Qii_578);
                                                    if  ((!X60Qii_642)) {
                                                      {
                                                        goto X60Qii_643;}}
                                                    ;
                                                    if  ((!p_2.numbers_0)) {
                                                      {
                                                        goto X60Qii_643;}}
                                                    ;
                                                    add_2_sysvq0asl((&X60Qii_641), (string_0_sysvq0asl){
                                                      .bytes_0 = 465558511620ull, .more_0 = NIM_NIL}
                                                    );}
                                                  X60Qii_643: ;
                                                  string_0_sysvq0asl X60Qii_644;
                                                  nimStrWasMoved((&X60Qii_644));
                                                  if  (p_2.numbers_0) {
                                                    {
                                                      string_0_sysvq0asl X60Qii_645 = label_0_dra68ls39((&(*s_7).memory_0), X60Qii_574);
                                                      X60Qii_644 = X60Qii_645;}}
                                                  else {
                                                    {
                                                      X60Qii_644 = (string_0_sysvq0asl){
                                                        .bytes_0 = 0ull, .more_0 = NIM_NIL}
                                                      ;}}
                                                  ;
                                                  tile_0_dra68ls39(d_5, X60Qii_580, X60Qii_582, p_2.inner_0, X60Qii_644, X60Qii_641, X60Qii_587);
                                                  nimStrDestroy(X60Qii_644);
                                                  nimStrDestroy(X60Qii_641);
                                                  nimStrDestroy(X60Qii_640);}}
                                              break;}
                                            {
                                              NB8 X60Qii_646 = isMarked_0_dra68ls39((&(*d_5)), X60Qii_578);
                                              if  ((!X60Qii_646)) {
                                                {
                                                  goto X60Qii_657;}}
                                              ;
                                              if  ((!((*o_8).look_0 == IL64(0)))) {
                                                {
                                                  goto X60Qii_647;}}
                                              ;
                                              if  (p_2.numbers_0) {
                                                {
                                                  goto X60Qii_657;}}
                                              ;
                                              X60Qii_647: ;
                                              string_0_sysvq0asl X60Qii_648 = dollarQ_6_Iubkifn_braz3ue8c(((NI64)(X60Qii_580 - IL64(1))));
                                              string_0_sysvq0asl X60Qii_649 = dollarQ_6_Iubkifn_braz3ue8c(((NI64)(X60Qii_582 - IL64(1))));
                                              string_0_sysvq0asl X60Qii_650 = dollarQ_6_Iubkifn_braz3ue8c(((NI64)(p_2.inner_0 + IL64(2))));
                                              string_0_sysvq0asl X60Qii_651 = dollarQ_6_Iubkifn_braz3ue8c(((NI64)(p_2.inner_0 + IL64(2))));
                                              NI64 X60Qii_652 = len_4_sysvq0asl(X60Qii_648);
                                              NI64 X60Qii_653 = len_4_sysvq0asl(X60Qii_649);
                                              NI64 X60Qii_654 = len_4_sysvq0asl(X60Qii_650);
                                              NI64 X60Qii_655 = len_4_sysvq0asl(X60Qii_651);
                                              string_0_sysvq0asl X60Qii_656 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(((NI64)(((NI64)(X60Qii_652 + X60Qii_653)) + X60Qii_654)) + X60Qii_655)) + IL64(49))));
                                              add_2_sysvq0asl((&X60Qii_656), (string_0_sysvq0asl){
                                                .bytes_0 = 7142836979262176510ull, .more_0 = (&strlit_0_I4021187236431148688_dra68ls39)}
                                              );
                                              add_2_sysvq0asl((&X60Qii_656), X60Qii_648);
                                              add_2_sysvq0asl((&X60Qii_656), (string_0_sysvq0asl){
                                                .bytes_0 = 37647420498437ull, .more_0 = NIM_NIL}
                                              );
                                              add_2_sysvq0asl((&X60Qii_656), X60Qii_649);
                                              add_2_sysvq0asl((&X60Qii_656), (string_0_sysvq0asl){
                                                .bytes_0 = 7526751281375879934ull, .more_0 = (&strlit_0_I7130542840215975762_dra68ls39)}
                                              );
                                              add_2_sysvq0asl((&X60Qii_656), X60Qii_650);
                                              add_2_sysvq0asl((&X60Qii_656), (string_0_sysvq0asl){
                                                .bytes_0 = 7523097586805252862ull, .more_0 = (&strlit_0_I30479376772793439_dra68ls39)}
                                              );
                                              add_2_sysvq0asl((&X60Qii_656), X60Qii_651);
                                              add_2_sysvq0asl((&X60Qii_656), (string_0_sysvq0asl){
                                                .bytes_0 = 1043276291ull, .more_0 = NIM_NIL}
                                              );
                                              add_2_sysvq0asl((&(*d_5).parts_0), X60Qii_656);
                                              nimStrDestroy(X60Qii_656);
                                              nimStrDestroy(X60Qii_651);
                                              nimStrDestroy(X60Qii_650);
                                              nimStrDestroy(X60Qii_649);
                                              nimStrDestroy(X60Qii_648);}
                                            X60Qii_657: ;
                                            nimStrDestroy(X60Qii_597);
                                            nimStrDestroy(X60Qii_596);
                                            nimStrDestroy(X60Qii_591);
                                            nimStrDestroy(X60Qii_590);
                                            nimStrDestroy(X60Qii_589);
                                            nimStrDestroy(X60Qii_588);
                                            nimStrDestroy(X60Qii_587);
                                            nimStrDestroy(X60Qii_583);}
                                          X60Qii_658: ;}
                                        X60Qii_564 = ((NI64)(X60Qii_564 + IL64(1)));}
                                      if (!(X60Qii_564 < X60Qii_468)) break;}}
                                  ;
                                  X60Qii_565: ;}
                                X60Qii_563: ;}
                              X60Qii_466 = ((NI64)(X60Qii_466 + IL64(1)));}
                            if (!(X60Qii_466 < X60Qii_345)) break;}}
                        ;
                        X60Qii_467: ;}
                      X60Qii_443: ;}
                    X60Qii_314 = ((NI64)(X60Qii_314 + IL64(1)));}
                  if (!(X60Qii_314 < X60Qii_183)) break;}}
              ;
              X60Qii_315: ;}
            X60Qii_313: ;}
          X60Qii_181 = ((NI64)(X60Qii_181 + IL64(1)));}
        if (!(X60Qii_181 < X60Qx_342)) break;}}
    ;
    X60Qii_182: ;}
  XC2QXB4Qlx_20: ;
  (*d_5).height_0 = ((NI64)(((NI64)(top_0 + ((NI64)(gridLines_0 * lineH_0)))) - IL64(6)));
  if  (g_2 < IL64(2)) {
    {
      NI64 X60Qx_418 = max_3_sysvq0asl((*d_5).height_0, ((NI64)(top_0 + ((NI64)IL64(27)))));
      (*d_5).height_0 = X60Qx_418;}}
  ;
  NI64 X60Qx_419;
  if  (centre_0) {
    {
      NI64 X60Qx_420 = max_3_sysvq0asl(across_0, IL64(0));
      X60Qx_419 = ((NI64)(X60Qx_420 + ((NI64)(((NI64)(left_0 - x0_0)) - padLeft_0))));}}
  else {
    {
      X60Qx_419 = across_0;}}
  ;
  result_38 = ((NI64)(padLeft_0 + X60Qx_419));
  if  (IL64(2) <= g_2) {
    {
      string_0_sysvq0asl X60Qdc_95 = goes_0_dra68ls39((&(*o_8)), axRows_0, (string_0_sysvq0asl){
        .bytes_0 = 474450191364ull, .more_0 = NIM_NIL}
      );
      string_0_sysvq0asl X60Qdc_96 = goes_0_dra68ls39((&(*o_8)), axCols_0, (string_0_sysvq0asl){
        .bytes_0 = 32496544819405062ull, .more_0 = NIM_NIL}
      );
      NI64 X60Qx_421 = len_4_sysvq0asl(X60Qdc_95);
      NI64 X60Qx_422 = len_4_sysvq0asl(X60Qdc_96);
      string_0_sysvq0asl X60Qdc_97 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qx_421 + X60Qx_422)) + IL64(2))));
      add_2_sysvq0asl((&X60Qdc_97), X60Qdc_95);
      add_2_sysvq0asl((&X60Qdc_97), (string_0_sysvq0asl){
        .bytes_0 = 2108418ull, .more_0 = NIM_NIL}
      );
      add_2_sysvq0asl((&X60Qdc_97), X60Qdc_96);
      string_0_sysvq0asl X60Qtmp_35 = X60Qdc_97;
      add_0_Ig6072n_cmdqs323n1(notes_2, X60Qtmp_35);
      nimStrDestroy(X60Qdc_96);
      nimStrDestroy(X60Qdc_95);}}
  else {
    {
      if  (g_2 == IL64(1)) {
        {
          string_0_sysvq0asl X60Qx_423 = goes_0_dra68ls39((&(*o_8)), axCols_0, (string_0_sysvq0asl){
            .bytes_0 = 32496544819405062ull, .more_0 = NIM_NIL}
          );
          string_0_sysvq0asl X60Qtmp_36 = X60Qx_423;
          add_0_Ig6072n_cmdqs323n1(notes_2, X60Qtmp_36);}}
      ;}}
  ;
  if  (IL64(4) <= g_2) {
    {
      string_0_sysvq0asl X60Qdc_98 = axisOne_0_dra68ls39((&(*o_8)), axGrids_0);
      string_0_sysvq0asl X60Qdc_99 = axisOne_0_dra68ls39((&(*o_8)), axLines_0);
      NI64 X60Qx_424 = len_4_sysvq0asl(X60Qdc_98);
      NI64 X60Qx_425 = len_4_sysvq0asl(X60Qdc_99);
      string_0_sysvq0asl X60Qdc_100 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qx_424 + X60Qx_425)) + IL64(43))));
      add_2_sysvq0asl((&X60Qdc_100), (string_0_sysvq0asl){
        .bytes_0 = 2334106446962123262ull, .more_0 = (&strlit_0_I7485467108615017228_dra68ls39)}
      );
      add_2_sysvq0asl((&X60Qdc_100), X60Qdc_98);
      add_2_sysvq0asl((&X60Qdc_100), (string_0_sysvq0asl){
        .bytes_0 = 7956009103050943742ull, .more_0 = (&strlit_0_I3162108737111447358_dra68ls39)}
      );
      add_2_sysvq0asl((&X60Qdc_100), X60Qdc_99);
      string_0_sysvq0asl X60Qtmp_37 = X60Qdc_100;
      add_0_Ig6072n_cmdqs323n1(notes_2, X60Qtmp_37);
      nimStrDestroy(X60Qdc_99);
      nimStrDestroy(X60Qdc_98);}}
  else {
    {
      if  (g_2 == IL64(3)) {
        {
          string_0_sysvq0asl X60Qx_426 = axisOne_0_dra68ls39((&(*o_8)), axGrids_0);
          string_0_sysvq0asl X60Qx_427 = ampQ_3_sysvq0asl((string_0_sysvq0asl){
            .bytes_0 = 2334106446962123262ull, .more_0 = (&strlit_0_I7485467108615017228_dra68ls39)}
          , X60Qx_426);
          string_0_sysvq0asl X60Qtmp_38 = X60Qx_427;
          add_0_Ig6072n_cmdqs323n1(notes_2, X60Qtmp_38);
          nimStrDestroy(X60Qx_426);}}
      ;}}
  ;
  if  (pixel_1) {
    {
      NI64* X60Qx_428 = getQ_8_Ii9b88k_ans73xenm((&(*s_7).shape_0), ((NI64)(n_8 - IL64(1))));
      string_0_sysvq0asl X60Qdc_101 = dollarQ_6_Iubkifn_braz3ue8c((*X60Qx_428));
      string_0_sysvq0asl X60Qdc_102 = axisName_0_dra68ls39((&(*o_8)), ((NI64)(n_8 - IL64(1))));
      NI64 X60Qx_429 = len_4_sysvq0asl(X60Qdc_101);
      NI64 X60Qx_430 = len_4_sysvq0asl(X60Qdc_102);
      string_0_sysvq0asl X60Qdc_103 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qx_429 + X60Qx_430)) + IL64(34))));
      add_2_sysvq0asl((&X60Qdc_103), (string_0_sysvq0asl){
        .bytes_0 = 2334391182037115390ull, .more_0 = (&strlit_0_I3929205224170114903_dra68ls39)}
      );
      add_2_sysvq0asl((&X60Qdc_103), X60Qdc_101);
      add_2_sysvq0asl((&X60Qdc_103), (string_0_sysvq0asl){
        .bytes_0 = 8193ull, .more_0 = NIM_NIL}
      );
      add_2_sysvq0asl((&X60Qdc_103), X60Qdc_102);
      add_2_sysvq0asl((&X60Qdc_103), (string_0_sysvq0asl){
        .bytes_0 = 7596763766526648574ull, .more_0 = (&strlit_0_I864888619307769816_dra68ls39)}
      );
      string_0_sysvq0asl X60Qtmp_39 = X60Qdc_103;
      add_0_Ig6072n_cmdqs323n1(notes_2, X60Qtmp_39);
      nimStrDestroy(X60Qdc_102);
      nimStrDestroy(X60Qdc_101);}}
  ;
  {
    NI64 X60Qlf_53 = IL64(0);
    NI64 X60Qii_664 = X60Qlf_53;
    if  (X60Qii_664 < p_2.first_0) {
      while  (NIM_TRUE) {
        {
          {
            NI64* X60Qii_666 = getQ_8_Ii9b88k_ans73xenm((&(*s_7).shape_0), X60Qii_664);
            if  (IL64(1) < (*X60Qii_666)) {
              {
                string_0_sysvq0asl X60Qii_667 = axisName_0_dra68ls39((&(*o_8)), X60Qii_664);
                NI64* X60Qii_668 = getQ_8_Ii9b88k_ans73xenm((&(*s_7).shape_0), X60Qii_664);
                string_0_sysvq0asl X60Qii_669 = dollarQ_6_Iubkifn_braz3ue8c((*X60Qii_668));
                NI64 X60Qii_670 = len_4_sysvq0asl(X60Qii_667);
                NI64 X60Qii_671 = len_4_sysvq0asl(X60Qii_669);
                string_0_sysvq0asl X60Qii_672 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qii_670 + X60Qii_671)) + IL64(29))));
                add_2_sysvq0asl((&X60Qii_672), X60Qii_667);
                add_2_sysvq0asl((&X60Qii_672), (string_0_sysvq0asl){
                  .bytes_0 = 2340020702962268926ull, .more_0 = (&strlit_0_I14036285033567079923_dra68ls39)}
                );
                add_2_sysvq0asl((&X60Qii_672), X60Qii_669);
                add_2_sysvq0asl((&X60Qii_672), (string_0_sysvq0asl){
                  .bytes_0 = 7021784859562025214ull, .more_0 = (&strlit_0_I15384015437842412171_dra68ls39)}
                );
                string_0_sysvq0asl X60Qtmp_40 = X60Qii_672;
                add_0_Ig6072n_cmdqs323n1((&(*d_5).musts_0), X60Qtmp_40);
                nimStrDestroy(X60Qii_669);
                nimStrDestroy(X60Qii_667);}}
            ;}
          X60Qii_664 = ((NI64)(X60Qii_664 + IL64(1)));}
        if (!(X60Qii_664 < p_2.first_0)) break;}}
    ;
    X60Qii_665: ;}
  XC2QXB4Qlx_40: ;
  NI64 X60Qx_435 = len_3_I12oavy1_alg6wab0a(p_2.ls_0);
  if  (X60Qx_435 < p_2.lines_0) {
    {
      string_0_sysvq0asl X60Qdc_107 = axisName_0_dra68ls39((&(*o_8)), axLines_0);
      string_0_sysvq0asl X60Qdc_108 = runsText_0_dra68ls39(p_2.ls_0);
      string_0_sysvq0asl X60Qdc_109 = dollarQ_6_Iubkifn_braz3ue8c(p_2.lines_0);
      NI64 X60Qx_436 = len_4_sysvq0asl(X60Qdc_107);
      NI64 X60Qx_437 = len_4_sysvq0asl(X60Qdc_108);
      NI64 X60Qx_438 = len_4_sysvq0asl(X60Qdc_109);
      string_0_sysvq0asl X60Qdc_110 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(((NI64)(X60Qx_436 + X60Qx_437)) + X60Qx_438)) + IL64(16))));
      add_2_sysvq0asl((&X60Qdc_110), X60Qdc_107);
      add_2_sysvq0asl((&X60Qdc_110), (string_0_sysvq0asl){
        .bytes_0 = 2112002ull, .more_0 = NIM_NIL}
      );
      add_2_sysvq0asl((&X60Qdc_110), X60Qdc_108);
      add_2_sysvq0asl((&X60Qdc_110), (string_0_sysvq0asl){
        .bytes_0 = 139157512196ull, .more_0 = NIM_NIL}
      );
      add_2_sysvq0asl((&X60Qdc_110), X60Qdc_109);
      add_2_sysvq0asl((&X60Qdc_110), (string_0_sysvq0asl){
        .bytes_0 = 8242748838077604094ull, .more_0 = (&strlit_0_I2758615317579496807_dra68ls39)}
      );
      string_0_sysvq0asl X60Qtmp_41 = X60Qdc_110;
      add_0_Ig6072n_cmdqs323n1((&(*d_5).musts_0), X60Qtmp_41);
      nimStrDestroy(X60Qdc_109);
      nimStrDestroy(X60Qdc_108);
      nimStrDestroy(X60Qdc_107);}}
  ;
  NI64 X60Qx_439 = len_3_I12oavy1_alg6wab0a(p_2.gs_0);
  if  (X60Qx_439 < p_2.grids_0) {
    {
      string_0_sysvq0asl X60Qdc_111 = axisName_0_dra68ls39((&(*o_8)), axGrids_0);
      string_0_sysvq0asl X60Qdc_112 = runsText_0_dra68ls39(p_2.gs_0);
      string_0_sysvq0asl X60Qdc_113 = dollarQ_6_Iubkifn_braz3ue8c(p_2.grids_0);
      NI64 X60Qx_440 = len_4_sysvq0asl(X60Qdc_111);
      NI64 X60Qx_441 = len_4_sysvq0asl(X60Qdc_112);
      NI64 X60Qx_442 = len_4_sysvq0asl(X60Qdc_113);
      string_0_sysvq0asl X60Qdc_114 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(((NI64)(X60Qx_440 + X60Qx_441)) + X60Qx_442)) + IL64(16))));
      add_2_sysvq0asl((&X60Qdc_114), X60Qdc_111);
      add_2_sysvq0asl((&X60Qdc_114), (string_0_sysvq0asl){
        .bytes_0 = 2112002ull, .more_0 = NIM_NIL}
      );
      add_2_sysvq0asl((&X60Qdc_114), X60Qdc_112);
      add_2_sysvq0asl((&X60Qdc_114), (string_0_sysvq0asl){
        .bytes_0 = 139157512196ull, .more_0 = NIM_NIL}
      );
      add_2_sysvq0asl((&X60Qdc_114), X60Qdc_113);
      add_2_sysvq0asl((&X60Qdc_114), (string_0_sysvq0asl){
        .bytes_0 = 8242748838077604094ull, .more_0 = (&strlit_0_I2758615317579496807_dra68ls39)}
      );
      string_0_sysvq0asl X60Qtmp_42 = X60Qdc_114;
      add_0_Ig6072n_cmdqs323n1((&(*d_5).musts_0), X60Qtmp_42);
      nimStrDestroy(X60Qdc_113);
      nimStrDestroy(X60Qdc_112);
      nimStrDestroy(X60Qdc_111);}}
  ;
  if  (rowsCut_0) {
    {
      string_0_sysvq0asl X60Qdc_115 = axisName_0_dra68ls39((&(*o_8)), axRows_0);
      string_0_sysvq0asl X60Qdc_116 = runsText_0_dra68ls39(p_2.rs_0);
      string_0_sysvq0asl X60Qdc_117 = dollarQ_6_Iubkifn_braz3ue8c(p_2.rows_0);
      NI64 X60Qx_443 = len_4_sysvq0asl(X60Qdc_115);
      NI64 X60Qx_444 = len_4_sysvq0asl(X60Qdc_116);
      NI64 X60Qx_445 = len_4_sysvq0asl(X60Qdc_117);
      string_0_sysvq0asl X60Qdc_118 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(((NI64)(X60Qx_443 + X60Qx_444)) + X60Qx_445)) + IL64(16))));
      add_2_sysvq0asl((&X60Qdc_118), X60Qdc_115);
      add_2_sysvq0asl((&X60Qdc_118), (string_0_sysvq0asl){
        .bytes_0 = 2112002ull, .more_0 = NIM_NIL}
      );
      add_2_sysvq0asl((&X60Qdc_118), X60Qdc_116);
      add_2_sysvq0asl((&X60Qdc_118), (string_0_sysvq0asl){
        .bytes_0 = 139157512196ull, .more_0 = NIM_NIL}
      );
      add_2_sysvq0asl((&X60Qdc_118), X60Qdc_117);
      add_2_sysvq0asl((&X60Qdc_118), (string_0_sysvq0asl){
        .bytes_0 = 8242748838077604094ull, .more_0 = (&strlit_0_I2758615317579496807_dra68ls39)}
      );
      string_0_sysvq0asl X60Qtmp_43 = X60Qdc_118;
      add_0_Ig6072n_cmdqs323n1((&(*d_5).musts_0), X60Qtmp_43);
      nimStrDestroy(X60Qdc_117);
      nimStrDestroy(X60Qdc_116);
      nimStrDestroy(X60Qdc_115);}}
  ;
  if  (colsCut_0) {
    {
      string_0_sysvq0asl X60Qdc_119 = axisName_0_dra68ls39((&(*o_8)), axCols_0);
      string_0_sysvq0asl X60Qdc_120 = runsText_0_dra68ls39(p_2.cs_0);
      string_0_sysvq0asl X60Qdc_121 = dollarQ_6_Iubkifn_braz3ue8c(p_2.cols_0);
      NI64 X60Qx_446 = len_4_sysvq0asl(X60Qdc_119);
      NI64 X60Qx_447 = len_4_sysvq0asl(X60Qdc_120);
      NI64 X60Qx_448 = len_4_sysvq0asl(X60Qdc_121);
      string_0_sysvq0asl X60Qdc_122 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(((NI64)(X60Qx_446 + X60Qx_447)) + X60Qx_448)) + IL64(16))));
      add_2_sysvq0asl((&X60Qdc_122), X60Qdc_119);
      add_2_sysvq0asl((&X60Qdc_122), (string_0_sysvq0asl){
        .bytes_0 = 2112002ull, .more_0 = NIM_NIL}
      );
      add_2_sysvq0asl((&X60Qdc_122), X60Qdc_120);
      add_2_sysvq0asl((&X60Qdc_122), (string_0_sysvq0asl){
        .bytes_0 = 139157512196ull, .more_0 = NIM_NIL}
      );
      add_2_sysvq0asl((&X60Qdc_122), X60Qdc_121);
      add_2_sysvq0asl((&X60Qdc_122), (string_0_sysvq0asl){
        .bytes_0 = 8242748838077604094ull, .more_0 = (&strlit_0_I2758615317579496807_dra68ls39)}
      );
      string_0_sysvq0asl X60Qtmp_44 = X60Qdc_122;
      add_0_Ig6072n_cmdqs323n1((&(*d_5).musts_0), X60Qtmp_44);
      nimStrDestroy(X60Qdc_121);
      nimStrDestroy(X60Qdc_120);
      nimStrDestroy(X60Qdc_119);}}
  ;
  if  (ghostly_0) {
    {
      add_0_Ig6072n_cmdqs323n1(notes_2, (string_0_sysvq0asl){
        .bytes_0 = 2334391182037115390ull, .more_0 = (&strlit_0_I18388266883094391368_dra68ls39)}
      );}}
  ;
  eQdestroy_1_Iez2nr5_alg6wab0a(index_2);
  eQdestroy_1_Iez2nr5_alg6wab0a(ys_0);
  eQdestroy_1_Iez2nr5_alg6wab0a(xs_0);
  eQdestroyQ_SX50lanX2e0X2edra68ls39_0_dra68ls39((&p_2));
  return result_38;}
void addLines_0_dra68ls39(seq_0_Ixdx2fh1_alg6wab0a* notes_3, string_0_sysvq0asl s_8){
  string_0_sysvq0asl line_2 = (string_0_sysvq0asl){
    .bytes_0 = 0ull, .more_0 = NIM_NIL}
  ;
  {
    NI64 X60Qii_673 = len_4_sysvq0asl(s_8);
    if  (IL64(0) < X60Qii_673) {
      {
        NC8* X60Qii_674 = readRawData_0_sysvq0asl((&s_8), IL64(0));
        NI64 X60Qii_675 = IL64(0);
        if  (X60Qii_675 < X60Qii_673) {
          while  (NIM_TRUE) {
            {
              NC8 X60Qii_677 = X60Qii_674[X60Qii_675];
              {
                if  (X60Qii_677 == (NC8)'\012') {
                  {
                    string_0_sysvq0asl X60Qtmp_45 = line_2;
                    add_0_Ig6072n_cmdqs323n1(notes_3, X60Qtmp_45);
                    line_2 = (string_0_sysvq0asl){
                      .bytes_0 = 0ull, .more_0 = NIM_NIL}
                    ;}}
                else {
                  {
                    add_1_sysvq0asl((&line_2), X60Qii_677);}}
                ;}
              X60Qii_675 = ((NI64)(X60Qii_675 + IL64(1)));}
            if (!(X60Qii_675 < X60Qii_673)) break;}}
        ;
        X60Qii_676: ;}}
    ;}
  XC2QXB4Qlx_1: ;
  NI64 X60Qx_449 = len_4_sysvq0asl(line_2);
  if  (IL64(0) < X60Qx_449) {
    {
      string_0_sysvq0asl X60Qtmp_46 = line_2;
      nimStrWasMoved((&line_2));
      add_0_Ig6072n_cmdqs323n1(notes_3, X60Qtmp_46);}}
  ;
  nimStrDestroy(line_2);}
void writeNotes_0_dra68ls39(Drawing_0_dra68ls39* d_6, seq_0_Ixdx2fh1_alg6wab0a notes_4, NI64 w_0){
  NI64 fit_1 = max_3_sysvq0asl(IL64(20), ((NI64)(((NI64)(((NI64)(w_0 - ((NI64)(IL64(2) * ((NI64)IL64(4)))))) / IL64(5))) - IL64(4))));
  NI64* X60Qdesugar_3 = (&(*d_6).height_0);
  (*X60Qdesugar_3) = ((NI64)((*X60Qdesugar_3) + IL64(8)));
  openArray_0_Ig73pnk_alg6wab0a X60Qx_450 = toOpenArray_1_I6b60gk1_con0ljxz8((&notes_4));
  {
    NI64 X60Qii_678 = IL64(0);
    NI64 X60Qii_679 = len_6_Igv2wyu1_con0ljxz8(X60Qx_450);
    if  (X60Qii_678 < X60Qii_679) {
      while  (NIM_TRUE) {
        {
          string_0_sysvq0asl* X60Qii_680 = getQ_11_IggvztrX60Qbody_0_dra68ls39(X60Qx_450, X60Qii_678);
          {
            string_0_sysvq0asl X60Qii_682 = (string_0_sysvq0asl){
              .bytes_0 = 0ull, .more_0 = NIM_NIL}
            ;
            string_0_sysvq0asl X60Qii_683 = (string_0_sysvq0asl){
              .bytes_0 = 0ull, .more_0 = NIM_NIL}
            ;
            NI64 X60Qii_684 = len_4_sysvq0asl((*X60Qii_680));
            {
              NI64 X60Qlf_61 = IL64(0);
              NI64 X60Qii_701 = X60Qlf_61;
              if  (X60Qii_701 <= X60Qii_684) {
                while  (NIM_TRUE) {
                  {
                    {
                      {
                        NI64 X60Qii_703 = len_4_sysvq0asl((*X60Qii_680));
                        if  ((!(X60Qii_701 < X60Qii_703))) {
                          {
                            goto X60Qii_706;}}
                        ;
                        {
                          NC8 X60Qii_704 = getQX60Qbody_10_sysvq0asl((*X60Qii_680), X60Qii_701);
                          if  (X60Qii_704 == (NC8)' ') {
                            {
                              goto X60Qii_706;}}
                          ;}
                        NC8 X60Qii_705 = getQX60Qbody_10_sysvq0asl((*X60Qii_680), X60Qii_701);
                        add_1_sysvq0asl((&X60Qii_683), X60Qii_705);}
                      goto X60Qii_715;
                      X60Qii_706: ;
                      {
                        {
                          NI64 X60Qii_707 = len_4_sysvq0asl(X60Qii_682);
                          if  ((!(IL64(0) < X60Qii_707))) {
                            {
                              goto X60Qii_710;}}
                          ;
                          {
                            NI64 X60Qii_708 = len_4_sysvq0asl(X60Qii_682);
                            NI64 X60Qii_709 = len_4_sysvq0asl(X60Qii_683);
                            if  ((!(fit_1 < ((NI64)(((NI64)(X60Qii_708 + IL64(1))) + X60Qii_709))))) {
                              {
                                goto X60Qii_710;}}
                            ;}
                          text_0_dra68ls39(d_6, ((NI64)IL64(4)), ((NI64)((*d_6).height_0 + IL64(11))), X60Qii_682, (string_0_sysvq0asl){
                            .bytes_0 = 1650551811ull, .more_0 = NIM_NIL}
                          , (string_0_sysvq0asl){
                            .bytes_0 = 128034610115333ull, .more_0 = NIM_NIL}
                          );
                          NI64* X60Qdesugar_4 = (&(*d_6).height_0);
                          (*X60Qdesugar_4) = ((NI64)((*X60Qdesugar_4) + IL64(14)));
                          nimStrDestroy(X60Qii_682);
                          X60Qii_682 = ampQ_3_sysvq0asl((string_0_sysvq0asl){
                            .bytes_0 = 2105346ull, .more_0 = NIM_NIL}
                          , X60Qii_683);}
                        goto X60Qii_714;
                        X60Qii_710: ;
                        {
                          NI64 X60Qii_711 = len_4_sysvq0asl(X60Qii_682);
                          if  ((!(IL64(0) < X60Qii_711))) {
                            {
                              goto X60Qii_713;}}
                          ;
                          string_0_sysvq0asl X60Qii_712 = ampQ_3_sysvq0asl(X60Qii_682, (string_0_sysvq0asl){
                            .bytes_0 = 8193ull, .more_0 = NIM_NIL}
                          );
                          string_0_sysvq0asl X60Qlhs_47 = ampQ_3_sysvq0asl(X60Qii_712, X60Qii_683);
                          nimStrDestroy(X60Qii_682);
                          X60Qii_682 = X60Qlhs_47;
                          nimStrDestroy(X60Qii_712);}
                        goto X60Qii_714;
                        X60Qii_713: ;
                        {
                          nimStrDestroy(X60Qii_682);
                          X60Qii_682 = X60Qii_683;
                          nimStrWasMoved((&X60Qii_683));}
                        X60Qii_714: ;
                        nimStrDestroy(X60Qii_683);
                        X60Qii_683 = (string_0_sysvq0asl){
                          .bytes_0 = 0ull, .more_0 = NIM_NIL}
                        ;}
                      X60Qii_715: ;}
                    X60Qii_701 = ((NI64)(X60Qii_701 + IL64(1)));}
                  if (!(X60Qii_701 <= X60Qii_684)) break;}}
              ;
              X60Qii_702: ;}
            X60Qii_699: ;
            NI64 X60Qii_700 = len_4_sysvq0asl(X60Qii_682);
            if  (IL64(0) < X60Qii_700) {
              {
                text_0_dra68ls39(d_6, ((NI64)IL64(4)), ((NI64)((*d_6).height_0 + IL64(11))), X60Qii_682, (string_0_sysvq0asl){
                  .bytes_0 = 1650551811ull, .more_0 = NIM_NIL}
                , (string_0_sysvq0asl){
                  .bytes_0 = 128034610115333ull, .more_0 = NIM_NIL}
                );
                NI64* X60Qdesugar_5 = (&(*d_6).height_0);
                (*X60Qdesugar_5) = ((NI64)((*X60Qdesugar_5) + IL64(14)));}}
            ;
            nimStrDestroy(X60Qii_683);
            nimStrDestroy(X60Qii_682);}
          X60Qii_678 = ((NI64)(X60Qii_678 + IL64(1)));}
        X60Qii_679 = len_6_Igv2wyu1_con0ljxz8(X60Qx_450);
        if (!(X60Qii_678 < X60Qii_679)) break;}}
    ;
    X60Qii_681: ;}
  XC2QXB4Qlx_1: ;}
string_0_sysvq0asl drawCss_0_dra68ls39(void){
  string_0_sysvq0asl result_41;
  nimStrWasMoved((&result_41));
  result_41 = (string_0_sysvq0asl){
    .bytes_0 = 2340500107266436862ull, .more_0 = (&strlit_0_I5701722729803423029_dra68ls39)}
  ;
  {
    NI64 X60Qlf_63 = IL64(0);
    NI64 X60Qii_716 = X60Qlf_63;
    if  (X60Qii_716 < ((NI64)IL64(12))) {
      while  (NIM_TRUE) {
        {
          {
            NB8 X60Qii_718 = (((NI64)(((NI64)IL64(12)) / IL64(2))) <= X60Qii_716);
            NI64 X60Qii_719;
            if  (X60Qii_718) {
              {
                X60Qii_719 = ((NI64)(IL64(58) + ((NI64)(((NI64)(X60Qii_716 - ((NI64)(((NI64)IL64(12)) / IL64(2))))) * IL64(8)))));}}
            else {
              {
                X60Qii_719 = ((NI64)(IL64(5) + ((NI64)(X60Qii_716 * IL64(7)))));}}
            ;
            NI64 X60Qii_720 = X60Qii_719;
            string_0_sysvq0asl X60Qii_721 = dollarQ_6_Iubkifn_braz3ue8c(X60Qii_716);
            string_0_sysvq0asl X60Qii_722 = dollarQ_6_Iubkifn_braz3ue8c(X60Qii_720);
            NI64 X60Qii_723 = len_4_sysvq0asl(X60Qii_721);
            NI64 X60Qii_724 = len_4_sysvq0asl(X60Qii_722);
            string_0_sysvq0asl X60Qii_725 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qii_723 + X60Qii_724)) + IL64(82))));
            add_2_sysvq0asl((&X60Qii_725), (string_0_sysvq0asl){
              .bytes_0 = 8371664433245662727ull, .more_0 = NIM_NIL}
            );
            add_2_sysvq0asl((&X60Qii_725), X60Qii_721);
            add_2_sysvq0asl((&X60Qii_725), (string_0_sysvq0asl){
              .bytes_0 = 8872219236172439806ull, .more_0 = (&strlit_0_I16435309534537960586_dra68ls39)}
            );
            add_2_sysvq0asl((&X60Qii_725), X60Qii_722);
            add_2_sysvq0asl((&X60Qii_725), (string_0_sysvq0asl){
              .bytes_0 = 2914499068835931646ull, .more_0 = (&strlit_0_I1971836957496016269_dra68ls39)}
            );
            add_2_sysvq0asl((&result_41), X60Qii_725);
            if  (X60Qii_718) {
              {
                string_0_sysvq0asl X60Qii_726 = dollarQ_6_Iubkifn_braz3ue8c(X60Qii_716);
                NI64 X60Qii_727 = len_4_sysvq0asl(X60Qii_726);
                string_0_sysvq0asl X60Qii_728 = newStringOfCap_0_sysvq0asl(((NI64)(X60Qii_727 + IL64(41))));
                add_2_sysvq0asl((&X60Qii_728), (string_0_sysvq0asl){
                  .bytes_0 = 8371664433245662727ull, .more_0 = NIM_NIL}
                );
                add_2_sysvq0asl((&X60Qii_728), X60Qii_726);
                add_2_sysvq0asl((&X60Qii_728), (string_0_sysvq0asl){
                  .bytes_0 = 8872219326366884094ull, .more_0 = (&strlit_0_I8167107891968634254_dra68ls39)}
                );
                add_2_sysvq0asl((&result_41), X60Qii_728);
                nimStrDestroy(X60Qii_728);
                nimStrDestroy(X60Qii_726);}}
            ;
            nimStrDestroy(X60Qii_725);
            nimStrDestroy(X60Qii_722);
            nimStrDestroy(X60Qii_721);}
          X60Qii_716 = ((NI64)(X60Qii_716 + IL64(1)));}
        if (!(X60Qii_716 < ((NI64)IL64(12)))) break;}}
    ;
    X60Qii_717: ;}
  XC2QXB4Qlx_1: ;
  return result_41;}
string_0_sysvq0asl palette_0_dra68ls39(void){
  string_0_sysvq0asl result_42;
  nimStrWasMoved((&result_42));
  string_0_sysvq0asl X60Qdc_128 = newStringOfCap_0_sysvq0asl(IL64(446));
  add_2_sysvq0asl((&X60Qdc_128), (string_0_sysvq0asl){
    .bytes_0 = 7809574297917271806ull, .more_0 = (&strlit_0_I11388433101869589247_dra68ls39)}
  );
  add_2_sysvq0asl((&X60Qdc_128), (string_0_sysvq0asl){
    .bytes_0 = 7362666801402818046ull, .more_0 = (&strlit_0_I11403714568520730389_dra68ls39)}
  );
  add_2_sysvq0asl((&X60Qdc_128), (string_0_sysvq0asl){
    .bytes_0 = 7002378831213178366ull, .more_0 = (&strlit_0_I16666865368150462233_dra68ls39)}
  );
  add_2_sysvq0asl((&X60Qdc_128), (string_0_sysvq0asl){
    .bytes_0 = 2333261961873932542ull, .more_0 = (&strlit_0_I1871220155926155849_dra68ls39)}
  );
  add_2_sysvq0asl((&X60Qdc_128), (string_0_sysvq0asl){
    .bytes_0 = 7795012365630385662ull, .more_0 = (&strlit_0_I7101312357862160899_dra68ls39)}
  );
  result_42 = ampQ_3_sysvq0asl(X60Qdc_128, (string_0_sysvq0asl){
    .bytes_0 = 7002378831213178366ull, .more_0 = (&strlit_0_I12845664010558477178_dra68ls39)}
  );
  nimStrDestroy(X60Qdc_128);
  return result_42;}
string_0_sysvq0asl finish_0_dra68ls39(Drawing_0_dra68ls39* d_7, DrawOptions_0_dra68ls39* o_9, string_0_sysvq0asl label_1, NI64 w_1){
  string_0_sysvq0asl result_43;
  nimStrWasMoved((&result_43));
  string_0_sysvq0asl X60Qx_470;
  nimStrWasMoved((&X60Qx_470));
  if  ((*o_9).style_0) {
    {
      X60Qx_470 = (string_0_sysvq0asl){
        .bytes_0 = 28550397486505990ull, .more_0 = NIM_NIL}
      ;}}
  else {
    {
      X60Qx_470 = (string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      ;}}
  ;
  string_0_sysvq0asl X60Qdc_129 = X60Qx_470;
  string_0_sysvq0asl X60Qdc_130 = dollarQ_6_Iubkifn_braz3ue8c(w_1);
  string_0_sysvq0asl X60Qdc_131 = dollarQ_6_Iubkifn_braz3ue8c((*d_7).height_0);
  string_0_sysvq0asl X60Qdc_132 = dollarQ_6_Iubkifn_braz3ue8c(w_1);
  string_0_sysvq0asl X60Qdc_133 = dollarQ_6_Iubkifn_braz3ue8c((*d_7).height_0);
  NI64 X60Qx_471 = len_4_sysvq0asl(X60Qdc_129);
  NI64 X60Qx_472 = len_4_sysvq0asl(X60Qdc_130);
  NI64 X60Qx_473 = len_4_sysvq0asl(X60Qdc_131);
  NI64 X60Qx_474 = len_4_sysvq0asl(X60Qdc_132);
  NI64 X60Qx_475 = len_4_sysvq0asl(X60Qdc_133);
  NI64 X60Qx_476 = len_4_sysvq0asl(label_1);
  string_0_sysvq0asl X60Qdc_134 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(((NI64)(((NI64)(((NI64)(((NI64)(X60Qx_471 + X60Qx_472)) + X60Qx_473)) + X60Qx_474)) + X60Qx_475)) + X60Qx_476)) + IL64(110))));
  add_2_sysvq0asl((&X60Qdc_134), (string_0_sysvq0asl){
    .bytes_0 = 7810121807531556094ull, .more_0 = (&strlit_0_I6913261484269502951_dra68ls39)}
  );
  add_2_sysvq0asl((&X60Qdc_134), X60Qdc_129);
  add_2_sysvq0asl((&X60Qdc_134), (string_0_sysvq0asl){
    .bytes_0 = 8317704779222491902ull, .more_0 = (&strlit_0_I7706531293031466032_dra68ls39)}
  );
  add_2_sysvq0asl((&X60Qdc_134), X60Qdc_130);
  add_2_sysvq0asl((&X60Qdc_134), (string_0_sysvq0asl){
    .bytes_0 = 8193ull, .more_0 = NIM_NIL}
  );
  add_2_sysvq0asl((&X60Qdc_134), X60Qdc_131);
  add_2_sysvq0asl((&X60Qdc_134), (string_0_sysvq0asl){
    .bytes_0 = 7526751281375879934ull, .more_0 = (&strlit_0_I7130542840215975762_dra68ls39)}
  );
  add_2_sysvq0asl((&X60Qdc_134), X60Qdc_132);
  add_2_sysvq0asl((&X60Qdc_134), (string_0_sysvq0asl){
    .bytes_0 = 7523097586805252862ull, .more_0 = (&strlit_0_I30479376772793439_dra68ls39)}
  );
  add_2_sysvq0asl((&X60Qdc_134), X60Qdc_133);
  add_2_sysvq0asl((&X60Qdc_134), (string_0_sysvq0asl){
    .bytes_0 = 4424061434873258750ull, .more_0 = (&strlit_0_I5042846683301899364_dra68ls39)}
  );
  add_2_sysvq0asl((&X60Qdc_134), label_1);
  result_43 = ampQ_3_sysvq0asl(X60Qdc_134, (string_0_sysvq0asl){
    .bytes_0 = 4071938ull, .more_0 = NIM_NIL}
  );
  if  ((*o_9).style_0) {
    {
      string_0_sysvq0asl X60Qdc_135 = palette_0_dra68ls39();
      string_0_sysvq0asl X60Qdc_136 = drawCss_0_dra68ls39();
      string_0_sysvq0asl X60Qdc_137 = dollarQ_6_Iubkifn_braz3ue8c(w_1);
      string_0_sysvq0asl X60Qdc_138 = dollarQ_6_Iubkifn_braz3ue8c((*d_7).height_0);
      NI64 X60Qx_477 = len_4_sysvq0asl(X60Qdc_135);
      NI64 X60Qx_478 = len_4_sysvq0asl(X60Qdc_136);
      NI64 X60Qx_479 = len_4_sysvq0asl(X60Qdc_137);
      NI64 X60Qx_480 = len_4_sysvq0asl(X60Qdc_138);
      string_0_sysvq0asl X60Qdc_139 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(((NI64)(((NI64)(X60Qx_477 + X60Qx_478)) + X60Qx_479)) + X60Qx_480)) + IL64(55))));
      add_2_sysvq0asl((&X60Qdc_139), (string_0_sysvq0asl){
        .bytes_0 = 4496119071899859975ull, .more_0 = NIM_NIL}
      );
      add_2_sysvq0asl((&X60Qdc_139), X60Qdc_135);
      add_2_sysvq0asl((&X60Qdc_139), X60Qdc_136);
      add_2_sysvq0asl((&X60Qdc_139), (string_0_sysvq0asl){
        .bytes_0 = 7308349836371115262ull, .more_0 = (&strlit_0_I12098852273233440173_dra68ls39)}
      );
      add_2_sysvq0asl((&X60Qdc_139), X60Qdc_137);
      add_2_sysvq0asl((&X60Qdc_139), (string_0_sysvq0asl){
        .bytes_0 = 7523097586805252862ull, .more_0 = (&strlit_0_I30479376772793439_dra68ls39)}
      );
      add_2_sysvq0asl((&X60Qdc_139), X60Qdc_138);
      add_2_sysvq0asl((&X60Qdc_139), (string_0_sysvq0asl){
        .bytes_0 = 1043276291ull, .more_0 = NIM_NIL}
      );
      add_2_sysvq0asl((&result_43), X60Qdc_139);
      nimStrDestroy(X60Qdc_139);
      nimStrDestroy(X60Qdc_138);
      nimStrDestroy(X60Qdc_137);
      nimStrDestroy(X60Qdc_136);
      nimStrDestroy(X60Qdc_135);}}
  ;
  string_0_sysvq0asl X60Qx_481 = ampQ_3_sysvq0asl((*d_7).parts_0, (string_0_sysvq0asl){
    .bytes_0 = 17565206992337926ull, .more_0 = NIM_NIL}
  );
  add_2_sysvq0asl((&result_43), X60Qx_481);
  nimStrDestroy(X60Qx_481);
  nimStrDestroy(X60Qdc_134);
  nimStrDestroy(X60Qdc_133);
  nimStrDestroy(X60Qdc_132);
  nimStrDestroy(X60Qdc_131);
  nimStrDestroy(X60Qdc_130);
  nimStrDestroy(X60Qdc_129);
  return result_43;}
void setMarks_0_dra68ls39(Drawing_0_dra68ls39* d_8, Strided_0_dra68ls39* s_9, DrawOptions_0_dra68ls39* o_10){
  NI64 total_1 = size_0_val65rcmq1((*s_9).shape_0);
  NI64 m_2 = count_0_dra68ls39((&(*s_9).memory_0));
  seq_0_Iotb7mc_alg6wab0a wanted_1 = eQdup_1_Is27omc_alg6wab0a((*o_10).mark_0);
  if  (IL64(0) <= (*o_10).sel_0) {
    {
      add_0_I8fahwb_ask5c81m5((&wanted_1), (*o_10).sel_0);}}
  ;
  NI64 X60Qx_482 = len_3_I12oavy1_alg6wab0a(wanted_1);
  if  (X60Qx_482 == IL64(0)) {
    {
      eQdestroy_1_Iez2nr5_alg6wab0a(wanted_1);
      return;}}
  ;
  seq_0_Iflf8jf1_con0ljxz8 X60Qx_483 = newSeq_1_Ioabsx91_cpuy20tdr1(total_1);
  seq_0_Iflf8jf1_con0ljxz8* X60Qlhs_48 = (&(*d_8).marked_0);
  eQdestroy_1_I7a20g9_con0ljxz8((*X60Qlhs_48));
  (*X60Qlhs_48) = X60Qx_483;
  eQwasMoved_1_Ibrk79b1_con0ljxz8((&X60Qx_483));
  seq_0_Iflf8jf1_con0ljxz8 X60Qx_484 = newSeq_1_Ioabsx91_cpuy20tdr1(m_2);
  seq_0_Iflf8jf1_con0ljxz8* X60Qlhs_49 = (&(*d_8).markedAt_0);
  eQdestroy_1_I7a20g9_con0ljxz8((*X60Qlhs_49));
  (*X60Qlhs_49) = X60Qx_484;
  eQwasMoved_1_Ibrk79b1_con0ljxz8((&X60Qx_484));
  openArray_0_Ij9i6zj_alg6wab0a X60Qx_485 = toOpenArray_1_I0f1kd4_ans73xenm((&wanted_1));
  {
    NI64 X60Qii_729 = IL64(0);
    NI64 X60Qii_730 = len_6_I1j98r6_ans73xenm(X60Qx_485);
    if  (X60Qii_729 < X60Qii_730) {
      while  (NIM_TRUE) {
        {
          NI64* X60Qii_731 = getQ_11_I07krrj1X60Qbody_0_dra68ls39(X60Qx_485, X60Qii_729);
          {
            {
              if  ((*X60Qii_731) < IL64(0)) {
                goto X60Qii_734;}
              ;
              X60Qii_733: ;
              if  ((!(total_1 <= (*X60Qii_731)))) {
                goto X60Qii_735;}
              ;
              X60Qii_734: ;
              {
                goto X60Qii_748;}
              X60Qii_735: ;
              putQ_8_Id8qcrh_cpuy20tdr1((&(*d_8).marked_0), (*X60Qii_731), NIM_TRUE);
              NI64 X60Qii_736 = len_3_I12oavy1_alg6wab0a((*s_9).shape_0);
              seq_0_Iotb7mc_alg6wab0a X60Qii_737 = newSeq_1_Ifq0odo1X60Qbody_0_dra68ls39(X60Qii_736);
              NI64 X60Qii_738 = (*X60Qii_731);
              NI64 X60Qii_739 = len_3_I12oavy1_alg6wab0a((*s_9).shape_0);
              NI64 X60Qii_740 = ((NI64)(X60Qii_739 - IL64(1)));
              if  (IL64(0) <= X60Qii_740) {
                while  (NIM_TRUE) {
                  {
                    NI64* X60Qii_741 = getQ_8_Ii9b88kX60Qbody_0_dra68ls39((&(*s_9).shape_0), X60Qii_740);
                    NI64 X60Qxc_9 = nimCheckDiv(((NI64)(*X60Qii_741)));
                    putQ_8_Ijgx1q61_bufycwoyy1((&X60Qii_737), X60Qii_740, ((NI64)_Qlengc_smod64(X60Qii_738, ((NI64)X60Qxc_9))));
                    NI64* X60Qii_742 = getQ_8_Ii9b88kX60Qbody_0_dra68ls39((&(*s_9).shape_0), X60Qii_740);
                    NI64 X60Qxc_10 = nimCheckDiv(((NI64)(*X60Qii_742)));
                    X60Qii_738 = ((NI64)_Qlengc_sdiv64(X60Qii_738, ((NI64)X60Qxc_10)));
                    X60Qii_740 = ((NI64)(X60Qii_740 - IL64(1)));}
                  if (!(IL64(0) <= X60Qii_740)) break;}}
              ;
              X60Qii_743: ;
              NI64 X60Qii_744 = position_0_dra68ls39((&(*s_9)), X60Qii_737);
              if  ((!(IL64(0) <= X60Qii_744))) {
                goto X60Qii_747;}
              ;
              X60Qii_745: ;
              if  ((!(X60Qii_744 < m_2))) {
                goto X60Qii_747;}
              ;
              X60Qii_746: ;
              {
                putQ_8_Id8qcrh_cpuy20tdr1((&(*d_8).markedAt_0), X60Qii_744, NIM_TRUE);}
              X60Qii_747: ;
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_737);}
            X60Qii_748: ;}
          X60Qii_729 = ((NI64)(X60Qii_729 + IL64(1)));}
        X60Qii_730 = len_6_I1j98r6_ans73xenm(X60Qx_485);
        if (!(X60Qii_729 < X60Qii_730)) break;}}
    ;
    X60Qii_732: ;}
  XC2QXB4Qlx_1: ;
  eQdestroy_1_I7a20g9_con0ljxz8(X60Qx_484);
  eQdestroy_1_I7a20g9_con0ljxz8(X60Qx_483);
  eQdestroy_1_Iez2nr5_alg6wab0a(wanted_1);}
string_0_sysvq0asl headerText_0_dra68ls39(Strided_0_dra68ls39* s_10){
  string_0_sysvq0asl result_44;
  nimStrWasMoved((&result_44));
  string_0_sysvq0asl X60Qdc_140 = tupleText_0_dra68ls39((*s_10).shape_0);
  NI64 X60Qx_490 = len_4_sysvq0asl(X60Qdc_140);
  string_0_sysvq0asl X60Qdc_141 = newStringOfCap_0_sysvq0asl(((NI64)(X60Qx_490 + IL64(10))));
  add_2_sysvq0asl((&X60Qdc_141), (string_0_sysvq0asl){
    .bytes_0 = 9118732599718662ull, .more_0 = NIM_NIL}
  );
  add_2_sysvq0asl((&X60Qdc_141), X60Qdc_140);
  add_2_sysvq0asl((&X60Qdc_141), (string_0_sysvq0asl){
    .bytes_0 = 139157512196ull, .more_0 = NIM_NIL}
  );
  string_0_sysvq0asl X60Qx_491 = name_0_dtyez3dct1((*s_10).memory_0.dtype_0);
  result_44 = ampQ_3_sysvq0asl(X60Qdc_141, X60Qx_491);
  NI64 X60Qx_492 = len_4_sysvq0asl((*s_10).backend_0);
  if  (IL64(0) < X60Qx_492) {
    {
      string_0_sysvq0asl X60Qx_493 = ampQ_3_sysvq0asl((string_0_sysvq0asl){
        .bytes_0 = 139291729924ull, .more_0 = NIM_NIL}
      , (*s_10).backend_0);
      add_2_sysvq0asl((&result_44), X60Qx_493);
      nimStrDestroy(X60Qx_493);}}
  ;
  nimStrDestroy(X60Qx_491);
  nimStrDestroy(X60Qdc_141);
  nimStrDestroy(X60Qdc_140);
  return result_44;}
string_0_sysvq0asl draw_1_dra68ls39(Strided_0_dra68ls39* s_11, DrawOptions_0_dra68ls39* options_0){
  string_0_sysvq0asl result_45;
  nimStrWasMoved((&result_45));
  seq_0_Ixdx2fh1_alg6wab0a X60Qx_494 = newSeqUninit_0_Im3cqd9X60Qbody_0_dra68ls39(IL64(0));
  seq_0_Iflf8jf1_con0ljxz8 X60Qx_495 = newSeqUninit_0_I5mozxi1X60Qbody_0_dra68ls39(IL64(0));
  seq_0_Iflf8jf1_con0ljxz8 X60Qx_496 = newSeqUninit_0_I5mozxi1X60Qbody_0_dra68ls39(IL64(0));
  seq_0_Ixdx2fh1_alg6wab0a X60Qtmp_50 = X60Qx_494;
  eQwasMoved_1_I5vdnla_alg6wab0a((&X60Qx_494));
  seq_0_Iflf8jf1_con0ljxz8 X60Qtmp_51 = X60Qx_495;
  eQwasMoved_1_Ibrk79b1_con0ljxz8((&X60Qx_495));
  seq_0_Iflf8jf1_con0ljxz8 X60Qtmp_52 = X60Qx_496;
  eQwasMoved_1_Ibrk79b1_con0ljxz8((&X60Qx_496));
  Drawing_0_dra68ls39 d_9 = (Drawing_0_dra68ls39){
    .parts_0 = (string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    , .height_0 = IL64(0), .musts_0 = X60Qtmp_50, .marked_0 = X60Qtmp_51, .markedAt_0 = X60Qtmp_52}
  ;
  seq_0_Ixdx2fh1_alg6wab0a notes_6 = newSeqUninit_0_Im3cqd9X60Qbody_0_dra68ls39(IL64(0));
  NF64 lo_4 = 0.0;
  NF64 hi_4 = 0.0;
  range_0_dra68ls39((&(*s_11)), (&(*options_0)), (&lo_4), (&hi_4));
  setMarks_0_dra68ls39((&d_9), (&(*s_11)), (&(*options_0)));
  NB8 X60Qx_497;
  if  ((*options_0).memory_0) {
    {
      X60Qx_497 = (*s_11).viewed_0;}}
  else {
    {
      X60Qx_497 = NIM_FALSE;}}
  ;
  NB8 withMemory_0 = X60Qx_497;
  if  (withMemory_0) {
    {
      drawMemory_0_dra68ls39((&d_9), (&(*s_11)), (&(*options_0)), lo_4, hi_4, (&notes_6));
      d_9.height_0 = ((NI64)(d_9.height_0 + IL64(8)));}}
  ;
  if  ((*options_0).header_0) {
    {
      string_0_sysvq0asl X60Qx_498 = headerText_0_dra68ls39((&(*s_11)));
      text_0_dra68ls39((&d_9), ((NI64)IL64(4)), ((NI64)(d_9.height_0 + IL64(11))), X60Qx_498, (string_0_sysvq0asl){
        .bytes_0 = 1650551811ull, .more_0 = NIM_NIL}
      , (string_0_sysvq0asl){
        .bytes_0 = 128034610115333ull, .more_0 = NIM_NIL}
      );
      d_9.height_0 = ((NI64)(d_9.height_0 + IL64(16)));
      nimStrDestroy(X60Qx_498);}}
  ;
  NB8 X60Qx_499;
  if  ((!withMemory_0)) {
    {
      X60Qx_499 = (!(*options_0).header_0);}}
  else {
    {
      X60Qx_499 = NIM_FALSE;}}
  ;
  NI64 X60Qx_500 = drawGrid_0_dra68ls39((&d_9), (&(*s_11)), (&(*options_0)), lo_4, hi_4, ((NI64)IL64(4)), ((NI64)(((NI64)IL64(332)) - ((NI64)(IL64(2) * ((NI64)IL64(4)))))), X60Qx_499, (&notes_6));
  if  ((!(*options_0).memory_0)) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qcz_3: ;
  if  ((*s_11).viewed_0) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qct_1: ;
  {
    add_0_Ig6072n_cmdqs323n1((&d_9.musts_0), (string_0_sysvq0asl){
      .bytes_0 = 7017206849458435326ull, .more_0 = (&strlit_0_I11400589992867756741_dra68ls39)}
    );}
  XC2QXB4Qce_2: ;
  seq_0_Ixdx2fh1_alg6wab0a words_0 = newSeqUninit_0_Im3cqd9X60Qbody_0_dra68ls39(IL64(0));
  if  ((*options_0).notes_0) {
    {
      words_0 = notes_6;
      eQwasMoved_1_I5vdnla_alg6wab0a((&notes_6));}}
  ;
  openArray_0_Ig73pnk_alg6wab0a X60Qx_501 = toOpenArray_1_I6b60gk1_con0ljxz8((&d_9.musts_0));
  {
    NI64 X60Qii_749 = IL64(0);
    NI64 X60Qii_750 = len_6_Igv2wyu1_con0ljxz8(X60Qx_501);
    if  (X60Qii_749 < X60Qii_750) {
      while  (NIM_TRUE) {
        {
          string_0_sysvq0asl* X60Qii_751 = getQ_11_IggvztrX60Qbody_0_dra68ls39(X60Qx_501, X60Qii_749);
          {
            string_0_sysvq0asl X60Qxc_11 = nimStrDup((*X60Qii_751));
            add_0_Ig6072n_cmdqs323n1((&words_0), X60Qxc_11);}
          X60Qii_749 = ((NI64)(X60Qii_749 + IL64(1)));}
        X60Qii_750 = len_6_Igv2wyu1_con0ljxz8(X60Qx_501);
        if (!(X60Qii_749 < X60Qii_750)) break;}}
    ;
    X60Qii_752: ;}
  XC2QXB4Qlx_4: ;
  addLines_0_dra68ls39((&words_0), (*options_0).legend_0);
  NI64 X60Qx_502 = len_3_Ixq6taz_alg6wab0a(words_0);
  if  (IL64(0) < X60Qx_502) {
    {
      writeNotes_0_dra68ls39((&d_9), words_0, ((NI64)IL64(332)));}}
  ;
  d_9.height_0 = ((NI64)(d_9.height_0 + IL64(6)));
  string_0_sysvq0asl X60Qdc_142 = tupleText_0_dra68ls39((*s_11).shape_0);
  string_0_sysvq0asl X60Qx_503;
  nimStrWasMoved((&X60Qx_503));
  if  (withMemory_0) {
    {
      X60Qx_503 = (string_0_sysvq0asl){
        .bytes_0 = 7526676492963619070ull, .more_0 = (&strlit_0_I10100700499260186758_dra68ls39)}
      ;}}
  else {
    {
      X60Qx_503 = (string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      ;}}
  ;
  string_0_sysvq0asl X60Qdc_143 = X60Qx_503;
  NI64 X60Qx_504 = len_4_sysvq0asl(X60Qdc_142);
  NI64 X60Qx_505 = len_4_sysvq0asl(X60Qdc_143);
  string_0_sysvq0asl X60Qdc_144 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qx_504 + X60Qx_505)) + IL64(18))));
  add_2_sysvq0asl((&X60Qdc_144), (string_0_sysvq0asl){
    .bytes_0 = 7021800530505515518ull, .more_0 = (&strlit_0_I5431948680588065163_dra68ls39)}
  );
  add_2_sysvq0asl((&X60Qdc_144), X60Qdc_142);
  add_2_sysvq0asl((&X60Qdc_144), X60Qdc_143);
  result_45 = finish_0_dra68ls39((&d_9), (&(*options_0)), X60Qdc_144, ((NI64)IL64(332)));
  nimStrDestroy(X60Qdc_144);
  nimStrDestroy(X60Qdc_143);
  nimStrDestroy(X60Qdc_142);
  eQdestroy_1_Ivioh0a_alg6wab0a(words_0);
  eQdestroy_1_Ivioh0a_alg6wab0a(notes_6);
  eQdestroyQ_SX44rawingX2e0X2edra68ls39_0_dra68ls39((&d_9));
  eQdestroy_1_I7a20g9_con0ljxz8(X60Qx_496);
  eQdestroy_1_I7a20g9_con0ljxz8(X60Qx_495);
  eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_494);
  return result_45;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_dra68ls39 draw_2_dra68ls39(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_1, DrawOptions_0_dra68ls39* options_1){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_dra68ls39 result_46;
  {
    {
      nimStrWasMoved((&(*(&result_46)).fld_1));
      returnLabelX60Qh_41: ;}}
  result_46.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_dra68ls39 X60Qx_506 = strided_0_dra68ls39(a_1);
  if  (X60Qx_506.fld_0) {
    result_46.fld_0 = X60Qx_506.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_5 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          Strided_0_dra68ls39* destX60Qh_44 = (&(*(&X60Qx_506)).fld_1);
          {
            nimStrDestroy((*destX60Qh_44).backend_0);
            {
              seq_0_Iotb7mc_alg6wab0a sX60Qh_46 = (*destX60Qh_44).strides_0;
              {
                if  ((!(sX60Qh_46.data_0 == NIM_NIL))) {
                  {
                    NI64 iX60Qh_47 = IL64(0);
                    XC2QXB4QlxX60Qh_48: ;
                    NB8 fencedX60Qh_49;
                    {
                      {
                        fencedX60Qh_49 = NIM_FALSE;
                        returnLabelX60Qh_52: ;}}
                    dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_46.data_0)));
                    seqFenceExit_0_sysvq0asl(fencedX60Qh_49);}}
                ;
                returnLabelX60Qh_50: ;}}
            {
              seq_0_Iotb7mc_alg6wab0a sX60Qh_53 = (*destX60Qh_44).shape_0;
              {
                if  ((!(sX60Qh_53.data_0 == NIM_NIL))) {
                  {
                    NI64 iX60Qh_54 = IL64(0);
                    XC2QXB4QlxX60Qh_55: ;
                    NB8 fencedX60Qh_56;
                    {
                      {
                        fencedX60Qh_56 = NIM_FALSE;
                        returnLabelX60Qh_59: ;}}
                    dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_53.data_0)));
                    seqFenceExit_0_sysvq0asl(fencedX60Qh_56);}}
                ;
                returnLabelX60Qh_57: ;}}
            eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*destX60Qh_44).memory_0));
            returnLabelX60Qh_45: ;}}
        returnLabelX60Qh_43: ;}}
    exc_0_sysvq0asl = X60QexitExc_5;
    return result_46;}
  ;
  string_0_sysvq0asl* X60Qlhs_53 = (&result_46.fld_1);
  nimStrDestroy((*X60Qlhs_53));
  string_0_sysvq0asl X60Qxc_12 = draw_1_dra68ls39((&X60Qx_506.fld_1), (&(*options_1)));
  (*X60Qlhs_53) = X60Qxc_12;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_6 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        Strided_0_dra68ls39* destX60Qh_62 = (&(*(&X60Qx_506)).fld_1);
        {
          nimStrDestroy((*destX60Qh_62).backend_0);
          {
            seq_0_Iotb7mc_alg6wab0a sX60Qh_64 = (*destX60Qh_62).strides_0;
            {
              if  ((!(sX60Qh_64.data_0 == NIM_NIL))) {
                {
                  NI64 iX60Qh_65 = IL64(0);
                  XC2QXB4QlxX60Qh_66: ;
                  NB8 fencedX60Qh_67;
                  {
                    {
                      fencedX60Qh_67 = NIM_FALSE;
                      returnLabelX60Qh_70: ;}}
                  dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_64.data_0)));
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_67);}}
              ;
              returnLabelX60Qh_68: ;}}
          {
            seq_0_Iotb7mc_alg6wab0a sX60Qh_71 = (*destX60Qh_62).shape_0;
            {
              if  ((!(sX60Qh_71.data_0 == NIM_NIL))) {
                {
                  NI64 iX60Qh_72 = IL64(0);
                  XC2QXB4QlxX60Qh_73: ;
                  NB8 fencedX60Qh_74;
                  {
                    {
                      fencedX60Qh_74 = NIM_FALSE;
                      returnLabelX60Qh_77: ;}}
                  dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_71.data_0)));
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_74);}}
              ;
              returnLabelX60Qh_75: ;}}
          eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*destX60Qh_62).memory_0));
          returnLabelX60Qh_63: ;}}
      returnLabelX60Qh_61: ;}}
  exc_0_sysvq0asl = X60QexitExc_6;
  return result_46;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_dra68ls39 draw_3_dra68ls39(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_2, NB8 memory_1, NB8 header_1, NB8 notes_5, NB8 arrows_1, NB8 numbers_1, NI64 edge_2, seq_0_Iotb7mc_alg6wab0a mark_1, string_0_sysvq0asl legend_1, NB8 style_1){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_dra68ls39 result_47;
  {
    {
      nimStrWasMoved((&(*(&result_47)).fld_1));
      returnLabelX60Qh_79: ;}}
  result_47.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_dra68ls39 X60Qx_507 = strided_0_dra68ls39(a_2);
  if  (X60Qx_507.fld_0) {
    result_47.fld_0 = X60Qx_507.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_7 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          Strided_0_dra68ls39* destX60Qh_82 = (&(*(&X60Qx_507)).fld_1);
          {
            nimStrDestroy((*destX60Qh_82).backend_0);
            {
              seq_0_Iotb7mc_alg6wab0a sX60Qh_84 = (*destX60Qh_82).strides_0;
              {
                if  ((!(sX60Qh_84.data_0 == NIM_NIL))) {
                  {
                    NI64 iX60Qh_85 = IL64(0);
                    XC2QXB4QlxX60Qh_86: ;
                    NB8 fencedX60Qh_87;
                    {
                      {
                        fencedX60Qh_87 = NIM_FALSE;
                        returnLabelX60Qh_90: ;}}
                    dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_84.data_0)));
                    seqFenceExit_0_sysvq0asl(fencedX60Qh_87);}}
                ;
                returnLabelX60Qh_88: ;}}
            {
              seq_0_Iotb7mc_alg6wab0a sX60Qh_91 = (*destX60Qh_82).shape_0;
              {
                if  ((!(sX60Qh_91.data_0 == NIM_NIL))) {
                  {
                    NI64 iX60Qh_92 = IL64(0);
                    XC2QXB4QlxX60Qh_93: ;
                    NB8 fencedX60Qh_94;
                    {
                      {
                        fencedX60Qh_94 = NIM_FALSE;
                        returnLabelX60Qh_97: ;}}
                    dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_91.data_0)));
                    seqFenceExit_0_sysvq0asl(fencedX60Qh_94);}}
                ;
                returnLabelX60Qh_95: ;}}
            eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*destX60Qh_82).memory_0));
            returnLabelX60Qh_83: ;}}
        returnLabelX60Qh_81: ;}}
    exc_0_sysvq0asl = X60QexitExc_7;
    return result_47;}
  ;
  DrawOptions_0_dra68ls39 X60Qx_508 = drawOptions_0_dra68ls39(memory_1, numbers_1, style_1, IL64(-1), NIM_TRUE, NIM_TRUE, arrows_1, notes_5, NIM_FALSE, IL64(0), legend_1, edge_2, header_1, mark_1);
  string_0_sysvq0asl* X60Qlhs_54 = (&result_47.fld_1);
  nimStrDestroy((*X60Qlhs_54));
  string_0_sysvq0asl X60Qxc_13 = draw_1_dra68ls39((&X60Qx_507.fld_1), (&X60Qx_508));
  (*X60Qlhs_54) = X60Qxc_13;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_8 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        seq_0_Iysn62v1_con0ljxz8 sX60Qh_100 = (*(&X60Qx_508)).keep_0;
        {
          if  ((!(sX60Qh_100.data_0 == NIM_NIL))) {
            {
              NI64 iX60Qh_101 = IL64(0);
              if  (iX60Qh_101 < sX60Qh_100.len_0) {
                while  (NIM_TRUE) {
                  {
                    {
                      seq_0_Iotb7mc_alg6wab0a sX60Qh_105 = sX60Qh_100.data_0[iX60Qh_101];
                      {
                        if  ((!(sX60Qh_105.data_0 == NIM_NIL))) {
                          {
                            NI64 iX60Qh_106 = IL64(0);
                            XC2QXB4QlxX60Qh_107: ;
                            NB8 fencedX60Qh_108;
                            {
                              {
                                fencedX60Qh_108 = NIM_FALSE;
                                returnLabelX60Qh_111: ;}}
                            dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_105.data_0)));
                            seqFenceExit_0_sysvq0asl(fencedX60Qh_108);}}
                        ;
                        returnLabelX60Qh_109: ;}}
                    iX60Qh_101 = ((NI64)(iX60Qh_101 + IL64(1)));}
                  if (!(iX60Qh_101 < sX60Qh_100.len_0)) break;}}
              ;
              XC2QXB4QlxX60Qh_102: ;
              NB8 fencedX60Qh_103;
              {
                {
                  fencedX60Qh_103 = NIM_FALSE;
                  returnLabelX60Qh_113: ;}}
              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_100.data_0)));
              seqFenceExit_0_sysvq0asl(fencedX60Qh_103);}}
          ;
          returnLabelX60Qh_104: ;}}
      nimStrDestroy((*(&X60Qx_508)).legend_0);
      {
        seq_0_I99ua0k1_dra68ls39 sX60Qh_114 = (*(&X60Qx_508)).axes_0;
        {
          if  ((!(sX60Qh_114.data_0 == NIM_NIL))) {
            {
              NI64 iX60Qh_115 = IL64(0);
              if  (iX60Qh_115 < sX60Qh_114.len_0) {
                while  (NIM_TRUE) {
                  {
                    {
                      Axis_0_dra68ls39* destX60Qh_119 = (&sX60Qh_114.data_0[iX60Qh_115]);
                      {
                        {
                          seq_0_Ixdx2fh1_alg6wab0a sX60Qh_121 = (*destX60Qh_119).labels_0;
                          {
                            if  ((!(sX60Qh_121.data_0 == NIM_NIL))) {
                              {
                                NI64 iX60Qh_122 = IL64(0);
                                if  (iX60Qh_122 < sX60Qh_121.len_0) {
                                  while  (NIM_TRUE) {
                                    {
                                      nimStrDestroy(sX60Qh_121.data_0[iX60Qh_122]);
                                      iX60Qh_122 = ((NI64)(iX60Qh_122 + IL64(1)));}
                                    if (!(iX60Qh_122 < sX60Qh_121.len_0)) break;}}
                                ;
                                XC2QXB4QlxX60Qh_123: ;
                                NB8 fencedX60Qh_124 = seqFenceEnter_0_I3rm6rj_alg6wab0a();
                                dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_121.data_0)));
                                seqFenceExit_0_sysvq0asl(fencedX60Qh_124);}}
                            ;
                            returnLabelX60Qh_125: ;}}
                        nimStrDestroy((*destX60Qh_119).one_0);
                        nimStrDestroy((*destX60Qh_119).name_0);
                        returnLabelX60Qh_120: ;}}
                    iX60Qh_115 = ((NI64)(iX60Qh_115 + IL64(1)));}
                  if (!(iX60Qh_115 < sX60Qh_114.len_0)) break;}}
              ;
              XC2QXB4QlxX60Qh_116: ;
              NB8 fencedX60Qh_117;
              {
                {
                  fencedX60Qh_117 = NIM_FALSE;
                  returnLabelX60Qh_127: ;}}
              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_114.data_0)));
              seqFenceExit_0_sysvq0asl(fencedX60Qh_117);}}
          ;
          returnLabelX60Qh_118: ;}}
      {
        seq_0_Iotb7mc_alg6wab0a sX60Qh_128 = (*(&X60Qx_508)).mark_0;
        {
          if  ((!(sX60Qh_128.data_0 == NIM_NIL))) {
            {
              NI64 iX60Qh_129 = IL64(0);
              XC2QXB4QlxX60Qh_130: ;
              NB8 fencedX60Qh_131;
              {
                {
                  fencedX60Qh_131 = NIM_FALSE;
                  returnLabelX60Qh_134: ;}}
              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_128.data_0)));
              seqFenceExit_0_sysvq0asl(fencedX60Qh_131);}}
          ;
          returnLabelX60Qh_132: ;}}
      returnLabelX60Qh_99: ;}}
  {
    {
      {
        Strided_0_dra68ls39* destX60Qh_137 = (&(*(&X60Qx_507)).fld_1);
        {
          nimStrDestroy((*destX60Qh_137).backend_0);
          {
            seq_0_Iotb7mc_alg6wab0a sX60Qh_139 = (*destX60Qh_137).strides_0;
            {
              if  ((!(sX60Qh_139.data_0 == NIM_NIL))) {
                {
                  NI64 iX60Qh_140 = IL64(0);
                  XC2QXB4QlxX60Qh_141: ;
                  NB8 fencedX60Qh_142;
                  {
                    {
                      fencedX60Qh_142 = NIM_FALSE;
                      returnLabelX60Qh_145: ;}}
                  dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_139.data_0)));
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_142);}}
              ;
              returnLabelX60Qh_143: ;}}
          {
            seq_0_Iotb7mc_alg6wab0a sX60Qh_146 = (*destX60Qh_137).shape_0;
            {
              if  ((!(sX60Qh_146.data_0 == NIM_NIL))) {
                {
                  NI64 iX60Qh_147 = IL64(0);
                  XC2QXB4QlxX60Qh_148: ;
                  NB8 fencedX60Qh_149;
                  {
                    {
                      fencedX60Qh_149 = NIM_FALSE;
                      returnLabelX60Qh_152: ;}}
                  dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_146.data_0)));
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_149);}}
              ;
              returnLabelX60Qh_150: ;}}
          eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*destX60Qh_137).memory_0));
          returnLabelX60Qh_138: ;}}
      returnLabelX60Qh_136: ;}}
  exc_0_sysvq0asl = X60QexitExc_8;
  return result_47;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 itemsReadBy_0_dra68ls39(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_3, X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* view_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 result_48;
  {
    {
      {
        seq_0_Iotb7mc_alg6wab0a* sX60Qh_155 = (&(*(&result_48)).fld_1);
        {
          (*sX60Qh_155).len_0 = IL64(0);
          (*sX60Qh_155).data_0 = NIM_NIL;
          returnLabelX60Qh_156: ;}}
      returnLabelX60Qh_154: ;}}
  result_48.fld_0 = IL64(0);
  seq_0_Iotb7mc_alg6wab0a* X60Qlhs_55 = (&result_48.fld_1);
  {
    seq_0_Iotb7mc_alg6wab0a sX60Qh_157 = (*X60Qlhs_55);
    {
      if  ((!(sX60Qh_157.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_158 = IL64(0);
          XC2QXB4QlxX60Qh_159: ;
          NB8 fencedX60Qh_160;
          {
            {
              fencedX60Qh_160 = NIM_FALSE;
              returnLabelX60Qh_163: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_157.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_160);}}
      ;
      returnLabelX60Qh_161: ;}}
  seq_0_Iotb7mc_alg6wab0a X60Qxc_14;
  {
    {
      X60Qxc_14 = (seq_0_Iotb7mc_alg6wab0a){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_169: ;}}
  (*X60Qlhs_55) = X60Qxc_14;
  NB8 X60Qx_509 = sharesMemory_0_bachjlq201(a_3, view_0);
  if  ((!X60Qx_509)) {
    {
      ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1((string_0_sysvq0asl){
        .bytes_0 = 7301024859611752958ull, .more_0 = (&strlit_0_I11830027860870768109_dra68ls39)}
      );
      if  (X60QcanRaise_0) {
        result_48.fld_0 = X60QcanRaise_0;
        return result_48;}
      ;}}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_dra68ls39 whole_1 = strided_0_dra68ls39(a_3);
  if  (whole_1.fld_0) {
    result_48.fld_0 = whole_1.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_9 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          Strided_0_dra68ls39* destX60Qh_179 = (&(*(&whole_1)).fld_1);
          {
            nimStrDestroy((*destX60Qh_179).backend_0);
            {
              seq_0_Iotb7mc_alg6wab0a sX60Qh_181 = (*destX60Qh_179).strides_0;
              {
                if  ((!(sX60Qh_181.data_0 == NIM_NIL))) {
                  {
                    NI64 iX60Qh_182 = IL64(0);
                    XC2QXB4QlxX60Qh_183: ;
                    NB8 fencedX60Qh_184;
                    {
                      {
                        fencedX60Qh_184 = NIM_FALSE;
                        returnLabelX60Qh_187: ;}}
                    dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_181.data_0)));
                    seqFenceExit_0_sysvq0asl(fencedX60Qh_184);}}
                ;
                returnLabelX60Qh_185: ;}}
            {
              seq_0_Iotb7mc_alg6wab0a sX60Qh_188 = (*destX60Qh_179).shape_0;
              {
                if  ((!(sX60Qh_188.data_0 == NIM_NIL))) {
                  {
                    NI64 iX60Qh_189 = IL64(0);
                    XC2QXB4QlxX60Qh_190: ;
                    NB8 fencedX60Qh_191;
                    {
                      {
                        fencedX60Qh_191 = NIM_FALSE;
                        returnLabelX60Qh_194: ;}}
                    dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_188.data_0)));
                    seqFenceExit_0_sysvq0asl(fencedX60Qh_191);}}
                ;
                returnLabelX60Qh_192: ;}}
            eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*destX60Qh_179).memory_0));
            returnLabelX60Qh_180: ;}}
        returnLabelX60Qh_178: ;}}
    exc_0_sysvq0asl = X60QexitExc_9;
    return result_48;}
  ;
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_dra68ls39 X60Qx_510 = strided_0_dra68ls39(view_0);
  if  (X60Qx_510.fld_0) {
    result_48.fld_0 = X60Qx_510.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_10 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          Strided_0_dra68ls39* destX60Qh_197 = (&(*(&X60Qx_510)).fld_1);
          {
            nimStrDestroy((*destX60Qh_197).backend_0);
            {
              seq_0_Iotb7mc_alg6wab0a sX60Qh_199 = (*destX60Qh_197).strides_0;
              {
                if  ((!(sX60Qh_199.data_0 == NIM_NIL))) {
                  {
                    NI64 iX60Qh_200 = IL64(0);
                    XC2QXB4QlxX60Qh_201: ;
                    NB8 fencedX60Qh_202;
                    {
                      {
                        fencedX60Qh_202 = NIM_FALSE;
                        returnLabelX60Qh_205: ;}}
                    dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_199.data_0)));
                    seqFenceExit_0_sysvq0asl(fencedX60Qh_202);}}
                ;
                returnLabelX60Qh_203: ;}}
            {
              seq_0_Iotb7mc_alg6wab0a sX60Qh_206 = (*destX60Qh_197).shape_0;
              {
                if  ((!(sX60Qh_206.data_0 == NIM_NIL))) {
                  {
                    NI64 iX60Qh_207 = IL64(0);
                    XC2QXB4QlxX60Qh_208: ;
                    NB8 fencedX60Qh_209;
                    {
                      {
                        fencedX60Qh_209 = NIM_FALSE;
                        returnLabelX60Qh_212: ;}}
                    dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_206.data_0)));
                    seqFenceExit_0_sysvq0asl(fencedX60Qh_209);}}
                ;
                returnLabelX60Qh_210: ;}}
            eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*destX60Qh_197).memory_0));
            returnLabelX60Qh_198: ;}}
        returnLabelX60Qh_196: ;}}
    {
      {
        {
          Strided_0_dra68ls39* destX60Qh_215 = (&(*(&whole_1)).fld_1);
          {
            nimStrDestroy((*destX60Qh_215).backend_0);
            {
              seq_0_Iotb7mc_alg6wab0a sX60Qh_217 = (*destX60Qh_215).strides_0;
              {
                if  ((!(sX60Qh_217.data_0 == NIM_NIL))) {
                  {
                    NI64 iX60Qh_218 = IL64(0);
                    XC2QXB4QlxX60Qh_219: ;
                    NB8 fencedX60Qh_220;
                    {
                      {
                        fencedX60Qh_220 = NIM_FALSE;
                        returnLabelX60Qh_223: ;}}
                    dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_217.data_0)));
                    seqFenceExit_0_sysvq0asl(fencedX60Qh_220);}}
                ;
                returnLabelX60Qh_221: ;}}
            {
              seq_0_Iotb7mc_alg6wab0a sX60Qh_224 = (*destX60Qh_215).shape_0;
              {
                if  ((!(sX60Qh_224.data_0 == NIM_NIL))) {
                  {
                    NI64 iX60Qh_225 = IL64(0);
                    XC2QXB4QlxX60Qh_226: ;
                    NB8 fencedX60Qh_227;
                    {
                      {
                        fencedX60Qh_227 = NIM_FALSE;
                        returnLabelX60Qh_230: ;}}
                    dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_224.data_0)));
                    seqFenceExit_0_sysvq0asl(fencedX60Qh_227);}}
                ;
                returnLabelX60Qh_228: ;}}
            eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*destX60Qh_215).memory_0));
            returnLabelX60Qh_216: ;}}
        returnLabelX60Qh_214: ;}}
    exc_0_sysvq0asl = X60QexitExc_10;
    return result_48;}
  ;
  seq_0_Iflf8jf1_con0ljxz8 used_1 = reads_0_dra68ls39((&X60Qx_510.fld_1));
  NI64 X60Qx_511;
  {
    {
      X60Qx_511 = whole_1.fld_1.shape_0.len_0;
      returnLabelX60Qh_233: ;}}
  seq_0_Iotb7mc_alg6wab0a index_4 = newSeq_1_Ifq0odo1X60Qbody_0_dra68ls39(X60Qx_511);
  NI64 X60Qx_512 = size_0_val65rcmq1(whole_1.fld_1.shape_0);
  {
    NI64 X60Qlf_71 = IL64(0);
    NI64 X60Qii_753 = X60Qlf_71;
    if  (X60Qii_753 < X60Qx_512) {
      while  (NIM_TRUE) {
        {
          {
            NI64 X60Qii_755 = position_0_dra68ls39((&whole_1.fld_1), index_4);
            {
              if  ((!(IL64(0) <= X60Qii_755))) {
                {
                  goto X60Qii_758;}}
              ;
              {
                NI64 X60Qii_756;
                {
                  {
                    X60Qii_756 = used_1.len_0;
                    returnLabelX60Qh_236: ;}}
                if  ((!(X60Qii_755 < X60Qii_756))) {
                  {
                    goto X60Qii_758;}}
                ;}
              {
                NB8* X60Qii_757;
                {
                  {
                    X60Qii_757 = (&(*(&used_1)).data_0[X60Qii_755]);
                    returnLabelX60Qh_240: ;}}
                if  ((!(*X60Qii_757))) {
                  {
                    goto X60Qii_758;}}
                ;}
              {
                seq_0_Iotb7mc_alg6wab0a* sX60Qh_241 = (&result_48.fld_1);
                {
                  NB8 fencedX60Qh_243;
                  {
                    {
                      fencedX60Qh_243 = NIM_FALSE;
                      returnLabelX60Qh_252: ;}}
                  NI64 LX60Qh_244 = (*sX60Qh_241).len_0;
                  {
                    NI64 X60QxX60Qh_245;
                    {
                      seq_0_Iotb7mc_alg6wab0a sX60Qh_253 = (*sX60Qh_241);
                      {
                        if  ((!(sX60Qh_253.data_0 == NIM_NIL))) {
                          {
                            NI64 X60QxX60Qh_256 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_253.data_0)));
                            X60QxX60Qh_245 = X60QxX60Qh_256;}}
                        else {
                          {
                            X60QxX60Qh_245 = IL64(0);}}
                        ;
                        returnLabelX60Qh_257: ;}}
                    if  ((!(X60QxX60Qh_245 < ((NI64)(((NI64)(LX60Qh_244 * sizeof(NI64))) + sizeof(NI64)))))) {
                      goto X60QLX60Qh_247;}
                    ;
                    {
                      NB8 X60QxX60Qh_246 = resize_0_Itn1ieo1_ask5c81m5(sX60Qh_241, IL64(1));
                      if  (X60QxX60Qh_246) {
                        goto X60QLX60Qh_247;}
                      ;}
                    seqFenceExit_0_sysvq0asl(fencedX60Qh_243);}
                  goto X60QLX60Qh_249;
                  X60QLX60Qh_247: ;
                  {
                    (*sX60Qh_241).data_0[LX60Qh_244] = X60Qii_753;
                    NI64* X60QdesugarX60Qh_248 = (&(*sX60Qh_241).len_0);
                    (*X60QdesugarX60Qh_248) = ((NI64)((*X60QdesugarX60Qh_248) + IL64(1)));
                    seqFenceExit_0_sysvq0asl(fencedX60Qh_243);}
                  X60QLX60Qh_249: ;
                  returnLabelX60Qh_250: ;}}}
            X60Qii_758: ;
            NI64 X60Qii_759;
            {
              {
                X60Qii_759 = whole_1.fld_1.shape_0.len_0;
                returnLabelX60Qh_260: ;}}
            NI64 X60Qii_760 = ((NI64)(X60Qii_759 - IL64(1)));
            if  (IL64(0) <= X60Qii_760) {
              while  (NIM_TRUE) {
                {
                  NI64* X60Qii_761 = getQ_8_Ii9b88k_ans73xenm((&index_4), X60Qii_760);
                  {
                    NI64 elemX60Qh_263 = ((NI64)((*X60Qii_761) + IL64(1)));
                    {
                      if  ((!(X60Qii_760 < (*(&index_4)).len_0))) {
                        panic_0_sysvq0asl((string_0_sysvq0asl){
                          .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I254376287442003950_bufycwoyy1)}
                        );}
                      ;
                      if  ((!(IL64(0) <= X60Qii_760))) {
                        panic_0_sysvq0asl((string_0_sysvq0asl){
                          .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I5800680306735620323_bufycwoyy1)}
                        );}
                      ;
                      putQ_8_Ijgx1q61X60Qbody_0_dra68ls39((&index_4), X60Qii_760, elemX60Qh_263);
                      returnLabelX60Qh_264: ;}}
                  NI64* X60Qii_762 = getQ_8_Ii9b88k_ans73xenm((&index_4), X60Qii_760);
                  NI64* X60Qii_763 = getQ_8_Ii9b88kX60Qbody_0_dra68ls39((&whole_1.fld_1.shape_0), X60Qii_760);
                  if  ((*X60Qii_762) < (*X60Qii_763)) {
                    {
                      goto X60Qii_764;}}
                  ;
                  putQ_8_Ijgx1q61_bufycwoyy1((&index_4), X60Qii_760, IL64(0));
                  X60Qii_760 = ((NI64)(X60Qii_760 - IL64(1)));}
                if (!(IL64(0) <= X60Qii_760)) break;}}
            ;
            X60Qii_764: ;}
          X60Qii_753 = ((NI64)(X60Qii_753 + IL64(1)));}
        if (!(X60Qii_753 < X60Qx_512)) break;}}
    ;
    X60Qii_754: ;}
  XC2QXB4Qlx_1: ;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_11 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  eQdestroy_1_Iez2nr5_alg6wab0a(index_4);
  eQdestroy_1_I7a20g9_con0ljxz8(used_1);
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_dra68ls39((&X60Qx_510));
  eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_dra68ls39((&whole_1));
  exc_0_sysvq0asl = X60QexitExc_11;
  return result_48;}
NI64 findFrom_0_dra68ls39(string_0_sysvq0asl s_12, string_0_sysvq0asl sub_0, NI64 start_0){
  NI64 result_49;
  result_49 = IL64(-1);
  NI64 i_11 = start_0;
  NI64 X60Qx_520 = len_4_sysvq0asl(sub_0);
  NI64 X60Qx_521 = len_4_sysvq0asl(s_12);
  if  (((NI64)(i_11 + X60Qx_520)) <= X60Qx_521) {
    while  (NIM_TRUE) {
      {
        NB8 same_1 = NIM_TRUE;
        NI64 X60Qx_522 = len_4_sysvq0asl(sub_0);
        {
          NI64 X60Qlf_73 = IL64(0);
          NI64 X60Qii_765 = X60Qlf_73;
          if  (X60Qii_765 < X60Qx_522) {
            while  (NIM_TRUE) {
              {
                {
                  NC8 X60Qii_767 = getQ_10_sysvq0asl(s_12, ((NI64)(i_11 + X60Qii_765)));
                  NC8 X60Qii_768 = getQX60Qbody_10_sysvq0asl(sub_0, X60Qii_765);
                  if  ((!(X60Qii_767 == X60Qii_768))) {
                    {
                      same_1 = NIM_FALSE;
                      goto XC2QXB4Qlx_3;}}
                  ;}
                X60Qii_765 = ((NI64)(X60Qii_765 + IL64(1)));}
              if (!(X60Qii_765 < X60Qx_522)) break;}}
          ;
          X60Qii_766: ;}
        XC2QXB4Qlx_3: ;
        if  (same_1) {
          {
            result_49 = i_11;
            return result_49;}}
        ;
        i_11 = ((NI64)(i_11 + IL64(1)));}
      X60Qx_520 = len_4_sysvq0asl(sub_0);
      X60Qx_521 = len_4_sysvq0asl(s_12);
      if (!(((NI64)(i_11 + X60Qx_520)) <= X60Qx_521)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  return result_49;}
string_0_sysvq0asl withoutStyle_0_dra68ls39(string_0_sysvq0asl svg_0){
  string_0_sysvq0asl result_50;
  nimStrWasMoved((&result_50));
  NI64 first_0 = findFrom_0_dra68ls39(svg_0, (string_0_sysvq0asl){
    .bytes_0 = 4496119071899859975ull, .more_0 = NIM_NIL}
  , IL64(0));
  NI64 X60Qx_525;
  if  (IL64(0) <= first_0) {
    {
      NI64 X60Qx_526 = findFrom_0_dra68ls39(svg_0, (string_0_sysvq0asl){
        .bytes_0 = 7142836979262176510ull, .more_0 = (&strlit_0_I4457453039900930442_dra68ls39)}
      , first_0);
      X60Qx_525 = X60Qx_526;}}
  else {
    {
      X60Qx_525 = IL64(-1);}}
  ;
  NI64 paper_0 = X60Qx_525;
  NI64 X60Qx_527;
  if  (IL64(0) <= paper_0) {
    {
      NI64 X60Qx_528 = findFrom_0_dra68ls39(svg_0, (string_0_sysvq0asl){
        .bytes_0 = 4075266ull, .more_0 = NIM_NIL}
      , paper_0);
      X60Qx_527 = X60Qx_528;}}
  else {
    {
      X60Qx_527 = IL64(-1);}}
  ;
  NI64 last_2 = X60Qx_527;
  if  (last_2 < IL64(0)) {
    {
      string_0_sysvq0asl X60Qxc_15 = nimStrDup(svg_0);
      return X60Qxc_15;}}
  ;
  result_50 = (string_0_sysvq0asl){
    .bytes_0 = 0ull, .more_0 = NIM_NIL}
  ;
  NI64 alone_0 = findFrom_0_dra68ls39(svg_0, (string_0_sysvq0asl){
    .bytes_0 = 2478508594776055815ull, .more_0 = NIM_NIL}
  , IL64(0));
  {
    NI64 X60Qlf_75 = IL64(0);
    NI64 X60Qii_769 = X60Qlf_75;
    if  (X60Qii_769 < first_0) {
      while  (NIM_TRUE) {
        {
          {
            {
              if  ((!(IL64(0) <= alone_0))) {
                goto X60Qii_774;}
              ;
              X60Qii_771: ;
              if  ((!(alone_0 <= X60Qii_769))) {
                goto X60Qii_774;}
              ;
              X60Qii_772: ;
              if  ((!(X60Qii_769 < ((NI64)(alone_0 + IL64(6)))))) {
                goto X60Qii_774;}
              ;
              X60Qii_773: ;
              {
                goto X60Qii_776;}
              X60Qii_774: ;
              NC8 X60Qii_775 = getQ_10_sysvq0asl(svg_0, X60Qii_769);
              add_1_sysvq0asl((&result_50), X60Qii_775);}
            X60Qii_776: ;}
          X60Qii_769 = ((NI64)(X60Qii_769 + IL64(1)));}
        if (!(X60Qii_769 < first_0)) break;}}
    ;
    X60Qii_770: ;}
  XC2QXB4Qlx_1: ;
  NI64 X60Qx_530 = len_4_sysvq0asl(svg_0);
  {
    NI64 X60Qlf_77 = ((NI64)(last_2 + IL64(2)));
    NI64 X60Qii_777 = X60Qlf_77;
    if  (X60Qii_777 < X60Qx_530) {
      while  (NIM_TRUE) {
        {
          {
            NC8 X60Qii_779 = getQ_10_sysvq0asl(svg_0, X60Qii_777);
            add_1_sysvq0asl((&result_50), X60Qii_779);}
          X60Qii_777 = ((NI64)(X60Qii_777 + IL64(1)));}
        if (!(X60Qii_777 < X60Qx_530)) break;}}
    ;
    X60Qii_778: ;}
  XC2QXB4Qlx_7: ;
  return result_50;}
string_0_sysvq0asl drawBeside_0_dra68ls39(seq_0_Ih8nqox1_dra68ls39 arrays_0, seq_0_Ixdx2fh1_alg6wab0a between_1, DrawOptions_0_dra68ls39* options_2){
  string_0_sysvq0asl result_51;
  nimStrWasMoved((&result_51));
  seq_0_Ixdx2fh1_alg6wab0a X60Qx_532;
  {
    {
      X60Qx_532 = (seq_0_Ixdx2fh1_alg6wab0a){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_270: ;}}
  seq_0_Iflf8jf1_con0ljxz8 X60Qx_533;
  {
    {
      X60Qx_533 = (seq_0_Iflf8jf1_con0ljxz8){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_283: ;}}
  seq_0_Iflf8jf1_con0ljxz8 X60Qx_534;
  {
    {
      X60Qx_534 = (seq_0_Iflf8jf1_con0ljxz8){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_296: ;}}
  seq_0_Ixdx2fh1_alg6wab0a X60Qtmp_56 = X60Qx_532;
  {
    {
      (*(&X60Qx_532)).len_0 = IL64(0);
      (*(&X60Qx_532)).data_0 = NIM_NIL;
      returnLabelX60Qh_305: ;}}
  seq_0_Iflf8jf1_con0ljxz8 X60Qtmp_57 = X60Qx_533;
  {
    {
      (*(&X60Qx_533)).len_0 = IL64(0);
      (*(&X60Qx_533)).data_0 = NIM_NIL;
      returnLabelX60Qh_307: ;}}
  seq_0_Iflf8jf1_con0ljxz8 X60Qtmp_58 = X60Qx_534;
  {
    {
      (*(&X60Qx_534)).len_0 = IL64(0);
      (*(&X60Qx_534)).data_0 = NIM_NIL;
      returnLabelX60Qh_309: ;}}
  Drawing_0_dra68ls39 d_10 = (Drawing_0_dra68ls39){
    .parts_0 = (string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    , .height_0 = IL64(0), .musts_0 = X60Qtmp_56, .marked_0 = X60Qtmp_57, .markedAt_0 = X60Qtmp_58}
  ;
  seq_0_Ixdx2fh1_alg6wab0a notes_7;
  {
    {
      notes_7 = (seq_0_Ixdx2fh1_alg6wab0a){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_315: ;}}
  NF64 lo_5 = (*options_2).lo_0;
  NF64 hi_5 = (*options_2).hi_0;
  if  (hi_5 <= lo_5) {
    {
      NI64 X60Qx_535;
      {
        {
          X60Qx_535 = arrays_0.len_0;
          returnLabelX60Qh_325: ;}}
      {
        NI64 X60Qlf_79 = IL64(0);
        NI64 X60Qii_780 = X60Qlf_79;
        if  (X60Qii_780 < X60Qx_535) {
          while  (NIM_TRUE) {
            {
              {
                NF64 X60Qii_782 = 0.0;
                NF64 X60Qii_783 = 0.0;
                Strided_0_dra68ls39* X60Qii_784;
                {
                  {
                    X60Qii_784 = (&(*(&arrays_0)).data_0[X60Qii_780]);
                    returnLabelX60Qh_329: ;}}
                range_0_dra68ls39((&(*X60Qii_784)), (&(*options_2)), (&X60Qii_782), (&X60Qii_783));
                if  (X60Qii_780 == IL64(0)) {
                  goto X60Qii_786;}
                ;
                X60Qii_785: ;
                if  ((!(X60Qii_782 < lo_5))) {
                  goto X60Qii_787;}
                ;
                X60Qii_786: ;
                {
                  lo_5 = X60Qii_782;}
                X60Qii_787: ;
                if  (X60Qii_780 == IL64(0)) {
                  goto X60Qii_789;}
                ;
                X60Qii_788: ;
                if  ((!(hi_5 < X60Qii_783))) {
                  goto X60Qii_790;}
                ;
                X60Qii_789: ;
                {
                  hi_5 = X60Qii_783;}
                X60Qii_790: ;}
              X60Qii_780 = ((NI64)(X60Qii_780 + IL64(1)));}
            if (!(X60Qii_780 < X60Qx_535)) break;}}
        ;
        X60Qii_781: ;}
      XC2QXB4Qlx_1: ;}}
  ;
  DrawOptions_0_dra68ls39 o_11 = eQdupQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&(*options_2)));
  o_11.sel_0 = IL64(-1);
  seq_0_Iotb7mc_alg6wab0a X60Qx_537;
  {
    {
      X60Qx_537 = (seq_0_Iotb7mc_alg6wab0a){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_335: ;}}
  seq_0_Iotb7mc_alg6wab0a* X60Qlhs_59 = (&o_11.mark_0);
  {
    seq_0_Iotb7mc_alg6wab0a sX60Qh_343 = (*X60Qlhs_59);
    {
      if  ((!(sX60Qh_343.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_344 = IL64(0);
          XC2QXB4QlxX60Qh_345: ;
          NB8 fencedX60Qh_346;
          {
            {
              fencedX60Qh_346 = NIM_FALSE;
              returnLabelX60Qh_349: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_343.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_346);}}
      ;
      returnLabelX60Qh_347: ;}}
  (*X60Qlhs_59) = X60Qx_537;
  NI64 x_11 = ((NI64)IL64(4));
  NI64 bottom_0 = IL64(0);
  NI64 X60Qx_538;
  NI64 X60Qx_539;
  {
    {
      X60Qx_539 = arrays_0.len_0;
      returnLabelX60Qh_352: ;}}
  if  (IL64(0) < X60Qx_539) {
    {
      NI64 X60Qx_540;
      {
        {
          X60Qx_540 = arrays_0.len_0;
          returnLabelX60Qh_355: ;}}
      NI64 X60Qx_541;
      {
        {
          X60Qx_541 = arrays_0.len_0;
          returnLabelX60Qh_358: ;}}
      X60Qx_538 = ((NI64)_Qlengc_sdiv64(((NI64)(((NI64)(((NI64)IL64(332)) - ((NI64)(IL64(2) * ((NI64)IL64(4)))))) - ((NI64)(IL64(22) * ((NI64)(X60Qx_540 - IL64(1))))))), X60Qx_541));}}
  else {
    {
      X60Qx_538 = IL64(0);}}
  ;
  NI64 each_0 = X60Qx_538;
  NI64 X60Qx_542;
  {
    {
      X60Qx_542 = arrays_0.len_0;
      returnLabelX60Qh_361: ;}}
  {
    NI64 X60Qlf_81 = IL64(0);
    NI64 X60Qii_791 = X60Qlf_81;
    if  (X60Qii_791 < X60Qx_542) {
      while  (NIM_TRUE) {
        {
          {
            d_10.height_0 = IL64(0);
            seq_0_Ixdx2fh1_alg6wab0a X60Qii_793;
            {
              {
                X60Qii_793 = (seq_0_Ixdx2fh1_alg6wab0a){
                  .len_0 = IL64(0), .data_0 = NIM_NIL}
                ;
                returnLabelX60Qh_367: ;}}
            if  (IL64(0) < X60Qii_791) {
              {
                NI64 X60Qii_794;
                Strided_0_dra68ls39* X60Qii_795;
                {
                  {
                    X60Qii_795 = (&(*(&arrays_0)).data_0[X60Qii_791]);
                    returnLabelX60Qh_378: ;}}
                NI64 X60Qii_796;
                {
                  {
                    X60Qii_796 = (*X60Qii_795).shape_0.len_0;
                    returnLabelX60Qh_381: ;}}
                if  (IL64(2) <= X60Qii_796) {
                  {
                    Strided_0_dra68ls39* X60Qii_797;
                    {
                      {
                        X60Qii_797 = (&(*(&arrays_0)).data_0[X60Qii_791]);
                        returnLabelX60Qh_385: ;}}
                    Strided_0_dra68ls39* X60Qii_798;
                    {
                      {
                        X60Qii_798 = (&(*(&arrays_0)).data_0[X60Qii_791]);
                        returnLabelX60Qh_389: ;}}
                    NI64 X60Qii_799 = len_3_I12oavy1_alg6wab0a((*X60Qii_798).shape_0);
                    NI64* X60Qii_800 = getQ_8_Ii9b88k_ans73xenm((&(*X60Qii_797).shape_0), ((NI64)(X60Qii_799 - IL64(2))));
                    X60Qii_794 = (*X60Qii_800);}}
                else {
                  {
                    X60Qii_794 = IL64(1);}}
                ;
                NI64 X60Qii_801 = X60Qii_794;
                string_0_sysvq0asl X60Qii_802;
                nimStrWasMoved((&X60Qii_802));
                NI64 X60Qii_803 = len_3_Ixq6taz_alg6wab0a(between_1);
                if  (((NI64)(X60Qii_791 - IL64(1))) < X60Qii_803) {
                  {
                    string_0_sysvq0asl* X60Qii_804 = getQ_8_Io06vsh1X60Qbody_0_dra68ls39((&between_1), ((NI64)(X60Qii_791 - IL64(1))));
                    X60Qii_802 = nimStrDup((*X60Qii_804));}}
                else {
                  {
                    X60Qii_802 = (string_0_sysvq0asl){
                      .bytes_0 = 0ull, .more_0 = NIM_NIL}
                    ;}}
                ;
                text_0_dra68ls39((&d_10), ((NI64)(x_11 + IL64(8))), ((NI64)(((NI64)(IL64(16) + ((NI64)(((NI64)(((NI64)IL64(27)) * X60Qii_801)) / IL64(2))))) + IL64(6))), X60Qii_802, (string_0_sysvq0asl){
                  .bytes_0 = 474181366532ull, .more_0 = NIM_NIL}
                , (string_0_sysvq0asl){
                  .bytes_0 = 28548151084936454ull, .more_0 = NIM_NIL}
                );
                x_11 = ((NI64)(x_11 + IL64(16)));
                nimStrDestroy(X60Qii_802);}}
            ;
            Strided_0_dra68ls39* X60Qii_805 = getQ_8_IsanyccX60Qbody_0_dra68ls39((&arrays_0), X60Qii_791);
            NI64 X60Qii_806 = drawGrid_0_dra68ls39((&d_10), (&(*X60Qii_805)), (&o_11), lo_5, hi_5, x_11, each_0, NIM_FALSE, (&X60Qii_793));
            x_11 = ((NI64)(x_11 + ((NI64)(X60Qii_806 + IL64(6)))));
            bottom_0 = max_3_sysvq0asl(bottom_0, d_10.height_0);
            openArray_0_Ig73pnk_alg6wab0a X60Qii_807 = toOpenArray_1_I6b60gk1_con0ljxz8((&X60Qii_793));
            {
              NI64 X60Qii_815 = IL64(0);
              NI64 X60Qii_816 = len_6_Igv2wyu1_con0ljxz8(X60Qii_807);
              if  (X60Qii_815 < X60Qii_816) {
                while  (NIM_TRUE) {
                  {
                    string_0_sysvq0asl* X60Qii_817 = getQ_11_IggvztrX60Qbody_0_dra68ls39(X60Qii_807, X60Qii_815);
                    {
                      NB8 X60Qii_819 = NIM_FALSE;
                      openArray_0_Ig73pnk_alg6wab0a X60Qii_820 = toOpenArray_1_I6b60gk1_con0ljxz8((&notes_7));
                      {
                        NI64 X60Qii_824 = IL64(0);
                        NI64 X60Qii_825 = len_6_Igv2wyu1_con0ljxz8(X60Qii_820);
                        if  (X60Qii_824 < X60Qii_825) {
                          while  (NIM_TRUE) {
                            {
                              string_0_sysvq0asl* X60Qii_826 = getQ_11_IggvztrX60Qbody_0_dra68ls39(X60Qii_820, X60Qii_824);
                              {
                                NB8 X60Qii_828 = eqQ_21_sysvq0asl((*X60Qii_826), (*X60Qii_817));
                                if  (X60Qii_828) {
                                  {
                                    X60Qii_819 = NIM_TRUE;}}
                                ;}
                              X60Qii_824 = ((NI64)(X60Qii_824 + IL64(1)));}
                            X60Qii_825 = len_6_Igv2wyu1_con0ljxz8(X60Qii_820);
                            if (!(X60Qii_824 < X60Qii_825)) break;}}
                        ;
                        X60Qii_827: ;}
                      X60Qii_823: ;
                      if  ((!X60Qii_819)) {
                        {
                          string_0_sysvq0asl X60Qxc_16 = nimStrDup((*X60Qii_817));
                          add_0_Ig6072n_cmdqs323n1((&notes_7), X60Qxc_16);}}
                      ;}
                    X60Qii_815 = ((NI64)(X60Qii_815 + IL64(1)));}
                  X60Qii_816 = len_6_Igv2wyu1_con0ljxz8(X60Qii_807);
                  if (!(X60Qii_815 < X60Qii_816)) break;}}
              ;
              X60Qii_818: ;}
            X60Qii_814: ;
            eQdestroy_1_Ivioh0a_alg6wab0a(X60Qii_793);}
          X60Qii_791 = ((NI64)(X60Qii_791 + IL64(1)));}
        if (!(X60Qii_791 < X60Qx_542)) break;}}
    ;
    X60Qii_792: ;}
  XC2QXB4Qlx_9: ;
  d_10.height_0 = bottom_0;
  seq_0_Ixdx2fh1_alg6wab0a words_1 = newSeqUninit_0_Im3cqd9X60Qbody_0_dra68ls39(IL64(0));
  if  ((*options_2).notes_0) {
    {
      words_1 = notes_7;
      eQwasMoved_1_I5vdnla_alg6wab0a((&notes_7));}}
  ;
  openArray_0_Ig73pnk_alg6wab0a X60Qx_558 = toOpenArray_1_I6b60gk1_con0ljxz8((&d_10.musts_0));
  {
    NI64 X60Qii_829 = IL64(0);
    NI64 X60Qii_830 = len_6_Igv2wyu1_con0ljxz8(X60Qx_558);
    if  (X60Qii_829 < X60Qii_830) {
      while  (NIM_TRUE) {
        {
          string_0_sysvq0asl* X60Qii_831 = getQ_11_IggvztrX60Qbody_0_dra68ls39(X60Qx_558, X60Qii_829);
          {
            NB8 X60Qii_833 = NIM_FALSE;
            openArray_0_Ig73pnk_alg6wab0a X60Qii_834 = toOpenArray_1_I6b60gk1_con0ljxz8((&words_1));
            {
              NI64 X60Qii_838 = IL64(0);
              NI64 X60Qii_839 = len_6_Igv2wyu1_con0ljxz8(X60Qii_834);
              if  (X60Qii_838 < X60Qii_839) {
                while  (NIM_TRUE) {
                  {
                    string_0_sysvq0asl* X60Qii_840 = getQ_11_IggvztrX60Qbody_0_dra68ls39(X60Qii_834, X60Qii_838);
                    {
                      NB8 X60Qii_842 = eqQ_21_sysvq0asl((*X60Qii_840), (*X60Qii_831));
                      if  (X60Qii_842) {
                        {
                          X60Qii_833 = NIM_TRUE;}}
                      ;}
                    X60Qii_838 = ((NI64)(X60Qii_838 + IL64(1)));}
                  X60Qii_839 = len_6_Igv2wyu1_con0ljxz8(X60Qii_834);
                  if (!(X60Qii_838 < X60Qii_839)) break;}}
              ;
              X60Qii_841: ;}
            X60Qii_837: ;
            if  ((!X60Qii_833)) {
              {
                string_0_sysvq0asl X60Qxc_17 = nimStrDup((*X60Qii_831));
                add_0_Ig6072n_cmdqs323n1((&words_1), X60Qxc_17);}}
            ;}
          X60Qii_829 = ((NI64)(X60Qii_829 + IL64(1)));}
        X60Qii_830 = len_6_Igv2wyu1_con0ljxz8(X60Qx_558);
        if (!(X60Qii_829 < X60Qii_830)) break;}}
    ;
    X60Qii_832: ;}
  XC2QXB4Qlx_15: ;
  addLines_0_dra68ls39((&words_1), (*options_2).legend_0);
  NI64 X60Qx_561 = len_3_Ixq6taz_alg6wab0a(words_1);
  if  (IL64(0) < X60Qx_561) {
    {
      NI64 X60Qx_562 = max_3_sysvq0asl(x_11, IL64(200));
      writeNotes_0_dra68ls39((&d_10), words_1, X60Qx_562);}}
  ;
  d_10.height_0 = ((NI64)(d_10.height_0 + IL64(6)));
  NI64 X60Qx_563 = max_3_sysvq0asl(x_11, IL64(200));
  result_51 = finish_0_dra68ls39((&d_10), (&(*options_2)), (string_0_sysvq0asl){
    .bytes_0 = 2338346090974298622ull, .more_0 = (&strlit_0_I2760695334329661466_dra68ls39)}
  , X60Qx_563);
  eQdestroy_1_Ivioh0a_alg6wab0a(words_1);
  eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&o_11));
  eQdestroy_1_Ivioh0a_alg6wab0a(notes_7);
  eQdestroyQ_SX44rawingX2e0X2edra68ls39_0_dra68ls39((&d_10));
  eQdestroy_1_I7a20g9_con0ljxz8(X60Qx_534);
  eQdestroy_1_I7a20g9_con0ljxz8(X60Qx_533);
  eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_532);
  return result_51;}
string_0_sysvq0asl padded_0_dra68ls39(string_0_sysvq0asl s_13, NI64 w_2){
  string_0_sysvq0asl result_53;
  nimStrWasMoved((&result_53));
  result_53 = (string_0_sysvq0asl){
    .bytes_0 = 0ull, .more_0 = NIM_NIL}
  ;
  NI64 X60Qx_564 = len_4_sysvq0asl(s_13);
  {
    NI64 X60Qii_843 = X60Qx_564;
    if  (X60Qii_843 < w_2) {
      while  (NIM_TRUE) {
        {
          {
            add_2_sysvq0asl((&result_53), (string_0_sysvq0asl){
              .bytes_0 = 8193ull, .more_0 = NIM_NIL}
            );}
          X60Qii_843 = ((NI64)(X60Qii_843 + IL64(1)));}
        if (!(X60Qii_843 < w_2)) break;}}
    ;
    X60Qii_844: ;}
  XC2QXB4Qlx_1: ;
  add_2_sysvq0asl((&result_53), s_13);
  return result_53;}
seq_0_Iotb7mc_alg6wab0a textSteps_0_dra68ls39(NI64 n_4, NI64 fit_0){
  seq_0_Iotb7mc_alg6wab0a result_54;
  eQwasMoved_1_Ia0kll01_alg6wab0a((&result_54));
  if  (n_4 <= fit_0) {
    {
      seq_0_Iotb7mc_alg6wab0a X60Qx_565 = newSeqUninit_0_I7whkjh1X60Qbody_0_dra68ls39(IL64(0));
      result_54 = headAndTail_0_dra68ls39(n_4, n_4, X60Qx_565);
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_565);}}
  else {
    {
      seq_0_Iotb7mc_alg6wab0a X60Qx_566 = newSeqUninit_0_I7whkjh1X60Qbody_0_dra68ls39(IL64(0));
      DrawOptions_0_dra68ls39 X60Qx_567 = drawOptions_0_dra68ls39(NIM_FALSE, NIM_TRUE, NIM_TRUE, IL64(-1), NIM_TRUE, NIM_TRUE, NIM_TRUE, NIM_FALSE, NIM_FALSE, IL64(0), (string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      , IL64(0), NIM_TRUE, X60Qx_566);
      NI64 X60Qx_568 = max_3_sysvq0asl(IL64(1), ((NI64)(fit_0 - IL64(1))));
      result_54 = chosen_0_dra68ls39((&X60Qx_567), IL64(-1), n_4, X60Qx_568);
      eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39((&X60Qx_567));
      eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_566);}}
  ;
  return result_54;}
string_0_sysvq0asl drawText_0_dra68ls39(Strided_0_dra68ls39* s_14, NB8 memory_2){
  string_0_sysvq0asl result_55;
  nimStrWasMoved((&result_55));
  result_55 = (string_0_sysvq0asl){
    .bytes_0 = 0ull, .more_0 = NIM_NIL}
  ;
  NI64 m_3 = count_0_dra68ls39((&(*s_14).memory_0));
  NI64 n_9 = len_3_I12oavy1_alg6wab0a((*s_14).shape_0);
  NI64 w_3 = IL64(1);
  {
    NI64 X60Qlf_96 = IL64(0);
    NI64 X60Qii_845 = X60Qlf_96;
    if  (X60Qii_845 < m_3) {
      while  (NIM_TRUE) {
        {
          {
            string_0_sysvq0asl X60Qii_847 = label_0_dra68ls39((&(*s_14).memory_0), X60Qii_845);
            NI64 X60Qii_848 = len_4_sysvq0asl(X60Qii_847);
            w_3 = max_3_sysvq0asl(w_3, X60Qii_848);
            nimStrDestroy(X60Qii_847);}
          X60Qii_845 = ((NI64)(X60Qii_845 + IL64(1)));}
        if (!(X60Qii_845 < m_3)) break;}}
    ;
    X60Qii_846: ;}
  XC2QXB4Qlx_1: ;
  w_3 = ((NI64)(w_3 + IL64(2)));
  NI64 X60Qxc_18 = nimCheckDiv(((NI64)w_3));
  NI64 fit_2 = max_3_sysvq0asl(IL64(1), ((NI64)_Qlengc_sdiv64(IL64(78), ((NI64)X60Qxc_18))));
  if  ((!memory_2)) {
    goto XC2QXB4Qce_4;}
  ;
  XC2QXB4Qcz_5: ;
  if  ((!(*s_14).viewed_0)) {
    goto XC2QXB4Qce_4;}
  ;
  XC2QXB4Qct_3: ;
  {
    seq_0_Iflf8jf1_con0ljxz8 used_2 = reads_0_dra68ls39((&(*s_14)));
    string_0_sysvq0asl X60Qdc_145 = dollarQ_6_Iubkifn_braz3ue8c(m_3);
    string_0_sysvq0asl X60Qx_571;
    nimStrWasMoved((&X60Qx_571));
    if  (m_3 == IL64(1)) {
      {
        X60Qx_571 = (string_0_sysvq0asl){
          .bytes_0 = 120282512171013ull, .more_0 = NIM_NIL}
        ;}}
    else {
      {
        X60Qx_571 = (string_0_sysvq0asl){
          .bytes_0 = 32489904833896454ull, .more_0 = NIM_NIL}
        ;}}
    ;
    string_0_sysvq0asl X60Qdc_146 = X60Qx_571;
    nimStrWasMoved((&X60Qx_571));
    NI64 X60Qx_572 = len_4_sysvq0asl(X60Qdc_145);
    NI64 X60Qx_573 = len_4_sysvq0asl(X60Qdc_146);
    string_0_sysvq0asl X60Qdc_147 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qx_572 + X60Qx_573)) + IL64(44))));
    add_2_sysvq0asl((&X60Qdc_147), (string_0_sysvq0asl){
      .bytes_0 = 4213524749284109822ull, .more_0 = (&strlit_0_I14556918733753904788_dra68ls39)}
    );
    add_2_sysvq0asl((&X60Qdc_147), X60Qdc_145);
    add_2_sysvq0asl((&X60Qdc_147), X60Qdc_146);
    add_2_sysvq0asl((&X60Qdc_147), (string_0_sysvq0asl){
      .bytes_0 = 8241988778850787582ull, .more_0 = (&strlit_0_I78507639190496261_dra68ls39)}
    );
    add_2_sysvq0asl((&result_55), X60Qdc_147);
    string_0_sysvq0asl marks_0 = (string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    ;
    seq_0_Iotb7mc_alg6wab0a ms_0 = textSteps_0_dra68ls39(m_3, fit_2);
    NI64 X60Qx_574 = len_3_I12oavy1_alg6wab0a(ms_0);
    {
      NI64 X60Qlf_98 = IL64(0);
      NI64 X60Qii_849 = X60Qlf_98;
      if  (X60Qii_849 < X60Qx_574) {
        while  (NIM_TRUE) {
          {
            {
              {
                if  ((!(IL64(0) < X60Qii_849))) {
                  {
                    goto X60Qii_855;}}
                ;
                {
                  NI64* X60Qii_851 = getQ_8_Ii9b88kX60Qbody_0_dra68ls39((&ms_0), X60Qii_849);
                  NI64* X60Qii_852 = getQ_8_Ii9b88kX60Qbody_0_dra68ls39((&ms_0), ((NI64)(X60Qii_849 - IL64(1))));
                  if  ((*X60Qii_851) == ((NI64)((*X60Qii_852) + IL64(1)))) {
                    {
                      goto X60Qii_855;}}
                  ;}
                string_0_sysvq0asl X60Qii_853 = padded_0_dra68ls39((string_0_sysvq0asl){
                  .bytes_0 = 774778371ull, .more_0 = NIM_NIL}
                , w_3);
                add_2_sysvq0asl((&result_55), X60Qii_853);
                string_0_sysvq0asl X60Qii_854 = padded_0_dra68ls39((string_0_sysvq0asl){
                  .bytes_0 = 0ull, .more_0 = NIM_NIL}
                , w_3);
                add_2_sysvq0asl((&marks_0), X60Qii_854);
                nimStrDestroy(X60Qii_854);
                nimStrDestroy(X60Qii_853);}
              X60Qii_855: ;
              NI64* X60Qii_856 = getQ_8_Ii9b88kX60Qbody_0_dra68ls39((&ms_0), X60Qii_849);
              string_0_sysvq0asl X60Qii_857 = label_0_dra68ls39((&(*s_14).memory_0), (*X60Qii_856));
              string_0_sysvq0asl X60Qii_858 = padded_0_dra68ls39(X60Qii_857, w_3);
              add_2_sysvq0asl((&result_55), X60Qii_858);
              string_0_sysvq0asl X60Qii_859;
              nimStrWasMoved((&X60Qii_859));
              NI64* X60Qii_860 = getQ_8_Ii9b88kX60Qbody_0_dra68ls39((&ms_0), X60Qii_849);
              NB8* X60Qii_861 = getQ_8_Ist65uy_cpuy20tdr1((&used_2), (*X60Qii_860));
              if  ((*X60Qii_861)) {
                {
                  X60Qii_859 = (string_0_sysvq0asl){
                    .bytes_0 = 24065ull, .more_0 = NIM_NIL}
                  ;}}
              else {
                {
                  X60Qii_859 = (string_0_sysvq0asl){
                    .bytes_0 = 0ull, .more_0 = NIM_NIL}
                  ;}}
              ;
              string_0_sysvq0asl X60Qii_862 = padded_0_dra68ls39(X60Qii_859, w_3);
              add_2_sysvq0asl((&marks_0), X60Qii_862);
              nimStrDestroy(X60Qii_862);
              nimStrDestroy(X60Qii_859);
              nimStrDestroy(X60Qii_858);
              nimStrDestroy(X60Qii_857);}
            X60Qii_849 = ((NI64)(X60Qii_849 + IL64(1)));}
          if (!(X60Qii_849 < X60Qx_574)) break;}}
      ;
      X60Qii_850: ;}
    XC2QXB4Qlx_6: ;
    while  (NIM_TRUE) {
      NI64 X60Qx_589 = len_4_sysvq0asl(marks_0);
      if  ((!(IL64(0) < X60Qx_589))) {
        {
          goto X60QL_588;}}
      ;
      {
        NI64 X60Qx_590 = len_4_sysvq0asl(marks_0);
        NC8 X60Qx_591 = getQX60Qbody_10_sysvq0asl(marks_0, ((NI64)(X60Qx_590 - IL64(1))));
        if  (X60Qx_591 == (NC8)' ') {
          {
            goto X60QL_587;}}
        ;}
      X60QL_588: ;
      goto XC2QXB4Qlx_8;
      X60QL_587: ;
      NI64 X60Qx_592 = len_4_sysvq0asl(marks_0);
      setLen_1_sysvq0asl((&marks_0), ((NI64)(X60Qx_592 - IL64(1))));}
    XC2QXB4Qlx_8: ;
    NI64 X60Qx_593 = len_4_sysvq0asl(marks_0);
    string_0_sysvq0asl X60Qdc_148 = newStringOfCap_0_sysvq0asl(((NI64)(X60Qx_593 + IL64(2))));
    add_2_sysvq0asl((&X60Qdc_148), (string_0_sysvq0asl){
      .bytes_0 = 2561ull, .more_0 = NIM_NIL}
    );
    add_2_sysvq0asl((&X60Qdc_148), marks_0);
    add_2_sysvq0asl((&X60Qdc_148), (string_0_sysvq0asl){
      .bytes_0 = 2561ull, .more_0 = NIM_NIL}
    );
    add_2_sysvq0asl((&result_55), X60Qdc_148);
    string_0_sysvq0asl X60Qdc_149 = tupleText_0_dra68ls39((*s_14).strides_0);
    string_0_sysvq0asl X60Qdc_150 = dollarQ_6_Iubkifn_braz3ue8c((*s_14).offset_0);
    NI64 X60Qx_594 = len_4_sysvq0asl(X60Qdc_149);
    NI64 X60Qx_595 = len_4_sysvq0asl(X60Qdc_150);
    string_0_sysvq0asl X60Qdc_151 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qx_594 + X60Qx_595)) + IL64(26))));
    add_2_sysvq0asl((&X60Qdc_151), (string_0_sysvq0asl){
      .bytes_0 = 8315162691064067070ull, .more_0 = (&strlit_0_I7660991017256555843_dra68ls39)}
    );
    add_2_sysvq0asl((&X60Qdc_151), X60Qdc_149);
    add_2_sysvq0asl((&X60Qdc_151), (string_0_sysvq0asl){
      .bytes_0 = 8390876208520244478ull, .more_0 = (&strlit_0_I9007181033407956696_dra68ls39)}
    );
    add_2_sysvq0asl((&X60Qdc_151), X60Qdc_150);
    add_2_sysvq0asl((&X60Qdc_151), (string_0_sysvq0asl){
      .bytes_0 = 2561ull, .more_0 = NIM_NIL}
    );
    add_2_sysvq0asl((&result_55), X60Qdc_151);
    nimStrDestroy(X60Qdc_151);
    nimStrDestroy(X60Qdc_150);
    nimStrDestroy(X60Qdc_149);
    nimStrDestroy(X60Qdc_148);
    eQdestroy_1_Iez2nr5_alg6wab0a(ms_0);
    nimStrDestroy(marks_0);
    nimStrDestroy(X60Qdc_147);
    nimStrDestroy(X60Qdc_146);
    nimStrDestroy(X60Qx_571);
    nimStrDestroy(X60Qdc_145);
    eQdestroy_1_I7a20g9_con0ljxz8(used_2);}
  XC2QXB4Qce_4: ;
  string_0_sysvq0asl X60Qx_596 = headerText_0_dra68ls39((&(*s_14)));
  string_0_sysvq0asl X60Qx_597 = ampQ_3_sysvq0asl(X60Qx_596, (string_0_sysvq0asl){
    .bytes_0 = 2561ull, .more_0 = NIM_NIL}
  );
  add_2_sysvq0asl((&result_55), X60Qx_597);
  NI64 X60Qx_598;
  if  (IL64(1) <= n_9) {
    {
      NI64* X60Qx_599 = getQ_8_Ii9b88kX60Qbody_0_dra68ls39((&(*s_14).shape_0), ((NI64)(n_9 - IL64(1))));
      X60Qx_598 = (*X60Qx_599);}}
  else {
    {
      X60Qx_598 = IL64(1);}}
  ;
  NI64 cols_1 = X60Qx_598;
  NI64 X60Qx_600;
  if  (IL64(2) <= n_9) {
    {
      NI64* X60Qx_601 = getQ_8_Ii9b88kX60Qbody_0_dra68ls39((&(*s_14).shape_0), ((NI64)(n_9 - IL64(2))));
      X60Qx_600 = (*X60Qx_601);}}
  else {
    {
      X60Qx_600 = IL64(1);}}
  ;
  NI64 rows_1 = X60Qx_600;
  NI64 outer_0 = IL64(1);
  {
    NI64 X60Qlf_100 = IL64(0);
    NI64 X60Qlf_101 = ((NI64)(n_9 - IL64(2)));
    NI64 X60Qii_863 = X60Qlf_100;
    if  (X60Qii_863 < X60Qlf_101) {
      while  (NIM_TRUE) {
        {
          {
            NI64* X60Qii_865 = getQ_8_Ii9b88kX60Qbody_0_dra68ls39((&(*s_14).shape_0), X60Qii_863);
            outer_0 = ((NI64)(outer_0 * (*X60Qii_865)));}
          X60Qii_863 = ((NI64)(X60Qii_863 + IL64(1)));}
        if (!(X60Qii_863 < X60Qlf_101)) break;}}
    ;
    X60Qii_864: ;}
  XC2QXB4Qlx_10: ;
  seq_0_Iotb7mc_alg6wab0a cs_0 = textSteps_0_dra68ls39(cols_1, fit_2);
  seq_0_Iotb7mc_alg6wab0a rs_0 = textSteps_0_dra68ls39(rows_1, IL64(20));
  seq_0_Iotb7mc_alg6wab0a index_5 = newSeq_1_Ifq0odo1X60Qbody_0_dra68ls39(n_9);
  NI64 lines_0 = IL64(0);
  {
    NI64 X60Qlf_103 = IL64(0);
    NI64 X60Qii_866 = X60Qlf_103;
    if  (X60Qii_866 < outer_0) {
      while  (NIM_TRUE) {
        {
          {
            if  (IL64(40) <= lines_0) {
              {
                add_2_sysvq0asl((&result_55), (string_0_sysvq0asl){
                  .bytes_0 = 43724451332ull, .more_0 = NIM_NIL}
                );
                goto XC2QXB4Qlx_12;}}
            ;
            if  (IL64(2) < n_9) {
              {
                string_0_sysvq0asl X60Qii_868 = (string_0_sysvq0asl){
                  .bytes_0 = 0ull, .more_0 = NIM_NIL}
                ;
                {
                  NI64 X60Qlf_105 = IL64(0);
                  NI64 X60Qlf_106 = ((NI64)(n_9 - IL64(2)));
                  NI64 X60Qii_908 = X60Qlf_105;
                  if  (X60Qii_908 < X60Qlf_106) {
                    while  (NIM_TRUE) {
                      {
                        {
                          if  (IL64(0) < X60Qii_908) {
                            {
                              add_2_sysvq0asl((&X60Qii_868), (string_0_sysvq0asl){
                                .bytes_0 = 2108418ull, .more_0 = NIM_NIL}
                              );}}
                          ;
                          string_0_sysvq0asl X60Qii_910 = dollarQ_6_Iubkifn_braz3ue8c(X60Qii_908);
                          NI64* X60Qii_911 = getQ_8_Ii9b88k_ans73xenm((&index_5), X60Qii_908);
                          string_0_sysvq0asl X60Qii_912 = dollarQ_6_Iubkifn_braz3ue8c((*X60Qii_911));
                          NI64 X60Qii_913 = len_4_sysvq0asl(X60Qii_910);
                          NI64 X60Qii_914 = len_4_sysvq0asl(X60Qii_912);
                          string_0_sysvq0asl X60Qii_915 = newStringOfCap_0_sysvq0asl(((NI64)(((NI64)(X60Qii_913 + X60Qii_914)) + IL64(7))));
                          add_2_sysvq0asl((&X60Qii_915), (string_0_sysvq0asl){
                            .bytes_0 = 35680062824709ull, .more_0 = NIM_NIL}
                          );
                          add_2_sysvq0asl((&X60Qii_915), X60Qii_910);
                          add_2_sysvq0asl((&X60Qii_915), (string_0_sysvq0asl){
                            .bytes_0 = 2112002ull, .more_0 = NIM_NIL}
                          );
                          add_2_sysvq0asl((&X60Qii_915), X60Qii_912);
                          add_2_sysvq0asl((&X60Qii_868), X60Qii_915);
                          nimStrDestroy(X60Qii_915);
                          nimStrDestroy(X60Qii_912);
                          nimStrDestroy(X60Qii_910);}
                        X60Qii_908 = ((NI64)(X60Qii_908 + IL64(1)));}
                      if (!(X60Qii_908 < X60Qlf_106)) break;}}
                  ;
                  X60Qii_909: ;}
                X60Qii_876: ;
                string_0_sysvq0asl X60Qii_877 = ampQ_3_sysvq0asl(X60Qii_868, (string_0_sysvq0asl){
                  .bytes_0 = 2561ull, .more_0 = NIM_NIL}
                );
                add_2_sysvq0asl((&result_55), X60Qii_877);
                lines_0 = ((NI64)(lines_0 + IL64(1)));
                nimStrDestroy(X60Qii_877);
                nimStrDestroy(X60Qii_868);}}
            ;
            NI64 X60Qii_878 = len_3_I12oavy1_alg6wab0a(rs_0);
            {
              NI64 X60Qlf_108 = IL64(0);
              NI64 X60Qii_916 = X60Qlf_108;
              if  (X60Qii_916 < X60Qii_878) {
                while  (NIM_TRUE) {
                  {
                    {
                      {
                        if  ((!(IL64(0) < X60Qii_916))) {
                          {
                            goto X60Qii_922;}}
                        ;
                        {
                          NI64* X60Qii_918 = getQ_8_Ii9b88kX60Qbody_0_dra68ls39((&rs_0), X60Qii_916);
                          NI64* X60Qii_919 = getQ_8_Ii9b88kX60Qbody_0_dra68ls39((&rs_0), ((NI64)(X60Qii_916 - IL64(1))));
                          if  ((*X60Qii_918) == ((NI64)((*X60Qii_919) + IL64(1)))) {
                            {
                              goto X60Qii_922;}}
                          ;}
                        string_0_sysvq0asl X60Qii_920 = padded_0_dra68ls39((string_0_sysvq0asl){
                          .bytes_0 = 774778371ull, .more_0 = NIM_NIL}
                        , w_3);
                        string_0_sysvq0asl X60Qii_921 = ampQ_3_sysvq0asl(X60Qii_920, (string_0_sysvq0asl){
                          .bytes_0 = 2561ull, .more_0 = NIM_NIL}
                        );
                        add_2_sysvq0asl((&result_55), X60Qii_921);
                        lines_0 = ((NI64)(lines_0 + IL64(1)));
                        nimStrDestroy(X60Qii_921);
                        nimStrDestroy(X60Qii_920);}
                      X60Qii_922: ;
                      if  (IL64(2) <= n_9) {
                        {
                          NI64* X60Qii_923 = getQ_8_Ii9b88kX60Qbody_0_dra68ls39((&rs_0), X60Qii_916);
                          putQ_8_Ijgx1q61_bufycwoyy1((&index_5), ((NI64)(n_9 - IL64(2))), (*X60Qii_923));}}
                      ;
                      NI64 X60Qii_924 = len_3_I12oavy1_alg6wab0a(cs_0);
                      {
                        NI64 X60Qlf_110 = IL64(0);
                        NI64 X60Qii_940 = X60Qlf_110;
                        if  (X60Qii_940 < X60Qii_924) {
                          while  (NIM_TRUE) {
                            {
                              {
                                {
                                  if  ((!(IL64(0) < X60Qii_940))) {
                                    {
                                      goto X60Qii_945;}}
                                  ;
                                  {
                                    NI64* X60Qii_942 = getQ_8_Ii9b88kX60Qbody_0_dra68ls39((&cs_0), X60Qii_940);
                                    NI64* X60Qii_943 = getQ_8_Ii9b88kX60Qbody_0_dra68ls39((&cs_0), ((NI64)(X60Qii_940 - IL64(1))));
                                    if  ((*X60Qii_942) == ((NI64)((*X60Qii_943) + IL64(1)))) {
                                      {
                                        goto X60Qii_945;}}
                                    ;}
                                  string_0_sysvq0asl X60Qii_944 = padded_0_dra68ls39((string_0_sysvq0asl){
                                    .bytes_0 = 774778371ull, .more_0 = NIM_NIL}
                                  , w_3);
                                  add_2_sysvq0asl((&result_55), X60Qii_944);
                                  nimStrDestroy(X60Qii_944);}
                                X60Qii_945: ;
                                if  (IL64(1) <= n_9) {
                                  {
                                    NI64* X60Qii_946 = getQ_8_Ii9b88kX60Qbody_0_dra68ls39((&cs_0), X60Qii_940);
                                    putQ_8_Ijgx1q61_bufycwoyy1((&index_5), ((NI64)(n_9 - IL64(1))), (*X60Qii_946));}}
                                ;
                                NI64 X60Qii_947 = position_0_dra68ls39((&(*s_14)), index_5);
                                string_0_sysvq0asl X60Qii_948;
                                nimStrWasMoved((&X60Qii_948));
                                if  ((!(IL64(0) <= X60Qii_947))) {
                                  goto X60Qii_952;}
                                ;
                                X60Qii_949: ;
                                if  ((!(X60Qii_947 < m_3))) {
                                  goto X60Qii_952;}
                                ;
                                X60Qii_950: ;
                                {
                                  string_0_sysvq0asl X60Qii_951 = label_0_dra68ls39((&(*s_14).memory_0), X60Qii_947);
                                  X60Qii_948 = X60Qii_951;}
                                goto X60Qii_953;
                                X60Qii_952: ;
                                {
                                  nimStrDestroy(X60Qii_948);
                                  X60Qii_948 = (string_0_sysvq0asl){
                                    .bytes_0 = 16129ull, .more_0 = NIM_NIL}
                                  ;}
                                X60Qii_953: ;
                                string_0_sysvq0asl X60Qii_954 = padded_0_dra68ls39(X60Qii_948, w_3);
                                add_2_sysvq0asl((&result_55), X60Qii_954);
                                nimStrDestroy(X60Qii_954);
                                nimStrDestroy(X60Qii_948);}
                              X60Qii_940 = ((NI64)(X60Qii_940 + IL64(1)));}
                            if (!(X60Qii_940 < X60Qii_924)) break;}}
                        ;
                        X60Qii_941: ;}
                      X60Qii_939: ;
                      add_2_sysvq0asl((&result_55), (string_0_sysvq0asl){
                        .bytes_0 = 2561ull, .more_0 = NIM_NIL}
                      );
                      lines_0 = ((NI64)(lines_0 + IL64(1)));}
                    X60Qii_916 = ((NI64)(X60Qii_916 + IL64(1)));}
                  if (!(X60Qii_916 < X60Qii_878)) break;}}
              ;
              X60Qii_917: ;}
            X60Qii_902: ;
            NI64 X60Qii_903 = ((NI64)(n_9 - IL64(3)));
            if  (IL64(0) <= X60Qii_903) {
              while  (NIM_TRUE) {
                {
                  NI64* X60Qii_904 = getQ_8_Ii9b88k_ans73xenm((&index_5), X60Qii_903);
                  putQ_8_Ijgx1q61_bufycwoyy1((&index_5), X60Qii_903, ((NI64)((*X60Qii_904) + IL64(1))));
                  NI64* X60Qii_905 = getQ_8_Ii9b88k_ans73xenm((&index_5), X60Qii_903);
                  NI64* X60Qii_906 = getQ_8_Ii9b88kX60Qbody_0_dra68ls39((&(*s_14).shape_0), X60Qii_903);
                  if  ((*X60Qii_905) < (*X60Qii_906)) {
                    {
                      goto X60Qii_907;}}
                  ;
                  putQ_8_Ijgx1q61_bufycwoyy1((&index_5), X60Qii_903, IL64(0));
                  X60Qii_903 = ((NI64)(X60Qii_903 - IL64(1)));}
                if (!(IL64(0) <= X60Qii_903)) break;}}
            ;
            X60Qii_907: ;}
          X60Qii_866 = ((NI64)(X60Qii_866 + IL64(1)));}
        if (!(X60Qii_866 < outer_0)) break;}}
    ;
    X60Qii_867: ;}
  XC2QXB4Qlx_12: ;
  {
    NI64 X60Qx_627 = len_4_sysvq0asl(result_55);
    if  ((!(IL64(0) < X60Qx_627))) {
      {
        goto X60QL_626;}}
    ;
    {
      NI64 X60Qx_628 = len_4_sysvq0asl(result_55);
      NC8 X60Qx_629 = getQX60Qbody_10_sysvq0asl(result_55, ((NI64)(X60Qx_628 - IL64(1))));
      if  ((!(X60Qx_629 == (NC8)'\012'))) {
        {
          goto X60QL_626;}}
      ;}
    NI64 X60Qx_630 = len_4_sysvq0asl(result_55);
    setLen_1_sysvq0asl((&result_55), ((NI64)(X60Qx_630 - IL64(1))));}
  X60QL_626: ;
  eQdestroy_1_Iez2nr5_alg6wab0a(index_5);
  eQdestroy_1_Iez2nr5_alg6wab0a(rs_0);
  eQdestroy_1_Iez2nr5_alg6wab0a(cs_0);
  nimStrDestroy(X60Qx_597);
  nimStrDestroy(X60Qx_596);
  return result_55;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_dra68ls39 drawText_1_dra68ls39(X60Qt_0_IArefSX41rrayX2eX4fbjX2e0X2edis5o5k5u1_ans73xenm* a_4, NB8 memory_3){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSstringX2e0X2eR26_dra68ls39 result_56;
  {
    {
      nimStrWasMoved((&(*(&result_56)).fld_1));
      returnLabelX60Qh_391: ;}}
  result_56.fld_0 = IL64(0);
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_dra68ls39 X60Qx_631 = strided_0_dra68ls39(a_4);
  if  (X60Qx_631.fld_0) {
    result_56.fld_0 = X60Qx_631.fld_0;
    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_12 = exc_0_sysvq0asl;
    exc_0_sysvq0asl = NIM_NIL;
    {
      {
        {
          Strided_0_dra68ls39* destX60Qh_394 = (&(*(&X60Qx_631)).fld_1);
          {
            nimStrDestroy((*destX60Qh_394).backend_0);
            {
              seq_0_Iotb7mc_alg6wab0a sX60Qh_396 = (*destX60Qh_394).strides_0;
              {
                if  ((!(sX60Qh_396.data_0 == NIM_NIL))) {
                  {
                    NI64 iX60Qh_397 = IL64(0);
                    XC2QXB4QlxX60Qh_398: ;
                    NB8 fencedX60Qh_399;
                    {
                      {
                        fencedX60Qh_399 = NIM_FALSE;
                        returnLabelX60Qh_402: ;}}
                    dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_396.data_0)));
                    seqFenceExit_0_sysvq0asl(fencedX60Qh_399);}}
                ;
                returnLabelX60Qh_400: ;}}
            {
              seq_0_Iotb7mc_alg6wab0a sX60Qh_403 = (*destX60Qh_394).shape_0;
              {
                if  ((!(sX60Qh_403.data_0 == NIM_NIL))) {
                  {
                    NI64 iX60Qh_404 = IL64(0);
                    XC2QXB4QlxX60Qh_405: ;
                    NB8 fencedX60Qh_406;
                    {
                      {
                        fencedX60Qh_406 = NIM_FALSE;
                        returnLabelX60Qh_409: ;}}
                    dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_403.data_0)));
                    seqFenceExit_0_sysvq0asl(fencedX60Qh_406);}}
                ;
                returnLabelX60Qh_407: ;}}
            eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*destX60Qh_394).memory_0));
            returnLabelX60Qh_395: ;}}
        returnLabelX60Qh_393: ;}}
    exc_0_sysvq0asl = X60QexitExc_12;
    return result_56;}
  ;
  string_0_sysvq0asl* X60Qlhs_60 = (&result_56.fld_1);
  nimStrDestroy((*X60Qlhs_60));
  string_0_sysvq0asl X60Qxc_19 = drawText_0_dra68ls39((&X60Qx_631.fld_1), memory_3);
  (*X60Qlhs_60) = X60Qxc_19;
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_13 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      {
        Strided_0_dra68ls39* destX60Qh_412 = (&(*(&X60Qx_631)).fld_1);
        {
          nimStrDestroy((*destX60Qh_412).backend_0);
          {
            seq_0_Iotb7mc_alg6wab0a sX60Qh_414 = (*destX60Qh_412).strides_0;
            {
              if  ((!(sX60Qh_414.data_0 == NIM_NIL))) {
                {
                  NI64 iX60Qh_415 = IL64(0);
                  XC2QXB4QlxX60Qh_416: ;
                  NB8 fencedX60Qh_417;
                  {
                    {
                      fencedX60Qh_417 = NIM_FALSE;
                      returnLabelX60Qh_420: ;}}
                  dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_414.data_0)));
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_417);}}
              ;
              returnLabelX60Qh_418: ;}}
          {
            seq_0_Iotb7mc_alg6wab0a sX60Qh_421 = (*destX60Qh_412).shape_0;
            {
              if  ((!(sX60Qh_421.data_0 == NIM_NIL))) {
                {
                  NI64 iX60Qh_422 = IL64(0);
                  XC2QXB4QlxX60Qh_423: ;
                  NB8 fencedX60Qh_424;
                  {
                    {
                      fencedX60Qh_424 = NIM_FALSE;
                      returnLabelX60Qh_427: ;}}
                  dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_421.data_0)));
                  seqFenceExit_0_sysvq0asl(fencedX60Qh_424);}}
              ;
              returnLabelX60Qh_425: ;}}
          eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*destX60Qh_412).memory_0));
          returnLabelX60Qh_413: ;}}
      returnLabelX60Qh_411: ;}}
  exc_0_sysvq0asl = X60QexitExc_13;
  return result_56;}
static inline seq_0_Iotb7mc_alg6wab0a newSeqUninit_0_I7whkjh1X60Qbody_0_dra68ls39(NI64 sizeX60Qb_8){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Iotb7mc_alg6wab0a result_57;
  if  (sizeX60Qb_8 == IL64(0)) {
    result_57 = (seq_0_Iotb7mc_alg6wab0a){
      .len_0 = sizeX60Qb_8, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_0;
    {
      {
        NI64 X60QconstRefTempX60Qh_430;
        LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qb_8, sizeof(NI64), &X60QconstRefTempX60Qh_430);
        memSize_0 = X60QconstRefTempX60Qh_430;
        if  (LENGC_OVF_) {
          goto XC2QXB4QctX60Qh_432;}
        ;
        XC2QXB4QczX60Qh_431: ;
        if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qb_8))) {
          goto XC2QXB4QceX60Qh_433;}
        ;
        XC2QXB4QctX60Qh_432: ;
        {
          memSize_0 = ((NI64)IL64(9223372036854775807));}
        XC2QXB4QceX60Qh_433: ;
        returnLabelX60Qh_434: ;}}
    void* X60Qx_632 = alloc_1_sysvq0asl(memSize_0);
    result_57 = (seq_0_Iotb7mc_alg6wab0a){
      .len_0 = sizeX60Qb_8, .data_0 = ((NI64*)X60Qx_632)}
    ;
    if  ((!(result_57.data_0 == NIM_NIL))) {
      string_0_sysvq0asl X60Qx_633 = (string_0_sysvq0asl){
        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
      ;}
    else {
      result_57.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_0);}
    ;}
  ;
  return result_57;}
static inline seq_0_I99ua0k1_dra68ls39 newSeqUninit_0_I288m2dX60Qbody_0_dra68ls39(NI64 sizeX60Qb_10){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_I99ua0k1_dra68ls39 result_58;
  if  (sizeX60Qb_10 == IL64(0)) {
    result_58 = (seq_0_I99ua0k1_dra68ls39){
      .len_0 = sizeX60Qb_10, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_1;
    {
      {
        NI64 X60QconstRefTempX60Qh_450;
        LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qb_10, sizeof(Axis_0_dra68ls39), &X60QconstRefTempX60Qh_450);
        memSize_1 = X60QconstRefTempX60Qh_450;
        if  (LENGC_OVF_) {
          goto XC2QXB4QctX60Qh_452;}
        ;
        XC2QXB4QczX60Qh_451: ;
        if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qb_10))) {
          goto XC2QXB4QceX60Qh_453;}
        ;
        XC2QXB4QctX60Qh_452: ;
        {
          memSize_1 = ((NI64)IL64(9223372036854775807));}
        XC2QXB4QceX60Qh_453: ;
        returnLabelX60Qh_454: ;}}
    void* X60Qx_634 = alloc_1_sysvq0asl(memSize_1);
    result_58 = (seq_0_I99ua0k1_dra68ls39){
      .len_0 = sizeX60Qb_10, .data_0 = ((Axis_0_dra68ls39*)X60Qx_634)}
    ;
    if  ((!(result_58.data_0 == NIM_NIL))) {
      string_0_sysvq0asl X60Qx_635 = (string_0_sysvq0asl){
        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
      ;}
    else {
      result_58.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_1);}
    ;}
  ;
  return result_58;}
static inline seq_0_Iysn62v1_con0ljxz8 newSeqUninit_0_IsderpbX60Qbody_0_dra68ls39(NI64 sizeX60Qb_12){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Iysn62v1_con0ljxz8 result_59;
  if  (sizeX60Qb_12 == IL64(0)) {
    result_59 = (seq_0_Iysn62v1_con0ljxz8){
      .len_0 = sizeX60Qb_12, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_2;
    {
      {
        NI64 X60QconstRefTempX60Qh_470;
        LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qb_12, sizeof(seq_0_Iotb7mc_alg6wab0a), &X60QconstRefTempX60Qh_470);
        memSize_2 = X60QconstRefTempX60Qh_470;
        if  (LENGC_OVF_) {
          goto XC2QXB4QctX60Qh_472;}
        ;
        XC2QXB4QczX60Qh_471: ;
        if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qb_12))) {
          goto XC2QXB4QceX60Qh_473;}
        ;
        XC2QXB4QctX60Qh_472: ;
        {
          memSize_2 = ((NI64)IL64(9223372036854775807));}
        XC2QXB4QceX60Qh_473: ;
        returnLabelX60Qh_474: ;}}
    void* X60Qx_636 = alloc_1_sysvq0asl(memSize_2);
    result_59 = (seq_0_Iysn62v1_con0ljxz8){
      .len_0 = sizeX60Qb_12, .data_0 = ((seq_0_Iotb7mc_alg6wab0a*)X60Qx_636)}
    ;
    if  ((!(result_59.data_0 == NIM_NIL))) {
      string_0_sysvq0asl X60Qx_637 = (string_0_sysvq0asl){
        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
      ;}
    else {
      result_59.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_2);}
    ;}
  ;
  return result_59;}
static inline NI64* getQ_8_Ii9b88kX60Qbody_0_dra68ls39(seq_0_Iotb7mc_alg6wab0a* sX60Qb_42, NI64 iX60Qb_15){
  NI64* result_71;
  result_71 = (&(*sX60Qb_42).data_0[iX60Qb_15]);
  return result_71;}
seq_0_Iotb7mc_alg6wab0a newSeq_1_Ifq0odo1X60Qbody_0_dra68ls39(NI64 sizeX60Qb_16){
  seq_0_Iotb7mc_alg6wab0a result_78;
  if  (sizeX60Qb_16 == IL64(0)) {
    result_78 = (seq_0_Iotb7mc_alg6wab0a){
      .len_0 = sizeX60Qb_16, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_4 = memSizeInBytes_0_Iqj0wsf_alg6wab0a(sizeX60Qb_16);
    void* X60Qx_639 = alloc_1_sysvq0asl(memSize_4);
    result_78 = (seq_0_Iotb7mc_alg6wab0a){
      .len_0 = sizeX60Qb_16, .data_0 = ((NI64*)X60Qx_639)}
    ;
    if  ((!(result_78.data_0 == NIM_NIL))) {
      NI64 i_19 = IL64(0);
      if  (i_19 < sizeX60Qb_16) {
        while  (NIM_TRUE) {
          result_78.data_0[i_19] = ((NI64)IL64(0));
          i_19 = ((NI64)(i_19 + IL64(1)));
          if (!(i_19 < sizeX60Qb_16)) break;}}
      ;
      XC2QXB4Qlx_1: ;}
    else {
      result_78.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_4);}
    ;}
  ;
  return result_78;}
static inline void putQ_8_Ijgx1q61X60Qbody_0_dra68ls39(seq_0_Iotb7mc_alg6wab0a* sX60Qb_45, NI64 iX60Qb_21, NI64 elemX60Qb_5){
  (*sX60Qb_45).data_0[iX60Qb_21] = elemX60Qb_5;}
static inline NI64 len_3_I6oev821_dra68ls39(seq_0_I99ua0k1_dra68ls39 s_46){
  NI64 result_80;
  result_80 = s_46.len_0;
  return result_80;}
static inline Axis_0_dra68ls39* getQ_8_Iug16xg1_dra68ls39(seq_0_I99ua0k1_dra68ls39* s_47, NI64 i_22){
  if  ((!(i_22 < (*s_47).len_0))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
    );}
  ;
  if  ((!(IL64(0) <= i_22))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
    );}
  ;
  Axis_0_dra68ls39* resultX60Qwres_0;
  {
    {
      resultX60Qwres_0 = (&(*(&(*s_47))).data_0[i_22]);
      returnLabelX60Qh_532: ;}}
  return resultX60Qwres_0;}
static inline string_0_sysvq0asl* getQ_8_Io06vsh1X60Qbody_0_dra68ls39(seq_0_Ixdx2fh1_alg6wab0a* sX60Qb_49, NI64 iX60Qb_23){
  string_0_sysvq0asl* result_86;
  result_86 = (&(*sX60Qb_49).data_0[iX60Qb_23]);
  return result_86;}
static inline string_0_sysvq0asl* getQ_8_Io06vsh1_dra68ls39(seq_0_Ixdx2fh1_alg6wab0a* s_49, NI64 i_23){
  if  ((!(i_23 < (*s_49).len_0))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
    );}
  ;
  if  ((!(IL64(0) <= i_23))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
    );}
  ;
  string_0_sysvq0asl* resultX60Qwres_0;
  {
    {
      resultX60Qwres_0 = (&(*(&(*s_49))).data_0[i_23]);
      returnLabelX60Qh_536: ;}}
  return resultX60Qwres_0;}
static inline seq_0_Iotb7mc_alg6wab0a* getQ_8_Iiqbqix1X60Qbody_0_dra68ls39(seq_0_Iysn62v1_con0ljxz8* sX60Qb_55, NI64 iX60Qb_25){
  seq_0_Iotb7mc_alg6wab0a* result_94;
  result_94 = (&(*sX60Qb_55).data_0[iX60Qb_25]);
  return result_94;}
static inline seq_0_Iotb7mc_alg6wab0a* getQ_8_Iiqbqix1_dra68ls39(seq_0_Iysn62v1_con0ljxz8* s_55, NI64 i_25){
  if  ((!(i_25 < (*s_55).len_0))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
    );}
  ;
  if  ((!(IL64(0) <= i_25))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
    );}
  ;
  seq_0_Iotb7mc_alg6wab0a* resultX60Qwres_0;
  {
    {
      resultX60Qwres_0 = (&(*(&(*s_55))).data_0[i_25]);
      returnLabelX60Qh_572: ;}}
  return resultX60Qwres_0;}
static inline seq_0_Ixdx2fh1_alg6wab0a newSeqUninit_0_Im3cqd9X60Qbody_0_dra68ls39(NI64 sizeX60Qb_17){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Ixdx2fh1_alg6wab0a result_95;
  if  (sizeX60Qb_17 == IL64(0)) {
    result_95 = (seq_0_Ixdx2fh1_alg6wab0a){
      .len_0 = sizeX60Qb_17, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_5;
    {
      {
        NI64 X60QconstRefTempX60Qh_575;
        LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qb_17, sizeof(string_0_sysvq0asl), &X60QconstRefTempX60Qh_575);
        memSize_5 = X60QconstRefTempX60Qh_575;
        if  (LENGC_OVF_) {
          goto XC2QXB4QctX60Qh_577;}
        ;
        XC2QXB4QczX60Qh_576: ;
        if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qb_17))) {
          goto XC2QXB4QceX60Qh_578;}
        ;
        XC2QXB4QctX60Qh_577: ;
        {
          memSize_5 = ((NI64)IL64(9223372036854775807));}
        XC2QXB4QceX60Qh_578: ;
        returnLabelX60Qh_579: ;}}
    void* X60Qx_647 = alloc_1_sysvq0asl(memSize_5);
    result_95 = (seq_0_Ixdx2fh1_alg6wab0a){
      .len_0 = sizeX60Qb_17, .data_0 = ((string_0_sysvq0asl*)X60Qx_647)}
    ;
    if  ((!(result_95.data_0 == NIM_NIL))) {
      string_0_sysvq0asl X60Qx_648 = (string_0_sysvq0asl){
        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
      ;}
    else {
      result_95.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_5);}
    ;}
  ;
  return result_95;}
static inline seq_0_Iflf8jf1_con0ljxz8 newSeqUninit_0_I5mozxi1X60Qbody_0_dra68ls39(NI64 sizeX60Qb_19){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Iflf8jf1_con0ljxz8 result_106;
  if  (sizeX60Qb_19 == IL64(0)) {
    result_106 = (seq_0_Iflf8jf1_con0ljxz8){
      .len_0 = sizeX60Qb_19, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_6;
    {
      {
        NI64 X60QconstRefTempX60Qh_631;
        LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qb_19, sizeof(NB8), &X60QconstRefTempX60Qh_631);
        memSize_6 = X60QconstRefTempX60Qh_631;
        if  (LENGC_OVF_) {
          goto XC2QXB4QctX60Qh_633;}
        ;
        XC2QXB4QczX60Qh_632: ;
        if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qb_19))) {
          goto XC2QXB4QceX60Qh_634;}
        ;
        XC2QXB4QctX60Qh_633: ;
        {
          memSize_6 = ((NI64)IL64(9223372036854775807));}
        XC2QXB4QceX60Qh_634: ;
        returnLabelX60Qh_635: ;}}
    void* X60Qx_656 = alloc_1_sysvq0asl(memSize_6);
    result_106 = (seq_0_Iflf8jf1_con0ljxz8){
      .len_0 = sizeX60Qb_19, .data_0 = ((NB8*)X60Qx_656)}
    ;
    if  ((!(result_106.data_0 == NIM_NIL))) {
      string_0_sysvq0asl X60Qx_657 = (string_0_sysvq0asl){
        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
      ;}
    else {
      result_106.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_6);}
    ;}
  ;
  return result_106;}
static inline Strided_0_dra68ls39* getQ_8_IsanyccX60Qbody_0_dra68ls39(seq_0_Ih8nqox1_dra68ls39* sX60Qb_63, NI64 iX60Qb_29){
  Strided_0_dra68ls39* result_110;
  result_110 = (&(*sX60Qb_63).data_0[iX60Qb_29]);
  return result_110;}
static inline NI64* getQ_11_I07krrj1X60Qbody_0_dra68ls39(openArray_0_Ij9i6zj_alg6wab0a xX60Qb_16, NI64 idxX60Qb_2){
  NI64* result_119;
  result_119 = (&xX60Qb_16.a_0[idxX60Qb_2]);
  return result_119;}
static inline string_0_sysvq0asl* getQ_11_IggvztrX60Qbody_0_dra68ls39(openArray_0_Ig73pnk_alg6wab0a xX60Qb_17, NI64 idxX60Qb_3){
  string_0_sysvq0asl* result_131;
  result_131 = (&xX60Qb_17.a_0[idxX60Qb_3]);
  return result_131;}
void eQdestroy_1_Il80but_dra68ls39(seq_0_I99ua0k1_dra68ls39 s_98){
  if  ((!(s_98.data_0 == NIM_NIL))) {
    {
      NI64 i_36 = IL64(0);
      if  (i_36 < s_98.len_0) {
        while  (NIM_TRUE) {
          {
            {
              Axis_0_dra68ls39* destX60Qh_725 = (&s_98.data_0[i_36]);
              {
                {
                  seq_0_Ixdx2fh1_alg6wab0a sX60Qh_727 = (*destX60Qh_725).labels_0;
                  {
                    if  ((!(sX60Qh_727.data_0 == NIM_NIL))) {
                      {
                        NI64 iX60Qh_728 = IL64(0);
                        if  (iX60Qh_728 < sX60Qh_727.len_0) {
                          while  (NIM_TRUE) {
                            {
                              nimStrDestroy(sX60Qh_727.data_0[iX60Qh_728]);
                              iX60Qh_728 = ((NI64)(iX60Qh_728 + IL64(1)));}
                            if (!(iX60Qh_728 < sX60Qh_727.len_0)) break;}}
                        ;
                        XC2QXB4QlxX60Qh_729: ;
                        NB8 fencedX60Qh_730;
                        {
                          {
                            fencedX60Qh_730 = NIM_FALSE;
                            returnLabelX60Qh_733: ;}}
                        dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_727.data_0)));
                        seqFenceExit_0_sysvq0asl(fencedX60Qh_730);}}
                    ;
                    returnLabelX60Qh_731: ;}}
                nimStrDestroy((*destX60Qh_725).one_0);
                nimStrDestroy((*destX60Qh_725).name_0);
                returnLabelX60Qh_726: ;}}
            i_36 = ((NI64)(i_36 + IL64(1)));}
          if (!(i_36 < s_98.len_0)) break;}}
      ;
      XC2QXB4Qlx_1: ;
      NB8 fenced_6;
      {
        {
          fenced_6 = NIM_FALSE;
          returnLabelX60Qh_735: ;}}
      dealloc_1_sysvq0asl(((void*)((void*)s_98.data_0)));
      seqFenceExit_0_sysvq0asl(fenced_6);}}
  ;}
static inline void eQwasMoved_1_Iw1lg1o1_dra68ls39(seq_0_I99ua0k1_dra68ls39* s_99){
  (*s_99).len_0 = IL64(0);
  (*s_99).data_0 = NIM_NIL;}
seq_0_I99ua0k1_dra68ls39 eQdup_1_Imjzsge1_dra68ls39(seq_0_I99ua0k1_dra68ls39 a_29){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_I99ua0k1_dra68ls39 result_134;
  NI64 X60Qx_668;
  {
    {
      X60Qx_668 = a_29.len_0;
      returnLabelX60Qh_738: ;}}
  {
    {
      if  (X60Qx_668 == IL64(0)) {
        result_134 = (seq_0_I99ua0k1_dra68ls39){
          .len_0 = X60Qx_668, .data_0 = NIM_NIL}
        ;}
      else {
        NI64 memSizeX60Qh_741;
        {
          {
            NI64 X60QconstRefTempX60Qh_747;
            LENGC_OVF_ = __builtin_mul_overflow(X60Qx_668, sizeof(Axis_0_dra68ls39), &X60QconstRefTempX60Qh_747);
            memSizeX60Qh_741 = X60QconstRefTempX60Qh_747;
            if  (LENGC_OVF_) {
              goto XC2QXB4QctX60Qh_749;}
            ;
            XC2QXB4QczX60Qh_748: ;
            if  ((!(((NI64)IL64(4611686018427387903)) < X60Qx_668))) {
              goto XC2QXB4QceX60Qh_750;}
            ;
            XC2QXB4QctX60Qh_749: ;
            {
              memSizeX60Qh_741 = ((NI64)IL64(9223372036854775807));}
            XC2QXB4QceX60Qh_750: ;
            returnLabelX60Qh_751: ;}}
        void* X60QxX60Qh_742 = alloc_1_sysvq0asl(memSizeX60Qh_741);
        result_134 = (seq_0_I99ua0k1_dra68ls39){
          .len_0 = X60Qx_668, .data_0 = ((Axis_0_dra68ls39*)X60QxX60Qh_742)}
        ;
        if  ((!(result_134.data_0 == NIM_NIL))) {
          string_0_sysvq0asl X60QxX60Qh_743 = (string_0_sysvq0asl){
            .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
          ;}
        else {
          result_134.len_0 = IL64(0);
          oomHandler_0_sysvq0asl(memSizeX60Qh_741);}
        ;}
      ;
      returnLabelX60Qh_744: ;}}
  NI64 i_37 = IL64(0);
  if  (i_37 < result_134.len_0) {
    while  (NIM_TRUE) {
      Axis_0_dra68ls39 X60Qxc_21;
      {
        Axis_0_dra68ls39* srcX60Qh_752 = (&a_29.data_0[i_37]);
        {
          string_0_sysvq0asl X60QxX60Qh_754 = nimStrDup((*srcX60Qh_752).name_0);
          X60Qxc_21.name_0 = X60QxX60Qh_754;
          string_0_sysvq0asl X60QxX60Qh_755 = nimStrDup((*srcX60Qh_752).one_0);
          X60Qxc_21.one_0 = X60QxX60Qh_755;
          seq_0_Ixdx2fh1_alg6wab0a X60QxX60Qh_756;
          {
            seq_0_Ixdx2fh1_alg6wab0a aX60Qh_758 = (*srcX60Qh_752).labels_0;
            {
              NI64 X60QxX60Qh_760;
              {
                {
                  X60QxX60Qh_760 = aX60Qh_758.len_0;
                  returnLabelX60Qh_767: ;}}
              {
                {
                  if  (X60QxX60Qh_760 == IL64(0)) {
                    X60QxX60Qh_756 = (seq_0_Ixdx2fh1_alg6wab0a){
                      .len_0 = X60QxX60Qh_760, .data_0 = NIM_NIL}
                    ;}
                  else {
                    NI64 memSizeX60Qh_770;
                    {
                      {
                        NI64 X60QconstRefTempX60Qh_776;
                        LENGC_OVF_ = __builtin_mul_overflow(X60QxX60Qh_760, sizeof(string_0_sysvq0asl), &X60QconstRefTempX60Qh_776);
                        memSizeX60Qh_770 = X60QconstRefTempX60Qh_776;
                        if  (LENGC_OVF_) {
                          goto XC2QXB4QctX60Qh_778;}
                        ;
                        XC2QXB4QczX60Qh_777: ;
                        if  ((!(((NI64)IL64(4611686018427387903)) < X60QxX60Qh_760))) {
                          goto XC2QXB4QceX60Qh_779;}
                        ;
                        XC2QXB4QctX60Qh_778: ;
                        {
                          memSizeX60Qh_770 = ((NI64)IL64(9223372036854775807));}
                        XC2QXB4QceX60Qh_779: ;
                        returnLabelX60Qh_780: ;}}
                    void* X60QxX60Qh_771 = alloc_1_sysvq0asl(memSizeX60Qh_770);
                    X60QxX60Qh_756 = (seq_0_Ixdx2fh1_alg6wab0a){
                      .len_0 = X60QxX60Qh_760, .data_0 = ((string_0_sysvq0asl*)X60QxX60Qh_771)}
                    ;
                    if  ((!(X60QxX60Qh_756.data_0 == NIM_NIL))) {
                      string_0_sysvq0asl X60QxX60Qh_772 = (string_0_sysvq0asl){
                        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
                      ;}
                    else {
                      X60QxX60Qh_756.len_0 = IL64(0);
                      oomHandler_0_sysvq0asl(memSizeX60Qh_770);}
                    ;}
                  ;
                  returnLabelX60Qh_773: ;}}
              NI64 iX60Qh_761 = IL64(0);
              if  (iX60Qh_761 < X60QxX60Qh_756.len_0) {
                while  (NIM_TRUE) {
                  string_0_sysvq0asl X60QxcX60Qh_762 = nimStrDup(aX60Qh_758.data_0[iX60Qh_761]);
                  X60QxX60Qh_756.data_0[iX60Qh_761] = X60QxcX60Qh_762;
                  iX60Qh_761 = ((NI64)(iX60Qh_761 + IL64(1)));
                  if (!(iX60Qh_761 < X60QxX60Qh_756.len_0)) break;}}
              ;
              XC2QXB4QlxX60Qh_763: ;
              returnLabelX60Qh_764: ;}}
          X60Qxc_21.labels_0 = X60QxX60Qh_756;
          returnLabelX60Qh_757: ;}}
      result_134.data_0[i_37] = X60Qxc_21;
      i_37 = ((NI64)(i_37 + IL64(1)));
      if (!(i_37 < result_134.len_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  return result_134;}
void eQdestroy_1_I23jbh2_dra68ls39(seq_0_Ih8nqox1_dra68ls39 s_107){
  if  ((!(s_107.data_0 == NIM_NIL))) {
    {
      NI64 i_45 = IL64(0);
      if  (i_45 < s_107.len_0) {
        while  (NIM_TRUE) {
          {
            {
              Strided_0_dra68ls39* destX60Qh_852 = (&s_107.data_0[i_45]);
              {
                nimStrDestroy((*destX60Qh_852).backend_0);
                {
                  seq_0_Iotb7mc_alg6wab0a sX60Qh_854 = (*destX60Qh_852).strides_0;
                  {
                    if  ((!(sX60Qh_854.data_0 == NIM_NIL))) {
                      {
                        NI64 iX60Qh_855 = IL64(0);
                        XC2QXB4QlxX60Qh_856: ;
                        NB8 fencedX60Qh_857;
                        {
                          {
                            fencedX60Qh_857 = NIM_FALSE;
                            returnLabelX60Qh_860: ;}}
                        dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_854.data_0)));
                        seqFenceExit_0_sysvq0asl(fencedX60Qh_857);}}
                    ;
                    returnLabelX60Qh_858: ;}}
                {
                  seq_0_Iotb7mc_alg6wab0a sX60Qh_861 = (*destX60Qh_852).shape_0;
                  {
                    if  ((!(sX60Qh_861.data_0 == NIM_NIL))) {
                      {
                        NI64 iX60Qh_862 = IL64(0);
                        XC2QXB4QlxX60Qh_863: ;
                        NB8 fencedX60Qh_864;
                        {
                          {
                            fencedX60Qh_864 = NIM_FALSE;
                            returnLabelX60Qh_867: ;}}
                        dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_861.data_0)));
                        seqFenceExit_0_sysvq0asl(fencedX60Qh_864);}}
                    ;
                    returnLabelX60Qh_865: ;}}
                eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*destX60Qh_852).memory_0));
                returnLabelX60Qh_853: ;}}
            i_45 = ((NI64)(i_45 + IL64(1)));}
          if (!(i_45 < s_107.len_0)) break;}}
      ;
      XC2QXB4Qlx_1: ;
      NB8 fenced_12;
      {
        {
          fenced_12 = NIM_FALSE;
          returnLabelX60Qh_869: ;}}
      dealloc_1_sysvq0asl(((void*)((void*)s_107.data_0)));
      seqFenceExit_0_sysvq0asl(fenced_12);}}
  ;}
void eQdestroyQ_SX53tridedX2e0X2edra68ls39_0_dra68ls39(Strided_0_dra68ls39* dest_0){
  nimStrDestroy((*dest_0).backend_0);
  {
    seq_0_Iotb7mc_alg6wab0a sX60Qh_1039 = (*dest_0).strides_0;
    {
      if  ((!(sX60Qh_1039.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_1040 = IL64(0);
          XC2QXB4QlxX60Qh_1041: ;
          NB8 fencedX60Qh_1042;
          {
            {
              fencedX60Qh_1042 = NIM_FALSE;
              returnLabelX60Qh_1045: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1039.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_1042);}}
      ;
      returnLabelX60Qh_1043: ;}}
  {
    seq_0_Iotb7mc_alg6wab0a sX60Qh_1046 = (*dest_0).shape_0;
    {
      if  ((!(sX60Qh_1046.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_1047 = IL64(0);
          XC2QXB4QlxX60Qh_1048: ;
          NB8 fencedX60Qh_1049;
          {
            {
              fencedX60Qh_1049 = NIM_FALSE;
              returnLabelX60Qh_1052: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1046.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_1049);}}
      ;
      returnLabelX60Qh_1050: ;}}
  eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*dest_0).memory_0));}
void eQwasmovedQ_SX53tridedX2e0X2edra68ls39_0_dra68ls39(Strided_0_dra68ls39* dest_0){
  eQwasmovedQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*dest_0).memory_0));
  {
    seq_0_Iotb7mc_alg6wab0a* sX60Qh_1053 = (&(*dest_0).shape_0);
    {
      (*sX60Qh_1053).len_0 = IL64(0);
      (*sX60Qh_1053).data_0 = NIM_NIL;
      returnLabelX60Qh_1054: ;}}
  {
    seq_0_Iotb7mc_alg6wab0a* sX60Qh_1055 = (&(*dest_0).strides_0);
    {
      (*sX60Qh_1055).len_0 = IL64(0);
      (*sX60Qh_1055).data_0 = NIM_NIL;
      returnLabelX60Qh_1056: ;}}
  nimStrWasMoved((&(*dest_0).backend_0));}
void eQdestroyQ_SX41xisX2e0X2edra68ls39_0_dra68ls39(Axis_0_dra68ls39* dest_0){
  {
    seq_0_Ixdx2fh1_alg6wab0a sX60Qh_1139 = (*dest_0).labels_0;
    {
      if  ((!(sX60Qh_1139.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_1140 = IL64(0);
          if  (iX60Qh_1140 < sX60Qh_1139.len_0) {
            while  (NIM_TRUE) {
              {
                nimStrDestroy(sX60Qh_1139.data_0[iX60Qh_1140]);
                iX60Qh_1140 = ((NI64)(iX60Qh_1140 + IL64(1)));}
              if (!(iX60Qh_1140 < sX60Qh_1139.len_0)) break;}}
          ;
          XC2QXB4QlxX60Qh_1141: ;
          NB8 fencedX60Qh_1142;
          {
            {
              fencedX60Qh_1142 = NIM_FALSE;
              returnLabelX60Qh_1145: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1139.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_1142);}}
      ;
      returnLabelX60Qh_1143: ;}}
  nimStrDestroy((*dest_0).one_0);
  nimStrDestroy((*dest_0).name_0);}
void eQdestroyQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39(DrawOptions_0_dra68ls39* dest_0){
  {
    seq_0_Iysn62v1_con0ljxz8 sX60Qh_1196 = (*dest_0).keep_0;
    {
      if  ((!(sX60Qh_1196.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_1197 = IL64(0);
          if  (iX60Qh_1197 < sX60Qh_1196.len_0) {
            while  (NIM_TRUE) {
              {
                {
                  seq_0_Iotb7mc_alg6wab0a sX60Qh_1201 = sX60Qh_1196.data_0[iX60Qh_1197];
                  {
                    if  ((!(sX60Qh_1201.data_0 == NIM_NIL))) {
                      {
                        NI64 iX60Qh_1202 = IL64(0);
                        XC2QXB4QlxX60Qh_1203: ;
                        NB8 fencedX60Qh_1204;
                        {
                          {
                            fencedX60Qh_1204 = NIM_FALSE;
                            returnLabelX60Qh_1207: ;}}
                        dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1201.data_0)));
                        seqFenceExit_0_sysvq0asl(fencedX60Qh_1204);}}
                    ;
                    returnLabelX60Qh_1205: ;}}
                iX60Qh_1197 = ((NI64)(iX60Qh_1197 + IL64(1)));}
              if (!(iX60Qh_1197 < sX60Qh_1196.len_0)) break;}}
          ;
          XC2QXB4QlxX60Qh_1198: ;
          NB8 fencedX60Qh_1199;
          {
            {
              fencedX60Qh_1199 = NIM_FALSE;
              returnLabelX60Qh_1209: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1196.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_1199);}}
      ;
      returnLabelX60Qh_1200: ;}}
  nimStrDestroy((*dest_0).legend_0);
  {
    seq_0_I99ua0k1_dra68ls39 sX60Qh_1210 = (*dest_0).axes_0;
    {
      if  ((!(sX60Qh_1210.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_1211 = IL64(0);
          if  (iX60Qh_1211 < sX60Qh_1210.len_0) {
            while  (NIM_TRUE) {
              {
                {
                  Axis_0_dra68ls39* destX60Qh_1215 = (&sX60Qh_1210.data_0[iX60Qh_1211]);
                  {
                    {
                      seq_0_Ixdx2fh1_alg6wab0a sX60Qh_1217 = (*destX60Qh_1215).labels_0;
                      {
                        if  ((!(sX60Qh_1217.data_0 == NIM_NIL))) {
                          {
                            NI64 iX60Qh_1218 = IL64(0);
                            if  (iX60Qh_1218 < sX60Qh_1217.len_0) {
                              while  (NIM_TRUE) {
                                {
                                  nimStrDestroy(sX60Qh_1217.data_0[iX60Qh_1218]);
                                  iX60Qh_1218 = ((NI64)(iX60Qh_1218 + IL64(1)));}
                                if (!(iX60Qh_1218 < sX60Qh_1217.len_0)) break;}}
                            ;
                            XC2QXB4QlxX60Qh_1219: ;
                            NB8 fencedX60Qh_1220;
                            {
                              {
                                fencedX60Qh_1220 = NIM_FALSE;
                                returnLabelX60Qh_1223: ;}}
                            dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1217.data_0)));
                            seqFenceExit_0_sysvq0asl(fencedX60Qh_1220);}}
                        ;
                        returnLabelX60Qh_1221: ;}}
                    nimStrDestroy((*destX60Qh_1215).one_0);
                    nimStrDestroy((*destX60Qh_1215).name_0);
                    returnLabelX60Qh_1216: ;}}
                iX60Qh_1211 = ((NI64)(iX60Qh_1211 + IL64(1)));}
              if (!(iX60Qh_1211 < sX60Qh_1210.len_0)) break;}}
          ;
          XC2QXB4QlxX60Qh_1212: ;
          NB8 fencedX60Qh_1213;
          {
            {
              fencedX60Qh_1213 = NIM_FALSE;
              returnLabelX60Qh_1225: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1210.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_1213);}}
      ;
      returnLabelX60Qh_1214: ;}}
  {
    seq_0_Iotb7mc_alg6wab0a sX60Qh_1226 = (*dest_0).mark_0;
    {
      if  ((!(sX60Qh_1226.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_1227 = IL64(0);
          XC2QXB4QlxX60Qh_1228: ;
          NB8 fencedX60Qh_1229;
          {
            {
              fencedX60Qh_1229 = NIM_FALSE;
              returnLabelX60Qh_1232: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1226.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_1229);}}
      ;
      returnLabelX60Qh_1230: ;}}}
void eQwasmovedQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39(DrawOptions_0_dra68ls39* dest_0){
  {
    seq_0_Iotb7mc_alg6wab0a* sX60Qh_1233 = (&(*dest_0).mark_0);
    {
      (*sX60Qh_1233).len_0 = IL64(0);
      (*sX60Qh_1233).data_0 = NIM_NIL;
      returnLabelX60Qh_1234: ;}}
  {
    seq_0_I99ua0k1_dra68ls39* sX60Qh_1235 = (&(*dest_0).axes_0);
    {
      (*sX60Qh_1235).len_0 = IL64(0);
      (*sX60Qh_1235).data_0 = NIM_NIL;
      returnLabelX60Qh_1236: ;}}
  nimStrWasMoved((&(*dest_0).legend_0));
  {
    seq_0_Iysn62v1_con0ljxz8* sX60Qh_1237 = (&(*dest_0).keep_0);
    {
      (*sX60Qh_1237).len_0 = IL64(0);
      (*sX60Qh_1237).data_0 = NIM_NIL;
      returnLabelX60Qh_1238: ;}}}
DrawOptions_0_dra68ls39 eQdupQ_SX44rawX4fptionsX2e0X2edra68ls39_0_dra68ls39(DrawOptions_0_dra68ls39* src_0){
  DrawOptions_0_dra68ls39 dest_0;
  dest_0.header_0 = (*src_0).header_0;
  dest_0.memory_0 = (*src_0).memory_0;
  dest_0.jumps_0 = (*src_0).jumps_0;
  dest_0.ghosts_0 = (*src_0).ghosts_0;
  dest_0.arrows_0 = (*src_0).arrows_0;
  dest_0.numbers_0 = (*src_0).numbers_0;
  dest_0.notes_0 = (*src_0).notes_0;
  dest_0.style_0 = (*src_0).style_0;
  dest_0.sel_0 = (*src_0).sel_0;
  seq_0_Iotb7mc_alg6wab0a X60Qx_731 = eQdup_1_Is27omc_alg6wab0a((*src_0).mark_0);
  dest_0.mark_0 = X60Qx_731;
  dest_0.tap_0 = (*src_0).tap_0;
  seq_0_I99ua0k1_dra68ls39 X60Qx_732 = eQdup_1_Imjzsge1_dra68ls39((*src_0).axes_0);
  dest_0.axes_0 = X60Qx_732;
  dest_0.look_0 = (*src_0).look_0;
  dest_0.tint_0 = (*src_0).tint_0;
  dest_0.tintByGrid_0 = (*src_0).tintByGrid_0;
  dest_0.lo_0 = (*src_0).lo_0;
  dest_0.hi_0 = (*src_0).hi_0;
  string_0_sysvq0asl X60Qx_733 = nimStrDup((*src_0).legend_0);
  dest_0.legend_0 = X60Qx_733;
  dest_0.minTile_0 = (*src_0).minTile_0;
  dest_0.maxTiles_0 = (*src_0).maxTiles_0;
  dest_0.maxMemory_0 = (*src_0).maxMemory_0;
  dest_0.edge_0 = (*src_0).edge_0;
  seq_0_Iysn62v1_con0ljxz8 X60Qx_734 = eQdup_1_If72tui1_con0ljxz8((*src_0).keep_0);
  dest_0.keep_0 = X60Qx_734;
  return dest_0;}
void eQdestroyQ_SX44rawingX2e0X2edra68ls39_0_dra68ls39(Drawing_0_dra68ls39* dest_0){
  {
    seq_0_Iflf8jf1_con0ljxz8 sX60Qh_1308 = (*dest_0).markedAt_0;
    {
      if  ((!(sX60Qh_1308.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_1309 = IL64(0);
          XC2QXB4QlxX60Qh_1310: ;
          NB8 fencedX60Qh_1311;
          {
            {
              fencedX60Qh_1311 = NIM_FALSE;
              returnLabelX60Qh_1314: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1308.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_1311);}}
      ;
      returnLabelX60Qh_1312: ;}}
  {
    seq_0_Iflf8jf1_con0ljxz8 sX60Qh_1315 = (*dest_0).marked_0;
    {
      if  ((!(sX60Qh_1315.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_1316 = IL64(0);
          XC2QXB4QlxX60Qh_1317: ;
          NB8 fencedX60Qh_1318;
          {
            {
              fencedX60Qh_1318 = NIM_FALSE;
              returnLabelX60Qh_1321: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1315.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_1318);}}
      ;
      returnLabelX60Qh_1319: ;}}
  {
    seq_0_Ixdx2fh1_alg6wab0a sX60Qh_1322 = (*dest_0).musts_0;
    {
      if  ((!(sX60Qh_1322.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_1323 = IL64(0);
          if  (iX60Qh_1323 < sX60Qh_1322.len_0) {
            while  (NIM_TRUE) {
              {
                nimStrDestroy(sX60Qh_1322.data_0[iX60Qh_1323]);
                iX60Qh_1323 = ((NI64)(iX60Qh_1323 + IL64(1)));}
              if (!(iX60Qh_1323 < sX60Qh_1322.len_0)) break;}}
          ;
          XC2QXB4QlxX60Qh_1324: ;
          NB8 fencedX60Qh_1325;
          {
            {
              fencedX60Qh_1325 = NIM_FALSE;
              returnLabelX60Qh_1328: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1322.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_1325);}}
      ;
      returnLabelX60Qh_1326: ;}}
  nimStrDestroy((*dest_0).parts_0);}
void eQdestroyQ_SX50lanX2e0X2edra68ls39_0_dra68ls39(Plan_0_dra68ls39* dest_0){
  {
    seq_0_Iotb7mc_alg6wab0a sX60Qh_1457 = (*dest_0).ls_0;
    {
      if  ((!(sX60Qh_1457.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_1458 = IL64(0);
          XC2QXB4QlxX60Qh_1459: ;
          NB8 fencedX60Qh_1460;
          {
            {
              fencedX60Qh_1460 = NIM_FALSE;
              returnLabelX60Qh_1463: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1457.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_1460);}}
      ;
      returnLabelX60Qh_1461: ;}}
  {
    seq_0_Iotb7mc_alg6wab0a sX60Qh_1464 = (*dest_0).gs_0;
    {
      if  ((!(sX60Qh_1464.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_1465 = IL64(0);
          XC2QXB4QlxX60Qh_1466: ;
          NB8 fencedX60Qh_1467;
          {
            {
              fencedX60Qh_1467 = NIM_FALSE;
              returnLabelX60Qh_1470: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1464.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_1467);}}
      ;
      returnLabelX60Qh_1468: ;}}
  {
    seq_0_Iotb7mc_alg6wab0a sX60Qh_1471 = (*dest_0).rs_0;
    {
      if  ((!(sX60Qh_1471.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_1472 = IL64(0);
          XC2QXB4QlxX60Qh_1473: ;
          NB8 fencedX60Qh_1474;
          {
            {
              fencedX60Qh_1474 = NIM_FALSE;
              returnLabelX60Qh_1477: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1471.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_1474);}}
      ;
      returnLabelX60Qh_1475: ;}}
  {
    seq_0_Iotb7mc_alg6wab0a sX60Qh_1478 = (*dest_0).cs_0;
    {
      if  ((!(sX60Qh_1478.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_1479 = IL64(0);
          XC2QXB4QlxX60Qh_1480: ;
          NB8 fencedX60Qh_1481;
          {
            {
              fencedX60Qh_1481 = NIM_FALSE;
              returnLabelX60Qh_1484: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1478.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_1481);}}
      ;
      returnLabelX60Qh_1482: ;}}}
void eQwasmovedQ_SX50lanX2e0X2edra68ls39_0_dra68ls39(Plan_0_dra68ls39* dest_0){
  {
    seq_0_Iotb7mc_alg6wab0a* sX60Qh_1485 = (&(*dest_0).cs_0);
    {
      (*sX60Qh_1485).len_0 = IL64(0);
      (*sX60Qh_1485).data_0 = NIM_NIL;
      returnLabelX60Qh_1486: ;}}
  {
    seq_0_Iotb7mc_alg6wab0a* sX60Qh_1487 = (&(*dest_0).rs_0);
    {
      (*sX60Qh_1487).len_0 = IL64(0);
      (*sX60Qh_1487).data_0 = NIM_NIL;
      returnLabelX60Qh_1488: ;}}
  {
    seq_0_Iotb7mc_alg6wab0a* sX60Qh_1489 = (&(*dest_0).gs_0);
    {
      (*sX60Qh_1489).len_0 = IL64(0);
      (*sX60Qh_1489).data_0 = NIM_NIL;
      returnLabelX60Qh_1490: ;}}
  {
    seq_0_Iotb7mc_alg6wab0a* sX60Qh_1491 = (&(*dest_0).ls_0);
    {
      (*sX60Qh_1491).len_0 = IL64(0);
      (*sX60Qh_1491).data_0 = NIM_NIL;
      returnLabelX60Qh_1492: ;}}}
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_dra68ls39(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_dra68ls39* dest_0){
  {
    Strided_0_dra68ls39* destX60Qh_1700 = (&(*dest_0).fld_1);
    {
      eQwasmovedQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*destX60Qh_1700).memory_0));
      {
        seq_0_Iotb7mc_alg6wab0a* sX60Qh_1702 = (&(*destX60Qh_1700).shape_0);
        {
          (*sX60Qh_1702).len_0 = IL64(0);
          (*sX60Qh_1702).data_0 = NIM_NIL;
          returnLabelX60Qh_1703: ;}}
      {
        seq_0_Iotb7mc_alg6wab0a* sX60Qh_1704 = (&(*destX60Qh_1700).strides_0);
        {
          (*sX60Qh_1704).len_0 = IL64(0);
          (*sX60Qh_1704).data_0 = NIM_NIL;
          returnLabelX60Qh_1705: ;}}
      nimStrWasMoved((&(*destX60Qh_1700).backend_0));
      returnLabelX60Qh_1701: ;}}}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_0_dra68ls39(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX56aluesX2e0X2eval65rcmq1_ans73xenm* dest_0){
  eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*dest_0).fld_1));}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_0_dra68ls39(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSseqX2e0X2eX49otb7mc_bachjlq201 dest_0){
  eQdestroy_1_Iez2nr5_alg6wab0a(dest_0.fld_1);}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_0_dra68ls39(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX53tridedX2e0X2edra68ls39_dra68ls39* dest_0){
  {
    Strided_0_dra68ls39* destX60Qh_1706 = (&(*dest_0).fld_1);
    {
      nimStrDestroy((*destX60Qh_1706).backend_0);
      {
        seq_0_Iotb7mc_alg6wab0a sX60Qh_1708 = (*destX60Qh_1706).strides_0;
        {
          if  ((!(sX60Qh_1708.data_0 == NIM_NIL))) {
            {
              NI64 iX60Qh_1709 = IL64(0);
              XC2QXB4QlxX60Qh_1710: ;
              NB8 fencedX60Qh_1711;
              {
                {
                  fencedX60Qh_1711 = NIM_FALSE;
                  returnLabelX60Qh_1714: ;}}
              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1708.data_0)));
              seqFenceExit_0_sysvq0asl(fencedX60Qh_1711);}}
          ;
          returnLabelX60Qh_1712: ;}}
      {
        seq_0_Iotb7mc_alg6wab0a sX60Qh_1715 = (*destX60Qh_1706).shape_0;
        {
          if  ((!(sX60Qh_1715.data_0 == NIM_NIL))) {
            {
              NI64 iX60Qh_1716 = IL64(0);
              XC2QXB4QlxX60Qh_1717: ;
              NB8 fencedX60Qh_1718;
              {
                {
                  fencedX60Qh_1718 = NIM_FALSE;
                  returnLabelX60Qh_1721: ;}}
              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1715.data_0)));
              seqFenceExit_0_sysvq0asl(fencedX60Qh_1718);}}
          ;
          returnLabelX60Qh_1719: ;}}
      eQdestroyQ_SX56aluesX2e0X2eval65rcmq1_0_val65rcmq1((&(*destX60Qh_1706).memory_0));
      returnLabelX60Qh_1707: ;}}}
static inline string_0_sysvq0asl nimStrDup(string_0_sysvq0asl s_51){
  string_0_sysvq0asl result_165;
  NI64 X60Qx_138;
  {
    {
      X60Qx_138 = ((NI64)((NU64)(s_51.bytes_0 & 255ull)));
      returnLabelX60Qh_1079: ;}}
  if  (X60Qx_138 == ((NI64)IL64(255))) {
    {
      NI64* memLocX60Qh_1080 = (&(*s_51.more_0).rc_0);
      {
        NI64 X60QxX60Qh_1081 = __atomic_add_fetch((&(*memLocX60Qh_1080)), IL64(1), __ATOMIC_SEQ_CST);
        returnLabelX60Qh_1082: ;}}}
  ;
  result_165 = (string_0_sysvq0asl){
    .bytes_0 = s_51.bytes_0, .more_0 = s_51.more_0}
  ;
  return result_165;}
static inline void eQwasMoved_1_Ia0kll01_alg6wab0a(seq_0_Iotb7mc_alg6wab0a* s_8){
  (*s_8).len_0 = IL64(0);
  (*s_8).data_0 = NIM_NIL;}
static inline NF64* getQ_8_Icpmxdm_ans73xenm(seq_0_Izimvvd1_ans73xenm* s_5, NI64 i_3){
  if  ((!(i_3 < (*s_5).len_0))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
    );}
  ;
  if  ((!(IL64(0) <= i_3))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
    );}
  ;
  NF64* resultX60Qwres_0;
  {
    {
      resultX60Qwres_0 = (&(*(&(*s_5))).data_0[i_3]);
      returnLabelX60Qh_1153: ;}}
  return resultX60Qwres_0;}
static inline NI64* getQ_8_Ii9b88k_ans73xenm(seq_0_Iotb7mc_alg6wab0a* s_9, NI64 i_5){
  if  ((!(i_5 < (*s_9).len_0))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
    );}
  ;
  if  ((!(IL64(0) <= i_5))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
    );}
  ;
  NI64* resultX60Qwres_0;
  {
    {
      resultX60Qwres_0 = (&(*(&(*s_9))).data_0[i_5]);
      returnLabelX60Qh_1160: ;}}
  return resultX60Qwres_0;}
static inline NU64* getQ_8_I8n4ets_con0ljxz8(seq_0_Ijmiee61_con0ljxz8* s_70, NI64 i_13){
  if  ((!(i_13 < (*s_70).len_0))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
    );}
  ;
  if  ((!(IL64(0) <= i_13))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
    );}
  ;
  NU64* resultX60Qwres_0;
  {
    {
      resultX60Qwres_0 = (&(*(&(*s_70))).data_0[i_13]);
      returnLabelX60Qh_742: ;}}
  return resultX60Qwres_0;}
static inline void nimStrWasMoved(string_0_sysvq0asl* s_48){
  (*s_48).bytes_0 = ((NU64)IL64(0));}
static inline NI64 nimCheckDiv(NI64 d_0){
  NI64 result_238;
  result_238 = d_0;
  if  (result_238 == ((NI64)IL64(0))) {
    {
      panic_0_sysvq0asl((string_0_sysvq0asl){
        .bytes_0 = 8028074707559998718ull, .more_0 = (&strlit_0_I6183454302388661071_sysvq0asl)}
      );}}
  ;
  return result_238;}
static inline NI64 len_3_I12oavy1_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_15){
  NI64 result_13;
  result_13 = s_15.len_0;
  return result_13;}
static inline void eQwasMoved_1_Ibrk79b1_con0ljxz8(seq_0_Iflf8jf1_con0ljxz8* s_169){
  (*s_169).len_0 = IL64(0);
  (*s_169).data_0 = NIM_NIL;}
static inline void putQ_8_Id8qcrh_cpuy20tdr1(seq_0_Iflf8jf1_con0ljxz8* s_34, NI64 i_121, NB8 elem_4){
  if  ((!(i_121 < (*s_34).len_0))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I254376287442003950_bufycwoyy1)}
    );}
  ;
  if  ((!(IL64(0) <= i_121))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I5800680306735620323_bufycwoyy1)}
    );}
  ;
  {
    {
      (*s_34).data_0[i_121] = elem_4;
      returnLabelX60Qh_1530: ;}}}
static inline void putQ_8_Ijgx1q61_bufycwoyy1(seq_0_Iotb7mc_alg6wab0a* s_11, NI64 i_6, NI64 elem_2){
  if  ((!(i_6 < (*s_11).len_0))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I254376287442003950_bufycwoyy1)}
    );}
  ;
  if  ((!(IL64(0) <= i_6))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I5800680306735620323_bufycwoyy1)}
    );}
  ;
  {
    {
      (*s_11).data_0[i_6] = elem_2;
      returnLabelX60Qh_1131: ;}}}
static inline NI64 len_3_Ixq6taz_alg6wab0a(seq_0_Ixdx2fh1_alg6wab0a s_17){
  NI64 result_18;
  result_18 = s_17.len_0;
  return result_18;}
static inline openArray_0_Ij9i6zj_alg6wab0a toOpenArray_1_I0f1kd4_ans73xenm(seq_0_Iotb7mc_alg6wab0a* s_13){
  openArray_0_Ij9i6zj_alg6wab0a result_42;
  NI64* X60Qx_193;
  {
    {
      X60Qx_193 = (*s_13).data_0;
      returnLabelX60Qh_1166: ;}}
  result_42 = (openArray_0_Ij9i6zj_alg6wab0a){
    .a_0 = X60Qx_193, .len_0 = (*s_13).len_0}
  ;
  return result_42;}
static inline NI64 len_6_I1j98r6_ans73xenm(openArray_0_Ij9i6zj_alg6wab0a a_25){
  NI64 result_72;
  result_72 = a_25.len_0;
  return result_72;}
static inline void add_0_I8fahwb_ask5c81m5(seq_0_Iotb7mc_alg6wab0a* s_18, NI64 elem_1){
  NB8 LENGC_OVF_ = NIM_FALSE;
  NB8 fenced_0;
  {
    {
      fenced_0 = NIM_FALSE;
      returnLabelX60Qh_1180: ;}}
  NI64 L_0 = (*s_18).len_0;
  {
    NI64 X60Qx_654;
    {
      seq_0_Iotb7mc_alg6wab0a sX60Qh_1181 = (*s_18);
      {
        if  ((!(sX60Qh_1181.data_0 == NIM_NIL))) {
          {
            NI64 X60QxX60Qh_1184 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_1181.data_0)));
            X60Qx_654 = X60QxX60Qh_1184;}}
        else {
          {
            X60Qx_654 = IL64(0);}}
        ;
        returnLabelX60Qh_1185: ;}}
    if  ((!(X60Qx_654 < ((NI64)(((NI64)(L_0 * sizeof(NI64))) + sizeof(NI64)))))) {
      goto X60QL_653;}
    ;
    {
      NB8 X60Qx_655;
      {
        {
          NI64 X60QxX60Qh_1189;
          {
            seq_0_Iotb7mc_alg6wab0a sX60Qh_1196 = (*s_18);
            {
              if  ((!(sX60Qh_1196.data_0 == NIM_NIL))) {
                {
                  NI64 X60QxX60Qh_1199 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_1196.data_0)));
                  X60QxX60Qh_1189 = X60QxX60Qh_1199;}}
              else {
                {
                  X60QxX60Qh_1189 = IL64(0);}}
              ;
              returnLabelX60Qh_1200: ;}}
          NI64 oldCapX60Qh_1190 = ((NI64)_Qlengc_sdiv64(X60QxX60Qh_1189, sizeof(NI64)));
          NI64 newCapX60Qh_1191 = recalcCap_0_sysvq0asl(oldCapX60Qh_1190, IL64(1));
          NI64 memSizeX60Qh_1192;
          {
            {
              NI64 X60QconstRefTempX60Qh_1203;
              LENGC_OVF_ = __builtin_mul_overflow(newCapX60Qh_1191, sizeof(NI64), &X60QconstRefTempX60Qh_1203);
              memSizeX60Qh_1192 = X60QconstRefTempX60Qh_1203;
              if  (LENGC_OVF_) {
                goto XC2QXB4QctX60Qh_1205;}
              ;
              XC2QXB4QczX60Qh_1204: ;
              if  ((!(((NI64)IL64(4611686018427387903)) < newCapX60Qh_1191))) {
                goto XC2QXB4QceX60Qh_1206;}
              ;
              XC2QXB4QctX60Qh_1205: ;
              {
                memSizeX60Qh_1192 = ((NI64)IL64(9223372036854775807));}
              XC2QXB4QceX60Qh_1206: ;
              returnLabelX60Qh_1207: ;}}
          void* X60QxX60Qh_1193 = realloc_1_sysvq0asl(((void*)((void*)(*s_18).data_0)), memSizeX60Qh_1192);
          NI64* pX60Qh_1194 = ((NI64*)X60QxX60Qh_1193);
          if  (pX60Qh_1194 == NIM_NIL) {
            oomHandler_0_sysvq0asl(memSizeX60Qh_1192);
            X60Qx_655 = NIM_FALSE;}
          else {
            (*s_18).data_0 = pX60Qh_1194;
            X60Qx_655 = NIM_TRUE;}
          ;
          returnLabelX60Qh_1195: ;}}
      if  (X60Qx_655) {
        goto X60QL_653;}
      ;}
    seqFenceExit_0_sysvq0asl(fenced_0);}
  goto X60QL_652;
  X60QL_653: ;
  {
    (*s_18).data_0[L_0] = elem_1;
    NI64* X60Qdesugar_0 = (&(*s_18).len_0);
    (*X60Qdesugar_0) = ((NI64)((*X60Qdesugar_0) + IL64(1)));
    seqFenceExit_0_sysvq0asl(fenced_0);}
  X60QL_652: ;}
static inline NI64 len_3_I3ob0m71_con0ljxz8(seq_0_Iysn62v1_con0ljxz8 s_65){
  NI64 result_105;
  result_105 = s_65.len_0;
  return result_105;}
static inline void add_0_Ig6072n_cmdqs323n1(seq_0_Ixdx2fh1_alg6wab0a* s_1, string_0_sysvq0asl elem_1){
  NB8 LENGC_OVF_ = NIM_FALSE;
  NB8 fenced_0;
  {
    {
      fenced_0 = NIM_FALSE;
      returnLabelX60Qh_154: ;}}
  NI64 L_0 = (*s_1).len_0;
  {
    NI64 X60Qx_34;
    {
      seq_0_Ixdx2fh1_alg6wab0a sX60Qh_155 = (*s_1);
      {
        if  ((!(sX60Qh_155.data_0 == NIM_NIL))) {
          {
            NI64 X60QxX60Qh_158 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_155.data_0)));
            X60Qx_34 = X60QxX60Qh_158;}}
        else {
          {
            X60Qx_34 = IL64(0);}}
        ;
        returnLabelX60Qh_159: ;}}
    if  ((!(X60Qx_34 < ((NI64)(((NI64)(L_0 * sizeof(string_0_sysvq0asl))) + sizeof(string_0_sysvq0asl)))))) {
      goto X60QL_33;}
    ;
    {
      NB8 X60Qx_35;
      {
        {
          NI64 X60QxX60Qh_163;
          {
            seq_0_Ixdx2fh1_alg6wab0a sX60Qh_170 = (*s_1);
            {
              if  ((!(sX60Qh_170.data_0 == NIM_NIL))) {
                {
                  NI64 X60QxX60Qh_173 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_170.data_0)));
                  X60QxX60Qh_163 = X60QxX60Qh_173;}}
              else {
                {
                  X60QxX60Qh_163 = IL64(0);}}
              ;
              returnLabelX60Qh_174: ;}}
          NI64 oldCapX60Qh_164 = ((NI64)_Qlengc_sdiv64(X60QxX60Qh_163, sizeof(string_0_sysvq0asl)));
          NI64 newCapX60Qh_165 = recalcCap_0_sysvq0asl(oldCapX60Qh_164, IL64(1));
          NI64 memSizeX60Qh_166;
          {
            {
              NI64 X60QconstRefTempX60Qh_177;
              LENGC_OVF_ = __builtin_mul_overflow(newCapX60Qh_165, sizeof(string_0_sysvq0asl), &X60QconstRefTempX60Qh_177);
              memSizeX60Qh_166 = X60QconstRefTempX60Qh_177;
              if  (LENGC_OVF_) {
                goto XC2QXB4QctX60Qh_179;}
              ;
              XC2QXB4QczX60Qh_178: ;
              if  ((!(((NI64)IL64(4611686018427387903)) < newCapX60Qh_165))) {
                goto XC2QXB4QceX60Qh_180;}
              ;
              XC2QXB4QctX60Qh_179: ;
              {
                memSizeX60Qh_166 = ((NI64)IL64(9223372036854775807));}
              XC2QXB4QceX60Qh_180: ;
              returnLabelX60Qh_181: ;}}
          void* X60QxX60Qh_167 = realloc_1_sysvq0asl(((void*)((void*)(*s_1).data_0)), memSizeX60Qh_166);
          string_0_sysvq0asl* pX60Qh_168 = ((string_0_sysvq0asl*)X60QxX60Qh_167);
          if  (pX60Qh_168 == NIM_NIL) {
            oomHandler_0_sysvq0asl(memSizeX60Qh_166);
            X60Qx_35 = NIM_FALSE;}
          else {
            (*s_1).data_0 = pX60Qh_168;
            X60Qx_35 = NIM_TRUE;}
          ;
          returnLabelX60Qh_169: ;}}
      if  (X60Qx_35) {
        goto X60QL_33;}
      ;}
    seqFenceExit_0_sysvq0asl(fenced_0);
    nimStrDestroy(elem_1);}
  goto X60QL_32;
  X60QL_33: ;
  {
    (*s_1).data_0[L_0] = elem_1;
    NI64* X60Qdesugar_6 = (&(*s_1).len_0);
    (*X60Qdesugar_6) = ((NI64)((*X60Qdesugar_6) + IL64(1)));
    seqFenceExit_0_sysvq0asl(fenced_0);}
  X60QL_32: ;}
static inline NI64 min_3_sysvq0asl(NI64 x_230, NI64 y_183){
  NI64 result_21;
  NI64 X60Qx_3;
  if  (x_230 <= y_183) {
    {
      X60Qx_3 = x_230;}}
  else {
    {
      X60Qx_3 = y_183;}}
  ;
  result_21 = X60Qx_3;
  return result_21;}
static inline NI64 max_3_sysvq0asl(NI64 x_237, NI64 y_190){
  NI64 result_32;
  NI64 X60Qx_9;
  if  (y_190 <= x_237) {
    {
      X60Qx_9 = x_237;}}
  else {
    {
      X60Qx_9 = y_190;}}
  ;
  result_32 = X60Qx_9;
  return result_32;}
static inline NB8* getQ_8_Ist65uy_cpuy20tdr1(seq_0_Iflf8jf1_con0ljxz8* s_33, NI64 i_120){
  if  ((!(i_120 < (*s_33).len_0))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
    );}
  ;
  if  ((!(IL64(0) <= i_120))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
    );}
  ;
  NB8* resultX60Qwres_0;
  {
    {
      resultX60Qwres_0 = (&(*(&(*s_33))).data_0[i_120]);
      returnLabelX60Qh_1526: ;}}
  return resultX60Qwres_0;}
static inline NI64 len_3_I9hktyf_con0ljxz8(seq_0_Iflf8jf1_con0ljxz8 s_184){
  NI64 result_257;
  result_257 = s_184.len_0;
  return result_257;}
static inline openArray_0_Ig73pnk_alg6wab0a toOpenArray_1_I6b60gk1_con0ljxz8(seq_0_Ixdx2fh1_alg6wab0a* s_84){
  openArray_0_Ig73pnk_alg6wab0a result_140;
  string_0_sysvq0asl* X60Qx_2235;
  {
    {
      X60Qx_2235 = (*s_84).data_0;
      returnLabelX60Qh_814: ;}}
  result_140 = (openArray_0_Ig73pnk_alg6wab0a){
    .a_0 = X60Qx_2235, .len_0 = (*s_84).len_0}
  ;
  return result_140;}
static inline NI64 len_6_Igv2wyu1_con0ljxz8(openArray_0_Ig73pnk_alg6wab0a a_73){
  NI64 result_229;
  result_229 = a_73.len_0;
  return result_229;}
static inline void eQwasMoved_1_I5vdnla_alg6wab0a(seq_0_Ixdx2fh1_alg6wab0a* s_12){
  (*s_12).len_0 = IL64(0);
  (*s_12).data_0 = NIM_NIL;}
static inline void seqFenceExit_0_sysvq0asl(NB8 fenced_0){
  }
static inline NB8 seqFenceEnter_0_I3rm6rj_alg6wab0a(void){
  NB8 result_16;
  result_16 = NIM_FALSE;
  return result_16;}
static inline NI64 memSizeInBytes_0_Iqj0wsf_alg6wab0a(NI64 size_6){
  NB8 LENGC_OVF_ = NIM_FALSE;
  NI64 result_21;
  NI64 X60QconstRefTemp_0;
  LENGC_OVF_ = __builtin_mul_overflow(size_6, sizeof(NI64), &X60QconstRefTemp_0);
  result_21 = X60QconstRefTemp_0;
  if  (LENGC_OVF_) {
    goto XC2QXB4Qct_1;}
  ;
  XC2QXB4Qcz_3: ;
  if  ((!(((NI64)IL64(4611686018427387903)) < size_6))) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qct_1: ;
  {
    result_21 = ((NI64)IL64(9223372036854775807));}
  XC2QXB4Qce_2: ;
  return result_21;}
static inline NI64 recalcCap_0_sysvq0asl(NI64 oldCap_0, NI64 addedElements_0){
  NB8 LENGC_OVF_ = NIM_FALSE;
  NI64 result_138;
  NI64 X60QconstRefTemp_0;
  LENGC_OVF_ = __builtin_add_overflow(oldCap_0, addedElements_0, &X60QconstRefTemp_0);
  NI64 requiredLen_0 = X60QconstRefTemp_0;
  if  (LENGC_OVF_) {
    {
      result_138 = ((NI64)IL64(9223372036854775807));}}
  else {
    {
      NI64 X60QconstRefTemp_1;
      LENGC_OVF_ = __builtin_add_overflow(oldCap_0, ((NI64)(((NI64)oldCap_0) >> ((NU64)IL64(1)))), &X60QconstRefTemp_1);
      result_138 = X60QconstRefTemp_1;
      if  (LENGC_OVF_) {
        {
          result_138 = requiredLen_0;}}
      else {
        {
          {
            {
              NI64 resultX60Qh_1046;
              NI64 X60QxX60Qh_1047;
              if  (requiredLen_0 <= result_138) {
                {
                  X60QxX60Qh_1047 = result_138;}}
              else {
                {
                  X60QxX60Qh_1047 = requiredLen_0;}}
              ;
              resultX60Qh_1046 = X60QxX60Qh_1047;
              result_138 = resultX60Qh_1046;
              returnLabelX60Qh_1048: ;}}}}
      ;
      if  ((!(((NI64)IL64(4611686018427387903)) < result_138))) {
        goto XC2QXB4Qce_2;}
      ;
      XC2QXB4Qcz_3: ;
      if  ((!(requiredLen_0 <= ((NI64)IL64(4611686018427387903))))) {
        goto XC2QXB4Qce_2;}
      ;
      XC2QXB4Qct_1: ;
      {
        result_138 = ((NI64)IL64(4611686018427387903));}
      XC2QXB4Qce_2: ;}}
  ;
  return result_138;}
