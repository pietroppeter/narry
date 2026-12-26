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
typedef struct X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs;
typedef struct seq_0_Iotb7mc_alg6wab0a seq_0_Iotb7mc_alg6wab0a;
typedef struct X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1 X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1;
typedef struct Rtti_0_sysvq0asl Rtti_0_sysvq0asl;
typedef struct LongString_0_sysvq0asl LongString_0_sysvq0asl;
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
typedef struct seq_0_Iotb7mc_alg6wab0a{
  NI64 len_0;
  NI64* data_0;}
seq_0_Iotb7mc_alg6wab0a;
typedef struct CpuArray_Obj_0_bufycwoyy1{
  X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* buf_0;
  DType_0_dtyez3dct1 dt_0;
  seq_0_Iotb7mc_alg6wab0a shape_0;
  seq_0_Iotb7mc_alg6wab0a strides_0;
  NI64 offset_0;
  NB8 readOnly_0;}
CpuArray_Obj_0_bufycwoyy1;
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
typedef struct openArray_0_Iley2vg1_bufycwoyy1{
  seq_0_Iotb7mc_alg6wab0a* a_0;
  NI64 len_0;}
openArray_0_Iley2vg1_bufycwoyy1;
typedef struct seq_0_Ivxj9fw_bufycwoyy1{
  NI64 len_0;
  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** data_0;}
seq_0_Ivxj9fw_bufycwoyy1;
typedef struct openArray_0_Infd36o_bufycwoyy1{
  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** a_0;
  NI64 len_0;}
openArray_0_Infd36o_bufycwoyy1;
typedef struct X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs{
  NI r_00;
  Buffer_Obj_0_bufycwoyy1 d_00;}
X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs;
typedef struct X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1{
  NI r_00;
  CpuArray_Obj_0_bufycwoyy1 d_00;}
X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1;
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
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1{
  ErrorCode_0_sysvq0asl fld_0;
  X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX497ro4cf1_bufycwoyy1{
  ErrorCode_0_sysvq0asl fld_0;
  Numbers_0_I7ro4cf1_ariqv3zzs fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX497ro4cf1_bufycwoyy1;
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
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX493p523h_bufycwoyy1{
  ErrorCode_0_sysvq0asl fld_0;
  Numbers_0_I3p523h_ariqv3zzs fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX493p523h_bufycwoyy1;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49wwxxzg1_bufycwoyy1{
  ErrorCode_0_sysvq0asl fld_0;
  Numbers_0_Iwwxxzg1_ariqv3zzs fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49wwxxzg1_bufycwoyy1;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49alug1c1_bufycwoyy1{
  ErrorCode_0_sysvq0asl fld_0;
  Numbers_0_Ialug1c1_ariqv3zzs fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49alug1c1_bufycwoyy1;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49upjo531_bufycwoyy1{
  ErrorCode_0_sysvq0asl fld_0;
  Numbers_0_Iupjo531_ariqv3zzs fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49upjo531_bufycwoyy1;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49l34eg8_bufycwoyy1{
  ErrorCode_0_sysvq0asl fld_0;
  Numbers_0_Il34eg8_ariqv3zzs fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49l34eg8_bufycwoyy1;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49pwo682_bufycwoyy1{
  ErrorCode_0_sysvq0asl fld_0;
  Numbers_0_Ipwo682_ariqv3zzs fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49pwo682_bufycwoyy1;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49yonsx01_bufycwoyy1{
  ErrorCode_0_sysvq0asl fld_0;
  Numbers_0_Iyonsx01_ariqv3zzs fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49yonsx01_bufycwoyy1;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49kiqn6s1_bufycwoyy1{
  ErrorCode_0_sysvq0asl fld_0;
  Numbers_0_Ikiqn6s1_ariqv3zzs fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49kiqn6s1_bufycwoyy1;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49d2xy7l_bufycwoyy1{
  ErrorCode_0_sysvq0asl fld_0;
  Numbers_0_Id2xy7l_ariqv3zzs fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49d2xy7l_bufycwoyy1;
typedef struct X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX497tianu1_bufycwoyy1{
  ErrorCode_0_sysvq0asl fld_0;
  Numbers_0_I7tianu1_ariqv3zzs fld_1;}
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX497tianu1_bufycwoyy1;
typedef struct LongString_0_sysvq0asl{
  NI64 fullLen_0;
  NI64 rc_0;
  NI64 capImpl_0;
  NC8 data_0[];}
LongString_0_sysvq0asl;
typedef N_NIMCALL_PTR(void,  X60Qt_0_IAiS64ZSEAnimcallZAfalseZAR17_sysvq0asl)(NI64);
typedef struct Rtti_0_sysvq0asl{
  NI64 dl_0;
  NU32* dy_0;
  void* mt_0[];}
Rtti_0_sysvq0asl;
static inline X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX497ro4cf1_bufycwoyy1 newNumbers_0_I0yak311_bufycwoyy1(NI64 n_27, NB8 zeros_12);
static inline X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX493p523h_bufycwoyy1 newNumbers_0_Iqiywe7_bufycwoyy1(NI64 n_28, NB8 zeros_13);
static inline X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49wwxxzg1_bufycwoyy1 newNumbers_0_I7y7ma2_bufycwoyy1(NI64 n_29, NB8 zeros_14);
static inline X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49alug1c1_bufycwoyy1 newNumbers_0_Ihbrre5_bufycwoyy1(NI64 n_30, NB8 zeros_15);
static inline X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49upjo531_bufycwoyy1 newNumbers_0_Itou2ib_bufycwoyy1(NI64 n_31, NB8 zeros_16);
static inline X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49l34eg8_bufycwoyy1 newNumbers_0_Ibaepd7_bufycwoyy1(NI64 n_32, NB8 zeros_17);
static inline X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49pwo682_bufycwoyy1 newNumbers_0_I805xo8_bufycwoyy1(NI64 n_33, NB8 zeros_18);
static inline X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49yonsx01_bufycwoyy1 newNumbers_0_Iaq64wy1_bufycwoyy1(NI64 n_34, NB8 zeros_19);
static inline X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49kiqn6s1_bufycwoyy1 newNumbers_0_In8d20w_bufycwoyy1(NI64 n_35, NB8 zeros_20);
static inline X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49d2xy7l_bufycwoyy1 newNumbers_0_I6br9bw_bufycwoyy1(NI64 n_36, NB8 zeros_21);
static inline X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX497tianu1_bufycwoyy1 newNumbers_0_I45toiv_bufycwoyy1(NI64 n_37, NB8 zeros_22);
static inline NI64 len_6_Ijy5gfl1_bufycwoyy1(openArray_0_Iley2vg1_bufycwoyy1 a_10);
static inline seq_0_Iotb7mc_alg6wab0a* getQ_11_Ifhm4yjX60Qbody_0_bufycwoyy1(openArray_0_Iley2vg1_bufycwoyy1 xX60Qb_16, NI64 idxX60Qb_1);
static inline NI64* getQ_8_Ii9b88kX60Qbody_0_bufycwoyy1(seq_0_Iotb7mc_alg6wab0a* sX60Qb_9, NI64 iX60Qb_4);
static inline NI64 abs_0_Ibvf099_bufycwoyy1(NI64 x_17);
static inline seq_0_Iotb7mc_alg6wab0a newSeqUninit_0_I7whkjh1X60Qbody_0_bufycwoyy1(NI64 sizeX60Qb_2);
seq_0_Iotb7mc_alg6wab0a newSeq_1_Ifq0odo1X60Qbody_0_bufycwoyy1(NI64 sizeX60Qb_4);
static inline void putQ_8_Ijgx1q61_bufycwoyy1(seq_0_Iotb7mc_alg6wab0a* s_11, NI64 i_6, NI64 elem_2);
void setLen_0_Imz3vczX60Qbody_0_bufycwoyy1(seq_0_Iotb7mc_alg6wab0a* sX60Qb_18, NI64 newLenX60Qb_1);
void growUnsafeImpl_0_Iee2zic1_bufycwoyy1(seq_0_Iotb7mc_alg6wab0a* s_25, NI64 newLen_5);
void eQdestroyQ_SX42ufferX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1(Buffer_Obj_0_bufycwoyy1* dest_0);
void eQdestroyQ_ArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1(X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* dest_0);
X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* eQdupQ_ArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1(X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* src_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49d2xy7l_0_bufycwoyy1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49d2xy7l_bufycwoyy1* dest_0);
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX497tianu1_0_bufycwoyy1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX497tianu1_bufycwoyy1* dest_0);
void eQwasmovedQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** dest_0);
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX497ro4cf1_0_bufycwoyy1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX497ro4cf1_bufycwoyy1* dest_0);
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX493p523h_0_bufycwoyy1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX493p523h_bufycwoyy1* dest_0);
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49wwxxzg1_0_bufycwoyy1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49wwxxzg1_bufycwoyy1* dest_0);
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49alug1c1_0_bufycwoyy1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49alug1c1_bufycwoyy1* dest_0);
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49upjo531_0_bufycwoyy1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49upjo531_bufycwoyy1* dest_0);
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49l34eg8_0_bufycwoyy1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49l34eg8_bufycwoyy1* dest_0);
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49pwo682_0_bufycwoyy1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49pwo682_bufycwoyy1* dest_0);
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49yonsx01_0_bufycwoyy1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49yonsx01_bufycwoyy1* dest_0);
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49kiqn6s1_0_bufycwoyy1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49kiqn6s1_bufycwoyy1* dest_0);
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49d2xy7l_0_bufycwoyy1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49d2xy7l_bufycwoyy1* dest_0);
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX497tianu1_0_bufycwoyy1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX497tianu1_bufycwoyy1* dest_0);
extern __thread X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* exc_0_sysvq0asl;
extern void dealloc_1_sysvq0asl(void* p_28);
extern void* allocFixed_0_sysvq0asl(NI64 size_35);
static inline NB8 arcDec_0_sysvq0asl(NI64* memLoc_1);
extern void deallocFixed_0_sysvq0asl(void* p_30);
extern void eQdestroy_0_Iycrbmo1_ariqv3zzs(Numbers_0_Id2xy7l_ariqv3zzs* x_214);
static inline void eQwasMoved_0_Imp9n2e_ariqv3zzs(Numbers_0_I7tianu1_ariqv3zzs* x_218);
static inline void eQwasMoved_0_Ijznx5n1_ariqv3zzs(Numbers_0_Id2xy7l_ariqv3zzs* x_215);
extern seq_0_Iotb7mc_alg6wab0a rowStrides_0_shahzjeb5(seq_0_Iotb7mc_alg6wab0a shape_0);
extern N_NOINLINE void __attribute__((noreturn)) panicOutOfMem_0_sysvq0asl(void);
extern seq_0_Iotb7mc_alg6wab0a eQdup_1_Is27omc_alg6wab0a(seq_0_Iotb7mc_alg6wab0a a_11);
static inline NI64* getQ_8_Ii9b88k_ans73xenm(seq_0_Iotb7mc_alg6wab0a* s_9, NI64 i_5);
extern N_NOINLINE void __attribute__((noreturn)) panic_0_sysvq0asl(string_0_sysvq0asl s_81);
extern LongString_0_sysvq0asl const strlit_0_I12772532834582577562_ans73xenm;
extern LongString_0_sysvq0asl const strlit_0_I7548690297617547839_ans73xenm;
static inline void add_0_I8fahwb_ask5c81m5(seq_0_Iotb7mc_alg6wab0a* s_18, NI64 elem_1);
static inline void seqFenceExit_0_sysvq0asl(NB8 fenced_0);
static inline NB8 seqFenceEnter_0_I2hxadg_alg6wab0a(void);
static inline void eQwasMoved_1_Ia0kll01_alg6wab0a(seq_0_Iotb7mc_alg6wab0a* s_8);
static inline NI64 len_3_I12oavy1_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_15);
extern DType_0_dtyez3dct1 complexDType_0_dtyez3dct1(DType_0_dtyez3dct1 d_8);
static inline void arcInc_0_sysvq0asl(NI64* memLoc_0);
static inline NI64 nimCheckDiv(NI64 d_0);
extern void* alloc_1_sysvq0asl(NI64 size_32);
extern LongString_0_sysvq0asl const strlit_0_I17883998204239970631_alg6wab0a;
extern X60Qt_0_IAiS64ZSEAnimcallZAfalseZAR17_sysvq0asl oomHandler_0_sysvq0asl;
extern NI64 allocatedSize_0_sysvq0asl(void* p_29);
extern NB8 resize_0_Itn1ieo1_ask5c81m5(seq_0_Iotb7mc_alg6wab0a* dest_1, NI64 addedElements_1);
extern void eQdestroy_1_Iez2nr5_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_7);
extern NI64 size_0_val65rcmq1(seq_0_Iotb7mc_alg6wab0a shape_0);
static inline NI64 min_3_sysvq0asl(NI64 x_230, NI64 y_183);
static inline NI64 max_3_sysvq0asl(NI64 x_237, NI64 y_190);
extern ErrorCode_0_sysvq0asl fail_0_faignbvsy1(string_0_sysvq0asl msg_0);
extern void* alloc0_1_sysvq0asl(NI64 size_33);
extern string_0_sysvq0asl dollarQ_6_Iubkifn_braz3ue8c(NI64 x_9);
extern NI64 len_4_sysvq0asl(string_0_sysvq0asl s_38);
extern string_0_sysvq0asl newStringOfCap_0_sysvq0asl(NI64 len_8);
extern void add_2_sysvq0asl(string_0_sysvq0asl* s_61, string_0_sysvq0asl part_0);
extern void nimStrDestroy(string_0_sysvq0asl s_49);
extern void eQdestroy_0_Irbadsy1_ariqv3zzs(Numbers_0_I7ro4cf1_ariqv3zzs* x_220);
extern N_CDECL(void, nobody_0_numeec8t01)(void* owner_1);
extern void eQdestroy_0_Ibppvre1_ariqv3zzs(Numbers_0_I3p523h_ariqv3zzs* x_190);
extern void eQdestroy_0_Iei1wcn1_ariqv3zzs(Numbers_0_Iwwxxzg1_ariqv3zzs* x_193);
extern void eQdestroy_0_Itxwvui_ariqv3zzs(Numbers_0_Ialug1c1_ariqv3zzs* x_196);
extern void eQdestroy_0_I0i3ndx_ariqv3zzs(Numbers_0_Iupjo531_ariqv3zzs* x_199);
extern void eQdestroy_0_Izzd2d8_ariqv3zzs(Numbers_0_Il34eg8_ariqv3zzs* x_202);
extern void eQdestroy_0_Iov3dgp_ariqv3zzs(Numbers_0_Ipwo682_ariqv3zzs* x_205);
extern void eQdestroy_0_Izdq11f_ariqv3zzs(Numbers_0_Iyonsx01_ariqv3zzs* x_208);
extern void eQdestroy_0_I6htdg61_ariqv3zzs(Numbers_0_Ikiqn6s1_ariqv3zzs* x_211);
extern void eQdestroy_0_I0h93hj1_ariqv3zzs(Numbers_0_I7tianu1_ariqv3zzs* x_217);
static inline NI64 memSizeInBytes_0_Iqj0wsf_alg6wab0a(NI64 size_6);
static inline NI64 recalcCap_0_sysvq0asl(NI64 oldCap_0, NI64 addedElements_0);
extern void* realloc_1_sysvq0asl(void* p_27, NI64 size_34);
extern LongString_0_sysvq0asl const strlit_0_I6183454302388661071_sysvq0asl;
LongString_0_sysvq0asl const strlit_0_I12164526025447401756_bufycwoyy1 = {
  .fullLen_0 = IL64(83), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "a loop would leave the numbers of its array: a mistake of narry\'s, please report it"}
;
LongString_0_sysvq0asl const strlit_0_I1245497681284656362_bufycwoyy1 = {
  .fullLen_0 = IL64(14), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "no memory for "}
;
LongString_0_sysvq0asl const strlit_0_I13062269031966029943_bufycwoyy1 = {
  .fullLen_0 = IL64(8), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " numbers"}
;
LongString_0_sysvq0asl const strlit_0_I10512468462690947708_bufycwoyy1 = {
  .fullLen_0 = IL64(84), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "/root/.local/nimony/lib/std/system/seqimpl.nim(76, 48): 0 <= size [AssertionDefect]\012"}
;
LongString_0_sysvq0asl const strlit_0_I254376287442003950_bufycwoyy1 = {
  .fullLen_0 = IL64(85), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "/root/.local/nimony/lib/std/system/seqimpl.nim(248, 53): i < s.len [AssertionDefect]\012"}
;
LongString_0_sysvq0asl const strlit_0_I5800680306735620323_bufycwoyy1 = {
  .fullLen_0 = IL64(82), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "/root/.local/nimony/lib/std/system/seqimpl.nim(248, 53): 0 <= i [AssertionDefect]\012"}
;
LongString_0_sysvq0asl const strlit_0_I5762767931377970487_bufycwoyy1 = {
  .fullLen_0 = IL64(87), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "/root/.local/nimony/lib/std/system/seqimpl.nim(345, 57): 0 <= newLen [AssertionDefect]\012"}
