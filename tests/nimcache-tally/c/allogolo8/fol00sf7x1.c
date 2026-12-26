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
#include <string.h>
typedef struct X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs;
typedef struct Rtti_0_sysvq0asl Rtti_0_sysvq0asl;
typedef struct LongString_0_sysvq0asl LongString_0_sysvq0asl;
typedef struct seq_0_Iotb7mc_alg6wab0a{
  NI64 len_0;
  NI64* data_0;}
seq_0_Iotb7mc_alg6wab0a;
typedef struct Gather_0_fol00sf7x1{
  seq_0_Iotb7mc_alg6wab0a core_0;
  NI64 rows_0;
  NI64 rowStep_0;
  NI64 chunk_0;}
Gather_0_fol00sf7x1;
typedef struct seq_0_Iflf8jf1_con0ljxz8{
  NI64 len_0;
  NB8* data_0;}
seq_0_Iflf8jf1_con0ljxz8;
typedef struct openArray_0_Ij9i6zj_alg6wab0a{
  NI64* a_0;
  NI64 len_0;}
openArray_0_Ij9i6zj_alg6wab0a;
typedef N_CDECL_PTR(void,  X60Qt_0_IApointerZSEAcdeclZAfalseZAR18_ariqv3zzs)(void*);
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
typedef struct Numbers_0_I7ro4cf1_ariqv3zzs{
  NB8* first_0;
  NI64 count_0;
  NB8 lent_0;
  X60Qt_0_IApointerZSEAcdeclZAfalseZAR18_ariqv3zzs release_0;
  void* owner_0;}
Numbers_0_I7ro4cf1_ariqv3zzs;
typedef struct seq_0_I98s1ya_fol00sf7x1{
  NI64 len_0;
  NF32* data_0;}
seq_0_I98s1ya_fol00sf7x1;
typedef struct seq_0_Izimvvd1_ans73xenm{
  NI64 len_0;
  NF64* data_0;}
seq_0_Izimvvd1_ans73xenm;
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
typedef struct X60Qt_0_IAarrayAiS64ZS1_ans73xenm{
  NI64 a[IL64(1)];}
X60Qt_0_IAarrayAiS64ZS1_ans73xenm;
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
typedef struct RootObj_0_sysvq0asl{
  Rtti_0_sysvq0asl* vt_00;}
RootObj_0_sysvq0asl;
typedef struct string_0_sysvq0asl{
  NU64 bytes_0;
  LongString_0_sysvq0asl* more_0;}
string_0_sysvq0asl;
typedef struct Exception_0_sysvq0asl{
  RootObj_0_sysvq0asl Q;
  string_0_sysvq0asl msg_0;}
Exception_0_sysvq0asl;
typedef struct X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm{
  NI r_00;
  Exception_0_sysvq0asl d_00;}
X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm;
typedef struct X60Qt_0_IAarrayAiS8ZS8_fol00sf7x1{
  NI8 a[IL64(8)];}
X60Qt_0_IAarrayAiS8ZS8_fol00sf7x1;
typedef struct X60Qt_0_IAarrayAiS16ZS8_fol00sf7x1{
  NI16 a[IL64(8)];}
X60Qt_0_IAarrayAiS16ZS8_fol00sf7x1;
typedef struct X60Qt_0_IAarrayAiS32ZS8_fol00sf7x1{
  NI32 a[IL64(8)];}
X60Qt_0_IAarrayAiS32ZS8_fol00sf7x1;
typedef struct X60Qt_0_IAarrayAiS64ZS8_fol00sf7x1{
  NI64 a[IL64(8)];}
X60Qt_0_IAarrayAiS64ZS8_fol00sf7x1;
typedef struct X60Qt_0_IAarrayAuS8ZS8_fol00sf7x1{
  NU8 a[IL64(8)];}
X60Qt_0_IAarrayAuS8ZS8_fol00sf7x1;
typedef struct X60Qt_0_IAarrayAuS16ZS8_fol00sf7x1{
  NU16 a[IL64(8)];}
X60Qt_0_IAarrayAuS16ZS8_fol00sf7x1;
typedef struct X60Qt_0_IAarrayAuS32ZS8_fol00sf7x1{
  NU32 a[IL64(8)];}
X60Qt_0_IAarrayAuS32ZS8_fol00sf7x1;
typedef struct X60Qt_0_IAarrayAuS64ZS8_fol00sf7x1{
  NU64 a[IL64(8)];}
X60Qt_0_IAarrayAuS64ZS8_fol00sf7x1;
typedef struct X60Qt_0_IAarrayAfS32ZS8_fol00sf7x1{
  NF32 a[IL64(8)];}
X60Qt_0_IAarrayAfS32ZS8_fol00sf7x1;
typedef struct X60Qt_0_IAarrayAfS64ZS8_fol00sf7x1{
  NF64 a[IL64(8)];}
X60Qt_0_IAarrayAfS64ZS8_fol00sf7x1;
typedef struct Walk_0_bufycwoyy1{
  seq_0_Iotb7mc_alg6wab0a outer_0;
  seq_0_Iotb7mc_alg6wab0a sx_0;
  seq_0_Iotb7mc_alg6wab0a sy_0;
  seq_0_Iotb7mc_alg6wab0a index_0;
  NI64 i_0;
  NI64 j_0;
  NI64 n_0;
  NI64 si_0;
  NI64 sj_0;
  NI64 runs_0;
  NB8 started_0;}
Walk_0_bufycwoyy1;
typedef struct LongString_0_sysvq0asl{
  NI64 fullLen_0;
  NI64 rc_0;
  NI64 capImpl_0;
  NC8 data_0[];}
LongString_0_sysvq0asl;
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
typedef NU8 ReduceOp_0_opsouyxpu;

#define rSum_0_opsouyxpu ((NU8)IL64(0))
#define rProd_0_opsouyxpu ((NU8)IL64(1))
#define rMax_0_opsouyxpu ((NU8)IL64(2))
#define rMin_0_opsouyxpu ((NU8)IL64(3))
#define rAny_0_opsouyxpu ((NU8)IL64(4))
#define rAll_0_opsouyxpu ((NU8)IL64(5))
#define rArgmax_0_opsouyxpu ((NU8)IL64(6))
#define rArgmin_0_opsouyxpu ((NU8)IL64(7))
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
typedef NU8 DKind_0_dtyez3dct1;

#define dkBool_0_dtyez3dct1 ((NU8)IL64(0))
#define dkSigned_0_dtyez3dct1 ((NU8)IL64(1))
#define dkUnsigned_0_dtyez3dct1 ((NU8)IL64(2))
#define dkFloat_0_dtyez3dct1 ((NU8)IL64(3))
#define dkComplex_0_dtyez3dct1 ((NU8)IL64(4))
typedef N_NIMCALL_PTR(void,  X60Qt_0_IAiS64ZSEAnimcallZAfalseZAR17_sysvq0asl)(NI64);
typedef struct Rtti_0_sysvq0asl{
  NI64 dl_0;
  NU32* dy_0;
  void* mt_0[];}
Rtti_0_sysvq0asl;
seq_0_Iotb7mc_alg6wab0a newSeq_1_Ifq0odo1X60Qbody_0_fol00sf7x1(NI64 sizeX60Qb_2);
static inline NI64* getQ_8_Ii9b88kX60Qbody_0_fol00sf7x1(seq_0_Iotb7mc_alg6wab0a* sX60Qb_8, NI64 iX60Qb_107);
static inline void putQ_8_Ijgx1q61X60Qbody_0_fol00sf7x1(seq_0_Iotb7mc_alg6wab0a* sX60Qb_9, NI64 iX60Qb_108, NI64 elemX60Qb_2);
static inline seq_0_Iotb7mc_alg6wab0a newSeqUninit_0_I7whkjh1X60Qbody_0_fol00sf7x1(NI64 sizeX60Qb_4);
N_NOINLINE void firstPlaces_0_I4ogt9_fol00sf7x1(BinaryOp_0_opsouyxpu op_32, NI8* x_114, seq_0_Iotb7mc_alg6wab0a lanes_15, NI64 n_22, NI64 step_13, NI64* z_43);
N_NOINLINE void firstPlaces_0_Ij1rjww1_fol00sf7x1(BinaryOp_0_opsouyxpu op_34, NI16* x_116, seq_0_Iotb7mc_alg6wab0a lanes_16, NI64 n_24, NI64 step_14, NI64* z_44);
N_NOINLINE void firstPlaces_0_I0f11jp1_fol00sf7x1(BinaryOp_0_opsouyxpu op_36, NI32* x_118, seq_0_Iotb7mc_alg6wab0a lanes_17, NI64 n_26, NI64 step_15, NI64* z_45);
N_NOINLINE void firstPlaces_0_Iqxg6pw1_fol00sf7x1(BinaryOp_0_opsouyxpu op_38, NI64* x_120, seq_0_Iotb7mc_alg6wab0a lanes_18, NI64 n_28, NI64 step_16, NI64* z_46);
N_NOINLINE void firstPlaces_0_I1ydjx7_fol00sf7x1(BinaryOp_0_opsouyxpu op_40, NU8* x_122, seq_0_Iotb7mc_alg6wab0a lanes_19, NI64 n_30, NI64 step_17, NI64* z_47);
N_NOINLINE void firstPlaces_0_I6qlfvl1_fol00sf7x1(BinaryOp_0_opsouyxpu op_42, NU16* x_124, seq_0_Iotb7mc_alg6wab0a lanes_20, NI64 n_32, NI64 step_18, NI64* z_48);
N_NOINLINE void firstPlaces_0_Ijxlmym1_fol00sf7x1(BinaryOp_0_opsouyxpu op_44, NU32* x_126, seq_0_Iotb7mc_alg6wab0a lanes_21, NI64 n_34, NI64 step_19, NI64* z_49);
N_NOINLINE void firstPlaces_0_Ig8exin1_fol00sf7x1(BinaryOp_0_opsouyxpu op_46, NU64* x_128, seq_0_Iotb7mc_alg6wab0a lanes_22, NI64 n_36, NI64 step_20, NI64* z_50);
N_NOINLINE void firstPlaces_0_I3wfllb1_fol00sf7x1(BinaryOp_0_opsouyxpu op_48, NF32* x_130, seq_0_Iotb7mc_alg6wab0a lanes_23, NI64 n_38, NI64 step_21, NI64* z_51);
N_NOINLINE void firstPlaces_0_I3jc90i1_fol00sf7x1(BinaryOp_0_opsouyxpu op_50, NF64* x_132, seq_0_Iotb7mc_alg6wab0a lanes_24, NI64 n_40, NI64 step_22, NI64* z_52);
ErrorCode_0_sysvq0asl summed_0_Ieyaqwb_fol00sf7x1(Walk_0_bufycwoyy1* w_39, Gather_0_fol00sf7x1* g_12, Numbers_0_Id2xy7l_ariqv3zzs* x_136, Numbers_0_Id2xy7l_ariqv3zzs* z_55, NF32 none_10);
ErrorCode_0_sysvq0asl pairSummed_0_I6lil311_fol00sf7x1(Walk_0_bufycwoyy1* w_43, Gather_0_fol00sf7x1* g_14, Numbers_0_I7tianu1_ariqv3zzs* x_140, Numbers_0_I7tianu1_ariqv3zzs* z_59, NF64 none_12);
ErrorCode_0_sysvq0asl summed_0_Ijx5mrr_fol00sf7x1(Walk_0_bufycwoyy1* w_45, Gather_0_fol00sf7x1* g_16, Numbers_0_I7tianu1_ariqv3zzs* x_142, Numbers_0_I7tianu1_ariqv3zzs* z_61, NF64 none_14);
ErrorCode_0_sysvq0asl largest_0_I259k5v_fol00sf7x1(ReduceOp_0_opsouyxpu op_54, Walk_0_bufycwoyy1* w_47, Numbers_0_I7tianu1_ariqv3zzs* x_144, Numbers_0_I7tianu1_ariqv3zzs* z_63);
ErrorCode_0_sysvq0asl largest_0_I76h2j41_fol00sf7x1(ReduceOp_0_opsouyxpu op_56, Walk_0_bufycwoyy1* w_49, Numbers_0_I3p523h_ariqv3zzs* x_146, Numbers_0_I3p523h_ariqv3zzs* z_65);
ErrorCode_0_sysvq0asl largest_0_Ibxliwm1_fol00sf7x1(ReduceOp_0_opsouyxpu op_58, Walk_0_bufycwoyy1* w_51, Numbers_0_Iwwxxzg1_ariqv3zzs* x_148, Numbers_0_Iwwxxzg1_ariqv3zzs* z_67);
ErrorCode_0_sysvq0asl largest_0_Iidwf101_fol00sf7x1(ReduceOp_0_opsouyxpu op_60, Walk_0_bufycwoyy1* w_53, Numbers_0_Ialug1c1_ariqv3zzs* x_150, Numbers_0_Ialug1c1_ariqv3zzs* z_69);
ErrorCode_0_sysvq0asl largest_0_Ixnagwn1_fol00sf7x1(ReduceOp_0_opsouyxpu op_62, Walk_0_bufycwoyy1* w_55, Numbers_0_Iupjo531_ariqv3zzs* x_152, Numbers_0_Iupjo531_ariqv3zzs* z_71);
ErrorCode_0_sysvq0asl largest_0_I44rkof1_fol00sf7x1(ReduceOp_0_opsouyxpu op_64, Walk_0_bufycwoyy1* w_57, Numbers_0_Il34eg8_ariqv3zzs* x_154, Numbers_0_Il34eg8_ariqv3zzs* z_73);
ErrorCode_0_sysvq0asl largest_0_Iufw28h_fol00sf7x1(ReduceOp_0_opsouyxpu op_66, Walk_0_bufycwoyy1* w_59, Numbers_0_Ipwo682_ariqv3zzs* x_156, Numbers_0_Ipwo682_ariqv3zzs* z_75);
ErrorCode_0_sysvq0asl largest_0_Iekyvjy1_fol00sf7x1(ReduceOp_0_opsouyxpu op_68, Walk_0_bufycwoyy1* w_61, Numbers_0_Iyonsx01_ariqv3zzs* x_158, Numbers_0_Iyonsx01_ariqv3zzs* z_77);
ErrorCode_0_sysvq0asl largest_0_Invbcfh1_fol00sf7x1(ReduceOp_0_opsouyxpu op_70, Walk_0_bufycwoyy1* w_63, Numbers_0_Ikiqn6s1_ariqv3zzs* x_160, Numbers_0_Ikiqn6s1_ariqv3zzs* z_79);
static inline NI64* getQ_11_I07krrj1X60Qbody_0_fol00sf7x1(openArray_0_Ij9i6zj_alg6wab0a xX60Qb_162, NI64 idxX60Qb_1);
NI8 laneLargest_0_Ih7wjin1_fol00sf7x1(BinaryOp_0_opsouyxpu op_72, NI8 first_11, NI8* x_163, NI64 i_132, NI64 n_44);
NI16 laneLargest_0_Ixi3z2n1_fol00sf7x1(BinaryOp_0_opsouyxpu op_73, NI16 first_12, NI16* x_164, NI64 i_133, NI64 n_45);
NI32 laneLargest_0_Izgdnj9_fol00sf7x1(BinaryOp_0_opsouyxpu op_74, NI32 first_13, NI32* x_165, NI64 i_134, NI64 n_46);
NI64 laneLargest_0_I4izvzj_fol00sf7x1(BinaryOp_0_opsouyxpu op_75, NI64 first_14, NI64* x_166, NI64 i_135, NI64 n_47);
NU8 laneLargest_0_Iphrvzo1_fol00sf7x1(BinaryOp_0_opsouyxpu op_76, NU8 first_15, NU8* x_167, NI64 i_136, NI64 n_48);
NU16 laneLargest_0_Ia70hq3_fol00sf7x1(BinaryOp_0_opsouyxpu op_77, NU16 first_16, NU16* x_168, NI64 i_137, NI64 n_49);
NU32 laneLargest_0_Ilr7t691_fol00sf7x1(BinaryOp_0_opsouyxpu op_78, NU32 first_17, NU32* x_169, NI64 i_138, NI64 n_50);
NU64 laneLargest_0_Igr7rlr1_fol00sf7x1(BinaryOp_0_opsouyxpu op_79, NU64 first_18, NU64* x_170, NI64 i_139, NI64 n_51);
NF32 laneLargest_0_Ip1tmt81_fol00sf7x1(BinaryOp_0_opsouyxpu op_80, NF32 first_19, NF32* x_171, NI64 i_140, NI64 n_52);
NF64 laneLargest_0_Iahzyqe1_fol00sf7x1(BinaryOp_0_opsouyxpu op_81, NF64 first_20, NF64* x_172, NI64 i_141, NI64 n_53);
N_NOINLINE void pairsSummed_0_I9izzmt1_fol00sf7x1(Walk_0_bufycwoyy1* w_65, Gather_0_fol00sf7x1* g_18, NF32* x_173, NF32* z_81, seq_0_I98s1ya_fol00sf7x1* wide_12, NF32 none_16);
N_NOINLINE void rowsSummed_0_Ic8buzt1_fol00sf7x1(Walk_0_bufycwoyy1* w_66, Gather_0_fol00sf7x1* g_19, NF32* x_175, NF32* z_83, seq_0_I98s1ya_fol00sf7x1* wide_13, NF32 none_18);
N_NOINLINE void rowsLargest_0_I7akrue1_fol00sf7x1(BinaryOp_0_opsouyxpu op_82, Walk_0_bufycwoyy1* w_67, NF32* x_176, NF32* z_84);
N_NOINLINE void pairsSummed_0_Igqwoky_fol00sf7x1(Walk_0_bufycwoyy1* w_68, Gather_0_fol00sf7x1* g_20, NF64* x_177, NF64* z_85, seq_0_Izimvvd1_ans73xenm* wide_14, NF64 none_20);
N_NOINLINE void rowsSummed_0_Itds8c7_fol00sf7x1(Walk_0_bufycwoyy1* w_69, Gather_0_fol00sf7x1* g_21, NF64* x_179, NF64* z_87, seq_0_Izimvvd1_ans73xenm* wide_15, NF64 none_22);
N_NOINLINE void rowsLargest_0_Ih6n30l_fol00sf7x1(BinaryOp_0_opsouyxpu op_83, Walk_0_bufycwoyy1* w_70, NF64* x_180, NF64* z_88);
N_NOINLINE void rowsLargest_0_Iakw9xi_fol00sf7x1(BinaryOp_0_opsouyxpu op_84, Walk_0_bufycwoyy1* w_71, NI8* x_181, NI8* z_89);
N_NOINLINE void rowsLargest_0_Ihqfluw1_fol00sf7x1(BinaryOp_0_opsouyxpu op_85, Walk_0_bufycwoyy1* w_72, NI16* x_182, NI16* z_90);
N_NOINLINE void rowsLargest_0_Iaa3ys61_fol00sf7x1(BinaryOp_0_opsouyxpu op_86, Walk_0_bufycwoyy1* w_73, NI32* x_183, NI32* z_91);
N_NOINLINE void rowsLargest_0_Ir72sna1_fol00sf7x1(BinaryOp_0_opsouyxpu op_87, Walk_0_bufycwoyy1* w_74, NI64* x_184, NI64* z_92);
N_NOINLINE void rowsLargest_0_Ibf22sd_fol00sf7x1(BinaryOp_0_opsouyxpu op_88, Walk_0_bufycwoyy1* w_75, NU8* x_185, NU8* z_93);
N_NOINLINE void rowsLargest_0_Ilhfcc11_fol00sf7x1(BinaryOp_0_opsouyxpu op_89, Walk_0_bufycwoyy1* w_76, NU16* x_186, NU16* z_94);
N_NOINLINE void rowsLargest_0_Ipngtfk_fol00sf7x1(BinaryOp_0_opsouyxpu op_90, Walk_0_bufycwoyy1* w_77, NU32* x_187, NU32* z_95);
N_NOINLINE void rowsLargest_0_Ixwd807_fol00sf7x1(BinaryOp_0_opsouyxpu op_91, Walk_0_bufycwoyy1* w_78, NU64* x_188, NU64* z_96);
static inline NI64 memSizeInBytes_0_I89xihr_fol00sf7x1(NI64 size_12);
static inline NF32* rowToWrite_0_I2cve961_fol00sf7x1(seq_0_I98s1ya_fol00sf7x1* s_23);
void pairwiseComplexSum_0_I3h3n6s1_fol00sf7x1(NF32* a_11, NI64 at_262, NI64 step_27, NI64 n_122, NF32 none_24, NF32* re_19, NF32* im_19);
void rowAdded_0_Ix3p96p1_fol00sf7x1(NF32* z_97, NI64 j_139, NI64 sj_106, NF32* x_189, NI64 i_207, NI64 si_140, NI64 n_123);
NF32 pairwiseSum_0_Iq0zft2_fol00sf7x1(NF32* a_12, NI64 at_263, NI64 step_28, NI64 n_124, NF32 none_25);
void pairwiseComplexSum_0_I1wli0h1_fol00sf7x1(NF64* a_14, NI64 at_265, NI64 step_30, NI64 n_126, NF64 none_26, NF64* re_20, NF64* im_20);
void rowAdded_0_Izeeuvi1_fol00sf7x1(NF64* z_98, NI64 j_140, NI64 sj_107, NF64* x_190, NI64 i_209, NI64 si_141, NI64 n_127);
NF64 pairwiseSum_0_Imglfni_fol00sf7x1(NF64* a_15, NI64 at_266, NI64 step_31, NI64 n_128, NF64 none_27);
static inline NF32 pairwiseBlock_0_I664dm9_fol00sf7x1(NF32* a_17, NI64 at_268, NI64 step_33, NI64 n_130);
static inline NF64 pairwiseBlock_0_Ivvzbyq_fol00sf7x1(NF64* a_18, NI64 at_269, NI64 step_34, NI64 n_131);
extern void dealloc_1_sysvq0asl(void* p_28);
static inline void seqFenceExit_0_sysvq0asl(NB8 fenced_0);
extern seq_0_Iotb7mc_alg6wab0a eQdup_1_Is27omc_alg6wab0a(seq_0_Iotb7mc_alg6wab0a a_11);
extern N_NOINLINE void __attribute__((noreturn)) panic_0_sysvq0asl(string_0_sysvq0asl s_81);
extern LongString_0_sysvq0asl const strlit_0_I12772532834582577562_ans73xenm;
extern LongString_0_sysvq0asl const strlit_0_I7548690297617547839_ans73xenm;
extern LongString_0_sysvq0asl const strlit_0_I254376287442003950_bufycwoyy1;
extern LongString_0_sysvq0asl const strlit_0_I5800680306735620323_bufycwoyy1;
static inline NI64* getQ_8_Ii9b88k_ans73xenm(seq_0_Iotb7mc_alg6wab0a* s_9, NI64 i_5);
static inline void putQ_8_Ijgx1q61_bufycwoyy1(seq_0_Iotb7mc_alg6wab0a* s_11, NI64 i_6, NI64 elem_2);
static inline void add_0_I8fahwb_ask5c81m5(seq_0_Iotb7mc_alg6wab0a* s_18, NI64 elem_1);
static inline NI64 len_3_I12oavy1_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_15);
static inline NI64 nimCheckDiv(NI64 d_0);
extern seq_0_Iotb7mc_alg6wab0a atQ_0_Iq62prd_ans73xenm(X60Qt_0_IAarrayAiS64ZS1_ans73xenm a_18);
extern void eQdestroy_1_Iez2nr5_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_7);
static inline openArray_0_Ij9i6zj_alg6wab0a toOpenArray_1_I0f1kd4_ans73xenm(seq_0_Iotb7mc_alg6wab0a* s_13);
static inline NI64 len_6_I1j98r6_ans73xenm(openArray_0_Ij9i6zj_alg6wab0a a_25);
static inline NF32* rowOf_0_Ie8l312_ariqv3zzs(Numbers_0_Id2xy7l_ariqv3zzs* x_95);
static inline NF32* rowToWrite_0_Iav7ru5_ariqv3zzs(Numbers_0_Id2xy7l_ariqv3zzs* x_96);
static inline NI64 len_0_Iowabi61_ariqv3zzs(Numbers_0_Id2xy7l_ariqv3zzs* x_97);
extern ErrorCode_0_sysvq0asl checkWalk_0_bufycwoyy1(Walk_0_bufycwoyy1* w_3, NI64 xlen_0, NI64 ylen_0, NI64 zlen_0);
extern NB8 nextRun_0_bufycwoyy1(Walk_0_bufycwoyy1* w_0);
static inline NF32 plain_2_plaeghy0s(BinaryOp_0_opsouyxpu op_2, NF32 a_2, NF32 b_2);
static inline NF64* rowOf_0_I4v07vq_ariqv3zzs(Numbers_0_I7tianu1_ariqv3zzs* x_98);
static inline NF64* rowToWrite_0_I9thl401_ariqv3zzs(Numbers_0_I7tianu1_ariqv3zzs* x_99);
static inline NI64 len_0_Ih1a9gj1_ariqv3zzs(Numbers_0_I7tianu1_ariqv3zzs* x_100);
static inline NF64 plain_1_plaeghy0s(BinaryOp_0_opsouyxpu op_1, NF64 a_1, NF64 b_1);
static inline NI64 min_3_sysvq0asl(NI64 x_230, NI64 y_183);
static inline NI8* rowOf_0_Ilbemjb_ariqv3zzs(Numbers_0_I3p523h_ariqv3zzs* x_101);
static inline NI8* rowToWrite_0_Ihoqwip_ariqv3zzs(Numbers_0_I3p523h_ariqv3zzs* x_102);
static inline NI64 len_0_Irgv38l1_ariqv3zzs(Numbers_0_I3p523h_ariqv3zzs* x_103);
static inline NI64 plusQpercentQ_3_sysvq0asl(NI64 x_137, NI64 y_94);
static inline NI64 starQpercentQ_3_sysvq0asl(NI64 x_145, NI64 y_102);
static inline NI16* rowOf_0_I342s3j_ariqv3zzs(Numbers_0_Iwwxxzg1_ariqv3zzs* x_104);
static inline NI16* rowToWrite_0_Iazl6ii_ariqv3zzs(Numbers_0_Iwwxxzg1_ariqv3zzs* x_105);
static inline NI64 len_0_Izhjagx_ariqv3zzs(Numbers_0_Iwwxxzg1_ariqv3zzs* x_106);
static inline NI32* rowOf_0_Ic4kp3p_ariqv3zzs(Numbers_0_Ialug1c1_ariqv3zzs* x_107);
static inline NI32* rowToWrite_0_Ihvylob1_ariqv3zzs(Numbers_0_Ialug1c1_ariqv3zzs* x_108);
static inline NI64 len_0_Icz75x61_ariqv3zzs(Numbers_0_Ialug1c1_ariqv3zzs* x_109);
static inline NI64* rowOf_0_Iy6m9nj1_ariqv3zzs(Numbers_0_Iupjo531_ariqv3zzs* x_110);
static inline NI64* rowToWrite_0_Ifb1cmu_ariqv3zzs(Numbers_0_Iupjo531_ariqv3zzs* x_111);
static inline NI64 len_0_Iiqbavh1_ariqv3zzs(Numbers_0_Iupjo531_ariqv3zzs* x_112);
static inline NU8* rowOf_0_Id7dtt11_ariqv3zzs(Numbers_0_Il34eg8_ariqv3zzs* x_113);
static inline NU8* rowToWrite_0_Isrcaug_ariqv3zzs(Numbers_0_Il34eg8_ariqv3zzs* x_114);
static inline NI64 len_0_Iqyahq71_ariqv3zzs(Numbers_0_Il34eg8_ariqv3zzs* x_115);
static inline NU16* rowOf_0_I7qn175_ariqv3zzs(Numbers_0_Ipwo682_ariqv3zzs* x_116);
static inline NU16* rowToWrite_0_I1fflnj1_ariqv3zzs(Numbers_0_Ipwo682_ariqv3zzs* x_117);
static inline NI64 len_0_Ilkkevw_ariqv3zzs(Numbers_0_Ipwo682_ariqv3zzs* x_118);
static inline NU32* rowOf_0_Iyo46di1_ariqv3zzs(Numbers_0_Iyonsx01_ariqv3zzs* x_119);
static inline NU32* rowToWrite_0_Ii4lg0s_ariqv3zzs(Numbers_0_Iyonsx01_ariqv3zzs* x_120);
static inline NI64 len_0_Itfo6sc1_ariqv3zzs(Numbers_0_Iyonsx01_ariqv3zzs* x_121);
static inline NU64* rowOf_0_I7rcdni_ariqv3zzs(Numbers_0_Ikiqn6s1_ariqv3zzs* x_122);
static inline NU64* rowToWrite_0_Iev0opv1_ariqv3zzs(Numbers_0_Ikiqn6s1_ariqv3zzs* x_123);
static inline NI64 len_0_Ijeewhb1_ariqv3zzs(Numbers_0_Ikiqn6s1_ariqv3zzs* x_124);
static inline NF64 productRe_0_coml2yl7h1(NF64 ar_0, NF64 ai_0, NF64 br_0, NF64 bi_0, NB8 narrow_2);
static inline NF64 productIm_0_coml2yl7h1(NF64 ar_1, NF64 ai_1, NF64 br_1, NF64 bi_1, NB8 narrow_3);
static inline NF32 single_1_sincritmb(NF64 x_1);
static inline NF64 plus_0_coml2yl7h1(NF64 a_0, NF64 b_0, NB8 narrow_1);
extern LongString_0_sysvq0asl const strlit_0_I18379272799612419387_alg6wab0a;
extern void* alloc_1_sysvq0asl(NI64 size_32);
extern LongString_0_sysvq0asl const strlit_0_I17883998204239970631_alg6wab0a;
extern X60Qt_0_IAiS64ZSEAnimcallZAfalseZAR17_sysvq0asl oomHandler_0_sysvq0asl;
static inline void zeroMem_0_sysvq0asl(void* dest_10, NI64 size_9);
extern __thread X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* exc_0_sysvq0asl;
extern DKind_0_dtyez3dct1 kind_0_dtyez3dct1(DType_0_dtyez3dct1 d_1);
static inline NI64 memSizeInBytes_0_Iqj0wsf_alg6wab0a(NI64 size_6);
static inline NI8 plain_3_plaeghy0s(BinaryOp_0_opsouyxpu op_3, NI8 a_3, NI8 b_3);
static inline NI16 plain_4_plaeghy0s(BinaryOp_0_opsouyxpu op_4, NI16 a_4, NI16 b_4);
static inline NI32 plain_5_plaeghy0s(BinaryOp_0_opsouyxpu op_5, NI32 a_5, NI32 b_5);
static inline NI64 plain_6_plaeghy0s(BinaryOp_0_opsouyxpu op_6, NI64 a_6, NI64 b_6);
static inline NU8 plain_7_plaeghy0s(BinaryOp_0_opsouyxpu op_7, NU8 a_7, NU8 b_7);
static inline NU16 plain_8_plaeghy0s(BinaryOp_0_opsouyxpu op_8, NU16 a_8, NU16 b_8);
static inline NU32 plain_9_plaeghy0s(BinaryOp_0_opsouyxpu op_9, NU32 a_9, NU32 b_9);
static inline NU64 plain_10_plaeghy0s(BinaryOp_0_opsouyxpu op_10, NU64 a_10, NU64 b_10);
extern void takeInnermost_0_bufycwoyy1(Walk_0_bufycwoyy1* w_1, NI64* rows_0, NI64* stepI_0, NI64* stepJ_0);
static inline NF64* rowToWrite_0_I89wz3t_cpuy20tdr1(seq_0_Izimvvd1_ans73xenm* s_30);
extern NI64 allocatedSize_0_sysvq0asl(void* p_29);
static inline NI64 recalcCap_0_sysvq0asl(NI64 oldCap_0, NI64 addedElements_0);
extern void* realloc_1_sysvq0asl(void* p_27, NI64 size_34);
extern LongString_0_sysvq0asl const strlit_0_I6183454302388661071_sysvq0asl;
static inline NF64 toSingle_0_sincritmb(NF64 x_0);
static inline NI8 plus_0_wraio4z7v1(NI8 a_0, NI8 b_0);
static inline NI8 minus_0_wraio4z7v1(NI8 a_1, NI8 b_1);
static inline NI8 times_0_wraio4z7v1(NI8 a_2, NI8 b_2);
static inline NI16 plus_1_wraio4z7v1(NI16 a_3, NI16 b_3);
static inline NI16 minus_1_wraio4z7v1(NI16 a_4, NI16 b_4);
static inline NI16 times_1_wraio4z7v1(NI16 a_5, NI16 b_5);
static inline NI32 plus_2_wraio4z7v1(NI32 a_6, NI32 b_6);
static inline NI32 minus_2_wraio4z7v1(NI32 a_7, NI32 b_7);
static inline NI32 times_2_wraio4z7v1(NI32 a_8, NI32 b_8);
static inline NI64 plus_3_wraio4z7v1(NI64 a_9, NI64 b_9);
static inline NI64 minus_3_wraio4z7v1(NI64 a_10, NI64 b_10);
static inline NI64 times_3_wraio4z7v1(NI64 a_11, NI64 b_11);
static inline NU8 plus_4_wraio4z7v1(NU8 a_12, NU8 b_12);
static inline NU8 minus_4_wraio4z7v1(NU8 a_13, NU8 b_13);
static inline NU8 times_4_wraio4z7v1(NU8 a_14, NU8 b_14);
static inline NU16 plus_5_wraio4z7v1(NU16 a_15, NU16 b_15);
static inline NU16 minus_5_wraio4z7v1(NU16 a_16, NU16 b_16);
static inline NU16 times_5_wraio4z7v1(NU16 a_17, NU16 b_17);
static inline NU32 plus_6_wraio4z7v1(NU32 a_18, NU32 b_18);
static inline NU32 minus_6_wraio4z7v1(NU32 a_19, NU32 b_19);
static inline NU32 times_6_wraio4z7v1(NU32 a_20, NU32 b_20);
static inline NU64 plus_7_wraio4z7v1(NU64 a_21, NU64 b_21);
static inline NU64 minus_7_wraio4z7v1(NU64 a_22, NU64 b_22);
static inline NU64 times_7_wraio4z7v1(NU64 a_23, NU64 b_23);
static inline NI8 plusQpercentQ_0_sysvq0asl(NI8 x_134, NI8 y_91);
static inline NI8 minusQpercentQ_0_sysvq0asl(NI8 x_138, NI8 y_95);
static inline NI8 starQpercentQ_0_sysvq0asl(NI8 x_142, NI8 y_99);
static inline NI16 plusQpercentQ_1_sysvq0asl(NI16 x_135, NI16 y_92);
static inline NI16 minusQpercentQ_1_sysvq0asl(NI16 x_139, NI16 y_96);
static inline NI16 starQpercentQ_1_sysvq0asl(NI16 x_143, NI16 y_100);
static inline NI32 plusQpercentQ_2_sysvq0asl(NI32 x_136, NI32 y_93);
static inline NI32 minusQpercentQ_2_sysvq0asl(NI32 x_140, NI32 y_97);
static inline NI32 starQpercentQ_2_sysvq0asl(NI32 x_144, NI32 y_101);
static inline NI64 minusQpercentQ_3_sysvq0asl(NI64 x_141, NI64 y_98);
void foldPlan_0_fol00sf7x1(Walk_0_bufycwoyy1* w_0, X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_0, seq_0_Iflf8jf1_con0ljxz8 reduced_0, NB8 gather_0, Gather_0_fol00sf7x1* g_0, seq_0_Iotb7mc_alg6wab0a* os_0){
  NI64 n_4;
  {
    {
      n_4 = (*a_0).d_00.shape_0.len_0;
      returnLabelX60Qh_3: ;}}
  seq_0_Iotb7mc_alg6wab0a X60Qx_0 = newSeq_1_Ifq0odo1X60Qbody_0_fol00sf7x1(n_4);
  {
    seq_0_Iotb7mc_alg6wab0a sX60Qh_4 = (*os_0);
    {
      if  ((!(sX60Qh_4.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_5 = IL64(0);
          XC2QXB4QlxX60Qh_6: ;
          NB8 fencedX60Qh_7;
          {
            {
              fencedX60Qh_7 = NIM_FALSE;
              returnLabelX60Qh_10: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_4.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_7);}}
      ;
      returnLabelX60Qh_8: ;}}
  (*os_0) = X60Qx_0;
  {
    {
      (*(&X60Qx_0)).len_0 = IL64(0);
      (*(&X60Qx_0)).data_0 = NIM_NIL;
      returnLabelX60Qh_12: ;}}
  seq_0_Iotb7mc_alg6wab0a strides_0 = eQdup_1_Is27omc_alg6wab0a((*a_0).d_00.strides_0);
  NI64 k_0 = IL64(0);
  if  (k_0 < n_4) {
    while  (NIM_TRUE) {
      {
        NI64* X60Qx_1;
        {
          seq_0_Iotb7mc_alg6wab0a* sX60Qh_13 = (&(*a_0).d_00.shape_0);
          {
            if  ((!(k_0 < (*sX60Qh_13).len_0))) {
              panic_0_sysvq0asl((string_0_sysvq0asl){
                .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
              );}
            ;
            if  ((!(IL64(0) <= k_0))) {
              panic_0_sysvq0asl((string_0_sysvq0asl){
                .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
              );}
            ;
            {
              {
                X60Qx_1 = (&(*(&(*sX60Qh_13))).data_0[k_0]);
                returnLabelX60Qh_20: ;}}
            returnLabelX60Qh_16: ;}}
        if  ((*X60Qx_1) == IL64(1)) {
          {
            {
              {
                if  ((!(k_0 < (*(&strides_0)).len_0))) {
                  panic_0_sysvq0asl((string_0_sysvq0asl){
                    .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I254376287442003950_bufycwoyy1)}
                  );}
                ;
                if  ((!(IL64(0) <= k_0))) {
                  panic_0_sysvq0asl((string_0_sysvq0asl){
                    .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I5800680306735620323_bufycwoyy1)}
                  );}
                ;
                {
                  {
                    (*(&strides_0)).data_0[k_0] = IL64(0);
                    returnLabelX60Qh_28: ;}}
                returnLabelX60Qh_24: ;}}}}
        ;
        k_0 = ((NI64)(k_0 + IL64(1)));}
      if (!(k_0 < n_4)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  seq_0_Iotb7mc_alg6wab0a order_0 = newSeq_1_Ifq0odo1X60Qbody_0_fol00sf7x1(n_4);
  k_0 = IL64(0);
  if  (k_0 < n_4) {
    while  (NIM_TRUE) {
      {
        {
          NI64 elemX60Qh_31 = ((NI64)(((NI64)(n_4 - IL64(1))) - k_0));
          {
            if  ((!(k_0 < (*(&order_0)).len_0))) {
              panic_0_sysvq0asl((string_0_sysvq0asl){
                .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I254376287442003950_bufycwoyy1)}
              );}
            ;
            if  ((!(IL64(0) <= k_0))) {
              panic_0_sysvq0asl((string_0_sysvq0asl){
                .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I5800680306735620323_bufycwoyy1)}
              );}
            ;
            {
              {
                (*(&order_0)).data_0[k_0] = elemX60Qh_31;
                returnLabelX60Qh_36: ;}}
            returnLabelX60Qh_32: ;}}
        k_0 = ((NI64)(k_0 + IL64(1)));}
      if (!(k_0 < n_4)) break;}}
  ;
  XC2QXB4Qlx_3: ;
  NI64 outer_0 = IL64(1);
  if  (outer_0 < n_4) {
    while  (NIM_TRUE) {
      {
        NI64* X60Qx_2;
        {
          {
            if  ((!(outer_0 < (*(&order_0)).len_0))) {
              panic_0_sysvq0asl((string_0_sysvq0asl){
                .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
              );}
            ;
            if  ((!(IL64(0) <= outer_0))) {
              panic_0_sysvq0asl((string_0_sysvq0asl){
                .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
              );}
            ;
            {
              {
                X60Qx_2 = (&(*(&(*(&order_0)))).data_0[outer_0]);
                returnLabelX60Qh_44: ;}}
            returnLabelX60Qh_40: ;}}
        NI64 axis_0 = (*X60Qx_2);
        NI64* X60Qx_3;
        {
          {
            if  ((!(axis_0 < (*(&strides_0)).len_0))) {
              panic_0_sysvq0asl((string_0_sysvq0asl){
                .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
              );}
            ;
            if  ((!(IL64(0) <= axis_0))) {
              panic_0_sysvq0asl((string_0_sysvq0asl){
                .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
              );}
            ;
            {
              {
                X60Qx_3 = (&(*(&(*(&strides_0)))).data_0[axis_0]);
                returnLabelX60Qh_52: ;}}
            returnLabelX60Qh_48: ;}}
        NI64 mine_0;
        {
          {
            if  ((*X60Qx_3) < IL64(0)) {
              {
                mine_0 = ((NI64)- (*X60Qx_3));}}
            else {
              {
                mine_0 = (*X60Qx_3);}}
            ;
            returnLabelX60Qh_56: ;}}
        NI64 place_0 = outer_0;
        NI64 inner_0 = ((NI64)(outer_0 - IL64(1)));
        if  (IL64(0) <= inner_0) {
          while  (NIM_TRUE) {
            {
              NI64* X60Qx_4;
              {
                {
                  if  ((!(inner_0 < (*(&order_0)).len_0))) {
                    panic_0_sysvq0asl((string_0_sysvq0asl){
                      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
                    );}
                  ;
                  if  ((!(IL64(0) <= inner_0))) {
                    panic_0_sysvq0asl((string_0_sysvq0asl){
                      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
                    );}
                  ;
                  {
                    {
                      X60Qx_4 = (&(*(&(*(&order_0)))).data_0[inner_0]);
                      returnLabelX60Qh_64: ;}}
                  returnLabelX60Qh_60: ;}}
              NI64* X60Qx_5;
              {
                NI64 iX60Qh_66 = (*X60Qx_4);
                {
                  if  ((!(iX60Qh_66 < (*(&strides_0)).len_0))) {
                    panic_0_sysvq0asl((string_0_sysvq0asl){
                      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
                    );}
                  ;
                  if  ((!(IL64(0) <= iX60Qh_66))) {
                    panic_0_sysvq0asl((string_0_sysvq0asl){
                      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
                    );}
                  ;
                  {
                    {
                      X60Qx_5 = (&(*(&(*(&strides_0)))).data_0[iX60Qh_66]);
                      returnLabelX60Qh_72: ;}}
                  returnLabelX60Qh_68: ;}}
              NI64 theirs_0;
              {
                {
                  if  ((*X60Qx_5) < IL64(0)) {
                    {
                      theirs_0 = ((NI64)- (*X60Qx_5));}}
                  else {
                    {
                      theirs_0 = (*X60Qx_5);}}
                  ;
                  returnLabelX60Qh_76: ;}}
              if  (mine_0 == IL64(0)) {
                goto XC2QXB4Qce_10;}
              ;
              XC2QXB4Qcz_11: ;
              if  (theirs_0 == IL64(0)) {
                goto XC2QXB4Qce_10;}
              ;
              XC2QXB4Qct_9: ;
              {
                if  (theirs_0 <= mine_0) {
                  {
                    goto XC2QXB4Qlx_7;}}
                ;
                place_0 = inner_0;}
              XC2QXB4Qce_10: ;
              inner_0 = ((NI64)(inner_0 - IL64(1)));}
            if (!(IL64(0) <= inner_0)) break;}}
        ;
        XC2QXB4Qlx_7: ;
        NI64 m_0 = outer_0;
        if  (place_0 < m_0) {
          while  (NIM_TRUE) {
            {
              NI64* X60Qx_6;
              {
                NI64 iX60Qh_78 = ((NI64)(m_0 - IL64(1)));
                {
                  if  ((!(iX60Qh_78 < (*(&order_0)).len_0))) {
                    panic_0_sysvq0asl((string_0_sysvq0asl){
                      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
                    );}
                  ;
                  if  ((!(IL64(0) <= iX60Qh_78))) {
                    panic_0_sysvq0asl((string_0_sysvq0asl){
                      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
                    );}
                  ;
                  {
                    {
                      X60Qx_6 = (&(*(&(*(&order_0)))).data_0[iX60Qh_78]);
                      returnLabelX60Qh_84: ;}}
                  returnLabelX60Qh_80: ;}}
              {
                NI64 elemX60Qh_87 = (*X60Qx_6);
                {
                  if  ((!(m_0 < (*(&order_0)).len_0))) {
                    panic_0_sysvq0asl((string_0_sysvq0asl){
                      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I254376287442003950_bufycwoyy1)}
                    );}
                  ;
                  if  ((!(IL64(0) <= m_0))) {
                    panic_0_sysvq0asl((string_0_sysvq0asl){
                      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I5800680306735620323_bufycwoyy1)}
                    );}
                  ;
                  {
                    {
                      (*(&order_0)).data_0[m_0] = elemX60Qh_87;
                      returnLabelX60Qh_92: ;}}
                  returnLabelX60Qh_88: ;}}
              m_0 = ((NI64)(m_0 - IL64(1)));}
            if (!(place_0 < m_0)) break;}}
        ;
        XC2QXB4Qlx_12: ;
        {
          {
            if  ((!(place_0 < (*(&order_0)).len_0))) {
              panic_0_sysvq0asl((string_0_sysvq0asl){
                .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I254376287442003950_bufycwoyy1)}
              );}
            ;
            if  ((!(IL64(0) <= place_0))) {
              panic_0_sysvq0asl((string_0_sysvq0asl){
                .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I5800680306735620323_bufycwoyy1)}
              );}
            ;
            {
              {
                (*(&order_0)).data_0[place_0] = axis_0;
                returnLabelX60Qh_100: ;}}
            returnLabelX60Qh_96: ;}}
        outer_0 = ((NI64)(outer_0 + IL64(1)));}
      if (!(outer_0 < n_4)) break;}}
  ;
  XC2QXB4Qlx_5: ;
  NI64 step_2 = IL64(1);
  k_0 = IL64(0);
  if  (k_0 < n_4) {
    while  (NIM_TRUE) {
      {
        NI64* X60Qx_7;
        {
          {
            if  ((!(k_0 < (*(&order_0)).len_0))) {
              panic_0_sysvq0asl((string_0_sysvq0asl){
                .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
              );}
            ;
            if  ((!(IL64(0) <= k_0))) {
              panic_0_sysvq0asl((string_0_sysvq0asl){
                .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
              );}
            ;
            {
              {
                X60Qx_7 = (&(*(&(*(&order_0)))).data_0[k_0]);
                returnLabelX60Qh_108: ;}}
            returnLabelX60Qh_104: ;}}
        NI64 axis_1 = (*X60Qx_7);
        {
          NB8* X60Qx_9;
          {
            {
              if  ((!(axis_1 < (*(&reduced_0)).len_0))) {
                panic_0_sysvq0asl((string_0_sysvq0asl){
                  .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
                );}
              ;
              if  ((!(IL64(0) <= axis_1))) {
                panic_0_sysvq0asl((string_0_sysvq0asl){
                  .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
                );}
              ;
              {
                {
                  X60Qx_9 = (&(*(&(*(&reduced_0)))).data_0[axis_1]);
                  returnLabelX60Qh_116: ;}}
              returnLabelX60Qh_112: ;}}
          if  ((*X60Qx_9)) {
            {
              goto X60QL_8;}}
          ;
          {
            NI64* X60Qx_10;
            {
              seq_0_Iotb7mc_alg6wab0a* sX60Qh_117 = (&(*a_0).d_00.shape_0);
              {
                if  ((!(axis_1 < (*sX60Qh_117).len_0))) {
                  panic_0_sysvq0asl((string_0_sysvq0asl){
                    .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
                  );}
                ;
                if  ((!(IL64(0) <= axis_1))) {
                  panic_0_sysvq0asl((string_0_sysvq0asl){
                    .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
                  );}
                ;
                {
                  {
                    X60Qx_10 = (&(*(&(*sX60Qh_117))).data_0[axis_1]);
                    returnLabelX60Qh_124: ;}}
                returnLabelX60Qh_120: ;}}
            if  ((*X60Qx_10) == IL64(1)) {
              {
                goto X60QL_8;}}
            ;}
          {
            {
              if  ((!(axis_1 < (*os_0).len_0))) {
                panic_0_sysvq0asl((string_0_sysvq0asl){
                  .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I254376287442003950_bufycwoyy1)}
                );}
              ;
              if  ((!(IL64(0) <= axis_1))) {
                panic_0_sysvq0asl((string_0_sysvq0asl){
                  .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I5800680306735620323_bufycwoyy1)}
                );}
              ;
              {
                {
                  (*os_0).data_0[axis_1] = step_2;
                  returnLabelX60Qh_132: ;}}
              returnLabelX60Qh_128: ;}}
          NI64* X60Qx_11;
          {
            seq_0_Iotb7mc_alg6wab0a* sX60Qh_133 = (&(*a_0).d_00.shape_0);
            {
              if  ((!(axis_1 < (*sX60Qh_133).len_0))) {
                panic_0_sysvq0asl((string_0_sysvq0asl){
                  .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
                );}
              ;
              if  ((!(IL64(0) <= axis_1))) {
                panic_0_sysvq0asl((string_0_sysvq0asl){
                  .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
                );}
              ;
              {
                {
                  X60Qx_11 = (&(*(&(*sX60Qh_133))).data_0[axis_1]);
                  returnLabelX60Qh_140: ;}}
              returnLabelX60Qh_136: ;}}
          step_2 = ((NI64)(step_2 * (*X60Qx_11)));}
        X60QL_8: ;
        k_0 = ((NI64)(k_0 + IL64(1)));}
      if (!(k_0 < n_4)) break;}}
  ;
  XC2QXB4Qlx_14: ;
  seq_0_Iotb7mc_alg6wab0a lens_0;
  {
    {
      lens_0 = (seq_0_Iotb7mc_alg6wab0a){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_146: ;}}
  seq_0_Iotb7mc_alg6wab0a sis_0;
  {
    {
      sis_0 = (seq_0_Iotb7mc_alg6wab0a){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_159: ;}}
  seq_0_Iotb7mc_alg6wab0a sos_0;
  {
    {
      sos_0 = (seq_0_Iotb7mc_alg6wab0a){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_172: ;}}
  k_0 = IL64(0);
  if  (k_0 < n_4) {
    while  (NIM_TRUE) {
      {
        NI64* X60Qx_12;
        {
          {
            if  ((!(k_0 < (*(&order_0)).len_0))) {
              panic_0_sysvq0asl((string_0_sysvq0asl){
                .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
              );}
            ;
            if  ((!(IL64(0) <= k_0))) {
              panic_0_sysvq0asl((string_0_sysvq0asl){
                .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
              );}
            ;
            {
              {
                X60Qx_12 = (&(*(&(*(&order_0)))).data_0[k_0]);
                returnLabelX60Qh_187: ;}}
            returnLabelX60Qh_183: ;}}
        NI64 axis_2 = (*X60Qx_12);
        NI64* X60Qx_13 = getQ_8_Ii9b88k_ans73xenm((&(*a_0).d_00.shape_0), axis_2);
        NI64 length_0 = (*X60Qx_13);
        NI64* X60Qx_14 = getQ_8_Ii9b88k_ans73xenm((&strides_0), axis_2);
        NI64 si_1 = (*X60Qx_14);
        NI64* X60Qx_15 = getQ_8_Ii9b88k_ans73xenm((&(*os_0)), axis_2);
        NI64 so_0 = (*X60Qx_15);
        NB8 merged_0 = NIM_FALSE;
        NI64 X60Qx_16;
        {
          {
            X60Qx_16 = lens_0.len_0;
            returnLabelX60Qh_190: ;}}
        if  (IL64(0) < X60Qx_16) {
          {
            NI64 X60Qx_17;
            {
              {
                X60Qx_17 = lens_0.len_0;
                returnLabelX60Qh_193: ;}}
            NI64 c_0 = ((NI64)(X60Qx_17 - IL64(1)));
            NI64* X60Qx_18;
            {
              {
                X60Qx_18 = (&(*(&lens_0)).data_0[c_0]);
                returnLabelX60Qh_197: ;}}
            NI64 n0_0 = (*X60Qx_18);
            NB8 X60Qx_19;
            {
              if  ((!(n0_0 == IL64(1)))) {
                {
                  goto X60QL_22;}}
              ;
              {
                NI64* X60Qx_23 = getQ_8_Ii9b88k_ans73xenm((&sis_0), c_0);
                if  ((*X60Qx_23) == IL64(0)) {
                  {
                    goto X60QL_20;}}
                ;}
              X60QL_22: ;
              if  ((!(length_0 == IL64(1)))) {
                {
                  goto X60QL_24;}}
              ;
              if  (si_1 == IL64(0)) {
                {
                  goto X60QL_20;}}
              ;
              X60QL_24: ;
              NI64* X60Qx_25 = getQ_8_Ii9b88k_ans73xenm((&sis_0), c_0);
              X60Qx_19 = (((NI64)((*X60Qx_25) * n0_0)) == si_1);}
            goto X60QL_21;
            X60QL_20: ;
            X60Qx_19 = NIM_TRUE;
            X60QL_21: ;
            NB8 fitsIn_0 = X60Qx_19;
            NB8 X60Qx_26;
            {
              if  ((!(n0_0 == IL64(1)))) {
                {
                  goto X60QL_29;}}
              ;
              {
                NI64* X60Qx_30 = getQ_8_Ii9b88k_ans73xenm((&sos_0), c_0);
                if  ((*X60Qx_30) == IL64(0)) {
                  {
                    goto X60QL_27;}}
                ;}
              X60QL_29: ;
              if  ((!(length_0 == IL64(1)))) {
                {
                  goto X60QL_31;}}
              ;
              if  (so_0 == IL64(0)) {
                {
                  goto X60QL_27;}}
              ;
              X60QL_31: ;
              NI64* X60Qx_32 = getQ_8_Ii9b88k_ans73xenm((&sos_0), c_0);
              X60Qx_26 = (((NI64)((*X60Qx_32) * n0_0)) == so_0);}
            goto X60QL_28;
            X60QL_27: ;
            X60Qx_26 = NIM_TRUE;
            X60QL_28: ;
            NB8 fitsOut_0 = X60Qx_26;
            if  ((!fitsIn_0)) {
              goto XC2QXB4Qce_19;}
            ;
            XC2QXB4Qcz_20: ;
            if  ((!fitsOut_0)) {
              goto XC2QXB4Qce_19;}
            ;
            XC2QXB4Qct_18: ;
            {
              putQ_8_Ijgx1q61X60Qbody_0_fol00sf7x1((&lens_0), c_0, ((NI64)(n0_0 * length_0)));
              NI64* X60Qx_33 = getQ_8_Ii9b88k_ans73xenm((&sis_0), c_0);
              if  ((*X60Qx_33) == IL64(0)) {
                {
                  putQ_8_Ijgx1q61_bufycwoyy1((&sis_0), c_0, si_1);}}
              ;
              NI64* X60Qx_34 = getQ_8_Ii9b88k_ans73xenm((&sos_0), c_0);
              if  ((*X60Qx_34) == IL64(0)) {
                {
                  putQ_8_Ijgx1q61_bufycwoyy1((&sos_0), c_0, so_0);}}
              ;
              merged_0 = NIM_TRUE;}
            XC2QXB4Qce_19: ;}}
        ;
        if  ((!merged_0)) {
          {
            add_0_I8fahwb_ask5c81m5((&lens_0), length_0);
            add_0_I8fahwb_ask5c81m5((&sis_0), si_1);
            add_0_I8fahwb_ask5c81m5((&sos_0), so_0);}}
        ;
        k_0 = ((NI64)(k_0 + IL64(1)));}
      if (!(k_0 < n_4)) break;}}
  ;
  XC2QXB4Qlx_16: ;
  NI64 X60Qx_35 = len_3_I12oavy1_alg6wab0a(lens_0);
  if  (X60Qx_35 == IL64(0)) {
    {
      add_0_I8fahwb_ask5c81m5((&lens_0), IL64(1));
      add_0_I8fahwb_ask5c81m5((&sis_0), IL64(0));
      add_0_I8fahwb_ask5c81m5((&sos_0), IL64(0));}}
  ;
  NI64 gathered_0 = IL64(1);
  NI64 chunked_0 = IL64(0);
  {
    if  ((!gather_0)) {
      {
        goto X60QL_36;}}
    ;
    {
      NI64* X60Qx_37 = getQ_8_Ii9b88k_ans73xenm((&sos_0), IL64(0));
      if  ((!((*X60Qx_37) == IL64(0)))) {
        {
          goto X60QL_36;}}
      ;}
    NI64* X60Qx_38 = getQ_8_Ii9b88k_ans73xenm((&lens_0), IL64(0));
    NI64 total_0 = (*X60Qx_38);
    while  (NIM_TRUE) {
      NI64 X60Qx_41 = len_3_I12oavy1_alg6wab0a(lens_0);
      if  ((!(gathered_0 < X60Qx_41))) {
        {
          goto X60QL_40;}}
      ;
      {
        NI64* X60Qx_42 = getQ_8_Ii9b88k_ans73xenm((&sos_0), gathered_0);
        if  ((!((*X60Qx_42) == IL64(0)))) {
          {
            goto X60QL_40;}}
        ;}
      {
        NI64* X60Qx_43 = getQ_8_Ii9b88kX60Qbody_0_fol00sf7x1((&lens_0), gathered_0);
        if  (((NI64)(total_0 * (*X60Qx_43))) <= ((NI64)IL64(8192))) {
          {
            goto X60QL_39;}}
        ;}
      X60QL_40: ;
      goto XC2QXB4Qlx_21;
      X60QL_39: ;
      NI64* X60Qx_44 = getQ_8_Ii9b88kX60Qbody_0_fol00sf7x1((&lens_0), gathered_0);
      total_0 = ((NI64)(total_0 * (*X60Qx_44)));
      gathered_0 = ((NI64)(gathered_0 + IL64(1)));}
    XC2QXB4Qlx_21: ;
    {
      NI64 X60Qx_46 = len_3_I12oavy1_alg6wab0a(lens_0);
      if  ((!(gathered_0 < X60Qx_46))) {
        {
          goto X60QL_45;}}
      ;
      {
        NI64* X60Qx_47 = getQ_8_Ii9b88k_ans73xenm((&sos_0), gathered_0);
        if  ((!((*X60Qx_47) == IL64(0)))) {
          {
            goto X60QL_45;}}
        ;}
      NI64 X60Qxc_0 = nimCheckDiv(((NI64)total_0));
      if  ((!(IL64(1) < ((NI64)_Qlengc_sdiv64(((NI64)IL64(8192)), ((NI64)X60Qxc_0)))))) {
        {
          goto X60QL_45;}}
      ;
      chunked_0 = IL64(1);
      NI64* X60Qx_48 = getQ_8_Ii9b88kX60Qbody_0_fol00sf7x1((&lens_0), gathered_0);
      (*g_0).rows_0 = (*X60Qx_48);
      NI64* X60Qx_49 = getQ_8_Ii9b88k_ans73xenm((&sis_0), gathered_0);
      (*g_0).rowStep_0 = (*X60Qx_49);
      NI64 X60Qxc_1 = nimCheckDiv(((NI64)total_0));
      (*g_0).chunk_0 = ((NI64)_Qlengc_sdiv64(((NI64)IL64(8192)), ((NI64)X60Qxc_1)));}
    X60QL_45: ;}
  X60QL_36: ;
  (*w_0).i_0 = (*a_0).d_00.offset_0;
  NI64* X60Qx_50 = getQ_8_Ii9b88k_ans73xenm((&lens_0), IL64(0));
  (*w_0).n_0 = (*X60Qx_50);
  NI64* X60Qx_51 = getQ_8_Ii9b88k_ans73xenm((&sis_0), IL64(0));
  (*w_0).si_0 = (*X60Qx_51);
  NI64* X60Qx_52 = getQ_8_Ii9b88k_ans73xenm((&sos_0), IL64(0));
  (*w_0).sj_0 = (*X60Qx_52);
  (*w_0).runs_0 = IL64(1);
  if  (IL64(1) < gathered_0) {
    goto XC2QXB4Qct_23;}
  ;
  XC2QXB4Qcz_25: ;
  if  ((!(chunked_0 == IL64(1)))) {
    goto XC2QXB4Qce_24;}
  ;
  XC2QXB4Qct_23: ;
  {
    seq_0_Iotb7mc_alg6wab0a X60Qx_53 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
      .a = {
        IL64(0)}}
    );
    seq_0_Iotb7mc_alg6wab0a* X60Qlhs_0 = (&(*g_0).core_0);
    eQdestroy_1_Iez2nr5_alg6wab0a((*X60Qlhs_0));
    (*X60Qlhs_0) = X60Qx_53;
    k_0 = ((NI64)(gathered_0 - IL64(1)));
    if  (IL64(0) <= k_0) {
      while  (NIM_TRUE) {
        {
          seq_0_Iotb7mc_alg6wab0a next_0 = newSeqUninit_0_I7whkjh1X60Qbody_0_fol00sf7x1(IL64(0));
          openArray_0_Ij9i6zj_alg6wab0a X60Qx_54 = toOpenArray_1_I0f1kd4_ans73xenm((&(*g_0).core_0));
          {
            NI64 X60Qii_0 = IL64(0);
            NI64 X60Qii_1 = len_6_I1j98r6_ans73xenm(X60Qx_54);
            if  (X60Qii_0 < X60Qii_1) {
              while  (NIM_TRUE) {
                {
                  NI64* X60Qii_2 = getQ_11_I07krrj1X60Qbody_0_fol00sf7x1(X60Qx_54, X60Qii_0);
                  {
                    NI64 X60Qii_4 = IL64(0);
                    NI64* X60Qii_5 = getQ_8_Ii9b88k_ans73xenm((&lens_0), k_0);
                    if  (X60Qii_4 < (*X60Qii_5)) {
                      while  (NIM_TRUE) {
                        {
                          NI64* X60Qii_6 = getQ_8_Ii9b88k_ans73xenm((&sis_0), k_0);
                          add_0_I8fahwb_ask5c81m5((&next_0), ((NI64)((*X60Qii_2) + ((NI64)(X60Qii_4 * (*X60Qii_6))))));
                          X60Qii_4 = ((NI64)(X60Qii_4 + IL64(1)));}
                        X60Qii_5 = getQ_8_Ii9b88k_ans73xenm((&lens_0), k_0);
                        if (!(X60Qii_4 < (*X60Qii_5))) break;}}
                    ;
                    X60Qii_7: ;}
                  X60Qii_0 = ((NI64)(X60Qii_0 + IL64(1)));}
                X60Qii_1 = len_6_I1j98r6_ans73xenm(X60Qx_54);
                if (!(X60Qii_0 < X60Qii_1)) break;}}
            ;
            X60Qii_3: ;}
          XC2QXB4Qlx_28: ;
          seq_0_Iotb7mc_alg6wab0a* X60Qlhs_1 = (&(*g_0).core_0);
          eQdestroy_1_Iez2nr5_alg6wab0a((*X60Qlhs_1));
          (*X60Qlhs_1) = next_0;
          k_0 = ((NI64)(k_0 - IL64(1)));}
        if (!(IL64(0) <= k_0)) break;}}
    ;
    XC2QXB4Qlx_26: ;
    (*w_0).n_0 = IL64(1);
    (*w_0).si_0 = IL64(0);
    (*w_0).sj_0 = IL64(0);}
  XC2QXB4Qce_24: ;
  NI64 X60Qx_57 = len_3_I12oavy1_alg6wab0a(lens_0);
  k_0 = ((NI64)(X60Qx_57 - IL64(1)));
  if  (((NI64)(gathered_0 + chunked_0)) <= k_0) {
    while  (NIM_TRUE) {
      {
        NI64* X60Qx_58 = getQ_8_Ii9b88k_ans73xenm((&lens_0), k_0);
        add_0_I8fahwb_ask5c81m5((&(*w_0).outer_0), (*X60Qx_58));
        NI64* X60Qx_59 = getQ_8_Ii9b88k_ans73xenm((&sis_0), k_0);
        add_0_I8fahwb_ask5c81m5((&(*w_0).sx_0), (*X60Qx_59));
        NI64* X60Qx_60 = getQ_8_Ii9b88k_ans73xenm((&sos_0), k_0);
        add_0_I8fahwb_ask5c81m5((&(*w_0).sy_0), (*X60Qx_60));
        add_0_I8fahwb_ask5c81m5((&(*w_0).index_0), IL64(0));
        NI64* X60Qx_61 = getQ_8_Ii9b88k_ans73xenm((&lens_0), k_0);
        (*w_0).runs_0 = ((NI64)((*w_0).runs_0 * (*X60Qx_61)));
        k_0 = ((NI64)(k_0 - IL64(1)));}
      if (!(((NI64)(gathered_0 + chunked_0)) <= k_0)) break;}}
  ;
  XC2QXB4Qlx_32: ;
  eQdestroy_1_Iez2nr5_alg6wab0a(sos_0);
  eQdestroy_1_Iez2nr5_alg6wab0a(sis_0);
  eQdestroy_1_Iez2nr5_alg6wab0a(lens_0);
  eQdestroy_1_Iez2nr5_alg6wab0a(order_0);
  eQdestroy_1_Iez2nr5_alg6wab0a(strides_0);
  eQdestroy_1_Iez2nr5_alg6wab0a(X60Qx_0);}
ErrorCode_0_sysvq0asl floatProduct_0_fol00sf7x1(Walk_0_bufycwoyy1* w_5, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* x_4, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* o_0){
  switch ((*x_4).d_00.dtype_0){
    case IL64(9):
    {
      {
        NF32* xs_0 = rowOf_0_Ie8l312_ariqv3zzs((&(*x_4).d_00.f32_0));
        NF32* ys_0 = rowOf_0_Ie8l312_ariqv3zzs((&(*x_4).d_00.f32_0));
        NF32* orow_0 = rowToWrite_0_Iav7ru5_ariqv3zzs((&(*o_0).d_00.f32_0));
        NI64 xlen_3 = len_0_Iowabi61_ariqv3zzs((&(*x_4).d_00.f32_0));
        NI64 ylen_0 = len_0_Iowabi61_ariqv3zzs((&(*x_4).d_00.f32_0));
        NI64 olen_0 = len_0_Iowabi61_ariqv3zzs((&(*o_0).d_00.f32_0));
        ErrorCode_0_sysvq0asl X60QcanRaise_0 = checkWalk_0_bufycwoyy1((&(*w_5)), xlen_3, olen_0, ((NI64)IL64(9223372036854775807)));
        if  (X60QcanRaise_0) {
          return X60QcanRaise_0;}
        ;
        NB8 X60Qx_62 = nextRun_0_bufycwoyy1(w_5);
        if  (X60Qx_62) {
          while  (NIM_TRUE) {
            {
              NI64 i_15 = (*w_5).i_0;
              NI64 si_11 = (*w_5).si_0;
              NI64 last_3 = (*w_5).n_0;
              NI64 k_14 = IL64(0);
              if  ((*w_5).sj_0 == IL64(0)) {
                {
                  NF32 total_4 = orow_0[(*w_5).j_0];
                  if  (k_14 < last_3) {
                    while  (NIM_TRUE) {
                      {
                        total_4 = plain_2_plaeghy0s(IL64(2), total_4, xs_0[i_15]);
                        i_15 = ((NI64)(i_15 + si_11));
                        k_14 = ((NI64)(k_14 + IL64(1)));}
                      if (!(k_14 < last_3)) break;}}
                  ;
                  XC2QXB4Qlx_3: ;
                  orow_0[(*w_5).j_0] = total_4;}}
              else {
                {
                  NI64 j_10 = (*w_5).j_0;
                  NI64 sj_7 = (*w_5).sj_0;
                  if  (k_14 < last_3) {
                    while  (NIM_TRUE) {
                      {
                        NF32 total_5 = orow_0[j_10];
                        total_5 = plain_2_plaeghy0s(IL64(2), total_5, xs_0[i_15]);
                        orow_0[j_10] = total_5;
                        i_15 = ((NI64)(i_15 + si_11));
                        j_10 = ((NI64)(j_10 + sj_7));
                        k_14 = ((NI64)(k_14 + IL64(1)));}
                      if (!(k_14 < last_3)) break;}}
                  ;
                  XC2QXB4Qlx_5: ;}}
              ;}
            X60Qx_62 = nextRun_0_bufycwoyy1(w_5);
            if (!(X60Qx_62)) break;}}
        ;
        XC2QXB4Qlx_1: ;}}
    break;
    case IL64(10):
    {
      {
        NF64* xs_1 = rowOf_0_I4v07vq_ariqv3zzs((&(*x_4).d_00.f64_0));
        NF64* ys_1 = rowOf_0_I4v07vq_ariqv3zzs((&(*x_4).d_00.f64_0));
        NF64* orow_1 = rowToWrite_0_I9thl401_ariqv3zzs((&(*o_0).d_00.f64_0));
        NI64 xlen_4 = len_0_Ih1a9gj1_ariqv3zzs((&(*x_4).d_00.f64_0));
        NI64 ylen_1 = len_0_Ih1a9gj1_ariqv3zzs((&(*x_4).d_00.f64_0));
        NI64 olen_1 = len_0_Ih1a9gj1_ariqv3zzs((&(*o_0).d_00.f64_0));
        ErrorCode_0_sysvq0asl X60QcanRaise_1 = checkWalk_0_bufycwoyy1((&(*w_5)), xlen_4, olen_1, ((NI64)IL64(9223372036854775807)));
        if  (X60QcanRaise_1) {
          return X60QcanRaise_1;}
        ;
        NB8 X60Qx_63 = nextRun_0_bufycwoyy1(w_5);
        if  (X60Qx_63) {
          while  (NIM_TRUE) {
            {
              NI64 i_16 = (*w_5).i_0;
              NI64 si_12 = (*w_5).si_0;
              NI64 last_4 = (*w_5).n_0;
              NI64 k_15 = IL64(0);
              if  ((*w_5).sj_0 == IL64(0)) {
                {
                  NF64 total_6 = orow_1[(*w_5).j_0];
                  if  (k_15 < last_4) {
                    while  (NIM_TRUE) {
                      {
                        total_6 = plain_1_plaeghy0s(IL64(2), total_6, xs_1[i_16]);
                        i_16 = ((NI64)(i_16 + si_12));
                        k_15 = ((NI64)(k_15 + IL64(1)));}
                      if (!(k_15 < last_4)) break;}}
                  ;
                  XC2QXB4Qlx_9: ;
                  orow_1[(*w_5).j_0] = total_6;}}
              else {
                {
                  NI64 j_11 = (*w_5).j_0;
                  NI64 sj_8 = (*w_5).sj_0;
                  if  (k_15 < last_4) {
                    while  (NIM_TRUE) {
                      {
                        NF64 total_7 = orow_1[j_11];
                        total_7 = plain_1_plaeghy0s(IL64(2), total_7, xs_1[i_16]);
                        orow_1[j_11] = total_7;
                        i_16 = ((NI64)(i_16 + si_12));
                        j_11 = ((NI64)(j_11 + sj_8));
                        k_15 = ((NI64)(k_15 + IL64(1)));}
                      if (!(k_15 < last_4)) break;}}
                  ;
                  XC2QXB4Qlx_11: ;}}
              ;}
            X60Qx_63 = nextRun_0_bufycwoyy1(w_5);
            if (!(X60Qx_63)) break;}}
        ;
        XC2QXB4Qlx_7: ;}}
    break;
    default:
    {
      {
        }}
    break;}
  return IL64(0);}
ErrorCode_0_sysvq0asl floatTruth_0_fol00sf7x1(ReduceOp_0_opsouyxpu op_3, Walk_0_bufycwoyy1* w_6, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* x_5, seq_0_Iotb7mc_alg6wab0a* acc_0){
  NI64* z_13;
  {
    {
      NI64 X60QxX60Qh_201;
      {
        {
          X60QxX60Qh_201 = (*acc_0).len_0;
          returnLabelX60Qh_206: ;}}
      if  (X60QxX60Qh_201 == IL64(0)) {
        {
          z_13 = ((NI64*)((NI64)IL64(8)));}}
      else {
        {
          NI64* X60QxX60Qh_202;
          {
            {
              X60QxX60Qh_202 = (&(*(&(*acc_0))).data_0[IL64(0)]);
              returnLabelX60Qh_210: ;}}
          z_13 = ((NI64*)(&(*X60QxX60Qh_202)));}}
      ;
      returnLabelX60Qh_203: ;}}
  switch ((*x_5).d_00.dtype_0){
    case IL64(9):
    {
      {
        NF32* xs_2;
        {
          {
            xs_2 = (*(&(*x_5).d_00.f32_0)).first_0;
            returnLabelX60Qh_213: ;}}
        NF32* ys_2;
        {
          {
            ys_2 = (*(&(*x_5).d_00.f32_0)).first_0;
            returnLabelX60Qh_216: ;}}
        NF32* orow_2;
        {
          {
            orow_2 = (*(&(*x_5).d_00.f32_0)).first_0;
            returnLabelX60Qh_219: ;}}
        NI64 xlen_5;
        {
          {
            xlen_5 = (*(&(*x_5).d_00.f32_0)).count_0;
            returnLabelX60Qh_222: ;}}
        NI64 ylen_2;
        {
          {
            ylen_2 = (*(&(*x_5).d_00.f32_0)).count_0;
            returnLabelX60Qh_225: ;}}
        NI64 olen_2;
        {
          {
            olen_2 = (*(&(*x_5).d_00.f32_0)).count_0;
            returnLabelX60Qh_228: ;}}
        if  (op_3 == IL64(4)) {
          {
            NI64 X60Qx_64;
            {
              {
                X60Qx_64 = (*acc_0).len_0;
                returnLabelX60Qh_231: ;}}
            ErrorCode_0_sysvq0asl X60QcanRaise_0 = checkWalk_0_bufycwoyy1((&(*w_6)), xlen_5, X60Qx_64, ((NI64)IL64(9223372036854775807)));
            if  (X60QcanRaise_0) {
              return X60QcanRaise_0;}
            ;
            NB8 X60Qx_65 = nextRun_0_bufycwoyy1(w_6);
            if  (X60Qx_65) {
              while  (NIM_TRUE) {
                {
                  if  ((!((*w_6).sj_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_5;}
                  ;
                  XC2QXB4Qcz_6: ;
                  if  ((!((*w_6).si_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_5;}
                  ;
                  XC2QXB4Qct_3: ;
                  {
                    NI64 total_8 = z_13[(*w_6).j_0];
                    NI64 last_5 = ((NI64)((*w_6).i_0 + (*w_6).n_0));
                    NI64 at_27 = (*w_6).i_0;
                    if  (at_27 < last_5) {
                      while  (NIM_TRUE) {
                        {
                          NI64 start_3 = at_27;
                          NI64 stop_1 = min_3_sysvq0asl(((NI64)(start_3 + IL64(128))), last_5);
                          NU8 yes_2 = ((NU8)0ull);
                          NI64 i_17 = start_3;
                          if  (i_17 < stop_1) {
                            while  (NIM_TRUE) {
                              {
                                NU8 X60Qx_66;
                                if  ((!(xs_2[i_17] == ((NF32)0.0)))) {
                                  {
                                    X60Qx_66 = ((NU8)1ull);}}
                                else {
                                  {
                                    X60Qx_66 = ((NU8)0ull);}}
                                ;
                                yes_2 = ((NU8)(yes_2 + X60Qx_66));
                                i_17 = ((NI64)(i_17 + IL64(1)));}
                              if (!(i_17 < stop_1)) break;}}
                          ;
                          XC2QXB4Qlx_9: ;
                          at_27 = stop_1;
                          if  (IL64(4) == IL64(0)) {
                            {
                              total_8 = ((NI64)(total_8 + ((NI64)yes_2)));}}
                          else {
                            {
                              if  (IL64(4) == IL64(4)) {
                                {
                                  if  (((NU8)0ull) < yes_2) {
                                    {
                                      total_8 = ((NI64)IL64(1));
                                      at_27 = last_5;}}
                                  ;}}
                              else {
                                {
                                  if  (((NI64)yes_2) < ((NI64)(stop_1 - start_3))) {
                                    {
                                      total_8 = ((NI64)IL64(0));
                                      at_27 = last_5;}}
                                  ;}}
                              ;}}
                          ;}
                        if (!(at_27 < last_5)) break;}}
                    ;
                    XC2QXB4Qlx_7: ;
                    z_13[(*w_6).j_0] = total_8;}
                  goto XC2QXB4Qce_4;
                  XC2QXB4Qcl_5: ;
                  {
                    NI64 i_18 = (*w_6).i_0;
                    NI64 j_12 = (*w_6).j_0;
                    NI64 si_13 = (*w_6).si_0;
                    NI64 sj_9 = (*w_6).sj_0;
                    NI64 last_6 = (*w_6).n_0;
                    NI64 k_16 = IL64(0);
                    if  (k_16 < last_6) {
                      while  (NIM_TRUE) {
                        {
                          NB8 yes_3 = (!(xs_2[i_18] == ((NF32)0.0)));
                          if  (IL64(4) == IL64(0)) {
                            {
                              NI64 X60Qx_67;
                              if  (yes_3) {
                                {
                                  X60Qx_67 = ((NI64)IL64(1));}}
                              else {
                                {
                                  X60Qx_67 = ((NI64)IL64(0));}}
                              ;
                              z_13[j_12] = ((NI64)(z_13[j_12] + X60Qx_67));}}
                          else {
                            {
                              if  (IL64(4) == IL64(4)) {
                                {
                                  NI64 X60Qx_68;
                                  if  (yes_3) {
                                    {
                                      X60Qx_68 = ((NI64)IL64(1));}}
                                  else {
                                    {
                                      X60Qx_68 = z_13[j_12];}}
                                  ;
                                  z_13[j_12] = X60Qx_68;}}
                              else {
                                {
                                  NI64 X60Qx_69;
                                  if  (yes_3) {
                                    {
                                      X60Qx_69 = z_13[j_12];}}
                                  else {
                                    {
                                      X60Qx_69 = ((NI64)IL64(0));}}
                                  ;
                                  z_13[j_12] = X60Qx_69;}}
                              ;}}
                          ;
                          i_18 = ((NI64)(i_18 + si_13));
                          j_12 = ((NI64)(j_12 + sj_9));
                          k_16 = ((NI64)(k_16 + IL64(1)));}
                        if (!(k_16 < last_6)) break;}}
                    ;
                    XC2QXB4Qlx_11: ;}
                  XC2QXB4Qce_4: ;}
                X60Qx_65 = nextRun_0_bufycwoyy1(w_6);
                if (!(X60Qx_65)) break;}}
            ;
            XC2QXB4Qlx_1: ;}}
        else {
          {
            NI64 X60Qx_70;
            {
              {
                X60Qx_70 = (*acc_0).len_0;
                returnLabelX60Qh_234: ;}}
            ErrorCode_0_sysvq0asl X60QcanRaise_1 = checkWalk_0_bufycwoyy1((&(*w_6)), xlen_5, X60Qx_70, ((NI64)IL64(9223372036854775807)));
            if  (X60QcanRaise_1) {
              return X60QcanRaise_1;}
            ;
            NB8 X60Qx_71 = nextRun_0_bufycwoyy1(w_6);
            if  (X60Qx_71) {
              while  (NIM_TRUE) {
                {
                  if  ((!((*w_6).sj_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_17;}
                  ;
                  XC2QXB4Qcz_18: ;
                  if  ((!((*w_6).si_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_17;}
                  ;
                  XC2QXB4Qct_15: ;
                  {
                    NI64 total_9 = z_13[(*w_6).j_0];
                    NI64 last_7 = ((NI64)((*w_6).i_0 + (*w_6).n_0));
                    NI64 at_28 = (*w_6).i_0;
                    if  (at_28 < last_7) {
                      while  (NIM_TRUE) {
                        {
                          NI64 start_4 = at_28;
                          NI64 stop_2 = min_3_sysvq0asl(((NI64)(start_4 + IL64(128))), last_7);
                          NU8 yes_4 = ((NU8)0ull);
                          NI64 i_19 = start_4;
                          if  (i_19 < stop_2) {
                            while  (NIM_TRUE) {
                              {
                                NU8 X60Qx_72;
                                if  ((!(xs_2[i_19] == ((NF32)0.0)))) {
                                  {
                                    X60Qx_72 = ((NU8)1ull);}}
                                else {
                                  {
                                    X60Qx_72 = ((NU8)0ull);}}
                                ;
                                yes_4 = ((NU8)(yes_4 + X60Qx_72));
                                i_19 = ((NI64)(i_19 + IL64(1)));}
                              if (!(i_19 < stop_2)) break;}}
                          ;
                          XC2QXB4Qlx_21: ;
                          at_28 = stop_2;
                          if  (IL64(5) == IL64(0)) {
                            {
                              total_9 = ((NI64)(total_9 + ((NI64)yes_4)));}}
                          else {
                            {
                              if  (IL64(5) == IL64(4)) {
                                {
                                  if  (((NU8)0ull) < yes_4) {
                                    {
                                      total_9 = ((NI64)IL64(1));
                                      at_28 = last_7;}}
                                  ;}}
                              else {
                                {
                                  if  (((NI64)yes_4) < ((NI64)(stop_2 - start_4))) {
                                    {
                                      total_9 = ((NI64)IL64(0));
                                      at_28 = last_7;}}
                                  ;}}
                              ;}}
                          ;}
                        if (!(at_28 < last_7)) break;}}
                    ;
                    XC2QXB4Qlx_19: ;
                    z_13[(*w_6).j_0] = total_9;}
                  goto XC2QXB4Qce_16;
                  XC2QXB4Qcl_17: ;
                  {
                    NI64 i_20 = (*w_6).i_0;
                    NI64 j_13 = (*w_6).j_0;
                    NI64 si_14 = (*w_6).si_0;
                    NI64 sj_10 = (*w_6).sj_0;
                    NI64 last_8 = (*w_6).n_0;
                    NI64 k_17 = IL64(0);
                    if  (k_17 < last_8) {
                      while  (NIM_TRUE) {
                        {
                          NB8 yes_5 = (!(xs_2[i_20] == ((NF32)0.0)));
                          if  (IL64(5) == IL64(0)) {
                            {
                              NI64 X60Qx_73;
                              if  (yes_5) {
                                {
                                  X60Qx_73 = ((NI64)IL64(1));}}
                              else {
                                {
                                  X60Qx_73 = ((NI64)IL64(0));}}
                              ;
                              z_13[j_13] = ((NI64)(z_13[j_13] + X60Qx_73));}}
                          else {
                            {
                              if  (IL64(5) == IL64(4)) {
                                {
                                  NI64 X60Qx_74;
                                  if  (yes_5) {
                                    {
                                      X60Qx_74 = ((NI64)IL64(1));}}
                                  else {
                                    {
                                      X60Qx_74 = z_13[j_13];}}
                                  ;
                                  z_13[j_13] = X60Qx_74;}}
                              else {
                                {
                                  NI64 X60Qx_75;
                                  if  (yes_5) {
                                    {
                                      X60Qx_75 = z_13[j_13];}}
                                  else {
                                    {
                                      X60Qx_75 = ((NI64)IL64(0));}}
                                  ;
                                  z_13[j_13] = X60Qx_75;}}
                              ;}}
                          ;
                          i_20 = ((NI64)(i_20 + si_14));
                          j_13 = ((NI64)(j_13 + sj_10));
                          k_17 = ((NI64)(k_17 + IL64(1)));}
                        if (!(k_17 < last_8)) break;}}
                    ;
                    XC2QXB4Qlx_23: ;}
                  XC2QXB4Qce_16: ;}
                X60Qx_71 = nextRun_0_bufycwoyy1(w_6);
                if (!(X60Qx_71)) break;}}
            ;
            XC2QXB4Qlx_13: ;}}
        ;}}
    break;
    case IL64(10):
    {
      {
        NF64* xs_3;
        {
          {
            xs_3 = (*(&(*x_5).d_00.f64_0)).first_0;
            returnLabelX60Qh_237: ;}}
        NF64* ys_3;
        {
          {
            ys_3 = (*(&(*x_5).d_00.f64_0)).first_0;
            returnLabelX60Qh_240: ;}}
        NF64* orow_3;
        {
          {
            orow_3 = (*(&(*x_5).d_00.f64_0)).first_0;
            returnLabelX60Qh_243: ;}}
        NI64 xlen_6;
        {
          {
            xlen_6 = (*(&(*x_5).d_00.f64_0)).count_0;
            returnLabelX60Qh_246: ;}}
        NI64 ylen_3;
        {
          {
            ylen_3 = (*(&(*x_5).d_00.f64_0)).count_0;
            returnLabelX60Qh_249: ;}}
        NI64 olen_3;
        {
          {
            olen_3 = (*(&(*x_5).d_00.f64_0)).count_0;
            returnLabelX60Qh_252: ;}}
        if  (op_3 == IL64(4)) {
          {
            NI64 X60Qx_76;
            {
              {
                X60Qx_76 = (*acc_0).len_0;
                returnLabelX60Qh_255: ;}}
            ErrorCode_0_sysvq0asl X60QcanRaise_2 = checkWalk_0_bufycwoyy1((&(*w_6)), xlen_6, X60Qx_76, ((NI64)IL64(9223372036854775807)));
            if  (X60QcanRaise_2) {
              return X60QcanRaise_2;}
            ;
            NB8 X60Qx_77 = nextRun_0_bufycwoyy1(w_6);
            if  (X60Qx_77) {
              while  (NIM_TRUE) {
                {
                  if  ((!((*w_6).sj_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_29;}
                  ;
                  XC2QXB4Qcz_30: ;
                  if  ((!((*w_6).si_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_29;}
                  ;
                  XC2QXB4Qct_27: ;
                  {
                    NI64 total_10 = z_13[(*w_6).j_0];
                    NI64 last_9 = ((NI64)((*w_6).i_0 + (*w_6).n_0));
                    NI64 at_29 = (*w_6).i_0;
                    if  (at_29 < last_9) {
                      while  (NIM_TRUE) {
                        {
                          NI64 start_5 = at_29;
                          NI64 stop_3 = min_3_sysvq0asl(((NI64)(start_5 + IL64(128))), last_9);
                          NU8 yes_6 = ((NU8)0ull);
                          NI64 i_21 = start_5;
                          if  (i_21 < stop_3) {
                            while  (NIM_TRUE) {
                              {
                                NU8 X60Qx_78;
                                if  ((!(xs_3[i_21] == 0.0))) {
                                  {
                                    X60Qx_78 = ((NU8)1ull);}}
                                else {
                                  {
                                    X60Qx_78 = ((NU8)0ull);}}
                                ;
                                yes_6 = ((NU8)(yes_6 + X60Qx_78));
                                i_21 = ((NI64)(i_21 + IL64(1)));}
                              if (!(i_21 < stop_3)) break;}}
                          ;
                          XC2QXB4Qlx_33: ;
                          at_29 = stop_3;
                          if  (IL64(4) == IL64(0)) {
                            {
                              total_10 = ((NI64)(total_10 + ((NI64)yes_6)));}}
                          else {
                            {
                              if  (IL64(4) == IL64(4)) {
                                {
                                  if  (((NU8)0ull) < yes_6) {
                                    {
                                      total_10 = ((NI64)IL64(1));
                                      at_29 = last_9;}}
                                  ;}}
                              else {
                                {
                                  if  (((NI64)yes_6) < ((NI64)(stop_3 - start_5))) {
                                    {
                                      total_10 = ((NI64)IL64(0));
                                      at_29 = last_9;}}
                                  ;}}
                              ;}}
                          ;}
                        if (!(at_29 < last_9)) break;}}
                    ;
                    XC2QXB4Qlx_31: ;
                    z_13[(*w_6).j_0] = total_10;}
                  goto XC2QXB4Qce_28;
                  XC2QXB4Qcl_29: ;
                  {
                    NI64 i_22 = (*w_6).i_0;
                    NI64 j_14 = (*w_6).j_0;
                    NI64 si_15 = (*w_6).si_0;
                    NI64 sj_11 = (*w_6).sj_0;
                    NI64 last_10 = (*w_6).n_0;
                    NI64 k_18 = IL64(0);
                    if  (k_18 < last_10) {
                      while  (NIM_TRUE) {
                        {
                          NB8 yes_7 = (!(xs_3[i_22] == 0.0));
                          if  (IL64(4) == IL64(0)) {
                            {
                              NI64 X60Qx_79;
                              if  (yes_7) {
                                {
                                  X60Qx_79 = ((NI64)IL64(1));}}
                              else {
                                {
                                  X60Qx_79 = ((NI64)IL64(0));}}
                              ;
                              z_13[j_14] = ((NI64)(z_13[j_14] + X60Qx_79));}}
                          else {
                            {
                              if  (IL64(4) == IL64(4)) {
                                {
                                  NI64 X60Qx_80;
                                  if  (yes_7) {
                                    {
                                      X60Qx_80 = ((NI64)IL64(1));}}
                                  else {
                                    {
                                      X60Qx_80 = z_13[j_14];}}
                                  ;
                                  z_13[j_14] = X60Qx_80;}}
                              else {
                                {
                                  NI64 X60Qx_81;
                                  if  (yes_7) {
                                    {
                                      X60Qx_81 = z_13[j_14];}}
                                  else {
                                    {
                                      X60Qx_81 = ((NI64)IL64(0));}}
                                  ;
                                  z_13[j_14] = X60Qx_81;}}
                              ;}}
                          ;
                          i_22 = ((NI64)(i_22 + si_15));
                          j_14 = ((NI64)(j_14 + sj_11));
                          k_18 = ((NI64)(k_18 + IL64(1)));}
                        if (!(k_18 < last_10)) break;}}
                    ;
                    XC2QXB4Qlx_35: ;}
                  XC2QXB4Qce_28: ;}
                X60Qx_77 = nextRun_0_bufycwoyy1(w_6);
                if (!(X60Qx_77)) break;}}
            ;
            XC2QXB4Qlx_25: ;}}
        else {
          {
            NI64 X60Qx_82;
            {
              {
                X60Qx_82 = (*acc_0).len_0;
                returnLabelX60Qh_258: ;}}
            ErrorCode_0_sysvq0asl X60QcanRaise_3 = checkWalk_0_bufycwoyy1((&(*w_6)), xlen_6, X60Qx_82, ((NI64)IL64(9223372036854775807)));
            if  (X60QcanRaise_3) {
              return X60QcanRaise_3;}
            ;
            NB8 X60Qx_83 = nextRun_0_bufycwoyy1(w_6);
            if  (X60Qx_83) {
              while  (NIM_TRUE) {
                {
                  if  ((!((*w_6).sj_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_41;}
                  ;
                  XC2QXB4Qcz_42: ;
                  if  ((!((*w_6).si_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_41;}
                  ;
                  XC2QXB4Qct_39: ;
                  {
                    NI64 total_11 = z_13[(*w_6).j_0];
                    NI64 last_11 = ((NI64)((*w_6).i_0 + (*w_6).n_0));
                    NI64 at_30 = (*w_6).i_0;
                    if  (at_30 < last_11) {
                      while  (NIM_TRUE) {
                        {
                          NI64 start_6 = at_30;
                          NI64 stop_4 = min_3_sysvq0asl(((NI64)(start_6 + IL64(128))), last_11);
                          NU8 yes_8 = ((NU8)0ull);
                          NI64 i_23 = start_6;
                          if  (i_23 < stop_4) {
                            while  (NIM_TRUE) {
                              {
                                NU8 X60Qx_84;
                                if  ((!(xs_3[i_23] == 0.0))) {
                                  {
                                    X60Qx_84 = ((NU8)1ull);}}
                                else {
                                  {
                                    X60Qx_84 = ((NU8)0ull);}}
                                ;
                                yes_8 = ((NU8)(yes_8 + X60Qx_84));
                                i_23 = ((NI64)(i_23 + IL64(1)));}
                              if (!(i_23 < stop_4)) break;}}
                          ;
                          XC2QXB4Qlx_45: ;
                          at_30 = stop_4;
                          if  (IL64(5) == IL64(0)) {
                            {
                              total_11 = ((NI64)(total_11 + ((NI64)yes_8)));}}
                          else {
                            {
                              if  (IL64(5) == IL64(4)) {
                                {
                                  if  (((NU8)0ull) < yes_8) {
                                    {
                                      total_11 = ((NI64)IL64(1));
                                      at_30 = last_11;}}
                                  ;}}
                              else {
                                {
                                  if  (((NI64)yes_8) < ((NI64)(stop_4 - start_6))) {
                                    {
                                      total_11 = ((NI64)IL64(0));
                                      at_30 = last_11;}}
                                  ;}}
                              ;}}
                          ;}
                        if (!(at_30 < last_11)) break;}}
                    ;
                    XC2QXB4Qlx_43: ;
                    z_13[(*w_6).j_0] = total_11;}
                  goto XC2QXB4Qce_40;
                  XC2QXB4Qcl_41: ;
                  {
                    NI64 i_24 = (*w_6).i_0;
                    NI64 j_15 = (*w_6).j_0;
                    NI64 si_16 = (*w_6).si_0;
                    NI64 sj_12 = (*w_6).sj_0;
                    NI64 last_12 = (*w_6).n_0;
                    NI64 k_19 = IL64(0);
                    if  (k_19 < last_12) {
                      while  (NIM_TRUE) {
                        {
                          NB8 yes_9 = (!(xs_3[i_24] == 0.0));
                          if  (IL64(5) == IL64(0)) {
                            {
                              NI64 X60Qx_85;
                              if  (yes_9) {
                                {
                                  X60Qx_85 = ((NI64)IL64(1));}}
                              else {
                                {
                                  X60Qx_85 = ((NI64)IL64(0));}}
                              ;
                              z_13[j_15] = ((NI64)(z_13[j_15] + X60Qx_85));}}
                          else {
                            {
                              if  (IL64(5) == IL64(4)) {
                                {
                                  NI64 X60Qx_86;
                                  if  (yes_9) {
                                    {
                                      X60Qx_86 = ((NI64)IL64(1));}}
                                  else {
                                    {
                                      X60Qx_86 = z_13[j_15];}}
                                  ;
                                  z_13[j_15] = X60Qx_86;}}
                              else {
                                {
                                  NI64 X60Qx_87;
                                  if  (yes_9) {
                                    {
                                      X60Qx_87 = z_13[j_15];}}
                                  else {
                                    {
                                      X60Qx_87 = ((NI64)IL64(0));}}
                                  ;
                                  z_13[j_15] = X60Qx_87;}}
                              ;}}
                          ;
                          i_24 = ((NI64)(i_24 + si_16));
                          j_15 = ((NI64)(j_15 + sj_12));
                          k_19 = ((NI64)(k_19 + IL64(1)));}
                        if (!(k_19 < last_12)) break;}}
                    ;
                    XC2QXB4Qlx_47: ;}
                  XC2QXB4Qce_40: ;}
                X60Qx_83 = nextRun_0_bufycwoyy1(w_6);
                if (!(X60Qx_83)) break;}}
            ;
            XC2QXB4Qlx_37: ;}}
        ;}}
    break;
    default:
    {
      {
        }}
    break;}
  return IL64(0);}
ErrorCode_0_sysvq0asl signedFold_0_fol00sf7x1(ReduceOp_0_opsouyxpu op_4, Walk_0_bufycwoyy1* w_7, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* x_6, NI64* z_5, NI64 zlen_2){
  switch ((*x_6).d_00.dtype_0){
    case IL64(1):
    {
      {
        NI8* xs_4 = rowOf_0_Ilbemjb_ariqv3zzs((&(*x_6).d_00.i8_0));
        NI8* ys_4 = rowOf_0_Ilbemjb_ariqv3zzs((&(*x_6).d_00.i8_0));
        NI8* os_1 = rowToWrite_0_Ihoqwip_ariqv3zzs((&(*x_6).d_00.i8_0));
        NI64 xlen_7 = len_0_Irgv38l1_ariqv3zzs((&(*x_6).d_00.i8_0));
        NI64 ylen_4 = len_0_Irgv38l1_ariqv3zzs((&(*x_6).d_00.i8_0));
        NI64 olen_4 = len_0_Irgv38l1_ariqv3zzs((&(*x_6).d_00.i8_0));
        switch (op_4){
          case IL64(0):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_0 = checkWalk_0_bufycwoyy1((&(*w_7)), xlen_7, zlen_2, ((NI64)IL64(9223372036854775807)));
              if  (X60QcanRaise_0) {
                return X60QcanRaise_0;}
              ;
              NB8 X60Qx_88 = nextRun_0_bufycwoyy1(w_7);
              if  (X60Qx_88) {
                while  (NIM_TRUE) {
                  {
                    NI64 i_25 = (*w_7).i_0;
                    NI64 si_17 = (*w_7).si_0;
                    NI64 last_13 = (*w_7).n_0;
                    NI64 k_20 = IL64(0);
                    if  ((*w_7).sj_0 == IL64(0)) {
                      {
                        NI64 total_12 = z_5[(*w_7).j_0];
                        if  (k_20 < last_13) {
                          while  (NIM_TRUE) {
                            {
                              total_12 = plusQpercentQ_3_sysvq0asl(total_12, ((NI64)xs_4[i_25]));
                              i_25 = ((NI64)(i_25 + si_17));
                              k_20 = ((NI64)(k_20 + IL64(1)));}
                            if (!(k_20 < last_13)) break;}}
                        ;
                        XC2QXB4Qlx_3: ;
                        z_5[(*w_7).j_0] = total_12;}}
                    else {
                      {
                        NI64 j_16 = (*w_7).j_0;
                        NI64 sj_13 = (*w_7).sj_0;
                        if  (k_20 < last_13) {
                          while  (NIM_TRUE) {
                            {
                              NI64 total_13 = z_5[j_16];
                              total_13 = plusQpercentQ_3_sysvq0asl(total_13, ((NI64)xs_4[i_25]));
                              z_5[j_16] = total_13;
                              i_25 = ((NI64)(i_25 + si_17));
                              j_16 = ((NI64)(j_16 + sj_13));
                              k_20 = ((NI64)(k_20 + IL64(1)));}
                            if (!(k_20 < last_13)) break;}}
                        ;
                        XC2QXB4Qlx_5: ;}}
                    ;}
                  X60Qx_88 = nextRun_0_bufycwoyy1(w_7);
                  if (!(X60Qx_88)) break;}}
              ;
              XC2QXB4Qlx_1: ;}}
          break;
          case IL64(1):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_1 = checkWalk_0_bufycwoyy1((&(*w_7)), xlen_7, zlen_2, ((NI64)IL64(9223372036854775807)));
              if  (X60QcanRaise_1) {
                return X60QcanRaise_1;}
              ;
              NB8 X60Qx_89 = nextRun_0_bufycwoyy1(w_7);
              if  (X60Qx_89) {
                while  (NIM_TRUE) {
                  {
                    NI64 i_26 = (*w_7).i_0;
                    NI64 si_18 = (*w_7).si_0;
                    NI64 last_14 = (*w_7).n_0;
                    NI64 k_21 = IL64(0);
                    if  ((*w_7).sj_0 == IL64(0)) {
                      {
                        NI64 total_14 = z_5[(*w_7).j_0];
                        if  (k_21 < last_14) {
                          while  (NIM_TRUE) {
                            {
                              total_14 = starQpercentQ_3_sysvq0asl(total_14, ((NI64)xs_4[i_26]));
                              i_26 = ((NI64)(i_26 + si_18));
                              k_21 = ((NI64)(k_21 + IL64(1)));}
                            if (!(k_21 < last_14)) break;}}
                        ;
                        XC2QXB4Qlx_9: ;
                        z_5[(*w_7).j_0] = total_14;}}
                    else {
                      {
                        NI64 j_17 = (*w_7).j_0;
                        NI64 sj_14 = (*w_7).sj_0;
                        if  (k_21 < last_14) {
                          while  (NIM_TRUE) {
                            {
                              NI64 total_15 = z_5[j_17];
                              total_15 = starQpercentQ_3_sysvq0asl(total_15, ((NI64)xs_4[i_26]));
                              z_5[j_17] = total_15;
                              i_26 = ((NI64)(i_26 + si_18));
                              j_17 = ((NI64)(j_17 + sj_14));
                              k_21 = ((NI64)(k_21 + IL64(1)));}
                            if (!(k_21 < last_14)) break;}}
                        ;
                        XC2QXB4Qlx_11: ;}}
                    ;}
                  X60Qx_89 = nextRun_0_bufycwoyy1(w_7);
                  if (!(X60Qx_89)) break;}}
              ;
              XC2QXB4Qlx_7: ;}}
          break;
          case IL64(4):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_2 = checkWalk_0_bufycwoyy1((&(*w_7)), xlen_7, zlen_2, ((NI64)IL64(9223372036854775807)));
              if  (X60QcanRaise_2) {
                return X60QcanRaise_2;}
              ;
              NB8 X60Qx_90 = nextRun_0_bufycwoyy1(w_7);
              if  (X60Qx_90) {
                while  (NIM_TRUE) {
                  {
                    if  ((!((*w_7).sj_0 == IL64(0)))) {
                      goto XC2QXB4Qcl_17;}
                    ;
                    XC2QXB4Qcz_18: ;
                    if  ((!((*w_7).si_0 == IL64(1)))) {
                      goto XC2QXB4Qcl_17;}
                    ;
                    XC2QXB4Qct_15: ;
                    {
                      NI64 total_16 = z_5[(*w_7).j_0];
                      NI64 last_15 = ((NI64)((*w_7).i_0 + (*w_7).n_0));
                      NI64 at_59 = (*w_7).i_0;
                      if  (at_59 < last_15) {
                        while  (NIM_TRUE) {
                          {
                            NI64 start_7 = at_59;
                            NI64 stop_5 = min_3_sysvq0asl(((NI64)(start_7 + IL64(128))), last_15);
                            NU8 yes_10 = ((NU8)0ull);
                            NI64 i_27 = start_7;
                            if  (i_27 < stop_5) {
                              while  (NIM_TRUE) {
                                {
                                  NU8 X60Qx_91;
                                  if  ((!(xs_4[i_27] == ((NI8)IL64(0))))) {
                                    {
                                      X60Qx_91 = ((NU8)1ull);}}
                                  else {
                                    {
                                      X60Qx_91 = ((NU8)0ull);}}
                                  ;
                                  yes_10 = ((NU8)(yes_10 + X60Qx_91));
                                  i_27 = ((NI64)(i_27 + IL64(1)));}
                                if (!(i_27 < stop_5)) break;}}
                            ;
                            XC2QXB4Qlx_21: ;
                            at_59 = stop_5;
                            if  (IL64(4) == IL64(0)) {
                              {
                                total_16 = ((NI64)(total_16 + ((NI64)yes_10)));}}
                            else {
                              {
                                if  (IL64(4) == IL64(4)) {
                                  {
                                    if  (((NU8)0ull) < yes_10) {
                                      {
                                        total_16 = ((NI64)IL64(1));
                                        at_59 = last_15;}}
                                    ;}}
                                else {
                                  {
                                    if  (((NI64)yes_10) < ((NI64)(stop_5 - start_7))) {
                                      {
                                        total_16 = ((NI64)IL64(0));
                                        at_59 = last_15;}}
                                    ;}}
                                ;}}
                            ;}
                          if (!(at_59 < last_15)) break;}}
                      ;
                      XC2QXB4Qlx_19: ;
                      z_5[(*w_7).j_0] = total_16;}
                    goto XC2QXB4Qce_16;
                    XC2QXB4Qcl_17: ;
                    {
                      NI64 i_28 = (*w_7).i_0;
                      NI64 j_18 = (*w_7).j_0;
                      NI64 si_19 = (*w_7).si_0;
                      NI64 sj_15 = (*w_7).sj_0;
                      NI64 last_16 = (*w_7).n_0;
                      NI64 k_22 = IL64(0);
                      if  (k_22 < last_16) {
                        while  (NIM_TRUE) {
                          {
                            NB8 yes_11 = (!(xs_4[i_28] == ((NI8)IL64(0))));
                            if  (IL64(4) == IL64(0)) {
                              {
                                NI64 X60Qx_92;
                                if  (yes_11) {
                                  {
                                    X60Qx_92 = ((NI64)IL64(1));}}
                                else {
                                  {
                                    X60Qx_92 = ((NI64)IL64(0));}}
                                ;
                                z_5[j_18] = ((NI64)(z_5[j_18] + X60Qx_92));}}
                            else {
                              {
                                if  (IL64(4) == IL64(4)) {
                                  {
                                    NI64 X60Qx_93;
                                    if  (yes_11) {
                                      {
                                        X60Qx_93 = ((NI64)IL64(1));}}
                                    else {
                                      {
                                        X60Qx_93 = z_5[j_18];}}
                                    ;
                                    z_5[j_18] = X60Qx_93;}}
                                else {
                                  {
                                    NI64 X60Qx_94;
                                    if  (yes_11) {
                                      {
                                        X60Qx_94 = z_5[j_18];}}
                                    else {
                                      {
                                        X60Qx_94 = ((NI64)IL64(0));}}
                                    ;
                                    z_5[j_18] = X60Qx_94;}}
                                ;}}
                            ;
                            i_28 = ((NI64)(i_28 + si_19));
                            j_18 = ((NI64)(j_18 + sj_15));
                            k_22 = ((NI64)(k_22 + IL64(1)));}
                          if (!(k_22 < last_16)) break;}}
                      ;
                      XC2QXB4Qlx_23: ;}
                    XC2QXB4Qce_16: ;}
                  X60Qx_90 = nextRun_0_bufycwoyy1(w_7);
                  if (!(X60Qx_90)) break;}}
              ;
              XC2QXB4Qlx_13: ;}}
          break;
          case IL64(5):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_3 = checkWalk_0_bufycwoyy1((&(*w_7)), xlen_7, zlen_2, ((NI64)IL64(9223372036854775807)));
              if  (X60QcanRaise_3) {
                return X60QcanRaise_3;}
              ;
              NB8 X60Qx_95 = nextRun_0_bufycwoyy1(w_7);
              if  (X60Qx_95) {
                while  (NIM_TRUE) {
                  {
                    if  ((!((*w_7).sj_0 == IL64(0)))) {
                      goto XC2QXB4Qcl_29;}
                    ;
                    XC2QXB4Qcz_30: ;
                    if  ((!((*w_7).si_0 == IL64(1)))) {
                      goto XC2QXB4Qcl_29;}
                    ;
                    XC2QXB4Qct_27: ;
                    {
                      NI64 total_17 = z_5[(*w_7).j_0];
                      NI64 last_17 = ((NI64)((*w_7).i_0 + (*w_7).n_0));
                      NI64 at_60 = (*w_7).i_0;
                      if  (at_60 < last_17) {
                        while  (NIM_TRUE) {
                          {
                            NI64 start_8 = at_60;
                            NI64 stop_6 = min_3_sysvq0asl(((NI64)(start_8 + IL64(128))), last_17);
                            NU8 yes_12 = ((NU8)0ull);
                            NI64 i_29 = start_8;
                            if  (i_29 < stop_6) {
                              while  (NIM_TRUE) {
                                {
                                  NU8 X60Qx_96;
                                  if  ((!(xs_4[i_29] == ((NI8)IL64(0))))) {
                                    {
                                      X60Qx_96 = ((NU8)1ull);}}
                                  else {
                                    {
                                      X60Qx_96 = ((NU8)0ull);}}
                                  ;
                                  yes_12 = ((NU8)(yes_12 + X60Qx_96));
                                  i_29 = ((NI64)(i_29 + IL64(1)));}
                                if (!(i_29 < stop_6)) break;}}
                            ;
                            XC2QXB4Qlx_33: ;
                            at_60 = stop_6;
                            if  (IL64(5) == IL64(0)) {
                              {
                                total_17 = ((NI64)(total_17 + ((NI64)yes_12)));}}
                            else {
                              {
                                if  (IL64(5) == IL64(4)) {
                                  {
                                    if  (((NU8)0ull) < yes_12) {
                                      {
                                        total_17 = ((NI64)IL64(1));
                                        at_60 = last_17;}}
                                    ;}}
                                else {
                                  {
                                    if  (((NI64)yes_12) < ((NI64)(stop_6 - start_8))) {
                                      {
                                        total_17 = ((NI64)IL64(0));
                                        at_60 = last_17;}}
                                    ;}}
                                ;}}
                            ;}
                          if (!(at_60 < last_17)) break;}}
                      ;
                      XC2QXB4Qlx_31: ;
                      z_5[(*w_7).j_0] = total_17;}
                    goto XC2QXB4Qce_28;
                    XC2QXB4Qcl_29: ;
                    {
                      NI64 i_30 = (*w_7).i_0;
                      NI64 j_19 = (*w_7).j_0;
                      NI64 si_20 = (*w_7).si_0;
                      NI64 sj_16 = (*w_7).sj_0;
                      NI64 last_18 = (*w_7).n_0;
                      NI64 k_23 = IL64(0);
                      if  (k_23 < last_18) {
                        while  (NIM_TRUE) {
                          {
                            NB8 yes_13 = (!(xs_4[i_30] == ((NI8)IL64(0))));
                            if  (IL64(5) == IL64(0)) {
                              {
                                NI64 X60Qx_97;
                                if  (yes_13) {
                                  {
                                    X60Qx_97 = ((NI64)IL64(1));}}
                                else {
                                  {
                                    X60Qx_97 = ((NI64)IL64(0));}}
                                ;
                                z_5[j_19] = ((NI64)(z_5[j_19] + X60Qx_97));}}
                            else {
                              {
                                if  (IL64(5) == IL64(4)) {
                                  {
                                    NI64 X60Qx_98;
                                    if  (yes_13) {
                                      {
                                        X60Qx_98 = ((NI64)IL64(1));}}
                                    else {
                                      {
                                        X60Qx_98 = z_5[j_19];}}
                                    ;
                                    z_5[j_19] = X60Qx_98;}}
                                else {
                                  {
                                    NI64 X60Qx_99;
                                    if  (yes_13) {
                                      {
                                        X60Qx_99 = z_5[j_19];}}
                                    else {
                                      {
                                        X60Qx_99 = ((NI64)IL64(0));}}
                                    ;
                                    z_5[j_19] = X60Qx_99;}}
                                ;}}
                            ;
                            i_30 = ((NI64)(i_30 + si_20));
                            j_19 = ((NI64)(j_19 + sj_16));
                            k_23 = ((NI64)(k_23 + IL64(1)));}
                          if (!(k_23 < last_18)) break;}}
                      ;
                      XC2QXB4Qlx_35: ;}
                    XC2QXB4Qce_28: ;}
                  X60Qx_95 = nextRun_0_bufycwoyy1(w_7);
                  if (!(X60Qx_95)) break;}}
              ;
              XC2QXB4Qlx_25: ;}}
          break;
          default:
          {
            {
              }}
          break;}}}
    break;
    case IL64(2):
    {
      {
        NI16* xs_5 = rowOf_0_I342s3j_ariqv3zzs((&(*x_6).d_00.i16_0));
        NI16* ys_5 = rowOf_0_I342s3j_ariqv3zzs((&(*x_6).d_00.i16_0));
        NI16* os_2 = rowToWrite_0_Iazl6ii_ariqv3zzs((&(*x_6).d_00.i16_0));
        NI64 xlen_8 = len_0_Izhjagx_ariqv3zzs((&(*x_6).d_00.i16_0));
        NI64 ylen_5 = len_0_Izhjagx_ariqv3zzs((&(*x_6).d_00.i16_0));
        NI64 olen_5 = len_0_Izhjagx_ariqv3zzs((&(*x_6).d_00.i16_0));
        switch (op_4){
          case IL64(0):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_4 = checkWalk_0_bufycwoyy1((&(*w_7)), xlen_8, zlen_2, ((NI64)IL64(9223372036854775807)));
              if  (X60QcanRaise_4) {
                return X60QcanRaise_4;}
              ;
              NB8 X60Qx_100 = nextRun_0_bufycwoyy1(w_7);
              if  (X60Qx_100) {
                while  (NIM_TRUE) {
                  {
                    NI64 i_31 = (*w_7).i_0;
                    NI64 si_21 = (*w_7).si_0;
                    NI64 last_19 = (*w_7).n_0;
                    NI64 k_24 = IL64(0);
                    if  ((*w_7).sj_0 == IL64(0)) {
                      {
                        NI64 total_18 = z_5[(*w_7).j_0];
                        if  (k_24 < last_19) {
                          while  (NIM_TRUE) {
                            {
                              total_18 = plusQpercentQ_3_sysvq0asl(total_18, ((NI64)xs_5[i_31]));
                              i_31 = ((NI64)(i_31 + si_21));
                              k_24 = ((NI64)(k_24 + IL64(1)));}
                            if (!(k_24 < last_19)) break;}}
                        ;
                        XC2QXB4Qlx_39: ;
                        z_5[(*w_7).j_0] = total_18;}}
                    else {
                      {
                        NI64 j_20 = (*w_7).j_0;
                        NI64 sj_17 = (*w_7).sj_0;
                        if  (k_24 < last_19) {
                          while  (NIM_TRUE) {
                            {
                              NI64 total_19 = z_5[j_20];
                              total_19 = plusQpercentQ_3_sysvq0asl(total_19, ((NI64)xs_5[i_31]));
                              z_5[j_20] = total_19;
                              i_31 = ((NI64)(i_31 + si_21));
                              j_20 = ((NI64)(j_20 + sj_17));
                              k_24 = ((NI64)(k_24 + IL64(1)));}
                            if (!(k_24 < last_19)) break;}}
                        ;
                        XC2QXB4Qlx_41: ;}}
                    ;}
                  X60Qx_100 = nextRun_0_bufycwoyy1(w_7);
                  if (!(X60Qx_100)) break;}}
              ;
              XC2QXB4Qlx_37: ;}}
          break;
          case IL64(1):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_5 = checkWalk_0_bufycwoyy1((&(*w_7)), xlen_8, zlen_2, ((NI64)IL64(9223372036854775807)));
              if  (X60QcanRaise_5) {
                return X60QcanRaise_5;}
              ;
              NB8 X60Qx_101 = nextRun_0_bufycwoyy1(w_7);
              if  (X60Qx_101) {
                while  (NIM_TRUE) {
                  {
                    NI64 i_32 = (*w_7).i_0;
                    NI64 si_22 = (*w_7).si_0;
                    NI64 last_20 = (*w_7).n_0;
                    NI64 k_25 = IL64(0);
                    if  ((*w_7).sj_0 == IL64(0)) {
                      {
                        NI64 total_20 = z_5[(*w_7).j_0];
                        if  (k_25 < last_20) {
                          while  (NIM_TRUE) {
                            {
                              total_20 = starQpercentQ_3_sysvq0asl(total_20, ((NI64)xs_5[i_32]));
                              i_32 = ((NI64)(i_32 + si_22));
                              k_25 = ((NI64)(k_25 + IL64(1)));}
                            if (!(k_25 < last_20)) break;}}
                        ;
                        XC2QXB4Qlx_45: ;
                        z_5[(*w_7).j_0] = total_20;}}
                    else {
                      {
                        NI64 j_21 = (*w_7).j_0;
                        NI64 sj_18 = (*w_7).sj_0;
                        if  (k_25 < last_20) {
                          while  (NIM_TRUE) {
                            {
                              NI64 total_21 = z_5[j_21];
                              total_21 = starQpercentQ_3_sysvq0asl(total_21, ((NI64)xs_5[i_32]));
                              z_5[j_21] = total_21;
                              i_32 = ((NI64)(i_32 + si_22));
                              j_21 = ((NI64)(j_21 + sj_18));
                              k_25 = ((NI64)(k_25 + IL64(1)));}
                            if (!(k_25 < last_20)) break;}}
                        ;
                        XC2QXB4Qlx_47: ;}}
                    ;}
                  X60Qx_101 = nextRun_0_bufycwoyy1(w_7);
                  if (!(X60Qx_101)) break;}}
              ;
              XC2QXB4Qlx_43: ;}}
          break;
          case IL64(4):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_6 = checkWalk_0_bufycwoyy1((&(*w_7)), xlen_8, zlen_2, ((NI64)IL64(9223372036854775807)));
              if  (X60QcanRaise_6) {
                return X60QcanRaise_6;}
              ;
              NB8 X60Qx_102 = nextRun_0_bufycwoyy1(w_7);
              if  (X60Qx_102) {
                while  (NIM_TRUE) {
                  {
                    if  ((!((*w_7).sj_0 == IL64(0)))) {
                      goto XC2QXB4Qcl_53;}
                    ;
                    XC2QXB4Qcz_54: ;
                    if  ((!((*w_7).si_0 == IL64(1)))) {
                      goto XC2QXB4Qcl_53;}
                    ;
                    XC2QXB4Qct_51: ;
                    {
                      NI64 total_22 = z_5[(*w_7).j_0];
                      NI64 last_21 = ((NI64)((*w_7).i_0 + (*w_7).n_0));
                      NI64 at_61 = (*w_7).i_0;
                      if  (at_61 < last_21) {
                        while  (NIM_TRUE) {
                          {
                            NI64 start_9 = at_61;
                            NI64 stop_7 = min_3_sysvq0asl(((NI64)(start_9 + IL64(128))), last_21);
                            NU8 yes_14 = ((NU8)0ull);
                            NI64 i_33 = start_9;
                            if  (i_33 < stop_7) {
                              while  (NIM_TRUE) {
                                {
                                  NU8 X60Qx_103;
                                  if  ((!(xs_5[i_33] == ((NI16)IL64(0))))) {
                                    {
                                      X60Qx_103 = ((NU8)1ull);}}
                                  else {
                                    {
                                      X60Qx_103 = ((NU8)0ull);}}
                                  ;
                                  yes_14 = ((NU8)(yes_14 + X60Qx_103));
                                  i_33 = ((NI64)(i_33 + IL64(1)));}
                                if (!(i_33 < stop_7)) break;}}
                            ;
                            XC2QXB4Qlx_57: ;
                            at_61 = stop_7;
                            if  (IL64(4) == IL64(0)) {
                              {
                                total_22 = ((NI64)(total_22 + ((NI64)yes_14)));}}
                            else {
                              {
                                if  (IL64(4) == IL64(4)) {
                                  {
                                    if  (((NU8)0ull) < yes_14) {
                                      {
                                        total_22 = ((NI64)IL64(1));
                                        at_61 = last_21;}}
                                    ;}}
                                else {
                                  {
                                    if  (((NI64)yes_14) < ((NI64)(stop_7 - start_9))) {
                                      {
                                        total_22 = ((NI64)IL64(0));
                                        at_61 = last_21;}}
                                    ;}}
                                ;}}
                            ;}
                          if (!(at_61 < last_21)) break;}}
                      ;
                      XC2QXB4Qlx_55: ;
                      z_5[(*w_7).j_0] = total_22;}
                    goto XC2QXB4Qce_52;
                    XC2QXB4Qcl_53: ;
                    {
                      NI64 i_34 = (*w_7).i_0;
                      NI64 j_22 = (*w_7).j_0;
                      NI64 si_23 = (*w_7).si_0;
                      NI64 sj_19 = (*w_7).sj_0;
                      NI64 last_22 = (*w_7).n_0;
                      NI64 k_26 = IL64(0);
                      if  (k_26 < last_22) {
                        while  (NIM_TRUE) {
                          {
                            NB8 yes_15 = (!(xs_5[i_34] == ((NI16)IL64(0))));
                            if  (IL64(4) == IL64(0)) {
                              {
                                NI64 X60Qx_104;
                                if  (yes_15) {
                                  {
                                    X60Qx_104 = ((NI64)IL64(1));}}
                                else {
                                  {
                                    X60Qx_104 = ((NI64)IL64(0));}}
                                ;
                                z_5[j_22] = ((NI64)(z_5[j_22] + X60Qx_104));}}
                            else {
                              {
                                if  (IL64(4) == IL64(4)) {
                                  {
                                    NI64 X60Qx_105;
                                    if  (yes_15) {
                                      {
                                        X60Qx_105 = ((NI64)IL64(1));}}
                                    else {
                                      {
                                        X60Qx_105 = z_5[j_22];}}
                                    ;
                                    z_5[j_22] = X60Qx_105;}}
                                else {
                                  {
                                    NI64 X60Qx_106;
                                    if  (yes_15) {
                                      {
                                        X60Qx_106 = z_5[j_22];}}
                                    else {
                                      {
                                        X60Qx_106 = ((NI64)IL64(0));}}
                                    ;
                                    z_5[j_22] = X60Qx_106;}}
                                ;}}
                            ;
                            i_34 = ((NI64)(i_34 + si_23));
                            j_22 = ((NI64)(j_22 + sj_19));
                            k_26 = ((NI64)(k_26 + IL64(1)));}
                          if (!(k_26 < last_22)) break;}}
                      ;
                      XC2QXB4Qlx_59: ;}
                    XC2QXB4Qce_52: ;}
                  X60Qx_102 = nextRun_0_bufycwoyy1(w_7);
                  if (!(X60Qx_102)) break;}}
              ;
              XC2QXB4Qlx_49: ;}}
          break;
          case IL64(5):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_7 = checkWalk_0_bufycwoyy1((&(*w_7)), xlen_8, zlen_2, ((NI64)IL64(9223372036854775807)));
              if  (X60QcanRaise_7) {
                return X60QcanRaise_7;}
              ;
              NB8 X60Qx_107 = nextRun_0_bufycwoyy1(w_7);
              if  (X60Qx_107) {
                while  (NIM_TRUE) {
                  {
                    if  ((!((*w_7).sj_0 == IL64(0)))) {
                      goto XC2QXB4Qcl_65;}
                    ;
                    XC2QXB4Qcz_66: ;
                    if  ((!((*w_7).si_0 == IL64(1)))) {
                      goto XC2QXB4Qcl_65;}
                    ;
                    XC2QXB4Qct_63: ;
                    {
                      NI64 total_23 = z_5[(*w_7).j_0];
                      NI64 last_23 = ((NI64)((*w_7).i_0 + (*w_7).n_0));
                      NI64 at_62 = (*w_7).i_0;
                      if  (at_62 < last_23) {
                        while  (NIM_TRUE) {
                          {
                            NI64 start_10 = at_62;
                            NI64 stop_8 = min_3_sysvq0asl(((NI64)(start_10 + IL64(128))), last_23);
                            NU8 yes_16 = ((NU8)0ull);
                            NI64 i_35 = start_10;
                            if  (i_35 < stop_8) {
                              while  (NIM_TRUE) {
                                {
                                  NU8 X60Qx_108;
                                  if  ((!(xs_5[i_35] == ((NI16)IL64(0))))) {
                                    {
                                      X60Qx_108 = ((NU8)1ull);}}
                                  else {
                                    {
                                      X60Qx_108 = ((NU8)0ull);}}
                                  ;
                                  yes_16 = ((NU8)(yes_16 + X60Qx_108));
                                  i_35 = ((NI64)(i_35 + IL64(1)));}
                                if (!(i_35 < stop_8)) break;}}
                            ;
                            XC2QXB4Qlx_69: ;
                            at_62 = stop_8;
                            if  (IL64(5) == IL64(0)) {
                              {
                                total_23 = ((NI64)(total_23 + ((NI64)yes_16)));}}
                            else {
                              {
                                if  (IL64(5) == IL64(4)) {
                                  {
                                    if  (((NU8)0ull) < yes_16) {
                                      {
                                        total_23 = ((NI64)IL64(1));
                                        at_62 = last_23;}}
                                    ;}}
                                else {
                                  {
                                    if  (((NI64)yes_16) < ((NI64)(stop_8 - start_10))) {
                                      {
                                        total_23 = ((NI64)IL64(0));
                                        at_62 = last_23;}}
                                    ;}}
                                ;}}
                            ;}
                          if (!(at_62 < last_23)) break;}}
                      ;
                      XC2QXB4Qlx_67: ;
                      z_5[(*w_7).j_0] = total_23;}
                    goto XC2QXB4Qce_64;
                    XC2QXB4Qcl_65: ;
                    {
                      NI64 i_36 = (*w_7).i_0;
                      NI64 j_23 = (*w_7).j_0;
                      NI64 si_24 = (*w_7).si_0;
                      NI64 sj_20 = (*w_7).sj_0;
                      NI64 last_24 = (*w_7).n_0;
                      NI64 k_27 = IL64(0);
                      if  (k_27 < last_24) {
                        while  (NIM_TRUE) {
                          {
                            NB8 yes_17 = (!(xs_5[i_36] == ((NI16)IL64(0))));
                            if  (IL64(5) == IL64(0)) {
                              {
                                NI64 X60Qx_109;
                                if  (yes_17) {
                                  {
                                    X60Qx_109 = ((NI64)IL64(1));}}
                                else {
                                  {
                                    X60Qx_109 = ((NI64)IL64(0));}}
                                ;
                                z_5[j_23] = ((NI64)(z_5[j_23] + X60Qx_109));}}
                            else {
                              {
                                if  (IL64(5) == IL64(4)) {
                                  {
                                    NI64 X60Qx_110;
                                    if  (yes_17) {
                                      {
                                        X60Qx_110 = ((NI64)IL64(1));}}
                                    else {
                                      {
                                        X60Qx_110 = z_5[j_23];}}
                                    ;
                                    z_5[j_23] = X60Qx_110;}}
                                else {
                                  {
                                    NI64 X60Qx_111;
                                    if  (yes_17) {
                                      {
                                        X60Qx_111 = z_5[j_23];}}
                                    else {
                                      {
                                        X60Qx_111 = ((NI64)IL64(0));}}
                                    ;
                                    z_5[j_23] = X60Qx_111;}}
                                ;}}
                            ;
                            i_36 = ((NI64)(i_36 + si_24));
                            j_23 = ((NI64)(j_23 + sj_20));
                            k_27 = ((NI64)(k_27 + IL64(1)));}
                          if (!(k_27 < last_24)) break;}}
                      ;
                      XC2QXB4Qlx_71: ;}
                    XC2QXB4Qce_64: ;}
                  X60Qx_107 = nextRun_0_bufycwoyy1(w_7);
                  if (!(X60Qx_107)) break;}}
              ;
              XC2QXB4Qlx_61: ;}}
          break;
          default:
          {
            {
              }}
          break;}}}
    break;
    case IL64(3):
    {
      {
        NI32* xs_6 = rowOf_0_Ic4kp3p_ariqv3zzs((&(*x_6).d_00.i32_0));
        NI32* ys_6 = rowOf_0_Ic4kp3p_ariqv3zzs((&(*x_6).d_00.i32_0));
        NI32* os_3 = rowToWrite_0_Ihvylob1_ariqv3zzs((&(*x_6).d_00.i32_0));
        NI64 xlen_9 = len_0_Icz75x61_ariqv3zzs((&(*x_6).d_00.i32_0));
        NI64 ylen_6 = len_0_Icz75x61_ariqv3zzs((&(*x_6).d_00.i32_0));
        NI64 olen_6 = len_0_Icz75x61_ariqv3zzs((&(*x_6).d_00.i32_0));
        switch (op_4){
          case IL64(0):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_8 = checkWalk_0_bufycwoyy1((&(*w_7)), xlen_9, zlen_2, ((NI64)IL64(9223372036854775807)));
              if  (X60QcanRaise_8) {
                return X60QcanRaise_8;}
              ;
              NB8 X60Qx_112 = nextRun_0_bufycwoyy1(w_7);
              if  (X60Qx_112) {
                while  (NIM_TRUE) {
                  {
                    NI64 i_37 = (*w_7).i_0;
                    NI64 si_25 = (*w_7).si_0;
                    NI64 last_25 = (*w_7).n_0;
                    NI64 k_28 = IL64(0);
                    if  ((*w_7).sj_0 == IL64(0)) {
                      {
                        NI64 total_24 = z_5[(*w_7).j_0];
                        if  (k_28 < last_25) {
                          while  (NIM_TRUE) {
                            {
                              total_24 = plusQpercentQ_3_sysvq0asl(total_24, ((NI64)xs_6[i_37]));
                              i_37 = ((NI64)(i_37 + si_25));
                              k_28 = ((NI64)(k_28 + IL64(1)));}
                            if (!(k_28 < last_25)) break;}}
                        ;
                        XC2QXB4Qlx_75: ;
                        z_5[(*w_7).j_0] = total_24;}}
                    else {
                      {
                        NI64 j_24 = (*w_7).j_0;
                        NI64 sj_21 = (*w_7).sj_0;
                        if  (k_28 < last_25) {
                          while  (NIM_TRUE) {
                            {
                              NI64 total_25 = z_5[j_24];
                              total_25 = plusQpercentQ_3_sysvq0asl(total_25, ((NI64)xs_6[i_37]));
                              z_5[j_24] = total_25;
                              i_37 = ((NI64)(i_37 + si_25));
                              j_24 = ((NI64)(j_24 + sj_21));
                              k_28 = ((NI64)(k_28 + IL64(1)));}
                            if (!(k_28 < last_25)) break;}}
                        ;
                        XC2QXB4Qlx_77: ;}}
                    ;}
                  X60Qx_112 = nextRun_0_bufycwoyy1(w_7);
                  if (!(X60Qx_112)) break;}}
              ;
              XC2QXB4Qlx_73: ;}}
          break;
          case IL64(1):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_9 = checkWalk_0_bufycwoyy1((&(*w_7)), xlen_9, zlen_2, ((NI64)IL64(9223372036854775807)));
              if  (X60QcanRaise_9) {
                return X60QcanRaise_9;}
              ;
              NB8 X60Qx_113 = nextRun_0_bufycwoyy1(w_7);
              if  (X60Qx_113) {
                while  (NIM_TRUE) {
                  {
                    NI64 i_38 = (*w_7).i_0;
                    NI64 si_26 = (*w_7).si_0;
                    NI64 last_26 = (*w_7).n_0;
                    NI64 k_29 = IL64(0);
                    if  ((*w_7).sj_0 == IL64(0)) {
                      {
                        NI64 total_26 = z_5[(*w_7).j_0];
                        if  (k_29 < last_26) {
                          while  (NIM_TRUE) {
                            {
                              total_26 = starQpercentQ_3_sysvq0asl(total_26, ((NI64)xs_6[i_38]));
                              i_38 = ((NI64)(i_38 + si_26));
                              k_29 = ((NI64)(k_29 + IL64(1)));}
                            if (!(k_29 < last_26)) break;}}
                        ;
                        XC2QXB4Qlx_81: ;
                        z_5[(*w_7).j_0] = total_26;}}
                    else {
                      {
                        NI64 j_25 = (*w_7).j_0;
                        NI64 sj_22 = (*w_7).sj_0;
                        if  (k_29 < last_26) {
                          while  (NIM_TRUE) {
                            {
                              NI64 total_27 = z_5[j_25];
                              total_27 = starQpercentQ_3_sysvq0asl(total_27, ((NI64)xs_6[i_38]));
                              z_5[j_25] = total_27;
                              i_38 = ((NI64)(i_38 + si_26));
                              j_25 = ((NI64)(j_25 + sj_22));
                              k_29 = ((NI64)(k_29 + IL64(1)));}
                            if (!(k_29 < last_26)) break;}}
                        ;
                        XC2QXB4Qlx_83: ;}}
                    ;}
                  X60Qx_113 = nextRun_0_bufycwoyy1(w_7);
                  if (!(X60Qx_113)) break;}}
              ;
              XC2QXB4Qlx_79: ;}}
          break;
          case IL64(4):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_10 = checkWalk_0_bufycwoyy1((&(*w_7)), xlen_9, zlen_2, ((NI64)IL64(9223372036854775807)));
              if  (X60QcanRaise_10) {
                return X60QcanRaise_10;}
              ;
              NB8 X60Qx_114 = nextRun_0_bufycwoyy1(w_7);
              if  (X60Qx_114) {
                while  (NIM_TRUE) {
                  {
                    if  ((!((*w_7).sj_0 == IL64(0)))) {
                      goto XC2QXB4Qcl_89;}
                    ;
                    XC2QXB4Qcz_90: ;
                    if  ((!((*w_7).si_0 == IL64(1)))) {
                      goto XC2QXB4Qcl_89;}
                    ;
                    XC2QXB4Qct_87: ;
                    {
                      NI64 total_28 = z_5[(*w_7).j_0];
                      NI64 last_27 = ((NI64)((*w_7).i_0 + (*w_7).n_0));
                      NI64 at_63 = (*w_7).i_0;
                      if  (at_63 < last_27) {
                        while  (NIM_TRUE) {
                          {
                            NI64 start_11 = at_63;
                            NI64 stop_9 = min_3_sysvq0asl(((NI64)(start_11 + IL64(128))), last_27);
                            NU8 yes_18 = ((NU8)0ull);
                            NI64 i_39 = start_11;
                            if  (i_39 < stop_9) {
                              while  (NIM_TRUE) {
                                {
                                  NU8 X60Qx_115;
                                  if  ((!(xs_6[i_39] == ((NI32)IL64(0))))) {
                                    {
                                      X60Qx_115 = ((NU8)1ull);}}
                                  else {
                                    {
                                      X60Qx_115 = ((NU8)0ull);}}
                                  ;
                                  yes_18 = ((NU8)(yes_18 + X60Qx_115));
                                  i_39 = ((NI64)(i_39 + IL64(1)));}
                                if (!(i_39 < stop_9)) break;}}
                            ;
                            XC2QXB4Qlx_93: ;
                            at_63 = stop_9;
                            if  (IL64(4) == IL64(0)) {
                              {
                                total_28 = ((NI64)(total_28 + ((NI64)yes_18)));}}
                            else {
                              {
                                if  (IL64(4) == IL64(4)) {
                                  {
                                    if  (((NU8)0ull) < yes_18) {
                                      {
                                        total_28 = ((NI64)IL64(1));
                                        at_63 = last_27;}}
                                    ;}}
                                else {
                                  {
                                    if  (((NI64)yes_18) < ((NI64)(stop_9 - start_11))) {
                                      {
                                        total_28 = ((NI64)IL64(0));
                                        at_63 = last_27;}}
                                    ;}}
                                ;}}
                            ;}
                          if (!(at_63 < last_27)) break;}}
                      ;
                      XC2QXB4Qlx_91: ;
                      z_5[(*w_7).j_0] = total_28;}
                    goto XC2QXB4Qce_88;
                    XC2QXB4Qcl_89: ;
                    {
                      NI64 i_40 = (*w_7).i_0;
                      NI64 j_26 = (*w_7).j_0;
                      NI64 si_27 = (*w_7).si_0;
                      NI64 sj_23 = (*w_7).sj_0;
                      NI64 last_28 = (*w_7).n_0;
                      NI64 k_30 = IL64(0);
                      if  (k_30 < last_28) {
                        while  (NIM_TRUE) {
                          {
                            NB8 yes_19 = (!(xs_6[i_40] == ((NI32)IL64(0))));
                            if  (IL64(4) == IL64(0)) {
                              {
                                NI64 X60Qx_116;
                                if  (yes_19) {
                                  {
                                    X60Qx_116 = ((NI64)IL64(1));}}
                                else {
                                  {
                                    X60Qx_116 = ((NI64)IL64(0));}}
                                ;
                                z_5[j_26] = ((NI64)(z_5[j_26] + X60Qx_116));}}
                            else {
                              {
                                if  (IL64(4) == IL64(4)) {
                                  {
                                    NI64 X60Qx_117;
                                    if  (yes_19) {
                                      {
                                        X60Qx_117 = ((NI64)IL64(1));}}
                                    else {
                                      {
                                        X60Qx_117 = z_5[j_26];}}
                                    ;
                                    z_5[j_26] = X60Qx_117;}}
                                else {
                                  {
                                    NI64 X60Qx_118;
                                    if  (yes_19) {
                                      {
                                        X60Qx_118 = z_5[j_26];}}
                                    else {
                                      {
                                        X60Qx_118 = ((NI64)IL64(0));}}
                                    ;
                                    z_5[j_26] = X60Qx_118;}}
                                ;}}
                            ;
                            i_40 = ((NI64)(i_40 + si_27));
                            j_26 = ((NI64)(j_26 + sj_23));
                            k_30 = ((NI64)(k_30 + IL64(1)));}
                          if (!(k_30 < last_28)) break;}}
                      ;
                      XC2QXB4Qlx_95: ;}
                    XC2QXB4Qce_88: ;}
                  X60Qx_114 = nextRun_0_bufycwoyy1(w_7);
                  if (!(X60Qx_114)) break;}}
              ;
              XC2QXB4Qlx_85: ;}}
          break;
          case IL64(5):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_11 = checkWalk_0_bufycwoyy1((&(*w_7)), xlen_9, zlen_2, ((NI64)IL64(9223372036854775807)));
              if  (X60QcanRaise_11) {
                return X60QcanRaise_11;}
              ;
              NB8 X60Qx_119 = nextRun_0_bufycwoyy1(w_7);
              if  (X60Qx_119) {
                while  (NIM_TRUE) {
                  {
                    if  ((!((*w_7).sj_0 == IL64(0)))) {
                      goto XC2QXB4Qcl_101;}
                    ;
                    XC2QXB4Qcz_102: ;
                    if  ((!((*w_7).si_0 == IL64(1)))) {
                      goto XC2QXB4Qcl_101;}
                    ;
                    XC2QXB4Qct_99: ;
                    {
                      NI64 total_29 = z_5[(*w_7).j_0];
                      NI64 last_29 = ((NI64)((*w_7).i_0 + (*w_7).n_0));
                      NI64 at_64 = (*w_7).i_0;
                      if  (at_64 < last_29) {
                        while  (NIM_TRUE) {
                          {
                            NI64 start_12 = at_64;
                            NI64 stop_10 = min_3_sysvq0asl(((NI64)(start_12 + IL64(128))), last_29);
                            NU8 yes_20 = ((NU8)0ull);
                            NI64 i_41 = start_12;
                            if  (i_41 < stop_10) {
                              while  (NIM_TRUE) {
                                {
                                  NU8 X60Qx_120;
                                  if  ((!(xs_6[i_41] == ((NI32)IL64(0))))) {
                                    {
                                      X60Qx_120 = ((NU8)1ull);}}
                                  else {
                                    {
                                      X60Qx_120 = ((NU8)0ull);}}
                                  ;
                                  yes_20 = ((NU8)(yes_20 + X60Qx_120));
                                  i_41 = ((NI64)(i_41 + IL64(1)));}
                                if (!(i_41 < stop_10)) break;}}
                            ;
                            XC2QXB4Qlx_105: ;
                            at_64 = stop_10;
                            if  (IL64(5) == IL64(0)) {
                              {
                                total_29 = ((NI64)(total_29 + ((NI64)yes_20)));}}
                            else {
                              {
                                if  (IL64(5) == IL64(4)) {
                                  {
                                    if  (((NU8)0ull) < yes_20) {
                                      {
                                        total_29 = ((NI64)IL64(1));
                                        at_64 = last_29;}}
                                    ;}}
                                else {
                                  {
                                    if  (((NI64)yes_20) < ((NI64)(stop_10 - start_12))) {
                                      {
                                        total_29 = ((NI64)IL64(0));
                                        at_64 = last_29;}}
                                    ;}}
                                ;}}
                            ;}
                          if (!(at_64 < last_29)) break;}}
                      ;
                      XC2QXB4Qlx_103: ;
                      z_5[(*w_7).j_0] = total_29;}
                    goto XC2QXB4Qce_100;
                    XC2QXB4Qcl_101: ;
                    {
                      NI64 i_42 = (*w_7).i_0;
                      NI64 j_27 = (*w_7).j_0;
                      NI64 si_28 = (*w_7).si_0;
                      NI64 sj_24 = (*w_7).sj_0;
                      NI64 last_30 = (*w_7).n_0;
                      NI64 k_31 = IL64(0);
                      if  (k_31 < last_30) {
                        while  (NIM_TRUE) {
                          {
                            NB8 yes_21 = (!(xs_6[i_42] == ((NI32)IL64(0))));
                            if  (IL64(5) == IL64(0)) {
                              {
                                NI64 X60Qx_121;
                                if  (yes_21) {
                                  {
                                    X60Qx_121 = ((NI64)IL64(1));}}
                                else {
                                  {
                                    X60Qx_121 = ((NI64)IL64(0));}}
                                ;
                                z_5[j_27] = ((NI64)(z_5[j_27] + X60Qx_121));}}
                            else {
                              {
                                if  (IL64(5) == IL64(4)) {
                                  {
                                    NI64 X60Qx_122;
                                    if  (yes_21) {
                                      {
                                        X60Qx_122 = ((NI64)IL64(1));}}
                                    else {
                                      {
                                        X60Qx_122 = z_5[j_27];}}
                                    ;
                                    z_5[j_27] = X60Qx_122;}}
                                else {
                                  {
                                    NI64 X60Qx_123;
                                    if  (yes_21) {
                                      {
                                        X60Qx_123 = z_5[j_27];}}
                                    else {
                                      {
                                        X60Qx_123 = ((NI64)IL64(0));}}
                                    ;
                                    z_5[j_27] = X60Qx_123;}}
                                ;}}
                            ;
                            i_42 = ((NI64)(i_42 + si_28));
                            j_27 = ((NI64)(j_27 + sj_24));
                            k_31 = ((NI64)(k_31 + IL64(1)));}
                          if (!(k_31 < last_30)) break;}}
                      ;
                      XC2QXB4Qlx_107: ;}
                    XC2QXB4Qce_100: ;}
                  X60Qx_119 = nextRun_0_bufycwoyy1(w_7);
                  if (!(X60Qx_119)) break;}}
              ;
              XC2QXB4Qlx_97: ;}}
          break;
          default:
          {
            {
              }}
          break;}}}
    break;
    case IL64(4):
    {
      {
        NI64* xs_7 = rowOf_0_Iy6m9nj1_ariqv3zzs((&(*x_6).d_00.i64_0));
        NI64* ys_7 = rowOf_0_Iy6m9nj1_ariqv3zzs((&(*x_6).d_00.i64_0));
        NI64* os_4 = rowToWrite_0_Ifb1cmu_ariqv3zzs((&(*x_6).d_00.i64_0));
        NI64 xlen_10 = len_0_Iiqbavh1_ariqv3zzs((&(*x_6).d_00.i64_0));
        NI64 ylen_7 = len_0_Iiqbavh1_ariqv3zzs((&(*x_6).d_00.i64_0));
        NI64 olen_7 = len_0_Iiqbavh1_ariqv3zzs((&(*x_6).d_00.i64_0));
        switch (op_4){
          case IL64(0):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_12 = checkWalk_0_bufycwoyy1((&(*w_7)), xlen_10, zlen_2, ((NI64)IL64(9223372036854775807)));
              if  (X60QcanRaise_12) {
                return X60QcanRaise_12;}
              ;
              NB8 X60Qx_124 = nextRun_0_bufycwoyy1(w_7);
              if  (X60Qx_124) {
                while  (NIM_TRUE) {
                  {
                    NI64 i_43 = (*w_7).i_0;
                    NI64 si_29 = (*w_7).si_0;
                    NI64 last_31 = (*w_7).n_0;
                    NI64 k_32 = IL64(0);
                    if  ((*w_7).sj_0 == IL64(0)) {
                      {
                        NI64 total_30 = z_5[(*w_7).j_0];
                        if  (k_32 < last_31) {
                          while  (NIM_TRUE) {
                            {
                              total_30 = plusQpercentQ_3_sysvq0asl(total_30, xs_7[i_43]);
                              i_43 = ((NI64)(i_43 + si_29));
                              k_32 = ((NI64)(k_32 + IL64(1)));}
                            if (!(k_32 < last_31)) break;}}
                        ;
                        XC2QXB4Qlx_111: ;
                        z_5[(*w_7).j_0] = total_30;}}
                    else {
                      {
                        NI64 j_28 = (*w_7).j_0;
                        NI64 sj_25 = (*w_7).sj_0;
                        if  (k_32 < last_31) {
                          while  (NIM_TRUE) {
                            {
                              NI64 total_31 = z_5[j_28];
                              total_31 = plusQpercentQ_3_sysvq0asl(total_31, xs_7[i_43]);
                              z_5[j_28] = total_31;
                              i_43 = ((NI64)(i_43 + si_29));
                              j_28 = ((NI64)(j_28 + sj_25));
                              k_32 = ((NI64)(k_32 + IL64(1)));}
                            if (!(k_32 < last_31)) break;}}
                        ;
                        XC2QXB4Qlx_113: ;}}
                    ;}
                  X60Qx_124 = nextRun_0_bufycwoyy1(w_7);
                  if (!(X60Qx_124)) break;}}
              ;
              XC2QXB4Qlx_109: ;}}
          break;
          case IL64(1):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_13 = checkWalk_0_bufycwoyy1((&(*w_7)), xlen_10, zlen_2, ((NI64)IL64(9223372036854775807)));
              if  (X60QcanRaise_13) {
                return X60QcanRaise_13;}
              ;
              NB8 X60Qx_125 = nextRun_0_bufycwoyy1(w_7);
              if  (X60Qx_125) {
                while  (NIM_TRUE) {
                  {
                    NI64 i_44 = (*w_7).i_0;
                    NI64 si_30 = (*w_7).si_0;
                    NI64 last_32 = (*w_7).n_0;
                    NI64 k_33 = IL64(0);
                    if  ((*w_7).sj_0 == IL64(0)) {
                      {
                        NI64 total_32 = z_5[(*w_7).j_0];
                        if  (k_33 < last_32) {
                          while  (NIM_TRUE) {
                            {
                              total_32 = starQpercentQ_3_sysvq0asl(total_32, xs_7[i_44]);
                              i_44 = ((NI64)(i_44 + si_30));
                              k_33 = ((NI64)(k_33 + IL64(1)));}
                            if (!(k_33 < last_32)) break;}}
                        ;
                        XC2QXB4Qlx_117: ;
                        z_5[(*w_7).j_0] = total_32;}}
                    else {
                      {
                        NI64 j_29 = (*w_7).j_0;
                        NI64 sj_26 = (*w_7).sj_0;
                        if  (k_33 < last_32) {
                          while  (NIM_TRUE) {
                            {
                              NI64 total_33 = z_5[j_29];
                              total_33 = starQpercentQ_3_sysvq0asl(total_33, xs_7[i_44]);
                              z_5[j_29] = total_33;
                              i_44 = ((NI64)(i_44 + si_30));
                              j_29 = ((NI64)(j_29 + sj_26));
                              k_33 = ((NI64)(k_33 + IL64(1)));}
                            if (!(k_33 < last_32)) break;}}
                        ;
                        XC2QXB4Qlx_119: ;}}
                    ;}
                  X60Qx_125 = nextRun_0_bufycwoyy1(w_7);
                  if (!(X60Qx_125)) break;}}
              ;
              XC2QXB4Qlx_115: ;}}
          break;
          case IL64(4):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_14 = checkWalk_0_bufycwoyy1((&(*w_7)), xlen_10, zlen_2, ((NI64)IL64(9223372036854775807)));
              if  (X60QcanRaise_14) {
                return X60QcanRaise_14;}
              ;
              NB8 X60Qx_126 = nextRun_0_bufycwoyy1(w_7);
              if  (X60Qx_126) {
                while  (NIM_TRUE) {
                  {
                    if  ((!((*w_7).sj_0 == IL64(0)))) {
                      goto XC2QXB4Qcl_125;}
                    ;
                    XC2QXB4Qcz_126: ;
                    if  ((!((*w_7).si_0 == IL64(1)))) {
                      goto XC2QXB4Qcl_125;}
                    ;
                    XC2QXB4Qct_123: ;
                    {
                      NI64 total_34 = z_5[(*w_7).j_0];
                      NI64 last_33 = ((NI64)((*w_7).i_0 + (*w_7).n_0));
                      NI64 at_65 = (*w_7).i_0;
                      if  (at_65 < last_33) {
                        while  (NIM_TRUE) {
                          {
                            NI64 start_13 = at_65;
                            NI64 stop_11 = min_3_sysvq0asl(((NI64)(start_13 + IL64(128))), last_33);
                            NU8 yes_22 = ((NU8)0ull);
                            NI64 i_45 = start_13;
                            if  (i_45 < stop_11) {
                              while  (NIM_TRUE) {
                                {
                                  NU8 X60Qx_127;
                                  if  ((!(xs_7[i_45] == ((NI64)IL64(0))))) {
                                    {
                                      X60Qx_127 = ((NU8)1ull);}}
                                  else {
                                    {
                                      X60Qx_127 = ((NU8)0ull);}}
                                  ;
                                  yes_22 = ((NU8)(yes_22 + X60Qx_127));
                                  i_45 = ((NI64)(i_45 + IL64(1)));}
                                if (!(i_45 < stop_11)) break;}}
                            ;
                            XC2QXB4Qlx_129: ;
                            at_65 = stop_11;
                            if  (IL64(4) == IL64(0)) {
                              {
                                total_34 = ((NI64)(total_34 + ((NI64)yes_22)));}}
                            else {
                              {
                                if  (IL64(4) == IL64(4)) {
                                  {
                                    if  (((NU8)0ull) < yes_22) {
                                      {
                                        total_34 = ((NI64)IL64(1));
                                        at_65 = last_33;}}
                                    ;}}
                                else {
                                  {
                                    if  (((NI64)yes_22) < ((NI64)(stop_11 - start_13))) {
                                      {
                                        total_34 = ((NI64)IL64(0));
                                        at_65 = last_33;}}
                                    ;}}
                                ;}}
                            ;}
                          if (!(at_65 < last_33)) break;}}
                      ;
                      XC2QXB4Qlx_127: ;
                      z_5[(*w_7).j_0] = total_34;}
                    goto XC2QXB4Qce_124;
                    XC2QXB4Qcl_125: ;
                    {
                      NI64 i_46 = (*w_7).i_0;
                      NI64 j_30 = (*w_7).j_0;
                      NI64 si_31 = (*w_7).si_0;
                      NI64 sj_27 = (*w_7).sj_0;
                      NI64 last_34 = (*w_7).n_0;
                      NI64 k_34 = IL64(0);
                      if  (k_34 < last_34) {
                        while  (NIM_TRUE) {
                          {
                            NB8 yes_23 = (!(xs_7[i_46] == ((NI64)IL64(0))));
                            if  (IL64(4) == IL64(0)) {
                              {
                                NI64 X60Qx_128;
                                if  (yes_23) {
                                  {
                                    X60Qx_128 = ((NI64)IL64(1));}}
                                else {
                                  {
                                    X60Qx_128 = ((NI64)IL64(0));}}
                                ;
                                z_5[j_30] = ((NI64)(z_5[j_30] + X60Qx_128));}}
                            else {
                              {
                                if  (IL64(4) == IL64(4)) {
                                  {
                                    NI64 X60Qx_129;
                                    if  (yes_23) {
                                      {
                                        X60Qx_129 = ((NI64)IL64(1));}}
                                    else {
                                      {
                                        X60Qx_129 = z_5[j_30];}}
                                    ;
                                    z_5[j_30] = X60Qx_129;}}
                                else {
                                  {
                                    NI64 X60Qx_130;
                                    if  (yes_23) {
                                      {
                                        X60Qx_130 = z_5[j_30];}}
                                    else {
                                      {
                                        X60Qx_130 = ((NI64)IL64(0));}}
                                    ;
                                    z_5[j_30] = X60Qx_130;}}
                                ;}}
                            ;
                            i_46 = ((NI64)(i_46 + si_31));
                            j_30 = ((NI64)(j_30 + sj_27));
                            k_34 = ((NI64)(k_34 + IL64(1)));}
                          if (!(k_34 < last_34)) break;}}
                      ;
                      XC2QXB4Qlx_131: ;}
                    XC2QXB4Qce_124: ;}
                  X60Qx_126 = nextRun_0_bufycwoyy1(w_7);
                  if (!(X60Qx_126)) break;}}
              ;
              XC2QXB4Qlx_121: ;}}
          break;
          case IL64(5):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_15 = checkWalk_0_bufycwoyy1((&(*w_7)), xlen_10, zlen_2, ((NI64)IL64(9223372036854775807)));
              if  (X60QcanRaise_15) {
                return X60QcanRaise_15;}
              ;
              NB8 X60Qx_131 = nextRun_0_bufycwoyy1(w_7);
              if  (X60Qx_131) {
                while  (NIM_TRUE) {
                  {
                    if  ((!((*w_7).sj_0 == IL64(0)))) {
                      goto XC2QXB4Qcl_137;}
                    ;
                    XC2QXB4Qcz_138: ;
                    if  ((!((*w_7).si_0 == IL64(1)))) {
                      goto XC2QXB4Qcl_137;}
                    ;
                    XC2QXB4Qct_135: ;
                    {
                      NI64 total_35 = z_5[(*w_7).j_0];
                      NI64 last_35 = ((NI64)((*w_7).i_0 + (*w_7).n_0));
                      NI64 at_66 = (*w_7).i_0;
                      if  (at_66 < last_35) {
                        while  (NIM_TRUE) {
                          {
                            NI64 start_14 = at_66;
                            NI64 stop_12 = min_3_sysvq0asl(((NI64)(start_14 + IL64(128))), last_35);
                            NU8 yes_24 = ((NU8)0ull);
                            NI64 i_47 = start_14;
                            if  (i_47 < stop_12) {
                              while  (NIM_TRUE) {
                                {
                                  NU8 X60Qx_132;
                                  if  ((!(xs_7[i_47] == ((NI64)IL64(0))))) {
                                    {
                                      X60Qx_132 = ((NU8)1ull);}}
                                  else {
                                    {
                                      X60Qx_132 = ((NU8)0ull);}}
                                  ;
                                  yes_24 = ((NU8)(yes_24 + X60Qx_132));
                                  i_47 = ((NI64)(i_47 + IL64(1)));}
                                if (!(i_47 < stop_12)) break;}}
                            ;
                            XC2QXB4Qlx_141: ;
                            at_66 = stop_12;
                            if  (IL64(5) == IL64(0)) {
                              {
                                total_35 = ((NI64)(total_35 + ((NI64)yes_24)));}}
                            else {
                              {
                                if  (IL64(5) == IL64(4)) {
                                  {
                                    if  (((NU8)0ull) < yes_24) {
                                      {
                                        total_35 = ((NI64)IL64(1));
                                        at_66 = last_35;}}
                                    ;}}
                                else {
                                  {
                                    if  (((NI64)yes_24) < ((NI64)(stop_12 - start_14))) {
                                      {
                                        total_35 = ((NI64)IL64(0));
                                        at_66 = last_35;}}
                                    ;}}
                                ;}}
                            ;}
                          if (!(at_66 < last_35)) break;}}
                      ;
                      XC2QXB4Qlx_139: ;
                      z_5[(*w_7).j_0] = total_35;}
                    goto XC2QXB4Qce_136;
                    XC2QXB4Qcl_137: ;
                    {
                      NI64 i_48 = (*w_7).i_0;
                      NI64 j_31 = (*w_7).j_0;
                      NI64 si_32 = (*w_7).si_0;
                      NI64 sj_28 = (*w_7).sj_0;
                      NI64 last_36 = (*w_7).n_0;
                      NI64 k_35 = IL64(0);
                      if  (k_35 < last_36) {
                        while  (NIM_TRUE) {
                          {
                            NB8 yes_25 = (!(xs_7[i_48] == ((NI64)IL64(0))));
                            if  (IL64(5) == IL64(0)) {
                              {
                                NI64 X60Qx_133;
                                if  (yes_25) {
                                  {
                                    X60Qx_133 = ((NI64)IL64(1));}}
                                else {
                                  {
                                    X60Qx_133 = ((NI64)IL64(0));}}
                                ;
                                z_5[j_31] = ((NI64)(z_5[j_31] + X60Qx_133));}}
                            else {
                              {
                                if  (IL64(5) == IL64(4)) {
                                  {
                                    NI64 X60Qx_134;
                                    if  (yes_25) {
                                      {
                                        X60Qx_134 = ((NI64)IL64(1));}}
                                    else {
                                      {
                                        X60Qx_134 = z_5[j_31];}}
                                    ;
                                    z_5[j_31] = X60Qx_134;}}
                                else {
                                  {
                                    NI64 X60Qx_135;
                                    if  (yes_25) {
                                      {
                                        X60Qx_135 = z_5[j_31];}}
                                    else {
                                      {
                                        X60Qx_135 = ((NI64)IL64(0));}}
                                    ;
                                    z_5[j_31] = X60Qx_135;}}
                                ;}}
                            ;
                            i_48 = ((NI64)(i_48 + si_32));
                            j_31 = ((NI64)(j_31 + sj_28));
                            k_35 = ((NI64)(k_35 + IL64(1)));}
                          if (!(k_35 < last_36)) break;}}
                      ;
                      XC2QXB4Qlx_143: ;}
                    XC2QXB4Qce_136: ;}
                  X60Qx_131 = nextRun_0_bufycwoyy1(w_7);
                  if (!(X60Qx_131)) break;}}
              ;
              XC2QXB4Qlx_133: ;}}
          break;
          default:
          {
            {
              }}
          break;}}}
    break;
    default:
    {
      {
        }}
    break;}
  return IL64(0);}
ErrorCode_0_sysvq0asl unsignedFold_0_fol00sf7x1(ReduceOp_0_opsouyxpu op_5, Walk_0_bufycwoyy1* w_8, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* x_7, NU64* z_6, NI64 zlen_3){
  switch ((*x_7).d_00.dtype_0){
    case IL64(5):
    {
      {
        NU8* xs_8 = rowOf_0_Id7dtt11_ariqv3zzs((&(*x_7).d_00.u8_0));
        NU8* ys_8 = rowOf_0_Id7dtt11_ariqv3zzs((&(*x_7).d_00.u8_0));
        NU8* os_5 = rowToWrite_0_Isrcaug_ariqv3zzs((&(*x_7).d_00.u8_0));
        NI64 xlen_11 = len_0_Iqyahq71_ariqv3zzs((&(*x_7).d_00.u8_0));
        NI64 ylen_8 = len_0_Iqyahq71_ariqv3zzs((&(*x_7).d_00.u8_0));
        NI64 olen_8 = len_0_Iqyahq71_ariqv3zzs((&(*x_7).d_00.u8_0));
        if  (op_5 == IL64(0)) {
          {
            ErrorCode_0_sysvq0asl X60QcanRaise_0 = checkWalk_0_bufycwoyy1((&(*w_8)), xlen_11, zlen_3, ((NI64)IL64(9223372036854775807)));
            if  (X60QcanRaise_0) {
              return X60QcanRaise_0;}
            ;
            NB8 X60Qx_136 = nextRun_0_bufycwoyy1(w_8);
            if  (X60Qx_136) {
              while  (NIM_TRUE) {
                {
                  NI64 i_49 = (*w_8).i_0;
                  NI64 si_33 = (*w_8).si_0;
                  NI64 last_37 = (*w_8).n_0;
                  NI64 k_36 = IL64(0);
                  if  ((*w_8).sj_0 == IL64(0)) {
                    {
                      NU64 total_36 = z_6[(*w_8).j_0];
                      if  (k_36 < last_37) {
                        while  (NIM_TRUE) {
                          {
                            total_36 = ((NU64)(total_36 + ((NU64)xs_8[i_49])));
                            i_49 = ((NI64)(i_49 + si_33));
                            k_36 = ((NI64)(k_36 + IL64(1)));}
                          if (!(k_36 < last_37)) break;}}
                      ;
                      XC2QXB4Qlx_3: ;
                      z_6[(*w_8).j_0] = total_36;}}
                  else {
                    {
                      NI64 j_32 = (*w_8).j_0;
                      NI64 sj_29 = (*w_8).sj_0;
                      if  (k_36 < last_37) {
                        while  (NIM_TRUE) {
                          {
                            NU64 total_37 = z_6[j_32];
                            total_37 = ((NU64)(total_37 + ((NU64)xs_8[i_49])));
                            z_6[j_32] = total_37;
                            i_49 = ((NI64)(i_49 + si_33));
                            j_32 = ((NI64)(j_32 + sj_29));
                            k_36 = ((NI64)(k_36 + IL64(1)));}
                          if (!(k_36 < last_37)) break;}}
                      ;
                      XC2QXB4Qlx_5: ;}}
                  ;}
                X60Qx_136 = nextRun_0_bufycwoyy1(w_8);
                if (!(X60Qx_136)) break;}}
            ;
            XC2QXB4Qlx_1: ;}}
        else {
          {
            ErrorCode_0_sysvq0asl X60QcanRaise_1 = checkWalk_0_bufycwoyy1((&(*w_8)), xlen_11, zlen_3, ((NI64)IL64(9223372036854775807)));
            if  (X60QcanRaise_1) {
              return X60QcanRaise_1;}
            ;
            NB8 X60Qx_137 = nextRun_0_bufycwoyy1(w_8);
            if  (X60Qx_137) {
              while  (NIM_TRUE) {
                {
                  NI64 i_50 = (*w_8).i_0;
                  NI64 si_34 = (*w_8).si_0;
                  NI64 last_38 = (*w_8).n_0;
                  NI64 k_37 = IL64(0);
                  if  ((*w_8).sj_0 == IL64(0)) {
                    {
                      NU64 total_38 = z_6[(*w_8).j_0];
                      if  (k_37 < last_38) {
                        while  (NIM_TRUE) {
                          {
                            total_38 = ((NU64)(total_38 * ((NU64)xs_8[i_50])));
                            i_50 = ((NI64)(i_50 + si_34));
                            k_37 = ((NI64)(k_37 + IL64(1)));}
                          if (!(k_37 < last_38)) break;}}
                      ;
                      XC2QXB4Qlx_9: ;
                      z_6[(*w_8).j_0] = total_38;}}
                  else {
                    {
                      NI64 j_33 = (*w_8).j_0;
                      NI64 sj_30 = (*w_8).sj_0;
                      if  (k_37 < last_38) {
                        while  (NIM_TRUE) {
                          {
                            NU64 total_39 = z_6[j_33];
                            total_39 = ((NU64)(total_39 * ((NU64)xs_8[i_50])));
                            z_6[j_33] = total_39;
                            i_50 = ((NI64)(i_50 + si_34));
                            j_33 = ((NI64)(j_33 + sj_30));
                            k_37 = ((NI64)(k_37 + IL64(1)));}
                          if (!(k_37 < last_38)) break;}}
                      ;
                      XC2QXB4Qlx_11: ;}}
                  ;}
                X60Qx_137 = nextRun_0_bufycwoyy1(w_8);
                if (!(X60Qx_137)) break;}}
            ;
            XC2QXB4Qlx_7: ;}}
        ;}}
    break;
    case IL64(6):
    {
      {
        NU16* xs_9 = rowOf_0_I7qn175_ariqv3zzs((&(*x_7).d_00.u16_0));
        NU16* ys_9 = rowOf_0_I7qn175_ariqv3zzs((&(*x_7).d_00.u16_0));
        NU16* os_6 = rowToWrite_0_I1fflnj1_ariqv3zzs((&(*x_7).d_00.u16_0));
        NI64 xlen_12 = len_0_Ilkkevw_ariqv3zzs((&(*x_7).d_00.u16_0));
        NI64 ylen_9 = len_0_Ilkkevw_ariqv3zzs((&(*x_7).d_00.u16_0));
        NI64 olen_9 = len_0_Ilkkevw_ariqv3zzs((&(*x_7).d_00.u16_0));
        if  (op_5 == IL64(0)) {
          {
            ErrorCode_0_sysvq0asl X60QcanRaise_2 = checkWalk_0_bufycwoyy1((&(*w_8)), xlen_12, zlen_3, ((NI64)IL64(9223372036854775807)));
            if  (X60QcanRaise_2) {
              return X60QcanRaise_2;}
            ;
            NB8 X60Qx_138 = nextRun_0_bufycwoyy1(w_8);
            if  (X60Qx_138) {
              while  (NIM_TRUE) {
                {
                  NI64 i_51 = (*w_8).i_0;
                  NI64 si_35 = (*w_8).si_0;
                  NI64 last_39 = (*w_8).n_0;
                  NI64 k_38 = IL64(0);
                  if  ((*w_8).sj_0 == IL64(0)) {
                    {
                      NU64 total_40 = z_6[(*w_8).j_0];
                      if  (k_38 < last_39) {
                        while  (NIM_TRUE) {
                          {
                            total_40 = ((NU64)(total_40 + ((NU64)xs_9[i_51])));
                            i_51 = ((NI64)(i_51 + si_35));
                            k_38 = ((NI64)(k_38 + IL64(1)));}
                          if (!(k_38 < last_39)) break;}}
                      ;
                      XC2QXB4Qlx_15: ;
                      z_6[(*w_8).j_0] = total_40;}}
                  else {
                    {
                      NI64 j_34 = (*w_8).j_0;
                      NI64 sj_31 = (*w_8).sj_0;
                      if  (k_38 < last_39) {
                        while  (NIM_TRUE) {
                          {
                            NU64 total_41 = z_6[j_34];
                            total_41 = ((NU64)(total_41 + ((NU64)xs_9[i_51])));
                            z_6[j_34] = total_41;
                            i_51 = ((NI64)(i_51 + si_35));
                            j_34 = ((NI64)(j_34 + sj_31));
                            k_38 = ((NI64)(k_38 + IL64(1)));}
                          if (!(k_38 < last_39)) break;}}
                      ;
                      XC2QXB4Qlx_17: ;}}
                  ;}
                X60Qx_138 = nextRun_0_bufycwoyy1(w_8);
                if (!(X60Qx_138)) break;}}
            ;
            XC2QXB4Qlx_13: ;}}
        else {
          {
            ErrorCode_0_sysvq0asl X60QcanRaise_3 = checkWalk_0_bufycwoyy1((&(*w_8)), xlen_12, zlen_3, ((NI64)IL64(9223372036854775807)));
            if  (X60QcanRaise_3) {
              return X60QcanRaise_3;}
            ;
            NB8 X60Qx_139 = nextRun_0_bufycwoyy1(w_8);
            if  (X60Qx_139) {
              while  (NIM_TRUE) {
                {
                  NI64 i_52 = (*w_8).i_0;
                  NI64 si_36 = (*w_8).si_0;
                  NI64 last_40 = (*w_8).n_0;
                  NI64 k_39 = IL64(0);
                  if  ((*w_8).sj_0 == IL64(0)) {
                    {
                      NU64 total_42 = z_6[(*w_8).j_0];
                      if  (k_39 < last_40) {
                        while  (NIM_TRUE) {
                          {
                            total_42 = ((NU64)(total_42 * ((NU64)xs_9[i_52])));
                            i_52 = ((NI64)(i_52 + si_36));
                            k_39 = ((NI64)(k_39 + IL64(1)));}
                          if (!(k_39 < last_40)) break;}}
                      ;
                      XC2QXB4Qlx_21: ;
                      z_6[(*w_8).j_0] = total_42;}}
                  else {
                    {
                      NI64 j_35 = (*w_8).j_0;
                      NI64 sj_32 = (*w_8).sj_0;
                      if  (k_39 < last_40) {
                        while  (NIM_TRUE) {
                          {
                            NU64 total_43 = z_6[j_35];
                            total_43 = ((NU64)(total_43 * ((NU64)xs_9[i_52])));
                            z_6[j_35] = total_43;
                            i_52 = ((NI64)(i_52 + si_36));
                            j_35 = ((NI64)(j_35 + sj_32));
                            k_39 = ((NI64)(k_39 + IL64(1)));}
                          if (!(k_39 < last_40)) break;}}
                      ;
                      XC2QXB4Qlx_23: ;}}
                  ;}
                X60Qx_139 = nextRun_0_bufycwoyy1(w_8);
                if (!(X60Qx_139)) break;}}
            ;
            XC2QXB4Qlx_19: ;}}
        ;}}
    break;
    case IL64(7):
    {
      {
        NU32* xs_10 = rowOf_0_Iyo46di1_ariqv3zzs((&(*x_7).d_00.u32_0));
        NU32* ys_10 = rowOf_0_Iyo46di1_ariqv3zzs((&(*x_7).d_00.u32_0));
        NU32* os_7 = rowToWrite_0_Ii4lg0s_ariqv3zzs((&(*x_7).d_00.u32_0));
        NI64 xlen_13 = len_0_Itfo6sc1_ariqv3zzs((&(*x_7).d_00.u32_0));
        NI64 ylen_10 = len_0_Itfo6sc1_ariqv3zzs((&(*x_7).d_00.u32_0));
        NI64 olen_10 = len_0_Itfo6sc1_ariqv3zzs((&(*x_7).d_00.u32_0));
        if  (op_5 == IL64(0)) {
          {
            ErrorCode_0_sysvq0asl X60QcanRaise_4 = checkWalk_0_bufycwoyy1((&(*w_8)), xlen_13, zlen_3, ((NI64)IL64(9223372036854775807)));
            if  (X60QcanRaise_4) {
              return X60QcanRaise_4;}
            ;
            NB8 X60Qx_140 = nextRun_0_bufycwoyy1(w_8);
            if  (X60Qx_140) {
              while  (NIM_TRUE) {
                {
                  NI64 i_53 = (*w_8).i_0;
                  NI64 si_37 = (*w_8).si_0;
                  NI64 last_41 = (*w_8).n_0;
                  NI64 k_40 = IL64(0);
                  if  ((*w_8).sj_0 == IL64(0)) {
                    {
                      NU64 total_44 = z_6[(*w_8).j_0];
                      if  (k_40 < last_41) {
                        while  (NIM_TRUE) {
                          {
                            total_44 = ((NU64)(total_44 + ((NU64)xs_10[i_53])));
                            i_53 = ((NI64)(i_53 + si_37));
                            k_40 = ((NI64)(k_40 + IL64(1)));}
                          if (!(k_40 < last_41)) break;}}
                      ;
                      XC2QXB4Qlx_27: ;
                      z_6[(*w_8).j_0] = total_44;}}
                  else {
                    {
                      NI64 j_36 = (*w_8).j_0;
                      NI64 sj_33 = (*w_8).sj_0;
                      if  (k_40 < last_41) {
                        while  (NIM_TRUE) {
                          {
                            NU64 total_45 = z_6[j_36];
                            total_45 = ((NU64)(total_45 + ((NU64)xs_10[i_53])));
                            z_6[j_36] = total_45;
                            i_53 = ((NI64)(i_53 + si_37));
                            j_36 = ((NI64)(j_36 + sj_33));
                            k_40 = ((NI64)(k_40 + IL64(1)));}
                          if (!(k_40 < last_41)) break;}}
                      ;
                      XC2QXB4Qlx_29: ;}}
                  ;}
                X60Qx_140 = nextRun_0_bufycwoyy1(w_8);
                if (!(X60Qx_140)) break;}}
            ;
            XC2QXB4Qlx_25: ;}}
        else {
          {
            ErrorCode_0_sysvq0asl X60QcanRaise_5 = checkWalk_0_bufycwoyy1((&(*w_8)), xlen_13, zlen_3, ((NI64)IL64(9223372036854775807)));
            if  (X60QcanRaise_5) {
              return X60QcanRaise_5;}
            ;
            NB8 X60Qx_141 = nextRun_0_bufycwoyy1(w_8);
            if  (X60Qx_141) {
              while  (NIM_TRUE) {
                {
                  NI64 i_54 = (*w_8).i_0;
                  NI64 si_38 = (*w_8).si_0;
                  NI64 last_42 = (*w_8).n_0;
                  NI64 k_41 = IL64(0);
                  if  ((*w_8).sj_0 == IL64(0)) {
                    {
                      NU64 total_46 = z_6[(*w_8).j_0];
                      if  (k_41 < last_42) {
                        while  (NIM_TRUE) {
                          {
                            total_46 = ((NU64)(total_46 * ((NU64)xs_10[i_54])));
                            i_54 = ((NI64)(i_54 + si_38));
                            k_41 = ((NI64)(k_41 + IL64(1)));}
                          if (!(k_41 < last_42)) break;}}
                      ;
                      XC2QXB4Qlx_33: ;
                      z_6[(*w_8).j_0] = total_46;}}
                  else {
                    {
                      NI64 j_37 = (*w_8).j_0;
                      NI64 sj_34 = (*w_8).sj_0;
                      if  (k_41 < last_42) {
                        while  (NIM_TRUE) {
                          {
                            NU64 total_47 = z_6[j_37];
                            total_47 = ((NU64)(total_47 * ((NU64)xs_10[i_54])));
                            z_6[j_37] = total_47;
                            i_54 = ((NI64)(i_54 + si_38));
                            j_37 = ((NI64)(j_37 + sj_34));
                            k_41 = ((NI64)(k_41 + IL64(1)));}
                          if (!(k_41 < last_42)) break;}}
                      ;
                      XC2QXB4Qlx_35: ;}}
                  ;}
                X60Qx_141 = nextRun_0_bufycwoyy1(w_8);
                if (!(X60Qx_141)) break;}}
            ;
            XC2QXB4Qlx_31: ;}}
        ;}}
    break;
    case IL64(8):
    {
      {
        NU64* xs_11 = rowOf_0_I7rcdni_ariqv3zzs((&(*x_7).d_00.u64_0));
        NU64* ys_11 = rowOf_0_I7rcdni_ariqv3zzs((&(*x_7).d_00.u64_0));
        NU64* os_8 = rowToWrite_0_Iev0opv1_ariqv3zzs((&(*x_7).d_00.u64_0));
        NI64 xlen_14 = len_0_Ijeewhb1_ariqv3zzs((&(*x_7).d_00.u64_0));
        NI64 ylen_11 = len_0_Ijeewhb1_ariqv3zzs((&(*x_7).d_00.u64_0));
        NI64 olen_11 = len_0_Ijeewhb1_ariqv3zzs((&(*x_7).d_00.u64_0));
        if  (op_5 == IL64(0)) {
          {
            ErrorCode_0_sysvq0asl X60QcanRaise_6 = checkWalk_0_bufycwoyy1((&(*w_8)), xlen_14, zlen_3, ((NI64)IL64(9223372036854775807)));
            if  (X60QcanRaise_6) {
              return X60QcanRaise_6;}
            ;
            NB8 X60Qx_142 = nextRun_0_bufycwoyy1(w_8);
            if  (X60Qx_142) {
              while  (NIM_TRUE) {
                {
                  NI64 i_55 = (*w_8).i_0;
                  NI64 si_39 = (*w_8).si_0;
                  NI64 last_43 = (*w_8).n_0;
                  NI64 k_42 = IL64(0);
                  if  ((*w_8).sj_0 == IL64(0)) {
                    {
                      NU64 total_48 = z_6[(*w_8).j_0];
                      if  (k_42 < last_43) {
                        while  (NIM_TRUE) {
                          {
                            total_48 = ((NU64)(total_48 + xs_11[i_55]));
                            i_55 = ((NI64)(i_55 + si_39));
                            k_42 = ((NI64)(k_42 + IL64(1)));}
                          if (!(k_42 < last_43)) break;}}
                      ;
                      XC2QXB4Qlx_39: ;
                      z_6[(*w_8).j_0] = total_48;}}
                  else {
                    {
                      NI64 j_38 = (*w_8).j_0;
                      NI64 sj_35 = (*w_8).sj_0;
                      if  (k_42 < last_43) {
                        while  (NIM_TRUE) {
                          {
                            NU64 total_49 = z_6[j_38];
                            total_49 = ((NU64)(total_49 + xs_11[i_55]));
                            z_6[j_38] = total_49;
                            i_55 = ((NI64)(i_55 + si_39));
                            j_38 = ((NI64)(j_38 + sj_35));
                            k_42 = ((NI64)(k_42 + IL64(1)));}
                          if (!(k_42 < last_43)) break;}}
                      ;
                      XC2QXB4Qlx_41: ;}}
                  ;}
                X60Qx_142 = nextRun_0_bufycwoyy1(w_8);
                if (!(X60Qx_142)) break;}}
            ;
            XC2QXB4Qlx_37: ;}}
        else {
          {
            ErrorCode_0_sysvq0asl X60QcanRaise_7 = checkWalk_0_bufycwoyy1((&(*w_8)), xlen_14, zlen_3, ((NI64)IL64(9223372036854775807)));
            if  (X60QcanRaise_7) {
              return X60QcanRaise_7;}
            ;
            NB8 X60Qx_143 = nextRun_0_bufycwoyy1(w_8);
            if  (X60Qx_143) {
              while  (NIM_TRUE) {
                {
                  NI64 i_56 = (*w_8).i_0;
                  NI64 si_40 = (*w_8).si_0;
                  NI64 last_44 = (*w_8).n_0;
                  NI64 k_43 = IL64(0);
                  if  ((*w_8).sj_0 == IL64(0)) {
                    {
                      NU64 total_50 = z_6[(*w_8).j_0];
                      if  (k_43 < last_44) {
                        while  (NIM_TRUE) {
                          {
                            total_50 = ((NU64)(total_50 * xs_11[i_56]));
                            i_56 = ((NI64)(i_56 + si_40));
                            k_43 = ((NI64)(k_43 + IL64(1)));}
                          if (!(k_43 < last_44)) break;}}
                      ;
                      XC2QXB4Qlx_45: ;
                      z_6[(*w_8).j_0] = total_50;}}
                  else {
                    {
                      NI64 j_39 = (*w_8).j_0;
                      NI64 sj_36 = (*w_8).sj_0;
                      if  (k_43 < last_44) {
                        while  (NIM_TRUE) {
                          {
                            NU64 total_51 = z_6[j_39];
                            total_51 = ((NU64)(total_51 * xs_11[i_56]));
                            z_6[j_39] = total_51;
                            i_56 = ((NI64)(i_56 + si_40));
                            j_39 = ((NI64)(j_39 + sj_36));
                            k_43 = ((NI64)(k_43 + IL64(1)));}
                          if (!(k_43 < last_44)) break;}}
                      ;
                      XC2QXB4Qlx_47: ;}}
                  ;}
                X60Qx_143 = nextRun_0_bufycwoyy1(w_8);
                if (!(X60Qx_143)) break;}}
            ;
            XC2QXB4Qlx_43: ;}}
        ;}}
    break;
    default:
    {
      {
        }}
    break;}
  return IL64(0);}
ErrorCode_0_sysvq0asl unsignedTruth_0_fol00sf7x1(ReduceOp_0_opsouyxpu op_6, Walk_0_bufycwoyy1* w_9, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* x_8, seq_0_Iotb7mc_alg6wab0a* acc_1){
  NI64* z_14;
  {
    {
      NI64 X60QxX60Qh_262;
      {
        {
          X60QxX60Qh_262 = (*acc_1).len_0;
          returnLabelX60Qh_267: ;}}
      if  (X60QxX60Qh_262 == IL64(0)) {
        {
          z_14 = ((NI64*)((NI64)IL64(8)));}}
      else {
        {
          NI64* X60QxX60Qh_263;
          {
            {
              X60QxX60Qh_263 = (&(*(&(*acc_1))).data_0[IL64(0)]);
              returnLabelX60Qh_271: ;}}
          z_14 = ((NI64*)(&(*X60QxX60Qh_263)));}}
      ;
      returnLabelX60Qh_264: ;}}
  switch ((*x_8).d_00.dtype_0){
    case IL64(5):
    {
      {
        NU8* xs_12;
        {
          {
            xs_12 = (*(&(*x_8).d_00.u8_0)).first_0;
            returnLabelX60Qh_274: ;}}
        NU8* ys_12;
        {
          {
            ys_12 = (*(&(*x_8).d_00.u8_0)).first_0;
            returnLabelX60Qh_277: ;}}
        NU8* os_9;
        {
          {
            os_9 = (*(&(*x_8).d_00.u8_0)).first_0;
            returnLabelX60Qh_280: ;}}
        NI64 xlen_15;
        {
          {
            xlen_15 = (*(&(*x_8).d_00.u8_0)).count_0;
            returnLabelX60Qh_283: ;}}
        NI64 ylen_12;
        {
          {
            ylen_12 = (*(&(*x_8).d_00.u8_0)).count_0;
            returnLabelX60Qh_286: ;}}
        NI64 olen_12;
        {
          {
            olen_12 = (*(&(*x_8).d_00.u8_0)).count_0;
            returnLabelX60Qh_289: ;}}
        if  (op_6 == IL64(4)) {
          {
            NI64 X60Qx_144;
            {
              {
                X60Qx_144 = (*acc_1).len_0;
                returnLabelX60Qh_292: ;}}
            ErrorCode_0_sysvq0asl X60QcanRaise_0 = checkWalk_0_bufycwoyy1((&(*w_9)), xlen_15, X60Qx_144, ((NI64)IL64(9223372036854775807)));
            if  (X60QcanRaise_0) {
              return X60QcanRaise_0;}
            ;
            NB8 X60Qx_145 = nextRun_0_bufycwoyy1(w_9);
            if  (X60Qx_145) {
              while  (NIM_TRUE) {
                {
                  if  ((!((*w_9).sj_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_5;}
                  ;
                  XC2QXB4Qcz_6: ;
                  if  ((!((*w_9).si_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_5;}
                  ;
                  XC2QXB4Qct_3: ;
                  {
                    NI64 total_52 = z_14[(*w_9).j_0];
                    NI64 last_45 = ((NI64)((*w_9).i_0 + (*w_9).n_0));
                    NI64 at_123 = (*w_9).i_0;
                    if  (at_123 < last_45) {
                      while  (NIM_TRUE) {
                        {
                          NI64 start_15 = at_123;
                          NI64 stop_13 = min_3_sysvq0asl(((NI64)(start_15 + IL64(128))), last_45);
                          NU8 yes_26 = ((NU8)0ull);
                          NI64 i_57 = start_15;
                          if  (i_57 < stop_13) {
                            while  (NIM_TRUE) {
                              {
                                NU8 X60Qx_146;
                                if  ((!(xs_12[i_57] == ((NU8)0ull)))) {
                                  {
                                    X60Qx_146 = ((NU8)1ull);}}
                                else {
                                  {
                                    X60Qx_146 = ((NU8)0ull);}}
                                ;
                                yes_26 = ((NU8)(yes_26 + X60Qx_146));
                                i_57 = ((NI64)(i_57 + IL64(1)));}
                              if (!(i_57 < stop_13)) break;}}
                          ;
                          XC2QXB4Qlx_9: ;
                          at_123 = stop_13;
                          if  (IL64(4) == IL64(0)) {
                            {
                              total_52 = ((NI64)(total_52 + ((NI64)yes_26)));}}
                          else {
                            {
                              if  (IL64(4) == IL64(4)) {
                                {
                                  if  (((NU8)0ull) < yes_26) {
                                    {
                                      total_52 = ((NI64)IL64(1));
                                      at_123 = last_45;}}
                                  ;}}
                              else {
                                {
                                  if  (((NI64)yes_26) < ((NI64)(stop_13 - start_15))) {
                                    {
                                      total_52 = ((NI64)IL64(0));
                                      at_123 = last_45;}}
                                  ;}}
                              ;}}
                          ;}
                        if (!(at_123 < last_45)) break;}}
                    ;
                    XC2QXB4Qlx_7: ;
                    z_14[(*w_9).j_0] = total_52;}
                  goto XC2QXB4Qce_4;
                  XC2QXB4Qcl_5: ;
                  {
                    NI64 i_58 = (*w_9).i_0;
                    NI64 j_40 = (*w_9).j_0;
                    NI64 si_41 = (*w_9).si_0;
                    NI64 sj_37 = (*w_9).sj_0;
                    NI64 last_46 = (*w_9).n_0;
                    NI64 k_44 = IL64(0);
                    if  (k_44 < last_46) {
                      while  (NIM_TRUE) {
                        {
                          NB8 yes_27 = (!(xs_12[i_58] == ((NU8)0ull)));
                          if  (IL64(4) == IL64(0)) {
                            {
                              NI64 X60Qx_147;
                              if  (yes_27) {
                                {
                                  X60Qx_147 = ((NI64)IL64(1));}}
                              else {
                                {
                                  X60Qx_147 = ((NI64)IL64(0));}}
                              ;
                              z_14[j_40] = ((NI64)(z_14[j_40] + X60Qx_147));}}
                          else {
                            {
                              if  (IL64(4) == IL64(4)) {
                                {
                                  NI64 X60Qx_148;
                                  if  (yes_27) {
                                    {
                                      X60Qx_148 = ((NI64)IL64(1));}}
                                  else {
                                    {
                                      X60Qx_148 = z_14[j_40];}}
                                  ;
                                  z_14[j_40] = X60Qx_148;}}
                              else {
                                {
                                  NI64 X60Qx_149;
                                  if  (yes_27) {
                                    {
                                      X60Qx_149 = z_14[j_40];}}
                                  else {
                                    {
                                      X60Qx_149 = ((NI64)IL64(0));}}
                                  ;
                                  z_14[j_40] = X60Qx_149;}}
                              ;}}
                          ;
                          i_58 = ((NI64)(i_58 + si_41));
                          j_40 = ((NI64)(j_40 + sj_37));
                          k_44 = ((NI64)(k_44 + IL64(1)));}
                        if (!(k_44 < last_46)) break;}}
                    ;
                    XC2QXB4Qlx_11: ;}
                  XC2QXB4Qce_4: ;}
                X60Qx_145 = nextRun_0_bufycwoyy1(w_9);
                if (!(X60Qx_145)) break;}}
            ;
            XC2QXB4Qlx_1: ;}}
        else {
          {
            NI64 X60Qx_150;
            {
              {
                X60Qx_150 = (*acc_1).len_0;
                returnLabelX60Qh_295: ;}}
            ErrorCode_0_sysvq0asl X60QcanRaise_1 = checkWalk_0_bufycwoyy1((&(*w_9)), xlen_15, X60Qx_150, ((NI64)IL64(9223372036854775807)));
            if  (X60QcanRaise_1) {
              return X60QcanRaise_1;}
            ;
            NB8 X60Qx_151 = nextRun_0_bufycwoyy1(w_9);
            if  (X60Qx_151) {
              while  (NIM_TRUE) {
                {
                  if  ((!((*w_9).sj_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_17;}
                  ;
                  XC2QXB4Qcz_18: ;
                  if  ((!((*w_9).si_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_17;}
                  ;
                  XC2QXB4Qct_15: ;
                  {
                    NI64 total_53 = z_14[(*w_9).j_0];
                    NI64 last_47 = ((NI64)((*w_9).i_0 + (*w_9).n_0));
                    NI64 at_124 = (*w_9).i_0;
                    if  (at_124 < last_47) {
                      while  (NIM_TRUE) {
                        {
                          NI64 start_16 = at_124;
                          NI64 stop_14 = min_3_sysvq0asl(((NI64)(start_16 + IL64(128))), last_47);
                          NU8 yes_28 = ((NU8)0ull);
                          NI64 i_59 = start_16;
                          if  (i_59 < stop_14) {
                            while  (NIM_TRUE) {
                              {
                                NU8 X60Qx_152;
                                if  ((!(xs_12[i_59] == ((NU8)0ull)))) {
                                  {
                                    X60Qx_152 = ((NU8)1ull);}}
                                else {
                                  {
                                    X60Qx_152 = ((NU8)0ull);}}
                                ;
                                yes_28 = ((NU8)(yes_28 + X60Qx_152));
                                i_59 = ((NI64)(i_59 + IL64(1)));}
                              if (!(i_59 < stop_14)) break;}}
                          ;
                          XC2QXB4Qlx_21: ;
                          at_124 = stop_14;
                          if  (IL64(5) == IL64(0)) {
                            {
                              total_53 = ((NI64)(total_53 + ((NI64)yes_28)));}}
                          else {
                            {
                              if  (IL64(5) == IL64(4)) {
                                {
                                  if  (((NU8)0ull) < yes_28) {
                                    {
                                      total_53 = ((NI64)IL64(1));
                                      at_124 = last_47;}}
                                  ;}}
                              else {
                                {
                                  if  (((NI64)yes_28) < ((NI64)(stop_14 - start_16))) {
                                    {
                                      total_53 = ((NI64)IL64(0));
                                      at_124 = last_47;}}
                                  ;}}
                              ;}}
                          ;}
                        if (!(at_124 < last_47)) break;}}
                    ;
                    XC2QXB4Qlx_19: ;
                    z_14[(*w_9).j_0] = total_53;}
                  goto XC2QXB4Qce_16;
                  XC2QXB4Qcl_17: ;
                  {
                    NI64 i_60 = (*w_9).i_0;
                    NI64 j_41 = (*w_9).j_0;
                    NI64 si_42 = (*w_9).si_0;
                    NI64 sj_38 = (*w_9).sj_0;
                    NI64 last_48 = (*w_9).n_0;
                    NI64 k_45 = IL64(0);
                    if  (k_45 < last_48) {
                      while  (NIM_TRUE) {
                        {
                          NB8 yes_29 = (!(xs_12[i_60] == ((NU8)0ull)));
                          if  (IL64(5) == IL64(0)) {
                            {
                              NI64 X60Qx_153;
                              if  (yes_29) {
                                {
                                  X60Qx_153 = ((NI64)IL64(1));}}
                              else {
                                {
                                  X60Qx_153 = ((NI64)IL64(0));}}
                              ;
                              z_14[j_41] = ((NI64)(z_14[j_41] + X60Qx_153));}}
                          else {
                            {
                              if  (IL64(5) == IL64(4)) {
                                {
                                  NI64 X60Qx_154;
                                  if  (yes_29) {
                                    {
                                      X60Qx_154 = ((NI64)IL64(1));}}
                                  else {
                                    {
                                      X60Qx_154 = z_14[j_41];}}
                                  ;
                                  z_14[j_41] = X60Qx_154;}}
                              else {
                                {
                                  NI64 X60Qx_155;
                                  if  (yes_29) {
                                    {
                                      X60Qx_155 = z_14[j_41];}}
                                  else {
                                    {
                                      X60Qx_155 = ((NI64)IL64(0));}}
                                  ;
                                  z_14[j_41] = X60Qx_155;}}
                              ;}}
                          ;
                          i_60 = ((NI64)(i_60 + si_42));
                          j_41 = ((NI64)(j_41 + sj_38));
                          k_45 = ((NI64)(k_45 + IL64(1)));}
                        if (!(k_45 < last_48)) break;}}
                    ;
                    XC2QXB4Qlx_23: ;}
                  XC2QXB4Qce_16: ;}
                X60Qx_151 = nextRun_0_bufycwoyy1(w_9);
                if (!(X60Qx_151)) break;}}
            ;
            XC2QXB4Qlx_13: ;}}
        ;}}
    break;
    case IL64(6):
    {
      {
        NU16* xs_13;
        {
          {
            xs_13 = (*(&(*x_8).d_00.u16_0)).first_0;
            returnLabelX60Qh_298: ;}}
        NU16* ys_13;
        {
          {
            ys_13 = (*(&(*x_8).d_00.u16_0)).first_0;
            returnLabelX60Qh_301: ;}}
        NU16* os_10;
        {
          {
            os_10 = (*(&(*x_8).d_00.u16_0)).first_0;
            returnLabelX60Qh_304: ;}}
        NI64 xlen_16;
        {
          {
            xlen_16 = (*(&(*x_8).d_00.u16_0)).count_0;
            returnLabelX60Qh_307: ;}}
        NI64 ylen_13;
        {
          {
            ylen_13 = (*(&(*x_8).d_00.u16_0)).count_0;
            returnLabelX60Qh_310: ;}}
        NI64 olen_13;
        {
          {
            olen_13 = (*(&(*x_8).d_00.u16_0)).count_0;
            returnLabelX60Qh_313: ;}}
        if  (op_6 == IL64(4)) {
          {
            NI64 X60Qx_156;
            {
              {
                X60Qx_156 = (*acc_1).len_0;
                returnLabelX60Qh_316: ;}}
            ErrorCode_0_sysvq0asl X60QcanRaise_2 = checkWalk_0_bufycwoyy1((&(*w_9)), xlen_16, X60Qx_156, ((NI64)IL64(9223372036854775807)));
            if  (X60QcanRaise_2) {
              return X60QcanRaise_2;}
            ;
            NB8 X60Qx_157 = nextRun_0_bufycwoyy1(w_9);
            if  (X60Qx_157) {
              while  (NIM_TRUE) {
                {
                  if  ((!((*w_9).sj_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_29;}
                  ;
                  XC2QXB4Qcz_30: ;
                  if  ((!((*w_9).si_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_29;}
                  ;
                  XC2QXB4Qct_27: ;
                  {
                    NI64 total_54 = z_14[(*w_9).j_0];
                    NI64 last_49 = ((NI64)((*w_9).i_0 + (*w_9).n_0));
                    NI64 at_125 = (*w_9).i_0;
                    if  (at_125 < last_49) {
                      while  (NIM_TRUE) {
                        {
                          NI64 start_17 = at_125;
                          NI64 stop_15 = min_3_sysvq0asl(((NI64)(start_17 + IL64(128))), last_49);
                          NU8 yes_30 = ((NU8)0ull);
                          NI64 i_61 = start_17;
                          if  (i_61 < stop_15) {
                            while  (NIM_TRUE) {
                              {
                                NU8 X60Qx_158;
                                if  ((!(xs_13[i_61] == ((NU16)0ull)))) {
                                  {
                                    X60Qx_158 = ((NU8)1ull);}}
                                else {
                                  {
                                    X60Qx_158 = ((NU8)0ull);}}
                                ;
                                yes_30 = ((NU8)(yes_30 + X60Qx_158));
                                i_61 = ((NI64)(i_61 + IL64(1)));}
                              if (!(i_61 < stop_15)) break;}}
                          ;
                          XC2QXB4Qlx_33: ;
                          at_125 = stop_15;
                          if  (IL64(4) == IL64(0)) {
                            {
                              total_54 = ((NI64)(total_54 + ((NI64)yes_30)));}}
                          else {
                            {
                              if  (IL64(4) == IL64(4)) {
                                {
                                  if  (((NU8)0ull) < yes_30) {
                                    {
                                      total_54 = ((NI64)IL64(1));
                                      at_125 = last_49;}}
                                  ;}}
                              else {
                                {
                                  if  (((NI64)yes_30) < ((NI64)(stop_15 - start_17))) {
                                    {
                                      total_54 = ((NI64)IL64(0));
                                      at_125 = last_49;}}
                                  ;}}
                              ;}}
                          ;}
                        if (!(at_125 < last_49)) break;}}
                    ;
                    XC2QXB4Qlx_31: ;
                    z_14[(*w_9).j_0] = total_54;}
                  goto XC2QXB4Qce_28;
                  XC2QXB4Qcl_29: ;
                  {
                    NI64 i_62 = (*w_9).i_0;
                    NI64 j_42 = (*w_9).j_0;
                    NI64 si_43 = (*w_9).si_0;
                    NI64 sj_39 = (*w_9).sj_0;
                    NI64 last_50 = (*w_9).n_0;
                    NI64 k_46 = IL64(0);
                    if  (k_46 < last_50) {
                      while  (NIM_TRUE) {
                        {
                          NB8 yes_31 = (!(xs_13[i_62] == ((NU16)0ull)));
                          if  (IL64(4) == IL64(0)) {
                            {
                              NI64 X60Qx_159;
                              if  (yes_31) {
                                {
                                  X60Qx_159 = ((NI64)IL64(1));}}
                              else {
                                {
                                  X60Qx_159 = ((NI64)IL64(0));}}
                              ;
                              z_14[j_42] = ((NI64)(z_14[j_42] + X60Qx_159));}}
                          else {
                            {
                              if  (IL64(4) == IL64(4)) {
                                {
                                  NI64 X60Qx_160;
                                  if  (yes_31) {
                                    {
                                      X60Qx_160 = ((NI64)IL64(1));}}
                                  else {
                                    {
                                      X60Qx_160 = z_14[j_42];}}
                                  ;
                                  z_14[j_42] = X60Qx_160;}}
                              else {
                                {
                                  NI64 X60Qx_161;
                                  if  (yes_31) {
                                    {
                                      X60Qx_161 = z_14[j_42];}}
                                  else {
                                    {
                                      X60Qx_161 = ((NI64)IL64(0));}}
                                  ;
                                  z_14[j_42] = X60Qx_161;}}
                              ;}}
                          ;
                          i_62 = ((NI64)(i_62 + si_43));
                          j_42 = ((NI64)(j_42 + sj_39));
                          k_46 = ((NI64)(k_46 + IL64(1)));}
                        if (!(k_46 < last_50)) break;}}
                    ;
                    XC2QXB4Qlx_35: ;}
                  XC2QXB4Qce_28: ;}
                X60Qx_157 = nextRun_0_bufycwoyy1(w_9);
                if (!(X60Qx_157)) break;}}
            ;
            XC2QXB4Qlx_25: ;}}
        else {
          {
            NI64 X60Qx_162;
            {
              {
                X60Qx_162 = (*acc_1).len_0;
                returnLabelX60Qh_319: ;}}
            ErrorCode_0_sysvq0asl X60QcanRaise_3 = checkWalk_0_bufycwoyy1((&(*w_9)), xlen_16, X60Qx_162, ((NI64)IL64(9223372036854775807)));
            if  (X60QcanRaise_3) {
              return X60QcanRaise_3;}
            ;
            NB8 X60Qx_163 = nextRun_0_bufycwoyy1(w_9);
            if  (X60Qx_163) {
              while  (NIM_TRUE) {
                {
                  if  ((!((*w_9).sj_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_41;}
                  ;
                  XC2QXB4Qcz_42: ;
                  if  ((!((*w_9).si_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_41;}
                  ;
                  XC2QXB4Qct_39: ;
                  {
                    NI64 total_55 = z_14[(*w_9).j_0];
                    NI64 last_51 = ((NI64)((*w_9).i_0 + (*w_9).n_0));
                    NI64 at_126 = (*w_9).i_0;
                    if  (at_126 < last_51) {
                      while  (NIM_TRUE) {
                        {
                          NI64 start_18 = at_126;
                          NI64 stop_16 = min_3_sysvq0asl(((NI64)(start_18 + IL64(128))), last_51);
                          NU8 yes_32 = ((NU8)0ull);
                          NI64 i_63 = start_18;
                          if  (i_63 < stop_16) {
                            while  (NIM_TRUE) {
                              {
                                NU8 X60Qx_164;
                                if  ((!(xs_13[i_63] == ((NU16)0ull)))) {
                                  {
                                    X60Qx_164 = ((NU8)1ull);}}
                                else {
                                  {
                                    X60Qx_164 = ((NU8)0ull);}}
                                ;
                                yes_32 = ((NU8)(yes_32 + X60Qx_164));
                                i_63 = ((NI64)(i_63 + IL64(1)));}
                              if (!(i_63 < stop_16)) break;}}
                          ;
                          XC2QXB4Qlx_45: ;
                          at_126 = stop_16;
                          if  (IL64(5) == IL64(0)) {
                            {
                              total_55 = ((NI64)(total_55 + ((NI64)yes_32)));}}
                          else {
                            {
                              if  (IL64(5) == IL64(4)) {
                                {
                                  if  (((NU8)0ull) < yes_32) {
                                    {
                                      total_55 = ((NI64)IL64(1));
                                      at_126 = last_51;}}
                                  ;}}
                              else {
                                {
                                  if  (((NI64)yes_32) < ((NI64)(stop_16 - start_18))) {
                                    {
                                      total_55 = ((NI64)IL64(0));
                                      at_126 = last_51;}}
                                  ;}}
                              ;}}
                          ;}
                        if (!(at_126 < last_51)) break;}}
                    ;
                    XC2QXB4Qlx_43: ;
                    z_14[(*w_9).j_0] = total_55;}
                  goto XC2QXB4Qce_40;
                  XC2QXB4Qcl_41: ;
                  {
                    NI64 i_64 = (*w_9).i_0;
                    NI64 j_43 = (*w_9).j_0;
                    NI64 si_44 = (*w_9).si_0;
                    NI64 sj_40 = (*w_9).sj_0;
                    NI64 last_52 = (*w_9).n_0;
                    NI64 k_47 = IL64(0);
                    if  (k_47 < last_52) {
                      while  (NIM_TRUE) {
                        {
                          NB8 yes_33 = (!(xs_13[i_64] == ((NU16)0ull)));
                          if  (IL64(5) == IL64(0)) {
                            {
                              NI64 X60Qx_165;
                              if  (yes_33) {
                                {
                                  X60Qx_165 = ((NI64)IL64(1));}}
                              else {
                                {
                                  X60Qx_165 = ((NI64)IL64(0));}}
                              ;
                              z_14[j_43] = ((NI64)(z_14[j_43] + X60Qx_165));}}
                          else {
                            {
                              if  (IL64(5) == IL64(4)) {
                                {
                                  NI64 X60Qx_166;
                                  if  (yes_33) {
                                    {
                                      X60Qx_166 = ((NI64)IL64(1));}}
                                  else {
                                    {
                                      X60Qx_166 = z_14[j_43];}}
                                  ;
                                  z_14[j_43] = X60Qx_166;}}
                              else {
                                {
                                  NI64 X60Qx_167;
                                  if  (yes_33) {
                                    {
                                      X60Qx_167 = z_14[j_43];}}
                                  else {
                                    {
                                      X60Qx_167 = ((NI64)IL64(0));}}
                                  ;
                                  z_14[j_43] = X60Qx_167;}}
                              ;}}
                          ;
                          i_64 = ((NI64)(i_64 + si_44));
                          j_43 = ((NI64)(j_43 + sj_40));
                          k_47 = ((NI64)(k_47 + IL64(1)));}
                        if (!(k_47 < last_52)) break;}}
                    ;
                    XC2QXB4Qlx_47: ;}
                  XC2QXB4Qce_40: ;}
                X60Qx_163 = nextRun_0_bufycwoyy1(w_9);
                if (!(X60Qx_163)) break;}}
            ;
            XC2QXB4Qlx_37: ;}}
        ;}}
    break;
    case IL64(7):
    {
      {
        NU32* xs_14;
        {
          {
            xs_14 = (*(&(*x_8).d_00.u32_0)).first_0;
            returnLabelX60Qh_322: ;}}
        NU32* ys_14;
        {
          {
            ys_14 = (*(&(*x_8).d_00.u32_0)).first_0;
            returnLabelX60Qh_325: ;}}
        NU32* os_11;
        {
          {
            os_11 = (*(&(*x_8).d_00.u32_0)).first_0;
            returnLabelX60Qh_328: ;}}
        NI64 xlen_17;
        {
          {
            xlen_17 = (*(&(*x_8).d_00.u32_0)).count_0;
            returnLabelX60Qh_331: ;}}
        NI64 ylen_14;
        {
          {
            ylen_14 = (*(&(*x_8).d_00.u32_0)).count_0;
            returnLabelX60Qh_334: ;}}
        NI64 olen_14;
        {
          {
            olen_14 = (*(&(*x_8).d_00.u32_0)).count_0;
            returnLabelX60Qh_337: ;}}
        if  (op_6 == IL64(4)) {
          {
            NI64 X60Qx_168;
            {
              {
                X60Qx_168 = (*acc_1).len_0;
                returnLabelX60Qh_340: ;}}
            ErrorCode_0_sysvq0asl X60QcanRaise_4 = checkWalk_0_bufycwoyy1((&(*w_9)), xlen_17, X60Qx_168, ((NI64)IL64(9223372036854775807)));
            if  (X60QcanRaise_4) {
              return X60QcanRaise_4;}
            ;
            NB8 X60Qx_169 = nextRun_0_bufycwoyy1(w_9);
            if  (X60Qx_169) {
              while  (NIM_TRUE) {
                {
                  if  ((!((*w_9).sj_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_53;}
                  ;
                  XC2QXB4Qcz_54: ;
                  if  ((!((*w_9).si_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_53;}
                  ;
                  XC2QXB4Qct_51: ;
                  {
                    NI64 total_56 = z_14[(*w_9).j_0];
                    NI64 last_53 = ((NI64)((*w_9).i_0 + (*w_9).n_0));
                    NI64 at_127 = (*w_9).i_0;
                    if  (at_127 < last_53) {
                      while  (NIM_TRUE) {
                        {
                          NI64 start_19 = at_127;
                          NI64 stop_17 = min_3_sysvq0asl(((NI64)(start_19 + IL64(128))), last_53);
                          NU8 yes_34 = ((NU8)0ull);
                          NI64 i_65 = start_19;
                          if  (i_65 < stop_17) {
                            while  (NIM_TRUE) {
                              {
                                NU8 X60Qx_170;
                                if  ((!(xs_14[i_65] == ((NU32)0ull)))) {
                                  {
                                    X60Qx_170 = ((NU8)1ull);}}
                                else {
                                  {
                                    X60Qx_170 = ((NU8)0ull);}}
                                ;
                                yes_34 = ((NU8)(yes_34 + X60Qx_170));
                                i_65 = ((NI64)(i_65 + IL64(1)));}
                              if (!(i_65 < stop_17)) break;}}
                          ;
                          XC2QXB4Qlx_57: ;
                          at_127 = stop_17;
                          if  (IL64(4) == IL64(0)) {
                            {
                              total_56 = ((NI64)(total_56 + ((NI64)yes_34)));}}
                          else {
                            {
                              if  (IL64(4) == IL64(4)) {
                                {
                                  if  (((NU8)0ull) < yes_34) {
                                    {
                                      total_56 = ((NI64)IL64(1));
                                      at_127 = last_53;}}
                                  ;}}
                              else {
                                {
                                  if  (((NI64)yes_34) < ((NI64)(stop_17 - start_19))) {
                                    {
                                      total_56 = ((NI64)IL64(0));
                                      at_127 = last_53;}}
                                  ;}}
                              ;}}
                          ;}
                        if (!(at_127 < last_53)) break;}}
                    ;
                    XC2QXB4Qlx_55: ;
                    z_14[(*w_9).j_0] = total_56;}
                  goto XC2QXB4Qce_52;
                  XC2QXB4Qcl_53: ;
                  {
                    NI64 i_66 = (*w_9).i_0;
                    NI64 j_44 = (*w_9).j_0;
                    NI64 si_45 = (*w_9).si_0;
                    NI64 sj_41 = (*w_9).sj_0;
                    NI64 last_54 = (*w_9).n_0;
                    NI64 k_48 = IL64(0);
                    if  (k_48 < last_54) {
                      while  (NIM_TRUE) {
                        {
                          NB8 yes_35 = (!(xs_14[i_66] == ((NU32)0ull)));
                          if  (IL64(4) == IL64(0)) {
                            {
                              NI64 X60Qx_171;
                              if  (yes_35) {
                                {
                                  X60Qx_171 = ((NI64)IL64(1));}}
                              else {
                                {
                                  X60Qx_171 = ((NI64)IL64(0));}}
                              ;
                              z_14[j_44] = ((NI64)(z_14[j_44] + X60Qx_171));}}
                          else {
                            {
                              if  (IL64(4) == IL64(4)) {
                                {
                                  NI64 X60Qx_172;
                                  if  (yes_35) {
                                    {
                                      X60Qx_172 = ((NI64)IL64(1));}}
                                  else {
                                    {
                                      X60Qx_172 = z_14[j_44];}}
                                  ;
                                  z_14[j_44] = X60Qx_172;}}
                              else {
                                {
                                  NI64 X60Qx_173;
                                  if  (yes_35) {
                                    {
                                      X60Qx_173 = z_14[j_44];}}
                                  else {
                                    {
                                      X60Qx_173 = ((NI64)IL64(0));}}
                                  ;
                                  z_14[j_44] = X60Qx_173;}}
                              ;}}
                          ;
                          i_66 = ((NI64)(i_66 + si_45));
                          j_44 = ((NI64)(j_44 + sj_41));
                          k_48 = ((NI64)(k_48 + IL64(1)));}
                        if (!(k_48 < last_54)) break;}}
                    ;
                    XC2QXB4Qlx_59: ;}
                  XC2QXB4Qce_52: ;}
                X60Qx_169 = nextRun_0_bufycwoyy1(w_9);
                if (!(X60Qx_169)) break;}}
            ;
            XC2QXB4Qlx_49: ;}}
        else {
          {
            NI64 X60Qx_174;
            {
              {
                X60Qx_174 = (*acc_1).len_0;
                returnLabelX60Qh_343: ;}}
            ErrorCode_0_sysvq0asl X60QcanRaise_5 = checkWalk_0_bufycwoyy1((&(*w_9)), xlen_17, X60Qx_174, ((NI64)IL64(9223372036854775807)));
            if  (X60QcanRaise_5) {
              return X60QcanRaise_5;}
            ;
            NB8 X60Qx_175 = nextRun_0_bufycwoyy1(w_9);
            if  (X60Qx_175) {
              while  (NIM_TRUE) {
                {
                  if  ((!((*w_9).sj_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_65;}
                  ;
                  XC2QXB4Qcz_66: ;
                  if  ((!((*w_9).si_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_65;}
                  ;
                  XC2QXB4Qct_63: ;
                  {
                    NI64 total_57 = z_14[(*w_9).j_0];
                    NI64 last_55 = ((NI64)((*w_9).i_0 + (*w_9).n_0));
                    NI64 at_128 = (*w_9).i_0;
                    if  (at_128 < last_55) {
                      while  (NIM_TRUE) {
                        {
                          NI64 start_20 = at_128;
                          NI64 stop_18 = min_3_sysvq0asl(((NI64)(start_20 + IL64(128))), last_55);
                          NU8 yes_36 = ((NU8)0ull);
                          NI64 i_67 = start_20;
                          if  (i_67 < stop_18) {
                            while  (NIM_TRUE) {
                              {
                                NU8 X60Qx_176;
                                if  ((!(xs_14[i_67] == ((NU32)0ull)))) {
                                  {
                                    X60Qx_176 = ((NU8)1ull);}}
                                else {
                                  {
                                    X60Qx_176 = ((NU8)0ull);}}
                                ;
                                yes_36 = ((NU8)(yes_36 + X60Qx_176));
                                i_67 = ((NI64)(i_67 + IL64(1)));}
                              if (!(i_67 < stop_18)) break;}}
                          ;
                          XC2QXB4Qlx_69: ;
                          at_128 = stop_18;
                          if  (IL64(5) == IL64(0)) {
                            {
                              total_57 = ((NI64)(total_57 + ((NI64)yes_36)));}}
                          else {
                            {
                              if  (IL64(5) == IL64(4)) {
                                {
                                  if  (((NU8)0ull) < yes_36) {
                                    {
                                      total_57 = ((NI64)IL64(1));
                                      at_128 = last_55;}}
                                  ;}}
                              else {
                                {
                                  if  (((NI64)yes_36) < ((NI64)(stop_18 - start_20))) {
                                    {
                                      total_57 = ((NI64)IL64(0));
                                      at_128 = last_55;}}
                                  ;}}
                              ;}}
                          ;}
                        if (!(at_128 < last_55)) break;}}
                    ;
                    XC2QXB4Qlx_67: ;
                    z_14[(*w_9).j_0] = total_57;}
                  goto XC2QXB4Qce_64;
                  XC2QXB4Qcl_65: ;
                  {
                    NI64 i_68 = (*w_9).i_0;
                    NI64 j_45 = (*w_9).j_0;
                    NI64 si_46 = (*w_9).si_0;
                    NI64 sj_42 = (*w_9).sj_0;
                    NI64 last_56 = (*w_9).n_0;
                    NI64 k_49 = IL64(0);
                    if  (k_49 < last_56) {
                      while  (NIM_TRUE) {
                        {
                          NB8 yes_37 = (!(xs_14[i_68] == ((NU32)0ull)));
                          if  (IL64(5) == IL64(0)) {
                            {
                              NI64 X60Qx_177;
                              if  (yes_37) {
                                {
                                  X60Qx_177 = ((NI64)IL64(1));}}
                              else {
                                {
                                  X60Qx_177 = ((NI64)IL64(0));}}
                              ;
                              z_14[j_45] = ((NI64)(z_14[j_45] + X60Qx_177));}}
                          else {
                            {
                              if  (IL64(5) == IL64(4)) {
                                {
                                  NI64 X60Qx_178;
                                  if  (yes_37) {
                                    {
                                      X60Qx_178 = ((NI64)IL64(1));}}
                                  else {
                                    {
                                      X60Qx_178 = z_14[j_45];}}
                                  ;
                                  z_14[j_45] = X60Qx_178;}}
                              else {
                                {
                                  NI64 X60Qx_179;
                                  if  (yes_37) {
                                    {
                                      X60Qx_179 = z_14[j_45];}}
                                  else {
                                    {
                                      X60Qx_179 = ((NI64)IL64(0));}}
                                  ;
                                  z_14[j_45] = X60Qx_179;}}
                              ;}}
                          ;
                          i_68 = ((NI64)(i_68 + si_46));
                          j_45 = ((NI64)(j_45 + sj_42));
                          k_49 = ((NI64)(k_49 + IL64(1)));}
                        if (!(k_49 < last_56)) break;}}
                    ;
                    XC2QXB4Qlx_71: ;}
                  XC2QXB4Qce_64: ;}
                X60Qx_175 = nextRun_0_bufycwoyy1(w_9);
                if (!(X60Qx_175)) break;}}
            ;
            XC2QXB4Qlx_61: ;}}
        ;}}
    break;
    case IL64(8):
    {
      {
        NU64* xs_15;
        {
          {
            xs_15 = (*(&(*x_8).d_00.u64_0)).first_0;
            returnLabelX60Qh_346: ;}}
        NU64* ys_15;
        {
          {
            ys_15 = (*(&(*x_8).d_00.u64_0)).first_0;
            returnLabelX60Qh_349: ;}}
        NU64* os_12;
        {
          {
            os_12 = (*(&(*x_8).d_00.u64_0)).first_0;
            returnLabelX60Qh_352: ;}}
        NI64 xlen_18;
        {
          {
            xlen_18 = (*(&(*x_8).d_00.u64_0)).count_0;
            returnLabelX60Qh_355: ;}}
        NI64 ylen_15;
        {
          {
            ylen_15 = (*(&(*x_8).d_00.u64_0)).count_0;
            returnLabelX60Qh_358: ;}}
        NI64 olen_15;
        {
          {
            olen_15 = (*(&(*x_8).d_00.u64_0)).count_0;
            returnLabelX60Qh_361: ;}}
        if  (op_6 == IL64(4)) {
          {
            NI64 X60Qx_180;
            {
              {
                X60Qx_180 = (*acc_1).len_0;
                returnLabelX60Qh_364: ;}}
            ErrorCode_0_sysvq0asl X60QcanRaise_6 = checkWalk_0_bufycwoyy1((&(*w_9)), xlen_18, X60Qx_180, ((NI64)IL64(9223372036854775807)));
            if  (X60QcanRaise_6) {
              return X60QcanRaise_6;}
            ;
            NB8 X60Qx_181 = nextRun_0_bufycwoyy1(w_9);
            if  (X60Qx_181) {
              while  (NIM_TRUE) {
                {
                  if  ((!((*w_9).sj_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_77;}
                  ;
                  XC2QXB4Qcz_78: ;
                  if  ((!((*w_9).si_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_77;}
                  ;
                  XC2QXB4Qct_75: ;
                  {
                    NI64 total_58 = z_14[(*w_9).j_0];
                    NI64 last_57 = ((NI64)((*w_9).i_0 + (*w_9).n_0));
                    NI64 at_129 = (*w_9).i_0;
                    if  (at_129 < last_57) {
                      while  (NIM_TRUE) {
                        {
                          NI64 start_21 = at_129;
                          NI64 stop_19 = min_3_sysvq0asl(((NI64)(start_21 + IL64(128))), last_57);
                          NU8 yes_38 = ((NU8)0ull);
                          NI64 i_69 = start_21;
                          if  (i_69 < stop_19) {
                            while  (NIM_TRUE) {
                              {
                                NU8 X60Qx_182;
                                if  ((!(xs_15[i_69] == ((NU64)0ull)))) {
                                  {
                                    X60Qx_182 = ((NU8)1ull);}}
                                else {
                                  {
                                    X60Qx_182 = ((NU8)0ull);}}
                                ;
                                yes_38 = ((NU8)(yes_38 + X60Qx_182));
                                i_69 = ((NI64)(i_69 + IL64(1)));}
                              if (!(i_69 < stop_19)) break;}}
                          ;
                          XC2QXB4Qlx_81: ;
                          at_129 = stop_19;
                          if  (IL64(4) == IL64(0)) {
                            {
                              total_58 = ((NI64)(total_58 + ((NI64)yes_38)));}}
                          else {
                            {
                              if  (IL64(4) == IL64(4)) {
                                {
                                  if  (((NU8)0ull) < yes_38) {
                                    {
                                      total_58 = ((NI64)IL64(1));
                                      at_129 = last_57;}}
                                  ;}}
                              else {
                                {
                                  if  (((NI64)yes_38) < ((NI64)(stop_19 - start_21))) {
                                    {
                                      total_58 = ((NI64)IL64(0));
                                      at_129 = last_57;}}
                                  ;}}
                              ;}}
                          ;}
                        if (!(at_129 < last_57)) break;}}
                    ;
                    XC2QXB4Qlx_79: ;
                    z_14[(*w_9).j_0] = total_58;}
                  goto XC2QXB4Qce_76;
                  XC2QXB4Qcl_77: ;
                  {
                    NI64 i_70 = (*w_9).i_0;
                    NI64 j_46 = (*w_9).j_0;
                    NI64 si_47 = (*w_9).si_0;
                    NI64 sj_43 = (*w_9).sj_0;
                    NI64 last_58 = (*w_9).n_0;
                    NI64 k_50 = IL64(0);
                    if  (k_50 < last_58) {
                      while  (NIM_TRUE) {
                        {
                          NB8 yes_39 = (!(xs_15[i_70] == ((NU64)0ull)));
                          if  (IL64(4) == IL64(0)) {
                            {
                              NI64 X60Qx_183;
                              if  (yes_39) {
                                {
                                  X60Qx_183 = ((NI64)IL64(1));}}
                              else {
                                {
                                  X60Qx_183 = ((NI64)IL64(0));}}
                              ;
                              z_14[j_46] = ((NI64)(z_14[j_46] + X60Qx_183));}}
                          else {
                            {
                              if  (IL64(4) == IL64(4)) {
                                {
                                  NI64 X60Qx_184;
                                  if  (yes_39) {
                                    {
                                      X60Qx_184 = ((NI64)IL64(1));}}
                                  else {
                                    {
                                      X60Qx_184 = z_14[j_46];}}
                                  ;
                                  z_14[j_46] = X60Qx_184;}}
                              else {
                                {
                                  NI64 X60Qx_185;
                                  if  (yes_39) {
                                    {
                                      X60Qx_185 = z_14[j_46];}}
                                  else {
                                    {
                                      X60Qx_185 = ((NI64)IL64(0));}}
                                  ;
                                  z_14[j_46] = X60Qx_185;}}
                              ;}}
                          ;
                          i_70 = ((NI64)(i_70 + si_47));
                          j_46 = ((NI64)(j_46 + sj_43));
                          k_50 = ((NI64)(k_50 + IL64(1)));}
                        if (!(k_50 < last_58)) break;}}
                    ;
                    XC2QXB4Qlx_83: ;}
                  XC2QXB4Qce_76: ;}
                X60Qx_181 = nextRun_0_bufycwoyy1(w_9);
                if (!(X60Qx_181)) break;}}
            ;
            XC2QXB4Qlx_73: ;}}
        else {
          {
            NI64 X60Qx_186;
            {
              {
                X60Qx_186 = (*acc_1).len_0;
                returnLabelX60Qh_367: ;}}
            ErrorCode_0_sysvq0asl X60QcanRaise_7 = checkWalk_0_bufycwoyy1((&(*w_9)), xlen_18, X60Qx_186, ((NI64)IL64(9223372036854775807)));
            if  (X60QcanRaise_7) {
              return X60QcanRaise_7;}
            ;
            NB8 X60Qx_187 = nextRun_0_bufycwoyy1(w_9);
            if  (X60Qx_187) {
              while  (NIM_TRUE) {
                {
                  if  ((!((*w_9).sj_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_89;}
                  ;
                  XC2QXB4Qcz_90: ;
                  if  ((!((*w_9).si_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_89;}
                  ;
                  XC2QXB4Qct_87: ;
                  {
                    NI64 total_59 = z_14[(*w_9).j_0];
                    NI64 last_59 = ((NI64)((*w_9).i_0 + (*w_9).n_0));
                    NI64 at_130 = (*w_9).i_0;
                    if  (at_130 < last_59) {
                      while  (NIM_TRUE) {
                        {
                          NI64 start_22 = at_130;
                          NI64 stop_20 = min_3_sysvq0asl(((NI64)(start_22 + IL64(128))), last_59);
                          NU8 yes_40 = ((NU8)0ull);
                          NI64 i_71 = start_22;
                          if  (i_71 < stop_20) {
                            while  (NIM_TRUE) {
                              {
                                NU8 X60Qx_188;
                                if  ((!(xs_15[i_71] == ((NU64)0ull)))) {
                                  {
                                    X60Qx_188 = ((NU8)1ull);}}
                                else {
                                  {
                                    X60Qx_188 = ((NU8)0ull);}}
                                ;
                                yes_40 = ((NU8)(yes_40 + X60Qx_188));
                                i_71 = ((NI64)(i_71 + IL64(1)));}
                              if (!(i_71 < stop_20)) break;}}
                          ;
                          XC2QXB4Qlx_93: ;
                          at_130 = stop_20;
                          if  (IL64(5) == IL64(0)) {
                            {
                              total_59 = ((NI64)(total_59 + ((NI64)yes_40)));}}
                          else {
                            {
                              if  (IL64(5) == IL64(4)) {
                                {
                                  if  (((NU8)0ull) < yes_40) {
                                    {
                                      total_59 = ((NI64)IL64(1));
                                      at_130 = last_59;}}
                                  ;}}
                              else {
                                {
                                  if  (((NI64)yes_40) < ((NI64)(stop_20 - start_22))) {
                                    {
                                      total_59 = ((NI64)IL64(0));
                                      at_130 = last_59;}}
                                  ;}}
                              ;}}
                          ;}
                        if (!(at_130 < last_59)) break;}}
                    ;
                    XC2QXB4Qlx_91: ;
                    z_14[(*w_9).j_0] = total_59;}
                  goto XC2QXB4Qce_88;
                  XC2QXB4Qcl_89: ;
                  {
                    NI64 i_72 = (*w_9).i_0;
                    NI64 j_47 = (*w_9).j_0;
                    NI64 si_48 = (*w_9).si_0;
                    NI64 sj_44 = (*w_9).sj_0;
                    NI64 last_60 = (*w_9).n_0;
                    NI64 k_51 = IL64(0);
                    if  (k_51 < last_60) {
                      while  (NIM_TRUE) {
                        {
                          NB8 yes_41 = (!(xs_15[i_72] == ((NU64)0ull)));
                          if  (IL64(5) == IL64(0)) {
                            {
                              NI64 X60Qx_189;
                              if  (yes_41) {
                                {
                                  X60Qx_189 = ((NI64)IL64(1));}}
                              else {
                                {
                                  X60Qx_189 = ((NI64)IL64(0));}}
                              ;
                              z_14[j_47] = ((NI64)(z_14[j_47] + X60Qx_189));}}
                          else {
                            {
                              if  (IL64(5) == IL64(4)) {
                                {
                                  NI64 X60Qx_190;
                                  if  (yes_41) {
                                    {
                                      X60Qx_190 = ((NI64)IL64(1));}}
                                  else {
                                    {
                                      X60Qx_190 = z_14[j_47];}}
                                  ;
                                  z_14[j_47] = X60Qx_190;}}
                              else {
                                {
                                  NI64 X60Qx_191;
                                  if  (yes_41) {
                                    {
                                      X60Qx_191 = z_14[j_47];}}
                                  else {
                                    {
                                      X60Qx_191 = ((NI64)IL64(0));}}
                                  ;
                                  z_14[j_47] = X60Qx_191;}}
                              ;}}
                          ;
                          i_72 = ((NI64)(i_72 + si_48));
                          j_47 = ((NI64)(j_47 + sj_44));
                          k_51 = ((NI64)(k_51 + IL64(1)));}
                        if (!(k_51 < last_60)) break;}}
                    ;
                    XC2QXB4Qlx_95: ;}
                  XC2QXB4Qce_88: ;}
                X60Qx_187 = nextRun_0_bufycwoyy1(w_9);
                if (!(X60Qx_187)) break;}}
            ;
            XC2QXB4Qlx_85: ;}}
        ;}}
    break;
    default:
    {
      {
        }}
    break;}
  return IL64(0);}
ErrorCode_0_sysvq0asl boolFold_0_fol00sf7x1(ReduceOp_0_opsouyxpu op_7, Walk_0_bufycwoyy1* w_10, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* x_9, seq_0_Iotb7mc_alg6wab0a* acc_2){
  NI64* z_15;
  {
    {
      NI64 X60QxX60Qh_371;
      {
        {
          X60QxX60Qh_371 = (*acc_2).len_0;
          returnLabelX60Qh_376: ;}}
      if  (X60QxX60Qh_371 == IL64(0)) {
        {
          z_15 = ((NI64*)((NI64)IL64(8)));}}
      else {
        {
          NI64* X60QxX60Qh_372;
          {
            {
              X60QxX60Qh_372 = (&(*(&(*acc_2))).data_0[IL64(0)]);
              returnLabelX60Qh_380: ;}}
          z_15 = ((NI64*)(&(*X60QxX60Qh_372)));}}
      ;
      returnLabelX60Qh_373: ;}}
  NB8* xs_16;
  {
    {
      xs_16 = (*(&(*x_9).d_00.b_0)).first_0;
      returnLabelX60Qh_383: ;}}
  switch (op_7){
    case IL64(0):
    {
      {
        NI64 X60Qx_192;
        {
          {
            X60Qx_192 = (*(&(*x_9).d_00.b_0)).count_0;
            returnLabelX60Qh_386: ;}}
        NI64 X60Qx_193;
        {
          {
            X60Qx_193 = (*acc_2).len_0;
            returnLabelX60Qh_389: ;}}
        ErrorCode_0_sysvq0asl X60QcanRaise_0 = checkWalk_0_bufycwoyy1((&(*w_10)), X60Qx_192, X60Qx_193, ((NI64)IL64(9223372036854775807)));
        if  (X60QcanRaise_0) {
          return X60QcanRaise_0;}
        ;
        NB8 X60Qx_194 = nextRun_0_bufycwoyy1(w_10);
        if  (X60Qx_194) {
          while  (NIM_TRUE) {
            {
              if  ((!((*w_10).sj_0 == IL64(0)))) {
                goto XC2QXB4Qcl_5;}
              ;
              XC2QXB4Qcz_6: ;
              if  ((!((*w_10).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_5;}
              ;
              XC2QXB4Qct_3: ;
              {
                NI64 total_60 = z_15[(*w_10).j_0];
                NI64 last_61 = ((NI64)((*w_10).i_0 + (*w_10).n_0));
                NI64 at_131 = (*w_10).i_0;
                if  (at_131 < last_61) {
                  while  (NIM_TRUE) {
                    {
                      NI64 start_23 = at_131;
                      NI64 stop_21 = min_3_sysvq0asl(((NI64)(start_23 + IL64(128))), last_61);
                      NU8 yes_42 = ((NU8)0ull);
                      NI64 i_73 = start_23;
                      if  (i_73 < stop_21) {
                        while  (NIM_TRUE) {
                          {
                            NU8 X60Qx_195;
                            if  (xs_16[i_73]) {
                              {
                                X60Qx_195 = ((NU8)1ull);}}
                            else {
                              {
                                X60Qx_195 = ((NU8)0ull);}}
                            ;
                            yes_42 = ((NU8)(yes_42 + X60Qx_195));
                            i_73 = ((NI64)(i_73 + IL64(1)));}
                          if (!(i_73 < stop_21)) break;}}
                      ;
                      XC2QXB4Qlx_9: ;
                      at_131 = stop_21;
                      if  (IL64(0) == IL64(0)) {
                        {
                          total_60 = ((NI64)(total_60 + ((NI64)yes_42)));}}
                      else {
                        {
                          if  (IL64(0) == IL64(4)) {
                            {
                              if  (((NU8)0ull) < yes_42) {
                                {
                                  total_60 = ((NI64)IL64(1));
                                  at_131 = last_61;}}
                              ;}}
                          else {
                            {
                              if  (((NI64)yes_42) < ((NI64)(stop_21 - start_23))) {
                                {
                                  total_60 = ((NI64)IL64(0));
                                  at_131 = last_61;}}
                              ;}}
                          ;}}
                      ;}
                    if (!(at_131 < last_61)) break;}}
                ;
                XC2QXB4Qlx_7: ;
                z_15[(*w_10).j_0] = total_60;}
              goto XC2QXB4Qce_4;
              XC2QXB4Qcl_5: ;
              {
                NI64 i_74 = (*w_10).i_0;
                NI64 j_48 = (*w_10).j_0;
                NI64 si_49 = (*w_10).si_0;
                NI64 sj_45 = (*w_10).sj_0;
                NI64 last_62 = (*w_10).n_0;
                NI64 k_52 = IL64(0);
                if  (k_52 < last_62) {
                  while  (NIM_TRUE) {
                    {
                      NB8 yes_43 = xs_16[i_74];
                      if  (IL64(0) == IL64(0)) {
                        {
                          NI64 X60Qx_196;
                          if  (yes_43) {
                            {
                              X60Qx_196 = ((NI64)IL64(1));}}
                          else {
                            {
                              X60Qx_196 = ((NI64)IL64(0));}}
                          ;
                          z_15[j_48] = ((NI64)(z_15[j_48] + X60Qx_196));}}
                      else {
                        {
                          if  (IL64(0) == IL64(4)) {
                            {
                              NI64 X60Qx_197;
                              if  (yes_43) {
                                {
                                  X60Qx_197 = ((NI64)IL64(1));}}
                              else {
                                {
                                  X60Qx_197 = z_15[j_48];}}
                              ;
                              z_15[j_48] = X60Qx_197;}}
                          else {
                            {
                              NI64 X60Qx_198;
                              if  (yes_43) {
                                {
                                  X60Qx_198 = z_15[j_48];}}
                              else {
                                {
                                  X60Qx_198 = ((NI64)IL64(0));}}
                              ;
                              z_15[j_48] = X60Qx_198;}}
                          ;}}
                      ;
                      i_74 = ((NI64)(i_74 + si_49));
                      j_48 = ((NI64)(j_48 + sj_45));
                      k_52 = ((NI64)(k_52 + IL64(1)));}
                    if (!(k_52 < last_62)) break;}}
                ;
                XC2QXB4Qlx_11: ;}
              XC2QXB4Qce_4: ;}
            X60Qx_194 = nextRun_0_bufycwoyy1(w_10);
            if (!(X60Qx_194)) break;}}
        ;
        XC2QXB4Qlx_1: ;}}
    break;
    case IL64(4):
    case IL64(2):
    {
      {
        NI64 X60Qx_199;
        {
          {
            X60Qx_199 = (*(&(*x_9).d_00.b_0)).count_0;
            returnLabelX60Qh_392: ;}}
        NI64 X60Qx_200;
        {
          {
            X60Qx_200 = (*acc_2).len_0;
            returnLabelX60Qh_395: ;}}
        ErrorCode_0_sysvq0asl X60QcanRaise_1 = checkWalk_0_bufycwoyy1((&(*w_10)), X60Qx_199, X60Qx_200, ((NI64)IL64(9223372036854775807)));
        if  (X60QcanRaise_1) {
          return X60QcanRaise_1;}
        ;
        NB8 X60Qx_201 = nextRun_0_bufycwoyy1(w_10);
        if  (X60Qx_201) {
          while  (NIM_TRUE) {
            {
              if  ((!((*w_10).sj_0 == IL64(0)))) {
                goto XC2QXB4Qcl_17;}
              ;
              XC2QXB4Qcz_18: ;
              if  ((!((*w_10).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_17;}
              ;
              XC2QXB4Qct_15: ;
              {
                NI64 total_61 = z_15[(*w_10).j_0];
                NI64 last_63 = ((NI64)((*w_10).i_0 + (*w_10).n_0));
                NI64 at_132 = (*w_10).i_0;
                if  (at_132 < last_63) {
                  while  (NIM_TRUE) {
                    {
                      NI64 start_24 = at_132;
                      NI64 stop_22 = min_3_sysvq0asl(((NI64)(start_24 + IL64(128))), last_63);
                      NU8 yes_44 = ((NU8)0ull);
                      NI64 i_75 = start_24;
                      if  (i_75 < stop_22) {
                        while  (NIM_TRUE) {
                          {
                            NU8 X60Qx_202;
                            if  (xs_16[i_75]) {
                              {
                                X60Qx_202 = ((NU8)1ull);}}
                            else {
                              {
                                X60Qx_202 = ((NU8)0ull);}}
                            ;
                            yes_44 = ((NU8)(yes_44 + X60Qx_202));
                            i_75 = ((NI64)(i_75 + IL64(1)));}
                          if (!(i_75 < stop_22)) break;}}
                      ;
                      XC2QXB4Qlx_21: ;
                      at_132 = stop_22;
                      if  (IL64(4) == IL64(0)) {
                        {
                          total_61 = ((NI64)(total_61 + ((NI64)yes_44)));}}
                      else {
                        {
                          if  (IL64(4) == IL64(4)) {
                            {
                              if  (((NU8)0ull) < yes_44) {
                                {
                                  total_61 = ((NI64)IL64(1));
                                  at_132 = last_63;}}
                              ;}}
                          else {
                            {
                              if  (((NI64)yes_44) < ((NI64)(stop_22 - start_24))) {
                                {
                                  total_61 = ((NI64)IL64(0));
                                  at_132 = last_63;}}
                              ;}}
                          ;}}
                      ;}
                    if (!(at_132 < last_63)) break;}}
                ;
                XC2QXB4Qlx_19: ;
                z_15[(*w_10).j_0] = total_61;}
              goto XC2QXB4Qce_16;
              XC2QXB4Qcl_17: ;
              {
                NI64 i_76 = (*w_10).i_0;
                NI64 j_49 = (*w_10).j_0;
                NI64 si_50 = (*w_10).si_0;
                NI64 sj_46 = (*w_10).sj_0;
                NI64 last_64 = (*w_10).n_0;
                NI64 k_53 = IL64(0);
                if  (k_53 < last_64) {
                  while  (NIM_TRUE) {
                    {
                      NB8 yes_45 = xs_16[i_76];
                      if  (IL64(4) == IL64(0)) {
                        {
                          NI64 X60Qx_203;
                          if  (yes_45) {
                            {
                              X60Qx_203 = ((NI64)IL64(1));}}
                          else {
                            {
                              X60Qx_203 = ((NI64)IL64(0));}}
                          ;
                          z_15[j_49] = ((NI64)(z_15[j_49] + X60Qx_203));}}
                      else {
                        {
                          if  (IL64(4) == IL64(4)) {
                            {
                              NI64 X60Qx_204;
                              if  (yes_45) {
                                {
                                  X60Qx_204 = ((NI64)IL64(1));}}
                              else {
                                {
                                  X60Qx_204 = z_15[j_49];}}
                              ;
                              z_15[j_49] = X60Qx_204;}}
                          else {
                            {
                              NI64 X60Qx_205;
                              if  (yes_45) {
                                {
                                  X60Qx_205 = z_15[j_49];}}
                              else {
                                {
                                  X60Qx_205 = ((NI64)IL64(0));}}
                              ;
                              z_15[j_49] = X60Qx_205;}}
                          ;}}
                      ;
                      i_76 = ((NI64)(i_76 + si_50));
                      j_49 = ((NI64)(j_49 + sj_46));
                      k_53 = ((NI64)(k_53 + IL64(1)));}
                    if (!(k_53 < last_64)) break;}}
                ;
                XC2QXB4Qlx_23: ;}
              XC2QXB4Qce_16: ;}
            X60Qx_201 = nextRun_0_bufycwoyy1(w_10);
            if (!(X60Qx_201)) break;}}
        ;
        XC2QXB4Qlx_13: ;}}
    break;
    case IL64(1):
    case IL64(5):
    case IL64(3):
    {
      {
        NI64 X60Qx_206;
        {
          {
            X60Qx_206 = (*(&(*x_9).d_00.b_0)).count_0;
            returnLabelX60Qh_398: ;}}
        NI64 X60Qx_207;
        {
          {
            X60Qx_207 = (*acc_2).len_0;
            returnLabelX60Qh_401: ;}}
        ErrorCode_0_sysvq0asl X60QcanRaise_2 = checkWalk_0_bufycwoyy1((&(*w_10)), X60Qx_206, X60Qx_207, ((NI64)IL64(9223372036854775807)));
        if  (X60QcanRaise_2) {
          return X60QcanRaise_2;}
        ;
        NB8 X60Qx_208 = nextRun_0_bufycwoyy1(w_10);
        if  (X60Qx_208) {
          while  (NIM_TRUE) {
            {
              if  ((!((*w_10).sj_0 == IL64(0)))) {
                goto XC2QXB4Qcl_29;}
              ;
              XC2QXB4Qcz_30: ;
              if  ((!((*w_10).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_29;}
              ;
              XC2QXB4Qct_27: ;
              {
                NI64 total_62 = z_15[(*w_10).j_0];
                NI64 last_65 = ((NI64)((*w_10).i_0 + (*w_10).n_0));
                NI64 at_133 = (*w_10).i_0;
                if  (at_133 < last_65) {
                  while  (NIM_TRUE) {
                    {
                      NI64 start_25 = at_133;
                      NI64 stop_23 = min_3_sysvq0asl(((NI64)(start_25 + IL64(128))), last_65);
                      NU8 yes_46 = ((NU8)0ull);
                      NI64 i_77 = start_25;
                      if  (i_77 < stop_23) {
                        while  (NIM_TRUE) {
                          {
                            NU8 X60Qx_209;
                            if  (xs_16[i_77]) {
                              {
                                X60Qx_209 = ((NU8)1ull);}}
                            else {
                              {
                                X60Qx_209 = ((NU8)0ull);}}
                            ;
                            yes_46 = ((NU8)(yes_46 + X60Qx_209));
                            i_77 = ((NI64)(i_77 + IL64(1)));}
                          if (!(i_77 < stop_23)) break;}}
                      ;
                      XC2QXB4Qlx_33: ;
                      at_133 = stop_23;
                      if  (IL64(5) == IL64(0)) {
                        {
                          total_62 = ((NI64)(total_62 + ((NI64)yes_46)));}}
                      else {
                        {
                          if  (IL64(5) == IL64(4)) {
                            {
                              if  (((NU8)0ull) < yes_46) {
                                {
                                  total_62 = ((NI64)IL64(1));
                                  at_133 = last_65;}}
                              ;}}
                          else {
                            {
                              if  (((NI64)yes_46) < ((NI64)(stop_23 - start_25))) {
                                {
                                  total_62 = ((NI64)IL64(0));
                                  at_133 = last_65;}}
                              ;}}
                          ;}}
                      ;}
                    if (!(at_133 < last_65)) break;}}
                ;
                XC2QXB4Qlx_31: ;
                z_15[(*w_10).j_0] = total_62;}
              goto XC2QXB4Qce_28;
              XC2QXB4Qcl_29: ;
              {
                NI64 i_78 = (*w_10).i_0;
                NI64 j_50 = (*w_10).j_0;
                NI64 si_51 = (*w_10).si_0;
                NI64 sj_47 = (*w_10).sj_0;
                NI64 last_66 = (*w_10).n_0;
                NI64 k_54 = IL64(0);
                if  (k_54 < last_66) {
                  while  (NIM_TRUE) {
                    {
                      NB8 yes_47 = xs_16[i_78];
                      if  (IL64(5) == IL64(0)) {
                        {
                          NI64 X60Qx_210;
                          if  (yes_47) {
                            {
                              X60Qx_210 = ((NI64)IL64(1));}}
                          else {
                            {
                              X60Qx_210 = ((NI64)IL64(0));}}
                          ;
                          z_15[j_50] = ((NI64)(z_15[j_50] + X60Qx_210));}}
                      else {
                        {
                          if  (IL64(5) == IL64(4)) {
                            {
                              NI64 X60Qx_211;
                              if  (yes_47) {
                                {
                                  X60Qx_211 = ((NI64)IL64(1));}}
                              else {
                                {
                                  X60Qx_211 = z_15[j_50];}}
                              ;
                              z_15[j_50] = X60Qx_211;}}
                          else {
                            {
                              NI64 X60Qx_212;
                              if  (yes_47) {
                                {
                                  X60Qx_212 = z_15[j_50];}}
                              else {
                                {
                                  X60Qx_212 = ((NI64)IL64(0));}}
                              ;
                              z_15[j_50] = X60Qx_212;}}
                          ;}}
                      ;
                      i_78 = ((NI64)(i_78 + si_51));
                      j_50 = ((NI64)(j_50 + sj_47));
                      k_54 = ((NI64)(k_54 + IL64(1)));}
                    if (!(k_54 < last_66)) break;}}
                ;
                XC2QXB4Qlx_35: ;}
              XC2QXB4Qce_28: ;}
            X60Qx_208 = nextRun_0_bufycwoyy1(w_10);
            if (!(X60Qx_208)) break;}}
        ;
        XC2QXB4Qlx_25: ;}}
    break;
    case IL64(6):
    case IL64(7):
    {
      {
        }}
    break;}
  return IL64(0);}
ErrorCode_0_sysvq0asl complexProduct_0_fol00sf7x1(Walk_0_bufycwoyy1* w_12, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* x_11, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* o_1){
  switch ((*x_11).d_00.dtype_0){
    case IL64(9):
    {
      {
        NF32* xs_17 = rowOf_0_Ie8l312_ariqv3zzs((&(*x_11).d_00.f32_0));
        NF32* ys_16 = rowOf_0_Ie8l312_ariqv3zzs((&(*x_11).d_00.f32_0));
        NF32* os_13 = rowToWrite_0_Iav7ru5_ariqv3zzs((&(*o_1).d_00.f32_0));
        NI64 X60Qx_213 = len_0_Iowabi61_ariqv3zzs((&(*x_11).d_00.f32_0));
        NI64 xlen_19 = ((NI64)(X60Qx_213 / IL64(2)));
        NI64 X60Qx_214 = len_0_Iowabi61_ariqv3zzs((&(*x_11).d_00.f32_0));
        NI64 ylen_16 = ((NI64)(X60Qx_214 / IL64(2)));
        NI64 X60Qx_215 = len_0_Iowabi61_ariqv3zzs((&(*o_1).d_00.f32_0));
        NI64 olen_16 = ((NI64)(X60Qx_215 / IL64(2)));
        ErrorCode_0_sysvq0asl X60QcanRaise_0 = checkWalk_0_bufycwoyy1((&(*w_12)), xlen_19, olen_16, ((NI64)IL64(9223372036854775807)));
        if  (X60QcanRaise_0) {
          return X60QcanRaise_0;}
        ;
        {
          NI64 k_56 = IL64(0);
          NB8 X60Qx_216 = nextRun_0_bufycwoyy1(w_12);
          if  (X60Qx_216) {
            while  (NIM_TRUE) {
              {
                NI64 i_79 = (*w_12).i_0;
                NI64 j_51 = (*w_12).j_0;
                NI64 si_52 = (*w_12).si_0;
                NI64 sj_48 = (*w_12).sj_0;
                NI64 last_67 = ((NI64)(k_56 + (*w_12).n_0));
                if  (k_56 < last_67) {
                  while  (NIM_TRUE) {
                    {
                      NF64 re_6 = productRe_0_coml2yl7h1(((NF64)os_13[((NI64)(IL64(2) * j_51))]), ((NF64)os_13[((NI64)(((NI64)(IL64(2) * j_51)) + IL64(1)))]), ((NF64)xs_17[((NI64)(IL64(2) * i_79))]), ((NF64)xs_17[((NI64)(((NI64)(IL64(2) * i_79)) + IL64(1)))]), NIM_TRUE);
                      NF64 im_6 = productIm_0_coml2yl7h1(((NF64)os_13[((NI64)(IL64(2) * j_51))]), ((NF64)os_13[((NI64)(((NI64)(IL64(2) * j_51)) + IL64(1)))]), ((NF64)xs_17[((NI64)(IL64(2) * i_79))]), ((NF64)xs_17[((NI64)(((NI64)(IL64(2) * i_79)) + IL64(1)))]), NIM_TRUE);
                      NF32 X60Qx_217 = single_1_sincritmb(re_6);
                      os_13[((NI64)(IL64(2) * j_51))] = X60Qx_217;
                      NF32 X60Qx_218 = single_1_sincritmb(im_6);
                      os_13[((NI64)(((NI64)(IL64(2) * j_51)) + IL64(1)))] = X60Qx_218;
                      i_79 = ((NI64)(i_79 + si_52));
                      j_51 = ((NI64)(j_51 + sj_48));
                      k_56 = ((NI64)(k_56 + IL64(1)));}
                    if (!(k_56 < last_67)) break;}}
                ;
                XC2QXB4Qlx_4: ;}
              X60Qx_216 = nextRun_0_bufycwoyy1(w_12);
              if (!(X60Qx_216)) break;}}
          ;
          XC2QXB4Qlx_2: ;}}}
    break;
    case IL64(10):
    {
      {
        NF64* xs_18 = rowOf_0_I4v07vq_ariqv3zzs((&(*x_11).d_00.f64_0));
        NF64* ys_17 = rowOf_0_I4v07vq_ariqv3zzs((&(*x_11).d_00.f64_0));
        NF64* os_14 = rowToWrite_0_I9thl401_ariqv3zzs((&(*o_1).d_00.f64_0));
        NI64 X60Qx_219 = len_0_Ih1a9gj1_ariqv3zzs((&(*x_11).d_00.f64_0));
        NI64 xlen_20 = ((NI64)(X60Qx_219 / IL64(2)));
        NI64 X60Qx_220 = len_0_Ih1a9gj1_ariqv3zzs((&(*x_11).d_00.f64_0));
        NI64 ylen_17 = ((NI64)(X60Qx_220 / IL64(2)));
        NI64 X60Qx_221 = len_0_Ih1a9gj1_ariqv3zzs((&(*o_1).d_00.f64_0));
        NI64 olen_17 = ((NI64)(X60Qx_221 / IL64(2)));
        ErrorCode_0_sysvq0asl X60QcanRaise_1 = checkWalk_0_bufycwoyy1((&(*w_12)), xlen_20, olen_17, ((NI64)IL64(9223372036854775807)));
        if  (X60QcanRaise_1) {
          return X60QcanRaise_1;}
        ;
        {
          NI64 k_57 = IL64(0);
          NB8 X60Qx_222 = nextRun_0_bufycwoyy1(w_12);
          if  (X60Qx_222) {
            while  (NIM_TRUE) {
              {
                NI64 i_80 = (*w_12).i_0;
                NI64 j_52 = (*w_12).j_0;
                NI64 si_53 = (*w_12).si_0;
                NI64 sj_49 = (*w_12).sj_0;
                NI64 last_68 = ((NI64)(k_57 + (*w_12).n_0));
                if  (k_57 < last_68) {
                  while  (NIM_TRUE) {
                    {
                      NF64 re_9 = productRe_0_coml2yl7h1(os_14[((NI64)(IL64(2) * j_52))], os_14[((NI64)(((NI64)(IL64(2) * j_52)) + IL64(1)))], xs_18[((NI64)(IL64(2) * i_80))], xs_18[((NI64)(((NI64)(IL64(2) * i_80)) + IL64(1)))], NIM_FALSE);
                      NF64 im_9 = productIm_0_coml2yl7h1(os_14[((NI64)(IL64(2) * j_52))], os_14[((NI64)(((NI64)(IL64(2) * j_52)) + IL64(1)))], xs_18[((NI64)(IL64(2) * i_80))], xs_18[((NI64)(((NI64)(IL64(2) * i_80)) + IL64(1)))], NIM_FALSE);
                      os_14[((NI64)(IL64(2) * j_52))] = re_9;
                      os_14[((NI64)(((NI64)(IL64(2) * j_52)) + IL64(1)))] = im_9;
                      i_80 = ((NI64)(i_80 + si_53));
                      j_52 = ((NI64)(j_52 + sj_49));
                      k_57 = ((NI64)(k_57 + IL64(1)));}
                    if (!(k_57 < last_68)) break;}}
                ;
                XC2QXB4Qlx_9: ;}
              X60Qx_222 = nextRun_0_bufycwoyy1(w_12);
              if (!(X60Qx_222)) break;}}
          ;
          XC2QXB4Qlx_7: ;}}}
    break;
    default:
    {
      {
        }}
    break;}
  return IL64(0);}
void firstPlacesIn_0_fol00sf7x1(BinaryOp_0_opsouyxpu op_9, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* x_15, seq_0_Iotb7mc_alg6wab0a lanes_1, NI64 n_3, NI64 step_1, NI64* z_11){
  switch ((*x_15).d_00.dtype_0){
    case IL64(1):
    {
      {
        NI8* X60Qx_223;
        {
          {
            X60Qx_223 = (*(&(*x_15).d_00.i8_0)).first_0;
            returnLabelX60Qh_404: ;}}
        firstPlaces_0_I4ogt9_fol00sf7x1(op_9, X60Qx_223, lanes_1, n_3, step_1, z_11);}}
    break;
    case IL64(2):
    {
      {
        NI16* X60Qx_224;
        {
          {
            X60Qx_224 = (*(&(*x_15).d_00.i16_0)).first_0;
            returnLabelX60Qh_407: ;}}
        firstPlaces_0_Ij1rjww1_fol00sf7x1(op_9, X60Qx_224, lanes_1, n_3, step_1, z_11);}}
    break;
    case IL64(3):
    {
      {
        NI32* X60Qx_225;
        {
          {
            X60Qx_225 = (*(&(*x_15).d_00.i32_0)).first_0;
            returnLabelX60Qh_410: ;}}
        firstPlaces_0_I0f11jp1_fol00sf7x1(op_9, X60Qx_225, lanes_1, n_3, step_1, z_11);}}
    break;
    case IL64(4):
    {
      {
        NI64* X60Qx_226;
        {
          {
            X60Qx_226 = (*(&(*x_15).d_00.i64_0)).first_0;
            returnLabelX60Qh_413: ;}}
        firstPlaces_0_Iqxg6pw1_fol00sf7x1(op_9, X60Qx_226, lanes_1, n_3, step_1, z_11);}}
    break;
    case IL64(5):
    {
      {
        NU8* X60Qx_227;
        {
          {
            X60Qx_227 = (*(&(*x_15).d_00.u8_0)).first_0;
            returnLabelX60Qh_416: ;}}
        firstPlaces_0_I1ydjx7_fol00sf7x1(op_9, X60Qx_227, lanes_1, n_3, step_1, z_11);}}
    break;
    case IL64(6):
    {
      {
        NU16* X60Qx_228;
        {
          {
            X60Qx_228 = (*(&(*x_15).d_00.u16_0)).first_0;
            returnLabelX60Qh_419: ;}}
        firstPlaces_0_I6qlfvl1_fol00sf7x1(op_9, X60Qx_228, lanes_1, n_3, step_1, z_11);}}
    break;
    case IL64(7):
    {
      {
        NU32* X60Qx_229;
        {
          {
            X60Qx_229 = (*(&(*x_15).d_00.u32_0)).first_0;
            returnLabelX60Qh_422: ;}}
        firstPlaces_0_Ijxlmym1_fol00sf7x1(op_9, X60Qx_229, lanes_1, n_3, step_1, z_11);}}
    break;
    case IL64(8):
    {
      {
        NU64* X60Qx_230;
        {
          {
            X60Qx_230 = (*(&(*x_15).d_00.u64_0)).first_0;
            returnLabelX60Qh_425: ;}}
        firstPlaces_0_Ig8exin1_fol00sf7x1(op_9, X60Qx_230, lanes_1, n_3, step_1, z_11);}}
    break;
    case IL64(9):
    {
      {
        NF32* X60Qx_231;
        {
          {
            X60Qx_231 = (*(&(*x_15).d_00.f32_0)).first_0;
            returnLabelX60Qh_428: ;}}
        firstPlaces_0_I3wfllb1_fol00sf7x1(op_9, X60Qx_231, lanes_1, n_3, step_1, z_11);}}
    break;
    case IL64(10):
    {
      {
        NF64* X60Qx_232;
        {
          {
            X60Qx_232 = (*(&(*x_15).d_00.f64_0)).first_0;
            returnLabelX60Qh_431: ;}}
        firstPlaces_0_I3jc90i1_fol00sf7x1(op_9, X60Qx_232, lanes_1, n_3, step_1, z_11);}}
    break;
    case IL64(0):
    case IL64(11):
    case IL64(12):
    {
      {
        }}
    break;}}
ErrorCode_0_sysvq0asl floatScan_0_fol00sf7x1(NB8 sums_0, Walk_0_bufycwoyy1* w_17, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* x_17, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* o_2, NI64 lane_1){
  switch ((*x_17).d_00.dtype_0){
    case IL64(9):
    {
      {
        NF32* xs_19;
        {
          {
            xs_19 = (*(&(*x_17).d_00.f32_0)).first_0;
            returnLabelX60Qh_434: ;}}
        NF32* ys_18;
        {
          {
            ys_18 = (*(&(*x_17).d_00.f32_0)).first_0;
            returnLabelX60Qh_437: ;}}
        NF32* orow_4;
        {
          {
            orow_4 = (*(&(*o_2).d_00.f32_0)).first_0;
            returnLabelX60Qh_440: ;}}
        NI64 xlen_21;
        {
          {
            xlen_21 = (*(&(*x_17).d_00.f32_0)).count_0;
            returnLabelX60Qh_443: ;}}
        NI64 ylen_18;
        {
          {
            ylen_18 = (*(&(*x_17).d_00.f32_0)).count_0;
            returnLabelX60Qh_446: ;}}
        NI64 olen_18;
        {
          {
            olen_18 = (*(&(*o_2).d_00.f32_0)).count_0;
            returnLabelX60Qh_449: ;}}
        NF32 run_1 = xs_19[(*w_17).i_0];
        if  (sums_0) {
          {
            NI64 left_1 = IL64(0);
            ErrorCode_0_sysvq0asl X60QcanRaise_0 = checkWalk_0_bufycwoyy1((&(*w_17)), xlen_21, xlen_21, olen_18);
            if  (X60QcanRaise_0) {
              return X60QcanRaise_0;}
            ;
            {
              NI64 k_59 = IL64(0);
              NB8 X60Qx_233 = nextRun_0_bufycwoyy1(w_17);
              if  (X60Qx_233) {
                while  (NIM_TRUE) {
                  {
                    NI64 i_82 = (*w_17).i_0;
                    NI64 j_53 = (*w_17).j_0;
                    NI64 si_54 = (*w_17).si_0;
                    NI64 sj_50 = (*w_17).sj_0;
                    NI64 last_69 = ((NI64)(k_59 + (*w_17).n_0));
                    if  (k_59 < last_69) {
                      while  (NIM_TRUE) {
                        {
                          if  (left_1 == IL64(0)) {
                            {
                              run_1 = single_1_sincritmb(0.0);
                              left_1 = lane_1;}}
                          ;
                          left_1 = ((NI64)(left_1 - IL64(1)));
                          run_1 = plain_2_plaeghy0s(IL64(0), run_1, xs_19[i_82]);
                          orow_4[k_59] = run_1;
                          i_82 = ((NI64)(i_82 + si_54));
                          j_53 = ((NI64)(j_53 + sj_50));
                          k_59 = ((NI64)(k_59 + IL64(1)));}
                        if (!(k_59 < last_69)) break;}}
                    ;
                    XC2QXB4Qlx_4: ;}
                  X60Qx_233 = nextRun_0_bufycwoyy1(w_17);
                  if (!(X60Qx_233)) break;}}
              ;
              XC2QXB4Qlx_2: ;}}}
        else {
          {
            NI64 left_2 = IL64(0);
            ErrorCode_0_sysvq0asl X60QcanRaise_1 = checkWalk_0_bufycwoyy1((&(*w_17)), xlen_21, xlen_21, olen_18);
            if  (X60QcanRaise_1) {
              return X60QcanRaise_1;}
            ;
            {
              NI64 k_60 = IL64(0);
              NB8 X60Qx_234 = nextRun_0_bufycwoyy1(w_17);
              if  (X60Qx_234) {
                while  (NIM_TRUE) {
                  {
                    NI64 i_83 = (*w_17).i_0;
                    NI64 j_54 = (*w_17).j_0;
                    NI64 si_55 = (*w_17).si_0;
                    NI64 sj_51 = (*w_17).sj_0;
                    NI64 last_70 = ((NI64)(k_60 + (*w_17).n_0));
                    if  (k_60 < last_70) {
                      while  (NIM_TRUE) {
                        {
                          if  (left_2 == IL64(0)) {
                            {
                              run_1 = single_1_sincritmb(1.0);
                              left_2 = lane_1;}}
                          ;
                          left_2 = ((NI64)(left_2 - IL64(1)));
                          run_1 = plain_2_plaeghy0s(IL64(2), run_1, xs_19[i_83]);
                          orow_4[k_60] = run_1;
                          i_83 = ((NI64)(i_83 + si_55));
                          j_54 = ((NI64)(j_54 + sj_51));
                          k_60 = ((NI64)(k_60 + IL64(1)));}
                        if (!(k_60 < last_70)) break;}}
                    ;
                    XC2QXB4Qlx_9: ;}
                  X60Qx_234 = nextRun_0_bufycwoyy1(w_17);
                  if (!(X60Qx_234)) break;}}
              ;
              XC2QXB4Qlx_7: ;}}}
        ;}}
    break;
    case IL64(10):
    {
      {
        NF64* xs_20;
        {
          {
            xs_20 = (*(&(*x_17).d_00.f64_0)).first_0;
            returnLabelX60Qh_452: ;}}
        NF64* ys_19;
        {
          {
            ys_19 = (*(&(*x_17).d_00.f64_0)).first_0;
            returnLabelX60Qh_455: ;}}
        NF64* orow_5;
        {
          {
            orow_5 = (*(&(*o_2).d_00.f64_0)).first_0;
            returnLabelX60Qh_458: ;}}
        NI64 xlen_22;
        {
          {
            xlen_22 = (*(&(*x_17).d_00.f64_0)).count_0;
            returnLabelX60Qh_461: ;}}
        NI64 ylen_19;
        {
          {
            ylen_19 = (*(&(*x_17).d_00.f64_0)).count_0;
            returnLabelX60Qh_464: ;}}
        NI64 olen_19;
        {
          {
            olen_19 = (*(&(*o_2).d_00.f64_0)).count_0;
            returnLabelX60Qh_467: ;}}
        NF64 run_2 = xs_20[(*w_17).i_0];
        if  (sums_0) {
          {
            NI64 left_3 = IL64(0);
            ErrorCode_0_sysvq0asl X60QcanRaise_2 = checkWalk_0_bufycwoyy1((&(*w_17)), xlen_22, xlen_22, olen_19);
            if  (X60QcanRaise_2) {
              return X60QcanRaise_2;}
            ;
            {
              NI64 k_61 = IL64(0);
              NB8 X60Qx_235 = nextRun_0_bufycwoyy1(w_17);
              if  (X60Qx_235) {
                while  (NIM_TRUE) {
                  {
                    NI64 i_84 = (*w_17).i_0;
                    NI64 j_55 = (*w_17).j_0;
                    NI64 si_56 = (*w_17).si_0;
                    NI64 sj_52 = (*w_17).sj_0;
                    NI64 last_71 = ((NI64)(k_61 + (*w_17).n_0));
                    if  (k_61 < last_71) {
                      while  (NIM_TRUE) {
                        {
                          if  (left_3 == IL64(0)) {
                            {
                              NF32 X60Qx_236 = single_1_sincritmb(0.0);
                              run_2 = ((NF64)X60Qx_236);
                              left_3 = lane_1;}}
                          ;
                          left_3 = ((NI64)(left_3 - IL64(1)));
                          run_2 = plain_1_plaeghy0s(IL64(0), run_2, xs_20[i_84]);
                          orow_5[k_61] = run_2;
                          i_84 = ((NI64)(i_84 + si_56));
                          j_55 = ((NI64)(j_55 + sj_52));
                          k_61 = ((NI64)(k_61 + IL64(1)));}
                        if (!(k_61 < last_71)) break;}}
                    ;
                    XC2QXB4Qlx_14: ;}
                  X60Qx_235 = nextRun_0_bufycwoyy1(w_17);
                  if (!(X60Qx_235)) break;}}
              ;
              XC2QXB4Qlx_12: ;}}}
        else {
          {
            NI64 left_4 = IL64(0);
            ErrorCode_0_sysvq0asl X60QcanRaise_3 = checkWalk_0_bufycwoyy1((&(*w_17)), xlen_22, xlen_22, olen_19);
            if  (X60QcanRaise_3) {
              return X60QcanRaise_3;}
            ;
            {
              NI64 k_62 = IL64(0);
              NB8 X60Qx_237 = nextRun_0_bufycwoyy1(w_17);
              if  (X60Qx_237) {
                while  (NIM_TRUE) {
                  {
                    NI64 i_85 = (*w_17).i_0;
                    NI64 j_56 = (*w_17).j_0;
                    NI64 si_57 = (*w_17).si_0;
                    NI64 sj_53 = (*w_17).sj_0;
                    NI64 last_72 = ((NI64)(k_62 + (*w_17).n_0));
                    if  (k_62 < last_72) {
                      while  (NIM_TRUE) {
                        {
                          if  (left_4 == IL64(0)) {
                            {
                              NF32 X60Qx_238 = single_1_sincritmb(1.0);
                              run_2 = ((NF64)X60Qx_238);
                              left_4 = lane_1;}}
                          ;
                          left_4 = ((NI64)(left_4 - IL64(1)));
                          run_2 = plain_1_plaeghy0s(IL64(2), run_2, xs_20[i_85]);
                          orow_5[k_62] = run_2;
                          i_85 = ((NI64)(i_85 + si_57));
                          j_56 = ((NI64)(j_56 + sj_53));
                          k_62 = ((NI64)(k_62 + IL64(1)));}
                        if (!(k_62 < last_72)) break;}}
                    ;
                    XC2QXB4Qlx_19: ;}
                  X60Qx_237 = nextRun_0_bufycwoyy1(w_17);
                  if (!(X60Qx_237)) break;}}
              ;
              XC2QXB4Qlx_17: ;}}}
        ;}}
    break;
    default:
    {
      {
        }}
    break;}
  return IL64(0);}
ErrorCode_0_sysvq0asl signedScan_0_fol00sf7x1(NB8 sums_1, Walk_0_bufycwoyy1* w_18, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* x_18, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* o_3, NI64 lane_2){
  NI64* z_26;
  {
    {
      z_26 = (*(&(*o_3).d_00.i64_0)).first_0;
      returnLabelX60Qh_470: ;}}
  NI64 run_3 = ((NI64)IL64(0));
  switch ((*x_18).d_00.dtype_0){
    case IL64(1):
    {
      {
        NI8* xs_21;
        {
          {
            xs_21 = (*(&(*x_18).d_00.i8_0)).first_0;
            returnLabelX60Qh_473: ;}}
        NI8* ys_20;
        {
          {
            ys_20 = (*(&(*x_18).d_00.i8_0)).first_0;
            returnLabelX60Qh_476: ;}}
        NI8* os_15;
        {
          {
            os_15 = (*(&(*x_18).d_00.i8_0)).first_0;
            returnLabelX60Qh_479: ;}}
        NI64 xlen_23;
        {
          {
            xlen_23 = (*(&(*x_18).d_00.i8_0)).count_0;
            returnLabelX60Qh_482: ;}}
        NI64 ylen_20;
        {
          {
            ylen_20 = (*(&(*x_18).d_00.i8_0)).count_0;
            returnLabelX60Qh_485: ;}}
        NI64 olen_20;
        {
          {
            olen_20 = (*(&(*x_18).d_00.i8_0)).count_0;
            returnLabelX60Qh_488: ;}}
        if  (sums_1) {
          {
            NI64 left_5 = IL64(0);
            NI64 X60Qx_239;
            {
              {
                X60Qx_239 = (*(&(*o_3).d_00.i64_0)).count_0;
                returnLabelX60Qh_491: ;}}
            ErrorCode_0_sysvq0asl X60QcanRaise_0 = checkWalk_0_bufycwoyy1((&(*w_18)), xlen_23, xlen_23, X60Qx_239);
            if  (X60QcanRaise_0) {
              return X60QcanRaise_0;}
            ;
            {
              NI64 k_63 = IL64(0);
              NB8 X60Qx_240 = nextRun_0_bufycwoyy1(w_18);
              if  (X60Qx_240) {
                while  (NIM_TRUE) {
                  {
                    NI64 i_86 = (*w_18).i_0;
                    NI64 j_57 = (*w_18).j_0;
                    NI64 si_58 = (*w_18).si_0;
                    NI64 sj_54 = (*w_18).sj_0;
                    NI64 last_73 = ((NI64)(k_63 + (*w_18).n_0));
                    if  (k_63 < last_73) {
                      while  (NIM_TRUE) {
                        {
                          if  (left_5 == IL64(0)) {
                            {
                              run_3 = ((NI64)IL64(0));
                              left_5 = lane_2;}}
                          ;
                          left_5 = ((NI64)(left_5 - IL64(1)));
                          run_3 = plusQpercentQ_3_sysvq0asl(run_3, ((NI64)xs_21[i_86]));
                          z_26[k_63] = run_3;
                          i_86 = ((NI64)(i_86 + si_58));
                          j_57 = ((NI64)(j_57 + sj_54));
                          k_63 = ((NI64)(k_63 + IL64(1)));}
                        if (!(k_63 < last_73)) break;}}
                    ;
                    XC2QXB4Qlx_4: ;}
                  X60Qx_240 = nextRun_0_bufycwoyy1(w_18);
                  if (!(X60Qx_240)) break;}}
              ;
              XC2QXB4Qlx_2: ;}}}
        else {
          {
            NI64 left_6 = IL64(0);
            NI64 X60Qx_241;
            {
              {
                X60Qx_241 = (*(&(*o_3).d_00.i64_0)).count_0;
                returnLabelX60Qh_494: ;}}
            ErrorCode_0_sysvq0asl X60QcanRaise_1 = checkWalk_0_bufycwoyy1((&(*w_18)), xlen_23, xlen_23, X60Qx_241);
            if  (X60QcanRaise_1) {
              return X60QcanRaise_1;}
            ;
            {
              NI64 k_64 = IL64(0);
              NB8 X60Qx_242 = nextRun_0_bufycwoyy1(w_18);
              if  (X60Qx_242) {
                while  (NIM_TRUE) {
                  {
                    NI64 i_87 = (*w_18).i_0;
                    NI64 j_58 = (*w_18).j_0;
                    NI64 si_59 = (*w_18).si_0;
                    NI64 sj_55 = (*w_18).sj_0;
                    NI64 last_74 = ((NI64)(k_64 + (*w_18).n_0));
                    if  (k_64 < last_74) {
                      while  (NIM_TRUE) {
                        {
                          if  (left_6 == IL64(0)) {
                            {
                              run_3 = ((NI64)IL64(1));
                              left_6 = lane_2;}}
                          ;
                          left_6 = ((NI64)(left_6 - IL64(1)));
                          run_3 = starQpercentQ_3_sysvq0asl(run_3, ((NI64)xs_21[i_87]));
                          z_26[k_64] = run_3;
                          i_87 = ((NI64)(i_87 + si_59));
                          j_58 = ((NI64)(j_58 + sj_55));
                          k_64 = ((NI64)(k_64 + IL64(1)));}
                        if (!(k_64 < last_74)) break;}}
                    ;
                    XC2QXB4Qlx_9: ;}
                  X60Qx_242 = nextRun_0_bufycwoyy1(w_18);
                  if (!(X60Qx_242)) break;}}
              ;
              XC2QXB4Qlx_7: ;}}}
        ;}}
    break;
    case IL64(2):
    {
      {
        NI16* xs_22;
        {
          {
            xs_22 = (*(&(*x_18).d_00.i16_0)).first_0;
            returnLabelX60Qh_497: ;}}
        NI16* ys_21;
        {
          {
            ys_21 = (*(&(*x_18).d_00.i16_0)).first_0;
            returnLabelX60Qh_500: ;}}
        NI16* os_16;
        {
          {
            os_16 = (*(&(*x_18).d_00.i16_0)).first_0;
            returnLabelX60Qh_503: ;}}
        NI64 xlen_24;
        {
          {
            xlen_24 = (*(&(*x_18).d_00.i16_0)).count_0;
            returnLabelX60Qh_506: ;}}
        NI64 ylen_21;
        {
          {
            ylen_21 = (*(&(*x_18).d_00.i16_0)).count_0;
            returnLabelX60Qh_509: ;}}
        NI64 olen_21;
        {
          {
            olen_21 = (*(&(*x_18).d_00.i16_0)).count_0;
            returnLabelX60Qh_512: ;}}
        if  (sums_1) {
          {
            NI64 left_7 = IL64(0);
            NI64 X60Qx_243;
            {
              {
                X60Qx_243 = (*(&(*o_3).d_00.i64_0)).count_0;
                returnLabelX60Qh_515: ;}}
            ErrorCode_0_sysvq0asl X60QcanRaise_2 = checkWalk_0_bufycwoyy1((&(*w_18)), xlen_24, xlen_24, X60Qx_243);
            if  (X60QcanRaise_2) {
              return X60QcanRaise_2;}
            ;
            {
              NI64 k_65 = IL64(0);
              NB8 X60Qx_244 = nextRun_0_bufycwoyy1(w_18);
              if  (X60Qx_244) {
                while  (NIM_TRUE) {
                  {
                    NI64 i_88 = (*w_18).i_0;
                    NI64 j_59 = (*w_18).j_0;
                    NI64 si_60 = (*w_18).si_0;
                    NI64 sj_56 = (*w_18).sj_0;
                    NI64 last_75 = ((NI64)(k_65 + (*w_18).n_0));
                    if  (k_65 < last_75) {
                      while  (NIM_TRUE) {
                        {
                          if  (left_7 == IL64(0)) {
                            {
                              run_3 = ((NI64)IL64(0));
                              left_7 = lane_2;}}
                          ;
                          left_7 = ((NI64)(left_7 - IL64(1)));
                          run_3 = plusQpercentQ_3_sysvq0asl(run_3, ((NI64)xs_22[i_88]));
                          z_26[k_65] = run_3;
                          i_88 = ((NI64)(i_88 + si_60));
                          j_59 = ((NI64)(j_59 + sj_56));
                          k_65 = ((NI64)(k_65 + IL64(1)));}
                        if (!(k_65 < last_75)) break;}}
                    ;
                    XC2QXB4Qlx_14: ;}
                  X60Qx_244 = nextRun_0_bufycwoyy1(w_18);
                  if (!(X60Qx_244)) break;}}
              ;
              XC2QXB4Qlx_12: ;}}}
        else {
          {
            NI64 left_8 = IL64(0);
            NI64 X60Qx_245;
            {
              {
                X60Qx_245 = (*(&(*o_3).d_00.i64_0)).count_0;
                returnLabelX60Qh_518: ;}}
            ErrorCode_0_sysvq0asl X60QcanRaise_3 = checkWalk_0_bufycwoyy1((&(*w_18)), xlen_24, xlen_24, X60Qx_245);
            if  (X60QcanRaise_3) {
              return X60QcanRaise_3;}
            ;
            {
              NI64 k_66 = IL64(0);
              NB8 X60Qx_246 = nextRun_0_bufycwoyy1(w_18);
              if  (X60Qx_246) {
                while  (NIM_TRUE) {
                  {
                    NI64 i_89 = (*w_18).i_0;
                    NI64 j_60 = (*w_18).j_0;
                    NI64 si_61 = (*w_18).si_0;
                    NI64 sj_57 = (*w_18).sj_0;
                    NI64 last_76 = ((NI64)(k_66 + (*w_18).n_0));
                    if  (k_66 < last_76) {
                      while  (NIM_TRUE) {
                        {
                          if  (left_8 == IL64(0)) {
                            {
                              run_3 = ((NI64)IL64(1));
                              left_8 = lane_2;}}
                          ;
                          left_8 = ((NI64)(left_8 - IL64(1)));
                          run_3 = starQpercentQ_3_sysvq0asl(run_3, ((NI64)xs_22[i_89]));
                          z_26[k_66] = run_3;
                          i_89 = ((NI64)(i_89 + si_61));
                          j_60 = ((NI64)(j_60 + sj_57));
                          k_66 = ((NI64)(k_66 + IL64(1)));}
                        if (!(k_66 < last_76)) break;}}
                    ;
                    XC2QXB4Qlx_19: ;}
                  X60Qx_246 = nextRun_0_bufycwoyy1(w_18);
                  if (!(X60Qx_246)) break;}}
              ;
              XC2QXB4Qlx_17: ;}}}
        ;}}
    break;
    case IL64(3):
    {
      {
        NI32* xs_23;
        {
          {
            xs_23 = (*(&(*x_18).d_00.i32_0)).first_0;
            returnLabelX60Qh_521: ;}}
        NI32* ys_22;
        {
          {
            ys_22 = (*(&(*x_18).d_00.i32_0)).first_0;
            returnLabelX60Qh_524: ;}}
        NI32* os_17;
        {
          {
            os_17 = (*(&(*x_18).d_00.i32_0)).first_0;
            returnLabelX60Qh_527: ;}}
        NI64 xlen_25;
        {
          {
            xlen_25 = (*(&(*x_18).d_00.i32_0)).count_0;
            returnLabelX60Qh_530: ;}}
        NI64 ylen_22;
        {
          {
            ylen_22 = (*(&(*x_18).d_00.i32_0)).count_0;
            returnLabelX60Qh_533: ;}}
        NI64 olen_22;
        {
          {
            olen_22 = (*(&(*x_18).d_00.i32_0)).count_0;
            returnLabelX60Qh_536: ;}}
        if  (sums_1) {
          {
            NI64 left_9 = IL64(0);
            NI64 X60Qx_247;
            {
              {
                X60Qx_247 = (*(&(*o_3).d_00.i64_0)).count_0;
                returnLabelX60Qh_539: ;}}
            ErrorCode_0_sysvq0asl X60QcanRaise_4 = checkWalk_0_bufycwoyy1((&(*w_18)), xlen_25, xlen_25, X60Qx_247);
            if  (X60QcanRaise_4) {
              return X60QcanRaise_4;}
            ;
            {
              NI64 k_67 = IL64(0);
              NB8 X60Qx_248 = nextRun_0_bufycwoyy1(w_18);
              if  (X60Qx_248) {
                while  (NIM_TRUE) {
                  {
                    NI64 i_90 = (*w_18).i_0;
                    NI64 j_61 = (*w_18).j_0;
                    NI64 si_62 = (*w_18).si_0;
                    NI64 sj_58 = (*w_18).sj_0;
                    NI64 last_77 = ((NI64)(k_67 + (*w_18).n_0));
                    if  (k_67 < last_77) {
                      while  (NIM_TRUE) {
                        {
                          if  (left_9 == IL64(0)) {
                            {
                              run_3 = ((NI64)IL64(0));
                              left_9 = lane_2;}}
                          ;
                          left_9 = ((NI64)(left_9 - IL64(1)));
                          run_3 = plusQpercentQ_3_sysvq0asl(run_3, ((NI64)xs_23[i_90]));
                          z_26[k_67] = run_3;
                          i_90 = ((NI64)(i_90 + si_62));
                          j_61 = ((NI64)(j_61 + sj_58));
                          k_67 = ((NI64)(k_67 + IL64(1)));}
                        if (!(k_67 < last_77)) break;}}
                    ;
                    XC2QXB4Qlx_24: ;}
                  X60Qx_248 = nextRun_0_bufycwoyy1(w_18);
                  if (!(X60Qx_248)) break;}}
              ;
              XC2QXB4Qlx_22: ;}}}
        else {
          {
            NI64 left_10 = IL64(0);
            NI64 X60Qx_249;
            {
              {
                X60Qx_249 = (*(&(*o_3).d_00.i64_0)).count_0;
                returnLabelX60Qh_542: ;}}
            ErrorCode_0_sysvq0asl X60QcanRaise_5 = checkWalk_0_bufycwoyy1((&(*w_18)), xlen_25, xlen_25, X60Qx_249);
            if  (X60QcanRaise_5) {
              return X60QcanRaise_5;}
            ;
            {
              NI64 k_68 = IL64(0);
              NB8 X60Qx_250 = nextRun_0_bufycwoyy1(w_18);
              if  (X60Qx_250) {
                while  (NIM_TRUE) {
                  {
                    NI64 i_91 = (*w_18).i_0;
                    NI64 j_62 = (*w_18).j_0;
                    NI64 si_63 = (*w_18).si_0;
                    NI64 sj_59 = (*w_18).sj_0;
                    NI64 last_78 = ((NI64)(k_68 + (*w_18).n_0));
                    if  (k_68 < last_78) {
                      while  (NIM_TRUE) {
                        {
                          if  (left_10 == IL64(0)) {
                            {
                              run_3 = ((NI64)IL64(1));
                              left_10 = lane_2;}}
                          ;
                          left_10 = ((NI64)(left_10 - IL64(1)));
                          run_3 = starQpercentQ_3_sysvq0asl(run_3, ((NI64)xs_23[i_91]));
                          z_26[k_68] = run_3;
                          i_91 = ((NI64)(i_91 + si_63));
                          j_62 = ((NI64)(j_62 + sj_59));
                          k_68 = ((NI64)(k_68 + IL64(1)));}
                        if (!(k_68 < last_78)) break;}}
                    ;
                    XC2QXB4Qlx_29: ;}
                  X60Qx_250 = nextRun_0_bufycwoyy1(w_18);
                  if (!(X60Qx_250)) break;}}
              ;
              XC2QXB4Qlx_27: ;}}}
        ;}}
    break;
    case IL64(4):
    {
      {
        NI64* xs_24;
        {
          {
            xs_24 = (*(&(*x_18).d_00.i64_0)).first_0;
            returnLabelX60Qh_545: ;}}
        NI64* ys_23;
        {
          {
            ys_23 = (*(&(*x_18).d_00.i64_0)).first_0;
            returnLabelX60Qh_548: ;}}
        NI64* os_18;
        {
          {
            os_18 = (*(&(*x_18).d_00.i64_0)).first_0;
            returnLabelX60Qh_551: ;}}
        NI64 xlen_26;
        {
          {
            xlen_26 = (*(&(*x_18).d_00.i64_0)).count_0;
            returnLabelX60Qh_554: ;}}
        NI64 ylen_23;
        {
          {
            ylen_23 = (*(&(*x_18).d_00.i64_0)).count_0;
            returnLabelX60Qh_557: ;}}
        NI64 olen_23;
        {
          {
            olen_23 = (*(&(*x_18).d_00.i64_0)).count_0;
            returnLabelX60Qh_560: ;}}
        if  (sums_1) {
          {
            NI64 left_11 = IL64(0);
            NI64 X60Qx_251;
            {
              {
                X60Qx_251 = (*(&(*o_3).d_00.i64_0)).count_0;
                returnLabelX60Qh_563: ;}}
            ErrorCode_0_sysvq0asl X60QcanRaise_6 = checkWalk_0_bufycwoyy1((&(*w_18)), xlen_26, xlen_26, X60Qx_251);
            if  (X60QcanRaise_6) {
              return X60QcanRaise_6;}
            ;
            {
              NI64 k_69 = IL64(0);
              NB8 X60Qx_252 = nextRun_0_bufycwoyy1(w_18);
              if  (X60Qx_252) {
                while  (NIM_TRUE) {
                  {
                    NI64 i_92 = (*w_18).i_0;
                    NI64 j_63 = (*w_18).j_0;
                    NI64 si_64 = (*w_18).si_0;
                    NI64 sj_60 = (*w_18).sj_0;
                    NI64 last_79 = ((NI64)(k_69 + (*w_18).n_0));
                    if  (k_69 < last_79) {
                      while  (NIM_TRUE) {
                        {
                          if  (left_11 == IL64(0)) {
                            {
                              run_3 = ((NI64)IL64(0));
                              left_11 = lane_2;}}
                          ;
                          left_11 = ((NI64)(left_11 - IL64(1)));
                          run_3 = plusQpercentQ_3_sysvq0asl(run_3, xs_24[i_92]);
                          z_26[k_69] = run_3;
                          i_92 = ((NI64)(i_92 + si_64));
                          j_63 = ((NI64)(j_63 + sj_60));
                          k_69 = ((NI64)(k_69 + IL64(1)));}
                        if (!(k_69 < last_79)) break;}}
                    ;
                    XC2QXB4Qlx_34: ;}
                  X60Qx_252 = nextRun_0_bufycwoyy1(w_18);
                  if (!(X60Qx_252)) break;}}
              ;
              XC2QXB4Qlx_32: ;}}}
        else {
          {
            NI64 left_12 = IL64(0);
            NI64 X60Qx_253;
            {
              {
                X60Qx_253 = (*(&(*o_3).d_00.i64_0)).count_0;
                returnLabelX60Qh_566: ;}}
            ErrorCode_0_sysvq0asl X60QcanRaise_7 = checkWalk_0_bufycwoyy1((&(*w_18)), xlen_26, xlen_26, X60Qx_253);
            if  (X60QcanRaise_7) {
              return X60QcanRaise_7;}
            ;
            {
              NI64 k_70 = IL64(0);
              NB8 X60Qx_254 = nextRun_0_bufycwoyy1(w_18);
              if  (X60Qx_254) {
                while  (NIM_TRUE) {
                  {
                    NI64 i_93 = (*w_18).i_0;
                    NI64 j_64 = (*w_18).j_0;
                    NI64 si_65 = (*w_18).si_0;
                    NI64 sj_61 = (*w_18).sj_0;
                    NI64 last_80 = ((NI64)(k_70 + (*w_18).n_0));
                    if  (k_70 < last_80) {
                      while  (NIM_TRUE) {
                        {
                          if  (left_12 == IL64(0)) {
                            {
                              run_3 = ((NI64)IL64(1));
                              left_12 = lane_2;}}
                          ;
                          left_12 = ((NI64)(left_12 - IL64(1)));
                          run_3 = starQpercentQ_3_sysvq0asl(run_3, xs_24[i_93]);
                          z_26[k_70] = run_3;
                          i_93 = ((NI64)(i_93 + si_65));
                          j_64 = ((NI64)(j_64 + sj_61));
                          k_70 = ((NI64)(k_70 + IL64(1)));}
                        if (!(k_70 < last_80)) break;}}
                    ;
                    XC2QXB4Qlx_39: ;}
                  X60Qx_254 = nextRun_0_bufycwoyy1(w_18);
                  if (!(X60Qx_254)) break;}}
              ;
              XC2QXB4Qlx_37: ;}}}
        ;}}
    break;
    default:
    {
      {
        }}
    break;}
  return IL64(0);}
ErrorCode_0_sysvq0asl unsignedScan_0_fol00sf7x1(NB8 sums_2, Walk_0_bufycwoyy1* w_19, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* x_19, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* o_4, NI64 lane_3){
  NU64* z_27;
  {
    {
      z_27 = (*(&(*o_4).d_00.u64_0)).first_0;
      returnLabelX60Qh_569: ;}}
  NU64 run_4 = ((NU64)0ull);
  switch ((*x_19).d_00.dtype_0){
    case IL64(5):
    {
      {
        NU8* xs_25;
        {
          {
            xs_25 = (*(&(*x_19).d_00.u8_0)).first_0;
            returnLabelX60Qh_572: ;}}
        NU8* ys_24;
        {
          {
            ys_24 = (*(&(*x_19).d_00.u8_0)).first_0;
            returnLabelX60Qh_575: ;}}
        NU8* os_19;
        {
          {
            os_19 = (*(&(*x_19).d_00.u8_0)).first_0;
            returnLabelX60Qh_578: ;}}
        NI64 xlen_27;
        {
          {
            xlen_27 = (*(&(*x_19).d_00.u8_0)).count_0;
            returnLabelX60Qh_581: ;}}
        NI64 ylen_24;
        {
          {
            ylen_24 = (*(&(*x_19).d_00.u8_0)).count_0;
            returnLabelX60Qh_584: ;}}
        NI64 olen_24;
        {
          {
            olen_24 = (*(&(*x_19).d_00.u8_0)).count_0;
            returnLabelX60Qh_587: ;}}
        if  (sums_2) {
          {
            NI64 left_13 = IL64(0);
            NI64 X60Qx_255;
            {
              {
                X60Qx_255 = (*(&(*o_4).d_00.u64_0)).count_0;
                returnLabelX60Qh_590: ;}}
            ErrorCode_0_sysvq0asl X60QcanRaise_0 = checkWalk_0_bufycwoyy1((&(*w_19)), xlen_27, xlen_27, X60Qx_255);
            if  (X60QcanRaise_0) {
              return X60QcanRaise_0;}
            ;
            {
              NI64 k_71 = IL64(0);
              NB8 X60Qx_256 = nextRun_0_bufycwoyy1(w_19);
              if  (X60Qx_256) {
                while  (NIM_TRUE) {
                  {
                    NI64 i_94 = (*w_19).i_0;
                    NI64 j_65 = (*w_19).j_0;
                    NI64 si_66 = (*w_19).si_0;
                    NI64 sj_62 = (*w_19).sj_0;
                    NI64 last_81 = ((NI64)(k_71 + (*w_19).n_0));
                    if  (k_71 < last_81) {
                      while  (NIM_TRUE) {
                        {
                          if  (left_13 == IL64(0)) {
                            {
                              run_4 = ((NU64)0ull);
                              left_13 = lane_3;}}
                          ;
                          left_13 = ((NI64)(left_13 - IL64(1)));
                          run_4 = ((NU64)(run_4 + ((NU64)xs_25[i_94])));
                          z_27[k_71] = run_4;
                          i_94 = ((NI64)(i_94 + si_66));
                          j_65 = ((NI64)(j_65 + sj_62));
                          k_71 = ((NI64)(k_71 + IL64(1)));}
                        if (!(k_71 < last_81)) break;}}
                    ;
                    XC2QXB4Qlx_4: ;}
                  X60Qx_256 = nextRun_0_bufycwoyy1(w_19);
                  if (!(X60Qx_256)) break;}}
              ;
              XC2QXB4Qlx_2: ;}}}
        else {
          {
            NI64 left_14 = IL64(0);
            NI64 X60Qx_257;
            {
              {
                X60Qx_257 = (*(&(*o_4).d_00.u64_0)).count_0;
                returnLabelX60Qh_593: ;}}
            ErrorCode_0_sysvq0asl X60QcanRaise_1 = checkWalk_0_bufycwoyy1((&(*w_19)), xlen_27, xlen_27, X60Qx_257);
            if  (X60QcanRaise_1) {
              return X60QcanRaise_1;}
            ;
            {
              NI64 k_72 = IL64(0);
              NB8 X60Qx_258 = nextRun_0_bufycwoyy1(w_19);
              if  (X60Qx_258) {
                while  (NIM_TRUE) {
                  {
                    NI64 i_95 = (*w_19).i_0;
                    NI64 j_66 = (*w_19).j_0;
                    NI64 si_67 = (*w_19).si_0;
                    NI64 sj_63 = (*w_19).sj_0;
                    NI64 last_82 = ((NI64)(k_72 + (*w_19).n_0));
                    if  (k_72 < last_82) {
                      while  (NIM_TRUE) {
                        {
                          if  (left_14 == IL64(0)) {
                            {
                              run_4 = ((NU64)1ull);
                              left_14 = lane_3;}}
                          ;
                          left_14 = ((NI64)(left_14 - IL64(1)));
                          run_4 = ((NU64)(run_4 * ((NU64)xs_25[i_95])));
                          z_27[k_72] = run_4;
                          i_95 = ((NI64)(i_95 + si_67));
                          j_66 = ((NI64)(j_66 + sj_63));
                          k_72 = ((NI64)(k_72 + IL64(1)));}
                        if (!(k_72 < last_82)) break;}}
                    ;
                    XC2QXB4Qlx_9: ;}
                  X60Qx_258 = nextRun_0_bufycwoyy1(w_19);
                  if (!(X60Qx_258)) break;}}
              ;
              XC2QXB4Qlx_7: ;}}}
        ;}}
    break;
    case IL64(6):
    {
      {
        NU16* xs_26;
        {
          {
            xs_26 = (*(&(*x_19).d_00.u16_0)).first_0;
            returnLabelX60Qh_596: ;}}
        NU16* ys_25;
        {
          {
            ys_25 = (*(&(*x_19).d_00.u16_0)).first_0;
            returnLabelX60Qh_599: ;}}
        NU16* os_20;
        {
          {
            os_20 = (*(&(*x_19).d_00.u16_0)).first_0;
            returnLabelX60Qh_602: ;}}
        NI64 xlen_28;
        {
          {
            xlen_28 = (*(&(*x_19).d_00.u16_0)).count_0;
            returnLabelX60Qh_605: ;}}
        NI64 ylen_25;
        {
          {
            ylen_25 = (*(&(*x_19).d_00.u16_0)).count_0;
            returnLabelX60Qh_608: ;}}
        NI64 olen_25;
        {
          {
            olen_25 = (*(&(*x_19).d_00.u16_0)).count_0;
            returnLabelX60Qh_611: ;}}
        if  (sums_2) {
          {
            NI64 left_15 = IL64(0);
            NI64 X60Qx_259;
            {
              {
                X60Qx_259 = (*(&(*o_4).d_00.u64_0)).count_0;
                returnLabelX60Qh_614: ;}}
            ErrorCode_0_sysvq0asl X60QcanRaise_2 = checkWalk_0_bufycwoyy1((&(*w_19)), xlen_28, xlen_28, X60Qx_259);
            if  (X60QcanRaise_2) {
              return X60QcanRaise_2;}
            ;
            {
              NI64 k_73 = IL64(0);
              NB8 X60Qx_260 = nextRun_0_bufycwoyy1(w_19);
              if  (X60Qx_260) {
                while  (NIM_TRUE) {
                  {
                    NI64 i_96 = (*w_19).i_0;
                    NI64 j_67 = (*w_19).j_0;
                    NI64 si_68 = (*w_19).si_0;
                    NI64 sj_64 = (*w_19).sj_0;
                    NI64 last_83 = ((NI64)(k_73 + (*w_19).n_0));
                    if  (k_73 < last_83) {
                      while  (NIM_TRUE) {
                        {
                          if  (left_15 == IL64(0)) {
                            {
                              run_4 = ((NU64)0ull);
                              left_15 = lane_3;}}
                          ;
                          left_15 = ((NI64)(left_15 - IL64(1)));
                          run_4 = ((NU64)(run_4 + ((NU64)xs_26[i_96])));
                          z_27[k_73] = run_4;
                          i_96 = ((NI64)(i_96 + si_68));
                          j_67 = ((NI64)(j_67 + sj_64));
                          k_73 = ((NI64)(k_73 + IL64(1)));}
                        if (!(k_73 < last_83)) break;}}
                    ;
                    XC2QXB4Qlx_14: ;}
                  X60Qx_260 = nextRun_0_bufycwoyy1(w_19);
                  if (!(X60Qx_260)) break;}}
              ;
              XC2QXB4Qlx_12: ;}}}
        else {
          {
            NI64 left_16 = IL64(0);
            NI64 X60Qx_261;
            {
              {
                X60Qx_261 = (*(&(*o_4).d_00.u64_0)).count_0;
                returnLabelX60Qh_617: ;}}
            ErrorCode_0_sysvq0asl X60QcanRaise_3 = checkWalk_0_bufycwoyy1((&(*w_19)), xlen_28, xlen_28, X60Qx_261);
            if  (X60QcanRaise_3) {
              return X60QcanRaise_3;}
            ;
            {
              NI64 k_74 = IL64(0);
              NB8 X60Qx_262 = nextRun_0_bufycwoyy1(w_19);
              if  (X60Qx_262) {
                while  (NIM_TRUE) {
                  {
                    NI64 i_97 = (*w_19).i_0;
                    NI64 j_68 = (*w_19).j_0;
                    NI64 si_69 = (*w_19).si_0;
                    NI64 sj_65 = (*w_19).sj_0;
                    NI64 last_84 = ((NI64)(k_74 + (*w_19).n_0));
                    if  (k_74 < last_84) {
                      while  (NIM_TRUE) {
                        {
                          if  (left_16 == IL64(0)) {
                            {
                              run_4 = ((NU64)1ull);
                              left_16 = lane_3;}}
                          ;
                          left_16 = ((NI64)(left_16 - IL64(1)));
                          run_4 = ((NU64)(run_4 * ((NU64)xs_26[i_97])));
                          z_27[k_74] = run_4;
                          i_97 = ((NI64)(i_97 + si_69));
                          j_68 = ((NI64)(j_68 + sj_65));
                          k_74 = ((NI64)(k_74 + IL64(1)));}
                        if (!(k_74 < last_84)) break;}}
                    ;
                    XC2QXB4Qlx_19: ;}
                  X60Qx_262 = nextRun_0_bufycwoyy1(w_19);
                  if (!(X60Qx_262)) break;}}
              ;
              XC2QXB4Qlx_17: ;}}}
        ;}}
    break;
    case IL64(7):
    {
      {
        NU32* xs_27;
        {
          {
            xs_27 = (*(&(*x_19).d_00.u32_0)).first_0;
            returnLabelX60Qh_620: ;}}
        NU32* ys_26;
        {
          {
            ys_26 = (*(&(*x_19).d_00.u32_0)).first_0;
            returnLabelX60Qh_623: ;}}
        NU32* os_21;
        {
          {
            os_21 = (*(&(*x_19).d_00.u32_0)).first_0;
            returnLabelX60Qh_626: ;}}
        NI64 xlen_29;
        {
          {
            xlen_29 = (*(&(*x_19).d_00.u32_0)).count_0;
            returnLabelX60Qh_629: ;}}
        NI64 ylen_26;
        {
          {
            ylen_26 = (*(&(*x_19).d_00.u32_0)).count_0;
            returnLabelX60Qh_632: ;}}
        NI64 olen_26;
        {
          {
            olen_26 = (*(&(*x_19).d_00.u32_0)).count_0;
            returnLabelX60Qh_635: ;}}
        if  (sums_2) {
          {
            NI64 left_17 = IL64(0);
            NI64 X60Qx_263;
            {
              {
                X60Qx_263 = (*(&(*o_4).d_00.u64_0)).count_0;
                returnLabelX60Qh_638: ;}}
            ErrorCode_0_sysvq0asl X60QcanRaise_4 = checkWalk_0_bufycwoyy1((&(*w_19)), xlen_29, xlen_29, X60Qx_263);
            if  (X60QcanRaise_4) {
              return X60QcanRaise_4;}
            ;
            {
              NI64 k_75 = IL64(0);
              NB8 X60Qx_264 = nextRun_0_bufycwoyy1(w_19);
              if  (X60Qx_264) {
                while  (NIM_TRUE) {
                  {
                    NI64 i_98 = (*w_19).i_0;
                    NI64 j_69 = (*w_19).j_0;
                    NI64 si_70 = (*w_19).si_0;
                    NI64 sj_66 = (*w_19).sj_0;
                    NI64 last_85 = ((NI64)(k_75 + (*w_19).n_0));
                    if  (k_75 < last_85) {
                      while  (NIM_TRUE) {
                        {
                          if  (left_17 == IL64(0)) {
                            {
                              run_4 = ((NU64)0ull);
                              left_17 = lane_3;}}
                          ;
                          left_17 = ((NI64)(left_17 - IL64(1)));
                          run_4 = ((NU64)(run_4 + ((NU64)xs_27[i_98])));
                          z_27[k_75] = run_4;
                          i_98 = ((NI64)(i_98 + si_70));
                          j_69 = ((NI64)(j_69 + sj_66));
                          k_75 = ((NI64)(k_75 + IL64(1)));}
                        if (!(k_75 < last_85)) break;}}
                    ;
                    XC2QXB4Qlx_24: ;}
                  X60Qx_264 = nextRun_0_bufycwoyy1(w_19);
                  if (!(X60Qx_264)) break;}}
              ;
              XC2QXB4Qlx_22: ;}}}
        else {
          {
            NI64 left_18 = IL64(0);
            NI64 X60Qx_265;
            {
              {
                X60Qx_265 = (*(&(*o_4).d_00.u64_0)).count_0;
                returnLabelX60Qh_641: ;}}
            ErrorCode_0_sysvq0asl X60QcanRaise_5 = checkWalk_0_bufycwoyy1((&(*w_19)), xlen_29, xlen_29, X60Qx_265);
            if  (X60QcanRaise_5) {
              return X60QcanRaise_5;}
            ;
            {
              NI64 k_76 = IL64(0);
              NB8 X60Qx_266 = nextRun_0_bufycwoyy1(w_19);
              if  (X60Qx_266) {
                while  (NIM_TRUE) {
                  {
                    NI64 i_99 = (*w_19).i_0;
                    NI64 j_70 = (*w_19).j_0;
                    NI64 si_71 = (*w_19).si_0;
                    NI64 sj_67 = (*w_19).sj_0;
                    NI64 last_86 = ((NI64)(k_76 + (*w_19).n_0));
                    if  (k_76 < last_86) {
                      while  (NIM_TRUE) {
                        {
                          if  (left_18 == IL64(0)) {
                            {
                              run_4 = ((NU64)1ull);
                              left_18 = lane_3;}}
                          ;
                          left_18 = ((NI64)(left_18 - IL64(1)));
                          run_4 = ((NU64)(run_4 * ((NU64)xs_27[i_99])));
                          z_27[k_76] = run_4;
                          i_99 = ((NI64)(i_99 + si_71));
                          j_70 = ((NI64)(j_70 + sj_67));
                          k_76 = ((NI64)(k_76 + IL64(1)));}
                        if (!(k_76 < last_86)) break;}}
                    ;
                    XC2QXB4Qlx_29: ;}
                  X60Qx_266 = nextRun_0_bufycwoyy1(w_19);
                  if (!(X60Qx_266)) break;}}
              ;
              XC2QXB4Qlx_27: ;}}}
        ;}}
    break;
    case IL64(8):
    {
      {
        NU64* xs_28;
        {
          {
            xs_28 = (*(&(*x_19).d_00.u64_0)).first_0;
            returnLabelX60Qh_644: ;}}
        NU64* ys_27;
        {
          {
            ys_27 = (*(&(*x_19).d_00.u64_0)).first_0;
            returnLabelX60Qh_647: ;}}
        NU64* os_22;
        {
          {
            os_22 = (*(&(*x_19).d_00.u64_0)).first_0;
            returnLabelX60Qh_650: ;}}
        NI64 xlen_30;
        {
          {
            xlen_30 = (*(&(*x_19).d_00.u64_0)).count_0;
            returnLabelX60Qh_653: ;}}
        NI64 ylen_27;
        {
          {
            ylen_27 = (*(&(*x_19).d_00.u64_0)).count_0;
            returnLabelX60Qh_656: ;}}
        NI64 olen_27;
        {
          {
            olen_27 = (*(&(*x_19).d_00.u64_0)).count_0;
            returnLabelX60Qh_659: ;}}
        if  (sums_2) {
          {
            NI64 left_19 = IL64(0);
            NI64 X60Qx_267;
            {
              {
                X60Qx_267 = (*(&(*o_4).d_00.u64_0)).count_0;
                returnLabelX60Qh_662: ;}}
            ErrorCode_0_sysvq0asl X60QcanRaise_6 = checkWalk_0_bufycwoyy1((&(*w_19)), xlen_30, xlen_30, X60Qx_267);
            if  (X60QcanRaise_6) {
              return X60QcanRaise_6;}
            ;
            {
              NI64 k_77 = IL64(0);
              NB8 X60Qx_268 = nextRun_0_bufycwoyy1(w_19);
              if  (X60Qx_268) {
                while  (NIM_TRUE) {
                  {
                    NI64 i_100 = (*w_19).i_0;
                    NI64 j_71 = (*w_19).j_0;
                    NI64 si_72 = (*w_19).si_0;
                    NI64 sj_68 = (*w_19).sj_0;
                    NI64 last_87 = ((NI64)(k_77 + (*w_19).n_0));
                    if  (k_77 < last_87) {
                      while  (NIM_TRUE) {
                        {
                          if  (left_19 == IL64(0)) {
                            {
                              run_4 = ((NU64)0ull);
                              left_19 = lane_3;}}
                          ;
                          left_19 = ((NI64)(left_19 - IL64(1)));
                          run_4 = ((NU64)(run_4 + xs_28[i_100]));
                          z_27[k_77] = run_4;
                          i_100 = ((NI64)(i_100 + si_72));
                          j_71 = ((NI64)(j_71 + sj_68));
                          k_77 = ((NI64)(k_77 + IL64(1)));}
                        if (!(k_77 < last_87)) break;}}
                    ;
                    XC2QXB4Qlx_34: ;}
                  X60Qx_268 = nextRun_0_bufycwoyy1(w_19);
                  if (!(X60Qx_268)) break;}}
              ;
              XC2QXB4Qlx_32: ;}}}
        else {
          {
            NI64 left_20 = IL64(0);
            NI64 X60Qx_269;
            {
              {
                X60Qx_269 = (*(&(*o_4).d_00.u64_0)).count_0;
                returnLabelX60Qh_665: ;}}
            ErrorCode_0_sysvq0asl X60QcanRaise_7 = checkWalk_0_bufycwoyy1((&(*w_19)), xlen_30, xlen_30, X60Qx_269);
            if  (X60QcanRaise_7) {
              return X60QcanRaise_7;}
            ;
            {
              NI64 k_78 = IL64(0);
              NB8 X60Qx_270 = nextRun_0_bufycwoyy1(w_19);
              if  (X60Qx_270) {
                while  (NIM_TRUE) {
                  {
                    NI64 i_101 = (*w_19).i_0;
                    NI64 j_72 = (*w_19).j_0;
                    NI64 si_73 = (*w_19).si_0;
                    NI64 sj_69 = (*w_19).sj_0;
                    NI64 last_88 = ((NI64)(k_78 + (*w_19).n_0));
                    if  (k_78 < last_88) {
                      while  (NIM_TRUE) {
                        {
                          if  (left_20 == IL64(0)) {
                            {
                              run_4 = ((NU64)1ull);
                              left_20 = lane_3;}}
                          ;
                          left_20 = ((NI64)(left_20 - IL64(1)));
                          run_4 = ((NU64)(run_4 * xs_28[i_101]));
                          z_27[k_78] = run_4;
                          i_101 = ((NI64)(i_101 + si_73));
                          j_72 = ((NI64)(j_72 + sj_69));
                          k_78 = ((NI64)(k_78 + IL64(1)));}
                        if (!(k_78 < last_88)) break;}}
                    ;
                    XC2QXB4Qlx_39: ;}
                  X60Qx_270 = nextRun_0_bufycwoyy1(w_19);
                  if (!(X60Qx_270)) break;}}
              ;
              XC2QXB4Qlx_37: ;}}}
        ;}}
    break;
    default:
    {
      {
        }}
    break;}
  return IL64(0);}
ErrorCode_0_sysvq0asl boolScan_0_fol00sf7x1(NB8 sums_3, Walk_0_bufycwoyy1* w_20, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* x_20, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* o_5, NI64 lane_4){
  NI64* z_28;
  {
    {
      z_28 = (*(&(*o_5).d_00.i64_0)).first_0;
      returnLabelX60Qh_668: ;}}
  NB8* xs_29;
  {
    {
      xs_29 = (*(&(*x_20).d_00.b_0)).first_0;
      returnLabelX60Qh_671: ;}}
  NI64 run_5 = ((NI64)IL64(0));
  if  (sums_3) {
    {
      NI64 left_21 = IL64(0);
      NI64 X60Qx_271;
      {
        {
          X60Qx_271 = (*(&(*x_20).d_00.b_0)).count_0;
          returnLabelX60Qh_674: ;}}
      NI64 X60Qx_272;
      {
        {
          X60Qx_272 = (*(&(*x_20).d_00.b_0)).count_0;
          returnLabelX60Qh_677: ;}}
      NI64 X60Qx_273;
      {
        {
          X60Qx_273 = (*(&(*o_5).d_00.i64_0)).count_0;
          returnLabelX60Qh_680: ;}}
      ErrorCode_0_sysvq0asl X60QcanRaise_0 = checkWalk_0_bufycwoyy1((&(*w_20)), X60Qx_271, X60Qx_272, X60Qx_273);
      if  (X60QcanRaise_0) {
        return X60QcanRaise_0;}
      ;
      {
        NI64 k_79 = IL64(0);
        NB8 X60Qx_274 = nextRun_0_bufycwoyy1(w_20);
        if  (X60Qx_274) {
          while  (NIM_TRUE) {
            {
              NI64 i_102 = (*w_20).i_0;
              NI64 j_73 = (*w_20).j_0;
              NI64 si_74 = (*w_20).si_0;
              NI64 sj_70 = (*w_20).sj_0;
              NI64 last_89 = ((NI64)(k_79 + (*w_20).n_0));
              if  (k_79 < last_89) {
                while  (NIM_TRUE) {
                  {
                    if  (left_21 == IL64(0)) {
                      {
                        run_5 = ((NI64)IL64(0));
                        left_21 = lane_4;}}
                    ;
                    left_21 = ((NI64)(left_21 - IL64(1)));
                    if  (xs_29[i_102]) {
                      {
                        run_5 = ((NI64)(run_5 + ((NI64)IL64(1))));}}
                    ;
                    z_28[k_79] = run_5;
                    i_102 = ((NI64)(i_102 + si_74));
                    j_73 = ((NI64)(j_73 + sj_70));
                    k_79 = ((NI64)(k_79 + IL64(1)));}
                  if (!(k_79 < last_89)) break;}}
              ;
              XC2QXB4Qlx_4: ;}
            X60Qx_274 = nextRun_0_bufycwoyy1(w_20);
            if (!(X60Qx_274)) break;}}
        ;
        XC2QXB4Qlx_2: ;}}}
  else {
    {
      NI64 left_22 = IL64(0);
      NI64 X60Qx_275;
      {
        {
          X60Qx_275 = (*(&(*x_20).d_00.b_0)).count_0;
          returnLabelX60Qh_683: ;}}
      NI64 X60Qx_276;
      {
        {
          X60Qx_276 = (*(&(*x_20).d_00.b_0)).count_0;
          returnLabelX60Qh_686: ;}}
      NI64 X60Qx_277;
      {
        {
          X60Qx_277 = (*(&(*o_5).d_00.i64_0)).count_0;
          returnLabelX60Qh_689: ;}}
      ErrorCode_0_sysvq0asl X60QcanRaise_1 = checkWalk_0_bufycwoyy1((&(*w_20)), X60Qx_275, X60Qx_276, X60Qx_277);
      if  (X60QcanRaise_1) {
        return X60QcanRaise_1;}
      ;
      {
        NI64 k_80 = IL64(0);
        NB8 X60Qx_278 = nextRun_0_bufycwoyy1(w_20);
        if  (X60Qx_278) {
          while  (NIM_TRUE) {
            {
              NI64 i_103 = (*w_20).i_0;
              NI64 j_74 = (*w_20).j_0;
              NI64 si_75 = (*w_20).si_0;
              NI64 sj_71 = (*w_20).sj_0;
              NI64 last_90 = ((NI64)(k_80 + (*w_20).n_0));
              if  (k_80 < last_90) {
                while  (NIM_TRUE) {
                  {
                    if  (left_22 == IL64(0)) {
                      {
                        run_5 = ((NI64)IL64(1));
                        left_22 = lane_4;}}
                    ;
                    left_22 = ((NI64)(left_22 - IL64(1)));
                    if  ((!xs_29[i_103])) {
                      {
                        run_5 = ((NI64)IL64(0));}}
                    ;
                    z_28[k_80] = run_5;
                    i_103 = ((NI64)(i_103 + si_75));
                    j_74 = ((NI64)(j_74 + sj_71));
                    k_80 = ((NI64)(k_80 + IL64(1)));}
                  if (!(k_80 < last_90)) break;}}
              ;
              XC2QXB4Qlx_9: ;}
            X60Qx_278 = nextRun_0_bufycwoyy1(w_20);
            if (!(X60Qx_278)) break;}}
        ;
        XC2QXB4Qlx_7: ;}}}
  ;
  return IL64(0);}
ErrorCode_0_sysvq0asl complexScan_0_fol00sf7x1(NB8 sums_4, Walk_0_bufycwoyy1* w_21, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* x_21, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* o_6, NI64 lane_5){
  switch ((*x_21).d_00.dtype_0){
    case IL64(9):
    {
      {
        NF32* xs_30;
        {
          {
            xs_30 = (*(&(*x_21).d_00.f32_0)).first_0;
            returnLabelX60Qh_692: ;}}
        NF32* ys_28;
        {
          {
            ys_28 = (*(&(*x_21).d_00.f32_0)).first_0;
            returnLabelX60Qh_695: ;}}
        NF32* os_23;
        {
          {
            os_23 = (*(&(*o_6).d_00.f32_0)).first_0;
            returnLabelX60Qh_698: ;}}
        NI64 X60Qx_279;
        {
          {
            X60Qx_279 = (*(&(*x_21).d_00.f32_0)).count_0;
            returnLabelX60Qh_701: ;}}
        NI64 xlen_31 = ((NI64)(X60Qx_279 / IL64(2)));
        NI64 X60Qx_280;
        {
          {
            X60Qx_280 = (*(&(*x_21).d_00.f32_0)).count_0;
            returnLabelX60Qh_704: ;}}
        NI64 ylen_28 = ((NI64)(X60Qx_280 / IL64(2)));
        NI64 X60Qx_281;
        {
          {
            X60Qx_281 = (*(&(*o_6).d_00.f32_0)).count_0;
            returnLabelX60Qh_707: ;}}
        NI64 olen_28 = ((NI64)(X60Qx_281 / IL64(2)));
        NF64 re_13 = 0.0;
        NF64 im_13 = 0.0;
        NI64 left_23 = IL64(0);
        ErrorCode_0_sysvq0asl X60QcanRaise_0 = checkWalk_0_bufycwoyy1((&(*w_21)), xlen_31, xlen_31, olen_28);
        if  (X60QcanRaise_0) {
          return X60QcanRaise_0;}
        ;
        {
          NI64 k_81 = IL64(0);
          NB8 X60Qx_282 = nextRun_0_bufycwoyy1(w_21);
          if  (X60Qx_282) {
            while  (NIM_TRUE) {
              {
                NI64 i_104 = (*w_21).i_0;
                NI64 j_75 = (*w_21).j_0;
                NI64 si_76 = (*w_21).si_0;
                NI64 sj_72 = (*w_21).sj_0;
                NI64 last_91 = ((NI64)(k_81 + (*w_21).n_0));
                if  (k_81 < last_91) {
                  while  (NIM_TRUE) {
                    {
                      if  (left_23 == IL64(0)) {
                        {
                          NF64 X60Qx_283;
                          if  (sums_4) {
                            {
                              X60Qx_283 = 0.0;}}
                          else {
                            {
                              X60Qx_283 = 1.0;}}
                          ;
                          re_13 = X60Qx_283;
                          im_13 = 0.0;
                          left_23 = lane_5;}}
                      ;
                      left_23 = ((NI64)(left_23 - IL64(1)));
                      NF64 br_4 = ((NF64)xs_30[((NI64)(IL64(2) * i_104))]);
                      NF64 bi_4 = ((NF64)xs_30[((NI64)(((NI64)(IL64(2) * i_104)) + IL64(1)))]);
                      if  (sums_4) {
                        {
                          re_13 = plus_0_coml2yl7h1(re_13, br_4, NIM_TRUE);
                          im_13 = plus_0_coml2yl7h1(im_13, bi_4, NIM_TRUE);}}
                      else {
                        {
                          NF64 next_5 = productRe_0_coml2yl7h1(re_13, im_13, br_4, bi_4, NIM_TRUE);
                          im_13 = productIm_0_coml2yl7h1(re_13, im_13, br_4, bi_4, NIM_TRUE);
                          re_13 = next_5;}}
                      ;
                      NF32 X60Qx_284 = single_1_sincritmb(re_13);
                      os_23[((NI64)(IL64(2) * k_81))] = X60Qx_284;
                      NF32 X60Qx_285 = single_1_sincritmb(im_13);
                      os_23[((NI64)(((NI64)(IL64(2) * k_81)) + IL64(1)))] = X60Qx_285;
                      i_104 = ((NI64)(i_104 + si_76));
                      j_75 = ((NI64)(j_75 + sj_72));
                      k_81 = ((NI64)(k_81 + IL64(1)));}
                    if (!(k_81 < last_91)) break;}}
                ;
                XC2QXB4Qlx_4: ;}
              X60Qx_282 = nextRun_0_bufycwoyy1(w_21);
              if (!(X60Qx_282)) break;}}
          ;
          XC2QXB4Qlx_2: ;}}}
    break;
    case IL64(10):
    {
      {
        NF64* xs_31;
        {
          {
            xs_31 = (*(&(*x_21).d_00.f64_0)).first_0;
            returnLabelX60Qh_710: ;}}
        NF64* ys_29;
        {
          {
            ys_29 = (*(&(*x_21).d_00.f64_0)).first_0;
            returnLabelX60Qh_713: ;}}
        NF64* os_24;
        {
          {
            os_24 = (*(&(*o_6).d_00.f64_0)).first_0;
            returnLabelX60Qh_716: ;}}
        NI64 X60Qx_286;
        {
          {
            X60Qx_286 = (*(&(*x_21).d_00.f64_0)).count_0;
            returnLabelX60Qh_719: ;}}
        NI64 xlen_32 = ((NI64)(X60Qx_286 / IL64(2)));
        NI64 X60Qx_287;
        {
          {
            X60Qx_287 = (*(&(*x_21).d_00.f64_0)).count_0;
            returnLabelX60Qh_722: ;}}
        NI64 ylen_29 = ((NI64)(X60Qx_287 / IL64(2)));
        NI64 X60Qx_288;
        {
          {
            X60Qx_288 = (*(&(*o_6).d_00.f64_0)).count_0;
            returnLabelX60Qh_725: ;}}
        NI64 olen_29 = ((NI64)(X60Qx_288 / IL64(2)));
        NF64 re_14 = 0.0;
        NF64 im_14 = 0.0;
        NI64 left_24 = IL64(0);
        ErrorCode_0_sysvq0asl X60QcanRaise_1 = checkWalk_0_bufycwoyy1((&(*w_21)), xlen_32, xlen_32, olen_29);
        if  (X60QcanRaise_1) {
          return X60QcanRaise_1;}
        ;
        {
          NI64 k_82 = IL64(0);
          NB8 X60Qx_289 = nextRun_0_bufycwoyy1(w_21);
          if  (X60Qx_289) {
            while  (NIM_TRUE) {
              {
                NI64 i_105 = (*w_21).i_0;
                NI64 j_76 = (*w_21).j_0;
                NI64 si_77 = (*w_21).si_0;
                NI64 sj_73 = (*w_21).sj_0;
                NI64 last_92 = ((NI64)(k_82 + (*w_21).n_0));
                if  (k_82 < last_92) {
                  while  (NIM_TRUE) {
                    {
                      if  (left_24 == IL64(0)) {
                        {
                          NF64 X60Qx_290;
                          if  (sums_4) {
                            {
                              X60Qx_290 = 0.0;}}
                          else {
                            {
                              X60Qx_290 = 1.0;}}
                          ;
                          re_14 = X60Qx_290;
                          im_14 = 0.0;
                          left_24 = lane_5;}}
                      ;
                      left_24 = ((NI64)(left_24 - IL64(1)));
                      NF64 br_8 = xs_31[((NI64)(IL64(2) * i_105))];
                      NF64 bi_8 = xs_31[((NI64)(((NI64)(IL64(2) * i_105)) + IL64(1)))];
                      if  (sums_4) {
                        {
                          re_14 = plus_0_coml2yl7h1(re_14, br_8, NIM_FALSE);
                          im_14 = plus_0_coml2yl7h1(im_14, bi_8, NIM_FALSE);}}
                      else {
                        {
                          NF64 next_9 = productRe_0_coml2yl7h1(re_14, im_14, br_8, bi_8, NIM_FALSE);
                          im_14 = productIm_0_coml2yl7h1(re_14, im_14, br_8, bi_8, NIM_FALSE);
                          re_14 = next_9;}}
                      ;
                      os_24[((NI64)(IL64(2) * k_82))] = re_14;
                      os_24[((NI64)(((NI64)(IL64(2) * k_82)) + IL64(1)))] = im_14;
                      i_105 = ((NI64)(i_105 + si_77));
                      j_76 = ((NI64)(j_76 + sj_73));
                      k_82 = ((NI64)(k_82 + IL64(1)));}
                    if (!(k_82 < last_92)) break;}}
                ;
                XC2QXB4Qlx_9: ;}
              X60Qx_289 = nextRun_0_bufycwoyy1(w_21);
              if (!(X60Qx_289)) break;}}
          ;
          XC2QXB4Qlx_7: ;}}}
    break;
    default:
    {
      {
        }}
    break;}
  return IL64(0);}
ErrorCode_0_sysvq0asl foldNumbers_0_fol00sf7x1(ReduceOp_0_opsouyxpu op_11, Walk_0_bufycwoyy1* w_22, Gather_0_fol00sf7x1* g_5, NB8 isPairs_0, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* x_22, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* o_7){
  switch ((*x_22).d_00.dtype_0){
    case IL64(9):
    {
      {
        if  ((!isPairs_0)) {
          goto XC2QXB4Qcl_3;}
        ;
        XC2QXB4Qcz_4: ;
        if  ((!(op_11 == IL64(0)))) {
          goto XC2QXB4Qcl_3;}
        ;
        XC2QXB4Qct_1: ;
        {
          ErrorCode_0_sysvq0asl X60QcanRaise_0;
          {
            Gather_0_fol00sf7x1* gX60Qh_727 = (&(*g_5));
            Numbers_0_Id2xy7l_ariqv3zzs* xX60Qh_728 = (&(*x_22).d_00.f32_0);
            Numbers_0_Id2xy7l_ariqv3zzs* zX60Qh_729 = (&(*o_7).d_00.f32_0);
            {
              seq_0_I98s1ya_fol00sf7x1 wideX60Qh_731;
              {
                {
                  wideX60Qh_731 = (seq_0_I98s1ya_fol00sf7x1){
                    .len_0 = IL64(0), .data_0 = NIM_NIL}
                  ;
                  returnLabelX60Qh_748: ;}}
              NI64 X60QxX60Qh_732;
              {
                {
                  X60QxX60Qh_732 = (*gX60Qh_727).core_0.len_0;
                  returnLabelX60Qh_758: ;}}
              NI64 X60QxX60Qh_733 = min_3_sysvq0asl((*gX60Qh_727).chunk_0, (*gX60Qh_727).rows_0);
              {
                NI64 nX60Qh_759 = ((NI64)(((NI64)(IL64(2) * X60QxX60Qh_732)) * X60QxX60Qh_733));
                {
                  {
                    {
                      (*(&wideX60Qh_731)).len_0 = IL64(0);
                      (*(&wideX60Qh_731)).data_0 = NIM_NIL;
                      returnLabelX60Qh_768: ;}}
                  {
                    {
                      if  ((!(IL64(0) <= nX60Qh_759))) {
                        panic_0_sysvq0asl((string_0_sysvq0asl){
                          .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I18379272799612419387_alg6wab0a)}
                        );}
                      ;
                      {
                        {
                          if  (nX60Qh_759 == IL64(0)) {
                            wideX60Qh_731 = (seq_0_I98s1ya_fol00sf7x1){
                              .len_0 = nX60Qh_759, .data_0 = NIM_NIL}
                            ;}
                          else {
                            NI64 memSizeX60Qh_774 = memSizeInBytes_0_I89xihr_fol00sf7x1(nX60Qh_759);
                            void* X60QxX60Qh_775 = alloc_1_sysvq0asl(memSizeX60Qh_774);
                            wideX60Qh_731 = (seq_0_I98s1ya_fol00sf7x1){
                              .len_0 = nX60Qh_759, .data_0 = ((NF32*)X60QxX60Qh_775)}
                            ;
                            if  ((!(wideX60Qh_731.data_0 == NIM_NIL))) {
                              string_0_sysvq0asl X60QxX60Qh_776 = (string_0_sysvq0asl){
                                .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
                              ;}
                            else {
                              wideX60Qh_731.len_0 = IL64(0);
                              oomHandler_0_sysvq0asl(memSizeX60Qh_774);}
                            ;}
                          ;
                          returnLabelX60Qh_777: ;}}
                      returnLabelX60Qh_771: ;}}
                  goto XC2QXB4QceX60Qh_765;
                  XC2QXB4QczX60Qh_762: ;
                  if  ((!(IL64(0) < nX60Qh_759))) {
                    goto XC2QXB4QceX60Qh_765;}
                  ;
                  XC2QXB4QctX60Qh_763: ;
                  {
                    NF32* X60QxX60Qh_764;
                    {
                      {
                        if  ((!(IL64(0) < (*(&wideX60Qh_731)).len_0))) {
                          panic_0_sysvq0asl((string_0_sysvq0asl){
                            .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
                          );}
                        ;
                        if  ((!(IL64(0) <= IL64(0)))) {
                          panic_0_sysvq0asl((string_0_sysvq0asl){
                            .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
                          );}
                        ;
                        {
                          {
                            X60QxX60Qh_764 = (&(*(&(*(&wideX60Qh_731)))).data_0[IL64(0)]);
                            returnLabelX60Qh_785: ;}}
                        returnLabelX60Qh_781: ;}}
                    zeroMem_0_sysvq0asl(((void*)((void*)(&(*X60QxX60Qh_764)))), ((NI64)(nX60Qh_759 * sizeof(NF32))));}
                  XC2QXB4QceX60Qh_765: ;
                  returnLabelX60Qh_766: ;}}
              NI64 X60QxX60Qh_734;
              {
                {
                  X60QxX60Qh_734 = (*gX60Qh_727).core_0.len_0;
                  returnLabelX60Qh_788: ;}}
              if  (X60QxX60Qh_734 == IL64(0)) {
                {
                  NI64 X60QxX60Qh_735;
                  {
                    {
                      X60QxX60Qh_735 = (*(&(*xX60Qh_728))).count_0;
                      returnLabelX60Qh_791: ;}}
                  NI64 X60QxX60Qh_736;
                  {
                    {
                      X60QxX60Qh_736 = (*(&(*zX60Qh_729))).count_0;
                      returnLabelX60Qh_794: ;}}
                  ErrorCode_0_sysvq0asl X60QcanRaiseX60Qh_737 = checkWalk_0_bufycwoyy1((&(*w_22)), ((NI64)(X60QxX60Qh_735 / IL64(2))), ((NI64)(X60QxX60Qh_736 / IL64(2))), ((NI64)IL64(9223372036854775807)));
                  if  (X60QcanRaiseX60Qh_737) {
                    X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_738 = exc_0_sysvq0asl;
                    exc_0_sysvq0asl = NIM_NIL;
                    {
                      {
                        if  ((!(wideX60Qh_731.data_0 == NIM_NIL))) {
                          {
                            NI64 iX60Qh_796 = IL64(0);
                            XC2QXB4QlxX60Qh_797: ;
                            NB8 fencedX60Qh_798;
                            {
                              {
                                fencedX60Qh_798 = NIM_FALSE;
                                returnLabelX60Qh_801: ;}}
                            dealloc_1_sysvq0asl(((void*)((void*)wideX60Qh_731.data_0)));
                            seqFenceExit_0_sysvq0asl(fencedX60Qh_798);}}
                        ;
                        returnLabelX60Qh_799: ;}}
                    exc_0_sysvq0asl = X60QexitExcX60Qh_738;
                    X60QcanRaise_0 = X60QcanRaiseX60Qh_737;
                    goto returnLabelX60Qh_742;}
                  ;}}
              ;
              NF32* X60QxX60Qh_739;
              {
                {
                  X60QxX60Qh_739 = (*(&(*xX60Qh_728))).first_0;
                  returnLabelX60Qh_804: ;}}
              NF32* X60QxX60Qh_740;
              {
                {
                  X60QxX60Qh_740 = (*zX60Qh_729).first_0;
                  returnLabelX60Qh_807: ;}}
              pairsSummed_0_I9izzmt1_fol00sf7x1(w_22, (&(*gX60Qh_727)), X60QxX60Qh_739, X60QxX60Qh_740, (&wideX60Qh_731), ((NF32)0.0));
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExcX60Qh_741 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              {
                {
                  if  ((!(wideX60Qh_731.data_0 == NIM_NIL))) {
                    {
                      NI64 iX60Qh_809 = IL64(0);
                      XC2QXB4QlxX60Qh_810: ;
                      NB8 fencedX60Qh_811;
                      {
                        {
                          fencedX60Qh_811 = NIM_FALSE;
                          returnLabelX60Qh_814: ;}}
                      dealloc_1_sysvq0asl(((void*)((void*)wideX60Qh_731.data_0)));
                      seqFenceExit_0_sysvq0asl(fencedX60Qh_811);}}
                  ;
                  returnLabelX60Qh_812: ;}}
              exc_0_sysvq0asl = X60QexitExcX60Qh_741;
              X60QcanRaise_0 = IL64(0);
              returnLabelX60Qh_742: ;}}
          if  (X60QcanRaise_0) {
            return X60QcanRaise_0;}
          ;}
        goto XC2QXB4Qce_2;
        XC2QXB4Qcl_3: ;
        {
          if  (isPairs_0) {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_1 = complexProduct_0_fol00sf7x1(w_22, x_22, o_7);
              if  (X60QcanRaise_1) {
                return X60QcanRaise_1;}
              ;}}
          else {
            {
              if  (op_11 == IL64(0)) {
                {
                  ErrorCode_0_sysvq0asl X60QcanRaise_2 = summed_0_Ieyaqwb_fol00sf7x1(w_22, (&(*g_5)), (&(*x_22).d_00.f32_0), (&(*o_7).d_00.f32_0), ((NF32)0.0));
                  if  (X60QcanRaise_2) {
                    return X60QcanRaise_2;}
                  ;}}
              else {
                {
                  if  (op_11 == IL64(1)) {
                    {
                      ErrorCode_0_sysvq0asl X60QcanRaise_3 = floatProduct_0_fol00sf7x1(w_22, x_22, o_7);
                      if  (X60QcanRaise_3) {
                        return X60QcanRaise_3;}
                      ;}}
                  else {
                    {
                      ErrorCode_0_sysvq0asl X60QcanRaise_4;
                      {
                        Numbers_0_Id2xy7l_ariqv3zzs* xX60Qh_817 = (&(*x_22).d_00.f32_0);
                        Numbers_0_Id2xy7l_ariqv3zzs* zX60Qh_818 = (&(*o_7).d_00.f32_0);
                        {
                          NI64 X60QxX60Qh_819;
                          {
                            {
                              X60QxX60Qh_819 = (*(&(*xX60Qh_817))).count_0;
                              returnLabelX60Qh_828: ;}}
                          NI64 X60QxX60Qh_820;
                          {
                            {
                              X60QxX60Qh_820 = (*(&(*zX60Qh_818))).count_0;
                              returnLabelX60Qh_831: ;}}
                          ErrorCode_0_sysvq0asl X60QcanRaiseX60Qh_821 = checkWalk_0_bufycwoyy1((&(*w_22)), X60QxX60Qh_819, X60QxX60Qh_820, ((NI64)IL64(9223372036854775807)));
                          if  (X60QcanRaiseX60Qh_821) {
                            X60QcanRaise_4 = X60QcanRaiseX60Qh_821;
                            goto returnLabelX60Qh_825;}
                          ;
                          BinaryOp_0_opsouyxpu X60QxX60Qh_822;
                          if  (op_11 == IL64(2)) {
                            {
                              X60QxX60Qh_822 = IL64(12);}}
                          else {
                            {
                              X60QxX60Qh_822 = IL64(13);}}
                          ;
                          NF32* X60QxX60Qh_823;
                          {
                            {
                              X60QxX60Qh_823 = (*(&(*xX60Qh_817))).first_0;
                              returnLabelX60Qh_834: ;}}
                          NF32* X60QxX60Qh_824 = rowToWrite_0_Iav7ru5_ariqv3zzs(zX60Qh_818);
                          rowsLargest_0_I7akrue1_fol00sf7x1(X60QxX60Qh_822, w_22, X60QxX60Qh_823, X60QxX60Qh_824);
                          X60QcanRaise_4 = IL64(0);
                          returnLabelX60Qh_825: ;}}
                      if  (X60QcanRaise_4) {
                        return X60QcanRaise_4;}
                      ;}}
                  ;}}
              ;}}
          ;}
        XC2QXB4Qce_2: ;}}
    break;
    case IL64(10):
    {
      {
        if  ((!isPairs_0)) {
          goto XC2QXB4Qcl_7;}
        ;
        XC2QXB4Qcz_8: ;
        if  ((!(op_11 == IL64(0)))) {
          goto XC2QXB4Qcl_7;}
        ;
        XC2QXB4Qct_5: ;
        {
          ErrorCode_0_sysvq0asl X60QcanRaise_5 = pairSummed_0_I6lil311_fol00sf7x1(w_22, (&(*g_5)), (&(*x_22).d_00.f64_0), (&(*o_7).d_00.f64_0), 0.0);
          if  (X60QcanRaise_5) {
            return X60QcanRaise_5;}
          ;}
        goto XC2QXB4Qce_6;
        XC2QXB4Qcl_7: ;
        {
          if  (isPairs_0) {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_6 = complexProduct_0_fol00sf7x1(w_22, x_22, o_7);
              if  (X60QcanRaise_6) {
                return X60QcanRaise_6;}
              ;}}
          else {
            {
              if  (op_11 == IL64(0)) {
                {
                  ErrorCode_0_sysvq0asl X60QcanRaise_7 = summed_0_Ijx5mrr_fol00sf7x1(w_22, (&(*g_5)), (&(*x_22).d_00.f64_0), (&(*o_7).d_00.f64_0), 0.0);
                  if  (X60QcanRaise_7) {
                    return X60QcanRaise_7;}
                  ;}}
              else {
                {
                  if  (op_11 == IL64(1)) {
                    {
                      ErrorCode_0_sysvq0asl X60QcanRaise_8 = floatProduct_0_fol00sf7x1(w_22, x_22, o_7);
                      if  (X60QcanRaise_8) {
                        return X60QcanRaise_8;}
                      ;}}
                  else {
                    {
                      ErrorCode_0_sysvq0asl X60QcanRaise_9 = largest_0_I259k5v_fol00sf7x1(op_11, w_22, (&(*x_22).d_00.f64_0), (&(*o_7).d_00.f64_0));
                      if  (X60QcanRaise_9) {
                        return X60QcanRaise_9;}
                      ;}}
                  ;}}
              ;}}
          ;}
        XC2QXB4Qce_6: ;}}
    break;
    default:
    {
      {
        if  (op_11 == IL64(2)) {
          goto XC2QXB4Qct_9;}
        ;
        XC2QXB4Qcz_12: ;
        if  ((!(op_11 == IL64(3)))) {
          goto XC2QXB4Qcl_11;}
        ;
        XC2QXB4Qct_9: ;
        {
          switch ((*x_22).d_00.dtype_0){
            case IL64(1):
            {
              {
                ErrorCode_0_sysvq0asl X60QcanRaise_10 = largest_0_I76h2j41_fol00sf7x1(op_11, w_22, (&(*x_22).d_00.i8_0), (&(*o_7).d_00.i8_0));
                if  (X60QcanRaise_10) {
                  return X60QcanRaise_10;}
                ;}}
            break;
            case IL64(2):
            {
              {
                ErrorCode_0_sysvq0asl X60QcanRaise_11 = largest_0_Ibxliwm1_fol00sf7x1(op_11, w_22, (&(*x_22).d_00.i16_0), (&(*o_7).d_00.i16_0));
                if  (X60QcanRaise_11) {
                  return X60QcanRaise_11;}
                ;}}
            break;
            case IL64(3):
            {
              {
                ErrorCode_0_sysvq0asl X60QcanRaise_12 = largest_0_Iidwf101_fol00sf7x1(op_11, w_22, (&(*x_22).d_00.i32_0), (&(*o_7).d_00.i32_0));
                if  (X60QcanRaise_12) {
                  return X60QcanRaise_12;}
                ;}}
            break;
            case IL64(4):
            {
              {
                ErrorCode_0_sysvq0asl X60QcanRaise_13 = largest_0_Ixnagwn1_fol00sf7x1(op_11, w_22, (&(*x_22).d_00.i64_0), (&(*o_7).d_00.i64_0));
                if  (X60QcanRaise_13) {
                  return X60QcanRaise_13;}
                ;}}
            break;
            case IL64(5):
            {
              {
                ErrorCode_0_sysvq0asl X60QcanRaise_14 = largest_0_I44rkof1_fol00sf7x1(op_11, w_22, (&(*x_22).d_00.u8_0), (&(*o_7).d_00.u8_0));
                if  (X60QcanRaise_14) {
                  return X60QcanRaise_14;}
                ;}}
            break;
            case IL64(6):
            {
              {
                ErrorCode_0_sysvq0asl X60QcanRaise_15 = largest_0_Iufw28h_fol00sf7x1(op_11, w_22, (&(*x_22).d_00.u16_0), (&(*o_7).d_00.u16_0));
                if  (X60QcanRaise_15) {
                  return X60QcanRaise_15;}
                ;}}
            break;
            case IL64(7):
            {
              {
                ErrorCode_0_sysvq0asl X60QcanRaise_16 = largest_0_Iekyvjy1_fol00sf7x1(op_11, w_22, (&(*x_22).d_00.u32_0), (&(*o_7).d_00.u32_0));
                if  (X60QcanRaise_16) {
                  return X60QcanRaise_16;}
                ;}}
            break;
            case IL64(8):
            {
              {
                ErrorCode_0_sysvq0asl X60QcanRaise_17 = largest_0_Invbcfh1_fol00sf7x1(op_11, w_22, (&(*x_22).d_00.u64_0), (&(*o_7).d_00.u64_0));
                if  (X60QcanRaise_17) {
                  return X60QcanRaise_17;}
                ;}}
            break;
            default:
            {
              {
                }}
            break;}}
        goto XC2QXB4Qce_10;
        XC2QXB4Qcl_11: ;
        {
          DKind_0_dtyez3dct1 X60Qx_291 = kind_0_dtyez3dct1((*x_22).d_00.dtype_0);
          if  (X60Qx_291 == IL64(1)) {
            {
              NI64* X60Qx_292 = rowToWrite_0_Ifb1cmu_ariqv3zzs((&(*o_7).d_00.i64_0));
              NI64 X60Qx_293 = len_0_Iiqbavh1_ariqv3zzs((&(*o_7).d_00.i64_0));
              ErrorCode_0_sysvq0asl X60QcanRaise_18 = signedFold_0_fol00sf7x1(op_11, w_22, x_22, X60Qx_292, X60Qx_293);
              if  (X60QcanRaise_18) {
                return X60QcanRaise_18;}
              ;}}
          else {
            {
              NU64* X60Qx_294 = rowToWrite_0_Iev0opv1_ariqv3zzs((&(*o_7).d_00.u64_0));
              NI64 X60Qx_295 = len_0_Ijeewhb1_ariqv3zzs((&(*o_7).d_00.u64_0));
              ErrorCode_0_sysvq0asl X60QcanRaise_19 = unsignedFold_0_fol00sf7x1(op_11, w_22, x_22, X60Qx_294, X60Qx_295);
              if  (X60QcanRaise_19) {
                return X60QcanRaise_19;}
              ;}}
          ;}
        XC2QXB4Qce_10: ;}}
    break;}
  return IL64(0);}
seq_0_Iotb7mc_alg6wab0a newSeq_1_Ifq0odo1X60Qbody_0_fol00sf7x1(NI64 sizeX60Qb_2){
  seq_0_Iotb7mc_alg6wab0a result_6;
  if  (sizeX60Qb_2 == IL64(0)) {
    result_6 = (seq_0_Iotb7mc_alg6wab0a){
      .len_0 = sizeX60Qb_2, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_0 = memSizeInBytes_0_Iqj0wsf_alg6wab0a(sizeX60Qb_2);
    void* X60Qx_296 = alloc_1_sysvq0asl(memSize_0);
    result_6 = (seq_0_Iotb7mc_alg6wab0a){
      .len_0 = sizeX60Qb_2, .data_0 = ((NI64*)X60Qx_296)}
    ;
    if  ((!(result_6.data_0 == NIM_NIL))) {
      NI64 i_106 = IL64(0);
      if  (i_106 < sizeX60Qb_2) {
        while  (NIM_TRUE) {
          result_6.data_0[i_106] = ((NI64)IL64(0));
          i_106 = ((NI64)(i_106 + IL64(1)));
          if (!(i_106 < sizeX60Qb_2)) break;}}
      ;
      XC2QXB4Qlx_1: ;}
    else {
      result_6.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_0);}
    ;}
  ;
  return result_6;}
static inline NI64* getQ_8_Ii9b88kX60Qbody_0_fol00sf7x1(seq_0_Iotb7mc_alg6wab0a* sX60Qb_8, NI64 iX60Qb_107){
  NI64* result_7;
  result_7 = (&(*sX60Qb_8).data_0[iX60Qb_107]);
  return result_7;}
static inline void putQ_8_Ijgx1q61X60Qbody_0_fol00sf7x1(seq_0_Iotb7mc_alg6wab0a* sX60Qb_9, NI64 iX60Qb_108, NI64 elemX60Qb_2){
  (*sX60Qb_9).data_0[iX60Qb_108] = elemX60Qb_2;}
static inline seq_0_Iotb7mc_alg6wab0a newSeqUninit_0_I7whkjh1X60Qbody_0_fol00sf7x1(NI64 sizeX60Qb_4){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Iotb7mc_alg6wab0a result_10;
  if  (sizeX60Qb_4 == IL64(0)) {
    result_10 = (seq_0_Iotb7mc_alg6wab0a){
      .len_0 = sizeX60Qb_4, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_1;
    {
      {
        NI64 X60QconstRefTempX60Qh_849;
        LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qb_4, sizeof(NI64), &X60QconstRefTempX60Qh_849);
        memSize_1 = X60QconstRefTempX60Qh_849;
        if  (LENGC_OVF_) {
          goto XC2QXB4QctX60Qh_851;}
        ;
        XC2QXB4QczX60Qh_850: ;
        if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qb_4))) {
          goto XC2QXB4QceX60Qh_852;}
        ;
        XC2QXB4QctX60Qh_851: ;
        {
          memSize_1 = ((NI64)IL64(9223372036854775807));}
        XC2QXB4QceX60Qh_852: ;
        returnLabelX60Qh_853: ;}}
    void* X60Qx_298 = alloc_1_sysvq0asl(memSize_1);
    result_10 = (seq_0_Iotb7mc_alg6wab0a){
      .len_0 = sizeX60Qb_4, .data_0 = ((NI64*)X60Qx_298)}
    ;
    if  ((!(result_10.data_0 == NIM_NIL))) {
      string_0_sysvq0asl X60Qx_299 = (string_0_sysvq0asl){
        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
      ;}
    else {
      result_10.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_1);}
    ;}
  ;
  return result_10;}
N_NOINLINE void firstPlaces_0_I4ogt9_fol00sf7x1(BinaryOp_0_opsouyxpu op_32, NI8* x_114, seq_0_Iotb7mc_alg6wab0a lanes_15, NI64 n_22, NI64 step_13, NI64* z_43){
  NI64 at_244 = IL64(0);
  NI64 X60Qx_310 = len_3_I12oavy1_alg6wab0a(lanes_15);
  if  (at_244 < X60Qx_310) {
    while  (NIM_TRUE) {
      {
        NI64* X60Qx_311 = getQ_8_Ii9b88kX60Qbody_0_fol00sf7x1((&lanes_15), at_244);
        NI64 i_112 = (*X60Qx_311);
        NI64 k_83 = IL64(1);
        NI64 place_2 = IL64(0);
        NI8 best_1 = x_114[i_112];
        if  ((!(IL64(16) <= n_22))) {
          goto XC2QXB4Qcl_5;}
        ;
        XC2QXB4Qcz_6: ;
        if  ((!(step_13 == IL64(1)))) {
          goto XC2QXB4Qcl_5;}
        ;
        XC2QXB4Qct_3: ;
        {
          best_1 = laneLargest_0_Ih7wjin1_fol00sf7x1(op_32, best_1, x_114, i_112, n_22);
          k_83 = IL64(0);
          if  ((!(best_1 == best_1))) {
            {
              if  (x_114[((NI64)(i_112 + k_83))] == x_114[((NI64)(i_112 + k_83))]) {
                while  (NIM_TRUE) {
                  {
                    k_83 = ((NI64)(k_83 + IL64(1)));}
                  if (!(x_114[((NI64)(i_112 + k_83))] == x_114[((NI64)(i_112 + k_83))])) break;}}
              ;
              XC2QXB4Qlx_7: ;}}
          else {
            {
              if  ((!(x_114[((NI64)(i_112 + k_83))] == best_1))) {
                while  (NIM_TRUE) {
                  {
                    k_83 = ((NI64)(k_83 + IL64(1)));}
                  if (!((!(x_114[((NI64)(i_112 + k_83))] == best_1)))) break;}}
              ;
              XC2QXB4Qlx_9: ;}}
          ;
          place_2 = k_83;}
        goto XC2QXB4Qce_4;
        XC2QXB4Qcl_5: ;
        {
          if  (op_32 == IL64(12)) {
            {
              while  (NIM_TRUE) {
                if  ((!(k_83 < n_22))) {
                  goto XC2QXB4Qcl_15;}
                ;
                XC2QXB4Qcz_16: ;
                if  ((!(best_1 == best_1))) {
                  goto XC2QXB4Qcl_15;}
                ;
                XC2QXB4Qct_13: ;
                {
                  NI8 v_58 = x_114[((NI64)(i_112 + ((NI64)(k_83 * step_13))))];
                  if  (best_1 < v_58) {
                    goto XC2QXB4Qct_17;}
                  ;
                  XC2QXB4Qcz_19: ;
                  if  (v_58 == v_58) {
                    goto XC2QXB4Qce_18;}
                  ;
                  XC2QXB4Qct_17: ;
                  {
                    best_1 = v_58;
                    place_2 = k_83;}
                  XC2QXB4Qce_18: ;
                  k_83 = ((NI64)(k_83 + IL64(1)));}
                goto XC2QXB4Qce_14;
                XC2QXB4Qcl_15: ;
                {
                  goto XC2QXB4Qlx_11;}
                XC2QXB4Qce_14: ;}
              XC2QXB4Qlx_11: ;}}
          else {
            {
              while  (NIM_TRUE) {
                if  ((!(k_83 < n_22))) {
                  goto XC2QXB4Qcl_24;}
                ;
                XC2QXB4Qcz_25: ;
                if  ((!(best_1 == best_1))) {
                  goto XC2QXB4Qcl_24;}
                ;
                XC2QXB4Qct_22: ;
                {
                  NI8 v_59 = x_114[((NI64)(i_112 + ((NI64)(k_83 * step_13))))];
                  if  (v_59 < best_1) {
                    goto XC2QXB4Qct_26;}
                  ;
                  XC2QXB4Qcz_28: ;
                  if  (v_59 == v_59) {
                    goto XC2QXB4Qce_27;}
                  ;
                  XC2QXB4Qct_26: ;
                  {
                    best_1 = v_59;
                    place_2 = k_83;}
                  XC2QXB4Qce_27: ;
                  k_83 = ((NI64)(k_83 + IL64(1)));}
                goto XC2QXB4Qce_23;
                XC2QXB4Qcl_24: ;
                {
                  goto XC2QXB4Qlx_20;}
                XC2QXB4Qce_23: ;}
              XC2QXB4Qlx_20: ;}}
          ;}
        XC2QXB4Qce_4: ;
        z_43[at_244] = place_2;
        at_244 = ((NI64)(at_244 + IL64(1)));}
      X60Qx_310 = len_3_I12oavy1_alg6wab0a(lanes_15);
      if (!(at_244 < X60Qx_310)) break;}}
  ;
  XC2QXB4Qlx_1: ;}
N_NOINLINE void firstPlaces_0_Ij1rjww1_fol00sf7x1(BinaryOp_0_opsouyxpu op_34, NI16* x_116, seq_0_Iotb7mc_alg6wab0a lanes_16, NI64 n_24, NI64 step_14, NI64* z_44){
  NI64 at_245 = IL64(0);
  NI64 X60Qx_312 = len_3_I12oavy1_alg6wab0a(lanes_16);
  if  (at_245 < X60Qx_312) {
    while  (NIM_TRUE) {
      {
        NI64* X60Qx_313 = getQ_8_Ii9b88kX60Qbody_0_fol00sf7x1((&lanes_16), at_245);
        NI64 i_114 = (*X60Qx_313);
        NI64 k_84 = IL64(1);
        NI64 place_3 = IL64(0);
        NI16 best_2 = x_116[i_114];
        if  ((!(IL64(16) <= n_24))) {
          goto XC2QXB4Qcl_5;}
        ;
        XC2QXB4Qcz_6: ;
        if  ((!(step_14 == IL64(1)))) {
          goto XC2QXB4Qcl_5;}
        ;
        XC2QXB4Qct_3: ;
        {
          best_2 = laneLargest_0_Ixi3z2n1_fol00sf7x1(op_34, best_2, x_116, i_114, n_24);
          k_84 = IL64(0);
          if  ((!(best_2 == best_2))) {
            {
              if  (x_116[((NI64)(i_114 + k_84))] == x_116[((NI64)(i_114 + k_84))]) {
                while  (NIM_TRUE) {
                  {
                    k_84 = ((NI64)(k_84 + IL64(1)));}
                  if (!(x_116[((NI64)(i_114 + k_84))] == x_116[((NI64)(i_114 + k_84))])) break;}}
              ;
              XC2QXB4Qlx_7: ;}}
          else {
            {
              if  ((!(x_116[((NI64)(i_114 + k_84))] == best_2))) {
                while  (NIM_TRUE) {
                  {
                    k_84 = ((NI64)(k_84 + IL64(1)));}
                  if (!((!(x_116[((NI64)(i_114 + k_84))] == best_2)))) break;}}
              ;
              XC2QXB4Qlx_9: ;}}
          ;
          place_3 = k_84;}
        goto XC2QXB4Qce_4;
        XC2QXB4Qcl_5: ;
        {
          if  (op_34 == IL64(12)) {
            {
              while  (NIM_TRUE) {
                if  ((!(k_84 < n_24))) {
                  goto XC2QXB4Qcl_15;}
                ;
                XC2QXB4Qcz_16: ;
                if  ((!(best_2 == best_2))) {
                  goto XC2QXB4Qcl_15;}
                ;
                XC2QXB4Qct_13: ;
                {
                  NI16 v_60 = x_116[((NI64)(i_114 + ((NI64)(k_84 * step_14))))];
                  if  (best_2 < v_60) {
                    goto XC2QXB4Qct_17;}
                  ;
                  XC2QXB4Qcz_19: ;
                  if  (v_60 == v_60) {
                    goto XC2QXB4Qce_18;}
                  ;
                  XC2QXB4Qct_17: ;
                  {
                    best_2 = v_60;
                    place_3 = k_84;}
                  XC2QXB4Qce_18: ;
                  k_84 = ((NI64)(k_84 + IL64(1)));}
                goto XC2QXB4Qce_14;
                XC2QXB4Qcl_15: ;
                {
                  goto XC2QXB4Qlx_11;}
                XC2QXB4Qce_14: ;}
              XC2QXB4Qlx_11: ;}}
          else {
            {
              while  (NIM_TRUE) {
                if  ((!(k_84 < n_24))) {
                  goto XC2QXB4Qcl_24;}
                ;
                XC2QXB4Qcz_25: ;
                if  ((!(best_2 == best_2))) {
                  goto XC2QXB4Qcl_24;}
                ;
                XC2QXB4Qct_22: ;
                {
                  NI16 v_61 = x_116[((NI64)(i_114 + ((NI64)(k_84 * step_14))))];
                  if  (v_61 < best_2) {
                    goto XC2QXB4Qct_26;}
                  ;
                  XC2QXB4Qcz_28: ;
                  if  (v_61 == v_61) {
                    goto XC2QXB4Qce_27;}
                  ;
                  XC2QXB4Qct_26: ;
                  {
                    best_2 = v_61;
                    place_3 = k_84;}
                  XC2QXB4Qce_27: ;
                  k_84 = ((NI64)(k_84 + IL64(1)));}
                goto XC2QXB4Qce_23;
                XC2QXB4Qcl_24: ;
                {
                  goto XC2QXB4Qlx_20;}
                XC2QXB4Qce_23: ;}
              XC2QXB4Qlx_20: ;}}
          ;}
        XC2QXB4Qce_4: ;
        z_44[at_245] = place_3;
        at_245 = ((NI64)(at_245 + IL64(1)));}
      X60Qx_312 = len_3_I12oavy1_alg6wab0a(lanes_16);
      if (!(at_245 < X60Qx_312)) break;}}
  ;
  XC2QXB4Qlx_1: ;}
N_NOINLINE void firstPlaces_0_I0f11jp1_fol00sf7x1(BinaryOp_0_opsouyxpu op_36, NI32* x_118, seq_0_Iotb7mc_alg6wab0a lanes_17, NI64 n_26, NI64 step_15, NI64* z_45){
  NI64 at_246 = IL64(0);
  NI64 X60Qx_314 = len_3_I12oavy1_alg6wab0a(lanes_17);
  if  (at_246 < X60Qx_314) {
    while  (NIM_TRUE) {
      {
        NI64* X60Qx_315 = getQ_8_Ii9b88kX60Qbody_0_fol00sf7x1((&lanes_17), at_246);
        NI64 i_116 = (*X60Qx_315);
        NI64 k_85 = IL64(1);
        NI64 place_4 = IL64(0);
        NI32 best_3 = x_118[i_116];
        if  ((!(IL64(16) <= n_26))) {
          goto XC2QXB4Qcl_5;}
        ;
        XC2QXB4Qcz_6: ;
        if  ((!(step_15 == IL64(1)))) {
          goto XC2QXB4Qcl_5;}
        ;
        XC2QXB4Qct_3: ;
        {
          best_3 = laneLargest_0_Izgdnj9_fol00sf7x1(op_36, best_3, x_118, i_116, n_26);
          k_85 = IL64(0);
          if  ((!(best_3 == best_3))) {
            {
              if  (x_118[((NI64)(i_116 + k_85))] == x_118[((NI64)(i_116 + k_85))]) {
                while  (NIM_TRUE) {
                  {
                    k_85 = ((NI64)(k_85 + IL64(1)));}
                  if (!(x_118[((NI64)(i_116 + k_85))] == x_118[((NI64)(i_116 + k_85))])) break;}}
              ;
              XC2QXB4Qlx_7: ;}}
          else {
            {
              if  ((!(x_118[((NI64)(i_116 + k_85))] == best_3))) {
                while  (NIM_TRUE) {
                  {
                    k_85 = ((NI64)(k_85 + IL64(1)));}
                  if (!((!(x_118[((NI64)(i_116 + k_85))] == best_3)))) break;}}
              ;
              XC2QXB4Qlx_9: ;}}
          ;
          place_4 = k_85;}
        goto XC2QXB4Qce_4;
        XC2QXB4Qcl_5: ;
        {
          if  (op_36 == IL64(12)) {
            {
              while  (NIM_TRUE) {
                if  ((!(k_85 < n_26))) {
                  goto XC2QXB4Qcl_15;}
                ;
                XC2QXB4Qcz_16: ;
                if  ((!(best_3 == best_3))) {
                  goto XC2QXB4Qcl_15;}
                ;
                XC2QXB4Qct_13: ;
                {
                  NI32 v_62 = x_118[((NI64)(i_116 + ((NI64)(k_85 * step_15))))];
                  if  (best_3 < v_62) {
                    goto XC2QXB4Qct_17;}
                  ;
                  XC2QXB4Qcz_19: ;
                  if  (v_62 == v_62) {
                    goto XC2QXB4Qce_18;}
                  ;
                  XC2QXB4Qct_17: ;
                  {
                    best_3 = v_62;
                    place_4 = k_85;}
                  XC2QXB4Qce_18: ;
                  k_85 = ((NI64)(k_85 + IL64(1)));}
                goto XC2QXB4Qce_14;
                XC2QXB4Qcl_15: ;
                {
                  goto XC2QXB4Qlx_11;}
                XC2QXB4Qce_14: ;}
              XC2QXB4Qlx_11: ;}}
          else {
            {
              while  (NIM_TRUE) {
                if  ((!(k_85 < n_26))) {
                  goto XC2QXB4Qcl_24;}
                ;
                XC2QXB4Qcz_25: ;
                if  ((!(best_3 == best_3))) {
                  goto XC2QXB4Qcl_24;}
                ;
                XC2QXB4Qct_22: ;
                {
                  NI32 v_63 = x_118[((NI64)(i_116 + ((NI64)(k_85 * step_15))))];
                  if  (v_63 < best_3) {
                    goto XC2QXB4Qct_26;}
                  ;
                  XC2QXB4Qcz_28: ;
                  if  (v_63 == v_63) {
                    goto XC2QXB4Qce_27;}
                  ;
                  XC2QXB4Qct_26: ;
                  {
                    best_3 = v_63;
                    place_4 = k_85;}
                  XC2QXB4Qce_27: ;
                  k_85 = ((NI64)(k_85 + IL64(1)));}
                goto XC2QXB4Qce_23;
                XC2QXB4Qcl_24: ;
                {
                  goto XC2QXB4Qlx_20;}
                XC2QXB4Qce_23: ;}
              XC2QXB4Qlx_20: ;}}
          ;}
        XC2QXB4Qce_4: ;
        z_45[at_246] = place_4;
        at_246 = ((NI64)(at_246 + IL64(1)));}
      X60Qx_314 = len_3_I12oavy1_alg6wab0a(lanes_17);
      if (!(at_246 < X60Qx_314)) break;}}
  ;
  XC2QXB4Qlx_1: ;}
N_NOINLINE void firstPlaces_0_Iqxg6pw1_fol00sf7x1(BinaryOp_0_opsouyxpu op_38, NI64* x_120, seq_0_Iotb7mc_alg6wab0a lanes_18, NI64 n_28, NI64 step_16, NI64* z_46){
  NI64 at_247 = IL64(0);
  NI64 X60Qx_316 = len_3_I12oavy1_alg6wab0a(lanes_18);
  if  (at_247 < X60Qx_316) {
    while  (NIM_TRUE) {
      {
        NI64* X60Qx_317 = getQ_8_Ii9b88kX60Qbody_0_fol00sf7x1((&lanes_18), at_247);
        NI64 i_118 = (*X60Qx_317);
        NI64 k_86 = IL64(1);
        NI64 place_5 = IL64(0);
        NI64 best_4 = x_120[i_118];
        if  ((!(IL64(16) <= n_28))) {
          goto XC2QXB4Qcl_5;}
        ;
        XC2QXB4Qcz_6: ;
        if  ((!(step_16 == IL64(1)))) {
          goto XC2QXB4Qcl_5;}
        ;
        XC2QXB4Qct_3: ;
        {
          best_4 = laneLargest_0_I4izvzj_fol00sf7x1(op_38, best_4, x_120, i_118, n_28);
          k_86 = IL64(0);
          if  ((!(best_4 == best_4))) {
            {
              if  (x_120[((NI64)(i_118 + k_86))] == x_120[((NI64)(i_118 + k_86))]) {
                while  (NIM_TRUE) {
                  {
                    k_86 = ((NI64)(k_86 + IL64(1)));}
                  if (!(x_120[((NI64)(i_118 + k_86))] == x_120[((NI64)(i_118 + k_86))])) break;}}
              ;
              XC2QXB4Qlx_7: ;}}
          else {
            {
              if  ((!(x_120[((NI64)(i_118 + k_86))] == best_4))) {
                while  (NIM_TRUE) {
                  {
                    k_86 = ((NI64)(k_86 + IL64(1)));}
                  if (!((!(x_120[((NI64)(i_118 + k_86))] == best_4)))) break;}}
              ;
              XC2QXB4Qlx_9: ;}}
          ;
          place_5 = k_86;}
        goto XC2QXB4Qce_4;
        XC2QXB4Qcl_5: ;
        {
          if  (op_38 == IL64(12)) {
            {
              while  (NIM_TRUE) {
                if  ((!(k_86 < n_28))) {
                  goto XC2QXB4Qcl_15;}
                ;
                XC2QXB4Qcz_16: ;
                if  ((!(best_4 == best_4))) {
                  goto XC2QXB4Qcl_15;}
                ;
                XC2QXB4Qct_13: ;
                {
                  NI64 v_64 = x_120[((NI64)(i_118 + ((NI64)(k_86 * step_16))))];
                  if  (best_4 < v_64) {
                    goto XC2QXB4Qct_17;}
                  ;
                  XC2QXB4Qcz_19: ;
                  if  (v_64 == v_64) {
                    goto XC2QXB4Qce_18;}
                  ;
                  XC2QXB4Qct_17: ;
                  {
                    best_4 = v_64;
                    place_5 = k_86;}
                  XC2QXB4Qce_18: ;
                  k_86 = ((NI64)(k_86 + IL64(1)));}
                goto XC2QXB4Qce_14;
                XC2QXB4Qcl_15: ;
                {
                  goto XC2QXB4Qlx_11;}
                XC2QXB4Qce_14: ;}
              XC2QXB4Qlx_11: ;}}
          else {
            {
              while  (NIM_TRUE) {
                if  ((!(k_86 < n_28))) {
                  goto XC2QXB4Qcl_24;}
                ;
                XC2QXB4Qcz_25: ;
                if  ((!(best_4 == best_4))) {
                  goto XC2QXB4Qcl_24;}
                ;
                XC2QXB4Qct_22: ;
                {
                  NI64 v_65 = x_120[((NI64)(i_118 + ((NI64)(k_86 * step_16))))];
                  if  (v_65 < best_4) {
                    goto XC2QXB4Qct_26;}
                  ;
                  XC2QXB4Qcz_28: ;
                  if  (v_65 == v_65) {
                    goto XC2QXB4Qce_27;}
                  ;
                  XC2QXB4Qct_26: ;
                  {
                    best_4 = v_65;
                    place_5 = k_86;}
                  XC2QXB4Qce_27: ;
                  k_86 = ((NI64)(k_86 + IL64(1)));}
                goto XC2QXB4Qce_23;
                XC2QXB4Qcl_24: ;
                {
                  goto XC2QXB4Qlx_20;}
                XC2QXB4Qce_23: ;}
              XC2QXB4Qlx_20: ;}}
          ;}
        XC2QXB4Qce_4: ;
        z_46[at_247] = place_5;
        at_247 = ((NI64)(at_247 + IL64(1)));}
      X60Qx_316 = len_3_I12oavy1_alg6wab0a(lanes_18);
      if (!(at_247 < X60Qx_316)) break;}}
  ;
  XC2QXB4Qlx_1: ;}
N_NOINLINE void firstPlaces_0_I1ydjx7_fol00sf7x1(BinaryOp_0_opsouyxpu op_40, NU8* x_122, seq_0_Iotb7mc_alg6wab0a lanes_19, NI64 n_30, NI64 step_17, NI64* z_47){
  NI64 at_248 = IL64(0);
  NI64 X60Qx_318 = len_3_I12oavy1_alg6wab0a(lanes_19);
  if  (at_248 < X60Qx_318) {
    while  (NIM_TRUE) {
      {
        NI64* X60Qx_319 = getQ_8_Ii9b88kX60Qbody_0_fol00sf7x1((&lanes_19), at_248);
        NI64 i_120 = (*X60Qx_319);
        NI64 k_87 = IL64(1);
        NI64 place_6 = IL64(0);
        NU8 best_5 = x_122[i_120];
        if  ((!(IL64(16) <= n_30))) {
          goto XC2QXB4Qcl_5;}
        ;
        XC2QXB4Qcz_6: ;
        if  ((!(step_17 == IL64(1)))) {
          goto XC2QXB4Qcl_5;}
        ;
        XC2QXB4Qct_3: ;
        {
          best_5 = laneLargest_0_Iphrvzo1_fol00sf7x1(op_40, best_5, x_122, i_120, n_30);
          k_87 = IL64(0);
          if  ((!(best_5 == best_5))) {
            {
              if  (x_122[((NI64)(i_120 + k_87))] == x_122[((NI64)(i_120 + k_87))]) {
                while  (NIM_TRUE) {
                  {
                    k_87 = ((NI64)(k_87 + IL64(1)));}
                  if (!(x_122[((NI64)(i_120 + k_87))] == x_122[((NI64)(i_120 + k_87))])) break;}}
              ;
              XC2QXB4Qlx_7: ;}}
          else {
            {
              if  ((!(x_122[((NI64)(i_120 + k_87))] == best_5))) {
                while  (NIM_TRUE) {
                  {
                    k_87 = ((NI64)(k_87 + IL64(1)));}
                  if (!((!(x_122[((NI64)(i_120 + k_87))] == best_5)))) break;}}
              ;
              XC2QXB4Qlx_9: ;}}
          ;
          place_6 = k_87;}
        goto XC2QXB4Qce_4;
        XC2QXB4Qcl_5: ;
        {
          if  (op_40 == IL64(12)) {
            {
              while  (NIM_TRUE) {
                if  ((!(k_87 < n_30))) {
                  goto XC2QXB4Qcl_15;}
                ;
                XC2QXB4Qcz_16: ;
                if  ((!(best_5 == best_5))) {
                  goto XC2QXB4Qcl_15;}
                ;
                XC2QXB4Qct_13: ;
                {
                  NU8 v_66 = x_122[((NI64)(i_120 + ((NI64)(k_87 * step_17))))];
                  if  (best_5 < v_66) {
                    goto XC2QXB4Qct_17;}
                  ;
                  XC2QXB4Qcz_19: ;
                  if  (v_66 == v_66) {
                    goto XC2QXB4Qce_18;}
                  ;
                  XC2QXB4Qct_17: ;
                  {
                    best_5 = v_66;
                    place_6 = k_87;}
                  XC2QXB4Qce_18: ;
                  k_87 = ((NI64)(k_87 + IL64(1)));}
                goto XC2QXB4Qce_14;
                XC2QXB4Qcl_15: ;
                {
                  goto XC2QXB4Qlx_11;}
                XC2QXB4Qce_14: ;}
              XC2QXB4Qlx_11: ;}}
          else {
            {
              while  (NIM_TRUE) {
                if  ((!(k_87 < n_30))) {
                  goto XC2QXB4Qcl_24;}
                ;
                XC2QXB4Qcz_25: ;
                if  ((!(best_5 == best_5))) {
                  goto XC2QXB4Qcl_24;}
                ;
                XC2QXB4Qct_22: ;
                {
                  NU8 v_67 = x_122[((NI64)(i_120 + ((NI64)(k_87 * step_17))))];
                  if  (v_67 < best_5) {
                    goto XC2QXB4Qct_26;}
                  ;
                  XC2QXB4Qcz_28: ;
                  if  (v_67 == v_67) {
                    goto XC2QXB4Qce_27;}
                  ;
                  XC2QXB4Qct_26: ;
                  {
                    best_5 = v_67;
                    place_6 = k_87;}
                  XC2QXB4Qce_27: ;
                  k_87 = ((NI64)(k_87 + IL64(1)));}
                goto XC2QXB4Qce_23;
                XC2QXB4Qcl_24: ;
                {
                  goto XC2QXB4Qlx_20;}
                XC2QXB4Qce_23: ;}
              XC2QXB4Qlx_20: ;}}
          ;}
        XC2QXB4Qce_4: ;
        z_47[at_248] = place_6;
        at_248 = ((NI64)(at_248 + IL64(1)));}
      X60Qx_318 = len_3_I12oavy1_alg6wab0a(lanes_19);
      if (!(at_248 < X60Qx_318)) break;}}
  ;
  XC2QXB4Qlx_1: ;}
N_NOINLINE void firstPlaces_0_I6qlfvl1_fol00sf7x1(BinaryOp_0_opsouyxpu op_42, NU16* x_124, seq_0_Iotb7mc_alg6wab0a lanes_20, NI64 n_32, NI64 step_18, NI64* z_48){
  NI64 at_249 = IL64(0);
  NI64 X60Qx_320 = len_3_I12oavy1_alg6wab0a(lanes_20);
  if  (at_249 < X60Qx_320) {
    while  (NIM_TRUE) {
      {
        NI64* X60Qx_321 = getQ_8_Ii9b88kX60Qbody_0_fol00sf7x1((&lanes_20), at_249);
        NI64 i_122 = (*X60Qx_321);
        NI64 k_88 = IL64(1);
        NI64 place_7 = IL64(0);
        NU16 best_6 = x_124[i_122];
        if  ((!(IL64(16) <= n_32))) {
          goto XC2QXB4Qcl_5;}
        ;
        XC2QXB4Qcz_6: ;
        if  ((!(step_18 == IL64(1)))) {
          goto XC2QXB4Qcl_5;}
        ;
        XC2QXB4Qct_3: ;
        {
          best_6 = laneLargest_0_Ia70hq3_fol00sf7x1(op_42, best_6, x_124, i_122, n_32);
          k_88 = IL64(0);
          if  ((!(best_6 == best_6))) {
            {
              if  (x_124[((NI64)(i_122 + k_88))] == x_124[((NI64)(i_122 + k_88))]) {
                while  (NIM_TRUE) {
                  {
                    k_88 = ((NI64)(k_88 + IL64(1)));}
                  if (!(x_124[((NI64)(i_122 + k_88))] == x_124[((NI64)(i_122 + k_88))])) break;}}
              ;
              XC2QXB4Qlx_7: ;}}
          else {
            {
              if  ((!(x_124[((NI64)(i_122 + k_88))] == best_6))) {
                while  (NIM_TRUE) {
                  {
                    k_88 = ((NI64)(k_88 + IL64(1)));}
                  if (!((!(x_124[((NI64)(i_122 + k_88))] == best_6)))) break;}}
              ;
              XC2QXB4Qlx_9: ;}}
          ;
          place_7 = k_88;}
        goto XC2QXB4Qce_4;
        XC2QXB4Qcl_5: ;
        {
          if  (op_42 == IL64(12)) {
            {
              while  (NIM_TRUE) {
                if  ((!(k_88 < n_32))) {
                  goto XC2QXB4Qcl_15;}
                ;
                XC2QXB4Qcz_16: ;
                if  ((!(best_6 == best_6))) {
                  goto XC2QXB4Qcl_15;}
                ;
                XC2QXB4Qct_13: ;
                {
                  NU16 v_68 = x_124[((NI64)(i_122 + ((NI64)(k_88 * step_18))))];
                  if  (best_6 < v_68) {
                    goto XC2QXB4Qct_17;}
                  ;
                  XC2QXB4Qcz_19: ;
                  if  (v_68 == v_68) {
                    goto XC2QXB4Qce_18;}
                  ;
                  XC2QXB4Qct_17: ;
                  {
                    best_6 = v_68;
                    place_7 = k_88;}
                  XC2QXB4Qce_18: ;
                  k_88 = ((NI64)(k_88 + IL64(1)));}
                goto XC2QXB4Qce_14;
                XC2QXB4Qcl_15: ;
                {
                  goto XC2QXB4Qlx_11;}
                XC2QXB4Qce_14: ;}
              XC2QXB4Qlx_11: ;}}
          else {
            {
              while  (NIM_TRUE) {
                if  ((!(k_88 < n_32))) {
                  goto XC2QXB4Qcl_24;}
                ;
                XC2QXB4Qcz_25: ;
                if  ((!(best_6 == best_6))) {
                  goto XC2QXB4Qcl_24;}
                ;
                XC2QXB4Qct_22: ;
                {
                  NU16 v_69 = x_124[((NI64)(i_122 + ((NI64)(k_88 * step_18))))];
                  if  (v_69 < best_6) {
                    goto XC2QXB4Qct_26;}
                  ;
                  XC2QXB4Qcz_28: ;
                  if  (v_69 == v_69) {
                    goto XC2QXB4Qce_27;}
                  ;
                  XC2QXB4Qct_26: ;
                  {
                    best_6 = v_69;
                    place_7 = k_88;}
                  XC2QXB4Qce_27: ;
                  k_88 = ((NI64)(k_88 + IL64(1)));}
                goto XC2QXB4Qce_23;
                XC2QXB4Qcl_24: ;
                {
                  goto XC2QXB4Qlx_20;}
                XC2QXB4Qce_23: ;}
              XC2QXB4Qlx_20: ;}}
          ;}
        XC2QXB4Qce_4: ;
        z_48[at_249] = place_7;
        at_249 = ((NI64)(at_249 + IL64(1)));}
      X60Qx_320 = len_3_I12oavy1_alg6wab0a(lanes_20);
      if (!(at_249 < X60Qx_320)) break;}}
  ;
  XC2QXB4Qlx_1: ;}
N_NOINLINE void firstPlaces_0_Ijxlmym1_fol00sf7x1(BinaryOp_0_opsouyxpu op_44, NU32* x_126, seq_0_Iotb7mc_alg6wab0a lanes_21, NI64 n_34, NI64 step_19, NI64* z_49){
  NI64 at_250 = IL64(0);
  NI64 X60Qx_322 = len_3_I12oavy1_alg6wab0a(lanes_21);
  if  (at_250 < X60Qx_322) {
    while  (NIM_TRUE) {
      {
        NI64* X60Qx_323 = getQ_8_Ii9b88kX60Qbody_0_fol00sf7x1((&lanes_21), at_250);
        NI64 i_124 = (*X60Qx_323);
        NI64 k_89 = IL64(1);
        NI64 place_8 = IL64(0);
        NU32 best_7 = x_126[i_124];
        if  ((!(IL64(16) <= n_34))) {
          goto XC2QXB4Qcl_5;}
        ;
        XC2QXB4Qcz_6: ;
        if  ((!(step_19 == IL64(1)))) {
          goto XC2QXB4Qcl_5;}
        ;
        XC2QXB4Qct_3: ;
        {
          best_7 = laneLargest_0_Ilr7t691_fol00sf7x1(op_44, best_7, x_126, i_124, n_34);
          k_89 = IL64(0);
          if  ((!(best_7 == best_7))) {
            {
              if  (x_126[((NI64)(i_124 + k_89))] == x_126[((NI64)(i_124 + k_89))]) {
                while  (NIM_TRUE) {
                  {
                    k_89 = ((NI64)(k_89 + IL64(1)));}
                  if (!(x_126[((NI64)(i_124 + k_89))] == x_126[((NI64)(i_124 + k_89))])) break;}}
              ;
              XC2QXB4Qlx_7: ;}}
          else {
            {
              if  ((!(x_126[((NI64)(i_124 + k_89))] == best_7))) {
                while  (NIM_TRUE) {
                  {
                    k_89 = ((NI64)(k_89 + IL64(1)));}
                  if (!((!(x_126[((NI64)(i_124 + k_89))] == best_7)))) break;}}
              ;
              XC2QXB4Qlx_9: ;}}
          ;
          place_8 = k_89;}
        goto XC2QXB4Qce_4;
        XC2QXB4Qcl_5: ;
        {
          if  (op_44 == IL64(12)) {
            {
              while  (NIM_TRUE) {
                if  ((!(k_89 < n_34))) {
                  goto XC2QXB4Qcl_15;}
                ;
                XC2QXB4Qcz_16: ;
                if  ((!(best_7 == best_7))) {
                  goto XC2QXB4Qcl_15;}
                ;
                XC2QXB4Qct_13: ;
                {
                  NU32 v_70 = x_126[((NI64)(i_124 + ((NI64)(k_89 * step_19))))];
                  if  (best_7 < v_70) {
                    goto XC2QXB4Qct_17;}
                  ;
                  XC2QXB4Qcz_19: ;
                  if  (v_70 == v_70) {
                    goto XC2QXB4Qce_18;}
                  ;
                  XC2QXB4Qct_17: ;
                  {
                    best_7 = v_70;
                    place_8 = k_89;}
                  XC2QXB4Qce_18: ;
                  k_89 = ((NI64)(k_89 + IL64(1)));}
                goto XC2QXB4Qce_14;
                XC2QXB4Qcl_15: ;
                {
                  goto XC2QXB4Qlx_11;}
                XC2QXB4Qce_14: ;}
              XC2QXB4Qlx_11: ;}}
          else {
            {
              while  (NIM_TRUE) {
                if  ((!(k_89 < n_34))) {
                  goto XC2QXB4Qcl_24;}
                ;
                XC2QXB4Qcz_25: ;
                if  ((!(best_7 == best_7))) {
                  goto XC2QXB4Qcl_24;}
                ;
                XC2QXB4Qct_22: ;
                {
                  NU32 v_71 = x_126[((NI64)(i_124 + ((NI64)(k_89 * step_19))))];
                  if  (v_71 < best_7) {
                    goto XC2QXB4Qct_26;}
                  ;
                  XC2QXB4Qcz_28: ;
                  if  (v_71 == v_71) {
                    goto XC2QXB4Qce_27;}
                  ;
                  XC2QXB4Qct_26: ;
                  {
                    best_7 = v_71;
                    place_8 = k_89;}
                  XC2QXB4Qce_27: ;
                  k_89 = ((NI64)(k_89 + IL64(1)));}
                goto XC2QXB4Qce_23;
                XC2QXB4Qcl_24: ;
                {
                  goto XC2QXB4Qlx_20;}
                XC2QXB4Qce_23: ;}
              XC2QXB4Qlx_20: ;}}
          ;}
        XC2QXB4Qce_4: ;
        z_49[at_250] = place_8;
        at_250 = ((NI64)(at_250 + IL64(1)));}
      X60Qx_322 = len_3_I12oavy1_alg6wab0a(lanes_21);
      if (!(at_250 < X60Qx_322)) break;}}
  ;
  XC2QXB4Qlx_1: ;}
N_NOINLINE void firstPlaces_0_Ig8exin1_fol00sf7x1(BinaryOp_0_opsouyxpu op_46, NU64* x_128, seq_0_Iotb7mc_alg6wab0a lanes_22, NI64 n_36, NI64 step_20, NI64* z_50){
  NI64 at_251 = IL64(0);
  NI64 X60Qx_324 = len_3_I12oavy1_alg6wab0a(lanes_22);
  if  (at_251 < X60Qx_324) {
    while  (NIM_TRUE) {
      {
        NI64* X60Qx_325 = getQ_8_Ii9b88kX60Qbody_0_fol00sf7x1((&lanes_22), at_251);
        NI64 i_126 = (*X60Qx_325);
        NI64 k_90 = IL64(1);
        NI64 place_9 = IL64(0);
        NU64 best_8 = x_128[i_126];
        if  ((!(IL64(16) <= n_36))) {
          goto XC2QXB4Qcl_5;}
        ;
        XC2QXB4Qcz_6: ;
        if  ((!(step_20 == IL64(1)))) {
          goto XC2QXB4Qcl_5;}
        ;
        XC2QXB4Qct_3: ;
        {
          best_8 = laneLargest_0_Igr7rlr1_fol00sf7x1(op_46, best_8, x_128, i_126, n_36);
          k_90 = IL64(0);
          if  ((!(best_8 == best_8))) {
            {
              if  (x_128[((NI64)(i_126 + k_90))] == x_128[((NI64)(i_126 + k_90))]) {
                while  (NIM_TRUE) {
                  {
                    k_90 = ((NI64)(k_90 + IL64(1)));}
                  if (!(x_128[((NI64)(i_126 + k_90))] == x_128[((NI64)(i_126 + k_90))])) break;}}
              ;
              XC2QXB4Qlx_7: ;}}
          else {
            {
              if  ((!(x_128[((NI64)(i_126 + k_90))] == best_8))) {
                while  (NIM_TRUE) {
                  {
                    k_90 = ((NI64)(k_90 + IL64(1)));}
                  if (!((!(x_128[((NI64)(i_126 + k_90))] == best_8)))) break;}}
              ;
              XC2QXB4Qlx_9: ;}}
          ;
          place_9 = k_90;}
        goto XC2QXB4Qce_4;
        XC2QXB4Qcl_5: ;
        {
          if  (op_46 == IL64(12)) {
            {
              while  (NIM_TRUE) {
                if  ((!(k_90 < n_36))) {
                  goto XC2QXB4Qcl_15;}
                ;
                XC2QXB4Qcz_16: ;
                if  ((!(best_8 == best_8))) {
                  goto XC2QXB4Qcl_15;}
                ;
                XC2QXB4Qct_13: ;
                {
                  NU64 v_72 = x_128[((NI64)(i_126 + ((NI64)(k_90 * step_20))))];
                  if  (best_8 < v_72) {
                    goto XC2QXB4Qct_17;}
                  ;
                  XC2QXB4Qcz_19: ;
                  if  (v_72 == v_72) {
                    goto XC2QXB4Qce_18;}
                  ;
                  XC2QXB4Qct_17: ;
                  {
                    best_8 = v_72;
                    place_9 = k_90;}
                  XC2QXB4Qce_18: ;
                  k_90 = ((NI64)(k_90 + IL64(1)));}
                goto XC2QXB4Qce_14;
                XC2QXB4Qcl_15: ;
                {
                  goto XC2QXB4Qlx_11;}
                XC2QXB4Qce_14: ;}
              XC2QXB4Qlx_11: ;}}
          else {
            {
              while  (NIM_TRUE) {
                if  ((!(k_90 < n_36))) {
                  goto XC2QXB4Qcl_24;}
                ;
                XC2QXB4Qcz_25: ;
                if  ((!(best_8 == best_8))) {
                  goto XC2QXB4Qcl_24;}
                ;
                XC2QXB4Qct_22: ;
                {
                  NU64 v_73 = x_128[((NI64)(i_126 + ((NI64)(k_90 * step_20))))];
                  if  (v_73 < best_8) {
                    goto XC2QXB4Qct_26;}
                  ;
                  XC2QXB4Qcz_28: ;
                  if  (v_73 == v_73) {
                    goto XC2QXB4Qce_27;}
                  ;
                  XC2QXB4Qct_26: ;
                  {
                    best_8 = v_73;
                    place_9 = k_90;}
                  XC2QXB4Qce_27: ;
                  k_90 = ((NI64)(k_90 + IL64(1)));}
                goto XC2QXB4Qce_23;
                XC2QXB4Qcl_24: ;
                {
                  goto XC2QXB4Qlx_20;}
                XC2QXB4Qce_23: ;}
              XC2QXB4Qlx_20: ;}}
          ;}
        XC2QXB4Qce_4: ;
        z_50[at_251] = place_9;
        at_251 = ((NI64)(at_251 + IL64(1)));}
      X60Qx_324 = len_3_I12oavy1_alg6wab0a(lanes_22);
      if (!(at_251 < X60Qx_324)) break;}}
  ;
  XC2QXB4Qlx_1: ;}
N_NOINLINE void firstPlaces_0_I3wfllb1_fol00sf7x1(BinaryOp_0_opsouyxpu op_48, NF32* x_130, seq_0_Iotb7mc_alg6wab0a lanes_23, NI64 n_38, NI64 step_21, NI64* z_51){
  NI64 at_252 = IL64(0);
  NI64 X60Qx_326 = len_3_I12oavy1_alg6wab0a(lanes_23);
  if  (at_252 < X60Qx_326) {
    while  (NIM_TRUE) {
      {
        NI64* X60Qx_327 = getQ_8_Ii9b88kX60Qbody_0_fol00sf7x1((&lanes_23), at_252);
        NI64 i_128 = (*X60Qx_327);
        NI64 k_91 = IL64(1);
        NI64 place_10 = IL64(0);
        NF32 best_9 = x_130[i_128];
        if  ((!(IL64(16) <= n_38))) {
          goto XC2QXB4Qcl_5;}
        ;
        XC2QXB4Qcz_6: ;
        if  ((!(step_21 == IL64(1)))) {
          goto XC2QXB4Qcl_5;}
        ;
        XC2QXB4Qct_3: ;
        {
          best_9 = laneLargest_0_Ip1tmt81_fol00sf7x1(op_48, best_9, x_130, i_128, n_38);
          k_91 = IL64(0);
          if  ((!(best_9 == best_9))) {
            {
              if  (x_130[((NI64)(i_128 + k_91))] == x_130[((NI64)(i_128 + k_91))]) {
                while  (NIM_TRUE) {
                  {
                    k_91 = ((NI64)(k_91 + IL64(1)));}
                  if (!(x_130[((NI64)(i_128 + k_91))] == x_130[((NI64)(i_128 + k_91))])) break;}}
              ;
              XC2QXB4Qlx_7: ;}}
          else {
            {
              if  ((!(x_130[((NI64)(i_128 + k_91))] == best_9))) {
                while  (NIM_TRUE) {
                  {
                    k_91 = ((NI64)(k_91 + IL64(1)));}
                  if (!((!(x_130[((NI64)(i_128 + k_91))] == best_9)))) break;}}
              ;
              XC2QXB4Qlx_9: ;}}
          ;
          place_10 = k_91;}
        goto XC2QXB4Qce_4;
        XC2QXB4Qcl_5: ;
        {
          if  (op_48 == IL64(12)) {
            {
              while  (NIM_TRUE) {
                if  ((!(k_91 < n_38))) {
                  goto XC2QXB4Qcl_15;}
                ;
                XC2QXB4Qcz_16: ;
                if  ((!(best_9 == best_9))) {
                  goto XC2QXB4Qcl_15;}
                ;
                XC2QXB4Qct_13: ;
                {
                  NF32 v_74 = x_130[((NI64)(i_128 + ((NI64)(k_91 * step_21))))];
                  if  (best_9 < v_74) {
                    goto XC2QXB4Qct_17;}
                  ;
                  XC2QXB4Qcz_19: ;
                  if  (v_74 == v_74) {
                    goto XC2QXB4Qce_18;}
                  ;
                  XC2QXB4Qct_17: ;
                  {
                    best_9 = v_74;
                    place_10 = k_91;}
                  XC2QXB4Qce_18: ;
                  k_91 = ((NI64)(k_91 + IL64(1)));}
                goto XC2QXB4Qce_14;
                XC2QXB4Qcl_15: ;
                {
                  goto XC2QXB4Qlx_11;}
                XC2QXB4Qce_14: ;}
              XC2QXB4Qlx_11: ;}}
          else {
            {
              while  (NIM_TRUE) {
                if  ((!(k_91 < n_38))) {
                  goto XC2QXB4Qcl_24;}
                ;
                XC2QXB4Qcz_25: ;
                if  ((!(best_9 == best_9))) {
                  goto XC2QXB4Qcl_24;}
                ;
                XC2QXB4Qct_22: ;
                {
                  NF32 v_75 = x_130[((NI64)(i_128 + ((NI64)(k_91 * step_21))))];
                  if  (v_75 < best_9) {
                    goto XC2QXB4Qct_26;}
                  ;
                  XC2QXB4Qcz_28: ;
                  if  (v_75 == v_75) {
                    goto XC2QXB4Qce_27;}
                  ;
                  XC2QXB4Qct_26: ;
                  {
                    best_9 = v_75;
                    place_10 = k_91;}
                  XC2QXB4Qce_27: ;
                  k_91 = ((NI64)(k_91 + IL64(1)));}
                goto XC2QXB4Qce_23;
                XC2QXB4Qcl_24: ;
                {
                  goto XC2QXB4Qlx_20;}
                XC2QXB4Qce_23: ;}
              XC2QXB4Qlx_20: ;}}
          ;}
        XC2QXB4Qce_4: ;
        z_51[at_252] = place_10;
        at_252 = ((NI64)(at_252 + IL64(1)));}
      X60Qx_326 = len_3_I12oavy1_alg6wab0a(lanes_23);
      if (!(at_252 < X60Qx_326)) break;}}
  ;
  XC2QXB4Qlx_1: ;}
N_NOINLINE void firstPlaces_0_I3jc90i1_fol00sf7x1(BinaryOp_0_opsouyxpu op_50, NF64* x_132, seq_0_Iotb7mc_alg6wab0a lanes_24, NI64 n_40, NI64 step_22, NI64* z_52){
  NI64 at_253 = IL64(0);
  NI64 X60Qx_328 = len_3_I12oavy1_alg6wab0a(lanes_24);
  if  (at_253 < X60Qx_328) {
    while  (NIM_TRUE) {
      {
        NI64* X60Qx_329 = getQ_8_Ii9b88kX60Qbody_0_fol00sf7x1((&lanes_24), at_253);
        NI64 i_130 = (*X60Qx_329);
        NI64 k_92 = IL64(1);
        NI64 place_11 = IL64(0);
        NF64 best_10 = x_132[i_130];
        if  ((!(IL64(16) <= n_40))) {
          goto XC2QXB4Qcl_5;}
        ;
        XC2QXB4Qcz_6: ;
        if  ((!(step_22 == IL64(1)))) {
          goto XC2QXB4Qcl_5;}
        ;
        XC2QXB4Qct_3: ;
        {
          best_10 = laneLargest_0_Iahzyqe1_fol00sf7x1(op_50, best_10, x_132, i_130, n_40);
          k_92 = IL64(0);
          if  ((!(best_10 == best_10))) {
            {
              if  (x_132[((NI64)(i_130 + k_92))] == x_132[((NI64)(i_130 + k_92))]) {
                while  (NIM_TRUE) {
                  {
                    k_92 = ((NI64)(k_92 + IL64(1)));}
                  if (!(x_132[((NI64)(i_130 + k_92))] == x_132[((NI64)(i_130 + k_92))])) break;}}
              ;
              XC2QXB4Qlx_7: ;}}
          else {
            {
              if  ((!(x_132[((NI64)(i_130 + k_92))] == best_10))) {
                while  (NIM_TRUE) {
                  {
                    k_92 = ((NI64)(k_92 + IL64(1)));}
                  if (!((!(x_132[((NI64)(i_130 + k_92))] == best_10)))) break;}}
              ;
              XC2QXB4Qlx_9: ;}}
          ;
          place_11 = k_92;}
        goto XC2QXB4Qce_4;
        XC2QXB4Qcl_5: ;
        {
          if  (op_50 == IL64(12)) {
            {
              while  (NIM_TRUE) {
                if  ((!(k_92 < n_40))) {
                  goto XC2QXB4Qcl_15;}
                ;
                XC2QXB4Qcz_16: ;
                if  ((!(best_10 == best_10))) {
                  goto XC2QXB4Qcl_15;}
                ;
                XC2QXB4Qct_13: ;
                {
                  NF64 v_76 = x_132[((NI64)(i_130 + ((NI64)(k_92 * step_22))))];
                  if  (best_10 < v_76) {
                    goto XC2QXB4Qct_17;}
                  ;
                  XC2QXB4Qcz_19: ;
                  if  (v_76 == v_76) {
                    goto XC2QXB4Qce_18;}
                  ;
                  XC2QXB4Qct_17: ;
                  {
                    best_10 = v_76;
                    place_11 = k_92;}
                  XC2QXB4Qce_18: ;
                  k_92 = ((NI64)(k_92 + IL64(1)));}
                goto XC2QXB4Qce_14;
                XC2QXB4Qcl_15: ;
                {
                  goto XC2QXB4Qlx_11;}
                XC2QXB4Qce_14: ;}
              XC2QXB4Qlx_11: ;}}
          else {
            {
              while  (NIM_TRUE) {
                if  ((!(k_92 < n_40))) {
                  goto XC2QXB4Qcl_24;}
                ;
                XC2QXB4Qcz_25: ;
                if  ((!(best_10 == best_10))) {
                  goto XC2QXB4Qcl_24;}
                ;
                XC2QXB4Qct_22: ;
                {
                  NF64 v_77 = x_132[((NI64)(i_130 + ((NI64)(k_92 * step_22))))];
                  if  (v_77 < best_10) {
                    goto XC2QXB4Qct_26;}
                  ;
                  XC2QXB4Qcz_28: ;
                  if  (v_77 == v_77) {
                    goto XC2QXB4Qce_27;}
                  ;
                  XC2QXB4Qct_26: ;
                  {
                    best_10 = v_77;
                    place_11 = k_92;}
                  XC2QXB4Qce_27: ;
                  k_92 = ((NI64)(k_92 + IL64(1)));}
                goto XC2QXB4Qce_23;
                XC2QXB4Qcl_24: ;
                {
                  goto XC2QXB4Qlx_20;}
                XC2QXB4Qce_23: ;}
              XC2QXB4Qlx_20: ;}}
          ;}
        XC2QXB4Qce_4: ;
        z_52[at_253] = place_11;
        at_253 = ((NI64)(at_253 + IL64(1)));}
      X60Qx_328 = len_3_I12oavy1_alg6wab0a(lanes_24);
      if (!(at_253 < X60Qx_328)) break;}}
  ;
  XC2QXB4Qlx_1: ;}
ErrorCode_0_sysvq0asl summed_0_Ieyaqwb_fol00sf7x1(Walk_0_bufycwoyy1* w_39, Gather_0_fol00sf7x1* g_12, Numbers_0_Id2xy7l_ariqv3zzs* x_136, Numbers_0_Id2xy7l_ariqv3zzs* z_55, NF32 none_10){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_I98s1ya_fol00sf7x1 wide_6;
  {
    {
      wide_6 = (seq_0_I98s1ya_fol00sf7x1){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_1003: ;}}
  NI64 X60Qx_337;
  {
    {
      X60Qx_337 = (*g_12).core_0.len_0;
      returnLabelX60Qh_1013: ;}}
  NI64 X60Qx_338 = min_3_sysvq0asl((*g_12).chunk_0, (*g_12).rows_0);
  {
    NI64 nX60Qh_1014 = ((NI64)(X60Qx_337 * X60Qx_338));
    {
      {
        {
          (*(&wide_6)).len_0 = IL64(0);
          (*(&wide_6)).data_0 = NIM_NIL;
          returnLabelX60Qh_1023: ;}}
      {
        {
          if  ((!(IL64(0) <= nX60Qh_1014))) {
            panic_0_sysvq0asl((string_0_sysvq0asl){
              .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I18379272799612419387_alg6wab0a)}
            );}
          ;
          {
            {
              if  (nX60Qh_1014 == IL64(0)) {
                wide_6 = (seq_0_I98s1ya_fol00sf7x1){
                  .len_0 = nX60Qh_1014, .data_0 = NIM_NIL}
                ;}
              else {
                NI64 memSizeX60Qh_1029;
                {
                  {
                    NI64 X60QconstRefTempX60Qh_1035;
                    LENGC_OVF_ = __builtin_mul_overflow(nX60Qh_1014, sizeof(NF32), &X60QconstRefTempX60Qh_1035);
                    memSizeX60Qh_1029 = X60QconstRefTempX60Qh_1035;
                    if  (LENGC_OVF_) {
                      goto XC2QXB4QctX60Qh_1037;}
                    ;
                    XC2QXB4QczX60Qh_1036: ;
                    if  ((!(((NI64)IL64(4611686018427387903)) < nX60Qh_1014))) {
                      goto XC2QXB4QceX60Qh_1038;}
                    ;
                    XC2QXB4QctX60Qh_1037: ;
                    {
                      memSizeX60Qh_1029 = ((NI64)IL64(9223372036854775807));}
                    XC2QXB4QceX60Qh_1038: ;
                    returnLabelX60Qh_1039: ;}}
                void* X60QxX60Qh_1030 = alloc_1_sysvq0asl(memSizeX60Qh_1029);
                wide_6 = (seq_0_I98s1ya_fol00sf7x1){
                  .len_0 = nX60Qh_1014, .data_0 = ((NF32*)X60QxX60Qh_1030)}
                ;
                if  ((!(wide_6.data_0 == NIM_NIL))) {
                  string_0_sysvq0asl X60QxX60Qh_1031 = (string_0_sysvq0asl){
                    .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
                  ;}
                else {
                  wide_6.len_0 = IL64(0);
                  oomHandler_0_sysvq0asl(memSizeX60Qh_1029);}
                ;}
              ;
              returnLabelX60Qh_1032: ;}}
          returnLabelX60Qh_1026: ;}}
      goto XC2QXB4QceX60Qh_1020;
      XC2QXB4QczX60Qh_1017: ;
      if  ((!(IL64(0) < nX60Qh_1014))) {
        goto XC2QXB4QceX60Qh_1020;}
      ;
      XC2QXB4QctX60Qh_1018: ;
      {
        NF32* X60QxX60Qh_1019;
        {
          {
            if  ((!(IL64(0) < (*(&wide_6)).len_0))) {
              panic_0_sysvq0asl((string_0_sysvq0asl){
                .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
              );}
            ;
            if  ((!(IL64(0) <= IL64(0)))) {
              panic_0_sysvq0asl((string_0_sysvq0asl){
                .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
              );}
            ;
            {
              {
                X60QxX60Qh_1019 = (&(*(&(*(&wide_6)))).data_0[IL64(0)]);
                returnLabelX60Qh_1047: ;}}
            returnLabelX60Qh_1043: ;}}
        zeroMem_0_sysvq0asl(((void*)((void*)(&(*X60QxX60Qh_1019)))), ((NI64)(nX60Qh_1014 * sizeof(NF32))));}
      XC2QXB4QceX60Qh_1020: ;
      returnLabelX60Qh_1021: ;}}
  NI64 X60Qx_339;
  {
    {
      X60Qx_339 = (*g_12).core_0.len_0;
      returnLabelX60Qh_1050: ;}}
  if  (X60Qx_339 == IL64(0)) {
    {
      NI64 X60Qx_340;
      {
        {
          X60Qx_340 = (*(&(*x_136))).count_0;
          returnLabelX60Qh_1053: ;}}
      NI64 X60Qx_341;
      {
        {
          X60Qx_341 = (*(&(*z_55))).count_0;
          returnLabelX60Qh_1056: ;}}
      ErrorCode_0_sysvq0asl X60QcanRaise_0 = checkWalk_0_bufycwoyy1((&(*w_39)), X60Qx_340, X60Qx_341, ((NI64)IL64(9223372036854775807)));
      if  (X60QcanRaise_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_2 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            if  ((!(wide_6.data_0 == NIM_NIL))) {
              {
                NI64 iX60Qh_1058 = IL64(0);
                XC2QXB4QlxX60Qh_1059: ;
                NB8 fencedX60Qh_1060;
                {
                  {
                    fencedX60Qh_1060 = NIM_FALSE;
                    returnLabelX60Qh_1063: ;}}
                dealloc_1_sysvq0asl(((void*)((void*)wide_6.data_0)));
                seqFenceExit_0_sysvq0asl(fencedX60Qh_1060);}}
            ;
            returnLabelX60Qh_1061: ;}}
        exc_0_sysvq0asl = X60QexitExc_2;
        return X60QcanRaise_0;}
      ;}}
  ;
  NF32* X60Qx_342;
  {
    {
      X60Qx_342 = (*(&(*x_136))).first_0;
      returnLabelX60Qh_1066: ;}}
  NF32* X60Qx_343;
  {
    {
      X60Qx_343 = (*z_55).first_0;
      returnLabelX60Qh_1069: ;}}
  rowsSummed_0_Ic8buzt1_fol00sf7x1(w_39, (&(*g_12)), X60Qx_342, X60Qx_343, (&wide_6), none_10);
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_3 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      if  ((!(wide_6.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_1071 = IL64(0);
          XC2QXB4QlxX60Qh_1072: ;
          NB8 fencedX60Qh_1073;
          {
            {
              fencedX60Qh_1073 = NIM_FALSE;
              returnLabelX60Qh_1076: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)wide_6.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_1073);}}
      ;
      returnLabelX60Qh_1074: ;}}
  exc_0_sysvq0asl = X60QexitExc_3;
  return IL64(0);}
ErrorCode_0_sysvq0asl pairSummed_0_I6lil311_fol00sf7x1(Walk_0_bufycwoyy1* w_43, Gather_0_fol00sf7x1* g_14, Numbers_0_I7tianu1_ariqv3zzs* x_140, Numbers_0_I7tianu1_ariqv3zzs* z_59, NF64 none_12){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Izimvvd1_ans73xenm wide_8;
  {
    {
      wide_8 = (seq_0_Izimvvd1_ans73xenm){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_1094: ;}}
  NI64 X60Qx_349;
  {
    {
      X60Qx_349 = (*g_14).core_0.len_0;
      returnLabelX60Qh_1104: ;}}
  NI64 X60Qx_350 = min_3_sysvq0asl((*g_14).chunk_0, (*g_14).rows_0);
  {
    NI64 nX60Qh_1105 = ((NI64)(((NI64)(IL64(2) * X60Qx_349)) * X60Qx_350));
    {
      {
        {
          (*(&wide_8)).len_0 = IL64(0);
          (*(&wide_8)).data_0 = NIM_NIL;
          returnLabelX60Qh_1114: ;}}
      {
        {
          if  ((!(IL64(0) <= nX60Qh_1105))) {
            panic_0_sysvq0asl((string_0_sysvq0asl){
              .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I18379272799612419387_alg6wab0a)}
            );}
          ;
          {
            {
              if  (nX60Qh_1105 == IL64(0)) {
                wide_8 = (seq_0_Izimvvd1_ans73xenm){
                  .len_0 = nX60Qh_1105, .data_0 = NIM_NIL}
                ;}
              else {
                NI64 memSizeX60Qh_1120;
                {
                  {
                    NI64 X60QconstRefTempX60Qh_1126;
                    LENGC_OVF_ = __builtin_mul_overflow(nX60Qh_1105, sizeof(NF64), &X60QconstRefTempX60Qh_1126);
                    memSizeX60Qh_1120 = X60QconstRefTempX60Qh_1126;
                    if  (LENGC_OVF_) {
                      goto XC2QXB4QctX60Qh_1128;}
                    ;
                    XC2QXB4QczX60Qh_1127: ;
                    if  ((!(((NI64)IL64(4611686018427387903)) < nX60Qh_1105))) {
                      goto XC2QXB4QceX60Qh_1129;}
                    ;
                    XC2QXB4QctX60Qh_1128: ;
                    {
                      memSizeX60Qh_1120 = ((NI64)IL64(9223372036854775807));}
                    XC2QXB4QceX60Qh_1129: ;
                    returnLabelX60Qh_1130: ;}}
                void* X60QxX60Qh_1121 = alloc_1_sysvq0asl(memSizeX60Qh_1120);
                wide_8 = (seq_0_Izimvvd1_ans73xenm){
                  .len_0 = nX60Qh_1105, .data_0 = ((NF64*)X60QxX60Qh_1121)}
                ;
                if  ((!(wide_8.data_0 == NIM_NIL))) {
                  string_0_sysvq0asl X60QxX60Qh_1122 = (string_0_sysvq0asl){
                    .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
                  ;}
                else {
                  wide_8.len_0 = IL64(0);
                  oomHandler_0_sysvq0asl(memSizeX60Qh_1120);}
                ;}
              ;
              returnLabelX60Qh_1123: ;}}
          returnLabelX60Qh_1117: ;}}
      goto XC2QXB4QceX60Qh_1111;
      XC2QXB4QczX60Qh_1108: ;
      if  ((!(IL64(0) < nX60Qh_1105))) {
        goto XC2QXB4QceX60Qh_1111;}
      ;
      XC2QXB4QctX60Qh_1109: ;
      {
        NF64* X60QxX60Qh_1110;
        {
          {
            if  ((!(IL64(0) < (*(&wide_8)).len_0))) {
              panic_0_sysvq0asl((string_0_sysvq0asl){
                .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
              );}
            ;
            if  ((!(IL64(0) <= IL64(0)))) {
              panic_0_sysvq0asl((string_0_sysvq0asl){
                .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
              );}
            ;
            {
              {
                X60QxX60Qh_1110 = (&(*(&(*(&wide_8)))).data_0[IL64(0)]);
                returnLabelX60Qh_1138: ;}}
            returnLabelX60Qh_1134: ;}}
        zeroMem_0_sysvq0asl(((void*)((void*)(&(*X60QxX60Qh_1110)))), ((NI64)(nX60Qh_1105 * sizeof(NF64))));}
      XC2QXB4QceX60Qh_1111: ;
      returnLabelX60Qh_1112: ;}}
  NI64 X60Qx_351;
  {
    {
      X60Qx_351 = (*g_14).core_0.len_0;
      returnLabelX60Qh_1141: ;}}
  if  (X60Qx_351 == IL64(0)) {
    {
      NI64 X60Qx_352;
      {
        {
          X60Qx_352 = (*(&(*x_140))).count_0;
          returnLabelX60Qh_1144: ;}}
      NI64 X60Qx_353;
      {
        {
          X60Qx_353 = (*(&(*z_59))).count_0;
          returnLabelX60Qh_1147: ;}}
      ErrorCode_0_sysvq0asl X60QcanRaise_0 = checkWalk_0_bufycwoyy1((&(*w_43)), ((NI64)(X60Qx_352 / IL64(2))), ((NI64)(X60Qx_353 / IL64(2))), ((NI64)IL64(9223372036854775807)));
      if  (X60QcanRaise_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_4 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            if  ((!(wide_8.data_0 == NIM_NIL))) {
              {
                NI64 iX60Qh_1149 = IL64(0);
                XC2QXB4QlxX60Qh_1150: ;
                NB8 fencedX60Qh_1151;
                {
                  {
                    fencedX60Qh_1151 = NIM_FALSE;
                    returnLabelX60Qh_1154: ;}}
                dealloc_1_sysvq0asl(((void*)((void*)wide_8.data_0)));
                seqFenceExit_0_sysvq0asl(fencedX60Qh_1151);}}
            ;
            returnLabelX60Qh_1152: ;}}
        exc_0_sysvq0asl = X60QexitExc_4;
        return X60QcanRaise_0;}
      ;}}
  ;
  NF64* X60Qx_354;
  {
    {
      X60Qx_354 = (*(&(*x_140))).first_0;
      returnLabelX60Qh_1157: ;}}
  NF64* X60Qx_355;
  {
    {
      X60Qx_355 = (*z_59).first_0;
      returnLabelX60Qh_1160: ;}}
  pairsSummed_0_Igqwoky_fol00sf7x1(w_43, (&(*g_14)), X60Qx_354, X60Qx_355, (&wide_8), none_12);
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_5 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      if  ((!(wide_8.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_1162 = IL64(0);
          XC2QXB4QlxX60Qh_1163: ;
          NB8 fencedX60Qh_1164;
          {
            {
              fencedX60Qh_1164 = NIM_FALSE;
              returnLabelX60Qh_1167: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)wide_8.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_1164);}}
      ;
      returnLabelX60Qh_1165: ;}}
  exc_0_sysvq0asl = X60QexitExc_5;
  return IL64(0);}
ErrorCode_0_sysvq0asl summed_0_Ijx5mrr_fol00sf7x1(Walk_0_bufycwoyy1* w_45, Gather_0_fol00sf7x1* g_16, Numbers_0_I7tianu1_ariqv3zzs* x_142, Numbers_0_I7tianu1_ariqv3zzs* z_61, NF64 none_14){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Izimvvd1_ans73xenm wide_10;
  {
    {
      wide_10 = (seq_0_Izimvvd1_ans73xenm){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_1173: ;}}
  NI64 X60Qx_356;
  {
    {
      X60Qx_356 = (*g_16).core_0.len_0;
      returnLabelX60Qh_1183: ;}}
  NI64 X60Qx_357 = min_3_sysvq0asl((*g_16).chunk_0, (*g_16).rows_0);
  {
    NI64 nX60Qh_1184 = ((NI64)(X60Qx_356 * X60Qx_357));
    {
      {
        {
          (*(&wide_10)).len_0 = IL64(0);
          (*(&wide_10)).data_0 = NIM_NIL;
          returnLabelX60Qh_1193: ;}}
      {
        {
          if  ((!(IL64(0) <= nX60Qh_1184))) {
            panic_0_sysvq0asl((string_0_sysvq0asl){
              .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I18379272799612419387_alg6wab0a)}
            );}
          ;
          {
            {
              if  (nX60Qh_1184 == IL64(0)) {
                wide_10 = (seq_0_Izimvvd1_ans73xenm){
                  .len_0 = nX60Qh_1184, .data_0 = NIM_NIL}
                ;}
              else {
                NI64 memSizeX60Qh_1199;
                {
                  {
                    NI64 X60QconstRefTempX60Qh_1205;
                    LENGC_OVF_ = __builtin_mul_overflow(nX60Qh_1184, sizeof(NF64), &X60QconstRefTempX60Qh_1205);
                    memSizeX60Qh_1199 = X60QconstRefTempX60Qh_1205;
                    if  (LENGC_OVF_) {
                      goto XC2QXB4QctX60Qh_1207;}
                    ;
                    XC2QXB4QczX60Qh_1206: ;
                    if  ((!(((NI64)IL64(4611686018427387903)) < nX60Qh_1184))) {
                      goto XC2QXB4QceX60Qh_1208;}
                    ;
                    XC2QXB4QctX60Qh_1207: ;
                    {
                      memSizeX60Qh_1199 = ((NI64)IL64(9223372036854775807));}
                    XC2QXB4QceX60Qh_1208: ;
                    returnLabelX60Qh_1209: ;}}
                void* X60QxX60Qh_1200 = alloc_1_sysvq0asl(memSizeX60Qh_1199);
                wide_10 = (seq_0_Izimvvd1_ans73xenm){
                  .len_0 = nX60Qh_1184, .data_0 = ((NF64*)X60QxX60Qh_1200)}
                ;
                if  ((!(wide_10.data_0 == NIM_NIL))) {
                  string_0_sysvq0asl X60QxX60Qh_1201 = (string_0_sysvq0asl){
                    .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
                  ;}
                else {
                  wide_10.len_0 = IL64(0);
                  oomHandler_0_sysvq0asl(memSizeX60Qh_1199);}
                ;}
              ;
              returnLabelX60Qh_1202: ;}}
          returnLabelX60Qh_1196: ;}}
      goto XC2QXB4QceX60Qh_1190;
      XC2QXB4QczX60Qh_1187: ;
      if  ((!(IL64(0) < nX60Qh_1184))) {
        goto XC2QXB4QceX60Qh_1190;}
      ;
      XC2QXB4QctX60Qh_1188: ;
      {
        NF64* X60QxX60Qh_1189;
        {
          {
            if  ((!(IL64(0) < (*(&wide_10)).len_0))) {
              panic_0_sysvq0asl((string_0_sysvq0asl){
                .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
              );}
            ;
            if  ((!(IL64(0) <= IL64(0)))) {
              panic_0_sysvq0asl((string_0_sysvq0asl){
                .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
              );}
            ;
            {
              {
                X60QxX60Qh_1189 = (&(*(&(*(&wide_10)))).data_0[IL64(0)]);
                returnLabelX60Qh_1217: ;}}
            returnLabelX60Qh_1213: ;}}
        zeroMem_0_sysvq0asl(((void*)((void*)(&(*X60QxX60Qh_1189)))), ((NI64)(nX60Qh_1184 * sizeof(NF64))));}
      XC2QXB4QceX60Qh_1190: ;
      returnLabelX60Qh_1191: ;}}
  NI64 X60Qx_358;
  {
    {
      X60Qx_358 = (*g_16).core_0.len_0;
      returnLabelX60Qh_1220: ;}}
  if  (X60Qx_358 == IL64(0)) {
    {
      NI64 X60Qx_359;
      {
        {
          X60Qx_359 = (*(&(*x_142))).count_0;
          returnLabelX60Qh_1223: ;}}
      NI64 X60Qx_360;
      {
        {
          X60Qx_360 = (*(&(*z_61))).count_0;
          returnLabelX60Qh_1226: ;}}
      ErrorCode_0_sysvq0asl X60QcanRaise_0 = checkWalk_0_bufycwoyy1((&(*w_45)), X60Qx_359, X60Qx_360, ((NI64)IL64(9223372036854775807)));
      if  (X60QcanRaise_0) {
        X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_6 = exc_0_sysvq0asl;
        exc_0_sysvq0asl = NIM_NIL;
        {
          {
            if  ((!(wide_10.data_0 == NIM_NIL))) {
              {
                NI64 iX60Qh_1228 = IL64(0);
                XC2QXB4QlxX60Qh_1229: ;
                NB8 fencedX60Qh_1230;
                {
                  {
                    fencedX60Qh_1230 = NIM_FALSE;
                    returnLabelX60Qh_1233: ;}}
                dealloc_1_sysvq0asl(((void*)((void*)wide_10.data_0)));
                seqFenceExit_0_sysvq0asl(fencedX60Qh_1230);}}
            ;
            returnLabelX60Qh_1231: ;}}
        exc_0_sysvq0asl = X60QexitExc_6;
        return X60QcanRaise_0;}
      ;}}
  ;
  NF64* X60Qx_361;
  {
    {
      X60Qx_361 = (*(&(*x_142))).first_0;
      returnLabelX60Qh_1236: ;}}
  NF64* X60Qx_362;
  {
    {
      X60Qx_362 = (*z_61).first_0;
      returnLabelX60Qh_1239: ;}}
  rowsSummed_0_Itds8c7_fol00sf7x1(w_45, (&(*g_16)), X60Qx_361, X60Qx_362, (&wide_10), none_14);
  X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_7 = exc_0_sysvq0asl;
  exc_0_sysvq0asl = NIM_NIL;
  {
    {
      if  ((!(wide_10.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_1241 = IL64(0);
          XC2QXB4QlxX60Qh_1242: ;
          NB8 fencedX60Qh_1243;
          {
            {
              fencedX60Qh_1243 = NIM_FALSE;
              returnLabelX60Qh_1246: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)wide_10.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_1243);}}
      ;
      returnLabelX60Qh_1244: ;}}
  exc_0_sysvq0asl = X60QexitExc_7;
  return IL64(0);}
ErrorCode_0_sysvq0asl largest_0_I259k5v_fol00sf7x1(ReduceOp_0_opsouyxpu op_54, Walk_0_bufycwoyy1* w_47, Numbers_0_I7tianu1_ariqv3zzs* x_144, Numbers_0_I7tianu1_ariqv3zzs* z_63){
  NI64 X60Qx_363;
  {
    {
      X60Qx_363 = (*(&(*x_144))).count_0;
      returnLabelX60Qh_1249: ;}}
  NI64 X60Qx_364;
  {
    {
      X60Qx_364 = (*(&(*z_63))).count_0;
      returnLabelX60Qh_1252: ;}}
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = checkWalk_0_bufycwoyy1((&(*w_47)), X60Qx_363, X60Qx_364, ((NI64)IL64(9223372036854775807)));
  if  (X60QcanRaise_0) {
    return X60QcanRaise_0;}
  ;
  BinaryOp_0_opsouyxpu X60Qx_365;
  if  (op_54 == IL64(2)) {
    {
      X60Qx_365 = IL64(12);}}
  else {
    {
      X60Qx_365 = IL64(13);}}
  ;
  NF64* X60Qx_366;
  {
    {
      X60Qx_366 = (*(&(*x_144))).first_0;
      returnLabelX60Qh_1255: ;}}
  NF64* X60Qx_367;
  {
    {
      X60Qx_367 = (*z_63).first_0;
      returnLabelX60Qh_1258: ;}}
  rowsLargest_0_Ih6n30l_fol00sf7x1(X60Qx_365, w_47, X60Qx_366, X60Qx_367);
  return IL64(0);}
ErrorCode_0_sysvq0asl largest_0_I76h2j41_fol00sf7x1(ReduceOp_0_opsouyxpu op_56, Walk_0_bufycwoyy1* w_49, Numbers_0_I3p523h_ariqv3zzs* x_146, Numbers_0_I3p523h_ariqv3zzs* z_65){
  NI64 X60Qx_368;
  {
    {
      X60Qx_368 = (*(&(*x_146))).count_0;
      returnLabelX60Qh_1261: ;}}
  NI64 X60Qx_369;
  {
    {
      X60Qx_369 = (*(&(*z_65))).count_0;
      returnLabelX60Qh_1264: ;}}
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = checkWalk_0_bufycwoyy1((&(*w_49)), X60Qx_368, X60Qx_369, ((NI64)IL64(9223372036854775807)));
  if  (X60QcanRaise_0) {
    return X60QcanRaise_0;}
  ;
  BinaryOp_0_opsouyxpu X60Qx_370;
  if  (op_56 == IL64(2)) {
    {
      X60Qx_370 = IL64(12);}}
  else {
    {
      X60Qx_370 = IL64(13);}}
  ;
  NI8* X60Qx_371;
  {
    {
      X60Qx_371 = (*(&(*x_146))).first_0;
      returnLabelX60Qh_1267: ;}}
  NI8* X60Qx_372;
  {
    {
      X60Qx_372 = (*z_65).first_0;
      returnLabelX60Qh_1270: ;}}
  rowsLargest_0_Iakw9xi_fol00sf7x1(X60Qx_370, w_49, X60Qx_371, X60Qx_372);
  return IL64(0);}
ErrorCode_0_sysvq0asl largest_0_Ibxliwm1_fol00sf7x1(ReduceOp_0_opsouyxpu op_58, Walk_0_bufycwoyy1* w_51, Numbers_0_Iwwxxzg1_ariqv3zzs* x_148, Numbers_0_Iwwxxzg1_ariqv3zzs* z_67){
  NI64 X60Qx_373;
  {
    {
      X60Qx_373 = (*(&(*x_148))).count_0;
      returnLabelX60Qh_1273: ;}}
  NI64 X60Qx_374;
  {
    {
      X60Qx_374 = (*(&(*z_67))).count_0;
      returnLabelX60Qh_1276: ;}}
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = checkWalk_0_bufycwoyy1((&(*w_51)), X60Qx_373, X60Qx_374, ((NI64)IL64(9223372036854775807)));
  if  (X60QcanRaise_0) {
    return X60QcanRaise_0;}
  ;
  BinaryOp_0_opsouyxpu X60Qx_375;
  if  (op_58 == IL64(2)) {
    {
      X60Qx_375 = IL64(12);}}
  else {
    {
      X60Qx_375 = IL64(13);}}
  ;
  NI16* X60Qx_376;
  {
    {
      X60Qx_376 = (*(&(*x_148))).first_0;
      returnLabelX60Qh_1279: ;}}
  NI16* X60Qx_377;
  {
    {
      X60Qx_377 = (*z_67).first_0;
      returnLabelX60Qh_1282: ;}}
  rowsLargest_0_Ihqfluw1_fol00sf7x1(X60Qx_375, w_51, X60Qx_376, X60Qx_377);
  return IL64(0);}
ErrorCode_0_sysvq0asl largest_0_Iidwf101_fol00sf7x1(ReduceOp_0_opsouyxpu op_60, Walk_0_bufycwoyy1* w_53, Numbers_0_Ialug1c1_ariqv3zzs* x_150, Numbers_0_Ialug1c1_ariqv3zzs* z_69){
  NI64 X60Qx_378;
  {
    {
      X60Qx_378 = (*(&(*x_150))).count_0;
      returnLabelX60Qh_1285: ;}}
  NI64 X60Qx_379;
  {
    {
      X60Qx_379 = (*(&(*z_69))).count_0;
      returnLabelX60Qh_1288: ;}}
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = checkWalk_0_bufycwoyy1((&(*w_53)), X60Qx_378, X60Qx_379, ((NI64)IL64(9223372036854775807)));
  if  (X60QcanRaise_0) {
    return X60QcanRaise_0;}
  ;
  BinaryOp_0_opsouyxpu X60Qx_380;
  if  (op_60 == IL64(2)) {
    {
      X60Qx_380 = IL64(12);}}
  else {
    {
      X60Qx_380 = IL64(13);}}
  ;
  NI32* X60Qx_381;
  {
    {
      X60Qx_381 = (*(&(*x_150))).first_0;
      returnLabelX60Qh_1291: ;}}
  NI32* X60Qx_382;
  {
    {
      X60Qx_382 = (*z_69).first_0;
      returnLabelX60Qh_1294: ;}}
  rowsLargest_0_Iaa3ys61_fol00sf7x1(X60Qx_380, w_53, X60Qx_381, X60Qx_382);
  return IL64(0);}
ErrorCode_0_sysvq0asl largest_0_Ixnagwn1_fol00sf7x1(ReduceOp_0_opsouyxpu op_62, Walk_0_bufycwoyy1* w_55, Numbers_0_Iupjo531_ariqv3zzs* x_152, Numbers_0_Iupjo531_ariqv3zzs* z_71){
  NI64 X60Qx_383;
  {
    {
      X60Qx_383 = (*(&(*x_152))).count_0;
      returnLabelX60Qh_1297: ;}}
  NI64 X60Qx_384;
  {
    {
      X60Qx_384 = (*(&(*z_71))).count_0;
      returnLabelX60Qh_1300: ;}}
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = checkWalk_0_bufycwoyy1((&(*w_55)), X60Qx_383, X60Qx_384, ((NI64)IL64(9223372036854775807)));
  if  (X60QcanRaise_0) {
    return X60QcanRaise_0;}
  ;
  BinaryOp_0_opsouyxpu X60Qx_385;
  if  (op_62 == IL64(2)) {
    {
      X60Qx_385 = IL64(12);}}
  else {
    {
      X60Qx_385 = IL64(13);}}
  ;
  NI64* X60Qx_386;
  {
    {
      X60Qx_386 = (*(&(*x_152))).first_0;
      returnLabelX60Qh_1303: ;}}
  NI64* X60Qx_387;
  {
    {
      X60Qx_387 = (*z_71).first_0;
      returnLabelX60Qh_1306: ;}}
  rowsLargest_0_Ir72sna1_fol00sf7x1(X60Qx_385, w_55, X60Qx_386, X60Qx_387);
  return IL64(0);}
ErrorCode_0_sysvq0asl largest_0_I44rkof1_fol00sf7x1(ReduceOp_0_opsouyxpu op_64, Walk_0_bufycwoyy1* w_57, Numbers_0_Il34eg8_ariqv3zzs* x_154, Numbers_0_Il34eg8_ariqv3zzs* z_73){
  NI64 X60Qx_388;
  {
    {
      X60Qx_388 = (*(&(*x_154))).count_0;
      returnLabelX60Qh_1309: ;}}
  NI64 X60Qx_389;
  {
    {
      X60Qx_389 = (*(&(*z_73))).count_0;
      returnLabelX60Qh_1312: ;}}
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = checkWalk_0_bufycwoyy1((&(*w_57)), X60Qx_388, X60Qx_389, ((NI64)IL64(9223372036854775807)));
  if  (X60QcanRaise_0) {
    return X60QcanRaise_0;}
  ;
  BinaryOp_0_opsouyxpu X60Qx_390;
  if  (op_64 == IL64(2)) {
    {
      X60Qx_390 = IL64(12);}}
  else {
    {
      X60Qx_390 = IL64(13);}}
  ;
  NU8* X60Qx_391;
  {
    {
      X60Qx_391 = (*(&(*x_154))).first_0;
      returnLabelX60Qh_1315: ;}}
  NU8* X60Qx_392;
  {
    {
      X60Qx_392 = (*z_73).first_0;
      returnLabelX60Qh_1318: ;}}
  rowsLargest_0_Ibf22sd_fol00sf7x1(X60Qx_390, w_57, X60Qx_391, X60Qx_392);
  return IL64(0);}
ErrorCode_0_sysvq0asl largest_0_Iufw28h_fol00sf7x1(ReduceOp_0_opsouyxpu op_66, Walk_0_bufycwoyy1* w_59, Numbers_0_Ipwo682_ariqv3zzs* x_156, Numbers_0_Ipwo682_ariqv3zzs* z_75){
  NI64 X60Qx_393;
  {
    {
      X60Qx_393 = (*(&(*x_156))).count_0;
      returnLabelX60Qh_1321: ;}}
  NI64 X60Qx_394;
  {
    {
      X60Qx_394 = (*(&(*z_75))).count_0;
      returnLabelX60Qh_1324: ;}}
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = checkWalk_0_bufycwoyy1((&(*w_59)), X60Qx_393, X60Qx_394, ((NI64)IL64(9223372036854775807)));
  if  (X60QcanRaise_0) {
    return X60QcanRaise_0;}
  ;
  BinaryOp_0_opsouyxpu X60Qx_395;
  if  (op_66 == IL64(2)) {
    {
      X60Qx_395 = IL64(12);}}
  else {
    {
      X60Qx_395 = IL64(13);}}
  ;
  NU16* X60Qx_396;
  {
    {
      X60Qx_396 = (*(&(*x_156))).first_0;
      returnLabelX60Qh_1327: ;}}
  NU16* X60Qx_397;
  {
    {
      X60Qx_397 = (*z_75).first_0;
      returnLabelX60Qh_1330: ;}}
  rowsLargest_0_Ilhfcc11_fol00sf7x1(X60Qx_395, w_59, X60Qx_396, X60Qx_397);
  return IL64(0);}
ErrorCode_0_sysvq0asl largest_0_Iekyvjy1_fol00sf7x1(ReduceOp_0_opsouyxpu op_68, Walk_0_bufycwoyy1* w_61, Numbers_0_Iyonsx01_ariqv3zzs* x_158, Numbers_0_Iyonsx01_ariqv3zzs* z_77){
  NI64 X60Qx_398;
  {
    {
      X60Qx_398 = (*(&(*x_158))).count_0;
      returnLabelX60Qh_1333: ;}}
  NI64 X60Qx_399;
  {
    {
      X60Qx_399 = (*(&(*z_77))).count_0;
      returnLabelX60Qh_1336: ;}}
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = checkWalk_0_bufycwoyy1((&(*w_61)), X60Qx_398, X60Qx_399, ((NI64)IL64(9223372036854775807)));
  if  (X60QcanRaise_0) {
    return X60QcanRaise_0;}
  ;
  BinaryOp_0_opsouyxpu X60Qx_400;
  if  (op_68 == IL64(2)) {
    {
      X60Qx_400 = IL64(12);}}
  else {
    {
      X60Qx_400 = IL64(13);}}
  ;
  NU32* X60Qx_401;
  {
    {
      X60Qx_401 = (*(&(*x_158))).first_0;
      returnLabelX60Qh_1339: ;}}
  NU32* X60Qx_402;
  {
    {
      X60Qx_402 = (*z_77).first_0;
      returnLabelX60Qh_1342: ;}}
  rowsLargest_0_Ipngtfk_fol00sf7x1(X60Qx_400, w_61, X60Qx_401, X60Qx_402);
  return IL64(0);}
ErrorCode_0_sysvq0asl largest_0_Invbcfh1_fol00sf7x1(ReduceOp_0_opsouyxpu op_70, Walk_0_bufycwoyy1* w_63, Numbers_0_Ikiqn6s1_ariqv3zzs* x_160, Numbers_0_Ikiqn6s1_ariqv3zzs* z_79){
  NI64 X60Qx_403;
  {
    {
      X60Qx_403 = (*(&(*x_160))).count_0;
      returnLabelX60Qh_1345: ;}}
  NI64 X60Qx_404;
  {
    {
      X60Qx_404 = (*(&(*z_79))).count_0;
      returnLabelX60Qh_1348: ;}}
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = checkWalk_0_bufycwoyy1((&(*w_63)), X60Qx_403, X60Qx_404, ((NI64)IL64(9223372036854775807)));
  if  (X60QcanRaise_0) {
    return X60QcanRaise_0;}
  ;
  BinaryOp_0_opsouyxpu X60Qx_405;
  if  (op_70 == IL64(2)) {
    {
      X60Qx_405 = IL64(12);}}
  else {
    {
      X60Qx_405 = IL64(13);}}
  ;
  NU64* X60Qx_406;
  {
    {
      X60Qx_406 = (*(&(*x_160))).first_0;
      returnLabelX60Qh_1351: ;}}
  NU64* X60Qx_407;
  {
    {
      X60Qx_407 = (*z_79).first_0;
      returnLabelX60Qh_1354: ;}}
  rowsLargest_0_Ixwd807_fol00sf7x1(X60Qx_405, w_63, X60Qx_406, X60Qx_407);
  return IL64(0);}
static inline NI64* getQ_11_I07krrj1X60Qbody_0_fol00sf7x1(openArray_0_Ij9i6zj_alg6wab0a xX60Qb_162, NI64 idxX60Qb_1){
  NI64* result_57;
  result_57 = (&xX60Qb_162.a_0[idxX60Qb_1]);
  return result_57;}
NI8 laneLargest_0_Ih7wjin1_fol00sf7x1(BinaryOp_0_opsouyxpu op_72, NI8 first_11, NI8* x_163, NI64 i_132, NI64 n_44){
  NI8 result_58;
  result_58 = first_11;
  NI64 k_93 = IL64(0);
  if  (op_72 == IL64(12)) {
    {
      if  (((NI64)IL64(16)) <= n_44) {
        {
          X60Qt_0_IAarrayAiS8ZS8_fol00sf7x1 lanes_26 = (X60Qt_0_IAarrayAiS8ZS8_fol00sf7x1){
            .a = {
              x_163[i_132], x_163[((NI64)(i_132 + IL64(1)))], x_163[((NI64)(i_132 + IL64(2)))], x_163[((NI64)(i_132 + IL64(3)))], x_163[((NI64)(i_132 + IL64(4)))], x_163[((NI64)(i_132 + IL64(5)))], x_163[((NI64)(i_132 + IL64(6)))], x_163[((NI64)(i_132 + IL64(7)))]}}
          ;
          k_93 = IL64(8);
          if  (((NI64)(k_93 + IL64(8))) <= n_44) {
            while  (NIM_TRUE) {
              {
                NI64 t_11 = IL64(0);
                if  (t_11 < IL64(8)) {
                  while  (NIM_TRUE) {
                    {
                      NI8 X60Qx_412 = plain_3_plaeghy0s(IL64(12), lanes_26.a[((NI)t_11)], x_163[((NI64)(((NI64)(i_132 + k_93)) + t_11))]);
                      lanes_26.a[((NI)t_11)] = X60Qx_412;
                      t_11 = ((NI64)(t_11 + IL64(1)));}
                    if (!(t_11 < IL64(8))) break;}}
                ;
                XC2QXB4Qlx_3: ;
                k_93 = ((NI64)(k_93 + IL64(8)));}
              if (!(((NI64)(k_93 + IL64(8))) <= n_44)) break;}}
          ;
          XC2QXB4Qlx_1: ;
          NI64 t_12 = IL64(0);
          if  (t_12 < IL64(8)) {
            while  (NIM_TRUE) {
              {
                result_58 = plain_3_plaeghy0s(IL64(12), result_58, lanes_26.a[((NI)t_12)]);
                t_12 = ((NI64)(t_12 + IL64(1)));}
              if (!(t_12 < IL64(8))) break;}}
          ;
          XC2QXB4Qlx_5: ;}}
      ;
      if  (k_93 < n_44) {
        while  (NIM_TRUE) {
          {
            result_58 = plain_3_plaeghy0s(IL64(12), result_58, x_163[((NI64)(i_132 + k_93))]);
            k_93 = ((NI64)(k_93 + IL64(1)));}
          if (!(k_93 < n_44)) break;}}
      ;
      XC2QXB4Qlx_7: ;}}
  else {
    {
      if  (((NI64)IL64(16)) <= n_44) {
        {
          X60Qt_0_IAarrayAiS8ZS8_fol00sf7x1 lanes_27 = (X60Qt_0_IAarrayAiS8ZS8_fol00sf7x1){
            .a = {
              x_163[i_132], x_163[((NI64)(i_132 + IL64(1)))], x_163[((NI64)(i_132 + IL64(2)))], x_163[((NI64)(i_132 + IL64(3)))], x_163[((NI64)(i_132 + IL64(4)))], x_163[((NI64)(i_132 + IL64(5)))], x_163[((NI64)(i_132 + IL64(6)))], x_163[((NI64)(i_132 + IL64(7)))]}}
          ;
          k_93 = IL64(8);
          if  (((NI64)(k_93 + IL64(8))) <= n_44) {
            while  (NIM_TRUE) {
              {
                NI64 t_13 = IL64(0);
                if  (t_13 < IL64(8)) {
                  while  (NIM_TRUE) {
                    {
                      NI8 X60Qx_413 = plain_3_plaeghy0s(IL64(13), lanes_27.a[((NI)t_13)], x_163[((NI64)(((NI64)(i_132 + k_93)) + t_13))]);
                      lanes_27.a[((NI)t_13)] = X60Qx_413;
                      t_13 = ((NI64)(t_13 + IL64(1)));}
                    if (!(t_13 < IL64(8))) break;}}
                ;
                XC2QXB4Qlx_11: ;
                k_93 = ((NI64)(k_93 + IL64(8)));}
              if (!(((NI64)(k_93 + IL64(8))) <= n_44)) break;}}
          ;
          XC2QXB4Qlx_9: ;
          NI64 t_14 = IL64(0);
          if  (t_14 < IL64(8)) {
            while  (NIM_TRUE) {
              {
                result_58 = plain_3_plaeghy0s(IL64(13), result_58, lanes_27.a[((NI)t_14)]);
                t_14 = ((NI64)(t_14 + IL64(1)));}
              if (!(t_14 < IL64(8))) break;}}
          ;
          XC2QXB4Qlx_13: ;}}
      ;
      if  (k_93 < n_44) {
        while  (NIM_TRUE) {
          {
            result_58 = plain_3_plaeghy0s(IL64(13), result_58, x_163[((NI64)(i_132 + k_93))]);
            k_93 = ((NI64)(k_93 + IL64(1)));}
          if (!(k_93 < n_44)) break;}}
      ;
      XC2QXB4Qlx_15: ;}}
  ;
  return result_58;}
NI16 laneLargest_0_Ixi3z2n1_fol00sf7x1(BinaryOp_0_opsouyxpu op_73, NI16 first_12, NI16* x_164, NI64 i_133, NI64 n_45){
  NI16 result_59;
  result_59 = first_12;
  NI64 k_94 = IL64(0);
  if  (op_73 == IL64(12)) {
    {
      if  (((NI64)IL64(16)) <= n_45) {
        {
          X60Qt_0_IAarrayAiS16ZS8_fol00sf7x1 lanes_29 = (X60Qt_0_IAarrayAiS16ZS8_fol00sf7x1){
            .a = {
              x_164[i_133], x_164[((NI64)(i_133 + IL64(1)))], x_164[((NI64)(i_133 + IL64(2)))], x_164[((NI64)(i_133 + IL64(3)))], x_164[((NI64)(i_133 + IL64(4)))], x_164[((NI64)(i_133 + IL64(5)))], x_164[((NI64)(i_133 + IL64(6)))], x_164[((NI64)(i_133 + IL64(7)))]}}
          ;
          k_94 = IL64(8);
          if  (((NI64)(k_94 + IL64(8))) <= n_45) {
            while  (NIM_TRUE) {
              {
                NI64 t_17 = IL64(0);
                if  (t_17 < IL64(8)) {
                  while  (NIM_TRUE) {
                    {
                      NI16 X60Qx_414 = plain_4_plaeghy0s(IL64(12), lanes_29.a[((NI)t_17)], x_164[((NI64)(((NI64)(i_133 + k_94)) + t_17))]);
                      lanes_29.a[((NI)t_17)] = X60Qx_414;
                      t_17 = ((NI64)(t_17 + IL64(1)));}
                    if (!(t_17 < IL64(8))) break;}}
                ;
                XC2QXB4Qlx_3: ;
                k_94 = ((NI64)(k_94 + IL64(8)));}
              if (!(((NI64)(k_94 + IL64(8))) <= n_45)) break;}}
          ;
          XC2QXB4Qlx_1: ;
          NI64 t_18 = IL64(0);
          if  (t_18 < IL64(8)) {
            while  (NIM_TRUE) {
              {
                result_59 = plain_4_plaeghy0s(IL64(12), result_59, lanes_29.a[((NI)t_18)]);
                t_18 = ((NI64)(t_18 + IL64(1)));}
              if (!(t_18 < IL64(8))) break;}}
          ;
          XC2QXB4Qlx_5: ;}}
      ;
      if  (k_94 < n_45) {
        while  (NIM_TRUE) {
          {
            result_59 = plain_4_plaeghy0s(IL64(12), result_59, x_164[((NI64)(i_133 + k_94))]);
            k_94 = ((NI64)(k_94 + IL64(1)));}
          if (!(k_94 < n_45)) break;}}
      ;
      XC2QXB4Qlx_7: ;}}
  else {
    {
      if  (((NI64)IL64(16)) <= n_45) {
        {
          X60Qt_0_IAarrayAiS16ZS8_fol00sf7x1 lanes_30 = (X60Qt_0_IAarrayAiS16ZS8_fol00sf7x1){
            .a = {
              x_164[i_133], x_164[((NI64)(i_133 + IL64(1)))], x_164[((NI64)(i_133 + IL64(2)))], x_164[((NI64)(i_133 + IL64(3)))], x_164[((NI64)(i_133 + IL64(4)))], x_164[((NI64)(i_133 + IL64(5)))], x_164[((NI64)(i_133 + IL64(6)))], x_164[((NI64)(i_133 + IL64(7)))]}}
          ;
          k_94 = IL64(8);
          if  (((NI64)(k_94 + IL64(8))) <= n_45) {
            while  (NIM_TRUE) {
              {
                NI64 t_19 = IL64(0);
                if  (t_19 < IL64(8)) {
                  while  (NIM_TRUE) {
                    {
                      NI16 X60Qx_415 = plain_4_plaeghy0s(IL64(13), lanes_30.a[((NI)t_19)], x_164[((NI64)(((NI64)(i_133 + k_94)) + t_19))]);
                      lanes_30.a[((NI)t_19)] = X60Qx_415;
                      t_19 = ((NI64)(t_19 + IL64(1)));}
                    if (!(t_19 < IL64(8))) break;}}
                ;
                XC2QXB4Qlx_11: ;
                k_94 = ((NI64)(k_94 + IL64(8)));}
              if (!(((NI64)(k_94 + IL64(8))) <= n_45)) break;}}
          ;
          XC2QXB4Qlx_9: ;
          NI64 t_20 = IL64(0);
          if  (t_20 < IL64(8)) {
            while  (NIM_TRUE) {
              {
                result_59 = plain_4_plaeghy0s(IL64(13), result_59, lanes_30.a[((NI)t_20)]);
                t_20 = ((NI64)(t_20 + IL64(1)));}
              if (!(t_20 < IL64(8))) break;}}
          ;
          XC2QXB4Qlx_13: ;}}
      ;
      if  (k_94 < n_45) {
        while  (NIM_TRUE) {
          {
            result_59 = plain_4_plaeghy0s(IL64(13), result_59, x_164[((NI64)(i_133 + k_94))]);
            k_94 = ((NI64)(k_94 + IL64(1)));}
          if (!(k_94 < n_45)) break;}}
      ;
      XC2QXB4Qlx_15: ;}}
  ;
  return result_59;}
NI32 laneLargest_0_Izgdnj9_fol00sf7x1(BinaryOp_0_opsouyxpu op_74, NI32 first_13, NI32* x_165, NI64 i_134, NI64 n_46){
  NI32 result_60;
  result_60 = first_13;
  NI64 k_95 = IL64(0);
  if  (op_74 == IL64(12)) {
    {
      if  (((NI64)IL64(16)) <= n_46) {
        {
          X60Qt_0_IAarrayAiS32ZS8_fol00sf7x1 lanes_32 = (X60Qt_0_IAarrayAiS32ZS8_fol00sf7x1){
            .a = {
              x_165[i_134], x_165[((NI64)(i_134 + IL64(1)))], x_165[((NI64)(i_134 + IL64(2)))], x_165[((NI64)(i_134 + IL64(3)))], x_165[((NI64)(i_134 + IL64(4)))], x_165[((NI64)(i_134 + IL64(5)))], x_165[((NI64)(i_134 + IL64(6)))], x_165[((NI64)(i_134 + IL64(7)))]}}
          ;
          k_95 = IL64(8);
          if  (((NI64)(k_95 + IL64(8))) <= n_46) {
            while  (NIM_TRUE) {
              {
                NI64 t_23 = IL64(0);
                if  (t_23 < IL64(8)) {
                  while  (NIM_TRUE) {
                    {
                      NI32 X60Qx_416 = plain_5_plaeghy0s(IL64(12), lanes_32.a[((NI)t_23)], x_165[((NI64)(((NI64)(i_134 + k_95)) + t_23))]);
                      lanes_32.a[((NI)t_23)] = X60Qx_416;
                      t_23 = ((NI64)(t_23 + IL64(1)));}
                    if (!(t_23 < IL64(8))) break;}}
                ;
                XC2QXB4Qlx_3: ;
                k_95 = ((NI64)(k_95 + IL64(8)));}
              if (!(((NI64)(k_95 + IL64(8))) <= n_46)) break;}}
          ;
          XC2QXB4Qlx_1: ;
          NI64 t_24 = IL64(0);
          if  (t_24 < IL64(8)) {
            while  (NIM_TRUE) {
              {
                result_60 = plain_5_plaeghy0s(IL64(12), result_60, lanes_32.a[((NI)t_24)]);
                t_24 = ((NI64)(t_24 + IL64(1)));}
              if (!(t_24 < IL64(8))) break;}}
          ;
          XC2QXB4Qlx_5: ;}}
      ;
      if  (k_95 < n_46) {
        while  (NIM_TRUE) {
          {
            result_60 = plain_5_plaeghy0s(IL64(12), result_60, x_165[((NI64)(i_134 + k_95))]);
            k_95 = ((NI64)(k_95 + IL64(1)));}
          if (!(k_95 < n_46)) break;}}
      ;
      XC2QXB4Qlx_7: ;}}
  else {
    {
      if  (((NI64)IL64(16)) <= n_46) {
        {
          X60Qt_0_IAarrayAiS32ZS8_fol00sf7x1 lanes_33 = (X60Qt_0_IAarrayAiS32ZS8_fol00sf7x1){
            .a = {
              x_165[i_134], x_165[((NI64)(i_134 + IL64(1)))], x_165[((NI64)(i_134 + IL64(2)))], x_165[((NI64)(i_134 + IL64(3)))], x_165[((NI64)(i_134 + IL64(4)))], x_165[((NI64)(i_134 + IL64(5)))], x_165[((NI64)(i_134 + IL64(6)))], x_165[((NI64)(i_134 + IL64(7)))]}}
          ;
          k_95 = IL64(8);
          if  (((NI64)(k_95 + IL64(8))) <= n_46) {
            while  (NIM_TRUE) {
              {
                NI64 t_25 = IL64(0);
                if  (t_25 < IL64(8)) {
                  while  (NIM_TRUE) {
                    {
                      NI32 X60Qx_417 = plain_5_plaeghy0s(IL64(13), lanes_33.a[((NI)t_25)], x_165[((NI64)(((NI64)(i_134 + k_95)) + t_25))]);
                      lanes_33.a[((NI)t_25)] = X60Qx_417;
                      t_25 = ((NI64)(t_25 + IL64(1)));}
                    if (!(t_25 < IL64(8))) break;}}
                ;
                XC2QXB4Qlx_11: ;
                k_95 = ((NI64)(k_95 + IL64(8)));}
              if (!(((NI64)(k_95 + IL64(8))) <= n_46)) break;}}
          ;
          XC2QXB4Qlx_9: ;
          NI64 t_26 = IL64(0);
          if  (t_26 < IL64(8)) {
            while  (NIM_TRUE) {
              {
                result_60 = plain_5_plaeghy0s(IL64(13), result_60, lanes_33.a[((NI)t_26)]);
                t_26 = ((NI64)(t_26 + IL64(1)));}
              if (!(t_26 < IL64(8))) break;}}
          ;
          XC2QXB4Qlx_13: ;}}
      ;
      if  (k_95 < n_46) {
        while  (NIM_TRUE) {
          {
            result_60 = plain_5_plaeghy0s(IL64(13), result_60, x_165[((NI64)(i_134 + k_95))]);
            k_95 = ((NI64)(k_95 + IL64(1)));}
          if (!(k_95 < n_46)) break;}}
      ;
      XC2QXB4Qlx_15: ;}}
  ;
  return result_60;}
NI64 laneLargest_0_I4izvzj_fol00sf7x1(BinaryOp_0_opsouyxpu op_75, NI64 first_14, NI64* x_166, NI64 i_135, NI64 n_47){
  NI64 result_61;
  result_61 = first_14;
  NI64 k_96 = IL64(0);
  if  (op_75 == IL64(12)) {
    {
      if  (((NI64)IL64(16)) <= n_47) {
        {
          X60Qt_0_IAarrayAiS64ZS8_fol00sf7x1 lanes_35 = (X60Qt_0_IAarrayAiS64ZS8_fol00sf7x1){
            .a = {
              x_166[i_135], x_166[((NI64)(i_135 + IL64(1)))], x_166[((NI64)(i_135 + IL64(2)))], x_166[((NI64)(i_135 + IL64(3)))], x_166[((NI64)(i_135 + IL64(4)))], x_166[((NI64)(i_135 + IL64(5)))], x_166[((NI64)(i_135 + IL64(6)))], x_166[((NI64)(i_135 + IL64(7)))]}}
          ;
          k_96 = IL64(8);
          if  (((NI64)(k_96 + IL64(8))) <= n_47) {
            while  (NIM_TRUE) {
              {
                NI64 t_29 = IL64(0);
                if  (t_29 < IL64(8)) {
                  while  (NIM_TRUE) {
                    {
                      NI64 X60Qx_418 = plain_6_plaeghy0s(IL64(12), lanes_35.a[((NI)t_29)], x_166[((NI64)(((NI64)(i_135 + k_96)) + t_29))]);
                      lanes_35.a[((NI)t_29)] = X60Qx_418;
                      t_29 = ((NI64)(t_29 + IL64(1)));}
                    if (!(t_29 < IL64(8))) break;}}
                ;
                XC2QXB4Qlx_3: ;
                k_96 = ((NI64)(k_96 + IL64(8)));}
              if (!(((NI64)(k_96 + IL64(8))) <= n_47)) break;}}
          ;
          XC2QXB4Qlx_1: ;
          NI64 t_30 = IL64(0);
          if  (t_30 < IL64(8)) {
            while  (NIM_TRUE) {
              {
                result_61 = plain_6_plaeghy0s(IL64(12), result_61, lanes_35.a[((NI)t_30)]);
                t_30 = ((NI64)(t_30 + IL64(1)));}
              if (!(t_30 < IL64(8))) break;}}
          ;
          XC2QXB4Qlx_5: ;}}
      ;
      if  (k_96 < n_47) {
        while  (NIM_TRUE) {
          {
            result_61 = plain_6_plaeghy0s(IL64(12), result_61, x_166[((NI64)(i_135 + k_96))]);
            k_96 = ((NI64)(k_96 + IL64(1)));}
          if (!(k_96 < n_47)) break;}}
      ;
      XC2QXB4Qlx_7: ;}}
  else {
    {
      if  (((NI64)IL64(16)) <= n_47) {
        {
          X60Qt_0_IAarrayAiS64ZS8_fol00sf7x1 lanes_36 = (X60Qt_0_IAarrayAiS64ZS8_fol00sf7x1){
            .a = {
              x_166[i_135], x_166[((NI64)(i_135 + IL64(1)))], x_166[((NI64)(i_135 + IL64(2)))], x_166[((NI64)(i_135 + IL64(3)))], x_166[((NI64)(i_135 + IL64(4)))], x_166[((NI64)(i_135 + IL64(5)))], x_166[((NI64)(i_135 + IL64(6)))], x_166[((NI64)(i_135 + IL64(7)))]}}
          ;
          k_96 = IL64(8);
          if  (((NI64)(k_96 + IL64(8))) <= n_47) {
            while  (NIM_TRUE) {
              {
                NI64 t_31 = IL64(0);
                if  (t_31 < IL64(8)) {
                  while  (NIM_TRUE) {
                    {
                      NI64 X60Qx_419 = plain_6_plaeghy0s(IL64(13), lanes_36.a[((NI)t_31)], x_166[((NI64)(((NI64)(i_135 + k_96)) + t_31))]);
                      lanes_36.a[((NI)t_31)] = X60Qx_419;
                      t_31 = ((NI64)(t_31 + IL64(1)));}
                    if (!(t_31 < IL64(8))) break;}}
                ;
                XC2QXB4Qlx_11: ;
                k_96 = ((NI64)(k_96 + IL64(8)));}
              if (!(((NI64)(k_96 + IL64(8))) <= n_47)) break;}}
          ;
          XC2QXB4Qlx_9: ;
          NI64 t_32 = IL64(0);
          if  (t_32 < IL64(8)) {
            while  (NIM_TRUE) {
              {
                result_61 = plain_6_plaeghy0s(IL64(13), result_61, lanes_36.a[((NI)t_32)]);
                t_32 = ((NI64)(t_32 + IL64(1)));}
              if (!(t_32 < IL64(8))) break;}}
          ;
          XC2QXB4Qlx_13: ;}}
      ;
      if  (k_96 < n_47) {
        while  (NIM_TRUE) {
          {
            result_61 = plain_6_plaeghy0s(IL64(13), result_61, x_166[((NI64)(i_135 + k_96))]);
            k_96 = ((NI64)(k_96 + IL64(1)));}
          if (!(k_96 < n_47)) break;}}
      ;
      XC2QXB4Qlx_15: ;}}
  ;
  return result_61;}
NU8 laneLargest_0_Iphrvzo1_fol00sf7x1(BinaryOp_0_opsouyxpu op_76, NU8 first_15, NU8* x_167, NI64 i_136, NI64 n_48){
  NU8 result_62;
  result_62 = first_15;
  NI64 k_97 = IL64(0);
  if  (op_76 == IL64(12)) {
    {
      if  (((NI64)IL64(16)) <= n_48) {
        {
          X60Qt_0_IAarrayAuS8ZS8_fol00sf7x1 lanes_38 = (X60Qt_0_IAarrayAuS8ZS8_fol00sf7x1){
            .a = {
              x_167[i_136], x_167[((NI64)(i_136 + IL64(1)))], x_167[((NI64)(i_136 + IL64(2)))], x_167[((NI64)(i_136 + IL64(3)))], x_167[((NI64)(i_136 + IL64(4)))], x_167[((NI64)(i_136 + IL64(5)))], x_167[((NI64)(i_136 + IL64(6)))], x_167[((NI64)(i_136 + IL64(7)))]}}
          ;
          k_97 = IL64(8);
          if  (((NI64)(k_97 + IL64(8))) <= n_48) {
            while  (NIM_TRUE) {
              {
                NI64 t_35 = IL64(0);
                if  (t_35 < IL64(8)) {
                  while  (NIM_TRUE) {
                    {
                      NU8 X60Qx_420 = plain_7_plaeghy0s(IL64(12), lanes_38.a[((NI)t_35)], x_167[((NI64)(((NI64)(i_136 + k_97)) + t_35))]);
                      lanes_38.a[((NI)t_35)] = X60Qx_420;
                      t_35 = ((NI64)(t_35 + IL64(1)));}
                    if (!(t_35 < IL64(8))) break;}}
                ;
                XC2QXB4Qlx_3: ;
                k_97 = ((NI64)(k_97 + IL64(8)));}
              if (!(((NI64)(k_97 + IL64(8))) <= n_48)) break;}}
          ;
          XC2QXB4Qlx_1: ;
          NI64 t_36 = IL64(0);
          if  (t_36 < IL64(8)) {
            while  (NIM_TRUE) {
              {
                result_62 = plain_7_plaeghy0s(IL64(12), result_62, lanes_38.a[((NI)t_36)]);
                t_36 = ((NI64)(t_36 + IL64(1)));}
              if (!(t_36 < IL64(8))) break;}}
          ;
          XC2QXB4Qlx_5: ;}}
      ;
      if  (k_97 < n_48) {
        while  (NIM_TRUE) {
          {
            result_62 = plain_7_plaeghy0s(IL64(12), result_62, x_167[((NI64)(i_136 + k_97))]);
            k_97 = ((NI64)(k_97 + IL64(1)));}
          if (!(k_97 < n_48)) break;}}
      ;
      XC2QXB4Qlx_7: ;}}
  else {
    {
      if  (((NI64)IL64(16)) <= n_48) {
        {
          X60Qt_0_IAarrayAuS8ZS8_fol00sf7x1 lanes_39 = (X60Qt_0_IAarrayAuS8ZS8_fol00sf7x1){
            .a = {
              x_167[i_136], x_167[((NI64)(i_136 + IL64(1)))], x_167[((NI64)(i_136 + IL64(2)))], x_167[((NI64)(i_136 + IL64(3)))], x_167[((NI64)(i_136 + IL64(4)))], x_167[((NI64)(i_136 + IL64(5)))], x_167[((NI64)(i_136 + IL64(6)))], x_167[((NI64)(i_136 + IL64(7)))]}}
          ;
          k_97 = IL64(8);
          if  (((NI64)(k_97 + IL64(8))) <= n_48) {
            while  (NIM_TRUE) {
              {
                NI64 t_37 = IL64(0);
                if  (t_37 < IL64(8)) {
                  while  (NIM_TRUE) {
                    {
                      NU8 X60Qx_421 = plain_7_plaeghy0s(IL64(13), lanes_39.a[((NI)t_37)], x_167[((NI64)(((NI64)(i_136 + k_97)) + t_37))]);
                      lanes_39.a[((NI)t_37)] = X60Qx_421;
                      t_37 = ((NI64)(t_37 + IL64(1)));}
                    if (!(t_37 < IL64(8))) break;}}
                ;
                XC2QXB4Qlx_11: ;
                k_97 = ((NI64)(k_97 + IL64(8)));}
              if (!(((NI64)(k_97 + IL64(8))) <= n_48)) break;}}
          ;
          XC2QXB4Qlx_9: ;
          NI64 t_38 = IL64(0);
          if  (t_38 < IL64(8)) {
            while  (NIM_TRUE) {
              {
                result_62 = plain_7_plaeghy0s(IL64(13), result_62, lanes_39.a[((NI)t_38)]);
                t_38 = ((NI64)(t_38 + IL64(1)));}
              if (!(t_38 < IL64(8))) break;}}
          ;
          XC2QXB4Qlx_13: ;}}
      ;
      if  (k_97 < n_48) {
        while  (NIM_TRUE) {
          {
            result_62 = plain_7_plaeghy0s(IL64(13), result_62, x_167[((NI64)(i_136 + k_97))]);
            k_97 = ((NI64)(k_97 + IL64(1)));}
          if (!(k_97 < n_48)) break;}}
      ;
      XC2QXB4Qlx_15: ;}}
  ;
  return result_62;}
NU16 laneLargest_0_Ia70hq3_fol00sf7x1(BinaryOp_0_opsouyxpu op_77, NU16 first_16, NU16* x_168, NI64 i_137, NI64 n_49){
  NU16 result_63;
  result_63 = first_16;
  NI64 k_98 = IL64(0);
  if  (op_77 == IL64(12)) {
    {
      if  (((NI64)IL64(16)) <= n_49) {
        {
          X60Qt_0_IAarrayAuS16ZS8_fol00sf7x1 lanes_41 = (X60Qt_0_IAarrayAuS16ZS8_fol00sf7x1){
            .a = {
              x_168[i_137], x_168[((NI64)(i_137 + IL64(1)))], x_168[((NI64)(i_137 + IL64(2)))], x_168[((NI64)(i_137 + IL64(3)))], x_168[((NI64)(i_137 + IL64(4)))], x_168[((NI64)(i_137 + IL64(5)))], x_168[((NI64)(i_137 + IL64(6)))], x_168[((NI64)(i_137 + IL64(7)))]}}
          ;
          k_98 = IL64(8);
          if  (((NI64)(k_98 + IL64(8))) <= n_49) {
            while  (NIM_TRUE) {
              {
                NI64 t_41 = IL64(0);
                if  (t_41 < IL64(8)) {
                  while  (NIM_TRUE) {
                    {
                      NU16 X60Qx_422 = plain_8_plaeghy0s(IL64(12), lanes_41.a[((NI)t_41)], x_168[((NI64)(((NI64)(i_137 + k_98)) + t_41))]);
                      lanes_41.a[((NI)t_41)] = X60Qx_422;
                      t_41 = ((NI64)(t_41 + IL64(1)));}
                    if (!(t_41 < IL64(8))) break;}}
                ;
                XC2QXB4Qlx_3: ;
                k_98 = ((NI64)(k_98 + IL64(8)));}
              if (!(((NI64)(k_98 + IL64(8))) <= n_49)) break;}}
          ;
          XC2QXB4Qlx_1: ;
          NI64 t_42 = IL64(0);
          if  (t_42 < IL64(8)) {
            while  (NIM_TRUE) {
              {
                result_63 = plain_8_plaeghy0s(IL64(12), result_63, lanes_41.a[((NI)t_42)]);
                t_42 = ((NI64)(t_42 + IL64(1)));}
              if (!(t_42 < IL64(8))) break;}}
          ;
          XC2QXB4Qlx_5: ;}}
      ;
      if  (k_98 < n_49) {
        while  (NIM_TRUE) {
          {
            result_63 = plain_8_plaeghy0s(IL64(12), result_63, x_168[((NI64)(i_137 + k_98))]);
            k_98 = ((NI64)(k_98 + IL64(1)));}
          if (!(k_98 < n_49)) break;}}
      ;
      XC2QXB4Qlx_7: ;}}
  else {
    {
      if  (((NI64)IL64(16)) <= n_49) {
        {
          X60Qt_0_IAarrayAuS16ZS8_fol00sf7x1 lanes_42 = (X60Qt_0_IAarrayAuS16ZS8_fol00sf7x1){
            .a = {
              x_168[i_137], x_168[((NI64)(i_137 + IL64(1)))], x_168[((NI64)(i_137 + IL64(2)))], x_168[((NI64)(i_137 + IL64(3)))], x_168[((NI64)(i_137 + IL64(4)))], x_168[((NI64)(i_137 + IL64(5)))], x_168[((NI64)(i_137 + IL64(6)))], x_168[((NI64)(i_137 + IL64(7)))]}}
          ;
          k_98 = IL64(8);
          if  (((NI64)(k_98 + IL64(8))) <= n_49) {
            while  (NIM_TRUE) {
              {
                NI64 t_43 = IL64(0);
                if  (t_43 < IL64(8)) {
                  while  (NIM_TRUE) {
                    {
                      NU16 X60Qx_423 = plain_8_plaeghy0s(IL64(13), lanes_42.a[((NI)t_43)], x_168[((NI64)(((NI64)(i_137 + k_98)) + t_43))]);
                      lanes_42.a[((NI)t_43)] = X60Qx_423;
                      t_43 = ((NI64)(t_43 + IL64(1)));}
                    if (!(t_43 < IL64(8))) break;}}
                ;
                XC2QXB4Qlx_11: ;
                k_98 = ((NI64)(k_98 + IL64(8)));}
              if (!(((NI64)(k_98 + IL64(8))) <= n_49)) break;}}
          ;
          XC2QXB4Qlx_9: ;
          NI64 t_44 = IL64(0);
          if  (t_44 < IL64(8)) {
            while  (NIM_TRUE) {
              {
                result_63 = plain_8_plaeghy0s(IL64(13), result_63, lanes_42.a[((NI)t_44)]);
                t_44 = ((NI64)(t_44 + IL64(1)));}
              if (!(t_44 < IL64(8))) break;}}
          ;
          XC2QXB4Qlx_13: ;}}
      ;
      if  (k_98 < n_49) {
        while  (NIM_TRUE) {
          {
            result_63 = plain_8_plaeghy0s(IL64(13), result_63, x_168[((NI64)(i_137 + k_98))]);
            k_98 = ((NI64)(k_98 + IL64(1)));}
          if (!(k_98 < n_49)) break;}}
      ;
      XC2QXB4Qlx_15: ;}}
  ;
  return result_63;}
NU32 laneLargest_0_Ilr7t691_fol00sf7x1(BinaryOp_0_opsouyxpu op_78, NU32 first_17, NU32* x_169, NI64 i_138, NI64 n_50){
  NU32 result_64;
  result_64 = first_17;
  NI64 k_99 = IL64(0);
  if  (op_78 == IL64(12)) {
    {
      if  (((NI64)IL64(16)) <= n_50) {
        {
          X60Qt_0_IAarrayAuS32ZS8_fol00sf7x1 lanes_44 = (X60Qt_0_IAarrayAuS32ZS8_fol00sf7x1){
            .a = {
              x_169[i_138], x_169[((NI64)(i_138 + IL64(1)))], x_169[((NI64)(i_138 + IL64(2)))], x_169[((NI64)(i_138 + IL64(3)))], x_169[((NI64)(i_138 + IL64(4)))], x_169[((NI64)(i_138 + IL64(5)))], x_169[((NI64)(i_138 + IL64(6)))], x_169[((NI64)(i_138 + IL64(7)))]}}
          ;
          k_99 = IL64(8);
          if  (((NI64)(k_99 + IL64(8))) <= n_50) {
            while  (NIM_TRUE) {
              {
                NI64 t_47 = IL64(0);
                if  (t_47 < IL64(8)) {
                  while  (NIM_TRUE) {
                    {
                      NU32 X60Qx_424 = plain_9_plaeghy0s(IL64(12), lanes_44.a[((NI)t_47)], x_169[((NI64)(((NI64)(i_138 + k_99)) + t_47))]);
                      lanes_44.a[((NI)t_47)] = X60Qx_424;
                      t_47 = ((NI64)(t_47 + IL64(1)));}
                    if (!(t_47 < IL64(8))) break;}}
                ;
                XC2QXB4Qlx_3: ;
                k_99 = ((NI64)(k_99 + IL64(8)));}
              if (!(((NI64)(k_99 + IL64(8))) <= n_50)) break;}}
          ;
          XC2QXB4Qlx_1: ;
          NI64 t_48 = IL64(0);
          if  (t_48 < IL64(8)) {
            while  (NIM_TRUE) {
              {
                result_64 = plain_9_plaeghy0s(IL64(12), result_64, lanes_44.a[((NI)t_48)]);
                t_48 = ((NI64)(t_48 + IL64(1)));}
              if (!(t_48 < IL64(8))) break;}}
          ;
          XC2QXB4Qlx_5: ;}}
      ;
      if  (k_99 < n_50) {
        while  (NIM_TRUE) {
          {
            result_64 = plain_9_plaeghy0s(IL64(12), result_64, x_169[((NI64)(i_138 + k_99))]);
            k_99 = ((NI64)(k_99 + IL64(1)));}
          if (!(k_99 < n_50)) break;}}
      ;
      XC2QXB4Qlx_7: ;}}
  else {
    {
      if  (((NI64)IL64(16)) <= n_50) {
        {
          X60Qt_0_IAarrayAuS32ZS8_fol00sf7x1 lanes_45 = (X60Qt_0_IAarrayAuS32ZS8_fol00sf7x1){
            .a = {
              x_169[i_138], x_169[((NI64)(i_138 + IL64(1)))], x_169[((NI64)(i_138 + IL64(2)))], x_169[((NI64)(i_138 + IL64(3)))], x_169[((NI64)(i_138 + IL64(4)))], x_169[((NI64)(i_138 + IL64(5)))], x_169[((NI64)(i_138 + IL64(6)))], x_169[((NI64)(i_138 + IL64(7)))]}}
          ;
          k_99 = IL64(8);
          if  (((NI64)(k_99 + IL64(8))) <= n_50) {
            while  (NIM_TRUE) {
              {
                NI64 t_49 = IL64(0);
                if  (t_49 < IL64(8)) {
                  while  (NIM_TRUE) {
                    {
                      NU32 X60Qx_425 = plain_9_plaeghy0s(IL64(13), lanes_45.a[((NI)t_49)], x_169[((NI64)(((NI64)(i_138 + k_99)) + t_49))]);
                      lanes_45.a[((NI)t_49)] = X60Qx_425;
                      t_49 = ((NI64)(t_49 + IL64(1)));}
                    if (!(t_49 < IL64(8))) break;}}
                ;
                XC2QXB4Qlx_11: ;
                k_99 = ((NI64)(k_99 + IL64(8)));}
              if (!(((NI64)(k_99 + IL64(8))) <= n_50)) break;}}
          ;
          XC2QXB4Qlx_9: ;
          NI64 t_50 = IL64(0);
          if  (t_50 < IL64(8)) {
            while  (NIM_TRUE) {
              {
                result_64 = plain_9_plaeghy0s(IL64(13), result_64, lanes_45.a[((NI)t_50)]);
                t_50 = ((NI64)(t_50 + IL64(1)));}
              if (!(t_50 < IL64(8))) break;}}
          ;
          XC2QXB4Qlx_13: ;}}
      ;
      if  (k_99 < n_50) {
        while  (NIM_TRUE) {
          {
            result_64 = plain_9_plaeghy0s(IL64(13), result_64, x_169[((NI64)(i_138 + k_99))]);
            k_99 = ((NI64)(k_99 + IL64(1)));}
          if (!(k_99 < n_50)) break;}}
      ;
      XC2QXB4Qlx_15: ;}}
  ;
  return result_64;}
NU64 laneLargest_0_Igr7rlr1_fol00sf7x1(BinaryOp_0_opsouyxpu op_79, NU64 first_18, NU64* x_170, NI64 i_139, NI64 n_51){
  NU64 result_65;
  result_65 = first_18;
  NI64 k_100 = IL64(0);
  if  (op_79 == IL64(12)) {
    {
      if  (((NI64)IL64(16)) <= n_51) {
        {
          X60Qt_0_IAarrayAuS64ZS8_fol00sf7x1 lanes_47 = (X60Qt_0_IAarrayAuS64ZS8_fol00sf7x1){
            .a = {
              x_170[i_139], x_170[((NI64)(i_139 + IL64(1)))], x_170[((NI64)(i_139 + IL64(2)))], x_170[((NI64)(i_139 + IL64(3)))], x_170[((NI64)(i_139 + IL64(4)))], x_170[((NI64)(i_139 + IL64(5)))], x_170[((NI64)(i_139 + IL64(6)))], x_170[((NI64)(i_139 + IL64(7)))]}}
          ;
          k_100 = IL64(8);
          if  (((NI64)(k_100 + IL64(8))) <= n_51) {
            while  (NIM_TRUE) {
              {
                NI64 t_53 = IL64(0);
                if  (t_53 < IL64(8)) {
                  while  (NIM_TRUE) {
                    {
                      NU64 X60Qx_426 = plain_10_plaeghy0s(IL64(12), lanes_47.a[((NI)t_53)], x_170[((NI64)(((NI64)(i_139 + k_100)) + t_53))]);
                      lanes_47.a[((NI)t_53)] = X60Qx_426;
                      t_53 = ((NI64)(t_53 + IL64(1)));}
                    if (!(t_53 < IL64(8))) break;}}
                ;
                XC2QXB4Qlx_3: ;
                k_100 = ((NI64)(k_100 + IL64(8)));}
              if (!(((NI64)(k_100 + IL64(8))) <= n_51)) break;}}
          ;
          XC2QXB4Qlx_1: ;
          NI64 t_54 = IL64(0);
          if  (t_54 < IL64(8)) {
            while  (NIM_TRUE) {
              {
                result_65 = plain_10_plaeghy0s(IL64(12), result_65, lanes_47.a[((NI)t_54)]);
                t_54 = ((NI64)(t_54 + IL64(1)));}
              if (!(t_54 < IL64(8))) break;}}
          ;
          XC2QXB4Qlx_5: ;}}
      ;
      if  (k_100 < n_51) {
        while  (NIM_TRUE) {
          {
            result_65 = plain_10_plaeghy0s(IL64(12), result_65, x_170[((NI64)(i_139 + k_100))]);
            k_100 = ((NI64)(k_100 + IL64(1)));}
          if (!(k_100 < n_51)) break;}}
      ;
      XC2QXB4Qlx_7: ;}}
  else {
    {
      if  (((NI64)IL64(16)) <= n_51) {
        {
          X60Qt_0_IAarrayAuS64ZS8_fol00sf7x1 lanes_48 = (X60Qt_0_IAarrayAuS64ZS8_fol00sf7x1){
            .a = {
              x_170[i_139], x_170[((NI64)(i_139 + IL64(1)))], x_170[((NI64)(i_139 + IL64(2)))], x_170[((NI64)(i_139 + IL64(3)))], x_170[((NI64)(i_139 + IL64(4)))], x_170[((NI64)(i_139 + IL64(5)))], x_170[((NI64)(i_139 + IL64(6)))], x_170[((NI64)(i_139 + IL64(7)))]}}
          ;
          k_100 = IL64(8);
          if  (((NI64)(k_100 + IL64(8))) <= n_51) {
            while  (NIM_TRUE) {
              {
                NI64 t_55 = IL64(0);
                if  (t_55 < IL64(8)) {
                  while  (NIM_TRUE) {
                    {
                      NU64 X60Qx_427 = plain_10_plaeghy0s(IL64(13), lanes_48.a[((NI)t_55)], x_170[((NI64)(((NI64)(i_139 + k_100)) + t_55))]);
                      lanes_48.a[((NI)t_55)] = X60Qx_427;
                      t_55 = ((NI64)(t_55 + IL64(1)));}
                    if (!(t_55 < IL64(8))) break;}}
                ;
                XC2QXB4Qlx_11: ;
                k_100 = ((NI64)(k_100 + IL64(8)));}
              if (!(((NI64)(k_100 + IL64(8))) <= n_51)) break;}}
          ;
          XC2QXB4Qlx_9: ;
          NI64 t_56 = IL64(0);
          if  (t_56 < IL64(8)) {
            while  (NIM_TRUE) {
              {
                result_65 = plain_10_plaeghy0s(IL64(13), result_65, lanes_48.a[((NI)t_56)]);
                t_56 = ((NI64)(t_56 + IL64(1)));}
              if (!(t_56 < IL64(8))) break;}}
          ;
          XC2QXB4Qlx_13: ;}}
      ;
      if  (k_100 < n_51) {
        while  (NIM_TRUE) {
          {
            result_65 = plain_10_plaeghy0s(IL64(13), result_65, x_170[((NI64)(i_139 + k_100))]);
            k_100 = ((NI64)(k_100 + IL64(1)));}
          if (!(k_100 < n_51)) break;}}
      ;
      XC2QXB4Qlx_15: ;}}
  ;
  return result_65;}
NF32 laneLargest_0_Ip1tmt81_fol00sf7x1(BinaryOp_0_opsouyxpu op_80, NF32 first_19, NF32* x_171, NI64 i_140, NI64 n_52){
  NF32 result_66;
  result_66 = first_19;
  NI64 k_101 = IL64(0);
  if  (op_80 == IL64(12)) {
    {
      if  (((NI64)IL64(16)) <= n_52) {
        {
          X60Qt_0_IAarrayAfS32ZS8_fol00sf7x1 lanes_50 = (X60Qt_0_IAarrayAfS32ZS8_fol00sf7x1){
            .a = {
              x_171[i_140], x_171[((NI64)(i_140 + IL64(1)))], x_171[((NI64)(i_140 + IL64(2)))], x_171[((NI64)(i_140 + IL64(3)))], x_171[((NI64)(i_140 + IL64(4)))], x_171[((NI64)(i_140 + IL64(5)))], x_171[((NI64)(i_140 + IL64(6)))], x_171[((NI64)(i_140 + IL64(7)))]}}
          ;
          k_101 = IL64(8);
          if  (((NI64)(k_101 + IL64(8))) <= n_52) {
            while  (NIM_TRUE) {
              {
                NI64 t_59 = IL64(0);
                if  (t_59 < IL64(8)) {
                  while  (NIM_TRUE) {
                    {
                      NF32 X60Qx_428 = plain_2_plaeghy0s(IL64(12), lanes_50.a[((NI)t_59)], x_171[((NI64)(((NI64)(i_140 + k_101)) + t_59))]);
                      lanes_50.a[((NI)t_59)] = X60Qx_428;
                      t_59 = ((NI64)(t_59 + IL64(1)));}
                    if (!(t_59 < IL64(8))) break;}}
                ;
                XC2QXB4Qlx_3: ;
                k_101 = ((NI64)(k_101 + IL64(8)));}
              if (!(((NI64)(k_101 + IL64(8))) <= n_52)) break;}}
          ;
          XC2QXB4Qlx_1: ;
          NI64 t_60 = IL64(0);
          if  (t_60 < IL64(8)) {
            while  (NIM_TRUE) {
              {
                result_66 = plain_2_plaeghy0s(IL64(12), result_66, lanes_50.a[((NI)t_60)]);
                t_60 = ((NI64)(t_60 + IL64(1)));}
              if (!(t_60 < IL64(8))) break;}}
          ;
          XC2QXB4Qlx_5: ;}}
      ;
      if  (k_101 < n_52) {
        while  (NIM_TRUE) {
          {
            result_66 = plain_2_plaeghy0s(IL64(12), result_66, x_171[((NI64)(i_140 + k_101))]);
            k_101 = ((NI64)(k_101 + IL64(1)));}
          if (!(k_101 < n_52)) break;}}
      ;
      XC2QXB4Qlx_7: ;}}
  else {
    {
      if  (((NI64)IL64(16)) <= n_52) {
        {
          X60Qt_0_IAarrayAfS32ZS8_fol00sf7x1 lanes_51 = (X60Qt_0_IAarrayAfS32ZS8_fol00sf7x1){
            .a = {
              x_171[i_140], x_171[((NI64)(i_140 + IL64(1)))], x_171[((NI64)(i_140 + IL64(2)))], x_171[((NI64)(i_140 + IL64(3)))], x_171[((NI64)(i_140 + IL64(4)))], x_171[((NI64)(i_140 + IL64(5)))], x_171[((NI64)(i_140 + IL64(6)))], x_171[((NI64)(i_140 + IL64(7)))]}}
          ;
          k_101 = IL64(8);
          if  (((NI64)(k_101 + IL64(8))) <= n_52) {
            while  (NIM_TRUE) {
              {
                NI64 t_61 = IL64(0);
                if  (t_61 < IL64(8)) {
                  while  (NIM_TRUE) {
                    {
                      NF32 X60Qx_429 = plain_2_plaeghy0s(IL64(13), lanes_51.a[((NI)t_61)], x_171[((NI64)(((NI64)(i_140 + k_101)) + t_61))]);
                      lanes_51.a[((NI)t_61)] = X60Qx_429;
                      t_61 = ((NI64)(t_61 + IL64(1)));}
                    if (!(t_61 < IL64(8))) break;}}
                ;
                XC2QXB4Qlx_11: ;
                k_101 = ((NI64)(k_101 + IL64(8)));}
              if (!(((NI64)(k_101 + IL64(8))) <= n_52)) break;}}
          ;
          XC2QXB4Qlx_9: ;
          NI64 t_62 = IL64(0);
          if  (t_62 < IL64(8)) {
            while  (NIM_TRUE) {
              {
                result_66 = plain_2_plaeghy0s(IL64(13), result_66, lanes_51.a[((NI)t_62)]);
                t_62 = ((NI64)(t_62 + IL64(1)));}
              if (!(t_62 < IL64(8))) break;}}
          ;
          XC2QXB4Qlx_13: ;}}
      ;
      if  (k_101 < n_52) {
        while  (NIM_TRUE) {
          {
            result_66 = plain_2_plaeghy0s(IL64(13), result_66, x_171[((NI64)(i_140 + k_101))]);
            k_101 = ((NI64)(k_101 + IL64(1)));}
          if (!(k_101 < n_52)) break;}}
      ;
      XC2QXB4Qlx_15: ;}}
  ;
  return result_66;}
NF64 laneLargest_0_Iahzyqe1_fol00sf7x1(BinaryOp_0_opsouyxpu op_81, NF64 first_20, NF64* x_172, NI64 i_141, NI64 n_53){
  NF64 result_67;
  result_67 = first_20;
  NI64 k_102 = IL64(0);
  if  (op_81 == IL64(12)) {
    {
      if  (((NI64)IL64(16)) <= n_53) {
        {
          X60Qt_0_IAarrayAfS64ZS8_fol00sf7x1 lanes_53 = (X60Qt_0_IAarrayAfS64ZS8_fol00sf7x1){
            .a = {
              x_172[i_141], x_172[((NI64)(i_141 + IL64(1)))], x_172[((NI64)(i_141 + IL64(2)))], x_172[((NI64)(i_141 + IL64(3)))], x_172[((NI64)(i_141 + IL64(4)))], x_172[((NI64)(i_141 + IL64(5)))], x_172[((NI64)(i_141 + IL64(6)))], x_172[((NI64)(i_141 + IL64(7)))]}}
          ;
          k_102 = IL64(8);
          if  (((NI64)(k_102 + IL64(8))) <= n_53) {
            while  (NIM_TRUE) {
              {
                NI64 t_65 = IL64(0);
                if  (t_65 < IL64(8)) {
                  while  (NIM_TRUE) {
                    {
                      NF64 X60Qx_430 = plain_1_plaeghy0s(IL64(12), lanes_53.a[((NI)t_65)], x_172[((NI64)(((NI64)(i_141 + k_102)) + t_65))]);
                      lanes_53.a[((NI)t_65)] = X60Qx_430;
                      t_65 = ((NI64)(t_65 + IL64(1)));}
                    if (!(t_65 < IL64(8))) break;}}
                ;
                XC2QXB4Qlx_3: ;
                k_102 = ((NI64)(k_102 + IL64(8)));}
              if (!(((NI64)(k_102 + IL64(8))) <= n_53)) break;}}
          ;
          XC2QXB4Qlx_1: ;
          NI64 t_66 = IL64(0);
          if  (t_66 < IL64(8)) {
            while  (NIM_TRUE) {
              {
                result_67 = plain_1_plaeghy0s(IL64(12), result_67, lanes_53.a[((NI)t_66)]);
                t_66 = ((NI64)(t_66 + IL64(1)));}
              if (!(t_66 < IL64(8))) break;}}
          ;
          XC2QXB4Qlx_5: ;}}
      ;
      if  (k_102 < n_53) {
        while  (NIM_TRUE) {
          {
            result_67 = plain_1_plaeghy0s(IL64(12), result_67, x_172[((NI64)(i_141 + k_102))]);
            k_102 = ((NI64)(k_102 + IL64(1)));}
          if (!(k_102 < n_53)) break;}}
      ;
      XC2QXB4Qlx_7: ;}}
  else {
    {
      if  (((NI64)IL64(16)) <= n_53) {
        {
          X60Qt_0_IAarrayAfS64ZS8_fol00sf7x1 lanes_54 = (X60Qt_0_IAarrayAfS64ZS8_fol00sf7x1){
            .a = {
              x_172[i_141], x_172[((NI64)(i_141 + IL64(1)))], x_172[((NI64)(i_141 + IL64(2)))], x_172[((NI64)(i_141 + IL64(3)))], x_172[((NI64)(i_141 + IL64(4)))], x_172[((NI64)(i_141 + IL64(5)))], x_172[((NI64)(i_141 + IL64(6)))], x_172[((NI64)(i_141 + IL64(7)))]}}
          ;
          k_102 = IL64(8);
          if  (((NI64)(k_102 + IL64(8))) <= n_53) {
            while  (NIM_TRUE) {
              {
                NI64 t_67 = IL64(0);
                if  (t_67 < IL64(8)) {
                  while  (NIM_TRUE) {
                    {
                      NF64 X60Qx_431 = plain_1_plaeghy0s(IL64(13), lanes_54.a[((NI)t_67)], x_172[((NI64)(((NI64)(i_141 + k_102)) + t_67))]);
                      lanes_54.a[((NI)t_67)] = X60Qx_431;
                      t_67 = ((NI64)(t_67 + IL64(1)));}
                    if (!(t_67 < IL64(8))) break;}}
                ;
                XC2QXB4Qlx_11: ;
                k_102 = ((NI64)(k_102 + IL64(8)));}
              if (!(((NI64)(k_102 + IL64(8))) <= n_53)) break;}}
          ;
          XC2QXB4Qlx_9: ;
          NI64 t_68 = IL64(0);
          if  (t_68 < IL64(8)) {
            while  (NIM_TRUE) {
              {
                result_67 = plain_1_plaeghy0s(IL64(13), result_67, lanes_54.a[((NI)t_68)]);
                t_68 = ((NI64)(t_68 + IL64(1)));}
              if (!(t_68 < IL64(8))) break;}}
          ;
          XC2QXB4Qlx_13: ;}}
      ;
      if  (k_102 < n_53) {
        while  (NIM_TRUE) {
          {
            result_67 = plain_1_plaeghy0s(IL64(13), result_67, x_172[((NI64)(i_141 + k_102))]);
            k_102 = ((NI64)(k_102 + IL64(1)));}
          if (!(k_102 < n_53)) break;}}
      ;
      XC2QXB4Qlx_15: ;}}
  ;
  return result_67;}
static inline seq_0_I98s1ya_fol00sf7x1 unwritten_0_I31tk4_fol00sf7x1(NI64 n_54, NB8 zeros_2){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_I98s1ya_fol00sf7x1 result_69;
  {
    {
      (*(&result_69)).len_0 = IL64(0);
      (*(&result_69)).data_0 = NIM_NIL;
      returnLabelX60Qh_1392: ;}}
  {
    {
      if  ((!(IL64(0) <= n_54))) {
        panic_0_sysvq0asl((string_0_sysvq0asl){
          .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I18379272799612419387_alg6wab0a)}
        );}
      ;
      {
        {
          if  (n_54 == IL64(0)) {
            result_69 = (seq_0_I98s1ya_fol00sf7x1){
              .len_0 = n_54, .data_0 = NIM_NIL}
            ;}
          else {
            NI64 memSizeX60Qh_1398;
            {
              {
                NI64 X60QconstRefTempX60Qh_1404;
                LENGC_OVF_ = __builtin_mul_overflow(n_54, sizeof(NF32), &X60QconstRefTempX60Qh_1404);
                memSizeX60Qh_1398 = X60QconstRefTempX60Qh_1404;
                if  (LENGC_OVF_) {
                  goto XC2QXB4QctX60Qh_1406;}
                ;
                XC2QXB4QczX60Qh_1405: ;
                if  ((!(((NI64)IL64(4611686018427387903)) < n_54))) {
                  goto XC2QXB4QceX60Qh_1407;}
                ;
                XC2QXB4QctX60Qh_1406: ;
                {
                  memSizeX60Qh_1398 = ((NI64)IL64(9223372036854775807));}
                XC2QXB4QceX60Qh_1407: ;
                returnLabelX60Qh_1408: ;}}
            void* X60QxX60Qh_1399 = alloc_1_sysvq0asl(memSizeX60Qh_1398);
            result_69 = (seq_0_I98s1ya_fol00sf7x1){
              .len_0 = n_54, .data_0 = ((NF32*)X60QxX60Qh_1399)}
            ;
            if  ((!(result_69.data_0 == NIM_NIL))) {
              string_0_sysvq0asl X60QxX60Qh_1400 = (string_0_sysvq0asl){
                .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
              ;}
            else {
              result_69.len_0 = IL64(0);
              oomHandler_0_sysvq0asl(memSizeX60Qh_1398);}
            ;}
          ;
          returnLabelX60Qh_1401: ;}}
      returnLabelX60Qh_1395: ;}}
  if  ((!zeros_2)) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qcz_3: ;
  if  ((!(IL64(0) < n_54))) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qct_1: ;
  {
    NF32* X60Qx_434;
    {
      {
        if  ((!(IL64(0) < (*(&result_69)).len_0))) {
          panic_0_sysvq0asl((string_0_sysvq0asl){
            .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
          );}
        ;
        if  ((!(IL64(0) <= IL64(0)))) {
          panic_0_sysvq0asl((string_0_sysvq0asl){
            .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
          );}
        ;
        {
          {
            X60Qx_434 = (&(*(&(*(&result_69)))).data_0[IL64(0)]);
            returnLabelX60Qh_1416: ;}}
        returnLabelX60Qh_1412: ;}}
    zeroMem_0_sysvq0asl(((void*)((void*)(&(*X60Qx_434)))), ((NI64)(n_54 * sizeof(NF32))));}
  XC2QXB4Qce_2: ;
  return result_69;}
N_NOINLINE void pairsSummed_0_I9izzmt1_fol00sf7x1(Walk_0_bufycwoyy1* w_65, Gather_0_fol00sf7x1* g_18, NF32* x_173, NF32* z_81, seq_0_I98s1ya_fol00sf7x1* wide_12, NF32 none_16){
  NI64 span_2 = len_3_I12oavy1_alg6wab0a((*g_18).core_0);
  NB8 X60Qx_435 = nextRun_0_bufycwoyy1(w_65);
  if  (X60Qx_435) {
    while  (NIM_TRUE) {
      {
        NF32 re_15 = none_16;
        NF32 im_15 = none_16;
        if  (IL64(0) < span_2) {
          {
            NF32* row_7 = rowToWrite_0_I2cve961_fol00sf7x1(wide_12);
            NI64 done_6 = IL64(0);
            if  (done_6 < (*g_18).rows_0) {
              while  (NIM_TRUE) {
                {
                  NI64 rows_10 = min_3_sysvq0asl((*g_18).chunk_0, ((NI64)((*g_18).rows_0 - done_6)));
                  NI64 at_254 = IL64(0);
                  NI64 t_69 = IL64(0);
                  if  (t_69 < rows_10) {
                    while  (NIM_TRUE) {
                      {
                        NI64 start_27 = ((NI64)((*w_65).i_0 + ((NI64)(((NI64)(done_6 + t_69)) * (*g_18).rowStep_0))));
                        NI64 k_103 = IL64(0);
                        if  (k_103 < span_2) {
                          while  (NIM_TRUE) {
                            {
                              NI64* X60Qx_436 = getQ_8_Ii9b88kX60Qbody_0_fol00sf7x1((&(*g_18).core_0), k_103);
                              NI64 p_2 = ((NI64)(start_27 + (*X60Qx_436)));
                              row_7[at_254] = x_173[((NI64)(IL64(2) * p_2))];
                              row_7[((NI64)(at_254 + IL64(1)))] = x_173[((NI64)(((NI64)(IL64(2) * p_2)) + IL64(1)))];
                              at_254 = ((NI64)(at_254 + IL64(2)));
                              k_103 = ((NI64)(k_103 + IL64(1)));}
                            if (!(k_103 < span_2)) break;}}
                        ;
                        XC2QXB4Qlx_7: ;
                        t_69 = ((NI64)(t_69 + IL64(1)));}
                      if (!(t_69 < rows_10)) break;}}
                  ;
                  XC2QXB4Qlx_5: ;
                  pairwiseComplexSum_0_I3h3n6s1_fol00sf7x1(row_7, IL64(0), IL64(2), ((NI64)(at_254 / IL64(2))), none_16, (&re_15), (&im_15));
                  NF32 X60Qx_437 = plain_2_plaeghy0s(IL64(0), z_81[((NI64)(IL64(2) * (*w_65).j_0))], re_15);
                  z_81[((NI64)(IL64(2) * (*w_65).j_0))] = X60Qx_437;
                  NF32 X60Qx_438 = plain_2_plaeghy0s(IL64(0), z_81[((NI64)(((NI64)(IL64(2) * (*w_65).j_0)) + IL64(1)))], im_15);
                  z_81[((NI64)(((NI64)(IL64(2) * (*w_65).j_0)) + IL64(1)))] = X60Qx_438;
                  done_6 = ((NI64)(done_6 + rows_10));}
                if (!(done_6 < (*g_18).rows_0)) break;}}
            ;
            XC2QXB4Qlx_3: ;}}
        else {
          {
            if  ((*w_65).sj_0 == IL64(0)) {
              {
                pairwiseComplexSum_0_I3h3n6s1_fol00sf7x1(x_173, ((NI64)(IL64(2) * (*w_65).i_0)), ((NI64)(IL64(2) * (*w_65).si_0)), (*w_65).n_0, none_16, (&re_15), (&im_15));
                NF32 X60Qx_439 = plain_2_plaeghy0s(IL64(0), z_81[((NI64)(IL64(2) * (*w_65).j_0))], re_15);
                z_81[((NI64)(IL64(2) * (*w_65).j_0))] = X60Qx_439;
                NF32 X60Qx_440 = plain_2_plaeghy0s(IL64(0), z_81[((NI64)(((NI64)(IL64(2) * (*w_65).j_0)) + IL64(1)))], im_15);
                z_81[((NI64)(((NI64)(IL64(2) * (*w_65).j_0)) + IL64(1)))] = X60Qx_440;}}
            else {
              {
                rowAdded_0_Ix3p96p1_fol00sf7x1(z_81, ((NI64)(IL64(2) * (*w_65).j_0)), ((NI64)(IL64(2) * (*w_65).sj_0)), x_173, ((NI64)(IL64(2) * (*w_65).i_0)), ((NI64)(IL64(2) * (*w_65).si_0)), (*w_65).n_0);
                rowAdded_0_Ix3p96p1_fol00sf7x1(z_81, ((NI64)(((NI64)(IL64(2) * (*w_65).j_0)) + IL64(1))), ((NI64)(IL64(2) * (*w_65).sj_0)), x_173, ((NI64)(((NI64)(IL64(2) * (*w_65).i_0)) + IL64(1))), ((NI64)(IL64(2) * (*w_65).si_0)), (*w_65).n_0);}}
            ;}}
        ;}
      X60Qx_435 = nextRun_0_bufycwoyy1(w_65);
      if (!(X60Qx_435)) break;}}
  ;
  XC2QXB4Qlx_1: ;}
N_NOINLINE void rowsSummed_0_Ic8buzt1_fol00sf7x1(Walk_0_bufycwoyy1* w_66, Gather_0_fol00sf7x1* g_19, NF32* x_175, NF32* z_83, seq_0_I98s1ya_fol00sf7x1* wide_13, NF32 none_18){
  NI64 span_3 = len_3_I12oavy1_alg6wab0a((*g_19).core_0);
  {
    NI64 rows_11 = IL64(1);
    NI64 stepI_7 = IL64(0);
    NI64 stepJ_7 = IL64(0);
    takeInnermost_0_bufycwoyy1(w_66, (&rows_11), (&stepI_7), (&stepJ_7));
    NB8 X60Qx_441 = nextRun_0_bufycwoyy1(w_66);
    if  (X60Qx_441) {
      while  (NIM_TRUE) {
        {
          NI64 atI_4 = (*w_66).i_0;
          NI64 atJ_4 = (*w_66).j_0;
          NI64 row_8 = IL64(0);
          if  (row_8 < rows_11) {
            while  (NIM_TRUE) {
              {
                if  (IL64(0) < span_3) {
                  {
                    NF32* row_9 = rowToWrite_0_I2cve961_fol00sf7x1(wide_13);
                    NI64 done_7 = IL64(0);
                    if  (done_7 < (*g_19).rows_0) {
                      while  (NIM_TRUE) {
                        {
                          NI64 rows_12 = min_3_sysvq0asl((*g_19).chunk_0, ((NI64)((*g_19).rows_0 - done_7)));
                          NI64 at_256 = IL64(0);
                          NI64 t_70 = IL64(0);
                          if  (t_70 < rows_12) {
                            while  (NIM_TRUE) {
                              {
                                NI64 start_28 = ((NI64)(atI_4 + ((NI64)(((NI64)(done_7 + t_70)) * (*g_19).rowStep_0))));
                                NI64 k_104 = IL64(0);
                                if  (k_104 < span_3) {
                                  while  (NIM_TRUE) {
                                    {
                                      NI64* X60Qx_442 = getQ_8_Ii9b88kX60Qbody_0_fol00sf7x1((&(*g_19).core_0), k_104);
                                      row_9[at_256] = x_175[((NI64)(start_28 + (*X60Qx_442)))];
                                      at_256 = ((NI64)(at_256 + IL64(1)));
                                      k_104 = ((NI64)(k_104 + IL64(1)));}
                                    if (!(k_104 < span_3)) break;}}
                                ;
                                XC2QXB4Qlx_10: ;
                                t_70 = ((NI64)(t_70 + IL64(1)));}
                              if (!(t_70 < rows_12)) break;}}
                          ;
                          XC2QXB4Qlx_8: ;
                          NF32 X60Qx_443 = pairwiseSum_0_Iq0zft2_fol00sf7x1(row_9, IL64(0), IL64(1), at_256, none_18);
                          NF32 X60Qx_444 = plain_2_plaeghy0s(IL64(0), z_83[atJ_4], X60Qx_443);
                          z_83[atJ_4] = X60Qx_444;
                          done_7 = ((NI64)(done_7 + rows_12));}
                        if (!(done_7 < (*g_19).rows_0)) break;}}
                    ;
                    XC2QXB4Qlx_6: ;}}
                else {
                  {
                    if  ((*w_66).sj_0 == IL64(0)) {
                      {
                        NF32 X60Qx_445 = pairwiseSum_0_Iq0zft2_fol00sf7x1(x_175, atI_4, (*w_66).si_0, (*w_66).n_0, none_18);
                        NF32 X60Qx_446 = plain_2_plaeghy0s(IL64(0), z_83[atJ_4], X60Qx_445);
                        z_83[atJ_4] = X60Qx_446;}}
                    else {
                      {
                        rowAdded_0_Ix3p96p1_fol00sf7x1(z_83, atJ_4, (*w_66).sj_0, x_175, atI_4, (*w_66).si_0, (*w_66).n_0);}}
                    ;}}
                ;
                atI_4 = ((NI64)(atI_4 + stepI_7));
                atJ_4 = ((NI64)(atJ_4 + stepJ_7));
                row_8 = ((NI64)(row_8 + IL64(1)));}
              if (!(row_8 < rows_11)) break;}}
          ;
          XC2QXB4Qlx_4: ;}
        X60Qx_441 = nextRun_0_bufycwoyy1(w_66);
        if (!(X60Qx_441)) break;}}
    ;
    XC2QXB4Qlx_2: ;}}
N_NOINLINE void rowsLargest_0_I7akrue1_fol00sf7x1(BinaryOp_0_opsouyxpu op_82, Walk_0_bufycwoyy1* w_67, NF32* x_176, NF32* z_84){
  NI64 X60Qx_447 = len_3_I12oavy1_alg6wab0a((*w_67).outer_0);
  NI64 inner_2 = ((NI64)(X60Qx_447 - IL64(1)));
  NB8 X60Qx_448;
  {
    if  ((!((*w_67).sj_0 == IL64(0)))) {
      {
        goto X60QL_449;}}
    ;
    if  ((!((*w_67).n_0 < ((NI64)IL64(32))))) {
      {
        goto X60QL_449;}}
    ;
    if  ((!(IL64(0) <= inner_2))) {
      {
        goto X60QL_449;}}
    ;
    if  ((!(IL64(0) < (*w_67).runs_0))) {
      {
        goto X60QL_449;}}
    ;
    {
      NI64* X60Qx_451 = getQ_8_Ii9b88kX60Qbody_0_fol00sf7x1((&(*w_67).outer_0), inner_2);
      if  ((!(IL64(4) <= (*X60Qx_451)))) {
        {
          goto X60QL_449;}}
      ;}
    NI64* X60Qx_452 = getQ_8_Ii9b88k_ans73xenm((&(*w_67).sy_0), inner_2);
    X60Qx_448 = (!((*X60Qx_452) == IL64(0)));}
  goto X60QL_450;
  X60QL_449: ;
  X60Qx_448 = NIM_FALSE;
  X60QL_450: ;
  NB8 short_1 = X60Qx_448;
  if  (op_82 == IL64(12)) {
    {
      if  (short_1) {
        {
          NI64 rows_15 = IL64(1);
          NI64 stepI_10 = IL64(0);
          NI64 stepJ_10 = IL64(0);
          takeInnermost_0_bufycwoyy1(w_67, (&rows_15), (&stepI_10), (&stepJ_10));
          NI64 n_60 = (*w_67).n_0;
          NI64 si_81 = (*w_67).si_0;
          NB8 X60Qx_453 = nextRun_0_bufycwoyy1(w_67);
          if  (X60Qx_453) {
            while  (NIM_TRUE) {
              {
                NI64 done_9 = IL64(0);
                if  (done_9 < rows_15) {
                  while  (NIM_TRUE) {
                    {
                      NI64 some_4 = min_3_sysvq0asl(((NI64)IL64(128)), ((NI64)(rows_15 - done_9)));
                      NI64 i_146 = ((NI64)((*w_67).i_0 + ((NI64)(done_9 * stepI_10))));
                      NI64 j_80 = ((NI64)((*w_67).j_0 + ((NI64)(done_9 * stepJ_10))));
                      NI64 k_107 = IL64(0);
                      if  (k_107 < n_60) {
                        while  (NIM_TRUE) {
                          {
                            NI64 from0_4 = ((NI64)(i_146 + ((NI64)(k_107 * si_81))));
                            NI64 r_4 = IL64(0);
                            if  (stepJ_10 == IL64(1)) {
                              {
                                if  (r_4 < some_4) {
                                  while  (NIM_TRUE) {
                                    {
                                      NF32 X60Qx_454 = plain_2_plaeghy0s(IL64(12), z_84[((NI64)(j_80 + r_4))], x_176[((NI64)(from0_4 + ((NI64)(r_4 * stepI_10))))]);
                                      z_84[((NI64)(j_80 + r_4))] = X60Qx_454;
                                      r_4 = ((NI64)(r_4 + IL64(1)));}
                                    if (!(r_4 < some_4)) break;}}
                                ;
                                XC2QXB4Qlx_7: ;}}
                            else {
                              {
                                if  (r_4 < some_4) {
                                  while  (NIM_TRUE) {
                                    {
                                      NF32 X60Qx_455 = plain_2_plaeghy0s(IL64(12), z_84[((NI64)(j_80 + ((NI64)(r_4 * stepJ_10))))], x_176[((NI64)(from0_4 + ((NI64)(r_4 * stepI_10))))]);
                                      z_84[((NI64)(j_80 + ((NI64)(r_4 * stepJ_10))))] = X60Qx_455;
                                      r_4 = ((NI64)(r_4 + IL64(1)));}
                                    if (!(r_4 < some_4)) break;}}
                                ;
                                XC2QXB4Qlx_9: ;}}
                            ;
                            k_107 = ((NI64)(k_107 + IL64(1)));}
                          if (!(k_107 < n_60)) break;}}
                      ;
                      XC2QXB4Qlx_5: ;
                      done_9 = ((NI64)(done_9 + some_4));}
                    if (!(done_9 < rows_15)) break;}}
                ;
                XC2QXB4Qlx_3: ;}
              X60Qx_453 = nextRun_0_bufycwoyy1(w_67);
              if (!(X60Qx_453)) break;}}
          ;
          XC2QXB4Qlx_1: ;
          return;}}
      ;
      {
        NI64 rows_16 = IL64(1);
        NI64 stepI_11 = IL64(0);
        NI64 stepJ_11 = IL64(0);
        takeInnermost_0_bufycwoyy1(w_67, (&rows_16), (&stepI_11), (&stepJ_11));
        NB8 X60Qx_456 = nextRun_0_bufycwoyy1(w_67);
        if  (X60Qx_456) {
          while  (NIM_TRUE) {
            {
              NI64 atI_6 = (*w_67).i_0;
              NI64 atJ_6 = (*w_67).j_0;
              NI64 row_11 = IL64(0);
              if  (row_11 < rows_16) {
                while  (NIM_TRUE) {
                  {
                    if  ((!((*w_67).sj_0 == IL64(0)))) {
                      goto XC2QXB4Qcl_18;}
                    ;
                    XC2QXB4Qcz_19: ;
                    if  ((!((*w_67).si_0 == IL64(1)))) {
                      goto XC2QXB4Qcl_18;}
                    ;
                    XC2QXB4Qct_16: ;
                    {
                      NF32 X60Qx_457 = laneLargest_0_Ip1tmt81_fol00sf7x1(IL64(12), z_84[atJ_6], x_176, atI_6, (*w_67).n_0);
                      z_84[atJ_6] = X60Qx_457;}
                    goto XC2QXB4Qce_17;
                    XC2QXB4Qcl_18: ;
                    {
                      NI64 i_147 = atI_6;
                      NI64 j_81 = atJ_6;
                      NI64 n_61 = (*w_67).n_0;
                      NI64 si_82 = (*w_67).si_0;
                      NI64 sj_76 = (*w_67).sj_0;
                      NI64 k_108 = IL64(0);
                      if  ((!(si_82 == IL64(1)))) {
                        goto XC2QXB4Qcl_22;}
                      ;
                      XC2QXB4Qcz_23: ;
                      if  ((!(sj_76 == IL64(1)))) {
                        goto XC2QXB4Qcl_22;}
                      ;
                      XC2QXB4Qct_20: ;
                      {
                        if  (k_108 < n_61) {
                          while  (NIM_TRUE) {
                            {
                              NF32 X60Qx_458 = plain_2_plaeghy0s(IL64(12), z_84[((NI64)(j_81 + k_108))], x_176[((NI64)(i_147 + k_108))]);
                              z_84[((NI64)(j_81 + k_108))] = X60Qx_458;
                              k_108 = ((NI64)(k_108 + IL64(1)));}
                            if (!(k_108 < n_61)) break;}}
                        ;
                        XC2QXB4Qlx_24: ;}
                      goto XC2QXB4Qce_21;
                      XC2QXB4Qcl_22: ;
                      {
                        if  (k_108 < n_61) {
                          while  (NIM_TRUE) {
                            {
                              NF32 X60Qx_459 = plain_2_plaeghy0s(IL64(12), z_84[((NI64)(j_81 + ((NI64)(k_108 * sj_76))))], x_176[((NI64)(i_147 + ((NI64)(k_108 * si_82))))]);
                              z_84[((NI64)(j_81 + ((NI64)(k_108 * sj_76))))] = X60Qx_459;
                              k_108 = ((NI64)(k_108 + IL64(1)));}
                            if (!(k_108 < n_61)) break;}}
                        ;
                        XC2QXB4Qlx_26: ;}
                      XC2QXB4Qce_21: ;}
                    XC2QXB4Qce_17: ;
                    atI_6 = ((NI64)(atI_6 + stepI_11));
                    atJ_6 = ((NI64)(atJ_6 + stepJ_11));
                    row_11 = ((NI64)(row_11 + IL64(1)));}
                  if (!(row_11 < rows_16)) break;}}
              ;
              XC2QXB4Qlx_14: ;}
            X60Qx_456 = nextRun_0_bufycwoyy1(w_67);
            if (!(X60Qx_456)) break;}}
        ;
        XC2QXB4Qlx_12: ;}}}
  else {
    {
      if  (short_1) {
        {
          NI64 rows_17 = IL64(1);
          NI64 stepI_12 = IL64(0);
          NI64 stepJ_12 = IL64(0);
          takeInnermost_0_bufycwoyy1(w_67, (&rows_17), (&stepI_12), (&stepJ_12));
          NI64 n_62 = (*w_67).n_0;
          NI64 si_83 = (*w_67).si_0;
          NB8 X60Qx_460 = nextRun_0_bufycwoyy1(w_67);
          if  (X60Qx_460) {
            while  (NIM_TRUE) {
              {
                NI64 done_10 = IL64(0);
                if  (done_10 < rows_17) {
                  while  (NIM_TRUE) {
                    {
                      NI64 some_5 = min_3_sysvq0asl(((NI64)IL64(128)), ((NI64)(rows_17 - done_10)));
                      NI64 i_148 = ((NI64)((*w_67).i_0 + ((NI64)(done_10 * stepI_12))));
                      NI64 j_82 = ((NI64)((*w_67).j_0 + ((NI64)(done_10 * stepJ_12))));
                      NI64 k_109 = IL64(0);
                      if  (k_109 < n_62) {
                        while  (NIM_TRUE) {
                          {
                            NI64 from0_5 = ((NI64)(i_148 + ((NI64)(k_109 * si_83))));
                            NI64 r_5 = IL64(0);
                            if  (stepJ_12 == IL64(1)) {
                              {
                                if  (r_5 < some_5) {
                                  while  (NIM_TRUE) {
                                    {
                                      NF32 X60Qx_461 = plain_2_plaeghy0s(IL64(13), z_84[((NI64)(j_82 + r_5))], x_176[((NI64)(from0_5 + ((NI64)(r_5 * stepI_12))))]);
                                      z_84[((NI64)(j_82 + r_5))] = X60Qx_461;
                                      r_5 = ((NI64)(r_5 + IL64(1)));}
                                    if (!(r_5 < some_5)) break;}}
                                ;
                                XC2QXB4Qlx_34: ;}}
                            else {
                              {
                                if  (r_5 < some_5) {
                                  while  (NIM_TRUE) {
                                    {
                                      NF32 X60Qx_462 = plain_2_plaeghy0s(IL64(13), z_84[((NI64)(j_82 + ((NI64)(r_5 * stepJ_12))))], x_176[((NI64)(from0_5 + ((NI64)(r_5 * stepI_12))))]);
                                      z_84[((NI64)(j_82 + ((NI64)(r_5 * stepJ_12))))] = X60Qx_462;
                                      r_5 = ((NI64)(r_5 + IL64(1)));}
                                    if (!(r_5 < some_5)) break;}}
                                ;
                                XC2QXB4Qlx_36: ;}}
                            ;
                            k_109 = ((NI64)(k_109 + IL64(1)));}
                          if (!(k_109 < n_62)) break;}}
                      ;
                      XC2QXB4Qlx_32: ;
                      done_10 = ((NI64)(done_10 + some_5));}
                    if (!(done_10 < rows_17)) break;}}
                ;
                XC2QXB4Qlx_30: ;}
              X60Qx_460 = nextRun_0_bufycwoyy1(w_67);
              if (!(X60Qx_460)) break;}}
          ;
          XC2QXB4Qlx_28: ;
          return;}}
      ;
      {
        NI64 rows_18 = IL64(1);
        NI64 stepI_13 = IL64(0);
        NI64 stepJ_13 = IL64(0);
        takeInnermost_0_bufycwoyy1(w_67, (&rows_18), (&stepI_13), (&stepJ_13));
        NB8 X60Qx_463 = nextRun_0_bufycwoyy1(w_67);
        if  (X60Qx_463) {
          while  (NIM_TRUE) {
            {
              NI64 atI_7 = (*w_67).i_0;
              NI64 atJ_7 = (*w_67).j_0;
              NI64 row_12 = IL64(0);
              if  (row_12 < rows_18) {
                while  (NIM_TRUE) {
                  {
                    if  ((!((*w_67).sj_0 == IL64(0)))) {
                      goto XC2QXB4Qcl_45;}
                    ;
                    XC2QXB4Qcz_46: ;
                    if  ((!((*w_67).si_0 == IL64(1)))) {
                      goto XC2QXB4Qcl_45;}
                    ;
                    XC2QXB4Qct_43: ;
                    {
                      NF32 X60Qx_464 = laneLargest_0_Ip1tmt81_fol00sf7x1(IL64(13), z_84[atJ_7], x_176, atI_7, (*w_67).n_0);
                      z_84[atJ_7] = X60Qx_464;}
                    goto XC2QXB4Qce_44;
                    XC2QXB4Qcl_45: ;
                    {
                      NI64 i_149 = atI_7;
                      NI64 j_83 = atJ_7;
                      NI64 n_63 = (*w_67).n_0;
                      NI64 si_84 = (*w_67).si_0;
                      NI64 sj_77 = (*w_67).sj_0;
                      NI64 k_110 = IL64(0);
                      if  ((!(si_84 == IL64(1)))) {
                        goto XC2QXB4Qcl_49;}
                      ;
                      XC2QXB4Qcz_50: ;
                      if  ((!(sj_77 == IL64(1)))) {
                        goto XC2QXB4Qcl_49;}
                      ;
                      XC2QXB4Qct_47: ;
                      {
                        if  (k_110 < n_63) {
                          while  (NIM_TRUE) {
                            {
                              NF32 X60Qx_465 = plain_2_plaeghy0s(IL64(13), z_84[((NI64)(j_83 + k_110))], x_176[((NI64)(i_149 + k_110))]);
                              z_84[((NI64)(j_83 + k_110))] = X60Qx_465;
                              k_110 = ((NI64)(k_110 + IL64(1)));}
                            if (!(k_110 < n_63)) break;}}
                        ;
                        XC2QXB4Qlx_51: ;}
                      goto XC2QXB4Qce_48;
                      XC2QXB4Qcl_49: ;
                      {
                        if  (k_110 < n_63) {
                          while  (NIM_TRUE) {
                            {
                              NF32 X60Qx_466 = plain_2_plaeghy0s(IL64(13), z_84[((NI64)(j_83 + ((NI64)(k_110 * sj_77))))], x_176[((NI64)(i_149 + ((NI64)(k_110 * si_84))))]);
                              z_84[((NI64)(j_83 + ((NI64)(k_110 * sj_77))))] = X60Qx_466;
                              k_110 = ((NI64)(k_110 + IL64(1)));}
                            if (!(k_110 < n_63)) break;}}
                        ;
                        XC2QXB4Qlx_53: ;}
                      XC2QXB4Qce_48: ;}
                    XC2QXB4Qce_44: ;
                    atI_7 = ((NI64)(atI_7 + stepI_13));
                    atJ_7 = ((NI64)(atJ_7 + stepJ_13));
                    row_12 = ((NI64)(row_12 + IL64(1)));}
                  if (!(row_12 < rows_18)) break;}}
              ;
              XC2QXB4Qlx_41: ;}
            X60Qx_463 = nextRun_0_bufycwoyy1(w_67);
            if (!(X60Qx_463)) break;}}
        ;
        XC2QXB4Qlx_39: ;}}}
  ;}
N_NOINLINE void pairsSummed_0_Igqwoky_fol00sf7x1(Walk_0_bufycwoyy1* w_68, Gather_0_fol00sf7x1* g_20, NF64* x_177, NF64* z_85, seq_0_Izimvvd1_ans73xenm* wide_14, NF64 none_20){
  NI64 span_4 = len_3_I12oavy1_alg6wab0a((*g_20).core_0);
  NB8 X60Qx_470 = nextRun_0_bufycwoyy1(w_68);
  if  (X60Qx_470) {
    while  (NIM_TRUE) {
      {
        NF64 re_17 = none_20;
        NF64 im_17 = none_20;
        if  (IL64(0) < span_4) {
          {
            NF64* row_13 = rowToWrite_0_I89wz3t_cpuy20tdr1(wide_14);
            NI64 done_11 = IL64(0);
            if  (done_11 < (*g_20).rows_0) {
              while  (NIM_TRUE) {
                {
                  NI64 rows_19 = min_3_sysvq0asl((*g_20).chunk_0, ((NI64)((*g_20).rows_0 - done_11)));
                  NI64 at_258 = IL64(0);
                  NI64 t_71 = IL64(0);
                  if  (t_71 < rows_19) {
                    while  (NIM_TRUE) {
                      {
                        NI64 start_29 = ((NI64)((*w_68).i_0 + ((NI64)(((NI64)(done_11 + t_71)) * (*g_20).rowStep_0))));
                        NI64 k_111 = IL64(0);
                        if  (k_111 < span_4) {
                          while  (NIM_TRUE) {
                            {
                              NI64* X60Qx_471 = getQ_8_Ii9b88kX60Qbody_0_fol00sf7x1((&(*g_20).core_0), k_111);
                              NI64 p_3 = ((NI64)(start_29 + (*X60Qx_471)));
                              row_13[at_258] = x_177[((NI64)(IL64(2) * p_3))];
                              row_13[((NI64)(at_258 + IL64(1)))] = x_177[((NI64)(((NI64)(IL64(2) * p_3)) + IL64(1)))];
                              at_258 = ((NI64)(at_258 + IL64(2)));
                              k_111 = ((NI64)(k_111 + IL64(1)));}
                            if (!(k_111 < span_4)) break;}}
                        ;
                        XC2QXB4Qlx_7: ;
                        t_71 = ((NI64)(t_71 + IL64(1)));}
                      if (!(t_71 < rows_19)) break;}}
                  ;
                  XC2QXB4Qlx_5: ;
                  pairwiseComplexSum_0_I1wli0h1_fol00sf7x1(row_13, IL64(0), IL64(2), ((NI64)(at_258 / IL64(2))), none_20, (&re_17), (&im_17));
                  NF64 X60Qx_472 = plain_1_plaeghy0s(IL64(0), z_85[((NI64)(IL64(2) * (*w_68).j_0))], re_17);
                  z_85[((NI64)(IL64(2) * (*w_68).j_0))] = X60Qx_472;
                  NF64 X60Qx_473 = plain_1_plaeghy0s(IL64(0), z_85[((NI64)(((NI64)(IL64(2) * (*w_68).j_0)) + IL64(1)))], im_17);
                  z_85[((NI64)(((NI64)(IL64(2) * (*w_68).j_0)) + IL64(1)))] = X60Qx_473;
                  done_11 = ((NI64)(done_11 + rows_19));}
                if (!(done_11 < (*g_20).rows_0)) break;}}
            ;
            XC2QXB4Qlx_3: ;}}
        else {
          {
            if  ((*w_68).sj_0 == IL64(0)) {
              {
                pairwiseComplexSum_0_I1wli0h1_fol00sf7x1(x_177, ((NI64)(IL64(2) * (*w_68).i_0)), ((NI64)(IL64(2) * (*w_68).si_0)), (*w_68).n_0, none_20, (&re_17), (&im_17));
                NF64 X60Qx_474 = plain_1_plaeghy0s(IL64(0), z_85[((NI64)(IL64(2) * (*w_68).j_0))], re_17);
                z_85[((NI64)(IL64(2) * (*w_68).j_0))] = X60Qx_474;
                NF64 X60Qx_475 = plain_1_plaeghy0s(IL64(0), z_85[((NI64)(((NI64)(IL64(2) * (*w_68).j_0)) + IL64(1)))], im_17);
                z_85[((NI64)(((NI64)(IL64(2) * (*w_68).j_0)) + IL64(1)))] = X60Qx_475;}}
            else {
              {
                rowAdded_0_Izeeuvi1_fol00sf7x1(z_85, ((NI64)(IL64(2) * (*w_68).j_0)), ((NI64)(IL64(2) * (*w_68).sj_0)), x_177, ((NI64)(IL64(2) * (*w_68).i_0)), ((NI64)(IL64(2) * (*w_68).si_0)), (*w_68).n_0);
                rowAdded_0_Izeeuvi1_fol00sf7x1(z_85, ((NI64)(((NI64)(IL64(2) * (*w_68).j_0)) + IL64(1))), ((NI64)(IL64(2) * (*w_68).sj_0)), x_177, ((NI64)(((NI64)(IL64(2) * (*w_68).i_0)) + IL64(1))), ((NI64)(IL64(2) * (*w_68).si_0)), (*w_68).n_0);}}
            ;}}
        ;}
      X60Qx_470 = nextRun_0_bufycwoyy1(w_68);
      if (!(X60Qx_470)) break;}}
  ;
  XC2QXB4Qlx_1: ;}
N_NOINLINE void rowsSummed_0_Itds8c7_fol00sf7x1(Walk_0_bufycwoyy1* w_69, Gather_0_fol00sf7x1* g_21, NF64* x_179, NF64* z_87, seq_0_Izimvvd1_ans73xenm* wide_15, NF64 none_22){
  NI64 span_5 = len_3_I12oavy1_alg6wab0a((*g_21).core_0);
  {
    NI64 rows_20 = IL64(1);
    NI64 stepI_14 = IL64(0);
    NI64 stepJ_14 = IL64(0);
    takeInnermost_0_bufycwoyy1(w_69, (&rows_20), (&stepI_14), (&stepJ_14));
    NB8 X60Qx_476 = nextRun_0_bufycwoyy1(w_69);
    if  (X60Qx_476) {
      while  (NIM_TRUE) {
        {
          NI64 atI_8 = (*w_69).i_0;
          NI64 atJ_8 = (*w_69).j_0;
          NI64 row_14 = IL64(0);
          if  (row_14 < rows_20) {
            while  (NIM_TRUE) {
              {
                if  (IL64(0) < span_5) {
                  {
                    NF64* row_15 = rowToWrite_0_I89wz3t_cpuy20tdr1(wide_15);
                    NI64 done_12 = IL64(0);
                    if  (done_12 < (*g_21).rows_0) {
                      while  (NIM_TRUE) {
                        {
                          NI64 rows_21 = min_3_sysvq0asl((*g_21).chunk_0, ((NI64)((*g_21).rows_0 - done_12)));
                          NI64 at_260 = IL64(0);
                          NI64 t_72 = IL64(0);
                          if  (t_72 < rows_21) {
                            while  (NIM_TRUE) {
                              {
                                NI64 start_30 = ((NI64)(atI_8 + ((NI64)(((NI64)(done_12 + t_72)) * (*g_21).rowStep_0))));
                                NI64 k_112 = IL64(0);
                                if  (k_112 < span_5) {
                                  while  (NIM_TRUE) {
                                    {
                                      NI64* X60Qx_477 = getQ_8_Ii9b88kX60Qbody_0_fol00sf7x1((&(*g_21).core_0), k_112);
                                      row_15[at_260] = x_179[((NI64)(start_30 + (*X60Qx_477)))];
                                      at_260 = ((NI64)(at_260 + IL64(1)));
                                      k_112 = ((NI64)(k_112 + IL64(1)));}
                                    if (!(k_112 < span_5)) break;}}
                                ;
                                XC2QXB4Qlx_10: ;
                                t_72 = ((NI64)(t_72 + IL64(1)));}
                              if (!(t_72 < rows_21)) break;}}
                          ;
                          XC2QXB4Qlx_8: ;
                          NF64 X60Qx_478 = pairwiseSum_0_Imglfni_fol00sf7x1(row_15, IL64(0), IL64(1), at_260, none_22);
                          NF64 X60Qx_479 = plain_1_plaeghy0s(IL64(0), z_87[atJ_8], X60Qx_478);
                          z_87[atJ_8] = X60Qx_479;
                          done_12 = ((NI64)(done_12 + rows_21));}
                        if (!(done_12 < (*g_21).rows_0)) break;}}
                    ;
                    XC2QXB4Qlx_6: ;}}
                else {
                  {
                    if  ((*w_69).sj_0 == IL64(0)) {
                      {
                        NF64 X60Qx_480 = pairwiseSum_0_Imglfni_fol00sf7x1(x_179, atI_8, (*w_69).si_0, (*w_69).n_0, none_22);
                        NF64 X60Qx_481 = plain_1_plaeghy0s(IL64(0), z_87[atJ_8], X60Qx_480);
                        z_87[atJ_8] = X60Qx_481;}}
                    else {
                      {
                        rowAdded_0_Izeeuvi1_fol00sf7x1(z_87, atJ_8, (*w_69).sj_0, x_179, atI_8, (*w_69).si_0, (*w_69).n_0);}}
                    ;}}
                ;
                atI_8 = ((NI64)(atI_8 + stepI_14));
                atJ_8 = ((NI64)(atJ_8 + stepJ_14));
                row_14 = ((NI64)(row_14 + IL64(1)));}
              if (!(row_14 < rows_20)) break;}}
          ;
          XC2QXB4Qlx_4: ;}
        X60Qx_476 = nextRun_0_bufycwoyy1(w_69);
        if (!(X60Qx_476)) break;}}
    ;
    XC2QXB4Qlx_2: ;}}
N_NOINLINE void rowsLargest_0_Ih6n30l_fol00sf7x1(BinaryOp_0_opsouyxpu op_83, Walk_0_bufycwoyy1* w_70, NF64* x_180, NF64* z_88){
  NI64 X60Qx_482 = len_3_I12oavy1_alg6wab0a((*w_70).outer_0);
  NI64 inner_3 = ((NI64)(X60Qx_482 - IL64(1)));
  NB8 X60Qx_483;
  {
    if  ((!((*w_70).sj_0 == IL64(0)))) {
      {
        goto X60QL_484;}}
    ;
    if  ((!((*w_70).n_0 < ((NI64)IL64(32))))) {
      {
        goto X60QL_484;}}
    ;
    if  ((!(IL64(0) <= inner_3))) {
      {
        goto X60QL_484;}}
    ;
    if  ((!(IL64(0) < (*w_70).runs_0))) {
      {
        goto X60QL_484;}}
    ;
    {
      NI64* X60Qx_486 = getQ_8_Ii9b88kX60Qbody_0_fol00sf7x1((&(*w_70).outer_0), inner_3);
      if  ((!(IL64(4) <= (*X60Qx_486)))) {
        {
          goto X60QL_484;}}
      ;}
    NI64* X60Qx_487 = getQ_8_Ii9b88k_ans73xenm((&(*w_70).sy_0), inner_3);
    X60Qx_483 = (!((*X60Qx_487) == IL64(0)));}
  goto X60QL_485;
  X60QL_484: ;
  X60Qx_483 = NIM_FALSE;
  X60QL_485: ;
  NB8 short_2 = X60Qx_483;
  if  (op_83 == IL64(12)) {
    {
      if  (short_2) {
        {
          NI64 rows_24 = IL64(1);
          NI64 stepI_17 = IL64(0);
          NI64 stepJ_17 = IL64(0);
          takeInnermost_0_bufycwoyy1(w_70, (&rows_24), (&stepI_17), (&stepJ_17));
          NI64 n_70 = (*w_70).n_0;
          NI64 si_88 = (*w_70).si_0;
          NB8 X60Qx_488 = nextRun_0_bufycwoyy1(w_70);
          if  (X60Qx_488) {
            while  (NIM_TRUE) {
              {
                NI64 done_14 = IL64(0);
                if  (done_14 < rows_24) {
                  while  (NIM_TRUE) {
                    {
                      NI64 some_7 = min_3_sysvq0asl(((NI64)IL64(128)), ((NI64)(rows_24 - done_14)));
                      NI64 i_154 = ((NI64)((*w_70).i_0 + ((NI64)(done_14 * stepI_17))));
                      NI64 j_87 = ((NI64)((*w_70).j_0 + ((NI64)(done_14 * stepJ_17))));
                      NI64 k_115 = IL64(0);
                      if  (k_115 < n_70) {
                        while  (NIM_TRUE) {
                          {
                            NI64 from0_7 = ((NI64)(i_154 + ((NI64)(k_115 * si_88))));
                            NI64 r_7 = IL64(0);
                            if  (stepJ_17 == IL64(1)) {
                              {
                                if  (r_7 < some_7) {
                                  while  (NIM_TRUE) {
                                    {
                                      NF64 X60Qx_489 = plain_1_plaeghy0s(IL64(12), z_88[((NI64)(j_87 + r_7))], x_180[((NI64)(from0_7 + ((NI64)(r_7 * stepI_17))))]);
                                      z_88[((NI64)(j_87 + r_7))] = X60Qx_489;
                                      r_7 = ((NI64)(r_7 + IL64(1)));}
                                    if (!(r_7 < some_7)) break;}}
                                ;
                                XC2QXB4Qlx_7: ;}}
                            else {
                              {
                                if  (r_7 < some_7) {
                                  while  (NIM_TRUE) {
                                    {
                                      NF64 X60Qx_490 = plain_1_plaeghy0s(IL64(12), z_88[((NI64)(j_87 + ((NI64)(r_7 * stepJ_17))))], x_180[((NI64)(from0_7 + ((NI64)(r_7 * stepI_17))))]);
                                      z_88[((NI64)(j_87 + ((NI64)(r_7 * stepJ_17))))] = X60Qx_490;
                                      r_7 = ((NI64)(r_7 + IL64(1)));}
                                    if (!(r_7 < some_7)) break;}}
                                ;
                                XC2QXB4Qlx_9: ;}}
                            ;
                            k_115 = ((NI64)(k_115 + IL64(1)));}
                          if (!(k_115 < n_70)) break;}}
                      ;
                      XC2QXB4Qlx_5: ;
                      done_14 = ((NI64)(done_14 + some_7));}
                    if (!(done_14 < rows_24)) break;}}
                ;
                XC2QXB4Qlx_3: ;}
              X60Qx_488 = nextRun_0_bufycwoyy1(w_70);
              if (!(X60Qx_488)) break;}}
          ;
          XC2QXB4Qlx_1: ;
          return;}}
      ;
      {
        NI64 rows_25 = IL64(1);
        NI64 stepI_18 = IL64(0);
        NI64 stepJ_18 = IL64(0);
        takeInnermost_0_bufycwoyy1(w_70, (&rows_25), (&stepI_18), (&stepJ_18));
        NB8 X60Qx_491 = nextRun_0_bufycwoyy1(w_70);
        if  (X60Qx_491) {
          while  (NIM_TRUE) {
            {
              NI64 atI_10 = (*w_70).i_0;
              NI64 atJ_10 = (*w_70).j_0;
              NI64 row_17 = IL64(0);
              if  (row_17 < rows_25) {
                while  (NIM_TRUE) {
                  {
                    if  ((!((*w_70).sj_0 == IL64(0)))) {
                      goto XC2QXB4Qcl_18;}
                    ;
                    XC2QXB4Qcz_19: ;
                    if  ((!((*w_70).si_0 == IL64(1)))) {
                      goto XC2QXB4Qcl_18;}
                    ;
                    XC2QXB4Qct_16: ;
                    {
                      NF64 X60Qx_492 = laneLargest_0_Iahzyqe1_fol00sf7x1(IL64(12), z_88[atJ_10], x_180, atI_10, (*w_70).n_0);
                      z_88[atJ_10] = X60Qx_492;}
                    goto XC2QXB4Qce_17;
                    XC2QXB4Qcl_18: ;
                    {
                      NI64 i_155 = atI_10;
                      NI64 j_88 = atJ_10;
                      NI64 n_71 = (*w_70).n_0;
                      NI64 si_89 = (*w_70).si_0;
                      NI64 sj_80 = (*w_70).sj_0;
                      NI64 k_116 = IL64(0);
                      if  ((!(si_89 == IL64(1)))) {
                        goto XC2QXB4Qcl_22;}
                      ;
                      XC2QXB4Qcz_23: ;
                      if  ((!(sj_80 == IL64(1)))) {
                        goto XC2QXB4Qcl_22;}
                      ;
                      XC2QXB4Qct_20: ;
                      {
                        if  (k_116 < n_71) {
                          while  (NIM_TRUE) {
                            {
                              NF64 X60Qx_493 = plain_1_plaeghy0s(IL64(12), z_88[((NI64)(j_88 + k_116))], x_180[((NI64)(i_155 + k_116))]);
                              z_88[((NI64)(j_88 + k_116))] = X60Qx_493;
                              k_116 = ((NI64)(k_116 + IL64(1)));}
                            if (!(k_116 < n_71)) break;}}
                        ;
                        XC2QXB4Qlx_24: ;}
                      goto XC2QXB4Qce_21;
                      XC2QXB4Qcl_22: ;
                      {
                        if  (k_116 < n_71) {
                          while  (NIM_TRUE) {
                            {
                              NF64 X60Qx_494 = plain_1_plaeghy0s(IL64(12), z_88[((NI64)(j_88 + ((NI64)(k_116 * sj_80))))], x_180[((NI64)(i_155 + ((NI64)(k_116 * si_89))))]);
                              z_88[((NI64)(j_88 + ((NI64)(k_116 * sj_80))))] = X60Qx_494;
                              k_116 = ((NI64)(k_116 + IL64(1)));}
                            if (!(k_116 < n_71)) break;}}
                        ;
                        XC2QXB4Qlx_26: ;}
                      XC2QXB4Qce_21: ;}
                    XC2QXB4Qce_17: ;
                    atI_10 = ((NI64)(atI_10 + stepI_18));
                    atJ_10 = ((NI64)(atJ_10 + stepJ_18));
                    row_17 = ((NI64)(row_17 + IL64(1)));}
                  if (!(row_17 < rows_25)) break;}}
              ;
              XC2QXB4Qlx_14: ;}
            X60Qx_491 = nextRun_0_bufycwoyy1(w_70);
            if (!(X60Qx_491)) break;}}
        ;
        XC2QXB4Qlx_12: ;}}}
  else {
    {
      if  (short_2) {
        {
          NI64 rows_26 = IL64(1);
          NI64 stepI_19 = IL64(0);
          NI64 stepJ_19 = IL64(0);
          takeInnermost_0_bufycwoyy1(w_70, (&rows_26), (&stepI_19), (&stepJ_19));
          NI64 n_72 = (*w_70).n_0;
          NI64 si_90 = (*w_70).si_0;
          NB8 X60Qx_495 = nextRun_0_bufycwoyy1(w_70);
          if  (X60Qx_495) {
            while  (NIM_TRUE) {
              {
                NI64 done_15 = IL64(0);
                if  (done_15 < rows_26) {
                  while  (NIM_TRUE) {
                    {
                      NI64 some_8 = min_3_sysvq0asl(((NI64)IL64(128)), ((NI64)(rows_26 - done_15)));
                      NI64 i_156 = ((NI64)((*w_70).i_0 + ((NI64)(done_15 * stepI_19))));
                      NI64 j_89 = ((NI64)((*w_70).j_0 + ((NI64)(done_15 * stepJ_19))));
                      NI64 k_117 = IL64(0);
                      if  (k_117 < n_72) {
                        while  (NIM_TRUE) {
                          {
                            NI64 from0_8 = ((NI64)(i_156 + ((NI64)(k_117 * si_90))));
                            NI64 r_8 = IL64(0);
                            if  (stepJ_19 == IL64(1)) {
                              {
                                if  (r_8 < some_8) {
                                  while  (NIM_TRUE) {
                                    {
                                      NF64 X60Qx_496 = plain_1_plaeghy0s(IL64(13), z_88[((NI64)(j_89 + r_8))], x_180[((NI64)(from0_8 + ((NI64)(r_8 * stepI_19))))]);
                                      z_88[((NI64)(j_89 + r_8))] = X60Qx_496;
                                      r_8 = ((NI64)(r_8 + IL64(1)));}
                                    if (!(r_8 < some_8)) break;}}
                                ;
                                XC2QXB4Qlx_34: ;}}
                            else {
                              {
                                if  (r_8 < some_8) {
                                  while  (NIM_TRUE) {
                                    {
                                      NF64 X60Qx_497 = plain_1_plaeghy0s(IL64(13), z_88[((NI64)(j_89 + ((NI64)(r_8 * stepJ_19))))], x_180[((NI64)(from0_8 + ((NI64)(r_8 * stepI_19))))]);
                                      z_88[((NI64)(j_89 + ((NI64)(r_8 * stepJ_19))))] = X60Qx_497;
                                      r_8 = ((NI64)(r_8 + IL64(1)));}
                                    if (!(r_8 < some_8)) break;}}
                                ;
                                XC2QXB4Qlx_36: ;}}
                            ;
                            k_117 = ((NI64)(k_117 + IL64(1)));}
                          if (!(k_117 < n_72)) break;}}
                      ;
                      XC2QXB4Qlx_32: ;
                      done_15 = ((NI64)(done_15 + some_8));}
                    if (!(done_15 < rows_26)) break;}}
                ;
                XC2QXB4Qlx_30: ;}
              X60Qx_495 = nextRun_0_bufycwoyy1(w_70);
              if (!(X60Qx_495)) break;}}
          ;
          XC2QXB4Qlx_28: ;
          return;}}
      ;
      {
        NI64 rows_27 = IL64(1);
        NI64 stepI_20 = IL64(0);
        NI64 stepJ_20 = IL64(0);
        takeInnermost_0_bufycwoyy1(w_70, (&rows_27), (&stepI_20), (&stepJ_20));
        NB8 X60Qx_498 = nextRun_0_bufycwoyy1(w_70);
        if  (X60Qx_498) {
          while  (NIM_TRUE) {
            {
              NI64 atI_11 = (*w_70).i_0;
              NI64 atJ_11 = (*w_70).j_0;
              NI64 row_18 = IL64(0);
              if  (row_18 < rows_27) {
                while  (NIM_TRUE) {
                  {
                    if  ((!((*w_70).sj_0 == IL64(0)))) {
                      goto XC2QXB4Qcl_45;}
                    ;
                    XC2QXB4Qcz_46: ;
                    if  ((!((*w_70).si_0 == IL64(1)))) {
                      goto XC2QXB4Qcl_45;}
                    ;
                    XC2QXB4Qct_43: ;
                    {
                      NF64 X60Qx_499 = laneLargest_0_Iahzyqe1_fol00sf7x1(IL64(13), z_88[atJ_11], x_180, atI_11, (*w_70).n_0);
                      z_88[atJ_11] = X60Qx_499;}
                    goto XC2QXB4Qce_44;
                    XC2QXB4Qcl_45: ;
                    {
                      NI64 i_157 = atI_11;
                      NI64 j_90 = atJ_11;
                      NI64 n_73 = (*w_70).n_0;
                      NI64 si_91 = (*w_70).si_0;
                      NI64 sj_81 = (*w_70).sj_0;
                      NI64 k_118 = IL64(0);
                      if  ((!(si_91 == IL64(1)))) {
                        goto XC2QXB4Qcl_49;}
                      ;
                      XC2QXB4Qcz_50: ;
                      if  ((!(sj_81 == IL64(1)))) {
                        goto XC2QXB4Qcl_49;}
                      ;
                      XC2QXB4Qct_47: ;
                      {
                        if  (k_118 < n_73) {
                          while  (NIM_TRUE) {
                            {
                              NF64 X60Qx_500 = plain_1_plaeghy0s(IL64(13), z_88[((NI64)(j_90 + k_118))], x_180[((NI64)(i_157 + k_118))]);
                              z_88[((NI64)(j_90 + k_118))] = X60Qx_500;
                              k_118 = ((NI64)(k_118 + IL64(1)));}
                            if (!(k_118 < n_73)) break;}}
                        ;
                        XC2QXB4Qlx_51: ;}
                      goto XC2QXB4Qce_48;
                      XC2QXB4Qcl_49: ;
                      {
                        if  (k_118 < n_73) {
                          while  (NIM_TRUE) {
                            {
                              NF64 X60Qx_501 = plain_1_plaeghy0s(IL64(13), z_88[((NI64)(j_90 + ((NI64)(k_118 * sj_81))))], x_180[((NI64)(i_157 + ((NI64)(k_118 * si_91))))]);
                              z_88[((NI64)(j_90 + ((NI64)(k_118 * sj_81))))] = X60Qx_501;
                              k_118 = ((NI64)(k_118 + IL64(1)));}
                            if (!(k_118 < n_73)) break;}}
                        ;
                        XC2QXB4Qlx_53: ;}
                      XC2QXB4Qce_48: ;}
                    XC2QXB4Qce_44: ;
                    atI_11 = ((NI64)(atI_11 + stepI_20));
                    atJ_11 = ((NI64)(atJ_11 + stepJ_20));
                    row_18 = ((NI64)(row_18 + IL64(1)));}
                  if (!(row_18 < rows_27)) break;}}
              ;
              XC2QXB4Qlx_41: ;}
            X60Qx_498 = nextRun_0_bufycwoyy1(w_70);
            if (!(X60Qx_498)) break;}}
        ;
        XC2QXB4Qlx_39: ;}}}
  ;}
N_NOINLINE void rowsLargest_0_Iakw9xi_fol00sf7x1(BinaryOp_0_opsouyxpu op_84, Walk_0_bufycwoyy1* w_71, NI8* x_181, NI8* z_89){
  NI64 X60Qx_502 = len_3_I12oavy1_alg6wab0a((*w_71).outer_0);
  NI64 inner_4 = ((NI64)(X60Qx_502 - IL64(1)));
  NB8 X60Qx_503;
  {
    if  ((!((*w_71).sj_0 == IL64(0)))) {
      {
        goto X60QL_504;}}
    ;
    if  ((!((*w_71).n_0 < ((NI64)IL64(32))))) {
      {
        goto X60QL_504;}}
    ;
    if  ((!(IL64(0) <= inner_4))) {
      {
        goto X60QL_504;}}
    ;
    if  ((!(IL64(0) < (*w_71).runs_0))) {
      {
        goto X60QL_504;}}
    ;
    {
      NI64* X60Qx_506 = getQ_8_Ii9b88kX60Qbody_0_fol00sf7x1((&(*w_71).outer_0), inner_4);
      if  ((!(IL64(4) <= (*X60Qx_506)))) {
        {
          goto X60QL_504;}}
      ;}
    NI64* X60Qx_507 = getQ_8_Ii9b88k_ans73xenm((&(*w_71).sy_0), inner_4);
    X60Qx_503 = (!((*X60Qx_507) == IL64(0)));}
  goto X60QL_505;
  X60QL_504: ;
  X60Qx_503 = NIM_FALSE;
  X60QL_505: ;
  NB8 short_3 = X60Qx_503;
  if  (op_84 == IL64(12)) {
    {
      if  (short_3) {
        {
          NI64 rows_30 = IL64(1);
          NI64 stepI_23 = IL64(0);
          NI64 stepJ_23 = IL64(0);
          takeInnermost_0_bufycwoyy1(w_71, (&rows_30), (&stepI_23), (&stepJ_23));
          NI64 n_76 = (*w_71).n_0;
          NI64 si_94 = (*w_71).si_0;
          NB8 X60Qx_508 = nextRun_0_bufycwoyy1(w_71);
          if  (X60Qx_508) {
            while  (NIM_TRUE) {
              {
                NI64 done_17 = IL64(0);
                if  (done_17 < rows_30) {
                  while  (NIM_TRUE) {
                    {
                      NI64 some_10 = min_3_sysvq0asl(((NI64)IL64(128)), ((NI64)(rows_30 - done_17)));
                      NI64 i_160 = ((NI64)((*w_71).i_0 + ((NI64)(done_17 * stepI_23))));
                      NI64 j_93 = ((NI64)((*w_71).j_0 + ((NI64)(done_17 * stepJ_23))));
                      NI64 k_121 = IL64(0);
                      if  (k_121 < n_76) {
                        while  (NIM_TRUE) {
                          {
                            NI64 from0_10 = ((NI64)(i_160 + ((NI64)(k_121 * si_94))));
                            NI64 r_10 = IL64(0);
                            if  (stepJ_23 == IL64(1)) {
                              {
                                if  (r_10 < some_10) {
                                  while  (NIM_TRUE) {
                                    {
                                      NI8 X60Qx_509 = plain_3_plaeghy0s(IL64(12), z_89[((NI64)(j_93 + r_10))], x_181[((NI64)(from0_10 + ((NI64)(r_10 * stepI_23))))]);
                                      z_89[((NI64)(j_93 + r_10))] = X60Qx_509;
                                      r_10 = ((NI64)(r_10 + IL64(1)));}
                                    if (!(r_10 < some_10)) break;}}
                                ;
                                XC2QXB4Qlx_7: ;}}
                            else {
                              {
                                if  (r_10 < some_10) {
                                  while  (NIM_TRUE) {
                                    {
                                      NI8 X60Qx_510 = plain_3_plaeghy0s(IL64(12), z_89[((NI64)(j_93 + ((NI64)(r_10 * stepJ_23))))], x_181[((NI64)(from0_10 + ((NI64)(r_10 * stepI_23))))]);
                                      z_89[((NI64)(j_93 + ((NI64)(r_10 * stepJ_23))))] = X60Qx_510;
                                      r_10 = ((NI64)(r_10 + IL64(1)));}
                                    if (!(r_10 < some_10)) break;}}
                                ;
                                XC2QXB4Qlx_9: ;}}
                            ;
                            k_121 = ((NI64)(k_121 + IL64(1)));}
                          if (!(k_121 < n_76)) break;}}
                      ;
                      XC2QXB4Qlx_5: ;
                      done_17 = ((NI64)(done_17 + some_10));}
                    if (!(done_17 < rows_30)) break;}}
                ;
                XC2QXB4Qlx_3: ;}
              X60Qx_508 = nextRun_0_bufycwoyy1(w_71);
              if (!(X60Qx_508)) break;}}
          ;
          XC2QXB4Qlx_1: ;
          return;}}
      ;
      {
        NI64 rows_31 = IL64(1);
        NI64 stepI_24 = IL64(0);
        NI64 stepJ_24 = IL64(0);
        takeInnermost_0_bufycwoyy1(w_71, (&rows_31), (&stepI_24), (&stepJ_24));
        NB8 X60Qx_511 = nextRun_0_bufycwoyy1(w_71);
        if  (X60Qx_511) {
          while  (NIM_TRUE) {
            {
              NI64 atI_13 = (*w_71).i_0;
              NI64 atJ_13 = (*w_71).j_0;
              NI64 row_20 = IL64(0);
              if  (row_20 < rows_31) {
                while  (NIM_TRUE) {
                  {
                    if  ((!((*w_71).sj_0 == IL64(0)))) {
                      goto XC2QXB4Qcl_18;}
                    ;
                    XC2QXB4Qcz_19: ;
                    if  ((!((*w_71).si_0 == IL64(1)))) {
                      goto XC2QXB4Qcl_18;}
                    ;
                    XC2QXB4Qct_16: ;
                    {
                      NI8 X60Qx_512 = laneLargest_0_Ih7wjin1_fol00sf7x1(IL64(12), z_89[atJ_13], x_181, atI_13, (*w_71).n_0);
                      z_89[atJ_13] = X60Qx_512;}
                    goto XC2QXB4Qce_17;
                    XC2QXB4Qcl_18: ;
                    {
                      NI64 i_161 = atI_13;
                      NI64 j_94 = atJ_13;
                      NI64 n_77 = (*w_71).n_0;
                      NI64 si_95 = (*w_71).si_0;
                      NI64 sj_83 = (*w_71).sj_0;
                      NI64 k_122 = IL64(0);
                      if  ((!(si_95 == IL64(1)))) {
                        goto XC2QXB4Qcl_22;}
                      ;
                      XC2QXB4Qcz_23: ;
                      if  ((!(sj_83 == IL64(1)))) {
                        goto XC2QXB4Qcl_22;}
                      ;
                      XC2QXB4Qct_20: ;
                      {
                        if  (k_122 < n_77) {
                          while  (NIM_TRUE) {
                            {
                              NI8 X60Qx_513 = plain_3_plaeghy0s(IL64(12), z_89[((NI64)(j_94 + k_122))], x_181[((NI64)(i_161 + k_122))]);
                              z_89[((NI64)(j_94 + k_122))] = X60Qx_513;
                              k_122 = ((NI64)(k_122 + IL64(1)));}
                            if (!(k_122 < n_77)) break;}}
                        ;
                        XC2QXB4Qlx_24: ;}
                      goto XC2QXB4Qce_21;
                      XC2QXB4Qcl_22: ;
                      {
                        if  (k_122 < n_77) {
                          while  (NIM_TRUE) {
                            {
                              NI8 X60Qx_514 = plain_3_plaeghy0s(IL64(12), z_89[((NI64)(j_94 + ((NI64)(k_122 * sj_83))))], x_181[((NI64)(i_161 + ((NI64)(k_122 * si_95))))]);
                              z_89[((NI64)(j_94 + ((NI64)(k_122 * sj_83))))] = X60Qx_514;
                              k_122 = ((NI64)(k_122 + IL64(1)));}
                            if (!(k_122 < n_77)) break;}}
                        ;
                        XC2QXB4Qlx_26: ;}
                      XC2QXB4Qce_21: ;}
                    XC2QXB4Qce_17: ;
                    atI_13 = ((NI64)(atI_13 + stepI_24));
                    atJ_13 = ((NI64)(atJ_13 + stepJ_24));
                    row_20 = ((NI64)(row_20 + IL64(1)));}
                  if (!(row_20 < rows_31)) break;}}
              ;
              XC2QXB4Qlx_14: ;}
            X60Qx_511 = nextRun_0_bufycwoyy1(w_71);
            if (!(X60Qx_511)) break;}}
        ;
        XC2QXB4Qlx_12: ;}}}
  else {
    {
      if  (short_3) {
        {
          NI64 rows_32 = IL64(1);
          NI64 stepI_25 = IL64(0);
          NI64 stepJ_25 = IL64(0);
          takeInnermost_0_bufycwoyy1(w_71, (&rows_32), (&stepI_25), (&stepJ_25));
          NI64 n_78 = (*w_71).n_0;
          NI64 si_96 = (*w_71).si_0;
          NB8 X60Qx_515 = nextRun_0_bufycwoyy1(w_71);
          if  (X60Qx_515) {
            while  (NIM_TRUE) {
              {
                NI64 done_18 = IL64(0);
                if  (done_18 < rows_32) {
                  while  (NIM_TRUE) {
                    {
                      NI64 some_11 = min_3_sysvq0asl(((NI64)IL64(128)), ((NI64)(rows_32 - done_18)));
                      NI64 i_162 = ((NI64)((*w_71).i_0 + ((NI64)(done_18 * stepI_25))));
                      NI64 j_95 = ((NI64)((*w_71).j_0 + ((NI64)(done_18 * stepJ_25))));
                      NI64 k_123 = IL64(0);
                      if  (k_123 < n_78) {
                        while  (NIM_TRUE) {
                          {
                            NI64 from0_11 = ((NI64)(i_162 + ((NI64)(k_123 * si_96))));
                            NI64 r_11 = IL64(0);
                            if  (stepJ_25 == IL64(1)) {
                              {
                                if  (r_11 < some_11) {
                                  while  (NIM_TRUE) {
                                    {
                                      NI8 X60Qx_516 = plain_3_plaeghy0s(IL64(13), z_89[((NI64)(j_95 + r_11))], x_181[((NI64)(from0_11 + ((NI64)(r_11 * stepI_25))))]);
                                      z_89[((NI64)(j_95 + r_11))] = X60Qx_516;
                                      r_11 = ((NI64)(r_11 + IL64(1)));}
                                    if (!(r_11 < some_11)) break;}}
                                ;
                                XC2QXB4Qlx_34: ;}}
                            else {
                              {
                                if  (r_11 < some_11) {
                                  while  (NIM_TRUE) {
                                    {
                                      NI8 X60Qx_517 = plain_3_plaeghy0s(IL64(13), z_89[((NI64)(j_95 + ((NI64)(r_11 * stepJ_25))))], x_181[((NI64)(from0_11 + ((NI64)(r_11 * stepI_25))))]);
                                      z_89[((NI64)(j_95 + ((NI64)(r_11 * stepJ_25))))] = X60Qx_517;
                                      r_11 = ((NI64)(r_11 + IL64(1)));}
                                    if (!(r_11 < some_11)) break;}}
                                ;
                                XC2QXB4Qlx_36: ;}}
                            ;
                            k_123 = ((NI64)(k_123 + IL64(1)));}
                          if (!(k_123 < n_78)) break;}}
                      ;
                      XC2QXB4Qlx_32: ;
                      done_18 = ((NI64)(done_18 + some_11));}
                    if (!(done_18 < rows_32)) break;}}
                ;
                XC2QXB4Qlx_30: ;}
              X60Qx_515 = nextRun_0_bufycwoyy1(w_71);
              if (!(X60Qx_515)) break;}}
          ;
          XC2QXB4Qlx_28: ;
          return;}}
      ;
      {
        NI64 rows_33 = IL64(1);
        NI64 stepI_26 = IL64(0);
        NI64 stepJ_26 = IL64(0);
        takeInnermost_0_bufycwoyy1(w_71, (&rows_33), (&stepI_26), (&stepJ_26));
        NB8 X60Qx_518 = nextRun_0_bufycwoyy1(w_71);
        if  (X60Qx_518) {
          while  (NIM_TRUE) {
            {
              NI64 atI_14 = (*w_71).i_0;
              NI64 atJ_14 = (*w_71).j_0;
              NI64 row_21 = IL64(0);
              if  (row_21 < rows_33) {
                while  (NIM_TRUE) {
                  {
                    if  ((!((*w_71).sj_0 == IL64(0)))) {
                      goto XC2QXB4Qcl_45;}
                    ;
                    XC2QXB4Qcz_46: ;
                    if  ((!((*w_71).si_0 == IL64(1)))) {
                      goto XC2QXB4Qcl_45;}
                    ;
                    XC2QXB4Qct_43: ;
                    {
                      NI8 X60Qx_519 = laneLargest_0_Ih7wjin1_fol00sf7x1(IL64(13), z_89[atJ_14], x_181, atI_14, (*w_71).n_0);
                      z_89[atJ_14] = X60Qx_519;}
                    goto XC2QXB4Qce_44;
                    XC2QXB4Qcl_45: ;
                    {
                      NI64 i_163 = atI_14;
                      NI64 j_96 = atJ_14;
                      NI64 n_79 = (*w_71).n_0;
                      NI64 si_97 = (*w_71).si_0;
                      NI64 sj_84 = (*w_71).sj_0;
                      NI64 k_124 = IL64(0);
                      if  ((!(si_97 == IL64(1)))) {
                        goto XC2QXB4Qcl_49;}
                      ;
                      XC2QXB4Qcz_50: ;
                      if  ((!(sj_84 == IL64(1)))) {
                        goto XC2QXB4Qcl_49;}
                      ;
                      XC2QXB4Qct_47: ;
                      {
                        if  (k_124 < n_79) {
                          while  (NIM_TRUE) {
                            {
                              NI8 X60Qx_520 = plain_3_plaeghy0s(IL64(13), z_89[((NI64)(j_96 + k_124))], x_181[((NI64)(i_163 + k_124))]);
                              z_89[((NI64)(j_96 + k_124))] = X60Qx_520;
                              k_124 = ((NI64)(k_124 + IL64(1)));}
                            if (!(k_124 < n_79)) break;}}
                        ;
                        XC2QXB4Qlx_51: ;}
                      goto XC2QXB4Qce_48;
                      XC2QXB4Qcl_49: ;
                      {
                        if  (k_124 < n_79) {
                          while  (NIM_TRUE) {
                            {
                              NI8 X60Qx_521 = plain_3_plaeghy0s(IL64(13), z_89[((NI64)(j_96 + ((NI64)(k_124 * sj_84))))], x_181[((NI64)(i_163 + ((NI64)(k_124 * si_97))))]);
                              z_89[((NI64)(j_96 + ((NI64)(k_124 * sj_84))))] = X60Qx_521;
                              k_124 = ((NI64)(k_124 + IL64(1)));}
                            if (!(k_124 < n_79)) break;}}
                        ;
                        XC2QXB4Qlx_53: ;}
                      XC2QXB4Qce_48: ;}
                    XC2QXB4Qce_44: ;
                    atI_14 = ((NI64)(atI_14 + stepI_26));
                    atJ_14 = ((NI64)(atJ_14 + stepJ_26));
                    row_21 = ((NI64)(row_21 + IL64(1)));}
                  if (!(row_21 < rows_33)) break;}}
              ;
              XC2QXB4Qlx_41: ;}
            X60Qx_518 = nextRun_0_bufycwoyy1(w_71);
            if (!(X60Qx_518)) break;}}
        ;
        XC2QXB4Qlx_39: ;}}}
  ;}
N_NOINLINE void rowsLargest_0_Ihqfluw1_fol00sf7x1(BinaryOp_0_opsouyxpu op_85, Walk_0_bufycwoyy1* w_72, NI16* x_182, NI16* z_90){
  NI64 X60Qx_522 = len_3_I12oavy1_alg6wab0a((*w_72).outer_0);
  NI64 inner_5 = ((NI64)(X60Qx_522 - IL64(1)));
  NB8 X60Qx_523;
  {
    if  ((!((*w_72).sj_0 == IL64(0)))) {
      {
        goto X60QL_524;}}
    ;
    if  ((!((*w_72).n_0 < ((NI64)IL64(32))))) {
      {
        goto X60QL_524;}}
    ;
    if  ((!(IL64(0) <= inner_5))) {
      {
        goto X60QL_524;}}
    ;
    if  ((!(IL64(0) < (*w_72).runs_0))) {
      {
        goto X60QL_524;}}
    ;
    {
      NI64* X60Qx_526 = getQ_8_Ii9b88kX60Qbody_0_fol00sf7x1((&(*w_72).outer_0), inner_5);
      if  ((!(IL64(4) <= (*X60Qx_526)))) {
        {
          goto X60QL_524;}}
      ;}
    NI64* X60Qx_527 = getQ_8_Ii9b88k_ans73xenm((&(*w_72).sy_0), inner_5);
    X60Qx_523 = (!((*X60Qx_527) == IL64(0)));}
  goto X60QL_525;
  X60QL_524: ;
  X60Qx_523 = NIM_FALSE;
  X60QL_525: ;
  NB8 short_4 = X60Qx_523;
  if  (op_85 == IL64(12)) {
    {
      if  (short_4) {
        {
          NI64 rows_36 = IL64(1);
          NI64 stepI_29 = IL64(0);
          NI64 stepJ_29 = IL64(0);
          takeInnermost_0_bufycwoyy1(w_72, (&rows_36), (&stepI_29), (&stepJ_29));
          NI64 n_82 = (*w_72).n_0;
          NI64 si_100 = (*w_72).si_0;
          NB8 X60Qx_528 = nextRun_0_bufycwoyy1(w_72);
          if  (X60Qx_528) {
            while  (NIM_TRUE) {
              {
                NI64 done_20 = IL64(0);
                if  (done_20 < rows_36) {
                  while  (NIM_TRUE) {
                    {
                      NI64 some_13 = min_3_sysvq0asl(((NI64)IL64(128)), ((NI64)(rows_36 - done_20)));
                      NI64 i_166 = ((NI64)((*w_72).i_0 + ((NI64)(done_20 * stepI_29))));
                      NI64 j_99 = ((NI64)((*w_72).j_0 + ((NI64)(done_20 * stepJ_29))));
                      NI64 k_127 = IL64(0);
                      if  (k_127 < n_82) {
                        while  (NIM_TRUE) {
                          {
                            NI64 from0_13 = ((NI64)(i_166 + ((NI64)(k_127 * si_100))));
                            NI64 r_13 = IL64(0);
                            if  (stepJ_29 == IL64(1)) {
                              {
                                if  (r_13 < some_13) {
                                  while  (NIM_TRUE) {
                                    {
                                      NI16 X60Qx_529 = plain_4_plaeghy0s(IL64(12), z_90[((NI64)(j_99 + r_13))], x_182[((NI64)(from0_13 + ((NI64)(r_13 * stepI_29))))]);
                                      z_90[((NI64)(j_99 + r_13))] = X60Qx_529;
                                      r_13 = ((NI64)(r_13 + IL64(1)));}
                                    if (!(r_13 < some_13)) break;}}
                                ;
                                XC2QXB4Qlx_7: ;}}
                            else {
                              {
                                if  (r_13 < some_13) {
                                  while  (NIM_TRUE) {
                                    {
                                      NI16 X60Qx_530 = plain_4_plaeghy0s(IL64(12), z_90[((NI64)(j_99 + ((NI64)(r_13 * stepJ_29))))], x_182[((NI64)(from0_13 + ((NI64)(r_13 * stepI_29))))]);
                                      z_90[((NI64)(j_99 + ((NI64)(r_13 * stepJ_29))))] = X60Qx_530;
                                      r_13 = ((NI64)(r_13 + IL64(1)));}
                                    if (!(r_13 < some_13)) break;}}
                                ;
                                XC2QXB4Qlx_9: ;}}
                            ;
                            k_127 = ((NI64)(k_127 + IL64(1)));}
                          if (!(k_127 < n_82)) break;}}
                      ;
                      XC2QXB4Qlx_5: ;
                      done_20 = ((NI64)(done_20 + some_13));}
                    if (!(done_20 < rows_36)) break;}}
                ;
                XC2QXB4Qlx_3: ;}
              X60Qx_528 = nextRun_0_bufycwoyy1(w_72);
              if (!(X60Qx_528)) break;}}
          ;
          XC2QXB4Qlx_1: ;
          return;}}
      ;
      {
        NI64 rows_37 = IL64(1);
        NI64 stepI_30 = IL64(0);
        NI64 stepJ_30 = IL64(0);
        takeInnermost_0_bufycwoyy1(w_72, (&rows_37), (&stepI_30), (&stepJ_30));
        NB8 X60Qx_531 = nextRun_0_bufycwoyy1(w_72);
        if  (X60Qx_531) {
          while  (NIM_TRUE) {
            {
              NI64 atI_16 = (*w_72).i_0;
              NI64 atJ_16 = (*w_72).j_0;
              NI64 row_23 = IL64(0);
              if  (row_23 < rows_37) {
                while  (NIM_TRUE) {
                  {
                    if  ((!((*w_72).sj_0 == IL64(0)))) {
                      goto XC2QXB4Qcl_18;}
                    ;
                    XC2QXB4Qcz_19: ;
                    if  ((!((*w_72).si_0 == IL64(1)))) {
                      goto XC2QXB4Qcl_18;}
                    ;
                    XC2QXB4Qct_16: ;
                    {
                      NI16 X60Qx_532 = laneLargest_0_Ixi3z2n1_fol00sf7x1(IL64(12), z_90[atJ_16], x_182, atI_16, (*w_72).n_0);
                      z_90[atJ_16] = X60Qx_532;}
                    goto XC2QXB4Qce_17;
                    XC2QXB4Qcl_18: ;
                    {
                      NI64 i_167 = atI_16;
                      NI64 j_100 = atJ_16;
                      NI64 n_83 = (*w_72).n_0;
                      NI64 si_101 = (*w_72).si_0;
                      NI64 sj_86 = (*w_72).sj_0;
                      NI64 k_128 = IL64(0);
                      if  ((!(si_101 == IL64(1)))) {
                        goto XC2QXB4Qcl_22;}
                      ;
                      XC2QXB4Qcz_23: ;
                      if  ((!(sj_86 == IL64(1)))) {
                        goto XC2QXB4Qcl_22;}
                      ;
                      XC2QXB4Qct_20: ;
                      {
                        if  (k_128 < n_83) {
                          while  (NIM_TRUE) {
                            {
                              NI16 X60Qx_533 = plain_4_plaeghy0s(IL64(12), z_90[((NI64)(j_100 + k_128))], x_182[((NI64)(i_167 + k_128))]);
                              z_90[((NI64)(j_100 + k_128))] = X60Qx_533;
                              k_128 = ((NI64)(k_128 + IL64(1)));}
                            if (!(k_128 < n_83)) break;}}
                        ;
                        XC2QXB4Qlx_24: ;}
                      goto XC2QXB4Qce_21;
                      XC2QXB4Qcl_22: ;
                      {
                        if  (k_128 < n_83) {
                          while  (NIM_TRUE) {
                            {
                              NI16 X60Qx_534 = plain_4_plaeghy0s(IL64(12), z_90[((NI64)(j_100 + ((NI64)(k_128 * sj_86))))], x_182[((NI64)(i_167 + ((NI64)(k_128 * si_101))))]);
                              z_90[((NI64)(j_100 + ((NI64)(k_128 * sj_86))))] = X60Qx_534;
                              k_128 = ((NI64)(k_128 + IL64(1)));}
                            if (!(k_128 < n_83)) break;}}
                        ;
                        XC2QXB4Qlx_26: ;}
                      XC2QXB4Qce_21: ;}
                    XC2QXB4Qce_17: ;
                    atI_16 = ((NI64)(atI_16 + stepI_30));
                    atJ_16 = ((NI64)(atJ_16 + stepJ_30));
                    row_23 = ((NI64)(row_23 + IL64(1)));}
                  if (!(row_23 < rows_37)) break;}}
              ;
              XC2QXB4Qlx_14: ;}
            X60Qx_531 = nextRun_0_bufycwoyy1(w_72);
            if (!(X60Qx_531)) break;}}
        ;
        XC2QXB4Qlx_12: ;}}}
  else {
    {
      if  (short_4) {
        {
          NI64 rows_38 = IL64(1);
          NI64 stepI_31 = IL64(0);
          NI64 stepJ_31 = IL64(0);
          takeInnermost_0_bufycwoyy1(w_72, (&rows_38), (&stepI_31), (&stepJ_31));
          NI64 n_84 = (*w_72).n_0;
          NI64 si_102 = (*w_72).si_0;
          NB8 X60Qx_535 = nextRun_0_bufycwoyy1(w_72);
          if  (X60Qx_535) {
            while  (NIM_TRUE) {
              {
                NI64 done_21 = IL64(0);
                if  (done_21 < rows_38) {
                  while  (NIM_TRUE) {
                    {
                      NI64 some_14 = min_3_sysvq0asl(((NI64)IL64(128)), ((NI64)(rows_38 - done_21)));
                      NI64 i_168 = ((NI64)((*w_72).i_0 + ((NI64)(done_21 * stepI_31))));
                      NI64 j_101 = ((NI64)((*w_72).j_0 + ((NI64)(done_21 * stepJ_31))));
                      NI64 k_129 = IL64(0);
                      if  (k_129 < n_84) {
                        while  (NIM_TRUE) {
                          {
                            NI64 from0_14 = ((NI64)(i_168 + ((NI64)(k_129 * si_102))));
                            NI64 r_14 = IL64(0);
                            if  (stepJ_31 == IL64(1)) {
                              {
                                if  (r_14 < some_14) {
                                  while  (NIM_TRUE) {
                                    {
                                      NI16 X60Qx_536 = plain_4_plaeghy0s(IL64(13), z_90[((NI64)(j_101 + r_14))], x_182[((NI64)(from0_14 + ((NI64)(r_14 * stepI_31))))]);
                                      z_90[((NI64)(j_101 + r_14))] = X60Qx_536;
                                      r_14 = ((NI64)(r_14 + IL64(1)));}
                                    if (!(r_14 < some_14)) break;}}
                                ;
                                XC2QXB4Qlx_34: ;}}
                            else {
                              {
                                if  (r_14 < some_14) {
                                  while  (NIM_TRUE) {
                                    {
                                      NI16 X60Qx_537 = plain_4_plaeghy0s(IL64(13), z_90[((NI64)(j_101 + ((NI64)(r_14 * stepJ_31))))], x_182[((NI64)(from0_14 + ((NI64)(r_14 * stepI_31))))]);
                                      z_90[((NI64)(j_101 + ((NI64)(r_14 * stepJ_31))))] = X60Qx_537;
                                      r_14 = ((NI64)(r_14 + IL64(1)));}
                                    if (!(r_14 < some_14)) break;}}
                                ;
                                XC2QXB4Qlx_36: ;}}
                            ;
                            k_129 = ((NI64)(k_129 + IL64(1)));}
                          if (!(k_129 < n_84)) break;}}
                      ;
                      XC2QXB4Qlx_32: ;
                      done_21 = ((NI64)(done_21 + some_14));}
                    if (!(done_21 < rows_38)) break;}}
                ;
                XC2QXB4Qlx_30: ;}
              X60Qx_535 = nextRun_0_bufycwoyy1(w_72);
              if (!(X60Qx_535)) break;}}
          ;
          XC2QXB4Qlx_28: ;
          return;}}
      ;
      {
        NI64 rows_39 = IL64(1);
        NI64 stepI_32 = IL64(0);
        NI64 stepJ_32 = IL64(0);
        takeInnermost_0_bufycwoyy1(w_72, (&rows_39), (&stepI_32), (&stepJ_32));
        NB8 X60Qx_538 = nextRun_0_bufycwoyy1(w_72);
        if  (X60Qx_538) {
          while  (NIM_TRUE) {
            {
              NI64 atI_17 = (*w_72).i_0;
              NI64 atJ_17 = (*w_72).j_0;
              NI64 row_24 = IL64(0);
              if  (row_24 < rows_39) {
                while  (NIM_TRUE) {
                  {
                    if  ((!((*w_72).sj_0 == IL64(0)))) {
                      goto XC2QXB4Qcl_45;}
                    ;
                    XC2QXB4Qcz_46: ;
                    if  ((!((*w_72).si_0 == IL64(1)))) {
                      goto XC2QXB4Qcl_45;}
                    ;
                    XC2QXB4Qct_43: ;
                    {
                      NI16 X60Qx_539 = laneLargest_0_Ixi3z2n1_fol00sf7x1(IL64(13), z_90[atJ_17], x_182, atI_17, (*w_72).n_0);
                      z_90[atJ_17] = X60Qx_539;}
                    goto XC2QXB4Qce_44;
                    XC2QXB4Qcl_45: ;
                    {
                      NI64 i_169 = atI_17;
                      NI64 j_102 = atJ_17;
                      NI64 n_85 = (*w_72).n_0;
                      NI64 si_103 = (*w_72).si_0;
                      NI64 sj_87 = (*w_72).sj_0;
                      NI64 k_130 = IL64(0);
                      if  ((!(si_103 == IL64(1)))) {
                        goto XC2QXB4Qcl_49;}
                      ;
                      XC2QXB4Qcz_50: ;
                      if  ((!(sj_87 == IL64(1)))) {
                        goto XC2QXB4Qcl_49;}
                      ;
                      XC2QXB4Qct_47: ;
                      {
                        if  (k_130 < n_85) {
                          while  (NIM_TRUE) {
                            {
                              NI16 X60Qx_540 = plain_4_plaeghy0s(IL64(13), z_90[((NI64)(j_102 + k_130))], x_182[((NI64)(i_169 + k_130))]);
                              z_90[((NI64)(j_102 + k_130))] = X60Qx_540;
                              k_130 = ((NI64)(k_130 + IL64(1)));}
                            if (!(k_130 < n_85)) break;}}
                        ;
                        XC2QXB4Qlx_51: ;}
                      goto XC2QXB4Qce_48;
                      XC2QXB4Qcl_49: ;
                      {
                        if  (k_130 < n_85) {
                          while  (NIM_TRUE) {
                            {
                              NI16 X60Qx_541 = plain_4_plaeghy0s(IL64(13), z_90[((NI64)(j_102 + ((NI64)(k_130 * sj_87))))], x_182[((NI64)(i_169 + ((NI64)(k_130 * si_103))))]);
                              z_90[((NI64)(j_102 + ((NI64)(k_130 * sj_87))))] = X60Qx_541;
                              k_130 = ((NI64)(k_130 + IL64(1)));}
                            if (!(k_130 < n_85)) break;}}
                        ;
                        XC2QXB4Qlx_53: ;}
                      XC2QXB4Qce_48: ;}
                    XC2QXB4Qce_44: ;
                    atI_17 = ((NI64)(atI_17 + stepI_32));
                    atJ_17 = ((NI64)(atJ_17 + stepJ_32));
                    row_24 = ((NI64)(row_24 + IL64(1)));}
                  if (!(row_24 < rows_39)) break;}}
              ;
              XC2QXB4Qlx_41: ;}
            X60Qx_538 = nextRun_0_bufycwoyy1(w_72);
            if (!(X60Qx_538)) break;}}
        ;
        XC2QXB4Qlx_39: ;}}}
  ;}
N_NOINLINE void rowsLargest_0_Iaa3ys61_fol00sf7x1(BinaryOp_0_opsouyxpu op_86, Walk_0_bufycwoyy1* w_73, NI32* x_183, NI32* z_91){
  NI64 X60Qx_542 = len_3_I12oavy1_alg6wab0a((*w_73).outer_0);
  NI64 inner_6 = ((NI64)(X60Qx_542 - IL64(1)));
  NB8 X60Qx_543;
  {
    if  ((!((*w_73).sj_0 == IL64(0)))) {
      {
        goto X60QL_544;}}
    ;
    if  ((!((*w_73).n_0 < ((NI64)IL64(32))))) {
      {
        goto X60QL_544;}}
    ;
    if  ((!(IL64(0) <= inner_6))) {
      {
        goto X60QL_544;}}
    ;
    if  ((!(IL64(0) < (*w_73).runs_0))) {
      {
        goto X60QL_544;}}
    ;
    {
      NI64* X60Qx_546 = getQ_8_Ii9b88kX60Qbody_0_fol00sf7x1((&(*w_73).outer_0), inner_6);
      if  ((!(IL64(4) <= (*X60Qx_546)))) {
        {
          goto X60QL_544;}}
      ;}
    NI64* X60Qx_547 = getQ_8_Ii9b88k_ans73xenm((&(*w_73).sy_0), inner_6);
    X60Qx_543 = (!((*X60Qx_547) == IL64(0)));}
  goto X60QL_545;
  X60QL_544: ;
  X60Qx_543 = NIM_FALSE;
  X60QL_545: ;
  NB8 short_5 = X60Qx_543;
  if  (op_86 == IL64(12)) {
    {
      if  (short_5) {
        {
          NI64 rows_42 = IL64(1);
          NI64 stepI_35 = IL64(0);
          NI64 stepJ_35 = IL64(0);
          takeInnermost_0_bufycwoyy1(w_73, (&rows_42), (&stepI_35), (&stepJ_35));
          NI64 n_88 = (*w_73).n_0;
          NI64 si_106 = (*w_73).si_0;
          NB8 X60Qx_548 = nextRun_0_bufycwoyy1(w_73);
          if  (X60Qx_548) {
            while  (NIM_TRUE) {
              {
                NI64 done_23 = IL64(0);
                if  (done_23 < rows_42) {
                  while  (NIM_TRUE) {
                    {
                      NI64 some_16 = min_3_sysvq0asl(((NI64)IL64(128)), ((NI64)(rows_42 - done_23)));
                      NI64 i_172 = ((NI64)((*w_73).i_0 + ((NI64)(done_23 * stepI_35))));
                      NI64 j_105 = ((NI64)((*w_73).j_0 + ((NI64)(done_23 * stepJ_35))));
                      NI64 k_133 = IL64(0);
                      if  (k_133 < n_88) {
                        while  (NIM_TRUE) {
                          {
                            NI64 from0_16 = ((NI64)(i_172 + ((NI64)(k_133 * si_106))));
                            NI64 r_16 = IL64(0);
                            if  (stepJ_35 == IL64(1)) {
                              {
                                if  (r_16 < some_16) {
                                  while  (NIM_TRUE) {
                                    {
                                      NI32 X60Qx_549 = plain_5_plaeghy0s(IL64(12), z_91[((NI64)(j_105 + r_16))], x_183[((NI64)(from0_16 + ((NI64)(r_16 * stepI_35))))]);
                                      z_91[((NI64)(j_105 + r_16))] = X60Qx_549;
                                      r_16 = ((NI64)(r_16 + IL64(1)));}
                                    if (!(r_16 < some_16)) break;}}
                                ;
                                XC2QXB4Qlx_7: ;}}
                            else {
                              {
                                if  (r_16 < some_16) {
                                  while  (NIM_TRUE) {
                                    {
                                      NI32 X60Qx_550 = plain_5_plaeghy0s(IL64(12), z_91[((NI64)(j_105 + ((NI64)(r_16 * stepJ_35))))], x_183[((NI64)(from0_16 + ((NI64)(r_16 * stepI_35))))]);
                                      z_91[((NI64)(j_105 + ((NI64)(r_16 * stepJ_35))))] = X60Qx_550;
                                      r_16 = ((NI64)(r_16 + IL64(1)));}
                                    if (!(r_16 < some_16)) break;}}
                                ;
                                XC2QXB4Qlx_9: ;}}
                            ;
                            k_133 = ((NI64)(k_133 + IL64(1)));}
                          if (!(k_133 < n_88)) break;}}
                      ;
                      XC2QXB4Qlx_5: ;
                      done_23 = ((NI64)(done_23 + some_16));}
                    if (!(done_23 < rows_42)) break;}}
                ;
                XC2QXB4Qlx_3: ;}
              X60Qx_548 = nextRun_0_bufycwoyy1(w_73);
              if (!(X60Qx_548)) break;}}
          ;
          XC2QXB4Qlx_1: ;
          return;}}
      ;
      {
        NI64 rows_43 = IL64(1);
        NI64 stepI_36 = IL64(0);
        NI64 stepJ_36 = IL64(0);
        takeInnermost_0_bufycwoyy1(w_73, (&rows_43), (&stepI_36), (&stepJ_36));
        NB8 X60Qx_551 = nextRun_0_bufycwoyy1(w_73);
        if  (X60Qx_551) {
          while  (NIM_TRUE) {
            {
              NI64 atI_19 = (*w_73).i_0;
              NI64 atJ_19 = (*w_73).j_0;
              NI64 row_26 = IL64(0);
              if  (row_26 < rows_43) {
                while  (NIM_TRUE) {
                  {
                    if  ((!((*w_73).sj_0 == IL64(0)))) {
                      goto XC2QXB4Qcl_18;}
                    ;
                    XC2QXB4Qcz_19: ;
                    if  ((!((*w_73).si_0 == IL64(1)))) {
                      goto XC2QXB4Qcl_18;}
                    ;
                    XC2QXB4Qct_16: ;
                    {
                      NI32 X60Qx_552 = laneLargest_0_Izgdnj9_fol00sf7x1(IL64(12), z_91[atJ_19], x_183, atI_19, (*w_73).n_0);
                      z_91[atJ_19] = X60Qx_552;}
                    goto XC2QXB4Qce_17;
                    XC2QXB4Qcl_18: ;
                    {
                      NI64 i_173 = atI_19;
                      NI64 j_106 = atJ_19;
                      NI64 n_89 = (*w_73).n_0;
                      NI64 si_107 = (*w_73).si_0;
                      NI64 sj_89 = (*w_73).sj_0;
                      NI64 k_134 = IL64(0);
                      if  ((!(si_107 == IL64(1)))) {
                        goto XC2QXB4Qcl_22;}
                      ;
                      XC2QXB4Qcz_23: ;
                      if  ((!(sj_89 == IL64(1)))) {
                        goto XC2QXB4Qcl_22;}
                      ;
                      XC2QXB4Qct_20: ;
                      {
                        if  (k_134 < n_89) {
                          while  (NIM_TRUE) {
                            {
                              NI32 X60Qx_553 = plain_5_plaeghy0s(IL64(12), z_91[((NI64)(j_106 + k_134))], x_183[((NI64)(i_173 + k_134))]);
                              z_91[((NI64)(j_106 + k_134))] = X60Qx_553;
                              k_134 = ((NI64)(k_134 + IL64(1)));}
                            if (!(k_134 < n_89)) break;}}
                        ;
                        XC2QXB4Qlx_24: ;}
                      goto XC2QXB4Qce_21;
                      XC2QXB4Qcl_22: ;
                      {
                        if  (k_134 < n_89) {
                          while  (NIM_TRUE) {
                            {
                              NI32 X60Qx_554 = plain_5_plaeghy0s(IL64(12), z_91[((NI64)(j_106 + ((NI64)(k_134 * sj_89))))], x_183[((NI64)(i_173 + ((NI64)(k_134 * si_107))))]);
                              z_91[((NI64)(j_106 + ((NI64)(k_134 * sj_89))))] = X60Qx_554;
                              k_134 = ((NI64)(k_134 + IL64(1)));}
                            if (!(k_134 < n_89)) break;}}
                        ;
                        XC2QXB4Qlx_26: ;}
                      XC2QXB4Qce_21: ;}
                    XC2QXB4Qce_17: ;
                    atI_19 = ((NI64)(atI_19 + stepI_36));
                    atJ_19 = ((NI64)(atJ_19 + stepJ_36));
                    row_26 = ((NI64)(row_26 + IL64(1)));}
                  if (!(row_26 < rows_43)) break;}}
              ;
              XC2QXB4Qlx_14: ;}
            X60Qx_551 = nextRun_0_bufycwoyy1(w_73);
            if (!(X60Qx_551)) break;}}
        ;
        XC2QXB4Qlx_12: ;}}}
  else {
    {
      if  (short_5) {
        {
          NI64 rows_44 = IL64(1);
          NI64 stepI_37 = IL64(0);
          NI64 stepJ_37 = IL64(0);
          takeInnermost_0_bufycwoyy1(w_73, (&rows_44), (&stepI_37), (&stepJ_37));
          NI64 n_90 = (*w_73).n_0;
          NI64 si_108 = (*w_73).si_0;
          NB8 X60Qx_555 = nextRun_0_bufycwoyy1(w_73);
          if  (X60Qx_555) {
            while  (NIM_TRUE) {
              {
                NI64 done_24 = IL64(0);
                if  (done_24 < rows_44) {
                  while  (NIM_TRUE) {
                    {
                      NI64 some_17 = min_3_sysvq0asl(((NI64)IL64(128)), ((NI64)(rows_44 - done_24)));
                      NI64 i_174 = ((NI64)((*w_73).i_0 + ((NI64)(done_24 * stepI_37))));
                      NI64 j_107 = ((NI64)((*w_73).j_0 + ((NI64)(done_24 * stepJ_37))));
                      NI64 k_135 = IL64(0);
                      if  (k_135 < n_90) {
                        while  (NIM_TRUE) {
                          {
                            NI64 from0_17 = ((NI64)(i_174 + ((NI64)(k_135 * si_108))));
                            NI64 r_17 = IL64(0);
                            if  (stepJ_37 == IL64(1)) {
                              {
                                if  (r_17 < some_17) {
                                  while  (NIM_TRUE) {
                                    {
                                      NI32 X60Qx_556 = plain_5_plaeghy0s(IL64(13), z_91[((NI64)(j_107 + r_17))], x_183[((NI64)(from0_17 + ((NI64)(r_17 * stepI_37))))]);
                                      z_91[((NI64)(j_107 + r_17))] = X60Qx_556;
                                      r_17 = ((NI64)(r_17 + IL64(1)));}
                                    if (!(r_17 < some_17)) break;}}
                                ;
                                XC2QXB4Qlx_34: ;}}
                            else {
                              {
                                if  (r_17 < some_17) {
                                  while  (NIM_TRUE) {
                                    {
                                      NI32 X60Qx_557 = plain_5_plaeghy0s(IL64(13), z_91[((NI64)(j_107 + ((NI64)(r_17 * stepJ_37))))], x_183[((NI64)(from0_17 + ((NI64)(r_17 * stepI_37))))]);
                                      z_91[((NI64)(j_107 + ((NI64)(r_17 * stepJ_37))))] = X60Qx_557;
                                      r_17 = ((NI64)(r_17 + IL64(1)));}
                                    if (!(r_17 < some_17)) break;}}
                                ;
                                XC2QXB4Qlx_36: ;}}
                            ;
                            k_135 = ((NI64)(k_135 + IL64(1)));}
                          if (!(k_135 < n_90)) break;}}
                      ;
                      XC2QXB4Qlx_32: ;
                      done_24 = ((NI64)(done_24 + some_17));}
                    if (!(done_24 < rows_44)) break;}}
                ;
                XC2QXB4Qlx_30: ;}
              X60Qx_555 = nextRun_0_bufycwoyy1(w_73);
              if (!(X60Qx_555)) break;}}
          ;
          XC2QXB4Qlx_28: ;
          return;}}
      ;
      {
        NI64 rows_45 = IL64(1);
        NI64 stepI_38 = IL64(0);
        NI64 stepJ_38 = IL64(0);
        takeInnermost_0_bufycwoyy1(w_73, (&rows_45), (&stepI_38), (&stepJ_38));
        NB8 X60Qx_558 = nextRun_0_bufycwoyy1(w_73);
        if  (X60Qx_558) {
          while  (NIM_TRUE) {
            {
              NI64 atI_20 = (*w_73).i_0;
              NI64 atJ_20 = (*w_73).j_0;
              NI64 row_27 = IL64(0);
              if  (row_27 < rows_45) {
                while  (NIM_TRUE) {
                  {
                    if  ((!((*w_73).sj_0 == IL64(0)))) {
                      goto XC2QXB4Qcl_45;}
                    ;
                    XC2QXB4Qcz_46: ;
                    if  ((!((*w_73).si_0 == IL64(1)))) {
                      goto XC2QXB4Qcl_45;}
                    ;
                    XC2QXB4Qct_43: ;
                    {
                      NI32 X60Qx_559 = laneLargest_0_Izgdnj9_fol00sf7x1(IL64(13), z_91[atJ_20], x_183, atI_20, (*w_73).n_0);
                      z_91[atJ_20] = X60Qx_559;}
                    goto XC2QXB4Qce_44;
                    XC2QXB4Qcl_45: ;
                    {
                      NI64 i_175 = atI_20;
                      NI64 j_108 = atJ_20;
                      NI64 n_91 = (*w_73).n_0;
                      NI64 si_109 = (*w_73).si_0;
                      NI64 sj_90 = (*w_73).sj_0;
                      NI64 k_136 = IL64(0);
                      if  ((!(si_109 == IL64(1)))) {
                        goto XC2QXB4Qcl_49;}
                      ;
                      XC2QXB4Qcz_50: ;
                      if  ((!(sj_90 == IL64(1)))) {
                        goto XC2QXB4Qcl_49;}
                      ;
                      XC2QXB4Qct_47: ;
                      {
                        if  (k_136 < n_91) {
                          while  (NIM_TRUE) {
                            {
                              NI32 X60Qx_560 = plain_5_plaeghy0s(IL64(13), z_91[((NI64)(j_108 + k_136))], x_183[((NI64)(i_175 + k_136))]);
                              z_91[((NI64)(j_108 + k_136))] = X60Qx_560;
                              k_136 = ((NI64)(k_136 + IL64(1)));}
                            if (!(k_136 < n_91)) break;}}
                        ;
                        XC2QXB4Qlx_51: ;}
                      goto XC2QXB4Qce_48;
                      XC2QXB4Qcl_49: ;
                      {
                        if  (k_136 < n_91) {
                          while  (NIM_TRUE) {
                            {
                              NI32 X60Qx_561 = plain_5_plaeghy0s(IL64(13), z_91[((NI64)(j_108 + ((NI64)(k_136 * sj_90))))], x_183[((NI64)(i_175 + ((NI64)(k_136 * si_109))))]);
                              z_91[((NI64)(j_108 + ((NI64)(k_136 * sj_90))))] = X60Qx_561;
                              k_136 = ((NI64)(k_136 + IL64(1)));}
                            if (!(k_136 < n_91)) break;}}
                        ;
                        XC2QXB4Qlx_53: ;}
                      XC2QXB4Qce_48: ;}
                    XC2QXB4Qce_44: ;
                    atI_20 = ((NI64)(atI_20 + stepI_38));
                    atJ_20 = ((NI64)(atJ_20 + stepJ_38));
                    row_27 = ((NI64)(row_27 + IL64(1)));}
                  if (!(row_27 < rows_45)) break;}}
              ;
              XC2QXB4Qlx_41: ;}
            X60Qx_558 = nextRun_0_bufycwoyy1(w_73);
            if (!(X60Qx_558)) break;}}
        ;
        XC2QXB4Qlx_39: ;}}}
  ;}
N_NOINLINE void rowsLargest_0_Ir72sna1_fol00sf7x1(BinaryOp_0_opsouyxpu op_87, Walk_0_bufycwoyy1* w_74, NI64* x_184, NI64* z_92){
  NI64 X60Qx_562 = len_3_I12oavy1_alg6wab0a((*w_74).outer_0);
  NI64 inner_7 = ((NI64)(X60Qx_562 - IL64(1)));
  NB8 X60Qx_563;
  {
    if  ((!((*w_74).sj_0 == IL64(0)))) {
      {
        goto X60QL_564;}}
    ;
    if  ((!((*w_74).n_0 < ((NI64)IL64(32))))) {
      {
        goto X60QL_564;}}
    ;
    if  ((!(IL64(0) <= inner_7))) {
      {
        goto X60QL_564;}}
    ;
    if  ((!(IL64(0) < (*w_74).runs_0))) {
      {
        goto X60QL_564;}}
    ;
    {
      NI64* X60Qx_566 = getQ_8_Ii9b88kX60Qbody_0_fol00sf7x1((&(*w_74).outer_0), inner_7);
      if  ((!(IL64(4) <= (*X60Qx_566)))) {
        {
          goto X60QL_564;}}
      ;}
    NI64* X60Qx_567 = getQ_8_Ii9b88k_ans73xenm((&(*w_74).sy_0), inner_7);
    X60Qx_563 = (!((*X60Qx_567) == IL64(0)));}
  goto X60QL_565;
  X60QL_564: ;
  X60Qx_563 = NIM_FALSE;
  X60QL_565: ;
  NB8 short_6 = X60Qx_563;
  if  (op_87 == IL64(12)) {
    {
      if  (short_6) {
        {
          NI64 rows_48 = IL64(1);
          NI64 stepI_41 = IL64(0);
          NI64 stepJ_41 = IL64(0);
          takeInnermost_0_bufycwoyy1(w_74, (&rows_48), (&stepI_41), (&stepJ_41));
          NI64 n_94 = (*w_74).n_0;
          NI64 si_112 = (*w_74).si_0;
          NB8 X60Qx_568 = nextRun_0_bufycwoyy1(w_74);
          if  (X60Qx_568) {
            while  (NIM_TRUE) {
              {
                NI64 done_26 = IL64(0);
                if  (done_26 < rows_48) {
                  while  (NIM_TRUE) {
                    {
                      NI64 some_19 = min_3_sysvq0asl(((NI64)IL64(128)), ((NI64)(rows_48 - done_26)));
                      NI64 i_178 = ((NI64)((*w_74).i_0 + ((NI64)(done_26 * stepI_41))));
                      NI64 j_111 = ((NI64)((*w_74).j_0 + ((NI64)(done_26 * stepJ_41))));
                      NI64 k_139 = IL64(0);
                      if  (k_139 < n_94) {
                        while  (NIM_TRUE) {
                          {
                            NI64 from0_19 = ((NI64)(i_178 + ((NI64)(k_139 * si_112))));
                            NI64 r_19 = IL64(0);
                            if  (stepJ_41 == IL64(1)) {
                              {
                                if  (r_19 < some_19) {
                                  while  (NIM_TRUE) {
                                    {
                                      NI64 X60Qx_569 = plain_6_plaeghy0s(IL64(12), z_92[((NI64)(j_111 + r_19))], x_184[((NI64)(from0_19 + ((NI64)(r_19 * stepI_41))))]);
                                      z_92[((NI64)(j_111 + r_19))] = X60Qx_569;
                                      r_19 = ((NI64)(r_19 + IL64(1)));}
                                    if (!(r_19 < some_19)) break;}}
                                ;
                                XC2QXB4Qlx_7: ;}}
                            else {
                              {
                                if  (r_19 < some_19) {
                                  while  (NIM_TRUE) {
                                    {
                                      NI64 X60Qx_570 = plain_6_plaeghy0s(IL64(12), z_92[((NI64)(j_111 + ((NI64)(r_19 * stepJ_41))))], x_184[((NI64)(from0_19 + ((NI64)(r_19 * stepI_41))))]);
                                      z_92[((NI64)(j_111 + ((NI64)(r_19 * stepJ_41))))] = X60Qx_570;
                                      r_19 = ((NI64)(r_19 + IL64(1)));}
                                    if (!(r_19 < some_19)) break;}}
                                ;
                                XC2QXB4Qlx_9: ;}}
                            ;
                            k_139 = ((NI64)(k_139 + IL64(1)));}
                          if (!(k_139 < n_94)) break;}}
                      ;
                      XC2QXB4Qlx_5: ;
                      done_26 = ((NI64)(done_26 + some_19));}
                    if (!(done_26 < rows_48)) break;}}
                ;
                XC2QXB4Qlx_3: ;}
              X60Qx_568 = nextRun_0_bufycwoyy1(w_74);
              if (!(X60Qx_568)) break;}}
          ;
          XC2QXB4Qlx_1: ;
          return;}}
      ;
      {
        NI64 rows_49 = IL64(1);
        NI64 stepI_42 = IL64(0);
        NI64 stepJ_42 = IL64(0);
        takeInnermost_0_bufycwoyy1(w_74, (&rows_49), (&stepI_42), (&stepJ_42));
        NB8 X60Qx_571 = nextRun_0_bufycwoyy1(w_74);
        if  (X60Qx_571) {
          while  (NIM_TRUE) {
            {
              NI64 atI_22 = (*w_74).i_0;
              NI64 atJ_22 = (*w_74).j_0;
              NI64 row_29 = IL64(0);
              if  (row_29 < rows_49) {
                while  (NIM_TRUE) {
                  {
                    if  ((!((*w_74).sj_0 == IL64(0)))) {
                      goto XC2QXB4Qcl_18;}
                    ;
                    XC2QXB4Qcz_19: ;
                    if  ((!((*w_74).si_0 == IL64(1)))) {
                      goto XC2QXB4Qcl_18;}
                    ;
                    XC2QXB4Qct_16: ;
                    {
                      NI64 X60Qx_572 = laneLargest_0_I4izvzj_fol00sf7x1(IL64(12), z_92[atJ_22], x_184, atI_22, (*w_74).n_0);
                      z_92[atJ_22] = X60Qx_572;}
                    goto XC2QXB4Qce_17;
                    XC2QXB4Qcl_18: ;
                    {
                      NI64 i_179 = atI_22;
                      NI64 j_112 = atJ_22;
                      NI64 n_95 = (*w_74).n_0;
                      NI64 si_113 = (*w_74).si_0;
                      NI64 sj_92 = (*w_74).sj_0;
                      NI64 k_140 = IL64(0);
                      if  ((!(si_113 == IL64(1)))) {
                        goto XC2QXB4Qcl_22;}
                      ;
                      XC2QXB4Qcz_23: ;
                      if  ((!(sj_92 == IL64(1)))) {
                        goto XC2QXB4Qcl_22;}
                      ;
                      XC2QXB4Qct_20: ;
                      {
                        if  (k_140 < n_95) {
                          while  (NIM_TRUE) {
                            {
                              NI64 X60Qx_573 = plain_6_plaeghy0s(IL64(12), z_92[((NI64)(j_112 + k_140))], x_184[((NI64)(i_179 + k_140))]);
                              z_92[((NI64)(j_112 + k_140))] = X60Qx_573;
                              k_140 = ((NI64)(k_140 + IL64(1)));}
                            if (!(k_140 < n_95)) break;}}
                        ;
                        XC2QXB4Qlx_24: ;}
                      goto XC2QXB4Qce_21;
                      XC2QXB4Qcl_22: ;
                      {
                        if  (k_140 < n_95) {
                          while  (NIM_TRUE) {
                            {
                              NI64 X60Qx_574 = plain_6_plaeghy0s(IL64(12), z_92[((NI64)(j_112 + ((NI64)(k_140 * sj_92))))], x_184[((NI64)(i_179 + ((NI64)(k_140 * si_113))))]);
                              z_92[((NI64)(j_112 + ((NI64)(k_140 * sj_92))))] = X60Qx_574;
                              k_140 = ((NI64)(k_140 + IL64(1)));}
                            if (!(k_140 < n_95)) break;}}
                        ;
                        XC2QXB4Qlx_26: ;}
                      XC2QXB4Qce_21: ;}
                    XC2QXB4Qce_17: ;
                    atI_22 = ((NI64)(atI_22 + stepI_42));
                    atJ_22 = ((NI64)(atJ_22 + stepJ_42));
                    row_29 = ((NI64)(row_29 + IL64(1)));}
                  if (!(row_29 < rows_49)) break;}}
              ;
              XC2QXB4Qlx_14: ;}
            X60Qx_571 = nextRun_0_bufycwoyy1(w_74);
            if (!(X60Qx_571)) break;}}
        ;
        XC2QXB4Qlx_12: ;}}}
  else {
    {
      if  (short_6) {
        {
          NI64 rows_50 = IL64(1);
          NI64 stepI_43 = IL64(0);
          NI64 stepJ_43 = IL64(0);
          takeInnermost_0_bufycwoyy1(w_74, (&rows_50), (&stepI_43), (&stepJ_43));
          NI64 n_96 = (*w_74).n_0;
          NI64 si_114 = (*w_74).si_0;
          NB8 X60Qx_575 = nextRun_0_bufycwoyy1(w_74);
          if  (X60Qx_575) {
            while  (NIM_TRUE) {
              {
                NI64 done_27 = IL64(0);
                if  (done_27 < rows_50) {
                  while  (NIM_TRUE) {
                    {
                      NI64 some_20 = min_3_sysvq0asl(((NI64)IL64(128)), ((NI64)(rows_50 - done_27)));
                      NI64 i_180 = ((NI64)((*w_74).i_0 + ((NI64)(done_27 * stepI_43))));
                      NI64 j_113 = ((NI64)((*w_74).j_0 + ((NI64)(done_27 * stepJ_43))));
                      NI64 k_141 = IL64(0);
                      if  (k_141 < n_96) {
                        while  (NIM_TRUE) {
                          {
                            NI64 from0_20 = ((NI64)(i_180 + ((NI64)(k_141 * si_114))));
                            NI64 r_20 = IL64(0);
                            if  (stepJ_43 == IL64(1)) {
                              {
                                if  (r_20 < some_20) {
                                  while  (NIM_TRUE) {
                                    {
                                      NI64 X60Qx_576 = plain_6_plaeghy0s(IL64(13), z_92[((NI64)(j_113 + r_20))], x_184[((NI64)(from0_20 + ((NI64)(r_20 * stepI_43))))]);
                                      z_92[((NI64)(j_113 + r_20))] = X60Qx_576;
                                      r_20 = ((NI64)(r_20 + IL64(1)));}
                                    if (!(r_20 < some_20)) break;}}
                                ;
                                XC2QXB4Qlx_34: ;}}
                            else {
                              {
                                if  (r_20 < some_20) {
                                  while  (NIM_TRUE) {
                                    {
                                      NI64 X60Qx_577 = plain_6_plaeghy0s(IL64(13), z_92[((NI64)(j_113 + ((NI64)(r_20 * stepJ_43))))], x_184[((NI64)(from0_20 + ((NI64)(r_20 * stepI_43))))]);
                                      z_92[((NI64)(j_113 + ((NI64)(r_20 * stepJ_43))))] = X60Qx_577;
                                      r_20 = ((NI64)(r_20 + IL64(1)));}
                                    if (!(r_20 < some_20)) break;}}
                                ;
                                XC2QXB4Qlx_36: ;}}
                            ;
                            k_141 = ((NI64)(k_141 + IL64(1)));}
                          if (!(k_141 < n_96)) break;}}
                      ;
                      XC2QXB4Qlx_32: ;
                      done_27 = ((NI64)(done_27 + some_20));}
                    if (!(done_27 < rows_50)) break;}}
                ;
                XC2QXB4Qlx_30: ;}
              X60Qx_575 = nextRun_0_bufycwoyy1(w_74);
              if (!(X60Qx_575)) break;}}
          ;
          XC2QXB4Qlx_28: ;
          return;}}
      ;
      {
        NI64 rows_51 = IL64(1);
        NI64 stepI_44 = IL64(0);
        NI64 stepJ_44 = IL64(0);
        takeInnermost_0_bufycwoyy1(w_74, (&rows_51), (&stepI_44), (&stepJ_44));
        NB8 X60Qx_578 = nextRun_0_bufycwoyy1(w_74);
        if  (X60Qx_578) {
          while  (NIM_TRUE) {
            {
              NI64 atI_23 = (*w_74).i_0;
              NI64 atJ_23 = (*w_74).j_0;
              NI64 row_30 = IL64(0);
              if  (row_30 < rows_51) {
                while  (NIM_TRUE) {
                  {
                    if  ((!((*w_74).sj_0 == IL64(0)))) {
                      goto XC2QXB4Qcl_45;}
                    ;
                    XC2QXB4Qcz_46: ;
                    if  ((!((*w_74).si_0 == IL64(1)))) {
                      goto XC2QXB4Qcl_45;}
                    ;
                    XC2QXB4Qct_43: ;
                    {
                      NI64 X60Qx_579 = laneLargest_0_I4izvzj_fol00sf7x1(IL64(13), z_92[atJ_23], x_184, atI_23, (*w_74).n_0);
                      z_92[atJ_23] = X60Qx_579;}
                    goto XC2QXB4Qce_44;
                    XC2QXB4Qcl_45: ;
                    {
                      NI64 i_181 = atI_23;
                      NI64 j_114 = atJ_23;
                      NI64 n_97 = (*w_74).n_0;
                      NI64 si_115 = (*w_74).si_0;
                      NI64 sj_93 = (*w_74).sj_0;
                      NI64 k_142 = IL64(0);
                      if  ((!(si_115 == IL64(1)))) {
                        goto XC2QXB4Qcl_49;}
                      ;
                      XC2QXB4Qcz_50: ;
                      if  ((!(sj_93 == IL64(1)))) {
                        goto XC2QXB4Qcl_49;}
                      ;
                      XC2QXB4Qct_47: ;
                      {
                        if  (k_142 < n_97) {
                          while  (NIM_TRUE) {
                            {
                              NI64 X60Qx_580 = plain_6_plaeghy0s(IL64(13), z_92[((NI64)(j_114 + k_142))], x_184[((NI64)(i_181 + k_142))]);
                              z_92[((NI64)(j_114 + k_142))] = X60Qx_580;
                              k_142 = ((NI64)(k_142 + IL64(1)));}
                            if (!(k_142 < n_97)) break;}}
                        ;
                        XC2QXB4Qlx_51: ;}
                      goto XC2QXB4Qce_48;
                      XC2QXB4Qcl_49: ;
                      {
                        if  (k_142 < n_97) {
                          while  (NIM_TRUE) {
                            {
                              NI64 X60Qx_581 = plain_6_plaeghy0s(IL64(13), z_92[((NI64)(j_114 + ((NI64)(k_142 * sj_93))))], x_184[((NI64)(i_181 + ((NI64)(k_142 * si_115))))]);
                              z_92[((NI64)(j_114 + ((NI64)(k_142 * sj_93))))] = X60Qx_581;
                              k_142 = ((NI64)(k_142 + IL64(1)));}
                            if (!(k_142 < n_97)) break;}}
                        ;
                        XC2QXB4Qlx_53: ;}
                      XC2QXB4Qce_48: ;}
                    XC2QXB4Qce_44: ;
                    atI_23 = ((NI64)(atI_23 + stepI_44));
                    atJ_23 = ((NI64)(atJ_23 + stepJ_44));
                    row_30 = ((NI64)(row_30 + IL64(1)));}
                  if (!(row_30 < rows_51)) break;}}
              ;
              XC2QXB4Qlx_41: ;}
            X60Qx_578 = nextRun_0_bufycwoyy1(w_74);
            if (!(X60Qx_578)) break;}}
        ;
        XC2QXB4Qlx_39: ;}}}
  ;}
N_NOINLINE void rowsLargest_0_Ibf22sd_fol00sf7x1(BinaryOp_0_opsouyxpu op_88, Walk_0_bufycwoyy1* w_75, NU8* x_185, NU8* z_93){
  NI64 X60Qx_582 = len_3_I12oavy1_alg6wab0a((*w_75).outer_0);
  NI64 inner_8 = ((NI64)(X60Qx_582 - IL64(1)));
  NB8 X60Qx_583;
  {
    if  ((!((*w_75).sj_0 == IL64(0)))) {
      {
        goto X60QL_584;}}
    ;
    if  ((!((*w_75).n_0 < ((NI64)IL64(32))))) {
      {
        goto X60QL_584;}}
    ;
    if  ((!(IL64(0) <= inner_8))) {
      {
        goto X60QL_584;}}
    ;
    if  ((!(IL64(0) < (*w_75).runs_0))) {
      {
        goto X60QL_584;}}
    ;
    {
      NI64* X60Qx_586 = getQ_8_Ii9b88kX60Qbody_0_fol00sf7x1((&(*w_75).outer_0), inner_8);
      if  ((!(IL64(4) <= (*X60Qx_586)))) {
        {
          goto X60QL_584;}}
      ;}
    NI64* X60Qx_587 = getQ_8_Ii9b88k_ans73xenm((&(*w_75).sy_0), inner_8);
    X60Qx_583 = (!((*X60Qx_587) == IL64(0)));}
  goto X60QL_585;
  X60QL_584: ;
  X60Qx_583 = NIM_FALSE;
  X60QL_585: ;
  NB8 short_7 = X60Qx_583;
  if  (op_88 == IL64(12)) {
    {
      if  (short_7) {
        {
          NI64 rows_54 = IL64(1);
          NI64 stepI_47 = IL64(0);
          NI64 stepJ_47 = IL64(0);
          takeInnermost_0_bufycwoyy1(w_75, (&rows_54), (&stepI_47), (&stepJ_47));
          NI64 n_100 = (*w_75).n_0;
          NI64 si_118 = (*w_75).si_0;
          NB8 X60Qx_588 = nextRun_0_bufycwoyy1(w_75);
          if  (X60Qx_588) {
            while  (NIM_TRUE) {
              {
                NI64 done_29 = IL64(0);
                if  (done_29 < rows_54) {
                  while  (NIM_TRUE) {
                    {
                      NI64 some_22 = min_3_sysvq0asl(((NI64)IL64(128)), ((NI64)(rows_54 - done_29)));
                      NI64 i_184 = ((NI64)((*w_75).i_0 + ((NI64)(done_29 * stepI_47))));
                      NI64 j_117 = ((NI64)((*w_75).j_0 + ((NI64)(done_29 * stepJ_47))));
                      NI64 k_145 = IL64(0);
                      if  (k_145 < n_100) {
                        while  (NIM_TRUE) {
                          {
                            NI64 from0_22 = ((NI64)(i_184 + ((NI64)(k_145 * si_118))));
                            NI64 r_22 = IL64(0);
                            if  (stepJ_47 == IL64(1)) {
                              {
                                if  (r_22 < some_22) {
                                  while  (NIM_TRUE) {
                                    {
                                      NU8 X60Qx_589 = plain_7_plaeghy0s(IL64(12), z_93[((NI64)(j_117 + r_22))], x_185[((NI64)(from0_22 + ((NI64)(r_22 * stepI_47))))]);
                                      z_93[((NI64)(j_117 + r_22))] = X60Qx_589;
                                      r_22 = ((NI64)(r_22 + IL64(1)));}
                                    if (!(r_22 < some_22)) break;}}
                                ;
                                XC2QXB4Qlx_7: ;}}
                            else {
                              {
                                if  (r_22 < some_22) {
                                  while  (NIM_TRUE) {
                                    {
                                      NU8 X60Qx_590 = plain_7_plaeghy0s(IL64(12), z_93[((NI64)(j_117 + ((NI64)(r_22 * stepJ_47))))], x_185[((NI64)(from0_22 + ((NI64)(r_22 * stepI_47))))]);
                                      z_93[((NI64)(j_117 + ((NI64)(r_22 * stepJ_47))))] = X60Qx_590;
                                      r_22 = ((NI64)(r_22 + IL64(1)));}
                                    if (!(r_22 < some_22)) break;}}
                                ;
                                XC2QXB4Qlx_9: ;}}
                            ;
                            k_145 = ((NI64)(k_145 + IL64(1)));}
                          if (!(k_145 < n_100)) break;}}
                      ;
                      XC2QXB4Qlx_5: ;
                      done_29 = ((NI64)(done_29 + some_22));}
                    if (!(done_29 < rows_54)) break;}}
                ;
                XC2QXB4Qlx_3: ;}
              X60Qx_588 = nextRun_0_bufycwoyy1(w_75);
              if (!(X60Qx_588)) break;}}
          ;
          XC2QXB4Qlx_1: ;
          return;}}
      ;
      {
        NI64 rows_55 = IL64(1);
        NI64 stepI_48 = IL64(0);
        NI64 stepJ_48 = IL64(0);
        takeInnermost_0_bufycwoyy1(w_75, (&rows_55), (&stepI_48), (&stepJ_48));
        NB8 X60Qx_591 = nextRun_0_bufycwoyy1(w_75);
        if  (X60Qx_591) {
          while  (NIM_TRUE) {
            {
              NI64 atI_25 = (*w_75).i_0;
              NI64 atJ_25 = (*w_75).j_0;
              NI64 row_32 = IL64(0);
              if  (row_32 < rows_55) {
                while  (NIM_TRUE) {
                  {
                    if  ((!((*w_75).sj_0 == IL64(0)))) {
                      goto XC2QXB4Qcl_18;}
                    ;
                    XC2QXB4Qcz_19: ;
                    if  ((!((*w_75).si_0 == IL64(1)))) {
                      goto XC2QXB4Qcl_18;}
                    ;
                    XC2QXB4Qct_16: ;
                    {
                      NU8 X60Qx_592 = laneLargest_0_Iphrvzo1_fol00sf7x1(IL64(12), z_93[atJ_25], x_185, atI_25, (*w_75).n_0);
                      z_93[atJ_25] = X60Qx_592;}
                    goto XC2QXB4Qce_17;
                    XC2QXB4Qcl_18: ;
                    {
                      NI64 i_185 = atI_25;
                      NI64 j_118 = atJ_25;
                      NI64 n_101 = (*w_75).n_0;
                      NI64 si_119 = (*w_75).si_0;
                      NI64 sj_95 = (*w_75).sj_0;
                      NI64 k_146 = IL64(0);
                      if  ((!(si_119 == IL64(1)))) {
                        goto XC2QXB4Qcl_22;}
                      ;
                      XC2QXB4Qcz_23: ;
                      if  ((!(sj_95 == IL64(1)))) {
                        goto XC2QXB4Qcl_22;}
                      ;
                      XC2QXB4Qct_20: ;
                      {
                        if  (k_146 < n_101) {
                          while  (NIM_TRUE) {
                            {
                              NU8 X60Qx_593 = plain_7_plaeghy0s(IL64(12), z_93[((NI64)(j_118 + k_146))], x_185[((NI64)(i_185 + k_146))]);
                              z_93[((NI64)(j_118 + k_146))] = X60Qx_593;
                              k_146 = ((NI64)(k_146 + IL64(1)));}
                            if (!(k_146 < n_101)) break;}}
                        ;
                        XC2QXB4Qlx_24: ;}
                      goto XC2QXB4Qce_21;
                      XC2QXB4Qcl_22: ;
                      {
                        if  (k_146 < n_101) {
                          while  (NIM_TRUE) {
                            {
                              NU8 X60Qx_594 = plain_7_plaeghy0s(IL64(12), z_93[((NI64)(j_118 + ((NI64)(k_146 * sj_95))))], x_185[((NI64)(i_185 + ((NI64)(k_146 * si_119))))]);
                              z_93[((NI64)(j_118 + ((NI64)(k_146 * sj_95))))] = X60Qx_594;
                              k_146 = ((NI64)(k_146 + IL64(1)));}
                            if (!(k_146 < n_101)) break;}}
                        ;
                        XC2QXB4Qlx_26: ;}
                      XC2QXB4Qce_21: ;}
                    XC2QXB4Qce_17: ;
                    atI_25 = ((NI64)(atI_25 + stepI_48));
                    atJ_25 = ((NI64)(atJ_25 + stepJ_48));
                    row_32 = ((NI64)(row_32 + IL64(1)));}
                  if (!(row_32 < rows_55)) break;}}
              ;
              XC2QXB4Qlx_14: ;}
            X60Qx_591 = nextRun_0_bufycwoyy1(w_75);
            if (!(X60Qx_591)) break;}}
        ;
        XC2QXB4Qlx_12: ;}}}
  else {
    {
      if  (short_7) {
        {
          NI64 rows_56 = IL64(1);
          NI64 stepI_49 = IL64(0);
          NI64 stepJ_49 = IL64(0);
          takeInnermost_0_bufycwoyy1(w_75, (&rows_56), (&stepI_49), (&stepJ_49));
          NI64 n_102 = (*w_75).n_0;
          NI64 si_120 = (*w_75).si_0;
          NB8 X60Qx_595 = nextRun_0_bufycwoyy1(w_75);
          if  (X60Qx_595) {
            while  (NIM_TRUE) {
              {
                NI64 done_30 = IL64(0);
                if  (done_30 < rows_56) {
                  while  (NIM_TRUE) {
                    {
                      NI64 some_23 = min_3_sysvq0asl(((NI64)IL64(128)), ((NI64)(rows_56 - done_30)));
                      NI64 i_186 = ((NI64)((*w_75).i_0 + ((NI64)(done_30 * stepI_49))));
                      NI64 j_119 = ((NI64)((*w_75).j_0 + ((NI64)(done_30 * stepJ_49))));
                      NI64 k_147 = IL64(0);
                      if  (k_147 < n_102) {
                        while  (NIM_TRUE) {
                          {
                            NI64 from0_23 = ((NI64)(i_186 + ((NI64)(k_147 * si_120))));
                            NI64 r_23 = IL64(0);
                            if  (stepJ_49 == IL64(1)) {
                              {
                                if  (r_23 < some_23) {
                                  while  (NIM_TRUE) {
                                    {
                                      NU8 X60Qx_596 = plain_7_plaeghy0s(IL64(13), z_93[((NI64)(j_119 + r_23))], x_185[((NI64)(from0_23 + ((NI64)(r_23 * stepI_49))))]);
                                      z_93[((NI64)(j_119 + r_23))] = X60Qx_596;
                                      r_23 = ((NI64)(r_23 + IL64(1)));}
                                    if (!(r_23 < some_23)) break;}}
                                ;
                                XC2QXB4Qlx_34: ;}}
                            else {
                              {
                                if  (r_23 < some_23) {
                                  while  (NIM_TRUE) {
                                    {
                                      NU8 X60Qx_597 = plain_7_plaeghy0s(IL64(13), z_93[((NI64)(j_119 + ((NI64)(r_23 * stepJ_49))))], x_185[((NI64)(from0_23 + ((NI64)(r_23 * stepI_49))))]);
                                      z_93[((NI64)(j_119 + ((NI64)(r_23 * stepJ_49))))] = X60Qx_597;
                                      r_23 = ((NI64)(r_23 + IL64(1)));}
                                    if (!(r_23 < some_23)) break;}}
                                ;
                                XC2QXB4Qlx_36: ;}}
                            ;
                            k_147 = ((NI64)(k_147 + IL64(1)));}
                          if (!(k_147 < n_102)) break;}}
                      ;
                      XC2QXB4Qlx_32: ;
                      done_30 = ((NI64)(done_30 + some_23));}
                    if (!(done_30 < rows_56)) break;}}
                ;
                XC2QXB4Qlx_30: ;}
              X60Qx_595 = nextRun_0_bufycwoyy1(w_75);
              if (!(X60Qx_595)) break;}}
          ;
          XC2QXB4Qlx_28: ;
          return;}}
      ;
      {
        NI64 rows_57 = IL64(1);
        NI64 stepI_50 = IL64(0);
        NI64 stepJ_50 = IL64(0);
        takeInnermost_0_bufycwoyy1(w_75, (&rows_57), (&stepI_50), (&stepJ_50));
        NB8 X60Qx_598 = nextRun_0_bufycwoyy1(w_75);
        if  (X60Qx_598) {
          while  (NIM_TRUE) {
            {
              NI64 atI_26 = (*w_75).i_0;
              NI64 atJ_26 = (*w_75).j_0;
              NI64 row_33 = IL64(0);
              if  (row_33 < rows_57) {
                while  (NIM_TRUE) {
                  {
                    if  ((!((*w_75).sj_0 == IL64(0)))) {
                      goto XC2QXB4Qcl_45;}
                    ;
                    XC2QXB4Qcz_46: ;
                    if  ((!((*w_75).si_0 == IL64(1)))) {
                      goto XC2QXB4Qcl_45;}
                    ;
                    XC2QXB4Qct_43: ;
                    {
                      NU8 X60Qx_599 = laneLargest_0_Iphrvzo1_fol00sf7x1(IL64(13), z_93[atJ_26], x_185, atI_26, (*w_75).n_0);
                      z_93[atJ_26] = X60Qx_599;}
                    goto XC2QXB4Qce_44;
                    XC2QXB4Qcl_45: ;
                    {
                      NI64 i_187 = atI_26;
                      NI64 j_120 = atJ_26;
                      NI64 n_103 = (*w_75).n_0;
                      NI64 si_121 = (*w_75).si_0;
                      NI64 sj_96 = (*w_75).sj_0;
                      NI64 k_148 = IL64(0);
                      if  ((!(si_121 == IL64(1)))) {
                        goto XC2QXB4Qcl_49;}
                      ;
                      XC2QXB4Qcz_50: ;
                      if  ((!(sj_96 == IL64(1)))) {
                        goto XC2QXB4Qcl_49;}
                      ;
                      XC2QXB4Qct_47: ;
                      {
                        if  (k_148 < n_103) {
                          while  (NIM_TRUE) {
                            {
                              NU8 X60Qx_600 = plain_7_plaeghy0s(IL64(13), z_93[((NI64)(j_120 + k_148))], x_185[((NI64)(i_187 + k_148))]);
                              z_93[((NI64)(j_120 + k_148))] = X60Qx_600;
                              k_148 = ((NI64)(k_148 + IL64(1)));}
                            if (!(k_148 < n_103)) break;}}
                        ;
                        XC2QXB4Qlx_51: ;}
                      goto XC2QXB4Qce_48;
                      XC2QXB4Qcl_49: ;
                      {
                        if  (k_148 < n_103) {
                          while  (NIM_TRUE) {
                            {
                              NU8 X60Qx_601 = plain_7_plaeghy0s(IL64(13), z_93[((NI64)(j_120 + ((NI64)(k_148 * sj_96))))], x_185[((NI64)(i_187 + ((NI64)(k_148 * si_121))))]);
                              z_93[((NI64)(j_120 + ((NI64)(k_148 * sj_96))))] = X60Qx_601;
                              k_148 = ((NI64)(k_148 + IL64(1)));}
                            if (!(k_148 < n_103)) break;}}
                        ;
                        XC2QXB4Qlx_53: ;}
                      XC2QXB4Qce_48: ;}
                    XC2QXB4Qce_44: ;
                    atI_26 = ((NI64)(atI_26 + stepI_50));
                    atJ_26 = ((NI64)(atJ_26 + stepJ_50));
                    row_33 = ((NI64)(row_33 + IL64(1)));}
                  if (!(row_33 < rows_57)) break;}}
              ;
              XC2QXB4Qlx_41: ;}
            X60Qx_598 = nextRun_0_bufycwoyy1(w_75);
            if (!(X60Qx_598)) break;}}
        ;
        XC2QXB4Qlx_39: ;}}}
  ;}
N_NOINLINE void rowsLargest_0_Ilhfcc11_fol00sf7x1(BinaryOp_0_opsouyxpu op_89, Walk_0_bufycwoyy1* w_76, NU16* x_186, NU16* z_94){
  NI64 X60Qx_602 = len_3_I12oavy1_alg6wab0a((*w_76).outer_0);
  NI64 inner_9 = ((NI64)(X60Qx_602 - IL64(1)));
  NB8 X60Qx_603;
  {
    if  ((!((*w_76).sj_0 == IL64(0)))) {
      {
        goto X60QL_604;}}
    ;
    if  ((!((*w_76).n_0 < ((NI64)IL64(32))))) {
      {
        goto X60QL_604;}}
    ;
    if  ((!(IL64(0) <= inner_9))) {
      {
        goto X60QL_604;}}
    ;
    if  ((!(IL64(0) < (*w_76).runs_0))) {
      {
        goto X60QL_604;}}
    ;
    {
      NI64* X60Qx_606 = getQ_8_Ii9b88kX60Qbody_0_fol00sf7x1((&(*w_76).outer_0), inner_9);
      if  ((!(IL64(4) <= (*X60Qx_606)))) {
        {
          goto X60QL_604;}}
      ;}
    NI64* X60Qx_607 = getQ_8_Ii9b88k_ans73xenm((&(*w_76).sy_0), inner_9);
    X60Qx_603 = (!((*X60Qx_607) == IL64(0)));}
  goto X60QL_605;
  X60QL_604: ;
  X60Qx_603 = NIM_FALSE;
  X60QL_605: ;
  NB8 short_8 = X60Qx_603;
  if  (op_89 == IL64(12)) {
    {
      if  (short_8) {
        {
          NI64 rows_60 = IL64(1);
          NI64 stepI_53 = IL64(0);
          NI64 stepJ_53 = IL64(0);
          takeInnermost_0_bufycwoyy1(w_76, (&rows_60), (&stepI_53), (&stepJ_53));
          NI64 n_106 = (*w_76).n_0;
          NI64 si_124 = (*w_76).si_0;
          NB8 X60Qx_608 = nextRun_0_bufycwoyy1(w_76);
          if  (X60Qx_608) {
            while  (NIM_TRUE) {
              {
                NI64 done_32 = IL64(0);
                if  (done_32 < rows_60) {
                  while  (NIM_TRUE) {
                    {
                      NI64 some_25 = min_3_sysvq0asl(((NI64)IL64(128)), ((NI64)(rows_60 - done_32)));
                      NI64 i_190 = ((NI64)((*w_76).i_0 + ((NI64)(done_32 * stepI_53))));
                      NI64 j_123 = ((NI64)((*w_76).j_0 + ((NI64)(done_32 * stepJ_53))));
                      NI64 k_151 = IL64(0);
                      if  (k_151 < n_106) {
                        while  (NIM_TRUE) {
                          {
                            NI64 from0_25 = ((NI64)(i_190 + ((NI64)(k_151 * si_124))));
                            NI64 r_25 = IL64(0);
                            if  (stepJ_53 == IL64(1)) {
                              {
                                if  (r_25 < some_25) {
                                  while  (NIM_TRUE) {
                                    {
                                      NU16 X60Qx_609 = plain_8_plaeghy0s(IL64(12), z_94[((NI64)(j_123 + r_25))], x_186[((NI64)(from0_25 + ((NI64)(r_25 * stepI_53))))]);
                                      z_94[((NI64)(j_123 + r_25))] = X60Qx_609;
                                      r_25 = ((NI64)(r_25 + IL64(1)));}
                                    if (!(r_25 < some_25)) break;}}
                                ;
                                XC2QXB4Qlx_7: ;}}
                            else {
                              {
                                if  (r_25 < some_25) {
                                  while  (NIM_TRUE) {
                                    {
                                      NU16 X60Qx_610 = plain_8_plaeghy0s(IL64(12), z_94[((NI64)(j_123 + ((NI64)(r_25 * stepJ_53))))], x_186[((NI64)(from0_25 + ((NI64)(r_25 * stepI_53))))]);
                                      z_94[((NI64)(j_123 + ((NI64)(r_25 * stepJ_53))))] = X60Qx_610;
                                      r_25 = ((NI64)(r_25 + IL64(1)));}
                                    if (!(r_25 < some_25)) break;}}
                                ;
                                XC2QXB4Qlx_9: ;}}
                            ;
                            k_151 = ((NI64)(k_151 + IL64(1)));}
                          if (!(k_151 < n_106)) break;}}
                      ;
                      XC2QXB4Qlx_5: ;
                      done_32 = ((NI64)(done_32 + some_25));}
                    if (!(done_32 < rows_60)) break;}}
                ;
                XC2QXB4Qlx_3: ;}
              X60Qx_608 = nextRun_0_bufycwoyy1(w_76);
              if (!(X60Qx_608)) break;}}
          ;
          XC2QXB4Qlx_1: ;
          return;}}
      ;
      {
        NI64 rows_61 = IL64(1);
        NI64 stepI_54 = IL64(0);
        NI64 stepJ_54 = IL64(0);
        takeInnermost_0_bufycwoyy1(w_76, (&rows_61), (&stepI_54), (&stepJ_54));
        NB8 X60Qx_611 = nextRun_0_bufycwoyy1(w_76);
        if  (X60Qx_611) {
          while  (NIM_TRUE) {
            {
              NI64 atI_28 = (*w_76).i_0;
              NI64 atJ_28 = (*w_76).j_0;
              NI64 row_35 = IL64(0);
              if  (row_35 < rows_61) {
                while  (NIM_TRUE) {
                  {
                    if  ((!((*w_76).sj_0 == IL64(0)))) {
                      goto XC2QXB4Qcl_18;}
                    ;
                    XC2QXB4Qcz_19: ;
                    if  ((!((*w_76).si_0 == IL64(1)))) {
                      goto XC2QXB4Qcl_18;}
                    ;
                    XC2QXB4Qct_16: ;
                    {
                      NU16 X60Qx_612 = laneLargest_0_Ia70hq3_fol00sf7x1(IL64(12), z_94[atJ_28], x_186, atI_28, (*w_76).n_0);
                      z_94[atJ_28] = X60Qx_612;}
                    goto XC2QXB4Qce_17;
                    XC2QXB4Qcl_18: ;
                    {
                      NI64 i_191 = atI_28;
                      NI64 j_124 = atJ_28;
                      NI64 n_107 = (*w_76).n_0;
                      NI64 si_125 = (*w_76).si_0;
                      NI64 sj_98 = (*w_76).sj_0;
                      NI64 k_152 = IL64(0);
                      if  ((!(si_125 == IL64(1)))) {
                        goto XC2QXB4Qcl_22;}
                      ;
                      XC2QXB4Qcz_23: ;
                      if  ((!(sj_98 == IL64(1)))) {
                        goto XC2QXB4Qcl_22;}
                      ;
                      XC2QXB4Qct_20: ;
                      {
                        if  (k_152 < n_107) {
                          while  (NIM_TRUE) {
                            {
                              NU16 X60Qx_613 = plain_8_plaeghy0s(IL64(12), z_94[((NI64)(j_124 + k_152))], x_186[((NI64)(i_191 + k_152))]);
                              z_94[((NI64)(j_124 + k_152))] = X60Qx_613;
                              k_152 = ((NI64)(k_152 + IL64(1)));}
                            if (!(k_152 < n_107)) break;}}
                        ;
                        XC2QXB4Qlx_24: ;}
                      goto XC2QXB4Qce_21;
                      XC2QXB4Qcl_22: ;
                      {
                        if  (k_152 < n_107) {
                          while  (NIM_TRUE) {
                            {
                              NU16 X60Qx_614 = plain_8_plaeghy0s(IL64(12), z_94[((NI64)(j_124 + ((NI64)(k_152 * sj_98))))], x_186[((NI64)(i_191 + ((NI64)(k_152 * si_125))))]);
                              z_94[((NI64)(j_124 + ((NI64)(k_152 * sj_98))))] = X60Qx_614;
                              k_152 = ((NI64)(k_152 + IL64(1)));}
                            if (!(k_152 < n_107)) break;}}
                        ;
                        XC2QXB4Qlx_26: ;}
                      XC2QXB4Qce_21: ;}
                    XC2QXB4Qce_17: ;
                    atI_28 = ((NI64)(atI_28 + stepI_54));
                    atJ_28 = ((NI64)(atJ_28 + stepJ_54));
                    row_35 = ((NI64)(row_35 + IL64(1)));}
                  if (!(row_35 < rows_61)) break;}}
              ;
              XC2QXB4Qlx_14: ;}
            X60Qx_611 = nextRun_0_bufycwoyy1(w_76);
            if (!(X60Qx_611)) break;}}
        ;
        XC2QXB4Qlx_12: ;}}}
  else {
    {
      if  (short_8) {
        {
          NI64 rows_62 = IL64(1);
          NI64 stepI_55 = IL64(0);
          NI64 stepJ_55 = IL64(0);
          takeInnermost_0_bufycwoyy1(w_76, (&rows_62), (&stepI_55), (&stepJ_55));
          NI64 n_108 = (*w_76).n_0;
          NI64 si_126 = (*w_76).si_0;
          NB8 X60Qx_615 = nextRun_0_bufycwoyy1(w_76);
          if  (X60Qx_615) {
            while  (NIM_TRUE) {
              {
                NI64 done_33 = IL64(0);
                if  (done_33 < rows_62) {
                  while  (NIM_TRUE) {
                    {
                      NI64 some_26 = min_3_sysvq0asl(((NI64)IL64(128)), ((NI64)(rows_62 - done_33)));
                      NI64 i_192 = ((NI64)((*w_76).i_0 + ((NI64)(done_33 * stepI_55))));
                      NI64 j_125 = ((NI64)((*w_76).j_0 + ((NI64)(done_33 * stepJ_55))));
                      NI64 k_153 = IL64(0);
                      if  (k_153 < n_108) {
                        while  (NIM_TRUE) {
                          {
                            NI64 from0_26 = ((NI64)(i_192 + ((NI64)(k_153 * si_126))));
                            NI64 r_26 = IL64(0);
                            if  (stepJ_55 == IL64(1)) {
                              {
                                if  (r_26 < some_26) {
                                  while  (NIM_TRUE) {
                                    {
                                      NU16 X60Qx_616 = plain_8_plaeghy0s(IL64(13), z_94[((NI64)(j_125 + r_26))], x_186[((NI64)(from0_26 + ((NI64)(r_26 * stepI_55))))]);
                                      z_94[((NI64)(j_125 + r_26))] = X60Qx_616;
                                      r_26 = ((NI64)(r_26 + IL64(1)));}
                                    if (!(r_26 < some_26)) break;}}
                                ;
                                XC2QXB4Qlx_34: ;}}
                            else {
                              {
                                if  (r_26 < some_26) {
                                  while  (NIM_TRUE) {
                                    {
                                      NU16 X60Qx_617 = plain_8_plaeghy0s(IL64(13), z_94[((NI64)(j_125 + ((NI64)(r_26 * stepJ_55))))], x_186[((NI64)(from0_26 + ((NI64)(r_26 * stepI_55))))]);
                                      z_94[((NI64)(j_125 + ((NI64)(r_26 * stepJ_55))))] = X60Qx_617;
                                      r_26 = ((NI64)(r_26 + IL64(1)));}
                                    if (!(r_26 < some_26)) break;}}
                                ;
                                XC2QXB4Qlx_36: ;}}
                            ;
                            k_153 = ((NI64)(k_153 + IL64(1)));}
                          if (!(k_153 < n_108)) break;}}
                      ;
                      XC2QXB4Qlx_32: ;
                      done_33 = ((NI64)(done_33 + some_26));}
                    if (!(done_33 < rows_62)) break;}}
                ;
                XC2QXB4Qlx_30: ;}
              X60Qx_615 = nextRun_0_bufycwoyy1(w_76);
              if (!(X60Qx_615)) break;}}
          ;
          XC2QXB4Qlx_28: ;
          return;}}
      ;
      {
        NI64 rows_63 = IL64(1);
        NI64 stepI_56 = IL64(0);
        NI64 stepJ_56 = IL64(0);
        takeInnermost_0_bufycwoyy1(w_76, (&rows_63), (&stepI_56), (&stepJ_56));
        NB8 X60Qx_618 = nextRun_0_bufycwoyy1(w_76);
        if  (X60Qx_618) {
          while  (NIM_TRUE) {
            {
              NI64 atI_29 = (*w_76).i_0;
              NI64 atJ_29 = (*w_76).j_0;
              NI64 row_36 = IL64(0);
              if  (row_36 < rows_63) {
                while  (NIM_TRUE) {
                  {
                    if  ((!((*w_76).sj_0 == IL64(0)))) {
                      goto XC2QXB4Qcl_45;}
                    ;
                    XC2QXB4Qcz_46: ;
                    if  ((!((*w_76).si_0 == IL64(1)))) {
                      goto XC2QXB4Qcl_45;}
                    ;
                    XC2QXB4Qct_43: ;
                    {
                      NU16 X60Qx_619 = laneLargest_0_Ia70hq3_fol00sf7x1(IL64(13), z_94[atJ_29], x_186, atI_29, (*w_76).n_0);
                      z_94[atJ_29] = X60Qx_619;}
                    goto XC2QXB4Qce_44;
                    XC2QXB4Qcl_45: ;
                    {
                      NI64 i_193 = atI_29;
                      NI64 j_126 = atJ_29;
                      NI64 n_109 = (*w_76).n_0;
                      NI64 si_127 = (*w_76).si_0;
                      NI64 sj_99 = (*w_76).sj_0;
                      NI64 k_154 = IL64(0);
                      if  ((!(si_127 == IL64(1)))) {
                        goto XC2QXB4Qcl_49;}
                      ;
                      XC2QXB4Qcz_50: ;
                      if  ((!(sj_99 == IL64(1)))) {
                        goto XC2QXB4Qcl_49;}
                      ;
                      XC2QXB4Qct_47: ;
                      {
                        if  (k_154 < n_109) {
                          while  (NIM_TRUE) {
                            {
                              NU16 X60Qx_620 = plain_8_plaeghy0s(IL64(13), z_94[((NI64)(j_126 + k_154))], x_186[((NI64)(i_193 + k_154))]);
                              z_94[((NI64)(j_126 + k_154))] = X60Qx_620;
                              k_154 = ((NI64)(k_154 + IL64(1)));}
                            if (!(k_154 < n_109)) break;}}
                        ;
                        XC2QXB4Qlx_51: ;}
                      goto XC2QXB4Qce_48;
                      XC2QXB4Qcl_49: ;
                      {
                        if  (k_154 < n_109) {
                          while  (NIM_TRUE) {
                            {
                              NU16 X60Qx_621 = plain_8_plaeghy0s(IL64(13), z_94[((NI64)(j_126 + ((NI64)(k_154 * sj_99))))], x_186[((NI64)(i_193 + ((NI64)(k_154 * si_127))))]);
                              z_94[((NI64)(j_126 + ((NI64)(k_154 * sj_99))))] = X60Qx_621;
                              k_154 = ((NI64)(k_154 + IL64(1)));}
                            if (!(k_154 < n_109)) break;}}
                        ;
                        XC2QXB4Qlx_53: ;}
                      XC2QXB4Qce_48: ;}
                    XC2QXB4Qce_44: ;
                    atI_29 = ((NI64)(atI_29 + stepI_56));
                    atJ_29 = ((NI64)(atJ_29 + stepJ_56));
                    row_36 = ((NI64)(row_36 + IL64(1)));}
                  if (!(row_36 < rows_63)) break;}}
              ;
              XC2QXB4Qlx_41: ;}
            X60Qx_618 = nextRun_0_bufycwoyy1(w_76);
            if (!(X60Qx_618)) break;}}
        ;
        XC2QXB4Qlx_39: ;}}}
  ;}
N_NOINLINE void rowsLargest_0_Ipngtfk_fol00sf7x1(BinaryOp_0_opsouyxpu op_90, Walk_0_bufycwoyy1* w_77, NU32* x_187, NU32* z_95){
  NI64 X60Qx_622 = len_3_I12oavy1_alg6wab0a((*w_77).outer_0);
  NI64 inner_10 = ((NI64)(X60Qx_622 - IL64(1)));
  NB8 X60Qx_623;
  {
    if  ((!((*w_77).sj_0 == IL64(0)))) {
      {
        goto X60QL_624;}}
    ;
    if  ((!((*w_77).n_0 < ((NI64)IL64(32))))) {
      {
        goto X60QL_624;}}
    ;
    if  ((!(IL64(0) <= inner_10))) {
      {
        goto X60QL_624;}}
    ;
    if  ((!(IL64(0) < (*w_77).runs_0))) {
      {
        goto X60QL_624;}}
    ;
    {
      NI64* X60Qx_626 = getQ_8_Ii9b88kX60Qbody_0_fol00sf7x1((&(*w_77).outer_0), inner_10);
      if  ((!(IL64(4) <= (*X60Qx_626)))) {
        {
          goto X60QL_624;}}
      ;}
    NI64* X60Qx_627 = getQ_8_Ii9b88k_ans73xenm((&(*w_77).sy_0), inner_10);
    X60Qx_623 = (!((*X60Qx_627) == IL64(0)));}
  goto X60QL_625;
  X60QL_624: ;
  X60Qx_623 = NIM_FALSE;
  X60QL_625: ;
  NB8 short_9 = X60Qx_623;
  if  (op_90 == IL64(12)) {
    {
      if  (short_9) {
        {
          NI64 rows_66 = IL64(1);
          NI64 stepI_59 = IL64(0);
          NI64 stepJ_59 = IL64(0);
          takeInnermost_0_bufycwoyy1(w_77, (&rows_66), (&stepI_59), (&stepJ_59));
          NI64 n_112 = (*w_77).n_0;
          NI64 si_130 = (*w_77).si_0;
          NB8 X60Qx_628 = nextRun_0_bufycwoyy1(w_77);
          if  (X60Qx_628) {
            while  (NIM_TRUE) {
              {
                NI64 done_35 = IL64(0);
                if  (done_35 < rows_66) {
                  while  (NIM_TRUE) {
                    {
                      NI64 some_28 = min_3_sysvq0asl(((NI64)IL64(128)), ((NI64)(rows_66 - done_35)));
                      NI64 i_196 = ((NI64)((*w_77).i_0 + ((NI64)(done_35 * stepI_59))));
                      NI64 j_129 = ((NI64)((*w_77).j_0 + ((NI64)(done_35 * stepJ_59))));
                      NI64 k_157 = IL64(0);
                      if  (k_157 < n_112) {
                        while  (NIM_TRUE) {
                          {
                            NI64 from0_28 = ((NI64)(i_196 + ((NI64)(k_157 * si_130))));
                            NI64 r_28 = IL64(0);
                            if  (stepJ_59 == IL64(1)) {
                              {
                                if  (r_28 < some_28) {
                                  while  (NIM_TRUE) {
                                    {
                                      NU32 X60Qx_629 = plain_9_plaeghy0s(IL64(12), z_95[((NI64)(j_129 + r_28))], x_187[((NI64)(from0_28 + ((NI64)(r_28 * stepI_59))))]);
                                      z_95[((NI64)(j_129 + r_28))] = X60Qx_629;
                                      r_28 = ((NI64)(r_28 + IL64(1)));}
                                    if (!(r_28 < some_28)) break;}}
                                ;
                                XC2QXB4Qlx_7: ;}}
                            else {
                              {
                                if  (r_28 < some_28) {
                                  while  (NIM_TRUE) {
                                    {
                                      NU32 X60Qx_630 = plain_9_plaeghy0s(IL64(12), z_95[((NI64)(j_129 + ((NI64)(r_28 * stepJ_59))))], x_187[((NI64)(from0_28 + ((NI64)(r_28 * stepI_59))))]);
                                      z_95[((NI64)(j_129 + ((NI64)(r_28 * stepJ_59))))] = X60Qx_630;
                                      r_28 = ((NI64)(r_28 + IL64(1)));}
                                    if (!(r_28 < some_28)) break;}}
                                ;
                                XC2QXB4Qlx_9: ;}}
                            ;
                            k_157 = ((NI64)(k_157 + IL64(1)));}
                          if (!(k_157 < n_112)) break;}}
                      ;
                      XC2QXB4Qlx_5: ;
                      done_35 = ((NI64)(done_35 + some_28));}
                    if (!(done_35 < rows_66)) break;}}
                ;
                XC2QXB4Qlx_3: ;}
              X60Qx_628 = nextRun_0_bufycwoyy1(w_77);
              if (!(X60Qx_628)) break;}}
          ;
          XC2QXB4Qlx_1: ;
          return;}}
      ;
      {
        NI64 rows_67 = IL64(1);
        NI64 stepI_60 = IL64(0);
        NI64 stepJ_60 = IL64(0);
        takeInnermost_0_bufycwoyy1(w_77, (&rows_67), (&stepI_60), (&stepJ_60));
        NB8 X60Qx_631 = nextRun_0_bufycwoyy1(w_77);
        if  (X60Qx_631) {
          while  (NIM_TRUE) {
            {
              NI64 atI_31 = (*w_77).i_0;
              NI64 atJ_31 = (*w_77).j_0;
              NI64 row_38 = IL64(0);
              if  (row_38 < rows_67) {
                while  (NIM_TRUE) {
                  {
                    if  ((!((*w_77).sj_0 == IL64(0)))) {
                      goto XC2QXB4Qcl_18;}
                    ;
                    XC2QXB4Qcz_19: ;
                    if  ((!((*w_77).si_0 == IL64(1)))) {
                      goto XC2QXB4Qcl_18;}
                    ;
                    XC2QXB4Qct_16: ;
                    {
                      NU32 X60Qx_632 = laneLargest_0_Ilr7t691_fol00sf7x1(IL64(12), z_95[atJ_31], x_187, atI_31, (*w_77).n_0);
                      z_95[atJ_31] = X60Qx_632;}
                    goto XC2QXB4Qce_17;
                    XC2QXB4Qcl_18: ;
                    {
                      NI64 i_197 = atI_31;
                      NI64 j_130 = atJ_31;
                      NI64 n_113 = (*w_77).n_0;
                      NI64 si_131 = (*w_77).si_0;
                      NI64 sj_101 = (*w_77).sj_0;
                      NI64 k_158 = IL64(0);
                      if  ((!(si_131 == IL64(1)))) {
                        goto XC2QXB4Qcl_22;}
                      ;
                      XC2QXB4Qcz_23: ;
                      if  ((!(sj_101 == IL64(1)))) {
                        goto XC2QXB4Qcl_22;}
                      ;
                      XC2QXB4Qct_20: ;
                      {
                        if  (k_158 < n_113) {
                          while  (NIM_TRUE) {
                            {
                              NU32 X60Qx_633 = plain_9_plaeghy0s(IL64(12), z_95[((NI64)(j_130 + k_158))], x_187[((NI64)(i_197 + k_158))]);
                              z_95[((NI64)(j_130 + k_158))] = X60Qx_633;
                              k_158 = ((NI64)(k_158 + IL64(1)));}
                            if (!(k_158 < n_113)) break;}}
                        ;
                        XC2QXB4Qlx_24: ;}
                      goto XC2QXB4Qce_21;
                      XC2QXB4Qcl_22: ;
                      {
                        if  (k_158 < n_113) {
                          while  (NIM_TRUE) {
                            {
                              NU32 X60Qx_634 = plain_9_plaeghy0s(IL64(12), z_95[((NI64)(j_130 + ((NI64)(k_158 * sj_101))))], x_187[((NI64)(i_197 + ((NI64)(k_158 * si_131))))]);
                              z_95[((NI64)(j_130 + ((NI64)(k_158 * sj_101))))] = X60Qx_634;
                              k_158 = ((NI64)(k_158 + IL64(1)));}
                            if (!(k_158 < n_113)) break;}}
                        ;
                        XC2QXB4Qlx_26: ;}
                      XC2QXB4Qce_21: ;}
                    XC2QXB4Qce_17: ;
                    atI_31 = ((NI64)(atI_31 + stepI_60));
                    atJ_31 = ((NI64)(atJ_31 + stepJ_60));
                    row_38 = ((NI64)(row_38 + IL64(1)));}
                  if (!(row_38 < rows_67)) break;}}
              ;
              XC2QXB4Qlx_14: ;}
            X60Qx_631 = nextRun_0_bufycwoyy1(w_77);
            if (!(X60Qx_631)) break;}}
        ;
        XC2QXB4Qlx_12: ;}}}
  else {
    {
      if  (short_9) {
        {
          NI64 rows_68 = IL64(1);
          NI64 stepI_61 = IL64(0);
          NI64 stepJ_61 = IL64(0);
          takeInnermost_0_bufycwoyy1(w_77, (&rows_68), (&stepI_61), (&stepJ_61));
          NI64 n_114 = (*w_77).n_0;
          NI64 si_132 = (*w_77).si_0;
          NB8 X60Qx_635 = nextRun_0_bufycwoyy1(w_77);
          if  (X60Qx_635) {
            while  (NIM_TRUE) {
              {
                NI64 done_36 = IL64(0);
                if  (done_36 < rows_68) {
                  while  (NIM_TRUE) {
                    {
                      NI64 some_29 = min_3_sysvq0asl(((NI64)IL64(128)), ((NI64)(rows_68 - done_36)));
                      NI64 i_198 = ((NI64)((*w_77).i_0 + ((NI64)(done_36 * stepI_61))));
                      NI64 j_131 = ((NI64)((*w_77).j_0 + ((NI64)(done_36 * stepJ_61))));
                      NI64 k_159 = IL64(0);
                      if  (k_159 < n_114) {
                        while  (NIM_TRUE) {
                          {
                            NI64 from0_29 = ((NI64)(i_198 + ((NI64)(k_159 * si_132))));
                            NI64 r_29 = IL64(0);
                            if  (stepJ_61 == IL64(1)) {
                              {
                                if  (r_29 < some_29) {
                                  while  (NIM_TRUE) {
                                    {
                                      NU32 X60Qx_636 = plain_9_plaeghy0s(IL64(13), z_95[((NI64)(j_131 + r_29))], x_187[((NI64)(from0_29 + ((NI64)(r_29 * stepI_61))))]);
                                      z_95[((NI64)(j_131 + r_29))] = X60Qx_636;
                                      r_29 = ((NI64)(r_29 + IL64(1)));}
                                    if (!(r_29 < some_29)) break;}}
                                ;
                                XC2QXB4Qlx_34: ;}}
                            else {
                              {
                                if  (r_29 < some_29) {
                                  while  (NIM_TRUE) {
                                    {
                                      NU32 X60Qx_637 = plain_9_plaeghy0s(IL64(13), z_95[((NI64)(j_131 + ((NI64)(r_29 * stepJ_61))))], x_187[((NI64)(from0_29 + ((NI64)(r_29 * stepI_61))))]);
                                      z_95[((NI64)(j_131 + ((NI64)(r_29 * stepJ_61))))] = X60Qx_637;
                                      r_29 = ((NI64)(r_29 + IL64(1)));}
                                    if (!(r_29 < some_29)) break;}}
                                ;
                                XC2QXB4Qlx_36: ;}}
                            ;
                            k_159 = ((NI64)(k_159 + IL64(1)));}
                          if (!(k_159 < n_114)) break;}}
                      ;
                      XC2QXB4Qlx_32: ;
                      done_36 = ((NI64)(done_36 + some_29));}
                    if (!(done_36 < rows_68)) break;}}
                ;
                XC2QXB4Qlx_30: ;}
              X60Qx_635 = nextRun_0_bufycwoyy1(w_77);
              if (!(X60Qx_635)) break;}}
          ;
          XC2QXB4Qlx_28: ;
          return;}}
      ;
      {
        NI64 rows_69 = IL64(1);
        NI64 stepI_62 = IL64(0);
        NI64 stepJ_62 = IL64(0);
        takeInnermost_0_bufycwoyy1(w_77, (&rows_69), (&stepI_62), (&stepJ_62));
        NB8 X60Qx_638 = nextRun_0_bufycwoyy1(w_77);
        if  (X60Qx_638) {
          while  (NIM_TRUE) {
            {
              NI64 atI_32 = (*w_77).i_0;
              NI64 atJ_32 = (*w_77).j_0;
              NI64 row_39 = IL64(0);
              if  (row_39 < rows_69) {
                while  (NIM_TRUE) {
                  {
                    if  ((!((*w_77).sj_0 == IL64(0)))) {
                      goto XC2QXB4Qcl_45;}
                    ;
                    XC2QXB4Qcz_46: ;
                    if  ((!((*w_77).si_0 == IL64(1)))) {
                      goto XC2QXB4Qcl_45;}
                    ;
                    XC2QXB4Qct_43: ;
                    {
                      NU32 X60Qx_639 = laneLargest_0_Ilr7t691_fol00sf7x1(IL64(13), z_95[atJ_32], x_187, atI_32, (*w_77).n_0);
                      z_95[atJ_32] = X60Qx_639;}
                    goto XC2QXB4Qce_44;
                    XC2QXB4Qcl_45: ;
                    {
                      NI64 i_199 = atI_32;
                      NI64 j_132 = atJ_32;
                      NI64 n_115 = (*w_77).n_0;
                      NI64 si_133 = (*w_77).si_0;
                      NI64 sj_102 = (*w_77).sj_0;
                      NI64 k_160 = IL64(0);
                      if  ((!(si_133 == IL64(1)))) {
                        goto XC2QXB4Qcl_49;}
                      ;
                      XC2QXB4Qcz_50: ;
                      if  ((!(sj_102 == IL64(1)))) {
                        goto XC2QXB4Qcl_49;}
                      ;
                      XC2QXB4Qct_47: ;
                      {
                        if  (k_160 < n_115) {
                          while  (NIM_TRUE) {
                            {
                              NU32 X60Qx_640 = plain_9_plaeghy0s(IL64(13), z_95[((NI64)(j_132 + k_160))], x_187[((NI64)(i_199 + k_160))]);
                              z_95[((NI64)(j_132 + k_160))] = X60Qx_640;
                              k_160 = ((NI64)(k_160 + IL64(1)));}
                            if (!(k_160 < n_115)) break;}}
                        ;
                        XC2QXB4Qlx_51: ;}
                      goto XC2QXB4Qce_48;
                      XC2QXB4Qcl_49: ;
                      {
                        if  (k_160 < n_115) {
                          while  (NIM_TRUE) {
                            {
                              NU32 X60Qx_641 = plain_9_plaeghy0s(IL64(13), z_95[((NI64)(j_132 + ((NI64)(k_160 * sj_102))))], x_187[((NI64)(i_199 + ((NI64)(k_160 * si_133))))]);
                              z_95[((NI64)(j_132 + ((NI64)(k_160 * sj_102))))] = X60Qx_641;
                              k_160 = ((NI64)(k_160 + IL64(1)));}
                            if (!(k_160 < n_115)) break;}}
                        ;
                        XC2QXB4Qlx_53: ;}
                      XC2QXB4Qce_48: ;}
                    XC2QXB4Qce_44: ;
                    atI_32 = ((NI64)(atI_32 + stepI_62));
                    atJ_32 = ((NI64)(atJ_32 + stepJ_62));
                    row_39 = ((NI64)(row_39 + IL64(1)));}
                  if (!(row_39 < rows_69)) break;}}
              ;
              XC2QXB4Qlx_41: ;}
            X60Qx_638 = nextRun_0_bufycwoyy1(w_77);
            if (!(X60Qx_638)) break;}}
        ;
        XC2QXB4Qlx_39: ;}}}
  ;}
N_NOINLINE void rowsLargest_0_Ixwd807_fol00sf7x1(BinaryOp_0_opsouyxpu op_91, Walk_0_bufycwoyy1* w_78, NU64* x_188, NU64* z_96){
  NI64 X60Qx_642 = len_3_I12oavy1_alg6wab0a((*w_78).outer_0);
  NI64 inner_11 = ((NI64)(X60Qx_642 - IL64(1)));
  NB8 X60Qx_643;
  {
    if  ((!((*w_78).sj_0 == IL64(0)))) {
      {
        goto X60QL_644;}}
    ;
    if  ((!((*w_78).n_0 < ((NI64)IL64(32))))) {
      {
        goto X60QL_644;}}
    ;
    if  ((!(IL64(0) <= inner_11))) {
      {
        goto X60QL_644;}}
    ;
    if  ((!(IL64(0) < (*w_78).runs_0))) {
      {
        goto X60QL_644;}}
    ;
    {
      NI64* X60Qx_646 = getQ_8_Ii9b88kX60Qbody_0_fol00sf7x1((&(*w_78).outer_0), inner_11);
      if  ((!(IL64(4) <= (*X60Qx_646)))) {
        {
          goto X60QL_644;}}
      ;}
    NI64* X60Qx_647 = getQ_8_Ii9b88k_ans73xenm((&(*w_78).sy_0), inner_11);
    X60Qx_643 = (!((*X60Qx_647) == IL64(0)));}
  goto X60QL_645;
  X60QL_644: ;
  X60Qx_643 = NIM_FALSE;
  X60QL_645: ;
  NB8 short_10 = X60Qx_643;
  if  (op_91 == IL64(12)) {
    {
      if  (short_10) {
        {
          NI64 rows_72 = IL64(1);
          NI64 stepI_65 = IL64(0);
          NI64 stepJ_65 = IL64(0);
          takeInnermost_0_bufycwoyy1(w_78, (&rows_72), (&stepI_65), (&stepJ_65));
          NI64 n_118 = (*w_78).n_0;
          NI64 si_136 = (*w_78).si_0;
          NB8 X60Qx_648 = nextRun_0_bufycwoyy1(w_78);
          if  (X60Qx_648) {
            while  (NIM_TRUE) {
              {
                NI64 done_38 = IL64(0);
                if  (done_38 < rows_72) {
                  while  (NIM_TRUE) {
                    {
                      NI64 some_31 = min_3_sysvq0asl(((NI64)IL64(128)), ((NI64)(rows_72 - done_38)));
                      NI64 i_202 = ((NI64)((*w_78).i_0 + ((NI64)(done_38 * stepI_65))));
                      NI64 j_135 = ((NI64)((*w_78).j_0 + ((NI64)(done_38 * stepJ_65))));
                      NI64 k_163 = IL64(0);
                      if  (k_163 < n_118) {
                        while  (NIM_TRUE) {
                          {
                            NI64 from0_31 = ((NI64)(i_202 + ((NI64)(k_163 * si_136))));
                            NI64 r_31 = IL64(0);
                            if  (stepJ_65 == IL64(1)) {
                              {
                                if  (r_31 < some_31) {
                                  while  (NIM_TRUE) {
                                    {
                                      NU64 X60Qx_649 = plain_10_plaeghy0s(IL64(12), z_96[((NI64)(j_135 + r_31))], x_188[((NI64)(from0_31 + ((NI64)(r_31 * stepI_65))))]);
                                      z_96[((NI64)(j_135 + r_31))] = X60Qx_649;
                                      r_31 = ((NI64)(r_31 + IL64(1)));}
                                    if (!(r_31 < some_31)) break;}}
                                ;
                                XC2QXB4Qlx_7: ;}}
                            else {
                              {
                                if  (r_31 < some_31) {
                                  while  (NIM_TRUE) {
                                    {
                                      NU64 X60Qx_650 = plain_10_plaeghy0s(IL64(12), z_96[((NI64)(j_135 + ((NI64)(r_31 * stepJ_65))))], x_188[((NI64)(from0_31 + ((NI64)(r_31 * stepI_65))))]);
                                      z_96[((NI64)(j_135 + ((NI64)(r_31 * stepJ_65))))] = X60Qx_650;
                                      r_31 = ((NI64)(r_31 + IL64(1)));}
                                    if (!(r_31 < some_31)) break;}}
                                ;
                                XC2QXB4Qlx_9: ;}}
                            ;
                            k_163 = ((NI64)(k_163 + IL64(1)));}
                          if (!(k_163 < n_118)) break;}}
                      ;
                      XC2QXB4Qlx_5: ;
                      done_38 = ((NI64)(done_38 + some_31));}
                    if (!(done_38 < rows_72)) break;}}
                ;
                XC2QXB4Qlx_3: ;}
              X60Qx_648 = nextRun_0_bufycwoyy1(w_78);
              if (!(X60Qx_648)) break;}}
          ;
          XC2QXB4Qlx_1: ;
          return;}}
      ;
      {
        NI64 rows_73 = IL64(1);
        NI64 stepI_66 = IL64(0);
        NI64 stepJ_66 = IL64(0);
        takeInnermost_0_bufycwoyy1(w_78, (&rows_73), (&stepI_66), (&stepJ_66));
        NB8 X60Qx_651 = nextRun_0_bufycwoyy1(w_78);
        if  (X60Qx_651) {
          while  (NIM_TRUE) {
            {
              NI64 atI_34 = (*w_78).i_0;
              NI64 atJ_34 = (*w_78).j_0;
              NI64 row_41 = IL64(0);
              if  (row_41 < rows_73) {
                while  (NIM_TRUE) {
                  {
                    if  ((!((*w_78).sj_0 == IL64(0)))) {
                      goto XC2QXB4Qcl_18;}
                    ;
                    XC2QXB4Qcz_19: ;
                    if  ((!((*w_78).si_0 == IL64(1)))) {
                      goto XC2QXB4Qcl_18;}
                    ;
                    XC2QXB4Qct_16: ;
                    {
                      NU64 X60Qx_652 = laneLargest_0_Igr7rlr1_fol00sf7x1(IL64(12), z_96[atJ_34], x_188, atI_34, (*w_78).n_0);
                      z_96[atJ_34] = X60Qx_652;}
                    goto XC2QXB4Qce_17;
                    XC2QXB4Qcl_18: ;
                    {
                      NI64 i_203 = atI_34;
                      NI64 j_136 = atJ_34;
                      NI64 n_119 = (*w_78).n_0;
                      NI64 si_137 = (*w_78).si_0;
                      NI64 sj_104 = (*w_78).sj_0;
                      NI64 k_164 = IL64(0);
                      if  ((!(si_137 == IL64(1)))) {
                        goto XC2QXB4Qcl_22;}
                      ;
                      XC2QXB4Qcz_23: ;
                      if  ((!(sj_104 == IL64(1)))) {
                        goto XC2QXB4Qcl_22;}
                      ;
                      XC2QXB4Qct_20: ;
                      {
                        if  (k_164 < n_119) {
                          while  (NIM_TRUE) {
                            {
                              NU64 X60Qx_653 = plain_10_plaeghy0s(IL64(12), z_96[((NI64)(j_136 + k_164))], x_188[((NI64)(i_203 + k_164))]);
                              z_96[((NI64)(j_136 + k_164))] = X60Qx_653;
                              k_164 = ((NI64)(k_164 + IL64(1)));}
                            if (!(k_164 < n_119)) break;}}
                        ;
                        XC2QXB4Qlx_24: ;}
                      goto XC2QXB4Qce_21;
                      XC2QXB4Qcl_22: ;
                      {
                        if  (k_164 < n_119) {
                          while  (NIM_TRUE) {
                            {
                              NU64 X60Qx_654 = plain_10_plaeghy0s(IL64(12), z_96[((NI64)(j_136 + ((NI64)(k_164 * sj_104))))], x_188[((NI64)(i_203 + ((NI64)(k_164 * si_137))))]);
                              z_96[((NI64)(j_136 + ((NI64)(k_164 * sj_104))))] = X60Qx_654;
                              k_164 = ((NI64)(k_164 + IL64(1)));}
                            if (!(k_164 < n_119)) break;}}
                        ;
                        XC2QXB4Qlx_26: ;}
                      XC2QXB4Qce_21: ;}
                    XC2QXB4Qce_17: ;
                    atI_34 = ((NI64)(atI_34 + stepI_66));
                    atJ_34 = ((NI64)(atJ_34 + stepJ_66));
                    row_41 = ((NI64)(row_41 + IL64(1)));}
                  if (!(row_41 < rows_73)) break;}}
              ;
              XC2QXB4Qlx_14: ;}
            X60Qx_651 = nextRun_0_bufycwoyy1(w_78);
            if (!(X60Qx_651)) break;}}
        ;
        XC2QXB4Qlx_12: ;}}}
  else {
    {
      if  (short_10) {
        {
          NI64 rows_74 = IL64(1);
          NI64 stepI_67 = IL64(0);
          NI64 stepJ_67 = IL64(0);
          takeInnermost_0_bufycwoyy1(w_78, (&rows_74), (&stepI_67), (&stepJ_67));
          NI64 n_120 = (*w_78).n_0;
          NI64 si_138 = (*w_78).si_0;
          NB8 X60Qx_655 = nextRun_0_bufycwoyy1(w_78);
          if  (X60Qx_655) {
            while  (NIM_TRUE) {
              {
                NI64 done_39 = IL64(0);
                if  (done_39 < rows_74) {
                  while  (NIM_TRUE) {
                    {
                      NI64 some_32 = min_3_sysvq0asl(((NI64)IL64(128)), ((NI64)(rows_74 - done_39)));
                      NI64 i_204 = ((NI64)((*w_78).i_0 + ((NI64)(done_39 * stepI_67))));
                      NI64 j_137 = ((NI64)((*w_78).j_0 + ((NI64)(done_39 * stepJ_67))));
                      NI64 k_165 = IL64(0);
                      if  (k_165 < n_120) {
                        while  (NIM_TRUE) {
                          {
                            NI64 from0_32 = ((NI64)(i_204 + ((NI64)(k_165 * si_138))));
                            NI64 r_32 = IL64(0);
                            if  (stepJ_67 == IL64(1)) {
                              {
                                if  (r_32 < some_32) {
                                  while  (NIM_TRUE) {
                                    {
                                      NU64 X60Qx_656 = plain_10_plaeghy0s(IL64(13), z_96[((NI64)(j_137 + r_32))], x_188[((NI64)(from0_32 + ((NI64)(r_32 * stepI_67))))]);
                                      z_96[((NI64)(j_137 + r_32))] = X60Qx_656;
                                      r_32 = ((NI64)(r_32 + IL64(1)));}
                                    if (!(r_32 < some_32)) break;}}
                                ;
                                XC2QXB4Qlx_34: ;}}
                            else {
                              {
                                if  (r_32 < some_32) {
                                  while  (NIM_TRUE) {
                                    {
                                      NU64 X60Qx_657 = plain_10_plaeghy0s(IL64(13), z_96[((NI64)(j_137 + ((NI64)(r_32 * stepJ_67))))], x_188[((NI64)(from0_32 + ((NI64)(r_32 * stepI_67))))]);
                                      z_96[((NI64)(j_137 + ((NI64)(r_32 * stepJ_67))))] = X60Qx_657;
                                      r_32 = ((NI64)(r_32 + IL64(1)));}
                                    if (!(r_32 < some_32)) break;}}
                                ;
                                XC2QXB4Qlx_36: ;}}
                            ;
                            k_165 = ((NI64)(k_165 + IL64(1)));}
                          if (!(k_165 < n_120)) break;}}
                      ;
                      XC2QXB4Qlx_32: ;
                      done_39 = ((NI64)(done_39 + some_32));}
                    if (!(done_39 < rows_74)) break;}}
                ;
                XC2QXB4Qlx_30: ;}
              X60Qx_655 = nextRun_0_bufycwoyy1(w_78);
              if (!(X60Qx_655)) break;}}
          ;
          XC2QXB4Qlx_28: ;
          return;}}
      ;
      {
        NI64 rows_75 = IL64(1);
        NI64 stepI_68 = IL64(0);
        NI64 stepJ_68 = IL64(0);
        takeInnermost_0_bufycwoyy1(w_78, (&rows_75), (&stepI_68), (&stepJ_68));
        NB8 X60Qx_658 = nextRun_0_bufycwoyy1(w_78);
        if  (X60Qx_658) {
          while  (NIM_TRUE) {
            {
              NI64 atI_35 = (*w_78).i_0;
              NI64 atJ_35 = (*w_78).j_0;
              NI64 row_42 = IL64(0);
              if  (row_42 < rows_75) {
                while  (NIM_TRUE) {
                  {
                    if  ((!((*w_78).sj_0 == IL64(0)))) {
                      goto XC2QXB4Qcl_45;}
                    ;
                    XC2QXB4Qcz_46: ;
                    if  ((!((*w_78).si_0 == IL64(1)))) {
                      goto XC2QXB4Qcl_45;}
                    ;
                    XC2QXB4Qct_43: ;
                    {
                      NU64 X60Qx_659 = laneLargest_0_Igr7rlr1_fol00sf7x1(IL64(13), z_96[atJ_35], x_188, atI_35, (*w_78).n_0);
                      z_96[atJ_35] = X60Qx_659;}
                    goto XC2QXB4Qce_44;
                    XC2QXB4Qcl_45: ;
                    {
                      NI64 i_205 = atI_35;
                      NI64 j_138 = atJ_35;
                      NI64 n_121 = (*w_78).n_0;
                      NI64 si_139 = (*w_78).si_0;
                      NI64 sj_105 = (*w_78).sj_0;
                      NI64 k_166 = IL64(0);
                      if  ((!(si_139 == IL64(1)))) {
                        goto XC2QXB4Qcl_49;}
                      ;
                      XC2QXB4Qcz_50: ;
                      if  ((!(sj_105 == IL64(1)))) {
                        goto XC2QXB4Qcl_49;}
                      ;
                      XC2QXB4Qct_47: ;
                      {
                        if  (k_166 < n_121) {
                          while  (NIM_TRUE) {
                            {
                              NU64 X60Qx_660 = plain_10_plaeghy0s(IL64(13), z_96[((NI64)(j_138 + k_166))], x_188[((NI64)(i_205 + k_166))]);
                              z_96[((NI64)(j_138 + k_166))] = X60Qx_660;
                              k_166 = ((NI64)(k_166 + IL64(1)));}
                            if (!(k_166 < n_121)) break;}}
                        ;
                        XC2QXB4Qlx_51: ;}
                      goto XC2QXB4Qce_48;
                      XC2QXB4Qcl_49: ;
                      {
                        if  (k_166 < n_121) {
                          while  (NIM_TRUE) {
                            {
                              NU64 X60Qx_661 = plain_10_plaeghy0s(IL64(13), z_96[((NI64)(j_138 + ((NI64)(k_166 * sj_105))))], x_188[((NI64)(i_205 + ((NI64)(k_166 * si_139))))]);
                              z_96[((NI64)(j_138 + ((NI64)(k_166 * sj_105))))] = X60Qx_661;
                              k_166 = ((NI64)(k_166 + IL64(1)));}
                            if (!(k_166 < n_121)) break;}}
                        ;
                        XC2QXB4Qlx_53: ;}
                      XC2QXB4Qce_48: ;}
                    XC2QXB4Qce_44: ;
                    atI_35 = ((NI64)(atI_35 + stepI_68));
                    atJ_35 = ((NI64)(atJ_35 + stepJ_68));
                    row_42 = ((NI64)(row_42 + IL64(1)));}
                  if (!(row_42 < rows_75)) break;}}
              ;
              XC2QXB4Qlx_41: ;}
            X60Qx_658 = nextRun_0_bufycwoyy1(w_78);
            if (!(X60Qx_658)) break;}}
        ;
        XC2QXB4Qlx_39: ;}}}
  ;}
static inline NI64 memSizeInBytes_0_I89xihr_fol00sf7x1(NI64 size_12){
  NB8 LENGC_OVF_ = NIM_FALSE;
  NI64 result_72;
  NI64 X60QconstRefTemp_0;
  LENGC_OVF_ = __builtin_mul_overflow(size_12, sizeof(NF32), &X60QconstRefTemp_0);
  result_72 = X60QconstRefTemp_0;
  if  (LENGC_OVF_) {
    goto XC2QXB4Qct_1;}
  ;
  XC2QXB4Qcz_3: ;
  if  ((!(((NI64)IL64(4611686018427387903)) < size_12))) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qct_1: ;
  {
    result_72 = ((NI64)IL64(9223372036854775807));}
  XC2QXB4Qce_2: ;
  return result_72;}
static inline NF32* getQ_8_I7al5rd1_fol00sf7x1(seq_0_I98s1ya_fol00sf7x1* s_22, NI64 i_206){
  if  ((!(i_206 < (*s_22).len_0))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
    );}
  ;
  if  ((!(IL64(0) <= i_206))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
    );}
  ;
  NF32* resultX60Qwres_0;
  {
    {
      resultX60Qwres_0 = (&(*(&(*s_22))).data_0[i_206]);
      returnLabelX60Qh_1466: ;}}
  return resultX60Qwres_0;}
static inline NF32* rowToWrite_0_I2cve961_fol00sf7x1(seq_0_I98s1ya_fol00sf7x1* s_23){
  NF32* result_74;
  NF32* X60Qx_662;
  NI64 X60Qx_663;
  {
    {
      X60Qx_663 = (*s_23).len_0;
      returnLabelX60Qh_1469: ;}}
  if  (X60Qx_663 == IL64(0)) {
    {
      X60Qx_662 = ((NF32*)((NI64)IL64(8)));}}
  else {
    {
      NF32* X60Qx_664;
      {
        {
          X60Qx_664 = (&(*(&(*s_23))).data_0[IL64(0)]);
          returnLabelX60Qh_1473: ;}}
      X60Qx_662 = ((NF32*)(&(*X60Qx_664)));}}
  ;
  result_74 = X60Qx_662;
  return result_74;}
void pairwiseComplexSum_0_I3h3n6s1_fol00sf7x1(NF32* a_11, NI64 at_262, NI64 step_27, NI64 n_122, NF32 none_24, NF32* re_19, NF32* im_19){
  NF32 r0_0 = none_24;
  NF32 i0_0 = none_24;
  if  (n_122 < IL64(4)) {
    {
      NI64 k_167 = IL64(0);
      if  (k_167 < n_122) {
        while  (NIM_TRUE) {
          {
            r0_0 = plain_2_plaeghy0s(IL64(0), r0_0, a_11[((NI64)(at_262 + ((NI64)(k_167 * step_27))))]);
            i0_0 = plain_2_plaeghy0s(IL64(0), i0_0, a_11[((NI64)(((NI64)(at_262 + ((NI64)(k_167 * step_27)))) + IL64(1)))]);
            k_167 = ((NI64)(k_167 + IL64(1)));}
          if (!(k_167 < n_122)) break;}}
      ;
      XC2QXB4Qlx_1: ;}}
  else {
    {
      if  (n_122 <= IL64(64)) {
        {
          r0_0 = a_11[at_262];
          i0_0 = a_11[((NI64)(at_262 + IL64(1)))];
          NF32 r1_0 = a_11[((NI64)(at_262 + step_27))];
          NF32 i1_0 = a_11[((NI64)(((NI64)(at_262 + step_27)) + IL64(1)))];
          NF32 r2_0 = a_11[((NI64)(at_262 + ((NI64)(IL64(2) * step_27))))];
          NF32 i2_0 = a_11[((NI64)(((NI64)(at_262 + ((NI64)(IL64(2) * step_27)))) + IL64(1)))];
          NF32 r3_0 = a_11[((NI64)(at_262 + ((NI64)(IL64(3) * step_27))))];
          NF32 i3_0 = a_11[((NI64)(((NI64)(at_262 + ((NI64)(IL64(3) * step_27)))) + IL64(1)))];
          NI64 whole_0 = ((NI64)(n_122 - ((NI64)(n_122 % IL64(4)))));
          NI64 k_168 = IL64(4);
          if  (k_168 < whole_0) {
            while  (NIM_TRUE) {
              {
                NI64 p_4 = ((NI64)(at_262 + ((NI64)(k_168 * step_27))));
                r0_0 = plain_2_plaeghy0s(IL64(0), r0_0, a_11[p_4]);
                i0_0 = plain_2_plaeghy0s(IL64(0), i0_0, a_11[((NI64)(p_4 + IL64(1)))]);
                r1_0 = plain_2_plaeghy0s(IL64(0), r1_0, a_11[((NI64)(p_4 + step_27))]);
                i1_0 = plain_2_plaeghy0s(IL64(0), i1_0, a_11[((NI64)(((NI64)(p_4 + step_27)) + IL64(1)))]);
                r2_0 = plain_2_plaeghy0s(IL64(0), r2_0, a_11[((NI64)(p_4 + ((NI64)(IL64(2) * step_27))))]);
                i2_0 = plain_2_plaeghy0s(IL64(0), i2_0, a_11[((NI64)(((NI64)(p_4 + ((NI64)(IL64(2) * step_27)))) + IL64(1)))]);
                r3_0 = plain_2_plaeghy0s(IL64(0), r3_0, a_11[((NI64)(p_4 + ((NI64)(IL64(3) * step_27))))]);
                i3_0 = plain_2_plaeghy0s(IL64(0), i3_0, a_11[((NI64)(((NI64)(p_4 + ((NI64)(IL64(3) * step_27)))) + IL64(1)))]);
                k_168 = ((NI64)(k_168 + IL64(4)));}
              if (!(k_168 < whole_0)) break;}}
          ;
          XC2QXB4Qlx_3: ;
          NF32 X60Qx_665 = plain_2_plaeghy0s(IL64(0), r0_0, r1_0);
          NF32 X60Qx_666 = plain_2_plaeghy0s(IL64(0), r2_0, r3_0);
          r0_0 = plain_2_plaeghy0s(IL64(0), X60Qx_665, X60Qx_666);
          NF32 X60Qx_667 = plain_2_plaeghy0s(IL64(0), i0_0, i1_0);
          NF32 X60Qx_668 = plain_2_plaeghy0s(IL64(0), i2_0, i3_0);
          i0_0 = plain_2_plaeghy0s(IL64(0), X60Qx_667, X60Qx_668);
          if  (k_168 < n_122) {
            while  (NIM_TRUE) {
              {
                r0_0 = plain_2_plaeghy0s(IL64(0), r0_0, a_11[((NI64)(at_262 + ((NI64)(k_168 * step_27))))]);
                i0_0 = plain_2_plaeghy0s(IL64(0), i0_0, a_11[((NI64)(((NI64)(at_262 + ((NI64)(k_168 * step_27)))) + IL64(1)))]);
                k_168 = ((NI64)(k_168 + IL64(1)));}
              if (!(k_168 < n_122)) break;}}
          ;
          XC2QXB4Qlx_5: ;}}
      else {
        {
          NI64 half_0 = ((NI64)(n_122 / IL64(2)));
          half_0 = ((NI64)(half_0 - ((NI64)(half_0 % IL64(4)))));
          NF32 r1_1 = none_24;
          NF32 i1_1 = none_24;
          pairwiseComplexSum_0_I3h3n6s1_fol00sf7x1(a_11, at_262, step_27, half_0, none_24, (&r0_0), (&i0_0));
          pairwiseComplexSum_0_I3h3n6s1_fol00sf7x1(a_11, ((NI64)(at_262 + ((NI64)(half_0 * step_27)))), step_27, ((NI64)(n_122 - half_0)), none_24, (&r1_1), (&i1_1));
          r0_0 = plain_2_plaeghy0s(IL64(0), r0_0, r1_1);
          i0_0 = plain_2_plaeghy0s(IL64(0), i0_0, i1_1);}}
      ;}}
  ;
  (*re_19) = r0_0;
  (*im_19) = i0_0;}
void rowAdded_0_Ix3p96p1_fol00sf7x1(NF32* z_97, NI64 j_139, NI64 sj_106, NF32* x_189, NI64 i_207, NI64 si_140, NI64 n_123){
  NI64 k_169 = IL64(0);
  if  ((!(si_140 == IL64(1)))) {
    goto XC2QXB4Qcl_3;}
  ;
  XC2QXB4Qcz_4: ;
  if  ((!(sj_106 == IL64(1)))) {
    goto XC2QXB4Qcl_3;}
  ;
  XC2QXB4Qct_1: ;
  {
    if  (k_169 < n_123) {
      while  (NIM_TRUE) {
        {
          NF32 X60Qx_669 = plain_2_plaeghy0s(IL64(0), z_97[((NI64)(j_139 + k_169))], x_189[((NI64)(i_207 + k_169))]);
          z_97[((NI64)(j_139 + k_169))] = X60Qx_669;
          k_169 = ((NI64)(k_169 + IL64(1)));}
        if (!(k_169 < n_123)) break;}}
    ;
    XC2QXB4Qlx_5: ;}
  goto XC2QXB4Qce_2;
  XC2QXB4Qcl_3: ;
  {
    if  (k_169 < n_123) {
      while  (NIM_TRUE) {
        {
          NF32 X60Qx_670 = plain_2_plaeghy0s(IL64(0), z_97[((NI64)(j_139 + ((NI64)(k_169 * sj_106))))], x_189[((NI64)(i_207 + ((NI64)(k_169 * si_140))))]);
          z_97[((NI64)(j_139 + ((NI64)(k_169 * sj_106))))] = X60Qx_670;
          k_169 = ((NI64)(k_169 + IL64(1)));}
        if (!(k_169 < n_123)) break;}}
    ;
    XC2QXB4Qlx_7: ;}
  XC2QXB4Qce_2: ;}
NF32 pairwiseSum_0_Iq0zft2_fol00sf7x1(NF32* a_12, NI64 at_263, NI64 step_28, NI64 n_124, NF32 none_25){
  NF32 result_76;
  if  (n_124 < IL64(8)) {
    {
      result_76 = none_25;
      NI64 k_170 = IL64(0);
      if  (k_170 < n_124) {
        while  (NIM_TRUE) {
          {
            result_76 = plain_2_plaeghy0s(IL64(0), result_76, a_12[((NI64)(at_263 + ((NI64)(k_170 * step_28))))]);
            k_170 = ((NI64)(k_170 + IL64(1)));}
          if (!(k_170 < n_124)) break;}}
      ;
      XC2QXB4Qlx_1: ;}}
  else {
    {
      if  (n_124 <= IL64(128)) {
        {
          if  (step_28 == IL64(1)) {
            {
              result_76 = pairwiseBlock_0_I664dm9_fol00sf7x1(a_12, at_263, IL64(1), n_124);}}
          else {
            {
              result_76 = pairwiseBlock_0_I664dm9_fol00sf7x1(a_12, at_263, step_28, n_124);}}
          ;}}
      else {
        {
          NI64 half_1 = ((NI64)(n_124 / IL64(2)));
          half_1 = ((NI64)(half_1 - ((NI64)(half_1 % IL64(8)))));
          NF32 X60Qx_671 = pairwiseSum_0_Iq0zft2_fol00sf7x1(a_12, at_263, step_28, half_1, none_25);
          NF32 X60Qx_672 = pairwiseSum_0_Iq0zft2_fol00sf7x1(a_12, ((NI64)(at_263 + ((NI64)(half_1 * step_28)))), step_28, ((NI64)(n_124 - half_1)), none_25);
          result_76 = plain_2_plaeghy0s(IL64(0), X60Qx_671, X60Qx_672);}}
      ;}}
  ;
  return result_76;}
void pairwiseComplexSum_0_I1wli0h1_fol00sf7x1(NF64* a_14, NI64 at_265, NI64 step_30, NI64 n_126, NF64 none_26, NF64* re_20, NF64* im_20){
  NF64 r0_1 = none_26;
  NF64 i0_1 = none_26;
  if  (n_126 < IL64(4)) {
    {
      NI64 k_171 = IL64(0);
      if  (k_171 < n_126) {
        while  (NIM_TRUE) {
          {
            r0_1 = plain_1_plaeghy0s(IL64(0), r0_1, a_14[((NI64)(at_265 + ((NI64)(k_171 * step_30))))]);
            i0_1 = plain_1_plaeghy0s(IL64(0), i0_1, a_14[((NI64)(((NI64)(at_265 + ((NI64)(k_171 * step_30)))) + IL64(1)))]);
            k_171 = ((NI64)(k_171 + IL64(1)));}
          if (!(k_171 < n_126)) break;}}
      ;
      XC2QXB4Qlx_1: ;}}
  else {
    {
      if  (n_126 <= IL64(64)) {
        {
          r0_1 = a_14[at_265];
          i0_1 = a_14[((NI64)(at_265 + IL64(1)))];
          NF64 r1_2 = a_14[((NI64)(at_265 + step_30))];
          NF64 i1_2 = a_14[((NI64)(((NI64)(at_265 + step_30)) + IL64(1)))];
          NF64 r2_1 = a_14[((NI64)(at_265 + ((NI64)(IL64(2) * step_30))))];
          NF64 i2_1 = a_14[((NI64)(((NI64)(at_265 + ((NI64)(IL64(2) * step_30)))) + IL64(1)))];
          NF64 r3_1 = a_14[((NI64)(at_265 + ((NI64)(IL64(3) * step_30))))];
          NF64 i3_1 = a_14[((NI64)(((NI64)(at_265 + ((NI64)(IL64(3) * step_30)))) + IL64(1)))];
          NI64 whole_1 = ((NI64)(n_126 - ((NI64)(n_126 % IL64(4)))));
          NI64 k_172 = IL64(4);
          if  (k_172 < whole_1) {
            while  (NIM_TRUE) {
              {
                NI64 p_5 = ((NI64)(at_265 + ((NI64)(k_172 * step_30))));
                r0_1 = plain_1_plaeghy0s(IL64(0), r0_1, a_14[p_5]);
                i0_1 = plain_1_plaeghy0s(IL64(0), i0_1, a_14[((NI64)(p_5 + IL64(1)))]);
                r1_2 = plain_1_plaeghy0s(IL64(0), r1_2, a_14[((NI64)(p_5 + step_30))]);
                i1_2 = plain_1_plaeghy0s(IL64(0), i1_2, a_14[((NI64)(((NI64)(p_5 + step_30)) + IL64(1)))]);
                r2_1 = plain_1_plaeghy0s(IL64(0), r2_1, a_14[((NI64)(p_5 + ((NI64)(IL64(2) * step_30))))]);
                i2_1 = plain_1_plaeghy0s(IL64(0), i2_1, a_14[((NI64)(((NI64)(p_5 + ((NI64)(IL64(2) * step_30)))) + IL64(1)))]);
                r3_1 = plain_1_plaeghy0s(IL64(0), r3_1, a_14[((NI64)(p_5 + ((NI64)(IL64(3) * step_30))))]);
                i3_1 = plain_1_plaeghy0s(IL64(0), i3_1, a_14[((NI64)(((NI64)(p_5 + ((NI64)(IL64(3) * step_30)))) + IL64(1)))]);
                k_172 = ((NI64)(k_172 + IL64(4)));}
              if (!(k_172 < whole_1)) break;}}
          ;
          XC2QXB4Qlx_3: ;
          NF64 X60Qx_676 = plain_1_plaeghy0s(IL64(0), r0_1, r1_2);
          NF64 X60Qx_677 = plain_1_plaeghy0s(IL64(0), r2_1, r3_1);
          r0_1 = plain_1_plaeghy0s(IL64(0), X60Qx_676, X60Qx_677);
          NF64 X60Qx_678 = plain_1_plaeghy0s(IL64(0), i0_1, i1_2);
          NF64 X60Qx_679 = plain_1_plaeghy0s(IL64(0), i2_1, i3_1);
          i0_1 = plain_1_plaeghy0s(IL64(0), X60Qx_678, X60Qx_679);
          if  (k_172 < n_126) {
            while  (NIM_TRUE) {
              {
                r0_1 = plain_1_plaeghy0s(IL64(0), r0_1, a_14[((NI64)(at_265 + ((NI64)(k_172 * step_30))))]);
                i0_1 = plain_1_plaeghy0s(IL64(0), i0_1, a_14[((NI64)(((NI64)(at_265 + ((NI64)(k_172 * step_30)))) + IL64(1)))]);
                k_172 = ((NI64)(k_172 + IL64(1)));}
              if (!(k_172 < n_126)) break;}}
          ;
          XC2QXB4Qlx_5: ;}}
      else {
        {
          NI64 half_2 = ((NI64)(n_126 / IL64(2)));
          half_2 = ((NI64)(half_2 - ((NI64)(half_2 % IL64(4)))));
          NF64 r1_3 = none_26;
          NF64 i1_3 = none_26;
          pairwiseComplexSum_0_I1wli0h1_fol00sf7x1(a_14, at_265, step_30, half_2, none_26, (&r0_1), (&i0_1));
          pairwiseComplexSum_0_I1wli0h1_fol00sf7x1(a_14, ((NI64)(at_265 + ((NI64)(half_2 * step_30)))), step_30, ((NI64)(n_126 - half_2)), none_26, (&r1_3), (&i1_3));
          r0_1 = plain_1_plaeghy0s(IL64(0), r0_1, r1_3);
          i0_1 = plain_1_plaeghy0s(IL64(0), i0_1, i1_3);}}
      ;}}
  ;
  (*re_20) = r0_1;
  (*im_20) = i0_1;}
void rowAdded_0_Izeeuvi1_fol00sf7x1(NF64* z_98, NI64 j_140, NI64 sj_107, NF64* x_190, NI64 i_209, NI64 si_141, NI64 n_127){
  NI64 k_173 = IL64(0);
  if  ((!(si_141 == IL64(1)))) {
    goto XC2QXB4Qcl_3;}
  ;
  XC2QXB4Qcz_4: ;
  if  ((!(sj_107 == IL64(1)))) {
    goto XC2QXB4Qcl_3;}
  ;
  XC2QXB4Qct_1: ;
  {
    if  (k_173 < n_127) {
      while  (NIM_TRUE) {
        {
          NF64 X60Qx_680 = plain_1_plaeghy0s(IL64(0), z_98[((NI64)(j_140 + k_173))], x_190[((NI64)(i_209 + k_173))]);
          z_98[((NI64)(j_140 + k_173))] = X60Qx_680;
          k_173 = ((NI64)(k_173 + IL64(1)));}
        if (!(k_173 < n_127)) break;}}
    ;
    XC2QXB4Qlx_5: ;}
  goto XC2QXB4Qce_2;
  XC2QXB4Qcl_3: ;
  {
    if  (k_173 < n_127) {
      while  (NIM_TRUE) {
        {
          NF64 X60Qx_681 = plain_1_plaeghy0s(IL64(0), z_98[((NI64)(j_140 + ((NI64)(k_173 * sj_107))))], x_190[((NI64)(i_209 + ((NI64)(k_173 * si_141))))]);
          z_98[((NI64)(j_140 + ((NI64)(k_173 * sj_107))))] = X60Qx_681;
          k_173 = ((NI64)(k_173 + IL64(1)));}
        if (!(k_173 < n_127)) break;}}
    ;
    XC2QXB4Qlx_7: ;}
  XC2QXB4Qce_2: ;}
NF64 pairwiseSum_0_Imglfni_fol00sf7x1(NF64* a_15, NI64 at_266, NI64 step_31, NI64 n_128, NF64 none_27){
  NF64 result_81;
  if  (n_128 < IL64(8)) {
    {
      result_81 = none_27;
      NI64 k_174 = IL64(0);
      if  (k_174 < n_128) {
        while  (NIM_TRUE) {
          {
            result_81 = plain_1_plaeghy0s(IL64(0), result_81, a_15[((NI64)(at_266 + ((NI64)(k_174 * step_31))))]);
            k_174 = ((NI64)(k_174 + IL64(1)));}
          if (!(k_174 < n_128)) break;}}
      ;
      XC2QXB4Qlx_1: ;}}
  else {
    {
      if  (n_128 <= IL64(128)) {
        {
          if  (step_31 == IL64(1)) {
            {
              result_81 = pairwiseBlock_0_Ivvzbyq_fol00sf7x1(a_15, at_266, IL64(1), n_128);}}
          else {
            {
              result_81 = pairwiseBlock_0_Ivvzbyq_fol00sf7x1(a_15, at_266, step_31, n_128);}}
          ;}}
      else {
        {
          NI64 half_3 = ((NI64)(n_128 / IL64(2)));
          half_3 = ((NI64)(half_3 - ((NI64)(half_3 % IL64(8)))));
          NF64 X60Qx_682 = pairwiseSum_0_Imglfni_fol00sf7x1(a_15, at_266, step_31, half_3, none_27);
          NF64 X60Qx_683 = pairwiseSum_0_Imglfni_fol00sf7x1(a_15, ((NI64)(at_266 + ((NI64)(half_3 * step_31)))), step_31, ((NI64)(n_128 - half_3)), none_27);
          result_81 = plain_1_plaeghy0s(IL64(0), X60Qx_682, X60Qx_683);}}
      ;}}
  ;
  return result_81;}
static inline NF32 pairwiseBlock_0_I664dm9_fol00sf7x1(NF32* a_17, NI64 at_268, NI64 step_33, NI64 n_130){
  NF32 result_85;
  NF32 r0_2 = a_17[at_268];
  NF32 r1_4 = a_17[((NI64)(at_268 + step_33))];
  NF32 r2_2 = a_17[((NI64)(at_268 + ((NI64)(IL64(2) * step_33))))];
  NF32 r3_2 = a_17[((NI64)(at_268 + ((NI64)(IL64(3) * step_33))))];
  NF32 r4_0 = a_17[((NI64)(at_268 + ((NI64)(IL64(4) * step_33))))];
  NF32 r5_0 = a_17[((NI64)(at_268 + ((NI64)(IL64(5) * step_33))))];
  NF32 r6_0 = a_17[((NI64)(at_268 + ((NI64)(IL64(6) * step_33))))];
  NF32 r7_0 = a_17[((NI64)(at_268 + ((NI64)(IL64(7) * step_33))))];
  NI64 whole_2 = ((NI64)(n_130 - ((NI64)(n_130 % IL64(8)))));
  NI64 k_175 = IL64(8);
  if  (k_175 < whole_2) {
    while  (NIM_TRUE) {
      {
        NI64 p_6 = ((NI64)(at_268 + ((NI64)(k_175 * step_33))));
        r0_2 = plain_2_plaeghy0s(IL64(0), r0_2, a_17[p_6]);
        r1_4 = plain_2_plaeghy0s(IL64(0), r1_4, a_17[((NI64)(p_6 + step_33))]);
        r2_2 = plain_2_plaeghy0s(IL64(0), r2_2, a_17[((NI64)(p_6 + ((NI64)(IL64(2) * step_33))))]);
        r3_2 = plain_2_plaeghy0s(IL64(0), r3_2, a_17[((NI64)(p_6 + ((NI64)(IL64(3) * step_33))))]);
        r4_0 = plain_2_plaeghy0s(IL64(0), r4_0, a_17[((NI64)(p_6 + ((NI64)(IL64(4) * step_33))))]);
        r5_0 = plain_2_plaeghy0s(IL64(0), r5_0, a_17[((NI64)(p_6 + ((NI64)(IL64(5) * step_33))))]);
        r6_0 = plain_2_plaeghy0s(IL64(0), r6_0, a_17[((NI64)(p_6 + ((NI64)(IL64(6) * step_33))))]);
        r7_0 = plain_2_plaeghy0s(IL64(0), r7_0, a_17[((NI64)(p_6 + ((NI64)(IL64(7) * step_33))))]);
        k_175 = ((NI64)(k_175 + IL64(8)));}
      if (!(k_175 < whole_2)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  NF32 X60Qx_684 = plain_2_plaeghy0s(IL64(0), r0_2, r1_4);
  NF32 X60Qx_685 = plain_2_plaeghy0s(IL64(0), r2_2, r3_2);
  NF32 X60Qx_686 = plain_2_plaeghy0s(IL64(0), X60Qx_684, X60Qx_685);
  NF32 X60Qx_687 = plain_2_plaeghy0s(IL64(0), r4_0, r5_0);
  NF32 X60Qx_688 = plain_2_plaeghy0s(IL64(0), r6_0, r7_0);
  NF32 X60Qx_689 = plain_2_plaeghy0s(IL64(0), X60Qx_687, X60Qx_688);
  result_85 = plain_2_plaeghy0s(IL64(0), X60Qx_686, X60Qx_689);
  if  (k_175 < n_130) {
    while  (NIM_TRUE) {
      {
        result_85 = plain_2_plaeghy0s(IL64(0), result_85, a_17[((NI64)(at_268 + ((NI64)(k_175 * step_33))))]);
        k_175 = ((NI64)(k_175 + IL64(1)));}
      if (!(k_175 < n_130)) break;}}
  ;
  XC2QXB4Qlx_3: ;
  return result_85;}
static inline NF64 pairwiseBlock_0_Ivvzbyq_fol00sf7x1(NF64* a_18, NI64 at_269, NI64 step_34, NI64 n_131){
  NF64 result_89;
  NF64 r0_3 = a_18[at_269];
  NF64 r1_5 = a_18[((NI64)(at_269 + step_34))];
  NF64 r2_3 = a_18[((NI64)(at_269 + ((NI64)(IL64(2) * step_34))))];
  NF64 r3_3 = a_18[((NI64)(at_269 + ((NI64)(IL64(3) * step_34))))];
  NF64 r4_1 = a_18[((NI64)(at_269 + ((NI64)(IL64(4) * step_34))))];
  NF64 r5_1 = a_18[((NI64)(at_269 + ((NI64)(IL64(5) * step_34))))];
  NF64 r6_1 = a_18[((NI64)(at_269 + ((NI64)(IL64(6) * step_34))))];
  NF64 r7_1 = a_18[((NI64)(at_269 + ((NI64)(IL64(7) * step_34))))];
  NI64 whole_3 = ((NI64)(n_131 - ((NI64)(n_131 % IL64(8)))));
  NI64 k_176 = IL64(8);
  if  (k_176 < whole_3) {
    while  (NIM_TRUE) {
      {
        NI64 p_7 = ((NI64)(at_269 + ((NI64)(k_176 * step_34))));
        r0_3 = plain_1_plaeghy0s(IL64(0), r0_3, a_18[p_7]);
        r1_5 = plain_1_plaeghy0s(IL64(0), r1_5, a_18[((NI64)(p_7 + step_34))]);
        r2_3 = plain_1_plaeghy0s(IL64(0), r2_3, a_18[((NI64)(p_7 + ((NI64)(IL64(2) * step_34))))]);
        r3_3 = plain_1_plaeghy0s(IL64(0), r3_3, a_18[((NI64)(p_7 + ((NI64)(IL64(3) * step_34))))]);
        r4_1 = plain_1_plaeghy0s(IL64(0), r4_1, a_18[((NI64)(p_7 + ((NI64)(IL64(4) * step_34))))]);
        r5_1 = plain_1_plaeghy0s(IL64(0), r5_1, a_18[((NI64)(p_7 + ((NI64)(IL64(5) * step_34))))]);
        r6_1 = plain_1_plaeghy0s(IL64(0), r6_1, a_18[((NI64)(p_7 + ((NI64)(IL64(6) * step_34))))]);
        r7_1 = plain_1_plaeghy0s(IL64(0), r7_1, a_18[((NI64)(p_7 + ((NI64)(IL64(7) * step_34))))]);
        k_176 = ((NI64)(k_176 + IL64(8)));}
      if (!(k_176 < whole_3)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  NF64 X60Qx_690 = plain_1_plaeghy0s(IL64(0), r0_3, r1_5);
  NF64 X60Qx_691 = plain_1_plaeghy0s(IL64(0), r2_3, r3_3);
  NF64 X60Qx_692 = plain_1_plaeghy0s(IL64(0), X60Qx_690, X60Qx_691);
  NF64 X60Qx_693 = plain_1_plaeghy0s(IL64(0), r4_1, r5_1);
  NF64 X60Qx_694 = plain_1_plaeghy0s(IL64(0), r6_1, r7_1);
  NF64 X60Qx_695 = plain_1_plaeghy0s(IL64(0), X60Qx_693, X60Qx_694);
  result_89 = plain_1_plaeghy0s(IL64(0), X60Qx_692, X60Qx_695);
  if  (k_176 < n_131) {
    while  (NIM_TRUE) {
      {
        result_89 = plain_1_plaeghy0s(IL64(0), result_89, a_18[((NI64)(at_269 + ((NI64)(k_176 * step_34))))]);
        k_176 = ((NI64)(k_176 + IL64(1)));}
      if (!(k_176 < n_131)) break;}}
  ;
  XC2QXB4Qlx_3: ;
  return result_89;}
void eQdestroy_1_I85n7w9_fol00sf7x1(seq_0_I98s1ya_fol00sf7x1 s_49){
  if  ((!(s_49.data_0 == NIM_NIL))) {
    {
      NI64 i_216 = IL64(0);
      XC2QXB4Qlx_1: ;
      NB8 fenced_5;
      {
        {
          fenced_5 = NIM_FALSE;
          returnLabelX60Qh_1526: ;}}
      dealloc_1_sysvq0asl(((void*)((void*)s_49.data_0)));
      seqFenceExit_0_sysvq0asl(fenced_5);}}
  ;}
void eQdestroyQ_SX47atherX2e0X2efol00sf7x1_0_fol00sf7x1(Gather_0_fol00sf7x1* dest_0){
  {
    seq_0_Iotb7mc_alg6wab0a sX60Qh_1585 = (*dest_0).core_0;
    {
      if  ((!(sX60Qh_1585.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_1586 = IL64(0);
          XC2QXB4QlxX60Qh_1587: ;
          NB8 fencedX60Qh_1588;
          {
            {
              fencedX60Qh_1588 = NIM_FALSE;
              returnLabelX60Qh_1591: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1585.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_1588);}}
      ;
      returnLabelX60Qh_1589: ;}}}
static inline void seqFenceExit_0_sysvq0asl(NB8 fenced_0){
  }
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
static inline NI64 len_3_I12oavy1_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_15){
  NI64 result_13;
  result_13 = s_15.len_0;
  return result_13;}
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
static inline NF32* rowOf_0_Ie8l312_ariqv3zzs(Numbers_0_Id2xy7l_ariqv3zzs* x_95){
  NF32* result_0;
  result_0 = (*x_95).first_0;
  return result_0;}
static inline NF32* rowToWrite_0_Iav7ru5_ariqv3zzs(Numbers_0_Id2xy7l_ariqv3zzs* x_96){
  NF32* result_1;
  result_1 = (*x_96).first_0;
  return result_1;}
static inline NI64 len_0_Iowabi61_ariqv3zzs(Numbers_0_Id2xy7l_ariqv3zzs* x_97){
  NI64 result_2;
  result_2 = (*x_97).count_0;
  return result_2;}
static inline NF32 plain_2_plaeghy0s(BinaryOp_0_opsouyxpu op_2, NF32 a_2, NF32 b_2){
  NF32 result_1;
  switch (op_2){
    case IL64(0):
    {
      {
        result_1 = single_1_sincritmb(((NF64)(((NF64)a_2) + ((NF64)b_2))));}}
    break;
    case IL64(1):
    {
      {
        result_1 = single_1_sincritmb(((NF64)(((NF64)a_2) - ((NF64)b_2))));}}
    break;
    case IL64(2):
    {
      {
        result_1 = single_1_sincritmb(((NF64)(((NF64)a_2) * ((NF64)b_2))));}}
    break;
    case IL64(3):
    {
      {
        result_1 = single_1_sincritmb(((NF64)(((NF64)a_2) / ((NF64)b_2))));}}
    break;
    case IL64(12):
    {
      {
        NF32 X60Qx_2;
        if  (b_2 < a_2) {
          goto XC2QXB4Qct_1;}
        ;
        XC2QXB4Qcz_4: ;
        if  (a_2 == a_2) {
          goto XC2QXB4Qcl_3;}
        ;
        XC2QXB4Qct_1: ;
        {
          X60Qx_2 = a_2;}
        goto XC2QXB4Qce_2;
        XC2QXB4Qcl_3: ;
        {
          X60Qx_2 = b_2;}
        XC2QXB4Qce_2: ;
        result_1 = X60Qx_2;}}
    break;
    default:
    {
      {
        NF32 X60Qx_3;
        if  (a_2 < b_2) {
          goto XC2QXB4Qct_5;}
        ;
        XC2QXB4Qcz_8: ;
        if  (a_2 == a_2) {
          goto XC2QXB4Qcl_7;}
        ;
        XC2QXB4Qct_5: ;
        {
          X60Qx_3 = a_2;}
        goto XC2QXB4Qce_6;
        XC2QXB4Qcl_7: ;
        {
          X60Qx_3 = b_2;}
        XC2QXB4Qce_6: ;
        result_1 = X60Qx_3;}}
    break;}
  return result_1;}
static inline NF64* rowOf_0_I4v07vq_ariqv3zzs(Numbers_0_I7tianu1_ariqv3zzs* x_98){
  NF64* result_3;
  result_3 = (*x_98).first_0;
  return result_3;}
static inline NF64* rowToWrite_0_I9thl401_ariqv3zzs(Numbers_0_I7tianu1_ariqv3zzs* x_99){
  NF64* result_4;
  result_4 = (*x_99).first_0;
  return result_4;}
static inline NI64 len_0_Ih1a9gj1_ariqv3zzs(Numbers_0_I7tianu1_ariqv3zzs* x_100){
  NI64 result_5;
  result_5 = (*x_100).count_0;
  return result_5;}
static inline NF64 plain_1_plaeghy0s(BinaryOp_0_opsouyxpu op_1, NF64 a_1, NF64 b_1){
  NF64 result_0;
  switch (op_1){
    case IL64(0):
    {
      {
        result_0 = ((NF64)(a_1 + b_1));}}
    break;
    case IL64(1):
    {
      {
        result_0 = ((NF64)(a_1 - b_1));}}
    break;
    case IL64(2):
    {
      {
        result_0 = ((NF64)(a_1 * b_1));}}
    break;
    case IL64(3):
    {
      {
        result_0 = ((NF64)(a_1 / b_1));}}
    break;
    case IL64(12):
    {
      {
        NF64 X60Qx_0;
        if  (b_1 < a_1) {
          goto XC2QXB4Qct_1;}
        ;
        XC2QXB4Qcz_4: ;
        if  (a_1 == a_1) {
          goto XC2QXB4Qcl_3;}
        ;
        XC2QXB4Qct_1: ;
        {
          X60Qx_0 = a_1;}
        goto XC2QXB4Qce_2;
        XC2QXB4Qcl_3: ;
        {
          X60Qx_0 = b_1;}
        XC2QXB4Qce_2: ;
        result_0 = X60Qx_0;}}
    break;
    default:
    {
      {
        NF64 X60Qx_1;
        if  (a_1 < b_1) {
          goto XC2QXB4Qct_5;}
        ;
        XC2QXB4Qcz_8: ;
        if  (a_1 == a_1) {
          goto XC2QXB4Qcl_7;}
        ;
        XC2QXB4Qct_5: ;
        {
          X60Qx_1 = a_1;}
        goto XC2QXB4Qce_6;
        XC2QXB4Qcl_7: ;
        {
          X60Qx_1 = b_1;}
        XC2QXB4Qce_6: ;
        result_0 = X60Qx_1;}}
    break;}
  return result_0;}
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
static inline NI8* rowOf_0_Ilbemjb_ariqv3zzs(Numbers_0_I3p523h_ariqv3zzs* x_101){
  NI8* result_6;
  result_6 = (*x_101).first_0;
  return result_6;}
static inline NI8* rowToWrite_0_Ihoqwip_ariqv3zzs(Numbers_0_I3p523h_ariqv3zzs* x_102){
  NI8* result_7;
  result_7 = (*x_102).first_0;
  return result_7;}
static inline NI64 len_0_Irgv38l1_ariqv3zzs(Numbers_0_I3p523h_ariqv3zzs* x_103){
  NI64 result_8;
  result_8 = (*x_103).count_0;
  return result_8;}
static inline NI64 plusQpercentQ_3_sysvq0asl(NI64 x_137, NI64 y_94){
  NI64 result_5;
  result_5 = ((NI64)((NU64)(((NU64)x_137) + ((NU64)y_94))));
  return result_5;}
static inline NI64 starQpercentQ_3_sysvq0asl(NI64 x_145, NI64 y_102){
  NI64 result_13;
  result_13 = ((NI64)((NU64)(((NU64)x_145) * ((NU64)y_102))));
  return result_13;}
static inline NI16* rowOf_0_I342s3j_ariqv3zzs(Numbers_0_Iwwxxzg1_ariqv3zzs* x_104){
  NI16* result_9;
  result_9 = (*x_104).first_0;
  return result_9;}
static inline NI16* rowToWrite_0_Iazl6ii_ariqv3zzs(Numbers_0_Iwwxxzg1_ariqv3zzs* x_105){
  NI16* result_10;
  result_10 = (*x_105).first_0;
  return result_10;}
static inline NI64 len_0_Izhjagx_ariqv3zzs(Numbers_0_Iwwxxzg1_ariqv3zzs* x_106){
  NI64 result_11;
  result_11 = (*x_106).count_0;
  return result_11;}
static inline NI32* rowOf_0_Ic4kp3p_ariqv3zzs(Numbers_0_Ialug1c1_ariqv3zzs* x_107){
  NI32* result_12;
  result_12 = (*x_107).first_0;
  return result_12;}
static inline NI32* rowToWrite_0_Ihvylob1_ariqv3zzs(Numbers_0_Ialug1c1_ariqv3zzs* x_108){
  NI32* result_13;
  result_13 = (*x_108).first_0;
  return result_13;}
static inline NI64 len_0_Icz75x61_ariqv3zzs(Numbers_0_Ialug1c1_ariqv3zzs* x_109){
  NI64 result_14;
  result_14 = (*x_109).count_0;
  return result_14;}
static inline NI64* rowOf_0_Iy6m9nj1_ariqv3zzs(Numbers_0_Iupjo531_ariqv3zzs* x_110){
  NI64* result_15;
  result_15 = (*x_110).first_0;
  return result_15;}
static inline NI64* rowToWrite_0_Ifb1cmu_ariqv3zzs(Numbers_0_Iupjo531_ariqv3zzs* x_111){
  NI64* result_16;
  result_16 = (*x_111).first_0;
  return result_16;}
static inline NI64 len_0_Iiqbavh1_ariqv3zzs(Numbers_0_Iupjo531_ariqv3zzs* x_112){
  NI64 result_17;
  result_17 = (*x_112).count_0;
  return result_17;}
static inline NU8* rowOf_0_Id7dtt11_ariqv3zzs(Numbers_0_Il34eg8_ariqv3zzs* x_113){
  NU8* result_18;
  result_18 = (*x_113).first_0;
  return result_18;}
static inline NU8* rowToWrite_0_Isrcaug_ariqv3zzs(Numbers_0_Il34eg8_ariqv3zzs* x_114){
  NU8* result_19;
  result_19 = (*x_114).first_0;
  return result_19;}
static inline NI64 len_0_Iqyahq71_ariqv3zzs(Numbers_0_Il34eg8_ariqv3zzs* x_115){
  NI64 result_20;
  result_20 = (*x_115).count_0;
  return result_20;}
static inline NU16* rowOf_0_I7qn175_ariqv3zzs(Numbers_0_Ipwo682_ariqv3zzs* x_116){
  NU16* result_21;
  result_21 = (*x_116).first_0;
  return result_21;}
static inline NU16* rowToWrite_0_I1fflnj1_ariqv3zzs(Numbers_0_Ipwo682_ariqv3zzs* x_117){
  NU16* result_22;
  result_22 = (*x_117).first_0;
  return result_22;}
static inline NI64 len_0_Ilkkevw_ariqv3zzs(Numbers_0_Ipwo682_ariqv3zzs* x_118){
  NI64 result_23;
  result_23 = (*x_118).count_0;
  return result_23;}
static inline NU32* rowOf_0_Iyo46di1_ariqv3zzs(Numbers_0_Iyonsx01_ariqv3zzs* x_119){
  NU32* result_24;
  result_24 = (*x_119).first_0;
  return result_24;}
static inline NU32* rowToWrite_0_Ii4lg0s_ariqv3zzs(Numbers_0_Iyonsx01_ariqv3zzs* x_120){
  NU32* result_25;
  result_25 = (*x_120).first_0;
  return result_25;}
static inline NI64 len_0_Itfo6sc1_ariqv3zzs(Numbers_0_Iyonsx01_ariqv3zzs* x_121){
  NI64 result_26;
  result_26 = (*x_121).count_0;
  return result_26;}
static inline NU64* rowOf_0_I7rcdni_ariqv3zzs(Numbers_0_Ikiqn6s1_ariqv3zzs* x_122){
  NU64* result_27;
  result_27 = (*x_122).first_0;
  return result_27;}
static inline NU64* rowToWrite_0_Iev0opv1_ariqv3zzs(Numbers_0_Ikiqn6s1_ariqv3zzs* x_123){
  NU64* result_28;
  result_28 = (*x_123).first_0;
  return result_28;}
static inline NI64 len_0_Ijeewhb1_ariqv3zzs(Numbers_0_Ikiqn6s1_ariqv3zzs* x_124){
  NI64 result_29;
  result_29 = (*x_124).count_0;
  return result_29;}
static inline NF64 productRe_0_coml2yl7h1(NF64 ar_0, NF64 ai_0, NF64 br_0, NF64 bi_0, NB8 narrow_2){
  NF64 result_8;
  NF64 X60Qx_7;
  if  (narrow_2) {
    {
      NF64 X60Qx_8;
      if  (narrow_2) {
        {
          NF64 X60Qx_9 = toSingle_0_sincritmb(((NF64)(ar_0 * br_0)));
          X60Qx_8 = X60Qx_9;}}
      else {
        {
          X60Qx_8 = ((NF64)(ar_0 * br_0));}}
      ;
      NF64 X60Qx_10;
      if  (narrow_2) {
        {
          NF64 X60Qx_11 = toSingle_0_sincritmb(((NF64)(ai_0 * bi_0)));
          X60Qx_10 = X60Qx_11;}}
      else {
        {
          X60Qx_10 = ((NF64)(ai_0 * bi_0));}}
      ;
      NF64 X60Qx_12 = toSingle_0_sincritmb(((NF64)(X60Qx_8 - X60Qx_10)));
      X60Qx_7 = X60Qx_12;}}
  else {
    {
      NF64 X60Qx_13;
      if  (narrow_2) {
        {
          NF64 X60Qx_14 = toSingle_0_sincritmb(((NF64)(ar_0 * br_0)));
          X60Qx_13 = X60Qx_14;}}
      else {
        {
          X60Qx_13 = ((NF64)(ar_0 * br_0));}}
      ;
      NF64 X60Qx_15;
      if  (narrow_2) {
        {
          NF64 X60Qx_16 = toSingle_0_sincritmb(((NF64)(ai_0 * bi_0)));
          X60Qx_15 = X60Qx_16;}}
      else {
        {
          X60Qx_15 = ((NF64)(ai_0 * bi_0));}}
      ;
      X60Qx_7 = ((NF64)(X60Qx_13 - X60Qx_15));}}
  ;
  result_8 = X60Qx_7;
  return result_8;}
static inline NF64 productIm_0_coml2yl7h1(NF64 ar_1, NF64 ai_1, NF64 br_1, NF64 bi_1, NB8 narrow_3){
  NF64 result_9;
  NF64 X60Qx_17;
  if  (narrow_3) {
    {
      NF64 X60Qx_18;
      if  (narrow_3) {
        {
          NF64 X60Qx_19 = toSingle_0_sincritmb(((NF64)(ar_1 * bi_1)));
          X60Qx_18 = X60Qx_19;}}
      else {
        {
          X60Qx_18 = ((NF64)(ar_1 * bi_1));}}
      ;
      NF64 X60Qx_20;
      if  (narrow_3) {
        {
          NF64 X60Qx_21 = toSingle_0_sincritmb(((NF64)(ai_1 * br_1)));
          X60Qx_20 = X60Qx_21;}}
      else {
        {
          X60Qx_20 = ((NF64)(ai_1 * br_1));}}
      ;
      NF64 X60Qx_22 = toSingle_0_sincritmb(((NF64)(X60Qx_18 + X60Qx_20)));
      X60Qx_17 = X60Qx_22;}}
  else {
    {
      NF64 X60Qx_23;
      if  (narrow_3) {
        {
          NF64 X60Qx_24 = toSingle_0_sincritmb(((NF64)(ar_1 * bi_1)));
          X60Qx_23 = X60Qx_24;}}
      else {
        {
          X60Qx_23 = ((NF64)(ar_1 * bi_1));}}
      ;
      NF64 X60Qx_25;
      if  (narrow_3) {
        {
          NF64 X60Qx_26 = toSingle_0_sincritmb(((NF64)(ai_1 * br_1)));
          X60Qx_25 = X60Qx_26;}}
      else {
        {
          X60Qx_25 = ((NF64)(ai_1 * br_1));}}
      ;
      X60Qx_17 = ((NF64)(X60Qx_23 + X60Qx_25));}}
  ;
  result_9 = X60Qx_17;
  return result_9;}
static inline NF32 single_1_sincritmb(NF64 x_1){
  NF32 result_1;
  result_1 = ((NF32)x_1);
  return result_1;}
static inline NF64 plus_0_coml2yl7h1(NF64 a_0, NF64 b_0, NB8 narrow_1){
  NF64 result_7;
  NF64 X60Qx_5;
  if  (narrow_1) {
    {
      NF64 X60Qx_6 = toSingle_0_sincritmb(((NF64)(a_0 + b_0)));
      X60Qx_5 = X60Qx_6;}}
  else {
    {
      X60Qx_5 = ((NF64)(a_0 + b_0));}}
  ;
  result_7 = X60Qx_5;
  return result_7;}
static inline void zeroMem_0_sysvq0asl(void* dest_10, NI64 size_9){
  memset(dest_10, ((int)IL64(0)), ((size_t)size_9));}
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
static inline NI8 plain_3_plaeghy0s(BinaryOp_0_opsouyxpu op_3, NI8 a_3, NI8 b_3){
  NI8 result_2;
  switch (op_3){
    case IL64(0):
    {
      {
        result_2 = plus_0_wraio4z7v1(a_3, b_3);}}
    break;
    case IL64(1):
    {
      {
        result_2 = minus_0_wraio4z7v1(a_3, b_3);}}
    break;
    case IL64(2):
    {
      {
        result_2 = times_0_wraio4z7v1(a_3, b_3);}}
    break;
    case IL64(12):
    {
      {
        NI8 X60Qx_4;
        if  (b_3 <= a_3) {
          {
            X60Qx_4 = a_3;}}
        else {
          {
            X60Qx_4 = b_3;}}
        ;
        result_2 = X60Qx_4;}}
    break;
    default:
    {
      {
        NI8 X60Qx_5;
        if  (a_3 <= b_3) {
          {
            X60Qx_5 = a_3;}}
        else {
          {
            X60Qx_5 = b_3;}}
        ;
        result_2 = X60Qx_5;}}
    break;}
  return result_2;}
static inline NI16 plain_4_plaeghy0s(BinaryOp_0_opsouyxpu op_4, NI16 a_4, NI16 b_4){
  NI16 result_3;
  switch (op_4){
    case IL64(0):
    {
      {
        result_3 = plus_1_wraio4z7v1(a_4, b_4);}}
    break;
    case IL64(1):
    {
      {
        result_3 = minus_1_wraio4z7v1(a_4, b_4);}}
    break;
    case IL64(2):
    {
      {
        result_3 = times_1_wraio4z7v1(a_4, b_4);}}
    break;
    case IL64(12):
    {
      {
        NI16 X60Qx_6;
        if  (b_4 <= a_4) {
          {
            X60Qx_6 = a_4;}}
        else {
          {
            X60Qx_6 = b_4;}}
        ;
        result_3 = X60Qx_6;}}
    break;
    default:
    {
      {
        NI16 X60Qx_7;
        if  (a_4 <= b_4) {
          {
            X60Qx_7 = a_4;}}
        else {
          {
            X60Qx_7 = b_4;}}
        ;
        result_3 = X60Qx_7;}}
    break;}
  return result_3;}
static inline NI32 plain_5_plaeghy0s(BinaryOp_0_opsouyxpu op_5, NI32 a_5, NI32 b_5){
  NI32 result_4;
  switch (op_5){
    case IL64(0):
    {
      {
        result_4 = plus_2_wraio4z7v1(a_5, b_5);}}
    break;
    case IL64(1):
    {
      {
        result_4 = minus_2_wraio4z7v1(a_5, b_5);}}
    break;
    case IL64(2):
    {
      {
        result_4 = times_2_wraio4z7v1(a_5, b_5);}}
    break;
    case IL64(12):
    {
      {
        NI32 X60Qx_8;
        if  (b_5 <= a_5) {
          {
            X60Qx_8 = a_5;}}
        else {
          {
            X60Qx_8 = b_5;}}
        ;
        result_4 = X60Qx_8;}}
    break;
    default:
    {
      {
        NI32 X60Qx_9;
        if  (a_5 <= b_5) {
          {
            X60Qx_9 = a_5;}}
        else {
          {
            X60Qx_9 = b_5;}}
        ;
        result_4 = X60Qx_9;}}
    break;}
  return result_4;}
static inline NI64 plain_6_plaeghy0s(BinaryOp_0_opsouyxpu op_6, NI64 a_6, NI64 b_6){
  NI64 result_5;
  switch (op_6){
    case IL64(0):
    {
      {
        result_5 = plus_3_wraio4z7v1(a_6, b_6);}}
    break;
    case IL64(1):
    {
      {
        result_5 = minus_3_wraio4z7v1(a_6, b_6);}}
    break;
    case IL64(2):
    {
      {
        result_5 = times_3_wraio4z7v1(a_6, b_6);}}
    break;
    case IL64(12):
    {
      {
        NI64 X60Qx_10;
        if  (b_6 <= a_6) {
          {
            X60Qx_10 = a_6;}}
        else {
          {
            X60Qx_10 = b_6;}}
        ;
        result_5 = X60Qx_10;}}
    break;
    default:
    {
      {
        NI64 X60Qx_11;
        if  (a_6 <= b_6) {
          {
            X60Qx_11 = a_6;}}
        else {
          {
            X60Qx_11 = b_6;}}
        ;
        result_5 = X60Qx_11;}}
    break;}
  return result_5;}
static inline NU8 plain_7_plaeghy0s(BinaryOp_0_opsouyxpu op_7, NU8 a_7, NU8 b_7){
  NU8 result_6;
  switch (op_7){
    case IL64(0):
    {
      {
        result_6 = plus_4_wraio4z7v1(a_7, b_7);}}
    break;
    case IL64(1):
    {
      {
        result_6 = minus_4_wraio4z7v1(a_7, b_7);}}
    break;
    case IL64(2):
    {
      {
        result_6 = times_4_wraio4z7v1(a_7, b_7);}}
    break;
    case IL64(12):
    {
      {
        NU8 X60Qx_12;
        if  (b_7 <= a_7) {
          {
            X60Qx_12 = a_7;}}
        else {
          {
            X60Qx_12 = b_7;}}
        ;
        result_6 = X60Qx_12;}}
    break;
    default:
    {
      {
        NU8 X60Qx_13;
        if  (a_7 <= b_7) {
          {
            X60Qx_13 = a_7;}}
        else {
          {
            X60Qx_13 = b_7;}}
        ;
        result_6 = X60Qx_13;}}
    break;}
  return result_6;}
static inline NU16 plain_8_plaeghy0s(BinaryOp_0_opsouyxpu op_8, NU16 a_8, NU16 b_8){
  NU16 result_7;
  switch (op_8){
    case IL64(0):
    {
      {
        result_7 = plus_5_wraio4z7v1(a_8, b_8);}}
    break;
    case IL64(1):
    {
      {
        result_7 = minus_5_wraio4z7v1(a_8, b_8);}}
    break;
    case IL64(2):
    {
      {
        result_7 = times_5_wraio4z7v1(a_8, b_8);}}
    break;
    case IL64(12):
    {
      {
        NU16 X60Qx_14;
        if  (b_8 <= a_8) {
          {
            X60Qx_14 = a_8;}}
        else {
          {
            X60Qx_14 = b_8;}}
        ;
        result_7 = X60Qx_14;}}
    break;
    default:
    {
      {
        NU16 X60Qx_15;
        if  (a_8 <= b_8) {
          {
            X60Qx_15 = a_8;}}
        else {
          {
            X60Qx_15 = b_8;}}
        ;
        result_7 = X60Qx_15;}}
    break;}
  return result_7;}
static inline NU32 plain_9_plaeghy0s(BinaryOp_0_opsouyxpu op_9, NU32 a_9, NU32 b_9){
  NU32 result_8;
  switch (op_9){
    case IL64(0):
    {
      {
        result_8 = plus_6_wraio4z7v1(a_9, b_9);}}
    break;
    case IL64(1):
    {
      {
        result_8 = minus_6_wraio4z7v1(a_9, b_9);}}
    break;
    case IL64(2):
    {
      {
        result_8 = times_6_wraio4z7v1(a_9, b_9);}}
    break;
    case IL64(12):
    {
      {
        NU32 X60Qx_16;
        if  (b_9 <= a_9) {
          {
            X60Qx_16 = a_9;}}
        else {
          {
            X60Qx_16 = b_9;}}
        ;
        result_8 = X60Qx_16;}}
    break;
    default:
    {
      {
        NU32 X60Qx_17;
        if  (a_9 <= b_9) {
          {
            X60Qx_17 = a_9;}}
        else {
          {
            X60Qx_17 = b_9;}}
        ;
        result_8 = X60Qx_17;}}
    break;}
  return result_8;}
static inline NU64 plain_10_plaeghy0s(BinaryOp_0_opsouyxpu op_10, NU64 a_10, NU64 b_10){
  NU64 result_9;
  switch (op_10){
    case IL64(0):
    {
      {
        result_9 = plus_7_wraio4z7v1(a_10, b_10);}}
    break;
    case IL64(1):
    {
      {
        result_9 = minus_7_wraio4z7v1(a_10, b_10);}}
    break;
    case IL64(2):
    {
      {
        result_9 = times_7_wraio4z7v1(a_10, b_10);}}
    break;
    case IL64(12):
    {
      {
        NU64 X60Qx_18;
        if  (b_10 <= a_10) {
          {
            X60Qx_18 = a_10;}}
        else {
          {
            X60Qx_18 = b_10;}}
        ;
        result_9 = X60Qx_18;}}
    break;
    default:
    {
      {
        NU64 X60Qx_19;
        if  (a_10 <= b_10) {
          {
            X60Qx_19 = a_10;}}
        else {
          {
            X60Qx_19 = b_10;}}
        ;
        result_9 = X60Qx_19;}}
    break;}
  return result_9;}
static inline NF64* rowToWrite_0_I89wz3t_cpuy20tdr1(seq_0_Izimvvd1_ans73xenm* s_30){
  NF64* result_104;
  NF64* X60Qx_753;
  NI64 X60Qx_754;
  {
    {
      X60Qx_754 = (*s_30).len_0;
      returnLabelX60Qh_1296: ;}}
  if  (X60Qx_754 == IL64(0)) {
    {
      X60Qx_753 = ((NF64*)((NI64)IL64(8)));}}
  else {
    {
      NF64* X60Qx_755;
      {
        {
          X60Qx_755 = (&(*(&(*s_30))).data_0[IL64(0)]);
          returnLabelX60Qh_1300: ;}}
      X60Qx_753 = ((NF64*)(&(*X60Qx_755)));}}
  ;
  result_104 = X60Qx_753;
  return result_104;}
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
static inline NF64 toSingle_0_sincritmb(NF64 x_0){
  NF64 result_0;
  result_0 = ((NF64)((NF32)x_0));
  return result_0;}
static inline NI8 plus_0_wraio4z7v1(NI8 a_0, NI8 b_0){
  NI8 result_0;
  result_0 = plusQpercentQ_0_sysvq0asl(a_0, b_0);
  return result_0;}
static inline NI8 minus_0_wraio4z7v1(NI8 a_1, NI8 b_1){
  NI8 result_1;
  result_1 = minusQpercentQ_0_sysvq0asl(a_1, b_1);
  return result_1;}
static inline NI8 times_0_wraio4z7v1(NI8 a_2, NI8 b_2){
  NI8 result_2;
  result_2 = starQpercentQ_0_sysvq0asl(a_2, b_2);
  return result_2;}
static inline NI16 plus_1_wraio4z7v1(NI16 a_3, NI16 b_3){
  NI16 result_3;
  result_3 = plusQpercentQ_1_sysvq0asl(a_3, b_3);
  return result_3;}
static inline NI16 minus_1_wraio4z7v1(NI16 a_4, NI16 b_4){
  NI16 result_4;
  result_4 = minusQpercentQ_1_sysvq0asl(a_4, b_4);
  return result_4;}
static inline NI16 times_1_wraio4z7v1(NI16 a_5, NI16 b_5){
  NI16 result_5;
  result_5 = starQpercentQ_1_sysvq0asl(a_5, b_5);
  return result_5;}
static inline NI32 plus_2_wraio4z7v1(NI32 a_6, NI32 b_6){
  NI32 result_6;
  result_6 = plusQpercentQ_2_sysvq0asl(a_6, b_6);
  return result_6;}
static inline NI32 minus_2_wraio4z7v1(NI32 a_7, NI32 b_7){
  NI32 result_7;
  result_7 = minusQpercentQ_2_sysvq0asl(a_7, b_7);
  return result_7;}
static inline NI32 times_2_wraio4z7v1(NI32 a_8, NI32 b_8){
  NI32 result_8;
  result_8 = starQpercentQ_2_sysvq0asl(a_8, b_8);
  return result_8;}
static inline NI64 plus_3_wraio4z7v1(NI64 a_9, NI64 b_9){
  NI64 result_9;
  result_9 = plusQpercentQ_3_sysvq0asl(a_9, b_9);
  return result_9;}
static inline NI64 minus_3_wraio4z7v1(NI64 a_10, NI64 b_10){
  NI64 result_10;
  result_10 = minusQpercentQ_3_sysvq0asl(a_10, b_10);
  return result_10;}
static inline NI64 times_3_wraio4z7v1(NI64 a_11, NI64 b_11){
  NI64 result_11;
  result_11 = starQpercentQ_3_sysvq0asl(a_11, b_11);
  return result_11;}
static inline NU8 plus_4_wraio4z7v1(NU8 a_12, NU8 b_12){
  NU8 result_12;
  result_12 = ((NU8)(a_12 + b_12));
  return result_12;}
static inline NU8 minus_4_wraio4z7v1(NU8 a_13, NU8 b_13){
  NU8 result_13;
  result_13 = ((NU8)(a_13 - b_13));
  return result_13;}
static inline NU8 times_4_wraio4z7v1(NU8 a_14, NU8 b_14){
  NU8 result_14;
  result_14 = ((NU8)(a_14 * b_14));
  return result_14;}
static inline NU16 plus_5_wraio4z7v1(NU16 a_15, NU16 b_15){
  NU16 result_15;
  result_15 = ((NU16)(a_15 + b_15));
  return result_15;}
static inline NU16 minus_5_wraio4z7v1(NU16 a_16, NU16 b_16){
  NU16 result_16;
  result_16 = ((NU16)(a_16 - b_16));
  return result_16;}
static inline NU16 times_5_wraio4z7v1(NU16 a_17, NU16 b_17){
  NU16 result_17;
  result_17 = ((NU16)(a_17 * b_17));
  return result_17;}
static inline NU32 plus_6_wraio4z7v1(NU32 a_18, NU32 b_18){
  NU32 result_18;
  result_18 = ((NU32)(a_18 + b_18));
  return result_18;}
static inline NU32 minus_6_wraio4z7v1(NU32 a_19, NU32 b_19){
  NU32 result_19;
  result_19 = ((NU32)(a_19 - b_19));
  return result_19;}
static inline NU32 times_6_wraio4z7v1(NU32 a_20, NU32 b_20){
  NU32 result_20;
  result_20 = ((NU32)(a_20 * b_20));
  return result_20;}
static inline NU64 plus_7_wraio4z7v1(NU64 a_21, NU64 b_21){
  NU64 result_21;
  result_21 = ((NU64)(a_21 + b_21));
  return result_21;}
static inline NU64 minus_7_wraio4z7v1(NU64 a_22, NU64 b_22){
  NU64 result_22;
  result_22 = ((NU64)(a_22 - b_22));
  return result_22;}
static inline NU64 times_7_wraio4z7v1(NU64 a_23, NU64 b_23){
  NU64 result_23;
  result_23 = ((NU64)(a_23 * b_23));
  return result_23;}
static inline NI8 plusQpercentQ_0_sysvq0asl(NI8 x_134, NI8 y_91){
  NI8 result_2;
  result_2 = ((NI8)((NU8)(((NU8)x_134) + ((NU8)y_91))));
  return result_2;}
static inline NI8 minusQpercentQ_0_sysvq0asl(NI8 x_138, NI8 y_95){
  NI8 result_6;
  result_6 = ((NI8)((NU8)(((NU8)x_138) - ((NU8)y_95))));
  return result_6;}
static inline NI8 starQpercentQ_0_sysvq0asl(NI8 x_142, NI8 y_99){
  NI8 result_10;
  result_10 = ((NI8)((NU8)(((NU8)x_142) * ((NU8)y_99))));
  return result_10;}
static inline NI16 plusQpercentQ_1_sysvq0asl(NI16 x_135, NI16 y_92){
  NI16 result_3;
  result_3 = ((NI16)((NU16)(((NU16)x_135) + ((NU16)y_92))));
  return result_3;}
static inline NI16 minusQpercentQ_1_sysvq0asl(NI16 x_139, NI16 y_96){
  NI16 result_7;
  result_7 = ((NI16)((NU16)(((NU16)x_139) - ((NU16)y_96))));
  return result_7;}
static inline NI16 starQpercentQ_1_sysvq0asl(NI16 x_143, NI16 y_100){
  NI16 result_11;
  result_11 = ((NI16)((NU16)(((NU16)x_143) * ((NU16)y_100))));
  return result_11;}
static inline NI32 plusQpercentQ_2_sysvq0asl(NI32 x_136, NI32 y_93){
  NI32 result_4;
  result_4 = ((NI32)((NU32)(((NU32)x_136) + ((NU32)y_93))));
  return result_4;}
static inline NI32 minusQpercentQ_2_sysvq0asl(NI32 x_140, NI32 y_97){
  NI32 result_8;
  result_8 = ((NI32)((NU32)(((NU32)x_140) - ((NU32)y_97))));
  return result_8;}
static inline NI32 starQpercentQ_2_sysvq0asl(NI32 x_144, NI32 y_101){
  NI32 result_12;
  result_12 = ((NI32)((NU32)(((NU32)x_144) * ((NU32)y_101))));
  return result_12;}
static inline NI64 minusQpercentQ_3_sysvq0asl(NI64 x_141, NI64 y_98){
  NI64 result_9;
  result_9 = ((NI64)((NU64)(((NU64)x_141) - ((NU64)y_98))));
  return result_9;}
