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
typedef NU8 DKind_0_dtyez3dct1;

#define dkBool_0_dtyez3dct1 ((NU8)IL64(0))
#define dkSigned_0_dtyez3dct1 ((NU8)IL64(1))
#define dkUnsigned_0_dtyez3dct1 ((NU8)IL64(2))
#define dkFloat_0_dtyez3dct1 ((NU8)IL64(3))
#define dkComplex_0_dtyez3dct1 ((NU8)IL64(4))
extern ErrorCode_0_sysvq0asl checkWalk_0_bufycwoyy1(Walk_0_bufycwoyy1* w_3, NI64 xlen_0, NI64 ylen_0, NI64 zlen_0);
extern NB8 nextRun_0_bufycwoyy1(Walk_0_bufycwoyy1* w_0);
static inline NF32 single_1_sincritmb(NF64 x_1);
static inline NF64 clamped_0_kerwu16of(NF64 v_4, NF64 least_0, NF64 most_0);
static inline NI8 wholeInt8_0_wraio4z7v1(NF64 x_0);
static inline NI16 wholeInt16_0_wraio4z7v1(NF64 x_2);
static inline NI32 wholeInt32_0_wraio4z7v1(NF64 x_4);
static inline NI64 floatToSigned_0_kerwu16of(NF64 v_2, NI64 bits_11);
static inline NU8 wholeUint8_0_wraio4z7v1(NF64 x_6);
static inline NU16 wholeUint16_0_wraio4z7v1(NF64 x_8);
static inline NU32 wholeUint32_0_wraio4z7v1(NF64 x_10);
static inline NU64 floatToUnsigned_0_kerwu16of(NF64 v_3, NI64 bits_12);
extern DKind_0_dtyez3dct1 kind_0_dtyez3dct1(DType_0_dtyez3dct1 d_1);
ErrorCode_0_sysvq0asl floatToFloat_0_casgqvlte(Walk_0_bufycwoyy1* w_0, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* x_0, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* o_0){
  switch ((*x_0).d_00.dtype_0){
    case IL64(9):
    {
      {
        NF32* xs_0;
        {
          {
            xs_0 = (*(&(*x_0).d_00.f32_0)).first_0;
            returnLabelX60Qh_3: ;}}
        NF32* ys_0;
        {
          {
            ys_0 = (*(&(*x_0).d_00.f32_0)).first_0;
            returnLabelX60Qh_6: ;}}
        NF32* orow_0;
        {
          {
            orow_0 = (*(&(*x_0).d_00.f32_0)).first_0;
            returnLabelX60Qh_9: ;}}
        NI64 xlen_0;
        {
          {
            xlen_0 = (*(&(*x_0).d_00.f32_0)).count_0;
            returnLabelX60Qh_12: ;}}
        NI64 ylen_0;
        {
          {
            ylen_0 = (*(&(*x_0).d_00.f32_0)).count_0;
            returnLabelX60Qh_15: ;}}
        NI64 olen_0;
        {
          {
            olen_0 = (*(&(*x_0).d_00.f32_0)).count_0;
            returnLabelX60Qh_18: ;}}
        switch ((*o_0).d_00.dtype_0){
          case IL64(9):
          {
            {
              NF32* outs_2;
              {
                {
                  outs_2 = (*(&(*o_0).d_00.f32_0)).first_0;
                  returnLabelX60Qh_21: ;}}
              NI64 outlen_2;
              {
                {
                  outlen_2 = (*(&(*o_0).d_00.f32_0)).count_0;
                  returnLabelX60Qh_24: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_0 = checkWalk_0_bufycwoyy1((&(*w_0)), xlen_0, ylen_0, outlen_2);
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
                              NF32 X60Qx_1 = single_1_sincritmb(((NF64)xs_0[i_0]));
                              outs_2[k_0] = X60Qx_1;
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
                    NB8 X60Qx_2 = nextRun_0_bufycwoyy1(w_0);
                    if  (X60Qx_2) {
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
                                NF32 X60Qx_3 = single_1_sincritmb(((NF64)xs_0[i_1]));
                                outs_2[k_1] = X60Qx_3;
                                i_1 = ((NI64)(i_1 + si_1));
                                j_1 = ((NI64)(j_1 + sj_1));
                                k_1 = ((NI64)(k_1 + IL64(1)));}
                              if (!(k_1 < last_1)) break;}}
                          ;
                          XC2QXB4Qlx_17: ;}
                        X60Qx_2 = nextRun_0_bufycwoyy1(w_0);
                        if (!(X60Qx_2)) break;}}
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
                      NB8 X60Qx_4 = nextRun_0_bufycwoyy1(w_0);
                      if  (X60Qx_4) {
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
                                  NF32 X60Qx_5 = single_1_sincritmb(((NF64)xs_0[i_2]));
                                  outs_2[k_2] = X60Qx_5;
                                  i_2 = ((NI64)(i_2 + si_2));
                                  j_2 = ((NI64)(j_2 + sj_2));
                                  k_2 = ((NI64)(k_2 + IL64(1)));}
                                if (!(k_2 < last_2)) break;}}
                            ;
                            XC2QXB4Qlx_26: ;}
                          X60Qx_4 = nextRun_0_bufycwoyy1(w_0);
                          if (!(X60Qx_4)) break;}}
                      ;
                      XC2QXB4Qlx_24: ;}}
                  goto XC2QXB4Qce_20;
                  XC2QXB4Qcl_21: ;
                  {
                    {
                      NI64 k_3 = IL64(0);
                      NB8 X60Qx_6 = nextRun_0_bufycwoyy1(w_0);
                      if  (X60Qx_6) {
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
                                  NF32 X60Qx_7 = single_1_sincritmb(((NF64)xs_0[i_3]));
                                  outs_2[k_3] = X60Qx_7;
                                  i_3 = ((NI64)(i_3 + si_3));
                                  j_3 = ((NI64)(j_3 + sj_3));
                                  k_3 = ((NI64)(k_3 + IL64(1)));}
                                if (!(k_3 < last_3)) break;}}
                            ;
                            XC2QXB4Qlx_31: ;}
                          X60Qx_6 = nextRun_0_bufycwoyy1(w_0);
                          if (!(X60Qx_6)) break;}}
                      ;
                      XC2QXB4Qlx_29: ;}}
                  XC2QXB4Qce_20: ;}
                XC2QXB4Qce_11: ;}
              XC2QXB4Qce_2: ;}}
          break;
          case IL64(10):
          {
            {
              NF64* outs_3;
              {
                {
                  outs_3 = (*(&(*o_0).d_00.f64_0)).first_0;
                  returnLabelX60Qh_27: ;}}
              NI64 outlen_3;
              {
                {
                  outlen_3 = (*(&(*o_0).d_00.f64_0)).count_0;
                  returnLabelX60Qh_30: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_1 = checkWalk_0_bufycwoyy1((&(*w_0)), xlen_0, ylen_0, outlen_3);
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
                  NB8 X60Qx_8 = nextRun_0_bufycwoyy1(w_0);
                  if  (X60Qx_8) {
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
                              outs_3[k_4] = ((NF64)xs_0[i_4]);
                              i_4 = ((NI64)(i_4 + si_4));
                              j_4 = ((NI64)(j_4 + sj_4));
                              k_4 = ((NI64)(k_4 + IL64(1)));}
                            if (!(k_4 < last_4)) break;}}
                        ;
                        XC2QXB4Qlx_40: ;}
                      X60Qx_8 = nextRun_0_bufycwoyy1(w_0);
                      if (!(X60Qx_8)) break;}}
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
                    NB8 X60Qx_9 = nextRun_0_bufycwoyy1(w_0);
                    if  (X60Qx_9) {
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
                                outs_3[k_5] = ((NF64)xs_0[i_5]);
                                i_5 = ((NI64)(i_5 + si_5));
                                j_5 = ((NI64)(j_5 + sj_5));
                                k_5 = ((NI64)(k_5 + IL64(1)));}
                              if (!(k_5 < last_5)) break;}}
                          ;
                          XC2QXB4Qlx_49: ;}
                        X60Qx_9 = nextRun_0_bufycwoyy1(w_0);
                        if (!(X60Qx_9)) break;}}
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
                      NB8 X60Qx_10 = nextRun_0_bufycwoyy1(w_0);
                      if  (X60Qx_10) {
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
                                  outs_3[k_6] = ((NF64)xs_0[i_6]);
                                  i_6 = ((NI64)(i_6 + si_6));
                                  j_6 = ((NI64)(j_6 + sj_6));
                                  k_6 = ((NI64)(k_6 + IL64(1)));}
                                if (!(k_6 < last_6)) break;}}
                            ;
                            XC2QXB4Qlx_58: ;}
                          X60Qx_10 = nextRun_0_bufycwoyy1(w_0);
                          if (!(X60Qx_10)) break;}}
                      ;
                      XC2QXB4Qlx_56: ;}}
                  goto XC2QXB4Qce_52;
                  XC2QXB4Qcl_53: ;
                  {
                    {
                      NI64 k_7 = IL64(0);
                      NB8 X60Qx_11 = nextRun_0_bufycwoyy1(w_0);
                      if  (X60Qx_11) {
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
                                  outs_3[k_7] = ((NF64)xs_0[i_7]);
                                  i_7 = ((NI64)(i_7 + si_7));
                                  j_7 = ((NI64)(j_7 + sj_7));
                                  k_7 = ((NI64)(k_7 + IL64(1)));}
                                if (!(k_7 < last_7)) break;}}
                            ;
                            XC2QXB4Qlx_63: ;}
                          X60Qx_11 = nextRun_0_bufycwoyy1(w_0);
                          if (!(X60Qx_11)) break;}}
                      ;
                      XC2QXB4Qlx_61: ;}}
                  XC2QXB4Qce_52: ;}
                XC2QXB4Qce_43: ;}
              XC2QXB4Qce_34: ;}}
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
        NF64* xs_1;
        {
          {
            xs_1 = (*(&(*x_0).d_00.f64_0)).first_0;
            returnLabelX60Qh_33: ;}}
        NF64* ys_1;
        {
          {
            ys_1 = (*(&(*x_0).d_00.f64_0)).first_0;
            returnLabelX60Qh_36: ;}}
        NF64* orow_1;
        {
          {
            orow_1 = (*(&(*x_0).d_00.f64_0)).first_0;
            returnLabelX60Qh_39: ;}}
        NI64 xlen_1;
        {
          {
            xlen_1 = (*(&(*x_0).d_00.f64_0)).count_0;
            returnLabelX60Qh_42: ;}}
        NI64 ylen_1;
        {
          {
            ylen_1 = (*(&(*x_0).d_00.f64_0)).count_0;
            returnLabelX60Qh_45: ;}}
        NI64 olen_1;
        {
          {
            olen_1 = (*(&(*x_0).d_00.f64_0)).count_0;
            returnLabelX60Qh_48: ;}}
        switch ((*o_0).d_00.dtype_0){
          case IL64(9):
          {
            {
              NF32* outs_4;
              {
                {
                  outs_4 = (*(&(*o_0).d_00.f32_0)).first_0;
                  returnLabelX60Qh_51: ;}}
              NI64 outlen_4;
              {
                {
                  outlen_4 = (*(&(*o_0).d_00.f32_0)).count_0;
                  returnLabelX60Qh_54: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_2 = checkWalk_0_bufycwoyy1((&(*w_0)), xlen_1, ylen_1, outlen_4);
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
                              NF32 X60Qx_13 = single_1_sincritmb(xs_1[i_8]);
                              outs_4[k_8] = X60Qx_13;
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
                                NF32 X60Qx_15 = single_1_sincritmb(xs_1[i_9]);
                                outs_4[k_9] = X60Qx_15;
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
                                  NF32 X60Qx_17 = single_1_sincritmb(xs_1[i_10]);
                                  outs_4[k_10] = X60Qx_17;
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
                                  NF32 X60Qx_19 = single_1_sincritmb(xs_1[i_11]);
                                  outs_4[k_11] = X60Qx_19;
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
          break;
          case IL64(10):
          {
            {
              NF64* outs_5;
              {
                {
                  outs_5 = (*(&(*o_0).d_00.f64_0)).first_0;
                  returnLabelX60Qh_57: ;}}
              NI64 outlen_5;
              {
                {
                  outlen_5 = (*(&(*o_0).d_00.f64_0)).count_0;
                  returnLabelX60Qh_60: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_3 = checkWalk_0_bufycwoyy1((&(*w_0)), xlen_1, ylen_1, outlen_5);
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
                              outs_5[k_12] = xs_1[i_12];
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
                                outs_5[k_13] = xs_1[i_13];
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
                                  outs_5[k_14] = xs_1[i_14];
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
                                  outs_5[k_15] = xs_1[i_15];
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
ErrorCode_0_sysvq0asl floatToBool_0_casgqvlte(Walk_0_bufycwoyy1* w_1, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* x_1, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* o_1){
  NB8* answers_0;
  {
    {
      answers_0 = (*(&(*o_1).d_00.b_0)).first_0;
      returnLabelX60Qh_63: ;}}
  switch ((*x_1).d_00.dtype_0){
    case IL64(9):
    {
      {
        NF32* xs_2;
        {
          {
            xs_2 = (*(&(*x_1).d_00.f32_0)).first_0;
            returnLabelX60Qh_66: ;}}
        NF32* ys_2;
        {
          {
            ys_2 = (*(&(*x_1).d_00.f32_0)).first_0;
            returnLabelX60Qh_69: ;}}
        NF32* orow_2;
        {
          {
            orow_2 = (*(&(*x_1).d_00.f32_0)).first_0;
            returnLabelX60Qh_72: ;}}
        NI64 xlen_2;
        {
          {
            xlen_2 = (*(&(*x_1).d_00.f32_0)).count_0;
            returnLabelX60Qh_75: ;}}
        NI64 ylen_2;
        {
          {
            ylen_2 = (*(&(*x_1).d_00.f32_0)).count_0;
            returnLabelX60Qh_78: ;}}
        NI64 olen_2;
        {
          {
            olen_2 = (*(&(*x_1).d_00.f32_0)).count_0;
            returnLabelX60Qh_81: ;}}
        NI64 X60Qx_24;
        {
          {
            X60Qx_24 = (*(&(*o_1).d_00.b_0)).count_0;
            returnLabelX60Qh_84: ;}}
        ErrorCode_0_sysvq0asl X60QcanRaise_0 = checkWalk_0_bufycwoyy1((&(*w_1)), xlen_2, ylen_2, X60Qx_24);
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
            NI64 k_16 = IL64(0);
            NB8 X60Qx_25 = nextRun_0_bufycwoyy1(w_1);
            if  (X60Qx_25) {
              while  (NIM_TRUE) {
                {
                  NI64 i_16 = (*w_1).i_0;
                  NI64 j_16 = (*w_1).j_0;
                  NI64 si_16 = IL64(1);
                  NI64 sj_16 = IL64(1);
                  NI64 last_16 = ((NI64)(k_16 + (*w_1).n_0));
                  if  (k_16 < last_16) {
                    while  (NIM_TRUE) {
                      {
                        answers_0[k_16] = (!(xs_2[i_16] == ((NF32)0.0)));
                        i_16 = ((NI64)(i_16 + si_16));
                        j_16 = ((NI64)(j_16 + sj_16));
                        k_16 = ((NI64)(k_16 + IL64(1)));}
                      if (!(k_16 < last_16)) break;}}
                  ;
                  XC2QXB4Qlx_8: ;}
                X60Qx_25 = nextRun_0_bufycwoyy1(w_1);
                if (!(X60Qx_25)) break;}}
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
              NI64 k_17 = IL64(0);
              NB8 X60Qx_26 = nextRun_0_bufycwoyy1(w_1);
              if  (X60Qx_26) {
                while  (NIM_TRUE) {
                  {
                    NI64 i_17 = (*w_1).i_0;
                    NI64 j_17 = (*w_1).j_0;
                    NI64 si_17 = IL64(1);
                    NI64 sj_17 = IL64(0);
                    NI64 last_17 = ((NI64)(k_17 + (*w_1).n_0));
                    if  (k_17 < last_17) {
                      while  (NIM_TRUE) {
                        {
                          answers_0[k_17] = (!(xs_2[i_17] == ((NF32)0.0)));
                          i_17 = ((NI64)(i_17 + si_17));
                          j_17 = ((NI64)(j_17 + sj_17));
                          k_17 = ((NI64)(k_17 + IL64(1)));}
                        if (!(k_17 < last_17)) break;}}
                    ;
                    XC2QXB4Qlx_17: ;}
                  X60Qx_26 = nextRun_0_bufycwoyy1(w_1);
                  if (!(X60Qx_26)) break;}}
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
                NI64 k_18 = IL64(0);
                NB8 X60Qx_27 = nextRun_0_bufycwoyy1(w_1);
                if  (X60Qx_27) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_18 = (*w_1).i_0;
                      NI64 j_18 = (*w_1).j_0;
                      NI64 si_18 = IL64(0);
                      NI64 sj_18 = IL64(1);
                      NI64 last_18 = ((NI64)(k_18 + (*w_1).n_0));
                      if  (k_18 < last_18) {
                        while  (NIM_TRUE) {
                          {
                            answers_0[k_18] = (!(xs_2[i_18] == ((NF32)0.0)));
                            i_18 = ((NI64)(i_18 + si_18));
                            j_18 = ((NI64)(j_18 + sj_18));
                            k_18 = ((NI64)(k_18 + IL64(1)));}
                          if (!(k_18 < last_18)) break;}}
                      ;
                      XC2QXB4Qlx_26: ;}
                    X60Qx_27 = nextRun_0_bufycwoyy1(w_1);
                    if (!(X60Qx_27)) break;}}
                ;
                XC2QXB4Qlx_24: ;}}
            goto XC2QXB4Qce_20;
            XC2QXB4Qcl_21: ;
            {
              {
                NI64 k_19 = IL64(0);
                NB8 X60Qx_28 = nextRun_0_bufycwoyy1(w_1);
                if  (X60Qx_28) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_19 = (*w_1).i_0;
                      NI64 j_19 = (*w_1).j_0;
                      NI64 si_19 = (*w_1).si_0;
                      NI64 sj_19 = (*w_1).sj_0;
                      NI64 last_19 = ((NI64)(k_19 + (*w_1).n_0));
                      if  (k_19 < last_19) {
                        while  (NIM_TRUE) {
                          {
                            answers_0[k_19] = (!(xs_2[i_19] == ((NF32)0.0)));
                            i_19 = ((NI64)(i_19 + si_19));
                            j_19 = ((NI64)(j_19 + sj_19));
                            k_19 = ((NI64)(k_19 + IL64(1)));}
                          if (!(k_19 < last_19)) break;}}
                      ;
                      XC2QXB4Qlx_31: ;}
                    X60Qx_28 = nextRun_0_bufycwoyy1(w_1);
                    if (!(X60Qx_28)) break;}}
                ;
                XC2QXB4Qlx_29: ;}}
            XC2QXB4Qce_20: ;}
          XC2QXB4Qce_11: ;}
        XC2QXB4Qce_2: ;}}
    break;
    case IL64(10):
    {
      {
        NF64* xs_3;
        {
          {
            xs_3 = (*(&(*x_1).d_00.f64_0)).first_0;
            returnLabelX60Qh_87: ;}}
        NF64* ys_3;
        {
          {
            ys_3 = (*(&(*x_1).d_00.f64_0)).first_0;
            returnLabelX60Qh_90: ;}}
        NF64* orow_3;
        {
          {
            orow_3 = (*(&(*x_1).d_00.f64_0)).first_0;
            returnLabelX60Qh_93: ;}}
        NI64 xlen_3;
        {
          {
            xlen_3 = (*(&(*x_1).d_00.f64_0)).count_0;
            returnLabelX60Qh_96: ;}}
        NI64 ylen_3;
        {
          {
            ylen_3 = (*(&(*x_1).d_00.f64_0)).count_0;
            returnLabelX60Qh_99: ;}}
        NI64 olen_3;
        {
          {
            olen_3 = (*(&(*x_1).d_00.f64_0)).count_0;
            returnLabelX60Qh_102: ;}}
        NI64 X60Qx_29;
        {
          {
            X60Qx_29 = (*(&(*o_1).d_00.b_0)).count_0;
            returnLabelX60Qh_105: ;}}
        ErrorCode_0_sysvq0asl X60QcanRaise_1 = checkWalk_0_bufycwoyy1((&(*w_1)), xlen_3, ylen_3, X60Qx_29);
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
            NI64 k_20 = IL64(0);
            NB8 X60Qx_30 = nextRun_0_bufycwoyy1(w_1);
            if  (X60Qx_30) {
              while  (NIM_TRUE) {
                {
                  NI64 i_20 = (*w_1).i_0;
                  NI64 j_20 = (*w_1).j_0;
                  NI64 si_20 = IL64(1);
                  NI64 sj_20 = IL64(1);
                  NI64 last_20 = ((NI64)(k_20 + (*w_1).n_0));
                  if  (k_20 < last_20) {
                    while  (NIM_TRUE) {
                      {
                        answers_0[k_20] = (!(xs_3[i_20] == 0.0));
                        i_20 = ((NI64)(i_20 + si_20));
                        j_20 = ((NI64)(j_20 + sj_20));
                        k_20 = ((NI64)(k_20 + IL64(1)));}
                      if (!(k_20 < last_20)) break;}}
                  ;
                  XC2QXB4Qlx_40: ;}
                X60Qx_30 = nextRun_0_bufycwoyy1(w_1);
                if (!(X60Qx_30)) break;}}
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
              NI64 k_21 = IL64(0);
              NB8 X60Qx_31 = nextRun_0_bufycwoyy1(w_1);
              if  (X60Qx_31) {
                while  (NIM_TRUE) {
                  {
                    NI64 i_21 = (*w_1).i_0;
                    NI64 j_21 = (*w_1).j_0;
                    NI64 si_21 = IL64(1);
                    NI64 sj_21 = IL64(0);
                    NI64 last_21 = ((NI64)(k_21 + (*w_1).n_0));
                    if  (k_21 < last_21) {
                      while  (NIM_TRUE) {
                        {
                          answers_0[k_21] = (!(xs_3[i_21] == 0.0));
                          i_21 = ((NI64)(i_21 + si_21));
                          j_21 = ((NI64)(j_21 + sj_21));
                          k_21 = ((NI64)(k_21 + IL64(1)));}
                        if (!(k_21 < last_21)) break;}}
                    ;
                    XC2QXB4Qlx_49: ;}
                  X60Qx_31 = nextRun_0_bufycwoyy1(w_1);
                  if (!(X60Qx_31)) break;}}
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
                NI64 k_22 = IL64(0);
                NB8 X60Qx_32 = nextRun_0_bufycwoyy1(w_1);
                if  (X60Qx_32) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_22 = (*w_1).i_0;
                      NI64 j_22 = (*w_1).j_0;
                      NI64 si_22 = IL64(0);
                      NI64 sj_22 = IL64(1);
                      NI64 last_22 = ((NI64)(k_22 + (*w_1).n_0));
                      if  (k_22 < last_22) {
                        while  (NIM_TRUE) {
                          {
                            answers_0[k_22] = (!(xs_3[i_22] == 0.0));
                            i_22 = ((NI64)(i_22 + si_22));
                            j_22 = ((NI64)(j_22 + sj_22));
                            k_22 = ((NI64)(k_22 + IL64(1)));}
                          if (!(k_22 < last_22)) break;}}
                      ;
                      XC2QXB4Qlx_58: ;}
                    X60Qx_32 = nextRun_0_bufycwoyy1(w_1);
                    if (!(X60Qx_32)) break;}}
                ;
                XC2QXB4Qlx_56: ;}}
            goto XC2QXB4Qce_52;
            XC2QXB4Qcl_53: ;
            {
              {
                NI64 k_23 = IL64(0);
                NB8 X60Qx_33 = nextRun_0_bufycwoyy1(w_1);
                if  (X60Qx_33) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_23 = (*w_1).i_0;
                      NI64 j_23 = (*w_1).j_0;
                      NI64 si_23 = (*w_1).si_0;
                      NI64 sj_23 = (*w_1).sj_0;
                      NI64 last_23 = ((NI64)(k_23 + (*w_1).n_0));
                      if  (k_23 < last_23) {
                        while  (NIM_TRUE) {
                          {
                            answers_0[k_23] = (!(xs_3[i_23] == 0.0));
                            i_23 = ((NI64)(i_23 + si_23));
                            j_23 = ((NI64)(j_23 + sj_23));
                            k_23 = ((NI64)(k_23 + IL64(1)));}
                          if (!(k_23 < last_23)) break;}}
                      ;
                      XC2QXB4Qlx_63: ;}
                    X60Qx_33 = nextRun_0_bufycwoyy1(w_1);
                    if (!(X60Qx_33)) break;}}
                ;
                XC2QXB4Qlx_61: ;}}
            XC2QXB4Qce_52: ;}
          XC2QXB4Qce_43: ;}
        XC2QXB4Qce_34: ;}}
    break;
    default:
    {
      {
        }}
    break;}
  return IL64(0);}
ErrorCode_0_sysvq0asl floatToSigned_0_casgqvlte(Walk_0_bufycwoyy1* w_2, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* x_2, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* o_2){
  switch ((*x_2).d_00.dtype_0){
    case IL64(9):
    {
      {
        NF32* xs_4;
        {
          {
            xs_4 = (*(&(*x_2).d_00.f32_0)).first_0;
            returnLabelX60Qh_108: ;}}
        NF32* ys_4;
        {
          {
            ys_4 = (*(&(*x_2).d_00.f32_0)).first_0;
            returnLabelX60Qh_111: ;}}
        NF32* orow_4;
        {
          {
            orow_4 = (*(&(*x_2).d_00.f32_0)).first_0;
            returnLabelX60Qh_114: ;}}
        NI64 xlen_4;
        {
          {
            xlen_4 = (*(&(*x_2).d_00.f32_0)).count_0;
            returnLabelX60Qh_117: ;}}
        NI64 ylen_4;
        {
          {
            ylen_4 = (*(&(*x_2).d_00.f32_0)).count_0;
            returnLabelX60Qh_120: ;}}
        NI64 olen_4;
        {
          {
            olen_4 = (*(&(*x_2).d_00.f32_0)).count_0;
            returnLabelX60Qh_123: ;}}
        switch ((*o_2).d_00.dtype_0){
          case IL64(1):
          {
            {
              NI8* outs_10;
              {
                {
                  outs_10 = (*(&(*o_2).d_00.i8_0)).first_0;
                  returnLabelX60Qh_126: ;}}
              NI64 outlen_10;
              {
                {
                  outlen_10 = (*(&(*o_2).d_00.i8_0)).count_0;
                  returnLabelX60Qh_129: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_0 = checkWalk_0_bufycwoyy1((&(*w_2)), xlen_4, ylen_4, outlen_10);
              if  (X60QcanRaise_0) {
                return X60QcanRaise_0;}
              ;
              if  ((!((*w_2).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_3;}
              ;
              XC2QXB4Qcz_4: ;
              if  ((!((*w_2).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_3;}
              ;
              XC2QXB4Qct_1: ;
              {
                {
                  NI64 k_24 = IL64(0);
                  NB8 X60Qx_34 = nextRun_0_bufycwoyy1(w_2);
                  if  (X60Qx_34) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_24 = (*w_2).i_0;
                        NI64 j_24 = (*w_2).j_0;
                        NI64 si_24 = IL64(1);
                        NI64 sj_24 = IL64(1);
                        NI64 last_24 = ((NI64)(k_24 + (*w_2).n_0));
                        if  (k_24 < last_24) {
                          while  (NIM_TRUE) {
                            {
                              NF64 X60Qx_35 = clamped_0_kerwu16of(((NF64)xs_4[i_24]), -128.0, 127.0);
                              NI8 X60Qx_36 = wholeInt8_0_wraio4z7v1(X60Qx_35);
                              outs_10[k_24] = X60Qx_36;
                              i_24 = ((NI64)(i_24 + si_24));
                              j_24 = ((NI64)(j_24 + sj_24));
                              k_24 = ((NI64)(k_24 + IL64(1)));}
                            if (!(k_24 < last_24)) break;}}
                        ;
                        XC2QXB4Qlx_8: ;}
                      X60Qx_34 = nextRun_0_bufycwoyy1(w_2);
                      if (!(X60Qx_34)) break;}}
                  ;
                  XC2QXB4Qlx_6: ;}}
              goto XC2QXB4Qce_2;
              XC2QXB4Qcl_3: ;
              {
                if  ((!((*w_2).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_12;}
                ;
                XC2QXB4Qcz_13: ;
                if  ((!((*w_2).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_12;}
                ;
                XC2QXB4Qct_10: ;
                {
                  {
                    NI64 k_25 = IL64(0);
                    NB8 X60Qx_37 = nextRun_0_bufycwoyy1(w_2);
                    if  (X60Qx_37) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_25 = (*w_2).i_0;
                          NI64 j_25 = (*w_2).j_0;
                          NI64 si_25 = IL64(1);
                          NI64 sj_25 = IL64(0);
                          NI64 last_25 = ((NI64)(k_25 + (*w_2).n_0));
                          if  (k_25 < last_25) {
                            while  (NIM_TRUE) {
                              {
                                NF64 X60Qx_38 = clamped_0_kerwu16of(((NF64)xs_4[i_25]), -128.0, 127.0);
                                NI8 X60Qx_39 = wholeInt8_0_wraio4z7v1(X60Qx_38);
                                outs_10[k_25] = X60Qx_39;
                                i_25 = ((NI64)(i_25 + si_25));
                                j_25 = ((NI64)(j_25 + sj_25));
                                k_25 = ((NI64)(k_25 + IL64(1)));}
                              if (!(k_25 < last_25)) break;}}
                          ;
                          XC2QXB4Qlx_17: ;}
                        X60Qx_37 = nextRun_0_bufycwoyy1(w_2);
                        if (!(X60Qx_37)) break;}}
                    ;
                    XC2QXB4Qlx_15: ;}}
                goto XC2QXB4Qce_11;
                XC2QXB4Qcl_12: ;
                {
                  if  ((!((*w_2).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_21;}
                  ;
                  XC2QXB4Qcz_22: ;
                  if  ((!((*w_2).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_21;}
                  ;
                  XC2QXB4Qct_19: ;
                  {
                    {
                      NI64 k_26 = IL64(0);
                      NB8 X60Qx_40 = nextRun_0_bufycwoyy1(w_2);
                      if  (X60Qx_40) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_26 = (*w_2).i_0;
                            NI64 j_26 = (*w_2).j_0;
                            NI64 si_26 = IL64(0);
                            NI64 sj_26 = IL64(1);
                            NI64 last_26 = ((NI64)(k_26 + (*w_2).n_0));
                            if  (k_26 < last_26) {
                              while  (NIM_TRUE) {
                                {
                                  NF64 X60Qx_41 = clamped_0_kerwu16of(((NF64)xs_4[i_26]), -128.0, 127.0);
                                  NI8 X60Qx_42 = wholeInt8_0_wraio4z7v1(X60Qx_41);
                                  outs_10[k_26] = X60Qx_42;
                                  i_26 = ((NI64)(i_26 + si_26));
                                  j_26 = ((NI64)(j_26 + sj_26));
                                  k_26 = ((NI64)(k_26 + IL64(1)));}
                                if (!(k_26 < last_26)) break;}}
                            ;
                            XC2QXB4Qlx_26: ;}
                          X60Qx_40 = nextRun_0_bufycwoyy1(w_2);
                          if (!(X60Qx_40)) break;}}
                      ;
                      XC2QXB4Qlx_24: ;}}
                  goto XC2QXB4Qce_20;
                  XC2QXB4Qcl_21: ;
                  {
                    {
                      NI64 k_27 = IL64(0);
                      NB8 X60Qx_43 = nextRun_0_bufycwoyy1(w_2);
                      if  (X60Qx_43) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_27 = (*w_2).i_0;
                            NI64 j_27 = (*w_2).j_0;
                            NI64 si_27 = (*w_2).si_0;
                            NI64 sj_27 = (*w_2).sj_0;
                            NI64 last_27 = ((NI64)(k_27 + (*w_2).n_0));
                            if  (k_27 < last_27) {
                              while  (NIM_TRUE) {
                                {
                                  NF64 X60Qx_44 = clamped_0_kerwu16of(((NF64)xs_4[i_27]), -128.0, 127.0);
                                  NI8 X60Qx_45 = wholeInt8_0_wraio4z7v1(X60Qx_44);
                                  outs_10[k_27] = X60Qx_45;
                                  i_27 = ((NI64)(i_27 + si_27));
                                  j_27 = ((NI64)(j_27 + sj_27));
                                  k_27 = ((NI64)(k_27 + IL64(1)));}
                                if (!(k_27 < last_27)) break;}}
                            ;
                            XC2QXB4Qlx_31: ;}
                          X60Qx_43 = nextRun_0_bufycwoyy1(w_2);
                          if (!(X60Qx_43)) break;}}
                      ;
                      XC2QXB4Qlx_29: ;}}
                  XC2QXB4Qce_20: ;}
                XC2QXB4Qce_11: ;}
              XC2QXB4Qce_2: ;}}
          break;
          case IL64(2):
          {
            {
              NI16* outs_11;
              {
                {
                  outs_11 = (*(&(*o_2).d_00.i16_0)).first_0;
                  returnLabelX60Qh_132: ;}}
              NI64 outlen_11;
              {
                {
                  outlen_11 = (*(&(*o_2).d_00.i16_0)).count_0;
                  returnLabelX60Qh_135: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_1 = checkWalk_0_bufycwoyy1((&(*w_2)), xlen_4, ylen_4, outlen_11);
              if  (X60QcanRaise_1) {
                return X60QcanRaise_1;}
              ;
              if  ((!((*w_2).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_35;}
              ;
              XC2QXB4Qcz_36: ;
              if  ((!((*w_2).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_35;}
              ;
              XC2QXB4Qct_33: ;
              {
                {
                  NI64 k_28 = IL64(0);
                  NB8 X60Qx_46 = nextRun_0_bufycwoyy1(w_2);
                  if  (X60Qx_46) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_28 = (*w_2).i_0;
                        NI64 j_28 = (*w_2).j_0;
                        NI64 si_28 = IL64(1);
                        NI64 sj_28 = IL64(1);
                        NI64 last_28 = ((NI64)(k_28 + (*w_2).n_0));
                        if  (k_28 < last_28) {
                          while  (NIM_TRUE) {
                            {
                              NF64 X60Qx_47 = clamped_0_kerwu16of(((NF64)xs_4[i_28]), -32768.0, 32767.0);
                              NI16 X60Qx_48 = wholeInt16_0_wraio4z7v1(X60Qx_47);
                              outs_11[k_28] = X60Qx_48;
                              i_28 = ((NI64)(i_28 + si_28));
                              j_28 = ((NI64)(j_28 + sj_28));
                              k_28 = ((NI64)(k_28 + IL64(1)));}
                            if (!(k_28 < last_28)) break;}}
                        ;
                        XC2QXB4Qlx_40: ;}
                      X60Qx_46 = nextRun_0_bufycwoyy1(w_2);
                      if (!(X60Qx_46)) break;}}
                  ;
                  XC2QXB4Qlx_38: ;}}
              goto XC2QXB4Qce_34;
              XC2QXB4Qcl_35: ;
              {
                if  ((!((*w_2).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_44;}
                ;
                XC2QXB4Qcz_45: ;
                if  ((!((*w_2).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_44;}
                ;
                XC2QXB4Qct_42: ;
                {
                  {
                    NI64 k_29 = IL64(0);
                    NB8 X60Qx_49 = nextRun_0_bufycwoyy1(w_2);
                    if  (X60Qx_49) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_29 = (*w_2).i_0;
                          NI64 j_29 = (*w_2).j_0;
                          NI64 si_29 = IL64(1);
                          NI64 sj_29 = IL64(0);
                          NI64 last_29 = ((NI64)(k_29 + (*w_2).n_0));
                          if  (k_29 < last_29) {
                            while  (NIM_TRUE) {
                              {
                                NF64 X60Qx_50 = clamped_0_kerwu16of(((NF64)xs_4[i_29]), -32768.0, 32767.0);
                                NI16 X60Qx_51 = wholeInt16_0_wraio4z7v1(X60Qx_50);
                                outs_11[k_29] = X60Qx_51;
                                i_29 = ((NI64)(i_29 + si_29));
                                j_29 = ((NI64)(j_29 + sj_29));
                                k_29 = ((NI64)(k_29 + IL64(1)));}
                              if (!(k_29 < last_29)) break;}}
                          ;
                          XC2QXB4Qlx_49: ;}
                        X60Qx_49 = nextRun_0_bufycwoyy1(w_2);
                        if (!(X60Qx_49)) break;}}
                    ;
                    XC2QXB4Qlx_47: ;}}
                goto XC2QXB4Qce_43;
                XC2QXB4Qcl_44: ;
                {
                  if  ((!((*w_2).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_53;}
                  ;
                  XC2QXB4Qcz_54: ;
                  if  ((!((*w_2).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_53;}
                  ;
                  XC2QXB4Qct_51: ;
                  {
                    {
                      NI64 k_30 = IL64(0);
                      NB8 X60Qx_52 = nextRun_0_bufycwoyy1(w_2);
                      if  (X60Qx_52) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_30 = (*w_2).i_0;
                            NI64 j_30 = (*w_2).j_0;
                            NI64 si_30 = IL64(0);
                            NI64 sj_30 = IL64(1);
                            NI64 last_30 = ((NI64)(k_30 + (*w_2).n_0));
                            if  (k_30 < last_30) {
                              while  (NIM_TRUE) {
                                {
                                  NF64 X60Qx_53 = clamped_0_kerwu16of(((NF64)xs_4[i_30]), -32768.0, 32767.0);
                                  NI16 X60Qx_54 = wholeInt16_0_wraio4z7v1(X60Qx_53);
                                  outs_11[k_30] = X60Qx_54;
                                  i_30 = ((NI64)(i_30 + si_30));
                                  j_30 = ((NI64)(j_30 + sj_30));
                                  k_30 = ((NI64)(k_30 + IL64(1)));}
                                if (!(k_30 < last_30)) break;}}
                            ;
                            XC2QXB4Qlx_58: ;}
                          X60Qx_52 = nextRun_0_bufycwoyy1(w_2);
                          if (!(X60Qx_52)) break;}}
                      ;
                      XC2QXB4Qlx_56: ;}}
                  goto XC2QXB4Qce_52;
                  XC2QXB4Qcl_53: ;
                  {
                    {
                      NI64 k_31 = IL64(0);
                      NB8 X60Qx_55 = nextRun_0_bufycwoyy1(w_2);
                      if  (X60Qx_55) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_31 = (*w_2).i_0;
                            NI64 j_31 = (*w_2).j_0;
                            NI64 si_31 = (*w_2).si_0;
                            NI64 sj_31 = (*w_2).sj_0;
                            NI64 last_31 = ((NI64)(k_31 + (*w_2).n_0));
                            if  (k_31 < last_31) {
                              while  (NIM_TRUE) {
                                {
                                  NF64 X60Qx_56 = clamped_0_kerwu16of(((NF64)xs_4[i_31]), -32768.0, 32767.0);
                                  NI16 X60Qx_57 = wholeInt16_0_wraio4z7v1(X60Qx_56);
                                  outs_11[k_31] = X60Qx_57;
                                  i_31 = ((NI64)(i_31 + si_31));
                                  j_31 = ((NI64)(j_31 + sj_31));
                                  k_31 = ((NI64)(k_31 + IL64(1)));}
                                if (!(k_31 < last_31)) break;}}
                            ;
                            XC2QXB4Qlx_63: ;}
                          X60Qx_55 = nextRun_0_bufycwoyy1(w_2);
                          if (!(X60Qx_55)) break;}}
                      ;
                      XC2QXB4Qlx_61: ;}}
                  XC2QXB4Qce_52: ;}
                XC2QXB4Qce_43: ;}
              XC2QXB4Qce_34: ;}}
          break;
          case IL64(3):
          {
            {
              NI32* outs_12;
              {
                {
                  outs_12 = (*(&(*o_2).d_00.i32_0)).first_0;
                  returnLabelX60Qh_138: ;}}
              NI64 outlen_12;
              {
                {
                  outlen_12 = (*(&(*o_2).d_00.i32_0)).count_0;
                  returnLabelX60Qh_141: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_2 = checkWalk_0_bufycwoyy1((&(*w_2)), xlen_4, ylen_4, outlen_12);
              if  (X60QcanRaise_2) {
                return X60QcanRaise_2;}
              ;
              if  ((!((*w_2).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_67;}
              ;
              XC2QXB4Qcz_68: ;
              if  ((!((*w_2).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_67;}
              ;
              XC2QXB4Qct_65: ;
              {
                {
                  NI64 k_32 = IL64(0);
                  NB8 X60Qx_58 = nextRun_0_bufycwoyy1(w_2);
                  if  (X60Qx_58) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_32 = (*w_2).i_0;
                        NI64 j_32 = (*w_2).j_0;
                        NI64 si_32 = IL64(1);
                        NI64 sj_32 = IL64(1);
                        NI64 last_32 = ((NI64)(k_32 + (*w_2).n_0));
                        if  (k_32 < last_32) {
                          while  (NIM_TRUE) {
                            {
                              NF64 X60Qx_59 = clamped_0_kerwu16of(((NF64)xs_4[i_32]), -2147483648.0, 2147483647.0);
                              NI32 X60Qx_60 = wholeInt32_0_wraio4z7v1(X60Qx_59);
                              outs_12[k_32] = X60Qx_60;
                              i_32 = ((NI64)(i_32 + si_32));
                              j_32 = ((NI64)(j_32 + sj_32));
                              k_32 = ((NI64)(k_32 + IL64(1)));}
                            if (!(k_32 < last_32)) break;}}
                        ;
                        XC2QXB4Qlx_72: ;}
                      X60Qx_58 = nextRun_0_bufycwoyy1(w_2);
                      if (!(X60Qx_58)) break;}}
                  ;
                  XC2QXB4Qlx_70: ;}}
              goto XC2QXB4Qce_66;
              XC2QXB4Qcl_67: ;
              {
                if  ((!((*w_2).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_76;}
                ;
                XC2QXB4Qcz_77: ;
                if  ((!((*w_2).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_76;}
                ;
                XC2QXB4Qct_74: ;
                {
                  {
                    NI64 k_33 = IL64(0);
                    NB8 X60Qx_61 = nextRun_0_bufycwoyy1(w_2);
                    if  (X60Qx_61) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_33 = (*w_2).i_0;
                          NI64 j_33 = (*w_2).j_0;
                          NI64 si_33 = IL64(1);
                          NI64 sj_33 = IL64(0);
                          NI64 last_33 = ((NI64)(k_33 + (*w_2).n_0));
                          if  (k_33 < last_33) {
                            while  (NIM_TRUE) {
                              {
                                NF64 X60Qx_62 = clamped_0_kerwu16of(((NF64)xs_4[i_33]), -2147483648.0, 2147483647.0);
                                NI32 X60Qx_63 = wholeInt32_0_wraio4z7v1(X60Qx_62);
                                outs_12[k_33] = X60Qx_63;
                                i_33 = ((NI64)(i_33 + si_33));
                                j_33 = ((NI64)(j_33 + sj_33));
                                k_33 = ((NI64)(k_33 + IL64(1)));}
                              if (!(k_33 < last_33)) break;}}
                          ;
                          XC2QXB4Qlx_81: ;}
                        X60Qx_61 = nextRun_0_bufycwoyy1(w_2);
                        if (!(X60Qx_61)) break;}}
                    ;
                    XC2QXB4Qlx_79: ;}}
                goto XC2QXB4Qce_75;
                XC2QXB4Qcl_76: ;
                {
                  if  ((!((*w_2).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_85;}
                  ;
                  XC2QXB4Qcz_86: ;
                  if  ((!((*w_2).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_85;}
                  ;
                  XC2QXB4Qct_83: ;
                  {
                    {
                      NI64 k_34 = IL64(0);
                      NB8 X60Qx_64 = nextRun_0_bufycwoyy1(w_2);
                      if  (X60Qx_64) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_34 = (*w_2).i_0;
                            NI64 j_34 = (*w_2).j_0;
                            NI64 si_34 = IL64(0);
                            NI64 sj_34 = IL64(1);
                            NI64 last_34 = ((NI64)(k_34 + (*w_2).n_0));
                            if  (k_34 < last_34) {
                              while  (NIM_TRUE) {
                                {
                                  NF64 X60Qx_65 = clamped_0_kerwu16of(((NF64)xs_4[i_34]), -2147483648.0, 2147483647.0);
                                  NI32 X60Qx_66 = wholeInt32_0_wraio4z7v1(X60Qx_65);
                                  outs_12[k_34] = X60Qx_66;
                                  i_34 = ((NI64)(i_34 + si_34));
                                  j_34 = ((NI64)(j_34 + sj_34));
                                  k_34 = ((NI64)(k_34 + IL64(1)));}
                                if (!(k_34 < last_34)) break;}}
                            ;
                            XC2QXB4Qlx_90: ;}
                          X60Qx_64 = nextRun_0_bufycwoyy1(w_2);
                          if (!(X60Qx_64)) break;}}
                      ;
                      XC2QXB4Qlx_88: ;}}
                  goto XC2QXB4Qce_84;
                  XC2QXB4Qcl_85: ;
                  {
                    {
                      NI64 k_35 = IL64(0);
                      NB8 X60Qx_67 = nextRun_0_bufycwoyy1(w_2);
                      if  (X60Qx_67) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_35 = (*w_2).i_0;
                            NI64 j_35 = (*w_2).j_0;
                            NI64 si_35 = (*w_2).si_0;
                            NI64 sj_35 = (*w_2).sj_0;
                            NI64 last_35 = ((NI64)(k_35 + (*w_2).n_0));
                            if  (k_35 < last_35) {
                              while  (NIM_TRUE) {
                                {
                                  NF64 X60Qx_68 = clamped_0_kerwu16of(((NF64)xs_4[i_35]), -2147483648.0, 2147483647.0);
                                  NI32 X60Qx_69 = wholeInt32_0_wraio4z7v1(X60Qx_68);
                                  outs_12[k_35] = X60Qx_69;
                                  i_35 = ((NI64)(i_35 + si_35));
                                  j_35 = ((NI64)(j_35 + sj_35));
                                  k_35 = ((NI64)(k_35 + IL64(1)));}
                                if (!(k_35 < last_35)) break;}}
                            ;
                            XC2QXB4Qlx_95: ;}
                          X60Qx_67 = nextRun_0_bufycwoyy1(w_2);
                          if (!(X60Qx_67)) break;}}
                      ;
                      XC2QXB4Qlx_93: ;}}
                  XC2QXB4Qce_84: ;}
                XC2QXB4Qce_75: ;}
              XC2QXB4Qce_66: ;}}
          break;
          case IL64(4):
          {
            {
              NI64* outs_13;
              {
                {
                  outs_13 = (*(&(*o_2).d_00.i64_0)).first_0;
                  returnLabelX60Qh_144: ;}}
              NI64 outlen_13;
              {
                {
                  outlen_13 = (*(&(*o_2).d_00.i64_0)).count_0;
                  returnLabelX60Qh_147: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_3 = checkWalk_0_bufycwoyy1((&(*w_2)), xlen_4, ylen_4, outlen_13);
              if  (X60QcanRaise_3) {
                return X60QcanRaise_3;}
              ;
              if  ((!((*w_2).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_99;}
              ;
              XC2QXB4Qcz_100: ;
              if  ((!((*w_2).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_99;}
              ;
              XC2QXB4Qct_97: ;
              {
                {
                  NI64 k_36 = IL64(0);
                  NB8 X60Qx_70 = nextRun_0_bufycwoyy1(w_2);
                  if  (X60Qx_70) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_36 = (*w_2).i_0;
                        NI64 j_36 = (*w_2).j_0;
                        NI64 si_36 = IL64(1);
                        NI64 sj_36 = IL64(1);
                        NI64 last_36 = ((NI64)(k_36 + (*w_2).n_0));
                        if  (k_36 < last_36) {
                          while  (NIM_TRUE) {
                            {
                              NI64 X60Qx_71 = floatToSigned_0_kerwu16of(((NF64)xs_4[i_36]), IL64(64));
                              outs_13[k_36] = X60Qx_71;
                              i_36 = ((NI64)(i_36 + si_36));
                              j_36 = ((NI64)(j_36 + sj_36));
                              k_36 = ((NI64)(k_36 + IL64(1)));}
                            if (!(k_36 < last_36)) break;}}
                        ;
                        XC2QXB4Qlx_104: ;}
                      X60Qx_70 = nextRun_0_bufycwoyy1(w_2);
                      if (!(X60Qx_70)) break;}}
                  ;
                  XC2QXB4Qlx_102: ;}}
              goto XC2QXB4Qce_98;
              XC2QXB4Qcl_99: ;
              {
                if  ((!((*w_2).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_108;}
                ;
                XC2QXB4Qcz_109: ;
                if  ((!((*w_2).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_108;}
                ;
                XC2QXB4Qct_106: ;
                {
                  {
                    NI64 k_37 = IL64(0);
                    NB8 X60Qx_72 = nextRun_0_bufycwoyy1(w_2);
                    if  (X60Qx_72) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_37 = (*w_2).i_0;
                          NI64 j_37 = (*w_2).j_0;
                          NI64 si_37 = IL64(1);
                          NI64 sj_37 = IL64(0);
                          NI64 last_37 = ((NI64)(k_37 + (*w_2).n_0));
                          if  (k_37 < last_37) {
                            while  (NIM_TRUE) {
                              {
                                NI64 X60Qx_73 = floatToSigned_0_kerwu16of(((NF64)xs_4[i_37]), IL64(64));
                                outs_13[k_37] = X60Qx_73;
                                i_37 = ((NI64)(i_37 + si_37));
                                j_37 = ((NI64)(j_37 + sj_37));
                                k_37 = ((NI64)(k_37 + IL64(1)));}
                              if (!(k_37 < last_37)) break;}}
                          ;
                          XC2QXB4Qlx_113: ;}
                        X60Qx_72 = nextRun_0_bufycwoyy1(w_2);
                        if (!(X60Qx_72)) break;}}
                    ;
                    XC2QXB4Qlx_111: ;}}
                goto XC2QXB4Qce_107;
                XC2QXB4Qcl_108: ;
                {
                  if  ((!((*w_2).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_117;}
                  ;
                  XC2QXB4Qcz_118: ;
                  if  ((!((*w_2).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_117;}
                  ;
                  XC2QXB4Qct_115: ;
                  {
                    {
                      NI64 k_38 = IL64(0);
                      NB8 X60Qx_74 = nextRun_0_bufycwoyy1(w_2);
                      if  (X60Qx_74) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_38 = (*w_2).i_0;
                            NI64 j_38 = (*w_2).j_0;
                            NI64 si_38 = IL64(0);
                            NI64 sj_38 = IL64(1);
                            NI64 last_38 = ((NI64)(k_38 + (*w_2).n_0));
                            if  (k_38 < last_38) {
                              while  (NIM_TRUE) {
                                {
                                  NI64 X60Qx_75 = floatToSigned_0_kerwu16of(((NF64)xs_4[i_38]), IL64(64));
                                  outs_13[k_38] = X60Qx_75;
                                  i_38 = ((NI64)(i_38 + si_38));
                                  j_38 = ((NI64)(j_38 + sj_38));
                                  k_38 = ((NI64)(k_38 + IL64(1)));}
                                if (!(k_38 < last_38)) break;}}
                            ;
                            XC2QXB4Qlx_122: ;}
                          X60Qx_74 = nextRun_0_bufycwoyy1(w_2);
                          if (!(X60Qx_74)) break;}}
                      ;
                      XC2QXB4Qlx_120: ;}}
                  goto XC2QXB4Qce_116;
                  XC2QXB4Qcl_117: ;
                  {
                    {
                      NI64 k_39 = IL64(0);
                      NB8 X60Qx_76 = nextRun_0_bufycwoyy1(w_2);
                      if  (X60Qx_76) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_39 = (*w_2).i_0;
                            NI64 j_39 = (*w_2).j_0;
                            NI64 si_39 = (*w_2).si_0;
                            NI64 sj_39 = (*w_2).sj_0;
                            NI64 last_39 = ((NI64)(k_39 + (*w_2).n_0));
                            if  (k_39 < last_39) {
                              while  (NIM_TRUE) {
                                {
                                  NI64 X60Qx_77 = floatToSigned_0_kerwu16of(((NF64)xs_4[i_39]), IL64(64));
                                  outs_13[k_39] = X60Qx_77;
                                  i_39 = ((NI64)(i_39 + si_39));
                                  j_39 = ((NI64)(j_39 + sj_39));
                                  k_39 = ((NI64)(k_39 + IL64(1)));}
                                if (!(k_39 < last_39)) break;}}
                            ;
                            XC2QXB4Qlx_127: ;}
                          X60Qx_76 = nextRun_0_bufycwoyy1(w_2);
                          if (!(X60Qx_76)) break;}}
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
        NF64* xs_5;
        {
          {
            xs_5 = (*(&(*x_2).d_00.f64_0)).first_0;
            returnLabelX60Qh_150: ;}}
        NF64* ys_5;
        {
          {
            ys_5 = (*(&(*x_2).d_00.f64_0)).first_0;
            returnLabelX60Qh_153: ;}}
        NF64* orow_5;
        {
          {
            orow_5 = (*(&(*x_2).d_00.f64_0)).first_0;
            returnLabelX60Qh_156: ;}}
        NI64 xlen_5;
        {
          {
            xlen_5 = (*(&(*x_2).d_00.f64_0)).count_0;
            returnLabelX60Qh_159: ;}}
        NI64 ylen_5;
        {
          {
            ylen_5 = (*(&(*x_2).d_00.f64_0)).count_0;
            returnLabelX60Qh_162: ;}}
        NI64 olen_5;
        {
          {
            olen_5 = (*(&(*x_2).d_00.f64_0)).count_0;
            returnLabelX60Qh_165: ;}}
        switch ((*o_2).d_00.dtype_0){
          case IL64(1):
          {
            {
              NI8* outs_14;
              {
                {
                  outs_14 = (*(&(*o_2).d_00.i8_0)).first_0;
                  returnLabelX60Qh_168: ;}}
              NI64 outlen_14;
              {
                {
                  outlen_14 = (*(&(*o_2).d_00.i8_0)).count_0;
                  returnLabelX60Qh_171: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_4 = checkWalk_0_bufycwoyy1((&(*w_2)), xlen_5, ylen_5, outlen_14);
              if  (X60QcanRaise_4) {
                return X60QcanRaise_4;}
              ;
              if  ((!((*w_2).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_131;}
              ;
              XC2QXB4Qcz_132: ;
              if  ((!((*w_2).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_131;}
              ;
              XC2QXB4Qct_129: ;
              {
                {
                  NI64 k_40 = IL64(0);
                  NB8 X60Qx_78 = nextRun_0_bufycwoyy1(w_2);
                  if  (X60Qx_78) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_40 = (*w_2).i_0;
                        NI64 j_40 = (*w_2).j_0;
                        NI64 si_40 = IL64(1);
                        NI64 sj_40 = IL64(1);
                        NI64 last_40 = ((NI64)(k_40 + (*w_2).n_0));
                        if  (k_40 < last_40) {
                          while  (NIM_TRUE) {
                            {
                              NF64 X60Qx_79 = clamped_0_kerwu16of(xs_5[i_40], -128.0, 127.0);
                              NI8 X60Qx_80 = wholeInt8_0_wraio4z7v1(X60Qx_79);
                              outs_14[k_40] = X60Qx_80;
                              i_40 = ((NI64)(i_40 + si_40));
                              j_40 = ((NI64)(j_40 + sj_40));
                              k_40 = ((NI64)(k_40 + IL64(1)));}
                            if (!(k_40 < last_40)) break;}}
                        ;
                        XC2QXB4Qlx_136: ;}
                      X60Qx_78 = nextRun_0_bufycwoyy1(w_2);
                      if (!(X60Qx_78)) break;}}
                  ;
                  XC2QXB4Qlx_134: ;}}
              goto XC2QXB4Qce_130;
              XC2QXB4Qcl_131: ;
              {
                if  ((!((*w_2).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_140;}
                ;
                XC2QXB4Qcz_141: ;
                if  ((!((*w_2).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_140;}
                ;
                XC2QXB4Qct_138: ;
                {
                  {
                    NI64 k_41 = IL64(0);
                    NB8 X60Qx_81 = nextRun_0_bufycwoyy1(w_2);
                    if  (X60Qx_81) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_41 = (*w_2).i_0;
                          NI64 j_41 = (*w_2).j_0;
                          NI64 si_41 = IL64(1);
                          NI64 sj_41 = IL64(0);
                          NI64 last_41 = ((NI64)(k_41 + (*w_2).n_0));
                          if  (k_41 < last_41) {
                            while  (NIM_TRUE) {
                              {
                                NF64 X60Qx_82 = clamped_0_kerwu16of(xs_5[i_41], -128.0, 127.0);
                                NI8 X60Qx_83 = wholeInt8_0_wraio4z7v1(X60Qx_82);
                                outs_14[k_41] = X60Qx_83;
                                i_41 = ((NI64)(i_41 + si_41));
                                j_41 = ((NI64)(j_41 + sj_41));
                                k_41 = ((NI64)(k_41 + IL64(1)));}
                              if (!(k_41 < last_41)) break;}}
                          ;
                          XC2QXB4Qlx_145: ;}
                        X60Qx_81 = nextRun_0_bufycwoyy1(w_2);
                        if (!(X60Qx_81)) break;}}
                    ;
                    XC2QXB4Qlx_143: ;}}
                goto XC2QXB4Qce_139;
                XC2QXB4Qcl_140: ;
                {
                  if  ((!((*w_2).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_149;}
                  ;
                  XC2QXB4Qcz_150: ;
                  if  ((!((*w_2).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_149;}
                  ;
                  XC2QXB4Qct_147: ;
                  {
                    {
                      NI64 k_42 = IL64(0);
                      NB8 X60Qx_84 = nextRun_0_bufycwoyy1(w_2);
                      if  (X60Qx_84) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_42 = (*w_2).i_0;
                            NI64 j_42 = (*w_2).j_0;
                            NI64 si_42 = IL64(0);
                            NI64 sj_42 = IL64(1);
                            NI64 last_42 = ((NI64)(k_42 + (*w_2).n_0));
                            if  (k_42 < last_42) {
                              while  (NIM_TRUE) {
                                {
                                  NF64 X60Qx_85 = clamped_0_kerwu16of(xs_5[i_42], -128.0, 127.0);
                                  NI8 X60Qx_86 = wholeInt8_0_wraio4z7v1(X60Qx_85);
                                  outs_14[k_42] = X60Qx_86;
                                  i_42 = ((NI64)(i_42 + si_42));
                                  j_42 = ((NI64)(j_42 + sj_42));
                                  k_42 = ((NI64)(k_42 + IL64(1)));}
                                if (!(k_42 < last_42)) break;}}
                            ;
                            XC2QXB4Qlx_154: ;}
                          X60Qx_84 = nextRun_0_bufycwoyy1(w_2);
                          if (!(X60Qx_84)) break;}}
                      ;
                      XC2QXB4Qlx_152: ;}}
                  goto XC2QXB4Qce_148;
                  XC2QXB4Qcl_149: ;
                  {
                    {
                      NI64 k_43 = IL64(0);
                      NB8 X60Qx_87 = nextRun_0_bufycwoyy1(w_2);
                      if  (X60Qx_87) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_43 = (*w_2).i_0;
                            NI64 j_43 = (*w_2).j_0;
                            NI64 si_43 = (*w_2).si_0;
                            NI64 sj_43 = (*w_2).sj_0;
                            NI64 last_43 = ((NI64)(k_43 + (*w_2).n_0));
                            if  (k_43 < last_43) {
                              while  (NIM_TRUE) {
                                {
                                  NF64 X60Qx_88 = clamped_0_kerwu16of(xs_5[i_43], -128.0, 127.0);
                                  NI8 X60Qx_89 = wholeInt8_0_wraio4z7v1(X60Qx_88);
                                  outs_14[k_43] = X60Qx_89;
                                  i_43 = ((NI64)(i_43 + si_43));
                                  j_43 = ((NI64)(j_43 + sj_43));
                                  k_43 = ((NI64)(k_43 + IL64(1)));}
                                if (!(k_43 < last_43)) break;}}
                            ;
                            XC2QXB4Qlx_159: ;}
                          X60Qx_87 = nextRun_0_bufycwoyy1(w_2);
                          if (!(X60Qx_87)) break;}}
                      ;
                      XC2QXB4Qlx_157: ;}}
                  XC2QXB4Qce_148: ;}
                XC2QXB4Qce_139: ;}
              XC2QXB4Qce_130: ;}}
          break;
          case IL64(2):
          {
            {
              NI16* outs_15;
              {
                {
                  outs_15 = (*(&(*o_2).d_00.i16_0)).first_0;
                  returnLabelX60Qh_174: ;}}
              NI64 outlen_15;
              {
                {
                  outlen_15 = (*(&(*o_2).d_00.i16_0)).count_0;
                  returnLabelX60Qh_177: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_5 = checkWalk_0_bufycwoyy1((&(*w_2)), xlen_5, ylen_5, outlen_15);
              if  (X60QcanRaise_5) {
                return X60QcanRaise_5;}
              ;
              if  ((!((*w_2).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_163;}
              ;
              XC2QXB4Qcz_164: ;
              if  ((!((*w_2).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_163;}
              ;
              XC2QXB4Qct_161: ;
              {
                {
                  NI64 k_44 = IL64(0);
                  NB8 X60Qx_90 = nextRun_0_bufycwoyy1(w_2);
                  if  (X60Qx_90) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_44 = (*w_2).i_0;
                        NI64 j_44 = (*w_2).j_0;
                        NI64 si_44 = IL64(1);
                        NI64 sj_44 = IL64(1);
                        NI64 last_44 = ((NI64)(k_44 + (*w_2).n_0));
                        if  (k_44 < last_44) {
                          while  (NIM_TRUE) {
                            {
                              NF64 X60Qx_91 = clamped_0_kerwu16of(xs_5[i_44], -32768.0, 32767.0);
                              NI16 X60Qx_92 = wholeInt16_0_wraio4z7v1(X60Qx_91);
                              outs_15[k_44] = X60Qx_92;
                              i_44 = ((NI64)(i_44 + si_44));
                              j_44 = ((NI64)(j_44 + sj_44));
                              k_44 = ((NI64)(k_44 + IL64(1)));}
                            if (!(k_44 < last_44)) break;}}
                        ;
                        XC2QXB4Qlx_168: ;}
                      X60Qx_90 = nextRun_0_bufycwoyy1(w_2);
                      if (!(X60Qx_90)) break;}}
                  ;
                  XC2QXB4Qlx_166: ;}}
              goto XC2QXB4Qce_162;
              XC2QXB4Qcl_163: ;
              {
                if  ((!((*w_2).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_172;}
                ;
                XC2QXB4Qcz_173: ;
                if  ((!((*w_2).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_172;}
                ;
                XC2QXB4Qct_170: ;
                {
                  {
                    NI64 k_45 = IL64(0);
                    NB8 X60Qx_93 = nextRun_0_bufycwoyy1(w_2);
                    if  (X60Qx_93) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_45 = (*w_2).i_0;
                          NI64 j_45 = (*w_2).j_0;
                          NI64 si_45 = IL64(1);
                          NI64 sj_45 = IL64(0);
                          NI64 last_45 = ((NI64)(k_45 + (*w_2).n_0));
                          if  (k_45 < last_45) {
                            while  (NIM_TRUE) {
                              {
                                NF64 X60Qx_94 = clamped_0_kerwu16of(xs_5[i_45], -32768.0, 32767.0);
                                NI16 X60Qx_95 = wholeInt16_0_wraio4z7v1(X60Qx_94);
                                outs_15[k_45] = X60Qx_95;
                                i_45 = ((NI64)(i_45 + si_45));
                                j_45 = ((NI64)(j_45 + sj_45));
                                k_45 = ((NI64)(k_45 + IL64(1)));}
                              if (!(k_45 < last_45)) break;}}
                          ;
                          XC2QXB4Qlx_177: ;}
                        X60Qx_93 = nextRun_0_bufycwoyy1(w_2);
                        if (!(X60Qx_93)) break;}}
                    ;
                    XC2QXB4Qlx_175: ;}}
                goto XC2QXB4Qce_171;
                XC2QXB4Qcl_172: ;
                {
                  if  ((!((*w_2).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_181;}
                  ;
                  XC2QXB4Qcz_182: ;
                  if  ((!((*w_2).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_181;}
                  ;
                  XC2QXB4Qct_179: ;
                  {
                    {
                      NI64 k_46 = IL64(0);
                      NB8 X60Qx_96 = nextRun_0_bufycwoyy1(w_2);
                      if  (X60Qx_96) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_46 = (*w_2).i_0;
                            NI64 j_46 = (*w_2).j_0;
                            NI64 si_46 = IL64(0);
                            NI64 sj_46 = IL64(1);
                            NI64 last_46 = ((NI64)(k_46 + (*w_2).n_0));
                            if  (k_46 < last_46) {
                              while  (NIM_TRUE) {
                                {
                                  NF64 X60Qx_97 = clamped_0_kerwu16of(xs_5[i_46], -32768.0, 32767.0);
                                  NI16 X60Qx_98 = wholeInt16_0_wraio4z7v1(X60Qx_97);
                                  outs_15[k_46] = X60Qx_98;
                                  i_46 = ((NI64)(i_46 + si_46));
                                  j_46 = ((NI64)(j_46 + sj_46));
                                  k_46 = ((NI64)(k_46 + IL64(1)));}
                                if (!(k_46 < last_46)) break;}}
                            ;
                            XC2QXB4Qlx_186: ;}
                          X60Qx_96 = nextRun_0_bufycwoyy1(w_2);
                          if (!(X60Qx_96)) break;}}
                      ;
                      XC2QXB4Qlx_184: ;}}
                  goto XC2QXB4Qce_180;
                  XC2QXB4Qcl_181: ;
                  {
                    {
                      NI64 k_47 = IL64(0);
                      NB8 X60Qx_99 = nextRun_0_bufycwoyy1(w_2);
                      if  (X60Qx_99) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_47 = (*w_2).i_0;
                            NI64 j_47 = (*w_2).j_0;
                            NI64 si_47 = (*w_2).si_0;
                            NI64 sj_47 = (*w_2).sj_0;
                            NI64 last_47 = ((NI64)(k_47 + (*w_2).n_0));
                            if  (k_47 < last_47) {
                              while  (NIM_TRUE) {
                                {
                                  NF64 X60Qx_100 = clamped_0_kerwu16of(xs_5[i_47], -32768.0, 32767.0);
                                  NI16 X60Qx_101 = wholeInt16_0_wraio4z7v1(X60Qx_100);
                                  outs_15[k_47] = X60Qx_101;
                                  i_47 = ((NI64)(i_47 + si_47));
                                  j_47 = ((NI64)(j_47 + sj_47));
                                  k_47 = ((NI64)(k_47 + IL64(1)));}
                                if (!(k_47 < last_47)) break;}}
                            ;
                            XC2QXB4Qlx_191: ;}
                          X60Qx_99 = nextRun_0_bufycwoyy1(w_2);
                          if (!(X60Qx_99)) break;}}
                      ;
                      XC2QXB4Qlx_189: ;}}
                  XC2QXB4Qce_180: ;}
                XC2QXB4Qce_171: ;}
              XC2QXB4Qce_162: ;}}
          break;
          case IL64(3):
          {
            {
              NI32* outs_16;
              {
                {
                  outs_16 = (*(&(*o_2).d_00.i32_0)).first_0;
                  returnLabelX60Qh_180: ;}}
              NI64 outlen_16;
              {
                {
                  outlen_16 = (*(&(*o_2).d_00.i32_0)).count_0;
                  returnLabelX60Qh_183: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_6 = checkWalk_0_bufycwoyy1((&(*w_2)), xlen_5, ylen_5, outlen_16);
              if  (X60QcanRaise_6) {
                return X60QcanRaise_6;}
              ;
              if  ((!((*w_2).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_195;}
              ;
              XC2QXB4Qcz_196: ;
              if  ((!((*w_2).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_195;}
              ;
              XC2QXB4Qct_193: ;
              {
                {
                  NI64 k_48 = IL64(0);
                  NB8 X60Qx_102 = nextRun_0_bufycwoyy1(w_2);
                  if  (X60Qx_102) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_48 = (*w_2).i_0;
                        NI64 j_48 = (*w_2).j_0;
                        NI64 si_48 = IL64(1);
                        NI64 sj_48 = IL64(1);
                        NI64 last_48 = ((NI64)(k_48 + (*w_2).n_0));
                        if  (k_48 < last_48) {
                          while  (NIM_TRUE) {
                            {
                              NF64 X60Qx_103 = clamped_0_kerwu16of(xs_5[i_48], -2147483648.0, 2147483647.0);
                              NI32 X60Qx_104 = wholeInt32_0_wraio4z7v1(X60Qx_103);
                              outs_16[k_48] = X60Qx_104;
                              i_48 = ((NI64)(i_48 + si_48));
                              j_48 = ((NI64)(j_48 + sj_48));
                              k_48 = ((NI64)(k_48 + IL64(1)));}
                            if (!(k_48 < last_48)) break;}}
                        ;
                        XC2QXB4Qlx_200: ;}
                      X60Qx_102 = nextRun_0_bufycwoyy1(w_2);
                      if (!(X60Qx_102)) break;}}
                  ;
                  XC2QXB4Qlx_198: ;}}
              goto XC2QXB4Qce_194;
              XC2QXB4Qcl_195: ;
              {
                if  ((!((*w_2).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_204;}
                ;
                XC2QXB4Qcz_205: ;
                if  ((!((*w_2).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_204;}
                ;
                XC2QXB4Qct_202: ;
                {
                  {
                    NI64 k_49 = IL64(0);
                    NB8 X60Qx_105 = nextRun_0_bufycwoyy1(w_2);
                    if  (X60Qx_105) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_49 = (*w_2).i_0;
                          NI64 j_49 = (*w_2).j_0;
                          NI64 si_49 = IL64(1);
                          NI64 sj_49 = IL64(0);
                          NI64 last_49 = ((NI64)(k_49 + (*w_2).n_0));
                          if  (k_49 < last_49) {
                            while  (NIM_TRUE) {
                              {
                                NF64 X60Qx_106 = clamped_0_kerwu16of(xs_5[i_49], -2147483648.0, 2147483647.0);
                                NI32 X60Qx_107 = wholeInt32_0_wraio4z7v1(X60Qx_106);
                                outs_16[k_49] = X60Qx_107;
                                i_49 = ((NI64)(i_49 + si_49));
                                j_49 = ((NI64)(j_49 + sj_49));
                                k_49 = ((NI64)(k_49 + IL64(1)));}
                              if (!(k_49 < last_49)) break;}}
                          ;
                          XC2QXB4Qlx_209: ;}
                        X60Qx_105 = nextRun_0_bufycwoyy1(w_2);
                        if (!(X60Qx_105)) break;}}
                    ;
                    XC2QXB4Qlx_207: ;}}
                goto XC2QXB4Qce_203;
                XC2QXB4Qcl_204: ;
                {
                  if  ((!((*w_2).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_213;}
                  ;
                  XC2QXB4Qcz_214: ;
                  if  ((!((*w_2).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_213;}
                  ;
                  XC2QXB4Qct_211: ;
                  {
                    {
                      NI64 k_50 = IL64(0);
                      NB8 X60Qx_108 = nextRun_0_bufycwoyy1(w_2);
                      if  (X60Qx_108) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_50 = (*w_2).i_0;
                            NI64 j_50 = (*w_2).j_0;
                            NI64 si_50 = IL64(0);
                            NI64 sj_50 = IL64(1);
                            NI64 last_50 = ((NI64)(k_50 + (*w_2).n_0));
                            if  (k_50 < last_50) {
                              while  (NIM_TRUE) {
                                {
                                  NF64 X60Qx_109 = clamped_0_kerwu16of(xs_5[i_50], -2147483648.0, 2147483647.0);
                                  NI32 X60Qx_110 = wholeInt32_0_wraio4z7v1(X60Qx_109);
                                  outs_16[k_50] = X60Qx_110;
                                  i_50 = ((NI64)(i_50 + si_50));
                                  j_50 = ((NI64)(j_50 + sj_50));
                                  k_50 = ((NI64)(k_50 + IL64(1)));}
                                if (!(k_50 < last_50)) break;}}
                            ;
                            XC2QXB4Qlx_218: ;}
                          X60Qx_108 = nextRun_0_bufycwoyy1(w_2);
                          if (!(X60Qx_108)) break;}}
                      ;
                      XC2QXB4Qlx_216: ;}}
                  goto XC2QXB4Qce_212;
                  XC2QXB4Qcl_213: ;
                  {
                    {
                      NI64 k_51 = IL64(0);
                      NB8 X60Qx_111 = nextRun_0_bufycwoyy1(w_2);
                      if  (X60Qx_111) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_51 = (*w_2).i_0;
                            NI64 j_51 = (*w_2).j_0;
                            NI64 si_51 = (*w_2).si_0;
                            NI64 sj_51 = (*w_2).sj_0;
                            NI64 last_51 = ((NI64)(k_51 + (*w_2).n_0));
                            if  (k_51 < last_51) {
                              while  (NIM_TRUE) {
                                {
                                  NF64 X60Qx_112 = clamped_0_kerwu16of(xs_5[i_51], -2147483648.0, 2147483647.0);
                                  NI32 X60Qx_113 = wholeInt32_0_wraio4z7v1(X60Qx_112);
                                  outs_16[k_51] = X60Qx_113;
                                  i_51 = ((NI64)(i_51 + si_51));
                                  j_51 = ((NI64)(j_51 + sj_51));
                                  k_51 = ((NI64)(k_51 + IL64(1)));}
                                if (!(k_51 < last_51)) break;}}
                            ;
                            XC2QXB4Qlx_223: ;}
                          X60Qx_111 = nextRun_0_bufycwoyy1(w_2);
                          if (!(X60Qx_111)) break;}}
                      ;
                      XC2QXB4Qlx_221: ;}}
                  XC2QXB4Qce_212: ;}
                XC2QXB4Qce_203: ;}
              XC2QXB4Qce_194: ;}}
          break;
          case IL64(4):
          {
            {
              NI64* outs_17;
              {
                {
                  outs_17 = (*(&(*o_2).d_00.i64_0)).first_0;
                  returnLabelX60Qh_186: ;}}
              NI64 outlen_17;
              {
                {
                  outlen_17 = (*(&(*o_2).d_00.i64_0)).count_0;
                  returnLabelX60Qh_189: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_7 = checkWalk_0_bufycwoyy1((&(*w_2)), xlen_5, ylen_5, outlen_17);
              if  (X60QcanRaise_7) {
                return X60QcanRaise_7;}
              ;
              if  ((!((*w_2).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_227;}
              ;
              XC2QXB4Qcz_228: ;
              if  ((!((*w_2).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_227;}
              ;
              XC2QXB4Qct_225: ;
              {
                {
                  NI64 k_52 = IL64(0);
                  NB8 X60Qx_114 = nextRun_0_bufycwoyy1(w_2);
                  if  (X60Qx_114) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_52 = (*w_2).i_0;
                        NI64 j_52 = (*w_2).j_0;
                        NI64 si_52 = IL64(1);
                        NI64 sj_52 = IL64(1);
                        NI64 last_52 = ((NI64)(k_52 + (*w_2).n_0));
                        if  (k_52 < last_52) {
                          while  (NIM_TRUE) {
                            {
                              NI64 X60Qx_115 = floatToSigned_0_kerwu16of(xs_5[i_52], IL64(64));
                              outs_17[k_52] = X60Qx_115;
                              i_52 = ((NI64)(i_52 + si_52));
                              j_52 = ((NI64)(j_52 + sj_52));
                              k_52 = ((NI64)(k_52 + IL64(1)));}
                            if (!(k_52 < last_52)) break;}}
                        ;
                        XC2QXB4Qlx_232: ;}
                      X60Qx_114 = nextRun_0_bufycwoyy1(w_2);
                      if (!(X60Qx_114)) break;}}
                  ;
                  XC2QXB4Qlx_230: ;}}
              goto XC2QXB4Qce_226;
              XC2QXB4Qcl_227: ;
              {
                if  ((!((*w_2).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_236;}
                ;
                XC2QXB4Qcz_237: ;
                if  ((!((*w_2).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_236;}
                ;
                XC2QXB4Qct_234: ;
                {
                  {
                    NI64 k_53 = IL64(0);
                    NB8 X60Qx_116 = nextRun_0_bufycwoyy1(w_2);
                    if  (X60Qx_116) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_53 = (*w_2).i_0;
                          NI64 j_53 = (*w_2).j_0;
                          NI64 si_53 = IL64(1);
                          NI64 sj_53 = IL64(0);
                          NI64 last_53 = ((NI64)(k_53 + (*w_2).n_0));
                          if  (k_53 < last_53) {
                            while  (NIM_TRUE) {
                              {
                                NI64 X60Qx_117 = floatToSigned_0_kerwu16of(xs_5[i_53], IL64(64));
                                outs_17[k_53] = X60Qx_117;
                                i_53 = ((NI64)(i_53 + si_53));
                                j_53 = ((NI64)(j_53 + sj_53));
                                k_53 = ((NI64)(k_53 + IL64(1)));}
                              if (!(k_53 < last_53)) break;}}
                          ;
                          XC2QXB4Qlx_241: ;}
                        X60Qx_116 = nextRun_0_bufycwoyy1(w_2);
                        if (!(X60Qx_116)) break;}}
                    ;
                    XC2QXB4Qlx_239: ;}}
                goto XC2QXB4Qce_235;
                XC2QXB4Qcl_236: ;
                {
                  if  ((!((*w_2).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_245;}
                  ;
                  XC2QXB4Qcz_246: ;
                  if  ((!((*w_2).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_245;}
                  ;
                  XC2QXB4Qct_243: ;
                  {
                    {
                      NI64 k_54 = IL64(0);
                      NB8 X60Qx_118 = nextRun_0_bufycwoyy1(w_2);
                      if  (X60Qx_118) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_54 = (*w_2).i_0;
                            NI64 j_54 = (*w_2).j_0;
                            NI64 si_54 = IL64(0);
                            NI64 sj_54 = IL64(1);
                            NI64 last_54 = ((NI64)(k_54 + (*w_2).n_0));
                            if  (k_54 < last_54) {
                              while  (NIM_TRUE) {
                                {
                                  NI64 X60Qx_119 = floatToSigned_0_kerwu16of(xs_5[i_54], IL64(64));
                                  outs_17[k_54] = X60Qx_119;
                                  i_54 = ((NI64)(i_54 + si_54));
                                  j_54 = ((NI64)(j_54 + sj_54));
                                  k_54 = ((NI64)(k_54 + IL64(1)));}
                                if (!(k_54 < last_54)) break;}}
                            ;
                            XC2QXB4Qlx_250: ;}
                          X60Qx_118 = nextRun_0_bufycwoyy1(w_2);
                          if (!(X60Qx_118)) break;}}
                      ;
                      XC2QXB4Qlx_248: ;}}
                  goto XC2QXB4Qce_244;
                  XC2QXB4Qcl_245: ;
                  {
                    {
                      NI64 k_55 = IL64(0);
                      NB8 X60Qx_120 = nextRun_0_bufycwoyy1(w_2);
                      if  (X60Qx_120) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_55 = (*w_2).i_0;
                            NI64 j_55 = (*w_2).j_0;
                            NI64 si_55 = (*w_2).si_0;
                            NI64 sj_55 = (*w_2).sj_0;
                            NI64 last_55 = ((NI64)(k_55 + (*w_2).n_0));
                            if  (k_55 < last_55) {
                              while  (NIM_TRUE) {
                                {
                                  NI64 X60Qx_121 = floatToSigned_0_kerwu16of(xs_5[i_55], IL64(64));
                                  outs_17[k_55] = X60Qx_121;
                                  i_55 = ((NI64)(i_55 + si_55));
                                  j_55 = ((NI64)(j_55 + sj_55));
                                  k_55 = ((NI64)(k_55 + IL64(1)));}
                                if (!(k_55 < last_55)) break;}}
                            ;
                            XC2QXB4Qlx_255: ;}
                          X60Qx_120 = nextRun_0_bufycwoyy1(w_2);
                          if (!(X60Qx_120)) break;}}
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
ErrorCode_0_sysvq0asl floatToUnsigned_0_casgqvlte(Walk_0_bufycwoyy1* w_3, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* x_3, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* o_3){
  switch ((*x_3).d_00.dtype_0){
    case IL64(9):
    {
      {
        NF32* xs_6;
        {
          {
            xs_6 = (*(&(*x_3).d_00.f32_0)).first_0;
            returnLabelX60Qh_192: ;}}
        NF32* ys_6;
        {
          {
            ys_6 = (*(&(*x_3).d_00.f32_0)).first_0;
            returnLabelX60Qh_195: ;}}
        NF32* orow_6;
        {
          {
            orow_6 = (*(&(*x_3).d_00.f32_0)).first_0;
            returnLabelX60Qh_198: ;}}
        NI64 xlen_6;
        {
          {
            xlen_6 = (*(&(*x_3).d_00.f32_0)).count_0;
            returnLabelX60Qh_201: ;}}
        NI64 ylen_6;
        {
          {
            ylen_6 = (*(&(*x_3).d_00.f32_0)).count_0;
            returnLabelX60Qh_204: ;}}
        NI64 olen_6;
        {
          {
            olen_6 = (*(&(*x_3).d_00.f32_0)).count_0;
            returnLabelX60Qh_207: ;}}
        switch ((*o_3).d_00.dtype_0){
          case IL64(5):
          {
            {
              NU8* outs_22;
              {
                {
                  outs_22 = (*(&(*o_3).d_00.u8_0)).first_0;
                  returnLabelX60Qh_210: ;}}
              NI64 outlen_22;
              {
                {
                  outlen_22 = (*(&(*o_3).d_00.u8_0)).count_0;
                  returnLabelX60Qh_213: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_0 = checkWalk_0_bufycwoyy1((&(*w_3)), xlen_6, ylen_6, outlen_22);
              if  (X60QcanRaise_0) {
                return X60QcanRaise_0;}
              ;
              if  ((!((*w_3).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_3;}
              ;
              XC2QXB4Qcz_4: ;
              if  ((!((*w_3).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_3;}
              ;
              XC2QXB4Qct_1: ;
              {
                {
                  NI64 k_56 = IL64(0);
                  NB8 X60Qx_122 = nextRun_0_bufycwoyy1(w_3);
                  if  (X60Qx_122) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_56 = (*w_3).i_0;
                        NI64 j_56 = (*w_3).j_0;
                        NI64 si_56 = IL64(1);
                        NI64 sj_56 = IL64(1);
                        NI64 last_56 = ((NI64)(k_56 + (*w_3).n_0));
                        if  (k_56 < last_56) {
                          while  (NIM_TRUE) {
                            {
                              NF64 X60Qx_123 = clamped_0_kerwu16of(((NF64)xs_6[i_56]), 0.0, 255.0);
                              NU8 X60Qx_124 = wholeUint8_0_wraio4z7v1(X60Qx_123);
                              outs_22[k_56] = X60Qx_124;
                              i_56 = ((NI64)(i_56 + si_56));
                              j_56 = ((NI64)(j_56 + sj_56));
                              k_56 = ((NI64)(k_56 + IL64(1)));}
                            if (!(k_56 < last_56)) break;}}
                        ;
                        XC2QXB4Qlx_8: ;}
                      X60Qx_122 = nextRun_0_bufycwoyy1(w_3);
                      if (!(X60Qx_122)) break;}}
                  ;
                  XC2QXB4Qlx_6: ;}}
              goto XC2QXB4Qce_2;
              XC2QXB4Qcl_3: ;
              {
                if  ((!((*w_3).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_12;}
                ;
                XC2QXB4Qcz_13: ;
                if  ((!((*w_3).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_12;}
                ;
                XC2QXB4Qct_10: ;
                {
                  {
                    NI64 k_57 = IL64(0);
                    NB8 X60Qx_125 = nextRun_0_bufycwoyy1(w_3);
                    if  (X60Qx_125) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_57 = (*w_3).i_0;
                          NI64 j_57 = (*w_3).j_0;
                          NI64 si_57 = IL64(1);
                          NI64 sj_57 = IL64(0);
                          NI64 last_57 = ((NI64)(k_57 + (*w_3).n_0));
                          if  (k_57 < last_57) {
                            while  (NIM_TRUE) {
                              {
                                NF64 X60Qx_126 = clamped_0_kerwu16of(((NF64)xs_6[i_57]), 0.0, 255.0);
                                NU8 X60Qx_127 = wholeUint8_0_wraio4z7v1(X60Qx_126);
                                outs_22[k_57] = X60Qx_127;
                                i_57 = ((NI64)(i_57 + si_57));
                                j_57 = ((NI64)(j_57 + sj_57));
                                k_57 = ((NI64)(k_57 + IL64(1)));}
                              if (!(k_57 < last_57)) break;}}
                          ;
                          XC2QXB4Qlx_17: ;}
                        X60Qx_125 = nextRun_0_bufycwoyy1(w_3);
                        if (!(X60Qx_125)) break;}}
                    ;
                    XC2QXB4Qlx_15: ;}}
                goto XC2QXB4Qce_11;
                XC2QXB4Qcl_12: ;
                {
                  if  ((!((*w_3).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_21;}
                  ;
                  XC2QXB4Qcz_22: ;
                  if  ((!((*w_3).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_21;}
                  ;
                  XC2QXB4Qct_19: ;
                  {
                    {
                      NI64 k_58 = IL64(0);
                      NB8 X60Qx_128 = nextRun_0_bufycwoyy1(w_3);
                      if  (X60Qx_128) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_58 = (*w_3).i_0;
                            NI64 j_58 = (*w_3).j_0;
                            NI64 si_58 = IL64(0);
                            NI64 sj_58 = IL64(1);
                            NI64 last_58 = ((NI64)(k_58 + (*w_3).n_0));
                            if  (k_58 < last_58) {
                              while  (NIM_TRUE) {
                                {
                                  NF64 X60Qx_129 = clamped_0_kerwu16of(((NF64)xs_6[i_58]), 0.0, 255.0);
                                  NU8 X60Qx_130 = wholeUint8_0_wraio4z7v1(X60Qx_129);
                                  outs_22[k_58] = X60Qx_130;
                                  i_58 = ((NI64)(i_58 + si_58));
                                  j_58 = ((NI64)(j_58 + sj_58));
                                  k_58 = ((NI64)(k_58 + IL64(1)));}
                                if (!(k_58 < last_58)) break;}}
                            ;
                            XC2QXB4Qlx_26: ;}
                          X60Qx_128 = nextRun_0_bufycwoyy1(w_3);
                          if (!(X60Qx_128)) break;}}
                      ;
                      XC2QXB4Qlx_24: ;}}
                  goto XC2QXB4Qce_20;
                  XC2QXB4Qcl_21: ;
                  {
                    {
                      NI64 k_59 = IL64(0);
                      NB8 X60Qx_131 = nextRun_0_bufycwoyy1(w_3);
                      if  (X60Qx_131) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_59 = (*w_3).i_0;
                            NI64 j_59 = (*w_3).j_0;
                            NI64 si_59 = (*w_3).si_0;
                            NI64 sj_59 = (*w_3).sj_0;
                            NI64 last_59 = ((NI64)(k_59 + (*w_3).n_0));
                            if  (k_59 < last_59) {
                              while  (NIM_TRUE) {
                                {
                                  NF64 X60Qx_132 = clamped_0_kerwu16of(((NF64)xs_6[i_59]), 0.0, 255.0);
                                  NU8 X60Qx_133 = wholeUint8_0_wraio4z7v1(X60Qx_132);
                                  outs_22[k_59] = X60Qx_133;
                                  i_59 = ((NI64)(i_59 + si_59));
                                  j_59 = ((NI64)(j_59 + sj_59));
                                  k_59 = ((NI64)(k_59 + IL64(1)));}
                                if (!(k_59 < last_59)) break;}}
                            ;
                            XC2QXB4Qlx_31: ;}
                          X60Qx_131 = nextRun_0_bufycwoyy1(w_3);
                          if (!(X60Qx_131)) break;}}
                      ;
                      XC2QXB4Qlx_29: ;}}
                  XC2QXB4Qce_20: ;}
                XC2QXB4Qce_11: ;}
              XC2QXB4Qce_2: ;}}
          break;
          case IL64(6):
          {
            {
              NU16* outs_23;
              {
                {
                  outs_23 = (*(&(*o_3).d_00.u16_0)).first_0;
                  returnLabelX60Qh_216: ;}}
              NI64 outlen_23;
              {
                {
                  outlen_23 = (*(&(*o_3).d_00.u16_0)).count_0;
                  returnLabelX60Qh_219: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_1 = checkWalk_0_bufycwoyy1((&(*w_3)), xlen_6, ylen_6, outlen_23);
              if  (X60QcanRaise_1) {
                return X60QcanRaise_1;}
              ;
              if  ((!((*w_3).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_35;}
              ;
              XC2QXB4Qcz_36: ;
              if  ((!((*w_3).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_35;}
              ;
              XC2QXB4Qct_33: ;
              {
                {
                  NI64 k_60 = IL64(0);
                  NB8 X60Qx_134 = nextRun_0_bufycwoyy1(w_3);
                  if  (X60Qx_134) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_60 = (*w_3).i_0;
                        NI64 j_60 = (*w_3).j_0;
                        NI64 si_60 = IL64(1);
                        NI64 sj_60 = IL64(1);
                        NI64 last_60 = ((NI64)(k_60 + (*w_3).n_0));
                        if  (k_60 < last_60) {
                          while  (NIM_TRUE) {
                            {
                              NF64 X60Qx_135 = clamped_0_kerwu16of(((NF64)xs_6[i_60]), 0.0, 65535.0);
                              NU16 X60Qx_136 = wholeUint16_0_wraio4z7v1(X60Qx_135);
                              outs_23[k_60] = X60Qx_136;
                              i_60 = ((NI64)(i_60 + si_60));
                              j_60 = ((NI64)(j_60 + sj_60));
                              k_60 = ((NI64)(k_60 + IL64(1)));}
                            if (!(k_60 < last_60)) break;}}
                        ;
                        XC2QXB4Qlx_40: ;}
                      X60Qx_134 = nextRun_0_bufycwoyy1(w_3);
                      if (!(X60Qx_134)) break;}}
                  ;
                  XC2QXB4Qlx_38: ;}}
              goto XC2QXB4Qce_34;
              XC2QXB4Qcl_35: ;
              {
                if  ((!((*w_3).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_44;}
                ;
                XC2QXB4Qcz_45: ;
                if  ((!((*w_3).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_44;}
                ;
                XC2QXB4Qct_42: ;
                {
                  {
                    NI64 k_61 = IL64(0);
                    NB8 X60Qx_137 = nextRun_0_bufycwoyy1(w_3);
                    if  (X60Qx_137) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_61 = (*w_3).i_0;
                          NI64 j_61 = (*w_3).j_0;
                          NI64 si_61 = IL64(1);
                          NI64 sj_61 = IL64(0);
                          NI64 last_61 = ((NI64)(k_61 + (*w_3).n_0));
                          if  (k_61 < last_61) {
                            while  (NIM_TRUE) {
                              {
                                NF64 X60Qx_138 = clamped_0_kerwu16of(((NF64)xs_6[i_61]), 0.0, 65535.0);
                                NU16 X60Qx_139 = wholeUint16_0_wraio4z7v1(X60Qx_138);
                                outs_23[k_61] = X60Qx_139;
                                i_61 = ((NI64)(i_61 + si_61));
                                j_61 = ((NI64)(j_61 + sj_61));
                                k_61 = ((NI64)(k_61 + IL64(1)));}
                              if (!(k_61 < last_61)) break;}}
                          ;
                          XC2QXB4Qlx_49: ;}
                        X60Qx_137 = nextRun_0_bufycwoyy1(w_3);
                        if (!(X60Qx_137)) break;}}
                    ;
                    XC2QXB4Qlx_47: ;}}
                goto XC2QXB4Qce_43;
                XC2QXB4Qcl_44: ;
                {
                  if  ((!((*w_3).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_53;}
                  ;
                  XC2QXB4Qcz_54: ;
                  if  ((!((*w_3).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_53;}
                  ;
                  XC2QXB4Qct_51: ;
                  {
                    {
                      NI64 k_62 = IL64(0);
                      NB8 X60Qx_140 = nextRun_0_bufycwoyy1(w_3);
                      if  (X60Qx_140) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_62 = (*w_3).i_0;
                            NI64 j_62 = (*w_3).j_0;
                            NI64 si_62 = IL64(0);
                            NI64 sj_62 = IL64(1);
                            NI64 last_62 = ((NI64)(k_62 + (*w_3).n_0));
                            if  (k_62 < last_62) {
                              while  (NIM_TRUE) {
                                {
                                  NF64 X60Qx_141 = clamped_0_kerwu16of(((NF64)xs_6[i_62]), 0.0, 65535.0);
                                  NU16 X60Qx_142 = wholeUint16_0_wraio4z7v1(X60Qx_141);
                                  outs_23[k_62] = X60Qx_142;
                                  i_62 = ((NI64)(i_62 + si_62));
                                  j_62 = ((NI64)(j_62 + sj_62));
                                  k_62 = ((NI64)(k_62 + IL64(1)));}
                                if (!(k_62 < last_62)) break;}}
                            ;
                            XC2QXB4Qlx_58: ;}
                          X60Qx_140 = nextRun_0_bufycwoyy1(w_3);
                          if (!(X60Qx_140)) break;}}
                      ;
                      XC2QXB4Qlx_56: ;}}
                  goto XC2QXB4Qce_52;
                  XC2QXB4Qcl_53: ;
                  {
                    {
                      NI64 k_63 = IL64(0);
                      NB8 X60Qx_143 = nextRun_0_bufycwoyy1(w_3);
                      if  (X60Qx_143) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_63 = (*w_3).i_0;
                            NI64 j_63 = (*w_3).j_0;
                            NI64 si_63 = (*w_3).si_0;
                            NI64 sj_63 = (*w_3).sj_0;
                            NI64 last_63 = ((NI64)(k_63 + (*w_3).n_0));
                            if  (k_63 < last_63) {
                              while  (NIM_TRUE) {
                                {
                                  NF64 X60Qx_144 = clamped_0_kerwu16of(((NF64)xs_6[i_63]), 0.0, 65535.0);
                                  NU16 X60Qx_145 = wholeUint16_0_wraio4z7v1(X60Qx_144);
                                  outs_23[k_63] = X60Qx_145;
                                  i_63 = ((NI64)(i_63 + si_63));
                                  j_63 = ((NI64)(j_63 + sj_63));
                                  k_63 = ((NI64)(k_63 + IL64(1)));}
                                if (!(k_63 < last_63)) break;}}
                            ;
                            XC2QXB4Qlx_63: ;}
                          X60Qx_143 = nextRun_0_bufycwoyy1(w_3);
                          if (!(X60Qx_143)) break;}}
                      ;
                      XC2QXB4Qlx_61: ;}}
                  XC2QXB4Qce_52: ;}
                XC2QXB4Qce_43: ;}
              XC2QXB4Qce_34: ;}}
          break;
          case IL64(7):
          {
            {
              NU32* outs_24;
              {
                {
                  outs_24 = (*(&(*o_3).d_00.u32_0)).first_0;
                  returnLabelX60Qh_222: ;}}
              NI64 outlen_24;
              {
                {
                  outlen_24 = (*(&(*o_3).d_00.u32_0)).count_0;
                  returnLabelX60Qh_225: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_2 = checkWalk_0_bufycwoyy1((&(*w_3)), xlen_6, ylen_6, outlen_24);
              if  (X60QcanRaise_2) {
                return X60QcanRaise_2;}
              ;
              if  ((!((*w_3).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_67;}
              ;
              XC2QXB4Qcz_68: ;
              if  ((!((*w_3).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_67;}
              ;
              XC2QXB4Qct_65: ;
              {
                {
                  NI64 k_64 = IL64(0);
                  NB8 X60Qx_146 = nextRun_0_bufycwoyy1(w_3);
                  if  (X60Qx_146) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_64 = (*w_3).i_0;
                        NI64 j_64 = (*w_3).j_0;
                        NI64 si_64 = IL64(1);
                        NI64 sj_64 = IL64(1);
                        NI64 last_64 = ((NI64)(k_64 + (*w_3).n_0));
                        if  (k_64 < last_64) {
                          while  (NIM_TRUE) {
                            {
                              NF64 X60Qx_147 = clamped_0_kerwu16of(((NF64)xs_6[i_64]), 0.0, 4294967295.0);
                              NU32 X60Qx_148 = wholeUint32_0_wraio4z7v1(X60Qx_147);
                              outs_24[k_64] = X60Qx_148;
                              i_64 = ((NI64)(i_64 + si_64));
                              j_64 = ((NI64)(j_64 + sj_64));
                              k_64 = ((NI64)(k_64 + IL64(1)));}
                            if (!(k_64 < last_64)) break;}}
                        ;
                        XC2QXB4Qlx_72: ;}
                      X60Qx_146 = nextRun_0_bufycwoyy1(w_3);
                      if (!(X60Qx_146)) break;}}
                  ;
                  XC2QXB4Qlx_70: ;}}
              goto XC2QXB4Qce_66;
              XC2QXB4Qcl_67: ;
              {
                if  ((!((*w_3).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_76;}
                ;
                XC2QXB4Qcz_77: ;
                if  ((!((*w_3).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_76;}
                ;
                XC2QXB4Qct_74: ;
                {
                  {
                    NI64 k_65 = IL64(0);
                    NB8 X60Qx_149 = nextRun_0_bufycwoyy1(w_3);
                    if  (X60Qx_149) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_65 = (*w_3).i_0;
                          NI64 j_65 = (*w_3).j_0;
                          NI64 si_65 = IL64(1);
                          NI64 sj_65 = IL64(0);
                          NI64 last_65 = ((NI64)(k_65 + (*w_3).n_0));
                          if  (k_65 < last_65) {
                            while  (NIM_TRUE) {
                              {
                                NF64 X60Qx_150 = clamped_0_kerwu16of(((NF64)xs_6[i_65]), 0.0, 4294967295.0);
                                NU32 X60Qx_151 = wholeUint32_0_wraio4z7v1(X60Qx_150);
                                outs_24[k_65] = X60Qx_151;
                                i_65 = ((NI64)(i_65 + si_65));
                                j_65 = ((NI64)(j_65 + sj_65));
                                k_65 = ((NI64)(k_65 + IL64(1)));}
                              if (!(k_65 < last_65)) break;}}
                          ;
                          XC2QXB4Qlx_81: ;}
                        X60Qx_149 = nextRun_0_bufycwoyy1(w_3);
                        if (!(X60Qx_149)) break;}}
                    ;
                    XC2QXB4Qlx_79: ;}}
                goto XC2QXB4Qce_75;
                XC2QXB4Qcl_76: ;
                {
                  if  ((!((*w_3).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_85;}
                  ;
                  XC2QXB4Qcz_86: ;
                  if  ((!((*w_3).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_85;}
                  ;
                  XC2QXB4Qct_83: ;
                  {
                    {
                      NI64 k_66 = IL64(0);
                      NB8 X60Qx_152 = nextRun_0_bufycwoyy1(w_3);
                      if  (X60Qx_152) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_66 = (*w_3).i_0;
                            NI64 j_66 = (*w_3).j_0;
                            NI64 si_66 = IL64(0);
                            NI64 sj_66 = IL64(1);
                            NI64 last_66 = ((NI64)(k_66 + (*w_3).n_0));
                            if  (k_66 < last_66) {
                              while  (NIM_TRUE) {
                                {
                                  NF64 X60Qx_153 = clamped_0_kerwu16of(((NF64)xs_6[i_66]), 0.0, 4294967295.0);
                                  NU32 X60Qx_154 = wholeUint32_0_wraio4z7v1(X60Qx_153);
                                  outs_24[k_66] = X60Qx_154;
                                  i_66 = ((NI64)(i_66 + si_66));
                                  j_66 = ((NI64)(j_66 + sj_66));
                                  k_66 = ((NI64)(k_66 + IL64(1)));}
                                if (!(k_66 < last_66)) break;}}
                            ;
                            XC2QXB4Qlx_90: ;}
                          X60Qx_152 = nextRun_0_bufycwoyy1(w_3);
                          if (!(X60Qx_152)) break;}}
                      ;
                      XC2QXB4Qlx_88: ;}}
                  goto XC2QXB4Qce_84;
                  XC2QXB4Qcl_85: ;
                  {
                    {
                      NI64 k_67 = IL64(0);
                      NB8 X60Qx_155 = nextRun_0_bufycwoyy1(w_3);
                      if  (X60Qx_155) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_67 = (*w_3).i_0;
                            NI64 j_67 = (*w_3).j_0;
                            NI64 si_67 = (*w_3).si_0;
                            NI64 sj_67 = (*w_3).sj_0;
                            NI64 last_67 = ((NI64)(k_67 + (*w_3).n_0));
                            if  (k_67 < last_67) {
                              while  (NIM_TRUE) {
                                {
                                  NF64 X60Qx_156 = clamped_0_kerwu16of(((NF64)xs_6[i_67]), 0.0, 4294967295.0);
                                  NU32 X60Qx_157 = wholeUint32_0_wraio4z7v1(X60Qx_156);
                                  outs_24[k_67] = X60Qx_157;
                                  i_67 = ((NI64)(i_67 + si_67));
                                  j_67 = ((NI64)(j_67 + sj_67));
                                  k_67 = ((NI64)(k_67 + IL64(1)));}
                                if (!(k_67 < last_67)) break;}}
                            ;
                            XC2QXB4Qlx_95: ;}
                          X60Qx_155 = nextRun_0_bufycwoyy1(w_3);
                          if (!(X60Qx_155)) break;}}
                      ;
                      XC2QXB4Qlx_93: ;}}
                  XC2QXB4Qce_84: ;}
                XC2QXB4Qce_75: ;}
              XC2QXB4Qce_66: ;}}
          break;
          case IL64(8):
          {
            {
              NU64* outs_25;
              {
                {
                  outs_25 = (*(&(*o_3).d_00.u64_0)).first_0;
                  returnLabelX60Qh_228: ;}}
              NI64 outlen_25;
              {
                {
                  outlen_25 = (*(&(*o_3).d_00.u64_0)).count_0;
                  returnLabelX60Qh_231: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_3 = checkWalk_0_bufycwoyy1((&(*w_3)), xlen_6, ylen_6, outlen_25);
              if  (X60QcanRaise_3) {
                return X60QcanRaise_3;}
              ;
              if  ((!((*w_3).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_99;}
              ;
              XC2QXB4Qcz_100: ;
              if  ((!((*w_3).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_99;}
              ;
              XC2QXB4Qct_97: ;
              {
                {
                  NI64 k_68 = IL64(0);
                  NB8 X60Qx_158 = nextRun_0_bufycwoyy1(w_3);
                  if  (X60Qx_158) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_68 = (*w_3).i_0;
                        NI64 j_68 = (*w_3).j_0;
                        NI64 si_68 = IL64(1);
                        NI64 sj_68 = IL64(1);
                        NI64 last_68 = ((NI64)(k_68 + (*w_3).n_0));
                        if  (k_68 < last_68) {
                          while  (NIM_TRUE) {
                            {
                              NU64 X60Qx_159 = floatToUnsigned_0_kerwu16of(((NF64)xs_6[i_68]), IL64(64));
                              outs_25[k_68] = X60Qx_159;
                              i_68 = ((NI64)(i_68 + si_68));
                              j_68 = ((NI64)(j_68 + sj_68));
                              k_68 = ((NI64)(k_68 + IL64(1)));}
                            if (!(k_68 < last_68)) break;}}
                        ;
                        XC2QXB4Qlx_104: ;}
                      X60Qx_158 = nextRun_0_bufycwoyy1(w_3);
                      if (!(X60Qx_158)) break;}}
                  ;
                  XC2QXB4Qlx_102: ;}}
              goto XC2QXB4Qce_98;
              XC2QXB4Qcl_99: ;
              {
                if  ((!((*w_3).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_108;}
                ;
                XC2QXB4Qcz_109: ;
                if  ((!((*w_3).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_108;}
                ;
                XC2QXB4Qct_106: ;
                {
                  {
                    NI64 k_69 = IL64(0);
                    NB8 X60Qx_160 = nextRun_0_bufycwoyy1(w_3);
                    if  (X60Qx_160) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_69 = (*w_3).i_0;
                          NI64 j_69 = (*w_3).j_0;
                          NI64 si_69 = IL64(1);
                          NI64 sj_69 = IL64(0);
                          NI64 last_69 = ((NI64)(k_69 + (*w_3).n_0));
                          if  (k_69 < last_69) {
                            while  (NIM_TRUE) {
                              {
                                NU64 X60Qx_161 = floatToUnsigned_0_kerwu16of(((NF64)xs_6[i_69]), IL64(64));
                                outs_25[k_69] = X60Qx_161;
                                i_69 = ((NI64)(i_69 + si_69));
                                j_69 = ((NI64)(j_69 + sj_69));
                                k_69 = ((NI64)(k_69 + IL64(1)));}
                              if (!(k_69 < last_69)) break;}}
                          ;
                          XC2QXB4Qlx_113: ;}
                        X60Qx_160 = nextRun_0_bufycwoyy1(w_3);
                        if (!(X60Qx_160)) break;}}
                    ;
                    XC2QXB4Qlx_111: ;}}
                goto XC2QXB4Qce_107;
                XC2QXB4Qcl_108: ;
                {
                  if  ((!((*w_3).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_117;}
                  ;
                  XC2QXB4Qcz_118: ;
                  if  ((!((*w_3).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_117;}
                  ;
                  XC2QXB4Qct_115: ;
                  {
                    {
                      NI64 k_70 = IL64(0);
                      NB8 X60Qx_162 = nextRun_0_bufycwoyy1(w_3);
                      if  (X60Qx_162) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_70 = (*w_3).i_0;
                            NI64 j_70 = (*w_3).j_0;
                            NI64 si_70 = IL64(0);
                            NI64 sj_70 = IL64(1);
                            NI64 last_70 = ((NI64)(k_70 + (*w_3).n_0));
                            if  (k_70 < last_70) {
                              while  (NIM_TRUE) {
                                {
                                  NU64 X60Qx_163 = floatToUnsigned_0_kerwu16of(((NF64)xs_6[i_70]), IL64(64));
                                  outs_25[k_70] = X60Qx_163;
                                  i_70 = ((NI64)(i_70 + si_70));
                                  j_70 = ((NI64)(j_70 + sj_70));
                                  k_70 = ((NI64)(k_70 + IL64(1)));}
                                if (!(k_70 < last_70)) break;}}
                            ;
                            XC2QXB4Qlx_122: ;}
                          X60Qx_162 = nextRun_0_bufycwoyy1(w_3);
                          if (!(X60Qx_162)) break;}}
                      ;
                      XC2QXB4Qlx_120: ;}}
                  goto XC2QXB4Qce_116;
                  XC2QXB4Qcl_117: ;
                  {
                    {
                      NI64 k_71 = IL64(0);
                      NB8 X60Qx_164 = nextRun_0_bufycwoyy1(w_3);
                      if  (X60Qx_164) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_71 = (*w_3).i_0;
                            NI64 j_71 = (*w_3).j_0;
                            NI64 si_71 = (*w_3).si_0;
                            NI64 sj_71 = (*w_3).sj_0;
                            NI64 last_71 = ((NI64)(k_71 + (*w_3).n_0));
                            if  (k_71 < last_71) {
                              while  (NIM_TRUE) {
                                {
                                  NU64 X60Qx_165 = floatToUnsigned_0_kerwu16of(((NF64)xs_6[i_71]), IL64(64));
                                  outs_25[k_71] = X60Qx_165;
                                  i_71 = ((NI64)(i_71 + si_71));
                                  j_71 = ((NI64)(j_71 + sj_71));
                                  k_71 = ((NI64)(k_71 + IL64(1)));}
                                if (!(k_71 < last_71)) break;}}
                            ;
                            XC2QXB4Qlx_127: ;}
                          X60Qx_164 = nextRun_0_bufycwoyy1(w_3);
                          if (!(X60Qx_164)) break;}}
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
        NF64* xs_7;
        {
          {
            xs_7 = (*(&(*x_3).d_00.f64_0)).first_0;
            returnLabelX60Qh_234: ;}}
        NF64* ys_7;
        {
          {
            ys_7 = (*(&(*x_3).d_00.f64_0)).first_0;
            returnLabelX60Qh_237: ;}}
        NF64* orow_7;
        {
          {
            orow_7 = (*(&(*x_3).d_00.f64_0)).first_0;
            returnLabelX60Qh_240: ;}}
        NI64 xlen_7;
        {
          {
            xlen_7 = (*(&(*x_3).d_00.f64_0)).count_0;
            returnLabelX60Qh_243: ;}}
        NI64 ylen_7;
        {
          {
            ylen_7 = (*(&(*x_3).d_00.f64_0)).count_0;
            returnLabelX60Qh_246: ;}}
        NI64 olen_7;
        {
          {
            olen_7 = (*(&(*x_3).d_00.f64_0)).count_0;
            returnLabelX60Qh_249: ;}}
        switch ((*o_3).d_00.dtype_0){
          case IL64(5):
          {
            {
              NU8* outs_26;
              {
                {
                  outs_26 = (*(&(*o_3).d_00.u8_0)).first_0;
                  returnLabelX60Qh_252: ;}}
              NI64 outlen_26;
              {
                {
                  outlen_26 = (*(&(*o_3).d_00.u8_0)).count_0;
                  returnLabelX60Qh_255: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_4 = checkWalk_0_bufycwoyy1((&(*w_3)), xlen_7, ylen_7, outlen_26);
              if  (X60QcanRaise_4) {
                return X60QcanRaise_4;}
              ;
              if  ((!((*w_3).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_131;}
              ;
              XC2QXB4Qcz_132: ;
              if  ((!((*w_3).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_131;}
              ;
              XC2QXB4Qct_129: ;
              {
                {
                  NI64 k_72 = IL64(0);
                  NB8 X60Qx_166 = nextRun_0_bufycwoyy1(w_3);
                  if  (X60Qx_166) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_72 = (*w_3).i_0;
                        NI64 j_72 = (*w_3).j_0;
                        NI64 si_72 = IL64(1);
                        NI64 sj_72 = IL64(1);
                        NI64 last_72 = ((NI64)(k_72 + (*w_3).n_0));
                        if  (k_72 < last_72) {
                          while  (NIM_TRUE) {
                            {
                              NF64 X60Qx_167 = clamped_0_kerwu16of(xs_7[i_72], 0.0, 255.0);
                              NU8 X60Qx_168 = wholeUint8_0_wraio4z7v1(X60Qx_167);
                              outs_26[k_72] = X60Qx_168;
                              i_72 = ((NI64)(i_72 + si_72));
                              j_72 = ((NI64)(j_72 + sj_72));
                              k_72 = ((NI64)(k_72 + IL64(1)));}
                            if (!(k_72 < last_72)) break;}}
                        ;
                        XC2QXB4Qlx_136: ;}
                      X60Qx_166 = nextRun_0_bufycwoyy1(w_3);
                      if (!(X60Qx_166)) break;}}
                  ;
                  XC2QXB4Qlx_134: ;}}
              goto XC2QXB4Qce_130;
              XC2QXB4Qcl_131: ;
              {
                if  ((!((*w_3).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_140;}
                ;
                XC2QXB4Qcz_141: ;
                if  ((!((*w_3).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_140;}
                ;
                XC2QXB4Qct_138: ;
                {
                  {
                    NI64 k_73 = IL64(0);
                    NB8 X60Qx_169 = nextRun_0_bufycwoyy1(w_3);
                    if  (X60Qx_169) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_73 = (*w_3).i_0;
                          NI64 j_73 = (*w_3).j_0;
                          NI64 si_73 = IL64(1);
                          NI64 sj_73 = IL64(0);
                          NI64 last_73 = ((NI64)(k_73 + (*w_3).n_0));
                          if  (k_73 < last_73) {
                            while  (NIM_TRUE) {
                              {
                                NF64 X60Qx_170 = clamped_0_kerwu16of(xs_7[i_73], 0.0, 255.0);
                                NU8 X60Qx_171 = wholeUint8_0_wraio4z7v1(X60Qx_170);
                                outs_26[k_73] = X60Qx_171;
                                i_73 = ((NI64)(i_73 + si_73));
                                j_73 = ((NI64)(j_73 + sj_73));
                                k_73 = ((NI64)(k_73 + IL64(1)));}
                              if (!(k_73 < last_73)) break;}}
                          ;
                          XC2QXB4Qlx_145: ;}
                        X60Qx_169 = nextRun_0_bufycwoyy1(w_3);
                        if (!(X60Qx_169)) break;}}
                    ;
                    XC2QXB4Qlx_143: ;}}
                goto XC2QXB4Qce_139;
                XC2QXB4Qcl_140: ;
                {
                  if  ((!((*w_3).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_149;}
                  ;
                  XC2QXB4Qcz_150: ;
                  if  ((!((*w_3).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_149;}
                  ;
                  XC2QXB4Qct_147: ;
                  {
                    {
                      NI64 k_74 = IL64(0);
                      NB8 X60Qx_172 = nextRun_0_bufycwoyy1(w_3);
                      if  (X60Qx_172) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_74 = (*w_3).i_0;
                            NI64 j_74 = (*w_3).j_0;
                            NI64 si_74 = IL64(0);
                            NI64 sj_74 = IL64(1);
                            NI64 last_74 = ((NI64)(k_74 + (*w_3).n_0));
                            if  (k_74 < last_74) {
                              while  (NIM_TRUE) {
                                {
                                  NF64 X60Qx_173 = clamped_0_kerwu16of(xs_7[i_74], 0.0, 255.0);
                                  NU8 X60Qx_174 = wholeUint8_0_wraio4z7v1(X60Qx_173);
                                  outs_26[k_74] = X60Qx_174;
                                  i_74 = ((NI64)(i_74 + si_74));
                                  j_74 = ((NI64)(j_74 + sj_74));
                                  k_74 = ((NI64)(k_74 + IL64(1)));}
                                if (!(k_74 < last_74)) break;}}
                            ;
                            XC2QXB4Qlx_154: ;}
                          X60Qx_172 = nextRun_0_bufycwoyy1(w_3);
                          if (!(X60Qx_172)) break;}}
                      ;
                      XC2QXB4Qlx_152: ;}}
                  goto XC2QXB4Qce_148;
                  XC2QXB4Qcl_149: ;
                  {
                    {
                      NI64 k_75 = IL64(0);
                      NB8 X60Qx_175 = nextRun_0_bufycwoyy1(w_3);
                      if  (X60Qx_175) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_75 = (*w_3).i_0;
                            NI64 j_75 = (*w_3).j_0;
                            NI64 si_75 = (*w_3).si_0;
                            NI64 sj_75 = (*w_3).sj_0;
                            NI64 last_75 = ((NI64)(k_75 + (*w_3).n_0));
                            if  (k_75 < last_75) {
                              while  (NIM_TRUE) {
                                {
                                  NF64 X60Qx_176 = clamped_0_kerwu16of(xs_7[i_75], 0.0, 255.0);
                                  NU8 X60Qx_177 = wholeUint8_0_wraio4z7v1(X60Qx_176);
                                  outs_26[k_75] = X60Qx_177;
                                  i_75 = ((NI64)(i_75 + si_75));
                                  j_75 = ((NI64)(j_75 + sj_75));
                                  k_75 = ((NI64)(k_75 + IL64(1)));}
                                if (!(k_75 < last_75)) break;}}
                            ;
                            XC2QXB4Qlx_159: ;}
                          X60Qx_175 = nextRun_0_bufycwoyy1(w_3);
                          if (!(X60Qx_175)) break;}}
                      ;
                      XC2QXB4Qlx_157: ;}}
                  XC2QXB4Qce_148: ;}
                XC2QXB4Qce_139: ;}
              XC2QXB4Qce_130: ;}}
          break;
          case IL64(6):
          {
            {
              NU16* outs_27;
              {
                {
                  outs_27 = (*(&(*o_3).d_00.u16_0)).first_0;
                  returnLabelX60Qh_258: ;}}
              NI64 outlen_27;
              {
                {
                  outlen_27 = (*(&(*o_3).d_00.u16_0)).count_0;
                  returnLabelX60Qh_261: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_5 = checkWalk_0_bufycwoyy1((&(*w_3)), xlen_7, ylen_7, outlen_27);
              if  (X60QcanRaise_5) {
                return X60QcanRaise_5;}
              ;
              if  ((!((*w_3).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_163;}
              ;
              XC2QXB4Qcz_164: ;
              if  ((!((*w_3).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_163;}
              ;
              XC2QXB4Qct_161: ;
              {
                {
                  NI64 k_76 = IL64(0);
                  NB8 X60Qx_178 = nextRun_0_bufycwoyy1(w_3);
                  if  (X60Qx_178) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_76 = (*w_3).i_0;
                        NI64 j_76 = (*w_3).j_0;
                        NI64 si_76 = IL64(1);
                        NI64 sj_76 = IL64(1);
                        NI64 last_76 = ((NI64)(k_76 + (*w_3).n_0));
                        if  (k_76 < last_76) {
                          while  (NIM_TRUE) {
                            {
                              NF64 X60Qx_179 = clamped_0_kerwu16of(xs_7[i_76], 0.0, 65535.0);
                              NU16 X60Qx_180 = wholeUint16_0_wraio4z7v1(X60Qx_179);
                              outs_27[k_76] = X60Qx_180;
                              i_76 = ((NI64)(i_76 + si_76));
                              j_76 = ((NI64)(j_76 + sj_76));
                              k_76 = ((NI64)(k_76 + IL64(1)));}
                            if (!(k_76 < last_76)) break;}}
                        ;
                        XC2QXB4Qlx_168: ;}
                      X60Qx_178 = nextRun_0_bufycwoyy1(w_3);
                      if (!(X60Qx_178)) break;}}
                  ;
                  XC2QXB4Qlx_166: ;}}
              goto XC2QXB4Qce_162;
              XC2QXB4Qcl_163: ;
              {
                if  ((!((*w_3).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_172;}
                ;
                XC2QXB4Qcz_173: ;
                if  ((!((*w_3).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_172;}
                ;
                XC2QXB4Qct_170: ;
                {
                  {
                    NI64 k_77 = IL64(0);
                    NB8 X60Qx_181 = nextRun_0_bufycwoyy1(w_3);
                    if  (X60Qx_181) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_77 = (*w_3).i_0;
                          NI64 j_77 = (*w_3).j_0;
                          NI64 si_77 = IL64(1);
                          NI64 sj_77 = IL64(0);
                          NI64 last_77 = ((NI64)(k_77 + (*w_3).n_0));
                          if  (k_77 < last_77) {
                            while  (NIM_TRUE) {
                              {
                                NF64 X60Qx_182 = clamped_0_kerwu16of(xs_7[i_77], 0.0, 65535.0);
                                NU16 X60Qx_183 = wholeUint16_0_wraio4z7v1(X60Qx_182);
                                outs_27[k_77] = X60Qx_183;
                                i_77 = ((NI64)(i_77 + si_77));
                                j_77 = ((NI64)(j_77 + sj_77));
                                k_77 = ((NI64)(k_77 + IL64(1)));}
                              if (!(k_77 < last_77)) break;}}
                          ;
                          XC2QXB4Qlx_177: ;}
                        X60Qx_181 = nextRun_0_bufycwoyy1(w_3);
                        if (!(X60Qx_181)) break;}}
                    ;
                    XC2QXB4Qlx_175: ;}}
                goto XC2QXB4Qce_171;
                XC2QXB4Qcl_172: ;
                {
                  if  ((!((*w_3).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_181;}
                  ;
                  XC2QXB4Qcz_182: ;
                  if  ((!((*w_3).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_181;}
                  ;
                  XC2QXB4Qct_179: ;
                  {
                    {
                      NI64 k_78 = IL64(0);
                      NB8 X60Qx_184 = nextRun_0_bufycwoyy1(w_3);
                      if  (X60Qx_184) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_78 = (*w_3).i_0;
                            NI64 j_78 = (*w_3).j_0;
                            NI64 si_78 = IL64(0);
                            NI64 sj_78 = IL64(1);
                            NI64 last_78 = ((NI64)(k_78 + (*w_3).n_0));
                            if  (k_78 < last_78) {
                              while  (NIM_TRUE) {
                                {
                                  NF64 X60Qx_185 = clamped_0_kerwu16of(xs_7[i_78], 0.0, 65535.0);
                                  NU16 X60Qx_186 = wholeUint16_0_wraio4z7v1(X60Qx_185);
                                  outs_27[k_78] = X60Qx_186;
                                  i_78 = ((NI64)(i_78 + si_78));
                                  j_78 = ((NI64)(j_78 + sj_78));
                                  k_78 = ((NI64)(k_78 + IL64(1)));}
                                if (!(k_78 < last_78)) break;}}
                            ;
                            XC2QXB4Qlx_186: ;}
                          X60Qx_184 = nextRun_0_bufycwoyy1(w_3);
                          if (!(X60Qx_184)) break;}}
                      ;
                      XC2QXB4Qlx_184: ;}}
                  goto XC2QXB4Qce_180;
                  XC2QXB4Qcl_181: ;
                  {
                    {
                      NI64 k_79 = IL64(0);
                      NB8 X60Qx_187 = nextRun_0_bufycwoyy1(w_3);
                      if  (X60Qx_187) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_79 = (*w_3).i_0;
                            NI64 j_79 = (*w_3).j_0;
                            NI64 si_79 = (*w_3).si_0;
                            NI64 sj_79 = (*w_3).sj_0;
                            NI64 last_79 = ((NI64)(k_79 + (*w_3).n_0));
                            if  (k_79 < last_79) {
                              while  (NIM_TRUE) {
                                {
                                  NF64 X60Qx_188 = clamped_0_kerwu16of(xs_7[i_79], 0.0, 65535.0);
                                  NU16 X60Qx_189 = wholeUint16_0_wraio4z7v1(X60Qx_188);
                                  outs_27[k_79] = X60Qx_189;
                                  i_79 = ((NI64)(i_79 + si_79));
                                  j_79 = ((NI64)(j_79 + sj_79));
                                  k_79 = ((NI64)(k_79 + IL64(1)));}
                                if (!(k_79 < last_79)) break;}}
                            ;
                            XC2QXB4Qlx_191: ;}
                          X60Qx_187 = nextRun_0_bufycwoyy1(w_3);
                          if (!(X60Qx_187)) break;}}
                      ;
                      XC2QXB4Qlx_189: ;}}
                  XC2QXB4Qce_180: ;}
                XC2QXB4Qce_171: ;}
              XC2QXB4Qce_162: ;}}
          break;
          case IL64(7):
          {
            {
              NU32* outs_28;
              {
                {
                  outs_28 = (*(&(*o_3).d_00.u32_0)).first_0;
                  returnLabelX60Qh_264: ;}}
              NI64 outlen_28;
              {
                {
                  outlen_28 = (*(&(*o_3).d_00.u32_0)).count_0;
                  returnLabelX60Qh_267: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_6 = checkWalk_0_bufycwoyy1((&(*w_3)), xlen_7, ylen_7, outlen_28);
              if  (X60QcanRaise_6) {
                return X60QcanRaise_6;}
              ;
              if  ((!((*w_3).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_195;}
              ;
              XC2QXB4Qcz_196: ;
              if  ((!((*w_3).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_195;}
              ;
              XC2QXB4Qct_193: ;
              {
                {
                  NI64 k_80 = IL64(0);
                  NB8 X60Qx_190 = nextRun_0_bufycwoyy1(w_3);
                  if  (X60Qx_190) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_80 = (*w_3).i_0;
                        NI64 j_80 = (*w_3).j_0;
                        NI64 si_80 = IL64(1);
                        NI64 sj_80 = IL64(1);
                        NI64 last_80 = ((NI64)(k_80 + (*w_3).n_0));
                        if  (k_80 < last_80) {
                          while  (NIM_TRUE) {
                            {
                              NF64 X60Qx_191 = clamped_0_kerwu16of(xs_7[i_80], 0.0, 4294967295.0);
                              NU32 X60Qx_192 = wholeUint32_0_wraio4z7v1(X60Qx_191);
                              outs_28[k_80] = X60Qx_192;
                              i_80 = ((NI64)(i_80 + si_80));
                              j_80 = ((NI64)(j_80 + sj_80));
                              k_80 = ((NI64)(k_80 + IL64(1)));}
                            if (!(k_80 < last_80)) break;}}
                        ;
                        XC2QXB4Qlx_200: ;}
                      X60Qx_190 = nextRun_0_bufycwoyy1(w_3);
                      if (!(X60Qx_190)) break;}}
                  ;
                  XC2QXB4Qlx_198: ;}}
              goto XC2QXB4Qce_194;
              XC2QXB4Qcl_195: ;
              {
                if  ((!((*w_3).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_204;}
                ;
                XC2QXB4Qcz_205: ;
                if  ((!((*w_3).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_204;}
                ;
                XC2QXB4Qct_202: ;
                {
                  {
                    NI64 k_81 = IL64(0);
                    NB8 X60Qx_193 = nextRun_0_bufycwoyy1(w_3);
                    if  (X60Qx_193) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_81 = (*w_3).i_0;
                          NI64 j_81 = (*w_3).j_0;
                          NI64 si_81 = IL64(1);
                          NI64 sj_81 = IL64(0);
                          NI64 last_81 = ((NI64)(k_81 + (*w_3).n_0));
                          if  (k_81 < last_81) {
                            while  (NIM_TRUE) {
                              {
                                NF64 X60Qx_194 = clamped_0_kerwu16of(xs_7[i_81], 0.0, 4294967295.0);
                                NU32 X60Qx_195 = wholeUint32_0_wraio4z7v1(X60Qx_194);
                                outs_28[k_81] = X60Qx_195;
                                i_81 = ((NI64)(i_81 + si_81));
                                j_81 = ((NI64)(j_81 + sj_81));
                                k_81 = ((NI64)(k_81 + IL64(1)));}
                              if (!(k_81 < last_81)) break;}}
                          ;
                          XC2QXB4Qlx_209: ;}
                        X60Qx_193 = nextRun_0_bufycwoyy1(w_3);
                        if (!(X60Qx_193)) break;}}
                    ;
                    XC2QXB4Qlx_207: ;}}
                goto XC2QXB4Qce_203;
                XC2QXB4Qcl_204: ;
                {
                  if  ((!((*w_3).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_213;}
                  ;
                  XC2QXB4Qcz_214: ;
                  if  ((!((*w_3).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_213;}
                  ;
                  XC2QXB4Qct_211: ;
                  {
                    {
                      NI64 k_82 = IL64(0);
                      NB8 X60Qx_196 = nextRun_0_bufycwoyy1(w_3);
                      if  (X60Qx_196) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_82 = (*w_3).i_0;
                            NI64 j_82 = (*w_3).j_0;
                            NI64 si_82 = IL64(0);
                            NI64 sj_82 = IL64(1);
                            NI64 last_82 = ((NI64)(k_82 + (*w_3).n_0));
                            if  (k_82 < last_82) {
                              while  (NIM_TRUE) {
                                {
                                  NF64 X60Qx_197 = clamped_0_kerwu16of(xs_7[i_82], 0.0, 4294967295.0);
                                  NU32 X60Qx_198 = wholeUint32_0_wraio4z7v1(X60Qx_197);
                                  outs_28[k_82] = X60Qx_198;
                                  i_82 = ((NI64)(i_82 + si_82));
                                  j_82 = ((NI64)(j_82 + sj_82));
                                  k_82 = ((NI64)(k_82 + IL64(1)));}
                                if (!(k_82 < last_82)) break;}}
                            ;
                            XC2QXB4Qlx_218: ;}
                          X60Qx_196 = nextRun_0_bufycwoyy1(w_3);
                          if (!(X60Qx_196)) break;}}
                      ;
                      XC2QXB4Qlx_216: ;}}
                  goto XC2QXB4Qce_212;
                  XC2QXB4Qcl_213: ;
                  {
                    {
                      NI64 k_83 = IL64(0);
                      NB8 X60Qx_199 = nextRun_0_bufycwoyy1(w_3);
                      if  (X60Qx_199) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_83 = (*w_3).i_0;
                            NI64 j_83 = (*w_3).j_0;
                            NI64 si_83 = (*w_3).si_0;
                            NI64 sj_83 = (*w_3).sj_0;
                            NI64 last_83 = ((NI64)(k_83 + (*w_3).n_0));
                            if  (k_83 < last_83) {
                              while  (NIM_TRUE) {
                                {
                                  NF64 X60Qx_200 = clamped_0_kerwu16of(xs_7[i_83], 0.0, 4294967295.0);
                                  NU32 X60Qx_201 = wholeUint32_0_wraio4z7v1(X60Qx_200);
                                  outs_28[k_83] = X60Qx_201;
                                  i_83 = ((NI64)(i_83 + si_83));
                                  j_83 = ((NI64)(j_83 + sj_83));
                                  k_83 = ((NI64)(k_83 + IL64(1)));}
                                if (!(k_83 < last_83)) break;}}
                            ;
                            XC2QXB4Qlx_223: ;}
                          X60Qx_199 = nextRun_0_bufycwoyy1(w_3);
                          if (!(X60Qx_199)) break;}}
                      ;
                      XC2QXB4Qlx_221: ;}}
                  XC2QXB4Qce_212: ;}
                XC2QXB4Qce_203: ;}
              XC2QXB4Qce_194: ;}}
          break;
          case IL64(8):
          {
            {
              NU64* outs_29;
              {
                {
                  outs_29 = (*(&(*o_3).d_00.u64_0)).first_0;
                  returnLabelX60Qh_270: ;}}
              NI64 outlen_29;
              {
                {
                  outlen_29 = (*(&(*o_3).d_00.u64_0)).count_0;
                  returnLabelX60Qh_273: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_7 = checkWalk_0_bufycwoyy1((&(*w_3)), xlen_7, ylen_7, outlen_29);
              if  (X60QcanRaise_7) {
                return X60QcanRaise_7;}
              ;
              if  ((!((*w_3).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_227;}
              ;
              XC2QXB4Qcz_228: ;
              if  ((!((*w_3).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_227;}
              ;
              XC2QXB4Qct_225: ;
              {
                {
                  NI64 k_84 = IL64(0);
                  NB8 X60Qx_202 = nextRun_0_bufycwoyy1(w_3);
                  if  (X60Qx_202) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_84 = (*w_3).i_0;
                        NI64 j_84 = (*w_3).j_0;
                        NI64 si_84 = IL64(1);
                        NI64 sj_84 = IL64(1);
                        NI64 last_84 = ((NI64)(k_84 + (*w_3).n_0));
                        if  (k_84 < last_84) {
                          while  (NIM_TRUE) {
                            {
                              NU64 X60Qx_203 = floatToUnsigned_0_kerwu16of(xs_7[i_84], IL64(64));
                              outs_29[k_84] = X60Qx_203;
                              i_84 = ((NI64)(i_84 + si_84));
                              j_84 = ((NI64)(j_84 + sj_84));
                              k_84 = ((NI64)(k_84 + IL64(1)));}
                            if (!(k_84 < last_84)) break;}}
                        ;
                        XC2QXB4Qlx_232: ;}
                      X60Qx_202 = nextRun_0_bufycwoyy1(w_3);
                      if (!(X60Qx_202)) break;}}
                  ;
                  XC2QXB4Qlx_230: ;}}
              goto XC2QXB4Qce_226;
              XC2QXB4Qcl_227: ;
              {
                if  ((!((*w_3).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_236;}
                ;
                XC2QXB4Qcz_237: ;
                if  ((!((*w_3).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_236;}
                ;
                XC2QXB4Qct_234: ;
                {
                  {
                    NI64 k_85 = IL64(0);
                    NB8 X60Qx_204 = nextRun_0_bufycwoyy1(w_3);
                    if  (X60Qx_204) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_85 = (*w_3).i_0;
                          NI64 j_85 = (*w_3).j_0;
                          NI64 si_85 = IL64(1);
                          NI64 sj_85 = IL64(0);
                          NI64 last_85 = ((NI64)(k_85 + (*w_3).n_0));
                          if  (k_85 < last_85) {
                            while  (NIM_TRUE) {
                              {
                                NU64 X60Qx_205 = floatToUnsigned_0_kerwu16of(xs_7[i_85], IL64(64));
                                outs_29[k_85] = X60Qx_205;
                                i_85 = ((NI64)(i_85 + si_85));
                                j_85 = ((NI64)(j_85 + sj_85));
                                k_85 = ((NI64)(k_85 + IL64(1)));}
                              if (!(k_85 < last_85)) break;}}
                          ;
                          XC2QXB4Qlx_241: ;}
                        X60Qx_204 = nextRun_0_bufycwoyy1(w_3);
                        if (!(X60Qx_204)) break;}}
                    ;
                    XC2QXB4Qlx_239: ;}}
                goto XC2QXB4Qce_235;
                XC2QXB4Qcl_236: ;
                {
                  if  ((!((*w_3).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_245;}
                  ;
                  XC2QXB4Qcz_246: ;
                  if  ((!((*w_3).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_245;}
                  ;
                  XC2QXB4Qct_243: ;
                  {
                    {
                      NI64 k_86 = IL64(0);
                      NB8 X60Qx_206 = nextRun_0_bufycwoyy1(w_3);
                      if  (X60Qx_206) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_86 = (*w_3).i_0;
                            NI64 j_86 = (*w_3).j_0;
                            NI64 si_86 = IL64(0);
                            NI64 sj_86 = IL64(1);
                            NI64 last_86 = ((NI64)(k_86 + (*w_3).n_0));
                            if  (k_86 < last_86) {
                              while  (NIM_TRUE) {
                                {
                                  NU64 X60Qx_207 = floatToUnsigned_0_kerwu16of(xs_7[i_86], IL64(64));
                                  outs_29[k_86] = X60Qx_207;
                                  i_86 = ((NI64)(i_86 + si_86));
                                  j_86 = ((NI64)(j_86 + sj_86));
                                  k_86 = ((NI64)(k_86 + IL64(1)));}
                                if (!(k_86 < last_86)) break;}}
                            ;
                            XC2QXB4Qlx_250: ;}
                          X60Qx_206 = nextRun_0_bufycwoyy1(w_3);
                          if (!(X60Qx_206)) break;}}
                      ;
                      XC2QXB4Qlx_248: ;}}
                  goto XC2QXB4Qce_244;
                  XC2QXB4Qcl_245: ;
                  {
                    {
                      NI64 k_87 = IL64(0);
                      NB8 X60Qx_208 = nextRun_0_bufycwoyy1(w_3);
                      if  (X60Qx_208) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_87 = (*w_3).i_0;
                            NI64 j_87 = (*w_3).j_0;
                            NI64 si_87 = (*w_3).si_0;
                            NI64 sj_87 = (*w_3).sj_0;
                            NI64 last_87 = ((NI64)(k_87 + (*w_3).n_0));
                            if  (k_87 < last_87) {
                              while  (NIM_TRUE) {
                                {
                                  NU64 X60Qx_209 = floatToUnsigned_0_kerwu16of(xs_7[i_87], IL64(64));
                                  outs_29[k_87] = X60Qx_209;
                                  i_87 = ((NI64)(i_87 + si_87));
                                  j_87 = ((NI64)(j_87 + sj_87));
                                  k_87 = ((NI64)(k_87 + IL64(1)));}
                                if (!(k_87 < last_87)) break;}}
                            ;
                            XC2QXB4Qlx_255: ;}
                          X60Qx_208 = nextRun_0_bufycwoyy1(w_3);
                          if (!(X60Qx_208)) break;}}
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
ErrorCode_0_sysvq0asl boolTo_0_casgqvlte(Walk_0_bufycwoyy1* w_4, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* x_4, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* o_4){
  NB8* xs_8;
  {
    {
      xs_8 = (*(&(*x_4).d_00.b_0)).first_0;
      returnLabelX60Qh_276: ;}}
  NI64 n_0;
  {
    {
      n_0 = (*(&(*x_4).d_00.b_0)).count_0;
      returnLabelX60Qh_279: ;}}
  DKind_0_dtyez3dct1 X60Qx_210 = kind_0_dtyez3dct1((*o_4).d_00.dtype_0);
  switch (X60Qx_210){
    case IL64(1):
    {
      {
        switch ((*o_4).d_00.dtype_0){
          case IL64(1):
          {
            {
              NI8* outs_30;
              {
                {
                  outs_30 = (*(&(*o_4).d_00.i8_0)).first_0;
                  returnLabelX60Qh_282: ;}}
              NI64 outlen_30;
              {
                {
                  outlen_30 = (*(&(*o_4).d_00.i8_0)).count_0;
                  returnLabelX60Qh_285: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_0 = checkWalk_0_bufycwoyy1((&(*w_4)), n_0, n_0, outlen_30);
              if  (X60QcanRaise_0) {
                return X60QcanRaise_0;}
              ;
              if  ((!((*w_4).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_3;}
              ;
              XC2QXB4Qcz_4: ;
              if  ((!((*w_4).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_3;}
              ;
              XC2QXB4Qct_1: ;
              {
                {
                  NI64 k_88 = IL64(0);
                  NB8 X60Qx_211 = nextRun_0_bufycwoyy1(w_4);
                  if  (X60Qx_211) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_88 = (*w_4).i_0;
                        NI64 j_88 = (*w_4).j_0;
                        NI64 si_88 = IL64(1);
                        NI64 sj_88 = IL64(1);
                        NI64 last_88 = ((NI64)(k_88 + (*w_4).n_0));
                        if  (k_88 < last_88) {
                          while  (NIM_TRUE) {
                            {
                              NI64 X60Qx_212;
                              if  (xs_8[i_88]) {
                                {
                                  X60Qx_212 = ((NI64)IL64(1));}}
                              else {
                                {
                                  X60Qx_212 = ((NI64)IL64(0));}}
                              ;
                              NI8 X60Qx_213;
                              {
                                {
                                  X60Qx_213 = ((NI8)X60Qx_212);
                                  returnLabelX60Qh_288: ;}}
                              outs_30[k_88] = X60Qx_213;
                              i_88 = ((NI64)(i_88 + si_88));
                              j_88 = ((NI64)(j_88 + sj_88));
                              k_88 = ((NI64)(k_88 + IL64(1)));}
                            if (!(k_88 < last_88)) break;}}
                        ;
                        XC2QXB4Qlx_8: ;}
                      X60Qx_211 = nextRun_0_bufycwoyy1(w_4);
                      if (!(X60Qx_211)) break;}}
                  ;
                  XC2QXB4Qlx_6: ;}}
              goto XC2QXB4Qce_2;
              XC2QXB4Qcl_3: ;
              {
                if  ((!((*w_4).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_12;}
                ;
                XC2QXB4Qcz_13: ;
                if  ((!((*w_4).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_12;}
                ;
                XC2QXB4Qct_10: ;
                {
                  {
                    NI64 k_89 = IL64(0);
                    NB8 X60Qx_214 = nextRun_0_bufycwoyy1(w_4);
                    if  (X60Qx_214) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_89 = (*w_4).i_0;
                          NI64 j_89 = (*w_4).j_0;
                          NI64 si_89 = IL64(1);
                          NI64 sj_89 = IL64(0);
                          NI64 last_89 = ((NI64)(k_89 + (*w_4).n_0));
                          if  (k_89 < last_89) {
                            while  (NIM_TRUE) {
                              {
                                NI64 X60Qx_215;
                                if  (xs_8[i_89]) {
                                  {
                                    X60Qx_215 = ((NI64)IL64(1));}}
                                else {
                                  {
                                    X60Qx_215 = ((NI64)IL64(0));}}
                                ;
                                NI8 X60Qx_216;
                                {
                                  {
                                    X60Qx_216 = ((NI8)X60Qx_215);
                                    returnLabelX60Qh_291: ;}}
                                outs_30[k_89] = X60Qx_216;
                                i_89 = ((NI64)(i_89 + si_89));
                                j_89 = ((NI64)(j_89 + sj_89));
                                k_89 = ((NI64)(k_89 + IL64(1)));}
                              if (!(k_89 < last_89)) break;}}
                          ;
                          XC2QXB4Qlx_17: ;}
                        X60Qx_214 = nextRun_0_bufycwoyy1(w_4);
                        if (!(X60Qx_214)) break;}}
                    ;
                    XC2QXB4Qlx_15: ;}}
                goto XC2QXB4Qce_11;
                XC2QXB4Qcl_12: ;
                {
                  if  ((!((*w_4).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_21;}
                  ;
                  XC2QXB4Qcz_22: ;
                  if  ((!((*w_4).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_21;}
                  ;
                  XC2QXB4Qct_19: ;
                  {
                    {
                      NI64 k_90 = IL64(0);
                      NB8 X60Qx_217 = nextRun_0_bufycwoyy1(w_4);
                      if  (X60Qx_217) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_90 = (*w_4).i_0;
                            NI64 j_90 = (*w_4).j_0;
                            NI64 si_90 = IL64(0);
                            NI64 sj_90 = IL64(1);
                            NI64 last_90 = ((NI64)(k_90 + (*w_4).n_0));
                            if  (k_90 < last_90) {
                              while  (NIM_TRUE) {
                                {
                                  NI64 X60Qx_218;
                                  if  (xs_8[i_90]) {
                                    {
                                      X60Qx_218 = ((NI64)IL64(1));}}
                                  else {
                                    {
                                      X60Qx_218 = ((NI64)IL64(0));}}
                                  ;
                                  NI8 X60Qx_219;
                                  {
                                    {
                                      X60Qx_219 = ((NI8)X60Qx_218);
                                      returnLabelX60Qh_294: ;}}
                                  outs_30[k_90] = X60Qx_219;
                                  i_90 = ((NI64)(i_90 + si_90));
                                  j_90 = ((NI64)(j_90 + sj_90));
                                  k_90 = ((NI64)(k_90 + IL64(1)));}
                                if (!(k_90 < last_90)) break;}}
                            ;
                            XC2QXB4Qlx_26: ;}
                          X60Qx_217 = nextRun_0_bufycwoyy1(w_4);
                          if (!(X60Qx_217)) break;}}
                      ;
                      XC2QXB4Qlx_24: ;}}
                  goto XC2QXB4Qce_20;
                  XC2QXB4Qcl_21: ;
                  {
                    {
                      NI64 k_91 = IL64(0);
                      NB8 X60Qx_220 = nextRun_0_bufycwoyy1(w_4);
                      if  (X60Qx_220) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_91 = (*w_4).i_0;
                            NI64 j_91 = (*w_4).j_0;
                            NI64 si_91 = (*w_4).si_0;
                            NI64 sj_91 = (*w_4).sj_0;
                            NI64 last_91 = ((NI64)(k_91 + (*w_4).n_0));
                            if  (k_91 < last_91) {
                              while  (NIM_TRUE) {
                                {
                                  NI64 X60Qx_221;
                                  if  (xs_8[i_91]) {
                                    {
                                      X60Qx_221 = ((NI64)IL64(1));}}
                                  else {
                                    {
                                      X60Qx_221 = ((NI64)IL64(0));}}
                                  ;
                                  NI8 X60Qx_222;
                                  {
                                    {
                                      X60Qx_222 = ((NI8)X60Qx_221);
                                      returnLabelX60Qh_297: ;}}
                                  outs_30[k_91] = X60Qx_222;
                                  i_91 = ((NI64)(i_91 + si_91));
                                  j_91 = ((NI64)(j_91 + sj_91));
                                  k_91 = ((NI64)(k_91 + IL64(1)));}
                                if (!(k_91 < last_91)) break;}}
                            ;
                            XC2QXB4Qlx_31: ;}
                          X60Qx_220 = nextRun_0_bufycwoyy1(w_4);
                          if (!(X60Qx_220)) break;}}
                      ;
                      XC2QXB4Qlx_29: ;}}
                  XC2QXB4Qce_20: ;}
                XC2QXB4Qce_11: ;}
              XC2QXB4Qce_2: ;}}
          break;
          case IL64(2):
          {
            {
              NI16* outs_31;
              {
                {
                  outs_31 = (*(&(*o_4).d_00.i16_0)).first_0;
                  returnLabelX60Qh_300: ;}}
              NI64 outlen_31;
              {
                {
                  outlen_31 = (*(&(*o_4).d_00.i16_0)).count_0;
                  returnLabelX60Qh_303: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_1 = checkWalk_0_bufycwoyy1((&(*w_4)), n_0, n_0, outlen_31);
              if  (X60QcanRaise_1) {
                return X60QcanRaise_1;}
              ;
              if  ((!((*w_4).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_35;}
              ;
              XC2QXB4Qcz_36: ;
              if  ((!((*w_4).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_35;}
              ;
              XC2QXB4Qct_33: ;
              {
                {
                  NI64 k_92 = IL64(0);
                  NB8 X60Qx_223 = nextRun_0_bufycwoyy1(w_4);
                  if  (X60Qx_223) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_92 = (*w_4).i_0;
                        NI64 j_92 = (*w_4).j_0;
                        NI64 si_92 = IL64(1);
                        NI64 sj_92 = IL64(1);
                        NI64 last_92 = ((NI64)(k_92 + (*w_4).n_0));
                        if  (k_92 < last_92) {
                          while  (NIM_TRUE) {
                            {
                              NI64 X60Qx_224;
                              if  (xs_8[i_92]) {
                                {
                                  X60Qx_224 = ((NI64)IL64(1));}}
                              else {
                                {
                                  X60Qx_224 = ((NI64)IL64(0));}}
                              ;
                              NI16 X60Qx_225;
                              {
                                {
                                  X60Qx_225 = ((NI16)X60Qx_224);
                                  returnLabelX60Qh_306: ;}}
                              outs_31[k_92] = X60Qx_225;
                              i_92 = ((NI64)(i_92 + si_92));
                              j_92 = ((NI64)(j_92 + sj_92));
                              k_92 = ((NI64)(k_92 + IL64(1)));}
                            if (!(k_92 < last_92)) break;}}
                        ;
                        XC2QXB4Qlx_40: ;}
                      X60Qx_223 = nextRun_0_bufycwoyy1(w_4);
                      if (!(X60Qx_223)) break;}}
                  ;
                  XC2QXB4Qlx_38: ;}}
              goto XC2QXB4Qce_34;
              XC2QXB4Qcl_35: ;
              {
                if  ((!((*w_4).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_44;}
                ;
                XC2QXB4Qcz_45: ;
                if  ((!((*w_4).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_44;}
                ;
                XC2QXB4Qct_42: ;
                {
                  {
                    NI64 k_93 = IL64(0);
                    NB8 X60Qx_226 = nextRun_0_bufycwoyy1(w_4);
                    if  (X60Qx_226) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_93 = (*w_4).i_0;
                          NI64 j_93 = (*w_4).j_0;
                          NI64 si_93 = IL64(1);
                          NI64 sj_93 = IL64(0);
                          NI64 last_93 = ((NI64)(k_93 + (*w_4).n_0));
                          if  (k_93 < last_93) {
                            while  (NIM_TRUE) {
                              {
                                NI64 X60Qx_227;
                                if  (xs_8[i_93]) {
                                  {
                                    X60Qx_227 = ((NI64)IL64(1));}}
                                else {
                                  {
                                    X60Qx_227 = ((NI64)IL64(0));}}
                                ;
                                NI16 X60Qx_228;
                                {
                                  {
                                    X60Qx_228 = ((NI16)X60Qx_227);
                                    returnLabelX60Qh_309: ;}}
                                outs_31[k_93] = X60Qx_228;
                                i_93 = ((NI64)(i_93 + si_93));
                                j_93 = ((NI64)(j_93 + sj_93));
                                k_93 = ((NI64)(k_93 + IL64(1)));}
                              if (!(k_93 < last_93)) break;}}
                          ;
                          XC2QXB4Qlx_49: ;}
                        X60Qx_226 = nextRun_0_bufycwoyy1(w_4);
                        if (!(X60Qx_226)) break;}}
                    ;
                    XC2QXB4Qlx_47: ;}}
                goto XC2QXB4Qce_43;
                XC2QXB4Qcl_44: ;
                {
                  if  ((!((*w_4).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_53;}
                  ;
                  XC2QXB4Qcz_54: ;
                  if  ((!((*w_4).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_53;}
                  ;
                  XC2QXB4Qct_51: ;
                  {
                    {
                      NI64 k_94 = IL64(0);
                      NB8 X60Qx_229 = nextRun_0_bufycwoyy1(w_4);
                      if  (X60Qx_229) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_94 = (*w_4).i_0;
                            NI64 j_94 = (*w_4).j_0;
                            NI64 si_94 = IL64(0);
                            NI64 sj_94 = IL64(1);
                            NI64 last_94 = ((NI64)(k_94 + (*w_4).n_0));
                            if  (k_94 < last_94) {
                              while  (NIM_TRUE) {
                                {
                                  NI64 X60Qx_230;
                                  if  (xs_8[i_94]) {
                                    {
                                      X60Qx_230 = ((NI64)IL64(1));}}
                                  else {
                                    {
                                      X60Qx_230 = ((NI64)IL64(0));}}
                                  ;
                                  NI16 X60Qx_231;
                                  {
                                    {
                                      X60Qx_231 = ((NI16)X60Qx_230);
                                      returnLabelX60Qh_312: ;}}
                                  outs_31[k_94] = X60Qx_231;
                                  i_94 = ((NI64)(i_94 + si_94));
                                  j_94 = ((NI64)(j_94 + sj_94));
                                  k_94 = ((NI64)(k_94 + IL64(1)));}
                                if (!(k_94 < last_94)) break;}}
                            ;
                            XC2QXB4Qlx_58: ;}
                          X60Qx_229 = nextRun_0_bufycwoyy1(w_4);
                          if (!(X60Qx_229)) break;}}
                      ;
                      XC2QXB4Qlx_56: ;}}
                  goto XC2QXB4Qce_52;
                  XC2QXB4Qcl_53: ;
                  {
                    {
                      NI64 k_95 = IL64(0);
                      NB8 X60Qx_232 = nextRun_0_bufycwoyy1(w_4);
                      if  (X60Qx_232) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_95 = (*w_4).i_0;
                            NI64 j_95 = (*w_4).j_0;
                            NI64 si_95 = (*w_4).si_0;
                            NI64 sj_95 = (*w_4).sj_0;
                            NI64 last_95 = ((NI64)(k_95 + (*w_4).n_0));
                            if  (k_95 < last_95) {
                              while  (NIM_TRUE) {
                                {
                                  NI64 X60Qx_233;
                                  if  (xs_8[i_95]) {
                                    {
                                      X60Qx_233 = ((NI64)IL64(1));}}
                                  else {
                                    {
                                      X60Qx_233 = ((NI64)IL64(0));}}
                                  ;
                                  NI16 X60Qx_234;
                                  {
                                    {
                                      X60Qx_234 = ((NI16)X60Qx_233);
                                      returnLabelX60Qh_315: ;}}
                                  outs_31[k_95] = X60Qx_234;
                                  i_95 = ((NI64)(i_95 + si_95));
                                  j_95 = ((NI64)(j_95 + sj_95));
                                  k_95 = ((NI64)(k_95 + IL64(1)));}
                                if (!(k_95 < last_95)) break;}}
                            ;
                            XC2QXB4Qlx_63: ;}
                          X60Qx_232 = nextRun_0_bufycwoyy1(w_4);
                          if (!(X60Qx_232)) break;}}
                      ;
                      XC2QXB4Qlx_61: ;}}
                  XC2QXB4Qce_52: ;}
                XC2QXB4Qce_43: ;}
              XC2QXB4Qce_34: ;}}
          break;
          case IL64(3):
          {
            {
              NI32* outs_32;
              {
                {
                  outs_32 = (*(&(*o_4).d_00.i32_0)).first_0;
                  returnLabelX60Qh_318: ;}}
              NI64 outlen_32;
              {
                {
                  outlen_32 = (*(&(*o_4).d_00.i32_0)).count_0;
                  returnLabelX60Qh_321: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_2 = checkWalk_0_bufycwoyy1((&(*w_4)), n_0, n_0, outlen_32);
              if  (X60QcanRaise_2) {
                return X60QcanRaise_2;}
              ;
              if  ((!((*w_4).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_67;}
              ;
              XC2QXB4Qcz_68: ;
              if  ((!((*w_4).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_67;}
              ;
              XC2QXB4Qct_65: ;
              {
                {
                  NI64 k_96 = IL64(0);
                  NB8 X60Qx_235 = nextRun_0_bufycwoyy1(w_4);
                  if  (X60Qx_235) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_96 = (*w_4).i_0;
                        NI64 j_96 = (*w_4).j_0;
                        NI64 si_96 = IL64(1);
                        NI64 sj_96 = IL64(1);
                        NI64 last_96 = ((NI64)(k_96 + (*w_4).n_0));
                        if  (k_96 < last_96) {
                          while  (NIM_TRUE) {
                            {
                              NI64 X60Qx_236;
                              if  (xs_8[i_96]) {
                                {
                                  X60Qx_236 = ((NI64)IL64(1));}}
                              else {
                                {
                                  X60Qx_236 = ((NI64)IL64(0));}}
                              ;
                              NI32 X60Qx_237;
                              {
                                {
                                  X60Qx_237 = ((NI32)X60Qx_236);
                                  returnLabelX60Qh_324: ;}}
                              outs_32[k_96] = X60Qx_237;
                              i_96 = ((NI64)(i_96 + si_96));
                              j_96 = ((NI64)(j_96 + sj_96));
                              k_96 = ((NI64)(k_96 + IL64(1)));}
                            if (!(k_96 < last_96)) break;}}
                        ;
                        XC2QXB4Qlx_72: ;}
                      X60Qx_235 = nextRun_0_bufycwoyy1(w_4);
                      if (!(X60Qx_235)) break;}}
                  ;
                  XC2QXB4Qlx_70: ;}}
              goto XC2QXB4Qce_66;
              XC2QXB4Qcl_67: ;
              {
                if  ((!((*w_4).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_76;}
                ;
                XC2QXB4Qcz_77: ;
                if  ((!((*w_4).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_76;}
                ;
                XC2QXB4Qct_74: ;
                {
                  {
                    NI64 k_97 = IL64(0);
                    NB8 X60Qx_238 = nextRun_0_bufycwoyy1(w_4);
                    if  (X60Qx_238) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_97 = (*w_4).i_0;
                          NI64 j_97 = (*w_4).j_0;
                          NI64 si_97 = IL64(1);
                          NI64 sj_97 = IL64(0);
                          NI64 last_97 = ((NI64)(k_97 + (*w_4).n_0));
                          if  (k_97 < last_97) {
                            while  (NIM_TRUE) {
                              {
                                NI64 X60Qx_239;
                                if  (xs_8[i_97]) {
                                  {
                                    X60Qx_239 = ((NI64)IL64(1));}}
                                else {
                                  {
                                    X60Qx_239 = ((NI64)IL64(0));}}
                                ;
                                NI32 X60Qx_240;
                                {
                                  {
                                    X60Qx_240 = ((NI32)X60Qx_239);
                                    returnLabelX60Qh_327: ;}}
                                outs_32[k_97] = X60Qx_240;
                                i_97 = ((NI64)(i_97 + si_97));
                                j_97 = ((NI64)(j_97 + sj_97));
                                k_97 = ((NI64)(k_97 + IL64(1)));}
                              if (!(k_97 < last_97)) break;}}
                          ;
                          XC2QXB4Qlx_81: ;}
                        X60Qx_238 = nextRun_0_bufycwoyy1(w_4);
                        if (!(X60Qx_238)) break;}}
                    ;
                    XC2QXB4Qlx_79: ;}}
                goto XC2QXB4Qce_75;
                XC2QXB4Qcl_76: ;
                {
                  if  ((!((*w_4).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_85;}
                  ;
                  XC2QXB4Qcz_86: ;
                  if  ((!((*w_4).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_85;}
                  ;
                  XC2QXB4Qct_83: ;
                  {
                    {
                      NI64 k_98 = IL64(0);
                      NB8 X60Qx_241 = nextRun_0_bufycwoyy1(w_4);
                      if  (X60Qx_241) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_98 = (*w_4).i_0;
                            NI64 j_98 = (*w_4).j_0;
                            NI64 si_98 = IL64(0);
                            NI64 sj_98 = IL64(1);
                            NI64 last_98 = ((NI64)(k_98 + (*w_4).n_0));
                            if  (k_98 < last_98) {
                              while  (NIM_TRUE) {
                                {
                                  NI64 X60Qx_242;
                                  if  (xs_8[i_98]) {
                                    {
                                      X60Qx_242 = ((NI64)IL64(1));}}
                                  else {
                                    {
                                      X60Qx_242 = ((NI64)IL64(0));}}
                                  ;
                                  NI32 X60Qx_243;
                                  {
                                    {
                                      X60Qx_243 = ((NI32)X60Qx_242);
                                      returnLabelX60Qh_330: ;}}
                                  outs_32[k_98] = X60Qx_243;
                                  i_98 = ((NI64)(i_98 + si_98));
                                  j_98 = ((NI64)(j_98 + sj_98));
                                  k_98 = ((NI64)(k_98 + IL64(1)));}
                                if (!(k_98 < last_98)) break;}}
                            ;
                            XC2QXB4Qlx_90: ;}
                          X60Qx_241 = nextRun_0_bufycwoyy1(w_4);
                          if (!(X60Qx_241)) break;}}
                      ;
                      XC2QXB4Qlx_88: ;}}
                  goto XC2QXB4Qce_84;
                  XC2QXB4Qcl_85: ;
                  {
                    {
                      NI64 k_99 = IL64(0);
                      NB8 X60Qx_244 = nextRun_0_bufycwoyy1(w_4);
                      if  (X60Qx_244) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_99 = (*w_4).i_0;
                            NI64 j_99 = (*w_4).j_0;
                            NI64 si_99 = (*w_4).si_0;
                            NI64 sj_99 = (*w_4).sj_0;
                            NI64 last_99 = ((NI64)(k_99 + (*w_4).n_0));
                            if  (k_99 < last_99) {
                              while  (NIM_TRUE) {
                                {
                                  NI64 X60Qx_245;
                                  if  (xs_8[i_99]) {
                                    {
                                      X60Qx_245 = ((NI64)IL64(1));}}
                                  else {
                                    {
                                      X60Qx_245 = ((NI64)IL64(0));}}
                                  ;
                                  NI32 X60Qx_246;
                                  {
                                    {
                                      X60Qx_246 = ((NI32)X60Qx_245);
                                      returnLabelX60Qh_333: ;}}
                                  outs_32[k_99] = X60Qx_246;
                                  i_99 = ((NI64)(i_99 + si_99));
                                  j_99 = ((NI64)(j_99 + sj_99));
                                  k_99 = ((NI64)(k_99 + IL64(1)));}
                                if (!(k_99 < last_99)) break;}}
                            ;
                            XC2QXB4Qlx_95: ;}
                          X60Qx_244 = nextRun_0_bufycwoyy1(w_4);
                          if (!(X60Qx_244)) break;}}
                      ;
                      XC2QXB4Qlx_93: ;}}
                  XC2QXB4Qce_84: ;}
                XC2QXB4Qce_75: ;}
              XC2QXB4Qce_66: ;}}
          break;
          case IL64(4):
          {
            {
              NI64* outs_33;
              {
                {
                  outs_33 = (*(&(*o_4).d_00.i64_0)).first_0;
                  returnLabelX60Qh_336: ;}}
              NI64 outlen_33;
              {
                {
                  outlen_33 = (*(&(*o_4).d_00.i64_0)).count_0;
                  returnLabelX60Qh_339: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_3 = checkWalk_0_bufycwoyy1((&(*w_4)), n_0, n_0, outlen_33);
              if  (X60QcanRaise_3) {
                return X60QcanRaise_3;}
              ;
              if  ((!((*w_4).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_99;}
              ;
              XC2QXB4Qcz_100: ;
              if  ((!((*w_4).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_99;}
              ;
              XC2QXB4Qct_97: ;
              {
                {
                  NI64 k_100 = IL64(0);
                  NB8 X60Qx_247 = nextRun_0_bufycwoyy1(w_4);
                  if  (X60Qx_247) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_100 = (*w_4).i_0;
                        NI64 j_100 = (*w_4).j_0;
                        NI64 si_100 = IL64(1);
                        NI64 sj_100 = IL64(1);
                        NI64 last_100 = ((NI64)(k_100 + (*w_4).n_0));
                        if  (k_100 < last_100) {
                          while  (NIM_TRUE) {
                            {
                              NI64 X60Qx_248;
                              if  (xs_8[i_100]) {
                                {
                                  X60Qx_248 = ((NI64)IL64(1));}}
                              else {
                                {
                                  X60Qx_248 = ((NI64)IL64(0));}}
                              ;
                              NI64 X60Qx_249;
                              {
                                {
                                  X60Qx_249 = X60Qx_248;
                                  returnLabelX60Qh_342: ;}}
                              outs_33[k_100] = X60Qx_249;
                              i_100 = ((NI64)(i_100 + si_100));
                              j_100 = ((NI64)(j_100 + sj_100));
                              k_100 = ((NI64)(k_100 + IL64(1)));}
                            if (!(k_100 < last_100)) break;}}
                        ;
                        XC2QXB4Qlx_104: ;}
                      X60Qx_247 = nextRun_0_bufycwoyy1(w_4);
                      if (!(X60Qx_247)) break;}}
                  ;
                  XC2QXB4Qlx_102: ;}}
              goto XC2QXB4Qce_98;
              XC2QXB4Qcl_99: ;
              {
                if  ((!((*w_4).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_108;}
                ;
                XC2QXB4Qcz_109: ;
                if  ((!((*w_4).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_108;}
                ;
                XC2QXB4Qct_106: ;
                {
                  {
                    NI64 k_101 = IL64(0);
                    NB8 X60Qx_250 = nextRun_0_bufycwoyy1(w_4);
                    if  (X60Qx_250) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_101 = (*w_4).i_0;
                          NI64 j_101 = (*w_4).j_0;
                          NI64 si_101 = IL64(1);
                          NI64 sj_101 = IL64(0);
                          NI64 last_101 = ((NI64)(k_101 + (*w_4).n_0));
                          if  (k_101 < last_101) {
                            while  (NIM_TRUE) {
                              {
                                NI64 X60Qx_251;
                                if  (xs_8[i_101]) {
                                  {
                                    X60Qx_251 = ((NI64)IL64(1));}}
                                else {
                                  {
                                    X60Qx_251 = ((NI64)IL64(0));}}
                                ;
                                NI64 X60Qx_252;
                                {
                                  {
                                    X60Qx_252 = X60Qx_251;
                                    returnLabelX60Qh_345: ;}}
                                outs_33[k_101] = X60Qx_252;
                                i_101 = ((NI64)(i_101 + si_101));
                                j_101 = ((NI64)(j_101 + sj_101));
                                k_101 = ((NI64)(k_101 + IL64(1)));}
                              if (!(k_101 < last_101)) break;}}
                          ;
                          XC2QXB4Qlx_113: ;}
                        X60Qx_250 = nextRun_0_bufycwoyy1(w_4);
                        if (!(X60Qx_250)) break;}}
                    ;
                    XC2QXB4Qlx_111: ;}}
                goto XC2QXB4Qce_107;
                XC2QXB4Qcl_108: ;
                {
                  if  ((!((*w_4).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_117;}
                  ;
                  XC2QXB4Qcz_118: ;
                  if  ((!((*w_4).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_117;}
                  ;
                  XC2QXB4Qct_115: ;
                  {
                    {
                      NI64 k_102 = IL64(0);
                      NB8 X60Qx_253 = nextRun_0_bufycwoyy1(w_4);
                      if  (X60Qx_253) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_102 = (*w_4).i_0;
                            NI64 j_102 = (*w_4).j_0;
                            NI64 si_102 = IL64(0);
                            NI64 sj_102 = IL64(1);
                            NI64 last_102 = ((NI64)(k_102 + (*w_4).n_0));
                            if  (k_102 < last_102) {
                              while  (NIM_TRUE) {
                                {
                                  NI64 X60Qx_254;
                                  if  (xs_8[i_102]) {
                                    {
                                      X60Qx_254 = ((NI64)IL64(1));}}
                                  else {
                                    {
                                      X60Qx_254 = ((NI64)IL64(0));}}
                                  ;
                                  NI64 X60Qx_255;
                                  {
                                    {
                                      X60Qx_255 = X60Qx_254;
                                      returnLabelX60Qh_348: ;}}
                                  outs_33[k_102] = X60Qx_255;
                                  i_102 = ((NI64)(i_102 + si_102));
                                  j_102 = ((NI64)(j_102 + sj_102));
                                  k_102 = ((NI64)(k_102 + IL64(1)));}
                                if (!(k_102 < last_102)) break;}}
                            ;
                            XC2QXB4Qlx_122: ;}
                          X60Qx_253 = nextRun_0_bufycwoyy1(w_4);
                          if (!(X60Qx_253)) break;}}
                      ;
                      XC2QXB4Qlx_120: ;}}
                  goto XC2QXB4Qce_116;
                  XC2QXB4Qcl_117: ;
                  {
                    {
                      NI64 k_103 = IL64(0);
                      NB8 X60Qx_256 = nextRun_0_bufycwoyy1(w_4);
                      if  (X60Qx_256) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_103 = (*w_4).i_0;
                            NI64 j_103 = (*w_4).j_0;
                            NI64 si_103 = (*w_4).si_0;
                            NI64 sj_103 = (*w_4).sj_0;
                            NI64 last_103 = ((NI64)(k_103 + (*w_4).n_0));
                            if  (k_103 < last_103) {
                              while  (NIM_TRUE) {
                                {
                                  NI64 X60Qx_257;
                                  if  (xs_8[i_103]) {
                                    {
                                      X60Qx_257 = ((NI64)IL64(1));}}
                                  else {
                                    {
                                      X60Qx_257 = ((NI64)IL64(0));}}
                                  ;
                                  NI64 X60Qx_258;
                                  {
                                    {
                                      X60Qx_258 = X60Qx_257;
                                      returnLabelX60Qh_351: ;}}
                                  outs_33[k_103] = X60Qx_258;
                                  i_103 = ((NI64)(i_103 + si_103));
                                  j_103 = ((NI64)(j_103 + sj_103));
                                  k_103 = ((NI64)(k_103 + IL64(1)));}
                                if (!(k_103 < last_103)) break;}}
                            ;
                            XC2QXB4Qlx_127: ;}
                          X60Qx_256 = nextRun_0_bufycwoyy1(w_4);
                          if (!(X60Qx_256)) break;}}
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
    case IL64(2):
    {
      {
        switch ((*o_4).d_00.dtype_0){
          case IL64(5):
          {
            {
              NU8* outs_34;
              {
                {
                  outs_34 = (*(&(*o_4).d_00.u8_0)).first_0;
                  returnLabelX60Qh_354: ;}}
              NI64 outlen_34;
              {
                {
                  outlen_34 = (*(&(*o_4).d_00.u8_0)).count_0;
                  returnLabelX60Qh_357: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_4 = checkWalk_0_bufycwoyy1((&(*w_4)), n_0, n_0, outlen_34);
              if  (X60QcanRaise_4) {
                return X60QcanRaise_4;}
              ;
              if  ((!((*w_4).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_131;}
              ;
              XC2QXB4Qcz_132: ;
              if  ((!((*w_4).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_131;}
              ;
              XC2QXB4Qct_129: ;
              {
                {
                  NI64 k_104 = IL64(0);
                  NB8 X60Qx_259 = nextRun_0_bufycwoyy1(w_4);
                  if  (X60Qx_259) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_104 = (*w_4).i_0;
                        NI64 j_104 = (*w_4).j_0;
                        NI64 si_104 = IL64(1);
                        NI64 sj_104 = IL64(1);
                        NI64 last_104 = ((NI64)(k_104 + (*w_4).n_0));
                        if  (k_104 < last_104) {
                          while  (NIM_TRUE) {
                            {
                              NI64 X60Qx_260;
                              if  (xs_8[i_104]) {
                                {
                                  X60Qx_260 = ((NI64)IL64(1));}}
                              else {
                                {
                                  X60Qx_260 = ((NI64)IL64(0));}}
                              ;
                              NU8 X60Qx_261;
                              {
                                {
                                  X60Qx_261 = ((NU8)X60Qx_260);
                                  returnLabelX60Qh_360: ;}}
                              outs_34[k_104] = X60Qx_261;
                              i_104 = ((NI64)(i_104 + si_104));
                              j_104 = ((NI64)(j_104 + sj_104));
                              k_104 = ((NI64)(k_104 + IL64(1)));}
                            if (!(k_104 < last_104)) break;}}
                        ;
                        XC2QXB4Qlx_136: ;}
                      X60Qx_259 = nextRun_0_bufycwoyy1(w_4);
                      if (!(X60Qx_259)) break;}}
                  ;
                  XC2QXB4Qlx_134: ;}}
              goto XC2QXB4Qce_130;
              XC2QXB4Qcl_131: ;
              {
                if  ((!((*w_4).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_140;}
                ;
                XC2QXB4Qcz_141: ;
                if  ((!((*w_4).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_140;}
                ;
                XC2QXB4Qct_138: ;
                {
                  {
                    NI64 k_105 = IL64(0);
                    NB8 X60Qx_262 = nextRun_0_bufycwoyy1(w_4);
                    if  (X60Qx_262) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_105 = (*w_4).i_0;
                          NI64 j_105 = (*w_4).j_0;
                          NI64 si_105 = IL64(1);
                          NI64 sj_105 = IL64(0);
                          NI64 last_105 = ((NI64)(k_105 + (*w_4).n_0));
                          if  (k_105 < last_105) {
                            while  (NIM_TRUE) {
                              {
                                NI64 X60Qx_263;
                                if  (xs_8[i_105]) {
                                  {
                                    X60Qx_263 = ((NI64)IL64(1));}}
                                else {
                                  {
                                    X60Qx_263 = ((NI64)IL64(0));}}
                                ;
                                NU8 X60Qx_264;
                                {
                                  {
                                    X60Qx_264 = ((NU8)X60Qx_263);
                                    returnLabelX60Qh_363: ;}}
                                outs_34[k_105] = X60Qx_264;
                                i_105 = ((NI64)(i_105 + si_105));
                                j_105 = ((NI64)(j_105 + sj_105));
                                k_105 = ((NI64)(k_105 + IL64(1)));}
                              if (!(k_105 < last_105)) break;}}
                          ;
                          XC2QXB4Qlx_145: ;}
                        X60Qx_262 = nextRun_0_bufycwoyy1(w_4);
                        if (!(X60Qx_262)) break;}}
                    ;
                    XC2QXB4Qlx_143: ;}}
                goto XC2QXB4Qce_139;
                XC2QXB4Qcl_140: ;
                {
                  if  ((!((*w_4).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_149;}
                  ;
                  XC2QXB4Qcz_150: ;
                  if  ((!((*w_4).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_149;}
                  ;
                  XC2QXB4Qct_147: ;
                  {
                    {
                      NI64 k_106 = IL64(0);
                      NB8 X60Qx_265 = nextRun_0_bufycwoyy1(w_4);
                      if  (X60Qx_265) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_106 = (*w_4).i_0;
                            NI64 j_106 = (*w_4).j_0;
                            NI64 si_106 = IL64(0);
                            NI64 sj_106 = IL64(1);
                            NI64 last_106 = ((NI64)(k_106 + (*w_4).n_0));
                            if  (k_106 < last_106) {
                              while  (NIM_TRUE) {
                                {
                                  NI64 X60Qx_266;
                                  if  (xs_8[i_106]) {
                                    {
                                      X60Qx_266 = ((NI64)IL64(1));}}
                                  else {
                                    {
                                      X60Qx_266 = ((NI64)IL64(0));}}
                                  ;
                                  NU8 X60Qx_267;
                                  {
                                    {
                                      X60Qx_267 = ((NU8)X60Qx_266);
                                      returnLabelX60Qh_366: ;}}
                                  outs_34[k_106] = X60Qx_267;
                                  i_106 = ((NI64)(i_106 + si_106));
                                  j_106 = ((NI64)(j_106 + sj_106));
                                  k_106 = ((NI64)(k_106 + IL64(1)));}
                                if (!(k_106 < last_106)) break;}}
                            ;
                            XC2QXB4Qlx_154: ;}
                          X60Qx_265 = nextRun_0_bufycwoyy1(w_4);
                          if (!(X60Qx_265)) break;}}
                      ;
                      XC2QXB4Qlx_152: ;}}
                  goto XC2QXB4Qce_148;
                  XC2QXB4Qcl_149: ;
                  {
                    {
                      NI64 k_107 = IL64(0);
                      NB8 X60Qx_268 = nextRun_0_bufycwoyy1(w_4);
                      if  (X60Qx_268) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_107 = (*w_4).i_0;
                            NI64 j_107 = (*w_4).j_0;
                            NI64 si_107 = (*w_4).si_0;
                            NI64 sj_107 = (*w_4).sj_0;
                            NI64 last_107 = ((NI64)(k_107 + (*w_4).n_0));
                            if  (k_107 < last_107) {
                              while  (NIM_TRUE) {
                                {
                                  NI64 X60Qx_269;
                                  if  (xs_8[i_107]) {
                                    {
                                      X60Qx_269 = ((NI64)IL64(1));}}
                                  else {
                                    {
                                      X60Qx_269 = ((NI64)IL64(0));}}
                                  ;
                                  NU8 X60Qx_270;
                                  {
                                    {
                                      X60Qx_270 = ((NU8)X60Qx_269);
                                      returnLabelX60Qh_369: ;}}
                                  outs_34[k_107] = X60Qx_270;
                                  i_107 = ((NI64)(i_107 + si_107));
                                  j_107 = ((NI64)(j_107 + sj_107));
                                  k_107 = ((NI64)(k_107 + IL64(1)));}
                                if (!(k_107 < last_107)) break;}}
                            ;
                            XC2QXB4Qlx_159: ;}
                          X60Qx_268 = nextRun_0_bufycwoyy1(w_4);
                          if (!(X60Qx_268)) break;}}
                      ;
                      XC2QXB4Qlx_157: ;}}
                  XC2QXB4Qce_148: ;}
                XC2QXB4Qce_139: ;}
              XC2QXB4Qce_130: ;}}
          break;
          case IL64(6):
          {
            {
              NU16* outs_35;
              {
                {
                  outs_35 = (*(&(*o_4).d_00.u16_0)).first_0;
                  returnLabelX60Qh_372: ;}}
              NI64 outlen_35;
              {
                {
                  outlen_35 = (*(&(*o_4).d_00.u16_0)).count_0;
                  returnLabelX60Qh_375: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_5 = checkWalk_0_bufycwoyy1((&(*w_4)), n_0, n_0, outlen_35);
              if  (X60QcanRaise_5) {
                return X60QcanRaise_5;}
              ;
              if  ((!((*w_4).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_163;}
              ;
              XC2QXB4Qcz_164: ;
              if  ((!((*w_4).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_163;}
              ;
              XC2QXB4Qct_161: ;
              {
                {
                  NI64 k_108 = IL64(0);
                  NB8 X60Qx_271 = nextRun_0_bufycwoyy1(w_4);
                  if  (X60Qx_271) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_108 = (*w_4).i_0;
                        NI64 j_108 = (*w_4).j_0;
                        NI64 si_108 = IL64(1);
                        NI64 sj_108 = IL64(1);
                        NI64 last_108 = ((NI64)(k_108 + (*w_4).n_0));
                        if  (k_108 < last_108) {
                          while  (NIM_TRUE) {
                            {
                              NI64 X60Qx_272;
                              if  (xs_8[i_108]) {
                                {
                                  X60Qx_272 = ((NI64)IL64(1));}}
                              else {
                                {
                                  X60Qx_272 = ((NI64)IL64(0));}}
                              ;
                              NU16 X60Qx_273;
                              {
                                {
                                  X60Qx_273 = ((NU16)X60Qx_272);
                                  returnLabelX60Qh_378: ;}}
                              outs_35[k_108] = X60Qx_273;
                              i_108 = ((NI64)(i_108 + si_108));
                              j_108 = ((NI64)(j_108 + sj_108));
                              k_108 = ((NI64)(k_108 + IL64(1)));}
                            if (!(k_108 < last_108)) break;}}
                        ;
                        XC2QXB4Qlx_168: ;}
                      X60Qx_271 = nextRun_0_bufycwoyy1(w_4);
                      if (!(X60Qx_271)) break;}}
                  ;
                  XC2QXB4Qlx_166: ;}}
              goto XC2QXB4Qce_162;
              XC2QXB4Qcl_163: ;
              {
                if  ((!((*w_4).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_172;}
                ;
                XC2QXB4Qcz_173: ;
                if  ((!((*w_4).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_172;}
                ;
                XC2QXB4Qct_170: ;
                {
                  {
                    NI64 k_109 = IL64(0);
                    NB8 X60Qx_274 = nextRun_0_bufycwoyy1(w_4);
                    if  (X60Qx_274) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_109 = (*w_4).i_0;
                          NI64 j_109 = (*w_4).j_0;
                          NI64 si_109 = IL64(1);
                          NI64 sj_109 = IL64(0);
                          NI64 last_109 = ((NI64)(k_109 + (*w_4).n_0));
                          if  (k_109 < last_109) {
                            while  (NIM_TRUE) {
                              {
                                NI64 X60Qx_275;
                                if  (xs_8[i_109]) {
                                  {
                                    X60Qx_275 = ((NI64)IL64(1));}}
                                else {
                                  {
                                    X60Qx_275 = ((NI64)IL64(0));}}
                                ;
                                NU16 X60Qx_276;
                                {
                                  {
                                    X60Qx_276 = ((NU16)X60Qx_275);
                                    returnLabelX60Qh_381: ;}}
                                outs_35[k_109] = X60Qx_276;
                                i_109 = ((NI64)(i_109 + si_109));
                                j_109 = ((NI64)(j_109 + sj_109));
                                k_109 = ((NI64)(k_109 + IL64(1)));}
                              if (!(k_109 < last_109)) break;}}
                          ;
                          XC2QXB4Qlx_177: ;}
                        X60Qx_274 = nextRun_0_bufycwoyy1(w_4);
                        if (!(X60Qx_274)) break;}}
                    ;
                    XC2QXB4Qlx_175: ;}}
                goto XC2QXB4Qce_171;
                XC2QXB4Qcl_172: ;
                {
                  if  ((!((*w_4).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_181;}
                  ;
                  XC2QXB4Qcz_182: ;
                  if  ((!((*w_4).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_181;}
                  ;
                  XC2QXB4Qct_179: ;
                  {
                    {
                      NI64 k_110 = IL64(0);
                      NB8 X60Qx_277 = nextRun_0_bufycwoyy1(w_4);
                      if  (X60Qx_277) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_110 = (*w_4).i_0;
                            NI64 j_110 = (*w_4).j_0;
                            NI64 si_110 = IL64(0);
                            NI64 sj_110 = IL64(1);
                            NI64 last_110 = ((NI64)(k_110 + (*w_4).n_0));
                            if  (k_110 < last_110) {
                              while  (NIM_TRUE) {
                                {
                                  NI64 X60Qx_278;
                                  if  (xs_8[i_110]) {
                                    {
                                      X60Qx_278 = ((NI64)IL64(1));}}
                                  else {
                                    {
                                      X60Qx_278 = ((NI64)IL64(0));}}
                                  ;
                                  NU16 X60Qx_279;
                                  {
                                    {
                                      X60Qx_279 = ((NU16)X60Qx_278);
                                      returnLabelX60Qh_384: ;}}
                                  outs_35[k_110] = X60Qx_279;
                                  i_110 = ((NI64)(i_110 + si_110));
                                  j_110 = ((NI64)(j_110 + sj_110));
                                  k_110 = ((NI64)(k_110 + IL64(1)));}
                                if (!(k_110 < last_110)) break;}}
                            ;
                            XC2QXB4Qlx_186: ;}
                          X60Qx_277 = nextRun_0_bufycwoyy1(w_4);
                          if (!(X60Qx_277)) break;}}
                      ;
                      XC2QXB4Qlx_184: ;}}
                  goto XC2QXB4Qce_180;
                  XC2QXB4Qcl_181: ;
                  {
                    {
                      NI64 k_111 = IL64(0);
                      NB8 X60Qx_280 = nextRun_0_bufycwoyy1(w_4);
                      if  (X60Qx_280) {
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
                                  NI64 X60Qx_281;
                                  if  (xs_8[i_111]) {
                                    {
                                      X60Qx_281 = ((NI64)IL64(1));}}
                                  else {
                                    {
                                      X60Qx_281 = ((NI64)IL64(0));}}
                                  ;
                                  NU16 X60Qx_282;
                                  {
                                    {
                                      X60Qx_282 = ((NU16)X60Qx_281);
                                      returnLabelX60Qh_387: ;}}
                                  outs_35[k_111] = X60Qx_282;
                                  i_111 = ((NI64)(i_111 + si_111));
                                  j_111 = ((NI64)(j_111 + sj_111));
                                  k_111 = ((NI64)(k_111 + IL64(1)));}
                                if (!(k_111 < last_111)) break;}}
                            ;
                            XC2QXB4Qlx_191: ;}
                          X60Qx_280 = nextRun_0_bufycwoyy1(w_4);
                          if (!(X60Qx_280)) break;}}
                      ;
                      XC2QXB4Qlx_189: ;}}
                  XC2QXB4Qce_180: ;}
                XC2QXB4Qce_171: ;}
              XC2QXB4Qce_162: ;}}
          break;
          case IL64(7):
          {
            {
              NU32* outs_36;
              {
                {
                  outs_36 = (*(&(*o_4).d_00.u32_0)).first_0;
                  returnLabelX60Qh_390: ;}}
              NI64 outlen_36;
              {
                {
                  outlen_36 = (*(&(*o_4).d_00.u32_0)).count_0;
                  returnLabelX60Qh_393: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_6 = checkWalk_0_bufycwoyy1((&(*w_4)), n_0, n_0, outlen_36);
              if  (X60QcanRaise_6) {
                return X60QcanRaise_6;}
              ;
              if  ((!((*w_4).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_195;}
              ;
              XC2QXB4Qcz_196: ;
              if  ((!((*w_4).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_195;}
              ;
              XC2QXB4Qct_193: ;
              {
                {
                  NI64 k_112 = IL64(0);
                  NB8 X60Qx_283 = nextRun_0_bufycwoyy1(w_4);
                  if  (X60Qx_283) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_112 = (*w_4).i_0;
                        NI64 j_112 = (*w_4).j_0;
                        NI64 si_112 = IL64(1);
                        NI64 sj_112 = IL64(1);
                        NI64 last_112 = ((NI64)(k_112 + (*w_4).n_0));
                        if  (k_112 < last_112) {
                          while  (NIM_TRUE) {
                            {
                              NI64 X60Qx_284;
                              if  (xs_8[i_112]) {
                                {
                                  X60Qx_284 = ((NI64)IL64(1));}}
                              else {
                                {
                                  X60Qx_284 = ((NI64)IL64(0));}}
                              ;
                              NU32 X60Qx_285;
                              {
                                {
                                  X60Qx_285 = ((NU32)X60Qx_284);
                                  returnLabelX60Qh_396: ;}}
                              outs_36[k_112] = X60Qx_285;
                              i_112 = ((NI64)(i_112 + si_112));
                              j_112 = ((NI64)(j_112 + sj_112));
                              k_112 = ((NI64)(k_112 + IL64(1)));}
                            if (!(k_112 < last_112)) break;}}
                        ;
                        XC2QXB4Qlx_200: ;}
                      X60Qx_283 = nextRun_0_bufycwoyy1(w_4);
                      if (!(X60Qx_283)) break;}}
                  ;
                  XC2QXB4Qlx_198: ;}}
              goto XC2QXB4Qce_194;
              XC2QXB4Qcl_195: ;
              {
                if  ((!((*w_4).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_204;}
                ;
                XC2QXB4Qcz_205: ;
                if  ((!((*w_4).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_204;}
                ;
                XC2QXB4Qct_202: ;
                {
                  {
                    NI64 k_113 = IL64(0);
                    NB8 X60Qx_286 = nextRun_0_bufycwoyy1(w_4);
                    if  (X60Qx_286) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_113 = (*w_4).i_0;
                          NI64 j_113 = (*w_4).j_0;
                          NI64 si_113 = IL64(1);
                          NI64 sj_113 = IL64(0);
                          NI64 last_113 = ((NI64)(k_113 + (*w_4).n_0));
                          if  (k_113 < last_113) {
                            while  (NIM_TRUE) {
                              {
                                NI64 X60Qx_287;
                                if  (xs_8[i_113]) {
                                  {
                                    X60Qx_287 = ((NI64)IL64(1));}}
                                else {
                                  {
                                    X60Qx_287 = ((NI64)IL64(0));}}
                                ;
                                NU32 X60Qx_288;
                                {
                                  {
                                    X60Qx_288 = ((NU32)X60Qx_287);
                                    returnLabelX60Qh_399: ;}}
                                outs_36[k_113] = X60Qx_288;
                                i_113 = ((NI64)(i_113 + si_113));
                                j_113 = ((NI64)(j_113 + sj_113));
                                k_113 = ((NI64)(k_113 + IL64(1)));}
                              if (!(k_113 < last_113)) break;}}
                          ;
                          XC2QXB4Qlx_209: ;}
                        X60Qx_286 = nextRun_0_bufycwoyy1(w_4);
                        if (!(X60Qx_286)) break;}}
                    ;
                    XC2QXB4Qlx_207: ;}}
                goto XC2QXB4Qce_203;
                XC2QXB4Qcl_204: ;
                {
                  if  ((!((*w_4).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_213;}
                  ;
                  XC2QXB4Qcz_214: ;
                  if  ((!((*w_4).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_213;}
                  ;
                  XC2QXB4Qct_211: ;
                  {
                    {
                      NI64 k_114 = IL64(0);
                      NB8 X60Qx_289 = nextRun_0_bufycwoyy1(w_4);
                      if  (X60Qx_289) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_114 = (*w_4).i_0;
                            NI64 j_114 = (*w_4).j_0;
                            NI64 si_114 = IL64(0);
                            NI64 sj_114 = IL64(1);
                            NI64 last_114 = ((NI64)(k_114 + (*w_4).n_0));
                            if  (k_114 < last_114) {
                              while  (NIM_TRUE) {
                                {
                                  NI64 X60Qx_290;
                                  if  (xs_8[i_114]) {
                                    {
                                      X60Qx_290 = ((NI64)IL64(1));}}
                                  else {
                                    {
                                      X60Qx_290 = ((NI64)IL64(0));}}
                                  ;
                                  NU32 X60Qx_291;
                                  {
                                    {
                                      X60Qx_291 = ((NU32)X60Qx_290);
                                      returnLabelX60Qh_402: ;}}
                                  outs_36[k_114] = X60Qx_291;
                                  i_114 = ((NI64)(i_114 + si_114));
                                  j_114 = ((NI64)(j_114 + sj_114));
                                  k_114 = ((NI64)(k_114 + IL64(1)));}
                                if (!(k_114 < last_114)) break;}}
                            ;
                            XC2QXB4Qlx_218: ;}
                          X60Qx_289 = nextRun_0_bufycwoyy1(w_4);
                          if (!(X60Qx_289)) break;}}
                      ;
                      XC2QXB4Qlx_216: ;}}
                  goto XC2QXB4Qce_212;
                  XC2QXB4Qcl_213: ;
                  {
                    {
                      NI64 k_115 = IL64(0);
                      NB8 X60Qx_292 = nextRun_0_bufycwoyy1(w_4);
                      if  (X60Qx_292) {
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
                                  NI64 X60Qx_293;
                                  if  (xs_8[i_115]) {
                                    {
                                      X60Qx_293 = ((NI64)IL64(1));}}
                                  else {
                                    {
                                      X60Qx_293 = ((NI64)IL64(0));}}
                                  ;
                                  NU32 X60Qx_294;
                                  {
                                    {
                                      X60Qx_294 = ((NU32)X60Qx_293);
                                      returnLabelX60Qh_405: ;}}
                                  outs_36[k_115] = X60Qx_294;
                                  i_115 = ((NI64)(i_115 + si_115));
                                  j_115 = ((NI64)(j_115 + sj_115));
                                  k_115 = ((NI64)(k_115 + IL64(1)));}
                                if (!(k_115 < last_115)) break;}}
                            ;
                            XC2QXB4Qlx_223: ;}
                          X60Qx_292 = nextRun_0_bufycwoyy1(w_4);
                          if (!(X60Qx_292)) break;}}
                      ;
                      XC2QXB4Qlx_221: ;}}
                  XC2QXB4Qce_212: ;}
                XC2QXB4Qce_203: ;}
              XC2QXB4Qce_194: ;}}
          break;
          case IL64(8):
          {
            {
              NU64* outs_37;
              {
                {
                  outs_37 = (*(&(*o_4).d_00.u64_0)).first_0;
                  returnLabelX60Qh_408: ;}}
              NI64 outlen_37;
              {
                {
                  outlen_37 = (*(&(*o_4).d_00.u64_0)).count_0;
                  returnLabelX60Qh_411: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_7 = checkWalk_0_bufycwoyy1((&(*w_4)), n_0, n_0, outlen_37);
              if  (X60QcanRaise_7) {
                return X60QcanRaise_7;}
              ;
              if  ((!((*w_4).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_227;}
              ;
              XC2QXB4Qcz_228: ;
              if  ((!((*w_4).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_227;}
              ;
              XC2QXB4Qct_225: ;
              {
                {
                  NI64 k_116 = IL64(0);
                  NB8 X60Qx_295 = nextRun_0_bufycwoyy1(w_4);
                  if  (X60Qx_295) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_116 = (*w_4).i_0;
                        NI64 j_116 = (*w_4).j_0;
                        NI64 si_116 = IL64(1);
                        NI64 sj_116 = IL64(1);
                        NI64 last_116 = ((NI64)(k_116 + (*w_4).n_0));
                        if  (k_116 < last_116) {
                          while  (NIM_TRUE) {
                            {
                              NI64 X60Qx_296;
                              if  (xs_8[i_116]) {
                                {
                                  X60Qx_296 = ((NI64)IL64(1));}}
                              else {
                                {
                                  X60Qx_296 = ((NI64)IL64(0));}}
                              ;
                              NU64 X60Qx_297;
                              {
                                {
                                  X60Qx_297 = ((NU64)X60Qx_296);
                                  returnLabelX60Qh_414: ;}}
                              outs_37[k_116] = X60Qx_297;
                              i_116 = ((NI64)(i_116 + si_116));
                              j_116 = ((NI64)(j_116 + sj_116));
                              k_116 = ((NI64)(k_116 + IL64(1)));}
                            if (!(k_116 < last_116)) break;}}
                        ;
                        XC2QXB4Qlx_232: ;}
                      X60Qx_295 = nextRun_0_bufycwoyy1(w_4);
                      if (!(X60Qx_295)) break;}}
                  ;
                  XC2QXB4Qlx_230: ;}}
              goto XC2QXB4Qce_226;
              XC2QXB4Qcl_227: ;
              {
                if  ((!((*w_4).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_236;}
                ;
                XC2QXB4Qcz_237: ;
                if  ((!((*w_4).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_236;}
                ;
                XC2QXB4Qct_234: ;
                {
                  {
                    NI64 k_117 = IL64(0);
                    NB8 X60Qx_298 = nextRun_0_bufycwoyy1(w_4);
                    if  (X60Qx_298) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_117 = (*w_4).i_0;
                          NI64 j_117 = (*w_4).j_0;
                          NI64 si_117 = IL64(1);
                          NI64 sj_117 = IL64(0);
                          NI64 last_117 = ((NI64)(k_117 + (*w_4).n_0));
                          if  (k_117 < last_117) {
                            while  (NIM_TRUE) {
                              {
                                NI64 X60Qx_299;
                                if  (xs_8[i_117]) {
                                  {
                                    X60Qx_299 = ((NI64)IL64(1));}}
                                else {
                                  {
                                    X60Qx_299 = ((NI64)IL64(0));}}
                                ;
                                NU64 X60Qx_300;
                                {
                                  {
                                    X60Qx_300 = ((NU64)X60Qx_299);
                                    returnLabelX60Qh_417: ;}}
                                outs_37[k_117] = X60Qx_300;
                                i_117 = ((NI64)(i_117 + si_117));
                                j_117 = ((NI64)(j_117 + sj_117));
                                k_117 = ((NI64)(k_117 + IL64(1)));}
                              if (!(k_117 < last_117)) break;}}
                          ;
                          XC2QXB4Qlx_241: ;}
                        X60Qx_298 = nextRun_0_bufycwoyy1(w_4);
                        if (!(X60Qx_298)) break;}}
                    ;
                    XC2QXB4Qlx_239: ;}}
                goto XC2QXB4Qce_235;
                XC2QXB4Qcl_236: ;
                {
                  if  ((!((*w_4).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_245;}
                  ;
                  XC2QXB4Qcz_246: ;
                  if  ((!((*w_4).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_245;}
                  ;
                  XC2QXB4Qct_243: ;
                  {
                    {
                      NI64 k_118 = IL64(0);
                      NB8 X60Qx_301 = nextRun_0_bufycwoyy1(w_4);
                      if  (X60Qx_301) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_118 = (*w_4).i_0;
                            NI64 j_118 = (*w_4).j_0;
                            NI64 si_118 = IL64(0);
                            NI64 sj_118 = IL64(1);
                            NI64 last_118 = ((NI64)(k_118 + (*w_4).n_0));
                            if  (k_118 < last_118) {
                              while  (NIM_TRUE) {
                                {
                                  NI64 X60Qx_302;
                                  if  (xs_8[i_118]) {
                                    {
                                      X60Qx_302 = ((NI64)IL64(1));}}
                                  else {
                                    {
                                      X60Qx_302 = ((NI64)IL64(0));}}
                                  ;
                                  NU64 X60Qx_303;
                                  {
                                    {
                                      X60Qx_303 = ((NU64)X60Qx_302);
                                      returnLabelX60Qh_420: ;}}
                                  outs_37[k_118] = X60Qx_303;
                                  i_118 = ((NI64)(i_118 + si_118));
                                  j_118 = ((NI64)(j_118 + sj_118));
                                  k_118 = ((NI64)(k_118 + IL64(1)));}
                                if (!(k_118 < last_118)) break;}}
                            ;
                            XC2QXB4Qlx_250: ;}
                          X60Qx_301 = nextRun_0_bufycwoyy1(w_4);
                          if (!(X60Qx_301)) break;}}
                      ;
                      XC2QXB4Qlx_248: ;}}
                  goto XC2QXB4Qce_244;
                  XC2QXB4Qcl_245: ;
                  {
                    {
                      NI64 k_119 = IL64(0);
                      NB8 X60Qx_304 = nextRun_0_bufycwoyy1(w_4);
                      if  (X60Qx_304) {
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
                                  NI64 X60Qx_305;
                                  if  (xs_8[i_119]) {
                                    {
                                      X60Qx_305 = ((NI64)IL64(1));}}
                                  else {
                                    {
                                      X60Qx_305 = ((NI64)IL64(0));}}
                                  ;
                                  NU64 X60Qx_306;
                                  {
                                    {
                                      X60Qx_306 = ((NU64)X60Qx_305);
                                      returnLabelX60Qh_423: ;}}
                                  outs_37[k_119] = X60Qx_306;
                                  i_119 = ((NI64)(i_119 + si_119));
                                  j_119 = ((NI64)(j_119 + sj_119));
                                  k_119 = ((NI64)(k_119 + IL64(1)));}
                                if (!(k_119 < last_119)) break;}}
                            ;
                            XC2QXB4Qlx_255: ;}
                          X60Qx_304 = nextRun_0_bufycwoyy1(w_4);
                          if (!(X60Qx_304)) break;}}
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
    case IL64(3):
    {
      {
        switch ((*o_4).d_00.dtype_0){
          case IL64(9):
          {
            {
              NF32* outs_38;
              {
                {
                  outs_38 = (*(&(*o_4).d_00.f32_0)).first_0;
                  returnLabelX60Qh_426: ;}}
              NI64 outlen_38;
              {
                {
                  outlen_38 = (*(&(*o_4).d_00.f32_0)).count_0;
                  returnLabelX60Qh_429: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_8 = checkWalk_0_bufycwoyy1((&(*w_4)), n_0, n_0, outlen_38);
              if  (X60QcanRaise_8) {
                return X60QcanRaise_8;}
              ;
              if  ((!((*w_4).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_259;}
              ;
              XC2QXB4Qcz_260: ;
              if  ((!((*w_4).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_259;}
              ;
              XC2QXB4Qct_257: ;
              {
                {
                  NI64 k_120 = IL64(0);
                  NB8 X60Qx_307 = nextRun_0_bufycwoyy1(w_4);
                  if  (X60Qx_307) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_120 = (*w_4).i_0;
                        NI64 j_120 = (*w_4).j_0;
                        NI64 si_120 = IL64(1);
                        NI64 sj_120 = IL64(1);
                        NI64 last_120 = ((NI64)(k_120 + (*w_4).n_0));
                        if  (k_120 < last_120) {
                          while  (NIM_TRUE) {
                            {
                              NF64 X60Qx_308;
                              if  (xs_8[i_120]) {
                                {
                                  X60Qx_308 = 1.0;}}
                              else {
                                {
                                  X60Qx_308 = 0.0;}}
                              ;
                              NF32 X60Qx_309 = single_1_sincritmb(X60Qx_308);
                              outs_38[k_120] = X60Qx_309;
                              i_120 = ((NI64)(i_120 + si_120));
                              j_120 = ((NI64)(j_120 + sj_120));
                              k_120 = ((NI64)(k_120 + IL64(1)));}
                            if (!(k_120 < last_120)) break;}}
                        ;
                        XC2QXB4Qlx_264: ;}
                      X60Qx_307 = nextRun_0_bufycwoyy1(w_4);
                      if (!(X60Qx_307)) break;}}
                  ;
                  XC2QXB4Qlx_262: ;}}
              goto XC2QXB4Qce_258;
              XC2QXB4Qcl_259: ;
              {
                if  ((!((*w_4).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_268;}
                ;
                XC2QXB4Qcz_269: ;
                if  ((!((*w_4).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_268;}
                ;
                XC2QXB4Qct_266: ;
                {
                  {
                    NI64 k_121 = IL64(0);
                    NB8 X60Qx_310 = nextRun_0_bufycwoyy1(w_4);
                    if  (X60Qx_310) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_121 = (*w_4).i_0;
                          NI64 j_121 = (*w_4).j_0;
                          NI64 si_121 = IL64(1);
                          NI64 sj_121 = IL64(0);
                          NI64 last_121 = ((NI64)(k_121 + (*w_4).n_0));
                          if  (k_121 < last_121) {
                            while  (NIM_TRUE) {
                              {
                                NF64 X60Qx_311;
                                if  (xs_8[i_121]) {
                                  {
                                    X60Qx_311 = 1.0;}}
                                else {
                                  {
                                    X60Qx_311 = 0.0;}}
                                ;
                                NF32 X60Qx_312 = single_1_sincritmb(X60Qx_311);
                                outs_38[k_121] = X60Qx_312;
                                i_121 = ((NI64)(i_121 + si_121));
                                j_121 = ((NI64)(j_121 + sj_121));
                                k_121 = ((NI64)(k_121 + IL64(1)));}
                              if (!(k_121 < last_121)) break;}}
                          ;
                          XC2QXB4Qlx_273: ;}
                        X60Qx_310 = nextRun_0_bufycwoyy1(w_4);
                        if (!(X60Qx_310)) break;}}
                    ;
                    XC2QXB4Qlx_271: ;}}
                goto XC2QXB4Qce_267;
                XC2QXB4Qcl_268: ;
                {
                  if  ((!((*w_4).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_277;}
                  ;
                  XC2QXB4Qcz_278: ;
                  if  ((!((*w_4).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_277;}
                  ;
                  XC2QXB4Qct_275: ;
                  {
                    {
                      NI64 k_122 = IL64(0);
                      NB8 X60Qx_313 = nextRun_0_bufycwoyy1(w_4);
                      if  (X60Qx_313) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_122 = (*w_4).i_0;
                            NI64 j_122 = (*w_4).j_0;
                            NI64 si_122 = IL64(0);
                            NI64 sj_122 = IL64(1);
                            NI64 last_122 = ((NI64)(k_122 + (*w_4).n_0));
                            if  (k_122 < last_122) {
                              while  (NIM_TRUE) {
                                {
                                  NF64 X60Qx_314;
                                  if  (xs_8[i_122]) {
                                    {
                                      X60Qx_314 = 1.0;}}
                                  else {
                                    {
                                      X60Qx_314 = 0.0;}}
                                  ;
                                  NF32 X60Qx_315 = single_1_sincritmb(X60Qx_314);
                                  outs_38[k_122] = X60Qx_315;
                                  i_122 = ((NI64)(i_122 + si_122));
                                  j_122 = ((NI64)(j_122 + sj_122));
                                  k_122 = ((NI64)(k_122 + IL64(1)));}
                                if (!(k_122 < last_122)) break;}}
                            ;
                            XC2QXB4Qlx_282: ;}
                          X60Qx_313 = nextRun_0_bufycwoyy1(w_4);
                          if (!(X60Qx_313)) break;}}
                      ;
                      XC2QXB4Qlx_280: ;}}
                  goto XC2QXB4Qce_276;
                  XC2QXB4Qcl_277: ;
                  {
                    {
                      NI64 k_123 = IL64(0);
                      NB8 X60Qx_316 = nextRun_0_bufycwoyy1(w_4);
                      if  (X60Qx_316) {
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
                                  NF64 X60Qx_317;
                                  if  (xs_8[i_123]) {
                                    {
                                      X60Qx_317 = 1.0;}}
                                  else {
                                    {
                                      X60Qx_317 = 0.0;}}
                                  ;
                                  NF32 X60Qx_318 = single_1_sincritmb(X60Qx_317);
                                  outs_38[k_123] = X60Qx_318;
                                  i_123 = ((NI64)(i_123 + si_123));
                                  j_123 = ((NI64)(j_123 + sj_123));
                                  k_123 = ((NI64)(k_123 + IL64(1)));}
                                if (!(k_123 < last_123)) break;}}
                            ;
                            XC2QXB4Qlx_287: ;}
                          X60Qx_316 = nextRun_0_bufycwoyy1(w_4);
                          if (!(X60Qx_316)) break;}}
                      ;
                      XC2QXB4Qlx_285: ;}}
                  XC2QXB4Qce_276: ;}
                XC2QXB4Qce_267: ;}
              XC2QXB4Qce_258: ;}}
          break;
          case IL64(10):
          {
            {
              NF64* outs_39;
              {
                {
                  outs_39 = (*(&(*o_4).d_00.f64_0)).first_0;
                  returnLabelX60Qh_432: ;}}
              NI64 outlen_39;
              {
                {
                  outlen_39 = (*(&(*o_4).d_00.f64_0)).count_0;
                  returnLabelX60Qh_435: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_9 = checkWalk_0_bufycwoyy1((&(*w_4)), n_0, n_0, outlen_39);
              if  (X60QcanRaise_9) {
                return X60QcanRaise_9;}
              ;
              if  ((!((*w_4).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_291;}
              ;
              XC2QXB4Qcz_292: ;
              if  ((!((*w_4).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_291;}
              ;
              XC2QXB4Qct_289: ;
              {
                {
                  NI64 k_124 = IL64(0);
                  NB8 X60Qx_319 = nextRun_0_bufycwoyy1(w_4);
                  if  (X60Qx_319) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_124 = (*w_4).i_0;
                        NI64 j_124 = (*w_4).j_0;
                        NI64 si_124 = IL64(1);
                        NI64 sj_124 = IL64(1);
                        NI64 last_124 = ((NI64)(k_124 + (*w_4).n_0));
                        if  (k_124 < last_124) {
                          while  (NIM_TRUE) {
                            {
                              NF64 X60Qx_320;
                              if  (xs_8[i_124]) {
                                {
                                  X60Qx_320 = 1.0;}}
                              else {
                                {
                                  X60Qx_320 = 0.0;}}
                              ;
                              outs_39[k_124] = X60Qx_320;
                              i_124 = ((NI64)(i_124 + si_124));
                              j_124 = ((NI64)(j_124 + sj_124));
                              k_124 = ((NI64)(k_124 + IL64(1)));}
                            if (!(k_124 < last_124)) break;}}
                        ;
                        XC2QXB4Qlx_296: ;}
                      X60Qx_319 = nextRun_0_bufycwoyy1(w_4);
                      if (!(X60Qx_319)) break;}}
                  ;
                  XC2QXB4Qlx_294: ;}}
              goto XC2QXB4Qce_290;
              XC2QXB4Qcl_291: ;
              {
                if  ((!((*w_4).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_300;}
                ;
                XC2QXB4Qcz_301: ;
                if  ((!((*w_4).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_300;}
                ;
                XC2QXB4Qct_298: ;
                {
                  {
                    NI64 k_125 = IL64(0);
                    NB8 X60Qx_321 = nextRun_0_bufycwoyy1(w_4);
                    if  (X60Qx_321) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_125 = (*w_4).i_0;
                          NI64 j_125 = (*w_4).j_0;
                          NI64 si_125 = IL64(1);
                          NI64 sj_125 = IL64(0);
                          NI64 last_125 = ((NI64)(k_125 + (*w_4).n_0));
                          if  (k_125 < last_125) {
                            while  (NIM_TRUE) {
                              {
                                NF64 X60Qx_322;
                                if  (xs_8[i_125]) {
                                  {
                                    X60Qx_322 = 1.0;}}
                                else {
                                  {
                                    X60Qx_322 = 0.0;}}
                                ;
                                outs_39[k_125] = X60Qx_322;
                                i_125 = ((NI64)(i_125 + si_125));
                                j_125 = ((NI64)(j_125 + sj_125));
                                k_125 = ((NI64)(k_125 + IL64(1)));}
                              if (!(k_125 < last_125)) break;}}
                          ;
                          XC2QXB4Qlx_305: ;}
                        X60Qx_321 = nextRun_0_bufycwoyy1(w_4);
                        if (!(X60Qx_321)) break;}}
                    ;
                    XC2QXB4Qlx_303: ;}}
                goto XC2QXB4Qce_299;
                XC2QXB4Qcl_300: ;
                {
                  if  ((!((*w_4).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_309;}
                  ;
                  XC2QXB4Qcz_310: ;
                  if  ((!((*w_4).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_309;}
                  ;
                  XC2QXB4Qct_307: ;
                  {
                    {
                      NI64 k_126 = IL64(0);
                      NB8 X60Qx_323 = nextRun_0_bufycwoyy1(w_4);
                      if  (X60Qx_323) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_126 = (*w_4).i_0;
                            NI64 j_126 = (*w_4).j_0;
                            NI64 si_126 = IL64(0);
                            NI64 sj_126 = IL64(1);
                            NI64 last_126 = ((NI64)(k_126 + (*w_4).n_0));
                            if  (k_126 < last_126) {
                              while  (NIM_TRUE) {
                                {
                                  NF64 X60Qx_324;
                                  if  (xs_8[i_126]) {
                                    {
                                      X60Qx_324 = 1.0;}}
                                  else {
                                    {
                                      X60Qx_324 = 0.0;}}
                                  ;
                                  outs_39[k_126] = X60Qx_324;
                                  i_126 = ((NI64)(i_126 + si_126));
                                  j_126 = ((NI64)(j_126 + sj_126));
                                  k_126 = ((NI64)(k_126 + IL64(1)));}
                                if (!(k_126 < last_126)) break;}}
                            ;
                            XC2QXB4Qlx_314: ;}
                          X60Qx_323 = nextRun_0_bufycwoyy1(w_4);
                          if (!(X60Qx_323)) break;}}
                      ;
                      XC2QXB4Qlx_312: ;}}
                  goto XC2QXB4Qce_308;
                  XC2QXB4Qcl_309: ;
                  {
                    {
                      NI64 k_127 = IL64(0);
                      NB8 X60Qx_325 = nextRun_0_bufycwoyy1(w_4);
                      if  (X60Qx_325) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_127 = (*w_4).i_0;
                            NI64 j_127 = (*w_4).j_0;
                            NI64 si_127 = (*w_4).si_0;
                            NI64 sj_127 = (*w_4).sj_0;
                            NI64 last_127 = ((NI64)(k_127 + (*w_4).n_0));
                            if  (k_127 < last_127) {
                              while  (NIM_TRUE) {
                                {
                                  NF64 X60Qx_326;
                                  if  (xs_8[i_127]) {
                                    {
                                      X60Qx_326 = 1.0;}}
                                  else {
                                    {
                                      X60Qx_326 = 0.0;}}
                                  ;
                                  outs_39[k_127] = X60Qx_326;
                                  i_127 = ((NI64)(i_127 + si_127));
                                  j_127 = ((NI64)(j_127 + sj_127));
                                  k_127 = ((NI64)(k_127 + IL64(1)));}
                                if (!(k_127 < last_127)) break;}}
                            ;
                            XC2QXB4Qlx_319: ;}
                          X60Qx_325 = nextRun_0_bufycwoyy1(w_4);
                          if (!(X60Qx_325)) break;}}
                      ;
                      XC2QXB4Qlx_317: ;}}
                  XC2QXB4Qce_308: ;}
                XC2QXB4Qce_299: ;}
              XC2QXB4Qce_290: ;}}
          break;
          default:
          {
            {
              }}
          break;}}}
    break;
    case IL64(0):
    case IL64(4):
    {
      {
        }}
    break;}
  return IL64(0);}
ErrorCode_0_sysvq0asl signedToBool_0_casgqvlte(Walk_0_bufycwoyy1* w_5, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* x_5, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* o_5){
  NB8* answers_1;
  {
    {
      answers_1 = (*(&(*o_5).d_00.b_0)).first_0;
      returnLabelX60Qh_438: ;}}
  switch ((*x_5).d_00.dtype_0){
    case IL64(1):
    {
      {
        NI8* xs_9;
        {
          {
            xs_9 = (*(&(*x_5).d_00.i8_0)).first_0;
            returnLabelX60Qh_441: ;}}
        NI8* ys_8;
        {
          {
            ys_8 = (*(&(*x_5).d_00.i8_0)).first_0;
            returnLabelX60Qh_444: ;}}
        NI8* os_0;
        {
          {
            os_0 = (*(&(*x_5).d_00.i8_0)).first_0;
            returnLabelX60Qh_447: ;}}
        NI64 xlen_8;
        {
          {
            xlen_8 = (*(&(*x_5).d_00.i8_0)).count_0;
            returnLabelX60Qh_450: ;}}
        NI64 ylen_8;
        {
          {
            ylen_8 = (*(&(*x_5).d_00.i8_0)).count_0;
            returnLabelX60Qh_453: ;}}
        NI64 olen_8;
        {
          {
            olen_8 = (*(&(*x_5).d_00.i8_0)).count_0;
            returnLabelX60Qh_456: ;}}
        NI64 X60Qx_327;
        {
          {
            X60Qx_327 = (*(&(*o_5).d_00.b_0)).count_0;
            returnLabelX60Qh_459: ;}}
        ErrorCode_0_sysvq0asl X60QcanRaise_0 = checkWalk_0_bufycwoyy1((&(*w_5)), xlen_8, ylen_8, X60Qx_327);
        if  (X60QcanRaise_0) {
          return X60QcanRaise_0;}
        ;
        if  ((!((*w_5).si_0 == IL64(1)))) {
          goto XC2QXB4Qcl_3;}
        ;
        XC2QXB4Qcz_4: ;
        if  ((!((*w_5).sj_0 == IL64(1)))) {
          goto XC2QXB4Qcl_3;}
        ;
        XC2QXB4Qct_1: ;
        {
          {
            NI64 k_128 = IL64(0);
            NB8 X60Qx_328 = nextRun_0_bufycwoyy1(w_5);
            if  (X60Qx_328) {
              while  (NIM_TRUE) {
                {
                  NI64 i_128 = (*w_5).i_0;
                  NI64 j_128 = (*w_5).j_0;
                  NI64 si_128 = IL64(1);
                  NI64 sj_128 = IL64(1);
                  NI64 last_128 = ((NI64)(k_128 + (*w_5).n_0));
                  if  (k_128 < last_128) {
                    while  (NIM_TRUE) {
                      {
                        answers_1[k_128] = (!(xs_9[i_128] == ((NI8)IL64(0))));
                        i_128 = ((NI64)(i_128 + si_128));
                        j_128 = ((NI64)(j_128 + sj_128));
                        k_128 = ((NI64)(k_128 + IL64(1)));}
                      if (!(k_128 < last_128)) break;}}
                  ;
                  XC2QXB4Qlx_8: ;}
                X60Qx_328 = nextRun_0_bufycwoyy1(w_5);
                if (!(X60Qx_328)) break;}}
            ;
            XC2QXB4Qlx_6: ;}}
        goto XC2QXB4Qce_2;
        XC2QXB4Qcl_3: ;
        {
          if  ((!((*w_5).si_0 == IL64(1)))) {
            goto XC2QXB4Qcl_12;}
          ;
          XC2QXB4Qcz_13: ;
          if  ((!((*w_5).sj_0 == IL64(0)))) {
            goto XC2QXB4Qcl_12;}
          ;
          XC2QXB4Qct_10: ;
          {
            {
              NI64 k_129 = IL64(0);
              NB8 X60Qx_329 = nextRun_0_bufycwoyy1(w_5);
              if  (X60Qx_329) {
                while  (NIM_TRUE) {
                  {
                    NI64 i_129 = (*w_5).i_0;
                    NI64 j_129 = (*w_5).j_0;
                    NI64 si_129 = IL64(1);
                    NI64 sj_129 = IL64(0);
                    NI64 last_129 = ((NI64)(k_129 + (*w_5).n_0));
                    if  (k_129 < last_129) {
                      while  (NIM_TRUE) {
                        {
                          answers_1[k_129] = (!(xs_9[i_129] == ((NI8)IL64(0))));
                          i_129 = ((NI64)(i_129 + si_129));
                          j_129 = ((NI64)(j_129 + sj_129));
                          k_129 = ((NI64)(k_129 + IL64(1)));}
                        if (!(k_129 < last_129)) break;}}
                    ;
                    XC2QXB4Qlx_17: ;}
                  X60Qx_329 = nextRun_0_bufycwoyy1(w_5);
                  if (!(X60Qx_329)) break;}}
              ;
              XC2QXB4Qlx_15: ;}}
          goto XC2QXB4Qce_11;
          XC2QXB4Qcl_12: ;
          {
            if  ((!((*w_5).si_0 == IL64(0)))) {
              goto XC2QXB4Qcl_21;}
            ;
            XC2QXB4Qcz_22: ;
            if  ((!((*w_5).sj_0 == IL64(1)))) {
              goto XC2QXB4Qcl_21;}
            ;
            XC2QXB4Qct_19: ;
            {
              {
                NI64 k_130 = IL64(0);
                NB8 X60Qx_330 = nextRun_0_bufycwoyy1(w_5);
                if  (X60Qx_330) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_130 = (*w_5).i_0;
                      NI64 j_130 = (*w_5).j_0;
                      NI64 si_130 = IL64(0);
                      NI64 sj_130 = IL64(1);
                      NI64 last_130 = ((NI64)(k_130 + (*w_5).n_0));
                      if  (k_130 < last_130) {
                        while  (NIM_TRUE) {
                          {
                            answers_1[k_130] = (!(xs_9[i_130] == ((NI8)IL64(0))));
                            i_130 = ((NI64)(i_130 + si_130));
                            j_130 = ((NI64)(j_130 + sj_130));
                            k_130 = ((NI64)(k_130 + IL64(1)));}
                          if (!(k_130 < last_130)) break;}}
                      ;
                      XC2QXB4Qlx_26: ;}
                    X60Qx_330 = nextRun_0_bufycwoyy1(w_5);
                    if (!(X60Qx_330)) break;}}
                ;
                XC2QXB4Qlx_24: ;}}
            goto XC2QXB4Qce_20;
            XC2QXB4Qcl_21: ;
            {
              {
                NI64 k_131 = IL64(0);
                NB8 X60Qx_331 = nextRun_0_bufycwoyy1(w_5);
                if  (X60Qx_331) {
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
                            answers_1[k_131] = (!(xs_9[i_131] == ((NI8)IL64(0))));
                            i_131 = ((NI64)(i_131 + si_131));
                            j_131 = ((NI64)(j_131 + sj_131));
                            k_131 = ((NI64)(k_131 + IL64(1)));}
                          if (!(k_131 < last_131)) break;}}
                      ;
                      XC2QXB4Qlx_31: ;}
                    X60Qx_331 = nextRun_0_bufycwoyy1(w_5);
                    if (!(X60Qx_331)) break;}}
                ;
                XC2QXB4Qlx_29: ;}}
            XC2QXB4Qce_20: ;}
          XC2QXB4Qce_11: ;}
        XC2QXB4Qce_2: ;}}
    break;
    case IL64(2):
    {
      {
        NI16* xs_10;
        {
          {
            xs_10 = (*(&(*x_5).d_00.i16_0)).first_0;
            returnLabelX60Qh_462: ;}}
        NI16* ys_9;
        {
          {
            ys_9 = (*(&(*x_5).d_00.i16_0)).first_0;
            returnLabelX60Qh_465: ;}}
        NI16* os_1;
        {
          {
            os_1 = (*(&(*x_5).d_00.i16_0)).first_0;
            returnLabelX60Qh_468: ;}}
        NI64 xlen_9;
        {
          {
            xlen_9 = (*(&(*x_5).d_00.i16_0)).count_0;
            returnLabelX60Qh_471: ;}}
        NI64 ylen_9;
        {
          {
            ylen_9 = (*(&(*x_5).d_00.i16_0)).count_0;
            returnLabelX60Qh_474: ;}}
        NI64 olen_9;
        {
          {
            olen_9 = (*(&(*x_5).d_00.i16_0)).count_0;
            returnLabelX60Qh_477: ;}}
        NI64 X60Qx_332;
        {
          {
            X60Qx_332 = (*(&(*o_5).d_00.b_0)).count_0;
            returnLabelX60Qh_480: ;}}
        ErrorCode_0_sysvq0asl X60QcanRaise_1 = checkWalk_0_bufycwoyy1((&(*w_5)), xlen_9, ylen_9, X60Qx_332);
        if  (X60QcanRaise_1) {
          return X60QcanRaise_1;}
        ;
        if  ((!((*w_5).si_0 == IL64(1)))) {
          goto XC2QXB4Qcl_35;}
        ;
        XC2QXB4Qcz_36: ;
        if  ((!((*w_5).sj_0 == IL64(1)))) {
          goto XC2QXB4Qcl_35;}
        ;
        XC2QXB4Qct_33: ;
        {
          {
            NI64 k_132 = IL64(0);
            NB8 X60Qx_333 = nextRun_0_bufycwoyy1(w_5);
            if  (X60Qx_333) {
              while  (NIM_TRUE) {
                {
                  NI64 i_132 = (*w_5).i_0;
                  NI64 j_132 = (*w_5).j_0;
                  NI64 si_132 = IL64(1);
                  NI64 sj_132 = IL64(1);
                  NI64 last_132 = ((NI64)(k_132 + (*w_5).n_0));
                  if  (k_132 < last_132) {
                    while  (NIM_TRUE) {
                      {
                        answers_1[k_132] = (!(xs_10[i_132] == ((NI16)IL64(0))));
                        i_132 = ((NI64)(i_132 + si_132));
                        j_132 = ((NI64)(j_132 + sj_132));
                        k_132 = ((NI64)(k_132 + IL64(1)));}
                      if (!(k_132 < last_132)) break;}}
                  ;
                  XC2QXB4Qlx_40: ;}
                X60Qx_333 = nextRun_0_bufycwoyy1(w_5);
                if (!(X60Qx_333)) break;}}
            ;
            XC2QXB4Qlx_38: ;}}
        goto XC2QXB4Qce_34;
        XC2QXB4Qcl_35: ;
        {
          if  ((!((*w_5).si_0 == IL64(1)))) {
            goto XC2QXB4Qcl_44;}
          ;
          XC2QXB4Qcz_45: ;
          if  ((!((*w_5).sj_0 == IL64(0)))) {
            goto XC2QXB4Qcl_44;}
          ;
          XC2QXB4Qct_42: ;
          {
            {
              NI64 k_133 = IL64(0);
              NB8 X60Qx_334 = nextRun_0_bufycwoyy1(w_5);
              if  (X60Qx_334) {
                while  (NIM_TRUE) {
                  {
                    NI64 i_133 = (*w_5).i_0;
                    NI64 j_133 = (*w_5).j_0;
                    NI64 si_133 = IL64(1);
                    NI64 sj_133 = IL64(0);
                    NI64 last_133 = ((NI64)(k_133 + (*w_5).n_0));
                    if  (k_133 < last_133) {
                      while  (NIM_TRUE) {
                        {
                          answers_1[k_133] = (!(xs_10[i_133] == ((NI16)IL64(0))));
                          i_133 = ((NI64)(i_133 + si_133));
                          j_133 = ((NI64)(j_133 + sj_133));
                          k_133 = ((NI64)(k_133 + IL64(1)));}
                        if (!(k_133 < last_133)) break;}}
                    ;
                    XC2QXB4Qlx_49: ;}
                  X60Qx_334 = nextRun_0_bufycwoyy1(w_5);
                  if (!(X60Qx_334)) break;}}
              ;
              XC2QXB4Qlx_47: ;}}
          goto XC2QXB4Qce_43;
          XC2QXB4Qcl_44: ;
          {
            if  ((!((*w_5).si_0 == IL64(0)))) {
              goto XC2QXB4Qcl_53;}
            ;
            XC2QXB4Qcz_54: ;
            if  ((!((*w_5).sj_0 == IL64(1)))) {
              goto XC2QXB4Qcl_53;}
            ;
            XC2QXB4Qct_51: ;
            {
              {
                NI64 k_134 = IL64(0);
                NB8 X60Qx_335 = nextRun_0_bufycwoyy1(w_5);
                if  (X60Qx_335) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_134 = (*w_5).i_0;
                      NI64 j_134 = (*w_5).j_0;
                      NI64 si_134 = IL64(0);
                      NI64 sj_134 = IL64(1);
                      NI64 last_134 = ((NI64)(k_134 + (*w_5).n_0));
                      if  (k_134 < last_134) {
                        while  (NIM_TRUE) {
                          {
                            answers_1[k_134] = (!(xs_10[i_134] == ((NI16)IL64(0))));
                            i_134 = ((NI64)(i_134 + si_134));
                            j_134 = ((NI64)(j_134 + sj_134));
                            k_134 = ((NI64)(k_134 + IL64(1)));}
                          if (!(k_134 < last_134)) break;}}
                      ;
                      XC2QXB4Qlx_58: ;}
                    X60Qx_335 = nextRun_0_bufycwoyy1(w_5);
                    if (!(X60Qx_335)) break;}}
                ;
                XC2QXB4Qlx_56: ;}}
            goto XC2QXB4Qce_52;
            XC2QXB4Qcl_53: ;
            {
              {
                NI64 k_135 = IL64(0);
                NB8 X60Qx_336 = nextRun_0_bufycwoyy1(w_5);
                if  (X60Qx_336) {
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
                            answers_1[k_135] = (!(xs_10[i_135] == ((NI16)IL64(0))));
                            i_135 = ((NI64)(i_135 + si_135));
                            j_135 = ((NI64)(j_135 + sj_135));
                            k_135 = ((NI64)(k_135 + IL64(1)));}
                          if (!(k_135 < last_135)) break;}}
                      ;
                      XC2QXB4Qlx_63: ;}
                    X60Qx_336 = nextRun_0_bufycwoyy1(w_5);
                    if (!(X60Qx_336)) break;}}
                ;
                XC2QXB4Qlx_61: ;}}
            XC2QXB4Qce_52: ;}
          XC2QXB4Qce_43: ;}
        XC2QXB4Qce_34: ;}}
    break;
    case IL64(3):
    {
      {
        NI32* xs_11;
        {
          {
            xs_11 = (*(&(*x_5).d_00.i32_0)).first_0;
            returnLabelX60Qh_483: ;}}
        NI32* ys_10;
        {
          {
            ys_10 = (*(&(*x_5).d_00.i32_0)).first_0;
            returnLabelX60Qh_486: ;}}
        NI32* os_2;
        {
          {
            os_2 = (*(&(*x_5).d_00.i32_0)).first_0;
            returnLabelX60Qh_489: ;}}
        NI64 xlen_10;
        {
          {
            xlen_10 = (*(&(*x_5).d_00.i32_0)).count_0;
            returnLabelX60Qh_492: ;}}
        NI64 ylen_10;
        {
          {
            ylen_10 = (*(&(*x_5).d_00.i32_0)).count_0;
            returnLabelX60Qh_495: ;}}
        NI64 olen_10;
        {
          {
            olen_10 = (*(&(*x_5).d_00.i32_0)).count_0;
            returnLabelX60Qh_498: ;}}
        NI64 X60Qx_337;
        {
          {
            X60Qx_337 = (*(&(*o_5).d_00.b_0)).count_0;
            returnLabelX60Qh_501: ;}}
        ErrorCode_0_sysvq0asl X60QcanRaise_2 = checkWalk_0_bufycwoyy1((&(*w_5)), xlen_10, ylen_10, X60Qx_337);
        if  (X60QcanRaise_2) {
          return X60QcanRaise_2;}
        ;
        if  ((!((*w_5).si_0 == IL64(1)))) {
          goto XC2QXB4Qcl_67;}
        ;
        XC2QXB4Qcz_68: ;
        if  ((!((*w_5).sj_0 == IL64(1)))) {
          goto XC2QXB4Qcl_67;}
        ;
        XC2QXB4Qct_65: ;
        {
          {
            NI64 k_136 = IL64(0);
            NB8 X60Qx_338 = nextRun_0_bufycwoyy1(w_5);
            if  (X60Qx_338) {
              while  (NIM_TRUE) {
                {
                  NI64 i_136 = (*w_5).i_0;
                  NI64 j_136 = (*w_5).j_0;
                  NI64 si_136 = IL64(1);
                  NI64 sj_136 = IL64(1);
                  NI64 last_136 = ((NI64)(k_136 + (*w_5).n_0));
                  if  (k_136 < last_136) {
                    while  (NIM_TRUE) {
                      {
                        answers_1[k_136] = (!(xs_11[i_136] == ((NI32)IL64(0))));
                        i_136 = ((NI64)(i_136 + si_136));
                        j_136 = ((NI64)(j_136 + sj_136));
                        k_136 = ((NI64)(k_136 + IL64(1)));}
                      if (!(k_136 < last_136)) break;}}
                  ;
                  XC2QXB4Qlx_72: ;}
                X60Qx_338 = nextRun_0_bufycwoyy1(w_5);
                if (!(X60Qx_338)) break;}}
            ;
            XC2QXB4Qlx_70: ;}}
        goto XC2QXB4Qce_66;
        XC2QXB4Qcl_67: ;
        {
          if  ((!((*w_5).si_0 == IL64(1)))) {
            goto XC2QXB4Qcl_76;}
          ;
          XC2QXB4Qcz_77: ;
          if  ((!((*w_5).sj_0 == IL64(0)))) {
            goto XC2QXB4Qcl_76;}
          ;
          XC2QXB4Qct_74: ;
          {
            {
              NI64 k_137 = IL64(0);
              NB8 X60Qx_339 = nextRun_0_bufycwoyy1(w_5);
              if  (X60Qx_339) {
                while  (NIM_TRUE) {
                  {
                    NI64 i_137 = (*w_5).i_0;
                    NI64 j_137 = (*w_5).j_0;
                    NI64 si_137 = IL64(1);
                    NI64 sj_137 = IL64(0);
                    NI64 last_137 = ((NI64)(k_137 + (*w_5).n_0));
                    if  (k_137 < last_137) {
                      while  (NIM_TRUE) {
                        {
                          answers_1[k_137] = (!(xs_11[i_137] == ((NI32)IL64(0))));
                          i_137 = ((NI64)(i_137 + si_137));
                          j_137 = ((NI64)(j_137 + sj_137));
                          k_137 = ((NI64)(k_137 + IL64(1)));}
                        if (!(k_137 < last_137)) break;}}
                    ;
                    XC2QXB4Qlx_81: ;}
                  X60Qx_339 = nextRun_0_bufycwoyy1(w_5);
                  if (!(X60Qx_339)) break;}}
              ;
              XC2QXB4Qlx_79: ;}}
          goto XC2QXB4Qce_75;
          XC2QXB4Qcl_76: ;
          {
            if  ((!((*w_5).si_0 == IL64(0)))) {
              goto XC2QXB4Qcl_85;}
            ;
            XC2QXB4Qcz_86: ;
            if  ((!((*w_5).sj_0 == IL64(1)))) {
              goto XC2QXB4Qcl_85;}
            ;
            XC2QXB4Qct_83: ;
            {
              {
                NI64 k_138 = IL64(0);
                NB8 X60Qx_340 = nextRun_0_bufycwoyy1(w_5);
                if  (X60Qx_340) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_138 = (*w_5).i_0;
                      NI64 j_138 = (*w_5).j_0;
                      NI64 si_138 = IL64(0);
                      NI64 sj_138 = IL64(1);
                      NI64 last_138 = ((NI64)(k_138 + (*w_5).n_0));
                      if  (k_138 < last_138) {
                        while  (NIM_TRUE) {
                          {
                            answers_1[k_138] = (!(xs_11[i_138] == ((NI32)IL64(0))));
                            i_138 = ((NI64)(i_138 + si_138));
                            j_138 = ((NI64)(j_138 + sj_138));
                            k_138 = ((NI64)(k_138 + IL64(1)));}
                          if (!(k_138 < last_138)) break;}}
                      ;
                      XC2QXB4Qlx_90: ;}
                    X60Qx_340 = nextRun_0_bufycwoyy1(w_5);
                    if (!(X60Qx_340)) break;}}
                ;
                XC2QXB4Qlx_88: ;}}
            goto XC2QXB4Qce_84;
            XC2QXB4Qcl_85: ;
            {
              {
                NI64 k_139 = IL64(0);
                NB8 X60Qx_341 = nextRun_0_bufycwoyy1(w_5);
                if  (X60Qx_341) {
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
                            answers_1[k_139] = (!(xs_11[i_139] == ((NI32)IL64(0))));
                            i_139 = ((NI64)(i_139 + si_139));
                            j_139 = ((NI64)(j_139 + sj_139));
                            k_139 = ((NI64)(k_139 + IL64(1)));}
                          if (!(k_139 < last_139)) break;}}
                      ;
                      XC2QXB4Qlx_95: ;}
                    X60Qx_341 = nextRun_0_bufycwoyy1(w_5);
                    if (!(X60Qx_341)) break;}}
                ;
                XC2QXB4Qlx_93: ;}}
            XC2QXB4Qce_84: ;}
          XC2QXB4Qce_75: ;}
        XC2QXB4Qce_66: ;}}
    break;
    case IL64(4):
    {
      {
        NI64* xs_12;
        {
          {
            xs_12 = (*(&(*x_5).d_00.i64_0)).first_0;
            returnLabelX60Qh_504: ;}}
        NI64* ys_11;
        {
          {
            ys_11 = (*(&(*x_5).d_00.i64_0)).first_0;
            returnLabelX60Qh_507: ;}}
        NI64* os_3;
        {
          {
            os_3 = (*(&(*x_5).d_00.i64_0)).first_0;
            returnLabelX60Qh_510: ;}}
        NI64 xlen_11;
        {
          {
            xlen_11 = (*(&(*x_5).d_00.i64_0)).count_0;
            returnLabelX60Qh_513: ;}}
        NI64 ylen_11;
        {
          {
            ylen_11 = (*(&(*x_5).d_00.i64_0)).count_0;
            returnLabelX60Qh_516: ;}}
        NI64 olen_11;
        {
          {
            olen_11 = (*(&(*x_5).d_00.i64_0)).count_0;
            returnLabelX60Qh_519: ;}}
        NI64 X60Qx_342;
        {
          {
            X60Qx_342 = (*(&(*o_5).d_00.b_0)).count_0;
            returnLabelX60Qh_522: ;}}
        ErrorCode_0_sysvq0asl X60QcanRaise_3 = checkWalk_0_bufycwoyy1((&(*w_5)), xlen_11, ylen_11, X60Qx_342);
        if  (X60QcanRaise_3) {
          return X60QcanRaise_3;}
        ;
        if  ((!((*w_5).si_0 == IL64(1)))) {
          goto XC2QXB4Qcl_99;}
        ;
        XC2QXB4Qcz_100: ;
        if  ((!((*w_5).sj_0 == IL64(1)))) {
          goto XC2QXB4Qcl_99;}
        ;
        XC2QXB4Qct_97: ;
        {
          {
            NI64 k_140 = IL64(0);
            NB8 X60Qx_343 = nextRun_0_bufycwoyy1(w_5);
            if  (X60Qx_343) {
              while  (NIM_TRUE) {
                {
                  NI64 i_140 = (*w_5).i_0;
                  NI64 j_140 = (*w_5).j_0;
                  NI64 si_140 = IL64(1);
                  NI64 sj_140 = IL64(1);
                  NI64 last_140 = ((NI64)(k_140 + (*w_5).n_0));
                  if  (k_140 < last_140) {
                    while  (NIM_TRUE) {
                      {
                        answers_1[k_140] = (!(xs_12[i_140] == ((NI64)IL64(0))));
                        i_140 = ((NI64)(i_140 + si_140));
                        j_140 = ((NI64)(j_140 + sj_140));
                        k_140 = ((NI64)(k_140 + IL64(1)));}
                      if (!(k_140 < last_140)) break;}}
                  ;
                  XC2QXB4Qlx_104: ;}
                X60Qx_343 = nextRun_0_bufycwoyy1(w_5);
                if (!(X60Qx_343)) break;}}
            ;
            XC2QXB4Qlx_102: ;}}
        goto XC2QXB4Qce_98;
        XC2QXB4Qcl_99: ;
        {
          if  ((!((*w_5).si_0 == IL64(1)))) {
            goto XC2QXB4Qcl_108;}
          ;
          XC2QXB4Qcz_109: ;
          if  ((!((*w_5).sj_0 == IL64(0)))) {
            goto XC2QXB4Qcl_108;}
          ;
          XC2QXB4Qct_106: ;
          {
            {
              NI64 k_141 = IL64(0);
              NB8 X60Qx_344 = nextRun_0_bufycwoyy1(w_5);
              if  (X60Qx_344) {
                while  (NIM_TRUE) {
                  {
                    NI64 i_141 = (*w_5).i_0;
                    NI64 j_141 = (*w_5).j_0;
                    NI64 si_141 = IL64(1);
                    NI64 sj_141 = IL64(0);
                    NI64 last_141 = ((NI64)(k_141 + (*w_5).n_0));
                    if  (k_141 < last_141) {
                      while  (NIM_TRUE) {
                        {
                          answers_1[k_141] = (!(xs_12[i_141] == ((NI64)IL64(0))));
                          i_141 = ((NI64)(i_141 + si_141));
                          j_141 = ((NI64)(j_141 + sj_141));
                          k_141 = ((NI64)(k_141 + IL64(1)));}
                        if (!(k_141 < last_141)) break;}}
                    ;
                    XC2QXB4Qlx_113: ;}
                  X60Qx_344 = nextRun_0_bufycwoyy1(w_5);
                  if (!(X60Qx_344)) break;}}
              ;
              XC2QXB4Qlx_111: ;}}
          goto XC2QXB4Qce_107;
          XC2QXB4Qcl_108: ;
          {
            if  ((!((*w_5).si_0 == IL64(0)))) {
              goto XC2QXB4Qcl_117;}
            ;
            XC2QXB4Qcz_118: ;
            if  ((!((*w_5).sj_0 == IL64(1)))) {
              goto XC2QXB4Qcl_117;}
            ;
            XC2QXB4Qct_115: ;
            {
              {
                NI64 k_142 = IL64(0);
                NB8 X60Qx_345 = nextRun_0_bufycwoyy1(w_5);
                if  (X60Qx_345) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_142 = (*w_5).i_0;
                      NI64 j_142 = (*w_5).j_0;
                      NI64 si_142 = IL64(0);
                      NI64 sj_142 = IL64(1);
                      NI64 last_142 = ((NI64)(k_142 + (*w_5).n_0));
                      if  (k_142 < last_142) {
                        while  (NIM_TRUE) {
                          {
                            answers_1[k_142] = (!(xs_12[i_142] == ((NI64)IL64(0))));
                            i_142 = ((NI64)(i_142 + si_142));
                            j_142 = ((NI64)(j_142 + sj_142));
                            k_142 = ((NI64)(k_142 + IL64(1)));}
                          if (!(k_142 < last_142)) break;}}
                      ;
                      XC2QXB4Qlx_122: ;}
                    X60Qx_345 = nextRun_0_bufycwoyy1(w_5);
                    if (!(X60Qx_345)) break;}}
                ;
                XC2QXB4Qlx_120: ;}}
            goto XC2QXB4Qce_116;
            XC2QXB4Qcl_117: ;
            {
              {
                NI64 k_143 = IL64(0);
                NB8 X60Qx_346 = nextRun_0_bufycwoyy1(w_5);
                if  (X60Qx_346) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_143 = (*w_5).i_0;
                      NI64 j_143 = (*w_5).j_0;
                      NI64 si_143 = (*w_5).si_0;
                      NI64 sj_143 = (*w_5).sj_0;
                      NI64 last_143 = ((NI64)(k_143 + (*w_5).n_0));
                      if  (k_143 < last_143) {
                        while  (NIM_TRUE) {
                          {
                            answers_1[k_143] = (!(xs_12[i_143] == ((NI64)IL64(0))));
                            i_143 = ((NI64)(i_143 + si_143));
                            j_143 = ((NI64)(j_143 + sj_143));
                            k_143 = ((NI64)(k_143 + IL64(1)));}
                          if (!(k_143 < last_143)) break;}}
                      ;
                      XC2QXB4Qlx_127: ;}
                    X60Qx_346 = nextRun_0_bufycwoyy1(w_5);
                    if (!(X60Qx_346)) break;}}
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
    break;}
  return IL64(0);}
ErrorCode_0_sysvq0asl signedToSigned_0_casgqvlte(Walk_0_bufycwoyy1* w_6, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* x_6, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* o_6){
  switch ((*x_6).d_00.dtype_0){
    case IL64(1):
    {
      {
        NI8* xs_13;
        {
          {
            xs_13 = (*(&(*x_6).d_00.i8_0)).first_0;
            returnLabelX60Qh_525: ;}}
        NI8* ys_12;
        {
          {
            ys_12 = (*(&(*x_6).d_00.i8_0)).first_0;
            returnLabelX60Qh_528: ;}}
        NI8* os_4;
        {
          {
            os_4 = (*(&(*x_6).d_00.i8_0)).first_0;
            returnLabelX60Qh_531: ;}}
        NI64 xlen_12;
        {
          {
            xlen_12 = (*(&(*x_6).d_00.i8_0)).count_0;
            returnLabelX60Qh_534: ;}}
        NI64 ylen_12;
        {
          {
            ylen_12 = (*(&(*x_6).d_00.i8_0)).count_0;
            returnLabelX60Qh_537: ;}}
        NI64 olen_12;
        {
          {
            olen_12 = (*(&(*x_6).d_00.i8_0)).count_0;
            returnLabelX60Qh_540: ;}}
        switch ((*o_6).d_00.dtype_0){
          case IL64(1):
          {
            {
              NI8* outs_44;
              {
                {
                  outs_44 = (*(&(*o_6).d_00.i8_0)).first_0;
                  returnLabelX60Qh_543: ;}}
              NI64 outlen_44;
              {
                {
                  outlen_44 = (*(&(*o_6).d_00.i8_0)).count_0;
                  returnLabelX60Qh_546: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_0 = checkWalk_0_bufycwoyy1((&(*w_6)), xlen_12, ylen_12, outlen_44);
              if  (X60QcanRaise_0) {
                return X60QcanRaise_0;}
              ;
              if  ((!((*w_6).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_3;}
              ;
              XC2QXB4Qcz_4: ;
              if  ((!((*w_6).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_3;}
              ;
              XC2QXB4Qct_1: ;
              {
                {
                  NI64 k_144 = IL64(0);
                  NB8 X60Qx_347 = nextRun_0_bufycwoyy1(w_6);
                  if  (X60Qx_347) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_144 = (*w_6).i_0;
                        NI64 j_144 = (*w_6).j_0;
                        NI64 si_144 = IL64(1);
                        NI64 sj_144 = IL64(1);
                        NI64 last_144 = ((NI64)(k_144 + (*w_6).n_0));
                        if  (k_144 < last_144) {
                          while  (NIM_TRUE) {
                            {
                              NI8 X60Qx_348;
                              {
                                NI64 xX60Qh_547 = ((NI64)xs_13[i_144]);
                                {
                                  X60Qx_348 = ((NI8)xX60Qh_547);
                                  returnLabelX60Qh_549: ;}}
                              outs_44[k_144] = X60Qx_348;
                              i_144 = ((NI64)(i_144 + si_144));
                              j_144 = ((NI64)(j_144 + sj_144));
                              k_144 = ((NI64)(k_144 + IL64(1)));}
                            if (!(k_144 < last_144)) break;}}
                        ;
                        XC2QXB4Qlx_8: ;}
                      X60Qx_347 = nextRun_0_bufycwoyy1(w_6);
                      if (!(X60Qx_347)) break;}}
                  ;
                  XC2QXB4Qlx_6: ;}}
              goto XC2QXB4Qce_2;
              XC2QXB4Qcl_3: ;
              {
                if  ((!((*w_6).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_12;}
                ;
                XC2QXB4Qcz_13: ;
                if  ((!((*w_6).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_12;}
                ;
                XC2QXB4Qct_10: ;
                {
                  {
                    NI64 k_145 = IL64(0);
                    NB8 X60Qx_349 = nextRun_0_bufycwoyy1(w_6);
                    if  (X60Qx_349) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_145 = (*w_6).i_0;
                          NI64 j_145 = (*w_6).j_0;
                          NI64 si_145 = IL64(1);
                          NI64 sj_145 = IL64(0);
                          NI64 last_145 = ((NI64)(k_145 + (*w_6).n_0));
                          if  (k_145 < last_145) {
                            while  (NIM_TRUE) {
                              {
                                NI8 X60Qx_350;
                                {
                                  NI64 xX60Qh_550 = ((NI64)xs_13[i_145]);
                                  {
                                    X60Qx_350 = ((NI8)xX60Qh_550);
                                    returnLabelX60Qh_552: ;}}
                                outs_44[k_145] = X60Qx_350;
                                i_145 = ((NI64)(i_145 + si_145));
                                j_145 = ((NI64)(j_145 + sj_145));
                                k_145 = ((NI64)(k_145 + IL64(1)));}
                              if (!(k_145 < last_145)) break;}}
                          ;
                          XC2QXB4Qlx_17: ;}
                        X60Qx_349 = nextRun_0_bufycwoyy1(w_6);
                        if (!(X60Qx_349)) break;}}
                    ;
                    XC2QXB4Qlx_15: ;}}
                goto XC2QXB4Qce_11;
                XC2QXB4Qcl_12: ;
                {
                  if  ((!((*w_6).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_21;}
                  ;
                  XC2QXB4Qcz_22: ;
                  if  ((!((*w_6).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_21;}
                  ;
                  XC2QXB4Qct_19: ;
                  {
                    {
                      NI64 k_146 = IL64(0);
                      NB8 X60Qx_351 = nextRun_0_bufycwoyy1(w_6);
                      if  (X60Qx_351) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_146 = (*w_6).i_0;
                            NI64 j_146 = (*w_6).j_0;
                            NI64 si_146 = IL64(0);
                            NI64 sj_146 = IL64(1);
                            NI64 last_146 = ((NI64)(k_146 + (*w_6).n_0));
                            if  (k_146 < last_146) {
                              while  (NIM_TRUE) {
                                {
                                  NI8 X60Qx_352;
                                  {
                                    NI64 xX60Qh_553 = ((NI64)xs_13[i_146]);
                                    {
                                      X60Qx_352 = ((NI8)xX60Qh_553);
                                      returnLabelX60Qh_555: ;}}
                                  outs_44[k_146] = X60Qx_352;
                                  i_146 = ((NI64)(i_146 + si_146));
                                  j_146 = ((NI64)(j_146 + sj_146));
                                  k_146 = ((NI64)(k_146 + IL64(1)));}
                                if (!(k_146 < last_146)) break;}}
                            ;
                            XC2QXB4Qlx_26: ;}
                          X60Qx_351 = nextRun_0_bufycwoyy1(w_6);
                          if (!(X60Qx_351)) break;}}
                      ;
                      XC2QXB4Qlx_24: ;}}
                  goto XC2QXB4Qce_20;
                  XC2QXB4Qcl_21: ;
                  {
                    {
                      NI64 k_147 = IL64(0);
                      NB8 X60Qx_353 = nextRun_0_bufycwoyy1(w_6);
                      if  (X60Qx_353) {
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
                                  NI8 X60Qx_354;
                                  {
                                    NI64 xX60Qh_556 = ((NI64)xs_13[i_147]);
                                    {
                                      X60Qx_354 = ((NI8)xX60Qh_556);
                                      returnLabelX60Qh_558: ;}}
                                  outs_44[k_147] = X60Qx_354;
                                  i_147 = ((NI64)(i_147 + si_147));
                                  j_147 = ((NI64)(j_147 + sj_147));
                                  k_147 = ((NI64)(k_147 + IL64(1)));}
                                if (!(k_147 < last_147)) break;}}
                            ;
                            XC2QXB4Qlx_31: ;}
                          X60Qx_353 = nextRun_0_bufycwoyy1(w_6);
                          if (!(X60Qx_353)) break;}}
                      ;
                      XC2QXB4Qlx_29: ;}}
                  XC2QXB4Qce_20: ;}
                XC2QXB4Qce_11: ;}
              XC2QXB4Qce_2: ;}}
          break;
          case IL64(2):
          {
            {
              NI16* outs_45;
              {
                {
                  outs_45 = (*(&(*o_6).d_00.i16_0)).first_0;
                  returnLabelX60Qh_561: ;}}
              NI64 outlen_45;
              {
                {
                  outlen_45 = (*(&(*o_6).d_00.i16_0)).count_0;
                  returnLabelX60Qh_564: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_1 = checkWalk_0_bufycwoyy1((&(*w_6)), xlen_12, ylen_12, outlen_45);
              if  (X60QcanRaise_1) {
                return X60QcanRaise_1;}
              ;
              if  ((!((*w_6).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_35;}
              ;
              XC2QXB4Qcz_36: ;
              if  ((!((*w_6).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_35;}
              ;
              XC2QXB4Qct_33: ;
              {
                {
                  NI64 k_148 = IL64(0);
                  NB8 X60Qx_355 = nextRun_0_bufycwoyy1(w_6);
                  if  (X60Qx_355) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_148 = (*w_6).i_0;
                        NI64 j_148 = (*w_6).j_0;
                        NI64 si_148 = IL64(1);
                        NI64 sj_148 = IL64(1);
                        NI64 last_148 = ((NI64)(k_148 + (*w_6).n_0));
                        if  (k_148 < last_148) {
                          while  (NIM_TRUE) {
                            {
                              NI16 X60Qx_356;
                              {
                                NI64 xX60Qh_565 = ((NI64)xs_13[i_148]);
                                {
                                  X60Qx_356 = ((NI16)xX60Qh_565);
                                  returnLabelX60Qh_567: ;}}
                              outs_45[k_148] = X60Qx_356;
                              i_148 = ((NI64)(i_148 + si_148));
                              j_148 = ((NI64)(j_148 + sj_148));
                              k_148 = ((NI64)(k_148 + IL64(1)));}
                            if (!(k_148 < last_148)) break;}}
                        ;
                        XC2QXB4Qlx_40: ;}
                      X60Qx_355 = nextRun_0_bufycwoyy1(w_6);
                      if (!(X60Qx_355)) break;}}
                  ;
                  XC2QXB4Qlx_38: ;}}
              goto XC2QXB4Qce_34;
              XC2QXB4Qcl_35: ;
              {
                if  ((!((*w_6).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_44;}
                ;
                XC2QXB4Qcz_45: ;
                if  ((!((*w_6).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_44;}
                ;
                XC2QXB4Qct_42: ;
                {
                  {
                    NI64 k_149 = IL64(0);
                    NB8 X60Qx_357 = nextRun_0_bufycwoyy1(w_6);
                    if  (X60Qx_357) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_149 = (*w_6).i_0;
                          NI64 j_149 = (*w_6).j_0;
                          NI64 si_149 = IL64(1);
                          NI64 sj_149 = IL64(0);
                          NI64 last_149 = ((NI64)(k_149 + (*w_6).n_0));
                          if  (k_149 < last_149) {
                            while  (NIM_TRUE) {
                              {
                                NI16 X60Qx_358;
                                {
                                  NI64 xX60Qh_568 = ((NI64)xs_13[i_149]);
                                  {
                                    X60Qx_358 = ((NI16)xX60Qh_568);
                                    returnLabelX60Qh_570: ;}}
                                outs_45[k_149] = X60Qx_358;
                                i_149 = ((NI64)(i_149 + si_149));
                                j_149 = ((NI64)(j_149 + sj_149));
                                k_149 = ((NI64)(k_149 + IL64(1)));}
                              if (!(k_149 < last_149)) break;}}
                          ;
                          XC2QXB4Qlx_49: ;}
                        X60Qx_357 = nextRun_0_bufycwoyy1(w_6);
                        if (!(X60Qx_357)) break;}}
                    ;
                    XC2QXB4Qlx_47: ;}}
                goto XC2QXB4Qce_43;
                XC2QXB4Qcl_44: ;
                {
                  if  ((!((*w_6).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_53;}
                  ;
                  XC2QXB4Qcz_54: ;
                  if  ((!((*w_6).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_53;}
                  ;
                  XC2QXB4Qct_51: ;
                  {
                    {
                      NI64 k_150 = IL64(0);
                      NB8 X60Qx_359 = nextRun_0_bufycwoyy1(w_6);
                      if  (X60Qx_359) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_150 = (*w_6).i_0;
                            NI64 j_150 = (*w_6).j_0;
                            NI64 si_150 = IL64(0);
                            NI64 sj_150 = IL64(1);
                            NI64 last_150 = ((NI64)(k_150 + (*w_6).n_0));
                            if  (k_150 < last_150) {
                              while  (NIM_TRUE) {
                                {
                                  NI16 X60Qx_360;
                                  {
                                    NI64 xX60Qh_571 = ((NI64)xs_13[i_150]);
                                    {
                                      X60Qx_360 = ((NI16)xX60Qh_571);
                                      returnLabelX60Qh_573: ;}}
                                  outs_45[k_150] = X60Qx_360;
                                  i_150 = ((NI64)(i_150 + si_150));
                                  j_150 = ((NI64)(j_150 + sj_150));
                                  k_150 = ((NI64)(k_150 + IL64(1)));}
                                if (!(k_150 < last_150)) break;}}
                            ;
                            XC2QXB4Qlx_58: ;}
                          X60Qx_359 = nextRun_0_bufycwoyy1(w_6);
                          if (!(X60Qx_359)) break;}}
                      ;
                      XC2QXB4Qlx_56: ;}}
                  goto XC2QXB4Qce_52;
                  XC2QXB4Qcl_53: ;
                  {
                    {
                      NI64 k_151 = IL64(0);
                      NB8 X60Qx_361 = nextRun_0_bufycwoyy1(w_6);
                      if  (X60Qx_361) {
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
                                  NI16 X60Qx_362;
                                  {
                                    NI64 xX60Qh_574 = ((NI64)xs_13[i_151]);
                                    {
                                      X60Qx_362 = ((NI16)xX60Qh_574);
                                      returnLabelX60Qh_576: ;}}
                                  outs_45[k_151] = X60Qx_362;
                                  i_151 = ((NI64)(i_151 + si_151));
                                  j_151 = ((NI64)(j_151 + sj_151));
                                  k_151 = ((NI64)(k_151 + IL64(1)));}
                                if (!(k_151 < last_151)) break;}}
                            ;
                            XC2QXB4Qlx_63: ;}
                          X60Qx_361 = nextRun_0_bufycwoyy1(w_6);
                          if (!(X60Qx_361)) break;}}
                      ;
                      XC2QXB4Qlx_61: ;}}
                  XC2QXB4Qce_52: ;}
                XC2QXB4Qce_43: ;}
              XC2QXB4Qce_34: ;}}
          break;
          case IL64(3):
          {
            {
              NI32* outs_46;
              {
                {
                  outs_46 = (*(&(*o_6).d_00.i32_0)).first_0;
                  returnLabelX60Qh_579: ;}}
              NI64 outlen_46;
              {
                {
                  outlen_46 = (*(&(*o_6).d_00.i32_0)).count_0;
                  returnLabelX60Qh_582: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_2 = checkWalk_0_bufycwoyy1((&(*w_6)), xlen_12, ylen_12, outlen_46);
              if  (X60QcanRaise_2) {
                return X60QcanRaise_2;}
              ;
              if  ((!((*w_6).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_67;}
              ;
              XC2QXB4Qcz_68: ;
              if  ((!((*w_6).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_67;}
              ;
              XC2QXB4Qct_65: ;
              {
                {
                  NI64 k_152 = IL64(0);
                  NB8 X60Qx_363 = nextRun_0_bufycwoyy1(w_6);
                  if  (X60Qx_363) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_152 = (*w_6).i_0;
                        NI64 j_152 = (*w_6).j_0;
                        NI64 si_152 = IL64(1);
                        NI64 sj_152 = IL64(1);
                        NI64 last_152 = ((NI64)(k_152 + (*w_6).n_0));
                        if  (k_152 < last_152) {
                          while  (NIM_TRUE) {
                            {
                              NI32 X60Qx_364;
                              {
                                NI64 xX60Qh_583 = ((NI64)xs_13[i_152]);
                                {
                                  X60Qx_364 = ((NI32)xX60Qh_583);
                                  returnLabelX60Qh_585: ;}}
                              outs_46[k_152] = X60Qx_364;
                              i_152 = ((NI64)(i_152 + si_152));
                              j_152 = ((NI64)(j_152 + sj_152));
                              k_152 = ((NI64)(k_152 + IL64(1)));}
                            if (!(k_152 < last_152)) break;}}
                        ;
                        XC2QXB4Qlx_72: ;}
                      X60Qx_363 = nextRun_0_bufycwoyy1(w_6);
                      if (!(X60Qx_363)) break;}}
                  ;
                  XC2QXB4Qlx_70: ;}}
              goto XC2QXB4Qce_66;
              XC2QXB4Qcl_67: ;
              {
                if  ((!((*w_6).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_76;}
                ;
                XC2QXB4Qcz_77: ;
                if  ((!((*w_6).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_76;}
                ;
                XC2QXB4Qct_74: ;
                {
                  {
                    NI64 k_153 = IL64(0);
                    NB8 X60Qx_365 = nextRun_0_bufycwoyy1(w_6);
                    if  (X60Qx_365) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_153 = (*w_6).i_0;
                          NI64 j_153 = (*w_6).j_0;
                          NI64 si_153 = IL64(1);
                          NI64 sj_153 = IL64(0);
                          NI64 last_153 = ((NI64)(k_153 + (*w_6).n_0));
                          if  (k_153 < last_153) {
                            while  (NIM_TRUE) {
                              {
                                NI32 X60Qx_366;
                                {
                                  NI64 xX60Qh_586 = ((NI64)xs_13[i_153]);
                                  {
                                    X60Qx_366 = ((NI32)xX60Qh_586);
                                    returnLabelX60Qh_588: ;}}
                                outs_46[k_153] = X60Qx_366;
                                i_153 = ((NI64)(i_153 + si_153));
                                j_153 = ((NI64)(j_153 + sj_153));
                                k_153 = ((NI64)(k_153 + IL64(1)));}
                              if (!(k_153 < last_153)) break;}}
                          ;
                          XC2QXB4Qlx_81: ;}
                        X60Qx_365 = nextRun_0_bufycwoyy1(w_6);
                        if (!(X60Qx_365)) break;}}
                    ;
                    XC2QXB4Qlx_79: ;}}
                goto XC2QXB4Qce_75;
                XC2QXB4Qcl_76: ;
                {
                  if  ((!((*w_6).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_85;}
                  ;
                  XC2QXB4Qcz_86: ;
                  if  ((!((*w_6).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_85;}
                  ;
                  XC2QXB4Qct_83: ;
                  {
                    {
                      NI64 k_154 = IL64(0);
                      NB8 X60Qx_367 = nextRun_0_bufycwoyy1(w_6);
                      if  (X60Qx_367) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_154 = (*w_6).i_0;
                            NI64 j_154 = (*w_6).j_0;
                            NI64 si_154 = IL64(0);
                            NI64 sj_154 = IL64(1);
                            NI64 last_154 = ((NI64)(k_154 + (*w_6).n_0));
                            if  (k_154 < last_154) {
                              while  (NIM_TRUE) {
                                {
                                  NI32 X60Qx_368;
                                  {
                                    NI64 xX60Qh_589 = ((NI64)xs_13[i_154]);
                                    {
                                      X60Qx_368 = ((NI32)xX60Qh_589);
                                      returnLabelX60Qh_591: ;}}
                                  outs_46[k_154] = X60Qx_368;
                                  i_154 = ((NI64)(i_154 + si_154));
                                  j_154 = ((NI64)(j_154 + sj_154));
                                  k_154 = ((NI64)(k_154 + IL64(1)));}
                                if (!(k_154 < last_154)) break;}}
                            ;
                            XC2QXB4Qlx_90: ;}
                          X60Qx_367 = nextRun_0_bufycwoyy1(w_6);
                          if (!(X60Qx_367)) break;}}
                      ;
                      XC2QXB4Qlx_88: ;}}
                  goto XC2QXB4Qce_84;
                  XC2QXB4Qcl_85: ;
                  {
                    {
                      NI64 k_155 = IL64(0);
                      NB8 X60Qx_369 = nextRun_0_bufycwoyy1(w_6);
                      if  (X60Qx_369) {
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
                                  NI32 X60Qx_370;
                                  {
                                    NI64 xX60Qh_592 = ((NI64)xs_13[i_155]);
                                    {
                                      X60Qx_370 = ((NI32)xX60Qh_592);
                                      returnLabelX60Qh_594: ;}}
                                  outs_46[k_155] = X60Qx_370;
                                  i_155 = ((NI64)(i_155 + si_155));
                                  j_155 = ((NI64)(j_155 + sj_155));
                                  k_155 = ((NI64)(k_155 + IL64(1)));}
                                if (!(k_155 < last_155)) break;}}
                            ;
                            XC2QXB4Qlx_95: ;}
                          X60Qx_369 = nextRun_0_bufycwoyy1(w_6);
                          if (!(X60Qx_369)) break;}}
                      ;
                      XC2QXB4Qlx_93: ;}}
                  XC2QXB4Qce_84: ;}
                XC2QXB4Qce_75: ;}
              XC2QXB4Qce_66: ;}}
          break;
          case IL64(4):
          {
            {
              NI64* outs_47;
              {
                {
                  outs_47 = (*(&(*o_6).d_00.i64_0)).first_0;
                  returnLabelX60Qh_597: ;}}
              NI64 outlen_47;
              {
                {
                  outlen_47 = (*(&(*o_6).d_00.i64_0)).count_0;
                  returnLabelX60Qh_600: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_3 = checkWalk_0_bufycwoyy1((&(*w_6)), xlen_12, ylen_12, outlen_47);
              if  (X60QcanRaise_3) {
                return X60QcanRaise_3;}
              ;
              if  ((!((*w_6).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_99;}
              ;
              XC2QXB4Qcz_100: ;
              if  ((!((*w_6).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_99;}
              ;
              XC2QXB4Qct_97: ;
              {
                {
                  NI64 k_156 = IL64(0);
                  NB8 X60Qx_371 = nextRun_0_bufycwoyy1(w_6);
                  if  (X60Qx_371) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_156 = (*w_6).i_0;
                        NI64 j_156 = (*w_6).j_0;
                        NI64 si_156 = IL64(1);
                        NI64 sj_156 = IL64(1);
                        NI64 last_156 = ((NI64)(k_156 + (*w_6).n_0));
                        if  (k_156 < last_156) {
                          while  (NIM_TRUE) {
                            {
                              NI64 X60Qx_372;
                              {
                                NI64 xX60Qh_601 = ((NI64)xs_13[i_156]);
                                {
                                  X60Qx_372 = xX60Qh_601;
                                  returnLabelX60Qh_603: ;}}
                              outs_47[k_156] = X60Qx_372;
                              i_156 = ((NI64)(i_156 + si_156));
                              j_156 = ((NI64)(j_156 + sj_156));
                              k_156 = ((NI64)(k_156 + IL64(1)));}
                            if (!(k_156 < last_156)) break;}}
                        ;
                        XC2QXB4Qlx_104: ;}
                      X60Qx_371 = nextRun_0_bufycwoyy1(w_6);
                      if (!(X60Qx_371)) break;}}
                  ;
                  XC2QXB4Qlx_102: ;}}
              goto XC2QXB4Qce_98;
              XC2QXB4Qcl_99: ;
              {
                if  ((!((*w_6).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_108;}
                ;
                XC2QXB4Qcz_109: ;
                if  ((!((*w_6).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_108;}
                ;
                XC2QXB4Qct_106: ;
                {
                  {
                    NI64 k_157 = IL64(0);
                    NB8 X60Qx_373 = nextRun_0_bufycwoyy1(w_6);
                    if  (X60Qx_373) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_157 = (*w_6).i_0;
                          NI64 j_157 = (*w_6).j_0;
                          NI64 si_157 = IL64(1);
                          NI64 sj_157 = IL64(0);
                          NI64 last_157 = ((NI64)(k_157 + (*w_6).n_0));
                          if  (k_157 < last_157) {
                            while  (NIM_TRUE) {
                              {
                                NI64 X60Qx_374;
                                {
                                  NI64 xX60Qh_604 = ((NI64)xs_13[i_157]);
                                  {
                                    X60Qx_374 = xX60Qh_604;
                                    returnLabelX60Qh_606: ;}}
                                outs_47[k_157] = X60Qx_374;
                                i_157 = ((NI64)(i_157 + si_157));
                                j_157 = ((NI64)(j_157 + sj_157));
                                k_157 = ((NI64)(k_157 + IL64(1)));}
                              if (!(k_157 < last_157)) break;}}
                          ;
                          XC2QXB4Qlx_113: ;}
                        X60Qx_373 = nextRun_0_bufycwoyy1(w_6);
                        if (!(X60Qx_373)) break;}}
                    ;
                    XC2QXB4Qlx_111: ;}}
                goto XC2QXB4Qce_107;
                XC2QXB4Qcl_108: ;
                {
                  if  ((!((*w_6).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_117;}
                  ;
                  XC2QXB4Qcz_118: ;
                  if  ((!((*w_6).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_117;}
                  ;
                  XC2QXB4Qct_115: ;
                  {
                    {
                      NI64 k_158 = IL64(0);
                      NB8 X60Qx_375 = nextRun_0_bufycwoyy1(w_6);
                      if  (X60Qx_375) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_158 = (*w_6).i_0;
                            NI64 j_158 = (*w_6).j_0;
                            NI64 si_158 = IL64(0);
                            NI64 sj_158 = IL64(1);
                            NI64 last_158 = ((NI64)(k_158 + (*w_6).n_0));
                            if  (k_158 < last_158) {
                              while  (NIM_TRUE) {
                                {
                                  NI64 X60Qx_376;
                                  {
                                    NI64 xX60Qh_607 = ((NI64)xs_13[i_158]);
                                    {
                                      X60Qx_376 = xX60Qh_607;
                                      returnLabelX60Qh_609: ;}}
                                  outs_47[k_158] = X60Qx_376;
                                  i_158 = ((NI64)(i_158 + si_158));
                                  j_158 = ((NI64)(j_158 + sj_158));
                                  k_158 = ((NI64)(k_158 + IL64(1)));}
                                if (!(k_158 < last_158)) break;}}
                            ;
                            XC2QXB4Qlx_122: ;}
                          X60Qx_375 = nextRun_0_bufycwoyy1(w_6);
                          if (!(X60Qx_375)) break;}}
                      ;
                      XC2QXB4Qlx_120: ;}}
                  goto XC2QXB4Qce_116;
                  XC2QXB4Qcl_117: ;
                  {
                    {
                      NI64 k_159 = IL64(0);
                      NB8 X60Qx_377 = nextRun_0_bufycwoyy1(w_6);
                      if  (X60Qx_377) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_159 = (*w_6).i_0;
                            NI64 j_159 = (*w_6).j_0;
                            NI64 si_159 = (*w_6).si_0;
                            NI64 sj_159 = (*w_6).sj_0;
                            NI64 last_159 = ((NI64)(k_159 + (*w_6).n_0));
                            if  (k_159 < last_159) {
                              while  (NIM_TRUE) {
                                {
                                  NI64 X60Qx_378;
                                  {
                                    NI64 xX60Qh_610 = ((NI64)xs_13[i_159]);
                                    {
                                      X60Qx_378 = xX60Qh_610;
                                      returnLabelX60Qh_612: ;}}
                                  outs_47[k_159] = X60Qx_378;
                                  i_159 = ((NI64)(i_159 + si_159));
                                  j_159 = ((NI64)(j_159 + sj_159));
                                  k_159 = ((NI64)(k_159 + IL64(1)));}
                                if (!(k_159 < last_159)) break;}}
                            ;
                            XC2QXB4Qlx_127: ;}
                          X60Qx_377 = nextRun_0_bufycwoyy1(w_6);
                          if (!(X60Qx_377)) break;}}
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
    case IL64(2):
    {
      {
        NI16* xs_14;
        {
          {
            xs_14 = (*(&(*x_6).d_00.i16_0)).first_0;
            returnLabelX60Qh_615: ;}}
        NI16* ys_13;
        {
          {
            ys_13 = (*(&(*x_6).d_00.i16_0)).first_0;
            returnLabelX60Qh_618: ;}}
        NI16* os_5;
        {
          {
            os_5 = (*(&(*x_6).d_00.i16_0)).first_0;
            returnLabelX60Qh_621: ;}}
        NI64 xlen_13;
        {
          {
            xlen_13 = (*(&(*x_6).d_00.i16_0)).count_0;
            returnLabelX60Qh_624: ;}}
        NI64 ylen_13;
        {
          {
            ylen_13 = (*(&(*x_6).d_00.i16_0)).count_0;
            returnLabelX60Qh_627: ;}}
        NI64 olen_13;
        {
          {
            olen_13 = (*(&(*x_6).d_00.i16_0)).count_0;
            returnLabelX60Qh_630: ;}}
        switch ((*o_6).d_00.dtype_0){
          case IL64(1):
          {
            {
              NI8* outs_48;
              {
                {
                  outs_48 = (*(&(*o_6).d_00.i8_0)).first_0;
                  returnLabelX60Qh_633: ;}}
              NI64 outlen_48;
              {
                {
                  outlen_48 = (*(&(*o_6).d_00.i8_0)).count_0;
                  returnLabelX60Qh_636: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_4 = checkWalk_0_bufycwoyy1((&(*w_6)), xlen_13, ylen_13, outlen_48);
              if  (X60QcanRaise_4) {
                return X60QcanRaise_4;}
              ;
              if  ((!((*w_6).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_131;}
              ;
              XC2QXB4Qcz_132: ;
              if  ((!((*w_6).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_131;}
              ;
              XC2QXB4Qct_129: ;
              {
                {
                  NI64 k_160 = IL64(0);
                  NB8 X60Qx_379 = nextRun_0_bufycwoyy1(w_6);
                  if  (X60Qx_379) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_160 = (*w_6).i_0;
                        NI64 j_160 = (*w_6).j_0;
                        NI64 si_160 = IL64(1);
                        NI64 sj_160 = IL64(1);
                        NI64 last_160 = ((NI64)(k_160 + (*w_6).n_0));
                        if  (k_160 < last_160) {
                          while  (NIM_TRUE) {
                            {
                              NI8 X60Qx_380;
                              {
                                NI64 xX60Qh_637 = ((NI64)xs_14[i_160]);
                                {
                                  X60Qx_380 = ((NI8)xX60Qh_637);
                                  returnLabelX60Qh_639: ;}}
                              outs_48[k_160] = X60Qx_380;
                              i_160 = ((NI64)(i_160 + si_160));
                              j_160 = ((NI64)(j_160 + sj_160));
                              k_160 = ((NI64)(k_160 + IL64(1)));}
                            if (!(k_160 < last_160)) break;}}
                        ;
                        XC2QXB4Qlx_136: ;}
                      X60Qx_379 = nextRun_0_bufycwoyy1(w_6);
                      if (!(X60Qx_379)) break;}}
                  ;
                  XC2QXB4Qlx_134: ;}}
              goto XC2QXB4Qce_130;
              XC2QXB4Qcl_131: ;
              {
                if  ((!((*w_6).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_140;}
                ;
                XC2QXB4Qcz_141: ;
                if  ((!((*w_6).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_140;}
                ;
                XC2QXB4Qct_138: ;
                {
                  {
                    NI64 k_161 = IL64(0);
                    NB8 X60Qx_381 = nextRun_0_bufycwoyy1(w_6);
                    if  (X60Qx_381) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_161 = (*w_6).i_0;
                          NI64 j_161 = (*w_6).j_0;
                          NI64 si_161 = IL64(1);
                          NI64 sj_161 = IL64(0);
                          NI64 last_161 = ((NI64)(k_161 + (*w_6).n_0));
                          if  (k_161 < last_161) {
                            while  (NIM_TRUE) {
                              {
                                NI8 X60Qx_382;
                                {
                                  NI64 xX60Qh_640 = ((NI64)xs_14[i_161]);
                                  {
                                    X60Qx_382 = ((NI8)xX60Qh_640);
                                    returnLabelX60Qh_642: ;}}
                                outs_48[k_161] = X60Qx_382;
                                i_161 = ((NI64)(i_161 + si_161));
                                j_161 = ((NI64)(j_161 + sj_161));
                                k_161 = ((NI64)(k_161 + IL64(1)));}
                              if (!(k_161 < last_161)) break;}}
                          ;
                          XC2QXB4Qlx_145: ;}
                        X60Qx_381 = nextRun_0_bufycwoyy1(w_6);
                        if (!(X60Qx_381)) break;}}
                    ;
                    XC2QXB4Qlx_143: ;}}
                goto XC2QXB4Qce_139;
                XC2QXB4Qcl_140: ;
                {
                  if  ((!((*w_6).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_149;}
                  ;
                  XC2QXB4Qcz_150: ;
                  if  ((!((*w_6).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_149;}
                  ;
                  XC2QXB4Qct_147: ;
                  {
                    {
                      NI64 k_162 = IL64(0);
                      NB8 X60Qx_383 = nextRun_0_bufycwoyy1(w_6);
                      if  (X60Qx_383) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_162 = (*w_6).i_0;
                            NI64 j_162 = (*w_6).j_0;
                            NI64 si_162 = IL64(0);
                            NI64 sj_162 = IL64(1);
                            NI64 last_162 = ((NI64)(k_162 + (*w_6).n_0));
                            if  (k_162 < last_162) {
                              while  (NIM_TRUE) {
                                {
                                  NI8 X60Qx_384;
                                  {
                                    NI64 xX60Qh_643 = ((NI64)xs_14[i_162]);
                                    {
                                      X60Qx_384 = ((NI8)xX60Qh_643);
                                      returnLabelX60Qh_645: ;}}
                                  outs_48[k_162] = X60Qx_384;
                                  i_162 = ((NI64)(i_162 + si_162));
                                  j_162 = ((NI64)(j_162 + sj_162));
                                  k_162 = ((NI64)(k_162 + IL64(1)));}
                                if (!(k_162 < last_162)) break;}}
                            ;
                            XC2QXB4Qlx_154: ;}
                          X60Qx_383 = nextRun_0_bufycwoyy1(w_6);
                          if (!(X60Qx_383)) break;}}
                      ;
                      XC2QXB4Qlx_152: ;}}
                  goto XC2QXB4Qce_148;
                  XC2QXB4Qcl_149: ;
                  {
                    {
                      NI64 k_163 = IL64(0);
                      NB8 X60Qx_385 = nextRun_0_bufycwoyy1(w_6);
                      if  (X60Qx_385) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_163 = (*w_6).i_0;
                            NI64 j_163 = (*w_6).j_0;
                            NI64 si_163 = (*w_6).si_0;
                            NI64 sj_163 = (*w_6).sj_0;
                            NI64 last_163 = ((NI64)(k_163 + (*w_6).n_0));
                            if  (k_163 < last_163) {
                              while  (NIM_TRUE) {
                                {
                                  NI8 X60Qx_386;
                                  {
                                    NI64 xX60Qh_646 = ((NI64)xs_14[i_163]);
                                    {
                                      X60Qx_386 = ((NI8)xX60Qh_646);
                                      returnLabelX60Qh_648: ;}}
                                  outs_48[k_163] = X60Qx_386;
                                  i_163 = ((NI64)(i_163 + si_163));
                                  j_163 = ((NI64)(j_163 + sj_163));
                                  k_163 = ((NI64)(k_163 + IL64(1)));}
                                if (!(k_163 < last_163)) break;}}
                            ;
                            XC2QXB4Qlx_159: ;}
                          X60Qx_385 = nextRun_0_bufycwoyy1(w_6);
                          if (!(X60Qx_385)) break;}}
                      ;
                      XC2QXB4Qlx_157: ;}}
                  XC2QXB4Qce_148: ;}
                XC2QXB4Qce_139: ;}
              XC2QXB4Qce_130: ;}}
          break;
          case IL64(2):
          {
            {
              NI16* outs_49;
              {
                {
                  outs_49 = (*(&(*o_6).d_00.i16_0)).first_0;
                  returnLabelX60Qh_651: ;}}
              NI64 outlen_49;
              {
                {
                  outlen_49 = (*(&(*o_6).d_00.i16_0)).count_0;
                  returnLabelX60Qh_654: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_5 = checkWalk_0_bufycwoyy1((&(*w_6)), xlen_13, ylen_13, outlen_49);
              if  (X60QcanRaise_5) {
                return X60QcanRaise_5;}
              ;
              if  ((!((*w_6).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_163;}
              ;
              XC2QXB4Qcz_164: ;
              if  ((!((*w_6).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_163;}
              ;
              XC2QXB4Qct_161: ;
              {
                {
                  NI64 k_164 = IL64(0);
                  NB8 X60Qx_387 = nextRun_0_bufycwoyy1(w_6);
                  if  (X60Qx_387) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_164 = (*w_6).i_0;
                        NI64 j_164 = (*w_6).j_0;
                        NI64 si_164 = IL64(1);
                        NI64 sj_164 = IL64(1);
                        NI64 last_164 = ((NI64)(k_164 + (*w_6).n_0));
                        if  (k_164 < last_164) {
                          while  (NIM_TRUE) {
                            {
                              NI16 X60Qx_388;
                              {
                                NI64 xX60Qh_655 = ((NI64)xs_14[i_164]);
                                {
                                  X60Qx_388 = ((NI16)xX60Qh_655);
                                  returnLabelX60Qh_657: ;}}
                              outs_49[k_164] = X60Qx_388;
                              i_164 = ((NI64)(i_164 + si_164));
                              j_164 = ((NI64)(j_164 + sj_164));
                              k_164 = ((NI64)(k_164 + IL64(1)));}
                            if (!(k_164 < last_164)) break;}}
                        ;
                        XC2QXB4Qlx_168: ;}
                      X60Qx_387 = nextRun_0_bufycwoyy1(w_6);
                      if (!(X60Qx_387)) break;}}
                  ;
                  XC2QXB4Qlx_166: ;}}
              goto XC2QXB4Qce_162;
              XC2QXB4Qcl_163: ;
              {
                if  ((!((*w_6).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_172;}
                ;
                XC2QXB4Qcz_173: ;
                if  ((!((*w_6).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_172;}
                ;
                XC2QXB4Qct_170: ;
                {
                  {
                    NI64 k_165 = IL64(0);
                    NB8 X60Qx_389 = nextRun_0_bufycwoyy1(w_6);
                    if  (X60Qx_389) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_165 = (*w_6).i_0;
                          NI64 j_165 = (*w_6).j_0;
                          NI64 si_165 = IL64(1);
                          NI64 sj_165 = IL64(0);
                          NI64 last_165 = ((NI64)(k_165 + (*w_6).n_0));
                          if  (k_165 < last_165) {
                            while  (NIM_TRUE) {
                              {
                                NI16 X60Qx_390;
                                {
                                  NI64 xX60Qh_658 = ((NI64)xs_14[i_165]);
                                  {
                                    X60Qx_390 = ((NI16)xX60Qh_658);
                                    returnLabelX60Qh_660: ;}}
                                outs_49[k_165] = X60Qx_390;
                                i_165 = ((NI64)(i_165 + si_165));
                                j_165 = ((NI64)(j_165 + sj_165));
                                k_165 = ((NI64)(k_165 + IL64(1)));}
                              if (!(k_165 < last_165)) break;}}
                          ;
                          XC2QXB4Qlx_177: ;}
                        X60Qx_389 = nextRun_0_bufycwoyy1(w_6);
                        if (!(X60Qx_389)) break;}}
                    ;
                    XC2QXB4Qlx_175: ;}}
                goto XC2QXB4Qce_171;
                XC2QXB4Qcl_172: ;
                {
                  if  ((!((*w_6).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_181;}
                  ;
                  XC2QXB4Qcz_182: ;
                  if  ((!((*w_6).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_181;}
                  ;
                  XC2QXB4Qct_179: ;
                  {
                    {
                      NI64 k_166 = IL64(0);
                      NB8 X60Qx_391 = nextRun_0_bufycwoyy1(w_6);
                      if  (X60Qx_391) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_166 = (*w_6).i_0;
                            NI64 j_166 = (*w_6).j_0;
                            NI64 si_166 = IL64(0);
                            NI64 sj_166 = IL64(1);
                            NI64 last_166 = ((NI64)(k_166 + (*w_6).n_0));
                            if  (k_166 < last_166) {
                              while  (NIM_TRUE) {
                                {
                                  NI16 X60Qx_392;
                                  {
                                    NI64 xX60Qh_661 = ((NI64)xs_14[i_166]);
                                    {
                                      X60Qx_392 = ((NI16)xX60Qh_661);
                                      returnLabelX60Qh_663: ;}}
                                  outs_49[k_166] = X60Qx_392;
                                  i_166 = ((NI64)(i_166 + si_166));
                                  j_166 = ((NI64)(j_166 + sj_166));
                                  k_166 = ((NI64)(k_166 + IL64(1)));}
                                if (!(k_166 < last_166)) break;}}
                            ;
                            XC2QXB4Qlx_186: ;}
                          X60Qx_391 = nextRun_0_bufycwoyy1(w_6);
                          if (!(X60Qx_391)) break;}}
                      ;
                      XC2QXB4Qlx_184: ;}}
                  goto XC2QXB4Qce_180;
                  XC2QXB4Qcl_181: ;
                  {
                    {
                      NI64 k_167 = IL64(0);
                      NB8 X60Qx_393 = nextRun_0_bufycwoyy1(w_6);
                      if  (X60Qx_393) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_167 = (*w_6).i_0;
                            NI64 j_167 = (*w_6).j_0;
                            NI64 si_167 = (*w_6).si_0;
                            NI64 sj_167 = (*w_6).sj_0;
                            NI64 last_167 = ((NI64)(k_167 + (*w_6).n_0));
                            if  (k_167 < last_167) {
                              while  (NIM_TRUE) {
                                {
                                  NI16 X60Qx_394;
                                  {
                                    NI64 xX60Qh_664 = ((NI64)xs_14[i_167]);
                                    {
                                      X60Qx_394 = ((NI16)xX60Qh_664);
                                      returnLabelX60Qh_666: ;}}
                                  outs_49[k_167] = X60Qx_394;
                                  i_167 = ((NI64)(i_167 + si_167));
                                  j_167 = ((NI64)(j_167 + sj_167));
                                  k_167 = ((NI64)(k_167 + IL64(1)));}
                                if (!(k_167 < last_167)) break;}}
                            ;
                            XC2QXB4Qlx_191: ;}
                          X60Qx_393 = nextRun_0_bufycwoyy1(w_6);
                          if (!(X60Qx_393)) break;}}
                      ;
                      XC2QXB4Qlx_189: ;}}
                  XC2QXB4Qce_180: ;}
                XC2QXB4Qce_171: ;}
              XC2QXB4Qce_162: ;}}
          break;
          case IL64(3):
          {
            {
              NI32* outs_50;
              {
                {
                  outs_50 = (*(&(*o_6).d_00.i32_0)).first_0;
                  returnLabelX60Qh_669: ;}}
              NI64 outlen_50;
              {
                {
                  outlen_50 = (*(&(*o_6).d_00.i32_0)).count_0;
                  returnLabelX60Qh_672: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_6 = checkWalk_0_bufycwoyy1((&(*w_6)), xlen_13, ylen_13, outlen_50);
              if  (X60QcanRaise_6) {
                return X60QcanRaise_6;}
              ;
              if  ((!((*w_6).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_195;}
              ;
              XC2QXB4Qcz_196: ;
              if  ((!((*w_6).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_195;}
              ;
              XC2QXB4Qct_193: ;
              {
                {
                  NI64 k_168 = IL64(0);
                  NB8 X60Qx_395 = nextRun_0_bufycwoyy1(w_6);
                  if  (X60Qx_395) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_168 = (*w_6).i_0;
                        NI64 j_168 = (*w_6).j_0;
                        NI64 si_168 = IL64(1);
                        NI64 sj_168 = IL64(1);
                        NI64 last_168 = ((NI64)(k_168 + (*w_6).n_0));
                        if  (k_168 < last_168) {
                          while  (NIM_TRUE) {
                            {
                              NI32 X60Qx_396;
                              {
                                NI64 xX60Qh_673 = ((NI64)xs_14[i_168]);
                                {
                                  X60Qx_396 = ((NI32)xX60Qh_673);
                                  returnLabelX60Qh_675: ;}}
                              outs_50[k_168] = X60Qx_396;
                              i_168 = ((NI64)(i_168 + si_168));
                              j_168 = ((NI64)(j_168 + sj_168));
                              k_168 = ((NI64)(k_168 + IL64(1)));}
                            if (!(k_168 < last_168)) break;}}
                        ;
                        XC2QXB4Qlx_200: ;}
                      X60Qx_395 = nextRun_0_bufycwoyy1(w_6);
                      if (!(X60Qx_395)) break;}}
                  ;
                  XC2QXB4Qlx_198: ;}}
              goto XC2QXB4Qce_194;
              XC2QXB4Qcl_195: ;
              {
                if  ((!((*w_6).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_204;}
                ;
                XC2QXB4Qcz_205: ;
                if  ((!((*w_6).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_204;}
                ;
                XC2QXB4Qct_202: ;
                {
                  {
                    NI64 k_169 = IL64(0);
                    NB8 X60Qx_397 = nextRun_0_bufycwoyy1(w_6);
                    if  (X60Qx_397) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_169 = (*w_6).i_0;
                          NI64 j_169 = (*w_6).j_0;
                          NI64 si_169 = IL64(1);
                          NI64 sj_169 = IL64(0);
                          NI64 last_169 = ((NI64)(k_169 + (*w_6).n_0));
                          if  (k_169 < last_169) {
                            while  (NIM_TRUE) {
                              {
                                NI32 X60Qx_398;
                                {
                                  NI64 xX60Qh_676 = ((NI64)xs_14[i_169]);
                                  {
                                    X60Qx_398 = ((NI32)xX60Qh_676);
                                    returnLabelX60Qh_678: ;}}
                                outs_50[k_169] = X60Qx_398;
                                i_169 = ((NI64)(i_169 + si_169));
                                j_169 = ((NI64)(j_169 + sj_169));
                                k_169 = ((NI64)(k_169 + IL64(1)));}
                              if (!(k_169 < last_169)) break;}}
                          ;
                          XC2QXB4Qlx_209: ;}
                        X60Qx_397 = nextRun_0_bufycwoyy1(w_6);
                        if (!(X60Qx_397)) break;}}
                    ;
                    XC2QXB4Qlx_207: ;}}
                goto XC2QXB4Qce_203;
                XC2QXB4Qcl_204: ;
                {
                  if  ((!((*w_6).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_213;}
                  ;
                  XC2QXB4Qcz_214: ;
                  if  ((!((*w_6).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_213;}
                  ;
                  XC2QXB4Qct_211: ;
                  {
                    {
                      NI64 k_170 = IL64(0);
                      NB8 X60Qx_399 = nextRun_0_bufycwoyy1(w_6);
                      if  (X60Qx_399) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_170 = (*w_6).i_0;
                            NI64 j_170 = (*w_6).j_0;
                            NI64 si_170 = IL64(0);
                            NI64 sj_170 = IL64(1);
                            NI64 last_170 = ((NI64)(k_170 + (*w_6).n_0));
                            if  (k_170 < last_170) {
                              while  (NIM_TRUE) {
                                {
                                  NI32 X60Qx_400;
                                  {
                                    NI64 xX60Qh_679 = ((NI64)xs_14[i_170]);
                                    {
                                      X60Qx_400 = ((NI32)xX60Qh_679);
                                      returnLabelX60Qh_681: ;}}
                                  outs_50[k_170] = X60Qx_400;
                                  i_170 = ((NI64)(i_170 + si_170));
                                  j_170 = ((NI64)(j_170 + sj_170));
                                  k_170 = ((NI64)(k_170 + IL64(1)));}
                                if (!(k_170 < last_170)) break;}}
                            ;
                            XC2QXB4Qlx_218: ;}
                          X60Qx_399 = nextRun_0_bufycwoyy1(w_6);
                          if (!(X60Qx_399)) break;}}
                      ;
                      XC2QXB4Qlx_216: ;}}
                  goto XC2QXB4Qce_212;
                  XC2QXB4Qcl_213: ;
                  {
                    {
                      NI64 k_171 = IL64(0);
                      NB8 X60Qx_401 = nextRun_0_bufycwoyy1(w_6);
                      if  (X60Qx_401) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_171 = (*w_6).i_0;
                            NI64 j_171 = (*w_6).j_0;
                            NI64 si_171 = (*w_6).si_0;
                            NI64 sj_171 = (*w_6).sj_0;
                            NI64 last_171 = ((NI64)(k_171 + (*w_6).n_0));
                            if  (k_171 < last_171) {
                              while  (NIM_TRUE) {
                                {
                                  NI32 X60Qx_402;
                                  {
                                    NI64 xX60Qh_682 = ((NI64)xs_14[i_171]);
                                    {
                                      X60Qx_402 = ((NI32)xX60Qh_682);
                                      returnLabelX60Qh_684: ;}}
                                  outs_50[k_171] = X60Qx_402;
                                  i_171 = ((NI64)(i_171 + si_171));
                                  j_171 = ((NI64)(j_171 + sj_171));
                                  k_171 = ((NI64)(k_171 + IL64(1)));}
                                if (!(k_171 < last_171)) break;}}
                            ;
                            XC2QXB4Qlx_223: ;}
                          X60Qx_401 = nextRun_0_bufycwoyy1(w_6);
                          if (!(X60Qx_401)) break;}}
                      ;
                      XC2QXB4Qlx_221: ;}}
                  XC2QXB4Qce_212: ;}
                XC2QXB4Qce_203: ;}
              XC2QXB4Qce_194: ;}}
          break;
          case IL64(4):
          {
            {
              NI64* outs_51;
              {
                {
                  outs_51 = (*(&(*o_6).d_00.i64_0)).first_0;
                  returnLabelX60Qh_687: ;}}
              NI64 outlen_51;
              {
                {
                  outlen_51 = (*(&(*o_6).d_00.i64_0)).count_0;
                  returnLabelX60Qh_690: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_7 = checkWalk_0_bufycwoyy1((&(*w_6)), xlen_13, ylen_13, outlen_51);
              if  (X60QcanRaise_7) {
                return X60QcanRaise_7;}
              ;
              if  ((!((*w_6).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_227;}
              ;
              XC2QXB4Qcz_228: ;
              if  ((!((*w_6).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_227;}
              ;
              XC2QXB4Qct_225: ;
              {
                {
                  NI64 k_172 = IL64(0);
                  NB8 X60Qx_403 = nextRun_0_bufycwoyy1(w_6);
                  if  (X60Qx_403) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_172 = (*w_6).i_0;
                        NI64 j_172 = (*w_6).j_0;
                        NI64 si_172 = IL64(1);
                        NI64 sj_172 = IL64(1);
                        NI64 last_172 = ((NI64)(k_172 + (*w_6).n_0));
                        if  (k_172 < last_172) {
                          while  (NIM_TRUE) {
                            {
                              NI64 X60Qx_404;
                              {
                                NI64 xX60Qh_691 = ((NI64)xs_14[i_172]);
                                {
                                  X60Qx_404 = xX60Qh_691;
                                  returnLabelX60Qh_693: ;}}
                              outs_51[k_172] = X60Qx_404;
                              i_172 = ((NI64)(i_172 + si_172));
                              j_172 = ((NI64)(j_172 + sj_172));
                              k_172 = ((NI64)(k_172 + IL64(1)));}
                            if (!(k_172 < last_172)) break;}}
                        ;
                        XC2QXB4Qlx_232: ;}
                      X60Qx_403 = nextRun_0_bufycwoyy1(w_6);
                      if (!(X60Qx_403)) break;}}
                  ;
                  XC2QXB4Qlx_230: ;}}
              goto XC2QXB4Qce_226;
              XC2QXB4Qcl_227: ;
              {
                if  ((!((*w_6).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_236;}
                ;
                XC2QXB4Qcz_237: ;
                if  ((!((*w_6).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_236;}
                ;
                XC2QXB4Qct_234: ;
                {
                  {
                    NI64 k_173 = IL64(0);
                    NB8 X60Qx_405 = nextRun_0_bufycwoyy1(w_6);
                    if  (X60Qx_405) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_173 = (*w_6).i_0;
                          NI64 j_173 = (*w_6).j_0;
                          NI64 si_173 = IL64(1);
                          NI64 sj_173 = IL64(0);
                          NI64 last_173 = ((NI64)(k_173 + (*w_6).n_0));
                          if  (k_173 < last_173) {
                            while  (NIM_TRUE) {
                              {
                                NI64 X60Qx_406;
                                {
                                  NI64 xX60Qh_694 = ((NI64)xs_14[i_173]);
                                  {
                                    X60Qx_406 = xX60Qh_694;
                                    returnLabelX60Qh_696: ;}}
                                outs_51[k_173] = X60Qx_406;
                                i_173 = ((NI64)(i_173 + si_173));
                                j_173 = ((NI64)(j_173 + sj_173));
                                k_173 = ((NI64)(k_173 + IL64(1)));}
                              if (!(k_173 < last_173)) break;}}
                          ;
                          XC2QXB4Qlx_241: ;}
                        X60Qx_405 = nextRun_0_bufycwoyy1(w_6);
                        if (!(X60Qx_405)) break;}}
                    ;
                    XC2QXB4Qlx_239: ;}}
                goto XC2QXB4Qce_235;
                XC2QXB4Qcl_236: ;
                {
                  if  ((!((*w_6).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_245;}
                  ;
                  XC2QXB4Qcz_246: ;
                  if  ((!((*w_6).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_245;}
                  ;
                  XC2QXB4Qct_243: ;
                  {
                    {
                      NI64 k_174 = IL64(0);
                      NB8 X60Qx_407 = nextRun_0_bufycwoyy1(w_6);
                      if  (X60Qx_407) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_174 = (*w_6).i_0;
                            NI64 j_174 = (*w_6).j_0;
                            NI64 si_174 = IL64(0);
                            NI64 sj_174 = IL64(1);
                            NI64 last_174 = ((NI64)(k_174 + (*w_6).n_0));
                            if  (k_174 < last_174) {
                              while  (NIM_TRUE) {
                                {
                                  NI64 X60Qx_408;
                                  {
                                    NI64 xX60Qh_697 = ((NI64)xs_14[i_174]);
                                    {
                                      X60Qx_408 = xX60Qh_697;
                                      returnLabelX60Qh_699: ;}}
                                  outs_51[k_174] = X60Qx_408;
                                  i_174 = ((NI64)(i_174 + si_174));
                                  j_174 = ((NI64)(j_174 + sj_174));
                                  k_174 = ((NI64)(k_174 + IL64(1)));}
                                if (!(k_174 < last_174)) break;}}
                            ;
                            XC2QXB4Qlx_250: ;}
                          X60Qx_407 = nextRun_0_bufycwoyy1(w_6);
                          if (!(X60Qx_407)) break;}}
                      ;
                      XC2QXB4Qlx_248: ;}}
                  goto XC2QXB4Qce_244;
                  XC2QXB4Qcl_245: ;
                  {
                    {
                      NI64 k_175 = IL64(0);
                      NB8 X60Qx_409 = nextRun_0_bufycwoyy1(w_6);
                      if  (X60Qx_409) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_175 = (*w_6).i_0;
                            NI64 j_175 = (*w_6).j_0;
                            NI64 si_175 = (*w_6).si_0;
                            NI64 sj_175 = (*w_6).sj_0;
                            NI64 last_175 = ((NI64)(k_175 + (*w_6).n_0));
                            if  (k_175 < last_175) {
                              while  (NIM_TRUE) {
                                {
                                  NI64 X60Qx_410;
                                  {
                                    NI64 xX60Qh_700 = ((NI64)xs_14[i_175]);
                                    {
                                      X60Qx_410 = xX60Qh_700;
                                      returnLabelX60Qh_702: ;}}
                                  outs_51[k_175] = X60Qx_410;
                                  i_175 = ((NI64)(i_175 + si_175));
                                  j_175 = ((NI64)(j_175 + sj_175));
                                  k_175 = ((NI64)(k_175 + IL64(1)));}
                                if (!(k_175 < last_175)) break;}}
                            ;
                            XC2QXB4Qlx_255: ;}
                          X60Qx_409 = nextRun_0_bufycwoyy1(w_6);
                          if (!(X60Qx_409)) break;}}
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
    case IL64(3):
    {
      {
        NI32* xs_15;
        {
          {
            xs_15 = (*(&(*x_6).d_00.i32_0)).first_0;
            returnLabelX60Qh_705: ;}}
        NI32* ys_14;
        {
          {
            ys_14 = (*(&(*x_6).d_00.i32_0)).first_0;
            returnLabelX60Qh_708: ;}}
        NI32* os_6;
        {
          {
            os_6 = (*(&(*x_6).d_00.i32_0)).first_0;
            returnLabelX60Qh_711: ;}}
        NI64 xlen_14;
        {
          {
            xlen_14 = (*(&(*x_6).d_00.i32_0)).count_0;
            returnLabelX60Qh_714: ;}}
        NI64 ylen_14;
        {
          {
            ylen_14 = (*(&(*x_6).d_00.i32_0)).count_0;
            returnLabelX60Qh_717: ;}}
        NI64 olen_14;
        {
          {
            olen_14 = (*(&(*x_6).d_00.i32_0)).count_0;
            returnLabelX60Qh_720: ;}}
        switch ((*o_6).d_00.dtype_0){
          case IL64(1):
          {
            {
              NI8* outs_52;
              {
                {
                  outs_52 = (*(&(*o_6).d_00.i8_0)).first_0;
                  returnLabelX60Qh_723: ;}}
              NI64 outlen_52;
              {
                {
                  outlen_52 = (*(&(*o_6).d_00.i8_0)).count_0;
                  returnLabelX60Qh_726: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_8 = checkWalk_0_bufycwoyy1((&(*w_6)), xlen_14, ylen_14, outlen_52);
              if  (X60QcanRaise_8) {
                return X60QcanRaise_8;}
              ;
              if  ((!((*w_6).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_259;}
              ;
              XC2QXB4Qcz_260: ;
              if  ((!((*w_6).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_259;}
              ;
              XC2QXB4Qct_257: ;
              {
                {
                  NI64 k_176 = IL64(0);
                  NB8 X60Qx_411 = nextRun_0_bufycwoyy1(w_6);
                  if  (X60Qx_411) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_176 = (*w_6).i_0;
                        NI64 j_176 = (*w_6).j_0;
                        NI64 si_176 = IL64(1);
                        NI64 sj_176 = IL64(1);
                        NI64 last_176 = ((NI64)(k_176 + (*w_6).n_0));
                        if  (k_176 < last_176) {
                          while  (NIM_TRUE) {
                            {
                              NI8 X60Qx_412;
                              {
                                NI64 xX60Qh_727 = ((NI64)xs_15[i_176]);
                                {
                                  X60Qx_412 = ((NI8)xX60Qh_727);
                                  returnLabelX60Qh_729: ;}}
                              outs_52[k_176] = X60Qx_412;
                              i_176 = ((NI64)(i_176 + si_176));
                              j_176 = ((NI64)(j_176 + sj_176));
                              k_176 = ((NI64)(k_176 + IL64(1)));}
                            if (!(k_176 < last_176)) break;}}
                        ;
                        XC2QXB4Qlx_264: ;}
                      X60Qx_411 = nextRun_0_bufycwoyy1(w_6);
                      if (!(X60Qx_411)) break;}}
                  ;
                  XC2QXB4Qlx_262: ;}}
              goto XC2QXB4Qce_258;
              XC2QXB4Qcl_259: ;
              {
                if  ((!((*w_6).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_268;}
                ;
                XC2QXB4Qcz_269: ;
                if  ((!((*w_6).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_268;}
                ;
                XC2QXB4Qct_266: ;
                {
                  {
                    NI64 k_177 = IL64(0);
                    NB8 X60Qx_413 = nextRun_0_bufycwoyy1(w_6);
                    if  (X60Qx_413) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_177 = (*w_6).i_0;
                          NI64 j_177 = (*w_6).j_0;
                          NI64 si_177 = IL64(1);
                          NI64 sj_177 = IL64(0);
                          NI64 last_177 = ((NI64)(k_177 + (*w_6).n_0));
                          if  (k_177 < last_177) {
                            while  (NIM_TRUE) {
                              {
                                NI8 X60Qx_414;
                                {
                                  NI64 xX60Qh_730 = ((NI64)xs_15[i_177]);
                                  {
                                    X60Qx_414 = ((NI8)xX60Qh_730);
                                    returnLabelX60Qh_732: ;}}
                                outs_52[k_177] = X60Qx_414;
                                i_177 = ((NI64)(i_177 + si_177));
                                j_177 = ((NI64)(j_177 + sj_177));
                                k_177 = ((NI64)(k_177 + IL64(1)));}
                              if (!(k_177 < last_177)) break;}}
                          ;
                          XC2QXB4Qlx_273: ;}
                        X60Qx_413 = nextRun_0_bufycwoyy1(w_6);
                        if (!(X60Qx_413)) break;}}
                    ;
                    XC2QXB4Qlx_271: ;}}
                goto XC2QXB4Qce_267;
                XC2QXB4Qcl_268: ;
                {
                  if  ((!((*w_6).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_277;}
                  ;
                  XC2QXB4Qcz_278: ;
                  if  ((!((*w_6).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_277;}
                  ;
                  XC2QXB4Qct_275: ;
                  {
                    {
                      NI64 k_178 = IL64(0);
                      NB8 X60Qx_415 = nextRun_0_bufycwoyy1(w_6);
                      if  (X60Qx_415) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_178 = (*w_6).i_0;
                            NI64 j_178 = (*w_6).j_0;
                            NI64 si_178 = IL64(0);
                            NI64 sj_178 = IL64(1);
                            NI64 last_178 = ((NI64)(k_178 + (*w_6).n_0));
                            if  (k_178 < last_178) {
                              while  (NIM_TRUE) {
                                {
                                  NI8 X60Qx_416;
                                  {
                                    NI64 xX60Qh_733 = ((NI64)xs_15[i_178]);
                                    {
                                      X60Qx_416 = ((NI8)xX60Qh_733);
                                      returnLabelX60Qh_735: ;}}
                                  outs_52[k_178] = X60Qx_416;
                                  i_178 = ((NI64)(i_178 + si_178));
                                  j_178 = ((NI64)(j_178 + sj_178));
                                  k_178 = ((NI64)(k_178 + IL64(1)));}
                                if (!(k_178 < last_178)) break;}}
                            ;
                            XC2QXB4Qlx_282: ;}
                          X60Qx_415 = nextRun_0_bufycwoyy1(w_6);
                          if (!(X60Qx_415)) break;}}
                      ;
                      XC2QXB4Qlx_280: ;}}
                  goto XC2QXB4Qce_276;
                  XC2QXB4Qcl_277: ;
                  {
                    {
                      NI64 k_179 = IL64(0);
                      NB8 X60Qx_417 = nextRun_0_bufycwoyy1(w_6);
                      if  (X60Qx_417) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_179 = (*w_6).i_0;
                            NI64 j_179 = (*w_6).j_0;
                            NI64 si_179 = (*w_6).si_0;
                            NI64 sj_179 = (*w_6).sj_0;
                            NI64 last_179 = ((NI64)(k_179 + (*w_6).n_0));
                            if  (k_179 < last_179) {
                              while  (NIM_TRUE) {
                                {
                                  NI8 X60Qx_418;
                                  {
                                    NI64 xX60Qh_736 = ((NI64)xs_15[i_179]);
                                    {
                                      X60Qx_418 = ((NI8)xX60Qh_736);
                                      returnLabelX60Qh_738: ;}}
                                  outs_52[k_179] = X60Qx_418;
                                  i_179 = ((NI64)(i_179 + si_179));
                                  j_179 = ((NI64)(j_179 + sj_179));
                                  k_179 = ((NI64)(k_179 + IL64(1)));}
                                if (!(k_179 < last_179)) break;}}
                            ;
                            XC2QXB4Qlx_287: ;}
                          X60Qx_417 = nextRun_0_bufycwoyy1(w_6);
                          if (!(X60Qx_417)) break;}}
                      ;
                      XC2QXB4Qlx_285: ;}}
                  XC2QXB4Qce_276: ;}
                XC2QXB4Qce_267: ;}
              XC2QXB4Qce_258: ;}}
          break;
          case IL64(2):
          {
            {
              NI16* outs_53;
              {
                {
                  outs_53 = (*(&(*o_6).d_00.i16_0)).first_0;
                  returnLabelX60Qh_741: ;}}
              NI64 outlen_53;
              {
                {
                  outlen_53 = (*(&(*o_6).d_00.i16_0)).count_0;
                  returnLabelX60Qh_744: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_9 = checkWalk_0_bufycwoyy1((&(*w_6)), xlen_14, ylen_14, outlen_53);
              if  (X60QcanRaise_9) {
                return X60QcanRaise_9;}
              ;
              if  ((!((*w_6).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_291;}
              ;
              XC2QXB4Qcz_292: ;
              if  ((!((*w_6).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_291;}
              ;
              XC2QXB4Qct_289: ;
              {
                {
                  NI64 k_180 = IL64(0);
                  NB8 X60Qx_419 = nextRun_0_bufycwoyy1(w_6);
                  if  (X60Qx_419) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_180 = (*w_6).i_0;
                        NI64 j_180 = (*w_6).j_0;
                        NI64 si_180 = IL64(1);
                        NI64 sj_180 = IL64(1);
                        NI64 last_180 = ((NI64)(k_180 + (*w_6).n_0));
                        if  (k_180 < last_180) {
                          while  (NIM_TRUE) {
                            {
                              NI16 X60Qx_420;
                              {
                                NI64 xX60Qh_745 = ((NI64)xs_15[i_180]);
                                {
                                  X60Qx_420 = ((NI16)xX60Qh_745);
                                  returnLabelX60Qh_747: ;}}
                              outs_53[k_180] = X60Qx_420;
                              i_180 = ((NI64)(i_180 + si_180));
                              j_180 = ((NI64)(j_180 + sj_180));
                              k_180 = ((NI64)(k_180 + IL64(1)));}
                            if (!(k_180 < last_180)) break;}}
                        ;
                        XC2QXB4Qlx_296: ;}
                      X60Qx_419 = nextRun_0_bufycwoyy1(w_6);
                      if (!(X60Qx_419)) break;}}
                  ;
                  XC2QXB4Qlx_294: ;}}
              goto XC2QXB4Qce_290;
              XC2QXB4Qcl_291: ;
              {
                if  ((!((*w_6).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_300;}
                ;
                XC2QXB4Qcz_301: ;
                if  ((!((*w_6).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_300;}
                ;
                XC2QXB4Qct_298: ;
                {
                  {
                    NI64 k_181 = IL64(0);
                    NB8 X60Qx_421 = nextRun_0_bufycwoyy1(w_6);
                    if  (X60Qx_421) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_181 = (*w_6).i_0;
                          NI64 j_181 = (*w_6).j_0;
                          NI64 si_181 = IL64(1);
                          NI64 sj_181 = IL64(0);
                          NI64 last_181 = ((NI64)(k_181 + (*w_6).n_0));
                          if  (k_181 < last_181) {
                            while  (NIM_TRUE) {
                              {
                                NI16 X60Qx_422;
                                {
                                  NI64 xX60Qh_748 = ((NI64)xs_15[i_181]);
                                  {
                                    X60Qx_422 = ((NI16)xX60Qh_748);
                                    returnLabelX60Qh_750: ;}}
                                outs_53[k_181] = X60Qx_422;
                                i_181 = ((NI64)(i_181 + si_181));
                                j_181 = ((NI64)(j_181 + sj_181));
                                k_181 = ((NI64)(k_181 + IL64(1)));}
                              if (!(k_181 < last_181)) break;}}
                          ;
                          XC2QXB4Qlx_305: ;}
                        X60Qx_421 = nextRun_0_bufycwoyy1(w_6);
                        if (!(X60Qx_421)) break;}}
                    ;
                    XC2QXB4Qlx_303: ;}}
                goto XC2QXB4Qce_299;
                XC2QXB4Qcl_300: ;
                {
                  if  ((!((*w_6).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_309;}
                  ;
                  XC2QXB4Qcz_310: ;
                  if  ((!((*w_6).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_309;}
                  ;
                  XC2QXB4Qct_307: ;
                  {
                    {
                      NI64 k_182 = IL64(0);
                      NB8 X60Qx_423 = nextRun_0_bufycwoyy1(w_6);
                      if  (X60Qx_423) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_182 = (*w_6).i_0;
                            NI64 j_182 = (*w_6).j_0;
                            NI64 si_182 = IL64(0);
                            NI64 sj_182 = IL64(1);
                            NI64 last_182 = ((NI64)(k_182 + (*w_6).n_0));
                            if  (k_182 < last_182) {
                              while  (NIM_TRUE) {
                                {
                                  NI16 X60Qx_424;
                                  {
                                    NI64 xX60Qh_751 = ((NI64)xs_15[i_182]);
                                    {
                                      X60Qx_424 = ((NI16)xX60Qh_751);
                                      returnLabelX60Qh_753: ;}}
                                  outs_53[k_182] = X60Qx_424;
                                  i_182 = ((NI64)(i_182 + si_182));
                                  j_182 = ((NI64)(j_182 + sj_182));
                                  k_182 = ((NI64)(k_182 + IL64(1)));}
                                if (!(k_182 < last_182)) break;}}
                            ;
                            XC2QXB4Qlx_314: ;}
                          X60Qx_423 = nextRun_0_bufycwoyy1(w_6);
                          if (!(X60Qx_423)) break;}}
                      ;
                      XC2QXB4Qlx_312: ;}}
                  goto XC2QXB4Qce_308;
                  XC2QXB4Qcl_309: ;
                  {
                    {
                      NI64 k_183 = IL64(0);
                      NB8 X60Qx_425 = nextRun_0_bufycwoyy1(w_6);
                      if  (X60Qx_425) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_183 = (*w_6).i_0;
                            NI64 j_183 = (*w_6).j_0;
                            NI64 si_183 = (*w_6).si_0;
                            NI64 sj_183 = (*w_6).sj_0;
                            NI64 last_183 = ((NI64)(k_183 + (*w_6).n_0));
                            if  (k_183 < last_183) {
                              while  (NIM_TRUE) {
                                {
                                  NI16 X60Qx_426;
                                  {
                                    NI64 xX60Qh_754 = ((NI64)xs_15[i_183]);
                                    {
                                      X60Qx_426 = ((NI16)xX60Qh_754);
                                      returnLabelX60Qh_756: ;}}
                                  outs_53[k_183] = X60Qx_426;
                                  i_183 = ((NI64)(i_183 + si_183));
                                  j_183 = ((NI64)(j_183 + sj_183));
                                  k_183 = ((NI64)(k_183 + IL64(1)));}
                                if (!(k_183 < last_183)) break;}}
                            ;
                            XC2QXB4Qlx_319: ;}
                          X60Qx_425 = nextRun_0_bufycwoyy1(w_6);
                          if (!(X60Qx_425)) break;}}
                      ;
                      XC2QXB4Qlx_317: ;}}
                  XC2QXB4Qce_308: ;}
                XC2QXB4Qce_299: ;}
              XC2QXB4Qce_290: ;}}
          break;
          case IL64(3):
          {
            {
              NI32* outs_54;
              {
                {
                  outs_54 = (*(&(*o_6).d_00.i32_0)).first_0;
                  returnLabelX60Qh_759: ;}}
              NI64 outlen_54;
              {
                {
                  outlen_54 = (*(&(*o_6).d_00.i32_0)).count_0;
                  returnLabelX60Qh_762: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_10 = checkWalk_0_bufycwoyy1((&(*w_6)), xlen_14, ylen_14, outlen_54);
              if  (X60QcanRaise_10) {
                return X60QcanRaise_10;}
              ;
              if  ((!((*w_6).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_323;}
              ;
              XC2QXB4Qcz_324: ;
              if  ((!((*w_6).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_323;}
              ;
              XC2QXB4Qct_321: ;
              {
                {
                  NI64 k_184 = IL64(0);
                  NB8 X60Qx_427 = nextRun_0_bufycwoyy1(w_6);
                  if  (X60Qx_427) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_184 = (*w_6).i_0;
                        NI64 j_184 = (*w_6).j_0;
                        NI64 si_184 = IL64(1);
                        NI64 sj_184 = IL64(1);
                        NI64 last_184 = ((NI64)(k_184 + (*w_6).n_0));
                        if  (k_184 < last_184) {
                          while  (NIM_TRUE) {
                            {
                              NI32 X60Qx_428;
                              {
                                NI64 xX60Qh_763 = ((NI64)xs_15[i_184]);
                                {
                                  X60Qx_428 = ((NI32)xX60Qh_763);
                                  returnLabelX60Qh_765: ;}}
                              outs_54[k_184] = X60Qx_428;
                              i_184 = ((NI64)(i_184 + si_184));
                              j_184 = ((NI64)(j_184 + sj_184));
                              k_184 = ((NI64)(k_184 + IL64(1)));}
                            if (!(k_184 < last_184)) break;}}
                        ;
                        XC2QXB4Qlx_328: ;}
                      X60Qx_427 = nextRun_0_bufycwoyy1(w_6);
                      if (!(X60Qx_427)) break;}}
                  ;
                  XC2QXB4Qlx_326: ;}}
              goto XC2QXB4Qce_322;
              XC2QXB4Qcl_323: ;
              {
                if  ((!((*w_6).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_332;}
                ;
                XC2QXB4Qcz_333: ;
                if  ((!((*w_6).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_332;}
                ;
                XC2QXB4Qct_330: ;
                {
                  {
                    NI64 k_185 = IL64(0);
                    NB8 X60Qx_429 = nextRun_0_bufycwoyy1(w_6);
                    if  (X60Qx_429) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_185 = (*w_6).i_0;
                          NI64 j_185 = (*w_6).j_0;
                          NI64 si_185 = IL64(1);
                          NI64 sj_185 = IL64(0);
                          NI64 last_185 = ((NI64)(k_185 + (*w_6).n_0));
                          if  (k_185 < last_185) {
                            while  (NIM_TRUE) {
                              {
                                NI32 X60Qx_430;
                                {
                                  NI64 xX60Qh_766 = ((NI64)xs_15[i_185]);
                                  {
                                    X60Qx_430 = ((NI32)xX60Qh_766);
                                    returnLabelX60Qh_768: ;}}
                                outs_54[k_185] = X60Qx_430;
                                i_185 = ((NI64)(i_185 + si_185));
                                j_185 = ((NI64)(j_185 + sj_185));
                                k_185 = ((NI64)(k_185 + IL64(1)));}
                              if (!(k_185 < last_185)) break;}}
                          ;
                          XC2QXB4Qlx_337: ;}
                        X60Qx_429 = nextRun_0_bufycwoyy1(w_6);
                        if (!(X60Qx_429)) break;}}
                    ;
                    XC2QXB4Qlx_335: ;}}
                goto XC2QXB4Qce_331;
                XC2QXB4Qcl_332: ;
                {
                  if  ((!((*w_6).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_341;}
                  ;
                  XC2QXB4Qcz_342: ;
                  if  ((!((*w_6).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_341;}
                  ;
                  XC2QXB4Qct_339: ;
                  {
                    {
                      NI64 k_186 = IL64(0);
                      NB8 X60Qx_431 = nextRun_0_bufycwoyy1(w_6);
                      if  (X60Qx_431) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_186 = (*w_6).i_0;
                            NI64 j_186 = (*w_6).j_0;
                            NI64 si_186 = IL64(0);
                            NI64 sj_186 = IL64(1);
                            NI64 last_186 = ((NI64)(k_186 + (*w_6).n_0));
                            if  (k_186 < last_186) {
                              while  (NIM_TRUE) {
                                {
                                  NI32 X60Qx_432;
                                  {
                                    NI64 xX60Qh_769 = ((NI64)xs_15[i_186]);
                                    {
                                      X60Qx_432 = ((NI32)xX60Qh_769);
                                      returnLabelX60Qh_771: ;}}
                                  outs_54[k_186] = X60Qx_432;
                                  i_186 = ((NI64)(i_186 + si_186));
                                  j_186 = ((NI64)(j_186 + sj_186));
                                  k_186 = ((NI64)(k_186 + IL64(1)));}
                                if (!(k_186 < last_186)) break;}}
                            ;
                            XC2QXB4Qlx_346: ;}
                          X60Qx_431 = nextRun_0_bufycwoyy1(w_6);
                          if (!(X60Qx_431)) break;}}
                      ;
                      XC2QXB4Qlx_344: ;}}
                  goto XC2QXB4Qce_340;
                  XC2QXB4Qcl_341: ;
                  {
                    {
                      NI64 k_187 = IL64(0);
                      NB8 X60Qx_433 = nextRun_0_bufycwoyy1(w_6);
                      if  (X60Qx_433) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_187 = (*w_6).i_0;
                            NI64 j_187 = (*w_6).j_0;
                            NI64 si_187 = (*w_6).si_0;
                            NI64 sj_187 = (*w_6).sj_0;
                            NI64 last_187 = ((NI64)(k_187 + (*w_6).n_0));
                            if  (k_187 < last_187) {
                              while  (NIM_TRUE) {
                                {
                                  NI32 X60Qx_434;
                                  {
                                    NI64 xX60Qh_772 = ((NI64)xs_15[i_187]);
                                    {
                                      X60Qx_434 = ((NI32)xX60Qh_772);
                                      returnLabelX60Qh_774: ;}}
                                  outs_54[k_187] = X60Qx_434;
                                  i_187 = ((NI64)(i_187 + si_187));
                                  j_187 = ((NI64)(j_187 + sj_187));
                                  k_187 = ((NI64)(k_187 + IL64(1)));}
                                if (!(k_187 < last_187)) break;}}
                            ;
                            XC2QXB4Qlx_351: ;}
                          X60Qx_433 = nextRun_0_bufycwoyy1(w_6);
                          if (!(X60Qx_433)) break;}}
                      ;
                      XC2QXB4Qlx_349: ;}}
                  XC2QXB4Qce_340: ;}
                XC2QXB4Qce_331: ;}
              XC2QXB4Qce_322: ;}}
          break;
          case IL64(4):
          {
            {
              NI64* outs_55;
              {
                {
                  outs_55 = (*(&(*o_6).d_00.i64_0)).first_0;
                  returnLabelX60Qh_777: ;}}
              NI64 outlen_55;
              {
                {
                  outlen_55 = (*(&(*o_6).d_00.i64_0)).count_0;
                  returnLabelX60Qh_780: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_11 = checkWalk_0_bufycwoyy1((&(*w_6)), xlen_14, ylen_14, outlen_55);
              if  (X60QcanRaise_11) {
                return X60QcanRaise_11;}
              ;
              if  ((!((*w_6).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_355;}
              ;
              XC2QXB4Qcz_356: ;
              if  ((!((*w_6).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_355;}
              ;
              XC2QXB4Qct_353: ;
              {
                {
                  NI64 k_188 = IL64(0);
                  NB8 X60Qx_435 = nextRun_0_bufycwoyy1(w_6);
                  if  (X60Qx_435) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_188 = (*w_6).i_0;
                        NI64 j_188 = (*w_6).j_0;
                        NI64 si_188 = IL64(1);
                        NI64 sj_188 = IL64(1);
                        NI64 last_188 = ((NI64)(k_188 + (*w_6).n_0));
                        if  (k_188 < last_188) {
                          while  (NIM_TRUE) {
                            {
                              NI64 X60Qx_436;
                              {
                                NI64 xX60Qh_781 = ((NI64)xs_15[i_188]);
                                {
                                  X60Qx_436 = xX60Qh_781;
                                  returnLabelX60Qh_783: ;}}
                              outs_55[k_188] = X60Qx_436;
                              i_188 = ((NI64)(i_188 + si_188));
                              j_188 = ((NI64)(j_188 + sj_188));
                              k_188 = ((NI64)(k_188 + IL64(1)));}
                            if (!(k_188 < last_188)) break;}}
                        ;
                        XC2QXB4Qlx_360: ;}
                      X60Qx_435 = nextRun_0_bufycwoyy1(w_6);
                      if (!(X60Qx_435)) break;}}
                  ;
                  XC2QXB4Qlx_358: ;}}
              goto XC2QXB4Qce_354;
              XC2QXB4Qcl_355: ;
              {
                if  ((!((*w_6).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_364;}
                ;
                XC2QXB4Qcz_365: ;
                if  ((!((*w_6).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_364;}
                ;
                XC2QXB4Qct_362: ;
                {
                  {
                    NI64 k_189 = IL64(0);
                    NB8 X60Qx_437 = nextRun_0_bufycwoyy1(w_6);
                    if  (X60Qx_437) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_189 = (*w_6).i_0;
                          NI64 j_189 = (*w_6).j_0;
                          NI64 si_189 = IL64(1);
                          NI64 sj_189 = IL64(0);
                          NI64 last_189 = ((NI64)(k_189 + (*w_6).n_0));
                          if  (k_189 < last_189) {
                            while  (NIM_TRUE) {
                              {
                                NI64 X60Qx_438;
                                {
                                  NI64 xX60Qh_784 = ((NI64)xs_15[i_189]);
                                  {
                                    X60Qx_438 = xX60Qh_784;
                                    returnLabelX60Qh_786: ;}}
                                outs_55[k_189] = X60Qx_438;
                                i_189 = ((NI64)(i_189 + si_189));
                                j_189 = ((NI64)(j_189 + sj_189));
                                k_189 = ((NI64)(k_189 + IL64(1)));}
                              if (!(k_189 < last_189)) break;}}
                          ;
                          XC2QXB4Qlx_369: ;}
                        X60Qx_437 = nextRun_0_bufycwoyy1(w_6);
                        if (!(X60Qx_437)) break;}}
                    ;
                    XC2QXB4Qlx_367: ;}}
                goto XC2QXB4Qce_363;
                XC2QXB4Qcl_364: ;
                {
                  if  ((!((*w_6).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_373;}
                  ;
                  XC2QXB4Qcz_374: ;
                  if  ((!((*w_6).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_373;}
                  ;
                  XC2QXB4Qct_371: ;
                  {
                    {
                      NI64 k_190 = IL64(0);
                      NB8 X60Qx_439 = nextRun_0_bufycwoyy1(w_6);
                      if  (X60Qx_439) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_190 = (*w_6).i_0;
                            NI64 j_190 = (*w_6).j_0;
                            NI64 si_190 = IL64(0);
                            NI64 sj_190 = IL64(1);
                            NI64 last_190 = ((NI64)(k_190 + (*w_6).n_0));
                            if  (k_190 < last_190) {
                              while  (NIM_TRUE) {
                                {
                                  NI64 X60Qx_440;
                                  {
                                    NI64 xX60Qh_787 = ((NI64)xs_15[i_190]);
                                    {
                                      X60Qx_440 = xX60Qh_787;
                                      returnLabelX60Qh_789: ;}}
                                  outs_55[k_190] = X60Qx_440;
                                  i_190 = ((NI64)(i_190 + si_190));
                                  j_190 = ((NI64)(j_190 + sj_190));
                                  k_190 = ((NI64)(k_190 + IL64(1)));}
                                if (!(k_190 < last_190)) break;}}
                            ;
                            XC2QXB4Qlx_378: ;}
                          X60Qx_439 = nextRun_0_bufycwoyy1(w_6);
                          if (!(X60Qx_439)) break;}}
                      ;
                      XC2QXB4Qlx_376: ;}}
                  goto XC2QXB4Qce_372;
                  XC2QXB4Qcl_373: ;
                  {
                    {
                      NI64 k_191 = IL64(0);
                      NB8 X60Qx_441 = nextRun_0_bufycwoyy1(w_6);
                      if  (X60Qx_441) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_191 = (*w_6).i_0;
                            NI64 j_191 = (*w_6).j_0;
                            NI64 si_191 = (*w_6).si_0;
                            NI64 sj_191 = (*w_6).sj_0;
                            NI64 last_191 = ((NI64)(k_191 + (*w_6).n_0));
                            if  (k_191 < last_191) {
                              while  (NIM_TRUE) {
                                {
                                  NI64 X60Qx_442;
                                  {
                                    NI64 xX60Qh_790 = ((NI64)xs_15[i_191]);
                                    {
                                      X60Qx_442 = xX60Qh_790;
                                      returnLabelX60Qh_792: ;}}
                                  outs_55[k_191] = X60Qx_442;
                                  i_191 = ((NI64)(i_191 + si_191));
                                  j_191 = ((NI64)(j_191 + sj_191));
                                  k_191 = ((NI64)(k_191 + IL64(1)));}
                                if (!(k_191 < last_191)) break;}}
                            ;
                            XC2QXB4Qlx_383: ;}
                          X60Qx_441 = nextRun_0_bufycwoyy1(w_6);
                          if (!(X60Qx_441)) break;}}
                      ;
                      XC2QXB4Qlx_381: ;}}
                  XC2QXB4Qce_372: ;}
                XC2QXB4Qce_363: ;}
              XC2QXB4Qce_354: ;}}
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
        NI64* xs_16;
        {
          {
            xs_16 = (*(&(*x_6).d_00.i64_0)).first_0;
            returnLabelX60Qh_795: ;}}
        NI64* ys_15;
        {
          {
            ys_15 = (*(&(*x_6).d_00.i64_0)).first_0;
            returnLabelX60Qh_798: ;}}
        NI64* os_7;
        {
          {
            os_7 = (*(&(*x_6).d_00.i64_0)).first_0;
            returnLabelX60Qh_801: ;}}
        NI64 xlen_15;
        {
          {
            xlen_15 = (*(&(*x_6).d_00.i64_0)).count_0;
            returnLabelX60Qh_804: ;}}
        NI64 ylen_15;
        {
          {
            ylen_15 = (*(&(*x_6).d_00.i64_0)).count_0;
            returnLabelX60Qh_807: ;}}
        NI64 olen_15;
        {
          {
            olen_15 = (*(&(*x_6).d_00.i64_0)).count_0;
            returnLabelX60Qh_810: ;}}
        switch ((*o_6).d_00.dtype_0){
          case IL64(1):
          {
            {
              NI8* outs_56;
              {
                {
                  outs_56 = (*(&(*o_6).d_00.i8_0)).first_0;
                  returnLabelX60Qh_813: ;}}
              NI64 outlen_56;
              {
                {
                  outlen_56 = (*(&(*o_6).d_00.i8_0)).count_0;
                  returnLabelX60Qh_816: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_12 = checkWalk_0_bufycwoyy1((&(*w_6)), xlen_15, ylen_15, outlen_56);
              if  (X60QcanRaise_12) {
                return X60QcanRaise_12;}
              ;
              if  ((!((*w_6).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_387;}
              ;
              XC2QXB4Qcz_388: ;
              if  ((!((*w_6).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_387;}
              ;
              XC2QXB4Qct_385: ;
              {
                {
                  NI64 k_192 = IL64(0);
                  NB8 X60Qx_443 = nextRun_0_bufycwoyy1(w_6);
                  if  (X60Qx_443) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_192 = (*w_6).i_0;
                        NI64 j_192 = (*w_6).j_0;
                        NI64 si_192 = IL64(1);
                        NI64 sj_192 = IL64(1);
                        NI64 last_192 = ((NI64)(k_192 + (*w_6).n_0));
                        if  (k_192 < last_192) {
                          while  (NIM_TRUE) {
                            {
                              NI8 X60Qx_444;
                              {
                                {
                                  X60Qx_444 = ((NI8)xs_16[i_192]);
                                  returnLabelX60Qh_819: ;}}
                              outs_56[k_192] = X60Qx_444;
                              i_192 = ((NI64)(i_192 + si_192));
                              j_192 = ((NI64)(j_192 + sj_192));
                              k_192 = ((NI64)(k_192 + IL64(1)));}
                            if (!(k_192 < last_192)) break;}}
                        ;
                        XC2QXB4Qlx_392: ;}
                      X60Qx_443 = nextRun_0_bufycwoyy1(w_6);
                      if (!(X60Qx_443)) break;}}
                  ;
                  XC2QXB4Qlx_390: ;}}
              goto XC2QXB4Qce_386;
              XC2QXB4Qcl_387: ;
              {
                if  ((!((*w_6).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_396;}
                ;
                XC2QXB4Qcz_397: ;
                if  ((!((*w_6).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_396;}
                ;
                XC2QXB4Qct_394: ;
                {
                  {
                    NI64 k_193 = IL64(0);
                    NB8 X60Qx_445 = nextRun_0_bufycwoyy1(w_6);
                    if  (X60Qx_445) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_193 = (*w_6).i_0;
                          NI64 j_193 = (*w_6).j_0;
                          NI64 si_193 = IL64(1);
                          NI64 sj_193 = IL64(0);
                          NI64 last_193 = ((NI64)(k_193 + (*w_6).n_0));
                          if  (k_193 < last_193) {
                            while  (NIM_TRUE) {
                              {
                                NI8 X60Qx_446;
                                {
                                  {
                                    X60Qx_446 = ((NI8)xs_16[i_193]);
                                    returnLabelX60Qh_822: ;}}
                                outs_56[k_193] = X60Qx_446;
                                i_193 = ((NI64)(i_193 + si_193));
                                j_193 = ((NI64)(j_193 + sj_193));
                                k_193 = ((NI64)(k_193 + IL64(1)));}
                              if (!(k_193 < last_193)) break;}}
                          ;
                          XC2QXB4Qlx_401: ;}
                        X60Qx_445 = nextRun_0_bufycwoyy1(w_6);
                        if (!(X60Qx_445)) break;}}
                    ;
                    XC2QXB4Qlx_399: ;}}
                goto XC2QXB4Qce_395;
                XC2QXB4Qcl_396: ;
                {
                  if  ((!((*w_6).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_405;}
                  ;
                  XC2QXB4Qcz_406: ;
                  if  ((!((*w_6).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_405;}
                  ;
                  XC2QXB4Qct_403: ;
                  {
                    {
                      NI64 k_194 = IL64(0);
                      NB8 X60Qx_447 = nextRun_0_bufycwoyy1(w_6);
                      if  (X60Qx_447) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_194 = (*w_6).i_0;
                            NI64 j_194 = (*w_6).j_0;
                            NI64 si_194 = IL64(0);
                            NI64 sj_194 = IL64(1);
                            NI64 last_194 = ((NI64)(k_194 + (*w_6).n_0));
                            if  (k_194 < last_194) {
                              while  (NIM_TRUE) {
                                {
                                  NI8 X60Qx_448;
                                  {
                                    {
                                      X60Qx_448 = ((NI8)xs_16[i_194]);
                                      returnLabelX60Qh_825: ;}}
                                  outs_56[k_194] = X60Qx_448;
                                  i_194 = ((NI64)(i_194 + si_194));
                                  j_194 = ((NI64)(j_194 + sj_194));
                                  k_194 = ((NI64)(k_194 + IL64(1)));}
                                if (!(k_194 < last_194)) break;}}
                            ;
                            XC2QXB4Qlx_410: ;}
                          X60Qx_447 = nextRun_0_bufycwoyy1(w_6);
                          if (!(X60Qx_447)) break;}}
                      ;
                      XC2QXB4Qlx_408: ;}}
                  goto XC2QXB4Qce_404;
                  XC2QXB4Qcl_405: ;
                  {
                    {
                      NI64 k_195 = IL64(0);
                      NB8 X60Qx_449 = nextRun_0_bufycwoyy1(w_6);
                      if  (X60Qx_449) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_195 = (*w_6).i_0;
                            NI64 j_195 = (*w_6).j_0;
                            NI64 si_195 = (*w_6).si_0;
                            NI64 sj_195 = (*w_6).sj_0;
                            NI64 last_195 = ((NI64)(k_195 + (*w_6).n_0));
                            if  (k_195 < last_195) {
                              while  (NIM_TRUE) {
                                {
                                  NI8 X60Qx_450;
                                  {
                                    {
                                      X60Qx_450 = ((NI8)xs_16[i_195]);
                                      returnLabelX60Qh_828: ;}}
                                  outs_56[k_195] = X60Qx_450;
                                  i_195 = ((NI64)(i_195 + si_195));
                                  j_195 = ((NI64)(j_195 + sj_195));
                                  k_195 = ((NI64)(k_195 + IL64(1)));}
                                if (!(k_195 < last_195)) break;}}
                            ;
                            XC2QXB4Qlx_415: ;}
                          X60Qx_449 = nextRun_0_bufycwoyy1(w_6);
                          if (!(X60Qx_449)) break;}}
                      ;
                      XC2QXB4Qlx_413: ;}}
                  XC2QXB4Qce_404: ;}
                XC2QXB4Qce_395: ;}
              XC2QXB4Qce_386: ;}}
          break;
          case IL64(2):
          {
            {
              NI16* outs_57;
              {
                {
                  outs_57 = (*(&(*o_6).d_00.i16_0)).first_0;
                  returnLabelX60Qh_831: ;}}
              NI64 outlen_57;
              {
                {
                  outlen_57 = (*(&(*o_6).d_00.i16_0)).count_0;
                  returnLabelX60Qh_834: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_13 = checkWalk_0_bufycwoyy1((&(*w_6)), xlen_15, ylen_15, outlen_57);
              if  (X60QcanRaise_13) {
                return X60QcanRaise_13;}
              ;
              if  ((!((*w_6).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_419;}
              ;
              XC2QXB4Qcz_420: ;
              if  ((!((*w_6).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_419;}
              ;
              XC2QXB4Qct_417: ;
              {
                {
                  NI64 k_196 = IL64(0);
                  NB8 X60Qx_451 = nextRun_0_bufycwoyy1(w_6);
                  if  (X60Qx_451) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_196 = (*w_6).i_0;
                        NI64 j_196 = (*w_6).j_0;
                        NI64 si_196 = IL64(1);
                        NI64 sj_196 = IL64(1);
                        NI64 last_196 = ((NI64)(k_196 + (*w_6).n_0));
                        if  (k_196 < last_196) {
                          while  (NIM_TRUE) {
                            {
                              NI16 X60Qx_452;
                              {
                                {
                                  X60Qx_452 = ((NI16)xs_16[i_196]);
                                  returnLabelX60Qh_837: ;}}
                              outs_57[k_196] = X60Qx_452;
                              i_196 = ((NI64)(i_196 + si_196));
                              j_196 = ((NI64)(j_196 + sj_196));
                              k_196 = ((NI64)(k_196 + IL64(1)));}
                            if (!(k_196 < last_196)) break;}}
                        ;
                        XC2QXB4Qlx_424: ;}
                      X60Qx_451 = nextRun_0_bufycwoyy1(w_6);
                      if (!(X60Qx_451)) break;}}
                  ;
                  XC2QXB4Qlx_422: ;}}
              goto XC2QXB4Qce_418;
              XC2QXB4Qcl_419: ;
              {
                if  ((!((*w_6).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_428;}
                ;
                XC2QXB4Qcz_429: ;
                if  ((!((*w_6).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_428;}
                ;
                XC2QXB4Qct_426: ;
                {
                  {
                    NI64 k_197 = IL64(0);
                    NB8 X60Qx_453 = nextRun_0_bufycwoyy1(w_6);
                    if  (X60Qx_453) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_197 = (*w_6).i_0;
                          NI64 j_197 = (*w_6).j_0;
                          NI64 si_197 = IL64(1);
                          NI64 sj_197 = IL64(0);
                          NI64 last_197 = ((NI64)(k_197 + (*w_6).n_0));
                          if  (k_197 < last_197) {
                            while  (NIM_TRUE) {
                              {
                                NI16 X60Qx_454;
                                {
                                  {
                                    X60Qx_454 = ((NI16)xs_16[i_197]);
                                    returnLabelX60Qh_840: ;}}
                                outs_57[k_197] = X60Qx_454;
                                i_197 = ((NI64)(i_197 + si_197));
                                j_197 = ((NI64)(j_197 + sj_197));
                                k_197 = ((NI64)(k_197 + IL64(1)));}
                              if (!(k_197 < last_197)) break;}}
                          ;
                          XC2QXB4Qlx_433: ;}
                        X60Qx_453 = nextRun_0_bufycwoyy1(w_6);
                        if (!(X60Qx_453)) break;}}
                    ;
                    XC2QXB4Qlx_431: ;}}
                goto XC2QXB4Qce_427;
                XC2QXB4Qcl_428: ;
                {
                  if  ((!((*w_6).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_437;}
                  ;
                  XC2QXB4Qcz_438: ;
                  if  ((!((*w_6).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_437;}
                  ;
                  XC2QXB4Qct_435: ;
                  {
                    {
                      NI64 k_198 = IL64(0);
                      NB8 X60Qx_455 = nextRun_0_bufycwoyy1(w_6);
                      if  (X60Qx_455) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_198 = (*w_6).i_0;
                            NI64 j_198 = (*w_6).j_0;
                            NI64 si_198 = IL64(0);
                            NI64 sj_198 = IL64(1);
                            NI64 last_198 = ((NI64)(k_198 + (*w_6).n_0));
                            if  (k_198 < last_198) {
                              while  (NIM_TRUE) {
                                {
                                  NI16 X60Qx_456;
                                  {
                                    {
                                      X60Qx_456 = ((NI16)xs_16[i_198]);
                                      returnLabelX60Qh_843: ;}}
                                  outs_57[k_198] = X60Qx_456;
                                  i_198 = ((NI64)(i_198 + si_198));
                                  j_198 = ((NI64)(j_198 + sj_198));
                                  k_198 = ((NI64)(k_198 + IL64(1)));}
                                if (!(k_198 < last_198)) break;}}
                            ;
                            XC2QXB4Qlx_442: ;}
                          X60Qx_455 = nextRun_0_bufycwoyy1(w_6);
                          if (!(X60Qx_455)) break;}}
                      ;
                      XC2QXB4Qlx_440: ;}}
                  goto XC2QXB4Qce_436;
                  XC2QXB4Qcl_437: ;
                  {
                    {
                      NI64 k_199 = IL64(0);
                      NB8 X60Qx_457 = nextRun_0_bufycwoyy1(w_6);
                      if  (X60Qx_457) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_199 = (*w_6).i_0;
                            NI64 j_199 = (*w_6).j_0;
                            NI64 si_199 = (*w_6).si_0;
                            NI64 sj_199 = (*w_6).sj_0;
                            NI64 last_199 = ((NI64)(k_199 + (*w_6).n_0));
                            if  (k_199 < last_199) {
                              while  (NIM_TRUE) {
                                {
                                  NI16 X60Qx_458;
                                  {
                                    {
                                      X60Qx_458 = ((NI16)xs_16[i_199]);
                                      returnLabelX60Qh_846: ;}}
                                  outs_57[k_199] = X60Qx_458;
                                  i_199 = ((NI64)(i_199 + si_199));
                                  j_199 = ((NI64)(j_199 + sj_199));
                                  k_199 = ((NI64)(k_199 + IL64(1)));}
                                if (!(k_199 < last_199)) break;}}
                            ;
                            XC2QXB4Qlx_447: ;}
                          X60Qx_457 = nextRun_0_bufycwoyy1(w_6);
                          if (!(X60Qx_457)) break;}}
                      ;
                      XC2QXB4Qlx_445: ;}}
                  XC2QXB4Qce_436: ;}
                XC2QXB4Qce_427: ;}
              XC2QXB4Qce_418: ;}}
          break;
          case IL64(3):
          {
            {
              NI32* outs_58;
              {
                {
                  outs_58 = (*(&(*o_6).d_00.i32_0)).first_0;
                  returnLabelX60Qh_849: ;}}
              NI64 outlen_58;
              {
                {
                  outlen_58 = (*(&(*o_6).d_00.i32_0)).count_0;
                  returnLabelX60Qh_852: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_14 = checkWalk_0_bufycwoyy1((&(*w_6)), xlen_15, ylen_15, outlen_58);
              if  (X60QcanRaise_14) {
                return X60QcanRaise_14;}
              ;
              if  ((!((*w_6).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_451;}
              ;
              XC2QXB4Qcz_452: ;
              if  ((!((*w_6).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_451;}
              ;
              XC2QXB4Qct_449: ;
              {
                {
                  NI64 k_200 = IL64(0);
                  NB8 X60Qx_459 = nextRun_0_bufycwoyy1(w_6);
                  if  (X60Qx_459) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_200 = (*w_6).i_0;
                        NI64 j_200 = (*w_6).j_0;
                        NI64 si_200 = IL64(1);
                        NI64 sj_200 = IL64(1);
                        NI64 last_200 = ((NI64)(k_200 + (*w_6).n_0));
                        if  (k_200 < last_200) {
                          while  (NIM_TRUE) {
                            {
                              NI32 X60Qx_460;
                              {
                                {
                                  X60Qx_460 = ((NI32)xs_16[i_200]);
                                  returnLabelX60Qh_855: ;}}
                              outs_58[k_200] = X60Qx_460;
                              i_200 = ((NI64)(i_200 + si_200));
                              j_200 = ((NI64)(j_200 + sj_200));
                              k_200 = ((NI64)(k_200 + IL64(1)));}
                            if (!(k_200 < last_200)) break;}}
                        ;
                        XC2QXB4Qlx_456: ;}
                      X60Qx_459 = nextRun_0_bufycwoyy1(w_6);
                      if (!(X60Qx_459)) break;}}
                  ;
                  XC2QXB4Qlx_454: ;}}
              goto XC2QXB4Qce_450;
              XC2QXB4Qcl_451: ;
              {
                if  ((!((*w_6).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_460;}
                ;
                XC2QXB4Qcz_461: ;
                if  ((!((*w_6).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_460;}
                ;
                XC2QXB4Qct_458: ;
                {
                  {
                    NI64 k_201 = IL64(0);
                    NB8 X60Qx_461 = nextRun_0_bufycwoyy1(w_6);
                    if  (X60Qx_461) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_201 = (*w_6).i_0;
                          NI64 j_201 = (*w_6).j_0;
                          NI64 si_201 = IL64(1);
                          NI64 sj_201 = IL64(0);
                          NI64 last_201 = ((NI64)(k_201 + (*w_6).n_0));
                          if  (k_201 < last_201) {
                            while  (NIM_TRUE) {
                              {
                                NI32 X60Qx_462;
                                {
                                  {
                                    X60Qx_462 = ((NI32)xs_16[i_201]);
                                    returnLabelX60Qh_858: ;}}
                                outs_58[k_201] = X60Qx_462;
                                i_201 = ((NI64)(i_201 + si_201));
                                j_201 = ((NI64)(j_201 + sj_201));
                                k_201 = ((NI64)(k_201 + IL64(1)));}
                              if (!(k_201 < last_201)) break;}}
                          ;
                          XC2QXB4Qlx_465: ;}
                        X60Qx_461 = nextRun_0_bufycwoyy1(w_6);
                        if (!(X60Qx_461)) break;}}
                    ;
                    XC2QXB4Qlx_463: ;}}
                goto XC2QXB4Qce_459;
                XC2QXB4Qcl_460: ;
                {
                  if  ((!((*w_6).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_469;}
                  ;
                  XC2QXB4Qcz_470: ;
                  if  ((!((*w_6).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_469;}
                  ;
                  XC2QXB4Qct_467: ;
                  {
                    {
                      NI64 k_202 = IL64(0);
                      NB8 X60Qx_463 = nextRun_0_bufycwoyy1(w_6);
                      if  (X60Qx_463) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_202 = (*w_6).i_0;
                            NI64 j_202 = (*w_6).j_0;
                            NI64 si_202 = IL64(0);
                            NI64 sj_202 = IL64(1);
                            NI64 last_202 = ((NI64)(k_202 + (*w_6).n_0));
                            if  (k_202 < last_202) {
                              while  (NIM_TRUE) {
                                {
                                  NI32 X60Qx_464;
                                  {
                                    {
                                      X60Qx_464 = ((NI32)xs_16[i_202]);
                                      returnLabelX60Qh_861: ;}}
                                  outs_58[k_202] = X60Qx_464;
                                  i_202 = ((NI64)(i_202 + si_202));
                                  j_202 = ((NI64)(j_202 + sj_202));
                                  k_202 = ((NI64)(k_202 + IL64(1)));}
                                if (!(k_202 < last_202)) break;}}
                            ;
                            XC2QXB4Qlx_474: ;}
                          X60Qx_463 = nextRun_0_bufycwoyy1(w_6);
                          if (!(X60Qx_463)) break;}}
                      ;
                      XC2QXB4Qlx_472: ;}}
                  goto XC2QXB4Qce_468;
                  XC2QXB4Qcl_469: ;
                  {
                    {
                      NI64 k_203 = IL64(0);
                      NB8 X60Qx_465 = nextRun_0_bufycwoyy1(w_6);
                      if  (X60Qx_465) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_203 = (*w_6).i_0;
                            NI64 j_203 = (*w_6).j_0;
                            NI64 si_203 = (*w_6).si_0;
                            NI64 sj_203 = (*w_6).sj_0;
                            NI64 last_203 = ((NI64)(k_203 + (*w_6).n_0));
                            if  (k_203 < last_203) {
                              while  (NIM_TRUE) {
                                {
                                  NI32 X60Qx_466;
                                  {
                                    {
                                      X60Qx_466 = ((NI32)xs_16[i_203]);
                                      returnLabelX60Qh_864: ;}}
                                  outs_58[k_203] = X60Qx_466;
                                  i_203 = ((NI64)(i_203 + si_203));
                                  j_203 = ((NI64)(j_203 + sj_203));
                                  k_203 = ((NI64)(k_203 + IL64(1)));}
                                if (!(k_203 < last_203)) break;}}
                            ;
                            XC2QXB4Qlx_479: ;}
                          X60Qx_465 = nextRun_0_bufycwoyy1(w_6);
                          if (!(X60Qx_465)) break;}}
                      ;
                      XC2QXB4Qlx_477: ;}}
                  XC2QXB4Qce_468: ;}
                XC2QXB4Qce_459: ;}
              XC2QXB4Qce_450: ;}}
          break;
          case IL64(4):
          {
            {
              NI64* outs_59;
              {
                {
                  outs_59 = (*(&(*o_6).d_00.i64_0)).first_0;
                  returnLabelX60Qh_867: ;}}
              NI64 outlen_59;
              {
                {
                  outlen_59 = (*(&(*o_6).d_00.i64_0)).count_0;
                  returnLabelX60Qh_870: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_15 = checkWalk_0_bufycwoyy1((&(*w_6)), xlen_15, ylen_15, outlen_59);
              if  (X60QcanRaise_15) {
                return X60QcanRaise_15;}
              ;
              if  ((!((*w_6).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_483;}
              ;
              XC2QXB4Qcz_484: ;
              if  ((!((*w_6).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_483;}
              ;
              XC2QXB4Qct_481: ;
              {
                {
                  NI64 k_204 = IL64(0);
                  NB8 X60Qx_467 = nextRun_0_bufycwoyy1(w_6);
                  if  (X60Qx_467) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_204 = (*w_6).i_0;
                        NI64 j_204 = (*w_6).j_0;
                        NI64 si_204 = IL64(1);
                        NI64 sj_204 = IL64(1);
                        NI64 last_204 = ((NI64)(k_204 + (*w_6).n_0));
                        if  (k_204 < last_204) {
                          while  (NIM_TRUE) {
                            {
                              NI64 X60Qx_468;
                              {
                                {
                                  X60Qx_468 = xs_16[i_204];
                                  returnLabelX60Qh_873: ;}}
                              outs_59[k_204] = X60Qx_468;
                              i_204 = ((NI64)(i_204 + si_204));
                              j_204 = ((NI64)(j_204 + sj_204));
                              k_204 = ((NI64)(k_204 + IL64(1)));}
                            if (!(k_204 < last_204)) break;}}
                        ;
                        XC2QXB4Qlx_488: ;}
                      X60Qx_467 = nextRun_0_bufycwoyy1(w_6);
                      if (!(X60Qx_467)) break;}}
                  ;
                  XC2QXB4Qlx_486: ;}}
              goto XC2QXB4Qce_482;
              XC2QXB4Qcl_483: ;
              {
                if  ((!((*w_6).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_492;}
                ;
                XC2QXB4Qcz_493: ;
                if  ((!((*w_6).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_492;}
                ;
                XC2QXB4Qct_490: ;
                {
                  {
                    NI64 k_205 = IL64(0);
                    NB8 X60Qx_469 = nextRun_0_bufycwoyy1(w_6);
                    if  (X60Qx_469) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_205 = (*w_6).i_0;
                          NI64 j_205 = (*w_6).j_0;
                          NI64 si_205 = IL64(1);
                          NI64 sj_205 = IL64(0);
                          NI64 last_205 = ((NI64)(k_205 + (*w_6).n_0));
                          if  (k_205 < last_205) {
                            while  (NIM_TRUE) {
                              {
                                NI64 X60Qx_470;
                                {
                                  {
                                    X60Qx_470 = xs_16[i_205];
                                    returnLabelX60Qh_876: ;}}
                                outs_59[k_205] = X60Qx_470;
                                i_205 = ((NI64)(i_205 + si_205));
                                j_205 = ((NI64)(j_205 + sj_205));
                                k_205 = ((NI64)(k_205 + IL64(1)));}
                              if (!(k_205 < last_205)) break;}}
                          ;
                          XC2QXB4Qlx_497: ;}
                        X60Qx_469 = nextRun_0_bufycwoyy1(w_6);
                        if (!(X60Qx_469)) break;}}
                    ;
                    XC2QXB4Qlx_495: ;}}
                goto XC2QXB4Qce_491;
                XC2QXB4Qcl_492: ;
                {
                  if  ((!((*w_6).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_501;}
                  ;
                  XC2QXB4Qcz_502: ;
                  if  ((!((*w_6).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_501;}
                  ;
                  XC2QXB4Qct_499: ;
                  {
                    {
                      NI64 k_206 = IL64(0);
                      NB8 X60Qx_471 = nextRun_0_bufycwoyy1(w_6);
                      if  (X60Qx_471) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_206 = (*w_6).i_0;
                            NI64 j_206 = (*w_6).j_0;
                            NI64 si_206 = IL64(0);
                            NI64 sj_206 = IL64(1);
                            NI64 last_206 = ((NI64)(k_206 + (*w_6).n_0));
                            if  (k_206 < last_206) {
                              while  (NIM_TRUE) {
                                {
                                  NI64 X60Qx_472;
                                  {
                                    {
                                      X60Qx_472 = xs_16[i_206];
                                      returnLabelX60Qh_879: ;}}
                                  outs_59[k_206] = X60Qx_472;
                                  i_206 = ((NI64)(i_206 + si_206));
                                  j_206 = ((NI64)(j_206 + sj_206));
                                  k_206 = ((NI64)(k_206 + IL64(1)));}
                                if (!(k_206 < last_206)) break;}}
                            ;
                            XC2QXB4Qlx_506: ;}
                          X60Qx_471 = nextRun_0_bufycwoyy1(w_6);
                          if (!(X60Qx_471)) break;}}
                      ;
                      XC2QXB4Qlx_504: ;}}
                  goto XC2QXB4Qce_500;
                  XC2QXB4Qcl_501: ;
                  {
                    {
                      NI64 k_207 = IL64(0);
                      NB8 X60Qx_473 = nextRun_0_bufycwoyy1(w_6);
                      if  (X60Qx_473) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_207 = (*w_6).i_0;
                            NI64 j_207 = (*w_6).j_0;
                            NI64 si_207 = (*w_6).si_0;
                            NI64 sj_207 = (*w_6).sj_0;
                            NI64 last_207 = ((NI64)(k_207 + (*w_6).n_0));
                            if  (k_207 < last_207) {
                              while  (NIM_TRUE) {
                                {
                                  NI64 X60Qx_474;
                                  {
                                    {
                                      X60Qx_474 = xs_16[i_207];
                                      returnLabelX60Qh_882: ;}}
                                  outs_59[k_207] = X60Qx_474;
                                  i_207 = ((NI64)(i_207 + si_207));
                                  j_207 = ((NI64)(j_207 + sj_207));
                                  k_207 = ((NI64)(k_207 + IL64(1)));}
                                if (!(k_207 < last_207)) break;}}
                            ;
                            XC2QXB4Qlx_511: ;}
                          X60Qx_473 = nextRun_0_bufycwoyy1(w_6);
                          if (!(X60Qx_473)) break;}}
                      ;
                      XC2QXB4Qlx_509: ;}}
                  XC2QXB4Qce_500: ;}
                XC2QXB4Qce_491: ;}
              XC2QXB4Qce_482: ;}}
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
ErrorCode_0_sysvq0asl signedToUnsigned_0_casgqvlte(Walk_0_bufycwoyy1* w_7, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* x_7, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* o_7){
  switch ((*x_7).d_00.dtype_0){
    case IL64(1):
    {
      {
        NI8* xs_17;
        {
          {
            xs_17 = (*(&(*x_7).d_00.i8_0)).first_0;
            returnLabelX60Qh_885: ;}}
        NI8* ys_16;
        {
          {
            ys_16 = (*(&(*x_7).d_00.i8_0)).first_0;
            returnLabelX60Qh_888: ;}}
        NI8* os_8;
        {
          {
            os_8 = (*(&(*x_7).d_00.i8_0)).first_0;
            returnLabelX60Qh_891: ;}}
        NI64 xlen_16;
        {
          {
            xlen_16 = (*(&(*x_7).d_00.i8_0)).count_0;
            returnLabelX60Qh_894: ;}}
        NI64 ylen_16;
        {
          {
            ylen_16 = (*(&(*x_7).d_00.i8_0)).count_0;
            returnLabelX60Qh_897: ;}}
        NI64 olen_16;
        {
          {
            olen_16 = (*(&(*x_7).d_00.i8_0)).count_0;
            returnLabelX60Qh_900: ;}}
        switch ((*o_7).d_00.dtype_0){
          case IL64(5):
          {
            {
              NU8* outs_64;
              {
                {
                  outs_64 = (*(&(*o_7).d_00.u8_0)).first_0;
                  returnLabelX60Qh_903: ;}}
              NI64 outlen_64;
              {
                {
                  outlen_64 = (*(&(*o_7).d_00.u8_0)).count_0;
                  returnLabelX60Qh_906: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_0 = checkWalk_0_bufycwoyy1((&(*w_7)), xlen_16, ylen_16, outlen_64);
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
                  NI64 k_208 = IL64(0);
                  NB8 X60Qx_475 = nextRun_0_bufycwoyy1(w_7);
                  if  (X60Qx_475) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_208 = (*w_7).i_0;
                        NI64 j_208 = (*w_7).j_0;
                        NI64 si_208 = IL64(1);
                        NI64 sj_208 = IL64(1);
                        NI64 last_208 = ((NI64)(k_208 + (*w_7).n_0));
                        if  (k_208 < last_208) {
                          while  (NIM_TRUE) {
                            {
                              NU8 X60Qx_476;
                              {
                                NI64 xX60Qh_907 = ((NI64)xs_17[i_208]);
                                {
                                  X60Qx_476 = ((NU8)xX60Qh_907);
                                  returnLabelX60Qh_909: ;}}
                              outs_64[k_208] = X60Qx_476;
                              i_208 = ((NI64)(i_208 + si_208));
                              j_208 = ((NI64)(j_208 + sj_208));
                              k_208 = ((NI64)(k_208 + IL64(1)));}
                            if (!(k_208 < last_208)) break;}}
                        ;
                        XC2QXB4Qlx_8: ;}
                      X60Qx_475 = nextRun_0_bufycwoyy1(w_7);
                      if (!(X60Qx_475)) break;}}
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
                    NI64 k_209 = IL64(0);
                    NB8 X60Qx_477 = nextRun_0_bufycwoyy1(w_7);
                    if  (X60Qx_477) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_209 = (*w_7).i_0;
                          NI64 j_209 = (*w_7).j_0;
                          NI64 si_209 = IL64(1);
                          NI64 sj_209 = IL64(0);
                          NI64 last_209 = ((NI64)(k_209 + (*w_7).n_0));
                          if  (k_209 < last_209) {
                            while  (NIM_TRUE) {
                              {
                                NU8 X60Qx_478;
                                {
                                  NI64 xX60Qh_910 = ((NI64)xs_17[i_209]);
                                  {
                                    X60Qx_478 = ((NU8)xX60Qh_910);
                                    returnLabelX60Qh_912: ;}}
                                outs_64[k_209] = X60Qx_478;
                                i_209 = ((NI64)(i_209 + si_209));
                                j_209 = ((NI64)(j_209 + sj_209));
                                k_209 = ((NI64)(k_209 + IL64(1)));}
                              if (!(k_209 < last_209)) break;}}
                          ;
                          XC2QXB4Qlx_17: ;}
                        X60Qx_477 = nextRun_0_bufycwoyy1(w_7);
                        if (!(X60Qx_477)) break;}}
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
                      NI64 k_210 = IL64(0);
                      NB8 X60Qx_479 = nextRun_0_bufycwoyy1(w_7);
                      if  (X60Qx_479) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_210 = (*w_7).i_0;
                            NI64 j_210 = (*w_7).j_0;
                            NI64 si_210 = IL64(0);
                            NI64 sj_210 = IL64(1);
                            NI64 last_210 = ((NI64)(k_210 + (*w_7).n_0));
                            if  (k_210 < last_210) {
                              while  (NIM_TRUE) {
                                {
                                  NU8 X60Qx_480;
                                  {
                                    NI64 xX60Qh_913 = ((NI64)xs_17[i_210]);
                                    {
                                      X60Qx_480 = ((NU8)xX60Qh_913);
                                      returnLabelX60Qh_915: ;}}
                                  outs_64[k_210] = X60Qx_480;
                                  i_210 = ((NI64)(i_210 + si_210));
                                  j_210 = ((NI64)(j_210 + sj_210));
                                  k_210 = ((NI64)(k_210 + IL64(1)));}
                                if (!(k_210 < last_210)) break;}}
                            ;
                            XC2QXB4Qlx_26: ;}
                          X60Qx_479 = nextRun_0_bufycwoyy1(w_7);
                          if (!(X60Qx_479)) break;}}
                      ;
                      XC2QXB4Qlx_24: ;}}
                  goto XC2QXB4Qce_20;
                  XC2QXB4Qcl_21: ;
                  {
                    {
                      NI64 k_211 = IL64(0);
                      NB8 X60Qx_481 = nextRun_0_bufycwoyy1(w_7);
                      if  (X60Qx_481) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_211 = (*w_7).i_0;
                            NI64 j_211 = (*w_7).j_0;
                            NI64 si_211 = (*w_7).si_0;
                            NI64 sj_211 = (*w_7).sj_0;
                            NI64 last_211 = ((NI64)(k_211 + (*w_7).n_0));
                            if  (k_211 < last_211) {
                              while  (NIM_TRUE) {
                                {
                                  NU8 X60Qx_482;
                                  {
                                    NI64 xX60Qh_916 = ((NI64)xs_17[i_211]);
                                    {
                                      X60Qx_482 = ((NU8)xX60Qh_916);
                                      returnLabelX60Qh_918: ;}}
                                  outs_64[k_211] = X60Qx_482;
                                  i_211 = ((NI64)(i_211 + si_211));
                                  j_211 = ((NI64)(j_211 + sj_211));
                                  k_211 = ((NI64)(k_211 + IL64(1)));}
                                if (!(k_211 < last_211)) break;}}
                            ;
                            XC2QXB4Qlx_31: ;}
                          X60Qx_481 = nextRun_0_bufycwoyy1(w_7);
                          if (!(X60Qx_481)) break;}}
                      ;
                      XC2QXB4Qlx_29: ;}}
                  XC2QXB4Qce_20: ;}
                XC2QXB4Qce_11: ;}
              XC2QXB4Qce_2: ;}}
          break;
          case IL64(6):
          {
            {
              NU16* outs_65;
              {
                {
                  outs_65 = (*(&(*o_7).d_00.u16_0)).first_0;
                  returnLabelX60Qh_921: ;}}
              NI64 outlen_65;
              {
                {
                  outlen_65 = (*(&(*o_7).d_00.u16_0)).count_0;
                  returnLabelX60Qh_924: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_1 = checkWalk_0_bufycwoyy1((&(*w_7)), xlen_16, ylen_16, outlen_65);
              if  (X60QcanRaise_1) {
                return X60QcanRaise_1;}
              ;
              if  ((!((*w_7).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_35;}
              ;
              XC2QXB4Qcz_36: ;
              if  ((!((*w_7).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_35;}
              ;
              XC2QXB4Qct_33: ;
              {
                {
                  NI64 k_212 = IL64(0);
                  NB8 X60Qx_483 = nextRun_0_bufycwoyy1(w_7);
                  if  (X60Qx_483) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_212 = (*w_7).i_0;
                        NI64 j_212 = (*w_7).j_0;
                        NI64 si_212 = IL64(1);
                        NI64 sj_212 = IL64(1);
                        NI64 last_212 = ((NI64)(k_212 + (*w_7).n_0));
                        if  (k_212 < last_212) {
                          while  (NIM_TRUE) {
                            {
                              NU16 X60Qx_484;
                              {
                                NI64 xX60Qh_925 = ((NI64)xs_17[i_212]);
                                {
                                  X60Qx_484 = ((NU16)xX60Qh_925);
                                  returnLabelX60Qh_927: ;}}
                              outs_65[k_212] = X60Qx_484;
                              i_212 = ((NI64)(i_212 + si_212));
                              j_212 = ((NI64)(j_212 + sj_212));
                              k_212 = ((NI64)(k_212 + IL64(1)));}
                            if (!(k_212 < last_212)) break;}}
                        ;
                        XC2QXB4Qlx_40: ;}
                      X60Qx_483 = nextRun_0_bufycwoyy1(w_7);
                      if (!(X60Qx_483)) break;}}
                  ;
                  XC2QXB4Qlx_38: ;}}
              goto XC2QXB4Qce_34;
              XC2QXB4Qcl_35: ;
              {
                if  ((!((*w_7).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_44;}
                ;
                XC2QXB4Qcz_45: ;
                if  ((!((*w_7).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_44;}
                ;
                XC2QXB4Qct_42: ;
                {
                  {
                    NI64 k_213 = IL64(0);
                    NB8 X60Qx_485 = nextRun_0_bufycwoyy1(w_7);
                    if  (X60Qx_485) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_213 = (*w_7).i_0;
                          NI64 j_213 = (*w_7).j_0;
                          NI64 si_213 = IL64(1);
                          NI64 sj_213 = IL64(0);
                          NI64 last_213 = ((NI64)(k_213 + (*w_7).n_0));
                          if  (k_213 < last_213) {
                            while  (NIM_TRUE) {
                              {
                                NU16 X60Qx_486;
                                {
                                  NI64 xX60Qh_928 = ((NI64)xs_17[i_213]);
                                  {
                                    X60Qx_486 = ((NU16)xX60Qh_928);
                                    returnLabelX60Qh_930: ;}}
                                outs_65[k_213] = X60Qx_486;
                                i_213 = ((NI64)(i_213 + si_213));
                                j_213 = ((NI64)(j_213 + sj_213));
                                k_213 = ((NI64)(k_213 + IL64(1)));}
                              if (!(k_213 < last_213)) break;}}
                          ;
                          XC2QXB4Qlx_49: ;}
                        X60Qx_485 = nextRun_0_bufycwoyy1(w_7);
                        if (!(X60Qx_485)) break;}}
                    ;
                    XC2QXB4Qlx_47: ;}}
                goto XC2QXB4Qce_43;
                XC2QXB4Qcl_44: ;
                {
                  if  ((!((*w_7).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_53;}
                  ;
                  XC2QXB4Qcz_54: ;
                  if  ((!((*w_7).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_53;}
                  ;
                  XC2QXB4Qct_51: ;
                  {
                    {
                      NI64 k_214 = IL64(0);
                      NB8 X60Qx_487 = nextRun_0_bufycwoyy1(w_7);
                      if  (X60Qx_487) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_214 = (*w_7).i_0;
                            NI64 j_214 = (*w_7).j_0;
                            NI64 si_214 = IL64(0);
                            NI64 sj_214 = IL64(1);
                            NI64 last_214 = ((NI64)(k_214 + (*w_7).n_0));
                            if  (k_214 < last_214) {
                              while  (NIM_TRUE) {
                                {
                                  NU16 X60Qx_488;
                                  {
                                    NI64 xX60Qh_931 = ((NI64)xs_17[i_214]);
                                    {
                                      X60Qx_488 = ((NU16)xX60Qh_931);
                                      returnLabelX60Qh_933: ;}}
                                  outs_65[k_214] = X60Qx_488;
                                  i_214 = ((NI64)(i_214 + si_214));
                                  j_214 = ((NI64)(j_214 + sj_214));
                                  k_214 = ((NI64)(k_214 + IL64(1)));}
                                if (!(k_214 < last_214)) break;}}
                            ;
                            XC2QXB4Qlx_58: ;}
                          X60Qx_487 = nextRun_0_bufycwoyy1(w_7);
                          if (!(X60Qx_487)) break;}}
                      ;
                      XC2QXB4Qlx_56: ;}}
                  goto XC2QXB4Qce_52;
                  XC2QXB4Qcl_53: ;
                  {
                    {
                      NI64 k_215 = IL64(0);
                      NB8 X60Qx_489 = nextRun_0_bufycwoyy1(w_7);
                      if  (X60Qx_489) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_215 = (*w_7).i_0;
                            NI64 j_215 = (*w_7).j_0;
                            NI64 si_215 = (*w_7).si_0;
                            NI64 sj_215 = (*w_7).sj_0;
                            NI64 last_215 = ((NI64)(k_215 + (*w_7).n_0));
                            if  (k_215 < last_215) {
                              while  (NIM_TRUE) {
                                {
                                  NU16 X60Qx_490;
                                  {
                                    NI64 xX60Qh_934 = ((NI64)xs_17[i_215]);
                                    {
                                      X60Qx_490 = ((NU16)xX60Qh_934);
                                      returnLabelX60Qh_936: ;}}
                                  outs_65[k_215] = X60Qx_490;
                                  i_215 = ((NI64)(i_215 + si_215));
                                  j_215 = ((NI64)(j_215 + sj_215));
                                  k_215 = ((NI64)(k_215 + IL64(1)));}
                                if (!(k_215 < last_215)) break;}}
                            ;
                            XC2QXB4Qlx_63: ;}
                          X60Qx_489 = nextRun_0_bufycwoyy1(w_7);
                          if (!(X60Qx_489)) break;}}
                      ;
                      XC2QXB4Qlx_61: ;}}
                  XC2QXB4Qce_52: ;}
                XC2QXB4Qce_43: ;}
              XC2QXB4Qce_34: ;}}
          break;
          case IL64(7):
          {
            {
              NU32* outs_66;
              {
                {
                  outs_66 = (*(&(*o_7).d_00.u32_0)).first_0;
                  returnLabelX60Qh_939: ;}}
              NI64 outlen_66;
              {
                {
                  outlen_66 = (*(&(*o_7).d_00.u32_0)).count_0;
                  returnLabelX60Qh_942: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_2 = checkWalk_0_bufycwoyy1((&(*w_7)), xlen_16, ylen_16, outlen_66);
              if  (X60QcanRaise_2) {
                return X60QcanRaise_2;}
              ;
              if  ((!((*w_7).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_67;}
              ;
              XC2QXB4Qcz_68: ;
              if  ((!((*w_7).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_67;}
              ;
              XC2QXB4Qct_65: ;
              {
                {
                  NI64 k_216 = IL64(0);
                  NB8 X60Qx_491 = nextRun_0_bufycwoyy1(w_7);
                  if  (X60Qx_491) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_216 = (*w_7).i_0;
                        NI64 j_216 = (*w_7).j_0;
                        NI64 si_216 = IL64(1);
                        NI64 sj_216 = IL64(1);
                        NI64 last_216 = ((NI64)(k_216 + (*w_7).n_0));
                        if  (k_216 < last_216) {
                          while  (NIM_TRUE) {
                            {
                              NU32 X60Qx_492;
                              {
                                NI64 xX60Qh_943 = ((NI64)xs_17[i_216]);
                                {
                                  X60Qx_492 = ((NU32)xX60Qh_943);
                                  returnLabelX60Qh_945: ;}}
                              outs_66[k_216] = X60Qx_492;
                              i_216 = ((NI64)(i_216 + si_216));
                              j_216 = ((NI64)(j_216 + sj_216));
                              k_216 = ((NI64)(k_216 + IL64(1)));}
                            if (!(k_216 < last_216)) break;}}
                        ;
                        XC2QXB4Qlx_72: ;}
                      X60Qx_491 = nextRun_0_bufycwoyy1(w_7);
                      if (!(X60Qx_491)) break;}}
                  ;
                  XC2QXB4Qlx_70: ;}}
              goto XC2QXB4Qce_66;
              XC2QXB4Qcl_67: ;
              {
                if  ((!((*w_7).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_76;}
                ;
                XC2QXB4Qcz_77: ;
                if  ((!((*w_7).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_76;}
                ;
                XC2QXB4Qct_74: ;
                {
                  {
                    NI64 k_217 = IL64(0);
                    NB8 X60Qx_493 = nextRun_0_bufycwoyy1(w_7);
                    if  (X60Qx_493) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_217 = (*w_7).i_0;
                          NI64 j_217 = (*w_7).j_0;
                          NI64 si_217 = IL64(1);
                          NI64 sj_217 = IL64(0);
                          NI64 last_217 = ((NI64)(k_217 + (*w_7).n_0));
                          if  (k_217 < last_217) {
                            while  (NIM_TRUE) {
                              {
                                NU32 X60Qx_494;
                                {
                                  NI64 xX60Qh_946 = ((NI64)xs_17[i_217]);
                                  {
                                    X60Qx_494 = ((NU32)xX60Qh_946);
                                    returnLabelX60Qh_948: ;}}
                                outs_66[k_217] = X60Qx_494;
                                i_217 = ((NI64)(i_217 + si_217));
                                j_217 = ((NI64)(j_217 + sj_217));
                                k_217 = ((NI64)(k_217 + IL64(1)));}
                              if (!(k_217 < last_217)) break;}}
                          ;
                          XC2QXB4Qlx_81: ;}
                        X60Qx_493 = nextRun_0_bufycwoyy1(w_7);
                        if (!(X60Qx_493)) break;}}
                    ;
                    XC2QXB4Qlx_79: ;}}
                goto XC2QXB4Qce_75;
                XC2QXB4Qcl_76: ;
                {
                  if  ((!((*w_7).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_85;}
                  ;
                  XC2QXB4Qcz_86: ;
                  if  ((!((*w_7).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_85;}
                  ;
                  XC2QXB4Qct_83: ;
                  {
                    {
                      NI64 k_218 = IL64(0);
                      NB8 X60Qx_495 = nextRun_0_bufycwoyy1(w_7);
                      if  (X60Qx_495) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_218 = (*w_7).i_0;
                            NI64 j_218 = (*w_7).j_0;
                            NI64 si_218 = IL64(0);
                            NI64 sj_218 = IL64(1);
                            NI64 last_218 = ((NI64)(k_218 + (*w_7).n_0));
                            if  (k_218 < last_218) {
                              while  (NIM_TRUE) {
                                {
                                  NU32 X60Qx_496;
                                  {
                                    NI64 xX60Qh_949 = ((NI64)xs_17[i_218]);
                                    {
                                      X60Qx_496 = ((NU32)xX60Qh_949);
                                      returnLabelX60Qh_951: ;}}
                                  outs_66[k_218] = X60Qx_496;
                                  i_218 = ((NI64)(i_218 + si_218));
                                  j_218 = ((NI64)(j_218 + sj_218));
                                  k_218 = ((NI64)(k_218 + IL64(1)));}
                                if (!(k_218 < last_218)) break;}}
                            ;
                            XC2QXB4Qlx_90: ;}
                          X60Qx_495 = nextRun_0_bufycwoyy1(w_7);
                          if (!(X60Qx_495)) break;}}
                      ;
                      XC2QXB4Qlx_88: ;}}
                  goto XC2QXB4Qce_84;
                  XC2QXB4Qcl_85: ;
                  {
                    {
                      NI64 k_219 = IL64(0);
                      NB8 X60Qx_497 = nextRun_0_bufycwoyy1(w_7);
                      if  (X60Qx_497) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_219 = (*w_7).i_0;
                            NI64 j_219 = (*w_7).j_0;
                            NI64 si_219 = (*w_7).si_0;
                            NI64 sj_219 = (*w_7).sj_0;
                            NI64 last_219 = ((NI64)(k_219 + (*w_7).n_0));
                            if  (k_219 < last_219) {
                              while  (NIM_TRUE) {
                                {
                                  NU32 X60Qx_498;
                                  {
                                    NI64 xX60Qh_952 = ((NI64)xs_17[i_219]);
                                    {
                                      X60Qx_498 = ((NU32)xX60Qh_952);
                                      returnLabelX60Qh_954: ;}}
                                  outs_66[k_219] = X60Qx_498;
                                  i_219 = ((NI64)(i_219 + si_219));
                                  j_219 = ((NI64)(j_219 + sj_219));
                                  k_219 = ((NI64)(k_219 + IL64(1)));}
                                if (!(k_219 < last_219)) break;}}
                            ;
                            XC2QXB4Qlx_95: ;}
                          X60Qx_497 = nextRun_0_bufycwoyy1(w_7);
                          if (!(X60Qx_497)) break;}}
                      ;
                      XC2QXB4Qlx_93: ;}}
                  XC2QXB4Qce_84: ;}
                XC2QXB4Qce_75: ;}
              XC2QXB4Qce_66: ;}}
          break;
          case IL64(8):
          {
            {
              NU64* outs_67;
              {
                {
                  outs_67 = (*(&(*o_7).d_00.u64_0)).first_0;
                  returnLabelX60Qh_957: ;}}
              NI64 outlen_67;
              {
                {
                  outlen_67 = (*(&(*o_7).d_00.u64_0)).count_0;
                  returnLabelX60Qh_960: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_3 = checkWalk_0_bufycwoyy1((&(*w_7)), xlen_16, ylen_16, outlen_67);
              if  (X60QcanRaise_3) {
                return X60QcanRaise_3;}
              ;
              if  ((!((*w_7).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_99;}
              ;
              XC2QXB4Qcz_100: ;
              if  ((!((*w_7).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_99;}
              ;
              XC2QXB4Qct_97: ;
              {
                {
                  NI64 k_220 = IL64(0);
                  NB8 X60Qx_499 = nextRun_0_bufycwoyy1(w_7);
                  if  (X60Qx_499) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_220 = (*w_7).i_0;
                        NI64 j_220 = (*w_7).j_0;
                        NI64 si_220 = IL64(1);
                        NI64 sj_220 = IL64(1);
                        NI64 last_220 = ((NI64)(k_220 + (*w_7).n_0));
                        if  (k_220 < last_220) {
                          while  (NIM_TRUE) {
                            {
                              NU64 X60Qx_500;
                              {
                                NI64 xX60Qh_961 = ((NI64)xs_17[i_220]);
                                {
                                  X60Qx_500 = ((NU64)xX60Qh_961);
                                  returnLabelX60Qh_963: ;}}
                              outs_67[k_220] = X60Qx_500;
                              i_220 = ((NI64)(i_220 + si_220));
                              j_220 = ((NI64)(j_220 + sj_220));
                              k_220 = ((NI64)(k_220 + IL64(1)));}
                            if (!(k_220 < last_220)) break;}}
                        ;
                        XC2QXB4Qlx_104: ;}
                      X60Qx_499 = nextRun_0_bufycwoyy1(w_7);
                      if (!(X60Qx_499)) break;}}
                  ;
                  XC2QXB4Qlx_102: ;}}
              goto XC2QXB4Qce_98;
              XC2QXB4Qcl_99: ;
              {
                if  ((!((*w_7).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_108;}
                ;
                XC2QXB4Qcz_109: ;
                if  ((!((*w_7).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_108;}
                ;
                XC2QXB4Qct_106: ;
                {
                  {
                    NI64 k_221 = IL64(0);
                    NB8 X60Qx_501 = nextRun_0_bufycwoyy1(w_7);
                    if  (X60Qx_501) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_221 = (*w_7).i_0;
                          NI64 j_221 = (*w_7).j_0;
                          NI64 si_221 = IL64(1);
                          NI64 sj_221 = IL64(0);
                          NI64 last_221 = ((NI64)(k_221 + (*w_7).n_0));
                          if  (k_221 < last_221) {
                            while  (NIM_TRUE) {
                              {
                                NU64 X60Qx_502;
                                {
                                  NI64 xX60Qh_964 = ((NI64)xs_17[i_221]);
                                  {
                                    X60Qx_502 = ((NU64)xX60Qh_964);
                                    returnLabelX60Qh_966: ;}}
                                outs_67[k_221] = X60Qx_502;
                                i_221 = ((NI64)(i_221 + si_221));
                                j_221 = ((NI64)(j_221 + sj_221));
                                k_221 = ((NI64)(k_221 + IL64(1)));}
                              if (!(k_221 < last_221)) break;}}
                          ;
                          XC2QXB4Qlx_113: ;}
                        X60Qx_501 = nextRun_0_bufycwoyy1(w_7);
                        if (!(X60Qx_501)) break;}}
                    ;
                    XC2QXB4Qlx_111: ;}}
                goto XC2QXB4Qce_107;
                XC2QXB4Qcl_108: ;
                {
                  if  ((!((*w_7).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_117;}
                  ;
                  XC2QXB4Qcz_118: ;
                  if  ((!((*w_7).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_117;}
                  ;
                  XC2QXB4Qct_115: ;
                  {
                    {
                      NI64 k_222 = IL64(0);
                      NB8 X60Qx_503 = nextRun_0_bufycwoyy1(w_7);
                      if  (X60Qx_503) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_222 = (*w_7).i_0;
                            NI64 j_222 = (*w_7).j_0;
                            NI64 si_222 = IL64(0);
                            NI64 sj_222 = IL64(1);
                            NI64 last_222 = ((NI64)(k_222 + (*w_7).n_0));
                            if  (k_222 < last_222) {
                              while  (NIM_TRUE) {
                                {
                                  NU64 X60Qx_504;
                                  {
                                    NI64 xX60Qh_967 = ((NI64)xs_17[i_222]);
                                    {
                                      X60Qx_504 = ((NU64)xX60Qh_967);
                                      returnLabelX60Qh_969: ;}}
                                  outs_67[k_222] = X60Qx_504;
                                  i_222 = ((NI64)(i_222 + si_222));
                                  j_222 = ((NI64)(j_222 + sj_222));
                                  k_222 = ((NI64)(k_222 + IL64(1)));}
                                if (!(k_222 < last_222)) break;}}
                            ;
                            XC2QXB4Qlx_122: ;}
                          X60Qx_503 = nextRun_0_bufycwoyy1(w_7);
                          if (!(X60Qx_503)) break;}}
                      ;
                      XC2QXB4Qlx_120: ;}}
                  goto XC2QXB4Qce_116;
                  XC2QXB4Qcl_117: ;
                  {
                    {
                      NI64 k_223 = IL64(0);
                      NB8 X60Qx_505 = nextRun_0_bufycwoyy1(w_7);
                      if  (X60Qx_505) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_223 = (*w_7).i_0;
                            NI64 j_223 = (*w_7).j_0;
                            NI64 si_223 = (*w_7).si_0;
                            NI64 sj_223 = (*w_7).sj_0;
                            NI64 last_223 = ((NI64)(k_223 + (*w_7).n_0));
                            if  (k_223 < last_223) {
                              while  (NIM_TRUE) {
                                {
                                  NU64 X60Qx_506;
                                  {
                                    NI64 xX60Qh_970 = ((NI64)xs_17[i_223]);
                                    {
                                      X60Qx_506 = ((NU64)xX60Qh_970);
                                      returnLabelX60Qh_972: ;}}
                                  outs_67[k_223] = X60Qx_506;
                                  i_223 = ((NI64)(i_223 + si_223));
                                  j_223 = ((NI64)(j_223 + sj_223));
                                  k_223 = ((NI64)(k_223 + IL64(1)));}
                                if (!(k_223 < last_223)) break;}}
                            ;
                            XC2QXB4Qlx_127: ;}
                          X60Qx_505 = nextRun_0_bufycwoyy1(w_7);
                          if (!(X60Qx_505)) break;}}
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
    case IL64(2):
    {
      {
        NI16* xs_18;
        {
          {
            xs_18 = (*(&(*x_7).d_00.i16_0)).first_0;
            returnLabelX60Qh_975: ;}}
        NI16* ys_17;
        {
          {
            ys_17 = (*(&(*x_7).d_00.i16_0)).first_0;
            returnLabelX60Qh_978: ;}}
        NI16* os_9;
        {
          {
            os_9 = (*(&(*x_7).d_00.i16_0)).first_0;
            returnLabelX60Qh_981: ;}}
        NI64 xlen_17;
        {
          {
            xlen_17 = (*(&(*x_7).d_00.i16_0)).count_0;
            returnLabelX60Qh_984: ;}}
        NI64 ylen_17;
        {
          {
            ylen_17 = (*(&(*x_7).d_00.i16_0)).count_0;
            returnLabelX60Qh_987: ;}}
        NI64 olen_17;
        {
          {
            olen_17 = (*(&(*x_7).d_00.i16_0)).count_0;
            returnLabelX60Qh_990: ;}}
        switch ((*o_7).d_00.dtype_0){
          case IL64(5):
          {
            {
              NU8* outs_68;
              {
                {
                  outs_68 = (*(&(*o_7).d_00.u8_0)).first_0;
                  returnLabelX60Qh_993: ;}}
              NI64 outlen_68;
              {
                {
                  outlen_68 = (*(&(*o_7).d_00.u8_0)).count_0;
                  returnLabelX60Qh_996: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_4 = checkWalk_0_bufycwoyy1((&(*w_7)), xlen_17, ylen_17, outlen_68);
              if  (X60QcanRaise_4) {
                return X60QcanRaise_4;}
              ;
              if  ((!((*w_7).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_131;}
              ;
              XC2QXB4Qcz_132: ;
              if  ((!((*w_7).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_131;}
              ;
              XC2QXB4Qct_129: ;
              {
                {
                  NI64 k_224 = IL64(0);
                  NB8 X60Qx_507 = nextRun_0_bufycwoyy1(w_7);
                  if  (X60Qx_507) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_224 = (*w_7).i_0;
                        NI64 j_224 = (*w_7).j_0;
                        NI64 si_224 = IL64(1);
                        NI64 sj_224 = IL64(1);
                        NI64 last_224 = ((NI64)(k_224 + (*w_7).n_0));
                        if  (k_224 < last_224) {
                          while  (NIM_TRUE) {
                            {
                              NU8 X60Qx_508;
                              {
                                NI64 xX60Qh_997 = ((NI64)xs_18[i_224]);
                                {
                                  X60Qx_508 = ((NU8)xX60Qh_997);
                                  returnLabelX60Qh_999: ;}}
                              outs_68[k_224] = X60Qx_508;
                              i_224 = ((NI64)(i_224 + si_224));
                              j_224 = ((NI64)(j_224 + sj_224));
                              k_224 = ((NI64)(k_224 + IL64(1)));}
                            if (!(k_224 < last_224)) break;}}
                        ;
                        XC2QXB4Qlx_136: ;}
                      X60Qx_507 = nextRun_0_bufycwoyy1(w_7);
                      if (!(X60Qx_507)) break;}}
                  ;
                  XC2QXB4Qlx_134: ;}}
              goto XC2QXB4Qce_130;
              XC2QXB4Qcl_131: ;
              {
                if  ((!((*w_7).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_140;}
                ;
                XC2QXB4Qcz_141: ;
                if  ((!((*w_7).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_140;}
                ;
                XC2QXB4Qct_138: ;
                {
                  {
                    NI64 k_225 = IL64(0);
                    NB8 X60Qx_509 = nextRun_0_bufycwoyy1(w_7);
                    if  (X60Qx_509) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_225 = (*w_7).i_0;
                          NI64 j_225 = (*w_7).j_0;
                          NI64 si_225 = IL64(1);
                          NI64 sj_225 = IL64(0);
                          NI64 last_225 = ((NI64)(k_225 + (*w_7).n_0));
                          if  (k_225 < last_225) {
                            while  (NIM_TRUE) {
                              {
                                NU8 X60Qx_510;
                                {
                                  NI64 xX60Qh_1000 = ((NI64)xs_18[i_225]);
                                  {
                                    X60Qx_510 = ((NU8)xX60Qh_1000);
                                    returnLabelX60Qh_1002: ;}}
                                outs_68[k_225] = X60Qx_510;
                                i_225 = ((NI64)(i_225 + si_225));
                                j_225 = ((NI64)(j_225 + sj_225));
                                k_225 = ((NI64)(k_225 + IL64(1)));}
                              if (!(k_225 < last_225)) break;}}
                          ;
                          XC2QXB4Qlx_145: ;}
                        X60Qx_509 = nextRun_0_bufycwoyy1(w_7);
                        if (!(X60Qx_509)) break;}}
                    ;
                    XC2QXB4Qlx_143: ;}}
                goto XC2QXB4Qce_139;
                XC2QXB4Qcl_140: ;
                {
                  if  ((!((*w_7).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_149;}
                  ;
                  XC2QXB4Qcz_150: ;
                  if  ((!((*w_7).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_149;}
                  ;
                  XC2QXB4Qct_147: ;
                  {
                    {
                      NI64 k_226 = IL64(0);
                      NB8 X60Qx_511 = nextRun_0_bufycwoyy1(w_7);
                      if  (X60Qx_511) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_226 = (*w_7).i_0;
                            NI64 j_226 = (*w_7).j_0;
                            NI64 si_226 = IL64(0);
                            NI64 sj_226 = IL64(1);
                            NI64 last_226 = ((NI64)(k_226 + (*w_7).n_0));
                            if  (k_226 < last_226) {
                              while  (NIM_TRUE) {
                                {
                                  NU8 X60Qx_512;
                                  {
                                    NI64 xX60Qh_1003 = ((NI64)xs_18[i_226]);
                                    {
                                      X60Qx_512 = ((NU8)xX60Qh_1003);
                                      returnLabelX60Qh_1005: ;}}
                                  outs_68[k_226] = X60Qx_512;
                                  i_226 = ((NI64)(i_226 + si_226));
                                  j_226 = ((NI64)(j_226 + sj_226));
                                  k_226 = ((NI64)(k_226 + IL64(1)));}
                                if (!(k_226 < last_226)) break;}}
                            ;
                            XC2QXB4Qlx_154: ;}
                          X60Qx_511 = nextRun_0_bufycwoyy1(w_7);
                          if (!(X60Qx_511)) break;}}
                      ;
                      XC2QXB4Qlx_152: ;}}
                  goto XC2QXB4Qce_148;
                  XC2QXB4Qcl_149: ;
                  {
                    {
                      NI64 k_227 = IL64(0);
                      NB8 X60Qx_513 = nextRun_0_bufycwoyy1(w_7);
                      if  (X60Qx_513) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_227 = (*w_7).i_0;
                            NI64 j_227 = (*w_7).j_0;
                            NI64 si_227 = (*w_7).si_0;
                            NI64 sj_227 = (*w_7).sj_0;
                            NI64 last_227 = ((NI64)(k_227 + (*w_7).n_0));
                            if  (k_227 < last_227) {
                              while  (NIM_TRUE) {
                                {
                                  NU8 X60Qx_514;
                                  {
                                    NI64 xX60Qh_1006 = ((NI64)xs_18[i_227]);
                                    {
                                      X60Qx_514 = ((NU8)xX60Qh_1006);
                                      returnLabelX60Qh_1008: ;}}
                                  outs_68[k_227] = X60Qx_514;
                                  i_227 = ((NI64)(i_227 + si_227));
                                  j_227 = ((NI64)(j_227 + sj_227));
                                  k_227 = ((NI64)(k_227 + IL64(1)));}
                                if (!(k_227 < last_227)) break;}}
                            ;
                            XC2QXB4Qlx_159: ;}
                          X60Qx_513 = nextRun_0_bufycwoyy1(w_7);
                          if (!(X60Qx_513)) break;}}
                      ;
                      XC2QXB4Qlx_157: ;}}
                  XC2QXB4Qce_148: ;}
                XC2QXB4Qce_139: ;}
              XC2QXB4Qce_130: ;}}
          break;
          case IL64(6):
          {
            {
              NU16* outs_69;
              {
                {
                  outs_69 = (*(&(*o_7).d_00.u16_0)).first_0;
                  returnLabelX60Qh_1011: ;}}
              NI64 outlen_69;
              {
                {
                  outlen_69 = (*(&(*o_7).d_00.u16_0)).count_0;
                  returnLabelX60Qh_1014: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_5 = checkWalk_0_bufycwoyy1((&(*w_7)), xlen_17, ylen_17, outlen_69);
              if  (X60QcanRaise_5) {
                return X60QcanRaise_5;}
              ;
              if  ((!((*w_7).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_163;}
              ;
              XC2QXB4Qcz_164: ;
              if  ((!((*w_7).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_163;}
              ;
              XC2QXB4Qct_161: ;
              {
                {
                  NI64 k_228 = IL64(0);
                  NB8 X60Qx_515 = nextRun_0_bufycwoyy1(w_7);
                  if  (X60Qx_515) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_228 = (*w_7).i_0;
                        NI64 j_228 = (*w_7).j_0;
                        NI64 si_228 = IL64(1);
                        NI64 sj_228 = IL64(1);
                        NI64 last_228 = ((NI64)(k_228 + (*w_7).n_0));
                        if  (k_228 < last_228) {
                          while  (NIM_TRUE) {
                            {
                              NU16 X60Qx_516;
                              {
                                NI64 xX60Qh_1015 = ((NI64)xs_18[i_228]);
                                {
                                  X60Qx_516 = ((NU16)xX60Qh_1015);
                                  returnLabelX60Qh_1017: ;}}
                              outs_69[k_228] = X60Qx_516;
                              i_228 = ((NI64)(i_228 + si_228));
                              j_228 = ((NI64)(j_228 + sj_228));
                              k_228 = ((NI64)(k_228 + IL64(1)));}
                            if (!(k_228 < last_228)) break;}}
                        ;
                        XC2QXB4Qlx_168: ;}
                      X60Qx_515 = nextRun_0_bufycwoyy1(w_7);
                      if (!(X60Qx_515)) break;}}
                  ;
                  XC2QXB4Qlx_166: ;}}
              goto XC2QXB4Qce_162;
              XC2QXB4Qcl_163: ;
              {
                if  ((!((*w_7).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_172;}
                ;
                XC2QXB4Qcz_173: ;
                if  ((!((*w_7).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_172;}
                ;
                XC2QXB4Qct_170: ;
                {
                  {
                    NI64 k_229 = IL64(0);
                    NB8 X60Qx_517 = nextRun_0_bufycwoyy1(w_7);
                    if  (X60Qx_517) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_229 = (*w_7).i_0;
                          NI64 j_229 = (*w_7).j_0;
                          NI64 si_229 = IL64(1);
                          NI64 sj_229 = IL64(0);
                          NI64 last_229 = ((NI64)(k_229 + (*w_7).n_0));
                          if  (k_229 < last_229) {
                            while  (NIM_TRUE) {
                              {
                                NU16 X60Qx_518;
                                {
                                  NI64 xX60Qh_1018 = ((NI64)xs_18[i_229]);
                                  {
                                    X60Qx_518 = ((NU16)xX60Qh_1018);
                                    returnLabelX60Qh_1020: ;}}
                                outs_69[k_229] = X60Qx_518;
                                i_229 = ((NI64)(i_229 + si_229));
                                j_229 = ((NI64)(j_229 + sj_229));
                                k_229 = ((NI64)(k_229 + IL64(1)));}
                              if (!(k_229 < last_229)) break;}}
                          ;
                          XC2QXB4Qlx_177: ;}
                        X60Qx_517 = nextRun_0_bufycwoyy1(w_7);
                        if (!(X60Qx_517)) break;}}
                    ;
                    XC2QXB4Qlx_175: ;}}
                goto XC2QXB4Qce_171;
                XC2QXB4Qcl_172: ;
                {
                  if  ((!((*w_7).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_181;}
                  ;
                  XC2QXB4Qcz_182: ;
                  if  ((!((*w_7).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_181;}
                  ;
                  XC2QXB4Qct_179: ;
                  {
                    {
                      NI64 k_230 = IL64(0);
                      NB8 X60Qx_519 = nextRun_0_bufycwoyy1(w_7);
                      if  (X60Qx_519) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_230 = (*w_7).i_0;
                            NI64 j_230 = (*w_7).j_0;
                            NI64 si_230 = IL64(0);
                            NI64 sj_230 = IL64(1);
                            NI64 last_230 = ((NI64)(k_230 + (*w_7).n_0));
                            if  (k_230 < last_230) {
                              while  (NIM_TRUE) {
                                {
                                  NU16 X60Qx_520;
                                  {
                                    NI64 xX60Qh_1021 = ((NI64)xs_18[i_230]);
                                    {
                                      X60Qx_520 = ((NU16)xX60Qh_1021);
                                      returnLabelX60Qh_1023: ;}}
                                  outs_69[k_230] = X60Qx_520;
                                  i_230 = ((NI64)(i_230 + si_230));
                                  j_230 = ((NI64)(j_230 + sj_230));
                                  k_230 = ((NI64)(k_230 + IL64(1)));}
                                if (!(k_230 < last_230)) break;}}
                            ;
                            XC2QXB4Qlx_186: ;}
                          X60Qx_519 = nextRun_0_bufycwoyy1(w_7);
                          if (!(X60Qx_519)) break;}}
                      ;
                      XC2QXB4Qlx_184: ;}}
                  goto XC2QXB4Qce_180;
                  XC2QXB4Qcl_181: ;
                  {
                    {
                      NI64 k_231 = IL64(0);
                      NB8 X60Qx_521 = nextRun_0_bufycwoyy1(w_7);
                      if  (X60Qx_521) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_231 = (*w_7).i_0;
                            NI64 j_231 = (*w_7).j_0;
                            NI64 si_231 = (*w_7).si_0;
                            NI64 sj_231 = (*w_7).sj_0;
                            NI64 last_231 = ((NI64)(k_231 + (*w_7).n_0));
                            if  (k_231 < last_231) {
                              while  (NIM_TRUE) {
                                {
                                  NU16 X60Qx_522;
                                  {
                                    NI64 xX60Qh_1024 = ((NI64)xs_18[i_231]);
                                    {
                                      X60Qx_522 = ((NU16)xX60Qh_1024);
                                      returnLabelX60Qh_1026: ;}}
                                  outs_69[k_231] = X60Qx_522;
                                  i_231 = ((NI64)(i_231 + si_231));
                                  j_231 = ((NI64)(j_231 + sj_231));
                                  k_231 = ((NI64)(k_231 + IL64(1)));}
                                if (!(k_231 < last_231)) break;}}
                            ;
                            XC2QXB4Qlx_191: ;}
                          X60Qx_521 = nextRun_0_bufycwoyy1(w_7);
                          if (!(X60Qx_521)) break;}}
                      ;
                      XC2QXB4Qlx_189: ;}}
                  XC2QXB4Qce_180: ;}
                XC2QXB4Qce_171: ;}
              XC2QXB4Qce_162: ;}}
          break;
          case IL64(7):
          {
            {
              NU32* outs_70;
              {
                {
                  outs_70 = (*(&(*o_7).d_00.u32_0)).first_0;
                  returnLabelX60Qh_1029: ;}}
              NI64 outlen_70;
              {
                {
                  outlen_70 = (*(&(*o_7).d_00.u32_0)).count_0;
                  returnLabelX60Qh_1032: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_6 = checkWalk_0_bufycwoyy1((&(*w_7)), xlen_17, ylen_17, outlen_70);
              if  (X60QcanRaise_6) {
                return X60QcanRaise_6;}
              ;
              if  ((!((*w_7).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_195;}
              ;
              XC2QXB4Qcz_196: ;
              if  ((!((*w_7).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_195;}
              ;
              XC2QXB4Qct_193: ;
              {
                {
                  NI64 k_232 = IL64(0);
                  NB8 X60Qx_523 = nextRun_0_bufycwoyy1(w_7);
                  if  (X60Qx_523) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_232 = (*w_7).i_0;
                        NI64 j_232 = (*w_7).j_0;
                        NI64 si_232 = IL64(1);
                        NI64 sj_232 = IL64(1);
                        NI64 last_232 = ((NI64)(k_232 + (*w_7).n_0));
                        if  (k_232 < last_232) {
                          while  (NIM_TRUE) {
                            {
                              NU32 X60Qx_524;
                              {
                                NI64 xX60Qh_1033 = ((NI64)xs_18[i_232]);
                                {
                                  X60Qx_524 = ((NU32)xX60Qh_1033);
                                  returnLabelX60Qh_1035: ;}}
                              outs_70[k_232] = X60Qx_524;
                              i_232 = ((NI64)(i_232 + si_232));
                              j_232 = ((NI64)(j_232 + sj_232));
                              k_232 = ((NI64)(k_232 + IL64(1)));}
                            if (!(k_232 < last_232)) break;}}
                        ;
                        XC2QXB4Qlx_200: ;}
                      X60Qx_523 = nextRun_0_bufycwoyy1(w_7);
                      if (!(X60Qx_523)) break;}}
                  ;
                  XC2QXB4Qlx_198: ;}}
              goto XC2QXB4Qce_194;
              XC2QXB4Qcl_195: ;
              {
                if  ((!((*w_7).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_204;}
                ;
                XC2QXB4Qcz_205: ;
                if  ((!((*w_7).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_204;}
                ;
                XC2QXB4Qct_202: ;
                {
                  {
                    NI64 k_233 = IL64(0);
                    NB8 X60Qx_525 = nextRun_0_bufycwoyy1(w_7);
                    if  (X60Qx_525) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_233 = (*w_7).i_0;
                          NI64 j_233 = (*w_7).j_0;
                          NI64 si_233 = IL64(1);
                          NI64 sj_233 = IL64(0);
                          NI64 last_233 = ((NI64)(k_233 + (*w_7).n_0));
                          if  (k_233 < last_233) {
                            while  (NIM_TRUE) {
                              {
                                NU32 X60Qx_526;
                                {
                                  NI64 xX60Qh_1036 = ((NI64)xs_18[i_233]);
                                  {
                                    X60Qx_526 = ((NU32)xX60Qh_1036);
                                    returnLabelX60Qh_1038: ;}}
                                outs_70[k_233] = X60Qx_526;
                                i_233 = ((NI64)(i_233 + si_233));
                                j_233 = ((NI64)(j_233 + sj_233));
                                k_233 = ((NI64)(k_233 + IL64(1)));}
                              if (!(k_233 < last_233)) break;}}
                          ;
                          XC2QXB4Qlx_209: ;}
                        X60Qx_525 = nextRun_0_bufycwoyy1(w_7);
                        if (!(X60Qx_525)) break;}}
                    ;
                    XC2QXB4Qlx_207: ;}}
                goto XC2QXB4Qce_203;
                XC2QXB4Qcl_204: ;
                {
                  if  ((!((*w_7).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_213;}
                  ;
                  XC2QXB4Qcz_214: ;
                  if  ((!((*w_7).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_213;}
                  ;
                  XC2QXB4Qct_211: ;
                  {
                    {
                      NI64 k_234 = IL64(0);
                      NB8 X60Qx_527 = nextRun_0_bufycwoyy1(w_7);
                      if  (X60Qx_527) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_234 = (*w_7).i_0;
                            NI64 j_234 = (*w_7).j_0;
                            NI64 si_234 = IL64(0);
                            NI64 sj_234 = IL64(1);
                            NI64 last_234 = ((NI64)(k_234 + (*w_7).n_0));
                            if  (k_234 < last_234) {
                              while  (NIM_TRUE) {
                                {
                                  NU32 X60Qx_528;
                                  {
                                    NI64 xX60Qh_1039 = ((NI64)xs_18[i_234]);
                                    {
                                      X60Qx_528 = ((NU32)xX60Qh_1039);
                                      returnLabelX60Qh_1041: ;}}
                                  outs_70[k_234] = X60Qx_528;
                                  i_234 = ((NI64)(i_234 + si_234));
                                  j_234 = ((NI64)(j_234 + sj_234));
                                  k_234 = ((NI64)(k_234 + IL64(1)));}
                                if (!(k_234 < last_234)) break;}}
                            ;
                            XC2QXB4Qlx_218: ;}
                          X60Qx_527 = nextRun_0_bufycwoyy1(w_7);
                          if (!(X60Qx_527)) break;}}
                      ;
                      XC2QXB4Qlx_216: ;}}
                  goto XC2QXB4Qce_212;
                  XC2QXB4Qcl_213: ;
                  {
                    {
                      NI64 k_235 = IL64(0);
                      NB8 X60Qx_529 = nextRun_0_bufycwoyy1(w_7);
                      if  (X60Qx_529) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_235 = (*w_7).i_0;
                            NI64 j_235 = (*w_7).j_0;
                            NI64 si_235 = (*w_7).si_0;
                            NI64 sj_235 = (*w_7).sj_0;
                            NI64 last_235 = ((NI64)(k_235 + (*w_7).n_0));
                            if  (k_235 < last_235) {
                              while  (NIM_TRUE) {
                                {
                                  NU32 X60Qx_530;
                                  {
                                    NI64 xX60Qh_1042 = ((NI64)xs_18[i_235]);
                                    {
                                      X60Qx_530 = ((NU32)xX60Qh_1042);
                                      returnLabelX60Qh_1044: ;}}
                                  outs_70[k_235] = X60Qx_530;
                                  i_235 = ((NI64)(i_235 + si_235));
                                  j_235 = ((NI64)(j_235 + sj_235));
                                  k_235 = ((NI64)(k_235 + IL64(1)));}
                                if (!(k_235 < last_235)) break;}}
                            ;
                            XC2QXB4Qlx_223: ;}
                          X60Qx_529 = nextRun_0_bufycwoyy1(w_7);
                          if (!(X60Qx_529)) break;}}
                      ;
                      XC2QXB4Qlx_221: ;}}
                  XC2QXB4Qce_212: ;}
                XC2QXB4Qce_203: ;}
              XC2QXB4Qce_194: ;}}
          break;
          case IL64(8):
          {
            {
              NU64* outs_71;
              {
                {
                  outs_71 = (*(&(*o_7).d_00.u64_0)).first_0;
                  returnLabelX60Qh_1047: ;}}
              NI64 outlen_71;
              {
                {
                  outlen_71 = (*(&(*o_7).d_00.u64_0)).count_0;
                  returnLabelX60Qh_1050: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_7 = checkWalk_0_bufycwoyy1((&(*w_7)), xlen_17, ylen_17, outlen_71);
              if  (X60QcanRaise_7) {
                return X60QcanRaise_7;}
              ;
              if  ((!((*w_7).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_227;}
              ;
              XC2QXB4Qcz_228: ;
              if  ((!((*w_7).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_227;}
              ;
              XC2QXB4Qct_225: ;
              {
                {
                  NI64 k_236 = IL64(0);
                  NB8 X60Qx_531 = nextRun_0_bufycwoyy1(w_7);
                  if  (X60Qx_531) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_236 = (*w_7).i_0;
                        NI64 j_236 = (*w_7).j_0;
                        NI64 si_236 = IL64(1);
                        NI64 sj_236 = IL64(1);
                        NI64 last_236 = ((NI64)(k_236 + (*w_7).n_0));
                        if  (k_236 < last_236) {
                          while  (NIM_TRUE) {
                            {
                              NU64 X60Qx_532;
                              {
                                NI64 xX60Qh_1051 = ((NI64)xs_18[i_236]);
                                {
                                  X60Qx_532 = ((NU64)xX60Qh_1051);
                                  returnLabelX60Qh_1053: ;}}
                              outs_71[k_236] = X60Qx_532;
                              i_236 = ((NI64)(i_236 + si_236));
                              j_236 = ((NI64)(j_236 + sj_236));
                              k_236 = ((NI64)(k_236 + IL64(1)));}
                            if (!(k_236 < last_236)) break;}}
                        ;
                        XC2QXB4Qlx_232: ;}
                      X60Qx_531 = nextRun_0_bufycwoyy1(w_7);
                      if (!(X60Qx_531)) break;}}
                  ;
                  XC2QXB4Qlx_230: ;}}
              goto XC2QXB4Qce_226;
              XC2QXB4Qcl_227: ;
              {
                if  ((!((*w_7).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_236;}
                ;
                XC2QXB4Qcz_237: ;
                if  ((!((*w_7).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_236;}
                ;
                XC2QXB4Qct_234: ;
                {
                  {
                    NI64 k_237 = IL64(0);
                    NB8 X60Qx_533 = nextRun_0_bufycwoyy1(w_7);
                    if  (X60Qx_533) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_237 = (*w_7).i_0;
                          NI64 j_237 = (*w_7).j_0;
                          NI64 si_237 = IL64(1);
                          NI64 sj_237 = IL64(0);
                          NI64 last_237 = ((NI64)(k_237 + (*w_7).n_0));
                          if  (k_237 < last_237) {
                            while  (NIM_TRUE) {
                              {
                                NU64 X60Qx_534;
                                {
                                  NI64 xX60Qh_1054 = ((NI64)xs_18[i_237]);
                                  {
                                    X60Qx_534 = ((NU64)xX60Qh_1054);
                                    returnLabelX60Qh_1056: ;}}
                                outs_71[k_237] = X60Qx_534;
                                i_237 = ((NI64)(i_237 + si_237));
                                j_237 = ((NI64)(j_237 + sj_237));
                                k_237 = ((NI64)(k_237 + IL64(1)));}
                              if (!(k_237 < last_237)) break;}}
                          ;
                          XC2QXB4Qlx_241: ;}
                        X60Qx_533 = nextRun_0_bufycwoyy1(w_7);
                        if (!(X60Qx_533)) break;}}
                    ;
                    XC2QXB4Qlx_239: ;}}
                goto XC2QXB4Qce_235;
                XC2QXB4Qcl_236: ;
                {
                  if  ((!((*w_7).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_245;}
                  ;
                  XC2QXB4Qcz_246: ;
                  if  ((!((*w_7).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_245;}
                  ;
                  XC2QXB4Qct_243: ;
                  {
                    {
                      NI64 k_238 = IL64(0);
                      NB8 X60Qx_535 = nextRun_0_bufycwoyy1(w_7);
                      if  (X60Qx_535) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_238 = (*w_7).i_0;
                            NI64 j_238 = (*w_7).j_0;
                            NI64 si_238 = IL64(0);
                            NI64 sj_238 = IL64(1);
                            NI64 last_238 = ((NI64)(k_238 + (*w_7).n_0));
                            if  (k_238 < last_238) {
                              while  (NIM_TRUE) {
                                {
                                  NU64 X60Qx_536;
                                  {
                                    NI64 xX60Qh_1057 = ((NI64)xs_18[i_238]);
                                    {
                                      X60Qx_536 = ((NU64)xX60Qh_1057);
                                      returnLabelX60Qh_1059: ;}}
                                  outs_71[k_238] = X60Qx_536;
                                  i_238 = ((NI64)(i_238 + si_238));
                                  j_238 = ((NI64)(j_238 + sj_238));
                                  k_238 = ((NI64)(k_238 + IL64(1)));}
                                if (!(k_238 < last_238)) break;}}
                            ;
                            XC2QXB4Qlx_250: ;}
                          X60Qx_535 = nextRun_0_bufycwoyy1(w_7);
                          if (!(X60Qx_535)) break;}}
                      ;
                      XC2QXB4Qlx_248: ;}}
                  goto XC2QXB4Qce_244;
                  XC2QXB4Qcl_245: ;
                  {
                    {
                      NI64 k_239 = IL64(0);
                      NB8 X60Qx_537 = nextRun_0_bufycwoyy1(w_7);
                      if  (X60Qx_537) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_239 = (*w_7).i_0;
                            NI64 j_239 = (*w_7).j_0;
                            NI64 si_239 = (*w_7).si_0;
                            NI64 sj_239 = (*w_7).sj_0;
                            NI64 last_239 = ((NI64)(k_239 + (*w_7).n_0));
                            if  (k_239 < last_239) {
                              while  (NIM_TRUE) {
                                {
                                  NU64 X60Qx_538;
                                  {
                                    NI64 xX60Qh_1060 = ((NI64)xs_18[i_239]);
                                    {
                                      X60Qx_538 = ((NU64)xX60Qh_1060);
                                      returnLabelX60Qh_1062: ;}}
                                  outs_71[k_239] = X60Qx_538;
                                  i_239 = ((NI64)(i_239 + si_239));
                                  j_239 = ((NI64)(j_239 + sj_239));
                                  k_239 = ((NI64)(k_239 + IL64(1)));}
                                if (!(k_239 < last_239)) break;}}
                            ;
                            XC2QXB4Qlx_255: ;}
                          X60Qx_537 = nextRun_0_bufycwoyy1(w_7);
                          if (!(X60Qx_537)) break;}}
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
    case IL64(3):
    {
      {
        NI32* xs_19;
        {
          {
            xs_19 = (*(&(*x_7).d_00.i32_0)).first_0;
            returnLabelX60Qh_1065: ;}}
        NI32* ys_18;
        {
          {
            ys_18 = (*(&(*x_7).d_00.i32_0)).first_0;
            returnLabelX60Qh_1068: ;}}
        NI32* os_10;
        {
          {
            os_10 = (*(&(*x_7).d_00.i32_0)).first_0;
            returnLabelX60Qh_1071: ;}}
        NI64 xlen_18;
        {
          {
            xlen_18 = (*(&(*x_7).d_00.i32_0)).count_0;
            returnLabelX60Qh_1074: ;}}
        NI64 ylen_18;
        {
          {
            ylen_18 = (*(&(*x_7).d_00.i32_0)).count_0;
            returnLabelX60Qh_1077: ;}}
        NI64 olen_18;
        {
          {
            olen_18 = (*(&(*x_7).d_00.i32_0)).count_0;
            returnLabelX60Qh_1080: ;}}
        switch ((*o_7).d_00.dtype_0){
          case IL64(5):
          {
            {
              NU8* outs_72;
              {
                {
                  outs_72 = (*(&(*o_7).d_00.u8_0)).first_0;
                  returnLabelX60Qh_1083: ;}}
              NI64 outlen_72;
              {
                {
                  outlen_72 = (*(&(*o_7).d_00.u8_0)).count_0;
                  returnLabelX60Qh_1086: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_8 = checkWalk_0_bufycwoyy1((&(*w_7)), xlen_18, ylen_18, outlen_72);
              if  (X60QcanRaise_8) {
                return X60QcanRaise_8;}
              ;
              if  ((!((*w_7).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_259;}
              ;
              XC2QXB4Qcz_260: ;
              if  ((!((*w_7).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_259;}
              ;
              XC2QXB4Qct_257: ;
              {
                {
                  NI64 k_240 = IL64(0);
                  NB8 X60Qx_539 = nextRun_0_bufycwoyy1(w_7);
                  if  (X60Qx_539) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_240 = (*w_7).i_0;
                        NI64 j_240 = (*w_7).j_0;
                        NI64 si_240 = IL64(1);
                        NI64 sj_240 = IL64(1);
                        NI64 last_240 = ((NI64)(k_240 + (*w_7).n_0));
                        if  (k_240 < last_240) {
                          while  (NIM_TRUE) {
                            {
                              NU8 X60Qx_540;
                              {
                                NI64 xX60Qh_1087 = ((NI64)xs_19[i_240]);
                                {
                                  X60Qx_540 = ((NU8)xX60Qh_1087);
                                  returnLabelX60Qh_1089: ;}}
                              outs_72[k_240] = X60Qx_540;
                              i_240 = ((NI64)(i_240 + si_240));
                              j_240 = ((NI64)(j_240 + sj_240));
                              k_240 = ((NI64)(k_240 + IL64(1)));}
                            if (!(k_240 < last_240)) break;}}
                        ;
                        XC2QXB4Qlx_264: ;}
                      X60Qx_539 = nextRun_0_bufycwoyy1(w_7);
                      if (!(X60Qx_539)) break;}}
                  ;
                  XC2QXB4Qlx_262: ;}}
              goto XC2QXB4Qce_258;
              XC2QXB4Qcl_259: ;
              {
                if  ((!((*w_7).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_268;}
                ;
                XC2QXB4Qcz_269: ;
                if  ((!((*w_7).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_268;}
                ;
                XC2QXB4Qct_266: ;
                {
                  {
                    NI64 k_241 = IL64(0);
                    NB8 X60Qx_541 = nextRun_0_bufycwoyy1(w_7);
                    if  (X60Qx_541) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_241 = (*w_7).i_0;
                          NI64 j_241 = (*w_7).j_0;
                          NI64 si_241 = IL64(1);
                          NI64 sj_241 = IL64(0);
                          NI64 last_241 = ((NI64)(k_241 + (*w_7).n_0));
                          if  (k_241 < last_241) {
                            while  (NIM_TRUE) {
                              {
                                NU8 X60Qx_542;
                                {
                                  NI64 xX60Qh_1090 = ((NI64)xs_19[i_241]);
                                  {
                                    X60Qx_542 = ((NU8)xX60Qh_1090);
                                    returnLabelX60Qh_1092: ;}}
                                outs_72[k_241] = X60Qx_542;
                                i_241 = ((NI64)(i_241 + si_241));
                                j_241 = ((NI64)(j_241 + sj_241));
                                k_241 = ((NI64)(k_241 + IL64(1)));}
                              if (!(k_241 < last_241)) break;}}
                          ;
                          XC2QXB4Qlx_273: ;}
                        X60Qx_541 = nextRun_0_bufycwoyy1(w_7);
                        if (!(X60Qx_541)) break;}}
                    ;
                    XC2QXB4Qlx_271: ;}}
                goto XC2QXB4Qce_267;
                XC2QXB4Qcl_268: ;
                {
                  if  ((!((*w_7).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_277;}
                  ;
                  XC2QXB4Qcz_278: ;
                  if  ((!((*w_7).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_277;}
                  ;
                  XC2QXB4Qct_275: ;
                  {
                    {
                      NI64 k_242 = IL64(0);
                      NB8 X60Qx_543 = nextRun_0_bufycwoyy1(w_7);
                      if  (X60Qx_543) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_242 = (*w_7).i_0;
                            NI64 j_242 = (*w_7).j_0;
                            NI64 si_242 = IL64(0);
                            NI64 sj_242 = IL64(1);
                            NI64 last_242 = ((NI64)(k_242 + (*w_7).n_0));
                            if  (k_242 < last_242) {
                              while  (NIM_TRUE) {
                                {
                                  NU8 X60Qx_544;
                                  {
                                    NI64 xX60Qh_1093 = ((NI64)xs_19[i_242]);
                                    {
                                      X60Qx_544 = ((NU8)xX60Qh_1093);
                                      returnLabelX60Qh_1095: ;}}
                                  outs_72[k_242] = X60Qx_544;
                                  i_242 = ((NI64)(i_242 + si_242));
                                  j_242 = ((NI64)(j_242 + sj_242));
                                  k_242 = ((NI64)(k_242 + IL64(1)));}
                                if (!(k_242 < last_242)) break;}}
                            ;
                            XC2QXB4Qlx_282: ;}
                          X60Qx_543 = nextRun_0_bufycwoyy1(w_7);
                          if (!(X60Qx_543)) break;}}
                      ;
                      XC2QXB4Qlx_280: ;}}
                  goto XC2QXB4Qce_276;
                  XC2QXB4Qcl_277: ;
                  {
                    {
                      NI64 k_243 = IL64(0);
                      NB8 X60Qx_545 = nextRun_0_bufycwoyy1(w_7);
                      if  (X60Qx_545) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_243 = (*w_7).i_0;
                            NI64 j_243 = (*w_7).j_0;
                            NI64 si_243 = (*w_7).si_0;
                            NI64 sj_243 = (*w_7).sj_0;
                            NI64 last_243 = ((NI64)(k_243 + (*w_7).n_0));
                            if  (k_243 < last_243) {
                              while  (NIM_TRUE) {
                                {
                                  NU8 X60Qx_546;
                                  {
                                    NI64 xX60Qh_1096 = ((NI64)xs_19[i_243]);
                                    {
                                      X60Qx_546 = ((NU8)xX60Qh_1096);
                                      returnLabelX60Qh_1098: ;}}
                                  outs_72[k_243] = X60Qx_546;
                                  i_243 = ((NI64)(i_243 + si_243));
                                  j_243 = ((NI64)(j_243 + sj_243));
                                  k_243 = ((NI64)(k_243 + IL64(1)));}
                                if (!(k_243 < last_243)) break;}}
                            ;
                            XC2QXB4Qlx_287: ;}
                          X60Qx_545 = nextRun_0_bufycwoyy1(w_7);
                          if (!(X60Qx_545)) break;}}
                      ;
                      XC2QXB4Qlx_285: ;}}
                  XC2QXB4Qce_276: ;}
                XC2QXB4Qce_267: ;}
              XC2QXB4Qce_258: ;}}
          break;
          case IL64(6):
          {
            {
              NU16* outs_73;
              {
                {
                  outs_73 = (*(&(*o_7).d_00.u16_0)).first_0;
                  returnLabelX60Qh_1101: ;}}
              NI64 outlen_73;
              {
                {
                  outlen_73 = (*(&(*o_7).d_00.u16_0)).count_0;
                  returnLabelX60Qh_1104: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_9 = checkWalk_0_bufycwoyy1((&(*w_7)), xlen_18, ylen_18, outlen_73);
              if  (X60QcanRaise_9) {
                return X60QcanRaise_9;}
              ;
              if  ((!((*w_7).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_291;}
              ;
              XC2QXB4Qcz_292: ;
              if  ((!((*w_7).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_291;}
              ;
              XC2QXB4Qct_289: ;
              {
                {
                  NI64 k_244 = IL64(0);
                  NB8 X60Qx_547 = nextRun_0_bufycwoyy1(w_7);
                  if  (X60Qx_547) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_244 = (*w_7).i_0;
                        NI64 j_244 = (*w_7).j_0;
                        NI64 si_244 = IL64(1);
                        NI64 sj_244 = IL64(1);
                        NI64 last_244 = ((NI64)(k_244 + (*w_7).n_0));
                        if  (k_244 < last_244) {
                          while  (NIM_TRUE) {
                            {
                              NU16 X60Qx_548;
                              {
                                NI64 xX60Qh_1105 = ((NI64)xs_19[i_244]);
                                {
                                  X60Qx_548 = ((NU16)xX60Qh_1105);
                                  returnLabelX60Qh_1107: ;}}
                              outs_73[k_244] = X60Qx_548;
                              i_244 = ((NI64)(i_244 + si_244));
                              j_244 = ((NI64)(j_244 + sj_244));
                              k_244 = ((NI64)(k_244 + IL64(1)));}
                            if (!(k_244 < last_244)) break;}}
                        ;
                        XC2QXB4Qlx_296: ;}
                      X60Qx_547 = nextRun_0_bufycwoyy1(w_7);
                      if (!(X60Qx_547)) break;}}
                  ;
                  XC2QXB4Qlx_294: ;}}
              goto XC2QXB4Qce_290;
              XC2QXB4Qcl_291: ;
              {
                if  ((!((*w_7).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_300;}
                ;
                XC2QXB4Qcz_301: ;
                if  ((!((*w_7).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_300;}
                ;
                XC2QXB4Qct_298: ;
                {
                  {
                    NI64 k_245 = IL64(0);
                    NB8 X60Qx_549 = nextRun_0_bufycwoyy1(w_7);
                    if  (X60Qx_549) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_245 = (*w_7).i_0;
                          NI64 j_245 = (*w_7).j_0;
                          NI64 si_245 = IL64(1);
                          NI64 sj_245 = IL64(0);
                          NI64 last_245 = ((NI64)(k_245 + (*w_7).n_0));
                          if  (k_245 < last_245) {
                            while  (NIM_TRUE) {
                              {
                                NU16 X60Qx_550;
                                {
                                  NI64 xX60Qh_1108 = ((NI64)xs_19[i_245]);
                                  {
                                    X60Qx_550 = ((NU16)xX60Qh_1108);
                                    returnLabelX60Qh_1110: ;}}
                                outs_73[k_245] = X60Qx_550;
                                i_245 = ((NI64)(i_245 + si_245));
                                j_245 = ((NI64)(j_245 + sj_245));
                                k_245 = ((NI64)(k_245 + IL64(1)));}
                              if (!(k_245 < last_245)) break;}}
                          ;
                          XC2QXB4Qlx_305: ;}
                        X60Qx_549 = nextRun_0_bufycwoyy1(w_7);
                        if (!(X60Qx_549)) break;}}
                    ;
                    XC2QXB4Qlx_303: ;}}
                goto XC2QXB4Qce_299;
                XC2QXB4Qcl_300: ;
                {
                  if  ((!((*w_7).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_309;}
                  ;
                  XC2QXB4Qcz_310: ;
                  if  ((!((*w_7).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_309;}
                  ;
                  XC2QXB4Qct_307: ;
                  {
                    {
                      NI64 k_246 = IL64(0);
                      NB8 X60Qx_551 = nextRun_0_bufycwoyy1(w_7);
                      if  (X60Qx_551) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_246 = (*w_7).i_0;
                            NI64 j_246 = (*w_7).j_0;
                            NI64 si_246 = IL64(0);
                            NI64 sj_246 = IL64(1);
                            NI64 last_246 = ((NI64)(k_246 + (*w_7).n_0));
                            if  (k_246 < last_246) {
                              while  (NIM_TRUE) {
                                {
                                  NU16 X60Qx_552;
                                  {
                                    NI64 xX60Qh_1111 = ((NI64)xs_19[i_246]);
                                    {
                                      X60Qx_552 = ((NU16)xX60Qh_1111);
                                      returnLabelX60Qh_1113: ;}}
                                  outs_73[k_246] = X60Qx_552;
                                  i_246 = ((NI64)(i_246 + si_246));
                                  j_246 = ((NI64)(j_246 + sj_246));
                                  k_246 = ((NI64)(k_246 + IL64(1)));}
                                if (!(k_246 < last_246)) break;}}
                            ;
                            XC2QXB4Qlx_314: ;}
                          X60Qx_551 = nextRun_0_bufycwoyy1(w_7);
                          if (!(X60Qx_551)) break;}}
                      ;
                      XC2QXB4Qlx_312: ;}}
                  goto XC2QXB4Qce_308;
                  XC2QXB4Qcl_309: ;
                  {
                    {
                      NI64 k_247 = IL64(0);
                      NB8 X60Qx_553 = nextRun_0_bufycwoyy1(w_7);
                      if  (X60Qx_553) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_247 = (*w_7).i_0;
                            NI64 j_247 = (*w_7).j_0;
                            NI64 si_247 = (*w_7).si_0;
                            NI64 sj_247 = (*w_7).sj_0;
                            NI64 last_247 = ((NI64)(k_247 + (*w_7).n_0));
                            if  (k_247 < last_247) {
                              while  (NIM_TRUE) {
                                {
                                  NU16 X60Qx_554;
                                  {
                                    NI64 xX60Qh_1114 = ((NI64)xs_19[i_247]);
                                    {
                                      X60Qx_554 = ((NU16)xX60Qh_1114);
                                      returnLabelX60Qh_1116: ;}}
                                  outs_73[k_247] = X60Qx_554;
                                  i_247 = ((NI64)(i_247 + si_247));
                                  j_247 = ((NI64)(j_247 + sj_247));
                                  k_247 = ((NI64)(k_247 + IL64(1)));}
                                if (!(k_247 < last_247)) break;}}
                            ;
                            XC2QXB4Qlx_319: ;}
                          X60Qx_553 = nextRun_0_bufycwoyy1(w_7);
                          if (!(X60Qx_553)) break;}}
                      ;
                      XC2QXB4Qlx_317: ;}}
                  XC2QXB4Qce_308: ;}
                XC2QXB4Qce_299: ;}
              XC2QXB4Qce_290: ;}}
          break;
          case IL64(7):
          {
            {
              NU32* outs_74;
              {
                {
                  outs_74 = (*(&(*o_7).d_00.u32_0)).first_0;
                  returnLabelX60Qh_1119: ;}}
              NI64 outlen_74;
              {
                {
                  outlen_74 = (*(&(*o_7).d_00.u32_0)).count_0;
                  returnLabelX60Qh_1122: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_10 = checkWalk_0_bufycwoyy1((&(*w_7)), xlen_18, ylen_18, outlen_74);
              if  (X60QcanRaise_10) {
                return X60QcanRaise_10;}
              ;
              if  ((!((*w_7).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_323;}
              ;
              XC2QXB4Qcz_324: ;
              if  ((!((*w_7).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_323;}
              ;
              XC2QXB4Qct_321: ;
              {
                {
                  NI64 k_248 = IL64(0);
                  NB8 X60Qx_555 = nextRun_0_bufycwoyy1(w_7);
                  if  (X60Qx_555) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_248 = (*w_7).i_0;
                        NI64 j_248 = (*w_7).j_0;
                        NI64 si_248 = IL64(1);
                        NI64 sj_248 = IL64(1);
                        NI64 last_248 = ((NI64)(k_248 + (*w_7).n_0));
                        if  (k_248 < last_248) {
                          while  (NIM_TRUE) {
                            {
                              NU32 X60Qx_556;
                              {
                                NI64 xX60Qh_1123 = ((NI64)xs_19[i_248]);
                                {
                                  X60Qx_556 = ((NU32)xX60Qh_1123);
                                  returnLabelX60Qh_1125: ;}}
                              outs_74[k_248] = X60Qx_556;
                              i_248 = ((NI64)(i_248 + si_248));
                              j_248 = ((NI64)(j_248 + sj_248));
                              k_248 = ((NI64)(k_248 + IL64(1)));}
                            if (!(k_248 < last_248)) break;}}
                        ;
                        XC2QXB4Qlx_328: ;}
                      X60Qx_555 = nextRun_0_bufycwoyy1(w_7);
                      if (!(X60Qx_555)) break;}}
                  ;
                  XC2QXB4Qlx_326: ;}}
              goto XC2QXB4Qce_322;
              XC2QXB4Qcl_323: ;
              {
                if  ((!((*w_7).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_332;}
                ;
                XC2QXB4Qcz_333: ;
                if  ((!((*w_7).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_332;}
                ;
                XC2QXB4Qct_330: ;
                {
                  {
                    NI64 k_249 = IL64(0);
                    NB8 X60Qx_557 = nextRun_0_bufycwoyy1(w_7);
                    if  (X60Qx_557) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_249 = (*w_7).i_0;
                          NI64 j_249 = (*w_7).j_0;
                          NI64 si_249 = IL64(1);
                          NI64 sj_249 = IL64(0);
                          NI64 last_249 = ((NI64)(k_249 + (*w_7).n_0));
                          if  (k_249 < last_249) {
                            while  (NIM_TRUE) {
                              {
                                NU32 X60Qx_558;
                                {
                                  NI64 xX60Qh_1126 = ((NI64)xs_19[i_249]);
                                  {
                                    X60Qx_558 = ((NU32)xX60Qh_1126);
                                    returnLabelX60Qh_1128: ;}}
                                outs_74[k_249] = X60Qx_558;
                                i_249 = ((NI64)(i_249 + si_249));
                                j_249 = ((NI64)(j_249 + sj_249));
                                k_249 = ((NI64)(k_249 + IL64(1)));}
                              if (!(k_249 < last_249)) break;}}
                          ;
                          XC2QXB4Qlx_337: ;}
                        X60Qx_557 = nextRun_0_bufycwoyy1(w_7);
                        if (!(X60Qx_557)) break;}}
                    ;
                    XC2QXB4Qlx_335: ;}}
                goto XC2QXB4Qce_331;
                XC2QXB4Qcl_332: ;
                {
                  if  ((!((*w_7).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_341;}
                  ;
                  XC2QXB4Qcz_342: ;
                  if  ((!((*w_7).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_341;}
                  ;
                  XC2QXB4Qct_339: ;
                  {
                    {
                      NI64 k_250 = IL64(0);
                      NB8 X60Qx_559 = nextRun_0_bufycwoyy1(w_7);
                      if  (X60Qx_559) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_250 = (*w_7).i_0;
                            NI64 j_250 = (*w_7).j_0;
                            NI64 si_250 = IL64(0);
                            NI64 sj_250 = IL64(1);
                            NI64 last_250 = ((NI64)(k_250 + (*w_7).n_0));
                            if  (k_250 < last_250) {
                              while  (NIM_TRUE) {
                                {
                                  NU32 X60Qx_560;
                                  {
                                    NI64 xX60Qh_1129 = ((NI64)xs_19[i_250]);
                                    {
                                      X60Qx_560 = ((NU32)xX60Qh_1129);
                                      returnLabelX60Qh_1131: ;}}
                                  outs_74[k_250] = X60Qx_560;
                                  i_250 = ((NI64)(i_250 + si_250));
                                  j_250 = ((NI64)(j_250 + sj_250));
                                  k_250 = ((NI64)(k_250 + IL64(1)));}
                                if (!(k_250 < last_250)) break;}}
                            ;
                            XC2QXB4Qlx_346: ;}
                          X60Qx_559 = nextRun_0_bufycwoyy1(w_7);
                          if (!(X60Qx_559)) break;}}
                      ;
                      XC2QXB4Qlx_344: ;}}
                  goto XC2QXB4Qce_340;
                  XC2QXB4Qcl_341: ;
                  {
                    {
                      NI64 k_251 = IL64(0);
                      NB8 X60Qx_561 = nextRun_0_bufycwoyy1(w_7);
                      if  (X60Qx_561) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_251 = (*w_7).i_0;
                            NI64 j_251 = (*w_7).j_0;
                            NI64 si_251 = (*w_7).si_0;
                            NI64 sj_251 = (*w_7).sj_0;
                            NI64 last_251 = ((NI64)(k_251 + (*w_7).n_0));
                            if  (k_251 < last_251) {
                              while  (NIM_TRUE) {
                                {
                                  NU32 X60Qx_562;
                                  {
                                    NI64 xX60Qh_1132 = ((NI64)xs_19[i_251]);
                                    {
                                      X60Qx_562 = ((NU32)xX60Qh_1132);
                                      returnLabelX60Qh_1134: ;}}
                                  outs_74[k_251] = X60Qx_562;
                                  i_251 = ((NI64)(i_251 + si_251));
                                  j_251 = ((NI64)(j_251 + sj_251));
                                  k_251 = ((NI64)(k_251 + IL64(1)));}
                                if (!(k_251 < last_251)) break;}}
                            ;
                            XC2QXB4Qlx_351: ;}
                          X60Qx_561 = nextRun_0_bufycwoyy1(w_7);
                          if (!(X60Qx_561)) break;}}
                      ;
                      XC2QXB4Qlx_349: ;}}
                  XC2QXB4Qce_340: ;}
                XC2QXB4Qce_331: ;}
              XC2QXB4Qce_322: ;}}
          break;
          case IL64(8):
          {
            {
              NU64* outs_75;
              {
                {
                  outs_75 = (*(&(*o_7).d_00.u64_0)).first_0;
                  returnLabelX60Qh_1137: ;}}
              NI64 outlen_75;
              {
                {
                  outlen_75 = (*(&(*o_7).d_00.u64_0)).count_0;
                  returnLabelX60Qh_1140: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_11 = checkWalk_0_bufycwoyy1((&(*w_7)), xlen_18, ylen_18, outlen_75);
              if  (X60QcanRaise_11) {
                return X60QcanRaise_11;}
              ;
              if  ((!((*w_7).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_355;}
              ;
              XC2QXB4Qcz_356: ;
              if  ((!((*w_7).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_355;}
              ;
              XC2QXB4Qct_353: ;
              {
                {
                  NI64 k_252 = IL64(0);
                  NB8 X60Qx_563 = nextRun_0_bufycwoyy1(w_7);
                  if  (X60Qx_563) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_252 = (*w_7).i_0;
                        NI64 j_252 = (*w_7).j_0;
                        NI64 si_252 = IL64(1);
                        NI64 sj_252 = IL64(1);
                        NI64 last_252 = ((NI64)(k_252 + (*w_7).n_0));
                        if  (k_252 < last_252) {
                          while  (NIM_TRUE) {
                            {
                              NU64 X60Qx_564;
                              {
                                NI64 xX60Qh_1141 = ((NI64)xs_19[i_252]);
                                {
                                  X60Qx_564 = ((NU64)xX60Qh_1141);
                                  returnLabelX60Qh_1143: ;}}
                              outs_75[k_252] = X60Qx_564;
                              i_252 = ((NI64)(i_252 + si_252));
                              j_252 = ((NI64)(j_252 + sj_252));
                              k_252 = ((NI64)(k_252 + IL64(1)));}
                            if (!(k_252 < last_252)) break;}}
                        ;
                        XC2QXB4Qlx_360: ;}
                      X60Qx_563 = nextRun_0_bufycwoyy1(w_7);
                      if (!(X60Qx_563)) break;}}
                  ;
                  XC2QXB4Qlx_358: ;}}
              goto XC2QXB4Qce_354;
              XC2QXB4Qcl_355: ;
              {
                if  ((!((*w_7).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_364;}
                ;
                XC2QXB4Qcz_365: ;
                if  ((!((*w_7).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_364;}
                ;
                XC2QXB4Qct_362: ;
                {
                  {
                    NI64 k_253 = IL64(0);
                    NB8 X60Qx_565 = nextRun_0_bufycwoyy1(w_7);
                    if  (X60Qx_565) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_253 = (*w_7).i_0;
                          NI64 j_253 = (*w_7).j_0;
                          NI64 si_253 = IL64(1);
                          NI64 sj_253 = IL64(0);
                          NI64 last_253 = ((NI64)(k_253 + (*w_7).n_0));
                          if  (k_253 < last_253) {
                            while  (NIM_TRUE) {
                              {
                                NU64 X60Qx_566;
                                {
                                  NI64 xX60Qh_1144 = ((NI64)xs_19[i_253]);
                                  {
                                    X60Qx_566 = ((NU64)xX60Qh_1144);
                                    returnLabelX60Qh_1146: ;}}
                                outs_75[k_253] = X60Qx_566;
                                i_253 = ((NI64)(i_253 + si_253));
                                j_253 = ((NI64)(j_253 + sj_253));
                                k_253 = ((NI64)(k_253 + IL64(1)));}
                              if (!(k_253 < last_253)) break;}}
                          ;
                          XC2QXB4Qlx_369: ;}
                        X60Qx_565 = nextRun_0_bufycwoyy1(w_7);
                        if (!(X60Qx_565)) break;}}
                    ;
                    XC2QXB4Qlx_367: ;}}
                goto XC2QXB4Qce_363;
                XC2QXB4Qcl_364: ;
                {
                  if  ((!((*w_7).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_373;}
                  ;
                  XC2QXB4Qcz_374: ;
                  if  ((!((*w_7).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_373;}
                  ;
                  XC2QXB4Qct_371: ;
                  {
                    {
                      NI64 k_254 = IL64(0);
                      NB8 X60Qx_567 = nextRun_0_bufycwoyy1(w_7);
                      if  (X60Qx_567) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_254 = (*w_7).i_0;
                            NI64 j_254 = (*w_7).j_0;
                            NI64 si_254 = IL64(0);
                            NI64 sj_254 = IL64(1);
                            NI64 last_254 = ((NI64)(k_254 + (*w_7).n_0));
                            if  (k_254 < last_254) {
                              while  (NIM_TRUE) {
                                {
                                  NU64 X60Qx_568;
                                  {
                                    NI64 xX60Qh_1147 = ((NI64)xs_19[i_254]);
                                    {
                                      X60Qx_568 = ((NU64)xX60Qh_1147);
                                      returnLabelX60Qh_1149: ;}}
                                  outs_75[k_254] = X60Qx_568;
                                  i_254 = ((NI64)(i_254 + si_254));
                                  j_254 = ((NI64)(j_254 + sj_254));
                                  k_254 = ((NI64)(k_254 + IL64(1)));}
                                if (!(k_254 < last_254)) break;}}
                            ;
                            XC2QXB4Qlx_378: ;}
                          X60Qx_567 = nextRun_0_bufycwoyy1(w_7);
                          if (!(X60Qx_567)) break;}}
                      ;
                      XC2QXB4Qlx_376: ;}}
                  goto XC2QXB4Qce_372;
                  XC2QXB4Qcl_373: ;
                  {
                    {
                      NI64 k_255 = IL64(0);
                      NB8 X60Qx_569 = nextRun_0_bufycwoyy1(w_7);
                      if  (X60Qx_569) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_255 = (*w_7).i_0;
                            NI64 j_255 = (*w_7).j_0;
                            NI64 si_255 = (*w_7).si_0;
                            NI64 sj_255 = (*w_7).sj_0;
                            NI64 last_255 = ((NI64)(k_255 + (*w_7).n_0));
                            if  (k_255 < last_255) {
                              while  (NIM_TRUE) {
                                {
                                  NU64 X60Qx_570;
                                  {
                                    NI64 xX60Qh_1150 = ((NI64)xs_19[i_255]);
                                    {
                                      X60Qx_570 = ((NU64)xX60Qh_1150);
                                      returnLabelX60Qh_1152: ;}}
                                  outs_75[k_255] = X60Qx_570;
                                  i_255 = ((NI64)(i_255 + si_255));
                                  j_255 = ((NI64)(j_255 + sj_255));
                                  k_255 = ((NI64)(k_255 + IL64(1)));}
                                if (!(k_255 < last_255)) break;}}
                            ;
                            XC2QXB4Qlx_383: ;}
                          X60Qx_569 = nextRun_0_bufycwoyy1(w_7);
                          if (!(X60Qx_569)) break;}}
                      ;
                      XC2QXB4Qlx_381: ;}}
                  XC2QXB4Qce_372: ;}
                XC2QXB4Qce_363: ;}
              XC2QXB4Qce_354: ;}}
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
        NI64* xs_20;
        {
          {
            xs_20 = (*(&(*x_7).d_00.i64_0)).first_0;
            returnLabelX60Qh_1155: ;}}
        NI64* ys_19;
        {
          {
            ys_19 = (*(&(*x_7).d_00.i64_0)).first_0;
            returnLabelX60Qh_1158: ;}}
        NI64* os_11;
        {
          {
            os_11 = (*(&(*x_7).d_00.i64_0)).first_0;
            returnLabelX60Qh_1161: ;}}
        NI64 xlen_19;
        {
          {
            xlen_19 = (*(&(*x_7).d_00.i64_0)).count_0;
            returnLabelX60Qh_1164: ;}}
        NI64 ylen_19;
        {
          {
            ylen_19 = (*(&(*x_7).d_00.i64_0)).count_0;
            returnLabelX60Qh_1167: ;}}
        NI64 olen_19;
        {
          {
            olen_19 = (*(&(*x_7).d_00.i64_0)).count_0;
            returnLabelX60Qh_1170: ;}}
        switch ((*o_7).d_00.dtype_0){
          case IL64(5):
          {
            {
              NU8* outs_76;
              {
                {
                  outs_76 = (*(&(*o_7).d_00.u8_0)).first_0;
                  returnLabelX60Qh_1173: ;}}
              NI64 outlen_76;
              {
                {
                  outlen_76 = (*(&(*o_7).d_00.u8_0)).count_0;
                  returnLabelX60Qh_1176: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_12 = checkWalk_0_bufycwoyy1((&(*w_7)), xlen_19, ylen_19, outlen_76);
              if  (X60QcanRaise_12) {
                return X60QcanRaise_12;}
              ;
              if  ((!((*w_7).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_387;}
              ;
              XC2QXB4Qcz_388: ;
              if  ((!((*w_7).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_387;}
              ;
              XC2QXB4Qct_385: ;
              {
                {
                  NI64 k_256 = IL64(0);
                  NB8 X60Qx_571 = nextRun_0_bufycwoyy1(w_7);
                  if  (X60Qx_571) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_256 = (*w_7).i_0;
                        NI64 j_256 = (*w_7).j_0;
                        NI64 si_256 = IL64(1);
                        NI64 sj_256 = IL64(1);
                        NI64 last_256 = ((NI64)(k_256 + (*w_7).n_0));
                        if  (k_256 < last_256) {
                          while  (NIM_TRUE) {
                            {
                              NU8 X60Qx_572;
                              {
                                {
                                  X60Qx_572 = ((NU8)xs_20[i_256]);
                                  returnLabelX60Qh_1179: ;}}
                              outs_76[k_256] = X60Qx_572;
                              i_256 = ((NI64)(i_256 + si_256));
                              j_256 = ((NI64)(j_256 + sj_256));
                              k_256 = ((NI64)(k_256 + IL64(1)));}
                            if (!(k_256 < last_256)) break;}}
                        ;
                        XC2QXB4Qlx_392: ;}
                      X60Qx_571 = nextRun_0_bufycwoyy1(w_7);
                      if (!(X60Qx_571)) break;}}
                  ;
                  XC2QXB4Qlx_390: ;}}
              goto XC2QXB4Qce_386;
              XC2QXB4Qcl_387: ;
              {
                if  ((!((*w_7).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_396;}
                ;
                XC2QXB4Qcz_397: ;
                if  ((!((*w_7).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_396;}
                ;
                XC2QXB4Qct_394: ;
                {
                  {
                    NI64 k_257 = IL64(0);
                    NB8 X60Qx_573 = nextRun_0_bufycwoyy1(w_7);
                    if  (X60Qx_573) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_257 = (*w_7).i_0;
                          NI64 j_257 = (*w_7).j_0;
                          NI64 si_257 = IL64(1);
                          NI64 sj_257 = IL64(0);
                          NI64 last_257 = ((NI64)(k_257 + (*w_7).n_0));
                          if  (k_257 < last_257) {
                            while  (NIM_TRUE) {
                              {
                                NU8 X60Qx_574;
                                {
                                  {
                                    X60Qx_574 = ((NU8)xs_20[i_257]);
                                    returnLabelX60Qh_1182: ;}}
                                outs_76[k_257] = X60Qx_574;
                                i_257 = ((NI64)(i_257 + si_257));
                                j_257 = ((NI64)(j_257 + sj_257));
                                k_257 = ((NI64)(k_257 + IL64(1)));}
                              if (!(k_257 < last_257)) break;}}
                          ;
                          XC2QXB4Qlx_401: ;}
                        X60Qx_573 = nextRun_0_bufycwoyy1(w_7);
                        if (!(X60Qx_573)) break;}}
                    ;
                    XC2QXB4Qlx_399: ;}}
                goto XC2QXB4Qce_395;
                XC2QXB4Qcl_396: ;
                {
                  if  ((!((*w_7).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_405;}
                  ;
                  XC2QXB4Qcz_406: ;
                  if  ((!((*w_7).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_405;}
                  ;
                  XC2QXB4Qct_403: ;
                  {
                    {
                      NI64 k_258 = IL64(0);
                      NB8 X60Qx_575 = nextRun_0_bufycwoyy1(w_7);
                      if  (X60Qx_575) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_258 = (*w_7).i_0;
                            NI64 j_258 = (*w_7).j_0;
                            NI64 si_258 = IL64(0);
                            NI64 sj_258 = IL64(1);
                            NI64 last_258 = ((NI64)(k_258 + (*w_7).n_0));
                            if  (k_258 < last_258) {
                              while  (NIM_TRUE) {
                                {
                                  NU8 X60Qx_576;
                                  {
                                    {
                                      X60Qx_576 = ((NU8)xs_20[i_258]);
                                      returnLabelX60Qh_1185: ;}}
                                  outs_76[k_258] = X60Qx_576;
                                  i_258 = ((NI64)(i_258 + si_258));
                                  j_258 = ((NI64)(j_258 + sj_258));
                                  k_258 = ((NI64)(k_258 + IL64(1)));}
                                if (!(k_258 < last_258)) break;}}
                            ;
                            XC2QXB4Qlx_410: ;}
                          X60Qx_575 = nextRun_0_bufycwoyy1(w_7);
                          if (!(X60Qx_575)) break;}}
                      ;
                      XC2QXB4Qlx_408: ;}}
                  goto XC2QXB4Qce_404;
                  XC2QXB4Qcl_405: ;
                  {
                    {
                      NI64 k_259 = IL64(0);
                      NB8 X60Qx_577 = nextRun_0_bufycwoyy1(w_7);
                      if  (X60Qx_577) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_259 = (*w_7).i_0;
                            NI64 j_259 = (*w_7).j_0;
                            NI64 si_259 = (*w_7).si_0;
                            NI64 sj_259 = (*w_7).sj_0;
                            NI64 last_259 = ((NI64)(k_259 + (*w_7).n_0));
                            if  (k_259 < last_259) {
                              while  (NIM_TRUE) {
                                {
                                  NU8 X60Qx_578;
                                  {
                                    {
                                      X60Qx_578 = ((NU8)xs_20[i_259]);
                                      returnLabelX60Qh_1188: ;}}
                                  outs_76[k_259] = X60Qx_578;
                                  i_259 = ((NI64)(i_259 + si_259));
                                  j_259 = ((NI64)(j_259 + sj_259));
                                  k_259 = ((NI64)(k_259 + IL64(1)));}
                                if (!(k_259 < last_259)) break;}}
                            ;
                            XC2QXB4Qlx_415: ;}
                          X60Qx_577 = nextRun_0_bufycwoyy1(w_7);
                          if (!(X60Qx_577)) break;}}
                      ;
                      XC2QXB4Qlx_413: ;}}
                  XC2QXB4Qce_404: ;}
                XC2QXB4Qce_395: ;}
              XC2QXB4Qce_386: ;}}
          break;
          case IL64(6):
          {
            {
              NU16* outs_77;
              {
                {
                  outs_77 = (*(&(*o_7).d_00.u16_0)).first_0;
                  returnLabelX60Qh_1191: ;}}
              NI64 outlen_77;
              {
                {
                  outlen_77 = (*(&(*o_7).d_00.u16_0)).count_0;
                  returnLabelX60Qh_1194: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_13 = checkWalk_0_bufycwoyy1((&(*w_7)), xlen_19, ylen_19, outlen_77);
              if  (X60QcanRaise_13) {
                return X60QcanRaise_13;}
              ;
              if  ((!((*w_7).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_419;}
              ;
              XC2QXB4Qcz_420: ;
              if  ((!((*w_7).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_419;}
              ;
              XC2QXB4Qct_417: ;
              {
                {
                  NI64 k_260 = IL64(0);
                  NB8 X60Qx_579 = nextRun_0_bufycwoyy1(w_7);
                  if  (X60Qx_579) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_260 = (*w_7).i_0;
                        NI64 j_260 = (*w_7).j_0;
                        NI64 si_260 = IL64(1);
                        NI64 sj_260 = IL64(1);
                        NI64 last_260 = ((NI64)(k_260 + (*w_7).n_0));
                        if  (k_260 < last_260) {
                          while  (NIM_TRUE) {
                            {
                              NU16 X60Qx_580;
                              {
                                {
                                  X60Qx_580 = ((NU16)xs_20[i_260]);
                                  returnLabelX60Qh_1197: ;}}
                              outs_77[k_260] = X60Qx_580;
                              i_260 = ((NI64)(i_260 + si_260));
                              j_260 = ((NI64)(j_260 + sj_260));
                              k_260 = ((NI64)(k_260 + IL64(1)));}
                            if (!(k_260 < last_260)) break;}}
                        ;
                        XC2QXB4Qlx_424: ;}
                      X60Qx_579 = nextRun_0_bufycwoyy1(w_7);
                      if (!(X60Qx_579)) break;}}
                  ;
                  XC2QXB4Qlx_422: ;}}
              goto XC2QXB4Qce_418;
              XC2QXB4Qcl_419: ;
              {
                if  ((!((*w_7).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_428;}
                ;
                XC2QXB4Qcz_429: ;
                if  ((!((*w_7).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_428;}
                ;
                XC2QXB4Qct_426: ;
                {
                  {
                    NI64 k_261 = IL64(0);
                    NB8 X60Qx_581 = nextRun_0_bufycwoyy1(w_7);
                    if  (X60Qx_581) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_261 = (*w_7).i_0;
                          NI64 j_261 = (*w_7).j_0;
                          NI64 si_261 = IL64(1);
                          NI64 sj_261 = IL64(0);
                          NI64 last_261 = ((NI64)(k_261 + (*w_7).n_0));
                          if  (k_261 < last_261) {
                            while  (NIM_TRUE) {
                              {
                                NU16 X60Qx_582;
                                {
                                  {
                                    X60Qx_582 = ((NU16)xs_20[i_261]);
                                    returnLabelX60Qh_1200: ;}}
                                outs_77[k_261] = X60Qx_582;
                                i_261 = ((NI64)(i_261 + si_261));
                                j_261 = ((NI64)(j_261 + sj_261));
                                k_261 = ((NI64)(k_261 + IL64(1)));}
                              if (!(k_261 < last_261)) break;}}
                          ;
                          XC2QXB4Qlx_433: ;}
                        X60Qx_581 = nextRun_0_bufycwoyy1(w_7);
                        if (!(X60Qx_581)) break;}}
                    ;
                    XC2QXB4Qlx_431: ;}}
                goto XC2QXB4Qce_427;
                XC2QXB4Qcl_428: ;
                {
                  if  ((!((*w_7).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_437;}
                  ;
                  XC2QXB4Qcz_438: ;
                  if  ((!((*w_7).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_437;}
                  ;
                  XC2QXB4Qct_435: ;
                  {
                    {
                      NI64 k_262 = IL64(0);
                      NB8 X60Qx_583 = nextRun_0_bufycwoyy1(w_7);
                      if  (X60Qx_583) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_262 = (*w_7).i_0;
                            NI64 j_262 = (*w_7).j_0;
                            NI64 si_262 = IL64(0);
                            NI64 sj_262 = IL64(1);
                            NI64 last_262 = ((NI64)(k_262 + (*w_7).n_0));
                            if  (k_262 < last_262) {
                              while  (NIM_TRUE) {
                                {
                                  NU16 X60Qx_584;
                                  {
                                    {
                                      X60Qx_584 = ((NU16)xs_20[i_262]);
                                      returnLabelX60Qh_1203: ;}}
                                  outs_77[k_262] = X60Qx_584;
                                  i_262 = ((NI64)(i_262 + si_262));
                                  j_262 = ((NI64)(j_262 + sj_262));
                                  k_262 = ((NI64)(k_262 + IL64(1)));}
                                if (!(k_262 < last_262)) break;}}
                            ;
                            XC2QXB4Qlx_442: ;}
                          X60Qx_583 = nextRun_0_bufycwoyy1(w_7);
                          if (!(X60Qx_583)) break;}}
                      ;
                      XC2QXB4Qlx_440: ;}}
                  goto XC2QXB4Qce_436;
                  XC2QXB4Qcl_437: ;
                  {
                    {
                      NI64 k_263 = IL64(0);
                      NB8 X60Qx_585 = nextRun_0_bufycwoyy1(w_7);
                      if  (X60Qx_585) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_263 = (*w_7).i_0;
                            NI64 j_263 = (*w_7).j_0;
                            NI64 si_263 = (*w_7).si_0;
                            NI64 sj_263 = (*w_7).sj_0;
                            NI64 last_263 = ((NI64)(k_263 + (*w_7).n_0));
                            if  (k_263 < last_263) {
                              while  (NIM_TRUE) {
                                {
                                  NU16 X60Qx_586;
                                  {
                                    {
                                      X60Qx_586 = ((NU16)xs_20[i_263]);
                                      returnLabelX60Qh_1206: ;}}
                                  outs_77[k_263] = X60Qx_586;
                                  i_263 = ((NI64)(i_263 + si_263));
                                  j_263 = ((NI64)(j_263 + sj_263));
                                  k_263 = ((NI64)(k_263 + IL64(1)));}
                                if (!(k_263 < last_263)) break;}}
                            ;
                            XC2QXB4Qlx_447: ;}
                          X60Qx_585 = nextRun_0_bufycwoyy1(w_7);
                          if (!(X60Qx_585)) break;}}
                      ;
                      XC2QXB4Qlx_445: ;}}
                  XC2QXB4Qce_436: ;}
                XC2QXB4Qce_427: ;}
              XC2QXB4Qce_418: ;}}
          break;
          case IL64(7):
          {
            {
              NU32* outs_78;
              {
                {
                  outs_78 = (*(&(*o_7).d_00.u32_0)).first_0;
                  returnLabelX60Qh_1209: ;}}
              NI64 outlen_78;
              {
                {
                  outlen_78 = (*(&(*o_7).d_00.u32_0)).count_0;
                  returnLabelX60Qh_1212: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_14 = checkWalk_0_bufycwoyy1((&(*w_7)), xlen_19, ylen_19, outlen_78);
              if  (X60QcanRaise_14) {
                return X60QcanRaise_14;}
              ;
              if  ((!((*w_7).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_451;}
              ;
              XC2QXB4Qcz_452: ;
              if  ((!((*w_7).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_451;}
              ;
              XC2QXB4Qct_449: ;
              {
                {
                  NI64 k_264 = IL64(0);
                  NB8 X60Qx_587 = nextRun_0_bufycwoyy1(w_7);
                  if  (X60Qx_587) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_264 = (*w_7).i_0;
                        NI64 j_264 = (*w_7).j_0;
                        NI64 si_264 = IL64(1);
                        NI64 sj_264 = IL64(1);
                        NI64 last_264 = ((NI64)(k_264 + (*w_7).n_0));
                        if  (k_264 < last_264) {
                          while  (NIM_TRUE) {
                            {
                              NU32 X60Qx_588;
                              {
                                {
                                  X60Qx_588 = ((NU32)xs_20[i_264]);
                                  returnLabelX60Qh_1215: ;}}
                              outs_78[k_264] = X60Qx_588;
                              i_264 = ((NI64)(i_264 + si_264));
                              j_264 = ((NI64)(j_264 + sj_264));
                              k_264 = ((NI64)(k_264 + IL64(1)));}
                            if (!(k_264 < last_264)) break;}}
                        ;
                        XC2QXB4Qlx_456: ;}
                      X60Qx_587 = nextRun_0_bufycwoyy1(w_7);
                      if (!(X60Qx_587)) break;}}
                  ;
                  XC2QXB4Qlx_454: ;}}
              goto XC2QXB4Qce_450;
              XC2QXB4Qcl_451: ;
              {
                if  ((!((*w_7).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_460;}
                ;
                XC2QXB4Qcz_461: ;
                if  ((!((*w_7).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_460;}
                ;
                XC2QXB4Qct_458: ;
                {
                  {
                    NI64 k_265 = IL64(0);
                    NB8 X60Qx_589 = nextRun_0_bufycwoyy1(w_7);
                    if  (X60Qx_589) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_265 = (*w_7).i_0;
                          NI64 j_265 = (*w_7).j_0;
                          NI64 si_265 = IL64(1);
                          NI64 sj_265 = IL64(0);
                          NI64 last_265 = ((NI64)(k_265 + (*w_7).n_0));
                          if  (k_265 < last_265) {
                            while  (NIM_TRUE) {
                              {
                                NU32 X60Qx_590;
                                {
                                  {
                                    X60Qx_590 = ((NU32)xs_20[i_265]);
                                    returnLabelX60Qh_1218: ;}}
                                outs_78[k_265] = X60Qx_590;
                                i_265 = ((NI64)(i_265 + si_265));
                                j_265 = ((NI64)(j_265 + sj_265));
                                k_265 = ((NI64)(k_265 + IL64(1)));}
                              if (!(k_265 < last_265)) break;}}
                          ;
                          XC2QXB4Qlx_465: ;}
                        X60Qx_589 = nextRun_0_bufycwoyy1(w_7);
                        if (!(X60Qx_589)) break;}}
                    ;
                    XC2QXB4Qlx_463: ;}}
                goto XC2QXB4Qce_459;
                XC2QXB4Qcl_460: ;
                {
                  if  ((!((*w_7).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_469;}
                  ;
                  XC2QXB4Qcz_470: ;
                  if  ((!((*w_7).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_469;}
                  ;
                  XC2QXB4Qct_467: ;
                  {
                    {
                      NI64 k_266 = IL64(0);
                      NB8 X60Qx_591 = nextRun_0_bufycwoyy1(w_7);
                      if  (X60Qx_591) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_266 = (*w_7).i_0;
                            NI64 j_266 = (*w_7).j_0;
                            NI64 si_266 = IL64(0);
                            NI64 sj_266 = IL64(1);
                            NI64 last_266 = ((NI64)(k_266 + (*w_7).n_0));
                            if  (k_266 < last_266) {
                              while  (NIM_TRUE) {
                                {
                                  NU32 X60Qx_592;
                                  {
                                    {
                                      X60Qx_592 = ((NU32)xs_20[i_266]);
                                      returnLabelX60Qh_1221: ;}}
                                  outs_78[k_266] = X60Qx_592;
                                  i_266 = ((NI64)(i_266 + si_266));
                                  j_266 = ((NI64)(j_266 + sj_266));
                                  k_266 = ((NI64)(k_266 + IL64(1)));}
                                if (!(k_266 < last_266)) break;}}
                            ;
                            XC2QXB4Qlx_474: ;}
                          X60Qx_591 = nextRun_0_bufycwoyy1(w_7);
                          if (!(X60Qx_591)) break;}}
                      ;
                      XC2QXB4Qlx_472: ;}}
                  goto XC2QXB4Qce_468;
                  XC2QXB4Qcl_469: ;
                  {
                    {
                      NI64 k_267 = IL64(0);
                      NB8 X60Qx_593 = nextRun_0_bufycwoyy1(w_7);
                      if  (X60Qx_593) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_267 = (*w_7).i_0;
                            NI64 j_267 = (*w_7).j_0;
                            NI64 si_267 = (*w_7).si_0;
                            NI64 sj_267 = (*w_7).sj_0;
                            NI64 last_267 = ((NI64)(k_267 + (*w_7).n_0));
                            if  (k_267 < last_267) {
                              while  (NIM_TRUE) {
                                {
                                  NU32 X60Qx_594;
                                  {
                                    {
                                      X60Qx_594 = ((NU32)xs_20[i_267]);
                                      returnLabelX60Qh_1224: ;}}
                                  outs_78[k_267] = X60Qx_594;
                                  i_267 = ((NI64)(i_267 + si_267));
                                  j_267 = ((NI64)(j_267 + sj_267));
                                  k_267 = ((NI64)(k_267 + IL64(1)));}
                                if (!(k_267 < last_267)) break;}}
                            ;
                            XC2QXB4Qlx_479: ;}
                          X60Qx_593 = nextRun_0_bufycwoyy1(w_7);
                          if (!(X60Qx_593)) break;}}
                      ;
                      XC2QXB4Qlx_477: ;}}
                  XC2QXB4Qce_468: ;}
                XC2QXB4Qce_459: ;}
              XC2QXB4Qce_450: ;}}
          break;
          case IL64(8):
          {
            {
              NU64* outs_79;
              {
                {
                  outs_79 = (*(&(*o_7).d_00.u64_0)).first_0;
                  returnLabelX60Qh_1227: ;}}
              NI64 outlen_79;
              {
                {
                  outlen_79 = (*(&(*o_7).d_00.u64_0)).count_0;
                  returnLabelX60Qh_1230: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_15 = checkWalk_0_bufycwoyy1((&(*w_7)), xlen_19, ylen_19, outlen_79);
              if  (X60QcanRaise_15) {
                return X60QcanRaise_15;}
              ;
              if  ((!((*w_7).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_483;}
              ;
              XC2QXB4Qcz_484: ;
              if  ((!((*w_7).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_483;}
              ;
              XC2QXB4Qct_481: ;
              {
                {
                  NI64 k_268 = IL64(0);
                  NB8 X60Qx_595 = nextRun_0_bufycwoyy1(w_7);
                  if  (X60Qx_595) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_268 = (*w_7).i_0;
                        NI64 j_268 = (*w_7).j_0;
                        NI64 si_268 = IL64(1);
                        NI64 sj_268 = IL64(1);
                        NI64 last_268 = ((NI64)(k_268 + (*w_7).n_0));
                        if  (k_268 < last_268) {
                          while  (NIM_TRUE) {
                            {
                              NU64 X60Qx_596;
                              {
                                {
                                  X60Qx_596 = ((NU64)xs_20[i_268]);
                                  returnLabelX60Qh_1233: ;}}
                              outs_79[k_268] = X60Qx_596;
                              i_268 = ((NI64)(i_268 + si_268));
                              j_268 = ((NI64)(j_268 + sj_268));
                              k_268 = ((NI64)(k_268 + IL64(1)));}
                            if (!(k_268 < last_268)) break;}}
                        ;
                        XC2QXB4Qlx_488: ;}
                      X60Qx_595 = nextRun_0_bufycwoyy1(w_7);
                      if (!(X60Qx_595)) break;}}
                  ;
                  XC2QXB4Qlx_486: ;}}
              goto XC2QXB4Qce_482;
              XC2QXB4Qcl_483: ;
              {
                if  ((!((*w_7).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_492;}
                ;
                XC2QXB4Qcz_493: ;
                if  ((!((*w_7).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_492;}
                ;
                XC2QXB4Qct_490: ;
                {
                  {
                    NI64 k_269 = IL64(0);
                    NB8 X60Qx_597 = nextRun_0_bufycwoyy1(w_7);
                    if  (X60Qx_597) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_269 = (*w_7).i_0;
                          NI64 j_269 = (*w_7).j_0;
                          NI64 si_269 = IL64(1);
                          NI64 sj_269 = IL64(0);
                          NI64 last_269 = ((NI64)(k_269 + (*w_7).n_0));
                          if  (k_269 < last_269) {
                            while  (NIM_TRUE) {
                              {
                                NU64 X60Qx_598;
                                {
                                  {
                                    X60Qx_598 = ((NU64)xs_20[i_269]);
                                    returnLabelX60Qh_1236: ;}}
                                outs_79[k_269] = X60Qx_598;
                                i_269 = ((NI64)(i_269 + si_269));
                                j_269 = ((NI64)(j_269 + sj_269));
                                k_269 = ((NI64)(k_269 + IL64(1)));}
                              if (!(k_269 < last_269)) break;}}
                          ;
                          XC2QXB4Qlx_497: ;}
                        X60Qx_597 = nextRun_0_bufycwoyy1(w_7);
                        if (!(X60Qx_597)) break;}}
                    ;
                    XC2QXB4Qlx_495: ;}}
                goto XC2QXB4Qce_491;
                XC2QXB4Qcl_492: ;
                {
                  if  ((!((*w_7).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_501;}
                  ;
                  XC2QXB4Qcz_502: ;
                  if  ((!((*w_7).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_501;}
                  ;
                  XC2QXB4Qct_499: ;
                  {
                    {
                      NI64 k_270 = IL64(0);
                      NB8 X60Qx_599 = nextRun_0_bufycwoyy1(w_7);
                      if  (X60Qx_599) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_270 = (*w_7).i_0;
                            NI64 j_270 = (*w_7).j_0;
                            NI64 si_270 = IL64(0);
                            NI64 sj_270 = IL64(1);
                            NI64 last_270 = ((NI64)(k_270 + (*w_7).n_0));
                            if  (k_270 < last_270) {
                              while  (NIM_TRUE) {
                                {
                                  NU64 X60Qx_600;
                                  {
                                    {
                                      X60Qx_600 = ((NU64)xs_20[i_270]);
                                      returnLabelX60Qh_1239: ;}}
                                  outs_79[k_270] = X60Qx_600;
                                  i_270 = ((NI64)(i_270 + si_270));
                                  j_270 = ((NI64)(j_270 + sj_270));
                                  k_270 = ((NI64)(k_270 + IL64(1)));}
                                if (!(k_270 < last_270)) break;}}
                            ;
                            XC2QXB4Qlx_506: ;}
                          X60Qx_599 = nextRun_0_bufycwoyy1(w_7);
                          if (!(X60Qx_599)) break;}}
                      ;
                      XC2QXB4Qlx_504: ;}}
                  goto XC2QXB4Qce_500;
                  XC2QXB4Qcl_501: ;
                  {
                    {
                      NI64 k_271 = IL64(0);
                      NB8 X60Qx_601 = nextRun_0_bufycwoyy1(w_7);
                      if  (X60Qx_601) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_271 = (*w_7).i_0;
                            NI64 j_271 = (*w_7).j_0;
                            NI64 si_271 = (*w_7).si_0;
                            NI64 sj_271 = (*w_7).sj_0;
                            NI64 last_271 = ((NI64)(k_271 + (*w_7).n_0));
                            if  (k_271 < last_271) {
                              while  (NIM_TRUE) {
                                {
                                  NU64 X60Qx_602;
                                  {
                                    {
                                      X60Qx_602 = ((NU64)xs_20[i_271]);
                                      returnLabelX60Qh_1242: ;}}
                                  outs_79[k_271] = X60Qx_602;
                                  i_271 = ((NI64)(i_271 + si_271));
                                  j_271 = ((NI64)(j_271 + sj_271));
                                  k_271 = ((NI64)(k_271 + IL64(1)));}
                                if (!(k_271 < last_271)) break;}}
                            ;
                            XC2QXB4Qlx_511: ;}
                          X60Qx_601 = nextRun_0_bufycwoyy1(w_7);
                          if (!(X60Qx_601)) break;}}
                      ;
                      XC2QXB4Qlx_509: ;}}
                  XC2QXB4Qce_500: ;}
                XC2QXB4Qce_491: ;}
              XC2QXB4Qce_482: ;}}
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
ErrorCode_0_sysvq0asl signedToFloat_0_casgqvlte(Walk_0_bufycwoyy1* w_8, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* x_8, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* o_8){
  switch ((*x_8).d_00.dtype_0){
    case IL64(1):
    {
      {
        NI8* xs_21;
        {
          {
            xs_21 = (*(&(*x_8).d_00.i8_0)).first_0;
            returnLabelX60Qh_1245: ;}}
        NI8* ys_20;
        {
          {
            ys_20 = (*(&(*x_8).d_00.i8_0)).first_0;
            returnLabelX60Qh_1248: ;}}
        NI8* os_12;
        {
          {
            os_12 = (*(&(*x_8).d_00.i8_0)).first_0;
            returnLabelX60Qh_1251: ;}}
        NI64 xlen_20;
        {
          {
            xlen_20 = (*(&(*x_8).d_00.i8_0)).count_0;
            returnLabelX60Qh_1254: ;}}
        NI64 ylen_20;
        {
          {
            ylen_20 = (*(&(*x_8).d_00.i8_0)).count_0;
            returnLabelX60Qh_1257: ;}}
        NI64 olen_20;
        {
          {
            olen_20 = (*(&(*x_8).d_00.i8_0)).count_0;
            returnLabelX60Qh_1260: ;}}
        switch ((*o_8).d_00.dtype_0){
          case IL64(9):
          {
            {
              NF32* outs_82;
              {
                {
                  outs_82 = (*(&(*o_8).d_00.f32_0)).first_0;
                  returnLabelX60Qh_1263: ;}}
              NI64 outlen_82;
              {
                {
                  outlen_82 = (*(&(*o_8).d_00.f32_0)).count_0;
                  returnLabelX60Qh_1266: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_0 = checkWalk_0_bufycwoyy1((&(*w_8)), xlen_20, ylen_20, outlen_82);
              if  (X60QcanRaise_0) {
                return X60QcanRaise_0;}
              ;
              if  ((!((*w_8).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_3;}
              ;
              XC2QXB4Qcz_4: ;
              if  ((!((*w_8).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_3;}
              ;
              XC2QXB4Qct_1: ;
              {
                {
                  NI64 k_272 = IL64(0);
                  NB8 X60Qx_603 = nextRun_0_bufycwoyy1(w_8);
                  if  (X60Qx_603) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_272 = (*w_8).i_0;
                        NI64 j_272 = (*w_8).j_0;
                        NI64 si_272 = IL64(1);
                        NI64 sj_272 = IL64(1);
                        NI64 last_272 = ((NI64)(k_272 + (*w_8).n_0));
                        if  (k_272 < last_272) {
                          while  (NIM_TRUE) {
                            {
                              NF32 X60Qx_604 = single_1_sincritmb(((NF64)xs_21[i_272]));
                              outs_82[k_272] = X60Qx_604;
                              i_272 = ((NI64)(i_272 + si_272));
                              j_272 = ((NI64)(j_272 + sj_272));
                              k_272 = ((NI64)(k_272 + IL64(1)));}
                            if (!(k_272 < last_272)) break;}}
                        ;
                        XC2QXB4Qlx_8: ;}
                      X60Qx_603 = nextRun_0_bufycwoyy1(w_8);
                      if (!(X60Qx_603)) break;}}
                  ;
                  XC2QXB4Qlx_6: ;}}
              goto XC2QXB4Qce_2;
              XC2QXB4Qcl_3: ;
              {
                if  ((!((*w_8).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_12;}
                ;
                XC2QXB4Qcz_13: ;
                if  ((!((*w_8).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_12;}
                ;
                XC2QXB4Qct_10: ;
                {
                  {
                    NI64 k_273 = IL64(0);
                    NB8 X60Qx_605 = nextRun_0_bufycwoyy1(w_8);
                    if  (X60Qx_605) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_273 = (*w_8).i_0;
                          NI64 j_273 = (*w_8).j_0;
                          NI64 si_273 = IL64(1);
                          NI64 sj_273 = IL64(0);
                          NI64 last_273 = ((NI64)(k_273 + (*w_8).n_0));
                          if  (k_273 < last_273) {
                            while  (NIM_TRUE) {
                              {
                                NF32 X60Qx_606 = single_1_sincritmb(((NF64)xs_21[i_273]));
                                outs_82[k_273] = X60Qx_606;
                                i_273 = ((NI64)(i_273 + si_273));
                                j_273 = ((NI64)(j_273 + sj_273));
                                k_273 = ((NI64)(k_273 + IL64(1)));}
                              if (!(k_273 < last_273)) break;}}
                          ;
                          XC2QXB4Qlx_17: ;}
                        X60Qx_605 = nextRun_0_bufycwoyy1(w_8);
                        if (!(X60Qx_605)) break;}}
                    ;
                    XC2QXB4Qlx_15: ;}}
                goto XC2QXB4Qce_11;
                XC2QXB4Qcl_12: ;
                {
                  if  ((!((*w_8).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_21;}
                  ;
                  XC2QXB4Qcz_22: ;
                  if  ((!((*w_8).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_21;}
                  ;
                  XC2QXB4Qct_19: ;
                  {
                    {
                      NI64 k_274 = IL64(0);
                      NB8 X60Qx_607 = nextRun_0_bufycwoyy1(w_8);
                      if  (X60Qx_607) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_274 = (*w_8).i_0;
                            NI64 j_274 = (*w_8).j_0;
                            NI64 si_274 = IL64(0);
                            NI64 sj_274 = IL64(1);
                            NI64 last_274 = ((NI64)(k_274 + (*w_8).n_0));
                            if  (k_274 < last_274) {
                              while  (NIM_TRUE) {
                                {
                                  NF32 X60Qx_608 = single_1_sincritmb(((NF64)xs_21[i_274]));
                                  outs_82[k_274] = X60Qx_608;
                                  i_274 = ((NI64)(i_274 + si_274));
                                  j_274 = ((NI64)(j_274 + sj_274));
                                  k_274 = ((NI64)(k_274 + IL64(1)));}
                                if (!(k_274 < last_274)) break;}}
                            ;
                            XC2QXB4Qlx_26: ;}
                          X60Qx_607 = nextRun_0_bufycwoyy1(w_8);
                          if (!(X60Qx_607)) break;}}
                      ;
                      XC2QXB4Qlx_24: ;}}
                  goto XC2QXB4Qce_20;
                  XC2QXB4Qcl_21: ;
                  {
                    {
                      NI64 k_275 = IL64(0);
                      NB8 X60Qx_609 = nextRun_0_bufycwoyy1(w_8);
                      if  (X60Qx_609) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_275 = (*w_8).i_0;
                            NI64 j_275 = (*w_8).j_0;
                            NI64 si_275 = (*w_8).si_0;
                            NI64 sj_275 = (*w_8).sj_0;
                            NI64 last_275 = ((NI64)(k_275 + (*w_8).n_0));
                            if  (k_275 < last_275) {
                              while  (NIM_TRUE) {
                                {
                                  NF32 X60Qx_610 = single_1_sincritmb(((NF64)xs_21[i_275]));
                                  outs_82[k_275] = X60Qx_610;
                                  i_275 = ((NI64)(i_275 + si_275));
                                  j_275 = ((NI64)(j_275 + sj_275));
                                  k_275 = ((NI64)(k_275 + IL64(1)));}
                                if (!(k_275 < last_275)) break;}}
                            ;
                            XC2QXB4Qlx_31: ;}
                          X60Qx_609 = nextRun_0_bufycwoyy1(w_8);
                          if (!(X60Qx_609)) break;}}
                      ;
                      XC2QXB4Qlx_29: ;}}
                  XC2QXB4Qce_20: ;}
                XC2QXB4Qce_11: ;}
              XC2QXB4Qce_2: ;}}
          break;
          case IL64(10):
          {
            {
              NF64* outs_83;
              {
                {
                  outs_83 = (*(&(*o_8).d_00.f64_0)).first_0;
                  returnLabelX60Qh_1269: ;}}
              NI64 outlen_83;
              {
                {
                  outlen_83 = (*(&(*o_8).d_00.f64_0)).count_0;
                  returnLabelX60Qh_1272: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_1 = checkWalk_0_bufycwoyy1((&(*w_8)), xlen_20, ylen_20, outlen_83);
              if  (X60QcanRaise_1) {
                return X60QcanRaise_1;}
              ;
              if  ((!((*w_8).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_35;}
              ;
              XC2QXB4Qcz_36: ;
              if  ((!((*w_8).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_35;}
              ;
              XC2QXB4Qct_33: ;
              {
                {
                  NI64 k_276 = IL64(0);
                  NB8 X60Qx_611 = nextRun_0_bufycwoyy1(w_8);
                  if  (X60Qx_611) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_276 = (*w_8).i_0;
                        NI64 j_276 = (*w_8).j_0;
                        NI64 si_276 = IL64(1);
                        NI64 sj_276 = IL64(1);
                        NI64 last_276 = ((NI64)(k_276 + (*w_8).n_0));
                        if  (k_276 < last_276) {
                          while  (NIM_TRUE) {
                            {
                              outs_83[k_276] = ((NF64)xs_21[i_276]);
                              i_276 = ((NI64)(i_276 + si_276));
                              j_276 = ((NI64)(j_276 + sj_276));
                              k_276 = ((NI64)(k_276 + IL64(1)));}
                            if (!(k_276 < last_276)) break;}}
                        ;
                        XC2QXB4Qlx_40: ;}
                      X60Qx_611 = nextRun_0_bufycwoyy1(w_8);
                      if (!(X60Qx_611)) break;}}
                  ;
                  XC2QXB4Qlx_38: ;}}
              goto XC2QXB4Qce_34;
              XC2QXB4Qcl_35: ;
              {
                if  ((!((*w_8).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_44;}
                ;
                XC2QXB4Qcz_45: ;
                if  ((!((*w_8).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_44;}
                ;
                XC2QXB4Qct_42: ;
                {
                  {
                    NI64 k_277 = IL64(0);
                    NB8 X60Qx_612 = nextRun_0_bufycwoyy1(w_8);
                    if  (X60Qx_612) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_277 = (*w_8).i_0;
                          NI64 j_277 = (*w_8).j_0;
                          NI64 si_277 = IL64(1);
                          NI64 sj_277 = IL64(0);
                          NI64 last_277 = ((NI64)(k_277 + (*w_8).n_0));
                          if  (k_277 < last_277) {
                            while  (NIM_TRUE) {
                              {
                                outs_83[k_277] = ((NF64)xs_21[i_277]);
                                i_277 = ((NI64)(i_277 + si_277));
                                j_277 = ((NI64)(j_277 + sj_277));
                                k_277 = ((NI64)(k_277 + IL64(1)));}
                              if (!(k_277 < last_277)) break;}}
                          ;
                          XC2QXB4Qlx_49: ;}
                        X60Qx_612 = nextRun_0_bufycwoyy1(w_8);
                        if (!(X60Qx_612)) break;}}
                    ;
                    XC2QXB4Qlx_47: ;}}
                goto XC2QXB4Qce_43;
                XC2QXB4Qcl_44: ;
                {
                  if  ((!((*w_8).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_53;}
                  ;
                  XC2QXB4Qcz_54: ;
                  if  ((!((*w_8).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_53;}
                  ;
                  XC2QXB4Qct_51: ;
                  {
                    {
                      NI64 k_278 = IL64(0);
                      NB8 X60Qx_613 = nextRun_0_bufycwoyy1(w_8);
                      if  (X60Qx_613) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_278 = (*w_8).i_0;
                            NI64 j_278 = (*w_8).j_0;
                            NI64 si_278 = IL64(0);
                            NI64 sj_278 = IL64(1);
                            NI64 last_278 = ((NI64)(k_278 + (*w_8).n_0));
                            if  (k_278 < last_278) {
                              while  (NIM_TRUE) {
                                {
                                  outs_83[k_278] = ((NF64)xs_21[i_278]);
                                  i_278 = ((NI64)(i_278 + si_278));
                                  j_278 = ((NI64)(j_278 + sj_278));
                                  k_278 = ((NI64)(k_278 + IL64(1)));}
                                if (!(k_278 < last_278)) break;}}
                            ;
                            XC2QXB4Qlx_58: ;}
                          X60Qx_613 = nextRun_0_bufycwoyy1(w_8);
                          if (!(X60Qx_613)) break;}}
                      ;
                      XC2QXB4Qlx_56: ;}}
                  goto XC2QXB4Qce_52;
                  XC2QXB4Qcl_53: ;
                  {
                    {
                      NI64 k_279 = IL64(0);
                      NB8 X60Qx_614 = nextRun_0_bufycwoyy1(w_8);
                      if  (X60Qx_614) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_279 = (*w_8).i_0;
                            NI64 j_279 = (*w_8).j_0;
                            NI64 si_279 = (*w_8).si_0;
                            NI64 sj_279 = (*w_8).sj_0;
                            NI64 last_279 = ((NI64)(k_279 + (*w_8).n_0));
                            if  (k_279 < last_279) {
                              while  (NIM_TRUE) {
                                {
                                  outs_83[k_279] = ((NF64)xs_21[i_279]);
                                  i_279 = ((NI64)(i_279 + si_279));
                                  j_279 = ((NI64)(j_279 + sj_279));
                                  k_279 = ((NI64)(k_279 + IL64(1)));}
                                if (!(k_279 < last_279)) break;}}
                            ;
                            XC2QXB4Qlx_63: ;}
                          X60Qx_614 = nextRun_0_bufycwoyy1(w_8);
                          if (!(X60Qx_614)) break;}}
                      ;
                      XC2QXB4Qlx_61: ;}}
                  XC2QXB4Qce_52: ;}
                XC2QXB4Qce_43: ;}
              XC2QXB4Qce_34: ;}}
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
        NI16* xs_22;
        {
          {
            xs_22 = (*(&(*x_8).d_00.i16_0)).first_0;
            returnLabelX60Qh_1275: ;}}
        NI16* ys_21;
        {
          {
            ys_21 = (*(&(*x_8).d_00.i16_0)).first_0;
            returnLabelX60Qh_1278: ;}}
        NI16* os_13;
        {
          {
            os_13 = (*(&(*x_8).d_00.i16_0)).first_0;
            returnLabelX60Qh_1281: ;}}
        NI64 xlen_21;
        {
          {
            xlen_21 = (*(&(*x_8).d_00.i16_0)).count_0;
            returnLabelX60Qh_1284: ;}}
        NI64 ylen_21;
        {
          {
            ylen_21 = (*(&(*x_8).d_00.i16_0)).count_0;
            returnLabelX60Qh_1287: ;}}
        NI64 olen_21;
        {
          {
            olen_21 = (*(&(*x_8).d_00.i16_0)).count_0;
            returnLabelX60Qh_1290: ;}}
        switch ((*o_8).d_00.dtype_0){
          case IL64(9):
          {
            {
              NF32* outs_84;
              {
                {
                  outs_84 = (*(&(*o_8).d_00.f32_0)).first_0;
                  returnLabelX60Qh_1293: ;}}
              NI64 outlen_84;
              {
                {
                  outlen_84 = (*(&(*o_8).d_00.f32_0)).count_0;
                  returnLabelX60Qh_1296: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_2 = checkWalk_0_bufycwoyy1((&(*w_8)), xlen_21, ylen_21, outlen_84);
              if  (X60QcanRaise_2) {
                return X60QcanRaise_2;}
              ;
              if  ((!((*w_8).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_67;}
              ;
              XC2QXB4Qcz_68: ;
              if  ((!((*w_8).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_67;}
              ;
              XC2QXB4Qct_65: ;
              {
                {
                  NI64 k_280 = IL64(0);
                  NB8 X60Qx_615 = nextRun_0_bufycwoyy1(w_8);
                  if  (X60Qx_615) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_280 = (*w_8).i_0;
                        NI64 j_280 = (*w_8).j_0;
                        NI64 si_280 = IL64(1);
                        NI64 sj_280 = IL64(1);
                        NI64 last_280 = ((NI64)(k_280 + (*w_8).n_0));
                        if  (k_280 < last_280) {
                          while  (NIM_TRUE) {
                            {
                              NF32 X60Qx_616 = single_1_sincritmb(((NF64)xs_22[i_280]));
                              outs_84[k_280] = X60Qx_616;
                              i_280 = ((NI64)(i_280 + si_280));
                              j_280 = ((NI64)(j_280 + sj_280));
                              k_280 = ((NI64)(k_280 + IL64(1)));}
                            if (!(k_280 < last_280)) break;}}
                        ;
                        XC2QXB4Qlx_72: ;}
                      X60Qx_615 = nextRun_0_bufycwoyy1(w_8);
                      if (!(X60Qx_615)) break;}}
                  ;
                  XC2QXB4Qlx_70: ;}}
              goto XC2QXB4Qce_66;
              XC2QXB4Qcl_67: ;
              {
                if  ((!((*w_8).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_76;}
                ;
                XC2QXB4Qcz_77: ;
                if  ((!((*w_8).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_76;}
                ;
                XC2QXB4Qct_74: ;
                {
                  {
                    NI64 k_281 = IL64(0);
                    NB8 X60Qx_617 = nextRun_0_bufycwoyy1(w_8);
                    if  (X60Qx_617) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_281 = (*w_8).i_0;
                          NI64 j_281 = (*w_8).j_0;
                          NI64 si_281 = IL64(1);
                          NI64 sj_281 = IL64(0);
                          NI64 last_281 = ((NI64)(k_281 + (*w_8).n_0));
                          if  (k_281 < last_281) {
                            while  (NIM_TRUE) {
                              {
                                NF32 X60Qx_618 = single_1_sincritmb(((NF64)xs_22[i_281]));
                                outs_84[k_281] = X60Qx_618;
                                i_281 = ((NI64)(i_281 + si_281));
                                j_281 = ((NI64)(j_281 + sj_281));
                                k_281 = ((NI64)(k_281 + IL64(1)));}
                              if (!(k_281 < last_281)) break;}}
                          ;
                          XC2QXB4Qlx_81: ;}
                        X60Qx_617 = nextRun_0_bufycwoyy1(w_8);
                        if (!(X60Qx_617)) break;}}
                    ;
                    XC2QXB4Qlx_79: ;}}
                goto XC2QXB4Qce_75;
                XC2QXB4Qcl_76: ;
                {
                  if  ((!((*w_8).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_85;}
                  ;
                  XC2QXB4Qcz_86: ;
                  if  ((!((*w_8).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_85;}
                  ;
                  XC2QXB4Qct_83: ;
                  {
                    {
                      NI64 k_282 = IL64(0);
                      NB8 X60Qx_619 = nextRun_0_bufycwoyy1(w_8);
                      if  (X60Qx_619) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_282 = (*w_8).i_0;
                            NI64 j_282 = (*w_8).j_0;
                            NI64 si_282 = IL64(0);
                            NI64 sj_282 = IL64(1);
                            NI64 last_282 = ((NI64)(k_282 + (*w_8).n_0));
                            if  (k_282 < last_282) {
                              while  (NIM_TRUE) {
                                {
                                  NF32 X60Qx_620 = single_1_sincritmb(((NF64)xs_22[i_282]));
                                  outs_84[k_282] = X60Qx_620;
                                  i_282 = ((NI64)(i_282 + si_282));
                                  j_282 = ((NI64)(j_282 + sj_282));
                                  k_282 = ((NI64)(k_282 + IL64(1)));}
                                if (!(k_282 < last_282)) break;}}
                            ;
                            XC2QXB4Qlx_90: ;}
                          X60Qx_619 = nextRun_0_bufycwoyy1(w_8);
                          if (!(X60Qx_619)) break;}}
                      ;
                      XC2QXB4Qlx_88: ;}}
                  goto XC2QXB4Qce_84;
                  XC2QXB4Qcl_85: ;
                  {
                    {
                      NI64 k_283 = IL64(0);
                      NB8 X60Qx_621 = nextRun_0_bufycwoyy1(w_8);
                      if  (X60Qx_621) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_283 = (*w_8).i_0;
                            NI64 j_283 = (*w_8).j_0;
                            NI64 si_283 = (*w_8).si_0;
                            NI64 sj_283 = (*w_8).sj_0;
                            NI64 last_283 = ((NI64)(k_283 + (*w_8).n_0));
                            if  (k_283 < last_283) {
                              while  (NIM_TRUE) {
                                {
                                  NF32 X60Qx_622 = single_1_sincritmb(((NF64)xs_22[i_283]));
                                  outs_84[k_283] = X60Qx_622;
                                  i_283 = ((NI64)(i_283 + si_283));
                                  j_283 = ((NI64)(j_283 + sj_283));
                                  k_283 = ((NI64)(k_283 + IL64(1)));}
                                if (!(k_283 < last_283)) break;}}
                            ;
                            XC2QXB4Qlx_95: ;}
                          X60Qx_621 = nextRun_0_bufycwoyy1(w_8);
                          if (!(X60Qx_621)) break;}}
                      ;
                      XC2QXB4Qlx_93: ;}}
                  XC2QXB4Qce_84: ;}
                XC2QXB4Qce_75: ;}
              XC2QXB4Qce_66: ;}}
          break;
          case IL64(10):
          {
            {
              NF64* outs_85;
              {
                {
                  outs_85 = (*(&(*o_8).d_00.f64_0)).first_0;
                  returnLabelX60Qh_1299: ;}}
              NI64 outlen_85;
              {
                {
                  outlen_85 = (*(&(*o_8).d_00.f64_0)).count_0;
                  returnLabelX60Qh_1302: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_3 = checkWalk_0_bufycwoyy1((&(*w_8)), xlen_21, ylen_21, outlen_85);
              if  (X60QcanRaise_3) {
                return X60QcanRaise_3;}
              ;
              if  ((!((*w_8).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_99;}
              ;
              XC2QXB4Qcz_100: ;
              if  ((!((*w_8).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_99;}
              ;
              XC2QXB4Qct_97: ;
              {
                {
                  NI64 k_284 = IL64(0);
                  NB8 X60Qx_623 = nextRun_0_bufycwoyy1(w_8);
                  if  (X60Qx_623) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_284 = (*w_8).i_0;
                        NI64 j_284 = (*w_8).j_0;
                        NI64 si_284 = IL64(1);
                        NI64 sj_284 = IL64(1);
                        NI64 last_284 = ((NI64)(k_284 + (*w_8).n_0));
                        if  (k_284 < last_284) {
                          while  (NIM_TRUE) {
                            {
                              outs_85[k_284] = ((NF64)xs_22[i_284]);
                              i_284 = ((NI64)(i_284 + si_284));
                              j_284 = ((NI64)(j_284 + sj_284));
                              k_284 = ((NI64)(k_284 + IL64(1)));}
                            if (!(k_284 < last_284)) break;}}
                        ;
                        XC2QXB4Qlx_104: ;}
                      X60Qx_623 = nextRun_0_bufycwoyy1(w_8);
                      if (!(X60Qx_623)) break;}}
                  ;
                  XC2QXB4Qlx_102: ;}}
              goto XC2QXB4Qce_98;
              XC2QXB4Qcl_99: ;
              {
                if  ((!((*w_8).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_108;}
                ;
                XC2QXB4Qcz_109: ;
                if  ((!((*w_8).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_108;}
                ;
                XC2QXB4Qct_106: ;
                {
                  {
                    NI64 k_285 = IL64(0);
                    NB8 X60Qx_624 = nextRun_0_bufycwoyy1(w_8);
                    if  (X60Qx_624) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_285 = (*w_8).i_0;
                          NI64 j_285 = (*w_8).j_0;
                          NI64 si_285 = IL64(1);
                          NI64 sj_285 = IL64(0);
                          NI64 last_285 = ((NI64)(k_285 + (*w_8).n_0));
                          if  (k_285 < last_285) {
                            while  (NIM_TRUE) {
                              {
                                outs_85[k_285] = ((NF64)xs_22[i_285]);
                                i_285 = ((NI64)(i_285 + si_285));
                                j_285 = ((NI64)(j_285 + sj_285));
                                k_285 = ((NI64)(k_285 + IL64(1)));}
                              if (!(k_285 < last_285)) break;}}
                          ;
                          XC2QXB4Qlx_113: ;}
                        X60Qx_624 = nextRun_0_bufycwoyy1(w_8);
                        if (!(X60Qx_624)) break;}}
                    ;
                    XC2QXB4Qlx_111: ;}}
                goto XC2QXB4Qce_107;
                XC2QXB4Qcl_108: ;
                {
                  if  ((!((*w_8).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_117;}
                  ;
                  XC2QXB4Qcz_118: ;
                  if  ((!((*w_8).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_117;}
                  ;
                  XC2QXB4Qct_115: ;
                  {
                    {
                      NI64 k_286 = IL64(0);
                      NB8 X60Qx_625 = nextRun_0_bufycwoyy1(w_8);
                      if  (X60Qx_625) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_286 = (*w_8).i_0;
                            NI64 j_286 = (*w_8).j_0;
                            NI64 si_286 = IL64(0);
                            NI64 sj_286 = IL64(1);
                            NI64 last_286 = ((NI64)(k_286 + (*w_8).n_0));
                            if  (k_286 < last_286) {
                              while  (NIM_TRUE) {
                                {
                                  outs_85[k_286] = ((NF64)xs_22[i_286]);
                                  i_286 = ((NI64)(i_286 + si_286));
                                  j_286 = ((NI64)(j_286 + sj_286));
                                  k_286 = ((NI64)(k_286 + IL64(1)));}
                                if (!(k_286 < last_286)) break;}}
                            ;
                            XC2QXB4Qlx_122: ;}
                          X60Qx_625 = nextRun_0_bufycwoyy1(w_8);
                          if (!(X60Qx_625)) break;}}
                      ;
                      XC2QXB4Qlx_120: ;}}
                  goto XC2QXB4Qce_116;
                  XC2QXB4Qcl_117: ;
                  {
                    {
                      NI64 k_287 = IL64(0);
                      NB8 X60Qx_626 = nextRun_0_bufycwoyy1(w_8);
                      if  (X60Qx_626) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_287 = (*w_8).i_0;
                            NI64 j_287 = (*w_8).j_0;
                            NI64 si_287 = (*w_8).si_0;
                            NI64 sj_287 = (*w_8).sj_0;
                            NI64 last_287 = ((NI64)(k_287 + (*w_8).n_0));
                            if  (k_287 < last_287) {
                              while  (NIM_TRUE) {
                                {
                                  outs_85[k_287] = ((NF64)xs_22[i_287]);
                                  i_287 = ((NI64)(i_287 + si_287));
                                  j_287 = ((NI64)(j_287 + sj_287));
                                  k_287 = ((NI64)(k_287 + IL64(1)));}
                                if (!(k_287 < last_287)) break;}}
                            ;
                            XC2QXB4Qlx_127: ;}
                          X60Qx_626 = nextRun_0_bufycwoyy1(w_8);
                          if (!(X60Qx_626)) break;}}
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
    case IL64(3):
    {
      {
        NI32* xs_23;
        {
          {
            xs_23 = (*(&(*x_8).d_00.i32_0)).first_0;
            returnLabelX60Qh_1305: ;}}
        NI32* ys_22;
        {
          {
            ys_22 = (*(&(*x_8).d_00.i32_0)).first_0;
            returnLabelX60Qh_1308: ;}}
        NI32* os_14;
        {
          {
            os_14 = (*(&(*x_8).d_00.i32_0)).first_0;
            returnLabelX60Qh_1311: ;}}
        NI64 xlen_22;
        {
          {
            xlen_22 = (*(&(*x_8).d_00.i32_0)).count_0;
            returnLabelX60Qh_1314: ;}}
        NI64 ylen_22;
        {
          {
            ylen_22 = (*(&(*x_8).d_00.i32_0)).count_0;
            returnLabelX60Qh_1317: ;}}
        NI64 olen_22;
        {
          {
            olen_22 = (*(&(*x_8).d_00.i32_0)).count_0;
            returnLabelX60Qh_1320: ;}}
        switch ((*o_8).d_00.dtype_0){
          case IL64(9):
          {
            {
              NF32* outs_86;
              {
                {
                  outs_86 = (*(&(*o_8).d_00.f32_0)).first_0;
                  returnLabelX60Qh_1323: ;}}
              NI64 outlen_86;
              {
                {
                  outlen_86 = (*(&(*o_8).d_00.f32_0)).count_0;
                  returnLabelX60Qh_1326: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_4 = checkWalk_0_bufycwoyy1((&(*w_8)), xlen_22, ylen_22, outlen_86);
              if  (X60QcanRaise_4) {
                return X60QcanRaise_4;}
              ;
              if  ((!((*w_8).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_131;}
              ;
              XC2QXB4Qcz_132: ;
              if  ((!((*w_8).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_131;}
              ;
              XC2QXB4Qct_129: ;
              {
                {
                  NI64 k_288 = IL64(0);
                  NB8 X60Qx_627 = nextRun_0_bufycwoyy1(w_8);
                  if  (X60Qx_627) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_288 = (*w_8).i_0;
                        NI64 j_288 = (*w_8).j_0;
                        NI64 si_288 = IL64(1);
                        NI64 sj_288 = IL64(1);
                        NI64 last_288 = ((NI64)(k_288 + (*w_8).n_0));
                        if  (k_288 < last_288) {
                          while  (NIM_TRUE) {
                            {
                              NF32 X60Qx_628 = single_1_sincritmb(((NF64)xs_23[i_288]));
                              outs_86[k_288] = X60Qx_628;
                              i_288 = ((NI64)(i_288 + si_288));
                              j_288 = ((NI64)(j_288 + sj_288));
                              k_288 = ((NI64)(k_288 + IL64(1)));}
                            if (!(k_288 < last_288)) break;}}
                        ;
                        XC2QXB4Qlx_136: ;}
                      X60Qx_627 = nextRun_0_bufycwoyy1(w_8);
                      if (!(X60Qx_627)) break;}}
                  ;
                  XC2QXB4Qlx_134: ;}}
              goto XC2QXB4Qce_130;
              XC2QXB4Qcl_131: ;
              {
                if  ((!((*w_8).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_140;}
                ;
                XC2QXB4Qcz_141: ;
                if  ((!((*w_8).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_140;}
                ;
                XC2QXB4Qct_138: ;
                {
                  {
                    NI64 k_289 = IL64(0);
                    NB8 X60Qx_629 = nextRun_0_bufycwoyy1(w_8);
                    if  (X60Qx_629) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_289 = (*w_8).i_0;
                          NI64 j_289 = (*w_8).j_0;
                          NI64 si_289 = IL64(1);
                          NI64 sj_289 = IL64(0);
                          NI64 last_289 = ((NI64)(k_289 + (*w_8).n_0));
                          if  (k_289 < last_289) {
                            while  (NIM_TRUE) {
                              {
                                NF32 X60Qx_630 = single_1_sincritmb(((NF64)xs_23[i_289]));
                                outs_86[k_289] = X60Qx_630;
                                i_289 = ((NI64)(i_289 + si_289));
                                j_289 = ((NI64)(j_289 + sj_289));
                                k_289 = ((NI64)(k_289 + IL64(1)));}
                              if (!(k_289 < last_289)) break;}}
                          ;
                          XC2QXB4Qlx_145: ;}
                        X60Qx_629 = nextRun_0_bufycwoyy1(w_8);
                        if (!(X60Qx_629)) break;}}
                    ;
                    XC2QXB4Qlx_143: ;}}
                goto XC2QXB4Qce_139;
                XC2QXB4Qcl_140: ;
                {
                  if  ((!((*w_8).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_149;}
                  ;
                  XC2QXB4Qcz_150: ;
                  if  ((!((*w_8).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_149;}
                  ;
                  XC2QXB4Qct_147: ;
                  {
                    {
                      NI64 k_290 = IL64(0);
                      NB8 X60Qx_631 = nextRun_0_bufycwoyy1(w_8);
                      if  (X60Qx_631) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_290 = (*w_8).i_0;
                            NI64 j_290 = (*w_8).j_0;
                            NI64 si_290 = IL64(0);
                            NI64 sj_290 = IL64(1);
                            NI64 last_290 = ((NI64)(k_290 + (*w_8).n_0));
                            if  (k_290 < last_290) {
                              while  (NIM_TRUE) {
                                {
                                  NF32 X60Qx_632 = single_1_sincritmb(((NF64)xs_23[i_290]));
                                  outs_86[k_290] = X60Qx_632;
                                  i_290 = ((NI64)(i_290 + si_290));
                                  j_290 = ((NI64)(j_290 + sj_290));
                                  k_290 = ((NI64)(k_290 + IL64(1)));}
                                if (!(k_290 < last_290)) break;}}
                            ;
                            XC2QXB4Qlx_154: ;}
                          X60Qx_631 = nextRun_0_bufycwoyy1(w_8);
                          if (!(X60Qx_631)) break;}}
                      ;
                      XC2QXB4Qlx_152: ;}}
                  goto XC2QXB4Qce_148;
                  XC2QXB4Qcl_149: ;
                  {
                    {
                      NI64 k_291 = IL64(0);
                      NB8 X60Qx_633 = nextRun_0_bufycwoyy1(w_8);
                      if  (X60Qx_633) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_291 = (*w_8).i_0;
                            NI64 j_291 = (*w_8).j_0;
                            NI64 si_291 = (*w_8).si_0;
                            NI64 sj_291 = (*w_8).sj_0;
                            NI64 last_291 = ((NI64)(k_291 + (*w_8).n_0));
                            if  (k_291 < last_291) {
                              while  (NIM_TRUE) {
                                {
                                  NF32 X60Qx_634 = single_1_sincritmb(((NF64)xs_23[i_291]));
                                  outs_86[k_291] = X60Qx_634;
                                  i_291 = ((NI64)(i_291 + si_291));
                                  j_291 = ((NI64)(j_291 + sj_291));
                                  k_291 = ((NI64)(k_291 + IL64(1)));}
                                if (!(k_291 < last_291)) break;}}
                            ;
                            XC2QXB4Qlx_159: ;}
                          X60Qx_633 = nextRun_0_bufycwoyy1(w_8);
                          if (!(X60Qx_633)) break;}}
                      ;
                      XC2QXB4Qlx_157: ;}}
                  XC2QXB4Qce_148: ;}
                XC2QXB4Qce_139: ;}
              XC2QXB4Qce_130: ;}}
          break;
          case IL64(10):
          {
            {
              NF64* outs_87;
              {
                {
                  outs_87 = (*(&(*o_8).d_00.f64_0)).first_0;
                  returnLabelX60Qh_1329: ;}}
              NI64 outlen_87;
              {
                {
                  outlen_87 = (*(&(*o_8).d_00.f64_0)).count_0;
                  returnLabelX60Qh_1332: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_5 = checkWalk_0_bufycwoyy1((&(*w_8)), xlen_22, ylen_22, outlen_87);
              if  (X60QcanRaise_5) {
                return X60QcanRaise_5;}
              ;
              if  ((!((*w_8).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_163;}
              ;
              XC2QXB4Qcz_164: ;
              if  ((!((*w_8).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_163;}
              ;
              XC2QXB4Qct_161: ;
              {
                {
                  NI64 k_292 = IL64(0);
                  NB8 X60Qx_635 = nextRun_0_bufycwoyy1(w_8);
                  if  (X60Qx_635) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_292 = (*w_8).i_0;
                        NI64 j_292 = (*w_8).j_0;
                        NI64 si_292 = IL64(1);
                        NI64 sj_292 = IL64(1);
                        NI64 last_292 = ((NI64)(k_292 + (*w_8).n_0));
                        if  (k_292 < last_292) {
                          while  (NIM_TRUE) {
                            {
                              outs_87[k_292] = ((NF64)xs_23[i_292]);
                              i_292 = ((NI64)(i_292 + si_292));
                              j_292 = ((NI64)(j_292 + sj_292));
                              k_292 = ((NI64)(k_292 + IL64(1)));}
                            if (!(k_292 < last_292)) break;}}
                        ;
                        XC2QXB4Qlx_168: ;}
                      X60Qx_635 = nextRun_0_bufycwoyy1(w_8);
                      if (!(X60Qx_635)) break;}}
                  ;
                  XC2QXB4Qlx_166: ;}}
              goto XC2QXB4Qce_162;
              XC2QXB4Qcl_163: ;
              {
                if  ((!((*w_8).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_172;}
                ;
                XC2QXB4Qcz_173: ;
                if  ((!((*w_8).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_172;}
                ;
                XC2QXB4Qct_170: ;
                {
                  {
                    NI64 k_293 = IL64(0);
                    NB8 X60Qx_636 = nextRun_0_bufycwoyy1(w_8);
                    if  (X60Qx_636) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_293 = (*w_8).i_0;
                          NI64 j_293 = (*w_8).j_0;
                          NI64 si_293 = IL64(1);
                          NI64 sj_293 = IL64(0);
                          NI64 last_293 = ((NI64)(k_293 + (*w_8).n_0));
                          if  (k_293 < last_293) {
                            while  (NIM_TRUE) {
                              {
                                outs_87[k_293] = ((NF64)xs_23[i_293]);
                                i_293 = ((NI64)(i_293 + si_293));
                                j_293 = ((NI64)(j_293 + sj_293));
                                k_293 = ((NI64)(k_293 + IL64(1)));}
                              if (!(k_293 < last_293)) break;}}
                          ;
                          XC2QXB4Qlx_177: ;}
                        X60Qx_636 = nextRun_0_bufycwoyy1(w_8);
                        if (!(X60Qx_636)) break;}}
                    ;
                    XC2QXB4Qlx_175: ;}}
                goto XC2QXB4Qce_171;
                XC2QXB4Qcl_172: ;
                {
                  if  ((!((*w_8).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_181;}
                  ;
                  XC2QXB4Qcz_182: ;
                  if  ((!((*w_8).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_181;}
                  ;
                  XC2QXB4Qct_179: ;
                  {
                    {
                      NI64 k_294 = IL64(0);
                      NB8 X60Qx_637 = nextRun_0_bufycwoyy1(w_8);
                      if  (X60Qx_637) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_294 = (*w_8).i_0;
                            NI64 j_294 = (*w_8).j_0;
                            NI64 si_294 = IL64(0);
                            NI64 sj_294 = IL64(1);
                            NI64 last_294 = ((NI64)(k_294 + (*w_8).n_0));
                            if  (k_294 < last_294) {
                              while  (NIM_TRUE) {
                                {
                                  outs_87[k_294] = ((NF64)xs_23[i_294]);
                                  i_294 = ((NI64)(i_294 + si_294));
                                  j_294 = ((NI64)(j_294 + sj_294));
                                  k_294 = ((NI64)(k_294 + IL64(1)));}
                                if (!(k_294 < last_294)) break;}}
                            ;
                            XC2QXB4Qlx_186: ;}
                          X60Qx_637 = nextRun_0_bufycwoyy1(w_8);
                          if (!(X60Qx_637)) break;}}
                      ;
                      XC2QXB4Qlx_184: ;}}
                  goto XC2QXB4Qce_180;
                  XC2QXB4Qcl_181: ;
                  {
                    {
                      NI64 k_295 = IL64(0);
                      NB8 X60Qx_638 = nextRun_0_bufycwoyy1(w_8);
                      if  (X60Qx_638) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_295 = (*w_8).i_0;
                            NI64 j_295 = (*w_8).j_0;
                            NI64 si_295 = (*w_8).si_0;
                            NI64 sj_295 = (*w_8).sj_0;
                            NI64 last_295 = ((NI64)(k_295 + (*w_8).n_0));
                            if  (k_295 < last_295) {
                              while  (NIM_TRUE) {
                                {
                                  outs_87[k_295] = ((NF64)xs_23[i_295]);
                                  i_295 = ((NI64)(i_295 + si_295));
                                  j_295 = ((NI64)(j_295 + sj_295));
                                  k_295 = ((NI64)(k_295 + IL64(1)));}
                                if (!(k_295 < last_295)) break;}}
                            ;
                            XC2QXB4Qlx_191: ;}
                          X60Qx_638 = nextRun_0_bufycwoyy1(w_8);
                          if (!(X60Qx_638)) break;}}
                      ;
                      XC2QXB4Qlx_189: ;}}
                  XC2QXB4Qce_180: ;}
                XC2QXB4Qce_171: ;}
              XC2QXB4Qce_162: ;}}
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
        NI64* xs_24;
        {
          {
            xs_24 = (*(&(*x_8).d_00.i64_0)).first_0;
            returnLabelX60Qh_1335: ;}}
        NI64* ys_23;
        {
          {
            ys_23 = (*(&(*x_8).d_00.i64_0)).first_0;
            returnLabelX60Qh_1338: ;}}
        NI64* os_15;
        {
          {
            os_15 = (*(&(*x_8).d_00.i64_0)).first_0;
            returnLabelX60Qh_1341: ;}}
        NI64 xlen_23;
        {
          {
            xlen_23 = (*(&(*x_8).d_00.i64_0)).count_0;
            returnLabelX60Qh_1344: ;}}
        NI64 ylen_23;
        {
          {
            ylen_23 = (*(&(*x_8).d_00.i64_0)).count_0;
            returnLabelX60Qh_1347: ;}}
        NI64 olen_23;
        {
          {
            olen_23 = (*(&(*x_8).d_00.i64_0)).count_0;
            returnLabelX60Qh_1350: ;}}
        switch ((*o_8).d_00.dtype_0){
          case IL64(9):
          {
            {
              NF32* outs_88;
              {
                {
                  outs_88 = (*(&(*o_8).d_00.f32_0)).first_0;
                  returnLabelX60Qh_1353: ;}}
              NI64 outlen_88;
              {
                {
                  outlen_88 = (*(&(*o_8).d_00.f32_0)).count_0;
                  returnLabelX60Qh_1356: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_6 = checkWalk_0_bufycwoyy1((&(*w_8)), xlen_23, ylen_23, outlen_88);
              if  (X60QcanRaise_6) {
                return X60QcanRaise_6;}
              ;
              if  ((!((*w_8).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_195;}
              ;
              XC2QXB4Qcz_196: ;
              if  ((!((*w_8).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_195;}
              ;
              XC2QXB4Qct_193: ;
              {
                {
                  NI64 k_296 = IL64(0);
                  NB8 X60Qx_639 = nextRun_0_bufycwoyy1(w_8);
                  if  (X60Qx_639) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_296 = (*w_8).i_0;
                        NI64 j_296 = (*w_8).j_0;
                        NI64 si_296 = IL64(1);
                        NI64 sj_296 = IL64(1);
                        NI64 last_296 = ((NI64)(k_296 + (*w_8).n_0));
                        if  (k_296 < last_296) {
                          while  (NIM_TRUE) {
                            {
                              NF32 X60Qx_640 = single_1_sincritmb(((NF64)xs_24[i_296]));
                              outs_88[k_296] = X60Qx_640;
                              i_296 = ((NI64)(i_296 + si_296));
                              j_296 = ((NI64)(j_296 + sj_296));
                              k_296 = ((NI64)(k_296 + IL64(1)));}
                            if (!(k_296 < last_296)) break;}}
                        ;
                        XC2QXB4Qlx_200: ;}
                      X60Qx_639 = nextRun_0_bufycwoyy1(w_8);
                      if (!(X60Qx_639)) break;}}
                  ;
                  XC2QXB4Qlx_198: ;}}
              goto XC2QXB4Qce_194;
              XC2QXB4Qcl_195: ;
              {
                if  ((!((*w_8).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_204;}
                ;
                XC2QXB4Qcz_205: ;
                if  ((!((*w_8).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_204;}
                ;
                XC2QXB4Qct_202: ;
                {
                  {
                    NI64 k_297 = IL64(0);
                    NB8 X60Qx_641 = nextRun_0_bufycwoyy1(w_8);
                    if  (X60Qx_641) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_297 = (*w_8).i_0;
                          NI64 j_297 = (*w_8).j_0;
                          NI64 si_297 = IL64(1);
                          NI64 sj_297 = IL64(0);
                          NI64 last_297 = ((NI64)(k_297 + (*w_8).n_0));
                          if  (k_297 < last_297) {
                            while  (NIM_TRUE) {
                              {
                                NF32 X60Qx_642 = single_1_sincritmb(((NF64)xs_24[i_297]));
                                outs_88[k_297] = X60Qx_642;
                                i_297 = ((NI64)(i_297 + si_297));
                                j_297 = ((NI64)(j_297 + sj_297));
                                k_297 = ((NI64)(k_297 + IL64(1)));}
                              if (!(k_297 < last_297)) break;}}
                          ;
                          XC2QXB4Qlx_209: ;}
                        X60Qx_641 = nextRun_0_bufycwoyy1(w_8);
                        if (!(X60Qx_641)) break;}}
                    ;
                    XC2QXB4Qlx_207: ;}}
                goto XC2QXB4Qce_203;
                XC2QXB4Qcl_204: ;
                {
                  if  ((!((*w_8).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_213;}
                  ;
                  XC2QXB4Qcz_214: ;
                  if  ((!((*w_8).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_213;}
                  ;
                  XC2QXB4Qct_211: ;
                  {
                    {
                      NI64 k_298 = IL64(0);
                      NB8 X60Qx_643 = nextRun_0_bufycwoyy1(w_8);
                      if  (X60Qx_643) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_298 = (*w_8).i_0;
                            NI64 j_298 = (*w_8).j_0;
                            NI64 si_298 = IL64(0);
                            NI64 sj_298 = IL64(1);
                            NI64 last_298 = ((NI64)(k_298 + (*w_8).n_0));
                            if  (k_298 < last_298) {
                              while  (NIM_TRUE) {
                                {
                                  NF32 X60Qx_644 = single_1_sincritmb(((NF64)xs_24[i_298]));
                                  outs_88[k_298] = X60Qx_644;
                                  i_298 = ((NI64)(i_298 + si_298));
                                  j_298 = ((NI64)(j_298 + sj_298));
                                  k_298 = ((NI64)(k_298 + IL64(1)));}
                                if (!(k_298 < last_298)) break;}}
                            ;
                            XC2QXB4Qlx_218: ;}
                          X60Qx_643 = nextRun_0_bufycwoyy1(w_8);
                          if (!(X60Qx_643)) break;}}
                      ;
                      XC2QXB4Qlx_216: ;}}
                  goto XC2QXB4Qce_212;
                  XC2QXB4Qcl_213: ;
                  {
                    {
                      NI64 k_299 = IL64(0);
                      NB8 X60Qx_645 = nextRun_0_bufycwoyy1(w_8);
                      if  (X60Qx_645) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_299 = (*w_8).i_0;
                            NI64 j_299 = (*w_8).j_0;
                            NI64 si_299 = (*w_8).si_0;
                            NI64 sj_299 = (*w_8).sj_0;
                            NI64 last_299 = ((NI64)(k_299 + (*w_8).n_0));
                            if  (k_299 < last_299) {
                              while  (NIM_TRUE) {
                                {
                                  NF32 X60Qx_646 = single_1_sincritmb(((NF64)xs_24[i_299]));
                                  outs_88[k_299] = X60Qx_646;
                                  i_299 = ((NI64)(i_299 + si_299));
                                  j_299 = ((NI64)(j_299 + sj_299));
                                  k_299 = ((NI64)(k_299 + IL64(1)));}
                                if (!(k_299 < last_299)) break;}}
                            ;
                            XC2QXB4Qlx_223: ;}
                          X60Qx_645 = nextRun_0_bufycwoyy1(w_8);
                          if (!(X60Qx_645)) break;}}
                      ;
                      XC2QXB4Qlx_221: ;}}
                  XC2QXB4Qce_212: ;}
                XC2QXB4Qce_203: ;}
              XC2QXB4Qce_194: ;}}
          break;
          case IL64(10):
          {
            {
              NF64* outs_89;
              {
                {
                  outs_89 = (*(&(*o_8).d_00.f64_0)).first_0;
                  returnLabelX60Qh_1359: ;}}
              NI64 outlen_89;
              {
                {
                  outlen_89 = (*(&(*o_8).d_00.f64_0)).count_0;
                  returnLabelX60Qh_1362: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_7 = checkWalk_0_bufycwoyy1((&(*w_8)), xlen_23, ylen_23, outlen_89);
              if  (X60QcanRaise_7) {
                return X60QcanRaise_7;}
              ;
              if  ((!((*w_8).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_227;}
              ;
              XC2QXB4Qcz_228: ;
              if  ((!((*w_8).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_227;}
              ;
              XC2QXB4Qct_225: ;
              {
                {
                  NI64 k_300 = IL64(0);
                  NB8 X60Qx_647 = nextRun_0_bufycwoyy1(w_8);
                  if  (X60Qx_647) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_300 = (*w_8).i_0;
                        NI64 j_300 = (*w_8).j_0;
                        NI64 si_300 = IL64(1);
                        NI64 sj_300 = IL64(1);
                        NI64 last_300 = ((NI64)(k_300 + (*w_8).n_0));
                        if  (k_300 < last_300) {
                          while  (NIM_TRUE) {
                            {
                              outs_89[k_300] = ((NF64)xs_24[i_300]);
                              i_300 = ((NI64)(i_300 + si_300));
                              j_300 = ((NI64)(j_300 + sj_300));
                              k_300 = ((NI64)(k_300 + IL64(1)));}
                            if (!(k_300 < last_300)) break;}}
                        ;
                        XC2QXB4Qlx_232: ;}
                      X60Qx_647 = nextRun_0_bufycwoyy1(w_8);
                      if (!(X60Qx_647)) break;}}
                  ;
                  XC2QXB4Qlx_230: ;}}
              goto XC2QXB4Qce_226;
              XC2QXB4Qcl_227: ;
              {
                if  ((!((*w_8).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_236;}
                ;
                XC2QXB4Qcz_237: ;
                if  ((!((*w_8).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_236;}
                ;
                XC2QXB4Qct_234: ;
                {
                  {
                    NI64 k_301 = IL64(0);
                    NB8 X60Qx_648 = nextRun_0_bufycwoyy1(w_8);
                    if  (X60Qx_648) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_301 = (*w_8).i_0;
                          NI64 j_301 = (*w_8).j_0;
                          NI64 si_301 = IL64(1);
                          NI64 sj_301 = IL64(0);
                          NI64 last_301 = ((NI64)(k_301 + (*w_8).n_0));
                          if  (k_301 < last_301) {
                            while  (NIM_TRUE) {
                              {
                                outs_89[k_301] = ((NF64)xs_24[i_301]);
                                i_301 = ((NI64)(i_301 + si_301));
                                j_301 = ((NI64)(j_301 + sj_301));
                                k_301 = ((NI64)(k_301 + IL64(1)));}
                              if (!(k_301 < last_301)) break;}}
                          ;
                          XC2QXB4Qlx_241: ;}
                        X60Qx_648 = nextRun_0_bufycwoyy1(w_8);
                        if (!(X60Qx_648)) break;}}
                    ;
                    XC2QXB4Qlx_239: ;}}
                goto XC2QXB4Qce_235;
                XC2QXB4Qcl_236: ;
                {
                  if  ((!((*w_8).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_245;}
                  ;
                  XC2QXB4Qcz_246: ;
                  if  ((!((*w_8).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_245;}
                  ;
                  XC2QXB4Qct_243: ;
                  {
                    {
                      NI64 k_302 = IL64(0);
                      NB8 X60Qx_649 = nextRun_0_bufycwoyy1(w_8);
                      if  (X60Qx_649) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_302 = (*w_8).i_0;
                            NI64 j_302 = (*w_8).j_0;
                            NI64 si_302 = IL64(0);
                            NI64 sj_302 = IL64(1);
                            NI64 last_302 = ((NI64)(k_302 + (*w_8).n_0));
                            if  (k_302 < last_302) {
                              while  (NIM_TRUE) {
                                {
                                  outs_89[k_302] = ((NF64)xs_24[i_302]);
                                  i_302 = ((NI64)(i_302 + si_302));
                                  j_302 = ((NI64)(j_302 + sj_302));
                                  k_302 = ((NI64)(k_302 + IL64(1)));}
                                if (!(k_302 < last_302)) break;}}
                            ;
                            XC2QXB4Qlx_250: ;}
                          X60Qx_649 = nextRun_0_bufycwoyy1(w_8);
                          if (!(X60Qx_649)) break;}}
                      ;
                      XC2QXB4Qlx_248: ;}}
                  goto XC2QXB4Qce_244;
                  XC2QXB4Qcl_245: ;
                  {
                    {
                      NI64 k_303 = IL64(0);
                      NB8 X60Qx_650 = nextRun_0_bufycwoyy1(w_8);
                      if  (X60Qx_650) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_303 = (*w_8).i_0;
                            NI64 j_303 = (*w_8).j_0;
                            NI64 si_303 = (*w_8).si_0;
                            NI64 sj_303 = (*w_8).sj_0;
                            NI64 last_303 = ((NI64)(k_303 + (*w_8).n_0));
                            if  (k_303 < last_303) {
                              while  (NIM_TRUE) {
                                {
                                  outs_89[k_303] = ((NF64)xs_24[i_303]);
                                  i_303 = ((NI64)(i_303 + si_303));
                                  j_303 = ((NI64)(j_303 + sj_303));
                                  k_303 = ((NI64)(k_303 + IL64(1)));}
                                if (!(k_303 < last_303)) break;}}
                            ;
                            XC2QXB4Qlx_255: ;}
                          X60Qx_650 = nextRun_0_bufycwoyy1(w_8);
                          if (!(X60Qx_650)) break;}}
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
ErrorCode_0_sysvq0asl unsignedToBool_0_casgqvlte(Walk_0_bufycwoyy1* w_9, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* x_9, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* o_9){
  NB8* answers_2;
  {
    {
      answers_2 = (*(&(*o_9).d_00.b_0)).first_0;
      returnLabelX60Qh_1365: ;}}
  switch ((*x_9).d_00.dtype_0){
    case IL64(5):
    {
      {
        NU8* xs_25;
        {
          {
            xs_25 = (*(&(*x_9).d_00.u8_0)).first_0;
            returnLabelX60Qh_1368: ;}}
        NU8* ys_24;
        {
          {
            ys_24 = (*(&(*x_9).d_00.u8_0)).first_0;
            returnLabelX60Qh_1371: ;}}
        NU8* os_16;
        {
          {
            os_16 = (*(&(*x_9).d_00.u8_0)).first_0;
            returnLabelX60Qh_1374: ;}}
        NI64 xlen_24;
        {
          {
            xlen_24 = (*(&(*x_9).d_00.u8_0)).count_0;
            returnLabelX60Qh_1377: ;}}
        NI64 ylen_24;
        {
          {
            ylen_24 = (*(&(*x_9).d_00.u8_0)).count_0;
            returnLabelX60Qh_1380: ;}}
        NI64 olen_24;
        {
          {
            olen_24 = (*(&(*x_9).d_00.u8_0)).count_0;
            returnLabelX60Qh_1383: ;}}
        NI64 X60Qx_651;
        {
          {
            X60Qx_651 = (*(&(*o_9).d_00.b_0)).count_0;
            returnLabelX60Qh_1386: ;}}
        ErrorCode_0_sysvq0asl X60QcanRaise_0 = checkWalk_0_bufycwoyy1((&(*w_9)), xlen_24, ylen_24, X60Qx_651);
        if  (X60QcanRaise_0) {
          return X60QcanRaise_0;}
        ;
        if  ((!((*w_9).si_0 == IL64(1)))) {
          goto XC2QXB4Qcl_3;}
        ;
        XC2QXB4Qcz_4: ;
        if  ((!((*w_9).sj_0 == IL64(1)))) {
          goto XC2QXB4Qcl_3;}
        ;
        XC2QXB4Qct_1: ;
        {
          {
            NI64 k_304 = IL64(0);
            NB8 X60Qx_652 = nextRun_0_bufycwoyy1(w_9);
            if  (X60Qx_652) {
              while  (NIM_TRUE) {
                {
                  NI64 i_304 = (*w_9).i_0;
                  NI64 j_304 = (*w_9).j_0;
                  NI64 si_304 = IL64(1);
                  NI64 sj_304 = IL64(1);
                  NI64 last_304 = ((NI64)(k_304 + (*w_9).n_0));
                  if  (k_304 < last_304) {
                    while  (NIM_TRUE) {
                      {
                        answers_2[k_304] = (!(xs_25[i_304] == ((NU8)0ull)));
                        i_304 = ((NI64)(i_304 + si_304));
                        j_304 = ((NI64)(j_304 + sj_304));
                        k_304 = ((NI64)(k_304 + IL64(1)));}
                      if (!(k_304 < last_304)) break;}}
                  ;
                  XC2QXB4Qlx_8: ;}
                X60Qx_652 = nextRun_0_bufycwoyy1(w_9);
                if (!(X60Qx_652)) break;}}
            ;
            XC2QXB4Qlx_6: ;}}
        goto XC2QXB4Qce_2;
        XC2QXB4Qcl_3: ;
        {
          if  ((!((*w_9).si_0 == IL64(1)))) {
            goto XC2QXB4Qcl_12;}
          ;
          XC2QXB4Qcz_13: ;
          if  ((!((*w_9).sj_0 == IL64(0)))) {
            goto XC2QXB4Qcl_12;}
          ;
          XC2QXB4Qct_10: ;
          {
            {
              NI64 k_305 = IL64(0);
              NB8 X60Qx_653 = nextRun_0_bufycwoyy1(w_9);
              if  (X60Qx_653) {
                while  (NIM_TRUE) {
                  {
                    NI64 i_305 = (*w_9).i_0;
                    NI64 j_305 = (*w_9).j_0;
                    NI64 si_305 = IL64(1);
                    NI64 sj_305 = IL64(0);
                    NI64 last_305 = ((NI64)(k_305 + (*w_9).n_0));
                    if  (k_305 < last_305) {
                      while  (NIM_TRUE) {
                        {
                          answers_2[k_305] = (!(xs_25[i_305] == ((NU8)0ull)));
                          i_305 = ((NI64)(i_305 + si_305));
                          j_305 = ((NI64)(j_305 + sj_305));
                          k_305 = ((NI64)(k_305 + IL64(1)));}
                        if (!(k_305 < last_305)) break;}}
                    ;
                    XC2QXB4Qlx_17: ;}
                  X60Qx_653 = nextRun_0_bufycwoyy1(w_9);
                  if (!(X60Qx_653)) break;}}
              ;
              XC2QXB4Qlx_15: ;}}
          goto XC2QXB4Qce_11;
          XC2QXB4Qcl_12: ;
          {
            if  ((!((*w_9).si_0 == IL64(0)))) {
              goto XC2QXB4Qcl_21;}
            ;
            XC2QXB4Qcz_22: ;
            if  ((!((*w_9).sj_0 == IL64(1)))) {
              goto XC2QXB4Qcl_21;}
            ;
            XC2QXB4Qct_19: ;
            {
              {
                NI64 k_306 = IL64(0);
                NB8 X60Qx_654 = nextRun_0_bufycwoyy1(w_9);
                if  (X60Qx_654) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_306 = (*w_9).i_0;
                      NI64 j_306 = (*w_9).j_0;
                      NI64 si_306 = IL64(0);
                      NI64 sj_306 = IL64(1);
                      NI64 last_306 = ((NI64)(k_306 + (*w_9).n_0));
                      if  (k_306 < last_306) {
                        while  (NIM_TRUE) {
                          {
                            answers_2[k_306] = (!(xs_25[i_306] == ((NU8)0ull)));
                            i_306 = ((NI64)(i_306 + si_306));
                            j_306 = ((NI64)(j_306 + sj_306));
                            k_306 = ((NI64)(k_306 + IL64(1)));}
                          if (!(k_306 < last_306)) break;}}
                      ;
                      XC2QXB4Qlx_26: ;}
                    X60Qx_654 = nextRun_0_bufycwoyy1(w_9);
                    if (!(X60Qx_654)) break;}}
                ;
                XC2QXB4Qlx_24: ;}}
            goto XC2QXB4Qce_20;
            XC2QXB4Qcl_21: ;
            {
              {
                NI64 k_307 = IL64(0);
                NB8 X60Qx_655 = nextRun_0_bufycwoyy1(w_9);
                if  (X60Qx_655) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_307 = (*w_9).i_0;
                      NI64 j_307 = (*w_9).j_0;
                      NI64 si_307 = (*w_9).si_0;
                      NI64 sj_307 = (*w_9).sj_0;
                      NI64 last_307 = ((NI64)(k_307 + (*w_9).n_0));
                      if  (k_307 < last_307) {
                        while  (NIM_TRUE) {
                          {
                            answers_2[k_307] = (!(xs_25[i_307] == ((NU8)0ull)));
                            i_307 = ((NI64)(i_307 + si_307));
                            j_307 = ((NI64)(j_307 + sj_307));
                            k_307 = ((NI64)(k_307 + IL64(1)));}
                          if (!(k_307 < last_307)) break;}}
                      ;
                      XC2QXB4Qlx_31: ;}
                    X60Qx_655 = nextRun_0_bufycwoyy1(w_9);
                    if (!(X60Qx_655)) break;}}
                ;
                XC2QXB4Qlx_29: ;}}
            XC2QXB4Qce_20: ;}
          XC2QXB4Qce_11: ;}
        XC2QXB4Qce_2: ;}}
    break;
    case IL64(6):
    {
      {
        NU16* xs_26;
        {
          {
            xs_26 = (*(&(*x_9).d_00.u16_0)).first_0;
            returnLabelX60Qh_1389: ;}}
        NU16* ys_25;
        {
          {
            ys_25 = (*(&(*x_9).d_00.u16_0)).first_0;
            returnLabelX60Qh_1392: ;}}
        NU16* os_17;
        {
          {
            os_17 = (*(&(*x_9).d_00.u16_0)).first_0;
            returnLabelX60Qh_1395: ;}}
        NI64 xlen_25;
        {
          {
            xlen_25 = (*(&(*x_9).d_00.u16_0)).count_0;
            returnLabelX60Qh_1398: ;}}
        NI64 ylen_25;
        {
          {
            ylen_25 = (*(&(*x_9).d_00.u16_0)).count_0;
            returnLabelX60Qh_1401: ;}}
        NI64 olen_25;
        {
          {
            olen_25 = (*(&(*x_9).d_00.u16_0)).count_0;
            returnLabelX60Qh_1404: ;}}
        NI64 X60Qx_656;
        {
          {
            X60Qx_656 = (*(&(*o_9).d_00.b_0)).count_0;
            returnLabelX60Qh_1407: ;}}
        ErrorCode_0_sysvq0asl X60QcanRaise_1 = checkWalk_0_bufycwoyy1((&(*w_9)), xlen_25, ylen_25, X60Qx_656);
        if  (X60QcanRaise_1) {
          return X60QcanRaise_1;}
        ;
        if  ((!((*w_9).si_0 == IL64(1)))) {
          goto XC2QXB4Qcl_35;}
        ;
        XC2QXB4Qcz_36: ;
        if  ((!((*w_9).sj_0 == IL64(1)))) {
          goto XC2QXB4Qcl_35;}
        ;
        XC2QXB4Qct_33: ;
        {
          {
            NI64 k_308 = IL64(0);
            NB8 X60Qx_657 = nextRun_0_bufycwoyy1(w_9);
            if  (X60Qx_657) {
              while  (NIM_TRUE) {
                {
                  NI64 i_308 = (*w_9).i_0;
                  NI64 j_308 = (*w_9).j_0;
                  NI64 si_308 = IL64(1);
                  NI64 sj_308 = IL64(1);
                  NI64 last_308 = ((NI64)(k_308 + (*w_9).n_0));
                  if  (k_308 < last_308) {
                    while  (NIM_TRUE) {
                      {
                        answers_2[k_308] = (!(xs_26[i_308] == ((NU16)0ull)));
                        i_308 = ((NI64)(i_308 + si_308));
                        j_308 = ((NI64)(j_308 + sj_308));
                        k_308 = ((NI64)(k_308 + IL64(1)));}
                      if (!(k_308 < last_308)) break;}}
                  ;
                  XC2QXB4Qlx_40: ;}
                X60Qx_657 = nextRun_0_bufycwoyy1(w_9);
                if (!(X60Qx_657)) break;}}
            ;
            XC2QXB4Qlx_38: ;}}
        goto XC2QXB4Qce_34;
        XC2QXB4Qcl_35: ;
        {
          if  ((!((*w_9).si_0 == IL64(1)))) {
            goto XC2QXB4Qcl_44;}
          ;
          XC2QXB4Qcz_45: ;
          if  ((!((*w_9).sj_0 == IL64(0)))) {
            goto XC2QXB4Qcl_44;}
          ;
          XC2QXB4Qct_42: ;
          {
            {
              NI64 k_309 = IL64(0);
              NB8 X60Qx_658 = nextRun_0_bufycwoyy1(w_9);
              if  (X60Qx_658) {
                while  (NIM_TRUE) {
                  {
                    NI64 i_309 = (*w_9).i_0;
                    NI64 j_309 = (*w_9).j_0;
                    NI64 si_309 = IL64(1);
                    NI64 sj_309 = IL64(0);
                    NI64 last_309 = ((NI64)(k_309 + (*w_9).n_0));
                    if  (k_309 < last_309) {
                      while  (NIM_TRUE) {
                        {
                          answers_2[k_309] = (!(xs_26[i_309] == ((NU16)0ull)));
                          i_309 = ((NI64)(i_309 + si_309));
                          j_309 = ((NI64)(j_309 + sj_309));
                          k_309 = ((NI64)(k_309 + IL64(1)));}
                        if (!(k_309 < last_309)) break;}}
                    ;
                    XC2QXB4Qlx_49: ;}
                  X60Qx_658 = nextRun_0_bufycwoyy1(w_9);
                  if (!(X60Qx_658)) break;}}
              ;
              XC2QXB4Qlx_47: ;}}
          goto XC2QXB4Qce_43;
          XC2QXB4Qcl_44: ;
          {
            if  ((!((*w_9).si_0 == IL64(0)))) {
              goto XC2QXB4Qcl_53;}
            ;
            XC2QXB4Qcz_54: ;
            if  ((!((*w_9).sj_0 == IL64(1)))) {
              goto XC2QXB4Qcl_53;}
            ;
            XC2QXB4Qct_51: ;
            {
              {
                NI64 k_310 = IL64(0);
                NB8 X60Qx_659 = nextRun_0_bufycwoyy1(w_9);
                if  (X60Qx_659) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_310 = (*w_9).i_0;
                      NI64 j_310 = (*w_9).j_0;
                      NI64 si_310 = IL64(0);
                      NI64 sj_310 = IL64(1);
                      NI64 last_310 = ((NI64)(k_310 + (*w_9).n_0));
                      if  (k_310 < last_310) {
                        while  (NIM_TRUE) {
                          {
                            answers_2[k_310] = (!(xs_26[i_310] == ((NU16)0ull)));
                            i_310 = ((NI64)(i_310 + si_310));
                            j_310 = ((NI64)(j_310 + sj_310));
                            k_310 = ((NI64)(k_310 + IL64(1)));}
                          if (!(k_310 < last_310)) break;}}
                      ;
                      XC2QXB4Qlx_58: ;}
                    X60Qx_659 = nextRun_0_bufycwoyy1(w_9);
                    if (!(X60Qx_659)) break;}}
                ;
                XC2QXB4Qlx_56: ;}}
            goto XC2QXB4Qce_52;
            XC2QXB4Qcl_53: ;
            {
              {
                NI64 k_311 = IL64(0);
                NB8 X60Qx_660 = nextRun_0_bufycwoyy1(w_9);
                if  (X60Qx_660) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_311 = (*w_9).i_0;
                      NI64 j_311 = (*w_9).j_0;
                      NI64 si_311 = (*w_9).si_0;
                      NI64 sj_311 = (*w_9).sj_0;
                      NI64 last_311 = ((NI64)(k_311 + (*w_9).n_0));
                      if  (k_311 < last_311) {
                        while  (NIM_TRUE) {
                          {
                            answers_2[k_311] = (!(xs_26[i_311] == ((NU16)0ull)));
                            i_311 = ((NI64)(i_311 + si_311));
                            j_311 = ((NI64)(j_311 + sj_311));
                            k_311 = ((NI64)(k_311 + IL64(1)));}
                          if (!(k_311 < last_311)) break;}}
                      ;
                      XC2QXB4Qlx_63: ;}
                    X60Qx_660 = nextRun_0_bufycwoyy1(w_9);
                    if (!(X60Qx_660)) break;}}
                ;
                XC2QXB4Qlx_61: ;}}
            XC2QXB4Qce_52: ;}
          XC2QXB4Qce_43: ;}
        XC2QXB4Qce_34: ;}}
    break;
    case IL64(7):
    {
      {
        NU32* xs_27;
        {
          {
            xs_27 = (*(&(*x_9).d_00.u32_0)).first_0;
            returnLabelX60Qh_1410: ;}}
        NU32* ys_26;
        {
          {
            ys_26 = (*(&(*x_9).d_00.u32_0)).first_0;
            returnLabelX60Qh_1413: ;}}
        NU32* os_18;
        {
          {
            os_18 = (*(&(*x_9).d_00.u32_0)).first_0;
            returnLabelX60Qh_1416: ;}}
        NI64 xlen_26;
        {
          {
            xlen_26 = (*(&(*x_9).d_00.u32_0)).count_0;
            returnLabelX60Qh_1419: ;}}
        NI64 ylen_26;
        {
          {
            ylen_26 = (*(&(*x_9).d_00.u32_0)).count_0;
            returnLabelX60Qh_1422: ;}}
        NI64 olen_26;
        {
          {
            olen_26 = (*(&(*x_9).d_00.u32_0)).count_0;
            returnLabelX60Qh_1425: ;}}
        NI64 X60Qx_661;
        {
          {
            X60Qx_661 = (*(&(*o_9).d_00.b_0)).count_0;
            returnLabelX60Qh_1428: ;}}
        ErrorCode_0_sysvq0asl X60QcanRaise_2 = checkWalk_0_bufycwoyy1((&(*w_9)), xlen_26, ylen_26, X60Qx_661);
        if  (X60QcanRaise_2) {
          return X60QcanRaise_2;}
        ;
        if  ((!((*w_9).si_0 == IL64(1)))) {
          goto XC2QXB4Qcl_67;}
        ;
        XC2QXB4Qcz_68: ;
        if  ((!((*w_9).sj_0 == IL64(1)))) {
          goto XC2QXB4Qcl_67;}
        ;
        XC2QXB4Qct_65: ;
        {
          {
            NI64 k_312 = IL64(0);
            NB8 X60Qx_662 = nextRun_0_bufycwoyy1(w_9);
            if  (X60Qx_662) {
              while  (NIM_TRUE) {
                {
                  NI64 i_312 = (*w_9).i_0;
                  NI64 j_312 = (*w_9).j_0;
                  NI64 si_312 = IL64(1);
                  NI64 sj_312 = IL64(1);
                  NI64 last_312 = ((NI64)(k_312 + (*w_9).n_0));
                  if  (k_312 < last_312) {
                    while  (NIM_TRUE) {
                      {
                        answers_2[k_312] = (!(xs_27[i_312] == ((NU32)0ull)));
                        i_312 = ((NI64)(i_312 + si_312));
                        j_312 = ((NI64)(j_312 + sj_312));
                        k_312 = ((NI64)(k_312 + IL64(1)));}
                      if (!(k_312 < last_312)) break;}}
                  ;
                  XC2QXB4Qlx_72: ;}
                X60Qx_662 = nextRun_0_bufycwoyy1(w_9);
                if (!(X60Qx_662)) break;}}
            ;
            XC2QXB4Qlx_70: ;}}
        goto XC2QXB4Qce_66;
        XC2QXB4Qcl_67: ;
        {
          if  ((!((*w_9).si_0 == IL64(1)))) {
            goto XC2QXB4Qcl_76;}
          ;
          XC2QXB4Qcz_77: ;
          if  ((!((*w_9).sj_0 == IL64(0)))) {
            goto XC2QXB4Qcl_76;}
          ;
          XC2QXB4Qct_74: ;
          {
            {
              NI64 k_313 = IL64(0);
              NB8 X60Qx_663 = nextRun_0_bufycwoyy1(w_9);
              if  (X60Qx_663) {
                while  (NIM_TRUE) {
                  {
                    NI64 i_313 = (*w_9).i_0;
                    NI64 j_313 = (*w_9).j_0;
                    NI64 si_313 = IL64(1);
                    NI64 sj_313 = IL64(0);
                    NI64 last_313 = ((NI64)(k_313 + (*w_9).n_0));
                    if  (k_313 < last_313) {
                      while  (NIM_TRUE) {
                        {
                          answers_2[k_313] = (!(xs_27[i_313] == ((NU32)0ull)));
                          i_313 = ((NI64)(i_313 + si_313));
                          j_313 = ((NI64)(j_313 + sj_313));
                          k_313 = ((NI64)(k_313 + IL64(1)));}
                        if (!(k_313 < last_313)) break;}}
                    ;
                    XC2QXB4Qlx_81: ;}
                  X60Qx_663 = nextRun_0_bufycwoyy1(w_9);
                  if (!(X60Qx_663)) break;}}
              ;
              XC2QXB4Qlx_79: ;}}
          goto XC2QXB4Qce_75;
          XC2QXB4Qcl_76: ;
          {
            if  ((!((*w_9).si_0 == IL64(0)))) {
              goto XC2QXB4Qcl_85;}
            ;
            XC2QXB4Qcz_86: ;
            if  ((!((*w_9).sj_0 == IL64(1)))) {
              goto XC2QXB4Qcl_85;}
            ;
            XC2QXB4Qct_83: ;
            {
              {
                NI64 k_314 = IL64(0);
                NB8 X60Qx_664 = nextRun_0_bufycwoyy1(w_9);
                if  (X60Qx_664) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_314 = (*w_9).i_0;
                      NI64 j_314 = (*w_9).j_0;
                      NI64 si_314 = IL64(0);
                      NI64 sj_314 = IL64(1);
                      NI64 last_314 = ((NI64)(k_314 + (*w_9).n_0));
                      if  (k_314 < last_314) {
                        while  (NIM_TRUE) {
                          {
                            answers_2[k_314] = (!(xs_27[i_314] == ((NU32)0ull)));
                            i_314 = ((NI64)(i_314 + si_314));
                            j_314 = ((NI64)(j_314 + sj_314));
                            k_314 = ((NI64)(k_314 + IL64(1)));}
                          if (!(k_314 < last_314)) break;}}
                      ;
                      XC2QXB4Qlx_90: ;}
                    X60Qx_664 = nextRun_0_bufycwoyy1(w_9);
                    if (!(X60Qx_664)) break;}}
                ;
                XC2QXB4Qlx_88: ;}}
            goto XC2QXB4Qce_84;
            XC2QXB4Qcl_85: ;
            {
              {
                NI64 k_315 = IL64(0);
                NB8 X60Qx_665 = nextRun_0_bufycwoyy1(w_9);
                if  (X60Qx_665) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_315 = (*w_9).i_0;
                      NI64 j_315 = (*w_9).j_0;
                      NI64 si_315 = (*w_9).si_0;
                      NI64 sj_315 = (*w_9).sj_0;
                      NI64 last_315 = ((NI64)(k_315 + (*w_9).n_0));
                      if  (k_315 < last_315) {
                        while  (NIM_TRUE) {
                          {
                            answers_2[k_315] = (!(xs_27[i_315] == ((NU32)0ull)));
                            i_315 = ((NI64)(i_315 + si_315));
                            j_315 = ((NI64)(j_315 + sj_315));
                            k_315 = ((NI64)(k_315 + IL64(1)));}
                          if (!(k_315 < last_315)) break;}}
                      ;
                      XC2QXB4Qlx_95: ;}
                    X60Qx_665 = nextRun_0_bufycwoyy1(w_9);
                    if (!(X60Qx_665)) break;}}
                ;
                XC2QXB4Qlx_93: ;}}
            XC2QXB4Qce_84: ;}
          XC2QXB4Qce_75: ;}
        XC2QXB4Qce_66: ;}}
    break;
    case IL64(8):
    {
      {
        NU64* xs_28;
        {
          {
            xs_28 = (*(&(*x_9).d_00.u64_0)).first_0;
            returnLabelX60Qh_1431: ;}}
        NU64* ys_27;
        {
          {
            ys_27 = (*(&(*x_9).d_00.u64_0)).first_0;
            returnLabelX60Qh_1434: ;}}
        NU64* os_19;
        {
          {
            os_19 = (*(&(*x_9).d_00.u64_0)).first_0;
            returnLabelX60Qh_1437: ;}}
        NI64 xlen_27;
        {
          {
            xlen_27 = (*(&(*x_9).d_00.u64_0)).count_0;
            returnLabelX60Qh_1440: ;}}
        NI64 ylen_27;
        {
          {
            ylen_27 = (*(&(*x_9).d_00.u64_0)).count_0;
            returnLabelX60Qh_1443: ;}}
        NI64 olen_27;
        {
          {
            olen_27 = (*(&(*x_9).d_00.u64_0)).count_0;
            returnLabelX60Qh_1446: ;}}
        NI64 X60Qx_666;
        {
          {
            X60Qx_666 = (*(&(*o_9).d_00.b_0)).count_0;
            returnLabelX60Qh_1449: ;}}
        ErrorCode_0_sysvq0asl X60QcanRaise_3 = checkWalk_0_bufycwoyy1((&(*w_9)), xlen_27, ylen_27, X60Qx_666);
        if  (X60QcanRaise_3) {
          return X60QcanRaise_3;}
        ;
        if  ((!((*w_9).si_0 == IL64(1)))) {
          goto XC2QXB4Qcl_99;}
        ;
        XC2QXB4Qcz_100: ;
        if  ((!((*w_9).sj_0 == IL64(1)))) {
          goto XC2QXB4Qcl_99;}
        ;
        XC2QXB4Qct_97: ;
        {
          {
            NI64 k_316 = IL64(0);
            NB8 X60Qx_667 = nextRun_0_bufycwoyy1(w_9);
            if  (X60Qx_667) {
              while  (NIM_TRUE) {
                {
                  NI64 i_316 = (*w_9).i_0;
                  NI64 j_316 = (*w_9).j_0;
                  NI64 si_316 = IL64(1);
                  NI64 sj_316 = IL64(1);
                  NI64 last_316 = ((NI64)(k_316 + (*w_9).n_0));
                  if  (k_316 < last_316) {
                    while  (NIM_TRUE) {
                      {
                        answers_2[k_316] = (!(xs_28[i_316] == ((NU64)0ull)));
                        i_316 = ((NI64)(i_316 + si_316));
                        j_316 = ((NI64)(j_316 + sj_316));
                        k_316 = ((NI64)(k_316 + IL64(1)));}
                      if (!(k_316 < last_316)) break;}}
                  ;
                  XC2QXB4Qlx_104: ;}
                X60Qx_667 = nextRun_0_bufycwoyy1(w_9);
                if (!(X60Qx_667)) break;}}
            ;
            XC2QXB4Qlx_102: ;}}
        goto XC2QXB4Qce_98;
        XC2QXB4Qcl_99: ;
        {
          if  ((!((*w_9).si_0 == IL64(1)))) {
            goto XC2QXB4Qcl_108;}
          ;
          XC2QXB4Qcz_109: ;
          if  ((!((*w_9).sj_0 == IL64(0)))) {
            goto XC2QXB4Qcl_108;}
          ;
          XC2QXB4Qct_106: ;
          {
            {
              NI64 k_317 = IL64(0);
              NB8 X60Qx_668 = nextRun_0_bufycwoyy1(w_9);
              if  (X60Qx_668) {
                while  (NIM_TRUE) {
                  {
                    NI64 i_317 = (*w_9).i_0;
                    NI64 j_317 = (*w_9).j_0;
                    NI64 si_317 = IL64(1);
                    NI64 sj_317 = IL64(0);
                    NI64 last_317 = ((NI64)(k_317 + (*w_9).n_0));
                    if  (k_317 < last_317) {
                      while  (NIM_TRUE) {
                        {
                          answers_2[k_317] = (!(xs_28[i_317] == ((NU64)0ull)));
                          i_317 = ((NI64)(i_317 + si_317));
                          j_317 = ((NI64)(j_317 + sj_317));
                          k_317 = ((NI64)(k_317 + IL64(1)));}
                        if (!(k_317 < last_317)) break;}}
                    ;
                    XC2QXB4Qlx_113: ;}
                  X60Qx_668 = nextRun_0_bufycwoyy1(w_9);
                  if (!(X60Qx_668)) break;}}
              ;
              XC2QXB4Qlx_111: ;}}
          goto XC2QXB4Qce_107;
          XC2QXB4Qcl_108: ;
          {
            if  ((!((*w_9).si_0 == IL64(0)))) {
              goto XC2QXB4Qcl_117;}
            ;
            XC2QXB4Qcz_118: ;
            if  ((!((*w_9).sj_0 == IL64(1)))) {
              goto XC2QXB4Qcl_117;}
            ;
            XC2QXB4Qct_115: ;
            {
              {
                NI64 k_318 = IL64(0);
                NB8 X60Qx_669 = nextRun_0_bufycwoyy1(w_9);
                if  (X60Qx_669) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_318 = (*w_9).i_0;
                      NI64 j_318 = (*w_9).j_0;
                      NI64 si_318 = IL64(0);
                      NI64 sj_318 = IL64(1);
                      NI64 last_318 = ((NI64)(k_318 + (*w_9).n_0));
                      if  (k_318 < last_318) {
                        while  (NIM_TRUE) {
                          {
                            answers_2[k_318] = (!(xs_28[i_318] == ((NU64)0ull)));
                            i_318 = ((NI64)(i_318 + si_318));
                            j_318 = ((NI64)(j_318 + sj_318));
                            k_318 = ((NI64)(k_318 + IL64(1)));}
                          if (!(k_318 < last_318)) break;}}
                      ;
                      XC2QXB4Qlx_122: ;}
                    X60Qx_669 = nextRun_0_bufycwoyy1(w_9);
                    if (!(X60Qx_669)) break;}}
                ;
                XC2QXB4Qlx_120: ;}}
            goto XC2QXB4Qce_116;
            XC2QXB4Qcl_117: ;
            {
              {
                NI64 k_319 = IL64(0);
                NB8 X60Qx_670 = nextRun_0_bufycwoyy1(w_9);
                if  (X60Qx_670) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_319 = (*w_9).i_0;
                      NI64 j_319 = (*w_9).j_0;
                      NI64 si_319 = (*w_9).si_0;
                      NI64 sj_319 = (*w_9).sj_0;
                      NI64 last_319 = ((NI64)(k_319 + (*w_9).n_0));
                      if  (k_319 < last_319) {
                        while  (NIM_TRUE) {
                          {
                            answers_2[k_319] = (!(xs_28[i_319] == ((NU64)0ull)));
                            i_319 = ((NI64)(i_319 + si_319));
                            j_319 = ((NI64)(j_319 + sj_319));
                            k_319 = ((NI64)(k_319 + IL64(1)));}
                          if (!(k_319 < last_319)) break;}}
                      ;
                      XC2QXB4Qlx_127: ;}
                    X60Qx_670 = nextRun_0_bufycwoyy1(w_9);
                    if (!(X60Qx_670)) break;}}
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
    break;}
  return IL64(0);}
ErrorCode_0_sysvq0asl unsignedToSigned_0_casgqvlte(Walk_0_bufycwoyy1* w_10, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* x_10, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* o_10){
  switch ((*x_10).d_00.dtype_0){
    case IL64(5):
    {
      {
        NU8* xs_29;
        {
          {
            xs_29 = (*(&(*x_10).d_00.u8_0)).first_0;
            returnLabelX60Qh_1452: ;}}
        NU8* ys_28;
        {
          {
            ys_28 = (*(&(*x_10).d_00.u8_0)).first_0;
            returnLabelX60Qh_1455: ;}}
        NU8* os_20;
        {
          {
            os_20 = (*(&(*x_10).d_00.u8_0)).first_0;
            returnLabelX60Qh_1458: ;}}
        NI64 xlen_28;
        {
          {
            xlen_28 = (*(&(*x_10).d_00.u8_0)).count_0;
            returnLabelX60Qh_1461: ;}}
        NI64 ylen_28;
        {
          {
            ylen_28 = (*(&(*x_10).d_00.u8_0)).count_0;
            returnLabelX60Qh_1464: ;}}
        NI64 olen_28;
        {
          {
            olen_28 = (*(&(*x_10).d_00.u8_0)).count_0;
            returnLabelX60Qh_1467: ;}}
        switch ((*o_10).d_00.dtype_0){
          case IL64(1):
          {
            {
              NI8* outs_94;
              {
                {
                  outs_94 = (*(&(*o_10).d_00.i8_0)).first_0;
                  returnLabelX60Qh_1470: ;}}
              NI64 outlen_94;
              {
                {
                  outlen_94 = (*(&(*o_10).d_00.i8_0)).count_0;
                  returnLabelX60Qh_1473: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_0 = checkWalk_0_bufycwoyy1((&(*w_10)), xlen_28, ylen_28, outlen_94);
              if  (X60QcanRaise_0) {
                return X60QcanRaise_0;}
              ;
              if  ((!((*w_10).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_3;}
              ;
              XC2QXB4Qcz_4: ;
              if  ((!((*w_10).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_3;}
              ;
              XC2QXB4Qct_1: ;
              {
                {
                  NI64 k_320 = IL64(0);
                  NB8 X60Qx_671 = nextRun_0_bufycwoyy1(w_10);
                  if  (X60Qx_671) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_320 = (*w_10).i_0;
                        NI64 j_320 = (*w_10).j_0;
                        NI64 si_320 = IL64(1);
                        NI64 sj_320 = IL64(1);
                        NI64 last_320 = ((NI64)(k_320 + (*w_10).n_0));
                        if  (k_320 < last_320) {
                          while  (NIM_TRUE) {
                            {
                              NI8 X60Qx_672;
                              {
                                NU64 xX60Qh_1474 = ((NU64)xs_29[i_320]);
                                {
                                  X60Qx_672 = ((NI8)xX60Qh_1474);
                                  returnLabelX60Qh_1476: ;}}
                              outs_94[k_320] = X60Qx_672;
                              i_320 = ((NI64)(i_320 + si_320));
                              j_320 = ((NI64)(j_320 + sj_320));
                              k_320 = ((NI64)(k_320 + IL64(1)));}
                            if (!(k_320 < last_320)) break;}}
                        ;
                        XC2QXB4Qlx_8: ;}
                      X60Qx_671 = nextRun_0_bufycwoyy1(w_10);
                      if (!(X60Qx_671)) break;}}
                  ;
                  XC2QXB4Qlx_6: ;}}
              goto XC2QXB4Qce_2;
              XC2QXB4Qcl_3: ;
              {
                if  ((!((*w_10).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_12;}
                ;
                XC2QXB4Qcz_13: ;
                if  ((!((*w_10).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_12;}
                ;
                XC2QXB4Qct_10: ;
                {
                  {
                    NI64 k_321 = IL64(0);
                    NB8 X60Qx_673 = nextRun_0_bufycwoyy1(w_10);
                    if  (X60Qx_673) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_321 = (*w_10).i_0;
                          NI64 j_321 = (*w_10).j_0;
                          NI64 si_321 = IL64(1);
                          NI64 sj_321 = IL64(0);
                          NI64 last_321 = ((NI64)(k_321 + (*w_10).n_0));
                          if  (k_321 < last_321) {
                            while  (NIM_TRUE) {
                              {
                                NI8 X60Qx_674;
                                {
                                  NU64 xX60Qh_1477 = ((NU64)xs_29[i_321]);
                                  {
                                    X60Qx_674 = ((NI8)xX60Qh_1477);
                                    returnLabelX60Qh_1479: ;}}
                                outs_94[k_321] = X60Qx_674;
                                i_321 = ((NI64)(i_321 + si_321));
                                j_321 = ((NI64)(j_321 + sj_321));
                                k_321 = ((NI64)(k_321 + IL64(1)));}
                              if (!(k_321 < last_321)) break;}}
                          ;
                          XC2QXB4Qlx_17: ;}
                        X60Qx_673 = nextRun_0_bufycwoyy1(w_10);
                        if (!(X60Qx_673)) break;}}
                    ;
                    XC2QXB4Qlx_15: ;}}
                goto XC2QXB4Qce_11;
                XC2QXB4Qcl_12: ;
                {
                  if  ((!((*w_10).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_21;}
                  ;
                  XC2QXB4Qcz_22: ;
                  if  ((!((*w_10).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_21;}
                  ;
                  XC2QXB4Qct_19: ;
                  {
                    {
                      NI64 k_322 = IL64(0);
                      NB8 X60Qx_675 = nextRun_0_bufycwoyy1(w_10);
                      if  (X60Qx_675) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_322 = (*w_10).i_0;
                            NI64 j_322 = (*w_10).j_0;
                            NI64 si_322 = IL64(0);
                            NI64 sj_322 = IL64(1);
                            NI64 last_322 = ((NI64)(k_322 + (*w_10).n_0));
                            if  (k_322 < last_322) {
                              while  (NIM_TRUE) {
                                {
                                  NI8 X60Qx_676;
                                  {
                                    NU64 xX60Qh_1480 = ((NU64)xs_29[i_322]);
                                    {
                                      X60Qx_676 = ((NI8)xX60Qh_1480);
                                      returnLabelX60Qh_1482: ;}}
                                  outs_94[k_322] = X60Qx_676;
                                  i_322 = ((NI64)(i_322 + si_322));
                                  j_322 = ((NI64)(j_322 + sj_322));
                                  k_322 = ((NI64)(k_322 + IL64(1)));}
                                if (!(k_322 < last_322)) break;}}
                            ;
                            XC2QXB4Qlx_26: ;}
                          X60Qx_675 = nextRun_0_bufycwoyy1(w_10);
                          if (!(X60Qx_675)) break;}}
                      ;
                      XC2QXB4Qlx_24: ;}}
                  goto XC2QXB4Qce_20;
                  XC2QXB4Qcl_21: ;
                  {
                    {
                      NI64 k_323 = IL64(0);
                      NB8 X60Qx_677 = nextRun_0_bufycwoyy1(w_10);
                      if  (X60Qx_677) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_323 = (*w_10).i_0;
                            NI64 j_323 = (*w_10).j_0;
                            NI64 si_323 = (*w_10).si_0;
                            NI64 sj_323 = (*w_10).sj_0;
                            NI64 last_323 = ((NI64)(k_323 + (*w_10).n_0));
                            if  (k_323 < last_323) {
                              while  (NIM_TRUE) {
                                {
                                  NI8 X60Qx_678;
                                  {
                                    NU64 xX60Qh_1483 = ((NU64)xs_29[i_323]);
                                    {
                                      X60Qx_678 = ((NI8)xX60Qh_1483);
                                      returnLabelX60Qh_1485: ;}}
                                  outs_94[k_323] = X60Qx_678;
                                  i_323 = ((NI64)(i_323 + si_323));
                                  j_323 = ((NI64)(j_323 + sj_323));
                                  k_323 = ((NI64)(k_323 + IL64(1)));}
                                if (!(k_323 < last_323)) break;}}
                            ;
                            XC2QXB4Qlx_31: ;}
                          X60Qx_677 = nextRun_0_bufycwoyy1(w_10);
                          if (!(X60Qx_677)) break;}}
                      ;
                      XC2QXB4Qlx_29: ;}}
                  XC2QXB4Qce_20: ;}
                XC2QXB4Qce_11: ;}
              XC2QXB4Qce_2: ;}}
          break;
          case IL64(2):
          {
            {
              NI16* outs_95;
              {
                {
                  outs_95 = (*(&(*o_10).d_00.i16_0)).first_0;
                  returnLabelX60Qh_1488: ;}}
              NI64 outlen_95;
              {
                {
                  outlen_95 = (*(&(*o_10).d_00.i16_0)).count_0;
                  returnLabelX60Qh_1491: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_1 = checkWalk_0_bufycwoyy1((&(*w_10)), xlen_28, ylen_28, outlen_95);
              if  (X60QcanRaise_1) {
                return X60QcanRaise_1;}
              ;
              if  ((!((*w_10).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_35;}
              ;
              XC2QXB4Qcz_36: ;
              if  ((!((*w_10).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_35;}
              ;
              XC2QXB4Qct_33: ;
              {
                {
                  NI64 k_324 = IL64(0);
                  NB8 X60Qx_679 = nextRun_0_bufycwoyy1(w_10);
                  if  (X60Qx_679) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_324 = (*w_10).i_0;
                        NI64 j_324 = (*w_10).j_0;
                        NI64 si_324 = IL64(1);
                        NI64 sj_324 = IL64(1);
                        NI64 last_324 = ((NI64)(k_324 + (*w_10).n_0));
                        if  (k_324 < last_324) {
                          while  (NIM_TRUE) {
                            {
                              NI16 X60Qx_680;
                              {
                                NU64 xX60Qh_1492 = ((NU64)xs_29[i_324]);
                                {
                                  X60Qx_680 = ((NI16)xX60Qh_1492);
                                  returnLabelX60Qh_1494: ;}}
                              outs_95[k_324] = X60Qx_680;
                              i_324 = ((NI64)(i_324 + si_324));
                              j_324 = ((NI64)(j_324 + sj_324));
                              k_324 = ((NI64)(k_324 + IL64(1)));}
                            if (!(k_324 < last_324)) break;}}
                        ;
                        XC2QXB4Qlx_40: ;}
                      X60Qx_679 = nextRun_0_bufycwoyy1(w_10);
                      if (!(X60Qx_679)) break;}}
                  ;
                  XC2QXB4Qlx_38: ;}}
              goto XC2QXB4Qce_34;
              XC2QXB4Qcl_35: ;
              {
                if  ((!((*w_10).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_44;}
                ;
                XC2QXB4Qcz_45: ;
                if  ((!((*w_10).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_44;}
                ;
                XC2QXB4Qct_42: ;
                {
                  {
                    NI64 k_325 = IL64(0);
                    NB8 X60Qx_681 = nextRun_0_bufycwoyy1(w_10);
                    if  (X60Qx_681) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_325 = (*w_10).i_0;
                          NI64 j_325 = (*w_10).j_0;
                          NI64 si_325 = IL64(1);
                          NI64 sj_325 = IL64(0);
                          NI64 last_325 = ((NI64)(k_325 + (*w_10).n_0));
                          if  (k_325 < last_325) {
                            while  (NIM_TRUE) {
                              {
                                NI16 X60Qx_682;
                                {
                                  NU64 xX60Qh_1495 = ((NU64)xs_29[i_325]);
                                  {
                                    X60Qx_682 = ((NI16)xX60Qh_1495);
                                    returnLabelX60Qh_1497: ;}}
                                outs_95[k_325] = X60Qx_682;
                                i_325 = ((NI64)(i_325 + si_325));
                                j_325 = ((NI64)(j_325 + sj_325));
                                k_325 = ((NI64)(k_325 + IL64(1)));}
                              if (!(k_325 < last_325)) break;}}
                          ;
                          XC2QXB4Qlx_49: ;}
                        X60Qx_681 = nextRun_0_bufycwoyy1(w_10);
                        if (!(X60Qx_681)) break;}}
                    ;
                    XC2QXB4Qlx_47: ;}}
                goto XC2QXB4Qce_43;
                XC2QXB4Qcl_44: ;
                {
                  if  ((!((*w_10).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_53;}
                  ;
                  XC2QXB4Qcz_54: ;
                  if  ((!((*w_10).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_53;}
                  ;
                  XC2QXB4Qct_51: ;
                  {
                    {
                      NI64 k_326 = IL64(0);
                      NB8 X60Qx_683 = nextRun_0_bufycwoyy1(w_10);
                      if  (X60Qx_683) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_326 = (*w_10).i_0;
                            NI64 j_326 = (*w_10).j_0;
                            NI64 si_326 = IL64(0);
                            NI64 sj_326 = IL64(1);
                            NI64 last_326 = ((NI64)(k_326 + (*w_10).n_0));
                            if  (k_326 < last_326) {
                              while  (NIM_TRUE) {
                                {
                                  NI16 X60Qx_684;
                                  {
                                    NU64 xX60Qh_1498 = ((NU64)xs_29[i_326]);
                                    {
                                      X60Qx_684 = ((NI16)xX60Qh_1498);
                                      returnLabelX60Qh_1500: ;}}
                                  outs_95[k_326] = X60Qx_684;
                                  i_326 = ((NI64)(i_326 + si_326));
                                  j_326 = ((NI64)(j_326 + sj_326));
                                  k_326 = ((NI64)(k_326 + IL64(1)));}
                                if (!(k_326 < last_326)) break;}}
                            ;
                            XC2QXB4Qlx_58: ;}
                          X60Qx_683 = nextRun_0_bufycwoyy1(w_10);
                          if (!(X60Qx_683)) break;}}
                      ;
                      XC2QXB4Qlx_56: ;}}
                  goto XC2QXB4Qce_52;
                  XC2QXB4Qcl_53: ;
                  {
                    {
                      NI64 k_327 = IL64(0);
                      NB8 X60Qx_685 = nextRun_0_bufycwoyy1(w_10);
                      if  (X60Qx_685) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_327 = (*w_10).i_0;
                            NI64 j_327 = (*w_10).j_0;
                            NI64 si_327 = (*w_10).si_0;
                            NI64 sj_327 = (*w_10).sj_0;
                            NI64 last_327 = ((NI64)(k_327 + (*w_10).n_0));
                            if  (k_327 < last_327) {
                              while  (NIM_TRUE) {
                                {
                                  NI16 X60Qx_686;
                                  {
                                    NU64 xX60Qh_1501 = ((NU64)xs_29[i_327]);
                                    {
                                      X60Qx_686 = ((NI16)xX60Qh_1501);
                                      returnLabelX60Qh_1503: ;}}
                                  outs_95[k_327] = X60Qx_686;
                                  i_327 = ((NI64)(i_327 + si_327));
                                  j_327 = ((NI64)(j_327 + sj_327));
                                  k_327 = ((NI64)(k_327 + IL64(1)));}
                                if (!(k_327 < last_327)) break;}}
                            ;
                            XC2QXB4Qlx_63: ;}
                          X60Qx_685 = nextRun_0_bufycwoyy1(w_10);
                          if (!(X60Qx_685)) break;}}
                      ;
                      XC2QXB4Qlx_61: ;}}
                  XC2QXB4Qce_52: ;}
                XC2QXB4Qce_43: ;}
              XC2QXB4Qce_34: ;}}
          break;
          case IL64(3):
          {
            {
              NI32* outs_96;
              {
                {
                  outs_96 = (*(&(*o_10).d_00.i32_0)).first_0;
                  returnLabelX60Qh_1506: ;}}
              NI64 outlen_96;
              {
                {
                  outlen_96 = (*(&(*o_10).d_00.i32_0)).count_0;
                  returnLabelX60Qh_1509: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_2 = checkWalk_0_bufycwoyy1((&(*w_10)), xlen_28, ylen_28, outlen_96);
              if  (X60QcanRaise_2) {
                return X60QcanRaise_2;}
              ;
              if  ((!((*w_10).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_67;}
              ;
              XC2QXB4Qcz_68: ;
              if  ((!((*w_10).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_67;}
              ;
              XC2QXB4Qct_65: ;
              {
                {
                  NI64 k_328 = IL64(0);
                  NB8 X60Qx_687 = nextRun_0_bufycwoyy1(w_10);
                  if  (X60Qx_687) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_328 = (*w_10).i_0;
                        NI64 j_328 = (*w_10).j_0;
                        NI64 si_328 = IL64(1);
                        NI64 sj_328 = IL64(1);
                        NI64 last_328 = ((NI64)(k_328 + (*w_10).n_0));
                        if  (k_328 < last_328) {
                          while  (NIM_TRUE) {
                            {
                              NI32 X60Qx_688;
                              {
                                NU64 xX60Qh_1510 = ((NU64)xs_29[i_328]);
                                {
                                  X60Qx_688 = ((NI32)xX60Qh_1510);
                                  returnLabelX60Qh_1512: ;}}
                              outs_96[k_328] = X60Qx_688;
                              i_328 = ((NI64)(i_328 + si_328));
                              j_328 = ((NI64)(j_328 + sj_328));
                              k_328 = ((NI64)(k_328 + IL64(1)));}
                            if (!(k_328 < last_328)) break;}}
                        ;
                        XC2QXB4Qlx_72: ;}
                      X60Qx_687 = nextRun_0_bufycwoyy1(w_10);
                      if (!(X60Qx_687)) break;}}
                  ;
                  XC2QXB4Qlx_70: ;}}
              goto XC2QXB4Qce_66;
              XC2QXB4Qcl_67: ;
              {
                if  ((!((*w_10).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_76;}
                ;
                XC2QXB4Qcz_77: ;
                if  ((!((*w_10).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_76;}
                ;
                XC2QXB4Qct_74: ;
                {
                  {
                    NI64 k_329 = IL64(0);
                    NB8 X60Qx_689 = nextRun_0_bufycwoyy1(w_10);
                    if  (X60Qx_689) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_329 = (*w_10).i_0;
                          NI64 j_329 = (*w_10).j_0;
                          NI64 si_329 = IL64(1);
                          NI64 sj_329 = IL64(0);
                          NI64 last_329 = ((NI64)(k_329 + (*w_10).n_0));
                          if  (k_329 < last_329) {
                            while  (NIM_TRUE) {
                              {
                                NI32 X60Qx_690;
                                {
                                  NU64 xX60Qh_1513 = ((NU64)xs_29[i_329]);
                                  {
                                    X60Qx_690 = ((NI32)xX60Qh_1513);
                                    returnLabelX60Qh_1515: ;}}
                                outs_96[k_329] = X60Qx_690;
                                i_329 = ((NI64)(i_329 + si_329));
                                j_329 = ((NI64)(j_329 + sj_329));
                                k_329 = ((NI64)(k_329 + IL64(1)));}
                              if (!(k_329 < last_329)) break;}}
                          ;
                          XC2QXB4Qlx_81: ;}
                        X60Qx_689 = nextRun_0_bufycwoyy1(w_10);
                        if (!(X60Qx_689)) break;}}
                    ;
                    XC2QXB4Qlx_79: ;}}
                goto XC2QXB4Qce_75;
                XC2QXB4Qcl_76: ;
                {
                  if  ((!((*w_10).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_85;}
                  ;
                  XC2QXB4Qcz_86: ;
                  if  ((!((*w_10).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_85;}
                  ;
                  XC2QXB4Qct_83: ;
                  {
                    {
                      NI64 k_330 = IL64(0);
                      NB8 X60Qx_691 = nextRun_0_bufycwoyy1(w_10);
                      if  (X60Qx_691) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_330 = (*w_10).i_0;
                            NI64 j_330 = (*w_10).j_0;
                            NI64 si_330 = IL64(0);
                            NI64 sj_330 = IL64(1);
                            NI64 last_330 = ((NI64)(k_330 + (*w_10).n_0));
                            if  (k_330 < last_330) {
                              while  (NIM_TRUE) {
                                {
                                  NI32 X60Qx_692;
                                  {
                                    NU64 xX60Qh_1516 = ((NU64)xs_29[i_330]);
                                    {
                                      X60Qx_692 = ((NI32)xX60Qh_1516);
                                      returnLabelX60Qh_1518: ;}}
                                  outs_96[k_330] = X60Qx_692;
                                  i_330 = ((NI64)(i_330 + si_330));
                                  j_330 = ((NI64)(j_330 + sj_330));
                                  k_330 = ((NI64)(k_330 + IL64(1)));}
                                if (!(k_330 < last_330)) break;}}
                            ;
                            XC2QXB4Qlx_90: ;}
                          X60Qx_691 = nextRun_0_bufycwoyy1(w_10);
                          if (!(X60Qx_691)) break;}}
                      ;
                      XC2QXB4Qlx_88: ;}}
                  goto XC2QXB4Qce_84;
                  XC2QXB4Qcl_85: ;
                  {
                    {
                      NI64 k_331 = IL64(0);
                      NB8 X60Qx_693 = nextRun_0_bufycwoyy1(w_10);
                      if  (X60Qx_693) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_331 = (*w_10).i_0;
                            NI64 j_331 = (*w_10).j_0;
                            NI64 si_331 = (*w_10).si_0;
                            NI64 sj_331 = (*w_10).sj_0;
                            NI64 last_331 = ((NI64)(k_331 + (*w_10).n_0));
                            if  (k_331 < last_331) {
                              while  (NIM_TRUE) {
                                {
                                  NI32 X60Qx_694;
                                  {
                                    NU64 xX60Qh_1519 = ((NU64)xs_29[i_331]);
                                    {
                                      X60Qx_694 = ((NI32)xX60Qh_1519);
                                      returnLabelX60Qh_1521: ;}}
                                  outs_96[k_331] = X60Qx_694;
                                  i_331 = ((NI64)(i_331 + si_331));
                                  j_331 = ((NI64)(j_331 + sj_331));
                                  k_331 = ((NI64)(k_331 + IL64(1)));}
                                if (!(k_331 < last_331)) break;}}
                            ;
                            XC2QXB4Qlx_95: ;}
                          X60Qx_693 = nextRun_0_bufycwoyy1(w_10);
                          if (!(X60Qx_693)) break;}}
                      ;
                      XC2QXB4Qlx_93: ;}}
                  XC2QXB4Qce_84: ;}
                XC2QXB4Qce_75: ;}
              XC2QXB4Qce_66: ;}}
          break;
          case IL64(4):
          {
            {
              NI64* outs_97;
              {
                {
                  outs_97 = (*(&(*o_10).d_00.i64_0)).first_0;
                  returnLabelX60Qh_1524: ;}}
              NI64 outlen_97;
              {
                {
                  outlen_97 = (*(&(*o_10).d_00.i64_0)).count_0;
                  returnLabelX60Qh_1527: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_3 = checkWalk_0_bufycwoyy1((&(*w_10)), xlen_28, ylen_28, outlen_97);
              if  (X60QcanRaise_3) {
                return X60QcanRaise_3;}
              ;
              if  ((!((*w_10).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_99;}
              ;
              XC2QXB4Qcz_100: ;
              if  ((!((*w_10).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_99;}
              ;
              XC2QXB4Qct_97: ;
              {
                {
                  NI64 k_332 = IL64(0);
                  NB8 X60Qx_695 = nextRun_0_bufycwoyy1(w_10);
                  if  (X60Qx_695) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_332 = (*w_10).i_0;
                        NI64 j_332 = (*w_10).j_0;
                        NI64 si_332 = IL64(1);
                        NI64 sj_332 = IL64(1);
                        NI64 last_332 = ((NI64)(k_332 + (*w_10).n_0));
                        if  (k_332 < last_332) {
                          while  (NIM_TRUE) {
                            {
                              NI64 X60Qx_696;
                              {
                                NU64 xX60Qh_1528 = ((NU64)xs_29[i_332]);
                                {
                                  X60Qx_696 = ((NI64)xX60Qh_1528);
                                  returnLabelX60Qh_1530: ;}}
                              outs_97[k_332] = X60Qx_696;
                              i_332 = ((NI64)(i_332 + si_332));
                              j_332 = ((NI64)(j_332 + sj_332));
                              k_332 = ((NI64)(k_332 + IL64(1)));}
                            if (!(k_332 < last_332)) break;}}
                        ;
                        XC2QXB4Qlx_104: ;}
                      X60Qx_695 = nextRun_0_bufycwoyy1(w_10);
                      if (!(X60Qx_695)) break;}}
                  ;
                  XC2QXB4Qlx_102: ;}}
              goto XC2QXB4Qce_98;
              XC2QXB4Qcl_99: ;
              {
                if  ((!((*w_10).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_108;}
                ;
                XC2QXB4Qcz_109: ;
                if  ((!((*w_10).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_108;}
                ;
                XC2QXB4Qct_106: ;
                {
                  {
                    NI64 k_333 = IL64(0);
                    NB8 X60Qx_697 = nextRun_0_bufycwoyy1(w_10);
                    if  (X60Qx_697) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_333 = (*w_10).i_0;
                          NI64 j_333 = (*w_10).j_0;
                          NI64 si_333 = IL64(1);
                          NI64 sj_333 = IL64(0);
                          NI64 last_333 = ((NI64)(k_333 + (*w_10).n_0));
                          if  (k_333 < last_333) {
                            while  (NIM_TRUE) {
                              {
                                NI64 X60Qx_698;
                                {
                                  NU64 xX60Qh_1531 = ((NU64)xs_29[i_333]);
                                  {
                                    X60Qx_698 = ((NI64)xX60Qh_1531);
                                    returnLabelX60Qh_1533: ;}}
                                outs_97[k_333] = X60Qx_698;
                                i_333 = ((NI64)(i_333 + si_333));
                                j_333 = ((NI64)(j_333 + sj_333));
                                k_333 = ((NI64)(k_333 + IL64(1)));}
                              if (!(k_333 < last_333)) break;}}
                          ;
                          XC2QXB4Qlx_113: ;}
                        X60Qx_697 = nextRun_0_bufycwoyy1(w_10);
                        if (!(X60Qx_697)) break;}}
                    ;
                    XC2QXB4Qlx_111: ;}}
                goto XC2QXB4Qce_107;
                XC2QXB4Qcl_108: ;
                {
                  if  ((!((*w_10).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_117;}
                  ;
                  XC2QXB4Qcz_118: ;
                  if  ((!((*w_10).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_117;}
                  ;
                  XC2QXB4Qct_115: ;
                  {
                    {
                      NI64 k_334 = IL64(0);
                      NB8 X60Qx_699 = nextRun_0_bufycwoyy1(w_10);
                      if  (X60Qx_699) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_334 = (*w_10).i_0;
                            NI64 j_334 = (*w_10).j_0;
                            NI64 si_334 = IL64(0);
                            NI64 sj_334 = IL64(1);
                            NI64 last_334 = ((NI64)(k_334 + (*w_10).n_0));
                            if  (k_334 < last_334) {
                              while  (NIM_TRUE) {
                                {
                                  NI64 X60Qx_700;
                                  {
                                    NU64 xX60Qh_1534 = ((NU64)xs_29[i_334]);
                                    {
                                      X60Qx_700 = ((NI64)xX60Qh_1534);
                                      returnLabelX60Qh_1536: ;}}
                                  outs_97[k_334] = X60Qx_700;
                                  i_334 = ((NI64)(i_334 + si_334));
                                  j_334 = ((NI64)(j_334 + sj_334));
                                  k_334 = ((NI64)(k_334 + IL64(1)));}
                                if (!(k_334 < last_334)) break;}}
                            ;
                            XC2QXB4Qlx_122: ;}
                          X60Qx_699 = nextRun_0_bufycwoyy1(w_10);
                          if (!(X60Qx_699)) break;}}
                      ;
                      XC2QXB4Qlx_120: ;}}
                  goto XC2QXB4Qce_116;
                  XC2QXB4Qcl_117: ;
                  {
                    {
                      NI64 k_335 = IL64(0);
                      NB8 X60Qx_701 = nextRun_0_bufycwoyy1(w_10);
                      if  (X60Qx_701) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_335 = (*w_10).i_0;
                            NI64 j_335 = (*w_10).j_0;
                            NI64 si_335 = (*w_10).si_0;
                            NI64 sj_335 = (*w_10).sj_0;
                            NI64 last_335 = ((NI64)(k_335 + (*w_10).n_0));
                            if  (k_335 < last_335) {
                              while  (NIM_TRUE) {
                                {
                                  NI64 X60Qx_702;
                                  {
                                    NU64 xX60Qh_1537 = ((NU64)xs_29[i_335]);
                                    {
                                      X60Qx_702 = ((NI64)xX60Qh_1537);
                                      returnLabelX60Qh_1539: ;}}
                                  outs_97[k_335] = X60Qx_702;
                                  i_335 = ((NI64)(i_335 + si_335));
                                  j_335 = ((NI64)(j_335 + sj_335));
                                  k_335 = ((NI64)(k_335 + IL64(1)));}
                                if (!(k_335 < last_335)) break;}}
                            ;
                            XC2QXB4Qlx_127: ;}
                          X60Qx_701 = nextRun_0_bufycwoyy1(w_10);
                          if (!(X60Qx_701)) break;}}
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
    case IL64(6):
    {
      {
        NU16* xs_30;
        {
          {
            xs_30 = (*(&(*x_10).d_00.u16_0)).first_0;
            returnLabelX60Qh_1542: ;}}
        NU16* ys_29;
        {
          {
            ys_29 = (*(&(*x_10).d_00.u16_0)).first_0;
            returnLabelX60Qh_1545: ;}}
        NU16* os_21;
        {
          {
            os_21 = (*(&(*x_10).d_00.u16_0)).first_0;
            returnLabelX60Qh_1548: ;}}
        NI64 xlen_29;
        {
          {
            xlen_29 = (*(&(*x_10).d_00.u16_0)).count_0;
            returnLabelX60Qh_1551: ;}}
        NI64 ylen_29;
        {
          {
            ylen_29 = (*(&(*x_10).d_00.u16_0)).count_0;
            returnLabelX60Qh_1554: ;}}
        NI64 olen_29;
        {
          {
            olen_29 = (*(&(*x_10).d_00.u16_0)).count_0;
            returnLabelX60Qh_1557: ;}}
        switch ((*o_10).d_00.dtype_0){
          case IL64(1):
          {
            {
              NI8* outs_98;
              {
                {
                  outs_98 = (*(&(*o_10).d_00.i8_0)).first_0;
                  returnLabelX60Qh_1560: ;}}
              NI64 outlen_98;
              {
                {
                  outlen_98 = (*(&(*o_10).d_00.i8_0)).count_0;
                  returnLabelX60Qh_1563: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_4 = checkWalk_0_bufycwoyy1((&(*w_10)), xlen_29, ylen_29, outlen_98);
              if  (X60QcanRaise_4) {
                return X60QcanRaise_4;}
              ;
              if  ((!((*w_10).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_131;}
              ;
              XC2QXB4Qcz_132: ;
              if  ((!((*w_10).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_131;}
              ;
              XC2QXB4Qct_129: ;
              {
                {
                  NI64 k_336 = IL64(0);
                  NB8 X60Qx_703 = nextRun_0_bufycwoyy1(w_10);
                  if  (X60Qx_703) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_336 = (*w_10).i_0;
                        NI64 j_336 = (*w_10).j_0;
                        NI64 si_336 = IL64(1);
                        NI64 sj_336 = IL64(1);
                        NI64 last_336 = ((NI64)(k_336 + (*w_10).n_0));
                        if  (k_336 < last_336) {
                          while  (NIM_TRUE) {
                            {
                              NI8 X60Qx_704;
                              {
                                NU64 xX60Qh_1564 = ((NU64)xs_30[i_336]);
                                {
                                  X60Qx_704 = ((NI8)xX60Qh_1564);
                                  returnLabelX60Qh_1566: ;}}
                              outs_98[k_336] = X60Qx_704;
                              i_336 = ((NI64)(i_336 + si_336));
                              j_336 = ((NI64)(j_336 + sj_336));
                              k_336 = ((NI64)(k_336 + IL64(1)));}
                            if (!(k_336 < last_336)) break;}}
                        ;
                        XC2QXB4Qlx_136: ;}
                      X60Qx_703 = nextRun_0_bufycwoyy1(w_10);
                      if (!(X60Qx_703)) break;}}
                  ;
                  XC2QXB4Qlx_134: ;}}
              goto XC2QXB4Qce_130;
              XC2QXB4Qcl_131: ;
              {
                if  ((!((*w_10).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_140;}
                ;
                XC2QXB4Qcz_141: ;
                if  ((!((*w_10).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_140;}
                ;
                XC2QXB4Qct_138: ;
                {
                  {
                    NI64 k_337 = IL64(0);
                    NB8 X60Qx_705 = nextRun_0_bufycwoyy1(w_10);
                    if  (X60Qx_705) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_337 = (*w_10).i_0;
                          NI64 j_337 = (*w_10).j_0;
                          NI64 si_337 = IL64(1);
                          NI64 sj_337 = IL64(0);
                          NI64 last_337 = ((NI64)(k_337 + (*w_10).n_0));
                          if  (k_337 < last_337) {
                            while  (NIM_TRUE) {
                              {
                                NI8 X60Qx_706;
                                {
                                  NU64 xX60Qh_1567 = ((NU64)xs_30[i_337]);
                                  {
                                    X60Qx_706 = ((NI8)xX60Qh_1567);
                                    returnLabelX60Qh_1569: ;}}
                                outs_98[k_337] = X60Qx_706;
                                i_337 = ((NI64)(i_337 + si_337));
                                j_337 = ((NI64)(j_337 + sj_337));
                                k_337 = ((NI64)(k_337 + IL64(1)));}
                              if (!(k_337 < last_337)) break;}}
                          ;
                          XC2QXB4Qlx_145: ;}
                        X60Qx_705 = nextRun_0_bufycwoyy1(w_10);
                        if (!(X60Qx_705)) break;}}
                    ;
                    XC2QXB4Qlx_143: ;}}
                goto XC2QXB4Qce_139;
                XC2QXB4Qcl_140: ;
                {
                  if  ((!((*w_10).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_149;}
                  ;
                  XC2QXB4Qcz_150: ;
                  if  ((!((*w_10).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_149;}
                  ;
                  XC2QXB4Qct_147: ;
                  {
                    {
                      NI64 k_338 = IL64(0);
                      NB8 X60Qx_707 = nextRun_0_bufycwoyy1(w_10);
                      if  (X60Qx_707) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_338 = (*w_10).i_0;
                            NI64 j_338 = (*w_10).j_0;
                            NI64 si_338 = IL64(0);
                            NI64 sj_338 = IL64(1);
                            NI64 last_338 = ((NI64)(k_338 + (*w_10).n_0));
                            if  (k_338 < last_338) {
                              while  (NIM_TRUE) {
                                {
                                  NI8 X60Qx_708;
                                  {
                                    NU64 xX60Qh_1570 = ((NU64)xs_30[i_338]);
                                    {
                                      X60Qx_708 = ((NI8)xX60Qh_1570);
                                      returnLabelX60Qh_1572: ;}}
                                  outs_98[k_338] = X60Qx_708;
                                  i_338 = ((NI64)(i_338 + si_338));
                                  j_338 = ((NI64)(j_338 + sj_338));
                                  k_338 = ((NI64)(k_338 + IL64(1)));}
                                if (!(k_338 < last_338)) break;}}
                            ;
                            XC2QXB4Qlx_154: ;}
                          X60Qx_707 = nextRun_0_bufycwoyy1(w_10);
                          if (!(X60Qx_707)) break;}}
                      ;
                      XC2QXB4Qlx_152: ;}}
                  goto XC2QXB4Qce_148;
                  XC2QXB4Qcl_149: ;
                  {
                    {
                      NI64 k_339 = IL64(0);
                      NB8 X60Qx_709 = nextRun_0_bufycwoyy1(w_10);
                      if  (X60Qx_709) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_339 = (*w_10).i_0;
                            NI64 j_339 = (*w_10).j_0;
                            NI64 si_339 = (*w_10).si_0;
                            NI64 sj_339 = (*w_10).sj_0;
                            NI64 last_339 = ((NI64)(k_339 + (*w_10).n_0));
                            if  (k_339 < last_339) {
                              while  (NIM_TRUE) {
                                {
                                  NI8 X60Qx_710;
                                  {
                                    NU64 xX60Qh_1573 = ((NU64)xs_30[i_339]);
                                    {
                                      X60Qx_710 = ((NI8)xX60Qh_1573);
                                      returnLabelX60Qh_1575: ;}}
                                  outs_98[k_339] = X60Qx_710;
                                  i_339 = ((NI64)(i_339 + si_339));
                                  j_339 = ((NI64)(j_339 + sj_339));
                                  k_339 = ((NI64)(k_339 + IL64(1)));}
                                if (!(k_339 < last_339)) break;}}
                            ;
                            XC2QXB4Qlx_159: ;}
                          X60Qx_709 = nextRun_0_bufycwoyy1(w_10);
                          if (!(X60Qx_709)) break;}}
                      ;
                      XC2QXB4Qlx_157: ;}}
                  XC2QXB4Qce_148: ;}
                XC2QXB4Qce_139: ;}
              XC2QXB4Qce_130: ;}}
          break;
          case IL64(2):
          {
            {
              NI16* outs_99;
              {
                {
                  outs_99 = (*(&(*o_10).d_00.i16_0)).first_0;
                  returnLabelX60Qh_1578: ;}}
              NI64 outlen_99;
              {
                {
                  outlen_99 = (*(&(*o_10).d_00.i16_0)).count_0;
                  returnLabelX60Qh_1581: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_5 = checkWalk_0_bufycwoyy1((&(*w_10)), xlen_29, ylen_29, outlen_99);
              if  (X60QcanRaise_5) {
                return X60QcanRaise_5;}
              ;
              if  ((!((*w_10).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_163;}
              ;
              XC2QXB4Qcz_164: ;
              if  ((!((*w_10).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_163;}
              ;
              XC2QXB4Qct_161: ;
              {
                {
                  NI64 k_340 = IL64(0);
                  NB8 X60Qx_711 = nextRun_0_bufycwoyy1(w_10);
                  if  (X60Qx_711) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_340 = (*w_10).i_0;
                        NI64 j_340 = (*w_10).j_0;
                        NI64 si_340 = IL64(1);
                        NI64 sj_340 = IL64(1);
                        NI64 last_340 = ((NI64)(k_340 + (*w_10).n_0));
                        if  (k_340 < last_340) {
                          while  (NIM_TRUE) {
                            {
                              NI16 X60Qx_712;
                              {
                                NU64 xX60Qh_1582 = ((NU64)xs_30[i_340]);
                                {
                                  X60Qx_712 = ((NI16)xX60Qh_1582);
                                  returnLabelX60Qh_1584: ;}}
                              outs_99[k_340] = X60Qx_712;
                              i_340 = ((NI64)(i_340 + si_340));
                              j_340 = ((NI64)(j_340 + sj_340));
                              k_340 = ((NI64)(k_340 + IL64(1)));}
                            if (!(k_340 < last_340)) break;}}
                        ;
                        XC2QXB4Qlx_168: ;}
                      X60Qx_711 = nextRun_0_bufycwoyy1(w_10);
                      if (!(X60Qx_711)) break;}}
                  ;
                  XC2QXB4Qlx_166: ;}}
              goto XC2QXB4Qce_162;
              XC2QXB4Qcl_163: ;
              {
                if  ((!((*w_10).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_172;}
                ;
                XC2QXB4Qcz_173: ;
                if  ((!((*w_10).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_172;}
                ;
                XC2QXB4Qct_170: ;
                {
                  {
                    NI64 k_341 = IL64(0);
                    NB8 X60Qx_713 = nextRun_0_bufycwoyy1(w_10);
                    if  (X60Qx_713) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_341 = (*w_10).i_0;
                          NI64 j_341 = (*w_10).j_0;
                          NI64 si_341 = IL64(1);
                          NI64 sj_341 = IL64(0);
                          NI64 last_341 = ((NI64)(k_341 + (*w_10).n_0));
                          if  (k_341 < last_341) {
                            while  (NIM_TRUE) {
                              {
                                NI16 X60Qx_714;
                                {
                                  NU64 xX60Qh_1585 = ((NU64)xs_30[i_341]);
                                  {
                                    X60Qx_714 = ((NI16)xX60Qh_1585);
                                    returnLabelX60Qh_1587: ;}}
                                outs_99[k_341] = X60Qx_714;
                                i_341 = ((NI64)(i_341 + si_341));
                                j_341 = ((NI64)(j_341 + sj_341));
                                k_341 = ((NI64)(k_341 + IL64(1)));}
                              if (!(k_341 < last_341)) break;}}
                          ;
                          XC2QXB4Qlx_177: ;}
                        X60Qx_713 = nextRun_0_bufycwoyy1(w_10);
                        if (!(X60Qx_713)) break;}}
                    ;
                    XC2QXB4Qlx_175: ;}}
                goto XC2QXB4Qce_171;
                XC2QXB4Qcl_172: ;
                {
                  if  ((!((*w_10).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_181;}
                  ;
                  XC2QXB4Qcz_182: ;
                  if  ((!((*w_10).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_181;}
                  ;
                  XC2QXB4Qct_179: ;
                  {
                    {
                      NI64 k_342 = IL64(0);
                      NB8 X60Qx_715 = nextRun_0_bufycwoyy1(w_10);
                      if  (X60Qx_715) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_342 = (*w_10).i_0;
                            NI64 j_342 = (*w_10).j_0;
                            NI64 si_342 = IL64(0);
                            NI64 sj_342 = IL64(1);
                            NI64 last_342 = ((NI64)(k_342 + (*w_10).n_0));
                            if  (k_342 < last_342) {
                              while  (NIM_TRUE) {
                                {
                                  NI16 X60Qx_716;
                                  {
                                    NU64 xX60Qh_1588 = ((NU64)xs_30[i_342]);
                                    {
                                      X60Qx_716 = ((NI16)xX60Qh_1588);
                                      returnLabelX60Qh_1590: ;}}
                                  outs_99[k_342] = X60Qx_716;
                                  i_342 = ((NI64)(i_342 + si_342));
                                  j_342 = ((NI64)(j_342 + sj_342));
                                  k_342 = ((NI64)(k_342 + IL64(1)));}
                                if (!(k_342 < last_342)) break;}}
                            ;
                            XC2QXB4Qlx_186: ;}
                          X60Qx_715 = nextRun_0_bufycwoyy1(w_10);
                          if (!(X60Qx_715)) break;}}
                      ;
                      XC2QXB4Qlx_184: ;}}
                  goto XC2QXB4Qce_180;
                  XC2QXB4Qcl_181: ;
                  {
                    {
                      NI64 k_343 = IL64(0);
                      NB8 X60Qx_717 = nextRun_0_bufycwoyy1(w_10);
                      if  (X60Qx_717) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_343 = (*w_10).i_0;
                            NI64 j_343 = (*w_10).j_0;
                            NI64 si_343 = (*w_10).si_0;
                            NI64 sj_343 = (*w_10).sj_0;
                            NI64 last_343 = ((NI64)(k_343 + (*w_10).n_0));
                            if  (k_343 < last_343) {
                              while  (NIM_TRUE) {
                                {
                                  NI16 X60Qx_718;
                                  {
                                    NU64 xX60Qh_1591 = ((NU64)xs_30[i_343]);
                                    {
                                      X60Qx_718 = ((NI16)xX60Qh_1591);
                                      returnLabelX60Qh_1593: ;}}
                                  outs_99[k_343] = X60Qx_718;
                                  i_343 = ((NI64)(i_343 + si_343));
                                  j_343 = ((NI64)(j_343 + sj_343));
                                  k_343 = ((NI64)(k_343 + IL64(1)));}
                                if (!(k_343 < last_343)) break;}}
                            ;
                            XC2QXB4Qlx_191: ;}
                          X60Qx_717 = nextRun_0_bufycwoyy1(w_10);
                          if (!(X60Qx_717)) break;}}
                      ;
                      XC2QXB4Qlx_189: ;}}
                  XC2QXB4Qce_180: ;}
                XC2QXB4Qce_171: ;}
              XC2QXB4Qce_162: ;}}
          break;
          case IL64(3):
          {
            {
              NI32* outs_100;
              {
                {
                  outs_100 = (*(&(*o_10).d_00.i32_0)).first_0;
                  returnLabelX60Qh_1596: ;}}
              NI64 outlen_100;
              {
                {
                  outlen_100 = (*(&(*o_10).d_00.i32_0)).count_0;
                  returnLabelX60Qh_1599: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_6 = checkWalk_0_bufycwoyy1((&(*w_10)), xlen_29, ylen_29, outlen_100);
              if  (X60QcanRaise_6) {
                return X60QcanRaise_6;}
              ;
              if  ((!((*w_10).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_195;}
              ;
              XC2QXB4Qcz_196: ;
              if  ((!((*w_10).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_195;}
              ;
              XC2QXB4Qct_193: ;
              {
                {
                  NI64 k_344 = IL64(0);
                  NB8 X60Qx_719 = nextRun_0_bufycwoyy1(w_10);
                  if  (X60Qx_719) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_344 = (*w_10).i_0;
                        NI64 j_344 = (*w_10).j_0;
                        NI64 si_344 = IL64(1);
                        NI64 sj_344 = IL64(1);
                        NI64 last_344 = ((NI64)(k_344 + (*w_10).n_0));
                        if  (k_344 < last_344) {
                          while  (NIM_TRUE) {
                            {
                              NI32 X60Qx_720;
                              {
                                NU64 xX60Qh_1600 = ((NU64)xs_30[i_344]);
                                {
                                  X60Qx_720 = ((NI32)xX60Qh_1600);
                                  returnLabelX60Qh_1602: ;}}
                              outs_100[k_344] = X60Qx_720;
                              i_344 = ((NI64)(i_344 + si_344));
                              j_344 = ((NI64)(j_344 + sj_344));
                              k_344 = ((NI64)(k_344 + IL64(1)));}
                            if (!(k_344 < last_344)) break;}}
                        ;
                        XC2QXB4Qlx_200: ;}
                      X60Qx_719 = nextRun_0_bufycwoyy1(w_10);
                      if (!(X60Qx_719)) break;}}
                  ;
                  XC2QXB4Qlx_198: ;}}
              goto XC2QXB4Qce_194;
              XC2QXB4Qcl_195: ;
              {
                if  ((!((*w_10).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_204;}
                ;
                XC2QXB4Qcz_205: ;
                if  ((!((*w_10).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_204;}
                ;
                XC2QXB4Qct_202: ;
                {
                  {
                    NI64 k_345 = IL64(0);
                    NB8 X60Qx_721 = nextRun_0_bufycwoyy1(w_10);
                    if  (X60Qx_721) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_345 = (*w_10).i_0;
                          NI64 j_345 = (*w_10).j_0;
                          NI64 si_345 = IL64(1);
                          NI64 sj_345 = IL64(0);
                          NI64 last_345 = ((NI64)(k_345 + (*w_10).n_0));
                          if  (k_345 < last_345) {
                            while  (NIM_TRUE) {
                              {
                                NI32 X60Qx_722;
                                {
                                  NU64 xX60Qh_1603 = ((NU64)xs_30[i_345]);
                                  {
                                    X60Qx_722 = ((NI32)xX60Qh_1603);
                                    returnLabelX60Qh_1605: ;}}
                                outs_100[k_345] = X60Qx_722;
                                i_345 = ((NI64)(i_345 + si_345));
                                j_345 = ((NI64)(j_345 + sj_345));
                                k_345 = ((NI64)(k_345 + IL64(1)));}
                              if (!(k_345 < last_345)) break;}}
                          ;
                          XC2QXB4Qlx_209: ;}
                        X60Qx_721 = nextRun_0_bufycwoyy1(w_10);
                        if (!(X60Qx_721)) break;}}
                    ;
                    XC2QXB4Qlx_207: ;}}
                goto XC2QXB4Qce_203;
                XC2QXB4Qcl_204: ;
                {
                  if  ((!((*w_10).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_213;}
                  ;
                  XC2QXB4Qcz_214: ;
                  if  ((!((*w_10).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_213;}
                  ;
                  XC2QXB4Qct_211: ;
                  {
                    {
                      NI64 k_346 = IL64(0);
                      NB8 X60Qx_723 = nextRun_0_bufycwoyy1(w_10);
                      if  (X60Qx_723) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_346 = (*w_10).i_0;
                            NI64 j_346 = (*w_10).j_0;
                            NI64 si_346 = IL64(0);
                            NI64 sj_346 = IL64(1);
                            NI64 last_346 = ((NI64)(k_346 + (*w_10).n_0));
                            if  (k_346 < last_346) {
                              while  (NIM_TRUE) {
                                {
                                  NI32 X60Qx_724;
                                  {
                                    NU64 xX60Qh_1606 = ((NU64)xs_30[i_346]);
                                    {
                                      X60Qx_724 = ((NI32)xX60Qh_1606);
                                      returnLabelX60Qh_1608: ;}}
                                  outs_100[k_346] = X60Qx_724;
                                  i_346 = ((NI64)(i_346 + si_346));
                                  j_346 = ((NI64)(j_346 + sj_346));
                                  k_346 = ((NI64)(k_346 + IL64(1)));}
                                if (!(k_346 < last_346)) break;}}
                            ;
                            XC2QXB4Qlx_218: ;}
                          X60Qx_723 = nextRun_0_bufycwoyy1(w_10);
                          if (!(X60Qx_723)) break;}}
                      ;
                      XC2QXB4Qlx_216: ;}}
                  goto XC2QXB4Qce_212;
                  XC2QXB4Qcl_213: ;
                  {
                    {
                      NI64 k_347 = IL64(0);
                      NB8 X60Qx_725 = nextRun_0_bufycwoyy1(w_10);
                      if  (X60Qx_725) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_347 = (*w_10).i_0;
                            NI64 j_347 = (*w_10).j_0;
                            NI64 si_347 = (*w_10).si_0;
                            NI64 sj_347 = (*w_10).sj_0;
                            NI64 last_347 = ((NI64)(k_347 + (*w_10).n_0));
                            if  (k_347 < last_347) {
                              while  (NIM_TRUE) {
                                {
                                  NI32 X60Qx_726;
                                  {
                                    NU64 xX60Qh_1609 = ((NU64)xs_30[i_347]);
                                    {
                                      X60Qx_726 = ((NI32)xX60Qh_1609);
                                      returnLabelX60Qh_1611: ;}}
                                  outs_100[k_347] = X60Qx_726;
                                  i_347 = ((NI64)(i_347 + si_347));
                                  j_347 = ((NI64)(j_347 + sj_347));
                                  k_347 = ((NI64)(k_347 + IL64(1)));}
                                if (!(k_347 < last_347)) break;}}
                            ;
                            XC2QXB4Qlx_223: ;}
                          X60Qx_725 = nextRun_0_bufycwoyy1(w_10);
                          if (!(X60Qx_725)) break;}}
                      ;
                      XC2QXB4Qlx_221: ;}}
                  XC2QXB4Qce_212: ;}
                XC2QXB4Qce_203: ;}
              XC2QXB4Qce_194: ;}}
          break;
          case IL64(4):
          {
            {
              NI64* outs_101;
              {
                {
                  outs_101 = (*(&(*o_10).d_00.i64_0)).first_0;
                  returnLabelX60Qh_1614: ;}}
              NI64 outlen_101;
              {
                {
                  outlen_101 = (*(&(*o_10).d_00.i64_0)).count_0;
                  returnLabelX60Qh_1617: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_7 = checkWalk_0_bufycwoyy1((&(*w_10)), xlen_29, ylen_29, outlen_101);
              if  (X60QcanRaise_7) {
                return X60QcanRaise_7;}
              ;
              if  ((!((*w_10).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_227;}
              ;
              XC2QXB4Qcz_228: ;
              if  ((!((*w_10).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_227;}
              ;
              XC2QXB4Qct_225: ;
              {
                {
                  NI64 k_348 = IL64(0);
                  NB8 X60Qx_727 = nextRun_0_bufycwoyy1(w_10);
                  if  (X60Qx_727) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_348 = (*w_10).i_0;
                        NI64 j_348 = (*w_10).j_0;
                        NI64 si_348 = IL64(1);
                        NI64 sj_348 = IL64(1);
                        NI64 last_348 = ((NI64)(k_348 + (*w_10).n_0));
                        if  (k_348 < last_348) {
                          while  (NIM_TRUE) {
                            {
                              NI64 X60Qx_728;
                              {
                                NU64 xX60Qh_1618 = ((NU64)xs_30[i_348]);
                                {
                                  X60Qx_728 = ((NI64)xX60Qh_1618);
                                  returnLabelX60Qh_1620: ;}}
                              outs_101[k_348] = X60Qx_728;
                              i_348 = ((NI64)(i_348 + si_348));
                              j_348 = ((NI64)(j_348 + sj_348));
                              k_348 = ((NI64)(k_348 + IL64(1)));}
                            if (!(k_348 < last_348)) break;}}
                        ;
                        XC2QXB4Qlx_232: ;}
                      X60Qx_727 = nextRun_0_bufycwoyy1(w_10);
                      if (!(X60Qx_727)) break;}}
                  ;
                  XC2QXB4Qlx_230: ;}}
              goto XC2QXB4Qce_226;
              XC2QXB4Qcl_227: ;
              {
                if  ((!((*w_10).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_236;}
                ;
                XC2QXB4Qcz_237: ;
                if  ((!((*w_10).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_236;}
                ;
                XC2QXB4Qct_234: ;
                {
                  {
                    NI64 k_349 = IL64(0);
                    NB8 X60Qx_729 = nextRun_0_bufycwoyy1(w_10);
                    if  (X60Qx_729) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_349 = (*w_10).i_0;
                          NI64 j_349 = (*w_10).j_0;
                          NI64 si_349 = IL64(1);
                          NI64 sj_349 = IL64(0);
                          NI64 last_349 = ((NI64)(k_349 + (*w_10).n_0));
                          if  (k_349 < last_349) {
                            while  (NIM_TRUE) {
                              {
                                NI64 X60Qx_730;
                                {
                                  NU64 xX60Qh_1621 = ((NU64)xs_30[i_349]);
                                  {
                                    X60Qx_730 = ((NI64)xX60Qh_1621);
                                    returnLabelX60Qh_1623: ;}}
                                outs_101[k_349] = X60Qx_730;
                                i_349 = ((NI64)(i_349 + si_349));
                                j_349 = ((NI64)(j_349 + sj_349));
                                k_349 = ((NI64)(k_349 + IL64(1)));}
                              if (!(k_349 < last_349)) break;}}
                          ;
                          XC2QXB4Qlx_241: ;}
                        X60Qx_729 = nextRun_0_bufycwoyy1(w_10);
                        if (!(X60Qx_729)) break;}}
                    ;
                    XC2QXB4Qlx_239: ;}}
                goto XC2QXB4Qce_235;
                XC2QXB4Qcl_236: ;
                {
                  if  ((!((*w_10).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_245;}
                  ;
                  XC2QXB4Qcz_246: ;
                  if  ((!((*w_10).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_245;}
                  ;
                  XC2QXB4Qct_243: ;
                  {
                    {
                      NI64 k_350 = IL64(0);
                      NB8 X60Qx_731 = nextRun_0_bufycwoyy1(w_10);
                      if  (X60Qx_731) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_350 = (*w_10).i_0;
                            NI64 j_350 = (*w_10).j_0;
                            NI64 si_350 = IL64(0);
                            NI64 sj_350 = IL64(1);
                            NI64 last_350 = ((NI64)(k_350 + (*w_10).n_0));
                            if  (k_350 < last_350) {
                              while  (NIM_TRUE) {
                                {
                                  NI64 X60Qx_732;
                                  {
                                    NU64 xX60Qh_1624 = ((NU64)xs_30[i_350]);
                                    {
                                      X60Qx_732 = ((NI64)xX60Qh_1624);
                                      returnLabelX60Qh_1626: ;}}
                                  outs_101[k_350] = X60Qx_732;
                                  i_350 = ((NI64)(i_350 + si_350));
                                  j_350 = ((NI64)(j_350 + sj_350));
                                  k_350 = ((NI64)(k_350 + IL64(1)));}
                                if (!(k_350 < last_350)) break;}}
                            ;
                            XC2QXB4Qlx_250: ;}
                          X60Qx_731 = nextRun_0_bufycwoyy1(w_10);
                          if (!(X60Qx_731)) break;}}
                      ;
                      XC2QXB4Qlx_248: ;}}
                  goto XC2QXB4Qce_244;
                  XC2QXB4Qcl_245: ;
                  {
                    {
                      NI64 k_351 = IL64(0);
                      NB8 X60Qx_733 = nextRun_0_bufycwoyy1(w_10);
                      if  (X60Qx_733) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_351 = (*w_10).i_0;
                            NI64 j_351 = (*w_10).j_0;
                            NI64 si_351 = (*w_10).si_0;
                            NI64 sj_351 = (*w_10).sj_0;
                            NI64 last_351 = ((NI64)(k_351 + (*w_10).n_0));
                            if  (k_351 < last_351) {
                              while  (NIM_TRUE) {
                                {
                                  NI64 X60Qx_734;
                                  {
                                    NU64 xX60Qh_1627 = ((NU64)xs_30[i_351]);
                                    {
                                      X60Qx_734 = ((NI64)xX60Qh_1627);
                                      returnLabelX60Qh_1629: ;}}
                                  outs_101[k_351] = X60Qx_734;
                                  i_351 = ((NI64)(i_351 + si_351));
                                  j_351 = ((NI64)(j_351 + sj_351));
                                  k_351 = ((NI64)(k_351 + IL64(1)));}
                                if (!(k_351 < last_351)) break;}}
                            ;
                            XC2QXB4Qlx_255: ;}
                          X60Qx_733 = nextRun_0_bufycwoyy1(w_10);
                          if (!(X60Qx_733)) break;}}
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
    case IL64(7):
    {
      {
        NU32* xs_31;
        {
          {
            xs_31 = (*(&(*x_10).d_00.u32_0)).first_0;
            returnLabelX60Qh_1632: ;}}
        NU32* ys_30;
        {
          {
            ys_30 = (*(&(*x_10).d_00.u32_0)).first_0;
            returnLabelX60Qh_1635: ;}}
        NU32* os_22;
        {
          {
            os_22 = (*(&(*x_10).d_00.u32_0)).first_0;
            returnLabelX60Qh_1638: ;}}
        NI64 xlen_30;
        {
          {
            xlen_30 = (*(&(*x_10).d_00.u32_0)).count_0;
            returnLabelX60Qh_1641: ;}}
        NI64 ylen_30;
        {
          {
            ylen_30 = (*(&(*x_10).d_00.u32_0)).count_0;
            returnLabelX60Qh_1644: ;}}
        NI64 olen_30;
        {
          {
            olen_30 = (*(&(*x_10).d_00.u32_0)).count_0;
            returnLabelX60Qh_1647: ;}}
        switch ((*o_10).d_00.dtype_0){
          case IL64(1):
          {
            {
              NI8* outs_102;
              {
                {
                  outs_102 = (*(&(*o_10).d_00.i8_0)).first_0;
                  returnLabelX60Qh_1650: ;}}
              NI64 outlen_102;
              {
                {
                  outlen_102 = (*(&(*o_10).d_00.i8_0)).count_0;
                  returnLabelX60Qh_1653: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_8 = checkWalk_0_bufycwoyy1((&(*w_10)), xlen_30, ylen_30, outlen_102);
              if  (X60QcanRaise_8) {
                return X60QcanRaise_8;}
              ;
              if  ((!((*w_10).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_259;}
              ;
              XC2QXB4Qcz_260: ;
              if  ((!((*w_10).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_259;}
              ;
              XC2QXB4Qct_257: ;
              {
                {
                  NI64 k_352 = IL64(0);
                  NB8 X60Qx_735 = nextRun_0_bufycwoyy1(w_10);
                  if  (X60Qx_735) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_352 = (*w_10).i_0;
                        NI64 j_352 = (*w_10).j_0;
                        NI64 si_352 = IL64(1);
                        NI64 sj_352 = IL64(1);
                        NI64 last_352 = ((NI64)(k_352 + (*w_10).n_0));
                        if  (k_352 < last_352) {
                          while  (NIM_TRUE) {
                            {
                              NI8 X60Qx_736;
                              {
                                NU64 xX60Qh_1654 = ((NU64)xs_31[i_352]);
                                {
                                  X60Qx_736 = ((NI8)xX60Qh_1654);
                                  returnLabelX60Qh_1656: ;}}
                              outs_102[k_352] = X60Qx_736;
                              i_352 = ((NI64)(i_352 + si_352));
                              j_352 = ((NI64)(j_352 + sj_352));
                              k_352 = ((NI64)(k_352 + IL64(1)));}
                            if (!(k_352 < last_352)) break;}}
                        ;
                        XC2QXB4Qlx_264: ;}
                      X60Qx_735 = nextRun_0_bufycwoyy1(w_10);
                      if (!(X60Qx_735)) break;}}
                  ;
                  XC2QXB4Qlx_262: ;}}
              goto XC2QXB4Qce_258;
              XC2QXB4Qcl_259: ;
              {
                if  ((!((*w_10).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_268;}
                ;
                XC2QXB4Qcz_269: ;
                if  ((!((*w_10).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_268;}
                ;
                XC2QXB4Qct_266: ;
                {
                  {
                    NI64 k_353 = IL64(0);
                    NB8 X60Qx_737 = nextRun_0_bufycwoyy1(w_10);
                    if  (X60Qx_737) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_353 = (*w_10).i_0;
                          NI64 j_353 = (*w_10).j_0;
                          NI64 si_353 = IL64(1);
                          NI64 sj_353 = IL64(0);
                          NI64 last_353 = ((NI64)(k_353 + (*w_10).n_0));
                          if  (k_353 < last_353) {
                            while  (NIM_TRUE) {
                              {
                                NI8 X60Qx_738;
                                {
                                  NU64 xX60Qh_1657 = ((NU64)xs_31[i_353]);
                                  {
                                    X60Qx_738 = ((NI8)xX60Qh_1657);
                                    returnLabelX60Qh_1659: ;}}
                                outs_102[k_353] = X60Qx_738;
                                i_353 = ((NI64)(i_353 + si_353));
                                j_353 = ((NI64)(j_353 + sj_353));
                                k_353 = ((NI64)(k_353 + IL64(1)));}
                              if (!(k_353 < last_353)) break;}}
                          ;
                          XC2QXB4Qlx_273: ;}
                        X60Qx_737 = nextRun_0_bufycwoyy1(w_10);
                        if (!(X60Qx_737)) break;}}
                    ;
                    XC2QXB4Qlx_271: ;}}
                goto XC2QXB4Qce_267;
                XC2QXB4Qcl_268: ;
                {
                  if  ((!((*w_10).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_277;}
                  ;
                  XC2QXB4Qcz_278: ;
                  if  ((!((*w_10).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_277;}
                  ;
                  XC2QXB4Qct_275: ;
                  {
                    {
                      NI64 k_354 = IL64(0);
                      NB8 X60Qx_739 = nextRun_0_bufycwoyy1(w_10);
                      if  (X60Qx_739) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_354 = (*w_10).i_0;
                            NI64 j_354 = (*w_10).j_0;
                            NI64 si_354 = IL64(0);
                            NI64 sj_354 = IL64(1);
                            NI64 last_354 = ((NI64)(k_354 + (*w_10).n_0));
                            if  (k_354 < last_354) {
                              while  (NIM_TRUE) {
                                {
                                  NI8 X60Qx_740;
                                  {
                                    NU64 xX60Qh_1660 = ((NU64)xs_31[i_354]);
                                    {
                                      X60Qx_740 = ((NI8)xX60Qh_1660);
                                      returnLabelX60Qh_1662: ;}}
                                  outs_102[k_354] = X60Qx_740;
                                  i_354 = ((NI64)(i_354 + si_354));
                                  j_354 = ((NI64)(j_354 + sj_354));
                                  k_354 = ((NI64)(k_354 + IL64(1)));}
                                if (!(k_354 < last_354)) break;}}
                            ;
                            XC2QXB4Qlx_282: ;}
                          X60Qx_739 = nextRun_0_bufycwoyy1(w_10);
                          if (!(X60Qx_739)) break;}}
                      ;
                      XC2QXB4Qlx_280: ;}}
                  goto XC2QXB4Qce_276;
                  XC2QXB4Qcl_277: ;
                  {
                    {
                      NI64 k_355 = IL64(0);
                      NB8 X60Qx_741 = nextRun_0_bufycwoyy1(w_10);
                      if  (X60Qx_741) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_355 = (*w_10).i_0;
                            NI64 j_355 = (*w_10).j_0;
                            NI64 si_355 = (*w_10).si_0;
                            NI64 sj_355 = (*w_10).sj_0;
                            NI64 last_355 = ((NI64)(k_355 + (*w_10).n_0));
                            if  (k_355 < last_355) {
                              while  (NIM_TRUE) {
                                {
                                  NI8 X60Qx_742;
                                  {
                                    NU64 xX60Qh_1663 = ((NU64)xs_31[i_355]);
                                    {
                                      X60Qx_742 = ((NI8)xX60Qh_1663);
                                      returnLabelX60Qh_1665: ;}}
                                  outs_102[k_355] = X60Qx_742;
                                  i_355 = ((NI64)(i_355 + si_355));
                                  j_355 = ((NI64)(j_355 + sj_355));
                                  k_355 = ((NI64)(k_355 + IL64(1)));}
                                if (!(k_355 < last_355)) break;}}
                            ;
                            XC2QXB4Qlx_287: ;}
                          X60Qx_741 = nextRun_0_bufycwoyy1(w_10);
                          if (!(X60Qx_741)) break;}}
                      ;
                      XC2QXB4Qlx_285: ;}}
                  XC2QXB4Qce_276: ;}
                XC2QXB4Qce_267: ;}
              XC2QXB4Qce_258: ;}}
          break;
          case IL64(2):
          {
            {
              NI16* outs_103;
              {
                {
                  outs_103 = (*(&(*o_10).d_00.i16_0)).first_0;
                  returnLabelX60Qh_1668: ;}}
              NI64 outlen_103;
              {
                {
                  outlen_103 = (*(&(*o_10).d_00.i16_0)).count_0;
                  returnLabelX60Qh_1671: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_9 = checkWalk_0_bufycwoyy1((&(*w_10)), xlen_30, ylen_30, outlen_103);
              if  (X60QcanRaise_9) {
                return X60QcanRaise_9;}
              ;
              if  ((!((*w_10).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_291;}
              ;
              XC2QXB4Qcz_292: ;
              if  ((!((*w_10).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_291;}
              ;
              XC2QXB4Qct_289: ;
              {
                {
                  NI64 k_356 = IL64(0);
                  NB8 X60Qx_743 = nextRun_0_bufycwoyy1(w_10);
                  if  (X60Qx_743) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_356 = (*w_10).i_0;
                        NI64 j_356 = (*w_10).j_0;
                        NI64 si_356 = IL64(1);
                        NI64 sj_356 = IL64(1);
                        NI64 last_356 = ((NI64)(k_356 + (*w_10).n_0));
                        if  (k_356 < last_356) {
                          while  (NIM_TRUE) {
                            {
                              NI16 X60Qx_744;
                              {
                                NU64 xX60Qh_1672 = ((NU64)xs_31[i_356]);
                                {
                                  X60Qx_744 = ((NI16)xX60Qh_1672);
                                  returnLabelX60Qh_1674: ;}}
                              outs_103[k_356] = X60Qx_744;
                              i_356 = ((NI64)(i_356 + si_356));
                              j_356 = ((NI64)(j_356 + sj_356));
                              k_356 = ((NI64)(k_356 + IL64(1)));}
                            if (!(k_356 < last_356)) break;}}
                        ;
                        XC2QXB4Qlx_296: ;}
                      X60Qx_743 = nextRun_0_bufycwoyy1(w_10);
                      if (!(X60Qx_743)) break;}}
                  ;
                  XC2QXB4Qlx_294: ;}}
              goto XC2QXB4Qce_290;
              XC2QXB4Qcl_291: ;
              {
                if  ((!((*w_10).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_300;}
                ;
                XC2QXB4Qcz_301: ;
                if  ((!((*w_10).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_300;}
                ;
                XC2QXB4Qct_298: ;
                {
                  {
                    NI64 k_357 = IL64(0);
                    NB8 X60Qx_745 = nextRun_0_bufycwoyy1(w_10);
                    if  (X60Qx_745) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_357 = (*w_10).i_0;
                          NI64 j_357 = (*w_10).j_0;
                          NI64 si_357 = IL64(1);
                          NI64 sj_357 = IL64(0);
                          NI64 last_357 = ((NI64)(k_357 + (*w_10).n_0));
                          if  (k_357 < last_357) {
                            while  (NIM_TRUE) {
                              {
                                NI16 X60Qx_746;
                                {
                                  NU64 xX60Qh_1675 = ((NU64)xs_31[i_357]);
                                  {
                                    X60Qx_746 = ((NI16)xX60Qh_1675);
                                    returnLabelX60Qh_1677: ;}}
                                outs_103[k_357] = X60Qx_746;
                                i_357 = ((NI64)(i_357 + si_357));
                                j_357 = ((NI64)(j_357 + sj_357));
                                k_357 = ((NI64)(k_357 + IL64(1)));}
                              if (!(k_357 < last_357)) break;}}
                          ;
                          XC2QXB4Qlx_305: ;}
                        X60Qx_745 = nextRun_0_bufycwoyy1(w_10);
                        if (!(X60Qx_745)) break;}}
                    ;
                    XC2QXB4Qlx_303: ;}}
                goto XC2QXB4Qce_299;
                XC2QXB4Qcl_300: ;
                {
                  if  ((!((*w_10).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_309;}
                  ;
                  XC2QXB4Qcz_310: ;
                  if  ((!((*w_10).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_309;}
                  ;
                  XC2QXB4Qct_307: ;
                  {
                    {
                      NI64 k_358 = IL64(0);
                      NB8 X60Qx_747 = nextRun_0_bufycwoyy1(w_10);
                      if  (X60Qx_747) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_358 = (*w_10).i_0;
                            NI64 j_358 = (*w_10).j_0;
                            NI64 si_358 = IL64(0);
                            NI64 sj_358 = IL64(1);
                            NI64 last_358 = ((NI64)(k_358 + (*w_10).n_0));
                            if  (k_358 < last_358) {
                              while  (NIM_TRUE) {
                                {
                                  NI16 X60Qx_748;
                                  {
                                    NU64 xX60Qh_1678 = ((NU64)xs_31[i_358]);
                                    {
                                      X60Qx_748 = ((NI16)xX60Qh_1678);
                                      returnLabelX60Qh_1680: ;}}
                                  outs_103[k_358] = X60Qx_748;
                                  i_358 = ((NI64)(i_358 + si_358));
                                  j_358 = ((NI64)(j_358 + sj_358));
                                  k_358 = ((NI64)(k_358 + IL64(1)));}
                                if (!(k_358 < last_358)) break;}}
                            ;
                            XC2QXB4Qlx_314: ;}
                          X60Qx_747 = nextRun_0_bufycwoyy1(w_10);
                          if (!(X60Qx_747)) break;}}
                      ;
                      XC2QXB4Qlx_312: ;}}
                  goto XC2QXB4Qce_308;
                  XC2QXB4Qcl_309: ;
                  {
                    {
                      NI64 k_359 = IL64(0);
                      NB8 X60Qx_749 = nextRun_0_bufycwoyy1(w_10);
                      if  (X60Qx_749) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_359 = (*w_10).i_0;
                            NI64 j_359 = (*w_10).j_0;
                            NI64 si_359 = (*w_10).si_0;
                            NI64 sj_359 = (*w_10).sj_0;
                            NI64 last_359 = ((NI64)(k_359 + (*w_10).n_0));
                            if  (k_359 < last_359) {
                              while  (NIM_TRUE) {
                                {
                                  NI16 X60Qx_750;
                                  {
                                    NU64 xX60Qh_1681 = ((NU64)xs_31[i_359]);
                                    {
                                      X60Qx_750 = ((NI16)xX60Qh_1681);
                                      returnLabelX60Qh_1683: ;}}
                                  outs_103[k_359] = X60Qx_750;
                                  i_359 = ((NI64)(i_359 + si_359));
                                  j_359 = ((NI64)(j_359 + sj_359));
                                  k_359 = ((NI64)(k_359 + IL64(1)));}
                                if (!(k_359 < last_359)) break;}}
                            ;
                            XC2QXB4Qlx_319: ;}
                          X60Qx_749 = nextRun_0_bufycwoyy1(w_10);
                          if (!(X60Qx_749)) break;}}
                      ;
                      XC2QXB4Qlx_317: ;}}
                  XC2QXB4Qce_308: ;}
                XC2QXB4Qce_299: ;}
              XC2QXB4Qce_290: ;}}
          break;
          case IL64(3):
          {
            {
              NI32* outs_104;
              {
                {
                  outs_104 = (*(&(*o_10).d_00.i32_0)).first_0;
                  returnLabelX60Qh_1686: ;}}
              NI64 outlen_104;
              {
                {
                  outlen_104 = (*(&(*o_10).d_00.i32_0)).count_0;
                  returnLabelX60Qh_1689: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_10 = checkWalk_0_bufycwoyy1((&(*w_10)), xlen_30, ylen_30, outlen_104);
              if  (X60QcanRaise_10) {
                return X60QcanRaise_10;}
              ;
              if  ((!((*w_10).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_323;}
              ;
              XC2QXB4Qcz_324: ;
              if  ((!((*w_10).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_323;}
              ;
              XC2QXB4Qct_321: ;
              {
                {
                  NI64 k_360 = IL64(0);
                  NB8 X60Qx_751 = nextRun_0_bufycwoyy1(w_10);
                  if  (X60Qx_751) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_360 = (*w_10).i_0;
                        NI64 j_360 = (*w_10).j_0;
                        NI64 si_360 = IL64(1);
                        NI64 sj_360 = IL64(1);
                        NI64 last_360 = ((NI64)(k_360 + (*w_10).n_0));
                        if  (k_360 < last_360) {
                          while  (NIM_TRUE) {
                            {
                              NI32 X60Qx_752;
                              {
                                NU64 xX60Qh_1690 = ((NU64)xs_31[i_360]);
                                {
                                  X60Qx_752 = ((NI32)xX60Qh_1690);
                                  returnLabelX60Qh_1692: ;}}
                              outs_104[k_360] = X60Qx_752;
                              i_360 = ((NI64)(i_360 + si_360));
                              j_360 = ((NI64)(j_360 + sj_360));
                              k_360 = ((NI64)(k_360 + IL64(1)));}
                            if (!(k_360 < last_360)) break;}}
                        ;
                        XC2QXB4Qlx_328: ;}
                      X60Qx_751 = nextRun_0_bufycwoyy1(w_10);
                      if (!(X60Qx_751)) break;}}
                  ;
                  XC2QXB4Qlx_326: ;}}
              goto XC2QXB4Qce_322;
              XC2QXB4Qcl_323: ;
              {
                if  ((!((*w_10).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_332;}
                ;
                XC2QXB4Qcz_333: ;
                if  ((!((*w_10).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_332;}
                ;
                XC2QXB4Qct_330: ;
                {
                  {
                    NI64 k_361 = IL64(0);
                    NB8 X60Qx_753 = nextRun_0_bufycwoyy1(w_10);
                    if  (X60Qx_753) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_361 = (*w_10).i_0;
                          NI64 j_361 = (*w_10).j_0;
                          NI64 si_361 = IL64(1);
                          NI64 sj_361 = IL64(0);
                          NI64 last_361 = ((NI64)(k_361 + (*w_10).n_0));
                          if  (k_361 < last_361) {
                            while  (NIM_TRUE) {
                              {
                                NI32 X60Qx_754;
                                {
                                  NU64 xX60Qh_1693 = ((NU64)xs_31[i_361]);
                                  {
                                    X60Qx_754 = ((NI32)xX60Qh_1693);
                                    returnLabelX60Qh_1695: ;}}
                                outs_104[k_361] = X60Qx_754;
                                i_361 = ((NI64)(i_361 + si_361));
                                j_361 = ((NI64)(j_361 + sj_361));
                                k_361 = ((NI64)(k_361 + IL64(1)));}
                              if (!(k_361 < last_361)) break;}}
                          ;
                          XC2QXB4Qlx_337: ;}
                        X60Qx_753 = nextRun_0_bufycwoyy1(w_10);
                        if (!(X60Qx_753)) break;}}
                    ;
                    XC2QXB4Qlx_335: ;}}
                goto XC2QXB4Qce_331;
                XC2QXB4Qcl_332: ;
                {
                  if  ((!((*w_10).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_341;}
                  ;
                  XC2QXB4Qcz_342: ;
                  if  ((!((*w_10).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_341;}
                  ;
                  XC2QXB4Qct_339: ;
                  {
                    {
                      NI64 k_362 = IL64(0);
                      NB8 X60Qx_755 = nextRun_0_bufycwoyy1(w_10);
                      if  (X60Qx_755) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_362 = (*w_10).i_0;
                            NI64 j_362 = (*w_10).j_0;
                            NI64 si_362 = IL64(0);
                            NI64 sj_362 = IL64(1);
                            NI64 last_362 = ((NI64)(k_362 + (*w_10).n_0));
                            if  (k_362 < last_362) {
                              while  (NIM_TRUE) {
                                {
                                  NI32 X60Qx_756;
                                  {
                                    NU64 xX60Qh_1696 = ((NU64)xs_31[i_362]);
                                    {
                                      X60Qx_756 = ((NI32)xX60Qh_1696);
                                      returnLabelX60Qh_1698: ;}}
                                  outs_104[k_362] = X60Qx_756;
                                  i_362 = ((NI64)(i_362 + si_362));
                                  j_362 = ((NI64)(j_362 + sj_362));
                                  k_362 = ((NI64)(k_362 + IL64(1)));}
                                if (!(k_362 < last_362)) break;}}
                            ;
                            XC2QXB4Qlx_346: ;}
                          X60Qx_755 = nextRun_0_bufycwoyy1(w_10);
                          if (!(X60Qx_755)) break;}}
                      ;
                      XC2QXB4Qlx_344: ;}}
                  goto XC2QXB4Qce_340;
                  XC2QXB4Qcl_341: ;
                  {
                    {
                      NI64 k_363 = IL64(0);
                      NB8 X60Qx_757 = nextRun_0_bufycwoyy1(w_10);
                      if  (X60Qx_757) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_363 = (*w_10).i_0;
                            NI64 j_363 = (*w_10).j_0;
                            NI64 si_363 = (*w_10).si_0;
                            NI64 sj_363 = (*w_10).sj_0;
                            NI64 last_363 = ((NI64)(k_363 + (*w_10).n_0));
                            if  (k_363 < last_363) {
                              while  (NIM_TRUE) {
                                {
                                  NI32 X60Qx_758;
                                  {
                                    NU64 xX60Qh_1699 = ((NU64)xs_31[i_363]);
                                    {
                                      X60Qx_758 = ((NI32)xX60Qh_1699);
                                      returnLabelX60Qh_1701: ;}}
                                  outs_104[k_363] = X60Qx_758;
                                  i_363 = ((NI64)(i_363 + si_363));
                                  j_363 = ((NI64)(j_363 + sj_363));
                                  k_363 = ((NI64)(k_363 + IL64(1)));}
                                if (!(k_363 < last_363)) break;}}
                            ;
                            XC2QXB4Qlx_351: ;}
                          X60Qx_757 = nextRun_0_bufycwoyy1(w_10);
                          if (!(X60Qx_757)) break;}}
                      ;
                      XC2QXB4Qlx_349: ;}}
                  XC2QXB4Qce_340: ;}
                XC2QXB4Qce_331: ;}
              XC2QXB4Qce_322: ;}}
          break;
          case IL64(4):
          {
            {
              NI64* outs_105;
              {
                {
                  outs_105 = (*(&(*o_10).d_00.i64_0)).first_0;
                  returnLabelX60Qh_1704: ;}}
              NI64 outlen_105;
              {
                {
                  outlen_105 = (*(&(*o_10).d_00.i64_0)).count_0;
                  returnLabelX60Qh_1707: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_11 = checkWalk_0_bufycwoyy1((&(*w_10)), xlen_30, ylen_30, outlen_105);
              if  (X60QcanRaise_11) {
                return X60QcanRaise_11;}
              ;
              if  ((!((*w_10).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_355;}
              ;
              XC2QXB4Qcz_356: ;
              if  ((!((*w_10).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_355;}
              ;
              XC2QXB4Qct_353: ;
              {
                {
                  NI64 k_364 = IL64(0);
                  NB8 X60Qx_759 = nextRun_0_bufycwoyy1(w_10);
                  if  (X60Qx_759) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_364 = (*w_10).i_0;
                        NI64 j_364 = (*w_10).j_0;
                        NI64 si_364 = IL64(1);
                        NI64 sj_364 = IL64(1);
                        NI64 last_364 = ((NI64)(k_364 + (*w_10).n_0));
                        if  (k_364 < last_364) {
                          while  (NIM_TRUE) {
                            {
                              NI64 X60Qx_760;
                              {
                                NU64 xX60Qh_1708 = ((NU64)xs_31[i_364]);
                                {
                                  X60Qx_760 = ((NI64)xX60Qh_1708);
                                  returnLabelX60Qh_1710: ;}}
                              outs_105[k_364] = X60Qx_760;
                              i_364 = ((NI64)(i_364 + si_364));
                              j_364 = ((NI64)(j_364 + sj_364));
                              k_364 = ((NI64)(k_364 + IL64(1)));}
                            if (!(k_364 < last_364)) break;}}
                        ;
                        XC2QXB4Qlx_360: ;}
                      X60Qx_759 = nextRun_0_bufycwoyy1(w_10);
                      if (!(X60Qx_759)) break;}}
                  ;
                  XC2QXB4Qlx_358: ;}}
              goto XC2QXB4Qce_354;
              XC2QXB4Qcl_355: ;
              {
                if  ((!((*w_10).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_364;}
                ;
                XC2QXB4Qcz_365: ;
                if  ((!((*w_10).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_364;}
                ;
                XC2QXB4Qct_362: ;
                {
                  {
                    NI64 k_365 = IL64(0);
                    NB8 X60Qx_761 = nextRun_0_bufycwoyy1(w_10);
                    if  (X60Qx_761) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_365 = (*w_10).i_0;
                          NI64 j_365 = (*w_10).j_0;
                          NI64 si_365 = IL64(1);
                          NI64 sj_365 = IL64(0);
                          NI64 last_365 = ((NI64)(k_365 + (*w_10).n_0));
                          if  (k_365 < last_365) {
                            while  (NIM_TRUE) {
                              {
                                NI64 X60Qx_762;
                                {
                                  NU64 xX60Qh_1711 = ((NU64)xs_31[i_365]);
                                  {
                                    X60Qx_762 = ((NI64)xX60Qh_1711);
                                    returnLabelX60Qh_1713: ;}}
                                outs_105[k_365] = X60Qx_762;
                                i_365 = ((NI64)(i_365 + si_365));
                                j_365 = ((NI64)(j_365 + sj_365));
                                k_365 = ((NI64)(k_365 + IL64(1)));}
                              if (!(k_365 < last_365)) break;}}
                          ;
                          XC2QXB4Qlx_369: ;}
                        X60Qx_761 = nextRun_0_bufycwoyy1(w_10);
                        if (!(X60Qx_761)) break;}}
                    ;
                    XC2QXB4Qlx_367: ;}}
                goto XC2QXB4Qce_363;
                XC2QXB4Qcl_364: ;
                {
                  if  ((!((*w_10).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_373;}
                  ;
                  XC2QXB4Qcz_374: ;
                  if  ((!((*w_10).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_373;}
                  ;
                  XC2QXB4Qct_371: ;
                  {
                    {
                      NI64 k_366 = IL64(0);
                      NB8 X60Qx_763 = nextRun_0_bufycwoyy1(w_10);
                      if  (X60Qx_763) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_366 = (*w_10).i_0;
                            NI64 j_366 = (*w_10).j_0;
                            NI64 si_366 = IL64(0);
                            NI64 sj_366 = IL64(1);
                            NI64 last_366 = ((NI64)(k_366 + (*w_10).n_0));
                            if  (k_366 < last_366) {
                              while  (NIM_TRUE) {
                                {
                                  NI64 X60Qx_764;
                                  {
                                    NU64 xX60Qh_1714 = ((NU64)xs_31[i_366]);
                                    {
                                      X60Qx_764 = ((NI64)xX60Qh_1714);
                                      returnLabelX60Qh_1716: ;}}
                                  outs_105[k_366] = X60Qx_764;
                                  i_366 = ((NI64)(i_366 + si_366));
                                  j_366 = ((NI64)(j_366 + sj_366));
                                  k_366 = ((NI64)(k_366 + IL64(1)));}
                                if (!(k_366 < last_366)) break;}}
                            ;
                            XC2QXB4Qlx_378: ;}
                          X60Qx_763 = nextRun_0_bufycwoyy1(w_10);
                          if (!(X60Qx_763)) break;}}
                      ;
                      XC2QXB4Qlx_376: ;}}
                  goto XC2QXB4Qce_372;
                  XC2QXB4Qcl_373: ;
                  {
                    {
                      NI64 k_367 = IL64(0);
                      NB8 X60Qx_765 = nextRun_0_bufycwoyy1(w_10);
                      if  (X60Qx_765) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_367 = (*w_10).i_0;
                            NI64 j_367 = (*w_10).j_0;
                            NI64 si_367 = (*w_10).si_0;
                            NI64 sj_367 = (*w_10).sj_0;
                            NI64 last_367 = ((NI64)(k_367 + (*w_10).n_0));
                            if  (k_367 < last_367) {
                              while  (NIM_TRUE) {
                                {
                                  NI64 X60Qx_766;
                                  {
                                    NU64 xX60Qh_1717 = ((NU64)xs_31[i_367]);
                                    {
                                      X60Qx_766 = ((NI64)xX60Qh_1717);
                                      returnLabelX60Qh_1719: ;}}
                                  outs_105[k_367] = X60Qx_766;
                                  i_367 = ((NI64)(i_367 + si_367));
                                  j_367 = ((NI64)(j_367 + sj_367));
                                  k_367 = ((NI64)(k_367 + IL64(1)));}
                                if (!(k_367 < last_367)) break;}}
                            ;
                            XC2QXB4Qlx_383: ;}
                          X60Qx_765 = nextRun_0_bufycwoyy1(w_10);
                          if (!(X60Qx_765)) break;}}
                      ;
                      XC2QXB4Qlx_381: ;}}
                  XC2QXB4Qce_372: ;}
                XC2QXB4Qce_363: ;}
              XC2QXB4Qce_354: ;}}
          break;
          default:
          {
            {
              }}
          break;}}}
    break;
    case IL64(8):
    {
      {
        NU64* xs_32;
        {
          {
            xs_32 = (*(&(*x_10).d_00.u64_0)).first_0;
            returnLabelX60Qh_1722: ;}}
        NU64* ys_31;
        {
          {
            ys_31 = (*(&(*x_10).d_00.u64_0)).first_0;
            returnLabelX60Qh_1725: ;}}
        NU64* os_23;
        {
          {
            os_23 = (*(&(*x_10).d_00.u64_0)).first_0;
            returnLabelX60Qh_1728: ;}}
        NI64 xlen_31;
        {
          {
            xlen_31 = (*(&(*x_10).d_00.u64_0)).count_0;
            returnLabelX60Qh_1731: ;}}
        NI64 ylen_31;
        {
          {
            ylen_31 = (*(&(*x_10).d_00.u64_0)).count_0;
            returnLabelX60Qh_1734: ;}}
        NI64 olen_31;
        {
          {
            olen_31 = (*(&(*x_10).d_00.u64_0)).count_0;
            returnLabelX60Qh_1737: ;}}
        switch ((*o_10).d_00.dtype_0){
          case IL64(1):
          {
            {
              NI8* outs_106;
              {
                {
                  outs_106 = (*(&(*o_10).d_00.i8_0)).first_0;
                  returnLabelX60Qh_1740: ;}}
              NI64 outlen_106;
              {
                {
                  outlen_106 = (*(&(*o_10).d_00.i8_0)).count_0;
                  returnLabelX60Qh_1743: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_12 = checkWalk_0_bufycwoyy1((&(*w_10)), xlen_31, ylen_31, outlen_106);
              if  (X60QcanRaise_12) {
                return X60QcanRaise_12;}
              ;
              if  ((!((*w_10).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_387;}
              ;
              XC2QXB4Qcz_388: ;
              if  ((!((*w_10).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_387;}
              ;
              XC2QXB4Qct_385: ;
              {
                {
                  NI64 k_368 = IL64(0);
                  NB8 X60Qx_767 = nextRun_0_bufycwoyy1(w_10);
                  if  (X60Qx_767) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_368 = (*w_10).i_0;
                        NI64 j_368 = (*w_10).j_0;
                        NI64 si_368 = IL64(1);
                        NI64 sj_368 = IL64(1);
                        NI64 last_368 = ((NI64)(k_368 + (*w_10).n_0));
                        if  (k_368 < last_368) {
                          while  (NIM_TRUE) {
                            {
                              NI8 X60Qx_768;
                              {
                                {
                                  X60Qx_768 = ((NI8)xs_32[i_368]);
                                  returnLabelX60Qh_1746: ;}}
                              outs_106[k_368] = X60Qx_768;
                              i_368 = ((NI64)(i_368 + si_368));
                              j_368 = ((NI64)(j_368 + sj_368));
                              k_368 = ((NI64)(k_368 + IL64(1)));}
                            if (!(k_368 < last_368)) break;}}
                        ;
                        XC2QXB4Qlx_392: ;}
                      X60Qx_767 = nextRun_0_bufycwoyy1(w_10);
                      if (!(X60Qx_767)) break;}}
                  ;
                  XC2QXB4Qlx_390: ;}}
              goto XC2QXB4Qce_386;
              XC2QXB4Qcl_387: ;
              {
                if  ((!((*w_10).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_396;}
                ;
                XC2QXB4Qcz_397: ;
                if  ((!((*w_10).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_396;}
                ;
                XC2QXB4Qct_394: ;
                {
                  {
                    NI64 k_369 = IL64(0);
                    NB8 X60Qx_769 = nextRun_0_bufycwoyy1(w_10);
                    if  (X60Qx_769) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_369 = (*w_10).i_0;
                          NI64 j_369 = (*w_10).j_0;
                          NI64 si_369 = IL64(1);
                          NI64 sj_369 = IL64(0);
                          NI64 last_369 = ((NI64)(k_369 + (*w_10).n_0));
                          if  (k_369 < last_369) {
                            while  (NIM_TRUE) {
                              {
                                NI8 X60Qx_770;
                                {
                                  {
                                    X60Qx_770 = ((NI8)xs_32[i_369]);
                                    returnLabelX60Qh_1749: ;}}
                                outs_106[k_369] = X60Qx_770;
                                i_369 = ((NI64)(i_369 + si_369));
                                j_369 = ((NI64)(j_369 + sj_369));
                                k_369 = ((NI64)(k_369 + IL64(1)));}
                              if (!(k_369 < last_369)) break;}}
                          ;
                          XC2QXB4Qlx_401: ;}
                        X60Qx_769 = nextRun_0_bufycwoyy1(w_10);
                        if (!(X60Qx_769)) break;}}
                    ;
                    XC2QXB4Qlx_399: ;}}
                goto XC2QXB4Qce_395;
                XC2QXB4Qcl_396: ;
                {
                  if  ((!((*w_10).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_405;}
                  ;
                  XC2QXB4Qcz_406: ;
                  if  ((!((*w_10).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_405;}
                  ;
                  XC2QXB4Qct_403: ;
                  {
                    {
                      NI64 k_370 = IL64(0);
                      NB8 X60Qx_771 = nextRun_0_bufycwoyy1(w_10);
                      if  (X60Qx_771) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_370 = (*w_10).i_0;
                            NI64 j_370 = (*w_10).j_0;
                            NI64 si_370 = IL64(0);
                            NI64 sj_370 = IL64(1);
                            NI64 last_370 = ((NI64)(k_370 + (*w_10).n_0));
                            if  (k_370 < last_370) {
                              while  (NIM_TRUE) {
                                {
                                  NI8 X60Qx_772;
                                  {
                                    {
                                      X60Qx_772 = ((NI8)xs_32[i_370]);
                                      returnLabelX60Qh_1752: ;}}
                                  outs_106[k_370] = X60Qx_772;
                                  i_370 = ((NI64)(i_370 + si_370));
                                  j_370 = ((NI64)(j_370 + sj_370));
                                  k_370 = ((NI64)(k_370 + IL64(1)));}
                                if (!(k_370 < last_370)) break;}}
                            ;
                            XC2QXB4Qlx_410: ;}
                          X60Qx_771 = nextRun_0_bufycwoyy1(w_10);
                          if (!(X60Qx_771)) break;}}
                      ;
                      XC2QXB4Qlx_408: ;}}
                  goto XC2QXB4Qce_404;
                  XC2QXB4Qcl_405: ;
                  {
                    {
                      NI64 k_371 = IL64(0);
                      NB8 X60Qx_773 = nextRun_0_bufycwoyy1(w_10);
                      if  (X60Qx_773) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_371 = (*w_10).i_0;
                            NI64 j_371 = (*w_10).j_0;
                            NI64 si_371 = (*w_10).si_0;
                            NI64 sj_371 = (*w_10).sj_0;
                            NI64 last_371 = ((NI64)(k_371 + (*w_10).n_0));
                            if  (k_371 < last_371) {
                              while  (NIM_TRUE) {
                                {
                                  NI8 X60Qx_774;
                                  {
                                    {
                                      X60Qx_774 = ((NI8)xs_32[i_371]);
                                      returnLabelX60Qh_1755: ;}}
                                  outs_106[k_371] = X60Qx_774;
                                  i_371 = ((NI64)(i_371 + si_371));
                                  j_371 = ((NI64)(j_371 + sj_371));
                                  k_371 = ((NI64)(k_371 + IL64(1)));}
                                if (!(k_371 < last_371)) break;}}
                            ;
                            XC2QXB4Qlx_415: ;}
                          X60Qx_773 = nextRun_0_bufycwoyy1(w_10);
                          if (!(X60Qx_773)) break;}}
                      ;
                      XC2QXB4Qlx_413: ;}}
                  XC2QXB4Qce_404: ;}
                XC2QXB4Qce_395: ;}
              XC2QXB4Qce_386: ;}}
          break;
          case IL64(2):
          {
            {
              NI16* outs_107;
              {
                {
                  outs_107 = (*(&(*o_10).d_00.i16_0)).first_0;
                  returnLabelX60Qh_1758: ;}}
              NI64 outlen_107;
              {
                {
                  outlen_107 = (*(&(*o_10).d_00.i16_0)).count_0;
                  returnLabelX60Qh_1761: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_13 = checkWalk_0_bufycwoyy1((&(*w_10)), xlen_31, ylen_31, outlen_107);
              if  (X60QcanRaise_13) {
                return X60QcanRaise_13;}
              ;
              if  ((!((*w_10).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_419;}
              ;
              XC2QXB4Qcz_420: ;
              if  ((!((*w_10).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_419;}
              ;
              XC2QXB4Qct_417: ;
              {
                {
                  NI64 k_372 = IL64(0);
                  NB8 X60Qx_775 = nextRun_0_bufycwoyy1(w_10);
                  if  (X60Qx_775) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_372 = (*w_10).i_0;
                        NI64 j_372 = (*w_10).j_0;
                        NI64 si_372 = IL64(1);
                        NI64 sj_372 = IL64(1);
                        NI64 last_372 = ((NI64)(k_372 + (*w_10).n_0));
                        if  (k_372 < last_372) {
                          while  (NIM_TRUE) {
                            {
                              NI16 X60Qx_776;
                              {
                                {
                                  X60Qx_776 = ((NI16)xs_32[i_372]);
                                  returnLabelX60Qh_1764: ;}}
                              outs_107[k_372] = X60Qx_776;
                              i_372 = ((NI64)(i_372 + si_372));
                              j_372 = ((NI64)(j_372 + sj_372));
                              k_372 = ((NI64)(k_372 + IL64(1)));}
                            if (!(k_372 < last_372)) break;}}
                        ;
                        XC2QXB4Qlx_424: ;}
                      X60Qx_775 = nextRun_0_bufycwoyy1(w_10);
                      if (!(X60Qx_775)) break;}}
                  ;
                  XC2QXB4Qlx_422: ;}}
              goto XC2QXB4Qce_418;
              XC2QXB4Qcl_419: ;
              {
                if  ((!((*w_10).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_428;}
                ;
                XC2QXB4Qcz_429: ;
                if  ((!((*w_10).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_428;}
                ;
                XC2QXB4Qct_426: ;
                {
                  {
                    NI64 k_373 = IL64(0);
                    NB8 X60Qx_777 = nextRun_0_bufycwoyy1(w_10);
                    if  (X60Qx_777) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_373 = (*w_10).i_0;
                          NI64 j_373 = (*w_10).j_0;
                          NI64 si_373 = IL64(1);
                          NI64 sj_373 = IL64(0);
                          NI64 last_373 = ((NI64)(k_373 + (*w_10).n_0));
                          if  (k_373 < last_373) {
                            while  (NIM_TRUE) {
                              {
                                NI16 X60Qx_778;
                                {
                                  {
                                    X60Qx_778 = ((NI16)xs_32[i_373]);
                                    returnLabelX60Qh_1767: ;}}
                                outs_107[k_373] = X60Qx_778;
                                i_373 = ((NI64)(i_373 + si_373));
                                j_373 = ((NI64)(j_373 + sj_373));
                                k_373 = ((NI64)(k_373 + IL64(1)));}
                              if (!(k_373 < last_373)) break;}}
                          ;
                          XC2QXB4Qlx_433: ;}
                        X60Qx_777 = nextRun_0_bufycwoyy1(w_10);
                        if (!(X60Qx_777)) break;}}
                    ;
                    XC2QXB4Qlx_431: ;}}
                goto XC2QXB4Qce_427;
                XC2QXB4Qcl_428: ;
                {
                  if  ((!((*w_10).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_437;}
                  ;
                  XC2QXB4Qcz_438: ;
                  if  ((!((*w_10).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_437;}
                  ;
                  XC2QXB4Qct_435: ;
                  {
                    {
                      NI64 k_374 = IL64(0);
                      NB8 X60Qx_779 = nextRun_0_bufycwoyy1(w_10);
                      if  (X60Qx_779) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_374 = (*w_10).i_0;
                            NI64 j_374 = (*w_10).j_0;
                            NI64 si_374 = IL64(0);
                            NI64 sj_374 = IL64(1);
                            NI64 last_374 = ((NI64)(k_374 + (*w_10).n_0));
                            if  (k_374 < last_374) {
                              while  (NIM_TRUE) {
                                {
                                  NI16 X60Qx_780;
                                  {
                                    {
                                      X60Qx_780 = ((NI16)xs_32[i_374]);
                                      returnLabelX60Qh_1770: ;}}
                                  outs_107[k_374] = X60Qx_780;
                                  i_374 = ((NI64)(i_374 + si_374));
                                  j_374 = ((NI64)(j_374 + sj_374));
                                  k_374 = ((NI64)(k_374 + IL64(1)));}
                                if (!(k_374 < last_374)) break;}}
                            ;
                            XC2QXB4Qlx_442: ;}
                          X60Qx_779 = nextRun_0_bufycwoyy1(w_10);
                          if (!(X60Qx_779)) break;}}
                      ;
                      XC2QXB4Qlx_440: ;}}
                  goto XC2QXB4Qce_436;
                  XC2QXB4Qcl_437: ;
                  {
                    {
                      NI64 k_375 = IL64(0);
                      NB8 X60Qx_781 = nextRun_0_bufycwoyy1(w_10);
                      if  (X60Qx_781) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_375 = (*w_10).i_0;
                            NI64 j_375 = (*w_10).j_0;
                            NI64 si_375 = (*w_10).si_0;
                            NI64 sj_375 = (*w_10).sj_0;
                            NI64 last_375 = ((NI64)(k_375 + (*w_10).n_0));
                            if  (k_375 < last_375) {
                              while  (NIM_TRUE) {
                                {
                                  NI16 X60Qx_782;
                                  {
                                    {
                                      X60Qx_782 = ((NI16)xs_32[i_375]);
                                      returnLabelX60Qh_1773: ;}}
                                  outs_107[k_375] = X60Qx_782;
                                  i_375 = ((NI64)(i_375 + si_375));
                                  j_375 = ((NI64)(j_375 + sj_375));
                                  k_375 = ((NI64)(k_375 + IL64(1)));}
                                if (!(k_375 < last_375)) break;}}
                            ;
                            XC2QXB4Qlx_447: ;}
                          X60Qx_781 = nextRun_0_bufycwoyy1(w_10);
                          if (!(X60Qx_781)) break;}}
                      ;
                      XC2QXB4Qlx_445: ;}}
                  XC2QXB4Qce_436: ;}
                XC2QXB4Qce_427: ;}
              XC2QXB4Qce_418: ;}}
          break;
          case IL64(3):
          {
            {
              NI32* outs_108;
              {
                {
                  outs_108 = (*(&(*o_10).d_00.i32_0)).first_0;
                  returnLabelX60Qh_1776: ;}}
              NI64 outlen_108;
              {
                {
                  outlen_108 = (*(&(*o_10).d_00.i32_0)).count_0;
                  returnLabelX60Qh_1779: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_14 = checkWalk_0_bufycwoyy1((&(*w_10)), xlen_31, ylen_31, outlen_108);
              if  (X60QcanRaise_14) {
                return X60QcanRaise_14;}
              ;
              if  ((!((*w_10).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_451;}
              ;
              XC2QXB4Qcz_452: ;
              if  ((!((*w_10).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_451;}
              ;
              XC2QXB4Qct_449: ;
              {
                {
                  NI64 k_376 = IL64(0);
                  NB8 X60Qx_783 = nextRun_0_bufycwoyy1(w_10);
                  if  (X60Qx_783) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_376 = (*w_10).i_0;
                        NI64 j_376 = (*w_10).j_0;
                        NI64 si_376 = IL64(1);
                        NI64 sj_376 = IL64(1);
                        NI64 last_376 = ((NI64)(k_376 + (*w_10).n_0));
                        if  (k_376 < last_376) {
                          while  (NIM_TRUE) {
                            {
                              NI32 X60Qx_784;
                              {
                                {
                                  X60Qx_784 = ((NI32)xs_32[i_376]);
                                  returnLabelX60Qh_1782: ;}}
                              outs_108[k_376] = X60Qx_784;
                              i_376 = ((NI64)(i_376 + si_376));
                              j_376 = ((NI64)(j_376 + sj_376));
                              k_376 = ((NI64)(k_376 + IL64(1)));}
                            if (!(k_376 < last_376)) break;}}
                        ;
                        XC2QXB4Qlx_456: ;}
                      X60Qx_783 = nextRun_0_bufycwoyy1(w_10);
                      if (!(X60Qx_783)) break;}}
                  ;
                  XC2QXB4Qlx_454: ;}}
              goto XC2QXB4Qce_450;
              XC2QXB4Qcl_451: ;
              {
                if  ((!((*w_10).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_460;}
                ;
                XC2QXB4Qcz_461: ;
                if  ((!((*w_10).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_460;}
                ;
                XC2QXB4Qct_458: ;
                {
                  {
                    NI64 k_377 = IL64(0);
                    NB8 X60Qx_785 = nextRun_0_bufycwoyy1(w_10);
                    if  (X60Qx_785) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_377 = (*w_10).i_0;
                          NI64 j_377 = (*w_10).j_0;
                          NI64 si_377 = IL64(1);
                          NI64 sj_377 = IL64(0);
                          NI64 last_377 = ((NI64)(k_377 + (*w_10).n_0));
                          if  (k_377 < last_377) {
                            while  (NIM_TRUE) {
                              {
                                NI32 X60Qx_786;
                                {
                                  {
                                    X60Qx_786 = ((NI32)xs_32[i_377]);
                                    returnLabelX60Qh_1785: ;}}
                                outs_108[k_377] = X60Qx_786;
                                i_377 = ((NI64)(i_377 + si_377));
                                j_377 = ((NI64)(j_377 + sj_377));
                                k_377 = ((NI64)(k_377 + IL64(1)));}
                              if (!(k_377 < last_377)) break;}}
                          ;
                          XC2QXB4Qlx_465: ;}
                        X60Qx_785 = nextRun_0_bufycwoyy1(w_10);
                        if (!(X60Qx_785)) break;}}
                    ;
                    XC2QXB4Qlx_463: ;}}
                goto XC2QXB4Qce_459;
                XC2QXB4Qcl_460: ;
                {
                  if  ((!((*w_10).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_469;}
                  ;
                  XC2QXB4Qcz_470: ;
                  if  ((!((*w_10).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_469;}
                  ;
                  XC2QXB4Qct_467: ;
                  {
                    {
                      NI64 k_378 = IL64(0);
                      NB8 X60Qx_787 = nextRun_0_bufycwoyy1(w_10);
                      if  (X60Qx_787) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_378 = (*w_10).i_0;
                            NI64 j_378 = (*w_10).j_0;
                            NI64 si_378 = IL64(0);
                            NI64 sj_378 = IL64(1);
                            NI64 last_378 = ((NI64)(k_378 + (*w_10).n_0));
                            if  (k_378 < last_378) {
                              while  (NIM_TRUE) {
                                {
                                  NI32 X60Qx_788;
                                  {
                                    {
                                      X60Qx_788 = ((NI32)xs_32[i_378]);
                                      returnLabelX60Qh_1788: ;}}
                                  outs_108[k_378] = X60Qx_788;
                                  i_378 = ((NI64)(i_378 + si_378));
                                  j_378 = ((NI64)(j_378 + sj_378));
                                  k_378 = ((NI64)(k_378 + IL64(1)));}
                                if (!(k_378 < last_378)) break;}}
                            ;
                            XC2QXB4Qlx_474: ;}
                          X60Qx_787 = nextRun_0_bufycwoyy1(w_10);
                          if (!(X60Qx_787)) break;}}
                      ;
                      XC2QXB4Qlx_472: ;}}
                  goto XC2QXB4Qce_468;
                  XC2QXB4Qcl_469: ;
                  {
                    {
                      NI64 k_379 = IL64(0);
                      NB8 X60Qx_789 = nextRun_0_bufycwoyy1(w_10);
                      if  (X60Qx_789) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_379 = (*w_10).i_0;
                            NI64 j_379 = (*w_10).j_0;
                            NI64 si_379 = (*w_10).si_0;
                            NI64 sj_379 = (*w_10).sj_0;
                            NI64 last_379 = ((NI64)(k_379 + (*w_10).n_0));
                            if  (k_379 < last_379) {
                              while  (NIM_TRUE) {
                                {
                                  NI32 X60Qx_790;
                                  {
                                    {
                                      X60Qx_790 = ((NI32)xs_32[i_379]);
                                      returnLabelX60Qh_1791: ;}}
                                  outs_108[k_379] = X60Qx_790;
                                  i_379 = ((NI64)(i_379 + si_379));
                                  j_379 = ((NI64)(j_379 + sj_379));
                                  k_379 = ((NI64)(k_379 + IL64(1)));}
                                if (!(k_379 < last_379)) break;}}
                            ;
                            XC2QXB4Qlx_479: ;}
                          X60Qx_789 = nextRun_0_bufycwoyy1(w_10);
                          if (!(X60Qx_789)) break;}}
                      ;
                      XC2QXB4Qlx_477: ;}}
                  XC2QXB4Qce_468: ;}
                XC2QXB4Qce_459: ;}
              XC2QXB4Qce_450: ;}}
          break;
          case IL64(4):
          {
            {
              NI64* outs_109;
              {
                {
                  outs_109 = (*(&(*o_10).d_00.i64_0)).first_0;
                  returnLabelX60Qh_1794: ;}}
              NI64 outlen_109;
              {
                {
                  outlen_109 = (*(&(*o_10).d_00.i64_0)).count_0;
                  returnLabelX60Qh_1797: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_15 = checkWalk_0_bufycwoyy1((&(*w_10)), xlen_31, ylen_31, outlen_109);
              if  (X60QcanRaise_15) {
                return X60QcanRaise_15;}
              ;
              if  ((!((*w_10).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_483;}
              ;
              XC2QXB4Qcz_484: ;
              if  ((!((*w_10).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_483;}
              ;
              XC2QXB4Qct_481: ;
              {
                {
                  NI64 k_380 = IL64(0);
                  NB8 X60Qx_791 = nextRun_0_bufycwoyy1(w_10);
                  if  (X60Qx_791) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_380 = (*w_10).i_0;
                        NI64 j_380 = (*w_10).j_0;
                        NI64 si_380 = IL64(1);
                        NI64 sj_380 = IL64(1);
                        NI64 last_380 = ((NI64)(k_380 + (*w_10).n_0));
                        if  (k_380 < last_380) {
                          while  (NIM_TRUE) {
                            {
                              NI64 X60Qx_792;
                              {
                                {
                                  X60Qx_792 = ((NI64)xs_32[i_380]);
                                  returnLabelX60Qh_1800: ;}}
                              outs_109[k_380] = X60Qx_792;
                              i_380 = ((NI64)(i_380 + si_380));
                              j_380 = ((NI64)(j_380 + sj_380));
                              k_380 = ((NI64)(k_380 + IL64(1)));}
                            if (!(k_380 < last_380)) break;}}
                        ;
                        XC2QXB4Qlx_488: ;}
                      X60Qx_791 = nextRun_0_bufycwoyy1(w_10);
                      if (!(X60Qx_791)) break;}}
                  ;
                  XC2QXB4Qlx_486: ;}}
              goto XC2QXB4Qce_482;
              XC2QXB4Qcl_483: ;
              {
                if  ((!((*w_10).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_492;}
                ;
                XC2QXB4Qcz_493: ;
                if  ((!((*w_10).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_492;}
                ;
                XC2QXB4Qct_490: ;
                {
                  {
                    NI64 k_381 = IL64(0);
                    NB8 X60Qx_793 = nextRun_0_bufycwoyy1(w_10);
                    if  (X60Qx_793) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_381 = (*w_10).i_0;
                          NI64 j_381 = (*w_10).j_0;
                          NI64 si_381 = IL64(1);
                          NI64 sj_381 = IL64(0);
                          NI64 last_381 = ((NI64)(k_381 + (*w_10).n_0));
                          if  (k_381 < last_381) {
                            while  (NIM_TRUE) {
                              {
                                NI64 X60Qx_794;
                                {
                                  {
                                    X60Qx_794 = ((NI64)xs_32[i_381]);
                                    returnLabelX60Qh_1803: ;}}
                                outs_109[k_381] = X60Qx_794;
                                i_381 = ((NI64)(i_381 + si_381));
                                j_381 = ((NI64)(j_381 + sj_381));
                                k_381 = ((NI64)(k_381 + IL64(1)));}
                              if (!(k_381 < last_381)) break;}}
                          ;
                          XC2QXB4Qlx_497: ;}
                        X60Qx_793 = nextRun_0_bufycwoyy1(w_10);
                        if (!(X60Qx_793)) break;}}
                    ;
                    XC2QXB4Qlx_495: ;}}
                goto XC2QXB4Qce_491;
                XC2QXB4Qcl_492: ;
                {
                  if  ((!((*w_10).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_501;}
                  ;
                  XC2QXB4Qcz_502: ;
                  if  ((!((*w_10).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_501;}
                  ;
                  XC2QXB4Qct_499: ;
                  {
                    {
                      NI64 k_382 = IL64(0);
                      NB8 X60Qx_795 = nextRun_0_bufycwoyy1(w_10);
                      if  (X60Qx_795) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_382 = (*w_10).i_0;
                            NI64 j_382 = (*w_10).j_0;
                            NI64 si_382 = IL64(0);
                            NI64 sj_382 = IL64(1);
                            NI64 last_382 = ((NI64)(k_382 + (*w_10).n_0));
                            if  (k_382 < last_382) {
                              while  (NIM_TRUE) {
                                {
                                  NI64 X60Qx_796;
                                  {
                                    {
                                      X60Qx_796 = ((NI64)xs_32[i_382]);
                                      returnLabelX60Qh_1806: ;}}
                                  outs_109[k_382] = X60Qx_796;
                                  i_382 = ((NI64)(i_382 + si_382));
                                  j_382 = ((NI64)(j_382 + sj_382));
                                  k_382 = ((NI64)(k_382 + IL64(1)));}
                                if (!(k_382 < last_382)) break;}}
                            ;
                            XC2QXB4Qlx_506: ;}
                          X60Qx_795 = nextRun_0_bufycwoyy1(w_10);
                          if (!(X60Qx_795)) break;}}
                      ;
                      XC2QXB4Qlx_504: ;}}
                  goto XC2QXB4Qce_500;
                  XC2QXB4Qcl_501: ;
                  {
                    {
                      NI64 k_383 = IL64(0);
                      NB8 X60Qx_797 = nextRun_0_bufycwoyy1(w_10);
                      if  (X60Qx_797) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_383 = (*w_10).i_0;
                            NI64 j_383 = (*w_10).j_0;
                            NI64 si_383 = (*w_10).si_0;
                            NI64 sj_383 = (*w_10).sj_0;
                            NI64 last_383 = ((NI64)(k_383 + (*w_10).n_0));
                            if  (k_383 < last_383) {
                              while  (NIM_TRUE) {
                                {
                                  NI64 X60Qx_798;
                                  {
                                    {
                                      X60Qx_798 = ((NI64)xs_32[i_383]);
                                      returnLabelX60Qh_1809: ;}}
                                  outs_109[k_383] = X60Qx_798;
                                  i_383 = ((NI64)(i_383 + si_383));
                                  j_383 = ((NI64)(j_383 + sj_383));
                                  k_383 = ((NI64)(k_383 + IL64(1)));}
                                if (!(k_383 < last_383)) break;}}
                            ;
                            XC2QXB4Qlx_511: ;}
                          X60Qx_797 = nextRun_0_bufycwoyy1(w_10);
                          if (!(X60Qx_797)) break;}}
                      ;
                      XC2QXB4Qlx_509: ;}}
                  XC2QXB4Qce_500: ;}
                XC2QXB4Qce_491: ;}
              XC2QXB4Qce_482: ;}}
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
ErrorCode_0_sysvq0asl unsignedToUnsigned_0_casgqvlte(Walk_0_bufycwoyy1* w_11, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* x_11, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* o_11){
  switch ((*x_11).d_00.dtype_0){
    case IL64(5):
    {
      {
        NU8* xs_33;
        {
          {
            xs_33 = (*(&(*x_11).d_00.u8_0)).first_0;
            returnLabelX60Qh_1812: ;}}
        NU8* ys_32;
        {
          {
            ys_32 = (*(&(*x_11).d_00.u8_0)).first_0;
            returnLabelX60Qh_1815: ;}}
        NU8* os_24;
        {
          {
            os_24 = (*(&(*x_11).d_00.u8_0)).first_0;
            returnLabelX60Qh_1818: ;}}
        NI64 xlen_32;
        {
          {
            xlen_32 = (*(&(*x_11).d_00.u8_0)).count_0;
            returnLabelX60Qh_1821: ;}}
        NI64 ylen_32;
        {
          {
            ylen_32 = (*(&(*x_11).d_00.u8_0)).count_0;
            returnLabelX60Qh_1824: ;}}
        NI64 olen_32;
        {
          {
            olen_32 = (*(&(*x_11).d_00.u8_0)).count_0;
            returnLabelX60Qh_1827: ;}}
        switch ((*o_11).d_00.dtype_0){
          case IL64(5):
          {
            {
              NU8* outs_114;
              {
                {
                  outs_114 = (*(&(*o_11).d_00.u8_0)).first_0;
                  returnLabelX60Qh_1830: ;}}
              NI64 outlen_114;
              {
                {
                  outlen_114 = (*(&(*o_11).d_00.u8_0)).count_0;
                  returnLabelX60Qh_1833: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_0 = checkWalk_0_bufycwoyy1((&(*w_11)), xlen_32, ylen_32, outlen_114);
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
                  NI64 k_384 = IL64(0);
                  NB8 X60Qx_799 = nextRun_0_bufycwoyy1(w_11);
                  if  (X60Qx_799) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_384 = (*w_11).i_0;
                        NI64 j_384 = (*w_11).j_0;
                        NI64 si_384 = IL64(1);
                        NI64 sj_384 = IL64(1);
                        NI64 last_384 = ((NI64)(k_384 + (*w_11).n_0));
                        if  (k_384 < last_384) {
                          while  (NIM_TRUE) {
                            {
                              NU8 X60Qx_800;
                              {
                                NU64 xX60Qh_1834 = ((NU64)xs_33[i_384]);
                                {
                                  X60Qx_800 = ((NU8)xX60Qh_1834);
                                  returnLabelX60Qh_1836: ;}}
                              outs_114[k_384] = X60Qx_800;
                              i_384 = ((NI64)(i_384 + si_384));
                              j_384 = ((NI64)(j_384 + sj_384));
                              k_384 = ((NI64)(k_384 + IL64(1)));}
                            if (!(k_384 < last_384)) break;}}
                        ;
                        XC2QXB4Qlx_8: ;}
                      X60Qx_799 = nextRun_0_bufycwoyy1(w_11);
                      if (!(X60Qx_799)) break;}}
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
                    NI64 k_385 = IL64(0);
                    NB8 X60Qx_801 = nextRun_0_bufycwoyy1(w_11);
                    if  (X60Qx_801) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_385 = (*w_11).i_0;
                          NI64 j_385 = (*w_11).j_0;
                          NI64 si_385 = IL64(1);
                          NI64 sj_385 = IL64(0);
                          NI64 last_385 = ((NI64)(k_385 + (*w_11).n_0));
                          if  (k_385 < last_385) {
                            while  (NIM_TRUE) {
                              {
                                NU8 X60Qx_802;
                                {
                                  NU64 xX60Qh_1837 = ((NU64)xs_33[i_385]);
                                  {
                                    X60Qx_802 = ((NU8)xX60Qh_1837);
                                    returnLabelX60Qh_1839: ;}}
                                outs_114[k_385] = X60Qx_802;
                                i_385 = ((NI64)(i_385 + si_385));
                                j_385 = ((NI64)(j_385 + sj_385));
                                k_385 = ((NI64)(k_385 + IL64(1)));}
                              if (!(k_385 < last_385)) break;}}
                          ;
                          XC2QXB4Qlx_17: ;}
                        X60Qx_801 = nextRun_0_bufycwoyy1(w_11);
                        if (!(X60Qx_801)) break;}}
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
                      NI64 k_386 = IL64(0);
                      NB8 X60Qx_803 = nextRun_0_bufycwoyy1(w_11);
                      if  (X60Qx_803) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_386 = (*w_11).i_0;
                            NI64 j_386 = (*w_11).j_0;
                            NI64 si_386 = IL64(0);
                            NI64 sj_386 = IL64(1);
                            NI64 last_386 = ((NI64)(k_386 + (*w_11).n_0));
                            if  (k_386 < last_386) {
                              while  (NIM_TRUE) {
                                {
                                  NU8 X60Qx_804;
                                  {
                                    NU64 xX60Qh_1840 = ((NU64)xs_33[i_386]);
                                    {
                                      X60Qx_804 = ((NU8)xX60Qh_1840);
                                      returnLabelX60Qh_1842: ;}}
                                  outs_114[k_386] = X60Qx_804;
                                  i_386 = ((NI64)(i_386 + si_386));
                                  j_386 = ((NI64)(j_386 + sj_386));
                                  k_386 = ((NI64)(k_386 + IL64(1)));}
                                if (!(k_386 < last_386)) break;}}
                            ;
                            XC2QXB4Qlx_26: ;}
                          X60Qx_803 = nextRun_0_bufycwoyy1(w_11);
                          if (!(X60Qx_803)) break;}}
                      ;
                      XC2QXB4Qlx_24: ;}}
                  goto XC2QXB4Qce_20;
                  XC2QXB4Qcl_21: ;
                  {
                    {
                      NI64 k_387 = IL64(0);
                      NB8 X60Qx_805 = nextRun_0_bufycwoyy1(w_11);
                      if  (X60Qx_805) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_387 = (*w_11).i_0;
                            NI64 j_387 = (*w_11).j_0;
                            NI64 si_387 = (*w_11).si_0;
                            NI64 sj_387 = (*w_11).sj_0;
                            NI64 last_387 = ((NI64)(k_387 + (*w_11).n_0));
                            if  (k_387 < last_387) {
                              while  (NIM_TRUE) {
                                {
                                  NU8 X60Qx_806;
                                  {
                                    NU64 xX60Qh_1843 = ((NU64)xs_33[i_387]);
                                    {
                                      X60Qx_806 = ((NU8)xX60Qh_1843);
                                      returnLabelX60Qh_1845: ;}}
                                  outs_114[k_387] = X60Qx_806;
                                  i_387 = ((NI64)(i_387 + si_387));
                                  j_387 = ((NI64)(j_387 + sj_387));
                                  k_387 = ((NI64)(k_387 + IL64(1)));}
                                if (!(k_387 < last_387)) break;}}
                            ;
                            XC2QXB4Qlx_31: ;}
                          X60Qx_805 = nextRun_0_bufycwoyy1(w_11);
                          if (!(X60Qx_805)) break;}}
                      ;
                      XC2QXB4Qlx_29: ;}}
                  XC2QXB4Qce_20: ;}
                XC2QXB4Qce_11: ;}
              XC2QXB4Qce_2: ;}}
          break;
          case IL64(6):
          {
            {
              NU16* outs_115;
              {
                {
                  outs_115 = (*(&(*o_11).d_00.u16_0)).first_0;
                  returnLabelX60Qh_1848: ;}}
              NI64 outlen_115;
              {
                {
                  outlen_115 = (*(&(*o_11).d_00.u16_0)).count_0;
                  returnLabelX60Qh_1851: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_1 = checkWalk_0_bufycwoyy1((&(*w_11)), xlen_32, ylen_32, outlen_115);
              if  (X60QcanRaise_1) {
                return X60QcanRaise_1;}
              ;
              if  ((!((*w_11).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_35;}
              ;
              XC2QXB4Qcz_36: ;
              if  ((!((*w_11).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_35;}
              ;
              XC2QXB4Qct_33: ;
              {
                {
                  NI64 k_388 = IL64(0);
                  NB8 X60Qx_807 = nextRun_0_bufycwoyy1(w_11);
                  if  (X60Qx_807) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_388 = (*w_11).i_0;
                        NI64 j_388 = (*w_11).j_0;
                        NI64 si_388 = IL64(1);
                        NI64 sj_388 = IL64(1);
                        NI64 last_388 = ((NI64)(k_388 + (*w_11).n_0));
                        if  (k_388 < last_388) {
                          while  (NIM_TRUE) {
                            {
                              NU16 X60Qx_808;
                              {
                                NU64 xX60Qh_1852 = ((NU64)xs_33[i_388]);
                                {
                                  X60Qx_808 = ((NU16)xX60Qh_1852);
                                  returnLabelX60Qh_1854: ;}}
                              outs_115[k_388] = X60Qx_808;
                              i_388 = ((NI64)(i_388 + si_388));
                              j_388 = ((NI64)(j_388 + sj_388));
                              k_388 = ((NI64)(k_388 + IL64(1)));}
                            if (!(k_388 < last_388)) break;}}
                        ;
                        XC2QXB4Qlx_40: ;}
                      X60Qx_807 = nextRun_0_bufycwoyy1(w_11);
                      if (!(X60Qx_807)) break;}}
                  ;
                  XC2QXB4Qlx_38: ;}}
              goto XC2QXB4Qce_34;
              XC2QXB4Qcl_35: ;
              {
                if  ((!((*w_11).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_44;}
                ;
                XC2QXB4Qcz_45: ;
                if  ((!((*w_11).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_44;}
                ;
                XC2QXB4Qct_42: ;
                {
                  {
                    NI64 k_389 = IL64(0);
                    NB8 X60Qx_809 = nextRun_0_bufycwoyy1(w_11);
                    if  (X60Qx_809) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_389 = (*w_11).i_0;
                          NI64 j_389 = (*w_11).j_0;
                          NI64 si_389 = IL64(1);
                          NI64 sj_389 = IL64(0);
                          NI64 last_389 = ((NI64)(k_389 + (*w_11).n_0));
                          if  (k_389 < last_389) {
                            while  (NIM_TRUE) {
                              {
                                NU16 X60Qx_810;
                                {
                                  NU64 xX60Qh_1855 = ((NU64)xs_33[i_389]);
                                  {
                                    X60Qx_810 = ((NU16)xX60Qh_1855);
                                    returnLabelX60Qh_1857: ;}}
                                outs_115[k_389] = X60Qx_810;
                                i_389 = ((NI64)(i_389 + si_389));
                                j_389 = ((NI64)(j_389 + sj_389));
                                k_389 = ((NI64)(k_389 + IL64(1)));}
                              if (!(k_389 < last_389)) break;}}
                          ;
                          XC2QXB4Qlx_49: ;}
                        X60Qx_809 = nextRun_0_bufycwoyy1(w_11);
                        if (!(X60Qx_809)) break;}}
                    ;
                    XC2QXB4Qlx_47: ;}}
                goto XC2QXB4Qce_43;
                XC2QXB4Qcl_44: ;
                {
                  if  ((!((*w_11).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_53;}
                  ;
                  XC2QXB4Qcz_54: ;
                  if  ((!((*w_11).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_53;}
                  ;
                  XC2QXB4Qct_51: ;
                  {
                    {
                      NI64 k_390 = IL64(0);
                      NB8 X60Qx_811 = nextRun_0_bufycwoyy1(w_11);
                      if  (X60Qx_811) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_390 = (*w_11).i_0;
                            NI64 j_390 = (*w_11).j_0;
                            NI64 si_390 = IL64(0);
                            NI64 sj_390 = IL64(1);
                            NI64 last_390 = ((NI64)(k_390 + (*w_11).n_0));
                            if  (k_390 < last_390) {
                              while  (NIM_TRUE) {
                                {
                                  NU16 X60Qx_812;
                                  {
                                    NU64 xX60Qh_1858 = ((NU64)xs_33[i_390]);
                                    {
                                      X60Qx_812 = ((NU16)xX60Qh_1858);
                                      returnLabelX60Qh_1860: ;}}
                                  outs_115[k_390] = X60Qx_812;
                                  i_390 = ((NI64)(i_390 + si_390));
                                  j_390 = ((NI64)(j_390 + sj_390));
                                  k_390 = ((NI64)(k_390 + IL64(1)));}
                                if (!(k_390 < last_390)) break;}}
                            ;
                            XC2QXB4Qlx_58: ;}
                          X60Qx_811 = nextRun_0_bufycwoyy1(w_11);
                          if (!(X60Qx_811)) break;}}
                      ;
                      XC2QXB4Qlx_56: ;}}
                  goto XC2QXB4Qce_52;
                  XC2QXB4Qcl_53: ;
                  {
                    {
                      NI64 k_391 = IL64(0);
                      NB8 X60Qx_813 = nextRun_0_bufycwoyy1(w_11);
                      if  (X60Qx_813) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_391 = (*w_11).i_0;
                            NI64 j_391 = (*w_11).j_0;
                            NI64 si_391 = (*w_11).si_0;
                            NI64 sj_391 = (*w_11).sj_0;
                            NI64 last_391 = ((NI64)(k_391 + (*w_11).n_0));
                            if  (k_391 < last_391) {
                              while  (NIM_TRUE) {
                                {
                                  NU16 X60Qx_814;
                                  {
                                    NU64 xX60Qh_1861 = ((NU64)xs_33[i_391]);
                                    {
                                      X60Qx_814 = ((NU16)xX60Qh_1861);
                                      returnLabelX60Qh_1863: ;}}
                                  outs_115[k_391] = X60Qx_814;
                                  i_391 = ((NI64)(i_391 + si_391));
                                  j_391 = ((NI64)(j_391 + sj_391));
                                  k_391 = ((NI64)(k_391 + IL64(1)));}
                                if (!(k_391 < last_391)) break;}}
                            ;
                            XC2QXB4Qlx_63: ;}
                          X60Qx_813 = nextRun_0_bufycwoyy1(w_11);
                          if (!(X60Qx_813)) break;}}
                      ;
                      XC2QXB4Qlx_61: ;}}
                  XC2QXB4Qce_52: ;}
                XC2QXB4Qce_43: ;}
              XC2QXB4Qce_34: ;}}
          break;
          case IL64(7):
          {
            {
              NU32* outs_116;
              {
                {
                  outs_116 = (*(&(*o_11).d_00.u32_0)).first_0;
                  returnLabelX60Qh_1866: ;}}
              NI64 outlen_116;
              {
                {
                  outlen_116 = (*(&(*o_11).d_00.u32_0)).count_0;
                  returnLabelX60Qh_1869: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_2 = checkWalk_0_bufycwoyy1((&(*w_11)), xlen_32, ylen_32, outlen_116);
              if  (X60QcanRaise_2) {
                return X60QcanRaise_2;}
              ;
              if  ((!((*w_11).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_67;}
              ;
              XC2QXB4Qcz_68: ;
              if  ((!((*w_11).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_67;}
              ;
              XC2QXB4Qct_65: ;
              {
                {
                  NI64 k_392 = IL64(0);
                  NB8 X60Qx_815 = nextRun_0_bufycwoyy1(w_11);
                  if  (X60Qx_815) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_392 = (*w_11).i_0;
                        NI64 j_392 = (*w_11).j_0;
                        NI64 si_392 = IL64(1);
                        NI64 sj_392 = IL64(1);
                        NI64 last_392 = ((NI64)(k_392 + (*w_11).n_0));
                        if  (k_392 < last_392) {
                          while  (NIM_TRUE) {
                            {
                              NU32 X60Qx_816;
                              {
                                NU64 xX60Qh_1870 = ((NU64)xs_33[i_392]);
                                {
                                  X60Qx_816 = ((NU32)xX60Qh_1870);
                                  returnLabelX60Qh_1872: ;}}
                              outs_116[k_392] = X60Qx_816;
                              i_392 = ((NI64)(i_392 + si_392));
                              j_392 = ((NI64)(j_392 + sj_392));
                              k_392 = ((NI64)(k_392 + IL64(1)));}
                            if (!(k_392 < last_392)) break;}}
                        ;
                        XC2QXB4Qlx_72: ;}
                      X60Qx_815 = nextRun_0_bufycwoyy1(w_11);
                      if (!(X60Qx_815)) break;}}
                  ;
                  XC2QXB4Qlx_70: ;}}
              goto XC2QXB4Qce_66;
              XC2QXB4Qcl_67: ;
              {
                if  ((!((*w_11).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_76;}
                ;
                XC2QXB4Qcz_77: ;
                if  ((!((*w_11).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_76;}
                ;
                XC2QXB4Qct_74: ;
                {
                  {
                    NI64 k_393 = IL64(0);
                    NB8 X60Qx_817 = nextRun_0_bufycwoyy1(w_11);
                    if  (X60Qx_817) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_393 = (*w_11).i_0;
                          NI64 j_393 = (*w_11).j_0;
                          NI64 si_393 = IL64(1);
                          NI64 sj_393 = IL64(0);
                          NI64 last_393 = ((NI64)(k_393 + (*w_11).n_0));
                          if  (k_393 < last_393) {
                            while  (NIM_TRUE) {
                              {
                                NU32 X60Qx_818;
                                {
                                  NU64 xX60Qh_1873 = ((NU64)xs_33[i_393]);
                                  {
                                    X60Qx_818 = ((NU32)xX60Qh_1873);
                                    returnLabelX60Qh_1875: ;}}
                                outs_116[k_393] = X60Qx_818;
                                i_393 = ((NI64)(i_393 + si_393));
                                j_393 = ((NI64)(j_393 + sj_393));
                                k_393 = ((NI64)(k_393 + IL64(1)));}
                              if (!(k_393 < last_393)) break;}}
                          ;
                          XC2QXB4Qlx_81: ;}
                        X60Qx_817 = nextRun_0_bufycwoyy1(w_11);
                        if (!(X60Qx_817)) break;}}
                    ;
                    XC2QXB4Qlx_79: ;}}
                goto XC2QXB4Qce_75;
                XC2QXB4Qcl_76: ;
                {
                  if  ((!((*w_11).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_85;}
                  ;
                  XC2QXB4Qcz_86: ;
                  if  ((!((*w_11).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_85;}
                  ;
                  XC2QXB4Qct_83: ;
                  {
                    {
                      NI64 k_394 = IL64(0);
                      NB8 X60Qx_819 = nextRun_0_bufycwoyy1(w_11);
                      if  (X60Qx_819) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_394 = (*w_11).i_0;
                            NI64 j_394 = (*w_11).j_0;
                            NI64 si_394 = IL64(0);
                            NI64 sj_394 = IL64(1);
                            NI64 last_394 = ((NI64)(k_394 + (*w_11).n_0));
                            if  (k_394 < last_394) {
                              while  (NIM_TRUE) {
                                {
                                  NU32 X60Qx_820;
                                  {
                                    NU64 xX60Qh_1876 = ((NU64)xs_33[i_394]);
                                    {
                                      X60Qx_820 = ((NU32)xX60Qh_1876);
                                      returnLabelX60Qh_1878: ;}}
                                  outs_116[k_394] = X60Qx_820;
                                  i_394 = ((NI64)(i_394 + si_394));
                                  j_394 = ((NI64)(j_394 + sj_394));
                                  k_394 = ((NI64)(k_394 + IL64(1)));}
                                if (!(k_394 < last_394)) break;}}
                            ;
                            XC2QXB4Qlx_90: ;}
                          X60Qx_819 = nextRun_0_bufycwoyy1(w_11);
                          if (!(X60Qx_819)) break;}}
                      ;
                      XC2QXB4Qlx_88: ;}}
                  goto XC2QXB4Qce_84;
                  XC2QXB4Qcl_85: ;
                  {
                    {
                      NI64 k_395 = IL64(0);
                      NB8 X60Qx_821 = nextRun_0_bufycwoyy1(w_11);
                      if  (X60Qx_821) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_395 = (*w_11).i_0;
                            NI64 j_395 = (*w_11).j_0;
                            NI64 si_395 = (*w_11).si_0;
                            NI64 sj_395 = (*w_11).sj_0;
                            NI64 last_395 = ((NI64)(k_395 + (*w_11).n_0));
                            if  (k_395 < last_395) {
                              while  (NIM_TRUE) {
                                {
                                  NU32 X60Qx_822;
                                  {
                                    NU64 xX60Qh_1879 = ((NU64)xs_33[i_395]);
                                    {
                                      X60Qx_822 = ((NU32)xX60Qh_1879);
                                      returnLabelX60Qh_1881: ;}}
                                  outs_116[k_395] = X60Qx_822;
                                  i_395 = ((NI64)(i_395 + si_395));
                                  j_395 = ((NI64)(j_395 + sj_395));
                                  k_395 = ((NI64)(k_395 + IL64(1)));}
                                if (!(k_395 < last_395)) break;}}
                            ;
                            XC2QXB4Qlx_95: ;}
                          X60Qx_821 = nextRun_0_bufycwoyy1(w_11);
                          if (!(X60Qx_821)) break;}}
                      ;
                      XC2QXB4Qlx_93: ;}}
                  XC2QXB4Qce_84: ;}
                XC2QXB4Qce_75: ;}
              XC2QXB4Qce_66: ;}}
          break;
          case IL64(8):
          {
            {
              NU64* outs_117;
              {
                {
                  outs_117 = (*(&(*o_11).d_00.u64_0)).first_0;
                  returnLabelX60Qh_1884: ;}}
              NI64 outlen_117;
              {
                {
                  outlen_117 = (*(&(*o_11).d_00.u64_0)).count_0;
                  returnLabelX60Qh_1887: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_3 = checkWalk_0_bufycwoyy1((&(*w_11)), xlen_32, ylen_32, outlen_117);
              if  (X60QcanRaise_3) {
                return X60QcanRaise_3;}
              ;
              if  ((!((*w_11).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_99;}
              ;
              XC2QXB4Qcz_100: ;
              if  ((!((*w_11).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_99;}
              ;
              XC2QXB4Qct_97: ;
              {
                {
                  NI64 k_396 = IL64(0);
                  NB8 X60Qx_823 = nextRun_0_bufycwoyy1(w_11);
                  if  (X60Qx_823) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_396 = (*w_11).i_0;
                        NI64 j_396 = (*w_11).j_0;
                        NI64 si_396 = IL64(1);
                        NI64 sj_396 = IL64(1);
                        NI64 last_396 = ((NI64)(k_396 + (*w_11).n_0));
                        if  (k_396 < last_396) {
                          while  (NIM_TRUE) {
                            {
                              NU64 X60Qx_824;
                              {
                                NU64 xX60Qh_1888 = ((NU64)xs_33[i_396]);
                                {
                                  X60Qx_824 = xX60Qh_1888;
                                  returnLabelX60Qh_1890: ;}}
                              outs_117[k_396] = X60Qx_824;
                              i_396 = ((NI64)(i_396 + si_396));
                              j_396 = ((NI64)(j_396 + sj_396));
                              k_396 = ((NI64)(k_396 + IL64(1)));}
                            if (!(k_396 < last_396)) break;}}
                        ;
                        XC2QXB4Qlx_104: ;}
                      X60Qx_823 = nextRun_0_bufycwoyy1(w_11);
                      if (!(X60Qx_823)) break;}}
                  ;
                  XC2QXB4Qlx_102: ;}}
              goto XC2QXB4Qce_98;
              XC2QXB4Qcl_99: ;
              {
                if  ((!((*w_11).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_108;}
                ;
                XC2QXB4Qcz_109: ;
                if  ((!((*w_11).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_108;}
                ;
                XC2QXB4Qct_106: ;
                {
                  {
                    NI64 k_397 = IL64(0);
                    NB8 X60Qx_825 = nextRun_0_bufycwoyy1(w_11);
                    if  (X60Qx_825) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_397 = (*w_11).i_0;
                          NI64 j_397 = (*w_11).j_0;
                          NI64 si_397 = IL64(1);
                          NI64 sj_397 = IL64(0);
                          NI64 last_397 = ((NI64)(k_397 + (*w_11).n_0));
                          if  (k_397 < last_397) {
                            while  (NIM_TRUE) {
                              {
                                NU64 X60Qx_826;
                                {
                                  NU64 xX60Qh_1891 = ((NU64)xs_33[i_397]);
                                  {
                                    X60Qx_826 = xX60Qh_1891;
                                    returnLabelX60Qh_1893: ;}}
                                outs_117[k_397] = X60Qx_826;
                                i_397 = ((NI64)(i_397 + si_397));
                                j_397 = ((NI64)(j_397 + sj_397));
                                k_397 = ((NI64)(k_397 + IL64(1)));}
                              if (!(k_397 < last_397)) break;}}
                          ;
                          XC2QXB4Qlx_113: ;}
                        X60Qx_825 = nextRun_0_bufycwoyy1(w_11);
                        if (!(X60Qx_825)) break;}}
                    ;
                    XC2QXB4Qlx_111: ;}}
                goto XC2QXB4Qce_107;
                XC2QXB4Qcl_108: ;
                {
                  if  ((!((*w_11).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_117;}
                  ;
                  XC2QXB4Qcz_118: ;
                  if  ((!((*w_11).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_117;}
                  ;
                  XC2QXB4Qct_115: ;
                  {
                    {
                      NI64 k_398 = IL64(0);
                      NB8 X60Qx_827 = nextRun_0_bufycwoyy1(w_11);
                      if  (X60Qx_827) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_398 = (*w_11).i_0;
                            NI64 j_398 = (*w_11).j_0;
                            NI64 si_398 = IL64(0);
                            NI64 sj_398 = IL64(1);
                            NI64 last_398 = ((NI64)(k_398 + (*w_11).n_0));
                            if  (k_398 < last_398) {
                              while  (NIM_TRUE) {
                                {
                                  NU64 X60Qx_828;
                                  {
                                    NU64 xX60Qh_1894 = ((NU64)xs_33[i_398]);
                                    {
                                      X60Qx_828 = xX60Qh_1894;
                                      returnLabelX60Qh_1896: ;}}
                                  outs_117[k_398] = X60Qx_828;
                                  i_398 = ((NI64)(i_398 + si_398));
                                  j_398 = ((NI64)(j_398 + sj_398));
                                  k_398 = ((NI64)(k_398 + IL64(1)));}
                                if (!(k_398 < last_398)) break;}}
                            ;
                            XC2QXB4Qlx_122: ;}
                          X60Qx_827 = nextRun_0_bufycwoyy1(w_11);
                          if (!(X60Qx_827)) break;}}
                      ;
                      XC2QXB4Qlx_120: ;}}
                  goto XC2QXB4Qce_116;
                  XC2QXB4Qcl_117: ;
                  {
                    {
                      NI64 k_399 = IL64(0);
                      NB8 X60Qx_829 = nextRun_0_bufycwoyy1(w_11);
                      if  (X60Qx_829) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_399 = (*w_11).i_0;
                            NI64 j_399 = (*w_11).j_0;
                            NI64 si_399 = (*w_11).si_0;
                            NI64 sj_399 = (*w_11).sj_0;
                            NI64 last_399 = ((NI64)(k_399 + (*w_11).n_0));
                            if  (k_399 < last_399) {
                              while  (NIM_TRUE) {
                                {
                                  NU64 X60Qx_830;
                                  {
                                    NU64 xX60Qh_1897 = ((NU64)xs_33[i_399]);
                                    {
                                      X60Qx_830 = xX60Qh_1897;
                                      returnLabelX60Qh_1899: ;}}
                                  outs_117[k_399] = X60Qx_830;
                                  i_399 = ((NI64)(i_399 + si_399));
                                  j_399 = ((NI64)(j_399 + sj_399));
                                  k_399 = ((NI64)(k_399 + IL64(1)));}
                                if (!(k_399 < last_399)) break;}}
                            ;
                            XC2QXB4Qlx_127: ;}
                          X60Qx_829 = nextRun_0_bufycwoyy1(w_11);
                          if (!(X60Qx_829)) break;}}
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
    case IL64(6):
    {
      {
        NU16* xs_34;
        {
          {
            xs_34 = (*(&(*x_11).d_00.u16_0)).first_0;
            returnLabelX60Qh_1902: ;}}
        NU16* ys_33;
        {
          {
            ys_33 = (*(&(*x_11).d_00.u16_0)).first_0;
            returnLabelX60Qh_1905: ;}}
        NU16* os_25;
        {
          {
            os_25 = (*(&(*x_11).d_00.u16_0)).first_0;
            returnLabelX60Qh_1908: ;}}
        NI64 xlen_33;
        {
          {
            xlen_33 = (*(&(*x_11).d_00.u16_0)).count_0;
            returnLabelX60Qh_1911: ;}}
        NI64 ylen_33;
        {
          {
            ylen_33 = (*(&(*x_11).d_00.u16_0)).count_0;
            returnLabelX60Qh_1914: ;}}
        NI64 olen_33;
        {
          {
            olen_33 = (*(&(*x_11).d_00.u16_0)).count_0;
            returnLabelX60Qh_1917: ;}}
        switch ((*o_11).d_00.dtype_0){
          case IL64(5):
          {
            {
              NU8* outs_118;
              {
                {
                  outs_118 = (*(&(*o_11).d_00.u8_0)).first_0;
                  returnLabelX60Qh_1920: ;}}
              NI64 outlen_118;
              {
                {
                  outlen_118 = (*(&(*o_11).d_00.u8_0)).count_0;
                  returnLabelX60Qh_1923: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_4 = checkWalk_0_bufycwoyy1((&(*w_11)), xlen_33, ylen_33, outlen_118);
              if  (X60QcanRaise_4) {
                return X60QcanRaise_4;}
              ;
              if  ((!((*w_11).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_131;}
              ;
              XC2QXB4Qcz_132: ;
              if  ((!((*w_11).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_131;}
              ;
              XC2QXB4Qct_129: ;
              {
                {
                  NI64 k_400 = IL64(0);
                  NB8 X60Qx_831 = nextRun_0_bufycwoyy1(w_11);
                  if  (X60Qx_831) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_400 = (*w_11).i_0;
                        NI64 j_400 = (*w_11).j_0;
                        NI64 si_400 = IL64(1);
                        NI64 sj_400 = IL64(1);
                        NI64 last_400 = ((NI64)(k_400 + (*w_11).n_0));
                        if  (k_400 < last_400) {
                          while  (NIM_TRUE) {
                            {
                              NU8 X60Qx_832;
                              {
                                NU64 xX60Qh_1924 = ((NU64)xs_34[i_400]);
                                {
                                  X60Qx_832 = ((NU8)xX60Qh_1924);
                                  returnLabelX60Qh_1926: ;}}
                              outs_118[k_400] = X60Qx_832;
                              i_400 = ((NI64)(i_400 + si_400));
                              j_400 = ((NI64)(j_400 + sj_400));
                              k_400 = ((NI64)(k_400 + IL64(1)));}
                            if (!(k_400 < last_400)) break;}}
                        ;
                        XC2QXB4Qlx_136: ;}
                      X60Qx_831 = nextRun_0_bufycwoyy1(w_11);
                      if (!(X60Qx_831)) break;}}
                  ;
                  XC2QXB4Qlx_134: ;}}
              goto XC2QXB4Qce_130;
              XC2QXB4Qcl_131: ;
              {
                if  ((!((*w_11).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_140;}
                ;
                XC2QXB4Qcz_141: ;
                if  ((!((*w_11).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_140;}
                ;
                XC2QXB4Qct_138: ;
                {
                  {
                    NI64 k_401 = IL64(0);
                    NB8 X60Qx_833 = nextRun_0_bufycwoyy1(w_11);
                    if  (X60Qx_833) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_401 = (*w_11).i_0;
                          NI64 j_401 = (*w_11).j_0;
                          NI64 si_401 = IL64(1);
                          NI64 sj_401 = IL64(0);
                          NI64 last_401 = ((NI64)(k_401 + (*w_11).n_0));
                          if  (k_401 < last_401) {
                            while  (NIM_TRUE) {
                              {
                                NU8 X60Qx_834;
                                {
                                  NU64 xX60Qh_1927 = ((NU64)xs_34[i_401]);
                                  {
                                    X60Qx_834 = ((NU8)xX60Qh_1927);
                                    returnLabelX60Qh_1929: ;}}
                                outs_118[k_401] = X60Qx_834;
                                i_401 = ((NI64)(i_401 + si_401));
                                j_401 = ((NI64)(j_401 + sj_401));
                                k_401 = ((NI64)(k_401 + IL64(1)));}
                              if (!(k_401 < last_401)) break;}}
                          ;
                          XC2QXB4Qlx_145: ;}
                        X60Qx_833 = nextRun_0_bufycwoyy1(w_11);
                        if (!(X60Qx_833)) break;}}
                    ;
                    XC2QXB4Qlx_143: ;}}
                goto XC2QXB4Qce_139;
                XC2QXB4Qcl_140: ;
                {
                  if  ((!((*w_11).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_149;}
                  ;
                  XC2QXB4Qcz_150: ;
                  if  ((!((*w_11).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_149;}
                  ;
                  XC2QXB4Qct_147: ;
                  {
                    {
                      NI64 k_402 = IL64(0);
                      NB8 X60Qx_835 = nextRun_0_bufycwoyy1(w_11);
                      if  (X60Qx_835) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_402 = (*w_11).i_0;
                            NI64 j_402 = (*w_11).j_0;
                            NI64 si_402 = IL64(0);
                            NI64 sj_402 = IL64(1);
                            NI64 last_402 = ((NI64)(k_402 + (*w_11).n_0));
                            if  (k_402 < last_402) {
                              while  (NIM_TRUE) {
                                {
                                  NU8 X60Qx_836;
                                  {
                                    NU64 xX60Qh_1930 = ((NU64)xs_34[i_402]);
                                    {
                                      X60Qx_836 = ((NU8)xX60Qh_1930);
                                      returnLabelX60Qh_1932: ;}}
                                  outs_118[k_402] = X60Qx_836;
                                  i_402 = ((NI64)(i_402 + si_402));
                                  j_402 = ((NI64)(j_402 + sj_402));
                                  k_402 = ((NI64)(k_402 + IL64(1)));}
                                if (!(k_402 < last_402)) break;}}
                            ;
                            XC2QXB4Qlx_154: ;}
                          X60Qx_835 = nextRun_0_bufycwoyy1(w_11);
                          if (!(X60Qx_835)) break;}}
                      ;
                      XC2QXB4Qlx_152: ;}}
                  goto XC2QXB4Qce_148;
                  XC2QXB4Qcl_149: ;
                  {
                    {
                      NI64 k_403 = IL64(0);
                      NB8 X60Qx_837 = nextRun_0_bufycwoyy1(w_11);
                      if  (X60Qx_837) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_403 = (*w_11).i_0;
                            NI64 j_403 = (*w_11).j_0;
                            NI64 si_403 = (*w_11).si_0;
                            NI64 sj_403 = (*w_11).sj_0;
                            NI64 last_403 = ((NI64)(k_403 + (*w_11).n_0));
                            if  (k_403 < last_403) {
                              while  (NIM_TRUE) {
                                {
                                  NU8 X60Qx_838;
                                  {
                                    NU64 xX60Qh_1933 = ((NU64)xs_34[i_403]);
                                    {
                                      X60Qx_838 = ((NU8)xX60Qh_1933);
                                      returnLabelX60Qh_1935: ;}}
                                  outs_118[k_403] = X60Qx_838;
                                  i_403 = ((NI64)(i_403 + si_403));
                                  j_403 = ((NI64)(j_403 + sj_403));
                                  k_403 = ((NI64)(k_403 + IL64(1)));}
                                if (!(k_403 < last_403)) break;}}
                            ;
                            XC2QXB4Qlx_159: ;}
                          X60Qx_837 = nextRun_0_bufycwoyy1(w_11);
                          if (!(X60Qx_837)) break;}}
                      ;
                      XC2QXB4Qlx_157: ;}}
                  XC2QXB4Qce_148: ;}
                XC2QXB4Qce_139: ;}
              XC2QXB4Qce_130: ;}}
          break;
          case IL64(6):
          {
            {
              NU16* outs_119;
              {
                {
                  outs_119 = (*(&(*o_11).d_00.u16_0)).first_0;
                  returnLabelX60Qh_1938: ;}}
              NI64 outlen_119;
              {
                {
                  outlen_119 = (*(&(*o_11).d_00.u16_0)).count_0;
                  returnLabelX60Qh_1941: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_5 = checkWalk_0_bufycwoyy1((&(*w_11)), xlen_33, ylen_33, outlen_119);
              if  (X60QcanRaise_5) {
                return X60QcanRaise_5;}
              ;
              if  ((!((*w_11).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_163;}
              ;
              XC2QXB4Qcz_164: ;
              if  ((!((*w_11).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_163;}
              ;
              XC2QXB4Qct_161: ;
              {
                {
                  NI64 k_404 = IL64(0);
                  NB8 X60Qx_839 = nextRun_0_bufycwoyy1(w_11);
                  if  (X60Qx_839) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_404 = (*w_11).i_0;
                        NI64 j_404 = (*w_11).j_0;
                        NI64 si_404 = IL64(1);
                        NI64 sj_404 = IL64(1);
                        NI64 last_404 = ((NI64)(k_404 + (*w_11).n_0));
                        if  (k_404 < last_404) {
                          while  (NIM_TRUE) {
                            {
                              NU16 X60Qx_840;
                              {
                                NU64 xX60Qh_1942 = ((NU64)xs_34[i_404]);
                                {
                                  X60Qx_840 = ((NU16)xX60Qh_1942);
                                  returnLabelX60Qh_1944: ;}}
                              outs_119[k_404] = X60Qx_840;
                              i_404 = ((NI64)(i_404 + si_404));
                              j_404 = ((NI64)(j_404 + sj_404));
                              k_404 = ((NI64)(k_404 + IL64(1)));}
                            if (!(k_404 < last_404)) break;}}
                        ;
                        XC2QXB4Qlx_168: ;}
                      X60Qx_839 = nextRun_0_bufycwoyy1(w_11);
                      if (!(X60Qx_839)) break;}}
                  ;
                  XC2QXB4Qlx_166: ;}}
              goto XC2QXB4Qce_162;
              XC2QXB4Qcl_163: ;
              {
                if  ((!((*w_11).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_172;}
                ;
                XC2QXB4Qcz_173: ;
                if  ((!((*w_11).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_172;}
                ;
                XC2QXB4Qct_170: ;
                {
                  {
                    NI64 k_405 = IL64(0);
                    NB8 X60Qx_841 = nextRun_0_bufycwoyy1(w_11);
                    if  (X60Qx_841) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_405 = (*w_11).i_0;
                          NI64 j_405 = (*w_11).j_0;
                          NI64 si_405 = IL64(1);
                          NI64 sj_405 = IL64(0);
                          NI64 last_405 = ((NI64)(k_405 + (*w_11).n_0));
                          if  (k_405 < last_405) {
                            while  (NIM_TRUE) {
                              {
                                NU16 X60Qx_842;
                                {
                                  NU64 xX60Qh_1945 = ((NU64)xs_34[i_405]);
                                  {
                                    X60Qx_842 = ((NU16)xX60Qh_1945);
                                    returnLabelX60Qh_1947: ;}}
                                outs_119[k_405] = X60Qx_842;
                                i_405 = ((NI64)(i_405 + si_405));
                                j_405 = ((NI64)(j_405 + sj_405));
                                k_405 = ((NI64)(k_405 + IL64(1)));}
                              if (!(k_405 < last_405)) break;}}
                          ;
                          XC2QXB4Qlx_177: ;}
                        X60Qx_841 = nextRun_0_bufycwoyy1(w_11);
                        if (!(X60Qx_841)) break;}}
                    ;
                    XC2QXB4Qlx_175: ;}}
                goto XC2QXB4Qce_171;
                XC2QXB4Qcl_172: ;
                {
                  if  ((!((*w_11).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_181;}
                  ;
                  XC2QXB4Qcz_182: ;
                  if  ((!((*w_11).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_181;}
                  ;
                  XC2QXB4Qct_179: ;
                  {
                    {
                      NI64 k_406 = IL64(0);
                      NB8 X60Qx_843 = nextRun_0_bufycwoyy1(w_11);
                      if  (X60Qx_843) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_406 = (*w_11).i_0;
                            NI64 j_406 = (*w_11).j_0;
                            NI64 si_406 = IL64(0);
                            NI64 sj_406 = IL64(1);
                            NI64 last_406 = ((NI64)(k_406 + (*w_11).n_0));
                            if  (k_406 < last_406) {
                              while  (NIM_TRUE) {
                                {
                                  NU16 X60Qx_844;
                                  {
                                    NU64 xX60Qh_1948 = ((NU64)xs_34[i_406]);
                                    {
                                      X60Qx_844 = ((NU16)xX60Qh_1948);
                                      returnLabelX60Qh_1950: ;}}
                                  outs_119[k_406] = X60Qx_844;
                                  i_406 = ((NI64)(i_406 + si_406));
                                  j_406 = ((NI64)(j_406 + sj_406));
                                  k_406 = ((NI64)(k_406 + IL64(1)));}
                                if (!(k_406 < last_406)) break;}}
                            ;
                            XC2QXB4Qlx_186: ;}
                          X60Qx_843 = nextRun_0_bufycwoyy1(w_11);
                          if (!(X60Qx_843)) break;}}
                      ;
                      XC2QXB4Qlx_184: ;}}
                  goto XC2QXB4Qce_180;
                  XC2QXB4Qcl_181: ;
                  {
                    {
                      NI64 k_407 = IL64(0);
                      NB8 X60Qx_845 = nextRun_0_bufycwoyy1(w_11);
                      if  (X60Qx_845) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_407 = (*w_11).i_0;
                            NI64 j_407 = (*w_11).j_0;
                            NI64 si_407 = (*w_11).si_0;
                            NI64 sj_407 = (*w_11).sj_0;
                            NI64 last_407 = ((NI64)(k_407 + (*w_11).n_0));
                            if  (k_407 < last_407) {
                              while  (NIM_TRUE) {
                                {
                                  NU16 X60Qx_846;
                                  {
                                    NU64 xX60Qh_1951 = ((NU64)xs_34[i_407]);
                                    {
                                      X60Qx_846 = ((NU16)xX60Qh_1951);
                                      returnLabelX60Qh_1953: ;}}
                                  outs_119[k_407] = X60Qx_846;
                                  i_407 = ((NI64)(i_407 + si_407));
                                  j_407 = ((NI64)(j_407 + sj_407));
                                  k_407 = ((NI64)(k_407 + IL64(1)));}
                                if (!(k_407 < last_407)) break;}}
                            ;
                            XC2QXB4Qlx_191: ;}
                          X60Qx_845 = nextRun_0_bufycwoyy1(w_11);
                          if (!(X60Qx_845)) break;}}
                      ;
                      XC2QXB4Qlx_189: ;}}
                  XC2QXB4Qce_180: ;}
                XC2QXB4Qce_171: ;}
              XC2QXB4Qce_162: ;}}
          break;
          case IL64(7):
          {
            {
              NU32* outs_120;
              {
                {
                  outs_120 = (*(&(*o_11).d_00.u32_0)).first_0;
                  returnLabelX60Qh_1956: ;}}
              NI64 outlen_120;
              {
                {
                  outlen_120 = (*(&(*o_11).d_00.u32_0)).count_0;
                  returnLabelX60Qh_1959: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_6 = checkWalk_0_bufycwoyy1((&(*w_11)), xlen_33, ylen_33, outlen_120);
              if  (X60QcanRaise_6) {
                return X60QcanRaise_6;}
              ;
              if  ((!((*w_11).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_195;}
              ;
              XC2QXB4Qcz_196: ;
              if  ((!((*w_11).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_195;}
              ;
              XC2QXB4Qct_193: ;
              {
                {
                  NI64 k_408 = IL64(0);
                  NB8 X60Qx_847 = nextRun_0_bufycwoyy1(w_11);
                  if  (X60Qx_847) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_408 = (*w_11).i_0;
                        NI64 j_408 = (*w_11).j_0;
                        NI64 si_408 = IL64(1);
                        NI64 sj_408 = IL64(1);
                        NI64 last_408 = ((NI64)(k_408 + (*w_11).n_0));
                        if  (k_408 < last_408) {
                          while  (NIM_TRUE) {
                            {
                              NU32 X60Qx_848;
                              {
                                NU64 xX60Qh_1960 = ((NU64)xs_34[i_408]);
                                {
                                  X60Qx_848 = ((NU32)xX60Qh_1960);
                                  returnLabelX60Qh_1962: ;}}
                              outs_120[k_408] = X60Qx_848;
                              i_408 = ((NI64)(i_408 + si_408));
                              j_408 = ((NI64)(j_408 + sj_408));
                              k_408 = ((NI64)(k_408 + IL64(1)));}
                            if (!(k_408 < last_408)) break;}}
                        ;
                        XC2QXB4Qlx_200: ;}
                      X60Qx_847 = nextRun_0_bufycwoyy1(w_11);
                      if (!(X60Qx_847)) break;}}
                  ;
                  XC2QXB4Qlx_198: ;}}
              goto XC2QXB4Qce_194;
              XC2QXB4Qcl_195: ;
              {
                if  ((!((*w_11).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_204;}
                ;
                XC2QXB4Qcz_205: ;
                if  ((!((*w_11).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_204;}
                ;
                XC2QXB4Qct_202: ;
                {
                  {
                    NI64 k_409 = IL64(0);
                    NB8 X60Qx_849 = nextRun_0_bufycwoyy1(w_11);
                    if  (X60Qx_849) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_409 = (*w_11).i_0;
                          NI64 j_409 = (*w_11).j_0;
                          NI64 si_409 = IL64(1);
                          NI64 sj_409 = IL64(0);
                          NI64 last_409 = ((NI64)(k_409 + (*w_11).n_0));
                          if  (k_409 < last_409) {
                            while  (NIM_TRUE) {
                              {
                                NU32 X60Qx_850;
                                {
                                  NU64 xX60Qh_1963 = ((NU64)xs_34[i_409]);
                                  {
                                    X60Qx_850 = ((NU32)xX60Qh_1963);
                                    returnLabelX60Qh_1965: ;}}
                                outs_120[k_409] = X60Qx_850;
                                i_409 = ((NI64)(i_409 + si_409));
                                j_409 = ((NI64)(j_409 + sj_409));
                                k_409 = ((NI64)(k_409 + IL64(1)));}
                              if (!(k_409 < last_409)) break;}}
                          ;
                          XC2QXB4Qlx_209: ;}
                        X60Qx_849 = nextRun_0_bufycwoyy1(w_11);
                        if (!(X60Qx_849)) break;}}
                    ;
                    XC2QXB4Qlx_207: ;}}
                goto XC2QXB4Qce_203;
                XC2QXB4Qcl_204: ;
                {
                  if  ((!((*w_11).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_213;}
                  ;
                  XC2QXB4Qcz_214: ;
                  if  ((!((*w_11).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_213;}
                  ;
                  XC2QXB4Qct_211: ;
                  {
                    {
                      NI64 k_410 = IL64(0);
                      NB8 X60Qx_851 = nextRun_0_bufycwoyy1(w_11);
                      if  (X60Qx_851) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_410 = (*w_11).i_0;
                            NI64 j_410 = (*w_11).j_0;
                            NI64 si_410 = IL64(0);
                            NI64 sj_410 = IL64(1);
                            NI64 last_410 = ((NI64)(k_410 + (*w_11).n_0));
                            if  (k_410 < last_410) {
                              while  (NIM_TRUE) {
                                {
                                  NU32 X60Qx_852;
                                  {
                                    NU64 xX60Qh_1966 = ((NU64)xs_34[i_410]);
                                    {
                                      X60Qx_852 = ((NU32)xX60Qh_1966);
                                      returnLabelX60Qh_1968: ;}}
                                  outs_120[k_410] = X60Qx_852;
                                  i_410 = ((NI64)(i_410 + si_410));
                                  j_410 = ((NI64)(j_410 + sj_410));
                                  k_410 = ((NI64)(k_410 + IL64(1)));}
                                if (!(k_410 < last_410)) break;}}
                            ;
                            XC2QXB4Qlx_218: ;}
                          X60Qx_851 = nextRun_0_bufycwoyy1(w_11);
                          if (!(X60Qx_851)) break;}}
                      ;
                      XC2QXB4Qlx_216: ;}}
                  goto XC2QXB4Qce_212;
                  XC2QXB4Qcl_213: ;
                  {
                    {
                      NI64 k_411 = IL64(0);
                      NB8 X60Qx_853 = nextRun_0_bufycwoyy1(w_11);
                      if  (X60Qx_853) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_411 = (*w_11).i_0;
                            NI64 j_411 = (*w_11).j_0;
                            NI64 si_411 = (*w_11).si_0;
                            NI64 sj_411 = (*w_11).sj_0;
                            NI64 last_411 = ((NI64)(k_411 + (*w_11).n_0));
                            if  (k_411 < last_411) {
                              while  (NIM_TRUE) {
                                {
                                  NU32 X60Qx_854;
                                  {
                                    NU64 xX60Qh_1969 = ((NU64)xs_34[i_411]);
                                    {
                                      X60Qx_854 = ((NU32)xX60Qh_1969);
                                      returnLabelX60Qh_1971: ;}}
                                  outs_120[k_411] = X60Qx_854;
                                  i_411 = ((NI64)(i_411 + si_411));
                                  j_411 = ((NI64)(j_411 + sj_411));
                                  k_411 = ((NI64)(k_411 + IL64(1)));}
                                if (!(k_411 < last_411)) break;}}
                            ;
                            XC2QXB4Qlx_223: ;}
                          X60Qx_853 = nextRun_0_bufycwoyy1(w_11);
                          if (!(X60Qx_853)) break;}}
                      ;
                      XC2QXB4Qlx_221: ;}}
                  XC2QXB4Qce_212: ;}
                XC2QXB4Qce_203: ;}
              XC2QXB4Qce_194: ;}}
          break;
          case IL64(8):
          {
            {
              NU64* outs_121;
              {
                {
                  outs_121 = (*(&(*o_11).d_00.u64_0)).first_0;
                  returnLabelX60Qh_1974: ;}}
              NI64 outlen_121;
              {
                {
                  outlen_121 = (*(&(*o_11).d_00.u64_0)).count_0;
                  returnLabelX60Qh_1977: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_7 = checkWalk_0_bufycwoyy1((&(*w_11)), xlen_33, ylen_33, outlen_121);
              if  (X60QcanRaise_7) {
                return X60QcanRaise_7;}
              ;
              if  ((!((*w_11).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_227;}
              ;
              XC2QXB4Qcz_228: ;
              if  ((!((*w_11).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_227;}
              ;
              XC2QXB4Qct_225: ;
              {
                {
                  NI64 k_412 = IL64(0);
                  NB8 X60Qx_855 = nextRun_0_bufycwoyy1(w_11);
                  if  (X60Qx_855) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_412 = (*w_11).i_0;
                        NI64 j_412 = (*w_11).j_0;
                        NI64 si_412 = IL64(1);
                        NI64 sj_412 = IL64(1);
                        NI64 last_412 = ((NI64)(k_412 + (*w_11).n_0));
                        if  (k_412 < last_412) {
                          while  (NIM_TRUE) {
                            {
                              NU64 X60Qx_856;
                              {
                                NU64 xX60Qh_1978 = ((NU64)xs_34[i_412]);
                                {
                                  X60Qx_856 = xX60Qh_1978;
                                  returnLabelX60Qh_1980: ;}}
                              outs_121[k_412] = X60Qx_856;
                              i_412 = ((NI64)(i_412 + si_412));
                              j_412 = ((NI64)(j_412 + sj_412));
                              k_412 = ((NI64)(k_412 + IL64(1)));}
                            if (!(k_412 < last_412)) break;}}
                        ;
                        XC2QXB4Qlx_232: ;}
                      X60Qx_855 = nextRun_0_bufycwoyy1(w_11);
                      if (!(X60Qx_855)) break;}}
                  ;
                  XC2QXB4Qlx_230: ;}}
              goto XC2QXB4Qce_226;
              XC2QXB4Qcl_227: ;
              {
                if  ((!((*w_11).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_236;}
                ;
                XC2QXB4Qcz_237: ;
                if  ((!((*w_11).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_236;}
                ;
                XC2QXB4Qct_234: ;
                {
                  {
                    NI64 k_413 = IL64(0);
                    NB8 X60Qx_857 = nextRun_0_bufycwoyy1(w_11);
                    if  (X60Qx_857) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_413 = (*w_11).i_0;
                          NI64 j_413 = (*w_11).j_0;
                          NI64 si_413 = IL64(1);
                          NI64 sj_413 = IL64(0);
                          NI64 last_413 = ((NI64)(k_413 + (*w_11).n_0));
                          if  (k_413 < last_413) {
                            while  (NIM_TRUE) {
                              {
                                NU64 X60Qx_858;
                                {
                                  NU64 xX60Qh_1981 = ((NU64)xs_34[i_413]);
                                  {
                                    X60Qx_858 = xX60Qh_1981;
                                    returnLabelX60Qh_1983: ;}}
                                outs_121[k_413] = X60Qx_858;
                                i_413 = ((NI64)(i_413 + si_413));
                                j_413 = ((NI64)(j_413 + sj_413));
                                k_413 = ((NI64)(k_413 + IL64(1)));}
                              if (!(k_413 < last_413)) break;}}
                          ;
                          XC2QXB4Qlx_241: ;}
                        X60Qx_857 = nextRun_0_bufycwoyy1(w_11);
                        if (!(X60Qx_857)) break;}}
                    ;
                    XC2QXB4Qlx_239: ;}}
                goto XC2QXB4Qce_235;
                XC2QXB4Qcl_236: ;
                {
                  if  ((!((*w_11).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_245;}
                  ;
                  XC2QXB4Qcz_246: ;
                  if  ((!((*w_11).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_245;}
                  ;
                  XC2QXB4Qct_243: ;
                  {
                    {
                      NI64 k_414 = IL64(0);
                      NB8 X60Qx_859 = nextRun_0_bufycwoyy1(w_11);
                      if  (X60Qx_859) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_414 = (*w_11).i_0;
                            NI64 j_414 = (*w_11).j_0;
                            NI64 si_414 = IL64(0);
                            NI64 sj_414 = IL64(1);
                            NI64 last_414 = ((NI64)(k_414 + (*w_11).n_0));
                            if  (k_414 < last_414) {
                              while  (NIM_TRUE) {
                                {
                                  NU64 X60Qx_860;
                                  {
                                    NU64 xX60Qh_1984 = ((NU64)xs_34[i_414]);
                                    {
                                      X60Qx_860 = xX60Qh_1984;
                                      returnLabelX60Qh_1986: ;}}
                                  outs_121[k_414] = X60Qx_860;
                                  i_414 = ((NI64)(i_414 + si_414));
                                  j_414 = ((NI64)(j_414 + sj_414));
                                  k_414 = ((NI64)(k_414 + IL64(1)));}
                                if (!(k_414 < last_414)) break;}}
                            ;
                            XC2QXB4Qlx_250: ;}
                          X60Qx_859 = nextRun_0_bufycwoyy1(w_11);
                          if (!(X60Qx_859)) break;}}
                      ;
                      XC2QXB4Qlx_248: ;}}
                  goto XC2QXB4Qce_244;
                  XC2QXB4Qcl_245: ;
                  {
                    {
                      NI64 k_415 = IL64(0);
                      NB8 X60Qx_861 = nextRun_0_bufycwoyy1(w_11);
                      if  (X60Qx_861) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_415 = (*w_11).i_0;
                            NI64 j_415 = (*w_11).j_0;
                            NI64 si_415 = (*w_11).si_0;
                            NI64 sj_415 = (*w_11).sj_0;
                            NI64 last_415 = ((NI64)(k_415 + (*w_11).n_0));
                            if  (k_415 < last_415) {
                              while  (NIM_TRUE) {
                                {
                                  NU64 X60Qx_862;
                                  {
                                    NU64 xX60Qh_1987 = ((NU64)xs_34[i_415]);
                                    {
                                      X60Qx_862 = xX60Qh_1987;
                                      returnLabelX60Qh_1989: ;}}
                                  outs_121[k_415] = X60Qx_862;
                                  i_415 = ((NI64)(i_415 + si_415));
                                  j_415 = ((NI64)(j_415 + sj_415));
                                  k_415 = ((NI64)(k_415 + IL64(1)));}
                                if (!(k_415 < last_415)) break;}}
                            ;
                            XC2QXB4Qlx_255: ;}
                          X60Qx_861 = nextRun_0_bufycwoyy1(w_11);
                          if (!(X60Qx_861)) break;}}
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
    case IL64(7):
    {
      {
        NU32* xs_35;
        {
          {
            xs_35 = (*(&(*x_11).d_00.u32_0)).first_0;
            returnLabelX60Qh_1992: ;}}
        NU32* ys_34;
        {
          {
            ys_34 = (*(&(*x_11).d_00.u32_0)).first_0;
            returnLabelX60Qh_1995: ;}}
        NU32* os_26;
        {
          {
            os_26 = (*(&(*x_11).d_00.u32_0)).first_0;
            returnLabelX60Qh_1998: ;}}
        NI64 xlen_34;
        {
          {
            xlen_34 = (*(&(*x_11).d_00.u32_0)).count_0;
            returnLabelX60Qh_2001: ;}}
        NI64 ylen_34;
        {
          {
            ylen_34 = (*(&(*x_11).d_00.u32_0)).count_0;
            returnLabelX60Qh_2004: ;}}
        NI64 olen_34;
        {
          {
            olen_34 = (*(&(*x_11).d_00.u32_0)).count_0;
            returnLabelX60Qh_2007: ;}}
        switch ((*o_11).d_00.dtype_0){
          case IL64(5):
          {
            {
              NU8* outs_122;
              {
                {
                  outs_122 = (*(&(*o_11).d_00.u8_0)).first_0;
                  returnLabelX60Qh_2010: ;}}
              NI64 outlen_122;
              {
                {
                  outlen_122 = (*(&(*o_11).d_00.u8_0)).count_0;
                  returnLabelX60Qh_2013: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_8 = checkWalk_0_bufycwoyy1((&(*w_11)), xlen_34, ylen_34, outlen_122);
              if  (X60QcanRaise_8) {
                return X60QcanRaise_8;}
              ;
              if  ((!((*w_11).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_259;}
              ;
              XC2QXB4Qcz_260: ;
              if  ((!((*w_11).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_259;}
              ;
              XC2QXB4Qct_257: ;
              {
                {
                  NI64 k_416 = IL64(0);
                  NB8 X60Qx_863 = nextRun_0_bufycwoyy1(w_11);
                  if  (X60Qx_863) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_416 = (*w_11).i_0;
                        NI64 j_416 = (*w_11).j_0;
                        NI64 si_416 = IL64(1);
                        NI64 sj_416 = IL64(1);
                        NI64 last_416 = ((NI64)(k_416 + (*w_11).n_0));
                        if  (k_416 < last_416) {
                          while  (NIM_TRUE) {
                            {
                              NU8 X60Qx_864;
                              {
                                NU64 xX60Qh_2014 = ((NU64)xs_35[i_416]);
                                {
                                  X60Qx_864 = ((NU8)xX60Qh_2014);
                                  returnLabelX60Qh_2016: ;}}
                              outs_122[k_416] = X60Qx_864;
                              i_416 = ((NI64)(i_416 + si_416));
                              j_416 = ((NI64)(j_416 + sj_416));
                              k_416 = ((NI64)(k_416 + IL64(1)));}
                            if (!(k_416 < last_416)) break;}}
                        ;
                        XC2QXB4Qlx_264: ;}
                      X60Qx_863 = nextRun_0_bufycwoyy1(w_11);
                      if (!(X60Qx_863)) break;}}
                  ;
                  XC2QXB4Qlx_262: ;}}
              goto XC2QXB4Qce_258;
              XC2QXB4Qcl_259: ;
              {
                if  ((!((*w_11).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_268;}
                ;
                XC2QXB4Qcz_269: ;
                if  ((!((*w_11).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_268;}
                ;
                XC2QXB4Qct_266: ;
                {
                  {
                    NI64 k_417 = IL64(0);
                    NB8 X60Qx_865 = nextRun_0_bufycwoyy1(w_11);
                    if  (X60Qx_865) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_417 = (*w_11).i_0;
                          NI64 j_417 = (*w_11).j_0;
                          NI64 si_417 = IL64(1);
                          NI64 sj_417 = IL64(0);
                          NI64 last_417 = ((NI64)(k_417 + (*w_11).n_0));
                          if  (k_417 < last_417) {
                            while  (NIM_TRUE) {
                              {
                                NU8 X60Qx_866;
                                {
                                  NU64 xX60Qh_2017 = ((NU64)xs_35[i_417]);
                                  {
                                    X60Qx_866 = ((NU8)xX60Qh_2017);
                                    returnLabelX60Qh_2019: ;}}
                                outs_122[k_417] = X60Qx_866;
                                i_417 = ((NI64)(i_417 + si_417));
                                j_417 = ((NI64)(j_417 + sj_417));
                                k_417 = ((NI64)(k_417 + IL64(1)));}
                              if (!(k_417 < last_417)) break;}}
                          ;
                          XC2QXB4Qlx_273: ;}
                        X60Qx_865 = nextRun_0_bufycwoyy1(w_11);
                        if (!(X60Qx_865)) break;}}
                    ;
                    XC2QXB4Qlx_271: ;}}
                goto XC2QXB4Qce_267;
                XC2QXB4Qcl_268: ;
                {
                  if  ((!((*w_11).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_277;}
                  ;
                  XC2QXB4Qcz_278: ;
                  if  ((!((*w_11).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_277;}
                  ;
                  XC2QXB4Qct_275: ;
                  {
                    {
                      NI64 k_418 = IL64(0);
                      NB8 X60Qx_867 = nextRun_0_bufycwoyy1(w_11);
                      if  (X60Qx_867) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_418 = (*w_11).i_0;
                            NI64 j_418 = (*w_11).j_0;
                            NI64 si_418 = IL64(0);
                            NI64 sj_418 = IL64(1);
                            NI64 last_418 = ((NI64)(k_418 + (*w_11).n_0));
                            if  (k_418 < last_418) {
                              while  (NIM_TRUE) {
                                {
                                  NU8 X60Qx_868;
                                  {
                                    NU64 xX60Qh_2020 = ((NU64)xs_35[i_418]);
                                    {
                                      X60Qx_868 = ((NU8)xX60Qh_2020);
                                      returnLabelX60Qh_2022: ;}}
                                  outs_122[k_418] = X60Qx_868;
                                  i_418 = ((NI64)(i_418 + si_418));
                                  j_418 = ((NI64)(j_418 + sj_418));
                                  k_418 = ((NI64)(k_418 + IL64(1)));}
                                if (!(k_418 < last_418)) break;}}
                            ;
                            XC2QXB4Qlx_282: ;}
                          X60Qx_867 = nextRun_0_bufycwoyy1(w_11);
                          if (!(X60Qx_867)) break;}}
                      ;
                      XC2QXB4Qlx_280: ;}}
                  goto XC2QXB4Qce_276;
                  XC2QXB4Qcl_277: ;
                  {
                    {
                      NI64 k_419 = IL64(0);
                      NB8 X60Qx_869 = nextRun_0_bufycwoyy1(w_11);
                      if  (X60Qx_869) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_419 = (*w_11).i_0;
                            NI64 j_419 = (*w_11).j_0;
                            NI64 si_419 = (*w_11).si_0;
                            NI64 sj_419 = (*w_11).sj_0;
                            NI64 last_419 = ((NI64)(k_419 + (*w_11).n_0));
                            if  (k_419 < last_419) {
                              while  (NIM_TRUE) {
                                {
                                  NU8 X60Qx_870;
                                  {
                                    NU64 xX60Qh_2023 = ((NU64)xs_35[i_419]);
                                    {
                                      X60Qx_870 = ((NU8)xX60Qh_2023);
                                      returnLabelX60Qh_2025: ;}}
                                  outs_122[k_419] = X60Qx_870;
                                  i_419 = ((NI64)(i_419 + si_419));
                                  j_419 = ((NI64)(j_419 + sj_419));
                                  k_419 = ((NI64)(k_419 + IL64(1)));}
                                if (!(k_419 < last_419)) break;}}
                            ;
                            XC2QXB4Qlx_287: ;}
                          X60Qx_869 = nextRun_0_bufycwoyy1(w_11);
                          if (!(X60Qx_869)) break;}}
                      ;
                      XC2QXB4Qlx_285: ;}}
                  XC2QXB4Qce_276: ;}
                XC2QXB4Qce_267: ;}
              XC2QXB4Qce_258: ;}}
          break;
          case IL64(6):
          {
            {
              NU16* outs_123;
              {
                {
                  outs_123 = (*(&(*o_11).d_00.u16_0)).first_0;
                  returnLabelX60Qh_2028: ;}}
              NI64 outlen_123;
              {
                {
                  outlen_123 = (*(&(*o_11).d_00.u16_0)).count_0;
                  returnLabelX60Qh_2031: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_9 = checkWalk_0_bufycwoyy1((&(*w_11)), xlen_34, ylen_34, outlen_123);
              if  (X60QcanRaise_9) {
                return X60QcanRaise_9;}
              ;
              if  ((!((*w_11).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_291;}
              ;
              XC2QXB4Qcz_292: ;
              if  ((!((*w_11).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_291;}
              ;
              XC2QXB4Qct_289: ;
              {
                {
                  NI64 k_420 = IL64(0);
                  NB8 X60Qx_871 = nextRun_0_bufycwoyy1(w_11);
                  if  (X60Qx_871) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_420 = (*w_11).i_0;
                        NI64 j_420 = (*w_11).j_0;
                        NI64 si_420 = IL64(1);
                        NI64 sj_420 = IL64(1);
                        NI64 last_420 = ((NI64)(k_420 + (*w_11).n_0));
                        if  (k_420 < last_420) {
                          while  (NIM_TRUE) {
                            {
                              NU16 X60Qx_872;
                              {
                                NU64 xX60Qh_2032 = ((NU64)xs_35[i_420]);
                                {
                                  X60Qx_872 = ((NU16)xX60Qh_2032);
                                  returnLabelX60Qh_2034: ;}}
                              outs_123[k_420] = X60Qx_872;
                              i_420 = ((NI64)(i_420 + si_420));
                              j_420 = ((NI64)(j_420 + sj_420));
                              k_420 = ((NI64)(k_420 + IL64(1)));}
                            if (!(k_420 < last_420)) break;}}
                        ;
                        XC2QXB4Qlx_296: ;}
                      X60Qx_871 = nextRun_0_bufycwoyy1(w_11);
                      if (!(X60Qx_871)) break;}}
                  ;
                  XC2QXB4Qlx_294: ;}}
              goto XC2QXB4Qce_290;
              XC2QXB4Qcl_291: ;
              {
                if  ((!((*w_11).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_300;}
                ;
                XC2QXB4Qcz_301: ;
                if  ((!((*w_11).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_300;}
                ;
                XC2QXB4Qct_298: ;
                {
                  {
                    NI64 k_421 = IL64(0);
                    NB8 X60Qx_873 = nextRun_0_bufycwoyy1(w_11);
                    if  (X60Qx_873) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_421 = (*w_11).i_0;
                          NI64 j_421 = (*w_11).j_0;
                          NI64 si_421 = IL64(1);
                          NI64 sj_421 = IL64(0);
                          NI64 last_421 = ((NI64)(k_421 + (*w_11).n_0));
                          if  (k_421 < last_421) {
                            while  (NIM_TRUE) {
                              {
                                NU16 X60Qx_874;
                                {
                                  NU64 xX60Qh_2035 = ((NU64)xs_35[i_421]);
                                  {
                                    X60Qx_874 = ((NU16)xX60Qh_2035);
                                    returnLabelX60Qh_2037: ;}}
                                outs_123[k_421] = X60Qx_874;
                                i_421 = ((NI64)(i_421 + si_421));
                                j_421 = ((NI64)(j_421 + sj_421));
                                k_421 = ((NI64)(k_421 + IL64(1)));}
                              if (!(k_421 < last_421)) break;}}
                          ;
                          XC2QXB4Qlx_305: ;}
                        X60Qx_873 = nextRun_0_bufycwoyy1(w_11);
                        if (!(X60Qx_873)) break;}}
                    ;
                    XC2QXB4Qlx_303: ;}}
                goto XC2QXB4Qce_299;
                XC2QXB4Qcl_300: ;
                {
                  if  ((!((*w_11).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_309;}
                  ;
                  XC2QXB4Qcz_310: ;
                  if  ((!((*w_11).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_309;}
                  ;
                  XC2QXB4Qct_307: ;
                  {
                    {
                      NI64 k_422 = IL64(0);
                      NB8 X60Qx_875 = nextRun_0_bufycwoyy1(w_11);
                      if  (X60Qx_875) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_422 = (*w_11).i_0;
                            NI64 j_422 = (*w_11).j_0;
                            NI64 si_422 = IL64(0);
                            NI64 sj_422 = IL64(1);
                            NI64 last_422 = ((NI64)(k_422 + (*w_11).n_0));
                            if  (k_422 < last_422) {
                              while  (NIM_TRUE) {
                                {
                                  NU16 X60Qx_876;
                                  {
                                    NU64 xX60Qh_2038 = ((NU64)xs_35[i_422]);
                                    {
                                      X60Qx_876 = ((NU16)xX60Qh_2038);
                                      returnLabelX60Qh_2040: ;}}
                                  outs_123[k_422] = X60Qx_876;
                                  i_422 = ((NI64)(i_422 + si_422));
                                  j_422 = ((NI64)(j_422 + sj_422));
                                  k_422 = ((NI64)(k_422 + IL64(1)));}
                                if (!(k_422 < last_422)) break;}}
                            ;
                            XC2QXB4Qlx_314: ;}
                          X60Qx_875 = nextRun_0_bufycwoyy1(w_11);
                          if (!(X60Qx_875)) break;}}
                      ;
                      XC2QXB4Qlx_312: ;}}
                  goto XC2QXB4Qce_308;
                  XC2QXB4Qcl_309: ;
                  {
                    {
                      NI64 k_423 = IL64(0);
                      NB8 X60Qx_877 = nextRun_0_bufycwoyy1(w_11);
                      if  (X60Qx_877) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_423 = (*w_11).i_0;
                            NI64 j_423 = (*w_11).j_0;
                            NI64 si_423 = (*w_11).si_0;
                            NI64 sj_423 = (*w_11).sj_0;
                            NI64 last_423 = ((NI64)(k_423 + (*w_11).n_0));
                            if  (k_423 < last_423) {
                              while  (NIM_TRUE) {
                                {
                                  NU16 X60Qx_878;
                                  {
                                    NU64 xX60Qh_2041 = ((NU64)xs_35[i_423]);
                                    {
                                      X60Qx_878 = ((NU16)xX60Qh_2041);
                                      returnLabelX60Qh_2043: ;}}
                                  outs_123[k_423] = X60Qx_878;
                                  i_423 = ((NI64)(i_423 + si_423));
                                  j_423 = ((NI64)(j_423 + sj_423));
                                  k_423 = ((NI64)(k_423 + IL64(1)));}
                                if (!(k_423 < last_423)) break;}}
                            ;
                            XC2QXB4Qlx_319: ;}
                          X60Qx_877 = nextRun_0_bufycwoyy1(w_11);
                          if (!(X60Qx_877)) break;}}
                      ;
                      XC2QXB4Qlx_317: ;}}
                  XC2QXB4Qce_308: ;}
                XC2QXB4Qce_299: ;}
              XC2QXB4Qce_290: ;}}
          break;
          case IL64(7):
          {
            {
              NU32* outs_124;
              {
                {
                  outs_124 = (*(&(*o_11).d_00.u32_0)).first_0;
                  returnLabelX60Qh_2046: ;}}
              NI64 outlen_124;
              {
                {
                  outlen_124 = (*(&(*o_11).d_00.u32_0)).count_0;
                  returnLabelX60Qh_2049: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_10 = checkWalk_0_bufycwoyy1((&(*w_11)), xlen_34, ylen_34, outlen_124);
              if  (X60QcanRaise_10) {
                return X60QcanRaise_10;}
              ;
              if  ((!((*w_11).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_323;}
              ;
              XC2QXB4Qcz_324: ;
              if  ((!((*w_11).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_323;}
              ;
              XC2QXB4Qct_321: ;
              {
                {
                  NI64 k_424 = IL64(0);
                  NB8 X60Qx_879 = nextRun_0_bufycwoyy1(w_11);
                  if  (X60Qx_879) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_424 = (*w_11).i_0;
                        NI64 j_424 = (*w_11).j_0;
                        NI64 si_424 = IL64(1);
                        NI64 sj_424 = IL64(1);
                        NI64 last_424 = ((NI64)(k_424 + (*w_11).n_0));
                        if  (k_424 < last_424) {
                          while  (NIM_TRUE) {
                            {
                              NU32 X60Qx_880;
                              {
                                NU64 xX60Qh_2050 = ((NU64)xs_35[i_424]);
                                {
                                  X60Qx_880 = ((NU32)xX60Qh_2050);
                                  returnLabelX60Qh_2052: ;}}
                              outs_124[k_424] = X60Qx_880;
                              i_424 = ((NI64)(i_424 + si_424));
                              j_424 = ((NI64)(j_424 + sj_424));
                              k_424 = ((NI64)(k_424 + IL64(1)));}
                            if (!(k_424 < last_424)) break;}}
                        ;
                        XC2QXB4Qlx_328: ;}
                      X60Qx_879 = nextRun_0_bufycwoyy1(w_11);
                      if (!(X60Qx_879)) break;}}
                  ;
                  XC2QXB4Qlx_326: ;}}
              goto XC2QXB4Qce_322;
              XC2QXB4Qcl_323: ;
              {
                if  ((!((*w_11).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_332;}
                ;
                XC2QXB4Qcz_333: ;
                if  ((!((*w_11).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_332;}
                ;
                XC2QXB4Qct_330: ;
                {
                  {
                    NI64 k_425 = IL64(0);
                    NB8 X60Qx_881 = nextRun_0_bufycwoyy1(w_11);
                    if  (X60Qx_881) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_425 = (*w_11).i_0;
                          NI64 j_425 = (*w_11).j_0;
                          NI64 si_425 = IL64(1);
                          NI64 sj_425 = IL64(0);
                          NI64 last_425 = ((NI64)(k_425 + (*w_11).n_0));
                          if  (k_425 < last_425) {
                            while  (NIM_TRUE) {
                              {
                                NU32 X60Qx_882;
                                {
                                  NU64 xX60Qh_2053 = ((NU64)xs_35[i_425]);
                                  {
                                    X60Qx_882 = ((NU32)xX60Qh_2053);
                                    returnLabelX60Qh_2055: ;}}
                                outs_124[k_425] = X60Qx_882;
                                i_425 = ((NI64)(i_425 + si_425));
                                j_425 = ((NI64)(j_425 + sj_425));
                                k_425 = ((NI64)(k_425 + IL64(1)));}
                              if (!(k_425 < last_425)) break;}}
                          ;
                          XC2QXB4Qlx_337: ;}
                        X60Qx_881 = nextRun_0_bufycwoyy1(w_11);
                        if (!(X60Qx_881)) break;}}
                    ;
                    XC2QXB4Qlx_335: ;}}
                goto XC2QXB4Qce_331;
                XC2QXB4Qcl_332: ;
                {
                  if  ((!((*w_11).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_341;}
                  ;
                  XC2QXB4Qcz_342: ;
                  if  ((!((*w_11).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_341;}
                  ;
                  XC2QXB4Qct_339: ;
                  {
                    {
                      NI64 k_426 = IL64(0);
                      NB8 X60Qx_883 = nextRun_0_bufycwoyy1(w_11);
                      if  (X60Qx_883) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_426 = (*w_11).i_0;
                            NI64 j_426 = (*w_11).j_0;
                            NI64 si_426 = IL64(0);
                            NI64 sj_426 = IL64(1);
                            NI64 last_426 = ((NI64)(k_426 + (*w_11).n_0));
                            if  (k_426 < last_426) {
                              while  (NIM_TRUE) {
                                {
                                  NU32 X60Qx_884;
                                  {
                                    NU64 xX60Qh_2056 = ((NU64)xs_35[i_426]);
                                    {
                                      X60Qx_884 = ((NU32)xX60Qh_2056);
                                      returnLabelX60Qh_2058: ;}}
                                  outs_124[k_426] = X60Qx_884;
                                  i_426 = ((NI64)(i_426 + si_426));
                                  j_426 = ((NI64)(j_426 + sj_426));
                                  k_426 = ((NI64)(k_426 + IL64(1)));}
                                if (!(k_426 < last_426)) break;}}
                            ;
                            XC2QXB4Qlx_346: ;}
                          X60Qx_883 = nextRun_0_bufycwoyy1(w_11);
                          if (!(X60Qx_883)) break;}}
                      ;
                      XC2QXB4Qlx_344: ;}}
                  goto XC2QXB4Qce_340;
                  XC2QXB4Qcl_341: ;
                  {
                    {
                      NI64 k_427 = IL64(0);
                      NB8 X60Qx_885 = nextRun_0_bufycwoyy1(w_11);
                      if  (X60Qx_885) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_427 = (*w_11).i_0;
                            NI64 j_427 = (*w_11).j_0;
                            NI64 si_427 = (*w_11).si_0;
                            NI64 sj_427 = (*w_11).sj_0;
                            NI64 last_427 = ((NI64)(k_427 + (*w_11).n_0));
                            if  (k_427 < last_427) {
                              while  (NIM_TRUE) {
                                {
                                  NU32 X60Qx_886;
                                  {
                                    NU64 xX60Qh_2059 = ((NU64)xs_35[i_427]);
                                    {
                                      X60Qx_886 = ((NU32)xX60Qh_2059);
                                      returnLabelX60Qh_2061: ;}}
                                  outs_124[k_427] = X60Qx_886;
                                  i_427 = ((NI64)(i_427 + si_427));
                                  j_427 = ((NI64)(j_427 + sj_427));
                                  k_427 = ((NI64)(k_427 + IL64(1)));}
                                if (!(k_427 < last_427)) break;}}
                            ;
                            XC2QXB4Qlx_351: ;}
                          X60Qx_885 = nextRun_0_bufycwoyy1(w_11);
                          if (!(X60Qx_885)) break;}}
                      ;
                      XC2QXB4Qlx_349: ;}}
                  XC2QXB4Qce_340: ;}
                XC2QXB4Qce_331: ;}
              XC2QXB4Qce_322: ;}}
          break;
          case IL64(8):
          {
            {
              NU64* outs_125;
              {
                {
                  outs_125 = (*(&(*o_11).d_00.u64_0)).first_0;
                  returnLabelX60Qh_2064: ;}}
              NI64 outlen_125;
              {
                {
                  outlen_125 = (*(&(*o_11).d_00.u64_0)).count_0;
                  returnLabelX60Qh_2067: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_11 = checkWalk_0_bufycwoyy1((&(*w_11)), xlen_34, ylen_34, outlen_125);
              if  (X60QcanRaise_11) {
                return X60QcanRaise_11;}
              ;
              if  ((!((*w_11).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_355;}
              ;
              XC2QXB4Qcz_356: ;
              if  ((!((*w_11).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_355;}
              ;
              XC2QXB4Qct_353: ;
              {
                {
                  NI64 k_428 = IL64(0);
                  NB8 X60Qx_887 = nextRun_0_bufycwoyy1(w_11);
                  if  (X60Qx_887) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_428 = (*w_11).i_0;
                        NI64 j_428 = (*w_11).j_0;
                        NI64 si_428 = IL64(1);
                        NI64 sj_428 = IL64(1);
                        NI64 last_428 = ((NI64)(k_428 + (*w_11).n_0));
                        if  (k_428 < last_428) {
                          while  (NIM_TRUE) {
                            {
                              NU64 X60Qx_888;
                              {
                                NU64 xX60Qh_2068 = ((NU64)xs_35[i_428]);
                                {
                                  X60Qx_888 = xX60Qh_2068;
                                  returnLabelX60Qh_2070: ;}}
                              outs_125[k_428] = X60Qx_888;
                              i_428 = ((NI64)(i_428 + si_428));
                              j_428 = ((NI64)(j_428 + sj_428));
                              k_428 = ((NI64)(k_428 + IL64(1)));}
                            if (!(k_428 < last_428)) break;}}
                        ;
                        XC2QXB4Qlx_360: ;}
                      X60Qx_887 = nextRun_0_bufycwoyy1(w_11);
                      if (!(X60Qx_887)) break;}}
                  ;
                  XC2QXB4Qlx_358: ;}}
              goto XC2QXB4Qce_354;
              XC2QXB4Qcl_355: ;
              {
                if  ((!((*w_11).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_364;}
                ;
                XC2QXB4Qcz_365: ;
                if  ((!((*w_11).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_364;}
                ;
                XC2QXB4Qct_362: ;
                {
                  {
                    NI64 k_429 = IL64(0);
                    NB8 X60Qx_889 = nextRun_0_bufycwoyy1(w_11);
                    if  (X60Qx_889) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_429 = (*w_11).i_0;
                          NI64 j_429 = (*w_11).j_0;
                          NI64 si_429 = IL64(1);
                          NI64 sj_429 = IL64(0);
                          NI64 last_429 = ((NI64)(k_429 + (*w_11).n_0));
                          if  (k_429 < last_429) {
                            while  (NIM_TRUE) {
                              {
                                NU64 X60Qx_890;
                                {
                                  NU64 xX60Qh_2071 = ((NU64)xs_35[i_429]);
                                  {
                                    X60Qx_890 = xX60Qh_2071;
                                    returnLabelX60Qh_2073: ;}}
                                outs_125[k_429] = X60Qx_890;
                                i_429 = ((NI64)(i_429 + si_429));
                                j_429 = ((NI64)(j_429 + sj_429));
                                k_429 = ((NI64)(k_429 + IL64(1)));}
                              if (!(k_429 < last_429)) break;}}
                          ;
                          XC2QXB4Qlx_369: ;}
                        X60Qx_889 = nextRun_0_bufycwoyy1(w_11);
                        if (!(X60Qx_889)) break;}}
                    ;
                    XC2QXB4Qlx_367: ;}}
                goto XC2QXB4Qce_363;
                XC2QXB4Qcl_364: ;
                {
                  if  ((!((*w_11).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_373;}
                  ;
                  XC2QXB4Qcz_374: ;
                  if  ((!((*w_11).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_373;}
                  ;
                  XC2QXB4Qct_371: ;
                  {
                    {
                      NI64 k_430 = IL64(0);
                      NB8 X60Qx_891 = nextRun_0_bufycwoyy1(w_11);
                      if  (X60Qx_891) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_430 = (*w_11).i_0;
                            NI64 j_430 = (*w_11).j_0;
                            NI64 si_430 = IL64(0);
                            NI64 sj_430 = IL64(1);
                            NI64 last_430 = ((NI64)(k_430 + (*w_11).n_0));
                            if  (k_430 < last_430) {
                              while  (NIM_TRUE) {
                                {
                                  NU64 X60Qx_892;
                                  {
                                    NU64 xX60Qh_2074 = ((NU64)xs_35[i_430]);
                                    {
                                      X60Qx_892 = xX60Qh_2074;
                                      returnLabelX60Qh_2076: ;}}
                                  outs_125[k_430] = X60Qx_892;
                                  i_430 = ((NI64)(i_430 + si_430));
                                  j_430 = ((NI64)(j_430 + sj_430));
                                  k_430 = ((NI64)(k_430 + IL64(1)));}
                                if (!(k_430 < last_430)) break;}}
                            ;
                            XC2QXB4Qlx_378: ;}
                          X60Qx_891 = nextRun_0_bufycwoyy1(w_11);
                          if (!(X60Qx_891)) break;}}
                      ;
                      XC2QXB4Qlx_376: ;}}
                  goto XC2QXB4Qce_372;
                  XC2QXB4Qcl_373: ;
                  {
                    {
                      NI64 k_431 = IL64(0);
                      NB8 X60Qx_893 = nextRun_0_bufycwoyy1(w_11);
                      if  (X60Qx_893) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_431 = (*w_11).i_0;
                            NI64 j_431 = (*w_11).j_0;
                            NI64 si_431 = (*w_11).si_0;
                            NI64 sj_431 = (*w_11).sj_0;
                            NI64 last_431 = ((NI64)(k_431 + (*w_11).n_0));
                            if  (k_431 < last_431) {
                              while  (NIM_TRUE) {
                                {
                                  NU64 X60Qx_894;
                                  {
                                    NU64 xX60Qh_2077 = ((NU64)xs_35[i_431]);
                                    {
                                      X60Qx_894 = xX60Qh_2077;
                                      returnLabelX60Qh_2079: ;}}
                                  outs_125[k_431] = X60Qx_894;
                                  i_431 = ((NI64)(i_431 + si_431));
                                  j_431 = ((NI64)(j_431 + sj_431));
                                  k_431 = ((NI64)(k_431 + IL64(1)));}
                                if (!(k_431 < last_431)) break;}}
                            ;
                            XC2QXB4Qlx_383: ;}
                          X60Qx_893 = nextRun_0_bufycwoyy1(w_11);
                          if (!(X60Qx_893)) break;}}
                      ;
                      XC2QXB4Qlx_381: ;}}
                  XC2QXB4Qce_372: ;}
                XC2QXB4Qce_363: ;}
              XC2QXB4Qce_354: ;}}
          break;
          default:
          {
            {
              }}
          break;}}}
    break;
    case IL64(8):
    {
      {
        NU64* xs_36;
        {
          {
            xs_36 = (*(&(*x_11).d_00.u64_0)).first_0;
            returnLabelX60Qh_2082: ;}}
        NU64* ys_35;
        {
          {
            ys_35 = (*(&(*x_11).d_00.u64_0)).first_0;
            returnLabelX60Qh_2085: ;}}
        NU64* os_27;
        {
          {
            os_27 = (*(&(*x_11).d_00.u64_0)).first_0;
            returnLabelX60Qh_2088: ;}}
        NI64 xlen_35;
        {
          {
            xlen_35 = (*(&(*x_11).d_00.u64_0)).count_0;
            returnLabelX60Qh_2091: ;}}
        NI64 ylen_35;
        {
          {
            ylen_35 = (*(&(*x_11).d_00.u64_0)).count_0;
            returnLabelX60Qh_2094: ;}}
        NI64 olen_35;
        {
          {
            olen_35 = (*(&(*x_11).d_00.u64_0)).count_0;
            returnLabelX60Qh_2097: ;}}
        switch ((*o_11).d_00.dtype_0){
          case IL64(5):
          {
            {
              NU8* outs_126;
              {
                {
                  outs_126 = (*(&(*o_11).d_00.u8_0)).first_0;
                  returnLabelX60Qh_2100: ;}}
              NI64 outlen_126;
              {
                {
                  outlen_126 = (*(&(*o_11).d_00.u8_0)).count_0;
                  returnLabelX60Qh_2103: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_12 = checkWalk_0_bufycwoyy1((&(*w_11)), xlen_35, ylen_35, outlen_126);
              if  (X60QcanRaise_12) {
                return X60QcanRaise_12;}
              ;
              if  ((!((*w_11).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_387;}
              ;
              XC2QXB4Qcz_388: ;
              if  ((!((*w_11).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_387;}
              ;
              XC2QXB4Qct_385: ;
              {
                {
                  NI64 k_432 = IL64(0);
                  NB8 X60Qx_895 = nextRun_0_bufycwoyy1(w_11);
                  if  (X60Qx_895) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_432 = (*w_11).i_0;
                        NI64 j_432 = (*w_11).j_0;
                        NI64 si_432 = IL64(1);
                        NI64 sj_432 = IL64(1);
                        NI64 last_432 = ((NI64)(k_432 + (*w_11).n_0));
                        if  (k_432 < last_432) {
                          while  (NIM_TRUE) {
                            {
                              NU8 X60Qx_896;
                              {
                                {
                                  X60Qx_896 = ((NU8)xs_36[i_432]);
                                  returnLabelX60Qh_2106: ;}}
                              outs_126[k_432] = X60Qx_896;
                              i_432 = ((NI64)(i_432 + si_432));
                              j_432 = ((NI64)(j_432 + sj_432));
                              k_432 = ((NI64)(k_432 + IL64(1)));}
                            if (!(k_432 < last_432)) break;}}
                        ;
                        XC2QXB4Qlx_392: ;}
                      X60Qx_895 = nextRun_0_bufycwoyy1(w_11);
                      if (!(X60Qx_895)) break;}}
                  ;
                  XC2QXB4Qlx_390: ;}}
              goto XC2QXB4Qce_386;
              XC2QXB4Qcl_387: ;
              {
                if  ((!((*w_11).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_396;}
                ;
                XC2QXB4Qcz_397: ;
                if  ((!((*w_11).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_396;}
                ;
                XC2QXB4Qct_394: ;
                {
                  {
                    NI64 k_433 = IL64(0);
                    NB8 X60Qx_897 = nextRun_0_bufycwoyy1(w_11);
                    if  (X60Qx_897) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_433 = (*w_11).i_0;
                          NI64 j_433 = (*w_11).j_0;
                          NI64 si_433 = IL64(1);
                          NI64 sj_433 = IL64(0);
                          NI64 last_433 = ((NI64)(k_433 + (*w_11).n_0));
                          if  (k_433 < last_433) {
                            while  (NIM_TRUE) {
                              {
                                NU8 X60Qx_898;
                                {
                                  {
                                    X60Qx_898 = ((NU8)xs_36[i_433]);
                                    returnLabelX60Qh_2109: ;}}
                                outs_126[k_433] = X60Qx_898;
                                i_433 = ((NI64)(i_433 + si_433));
                                j_433 = ((NI64)(j_433 + sj_433));
                                k_433 = ((NI64)(k_433 + IL64(1)));}
                              if (!(k_433 < last_433)) break;}}
                          ;
                          XC2QXB4Qlx_401: ;}
                        X60Qx_897 = nextRun_0_bufycwoyy1(w_11);
                        if (!(X60Qx_897)) break;}}
                    ;
                    XC2QXB4Qlx_399: ;}}
                goto XC2QXB4Qce_395;
                XC2QXB4Qcl_396: ;
                {
                  if  ((!((*w_11).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_405;}
                  ;
                  XC2QXB4Qcz_406: ;
                  if  ((!((*w_11).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_405;}
                  ;
                  XC2QXB4Qct_403: ;
                  {
                    {
                      NI64 k_434 = IL64(0);
                      NB8 X60Qx_899 = nextRun_0_bufycwoyy1(w_11);
                      if  (X60Qx_899) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_434 = (*w_11).i_0;
                            NI64 j_434 = (*w_11).j_0;
                            NI64 si_434 = IL64(0);
                            NI64 sj_434 = IL64(1);
                            NI64 last_434 = ((NI64)(k_434 + (*w_11).n_0));
                            if  (k_434 < last_434) {
                              while  (NIM_TRUE) {
                                {
                                  NU8 X60Qx_900;
                                  {
                                    {
                                      X60Qx_900 = ((NU8)xs_36[i_434]);
                                      returnLabelX60Qh_2112: ;}}
                                  outs_126[k_434] = X60Qx_900;
                                  i_434 = ((NI64)(i_434 + si_434));
                                  j_434 = ((NI64)(j_434 + sj_434));
                                  k_434 = ((NI64)(k_434 + IL64(1)));}
                                if (!(k_434 < last_434)) break;}}
                            ;
                            XC2QXB4Qlx_410: ;}
                          X60Qx_899 = nextRun_0_bufycwoyy1(w_11);
                          if (!(X60Qx_899)) break;}}
                      ;
                      XC2QXB4Qlx_408: ;}}
                  goto XC2QXB4Qce_404;
                  XC2QXB4Qcl_405: ;
                  {
                    {
                      NI64 k_435 = IL64(0);
                      NB8 X60Qx_901 = nextRun_0_bufycwoyy1(w_11);
                      if  (X60Qx_901) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_435 = (*w_11).i_0;
                            NI64 j_435 = (*w_11).j_0;
                            NI64 si_435 = (*w_11).si_0;
                            NI64 sj_435 = (*w_11).sj_0;
                            NI64 last_435 = ((NI64)(k_435 + (*w_11).n_0));
                            if  (k_435 < last_435) {
                              while  (NIM_TRUE) {
                                {
                                  NU8 X60Qx_902;
                                  {
                                    {
                                      X60Qx_902 = ((NU8)xs_36[i_435]);
                                      returnLabelX60Qh_2115: ;}}
                                  outs_126[k_435] = X60Qx_902;
                                  i_435 = ((NI64)(i_435 + si_435));
                                  j_435 = ((NI64)(j_435 + sj_435));
                                  k_435 = ((NI64)(k_435 + IL64(1)));}
                                if (!(k_435 < last_435)) break;}}
                            ;
                            XC2QXB4Qlx_415: ;}
                          X60Qx_901 = nextRun_0_bufycwoyy1(w_11);
                          if (!(X60Qx_901)) break;}}
                      ;
                      XC2QXB4Qlx_413: ;}}
                  XC2QXB4Qce_404: ;}
                XC2QXB4Qce_395: ;}
              XC2QXB4Qce_386: ;}}
          break;
          case IL64(6):
          {
            {
              NU16* outs_127;
              {
                {
                  outs_127 = (*(&(*o_11).d_00.u16_0)).first_0;
                  returnLabelX60Qh_2118: ;}}
              NI64 outlen_127;
              {
                {
                  outlen_127 = (*(&(*o_11).d_00.u16_0)).count_0;
                  returnLabelX60Qh_2121: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_13 = checkWalk_0_bufycwoyy1((&(*w_11)), xlen_35, ylen_35, outlen_127);
              if  (X60QcanRaise_13) {
                return X60QcanRaise_13;}
              ;
              if  ((!((*w_11).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_419;}
              ;
              XC2QXB4Qcz_420: ;
              if  ((!((*w_11).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_419;}
              ;
              XC2QXB4Qct_417: ;
              {
                {
                  NI64 k_436 = IL64(0);
                  NB8 X60Qx_903 = nextRun_0_bufycwoyy1(w_11);
                  if  (X60Qx_903) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_436 = (*w_11).i_0;
                        NI64 j_436 = (*w_11).j_0;
                        NI64 si_436 = IL64(1);
                        NI64 sj_436 = IL64(1);
                        NI64 last_436 = ((NI64)(k_436 + (*w_11).n_0));
                        if  (k_436 < last_436) {
                          while  (NIM_TRUE) {
                            {
                              NU16 X60Qx_904;
                              {
                                {
                                  X60Qx_904 = ((NU16)xs_36[i_436]);
                                  returnLabelX60Qh_2124: ;}}
                              outs_127[k_436] = X60Qx_904;
                              i_436 = ((NI64)(i_436 + si_436));
                              j_436 = ((NI64)(j_436 + sj_436));
                              k_436 = ((NI64)(k_436 + IL64(1)));}
                            if (!(k_436 < last_436)) break;}}
                        ;
                        XC2QXB4Qlx_424: ;}
                      X60Qx_903 = nextRun_0_bufycwoyy1(w_11);
                      if (!(X60Qx_903)) break;}}
                  ;
                  XC2QXB4Qlx_422: ;}}
              goto XC2QXB4Qce_418;
              XC2QXB4Qcl_419: ;
              {
                if  ((!((*w_11).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_428;}
                ;
                XC2QXB4Qcz_429: ;
                if  ((!((*w_11).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_428;}
                ;
                XC2QXB4Qct_426: ;
                {
                  {
                    NI64 k_437 = IL64(0);
                    NB8 X60Qx_905 = nextRun_0_bufycwoyy1(w_11);
                    if  (X60Qx_905) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_437 = (*w_11).i_0;
                          NI64 j_437 = (*w_11).j_0;
                          NI64 si_437 = IL64(1);
                          NI64 sj_437 = IL64(0);
                          NI64 last_437 = ((NI64)(k_437 + (*w_11).n_0));
                          if  (k_437 < last_437) {
                            while  (NIM_TRUE) {
                              {
                                NU16 X60Qx_906;
                                {
                                  {
                                    X60Qx_906 = ((NU16)xs_36[i_437]);
                                    returnLabelX60Qh_2127: ;}}
                                outs_127[k_437] = X60Qx_906;
                                i_437 = ((NI64)(i_437 + si_437));
                                j_437 = ((NI64)(j_437 + sj_437));
                                k_437 = ((NI64)(k_437 + IL64(1)));}
                              if (!(k_437 < last_437)) break;}}
                          ;
                          XC2QXB4Qlx_433: ;}
                        X60Qx_905 = nextRun_0_bufycwoyy1(w_11);
                        if (!(X60Qx_905)) break;}}
                    ;
                    XC2QXB4Qlx_431: ;}}
                goto XC2QXB4Qce_427;
                XC2QXB4Qcl_428: ;
                {
                  if  ((!((*w_11).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_437;}
                  ;
                  XC2QXB4Qcz_438: ;
                  if  ((!((*w_11).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_437;}
                  ;
                  XC2QXB4Qct_435: ;
                  {
                    {
                      NI64 k_438 = IL64(0);
                      NB8 X60Qx_907 = nextRun_0_bufycwoyy1(w_11);
                      if  (X60Qx_907) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_438 = (*w_11).i_0;
                            NI64 j_438 = (*w_11).j_0;
                            NI64 si_438 = IL64(0);
                            NI64 sj_438 = IL64(1);
                            NI64 last_438 = ((NI64)(k_438 + (*w_11).n_0));
                            if  (k_438 < last_438) {
                              while  (NIM_TRUE) {
                                {
                                  NU16 X60Qx_908;
                                  {
                                    {
                                      X60Qx_908 = ((NU16)xs_36[i_438]);
                                      returnLabelX60Qh_2130: ;}}
                                  outs_127[k_438] = X60Qx_908;
                                  i_438 = ((NI64)(i_438 + si_438));
                                  j_438 = ((NI64)(j_438 + sj_438));
                                  k_438 = ((NI64)(k_438 + IL64(1)));}
                                if (!(k_438 < last_438)) break;}}
                            ;
                            XC2QXB4Qlx_442: ;}
                          X60Qx_907 = nextRun_0_bufycwoyy1(w_11);
                          if (!(X60Qx_907)) break;}}
                      ;
                      XC2QXB4Qlx_440: ;}}
                  goto XC2QXB4Qce_436;
                  XC2QXB4Qcl_437: ;
                  {
                    {
                      NI64 k_439 = IL64(0);
                      NB8 X60Qx_909 = nextRun_0_bufycwoyy1(w_11);
                      if  (X60Qx_909) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_439 = (*w_11).i_0;
                            NI64 j_439 = (*w_11).j_0;
                            NI64 si_439 = (*w_11).si_0;
                            NI64 sj_439 = (*w_11).sj_0;
                            NI64 last_439 = ((NI64)(k_439 + (*w_11).n_0));
                            if  (k_439 < last_439) {
                              while  (NIM_TRUE) {
                                {
                                  NU16 X60Qx_910;
                                  {
                                    {
                                      X60Qx_910 = ((NU16)xs_36[i_439]);
                                      returnLabelX60Qh_2133: ;}}
                                  outs_127[k_439] = X60Qx_910;
                                  i_439 = ((NI64)(i_439 + si_439));
                                  j_439 = ((NI64)(j_439 + sj_439));
                                  k_439 = ((NI64)(k_439 + IL64(1)));}
                                if (!(k_439 < last_439)) break;}}
                            ;
                            XC2QXB4Qlx_447: ;}
                          X60Qx_909 = nextRun_0_bufycwoyy1(w_11);
                          if (!(X60Qx_909)) break;}}
                      ;
                      XC2QXB4Qlx_445: ;}}
                  XC2QXB4Qce_436: ;}
                XC2QXB4Qce_427: ;}
              XC2QXB4Qce_418: ;}}
          break;
          case IL64(7):
          {
            {
              NU32* outs_128;
              {
                {
                  outs_128 = (*(&(*o_11).d_00.u32_0)).first_0;
                  returnLabelX60Qh_2136: ;}}
              NI64 outlen_128;
              {
                {
                  outlen_128 = (*(&(*o_11).d_00.u32_0)).count_0;
                  returnLabelX60Qh_2139: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_14 = checkWalk_0_bufycwoyy1((&(*w_11)), xlen_35, ylen_35, outlen_128);
              if  (X60QcanRaise_14) {
                return X60QcanRaise_14;}
              ;
              if  ((!((*w_11).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_451;}
              ;
              XC2QXB4Qcz_452: ;
              if  ((!((*w_11).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_451;}
              ;
              XC2QXB4Qct_449: ;
              {
                {
                  NI64 k_440 = IL64(0);
                  NB8 X60Qx_911 = nextRun_0_bufycwoyy1(w_11);
                  if  (X60Qx_911) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_440 = (*w_11).i_0;
                        NI64 j_440 = (*w_11).j_0;
                        NI64 si_440 = IL64(1);
                        NI64 sj_440 = IL64(1);
                        NI64 last_440 = ((NI64)(k_440 + (*w_11).n_0));
                        if  (k_440 < last_440) {
                          while  (NIM_TRUE) {
                            {
                              NU32 X60Qx_912;
                              {
                                {
                                  X60Qx_912 = ((NU32)xs_36[i_440]);
                                  returnLabelX60Qh_2142: ;}}
                              outs_128[k_440] = X60Qx_912;
                              i_440 = ((NI64)(i_440 + si_440));
                              j_440 = ((NI64)(j_440 + sj_440));
                              k_440 = ((NI64)(k_440 + IL64(1)));}
                            if (!(k_440 < last_440)) break;}}
                        ;
                        XC2QXB4Qlx_456: ;}
                      X60Qx_911 = nextRun_0_bufycwoyy1(w_11);
                      if (!(X60Qx_911)) break;}}
                  ;
                  XC2QXB4Qlx_454: ;}}
              goto XC2QXB4Qce_450;
              XC2QXB4Qcl_451: ;
              {
                if  ((!((*w_11).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_460;}
                ;
                XC2QXB4Qcz_461: ;
                if  ((!((*w_11).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_460;}
                ;
                XC2QXB4Qct_458: ;
                {
                  {
                    NI64 k_441 = IL64(0);
                    NB8 X60Qx_913 = nextRun_0_bufycwoyy1(w_11);
                    if  (X60Qx_913) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_441 = (*w_11).i_0;
                          NI64 j_441 = (*w_11).j_0;
                          NI64 si_441 = IL64(1);
                          NI64 sj_441 = IL64(0);
                          NI64 last_441 = ((NI64)(k_441 + (*w_11).n_0));
                          if  (k_441 < last_441) {
                            while  (NIM_TRUE) {
                              {
                                NU32 X60Qx_914;
                                {
                                  {
                                    X60Qx_914 = ((NU32)xs_36[i_441]);
                                    returnLabelX60Qh_2145: ;}}
                                outs_128[k_441] = X60Qx_914;
                                i_441 = ((NI64)(i_441 + si_441));
                                j_441 = ((NI64)(j_441 + sj_441));
                                k_441 = ((NI64)(k_441 + IL64(1)));}
                              if (!(k_441 < last_441)) break;}}
                          ;
                          XC2QXB4Qlx_465: ;}
                        X60Qx_913 = nextRun_0_bufycwoyy1(w_11);
                        if (!(X60Qx_913)) break;}}
                    ;
                    XC2QXB4Qlx_463: ;}}
                goto XC2QXB4Qce_459;
                XC2QXB4Qcl_460: ;
                {
                  if  ((!((*w_11).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_469;}
                  ;
                  XC2QXB4Qcz_470: ;
                  if  ((!((*w_11).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_469;}
                  ;
                  XC2QXB4Qct_467: ;
                  {
                    {
                      NI64 k_442 = IL64(0);
                      NB8 X60Qx_915 = nextRun_0_bufycwoyy1(w_11);
                      if  (X60Qx_915) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_442 = (*w_11).i_0;
                            NI64 j_442 = (*w_11).j_0;
                            NI64 si_442 = IL64(0);
                            NI64 sj_442 = IL64(1);
                            NI64 last_442 = ((NI64)(k_442 + (*w_11).n_0));
                            if  (k_442 < last_442) {
                              while  (NIM_TRUE) {
                                {
                                  NU32 X60Qx_916;
                                  {
                                    {
                                      X60Qx_916 = ((NU32)xs_36[i_442]);
                                      returnLabelX60Qh_2148: ;}}
                                  outs_128[k_442] = X60Qx_916;
                                  i_442 = ((NI64)(i_442 + si_442));
                                  j_442 = ((NI64)(j_442 + sj_442));
                                  k_442 = ((NI64)(k_442 + IL64(1)));}
                                if (!(k_442 < last_442)) break;}}
                            ;
                            XC2QXB4Qlx_474: ;}
                          X60Qx_915 = nextRun_0_bufycwoyy1(w_11);
                          if (!(X60Qx_915)) break;}}
                      ;
                      XC2QXB4Qlx_472: ;}}
                  goto XC2QXB4Qce_468;
                  XC2QXB4Qcl_469: ;
                  {
                    {
                      NI64 k_443 = IL64(0);
                      NB8 X60Qx_917 = nextRun_0_bufycwoyy1(w_11);
                      if  (X60Qx_917) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_443 = (*w_11).i_0;
                            NI64 j_443 = (*w_11).j_0;
                            NI64 si_443 = (*w_11).si_0;
                            NI64 sj_443 = (*w_11).sj_0;
                            NI64 last_443 = ((NI64)(k_443 + (*w_11).n_0));
                            if  (k_443 < last_443) {
                              while  (NIM_TRUE) {
                                {
                                  NU32 X60Qx_918;
                                  {
                                    {
                                      X60Qx_918 = ((NU32)xs_36[i_443]);
                                      returnLabelX60Qh_2151: ;}}
                                  outs_128[k_443] = X60Qx_918;
                                  i_443 = ((NI64)(i_443 + si_443));
                                  j_443 = ((NI64)(j_443 + sj_443));
                                  k_443 = ((NI64)(k_443 + IL64(1)));}
                                if (!(k_443 < last_443)) break;}}
                            ;
                            XC2QXB4Qlx_479: ;}
                          X60Qx_917 = nextRun_0_bufycwoyy1(w_11);
                          if (!(X60Qx_917)) break;}}
                      ;
                      XC2QXB4Qlx_477: ;}}
                  XC2QXB4Qce_468: ;}
                XC2QXB4Qce_459: ;}
              XC2QXB4Qce_450: ;}}
          break;
          case IL64(8):
          {
            {
              NU64* outs_129;
              {
                {
                  outs_129 = (*(&(*o_11).d_00.u64_0)).first_0;
                  returnLabelX60Qh_2154: ;}}
              NI64 outlen_129;
              {
                {
                  outlen_129 = (*(&(*o_11).d_00.u64_0)).count_0;
                  returnLabelX60Qh_2157: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_15 = checkWalk_0_bufycwoyy1((&(*w_11)), xlen_35, ylen_35, outlen_129);
              if  (X60QcanRaise_15) {
                return X60QcanRaise_15;}
              ;
              if  ((!((*w_11).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_483;}
              ;
              XC2QXB4Qcz_484: ;
              if  ((!((*w_11).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_483;}
              ;
              XC2QXB4Qct_481: ;
              {
                {
                  NI64 k_444 = IL64(0);
                  NB8 X60Qx_919 = nextRun_0_bufycwoyy1(w_11);
                  if  (X60Qx_919) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_444 = (*w_11).i_0;
                        NI64 j_444 = (*w_11).j_0;
                        NI64 si_444 = IL64(1);
                        NI64 sj_444 = IL64(1);
                        NI64 last_444 = ((NI64)(k_444 + (*w_11).n_0));
                        if  (k_444 < last_444) {
                          while  (NIM_TRUE) {
                            {
                              NU64 X60Qx_920;
                              {
                                {
                                  X60Qx_920 = xs_36[i_444];
                                  returnLabelX60Qh_2160: ;}}
                              outs_129[k_444] = X60Qx_920;
                              i_444 = ((NI64)(i_444 + si_444));
                              j_444 = ((NI64)(j_444 + sj_444));
                              k_444 = ((NI64)(k_444 + IL64(1)));}
                            if (!(k_444 < last_444)) break;}}
                        ;
                        XC2QXB4Qlx_488: ;}
                      X60Qx_919 = nextRun_0_bufycwoyy1(w_11);
                      if (!(X60Qx_919)) break;}}
                  ;
                  XC2QXB4Qlx_486: ;}}
              goto XC2QXB4Qce_482;
              XC2QXB4Qcl_483: ;
              {
                if  ((!((*w_11).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_492;}
                ;
                XC2QXB4Qcz_493: ;
                if  ((!((*w_11).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_492;}
                ;
                XC2QXB4Qct_490: ;
                {
                  {
                    NI64 k_445 = IL64(0);
                    NB8 X60Qx_921 = nextRun_0_bufycwoyy1(w_11);
                    if  (X60Qx_921) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_445 = (*w_11).i_0;
                          NI64 j_445 = (*w_11).j_0;
                          NI64 si_445 = IL64(1);
                          NI64 sj_445 = IL64(0);
                          NI64 last_445 = ((NI64)(k_445 + (*w_11).n_0));
                          if  (k_445 < last_445) {
                            while  (NIM_TRUE) {
                              {
                                NU64 X60Qx_922;
                                {
                                  {
                                    X60Qx_922 = xs_36[i_445];
                                    returnLabelX60Qh_2163: ;}}
                                outs_129[k_445] = X60Qx_922;
                                i_445 = ((NI64)(i_445 + si_445));
                                j_445 = ((NI64)(j_445 + sj_445));
                                k_445 = ((NI64)(k_445 + IL64(1)));}
                              if (!(k_445 < last_445)) break;}}
                          ;
                          XC2QXB4Qlx_497: ;}
                        X60Qx_921 = nextRun_0_bufycwoyy1(w_11);
                        if (!(X60Qx_921)) break;}}
                    ;
                    XC2QXB4Qlx_495: ;}}
                goto XC2QXB4Qce_491;
                XC2QXB4Qcl_492: ;
                {
                  if  ((!((*w_11).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_501;}
                  ;
                  XC2QXB4Qcz_502: ;
                  if  ((!((*w_11).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_501;}
                  ;
                  XC2QXB4Qct_499: ;
                  {
                    {
                      NI64 k_446 = IL64(0);
                      NB8 X60Qx_923 = nextRun_0_bufycwoyy1(w_11);
                      if  (X60Qx_923) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_446 = (*w_11).i_0;
                            NI64 j_446 = (*w_11).j_0;
                            NI64 si_446 = IL64(0);
                            NI64 sj_446 = IL64(1);
                            NI64 last_446 = ((NI64)(k_446 + (*w_11).n_0));
                            if  (k_446 < last_446) {
                              while  (NIM_TRUE) {
                                {
                                  NU64 X60Qx_924;
                                  {
                                    {
                                      X60Qx_924 = xs_36[i_446];
                                      returnLabelX60Qh_2166: ;}}
                                  outs_129[k_446] = X60Qx_924;
                                  i_446 = ((NI64)(i_446 + si_446));
                                  j_446 = ((NI64)(j_446 + sj_446));
                                  k_446 = ((NI64)(k_446 + IL64(1)));}
                                if (!(k_446 < last_446)) break;}}
                            ;
                            XC2QXB4Qlx_506: ;}
                          X60Qx_923 = nextRun_0_bufycwoyy1(w_11);
                          if (!(X60Qx_923)) break;}}
                      ;
                      XC2QXB4Qlx_504: ;}}
                  goto XC2QXB4Qce_500;
                  XC2QXB4Qcl_501: ;
                  {
                    {
                      NI64 k_447 = IL64(0);
                      NB8 X60Qx_925 = nextRun_0_bufycwoyy1(w_11);
                      if  (X60Qx_925) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_447 = (*w_11).i_0;
                            NI64 j_447 = (*w_11).j_0;
                            NI64 si_447 = (*w_11).si_0;
                            NI64 sj_447 = (*w_11).sj_0;
                            NI64 last_447 = ((NI64)(k_447 + (*w_11).n_0));
                            if  (k_447 < last_447) {
                              while  (NIM_TRUE) {
                                {
                                  NU64 X60Qx_926;
                                  {
                                    {
                                      X60Qx_926 = xs_36[i_447];
                                      returnLabelX60Qh_2169: ;}}
                                  outs_129[k_447] = X60Qx_926;
                                  i_447 = ((NI64)(i_447 + si_447));
                                  j_447 = ((NI64)(j_447 + sj_447));
                                  k_447 = ((NI64)(k_447 + IL64(1)));}
                                if (!(k_447 < last_447)) break;}}
                            ;
                            XC2QXB4Qlx_511: ;}
                          X60Qx_925 = nextRun_0_bufycwoyy1(w_11);
                          if (!(X60Qx_925)) break;}}
                      ;
                      XC2QXB4Qlx_509: ;}}
                  XC2QXB4Qce_500: ;}
                XC2QXB4Qce_491: ;}
              XC2QXB4Qce_482: ;}}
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
ErrorCode_0_sysvq0asl unsignedToFloat_0_casgqvlte(Walk_0_bufycwoyy1* w_12, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* x_12, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* o_12){
  switch ((*x_12).d_00.dtype_0){
    case IL64(5):
    {
      {
        NU8* xs_37;
        {
          {
            xs_37 = (*(&(*x_12).d_00.u8_0)).first_0;
            returnLabelX60Qh_2172: ;}}
        NU8* ys_36;
        {
          {
            ys_36 = (*(&(*x_12).d_00.u8_0)).first_0;
            returnLabelX60Qh_2175: ;}}
        NU8* os_28;
        {
          {
            os_28 = (*(&(*x_12).d_00.u8_0)).first_0;
            returnLabelX60Qh_2178: ;}}
        NI64 xlen_36;
        {
          {
            xlen_36 = (*(&(*x_12).d_00.u8_0)).count_0;
            returnLabelX60Qh_2181: ;}}
        NI64 ylen_36;
        {
          {
            ylen_36 = (*(&(*x_12).d_00.u8_0)).count_0;
            returnLabelX60Qh_2184: ;}}
        NI64 olen_36;
        {
          {
            olen_36 = (*(&(*x_12).d_00.u8_0)).count_0;
            returnLabelX60Qh_2187: ;}}
        switch ((*o_12).d_00.dtype_0){
          case IL64(9):
          {
            {
              NF32* outs_132;
              {
                {
                  outs_132 = (*(&(*o_12).d_00.f32_0)).first_0;
                  returnLabelX60Qh_2190: ;}}
              NI64 outlen_132;
              {
                {
                  outlen_132 = (*(&(*o_12).d_00.f32_0)).count_0;
                  returnLabelX60Qh_2193: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_0 = checkWalk_0_bufycwoyy1((&(*w_12)), xlen_36, ylen_36, outlen_132);
              if  (X60QcanRaise_0) {
                return X60QcanRaise_0;}
              ;
              if  ((!((*w_12).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_3;}
              ;
              XC2QXB4Qcz_4: ;
              if  ((!((*w_12).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_3;}
              ;
              XC2QXB4Qct_1: ;
              {
                {
                  NI64 k_448 = IL64(0);
                  NB8 X60Qx_927 = nextRun_0_bufycwoyy1(w_12);
                  if  (X60Qx_927) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_448 = (*w_12).i_0;
                        NI64 j_448 = (*w_12).j_0;
                        NI64 si_448 = IL64(1);
                        NI64 sj_448 = IL64(1);
                        NI64 last_448 = ((NI64)(k_448 + (*w_12).n_0));
                        if  (k_448 < last_448) {
                          while  (NIM_TRUE) {
                            {
                              NF32 X60Qx_928 = single_1_sincritmb(((NF64)xs_37[i_448]));
                              outs_132[k_448] = X60Qx_928;
                              i_448 = ((NI64)(i_448 + si_448));
                              j_448 = ((NI64)(j_448 + sj_448));
                              k_448 = ((NI64)(k_448 + IL64(1)));}
                            if (!(k_448 < last_448)) break;}}
                        ;
                        XC2QXB4Qlx_8: ;}
                      X60Qx_927 = nextRun_0_bufycwoyy1(w_12);
                      if (!(X60Qx_927)) break;}}
                  ;
                  XC2QXB4Qlx_6: ;}}
              goto XC2QXB4Qce_2;
              XC2QXB4Qcl_3: ;
              {
                if  ((!((*w_12).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_12;}
                ;
                XC2QXB4Qcz_13: ;
                if  ((!((*w_12).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_12;}
                ;
                XC2QXB4Qct_10: ;
                {
                  {
                    NI64 k_449 = IL64(0);
                    NB8 X60Qx_929 = nextRun_0_bufycwoyy1(w_12);
                    if  (X60Qx_929) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_449 = (*w_12).i_0;
                          NI64 j_449 = (*w_12).j_0;
                          NI64 si_449 = IL64(1);
                          NI64 sj_449 = IL64(0);
                          NI64 last_449 = ((NI64)(k_449 + (*w_12).n_0));
                          if  (k_449 < last_449) {
                            while  (NIM_TRUE) {
                              {
                                NF32 X60Qx_930 = single_1_sincritmb(((NF64)xs_37[i_449]));
                                outs_132[k_449] = X60Qx_930;
                                i_449 = ((NI64)(i_449 + si_449));
                                j_449 = ((NI64)(j_449 + sj_449));
                                k_449 = ((NI64)(k_449 + IL64(1)));}
                              if (!(k_449 < last_449)) break;}}
                          ;
                          XC2QXB4Qlx_17: ;}
                        X60Qx_929 = nextRun_0_bufycwoyy1(w_12);
                        if (!(X60Qx_929)) break;}}
                    ;
                    XC2QXB4Qlx_15: ;}}
                goto XC2QXB4Qce_11;
                XC2QXB4Qcl_12: ;
                {
                  if  ((!((*w_12).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_21;}
                  ;
                  XC2QXB4Qcz_22: ;
                  if  ((!((*w_12).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_21;}
                  ;
                  XC2QXB4Qct_19: ;
                  {
                    {
                      NI64 k_450 = IL64(0);
                      NB8 X60Qx_931 = nextRun_0_bufycwoyy1(w_12);
                      if  (X60Qx_931) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_450 = (*w_12).i_0;
                            NI64 j_450 = (*w_12).j_0;
                            NI64 si_450 = IL64(0);
                            NI64 sj_450 = IL64(1);
                            NI64 last_450 = ((NI64)(k_450 + (*w_12).n_0));
                            if  (k_450 < last_450) {
                              while  (NIM_TRUE) {
                                {
                                  NF32 X60Qx_932 = single_1_sincritmb(((NF64)xs_37[i_450]));
                                  outs_132[k_450] = X60Qx_932;
                                  i_450 = ((NI64)(i_450 + si_450));
                                  j_450 = ((NI64)(j_450 + sj_450));
                                  k_450 = ((NI64)(k_450 + IL64(1)));}
                                if (!(k_450 < last_450)) break;}}
                            ;
                            XC2QXB4Qlx_26: ;}
                          X60Qx_931 = nextRun_0_bufycwoyy1(w_12);
                          if (!(X60Qx_931)) break;}}
                      ;
                      XC2QXB4Qlx_24: ;}}
                  goto XC2QXB4Qce_20;
                  XC2QXB4Qcl_21: ;
                  {
                    {
                      NI64 k_451 = IL64(0);
                      NB8 X60Qx_933 = nextRun_0_bufycwoyy1(w_12);
                      if  (X60Qx_933) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_451 = (*w_12).i_0;
                            NI64 j_451 = (*w_12).j_0;
                            NI64 si_451 = (*w_12).si_0;
                            NI64 sj_451 = (*w_12).sj_0;
                            NI64 last_451 = ((NI64)(k_451 + (*w_12).n_0));
                            if  (k_451 < last_451) {
                              while  (NIM_TRUE) {
                                {
                                  NF32 X60Qx_934 = single_1_sincritmb(((NF64)xs_37[i_451]));
                                  outs_132[k_451] = X60Qx_934;
                                  i_451 = ((NI64)(i_451 + si_451));
                                  j_451 = ((NI64)(j_451 + sj_451));
                                  k_451 = ((NI64)(k_451 + IL64(1)));}
                                if (!(k_451 < last_451)) break;}}
                            ;
                            XC2QXB4Qlx_31: ;}
                          X60Qx_933 = nextRun_0_bufycwoyy1(w_12);
                          if (!(X60Qx_933)) break;}}
                      ;
                      XC2QXB4Qlx_29: ;}}
                  XC2QXB4Qce_20: ;}
                XC2QXB4Qce_11: ;}
              XC2QXB4Qce_2: ;}}
          break;
          case IL64(10):
          {
            {
              NF64* outs_133;
              {
                {
                  outs_133 = (*(&(*o_12).d_00.f64_0)).first_0;
                  returnLabelX60Qh_2196: ;}}
              NI64 outlen_133;
              {
                {
                  outlen_133 = (*(&(*o_12).d_00.f64_0)).count_0;
                  returnLabelX60Qh_2199: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_1 = checkWalk_0_bufycwoyy1((&(*w_12)), xlen_36, ylen_36, outlen_133);
              if  (X60QcanRaise_1) {
                return X60QcanRaise_1;}
              ;
              if  ((!((*w_12).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_35;}
              ;
              XC2QXB4Qcz_36: ;
              if  ((!((*w_12).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_35;}
              ;
              XC2QXB4Qct_33: ;
              {
                {
                  NI64 k_452 = IL64(0);
                  NB8 X60Qx_935 = nextRun_0_bufycwoyy1(w_12);
                  if  (X60Qx_935) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_452 = (*w_12).i_0;
                        NI64 j_452 = (*w_12).j_0;
                        NI64 si_452 = IL64(1);
                        NI64 sj_452 = IL64(1);
                        NI64 last_452 = ((NI64)(k_452 + (*w_12).n_0));
                        if  (k_452 < last_452) {
                          while  (NIM_TRUE) {
                            {
                              outs_133[k_452] = ((NF64)xs_37[i_452]);
                              i_452 = ((NI64)(i_452 + si_452));
                              j_452 = ((NI64)(j_452 + sj_452));
                              k_452 = ((NI64)(k_452 + IL64(1)));}
                            if (!(k_452 < last_452)) break;}}
                        ;
                        XC2QXB4Qlx_40: ;}
                      X60Qx_935 = nextRun_0_bufycwoyy1(w_12);
                      if (!(X60Qx_935)) break;}}
                  ;
                  XC2QXB4Qlx_38: ;}}
              goto XC2QXB4Qce_34;
              XC2QXB4Qcl_35: ;
              {
                if  ((!((*w_12).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_44;}
                ;
                XC2QXB4Qcz_45: ;
                if  ((!((*w_12).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_44;}
                ;
                XC2QXB4Qct_42: ;
                {
                  {
                    NI64 k_453 = IL64(0);
                    NB8 X60Qx_936 = nextRun_0_bufycwoyy1(w_12);
                    if  (X60Qx_936) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_453 = (*w_12).i_0;
                          NI64 j_453 = (*w_12).j_0;
                          NI64 si_453 = IL64(1);
                          NI64 sj_453 = IL64(0);
                          NI64 last_453 = ((NI64)(k_453 + (*w_12).n_0));
                          if  (k_453 < last_453) {
                            while  (NIM_TRUE) {
                              {
                                outs_133[k_453] = ((NF64)xs_37[i_453]);
                                i_453 = ((NI64)(i_453 + si_453));
                                j_453 = ((NI64)(j_453 + sj_453));
                                k_453 = ((NI64)(k_453 + IL64(1)));}
                              if (!(k_453 < last_453)) break;}}
                          ;
                          XC2QXB4Qlx_49: ;}
                        X60Qx_936 = nextRun_0_bufycwoyy1(w_12);
                        if (!(X60Qx_936)) break;}}
                    ;
                    XC2QXB4Qlx_47: ;}}
                goto XC2QXB4Qce_43;
                XC2QXB4Qcl_44: ;
                {
                  if  ((!((*w_12).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_53;}
                  ;
                  XC2QXB4Qcz_54: ;
                  if  ((!((*w_12).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_53;}
                  ;
                  XC2QXB4Qct_51: ;
                  {
                    {
                      NI64 k_454 = IL64(0);
                      NB8 X60Qx_937 = nextRun_0_bufycwoyy1(w_12);
                      if  (X60Qx_937) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_454 = (*w_12).i_0;
                            NI64 j_454 = (*w_12).j_0;
                            NI64 si_454 = IL64(0);
                            NI64 sj_454 = IL64(1);
                            NI64 last_454 = ((NI64)(k_454 + (*w_12).n_0));
                            if  (k_454 < last_454) {
                              while  (NIM_TRUE) {
                                {
                                  outs_133[k_454] = ((NF64)xs_37[i_454]);
                                  i_454 = ((NI64)(i_454 + si_454));
                                  j_454 = ((NI64)(j_454 + sj_454));
                                  k_454 = ((NI64)(k_454 + IL64(1)));}
                                if (!(k_454 < last_454)) break;}}
                            ;
                            XC2QXB4Qlx_58: ;}
                          X60Qx_937 = nextRun_0_bufycwoyy1(w_12);
                          if (!(X60Qx_937)) break;}}
                      ;
                      XC2QXB4Qlx_56: ;}}
                  goto XC2QXB4Qce_52;
                  XC2QXB4Qcl_53: ;
                  {
                    {
                      NI64 k_455 = IL64(0);
                      NB8 X60Qx_938 = nextRun_0_bufycwoyy1(w_12);
                      if  (X60Qx_938) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_455 = (*w_12).i_0;
                            NI64 j_455 = (*w_12).j_0;
                            NI64 si_455 = (*w_12).si_0;
                            NI64 sj_455 = (*w_12).sj_0;
                            NI64 last_455 = ((NI64)(k_455 + (*w_12).n_0));
                            if  (k_455 < last_455) {
                              while  (NIM_TRUE) {
                                {
                                  outs_133[k_455] = ((NF64)xs_37[i_455]);
                                  i_455 = ((NI64)(i_455 + si_455));
                                  j_455 = ((NI64)(j_455 + sj_455));
                                  k_455 = ((NI64)(k_455 + IL64(1)));}
                                if (!(k_455 < last_455)) break;}}
                            ;
                            XC2QXB4Qlx_63: ;}
                          X60Qx_938 = nextRun_0_bufycwoyy1(w_12);
                          if (!(X60Qx_938)) break;}}
                      ;
                      XC2QXB4Qlx_61: ;}}
                  XC2QXB4Qce_52: ;}
                XC2QXB4Qce_43: ;}
              XC2QXB4Qce_34: ;}}
          break;
          default:
          {
            {
              }}
          break;}}}
    break;
    case IL64(6):
    {
      {
        NU16* xs_38;
        {
          {
            xs_38 = (*(&(*x_12).d_00.u16_0)).first_0;
            returnLabelX60Qh_2202: ;}}
        NU16* ys_37;
        {
          {
            ys_37 = (*(&(*x_12).d_00.u16_0)).first_0;
            returnLabelX60Qh_2205: ;}}
        NU16* os_29;
        {
          {
            os_29 = (*(&(*x_12).d_00.u16_0)).first_0;
            returnLabelX60Qh_2208: ;}}
        NI64 xlen_37;
        {
          {
            xlen_37 = (*(&(*x_12).d_00.u16_0)).count_0;
            returnLabelX60Qh_2211: ;}}
        NI64 ylen_37;
        {
          {
            ylen_37 = (*(&(*x_12).d_00.u16_0)).count_0;
            returnLabelX60Qh_2214: ;}}
        NI64 olen_37;
        {
          {
            olen_37 = (*(&(*x_12).d_00.u16_0)).count_0;
            returnLabelX60Qh_2217: ;}}
        switch ((*o_12).d_00.dtype_0){
          case IL64(9):
          {
            {
              NF32* outs_134;
              {
                {
                  outs_134 = (*(&(*o_12).d_00.f32_0)).first_0;
                  returnLabelX60Qh_2220: ;}}
              NI64 outlen_134;
              {
                {
                  outlen_134 = (*(&(*o_12).d_00.f32_0)).count_0;
                  returnLabelX60Qh_2223: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_2 = checkWalk_0_bufycwoyy1((&(*w_12)), xlen_37, ylen_37, outlen_134);
              if  (X60QcanRaise_2) {
                return X60QcanRaise_2;}
              ;
              if  ((!((*w_12).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_67;}
              ;
              XC2QXB4Qcz_68: ;
              if  ((!((*w_12).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_67;}
              ;
              XC2QXB4Qct_65: ;
              {
                {
                  NI64 k_456 = IL64(0);
                  NB8 X60Qx_939 = nextRun_0_bufycwoyy1(w_12);
                  if  (X60Qx_939) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_456 = (*w_12).i_0;
                        NI64 j_456 = (*w_12).j_0;
                        NI64 si_456 = IL64(1);
                        NI64 sj_456 = IL64(1);
                        NI64 last_456 = ((NI64)(k_456 + (*w_12).n_0));
                        if  (k_456 < last_456) {
                          while  (NIM_TRUE) {
                            {
                              NF32 X60Qx_940 = single_1_sincritmb(((NF64)xs_38[i_456]));
                              outs_134[k_456] = X60Qx_940;
                              i_456 = ((NI64)(i_456 + si_456));
                              j_456 = ((NI64)(j_456 + sj_456));
                              k_456 = ((NI64)(k_456 + IL64(1)));}
                            if (!(k_456 < last_456)) break;}}
                        ;
                        XC2QXB4Qlx_72: ;}
                      X60Qx_939 = nextRun_0_bufycwoyy1(w_12);
                      if (!(X60Qx_939)) break;}}
                  ;
                  XC2QXB4Qlx_70: ;}}
              goto XC2QXB4Qce_66;
              XC2QXB4Qcl_67: ;
              {
                if  ((!((*w_12).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_76;}
                ;
                XC2QXB4Qcz_77: ;
                if  ((!((*w_12).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_76;}
                ;
                XC2QXB4Qct_74: ;
                {
                  {
                    NI64 k_457 = IL64(0);
                    NB8 X60Qx_941 = nextRun_0_bufycwoyy1(w_12);
                    if  (X60Qx_941) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_457 = (*w_12).i_0;
                          NI64 j_457 = (*w_12).j_0;
                          NI64 si_457 = IL64(1);
                          NI64 sj_457 = IL64(0);
                          NI64 last_457 = ((NI64)(k_457 + (*w_12).n_0));
                          if  (k_457 < last_457) {
                            while  (NIM_TRUE) {
                              {
                                NF32 X60Qx_942 = single_1_sincritmb(((NF64)xs_38[i_457]));
                                outs_134[k_457] = X60Qx_942;
                                i_457 = ((NI64)(i_457 + si_457));
                                j_457 = ((NI64)(j_457 + sj_457));
                                k_457 = ((NI64)(k_457 + IL64(1)));}
                              if (!(k_457 < last_457)) break;}}
                          ;
                          XC2QXB4Qlx_81: ;}
                        X60Qx_941 = nextRun_0_bufycwoyy1(w_12);
                        if (!(X60Qx_941)) break;}}
                    ;
                    XC2QXB4Qlx_79: ;}}
                goto XC2QXB4Qce_75;
                XC2QXB4Qcl_76: ;
                {
                  if  ((!((*w_12).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_85;}
                  ;
                  XC2QXB4Qcz_86: ;
                  if  ((!((*w_12).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_85;}
                  ;
                  XC2QXB4Qct_83: ;
                  {
                    {
                      NI64 k_458 = IL64(0);
                      NB8 X60Qx_943 = nextRun_0_bufycwoyy1(w_12);
                      if  (X60Qx_943) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_458 = (*w_12).i_0;
                            NI64 j_458 = (*w_12).j_0;
                            NI64 si_458 = IL64(0);
                            NI64 sj_458 = IL64(1);
                            NI64 last_458 = ((NI64)(k_458 + (*w_12).n_0));
                            if  (k_458 < last_458) {
                              while  (NIM_TRUE) {
                                {
                                  NF32 X60Qx_944 = single_1_sincritmb(((NF64)xs_38[i_458]));
                                  outs_134[k_458] = X60Qx_944;
                                  i_458 = ((NI64)(i_458 + si_458));
                                  j_458 = ((NI64)(j_458 + sj_458));
                                  k_458 = ((NI64)(k_458 + IL64(1)));}
                                if (!(k_458 < last_458)) break;}}
                            ;
                            XC2QXB4Qlx_90: ;}
                          X60Qx_943 = nextRun_0_bufycwoyy1(w_12);
                          if (!(X60Qx_943)) break;}}
                      ;
                      XC2QXB4Qlx_88: ;}}
                  goto XC2QXB4Qce_84;
                  XC2QXB4Qcl_85: ;
                  {
                    {
                      NI64 k_459 = IL64(0);
                      NB8 X60Qx_945 = nextRun_0_bufycwoyy1(w_12);
                      if  (X60Qx_945) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_459 = (*w_12).i_0;
                            NI64 j_459 = (*w_12).j_0;
                            NI64 si_459 = (*w_12).si_0;
                            NI64 sj_459 = (*w_12).sj_0;
                            NI64 last_459 = ((NI64)(k_459 + (*w_12).n_0));
                            if  (k_459 < last_459) {
                              while  (NIM_TRUE) {
                                {
                                  NF32 X60Qx_946 = single_1_sincritmb(((NF64)xs_38[i_459]));
                                  outs_134[k_459] = X60Qx_946;
                                  i_459 = ((NI64)(i_459 + si_459));
                                  j_459 = ((NI64)(j_459 + sj_459));
                                  k_459 = ((NI64)(k_459 + IL64(1)));}
                                if (!(k_459 < last_459)) break;}}
                            ;
                            XC2QXB4Qlx_95: ;}
                          X60Qx_945 = nextRun_0_bufycwoyy1(w_12);
                          if (!(X60Qx_945)) break;}}
                      ;
                      XC2QXB4Qlx_93: ;}}
                  XC2QXB4Qce_84: ;}
                XC2QXB4Qce_75: ;}
              XC2QXB4Qce_66: ;}}
          break;
          case IL64(10):
          {
            {
              NF64* outs_135;
              {
                {
                  outs_135 = (*(&(*o_12).d_00.f64_0)).first_0;
                  returnLabelX60Qh_2226: ;}}
              NI64 outlen_135;
              {
                {
                  outlen_135 = (*(&(*o_12).d_00.f64_0)).count_0;
                  returnLabelX60Qh_2229: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_3 = checkWalk_0_bufycwoyy1((&(*w_12)), xlen_37, ylen_37, outlen_135);
              if  (X60QcanRaise_3) {
                return X60QcanRaise_3;}
              ;
              if  ((!((*w_12).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_99;}
              ;
              XC2QXB4Qcz_100: ;
              if  ((!((*w_12).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_99;}
              ;
              XC2QXB4Qct_97: ;
              {
                {
                  NI64 k_460 = IL64(0);
                  NB8 X60Qx_947 = nextRun_0_bufycwoyy1(w_12);
                  if  (X60Qx_947) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_460 = (*w_12).i_0;
                        NI64 j_460 = (*w_12).j_0;
                        NI64 si_460 = IL64(1);
                        NI64 sj_460 = IL64(1);
                        NI64 last_460 = ((NI64)(k_460 + (*w_12).n_0));
                        if  (k_460 < last_460) {
                          while  (NIM_TRUE) {
                            {
                              outs_135[k_460] = ((NF64)xs_38[i_460]);
                              i_460 = ((NI64)(i_460 + si_460));
                              j_460 = ((NI64)(j_460 + sj_460));
                              k_460 = ((NI64)(k_460 + IL64(1)));}
                            if (!(k_460 < last_460)) break;}}
                        ;
                        XC2QXB4Qlx_104: ;}
                      X60Qx_947 = nextRun_0_bufycwoyy1(w_12);
                      if (!(X60Qx_947)) break;}}
                  ;
                  XC2QXB4Qlx_102: ;}}
              goto XC2QXB4Qce_98;
              XC2QXB4Qcl_99: ;
              {
                if  ((!((*w_12).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_108;}
                ;
                XC2QXB4Qcz_109: ;
                if  ((!((*w_12).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_108;}
                ;
                XC2QXB4Qct_106: ;
                {
                  {
                    NI64 k_461 = IL64(0);
                    NB8 X60Qx_948 = nextRun_0_bufycwoyy1(w_12);
                    if  (X60Qx_948) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_461 = (*w_12).i_0;
                          NI64 j_461 = (*w_12).j_0;
                          NI64 si_461 = IL64(1);
                          NI64 sj_461 = IL64(0);
                          NI64 last_461 = ((NI64)(k_461 + (*w_12).n_0));
                          if  (k_461 < last_461) {
                            while  (NIM_TRUE) {
                              {
                                outs_135[k_461] = ((NF64)xs_38[i_461]);
                                i_461 = ((NI64)(i_461 + si_461));
                                j_461 = ((NI64)(j_461 + sj_461));
                                k_461 = ((NI64)(k_461 + IL64(1)));}
                              if (!(k_461 < last_461)) break;}}
                          ;
                          XC2QXB4Qlx_113: ;}
                        X60Qx_948 = nextRun_0_bufycwoyy1(w_12);
                        if (!(X60Qx_948)) break;}}
                    ;
                    XC2QXB4Qlx_111: ;}}
                goto XC2QXB4Qce_107;
                XC2QXB4Qcl_108: ;
                {
                  if  ((!((*w_12).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_117;}
                  ;
                  XC2QXB4Qcz_118: ;
                  if  ((!((*w_12).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_117;}
                  ;
                  XC2QXB4Qct_115: ;
                  {
                    {
                      NI64 k_462 = IL64(0);
                      NB8 X60Qx_949 = nextRun_0_bufycwoyy1(w_12);
                      if  (X60Qx_949) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_462 = (*w_12).i_0;
                            NI64 j_462 = (*w_12).j_0;
                            NI64 si_462 = IL64(0);
                            NI64 sj_462 = IL64(1);
                            NI64 last_462 = ((NI64)(k_462 + (*w_12).n_0));
                            if  (k_462 < last_462) {
                              while  (NIM_TRUE) {
                                {
                                  outs_135[k_462] = ((NF64)xs_38[i_462]);
                                  i_462 = ((NI64)(i_462 + si_462));
                                  j_462 = ((NI64)(j_462 + sj_462));
                                  k_462 = ((NI64)(k_462 + IL64(1)));}
                                if (!(k_462 < last_462)) break;}}
                            ;
                            XC2QXB4Qlx_122: ;}
                          X60Qx_949 = nextRun_0_bufycwoyy1(w_12);
                          if (!(X60Qx_949)) break;}}
                      ;
                      XC2QXB4Qlx_120: ;}}
                  goto XC2QXB4Qce_116;
                  XC2QXB4Qcl_117: ;
                  {
                    {
                      NI64 k_463 = IL64(0);
                      NB8 X60Qx_950 = nextRun_0_bufycwoyy1(w_12);
                      if  (X60Qx_950) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_463 = (*w_12).i_0;
                            NI64 j_463 = (*w_12).j_0;
                            NI64 si_463 = (*w_12).si_0;
                            NI64 sj_463 = (*w_12).sj_0;
                            NI64 last_463 = ((NI64)(k_463 + (*w_12).n_0));
                            if  (k_463 < last_463) {
                              while  (NIM_TRUE) {
                                {
                                  outs_135[k_463] = ((NF64)xs_38[i_463]);
                                  i_463 = ((NI64)(i_463 + si_463));
                                  j_463 = ((NI64)(j_463 + sj_463));
                                  k_463 = ((NI64)(k_463 + IL64(1)));}
                                if (!(k_463 < last_463)) break;}}
                            ;
                            XC2QXB4Qlx_127: ;}
                          X60Qx_950 = nextRun_0_bufycwoyy1(w_12);
                          if (!(X60Qx_950)) break;}}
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
    case IL64(7):
    {
      {
        NU32* xs_39;
        {
          {
            xs_39 = (*(&(*x_12).d_00.u32_0)).first_0;
            returnLabelX60Qh_2232: ;}}
        NU32* ys_38;
        {
          {
            ys_38 = (*(&(*x_12).d_00.u32_0)).first_0;
            returnLabelX60Qh_2235: ;}}
        NU32* os_30;
        {
          {
            os_30 = (*(&(*x_12).d_00.u32_0)).first_0;
            returnLabelX60Qh_2238: ;}}
        NI64 xlen_38;
        {
          {
            xlen_38 = (*(&(*x_12).d_00.u32_0)).count_0;
            returnLabelX60Qh_2241: ;}}
        NI64 ylen_38;
        {
          {
            ylen_38 = (*(&(*x_12).d_00.u32_0)).count_0;
            returnLabelX60Qh_2244: ;}}
        NI64 olen_38;
        {
          {
            olen_38 = (*(&(*x_12).d_00.u32_0)).count_0;
            returnLabelX60Qh_2247: ;}}
        switch ((*o_12).d_00.dtype_0){
          case IL64(9):
          {
            {
              NF32* outs_136;
              {
                {
                  outs_136 = (*(&(*o_12).d_00.f32_0)).first_0;
                  returnLabelX60Qh_2250: ;}}
              NI64 outlen_136;
              {
                {
                  outlen_136 = (*(&(*o_12).d_00.f32_0)).count_0;
                  returnLabelX60Qh_2253: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_4 = checkWalk_0_bufycwoyy1((&(*w_12)), xlen_38, ylen_38, outlen_136);
              if  (X60QcanRaise_4) {
                return X60QcanRaise_4;}
              ;
              if  ((!((*w_12).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_131;}
              ;
              XC2QXB4Qcz_132: ;
              if  ((!((*w_12).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_131;}
              ;
              XC2QXB4Qct_129: ;
              {
                {
                  NI64 k_464 = IL64(0);
                  NB8 X60Qx_951 = nextRun_0_bufycwoyy1(w_12);
                  if  (X60Qx_951) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_464 = (*w_12).i_0;
                        NI64 j_464 = (*w_12).j_0;
                        NI64 si_464 = IL64(1);
                        NI64 sj_464 = IL64(1);
                        NI64 last_464 = ((NI64)(k_464 + (*w_12).n_0));
                        if  (k_464 < last_464) {
                          while  (NIM_TRUE) {
                            {
                              NF32 X60Qx_952 = single_1_sincritmb(((NF64)xs_39[i_464]));
                              outs_136[k_464] = X60Qx_952;
                              i_464 = ((NI64)(i_464 + si_464));
                              j_464 = ((NI64)(j_464 + sj_464));
                              k_464 = ((NI64)(k_464 + IL64(1)));}
                            if (!(k_464 < last_464)) break;}}
                        ;
                        XC2QXB4Qlx_136: ;}
                      X60Qx_951 = nextRun_0_bufycwoyy1(w_12);
                      if (!(X60Qx_951)) break;}}
                  ;
                  XC2QXB4Qlx_134: ;}}
              goto XC2QXB4Qce_130;
              XC2QXB4Qcl_131: ;
              {
                if  ((!((*w_12).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_140;}
                ;
                XC2QXB4Qcz_141: ;
                if  ((!((*w_12).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_140;}
                ;
                XC2QXB4Qct_138: ;
                {
                  {
                    NI64 k_465 = IL64(0);
                    NB8 X60Qx_953 = nextRun_0_bufycwoyy1(w_12);
                    if  (X60Qx_953) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_465 = (*w_12).i_0;
                          NI64 j_465 = (*w_12).j_0;
                          NI64 si_465 = IL64(1);
                          NI64 sj_465 = IL64(0);
                          NI64 last_465 = ((NI64)(k_465 + (*w_12).n_0));
                          if  (k_465 < last_465) {
                            while  (NIM_TRUE) {
                              {
                                NF32 X60Qx_954 = single_1_sincritmb(((NF64)xs_39[i_465]));
                                outs_136[k_465] = X60Qx_954;
                                i_465 = ((NI64)(i_465 + si_465));
                                j_465 = ((NI64)(j_465 + sj_465));
                                k_465 = ((NI64)(k_465 + IL64(1)));}
                              if (!(k_465 < last_465)) break;}}
                          ;
                          XC2QXB4Qlx_145: ;}
                        X60Qx_953 = nextRun_0_bufycwoyy1(w_12);
                        if (!(X60Qx_953)) break;}}
                    ;
                    XC2QXB4Qlx_143: ;}}
                goto XC2QXB4Qce_139;
                XC2QXB4Qcl_140: ;
                {
                  if  ((!((*w_12).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_149;}
                  ;
                  XC2QXB4Qcz_150: ;
                  if  ((!((*w_12).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_149;}
                  ;
                  XC2QXB4Qct_147: ;
                  {
                    {
                      NI64 k_466 = IL64(0);
                      NB8 X60Qx_955 = nextRun_0_bufycwoyy1(w_12);
                      if  (X60Qx_955) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_466 = (*w_12).i_0;
                            NI64 j_466 = (*w_12).j_0;
                            NI64 si_466 = IL64(0);
                            NI64 sj_466 = IL64(1);
                            NI64 last_466 = ((NI64)(k_466 + (*w_12).n_0));
                            if  (k_466 < last_466) {
                              while  (NIM_TRUE) {
                                {
                                  NF32 X60Qx_956 = single_1_sincritmb(((NF64)xs_39[i_466]));
                                  outs_136[k_466] = X60Qx_956;
                                  i_466 = ((NI64)(i_466 + si_466));
                                  j_466 = ((NI64)(j_466 + sj_466));
                                  k_466 = ((NI64)(k_466 + IL64(1)));}
                                if (!(k_466 < last_466)) break;}}
                            ;
                            XC2QXB4Qlx_154: ;}
                          X60Qx_955 = nextRun_0_bufycwoyy1(w_12);
                          if (!(X60Qx_955)) break;}}
                      ;
                      XC2QXB4Qlx_152: ;}}
                  goto XC2QXB4Qce_148;
                  XC2QXB4Qcl_149: ;
                  {
                    {
                      NI64 k_467 = IL64(0);
                      NB8 X60Qx_957 = nextRun_0_bufycwoyy1(w_12);
                      if  (X60Qx_957) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_467 = (*w_12).i_0;
                            NI64 j_467 = (*w_12).j_0;
                            NI64 si_467 = (*w_12).si_0;
                            NI64 sj_467 = (*w_12).sj_0;
                            NI64 last_467 = ((NI64)(k_467 + (*w_12).n_0));
                            if  (k_467 < last_467) {
                              while  (NIM_TRUE) {
                                {
                                  NF32 X60Qx_958 = single_1_sincritmb(((NF64)xs_39[i_467]));
                                  outs_136[k_467] = X60Qx_958;
                                  i_467 = ((NI64)(i_467 + si_467));
                                  j_467 = ((NI64)(j_467 + sj_467));
                                  k_467 = ((NI64)(k_467 + IL64(1)));}
                                if (!(k_467 < last_467)) break;}}
                            ;
                            XC2QXB4Qlx_159: ;}
                          X60Qx_957 = nextRun_0_bufycwoyy1(w_12);
                          if (!(X60Qx_957)) break;}}
                      ;
                      XC2QXB4Qlx_157: ;}}
                  XC2QXB4Qce_148: ;}
                XC2QXB4Qce_139: ;}
              XC2QXB4Qce_130: ;}}
          break;
          case IL64(10):
          {
            {
              NF64* outs_137;
              {
                {
                  outs_137 = (*(&(*o_12).d_00.f64_0)).first_0;
                  returnLabelX60Qh_2256: ;}}
              NI64 outlen_137;
              {
                {
                  outlen_137 = (*(&(*o_12).d_00.f64_0)).count_0;
                  returnLabelX60Qh_2259: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_5 = checkWalk_0_bufycwoyy1((&(*w_12)), xlen_38, ylen_38, outlen_137);
              if  (X60QcanRaise_5) {
                return X60QcanRaise_5;}
              ;
              if  ((!((*w_12).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_163;}
              ;
              XC2QXB4Qcz_164: ;
              if  ((!((*w_12).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_163;}
              ;
              XC2QXB4Qct_161: ;
              {
                {
                  NI64 k_468 = IL64(0);
                  NB8 X60Qx_959 = nextRun_0_bufycwoyy1(w_12);
                  if  (X60Qx_959) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_468 = (*w_12).i_0;
                        NI64 j_468 = (*w_12).j_0;
                        NI64 si_468 = IL64(1);
                        NI64 sj_468 = IL64(1);
                        NI64 last_468 = ((NI64)(k_468 + (*w_12).n_0));
                        if  (k_468 < last_468) {
                          while  (NIM_TRUE) {
                            {
                              outs_137[k_468] = ((NF64)xs_39[i_468]);
                              i_468 = ((NI64)(i_468 + si_468));
                              j_468 = ((NI64)(j_468 + sj_468));
                              k_468 = ((NI64)(k_468 + IL64(1)));}
                            if (!(k_468 < last_468)) break;}}
                        ;
                        XC2QXB4Qlx_168: ;}
                      X60Qx_959 = nextRun_0_bufycwoyy1(w_12);
                      if (!(X60Qx_959)) break;}}
                  ;
                  XC2QXB4Qlx_166: ;}}
              goto XC2QXB4Qce_162;
              XC2QXB4Qcl_163: ;
              {
                if  ((!((*w_12).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_172;}
                ;
                XC2QXB4Qcz_173: ;
                if  ((!((*w_12).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_172;}
                ;
                XC2QXB4Qct_170: ;
                {
                  {
                    NI64 k_469 = IL64(0);
                    NB8 X60Qx_960 = nextRun_0_bufycwoyy1(w_12);
                    if  (X60Qx_960) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_469 = (*w_12).i_0;
                          NI64 j_469 = (*w_12).j_0;
                          NI64 si_469 = IL64(1);
                          NI64 sj_469 = IL64(0);
                          NI64 last_469 = ((NI64)(k_469 + (*w_12).n_0));
                          if  (k_469 < last_469) {
                            while  (NIM_TRUE) {
                              {
                                outs_137[k_469] = ((NF64)xs_39[i_469]);
                                i_469 = ((NI64)(i_469 + si_469));
                                j_469 = ((NI64)(j_469 + sj_469));
                                k_469 = ((NI64)(k_469 + IL64(1)));}
                              if (!(k_469 < last_469)) break;}}
                          ;
                          XC2QXB4Qlx_177: ;}
                        X60Qx_960 = nextRun_0_bufycwoyy1(w_12);
                        if (!(X60Qx_960)) break;}}
                    ;
                    XC2QXB4Qlx_175: ;}}
                goto XC2QXB4Qce_171;
                XC2QXB4Qcl_172: ;
                {
                  if  ((!((*w_12).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_181;}
                  ;
                  XC2QXB4Qcz_182: ;
                  if  ((!((*w_12).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_181;}
                  ;
                  XC2QXB4Qct_179: ;
                  {
                    {
                      NI64 k_470 = IL64(0);
                      NB8 X60Qx_961 = nextRun_0_bufycwoyy1(w_12);
                      if  (X60Qx_961) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_470 = (*w_12).i_0;
                            NI64 j_470 = (*w_12).j_0;
                            NI64 si_470 = IL64(0);
                            NI64 sj_470 = IL64(1);
                            NI64 last_470 = ((NI64)(k_470 + (*w_12).n_0));
                            if  (k_470 < last_470) {
                              while  (NIM_TRUE) {
                                {
                                  outs_137[k_470] = ((NF64)xs_39[i_470]);
                                  i_470 = ((NI64)(i_470 + si_470));
                                  j_470 = ((NI64)(j_470 + sj_470));
                                  k_470 = ((NI64)(k_470 + IL64(1)));}
                                if (!(k_470 < last_470)) break;}}
                            ;
                            XC2QXB4Qlx_186: ;}
                          X60Qx_961 = nextRun_0_bufycwoyy1(w_12);
                          if (!(X60Qx_961)) break;}}
                      ;
                      XC2QXB4Qlx_184: ;}}
                  goto XC2QXB4Qce_180;
                  XC2QXB4Qcl_181: ;
                  {
                    {
                      NI64 k_471 = IL64(0);
                      NB8 X60Qx_962 = nextRun_0_bufycwoyy1(w_12);
                      if  (X60Qx_962) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_471 = (*w_12).i_0;
                            NI64 j_471 = (*w_12).j_0;
                            NI64 si_471 = (*w_12).si_0;
                            NI64 sj_471 = (*w_12).sj_0;
                            NI64 last_471 = ((NI64)(k_471 + (*w_12).n_0));
                            if  (k_471 < last_471) {
                              while  (NIM_TRUE) {
                                {
                                  outs_137[k_471] = ((NF64)xs_39[i_471]);
                                  i_471 = ((NI64)(i_471 + si_471));
                                  j_471 = ((NI64)(j_471 + sj_471));
                                  k_471 = ((NI64)(k_471 + IL64(1)));}
                                if (!(k_471 < last_471)) break;}}
                            ;
                            XC2QXB4Qlx_191: ;}
                          X60Qx_962 = nextRun_0_bufycwoyy1(w_12);
                          if (!(X60Qx_962)) break;}}
                      ;
                      XC2QXB4Qlx_189: ;}}
                  XC2QXB4Qce_180: ;}
                XC2QXB4Qce_171: ;}
              XC2QXB4Qce_162: ;}}
          break;
          default:
          {
            {
              }}
          break;}}}
    break;
    case IL64(8):
    {
      {
        NU64* xs_40;
        {
          {
            xs_40 = (*(&(*x_12).d_00.u64_0)).first_0;
            returnLabelX60Qh_2262: ;}}
        NU64* ys_39;
        {
          {
            ys_39 = (*(&(*x_12).d_00.u64_0)).first_0;
            returnLabelX60Qh_2265: ;}}
        NU64* os_31;
        {
          {
            os_31 = (*(&(*x_12).d_00.u64_0)).first_0;
            returnLabelX60Qh_2268: ;}}
        NI64 xlen_39;
        {
          {
            xlen_39 = (*(&(*x_12).d_00.u64_0)).count_0;
            returnLabelX60Qh_2271: ;}}
        NI64 ylen_39;
        {
          {
            ylen_39 = (*(&(*x_12).d_00.u64_0)).count_0;
            returnLabelX60Qh_2274: ;}}
        NI64 olen_39;
        {
          {
            olen_39 = (*(&(*x_12).d_00.u64_0)).count_0;
            returnLabelX60Qh_2277: ;}}
        switch ((*o_12).d_00.dtype_0){
          case IL64(9):
          {
            {
              NF32* outs_138;
              {
                {
                  outs_138 = (*(&(*o_12).d_00.f32_0)).first_0;
                  returnLabelX60Qh_2280: ;}}
              NI64 outlen_138;
              {
                {
                  outlen_138 = (*(&(*o_12).d_00.f32_0)).count_0;
                  returnLabelX60Qh_2283: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_6 = checkWalk_0_bufycwoyy1((&(*w_12)), xlen_39, ylen_39, outlen_138);
              if  (X60QcanRaise_6) {
                return X60QcanRaise_6;}
              ;
              if  ((!((*w_12).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_195;}
              ;
              XC2QXB4Qcz_196: ;
              if  ((!((*w_12).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_195;}
              ;
              XC2QXB4Qct_193: ;
              {
                {
                  NI64 k_472 = IL64(0);
                  NB8 X60Qx_963 = nextRun_0_bufycwoyy1(w_12);
                  if  (X60Qx_963) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_472 = (*w_12).i_0;
                        NI64 j_472 = (*w_12).j_0;
                        NI64 si_472 = IL64(1);
                        NI64 sj_472 = IL64(1);
                        NI64 last_472 = ((NI64)(k_472 + (*w_12).n_0));
                        if  (k_472 < last_472) {
                          while  (NIM_TRUE) {
                            {
                              NF32 X60Qx_964 = single_1_sincritmb(((NF64)xs_40[i_472]));
                              outs_138[k_472] = X60Qx_964;
                              i_472 = ((NI64)(i_472 + si_472));
                              j_472 = ((NI64)(j_472 + sj_472));
                              k_472 = ((NI64)(k_472 + IL64(1)));}
                            if (!(k_472 < last_472)) break;}}
                        ;
                        XC2QXB4Qlx_200: ;}
                      X60Qx_963 = nextRun_0_bufycwoyy1(w_12);
                      if (!(X60Qx_963)) break;}}
                  ;
                  XC2QXB4Qlx_198: ;}}
              goto XC2QXB4Qce_194;
              XC2QXB4Qcl_195: ;
              {
                if  ((!((*w_12).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_204;}
                ;
                XC2QXB4Qcz_205: ;
                if  ((!((*w_12).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_204;}
                ;
                XC2QXB4Qct_202: ;
                {
                  {
                    NI64 k_473 = IL64(0);
                    NB8 X60Qx_965 = nextRun_0_bufycwoyy1(w_12);
                    if  (X60Qx_965) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_473 = (*w_12).i_0;
                          NI64 j_473 = (*w_12).j_0;
                          NI64 si_473 = IL64(1);
                          NI64 sj_473 = IL64(0);
                          NI64 last_473 = ((NI64)(k_473 + (*w_12).n_0));
                          if  (k_473 < last_473) {
                            while  (NIM_TRUE) {
                              {
                                NF32 X60Qx_966 = single_1_sincritmb(((NF64)xs_40[i_473]));
                                outs_138[k_473] = X60Qx_966;
                                i_473 = ((NI64)(i_473 + si_473));
                                j_473 = ((NI64)(j_473 + sj_473));
                                k_473 = ((NI64)(k_473 + IL64(1)));}
                              if (!(k_473 < last_473)) break;}}
                          ;
                          XC2QXB4Qlx_209: ;}
                        X60Qx_965 = nextRun_0_bufycwoyy1(w_12);
                        if (!(X60Qx_965)) break;}}
                    ;
                    XC2QXB4Qlx_207: ;}}
                goto XC2QXB4Qce_203;
                XC2QXB4Qcl_204: ;
                {
                  if  ((!((*w_12).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_213;}
                  ;
                  XC2QXB4Qcz_214: ;
                  if  ((!((*w_12).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_213;}
                  ;
                  XC2QXB4Qct_211: ;
                  {
                    {
                      NI64 k_474 = IL64(0);
                      NB8 X60Qx_967 = nextRun_0_bufycwoyy1(w_12);
                      if  (X60Qx_967) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_474 = (*w_12).i_0;
                            NI64 j_474 = (*w_12).j_0;
                            NI64 si_474 = IL64(0);
                            NI64 sj_474 = IL64(1);
                            NI64 last_474 = ((NI64)(k_474 + (*w_12).n_0));
                            if  (k_474 < last_474) {
                              while  (NIM_TRUE) {
                                {
                                  NF32 X60Qx_968 = single_1_sincritmb(((NF64)xs_40[i_474]));
                                  outs_138[k_474] = X60Qx_968;
                                  i_474 = ((NI64)(i_474 + si_474));
                                  j_474 = ((NI64)(j_474 + sj_474));
                                  k_474 = ((NI64)(k_474 + IL64(1)));}
                                if (!(k_474 < last_474)) break;}}
                            ;
                            XC2QXB4Qlx_218: ;}
                          X60Qx_967 = nextRun_0_bufycwoyy1(w_12);
                          if (!(X60Qx_967)) break;}}
                      ;
                      XC2QXB4Qlx_216: ;}}
                  goto XC2QXB4Qce_212;
                  XC2QXB4Qcl_213: ;
                  {
                    {
                      NI64 k_475 = IL64(0);
                      NB8 X60Qx_969 = nextRun_0_bufycwoyy1(w_12);
                      if  (X60Qx_969) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_475 = (*w_12).i_0;
                            NI64 j_475 = (*w_12).j_0;
                            NI64 si_475 = (*w_12).si_0;
                            NI64 sj_475 = (*w_12).sj_0;
                            NI64 last_475 = ((NI64)(k_475 + (*w_12).n_0));
                            if  (k_475 < last_475) {
                              while  (NIM_TRUE) {
                                {
                                  NF32 X60Qx_970 = single_1_sincritmb(((NF64)xs_40[i_475]));
                                  outs_138[k_475] = X60Qx_970;
                                  i_475 = ((NI64)(i_475 + si_475));
                                  j_475 = ((NI64)(j_475 + sj_475));
                                  k_475 = ((NI64)(k_475 + IL64(1)));}
                                if (!(k_475 < last_475)) break;}}
                            ;
                            XC2QXB4Qlx_223: ;}
                          X60Qx_969 = nextRun_0_bufycwoyy1(w_12);
                          if (!(X60Qx_969)) break;}}
                      ;
                      XC2QXB4Qlx_221: ;}}
                  XC2QXB4Qce_212: ;}
                XC2QXB4Qce_203: ;}
              XC2QXB4Qce_194: ;}}
          break;
          case IL64(10):
          {
            {
              NF64* outs_139;
              {
                {
                  outs_139 = (*(&(*o_12).d_00.f64_0)).first_0;
                  returnLabelX60Qh_2286: ;}}
              NI64 outlen_139;
              {
                {
                  outlen_139 = (*(&(*o_12).d_00.f64_0)).count_0;
                  returnLabelX60Qh_2289: ;}}
              ErrorCode_0_sysvq0asl X60QcanRaise_7 = checkWalk_0_bufycwoyy1((&(*w_12)), xlen_39, ylen_39, outlen_139);
              if  (X60QcanRaise_7) {
                return X60QcanRaise_7;}
              ;
              if  ((!((*w_12).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_227;}
              ;
              XC2QXB4Qcz_228: ;
              if  ((!((*w_12).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_227;}
              ;
              XC2QXB4Qct_225: ;
              {
                {
                  NI64 k_476 = IL64(0);
                  NB8 X60Qx_971 = nextRun_0_bufycwoyy1(w_12);
                  if  (X60Qx_971) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_476 = (*w_12).i_0;
                        NI64 j_476 = (*w_12).j_0;
                        NI64 si_476 = IL64(1);
                        NI64 sj_476 = IL64(1);
                        NI64 last_476 = ((NI64)(k_476 + (*w_12).n_0));
                        if  (k_476 < last_476) {
                          while  (NIM_TRUE) {
                            {
                              outs_139[k_476] = ((NF64)xs_40[i_476]);
                              i_476 = ((NI64)(i_476 + si_476));
                              j_476 = ((NI64)(j_476 + sj_476));
                              k_476 = ((NI64)(k_476 + IL64(1)));}
                            if (!(k_476 < last_476)) break;}}
                        ;
                        XC2QXB4Qlx_232: ;}
                      X60Qx_971 = nextRun_0_bufycwoyy1(w_12);
                      if (!(X60Qx_971)) break;}}
                  ;
                  XC2QXB4Qlx_230: ;}}
              goto XC2QXB4Qce_226;
              XC2QXB4Qcl_227: ;
              {
                if  ((!((*w_12).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_236;}
                ;
                XC2QXB4Qcz_237: ;
                if  ((!((*w_12).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_236;}
                ;
                XC2QXB4Qct_234: ;
                {
                  {
                    NI64 k_477 = IL64(0);
                    NB8 X60Qx_972 = nextRun_0_bufycwoyy1(w_12);
                    if  (X60Qx_972) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_477 = (*w_12).i_0;
                          NI64 j_477 = (*w_12).j_0;
                          NI64 si_477 = IL64(1);
                          NI64 sj_477 = IL64(0);
                          NI64 last_477 = ((NI64)(k_477 + (*w_12).n_0));
                          if  (k_477 < last_477) {
                            while  (NIM_TRUE) {
                              {
                                outs_139[k_477] = ((NF64)xs_40[i_477]);
                                i_477 = ((NI64)(i_477 + si_477));
                                j_477 = ((NI64)(j_477 + sj_477));
                                k_477 = ((NI64)(k_477 + IL64(1)));}
                              if (!(k_477 < last_477)) break;}}
                          ;
                          XC2QXB4Qlx_241: ;}
                        X60Qx_972 = nextRun_0_bufycwoyy1(w_12);
                        if (!(X60Qx_972)) break;}}
                    ;
                    XC2QXB4Qlx_239: ;}}
                goto XC2QXB4Qce_235;
                XC2QXB4Qcl_236: ;
                {
                  if  ((!((*w_12).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_245;}
                  ;
                  XC2QXB4Qcz_246: ;
                  if  ((!((*w_12).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_245;}
                  ;
                  XC2QXB4Qct_243: ;
                  {
                    {
                      NI64 k_478 = IL64(0);
                      NB8 X60Qx_973 = nextRun_0_bufycwoyy1(w_12);
                      if  (X60Qx_973) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_478 = (*w_12).i_0;
                            NI64 j_478 = (*w_12).j_0;
                            NI64 si_478 = IL64(0);
                            NI64 sj_478 = IL64(1);
                            NI64 last_478 = ((NI64)(k_478 + (*w_12).n_0));
                            if  (k_478 < last_478) {
                              while  (NIM_TRUE) {
                                {
                                  outs_139[k_478] = ((NF64)xs_40[i_478]);
                                  i_478 = ((NI64)(i_478 + si_478));
                                  j_478 = ((NI64)(j_478 + sj_478));
                                  k_478 = ((NI64)(k_478 + IL64(1)));}
                                if (!(k_478 < last_478)) break;}}
                            ;
                            XC2QXB4Qlx_250: ;}
                          X60Qx_973 = nextRun_0_bufycwoyy1(w_12);
                          if (!(X60Qx_973)) break;}}
                      ;
                      XC2QXB4Qlx_248: ;}}
                  goto XC2QXB4Qce_244;
                  XC2QXB4Qcl_245: ;
                  {
                    {
                      NI64 k_479 = IL64(0);
                      NB8 X60Qx_974 = nextRun_0_bufycwoyy1(w_12);
                      if  (X60Qx_974) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_479 = (*w_12).i_0;
                            NI64 j_479 = (*w_12).j_0;
                            NI64 si_479 = (*w_12).si_0;
                            NI64 sj_479 = (*w_12).sj_0;
                            NI64 last_479 = ((NI64)(k_479 + (*w_12).n_0));
                            if  (k_479 < last_479) {
                              while  (NIM_TRUE) {
                                {
                                  outs_139[k_479] = ((NF64)xs_40[i_479]);
                                  i_479 = ((NI64)(i_479 + si_479));
                                  j_479 = ((NI64)(j_479 + sj_479));
                                  k_479 = ((NI64)(k_479 + IL64(1)));}
                                if (!(k_479 < last_479)) break;}}
                            ;
                            XC2QXB4Qlx_255: ;}
                          X60Qx_974 = nextRun_0_bufycwoyy1(w_12);
                          if (!(X60Qx_974)) break;}}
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
static inline NB8* rowOf_0_Iwzqol01_casgqvlte(Numbers_0_I7ro4cf1_ariqv3zzs* x_86){
  NB8* result_24;
  result_24 = (*x_86).first_0;
  return result_24;}
static inline NF32 single_1_sincritmb(NF64 x_1){
  NF32 result_1;
  result_1 = ((NF32)x_1);
  return result_1;}
static inline NF64 clamped_0_kerwu16of(NF64 v_4, NF64 least_0, NF64 most_0){
  NF64 result_22;
  if  ((!(v_4 == v_4))) {
    {
      result_22 = 0.0;}}
  else {
    {
      if  (most_0 < v_4) {
        {
          result_22 = most_0;}}
      else {
        {
          if  (v_4 < least_0) {
            {
              result_22 = least_0;}}
          else {
            {
              result_22 = v_4;}}
          ;}}
      ;}}
  ;
  return result_22;}
static inline NI8 wholeInt8_0_wraio4z7v1(NF64 x_0){
  NI8 result_24;
  result_24 = ((NI8)x_0);
  return result_24;}
static inline NI16 wholeInt16_0_wraio4z7v1(NF64 x_2){
  NI16 result_26;
  result_26 = ((NI16)x_2);
  return result_26;}
static inline NI32 wholeInt32_0_wraio4z7v1(NF64 x_4){
  NI32 result_28;
  result_28 = ((NI32)x_4);
  return result_28;}
static inline NI64 floatToSigned_0_kerwu16of(NF64 v_2, NI64 bits_11){
  NI64 result_20;
  NF64 X60Qx_53;
  if  (bits_11 == IL64(64)) {
    {
      X60Qx_53 = 9.223372036854776e+18;}}
  else {
    {
      NI64 X60Qx_54;
      {
        {
          if  (bits_11 == IL64(8)) {
            {
              X60Qx_54 = ((NI64)IL64(256));}}
          else {
            {
              if  (bits_11 == IL64(16)) {
                {
                  X60Qx_54 = ((NI64)IL64(65536));}}
              else {
                {
                  if  (bits_11 == IL64(32)) {
                    {
                      X60Qx_54 = ((NI64)IL64(4294967296));}}
                  else {
                    {
                      X60Qx_54 = ((NI64)IL64(2));}}
                  ;}}
              ;}}
          ;
          returnLabelX60Qh_129: ;}}
      X60Qx_53 = ((NF64)((NI64)(X60Qx_54 / ((NI64)IL64(2)))));}}
  ;
  NF64 half_1 = X60Qx_53;
  if  ((!(v_2 == v_2))) {
    {
      result_20 = ((NI64)IL64(0));}}
  else {
    {
      if  (half_1 <= v_2) {
        {
          NI64 X60Qx_55;
          if  (bits_11 == IL64(64)) {
            {
              X60Qx_55 = ((NI64)IL64(9223372036854775807));}}
          else {
            {
              NI64 X60Qx_56;
              {
                {
                  if  (bits_11 == IL64(8)) {
                    {
                      X60Qx_56 = ((NI64)IL64(256));}}
                  else {
                    {
                      if  (bits_11 == IL64(16)) {
                        {
                          X60Qx_56 = ((NI64)IL64(65536));}}
                      else {
                        {
                          if  (bits_11 == IL64(32)) {
                            {
                              X60Qx_56 = ((NI64)IL64(4294967296));}}
                          else {
                            {
                              X60Qx_56 = ((NI64)IL64(2));}}
                          ;}}
                      ;}}
                  ;
                  returnLabelX60Qh_132: ;}}
              X60Qx_55 = ((NI64)(((NI64)(X60Qx_56 / ((NI64)IL64(2)))) - ((NI64)IL64(1))));}}
          ;
          result_20 = X60Qx_55;}}
      else {
        {
          if  (v_2 <= ((NF64)- half_1)) {
            {
              NI64 X60Qx_57;
              if  (bits_11 == IL64(64)) {
                {
                  X60Qx_57 = ((NI64)(IL64(-9223372036854775807) - IL64(1)));}}
              else {
                {
                  NI64 X60Qx_58;
                  {
                    {
                      if  (bits_11 == IL64(8)) {
                        {
                          X60Qx_58 = ((NI64)IL64(256));}}
                      else {
                        {
                          if  (bits_11 == IL64(16)) {
                            {
                              X60Qx_58 = ((NI64)IL64(65536));}}
                          else {
                            {
                              if  (bits_11 == IL64(32)) {
                                {
                                  X60Qx_58 = ((NI64)IL64(4294967296));}}
                              else {
                                {
                                  X60Qx_58 = ((NI64)IL64(2));}}
                              ;}}
                          ;}}
                      ;
                      returnLabelX60Qh_135: ;}}
                  X60Qx_57 = ((NI64)- ((NI64)(X60Qx_58 / ((NI64)IL64(2)))));}}
              ;
              result_20 = X60Qx_57;}}
          else {
            {
              result_20 = ((NI64)v_2);}}
          ;}}
      ;}}
  ;
  return result_20;}
static inline NU8 wholeUint8_0_wraio4z7v1(NF64 x_6){
  NU8 result_30;
  result_30 = ((NU8)x_6);
  return result_30;}
static inline NU16 wholeUint16_0_wraio4z7v1(NF64 x_8){
  NU16 result_32;
  result_32 = ((NU16)x_8);
  return result_32;}
static inline NU32 wholeUint32_0_wraio4z7v1(NF64 x_10){
  NU32 result_34;
  result_34 = ((NU32)x_10);
  return result_34;}
static inline NU64 floatToUnsigned_0_kerwu16of(NF64 v_3, NI64 bits_12){
  NU64 result_21;
  NF64 X60Qx_59;
  if  (bits_12 == IL64(64)) {
    {
      X60Qx_59 = 1.8446744073709552e+19;}}
  else {
    {
      NI64 X60Qx_60;
      {
        {
          if  (bits_12 == IL64(8)) {
            {
              X60Qx_60 = ((NI64)IL64(256));}}
          else {
            {
              if  (bits_12 == IL64(16)) {
                {
                  X60Qx_60 = ((NI64)IL64(65536));}}
              else {
                {
                  if  (bits_12 == IL64(32)) {
                    {
                      X60Qx_60 = ((NI64)IL64(4294967296));}}
                  else {
                    {
                      X60Qx_60 = ((NI64)IL64(2));}}
                  ;}}
              ;}}
          ;
          returnLabelX60Qh_138: ;}}
      X60Qx_59 = ((NF64)X60Qx_60);}}
  ;
  NF64 span_1 = X60Qx_59;
  if  (span_1 <= v_3) {
    {
      NU64 X60Qx_61;
      if  (bits_12 == IL64(64)) {
        {
          X60Qx_61 = ((NU64)18446744073709551615ull);}}
      else {
        {
          NI64 X60Qx_62;
          {
            {
              if  (bits_12 == IL64(8)) {
                {
                  X60Qx_62 = ((NI64)IL64(256));}}
              else {
                {
                  if  (bits_12 == IL64(16)) {
                    {
                      X60Qx_62 = ((NI64)IL64(65536));}}
                  else {
                    {
                      if  (bits_12 == IL64(32)) {
                        {
                          X60Qx_62 = ((NI64)IL64(4294967296));}}
                      else {
                        {
                          X60Qx_62 = ((NI64)IL64(2));}}
                      ;}}
                  ;}}
              ;
              returnLabelX60Qh_141: ;}}
          X60Qx_61 = ((NU64)((NI64)(X60Qx_62 - ((NI64)IL64(1)))));}}
      ;
      result_21 = X60Qx_61;}}
  else {
    {
      if  (1.0 <= v_3) {
        {
          result_21 = ((NU64)v_3);}}
      else {
        {
          result_21 = ((NU64)0ull);}}
      ;}}
  ;
  return result_21;}