;
X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1 newBuffer_0_bufycwoyy1(DType_0_dtyez3dct1 dtype_0, NI64 n_0, NB8 zeros_0){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1 result_3;
  {
    {
      {
        X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs** destX60Qh_3 = (&(*(&result_3)).fld_1);
        {
          (*destX60Qh_3) = NIM_NIL;
          returnLabelX60Qh_4: ;}}
      returnLabelX60Qh_2: ;}}
  result_3.fld_0 = IL64(0);
  switch (dtype_0){
    case IL64(0):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX497ro4cf1_bufycwoyy1 X60Qx_0 = newNumbers_0_I0yak311_bufycwoyy1(n_0, zeros_0);
        if  (X60Qx_0.fld_0) {
          result_3.fld_0 = X60Qx_0.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_0 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              {
                Numbers_0_I7ro4cf1_ariqv3zzs* xX60Qh_7 = (&(*(&X60Qx_0)).fld_1);
                {
                  if  ((*xX60Qh_7).lent_0) {
                    {
                      (*xX60Qh_7).release_0((*xX60Qh_7).owner_0);}}
                  else {
                    {
                      if  (IL64(0) < (*xX60Qh_7).count_0) {
                        {
                          dealloc_1_sysvq0asl(((void*)(*xX60Qh_7).first_0));}}
                      ;}}
                  ;
                  returnLabelX60Qh_8: ;}}
              returnLabelX60Qh_6: ;}}
          exc_0_sysvq0asl = X60QexitExc_0;
          return result_3;}
        ;
        X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs** X60Qlhs_0 = (&result_3.fld_1);
        Numbers_0_I7ro4cf1_ariqv3zzs X60Qtmp_2 = X60Qx_0.fld_1;
        {
          Numbers_0_I7ro4cf1_ariqv3zzs* xX60Qh_9 = (&X60Qx_0.fld_1);
          {
            (*xX60Qh_9).count_0 = IL64(0);
            (*xX60Qh_9).lent_0 = NIM_FALSE;
            returnLabelX60Qh_10: ;}}
        void* X60Qxc_0 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs));
        X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* X60Qtmp_1 = ((X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs*)X60Qxc_0);
        if  (X60Qtmp_1 == NIM_NIL) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_1 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              {
                Numbers_0_I7ro4cf1_ariqv3zzs* xX60Qh_13 = (&(*(&X60Qx_0)).fld_1);
                {
                  if  ((*xX60Qh_13).lent_0) {
                    {
                      (*xX60Qh_13).release_0((*xX60Qh_13).owner_0);}}
                  else {
                    {
                      if  (IL64(0) < (*xX60Qh_13).count_0) {
                        {
                          dealloc_1_sysvq0asl(((void*)(*xX60Qh_13).first_0));}}
                      ;}}
                  ;
                  returnLabelX60Qh_14: ;}}
              returnLabelX60Qh_12: ;}}
          exc_0_sysvq0asl = X60QexitExc_1;
          return (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1){
            .fld_0 = IL64(8), .fld_1 = result_3.fld_1}
          ;}
        ;
        (*X60Qtmp_1) = (X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs){
          .r_00 = IL64(0), .d_00 = (Buffer_Obj_0_bufycwoyy1){
            .frozen_0 = NIM_FALSE, .dtype_0 = IL64(0), .b_0 = X60Qtmp_2}}
        ;
        {
          X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* destX60Qh_15 = (*X60Qlhs_0);
          {
            if  (destX60Qh_15) {
              NB8 X60QxX60Qh_16 = arcDec_0_sysvq0asl((&(*destX60Qh_15).r_00));
              if  (X60QxX60Qh_16) {
                eQdestroyQ_SX42ufferX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_15).d_00));
                deallocFixed_0_sysvq0asl(destX60Qh_15);}
              ;}
            ;
            returnLabelX60Qh_17: ;}}
        (*X60Qlhs_0) = X60Qtmp_1;
        {
          {
            {
              Numbers_0_I7ro4cf1_ariqv3zzs* xX60Qh_20 = (&(*(&X60Qx_0)).fld_1);
              {
                if  ((*xX60Qh_20).lent_0) {
                  {
                    (*xX60Qh_20).release_0((*xX60Qh_20).owner_0);}}
                else {
                  {
                    if  (IL64(0) < (*xX60Qh_20).count_0) {
                      {
                        dealloc_1_sysvq0asl(((void*)(*xX60Qh_20).first_0));}}
                    ;}}
                ;
                returnLabelX60Qh_21: ;}}
            returnLabelX60Qh_19: ;}}}}
    break;
    case IL64(1):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX493p523h_bufycwoyy1 X60Qx_1 = newNumbers_0_Iqiywe7_bufycwoyy1(n_0, zeros_0);
        if  (X60Qx_1.fld_0) {
          result_3.fld_0 = X60Qx_1.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_2 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              {
                Numbers_0_I3p523h_ariqv3zzs* xX60Qh_24 = (&(*(&X60Qx_1)).fld_1);
                {
                  if  ((*xX60Qh_24).lent_0) {
                    {
                      (*xX60Qh_24).release_0((*xX60Qh_24).owner_0);}}
                  else {
                    {
                      if  (IL64(0) < (*xX60Qh_24).count_0) {
                        {
                          dealloc_1_sysvq0asl(((void*)(*xX60Qh_24).first_0));}}
                      ;}}
                  ;
                  returnLabelX60Qh_25: ;}}
              returnLabelX60Qh_23: ;}}
          exc_0_sysvq0asl = X60QexitExc_2;
          return result_3;}
        ;
        X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs** X60Qlhs_3 = (&result_3.fld_1);
        Numbers_0_I3p523h_ariqv3zzs X60Qtmp_5 = X60Qx_1.fld_1;
        {
          Numbers_0_I3p523h_ariqv3zzs* xX60Qh_26 = (&X60Qx_1.fld_1);
          {
            (*xX60Qh_26).count_0 = IL64(0);
            (*xX60Qh_26).lent_0 = NIM_FALSE;
            returnLabelX60Qh_27: ;}}
        void* X60Qxc_1 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs));
        X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* X60Qtmp_4 = ((X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs*)X60Qxc_1);
        if  (X60Qtmp_4 == NIM_NIL) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_3 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              {
                Numbers_0_I3p523h_ariqv3zzs* xX60Qh_30 = (&(*(&X60Qx_1)).fld_1);
                {
                  if  ((*xX60Qh_30).lent_0) {
                    {
                      (*xX60Qh_30).release_0((*xX60Qh_30).owner_0);}}
                  else {
                    {
                      if  (IL64(0) < (*xX60Qh_30).count_0) {
                        {
                          dealloc_1_sysvq0asl(((void*)(*xX60Qh_30).first_0));}}
                      ;}}
                  ;
                  returnLabelX60Qh_31: ;}}
              returnLabelX60Qh_29: ;}}
          exc_0_sysvq0asl = X60QexitExc_3;
          return (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1){
            .fld_0 = IL64(8), .fld_1 = result_3.fld_1}
          ;}
        ;
        (*X60Qtmp_4) = (X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs){
          .r_00 = IL64(0), .d_00 = (Buffer_Obj_0_bufycwoyy1){
            .frozen_0 = NIM_FALSE, .dtype_0 = IL64(1), .i8_0 = X60Qtmp_5}}
        ;
        {
          X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* destX60Qh_32 = (*X60Qlhs_3);
          {
            if  (destX60Qh_32) {
              NB8 X60QxX60Qh_33 = arcDec_0_sysvq0asl((&(*destX60Qh_32).r_00));
              if  (X60QxX60Qh_33) {
                eQdestroyQ_SX42ufferX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_32).d_00));
                deallocFixed_0_sysvq0asl(destX60Qh_32);}
              ;}
            ;
            returnLabelX60Qh_34: ;}}
        (*X60Qlhs_3) = X60Qtmp_4;
        {
          {
            {
              Numbers_0_I3p523h_ariqv3zzs* xX60Qh_37 = (&(*(&X60Qx_1)).fld_1);
              {
                if  ((*xX60Qh_37).lent_0) {
                  {
                    (*xX60Qh_37).release_0((*xX60Qh_37).owner_0);}}
                else {
                  {
                    if  (IL64(0) < (*xX60Qh_37).count_0) {
                      {
                        dealloc_1_sysvq0asl(((void*)(*xX60Qh_37).first_0));}}
                    ;}}
                ;
                returnLabelX60Qh_38: ;}}
            returnLabelX60Qh_36: ;}}}}
    break;
    case IL64(2):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49wwxxzg1_bufycwoyy1 X60Qx_2 = newNumbers_0_I7y7ma2_bufycwoyy1(n_0, zeros_0);
        if  (X60Qx_2.fld_0) {
          result_3.fld_0 = X60Qx_2.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_4 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              {
                Numbers_0_Iwwxxzg1_ariqv3zzs* xX60Qh_41 = (&(*(&X60Qx_2)).fld_1);
                {
                  if  ((*xX60Qh_41).lent_0) {
                    {
                      (*xX60Qh_41).release_0((*xX60Qh_41).owner_0);}}
                  else {
                    {
                      if  (IL64(0) < (*xX60Qh_41).count_0) {
                        {
                          dealloc_1_sysvq0asl(((void*)(*xX60Qh_41).first_0));}}
                      ;}}
                  ;
                  returnLabelX60Qh_42: ;}}
              returnLabelX60Qh_40: ;}}
          exc_0_sysvq0asl = X60QexitExc_4;
          return result_3;}
        ;
        X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs** X60Qlhs_6 = (&result_3.fld_1);
        Numbers_0_Iwwxxzg1_ariqv3zzs X60Qtmp_8 = X60Qx_2.fld_1;
        {
          Numbers_0_Iwwxxzg1_ariqv3zzs* xX60Qh_43 = (&X60Qx_2.fld_1);
          {
            (*xX60Qh_43).count_0 = IL64(0);
            (*xX60Qh_43).lent_0 = NIM_FALSE;
            returnLabelX60Qh_44: ;}}
        void* X60Qxc_2 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs));
        X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* X60Qtmp_7 = ((X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs*)X60Qxc_2);
        if  (X60Qtmp_7 == NIM_NIL) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_5 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              {
                Numbers_0_Iwwxxzg1_ariqv3zzs* xX60Qh_47 = (&(*(&X60Qx_2)).fld_1);
                {
                  if  ((*xX60Qh_47).lent_0) {
                    {
                      (*xX60Qh_47).release_0((*xX60Qh_47).owner_0);}}
                  else {
                    {
                      if  (IL64(0) < (*xX60Qh_47).count_0) {
                        {
                          dealloc_1_sysvq0asl(((void*)(*xX60Qh_47).first_0));}}
                      ;}}
                  ;
                  returnLabelX60Qh_48: ;}}
              returnLabelX60Qh_46: ;}}
          exc_0_sysvq0asl = X60QexitExc_5;
          return (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1){
            .fld_0 = IL64(8), .fld_1 = result_3.fld_1}
          ;}
        ;
        (*X60Qtmp_7) = (X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs){
          .r_00 = IL64(0), .d_00 = (Buffer_Obj_0_bufycwoyy1){
            .frozen_0 = NIM_FALSE, .dtype_0 = IL64(2), .i16_0 = X60Qtmp_8}}
        ;
        {
          X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* destX60Qh_49 = (*X60Qlhs_6);
          {
            if  (destX60Qh_49) {
              NB8 X60QxX60Qh_50 = arcDec_0_sysvq0asl((&(*destX60Qh_49).r_00));
              if  (X60QxX60Qh_50) {
                eQdestroyQ_SX42ufferX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_49).d_00));
                deallocFixed_0_sysvq0asl(destX60Qh_49);}
              ;}
            ;
            returnLabelX60Qh_51: ;}}
        (*X60Qlhs_6) = X60Qtmp_7;
        {
          {
            {
              Numbers_0_Iwwxxzg1_ariqv3zzs* xX60Qh_54 = (&(*(&X60Qx_2)).fld_1);
              {
                if  ((*xX60Qh_54).lent_0) {
                  {
                    (*xX60Qh_54).release_0((*xX60Qh_54).owner_0);}}
                else {
                  {
                    if  (IL64(0) < (*xX60Qh_54).count_0) {
                      {
                        dealloc_1_sysvq0asl(((void*)(*xX60Qh_54).first_0));}}
                    ;}}
                ;
                returnLabelX60Qh_55: ;}}
            returnLabelX60Qh_53: ;}}}}
    break;
    case IL64(3):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49alug1c1_bufycwoyy1 X60Qx_3 = newNumbers_0_Ihbrre5_bufycwoyy1(n_0, zeros_0);
        if  (X60Qx_3.fld_0) {
          result_3.fld_0 = X60Qx_3.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_6 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              {
                Numbers_0_Ialug1c1_ariqv3zzs* xX60Qh_58 = (&(*(&X60Qx_3)).fld_1);
                {
                  if  ((*xX60Qh_58).lent_0) {
                    {
                      (*xX60Qh_58).release_0((*xX60Qh_58).owner_0);}}
                  else {
                    {
                      if  (IL64(0) < (*xX60Qh_58).count_0) {
                        {
                          dealloc_1_sysvq0asl(((void*)(*xX60Qh_58).first_0));}}
                      ;}}
                  ;
                  returnLabelX60Qh_59: ;}}
              returnLabelX60Qh_57: ;}}
          exc_0_sysvq0asl = X60QexitExc_6;
          return result_3;}
        ;
        X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs** X60Qlhs_9 = (&result_3.fld_1);
        Numbers_0_Ialug1c1_ariqv3zzs X60Qtmp_11 = X60Qx_3.fld_1;
        {
          Numbers_0_Ialug1c1_ariqv3zzs* xX60Qh_60 = (&X60Qx_3.fld_1);
          {
            (*xX60Qh_60).count_0 = IL64(0);
            (*xX60Qh_60).lent_0 = NIM_FALSE;
            returnLabelX60Qh_61: ;}}
        void* X60Qxc_3 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs));
        X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* X60Qtmp_10 = ((X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs*)X60Qxc_3);
        if  (X60Qtmp_10 == NIM_NIL) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_7 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              {
                Numbers_0_Ialug1c1_ariqv3zzs* xX60Qh_64 = (&(*(&X60Qx_3)).fld_1);
                {
                  if  ((*xX60Qh_64).lent_0) {
                    {
                      (*xX60Qh_64).release_0((*xX60Qh_64).owner_0);}}
                  else {
                    {
                      if  (IL64(0) < (*xX60Qh_64).count_0) {
                        {
                          dealloc_1_sysvq0asl(((void*)(*xX60Qh_64).first_0));}}
                      ;}}
                  ;
                  returnLabelX60Qh_65: ;}}
              returnLabelX60Qh_63: ;}}
          exc_0_sysvq0asl = X60QexitExc_7;
          return (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1){
            .fld_0 = IL64(8), .fld_1 = result_3.fld_1}
          ;}
        ;
        (*X60Qtmp_10) = (X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs){
          .r_00 = IL64(0), .d_00 = (Buffer_Obj_0_bufycwoyy1){
            .frozen_0 = NIM_FALSE, .dtype_0 = IL64(3), .i32_0 = X60Qtmp_11}}
        ;
        {
          X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* destX60Qh_66 = (*X60Qlhs_9);
          {
            if  (destX60Qh_66) {
              NB8 X60QxX60Qh_67 = arcDec_0_sysvq0asl((&(*destX60Qh_66).r_00));
              if  (X60QxX60Qh_67) {
                eQdestroyQ_SX42ufferX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_66).d_00));
                deallocFixed_0_sysvq0asl(destX60Qh_66);}
              ;}
            ;
            returnLabelX60Qh_68: ;}}
        (*X60Qlhs_9) = X60Qtmp_10;
        {
          {
            {
              Numbers_0_Ialug1c1_ariqv3zzs* xX60Qh_71 = (&(*(&X60Qx_3)).fld_1);
              {
                if  ((*xX60Qh_71).lent_0) {
                  {
                    (*xX60Qh_71).release_0((*xX60Qh_71).owner_0);}}
                else {
                  {
                    if  (IL64(0) < (*xX60Qh_71).count_0) {
                      {
                        dealloc_1_sysvq0asl(((void*)(*xX60Qh_71).first_0));}}
                    ;}}
                ;
                returnLabelX60Qh_72: ;}}
            returnLabelX60Qh_70: ;}}}}
    break;
    case IL64(4):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49upjo531_bufycwoyy1 X60Qx_4 = newNumbers_0_Itou2ib_bufycwoyy1(n_0, zeros_0);
        if  (X60Qx_4.fld_0) {
          result_3.fld_0 = X60Qx_4.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_8 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              {
                Numbers_0_Iupjo531_ariqv3zzs* xX60Qh_75 = (&(*(&X60Qx_4)).fld_1);
                {
                  if  ((*xX60Qh_75).lent_0) {
                    {
                      (*xX60Qh_75).release_0((*xX60Qh_75).owner_0);}}
                  else {
                    {
                      if  (IL64(0) < (*xX60Qh_75).count_0) {
                        {
                          dealloc_1_sysvq0asl(((void*)(*xX60Qh_75).first_0));}}
                      ;}}
                  ;
                  returnLabelX60Qh_76: ;}}
              returnLabelX60Qh_74: ;}}
          exc_0_sysvq0asl = X60QexitExc_8;
          return result_3;}
        ;
        X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs** X60Qlhs_12 = (&result_3.fld_1);
        Numbers_0_Iupjo531_ariqv3zzs X60Qtmp_14 = X60Qx_4.fld_1;
        {
          Numbers_0_Iupjo531_ariqv3zzs* xX60Qh_77 = (&X60Qx_4.fld_1);
          {
            (*xX60Qh_77).count_0 = IL64(0);
            (*xX60Qh_77).lent_0 = NIM_FALSE;
            returnLabelX60Qh_78: ;}}
        void* X60Qxc_4 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs));
        X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* X60Qtmp_13 = ((X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs*)X60Qxc_4);
        if  (X60Qtmp_13 == NIM_NIL) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_9 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              {
                Numbers_0_Iupjo531_ariqv3zzs* xX60Qh_81 = (&(*(&X60Qx_4)).fld_1);
                {
                  if  ((*xX60Qh_81).lent_0) {
                    {
                      (*xX60Qh_81).release_0((*xX60Qh_81).owner_0);}}
                  else {
                    {
                      if  (IL64(0) < (*xX60Qh_81).count_0) {
                        {
                          dealloc_1_sysvq0asl(((void*)(*xX60Qh_81).first_0));}}
                      ;}}
                  ;
                  returnLabelX60Qh_82: ;}}
              returnLabelX60Qh_80: ;}}
          exc_0_sysvq0asl = X60QexitExc_9;
          return (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1){
            .fld_0 = IL64(8), .fld_1 = result_3.fld_1}
          ;}
        ;
        (*X60Qtmp_13) = (X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs){
          .r_00 = IL64(0), .d_00 = (Buffer_Obj_0_bufycwoyy1){
            .frozen_0 = NIM_FALSE, .dtype_0 = IL64(4), .i64_0 = X60Qtmp_14}}
        ;
        {
          X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* destX60Qh_83 = (*X60Qlhs_12);
          {
            if  (destX60Qh_83) {
              NB8 X60QxX60Qh_84 = arcDec_0_sysvq0asl((&(*destX60Qh_83).r_00));
              if  (X60QxX60Qh_84) {
                eQdestroyQ_SX42ufferX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_83).d_00));
                deallocFixed_0_sysvq0asl(destX60Qh_83);}
              ;}
            ;
            returnLabelX60Qh_85: ;}}
        (*X60Qlhs_12) = X60Qtmp_13;
        {
          {
            {
              Numbers_0_Iupjo531_ariqv3zzs* xX60Qh_88 = (&(*(&X60Qx_4)).fld_1);
              {
                if  ((*xX60Qh_88).lent_0) {
                  {
                    (*xX60Qh_88).release_0((*xX60Qh_88).owner_0);}}
                else {
                  {
                    if  (IL64(0) < (*xX60Qh_88).count_0) {
                      {
                        dealloc_1_sysvq0asl(((void*)(*xX60Qh_88).first_0));}}
                    ;}}
                ;
                returnLabelX60Qh_89: ;}}
            returnLabelX60Qh_87: ;}}}}
    break;
    case IL64(5):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49l34eg8_bufycwoyy1 X60Qx_5 = newNumbers_0_Ibaepd7_bufycwoyy1(n_0, zeros_0);
        if  (X60Qx_5.fld_0) {
          result_3.fld_0 = X60Qx_5.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_10 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              {
                Numbers_0_Il34eg8_ariqv3zzs* xX60Qh_92 = (&(*(&X60Qx_5)).fld_1);
                {
                  if  ((*xX60Qh_92).lent_0) {
                    {
                      (*xX60Qh_92).release_0((*xX60Qh_92).owner_0);}}
                  else {
                    {
                      if  (IL64(0) < (*xX60Qh_92).count_0) {
                        {
                          dealloc_1_sysvq0asl(((void*)(*xX60Qh_92).first_0));}}
                      ;}}
                  ;
                  returnLabelX60Qh_93: ;}}
              returnLabelX60Qh_91: ;}}
          exc_0_sysvq0asl = X60QexitExc_10;
          return result_3;}
        ;
        X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs** X60Qlhs_15 = (&result_3.fld_1);
        Numbers_0_Il34eg8_ariqv3zzs X60Qtmp_17 = X60Qx_5.fld_1;
        {
          Numbers_0_Il34eg8_ariqv3zzs* xX60Qh_94 = (&X60Qx_5.fld_1);
          {
            (*xX60Qh_94).count_0 = IL64(0);
            (*xX60Qh_94).lent_0 = NIM_FALSE;
            returnLabelX60Qh_95: ;}}
        void* X60Qxc_5 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs));
        X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* X60Qtmp_16 = ((X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs*)X60Qxc_5);
        if  (X60Qtmp_16 == NIM_NIL) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_11 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              {
                Numbers_0_Il34eg8_ariqv3zzs* xX60Qh_98 = (&(*(&X60Qx_5)).fld_1);
                {
                  if  ((*xX60Qh_98).lent_0) {
                    {
                      (*xX60Qh_98).release_0((*xX60Qh_98).owner_0);}}
                  else {
                    {
                      if  (IL64(0) < (*xX60Qh_98).count_0) {
                        {
                          dealloc_1_sysvq0asl(((void*)(*xX60Qh_98).first_0));}}
                      ;}}
                  ;
                  returnLabelX60Qh_99: ;}}
              returnLabelX60Qh_97: ;}}
          exc_0_sysvq0asl = X60QexitExc_11;
          return (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1){
            .fld_0 = IL64(8), .fld_1 = result_3.fld_1}
          ;}
        ;
        (*X60Qtmp_16) = (X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs){
          .r_00 = IL64(0), .d_00 = (Buffer_Obj_0_bufycwoyy1){
            .frozen_0 = NIM_FALSE, .dtype_0 = IL64(5), .u8_0 = X60Qtmp_17}}
        ;
        {
          X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* destX60Qh_100 = (*X60Qlhs_15);
          {
            if  (destX60Qh_100) {
              NB8 X60QxX60Qh_101 = arcDec_0_sysvq0asl((&(*destX60Qh_100).r_00));
              if  (X60QxX60Qh_101) {
                eQdestroyQ_SX42ufferX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_100).d_00));
                deallocFixed_0_sysvq0asl(destX60Qh_100);}
              ;}
            ;
            returnLabelX60Qh_102: ;}}
        (*X60Qlhs_15) = X60Qtmp_16;
        {
          {
            {
              Numbers_0_Il34eg8_ariqv3zzs* xX60Qh_105 = (&(*(&X60Qx_5)).fld_1);
              {
                if  ((*xX60Qh_105).lent_0) {
                  {
                    (*xX60Qh_105).release_0((*xX60Qh_105).owner_0);}}
                else {
                  {
                    if  (IL64(0) < (*xX60Qh_105).count_0) {
                      {
                        dealloc_1_sysvq0asl(((void*)(*xX60Qh_105).first_0));}}
                    ;}}
                ;
                returnLabelX60Qh_106: ;}}
            returnLabelX60Qh_104: ;}}}}
    break;
    case IL64(6):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49pwo682_bufycwoyy1 X60Qx_6 = newNumbers_0_I805xo8_bufycwoyy1(n_0, zeros_0);
        if  (X60Qx_6.fld_0) {
          result_3.fld_0 = X60Qx_6.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_12 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              {
                Numbers_0_Ipwo682_ariqv3zzs* xX60Qh_109 = (&(*(&X60Qx_6)).fld_1);
                {
                  if  ((*xX60Qh_109).lent_0) {
                    {
                      (*xX60Qh_109).release_0((*xX60Qh_109).owner_0);}}
                  else {
                    {
                      if  (IL64(0) < (*xX60Qh_109).count_0) {
                        {
                          dealloc_1_sysvq0asl(((void*)(*xX60Qh_109).first_0));}}
                      ;}}
                  ;
                  returnLabelX60Qh_110: ;}}
              returnLabelX60Qh_108: ;}}
          exc_0_sysvq0asl = X60QexitExc_12;
          return result_3;}
        ;
        X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs** X60Qlhs_18 = (&result_3.fld_1);
        Numbers_0_Ipwo682_ariqv3zzs X60Qtmp_20 = X60Qx_6.fld_1;
        {
          Numbers_0_Ipwo682_ariqv3zzs* xX60Qh_111 = (&X60Qx_6.fld_1);
          {
            (*xX60Qh_111).count_0 = IL64(0);
            (*xX60Qh_111).lent_0 = NIM_FALSE;
            returnLabelX60Qh_112: ;}}
        void* X60Qxc_6 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs));
        X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* X60Qtmp_19 = ((X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs*)X60Qxc_6);
        if  (X60Qtmp_19 == NIM_NIL) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_13 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              {
                Numbers_0_Ipwo682_ariqv3zzs* xX60Qh_115 = (&(*(&X60Qx_6)).fld_1);
                {
                  if  ((*xX60Qh_115).lent_0) {
                    {
                      (*xX60Qh_115).release_0((*xX60Qh_115).owner_0);}}
                  else {
                    {
                      if  (IL64(0) < (*xX60Qh_115).count_0) {
                        {
                          dealloc_1_sysvq0asl(((void*)(*xX60Qh_115).first_0));}}
                      ;}}
                  ;
                  returnLabelX60Qh_116: ;}}
              returnLabelX60Qh_114: ;}}
          exc_0_sysvq0asl = X60QexitExc_13;
          return (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1){
            .fld_0 = IL64(8), .fld_1 = result_3.fld_1}
          ;}
        ;
        (*X60Qtmp_19) = (X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs){
          .r_00 = IL64(0), .d_00 = (Buffer_Obj_0_bufycwoyy1){
            .frozen_0 = NIM_FALSE, .dtype_0 = IL64(6), .u16_0 = X60Qtmp_20}}
        ;
        {
          X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* destX60Qh_117 = (*X60Qlhs_18);
          {
            if  (destX60Qh_117) {
              NB8 X60QxX60Qh_118 = arcDec_0_sysvq0asl((&(*destX60Qh_117).r_00));
              if  (X60QxX60Qh_118) {
                eQdestroyQ_SX42ufferX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_117).d_00));
                deallocFixed_0_sysvq0asl(destX60Qh_117);}
              ;}
            ;
            returnLabelX60Qh_119: ;}}
        (*X60Qlhs_18) = X60Qtmp_19;
        {
          {
            {
              Numbers_0_Ipwo682_ariqv3zzs* xX60Qh_122 = (&(*(&X60Qx_6)).fld_1);
              {
                if  ((*xX60Qh_122).lent_0) {
                  {
                    (*xX60Qh_122).release_0((*xX60Qh_122).owner_0);}}
                else {
                  {
                    if  (IL64(0) < (*xX60Qh_122).count_0) {
                      {
                        dealloc_1_sysvq0asl(((void*)(*xX60Qh_122).first_0));}}
                    ;}}
                ;
                returnLabelX60Qh_123: ;}}
            returnLabelX60Qh_121: ;}}}}
    break;
    case IL64(7):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49yonsx01_bufycwoyy1 X60Qx_7 = newNumbers_0_Iaq64wy1_bufycwoyy1(n_0, zeros_0);
        if  (X60Qx_7.fld_0) {
          result_3.fld_0 = X60Qx_7.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_14 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              {
                Numbers_0_Iyonsx01_ariqv3zzs* xX60Qh_126 = (&(*(&X60Qx_7)).fld_1);
                {
                  if  ((*xX60Qh_126).lent_0) {
                    {
                      (*xX60Qh_126).release_0((*xX60Qh_126).owner_0);}}
                  else {
                    {
                      if  (IL64(0) < (*xX60Qh_126).count_0) {
                        {
                          dealloc_1_sysvq0asl(((void*)(*xX60Qh_126).first_0));}}
                      ;}}
                  ;
                  returnLabelX60Qh_127: ;}}
              returnLabelX60Qh_125: ;}}
          exc_0_sysvq0asl = X60QexitExc_14;
          return result_3;}
        ;
        X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs** X60Qlhs_21 = (&result_3.fld_1);
        Numbers_0_Iyonsx01_ariqv3zzs X60Qtmp_23 = X60Qx_7.fld_1;
        {
          Numbers_0_Iyonsx01_ariqv3zzs* xX60Qh_128 = (&X60Qx_7.fld_1);
          {
            (*xX60Qh_128).count_0 = IL64(0);
            (*xX60Qh_128).lent_0 = NIM_FALSE;
            returnLabelX60Qh_129: ;}}
        void* X60Qxc_7 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs));
        X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* X60Qtmp_22 = ((X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs*)X60Qxc_7);
        if  (X60Qtmp_22 == NIM_NIL) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_15 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              {
                Numbers_0_Iyonsx01_ariqv3zzs* xX60Qh_132 = (&(*(&X60Qx_7)).fld_1);
                {
                  if  ((*xX60Qh_132).lent_0) {
                    {
                      (*xX60Qh_132).release_0((*xX60Qh_132).owner_0);}}
                  else {
                    {
                      if  (IL64(0) < (*xX60Qh_132).count_0) {
                        {
                          dealloc_1_sysvq0asl(((void*)(*xX60Qh_132).first_0));}}
                      ;}}
                  ;
                  returnLabelX60Qh_133: ;}}
              returnLabelX60Qh_131: ;}}
          exc_0_sysvq0asl = X60QexitExc_15;
          return (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1){
            .fld_0 = IL64(8), .fld_1 = result_3.fld_1}
          ;}
        ;
        (*X60Qtmp_22) = (X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs){
          .r_00 = IL64(0), .d_00 = (Buffer_Obj_0_bufycwoyy1){
            .frozen_0 = NIM_FALSE, .dtype_0 = IL64(7), .u32_0 = X60Qtmp_23}}
        ;
        {
          X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* destX60Qh_134 = (*X60Qlhs_21);
          {
            if  (destX60Qh_134) {
              NB8 X60QxX60Qh_135 = arcDec_0_sysvq0asl((&(*destX60Qh_134).r_00));
              if  (X60QxX60Qh_135) {
                eQdestroyQ_SX42ufferX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_134).d_00));
                deallocFixed_0_sysvq0asl(destX60Qh_134);}
              ;}
            ;
            returnLabelX60Qh_136: ;}}
        (*X60Qlhs_21) = X60Qtmp_22;
        {
          {
            {
              Numbers_0_Iyonsx01_ariqv3zzs* xX60Qh_139 = (&(*(&X60Qx_7)).fld_1);
              {
                if  ((*xX60Qh_139).lent_0) {
                  {
                    (*xX60Qh_139).release_0((*xX60Qh_139).owner_0);}}
                else {
                  {
                    if  (IL64(0) < (*xX60Qh_139).count_0) {
                      {
                        dealloc_1_sysvq0asl(((void*)(*xX60Qh_139).first_0));}}
                    ;}}
                ;
                returnLabelX60Qh_140: ;}}
            returnLabelX60Qh_138: ;}}}}
    break;
    case IL64(8):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49kiqn6s1_bufycwoyy1 X60Qx_8 = newNumbers_0_In8d20w_bufycwoyy1(n_0, zeros_0);
        if  (X60Qx_8.fld_0) {
          result_3.fld_0 = X60Qx_8.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_16 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              {
                Numbers_0_Ikiqn6s1_ariqv3zzs* xX60Qh_143 = (&(*(&X60Qx_8)).fld_1);
                {
                  if  ((*xX60Qh_143).lent_0) {
                    {
                      (*xX60Qh_143).release_0((*xX60Qh_143).owner_0);}}
                  else {
                    {
                      if  (IL64(0) < (*xX60Qh_143).count_0) {
                        {
                          dealloc_1_sysvq0asl(((void*)(*xX60Qh_143).first_0));}}
                      ;}}
                  ;
                  returnLabelX60Qh_144: ;}}
              returnLabelX60Qh_142: ;}}
          exc_0_sysvq0asl = X60QexitExc_16;
          return result_3;}
        ;
        X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs** X60Qlhs_24 = (&result_3.fld_1);
        Numbers_0_Ikiqn6s1_ariqv3zzs X60Qtmp_26 = X60Qx_8.fld_1;
        {
          Numbers_0_Ikiqn6s1_ariqv3zzs* xX60Qh_145 = (&X60Qx_8.fld_1);
          {
            (*xX60Qh_145).count_0 = IL64(0);
            (*xX60Qh_145).lent_0 = NIM_FALSE;
            returnLabelX60Qh_146: ;}}
        void* X60Qxc_8 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs));
        X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* X60Qtmp_25 = ((X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs*)X60Qxc_8);
        if  (X60Qtmp_25 == NIM_NIL) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_17 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              {
                Numbers_0_Ikiqn6s1_ariqv3zzs* xX60Qh_149 = (&(*(&X60Qx_8)).fld_1);
                {
                  if  ((*xX60Qh_149).lent_0) {
                    {
                      (*xX60Qh_149).release_0((*xX60Qh_149).owner_0);}}
                  else {
                    {
                      if  (IL64(0) < (*xX60Qh_149).count_0) {
                        {
                          dealloc_1_sysvq0asl(((void*)(*xX60Qh_149).first_0));}}
                      ;}}
                  ;
                  returnLabelX60Qh_150: ;}}
              returnLabelX60Qh_148: ;}}
          exc_0_sysvq0asl = X60QexitExc_17;
          return (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1){
            .fld_0 = IL64(8), .fld_1 = result_3.fld_1}
          ;}
        ;
        (*X60Qtmp_25) = (X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs){
          .r_00 = IL64(0), .d_00 = (Buffer_Obj_0_bufycwoyy1){
            .frozen_0 = NIM_FALSE, .dtype_0 = IL64(8), .u64_0 = X60Qtmp_26}}
        ;
        {
          X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* destX60Qh_151 = (*X60Qlhs_24);
          {
            if  (destX60Qh_151) {
              NB8 X60QxX60Qh_152 = arcDec_0_sysvq0asl((&(*destX60Qh_151).r_00));
              if  (X60QxX60Qh_152) {
                eQdestroyQ_SX42ufferX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_151).d_00));
                deallocFixed_0_sysvq0asl(destX60Qh_151);}
              ;}
            ;
            returnLabelX60Qh_153: ;}}
        (*X60Qlhs_24) = X60Qtmp_25;
        {
          {
            {
              Numbers_0_Ikiqn6s1_ariqv3zzs* xX60Qh_156 = (&(*(&X60Qx_8)).fld_1);
              {
                if  ((*xX60Qh_156).lent_0) {
                  {
                    (*xX60Qh_156).release_0((*xX60Qh_156).owner_0);}}
                else {
                  {
                    if  (IL64(0) < (*xX60Qh_156).count_0) {
                      {
                        dealloc_1_sysvq0asl(((void*)(*xX60Qh_156).first_0));}}
                    ;}}
                ;
                returnLabelX60Qh_157: ;}}
            returnLabelX60Qh_155: ;}}}}
    break;
    case IL64(9):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49d2xy7l_bufycwoyy1 X60Qx_9 = newNumbers_0_I6br9bw_bufycwoyy1(n_0, zeros_0);
        if  (X60Qx_9.fld_0) {
          result_3.fld_0 = X60Qx_9.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_18 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              {
                Numbers_0_Id2xy7l_ariqv3zzs* xX60Qh_160 = (&(*(&X60Qx_9)).fld_1);
                {
                  if  ((*xX60Qh_160).lent_0) {
                    {
                      (*xX60Qh_160).release_0((*xX60Qh_160).owner_0);}}
                  else {
                    {
                      if  (IL64(0) < (*xX60Qh_160).count_0) {
                        {
                          dealloc_1_sysvq0asl(((void*)(*xX60Qh_160).first_0));}}
                      ;}}
                  ;
                  returnLabelX60Qh_161: ;}}
              returnLabelX60Qh_159: ;}}
          exc_0_sysvq0asl = X60QexitExc_18;
          return result_3;}
        ;
        X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs** X60Qlhs_27 = (&result_3.fld_1);
        Numbers_0_Id2xy7l_ariqv3zzs X60Qtmp_29 = X60Qx_9.fld_1;
        {
          Numbers_0_Id2xy7l_ariqv3zzs* xX60Qh_162 = (&X60Qx_9.fld_1);
          {
            (*xX60Qh_162).count_0 = IL64(0);
            (*xX60Qh_162).lent_0 = NIM_FALSE;
            returnLabelX60Qh_163: ;}}
        void* X60Qxc_9 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs));
        X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* X60Qtmp_28 = ((X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs*)X60Qxc_9);
        if  (X60Qtmp_28 == NIM_NIL) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_19 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          {
            {
              {
                Numbers_0_Id2xy7l_ariqv3zzs* xX60Qh_166 = (&(*(&X60Qx_9)).fld_1);
                {
                  if  ((*xX60Qh_166).lent_0) {
                    {
                      (*xX60Qh_166).release_0((*xX60Qh_166).owner_0);}}
                  else {
                    {
                      if  (IL64(0) < (*xX60Qh_166).count_0) {
                        {
                          dealloc_1_sysvq0asl(((void*)(*xX60Qh_166).first_0));}}
                      ;}}
                  ;
                  returnLabelX60Qh_167: ;}}
              returnLabelX60Qh_165: ;}}
          exc_0_sysvq0asl = X60QexitExc_19;
          return (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1){
            .fld_0 = IL64(8), .fld_1 = result_3.fld_1}
          ;}
        ;
        (*X60Qtmp_28) = (X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs){
          .r_00 = IL64(0), .d_00 = (Buffer_Obj_0_bufycwoyy1){
            .frozen_0 = NIM_FALSE, .dtype_0 = IL64(9), .f32_0 = X60Qtmp_29}}
        ;
        eQdestroyQ_ArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((*X60Qlhs_27));
        (*X60Qlhs_27) = X60Qtmp_28;
        {
          {
            eQdestroy_0_Iycrbmo1_ariqv3zzs((&(*(&X60Qx_9)).fld_1));
            returnLabelX60Qh_169: ;}}}}
    break;
    case IL64(10):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX497tianu1_bufycwoyy1 X60Qx_10 = newNumbers_0_I45toiv_bufycwoyy1(n_0, zeros_0);
        if  (X60Qx_10.fld_0) {
          result_3.fld_0 = X60Qx_10.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_20 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX497tianu1_0_bufycwoyy1((&X60Qx_10));
          exc_0_sysvq0asl = X60QexitExc_20;
          return result_3;}
        ;
        X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs** X60Qlhs_30 = (&result_3.fld_1);
        Numbers_0_I7tianu1_ariqv3zzs X60Qtmp_32 = X60Qx_10.fld_1;
        eQwasMoved_0_Imp9n2e_ariqv3zzs((&X60Qx_10.fld_1));
        void* X60Qxc_10 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs));
        X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* X60Qtmp_31 = ((X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs*)X60Qxc_10);
        if  (X60Qtmp_31 == NIM_NIL) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_21 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX497tianu1_0_bufycwoyy1((&X60Qx_10));
          exc_0_sysvq0asl = X60QexitExc_21;
          return (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1){
            .fld_0 = IL64(8), .fld_1 = result_3.fld_1}
          ;}
        ;
        (*X60Qtmp_31) = (X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs){
          .r_00 = IL64(0), .d_00 = (Buffer_Obj_0_bufycwoyy1){
            .frozen_0 = NIM_FALSE, .dtype_0 = IL64(10), .f64_0 = X60Qtmp_32}}
        ;
        eQdestroyQ_ArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((*X60Qlhs_30));
        (*X60Qlhs_30) = X60Qtmp_31;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX497tianu1_0_bufycwoyy1((&X60Qx_10));}}
    break;
    case IL64(11):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49d2xy7l_bufycwoyy1 X60Qx_11 = newNumbers_0_I6br9bw_bufycwoyy1(((NI64)(IL64(2) * n_0)), zeros_0);
        if  (X60Qx_11.fld_0) {
          result_3.fld_0 = X60Qx_11.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_22 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49d2xy7l_0_bufycwoyy1((&X60Qx_11));
          exc_0_sysvq0asl = X60QexitExc_22;
          return result_3;}
        ;
        X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs** X60Qlhs_33 = (&result_3.fld_1);
        Numbers_0_Id2xy7l_ariqv3zzs X60Qtmp_35 = X60Qx_11.fld_1;
        eQwasMoved_0_Ijznx5n1_ariqv3zzs((&X60Qx_11.fld_1));
        void* X60Qxc_11 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs));
        X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* X60Qtmp_34 = ((X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs*)X60Qxc_11);
        if  (X60Qtmp_34 == NIM_NIL) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_23 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49d2xy7l_0_bufycwoyy1((&X60Qx_11));
          exc_0_sysvq0asl = X60QexitExc_23;
          return (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1){
            .fld_0 = IL64(8), .fld_1 = result_3.fld_1}
          ;}
        ;
        (*X60Qtmp_34) = (X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs){
          .r_00 = IL64(0), .d_00 = (Buffer_Obj_0_bufycwoyy1){
            .frozen_0 = NIM_FALSE, .dtype_0 = IL64(9), .f32_0 = X60Qtmp_35}}
        ;
        eQdestroyQ_ArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((*X60Qlhs_33));
        (*X60Qlhs_33) = X60Qtmp_34;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49d2xy7l_0_bufycwoyy1((&X60Qx_11));}}
    break;
    case IL64(12):
    {
      {
        X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX497tianu1_bufycwoyy1 X60Qx_12 = newNumbers_0_I45toiv_bufycwoyy1(((NI64)(IL64(2) * n_0)), zeros_0);
        if  (X60Qx_12.fld_0) {
          result_3.fld_0 = X60Qx_12.fld_0;
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_24 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX497tianu1_0_bufycwoyy1((&X60Qx_12));
          exc_0_sysvq0asl = X60QexitExc_24;
          return result_3;}
        ;
        X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs** X60Qlhs_36 = (&result_3.fld_1);
        Numbers_0_I7tianu1_ariqv3zzs X60Qtmp_38 = X60Qx_12.fld_1;
        eQwasMoved_0_Imp9n2e_ariqv3zzs((&X60Qx_12.fld_1));
        void* X60Qxc_12 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs));
        X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* X60Qtmp_37 = ((X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs*)X60Qxc_12);
        if  (X60Qtmp_37 == NIM_NIL) {
          X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_25 = exc_0_sysvq0asl;
          exc_0_sysvq0asl = NIM_NIL;
          eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX497tianu1_0_bufycwoyy1((&X60Qx_12));
          exc_0_sysvq0asl = X60QexitExc_25;
          return (X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1){
            .fld_0 = IL64(8), .fld_1 = result_3.fld_1}
          ;}
        ;
        (*X60Qtmp_37) = (X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs){
          .r_00 = IL64(0), .d_00 = (Buffer_Obj_0_bufycwoyy1){
            .frozen_0 = NIM_FALSE, .dtype_0 = IL64(10), .f64_0 = X60Qtmp_38}}
        ;
        eQdestroyQ_ArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((*X60Qlhs_36));
        (*X60Qlhs_36) = X60Qtmp_37;
        eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX497tianu1_0_bufycwoyy1((&X60Qx_12));}}
    break;}
  return result_3;}
