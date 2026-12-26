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
typedef struct LongString_0_sysvq0asl LongString_0_sysvq0asl;
typedef N_CDECL_PTR(void,  X60Qt_0_IApointerZSEAcdeclZAfalseZAR18_ariqv3zzs)(void*);
typedef struct Numbers_0_I7ro4cf1_ariqv3zzs{
  NB8* first_0;
  NI64 count_0;
  NB8 lent_0;
  X60Qt_0_IApointerZSEAcdeclZAfalseZAR18_ariqv3zzs release_0;
  void* owner_0;}
Numbers_0_I7ro4cf1_ariqv3zzs;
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
typedef struct seq_0_Iotb7mc_alg6wab0a{
  NI64 len_0;
  NI64* data_0;}
seq_0_Iotb7mc_alg6wab0a;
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
typedef struct Complex_0_Ilfacl51_ask5c81m5{
  NF64 re_0;
  NF64 im_0;}
Complex_0_Ilfacl51_ask5c81m5;
typedef struct X60Qt_0_IAtupleAfS64ZAiS64_fre3u7p9p1{
  NF64 fld_0;
  NI64 fld_1;}
X60Qt_0_IAtupleAfS64ZAiS64_fre3u7p9p1;
typedef struct string_0_sysvq0asl{
  NU64 bytes_0;
  LongString_0_sysvq0asl* more_0;}
string_0_sysvq0asl;
typedef struct LongString_0_sysvq0asl{
  NI64 fullLen_0;
  NI64 rc_0;
  NI64 capImpl_0;
  NC8 data_0[];}
LongString_0_sysvq0asl;
extern ErrorCode_0_sysvq0asl checkWalk_0_bufycwoyy1(Walk_0_bufycwoyy1* w_3, NI64 xlen_0, NI64 ylen_0, NI64 zlen_0);
extern NB8 nextRun_0_bufycwoyy1(Walk_0_bufycwoyy1* w_0);
static inline NB8 askFloat_0_kerwu16of(UnaryOp_0_opsouyxpu op_2, NF64 a_7);
static inline NF64 unaryFloat_0_kerwu16of(UnaryOp_0_opsouyxpu op_1, NF64 a_6);
static inline NF32 single_1_sincritmb(NF64 x_1);
static inline NI8 minus_0_wraio4z7v1(NI8 a_1, NI8 b_1);
static inline NI64 unarySigned_0_kerwu16of(UnaryOp_0_opsouyxpu op_4, NI64 a_10, NI64 bits_4);
static inline NI16 minus_1_wraio4z7v1(NI16 a_4, NI16 b_4);
static inline NI32 minus_2_wraio4z7v1(NI32 a_7, NI32 b_7);
static inline NI64 minus_3_wraio4z7v1(NI64 a_10, NI64 b_10);
static inline NU8 minus_4_wraio4z7v1(NU8 a_13, NU8 b_13);
static inline NU64 unaryUnsigned_0_kerwu16of(UnaryOp_0_opsouyxpu op_6, NU64 a_13, NI64 bits_8);
static inline NU16 minus_5_wraio4z7v1(NU16 a_16, NU16 b_16);
static inline NU32 minus_6_wraio4z7v1(NU32 a_19, NU32 b_19);
static inline NU64 minus_7_wraio4z7v1(NU64 a_22, NU64 b_22);
static inline NU8* asBytes_0_rowol6ywc1(NB8* r_0);
static inline Complex_0_Ilfacl51_ask5c81m5 number_0_coml2yl7h1(NF64 re_0, NF64 im_0);
static inline NB8 askComplex_0_coml2yl7h1(UnaryOp_0_opsouyxpu op_2, Complex_0_Ilfacl51_ask5c81m5 z_18);
static inline NF64 modulus_0_coml2yl7h1(NF64 re_1, NF64 im_1, NB8 narrow_11);
extern Complex_0_Ilfacl51_ask5c81m5 unaryComplex_0_coml2yl7h1(UnaryOp_0_opsouyxpu op_0, Complex_0_Ilfacl51_ask5c81m5 z_17, NB8 narrow_13);
static inline NF64 abs_1_sysvq0asl(NF64 x_378);
static inline NB8 hasMinus_0_matw3z3tk1(NF64 x_1);
static inline NF64 floor_1_rou5f6hwp(NF64 x_15);
static inline NF64 ceil_1_rou5f6hwp(NF64 x_17);
static inline NF64 trunc_1_rou5f6hwp(NF64 x_19);
extern NF64 exp_1_exphgqim9(NF64 x_1);
extern NF64 ln_1_exphgqim9(NF64 x_3);
extern NF64 sin_1_trie5hbg31(NF64 x_18);
extern NF64 cos_1_trie5hbg31(NF64 x_20);
static inline NF64 roundHalfEven_0_kerwu16of(NF64 a_5);
extern NF64 tan_1_trie5hbg31(NF64 x_24);
extern NF64 arcsin_1_trie5hbg31(NF64 x_26);
extern NF64 arccos_1_trie5hbg31(NF64 x_28);
extern NF64 arctan_1_trie5hbg31(NF64 x_30);
extern NF64 sinh_1_hypdm0qpw1(NF64 x_5);
extern NF64 cosh_1_hypdm0qpw1(NF64 x_7);
extern NF64 tanh_1_hypdm0qpw1(NF64 x_9);
extern NF64 arcsinh_1_hypdm0qpw1(NF64 x_11);
extern NF64 arccosh_1_hypdm0qpw1(NF64 x_13);
extern NF64 arctanh_1_hypdm0qpw1(NF64 x_15);
extern NF64 expm1_0_hypdm0qpw1(NF64 x_0);
extern NF64 log1p_1_exphgqim9(NF64 x_9);
extern NF64 log2_1_exphgqim9(NF64 x_5);
extern NF64 log10_1_exphgqim9(NF64 x_7);
static inline NI8 minusQpercentQ_0_sysvq0asl(NI8 x_138, NI8 y_95);
static inline NI64 minusQpercentQ_3_sysvq0asl(NI64 x_141, NI64 y_98);
static inline NI64 plusQpercentQ_3_sysvq0asl(NI64 x_137, NI64 y_94);
static inline NI64 nimCheckDiv(NI64 d_0);
static inline NI16 minusQpercentQ_1_sysvq0asl(NI16 x_139, NI16 y_96);
static inline NI32 minusQpercentQ_2_sysvq0asl(NI32 x_140, NI32 y_97);
static inline NB8 isNan_0_coml2yl7h1(NF64 x_1);
static inline NB8 isFinite_0_coml2yl7h1(NF64 x_2);
extern NF64 hypot_1_powl74wog(NF64 x_13, NF64 y_3);
static inline NF64 toSingle_0_sincritmb(NF64 x_0);
extern NF64 copySign_1_rou5f6hwp(NF64 x_7, NF64 y_1);
static inline void copyMem_0_sysvq0asl(void* dest_8, void* src_5, NI64 size_6);
static inline NF64 withSignOf_0_matw3z3tk1(NF64 x_2, NF64 y_1);
extern N_NOINLINE void __attribute__((noreturn)) panic_0_sysvq0asl(string_0_sysvq0asl s_81);
extern LongString_0_sysvq0asl const strlit_0_I6183454302388661071_sysvq0asl;
ErrorCode_0_sysvq0asl floatQQuestion_0_funwde0u4(UnaryOp_0_opsouyxpu op_0, Walk_0_bufycwoyy1* w_0, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* x_0, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* o_0){
  NB8* answers_0;
  {
    {
      answers_0 = (*(&(*o_0).d_00.b_0)).first_0;
      returnLabelX60Qh_3: ;}}
  NI64 n_0;
  {
    {
      n_0 = (*(&(*o_0).d_00.b_0)).count_0;
      returnLabelX60Qh_6: ;}}
  switch ((*x_0).d_00.dtype_0){
    case IL64(9):
    {
      {
        NF32* xs_0;
        {
          {
            xs_0 = (*(&(*x_0).d_00.f32_0)).first_0;
            returnLabelX60Qh_9: ;}}
        NF32* ys_0;
        {
          {
            ys_0 = (*(&(*x_0).d_00.f32_0)).first_0;
            returnLabelX60Qh_12: ;}}
        NF32* orow_0;
        {
          {
            orow_0 = (*(&(*x_0).d_00.f32_0)).first_0;
            returnLabelX60Qh_15: ;}}
        NI64 xlen_0;
        {
          {
            xlen_0 = (*(&(*x_0).d_00.f32_0)).count_0;
            returnLabelX60Qh_18: ;}}
        NI64 ylen_0;
        {
          {
            ylen_0 = (*(&(*x_0).d_00.f32_0)).count_0;
            returnLabelX60Qh_21: ;}}
        NI64 olen_0;
        {
          {
            olen_0 = (*(&(*x_0).d_00.f32_0)).count_0;
            returnLabelX60Qh_24: ;}}
        if  (op_0 == IL64(12)) {
          {
            ErrorCode_0_sysvq0asl X60QcanRaise_0 = checkWalk_0_bufycwoyy1((&(*w_0)), xlen_0, ylen_0, n_0);
            if  (X60QcanRaise_0) {
              return X60QcanRaise_0;}
            ;
            if  ((!((*w_0).si_0 == IL64(1)))) {
              goto XC2QXB4Qcl_3;}
            ;
            XC2QXB4Qcz_4: ;
            if  ((!((*w_0).sj_0 == IL64(1)))) {
              goto XC2QXB4Qcl_3;}
            ;
            XC2QXB4Qct_1: ;
            {
              {
                NI64 k_0 = IL64(0);
                NB8 X60Qx_0 = nextRun_0_bufycwoyy1(w_0);
                if  (X60Qx_0) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_0 = (*w_0).i_0;
                      NI64 j_0 = (*w_0).j_0;
                      NI64 si_0 = IL64(1);
                      NI64 sj_0 = IL64(1);
                      NI64 last_0 = ((NI64)(k_0 + (*w_0).n_0));
                      if  (k_0 < last_0) {
                        while  (NIM_TRUE) {
                          {
                            answers_0[k_0] = (!(xs_0[i_0] == xs_0[i_0]));
                            i_0 = ((NI64)(i_0 + si_0));
                            j_0 = ((NI64)(j_0 + sj_0));
                            k_0 = ((NI64)(k_0 + IL64(1)));}
                          if (!(k_0 < last_0)) break;}}
                      ;
                      XC2QXB4Qlx_8: ;}
                    X60Qx_0 = nextRun_0_bufycwoyy1(w_0);
                    if (!(X60Qx_0)) break;}}
                ;
                XC2QXB4Qlx_6: ;}}
            goto XC2QXB4Qce_2;
            XC2QXB4Qcl_3: ;
            {
              if  ((!((*w_0).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_12;}
              ;
              XC2QXB4Qcz_13: ;
              if  ((!((*w_0).sj_0 == IL64(0)))) {
                goto XC2QXB4Qcl_12;}
              ;
              XC2QXB4Qct_10: ;
              {
                {
                  NI64 k_1 = IL64(0);
                  NB8 X60Qx_1 = nextRun_0_bufycwoyy1(w_0);
                  if  (X60Qx_1) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_1 = (*w_0).i_0;
                        NI64 j_1 = (*w_0).j_0;
                        NI64 si_1 = IL64(1);
                        NI64 sj_1 = IL64(0);
                        NI64 last_1 = ((NI64)(k_1 + (*w_0).n_0));
                        if  (k_1 < last_1) {
                          while  (NIM_TRUE) {
                            {
                              answers_0[k_1] = (!(xs_0[i_1] == xs_0[i_1]));
                              i_1 = ((NI64)(i_1 + si_1));
                              j_1 = ((NI64)(j_1 + sj_1));
                              k_1 = ((NI64)(k_1 + IL64(1)));}
                            if (!(k_1 < last_1)) break;}}
                        ;
                        XC2QXB4Qlx_17: ;}
                      X60Qx_1 = nextRun_0_bufycwoyy1(w_0);
                      if (!(X60Qx_1)) break;}}
                  ;
                  XC2QXB4Qlx_15: ;}}
              goto XC2QXB4Qce_11;
              XC2QXB4Qcl_12: ;
              {
                if  ((!((*w_0).si_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_21;}
                ;
                XC2QXB4Qcz_22: ;
                if  ((!((*w_0).sj_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_21;}
                ;
                XC2QXB4Qct_19: ;
                {
                  {
                    NI64 k_2 = IL64(0);
                    NB8 X60Qx_2 = nextRun_0_bufycwoyy1(w_0);
                    if  (X60Qx_2) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_2 = (*w_0).i_0;
                          NI64 j_2 = (*w_0).j_0;
                          NI64 si_2 = IL64(0);
                          NI64 sj_2 = IL64(1);
                          NI64 last_2 = ((NI64)(k_2 + (*w_0).n_0));
                          if  (k_2 < last_2) {
                            while  (NIM_TRUE) {
                              {
                                answers_0[k_2] = (!(xs_0[i_2] == xs_0[i_2]));
                                i_2 = ((NI64)(i_2 + si_2));
                                j_2 = ((NI64)(j_2 + sj_2));
                                k_2 = ((NI64)(k_2 + IL64(1)));}
                              if (!(k_2 < last_2)) break;}}
                          ;
                          XC2QXB4Qlx_26: ;}
                        X60Qx_2 = nextRun_0_bufycwoyy1(w_0);
                        if (!(X60Qx_2)) break;}}
                    ;
                    XC2QXB4Qlx_24: ;}}
                goto XC2QXB4Qce_20;
                XC2QXB4Qcl_21: ;
                {
                  {
                    NI64 k_3 = IL64(0);
                    NB8 X60Qx_3 = nextRun_0_bufycwoyy1(w_0);
                    if  (X60Qx_3) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_3 = (*w_0).i_0;
                          NI64 j_3 = (*w_0).j_0;
                          NI64 si_3 = (*w_0).si_0;
                          NI64 sj_3 = (*w_0).sj_0;
                          NI64 last_3 = ((NI64)(k_3 + (*w_0).n_0));
                          if  (k_3 < last_3) {
                            while  (NIM_TRUE) {
                              {
                                answers_0[k_3] = (!(xs_0[i_3] == xs_0[i_3]));
                                i_3 = ((NI64)(i_3 + si_3));
                                j_3 = ((NI64)(j_3 + sj_3));
                                k_3 = ((NI64)(k_3 + IL64(1)));}
                              if (!(k_3 < last_3)) break;}}
                          ;
                          XC2QXB4Qlx_31: ;}
                        X60Qx_3 = nextRun_0_bufycwoyy1(w_0);
                        if (!(X60Qx_3)) break;}}
                    ;
                    XC2QXB4Qlx_29: ;}}
                XC2QXB4Qce_20: ;}
              XC2QXB4Qce_11: ;}
            XC2QXB4Qce_2: ;}}
        else {
          {
            if  (op_0 == IL64(14)) {
              {
                ErrorCode_0_sysvq0asl X60QcanRaise_1 = checkWalk_0_bufycwoyy1((&(*w_0)), xlen_0, ylen_0, n_0);
                if  (X60QcanRaise_1) {
                  return X60QcanRaise_1;}
                ;
                if  ((!((*w_0).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_35;}
                ;
                XC2QXB4Qcz_36: ;
                if  ((!((*w_0).sj_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_35;}
                ;
                XC2QXB4Qct_33: ;
                {
                  {
                    NI64 k_4 = IL64(0);
                    NB8 X60Qx_4 = nextRun_0_bufycwoyy1(w_0);
                    if  (X60Qx_4) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_4 = (*w_0).i_0;
                          NI64 j_4 = (*w_0).j_0;
                          NI64 si_4 = IL64(1);
                          NI64 sj_4 = IL64(1);
                          NI64 last_4 = ((NI64)(k_4 + (*w_0).n_0));
                          if  (k_4 < last_4) {
                            while  (NIM_TRUE) {
                              {
                                NB8 X60Qx_5 = askFloat_0_kerwu16of(IL64(14), ((NF64)xs_0[i_4]));
                                answers_0[k_4] = X60Qx_5;
                                i_4 = ((NI64)(i_4 + si_4));
                                j_4 = ((NI64)(j_4 + sj_4));
                                k_4 = ((NI64)(k_4 + IL64(1)));}
                              if (!(k_4 < last_4)) break;}}
                          ;
                          XC2QXB4Qlx_40: ;}
                        X60Qx_4 = nextRun_0_bufycwoyy1(w_0);
                        if (!(X60Qx_4)) break;}}
                    ;
                    XC2QXB4Qlx_38: ;}}
                goto XC2QXB4Qce_34;
                XC2QXB4Qcl_35: ;
                {
                  if  ((!((*w_0).si_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_44;}
                  ;
                  XC2QXB4Qcz_45: ;
                  if  ((!((*w_0).sj_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_44;}
                  ;
                  XC2QXB4Qct_42: ;
                  {
                    {
                      NI64 k_5 = IL64(0);
                      NB8 X60Qx_6 = nextRun_0_bufycwoyy1(w_0);
                      if  (X60Qx_6) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_5 = (*w_0).i_0;
                            NI64 j_5 = (*w_0).j_0;
                            NI64 si_5 = IL64(1);
                            NI64 sj_5 = IL64(0);
                            NI64 last_5 = ((NI64)(k_5 + (*w_0).n_0));
                            if  (k_5 < last_5) {
                              while  (NIM_TRUE) {
                                {
                                  NB8 X60Qx_7 = askFloat_0_kerwu16of(IL64(14), ((NF64)xs_0[i_5]));
                                  answers_0[k_5] = X60Qx_7;
                                  i_5 = ((NI64)(i_5 + si_5));
                                  j_5 = ((NI64)(j_5 + sj_5));
                                  k_5 = ((NI64)(k_5 + IL64(1)));}
                                if (!(k_5 < last_5)) break;}}
                            ;
                            XC2QXB4Qlx_49: ;}
                          X60Qx_6 = nextRun_0_bufycwoyy1(w_0);
                          if (!(X60Qx_6)) break;}}
                      ;
                      XC2QXB4Qlx_47: ;}}
                  goto XC2QXB4Qce_43;
                  XC2QXB4Qcl_44: ;
                  {
                    if  ((!((*w_0).si_0 == IL64(0)))) {
                      goto XC2QXB4Qcl_53;}
                    ;
                    XC2QXB4Qcz_54: ;
                    if  ((!((*w_0).sj_0 == IL64(1)))) {
                      goto XC2QXB4Qcl_53;}
                    ;
                    XC2QXB4Qct_51: ;
                    {
                      {
                        NI64 k_6 = IL64(0);
                        NB8 X60Qx_8 = nextRun_0_bufycwoyy1(w_0);
                        if  (X60Qx_8) {
                          while  (NIM_TRUE) {
                            {
                              NI64 i_6 = (*w_0).i_0;
                              NI64 j_6 = (*w_0).j_0;
                              NI64 si_6 = IL64(0);
                              NI64 sj_6 = IL64(1);
                              NI64 last_6 = ((NI64)(k_6 + (*w_0).n_0));
                              if  (k_6 < last_6) {
                                while  (NIM_TRUE) {
                                  {
                                    NB8 X60Qx_9 = askFloat_0_kerwu16of(IL64(14), ((NF64)xs_0[i_6]));
                                    answers_0[k_6] = X60Qx_9;
                                    i_6 = ((NI64)(i_6 + si_6));
                                    j_6 = ((NI64)(j_6 + sj_6));
                                    k_6 = ((NI64)(k_6 + IL64(1)));}
                                  if (!(k_6 < last_6)) break;}}
                              ;
                              XC2QXB4Qlx_58: ;}
                            X60Qx_8 = nextRun_0_bufycwoyy1(w_0);
                            if (!(X60Qx_8)) break;}}
                        ;
                        XC2QXB4Qlx_56: ;}}
                    goto XC2QXB4Qce_52;
                    XC2QXB4Qcl_53: ;
                    {
                      {
                        NI64 k_7 = IL64(0);
                        NB8 X60Qx_10 = nextRun_0_bufycwoyy1(w_0);
                        if  (X60Qx_10) {
                          while  (NIM_TRUE) {
                            {
                              NI64 i_7 = (*w_0).i_0;
                              NI64 j_7 = (*w_0).j_0;
                              NI64 si_7 = (*w_0).si_0;
                              NI64 sj_7 = (*w_0).sj_0;
                              NI64 last_7 = ((NI64)(k_7 + (*w_0).n_0));
                              if  (k_7 < last_7) {
                                while  (NIM_TRUE) {
                                  {
                                    NB8 X60Qx_11 = askFloat_0_kerwu16of(IL64(14), ((NF64)xs_0[i_7]));
                                    answers_0[k_7] = X60Qx_11;
                                    i_7 = ((NI64)(i_7 + si_7));
                                    j_7 = ((NI64)(j_7 + sj_7));
                                    k_7 = ((NI64)(k_7 + IL64(1)));}
                                  if (!(k_7 < last_7)) break;}}
                              ;
                              XC2QXB4Qlx_63: ;}
                            X60Qx_10 = nextRun_0_bufycwoyy1(w_0);
                            if (!(X60Qx_10)) break;}}
                        ;
                        XC2QXB4Qlx_61: ;}}
                    XC2QXB4Qce_52: ;}
                  XC2QXB4Qce_43: ;}
                XC2QXB4Qce_34: ;}}
            else {
              {
                if  (op_0 == IL64(15)) {
                  {
                    ErrorCode_0_sysvq0asl X60QcanRaise_2 = checkWalk_0_bufycwoyy1((&(*w_0)), xlen_0, ylen_0, n_0);
                    if  (X60QcanRaise_2) {
                      return X60QcanRaise_2;}
                    ;
                    if  ((!((*w_0).si_0 == IL64(1)))) {
                      goto XC2QXB4Qcl_67;}
                    ;
                    XC2QXB4Qcz_68: ;
                    if  ((!((*w_0).sj_0 == IL64(1)))) {
                      goto XC2QXB4Qcl_67;}
                    ;
                    XC2QXB4Qct_65: ;
                    {
                      {
                        NI64 k_8 = IL64(0);
                        NB8 X60Qx_12 = nextRun_0_bufycwoyy1(w_0);
                        if  (X60Qx_12) {
                          while  (NIM_TRUE) {
                            {
                              NI64 i_8 = (*w_0).i_0;
                              NI64 j_8 = (*w_0).j_0;
                              NI64 si_8 = IL64(1);
                              NI64 sj_8 = IL64(1);
                              NI64 last_8 = ((NI64)(k_8 + (*w_0).n_0));
                              if  (k_8 < last_8) {
                                while  (NIM_TRUE) {
                                  {
                                    NB8 X60Qx_13 = askFloat_0_kerwu16of(IL64(15), ((NF64)xs_0[i_8]));
                                    answers_0[k_8] = X60Qx_13;
                                    i_8 = ((NI64)(i_8 + si_8));
                                    j_8 = ((NI64)(j_8 + sj_8));
                                    k_8 = ((NI64)(k_8 + IL64(1)));}
                                  if (!(k_8 < last_8)) break;}}
                              ;
                              XC2QXB4Qlx_72: ;}
                            X60Qx_12 = nextRun_0_bufycwoyy1(w_0);
                            if (!(X60Qx_12)) break;}}
                        ;
                        XC2QXB4Qlx_70: ;}}
                    goto XC2QXB4Qce_66;
                    XC2QXB4Qcl_67: ;
                    {
                      if  ((!((*w_0).si_0 == IL64(1)))) {
                        goto XC2QXB4Qcl_76;}
                      ;
                      XC2QXB4Qcz_77: ;
                      if  ((!((*w_0).sj_0 == IL64(0)))) {
                        goto XC2QXB4Qcl_76;}
                      ;
                      XC2QXB4Qct_74: ;
                      {
                        {
                          NI64 k_9 = IL64(0);
                          NB8 X60Qx_14 = nextRun_0_bufycwoyy1(w_0);
                          if  (X60Qx_14) {
                            while  (NIM_TRUE) {
                              {
                                NI64 i_9 = (*w_0).i_0;
                                NI64 j_9 = (*w_0).j_0;
                                NI64 si_9 = IL64(1);
                                NI64 sj_9 = IL64(0);
                                NI64 last_9 = ((NI64)(k_9 + (*w_0).n_0));
                                if  (k_9 < last_9) {
                                  while  (NIM_TRUE) {
                                    {
                                      NB8 X60Qx_15 = askFloat_0_kerwu16of(IL64(15), ((NF64)xs_0[i_9]));
                                      answers_0[k_9] = X60Qx_15;
                                      i_9 = ((NI64)(i_9 + si_9));
                                      j_9 = ((NI64)(j_9 + sj_9));
                                      k_9 = ((NI64)(k_9 + IL64(1)));}
                                    if (!(k_9 < last_9)) break;}}
                                ;
                                XC2QXB4Qlx_81: ;}
                              X60Qx_14 = nextRun_0_bufycwoyy1(w_0);
                              if (!(X60Qx_14)) break;}}
                          ;
                          XC2QXB4Qlx_79: ;}}
                      goto XC2QXB4Qce_75;
                      XC2QXB4Qcl_76: ;
                      {
                        if  ((!((*w_0).si_0 == IL64(0)))) {
                          goto XC2QXB4Qcl_85;}
                        ;
                        XC2QXB4Qcz_86: ;
                        if  ((!((*w_0).sj_0 == IL64(1)))) {
                          goto XC2QXB4Qcl_85;}
                        ;
                        XC2QXB4Qct_83: ;
                        {
                          {
                            NI64 k_10 = IL64(0);
                            NB8 X60Qx_16 = nextRun_0_bufycwoyy1(w_0);
                            if  (X60Qx_16) {
                              while  (NIM_TRUE) {
                                {
                                  NI64 i_10 = (*w_0).i_0;
                                  NI64 j_10 = (*w_0).j_0;
                                  NI64 si_10 = IL64(0);
                                  NI64 sj_10 = IL64(1);
                                  NI64 last_10 = ((NI64)(k_10 + (*w_0).n_0));
                                  if  (k_10 < last_10) {
                                    while  (NIM_TRUE) {
                                      {
                                        NB8 X60Qx_17 = askFloat_0_kerwu16of(IL64(15), ((NF64)xs_0[i_10]));
                                        answers_0[k_10] = X60Qx_17;
                                        i_10 = ((NI64)(i_10 + si_10));
                                        j_10 = ((NI64)(j_10 + sj_10));
                                        k_10 = ((NI64)(k_10 + IL64(1)));}
                                      if (!(k_10 < last_10)) break;}}
                                  ;
                                  XC2QXB4Qlx_90: ;}
                                X60Qx_16 = nextRun_0_bufycwoyy1(w_0);
                                if (!(X60Qx_16)) break;}}
                            ;
                            XC2QXB4Qlx_88: ;}}
                        goto XC2QXB4Qce_84;
                        XC2QXB4Qcl_85: ;
                        {
                          {
                            NI64 k_11 = IL64(0);
                            NB8 X60Qx_18 = nextRun_0_bufycwoyy1(w_0);
                            if  (X60Qx_18) {
                              while  (NIM_TRUE) {
                                {
                                  NI64 i_11 = (*w_0).i_0;
                                  NI64 j_11 = (*w_0).j_0;
                                  NI64 si_11 = (*w_0).si_0;
                                  NI64 sj_11 = (*w_0).sj_0;
                                  NI64 last_11 = ((NI64)(k_11 + (*w_0).n_0));
                                  if  (k_11 < last_11) {
                                    while  (NIM_TRUE) {
                                      {
                                        NB8 X60Qx_19 = askFloat_0_kerwu16of(IL64(15), ((NF64)xs_0[i_11]));
                                        answers_0[k_11] = X60Qx_19;
                                        i_11 = ((NI64)(i_11 + si_11));
                                        j_11 = ((NI64)(j_11 + sj_11));
                                        k_11 = ((NI64)(k_11 + IL64(1)));}
                                      if (!(k_11 < last_11)) break;}}
                                  ;
                                  XC2QXB4Qlx_95: ;}
                                X60Qx_18 = nextRun_0_bufycwoyy1(w_0);
                                if (!(X60Qx_18)) break;}}
                            ;
                            XC2QXB4Qlx_93: ;}}
                        XC2QXB4Qce_84: ;}
                      XC2QXB4Qce_75: ;}
                    XC2QXB4Qce_66: ;}}
                else {
                  {
                    ErrorCode_0_sysvq0asl X60QcanRaise_3 = checkWalk_0_bufycwoyy1((&(*w_0)), xlen_0, ylen_0, n_0);
                    if  (X60QcanRaise_3) {
                      return X60QcanRaise_3;}
                    ;
                    if  ((!((*w_0).si_0 == IL64(1)))) {
                      goto XC2QXB4Qcl_99;}
                    ;
                    XC2QXB4Qcz_100: ;
                    if  ((!((*w_0).sj_0 == IL64(1)))) {
                      goto XC2QXB4Qcl_99;}
                    ;
                    XC2QXB4Qct_97: ;
                    {
                      {
                        NI64 k_12 = IL64(0);
                        NB8 X60Qx_20 = nextRun_0_bufycwoyy1(w_0);
                        if  (X60Qx_20) {
                          while  (NIM_TRUE) {
                            {
                              NI64 i_12 = (*w_0).i_0;
                              NI64 j_12 = (*w_0).j_0;
                              NI64 si_12 = IL64(1);
                              NI64 sj_12 = IL64(1);
                              NI64 last_12 = ((NI64)(k_12 + (*w_0).n_0));
                              if  (k_12 < last_12) {
                                while  (NIM_TRUE) {
                                  {
                                    answers_0[k_12] = (((NF32)(xs_0[i_12] - xs_0[i_12])) == ((NF32)0.0));
                                    i_12 = ((NI64)(i_12 + si_12));
                                    j_12 = ((NI64)(j_12 + sj_12));
                                    k_12 = ((NI64)(k_12 + IL64(1)));}
                                  if (!(k_12 < last_12)) break;}}
                              ;
                              XC2QXB4Qlx_104: ;}
                            X60Qx_20 = nextRun_0_bufycwoyy1(w_0);
                            if (!(X60Qx_20)) break;}}
                        ;
                        XC2QXB4Qlx_102: ;}}
                    goto XC2QXB4Qce_98;
                    XC2QXB4Qcl_99: ;
                    {
                      if  ((!((*w_0).si_0 == IL64(1)))) {
                        goto XC2QXB4Qcl_108;}
                      ;
                      XC2QXB4Qcz_109: ;
                      if  ((!((*w_0).sj_0 == IL64(0)))) {
                        goto XC2QXB4Qcl_108;}
                      ;
                      XC2QXB4Qct_106: ;
                      {
                        {
                          NI64 k_13 = IL64(0);
                          NB8 X60Qx_21 = nextRun_0_bufycwoyy1(w_0);
                          if  (X60Qx_21) {
                            while  (NIM_TRUE) {
                              {
                                NI64 i_13 = (*w_0).i_0;
                                NI64 j_13 = (*w_0).j_0;
                                NI64 si_13 = IL64(1);
                                NI64 sj_13 = IL64(0);
                                NI64 last_13 = ((NI64)(k_13 + (*w_0).n_0));
                                if  (k_13 < last_13) {
                                  while  (NIM_TRUE) {
                                    {
                                      answers_0[k_13] = (((NF32)(xs_0[i_13] - xs_0[i_13])) == ((NF32)0.0));
                                      i_13 = ((NI64)(i_13 + si_13));
                                      j_13 = ((NI64)(j_13 + sj_13));
                                      k_13 = ((NI64)(k_13 + IL64(1)));}
                                    if (!(k_13 < last_13)) break;}}
                                ;
                                XC2QXB4Qlx_113: ;}
                              X60Qx_21 = nextRun_0_bufycwoyy1(w_0);
                              if (!(X60Qx_21)) break;}}
                          ;
                          XC2QXB4Qlx_111: ;}}
                      goto XC2QXB4Qce_107;
                      XC2QXB4Qcl_108: ;
                      {
                        if  ((!((*w_0).si_0 == IL64(0)))) {
                          goto XC2QXB4Qcl_117;}
                        ;
                        XC2QXB4Qcz_118: ;
                        if  ((!((*w_0).sj_0 == IL64(1)))) {
                          goto XC2QXB4Qcl_117;}
                        ;
                        XC2QXB4Qct_115: ;
                        {
                          {
                            NI64 k_14 = IL64(0);
                            NB8 X60Qx_22 = nextRun_0_bufycwoyy1(w_0);
                            if  (X60Qx_22) {
                              while  (NIM_TRUE) {
                                {
                                  NI64 i_14 = (*w_0).i_0;
                                  NI64 j_14 = (*w_0).j_0;
                                  NI64 si_14 = IL64(0);
                                  NI64 sj_14 = IL64(1);
                                  NI64 last_14 = ((NI64)(k_14 + (*w_0).n_0));
                                  if  (k_14 < last_14) {
                                    while  (NIM_TRUE) {
                                      {
                                        answers_0[k_14] = (((NF32)(xs_0[i_14] - xs_0[i_14])) == ((NF32)0.0));
                                        i_14 = ((NI64)(i_14 + si_14));
                                        j_14 = ((NI64)(j_14 + sj_14));
                                        k_14 = ((NI64)(k_14 + IL64(1)));}
                                      if (!(k_14 < last_14)) break;}}
                                  ;
                                  XC2QXB4Qlx_122: ;}
                                X60Qx_22 = nextRun_0_bufycwoyy1(w_0);
                                if (!(X60Qx_22)) break;}}
                            ;
                            XC2QXB4Qlx_120: ;}}
                        goto XC2QXB4Qce_116;
                        XC2QXB4Qcl_117: ;
                        {
                          {
                            NI64 k_15 = IL64(0);
                            NB8 X60Qx_23 = nextRun_0_bufycwoyy1(w_0);
                            if  (X60Qx_23) {
                              while  (NIM_TRUE) {
                                {
                                  NI64 i_15 = (*w_0).i_0;
                                  NI64 j_15 = (*w_0).j_0;
                                  NI64 si_15 = (*w_0).si_0;
                                  NI64 sj_15 = (*w_0).sj_0;
                                  NI64 last_15 = ((NI64)(k_15 + (*w_0).n_0));
                                  if  (k_15 < last_15) {
                                    while  (NIM_TRUE) {
                                      {
                                        answers_0[k_15] = (((NF32)(xs_0[i_15] - xs_0[i_15])) == ((NF32)0.0));
                                        i_15 = ((NI64)(i_15 + si_15));
                                        j_15 = ((NI64)(j_15 + sj_15));
                                        k_15 = ((NI64)(k_15 + IL64(1)));}
                                      if (!(k_15 < last_15)) break;}}
                                  ;
                                  XC2QXB4Qlx_127: ;}
                                X60Qx_23 = nextRun_0_bufycwoyy1(w_0);
                                if (!(X60Qx_23)) break;}}
                            ;
                            XC2QXB4Qlx_125: ;}}
                        XC2QXB4Qce_116: ;}
                      XC2QXB4Qce_107: ;}
                    XC2QXB4Qce_98: ;}}
                ;}}
            ;}}
        ;}}
    break;
    case IL64(10):
    {
      {
        NF64* xs_1;
        {
          {
            xs_1 = (*(&(*x_0).d_00.f64_0)).first_0;
            returnLabelX60Qh_27: ;}}
        NF64* ys_1;
        {
          {
            ys_1 = (*(&(*x_0).d_00.f64_0)).first_0;
            returnLabelX60Qh_30: ;}}
        NF64* orow_1;
        {
          {
            orow_1 = (*(&(*x_0).d_00.f64_0)).first_0;
            returnLabelX60Qh_33: ;}}
        NI64 xlen_1;
        {
          {
            xlen_1 = (*(&(*x_0).d_00.f64_0)).count_0;
            returnLabelX60Qh_36: ;}}
        NI64 ylen_1;
        {
          {
            ylen_1 = (*(&(*x_0).d_00.f64_0)).count_0;
            returnLabelX60Qh_39: ;}}
        NI64 olen_1;
        {
          {
            olen_1 = (*(&(*x_0).d_00.f64_0)).count_0;
            returnLabelX60Qh_42: ;}}
        if  (op_0 == IL64(12)) {
          {
            ErrorCode_0_sysvq0asl X60QcanRaise_4 = checkWalk_0_bufycwoyy1((&(*w_0)), xlen_1, ylen_1, n_0);
            if  (X60QcanRaise_4) {
              return X60QcanRaise_4;}
            ;
            if  ((!((*w_0).si_0 == IL64(1)))) {
              goto XC2QXB4Qcl_131;}
            ;
            XC2QXB4Qcz_132: ;
            if  ((!((*w_0).sj_0 == IL64(1)))) {
              goto XC2QXB4Qcl_131;}
            ;
            XC2QXB4Qct_129: ;
            {
              {
                NI64 k_16 = IL64(0);
                NB8 X60Qx_24 = nextRun_0_bufycwoyy1(w_0);
                if  (X60Qx_24) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_16 = (*w_0).i_0;
                      NI64 j_16 = (*w_0).j_0;
                      NI64 si_16 = IL64(1);
                      NI64 sj_16 = IL64(1);
                      NI64 last_16 = ((NI64)(k_16 + (*w_0).n_0));
                      if  (k_16 < last_16) {
                        while  (NIM_TRUE) {
                          {
                            answers_0[k_16] = (!(xs_1[i_16] == xs_1[i_16]));
                            i_16 = ((NI64)(i_16 + si_16));
                            j_16 = ((NI64)(j_16 + sj_16));
                            k_16 = ((NI64)(k_16 + IL64(1)));}
                          if (!(k_16 < last_16)) break;}}
                      ;
                      XC2QXB4Qlx_136: ;}
                    X60Qx_24 = nextRun_0_bufycwoyy1(w_0);
                    if (!(X60Qx_24)) break;}}
                ;
                XC2QXB4Qlx_134: ;}}
            goto XC2QXB4Qce_130;
            XC2QXB4Qcl_131: ;
            {
              if  ((!((*w_0).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_140;}
              ;
              XC2QXB4Qcz_141: ;
              if  ((!((*w_0).sj_0 == IL64(0)))) {
                goto XC2QXB4Qcl_140;}
              ;
              XC2QXB4Qct_138: ;
              {
                {
                  NI64 k_17 = IL64(0);
                  NB8 X60Qx_25 = nextRun_0_bufycwoyy1(w_0);
                  if  (X60Qx_25) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_17 = (*w_0).i_0;
                        NI64 j_17 = (*w_0).j_0;
                        NI64 si_17 = IL64(1);
                        NI64 sj_17 = IL64(0);
                        NI64 last_17 = ((NI64)(k_17 + (*w_0).n_0));
                        if  (k_17 < last_17) {
                          while  (NIM_TRUE) {
                            {
                              answers_0[k_17] = (!(xs_1[i_17] == xs_1[i_17]));
                              i_17 = ((NI64)(i_17 + si_17));
                              j_17 = ((NI64)(j_17 + sj_17));
                              k_17 = ((NI64)(k_17 + IL64(1)));}
                            if (!(k_17 < last_17)) break;}}
                        ;
                        XC2QXB4Qlx_145: ;}
                      X60Qx_25 = nextRun_0_bufycwoyy1(w_0);
                      if (!(X60Qx_25)) break;}}
                  ;
                  XC2QXB4Qlx_143: ;}}
              goto XC2QXB4Qce_139;
              XC2QXB4Qcl_140: ;
              {
                if  ((!((*w_0).si_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_149;}
                ;
                XC2QXB4Qcz_150: ;
                if  ((!((*w_0).sj_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_149;}
                ;
                XC2QXB4Qct_147: ;
                {
                  {
                    NI64 k_18 = IL64(0);
                    NB8 X60Qx_26 = nextRun_0_bufycwoyy1(w_0);
                    if  (X60Qx_26) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_18 = (*w_0).i_0;
                          NI64 j_18 = (*w_0).j_0;
                          NI64 si_18 = IL64(0);
                          NI64 sj_18 = IL64(1);
                          NI64 last_18 = ((NI64)(k_18 + (*w_0).n_0));
                          if  (k_18 < last_18) {
                            while  (NIM_TRUE) {
                              {
                                answers_0[k_18] = (!(xs_1[i_18] == xs_1[i_18]));
                                i_18 = ((NI64)(i_18 + si_18));
                                j_18 = ((NI64)(j_18 + sj_18));
                                k_18 = ((NI64)(k_18 + IL64(1)));}
                              if (!(k_18 < last_18)) break;}}
                          ;
                          XC2QXB4Qlx_154: ;}
                        X60Qx_26 = nextRun_0_bufycwoyy1(w_0);
                        if (!(X60Qx_26)) break;}}
                    ;
                    XC2QXB4Qlx_152: ;}}
                goto XC2QXB4Qce_148;
                XC2QXB4Qcl_149: ;
                {
                  {
                    NI64 k_19 = IL64(0);
                    NB8 X60Qx_27 = nextRun_0_bufycwoyy1(w_0);
                    if  (X60Qx_27) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_19 = (*w_0).i_0;
                          NI64 j_19 = (*w_0).j_0;
                          NI64 si_19 = (*w_0).si_0;
                          NI64 sj_19 = (*w_0).sj_0;
                          NI64 last_19 = ((NI64)(k_19 + (*w_0).n_0));
                          if  (k_19 < last_19) {
                            while  (NIM_TRUE) {
                              {
                                answers_0[k_19] = (!(xs_1[i_19] == xs_1[i_19]));
                                i_19 = ((NI64)(i_19 + si_19));
                                j_19 = ((NI64)(j_19 + sj_19));
                                k_19 = ((NI64)(k_19 + IL64(1)));}
                              if (!(k_19 < last_19)) break;}}
                          ;
                          XC2QXB4Qlx_159: ;}
                        X60Qx_27 = nextRun_0_bufycwoyy1(w_0);
                        if (!(X60Qx_27)) break;}}
                    ;
                    XC2QXB4Qlx_157: ;}}
                XC2QXB4Qce_148: ;}
              XC2QXB4Qce_139: ;}
            XC2QXB4Qce_130: ;}}
        else {
          {
            if  (op_0 == IL64(14)) {
              {
                ErrorCode_0_sysvq0asl X60QcanRaise_5 = checkWalk_0_bufycwoyy1((&(*w_0)), xlen_1, ylen_1, n_0);
                if  (X60QcanRaise_5) {
                  return X60QcanRaise_5;}
                ;
                if  ((!((*w_0).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_163;}
                ;
                XC2QXB4Qcz_164: ;
                if  ((!((*w_0).sj_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_163;}
                ;
                XC2QXB4Qct_161: ;
                {
                  {
                    NI64 k_20 = IL64(0);
                    NB8 X60Qx_28 = nextRun_0_bufycwoyy1(w_0);
                    if  (X60Qx_28) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_20 = (*w_0).i_0;
                          NI64 j_20 = (*w_0).j_0;
                          NI64 si_20 = IL64(1);
                          NI64 sj_20 = IL64(1);
                          NI64 last_20 = ((NI64)(k_20 + (*w_0).n_0));
                          if  (k_20 < last_20) {
                            while  (NIM_TRUE) {
                              {
                                NB8 X60Qx_29 = askFloat_0_kerwu16of(IL64(14), xs_1[i_20]);
                                answers_0[k_20] = X60Qx_29;
                                i_20 = ((NI64)(i_20 + si_20));
                                j_20 = ((NI64)(j_20 + sj_20));
                                k_20 = ((NI64)(k_20 + IL64(1)));}
                              if (!(k_20 < last_20)) break;}}
                          ;
                          XC2QXB4Qlx_168: ;}
                        X60Qx_28 = nextRun_0_bufycwoyy1(w_0);
                        if (!(X60Qx_28)) break;}}
                    ;
                    XC2QXB4Qlx_166: ;}}
                goto XC2QXB4Qce_162;
                XC2QXB4Qcl_163: ;
                {
                  if  ((!((*w_0).si_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_172;}
                  ;
                  XC2QXB4Qcz_173: ;
                  if  ((!((*w_0).sj_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_172;}
                  ;
                  XC2QXB4Qct_170: ;
                  {
                    {
                      NI64 k_21 = IL64(0);
                      NB8 X60Qx_30 = nextRun_0_bufycwoyy1(w_0);
                      if  (X60Qx_30) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_21 = (*w_0).i_0;
                            NI64 j_21 = (*w_0).j_0;
                            NI64 si_21 = IL64(1);
                            NI64 sj_21 = IL64(0);
                            NI64 last_21 = ((NI64)(k_21 + (*w_0).n_0));
                            if  (k_21 < last_21) {
                              while  (NIM_TRUE) {
                                {
                                  NB8 X60Qx_31 = askFloat_0_kerwu16of(IL64(14), xs_1[i_21]);
                                  answers_0[k_21] = X60Qx_31;
                                  i_21 = ((NI64)(i_21 + si_21));
                                  j_21 = ((NI64)(j_21 + sj_21));
                                  k_21 = ((NI64)(k_21 + IL64(1)));}
                                if (!(k_21 < last_21)) break;}}
                            ;
                            XC2QXB4Qlx_177: ;}
                          X60Qx_30 = nextRun_0_bufycwoyy1(w_0);
                          if (!(X60Qx_30)) break;}}
                      ;
                      XC2QXB4Qlx_175: ;}}
                  goto XC2QXB4Qce_171;
                  XC2QXB4Qcl_172: ;
                  {
                    if  ((!((*w_0).si_0 == IL64(0)))) {
                      goto XC2QXB4Qcl_181;}
                    ;
                    XC2QXB4Qcz_182: ;
                    if  ((!((*w_0).sj_0 == IL64(1)))) {
                      goto XC2QXB4Qcl_181;}
                    ;
                    XC2QXB4Qct_179: ;
                    {
                      {
                        NI64 k_22 = IL64(0);
                        NB8 X60Qx_32 = nextRun_0_bufycwoyy1(w_0);
                        if  (X60Qx_32) {
                          while  (NIM_TRUE) {
                            {
                              NI64 i_22 = (*w_0).i_0;
                              NI64 j_22 = (*w_0).j_0;
                              NI64 si_22 = IL64(0);
                              NI64 sj_22 = IL64(1);
                              NI64 last_22 = ((NI64)(k_22 + (*w_0).n_0));
                              if  (k_22 < last_22) {
                                while  (NIM_TRUE) {
                                  {
                                    NB8 X60Qx_33 = askFloat_0_kerwu16of(IL64(14), xs_1[i_22]);
                                    answers_0[k_22] = X60Qx_33;
                                    i_22 = ((NI64)(i_22 + si_22));
                                    j_22 = ((NI64)(j_22 + sj_22));
                                    k_22 = ((NI64)(k_22 + IL64(1)));}
                                  if (!(k_22 < last_22)) break;}}
                              ;
                              XC2QXB4Qlx_186: ;}
                            X60Qx_32 = nextRun_0_bufycwoyy1(w_0);
                            if (!(X60Qx_32)) break;}}
                        ;
                        XC2QXB4Qlx_184: ;}}
                    goto XC2QXB4Qce_180;
                    XC2QXB4Qcl_181: ;
                    {
                      {
                        NI64 k_23 = IL64(0);
                        NB8 X60Qx_34 = nextRun_0_bufycwoyy1(w_0);
                        if  (X60Qx_34) {
                          while  (NIM_TRUE) {
                            {
                              NI64 i_23 = (*w_0).i_0;
                              NI64 j_23 = (*w_0).j_0;
                              NI64 si_23 = (*w_0).si_0;
                              NI64 sj_23 = (*w_0).sj_0;
                              NI64 last_23 = ((NI64)(k_23 + (*w_0).n_0));
                              if  (k_23 < last_23) {
                                while  (NIM_TRUE) {
                                  {
                                    NB8 X60Qx_35 = askFloat_0_kerwu16of(IL64(14), xs_1[i_23]);
                                    answers_0[k_23] = X60Qx_35;
                                    i_23 = ((NI64)(i_23 + si_23));
                                    j_23 = ((NI64)(j_23 + sj_23));
                                    k_23 = ((NI64)(k_23 + IL64(1)));}
                                  if (!(k_23 < last_23)) break;}}
                              ;
                              XC2QXB4Qlx_191: ;}
                            X60Qx_34 = nextRun_0_bufycwoyy1(w_0);
                            if (!(X60Qx_34)) break;}}
                        ;
                        XC2QXB4Qlx_189: ;}}
                    XC2QXB4Qce_180: ;}
                  XC2QXB4Qce_171: ;}
                XC2QXB4Qce_162: ;}}
            else {
              {
                if  (op_0 == IL64(15)) {
                  {
                    ErrorCode_0_sysvq0asl X60QcanRaise_6 = checkWalk_0_bufycwoyy1((&(*w_0)), xlen_1, ylen_1, n_0);
                    if  (X60QcanRaise_6) {
                      return X60QcanRaise_6;}
                    ;
                    if  ((!((*w_0).si_0 == IL64(1)))) {
                      goto XC2QXB4Qcl_195;}
                    ;
                    XC2QXB4Qcz_196: ;
                    if  ((!((*w_0).sj_0 == IL64(1)))) {
                      goto XC2QXB4Qcl_195;}
                    ;
                    XC2QXB4Qct_193: ;
                    {
                      {
                        NI64 k_24 = IL64(0);
                        NB8 X60Qx_36 = nextRun_0_bufycwoyy1(w_0);
                        if  (X60Qx_36) {
                          while  (NIM_TRUE) {
                            {
                              NI64 i_24 = (*w_0).i_0;
                              NI64 j_24 = (*w_0).j_0;
                              NI64 si_24 = IL64(1);
                              NI64 sj_24 = IL64(1);
                              NI64 last_24 = ((NI64)(k_24 + (*w_0).n_0));
                              if  (k_24 < last_24) {
                                while  (NIM_TRUE) {
                                  {
                                    NB8 X60Qx_37 = askFloat_0_kerwu16of(IL64(15), xs_1[i_24]);
                                    answers_0[k_24] = X60Qx_37;
                                    i_24 = ((NI64)(i_24 + si_24));
                                    j_24 = ((NI64)(j_24 + sj_24));
                                    k_24 = ((NI64)(k_24 + IL64(1)));}
                                  if (!(k_24 < last_24)) break;}}
                              ;
                              XC2QXB4Qlx_200: ;}
                            X60Qx_36 = nextRun_0_bufycwoyy1(w_0);
                            if (!(X60Qx_36)) break;}}
                        ;
                        XC2QXB4Qlx_198: ;}}
                    goto XC2QXB4Qce_194;
                    XC2QXB4Qcl_195: ;
                    {
                      if  ((!((*w_0).si_0 == IL64(1)))) {
                        goto XC2QXB4Qcl_204;}
                      ;
                      XC2QXB4Qcz_205: ;
                      if  ((!((*w_0).sj_0 == IL64(0)))) {
                        goto XC2QXB4Qcl_204;}
                      ;
                      XC2QXB4Qct_202: ;
                      {
                        {
                          NI64 k_25 = IL64(0);
                          NB8 X60Qx_38 = nextRun_0_bufycwoyy1(w_0);
                          if  (X60Qx_38) {
                            while  (NIM_TRUE) {
                              {
                                NI64 i_25 = (*w_0).i_0;
                                NI64 j_25 = (*w_0).j_0;
                                NI64 si_25 = IL64(1);
                                NI64 sj_25 = IL64(0);
                                NI64 last_25 = ((NI64)(k_25 + (*w_0).n_0));
                                if  (k_25 < last_25) {
                                  while  (NIM_TRUE) {
                                    {
                                      NB8 X60Qx_39 = askFloat_0_kerwu16of(IL64(15), xs_1[i_25]);
                                      answers_0[k_25] = X60Qx_39;
                                      i_25 = ((NI64)(i_25 + si_25));
                                      j_25 = ((NI64)(j_25 + sj_25));
                                      k_25 = ((NI64)(k_25 + IL64(1)));}
                                    if (!(k_25 < last_25)) break;}}
                                ;
                                XC2QXB4Qlx_209: ;}
                              X60Qx_38 = nextRun_0_bufycwoyy1(w_0);
                              if (!(X60Qx_38)) break;}}
                          ;
                          XC2QXB4Qlx_207: ;}}
                      goto XC2QXB4Qce_203;
                      XC2QXB4Qcl_204: ;
                      {
                        if  ((!((*w_0).si_0 == IL64(0)))) {
                          goto XC2QXB4Qcl_213;}
                        ;
                        XC2QXB4Qcz_214: ;
                        if  ((!((*w_0).sj_0 == IL64(1)))) {
                          goto XC2QXB4Qcl_213;}
                        ;
                        XC2QXB4Qct_211: ;
                        {
                          {
                            NI64 k_26 = IL64(0);
                            NB8 X60Qx_40 = nextRun_0_bufycwoyy1(w_0);
                            if  (X60Qx_40) {
                              while  (NIM_TRUE) {
                                {
                                  NI64 i_26 = (*w_0).i_0;
                                  NI64 j_26 = (*w_0).j_0;
                                  NI64 si_26 = IL64(0);
                                  NI64 sj_26 = IL64(1);
                                  NI64 last_26 = ((NI64)(k_26 + (*w_0).n_0));
                                  if  (k_26 < last_26) {
                                    while  (NIM_TRUE) {
                                      {
                                        NB8 X60Qx_41 = askFloat_0_kerwu16of(IL64(15), xs_1[i_26]);
                                        answers_0[k_26] = X60Qx_41;
                                        i_26 = ((NI64)(i_26 + si_26));
                                        j_26 = ((NI64)(j_26 + sj_26));
                                        k_26 = ((NI64)(k_26 + IL64(1)));}
                                      if (!(k_26 < last_26)) break;}}
                                  ;
                                  XC2QXB4Qlx_218: ;}
                                X60Qx_40 = nextRun_0_bufycwoyy1(w_0);
                                if (!(X60Qx_40)) break;}}
                            ;
                            XC2QXB4Qlx_216: ;}}
                        goto XC2QXB4Qce_212;
                        XC2QXB4Qcl_213: ;
                        {
                          {
                            NI64 k_27 = IL64(0);
                            NB8 X60Qx_42 = nextRun_0_bufycwoyy1(w_0);
                            if  (X60Qx_42) {
                              while  (NIM_TRUE) {
                                {
                                  NI64 i_27 = (*w_0).i_0;
                                  NI64 j_27 = (*w_0).j_0;
                                  NI64 si_27 = (*w_0).si_0;
                                  NI64 sj_27 = (*w_0).sj_0;
                                  NI64 last_27 = ((NI64)(k_27 + (*w_0).n_0));
                                  if  (k_27 < last_27) {
                                    while  (NIM_TRUE) {
                                      {
                                        NB8 X60Qx_43 = askFloat_0_kerwu16of(IL64(15), xs_1[i_27]);
                                        answers_0[k_27] = X60Qx_43;
                                        i_27 = ((NI64)(i_27 + si_27));
                                        j_27 = ((NI64)(j_27 + sj_27));
                                        k_27 = ((NI64)(k_27 + IL64(1)));}
                                      if (!(k_27 < last_27)) break;}}
                                  ;
                                  XC2QXB4Qlx_223: ;}
                                X60Qx_42 = nextRun_0_bufycwoyy1(w_0);
                                if (!(X60Qx_42)) break;}}
                            ;
                            XC2QXB4Qlx_221: ;}}
                        XC2QXB4Qce_212: ;}
                      XC2QXB4Qce_203: ;}
                    XC2QXB4Qce_194: ;}}
                else {
                  {
                    ErrorCode_0_sysvq0asl X60QcanRaise_7 = checkWalk_0_bufycwoyy1((&(*w_0)), xlen_1, ylen_1, n_0);
                    if  (X60QcanRaise_7) {
                      return X60QcanRaise_7;}
                    ;
                    if  ((!((*w_0).si_0 == IL64(1)))) {
                      goto XC2QXB4Qcl_227;}
                    ;
                    XC2QXB4Qcz_228: ;
                    if  ((!((*w_0).sj_0 == IL64(1)))) {
                      goto XC2QXB4Qcl_227;}
                    ;
                    XC2QXB4Qct_225: ;
                    {
                      {
                        NI64 k_28 = IL64(0);
                        NB8 X60Qx_44 = nextRun_0_bufycwoyy1(w_0);
                        if  (X60Qx_44) {
                          while  (NIM_TRUE) {
                            {
                              NI64 i_28 = (*w_0).i_0;
                              NI64 j_28 = (*w_0).j_0;
                              NI64 si_28 = IL64(1);
                              NI64 sj_28 = IL64(1);
                              NI64 last_28 = ((NI64)(k_28 + (*w_0).n_0));
                              if  (k_28 < last_28) {
                                while  (NIM_TRUE) {
                                  {
                                    answers_0[k_28] = (((NF64)(xs_1[i_28] - xs_1[i_28])) == 0.0);
                                    i_28 = ((NI64)(i_28 + si_28));
                                    j_28 = ((NI64)(j_28 + sj_28));
                                    k_28 = ((NI64)(k_28 + IL64(1)));}
                                  if (!(k_28 < last_28)) break;}}
                              ;
                              XC2QXB4Qlx_232: ;}
                            X60Qx_44 = nextRun_0_bufycwoyy1(w_0);
                            if (!(X60Qx_44)) break;}}
                        ;
                        XC2QXB4Qlx_230: ;}}
                    goto XC2QXB4Qce_226;
                    XC2QXB4Qcl_227: ;
                    {
                      if  ((!((*w_0).si_0 == IL64(1)))) {
                        goto XC2QXB4Qcl_236;}
                      ;
                      XC2QXB4Qcz_237: ;
                      if  ((!((*w_0).sj_0 == IL64(0)))) {
                        goto XC2QXB4Qcl_236;}
                      ;
                      XC2QXB4Qct_234: ;
                      {
                        {
                          NI64 k_29 = IL64(0);
                          NB8 X60Qx_45 = nextRun_0_bufycwoyy1(w_0);
                          if  (X60Qx_45) {
                            while  (NIM_TRUE) {
                              {
                                NI64 i_29 = (*w_0).i_0;
                                NI64 j_29 = (*w_0).j_0;
                                NI64 si_29 = IL64(1);
                                NI64 sj_29 = IL64(0);
                                NI64 last_29 = ((NI64)(k_29 + (*w_0).n_0));
                                if  (k_29 < last_29) {
                                  while  (NIM_TRUE) {
                                    {
                                      answers_0[k_29] = (((NF64)(xs_1[i_29] - xs_1[i_29])) == 0.0);
                                      i_29 = ((NI64)(i_29 + si_29));
                                      j_29 = ((NI64)(j_29 + sj_29));
                                      k_29 = ((NI64)(k_29 + IL64(1)));}
                                    if (!(k_29 < last_29)) break;}}
                                ;
                                XC2QXB4Qlx_241: ;}
                              X60Qx_45 = nextRun_0_bufycwoyy1(w_0);
                              if (!(X60Qx_45)) break;}}
                          ;
                          XC2QXB4Qlx_239: ;}}
                      goto XC2QXB4Qce_235;
                      XC2QXB4Qcl_236: ;
                      {
                        if  ((!((*w_0).si_0 == IL64(0)))) {
                          goto XC2QXB4Qcl_245;}
                        ;
                        XC2QXB4Qcz_246: ;
                        if  ((!((*w_0).sj_0 == IL64(1)))) {
                          goto XC2QXB4Qcl_245;}
                        ;
                        XC2QXB4Qct_243: ;
                        {
                          {
                            NI64 k_30 = IL64(0);
                            NB8 X60Qx_46 = nextRun_0_bufycwoyy1(w_0);
                            if  (X60Qx_46) {
                              while  (NIM_TRUE) {
                                {
                                  NI64 i_30 = (*w_0).i_0;
                                  NI64 j_30 = (*w_0).j_0;
                                  NI64 si_30 = IL64(0);
                                  NI64 sj_30 = IL64(1);
                                  NI64 last_30 = ((NI64)(k_30 + (*w_0).n_0));
                                  if  (k_30 < last_30) {
                                    while  (NIM_TRUE) {
                                      {
                                        answers_0[k_30] = (((NF64)(xs_1[i_30] - xs_1[i_30])) == 0.0);
                                        i_30 = ((NI64)(i_30 + si_30));
                                        j_30 = ((NI64)(j_30 + sj_30));
                                        k_30 = ((NI64)(k_30 + IL64(1)));}
                                      if (!(k_30 < last_30)) break;}}
                                  ;
                                  XC2QXB4Qlx_250: ;}
                                X60Qx_46 = nextRun_0_bufycwoyy1(w_0);
                                if (!(X60Qx_46)) break;}}
                            ;
                            XC2QXB4Qlx_248: ;}}
                        goto XC2QXB4Qce_244;
                        XC2QXB4Qcl_245: ;
                        {
                          {
                            NI64 k_31 = IL64(0);
                            NB8 X60Qx_47 = nextRun_0_bufycwoyy1(w_0);
                            if  (X60Qx_47) {
                              while  (NIM_TRUE) {
                                {
                                  NI64 i_31 = (*w_0).i_0;
                                  NI64 j_31 = (*w_0).j_0;
                                  NI64 si_31 = (*w_0).si_0;
                                  NI64 sj_31 = (*w_0).sj_0;
                                  NI64 last_31 = ((NI64)(k_31 + (*w_0).n_0));
                                  if  (k_31 < last_31) {
                                    while  (NIM_TRUE) {
                                      {
                                        answers_0[k_31] = (((NF64)(xs_1[i_31] - xs_1[i_31])) == 0.0);
                                        i_31 = ((NI64)(i_31 + si_31));
                                        j_31 = ((NI64)(j_31 + sj_31));
                                        k_31 = ((NI64)(k_31 + IL64(1)));}
                                      if (!(k_31 < last_31)) break;}}
                                  ;
                                  XC2QXB4Qlx_255: ;}
                                X60Qx_47 = nextRun_0_bufycwoyy1(w_0);
                                if (!(X60Qx_47)) break;}}
                            ;
                            XC2QXB4Qlx_253: ;}}
                        XC2QXB4Qce_244: ;}
                      XC2QXB4Qce_235: ;}
                    XC2QXB4Qce_226: ;}}
                ;}}
            ;}}
        ;}}
    break;
    default:
    {
      {
        }}
    break;}
  return IL64(0);}
ErrorCode_0_sysvq0asl floatShort_0_funwde0u4(UnaryOp_0_opsouyxpu op_1, Walk_0_bufycwoyy1* w_1, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* x_1, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* o_1){
  switch ((*x_1).d_00.dtype_0){
    case IL64(9):
    {
      {
        NF32* xs_2;
        {
          {
            xs_2 = (*(&(*x_1).d_00.f32_0)).first_0;
            returnLabelX60Qh_45: ;}}
        NF32* ys_2;
        {
          {
            ys_2 = (*(&(*x_1).d_00.f32_0)).first_0;
            returnLabelX60Qh_48: ;}}
        NF32* orow_2;
        {
          {
            orow_2 = (*(&(*o_1).d_00.f32_0)).first_0;
            returnLabelX60Qh_51: ;}}
        NI64 xlen_2;
        {
          {
            xlen_2 = (*(&(*x_1).d_00.f32_0)).count_0;
            returnLabelX60Qh_54: ;}}
        NI64 ylen_2;
        {
          {
            ylen_2 = (*(&(*x_1).d_00.f32_0)).count_0;
            returnLabelX60Qh_57: ;}}
        NI64 olen_2;
        {
          {
            olen_2 = (*(&(*o_1).d_00.f32_0)).count_0;
            returnLabelX60Qh_60: ;}}
        switch (op_1){
          case IL64(0):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_0 = checkWalk_0_bufycwoyy1((&(*w_1)), xlen_2, ylen_2, olen_2);
              if  (X60QcanRaise_0) {
                return X60QcanRaise_0;}
              ;
              if  ((!((*w_1).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_3;}
              ;
              XC2QXB4Qcz_4: ;
              if  ((!((*w_1).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_3;}
              ;
              XC2QXB4Qct_1: ;
              {
                {
                  NI64 k_36 = IL64(0);
                  NB8 X60Qx_48 = nextRun_0_bufycwoyy1(w_1);
                  if  (X60Qx_48) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_36 = (*w_1).i_0;
                        NI64 j_36 = (*w_1).j_0;
                        NI64 si_36 = IL64(1);
                        NI64 sj_36 = IL64(1);
                        NI64 last_36 = ((NI64)(k_36 + (*w_1).n_0));
                        if  (k_36 < last_36) {
                          while  (NIM_TRUE) {
                            {
                              NF64 X60Qx_49 = unaryFloat_0_kerwu16of(IL64(0), ((NF64)xs_2[i_36]));
                              NF32 X60Qx_50 = single_1_sincritmb(X60Qx_49);
                              orow_2[k_36] = X60Qx_50;
                              i_36 = ((NI64)(i_36 + si_36));
                              j_36 = ((NI64)(j_36 + sj_36));
                              k_36 = ((NI64)(k_36 + IL64(1)));}
                            if (!(k_36 < last_36)) break;}}
                        ;
                        XC2QXB4Qlx_8: ;}
                      X60Qx_48 = nextRun_0_bufycwoyy1(w_1);
                      if (!(X60Qx_48)) break;}}
                  ;
                  XC2QXB4Qlx_6: ;}}
              goto XC2QXB4Qce_2;
              XC2QXB4Qcl_3: ;
              {
                if  ((!((*w_1).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_12;}
                ;
                XC2QXB4Qcz_13: ;
                if  ((!((*w_1).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_12;}
                ;
                XC2QXB4Qct_10: ;
                {
                  {
                    NI64 k_37 = IL64(0);
                    NB8 X60Qx_51 = nextRun_0_bufycwoyy1(w_1);
                    if  (X60Qx_51) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_37 = (*w_1).i_0;
                          NI64 j_37 = (*w_1).j_0;
                          NI64 si_37 = IL64(1);
                          NI64 sj_37 = IL64(0);
                          NI64 last_37 = ((NI64)(k_37 + (*w_1).n_0));
                          if  (k_37 < last_37) {
                            while  (NIM_TRUE) {
                              {
                                NF64 X60Qx_52 = unaryFloat_0_kerwu16of(IL64(0), ((NF64)xs_2[i_37]));
                                NF32 X60Qx_53 = single_1_sincritmb(X60Qx_52);
                                orow_2[k_37] = X60Qx_53;
                                i_37 = ((NI64)(i_37 + si_37));
                                j_37 = ((NI64)(j_37 + sj_37));
                                k_37 = ((NI64)(k_37 + IL64(1)));}
                              if (!(k_37 < last_37)) break;}}
                          ;
                          XC2QXB4Qlx_17: ;}
                        X60Qx_51 = nextRun_0_bufycwoyy1(w_1);
                        if (!(X60Qx_51)) break;}}
                    ;
                    XC2QXB4Qlx_15: ;}}
                goto XC2QXB4Qce_11;
                XC2QXB4Qcl_12: ;
                {
                  if  ((!((*w_1).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_21;}
                  ;
                  XC2QXB4Qcz_22: ;
                  if  ((!((*w_1).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_21;}
                  ;
                  XC2QXB4Qct_19: ;
                  {
                    {
                      NI64 k_38 = IL64(0);
                      NB8 X60Qx_54 = nextRun_0_bufycwoyy1(w_1);
                      if  (X60Qx_54) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_38 = (*w_1).i_0;
                            NI64 j_38 = (*w_1).j_0;
                            NI64 si_38 = IL64(0);
                            NI64 sj_38 = IL64(1);
                            NI64 last_38 = ((NI64)(k_38 + (*w_1).n_0));
                            if  (k_38 < last_38) {
                              while  (NIM_TRUE) {
                                {
                                  NF64 X60Qx_55 = unaryFloat_0_kerwu16of(IL64(0), ((NF64)xs_2[i_38]));
                                  NF32 X60Qx_56 = single_1_sincritmb(X60Qx_55);
                                  orow_2[k_38] = X60Qx_56;
                                  i_38 = ((NI64)(i_38 + si_38));
                                  j_38 = ((NI64)(j_38 + sj_38));
                                  k_38 = ((NI64)(k_38 + IL64(1)));}
                                if (!(k_38 < last_38)) break;}}
                            ;
                            XC2QXB4Qlx_26: ;}
                          X60Qx_54 = nextRun_0_bufycwoyy1(w_1);
                          if (!(X60Qx_54)) break;}}
                      ;
                      XC2QXB4Qlx_24: ;}}
                  goto XC2QXB4Qce_20;
                  XC2QXB4Qcl_21: ;
                  {
                    {
                      NI64 k_39 = IL64(0);
                      NB8 X60Qx_57 = nextRun_0_bufycwoyy1(w_1);
                      if  (X60Qx_57) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_39 = (*w_1).i_0;
                            NI64 j_39 = (*w_1).j_0;
                            NI64 si_39 = (*w_1).si_0;
                            NI64 sj_39 = (*w_1).sj_0;
                            NI64 last_39 = ((NI64)(k_39 + (*w_1).n_0));
                            if  (k_39 < last_39) {
                              while  (NIM_TRUE) {
                                {
                                  NF64 X60Qx_58 = unaryFloat_0_kerwu16of(IL64(0), ((NF64)xs_2[i_39]));
                                  NF32 X60Qx_59 = single_1_sincritmb(X60Qx_58);
                                  orow_2[k_39] = X60Qx_59;
                                  i_39 = ((NI64)(i_39 + si_39));
                                  j_39 = ((NI64)(j_39 + sj_39));
                                  k_39 = ((NI64)(k_39 + IL64(1)));}
                                if (!(k_39 < last_39)) break;}}
                            ;
                            XC2QXB4Qlx_31: ;}
                          X60Qx_57 = nextRun_0_bufycwoyy1(w_1);
                          if (!(X60Qx_57)) break;}}
                      ;
                      XC2QXB4Qlx_29: ;}}
                  XC2QXB4Qce_20: ;}
                XC2QXB4Qce_11: ;}
              XC2QXB4Qce_2: ;}}
          break;
          case IL64(1):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_1 = checkWalk_0_bufycwoyy1((&(*w_1)), xlen_2, ylen_2, olen_2);
              if  (X60QcanRaise_1) {
                return X60QcanRaise_1;}
              ;
              if  ((!((*w_1).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_35;}
              ;
              XC2QXB4Qcz_36: ;
              if  ((!((*w_1).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_35;}
              ;
              XC2QXB4Qct_33: ;
              {
                {
                  NI64 k_40 = IL64(0);
                  NB8 X60Qx_60 = nextRun_0_bufycwoyy1(w_1);
                  if  (X60Qx_60) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_40 = (*w_1).i_0;
                        NI64 j_40 = (*w_1).j_0;
                        NI64 si_40 = IL64(1);
                        NI64 sj_40 = IL64(1);
                        NI64 last_40 = ((NI64)(k_40 + (*w_1).n_0));
                        if  (k_40 < last_40) {
                          while  (NIM_TRUE) {
                            {
                              NF64 X60Qx_61 = unaryFloat_0_kerwu16of(IL64(1), ((NF64)xs_2[i_40]));
                              NF32 X60Qx_62 = single_1_sincritmb(X60Qx_61);
                              orow_2[k_40] = X60Qx_62;
                              i_40 = ((NI64)(i_40 + si_40));
                              j_40 = ((NI64)(j_40 + sj_40));
                              k_40 = ((NI64)(k_40 + IL64(1)));}
                            if (!(k_40 < last_40)) break;}}
                        ;
                        XC2QXB4Qlx_40: ;}
                      X60Qx_60 = nextRun_0_bufycwoyy1(w_1);
                      if (!(X60Qx_60)) break;}}
                  ;
                  XC2QXB4Qlx_38: ;}}
              goto XC2QXB4Qce_34;
              XC2QXB4Qcl_35: ;
              {
                if  ((!((*w_1).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_44;}
                ;
                XC2QXB4Qcz_45: ;
                if  ((!((*w_1).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_44;}
                ;
                XC2QXB4Qct_42: ;
                {
                  {
                    NI64 k_41 = IL64(0);
                    NB8 X60Qx_63 = nextRun_0_bufycwoyy1(w_1);
                    if  (X60Qx_63) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_41 = (*w_1).i_0;
                          NI64 j_41 = (*w_1).j_0;
                          NI64 si_41 = IL64(1);
                          NI64 sj_41 = IL64(0);
                          NI64 last_41 = ((NI64)(k_41 + (*w_1).n_0));
                          if  (k_41 < last_41) {
                            while  (NIM_TRUE) {
                              {
                                NF64 X60Qx_64 = unaryFloat_0_kerwu16of(IL64(1), ((NF64)xs_2[i_41]));
                                NF32 X60Qx_65 = single_1_sincritmb(X60Qx_64);
                                orow_2[k_41] = X60Qx_65;
                                i_41 = ((NI64)(i_41 + si_41));
                                j_41 = ((NI64)(j_41 + sj_41));
                                k_41 = ((NI64)(k_41 + IL64(1)));}
                              if (!(k_41 < last_41)) break;}}
                          ;
                          XC2QXB4Qlx_49: ;}
                        X60Qx_63 = nextRun_0_bufycwoyy1(w_1);
                        if (!(X60Qx_63)) break;}}
                    ;
                    XC2QXB4Qlx_47: ;}}
                goto XC2QXB4Qce_43;
                XC2QXB4Qcl_44: ;
                {
                  if  ((!((*w_1).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_53;}
                  ;
                  XC2QXB4Qcz_54: ;
                  if  ((!((*w_1).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_53;}
                  ;
                  XC2QXB4Qct_51: ;
                  {
                    {
                      NI64 k_42 = IL64(0);
                      NB8 X60Qx_66 = nextRun_0_bufycwoyy1(w_1);
                      if  (X60Qx_66) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_42 = (*w_1).i_0;
                            NI64 j_42 = (*w_1).j_0;
                            NI64 si_42 = IL64(0);
                            NI64 sj_42 = IL64(1);
                            NI64 last_42 = ((NI64)(k_42 + (*w_1).n_0));
                            if  (k_42 < last_42) {
                              while  (NIM_TRUE) {
                                {
                                  NF64 X60Qx_67 = unaryFloat_0_kerwu16of(IL64(1), ((NF64)xs_2[i_42]));
                                  NF32 X60Qx_68 = single_1_sincritmb(X60Qx_67);
                                  orow_2[k_42] = X60Qx_68;
                                  i_42 = ((NI64)(i_42 + si_42));
                                  j_42 = ((NI64)(j_42 + sj_42));
                                  k_42 = ((NI64)(k_42 + IL64(1)));}
                                if (!(k_42 < last_42)) break;}}
                            ;
                            XC2QXB4Qlx_58: ;}
                          X60Qx_66 = nextRun_0_bufycwoyy1(w_1);
                          if (!(X60Qx_66)) break;}}
                      ;
                      XC2QXB4Qlx_56: ;}}
                  goto XC2QXB4Qce_52;
                  XC2QXB4Qcl_53: ;
                  {
                    {
                      NI64 k_43 = IL64(0);
                      NB8 X60Qx_69 = nextRun_0_bufycwoyy1(w_1);
                      if  (X60Qx_69) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_43 = (*w_1).i_0;
                            NI64 j_43 = (*w_1).j_0;
                            NI64 si_43 = (*w_1).si_0;
                            NI64 sj_43 = (*w_1).sj_0;
                            NI64 last_43 = ((NI64)(k_43 + (*w_1).n_0));
                            if  (k_43 < last_43) {
                              while  (NIM_TRUE) {
                                {
                                  NF64 X60Qx_70 = unaryFloat_0_kerwu16of(IL64(1), ((NF64)xs_2[i_43]));
                                  NF32 X60Qx_71 = single_1_sincritmb(X60Qx_70);
                                  orow_2[k_43] = X60Qx_71;
                                  i_43 = ((NI64)(i_43 + si_43));
                                  j_43 = ((NI64)(j_43 + sj_43));
                                  k_43 = ((NI64)(k_43 + IL64(1)));}
                                if (!(k_43 < last_43)) break;}}
                            ;
                            XC2QXB4Qlx_63: ;}
                          X60Qx_69 = nextRun_0_bufycwoyy1(w_1);
                          if (!(X60Qx_69)) break;}}
                      ;
                      XC2QXB4Qlx_61: ;}}
                  XC2QXB4Qce_52: ;}
                XC2QXB4Qce_43: ;}
              XC2QXB4Qce_34: ;}}
          break;
          case IL64(2):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_2 = checkWalk_0_bufycwoyy1((&(*w_1)), xlen_2, ylen_2, olen_2);
              if  (X60QcanRaise_2) {
                return X60QcanRaise_2;}
              ;
              if  ((!((*w_1).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_67;}
              ;
              XC2QXB4Qcz_68: ;
              if  ((!((*w_1).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_67;}
              ;
              XC2QXB4Qct_65: ;
              {
                {
                  NI64 k_44 = IL64(0);
                  NB8 X60Qx_72 = nextRun_0_bufycwoyy1(w_1);
                  if  (X60Qx_72) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_44 = (*w_1).i_0;
                        NI64 j_44 = (*w_1).j_0;
                        NI64 si_44 = IL64(1);
                        NI64 sj_44 = IL64(1);
                        NI64 last_44 = ((NI64)(k_44 + (*w_1).n_0));
                        if  (k_44 < last_44) {
                          while  (NIM_TRUE) {
                            {
                              NF64 X60Qx_73 = unaryFloat_0_kerwu16of(IL64(2), ((NF64)xs_2[i_44]));
                              NF32 X60Qx_74 = single_1_sincritmb(X60Qx_73);
                              orow_2[k_44] = X60Qx_74;
                              i_44 = ((NI64)(i_44 + si_44));
                              j_44 = ((NI64)(j_44 + sj_44));
                              k_44 = ((NI64)(k_44 + IL64(1)));}
                            if (!(k_44 < last_44)) break;}}
                        ;
                        XC2QXB4Qlx_72: ;}
                      X60Qx_72 = nextRun_0_bufycwoyy1(w_1);
                      if (!(X60Qx_72)) break;}}
                  ;
                  XC2QXB4Qlx_70: ;}}
              goto XC2QXB4Qce_66;
              XC2QXB4Qcl_67: ;
              {
                if  ((!((*w_1).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_76;}
                ;
                XC2QXB4Qcz_77: ;
                if  ((!((*w_1).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_76;}
                ;
                XC2QXB4Qct_74: ;
                {
                  {
                    NI64 k_45 = IL64(0);
                    NB8 X60Qx_75 = nextRun_0_bufycwoyy1(w_1);
                    if  (X60Qx_75) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_45 = (*w_1).i_0;
                          NI64 j_45 = (*w_1).j_0;
                          NI64 si_45 = IL64(1);
                          NI64 sj_45 = IL64(0);
                          NI64 last_45 = ((NI64)(k_45 + (*w_1).n_0));
                          if  (k_45 < last_45) {
                            while  (NIM_TRUE) {
                              {
                                NF64 X60Qx_76 = unaryFloat_0_kerwu16of(IL64(2), ((NF64)xs_2[i_45]));
                                NF32 X60Qx_77 = single_1_sincritmb(X60Qx_76);
                                orow_2[k_45] = X60Qx_77;
                                i_45 = ((NI64)(i_45 + si_45));
                                j_45 = ((NI64)(j_45 + sj_45));
                                k_45 = ((NI64)(k_45 + IL64(1)));}
                              if (!(k_45 < last_45)) break;}}
                          ;
                          XC2QXB4Qlx_81: ;}
                        X60Qx_75 = nextRun_0_bufycwoyy1(w_1);
                        if (!(X60Qx_75)) break;}}
                    ;
                    XC2QXB4Qlx_79: ;}}
                goto XC2QXB4Qce_75;
                XC2QXB4Qcl_76: ;
                {
                  if  ((!((*w_1).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_85;}
                  ;
                  XC2QXB4Qcz_86: ;
                  if  ((!((*w_1).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_85;}
                  ;
                  XC2QXB4Qct_83: ;
                  {
                    {
                      NI64 k_46 = IL64(0);
                      NB8 X60Qx_78 = nextRun_0_bufycwoyy1(w_1);
                      if  (X60Qx_78) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_46 = (*w_1).i_0;
                            NI64 j_46 = (*w_1).j_0;
                            NI64 si_46 = IL64(0);
                            NI64 sj_46 = IL64(1);
                            NI64 last_46 = ((NI64)(k_46 + (*w_1).n_0));
                            if  (k_46 < last_46) {
                              while  (NIM_TRUE) {
                                {
                                  NF64 X60Qx_79 = unaryFloat_0_kerwu16of(IL64(2), ((NF64)xs_2[i_46]));
                                  NF32 X60Qx_80 = single_1_sincritmb(X60Qx_79);
                                  orow_2[k_46] = X60Qx_80;
                                  i_46 = ((NI64)(i_46 + si_46));
                                  j_46 = ((NI64)(j_46 + sj_46));
                                  k_46 = ((NI64)(k_46 + IL64(1)));}
                                if (!(k_46 < last_46)) break;}}
                            ;
                            XC2QXB4Qlx_90: ;}
                          X60Qx_78 = nextRun_0_bufycwoyy1(w_1);
                          if (!(X60Qx_78)) break;}}
                      ;
                      XC2QXB4Qlx_88: ;}}
                  goto XC2QXB4Qce_84;
                  XC2QXB4Qcl_85: ;
                  {
                    {
                      NI64 k_47 = IL64(0);
                      NB8 X60Qx_81 = nextRun_0_bufycwoyy1(w_1);
                      if  (X60Qx_81) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_47 = (*w_1).i_0;
                            NI64 j_47 = (*w_1).j_0;
                            NI64 si_47 = (*w_1).si_0;
                            NI64 sj_47 = (*w_1).sj_0;
                            NI64 last_47 = ((NI64)(k_47 + (*w_1).n_0));
                            if  (k_47 < last_47) {
                              while  (NIM_TRUE) {
                                {
                                  NF64 X60Qx_82 = unaryFloat_0_kerwu16of(IL64(2), ((NF64)xs_2[i_47]));
                                  NF32 X60Qx_83 = single_1_sincritmb(X60Qx_82);
                                  orow_2[k_47] = X60Qx_83;
                                  i_47 = ((NI64)(i_47 + si_47));
                                  j_47 = ((NI64)(j_47 + sj_47));
                                  k_47 = ((NI64)(k_47 + IL64(1)));}
                                if (!(k_47 < last_47)) break;}}
                            ;
                            XC2QXB4Qlx_95: ;}
                          X60Qx_81 = nextRun_0_bufycwoyy1(w_1);
                          if (!(X60Qx_81)) break;}}
                      ;
                      XC2QXB4Qlx_93: ;}}
                  XC2QXB4Qce_84: ;}
                XC2QXB4Qce_75: ;}
              XC2QXB4Qce_66: ;}}
          break;
          case IL64(11):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_3 = checkWalk_0_bufycwoyy1((&(*w_1)), xlen_2, ylen_2, olen_2);
              if  (X60QcanRaise_3) {
                return X60QcanRaise_3;}
              ;
              if  ((!((*w_1).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_99;}
              ;
              XC2QXB4Qcz_100: ;
              if  ((!((*w_1).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_99;}
              ;
              XC2QXB4Qct_97: ;
              {
                {
                  NI64 k_48 = IL64(0);
                  NB8 X60Qx_84 = nextRun_0_bufycwoyy1(w_1);
                  if  (X60Qx_84) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_48 = (*w_1).i_0;
                        NI64 j_48 = (*w_1).j_0;
                        NI64 si_48 = IL64(1);
                        NI64 sj_48 = IL64(1);
                        NI64 last_48 = ((NI64)(k_48 + (*w_1).n_0));
                        if  (k_48 < last_48) {
                          while  (NIM_TRUE) {
                            {
                              NF64 X60Qx_85 = unaryFloat_0_kerwu16of(IL64(11), ((NF64)xs_2[i_48]));
                              NF32 X60Qx_86 = single_1_sincritmb(X60Qx_85);
                              orow_2[k_48] = X60Qx_86;
                              i_48 = ((NI64)(i_48 + si_48));
                              j_48 = ((NI64)(j_48 + sj_48));
                              k_48 = ((NI64)(k_48 + IL64(1)));}
                            if (!(k_48 < last_48)) break;}}
                        ;
                        XC2QXB4Qlx_104: ;}
                      X60Qx_84 = nextRun_0_bufycwoyy1(w_1);
                      if (!(X60Qx_84)) break;}}
                  ;
                  XC2QXB4Qlx_102: ;}}
              goto XC2QXB4Qce_98;
              XC2QXB4Qcl_99: ;
              {
                if  ((!((*w_1).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_108;}
                ;
                XC2QXB4Qcz_109: ;
                if  ((!((*w_1).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_108;}
                ;
                XC2QXB4Qct_106: ;
                {
                  {
                    NI64 k_49 = IL64(0);
                    NB8 X60Qx_87 = nextRun_0_bufycwoyy1(w_1);
                    if  (X60Qx_87) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_49 = (*w_1).i_0;
                          NI64 j_49 = (*w_1).j_0;
                          NI64 si_49 = IL64(1);
                          NI64 sj_49 = IL64(0);
                          NI64 last_49 = ((NI64)(k_49 + (*w_1).n_0));
                          if  (k_49 < last_49) {
                            while  (NIM_TRUE) {
                              {
                                NF64 X60Qx_88 = unaryFloat_0_kerwu16of(IL64(11), ((NF64)xs_2[i_49]));
                                NF32 X60Qx_89 = single_1_sincritmb(X60Qx_88);
                                orow_2[k_49] = X60Qx_89;
                                i_49 = ((NI64)(i_49 + si_49));
                                j_49 = ((NI64)(j_49 + sj_49));
                                k_49 = ((NI64)(k_49 + IL64(1)));}
                              if (!(k_49 < last_49)) break;}}
                          ;
                          XC2QXB4Qlx_113: ;}
                        X60Qx_87 = nextRun_0_bufycwoyy1(w_1);
                        if (!(X60Qx_87)) break;}}
                    ;
                    XC2QXB4Qlx_111: ;}}
                goto XC2QXB4Qce_107;
                XC2QXB4Qcl_108: ;
                {
                  if  ((!((*w_1).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_117;}
                  ;
                  XC2QXB4Qcz_118: ;
                  if  ((!((*w_1).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_117;}
                  ;
                  XC2QXB4Qct_115: ;
                  {
                    {
                      NI64 k_50 = IL64(0);
                      NB8 X60Qx_90 = nextRun_0_bufycwoyy1(w_1);
                      if  (X60Qx_90) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_50 = (*w_1).i_0;
                            NI64 j_50 = (*w_1).j_0;
                            NI64 si_50 = IL64(0);
                            NI64 sj_50 = IL64(1);
                            NI64 last_50 = ((NI64)(k_50 + (*w_1).n_0));
                            if  (k_50 < last_50) {
                              while  (NIM_TRUE) {
                                {
                                  NF64 X60Qx_91 = unaryFloat_0_kerwu16of(IL64(11), ((NF64)xs_2[i_50]));
                                  NF32 X60Qx_92 = single_1_sincritmb(X60Qx_91);
                                  orow_2[k_50] = X60Qx_92;
                                  i_50 = ((NI64)(i_50 + si_50));
                                  j_50 = ((NI64)(j_50 + sj_50));
                                  k_50 = ((NI64)(k_50 + IL64(1)));}
                                if (!(k_50 < last_50)) break;}}
                            ;
                            XC2QXB4Qlx_122: ;}
                          X60Qx_90 = nextRun_0_bufycwoyy1(w_1);
                          if (!(X60Qx_90)) break;}}
                      ;
                      XC2QXB4Qlx_120: ;}}
                  goto XC2QXB4Qce_116;
                  XC2QXB4Qcl_117: ;
                  {
                    {
                      NI64 k_51 = IL64(0);
                      NB8 X60Qx_93 = nextRun_0_bufycwoyy1(w_1);
                      if  (X60Qx_93) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_51 = (*w_1).i_0;
                            NI64 j_51 = (*w_1).j_0;
                            NI64 si_51 = (*w_1).si_0;
                            NI64 sj_51 = (*w_1).sj_0;
                            NI64 last_51 = ((NI64)(k_51 + (*w_1).n_0));
                            if  (k_51 < last_51) {
                              while  (NIM_TRUE) {
                                {
                                  NF64 X60Qx_94 = unaryFloat_0_kerwu16of(IL64(11), ((NF64)xs_2[i_51]));
                                  NF32 X60Qx_95 = single_1_sincritmb(X60Qx_94);
                                  orow_2[k_51] = X60Qx_95;
                                  i_51 = ((NI64)(i_51 + si_51));
                                  j_51 = ((NI64)(j_51 + sj_51));
                                  k_51 = ((NI64)(k_51 + IL64(1)));}
                                if (!(k_51 < last_51)) break;}}
                            ;
                            XC2QXB4Qlx_127: ;}
                          X60Qx_93 = nextRun_0_bufycwoyy1(w_1);
                          if (!(X60Qx_93)) break;}}
                      ;
                      XC2QXB4Qlx_125: ;}}
                  XC2QXB4Qce_116: ;}
                XC2QXB4Qce_107: ;}
              XC2QXB4Qce_98: ;}}
          break;
          default:
          {
            {
              }}
          break;}}}
    break;
    case IL64(10):
    {
      {
        NF64* xs_3;
        {
          {
            xs_3 = (*(&(*x_1).d_00.f64_0)).first_0;
            returnLabelX60Qh_63: ;}}
        NF64* ys_3;
        {
          {
            ys_3 = (*(&(*x_1).d_00.f64_0)).first_0;
            returnLabelX60Qh_66: ;}}
        NF64* orow_3;
        {
          {
            orow_3 = (*(&(*o_1).d_00.f64_0)).first_0;
            returnLabelX60Qh_69: ;}}
        NI64 xlen_3;
        {
          {
            xlen_3 = (*(&(*x_1).d_00.f64_0)).count_0;
            returnLabelX60Qh_72: ;}}
        NI64 ylen_3;
        {
          {
            ylen_3 = (*(&(*x_1).d_00.f64_0)).count_0;
            returnLabelX60Qh_75: ;}}
        NI64 olen_3;
        {
          {
            olen_3 = (*(&(*o_1).d_00.f64_0)).count_0;
            returnLabelX60Qh_78: ;}}
        switch (op_1){
          case IL64(0):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_4 = checkWalk_0_bufycwoyy1((&(*w_1)), xlen_3, ylen_3, olen_3);
              if  (X60QcanRaise_4) {
                return X60QcanRaise_4;}
              ;
              if  ((!((*w_1).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_131;}
              ;
              XC2QXB4Qcz_132: ;
              if  ((!((*w_1).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_131;}
              ;
              XC2QXB4Qct_129: ;
              {
                {
                  NI64 k_56 = IL64(0);
                  NB8 X60Qx_96 = nextRun_0_bufycwoyy1(w_1);
                  if  (X60Qx_96) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_56 = (*w_1).i_0;
                        NI64 j_56 = (*w_1).j_0;
                        NI64 si_56 = IL64(1);
                        NI64 sj_56 = IL64(1);
                        NI64 last_56 = ((NI64)(k_56 + (*w_1).n_0));
                        if  (k_56 < last_56) {
                          while  (NIM_TRUE) {
                            {
                              NF64 X60Qx_97 = unaryFloat_0_kerwu16of(IL64(0), xs_3[i_56]);
                              orow_3[k_56] = X60Qx_97;
                              i_56 = ((NI64)(i_56 + si_56));
                              j_56 = ((NI64)(j_56 + sj_56));
                              k_56 = ((NI64)(k_56 + IL64(1)));}
                            if (!(k_56 < last_56)) break;}}
                        ;
                        XC2QXB4Qlx_136: ;}
                      X60Qx_96 = nextRun_0_bufycwoyy1(w_1);
                      if (!(X60Qx_96)) break;}}
                  ;
                  XC2QXB4Qlx_134: ;}}
              goto XC2QXB4Qce_130;
              XC2QXB4Qcl_131: ;
              {
                if  ((!((*w_1).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_140;}
                ;
                XC2QXB4Qcz_141: ;
                if  ((!((*w_1).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_140;}
                ;
                XC2QXB4Qct_138: ;
                {
                  {
                    NI64 k_57 = IL64(0);
                    NB8 X60Qx_98 = nextRun_0_bufycwoyy1(w_1);
                    if  (X60Qx_98) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_57 = (*w_1).i_0;
                          NI64 j_57 = (*w_1).j_0;
                          NI64 si_57 = IL64(1);
                          NI64 sj_57 = IL64(0);
                          NI64 last_57 = ((NI64)(k_57 + (*w_1).n_0));
                          if  (k_57 < last_57) {
                            while  (NIM_TRUE) {
                              {
                                NF64 X60Qx_99 = unaryFloat_0_kerwu16of(IL64(0), xs_3[i_57]);
                                orow_3[k_57] = X60Qx_99;
                                i_57 = ((NI64)(i_57 + si_57));
                                j_57 = ((NI64)(j_57 + sj_57));
                                k_57 = ((NI64)(k_57 + IL64(1)));}
                              if (!(k_57 < last_57)) break;}}
                          ;
                          XC2QXB4Qlx_145: ;}
                        X60Qx_98 = nextRun_0_bufycwoyy1(w_1);
                        if (!(X60Qx_98)) break;}}
                    ;
                    XC2QXB4Qlx_143: ;}}
                goto XC2QXB4Qce_139;
                XC2QXB4Qcl_140: ;
                {
                  if  ((!((*w_1).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_149;}
                  ;
                  XC2QXB4Qcz_150: ;
                  if  ((!((*w_1).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_149;}
                  ;
                  XC2QXB4Qct_147: ;
                  {
                    {
                      NI64 k_58 = IL64(0);
                      NB8 X60Qx_100 = nextRun_0_bufycwoyy1(w_1);
                      if  (X60Qx_100) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_58 = (*w_1).i_0;
                            NI64 j_58 = (*w_1).j_0;
                            NI64 si_58 = IL64(0);
                            NI64 sj_58 = IL64(1);
                            NI64 last_58 = ((NI64)(k_58 + (*w_1).n_0));
                            if  (k_58 < last_58) {
                              while  (NIM_TRUE) {
                                {
                                  NF64 X60Qx_101 = unaryFloat_0_kerwu16of(IL64(0), xs_3[i_58]);
                                  orow_3[k_58] = X60Qx_101;
                                  i_58 = ((NI64)(i_58 + si_58));
                                  j_58 = ((NI64)(j_58 + sj_58));
                                  k_58 = ((NI64)(k_58 + IL64(1)));}
                                if (!(k_58 < last_58)) break;}}
                            ;
                            XC2QXB4Qlx_154: ;}
                          X60Qx_100 = nextRun_0_bufycwoyy1(w_1);
                          if (!(X60Qx_100)) break;}}
                      ;
                      XC2QXB4Qlx_152: ;}}
                  goto XC2QXB4Qce_148;
                  XC2QXB4Qcl_149: ;
                  {
                    {
                      NI64 k_59 = IL64(0);
                      NB8 X60Qx_102 = nextRun_0_bufycwoyy1(w_1);
                      if  (X60Qx_102) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_59 = (*w_1).i_0;
                            NI64 j_59 = (*w_1).j_0;
                            NI64 si_59 = (*w_1).si_0;
                            NI64 sj_59 = (*w_1).sj_0;
                            NI64 last_59 = ((NI64)(k_59 + (*w_1).n_0));
                            if  (k_59 < last_59) {
                              while  (NIM_TRUE) {
                                {
                                  NF64 X60Qx_103 = unaryFloat_0_kerwu16of(IL64(0), xs_3[i_59]);
                                  orow_3[k_59] = X60Qx_103;
                                  i_59 = ((NI64)(i_59 + si_59));
                                  j_59 = ((NI64)(j_59 + sj_59));
                                  k_59 = ((NI64)(k_59 + IL64(1)));}
                                if (!(k_59 < last_59)) break;}}
                            ;
                            XC2QXB4Qlx_159: ;}
                          X60Qx_102 = nextRun_0_bufycwoyy1(w_1);
                          if (!(X60Qx_102)) break;}}
                      ;
                      XC2QXB4Qlx_157: ;}}
                  XC2QXB4Qce_148: ;}
                XC2QXB4Qce_139: ;}
              XC2QXB4Qce_130: ;}}
          break;
          case IL64(1):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_5 = checkWalk_0_bufycwoyy1((&(*w_1)), xlen_3, ylen_3, olen_3);
              if  (X60QcanRaise_5) {
                return X60QcanRaise_5;}
              ;
              if  ((!((*w_1).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_163;}
              ;
              XC2QXB4Qcz_164: ;
              if  ((!((*w_1).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_163;}
              ;
              XC2QXB4Qct_161: ;
              {
                {
                  NI64 k_60 = IL64(0);
                  NB8 X60Qx_104 = nextRun_0_bufycwoyy1(w_1);
                  if  (X60Qx_104) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_60 = (*w_1).i_0;
                        NI64 j_60 = (*w_1).j_0;
                        NI64 si_60 = IL64(1);
                        NI64 sj_60 = IL64(1);
                        NI64 last_60 = ((NI64)(k_60 + (*w_1).n_0));
                        if  (k_60 < last_60) {
                          while  (NIM_TRUE) {
                            {
                              NF64 X60Qx_105 = unaryFloat_0_kerwu16of(IL64(1), xs_3[i_60]);
                              orow_3[k_60] = X60Qx_105;
                              i_60 = ((NI64)(i_60 + si_60));
                              j_60 = ((NI64)(j_60 + sj_60));
                              k_60 = ((NI64)(k_60 + IL64(1)));}
                            if (!(k_60 < last_60)) break;}}
                        ;
                        XC2QXB4Qlx_168: ;}
                      X60Qx_104 = nextRun_0_bufycwoyy1(w_1);
                      if (!(X60Qx_104)) break;}}
                  ;
                  XC2QXB4Qlx_166: ;}}
              goto XC2QXB4Qce_162;
              XC2QXB4Qcl_163: ;
              {
                if  ((!((*w_1).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_172;}
                ;
                XC2QXB4Qcz_173: ;
                if  ((!((*w_1).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_172;}
                ;
                XC2QXB4Qct_170: ;
                {
                  {
                    NI64 k_61 = IL64(0);
                    NB8 X60Qx_106 = nextRun_0_bufycwoyy1(w_1);
                    if  (X60Qx_106) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_61 = (*w_1).i_0;
                          NI64 j_61 = (*w_1).j_0;
                          NI64 si_61 = IL64(1);
                          NI64 sj_61 = IL64(0);
                          NI64 last_61 = ((NI64)(k_61 + (*w_1).n_0));
                          if  (k_61 < last_61) {
                            while  (NIM_TRUE) {
                              {
                                NF64 X60Qx_107 = unaryFloat_0_kerwu16of(IL64(1), xs_3[i_61]);
                                orow_3[k_61] = X60Qx_107;
                                i_61 = ((NI64)(i_61 + si_61));
                                j_61 = ((NI64)(j_61 + sj_61));
                                k_61 = ((NI64)(k_61 + IL64(1)));}
                              if (!(k_61 < last_61)) break;}}
                          ;
                          XC2QXB4Qlx_177: ;}
                        X60Qx_106 = nextRun_0_bufycwoyy1(w_1);
                        if (!(X60Qx_106)) break;}}
                    ;
                    XC2QXB4Qlx_175: ;}}
                goto XC2QXB4Qce_171;
                XC2QXB4Qcl_172: ;
                {
                  if  ((!((*w_1).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_181;}
                  ;
                  XC2QXB4Qcz_182: ;
                  if  ((!((*w_1).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_181;}
                  ;
                  XC2QXB4Qct_179: ;
                  {
                    {
                      NI64 k_62 = IL64(0);
                      NB8 X60Qx_108 = nextRun_0_bufycwoyy1(w_1);
                      if  (X60Qx_108) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_62 = (*w_1).i_0;
                            NI64 j_62 = (*w_1).j_0;
                            NI64 si_62 = IL64(0);
                            NI64 sj_62 = IL64(1);
                            NI64 last_62 = ((NI64)(k_62 + (*w_1).n_0));
                            if  (k_62 < last_62) {
                              while  (NIM_TRUE) {
                                {
                                  NF64 X60Qx_109 = unaryFloat_0_kerwu16of(IL64(1), xs_3[i_62]);
                                  orow_3[k_62] = X60Qx_109;
                                  i_62 = ((NI64)(i_62 + si_62));
                                  j_62 = ((NI64)(j_62 + sj_62));
                                  k_62 = ((NI64)(k_62 + IL64(1)));}
                                if (!(k_62 < last_62)) break;}}
                            ;
                            XC2QXB4Qlx_186: ;}
                          X60Qx_108 = nextRun_0_bufycwoyy1(w_1);
                          if (!(X60Qx_108)) break;}}
                      ;
                      XC2QXB4Qlx_184: ;}}
                  goto XC2QXB4Qce_180;
                  XC2QXB4Qcl_181: ;
                  {
                    {
                      NI64 k_63 = IL64(0);
                      NB8 X60Qx_110 = nextRun_0_bufycwoyy1(w_1);
                      if  (X60Qx_110) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_63 = (*w_1).i_0;
                            NI64 j_63 = (*w_1).j_0;
                            NI64 si_63 = (*w_1).si_0;
                            NI64 sj_63 = (*w_1).sj_0;
                            NI64 last_63 = ((NI64)(k_63 + (*w_1).n_0));
                            if  (k_63 < last_63) {
                              while  (NIM_TRUE) {
                                {
                                  NF64 X60Qx_111 = unaryFloat_0_kerwu16of(IL64(1), xs_3[i_63]);
                                  orow_3[k_63] = X60Qx_111;
                                  i_63 = ((NI64)(i_63 + si_63));
                                  j_63 = ((NI64)(j_63 + sj_63));
                                  k_63 = ((NI64)(k_63 + IL64(1)));}
                                if (!(k_63 < last_63)) break;}}
                            ;
                            XC2QXB4Qlx_191: ;}
                          X60Qx_110 = nextRun_0_bufycwoyy1(w_1);
                          if (!(X60Qx_110)) break;}}
                      ;
                      XC2QXB4Qlx_189: ;}}
                  XC2QXB4Qce_180: ;}
                XC2QXB4Qce_171: ;}
              XC2QXB4Qce_162: ;}}
          break;
          case IL64(2):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_6 = checkWalk_0_bufycwoyy1((&(*w_1)), xlen_3, ylen_3, olen_3);
              if  (X60QcanRaise_6) {
                return X60QcanRaise_6;}
              ;
              if  ((!((*w_1).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_195;}
              ;
              XC2QXB4Qcz_196: ;
              if  ((!((*w_1).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_195;}
              ;
              XC2QXB4Qct_193: ;
              {
                {
                  NI64 k_64 = IL64(0);
                  NB8 X60Qx_112 = nextRun_0_bufycwoyy1(w_1);
                  if  (X60Qx_112) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_64 = (*w_1).i_0;
                        NI64 j_64 = (*w_1).j_0;
                        NI64 si_64 = IL64(1);
                        NI64 sj_64 = IL64(1);
                        NI64 last_64 = ((NI64)(k_64 + (*w_1).n_0));
                        if  (k_64 < last_64) {
                          while  (NIM_TRUE) {
                            {
                              NF64 X60Qx_113 = unaryFloat_0_kerwu16of(IL64(2), xs_3[i_64]);
                              orow_3[k_64] = X60Qx_113;
                              i_64 = ((NI64)(i_64 + si_64));
                              j_64 = ((NI64)(j_64 + sj_64));
                              k_64 = ((NI64)(k_64 + IL64(1)));}
                            if (!(k_64 < last_64)) break;}}
                        ;
                        XC2QXB4Qlx_200: ;}
                      X60Qx_112 = nextRun_0_bufycwoyy1(w_1);
                      if (!(X60Qx_112)) break;}}
                  ;
                  XC2QXB4Qlx_198: ;}}
              goto XC2QXB4Qce_194;
              XC2QXB4Qcl_195: ;
              {
                if  ((!((*w_1).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_204;}
                ;
                XC2QXB4Qcz_205: ;
                if  ((!((*w_1).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_204;}
                ;
                XC2QXB4Qct_202: ;
                {
                  {
                    NI64 k_65 = IL64(0);
                    NB8 X60Qx_114 = nextRun_0_bufycwoyy1(w_1);
                    if  (X60Qx_114) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_65 = (*w_1).i_0;
                          NI64 j_65 = (*w_1).j_0;
                          NI64 si_65 = IL64(1);
                          NI64 sj_65 = IL64(0);
                          NI64 last_65 = ((NI64)(k_65 + (*w_1).n_0));
                          if  (k_65 < last_65) {
                            while  (NIM_TRUE) {
                              {
                                NF64 X60Qx_115 = unaryFloat_0_kerwu16of(IL64(2), xs_3[i_65]);
                                orow_3[k_65] = X60Qx_115;
                                i_65 = ((NI64)(i_65 + si_65));
                                j_65 = ((NI64)(j_65 + sj_65));
                                k_65 = ((NI64)(k_65 + IL64(1)));}
                              if (!(k_65 < last_65)) break;}}
                          ;
                          XC2QXB4Qlx_209: ;}
                        X60Qx_114 = nextRun_0_bufycwoyy1(w_1);
                        if (!(X60Qx_114)) break;}}
                    ;
                    XC2QXB4Qlx_207: ;}}
                goto XC2QXB4Qce_203;
                XC2QXB4Qcl_204: ;
                {
                  if  ((!((*w_1).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_213;}
                  ;
                  XC2QXB4Qcz_214: ;
                  if  ((!((*w_1).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_213;}
                  ;
                  XC2QXB4Qct_211: ;
                  {
                    {
                      NI64 k_66 = IL64(0);
                      NB8 X60Qx_116 = nextRun_0_bufycwoyy1(w_1);
                      if  (X60Qx_116) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_66 = (*w_1).i_0;
                            NI64 j_66 = (*w_1).j_0;
                            NI64 si_66 = IL64(0);
                            NI64 sj_66 = IL64(1);
                            NI64 last_66 = ((NI64)(k_66 + (*w_1).n_0));
                            if  (k_66 < last_66) {
                              while  (NIM_TRUE) {
                                {
                                  NF64 X60Qx_117 = unaryFloat_0_kerwu16of(IL64(2), xs_3[i_66]);
                                  orow_3[k_66] = X60Qx_117;
                                  i_66 = ((NI64)(i_66 + si_66));
                                  j_66 = ((NI64)(j_66 + sj_66));
                                  k_66 = ((NI64)(k_66 + IL64(1)));}
                                if (!(k_66 < last_66)) break;}}
                            ;
                            XC2QXB4Qlx_218: ;}
                          X60Qx_116 = nextRun_0_bufycwoyy1(w_1);
                          if (!(X60Qx_116)) break;}}
                      ;
                      XC2QXB4Qlx_216: ;}}
                  goto XC2QXB4Qce_212;
                  XC2QXB4Qcl_213: ;
                  {
                    {
                      NI64 k_67 = IL64(0);
                      NB8 X60Qx_118 = nextRun_0_bufycwoyy1(w_1);
                      if  (X60Qx_118) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_67 = (*w_1).i_0;
                            NI64 j_67 = (*w_1).j_0;
                            NI64 si_67 = (*w_1).si_0;
                            NI64 sj_67 = (*w_1).sj_0;
                            NI64 last_67 = ((NI64)(k_67 + (*w_1).n_0));
                            if  (k_67 < last_67) {
                              while  (NIM_TRUE) {
                                {
                                  NF64 X60Qx_119 = unaryFloat_0_kerwu16of(IL64(2), xs_3[i_67]);
                                  orow_3[k_67] = X60Qx_119;
                                  i_67 = ((NI64)(i_67 + si_67));
                                  j_67 = ((NI64)(j_67 + sj_67));
                                  k_67 = ((NI64)(k_67 + IL64(1)));}
                                if (!(k_67 < last_67)) break;}}
                            ;
                            XC2QXB4Qlx_223: ;}
                          X60Qx_118 = nextRun_0_bufycwoyy1(w_1);
                          if (!(X60Qx_118)) break;}}
                      ;
                      XC2QXB4Qlx_221: ;}}
                  XC2QXB4Qce_212: ;}
                XC2QXB4Qce_203: ;}
              XC2QXB4Qce_194: ;}}
          break;
          case IL64(11):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_7 = checkWalk_0_bufycwoyy1((&(*w_1)), xlen_3, ylen_3, olen_3);
              if  (X60QcanRaise_7) {
                return X60QcanRaise_7;}
              ;
              if  ((!((*w_1).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_227;}
              ;
              XC2QXB4Qcz_228: ;
              if  ((!((*w_1).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_227;}
              ;
              XC2QXB4Qct_225: ;
              {
                {
                  NI64 k_68 = IL64(0);
                  NB8 X60Qx_120 = nextRun_0_bufycwoyy1(w_1);
                  if  (X60Qx_120) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_68 = (*w_1).i_0;
                        NI64 j_68 = (*w_1).j_0;
                        NI64 si_68 = IL64(1);
                        NI64 sj_68 = IL64(1);
                        NI64 last_68 = ((NI64)(k_68 + (*w_1).n_0));
                        if  (k_68 < last_68) {
                          while  (NIM_TRUE) {
                            {
                              NF64 X60Qx_121 = unaryFloat_0_kerwu16of(IL64(11), xs_3[i_68]);
                              orow_3[k_68] = X60Qx_121;
                              i_68 = ((NI64)(i_68 + si_68));
                              j_68 = ((NI64)(j_68 + sj_68));
                              k_68 = ((NI64)(k_68 + IL64(1)));}
                            if (!(k_68 < last_68)) break;}}
                        ;
                        XC2QXB4Qlx_232: ;}
                      X60Qx_120 = nextRun_0_bufycwoyy1(w_1);
                      if (!(X60Qx_120)) break;}}
                  ;
                  XC2QXB4Qlx_230: ;}}
              goto XC2QXB4Qce_226;
              XC2QXB4Qcl_227: ;
              {
                if  ((!((*w_1).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_236;}
                ;
                XC2QXB4Qcz_237: ;
                if  ((!((*w_1).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_236;}
                ;
                XC2QXB4Qct_234: ;
                {
                  {
                    NI64 k_69 = IL64(0);
                    NB8 X60Qx_122 = nextRun_0_bufycwoyy1(w_1);
                    if  (X60Qx_122) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_69 = (*w_1).i_0;
                          NI64 j_69 = (*w_1).j_0;
                          NI64 si_69 = IL64(1);
                          NI64 sj_69 = IL64(0);
                          NI64 last_69 = ((NI64)(k_69 + (*w_1).n_0));
                          if  (k_69 < last_69) {
                            while  (NIM_TRUE) {
                              {
                                NF64 X60Qx_123 = unaryFloat_0_kerwu16of(IL64(11), xs_3[i_69]);
                                orow_3[k_69] = X60Qx_123;
                                i_69 = ((NI64)(i_69 + si_69));
                                j_69 = ((NI64)(j_69 + sj_69));
                                k_69 = ((NI64)(k_69 + IL64(1)));}
                              if (!(k_69 < last_69)) break;}}
                          ;
                          XC2QXB4Qlx_241: ;}
                        X60Qx_122 = nextRun_0_bufycwoyy1(w_1);
                        if (!(X60Qx_122)) break;}}
                    ;
                    XC2QXB4Qlx_239: ;}}
                goto XC2QXB4Qce_235;
                XC2QXB4Qcl_236: ;
                {
                  if  ((!((*w_1).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_245;}
                  ;
                  XC2QXB4Qcz_246: ;
                  if  ((!((*w_1).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_245;}
                  ;
                  XC2QXB4Qct_243: ;
                  {
                    {
                      NI64 k_70 = IL64(0);
                      NB8 X60Qx_124 = nextRun_0_bufycwoyy1(w_1);
                      if  (X60Qx_124) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_70 = (*w_1).i_0;
                            NI64 j_70 = (*w_1).j_0;
                            NI64 si_70 = IL64(0);
                            NI64 sj_70 = IL64(1);
                            NI64 last_70 = ((NI64)(k_70 + (*w_1).n_0));
                            if  (k_70 < last_70) {
                              while  (NIM_TRUE) {
                                {
                                  NF64 X60Qx_125 = unaryFloat_0_kerwu16of(IL64(11), xs_3[i_70]);
                                  orow_3[k_70] = X60Qx_125;
                                  i_70 = ((NI64)(i_70 + si_70));
                                  j_70 = ((NI64)(j_70 + sj_70));
                                  k_70 = ((NI64)(k_70 + IL64(1)));}
                                if (!(k_70 < last_70)) break;}}
                            ;
                            XC2QXB4Qlx_250: ;}
                          X60Qx_124 = nextRun_0_bufycwoyy1(w_1);
                          if (!(X60Qx_124)) break;}}
                      ;
                      XC2QXB4Qlx_248: ;}}
                  goto XC2QXB4Qce_244;
                  XC2QXB4Qcl_245: ;
                  {
                    {
                      NI64 k_71 = IL64(0);
                      NB8 X60Qx_126 = nextRun_0_bufycwoyy1(w_1);
                      if  (X60Qx_126) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_71 = (*w_1).i_0;
                            NI64 j_71 = (*w_1).j_0;
                            NI64 si_71 = (*w_1).si_0;
                            NI64 sj_71 = (*w_1).sj_0;
                            NI64 last_71 = ((NI64)(k_71 + (*w_1).n_0));
                            if  (k_71 < last_71) {
                              while  (NIM_TRUE) {
                                {
                                  NF64 X60Qx_127 = unaryFloat_0_kerwu16of(IL64(11), xs_3[i_71]);
                                  orow_3[k_71] = X60Qx_127;
                                  i_71 = ((NI64)(i_71 + si_71));
                                  j_71 = ((NI64)(j_71 + sj_71));
                                  k_71 = ((NI64)(k_71 + IL64(1)));}
                                if (!(k_71 < last_71)) break;}}
                            ;
                            XC2QXB4Qlx_255: ;}
                          X60Qx_126 = nextRun_0_bufycwoyy1(w_1);
                          if (!(X60Qx_126)) break;}}
                      ;
                      XC2QXB4Qlx_253: ;}}
                  XC2QXB4Qce_244: ;}
                XC2QXB4Qce_235: ;}
              XC2QXB4Qce_226: ;}}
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
ErrorCode_0_sysvq0asl floatFunction_0_funwde0u4(UnaryOp_0_opsouyxpu op_2, Walk_0_bufycwoyy1* w_2, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* x_2, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* o_2){
  switch ((*x_2).d_00.dtype_0){
    case IL64(9):
    {
      {
        NF32* xs_4;
        {
          {
            xs_4 = (*(&(*x_2).d_00.f32_0)).first_0;
            returnLabelX60Qh_81: ;}}
        NF32* ys_4;
        {
          {
            ys_4 = (*(&(*x_2).d_00.f32_0)).first_0;
            returnLabelX60Qh_84: ;}}
        NF32* orow_4;
        {
          {
            orow_4 = (*(&(*o_2).d_00.f32_0)).first_0;
            returnLabelX60Qh_87: ;}}
        NI64 xlen_4;
        {
          {
            xlen_4 = (*(&(*x_2).d_00.f32_0)).count_0;
            returnLabelX60Qh_90: ;}}
        NI64 ylen_4;
        {
          {
            ylen_4 = (*(&(*x_2).d_00.f32_0)).count_0;
            returnLabelX60Qh_93: ;}}
        NI64 olen_4;
        {
          {
            olen_4 = (*(&(*o_2).d_00.f32_0)).count_0;
            returnLabelX60Qh_96: ;}}
        switch (op_2){
          case IL64(3):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_0 = checkWalk_0_bufycwoyy1((&(*w_2)), xlen_4, ylen_4, olen_4);
              if  (X60QcanRaise_0) {
                return X60QcanRaise_0;}
              ;
              {
                NI64 k_73 = IL64(0);
                NB8 X60Qx_128 = nextRun_0_bufycwoyy1(w_2);
                if  (X60Qx_128) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_73 = (*w_2).i_0;
                      NI64 j_73 = (*w_2).j_0;
                      NI64 si_73 = (*w_2).si_0;
                      NI64 sj_73 = (*w_2).sj_0;
                      NI64 last_73 = ((NI64)(k_73 + (*w_2).n_0));
                      if  (k_73 < last_73) {
                        while  (NIM_TRUE) {
                          {
                            NF64 X60Qx_129 = unaryFloat_0_kerwu16of(IL64(3), ((NF64)xs_4[i_73]));
                            NF32 X60Qx_130 = single_1_sincritmb(X60Qx_129);
                            orow_4[k_73] = X60Qx_130;
                            i_73 = ((NI64)(i_73 + si_73));
                            j_73 = ((NI64)(j_73 + sj_73));
                            k_73 = ((NI64)(k_73 + IL64(1)));}
                          if (!(k_73 < last_73)) break;}}
                      ;
                      XC2QXB4Qlx_4: ;}
                    X60Qx_128 = nextRun_0_bufycwoyy1(w_2);
                    if (!(X60Qx_128)) break;}}
                ;
                XC2QXB4Qlx_2: ;}}}
          break;
          case IL64(4):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_1 = checkWalk_0_bufycwoyy1((&(*w_2)), xlen_4, ylen_4, olen_4);
              if  (X60QcanRaise_1) {
                return X60QcanRaise_1;}
              ;
              {
                NI64 k_74 = IL64(0);
                NB8 X60Qx_131 = nextRun_0_bufycwoyy1(w_2);
                if  (X60Qx_131) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_74 = (*w_2).i_0;
                      NI64 j_74 = (*w_2).j_0;
                      NI64 si_74 = (*w_2).si_0;
                      NI64 sj_74 = (*w_2).sj_0;
                      NI64 last_74 = ((NI64)(k_74 + (*w_2).n_0));
                      if  (k_74 < last_74) {
                        while  (NIM_TRUE) {
                          {
                            NF64 X60Qx_132 = unaryFloat_0_kerwu16of(IL64(4), ((NF64)xs_4[i_74]));
                            NF32 X60Qx_133 = single_1_sincritmb(X60Qx_132);
                            orow_4[k_74] = X60Qx_133;
                            i_74 = ((NI64)(i_74 + si_74));
                            j_74 = ((NI64)(j_74 + sj_74));
                            k_74 = ((NI64)(k_74 + IL64(1)));}
                          if (!(k_74 < last_74)) break;}}
                      ;
                      XC2QXB4Qlx_9: ;}
                    X60Qx_131 = nextRun_0_bufycwoyy1(w_2);
                    if (!(X60Qx_131)) break;}}
                ;
                XC2QXB4Qlx_7: ;}}}
          break;
          case IL64(5):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_2 = checkWalk_0_bufycwoyy1((&(*w_2)), xlen_4, ylen_4, olen_4);
              if  (X60QcanRaise_2) {
                return X60QcanRaise_2;}
              ;
              {
                NI64 k_75 = IL64(0);
                NB8 X60Qx_134 = nextRun_0_bufycwoyy1(w_2);
                if  (X60Qx_134) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_75 = (*w_2).i_0;
                      NI64 j_75 = (*w_2).j_0;
                      NI64 si_75 = (*w_2).si_0;
                      NI64 sj_75 = (*w_2).sj_0;
                      NI64 last_75 = ((NI64)(k_75 + (*w_2).n_0));
                      if  (k_75 < last_75) {
                        while  (NIM_TRUE) {
                          {
                            NF64 X60Qx_135 = unaryFloat_0_kerwu16of(IL64(5), ((NF64)xs_4[i_75]));
                            NF32 X60Qx_136 = single_1_sincritmb(X60Qx_135);
                            orow_4[k_75] = X60Qx_136;
                            i_75 = ((NI64)(i_75 + si_75));
                            j_75 = ((NI64)(j_75 + sj_75));
                            k_75 = ((NI64)(k_75 + IL64(1)));}
                          if (!(k_75 < last_75)) break;}}
                      ;
                      XC2QXB4Qlx_14: ;}
                    X60Qx_134 = nextRun_0_bufycwoyy1(w_2);
                    if (!(X60Qx_134)) break;}}
                ;
                XC2QXB4Qlx_12: ;}}}
          break;
          case IL64(6):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_3 = checkWalk_0_bufycwoyy1((&(*w_2)), xlen_4, ylen_4, olen_4);
              if  (X60QcanRaise_3) {
                return X60QcanRaise_3;}
              ;
              {
                NI64 k_76 = IL64(0);
                NB8 X60Qx_137 = nextRun_0_bufycwoyy1(w_2);
                if  (X60Qx_137) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_76 = (*w_2).i_0;
                      NI64 j_76 = (*w_2).j_0;
                      NI64 si_76 = (*w_2).si_0;
                      NI64 sj_76 = (*w_2).sj_0;
                      NI64 last_76 = ((NI64)(k_76 + (*w_2).n_0));
                      if  (k_76 < last_76) {
                        while  (NIM_TRUE) {
                          {
                            NF64 X60Qx_138 = unaryFloat_0_kerwu16of(IL64(6), ((NF64)xs_4[i_76]));
                            NF32 X60Qx_139 = single_1_sincritmb(X60Qx_138);
                            orow_4[k_76] = X60Qx_139;
                            i_76 = ((NI64)(i_76 + si_76));
                            j_76 = ((NI64)(j_76 + sj_76));
                            k_76 = ((NI64)(k_76 + IL64(1)));}
                          if (!(k_76 < last_76)) break;}}
                      ;
                      XC2QXB4Qlx_19: ;}
                    X60Qx_137 = nextRun_0_bufycwoyy1(w_2);
                    if (!(X60Qx_137)) break;}}
                ;
                XC2QXB4Qlx_17: ;}}}
          break;
          case IL64(7):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_4 = checkWalk_0_bufycwoyy1((&(*w_2)), xlen_4, ylen_4, olen_4);
              if  (X60QcanRaise_4) {
                return X60QcanRaise_4;}
              ;
              {
                NI64 k_77 = IL64(0);
                NB8 X60Qx_140 = nextRun_0_bufycwoyy1(w_2);
                if  (X60Qx_140) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_77 = (*w_2).i_0;
                      NI64 j_77 = (*w_2).j_0;
                      NI64 si_77 = (*w_2).si_0;
                      NI64 sj_77 = (*w_2).sj_0;
                      NI64 last_77 = ((NI64)(k_77 + (*w_2).n_0));
                      if  (k_77 < last_77) {
                        while  (NIM_TRUE) {
                          {
                            NF64 X60Qx_141 = unaryFloat_0_kerwu16of(IL64(7), ((NF64)xs_4[i_77]));
                            NF32 X60Qx_142 = single_1_sincritmb(X60Qx_141);
                            orow_4[k_77] = X60Qx_142;
                            i_77 = ((NI64)(i_77 + si_77));
                            j_77 = ((NI64)(j_77 + sj_77));
                            k_77 = ((NI64)(k_77 + IL64(1)));}
                          if (!(k_77 < last_77)) break;}}
                      ;
                      XC2QXB4Qlx_24: ;}
                    X60Qx_140 = nextRun_0_bufycwoyy1(w_2);
                    if (!(X60Qx_140)) break;}}
                ;
                XC2QXB4Qlx_22: ;}}}
          break;
          case IL64(8):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_5 = checkWalk_0_bufycwoyy1((&(*w_2)), xlen_4, ylen_4, olen_4);
              if  (X60QcanRaise_5) {
                return X60QcanRaise_5;}
              ;
              {
                NI64 k_78 = IL64(0);
                NB8 X60Qx_143 = nextRun_0_bufycwoyy1(w_2);
                if  (X60Qx_143) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_78 = (*w_2).i_0;
                      NI64 j_78 = (*w_2).j_0;
                      NI64 si_78 = (*w_2).si_0;
                      NI64 sj_78 = (*w_2).sj_0;
                      NI64 last_78 = ((NI64)(k_78 + (*w_2).n_0));
                      if  (k_78 < last_78) {
                        while  (NIM_TRUE) {
                          {
                            NF64 X60Qx_144 = unaryFloat_0_kerwu16of(IL64(8), ((NF64)xs_4[i_78]));
                            NF32 X60Qx_145 = single_1_sincritmb(X60Qx_144);
                            orow_4[k_78] = X60Qx_145;
                            i_78 = ((NI64)(i_78 + si_78));
                            j_78 = ((NI64)(j_78 + sj_78));
                            k_78 = ((NI64)(k_78 + IL64(1)));}
                          if (!(k_78 < last_78)) break;}}
                      ;
                      XC2QXB4Qlx_29: ;}
                    X60Qx_143 = nextRun_0_bufycwoyy1(w_2);
                    if (!(X60Qx_143)) break;}}
                ;
                XC2QXB4Qlx_27: ;}}}
          break;
          case IL64(9):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_6 = checkWalk_0_bufycwoyy1((&(*w_2)), xlen_4, ylen_4, olen_4);
              if  (X60QcanRaise_6) {
                return X60QcanRaise_6;}
              ;
              {
                NI64 k_79 = IL64(0);
                NB8 X60Qx_146 = nextRun_0_bufycwoyy1(w_2);
                if  (X60Qx_146) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_79 = (*w_2).i_0;
                      NI64 j_79 = (*w_2).j_0;
                      NI64 si_79 = (*w_2).si_0;
                      NI64 sj_79 = (*w_2).sj_0;
                      NI64 last_79 = ((NI64)(k_79 + (*w_2).n_0));
                      if  (k_79 < last_79) {
                        while  (NIM_TRUE) {
                          {
                            NF64 X60Qx_147 = unaryFloat_0_kerwu16of(IL64(9), ((NF64)xs_4[i_79]));
                            NF32 X60Qx_148 = single_1_sincritmb(X60Qx_147);
                            orow_4[k_79] = X60Qx_148;
                            i_79 = ((NI64)(i_79 + si_79));
                            j_79 = ((NI64)(j_79 + sj_79));
                            k_79 = ((NI64)(k_79 + IL64(1)));}
                          if (!(k_79 < last_79)) break;}}
                      ;
                      XC2QXB4Qlx_34: ;}
                    X60Qx_146 = nextRun_0_bufycwoyy1(w_2);
                    if (!(X60Qx_146)) break;}}
                ;
                XC2QXB4Qlx_32: ;}}}
          break;
          default:
          {
            {
              }}
          break;}}}
    break;
    case IL64(10):
    {
      {
        NF64* xs_5;
        {
          {
            xs_5 = (*(&(*x_2).d_00.f64_0)).first_0;
            returnLabelX60Qh_99: ;}}
        NF64* ys_5;
        {
          {
            ys_5 = (*(&(*x_2).d_00.f64_0)).first_0;
            returnLabelX60Qh_102: ;}}
        NF64* orow_5;
        {
          {
            orow_5 = (*(&(*o_2).d_00.f64_0)).first_0;
            returnLabelX60Qh_105: ;}}
        NI64 xlen_5;
        {
          {
            xlen_5 = (*(&(*x_2).d_00.f64_0)).count_0;
            returnLabelX60Qh_108: ;}}
        NI64 ylen_5;
        {
          {
            ylen_5 = (*(&(*x_2).d_00.f64_0)).count_0;
            returnLabelX60Qh_111: ;}}
        NI64 olen_5;
        {
          {
            olen_5 = (*(&(*o_2).d_00.f64_0)).count_0;
            returnLabelX60Qh_114: ;}}
        switch (op_2){
          case IL64(3):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_7 = checkWalk_0_bufycwoyy1((&(*w_2)), xlen_5, ylen_5, olen_5);
              if  (X60QcanRaise_7) {
                return X60QcanRaise_7;}
              ;
              {
                NI64 k_81 = IL64(0);
                NB8 X60Qx_149 = nextRun_0_bufycwoyy1(w_2);
                if  (X60Qx_149) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_81 = (*w_2).i_0;
                      NI64 j_81 = (*w_2).j_0;
                      NI64 si_81 = (*w_2).si_0;
                      NI64 sj_81 = (*w_2).sj_0;
                      NI64 last_81 = ((NI64)(k_81 + (*w_2).n_0));
                      if  (k_81 < last_81) {
                        while  (NIM_TRUE) {
                          {
                            NF64 X60Qx_150 = unaryFloat_0_kerwu16of(IL64(3), xs_5[i_81]);
                            orow_5[k_81] = X60Qx_150;
                            i_81 = ((NI64)(i_81 + si_81));
                            j_81 = ((NI64)(j_81 + sj_81));
                            k_81 = ((NI64)(k_81 + IL64(1)));}
                          if (!(k_81 < last_81)) break;}}
                      ;
                      XC2QXB4Qlx_39: ;}
                    X60Qx_149 = nextRun_0_bufycwoyy1(w_2);
                    if (!(X60Qx_149)) break;}}
                ;
                XC2QXB4Qlx_37: ;}}}
          break;
          case IL64(4):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_8 = checkWalk_0_bufycwoyy1((&(*w_2)), xlen_5, ylen_5, olen_5);
              if  (X60QcanRaise_8) {
                return X60QcanRaise_8;}
              ;
              {
                NI64 k_82 = IL64(0);
                NB8 X60Qx_151 = nextRun_0_bufycwoyy1(w_2);
                if  (X60Qx_151) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_82 = (*w_2).i_0;
                      NI64 j_82 = (*w_2).j_0;
                      NI64 si_82 = (*w_2).si_0;
                      NI64 sj_82 = (*w_2).sj_0;
                      NI64 last_82 = ((NI64)(k_82 + (*w_2).n_0));
                      if  (k_82 < last_82) {
                        while  (NIM_TRUE) {
                          {
                            NF64 X60Qx_152 = unaryFloat_0_kerwu16of(IL64(4), xs_5[i_82]);
                            orow_5[k_82] = X60Qx_152;
                            i_82 = ((NI64)(i_82 + si_82));
                            j_82 = ((NI64)(j_82 + sj_82));
                            k_82 = ((NI64)(k_82 + IL64(1)));}
                          if (!(k_82 < last_82)) break;}}
                      ;
                      XC2QXB4Qlx_44: ;}
                    X60Qx_151 = nextRun_0_bufycwoyy1(w_2);
                    if (!(X60Qx_151)) break;}}
                ;
                XC2QXB4Qlx_42: ;}}}
          break;
          case IL64(5):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_9 = checkWalk_0_bufycwoyy1((&(*w_2)), xlen_5, ylen_5, olen_5);
              if  (X60QcanRaise_9) {
                return X60QcanRaise_9;}
              ;
              {
                NI64 k_83 = IL64(0);
                NB8 X60Qx_153 = nextRun_0_bufycwoyy1(w_2);
                if  (X60Qx_153) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_83 = (*w_2).i_0;
                      NI64 j_83 = (*w_2).j_0;
                      NI64 si_83 = (*w_2).si_0;
                      NI64 sj_83 = (*w_2).sj_0;
                      NI64 last_83 = ((NI64)(k_83 + (*w_2).n_0));
                      if  (k_83 < last_83) {
                        while  (NIM_TRUE) {
                          {
                            NF64 X60Qx_154 = unaryFloat_0_kerwu16of(IL64(5), xs_5[i_83]);
                            orow_5[k_83] = X60Qx_154;
                            i_83 = ((NI64)(i_83 + si_83));
                            j_83 = ((NI64)(j_83 + sj_83));
                            k_83 = ((NI64)(k_83 + IL64(1)));}
                          if (!(k_83 < last_83)) break;}}
                      ;
                      XC2QXB4Qlx_49: ;}
                    X60Qx_153 = nextRun_0_bufycwoyy1(w_2);
                    if (!(X60Qx_153)) break;}}
                ;
                XC2QXB4Qlx_47: ;}}}
          break;
          case IL64(6):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_10 = checkWalk_0_bufycwoyy1((&(*w_2)), xlen_5, ylen_5, olen_5);
              if  (X60QcanRaise_10) {
                return X60QcanRaise_10;}
              ;
              {
                NI64 k_84 = IL64(0);
                NB8 X60Qx_155 = nextRun_0_bufycwoyy1(w_2);
                if  (X60Qx_155) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_84 = (*w_2).i_0;
                      NI64 j_84 = (*w_2).j_0;
                      NI64 si_84 = (*w_2).si_0;
                      NI64 sj_84 = (*w_2).sj_0;
                      NI64 last_84 = ((NI64)(k_84 + (*w_2).n_0));
                      if  (k_84 < last_84) {
                        while  (NIM_TRUE) {
                          {
                            NF64 X60Qx_156 = unaryFloat_0_kerwu16of(IL64(6), xs_5[i_84]);
                            orow_5[k_84] = X60Qx_156;
                            i_84 = ((NI64)(i_84 + si_84));
                            j_84 = ((NI64)(j_84 + sj_84));
                            k_84 = ((NI64)(k_84 + IL64(1)));}
                          if (!(k_84 < last_84)) break;}}
                      ;
                      XC2QXB4Qlx_54: ;}
                    X60Qx_155 = nextRun_0_bufycwoyy1(w_2);
                    if (!(X60Qx_155)) break;}}
                ;
                XC2QXB4Qlx_52: ;}}}
          break;
          case IL64(7):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_11 = checkWalk_0_bufycwoyy1((&(*w_2)), xlen_5, ylen_5, olen_5);
              if  (X60QcanRaise_11) {
                return X60QcanRaise_11;}
              ;
              {
                NI64 k_85 = IL64(0);
                NB8 X60Qx_157 = nextRun_0_bufycwoyy1(w_2);
                if  (X60Qx_157) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_85 = (*w_2).i_0;
                      NI64 j_85 = (*w_2).j_0;
                      NI64 si_85 = (*w_2).si_0;
                      NI64 sj_85 = (*w_2).sj_0;
                      NI64 last_85 = ((NI64)(k_85 + (*w_2).n_0));
                      if  (k_85 < last_85) {
                        while  (NIM_TRUE) {
                          {
                            NF64 X60Qx_158 = unaryFloat_0_kerwu16of(IL64(7), xs_5[i_85]);
                            orow_5[k_85] = X60Qx_158;
                            i_85 = ((NI64)(i_85 + si_85));
                            j_85 = ((NI64)(j_85 + sj_85));
                            k_85 = ((NI64)(k_85 + IL64(1)));}
                          if (!(k_85 < last_85)) break;}}
                      ;
                      XC2QXB4Qlx_59: ;}
                    X60Qx_157 = nextRun_0_bufycwoyy1(w_2);
                    if (!(X60Qx_157)) break;}}
                ;
                XC2QXB4Qlx_57: ;}}}
          break;
          case IL64(8):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_12 = checkWalk_0_bufycwoyy1((&(*w_2)), xlen_5, ylen_5, olen_5);
              if  (X60QcanRaise_12) {
                return X60QcanRaise_12;}
              ;
              {
                NI64 k_86 = IL64(0);
                NB8 X60Qx_159 = nextRun_0_bufycwoyy1(w_2);
                if  (X60Qx_159) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_86 = (*w_2).i_0;
                      NI64 j_86 = (*w_2).j_0;
                      NI64 si_86 = (*w_2).si_0;
                      NI64 sj_86 = (*w_2).sj_0;
                      NI64 last_86 = ((NI64)(k_86 + (*w_2).n_0));
                      if  (k_86 < last_86) {
                        while  (NIM_TRUE) {
                          {
                            NF64 X60Qx_160 = unaryFloat_0_kerwu16of(IL64(8), xs_5[i_86]);
                            orow_5[k_86] = X60Qx_160;
                            i_86 = ((NI64)(i_86 + si_86));
                            j_86 = ((NI64)(j_86 + sj_86));
                            k_86 = ((NI64)(k_86 + IL64(1)));}
                          if (!(k_86 < last_86)) break;}}
                      ;
                      XC2QXB4Qlx_64: ;}
                    X60Qx_159 = nextRun_0_bufycwoyy1(w_2);
                    if (!(X60Qx_159)) break;}}
                ;
                XC2QXB4Qlx_62: ;}}}
          break;
          case IL64(9):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_13 = checkWalk_0_bufycwoyy1((&(*w_2)), xlen_5, ylen_5, olen_5);
              if  (X60QcanRaise_13) {
                return X60QcanRaise_13;}
              ;
              {
                NI64 k_87 = IL64(0);
                NB8 X60Qx_161 = nextRun_0_bufycwoyy1(w_2);
                if  (X60Qx_161) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_87 = (*w_2).i_0;
                      NI64 j_87 = (*w_2).j_0;
                      NI64 si_87 = (*w_2).si_0;
                      NI64 sj_87 = (*w_2).sj_0;
                      NI64 last_87 = ((NI64)(k_87 + (*w_2).n_0));
                      if  (k_87 < last_87) {
                        while  (NIM_TRUE) {
                          {
                            NF64 X60Qx_162 = unaryFloat_0_kerwu16of(IL64(9), xs_5[i_87]);
                            orow_5[k_87] = X60Qx_162;
                            i_87 = ((NI64)(i_87 + si_87));
                            j_87 = ((NI64)(j_87 + sj_87));
                            k_87 = ((NI64)(k_87 + IL64(1)));}
                          if (!(k_87 < last_87)) break;}}
                      ;
                      XC2QXB4Qlx_69: ;}
                    X60Qx_161 = nextRun_0_bufycwoyy1(w_2);
                    if (!(X60Qx_161)) break;}}
                ;
                XC2QXB4Qlx_67: ;}}}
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
ErrorCode_0_sysvq0asl floatTrigonometry_0_funwde0u4(UnaryOp_0_opsouyxpu op_3, Walk_0_bufycwoyy1* w_3, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* x_3, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* o_3){
  switch ((*x_3).d_00.dtype_0){
    case IL64(9):
    {
      {
        NF32* xs_6;
        {
          {
            xs_6 = (*(&(*x_3).d_00.f32_0)).first_0;
            returnLabelX60Qh_117: ;}}
        NF32* ys_6;
        {
          {
            ys_6 = (*(&(*x_3).d_00.f32_0)).first_0;
            returnLabelX60Qh_120: ;}}
        NF32* orow_6;
        {
          {
            orow_6 = (*(&(*o_3).d_00.f32_0)).first_0;
            returnLabelX60Qh_123: ;}}
        NI64 xlen_6;
        {
          {
            xlen_6 = (*(&(*x_3).d_00.f32_0)).count_0;
            returnLabelX60Qh_126: ;}}
        NI64 ylen_6;
        {
          {
            ylen_6 = (*(&(*x_3).d_00.f32_0)).count_0;
            returnLabelX60Qh_129: ;}}
        NI64 olen_6;
        {
          {
            olen_6 = (*(&(*o_3).d_00.f32_0)).count_0;
            returnLabelX60Qh_132: ;}}
        switch (op_3){
          case IL64(17):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_0 = checkWalk_0_bufycwoyy1((&(*w_3)), xlen_6, ylen_6, olen_6);
              if  (X60QcanRaise_0) {
                return X60QcanRaise_0;}
              ;
              {
                NI64 k_89 = IL64(0);
                NB8 X60Qx_163 = nextRun_0_bufycwoyy1(w_3);
                if  (X60Qx_163) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_89 = (*w_3).i_0;
                      NI64 j_89 = (*w_3).j_0;
                      NI64 si_89 = (*w_3).si_0;
                      NI64 sj_89 = (*w_3).sj_0;
                      NI64 last_89 = ((NI64)(k_89 + (*w_3).n_0));
                      if  (k_89 < last_89) {
                        while  (NIM_TRUE) {
                          {
                            NF64 X60Qx_164 = unaryFloat_0_kerwu16of(IL64(17), ((NF64)xs_6[i_89]));
                            NF32 X60Qx_165 = single_1_sincritmb(X60Qx_164);
                            orow_6[k_89] = X60Qx_165;
                            i_89 = ((NI64)(i_89 + si_89));
                            j_89 = ((NI64)(j_89 + sj_89));
                            k_89 = ((NI64)(k_89 + IL64(1)));}
                          if (!(k_89 < last_89)) break;}}
                      ;
                      XC2QXB4Qlx_4: ;}
                    X60Qx_163 = nextRun_0_bufycwoyy1(w_3);
                    if (!(X60Qx_163)) break;}}
                ;
                XC2QXB4Qlx_2: ;}}}
          break;
          case IL64(18):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_1 = checkWalk_0_bufycwoyy1((&(*w_3)), xlen_6, ylen_6, olen_6);
              if  (X60QcanRaise_1) {
                return X60QcanRaise_1;}
              ;
              {
                NI64 k_90 = IL64(0);
                NB8 X60Qx_166 = nextRun_0_bufycwoyy1(w_3);
                if  (X60Qx_166) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_90 = (*w_3).i_0;
                      NI64 j_90 = (*w_3).j_0;
                      NI64 si_90 = (*w_3).si_0;
                      NI64 sj_90 = (*w_3).sj_0;
                      NI64 last_90 = ((NI64)(k_90 + (*w_3).n_0));
                      if  (k_90 < last_90) {
                        while  (NIM_TRUE) {
                          {
                            NF64 X60Qx_167 = unaryFloat_0_kerwu16of(IL64(18), ((NF64)xs_6[i_90]));
                            NF32 X60Qx_168 = single_1_sincritmb(X60Qx_167);
                            orow_6[k_90] = X60Qx_168;
                            i_90 = ((NI64)(i_90 + si_90));
                            j_90 = ((NI64)(j_90 + sj_90));
                            k_90 = ((NI64)(k_90 + IL64(1)));}
                          if (!(k_90 < last_90)) break;}}
                      ;
                      XC2QXB4Qlx_9: ;}
                    X60Qx_166 = nextRun_0_bufycwoyy1(w_3);
                    if (!(X60Qx_166)) break;}}
                ;
                XC2QXB4Qlx_7: ;}}}
          break;
          case IL64(19):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_2 = checkWalk_0_bufycwoyy1((&(*w_3)), xlen_6, ylen_6, olen_6);
              if  (X60QcanRaise_2) {
                return X60QcanRaise_2;}
              ;
              {
                NI64 k_91 = IL64(0);
                NB8 X60Qx_169 = nextRun_0_bufycwoyy1(w_3);
                if  (X60Qx_169) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_91 = (*w_3).i_0;
                      NI64 j_91 = (*w_3).j_0;
                      NI64 si_91 = (*w_3).si_0;
                      NI64 sj_91 = (*w_3).sj_0;
                      NI64 last_91 = ((NI64)(k_91 + (*w_3).n_0));
                      if  (k_91 < last_91) {
                        while  (NIM_TRUE) {
                          {
                            NF64 X60Qx_170 = unaryFloat_0_kerwu16of(IL64(19), ((NF64)xs_6[i_91]));
                            NF32 X60Qx_171 = single_1_sincritmb(X60Qx_170);
                            orow_6[k_91] = X60Qx_171;
                            i_91 = ((NI64)(i_91 + si_91));
                            j_91 = ((NI64)(j_91 + sj_91));
                            k_91 = ((NI64)(k_91 + IL64(1)));}
                          if (!(k_91 < last_91)) break;}}
                      ;
                      XC2QXB4Qlx_14: ;}
                    X60Qx_169 = nextRun_0_bufycwoyy1(w_3);
                    if (!(X60Qx_169)) break;}}
                ;
                XC2QXB4Qlx_12: ;}}}
          break;
          case IL64(20):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_3 = checkWalk_0_bufycwoyy1((&(*w_3)), xlen_6, ylen_6, olen_6);
              if  (X60QcanRaise_3) {
                return X60QcanRaise_3;}
              ;
              {
                NI64 k_92 = IL64(0);
                NB8 X60Qx_172 = nextRun_0_bufycwoyy1(w_3);
                if  (X60Qx_172) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_92 = (*w_3).i_0;
                      NI64 j_92 = (*w_3).j_0;
                      NI64 si_92 = (*w_3).si_0;
                      NI64 sj_92 = (*w_3).sj_0;
                      NI64 last_92 = ((NI64)(k_92 + (*w_3).n_0));
                      if  (k_92 < last_92) {
                        while  (NIM_TRUE) {
                          {
                            NF64 X60Qx_173 = unaryFloat_0_kerwu16of(IL64(20), ((NF64)xs_6[i_92]));
                            NF32 X60Qx_174 = single_1_sincritmb(X60Qx_173);
                            orow_6[k_92] = X60Qx_174;
                            i_92 = ((NI64)(i_92 + si_92));
                            j_92 = ((NI64)(j_92 + sj_92));
                            k_92 = ((NI64)(k_92 + IL64(1)));}
                          if (!(k_92 < last_92)) break;}}
                      ;
                      XC2QXB4Qlx_19: ;}
                    X60Qx_172 = nextRun_0_bufycwoyy1(w_3);
                    if (!(X60Qx_172)) break;}}
                ;
                XC2QXB4Qlx_17: ;}}}
          break;
          case IL64(21):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_4 = checkWalk_0_bufycwoyy1((&(*w_3)), xlen_6, ylen_6, olen_6);
              if  (X60QcanRaise_4) {
                return X60QcanRaise_4;}
              ;
              {
                NI64 k_93 = IL64(0);
                NB8 X60Qx_175 = nextRun_0_bufycwoyy1(w_3);
                if  (X60Qx_175) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_93 = (*w_3).i_0;
                      NI64 j_93 = (*w_3).j_0;
                      NI64 si_93 = (*w_3).si_0;
                      NI64 sj_93 = (*w_3).sj_0;
                      NI64 last_93 = ((NI64)(k_93 + (*w_3).n_0));
                      if  (k_93 < last_93) {
                        while  (NIM_TRUE) {
                          {
                            NF64 X60Qx_176 = unaryFloat_0_kerwu16of(IL64(21), ((NF64)xs_6[i_93]));
                            NF32 X60Qx_177 = single_1_sincritmb(X60Qx_176);
                            orow_6[k_93] = X60Qx_177;
                            i_93 = ((NI64)(i_93 + si_93));
                            j_93 = ((NI64)(j_93 + sj_93));
                            k_93 = ((NI64)(k_93 + IL64(1)));}
                          if (!(k_93 < last_93)) break;}}
                      ;
                      XC2QXB4Qlx_24: ;}
                    X60Qx_175 = nextRun_0_bufycwoyy1(w_3);
                    if (!(X60Qx_175)) break;}}
                ;
                XC2QXB4Qlx_22: ;}}}
          break;
          case IL64(22):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_5 = checkWalk_0_bufycwoyy1((&(*w_3)), xlen_6, ylen_6, olen_6);
              if  (X60QcanRaise_5) {
                return X60QcanRaise_5;}
              ;
              {
                NI64 k_94 = IL64(0);
                NB8 X60Qx_178 = nextRun_0_bufycwoyy1(w_3);
                if  (X60Qx_178) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_94 = (*w_3).i_0;
                      NI64 j_94 = (*w_3).j_0;
                      NI64 si_94 = (*w_3).si_0;
                      NI64 sj_94 = (*w_3).sj_0;
                      NI64 last_94 = ((NI64)(k_94 + (*w_3).n_0));
                      if  (k_94 < last_94) {
                        while  (NIM_TRUE) {
                          {
                            NF64 X60Qx_179 = unaryFloat_0_kerwu16of(IL64(22), ((NF64)xs_6[i_94]));
                            NF32 X60Qx_180 = single_1_sincritmb(X60Qx_179);
                            orow_6[k_94] = X60Qx_180;
                            i_94 = ((NI64)(i_94 + si_94));
                            j_94 = ((NI64)(j_94 + sj_94));
                            k_94 = ((NI64)(k_94 + IL64(1)));}
                          if (!(k_94 < last_94)) break;}}
                      ;
                      XC2QXB4Qlx_29: ;}
                    X60Qx_178 = nextRun_0_bufycwoyy1(w_3);
                    if (!(X60Qx_178)) break;}}
                ;
                XC2QXB4Qlx_27: ;}}}
          break;
          case IL64(23):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_6 = checkWalk_0_bufycwoyy1((&(*w_3)), xlen_6, ylen_6, olen_6);
              if  (X60QcanRaise_6) {
                return X60QcanRaise_6;}
              ;
              {
                NI64 k_95 = IL64(0);
                NB8 X60Qx_181 = nextRun_0_bufycwoyy1(w_3);
                if  (X60Qx_181) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_95 = (*w_3).i_0;
                      NI64 j_95 = (*w_3).j_0;
                      NI64 si_95 = (*w_3).si_0;
                      NI64 sj_95 = (*w_3).sj_0;
                      NI64 last_95 = ((NI64)(k_95 + (*w_3).n_0));
                      if  (k_95 < last_95) {
                        while  (NIM_TRUE) {
                          {
                            NF64 X60Qx_182 = unaryFloat_0_kerwu16of(IL64(23), ((NF64)xs_6[i_95]));
                            NF32 X60Qx_183 = single_1_sincritmb(X60Qx_182);
                            orow_6[k_95] = X60Qx_183;
                            i_95 = ((NI64)(i_95 + si_95));
                            j_95 = ((NI64)(j_95 + sj_95));
                            k_95 = ((NI64)(k_95 + IL64(1)));}
                          if (!(k_95 < last_95)) break;}}
                      ;
                      XC2QXB4Qlx_34: ;}
                    X60Qx_181 = nextRun_0_bufycwoyy1(w_3);
                    if (!(X60Qx_181)) break;}}
                ;
                XC2QXB4Qlx_32: ;}}}
          break;
          case IL64(24):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_7 = checkWalk_0_bufycwoyy1((&(*w_3)), xlen_6, ylen_6, olen_6);
              if  (X60QcanRaise_7) {
                return X60QcanRaise_7;}
              ;
              {
                NI64 k_96 = IL64(0);
                NB8 X60Qx_184 = nextRun_0_bufycwoyy1(w_3);
                if  (X60Qx_184) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_96 = (*w_3).i_0;
                      NI64 j_96 = (*w_3).j_0;
                      NI64 si_96 = (*w_3).si_0;
                      NI64 sj_96 = (*w_3).sj_0;
                      NI64 last_96 = ((NI64)(k_96 + (*w_3).n_0));
                      if  (k_96 < last_96) {
                        while  (NIM_TRUE) {
                          {
                            NF64 X60Qx_185 = unaryFloat_0_kerwu16of(IL64(24), ((NF64)xs_6[i_96]));
                            NF32 X60Qx_186 = single_1_sincritmb(X60Qx_185);
                            orow_6[k_96] = X60Qx_186;
                            i_96 = ((NI64)(i_96 + si_96));
                            j_96 = ((NI64)(j_96 + sj_96));
                            k_96 = ((NI64)(k_96 + IL64(1)));}
                          if (!(k_96 < last_96)) break;}}
                      ;
                      XC2QXB4Qlx_39: ;}
                    X60Qx_184 = nextRun_0_bufycwoyy1(w_3);
                    if (!(X60Qx_184)) break;}}
                ;
                XC2QXB4Qlx_37: ;}}}
          break;
          case IL64(25):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_8 = checkWalk_0_bufycwoyy1((&(*w_3)), xlen_6, ylen_6, olen_6);
              if  (X60QcanRaise_8) {
                return X60QcanRaise_8;}
              ;
              {
                NI64 k_97 = IL64(0);
                NB8 X60Qx_187 = nextRun_0_bufycwoyy1(w_3);
                if  (X60Qx_187) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_97 = (*w_3).i_0;
                      NI64 j_97 = (*w_3).j_0;
                      NI64 si_97 = (*w_3).si_0;
                      NI64 sj_97 = (*w_3).sj_0;
                      NI64 last_97 = ((NI64)(k_97 + (*w_3).n_0));
                      if  (k_97 < last_97) {
                        while  (NIM_TRUE) {
                          {
                            NF64 X60Qx_188 = unaryFloat_0_kerwu16of(IL64(25), ((NF64)xs_6[i_97]));
                            NF32 X60Qx_189 = single_1_sincritmb(X60Qx_188);
                            orow_6[k_97] = X60Qx_189;
                            i_97 = ((NI64)(i_97 + si_97));
                            j_97 = ((NI64)(j_97 + sj_97));
                            k_97 = ((NI64)(k_97 + IL64(1)));}
                          if (!(k_97 < last_97)) break;}}
                      ;
                      XC2QXB4Qlx_44: ;}
                    X60Qx_187 = nextRun_0_bufycwoyy1(w_3);
                    if (!(X60Qx_187)) break;}}
                ;
                XC2QXB4Qlx_42: ;}}}
          break;
          case IL64(26):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_9 = checkWalk_0_bufycwoyy1((&(*w_3)), xlen_6, ylen_6, olen_6);
              if  (X60QcanRaise_9) {
                return X60QcanRaise_9;}
              ;
              {
                NI64 k_98 = IL64(0);
                NB8 X60Qx_190 = nextRun_0_bufycwoyy1(w_3);
                if  (X60Qx_190) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_98 = (*w_3).i_0;
                      NI64 j_98 = (*w_3).j_0;
                      NI64 si_98 = (*w_3).si_0;
                      NI64 sj_98 = (*w_3).sj_0;
                      NI64 last_98 = ((NI64)(k_98 + (*w_3).n_0));
                      if  (k_98 < last_98) {
                        while  (NIM_TRUE) {
                          {
                            NF64 X60Qx_191 = unaryFloat_0_kerwu16of(IL64(26), ((NF64)xs_6[i_98]));
                            NF32 X60Qx_192 = single_1_sincritmb(X60Qx_191);
                            orow_6[k_98] = X60Qx_192;
                            i_98 = ((NI64)(i_98 + si_98));
                            j_98 = ((NI64)(j_98 + sj_98));
                            k_98 = ((NI64)(k_98 + IL64(1)));}
                          if (!(k_98 < last_98)) break;}}
                      ;
                      XC2QXB4Qlx_49: ;}
                    X60Qx_190 = nextRun_0_bufycwoyy1(w_3);
                    if (!(X60Qx_190)) break;}}
                ;
                XC2QXB4Qlx_47: ;}}}
          break;
          default:
          {
            {
              }}
          break;}}}
    break;
    case IL64(10):
    {
      {
        NF64* xs_7;
        {
          {
            xs_7 = (*(&(*x_3).d_00.f64_0)).first_0;
            returnLabelX60Qh_135: ;}}
        NF64* ys_7;
        {
          {
            ys_7 = (*(&(*x_3).d_00.f64_0)).first_0;
            returnLabelX60Qh_138: ;}}
        NF64* orow_7;
        {
          {
            orow_7 = (*(&(*o_3).d_00.f64_0)).first_0;
            returnLabelX60Qh_141: ;}}
        NI64 xlen_7;
        {
          {
            xlen_7 = (*(&(*x_3).d_00.f64_0)).count_0;
            returnLabelX60Qh_144: ;}}
        NI64 ylen_7;
        {
          {
            ylen_7 = (*(&(*x_3).d_00.f64_0)).count_0;
            returnLabelX60Qh_147: ;}}
        NI64 olen_7;
        {
          {
            olen_7 = (*(&(*o_3).d_00.f64_0)).count_0;
            returnLabelX60Qh_150: ;}}
        switch (op_3){
          case IL64(17):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_10 = checkWalk_0_bufycwoyy1((&(*w_3)), xlen_7, ylen_7, olen_7);
              if  (X60QcanRaise_10) {
                return X60QcanRaise_10;}
              ;
              {
                NI64 k_100 = IL64(0);
                NB8 X60Qx_193 = nextRun_0_bufycwoyy1(w_3);
                if  (X60Qx_193) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_100 = (*w_3).i_0;
                      NI64 j_100 = (*w_3).j_0;
                      NI64 si_100 = (*w_3).si_0;
                      NI64 sj_100 = (*w_3).sj_0;
                      NI64 last_100 = ((NI64)(k_100 + (*w_3).n_0));
                      if  (k_100 < last_100) {
                        while  (NIM_TRUE) {
                          {
                            NF64 X60Qx_194 = unaryFloat_0_kerwu16of(IL64(17), xs_7[i_100]);
                            orow_7[k_100] = X60Qx_194;
                            i_100 = ((NI64)(i_100 + si_100));
                            j_100 = ((NI64)(j_100 + sj_100));
                            k_100 = ((NI64)(k_100 + IL64(1)));}
                          if (!(k_100 < last_100)) break;}}
                      ;
                      XC2QXB4Qlx_54: ;}
                    X60Qx_193 = nextRun_0_bufycwoyy1(w_3);
                    if (!(X60Qx_193)) break;}}
                ;
                XC2QXB4Qlx_52: ;}}}
          break;
          case IL64(18):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_11 = checkWalk_0_bufycwoyy1((&(*w_3)), xlen_7, ylen_7, olen_7);
              if  (X60QcanRaise_11) {
                return X60QcanRaise_11;}
              ;
              {
                NI64 k_101 = IL64(0);
                NB8 X60Qx_195 = nextRun_0_bufycwoyy1(w_3);
                if  (X60Qx_195) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_101 = (*w_3).i_0;
                      NI64 j_101 = (*w_3).j_0;
                      NI64 si_101 = (*w_3).si_0;
                      NI64 sj_101 = (*w_3).sj_0;
                      NI64 last_101 = ((NI64)(k_101 + (*w_3).n_0));
                      if  (k_101 < last_101) {
                        while  (NIM_TRUE) {
                          {
                            NF64 X60Qx_196 = unaryFloat_0_kerwu16of(IL64(18), xs_7[i_101]);
                            orow_7[k_101] = X60Qx_196;
                            i_101 = ((NI64)(i_101 + si_101));
                            j_101 = ((NI64)(j_101 + sj_101));
                            k_101 = ((NI64)(k_101 + IL64(1)));}
                          if (!(k_101 < last_101)) break;}}
                      ;
                      XC2QXB4Qlx_59: ;}
                    X60Qx_195 = nextRun_0_bufycwoyy1(w_3);
                    if (!(X60Qx_195)) break;}}
                ;
                XC2QXB4Qlx_57: ;}}}
          break;
          case IL64(19):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_12 = checkWalk_0_bufycwoyy1((&(*w_3)), xlen_7, ylen_7, olen_7);
              if  (X60QcanRaise_12) {
                return X60QcanRaise_12;}
              ;
              {
                NI64 k_102 = IL64(0);
                NB8 X60Qx_197 = nextRun_0_bufycwoyy1(w_3);
                if  (X60Qx_197) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_102 = (*w_3).i_0;
                      NI64 j_102 = (*w_3).j_0;
                      NI64 si_102 = (*w_3).si_0;
                      NI64 sj_102 = (*w_3).sj_0;
                      NI64 last_102 = ((NI64)(k_102 + (*w_3).n_0));
                      if  (k_102 < last_102) {
                        while  (NIM_TRUE) {
                          {
                            NF64 X60Qx_198 = unaryFloat_0_kerwu16of(IL64(19), xs_7[i_102]);
                            orow_7[k_102] = X60Qx_198;
                            i_102 = ((NI64)(i_102 + si_102));
                            j_102 = ((NI64)(j_102 + sj_102));
                            k_102 = ((NI64)(k_102 + IL64(1)));}
                          if (!(k_102 < last_102)) break;}}
                      ;
                      XC2QXB4Qlx_64: ;}
                    X60Qx_197 = nextRun_0_bufycwoyy1(w_3);
                    if (!(X60Qx_197)) break;}}
                ;
                XC2QXB4Qlx_62: ;}}}
          break;
          case IL64(20):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_13 = checkWalk_0_bufycwoyy1((&(*w_3)), xlen_7, ylen_7, olen_7);
              if  (X60QcanRaise_13) {
                return X60QcanRaise_13;}
              ;
              {
                NI64 k_103 = IL64(0);
                NB8 X60Qx_199 = nextRun_0_bufycwoyy1(w_3);
                if  (X60Qx_199) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_103 = (*w_3).i_0;
                      NI64 j_103 = (*w_3).j_0;
                      NI64 si_103 = (*w_3).si_0;
                      NI64 sj_103 = (*w_3).sj_0;
                      NI64 last_103 = ((NI64)(k_103 + (*w_3).n_0));
                      if  (k_103 < last_103) {
                        while  (NIM_TRUE) {
                          {
                            NF64 X60Qx_200 = unaryFloat_0_kerwu16of(IL64(20), xs_7[i_103]);
                            orow_7[k_103] = X60Qx_200;
                            i_103 = ((NI64)(i_103 + si_103));
                            j_103 = ((NI64)(j_103 + sj_103));
                            k_103 = ((NI64)(k_103 + IL64(1)));}
                          if (!(k_103 < last_103)) break;}}
                      ;
                      XC2QXB4Qlx_69: ;}
                    X60Qx_199 = nextRun_0_bufycwoyy1(w_3);
                    if (!(X60Qx_199)) break;}}
                ;
                XC2QXB4Qlx_67: ;}}}
          break;
          case IL64(21):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_14 = checkWalk_0_bufycwoyy1((&(*w_3)), xlen_7, ylen_7, olen_7);
              if  (X60QcanRaise_14) {
                return X60QcanRaise_14;}
              ;
              {
                NI64 k_104 = IL64(0);
                NB8 X60Qx_201 = nextRun_0_bufycwoyy1(w_3);
                if  (X60Qx_201) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_104 = (*w_3).i_0;
                      NI64 j_104 = (*w_3).j_0;
                      NI64 si_104 = (*w_3).si_0;
                      NI64 sj_104 = (*w_3).sj_0;
                      NI64 last_104 = ((NI64)(k_104 + (*w_3).n_0));
                      if  (k_104 < last_104) {
                        while  (NIM_TRUE) {
                          {
                            NF64 X60Qx_202 = unaryFloat_0_kerwu16of(IL64(21), xs_7[i_104]);
                            orow_7[k_104] = X60Qx_202;
                            i_104 = ((NI64)(i_104 + si_104));
                            j_104 = ((NI64)(j_104 + sj_104));
                            k_104 = ((NI64)(k_104 + IL64(1)));}
                          if (!(k_104 < last_104)) break;}}
                      ;
                      XC2QXB4Qlx_74: ;}
                    X60Qx_201 = nextRun_0_bufycwoyy1(w_3);
                    if (!(X60Qx_201)) break;}}
                ;
                XC2QXB4Qlx_72: ;}}}
          break;
          case IL64(22):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_15 = checkWalk_0_bufycwoyy1((&(*w_3)), xlen_7, ylen_7, olen_7);
              if  (X60QcanRaise_15) {
                return X60QcanRaise_15;}
              ;
              {
                NI64 k_105 = IL64(0);
                NB8 X60Qx_203 = nextRun_0_bufycwoyy1(w_3);
                if  (X60Qx_203) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_105 = (*w_3).i_0;
                      NI64 j_105 = (*w_3).j_0;
                      NI64 si_105 = (*w_3).si_0;
                      NI64 sj_105 = (*w_3).sj_0;
                      NI64 last_105 = ((NI64)(k_105 + (*w_3).n_0));
                      if  (k_105 < last_105) {
                        while  (NIM_TRUE) {
                          {
                            NF64 X60Qx_204 = unaryFloat_0_kerwu16of(IL64(22), xs_7[i_105]);
                            orow_7[k_105] = X60Qx_204;
                            i_105 = ((NI64)(i_105 + si_105));
                            j_105 = ((NI64)(j_105 + sj_105));
                            k_105 = ((NI64)(k_105 + IL64(1)));}
                          if (!(k_105 < last_105)) break;}}
                      ;
                      XC2QXB4Qlx_79: ;}
                    X60Qx_203 = nextRun_0_bufycwoyy1(w_3);
                    if (!(X60Qx_203)) break;}}
                ;
                XC2QXB4Qlx_77: ;}}}
          break;
          case IL64(23):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_16 = checkWalk_0_bufycwoyy1((&(*w_3)), xlen_7, ylen_7, olen_7);
              if  (X60QcanRaise_16) {
                return X60QcanRaise_16;}
              ;
              {
                NI64 k_106 = IL64(0);
                NB8 X60Qx_205 = nextRun_0_bufycwoyy1(w_3);
                if  (X60Qx_205) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_106 = (*w_3).i_0;
                      NI64 j_106 = (*w_3).j_0;
                      NI64 si_106 = (*w_3).si_0;
                      NI64 sj_106 = (*w_3).sj_0;
                      NI64 last_106 = ((NI64)(k_106 + (*w_3).n_0));
                      if  (k_106 < last_106) {
                        while  (NIM_TRUE) {
                          {
                            NF64 X60Qx_206 = unaryFloat_0_kerwu16of(IL64(23), xs_7[i_106]);
                            orow_7[k_106] = X60Qx_206;
                            i_106 = ((NI64)(i_106 + si_106));
                            j_106 = ((NI64)(j_106 + sj_106));
                            k_106 = ((NI64)(k_106 + IL64(1)));}
                          if (!(k_106 < last_106)) break;}}
                      ;
                      XC2QXB4Qlx_84: ;}
                    X60Qx_205 = nextRun_0_bufycwoyy1(w_3);
                    if (!(X60Qx_205)) break;}}
                ;
                XC2QXB4Qlx_82: ;}}}
          break;
          case IL64(24):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_17 = checkWalk_0_bufycwoyy1((&(*w_3)), xlen_7, ylen_7, olen_7);
              if  (X60QcanRaise_17) {
                return X60QcanRaise_17;}
              ;
              {
                NI64 k_107 = IL64(0);
                NB8 X60Qx_207 = nextRun_0_bufycwoyy1(w_3);
                if  (X60Qx_207) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_107 = (*w_3).i_0;
                      NI64 j_107 = (*w_3).j_0;
                      NI64 si_107 = (*w_3).si_0;
                      NI64 sj_107 = (*w_3).sj_0;
                      NI64 last_107 = ((NI64)(k_107 + (*w_3).n_0));
                      if  (k_107 < last_107) {
                        while  (NIM_TRUE) {
                          {
                            NF64 X60Qx_208 = unaryFloat_0_kerwu16of(IL64(24), xs_7[i_107]);
                            orow_7[k_107] = X60Qx_208;
                            i_107 = ((NI64)(i_107 + si_107));
                            j_107 = ((NI64)(j_107 + sj_107));
                            k_107 = ((NI64)(k_107 + IL64(1)));}
                          if (!(k_107 < last_107)) break;}}
                      ;
                      XC2QXB4Qlx_89: ;}
                    X60Qx_207 = nextRun_0_bufycwoyy1(w_3);
                    if (!(X60Qx_207)) break;}}
                ;
                XC2QXB4Qlx_87: ;}}}
          break;
          case IL64(25):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_18 = checkWalk_0_bufycwoyy1((&(*w_3)), xlen_7, ylen_7, olen_7);
              if  (X60QcanRaise_18) {
                return X60QcanRaise_18;}
              ;
              {
                NI64 k_108 = IL64(0);
                NB8 X60Qx_209 = nextRun_0_bufycwoyy1(w_3);
                if  (X60Qx_209) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_108 = (*w_3).i_0;
                      NI64 j_108 = (*w_3).j_0;
                      NI64 si_108 = (*w_3).si_0;
                      NI64 sj_108 = (*w_3).sj_0;
                      NI64 last_108 = ((NI64)(k_108 + (*w_3).n_0));
                      if  (k_108 < last_108) {
                        while  (NIM_TRUE) {
                          {
                            NF64 X60Qx_210 = unaryFloat_0_kerwu16of(IL64(25), xs_7[i_108]);
                            orow_7[k_108] = X60Qx_210;
                            i_108 = ((NI64)(i_108 + si_108));
                            j_108 = ((NI64)(j_108 + sj_108));
                            k_108 = ((NI64)(k_108 + IL64(1)));}
                          if (!(k_108 < last_108)) break;}}
                      ;
                      XC2QXB4Qlx_94: ;}
                    X60Qx_209 = nextRun_0_bufycwoyy1(w_3);
                    if (!(X60Qx_209)) break;}}
                ;
                XC2QXB4Qlx_92: ;}}}
          break;
          case IL64(26):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_19 = checkWalk_0_bufycwoyy1((&(*w_3)), xlen_7, ylen_7, olen_7);
              if  (X60QcanRaise_19) {
                return X60QcanRaise_19;}
              ;
              {
                NI64 k_109 = IL64(0);
                NB8 X60Qx_211 = nextRun_0_bufycwoyy1(w_3);
                if  (X60Qx_211) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_109 = (*w_3).i_0;
                      NI64 j_109 = (*w_3).j_0;
                      NI64 si_109 = (*w_3).si_0;
                      NI64 sj_109 = (*w_3).sj_0;
                      NI64 last_109 = ((NI64)(k_109 + (*w_3).n_0));
                      if  (k_109 < last_109) {
                        while  (NIM_TRUE) {
                          {
                            NF64 X60Qx_212 = unaryFloat_0_kerwu16of(IL64(26), xs_7[i_109]);
                            orow_7[k_109] = X60Qx_212;
                            i_109 = ((NI64)(i_109 + si_109));
                            j_109 = ((NI64)(j_109 + sj_109));
                            k_109 = ((NI64)(k_109 + IL64(1)));}
                          if (!(k_109 < last_109)) break;}}
                      ;
                      XC2QXB4Qlx_99: ;}
                    X60Qx_211 = nextRun_0_bufycwoyy1(w_3);
                    if (!(X60Qx_211)) break;}}
                ;
                XC2QXB4Qlx_97: ;}}}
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
ErrorCode_0_sysvq0asl floatLogarithm_0_funwde0u4(UnaryOp_0_opsouyxpu op_4, Walk_0_bufycwoyy1* w_4, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* x_4, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* o_4){
  switch ((*x_4).d_00.dtype_0){
    case IL64(9):
    {
      {
        NF32* xs_8;
        {
          {
            xs_8 = (*(&(*x_4).d_00.f32_0)).first_0;
            returnLabelX60Qh_153: ;}}
        NF32* ys_8;
        {
          {
            ys_8 = (*(&(*x_4).d_00.f32_0)).first_0;
            returnLabelX60Qh_156: ;}}
        NF32* orow_8;
        {
          {
            orow_8 = (*(&(*o_4).d_00.f32_0)).first_0;
            returnLabelX60Qh_159: ;}}
        NI64 xlen_8;
        {
          {
            xlen_8 = (*(&(*x_4).d_00.f32_0)).count_0;
            returnLabelX60Qh_162: ;}}
        NI64 ylen_8;
        {
          {
            ylen_8 = (*(&(*x_4).d_00.f32_0)).count_0;
            returnLabelX60Qh_165: ;}}
        NI64 olen_8;
        {
          {
            olen_8 = (*(&(*o_4).d_00.f32_0)).count_0;
            returnLabelX60Qh_168: ;}}
        switch (op_4){
          case IL64(16):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_0 = checkWalk_0_bufycwoyy1((&(*w_4)), xlen_8, ylen_8, olen_8);
              if  (X60QcanRaise_0) {
                return X60QcanRaise_0;}
              ;
              {
                NI64 k_111 = IL64(0);
                NB8 X60Qx_213 = nextRun_0_bufycwoyy1(w_4);
                if  (X60Qx_213) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_111 = (*w_4).i_0;
                      NI64 j_111 = (*w_4).j_0;
                      NI64 si_111 = (*w_4).si_0;
                      NI64 sj_111 = (*w_4).sj_0;
                      NI64 last_111 = ((NI64)(k_111 + (*w_4).n_0));
                      if  (k_111 < last_111) {
                        while  (NIM_TRUE) {
                          {
                            NF64 X60Qx_214 = unaryFloat_0_kerwu16of(IL64(16), ((NF64)xs_8[i_111]));
                            NF32 X60Qx_215 = single_1_sincritmb(X60Qx_214);
                            orow_8[k_111] = X60Qx_215;
                            i_111 = ((NI64)(i_111 + si_111));
                            j_111 = ((NI64)(j_111 + sj_111));
                            k_111 = ((NI64)(k_111 + IL64(1)));}
                          if (!(k_111 < last_111)) break;}}
                      ;
                      XC2QXB4Qlx_4: ;}
                    X60Qx_213 = nextRun_0_bufycwoyy1(w_4);
                    if (!(X60Qx_213)) break;}}
                ;
                XC2QXB4Qlx_2: ;}}}
          break;
          case IL64(27):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_1 = checkWalk_0_bufycwoyy1((&(*w_4)), xlen_8, ylen_8, olen_8);
              if  (X60QcanRaise_1) {
                return X60QcanRaise_1;}
              ;
              {
                NI64 k_112 = IL64(0);
                NB8 X60Qx_216 = nextRun_0_bufycwoyy1(w_4);
                if  (X60Qx_216) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_112 = (*w_4).i_0;
                      NI64 j_112 = (*w_4).j_0;
                      NI64 si_112 = (*w_4).si_0;
                      NI64 sj_112 = (*w_4).sj_0;
                      NI64 last_112 = ((NI64)(k_112 + (*w_4).n_0));
                      if  (k_112 < last_112) {
                        while  (NIM_TRUE) {
                          {
                            NF64 X60Qx_217 = unaryFloat_0_kerwu16of(IL64(27), ((NF64)xs_8[i_112]));
                            NF32 X60Qx_218 = single_1_sincritmb(X60Qx_217);
                            orow_8[k_112] = X60Qx_218;
                            i_112 = ((NI64)(i_112 + si_112));
                            j_112 = ((NI64)(j_112 + sj_112));
                            k_112 = ((NI64)(k_112 + IL64(1)));}
                          if (!(k_112 < last_112)) break;}}
                      ;
                      XC2QXB4Qlx_9: ;}
                    X60Qx_216 = nextRun_0_bufycwoyy1(w_4);
                    if (!(X60Qx_216)) break;}}
                ;
                XC2QXB4Qlx_7: ;}}}
          break;
          case IL64(28):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_2 = checkWalk_0_bufycwoyy1((&(*w_4)), xlen_8, ylen_8, olen_8);
              if  (X60QcanRaise_2) {
                return X60QcanRaise_2;}
              ;
              {
                NI64 k_113 = IL64(0);
                NB8 X60Qx_219 = nextRun_0_bufycwoyy1(w_4);
                if  (X60Qx_219) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_113 = (*w_4).i_0;
                      NI64 j_113 = (*w_4).j_0;
                      NI64 si_113 = (*w_4).si_0;
                      NI64 sj_113 = (*w_4).sj_0;
                      NI64 last_113 = ((NI64)(k_113 + (*w_4).n_0));
                      if  (k_113 < last_113) {
                        while  (NIM_TRUE) {
                          {
                            NF64 X60Qx_220 = unaryFloat_0_kerwu16of(IL64(28), ((NF64)xs_8[i_113]));
                            NF32 X60Qx_221 = single_1_sincritmb(X60Qx_220);
                            orow_8[k_113] = X60Qx_221;
                            i_113 = ((NI64)(i_113 + si_113));
                            j_113 = ((NI64)(j_113 + sj_113));
                            k_113 = ((NI64)(k_113 + IL64(1)));}
                          if (!(k_113 < last_113)) break;}}
                      ;
                      XC2QXB4Qlx_14: ;}
                    X60Qx_219 = nextRun_0_bufycwoyy1(w_4);
                    if (!(X60Qx_219)) break;}}
                ;
                XC2QXB4Qlx_12: ;}}}
          break;
          case IL64(29):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_3 = checkWalk_0_bufycwoyy1((&(*w_4)), xlen_8, ylen_8, olen_8);
              if  (X60QcanRaise_3) {
                return X60QcanRaise_3;}
              ;
              {
                NI64 k_114 = IL64(0);
                NB8 X60Qx_222 = nextRun_0_bufycwoyy1(w_4);
                if  (X60Qx_222) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_114 = (*w_4).i_0;
                      NI64 j_114 = (*w_4).j_0;
                      NI64 si_114 = (*w_4).si_0;
                      NI64 sj_114 = (*w_4).sj_0;
                      NI64 last_114 = ((NI64)(k_114 + (*w_4).n_0));
                      if  (k_114 < last_114) {
                        while  (NIM_TRUE) {
                          {
                            NF64 X60Qx_223 = unaryFloat_0_kerwu16of(IL64(29), ((NF64)xs_8[i_114]));
                            NF32 X60Qx_224 = single_1_sincritmb(X60Qx_223);
                            orow_8[k_114] = X60Qx_224;
                            i_114 = ((NI64)(i_114 + si_114));
                            j_114 = ((NI64)(j_114 + sj_114));
                            k_114 = ((NI64)(k_114 + IL64(1)));}
                          if (!(k_114 < last_114)) break;}}
                      ;
                      XC2QXB4Qlx_19: ;}
                    X60Qx_222 = nextRun_0_bufycwoyy1(w_4);
                    if (!(X60Qx_222)) break;}}
                ;
                XC2QXB4Qlx_17: ;}}}
          break;
          case IL64(30):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_4 = checkWalk_0_bufycwoyy1((&(*w_4)), xlen_8, ylen_8, olen_8);
              if  (X60QcanRaise_4) {
                return X60QcanRaise_4;}
              ;
              {
                NI64 k_115 = IL64(0);
                NB8 X60Qx_225 = nextRun_0_bufycwoyy1(w_4);
                if  (X60Qx_225) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_115 = (*w_4).i_0;
                      NI64 j_115 = (*w_4).j_0;
                      NI64 si_115 = (*w_4).si_0;
                      NI64 sj_115 = (*w_4).sj_0;
                      NI64 last_115 = ((NI64)(k_115 + (*w_4).n_0));
                      if  (k_115 < last_115) {
                        while  (NIM_TRUE) {
                          {
                            NF64 X60Qx_226 = unaryFloat_0_kerwu16of(IL64(30), ((NF64)xs_8[i_115]));
                            NF32 X60Qx_227 = single_1_sincritmb(X60Qx_226);
                            orow_8[k_115] = X60Qx_227;
                            i_115 = ((NI64)(i_115 + si_115));
                            j_115 = ((NI64)(j_115 + sj_115));
                            k_115 = ((NI64)(k_115 + IL64(1)));}
                          if (!(k_115 < last_115)) break;}}
                      ;
                      XC2QXB4Qlx_24: ;}
                    X60Qx_225 = nextRun_0_bufycwoyy1(w_4);
                    if (!(X60Qx_225)) break;}}
                ;
                XC2QXB4Qlx_22: ;}}}
          break;
          case IL64(33):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_5 = checkWalk_0_bufycwoyy1((&(*w_4)), xlen_8, ylen_8, olen_8);
              if  (X60QcanRaise_5) {
                return X60QcanRaise_5;}
              ;
              {
                NI64 k_116 = IL64(0);
                NB8 X60Qx_228 = nextRun_0_bufycwoyy1(w_4);
                if  (X60Qx_228) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_116 = (*w_4).i_0;
                      NI64 j_116 = (*w_4).j_0;
                      NI64 si_116 = (*w_4).si_0;
                      NI64 sj_116 = (*w_4).sj_0;
                      NI64 last_116 = ((NI64)(k_116 + (*w_4).n_0));
                      if  (k_116 < last_116) {
                        while  (NIM_TRUE) {
                          {
                            NF64 X60Qx_229 = unaryFloat_0_kerwu16of(IL64(33), ((NF64)xs_8[i_116]));
                            NF32 X60Qx_230 = single_1_sincritmb(X60Qx_229);
                            orow_8[k_116] = X60Qx_230;
                            i_116 = ((NI64)(i_116 + si_116));
                            j_116 = ((NI64)(j_116 + sj_116));
                            k_116 = ((NI64)(k_116 + IL64(1)));}
                          if (!(k_116 < last_116)) break;}}
                      ;
                      XC2QXB4Qlx_29: ;}
                    X60Qx_228 = nextRun_0_bufycwoyy1(w_4);
                    if (!(X60Qx_228)) break;}}
                ;
                XC2QXB4Qlx_27: ;}}}
          break;
          default:
          {
            {
              }}
          break;}}}
    break;
    case IL64(10):
    {
      {
        NF64* xs_9;
        {
          {
            xs_9 = (*(&(*x_4).d_00.f64_0)).first_0;
            returnLabelX60Qh_171: ;}}
        NF64* ys_9;
        {
          {
            ys_9 = (*(&(*x_4).d_00.f64_0)).first_0;
            returnLabelX60Qh_174: ;}}
        NF64* orow_9;
        {
          {
            orow_9 = (*(&(*o_4).d_00.f64_0)).first_0;
            returnLabelX60Qh_177: ;}}
        NI64 xlen_9;
        {
          {
            xlen_9 = (*(&(*x_4).d_00.f64_0)).count_0;
            returnLabelX60Qh_180: ;}}
        NI64 ylen_9;
        {
          {
            ylen_9 = (*(&(*x_4).d_00.f64_0)).count_0;
            returnLabelX60Qh_183: ;}}
        NI64 olen_9;
        {
          {
            olen_9 = (*(&(*o_4).d_00.f64_0)).count_0;
            returnLabelX60Qh_186: ;}}
        switch (op_4){
          case IL64(16):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_6 = checkWalk_0_bufycwoyy1((&(*w_4)), xlen_9, ylen_9, olen_9);
              if  (X60QcanRaise_6) {
                return X60QcanRaise_6;}
              ;
              {
                NI64 k_118 = IL64(0);
                NB8 X60Qx_231 = nextRun_0_bufycwoyy1(w_4);
                if  (X60Qx_231) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_118 = (*w_4).i_0;
                      NI64 j_118 = (*w_4).j_0;
                      NI64 si_118 = (*w_4).si_0;
                      NI64 sj_118 = (*w_4).sj_0;
                      NI64 last_118 = ((NI64)(k_118 + (*w_4).n_0));
                      if  (k_118 < last_118) {
                        while  (NIM_TRUE) {
                          {
                            NF64 X60Qx_232 = unaryFloat_0_kerwu16of(IL64(16), xs_9[i_118]);
                            orow_9[k_118] = X60Qx_232;
                            i_118 = ((NI64)(i_118 + si_118));
                            j_118 = ((NI64)(j_118 + sj_118));
                            k_118 = ((NI64)(k_118 + IL64(1)));}
                          if (!(k_118 < last_118)) break;}}
                      ;
                      XC2QXB4Qlx_34: ;}
                    X60Qx_231 = nextRun_0_bufycwoyy1(w_4);
                    if (!(X60Qx_231)) break;}}
                ;
                XC2QXB4Qlx_32: ;}}}
          break;
          case IL64(27):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_7 = checkWalk_0_bufycwoyy1((&(*w_4)), xlen_9, ylen_9, olen_9);
              if  (X60QcanRaise_7) {
                return X60QcanRaise_7;}
              ;
              {
                NI64 k_119 = IL64(0);
                NB8 X60Qx_233 = nextRun_0_bufycwoyy1(w_4);
                if  (X60Qx_233) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_119 = (*w_4).i_0;
                      NI64 j_119 = (*w_4).j_0;
                      NI64 si_119 = (*w_4).si_0;
                      NI64 sj_119 = (*w_4).sj_0;
                      NI64 last_119 = ((NI64)(k_119 + (*w_4).n_0));
                      if  (k_119 < last_119) {
                        while  (NIM_TRUE) {
                          {
                            NF64 X60Qx_234 = unaryFloat_0_kerwu16of(IL64(27), xs_9[i_119]);
                            orow_9[k_119] = X60Qx_234;
                            i_119 = ((NI64)(i_119 + si_119));
                            j_119 = ((NI64)(j_119 + sj_119));
                            k_119 = ((NI64)(k_119 + IL64(1)));}
                          if (!(k_119 < last_119)) break;}}
                      ;
                      XC2QXB4Qlx_39: ;}
                    X60Qx_233 = nextRun_0_bufycwoyy1(w_4);
                    if (!(X60Qx_233)) break;}}
                ;
                XC2QXB4Qlx_37: ;}}}
          break;
          case IL64(28):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_8 = checkWalk_0_bufycwoyy1((&(*w_4)), xlen_9, ylen_9, olen_9);
              if  (X60QcanRaise_8) {
                return X60QcanRaise_8;}
              ;
              {
                NI64 k_120 = IL64(0);
                NB8 X60Qx_235 = nextRun_0_bufycwoyy1(w_4);
                if  (X60Qx_235) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_120 = (*w_4).i_0;
                      NI64 j_120 = (*w_4).j_0;
                      NI64 si_120 = (*w_4).si_0;
                      NI64 sj_120 = (*w_4).sj_0;
                      NI64 last_120 = ((NI64)(k_120 + (*w_4).n_0));
                      if  (k_120 < last_120) {
                        while  (NIM_TRUE) {
                          {
                            NF64 X60Qx_236 = unaryFloat_0_kerwu16of(IL64(28), xs_9[i_120]);
                            orow_9[k_120] = X60Qx_236;
                            i_120 = ((NI64)(i_120 + si_120));
                            j_120 = ((NI64)(j_120 + sj_120));
                            k_120 = ((NI64)(k_120 + IL64(1)));}
                          if (!(k_120 < last_120)) break;}}
                      ;
                      XC2QXB4Qlx_44: ;}
                    X60Qx_235 = nextRun_0_bufycwoyy1(w_4);
                    if (!(X60Qx_235)) break;}}
                ;
                XC2QXB4Qlx_42: ;}}}
          break;
          case IL64(29):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_9 = checkWalk_0_bufycwoyy1((&(*w_4)), xlen_9, ylen_9, olen_9);
              if  (X60QcanRaise_9) {
                return X60QcanRaise_9;}
              ;
              {
                NI64 k_121 = IL64(0);
                NB8 X60Qx_237 = nextRun_0_bufycwoyy1(w_4);
                if  (X60Qx_237) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_121 = (*w_4).i_0;
                      NI64 j_121 = (*w_4).j_0;
                      NI64 si_121 = (*w_4).si_0;
                      NI64 sj_121 = (*w_4).sj_0;
                      NI64 last_121 = ((NI64)(k_121 + (*w_4).n_0));
                      if  (k_121 < last_121) {
                        while  (NIM_TRUE) {
                          {
                            NF64 X60Qx_238 = unaryFloat_0_kerwu16of(IL64(29), xs_9[i_121]);
                            orow_9[k_121] = X60Qx_238;
                            i_121 = ((NI64)(i_121 + si_121));
                            j_121 = ((NI64)(j_121 + sj_121));
                            k_121 = ((NI64)(k_121 + IL64(1)));}
                          if (!(k_121 < last_121)) break;}}
                      ;
                      XC2QXB4Qlx_49: ;}
                    X60Qx_237 = nextRun_0_bufycwoyy1(w_4);
                    if (!(X60Qx_237)) break;}}
                ;
                XC2QXB4Qlx_47: ;}}}
          break;
          case IL64(30):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_10 = checkWalk_0_bufycwoyy1((&(*w_4)), xlen_9, ylen_9, olen_9);
              if  (X60QcanRaise_10) {
                return X60QcanRaise_10;}
              ;
              {
                NI64 k_122 = IL64(0);
                NB8 X60Qx_239 = nextRun_0_bufycwoyy1(w_4);
                if  (X60Qx_239) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_122 = (*w_4).i_0;
                      NI64 j_122 = (*w_4).j_0;
                      NI64 si_122 = (*w_4).si_0;
                      NI64 sj_122 = (*w_4).sj_0;
                      NI64 last_122 = ((NI64)(k_122 + (*w_4).n_0));
                      if  (k_122 < last_122) {
                        while  (NIM_TRUE) {
                          {
                            NF64 X60Qx_240 = unaryFloat_0_kerwu16of(IL64(30), xs_9[i_122]);
                            orow_9[k_122] = X60Qx_240;
                            i_122 = ((NI64)(i_122 + si_122));
                            j_122 = ((NI64)(j_122 + sj_122));
                            k_122 = ((NI64)(k_122 + IL64(1)));}
                          if (!(k_122 < last_122)) break;}}
                      ;
                      XC2QXB4Qlx_54: ;}
                    X60Qx_239 = nextRun_0_bufycwoyy1(w_4);
                    if (!(X60Qx_239)) break;}}
                ;
                XC2QXB4Qlx_52: ;}}}
          break;
          case IL64(33):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_11 = checkWalk_0_bufycwoyy1((&(*w_4)), xlen_9, ylen_9, olen_9);
              if  (X60QcanRaise_11) {
                return X60QcanRaise_11;}
              ;
              {
                NI64 k_123 = IL64(0);
                NB8 X60Qx_241 = nextRun_0_bufycwoyy1(w_4);
                if  (X60Qx_241) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_123 = (*w_4).i_0;
                      NI64 j_123 = (*w_4).j_0;
                      NI64 si_123 = (*w_4).si_0;
                      NI64 sj_123 = (*w_4).sj_0;
                      NI64 last_123 = ((NI64)(k_123 + (*w_4).n_0));
                      if  (k_123 < last_123) {
                        while  (NIM_TRUE) {
                          {
                            NF64 X60Qx_242 = unaryFloat_0_kerwu16of(IL64(33), xs_9[i_123]);
                            orow_9[k_123] = X60Qx_242;
                            i_123 = ((NI64)(i_123 + si_123));
                            j_123 = ((NI64)(j_123 + sj_123));
                            k_123 = ((NI64)(k_123 + IL64(1)));}
                          if (!(k_123 < last_123)) break;}}
                      ;
                      XC2QXB4Qlx_59: ;}
                    X60Qx_241 = nextRun_0_bufycwoyy1(w_4);
                    if (!(X60Qx_241)) break;}}
                ;
                XC2QXB4Qlx_57: ;}}}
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
ErrorCode_0_sysvq0asl signedFunction_0_funwde0u4(UnaryOp_0_opsouyxpu op_5, Walk_0_bufycwoyy1* w_5, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* x_5, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* o_5){
  switch ((*x_5).d_00.dtype_0){
    case IL64(1):
    {
      {
        NI8* xs_10;
        {
          {
            xs_10 = (*(&(*x_5).d_00.i8_0)).first_0;
            returnLabelX60Qh_189: ;}}
        NI8* ys_10;
        {
          {
            ys_10 = (*(&(*x_5).d_00.i8_0)).first_0;
            returnLabelX60Qh_192: ;}}
        NI8* os_0;
        {
          {
            os_0 = (*(&(*o_5).d_00.i8_0)).first_0;
            returnLabelX60Qh_195: ;}}
        NI64 xlen_10;
        {
          {
            xlen_10 = (*(&(*x_5).d_00.i8_0)).count_0;
            returnLabelX60Qh_198: ;}}
        NI64 ylen_10;
        {
          {
            ylen_10 = (*(&(*x_5).d_00.i8_0)).count_0;
            returnLabelX60Qh_201: ;}}
        NI64 olen_10;
        {
          {
            olen_10 = (*(&(*o_5).d_00.i8_0)).count_0;
            returnLabelX60Qh_204: ;}}
        switch (op_5){
          case IL64(0):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_0 = checkWalk_0_bufycwoyy1((&(*w_5)), xlen_10, ylen_10, olen_10);
              if  (X60QcanRaise_0) {
                return X60QcanRaise_0;}
              ;
              {
                NI64 k_124 = IL64(0);
                NB8 X60Qx_243 = nextRun_0_bufycwoyy1(w_5);
                if  (X60Qx_243) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_124 = (*w_5).i_0;
                      NI64 j_124 = (*w_5).j_0;
                      NI64 si_124 = (*w_5).si_0;
                      NI64 sj_124 = (*w_5).sj_0;
                      NI64 last_124 = ((NI64)(k_124 + (*w_5).n_0));
                      if  (k_124 < last_124) {
                        while  (NIM_TRUE) {
                          {
                            NI8 X60Qx_244 = minus_0_wraio4z7v1(((NI8)IL64(0)), xs_10[i_124]);
                            os_0[k_124] = X60Qx_244;
                            i_124 = ((NI64)(i_124 + si_124));
                            j_124 = ((NI64)(j_124 + sj_124));
                            k_124 = ((NI64)(k_124 + IL64(1)));}
                          if (!(k_124 < last_124)) break;}}
                      ;
                      XC2QXB4Qlx_4: ;}
                    X60Qx_243 = nextRun_0_bufycwoyy1(w_5);
                    if (!(X60Qx_243)) break;}}
                ;
                XC2QXB4Qlx_2: ;}}}
          break;
          case IL64(1):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_1 = checkWalk_0_bufycwoyy1((&(*w_5)), xlen_10, ylen_10, olen_10);
              if  (X60QcanRaise_1) {
                return X60QcanRaise_1;}
              ;
              {
                NI64 k_125 = IL64(0);
                NB8 X60Qx_245 = nextRun_0_bufycwoyy1(w_5);
                if  (X60Qx_245) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_125 = (*w_5).i_0;
                      NI64 j_125 = (*w_5).j_0;
                      NI64 si_125 = (*w_5).si_0;
                      NI64 sj_125 = (*w_5).sj_0;
                      NI64 last_125 = ((NI64)(k_125 + (*w_5).n_0));
                      if  (k_125 < last_125) {
                        while  (NIM_TRUE) {
                          {
                            NI8 X60Qx_246;
                            if  (xs_10[i_125] < ((NI8)IL64(0))) {
                              {
                                NI8 X60Qx_247 = minus_0_wraio4z7v1(((NI8)IL64(0)), xs_10[i_125]);
                                X60Qx_246 = X60Qx_247;}}
                            else {
                              {
                                X60Qx_246 = xs_10[i_125];}}
                            ;
                            os_0[k_125] = X60Qx_246;
                            i_125 = ((NI64)(i_125 + si_125));
                            j_125 = ((NI64)(j_125 + sj_125));
                            k_125 = ((NI64)(k_125 + IL64(1)));}
                          if (!(k_125 < last_125)) break;}}
                      ;
                      XC2QXB4Qlx_9: ;}
                    X60Qx_245 = nextRun_0_bufycwoyy1(w_5);
                    if (!(X60Qx_245)) break;}}
                ;
                XC2QXB4Qlx_7: ;}}}
          break;
          case IL64(31):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_2 = checkWalk_0_bufycwoyy1((&(*w_5)), xlen_10, ylen_10, olen_10);
              if  (X60QcanRaise_2) {
                return X60QcanRaise_2;}
              ;
              {
                NI64 k_126 = IL64(0);
                NB8 X60Qx_248 = nextRun_0_bufycwoyy1(w_5);
                if  (X60Qx_248) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_126 = (*w_5).i_0;
                      NI64 j_126 = (*w_5).j_0;
                      NI64 si_126 = (*w_5).si_0;
                      NI64 sj_126 = (*w_5).sj_0;
                      NI64 last_126 = ((NI64)(k_126 + (*w_5).n_0));
                      if  (k_126 < last_126) {
                        while  (NIM_TRUE) {
                          {
                            os_0[k_126] = ((NI8) ~ xs_10[i_126]);
                            i_126 = ((NI64)(i_126 + si_126));
                            j_126 = ((NI64)(j_126 + sj_126));
                            k_126 = ((NI64)(k_126 + IL64(1)));}
                          if (!(k_126 < last_126)) break;}}
                      ;
                      XC2QXB4Qlx_14: ;}
                    X60Qx_248 = nextRun_0_bufycwoyy1(w_5);
                    if (!(X60Qx_248)) break;}}
                ;
                XC2QXB4Qlx_12: ;}}}
          break;
          default:
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_3 = checkWalk_0_bufycwoyy1((&(*w_5)), xlen_10, ylen_10, olen_10);
              if  (X60QcanRaise_3) {
                return X60QcanRaise_3;}
              ;
              {
                NI64 k_127 = IL64(0);
                NB8 X60Qx_249 = nextRun_0_bufycwoyy1(w_5);
                if  (X60Qx_249) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_127 = (*w_5).i_0;
                      NI64 j_127 = (*w_5).j_0;
                      NI64 si_127 = (*w_5).si_0;
                      NI64 sj_127 = (*w_5).sj_0;
                      NI64 last_127 = ((NI64)(k_127 + (*w_5).n_0));
                      if  (k_127 < last_127) {
                        while  (NIM_TRUE) {
                          {
                            NI64 X60Qx_250 = unarySigned_0_kerwu16of(IL64(16), ((NI64)xs_10[i_127]), ((NI64)IL64(8)));
                            os_0[k_127] = ((NI8)X60Qx_250);
                            i_127 = ((NI64)(i_127 + si_127));
                            j_127 = ((NI64)(j_127 + sj_127));
                            k_127 = ((NI64)(k_127 + IL64(1)));}
                          if (!(k_127 < last_127)) break;}}
                      ;
                      XC2QXB4Qlx_19: ;}
                    X60Qx_249 = nextRun_0_bufycwoyy1(w_5);
                    if (!(X60Qx_249)) break;}}
                ;
                XC2QXB4Qlx_17: ;}}}
          break;}}}
    break;
    case IL64(2):
    {
      {
        NI16* xs_11;
        {
          {
            xs_11 = (*(&(*x_5).d_00.i16_0)).first_0;
            returnLabelX60Qh_207: ;}}
        NI16* ys_11;
        {
          {
            ys_11 = (*(&(*x_5).d_00.i16_0)).first_0;
            returnLabelX60Qh_210: ;}}
        NI16* os_1;
        {
          {
            os_1 = (*(&(*o_5).d_00.i16_0)).first_0;
            returnLabelX60Qh_213: ;}}
        NI64 xlen_11;
        {
          {
            xlen_11 = (*(&(*x_5).d_00.i16_0)).count_0;
            returnLabelX60Qh_216: ;}}
        NI64 ylen_11;
        {
          {
            ylen_11 = (*(&(*x_5).d_00.i16_0)).count_0;
            returnLabelX60Qh_219: ;}}
        NI64 olen_11;
        {
          {
            olen_11 = (*(&(*o_5).d_00.i16_0)).count_0;
            returnLabelX60Qh_222: ;}}
        switch (op_5){
          case IL64(0):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_4 = checkWalk_0_bufycwoyy1((&(*w_5)), xlen_11, ylen_11, olen_11);
              if  (X60QcanRaise_4) {
                return X60QcanRaise_4;}
              ;
              {
                NI64 k_128 = IL64(0);
                NB8 X60Qx_251 = nextRun_0_bufycwoyy1(w_5);
                if  (X60Qx_251) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_128 = (*w_5).i_0;
                      NI64 j_128 = (*w_5).j_0;
                      NI64 si_128 = (*w_5).si_0;
                      NI64 sj_128 = (*w_5).sj_0;
                      NI64 last_128 = ((NI64)(k_128 + (*w_5).n_0));
                      if  (k_128 < last_128) {
                        while  (NIM_TRUE) {
                          {
                            NI16 X60Qx_252 = minus_1_wraio4z7v1(((NI16)IL64(0)), xs_11[i_128]);
                            os_1[k_128] = X60Qx_252;
                            i_128 = ((NI64)(i_128 + si_128));
                            j_128 = ((NI64)(j_128 + sj_128));
                            k_128 = ((NI64)(k_128 + IL64(1)));}
                          if (!(k_128 < last_128)) break;}}
                      ;
                      XC2QXB4Qlx_24: ;}
                    X60Qx_251 = nextRun_0_bufycwoyy1(w_5);
                    if (!(X60Qx_251)) break;}}
                ;
                XC2QXB4Qlx_22: ;}}}
          break;
          case IL64(1):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_5 = checkWalk_0_bufycwoyy1((&(*w_5)), xlen_11, ylen_11, olen_11);
              if  (X60QcanRaise_5) {
                return X60QcanRaise_5;}
              ;
              {
                NI64 k_129 = IL64(0);
                NB8 X60Qx_253 = nextRun_0_bufycwoyy1(w_5);
                if  (X60Qx_253) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_129 = (*w_5).i_0;
                      NI64 j_129 = (*w_5).j_0;
                      NI64 si_129 = (*w_5).si_0;
                      NI64 sj_129 = (*w_5).sj_0;
                      NI64 last_129 = ((NI64)(k_129 + (*w_5).n_0));
                      if  (k_129 < last_129) {
                        while  (NIM_TRUE) {
                          {
                            NI16 X60Qx_254;
                            if  (xs_11[i_129] < ((NI16)IL64(0))) {
                              {
                                NI16 X60Qx_255 = minus_1_wraio4z7v1(((NI16)IL64(0)), xs_11[i_129]);
                                X60Qx_254 = X60Qx_255;}}
                            else {
                              {
                                X60Qx_254 = xs_11[i_129];}}
                            ;
                            os_1[k_129] = X60Qx_254;
                            i_129 = ((NI64)(i_129 + si_129));
                            j_129 = ((NI64)(j_129 + sj_129));
                            k_129 = ((NI64)(k_129 + IL64(1)));}
                          if (!(k_129 < last_129)) break;}}
                      ;
                      XC2QXB4Qlx_29: ;}
                    X60Qx_253 = nextRun_0_bufycwoyy1(w_5);
                    if (!(X60Qx_253)) break;}}
                ;
                XC2QXB4Qlx_27: ;}}}
          break;
          case IL64(31):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_6 = checkWalk_0_bufycwoyy1((&(*w_5)), xlen_11, ylen_11, olen_11);
              if  (X60QcanRaise_6) {
                return X60QcanRaise_6;}
              ;
              {
                NI64 k_130 = IL64(0);
                NB8 X60Qx_256 = nextRun_0_bufycwoyy1(w_5);
                if  (X60Qx_256) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_130 = (*w_5).i_0;
                      NI64 j_130 = (*w_5).j_0;
                      NI64 si_130 = (*w_5).si_0;
                      NI64 sj_130 = (*w_5).sj_0;
                      NI64 last_130 = ((NI64)(k_130 + (*w_5).n_0));
                      if  (k_130 < last_130) {
                        while  (NIM_TRUE) {
                          {
                            os_1[k_130] = ((NI16) ~ xs_11[i_130]);
                            i_130 = ((NI64)(i_130 + si_130));
                            j_130 = ((NI64)(j_130 + sj_130));
                            k_130 = ((NI64)(k_130 + IL64(1)));}
                          if (!(k_130 < last_130)) break;}}
                      ;
                      XC2QXB4Qlx_34: ;}
                    X60Qx_256 = nextRun_0_bufycwoyy1(w_5);
                    if (!(X60Qx_256)) break;}}
                ;
                XC2QXB4Qlx_32: ;}}}
          break;
          default:
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_7 = checkWalk_0_bufycwoyy1((&(*w_5)), xlen_11, ylen_11, olen_11);
              if  (X60QcanRaise_7) {
                return X60QcanRaise_7;}
              ;
              {
                NI64 k_131 = IL64(0);
                NB8 X60Qx_257 = nextRun_0_bufycwoyy1(w_5);
                if  (X60Qx_257) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_131 = (*w_5).i_0;
                      NI64 j_131 = (*w_5).j_0;
                      NI64 si_131 = (*w_5).si_0;
                      NI64 sj_131 = (*w_5).sj_0;
                      NI64 last_131 = ((NI64)(k_131 + (*w_5).n_0));
                      if  (k_131 < last_131) {
                        while  (NIM_TRUE) {
                          {
                            NI64 X60Qx_258 = unarySigned_0_kerwu16of(IL64(16), ((NI64)xs_11[i_131]), ((NI64)IL64(16)));
                            os_1[k_131] = ((NI16)X60Qx_258);
                            i_131 = ((NI64)(i_131 + si_131));
                            j_131 = ((NI64)(j_131 + sj_131));
                            k_131 = ((NI64)(k_131 + IL64(1)));}
                          if (!(k_131 < last_131)) break;}}
                      ;
                      XC2QXB4Qlx_39: ;}
                    X60Qx_257 = nextRun_0_bufycwoyy1(w_5);
                    if (!(X60Qx_257)) break;}}
                ;
                XC2QXB4Qlx_37: ;}}}
          break;}}}
    break;
    case IL64(3):
    {
      {
        NI32* xs_12;
        {
          {
            xs_12 = (*(&(*x_5).d_00.i32_0)).first_0;
            returnLabelX60Qh_225: ;}}
        NI32* ys_12;
        {
          {
            ys_12 = (*(&(*x_5).d_00.i32_0)).first_0;
            returnLabelX60Qh_228: ;}}
        NI32* os_2;
        {
          {
            os_2 = (*(&(*o_5).d_00.i32_0)).first_0;
            returnLabelX60Qh_231: ;}}
        NI64 xlen_12;
        {
          {
            xlen_12 = (*(&(*x_5).d_00.i32_0)).count_0;
            returnLabelX60Qh_234: ;}}
        NI64 ylen_12;
        {
          {
            ylen_12 = (*(&(*x_5).d_00.i32_0)).count_0;
            returnLabelX60Qh_237: ;}}
        NI64 olen_12;
        {
          {
            olen_12 = (*(&(*o_5).d_00.i32_0)).count_0;
            returnLabelX60Qh_240: ;}}
        switch (op_5){
          case IL64(0):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_8 = checkWalk_0_bufycwoyy1((&(*w_5)), xlen_12, ylen_12, olen_12);
              if  (X60QcanRaise_8) {
                return X60QcanRaise_8;}
              ;
              {
                NI64 k_132 = IL64(0);
                NB8 X60Qx_259 = nextRun_0_bufycwoyy1(w_5);
                if  (X60Qx_259) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_132 = (*w_5).i_0;
                      NI64 j_132 = (*w_5).j_0;
                      NI64 si_132 = (*w_5).si_0;
                      NI64 sj_132 = (*w_5).sj_0;
                      NI64 last_132 = ((NI64)(k_132 + (*w_5).n_0));
                      if  (k_132 < last_132) {
                        while  (NIM_TRUE) {
                          {
                            NI32 X60Qx_260 = minus_2_wraio4z7v1(((NI32)IL64(0)), xs_12[i_132]);
                            os_2[k_132] = X60Qx_260;
                            i_132 = ((NI64)(i_132 + si_132));
                            j_132 = ((NI64)(j_132 + sj_132));
                            k_132 = ((NI64)(k_132 + IL64(1)));}
                          if (!(k_132 < last_132)) break;}}
                      ;
                      XC2QXB4Qlx_44: ;}
                    X60Qx_259 = nextRun_0_bufycwoyy1(w_5);
                    if (!(X60Qx_259)) break;}}
                ;
                XC2QXB4Qlx_42: ;}}}
          break;
          case IL64(1):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_9 = checkWalk_0_bufycwoyy1((&(*w_5)), xlen_12, ylen_12, olen_12);
              if  (X60QcanRaise_9) {
                return X60QcanRaise_9;}
              ;
              {
                NI64 k_133 = IL64(0);
                NB8 X60Qx_261 = nextRun_0_bufycwoyy1(w_5);
                if  (X60Qx_261) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_133 = (*w_5).i_0;
                      NI64 j_133 = (*w_5).j_0;
                      NI64 si_133 = (*w_5).si_0;
                      NI64 sj_133 = (*w_5).sj_0;
                      NI64 last_133 = ((NI64)(k_133 + (*w_5).n_0));
                      if  (k_133 < last_133) {
                        while  (NIM_TRUE) {
                          {
                            NI32 X60Qx_262;
                            if  (xs_12[i_133] < ((NI32)IL64(0))) {
                              {
                                NI32 X60Qx_263 = minus_2_wraio4z7v1(((NI32)IL64(0)), xs_12[i_133]);
                                X60Qx_262 = X60Qx_263;}}
                            else {
                              {
                                X60Qx_262 = xs_12[i_133];}}
                            ;
                            os_2[k_133] = X60Qx_262;
                            i_133 = ((NI64)(i_133 + si_133));
                            j_133 = ((NI64)(j_133 + sj_133));
                            k_133 = ((NI64)(k_133 + IL64(1)));}
                          if (!(k_133 < last_133)) break;}}
                      ;
                      XC2QXB4Qlx_49: ;}
                    X60Qx_261 = nextRun_0_bufycwoyy1(w_5);
                    if (!(X60Qx_261)) break;}}
                ;
                XC2QXB4Qlx_47: ;}}}
          break;
          case IL64(31):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_10 = checkWalk_0_bufycwoyy1((&(*w_5)), xlen_12, ylen_12, olen_12);
              if  (X60QcanRaise_10) {
                return X60QcanRaise_10;}
              ;
              {
                NI64 k_134 = IL64(0);
                NB8 X60Qx_264 = nextRun_0_bufycwoyy1(w_5);
                if  (X60Qx_264) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_134 = (*w_5).i_0;
                      NI64 j_134 = (*w_5).j_0;
                      NI64 si_134 = (*w_5).si_0;
                      NI64 sj_134 = (*w_5).sj_0;
                      NI64 last_134 = ((NI64)(k_134 + (*w_5).n_0));
                      if  (k_134 < last_134) {
                        while  (NIM_TRUE) {
                          {
                            os_2[k_134] = ((NI32) ~ xs_12[i_134]);
                            i_134 = ((NI64)(i_134 + si_134));
                            j_134 = ((NI64)(j_134 + sj_134));
                            k_134 = ((NI64)(k_134 + IL64(1)));}
                          if (!(k_134 < last_134)) break;}}
                      ;
                      XC2QXB4Qlx_54: ;}
                    X60Qx_264 = nextRun_0_bufycwoyy1(w_5);
                    if (!(X60Qx_264)) break;}}
                ;
                XC2QXB4Qlx_52: ;}}}
          break;
          default:
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_11 = checkWalk_0_bufycwoyy1((&(*w_5)), xlen_12, ylen_12, olen_12);
              if  (X60QcanRaise_11) {
                return X60QcanRaise_11;}
              ;
              {
                NI64 k_135 = IL64(0);
                NB8 X60Qx_265 = nextRun_0_bufycwoyy1(w_5);
                if  (X60Qx_265) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_135 = (*w_5).i_0;
                      NI64 j_135 = (*w_5).j_0;
                      NI64 si_135 = (*w_5).si_0;
                      NI64 sj_135 = (*w_5).sj_0;
                      NI64 last_135 = ((NI64)(k_135 + (*w_5).n_0));
                      if  (k_135 < last_135) {
                        while  (NIM_TRUE) {
                          {
                            NI64 X60Qx_266 = unarySigned_0_kerwu16of(IL64(16), ((NI64)xs_12[i_135]), ((NI64)IL64(32)));
                            os_2[k_135] = ((NI32)X60Qx_266);
                            i_135 = ((NI64)(i_135 + si_135));
                            j_135 = ((NI64)(j_135 + sj_135));
                            k_135 = ((NI64)(k_135 + IL64(1)));}
                          if (!(k_135 < last_135)) break;}}
                      ;
                      XC2QXB4Qlx_59: ;}
                    X60Qx_265 = nextRun_0_bufycwoyy1(w_5);
                    if (!(X60Qx_265)) break;}}
                ;
                XC2QXB4Qlx_57: ;}}}
          break;}}}
    break;
    case IL64(4):
    {
      {
        NI64* xs_13;
        {
          {
            xs_13 = (*(&(*x_5).d_00.i64_0)).first_0;
            returnLabelX60Qh_243: ;}}
        NI64* ys_13;
        {
          {
            ys_13 = (*(&(*x_5).d_00.i64_0)).first_0;
            returnLabelX60Qh_246: ;}}
        NI64* os_3;
        {
          {
            os_3 = (*(&(*o_5).d_00.i64_0)).first_0;
            returnLabelX60Qh_249: ;}}
        NI64 xlen_13;
        {
          {
            xlen_13 = (*(&(*x_5).d_00.i64_0)).count_0;
            returnLabelX60Qh_252: ;}}
        NI64 ylen_13;
        {
          {
            ylen_13 = (*(&(*x_5).d_00.i64_0)).count_0;
            returnLabelX60Qh_255: ;}}
        NI64 olen_13;
        {
          {
            olen_13 = (*(&(*o_5).d_00.i64_0)).count_0;
            returnLabelX60Qh_258: ;}}
        switch (op_5){
          case IL64(0):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_12 = checkWalk_0_bufycwoyy1((&(*w_5)), xlen_13, ylen_13, olen_13);
              if  (X60QcanRaise_12) {
                return X60QcanRaise_12;}
              ;
              {
                NI64 k_136 = IL64(0);
                NB8 X60Qx_267 = nextRun_0_bufycwoyy1(w_5);
                if  (X60Qx_267) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_136 = (*w_5).i_0;
                      NI64 j_136 = (*w_5).j_0;
                      NI64 si_136 = (*w_5).si_0;
                      NI64 sj_136 = (*w_5).sj_0;
                      NI64 last_136 = ((NI64)(k_136 + (*w_5).n_0));
                      if  (k_136 < last_136) {
                        while  (NIM_TRUE) {
                          {
                            NI64 X60Qx_268 = minus_3_wraio4z7v1(((NI64)IL64(0)), xs_13[i_136]);
                            os_3[k_136] = X60Qx_268;
                            i_136 = ((NI64)(i_136 + si_136));
                            j_136 = ((NI64)(j_136 + sj_136));
                            k_136 = ((NI64)(k_136 + IL64(1)));}
                          if (!(k_136 < last_136)) break;}}
                      ;
                      XC2QXB4Qlx_64: ;}
                    X60Qx_267 = nextRun_0_bufycwoyy1(w_5);
                    if (!(X60Qx_267)) break;}}
                ;
                XC2QXB4Qlx_62: ;}}}
          break;
          case IL64(1):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_13 = checkWalk_0_bufycwoyy1((&(*w_5)), xlen_13, ylen_13, olen_13);
              if  (X60QcanRaise_13) {
                return X60QcanRaise_13;}
              ;
              {
                NI64 k_137 = IL64(0);
                NB8 X60Qx_269 = nextRun_0_bufycwoyy1(w_5);
                if  (X60Qx_269) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_137 = (*w_5).i_0;
                      NI64 j_137 = (*w_5).j_0;
                      NI64 si_137 = (*w_5).si_0;
                      NI64 sj_137 = (*w_5).sj_0;
                      NI64 last_137 = ((NI64)(k_137 + (*w_5).n_0));
                      if  (k_137 < last_137) {
                        while  (NIM_TRUE) {
                          {
                            NI64 X60Qx_270;
                            if  (xs_13[i_137] < ((NI64)IL64(0))) {
                              {
                                NI64 X60Qx_271 = minus_3_wraio4z7v1(((NI64)IL64(0)), xs_13[i_137]);
                                X60Qx_270 = X60Qx_271;}}
                            else {
                              {
                                X60Qx_270 = xs_13[i_137];}}
                            ;
                            os_3[k_137] = X60Qx_270;
                            i_137 = ((NI64)(i_137 + si_137));
                            j_137 = ((NI64)(j_137 + sj_137));
                            k_137 = ((NI64)(k_137 + IL64(1)));}
                          if (!(k_137 < last_137)) break;}}
                      ;
                      XC2QXB4Qlx_69: ;}
                    X60Qx_269 = nextRun_0_bufycwoyy1(w_5);
                    if (!(X60Qx_269)) break;}}
                ;
                XC2QXB4Qlx_67: ;}}}
          break;
          case IL64(31):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_14 = checkWalk_0_bufycwoyy1((&(*w_5)), xlen_13, ylen_13, olen_13);
              if  (X60QcanRaise_14) {
                return X60QcanRaise_14;}
              ;
              {
                NI64 k_138 = IL64(0);
                NB8 X60Qx_272 = nextRun_0_bufycwoyy1(w_5);
                if  (X60Qx_272) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_138 = (*w_5).i_0;
                      NI64 j_138 = (*w_5).j_0;
                      NI64 si_138 = (*w_5).si_0;
                      NI64 sj_138 = (*w_5).sj_0;
                      NI64 last_138 = ((NI64)(k_138 + (*w_5).n_0));
                      if  (k_138 < last_138) {
                        while  (NIM_TRUE) {
                          {
                            os_3[k_138] = ((NI64) ~ xs_13[i_138]);
                            i_138 = ((NI64)(i_138 + si_138));
                            j_138 = ((NI64)(j_138 + sj_138));
                            k_138 = ((NI64)(k_138 + IL64(1)));}
                          if (!(k_138 < last_138)) break;}}
                      ;
                      XC2QXB4Qlx_74: ;}
                    X60Qx_272 = nextRun_0_bufycwoyy1(w_5);
                    if (!(X60Qx_272)) break;}}
                ;
                XC2QXB4Qlx_72: ;}}}
          break;
          default:
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_15 = checkWalk_0_bufycwoyy1((&(*w_5)), xlen_13, ylen_13, olen_13);
              if  (X60QcanRaise_15) {
                return X60QcanRaise_15;}
              ;
              {
                NI64 k_139 = IL64(0);
                NB8 X60Qx_273 = nextRun_0_bufycwoyy1(w_5);
                if  (X60Qx_273) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_139 = (*w_5).i_0;
                      NI64 j_139 = (*w_5).j_0;
                      NI64 si_139 = (*w_5).si_0;
                      NI64 sj_139 = (*w_5).sj_0;
                      NI64 last_139 = ((NI64)(k_139 + (*w_5).n_0));
                      if  (k_139 < last_139) {
                        while  (NIM_TRUE) {
                          {
                            NI64 X60Qx_274 = unarySigned_0_kerwu16of(IL64(16), xs_13[i_139], ((NI64)IL64(64)));
                            os_3[k_139] = X60Qx_274;
                            i_139 = ((NI64)(i_139 + si_139));
                            j_139 = ((NI64)(j_139 + sj_139));
                            k_139 = ((NI64)(k_139 + IL64(1)));}
                          if (!(k_139 < last_139)) break;}}
                      ;
                      XC2QXB4Qlx_79: ;}
                    X60Qx_273 = nextRun_0_bufycwoyy1(w_5);
                    if (!(X60Qx_273)) break;}}
                ;
                XC2QXB4Qlx_77: ;}}}
          break;}}}
    break;
    default:
    {
      {
        }}
    break;}
  return IL64(0);}
ErrorCode_0_sysvq0asl unsignedFunction_0_funwde0u4(UnaryOp_0_opsouyxpu op_6, Walk_0_bufycwoyy1* w_6, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* x_6, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* o_6){
  switch ((*x_6).d_00.dtype_0){
    case IL64(5):
    {
      {
        NU8* xs_14;
        {
          {
            xs_14 = (*(&(*x_6).d_00.u8_0)).first_0;
            returnLabelX60Qh_261: ;}}
        NU8* ys_14;
        {
          {
            ys_14 = (*(&(*x_6).d_00.u8_0)).first_0;
            returnLabelX60Qh_264: ;}}
        NU8* os_4;
        {
          {
            os_4 = (*(&(*o_6).d_00.u8_0)).first_0;
            returnLabelX60Qh_267: ;}}
        NI64 xlen_14;
        {
          {
            xlen_14 = (*(&(*x_6).d_00.u8_0)).count_0;
            returnLabelX60Qh_270: ;}}
        NI64 ylen_14;
        {
          {
            ylen_14 = (*(&(*x_6).d_00.u8_0)).count_0;
            returnLabelX60Qh_273: ;}}
        NI64 olen_14;
        {
          {
            olen_14 = (*(&(*o_6).d_00.u8_0)).count_0;
            returnLabelX60Qh_276: ;}}
        switch (op_6){
          case IL64(0):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_0 = checkWalk_0_bufycwoyy1((&(*w_6)), xlen_14, ylen_14, olen_14);
              if  (X60QcanRaise_0) {
                return X60QcanRaise_0;}
              ;
              {
                NI64 k_140 = IL64(0);
                NB8 X60Qx_275 = nextRun_0_bufycwoyy1(w_6);
                if  (X60Qx_275) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_140 = (*w_6).i_0;
                      NI64 j_140 = (*w_6).j_0;
                      NI64 si_140 = (*w_6).si_0;
                      NI64 sj_140 = (*w_6).sj_0;
                      NI64 last_140 = ((NI64)(k_140 + (*w_6).n_0));
                      if  (k_140 < last_140) {
                        while  (NIM_TRUE) {
                          {
                            NU8 X60Qx_276 = minus_4_wraio4z7v1(((NU8)0ull), xs_14[i_140]);
                            os_4[k_140] = X60Qx_276;
                            i_140 = ((NI64)(i_140 + si_140));
                            j_140 = ((NI64)(j_140 + sj_140));
                            k_140 = ((NI64)(k_140 + IL64(1)));}
                          if (!(k_140 < last_140)) break;}}
                      ;
                      XC2QXB4Qlx_4: ;}
                    X60Qx_275 = nextRun_0_bufycwoyy1(w_6);
                    if (!(X60Qx_275)) break;}}
                ;
                XC2QXB4Qlx_2: ;}}}
          break;
          case IL64(1):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_1 = checkWalk_0_bufycwoyy1((&(*w_6)), xlen_14, ylen_14, olen_14);
              if  (X60QcanRaise_1) {
                return X60QcanRaise_1;}
              ;
              {
                NI64 k_141 = IL64(0);
                NB8 X60Qx_277 = nextRun_0_bufycwoyy1(w_6);
                if  (X60Qx_277) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_141 = (*w_6).i_0;
                      NI64 j_141 = (*w_6).j_0;
                      NI64 si_141 = (*w_6).si_0;
                      NI64 sj_141 = (*w_6).sj_0;
                      NI64 last_141 = ((NI64)(k_141 + (*w_6).n_0));
                      if  (k_141 < last_141) {
                        while  (NIM_TRUE) {
                          {
                            os_4[k_141] = xs_14[i_141];
                            i_141 = ((NI64)(i_141 + si_141));
                            j_141 = ((NI64)(j_141 + sj_141));
                            k_141 = ((NI64)(k_141 + IL64(1)));}
                          if (!(k_141 < last_141)) break;}}
                      ;
                      XC2QXB4Qlx_9: ;}
                    X60Qx_277 = nextRun_0_bufycwoyy1(w_6);
                    if (!(X60Qx_277)) break;}}
                ;
                XC2QXB4Qlx_7: ;}}}
          break;
          case IL64(31):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_2 = checkWalk_0_bufycwoyy1((&(*w_6)), xlen_14, ylen_14, olen_14);
              if  (X60QcanRaise_2) {
                return X60QcanRaise_2;}
              ;
              {
                NI64 k_142 = IL64(0);
                NB8 X60Qx_278 = nextRun_0_bufycwoyy1(w_6);
                if  (X60Qx_278) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_142 = (*w_6).i_0;
                      NI64 j_142 = (*w_6).j_0;
                      NI64 si_142 = (*w_6).si_0;
                      NI64 sj_142 = (*w_6).sj_0;
                      NI64 last_142 = ((NI64)(k_142 + (*w_6).n_0));
                      if  (k_142 < last_142) {
                        while  (NIM_TRUE) {
                          {
                            os_4[k_142] = ((NU8) ~ xs_14[i_142]);
                            i_142 = ((NI64)(i_142 + si_142));
                            j_142 = ((NI64)(j_142 + sj_142));
                            k_142 = ((NI64)(k_142 + IL64(1)));}
                          if (!(k_142 < last_142)) break;}}
                      ;
                      XC2QXB4Qlx_14: ;}
                    X60Qx_278 = nextRun_0_bufycwoyy1(w_6);
                    if (!(X60Qx_278)) break;}}
                ;
                XC2QXB4Qlx_12: ;}}}
          break;
          default:
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_3 = checkWalk_0_bufycwoyy1((&(*w_6)), xlen_14, ylen_14, olen_14);
              if  (X60QcanRaise_3) {
                return X60QcanRaise_3;}
              ;
              {
                NI64 k_143 = IL64(0);
                NB8 X60Qx_279 = nextRun_0_bufycwoyy1(w_6);
                if  (X60Qx_279) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_143 = (*w_6).i_0;
                      NI64 j_143 = (*w_6).j_0;
                      NI64 si_143 = (*w_6).si_0;
                      NI64 sj_143 = (*w_6).sj_0;
                      NI64 last_143 = ((NI64)(k_143 + (*w_6).n_0));
                      if  (k_143 < last_143) {
                        while  (NIM_TRUE) {
                          {
                            NU64 X60Qx_280 = unaryUnsigned_0_kerwu16of(IL64(16), ((NU64)xs_14[i_143]), ((NI64)IL64(8)));
                            os_4[k_143] = ((NU8)X60Qx_280);
                            i_143 = ((NI64)(i_143 + si_143));
                            j_143 = ((NI64)(j_143 + sj_143));
                            k_143 = ((NI64)(k_143 + IL64(1)));}
                          if (!(k_143 < last_143)) break;}}
                      ;
                      XC2QXB4Qlx_19: ;}
                    X60Qx_279 = nextRun_0_bufycwoyy1(w_6);
                    if (!(X60Qx_279)) break;}}
                ;
                XC2QXB4Qlx_17: ;}}}
          break;}}}
    break;
    case IL64(6):
    {
      {
        NU16* xs_15;
        {
          {
            xs_15 = (*(&(*x_6).d_00.u16_0)).first_0;
            returnLabelX60Qh_279: ;}}
        NU16* ys_15;
        {
          {
            ys_15 = (*(&(*x_6).d_00.u16_0)).first_0;
            returnLabelX60Qh_282: ;}}
        NU16* os_5;
        {
          {
            os_5 = (*(&(*o_6).d_00.u16_0)).first_0;
            returnLabelX60Qh_285: ;}}
        NI64 xlen_15;
        {
          {
            xlen_15 = (*(&(*x_6).d_00.u16_0)).count_0;
            returnLabelX60Qh_288: ;}}
        NI64 ylen_15;
        {
          {
            ylen_15 = (*(&(*x_6).d_00.u16_0)).count_0;
            returnLabelX60Qh_291: ;}}
        NI64 olen_15;
        {
          {
            olen_15 = (*(&(*o_6).d_00.u16_0)).count_0;
            returnLabelX60Qh_294: ;}}
        switch (op_6){
          case IL64(0):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_4 = checkWalk_0_bufycwoyy1((&(*w_6)), xlen_15, ylen_15, olen_15);
              if  (X60QcanRaise_4) {
                return X60QcanRaise_4;}
              ;
              {
                NI64 k_144 = IL64(0);
                NB8 X60Qx_281 = nextRun_0_bufycwoyy1(w_6);
                if  (X60Qx_281) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_144 = (*w_6).i_0;
                      NI64 j_144 = (*w_6).j_0;
                      NI64 si_144 = (*w_6).si_0;
                      NI64 sj_144 = (*w_6).sj_0;
                      NI64 last_144 = ((NI64)(k_144 + (*w_6).n_0));
                      if  (k_144 < last_144) {
                        while  (NIM_TRUE) {
                          {
                            NU16 X60Qx_282 = minus_5_wraio4z7v1(((NU16)0ull), xs_15[i_144]);
                            os_5[k_144] = X60Qx_282;
                            i_144 = ((NI64)(i_144 + si_144));
                            j_144 = ((NI64)(j_144 + sj_144));
                            k_144 = ((NI64)(k_144 + IL64(1)));}
                          if (!(k_144 < last_144)) break;}}
                      ;
                      XC2QXB4Qlx_24: ;}
                    X60Qx_281 = nextRun_0_bufycwoyy1(w_6);
                    if (!(X60Qx_281)) break;}}
                ;
                XC2QXB4Qlx_22: ;}}}
          break;
          case IL64(1):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_5 = checkWalk_0_bufycwoyy1((&(*w_6)), xlen_15, ylen_15, olen_15);
              if  (X60QcanRaise_5) {
                return X60QcanRaise_5;}
              ;
              {
                NI64 k_145 = IL64(0);
                NB8 X60Qx_283 = nextRun_0_bufycwoyy1(w_6);
                if  (X60Qx_283) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_145 = (*w_6).i_0;
                      NI64 j_145 = (*w_6).j_0;
                      NI64 si_145 = (*w_6).si_0;
                      NI64 sj_145 = (*w_6).sj_0;
                      NI64 last_145 = ((NI64)(k_145 + (*w_6).n_0));
                      if  (k_145 < last_145) {
                        while  (NIM_TRUE) {
                          {
                            os_5[k_145] = xs_15[i_145];
                            i_145 = ((NI64)(i_145 + si_145));
                            j_145 = ((NI64)(j_145 + sj_145));
                            k_145 = ((NI64)(k_145 + IL64(1)));}
                          if (!(k_145 < last_145)) break;}}
                      ;
                      XC2QXB4Qlx_29: ;}
                    X60Qx_283 = nextRun_0_bufycwoyy1(w_6);
                    if (!(X60Qx_283)) break;}}
                ;
                XC2QXB4Qlx_27: ;}}}
          break;
          case IL64(31):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_6 = checkWalk_0_bufycwoyy1((&(*w_6)), xlen_15, ylen_15, olen_15);
              if  (X60QcanRaise_6) {
                return X60QcanRaise_6;}
              ;
              {
                NI64 k_146 = IL64(0);
                NB8 X60Qx_284 = nextRun_0_bufycwoyy1(w_6);
                if  (X60Qx_284) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_146 = (*w_6).i_0;
                      NI64 j_146 = (*w_6).j_0;
                      NI64 si_146 = (*w_6).si_0;
                      NI64 sj_146 = (*w_6).sj_0;
                      NI64 last_146 = ((NI64)(k_146 + (*w_6).n_0));
                      if  (k_146 < last_146) {
                        while  (NIM_TRUE) {
                          {
                            os_5[k_146] = ((NU16) ~ xs_15[i_146]);
                            i_146 = ((NI64)(i_146 + si_146));
                            j_146 = ((NI64)(j_146 + sj_146));
                            k_146 = ((NI64)(k_146 + IL64(1)));}
                          if (!(k_146 < last_146)) break;}}
                      ;
                      XC2QXB4Qlx_34: ;}
                    X60Qx_284 = nextRun_0_bufycwoyy1(w_6);
                    if (!(X60Qx_284)) break;}}
                ;
                XC2QXB4Qlx_32: ;}}}
          break;
          default:
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_7 = checkWalk_0_bufycwoyy1((&(*w_6)), xlen_15, ylen_15, olen_15);
              if  (X60QcanRaise_7) {
                return X60QcanRaise_7;}
              ;
              {
                NI64 k_147 = IL64(0);
                NB8 X60Qx_285 = nextRun_0_bufycwoyy1(w_6);
                if  (X60Qx_285) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_147 = (*w_6).i_0;
                      NI64 j_147 = (*w_6).j_0;
                      NI64 si_147 = (*w_6).si_0;
                      NI64 sj_147 = (*w_6).sj_0;
                      NI64 last_147 = ((NI64)(k_147 + (*w_6).n_0));
                      if  (k_147 < last_147) {
                        while  (NIM_TRUE) {
                          {
                            NU64 X60Qx_286 = unaryUnsigned_0_kerwu16of(IL64(16), ((NU64)xs_15[i_147]), ((NI64)IL64(16)));
                            os_5[k_147] = ((NU16)X60Qx_286);
                            i_147 = ((NI64)(i_147 + si_147));
                            j_147 = ((NI64)(j_147 + sj_147));
                            k_147 = ((NI64)(k_147 + IL64(1)));}
                          if (!(k_147 < last_147)) break;}}
                      ;
                      XC2QXB4Qlx_39: ;}
                    X60Qx_285 = nextRun_0_bufycwoyy1(w_6);
                    if (!(X60Qx_285)) break;}}
                ;
                XC2QXB4Qlx_37: ;}}}
          break;}}}
    break;
    case IL64(7):
    {
      {
        NU32* xs_16;
        {
          {
            xs_16 = (*(&(*x_6).d_00.u32_0)).first_0;
            returnLabelX60Qh_297: ;}}
        NU32* ys_16;
        {
          {
            ys_16 = (*(&(*x_6).d_00.u32_0)).first_0;
            returnLabelX60Qh_300: ;}}
        NU32* os_6;
        {
          {
            os_6 = (*(&(*o_6).d_00.u32_0)).first_0;
            returnLabelX60Qh_303: ;}}
        NI64 xlen_16;
        {
          {
            xlen_16 = (*(&(*x_6).d_00.u32_0)).count_0;
            returnLabelX60Qh_306: ;}}
        NI64 ylen_16;
        {
          {
            ylen_16 = (*(&(*x_6).d_00.u32_0)).count_0;
            returnLabelX60Qh_309: ;}}
        NI64 olen_16;
        {
          {
            olen_16 = (*(&(*o_6).d_00.u32_0)).count_0;
            returnLabelX60Qh_312: ;}}
        switch (op_6){
          case IL64(0):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_8 = checkWalk_0_bufycwoyy1((&(*w_6)), xlen_16, ylen_16, olen_16);
              if  (X60QcanRaise_8) {
                return X60QcanRaise_8;}
              ;
              {
                NI64 k_148 = IL64(0);
                NB8 X60Qx_287 = nextRun_0_bufycwoyy1(w_6);
                if  (X60Qx_287) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_148 = (*w_6).i_0;
                      NI64 j_148 = (*w_6).j_0;
                      NI64 si_148 = (*w_6).si_0;
                      NI64 sj_148 = (*w_6).sj_0;
                      NI64 last_148 = ((NI64)(k_148 + (*w_6).n_0));
                      if  (k_148 < last_148) {
                        while  (NIM_TRUE) {
                          {
                            NU32 X60Qx_288 = minus_6_wraio4z7v1(((NU32)0ull), xs_16[i_148]);
                            os_6[k_148] = X60Qx_288;
                            i_148 = ((NI64)(i_148 + si_148));
                            j_148 = ((NI64)(j_148 + sj_148));
                            k_148 = ((NI64)(k_148 + IL64(1)));}
                          if (!(k_148 < last_148)) break;}}
                      ;
                      XC2QXB4Qlx_44: ;}
                    X60Qx_287 = nextRun_0_bufycwoyy1(w_6);
                    if (!(X60Qx_287)) break;}}
                ;
                XC2QXB4Qlx_42: ;}}}
          break;
          case IL64(1):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_9 = checkWalk_0_bufycwoyy1((&(*w_6)), xlen_16, ylen_16, olen_16);
              if  (X60QcanRaise_9) {
                return X60QcanRaise_9;}
              ;
              {
                NI64 k_149 = IL64(0);
                NB8 X60Qx_289 = nextRun_0_bufycwoyy1(w_6);
                if  (X60Qx_289) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_149 = (*w_6).i_0;
                      NI64 j_149 = (*w_6).j_0;
                      NI64 si_149 = (*w_6).si_0;
                      NI64 sj_149 = (*w_6).sj_0;
                      NI64 last_149 = ((NI64)(k_149 + (*w_6).n_0));
                      if  (k_149 < last_149) {
                        while  (NIM_TRUE) {
                          {
                            os_6[k_149] = xs_16[i_149];
                            i_149 = ((NI64)(i_149 + si_149));
                            j_149 = ((NI64)(j_149 + sj_149));
                            k_149 = ((NI64)(k_149 + IL64(1)));}
                          if (!(k_149 < last_149)) break;}}
                      ;
                      XC2QXB4Qlx_49: ;}
                    X60Qx_289 = nextRun_0_bufycwoyy1(w_6);
                    if (!(X60Qx_289)) break;}}
                ;
                XC2QXB4Qlx_47: ;}}}
          break;
          case IL64(31):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_10 = checkWalk_0_bufycwoyy1((&(*w_6)), xlen_16, ylen_16, olen_16);
              if  (X60QcanRaise_10) {
                return X60QcanRaise_10;}
              ;
              {
                NI64 k_150 = IL64(0);
                NB8 X60Qx_290 = nextRun_0_bufycwoyy1(w_6);
                if  (X60Qx_290) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_150 = (*w_6).i_0;
                      NI64 j_150 = (*w_6).j_0;
                      NI64 si_150 = (*w_6).si_0;
                      NI64 sj_150 = (*w_6).sj_0;
                      NI64 last_150 = ((NI64)(k_150 + (*w_6).n_0));
                      if  (k_150 < last_150) {
                        while  (NIM_TRUE) {
                          {
                            os_6[k_150] = ((NU32) ~ xs_16[i_150]);
                            i_150 = ((NI64)(i_150 + si_150));
                            j_150 = ((NI64)(j_150 + sj_150));
                            k_150 = ((NI64)(k_150 + IL64(1)));}
                          if (!(k_150 < last_150)) break;}}
                      ;
                      XC2QXB4Qlx_54: ;}
                    X60Qx_290 = nextRun_0_bufycwoyy1(w_6);
                    if (!(X60Qx_290)) break;}}
                ;
                XC2QXB4Qlx_52: ;}}}
          break;
          default:
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_11 = checkWalk_0_bufycwoyy1((&(*w_6)), xlen_16, ylen_16, olen_16);
              if  (X60QcanRaise_11) {
                return X60QcanRaise_11;}
              ;
              {
                NI64 k_151 = IL64(0);
                NB8 X60Qx_291 = nextRun_0_bufycwoyy1(w_6);
                if  (X60Qx_291) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_151 = (*w_6).i_0;
                      NI64 j_151 = (*w_6).j_0;
                      NI64 si_151 = (*w_6).si_0;
                      NI64 sj_151 = (*w_6).sj_0;
                      NI64 last_151 = ((NI64)(k_151 + (*w_6).n_0));
                      if  (k_151 < last_151) {
                        while  (NIM_TRUE) {
                          {
                            NU64 X60Qx_292 = unaryUnsigned_0_kerwu16of(IL64(16), ((NU64)xs_16[i_151]), ((NI64)IL64(32)));
                            os_6[k_151] = ((NU32)X60Qx_292);
                            i_151 = ((NI64)(i_151 + si_151));
                            j_151 = ((NI64)(j_151 + sj_151));
                            k_151 = ((NI64)(k_151 + IL64(1)));}
                          if (!(k_151 < last_151)) break;}}
                      ;
                      XC2QXB4Qlx_59: ;}
                    X60Qx_291 = nextRun_0_bufycwoyy1(w_6);
                    if (!(X60Qx_291)) break;}}
                ;
                XC2QXB4Qlx_57: ;}}}
          break;}}}
    break;
    case IL64(8):
    {
      {
        NU64* xs_17;
        {
          {
            xs_17 = (*(&(*x_6).d_00.u64_0)).first_0;
            returnLabelX60Qh_315: ;}}
        NU64* ys_17;
        {
          {
            ys_17 = (*(&(*x_6).d_00.u64_0)).first_0;
            returnLabelX60Qh_318: ;}}
        NU64* os_7;
        {
          {
            os_7 = (*(&(*o_6).d_00.u64_0)).first_0;
            returnLabelX60Qh_321: ;}}
        NI64 xlen_17;
        {
          {
            xlen_17 = (*(&(*x_6).d_00.u64_0)).count_0;
            returnLabelX60Qh_324: ;}}
        NI64 ylen_17;
        {
          {
            ylen_17 = (*(&(*x_6).d_00.u64_0)).count_0;
            returnLabelX60Qh_327: ;}}
        NI64 olen_17;
        {
          {
            olen_17 = (*(&(*o_6).d_00.u64_0)).count_0;
            returnLabelX60Qh_330: ;}}
        switch (op_6){
          case IL64(0):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_12 = checkWalk_0_bufycwoyy1((&(*w_6)), xlen_17, ylen_17, olen_17);
              if  (X60QcanRaise_12) {
                return X60QcanRaise_12;}
              ;
              {
                NI64 k_152 = IL64(0);
                NB8 X60Qx_293 = nextRun_0_bufycwoyy1(w_6);
                if  (X60Qx_293) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_152 = (*w_6).i_0;
                      NI64 j_152 = (*w_6).j_0;
                      NI64 si_152 = (*w_6).si_0;
                      NI64 sj_152 = (*w_6).sj_0;
                      NI64 last_152 = ((NI64)(k_152 + (*w_6).n_0));
                      if  (k_152 < last_152) {
                        while  (NIM_TRUE) {
                          {
                            NU64 X60Qx_294 = minus_7_wraio4z7v1(((NU64)0ull), xs_17[i_152]);
                            os_7[k_152] = X60Qx_294;
                            i_152 = ((NI64)(i_152 + si_152));
                            j_152 = ((NI64)(j_152 + sj_152));
                            k_152 = ((NI64)(k_152 + IL64(1)));}
                          if (!(k_152 < last_152)) break;}}
                      ;
                      XC2QXB4Qlx_64: ;}
                    X60Qx_293 = nextRun_0_bufycwoyy1(w_6);
                    if (!(X60Qx_293)) break;}}
                ;
                XC2QXB4Qlx_62: ;}}}
          break;
          case IL64(1):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_13 = checkWalk_0_bufycwoyy1((&(*w_6)), xlen_17, ylen_17, olen_17);
              if  (X60QcanRaise_13) {
                return X60QcanRaise_13;}
              ;
              {
                NI64 k_153 = IL64(0);
                NB8 X60Qx_295 = nextRun_0_bufycwoyy1(w_6);
                if  (X60Qx_295) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_153 = (*w_6).i_0;
                      NI64 j_153 = (*w_6).j_0;
                      NI64 si_153 = (*w_6).si_0;
                      NI64 sj_153 = (*w_6).sj_0;
                      NI64 last_153 = ((NI64)(k_153 + (*w_6).n_0));
                      if  (k_153 < last_153) {
                        while  (NIM_TRUE) {
                          {
                            os_7[k_153] = xs_17[i_153];
                            i_153 = ((NI64)(i_153 + si_153));
                            j_153 = ((NI64)(j_153 + sj_153));
                            k_153 = ((NI64)(k_153 + IL64(1)));}
                          if (!(k_153 < last_153)) break;}}
                      ;
                      XC2QXB4Qlx_69: ;}
                    X60Qx_295 = nextRun_0_bufycwoyy1(w_6);
                    if (!(X60Qx_295)) break;}}
                ;
                XC2QXB4Qlx_67: ;}}}
          break;
          case IL64(31):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_14 = checkWalk_0_bufycwoyy1((&(*w_6)), xlen_17, ylen_17, olen_17);
              if  (X60QcanRaise_14) {
                return X60QcanRaise_14;}
              ;
              {
                NI64 k_154 = IL64(0);
                NB8 X60Qx_296 = nextRun_0_bufycwoyy1(w_6);
                if  (X60Qx_296) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_154 = (*w_6).i_0;
                      NI64 j_154 = (*w_6).j_0;
                      NI64 si_154 = (*w_6).si_0;
                      NI64 sj_154 = (*w_6).sj_0;
                      NI64 last_154 = ((NI64)(k_154 + (*w_6).n_0));
                      if  (k_154 < last_154) {
                        while  (NIM_TRUE) {
                          {
                            os_7[k_154] = ((NU64) ~ xs_17[i_154]);
                            i_154 = ((NI64)(i_154 + si_154));
                            j_154 = ((NI64)(j_154 + sj_154));
                            k_154 = ((NI64)(k_154 + IL64(1)));}
                          if (!(k_154 < last_154)) break;}}
                      ;
                      XC2QXB4Qlx_74: ;}
                    X60Qx_296 = nextRun_0_bufycwoyy1(w_6);
                    if (!(X60Qx_296)) break;}}
                ;
                XC2QXB4Qlx_72: ;}}}
          break;
          default:
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_15 = checkWalk_0_bufycwoyy1((&(*w_6)), xlen_17, ylen_17, olen_17);
              if  (X60QcanRaise_15) {
                return X60QcanRaise_15;}
              ;
              {
                NI64 k_155 = IL64(0);
                NB8 X60Qx_297 = nextRun_0_bufycwoyy1(w_6);
                if  (X60Qx_297) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_155 = (*w_6).i_0;
                      NI64 j_155 = (*w_6).j_0;
                      NI64 si_155 = (*w_6).si_0;
                      NI64 sj_155 = (*w_6).sj_0;
                      NI64 last_155 = ((NI64)(k_155 + (*w_6).n_0));
                      if  (k_155 < last_155) {
                        while  (NIM_TRUE) {
                          {
                            NU64 X60Qx_298 = unaryUnsigned_0_kerwu16of(IL64(16), xs_17[i_155], ((NI64)IL64(64)));
                            os_7[k_155] = X60Qx_298;
                            i_155 = ((NI64)(i_155 + si_155));
                            j_155 = ((NI64)(j_155 + sj_155));
                            k_155 = ((NI64)(k_155 + IL64(1)));}
                          if (!(k_155 < last_155)) break;}}
                      ;
                      XC2QXB4Qlx_79: ;}
                    X60Qx_297 = nextRun_0_bufycwoyy1(w_6);
                    if (!(X60Qx_297)) break;}}
                ;
                XC2QXB4Qlx_77: ;}}}
          break;}}}
    break;
    default:
    {
      {
        }}
    break;}
  return IL64(0);}
ErrorCode_0_sysvq0asl notOfBools_0_funwde0u4(Walk_0_bufycwoyy1* w_7, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* x_7, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* o_7){
  NB8* X60Qx_299;
  {
    {
      X60Qx_299 = (*(&(*x_7).d_00.b_0)).first_0;
      returnLabelX60Qh_333: ;}}
  NU8* xs_18 = asBytes_0_rowol6ywc1(X60Qx_299);
  NB8* X60Qx_300;
  {
    {
      X60Qx_300 = (*(&(*o_7).d_00.b_0)).first_0;
      returnLabelX60Qh_336: ;}}
  NU8* answers_1 = asBytes_0_rowol6ywc1(X60Qx_300);
  NI64 X60Qx_301;
  {
    {
      X60Qx_301 = (*(&(*x_7).d_00.b_0)).count_0;
      returnLabelX60Qh_339: ;}}
  NI64 X60Qx_302;
  {
    {
      X60Qx_302 = (*(&(*x_7).d_00.b_0)).count_0;
      returnLabelX60Qh_342: ;}}
  NI64 X60Qx_303;
  {
    {
      X60Qx_303 = (*(&(*o_7).d_00.b_0)).count_0;
      returnLabelX60Qh_345: ;}}
  ErrorCode_0_sysvq0asl X60QcanRaise_0 = checkWalk_0_bufycwoyy1((&(*w_7)), X60Qx_301, X60Qx_302, X60Qx_303);
  if  (X60QcanRaise_0) {
    return X60QcanRaise_0;}
  ;
  if  ((!((*w_7).si_0 == IL64(1)))) {
    goto XC2QXB4Qcl_3;}
  ;
  XC2QXB4Qcz_4: ;
  if  ((!((*w_7).sj_0 == IL64(1)))) {
    goto XC2QXB4Qcl_3;}
  ;
  XC2QXB4Qct_1: ;
  {
    {
      NI64 k_156 = IL64(0);
      NB8 X60Qx_304 = nextRun_0_bufycwoyy1(w_7);
      if  (X60Qx_304) {
        while  (NIM_TRUE) {
          {
            NI64 i_156 = (*w_7).i_0;
            NI64 j_156 = (*w_7).j_0;
            NI64 si_156 = IL64(1);
            NI64 sj_156 = IL64(1);
            NI64 last_156 = ((NI64)(k_156 + (*w_7).n_0));
            if  (k_156 < last_156) {
              while  (NIM_TRUE) {
                {
                  answers_1[k_156] = ((NU8)(((NU8)1ull) - xs_18[i_156]));
                  i_156 = ((NI64)(i_156 + si_156));
                  j_156 = ((NI64)(j_156 + sj_156));
                  k_156 = ((NI64)(k_156 + IL64(1)));}
                if (!(k_156 < last_156)) break;}}
            ;
            XC2QXB4Qlx_8: ;}
          X60Qx_304 = nextRun_0_bufycwoyy1(w_7);
          if (!(X60Qx_304)) break;}}
      ;
      XC2QXB4Qlx_6: ;}}
  goto XC2QXB4Qce_2;
  XC2QXB4Qcl_3: ;
  {
    if  ((!((*w_7).si_0 == IL64(1)))) {
      goto XC2QXB4Qcl_12;}
    ;
    XC2QXB4Qcz_13: ;
    if  ((!((*w_7).sj_0 == IL64(0)))) {
      goto XC2QXB4Qcl_12;}
    ;
    XC2QXB4Qct_10: ;
    {
      {
        NI64 k_157 = IL64(0);
        NB8 X60Qx_305 = nextRun_0_bufycwoyy1(w_7);
        if  (X60Qx_305) {
          while  (NIM_TRUE) {
            {
              NI64 i_157 = (*w_7).i_0;
              NI64 j_157 = (*w_7).j_0;
              NI64 si_157 = IL64(1);
              NI64 sj_157 = IL64(0);
              NI64 last_157 = ((NI64)(k_157 + (*w_7).n_0));
              if  (k_157 < last_157) {
                while  (NIM_TRUE) {
                  {
                    answers_1[k_157] = ((NU8)(((NU8)1ull) - xs_18[i_157]));
                    i_157 = ((NI64)(i_157 + si_157));
                    j_157 = ((NI64)(j_157 + sj_157));
                    k_157 = ((NI64)(k_157 + IL64(1)));}
                  if (!(k_157 < last_157)) break;}}
              ;
              XC2QXB4Qlx_17: ;}
            X60Qx_305 = nextRun_0_bufycwoyy1(w_7);
            if (!(X60Qx_305)) break;}}
        ;
        XC2QXB4Qlx_15: ;}}
    goto XC2QXB4Qce_11;
    XC2QXB4Qcl_12: ;
    {
      if  ((!((*w_7).si_0 == IL64(0)))) {
        goto XC2QXB4Qcl_21;}
      ;
      XC2QXB4Qcz_22: ;
      if  ((!((*w_7).sj_0 == IL64(1)))) {
        goto XC2QXB4Qcl_21;}
      ;
      XC2QXB4Qct_19: ;
      {
        {
          NI64 k_158 = IL64(0);
          NB8 X60Qx_306 = nextRun_0_bufycwoyy1(w_7);
          if  (X60Qx_306) {
            while  (NIM_TRUE) {
              {
                NI64 i_158 = (*w_7).i_0;
                NI64 j_158 = (*w_7).j_0;
                NI64 si_158 = IL64(0);
                NI64 sj_158 = IL64(1);
                NI64 last_158 = ((NI64)(k_158 + (*w_7).n_0));
                if  (k_158 < last_158) {
                  while  (NIM_TRUE) {
                    {
                      answers_1[k_158] = ((NU8)(((NU8)1ull) - xs_18[i_158]));
                      i_158 = ((NI64)(i_158 + si_158));
                      j_158 = ((NI64)(j_158 + sj_158));
                      k_158 = ((NI64)(k_158 + IL64(1)));}
                    if (!(k_158 < last_158)) break;}}
                ;
                XC2QXB4Qlx_26: ;}
              X60Qx_306 = nextRun_0_bufycwoyy1(w_7);
              if (!(X60Qx_306)) break;}}
          ;
          XC2QXB4Qlx_24: ;}}
      goto XC2QXB4Qce_20;
      XC2QXB4Qcl_21: ;
      {
        {
          NI64 k_159 = IL64(0);
          NB8 X60Qx_307 = nextRun_0_bufycwoyy1(w_7);
          if  (X60Qx_307) {
            while  (NIM_TRUE) {
              {
                NI64 i_159 = (*w_7).i_0;
                NI64 j_159 = (*w_7).j_0;
                NI64 si_159 = (*w_7).si_0;
                NI64 sj_159 = (*w_7).sj_0;
                NI64 last_159 = ((NI64)(k_159 + (*w_7).n_0));
                if  (k_159 < last_159) {
                  while  (NIM_TRUE) {
                    {
                      answers_1[k_159] = ((NU8)(((NU8)1ull) - xs_18[i_159]));
                      i_159 = ((NI64)(i_159 + si_159));
                      j_159 = ((NI64)(j_159 + sj_159));
                      k_159 = ((NI64)(k_159 + IL64(1)));}
                    if (!(k_159 < last_159)) break;}}
                ;
                XC2QXB4Qlx_31: ;}
              X60Qx_307 = nextRun_0_bufycwoyy1(w_7);
              if (!(X60Qx_307)) break;}}
          ;
          XC2QXB4Qlx_29: ;}}
      XC2QXB4Qce_20: ;}
    XC2QXB4Qce_11: ;}
  XC2QXB4Qce_2: ;
  return IL64(0);}
ErrorCode_0_sysvq0asl complexQQuestion_0_funwde0u4(UnaryOp_0_opsouyxpu op_7, Walk_0_bufycwoyy1* w_8, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* x_8, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* o_8){
  NB8* answers_2;
  {
    {
      answers_2 = (*(&(*o_8).d_00.b_0)).first_0;
      returnLabelX60Qh_348: ;}}
  switch ((*x_8).d_00.dtype_0){
    case IL64(9):
    {
      {
        NF32* xs_19;
        {
          {
            xs_19 = (*(&(*x_8).d_00.f32_0)).first_0;
            returnLabelX60Qh_351: ;}}
        NF32* ys_18;
        {
          {
            ys_18 = (*(&(*x_8).d_00.f32_0)).first_0;
            returnLabelX60Qh_354: ;}}
        NF32* os_8;
        {
          {
            os_8 = (*(&(*x_8).d_00.f32_0)).first_0;
            returnLabelX60Qh_357: ;}}
        NI64 X60Qx_308;
        {
          {
            X60Qx_308 = (*(&(*x_8).d_00.f32_0)).count_0;
            returnLabelX60Qh_360: ;}}
        NI64 xlen_18 = ((NI64)(X60Qx_308 / IL64(2)));
        NI64 X60Qx_309;
        {
          {
            X60Qx_309 = (*(&(*x_8).d_00.f32_0)).count_0;
            returnLabelX60Qh_363: ;}}
        NI64 ylen_18 = ((NI64)(X60Qx_309 / IL64(2)));
        NI64 X60Qx_310;
        {
          {
            X60Qx_310 = (*(&(*x_8).d_00.f32_0)).count_0;
            returnLabelX60Qh_366: ;}}
        NI64 olen_18 = ((NI64)(X60Qx_310 / IL64(2)));
        NI64 X60Qx_311;
        {
          {
            X60Qx_311 = (*(&(*o_8).d_00.b_0)).count_0;
            returnLabelX60Qh_369: ;}}
        ErrorCode_0_sysvq0asl X60QcanRaise_0 = checkWalk_0_bufycwoyy1((&(*w_8)), xlen_18, ylen_18, X60Qx_311);
        if  (X60QcanRaise_0) {
          return X60QcanRaise_0;}
        ;
        {
          NI64 k_160 = IL64(0);
          NB8 X60Qx_312 = nextRun_0_bufycwoyy1(w_8);
          if  (X60Qx_312) {
            while  (NIM_TRUE) {
              {
                NI64 i_160 = (*w_8).i_0;
                NI64 j_160 = (*w_8).j_0;
                NI64 si_160 = (*w_8).si_0;
                NI64 sj_160 = (*w_8).sj_0;
                NI64 last_160 = ((NI64)(k_160 + (*w_8).n_0));
                if  (k_160 < last_160) {
                  while  (NIM_TRUE) {
                    {
                      Complex_0_Ilfacl51_ask5c81m5 X60Qx_313 = number_0_coml2yl7h1(((NF64)xs_19[((NI64)(IL64(2) * i_160))]), ((NF64)xs_19[((NI64)(((NI64)(IL64(2) * i_160)) + IL64(1)))]));
                      NB8 X60Qx_314 = askComplex_0_coml2yl7h1(op_7, X60Qx_313);
                      answers_2[k_160] = X60Qx_314;
                      i_160 = ((NI64)(i_160 + si_160));
                      j_160 = ((NI64)(j_160 + sj_160));
                      k_160 = ((NI64)(k_160 + IL64(1)));}
                    if (!(k_160 < last_160)) break;}}
                ;
                XC2QXB4Qlx_4: ;}
              X60Qx_312 = nextRun_0_bufycwoyy1(w_8);
              if (!(X60Qx_312)) break;}}
          ;
          XC2QXB4Qlx_2: ;}}}
    break;
    case IL64(10):
    {
      {
        NF64* xs_20;
        {
          {
            xs_20 = (*(&(*x_8).d_00.f64_0)).first_0;
            returnLabelX60Qh_372: ;}}
        NF64* ys_19;
        {
          {
            ys_19 = (*(&(*x_8).d_00.f64_0)).first_0;
            returnLabelX60Qh_375: ;}}
        NF64* os_9;
        {
          {
            os_9 = (*(&(*x_8).d_00.f64_0)).first_0;
            returnLabelX60Qh_378: ;}}
        NI64 X60Qx_315;
        {
          {
            X60Qx_315 = (*(&(*x_8).d_00.f64_0)).count_0;
            returnLabelX60Qh_381: ;}}
        NI64 xlen_19 = ((NI64)(X60Qx_315 / IL64(2)));
        NI64 X60Qx_316;
        {
          {
            X60Qx_316 = (*(&(*x_8).d_00.f64_0)).count_0;
            returnLabelX60Qh_384: ;}}
        NI64 ylen_19 = ((NI64)(X60Qx_316 / IL64(2)));
        NI64 X60Qx_317;
        {
          {
            X60Qx_317 = (*(&(*x_8).d_00.f64_0)).count_0;
            returnLabelX60Qh_387: ;}}
        NI64 olen_19 = ((NI64)(X60Qx_317 / IL64(2)));
        NI64 X60Qx_318;
        {
          {
            X60Qx_318 = (*(&(*o_8).d_00.b_0)).count_0;
            returnLabelX60Qh_390: ;}}
        ErrorCode_0_sysvq0asl X60QcanRaise_1 = checkWalk_0_bufycwoyy1((&(*w_8)), xlen_19, ylen_19, X60Qx_318);
        if  (X60QcanRaise_1) {
          return X60QcanRaise_1;}
        ;
        {
          NI64 k_161 = IL64(0);
          NB8 X60Qx_319 = nextRun_0_bufycwoyy1(w_8);
          if  (X60Qx_319) {
            while  (NIM_TRUE) {
              {
                NI64 i_161 = (*w_8).i_0;
                NI64 j_161 = (*w_8).j_0;
                NI64 si_161 = (*w_8).si_0;
                NI64 sj_161 = (*w_8).sj_0;
                NI64 last_161 = ((NI64)(k_161 + (*w_8).n_0));
                if  (k_161 < last_161) {
                  while  (NIM_TRUE) {
                    {
                      Complex_0_Ilfacl51_ask5c81m5 X60Qx_320 = number_0_coml2yl7h1(xs_20[((NI64)(IL64(2) * i_161))], xs_20[((NI64)(((NI64)(IL64(2) * i_161)) + IL64(1)))]);
                      NB8 X60Qx_321 = askComplex_0_coml2yl7h1(op_7, X60Qx_320);
                      answers_2[k_161] = X60Qx_321;
                      i_161 = ((NI64)(i_161 + si_161));
                      j_161 = ((NI64)(j_161 + sj_161));
                      k_161 = ((NI64)(k_161 + IL64(1)));}
                    if (!(k_161 < last_161)) break;}}
                ;
                XC2QXB4Qlx_9: ;}
              X60Qx_319 = nextRun_0_bufycwoyy1(w_8);
              if (!(X60Qx_319)) break;}}
          ;
          XC2QXB4Qlx_7: ;}}}
    break;
    default:
    {
      {
        }}
    break;}
  return IL64(0);}
ErrorCode_0_sysvq0asl complexToBool_0_funwde0u4(Walk_0_bufycwoyy1* w_9, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* x_9, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* o_9){
  NB8* answers_3;
  {
    {
      answers_3 = (*(&(*o_9).d_00.b_0)).first_0;
      returnLabelX60Qh_393: ;}}
  switch ((*x_9).d_00.dtype_0){
    case IL64(9):
    {
      {
        NF32* xs_21;
        {
          {
            xs_21 = (*(&(*x_9).d_00.f32_0)).first_0;
            returnLabelX60Qh_396: ;}}
        NF32* ys_20;
        {
          {
            ys_20 = (*(&(*x_9).d_00.f32_0)).first_0;
            returnLabelX60Qh_399: ;}}
        NF32* os_10;
        {
          {
            os_10 = (*(&(*x_9).d_00.f32_0)).first_0;
            returnLabelX60Qh_402: ;}}
        NI64 X60Qx_322;
        {
          {
            X60Qx_322 = (*(&(*x_9).d_00.f32_0)).count_0;
            returnLabelX60Qh_405: ;}}
        NI64 xlen_20 = ((NI64)(X60Qx_322 / IL64(2)));
        NI64 X60Qx_323;
        {
          {
            X60Qx_323 = (*(&(*x_9).d_00.f32_0)).count_0;
            returnLabelX60Qh_408: ;}}
        NI64 ylen_20 = ((NI64)(X60Qx_323 / IL64(2)));
        NI64 X60Qx_324;
        {
          {
            X60Qx_324 = (*(&(*x_9).d_00.f32_0)).count_0;
            returnLabelX60Qh_411: ;}}
        NI64 olen_20 = ((NI64)(X60Qx_324 / IL64(2)));
        NI64 X60Qx_325;
        {
          {
            X60Qx_325 = (*(&(*o_9).d_00.b_0)).count_0;
            returnLabelX60Qh_414: ;}}
        ErrorCode_0_sysvq0asl X60QcanRaise_0 = checkWalk_0_bufycwoyy1((&(*w_9)), xlen_20, ylen_20, X60Qx_325);
        if  (X60QcanRaise_0) {
          return X60QcanRaise_0;}
        ;
        {
          NI64 k_162 = IL64(0);
          NB8 X60Qx_326 = nextRun_0_bufycwoyy1(w_9);
          if  (X60Qx_326) {
            while  (NIM_TRUE) {
              {
                NI64 i_162 = (*w_9).i_0;
                NI64 j_162 = (*w_9).j_0;
                NI64 si_162 = (*w_9).si_0;
                NI64 sj_162 = (*w_9).sj_0;
                NI64 last_162 = ((NI64)(k_162 + (*w_9).n_0));
                if  (k_162 < last_162) {
                  while  (NIM_TRUE) {
                    {
                      NB8 X60Qx_327;
                      if  ((!(((NF64)xs_21[((NI64)(IL64(2) * i_162))]) == 0.0))) {
                        {
                          X60Qx_327 = NIM_TRUE;}}
                      else {
                        {
                          X60Qx_327 = (!(((NF64)xs_21[((NI64)(((NI64)(IL64(2) * i_162)) + IL64(1)))]) == 0.0));}}
                      ;
                      answers_3[k_162] = X60Qx_327;
                      i_162 = ((NI64)(i_162 + si_162));
                      j_162 = ((NI64)(j_162 + sj_162));
                      k_162 = ((NI64)(k_162 + IL64(1)));}
                    if (!(k_162 < last_162)) break;}}
                ;
                XC2QXB4Qlx_4: ;}
              X60Qx_326 = nextRun_0_bufycwoyy1(w_9);
              if (!(X60Qx_326)) break;}}
          ;
          XC2QXB4Qlx_2: ;}}}
    break;
    case IL64(10):
    {
      {
        NF64* xs_22;
        {
          {
            xs_22 = (*(&(*x_9).d_00.f64_0)).first_0;
            returnLabelX60Qh_417: ;}}
        NF64* ys_21;
        {
          {
            ys_21 = (*(&(*x_9).d_00.f64_0)).first_0;
            returnLabelX60Qh_420: ;}}
        NF64* os_11;
        {
          {
            os_11 = (*(&(*x_9).d_00.f64_0)).first_0;
            returnLabelX60Qh_423: ;}}
        NI64 X60Qx_328;
        {
          {
            X60Qx_328 = (*(&(*x_9).d_00.f64_0)).count_0;
            returnLabelX60Qh_426: ;}}
        NI64 xlen_21 = ((NI64)(X60Qx_328 / IL64(2)));
        NI64 X60Qx_329;
        {
          {
            X60Qx_329 = (*(&(*x_9).d_00.f64_0)).count_0;
            returnLabelX60Qh_429: ;}}
        NI64 ylen_21 = ((NI64)(X60Qx_329 / IL64(2)));
        NI64 X60Qx_330;
        {
          {
            X60Qx_330 = (*(&(*x_9).d_00.f64_0)).count_0;
            returnLabelX60Qh_432: ;}}
        NI64 olen_21 = ((NI64)(X60Qx_330 / IL64(2)));
        NI64 X60Qx_331;
        {
          {
            X60Qx_331 = (*(&(*o_9).d_00.b_0)).count_0;
            returnLabelX60Qh_435: ;}}
        ErrorCode_0_sysvq0asl X60QcanRaise_1 = checkWalk_0_bufycwoyy1((&(*w_9)), xlen_21, ylen_21, X60Qx_331);
        if  (X60QcanRaise_1) {
          return X60QcanRaise_1;}
        ;
        {
          NI64 k_163 = IL64(0);
          NB8 X60Qx_332 = nextRun_0_bufycwoyy1(w_9);
          if  (X60Qx_332) {
            while  (NIM_TRUE) {
              {
                NI64 i_163 = (*w_9).i_0;
                NI64 j_163 = (*w_9).j_0;
                NI64 si_163 = (*w_9).si_0;
                NI64 sj_163 = (*w_9).sj_0;
                NI64 last_163 = ((NI64)(k_163 + (*w_9).n_0));
                if  (k_163 < last_163) {
                  while  (NIM_TRUE) {
                    {
                      NB8 X60Qx_333;
                      if  ((!(xs_22[((NI64)(IL64(2) * i_163))] == 0.0))) {
                        {
                          X60Qx_333 = NIM_TRUE;}}
                      else {
                        {
                          X60Qx_333 = (!(xs_22[((NI64)(((NI64)(IL64(2) * i_163)) + IL64(1)))] == 0.0));}}
                      ;
                      answers_3[k_163] = X60Qx_333;
                      i_163 = ((NI64)(i_163 + si_163));
                      j_163 = ((NI64)(j_163 + sj_163));
                      k_163 = ((NI64)(k_163 + IL64(1)));}
                    if (!(k_163 < last_163)) break;}}
                ;
                XC2QXB4Qlx_9: ;}
              X60Qx_332 = nextRun_0_bufycwoyy1(w_9);
              if (!(X60Qx_332)) break;}}
          ;
          XC2QXB4Qlx_7: ;}}}
    break;
    default:
    {
      {
        }}
    break;}
  return IL64(0);}
ErrorCode_0_sysvq0asl complexModulus_0_funwde0u4(Walk_0_bufycwoyy1* w_10, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* x_10, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* o_10){
  switch ((*x_10).d_00.dtype_0){
    case IL64(9):
    {
      {
        NF32* xs_23;
        {
          {
            xs_23 = (*(&(*x_10).d_00.f32_0)).first_0;
            returnLabelX60Qh_438: ;}}
        NF32* ys_22;
        {
          {
            ys_22 = (*(&(*x_10).d_00.f32_0)).first_0;
            returnLabelX60Qh_441: ;}}
        NF32* os_12;
        {
          {
            os_12 = (*(&(*x_10).d_00.f32_0)).first_0;
            returnLabelX60Qh_444: ;}}
        NI64 X60Qx_334;
        {
          {
            X60Qx_334 = (*(&(*x_10).d_00.f32_0)).count_0;
            returnLabelX60Qh_447: ;}}
        NI64 xlen_22 = ((NI64)(X60Qx_334 / IL64(2)));
        NI64 X60Qx_335;
        {
          {
            X60Qx_335 = (*(&(*x_10).d_00.f32_0)).count_0;
            returnLabelX60Qh_450: ;}}
        NI64 ylen_22 = ((NI64)(X60Qx_335 / IL64(2)));
        NI64 X60Qx_336;
        {
          {
            X60Qx_336 = (*(&(*x_10).d_00.f32_0)).count_0;
            returnLabelX60Qh_453: ;}}
        NI64 olen_22 = ((NI64)(X60Qx_336 / IL64(2)));
        switch ((*o_10).d_00.dtype_0){
          case IL64(9):
          {
            {
              NF32* outs_2;
              {
                {
                  outs_2 = (*(&(*o_10).d_00.f32_0)).first_0;
                  returnLabelX60Qh_456: ;}}
              NI64 outlen_2;
              {
                {
                  outlen_2 = (*(&(*o_10).d_00.f32_0)).count_0;
                  returnLabelX60Qh_459: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_0 = checkWalk_0_bufycwoyy1((&(*w_10)), xlen_22, ylen_22, outlen_2);
              if  (X60QcanRaise_0) {
                return X60QcanRaise_0;}
              ;
              {
                NI64 k_164 = IL64(0);
                NB8 X60Qx_337 = nextRun_0_bufycwoyy1(w_10);
                if  (X60Qx_337) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_164 = (*w_10).i_0;
                      NI64 j_164 = (*w_10).j_0;
                      NI64 si_164 = (*w_10).si_0;
                      NI64 sj_164 = (*w_10).sj_0;
                      NI64 last_164 = ((NI64)(k_164 + (*w_10).n_0));
                      if  (k_164 < last_164) {
                        while  (NIM_TRUE) {
                          {
                            NF64 X60Qx_338 = modulus_0_coml2yl7h1(((NF64)xs_23[((NI64)(IL64(2) * i_164))]), ((NF64)xs_23[((NI64)(((NI64)(IL64(2) * i_164)) + IL64(1)))]), NIM_TRUE);
                            NF32 X60Qx_339 = single_1_sincritmb(X60Qx_338);
                            outs_2[k_164] = X60Qx_339;
                            i_164 = ((NI64)(i_164 + si_164));
                            j_164 = ((NI64)(j_164 + sj_164));
                            k_164 = ((NI64)(k_164 + IL64(1)));}
                          if (!(k_164 < last_164)) break;}}
                      ;
                      XC2QXB4Qlx_4: ;}
                    X60Qx_337 = nextRun_0_bufycwoyy1(w_10);
                    if (!(X60Qx_337)) break;}}
                ;
                XC2QXB4Qlx_2: ;}}}
          break;
          case IL64(10):
          {
            {
              NF64* outs_3;
              {
                {
                  outs_3 = (*(&(*o_10).d_00.f64_0)).first_0;
                  returnLabelX60Qh_462: ;}}
              NI64 outlen_3;
              {
                {
                  outlen_3 = (*(&(*o_10).d_00.f64_0)).count_0;
                  returnLabelX60Qh_465: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_1 = checkWalk_0_bufycwoyy1((&(*w_10)), xlen_22, ylen_22, outlen_3);
              if  (X60QcanRaise_1) {
                return X60QcanRaise_1;}
              ;
              {
                NI64 k_165 = IL64(0);
                NB8 X60Qx_340 = nextRun_0_bufycwoyy1(w_10);
                if  (X60Qx_340) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_165 = (*w_10).i_0;
                      NI64 j_165 = (*w_10).j_0;
                      NI64 si_165 = (*w_10).si_0;
                      NI64 sj_165 = (*w_10).sj_0;
                      NI64 last_165 = ((NI64)(k_165 + (*w_10).n_0));
                      if  (k_165 < last_165) {
                        while  (NIM_TRUE) {
                          {
                            NF64 X60Qx_341 = modulus_0_coml2yl7h1(((NF64)xs_23[((NI64)(IL64(2) * i_165))]), ((NF64)xs_23[((NI64)(((NI64)(IL64(2) * i_165)) + IL64(1)))]), NIM_TRUE);
                            outs_3[k_165] = X60Qx_341;
                            i_165 = ((NI64)(i_165 + si_165));
                            j_165 = ((NI64)(j_165 + sj_165));
                            k_165 = ((NI64)(k_165 + IL64(1)));}
                          if (!(k_165 < last_165)) break;}}
                      ;
                      XC2QXB4Qlx_9: ;}
                    X60Qx_340 = nextRun_0_bufycwoyy1(w_10);
                    if (!(X60Qx_340)) break;}}
                ;
                XC2QXB4Qlx_7: ;}}}
          break;
          default:
          {
            {
              }}
          break;}}}
    break;
    case IL64(10):
    {
      {
        NF64* xs_24;
        {
          {
            xs_24 = (*(&(*x_10).d_00.f64_0)).first_0;
            returnLabelX60Qh_468: ;}}
        NF64* ys_23;
        {
          {
            ys_23 = (*(&(*x_10).d_00.f64_0)).first_0;
            returnLabelX60Qh_471: ;}}
        NF64* os_13;
        {
          {
            os_13 = (*(&(*x_10).d_00.f64_0)).first_0;
            returnLabelX60Qh_474: ;}}
        NI64 X60Qx_342;
        {
          {
            X60Qx_342 = (*(&(*x_10).d_00.f64_0)).count_0;
            returnLabelX60Qh_477: ;}}
        NI64 xlen_23 = ((NI64)(X60Qx_342 / IL64(2)));
        NI64 X60Qx_343;
        {
          {
            X60Qx_343 = (*(&(*x_10).d_00.f64_0)).count_0;
            returnLabelX60Qh_480: ;}}
        NI64 ylen_23 = ((NI64)(X60Qx_343 / IL64(2)));
        NI64 X60Qx_344;
        {
          {
            X60Qx_344 = (*(&(*x_10).d_00.f64_0)).count_0;
            returnLabelX60Qh_483: ;}}
        NI64 olen_23 = ((NI64)(X60Qx_344 / IL64(2)));
        switch ((*o_10).d_00.dtype_0){
          case IL64(9):
          {
            {
              NF32* outs_4;
              {
                {
                  outs_4 = (*(&(*o_10).d_00.f32_0)).first_0;
                  returnLabelX60Qh_486: ;}}
              NI64 outlen_4;
              {
                {
                  outlen_4 = (*(&(*o_10).d_00.f32_0)).count_0;
                  returnLabelX60Qh_489: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_2 = checkWalk_0_bufycwoyy1((&(*w_10)), xlen_23, ylen_23, outlen_4);
              if  (X60QcanRaise_2) {
                return X60QcanRaise_2;}
              ;
              {
                NI64 k_166 = IL64(0);
                NB8 X60Qx_345 = nextRun_0_bufycwoyy1(w_10);
                if  (X60Qx_345) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_166 = (*w_10).i_0;
                      NI64 j_166 = (*w_10).j_0;
                      NI64 si_166 = (*w_10).si_0;
                      NI64 sj_166 = (*w_10).sj_0;
                      NI64 last_166 = ((NI64)(k_166 + (*w_10).n_0));
                      if  (k_166 < last_166) {
                        while  (NIM_TRUE) {
                          {
                            NF64 X60Qx_346 = modulus_0_coml2yl7h1(xs_24[((NI64)(IL64(2) * i_166))], xs_24[((NI64)(((NI64)(IL64(2) * i_166)) + IL64(1)))], NIM_FALSE);
                            NF32 X60Qx_347 = single_1_sincritmb(X60Qx_346);
                            outs_4[k_166] = X60Qx_347;
                            i_166 = ((NI64)(i_166 + si_166));
                            j_166 = ((NI64)(j_166 + sj_166));
                            k_166 = ((NI64)(k_166 + IL64(1)));}
                          if (!(k_166 < last_166)) break;}}
                      ;
                      XC2QXB4Qlx_14: ;}
                    X60Qx_345 = nextRun_0_bufycwoyy1(w_10);
                    if (!(X60Qx_345)) break;}}
                ;
                XC2QXB4Qlx_12: ;}}}
          break;
          case IL64(10):
          {
            {
              NF64* outs_5;
              {
                {
                  outs_5 = (*(&(*o_10).d_00.f64_0)).first_0;
                  returnLabelX60Qh_492: ;}}
              NI64 outlen_5;
              {
                {
                  outlen_5 = (*(&(*o_10).d_00.f64_0)).count_0;
                  returnLabelX60Qh_495: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_3 = checkWalk_0_bufycwoyy1((&(*w_10)), xlen_23, ylen_23, outlen_5);
              if  (X60QcanRaise_3) {
                return X60QcanRaise_3;}
              ;
              {
                NI64 k_167 = IL64(0);
                NB8 X60Qx_348 = nextRun_0_bufycwoyy1(w_10);
                if  (X60Qx_348) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_167 = (*w_10).i_0;
                      NI64 j_167 = (*w_10).j_0;
                      NI64 si_167 = (*w_10).si_0;
                      NI64 sj_167 = (*w_10).sj_0;
                      NI64 last_167 = ((NI64)(k_167 + (*w_10).n_0));
                      if  (k_167 < last_167) {
                        while  (NIM_TRUE) {
                          {
                            NF64 X60Qx_349 = modulus_0_coml2yl7h1(xs_24[((NI64)(IL64(2) * i_167))], xs_24[((NI64)(((NI64)(IL64(2) * i_167)) + IL64(1)))], NIM_FALSE);
                            outs_5[k_167] = X60Qx_349;
                            i_167 = ((NI64)(i_167 + si_167));
                            j_167 = ((NI64)(j_167 + sj_167));
                            k_167 = ((NI64)(k_167 + IL64(1)));}
                          if (!(k_167 < last_167)) break;}}
                      ;
                      XC2QXB4Qlx_19: ;}
                    X60Qx_348 = nextRun_0_bufycwoyy1(w_10);
                    if (!(X60Qx_348)) break;}}
                ;
                XC2QXB4Qlx_17: ;}}}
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
ErrorCode_0_sysvq0asl complexFunction_0_funwde0u4(UnaryOp_0_opsouyxpu op_8, Walk_0_bufycwoyy1* w_11, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* x_11, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* o_11){
  switch ((*x_11).d_00.dtype_0){
    case IL64(9):
    {
      {
        NF32* xs_25;
        {
          {
            xs_25 = (*(&(*x_11).d_00.f32_0)).first_0;
            returnLabelX60Qh_498: ;}}
        NF32* ys_24;
        {
          {
            ys_24 = (*(&(*x_11).d_00.f32_0)).first_0;
            returnLabelX60Qh_501: ;}}
        NF32* os_14;
        {
          {
            os_14 = (*(&(*o_11).d_00.f32_0)).first_0;
            returnLabelX60Qh_504: ;}}
        NI64 X60Qx_350;
        {
          {
            X60Qx_350 = (*(&(*x_11).d_00.f32_0)).count_0;
            returnLabelX60Qh_507: ;}}
        NI64 xlen_24 = ((NI64)(X60Qx_350 / IL64(2)));
        NI64 X60Qx_351;
        {
          {
            X60Qx_351 = (*(&(*x_11).d_00.f32_0)).count_0;
            returnLabelX60Qh_510: ;}}
        NI64 ylen_24 = ((NI64)(X60Qx_351 / IL64(2)));
        NI64 X60Qx_352;
        {
          {
            X60Qx_352 = (*(&(*o_11).d_00.f32_0)).count_0;
            returnLabelX60Qh_513: ;}}
        NI64 olen_24 = ((NI64)(X60Qx_352 / IL64(2)));
        if  (op_8 == IL64(34)) {
          {
            ErrorCode_0_sysvq0asl X60QcanRaise_0 = checkWalk_0_bufycwoyy1((&(*w_11)), xlen_24, ylen_24, olen_24);
            if  (X60QcanRaise_0) {
              return X60QcanRaise_0;}
            ;
            if  ((!((*w_11).si_0 == IL64(1)))) {
              goto XC2QXB4Qcl_3;}
            ;
            XC2QXB4Qcz_4: ;
            if  ((!((*w_11).sj_0 == IL64(1)))) {
              goto XC2QXB4Qcl_3;}
            ;
            XC2QXB4Qct_1: ;
            {
              {
                NI64 k_168 = IL64(0);
                NB8 X60Qx_353 = nextRun_0_bufycwoyy1(w_11);
                if  (X60Qx_353) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_168 = (*w_11).i_0;
                      NI64 j_168 = (*w_11).j_0;
                      NI64 si_168 = IL64(1);
                      NI64 sj_168 = IL64(1);
                      NI64 last_168 = ((NI64)(k_168 + (*w_11).n_0));
                      if  (k_168 < last_168) {
                        while  (NIM_TRUE) {
                          {
                            NF32 X60Qx_354 = single_1_sincritmb(((NF64)xs_25[((NI64)(IL64(2) * i_168))]));
                            os_14[((NI64)(IL64(2) * k_168))] = X60Qx_354;
                            NF32 X60Qx_355 = single_1_sincritmb(((NF64)- ((NF64)xs_25[((NI64)(((NI64)(IL64(2) * i_168)) + IL64(1)))])));
                            os_14[((NI64)(((NI64)(IL64(2) * k_168)) + IL64(1)))] = X60Qx_355;
                            i_168 = ((NI64)(i_168 + si_168));
                            j_168 = ((NI64)(j_168 + sj_168));
                            k_168 = ((NI64)(k_168 + IL64(1)));}
                          if (!(k_168 < last_168)) break;}}
                      ;
                      XC2QXB4Qlx_8: ;}
                    X60Qx_353 = nextRun_0_bufycwoyy1(w_11);
                    if (!(X60Qx_353)) break;}}
                ;
                XC2QXB4Qlx_6: ;}}
            goto XC2QXB4Qce_2;
            XC2QXB4Qcl_3: ;
            {
              if  ((!((*w_11).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_12;}
              ;
              XC2QXB4Qcz_13: ;
              if  ((!((*w_11).sj_0 == IL64(0)))) {
                goto XC2QXB4Qcl_12;}
              ;
              XC2QXB4Qct_10: ;
              {
                {
                  NI64 k_169 = IL64(0);
                  NB8 X60Qx_356 = nextRun_0_bufycwoyy1(w_11);
                  if  (X60Qx_356) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_169 = (*w_11).i_0;
                        NI64 j_169 = (*w_11).j_0;
                        NI64 si_169 = IL64(1);
                        NI64 sj_169 = IL64(0);
                        NI64 last_169 = ((NI64)(k_169 + (*w_11).n_0));
                        if  (k_169 < last_169) {
                          while  (NIM_TRUE) {
                            {
                              NF32 X60Qx_357 = single_1_sincritmb(((NF64)xs_25[((NI64)(IL64(2) * i_169))]));
                              os_14[((NI64)(IL64(2) * k_169))] = X60Qx_357;
                              NF32 X60Qx_358 = single_1_sincritmb(((NF64)- ((NF64)xs_25[((NI64)(((NI64)(IL64(2) * i_169)) + IL64(1)))])));
                              os_14[((NI64)(((NI64)(IL64(2) * k_169)) + IL64(1)))] = X60Qx_358;
                              i_169 = ((NI64)(i_169 + si_169));
                              j_169 = ((NI64)(j_169 + sj_169));
                              k_169 = ((NI64)(k_169 + IL64(1)));}
                            if (!(k_169 < last_169)) break;}}
                        ;
                        XC2QXB4Qlx_17: ;}
                      X60Qx_356 = nextRun_0_bufycwoyy1(w_11);
                      if (!(X60Qx_356)) break;}}
                  ;
                  XC2QXB4Qlx_15: ;}}
              goto XC2QXB4Qce_11;
              XC2QXB4Qcl_12: ;
              {
                if  ((!((*w_11).si_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_21;}
                ;
                XC2QXB4Qcz_22: ;
                if  ((!((*w_11).sj_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_21;}
                ;
                XC2QXB4Qct_19: ;
                {
                  {
                    NI64 k_170 = IL64(0);
                    NB8 X60Qx_359 = nextRun_0_bufycwoyy1(w_11);
                    if  (X60Qx_359) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_170 = (*w_11).i_0;
                          NI64 j_170 = (*w_11).j_0;
                          NI64 si_170 = IL64(0);
                          NI64 sj_170 = IL64(1);
                          NI64 last_170 = ((NI64)(k_170 + (*w_11).n_0));
                          if  (k_170 < last_170) {
                            while  (NIM_TRUE) {
                              {
                                NF32 X60Qx_360 = single_1_sincritmb(((NF64)xs_25[((NI64)(IL64(2) * i_170))]));
                                os_14[((NI64)(IL64(2) * k_170))] = X60Qx_360;
                                NF32 X60Qx_361 = single_1_sincritmb(((NF64)- ((NF64)xs_25[((NI64)(((NI64)(IL64(2) * i_170)) + IL64(1)))])));
                                os_14[((NI64)(((NI64)(IL64(2) * k_170)) + IL64(1)))] = X60Qx_361;
                                i_170 = ((NI64)(i_170 + si_170));
                                j_170 = ((NI64)(j_170 + sj_170));
                                k_170 = ((NI64)(k_170 + IL64(1)));}
                              if (!(k_170 < last_170)) break;}}
                          ;
                          XC2QXB4Qlx_26: ;}
                        X60Qx_359 = nextRun_0_bufycwoyy1(w_11);
                        if (!(X60Qx_359)) break;}}
                    ;
                    XC2QXB4Qlx_24: ;}}
                goto XC2QXB4Qce_20;
                XC2QXB4Qcl_21: ;
                {
                  {
                    NI64 k_171 = IL64(0);
                    NB8 X60Qx_362 = nextRun_0_bufycwoyy1(w_11);
                    if  (X60Qx_362) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_171 = (*w_11).i_0;
                          NI64 j_171 = (*w_11).j_0;
                          NI64 si_171 = (*w_11).si_0;
                          NI64 sj_171 = (*w_11).sj_0;
                          NI64 last_171 = ((NI64)(k_171 + (*w_11).n_0));
                          if  (k_171 < last_171) {
                            while  (NIM_TRUE) {
                              {
                                NF32 X60Qx_363 = single_1_sincritmb(((NF64)xs_25[((NI64)(IL64(2) * i_171))]));
                                os_14[((NI64)(IL64(2) * k_171))] = X60Qx_363;
                                NF32 X60Qx_364 = single_1_sincritmb(((NF64)- ((NF64)xs_25[((NI64)(((NI64)(IL64(2) * i_171)) + IL64(1)))])));
                                os_14[((NI64)(((NI64)(IL64(2) * k_171)) + IL64(1)))] = X60Qx_364;
                                i_171 = ((NI64)(i_171 + si_171));
                                j_171 = ((NI64)(j_171 + sj_171));
                                k_171 = ((NI64)(k_171 + IL64(1)));}
                              if (!(k_171 < last_171)) break;}}
                          ;
                          XC2QXB4Qlx_31: ;}
                        X60Qx_362 = nextRun_0_bufycwoyy1(w_11);
                        if (!(X60Qx_362)) break;}}
                    ;
                    XC2QXB4Qlx_29: ;}}
                XC2QXB4Qce_20: ;}
              XC2QXB4Qce_11: ;}
            XC2QXB4Qce_2: ;}}
        else {
          {
            ErrorCode_0_sysvq0asl X60QcanRaise_1 = checkWalk_0_bufycwoyy1((&(*w_11)), xlen_24, ylen_24, olen_24);
            if  (X60QcanRaise_1) {
              return X60QcanRaise_1;}
            ;
            {
              NI64 k_172 = IL64(0);
              NB8 X60Qx_365 = nextRun_0_bufycwoyy1(w_11);
              if  (X60Qx_365) {
                while  (NIM_TRUE) {
                  {
                    NI64 i_172 = (*w_11).i_0;
                    NI64 j_172 = (*w_11).j_0;
                    NI64 si_172 = (*w_11).si_0;
                    NI64 sj_172 = (*w_11).sj_0;
                    NI64 last_172 = ((NI64)(k_172 + (*w_11).n_0));
                    if  (k_172 < last_172) {
                      while  (NIM_TRUE) {
                        {
                          Complex_0_Ilfacl51_ask5c81m5 X60Qx_366 = number_0_coml2yl7h1(((NF64)xs_25[((NI64)(IL64(2) * i_172))]), ((NF64)xs_25[((NI64)(((NI64)(IL64(2) * i_172)) + IL64(1)))]));
                          Complex_0_Ilfacl51_ask5c81m5 z_3 = unaryComplex_0_coml2yl7h1(op_8, X60Qx_366, NIM_TRUE);
                          NF32 X60Qx_367 = single_1_sincritmb(z_3.re_0);
                          os_14[((NI64)(IL64(2) * k_172))] = X60Qx_367;
                          NF32 X60Qx_368 = single_1_sincritmb(z_3.im_0);
                          os_14[((NI64)(((NI64)(IL64(2) * k_172)) + IL64(1)))] = X60Qx_368;
                          i_172 = ((NI64)(i_172 + si_172));
                          j_172 = ((NI64)(j_172 + sj_172));
                          k_172 = ((NI64)(k_172 + IL64(1)));}
                        if (!(k_172 < last_172)) break;}}
                    ;
                    XC2QXB4Qlx_36: ;}
                  X60Qx_365 = nextRun_0_bufycwoyy1(w_11);
                  if (!(X60Qx_365)) break;}}
              ;
              XC2QXB4Qlx_34: ;}}}
        ;}}
    break;
    case IL64(10):
    {
      {
        NF64* xs_26;
        {
          {
            xs_26 = (*(&(*x_11).d_00.f64_0)).first_0;
            returnLabelX60Qh_516: ;}}
        NF64* ys_25;
        {
          {
            ys_25 = (*(&(*x_11).d_00.f64_0)).first_0;
            returnLabelX60Qh_519: ;}}
        NF64* os_15;
        {
          {
            os_15 = (*(&(*o_11).d_00.f64_0)).first_0;
            returnLabelX60Qh_522: ;}}
        NI64 X60Qx_369;
        {
          {
            X60Qx_369 = (*(&(*x_11).d_00.f64_0)).count_0;
            returnLabelX60Qh_525: ;}}
        NI64 xlen_25 = ((NI64)(X60Qx_369 / IL64(2)));
        NI64 X60Qx_370;
        {
          {
            X60Qx_370 = (*(&(*x_11).d_00.f64_0)).count_0;
            returnLabelX60Qh_528: ;}}
        NI64 ylen_25 = ((NI64)(X60Qx_370 / IL64(2)));
        NI64 X60Qx_371;
        {
          {
            X60Qx_371 = (*(&(*o_11).d_00.f64_0)).count_0;
            returnLabelX60Qh_531: ;}}
        NI64 olen_25 = ((NI64)(X60Qx_371 / IL64(2)));
        if  (op_8 == IL64(34)) {
          {
            ErrorCode_0_sysvq0asl X60QcanRaise_2 = checkWalk_0_bufycwoyy1((&(*w_11)), xlen_25, ylen_25, olen_25);
            if  (X60QcanRaise_2) {
              return X60QcanRaise_2;}
            ;
            if  ((!((*w_11).si_0 == IL64(1)))) {
              goto XC2QXB4Qcl_40;}
            ;
            XC2QXB4Qcz_41: ;
            if  ((!((*w_11).sj_0 == IL64(1)))) {
              goto XC2QXB4Qcl_40;}
            ;
            XC2QXB4Qct_38: ;
            {
              {
                NI64 k_173 = IL64(0);
                NB8 X60Qx_372 = nextRun_0_bufycwoyy1(w_11);
                if  (X60Qx_372) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_173 = (*w_11).i_0;
                      NI64 j_173 = (*w_11).j_0;
                      NI64 si_173 = IL64(1);
                      NI64 sj_173 = IL64(1);
                      NI64 last_173 = ((NI64)(k_173 + (*w_11).n_0));
                      if  (k_173 < last_173) {
                        while  (NIM_TRUE) {
                          {
                            os_15[((NI64)(IL64(2) * k_173))] = xs_26[((NI64)(IL64(2) * i_173))];
                            os_15[((NI64)(((NI64)(IL64(2) * k_173)) + IL64(1)))] = ((NF64)- xs_26[((NI64)(((NI64)(IL64(2) * i_173)) + IL64(1)))]);
                            i_173 = ((NI64)(i_173 + si_173));
                            j_173 = ((NI64)(j_173 + sj_173));
                            k_173 = ((NI64)(k_173 + IL64(1)));}
                          if (!(k_173 < last_173)) break;}}
                      ;
                      XC2QXB4Qlx_45: ;}
                    X60Qx_372 = nextRun_0_bufycwoyy1(w_11);
                    if (!(X60Qx_372)) break;}}
                ;
                XC2QXB4Qlx_43: ;}}
            goto XC2QXB4Qce_39;
            XC2QXB4Qcl_40: ;
            {
              if  ((!((*w_11).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_49;}
              ;
              XC2QXB4Qcz_50: ;
              if  ((!((*w_11).sj_0 == IL64(0)))) {
                goto XC2QXB4Qcl_49;}
              ;
              XC2QXB4Qct_47: ;
              {
                {
                  NI64 k_174 = IL64(0);
                  NB8 X60Qx_373 = nextRun_0_bufycwoyy1(w_11);
                  if  (X60Qx_373) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_174 = (*w_11).i_0;
                        NI64 j_174 = (*w_11).j_0;
                        NI64 si_174 = IL64(1);
                        NI64 sj_174 = IL64(0);
                        NI64 last_174 = ((NI64)(k_174 + (*w_11).n_0));
                        if  (k_174 < last_174) {
                          while  (NIM_TRUE) {
                            {
                              os_15[((NI64)(IL64(2) * k_174))] = xs_26[((NI64)(IL64(2) * i_174))];
                              os_15[((NI64)(((NI64)(IL64(2) * k_174)) + IL64(1)))] = ((NF64)- xs_26[((NI64)(((NI64)(IL64(2) * i_174)) + IL64(1)))]);
                              i_174 = ((NI64)(i_174 + si_174));
                              j_174 = ((NI64)(j_174 + sj_174));
                              k_174 = ((NI64)(k_174 + IL64(1)));}
                            if (!(k_174 < last_174)) break;}}
                        ;
                        XC2QXB4Qlx_54: ;}
                      X60Qx_373 = nextRun_0_bufycwoyy1(w_11);
                      if (!(X60Qx_373)) break;}}
                  ;
                  XC2QXB4Qlx_52: ;}}
              goto XC2QXB4Qce_48;
              XC2QXB4Qcl_49: ;
              {
                if  ((!((*w_11).si_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_58;}
                ;
                XC2QXB4Qcz_59: ;
                if  ((!((*w_11).sj_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_58;}
                ;
                XC2QXB4Qct_56: ;
                {
                  {
                    NI64 k_175 = IL64(0);
                    NB8 X60Qx_374 = nextRun_0_bufycwoyy1(w_11);
                    if  (X60Qx_374) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_175 = (*w_11).i_0;
                          NI64 j_175 = (*w_11).j_0;
                          NI64 si_175 = IL64(0);
                          NI64 sj_175 = IL64(1);
                          NI64 last_175 = ((NI64)(k_175 + (*w_11).n_0));
                          if  (k_175 < last_175) {
                            while  (NIM_TRUE) {
                              {
                                os_15[((NI64)(IL64(2) * k_175))] = xs_26[((NI64)(IL64(2) * i_175))];
                                os_15[((NI64)(((NI64)(IL64(2) * k_175)) + IL64(1)))] = ((NF64)- xs_26[((NI64)(((NI64)(IL64(2) * i_175)) + IL64(1)))]);
                                i_175 = ((NI64)(i_175 + si_175));
                                j_175 = ((NI64)(j_175 + sj_175));
                                k_175 = ((NI64)(k_175 + IL64(1)));}
                              if (!(k_175 < last_175)) break;}}
                          ;
                          XC2QXB4Qlx_63: ;}
                        X60Qx_374 = nextRun_0_bufycwoyy1(w_11);
                        if (!(X60Qx_374)) break;}}
                    ;
                    XC2QXB4Qlx_61: ;}}
                goto XC2QXB4Qce_57;
                XC2QXB4Qcl_58: ;
                {
                  {
                    NI64 k_176 = IL64(0);
                    NB8 X60Qx_375 = nextRun_0_bufycwoyy1(w_11);
                    if  (X60Qx_375) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_176 = (*w_11).i_0;
                          NI64 j_176 = (*w_11).j_0;
                          NI64 si_176 = (*w_11).si_0;
                          NI64 sj_176 = (*w_11).sj_0;
                          NI64 last_176 = ((NI64)(k_176 + (*w_11).n_0));
                          if  (k_176 < last_176) {
                            while  (NIM_TRUE) {
                              {
                                os_15[((NI64)(IL64(2) * k_176))] = xs_26[((NI64)(IL64(2) * i_176))];
                                os_15[((NI64)(((NI64)(IL64(2) * k_176)) + IL64(1)))] = ((NF64)- xs_26[((NI64)(((NI64)(IL64(2) * i_176)) + IL64(1)))]);
                                i_176 = ((NI64)(i_176 + si_176));
                                j_176 = ((NI64)(j_176 + sj_176));
                                k_176 = ((NI64)(k_176 + IL64(1)));}
                              if (!(k_176 < last_176)) break;}}
                          ;
                          XC2QXB4Qlx_68: ;}
                        X60Qx_375 = nextRun_0_bufycwoyy1(w_11);
                        if (!(X60Qx_375)) break;}}
                    ;
                    XC2QXB4Qlx_66: ;}}
                XC2QXB4Qce_57: ;}
              XC2QXB4Qce_48: ;}
            XC2QXB4Qce_39: ;}}
        else {
          {
            ErrorCode_0_sysvq0asl X60QcanRaise_3 = checkWalk_0_bufycwoyy1((&(*w_11)), xlen_25, ylen_25, olen_25);
            if  (X60QcanRaise_3) {
              return X60QcanRaise_3;}
            ;
            {
              NI64 k_177 = IL64(0);
              NB8 X60Qx_376 = nextRun_0_bufycwoyy1(w_11);
              if  (X60Qx_376) {
                while  (NIM_TRUE) {
                  {
                    NI64 i_177 = (*w_11).i_0;
                    NI64 j_177 = (*w_11).j_0;
                    NI64 si_177 = (*w_11).si_0;
                    NI64 sj_177 = (*w_11).sj_0;
                    NI64 last_177 = ((NI64)(k_177 + (*w_11).n_0));
                    if  (k_177 < last_177) {
                      while  (NIM_TRUE) {
                        {
                          Complex_0_Ilfacl51_ask5c81m5 X60Qx_377 = number_0_coml2yl7h1(xs_26[((NI64)(IL64(2) * i_177))], xs_26[((NI64)(((NI64)(IL64(2) * i_177)) + IL64(1)))]);
                          Complex_0_Ilfacl51_ask5c81m5 z_6 = unaryComplex_0_coml2yl7h1(op_8, X60Qx_377, NIM_FALSE);
                          os_15[((NI64)(IL64(2) * k_177))] = z_6.re_0;
                          os_15[((NI64)(((NI64)(IL64(2) * k_177)) + IL64(1)))] = z_6.im_0;
                          i_177 = ((NI64)(i_177 + si_177));
                          j_177 = ((NI64)(j_177 + sj_177));
                          k_177 = ((NI64)(k_177 + IL64(1)));}
                        if (!(k_177 < last_177)) break;}}
                    ;
                    XC2QXB4Qlx_73: ;}
                  X60Qx_376 = nextRun_0_bufycwoyy1(w_11);
                  if (!(X60Qx_376)) break;}}
              ;
              XC2QXB4Qlx_71: ;}}}
        ;}}
    break;
    default:
    {
      {
        }}
    break;}
  return IL64(0);}
static inline NB8 askFloat_0_kerwu16of(UnaryOp_0_opsouyxpu op_2, NF64 a_7){
  NB8 result_7;
  if  (op_2 == IL64(12)) {
    {
      result_7 = (!(a_7 == a_7));}}
  else {
    {
      if  (op_2 == IL64(14)) {
        {
          NF64 X60Qx_21 = abs_1_sysvq0asl(a_7);
          result_7 = (X60Qx_21 == INF);}}
      else {
        {
          if  (op_2 == IL64(15)) {
            {
              result_7 = hasMinus_0_matw3z3tk1(a_7);}}
          else {
            {
              result_7 = (((NF64)(a_7 - a_7)) == 0.0);}}
          ;}}
      ;}}
  ;
  return result_7;}
static inline NF64 unaryFloat_0_kerwu16of(UnaryOp_0_opsouyxpu op_1, NF64 a_6){
  NF64 result_6;
  switch (op_1){
    case IL64(0):
    {
      {
        result_6 = ((NF64)- a_6);}}
    break;
    case IL64(32):
    {
      {
        result_6 = a_6;}}
    break;
    case IL64(1):
    {
      {
        NF64 X60Qx_17;
        if  (0.0 < a_6) {
          {
            X60Qx_17 = a_6;}}
        else {
          {
            X60Qx_17 = ((NF64)(0.0 - a_6));}}
        ;
        result_6 = X60Qx_17;}}
    break;
    case IL64(2):
    {
      {
        result_6 = __builtin_sqrt(a_6);}}
    break;
    case IL64(3):
    {
      {
        result_6 = floor_1_rou5f6hwp(a_6);}}
    break;
    case IL64(4):
    {
      {
        result_6 = ceil_1_rou5f6hwp(a_6);}}
    break;
    case IL64(5):
    {
      {
        result_6 = trunc_1_rou5f6hwp(a_6);}}
    break;
    case IL64(6):
    {
      {
        result_6 = exp_1_exphgqim9(a_6);}}
    break;
    case IL64(7):
    {
      {
        result_6 = ln_1_exphgqim9(a_6);}}
    break;
    case IL64(8):
    {
      {
        result_6 = sin_1_trie5hbg31(a_6);}}
    break;
    case IL64(9):
    {
      {
        result_6 = cos_1_trie5hbg31(a_6);}}
    break;
    case IL64(11):
    {
      {
        result_6 = roundHalfEven_0_kerwu16of(a_6);}}
    break;
    case IL64(16):
    {
      {
        NF64 X60Qx_18;
        if  (0.0 < a_6) {
          {
            X60Qx_18 = 1.0;}}
        else {
          {
            if  (a_6 < 0.0) {
              {
                X60Qx_18 = -1.0;}}
            else {
              {
                if  (a_6 == 0.0) {
                  {
                    X60Qx_18 = 0.0;}}
                else {
                  {
                    X60Qx_18 = a_6;}}
                ;}}
            ;}}
        ;
        result_6 = X60Qx_18;}}
    break;
    case IL64(17):
    {
      {
        result_6 = tan_1_trie5hbg31(a_6);}}
    break;
    case IL64(18):
    {
      {
        result_6 = arcsin_1_trie5hbg31(a_6);}}
    break;
    case IL64(19):
    {
      {
        result_6 = arccos_1_trie5hbg31(a_6);}}
    break;
    case IL64(20):
    {
      {
        result_6 = arctan_1_trie5hbg31(a_6);}}
    break;
    case IL64(21):
    {
      {
        result_6 = sinh_1_hypdm0qpw1(a_6);}}
    break;
    case IL64(22):
    {
      {
        result_6 = cosh_1_hypdm0qpw1(a_6);}}
    break;
    case IL64(23):
    {
      {
        result_6 = tanh_1_hypdm0qpw1(a_6);}}
    break;
    case IL64(24):
    {
      {
        result_6 = arcsinh_1_hypdm0qpw1(a_6);}}
    break;
    case IL64(25):
    {
      {
        NF64 X60Qx_19;
        if  (a_6 < 1.0) {
          {
            X60Qx_19 = NAN;}}
        else {
          {
            NF64 X60Qx_20 = arccosh_1_hypdm0qpw1(a_6);
            X60Qx_19 = X60Qx_20;}}
        ;
        result_6 = X60Qx_19;}}
    break;
    case IL64(26):
    {
      {
        result_6 = arctanh_1_hypdm0qpw1(a_6);}}
    break;
    case IL64(27):
    {
      {
        result_6 = expm1_0_hypdm0qpw1(a_6);}}
    break;
    case IL64(28):
    {
      {
        result_6 = log1p_1_exphgqim9(a_6);}}
    break;
    case IL64(29):
    {
      {
        result_6 = log2_1_exphgqim9(a_6);}}
    break;
    case IL64(30):
    {
      {
        result_6 = log10_1_exphgqim9(a_6);}}
    break;
    case IL64(33):
    {
      {
        result_6 = ((NF64)(1.0 / a_6));}}
    break;
    case IL64(10):
    case IL64(12):
    case IL64(13):
    case IL64(14):
    case IL64(15):
    case IL64(31):
    case IL64(34):
    case IL64(35):
    case IL64(36):
    {
      {
        result_6 = 0.0;}}
    break;}
  return result_6;}
static inline NF32 single_1_sincritmb(NF64 x_1){
  NF32 result_1;
  result_1 = ((NF32)x_1);
  return result_1;}
static inline NI8 minus_0_wraio4z7v1(NI8 a_1, NI8 b_1){
  NI8 result_1;
  result_1 = minusQpercentQ_0_sysvq0asl(a_1, b_1);
  return result_1;}
static inline NI64 unarySigned_0_kerwu16of(UnaryOp_0_opsouyxpu op_4, NI64 a_10, NI64 bits_4){
  NI64 result_12;
  switch (op_4){
    case IL64(0):
    {
      {
        NI64 X60Qx_32 = minusQpercentQ_3_sysvq0asl(((NI64)IL64(0)), a_10);
        {
          {
            NI64 resultX60Qh_28;
            if  (bits_4 == IL64(64)) {
              {
                result_12 = X60Qx_32;
                goto returnLabelX60Qh_33;}}
            ;
            NI64 spanX60Qh_29;
            {
              {
                if  (bits_4 == IL64(8)) {
                  {
                    spanX60Qh_29 = ((NI64)IL64(256));}}
                else {
                  {
                    if  (bits_4 == IL64(16)) {
                      {
                        spanX60Qh_29 = ((NI64)IL64(65536));}}
                    else {
                      {
                        if  (bits_4 == IL64(32)) {
                          {
                            spanX60Qh_29 = ((NI64)IL64(4294967296));}}
                        else {
                          {
                            spanX60Qh_29 = ((NI64)IL64(2));}}
                        ;}}
                    ;}}
                ;
                returnLabelX60Qh_36: ;}}
            NI64 halfX60Qh_30 = ((NI64)(spanX60Qh_29 / ((NI64)IL64(2))));
            NI64 X60QxX60Qh_31 = plusQpercentQ_3_sysvq0asl(X60Qx_32, halfX60Qh_30);
            NI64 X60QxcX60Qh_32 = nimCheckDiv(((NI64)spanX60Qh_29));
            resultX60Qh_28 = ((NI64)_Qlengc_smod64(X60QxX60Qh_31, ((NI64)X60QxcX60Qh_32)));
            if  (resultX60Qh_28 < ((NI64)IL64(0))) {
              {
                resultX60Qh_28 = ((NI64)(resultX60Qh_28 + spanX60Qh_29));}}
            ;
            resultX60Qh_28 = ((NI64)(resultX60Qh_28 - halfX60Qh_30));
            result_12 = resultX60Qh_28;
            returnLabelX60Qh_33: ;}}}}
    break;
    case IL64(32):
    {
      {
        result_12 = a_10;}}
    break;
    case IL64(1):
    {
      {
        NI64 X60Qx_33;
        if  (a_10 < ((NI64)IL64(0))) {
          {
            NI64 X60Qx_34 = minusQpercentQ_3_sysvq0asl(((NI64)IL64(0)), a_10);
            NI64 X60Qx_35;
            {
              {
                NI64 resultX60Qh_39;
                if  (bits_4 == IL64(64)) {
                  {
                    X60Qx_35 = X60Qx_34;
                    goto returnLabelX60Qh_44;}}
                ;
                NI64 spanX60Qh_40;
                {
                  {
                    if  (bits_4 == IL64(8)) {
                      {
                        spanX60Qh_40 = ((NI64)IL64(256));}}
                    else {
                      {
                        if  (bits_4 == IL64(16)) {
                          {
                            spanX60Qh_40 = ((NI64)IL64(65536));}}
                        else {
                          {
                            if  (bits_4 == IL64(32)) {
                              {
                                spanX60Qh_40 = ((NI64)IL64(4294967296));}}
                            else {
                              {
                                spanX60Qh_40 = ((NI64)IL64(2));}}
                            ;}}
                        ;}}
                    ;
                    returnLabelX60Qh_47: ;}}
                NI64 halfX60Qh_41 = ((NI64)(spanX60Qh_40 / ((NI64)IL64(2))));
                NI64 X60QxX60Qh_42 = plusQpercentQ_3_sysvq0asl(X60Qx_34, halfX60Qh_41);
                NI64 X60QxcX60Qh_43 = nimCheckDiv(((NI64)spanX60Qh_40));
                resultX60Qh_39 = ((NI64)_Qlengc_smod64(X60QxX60Qh_42, ((NI64)X60QxcX60Qh_43)));
                if  (resultX60Qh_39 < ((NI64)IL64(0))) {
                  {
                    resultX60Qh_39 = ((NI64)(resultX60Qh_39 + spanX60Qh_40));}}
                ;
                resultX60Qh_39 = ((NI64)(resultX60Qh_39 - halfX60Qh_41));
                X60Qx_35 = resultX60Qh_39;
                returnLabelX60Qh_44: ;}}
            X60Qx_33 = X60Qx_35;}}
        else {
          {
            X60Qx_33 = a_10;}}
        ;
        result_12 = X60Qx_33;}}
    break;
    case IL64(11):
    case IL64(3):
    case IL64(4):
    case IL64(5):
    {
      {
        result_12 = a_10;}}
    break;
    case IL64(16):
    {
      {
        NI64 X60Qx_36;
        if  (((NI64)IL64(0)) < a_10) {
          {
            X60Qx_36 = ((NI64)IL64(1));}}
        else {
          {
            if  (a_10 < ((NI64)IL64(0))) {
              {
                X60Qx_36 = ((NI64)IL64(-1));}}
            else {
              {
                X60Qx_36 = ((NI64)IL64(0));}}
            ;}}
        ;
        result_12 = X60Qx_36;}}
    break;
    case IL64(31):
    {
      {
        result_12 = ((NI64) ~ a_10);}}
    break;
    default:
    {
      {
        result_12 = ((NI64)IL64(0));}}
    break;}
  return result_12;}
static inline NI16 minus_1_wraio4z7v1(NI16 a_4, NI16 b_4){
  NI16 result_4;
  result_4 = minusQpercentQ_1_sysvq0asl(a_4, b_4);
  return result_4;}
static inline NI32 minus_2_wraio4z7v1(NI32 a_7, NI32 b_7){
  NI32 result_7;
  result_7 = minusQpercentQ_2_sysvq0asl(a_7, b_7);
  return result_7;}
static inline NI64 minus_3_wraio4z7v1(NI64 a_10, NI64 b_10){
  NI64 result_10;
  result_10 = minusQpercentQ_3_sysvq0asl(a_10, b_10);
  return result_10;}
static inline NU8 minus_4_wraio4z7v1(NU8 a_13, NU8 b_13){
  NU8 result_13;
  result_13 = ((NU8)(a_13 - b_13));
  return result_13;}
static inline NU64 unaryUnsigned_0_kerwu16of(UnaryOp_0_opsouyxpu op_6, NU64 a_13, NI64 bits_8){
  NU64 result_16;
  switch (op_6){
    case IL64(0):
    {
      {
        {
          NU64 xX60Qh_69 = ((NU64)(((NU64)0ull) - a_13));
          {
            if  (bits_8 == IL64(64)) {
              {
                result_16 = xX60Qh_69;}}
            else {
              {
                NI64 X60QxX60Qh_72;
                {
                  {
                    if  (bits_8 == IL64(8)) {
                      {
                        X60QxX60Qh_72 = ((NI64)IL64(256));}}
                    else {
                      {
                        if  (bits_8 == IL64(16)) {
                          {
                            X60QxX60Qh_72 = ((NI64)IL64(65536));}}
                        else {
                          {
                            if  (bits_8 == IL64(32)) {
                              {
                                X60QxX60Qh_72 = ((NI64)IL64(4294967296));}}
                            else {
                              {
                                X60QxX60Qh_72 = ((NI64)IL64(2));}}
                            ;}}
                        ;}}
                    ;
                    returnLabelX60Qh_77: ;}}
                NI64 X60QxcX60Qh_73 = nimCheckDiv(((NI64)((NU64)X60QxX60Qh_72)));
                result_16 = ((NU64)(xX60Qh_69 % ((NU64)X60QxcX60Qh_73)));}}
            ;
            returnLabelX60Qh_74: ;}}}}
    break;
    case IL64(32):
    {
      {
        result_16 = a_13;}}
    break;
    case IL64(1):
    case IL64(11):
    case IL64(3):
    case IL64(4):
    case IL64(5):
    {
      {
        result_16 = a_13;}}
    break;
    case IL64(16):
    {
      {
        NU64 X60Qx_45;
        if  (((NU64)0ull) < a_13) {
          {
            X60Qx_45 = ((NU64)1ull);}}
        else {
          {
            X60Qx_45 = ((NU64)0ull);}}
        ;
        result_16 = X60Qx_45;}}
    break;
    case IL64(31):
    {
      {
        {
          NU64 xX60Qh_78 = ((NU64) ~ a_13);
          {
            if  (bits_8 == IL64(64)) {
              {
                result_16 = xX60Qh_78;}}
            else {
              {
                NI64 X60QxX60Qh_81;
                {
                  {
                    if  (bits_8 == IL64(8)) {
                      {
                        X60QxX60Qh_81 = ((NI64)IL64(256));}}
                    else {
                      {
                        if  (bits_8 == IL64(16)) {
                          {
                            X60QxX60Qh_81 = ((NI64)IL64(65536));}}
                        else {
                          {
                            if  (bits_8 == IL64(32)) {
                              {
                                X60QxX60Qh_81 = ((NI64)IL64(4294967296));}}
                            else {
                              {
                                X60QxX60Qh_81 = ((NI64)IL64(2));}}
                            ;}}
                        ;}}
                    ;
                    returnLabelX60Qh_86: ;}}
                NI64 X60QxcX60Qh_82 = nimCheckDiv(((NI64)((NU64)X60QxX60Qh_81)));
                result_16 = ((NU64)(xX60Qh_78 % ((NU64)X60QxcX60Qh_82)));}}
            ;
            returnLabelX60Qh_83: ;}}}}
    break;
    default:
    {
      {
        result_16 = ((NU64)0ull);}}
    break;}
  return result_16;}
static inline NU16 minus_5_wraio4z7v1(NU16 a_16, NU16 b_16){
  NU16 result_16;
  result_16 = ((NU16)(a_16 - b_16));
  return result_16;}
static inline NU32 minus_6_wraio4z7v1(NU32 a_19, NU32 b_19){
  NU32 result_19;
  result_19 = ((NU32)(a_19 - b_19));
  return result_19;}
static inline NU64 minus_7_wraio4z7v1(NU64 a_22, NU64 b_22){
  NU64 result_22;
  result_22 = ((NU64)(a_22 - b_22));
  return result_22;}
static inline NU8* asBytes_0_rowol6ywc1(NB8* r_0){
  NU8* result_3;
  result_3 = ((NU8*)r_0);
  return result_3;}
static inline Complex_0_Ilfacl51_ask5c81m5 number_0_coml2yl7h1(NF64 re_0, NF64 im_0){
  Complex_0_Ilfacl51_ask5c81m5 result_0;
  result_0 = (Complex_0_Ilfacl51_ask5c81m5){
    .re_0 = re_0, .im_0 = im_0}
  ;
  return result_0;}
static inline NB8 askComplex_0_coml2yl7h1(UnaryOp_0_opsouyxpu op_2, Complex_0_Ilfacl51_ask5c81m5 z_18){
  NB8 result_39;
  if  (op_2 == IL64(12)) {
    {
      NB8 X60Qx_474;
      if  ((!(z_18.re_0 == z_18.re_0))) {
        {
          X60Qx_474 = NIM_TRUE;}}
      else {
        {
          NB8 X60Qx_476 = isNan_0_coml2yl7h1(z_18.im_0);
          X60Qx_474 = X60Qx_476;}}
      ;
      result_39 = X60Qx_474;}}
  else {
    {
      if  (op_2 == IL64(14)) {
        {
          NB8 X60Qx_477;
          NB8 X60Qx_478;
          {
            {
              if  (z_18.re_0 == INF) {
                {
                  X60Qx_478 = NIM_TRUE;}}
              else {
                {
                  X60Qx_478 = (z_18.re_0 == ((NF64)- INF));}}
              ;
              returnLabelX60Qh_140: ;}}
          if  (X60Qx_478) {
            {
              X60Qx_477 = NIM_TRUE;}}
          else {
            {
              NB8 X60Qx_479;
              {
                {
                  if  (z_18.im_0 == INF) {
                    {
                      X60Qx_479 = NIM_TRUE;}}
                  else {
                    {
                      X60Qx_479 = (z_18.im_0 == ((NF64)- INF));}}
                  ;
                  returnLabelX60Qh_144: ;}}
              X60Qx_477 = X60Qx_479;}}
          ;
          result_39 = X60Qx_477;}}
      else {
        {
          NB8 X60Qx_480;
          if  (((NF64)(z_18.re_0 - z_18.re_0)) == 0.0) {
            {
              NB8 X60Qx_482 = isFinite_0_coml2yl7h1(z_18.im_0);
              X60Qx_480 = X60Qx_482;}}
          else {
            {
              X60Qx_480 = NIM_FALSE;}}
          ;
          result_39 = X60Qx_480;}}
      ;}}
  ;
  return result_39;}
static inline NF64 modulus_0_coml2yl7h1(NF64 re_1, NF64 im_1, NB8 narrow_11){
  NF64 result_34;
  {
    NB8 X60Qx_449;
    {
      {
        if  (re_1 == INF) {
          {
            X60Qx_449 = NIM_TRUE;}}
        else {
          {
            X60Qx_449 = (re_1 == ((NF64)- INF));}}
        ;
        returnLabelX60Qh_35: ;}}
    if  (X60Qx_449) {
      {
        goto X60QL_448;}}
    ;
    {
      NB8 X60Qx_450;
      {
        {
          if  (im_1 == INF) {
            {
              X60Qx_450 = NIM_TRUE;}}
          else {
            {
              X60Qx_450 = (im_1 == ((NF64)- INF));}}
          ;
          returnLabelX60Qh_39: ;}}
      if  ((!X60Qx_450)) {
        {
          goto X60QL_447;}}
      ;}
    X60QL_448: ;
    result_34 = INF;}
  goto X60QL_446;
  X60QL_447: ;
  {
    NF64 X60Qx_451;
    if  (narrow_11) {
      {
        NF64 X60Qx_452 = hypot_1_powl74wog(re_1, im_1);
        NF64 X60Qx_453 = toSingle_0_sincritmb(X60Qx_452);
        X60Qx_451 = X60Qx_453;}}
    else {
      {
        NF64 X60Qx_454 = hypot_1_powl74wog(re_1, im_1);
        X60Qx_451 = X60Qx_454;}}
    ;
    result_34 = X60Qx_451;}
  X60QL_446: ;
  return result_34;}
static inline NF64 abs_1_sysvq0asl(NF64 x_378){
  NF64 result_246;
  NU64 X60Qxc_2;
  {
    {
      memcpy((&X60Qxc_2), (&x_378), ((size_t)sizeof(NU64)));
      returnLabelX60Qh_1948: ;}}
  NU64 X60Qxc_3 = ((NU64)(X60Qxc_2 & ((NU64)9223372036854775807ull)));
  NF64 X60Qxc_4;
  {
    {
      memcpy((&X60Qxc_4), (&X60Qxc_3), ((size_t)sizeof(NF64)));
      returnLabelX60Qh_1952: ;}}
  result_246 = X60Qxc_4;
  return result_246;}
static inline NB8 hasMinus_0_matw3z3tk1(NF64 x_1){
  NB8 result_1;
  NF64 X60Qx_0 = copySign_1_rou5f6hwp(1.0, x_1);
  result_1 = (((NU8)(((NU8)(x_1 == x_1)) & ((NU8)(X60Qx_0 < 0.0)))) == ((NU8)1ull));
  return result_1;}
static inline NF64 floor_1_rou5f6hwp(NF64 x_15){
  NF64 result_15;
  {
    NF64 xX60Qh_97 = x_15;
    {
      NF64 resultX60Qh_98;
      NU64 X60QxcX60Qh_99;
      copyMem_0_sysvq0asl((&X60QxcX60Qh_99), (&xX60Qh_97), sizeof(NU64));
      NU64 ixX60Qh_100 = X60QxcX60Qh_99;
      NI64 eX60Qh_101;
      {
        NF64 xX60Qh_107 = xX60Qh_97;
        {
          NU64 X60QxcX60Qh_109;
          copyMem_0_sysvq0asl((&X60QxcX60Qh_109), (&xX60Qh_107), sizeof(NU64));
          NU64 ixX60Qh_110 = X60QxcX60Qh_109;
          eX60Qh_101 = ((NI64)(((NI64)((NU64)(((NU64)(ixX60Qh_110 & ((NU64)9218868437227405312ull))) >> ((NI64)IL64(52))))) - ((NI64)IL64(1023))));
          returnLabelX60Qh_111: ;}}
      if  (((NI64)IL64(52)) <= eX60Qh_101) {
        {
          result_15 = xX60Qh_97;
          goto returnLabelX60Qh_106;}}
      ;
      if  (IL64(0) <= eX60Qh_101) {
        {
          NU64 mX60Qh_102 = ((NU64)(((NU64)4503599627370495ull) >> ((NU32)eX60Qh_101)));
          if  (((NU64)(ixX60Qh_100 & mX60Qh_102)) == ((NU64)0ull)) {
            {
              result_15 = xX60Qh_97;
              goto returnLabelX60Qh_106;}}
          ;
          NB8 X60QxX60Qh_103;
          {
            NF64 xX60Qh_112 = xX60Qh_97;
            {
              NU64 X60QxcX60Qh_114;
              copyMem_0_sysvq0asl((&X60QxcX60Qh_114), (&xX60Qh_112), sizeof(NU64));
              X60QxX60Qh_103 = (!(((NU64)(X60QxcX60Qh_114 & ((NU64)9223372036854775808ull))) == ((NU64)IL64(0))));
              returnLabelX60Qh_115: ;}}
          if  (X60QxX60Qh_103) {
            {
              ixX60Qh_100 = ((NU64)(ixX60Qh_100 + mX60Qh_102));}}
          ;
          ixX60Qh_100 = ((NU64)(ixX60Qh_100 & ((NU64) ~ mX60Qh_102)));
          NF64 X60QxcX60Qh_104;
          copyMem_0_sysvq0asl((&X60QxcX60Qh_104), (&ixX60Qh_100), sizeof(NF64));
          result_15 = X60QxcX60Qh_104;
          goto returnLabelX60Qh_106;}}
      else {
        {
          if  (((NU64)(ixX60Qh_100 & ((NU64) ~ ((NU64)9223372036854775808ull)))) == ((NU64)0ull)) {
            {
              result_15 = xX60Qh_97;
              goto returnLabelX60Qh_106;}}
          ;
          NB8 X60QxX60Qh_105;
          {
            {
              NB8 X60QxX60Qh_118;
              {
                NF64 xX60Qh_120 = xX60Qh_97;
                {
                  NU64 X60QxcX60Qh_122;
                  copyMem_0_sysvq0asl((&X60QxcX60Qh_122), (&xX60Qh_120), sizeof(NU64));
                  X60QxX60Qh_118 = (!(((NU64)(X60QxcX60Qh_122 & ((NU64)9223372036854775808ull))) == ((NU64)IL64(0))));
                  returnLabelX60Qh_123: ;}}
              X60QxX60Qh_105 = (!X60QxX60Qh_118);
              returnLabelX60Qh_119: ;}}
          if  (X60QxX60Qh_105) {
            {
              result_15 = 0.0;
              goto returnLabelX60Qh_106;}}
          else {
            {
              result_15 = -1.0;
              goto returnLabelX60Qh_106;}}
          ;}}
      ;
      result_15 = resultX60Qh_98;
      returnLabelX60Qh_106: ;}}
  return result_15;}
static inline NF64 ceil_1_rou5f6hwp(NF64 x_17){
  NF64 result_17;
  {
    NF64 xX60Qh_124 = x_17;
    {
      NF64 resultX60Qh_125;
      NU64 X60QxcX60Qh_126;
      copyMem_0_sysvq0asl((&X60QxcX60Qh_126), (&xX60Qh_124), sizeof(NU64));
      NU64 ixX60Qh_127 = X60QxcX60Qh_126;
      NI64 eX60Qh_128;
      {
        NF64 xX60Qh_134 = xX60Qh_124;
        {
          NU64 X60QxcX60Qh_136;
          copyMem_0_sysvq0asl((&X60QxcX60Qh_136), (&xX60Qh_134), sizeof(NU64));
          NU64 ixX60Qh_137 = X60QxcX60Qh_136;
          eX60Qh_128 = ((NI64)(((NI64)((NU64)(((NU64)(ixX60Qh_137 & ((NU64)9218868437227405312ull))) >> ((NI64)IL64(52))))) - ((NI64)IL64(1023))));
          returnLabelX60Qh_138: ;}}
      if  (((NI64)IL64(52)) <= eX60Qh_128) {
        {
          result_17 = xX60Qh_124;
          goto returnLabelX60Qh_133;}}
      ;
      if  (IL64(0) <= eX60Qh_128) {
        {
          NU64 mX60Qh_129 = ((NU64)(((NU64)4503599627370495ull) >> ((NU32)eX60Qh_128)));
          if  (((NU64)(ixX60Qh_127 & mX60Qh_129)) == ((NU64)0ull)) {
            {
              result_17 = xX60Qh_124;
              goto returnLabelX60Qh_133;}}
          ;
          NB8 X60QxX60Qh_130;
          {
            {
              NB8 X60QxX60Qh_141;
              {
                NF64 xX60Qh_143 = xX60Qh_124;
                {
                  NU64 X60QxcX60Qh_145;
                  copyMem_0_sysvq0asl((&X60QxcX60Qh_145), (&xX60Qh_143), sizeof(NU64));
                  X60QxX60Qh_141 = (!(((NU64)(X60QxcX60Qh_145 & ((NU64)9223372036854775808ull))) == ((NU64)IL64(0))));
                  returnLabelX60Qh_146: ;}}
              X60QxX60Qh_130 = (!X60QxX60Qh_141);
              returnLabelX60Qh_142: ;}}
          if  (X60QxX60Qh_130) {
            {
              ixX60Qh_127 = ((NU64)(ixX60Qh_127 + mX60Qh_129));}}
          ;
          ixX60Qh_127 = ((NU64)(ixX60Qh_127 & ((NU64) ~ mX60Qh_129)));
          NF64 X60QxcX60Qh_131;
          copyMem_0_sysvq0asl((&X60QxcX60Qh_131), (&ixX60Qh_127), sizeof(NF64));
          result_17 = X60QxcX60Qh_131;
          goto returnLabelX60Qh_133;}}
      else {
        {
          if  (((NU64)(ixX60Qh_127 & ((NU64) ~ ((NU64)9223372036854775808ull)))) == ((NU64)0ull)) {
            {
              result_17 = xX60Qh_124;
              goto returnLabelX60Qh_133;}}
          ;
          NB8 X60QxX60Qh_132;
          {
            NF64 xX60Qh_147 = xX60Qh_124;
            {
              NU64 X60QxcX60Qh_149;
              copyMem_0_sysvq0asl((&X60QxcX60Qh_149), (&xX60Qh_147), sizeof(NU64));
              X60QxX60Qh_132 = (!(((NU64)(X60QxcX60Qh_149 & ((NU64)9223372036854775808ull))) == ((NU64)IL64(0))));
              returnLabelX60Qh_150: ;}}
          if  (X60QxX60Qh_132) {
            {
              result_17 = -0.0;
              goto returnLabelX60Qh_133;}}
          else {
            {
              if  ((!(((NU64)(ixX60Qh_127 << IL64(1))) == ((NU64)0ull)))) {
                {
                  result_17 = 1.0;
                  goto returnLabelX60Qh_133;}}
              else {
                {
                  result_17 = xX60Qh_124;
                  goto returnLabelX60Qh_133;}}
              ;}}
          ;}}
      ;
      result_17 = resultX60Qh_125;
      returnLabelX60Qh_133: ;}}
  return result_17;}
static inline NF64 trunc_1_rou5f6hwp(NF64 x_19){
  NF64 result_19;
  X60Qt_0_IAtupleAfS64ZAiS64_fre3u7p9p1 X60Qx_15;
  {
    NF64 xX60Qh_169 = x_19;
    {
      NU64 X60QxcX60Qh_171;
      copyMem_0_sysvq0asl((&X60QxcX60Qh_171), (&xX60Qh_169), sizeof(NU64));
      NU64 xiX60Qh_172 = X60QxcX60Qh_171;
      NI64 eX60Qh_173;
      {
        NF64 xX60Qh_182 = xX60Qh_169;
        {
          NU64 X60QxcX60Qh_184;
          copyMem_0_sysvq0asl((&X60QxcX60Qh_184), (&xX60Qh_182), sizeof(NU64));
          NU64 ixX60Qh_185 = X60QxcX60Qh_184;
          eX60Qh_173 = ((NI64)(((NI64)((NU64)(((NU64)(ixX60Qh_185 & ((NU64)9218868437227405312ull))) >> ((NI64)IL64(52))))) - ((NI64)IL64(1023))));
          returnLabelX60Qh_186: ;}}
      if  (((NI64)IL64(52)) <= eX60Qh_173) {
        {
          X60Qx_15 = (X60Qt_0_IAtupleAfS64ZAiS64_fre3u7p9p1){
            .fld_0 = xX60Qh_169, .fld_1 = IL64(0)}
          ;
          goto returnLabelX60Qh_181;}}
      ;
      NU64 X60QxX60Qh_174;
      if  (eX60Qh_173 < IL64(0)) {
        {
          X60QxX60Qh_174 = ((NU64) ~ ((NU64)9223372036854775808ull));}}
      else {
        {
          X60QxX60Qh_174 = ((NU64)(((NU64)4503599627370495ull) >> ((NU32)eX60Qh_173)));}}
      ;
      NU64 clearMaskX60Qh_175 = X60QxX60Qh_174;
      NU64 clearedX60Qh_176 = ((NU64)(xiX60Qh_172 & clearMaskX60Qh_175));
      NI64 X60QxX60Qh_177;
      if  (clearedX60Qh_176 == ((NU64)0ull)) {
        {
          X60QxX60Qh_177 = IL64(0);}}
      else {
        {
          X60QxX60Qh_177 = IL64(1);}}
      ;
      NI64 statusX60Qh_178 = X60QxX60Qh_177;
      NU64 X60QxcX60Qh_179 = ((NU64)(xiX60Qh_172 ^ clearedX60Qh_176));
      NF64 X60QxcX60Qh_180;
      copyMem_0_sysvq0asl((&X60QxcX60Qh_180), (&X60QxcX60Qh_179), sizeof(NF64));
      X60Qx_15 = (X60Qt_0_IAtupleAfS64ZAiS64_fre3u7p9p1){
        .fld_0 = X60QxcX60Qh_180, .fld_1 = statusX60Qh_178}
      ;
      returnLabelX60Qh_181: ;}}
  result_19 = X60Qx_15.fld_0;
  return result_19;}
static inline NF64 roundHalfEven_0_kerwu16of(NF64 a_5){
  NF64 result_5;
  NF64 size_1 = abs_1_sysvq0asl(a_5);
  NF64 whole_0 = ((NF64)(((NF64)(size_1 + 4503599627370496.0)) - 4503599627370496.0));
  NF64 X60Qx_16;
  if  (size_1 < 4503599627370496.0) {
    {
      X60Qx_16 = whole_0;}}
  else {
    {
      X60Qx_16 = size_1;}}
  ;
  result_5 = withSignOf_0_matw3z3tk1(X60Qx_16, a_5);
  return result_5;}
static inline NI8 minusQpercentQ_0_sysvq0asl(NI8 x_138, NI8 y_95){
  NI8 result_6;
  result_6 = ((NI8)((NU8)(((NU8)x_138) - ((NU8)y_95))));
  return result_6;}
static inline NI64 minusQpercentQ_3_sysvq0asl(NI64 x_141, NI64 y_98){
  NI64 result_9;
  result_9 = ((NI64)((NU64)(((NU64)x_141) - ((NU64)y_98))));
  return result_9;}
static inline NI64 plusQpercentQ_3_sysvq0asl(NI64 x_137, NI64 y_94){
  NI64 result_5;
  result_5 = ((NI64)((NU64)(((NU64)x_137) + ((NU64)y_94))));
  return result_5;}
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
static inline NI16 minusQpercentQ_1_sysvq0asl(NI16 x_139, NI16 y_96){
  NI16 result_7;
  result_7 = ((NI16)((NU16)(((NU16)x_139) - ((NU16)y_96))));
  return result_7;}
static inline NI32 minusQpercentQ_2_sysvq0asl(NI32 x_140, NI32 y_97){
  NI32 result_8;
  result_8 = ((NI32)((NU32)(((NU32)x_140) - ((NU32)y_97))));
  return result_8;}
static inline NB8 isNan_0_coml2yl7h1(NF64 x_1){
  NB8 result_2;
  result_2 = (!(x_1 == x_1));
  return result_2;}
static inline NB8 isFinite_0_coml2yl7h1(NF64 x_2){
  NB8 result_3;
  result_3 = (((NF64)(x_2 - x_2)) == 0.0);
  return result_3;}
static inline NF64 toSingle_0_sincritmb(NF64 x_0){
  NF64 result_0;
  result_0 = ((NF64)((NF32)x_0));
  return result_0;}
static inline void copyMem_0_sysvq0asl(void* dest_8, void* src_5, NI64 size_6){
  memcpy(dest_8, src_5, ((size_t)size_6));}
static inline NF64 withSignOf_0_matw3z3tk1(NF64 x_2, NF64 y_1){
  NF64 result_2;
  result_2 = copySign_1_rou5f6hwp(x_2, y_1);
  return result_2;}