X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* fresh_0_bufycwoyy1(X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* buf_0, seq_0_Iotb7mc_alg6wab0a shape_0){
  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* result_5;
  eQwasmovedQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&result_5));
  seq_0_Iotb7mc_alg6wab0a X60Qx_26 = rowStrides_0_shahzjeb5(shape_0);
  seq_0_Iotb7mc_alg6wab0a X60Qtmp_66 = X60Qx_26;
  void* X60Qxc_26 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1));
  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60Qtmp_65 = ((X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1*)X60Qxc_26);
  if  (X60Qtmp_65 == NIM_NIL) {
    panicOutOfMem_0_sysvq0asl();}
  ;
  X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* X60Qxc_27 = eQdupQ_ArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1(buf_0);
  seq_0_Iotb7mc_alg6wab0a X60Qxc_28 = eQdup_1_Is27omc_alg6wab0a(shape_0);
  (*X60Qtmp_65) = (X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1){
    .r_00 = IL64(0), .d_00 = (CpuArray_Obj_0_bufycwoyy1){
      .buf_0 = X60Qxc_27, .dt_0 = (*buf_0).d_00.dtype_0, .shape_0 = X60Qxc_28, .strides_0 = X60Qtmp_66, .offset_0 = IL64(0), .readOnly_0 = NIM_FALSE}}
  ;
  result_5 = X60Qtmp_65;
  return result_5;}
X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* freshAs_0_bufycwoyy1(X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* buf_1, DType_0_dtyez3dct1 dtype_2, seq_0_Iotb7mc_alg6wab0a shape_1){
  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* result_6;
  {
    {
      (*(&result_6)) = NIM_NIL;
      returnLabelX60Qh_281: ;}}
  result_6 = fresh_0_bufycwoyy1(buf_1, shape_1);
  (*result_6).d_00.dt_0 = dtype_2;
  return result_6;}
NI64 swaps_0_bufycwoyy1(NI64 outer_0, NI64 inner_0, openArray_0_Iley2vg1_bufycwoyy1 strides_0){
  NI64 result_7;
  result_7 = IL64(0);
  NI64 a_6 = IL64(0);
  NI64 X60Qx_27 = len_6_Ijy5gfl1_bufycwoyy1(strides_0);
  if  (a_6 < X60Qx_27) {
    while  (NIM_TRUE) {
      {
        seq_0_Iotb7mc_alg6wab0a* X60Qx_28 = getQ_11_Ifhm4yjX60Qbody_0_bufycwoyy1(strides_0, a_6);
        NI64* X60Qx_29 = getQ_8_Ii9b88k_ans73xenm((&(*X60Qx_28)), outer_0);
        NI64 so_0 = abs_0_Ibvf099_bufycwoyy1((*X60Qx_29));
        seq_0_Iotb7mc_alg6wab0a* X60Qx_30 = getQ_11_Ifhm4yjX60Qbody_0_bufycwoyy1(strides_0, a_6);
        NI64* X60Qx_31 = getQ_8_Ii9b88k_ans73xenm((&(*X60Qx_30)), inner_0);
        NI64 si_0 = abs_0_Ibvf099_bufycwoyy1((*X60Qx_31));
        if  (so_0 == IL64(0)) {
          goto XC2QXB4Qce_4;}
        ;
        XC2QXB4Qcz_5: ;
        if  (si_0 == IL64(0)) {
          goto XC2QXB4Qce_4;}
        ;
        XC2QXB4Qct_3: ;
        {
          if  (si_0 <= so_0) {
            {
              result_7 = IL64(-1);}}
          else {
            {
              if  (result_7 == IL64(0)) {
                {
                  result_7 = IL64(1);}}
              ;}}
          ;}
        XC2QXB4Qce_4: ;
        a_6 = ((NI64)(a_6 + IL64(1)));}
      X60Qx_27 = len_6_Ijy5gfl1_bufycwoyy1(strides_0);
      if (!(a_6 < X60Qx_27)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  return result_7;}
seq_0_Iotb7mc_alg6wab0a memoryOrder_0_bufycwoyy1(seq_0_Iotb7mc_alg6wab0a shape_2, openArray_0_Iley2vg1_bufycwoyy1 strides_1){
  seq_0_Iotb7mc_alg6wab0a result_9;
  {
    {
      (*(&result_9)).len_0 = IL64(0);
      (*(&result_9)).data_0 = NIM_NIL;
      returnLabelX60Qh_283: ;}}
  {
    {
      result_9 = (seq_0_Iotb7mc_alg6wab0a){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_289: ;}}
  NI64 n_24;
  {
    {
      n_24 = shape_2.len_0;
      returnLabelX60Qh_299: ;}}
  NB8 moves_0 = NIM_FALSE;
  NI64 outer_1 = IL64(0);
  while  (NIM_TRUE) {
    if  ((!(outer_1 < ((NI64)(n_24 - IL64(1)))))) {
      goto XC2QXB4Qcl_5;}
    ;
    XC2QXB4Qcz_6: ;
    if  (moves_0) {
      goto XC2QXB4Qcl_5;}
    ;
    XC2QXB4Qct_3: ;
    {
      NI64* X60Qx_32;
      {
        {
          X60Qx_32 = (&(*(&shape_2)).data_0[outer_1]);
          returnLabelX60Qh_303: ;}}
      if  ((!((*X60Qx_32) == IL64(1)))) {
        {
          NI64 inner_1 = ((NI64)(outer_1 + IL64(1)));
          if  (inner_1 < n_24) {
            while  (NIM_TRUE) {
              {
                {
                  NI64* X60Qx_34;
                  {
                    {
                      X60Qx_34 = (&(*(&shape_2)).data_0[inner_1]);
                      returnLabelX60Qh_307: ;}}
                  if  ((*X60Qx_34) == IL64(1)) {
                    {
                      goto X60QL_33;}}
                  ;
                  {
                    NI64 X60Qx_35 = swaps_0_bufycwoyy1(outer_1, inner_1, strides_1);
                    if  ((!(X60Qx_35 == IL64(1)))) {
                      {
                        goto X60QL_33;}}
                    ;}
                  moves_0 = NIM_TRUE;}
                X60QL_33: ;
                inner_1 = ((NI64)(inner_1 + IL64(1)));}
              if (!(inner_1 < n_24)) break;}}
          ;
          XC2QXB4Qlx_7: ;}}
      ;
      outer_1 = ((NI64)(outer_1 + IL64(1)));}
    goto XC2QXB4Qce_4;
    XC2QXB4Qcl_5: ;
    {
      goto XC2QXB4Qlx_1;}
    XC2QXB4Qce_4: ;}
  XC2QXB4Qlx_1: ;
  if  ((!moves_0)) {
    {
      return result_9;}}
  ;
  seq_0_Iotb7mc_alg6wab0a order_3 = newSeq_1_Ifq0odo1X60Qbody_0_bufycwoyy1(n_24);
  NI64 k_0 = IL64(0);
  if  (k_0 < n_24) {
    while  (NIM_TRUE) {
      {
        {
          NI64 elemX60Qh_310 = ((NI64)(((NI64)(n_24 - IL64(1))) - k_0));
          {
            if  ((!(k_0 < (*(&order_3)).len_0))) {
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
                (*(&order_3)).data_0[k_0] = elemX60Qh_310;
                returnLabelX60Qh_315: ;}}
            returnLabelX60Qh_311: ;}}
        k_0 = ((NI64)(k_0 + IL64(1)));}
      if (!(k_0 < n_24)) break;}}
  ;
  XC2QXB4Qlx_9: ;
  k_0 = IL64(1);
  if  (k_0 < n_24) {
    while  (NIM_TRUE) {
      {
        NI64* X60Qx_36;
        {
          {
            if  ((!(k_0 < (*(&order_3)).len_0))) {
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
                X60Qx_36 = (&(*(&(*(&order_3)))).data_0[k_0]);
                returnLabelX60Qh_323: ;}}
            returnLabelX60Qh_319: ;}}
        NI64 axis_0 = (*X60Qx_36);
        NI64 place_0 = k_0;
        NI64 at_0 = ((NI64)(k_0 - IL64(1)));
        if  (IL64(0) <= at_0) {
          while  (NIM_TRUE) {
            {
              NI64* X60Qx_37;
              {
                {
                  if  ((!(at_0 < (*(&order_3)).len_0))) {
                    panic_0_sysvq0asl((string_0_sysvq0asl){
                      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
                    );}
                  ;
                  if  ((!(IL64(0) <= at_0))) {
                    panic_0_sysvq0asl((string_0_sysvq0asl){
                      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
                    );}
                  ;
                  {
                    {
                      X60Qx_37 = (&(*(&(*(&order_3)))).data_0[at_0]);
                      returnLabelX60Qh_331: ;}}
                  returnLabelX60Qh_327: ;}}
              NI64 other_0 = (*X60Qx_37);
              {
                NI64* X60Qx_39;
                {
                  {
                    if  ((!(axis_0 < (*(&shape_2)).len_0))) {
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
                        X60Qx_39 = (&(*(&(*(&shape_2)))).data_0[axis_0]);
                        returnLabelX60Qh_339: ;}}
                    returnLabelX60Qh_335: ;}}
                if  ((*X60Qx_39) == IL64(1)) {
                  {
                    goto X60QL_38;}}
                ;
                {
                  NI64* X60Qx_40;
                  {
                    {
                      if  ((!(other_0 < (*(&shape_2)).len_0))) {
                        panic_0_sysvq0asl((string_0_sysvq0asl){
                          .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
                        );}
                      ;
                      if  ((!(IL64(0) <= other_0))) {
                        panic_0_sysvq0asl((string_0_sysvq0asl){
                          .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
                        );}
                      ;
                      {
                        {
                          X60Qx_40 = (&(*(&(*(&shape_2)))).data_0[other_0]);
                          returnLabelX60Qh_347: ;}}
                      returnLabelX60Qh_343: ;}}
                  if  ((*X60Qx_40) == IL64(1)) {
                    {
                      goto X60QL_38;}}
                  ;}
                NI64 s_4 = swaps_0_bufycwoyy1(axis_0, other_0, strides_1);
                if  (s_4 == IL64(-1)) {
                  {
                    goto XC2QXB4Qlx_13;}}
                ;
                if  (s_4 == IL64(1)) {
                  {
                    place_0 = at_0;}}
                ;}
              X60QL_38: ;
              at_0 = ((NI64)(at_0 - IL64(1)));}
            if (!(IL64(0) <= at_0)) break;}}
        ;
        XC2QXB4Qlx_13: ;
        NI64 m_0 = k_0;
        if  (place_0 < m_0) {
          while  (NIM_TRUE) {
            {
              NI64* X60Qx_41;
              {
                NI64 iX60Qh_349 = ((NI64)(m_0 - IL64(1)));
                {
                  if  ((!(iX60Qh_349 < (*(&order_3)).len_0))) {
                    panic_0_sysvq0asl((string_0_sysvq0asl){
                      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
                    );}
                  ;
                  if  ((!(IL64(0) <= iX60Qh_349))) {
                    panic_0_sysvq0asl((string_0_sysvq0asl){
                      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
                    );}
                  ;
                  {
                    {
                      X60Qx_41 = (&(*(&(*(&order_3)))).data_0[iX60Qh_349]);
                      returnLabelX60Qh_355: ;}}
                  returnLabelX60Qh_351: ;}}
              {
                NI64 elemX60Qh_358 = (*X60Qx_41);
                {
                  if  ((!(m_0 < (*(&order_3)).len_0))) {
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
                      (*(&order_3)).data_0[m_0] = elemX60Qh_358;
                      returnLabelX60Qh_363: ;}}
                  returnLabelX60Qh_359: ;}}
              m_0 = ((NI64)(m_0 - IL64(1)));}
            if (!(place_0 < m_0)) break;}}
        ;
        XC2QXB4Qlx_15: ;
        {
          {
            if  ((!(place_0 < (*(&order_3)).len_0))) {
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
                (*(&order_3)).data_0[place_0] = axis_0;
                returnLabelX60Qh_371: ;}}
            returnLabelX60Qh_367: ;}}
        k_0 = ((NI64)(k_0 + IL64(1)));}
      if (!(k_0 < n_24)) break;}}
  ;
  XC2QXB4Qlx_11: ;
  k_0 = ((NI64)(n_24 - IL64(1)));
  if  (IL64(0) <= k_0) {
    while  (NIM_TRUE) {
      {
        NI64* X60Qx_42;
        {
          {
            if  ((!(k_0 < (*(&order_3)).len_0))) {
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
                X60Qx_42 = (&(*(&(*(&order_3)))).data_0[k_0]);
                returnLabelX60Qh_379: ;}}
            returnLabelX60Qh_375: ;}}
        add_0_I8fahwb_ask5c81m5((&result_9), (*X60Qx_42));
        k_0 = ((NI64)(k_0 - IL64(1)));}
      if (!(IL64(0) <= k_0)) break;}}
  ;
  XC2QXB4Qlx_17: ;
  {
    {
      if  ((!(order_3.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_381 = IL64(0);
          XC2QXB4QlxX60Qh_382: ;
          NB8 fencedX60Qh_383;
          {
            {
              fencedX60Qh_383 = NIM_FALSE;
              returnLabelX60Qh_386: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)order_3.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_383);}}
      ;
      returnLabelX60Qh_384: ;}}
  return result_9;}
seq_0_Iotb7mc_alg6wab0a joinedOrder_0_bufycwoyy1(seq_0_Ivxj9fw_bufycwoyy1 parts_0){
  seq_0_Iotb7mc_alg6wab0a result_11;
  {
    {
      (*(&result_11)).len_0 = IL64(0);
      (*(&result_11)).data_0 = NIM_NIL;
      returnLabelX60Qh_388: ;}}
  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60Qx_43;
  {
    {
      if  ((!(IL64(0) < (*(&parts_0)).len_0))) {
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
          X60Qx_43 = (&(*(&(*(&parts_0)))).data_0[IL64(0)]);
          returnLabelX60Qh_396: ;}}
      returnLabelX60Qh_392: ;}}
  NI64 n_25;
  {
    {
      n_25 = (*(*X60Qx_43)).d_00.shape_0.len_0;
      returnLabelX60Qh_399: ;}}
  result_11 = newSeq_1_Ifq0odo1X60Qbody_0_bufycwoyy1(n_25);
  NB8 moves_1 = NIM_FALSE;
  NI64 k_1 = IL64(0);
  if  (k_1 < n_25) {
    while  (NIM_TRUE) {
      {
        {
          {
            if  ((!(k_1 < (*(&result_11)).len_0))) {
              panic_0_sysvq0asl((string_0_sysvq0asl){
                .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I254376287442003950_bufycwoyy1)}
              );}
            ;
            if  ((!(IL64(0) <= k_1))) {
              panic_0_sysvq0asl((string_0_sysvq0asl){
                .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I5800680306735620323_bufycwoyy1)}
              );}
            ;
            {
              {
                (*(&result_11)).data_0[k_1] = k_1;
                returnLabelX60Qh_407: ;}}
            returnLabelX60Qh_403: ;}}
        NI64 place_1 = k_1;
        NI64 at_1 = ((NI64)(k_1 - IL64(1)));
        if  (IL64(0) <= at_1) {
          while  (NIM_TRUE) {
            {
              NI64* X60Qx_44;
              {
                {
                  if  ((!(at_1 < (*(&result_11)).len_0))) {
                    panic_0_sysvq0asl((string_0_sysvq0asl){
                      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
                    );}
                  ;
                  if  ((!(IL64(0) <= at_1))) {
                    panic_0_sysvq0asl((string_0_sysvq0asl){
                      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
                    );}
                  ;
                  {
                    {
                      X60Qx_44 = (&(*(&(*(&result_11)))).data_0[at_1]);
                      returnLabelX60Qh_415: ;}}
                  returnLabelX60Qh_411: ;}}
              NI64 other_1 = (*X60Qx_44);
              NI64 says_0 = IL64(0);
              openArray_0_Infd36o_bufycwoyy1 X60Qx_45;
              {
                {
                  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60QxX60Qh_418;
                  {
                    {
                      X60QxX60Qh_418 = (*(&parts_0)).data_0;
                      returnLabelX60Qh_422: ;}}
                  X60Qx_45 = (openArray_0_Infd36o_bufycwoyy1){
                    .a_0 = X60QxX60Qh_418, .len_0 = (*(&parts_0)).len_0}
                  ;
                  returnLabelX60Qh_419: ;}}
              {
                NI64 X60Qii_0 = IL64(0);
                NI64 X60Qii_1;
                {
                  {
                    X60Qii_1 = X60Qx_45.len_0;
                    returnLabelX60Qh_425: ;}}
                if  (X60Qii_0 < X60Qii_1) {
                  while  (NIM_TRUE) {
                    {
                      X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60Qii_2;
                      {
                        {
                          X60Qii_2 = (&X60Qx_45.a_0[X60Qii_0]);
                          returnLabelX60Qh_429: ;}}
                      {
                        {
                          NI64* X60Qii_4;
                          {
                            seq_0_Iotb7mc_alg6wab0a* sX60Qh_430 = (&(*(*X60Qii_2)).d_00.shape_0);
                            {
                              if  ((!(k_1 < (*sX60Qh_430).len_0))) {
                                panic_0_sysvq0asl((string_0_sysvq0asl){
                                  .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
                                );}
                              ;
                              if  ((!(IL64(0) <= k_1))) {
                                panic_0_sysvq0asl((string_0_sysvq0asl){
                                  .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
                                );}
                              ;
                              {
                                {
                                  X60Qii_4 = (&(*(&(*sX60Qh_430))).data_0[k_1]);
                                  returnLabelX60Qh_437: ;}}
                              returnLabelX60Qh_433: ;}}
                          if  ((*X60Qii_4) == IL64(1)) {
                            {
                              goto X60Qii_10;}}
                          ;
                          {
                            NI64* X60Qii_5;
                            {
                              seq_0_Iotb7mc_alg6wab0a* sX60Qh_438 = (&(*(*X60Qii_2)).d_00.shape_0);
                              {
                                if  ((!(other_1 < (*sX60Qh_438).len_0))) {
                                  panic_0_sysvq0asl((string_0_sysvq0asl){
                                    .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
                                  );}
                                ;
                                if  ((!(IL64(0) <= other_1))) {
                                  panic_0_sysvq0asl((string_0_sysvq0asl){
                                    .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
                                  );}
                                ;
                                {
                                  {
                                    X60Qii_5 = (&(*(&(*sX60Qh_438))).data_0[other_1]);
                                    returnLabelX60Qh_445: ;}}
                                returnLabelX60Qh_441: ;}}
                            if  ((*X60Qii_5) == IL64(1)) {
                              {
                                goto X60Qii_10;}}
                            ;}
                          NI64* X60Qii_6;
                          {
                            seq_0_Iotb7mc_alg6wab0a* sX60Qh_446 = (&(*(*X60Qii_2)).d_00.strides_0);
                            {
                              if  ((!(k_1 < (*sX60Qh_446).len_0))) {
                                panic_0_sysvq0asl((string_0_sysvq0asl){
                                  .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
                                );}
                              ;
                              if  ((!(IL64(0) <= k_1))) {
                                panic_0_sysvq0asl((string_0_sysvq0asl){
                                  .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
                                );}
                              ;
                              {
                                {
                                  X60Qii_6 = (&(*(&(*sX60Qh_446))).data_0[k_1]);
                                  returnLabelX60Qh_453: ;}}
                              returnLabelX60Qh_449: ;}}
                          NI64 X60Qii_7;
                          {
                            {
                              if  ((*X60Qii_6) < IL64(0)) {
                                {
                                  X60Qii_7 = ((NI64)- (*X60Qii_6));}}
                              else {
                                {
                                  X60Qii_7 = (*X60Qii_6);}}
                              ;
                              returnLabelX60Qh_457: ;}}
                          NI64* X60Qii_8;
                          {
                            seq_0_Iotb7mc_alg6wab0a* sX60Qh_458 = (&(*(*X60Qii_2)).d_00.strides_0);
                            {
                              if  ((!(other_1 < (*sX60Qh_458).len_0))) {
                                panic_0_sysvq0asl((string_0_sysvq0asl){
                                  .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
                                );}
                              ;
                              if  ((!(IL64(0) <= other_1))) {
                                panic_0_sysvq0asl((string_0_sysvq0asl){
                                  .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
                                );}
                              ;
                              {
                                {
                                  X60Qii_8 = (&(*(&(*sX60Qh_458))).data_0[other_1]);
                                  returnLabelX60Qh_465: ;}}
                              returnLabelX60Qh_461: ;}}
                          NI64 X60Qii_9;
                          {
                            {
                              if  ((*X60Qii_8) < IL64(0)) {
                                {
                                  X60Qii_9 = ((NI64)- (*X60Qii_8));}}
                              else {
                                {
                                  X60Qii_9 = (*X60Qii_8);}}
                              ;
                              returnLabelX60Qh_469: ;}}
                          if  (X60Qii_7 <= X60Qii_9) {
                            {
                              says_0 = IL64(-1);}}
                          else {
                            {
                              if  (says_0 == IL64(0)) {
                                {
                                  says_0 = IL64(1);}}
                              ;}}
                          ;}
                        X60Qii_10: ;}
                      X60Qii_0 = ((NI64)(X60Qii_0 + IL64(1)));}
                    {
                      {
                        X60Qii_1 = X60Qx_45.len_0;
                        returnLabelX60Qh_472: ;}}
                    if (!(X60Qii_0 < X60Qii_1)) break;}}
                ;
                X60Qii_3: ;}
              XC2QXB4Qlx_5: ;
              if  (says_0 == IL64(-1)) {
                {
                  goto XC2QXB4Qlx_3;}}
              ;
              if  (says_0 == IL64(1)) {
                {
                  place_1 = at_1;}}
              ;
              at_1 = ((NI64)(at_1 - IL64(1)));}
            if (!(IL64(0) <= at_1)) break;}}
        ;
        XC2QXB4Qlx_3: ;
        NI64 m_1 = k_1;
        if  (place_1 < m_1) {
          while  (NIM_TRUE) {
            {
              NI64* X60Qx_53;
              {
                NI64 iX60Qh_474 = ((NI64)(m_1 - IL64(1)));
                {
                  if  ((!(iX60Qh_474 < (*(&result_11)).len_0))) {
                    panic_0_sysvq0asl((string_0_sysvq0asl){
                      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
                    );}
                  ;
                  if  ((!(IL64(0) <= iX60Qh_474))) {
                    panic_0_sysvq0asl((string_0_sysvq0asl){
                      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
                    );}
                  ;
                  {
                    {
                      X60Qx_53 = (&(*(&(*(&result_11)))).data_0[iX60Qh_474]);
                      returnLabelX60Qh_480: ;}}
                  returnLabelX60Qh_476: ;}}
              {
                NI64 elemX60Qh_483 = (*X60Qx_53);
                {
                  if  ((!(m_1 < (*(&result_11)).len_0))) {
                    panic_0_sysvq0asl((string_0_sysvq0asl){
                      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I254376287442003950_bufycwoyy1)}
                    );}
                  ;
                  if  ((!(IL64(0) <= m_1))) {
                    panic_0_sysvq0asl((string_0_sysvq0asl){
                      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I5800680306735620323_bufycwoyy1)}
                    );}
                  ;
                  {
                    {
                      (*(&result_11)).data_0[m_1] = elemX60Qh_483;
                      returnLabelX60Qh_488: ;}}
                  returnLabelX60Qh_484: ;}}
              m_1 = ((NI64)(m_1 - IL64(1)));
              moves_1 = NIM_TRUE;}
            if (!(place_1 < m_1)) break;}}
        ;
        XC2QXB4Qlx_7: ;
        {
          {
            if  ((!(place_1 < (*(&result_11)).len_0))) {
              panic_0_sysvq0asl((string_0_sysvq0asl){
                .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I254376287442003950_bufycwoyy1)}
              );}
            ;
            if  ((!(IL64(0) <= place_1))) {
              panic_0_sysvq0asl((string_0_sysvq0asl){
                .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I5800680306735620323_bufycwoyy1)}
              );}
            ;
            {
              {
                (*(&result_11)).data_0[place_1] = k_1;
                returnLabelX60Qh_496: ;}}
            returnLabelX60Qh_492: ;}}
        k_1 = ((NI64)(k_1 + IL64(1)));}
      if (!(k_1 < n_25)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  if  ((!moves_1)) {
    {
      {
        {
          if  ((!(result_11.data_0 == NIM_NIL))) {
            {
              NI64 iX60Qh_498 = IL64(0);
              XC2QXB4QlxX60Qh_499: ;
              NB8 fencedX60Qh_500 = seqFenceEnter_0_I2hxadg_alg6wab0a();
              dealloc_1_sysvq0asl(((void*)((void*)result_11.data_0)));
              seqFenceExit_0_sysvq0asl(fencedX60Qh_500);}}
          ;
          returnLabelX60Qh_501: ;}}
      result_11 = newSeqUninit_0_I7whkjh1X60Qbody_0_bufycwoyy1(IL64(0));}}
  ;
  return result_11;}
seq_0_Iotb7mc_alg6wab0a reordered_0_bufycwoyy1(seq_0_Iotb7mc_alg6wab0a s_0, seq_0_Iotb7mc_alg6wab0a order_0){
  seq_0_Iotb7mc_alg6wab0a result_13;
  eQwasMoved_1_Ia0kll01_alg6wab0a((&result_13));
  NI64 X60Qx_54 = len_3_I12oavy1_alg6wab0a(order_0);
  if  (X60Qx_54 == IL64(0)) {
    {
      seq_0_Iotb7mc_alg6wab0a X60Qxc_29 = eQdup_1_Is27omc_alg6wab0a(s_0);
      return X60Qxc_29;}}
  ;
  NI64 X60Qx_55 = len_3_I12oavy1_alg6wab0a(s_0);
  result_13 = newSeq_1_Ifq0odo1X60Qbody_0_bufycwoyy1(X60Qx_55);
  NI64 k_2 = IL64(0);
  NI64 X60Qx_56 = len_3_I12oavy1_alg6wab0a(order_0);
  if  (k_2 < X60Qx_56) {
    while  (NIM_TRUE) {
      {
        NI64* X60Qx_57 = getQ_8_Ii9b88kX60Qbody_0_bufycwoyy1((&order_0), k_2);
        NI64* X60Qx_58 = getQ_8_Ii9b88k_ans73xenm((&s_0), (*X60Qx_57));
        putQ_8_Ijgx1q61_bufycwoyy1((&result_13), k_2, (*X60Qx_58));
        k_2 = ((NI64)(k_2 + IL64(1)));}
      X60Qx_56 = len_3_I12oavy1_alg6wab0a(order_0);
      if (!(k_2 < X60Qx_56)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  return result_13;}
X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* fresh_1_bufycwoyy1(X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* buf_2, seq_0_Iotb7mc_alg6wab0a shape_3, seq_0_Iotb7mc_alg6wab0a order_1){
  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* result_14;
  {
    {
      (*(&result_14)) = NIM_NIL;
      returnLabelX60Qh_503: ;}}
  result_14 = fresh_0_bufycwoyy1(buf_2, shape_3);
  NI64 X60Qx_59;
  {
    {
      X60Qx_59 = order_1.len_0;
      returnLabelX60Qh_506: ;}}
  if  (IL64(0) < X60Qx_59) {
    {
      seq_0_Iotb7mc_alg6wab0a X60Qx_60 = reordered_0_bufycwoyy1(shape_3, order_1);
      seq_0_Iotb7mc_alg6wab0a steps_0 = rowStrides_0_shahzjeb5(X60Qx_60);
      NI64 k_3 = IL64(0);
      NI64 X60Qx_61;
      {
        {
          X60Qx_61 = order_1.len_0;
          returnLabelX60Qh_509: ;}}
      if  (k_3 < X60Qx_61) {
        while  (NIM_TRUE) {
          {
            NI64* X60Qx_62;
            {
              {
                X60Qx_62 = (&(*(&order_1)).data_0[k_3]);
                returnLabelX60Qh_513: ;}}
            NI64* X60Qx_63;
            {
              {
                if  ((!(k_3 < (*(&steps_0)).len_0))) {
                  panic_0_sysvq0asl((string_0_sysvq0asl){
                    .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
                  );}
                ;
                if  ((!(IL64(0) <= k_3))) {
                  panic_0_sysvq0asl((string_0_sysvq0asl){
                    .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
                  );}
                ;
                {
                  {
                    X60Qx_63 = (&(*(&(*(&steps_0)))).data_0[k_3]);
                    returnLabelX60Qh_521: ;}}
                returnLabelX60Qh_517: ;}}
            {
              seq_0_Iotb7mc_alg6wab0a* sX60Qh_522 = (&(*result_14).d_00.strides_0);
              NI64 iX60Qh_523 = (*X60Qx_62);
              NI64 elemX60Qh_524 = (*X60Qx_63);
              {
                if  ((!(iX60Qh_523 < (*sX60Qh_522).len_0))) {
                  panic_0_sysvq0asl((string_0_sysvq0asl){
                    .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I254376287442003950_bufycwoyy1)}
                  );}
                ;
                if  ((!(IL64(0) <= iX60Qh_523))) {
                  panic_0_sysvq0asl((string_0_sysvq0asl){
                    .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I5800680306735620323_bufycwoyy1)}
                  );}
                ;
                {
                  {
                    (*sX60Qh_522).data_0[iX60Qh_523] = elemX60Qh_524;
                    returnLabelX60Qh_529: ;}}
                returnLabelX60Qh_525: ;}}
            k_3 = ((NI64)(k_3 + IL64(1)));}
          {
            {
              X60Qx_61 = order_1.len_0;
              returnLabelX60Qh_532: ;}}
          if (!(k_3 < X60Qx_61)) break;}}
      ;
      XC2QXB4Qlx_1: ;
      {
        {
          if  ((!(steps_0.data_0 == NIM_NIL))) {
            {
              NI64 iX60Qh_534 = IL64(0);
              XC2QXB4QlxX60Qh_535: ;
              NB8 fencedX60Qh_536;
              {
                {
                  fencedX60Qh_536 = NIM_FALSE;
                  returnLabelX60Qh_539: ;}}
              dealloc_1_sysvq0asl(((void*)((void*)steps_0.data_0)));
              seqFenceExit_0_sysvq0asl(fencedX60Qh_536);}}
          ;
          returnLabelX60Qh_537: ;}}
      {
        {
          if  ((!(X60Qx_60.data_0 == NIM_NIL))) {
            {
              NI64 iX60Qh_541 = IL64(0);
              XC2QXB4QlxX60Qh_542: ;
              NB8 fencedX60Qh_543;
              {
                {
                  fencedX60Qh_543 = NIM_FALSE;
                  returnLabelX60Qh_546: ;}}
              dealloc_1_sysvq0asl(((void*)((void*)X60Qx_60.data_0)));
              seqFenceExit_0_sysvq0asl(fencedX60Qh_543);}}
          ;
          returnLabelX60Qh_544: ;}}}}
  ;
  return result_14;}
X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* asPairs_0_bufycwoyy1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_0){
  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* result_15;
  eQwasmovedQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&result_15));
  void* X60Qxc_30 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1));
  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60Qtmp_67 = ((X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1*)X60Qxc_30);
  if  (X60Qtmp_67 == NIM_NIL) {
    panicOutOfMem_0_sysvq0asl();}
  ;
  X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* X60Qxc_31 = eQdupQ_ArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((*a_0).d_00.buf_0);
  seq_0_Iotb7mc_alg6wab0a X60Qxc_32 = eQdup_1_Is27omc_alg6wab0a((*a_0).d_00.shape_0);
  seq_0_Iotb7mc_alg6wab0a X60Qxc_33 = eQdup_1_Is27omc_alg6wab0a((*a_0).d_00.strides_0);
  (*X60Qtmp_67) = (X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1){
    .r_00 = IL64(0), .d_00 = (CpuArray_Obj_0_bufycwoyy1){
      .buf_0 = X60Qxc_31, .dt_0 = (*(*a_0).d_00.buf_0).d_00.dtype_0, .shape_0 = X60Qxc_32, .strides_0 = X60Qxc_33, .offset_0 = ((NI64)(IL64(2) * (*a_0).d_00.offset_0)), .readOnly_0 = (*a_0).d_00.readOnly_0}}
  ;
  result_15 = X60Qtmp_67;
  NI64 k_4 = IL64(0);
  NI64 X60Qx_64 = len_3_I12oavy1_alg6wab0a((*a_0).d_00.strides_0);
  if  (k_4 < X60Qx_64) {
    while  (NIM_TRUE) {
      {
        NI64* X60Qx_65 = getQ_8_Ii9b88k_ans73xenm((&(*a_0).d_00.strides_0), k_4);
        putQ_8_Ijgx1q61_bufycwoyy1((&(*result_15).d_00.strides_0), k_4, ((NI64)(IL64(2) * (*X60Qx_65))));
        k_4 = ((NI64)(k_4 + IL64(1)));}
      X60Qx_64 = len_3_I12oavy1_alg6wab0a((*a_0).d_00.strides_0);
      if (!(k_4 < X60Qx_64)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  add_0_I8fahwb_ask5c81m5((&(*result_15).d_00.shape_0), IL64(2));
  add_0_I8fahwb_ask5c81m5((&(*result_15).d_00.strides_0), IL64(1));
  return result_15;}
X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* fromPairs_0_bufycwoyy1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_1){
  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* result_16;
  {
    {
      (*(&result_16)) = NIM_NIL;
      returnLabelX60Qh_548: ;}}
  NI64 X60Qx_66;
  {
    {
      X60Qx_66 = (*a_1).d_00.shape_0.len_0;
      returnLabelX60Qh_551: ;}}
  NI64 n_26 = ((NI64)(X60Qx_66 - IL64(1)));
  DType_0_dtyez3dct1 X60Qx_67 = complexDType_0_dtyez3dct1((*a_1).d_00.dt_0);
  seq_0_Iotb7mc_alg6wab0a X60Qx_68;
  {
    {
      if  ((!(IL64(0) <= n_26))) {
        panic_0_sysvq0asl((string_0_sysvq0asl){
          .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I10512468462690947708_bufycwoyy1)}
        );}
      ;
      X60Qx_68 = newSeq_1_Ifq0odo1X60Qbody_0_bufycwoyy1(n_26);
      returnLabelX60Qh_554: ;}}
  seq_0_Iotb7mc_alg6wab0a X60Qx_69;
  {
    {
      if  ((!(IL64(0) <= n_26))) {
        panic_0_sysvq0asl((string_0_sysvq0asl){
          .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I10512468462690947708_bufycwoyy1)}
        );}
      ;
      X60Qx_69 = newSeq_1_Ifq0odo1X60Qbody_0_bufycwoyy1(n_26);
      returnLabelX60Qh_557: ;}}
  seq_0_Iotb7mc_alg6wab0a X60Qtmp_69 = X60Qx_68;
  seq_0_Iotb7mc_alg6wab0a X60Qtmp_70 = X60Qx_69;
  void* X60Qxc_34 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1));
  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60Qtmp_68 = ((X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1*)X60Qxc_34);
  if  (X60Qtmp_68 == NIM_NIL) {
    panicOutOfMem_0_sysvq0asl();}
  ;
  X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* X60Qxc_35;
  {
    X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* srcX60Qh_558 = (*a_1).d_00.buf_0;
    {
      if  (srcX60Qh_558) {
        arcInc_0_sysvq0asl((&(*srcX60Qh_558).r_00));}
      ;
      X60Qxc_35 = srcX60Qh_558;
      returnLabelX60Qh_560: ;}}
  NI64 X60Qxc_36 = nimCheckDiv(((NI64)IL64(2)));
  (*X60Qtmp_68) = (X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1){
    .r_00 = IL64(0), .d_00 = (CpuArray_Obj_0_bufycwoyy1){
      .buf_0 = X60Qxc_35, .dt_0 = X60Qx_67, .shape_0 = X60Qtmp_69, .strides_0 = X60Qtmp_70, .offset_0 = ((NI64)_Qlengc_sdiv64((*a_1).d_00.offset_0, ((NI64)X60Qxc_36))), .readOnly_0 = (*a_1).d_00.readOnly_0}}
  ;
  result_16 = X60Qtmp_68;
  NI64 k_5 = IL64(0);
  if  (k_5 < n_26) {
    while  (NIM_TRUE) {
      {
        NI64* X60Qx_70;
        {
          seq_0_Iotb7mc_alg6wab0a* sX60Qh_561 = (&(*a_1).d_00.shape_0);
          {
            if  ((!(k_5 < (*sX60Qh_561).len_0))) {
              panic_0_sysvq0asl((string_0_sysvq0asl){
                .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
              );}
            ;
            if  ((!(IL64(0) <= k_5))) {
              panic_0_sysvq0asl((string_0_sysvq0asl){
                .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
              );}
            ;
            {
              {
                X60Qx_70 = (&(*(&(*sX60Qh_561))).data_0[k_5]);
                returnLabelX60Qh_568: ;}}
            returnLabelX60Qh_564: ;}}
        {
          seq_0_Iotb7mc_alg6wab0a* sX60Qh_569 = (&(*result_16).d_00.shape_0);
          NI64 elemX60Qh_571 = (*X60Qx_70);
          {
            if  ((!(k_5 < (*sX60Qh_569).len_0))) {
              panic_0_sysvq0asl((string_0_sysvq0asl){
                .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I254376287442003950_bufycwoyy1)}
              );}
            ;
            if  ((!(IL64(0) <= k_5))) {
              panic_0_sysvq0asl((string_0_sysvq0asl){
                .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I5800680306735620323_bufycwoyy1)}
              );}
            ;
            {
              {
                (*sX60Qh_569).data_0[k_5] = elemX60Qh_571;
                returnLabelX60Qh_576: ;}}
            returnLabelX60Qh_572: ;}}
        NI64* X60Qx_71;
        {
          seq_0_Iotb7mc_alg6wab0a* sX60Qh_577 = (&(*a_1).d_00.strides_0);
          {
            if  ((!(k_5 < (*sX60Qh_577).len_0))) {
              panic_0_sysvq0asl((string_0_sysvq0asl){
                .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
              );}
            ;
            if  ((!(IL64(0) <= k_5))) {
              panic_0_sysvq0asl((string_0_sysvq0asl){
                .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
              );}
            ;
            {
              {
                X60Qx_71 = (&(*(&(*sX60Qh_577))).data_0[k_5]);
                returnLabelX60Qh_584: ;}}
            returnLabelX60Qh_580: ;}}
        {
          seq_0_Iotb7mc_alg6wab0a* sX60Qh_585 = (&(*result_16).d_00.strides_0);
          NI64 elemX60Qh_587 = ((NI64)((*X60Qx_71) / IL64(2)));
          {
            if  ((!(k_5 < (*sX60Qh_585).len_0))) {
              panic_0_sysvq0asl((string_0_sysvq0asl){
                .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I254376287442003950_bufycwoyy1)}
              );}
            ;
            if  ((!(IL64(0) <= k_5))) {
              panic_0_sysvq0asl((string_0_sysvq0asl){
                .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I5800680306735620323_bufycwoyy1)}
              );}
            ;
            {
              {
                (*sX60Qh_585).data_0[k_5] = elemX60Qh_587;
                returnLabelX60Qh_592: ;}}
            returnLabelX60Qh_588: ;}}
        k_5 = ((NI64)(k_5 + IL64(1)));}
      if (!(k_5 < n_26)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  return result_16;}
X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* withAxis_0_bufycwoyy1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_2){
  NB8 LENGC_OVF_ = NIM_FALSE;
  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* result_17;
  {
    {
      (*(&result_17)) = NIM_NIL;
      returnLabelX60Qh_594: ;}}
  void* X60Qxc_37 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1));
  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* X60Qtmp_71 = ((X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1*)X60Qxc_37);
  if  (X60Qtmp_71 == NIM_NIL) {
    panicOutOfMem_0_sysvq0asl();}
  ;
  X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* X60Qxc_38;
  {
    X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* srcX60Qh_595 = (*a_2).d_00.buf_0;
    {
      if  (srcX60Qh_595) {
        arcInc_0_sysvq0asl((&(*srcX60Qh_595).r_00));}
      ;
      X60Qxc_38 = srcX60Qh_595;
      returnLabelX60Qh_597: ;}}
  seq_0_Iotb7mc_alg6wab0a X60Qxc_39;
  {
    seq_0_Iotb7mc_alg6wab0a aX60Qh_598 = (*a_2).d_00.shape_0;
    {
      NI64 X60QxX60Qh_600;
      {
        {
          X60QxX60Qh_600 = aX60Qh_598.len_0;
          returnLabelX60Qh_606: ;}}
      {
        {
          if  (X60QxX60Qh_600 == IL64(0)) {
            X60Qxc_39 = (seq_0_Iotb7mc_alg6wab0a){
              .len_0 = X60QxX60Qh_600, .data_0 = NIM_NIL}
            ;}
          else {
            NI64 memSizeX60Qh_609;
            {
              {
                NI64 X60QconstRefTempX60Qh_615;
                LENGC_OVF_ = __builtin_mul_overflow(X60QxX60Qh_600, sizeof(NI64), &X60QconstRefTempX60Qh_615);
                memSizeX60Qh_609 = X60QconstRefTempX60Qh_615;
                if  (LENGC_OVF_) {
                  goto XC2QXB4QctX60Qh_617;}
                ;
                XC2QXB4QczX60Qh_616: ;
                if  ((!(((NI64)IL64(4611686018427387903)) < X60QxX60Qh_600))) {
                  goto XC2QXB4QceX60Qh_618;}
                ;
                XC2QXB4QctX60Qh_617: ;
                {
                  memSizeX60Qh_609 = ((NI64)IL64(9223372036854775807));}
                XC2QXB4QceX60Qh_618: ;
                returnLabelX60Qh_619: ;}}
            void* X60QxX60Qh_610 = alloc_1_sysvq0asl(memSizeX60Qh_609);
            X60Qxc_39 = (seq_0_Iotb7mc_alg6wab0a){
              .len_0 = X60QxX60Qh_600, .data_0 = ((NI64*)X60QxX60Qh_610)}
            ;
            if  ((!(X60Qxc_39.data_0 == NIM_NIL))) {
              string_0_sysvq0asl X60QxX60Qh_611 = (string_0_sysvq0asl){
                .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
              ;}
            else {
              X60Qxc_39.len_0 = IL64(0);
              oomHandler_0_sysvq0asl(memSizeX60Qh_609);}
            ;}
          ;
          returnLabelX60Qh_612: ;}}
      NI64 iX60Qh_601 = IL64(0);
      if  (iX60Qh_601 < X60Qxc_39.len_0) {
        while  (NIM_TRUE) {
          X60Qxc_39.data_0[iX60Qh_601] = aX60Qh_598.data_0[iX60Qh_601];
          iX60Qh_601 = ((NI64)(iX60Qh_601 + IL64(1)));
          if (!(iX60Qh_601 < X60Qxc_39.len_0)) break;}}
      ;
      XC2QXB4QlxX60Qh_602: ;
      returnLabelX60Qh_603: ;}}
  seq_0_Iotb7mc_alg6wab0a X60Qxc_40;
  {
    seq_0_Iotb7mc_alg6wab0a aX60Qh_620 = (*a_2).d_00.strides_0;
    {
      NI64 X60QxX60Qh_622;
      {
        {
          X60QxX60Qh_622 = aX60Qh_620.len_0;
          returnLabelX60Qh_628: ;}}
      {
        {
          if  (X60QxX60Qh_622 == IL64(0)) {
            X60Qxc_40 = (seq_0_Iotb7mc_alg6wab0a){
              .len_0 = X60QxX60Qh_622, .data_0 = NIM_NIL}
            ;}
          else {
            NI64 memSizeX60Qh_631;
            {
              {
                NI64 X60QconstRefTempX60Qh_637;
                LENGC_OVF_ = __builtin_mul_overflow(X60QxX60Qh_622, sizeof(NI64), &X60QconstRefTempX60Qh_637);
                memSizeX60Qh_631 = X60QconstRefTempX60Qh_637;
                if  (LENGC_OVF_) {
                  goto XC2QXB4QctX60Qh_639;}
                ;
                XC2QXB4QczX60Qh_638: ;
                if  ((!(((NI64)IL64(4611686018427387903)) < X60QxX60Qh_622))) {
                  goto XC2QXB4QceX60Qh_640;}
                ;
                XC2QXB4QctX60Qh_639: ;
                {
                  memSizeX60Qh_631 = ((NI64)IL64(9223372036854775807));}
                XC2QXB4QceX60Qh_640: ;
                returnLabelX60Qh_641: ;}}
            void* X60QxX60Qh_632 = alloc_1_sysvq0asl(memSizeX60Qh_631);
            X60Qxc_40 = (seq_0_Iotb7mc_alg6wab0a){
              .len_0 = X60QxX60Qh_622, .data_0 = ((NI64*)X60QxX60Qh_632)}
            ;
            if  ((!(X60Qxc_40.data_0 == NIM_NIL))) {
              string_0_sysvq0asl X60QxX60Qh_633 = (string_0_sysvq0asl){
                .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
              ;}
            else {
              X60Qxc_40.len_0 = IL64(0);
              oomHandler_0_sysvq0asl(memSizeX60Qh_631);}
            ;}
          ;
          returnLabelX60Qh_634: ;}}
      NI64 iX60Qh_623 = IL64(0);
      if  (iX60Qh_623 < X60Qxc_40.len_0) {
        while  (NIM_TRUE) {
          X60Qxc_40.data_0[iX60Qh_623] = aX60Qh_620.data_0[iX60Qh_623];
          iX60Qh_623 = ((NI64)(iX60Qh_623 + IL64(1)));
          if (!(iX60Qh_623 < X60Qxc_40.len_0)) break;}}
      ;
      XC2QXB4QlxX60Qh_624: ;
      returnLabelX60Qh_625: ;}}
  (*X60Qtmp_71) = (X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1){
    .r_00 = IL64(0), .d_00 = (CpuArray_Obj_0_bufycwoyy1){
      .buf_0 = X60Qxc_38, .dt_0 = (*a_2).d_00.dt_0, .shape_0 = X60Qxc_39, .strides_0 = X60Qxc_40, .offset_0 = (*a_2).d_00.offset_0, .readOnly_0 = (*a_2).d_00.readOnly_0}}
  ;
  result_17 = X60Qtmp_71;
  {
    seq_0_Iotb7mc_alg6wab0a* sX60Qh_642 = (&(*result_17).d_00.shape_0);
    {
      NB8 fencedX60Qh_644;
      {
        {
          fencedX60Qh_644 = NIM_FALSE;
          returnLabelX60Qh_653: ;}}
      NI64 LX60Qh_645 = (*sX60Qh_642).len_0;
      {
        NI64 X60QxX60Qh_646;
        {
          seq_0_Iotb7mc_alg6wab0a sX60Qh_654 = (*sX60Qh_642);
          {
            if  ((!(sX60Qh_654.data_0 == NIM_NIL))) {
              {
                NI64 X60QxX60Qh_657 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_654.data_0)));
                X60QxX60Qh_646 = X60QxX60Qh_657;}}
            else {
              {
                X60QxX60Qh_646 = IL64(0);}}
            ;
            returnLabelX60Qh_658: ;}}
        if  ((!(X60QxX60Qh_646 < ((NI64)(((NI64)(LX60Qh_645 * sizeof(NI64))) + sizeof(NI64)))))) {
          goto X60QLX60Qh_648;}
        ;
        {
          NB8 X60QxX60Qh_647 = resize_0_Itn1ieo1_ask5c81m5(sX60Qh_642, IL64(1));
          if  (X60QxX60Qh_647) {
            goto X60QLX60Qh_648;}
          ;}
        seqFenceExit_0_sysvq0asl(fencedX60Qh_644);}
      goto X60QLX60Qh_650;
      X60QLX60Qh_648: ;
      {
        (*sX60Qh_642).data_0[LX60Qh_645] = IL64(1);
        NI64* X60QdesugarX60Qh_649 = (&(*sX60Qh_642).len_0);
        (*X60QdesugarX60Qh_649) = ((NI64)((*X60QdesugarX60Qh_649) + IL64(1)));
        seqFenceExit_0_sysvq0asl(fencedX60Qh_644);}
      X60QLX60Qh_650: ;
      returnLabelX60Qh_651: ;}}
  {
    seq_0_Iotb7mc_alg6wab0a* sX60Qh_659 = (&(*result_17).d_00.strides_0);
    {
      NB8 fencedX60Qh_661;
      {
        {
          fencedX60Qh_661 = NIM_FALSE;
          returnLabelX60Qh_670: ;}}
      NI64 LX60Qh_662 = (*sX60Qh_659).len_0;
      {
        NI64 X60QxX60Qh_663;
        {
          seq_0_Iotb7mc_alg6wab0a sX60Qh_671 = (*sX60Qh_659);
          {
            if  ((!(sX60Qh_671.data_0 == NIM_NIL))) {
              {
                NI64 X60QxX60Qh_674 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_671.data_0)));
                X60QxX60Qh_663 = X60QxX60Qh_674;}}
            else {
              {
                X60QxX60Qh_663 = IL64(0);}}
            ;
            returnLabelX60Qh_675: ;}}
        if  ((!(X60QxX60Qh_663 < ((NI64)(((NI64)(LX60Qh_662 * sizeof(NI64))) + sizeof(NI64)))))) {
          goto X60QLX60Qh_665;}
        ;
        {
          NB8 X60QxX60Qh_664 = resize_0_Itn1ieo1_ask5c81m5(sX60Qh_659, IL64(1));
          if  (X60QxX60Qh_664) {
            goto X60QLX60Qh_665;}
          ;}
        seqFenceExit_0_sysvq0asl(fencedX60Qh_661);}
      goto X60QLX60Qh_667;
      X60QLX60Qh_665: ;
      {
        (*sX60Qh_659).data_0[LX60Qh_662] = IL64(0);
        NI64* X60QdesugarX60Qh_666 = (&(*sX60Qh_659).len_0);
        (*X60QdesugarX60Qh_666) = ((NI64)((*X60QdesugarX60Qh_666) + IL64(1)));
        seqFenceExit_0_sysvq0asl(fencedX60Qh_661);}
      X60QLX60Qh_667: ;
      returnLabelX60Qh_668: ;}}
  return result_17;}
X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* part_0_bufycwoyy1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_3, NI64 which_0){
  NB8 LENGC_OVF_ = NIM_FALSE;
  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* result_18;
  {
    {
      (*(&result_18)) = NIM_NIL;
      returnLabelX60Qh_677: ;}}
  result_18 = asPairs_0_bufycwoyy1(a_3);
  seq_0_Iotb7mc_alg6wab0a* X60Qlhs_72 = (&(*result_18).d_00.shape_0);
  seq_0_Iotb7mc_alg6wab0a X60Qlhs_73 = (*result_18).d_00.shape_0;
  seq_0_Iotb7mc_alg6wab0a X60Qxc_41;
  {
    seq_0_Iotb7mc_alg6wab0a aX60Qh_678 = (*a_3).d_00.shape_0;
    {
      NI64 X60QxX60Qh_680;
      {
        {
          X60QxX60Qh_680 = aX60Qh_678.len_0;
          returnLabelX60Qh_686: ;}}
      {
        {
          if  (X60QxX60Qh_680 == IL64(0)) {
            X60Qxc_41 = (seq_0_Iotb7mc_alg6wab0a){
              .len_0 = X60QxX60Qh_680, .data_0 = NIM_NIL}
            ;}
          else {
            NI64 memSizeX60Qh_689;
            {
              {
                NI64 X60QconstRefTempX60Qh_695;
                LENGC_OVF_ = __builtin_mul_overflow(X60QxX60Qh_680, sizeof(NI64), &X60QconstRefTempX60Qh_695);
                memSizeX60Qh_689 = X60QconstRefTempX60Qh_695;
                if  (LENGC_OVF_) {
                  goto XC2QXB4QctX60Qh_697;}
                ;
                XC2QXB4QczX60Qh_696: ;
                if  ((!(((NI64)IL64(4611686018427387903)) < X60QxX60Qh_680))) {
                  goto XC2QXB4QceX60Qh_698;}
                ;
                XC2QXB4QctX60Qh_697: ;
                {
                  memSizeX60Qh_689 = ((NI64)IL64(9223372036854775807));}
                XC2QXB4QceX60Qh_698: ;
                returnLabelX60Qh_699: ;}}
            void* X60QxX60Qh_690 = alloc_1_sysvq0asl(memSizeX60Qh_689);
            X60Qxc_41 = (seq_0_Iotb7mc_alg6wab0a){
              .len_0 = X60QxX60Qh_680, .data_0 = ((NI64*)X60QxX60Qh_690)}
            ;
            if  ((!(X60Qxc_41.data_0 == NIM_NIL))) {
              string_0_sysvq0asl X60QxX60Qh_691 = (string_0_sysvq0asl){
                .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
              ;}
            else {
              X60Qxc_41.len_0 = IL64(0);
              oomHandler_0_sysvq0asl(memSizeX60Qh_689);}
            ;}
          ;
          returnLabelX60Qh_692: ;}}
      NI64 iX60Qh_681 = IL64(0);
      if  (iX60Qh_681 < X60Qxc_41.len_0) {
        while  (NIM_TRUE) {
          X60Qxc_41.data_0[iX60Qh_681] = aX60Qh_678.data_0[iX60Qh_681];
          iX60Qh_681 = ((NI64)(iX60Qh_681 + IL64(1)));
          if (!(iX60Qh_681 < X60Qxc_41.len_0)) break;}}
      ;
      XC2QXB4QlxX60Qh_682: ;
      returnLabelX60Qh_683: ;}}
  (*X60Qlhs_72) = X60Qxc_41;
  {
    {
      if  ((!(X60Qlhs_73.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_701 = IL64(0);
          XC2QXB4QlxX60Qh_702: ;
          NB8 fencedX60Qh_703;
          {
            {
              fencedX60Qh_703 = NIM_FALSE;
              returnLabelX60Qh_706: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)X60Qlhs_73.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_703);}}
      ;
      returnLabelX60Qh_704: ;}}
  NI64 X60Qx_72;
  {
    {
      X60Qx_72 = (*a_3).d_00.shape_0.len_0;
      returnLabelX60Qh_709: ;}}
  {
    seq_0_Iotb7mc_alg6wab0a* sX60QbX60Qh_710 = (&(*result_18).d_00.strides_0);
    {
      if  (X60Qx_72 < (*sX60QbX60Qh_710).len_0) {
        {
          {
            NB8 fencedX60Qh_718;
            {
              {
                fencedX60Qh_718 = NIM_FALSE;
                returnLabelX60Qh_723: ;}}
            NI64 iX60Qh_719 = ((NI64)((*sX60QbX60Qh_710).len_0 - IL64(1)));
            XC2QXB4QlxX60Qh_720: ;
            (*sX60QbX60Qh_710).len_0 = X60Qx_72;
            seqFenceExit_0_sysvq0asl(fencedX60Qh_718);
            returnLabelX60Qh_721: ;}}}
      else {
        NB8 fencedX60Qh_712;
        {
          {
            fencedX60Qh_712 = NIM_FALSE;
            returnLabelX60Qh_725: ;}}
        NI64 iX60Qh_713 = (*sX60QbX60Qh_710).len_0;
        {
          {
            NI64 X60QconstRefTempX60Qh_728;
            LENGC_OVF_ = __builtin_mul_overflow(X60Qx_72, sizeof(NI64), &X60QconstRefTempX60Qh_728);
            NI64 newSizeX60Qh_729 = X60QconstRefTempX60Qh_728;
            if  (LENGC_OVF_) {
              goto XC2QXB4QctX60Qh_731;}
            ;
            XC2QXB4QczX60Qh_730: ;
            if  ((!(((NI64)IL64(4611686018427387903)) < X60Qx_72))) {
              goto XC2QXB4QceX60Qh_732;}
            ;
            XC2QXB4QctX60Qh_731: ;
            {
              oomHandler_0_sysvq0asl(((NI64)IL64(9223372036854775807)));
              goto returnLabelX60Qh_735;}
            XC2QXB4QceX60Qh_732: ;
            NI64 X60QxX60Qh_733;
            {
              seq_0_Iotb7mc_alg6wab0a sX60Qh_736 = (*sX60QbX60Qh_710);
              {
                if  ((!(sX60Qh_736.data_0 == NIM_NIL))) {
                  {
                    NI64 X60QxX60Qh_739 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_736.data_0)));
                    X60QxX60Qh_733 = X60QxX60Qh_739;}}
                else {
                  {
                    X60QxX60Qh_733 = IL64(0);}}
                ;
                returnLabelX60Qh_740: ;}}
            if  (X60QxX60Qh_733 < newSizeX60Qh_729) {
              {
                NB8 X60QxX60Qh_734 = resize_0_Itn1ieo1_ask5c81m5(sX60QbX60Qh_710, ((NI64)(X60Qx_72 - (*sX60QbX60Qh_710).len_0)));
                if  ((!X60QxX60Qh_734)) {
                  {
                    goto returnLabelX60Qh_735;}}
                ;}}
            ;
            (*sX60QbX60Qh_710).len_0 = X60Qx_72;
            returnLabelX60Qh_735: ;}}
        if  (X60Qx_72 <= (*sX60QbX60Qh_710).len_0) {
          if  (iX60Qh_713 < X60Qx_72) {
            while  (NIM_TRUE) {
              (*sX60QbX60Qh_710).data_0[iX60Qh_713] = ((NI64)IL64(0));
              iX60Qh_713 = ((NI64)(iX60Qh_713 + IL64(1)));
              if (!(iX60Qh_713 < X60Qx_72)) break;}}
          ;
          XC2QXB4QlxX60Qh_714: ;}
        ;
        seqFenceExit_0_sysvq0asl(fencedX60Qh_712);}
      ;
      returnLabelX60Qh_715: ;}}
  (*result_18).d_00.offset_0 = ((NI64)((*result_18).d_00.offset_0 + which_0));
  return result_18;}
void walk2_0_bufycwoyy1(Walk_0_bufycwoyy1* result_0, seq_0_Iotb7mc_alg6wab0a shape_4, seq_0_Iotb7mc_alg6wab0a xs_0, NI64 xo_0, seq_0_Iotb7mc_alg6wab0a ys_0, NI64 yo_0){
  NI64 X60Qx_73 = len_3_I12oavy1_alg6wab0a((*result_0).outer_0);
  if  (IL64(0) < X60Qx_73) {
    {
      seq_0_Iotb7mc_alg6wab0a X60Qx_74 = newSeqUninit_0_I7whkjh1X60Qbody_0_bufycwoyy1(IL64(0));
      seq_0_Iotb7mc_alg6wab0a* X60Qlhs_74 = (&(*result_0).outer_0);
      eQdestroy_1_Iez2nr5_alg6wab0a((*X60Qlhs_74));
      (*X60Qlhs_74) = X60Qx_74;
      seq_0_Iotb7mc_alg6wab0a X60Qx_75 = newSeqUninit_0_I7whkjh1X60Qbody_0_bufycwoyy1(IL64(0));
      seq_0_Iotb7mc_alg6wab0a* X60Qlhs_75 = (&(*result_0).sx_0);
      eQdestroy_1_Iez2nr5_alg6wab0a((*X60Qlhs_75));
      (*X60Qlhs_75) = X60Qx_75;
      seq_0_Iotb7mc_alg6wab0a X60Qx_76 = newSeqUninit_0_I7whkjh1X60Qbody_0_bufycwoyy1(IL64(0));
      seq_0_Iotb7mc_alg6wab0a* X60Qlhs_76 = (&(*result_0).sy_0);
      eQdestroy_1_Iez2nr5_alg6wab0a((*X60Qlhs_76));
      (*X60Qlhs_76) = X60Qx_76;
      seq_0_Iotb7mc_alg6wab0a X60Qx_77 = newSeqUninit_0_I7whkjh1X60Qbody_0_bufycwoyy1(IL64(0));
      seq_0_Iotb7mc_alg6wab0a* X60Qlhs_77 = (&(*result_0).index_0);
      eQdestroy_1_Iez2nr5_alg6wab0a((*X60Qlhs_77));
      (*X60Qlhs_77) = X60Qx_77;}}
  ;
  (*result_0).i_0 = xo_0;
  (*result_0).j_0 = yo_0;
  (*result_0).n_0 = IL64(1);
  (*result_0).si_0 = IL64(0);
  (*result_0).sj_0 = IL64(0);
  (*result_0).runs_0 = IL64(0);
  (*result_0).started_0 = NIM_FALSE;
  NI64 X60Qx_78 = size_0_val65rcmq1(shape_4);
  if  (X60Qx_78 == IL64(0)) {
    {
      return;}}
  ;
  NI64 X60Qx_79 = len_3_I12oavy1_alg6wab0a(shape_4);
  NI64 k_6 = ((NI64)(X60Qx_79 - IL64(1)));
  if  (IL64(0) <= k_6) {
    while  (NIM_TRUE) {
      {
        {
          NI64* X60Qx_82 = getQ_8_Ii9b88kX60Qbody_0_bufycwoyy1((&shape_4), k_6);
          if  ((!((*X60Qx_82) == IL64(1)))) {
            {
              goto X60QL_81;}}
          ;}
        goto X60QL_80;
        X60QL_81: ;
        {
          if  ((!((*result_0).n_0 == IL64(1)))) {
            {
              goto X60QL_83;}}
          ;
          NI64* X60Qx_84 = getQ_8_Ii9b88kX60Qbody_0_bufycwoyy1((&shape_4), k_6);
          (*result_0).n_0 = (*X60Qx_84);
          NI64* X60Qx_85 = getQ_8_Ii9b88k_ans73xenm((&xs_0), k_6);
          (*result_0).si_0 = (*X60Qx_85);
          NI64* X60Qx_86 = getQ_8_Ii9b88k_ans73xenm((&ys_0), k_6);
          (*result_0).sj_0 = (*X60Qx_86);}
        goto X60QL_80;
        X60QL_83: ;
        {
          NI64* X60Qx_88 = getQ_8_Ii9b88k_ans73xenm((&xs_0), k_6);
          if  ((!((*X60Qx_88) == ((NI64)((*result_0).n_0 * (*result_0).si_0))))) {
            {
              goto X60QL_87;}}
          ;
          {
            NI64* X60Qx_89 = getQ_8_Ii9b88k_ans73xenm((&ys_0), k_6);
            if  ((!((*X60Qx_89) == ((NI64)((*result_0).n_0 * (*result_0).sj_0))))) {
              {
                goto X60QL_87;}}
            ;}
          NI64* X60Qx_90 = getQ_8_Ii9b88kX60Qbody_0_bufycwoyy1((&shape_4), k_6);
          (*result_0).n_0 = ((NI64)((*result_0).n_0 * (*X60Qx_90)));}
        goto X60QL_80;
        X60QL_87: ;
        {
          goto XC2QXB4Qlx_1;}
        X60QL_80: ;
        k_6 = ((NI64)(k_6 - IL64(1)));}
      if (!(IL64(0) <= k_6)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  (*result_0).runs_0 = IL64(1);
  NI64 a_9 = IL64(0);
  if  (a_9 <= k_6) {
    while  (NIM_TRUE) {
      {
        NI64* X60Qx_91 = getQ_8_Ii9b88kX60Qbody_0_bufycwoyy1((&shape_4), a_9);
        add_0_I8fahwb_ask5c81m5((&(*result_0).outer_0), (*X60Qx_91));
        NI64* X60Qx_92 = getQ_8_Ii9b88k_ans73xenm((&xs_0), a_9);
        add_0_I8fahwb_ask5c81m5((&(*result_0).sx_0), (*X60Qx_92));
        NI64* X60Qx_93 = getQ_8_Ii9b88k_ans73xenm((&ys_0), a_9);
        add_0_I8fahwb_ask5c81m5((&(*result_0).sy_0), (*X60Qx_93));
        add_0_I8fahwb_ask5c81m5((&(*result_0).index_0), IL64(0));
        NI64* X60Qx_94 = getQ_8_Ii9b88kX60Qbody_0_bufycwoyy1((&shape_4), a_9);
        (*result_0).runs_0 = ((NI64)((*result_0).runs_0 * (*X60Qx_94)));
        a_9 = ((NI64)(a_9 + IL64(1)));}
      if (!(a_9 <= k_6)) break;}}
  ;
  XC2QXB4Qlx_3: ;}
void walk1_0_bufycwoyy1(Walk_0_bufycwoyy1* result_1, X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_4){
  walk2_0_bufycwoyy1(result_1, (*a_4).d_00.shape_0, (*a_4).d_00.strides_0, (*a_4).d_00.offset_0, (*a_4).d_00.strides_0, (*a_4).d_00.offset_0);}
void walkInOrder_0_bufycwoyy1(Walk_0_bufycwoyy1* result_2, X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* a_5, seq_0_Iotb7mc_alg6wab0a order_2){
  NI64 X60Qx_95;
  {
    {
      X60Qx_95 = order_2.len_0;
      returnLabelX60Qh_743: ;}}
  if  (X60Qx_95 == IL64(0)) {
    {
      {
        {
          walk2_0_bufycwoyy1(result_2, (*a_5).d_00.shape_0, (*a_5).d_00.strides_0, (*a_5).d_00.offset_0, (*a_5).d_00.strides_0, (*a_5).d_00.offset_0);
          returnLabelX60Qh_746: ;}}
      return;}}
  ;
  seq_0_Iotb7mc_alg6wab0a strides_2 = reordered_0_bufycwoyy1((*a_5).d_00.strides_0, order_2);
  seq_0_Iotb7mc_alg6wab0a X60Qx_96 = reordered_0_bufycwoyy1((*a_5).d_00.shape_0, order_2);
  walk2_0_bufycwoyy1(result_2, X60Qx_96, strides_2, (*a_5).d_00.offset_0, strides_2, (*a_5).d_00.offset_0);
  {
    {
      if  ((!(X60Qx_96.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_748 = IL64(0);
          XC2QXB4QlxX60Qh_749: ;
          NB8 fencedX60Qh_750;
          {
            {
              fencedX60Qh_750 = NIM_FALSE;
              returnLabelX60Qh_753: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)X60Qx_96.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_750);}}
      ;
      returnLabelX60Qh_751: ;}}
  {
    {
      if  ((!(strides_2.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_755 = IL64(0);
          XC2QXB4QlxX60Qh_756: ;
          NB8 fencedX60Qh_757;
          {
            {
              fencedX60Qh_757 = NIM_FALSE;
              returnLabelX60Qh_760: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)strides_2.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_757);}}
      ;
      returnLabelX60Qh_758: ;}}}
Walk_0_bufycwoyy1 emptyWalk_0_bufycwoyy1(void){
  Walk_0_bufycwoyy1 result_19;
  {
    {
      {
        seq_0_Iotb7mc_alg6wab0a* sX60Qh_763 = (&(*(&result_19)).outer_0);
        {
          (*sX60Qh_763).len_0 = IL64(0);
          (*sX60Qh_763).data_0 = NIM_NIL;
          returnLabelX60Qh_764: ;}}
      {
        seq_0_Iotb7mc_alg6wab0a* sX60Qh_765 = (&(*(&result_19)).sx_0);
        {
          (*sX60Qh_765).len_0 = IL64(0);
          (*sX60Qh_765).data_0 = NIM_NIL;
          returnLabelX60Qh_766: ;}}
      {
        seq_0_Iotb7mc_alg6wab0a* sX60Qh_767 = (&(*(&result_19)).sy_0);
        {
          (*sX60Qh_767).len_0 = IL64(0);
          (*sX60Qh_767).data_0 = NIM_NIL;
          returnLabelX60Qh_768: ;}}
      {
        seq_0_Iotb7mc_alg6wab0a* sX60Qh_769 = (&(*(&result_19)).index_0);
        {
          (*sX60Qh_769).len_0 = IL64(0);
          (*sX60Qh_769).data_0 = NIM_NIL;
          returnLabelX60Qh_770: ;}}
      returnLabelX60Qh_762: ;}}
  seq_0_Iotb7mc_alg6wab0a X60Qx_97;
  {
    {
      X60Qx_97 = (seq_0_Iotb7mc_alg6wab0a){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_776: ;}}
  seq_0_Iotb7mc_alg6wab0a X60Qx_98;
  {
    {
      X60Qx_98 = (seq_0_Iotb7mc_alg6wab0a){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_789: ;}}
  seq_0_Iotb7mc_alg6wab0a X60Qx_99;
  {
    {
      X60Qx_99 = (seq_0_Iotb7mc_alg6wab0a){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_802: ;}}
  seq_0_Iotb7mc_alg6wab0a X60Qx_100;
  {
    {
      X60Qx_100 = (seq_0_Iotb7mc_alg6wab0a){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_815: ;}}
  seq_0_Iotb7mc_alg6wab0a X60Qtmp_78 = X60Qx_97;
  seq_0_Iotb7mc_alg6wab0a X60Qtmp_79 = X60Qx_98;
  seq_0_Iotb7mc_alg6wab0a X60Qtmp_80 = X60Qx_99;
  seq_0_Iotb7mc_alg6wab0a X60Qtmp_81 = X60Qx_100;
  result_19 = (Walk_0_bufycwoyy1){
    .outer_0 = X60Qtmp_78, .sx_0 = X60Qtmp_79, .sy_0 = X60Qtmp_80, .index_0 = X60Qtmp_81, .i_0 = IL64(0), .j_0 = IL64(0), .n_0 = IL64(1), .si_0 = IL64(0), .sj_0 = IL64(0), .runs_0 = IL64(0), .started_0 = NIM_FALSE}
  ;
  return result_19;}
NB8 nextRun_0_bufycwoyy1(Walk_0_bufycwoyy1* w_0){
  NB8 result_20;
  if  ((*w_0).runs_0 <= IL64(0)) {
    {
      return NIM_FALSE;}}
  ;
  if  ((*w_0).started_0) {
    {
      NI64 X60Qx_101;
      {
        {
          X60Qx_101 = (*w_0).outer_0.len_0;
          returnLabelX60Qh_825: ;}}
      NI64 k_7 = ((NI64)(X60Qx_101 - IL64(1)));
      if  (IL64(0) <= k_7) {
        while  (NIM_TRUE) {
          {
            NI64* X60Qx_102;
            {
              seq_0_Iotb7mc_alg6wab0a* sX60Qh_826 = (&(*w_0).index_0);
              {
                if  ((!(k_7 < (*sX60Qh_826).len_0))) {
                  panic_0_sysvq0asl((string_0_sysvq0asl){
                    .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
                  );}
                ;
                if  ((!(IL64(0) <= k_7))) {
                  panic_0_sysvq0asl((string_0_sysvq0asl){
                    .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
                  );}
                ;
                {
                  {
                    X60Qx_102 = (&(*(&(*sX60Qh_826))).data_0[k_7]);
                    returnLabelX60Qh_833: ;}}
                returnLabelX60Qh_829: ;}}
            {
              seq_0_Iotb7mc_alg6wab0a* sX60Qh_834 = (&(*w_0).index_0);
              NI64 elemX60Qh_836 = ((NI64)((*X60Qx_102) + IL64(1)));
              {
                if  ((!(k_7 < (*sX60Qh_834).len_0))) {
                  panic_0_sysvq0asl((string_0_sysvq0asl){
                    .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I254376287442003950_bufycwoyy1)}
                  );}
                ;
                if  ((!(IL64(0) <= k_7))) {
                  panic_0_sysvq0asl((string_0_sysvq0asl){
                    .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I5800680306735620323_bufycwoyy1)}
                  );}
                ;
                {
                  {
                    (*sX60Qh_834).data_0[k_7] = elemX60Qh_836;
                    returnLabelX60Qh_841: ;}}
                returnLabelX60Qh_837: ;}}
            NI64* X60Qx_103;
            {
              seq_0_Iotb7mc_alg6wab0a* sX60Qh_842 = (&(*w_0).sx_0);
              {
                if  ((!(k_7 < (*sX60Qh_842).len_0))) {
                  panic_0_sysvq0asl((string_0_sysvq0asl){
                    .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
                  );}
                ;
                if  ((!(IL64(0) <= k_7))) {
                  panic_0_sysvq0asl((string_0_sysvq0asl){
                    .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
                  );}
                ;
                {
                  {
                    X60Qx_103 = (&(*(&(*sX60Qh_842))).data_0[k_7]);
                    returnLabelX60Qh_849: ;}}
                returnLabelX60Qh_845: ;}}
            (*w_0).i_0 = ((NI64)((*w_0).i_0 + (*X60Qx_103)));
            NI64* X60Qx_104;
            {
              seq_0_Iotb7mc_alg6wab0a* sX60Qh_850 = (&(*w_0).sy_0);
              {
                if  ((!(k_7 < (*sX60Qh_850).len_0))) {
                  panic_0_sysvq0asl((string_0_sysvq0asl){
                    .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
                  );}
                ;
                if  ((!(IL64(0) <= k_7))) {
                  panic_0_sysvq0asl((string_0_sysvq0asl){
                    .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
                  );}
                ;
                {
                  {
                    X60Qx_104 = (&(*(&(*sX60Qh_850))).data_0[k_7]);
                    returnLabelX60Qh_857: ;}}
                returnLabelX60Qh_853: ;}}
            (*w_0).j_0 = ((NI64)((*w_0).j_0 + (*X60Qx_104)));
            NI64* X60Qx_105;
            {
              seq_0_Iotb7mc_alg6wab0a* sX60Qh_858 = (&(*w_0).index_0);
              {
                if  ((!(k_7 < (*sX60Qh_858).len_0))) {
                  panic_0_sysvq0asl((string_0_sysvq0asl){
                    .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
                  );}
                ;
                if  ((!(IL64(0) <= k_7))) {
                  panic_0_sysvq0asl((string_0_sysvq0asl){
                    .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
                  );}
                ;
                {
                  {
                    X60Qx_105 = (&(*(&(*sX60Qh_858))).data_0[k_7]);
                    returnLabelX60Qh_865: ;}}
                returnLabelX60Qh_861: ;}}
            NI64* X60Qx_106;
            {
              seq_0_Iotb7mc_alg6wab0a* sX60Qh_866 = (&(*w_0).outer_0);
              {
                if  ((!(k_7 < (*sX60Qh_866).len_0))) {
                  panic_0_sysvq0asl((string_0_sysvq0asl){
                    .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
                  );}
                ;
                if  ((!(IL64(0) <= k_7))) {
                  panic_0_sysvq0asl((string_0_sysvq0asl){
                    .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
                  );}
                ;
                {
                  {
                    X60Qx_106 = (&(*(&(*sX60Qh_866))).data_0[k_7]);
                    returnLabelX60Qh_873: ;}}
                returnLabelX60Qh_869: ;}}
            if  ((*X60Qx_105) < (*X60Qx_106)) {
              {
                goto XC2QXB4Qlx_1;}}
            ;
            NI64* X60Qx_107;
            {
              seq_0_Iotb7mc_alg6wab0a* sX60Qh_874 = (&(*w_0).sx_0);
              {
                if  ((!(k_7 < (*sX60Qh_874).len_0))) {
                  panic_0_sysvq0asl((string_0_sysvq0asl){
                    .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
                  );}
                ;
                if  ((!(IL64(0) <= k_7))) {
                  panic_0_sysvq0asl((string_0_sysvq0asl){
                    .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
                  );}
                ;
                {
                  {
                    X60Qx_107 = (&(*(&(*sX60Qh_874))).data_0[k_7]);
                    returnLabelX60Qh_881: ;}}
                returnLabelX60Qh_877: ;}}
            NI64* X60Qx_108;
            {
              seq_0_Iotb7mc_alg6wab0a* sX60Qh_882 = (&(*w_0).outer_0);
              {
                if  ((!(k_7 < (*sX60Qh_882).len_0))) {
                  panic_0_sysvq0asl((string_0_sysvq0asl){
                    .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
                  );}
                ;
                if  ((!(IL64(0) <= k_7))) {
                  panic_0_sysvq0asl((string_0_sysvq0asl){
                    .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
                  );}
                ;
                {
                  {
                    X60Qx_108 = (&(*(&(*sX60Qh_882))).data_0[k_7]);
                    returnLabelX60Qh_889: ;}}
                returnLabelX60Qh_885: ;}}
            (*w_0).i_0 = ((NI64)((*w_0).i_0 - ((NI64)((*X60Qx_107) * (*X60Qx_108)))));
            NI64* X60Qx_109;
            {
              seq_0_Iotb7mc_alg6wab0a* sX60Qh_890 = (&(*w_0).sy_0);
              {
                if  ((!(k_7 < (*sX60Qh_890).len_0))) {
                  panic_0_sysvq0asl((string_0_sysvq0asl){
                    .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
                  );}
                ;
                if  ((!(IL64(0) <= k_7))) {
                  panic_0_sysvq0asl((string_0_sysvq0asl){
                    .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
                  );}
                ;
                {
                  {
                    X60Qx_109 = (&(*(&(*sX60Qh_890))).data_0[k_7]);
                    returnLabelX60Qh_897: ;}}
                returnLabelX60Qh_893: ;}}
            NI64* X60Qx_110;
            {
              seq_0_Iotb7mc_alg6wab0a* sX60Qh_898 = (&(*w_0).outer_0);
              {
                if  ((!(k_7 < (*sX60Qh_898).len_0))) {
                  panic_0_sysvq0asl((string_0_sysvq0asl){
                    .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
                  );}
                ;
                if  ((!(IL64(0) <= k_7))) {
                  panic_0_sysvq0asl((string_0_sysvq0asl){
                    .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
                  );}
                ;
                {
                  {
                    X60Qx_110 = (&(*(&(*sX60Qh_898))).data_0[k_7]);
                    returnLabelX60Qh_905: ;}}
                returnLabelX60Qh_901: ;}}
            (*w_0).j_0 = ((NI64)((*w_0).j_0 - ((NI64)((*X60Qx_109) * (*X60Qx_110)))));
            {
              seq_0_Iotb7mc_alg6wab0a* sX60Qh_906 = (&(*w_0).index_0);
              {
                if  ((!(k_7 < (*sX60Qh_906).len_0))) {
                  panic_0_sysvq0asl((string_0_sysvq0asl){
                    .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I254376287442003950_bufycwoyy1)}
                  );}
                ;
                if  ((!(IL64(0) <= k_7))) {
                  panic_0_sysvq0asl((string_0_sysvq0asl){
                    .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I5800680306735620323_bufycwoyy1)}
                  );}
                ;
                {
                  {
                    (*sX60Qh_906).data_0[k_7] = IL64(0);
                    returnLabelX60Qh_913: ;}}
                returnLabelX60Qh_909: ;}}
            k_7 = ((NI64)(k_7 - IL64(1)));}
          if (!(IL64(0) <= k_7)) break;}}
      ;
      XC2QXB4Qlx_1: ;}}
  ;
  (*w_0).started_0 = NIM_TRUE;
  (*w_0).runs_0 = ((NI64)((*w_0).runs_0 - IL64(1)));
  result_20 = NIM_TRUE;
  return result_20;}
void takeInnermost_0_bufycwoyy1(Walk_0_bufycwoyy1* w_1, NI64* rows_0, NI64* stepI_0, NI64* stepJ_0){
  NB8 LENGC_OVF_ = NIM_FALSE;
  NI64 X60Qx_111;
  {
    {
      X60Qx_111 = (*w_1).outer_0.len_0;
      returnLabelX60Qh_916: ;}}
  NI64 k_8 = ((NI64)(X60Qx_111 - IL64(1)));
  if  ((!(IL64(0) <= k_8))) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qcz_3: ;
  if  ((!(IL64(0) < (*w_1).runs_0))) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qct_1: ;
  {
    NI64* X60Qx_112;
    {
      {
        X60Qx_112 = (&(*(&(*w_1).outer_0)).data_0[k_8]);
        returnLabelX60Qh_920: ;}}
    (*rows_0) = (*X60Qx_112);
    NI64* X60Qx_113;
    {
      seq_0_Iotb7mc_alg6wab0a* sX60Qh_921 = (&(*w_1).sx_0);
      {
        if  ((!(k_8 < (*sX60Qh_921).len_0))) {
          panic_0_sysvq0asl((string_0_sysvq0asl){
            .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
          );}
        ;
        if  ((!(IL64(0) <= k_8))) {
          panic_0_sysvq0asl((string_0_sysvq0asl){
            .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
          );}
        ;
        {
          {
            X60Qx_113 = (&(*(&(*sX60Qh_921))).data_0[k_8]);
            returnLabelX60Qh_928: ;}}
        returnLabelX60Qh_924: ;}}
    (*stepI_0) = (*X60Qx_113);
    NI64* X60Qx_114;
    {
      seq_0_Iotb7mc_alg6wab0a* sX60Qh_929 = (&(*w_1).sy_0);
      {
        if  ((!(k_8 < (*sX60Qh_929).len_0))) {
          panic_0_sysvq0asl((string_0_sysvq0asl){
            .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
          );}
        ;
        if  ((!(IL64(0) <= k_8))) {
          panic_0_sysvq0asl((string_0_sysvq0asl){
            .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
          );}
        ;
        {
          {
            X60Qx_114 = (&(*(&(*sX60Qh_929))).data_0[k_8]);
            returnLabelX60Qh_936: ;}}
        returnLabelX60Qh_932: ;}}
    (*stepJ_0) = (*X60Qx_114);
    NI64 X60Qxc_42 = nimCheckDiv(((NI64)(*rows_0)));
    (*w_1).runs_0 = ((NI64)_Qlengc_sdiv64((*w_1).runs_0, ((NI64)X60Qxc_42)));
    {
      seq_0_Iotb7mc_alg6wab0a* sX60QbX60Qh_937 = (&(*w_1).outer_0);
      {
        if  (k_8 < (*sX60QbX60Qh_937).len_0) {
          {
            {
              NB8 fencedX60Qh_945;
              {
                {
                  fencedX60Qh_945 = NIM_FALSE;
                  returnLabelX60Qh_950: ;}}
              NI64 iX60Qh_946 = ((NI64)((*sX60QbX60Qh_937).len_0 - IL64(1)));
              XC2QXB4QlxX60Qh_947: ;
              (*sX60QbX60Qh_937).len_0 = k_8;
              seqFenceExit_0_sysvq0asl(fencedX60Qh_945);
              returnLabelX60Qh_948: ;}}}
        else {
          NB8 fencedX60Qh_939;
          {
            {
              fencedX60Qh_939 = NIM_FALSE;
              returnLabelX60Qh_952: ;}}
          NI64 iX60Qh_940 = (*sX60QbX60Qh_937).len_0;
          {
            {
              NI64 X60QconstRefTempX60Qh_955;
              LENGC_OVF_ = __builtin_mul_overflow(k_8, sizeof(NI64), &X60QconstRefTempX60Qh_955);
              NI64 newSizeX60Qh_956 = X60QconstRefTempX60Qh_955;
              if  (LENGC_OVF_) {
                goto XC2QXB4QctX60Qh_958;}
              ;
              XC2QXB4QczX60Qh_957: ;
              if  ((!(((NI64)IL64(4611686018427387903)) < k_8))) {
                goto XC2QXB4QceX60Qh_959;}
              ;
              XC2QXB4QctX60Qh_958: ;
              {
                oomHandler_0_sysvq0asl(((NI64)IL64(9223372036854775807)));
                goto returnLabelX60Qh_962;}
              XC2QXB4QceX60Qh_959: ;
              NI64 X60QxX60Qh_960;
              {
                seq_0_Iotb7mc_alg6wab0a sX60Qh_963 = (*sX60QbX60Qh_937);
                {
                  if  ((!(sX60Qh_963.data_0 == NIM_NIL))) {
                    {
                      NI64 X60QxX60Qh_966 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_963.data_0)));
                      X60QxX60Qh_960 = X60QxX60Qh_966;}}
                  else {
                    {
                      X60QxX60Qh_960 = IL64(0);}}
                  ;
                  returnLabelX60Qh_967: ;}}
              if  (X60QxX60Qh_960 < newSizeX60Qh_956) {
                {
                  NB8 X60QxX60Qh_961 = resize_0_Itn1ieo1_ask5c81m5(sX60QbX60Qh_937, ((NI64)(k_8 - (*sX60QbX60Qh_937).len_0)));
                  if  ((!X60QxX60Qh_961)) {
                    {
                      goto returnLabelX60Qh_962;}}
                  ;}}
              ;
              (*sX60QbX60Qh_937).len_0 = k_8;
              returnLabelX60Qh_962: ;}}
          if  (k_8 <= (*sX60QbX60Qh_937).len_0) {
            if  (iX60Qh_940 < k_8) {
              while  (NIM_TRUE) {
                (*sX60QbX60Qh_937).data_0[iX60Qh_940] = ((NI64)IL64(0));
                iX60Qh_940 = ((NI64)(iX60Qh_940 + IL64(1)));
                if (!(iX60Qh_940 < k_8)) break;}}
            ;
            XC2QXB4QlxX60Qh_941: ;}
          ;
          seqFenceExit_0_sysvq0asl(fencedX60Qh_939);}
        ;
        returnLabelX60Qh_942: ;}}
    {
      seq_0_Iotb7mc_alg6wab0a* sX60QbX60Qh_968 = (&(*w_1).sx_0);
      {
        if  (k_8 < (*sX60QbX60Qh_968).len_0) {
          {
            {
              NB8 fencedX60Qh_976;
              {
                {
                  fencedX60Qh_976 = NIM_FALSE;
                  returnLabelX60Qh_981: ;}}
              NI64 iX60Qh_977 = ((NI64)((*sX60QbX60Qh_968).len_0 - IL64(1)));
              XC2QXB4QlxX60Qh_978: ;
              (*sX60QbX60Qh_968).len_0 = k_8;
              seqFenceExit_0_sysvq0asl(fencedX60Qh_976);
              returnLabelX60Qh_979: ;}}}
        else {
          NB8 fencedX60Qh_970;
          {
            {
              fencedX60Qh_970 = NIM_FALSE;
              returnLabelX60Qh_983: ;}}
          NI64 iX60Qh_971 = (*sX60QbX60Qh_968).len_0;
          {
            {
              NI64 X60QconstRefTempX60Qh_986;
              LENGC_OVF_ = __builtin_mul_overflow(k_8, sizeof(NI64), &X60QconstRefTempX60Qh_986);
              NI64 newSizeX60Qh_987 = X60QconstRefTempX60Qh_986;
              if  (LENGC_OVF_) {
                goto XC2QXB4QctX60Qh_989;}
              ;
              XC2QXB4QczX60Qh_988: ;
              if  ((!(((NI64)IL64(4611686018427387903)) < k_8))) {
                goto XC2QXB4QceX60Qh_990;}
              ;
              XC2QXB4QctX60Qh_989: ;
              {
                oomHandler_0_sysvq0asl(((NI64)IL64(9223372036854775807)));
                goto returnLabelX60Qh_993;}
              XC2QXB4QceX60Qh_990: ;
              NI64 X60QxX60Qh_991;
              {
                seq_0_Iotb7mc_alg6wab0a sX60Qh_994 = (*sX60QbX60Qh_968);
                {
                  if  ((!(sX60Qh_994.data_0 == NIM_NIL))) {
                    {
                      NI64 X60QxX60Qh_997 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_994.data_0)));
                      X60QxX60Qh_991 = X60QxX60Qh_997;}}
                  else {
                    {
                      X60QxX60Qh_991 = IL64(0);}}
                  ;
                  returnLabelX60Qh_998: ;}}
              if  (X60QxX60Qh_991 < newSizeX60Qh_987) {
                {
                  NB8 X60QxX60Qh_992 = resize_0_Itn1ieo1_ask5c81m5(sX60QbX60Qh_968, ((NI64)(k_8 - (*sX60QbX60Qh_968).len_0)));
                  if  ((!X60QxX60Qh_992)) {
                    {
                      goto returnLabelX60Qh_993;}}
                  ;}}
              ;
              (*sX60QbX60Qh_968).len_0 = k_8;
              returnLabelX60Qh_993: ;}}
          if  (k_8 <= (*sX60QbX60Qh_968).len_0) {
            if  (iX60Qh_971 < k_8) {
              while  (NIM_TRUE) {
                (*sX60QbX60Qh_968).data_0[iX60Qh_971] = ((NI64)IL64(0));
                iX60Qh_971 = ((NI64)(iX60Qh_971 + IL64(1)));
                if (!(iX60Qh_971 < k_8)) break;}}
            ;
            XC2QXB4QlxX60Qh_972: ;}
          ;
          seqFenceExit_0_sysvq0asl(fencedX60Qh_970);}
        ;
        returnLabelX60Qh_973: ;}}
    {
      seq_0_Iotb7mc_alg6wab0a* sX60QbX60Qh_999 = (&(*w_1).sy_0);
      {
        if  (k_8 < (*sX60QbX60Qh_999).len_0) {
          {
            {
              NB8 fencedX60Qh_1007;
              {
                {
                  fencedX60Qh_1007 = NIM_FALSE;
                  returnLabelX60Qh_1012: ;}}
              NI64 iX60Qh_1008 = ((NI64)((*sX60QbX60Qh_999).len_0 - IL64(1)));
              XC2QXB4QlxX60Qh_1009: ;
              (*sX60QbX60Qh_999).len_0 = k_8;
              seqFenceExit_0_sysvq0asl(fencedX60Qh_1007);
              returnLabelX60Qh_1010: ;}}}
        else {
          NB8 fencedX60Qh_1001;
          {
            {
              fencedX60Qh_1001 = NIM_FALSE;
              returnLabelX60Qh_1014: ;}}
          NI64 iX60Qh_1002 = (*sX60QbX60Qh_999).len_0;
          growUnsafeImpl_0_Iee2zic1_bufycwoyy1(sX60QbX60Qh_999, k_8);
          if  (k_8 <= (*sX60QbX60Qh_999).len_0) {
            if  (iX60Qh_1002 < k_8) {
              while  (NIM_TRUE) {
                (*sX60QbX60Qh_999).data_0[iX60Qh_1002] = ((NI64)IL64(0));
                iX60Qh_1002 = ((NI64)(iX60Qh_1002 + IL64(1)));
                if (!(iX60Qh_1002 < k_8)) break;}}
            ;
            XC2QXB4QlxX60Qh_1003: ;}
          ;
          seqFenceExit_0_sysvq0asl(fencedX60Qh_1001);}
        ;
        returnLabelX60Qh_1004: ;}}
    setLen_0_Imz3vczX60Qbody_0_bufycwoyy1((&(*w_1).index_0), k_8);}
  XC2QXB4Qce_2: ;}
ErrorCode_0_sysvq0asl checkWalk_0_bufycwoyy1(Walk_0_bufycwoyy1* w_3, NI64 xlen_0, NI64 ylen_0, NI64 zlen_0){
  if  ((*w_3).runs_0 <= IL64(0)) {
    goto XC2QXB4Qct_1;}
  ;
  XC2QXB4Qcz_3: ;
  if  ((!((*w_3).n_0 <= IL64(0)))) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qct_1: ;
  {
    return IL64(0);}
  XC2QXB4Qce_2: ;
  NI64 X60Qx_115 = min_3_sysvq0asl(IL64(0), ((NI64)(((NI64)((*w_3).n_0 - IL64(1))) * (*w_3).si_0)));
  NI64 xlow_0 = ((NI64)((*w_3).i_0 + X60Qx_115));
  NI64 X60Qx_116 = max_3_sysvq0asl(IL64(0), ((NI64)(((NI64)((*w_3).n_0 - IL64(1))) * (*w_3).si_0)));
  NI64 xhigh_0 = ((NI64)((*w_3).i_0 + X60Qx_116));
  NI64 X60Qx_117 = min_3_sysvq0asl(IL64(0), ((NI64)(((NI64)((*w_3).n_0 - IL64(1))) * (*w_3).sj_0)));
  NI64 ylow_0 = ((NI64)((*w_3).j_0 + X60Qx_117));
  NI64 X60Qx_118 = max_3_sysvq0asl(IL64(0), ((NI64)(((NI64)((*w_3).n_0 - IL64(1))) * (*w_3).sj_0)));
  NI64 yhigh_0 = ((NI64)((*w_3).j_0 + X60Qx_118));
  NI64 k_9 = IL64(0);
  NI64 X60Qx_119;
  {
    {
      X60Qx_119 = (*w_3).outer_0.len_0;
      returnLabelX60Qh_1017: ;}}
  if  (k_9 < X60Qx_119) {
    while  (NIM_TRUE) {
      {
        NI64* X60Qx_120;
        {
          {
            X60Qx_120 = (&(*(&(*w_3).outer_0)).data_0[k_9]);
            returnLabelX60Qh_1021: ;}}
        NI64* X60Qx_121;
        {
          seq_0_Iotb7mc_alg6wab0a* sX60Qh_1022 = (&(*w_3).sx_0);
          {
            if  ((!(k_9 < (*sX60Qh_1022).len_0))) {
              panic_0_sysvq0asl((string_0_sysvq0asl){
                .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
              );}
            ;
            if  ((!(IL64(0) <= k_9))) {
              panic_0_sysvq0asl((string_0_sysvq0asl){
                .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
              );}
            ;
            {
              {
                X60Qx_121 = (&(*(&(*sX60Qh_1022))).data_0[k_9]);
                returnLabelX60Qh_1029: ;}}
            returnLabelX60Qh_1025: ;}}
        NI64 x_3 = ((NI64)(((NI64)((*X60Qx_120) - IL64(1))) * (*X60Qx_121)));
        NI64* X60Qx_122;
        {
          {
            X60Qx_122 = (&(*(&(*w_3).outer_0)).data_0[k_9]);
            returnLabelX60Qh_1033: ;}}
        NI64* X60Qx_123;
        {
          seq_0_Iotb7mc_alg6wab0a* sX60Qh_1034 = (&(*w_3).sy_0);
          {
            if  ((!(k_9 < (*sX60Qh_1034).len_0))) {
              panic_0_sysvq0asl((string_0_sysvq0asl){
                .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
              );}
            ;
            if  ((!(IL64(0) <= k_9))) {
              panic_0_sysvq0asl((string_0_sysvq0asl){
                .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
              );}
            ;
            {
              {
                X60Qx_123 = (&(*(&(*sX60Qh_1034))).data_0[k_9]);
                returnLabelX60Qh_1041: ;}}
            returnLabelX60Qh_1037: ;}}
        NI64 y_0 = ((NI64)(((NI64)((*X60Qx_122) - IL64(1))) * (*X60Qx_123)));
        if  (x_3 < IL64(0)) {
          {
            xlow_0 = ((NI64)(xlow_0 + x_3));}}
        else {
          {
            xhigh_0 = ((NI64)(xhigh_0 + x_3));}}
        ;
        if  (y_0 < IL64(0)) {
          {
            ylow_0 = ((NI64)(ylow_0 + y_0));}}
        else {
          {
            yhigh_0 = ((NI64)(yhigh_0 + y_0));}}
        ;
        k_9 = ((NI64)(k_9 + IL64(1)));}
      {
        {
          X60Qx_119 = (*w_3).outer_0.len_0;
          returnLabelX60Qh_1044: ;}}
      if (!(k_9 < X60Qx_119)) break;}}
  ;
  XC2QXB4Qlx_4: ;
  if  (xlow_0 < IL64(0)) {
    goto XC2QXB4Qct_6;}
  ;
  XC2QXB4Qcz_11: ;
  if  (xlen_0 <= xhigh_0) {
    goto XC2QXB4Qct_6;}
  ;
  XC2QXB4Qcz_10: ;
  if  (ylow_0 < IL64(0)) {
    goto XC2QXB4Qct_6;}
  ;
  XC2QXB4Qcz_9: ;
  if  (ylen_0 <= yhigh_0) {
    goto XC2QXB4Qct_6;}
  ;
  XC2QXB4Qcz_8: ;
  if  ((!(zlen_0 < ((NI64)((*w_3).runs_0 * (*w_3).n_0))))) {
    goto XC2QXB4Qce_7;}
  ;
  XC2QXB4Qct_6: ;
  {
    ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1((string_0_sysvq0asl){
      .bytes_0 = 2337490730951401982ull, .more_0 = (&strlit_0_I12164526025447401756_bufycwoyy1)}
    );
    if  (X60QcanRaise_0) {
      return X60QcanRaise_0;}
    ;}
  XC2QXB4Qce_7: ;
  return IL64(0);}
NI64 bufferLen_0_bufycwoyy1(X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* x_0){
  NI64 result_21;
  switch ((*x_0).d_00.dtype_0){
    case IL64(0):
    {
      {
        {
          {
            result_21 = (*(&(*x_0).d_00.b_0)).count_0;
            returnLabelX60Qh_1047: ;}}}}
    break;
    case IL64(1):
    {
      {
        {
          {
            result_21 = (*(&(*x_0).d_00.i8_0)).count_0;
            returnLabelX60Qh_1050: ;}}}}
    break;
    case IL64(2):
    {
      {
        {
          {
            result_21 = (*(&(*x_0).d_00.i16_0)).count_0;
            returnLabelX60Qh_1053: ;}}}}
    break;
    case IL64(3):
    {
      {
        {
          {
            result_21 = (*(&(*x_0).d_00.i32_0)).count_0;
            returnLabelX60Qh_1056: ;}}}}
    break;
    case IL64(4):
    {
      {
        {
          {
            result_21 = (*(&(*x_0).d_00.i64_0)).count_0;
            returnLabelX60Qh_1059: ;}}}}
    break;
    case IL64(5):
    {
      {
        {
          {
            result_21 = (*(&(*x_0).d_00.u8_0)).count_0;
            returnLabelX60Qh_1062: ;}}}}
    break;
    case IL64(6):
    {
      {
        {
          {
            result_21 = (*(&(*x_0).d_00.u16_0)).count_0;
            returnLabelX60Qh_1065: ;}}}}
    break;
    case IL64(7):
    {
      {
        {
          {
            result_21 = (*(&(*x_0).d_00.u32_0)).count_0;
            returnLabelX60Qh_1068: ;}}}}
    break;
    case IL64(8):
    {
      {
        {
          {
            result_21 = (*(&(*x_0).d_00.u64_0)).count_0;
            returnLabelX60Qh_1071: ;}}}}
    break;
    case IL64(9):
    {
      {
        {
          {
            result_21 = (*(&(*x_0).d_00.f32_0)).count_0;
            returnLabelX60Qh_1074: ;}}}}
    break;
    case IL64(10):
    {
      {
        {
          {
            result_21 = (*(&(*x_0).d_00.f64_0)).count_0;
            returnLabelX60Qh_1077: ;}}}}
    break;
    case IL64(11):
    case IL64(12):
    {
      {
        result_21 = IL64(0);}}
    break;}
  return result_21;}
static inline X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX497ro4cf1_bufycwoyy1 newNumbers_0_I0yak311_bufycwoyy1(NI64 n_27, NB8 zeros_12){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX497ro4cf1_bufycwoyy1 result_22;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX497ro4cf1_0_bufycwoyy1((&result_22));
  result_22.fld_0 = IL64(0);
  NI64 bytes_0 = ((NI64)(n_27 * sizeof(NB8)));
  NI64 place_2 = ((NI64)IL64(8));
  if  (IL64(0) < n_27) {
    {
      NI64 X60Qx_124;
      if  (zeros_12) {
        {
          void* X60Qx_125 = alloc0_1_sysvq0asl(bytes_0);
          X60Qx_124 = ((NI64)X60Qx_125);}}
      else {
        {
          void* X60Qx_126 = alloc_1_sysvq0asl(bytes_0);
          X60Qx_124 = ((NI64)X60Qx_126);}}
      ;
      place_2 = X60Qx_124;
      if  (place_2 == IL64(0)) {
        {
          string_0_sysvq0asl X60Qdc_1 = dollarQ_6_Iubkifn_braz3ue8c(n_27);
          NI64 X60Qx_127 = len_4_sysvq0asl(X60Qdc_1);
          string_0_sysvq0asl X60Qdc_2 = newStringOfCap_0_sysvq0asl(((NI64)(X60Qx_127 + IL64(22))));
          add_2_sysvq0asl((&X60Qdc_2), (string_0_sysvq0asl){
            .bytes_0 = 8029185230041476862ull, .more_0 = (&strlit_0_I1245497681284656362_bufycwoyy1)}
          );
          add_2_sysvq0asl((&X60Qdc_2), X60Qdc_1);
          add_2_sysvq0asl((&X60Qdc_2), (string_0_sysvq0asl){
            .bytes_0 = 8243102915232669950ull, .more_0 = (&strlit_0_I13062269031966029943_bufycwoyy1)}
          );
          ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qdc_2);
          if  (X60QcanRaise_0) {
            result_22.fld_0 = X60QcanRaise_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_26 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            nimStrDestroy(X60Qdc_2);
            nimStrDestroy(X60Qdc_1);
            exc_0_sysvq0asl = X60QexitExc_26;
            return result_22;}
          ;
          nimStrDestroy(X60Qdc_2);
          nimStrDestroy(X60Qdc_1);}}
      ;}}
  ;
  Numbers_0_I7ro4cf1_ariqv3zzs* X60Qlhs_82 = (&result_22.fld_1);
  eQdestroy_0_Irbadsy1_ariqv3zzs((&(*X60Qlhs_82)));
  (*X60Qlhs_82) = (Numbers_0_I7ro4cf1_ariqv3zzs){
    .first_0 = ((NB8*)place_2), .count_0 = n_27, .lent_0 = NIM_FALSE, .release_0 = nobody_0_numeec8t01, .owner_0 = ((void*)((NI64)IL64(8)))}
  ;
  return result_22;}
static inline X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX493p523h_bufycwoyy1 newNumbers_0_Iqiywe7_bufycwoyy1(NI64 n_28, NB8 zeros_13){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX493p523h_bufycwoyy1 result_23;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX493p523h_0_bufycwoyy1((&result_23));
  result_23.fld_0 = IL64(0);
  NI64 bytes_1 = ((NI64)(n_28 * sizeof(NI8)));
  NI64 place_3 = ((NI64)IL64(8));
  if  (IL64(0) < n_28) {
    {
      NI64 X60Qx_128;
      if  (zeros_13) {
        {
          void* X60Qx_129 = alloc0_1_sysvq0asl(bytes_1);
          X60Qx_128 = ((NI64)X60Qx_129);}}
      else {
        {
          void* X60Qx_130 = alloc_1_sysvq0asl(bytes_1);
          X60Qx_128 = ((NI64)X60Qx_130);}}
      ;
      place_3 = X60Qx_128;
      if  (place_3 == IL64(0)) {
        {
          string_0_sysvq0asl X60Qdc_3 = dollarQ_6_Iubkifn_braz3ue8c(n_28);
          NI64 X60Qx_131 = len_4_sysvq0asl(X60Qdc_3);
          string_0_sysvq0asl X60Qdc_4 = newStringOfCap_0_sysvq0asl(((NI64)(X60Qx_131 + IL64(22))));
          add_2_sysvq0asl((&X60Qdc_4), (string_0_sysvq0asl){
            .bytes_0 = 8029185230041476862ull, .more_0 = (&strlit_0_I1245497681284656362_bufycwoyy1)}
          );
          add_2_sysvq0asl((&X60Qdc_4), X60Qdc_3);
          add_2_sysvq0asl((&X60Qdc_4), (string_0_sysvq0asl){
            .bytes_0 = 8243102915232669950ull, .more_0 = (&strlit_0_I13062269031966029943_bufycwoyy1)}
          );
          ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qdc_4);
          if  (X60QcanRaise_0) {
            result_23.fld_0 = X60QcanRaise_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_27 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            nimStrDestroy(X60Qdc_4);
            nimStrDestroy(X60Qdc_3);
            exc_0_sysvq0asl = X60QexitExc_27;
            return result_23;}
          ;
          nimStrDestroy(X60Qdc_4);
          nimStrDestroy(X60Qdc_3);}}
      ;}}
  ;
  Numbers_0_I3p523h_ariqv3zzs* X60Qlhs_83 = (&result_23.fld_1);
  eQdestroy_0_Ibppvre1_ariqv3zzs((&(*X60Qlhs_83)));
  (*X60Qlhs_83) = (Numbers_0_I3p523h_ariqv3zzs){
    .first_0 = ((NI8*)place_3), .count_0 = n_28, .lent_0 = NIM_FALSE, .release_0 = nobody_0_numeec8t01, .owner_0 = ((void*)((NI64)IL64(8)))}
  ;
  return result_23;}
static inline X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49wwxxzg1_bufycwoyy1 newNumbers_0_I7y7ma2_bufycwoyy1(NI64 n_29, NB8 zeros_14){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49wwxxzg1_bufycwoyy1 result_24;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49wwxxzg1_0_bufycwoyy1((&result_24));
  result_24.fld_0 = IL64(0);
  NI64 bytes_2 = ((NI64)(n_29 * sizeof(NI16)));
  NI64 place_4 = ((NI64)IL64(8));
  if  (IL64(0) < n_29) {
    {
      NI64 X60Qx_132;
      if  (zeros_14) {
        {
          void* X60Qx_133 = alloc0_1_sysvq0asl(bytes_2);
          X60Qx_132 = ((NI64)X60Qx_133);}}
      else {
        {
          void* X60Qx_134 = alloc_1_sysvq0asl(bytes_2);
          X60Qx_132 = ((NI64)X60Qx_134);}}
      ;
      place_4 = X60Qx_132;
      if  (place_4 == IL64(0)) {
        {
          string_0_sysvq0asl X60Qdc_5 = dollarQ_6_Iubkifn_braz3ue8c(n_29);
          NI64 X60Qx_135 = len_4_sysvq0asl(X60Qdc_5);
          string_0_sysvq0asl X60Qdc_6 = newStringOfCap_0_sysvq0asl(((NI64)(X60Qx_135 + IL64(22))));
          add_2_sysvq0asl((&X60Qdc_6), (string_0_sysvq0asl){
            .bytes_0 = 8029185230041476862ull, .more_0 = (&strlit_0_I1245497681284656362_bufycwoyy1)}
          );
          add_2_sysvq0asl((&X60Qdc_6), X60Qdc_5);
          add_2_sysvq0asl((&X60Qdc_6), (string_0_sysvq0asl){
            .bytes_0 = 8243102915232669950ull, .more_0 = (&strlit_0_I13062269031966029943_bufycwoyy1)}
          );
          ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qdc_6);
          if  (X60QcanRaise_0) {
            result_24.fld_0 = X60QcanRaise_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_28 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            nimStrDestroy(X60Qdc_6);
            nimStrDestroy(X60Qdc_5);
            exc_0_sysvq0asl = X60QexitExc_28;
            return result_24;}
          ;
          nimStrDestroy(X60Qdc_6);
          nimStrDestroy(X60Qdc_5);}}
      ;}}
  ;
  Numbers_0_Iwwxxzg1_ariqv3zzs* X60Qlhs_84 = (&result_24.fld_1);
  eQdestroy_0_Iei1wcn1_ariqv3zzs((&(*X60Qlhs_84)));
  (*X60Qlhs_84) = (Numbers_0_Iwwxxzg1_ariqv3zzs){
    .first_0 = ((NI16*)place_4), .count_0 = n_29, .lent_0 = NIM_FALSE, .release_0 = nobody_0_numeec8t01, .owner_0 = ((void*)((NI64)IL64(8)))}
  ;
  return result_24;}
static inline X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49alug1c1_bufycwoyy1 newNumbers_0_Ihbrre5_bufycwoyy1(NI64 n_30, NB8 zeros_15){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49alug1c1_bufycwoyy1 result_25;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49alug1c1_0_bufycwoyy1((&result_25));
  result_25.fld_0 = IL64(0);
  NI64 bytes_3 = ((NI64)(n_30 * sizeof(NI32)));
  NI64 place_5 = ((NI64)IL64(8));
  if  (IL64(0) < n_30) {
    {
      NI64 X60Qx_136;
      if  (zeros_15) {
        {
          void* X60Qx_137 = alloc0_1_sysvq0asl(bytes_3);
          X60Qx_136 = ((NI64)X60Qx_137);}}
      else {
        {
          void* X60Qx_138 = alloc_1_sysvq0asl(bytes_3);
          X60Qx_136 = ((NI64)X60Qx_138);}}
      ;
      place_5 = X60Qx_136;
      if  (place_5 == IL64(0)) {
        {
          string_0_sysvq0asl X60Qdc_7 = dollarQ_6_Iubkifn_braz3ue8c(n_30);
          NI64 X60Qx_139 = len_4_sysvq0asl(X60Qdc_7);
          string_0_sysvq0asl X60Qdc_8 = newStringOfCap_0_sysvq0asl(((NI64)(X60Qx_139 + IL64(22))));
          add_2_sysvq0asl((&X60Qdc_8), (string_0_sysvq0asl){
            .bytes_0 = 8029185230041476862ull, .more_0 = (&strlit_0_I1245497681284656362_bufycwoyy1)}
          );
          add_2_sysvq0asl((&X60Qdc_8), X60Qdc_7);
          add_2_sysvq0asl((&X60Qdc_8), (string_0_sysvq0asl){
            .bytes_0 = 8243102915232669950ull, .more_0 = (&strlit_0_I13062269031966029943_bufycwoyy1)}
          );
          ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qdc_8);
          if  (X60QcanRaise_0) {
            result_25.fld_0 = X60QcanRaise_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_29 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            nimStrDestroy(X60Qdc_8);
            nimStrDestroy(X60Qdc_7);
            exc_0_sysvq0asl = X60QexitExc_29;
            return result_25;}
          ;
          nimStrDestroy(X60Qdc_8);
          nimStrDestroy(X60Qdc_7);}}
      ;}}
  ;
  Numbers_0_Ialug1c1_ariqv3zzs* X60Qlhs_85 = (&result_25.fld_1);
  eQdestroy_0_Itxwvui_ariqv3zzs((&(*X60Qlhs_85)));
  (*X60Qlhs_85) = (Numbers_0_Ialug1c1_ariqv3zzs){
    .first_0 = ((NI32*)place_5), .count_0 = n_30, .lent_0 = NIM_FALSE, .release_0 = nobody_0_numeec8t01, .owner_0 = ((void*)((NI64)IL64(8)))}
  ;
  return result_25;}
static inline X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49upjo531_bufycwoyy1 newNumbers_0_Itou2ib_bufycwoyy1(NI64 n_31, NB8 zeros_16){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49upjo531_bufycwoyy1 result_26;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49upjo531_0_bufycwoyy1((&result_26));
  result_26.fld_0 = IL64(0);
  NI64 bytes_4 = ((NI64)(n_31 * sizeof(NI64)));
  NI64 place_6 = ((NI64)IL64(8));
  if  (IL64(0) < n_31) {
    {
      NI64 X60Qx_140;
      if  (zeros_16) {
        {
          void* X60Qx_141 = alloc0_1_sysvq0asl(bytes_4);
          X60Qx_140 = ((NI64)X60Qx_141);}}
      else {
        {
          void* X60Qx_142 = alloc_1_sysvq0asl(bytes_4);
          X60Qx_140 = ((NI64)X60Qx_142);}}
      ;
      place_6 = X60Qx_140;
      if  (place_6 == IL64(0)) {
        {
          string_0_sysvq0asl X60Qdc_9 = dollarQ_6_Iubkifn_braz3ue8c(n_31);
          NI64 X60Qx_143 = len_4_sysvq0asl(X60Qdc_9);
          string_0_sysvq0asl X60Qdc_10 = newStringOfCap_0_sysvq0asl(((NI64)(X60Qx_143 + IL64(22))));
          add_2_sysvq0asl((&X60Qdc_10), (string_0_sysvq0asl){
            .bytes_0 = 8029185230041476862ull, .more_0 = (&strlit_0_I1245497681284656362_bufycwoyy1)}
          );
          add_2_sysvq0asl((&X60Qdc_10), X60Qdc_9);
          add_2_sysvq0asl((&X60Qdc_10), (string_0_sysvq0asl){
            .bytes_0 = 8243102915232669950ull, .more_0 = (&strlit_0_I13062269031966029943_bufycwoyy1)}
          );
          ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qdc_10);
          if  (X60QcanRaise_0) {
            result_26.fld_0 = X60QcanRaise_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_30 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            nimStrDestroy(X60Qdc_10);
            nimStrDestroy(X60Qdc_9);
            exc_0_sysvq0asl = X60QexitExc_30;
            return result_26;}
          ;
          nimStrDestroy(X60Qdc_10);
          nimStrDestroy(X60Qdc_9);}}
      ;}}
  ;
  Numbers_0_Iupjo531_ariqv3zzs* X60Qlhs_86 = (&result_26.fld_1);
  eQdestroy_0_I0i3ndx_ariqv3zzs((&(*X60Qlhs_86)));
  (*X60Qlhs_86) = (Numbers_0_Iupjo531_ariqv3zzs){
    .first_0 = ((NI64*)place_6), .count_0 = n_31, .lent_0 = NIM_FALSE, .release_0 = nobody_0_numeec8t01, .owner_0 = ((void*)((NI64)IL64(8)))}
  ;
  return result_26;}
static inline X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49l34eg8_bufycwoyy1 newNumbers_0_Ibaepd7_bufycwoyy1(NI64 n_32, NB8 zeros_17){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49l34eg8_bufycwoyy1 result_27;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49l34eg8_0_bufycwoyy1((&result_27));
  result_27.fld_0 = IL64(0);
  NI64 bytes_5 = ((NI64)(n_32 * sizeof(NU8)));
  NI64 place_7 = ((NI64)IL64(8));
  if  (IL64(0) < n_32) {
    {
      NI64 X60Qx_144;
      if  (zeros_17) {
        {
          void* X60Qx_145 = alloc0_1_sysvq0asl(bytes_5);
          X60Qx_144 = ((NI64)X60Qx_145);}}
      else {
        {
          void* X60Qx_146 = alloc_1_sysvq0asl(bytes_5);
          X60Qx_144 = ((NI64)X60Qx_146);}}
      ;
      place_7 = X60Qx_144;
      if  (place_7 == IL64(0)) {
        {
          string_0_sysvq0asl X60Qdc_11 = dollarQ_6_Iubkifn_braz3ue8c(n_32);
          NI64 X60Qx_147 = len_4_sysvq0asl(X60Qdc_11);
          string_0_sysvq0asl X60Qdc_12 = newStringOfCap_0_sysvq0asl(((NI64)(X60Qx_147 + IL64(22))));
          add_2_sysvq0asl((&X60Qdc_12), (string_0_sysvq0asl){
            .bytes_0 = 8029185230041476862ull, .more_0 = (&strlit_0_I1245497681284656362_bufycwoyy1)}
          );
          add_2_sysvq0asl((&X60Qdc_12), X60Qdc_11);
          add_2_sysvq0asl((&X60Qdc_12), (string_0_sysvq0asl){
            .bytes_0 = 8243102915232669950ull, .more_0 = (&strlit_0_I13062269031966029943_bufycwoyy1)}
          );
          ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qdc_12);
          if  (X60QcanRaise_0) {
            result_27.fld_0 = X60QcanRaise_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_31 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            nimStrDestroy(X60Qdc_12);
            nimStrDestroy(X60Qdc_11);
            exc_0_sysvq0asl = X60QexitExc_31;
            return result_27;}
          ;
          nimStrDestroy(X60Qdc_12);
          nimStrDestroy(X60Qdc_11);}}
      ;}}
  ;
  Numbers_0_Il34eg8_ariqv3zzs* X60Qlhs_87 = (&result_27.fld_1);
  eQdestroy_0_Izzd2d8_ariqv3zzs((&(*X60Qlhs_87)));
  (*X60Qlhs_87) = (Numbers_0_Il34eg8_ariqv3zzs){
    .first_0 = ((NU8*)place_7), .count_0 = n_32, .lent_0 = NIM_FALSE, .release_0 = nobody_0_numeec8t01, .owner_0 = ((void*)((NI64)IL64(8)))}
  ;
  return result_27;}
static inline X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49pwo682_bufycwoyy1 newNumbers_0_I805xo8_bufycwoyy1(NI64 n_33, NB8 zeros_18){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49pwo682_bufycwoyy1 result_28;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49pwo682_0_bufycwoyy1((&result_28));
  result_28.fld_0 = IL64(0);
  NI64 bytes_6 = ((NI64)(n_33 * sizeof(NU16)));
  NI64 place_8 = ((NI64)IL64(8));
  if  (IL64(0) < n_33) {
    {
      NI64 X60Qx_148;
      if  (zeros_18) {
        {
          void* X60Qx_149 = alloc0_1_sysvq0asl(bytes_6);
          X60Qx_148 = ((NI64)X60Qx_149);}}
      else {
        {
          void* X60Qx_150 = alloc_1_sysvq0asl(bytes_6);
          X60Qx_148 = ((NI64)X60Qx_150);}}
      ;
      place_8 = X60Qx_148;
      if  (place_8 == IL64(0)) {
        {
          string_0_sysvq0asl X60Qdc_13 = dollarQ_6_Iubkifn_braz3ue8c(n_33);
          NI64 X60Qx_151 = len_4_sysvq0asl(X60Qdc_13);
          string_0_sysvq0asl X60Qdc_14 = newStringOfCap_0_sysvq0asl(((NI64)(X60Qx_151 + IL64(22))));
          add_2_sysvq0asl((&X60Qdc_14), (string_0_sysvq0asl){
            .bytes_0 = 8029185230041476862ull, .more_0 = (&strlit_0_I1245497681284656362_bufycwoyy1)}
          );
          add_2_sysvq0asl((&X60Qdc_14), X60Qdc_13);
          add_2_sysvq0asl((&X60Qdc_14), (string_0_sysvq0asl){
            .bytes_0 = 8243102915232669950ull, .more_0 = (&strlit_0_I13062269031966029943_bufycwoyy1)}
          );
          ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qdc_14);
          if  (X60QcanRaise_0) {
            result_28.fld_0 = X60QcanRaise_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_32 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            nimStrDestroy(X60Qdc_14);
            nimStrDestroy(X60Qdc_13);
            exc_0_sysvq0asl = X60QexitExc_32;
            return result_28;}
          ;
          nimStrDestroy(X60Qdc_14);
          nimStrDestroy(X60Qdc_13);}}
      ;}}
  ;
  Numbers_0_Ipwo682_ariqv3zzs* X60Qlhs_88 = (&result_28.fld_1);
  eQdestroy_0_Iov3dgp_ariqv3zzs((&(*X60Qlhs_88)));
  (*X60Qlhs_88) = (Numbers_0_Ipwo682_ariqv3zzs){
    .first_0 = ((NU16*)place_8), .count_0 = n_33, .lent_0 = NIM_FALSE, .release_0 = nobody_0_numeec8t01, .owner_0 = ((void*)((NI64)IL64(8)))}
  ;
  return result_28;}
static inline X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49yonsx01_bufycwoyy1 newNumbers_0_Iaq64wy1_bufycwoyy1(NI64 n_34, NB8 zeros_19){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49yonsx01_bufycwoyy1 result_29;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49yonsx01_0_bufycwoyy1((&result_29));
  result_29.fld_0 = IL64(0);
  NI64 bytes_7 = ((NI64)(n_34 * sizeof(NU32)));
  NI64 place_9 = ((NI64)IL64(8));
  if  (IL64(0) < n_34) {
    {
      NI64 X60Qx_152;
      if  (zeros_19) {
        {
          void* X60Qx_153 = alloc0_1_sysvq0asl(bytes_7);
          X60Qx_152 = ((NI64)X60Qx_153);}}
      else {
        {
          void* X60Qx_154 = alloc_1_sysvq0asl(bytes_7);
          X60Qx_152 = ((NI64)X60Qx_154);}}
      ;
      place_9 = X60Qx_152;
      if  (place_9 == IL64(0)) {
        {
          string_0_sysvq0asl X60Qdc_15 = dollarQ_6_Iubkifn_braz3ue8c(n_34);
          NI64 X60Qx_155 = len_4_sysvq0asl(X60Qdc_15);
          string_0_sysvq0asl X60Qdc_16 = newStringOfCap_0_sysvq0asl(((NI64)(X60Qx_155 + IL64(22))));
          add_2_sysvq0asl((&X60Qdc_16), (string_0_sysvq0asl){
            .bytes_0 = 8029185230041476862ull, .more_0 = (&strlit_0_I1245497681284656362_bufycwoyy1)}
          );
          add_2_sysvq0asl((&X60Qdc_16), X60Qdc_15);
          add_2_sysvq0asl((&X60Qdc_16), (string_0_sysvq0asl){
            .bytes_0 = 8243102915232669950ull, .more_0 = (&strlit_0_I13062269031966029943_bufycwoyy1)}
          );
          ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qdc_16);
          if  (X60QcanRaise_0) {
            result_29.fld_0 = X60QcanRaise_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_33 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            nimStrDestroy(X60Qdc_16);
            nimStrDestroy(X60Qdc_15);
            exc_0_sysvq0asl = X60QexitExc_33;
            return result_29;}
          ;
          nimStrDestroy(X60Qdc_16);
          nimStrDestroy(X60Qdc_15);}}
      ;}}
  ;
  Numbers_0_Iyonsx01_ariqv3zzs* X60Qlhs_89 = (&result_29.fld_1);
  eQdestroy_0_Izdq11f_ariqv3zzs((&(*X60Qlhs_89)));
  (*X60Qlhs_89) = (Numbers_0_Iyonsx01_ariqv3zzs){
    .first_0 = ((NU32*)place_9), .count_0 = n_34, .lent_0 = NIM_FALSE, .release_0 = nobody_0_numeec8t01, .owner_0 = ((void*)((NI64)IL64(8)))}
  ;
  return result_29;}
static inline X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49kiqn6s1_bufycwoyy1 newNumbers_0_In8d20w_bufycwoyy1(NI64 n_35, NB8 zeros_20){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49kiqn6s1_bufycwoyy1 result_30;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49kiqn6s1_0_bufycwoyy1((&result_30));
  result_30.fld_0 = IL64(0);
  NI64 bytes_8 = ((NI64)(n_35 * sizeof(NU64)));
  NI64 place_10 = ((NI64)IL64(8));
  if  (IL64(0) < n_35) {
    {
      NI64 X60Qx_156;
      if  (zeros_20) {
        {
          void* X60Qx_157 = alloc0_1_sysvq0asl(bytes_8);
          X60Qx_156 = ((NI64)X60Qx_157);}}
      else {
        {
          void* X60Qx_158 = alloc_1_sysvq0asl(bytes_8);
          X60Qx_156 = ((NI64)X60Qx_158);}}
      ;
      place_10 = X60Qx_156;
      if  (place_10 == IL64(0)) {
        {
          string_0_sysvq0asl X60Qdc_17 = dollarQ_6_Iubkifn_braz3ue8c(n_35);
          NI64 X60Qx_159 = len_4_sysvq0asl(X60Qdc_17);
          string_0_sysvq0asl X60Qdc_18 = newStringOfCap_0_sysvq0asl(((NI64)(X60Qx_159 + IL64(22))));
          add_2_sysvq0asl((&X60Qdc_18), (string_0_sysvq0asl){
            .bytes_0 = 8029185230041476862ull, .more_0 = (&strlit_0_I1245497681284656362_bufycwoyy1)}
          );
          add_2_sysvq0asl((&X60Qdc_18), X60Qdc_17);
          add_2_sysvq0asl((&X60Qdc_18), (string_0_sysvq0asl){
            .bytes_0 = 8243102915232669950ull, .more_0 = (&strlit_0_I13062269031966029943_bufycwoyy1)}
          );
          ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qdc_18);
          if  (X60QcanRaise_0) {
            result_30.fld_0 = X60QcanRaise_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_34 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            nimStrDestroy(X60Qdc_18);
            nimStrDestroy(X60Qdc_17);
            exc_0_sysvq0asl = X60QexitExc_34;
            return result_30;}
          ;
          nimStrDestroy(X60Qdc_18);
          nimStrDestroy(X60Qdc_17);}}
      ;}}
  ;
  Numbers_0_Ikiqn6s1_ariqv3zzs* X60Qlhs_90 = (&result_30.fld_1);
  eQdestroy_0_I6htdg61_ariqv3zzs((&(*X60Qlhs_90)));
  (*X60Qlhs_90) = (Numbers_0_Ikiqn6s1_ariqv3zzs){
    .first_0 = ((NU64*)place_10), .count_0 = n_35, .lent_0 = NIM_FALSE, .release_0 = nobody_0_numeec8t01, .owner_0 = ((void*)((NI64)IL64(8)))}
  ;
  return result_30;}
static inline X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49d2xy7l_bufycwoyy1 newNumbers_0_I6br9bw_bufycwoyy1(NI64 n_36, NB8 zeros_21){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49d2xy7l_bufycwoyy1 result_31;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49d2xy7l_0_bufycwoyy1((&result_31));
  result_31.fld_0 = IL64(0);
  NI64 bytes_9 = ((NI64)(n_36 * sizeof(NF32)));
  NI64 place_11 = ((NI64)IL64(8));
  if  (IL64(0) < n_36) {
    {
      NI64 X60Qx_160;
      if  (zeros_21) {
        {
          void* X60Qx_161 = alloc0_1_sysvq0asl(bytes_9);
          X60Qx_160 = ((NI64)X60Qx_161);}}
      else {
        {
          void* X60Qx_162 = alloc_1_sysvq0asl(bytes_9);
          X60Qx_160 = ((NI64)X60Qx_162);}}
      ;
      place_11 = X60Qx_160;
      if  (place_11 == IL64(0)) {
        {
          string_0_sysvq0asl X60Qdc_19 = dollarQ_6_Iubkifn_braz3ue8c(n_36);
          NI64 X60Qx_163 = len_4_sysvq0asl(X60Qdc_19);
          string_0_sysvq0asl X60Qdc_20 = newStringOfCap_0_sysvq0asl(((NI64)(X60Qx_163 + IL64(22))));
          add_2_sysvq0asl((&X60Qdc_20), (string_0_sysvq0asl){
            .bytes_0 = 8029185230041476862ull, .more_0 = (&strlit_0_I1245497681284656362_bufycwoyy1)}
          );
          add_2_sysvq0asl((&X60Qdc_20), X60Qdc_19);
          add_2_sysvq0asl((&X60Qdc_20), (string_0_sysvq0asl){
            .bytes_0 = 8243102915232669950ull, .more_0 = (&strlit_0_I13062269031966029943_bufycwoyy1)}
          );
          ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qdc_20);
          if  (X60QcanRaise_0) {
            result_31.fld_0 = X60QcanRaise_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_35 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            nimStrDestroy(X60Qdc_20);
            nimStrDestroy(X60Qdc_19);
            exc_0_sysvq0asl = X60QexitExc_35;
            return result_31;}
          ;
          nimStrDestroy(X60Qdc_20);
          nimStrDestroy(X60Qdc_19);}}
      ;}}
  ;
  Numbers_0_Id2xy7l_ariqv3zzs* X60Qlhs_91 = (&result_31.fld_1);
  eQdestroy_0_Iycrbmo1_ariqv3zzs((&(*X60Qlhs_91)));
  (*X60Qlhs_91) = (Numbers_0_Id2xy7l_ariqv3zzs){
    .first_0 = ((NF32*)place_11), .count_0 = n_36, .lent_0 = NIM_FALSE, .release_0 = nobody_0_numeec8t01, .owner_0 = ((void*)((NI64)IL64(8)))}
  ;
  return result_31;}
static inline X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX497tianu1_bufycwoyy1 newNumbers_0_I45toiv_bufycwoyy1(NI64 n_37, NB8 zeros_22){
  X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX497tianu1_bufycwoyy1 result_32;
  eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX497tianu1_0_bufycwoyy1((&result_32));
  result_32.fld_0 = IL64(0);
  NI64 bytes_10 = ((NI64)(n_37 * sizeof(NF64)));
  NI64 place_12 = ((NI64)IL64(8));
  if  (IL64(0) < n_37) {
    {
      NI64 X60Qx_164;
      if  (zeros_22) {
        {
          void* X60Qx_165 = alloc0_1_sysvq0asl(bytes_10);
          X60Qx_164 = ((NI64)X60Qx_165);}}
      else {
        {
          void* X60Qx_166 = alloc_1_sysvq0asl(bytes_10);
          X60Qx_164 = ((NI64)X60Qx_166);}}
      ;
      place_12 = X60Qx_164;
      if  (place_12 == IL64(0)) {
        {
          string_0_sysvq0asl X60Qdc_21 = dollarQ_6_Iubkifn_braz3ue8c(n_37);
          NI64 X60Qx_167 = len_4_sysvq0asl(X60Qdc_21);
          string_0_sysvq0asl X60Qdc_22 = newStringOfCap_0_sysvq0asl(((NI64)(X60Qx_167 + IL64(22))));
          add_2_sysvq0asl((&X60Qdc_22), (string_0_sysvq0asl){
            .bytes_0 = 8029185230041476862ull, .more_0 = (&strlit_0_I1245497681284656362_bufycwoyy1)}
          );
          add_2_sysvq0asl((&X60Qdc_22), X60Qdc_21);
          add_2_sysvq0asl((&X60Qdc_22), (string_0_sysvq0asl){
            .bytes_0 = 8243102915232669950ull, .more_0 = (&strlit_0_I13062269031966029943_bufycwoyy1)}
          );
          ErrorCode_0_sysvq0asl X60QcanRaise_0 = fail_0_faignbvsy1(X60Qdc_22);
          if  (X60QcanRaise_0) {
            result_32.fld_0 = X60QcanRaise_0;
            X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_36 = exc_0_sysvq0asl;
            exc_0_sysvq0asl = NIM_NIL;
            nimStrDestroy(X60Qdc_22);
            nimStrDestroy(X60Qdc_21);
            exc_0_sysvq0asl = X60QexitExc_36;
            return result_32;}
          ;
          nimStrDestroy(X60Qdc_22);
          nimStrDestroy(X60Qdc_21);}}
      ;}}
  ;
  Numbers_0_I7tianu1_ariqv3zzs* X60Qlhs_92 = (&result_32.fld_1);
  eQdestroy_0_I0h93hj1_ariqv3zzs((&(*X60Qlhs_92)));
  (*X60Qlhs_92) = (Numbers_0_I7tianu1_ariqv3zzs){
    .first_0 = ((NF64*)place_12), .count_0 = n_37, .lent_0 = NIM_FALSE, .release_0 = nobody_0_numeec8t01, .owner_0 = ((void*)((NI64)IL64(8)))}
  ;
  return result_32;}
static inline NI64 len_6_Ijy5gfl1_bufycwoyy1(openArray_0_Iley2vg1_bufycwoyy1 a_10){
  NI64 result_45;
  result_45 = a_10.len_0;
  return result_45;}
static inline seq_0_Iotb7mc_alg6wab0a* getQ_11_Ifhm4yjX60Qbody_0_bufycwoyy1(openArray_0_Iley2vg1_bufycwoyy1 xX60Qb_16, NI64 idxX60Qb_1){
  seq_0_Iotb7mc_alg6wab0a* result_47;
  result_47 = (&xX60Qb_16.a_0[idxX60Qb_1]);
  return result_47;}
static inline NI64* getQ_8_Ii9b88kX60Qbody_0_bufycwoyy1(seq_0_Iotb7mc_alg6wab0a* sX60Qb_9, NI64 iX60Qb_4){
  NI64* result_48;
  result_48 = (&(*sX60Qb_9).data_0[iX60Qb_4]);
  return result_48;}
static inline NI64 abs_0_Ibvf099_bufycwoyy1(NI64 x_17){
  NI64 result_49;
  NI64 X60Qx_179;
  if  (x_17 < IL64(0)) {
    {
      X60Qx_179 = ((NI64)- x_17);}}
  else {
    {
      X60Qx_179 = x_17;}}
  ;
  result_49 = X60Qx_179;
  return result_49;}
static inline seq_0_Iotb7mc_alg6wab0a newSeqUninit_0_I7whkjh1X60Qbody_0_bufycwoyy1(NI64 sizeX60Qb_2){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Iotb7mc_alg6wab0a result_50;
  if  (sizeX60Qb_2 == IL64(0)) {
    result_50 = (seq_0_Iotb7mc_alg6wab0a){
      .len_0 = sizeX60Qb_2, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_0;
    {
      {
        NI64 X60QconstRefTempX60Qh_1110;
        LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qb_2, sizeof(NI64), &X60QconstRefTempX60Qh_1110);
        memSize_0 = X60QconstRefTempX60Qh_1110;
        if  (LENGC_OVF_) {
          goto XC2QXB4QctX60Qh_1112;}
        ;
        XC2QXB4QczX60Qh_1111: ;
        if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qb_2))) {
          goto XC2QXB4QceX60Qh_1113;}
        ;
        XC2QXB4QctX60Qh_1112: ;
        {
          memSize_0 = ((NI64)IL64(9223372036854775807));}
        XC2QXB4QceX60Qh_1113: ;
        returnLabelX60Qh_1114: ;}}
    void* X60Qx_180 = alloc_1_sysvq0asl(memSize_0);
    result_50 = (seq_0_Iotb7mc_alg6wab0a){
      .len_0 = sizeX60Qb_2, .data_0 = ((NI64*)X60Qx_180)}
    ;
    if  ((!(result_50.data_0 == NIM_NIL))) {
      string_0_sysvq0asl X60Qx_181 = (string_0_sysvq0asl){
        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
      ;}
    else {
      result_50.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_0);}
    ;}
  ;
  return result_50;}
seq_0_Iotb7mc_alg6wab0a newSeq_1_Ifq0odo1X60Qbody_0_bufycwoyy1(NI64 sizeX60Qb_4){
  seq_0_Iotb7mc_alg6wab0a result_54;
  if  (sizeX60Qb_4 == IL64(0)) {
    result_54 = (seq_0_Iotb7mc_alg6wab0a){
      .len_0 = sizeX60Qb_4, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_1 = memSizeInBytes_0_Iqj0wsf_alg6wab0a(sizeX60Qb_4);
    void* X60Qx_182 = alloc_1_sysvq0asl(memSize_1);
    result_54 = (seq_0_Iotb7mc_alg6wab0a){
      .len_0 = sizeX60Qb_4, .data_0 = ((NI64*)X60Qx_182)}
    ;
    if  ((!(result_54.data_0 == NIM_NIL))) {
      NI64 i_5 = IL64(0);
      if  (i_5 < sizeX60Qb_4) {
        while  (NIM_TRUE) {
          result_54.data_0[i_5] = ((NI64)IL64(0));
          i_5 = ((NI64)(i_5 + IL64(1)));
          if (!(i_5 < sizeX60Qb_4)) break;}}
      ;
      XC2QXB4Qlx_1: ;}
    else {
      result_54.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_1);}
    ;}
  ;
  return result_54;}
seq_0_Iotb7mc_alg6wab0a newSeq_1_Ifq0odo1_bufycwoyy1(NI64 size_4){
  if  ((!(IL64(0) <= size_4))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I10512468462690947708_bufycwoyy1)}
    );}
  ;
  seq_0_Iotb7mc_alg6wab0a resultX60Qwres_0;
  resultX60Qwres_0 = newSeq_1_Ifq0odo1X60Qbody_0_bufycwoyy1(size_4);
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
static inline X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** getQ_8_I218t15_bufycwoyy1(seq_0_Ivxj9fw_bufycwoyy1* s_14, NI64 i_7){
  if  ((!(i_7 < (*s_14).len_0))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
    );}
  ;
  if  ((!(IL64(0) <= i_7))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
    );}
  ;
  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** resultX60Qwres_0;
  {
    {
      resultX60Qwres_0 = (&(*(&(*s_14))).data_0[i_7]);
      returnLabelX60Qh_1142: ;}}
  return resultX60Qwres_0;}
static inline openArray_0_Infd36o_bufycwoyy1 toOpenArray_1_Ifpxuyx1_bufycwoyy1(seq_0_Ivxj9fw_bufycwoyy1* s_15){
  openArray_0_Infd36o_bufycwoyy1 result_57;
  X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** X60Qx_187;
  {
    {
      X60Qx_187 = (*s_15).data_0;
      returnLabelX60Qh_1145: ;}}
  result_57 = (openArray_0_Infd36o_bufycwoyy1){
    .a_0 = X60Qx_187, .len_0 = (*s_15).len_0}
  ;
  return result_57;}
void setLen_0_Imz3vczX60Qbody_0_bufycwoyy1(seq_0_Iotb7mc_alg6wab0a* sX60Qb_18, NI64 newLenX60Qb_1){
  NB8 LENGC_OVF_ = NIM_FALSE;
  if  (newLenX60Qb_1 < (*sX60Qb_18).len_0) {
    {
      {
        NB8 fencedX60Qh_1148;
        {
          {
            fencedX60Qh_1148 = NIM_FALSE;
            returnLabelX60Qh_1153: ;}}
        NI64 iX60Qh_1149 = ((NI64)((*sX60Qb_18).len_0 - IL64(1)));
        XC2QXB4QlxX60Qh_1150: ;
        (*sX60Qb_18).len_0 = newLenX60Qb_1;
        seqFenceExit_0_sysvq0asl(fencedX60Qh_1148);
        returnLabelX60Qh_1151: ;}}}
  else {
    NB8 fenced_1;
    {
      {
        fenced_1 = NIM_FALSE;
        returnLabelX60Qh_1155: ;}}
    NI64 i_9 = (*sX60Qb_18).len_0;
    {
      {
        NI64 X60QconstRefTempX60Qh_1158;
        LENGC_OVF_ = __builtin_mul_overflow(newLenX60Qb_1, sizeof(NI64), &X60QconstRefTempX60Qh_1158);
        NI64 newSizeX60Qh_1159 = X60QconstRefTempX60Qh_1158;
        if  (LENGC_OVF_) {
          goto XC2QXB4QctX60Qh_1161;}
        ;
        XC2QXB4QczX60Qh_1160: ;
        if  ((!(((NI64)IL64(4611686018427387903)) < newLenX60Qb_1))) {
          goto XC2QXB4QceX60Qh_1162;}
        ;
        XC2QXB4QctX60Qh_1161: ;
        {
          oomHandler_0_sysvq0asl(((NI64)IL64(9223372036854775807)));
          goto returnLabelX60Qh_1165;}
        XC2QXB4QceX60Qh_1162: ;
        NI64 X60QxX60Qh_1163;
        {
          seq_0_Iotb7mc_alg6wab0a sX60Qh_1166 = (*sX60Qb_18);
          {
            if  ((!(sX60Qh_1166.data_0 == NIM_NIL))) {
              {
                NI64 X60QxX60Qh_1169 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_1166.data_0)));
                X60QxX60Qh_1163 = X60QxX60Qh_1169;}}
            else {
              {
                X60QxX60Qh_1163 = IL64(0);}}
            ;
            returnLabelX60Qh_1170: ;}}
        if  (X60QxX60Qh_1163 < newSizeX60Qh_1159) {
          {
            NB8 X60QxX60Qh_1164 = resize_0_Itn1ieo1_ask5c81m5(sX60Qb_18, ((NI64)(newLenX60Qb_1 - (*sX60Qb_18).len_0)));
            if  ((!X60QxX60Qh_1164)) {
              {
                goto returnLabelX60Qh_1165;}}
            ;}}
        ;
        (*sX60Qb_18).len_0 = newLenX60Qb_1;
        returnLabelX60Qh_1165: ;}}
    if  (newLenX60Qb_1 <= (*sX60Qb_18).len_0) {
      if  (i_9 < newLenX60Qb_1) {
        while  (NIM_TRUE) {
          (*sX60Qb_18).data_0[i_9] = ((NI64)IL64(0));
          i_9 = ((NI64)(i_9 + IL64(1)));
          if (!(i_9 < newLenX60Qb_1)) break;}}
      ;
      XC2QXB4Qlx_1: ;}
    ;
    seqFenceExit_0_sysvq0asl(fenced_1);}
  ;}
void setLen_0_Imz3vcz_bufycwoyy1(seq_0_Iotb7mc_alg6wab0a* s_18, NI64 newLen_1){
  NB8 LENGC_OVF_ = NIM_FALSE;
  if  ((!(IL64(0) <= newLen_1))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I5762767931377970487_bufycwoyy1)}
    );}
  ;
  {
    {
      if  (newLen_1 < (*s_18).len_0) {
        {
          {
            NB8 fencedX60Qh_1179;
            {
              {
                fencedX60Qh_1179 = NIM_FALSE;
                returnLabelX60Qh_1184: ;}}
            NI64 iX60Qh_1180 = ((NI64)((*s_18).len_0 - IL64(1)));
            XC2QXB4QlxX60Qh_1181: ;
            (*s_18).len_0 = newLen_1;
            seqFenceExit_0_sysvq0asl(fencedX60Qh_1179);
            returnLabelX60Qh_1182: ;}}}
      else {
        NB8 fencedX60Qh_1173;
        {
          {
            fencedX60Qh_1173 = NIM_FALSE;
            returnLabelX60Qh_1186: ;}}
        NI64 iX60Qh_1174 = (*s_18).len_0;
        {
          {
            NI64 X60QconstRefTempX60Qh_1189;
            LENGC_OVF_ = __builtin_mul_overflow(newLen_1, sizeof(NI64), &X60QconstRefTempX60Qh_1189);
            NI64 newSizeX60Qh_1190 = X60QconstRefTempX60Qh_1189;
            if  (LENGC_OVF_) {
              goto XC2QXB4QctX60Qh_1192;}
            ;
            XC2QXB4QczX60Qh_1191: ;
            if  ((!(((NI64)IL64(4611686018427387903)) < newLen_1))) {
              goto XC2QXB4QceX60Qh_1193;}
            ;
            XC2QXB4QctX60Qh_1192: ;
            {
              oomHandler_0_sysvq0asl(((NI64)IL64(9223372036854775807)));
              goto returnLabelX60Qh_1196;}
            XC2QXB4QceX60Qh_1193: ;
            NI64 X60QxX60Qh_1194;
            {
              seq_0_Iotb7mc_alg6wab0a sX60Qh_1197 = (*s_18);
              {
                if  ((!(sX60Qh_1197.data_0 == NIM_NIL))) {
                  {
                    NI64 X60QxX60Qh_1200 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_1197.data_0)));
                    X60QxX60Qh_1194 = X60QxX60Qh_1200;}}
                else {
                  {
                    X60QxX60Qh_1194 = IL64(0);}}
                ;
                returnLabelX60Qh_1201: ;}}
            if  (X60QxX60Qh_1194 < newSizeX60Qh_1190) {
              {
                NB8 X60QxX60Qh_1195 = resize_0_Itn1ieo1_ask5c81m5(s_18, ((NI64)(newLen_1 - (*s_18).len_0)));
                if  ((!X60QxX60Qh_1195)) {
                  {
                    goto returnLabelX60Qh_1196;}}
                ;}}
            ;
            (*s_18).len_0 = newLen_1;
            returnLabelX60Qh_1196: ;}}
        if  (newLen_1 <= (*s_18).len_0) {
          if  (iX60Qh_1174 < newLen_1) {
            while  (NIM_TRUE) {
              (*s_18).data_0[iX60Qh_1174] = ((NI64)IL64(0));
              iX60Qh_1174 = ((NI64)(iX60Qh_1174 + IL64(1)));
              if (!(iX60Qh_1174 < newLen_1)) break;}}
          ;
          XC2QXB4QlxX60Qh_1175: ;}
        ;
        seqFenceExit_0_sysvq0asl(fencedX60Qh_1173);}
      ;
      returnLabelX60Qh_1176: ;}}}
static inline NI64 len_6_I2koemx_bufycwoyy1(openArray_0_Infd36o_bufycwoyy1 a_13){
  NI64 result_78;
  result_78 = a_13.len_0;
  return result_78;}
void growUnsafeImpl_0_Iee2zic1_bufycwoyy1(seq_0_Iotb7mc_alg6wab0a* s_25, NI64 newLen_5){
  NB8 LENGC_OVF_ = NIM_FALSE;
  NI64 X60QconstRefTemp_0;
  LENGC_OVF_ = __builtin_mul_overflow(newLen_5, sizeof(NI64), &X60QconstRefTemp_0);
  NI64 newSize_0 = X60QconstRefTemp_0;
  if  (LENGC_OVF_) {
    goto XC2QXB4Qct_1;}
  ;
  XC2QXB4Qcz_3: ;
  if  ((!(((NI64)IL64(4611686018427387903)) < newLen_5))) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qct_1: ;
  {
    oomHandler_0_sysvq0asl(((NI64)IL64(9223372036854775807)));
    return;}
  XC2QXB4Qce_2: ;
  NI64 X60Qx_194;
  {
    seq_0_Iotb7mc_alg6wab0a sX60Qh_1219 = (*s_25);
    {
      if  ((!(sX60Qh_1219.data_0 == NIM_NIL))) {
        {
          NI64 X60QxX60Qh_1222 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_1219.data_0)));
          X60Qx_194 = X60QxX60Qh_1222;}}
      else {
        {
          X60Qx_194 = IL64(0);}}
      ;
      returnLabelX60Qh_1223: ;}}
  if  (X60Qx_194 < newSize_0) {
    {
      NB8 X60Qx_195 = resize_0_Itn1ieo1_ask5c81m5(s_25, ((NI64)(newLen_5 - (*s_25).len_0)));
      if  ((!X60Qx_195)) {
        {
          return;}}
      ;}}
  ;
  (*s_25).len_0 = newLen_5;}
void eQdestroy_1_I14zl9l1_bufycwoyy1(seq_0_Ivxj9fw_bufycwoyy1 s_35){
  if  ((!(s_35.data_0 == NIM_NIL))) {
    {
      NI64 i_14 = IL64(0);
      if  (i_14 < s_35.len_0) {
        while  (NIM_TRUE) {
          {
            {
              X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1* destX60Qh_1244 = s_35.data_0[i_14];
              {
                if  (destX60Qh_1244) {
                  NB8 X60QxX60Qh_1245 = arcDec_0_sysvq0asl((&(*destX60Qh_1244).r_00));
                  if  (X60QxX60Qh_1245) {
                    {
                      CpuArray_Obj_0_bufycwoyy1* destX60Qh_1247 = (&(*destX60Qh_1244).d_00);
                      {
                        {
                          seq_0_Iotb7mc_alg6wab0a sX60Qh_1249 = (*destX60Qh_1247).strides_0;
                          {
                            if  ((!(sX60Qh_1249.data_0 == NIM_NIL))) {
                              {
                                NI64 iX60Qh_1250 = IL64(0);
                                XC2QXB4QlxX60Qh_1251: ;
                                NB8 fencedX60Qh_1252;
                                {
                                  {
                                    fencedX60Qh_1252 = NIM_FALSE;
                                    returnLabelX60Qh_1255: ;}}
                                dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1249.data_0)));
                                seqFenceExit_0_sysvq0asl(fencedX60Qh_1252);}}
                            ;
                            returnLabelX60Qh_1253: ;}}
                        {
                          seq_0_Iotb7mc_alg6wab0a sX60Qh_1256 = (*destX60Qh_1247).shape_0;
                          {
                            if  ((!(sX60Qh_1256.data_0 == NIM_NIL))) {
                              {
                                NI64 iX60Qh_1257 = IL64(0);
                                XC2QXB4QlxX60Qh_1258: ;
                                NB8 fencedX60Qh_1259;
                                {
                                  {
                                    fencedX60Qh_1259 = NIM_FALSE;
                                    returnLabelX60Qh_1262: ;}}
                                dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1256.data_0)));
                                seqFenceExit_0_sysvq0asl(fencedX60Qh_1259);}}
                            ;
                            returnLabelX60Qh_1260: ;}}
                        {
                          X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* destX60Qh_1263 = (*destX60Qh_1247).buf_0;
                          {
                            if  (destX60Qh_1263) {
                              NB8 X60QxX60Qh_1264 = arcDec_0_sysvq0asl((&(*destX60Qh_1263).r_00));
                              if  (X60QxX60Qh_1264) {
                                eQdestroyQ_SX42ufferX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_1263).d_00));
                                deallocFixed_0_sysvq0asl(destX60Qh_1263);}
                              ;}
                            ;
                            returnLabelX60Qh_1265: ;}}
                        returnLabelX60Qh_1248: ;}}
                    deallocFixed_0_sysvq0asl(destX60Qh_1244);}
                  ;}
                ;
                returnLabelX60Qh_1246: ;}}
            i_14 = ((NI64)(i_14 + IL64(1)));}
          if (!(i_14 < s_35.len_0)) break;}}
      ;
      XC2QXB4Qlx_1: ;
      NB8 fenced_5;
      {
        {
          fenced_5 = NIM_FALSE;
          returnLabelX60Qh_1267: ;}}
      dealloc_1_sysvq0asl(((void*)((void*)s_35.data_0)));
      seqFenceExit_0_sysvq0asl(fenced_5);}}
  ;}
static inline void eQwasMoved_1_Iclgwvd1_bufycwoyy1(seq_0_Ivxj9fw_bufycwoyy1* s_36){
  (*s_36).len_0 = IL64(0);
  (*s_36).data_0 = NIM_NIL;}
void eQdestroyQ_SX42ufferX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1(Buffer_Obj_0_bufycwoyy1* dest_0){
  switch ((*dest_0).dtype_0){
    case IL64(0):
    {
      eQdestroy_0_Irbadsy1_ariqv3zzs((&(*dest_0).b_0));}
    break;
    case IL64(1):
    {
      eQdestroy_0_Ibppvre1_ariqv3zzs((&(*dest_0).i8_0));}
    break;
    case IL64(2):
    {
      eQdestroy_0_Iei1wcn1_ariqv3zzs((&(*dest_0).i16_0));}
    break;
    case IL64(3):
    {
      eQdestroy_0_Itxwvui_ariqv3zzs((&(*dest_0).i32_0));}
    break;
    case IL64(4):
    {
      eQdestroy_0_I0i3ndx_ariqv3zzs((&(*dest_0).i64_0));}
    break;
    case IL64(5):
    {
      eQdestroy_0_Izzd2d8_ariqv3zzs((&(*dest_0).u8_0));}
    break;
    case IL64(6):
    {
      eQdestroy_0_Iov3dgp_ariqv3zzs((&(*dest_0).u16_0));}
    break;
    case IL64(7):
    {
      eQdestroy_0_Izdq11f_ariqv3zzs((&(*dest_0).u32_0));}
    break;
    case IL64(8):
    {
      eQdestroy_0_I6htdg61_ariqv3zzs((&(*dest_0).u64_0));}
    break;
    case IL64(9):
    {
      eQdestroy_0_Iycrbmo1_ariqv3zzs((&(*dest_0).f32_0));}
    break;
    case IL64(10):
    {
      eQdestroy_0_I0h93hj1_ariqv3zzs((&(*dest_0).f64_0));}
    break;
    case IL64(11):
    case IL64(12):
    {
      }
    break;}}
void eQdestroyQ_SX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1(CpuArray_Obj_0_bufycwoyy1* dest_0){
  {
    seq_0_Iotb7mc_alg6wab0a sX60Qh_1337 = (*dest_0).strides_0;
    {
      if  ((!(sX60Qh_1337.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_1338 = IL64(0);
          XC2QXB4QlxX60Qh_1339: ;
          NB8 fencedX60Qh_1340;
          {
            {
              fencedX60Qh_1340 = NIM_FALSE;
              returnLabelX60Qh_1343: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1337.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_1340);}}
      ;
      returnLabelX60Qh_1341: ;}}
  {
    seq_0_Iotb7mc_alg6wab0a sX60Qh_1344 = (*dest_0).shape_0;
    {
      if  ((!(sX60Qh_1344.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_1345 = IL64(0);
          XC2QXB4QlxX60Qh_1346: ;
          NB8 fencedX60Qh_1347;
          {
            {
              fencedX60Qh_1347 = NIM_FALSE;
              returnLabelX60Qh_1350: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1344.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_1347);}}
      ;
      returnLabelX60Qh_1348: ;}}
  {
    X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* destX60Qh_1351 = (*dest_0).buf_0;
    {
      if  (destX60Qh_1351) {
        NB8 X60QxX60Qh_1352 = arcDec_0_sysvq0asl((&(*destX60Qh_1351).r_00));
        if  (X60QxX60Qh_1352) {
          eQdestroyQ_SX42ufferX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*destX60Qh_1351).d_00));
          deallocFixed_0_sysvq0asl(destX60Qh_1351);}
        ;}
      ;
      returnLabelX60Qh_1353: ;}}}
void eQdestroyQ_SX57alkX2e0X2ebufycwoyy1_0_bufycwoyy1(Walk_0_bufycwoyy1* dest_0){
  {
    seq_0_Iotb7mc_alg6wab0a sX60Qh_1516 = (*dest_0).index_0;
    {
      if  ((!(sX60Qh_1516.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_1517 = IL64(0);
          XC2QXB4QlxX60Qh_1518: ;
          NB8 fencedX60Qh_1519;
          {
            {
              fencedX60Qh_1519 = NIM_FALSE;
              returnLabelX60Qh_1522: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1516.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_1519);}}
      ;
      returnLabelX60Qh_1520: ;}}
  {
    seq_0_Iotb7mc_alg6wab0a sX60Qh_1523 = (*dest_0).sy_0;
    {
      if  ((!(sX60Qh_1523.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_1524 = IL64(0);
          XC2QXB4QlxX60Qh_1525: ;
          NB8 fencedX60Qh_1526;
          {
            {
              fencedX60Qh_1526 = NIM_FALSE;
              returnLabelX60Qh_1529: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1523.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_1526);}}
      ;
      returnLabelX60Qh_1527: ;}}
  {
    seq_0_Iotb7mc_alg6wab0a sX60Qh_1530 = (*dest_0).sx_0;
    {
      if  ((!(sX60Qh_1530.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_1531 = IL64(0);
          XC2QXB4QlxX60Qh_1532: ;
          NB8 fencedX60Qh_1533;
          {
            {
              fencedX60Qh_1533 = NIM_FALSE;
              returnLabelX60Qh_1536: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1530.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_1533);}}
      ;
      returnLabelX60Qh_1534: ;}}
  {
    seq_0_Iotb7mc_alg6wab0a sX60Qh_1537 = (*dest_0).outer_0;
    {
      if  ((!(sX60Qh_1537.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_1538 = IL64(0);
          XC2QXB4QlxX60Qh_1539: ;
          NB8 fencedX60Qh_1540;
          {
            {
              fencedX60Qh_1540 = NIM_FALSE;
              returnLabelX60Qh_1543: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1537.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_1540);}}
      ;
      returnLabelX60Qh_1541: ;}}}
Walk_0_bufycwoyy1 eQdupQ_SX57alkX2e0X2ebufycwoyy1_0_bufycwoyy1(Walk_0_bufycwoyy1* src_0){
  NB8 LENGC_OVF_ = NIM_FALSE;
  Walk_0_bufycwoyy1 dest_0;
  seq_0_Iotb7mc_alg6wab0a X60Qx_215;
  {
    seq_0_Iotb7mc_alg6wab0a aX60Qh_1552 = (*src_0).outer_0;
    {
      NI64 X60QxX60Qh_1554;
      {
        {
          X60QxX60Qh_1554 = aX60Qh_1552.len_0;
          returnLabelX60Qh_1560: ;}}
      {
        {
          if  (X60QxX60Qh_1554 == IL64(0)) {
            X60Qx_215 = (seq_0_Iotb7mc_alg6wab0a){
              .len_0 = X60QxX60Qh_1554, .data_0 = NIM_NIL}
            ;}
          else {
            NI64 memSizeX60Qh_1563;
            {
              {
                NI64 X60QconstRefTempX60Qh_1569;
                LENGC_OVF_ = __builtin_mul_overflow(X60QxX60Qh_1554, sizeof(NI64), &X60QconstRefTempX60Qh_1569);
                memSizeX60Qh_1563 = X60QconstRefTempX60Qh_1569;
                if  (LENGC_OVF_) {
                  goto XC2QXB4QctX60Qh_1571;}
                ;
                XC2QXB4QczX60Qh_1570: ;
                if  ((!(((NI64)IL64(4611686018427387903)) < X60QxX60Qh_1554))) {
                  goto XC2QXB4QceX60Qh_1572;}
                ;
                XC2QXB4QctX60Qh_1571: ;
                {
                  memSizeX60Qh_1563 = ((NI64)IL64(9223372036854775807));}
                XC2QXB4QceX60Qh_1572: ;
                returnLabelX60Qh_1573: ;}}
            void* X60QxX60Qh_1564 = alloc_1_sysvq0asl(memSizeX60Qh_1563);
            X60Qx_215 = (seq_0_Iotb7mc_alg6wab0a){
              .len_0 = X60QxX60Qh_1554, .data_0 = ((NI64*)X60QxX60Qh_1564)}
            ;
            if  ((!(X60Qx_215.data_0 == NIM_NIL))) {
              string_0_sysvq0asl X60QxX60Qh_1565 = (string_0_sysvq0asl){
                .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
              ;}
            else {
              X60Qx_215.len_0 = IL64(0);
              oomHandler_0_sysvq0asl(memSizeX60Qh_1563);}
            ;}
          ;
          returnLabelX60Qh_1566: ;}}
      NI64 iX60Qh_1555 = IL64(0);
      if  (iX60Qh_1555 < X60Qx_215.len_0) {
        while  (NIM_TRUE) {
          X60Qx_215.data_0[iX60Qh_1555] = aX60Qh_1552.data_0[iX60Qh_1555];
          iX60Qh_1555 = ((NI64)(iX60Qh_1555 + IL64(1)));
          if (!(iX60Qh_1555 < X60Qx_215.len_0)) break;}}
      ;
      XC2QXB4QlxX60Qh_1556: ;
      returnLabelX60Qh_1557: ;}}
  dest_0.outer_0 = X60Qx_215;
  seq_0_Iotb7mc_alg6wab0a X60Qx_216;
  {
    seq_0_Iotb7mc_alg6wab0a aX60Qh_1574 = (*src_0).sx_0;
    {
      NI64 X60QxX60Qh_1576;
      {
        {
          X60QxX60Qh_1576 = aX60Qh_1574.len_0;
          returnLabelX60Qh_1582: ;}}
      {
        {
          if  (X60QxX60Qh_1576 == IL64(0)) {
            X60Qx_216 = (seq_0_Iotb7mc_alg6wab0a){
              .len_0 = X60QxX60Qh_1576, .data_0 = NIM_NIL}
            ;}
          else {
            NI64 memSizeX60Qh_1585;
            {
              {
                NI64 X60QconstRefTempX60Qh_1591;
                LENGC_OVF_ = __builtin_mul_overflow(X60QxX60Qh_1576, sizeof(NI64), &X60QconstRefTempX60Qh_1591);
                memSizeX60Qh_1585 = X60QconstRefTempX60Qh_1591;
                if  (LENGC_OVF_) {
                  goto XC2QXB4QctX60Qh_1593;}
                ;
                XC2QXB4QczX60Qh_1592: ;
                if  ((!(((NI64)IL64(4611686018427387903)) < X60QxX60Qh_1576))) {
                  goto XC2QXB4QceX60Qh_1594;}
                ;
                XC2QXB4QctX60Qh_1593: ;
                {
                  memSizeX60Qh_1585 = ((NI64)IL64(9223372036854775807));}
                XC2QXB4QceX60Qh_1594: ;
                returnLabelX60Qh_1595: ;}}
            void* X60QxX60Qh_1586 = alloc_1_sysvq0asl(memSizeX60Qh_1585);
            X60Qx_216 = (seq_0_Iotb7mc_alg6wab0a){
              .len_0 = X60QxX60Qh_1576, .data_0 = ((NI64*)X60QxX60Qh_1586)}
            ;
            if  ((!(X60Qx_216.data_0 == NIM_NIL))) {
              string_0_sysvq0asl X60QxX60Qh_1587 = (string_0_sysvq0asl){
                .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
              ;}
            else {
              X60Qx_216.len_0 = IL64(0);
              oomHandler_0_sysvq0asl(memSizeX60Qh_1585);}
            ;}
          ;
          returnLabelX60Qh_1588: ;}}
      NI64 iX60Qh_1577 = IL64(0);
      if  (iX60Qh_1577 < X60Qx_216.len_0) {
        while  (NIM_TRUE) {
          X60Qx_216.data_0[iX60Qh_1577] = aX60Qh_1574.data_0[iX60Qh_1577];
          iX60Qh_1577 = ((NI64)(iX60Qh_1577 + IL64(1)));
          if (!(iX60Qh_1577 < X60Qx_216.len_0)) break;}}
      ;
      XC2QXB4QlxX60Qh_1578: ;
      returnLabelX60Qh_1579: ;}}
  dest_0.sx_0 = X60Qx_216;
  seq_0_Iotb7mc_alg6wab0a X60Qx_217;
  {
    seq_0_Iotb7mc_alg6wab0a aX60Qh_1596 = (*src_0).sy_0;
    {
      NI64 X60QxX60Qh_1598;
      {
        {
          X60QxX60Qh_1598 = aX60Qh_1596.len_0;
          returnLabelX60Qh_1604: ;}}
      {
        {
          if  (X60QxX60Qh_1598 == IL64(0)) {
            X60Qx_217 = (seq_0_Iotb7mc_alg6wab0a){
              .len_0 = X60QxX60Qh_1598, .data_0 = NIM_NIL}
            ;}
          else {
            NI64 memSizeX60Qh_1607;
            {
              {
                NI64 X60QconstRefTempX60Qh_1613;
                LENGC_OVF_ = __builtin_mul_overflow(X60QxX60Qh_1598, sizeof(NI64), &X60QconstRefTempX60Qh_1613);
                memSizeX60Qh_1607 = X60QconstRefTempX60Qh_1613;
                if  (LENGC_OVF_) {
                  goto XC2QXB4QctX60Qh_1615;}
                ;
                XC2QXB4QczX60Qh_1614: ;
                if  ((!(((NI64)IL64(4611686018427387903)) < X60QxX60Qh_1598))) {
                  goto XC2QXB4QceX60Qh_1616;}
                ;
                XC2QXB4QctX60Qh_1615: ;
                {
                  memSizeX60Qh_1607 = ((NI64)IL64(9223372036854775807));}
                XC2QXB4QceX60Qh_1616: ;
                returnLabelX60Qh_1617: ;}}
            void* X60QxX60Qh_1608 = alloc_1_sysvq0asl(memSizeX60Qh_1607);
            X60Qx_217 = (seq_0_Iotb7mc_alg6wab0a){
              .len_0 = X60QxX60Qh_1598, .data_0 = ((NI64*)X60QxX60Qh_1608)}
            ;
            if  ((!(X60Qx_217.data_0 == NIM_NIL))) {
              string_0_sysvq0asl X60QxX60Qh_1609 = (string_0_sysvq0asl){
                .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
              ;}
            else {
              X60Qx_217.len_0 = IL64(0);
              oomHandler_0_sysvq0asl(memSizeX60Qh_1607);}
            ;}
          ;
          returnLabelX60Qh_1610: ;}}
      NI64 iX60Qh_1599 = IL64(0);
      if  (iX60Qh_1599 < X60Qx_217.len_0) {
        while  (NIM_TRUE) {
          X60Qx_217.data_0[iX60Qh_1599] = aX60Qh_1596.data_0[iX60Qh_1599];
          iX60Qh_1599 = ((NI64)(iX60Qh_1599 + IL64(1)));
          if (!(iX60Qh_1599 < X60Qx_217.len_0)) break;}}
      ;
      XC2QXB4QlxX60Qh_1600: ;
      returnLabelX60Qh_1601: ;}}
  dest_0.sy_0 = X60Qx_217;
  seq_0_Iotb7mc_alg6wab0a X60Qx_218;
  {
    seq_0_Iotb7mc_alg6wab0a aX60Qh_1618 = (*src_0).index_0;
    {
      NI64 X60QxX60Qh_1620;
      {
        {
          X60QxX60Qh_1620 = aX60Qh_1618.len_0;
          returnLabelX60Qh_1626: ;}}
      {
        {
          if  (X60QxX60Qh_1620 == IL64(0)) {
            X60Qx_218 = (seq_0_Iotb7mc_alg6wab0a){
              .len_0 = X60QxX60Qh_1620, .data_0 = NIM_NIL}
            ;}
          else {
            NI64 memSizeX60Qh_1629;
            {
              {
                NI64 X60QconstRefTempX60Qh_1635;
                LENGC_OVF_ = __builtin_mul_overflow(X60QxX60Qh_1620, sizeof(NI64), &X60QconstRefTempX60Qh_1635);
                memSizeX60Qh_1629 = X60QconstRefTempX60Qh_1635;
                if  (LENGC_OVF_) {
                  goto XC2QXB4QctX60Qh_1637;}
                ;
                XC2QXB4QczX60Qh_1636: ;
                if  ((!(((NI64)IL64(4611686018427387903)) < X60QxX60Qh_1620))) {
                  goto XC2QXB4QceX60Qh_1638;}
                ;
                XC2QXB4QctX60Qh_1637: ;
                {
                  memSizeX60Qh_1629 = ((NI64)IL64(9223372036854775807));}
                XC2QXB4QceX60Qh_1638: ;
                returnLabelX60Qh_1639: ;}}
            void* X60QxX60Qh_1630 = alloc_1_sysvq0asl(memSizeX60Qh_1629);
            X60Qx_218 = (seq_0_Iotb7mc_alg6wab0a){
              .len_0 = X60QxX60Qh_1620, .data_0 = ((NI64*)X60QxX60Qh_1630)}
            ;
            if  ((!(X60Qx_218.data_0 == NIM_NIL))) {
              string_0_sysvq0asl X60QxX60Qh_1631 = (string_0_sysvq0asl){
                .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
              ;}
            else {
              X60Qx_218.len_0 = IL64(0);
              oomHandler_0_sysvq0asl(memSizeX60Qh_1629);}
            ;}
          ;
          returnLabelX60Qh_1632: ;}}
      NI64 iX60Qh_1621 = IL64(0);
      if  (iX60Qh_1621 < X60Qx_218.len_0) {
        while  (NIM_TRUE) {
          X60Qx_218.data_0[iX60Qh_1621] = aX60Qh_1618.data_0[iX60Qh_1621];
          iX60Qh_1621 = ((NI64)(iX60Qh_1621 + IL64(1)));
          if (!(iX60Qh_1621 < X60Qx_218.len_0)) break;}}
      ;
      XC2QXB4QlxX60Qh_1622: ;
      returnLabelX60Qh_1623: ;}}
  dest_0.index_0 = X60Qx_218;
  dest_0.i_0 = (*src_0).i_0;
  dest_0.j_0 = (*src_0).j_0;
  dest_0.n_0 = (*src_0).n_0;
  dest_0.si_0 = (*src_0).si_0;
  dest_0.sj_0 = (*src_0).sj_0;
  dest_0.runs_0 = (*src_0).runs_0;
  dest_0.started_0 = (*src_0).started_0;
  return dest_0;}
void eQdestroyQ_ArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1(X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* dest_0){
  if  (dest_0) {
    NB8 X60Qx_219 = arcDec_0_sysvq0asl((&(*dest_0).r_00));
    if  (X60Qx_219) {
      eQdestroyQ_SX42ufferX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1((&(*dest_0).d_00));
      deallocFixed_0_sysvq0asl(dest_0);}
    ;}
  ;}
X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* eQdupQ_ArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1(X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* src_0){
  X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* dest_0;
  if  (src_0) {
    arcInc_0_sysvq0asl((&(*src_0).r_00));}
  ;
  dest_0 = src_0;
  return dest_0;}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49d2xy7l_0_bufycwoyy1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49d2xy7l_bufycwoyy1* dest_0){
  {
    Numbers_0_Id2xy7l_ariqv3zzs* xX60Qh_1760 = (&(*dest_0).fld_1);
    {
      if  ((*xX60Qh_1760).lent_0) {
        {
          (*xX60Qh_1760).release_0((*xX60Qh_1760).owner_0);}}
      else {
        {
          if  (IL64(0) < (*xX60Qh_1760).count_0) {
            {
              dealloc_1_sysvq0asl(((void*)(*xX60Qh_1760).first_0));}}
          ;}}
      ;
      returnLabelX60Qh_1761: ;}}}
void eQdestroyQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX497tianu1_0_bufycwoyy1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX497tianu1_bufycwoyy1* dest_0){
  {
    Numbers_0_I7tianu1_ariqv3zzs* xX60Qh_1762 = (&(*dest_0).fld_1);
    {
      if  ((*xX60Qh_1762).lent_0) {
        {
          (*xX60Qh_1762).release_0((*xX60Qh_1762).owner_0);}}
      else {
        {
          if  (IL64(0) < (*xX60Qh_1762).count_0) {
            {
              dealloc_1_sysvq0asl(((void*)(*xX60Qh_1762).first_0));}}
          ;}}
      ;
      returnLabelX60Qh_1763: ;}}}
void eQwasmovedQ_ArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_0_bufycwoyy1(X60Qt_0_IArefSX43puX41rrayX2eX4fbjX2e0X2ebufycwoyy1_bufycwoyy1** dest_0){
  (*dest_0) = NIM_NIL;}
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX497ro4cf1_0_bufycwoyy1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX497ro4cf1_bufycwoyy1* dest_0){
  {
    Numbers_0_I7ro4cf1_ariqv3zzs* xX60Qh_1764 = (&(*dest_0).fld_1);
    {
      (*xX60Qh_1764).count_0 = IL64(0);
      (*xX60Qh_1764).lent_0 = NIM_FALSE;
      returnLabelX60Qh_1765: ;}}}
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX493p523h_0_bufycwoyy1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX493p523h_bufycwoyy1* dest_0){
  {
    Numbers_0_I3p523h_ariqv3zzs* xX60Qh_1766 = (&(*dest_0).fld_1);
    {
      (*xX60Qh_1766).count_0 = IL64(0);
      (*xX60Qh_1766).lent_0 = NIM_FALSE;
      returnLabelX60Qh_1767: ;}}}
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49wwxxzg1_0_bufycwoyy1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49wwxxzg1_bufycwoyy1* dest_0){
  {
    Numbers_0_Iwwxxzg1_ariqv3zzs* xX60Qh_1768 = (&(*dest_0).fld_1);
    {
      (*xX60Qh_1768).count_0 = IL64(0);
      (*xX60Qh_1768).lent_0 = NIM_FALSE;
      returnLabelX60Qh_1769: ;}}}
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49alug1c1_0_bufycwoyy1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49alug1c1_bufycwoyy1* dest_0){
  {
    Numbers_0_Ialug1c1_ariqv3zzs* xX60Qh_1770 = (&(*dest_0).fld_1);
    {
      (*xX60Qh_1770).count_0 = IL64(0);
      (*xX60Qh_1770).lent_0 = NIM_FALSE;
      returnLabelX60Qh_1771: ;}}}
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49upjo531_0_bufycwoyy1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49upjo531_bufycwoyy1* dest_0){
  {
    Numbers_0_Iupjo531_ariqv3zzs* xX60Qh_1772 = (&(*dest_0).fld_1);
    {
      (*xX60Qh_1772).count_0 = IL64(0);
      (*xX60Qh_1772).lent_0 = NIM_FALSE;
      returnLabelX60Qh_1773: ;}}}
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49l34eg8_0_bufycwoyy1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49l34eg8_bufycwoyy1* dest_0){
  {
    Numbers_0_Il34eg8_ariqv3zzs* xX60Qh_1774 = (&(*dest_0).fld_1);
    {
      (*xX60Qh_1774).count_0 = IL64(0);
      (*xX60Qh_1774).lent_0 = NIM_FALSE;
      returnLabelX60Qh_1775: ;}}}
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49pwo682_0_bufycwoyy1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49pwo682_bufycwoyy1* dest_0){
  {
    Numbers_0_Ipwo682_ariqv3zzs* xX60Qh_1776 = (&(*dest_0).fld_1);
    {
      (*xX60Qh_1776).count_0 = IL64(0);
      (*xX60Qh_1776).lent_0 = NIM_FALSE;
      returnLabelX60Qh_1777: ;}}}
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49yonsx01_0_bufycwoyy1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49yonsx01_bufycwoyy1* dest_0){
  {
    Numbers_0_Iyonsx01_ariqv3zzs* xX60Qh_1778 = (&(*dest_0).fld_1);
    {
      (*xX60Qh_1778).count_0 = IL64(0);
      (*xX60Qh_1778).lent_0 = NIM_FALSE;
      returnLabelX60Qh_1779: ;}}}
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49kiqn6s1_0_bufycwoyy1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49kiqn6s1_bufycwoyy1* dest_0){
  {
    Numbers_0_Ikiqn6s1_ariqv3zzs* xX60Qh_1780 = (&(*dest_0).fld_1);
    {
      (*xX60Qh_1780).count_0 = IL64(0);
      (*xX60Qh_1780).lent_0 = NIM_FALSE;
      returnLabelX60Qh_1781: ;}}}
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49d2xy7l_0_bufycwoyy1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX49d2xy7l_bufycwoyy1* dest_0){
  {
    Numbers_0_Id2xy7l_ariqv3zzs* xX60Qh_1782 = (&(*dest_0).fld_1);
    {
      (*xX60Qh_1782).count_0 = IL64(0);
      (*xX60Qh_1782).lent_0 = NIM_FALSE;
      returnLabelX60Qh_1783: ;}}}
void eQwasmovedQ_AtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX497tianu1_0_bufycwoyy1(X60Qt_0_IAtupleSX45rrorX43odeX2e0X2esysvq0aslSX4eumbersX2e0X2eX497tianu1_bufycwoyy1* dest_0){
  {
    Numbers_0_I7tianu1_ariqv3zzs* xX60Qh_1784 = (&(*dest_0).fld_1);
    {
      (*xX60Qh_1784).count_0 = IL64(0);
      (*xX60Qh_1784).lent_0 = NIM_FALSE;
      returnLabelX60Qh_1785: ;}}}
static inline NB8 arcDec_0_sysvq0asl(NI64* memLoc_1){
  NB8 result_232;
  NI64 X60Qx_238 = __atomic_load_n((&(*memLoc_1)), __ATOMIC_ACQUIRE);
  if  (X60Qx_238 == IL64(0)) {
    {
      result_232 = NIM_TRUE;}}
  else {
    {
      NI64 X60Qx_239 = __atomic_sub_fetch((&(*memLoc_1)), IL64(1), __ATOMIC_SEQ_CST);
      result_232 = (X60Qx_239 < IL64(0));}}
  ;
  return result_232;}
static inline void eQwasMoved_0_Imp9n2e_ariqv3zzs(Numbers_0_I7tianu1_ariqv3zzs* x_218){
  (*x_218).count_0 = IL64(0);
  (*x_218).lent_0 = NIM_FALSE;}
static inline void eQwasMoved_0_Ijznx5n1_ariqv3zzs(Numbers_0_Id2xy7l_ariqv3zzs* x_215){
  (*x_215).count_0 = IL64(0);
  (*x_215).lent_0 = NIM_FALSE;}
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
static inline void seqFenceExit_0_sysvq0asl(NB8 fenced_0){
  }
static inline NB8 seqFenceEnter_0_I2hxadg_alg6wab0a(void){
  NB8 result_11;
  result_11 = NIM_FALSE;
  return result_11;}
static inline void eQwasMoved_1_Ia0kll01_alg6wab0a(seq_0_Iotb7mc_alg6wab0a* s_8){
  (*s_8).len_0 = IL64(0);
  (*s_8).data_0 = NIM_NIL;}
static inline NI64 len_3_I12oavy1_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_15){
  NI64 result_13;
  result_13 = s_15.len_0;
  return result_13;}
static inline void arcInc_0_sysvq0asl(NI64* memLoc_0){
  NI64 X60Qx_237 = __atomic_add_fetch((&(*memLoc_0)), IL64(1), __ATOMIC_SEQ_CST);}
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
