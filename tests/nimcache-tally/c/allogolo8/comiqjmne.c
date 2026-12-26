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
typedef N_CDECL_PTR(void,  X60Qt_0_IApointerZSEAcdeclZAfalseZAR18_ariqv3zzs)(void*);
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
static inline NI64 binarySigned_0_kerwu16of(BinaryOp_0_opsouyxpu op_3, NI64 a_9, NI64 b_6, NI64 bits_3);
static inline NU64 binaryUnsigned_0_kerwu16of(BinaryOp_0_opsouyxpu op_5, NU64 a_12, NU64 b_8, NI64 bits_7);
static inline NB8 both_0_kerwu16of(NB8 a_15, NB8 b_10);
static inline NB8 either_0_kerwu16of(NB8 a_16, NB8 b_11);
static inline NI64 plusQpercentQ_3_sysvq0asl(NI64 x_137, NI64 y_94);
static inline NI64 wrapSigned_0_kerwu16of(NI64 x_0, NI64 bits_1);
static inline NI64 minusQpercentQ_3_sysvq0asl(NI64 x_141, NI64 y_98);
static inline NI64 starQpercentQ_3_sysvq0asl(NI64 x_145, NI64 y_102);
extern NI64 powerSigned_0_kerwu16of(NI64 a_8, NI64 b_5, NI64 bits_2);
static inline NU64 wrapUnsigned_0_kerwu16of(NU64 x_1, NI64 bits_5);
extern NU64 powerUnsigned_0_kerwu16of(NU64 a_11, NU64 b_7, NI64 bits_6);
static inline NI64 nimCheckDiv(NI64 d_0);
extern N_NOINLINE void __attribute__((noreturn)) panic_0_sysvq0asl(string_0_sysvq0asl s_81);
extern LongString_0_sysvq0asl const strlit_0_I6183454302388661071_sysvq0asl;
ErrorCode_0_sysvq0asl signedBits_0_comiqjmne(BinaryOp_0_opsouyxpu op_0, Walk_0_bufycwoyy1* w_0, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* x_0, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* y_0, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* o_0){
  switch ((*x_0).d_00.dtype_0){
    case IL64(1):
    {
      {
        NI8* xs_0;
        {
          {
            xs_0 = (*(&(*x_0).d_00.i8_0)).first_0;
            returnLabelX60Qh_3: ;}}
        NI8* ys_0;
        {
          {
            ys_0 = (*(&(*y_0).d_00.i8_0)).first_0;
            returnLabelX60Qh_6: ;}}
        NI8* os_0;
        {
          {
            os_0 = (*(&(*o_0).d_00.i8_0)).first_0;
            returnLabelX60Qh_9: ;}}
        NI64 xlen_0;
        {
          {
            xlen_0 = (*(&(*x_0).d_00.i8_0)).count_0;
            returnLabelX60Qh_12: ;}}
        NI64 ylen_0;
        {
          {
            ylen_0 = (*(&(*y_0).d_00.i8_0)).count_0;
            returnLabelX60Qh_15: ;}}
        NI64 olen_0;
        {
          {
            olen_0 = (*(&(*o_0).d_00.i8_0)).count_0;
            returnLabelX60Qh_18: ;}}
        switch (op_0){
          case IL64(20):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_0 = checkWalk_0_bufycwoyy1((&(*w_0)), xlen_0, ylen_0, olen_0);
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
                              os_0[k_0] = ((NI8)(xs_0[i_0] & ys_0[j_0]));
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
                                os_0[k_1] = ((NI8)(xs_0[i_1] & ys_0[j_1]));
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
                                  os_0[k_2] = ((NI8)(xs_0[i_2] & ys_0[j_2]));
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
                                  os_0[k_3] = ((NI8)(xs_0[i_3] & ys_0[j_3]));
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
          break;
          case IL64(21):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_1 = checkWalk_0_bufycwoyy1((&(*w_0)), xlen_0, ylen_0, olen_0);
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
                              os_0[k_4] = ((NI8)(xs_0[i_4] | ys_0[j_4]));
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
                    NB8 X60Qx_5 = nextRun_0_bufycwoyy1(w_0);
                    if  (X60Qx_5) {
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
                                os_0[k_5] = ((NI8)(xs_0[i_5] | ys_0[j_5]));
                                i_5 = ((NI64)(i_5 + si_5));
                                j_5 = ((NI64)(j_5 + sj_5));
                                k_5 = ((NI64)(k_5 + IL64(1)));}
                              if (!(k_5 < last_5)) break;}}
                          ;
                          XC2QXB4Qlx_49: ;}
                        X60Qx_5 = nextRun_0_bufycwoyy1(w_0);
                        if (!(X60Qx_5)) break;}}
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
                      NB8 X60Qx_6 = nextRun_0_bufycwoyy1(w_0);
                      if  (X60Qx_6) {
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
                                  os_0[k_6] = ((NI8)(xs_0[i_6] | ys_0[j_6]));
                                  i_6 = ((NI64)(i_6 + si_6));
                                  j_6 = ((NI64)(j_6 + sj_6));
                                  k_6 = ((NI64)(k_6 + IL64(1)));}
                                if (!(k_6 < last_6)) break;}}
                            ;
                            XC2QXB4Qlx_58: ;}
                          X60Qx_6 = nextRun_0_bufycwoyy1(w_0);
                          if (!(X60Qx_6)) break;}}
                      ;
                      XC2QXB4Qlx_56: ;}}
                  goto XC2QXB4Qce_52;
                  XC2QXB4Qcl_53: ;
                  {
                    {
                      NI64 k_7 = IL64(0);
                      NB8 X60Qx_7 = nextRun_0_bufycwoyy1(w_0);
                      if  (X60Qx_7) {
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
                                  os_0[k_7] = ((NI8)(xs_0[i_7] | ys_0[j_7]));
                                  i_7 = ((NI64)(i_7 + si_7));
                                  j_7 = ((NI64)(j_7 + sj_7));
                                  k_7 = ((NI64)(k_7 + IL64(1)));}
                                if (!(k_7 < last_7)) break;}}
                            ;
                            XC2QXB4Qlx_63: ;}
                          X60Qx_7 = nextRun_0_bufycwoyy1(w_0);
                          if (!(X60Qx_7)) break;}}
                      ;
                      XC2QXB4Qlx_61: ;}}
                  XC2QXB4Qce_52: ;}
                XC2QXB4Qce_43: ;}
              XC2QXB4Qce_34: ;}}
          break;
          case IL64(22):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_2 = checkWalk_0_bufycwoyy1((&(*w_0)), xlen_0, ylen_0, olen_0);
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
                  NB8 X60Qx_8 = nextRun_0_bufycwoyy1(w_0);
                  if  (X60Qx_8) {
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
                              os_0[k_8] = ((NI8)(xs_0[i_8] ^ ys_0[j_8]));
                              i_8 = ((NI64)(i_8 + si_8));
                              j_8 = ((NI64)(j_8 + sj_8));
                              k_8 = ((NI64)(k_8 + IL64(1)));}
                            if (!(k_8 < last_8)) break;}}
                        ;
                        XC2QXB4Qlx_72: ;}
                      X60Qx_8 = nextRun_0_bufycwoyy1(w_0);
                      if (!(X60Qx_8)) break;}}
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
                    NB8 X60Qx_9 = nextRun_0_bufycwoyy1(w_0);
                    if  (X60Qx_9) {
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
                                os_0[k_9] = ((NI8)(xs_0[i_9] ^ ys_0[j_9]));
                                i_9 = ((NI64)(i_9 + si_9));
                                j_9 = ((NI64)(j_9 + sj_9));
                                k_9 = ((NI64)(k_9 + IL64(1)));}
                              if (!(k_9 < last_9)) break;}}
                          ;
                          XC2QXB4Qlx_81: ;}
                        X60Qx_9 = nextRun_0_bufycwoyy1(w_0);
                        if (!(X60Qx_9)) break;}}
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
                      NB8 X60Qx_10 = nextRun_0_bufycwoyy1(w_0);
                      if  (X60Qx_10) {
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
                                  os_0[k_10] = ((NI8)(xs_0[i_10] ^ ys_0[j_10]));
                                  i_10 = ((NI64)(i_10 + si_10));
                                  j_10 = ((NI64)(j_10 + sj_10));
                                  k_10 = ((NI64)(k_10 + IL64(1)));}
                                if (!(k_10 < last_10)) break;}}
                            ;
                            XC2QXB4Qlx_90: ;}
                          X60Qx_10 = nextRun_0_bufycwoyy1(w_0);
                          if (!(X60Qx_10)) break;}}
                      ;
                      XC2QXB4Qlx_88: ;}}
                  goto XC2QXB4Qce_84;
                  XC2QXB4Qcl_85: ;
                  {
                    {
                      NI64 k_11 = IL64(0);
                      NB8 X60Qx_11 = nextRun_0_bufycwoyy1(w_0);
                      if  (X60Qx_11) {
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
                                  os_0[k_11] = ((NI8)(xs_0[i_11] ^ ys_0[j_11]));
                                  i_11 = ((NI64)(i_11 + si_11));
                                  j_11 = ((NI64)(j_11 + sj_11));
                                  k_11 = ((NI64)(k_11 + IL64(1)));}
                                if (!(k_11 < last_11)) break;}}
                            ;
                            XC2QXB4Qlx_95: ;}
                          X60Qx_11 = nextRun_0_bufycwoyy1(w_0);
                          if (!(X60Qx_11)) break;}}
                      ;
                      XC2QXB4Qlx_93: ;}}
                  XC2QXB4Qce_84: ;}
                XC2QXB4Qce_75: ;}
              XC2QXB4Qce_66: ;}}
          break;
          case IL64(23):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_3 = checkWalk_0_bufycwoyy1((&(*w_0)), xlen_0, ylen_0, olen_0);
              if  (X60QcanRaise_3) {
                return X60QcanRaise_3;}
              ;
              {
                NI64 k_12 = IL64(0);
                NB8 X60Qx_12 = nextRun_0_bufycwoyy1(w_0);
                if  (X60Qx_12) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_12 = (*w_0).i_0;
                      NI64 j_12 = (*w_0).j_0;
                      NI64 si_12 = (*w_0).si_0;
                      NI64 sj_12 = (*w_0).sj_0;
                      NI64 last_12 = ((NI64)(k_12 + (*w_0).n_0));
                      if  (k_12 < last_12) {
                        while  (NIM_TRUE) {
                          {
                            NI64 X60Qx_13 = binarySigned_0_kerwu16of(IL64(23), ((NI64)xs_0[i_12]), ((NI64)ys_0[j_12]), ((NI64)IL64(8)));
                            os_0[k_12] = ((NI8)X60Qx_13);
                            i_12 = ((NI64)(i_12 + si_12));
                            j_12 = ((NI64)(j_12 + sj_12));
                            k_12 = ((NI64)(k_12 + IL64(1)));}
                          if (!(k_12 < last_12)) break;}}
                      ;
                      XC2QXB4Qlx_100: ;}
                    X60Qx_12 = nextRun_0_bufycwoyy1(w_0);
                    if (!(X60Qx_12)) break;}}
                ;
                XC2QXB4Qlx_98: ;}}}
          break;
          default:
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_4 = checkWalk_0_bufycwoyy1((&(*w_0)), xlen_0, ylen_0, olen_0);
              if  (X60QcanRaise_4) {
                return X60QcanRaise_4;}
              ;
              {
                NI64 k_13 = IL64(0);
                NB8 X60Qx_14 = nextRun_0_bufycwoyy1(w_0);
                if  (X60Qx_14) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_13 = (*w_0).i_0;
                      NI64 j_13 = (*w_0).j_0;
                      NI64 si_13 = (*w_0).si_0;
                      NI64 sj_13 = (*w_0).sj_0;
                      NI64 last_13 = ((NI64)(k_13 + (*w_0).n_0));
                      if  (k_13 < last_13) {
                        while  (NIM_TRUE) {
                          {
                            NI64 X60Qx_15 = binarySigned_0_kerwu16of(IL64(24), ((NI64)xs_0[i_13]), ((NI64)ys_0[j_13]), ((NI64)IL64(8)));
                            os_0[k_13] = ((NI8)X60Qx_15);
                            i_13 = ((NI64)(i_13 + si_13));
                            j_13 = ((NI64)(j_13 + sj_13));
                            k_13 = ((NI64)(k_13 + IL64(1)));}
                          if (!(k_13 < last_13)) break;}}
                      ;
                      XC2QXB4Qlx_105: ;}
                    X60Qx_14 = nextRun_0_bufycwoyy1(w_0);
                    if (!(X60Qx_14)) break;}}
                ;
                XC2QXB4Qlx_103: ;}}}
          break;}}}
    break;
    case IL64(2):
    {
      {
        NI16* xs_1;
        {
          {
            xs_1 = (*(&(*x_0).d_00.i16_0)).first_0;
            returnLabelX60Qh_21: ;}}
        NI16* ys_1;
        {
          {
            ys_1 = (*(&(*y_0).d_00.i16_0)).first_0;
            returnLabelX60Qh_24: ;}}
        NI16* os_1;
        {
          {
            os_1 = (*(&(*o_0).d_00.i16_0)).first_0;
            returnLabelX60Qh_27: ;}}
        NI64 xlen_1;
        {
          {
            xlen_1 = (*(&(*x_0).d_00.i16_0)).count_0;
            returnLabelX60Qh_30: ;}}
        NI64 ylen_1;
        {
          {
            ylen_1 = (*(&(*y_0).d_00.i16_0)).count_0;
            returnLabelX60Qh_33: ;}}
        NI64 olen_1;
        {
          {
            olen_1 = (*(&(*o_0).d_00.i16_0)).count_0;
            returnLabelX60Qh_36: ;}}
        switch (op_0){
          case IL64(20):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_5 = checkWalk_0_bufycwoyy1((&(*w_0)), xlen_1, ylen_1, olen_1);
              if  (X60QcanRaise_5) {
                return X60QcanRaise_5;}
              ;
              if  ((!((*w_0).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_109;}
              ;
              XC2QXB4Qcz_110: ;
              if  ((!((*w_0).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_109;}
              ;
              XC2QXB4Qct_107: ;
              {
                {
                  NI64 k_14 = IL64(0);
                  NB8 X60Qx_16 = nextRun_0_bufycwoyy1(w_0);
                  if  (X60Qx_16) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_14 = (*w_0).i_0;
                        NI64 j_14 = (*w_0).j_0;
                        NI64 si_14 = IL64(1);
                        NI64 sj_14 = IL64(1);
                        NI64 last_14 = ((NI64)(k_14 + (*w_0).n_0));
                        if  (k_14 < last_14) {
                          while  (NIM_TRUE) {
                            {
                              os_1[k_14] = ((NI16)(xs_1[i_14] & ys_1[j_14]));
                              i_14 = ((NI64)(i_14 + si_14));
                              j_14 = ((NI64)(j_14 + sj_14));
                              k_14 = ((NI64)(k_14 + IL64(1)));}
                            if (!(k_14 < last_14)) break;}}
                        ;
                        XC2QXB4Qlx_114: ;}
                      X60Qx_16 = nextRun_0_bufycwoyy1(w_0);
                      if (!(X60Qx_16)) break;}}
                  ;
                  XC2QXB4Qlx_112: ;}}
              goto XC2QXB4Qce_108;
              XC2QXB4Qcl_109: ;
              {
                if  ((!((*w_0).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_118;}
                ;
                XC2QXB4Qcz_119: ;
                if  ((!((*w_0).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_118;}
                ;
                XC2QXB4Qct_116: ;
                {
                  {
                    NI64 k_15 = IL64(0);
                    NB8 X60Qx_17 = nextRun_0_bufycwoyy1(w_0);
                    if  (X60Qx_17) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_15 = (*w_0).i_0;
                          NI64 j_15 = (*w_0).j_0;
                          NI64 si_15 = IL64(1);
                          NI64 sj_15 = IL64(0);
                          NI64 last_15 = ((NI64)(k_15 + (*w_0).n_0));
                          if  (k_15 < last_15) {
                            while  (NIM_TRUE) {
                              {
                                os_1[k_15] = ((NI16)(xs_1[i_15] & ys_1[j_15]));
                                i_15 = ((NI64)(i_15 + si_15));
                                j_15 = ((NI64)(j_15 + sj_15));
                                k_15 = ((NI64)(k_15 + IL64(1)));}
                              if (!(k_15 < last_15)) break;}}
                          ;
                          XC2QXB4Qlx_123: ;}
                        X60Qx_17 = nextRun_0_bufycwoyy1(w_0);
                        if (!(X60Qx_17)) break;}}
                    ;
                    XC2QXB4Qlx_121: ;}}
                goto XC2QXB4Qce_117;
                XC2QXB4Qcl_118: ;
                {
                  if  ((!((*w_0).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_127;}
                  ;
                  XC2QXB4Qcz_128: ;
                  if  ((!((*w_0).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_127;}
                  ;
                  XC2QXB4Qct_125: ;
                  {
                    {
                      NI64 k_16 = IL64(0);
                      NB8 X60Qx_18 = nextRun_0_bufycwoyy1(w_0);
                      if  (X60Qx_18) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_16 = (*w_0).i_0;
                            NI64 j_16 = (*w_0).j_0;
                            NI64 si_16 = IL64(0);
                            NI64 sj_16 = IL64(1);
                            NI64 last_16 = ((NI64)(k_16 + (*w_0).n_0));
                            if  (k_16 < last_16) {
                              while  (NIM_TRUE) {
                                {
                                  os_1[k_16] = ((NI16)(xs_1[i_16] & ys_1[j_16]));
                                  i_16 = ((NI64)(i_16 + si_16));
                                  j_16 = ((NI64)(j_16 + sj_16));
                                  k_16 = ((NI64)(k_16 + IL64(1)));}
                                if (!(k_16 < last_16)) break;}}
                            ;
                            XC2QXB4Qlx_132: ;}
                          X60Qx_18 = nextRun_0_bufycwoyy1(w_0);
                          if (!(X60Qx_18)) break;}}
                      ;
                      XC2QXB4Qlx_130: ;}}
                  goto XC2QXB4Qce_126;
                  XC2QXB4Qcl_127: ;
                  {
                    {
                      NI64 k_17 = IL64(0);
                      NB8 X60Qx_19 = nextRun_0_bufycwoyy1(w_0);
                      if  (X60Qx_19) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_17 = (*w_0).i_0;
                            NI64 j_17 = (*w_0).j_0;
                            NI64 si_17 = (*w_0).si_0;
                            NI64 sj_17 = (*w_0).sj_0;
                            NI64 last_17 = ((NI64)(k_17 + (*w_0).n_0));
                            if  (k_17 < last_17) {
                              while  (NIM_TRUE) {
                                {
                                  os_1[k_17] = ((NI16)(xs_1[i_17] & ys_1[j_17]));
                                  i_17 = ((NI64)(i_17 + si_17));
                                  j_17 = ((NI64)(j_17 + sj_17));
                                  k_17 = ((NI64)(k_17 + IL64(1)));}
                                if (!(k_17 < last_17)) break;}}
                            ;
                            XC2QXB4Qlx_137: ;}
                          X60Qx_19 = nextRun_0_bufycwoyy1(w_0);
                          if (!(X60Qx_19)) break;}}
                      ;
                      XC2QXB4Qlx_135: ;}}
                  XC2QXB4Qce_126: ;}
                XC2QXB4Qce_117: ;}
              XC2QXB4Qce_108: ;}}
          break;
          case IL64(21):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_6 = checkWalk_0_bufycwoyy1((&(*w_0)), xlen_1, ylen_1, olen_1);
              if  (X60QcanRaise_6) {
                return X60QcanRaise_6;}
              ;
              if  ((!((*w_0).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_141;}
              ;
              XC2QXB4Qcz_142: ;
              if  ((!((*w_0).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_141;}
              ;
              XC2QXB4Qct_139: ;
              {
                {
                  NI64 k_18 = IL64(0);
                  NB8 X60Qx_20 = nextRun_0_bufycwoyy1(w_0);
                  if  (X60Qx_20) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_18 = (*w_0).i_0;
                        NI64 j_18 = (*w_0).j_0;
                        NI64 si_18 = IL64(1);
                        NI64 sj_18 = IL64(1);
                        NI64 last_18 = ((NI64)(k_18 + (*w_0).n_0));
                        if  (k_18 < last_18) {
                          while  (NIM_TRUE) {
                            {
                              os_1[k_18] = ((NI16)(xs_1[i_18] | ys_1[j_18]));
                              i_18 = ((NI64)(i_18 + si_18));
                              j_18 = ((NI64)(j_18 + sj_18));
                              k_18 = ((NI64)(k_18 + IL64(1)));}
                            if (!(k_18 < last_18)) break;}}
                        ;
                        XC2QXB4Qlx_146: ;}
                      X60Qx_20 = nextRun_0_bufycwoyy1(w_0);
                      if (!(X60Qx_20)) break;}}
                  ;
                  XC2QXB4Qlx_144: ;}}
              goto XC2QXB4Qce_140;
              XC2QXB4Qcl_141: ;
              {
                if  ((!((*w_0).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_150;}
                ;
                XC2QXB4Qcz_151: ;
                if  ((!((*w_0).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_150;}
                ;
                XC2QXB4Qct_148: ;
                {
                  {
                    NI64 k_19 = IL64(0);
                    NB8 X60Qx_21 = nextRun_0_bufycwoyy1(w_0);
                    if  (X60Qx_21) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_19 = (*w_0).i_0;
                          NI64 j_19 = (*w_0).j_0;
                          NI64 si_19 = IL64(1);
                          NI64 sj_19 = IL64(0);
                          NI64 last_19 = ((NI64)(k_19 + (*w_0).n_0));
                          if  (k_19 < last_19) {
                            while  (NIM_TRUE) {
                              {
                                os_1[k_19] = ((NI16)(xs_1[i_19] | ys_1[j_19]));
                                i_19 = ((NI64)(i_19 + si_19));
                                j_19 = ((NI64)(j_19 + sj_19));
                                k_19 = ((NI64)(k_19 + IL64(1)));}
                              if (!(k_19 < last_19)) break;}}
                          ;
                          XC2QXB4Qlx_155: ;}
                        X60Qx_21 = nextRun_0_bufycwoyy1(w_0);
                        if (!(X60Qx_21)) break;}}
                    ;
                    XC2QXB4Qlx_153: ;}}
                goto XC2QXB4Qce_149;
                XC2QXB4Qcl_150: ;
                {
                  if  ((!((*w_0).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_159;}
                  ;
                  XC2QXB4Qcz_160: ;
                  if  ((!((*w_0).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_159;}
                  ;
                  XC2QXB4Qct_157: ;
                  {
                    {
                      NI64 k_20 = IL64(0);
                      NB8 X60Qx_22 = nextRun_0_bufycwoyy1(w_0);
                      if  (X60Qx_22) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_20 = (*w_0).i_0;
                            NI64 j_20 = (*w_0).j_0;
                            NI64 si_20 = IL64(0);
                            NI64 sj_20 = IL64(1);
                            NI64 last_20 = ((NI64)(k_20 + (*w_0).n_0));
                            if  (k_20 < last_20) {
                              while  (NIM_TRUE) {
                                {
                                  os_1[k_20] = ((NI16)(xs_1[i_20] | ys_1[j_20]));
                                  i_20 = ((NI64)(i_20 + si_20));
                                  j_20 = ((NI64)(j_20 + sj_20));
                                  k_20 = ((NI64)(k_20 + IL64(1)));}
                                if (!(k_20 < last_20)) break;}}
                            ;
                            XC2QXB4Qlx_164: ;}
                          X60Qx_22 = nextRun_0_bufycwoyy1(w_0);
                          if (!(X60Qx_22)) break;}}
                      ;
                      XC2QXB4Qlx_162: ;}}
                  goto XC2QXB4Qce_158;
                  XC2QXB4Qcl_159: ;
                  {
                    {
                      NI64 k_21 = IL64(0);
                      NB8 X60Qx_23 = nextRun_0_bufycwoyy1(w_0);
                      if  (X60Qx_23) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_21 = (*w_0).i_0;
                            NI64 j_21 = (*w_0).j_0;
                            NI64 si_21 = (*w_0).si_0;
                            NI64 sj_21 = (*w_0).sj_0;
                            NI64 last_21 = ((NI64)(k_21 + (*w_0).n_0));
                            if  (k_21 < last_21) {
                              while  (NIM_TRUE) {
                                {
                                  os_1[k_21] = ((NI16)(xs_1[i_21] | ys_1[j_21]));
                                  i_21 = ((NI64)(i_21 + si_21));
                                  j_21 = ((NI64)(j_21 + sj_21));
                                  k_21 = ((NI64)(k_21 + IL64(1)));}
                                if (!(k_21 < last_21)) break;}}
                            ;
                            XC2QXB4Qlx_169: ;}
                          X60Qx_23 = nextRun_0_bufycwoyy1(w_0);
                          if (!(X60Qx_23)) break;}}
                      ;
                      XC2QXB4Qlx_167: ;}}
                  XC2QXB4Qce_158: ;}
                XC2QXB4Qce_149: ;}
              XC2QXB4Qce_140: ;}}
          break;
          case IL64(22):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_7 = checkWalk_0_bufycwoyy1((&(*w_0)), xlen_1, ylen_1, olen_1);
              if  (X60QcanRaise_7) {
                return X60QcanRaise_7;}
              ;
              if  ((!((*w_0).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_173;}
              ;
              XC2QXB4Qcz_174: ;
              if  ((!((*w_0).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_173;}
              ;
              XC2QXB4Qct_171: ;
              {
                {
                  NI64 k_22 = IL64(0);
                  NB8 X60Qx_24 = nextRun_0_bufycwoyy1(w_0);
                  if  (X60Qx_24) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_22 = (*w_0).i_0;
                        NI64 j_22 = (*w_0).j_0;
                        NI64 si_22 = IL64(1);
                        NI64 sj_22 = IL64(1);
                        NI64 last_22 = ((NI64)(k_22 + (*w_0).n_0));
                        if  (k_22 < last_22) {
                          while  (NIM_TRUE) {
                            {
                              os_1[k_22] = ((NI16)(xs_1[i_22] ^ ys_1[j_22]));
                              i_22 = ((NI64)(i_22 + si_22));
                              j_22 = ((NI64)(j_22 + sj_22));
                              k_22 = ((NI64)(k_22 + IL64(1)));}
                            if (!(k_22 < last_22)) break;}}
                        ;
                        XC2QXB4Qlx_178: ;}
                      X60Qx_24 = nextRun_0_bufycwoyy1(w_0);
                      if (!(X60Qx_24)) break;}}
                  ;
                  XC2QXB4Qlx_176: ;}}
              goto XC2QXB4Qce_172;
              XC2QXB4Qcl_173: ;
              {
                if  ((!((*w_0).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_182;}
                ;
                XC2QXB4Qcz_183: ;
                if  ((!((*w_0).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_182;}
                ;
                XC2QXB4Qct_180: ;
                {
                  {
                    NI64 k_23 = IL64(0);
                    NB8 X60Qx_25 = nextRun_0_bufycwoyy1(w_0);
                    if  (X60Qx_25) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_23 = (*w_0).i_0;
                          NI64 j_23 = (*w_0).j_0;
                          NI64 si_23 = IL64(1);
                          NI64 sj_23 = IL64(0);
                          NI64 last_23 = ((NI64)(k_23 + (*w_0).n_0));
                          if  (k_23 < last_23) {
                            while  (NIM_TRUE) {
                              {
                                os_1[k_23] = ((NI16)(xs_1[i_23] ^ ys_1[j_23]));
                                i_23 = ((NI64)(i_23 + si_23));
                                j_23 = ((NI64)(j_23 + sj_23));
                                k_23 = ((NI64)(k_23 + IL64(1)));}
                              if (!(k_23 < last_23)) break;}}
                          ;
                          XC2QXB4Qlx_187: ;}
                        X60Qx_25 = nextRun_0_bufycwoyy1(w_0);
                        if (!(X60Qx_25)) break;}}
                    ;
                    XC2QXB4Qlx_185: ;}}
                goto XC2QXB4Qce_181;
                XC2QXB4Qcl_182: ;
                {
                  if  ((!((*w_0).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_191;}
                  ;
                  XC2QXB4Qcz_192: ;
                  if  ((!((*w_0).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_191;}
                  ;
                  XC2QXB4Qct_189: ;
                  {
                    {
                      NI64 k_24 = IL64(0);
                      NB8 X60Qx_26 = nextRun_0_bufycwoyy1(w_0);
                      if  (X60Qx_26) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_24 = (*w_0).i_0;
                            NI64 j_24 = (*w_0).j_0;
                            NI64 si_24 = IL64(0);
                            NI64 sj_24 = IL64(1);
                            NI64 last_24 = ((NI64)(k_24 + (*w_0).n_0));
                            if  (k_24 < last_24) {
                              while  (NIM_TRUE) {
                                {
                                  os_1[k_24] = ((NI16)(xs_1[i_24] ^ ys_1[j_24]));
                                  i_24 = ((NI64)(i_24 + si_24));
                                  j_24 = ((NI64)(j_24 + sj_24));
                                  k_24 = ((NI64)(k_24 + IL64(1)));}
                                if (!(k_24 < last_24)) break;}}
                            ;
                            XC2QXB4Qlx_196: ;}
                          X60Qx_26 = nextRun_0_bufycwoyy1(w_0);
                          if (!(X60Qx_26)) break;}}
                      ;
                      XC2QXB4Qlx_194: ;}}
                  goto XC2QXB4Qce_190;
                  XC2QXB4Qcl_191: ;
                  {
                    {
                      NI64 k_25 = IL64(0);
                      NB8 X60Qx_27 = nextRun_0_bufycwoyy1(w_0);
                      if  (X60Qx_27) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_25 = (*w_0).i_0;
                            NI64 j_25 = (*w_0).j_0;
                            NI64 si_25 = (*w_0).si_0;
                            NI64 sj_25 = (*w_0).sj_0;
                            NI64 last_25 = ((NI64)(k_25 + (*w_0).n_0));
                            if  (k_25 < last_25) {
                              while  (NIM_TRUE) {
                                {
                                  os_1[k_25] = ((NI16)(xs_1[i_25] ^ ys_1[j_25]));
                                  i_25 = ((NI64)(i_25 + si_25));
                                  j_25 = ((NI64)(j_25 + sj_25));
                                  k_25 = ((NI64)(k_25 + IL64(1)));}
                                if (!(k_25 < last_25)) break;}}
                            ;
                            XC2QXB4Qlx_201: ;}
                          X60Qx_27 = nextRun_0_bufycwoyy1(w_0);
                          if (!(X60Qx_27)) break;}}
                      ;
                      XC2QXB4Qlx_199: ;}}
                  XC2QXB4Qce_190: ;}
                XC2QXB4Qce_181: ;}
              XC2QXB4Qce_172: ;}}
          break;
          case IL64(23):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_8 = checkWalk_0_bufycwoyy1((&(*w_0)), xlen_1, ylen_1, olen_1);
              if  (X60QcanRaise_8) {
                return X60QcanRaise_8;}
              ;
              {
                NI64 k_26 = IL64(0);
                NB8 X60Qx_28 = nextRun_0_bufycwoyy1(w_0);
                if  (X60Qx_28) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_26 = (*w_0).i_0;
                      NI64 j_26 = (*w_0).j_0;
                      NI64 si_26 = (*w_0).si_0;
                      NI64 sj_26 = (*w_0).sj_0;
                      NI64 last_26 = ((NI64)(k_26 + (*w_0).n_0));
                      if  (k_26 < last_26) {
                        while  (NIM_TRUE) {
                          {
                            NI64 X60Qx_29 = binarySigned_0_kerwu16of(IL64(23), ((NI64)xs_1[i_26]), ((NI64)ys_1[j_26]), ((NI64)IL64(16)));
                            os_1[k_26] = ((NI16)X60Qx_29);
                            i_26 = ((NI64)(i_26 + si_26));
                            j_26 = ((NI64)(j_26 + sj_26));
                            k_26 = ((NI64)(k_26 + IL64(1)));}
                          if (!(k_26 < last_26)) break;}}
                      ;
                      XC2QXB4Qlx_206: ;}
                    X60Qx_28 = nextRun_0_bufycwoyy1(w_0);
                    if (!(X60Qx_28)) break;}}
                ;
                XC2QXB4Qlx_204: ;}}}
          break;
          default:
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_9 = checkWalk_0_bufycwoyy1((&(*w_0)), xlen_1, ylen_1, olen_1);
              if  (X60QcanRaise_9) {
                return X60QcanRaise_9;}
              ;
              {
                NI64 k_27 = IL64(0);
                NB8 X60Qx_30 = nextRun_0_bufycwoyy1(w_0);
                if  (X60Qx_30) {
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
                            NI64 X60Qx_31 = binarySigned_0_kerwu16of(IL64(24), ((NI64)xs_1[i_27]), ((NI64)ys_1[j_27]), ((NI64)IL64(16)));
                            os_1[k_27] = ((NI16)X60Qx_31);
                            i_27 = ((NI64)(i_27 + si_27));
                            j_27 = ((NI64)(j_27 + sj_27));
                            k_27 = ((NI64)(k_27 + IL64(1)));}
                          if (!(k_27 < last_27)) break;}}
                      ;
                      XC2QXB4Qlx_211: ;}
                    X60Qx_30 = nextRun_0_bufycwoyy1(w_0);
                    if (!(X60Qx_30)) break;}}
                ;
                XC2QXB4Qlx_209: ;}}}
          break;}}}
    break;
    case IL64(3):
    {
      {
        NI32* xs_2;
        {
          {
            xs_2 = (*(&(*x_0).d_00.i32_0)).first_0;
            returnLabelX60Qh_39: ;}}
        NI32* ys_2;
        {
          {
            ys_2 = (*(&(*y_0).d_00.i32_0)).first_0;
            returnLabelX60Qh_42: ;}}
        NI32* os_2;
        {
          {
            os_2 = (*(&(*o_0).d_00.i32_0)).first_0;
            returnLabelX60Qh_45: ;}}
        NI64 xlen_2;
        {
          {
            xlen_2 = (*(&(*x_0).d_00.i32_0)).count_0;
            returnLabelX60Qh_48: ;}}
        NI64 ylen_2;
        {
          {
            ylen_2 = (*(&(*y_0).d_00.i32_0)).count_0;
            returnLabelX60Qh_51: ;}}
        NI64 olen_2;
        {
          {
            olen_2 = (*(&(*o_0).d_00.i32_0)).count_0;
            returnLabelX60Qh_54: ;}}
        switch (op_0){
          case IL64(20):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_10 = checkWalk_0_bufycwoyy1((&(*w_0)), xlen_2, ylen_2, olen_2);
              if  (X60QcanRaise_10) {
                return X60QcanRaise_10;}
              ;
              if  ((!((*w_0).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_215;}
              ;
              XC2QXB4Qcz_216: ;
              if  ((!((*w_0).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_215;}
              ;
              XC2QXB4Qct_213: ;
              {
                {
                  NI64 k_28 = IL64(0);
                  NB8 X60Qx_32 = nextRun_0_bufycwoyy1(w_0);
                  if  (X60Qx_32) {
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
                              os_2[k_28] = ((NI32)(xs_2[i_28] & ys_2[j_28]));
                              i_28 = ((NI64)(i_28 + si_28));
                              j_28 = ((NI64)(j_28 + sj_28));
                              k_28 = ((NI64)(k_28 + IL64(1)));}
                            if (!(k_28 < last_28)) break;}}
                        ;
                        XC2QXB4Qlx_220: ;}
                      X60Qx_32 = nextRun_0_bufycwoyy1(w_0);
                      if (!(X60Qx_32)) break;}}
                  ;
                  XC2QXB4Qlx_218: ;}}
              goto XC2QXB4Qce_214;
              XC2QXB4Qcl_215: ;
              {
                if  ((!((*w_0).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_224;}
                ;
                XC2QXB4Qcz_225: ;
                if  ((!((*w_0).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_224;}
                ;
                XC2QXB4Qct_222: ;
                {
                  {
                    NI64 k_29 = IL64(0);
                    NB8 X60Qx_33 = nextRun_0_bufycwoyy1(w_0);
                    if  (X60Qx_33) {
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
                                os_2[k_29] = ((NI32)(xs_2[i_29] & ys_2[j_29]));
                                i_29 = ((NI64)(i_29 + si_29));
                                j_29 = ((NI64)(j_29 + sj_29));
                                k_29 = ((NI64)(k_29 + IL64(1)));}
                              if (!(k_29 < last_29)) break;}}
                          ;
                          XC2QXB4Qlx_229: ;}
                        X60Qx_33 = nextRun_0_bufycwoyy1(w_0);
                        if (!(X60Qx_33)) break;}}
                    ;
                    XC2QXB4Qlx_227: ;}}
                goto XC2QXB4Qce_223;
                XC2QXB4Qcl_224: ;
                {
                  if  ((!((*w_0).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_233;}
                  ;
                  XC2QXB4Qcz_234: ;
                  if  ((!((*w_0).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_233;}
                  ;
                  XC2QXB4Qct_231: ;
                  {
                    {
                      NI64 k_30 = IL64(0);
                      NB8 X60Qx_34 = nextRun_0_bufycwoyy1(w_0);
                      if  (X60Qx_34) {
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
                                  os_2[k_30] = ((NI32)(xs_2[i_30] & ys_2[j_30]));
                                  i_30 = ((NI64)(i_30 + si_30));
                                  j_30 = ((NI64)(j_30 + sj_30));
                                  k_30 = ((NI64)(k_30 + IL64(1)));}
                                if (!(k_30 < last_30)) break;}}
                            ;
                            XC2QXB4Qlx_238: ;}
                          X60Qx_34 = nextRun_0_bufycwoyy1(w_0);
                          if (!(X60Qx_34)) break;}}
                      ;
                      XC2QXB4Qlx_236: ;}}
                  goto XC2QXB4Qce_232;
                  XC2QXB4Qcl_233: ;
                  {
                    {
                      NI64 k_31 = IL64(0);
                      NB8 X60Qx_35 = nextRun_0_bufycwoyy1(w_0);
                      if  (X60Qx_35) {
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
                                  os_2[k_31] = ((NI32)(xs_2[i_31] & ys_2[j_31]));
                                  i_31 = ((NI64)(i_31 + si_31));
                                  j_31 = ((NI64)(j_31 + sj_31));
                                  k_31 = ((NI64)(k_31 + IL64(1)));}
                                if (!(k_31 < last_31)) break;}}
                            ;
                            XC2QXB4Qlx_243: ;}
                          X60Qx_35 = nextRun_0_bufycwoyy1(w_0);
                          if (!(X60Qx_35)) break;}}
                      ;
                      XC2QXB4Qlx_241: ;}}
                  XC2QXB4Qce_232: ;}
                XC2QXB4Qce_223: ;}
              XC2QXB4Qce_214: ;}}
          break;
          case IL64(21):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_11 = checkWalk_0_bufycwoyy1((&(*w_0)), xlen_2, ylen_2, olen_2);
              if  (X60QcanRaise_11) {
                return X60QcanRaise_11;}
              ;
              if  ((!((*w_0).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_247;}
              ;
              XC2QXB4Qcz_248: ;
              if  ((!((*w_0).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_247;}
              ;
              XC2QXB4Qct_245: ;
              {
                {
                  NI64 k_32 = IL64(0);
                  NB8 X60Qx_36 = nextRun_0_bufycwoyy1(w_0);
                  if  (X60Qx_36) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_32 = (*w_0).i_0;
                        NI64 j_32 = (*w_0).j_0;
                        NI64 si_32 = IL64(1);
                        NI64 sj_32 = IL64(1);
                        NI64 last_32 = ((NI64)(k_32 + (*w_0).n_0));
                        if  (k_32 < last_32) {
                          while  (NIM_TRUE) {
                            {
                              os_2[k_32] = ((NI32)(xs_2[i_32] | ys_2[j_32]));
                              i_32 = ((NI64)(i_32 + si_32));
                              j_32 = ((NI64)(j_32 + sj_32));
                              k_32 = ((NI64)(k_32 + IL64(1)));}
                            if (!(k_32 < last_32)) break;}}
                        ;
                        XC2QXB4Qlx_252: ;}
                      X60Qx_36 = nextRun_0_bufycwoyy1(w_0);
                      if (!(X60Qx_36)) break;}}
                  ;
                  XC2QXB4Qlx_250: ;}}
              goto XC2QXB4Qce_246;
              XC2QXB4Qcl_247: ;
              {
                if  ((!((*w_0).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_256;}
                ;
                XC2QXB4Qcz_257: ;
                if  ((!((*w_0).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_256;}
                ;
                XC2QXB4Qct_254: ;
                {
                  {
                    NI64 k_33 = IL64(0);
                    NB8 X60Qx_37 = nextRun_0_bufycwoyy1(w_0);
                    if  (X60Qx_37) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_33 = (*w_0).i_0;
                          NI64 j_33 = (*w_0).j_0;
                          NI64 si_33 = IL64(1);
                          NI64 sj_33 = IL64(0);
                          NI64 last_33 = ((NI64)(k_33 + (*w_0).n_0));
                          if  (k_33 < last_33) {
                            while  (NIM_TRUE) {
                              {
                                os_2[k_33] = ((NI32)(xs_2[i_33] | ys_2[j_33]));
                                i_33 = ((NI64)(i_33 + si_33));
                                j_33 = ((NI64)(j_33 + sj_33));
                                k_33 = ((NI64)(k_33 + IL64(1)));}
                              if (!(k_33 < last_33)) break;}}
                          ;
                          XC2QXB4Qlx_261: ;}
                        X60Qx_37 = nextRun_0_bufycwoyy1(w_0);
                        if (!(X60Qx_37)) break;}}
                    ;
                    XC2QXB4Qlx_259: ;}}
                goto XC2QXB4Qce_255;
                XC2QXB4Qcl_256: ;
                {
                  if  ((!((*w_0).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_265;}
                  ;
                  XC2QXB4Qcz_266: ;
                  if  ((!((*w_0).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_265;}
                  ;
                  XC2QXB4Qct_263: ;
                  {
                    {
                      NI64 k_34 = IL64(0);
                      NB8 X60Qx_38 = nextRun_0_bufycwoyy1(w_0);
                      if  (X60Qx_38) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_34 = (*w_0).i_0;
                            NI64 j_34 = (*w_0).j_0;
                            NI64 si_34 = IL64(0);
                            NI64 sj_34 = IL64(1);
                            NI64 last_34 = ((NI64)(k_34 + (*w_0).n_0));
                            if  (k_34 < last_34) {
                              while  (NIM_TRUE) {
                                {
                                  os_2[k_34] = ((NI32)(xs_2[i_34] | ys_2[j_34]));
                                  i_34 = ((NI64)(i_34 + si_34));
                                  j_34 = ((NI64)(j_34 + sj_34));
                                  k_34 = ((NI64)(k_34 + IL64(1)));}
                                if (!(k_34 < last_34)) break;}}
                            ;
                            XC2QXB4Qlx_270: ;}
                          X60Qx_38 = nextRun_0_bufycwoyy1(w_0);
                          if (!(X60Qx_38)) break;}}
                      ;
                      XC2QXB4Qlx_268: ;}}
                  goto XC2QXB4Qce_264;
                  XC2QXB4Qcl_265: ;
                  {
                    {
                      NI64 k_35 = IL64(0);
                      NB8 X60Qx_39 = nextRun_0_bufycwoyy1(w_0);
                      if  (X60Qx_39) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_35 = (*w_0).i_0;
                            NI64 j_35 = (*w_0).j_0;
                            NI64 si_35 = (*w_0).si_0;
                            NI64 sj_35 = (*w_0).sj_0;
                            NI64 last_35 = ((NI64)(k_35 + (*w_0).n_0));
                            if  (k_35 < last_35) {
                              while  (NIM_TRUE) {
                                {
                                  os_2[k_35] = ((NI32)(xs_2[i_35] | ys_2[j_35]));
                                  i_35 = ((NI64)(i_35 + si_35));
                                  j_35 = ((NI64)(j_35 + sj_35));
                                  k_35 = ((NI64)(k_35 + IL64(1)));}
                                if (!(k_35 < last_35)) break;}}
                            ;
                            XC2QXB4Qlx_275: ;}
                          X60Qx_39 = nextRun_0_bufycwoyy1(w_0);
                          if (!(X60Qx_39)) break;}}
                      ;
                      XC2QXB4Qlx_273: ;}}
                  XC2QXB4Qce_264: ;}
                XC2QXB4Qce_255: ;}
              XC2QXB4Qce_246: ;}}
          break;
          case IL64(22):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_12 = checkWalk_0_bufycwoyy1((&(*w_0)), xlen_2, ylen_2, olen_2);
              if  (X60QcanRaise_12) {
                return X60QcanRaise_12;}
              ;
              if  ((!((*w_0).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_279;}
              ;
              XC2QXB4Qcz_280: ;
              if  ((!((*w_0).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_279;}
              ;
              XC2QXB4Qct_277: ;
              {
                {
                  NI64 k_36 = IL64(0);
                  NB8 X60Qx_40 = nextRun_0_bufycwoyy1(w_0);
                  if  (X60Qx_40) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_36 = (*w_0).i_0;
                        NI64 j_36 = (*w_0).j_0;
                        NI64 si_36 = IL64(1);
                        NI64 sj_36 = IL64(1);
                        NI64 last_36 = ((NI64)(k_36 + (*w_0).n_0));
                        if  (k_36 < last_36) {
                          while  (NIM_TRUE) {
                            {
                              os_2[k_36] = ((NI32)(xs_2[i_36] ^ ys_2[j_36]));
                              i_36 = ((NI64)(i_36 + si_36));
                              j_36 = ((NI64)(j_36 + sj_36));
                              k_36 = ((NI64)(k_36 + IL64(1)));}
                            if (!(k_36 < last_36)) break;}}
                        ;
                        XC2QXB4Qlx_284: ;}
                      X60Qx_40 = nextRun_0_bufycwoyy1(w_0);
                      if (!(X60Qx_40)) break;}}
                  ;
                  XC2QXB4Qlx_282: ;}}
              goto XC2QXB4Qce_278;
              XC2QXB4Qcl_279: ;
              {
                if  ((!((*w_0).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_288;}
                ;
                XC2QXB4Qcz_289: ;
                if  ((!((*w_0).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_288;}
                ;
                XC2QXB4Qct_286: ;
                {
                  {
                    NI64 k_37 = IL64(0);
                    NB8 X60Qx_41 = nextRun_0_bufycwoyy1(w_0);
                    if  (X60Qx_41) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_37 = (*w_0).i_0;
                          NI64 j_37 = (*w_0).j_0;
                          NI64 si_37 = IL64(1);
                          NI64 sj_37 = IL64(0);
                          NI64 last_37 = ((NI64)(k_37 + (*w_0).n_0));
                          if  (k_37 < last_37) {
                            while  (NIM_TRUE) {
                              {
                                os_2[k_37] = ((NI32)(xs_2[i_37] ^ ys_2[j_37]));
                                i_37 = ((NI64)(i_37 + si_37));
                                j_37 = ((NI64)(j_37 + sj_37));
                                k_37 = ((NI64)(k_37 + IL64(1)));}
                              if (!(k_37 < last_37)) break;}}
                          ;
                          XC2QXB4Qlx_293: ;}
                        X60Qx_41 = nextRun_0_bufycwoyy1(w_0);
                        if (!(X60Qx_41)) break;}}
                    ;
                    XC2QXB4Qlx_291: ;}}
                goto XC2QXB4Qce_287;
                XC2QXB4Qcl_288: ;
                {
                  if  ((!((*w_0).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_297;}
                  ;
                  XC2QXB4Qcz_298: ;
                  if  ((!((*w_0).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_297;}
                  ;
                  XC2QXB4Qct_295: ;
                  {
                    {
                      NI64 k_38 = IL64(0);
                      NB8 X60Qx_42 = nextRun_0_bufycwoyy1(w_0);
                      if  (X60Qx_42) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_38 = (*w_0).i_0;
                            NI64 j_38 = (*w_0).j_0;
                            NI64 si_38 = IL64(0);
                            NI64 sj_38 = IL64(1);
                            NI64 last_38 = ((NI64)(k_38 + (*w_0).n_0));
                            if  (k_38 < last_38) {
                              while  (NIM_TRUE) {
                                {
                                  os_2[k_38] = ((NI32)(xs_2[i_38] ^ ys_2[j_38]));
                                  i_38 = ((NI64)(i_38 + si_38));
                                  j_38 = ((NI64)(j_38 + sj_38));
                                  k_38 = ((NI64)(k_38 + IL64(1)));}
                                if (!(k_38 < last_38)) break;}}
                            ;
                            XC2QXB4Qlx_302: ;}
                          X60Qx_42 = nextRun_0_bufycwoyy1(w_0);
                          if (!(X60Qx_42)) break;}}
                      ;
                      XC2QXB4Qlx_300: ;}}
                  goto XC2QXB4Qce_296;
                  XC2QXB4Qcl_297: ;
                  {
                    {
                      NI64 k_39 = IL64(0);
                      NB8 X60Qx_43 = nextRun_0_bufycwoyy1(w_0);
                      if  (X60Qx_43) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_39 = (*w_0).i_0;
                            NI64 j_39 = (*w_0).j_0;
                            NI64 si_39 = (*w_0).si_0;
                            NI64 sj_39 = (*w_0).sj_0;
                            NI64 last_39 = ((NI64)(k_39 + (*w_0).n_0));
                            if  (k_39 < last_39) {
                              while  (NIM_TRUE) {
                                {
                                  os_2[k_39] = ((NI32)(xs_2[i_39] ^ ys_2[j_39]));
                                  i_39 = ((NI64)(i_39 + si_39));
                                  j_39 = ((NI64)(j_39 + sj_39));
                                  k_39 = ((NI64)(k_39 + IL64(1)));}
                                if (!(k_39 < last_39)) break;}}
                            ;
                            XC2QXB4Qlx_307: ;}
                          X60Qx_43 = nextRun_0_bufycwoyy1(w_0);
                          if (!(X60Qx_43)) break;}}
                      ;
                      XC2QXB4Qlx_305: ;}}
                  XC2QXB4Qce_296: ;}
                XC2QXB4Qce_287: ;}
              XC2QXB4Qce_278: ;}}
          break;
          case IL64(23):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_13 = checkWalk_0_bufycwoyy1((&(*w_0)), xlen_2, ylen_2, olen_2);
              if  (X60QcanRaise_13) {
                return X60QcanRaise_13;}
              ;
              {
                NI64 k_40 = IL64(0);
                NB8 X60Qx_44 = nextRun_0_bufycwoyy1(w_0);
                if  (X60Qx_44) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_40 = (*w_0).i_0;
                      NI64 j_40 = (*w_0).j_0;
                      NI64 si_40 = (*w_0).si_0;
                      NI64 sj_40 = (*w_0).sj_0;
                      NI64 last_40 = ((NI64)(k_40 + (*w_0).n_0));
                      if  (k_40 < last_40) {
                        while  (NIM_TRUE) {
                          {
                            NI64 X60Qx_45 = binarySigned_0_kerwu16of(IL64(23), ((NI64)xs_2[i_40]), ((NI64)ys_2[j_40]), ((NI64)IL64(32)));
                            os_2[k_40] = ((NI32)X60Qx_45);
                            i_40 = ((NI64)(i_40 + si_40));
                            j_40 = ((NI64)(j_40 + sj_40));
                            k_40 = ((NI64)(k_40 + IL64(1)));}
                          if (!(k_40 < last_40)) break;}}
                      ;
                      XC2QXB4Qlx_312: ;}
                    X60Qx_44 = nextRun_0_bufycwoyy1(w_0);
                    if (!(X60Qx_44)) break;}}
                ;
                XC2QXB4Qlx_310: ;}}}
          break;
          default:
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_14 = checkWalk_0_bufycwoyy1((&(*w_0)), xlen_2, ylen_2, olen_2);
              if  (X60QcanRaise_14) {
                return X60QcanRaise_14;}
              ;
              {
                NI64 k_41 = IL64(0);
                NB8 X60Qx_46 = nextRun_0_bufycwoyy1(w_0);
                if  (X60Qx_46) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_41 = (*w_0).i_0;
                      NI64 j_41 = (*w_0).j_0;
                      NI64 si_41 = (*w_0).si_0;
                      NI64 sj_41 = (*w_0).sj_0;
                      NI64 last_41 = ((NI64)(k_41 + (*w_0).n_0));
                      if  (k_41 < last_41) {
                        while  (NIM_TRUE) {
                          {
                            NI64 X60Qx_47 = binarySigned_0_kerwu16of(IL64(24), ((NI64)xs_2[i_41]), ((NI64)ys_2[j_41]), ((NI64)IL64(32)));
                            os_2[k_41] = ((NI32)X60Qx_47);
                            i_41 = ((NI64)(i_41 + si_41));
                            j_41 = ((NI64)(j_41 + sj_41));
                            k_41 = ((NI64)(k_41 + IL64(1)));}
                          if (!(k_41 < last_41)) break;}}
                      ;
                      XC2QXB4Qlx_317: ;}
                    X60Qx_46 = nextRun_0_bufycwoyy1(w_0);
                    if (!(X60Qx_46)) break;}}
                ;
                XC2QXB4Qlx_315: ;}}}
          break;}}}
    break;
    case IL64(4):
    {
      {
        NI64* xs_3;
        {
          {
            xs_3 = (*(&(*x_0).d_00.i64_0)).first_0;
            returnLabelX60Qh_57: ;}}
        NI64* ys_3;
        {
          {
            ys_3 = (*(&(*y_0).d_00.i64_0)).first_0;
            returnLabelX60Qh_60: ;}}
        NI64* os_3;
        {
          {
            os_3 = (*(&(*o_0).d_00.i64_0)).first_0;
            returnLabelX60Qh_63: ;}}
        NI64 xlen_3;
        {
          {
            xlen_3 = (*(&(*x_0).d_00.i64_0)).count_0;
            returnLabelX60Qh_66: ;}}
        NI64 ylen_3;
        {
          {
            ylen_3 = (*(&(*y_0).d_00.i64_0)).count_0;
            returnLabelX60Qh_69: ;}}
        NI64 olen_3;
        {
          {
            olen_3 = (*(&(*o_0).d_00.i64_0)).count_0;
            returnLabelX60Qh_72: ;}}
        switch (op_0){
          case IL64(20):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_15 = checkWalk_0_bufycwoyy1((&(*w_0)), xlen_3, ylen_3, olen_3);
              if  (X60QcanRaise_15) {
                return X60QcanRaise_15;}
              ;
              if  ((!((*w_0).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_321;}
              ;
              XC2QXB4Qcz_322: ;
              if  ((!((*w_0).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_321;}
              ;
              XC2QXB4Qct_319: ;
              {
                {
                  NI64 k_42 = IL64(0);
                  NB8 X60Qx_48 = nextRun_0_bufycwoyy1(w_0);
                  if  (X60Qx_48) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_42 = (*w_0).i_0;
                        NI64 j_42 = (*w_0).j_0;
                        NI64 si_42 = IL64(1);
                        NI64 sj_42 = IL64(1);
                        NI64 last_42 = ((NI64)(k_42 + (*w_0).n_0));
                        if  (k_42 < last_42) {
                          while  (NIM_TRUE) {
                            {
                              os_3[k_42] = ((NI64)(xs_3[i_42] & ys_3[j_42]));
                              i_42 = ((NI64)(i_42 + si_42));
                              j_42 = ((NI64)(j_42 + sj_42));
                              k_42 = ((NI64)(k_42 + IL64(1)));}
                            if (!(k_42 < last_42)) break;}}
                        ;
                        XC2QXB4Qlx_326: ;}
                      X60Qx_48 = nextRun_0_bufycwoyy1(w_0);
                      if (!(X60Qx_48)) break;}}
                  ;
                  XC2QXB4Qlx_324: ;}}
              goto XC2QXB4Qce_320;
              XC2QXB4Qcl_321: ;
              {
                if  ((!((*w_0).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_330;}
                ;
                XC2QXB4Qcz_331: ;
                if  ((!((*w_0).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_330;}
                ;
                XC2QXB4Qct_328: ;
                {
                  {
                    NI64 k_43 = IL64(0);
                    NB8 X60Qx_49 = nextRun_0_bufycwoyy1(w_0);
                    if  (X60Qx_49) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_43 = (*w_0).i_0;
                          NI64 j_43 = (*w_0).j_0;
                          NI64 si_43 = IL64(1);
                          NI64 sj_43 = IL64(0);
                          NI64 last_43 = ((NI64)(k_43 + (*w_0).n_0));
                          if  (k_43 < last_43) {
                            while  (NIM_TRUE) {
                              {
                                os_3[k_43] = ((NI64)(xs_3[i_43] & ys_3[j_43]));
                                i_43 = ((NI64)(i_43 + si_43));
                                j_43 = ((NI64)(j_43 + sj_43));
                                k_43 = ((NI64)(k_43 + IL64(1)));}
                              if (!(k_43 < last_43)) break;}}
                          ;
                          XC2QXB4Qlx_335: ;}
                        X60Qx_49 = nextRun_0_bufycwoyy1(w_0);
                        if (!(X60Qx_49)) break;}}
                    ;
                    XC2QXB4Qlx_333: ;}}
                goto XC2QXB4Qce_329;
                XC2QXB4Qcl_330: ;
                {
                  if  ((!((*w_0).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_339;}
                  ;
                  XC2QXB4Qcz_340: ;
                  if  ((!((*w_0).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_339;}
                  ;
                  XC2QXB4Qct_337: ;
                  {
                    {
                      NI64 k_44 = IL64(0);
                      NB8 X60Qx_50 = nextRun_0_bufycwoyy1(w_0);
                      if  (X60Qx_50) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_44 = (*w_0).i_0;
                            NI64 j_44 = (*w_0).j_0;
                            NI64 si_44 = IL64(0);
                            NI64 sj_44 = IL64(1);
                            NI64 last_44 = ((NI64)(k_44 + (*w_0).n_0));
                            if  (k_44 < last_44) {
                              while  (NIM_TRUE) {
                                {
                                  os_3[k_44] = ((NI64)(xs_3[i_44] & ys_3[j_44]));
                                  i_44 = ((NI64)(i_44 + si_44));
                                  j_44 = ((NI64)(j_44 + sj_44));
                                  k_44 = ((NI64)(k_44 + IL64(1)));}
                                if (!(k_44 < last_44)) break;}}
                            ;
                            XC2QXB4Qlx_344: ;}
                          X60Qx_50 = nextRun_0_bufycwoyy1(w_0);
                          if (!(X60Qx_50)) break;}}
                      ;
                      XC2QXB4Qlx_342: ;}}
                  goto XC2QXB4Qce_338;
                  XC2QXB4Qcl_339: ;
                  {
                    {
                      NI64 k_45 = IL64(0);
                      NB8 X60Qx_51 = nextRun_0_bufycwoyy1(w_0);
                      if  (X60Qx_51) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_45 = (*w_0).i_0;
                            NI64 j_45 = (*w_0).j_0;
                            NI64 si_45 = (*w_0).si_0;
                            NI64 sj_45 = (*w_0).sj_0;
                            NI64 last_45 = ((NI64)(k_45 + (*w_0).n_0));
                            if  (k_45 < last_45) {
                              while  (NIM_TRUE) {
                                {
                                  os_3[k_45] = ((NI64)(xs_3[i_45] & ys_3[j_45]));
                                  i_45 = ((NI64)(i_45 + si_45));
                                  j_45 = ((NI64)(j_45 + sj_45));
                                  k_45 = ((NI64)(k_45 + IL64(1)));}
                                if (!(k_45 < last_45)) break;}}
                            ;
                            XC2QXB4Qlx_349: ;}
                          X60Qx_51 = nextRun_0_bufycwoyy1(w_0);
                          if (!(X60Qx_51)) break;}}
                      ;
                      XC2QXB4Qlx_347: ;}}
                  XC2QXB4Qce_338: ;}
                XC2QXB4Qce_329: ;}
              XC2QXB4Qce_320: ;}}
          break;
          case IL64(21):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_16 = checkWalk_0_bufycwoyy1((&(*w_0)), xlen_3, ylen_3, olen_3);
              if  (X60QcanRaise_16) {
                return X60QcanRaise_16;}
              ;
              if  ((!((*w_0).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_353;}
              ;
              XC2QXB4Qcz_354: ;
              if  ((!((*w_0).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_353;}
              ;
              XC2QXB4Qct_351: ;
              {
                {
                  NI64 k_46 = IL64(0);
                  NB8 X60Qx_52 = nextRun_0_bufycwoyy1(w_0);
                  if  (X60Qx_52) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_46 = (*w_0).i_0;
                        NI64 j_46 = (*w_0).j_0;
                        NI64 si_46 = IL64(1);
                        NI64 sj_46 = IL64(1);
                        NI64 last_46 = ((NI64)(k_46 + (*w_0).n_0));
                        if  (k_46 < last_46) {
                          while  (NIM_TRUE) {
                            {
                              os_3[k_46] = ((NI64)(xs_3[i_46] | ys_3[j_46]));
                              i_46 = ((NI64)(i_46 + si_46));
                              j_46 = ((NI64)(j_46 + sj_46));
                              k_46 = ((NI64)(k_46 + IL64(1)));}
                            if (!(k_46 < last_46)) break;}}
                        ;
                        XC2QXB4Qlx_358: ;}
                      X60Qx_52 = nextRun_0_bufycwoyy1(w_0);
                      if (!(X60Qx_52)) break;}}
                  ;
                  XC2QXB4Qlx_356: ;}}
              goto XC2QXB4Qce_352;
              XC2QXB4Qcl_353: ;
              {
                if  ((!((*w_0).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_362;}
                ;
                XC2QXB4Qcz_363: ;
                if  ((!((*w_0).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_362;}
                ;
                XC2QXB4Qct_360: ;
                {
                  {
                    NI64 k_47 = IL64(0);
                    NB8 X60Qx_53 = nextRun_0_bufycwoyy1(w_0);
                    if  (X60Qx_53) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_47 = (*w_0).i_0;
                          NI64 j_47 = (*w_0).j_0;
                          NI64 si_47 = IL64(1);
                          NI64 sj_47 = IL64(0);
                          NI64 last_47 = ((NI64)(k_47 + (*w_0).n_0));
                          if  (k_47 < last_47) {
                            while  (NIM_TRUE) {
                              {
                                os_3[k_47] = ((NI64)(xs_3[i_47] | ys_3[j_47]));
                                i_47 = ((NI64)(i_47 + si_47));
                                j_47 = ((NI64)(j_47 + sj_47));
                                k_47 = ((NI64)(k_47 + IL64(1)));}
                              if (!(k_47 < last_47)) break;}}
                          ;
                          XC2QXB4Qlx_367: ;}
                        X60Qx_53 = nextRun_0_bufycwoyy1(w_0);
                        if (!(X60Qx_53)) break;}}
                    ;
                    XC2QXB4Qlx_365: ;}}
                goto XC2QXB4Qce_361;
                XC2QXB4Qcl_362: ;
                {
                  if  ((!((*w_0).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_371;}
                  ;
                  XC2QXB4Qcz_372: ;
                  if  ((!((*w_0).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_371;}
                  ;
                  XC2QXB4Qct_369: ;
                  {
                    {
                      NI64 k_48 = IL64(0);
                      NB8 X60Qx_54 = nextRun_0_bufycwoyy1(w_0);
                      if  (X60Qx_54) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_48 = (*w_0).i_0;
                            NI64 j_48 = (*w_0).j_0;
                            NI64 si_48 = IL64(0);
                            NI64 sj_48 = IL64(1);
                            NI64 last_48 = ((NI64)(k_48 + (*w_0).n_0));
                            if  (k_48 < last_48) {
                              while  (NIM_TRUE) {
                                {
                                  os_3[k_48] = ((NI64)(xs_3[i_48] | ys_3[j_48]));
                                  i_48 = ((NI64)(i_48 + si_48));
                                  j_48 = ((NI64)(j_48 + sj_48));
                                  k_48 = ((NI64)(k_48 + IL64(1)));}
                                if (!(k_48 < last_48)) break;}}
                            ;
                            XC2QXB4Qlx_376: ;}
                          X60Qx_54 = nextRun_0_bufycwoyy1(w_0);
                          if (!(X60Qx_54)) break;}}
                      ;
                      XC2QXB4Qlx_374: ;}}
                  goto XC2QXB4Qce_370;
                  XC2QXB4Qcl_371: ;
                  {
                    {
                      NI64 k_49 = IL64(0);
                      NB8 X60Qx_55 = nextRun_0_bufycwoyy1(w_0);
                      if  (X60Qx_55) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_49 = (*w_0).i_0;
                            NI64 j_49 = (*w_0).j_0;
                            NI64 si_49 = (*w_0).si_0;
                            NI64 sj_49 = (*w_0).sj_0;
                            NI64 last_49 = ((NI64)(k_49 + (*w_0).n_0));
                            if  (k_49 < last_49) {
                              while  (NIM_TRUE) {
                                {
                                  os_3[k_49] = ((NI64)(xs_3[i_49] | ys_3[j_49]));
                                  i_49 = ((NI64)(i_49 + si_49));
                                  j_49 = ((NI64)(j_49 + sj_49));
                                  k_49 = ((NI64)(k_49 + IL64(1)));}
                                if (!(k_49 < last_49)) break;}}
                            ;
                            XC2QXB4Qlx_381: ;}
                          X60Qx_55 = nextRun_0_bufycwoyy1(w_0);
                          if (!(X60Qx_55)) break;}}
                      ;
                      XC2QXB4Qlx_379: ;}}
                  XC2QXB4Qce_370: ;}
                XC2QXB4Qce_361: ;}
              XC2QXB4Qce_352: ;}}
          break;
          case IL64(22):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_17 = checkWalk_0_bufycwoyy1((&(*w_0)), xlen_3, ylen_3, olen_3);
              if  (X60QcanRaise_17) {
                return X60QcanRaise_17;}
              ;
              if  ((!((*w_0).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_385;}
              ;
              XC2QXB4Qcz_386: ;
              if  ((!((*w_0).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_385;}
              ;
              XC2QXB4Qct_383: ;
              {
                {
                  NI64 k_50 = IL64(0);
                  NB8 X60Qx_56 = nextRun_0_bufycwoyy1(w_0);
                  if  (X60Qx_56) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_50 = (*w_0).i_0;
                        NI64 j_50 = (*w_0).j_0;
                        NI64 si_50 = IL64(1);
                        NI64 sj_50 = IL64(1);
                        NI64 last_50 = ((NI64)(k_50 + (*w_0).n_0));
                        if  (k_50 < last_50) {
                          while  (NIM_TRUE) {
                            {
                              os_3[k_50] = ((NI64)(xs_3[i_50] ^ ys_3[j_50]));
                              i_50 = ((NI64)(i_50 + si_50));
                              j_50 = ((NI64)(j_50 + sj_50));
                              k_50 = ((NI64)(k_50 + IL64(1)));}
                            if (!(k_50 < last_50)) break;}}
                        ;
                        XC2QXB4Qlx_390: ;}
                      X60Qx_56 = nextRun_0_bufycwoyy1(w_0);
                      if (!(X60Qx_56)) break;}}
                  ;
                  XC2QXB4Qlx_388: ;}}
              goto XC2QXB4Qce_384;
              XC2QXB4Qcl_385: ;
              {
                if  ((!((*w_0).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_394;}
                ;
                XC2QXB4Qcz_395: ;
                if  ((!((*w_0).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_394;}
                ;
                XC2QXB4Qct_392: ;
                {
                  {
                    NI64 k_51 = IL64(0);
                    NB8 X60Qx_57 = nextRun_0_bufycwoyy1(w_0);
                    if  (X60Qx_57) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_51 = (*w_0).i_0;
                          NI64 j_51 = (*w_0).j_0;
                          NI64 si_51 = IL64(1);
                          NI64 sj_51 = IL64(0);
                          NI64 last_51 = ((NI64)(k_51 + (*w_0).n_0));
                          if  (k_51 < last_51) {
                            while  (NIM_TRUE) {
                              {
                                os_3[k_51] = ((NI64)(xs_3[i_51] ^ ys_3[j_51]));
                                i_51 = ((NI64)(i_51 + si_51));
                                j_51 = ((NI64)(j_51 + sj_51));
                                k_51 = ((NI64)(k_51 + IL64(1)));}
                              if (!(k_51 < last_51)) break;}}
                          ;
                          XC2QXB4Qlx_399: ;}
                        X60Qx_57 = nextRun_0_bufycwoyy1(w_0);
                        if (!(X60Qx_57)) break;}}
                    ;
                    XC2QXB4Qlx_397: ;}}
                goto XC2QXB4Qce_393;
                XC2QXB4Qcl_394: ;
                {
                  if  ((!((*w_0).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_403;}
                  ;
                  XC2QXB4Qcz_404: ;
                  if  ((!((*w_0).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_403;}
                  ;
                  XC2QXB4Qct_401: ;
                  {
                    {
                      NI64 k_52 = IL64(0);
                      NB8 X60Qx_58 = nextRun_0_bufycwoyy1(w_0);
                      if  (X60Qx_58) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_52 = (*w_0).i_0;
                            NI64 j_52 = (*w_0).j_0;
                            NI64 si_52 = IL64(0);
                            NI64 sj_52 = IL64(1);
                            NI64 last_52 = ((NI64)(k_52 + (*w_0).n_0));
                            if  (k_52 < last_52) {
                              while  (NIM_TRUE) {
                                {
                                  os_3[k_52] = ((NI64)(xs_3[i_52] ^ ys_3[j_52]));
                                  i_52 = ((NI64)(i_52 + si_52));
                                  j_52 = ((NI64)(j_52 + sj_52));
                                  k_52 = ((NI64)(k_52 + IL64(1)));}
                                if (!(k_52 < last_52)) break;}}
                            ;
                            XC2QXB4Qlx_408: ;}
                          X60Qx_58 = nextRun_0_bufycwoyy1(w_0);
                          if (!(X60Qx_58)) break;}}
                      ;
                      XC2QXB4Qlx_406: ;}}
                  goto XC2QXB4Qce_402;
                  XC2QXB4Qcl_403: ;
                  {
                    {
                      NI64 k_53 = IL64(0);
                      NB8 X60Qx_59 = nextRun_0_bufycwoyy1(w_0);
                      if  (X60Qx_59) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_53 = (*w_0).i_0;
                            NI64 j_53 = (*w_0).j_0;
                            NI64 si_53 = (*w_0).si_0;
                            NI64 sj_53 = (*w_0).sj_0;
                            NI64 last_53 = ((NI64)(k_53 + (*w_0).n_0));
                            if  (k_53 < last_53) {
                              while  (NIM_TRUE) {
                                {
                                  os_3[k_53] = ((NI64)(xs_3[i_53] ^ ys_3[j_53]));
                                  i_53 = ((NI64)(i_53 + si_53));
                                  j_53 = ((NI64)(j_53 + sj_53));
                                  k_53 = ((NI64)(k_53 + IL64(1)));}
                                if (!(k_53 < last_53)) break;}}
                            ;
                            XC2QXB4Qlx_413: ;}
                          X60Qx_59 = nextRun_0_bufycwoyy1(w_0);
                          if (!(X60Qx_59)) break;}}
                      ;
                      XC2QXB4Qlx_411: ;}}
                  XC2QXB4Qce_402: ;}
                XC2QXB4Qce_393: ;}
              XC2QXB4Qce_384: ;}}
          break;
          case IL64(23):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_18 = checkWalk_0_bufycwoyy1((&(*w_0)), xlen_3, ylen_3, olen_3);
              if  (X60QcanRaise_18) {
                return X60QcanRaise_18;}
              ;
              {
                NI64 k_54 = IL64(0);
                NB8 X60Qx_60 = nextRun_0_bufycwoyy1(w_0);
                if  (X60Qx_60) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_54 = (*w_0).i_0;
                      NI64 j_54 = (*w_0).j_0;
                      NI64 si_54 = (*w_0).si_0;
                      NI64 sj_54 = (*w_0).sj_0;
                      NI64 last_54 = ((NI64)(k_54 + (*w_0).n_0));
                      if  (k_54 < last_54) {
                        while  (NIM_TRUE) {
                          {
                            NI64 X60Qx_61 = binarySigned_0_kerwu16of(IL64(23), xs_3[i_54], ys_3[j_54], ((NI64)IL64(64)));
                            os_3[k_54] = X60Qx_61;
                            i_54 = ((NI64)(i_54 + si_54));
                            j_54 = ((NI64)(j_54 + sj_54));
                            k_54 = ((NI64)(k_54 + IL64(1)));}
                          if (!(k_54 < last_54)) break;}}
                      ;
                      XC2QXB4Qlx_418: ;}
                    X60Qx_60 = nextRun_0_bufycwoyy1(w_0);
                    if (!(X60Qx_60)) break;}}
                ;
                XC2QXB4Qlx_416: ;}}}
          break;
          default:
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_19 = checkWalk_0_bufycwoyy1((&(*w_0)), xlen_3, ylen_3, olen_3);
              if  (X60QcanRaise_19) {
                return X60QcanRaise_19;}
              ;
              {
                NI64 k_55 = IL64(0);
                NB8 X60Qx_62 = nextRun_0_bufycwoyy1(w_0);
                if  (X60Qx_62) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_55 = (*w_0).i_0;
                      NI64 j_55 = (*w_0).j_0;
                      NI64 si_55 = (*w_0).si_0;
                      NI64 sj_55 = (*w_0).sj_0;
                      NI64 last_55 = ((NI64)(k_55 + (*w_0).n_0));
                      if  (k_55 < last_55) {
                        while  (NIM_TRUE) {
                          {
                            NI64 X60Qx_63 = binarySigned_0_kerwu16of(IL64(24), xs_3[i_55], ys_3[j_55], ((NI64)IL64(64)));
                            os_3[k_55] = X60Qx_63;
                            i_55 = ((NI64)(i_55 + si_55));
                            j_55 = ((NI64)(j_55 + sj_55));
                            k_55 = ((NI64)(k_55 + IL64(1)));}
                          if (!(k_55 < last_55)) break;}}
                      ;
                      XC2QXB4Qlx_423: ;}
                    X60Qx_62 = nextRun_0_bufycwoyy1(w_0);
                    if (!(X60Qx_62)) break;}}
                ;
                XC2QXB4Qlx_421: ;}}}
          break;}}}
    break;
    default:
    {
      {
        }}
    break;}
  return IL64(0);}
ErrorCode_0_sysvq0asl unsignedBits_0_comiqjmne(BinaryOp_0_opsouyxpu op_1, Walk_0_bufycwoyy1* w_1, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* x_1, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* y_1, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* o_1){
  switch ((*x_1).d_00.dtype_0){
    case IL64(5):
    {
      {
        NU8* xs_4;
        {
          {
            xs_4 = (*(&(*x_1).d_00.u8_0)).first_0;
            returnLabelX60Qh_75: ;}}
        NU8* ys_4;
        {
          {
            ys_4 = (*(&(*y_1).d_00.u8_0)).first_0;
            returnLabelX60Qh_78: ;}}
        NU8* os_4;
        {
          {
            os_4 = (*(&(*o_1).d_00.u8_0)).first_0;
            returnLabelX60Qh_81: ;}}
        NI64 xlen_4;
        {
          {
            xlen_4 = (*(&(*x_1).d_00.u8_0)).count_0;
            returnLabelX60Qh_84: ;}}
        NI64 ylen_4;
        {
          {
            ylen_4 = (*(&(*y_1).d_00.u8_0)).count_0;
            returnLabelX60Qh_87: ;}}
        NI64 olen_4;
        {
          {
            olen_4 = (*(&(*o_1).d_00.u8_0)).count_0;
            returnLabelX60Qh_90: ;}}
        switch (op_1){
          case IL64(20):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_0 = checkWalk_0_bufycwoyy1((&(*w_1)), xlen_4, ylen_4, olen_4);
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
                  NI64 k_56 = IL64(0);
                  NB8 X60Qx_64 = nextRun_0_bufycwoyy1(w_1);
                  if  (X60Qx_64) {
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
                              os_4[k_56] = ((NU8)(xs_4[i_56] & ys_4[j_56]));
                              i_56 = ((NI64)(i_56 + si_56));
                              j_56 = ((NI64)(j_56 + sj_56));
                              k_56 = ((NI64)(k_56 + IL64(1)));}
                            if (!(k_56 < last_56)) break;}}
                        ;
                        XC2QXB4Qlx_8: ;}
                      X60Qx_64 = nextRun_0_bufycwoyy1(w_1);
                      if (!(X60Qx_64)) break;}}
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
                    NI64 k_57 = IL64(0);
                    NB8 X60Qx_65 = nextRun_0_bufycwoyy1(w_1);
                    if  (X60Qx_65) {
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
                                os_4[k_57] = ((NU8)(xs_4[i_57] & ys_4[j_57]));
                                i_57 = ((NI64)(i_57 + si_57));
                                j_57 = ((NI64)(j_57 + sj_57));
                                k_57 = ((NI64)(k_57 + IL64(1)));}
                              if (!(k_57 < last_57)) break;}}
                          ;
                          XC2QXB4Qlx_17: ;}
                        X60Qx_65 = nextRun_0_bufycwoyy1(w_1);
                        if (!(X60Qx_65)) break;}}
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
                      NI64 k_58 = IL64(0);
                      NB8 X60Qx_66 = nextRun_0_bufycwoyy1(w_1);
                      if  (X60Qx_66) {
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
                                  os_4[k_58] = ((NU8)(xs_4[i_58] & ys_4[j_58]));
                                  i_58 = ((NI64)(i_58 + si_58));
                                  j_58 = ((NI64)(j_58 + sj_58));
                                  k_58 = ((NI64)(k_58 + IL64(1)));}
                                if (!(k_58 < last_58)) break;}}
                            ;
                            XC2QXB4Qlx_26: ;}
                          X60Qx_66 = nextRun_0_bufycwoyy1(w_1);
                          if (!(X60Qx_66)) break;}}
                      ;
                      XC2QXB4Qlx_24: ;}}
                  goto XC2QXB4Qce_20;
                  XC2QXB4Qcl_21: ;
                  {
                    {
                      NI64 k_59 = IL64(0);
                      NB8 X60Qx_67 = nextRun_0_bufycwoyy1(w_1);
                      if  (X60Qx_67) {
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
                                  os_4[k_59] = ((NU8)(xs_4[i_59] & ys_4[j_59]));
                                  i_59 = ((NI64)(i_59 + si_59));
                                  j_59 = ((NI64)(j_59 + sj_59));
                                  k_59 = ((NI64)(k_59 + IL64(1)));}
                                if (!(k_59 < last_59)) break;}}
                            ;
                            XC2QXB4Qlx_31: ;}
                          X60Qx_67 = nextRun_0_bufycwoyy1(w_1);
                          if (!(X60Qx_67)) break;}}
                      ;
                      XC2QXB4Qlx_29: ;}}
                  XC2QXB4Qce_20: ;}
                XC2QXB4Qce_11: ;}
              XC2QXB4Qce_2: ;}}
          break;
          case IL64(21):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_1 = checkWalk_0_bufycwoyy1((&(*w_1)), xlen_4, ylen_4, olen_4);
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
                  NI64 k_60 = IL64(0);
                  NB8 X60Qx_68 = nextRun_0_bufycwoyy1(w_1);
                  if  (X60Qx_68) {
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
                              os_4[k_60] = ((NU8)(xs_4[i_60] | ys_4[j_60]));
                              i_60 = ((NI64)(i_60 + si_60));
                              j_60 = ((NI64)(j_60 + sj_60));
                              k_60 = ((NI64)(k_60 + IL64(1)));}
                            if (!(k_60 < last_60)) break;}}
                        ;
                        XC2QXB4Qlx_40: ;}
                      X60Qx_68 = nextRun_0_bufycwoyy1(w_1);
                      if (!(X60Qx_68)) break;}}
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
                    NI64 k_61 = IL64(0);
                    NB8 X60Qx_69 = nextRun_0_bufycwoyy1(w_1);
                    if  (X60Qx_69) {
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
                                os_4[k_61] = ((NU8)(xs_4[i_61] | ys_4[j_61]));
                                i_61 = ((NI64)(i_61 + si_61));
                                j_61 = ((NI64)(j_61 + sj_61));
                                k_61 = ((NI64)(k_61 + IL64(1)));}
                              if (!(k_61 < last_61)) break;}}
                          ;
                          XC2QXB4Qlx_49: ;}
                        X60Qx_69 = nextRun_0_bufycwoyy1(w_1);
                        if (!(X60Qx_69)) break;}}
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
                      NI64 k_62 = IL64(0);
                      NB8 X60Qx_70 = nextRun_0_bufycwoyy1(w_1);
                      if  (X60Qx_70) {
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
                                  os_4[k_62] = ((NU8)(xs_4[i_62] | ys_4[j_62]));
                                  i_62 = ((NI64)(i_62 + si_62));
                                  j_62 = ((NI64)(j_62 + sj_62));
                                  k_62 = ((NI64)(k_62 + IL64(1)));}
                                if (!(k_62 < last_62)) break;}}
                            ;
                            XC2QXB4Qlx_58: ;}
                          X60Qx_70 = nextRun_0_bufycwoyy1(w_1);
                          if (!(X60Qx_70)) break;}}
                      ;
                      XC2QXB4Qlx_56: ;}}
                  goto XC2QXB4Qce_52;
                  XC2QXB4Qcl_53: ;
                  {
                    {
                      NI64 k_63 = IL64(0);
                      NB8 X60Qx_71 = nextRun_0_bufycwoyy1(w_1);
                      if  (X60Qx_71) {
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
                                  os_4[k_63] = ((NU8)(xs_4[i_63] | ys_4[j_63]));
                                  i_63 = ((NI64)(i_63 + si_63));
                                  j_63 = ((NI64)(j_63 + sj_63));
                                  k_63 = ((NI64)(k_63 + IL64(1)));}
                                if (!(k_63 < last_63)) break;}}
                            ;
                            XC2QXB4Qlx_63: ;}
                          X60Qx_71 = nextRun_0_bufycwoyy1(w_1);
                          if (!(X60Qx_71)) break;}}
                      ;
                      XC2QXB4Qlx_61: ;}}
                  XC2QXB4Qce_52: ;}
                XC2QXB4Qce_43: ;}
              XC2QXB4Qce_34: ;}}
          break;
          case IL64(22):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_2 = checkWalk_0_bufycwoyy1((&(*w_1)), xlen_4, ylen_4, olen_4);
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
                  NI64 k_64 = IL64(0);
                  NB8 X60Qx_72 = nextRun_0_bufycwoyy1(w_1);
                  if  (X60Qx_72) {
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
                              os_4[k_64] = ((NU8)(xs_4[i_64] ^ ys_4[j_64]));
                              i_64 = ((NI64)(i_64 + si_64));
                              j_64 = ((NI64)(j_64 + sj_64));
                              k_64 = ((NI64)(k_64 + IL64(1)));}
                            if (!(k_64 < last_64)) break;}}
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
                    NI64 k_65 = IL64(0);
                    NB8 X60Qx_73 = nextRun_0_bufycwoyy1(w_1);
                    if  (X60Qx_73) {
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
                                os_4[k_65] = ((NU8)(xs_4[i_65] ^ ys_4[j_65]));
                                i_65 = ((NI64)(i_65 + si_65));
                                j_65 = ((NI64)(j_65 + sj_65));
                                k_65 = ((NI64)(k_65 + IL64(1)));}
                              if (!(k_65 < last_65)) break;}}
                          ;
                          XC2QXB4Qlx_81: ;}
                        X60Qx_73 = nextRun_0_bufycwoyy1(w_1);
                        if (!(X60Qx_73)) break;}}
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
                      NI64 k_66 = IL64(0);
                      NB8 X60Qx_74 = nextRun_0_bufycwoyy1(w_1);
                      if  (X60Qx_74) {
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
                                  os_4[k_66] = ((NU8)(xs_4[i_66] ^ ys_4[j_66]));
                                  i_66 = ((NI64)(i_66 + si_66));
                                  j_66 = ((NI64)(j_66 + sj_66));
                                  k_66 = ((NI64)(k_66 + IL64(1)));}
                                if (!(k_66 < last_66)) break;}}
                            ;
                            XC2QXB4Qlx_90: ;}
                          X60Qx_74 = nextRun_0_bufycwoyy1(w_1);
                          if (!(X60Qx_74)) break;}}
                      ;
                      XC2QXB4Qlx_88: ;}}
                  goto XC2QXB4Qce_84;
                  XC2QXB4Qcl_85: ;
                  {
                    {
                      NI64 k_67 = IL64(0);
                      NB8 X60Qx_75 = nextRun_0_bufycwoyy1(w_1);
                      if  (X60Qx_75) {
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
                                  os_4[k_67] = ((NU8)(xs_4[i_67] ^ ys_4[j_67]));
                                  i_67 = ((NI64)(i_67 + si_67));
                                  j_67 = ((NI64)(j_67 + sj_67));
                                  k_67 = ((NI64)(k_67 + IL64(1)));}
                                if (!(k_67 < last_67)) break;}}
                            ;
                            XC2QXB4Qlx_95: ;}
                          X60Qx_75 = nextRun_0_bufycwoyy1(w_1);
                          if (!(X60Qx_75)) break;}}
                      ;
                      XC2QXB4Qlx_93: ;}}
                  XC2QXB4Qce_84: ;}
                XC2QXB4Qce_75: ;}
              XC2QXB4Qce_66: ;}}
          break;
          case IL64(23):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_3 = checkWalk_0_bufycwoyy1((&(*w_1)), xlen_4, ylen_4, olen_4);
              if  (X60QcanRaise_3) {
                return X60QcanRaise_3;}
              ;
              {
                NI64 k_68 = IL64(0);
                NB8 X60Qx_76 = nextRun_0_bufycwoyy1(w_1);
                if  (X60Qx_76) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_68 = (*w_1).i_0;
                      NI64 j_68 = (*w_1).j_0;
                      NI64 si_68 = (*w_1).si_0;
                      NI64 sj_68 = (*w_1).sj_0;
                      NI64 last_68 = ((NI64)(k_68 + (*w_1).n_0));
                      if  (k_68 < last_68) {
                        while  (NIM_TRUE) {
                          {
                            NU64 X60Qx_77 = binaryUnsigned_0_kerwu16of(IL64(23), ((NU64)xs_4[i_68]), ((NU64)ys_4[j_68]), ((NI64)IL64(8)));
                            os_4[k_68] = ((NU8)X60Qx_77);
                            i_68 = ((NI64)(i_68 + si_68));
                            j_68 = ((NI64)(j_68 + sj_68));
                            k_68 = ((NI64)(k_68 + IL64(1)));}
                          if (!(k_68 < last_68)) break;}}
                      ;
                      XC2QXB4Qlx_100: ;}
                    X60Qx_76 = nextRun_0_bufycwoyy1(w_1);
                    if (!(X60Qx_76)) break;}}
                ;
                XC2QXB4Qlx_98: ;}}}
          break;
          case IL64(24):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_4 = checkWalk_0_bufycwoyy1((&(*w_1)), xlen_4, ylen_4, olen_4);
              if  (X60QcanRaise_4) {
                return X60QcanRaise_4;}
              ;
              {
                NI64 k_69 = IL64(0);
                NB8 X60Qx_78 = nextRun_0_bufycwoyy1(w_1);
                if  (X60Qx_78) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_69 = (*w_1).i_0;
                      NI64 j_69 = (*w_1).j_0;
                      NI64 si_69 = (*w_1).si_0;
                      NI64 sj_69 = (*w_1).sj_0;
                      NI64 last_69 = ((NI64)(k_69 + (*w_1).n_0));
                      if  (k_69 < last_69) {
                        while  (NIM_TRUE) {
                          {
                            NU64 X60Qx_79 = binaryUnsigned_0_kerwu16of(IL64(24), ((NU64)xs_4[i_69]), ((NU64)ys_4[j_69]), ((NI64)IL64(8)));
                            os_4[k_69] = ((NU8)X60Qx_79);
                            i_69 = ((NI64)(i_69 + si_69));
                            j_69 = ((NI64)(j_69 + sj_69));
                            k_69 = ((NI64)(k_69 + IL64(1)));}
                          if (!(k_69 < last_69)) break;}}
                      ;
                      XC2QXB4Qlx_105: ;}
                    X60Qx_78 = nextRun_0_bufycwoyy1(w_1);
                    if (!(X60Qx_78)) break;}}
                ;
                XC2QXB4Qlx_103: ;}}}
          break;
          default:
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_5 = checkWalk_0_bufycwoyy1((&(*w_1)), xlen_4, ylen_4, olen_4);
              if  (X60QcanRaise_5) {
                return X60QcanRaise_5;}
              ;
              {
                NI64 k_70 = IL64(0);
                NB8 X60Qx_80 = nextRun_0_bufycwoyy1(w_1);
                if  (X60Qx_80) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_70 = (*w_1).i_0;
                      NI64 j_70 = (*w_1).j_0;
                      NI64 si_70 = (*w_1).si_0;
                      NI64 sj_70 = (*w_1).sj_0;
                      NI64 last_70 = ((NI64)(k_70 + (*w_1).n_0));
                      if  (k_70 < last_70) {
                        while  (NIM_TRUE) {
                          {
                            NU64 X60Qx_81 = binaryUnsigned_0_kerwu16of(IL64(14), ((NU64)xs_4[i_70]), ((NU64)ys_4[j_70]), ((NI64)IL64(8)));
                            os_4[k_70] = ((NU8)X60Qx_81);
                            i_70 = ((NI64)(i_70 + si_70));
                            j_70 = ((NI64)(j_70 + sj_70));
                            k_70 = ((NI64)(k_70 + IL64(1)));}
                          if (!(k_70 < last_70)) break;}}
                      ;
                      XC2QXB4Qlx_110: ;}
                    X60Qx_80 = nextRun_0_bufycwoyy1(w_1);
                    if (!(X60Qx_80)) break;}}
                ;
                XC2QXB4Qlx_108: ;}}}
          break;}}}
    break;
    case IL64(6):
    {
      {
        NU16* xs_5;
        {
          {
            xs_5 = (*(&(*x_1).d_00.u16_0)).first_0;
            returnLabelX60Qh_93: ;}}
        NU16* ys_5;
        {
          {
            ys_5 = (*(&(*y_1).d_00.u16_0)).first_0;
            returnLabelX60Qh_96: ;}}
        NU16* os_5;
        {
          {
            os_5 = (*(&(*o_1).d_00.u16_0)).first_0;
            returnLabelX60Qh_99: ;}}
        NI64 xlen_5;
        {
          {
            xlen_5 = (*(&(*x_1).d_00.u16_0)).count_0;
            returnLabelX60Qh_102: ;}}
        NI64 ylen_5;
        {
          {
            ylen_5 = (*(&(*y_1).d_00.u16_0)).count_0;
            returnLabelX60Qh_105: ;}}
        NI64 olen_5;
        {
          {
            olen_5 = (*(&(*o_1).d_00.u16_0)).count_0;
            returnLabelX60Qh_108: ;}}
        switch (op_1){
          case IL64(20):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_6 = checkWalk_0_bufycwoyy1((&(*w_1)), xlen_5, ylen_5, olen_5);
              if  (X60QcanRaise_6) {
                return X60QcanRaise_6;}
              ;
              if  ((!((*w_1).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_114;}
              ;
              XC2QXB4Qcz_115: ;
              if  ((!((*w_1).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_114;}
              ;
              XC2QXB4Qct_112: ;
              {
                {
                  NI64 k_71 = IL64(0);
                  NB8 X60Qx_82 = nextRun_0_bufycwoyy1(w_1);
                  if  (X60Qx_82) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_71 = (*w_1).i_0;
                        NI64 j_71 = (*w_1).j_0;
                        NI64 si_71 = IL64(1);
                        NI64 sj_71 = IL64(1);
                        NI64 last_71 = ((NI64)(k_71 + (*w_1).n_0));
                        if  (k_71 < last_71) {
                          while  (NIM_TRUE) {
                            {
                              os_5[k_71] = ((NU16)(xs_5[i_71] & ys_5[j_71]));
                              i_71 = ((NI64)(i_71 + si_71));
                              j_71 = ((NI64)(j_71 + sj_71));
                              k_71 = ((NI64)(k_71 + IL64(1)));}
                            if (!(k_71 < last_71)) break;}}
                        ;
                        XC2QXB4Qlx_119: ;}
                      X60Qx_82 = nextRun_0_bufycwoyy1(w_1);
                      if (!(X60Qx_82)) break;}}
                  ;
                  XC2QXB4Qlx_117: ;}}
              goto XC2QXB4Qce_113;
              XC2QXB4Qcl_114: ;
              {
                if  ((!((*w_1).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_123;}
                ;
                XC2QXB4Qcz_124: ;
                if  ((!((*w_1).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_123;}
                ;
                XC2QXB4Qct_121: ;
                {
                  {
                    NI64 k_72 = IL64(0);
                    NB8 X60Qx_83 = nextRun_0_bufycwoyy1(w_1);
                    if  (X60Qx_83) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_72 = (*w_1).i_0;
                          NI64 j_72 = (*w_1).j_0;
                          NI64 si_72 = IL64(1);
                          NI64 sj_72 = IL64(0);
                          NI64 last_72 = ((NI64)(k_72 + (*w_1).n_0));
                          if  (k_72 < last_72) {
                            while  (NIM_TRUE) {
                              {
                                os_5[k_72] = ((NU16)(xs_5[i_72] & ys_5[j_72]));
                                i_72 = ((NI64)(i_72 + si_72));
                                j_72 = ((NI64)(j_72 + sj_72));
                                k_72 = ((NI64)(k_72 + IL64(1)));}
                              if (!(k_72 < last_72)) break;}}
                          ;
                          XC2QXB4Qlx_128: ;}
                        X60Qx_83 = nextRun_0_bufycwoyy1(w_1);
                        if (!(X60Qx_83)) break;}}
                    ;
                    XC2QXB4Qlx_126: ;}}
                goto XC2QXB4Qce_122;
                XC2QXB4Qcl_123: ;
                {
                  if  ((!((*w_1).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_132;}
                  ;
                  XC2QXB4Qcz_133: ;
                  if  ((!((*w_1).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_132;}
                  ;
                  XC2QXB4Qct_130: ;
                  {
                    {
                      NI64 k_73 = IL64(0);
                      NB8 X60Qx_84 = nextRun_0_bufycwoyy1(w_1);
                      if  (X60Qx_84) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_73 = (*w_1).i_0;
                            NI64 j_73 = (*w_1).j_0;
                            NI64 si_73 = IL64(0);
                            NI64 sj_73 = IL64(1);
                            NI64 last_73 = ((NI64)(k_73 + (*w_1).n_0));
                            if  (k_73 < last_73) {
                              while  (NIM_TRUE) {
                                {
                                  os_5[k_73] = ((NU16)(xs_5[i_73] & ys_5[j_73]));
                                  i_73 = ((NI64)(i_73 + si_73));
                                  j_73 = ((NI64)(j_73 + sj_73));
                                  k_73 = ((NI64)(k_73 + IL64(1)));}
                                if (!(k_73 < last_73)) break;}}
                            ;
                            XC2QXB4Qlx_137: ;}
                          X60Qx_84 = nextRun_0_bufycwoyy1(w_1);
                          if (!(X60Qx_84)) break;}}
                      ;
                      XC2QXB4Qlx_135: ;}}
                  goto XC2QXB4Qce_131;
                  XC2QXB4Qcl_132: ;
                  {
                    {
                      NI64 k_74 = IL64(0);
                      NB8 X60Qx_85 = nextRun_0_bufycwoyy1(w_1);
                      if  (X60Qx_85) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_74 = (*w_1).i_0;
                            NI64 j_74 = (*w_1).j_0;
                            NI64 si_74 = (*w_1).si_0;
                            NI64 sj_74 = (*w_1).sj_0;
                            NI64 last_74 = ((NI64)(k_74 + (*w_1).n_0));
                            if  (k_74 < last_74) {
                              while  (NIM_TRUE) {
                                {
                                  os_5[k_74] = ((NU16)(xs_5[i_74] & ys_5[j_74]));
                                  i_74 = ((NI64)(i_74 + si_74));
                                  j_74 = ((NI64)(j_74 + sj_74));
                                  k_74 = ((NI64)(k_74 + IL64(1)));}
                                if (!(k_74 < last_74)) break;}}
                            ;
                            XC2QXB4Qlx_142: ;}
                          X60Qx_85 = nextRun_0_bufycwoyy1(w_1);
                          if (!(X60Qx_85)) break;}}
                      ;
                      XC2QXB4Qlx_140: ;}}
                  XC2QXB4Qce_131: ;}
                XC2QXB4Qce_122: ;}
              XC2QXB4Qce_113: ;}}
          break;
          case IL64(21):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_7 = checkWalk_0_bufycwoyy1((&(*w_1)), xlen_5, ylen_5, olen_5);
              if  (X60QcanRaise_7) {
                return X60QcanRaise_7;}
              ;
              if  ((!((*w_1).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_146;}
              ;
              XC2QXB4Qcz_147: ;
              if  ((!((*w_1).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_146;}
              ;
              XC2QXB4Qct_144: ;
              {
                {
                  NI64 k_75 = IL64(0);
                  NB8 X60Qx_86 = nextRun_0_bufycwoyy1(w_1);
                  if  (X60Qx_86) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_75 = (*w_1).i_0;
                        NI64 j_75 = (*w_1).j_0;
                        NI64 si_75 = IL64(1);
                        NI64 sj_75 = IL64(1);
                        NI64 last_75 = ((NI64)(k_75 + (*w_1).n_0));
                        if  (k_75 < last_75) {
                          while  (NIM_TRUE) {
                            {
                              os_5[k_75] = ((NU16)(xs_5[i_75] | ys_5[j_75]));
                              i_75 = ((NI64)(i_75 + si_75));
                              j_75 = ((NI64)(j_75 + sj_75));
                              k_75 = ((NI64)(k_75 + IL64(1)));}
                            if (!(k_75 < last_75)) break;}}
                        ;
                        XC2QXB4Qlx_151: ;}
                      X60Qx_86 = nextRun_0_bufycwoyy1(w_1);
                      if (!(X60Qx_86)) break;}}
                  ;
                  XC2QXB4Qlx_149: ;}}
              goto XC2QXB4Qce_145;
              XC2QXB4Qcl_146: ;
              {
                if  ((!((*w_1).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_155;}
                ;
                XC2QXB4Qcz_156: ;
                if  ((!((*w_1).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_155;}
                ;
                XC2QXB4Qct_153: ;
                {
                  {
                    NI64 k_76 = IL64(0);
                    NB8 X60Qx_87 = nextRun_0_bufycwoyy1(w_1);
                    if  (X60Qx_87) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_76 = (*w_1).i_0;
                          NI64 j_76 = (*w_1).j_0;
                          NI64 si_76 = IL64(1);
                          NI64 sj_76 = IL64(0);
                          NI64 last_76 = ((NI64)(k_76 + (*w_1).n_0));
                          if  (k_76 < last_76) {
                            while  (NIM_TRUE) {
                              {
                                os_5[k_76] = ((NU16)(xs_5[i_76] | ys_5[j_76]));
                                i_76 = ((NI64)(i_76 + si_76));
                                j_76 = ((NI64)(j_76 + sj_76));
                                k_76 = ((NI64)(k_76 + IL64(1)));}
                              if (!(k_76 < last_76)) break;}}
                          ;
                          XC2QXB4Qlx_160: ;}
                        X60Qx_87 = nextRun_0_bufycwoyy1(w_1);
                        if (!(X60Qx_87)) break;}}
                    ;
                    XC2QXB4Qlx_158: ;}}
                goto XC2QXB4Qce_154;
                XC2QXB4Qcl_155: ;
                {
                  if  ((!((*w_1).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_164;}
                  ;
                  XC2QXB4Qcz_165: ;
                  if  ((!((*w_1).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_164;}
                  ;
                  XC2QXB4Qct_162: ;
                  {
                    {
                      NI64 k_77 = IL64(0);
                      NB8 X60Qx_88 = nextRun_0_bufycwoyy1(w_1);
                      if  (X60Qx_88) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_77 = (*w_1).i_0;
                            NI64 j_77 = (*w_1).j_0;
                            NI64 si_77 = IL64(0);
                            NI64 sj_77 = IL64(1);
                            NI64 last_77 = ((NI64)(k_77 + (*w_1).n_0));
                            if  (k_77 < last_77) {
                              while  (NIM_TRUE) {
                                {
                                  os_5[k_77] = ((NU16)(xs_5[i_77] | ys_5[j_77]));
                                  i_77 = ((NI64)(i_77 + si_77));
                                  j_77 = ((NI64)(j_77 + sj_77));
                                  k_77 = ((NI64)(k_77 + IL64(1)));}
                                if (!(k_77 < last_77)) break;}}
                            ;
                            XC2QXB4Qlx_169: ;}
                          X60Qx_88 = nextRun_0_bufycwoyy1(w_1);
                          if (!(X60Qx_88)) break;}}
                      ;
                      XC2QXB4Qlx_167: ;}}
                  goto XC2QXB4Qce_163;
                  XC2QXB4Qcl_164: ;
                  {
                    {
                      NI64 k_78 = IL64(0);
                      NB8 X60Qx_89 = nextRun_0_bufycwoyy1(w_1);
                      if  (X60Qx_89) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_78 = (*w_1).i_0;
                            NI64 j_78 = (*w_1).j_0;
                            NI64 si_78 = (*w_1).si_0;
                            NI64 sj_78 = (*w_1).sj_0;
                            NI64 last_78 = ((NI64)(k_78 + (*w_1).n_0));
                            if  (k_78 < last_78) {
                              while  (NIM_TRUE) {
                                {
                                  os_5[k_78] = ((NU16)(xs_5[i_78] | ys_5[j_78]));
                                  i_78 = ((NI64)(i_78 + si_78));
                                  j_78 = ((NI64)(j_78 + sj_78));
                                  k_78 = ((NI64)(k_78 + IL64(1)));}
                                if (!(k_78 < last_78)) break;}}
                            ;
                            XC2QXB4Qlx_174: ;}
                          X60Qx_89 = nextRun_0_bufycwoyy1(w_1);
                          if (!(X60Qx_89)) break;}}
                      ;
                      XC2QXB4Qlx_172: ;}}
                  XC2QXB4Qce_163: ;}
                XC2QXB4Qce_154: ;}
              XC2QXB4Qce_145: ;}}
          break;
          case IL64(22):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_8 = checkWalk_0_bufycwoyy1((&(*w_1)), xlen_5, ylen_5, olen_5);
              if  (X60QcanRaise_8) {
                return X60QcanRaise_8;}
              ;
              if  ((!((*w_1).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_178;}
              ;
              XC2QXB4Qcz_179: ;
              if  ((!((*w_1).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_178;}
              ;
              XC2QXB4Qct_176: ;
              {
                {
                  NI64 k_79 = IL64(0);
                  NB8 X60Qx_90 = nextRun_0_bufycwoyy1(w_1);
                  if  (X60Qx_90) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_79 = (*w_1).i_0;
                        NI64 j_79 = (*w_1).j_0;
                        NI64 si_79 = IL64(1);
                        NI64 sj_79 = IL64(1);
                        NI64 last_79 = ((NI64)(k_79 + (*w_1).n_0));
                        if  (k_79 < last_79) {
                          while  (NIM_TRUE) {
                            {
                              os_5[k_79] = ((NU16)(xs_5[i_79] ^ ys_5[j_79]));
                              i_79 = ((NI64)(i_79 + si_79));
                              j_79 = ((NI64)(j_79 + sj_79));
                              k_79 = ((NI64)(k_79 + IL64(1)));}
                            if (!(k_79 < last_79)) break;}}
                        ;
                        XC2QXB4Qlx_183: ;}
                      X60Qx_90 = nextRun_0_bufycwoyy1(w_1);
                      if (!(X60Qx_90)) break;}}
                  ;
                  XC2QXB4Qlx_181: ;}}
              goto XC2QXB4Qce_177;
              XC2QXB4Qcl_178: ;
              {
                if  ((!((*w_1).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_187;}
                ;
                XC2QXB4Qcz_188: ;
                if  ((!((*w_1).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_187;}
                ;
                XC2QXB4Qct_185: ;
                {
                  {
                    NI64 k_80 = IL64(0);
                    NB8 X60Qx_91 = nextRun_0_bufycwoyy1(w_1);
                    if  (X60Qx_91) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_80 = (*w_1).i_0;
                          NI64 j_80 = (*w_1).j_0;
                          NI64 si_80 = IL64(1);
                          NI64 sj_80 = IL64(0);
                          NI64 last_80 = ((NI64)(k_80 + (*w_1).n_0));
                          if  (k_80 < last_80) {
                            while  (NIM_TRUE) {
                              {
                                os_5[k_80] = ((NU16)(xs_5[i_80] ^ ys_5[j_80]));
                                i_80 = ((NI64)(i_80 + si_80));
                                j_80 = ((NI64)(j_80 + sj_80));
                                k_80 = ((NI64)(k_80 + IL64(1)));}
                              if (!(k_80 < last_80)) break;}}
                          ;
                          XC2QXB4Qlx_192: ;}
                        X60Qx_91 = nextRun_0_bufycwoyy1(w_1);
                        if (!(X60Qx_91)) break;}}
                    ;
                    XC2QXB4Qlx_190: ;}}
                goto XC2QXB4Qce_186;
                XC2QXB4Qcl_187: ;
                {
                  if  ((!((*w_1).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_196;}
                  ;
                  XC2QXB4Qcz_197: ;
                  if  ((!((*w_1).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_196;}
                  ;
                  XC2QXB4Qct_194: ;
                  {
                    {
                      NI64 k_81 = IL64(0);
                      NB8 X60Qx_92 = nextRun_0_bufycwoyy1(w_1);
                      if  (X60Qx_92) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_81 = (*w_1).i_0;
                            NI64 j_81 = (*w_1).j_0;
                            NI64 si_81 = IL64(0);
                            NI64 sj_81 = IL64(1);
                            NI64 last_81 = ((NI64)(k_81 + (*w_1).n_0));
                            if  (k_81 < last_81) {
                              while  (NIM_TRUE) {
                                {
                                  os_5[k_81] = ((NU16)(xs_5[i_81] ^ ys_5[j_81]));
                                  i_81 = ((NI64)(i_81 + si_81));
                                  j_81 = ((NI64)(j_81 + sj_81));
                                  k_81 = ((NI64)(k_81 + IL64(1)));}
                                if (!(k_81 < last_81)) break;}}
                            ;
                            XC2QXB4Qlx_201: ;}
                          X60Qx_92 = nextRun_0_bufycwoyy1(w_1);
                          if (!(X60Qx_92)) break;}}
                      ;
                      XC2QXB4Qlx_199: ;}}
                  goto XC2QXB4Qce_195;
                  XC2QXB4Qcl_196: ;
                  {
                    {
                      NI64 k_82 = IL64(0);
                      NB8 X60Qx_93 = nextRun_0_bufycwoyy1(w_1);
                      if  (X60Qx_93) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_82 = (*w_1).i_0;
                            NI64 j_82 = (*w_1).j_0;
                            NI64 si_82 = (*w_1).si_0;
                            NI64 sj_82 = (*w_1).sj_0;
                            NI64 last_82 = ((NI64)(k_82 + (*w_1).n_0));
                            if  (k_82 < last_82) {
                              while  (NIM_TRUE) {
                                {
                                  os_5[k_82] = ((NU16)(xs_5[i_82] ^ ys_5[j_82]));
                                  i_82 = ((NI64)(i_82 + si_82));
                                  j_82 = ((NI64)(j_82 + sj_82));
                                  k_82 = ((NI64)(k_82 + IL64(1)));}
                                if (!(k_82 < last_82)) break;}}
                            ;
                            XC2QXB4Qlx_206: ;}
                          X60Qx_93 = nextRun_0_bufycwoyy1(w_1);
                          if (!(X60Qx_93)) break;}}
                      ;
                      XC2QXB4Qlx_204: ;}}
                  XC2QXB4Qce_195: ;}
                XC2QXB4Qce_186: ;}
              XC2QXB4Qce_177: ;}}
          break;
          case IL64(23):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_9 = checkWalk_0_bufycwoyy1((&(*w_1)), xlen_5, ylen_5, olen_5);
              if  (X60QcanRaise_9) {
                return X60QcanRaise_9;}
              ;
              {
                NI64 k_83 = IL64(0);
                NB8 X60Qx_94 = nextRun_0_bufycwoyy1(w_1);
                if  (X60Qx_94) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_83 = (*w_1).i_0;
                      NI64 j_83 = (*w_1).j_0;
                      NI64 si_83 = (*w_1).si_0;
                      NI64 sj_83 = (*w_1).sj_0;
                      NI64 last_83 = ((NI64)(k_83 + (*w_1).n_0));
                      if  (k_83 < last_83) {
                        while  (NIM_TRUE) {
                          {
                            NU64 X60Qx_95 = binaryUnsigned_0_kerwu16of(IL64(23), ((NU64)xs_5[i_83]), ((NU64)ys_5[j_83]), ((NI64)IL64(16)));
                            os_5[k_83] = ((NU16)X60Qx_95);
                            i_83 = ((NI64)(i_83 + si_83));
                            j_83 = ((NI64)(j_83 + sj_83));
                            k_83 = ((NI64)(k_83 + IL64(1)));}
                          if (!(k_83 < last_83)) break;}}
                      ;
                      XC2QXB4Qlx_211: ;}
                    X60Qx_94 = nextRun_0_bufycwoyy1(w_1);
                    if (!(X60Qx_94)) break;}}
                ;
                XC2QXB4Qlx_209: ;}}}
          break;
          case IL64(24):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_10 = checkWalk_0_bufycwoyy1((&(*w_1)), xlen_5, ylen_5, olen_5);
              if  (X60QcanRaise_10) {
                return X60QcanRaise_10;}
              ;
              {
                NI64 k_84 = IL64(0);
                NB8 X60Qx_96 = nextRun_0_bufycwoyy1(w_1);
                if  (X60Qx_96) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_84 = (*w_1).i_0;
                      NI64 j_84 = (*w_1).j_0;
                      NI64 si_84 = (*w_1).si_0;
                      NI64 sj_84 = (*w_1).sj_0;
                      NI64 last_84 = ((NI64)(k_84 + (*w_1).n_0));
                      if  (k_84 < last_84) {
                        while  (NIM_TRUE) {
                          {
                            NU64 X60Qx_97 = binaryUnsigned_0_kerwu16of(IL64(24), ((NU64)xs_5[i_84]), ((NU64)ys_5[j_84]), ((NI64)IL64(16)));
                            os_5[k_84] = ((NU16)X60Qx_97);
                            i_84 = ((NI64)(i_84 + si_84));
                            j_84 = ((NI64)(j_84 + sj_84));
                            k_84 = ((NI64)(k_84 + IL64(1)));}
                          if (!(k_84 < last_84)) break;}}
                      ;
                      XC2QXB4Qlx_216: ;}
                    X60Qx_96 = nextRun_0_bufycwoyy1(w_1);
                    if (!(X60Qx_96)) break;}}
                ;
                XC2QXB4Qlx_214: ;}}}
          break;
          default:
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_11 = checkWalk_0_bufycwoyy1((&(*w_1)), xlen_5, ylen_5, olen_5);
              if  (X60QcanRaise_11) {
                return X60QcanRaise_11;}
              ;
              {
                NI64 k_85 = IL64(0);
                NB8 X60Qx_98 = nextRun_0_bufycwoyy1(w_1);
                if  (X60Qx_98) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_85 = (*w_1).i_0;
                      NI64 j_85 = (*w_1).j_0;
                      NI64 si_85 = (*w_1).si_0;
                      NI64 sj_85 = (*w_1).sj_0;
                      NI64 last_85 = ((NI64)(k_85 + (*w_1).n_0));
                      if  (k_85 < last_85) {
                        while  (NIM_TRUE) {
                          {
                            NU64 X60Qx_99 = binaryUnsigned_0_kerwu16of(IL64(14), ((NU64)xs_5[i_85]), ((NU64)ys_5[j_85]), ((NI64)IL64(16)));
                            os_5[k_85] = ((NU16)X60Qx_99);
                            i_85 = ((NI64)(i_85 + si_85));
                            j_85 = ((NI64)(j_85 + sj_85));
                            k_85 = ((NI64)(k_85 + IL64(1)));}
                          if (!(k_85 < last_85)) break;}}
                      ;
                      XC2QXB4Qlx_221: ;}
                    X60Qx_98 = nextRun_0_bufycwoyy1(w_1);
                    if (!(X60Qx_98)) break;}}
                ;
                XC2QXB4Qlx_219: ;}}}
          break;}}}
    break;
    case IL64(7):
    {
      {
        NU32* xs_6;
        {
          {
            xs_6 = (*(&(*x_1).d_00.u32_0)).first_0;
            returnLabelX60Qh_111: ;}}
        NU32* ys_6;
        {
          {
            ys_6 = (*(&(*y_1).d_00.u32_0)).first_0;
            returnLabelX60Qh_114: ;}}
        NU32* os_6;
        {
          {
            os_6 = (*(&(*o_1).d_00.u32_0)).first_0;
            returnLabelX60Qh_117: ;}}
        NI64 xlen_6;
        {
          {
            xlen_6 = (*(&(*x_1).d_00.u32_0)).count_0;
            returnLabelX60Qh_120: ;}}
        NI64 ylen_6;
        {
          {
            ylen_6 = (*(&(*y_1).d_00.u32_0)).count_0;
            returnLabelX60Qh_123: ;}}
        NI64 olen_6;
        {
          {
            olen_6 = (*(&(*o_1).d_00.u32_0)).count_0;
            returnLabelX60Qh_126: ;}}
        switch (op_1){
          case IL64(20):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_12 = checkWalk_0_bufycwoyy1((&(*w_1)), xlen_6, ylen_6, olen_6);
              if  (X60QcanRaise_12) {
                return X60QcanRaise_12;}
              ;
              if  ((!((*w_1).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_225;}
              ;
              XC2QXB4Qcz_226: ;
              if  ((!((*w_1).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_225;}
              ;
              XC2QXB4Qct_223: ;
              {
                {
                  NI64 k_86 = IL64(0);
                  NB8 X60Qx_100 = nextRun_0_bufycwoyy1(w_1);
                  if  (X60Qx_100) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_86 = (*w_1).i_0;
                        NI64 j_86 = (*w_1).j_0;
                        NI64 si_86 = IL64(1);
                        NI64 sj_86 = IL64(1);
                        NI64 last_86 = ((NI64)(k_86 + (*w_1).n_0));
                        if  (k_86 < last_86) {
                          while  (NIM_TRUE) {
                            {
                              os_6[k_86] = ((NU32)(xs_6[i_86] & ys_6[j_86]));
                              i_86 = ((NI64)(i_86 + si_86));
                              j_86 = ((NI64)(j_86 + sj_86));
                              k_86 = ((NI64)(k_86 + IL64(1)));}
                            if (!(k_86 < last_86)) break;}}
                        ;
                        XC2QXB4Qlx_230: ;}
                      X60Qx_100 = nextRun_0_bufycwoyy1(w_1);
                      if (!(X60Qx_100)) break;}}
                  ;
                  XC2QXB4Qlx_228: ;}}
              goto XC2QXB4Qce_224;
              XC2QXB4Qcl_225: ;
              {
                if  ((!((*w_1).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_234;}
                ;
                XC2QXB4Qcz_235: ;
                if  ((!((*w_1).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_234;}
                ;
                XC2QXB4Qct_232: ;
                {
                  {
                    NI64 k_87 = IL64(0);
                    NB8 X60Qx_101 = nextRun_0_bufycwoyy1(w_1);
                    if  (X60Qx_101) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_87 = (*w_1).i_0;
                          NI64 j_87 = (*w_1).j_0;
                          NI64 si_87 = IL64(1);
                          NI64 sj_87 = IL64(0);
                          NI64 last_87 = ((NI64)(k_87 + (*w_1).n_0));
                          if  (k_87 < last_87) {
                            while  (NIM_TRUE) {
                              {
                                os_6[k_87] = ((NU32)(xs_6[i_87] & ys_6[j_87]));
                                i_87 = ((NI64)(i_87 + si_87));
                                j_87 = ((NI64)(j_87 + sj_87));
                                k_87 = ((NI64)(k_87 + IL64(1)));}
                              if (!(k_87 < last_87)) break;}}
                          ;
                          XC2QXB4Qlx_239: ;}
                        X60Qx_101 = nextRun_0_bufycwoyy1(w_1);
                        if (!(X60Qx_101)) break;}}
                    ;
                    XC2QXB4Qlx_237: ;}}
                goto XC2QXB4Qce_233;
                XC2QXB4Qcl_234: ;
                {
                  if  ((!((*w_1).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_243;}
                  ;
                  XC2QXB4Qcz_244: ;
                  if  ((!((*w_1).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_243;}
                  ;
                  XC2QXB4Qct_241: ;
                  {
                    {
                      NI64 k_88 = IL64(0);
                      NB8 X60Qx_102 = nextRun_0_bufycwoyy1(w_1);
                      if  (X60Qx_102) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_88 = (*w_1).i_0;
                            NI64 j_88 = (*w_1).j_0;
                            NI64 si_88 = IL64(0);
                            NI64 sj_88 = IL64(1);
                            NI64 last_88 = ((NI64)(k_88 + (*w_1).n_0));
                            if  (k_88 < last_88) {
                              while  (NIM_TRUE) {
                                {
                                  os_6[k_88] = ((NU32)(xs_6[i_88] & ys_6[j_88]));
                                  i_88 = ((NI64)(i_88 + si_88));
                                  j_88 = ((NI64)(j_88 + sj_88));
                                  k_88 = ((NI64)(k_88 + IL64(1)));}
                                if (!(k_88 < last_88)) break;}}
                            ;
                            XC2QXB4Qlx_248: ;}
                          X60Qx_102 = nextRun_0_bufycwoyy1(w_1);
                          if (!(X60Qx_102)) break;}}
                      ;
                      XC2QXB4Qlx_246: ;}}
                  goto XC2QXB4Qce_242;
                  XC2QXB4Qcl_243: ;
                  {
                    {
                      NI64 k_89 = IL64(0);
                      NB8 X60Qx_103 = nextRun_0_bufycwoyy1(w_1);
                      if  (X60Qx_103) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_89 = (*w_1).i_0;
                            NI64 j_89 = (*w_1).j_0;
                            NI64 si_89 = (*w_1).si_0;
                            NI64 sj_89 = (*w_1).sj_0;
                            NI64 last_89 = ((NI64)(k_89 + (*w_1).n_0));
                            if  (k_89 < last_89) {
                              while  (NIM_TRUE) {
                                {
                                  os_6[k_89] = ((NU32)(xs_6[i_89] & ys_6[j_89]));
                                  i_89 = ((NI64)(i_89 + si_89));
                                  j_89 = ((NI64)(j_89 + sj_89));
                                  k_89 = ((NI64)(k_89 + IL64(1)));}
                                if (!(k_89 < last_89)) break;}}
                            ;
                            XC2QXB4Qlx_253: ;}
                          X60Qx_103 = nextRun_0_bufycwoyy1(w_1);
                          if (!(X60Qx_103)) break;}}
                      ;
                      XC2QXB4Qlx_251: ;}}
                  XC2QXB4Qce_242: ;}
                XC2QXB4Qce_233: ;}
              XC2QXB4Qce_224: ;}}
          break;
          case IL64(21):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_13 = checkWalk_0_bufycwoyy1((&(*w_1)), xlen_6, ylen_6, olen_6);
              if  (X60QcanRaise_13) {
                return X60QcanRaise_13;}
              ;
              if  ((!((*w_1).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_257;}
              ;
              XC2QXB4Qcz_258: ;
              if  ((!((*w_1).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_257;}
              ;
              XC2QXB4Qct_255: ;
              {
                {
                  NI64 k_90 = IL64(0);
                  NB8 X60Qx_104 = nextRun_0_bufycwoyy1(w_1);
                  if  (X60Qx_104) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_90 = (*w_1).i_0;
                        NI64 j_90 = (*w_1).j_0;
                        NI64 si_90 = IL64(1);
                        NI64 sj_90 = IL64(1);
                        NI64 last_90 = ((NI64)(k_90 + (*w_1).n_0));
                        if  (k_90 < last_90) {
                          while  (NIM_TRUE) {
                            {
                              os_6[k_90] = ((NU32)(xs_6[i_90] | ys_6[j_90]));
                              i_90 = ((NI64)(i_90 + si_90));
                              j_90 = ((NI64)(j_90 + sj_90));
                              k_90 = ((NI64)(k_90 + IL64(1)));}
                            if (!(k_90 < last_90)) break;}}
                        ;
                        XC2QXB4Qlx_262: ;}
                      X60Qx_104 = nextRun_0_bufycwoyy1(w_1);
                      if (!(X60Qx_104)) break;}}
                  ;
                  XC2QXB4Qlx_260: ;}}
              goto XC2QXB4Qce_256;
              XC2QXB4Qcl_257: ;
              {
                if  ((!((*w_1).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_266;}
                ;
                XC2QXB4Qcz_267: ;
                if  ((!((*w_1).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_266;}
                ;
                XC2QXB4Qct_264: ;
                {
                  {
                    NI64 k_91 = IL64(0);
                    NB8 X60Qx_105 = nextRun_0_bufycwoyy1(w_1);
                    if  (X60Qx_105) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_91 = (*w_1).i_0;
                          NI64 j_91 = (*w_1).j_0;
                          NI64 si_91 = IL64(1);
                          NI64 sj_91 = IL64(0);
                          NI64 last_91 = ((NI64)(k_91 + (*w_1).n_0));
                          if  (k_91 < last_91) {
                            while  (NIM_TRUE) {
                              {
                                os_6[k_91] = ((NU32)(xs_6[i_91] | ys_6[j_91]));
                                i_91 = ((NI64)(i_91 + si_91));
                                j_91 = ((NI64)(j_91 + sj_91));
                                k_91 = ((NI64)(k_91 + IL64(1)));}
                              if (!(k_91 < last_91)) break;}}
                          ;
                          XC2QXB4Qlx_271: ;}
                        X60Qx_105 = nextRun_0_bufycwoyy1(w_1);
                        if (!(X60Qx_105)) break;}}
                    ;
                    XC2QXB4Qlx_269: ;}}
                goto XC2QXB4Qce_265;
                XC2QXB4Qcl_266: ;
                {
                  if  ((!((*w_1).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_275;}
                  ;
                  XC2QXB4Qcz_276: ;
                  if  ((!((*w_1).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_275;}
                  ;
                  XC2QXB4Qct_273: ;
                  {
                    {
                      NI64 k_92 = IL64(0);
                      NB8 X60Qx_106 = nextRun_0_bufycwoyy1(w_1);
                      if  (X60Qx_106) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_92 = (*w_1).i_0;
                            NI64 j_92 = (*w_1).j_0;
                            NI64 si_92 = IL64(0);
                            NI64 sj_92 = IL64(1);
                            NI64 last_92 = ((NI64)(k_92 + (*w_1).n_0));
                            if  (k_92 < last_92) {
                              while  (NIM_TRUE) {
                                {
                                  os_6[k_92] = ((NU32)(xs_6[i_92] | ys_6[j_92]));
                                  i_92 = ((NI64)(i_92 + si_92));
                                  j_92 = ((NI64)(j_92 + sj_92));
                                  k_92 = ((NI64)(k_92 + IL64(1)));}
                                if (!(k_92 < last_92)) break;}}
                            ;
                            XC2QXB4Qlx_280: ;}
                          X60Qx_106 = nextRun_0_bufycwoyy1(w_1);
                          if (!(X60Qx_106)) break;}}
                      ;
                      XC2QXB4Qlx_278: ;}}
                  goto XC2QXB4Qce_274;
                  XC2QXB4Qcl_275: ;
                  {
                    {
                      NI64 k_93 = IL64(0);
                      NB8 X60Qx_107 = nextRun_0_bufycwoyy1(w_1);
                      if  (X60Qx_107) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_93 = (*w_1).i_0;
                            NI64 j_93 = (*w_1).j_0;
                            NI64 si_93 = (*w_1).si_0;
                            NI64 sj_93 = (*w_1).sj_0;
                            NI64 last_93 = ((NI64)(k_93 + (*w_1).n_0));
                            if  (k_93 < last_93) {
                              while  (NIM_TRUE) {
                                {
                                  os_6[k_93] = ((NU32)(xs_6[i_93] | ys_6[j_93]));
                                  i_93 = ((NI64)(i_93 + si_93));
                                  j_93 = ((NI64)(j_93 + sj_93));
                                  k_93 = ((NI64)(k_93 + IL64(1)));}
                                if (!(k_93 < last_93)) break;}}
                            ;
                            XC2QXB4Qlx_285: ;}
                          X60Qx_107 = nextRun_0_bufycwoyy1(w_1);
                          if (!(X60Qx_107)) break;}}
                      ;
                      XC2QXB4Qlx_283: ;}}
                  XC2QXB4Qce_274: ;}
                XC2QXB4Qce_265: ;}
              XC2QXB4Qce_256: ;}}
          break;
          case IL64(22):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_14 = checkWalk_0_bufycwoyy1((&(*w_1)), xlen_6, ylen_6, olen_6);
              if  (X60QcanRaise_14) {
                return X60QcanRaise_14;}
              ;
              if  ((!((*w_1).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_289;}
              ;
              XC2QXB4Qcz_290: ;
              if  ((!((*w_1).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_289;}
              ;
              XC2QXB4Qct_287: ;
              {
                {
                  NI64 k_94 = IL64(0);
                  NB8 X60Qx_108 = nextRun_0_bufycwoyy1(w_1);
                  if  (X60Qx_108) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_94 = (*w_1).i_0;
                        NI64 j_94 = (*w_1).j_0;
                        NI64 si_94 = IL64(1);
                        NI64 sj_94 = IL64(1);
                        NI64 last_94 = ((NI64)(k_94 + (*w_1).n_0));
                        if  (k_94 < last_94) {
                          while  (NIM_TRUE) {
                            {
                              os_6[k_94] = ((NU32)(xs_6[i_94] ^ ys_6[j_94]));
                              i_94 = ((NI64)(i_94 + si_94));
                              j_94 = ((NI64)(j_94 + sj_94));
                              k_94 = ((NI64)(k_94 + IL64(1)));}
                            if (!(k_94 < last_94)) break;}}
                        ;
                        XC2QXB4Qlx_294: ;}
                      X60Qx_108 = nextRun_0_bufycwoyy1(w_1);
                      if (!(X60Qx_108)) break;}}
                  ;
                  XC2QXB4Qlx_292: ;}}
              goto XC2QXB4Qce_288;
              XC2QXB4Qcl_289: ;
              {
                if  ((!((*w_1).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_298;}
                ;
                XC2QXB4Qcz_299: ;
                if  ((!((*w_1).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_298;}
                ;
                XC2QXB4Qct_296: ;
                {
                  {
                    NI64 k_95 = IL64(0);
                    NB8 X60Qx_109 = nextRun_0_bufycwoyy1(w_1);
                    if  (X60Qx_109) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_95 = (*w_1).i_0;
                          NI64 j_95 = (*w_1).j_0;
                          NI64 si_95 = IL64(1);
                          NI64 sj_95 = IL64(0);
                          NI64 last_95 = ((NI64)(k_95 + (*w_1).n_0));
                          if  (k_95 < last_95) {
                            while  (NIM_TRUE) {
                              {
                                os_6[k_95] = ((NU32)(xs_6[i_95] ^ ys_6[j_95]));
                                i_95 = ((NI64)(i_95 + si_95));
                                j_95 = ((NI64)(j_95 + sj_95));
                                k_95 = ((NI64)(k_95 + IL64(1)));}
                              if (!(k_95 < last_95)) break;}}
                          ;
                          XC2QXB4Qlx_303: ;}
                        X60Qx_109 = nextRun_0_bufycwoyy1(w_1);
                        if (!(X60Qx_109)) break;}}
                    ;
                    XC2QXB4Qlx_301: ;}}
                goto XC2QXB4Qce_297;
                XC2QXB4Qcl_298: ;
                {
                  if  ((!((*w_1).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_307;}
                  ;
                  XC2QXB4Qcz_308: ;
                  if  ((!((*w_1).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_307;}
                  ;
                  XC2QXB4Qct_305: ;
                  {
                    {
                      NI64 k_96 = IL64(0);
                      NB8 X60Qx_110 = nextRun_0_bufycwoyy1(w_1);
                      if  (X60Qx_110) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_96 = (*w_1).i_0;
                            NI64 j_96 = (*w_1).j_0;
                            NI64 si_96 = IL64(0);
                            NI64 sj_96 = IL64(1);
                            NI64 last_96 = ((NI64)(k_96 + (*w_1).n_0));
                            if  (k_96 < last_96) {
                              while  (NIM_TRUE) {
                                {
                                  os_6[k_96] = ((NU32)(xs_6[i_96] ^ ys_6[j_96]));
                                  i_96 = ((NI64)(i_96 + si_96));
                                  j_96 = ((NI64)(j_96 + sj_96));
                                  k_96 = ((NI64)(k_96 + IL64(1)));}
                                if (!(k_96 < last_96)) break;}}
                            ;
                            XC2QXB4Qlx_312: ;}
                          X60Qx_110 = nextRun_0_bufycwoyy1(w_1);
                          if (!(X60Qx_110)) break;}}
                      ;
                      XC2QXB4Qlx_310: ;}}
                  goto XC2QXB4Qce_306;
                  XC2QXB4Qcl_307: ;
                  {
                    {
                      NI64 k_97 = IL64(0);
                      NB8 X60Qx_111 = nextRun_0_bufycwoyy1(w_1);
                      if  (X60Qx_111) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_97 = (*w_1).i_0;
                            NI64 j_97 = (*w_1).j_0;
                            NI64 si_97 = (*w_1).si_0;
                            NI64 sj_97 = (*w_1).sj_0;
                            NI64 last_97 = ((NI64)(k_97 + (*w_1).n_0));
                            if  (k_97 < last_97) {
                              while  (NIM_TRUE) {
                                {
                                  os_6[k_97] = ((NU32)(xs_6[i_97] ^ ys_6[j_97]));
                                  i_97 = ((NI64)(i_97 + si_97));
                                  j_97 = ((NI64)(j_97 + sj_97));
                                  k_97 = ((NI64)(k_97 + IL64(1)));}
                                if (!(k_97 < last_97)) break;}}
                            ;
                            XC2QXB4Qlx_317: ;}
                          X60Qx_111 = nextRun_0_bufycwoyy1(w_1);
                          if (!(X60Qx_111)) break;}}
                      ;
                      XC2QXB4Qlx_315: ;}}
                  XC2QXB4Qce_306: ;}
                XC2QXB4Qce_297: ;}
              XC2QXB4Qce_288: ;}}
          break;
          case IL64(23):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_15 = checkWalk_0_bufycwoyy1((&(*w_1)), xlen_6, ylen_6, olen_6);
              if  (X60QcanRaise_15) {
                return X60QcanRaise_15;}
              ;
              {
                NI64 k_98 = IL64(0);
                NB8 X60Qx_112 = nextRun_0_bufycwoyy1(w_1);
                if  (X60Qx_112) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_98 = (*w_1).i_0;
                      NI64 j_98 = (*w_1).j_0;
                      NI64 si_98 = (*w_1).si_0;
                      NI64 sj_98 = (*w_1).sj_0;
                      NI64 last_98 = ((NI64)(k_98 + (*w_1).n_0));
                      if  (k_98 < last_98) {
                        while  (NIM_TRUE) {
                          {
                            NU64 X60Qx_113 = binaryUnsigned_0_kerwu16of(IL64(23), ((NU64)xs_6[i_98]), ((NU64)ys_6[j_98]), ((NI64)IL64(32)));
                            os_6[k_98] = ((NU32)X60Qx_113);
                            i_98 = ((NI64)(i_98 + si_98));
                            j_98 = ((NI64)(j_98 + sj_98));
                            k_98 = ((NI64)(k_98 + IL64(1)));}
                          if (!(k_98 < last_98)) break;}}
                      ;
                      XC2QXB4Qlx_322: ;}
                    X60Qx_112 = nextRun_0_bufycwoyy1(w_1);
                    if (!(X60Qx_112)) break;}}
                ;
                XC2QXB4Qlx_320: ;}}}
          break;
          case IL64(24):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_16 = checkWalk_0_bufycwoyy1((&(*w_1)), xlen_6, ylen_6, olen_6);
              if  (X60QcanRaise_16) {
                return X60QcanRaise_16;}
              ;
              {
                NI64 k_99 = IL64(0);
                NB8 X60Qx_114 = nextRun_0_bufycwoyy1(w_1);
                if  (X60Qx_114) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_99 = (*w_1).i_0;
                      NI64 j_99 = (*w_1).j_0;
                      NI64 si_99 = (*w_1).si_0;
                      NI64 sj_99 = (*w_1).sj_0;
                      NI64 last_99 = ((NI64)(k_99 + (*w_1).n_0));
                      if  (k_99 < last_99) {
                        while  (NIM_TRUE) {
                          {
                            NU64 X60Qx_115 = binaryUnsigned_0_kerwu16of(IL64(24), ((NU64)xs_6[i_99]), ((NU64)ys_6[j_99]), ((NI64)IL64(32)));
                            os_6[k_99] = ((NU32)X60Qx_115);
                            i_99 = ((NI64)(i_99 + si_99));
                            j_99 = ((NI64)(j_99 + sj_99));
                            k_99 = ((NI64)(k_99 + IL64(1)));}
                          if (!(k_99 < last_99)) break;}}
                      ;
                      XC2QXB4Qlx_327: ;}
                    X60Qx_114 = nextRun_0_bufycwoyy1(w_1);
                    if (!(X60Qx_114)) break;}}
                ;
                XC2QXB4Qlx_325: ;}}}
          break;
          default:
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_17 = checkWalk_0_bufycwoyy1((&(*w_1)), xlen_6, ylen_6, olen_6);
              if  (X60QcanRaise_17) {
                return X60QcanRaise_17;}
              ;
              {
                NI64 k_100 = IL64(0);
                NB8 X60Qx_116 = nextRun_0_bufycwoyy1(w_1);
                if  (X60Qx_116) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_100 = (*w_1).i_0;
                      NI64 j_100 = (*w_1).j_0;
                      NI64 si_100 = (*w_1).si_0;
                      NI64 sj_100 = (*w_1).sj_0;
                      NI64 last_100 = ((NI64)(k_100 + (*w_1).n_0));
                      if  (k_100 < last_100) {
                        while  (NIM_TRUE) {
                          {
                            NU64 X60Qx_117 = binaryUnsigned_0_kerwu16of(IL64(14), ((NU64)xs_6[i_100]), ((NU64)ys_6[j_100]), ((NI64)IL64(32)));
                            os_6[k_100] = ((NU32)X60Qx_117);
                            i_100 = ((NI64)(i_100 + si_100));
                            j_100 = ((NI64)(j_100 + sj_100));
                            k_100 = ((NI64)(k_100 + IL64(1)));}
                          if (!(k_100 < last_100)) break;}}
                      ;
                      XC2QXB4Qlx_332: ;}
                    X60Qx_116 = nextRun_0_bufycwoyy1(w_1);
                    if (!(X60Qx_116)) break;}}
                ;
                XC2QXB4Qlx_330: ;}}}
          break;}}}
    break;
    case IL64(8):
    {
      {
        NU64* xs_7;
        {
          {
            xs_7 = (*(&(*x_1).d_00.u64_0)).first_0;
            returnLabelX60Qh_129: ;}}
        NU64* ys_7;
        {
          {
            ys_7 = (*(&(*y_1).d_00.u64_0)).first_0;
            returnLabelX60Qh_132: ;}}
        NU64* os_7;
        {
          {
            os_7 = (*(&(*o_1).d_00.u64_0)).first_0;
            returnLabelX60Qh_135: ;}}
        NI64 xlen_7;
        {
          {
            xlen_7 = (*(&(*x_1).d_00.u64_0)).count_0;
            returnLabelX60Qh_138: ;}}
        NI64 ylen_7;
        {
          {
            ylen_7 = (*(&(*y_1).d_00.u64_0)).count_0;
            returnLabelX60Qh_141: ;}}
        NI64 olen_7;
        {
          {
            olen_7 = (*(&(*o_1).d_00.u64_0)).count_0;
            returnLabelX60Qh_144: ;}}
        switch (op_1){
          case IL64(20):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_18 = checkWalk_0_bufycwoyy1((&(*w_1)), xlen_7, ylen_7, olen_7);
              if  (X60QcanRaise_18) {
                return X60QcanRaise_18;}
              ;
              if  ((!((*w_1).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_336;}
              ;
              XC2QXB4Qcz_337: ;
              if  ((!((*w_1).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_336;}
              ;
              XC2QXB4Qct_334: ;
              {
                {
                  NI64 k_101 = IL64(0);
                  NB8 X60Qx_118 = nextRun_0_bufycwoyy1(w_1);
                  if  (X60Qx_118) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_101 = (*w_1).i_0;
                        NI64 j_101 = (*w_1).j_0;
                        NI64 si_101 = IL64(1);
                        NI64 sj_101 = IL64(1);
                        NI64 last_101 = ((NI64)(k_101 + (*w_1).n_0));
                        if  (k_101 < last_101) {
                          while  (NIM_TRUE) {
                            {
                              os_7[k_101] = ((NU64)(xs_7[i_101] & ys_7[j_101]));
                              i_101 = ((NI64)(i_101 + si_101));
                              j_101 = ((NI64)(j_101 + sj_101));
                              k_101 = ((NI64)(k_101 + IL64(1)));}
                            if (!(k_101 < last_101)) break;}}
                        ;
                        XC2QXB4Qlx_341: ;}
                      X60Qx_118 = nextRun_0_bufycwoyy1(w_1);
                      if (!(X60Qx_118)) break;}}
                  ;
                  XC2QXB4Qlx_339: ;}}
              goto XC2QXB4Qce_335;
              XC2QXB4Qcl_336: ;
              {
                if  ((!((*w_1).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_345;}
                ;
                XC2QXB4Qcz_346: ;
                if  ((!((*w_1).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_345;}
                ;
                XC2QXB4Qct_343: ;
                {
                  {
                    NI64 k_102 = IL64(0);
                    NB8 X60Qx_119 = nextRun_0_bufycwoyy1(w_1);
                    if  (X60Qx_119) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_102 = (*w_1).i_0;
                          NI64 j_102 = (*w_1).j_0;
                          NI64 si_102 = IL64(1);
                          NI64 sj_102 = IL64(0);
                          NI64 last_102 = ((NI64)(k_102 + (*w_1).n_0));
                          if  (k_102 < last_102) {
                            while  (NIM_TRUE) {
                              {
                                os_7[k_102] = ((NU64)(xs_7[i_102] & ys_7[j_102]));
                                i_102 = ((NI64)(i_102 + si_102));
                                j_102 = ((NI64)(j_102 + sj_102));
                                k_102 = ((NI64)(k_102 + IL64(1)));}
                              if (!(k_102 < last_102)) break;}}
                          ;
                          XC2QXB4Qlx_350: ;}
                        X60Qx_119 = nextRun_0_bufycwoyy1(w_1);
                        if (!(X60Qx_119)) break;}}
                    ;
                    XC2QXB4Qlx_348: ;}}
                goto XC2QXB4Qce_344;
                XC2QXB4Qcl_345: ;
                {
                  if  ((!((*w_1).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_354;}
                  ;
                  XC2QXB4Qcz_355: ;
                  if  ((!((*w_1).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_354;}
                  ;
                  XC2QXB4Qct_352: ;
                  {
                    {
                      NI64 k_103 = IL64(0);
                      NB8 X60Qx_120 = nextRun_0_bufycwoyy1(w_1);
                      if  (X60Qx_120) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_103 = (*w_1).i_0;
                            NI64 j_103 = (*w_1).j_0;
                            NI64 si_103 = IL64(0);
                            NI64 sj_103 = IL64(1);
                            NI64 last_103 = ((NI64)(k_103 + (*w_1).n_0));
                            if  (k_103 < last_103) {
                              while  (NIM_TRUE) {
                                {
                                  os_7[k_103] = ((NU64)(xs_7[i_103] & ys_7[j_103]));
                                  i_103 = ((NI64)(i_103 + si_103));
                                  j_103 = ((NI64)(j_103 + sj_103));
                                  k_103 = ((NI64)(k_103 + IL64(1)));}
                                if (!(k_103 < last_103)) break;}}
                            ;
                            XC2QXB4Qlx_359: ;}
                          X60Qx_120 = nextRun_0_bufycwoyy1(w_1);
                          if (!(X60Qx_120)) break;}}
                      ;
                      XC2QXB4Qlx_357: ;}}
                  goto XC2QXB4Qce_353;
                  XC2QXB4Qcl_354: ;
                  {
                    {
                      NI64 k_104 = IL64(0);
                      NB8 X60Qx_121 = nextRun_0_bufycwoyy1(w_1);
                      if  (X60Qx_121) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_104 = (*w_1).i_0;
                            NI64 j_104 = (*w_1).j_0;
                            NI64 si_104 = (*w_1).si_0;
                            NI64 sj_104 = (*w_1).sj_0;
                            NI64 last_104 = ((NI64)(k_104 + (*w_1).n_0));
                            if  (k_104 < last_104) {
                              while  (NIM_TRUE) {
                                {
                                  os_7[k_104] = ((NU64)(xs_7[i_104] & ys_7[j_104]));
                                  i_104 = ((NI64)(i_104 + si_104));
                                  j_104 = ((NI64)(j_104 + sj_104));
                                  k_104 = ((NI64)(k_104 + IL64(1)));}
                                if (!(k_104 < last_104)) break;}}
                            ;
                            XC2QXB4Qlx_364: ;}
                          X60Qx_121 = nextRun_0_bufycwoyy1(w_1);
                          if (!(X60Qx_121)) break;}}
                      ;
                      XC2QXB4Qlx_362: ;}}
                  XC2QXB4Qce_353: ;}
                XC2QXB4Qce_344: ;}
              XC2QXB4Qce_335: ;}}
          break;
          case IL64(21):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_19 = checkWalk_0_bufycwoyy1((&(*w_1)), xlen_7, ylen_7, olen_7);
              if  (X60QcanRaise_19) {
                return X60QcanRaise_19;}
              ;
              if  ((!((*w_1).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_368;}
              ;
              XC2QXB4Qcz_369: ;
              if  ((!((*w_1).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_368;}
              ;
              XC2QXB4Qct_366: ;
              {
                {
                  NI64 k_105 = IL64(0);
                  NB8 X60Qx_122 = nextRun_0_bufycwoyy1(w_1);
                  if  (X60Qx_122) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_105 = (*w_1).i_0;
                        NI64 j_105 = (*w_1).j_0;
                        NI64 si_105 = IL64(1);
                        NI64 sj_105 = IL64(1);
                        NI64 last_105 = ((NI64)(k_105 + (*w_1).n_0));
                        if  (k_105 < last_105) {
                          while  (NIM_TRUE) {
                            {
                              os_7[k_105] = ((NU64)(xs_7[i_105] | ys_7[j_105]));
                              i_105 = ((NI64)(i_105 + si_105));
                              j_105 = ((NI64)(j_105 + sj_105));
                              k_105 = ((NI64)(k_105 + IL64(1)));}
                            if (!(k_105 < last_105)) break;}}
                        ;
                        XC2QXB4Qlx_373: ;}
                      X60Qx_122 = nextRun_0_bufycwoyy1(w_1);
                      if (!(X60Qx_122)) break;}}
                  ;
                  XC2QXB4Qlx_371: ;}}
              goto XC2QXB4Qce_367;
              XC2QXB4Qcl_368: ;
              {
                if  ((!((*w_1).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_377;}
                ;
                XC2QXB4Qcz_378: ;
                if  ((!((*w_1).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_377;}
                ;
                XC2QXB4Qct_375: ;
                {
                  {
                    NI64 k_106 = IL64(0);
                    NB8 X60Qx_123 = nextRun_0_bufycwoyy1(w_1);
                    if  (X60Qx_123) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_106 = (*w_1).i_0;
                          NI64 j_106 = (*w_1).j_0;
                          NI64 si_106 = IL64(1);
                          NI64 sj_106 = IL64(0);
                          NI64 last_106 = ((NI64)(k_106 + (*w_1).n_0));
                          if  (k_106 < last_106) {
                            while  (NIM_TRUE) {
                              {
                                os_7[k_106] = ((NU64)(xs_7[i_106] | ys_7[j_106]));
                                i_106 = ((NI64)(i_106 + si_106));
                                j_106 = ((NI64)(j_106 + sj_106));
                                k_106 = ((NI64)(k_106 + IL64(1)));}
                              if (!(k_106 < last_106)) break;}}
                          ;
                          XC2QXB4Qlx_382: ;}
                        X60Qx_123 = nextRun_0_bufycwoyy1(w_1);
                        if (!(X60Qx_123)) break;}}
                    ;
                    XC2QXB4Qlx_380: ;}}
                goto XC2QXB4Qce_376;
                XC2QXB4Qcl_377: ;
                {
                  if  ((!((*w_1).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_386;}
                  ;
                  XC2QXB4Qcz_387: ;
                  if  ((!((*w_1).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_386;}
                  ;
                  XC2QXB4Qct_384: ;
                  {
                    {
                      NI64 k_107 = IL64(0);
                      NB8 X60Qx_124 = nextRun_0_bufycwoyy1(w_1);
                      if  (X60Qx_124) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_107 = (*w_1).i_0;
                            NI64 j_107 = (*w_1).j_0;
                            NI64 si_107 = IL64(0);
                            NI64 sj_107 = IL64(1);
                            NI64 last_107 = ((NI64)(k_107 + (*w_1).n_0));
                            if  (k_107 < last_107) {
                              while  (NIM_TRUE) {
                                {
                                  os_7[k_107] = ((NU64)(xs_7[i_107] | ys_7[j_107]));
                                  i_107 = ((NI64)(i_107 + si_107));
                                  j_107 = ((NI64)(j_107 + sj_107));
                                  k_107 = ((NI64)(k_107 + IL64(1)));}
                                if (!(k_107 < last_107)) break;}}
                            ;
                            XC2QXB4Qlx_391: ;}
                          X60Qx_124 = nextRun_0_bufycwoyy1(w_1);
                          if (!(X60Qx_124)) break;}}
                      ;
                      XC2QXB4Qlx_389: ;}}
                  goto XC2QXB4Qce_385;
                  XC2QXB4Qcl_386: ;
                  {
                    {
                      NI64 k_108 = IL64(0);
                      NB8 X60Qx_125 = nextRun_0_bufycwoyy1(w_1);
                      if  (X60Qx_125) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_108 = (*w_1).i_0;
                            NI64 j_108 = (*w_1).j_0;
                            NI64 si_108 = (*w_1).si_0;
                            NI64 sj_108 = (*w_1).sj_0;
                            NI64 last_108 = ((NI64)(k_108 + (*w_1).n_0));
                            if  (k_108 < last_108) {
                              while  (NIM_TRUE) {
                                {
                                  os_7[k_108] = ((NU64)(xs_7[i_108] | ys_7[j_108]));
                                  i_108 = ((NI64)(i_108 + si_108));
                                  j_108 = ((NI64)(j_108 + sj_108));
                                  k_108 = ((NI64)(k_108 + IL64(1)));}
                                if (!(k_108 < last_108)) break;}}
                            ;
                            XC2QXB4Qlx_396: ;}
                          X60Qx_125 = nextRun_0_bufycwoyy1(w_1);
                          if (!(X60Qx_125)) break;}}
                      ;
                      XC2QXB4Qlx_394: ;}}
                  XC2QXB4Qce_385: ;}
                XC2QXB4Qce_376: ;}
              XC2QXB4Qce_367: ;}}
          break;
          case IL64(22):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_20 = checkWalk_0_bufycwoyy1((&(*w_1)), xlen_7, ylen_7, olen_7);
              if  (X60QcanRaise_20) {
                return X60QcanRaise_20;}
              ;
              if  ((!((*w_1).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_400;}
              ;
              XC2QXB4Qcz_401: ;
              if  ((!((*w_1).sj_0 == IL64(1)))) {
                goto XC2QXB4Qcl_400;}
              ;
              XC2QXB4Qct_398: ;
              {
                {
                  NI64 k_109 = IL64(0);
                  NB8 X60Qx_126 = nextRun_0_bufycwoyy1(w_1);
                  if  (X60Qx_126) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_109 = (*w_1).i_0;
                        NI64 j_109 = (*w_1).j_0;
                        NI64 si_109 = IL64(1);
                        NI64 sj_109 = IL64(1);
                        NI64 last_109 = ((NI64)(k_109 + (*w_1).n_0));
                        if  (k_109 < last_109) {
                          while  (NIM_TRUE) {
                            {
                              os_7[k_109] = ((NU64)(xs_7[i_109] ^ ys_7[j_109]));
                              i_109 = ((NI64)(i_109 + si_109));
                              j_109 = ((NI64)(j_109 + sj_109));
                              k_109 = ((NI64)(k_109 + IL64(1)));}
                            if (!(k_109 < last_109)) break;}}
                        ;
                        XC2QXB4Qlx_405: ;}
                      X60Qx_126 = nextRun_0_bufycwoyy1(w_1);
                      if (!(X60Qx_126)) break;}}
                  ;
                  XC2QXB4Qlx_403: ;}}
              goto XC2QXB4Qce_399;
              XC2QXB4Qcl_400: ;
              {
                if  ((!((*w_1).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_409;}
                ;
                XC2QXB4Qcz_410: ;
                if  ((!((*w_1).sj_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_409;}
                ;
                XC2QXB4Qct_407: ;
                {
                  {
                    NI64 k_110 = IL64(0);
                    NB8 X60Qx_127 = nextRun_0_bufycwoyy1(w_1);
                    if  (X60Qx_127) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_110 = (*w_1).i_0;
                          NI64 j_110 = (*w_1).j_0;
                          NI64 si_110 = IL64(1);
                          NI64 sj_110 = IL64(0);
                          NI64 last_110 = ((NI64)(k_110 + (*w_1).n_0));
                          if  (k_110 < last_110) {
                            while  (NIM_TRUE) {
                              {
                                os_7[k_110] = ((NU64)(xs_7[i_110] ^ ys_7[j_110]));
                                i_110 = ((NI64)(i_110 + si_110));
                                j_110 = ((NI64)(j_110 + sj_110));
                                k_110 = ((NI64)(k_110 + IL64(1)));}
                              if (!(k_110 < last_110)) break;}}
                          ;
                          XC2QXB4Qlx_414: ;}
                        X60Qx_127 = nextRun_0_bufycwoyy1(w_1);
                        if (!(X60Qx_127)) break;}}
                    ;
                    XC2QXB4Qlx_412: ;}}
                goto XC2QXB4Qce_408;
                XC2QXB4Qcl_409: ;
                {
                  if  ((!((*w_1).si_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_418;}
                  ;
                  XC2QXB4Qcz_419: ;
                  if  ((!((*w_1).sj_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_418;}
                  ;
                  XC2QXB4Qct_416: ;
                  {
                    {
                      NI64 k_111 = IL64(0);
                      NB8 X60Qx_128 = nextRun_0_bufycwoyy1(w_1);
                      if  (X60Qx_128) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_111 = (*w_1).i_0;
                            NI64 j_111 = (*w_1).j_0;
                            NI64 si_111 = IL64(0);
                            NI64 sj_111 = IL64(1);
                            NI64 last_111 = ((NI64)(k_111 + (*w_1).n_0));
                            if  (k_111 < last_111) {
                              while  (NIM_TRUE) {
                                {
                                  os_7[k_111] = ((NU64)(xs_7[i_111] ^ ys_7[j_111]));
                                  i_111 = ((NI64)(i_111 + si_111));
                                  j_111 = ((NI64)(j_111 + sj_111));
                                  k_111 = ((NI64)(k_111 + IL64(1)));}
                                if (!(k_111 < last_111)) break;}}
                            ;
                            XC2QXB4Qlx_423: ;}
                          X60Qx_128 = nextRun_0_bufycwoyy1(w_1);
                          if (!(X60Qx_128)) break;}}
                      ;
                      XC2QXB4Qlx_421: ;}}
                  goto XC2QXB4Qce_417;
                  XC2QXB4Qcl_418: ;
                  {
                    {
                      NI64 k_112 = IL64(0);
                      NB8 X60Qx_129 = nextRun_0_bufycwoyy1(w_1);
                      if  (X60Qx_129) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_112 = (*w_1).i_0;
                            NI64 j_112 = (*w_1).j_0;
                            NI64 si_112 = (*w_1).si_0;
                            NI64 sj_112 = (*w_1).sj_0;
                            NI64 last_112 = ((NI64)(k_112 + (*w_1).n_0));
                            if  (k_112 < last_112) {
                              while  (NIM_TRUE) {
                                {
                                  os_7[k_112] = ((NU64)(xs_7[i_112] ^ ys_7[j_112]));
                                  i_112 = ((NI64)(i_112 + si_112));
                                  j_112 = ((NI64)(j_112 + sj_112));
                                  k_112 = ((NI64)(k_112 + IL64(1)));}
                                if (!(k_112 < last_112)) break;}}
                            ;
                            XC2QXB4Qlx_428: ;}
                          X60Qx_129 = nextRun_0_bufycwoyy1(w_1);
                          if (!(X60Qx_129)) break;}}
                      ;
                      XC2QXB4Qlx_426: ;}}
                  XC2QXB4Qce_417: ;}
                XC2QXB4Qce_408: ;}
              XC2QXB4Qce_399: ;}}
          break;
          case IL64(23):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_21 = checkWalk_0_bufycwoyy1((&(*w_1)), xlen_7, ylen_7, olen_7);
              if  (X60QcanRaise_21) {
                return X60QcanRaise_21;}
              ;
              {
                NI64 k_113 = IL64(0);
                NB8 X60Qx_130 = nextRun_0_bufycwoyy1(w_1);
                if  (X60Qx_130) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_113 = (*w_1).i_0;
                      NI64 j_113 = (*w_1).j_0;
                      NI64 si_113 = (*w_1).si_0;
                      NI64 sj_113 = (*w_1).sj_0;
                      NI64 last_113 = ((NI64)(k_113 + (*w_1).n_0));
                      if  (k_113 < last_113) {
                        while  (NIM_TRUE) {
                          {
                            NU64 X60Qx_131 = binaryUnsigned_0_kerwu16of(IL64(23), xs_7[i_113], ys_7[j_113], ((NI64)IL64(64)));
                            os_7[k_113] = X60Qx_131;
                            i_113 = ((NI64)(i_113 + si_113));
                            j_113 = ((NI64)(j_113 + sj_113));
                            k_113 = ((NI64)(k_113 + IL64(1)));}
                          if (!(k_113 < last_113)) break;}}
                      ;
                      XC2QXB4Qlx_433: ;}
                    X60Qx_130 = nextRun_0_bufycwoyy1(w_1);
                    if (!(X60Qx_130)) break;}}
                ;
                XC2QXB4Qlx_431: ;}}}
          break;
          case IL64(24):
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_22 = checkWalk_0_bufycwoyy1((&(*w_1)), xlen_7, ylen_7, olen_7);
              if  (X60QcanRaise_22) {
                return X60QcanRaise_22;}
              ;
              {
                NI64 k_114 = IL64(0);
                NB8 X60Qx_132 = nextRun_0_bufycwoyy1(w_1);
                if  (X60Qx_132) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_114 = (*w_1).i_0;
                      NI64 j_114 = (*w_1).j_0;
                      NI64 si_114 = (*w_1).si_0;
                      NI64 sj_114 = (*w_1).sj_0;
                      NI64 last_114 = ((NI64)(k_114 + (*w_1).n_0));
                      if  (k_114 < last_114) {
                        while  (NIM_TRUE) {
                          {
                            NU64 X60Qx_133 = binaryUnsigned_0_kerwu16of(IL64(24), xs_7[i_114], ys_7[j_114], ((NI64)IL64(64)));
                            os_7[k_114] = X60Qx_133;
                            i_114 = ((NI64)(i_114 + si_114));
                            j_114 = ((NI64)(j_114 + sj_114));
                            k_114 = ((NI64)(k_114 + IL64(1)));}
                          if (!(k_114 < last_114)) break;}}
                      ;
                      XC2QXB4Qlx_438: ;}
                    X60Qx_132 = nextRun_0_bufycwoyy1(w_1);
                    if (!(X60Qx_132)) break;}}
                ;
                XC2QXB4Qlx_436: ;}}}
          break;
          default:
          {
            {
              ErrorCode_0_sysvq0asl X60QcanRaise_23 = checkWalk_0_bufycwoyy1((&(*w_1)), xlen_7, ylen_7, olen_7);
              if  (X60QcanRaise_23) {
                return X60QcanRaise_23;}
              ;
              {
                NI64 k_115 = IL64(0);
                NB8 X60Qx_134 = nextRun_0_bufycwoyy1(w_1);
                if  (X60Qx_134) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_115 = (*w_1).i_0;
                      NI64 j_115 = (*w_1).j_0;
                      NI64 si_115 = (*w_1).si_0;
                      NI64 sj_115 = (*w_1).sj_0;
                      NI64 last_115 = ((NI64)(k_115 + (*w_1).n_0));
                      if  (k_115 < last_115) {
                        while  (NIM_TRUE) {
                          {
                            NU64 X60Qx_135 = binaryUnsigned_0_kerwu16of(IL64(14), xs_7[i_115], ys_7[j_115], ((NI64)IL64(64)));
                            os_7[k_115] = X60Qx_135;
                            i_115 = ((NI64)(i_115 + si_115));
                            j_115 = ((NI64)(j_115 + sj_115));
                            k_115 = ((NI64)(k_115 + IL64(1)));}
                          if (!(k_115 < last_115)) break;}}
                      ;
                      XC2QXB4Qlx_443: ;}
                    X60Qx_134 = nextRun_0_bufycwoyy1(w_1);
                    if (!(X60Qx_134)) break;}}
                ;
                XC2QXB4Qlx_441: ;}}}
          break;}}}
    break;
    default:
    {
      {
        }}
    break;}
  return IL64(0);}
ErrorCode_0_sysvq0asl logic_0_comiqjmne(BinaryOp_0_opsouyxpu op_2, Walk_0_bufycwoyy1* w_2, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* x_2, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* y_2, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* o_2){
  NB8* xs_8;
  {
    {
      xs_8 = (*(&(*x_2).d_00.b_0)).first_0;
      returnLabelX60Qh_147: ;}}
  NB8* ys_8;
  {
    {
      ys_8 = (*(&(*y_2).d_00.b_0)).first_0;
      returnLabelX60Qh_150: ;}}
  NB8* answers_0;
  {
    {
      answers_0 = (*(&(*o_2).d_00.b_0)).first_0;
      returnLabelX60Qh_153: ;}}
  NI64 xlen_8;
  {
    {
      xlen_8 = (*(&(*x_2).d_00.b_0)).count_0;
      returnLabelX60Qh_156: ;}}
  NI64 ylen_8;
  {
    {
      ylen_8 = (*(&(*y_2).d_00.b_0)).count_0;
      returnLabelX60Qh_159: ;}}
  NI64 n_0;
  {
    {
      n_0 = (*(&(*o_2).d_00.b_0)).count_0;
      returnLabelX60Qh_162: ;}}
  switch (op_2){
    case IL64(9):
    case IL64(20):
    case IL64(13):
    {
      {
        ErrorCode_0_sysvq0asl X60QcanRaise_0 = checkWalk_0_bufycwoyy1((&(*w_2)), xlen_8, ylen_8, n_0);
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
            NI64 k_116 = IL64(0);
            NB8 X60Qx_136 = nextRun_0_bufycwoyy1(w_2);
            if  (X60Qx_136) {
              while  (NIM_TRUE) {
                {
                  NI64 i_116 = (*w_2).i_0;
                  NI64 j_116 = (*w_2).j_0;
                  NI64 si_116 = IL64(1);
                  NI64 sj_116 = IL64(1);
                  NI64 last_116 = ((NI64)(k_116 + (*w_2).n_0));
                  if  (k_116 < last_116) {
                    while  (NIM_TRUE) {
                      {
                        NB8 X60Qx_137 = both_0_kerwu16of(xs_8[i_116], ys_8[j_116]);
                        answers_0[k_116] = X60Qx_137;
                        i_116 = ((NI64)(i_116 + si_116));
                        j_116 = ((NI64)(j_116 + sj_116));
                        k_116 = ((NI64)(k_116 + IL64(1)));}
                      if (!(k_116 < last_116)) break;}}
                  ;
                  XC2QXB4Qlx_8: ;}
                X60Qx_136 = nextRun_0_bufycwoyy1(w_2);
                if (!(X60Qx_136)) break;}}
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
              NI64 k_117 = IL64(0);
              NB8 X60Qx_138 = nextRun_0_bufycwoyy1(w_2);
              if  (X60Qx_138) {
                while  (NIM_TRUE) {
                  {
                    NI64 i_117 = (*w_2).i_0;
                    NI64 j_117 = (*w_2).j_0;
                    NI64 si_117 = IL64(1);
                    NI64 sj_117 = IL64(0);
                    NI64 last_117 = ((NI64)(k_117 + (*w_2).n_0));
                    if  (k_117 < last_117) {
                      while  (NIM_TRUE) {
                        {
                          NB8 X60Qx_139 = both_0_kerwu16of(xs_8[i_117], ys_8[j_117]);
                          answers_0[k_117] = X60Qx_139;
                          i_117 = ((NI64)(i_117 + si_117));
                          j_117 = ((NI64)(j_117 + sj_117));
                          k_117 = ((NI64)(k_117 + IL64(1)));}
                        if (!(k_117 < last_117)) break;}}
                    ;
                    XC2QXB4Qlx_17: ;}
                  X60Qx_138 = nextRun_0_bufycwoyy1(w_2);
                  if (!(X60Qx_138)) break;}}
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
                NI64 k_118 = IL64(0);
                NB8 X60Qx_140 = nextRun_0_bufycwoyy1(w_2);
                if  (X60Qx_140) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_118 = (*w_2).i_0;
                      NI64 j_118 = (*w_2).j_0;
                      NI64 si_118 = IL64(0);
                      NI64 sj_118 = IL64(1);
                      NI64 last_118 = ((NI64)(k_118 + (*w_2).n_0));
                      if  (k_118 < last_118) {
                        while  (NIM_TRUE) {
                          {
                            NB8 X60Qx_141 = both_0_kerwu16of(xs_8[i_118], ys_8[j_118]);
                            answers_0[k_118] = X60Qx_141;
                            i_118 = ((NI64)(i_118 + si_118));
                            j_118 = ((NI64)(j_118 + sj_118));
                            k_118 = ((NI64)(k_118 + IL64(1)));}
                          if (!(k_118 < last_118)) break;}}
                      ;
                      XC2QXB4Qlx_26: ;}
                    X60Qx_140 = nextRun_0_bufycwoyy1(w_2);
                    if (!(X60Qx_140)) break;}}
                ;
                XC2QXB4Qlx_24: ;}}
            goto XC2QXB4Qce_20;
            XC2QXB4Qcl_21: ;
            {
              {
                NI64 k_119 = IL64(0);
                NB8 X60Qx_142 = nextRun_0_bufycwoyy1(w_2);
                if  (X60Qx_142) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_119 = (*w_2).i_0;
                      NI64 j_119 = (*w_2).j_0;
                      NI64 si_119 = (*w_2).si_0;
                      NI64 sj_119 = (*w_2).sj_0;
                      NI64 last_119 = ((NI64)(k_119 + (*w_2).n_0));
                      if  (k_119 < last_119) {
                        while  (NIM_TRUE) {
                          {
                            NB8 X60Qx_143 = both_0_kerwu16of(xs_8[i_119], ys_8[j_119]);
                            answers_0[k_119] = X60Qx_143;
                            i_119 = ((NI64)(i_119 + si_119));
                            j_119 = ((NI64)(j_119 + sj_119));
                            k_119 = ((NI64)(k_119 + IL64(1)));}
                          if (!(k_119 < last_119)) break;}}
                      ;
                      XC2QXB4Qlx_31: ;}
                    X60Qx_142 = nextRun_0_bufycwoyy1(w_2);
                    if (!(X60Qx_142)) break;}}
                ;
                XC2QXB4Qlx_29: ;}}
            XC2QXB4Qce_20: ;}
          XC2QXB4Qce_11: ;}
        XC2QXB4Qce_2: ;}}
    break;
    case IL64(11):
    case IL64(22):
    {
      {
        ErrorCode_0_sysvq0asl X60QcanRaise_1 = checkWalk_0_bufycwoyy1((&(*w_2)), xlen_8, ylen_8, n_0);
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
            NI64 k_120 = IL64(0);
            NB8 X60Qx_144 = nextRun_0_bufycwoyy1(w_2);
            if  (X60Qx_144) {
              while  (NIM_TRUE) {
                {
                  NI64 i_120 = (*w_2).i_0;
                  NI64 j_120 = (*w_2).j_0;
                  NI64 si_120 = IL64(1);
                  NI64 sj_120 = IL64(1);
                  NI64 last_120 = ((NI64)(k_120 + (*w_2).n_0));
                  if  (k_120 < last_120) {
                    while  (NIM_TRUE) {
                      {
                        answers_0[k_120] = (!(xs_8[i_120] == ys_8[j_120]));
                        i_120 = ((NI64)(i_120 + si_120));
                        j_120 = ((NI64)(j_120 + sj_120));
                        k_120 = ((NI64)(k_120 + IL64(1)));}
                      if (!(k_120 < last_120)) break;}}
                  ;
                  XC2QXB4Qlx_40: ;}
                X60Qx_144 = nextRun_0_bufycwoyy1(w_2);
                if (!(X60Qx_144)) break;}}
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
              NI64 k_121 = IL64(0);
              NB8 X60Qx_145 = nextRun_0_bufycwoyy1(w_2);
              if  (X60Qx_145) {
                while  (NIM_TRUE) {
                  {
                    NI64 i_121 = (*w_2).i_0;
                    NI64 j_121 = (*w_2).j_0;
                    NI64 si_121 = IL64(1);
                    NI64 sj_121 = IL64(0);
                    NI64 last_121 = ((NI64)(k_121 + (*w_2).n_0));
                    if  (k_121 < last_121) {
                      while  (NIM_TRUE) {
                        {
                          answers_0[k_121] = (!(xs_8[i_121] == ys_8[j_121]));
                          i_121 = ((NI64)(i_121 + si_121));
                          j_121 = ((NI64)(j_121 + sj_121));
                          k_121 = ((NI64)(k_121 + IL64(1)));}
                        if (!(k_121 < last_121)) break;}}
                    ;
                    XC2QXB4Qlx_49: ;}
                  X60Qx_145 = nextRun_0_bufycwoyy1(w_2);
                  if (!(X60Qx_145)) break;}}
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
                NI64 k_122 = IL64(0);
                NB8 X60Qx_146 = nextRun_0_bufycwoyy1(w_2);
                if  (X60Qx_146) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_122 = (*w_2).i_0;
                      NI64 j_122 = (*w_2).j_0;
                      NI64 si_122 = IL64(0);
                      NI64 sj_122 = IL64(1);
                      NI64 last_122 = ((NI64)(k_122 + (*w_2).n_0));
                      if  (k_122 < last_122) {
                        while  (NIM_TRUE) {
                          {
                            answers_0[k_122] = (!(xs_8[i_122] == ys_8[j_122]));
                            i_122 = ((NI64)(i_122 + si_122));
                            j_122 = ((NI64)(j_122 + sj_122));
                            k_122 = ((NI64)(k_122 + IL64(1)));}
                          if (!(k_122 < last_122)) break;}}
                      ;
                      XC2QXB4Qlx_58: ;}
                    X60Qx_146 = nextRun_0_bufycwoyy1(w_2);
                    if (!(X60Qx_146)) break;}}
                ;
                XC2QXB4Qlx_56: ;}}
            goto XC2QXB4Qce_52;
            XC2QXB4Qcl_53: ;
            {
              {
                NI64 k_123 = IL64(0);
                NB8 X60Qx_147 = nextRun_0_bufycwoyy1(w_2);
                if  (X60Qx_147) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_123 = (*w_2).i_0;
                      NI64 j_123 = (*w_2).j_0;
                      NI64 si_123 = (*w_2).si_0;
                      NI64 sj_123 = (*w_2).sj_0;
                      NI64 last_123 = ((NI64)(k_123 + (*w_2).n_0));
                      if  (k_123 < last_123) {
                        while  (NIM_TRUE) {
                          {
                            answers_0[k_123] = (!(xs_8[i_123] == ys_8[j_123]));
                            i_123 = ((NI64)(i_123 + si_123));
                            j_123 = ((NI64)(j_123 + sj_123));
                            k_123 = ((NI64)(k_123 + IL64(1)));}
                          if (!(k_123 < last_123)) break;}}
                      ;
                      XC2QXB4Qlx_63: ;}
                    X60Qx_147 = nextRun_0_bufycwoyy1(w_2);
                    if (!(X60Qx_147)) break;}}
                ;
                XC2QXB4Qlx_61: ;}}
            XC2QXB4Qce_52: ;}
          XC2QXB4Qce_43: ;}
        XC2QXB4Qce_34: ;}}
    break;
    case IL64(10):
    case IL64(21):
    case IL64(12):
    {
      {
        ErrorCode_0_sysvq0asl X60QcanRaise_2 = checkWalk_0_bufycwoyy1((&(*w_2)), xlen_8, ylen_8, n_0);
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
            NI64 k_124 = IL64(0);
            NB8 X60Qx_148 = nextRun_0_bufycwoyy1(w_2);
            if  (X60Qx_148) {
              while  (NIM_TRUE) {
                {
                  NI64 i_124 = (*w_2).i_0;
                  NI64 j_124 = (*w_2).j_0;
                  NI64 si_124 = IL64(1);
                  NI64 sj_124 = IL64(1);
                  NI64 last_124 = ((NI64)(k_124 + (*w_2).n_0));
                  if  (k_124 < last_124) {
                    while  (NIM_TRUE) {
                      {
                        NB8 X60Qx_149 = either_0_kerwu16of(xs_8[i_124], ys_8[j_124]);
                        answers_0[k_124] = X60Qx_149;
                        i_124 = ((NI64)(i_124 + si_124));
                        j_124 = ((NI64)(j_124 + sj_124));
                        k_124 = ((NI64)(k_124 + IL64(1)));}
                      if (!(k_124 < last_124)) break;}}
                  ;
                  XC2QXB4Qlx_72: ;}
                X60Qx_148 = nextRun_0_bufycwoyy1(w_2);
                if (!(X60Qx_148)) break;}}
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
              NI64 k_125 = IL64(0);
              NB8 X60Qx_150 = nextRun_0_bufycwoyy1(w_2);
              if  (X60Qx_150) {
                while  (NIM_TRUE) {
                  {
                    NI64 i_125 = (*w_2).i_0;
                    NI64 j_125 = (*w_2).j_0;
                    NI64 si_125 = IL64(1);
                    NI64 sj_125 = IL64(0);
                    NI64 last_125 = ((NI64)(k_125 + (*w_2).n_0));
                    if  (k_125 < last_125) {
                      while  (NIM_TRUE) {
                        {
                          NB8 X60Qx_151 = either_0_kerwu16of(xs_8[i_125], ys_8[j_125]);
                          answers_0[k_125] = X60Qx_151;
                          i_125 = ((NI64)(i_125 + si_125));
                          j_125 = ((NI64)(j_125 + sj_125));
                          k_125 = ((NI64)(k_125 + IL64(1)));}
                        if (!(k_125 < last_125)) break;}}
                    ;
                    XC2QXB4Qlx_81: ;}
                  X60Qx_150 = nextRun_0_bufycwoyy1(w_2);
                  if (!(X60Qx_150)) break;}}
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
                NI64 k_126 = IL64(0);
                NB8 X60Qx_152 = nextRun_0_bufycwoyy1(w_2);
                if  (X60Qx_152) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_126 = (*w_2).i_0;
                      NI64 j_126 = (*w_2).j_0;
                      NI64 si_126 = IL64(0);
                      NI64 sj_126 = IL64(1);
                      NI64 last_126 = ((NI64)(k_126 + (*w_2).n_0));
                      if  (k_126 < last_126) {
                        while  (NIM_TRUE) {
                          {
                            NB8 X60Qx_153 = either_0_kerwu16of(xs_8[i_126], ys_8[j_126]);
                            answers_0[k_126] = X60Qx_153;
                            i_126 = ((NI64)(i_126 + si_126));
                            j_126 = ((NI64)(j_126 + sj_126));
                            k_126 = ((NI64)(k_126 + IL64(1)));}
                          if (!(k_126 < last_126)) break;}}
                      ;
                      XC2QXB4Qlx_90: ;}
                    X60Qx_152 = nextRun_0_bufycwoyy1(w_2);
                    if (!(X60Qx_152)) break;}}
                ;
                XC2QXB4Qlx_88: ;}}
            goto XC2QXB4Qce_84;
            XC2QXB4Qcl_85: ;
            {
              {
                NI64 k_127 = IL64(0);
                NB8 X60Qx_154 = nextRun_0_bufycwoyy1(w_2);
                if  (X60Qx_154) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_127 = (*w_2).i_0;
                      NI64 j_127 = (*w_2).j_0;
                      NI64 si_127 = (*w_2).si_0;
                      NI64 sj_127 = (*w_2).sj_0;
                      NI64 last_127 = ((NI64)(k_127 + (*w_2).n_0));
                      if  (k_127 < last_127) {
                        while  (NIM_TRUE) {
                          {
                            NB8 X60Qx_155 = either_0_kerwu16of(xs_8[i_127], ys_8[j_127]);
                            answers_0[k_127] = X60Qx_155;
                            i_127 = ((NI64)(i_127 + si_127));
                            j_127 = ((NI64)(j_127 + sj_127));
                            k_127 = ((NI64)(k_127 + IL64(1)));}
                          if (!(k_127 < last_127)) break;}}
                      ;
                      XC2QXB4Qlx_95: ;}
                    X60Qx_154 = nextRun_0_bufycwoyy1(w_2);
                    if (!(X60Qx_154)) break;}}
                ;
                XC2QXB4Qlx_93: ;}}
            XC2QXB4Qce_84: ;}
          XC2QXB4Qce_75: ;}
        XC2QXB4Qce_66: ;}}
    break;
    case IL64(6):
    {
      {
        ErrorCode_0_sysvq0asl X60QcanRaise_3 = checkWalk_0_bufycwoyy1((&(*w_2)), xlen_8, ylen_8, n_0);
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
            NI64 k_128 = IL64(0);
            NB8 X60Qx_156 = nextRun_0_bufycwoyy1(w_2);
            if  (X60Qx_156) {
              while  (NIM_TRUE) {
                {
                  NI64 i_128 = (*w_2).i_0;
                  NI64 j_128 = (*w_2).j_0;
                  NI64 si_128 = IL64(1);
                  NI64 sj_128 = IL64(1);
                  NI64 last_128 = ((NI64)(k_128 + (*w_2).n_0));
                  if  (k_128 < last_128) {
                    while  (NIM_TRUE) {
                      {
                        answers_0[k_128] = (xs_8[i_128] == ys_8[j_128]);
                        i_128 = ((NI64)(i_128 + si_128));
                        j_128 = ((NI64)(j_128 + sj_128));
                        k_128 = ((NI64)(k_128 + IL64(1)));}
                      if (!(k_128 < last_128)) break;}}
                  ;
                  XC2QXB4Qlx_104: ;}
                X60Qx_156 = nextRun_0_bufycwoyy1(w_2);
                if (!(X60Qx_156)) break;}}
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
              NI64 k_129 = IL64(0);
              NB8 X60Qx_157 = nextRun_0_bufycwoyy1(w_2);
              if  (X60Qx_157) {
                while  (NIM_TRUE) {
                  {
                    NI64 i_129 = (*w_2).i_0;
                    NI64 j_129 = (*w_2).j_0;
                    NI64 si_129 = IL64(1);
                    NI64 sj_129 = IL64(0);
                    NI64 last_129 = ((NI64)(k_129 + (*w_2).n_0));
                    if  (k_129 < last_129) {
                      while  (NIM_TRUE) {
                        {
                          answers_0[k_129] = (xs_8[i_129] == ys_8[j_129]);
                          i_129 = ((NI64)(i_129 + si_129));
                          j_129 = ((NI64)(j_129 + sj_129));
                          k_129 = ((NI64)(k_129 + IL64(1)));}
                        if (!(k_129 < last_129)) break;}}
                    ;
                    XC2QXB4Qlx_113: ;}
                  X60Qx_157 = nextRun_0_bufycwoyy1(w_2);
                  if (!(X60Qx_157)) break;}}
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
                NI64 k_130 = IL64(0);
                NB8 X60Qx_158 = nextRun_0_bufycwoyy1(w_2);
                if  (X60Qx_158) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_130 = (*w_2).i_0;
                      NI64 j_130 = (*w_2).j_0;
                      NI64 si_130 = IL64(0);
                      NI64 sj_130 = IL64(1);
                      NI64 last_130 = ((NI64)(k_130 + (*w_2).n_0));
                      if  (k_130 < last_130) {
                        while  (NIM_TRUE) {
                          {
                            answers_0[k_130] = (xs_8[i_130] == ys_8[j_130]);
                            i_130 = ((NI64)(i_130 + si_130));
                            j_130 = ((NI64)(j_130 + sj_130));
                            k_130 = ((NI64)(k_130 + IL64(1)));}
                          if (!(k_130 < last_130)) break;}}
                      ;
                      XC2QXB4Qlx_122: ;}
                    X60Qx_158 = nextRun_0_bufycwoyy1(w_2);
                    if (!(X60Qx_158)) break;}}
                ;
                XC2QXB4Qlx_120: ;}}
            goto XC2QXB4Qce_116;
            XC2QXB4Qcl_117: ;
            {
              {
                NI64 k_131 = IL64(0);
                NB8 X60Qx_159 = nextRun_0_bufycwoyy1(w_2);
                if  (X60Qx_159) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_131 = (*w_2).i_0;
                      NI64 j_131 = (*w_2).j_0;
                      NI64 si_131 = (*w_2).si_0;
                      NI64 sj_131 = (*w_2).sj_0;
                      NI64 last_131 = ((NI64)(k_131 + (*w_2).n_0));
                      if  (k_131 < last_131) {
                        while  (NIM_TRUE) {
                          {
                            answers_0[k_131] = (xs_8[i_131] == ys_8[j_131]);
                            i_131 = ((NI64)(i_131 + si_131));
                            j_131 = ((NI64)(j_131 + sj_131));
                            k_131 = ((NI64)(k_131 + IL64(1)));}
                          if (!(k_131 < last_131)) break;}}
                      ;
                      XC2QXB4Qlx_127: ;}
                    X60Qx_159 = nextRun_0_bufycwoyy1(w_2);
                    if (!(X60Qx_159)) break;}}
                ;
                XC2QXB4Qlx_125: ;}}
            XC2QXB4Qce_116: ;}
          XC2QXB4Qce_107: ;}
        XC2QXB4Qce_98: ;}}
    break;
    case IL64(7):
    {
      {
        ErrorCode_0_sysvq0asl X60QcanRaise_4 = checkWalk_0_bufycwoyy1((&(*w_2)), xlen_8, ylen_8, n_0);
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
            NI64 k_132 = IL64(0);
            NB8 X60Qx_160 = nextRun_0_bufycwoyy1(w_2);
            if  (X60Qx_160) {
              while  (NIM_TRUE) {
                {
                  NI64 i_132 = (*w_2).i_0;
                  NI64 j_132 = (*w_2).j_0;
                  NI64 si_132 = IL64(1);
                  NI64 sj_132 = IL64(1);
                  NI64 last_132 = ((NI64)(k_132 + (*w_2).n_0));
                  if  (k_132 < last_132) {
                    while  (NIM_TRUE) {
                      {
                        NB8 X60Qx_161 = both_0_kerwu16of((!xs_8[i_132]), ys_8[j_132]);
                        answers_0[k_132] = X60Qx_161;
                        i_132 = ((NI64)(i_132 + si_132));
                        j_132 = ((NI64)(j_132 + sj_132));
                        k_132 = ((NI64)(k_132 + IL64(1)));}
                      if (!(k_132 < last_132)) break;}}
                  ;
                  XC2QXB4Qlx_136: ;}
                X60Qx_160 = nextRun_0_bufycwoyy1(w_2);
                if (!(X60Qx_160)) break;}}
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
              NI64 k_133 = IL64(0);
              NB8 X60Qx_162 = nextRun_0_bufycwoyy1(w_2);
              if  (X60Qx_162) {
                while  (NIM_TRUE) {
                  {
                    NI64 i_133 = (*w_2).i_0;
                    NI64 j_133 = (*w_2).j_0;
                    NI64 si_133 = IL64(1);
                    NI64 sj_133 = IL64(0);
                    NI64 last_133 = ((NI64)(k_133 + (*w_2).n_0));
                    if  (k_133 < last_133) {
                      while  (NIM_TRUE) {
                        {
                          NB8 X60Qx_163 = both_0_kerwu16of((!xs_8[i_133]), ys_8[j_133]);
                          answers_0[k_133] = X60Qx_163;
                          i_133 = ((NI64)(i_133 + si_133));
                          j_133 = ((NI64)(j_133 + sj_133));
                          k_133 = ((NI64)(k_133 + IL64(1)));}
                        if (!(k_133 < last_133)) break;}}
                    ;
                    XC2QXB4Qlx_145: ;}
                  X60Qx_162 = nextRun_0_bufycwoyy1(w_2);
                  if (!(X60Qx_162)) break;}}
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
                NI64 k_134 = IL64(0);
                NB8 X60Qx_164 = nextRun_0_bufycwoyy1(w_2);
                if  (X60Qx_164) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_134 = (*w_2).i_0;
                      NI64 j_134 = (*w_2).j_0;
                      NI64 si_134 = IL64(0);
                      NI64 sj_134 = IL64(1);
                      NI64 last_134 = ((NI64)(k_134 + (*w_2).n_0));
                      if  (k_134 < last_134) {
                        while  (NIM_TRUE) {
                          {
                            NB8 X60Qx_165 = both_0_kerwu16of((!xs_8[i_134]), ys_8[j_134]);
                            answers_0[k_134] = X60Qx_165;
                            i_134 = ((NI64)(i_134 + si_134));
                            j_134 = ((NI64)(j_134 + sj_134));
                            k_134 = ((NI64)(k_134 + IL64(1)));}
                          if (!(k_134 < last_134)) break;}}
                      ;
                      XC2QXB4Qlx_154: ;}
                    X60Qx_164 = nextRun_0_bufycwoyy1(w_2);
                    if (!(X60Qx_164)) break;}}
                ;
                XC2QXB4Qlx_152: ;}}
            goto XC2QXB4Qce_148;
            XC2QXB4Qcl_149: ;
            {
              {
                NI64 k_135 = IL64(0);
                NB8 X60Qx_166 = nextRun_0_bufycwoyy1(w_2);
                if  (X60Qx_166) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_135 = (*w_2).i_0;
                      NI64 j_135 = (*w_2).j_0;
                      NI64 si_135 = (*w_2).si_0;
                      NI64 sj_135 = (*w_2).sj_0;
                      NI64 last_135 = ((NI64)(k_135 + (*w_2).n_0));
                      if  (k_135 < last_135) {
                        while  (NIM_TRUE) {
                          {
                            NB8 X60Qx_167 = both_0_kerwu16of((!xs_8[i_135]), ys_8[j_135]);
                            answers_0[k_135] = X60Qx_167;
                            i_135 = ((NI64)(i_135 + si_135));
                            j_135 = ((NI64)(j_135 + sj_135));
                            k_135 = ((NI64)(k_135 + IL64(1)));}
                          if (!(k_135 < last_135)) break;}}
                      ;
                      XC2QXB4Qlx_159: ;}
                    X60Qx_166 = nextRun_0_bufycwoyy1(w_2);
                    if (!(X60Qx_166)) break;}}
                ;
                XC2QXB4Qlx_157: ;}}
            XC2QXB4Qce_148: ;}
          XC2QXB4Qce_139: ;}
        XC2QXB4Qce_130: ;}}
    break;
    case IL64(8):
    {
      {
        ErrorCode_0_sysvq0asl X60QcanRaise_5 = checkWalk_0_bufycwoyy1((&(*w_2)), xlen_8, ylen_8, n_0);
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
            NI64 k_136 = IL64(0);
            NB8 X60Qx_168 = nextRun_0_bufycwoyy1(w_2);
            if  (X60Qx_168) {
              while  (NIM_TRUE) {
                {
                  NI64 i_136 = (*w_2).i_0;
                  NI64 j_136 = (*w_2).j_0;
                  NI64 si_136 = IL64(1);
                  NI64 sj_136 = IL64(1);
                  NI64 last_136 = ((NI64)(k_136 + (*w_2).n_0));
                  if  (k_136 < last_136) {
                    while  (NIM_TRUE) {
                      {
                        NB8 X60Qx_169 = either_0_kerwu16of((!xs_8[i_136]), ys_8[j_136]);
                        answers_0[k_136] = X60Qx_169;
                        i_136 = ((NI64)(i_136 + si_136));
                        j_136 = ((NI64)(j_136 + sj_136));
                        k_136 = ((NI64)(k_136 + IL64(1)));}
                      if (!(k_136 < last_136)) break;}}
                  ;
                  XC2QXB4Qlx_168: ;}
                X60Qx_168 = nextRun_0_bufycwoyy1(w_2);
                if (!(X60Qx_168)) break;}}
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
              NI64 k_137 = IL64(0);
              NB8 X60Qx_170 = nextRun_0_bufycwoyy1(w_2);
              if  (X60Qx_170) {
                while  (NIM_TRUE) {
                  {
                    NI64 i_137 = (*w_2).i_0;
                    NI64 j_137 = (*w_2).j_0;
                    NI64 si_137 = IL64(1);
                    NI64 sj_137 = IL64(0);
                    NI64 last_137 = ((NI64)(k_137 + (*w_2).n_0));
                    if  (k_137 < last_137) {
                      while  (NIM_TRUE) {
                        {
                          NB8 X60Qx_171 = either_0_kerwu16of((!xs_8[i_137]), ys_8[j_137]);
                          answers_0[k_137] = X60Qx_171;
                          i_137 = ((NI64)(i_137 + si_137));
                          j_137 = ((NI64)(j_137 + sj_137));
                          k_137 = ((NI64)(k_137 + IL64(1)));}
                        if (!(k_137 < last_137)) break;}}
                    ;
                    XC2QXB4Qlx_177: ;}
                  X60Qx_170 = nextRun_0_bufycwoyy1(w_2);
                  if (!(X60Qx_170)) break;}}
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
                NI64 k_138 = IL64(0);
                NB8 X60Qx_172 = nextRun_0_bufycwoyy1(w_2);
                if  (X60Qx_172) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_138 = (*w_2).i_0;
                      NI64 j_138 = (*w_2).j_0;
                      NI64 si_138 = IL64(0);
                      NI64 sj_138 = IL64(1);
                      NI64 last_138 = ((NI64)(k_138 + (*w_2).n_0));
                      if  (k_138 < last_138) {
                        while  (NIM_TRUE) {
                          {
                            NB8 X60Qx_173 = either_0_kerwu16of((!xs_8[i_138]), ys_8[j_138]);
                            answers_0[k_138] = X60Qx_173;
                            i_138 = ((NI64)(i_138 + si_138));
                            j_138 = ((NI64)(j_138 + sj_138));
                            k_138 = ((NI64)(k_138 + IL64(1)));}
                          if (!(k_138 < last_138)) break;}}
                      ;
                      XC2QXB4Qlx_186: ;}
                    X60Qx_172 = nextRun_0_bufycwoyy1(w_2);
                    if (!(X60Qx_172)) break;}}
                ;
                XC2QXB4Qlx_184: ;}}
            goto XC2QXB4Qce_180;
            XC2QXB4Qcl_181: ;
            {
              {
                NI64 k_139 = IL64(0);
                NB8 X60Qx_174 = nextRun_0_bufycwoyy1(w_2);
                if  (X60Qx_174) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_139 = (*w_2).i_0;
                      NI64 j_139 = (*w_2).j_0;
                      NI64 si_139 = (*w_2).si_0;
                      NI64 sj_139 = (*w_2).sj_0;
                      NI64 last_139 = ((NI64)(k_139 + (*w_2).n_0));
                      if  (k_139 < last_139) {
                        while  (NIM_TRUE) {
                          {
                            NB8 X60Qx_175 = either_0_kerwu16of((!xs_8[i_139]), ys_8[j_139]);
                            answers_0[k_139] = X60Qx_175;
                            i_139 = ((NI64)(i_139 + si_139));
                            j_139 = ((NI64)(j_139 + sj_139));
                            k_139 = ((NI64)(k_139 + IL64(1)));}
                          if (!(k_139 < last_139)) break;}}
                      ;
                      XC2QXB4Qlx_191: ;}
                    X60Qx_174 = nextRun_0_bufycwoyy1(w_2);
                    if (!(X60Qx_174)) break;}}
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
    break;}
  return IL64(0);}
ErrorCode_0_sysvq0asl floatComparison_0_comiqjmne(BinaryOp_0_opsouyxpu op_3, Walk_0_bufycwoyy1* w_3, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* x_3, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* y_3, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* o_3){
  NB8* answers_1;
  {
    {
      answers_1 = (*(&(*o_3).d_00.b_0)).first_0;
      returnLabelX60Qh_165: ;}}
  NI64 n_1;
  {
    {
      n_1 = (*(&(*o_3).d_00.b_0)).count_0;
      returnLabelX60Qh_168: ;}}
  switch ((*x_3).d_00.dtype_0){
    case IL64(9):
    {
      {
        NF32* xs_9;
        {
          {
            xs_9 = (*(&(*x_3).d_00.f32_0)).first_0;
            returnLabelX60Qh_171: ;}}
        NF32* ys_9;
        {
          {
            ys_9 = (*(&(*y_3).d_00.f32_0)).first_0;
            returnLabelX60Qh_174: ;}}
        NF32* orow_0;
        {
          {
            orow_0 = (*(&(*x_3).d_00.f32_0)).first_0;
            returnLabelX60Qh_177: ;}}
        NI64 xlen_9;
        {
          {
            xlen_9 = (*(&(*x_3).d_00.f32_0)).count_0;
            returnLabelX60Qh_180: ;}}
        NI64 ylen_9;
        {
          {
            ylen_9 = (*(&(*y_3).d_00.f32_0)).count_0;
            returnLabelX60Qh_183: ;}}
        NI64 olen_8;
        {
          {
            olen_8 = (*(&(*x_3).d_00.f32_0)).count_0;
            returnLabelX60Qh_186: ;}}
        if  (op_3 == IL64(6)) {
          {
            ErrorCode_0_sysvq0asl X60QcanRaise_0 = checkWalk_0_bufycwoyy1((&(*w_3)), xlen_9, ylen_9, n_1);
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
                NI64 k_140 = IL64(0);
                NB8 X60Qx_176 = nextRun_0_bufycwoyy1(w_3);
                if  (X60Qx_176) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_140 = (*w_3).i_0;
                      NI64 j_140 = (*w_3).j_0;
                      NI64 si_140 = IL64(1);
                      NI64 sj_140 = IL64(1);
                      NI64 last_140 = ((NI64)(k_140 + (*w_3).n_0));
                      if  (k_140 < last_140) {
                        while  (NIM_TRUE) {
                          {
                            answers_1[k_140] = (xs_9[i_140] == ys_9[j_140]);
                            i_140 = ((NI64)(i_140 + si_140));
                            j_140 = ((NI64)(j_140 + sj_140));
                            k_140 = ((NI64)(k_140 + IL64(1)));}
                          if (!(k_140 < last_140)) break;}}
                      ;
                      XC2QXB4Qlx_8: ;}
                    X60Qx_176 = nextRun_0_bufycwoyy1(w_3);
                    if (!(X60Qx_176)) break;}}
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
                  NI64 k_141 = IL64(0);
                  NB8 X60Qx_177 = nextRun_0_bufycwoyy1(w_3);
                  if  (X60Qx_177) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_141 = (*w_3).i_0;
                        NI64 j_141 = (*w_3).j_0;
                        NI64 si_141 = IL64(1);
                        NI64 sj_141 = IL64(0);
                        NI64 last_141 = ((NI64)(k_141 + (*w_3).n_0));
                        if  (k_141 < last_141) {
                          while  (NIM_TRUE) {
                            {
                              answers_1[k_141] = (xs_9[i_141] == ys_9[j_141]);
                              i_141 = ((NI64)(i_141 + si_141));
                              j_141 = ((NI64)(j_141 + sj_141));
                              k_141 = ((NI64)(k_141 + IL64(1)));}
                            if (!(k_141 < last_141)) break;}}
                        ;
                        XC2QXB4Qlx_17: ;}
                      X60Qx_177 = nextRun_0_bufycwoyy1(w_3);
                      if (!(X60Qx_177)) break;}}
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
                    NI64 k_142 = IL64(0);
                    NB8 X60Qx_178 = nextRun_0_bufycwoyy1(w_3);
                    if  (X60Qx_178) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_142 = (*w_3).i_0;
                          NI64 j_142 = (*w_3).j_0;
                          NI64 si_142 = IL64(0);
                          NI64 sj_142 = IL64(1);
                          NI64 last_142 = ((NI64)(k_142 + (*w_3).n_0));
                          if  (k_142 < last_142) {
                            while  (NIM_TRUE) {
                              {
                                answers_1[k_142] = (xs_9[i_142] == ys_9[j_142]);
                                i_142 = ((NI64)(i_142 + si_142));
                                j_142 = ((NI64)(j_142 + sj_142));
                                k_142 = ((NI64)(k_142 + IL64(1)));}
                              if (!(k_142 < last_142)) break;}}
                          ;
                          XC2QXB4Qlx_26: ;}
                        X60Qx_178 = nextRun_0_bufycwoyy1(w_3);
                        if (!(X60Qx_178)) break;}}
                    ;
                    XC2QXB4Qlx_24: ;}}
                goto XC2QXB4Qce_20;
                XC2QXB4Qcl_21: ;
                {
                  {
                    NI64 k_143 = IL64(0);
                    NB8 X60Qx_179 = nextRun_0_bufycwoyy1(w_3);
                    if  (X60Qx_179) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_143 = (*w_3).i_0;
                          NI64 j_143 = (*w_3).j_0;
                          NI64 si_143 = (*w_3).si_0;
                          NI64 sj_143 = (*w_3).sj_0;
                          NI64 last_143 = ((NI64)(k_143 + (*w_3).n_0));
                          if  (k_143 < last_143) {
                            while  (NIM_TRUE) {
                              {
                                answers_1[k_143] = (xs_9[i_143] == ys_9[j_143]);
                                i_143 = ((NI64)(i_143 + si_143));
                                j_143 = ((NI64)(j_143 + sj_143));
                                k_143 = ((NI64)(k_143 + IL64(1)));}
                              if (!(k_143 < last_143)) break;}}
                          ;
                          XC2QXB4Qlx_31: ;}
                        X60Qx_179 = nextRun_0_bufycwoyy1(w_3);
                        if (!(X60Qx_179)) break;}}
                    ;
                    XC2QXB4Qlx_29: ;}}
                XC2QXB4Qce_20: ;}
              XC2QXB4Qce_11: ;}
            XC2QXB4Qce_2: ;}}
        else {
          {
            if  (op_3 == IL64(7)) {
              {
                ErrorCode_0_sysvq0asl X60QcanRaise_1 = checkWalk_0_bufycwoyy1((&(*w_3)), xlen_9, ylen_9, n_1);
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
                    NI64 k_144 = IL64(0);
                    NB8 X60Qx_180 = nextRun_0_bufycwoyy1(w_3);
                    if  (X60Qx_180) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_144 = (*w_3).i_0;
                          NI64 j_144 = (*w_3).j_0;
                          NI64 si_144 = IL64(1);
                          NI64 sj_144 = IL64(1);
                          NI64 last_144 = ((NI64)(k_144 + (*w_3).n_0));
                          if  (k_144 < last_144) {
                            while  (NIM_TRUE) {
                              {
                                answers_1[k_144] = (xs_9[i_144] < ys_9[j_144]);
                                i_144 = ((NI64)(i_144 + si_144));
                                j_144 = ((NI64)(j_144 + sj_144));
                                k_144 = ((NI64)(k_144 + IL64(1)));}
                              if (!(k_144 < last_144)) break;}}
                          ;
                          XC2QXB4Qlx_40: ;}
                        X60Qx_180 = nextRun_0_bufycwoyy1(w_3);
                        if (!(X60Qx_180)) break;}}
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
                      NI64 k_145 = IL64(0);
                      NB8 X60Qx_181 = nextRun_0_bufycwoyy1(w_3);
                      if  (X60Qx_181) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_145 = (*w_3).i_0;
                            NI64 j_145 = (*w_3).j_0;
                            NI64 si_145 = IL64(1);
                            NI64 sj_145 = IL64(0);
                            NI64 last_145 = ((NI64)(k_145 + (*w_3).n_0));
                            if  (k_145 < last_145) {
                              while  (NIM_TRUE) {
                                {
                                  answers_1[k_145] = (xs_9[i_145] < ys_9[j_145]);
                                  i_145 = ((NI64)(i_145 + si_145));
                                  j_145 = ((NI64)(j_145 + sj_145));
                                  k_145 = ((NI64)(k_145 + IL64(1)));}
                                if (!(k_145 < last_145)) break;}}
                            ;
                            XC2QXB4Qlx_49: ;}
                          X60Qx_181 = nextRun_0_bufycwoyy1(w_3);
                          if (!(X60Qx_181)) break;}}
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
                        NI64 k_146 = IL64(0);
                        NB8 X60Qx_182 = nextRun_0_bufycwoyy1(w_3);
                        if  (X60Qx_182) {
                          while  (NIM_TRUE) {
                            {
                              NI64 i_146 = (*w_3).i_0;
                              NI64 j_146 = (*w_3).j_0;
                              NI64 si_146 = IL64(0);
                              NI64 sj_146 = IL64(1);
                              NI64 last_146 = ((NI64)(k_146 + (*w_3).n_0));
                              if  (k_146 < last_146) {
                                while  (NIM_TRUE) {
                                  {
                                    answers_1[k_146] = (xs_9[i_146] < ys_9[j_146]);
                                    i_146 = ((NI64)(i_146 + si_146));
                                    j_146 = ((NI64)(j_146 + sj_146));
                                    k_146 = ((NI64)(k_146 + IL64(1)));}
                                  if (!(k_146 < last_146)) break;}}
                              ;
                              XC2QXB4Qlx_58: ;}
                            X60Qx_182 = nextRun_0_bufycwoyy1(w_3);
                            if (!(X60Qx_182)) break;}}
                        ;
                        XC2QXB4Qlx_56: ;}}
                    goto XC2QXB4Qce_52;
                    XC2QXB4Qcl_53: ;
                    {
                      {
                        NI64 k_147 = IL64(0);
                        NB8 X60Qx_183 = nextRun_0_bufycwoyy1(w_3);
                        if  (X60Qx_183) {
                          while  (NIM_TRUE) {
                            {
                              NI64 i_147 = (*w_3).i_0;
                              NI64 j_147 = (*w_3).j_0;
                              NI64 si_147 = (*w_3).si_0;
                              NI64 sj_147 = (*w_3).sj_0;
                              NI64 last_147 = ((NI64)(k_147 + (*w_3).n_0));
                              if  (k_147 < last_147) {
                                while  (NIM_TRUE) {
                                  {
                                    answers_1[k_147] = (xs_9[i_147] < ys_9[j_147]);
                                    i_147 = ((NI64)(i_147 + si_147));
                                    j_147 = ((NI64)(j_147 + sj_147));
                                    k_147 = ((NI64)(k_147 + IL64(1)));}
                                  if (!(k_147 < last_147)) break;}}
                              ;
                              XC2QXB4Qlx_63: ;}
                            X60Qx_183 = nextRun_0_bufycwoyy1(w_3);
                            if (!(X60Qx_183)) break;}}
                        ;
                        XC2QXB4Qlx_61: ;}}
                    XC2QXB4Qce_52: ;}
                  XC2QXB4Qce_43: ;}
                XC2QXB4Qce_34: ;}}
            else {
              {
                ErrorCode_0_sysvq0asl X60QcanRaise_2 = checkWalk_0_bufycwoyy1((&(*w_3)), xlen_9, ylen_9, n_1);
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
                    NI64 k_148 = IL64(0);
                    NB8 X60Qx_184 = nextRun_0_bufycwoyy1(w_3);
                    if  (X60Qx_184) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_148 = (*w_3).i_0;
                          NI64 j_148 = (*w_3).j_0;
                          NI64 si_148 = IL64(1);
                          NI64 sj_148 = IL64(1);
                          NI64 last_148 = ((NI64)(k_148 + (*w_3).n_0));
                          if  (k_148 < last_148) {
                            while  (NIM_TRUE) {
                              {
                                answers_1[k_148] = (xs_9[i_148] <= ys_9[j_148]);
                                i_148 = ((NI64)(i_148 + si_148));
                                j_148 = ((NI64)(j_148 + sj_148));
                                k_148 = ((NI64)(k_148 + IL64(1)));}
                              if (!(k_148 < last_148)) break;}}
                          ;
                          XC2QXB4Qlx_72: ;}
                        X60Qx_184 = nextRun_0_bufycwoyy1(w_3);
                        if (!(X60Qx_184)) break;}}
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
                      NI64 k_149 = IL64(0);
                      NB8 X60Qx_185 = nextRun_0_bufycwoyy1(w_3);
                      if  (X60Qx_185) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_149 = (*w_3).i_0;
                            NI64 j_149 = (*w_3).j_0;
                            NI64 si_149 = IL64(1);
                            NI64 sj_149 = IL64(0);
                            NI64 last_149 = ((NI64)(k_149 + (*w_3).n_0));
                            if  (k_149 < last_149) {
                              while  (NIM_TRUE) {
                                {
                                  answers_1[k_149] = (xs_9[i_149] <= ys_9[j_149]);
                                  i_149 = ((NI64)(i_149 + si_149));
                                  j_149 = ((NI64)(j_149 + sj_149));
                                  k_149 = ((NI64)(k_149 + IL64(1)));}
                                if (!(k_149 < last_149)) break;}}
                            ;
                            XC2QXB4Qlx_81: ;}
                          X60Qx_185 = nextRun_0_bufycwoyy1(w_3);
                          if (!(X60Qx_185)) break;}}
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
                        NI64 k_150 = IL64(0);
                        NB8 X60Qx_186 = nextRun_0_bufycwoyy1(w_3);
                        if  (X60Qx_186) {
                          while  (NIM_TRUE) {
                            {
                              NI64 i_150 = (*w_3).i_0;
                              NI64 j_150 = (*w_3).j_0;
                              NI64 si_150 = IL64(0);
                              NI64 sj_150 = IL64(1);
                              NI64 last_150 = ((NI64)(k_150 + (*w_3).n_0));
                              if  (k_150 < last_150) {
                                while  (NIM_TRUE) {
                                  {
                                    answers_1[k_150] = (xs_9[i_150] <= ys_9[j_150]);
                                    i_150 = ((NI64)(i_150 + si_150));
                                    j_150 = ((NI64)(j_150 + sj_150));
                                    k_150 = ((NI64)(k_150 + IL64(1)));}
                                  if (!(k_150 < last_150)) break;}}
                              ;
                              XC2QXB4Qlx_90: ;}
                            X60Qx_186 = nextRun_0_bufycwoyy1(w_3);
                            if (!(X60Qx_186)) break;}}
                        ;
                        XC2QXB4Qlx_88: ;}}
                    goto XC2QXB4Qce_84;
                    XC2QXB4Qcl_85: ;
                    {
                      {
                        NI64 k_151 = IL64(0);
                        NB8 X60Qx_187 = nextRun_0_bufycwoyy1(w_3);
                        if  (X60Qx_187) {
                          while  (NIM_TRUE) {
                            {
                              NI64 i_151 = (*w_3).i_0;
                              NI64 j_151 = (*w_3).j_0;
                              NI64 si_151 = (*w_3).si_0;
                              NI64 sj_151 = (*w_3).sj_0;
                              NI64 last_151 = ((NI64)(k_151 + (*w_3).n_0));
                              if  (k_151 < last_151) {
                                while  (NIM_TRUE) {
                                  {
                                    answers_1[k_151] = (xs_9[i_151] <= ys_9[j_151]);
                                    i_151 = ((NI64)(i_151 + si_151));
                                    j_151 = ((NI64)(j_151 + sj_151));
                                    k_151 = ((NI64)(k_151 + IL64(1)));}
                                  if (!(k_151 < last_151)) break;}}
                              ;
                              XC2QXB4Qlx_95: ;}
                            X60Qx_187 = nextRun_0_bufycwoyy1(w_3);
                            if (!(X60Qx_187)) break;}}
                        ;
                        XC2QXB4Qlx_93: ;}}
                    XC2QXB4Qce_84: ;}
                  XC2QXB4Qce_75: ;}
                XC2QXB4Qce_66: ;}}
            ;}}
        ;}}
    break;
    case IL64(10):
    {
      {
        NF64* xs_10;
        {
          {
            xs_10 = (*(&(*x_3).d_00.f64_0)).first_0;
            returnLabelX60Qh_189: ;}}
        NF64* ys_10;
        {
          {
            ys_10 = (*(&(*y_3).d_00.f64_0)).first_0;
            returnLabelX60Qh_192: ;}}
        NF64* orow_1;
        {
          {
            orow_1 = (*(&(*x_3).d_00.f64_0)).first_0;
            returnLabelX60Qh_195: ;}}
        NI64 xlen_10;
        {
          {
            xlen_10 = (*(&(*x_3).d_00.f64_0)).count_0;
            returnLabelX60Qh_198: ;}}
        NI64 ylen_10;
        {
          {
            ylen_10 = (*(&(*y_3).d_00.f64_0)).count_0;
            returnLabelX60Qh_201: ;}}
        NI64 olen_9;
        {
          {
            olen_9 = (*(&(*x_3).d_00.f64_0)).count_0;
            returnLabelX60Qh_204: ;}}
        if  (op_3 == IL64(6)) {
          {
            ErrorCode_0_sysvq0asl X60QcanRaise_3 = checkWalk_0_bufycwoyy1((&(*w_3)), xlen_10, ylen_10, n_1);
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
                NI64 k_152 = IL64(0);
                NB8 X60Qx_188 = nextRun_0_bufycwoyy1(w_3);
                if  (X60Qx_188) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_152 = (*w_3).i_0;
                      NI64 j_152 = (*w_3).j_0;
                      NI64 si_152 = IL64(1);
                      NI64 sj_152 = IL64(1);
                      NI64 last_152 = ((NI64)(k_152 + (*w_3).n_0));
                      if  (k_152 < last_152) {
                        while  (NIM_TRUE) {
                          {
                            answers_1[k_152] = (xs_10[i_152] == ys_10[j_152]);
                            i_152 = ((NI64)(i_152 + si_152));
                            j_152 = ((NI64)(j_152 + sj_152));
                            k_152 = ((NI64)(k_152 + IL64(1)));}
                          if (!(k_152 < last_152)) break;}}
                      ;
                      XC2QXB4Qlx_104: ;}
                    X60Qx_188 = nextRun_0_bufycwoyy1(w_3);
                    if (!(X60Qx_188)) break;}}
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
                  NI64 k_153 = IL64(0);
                  NB8 X60Qx_189 = nextRun_0_bufycwoyy1(w_3);
                  if  (X60Qx_189) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_153 = (*w_3).i_0;
                        NI64 j_153 = (*w_3).j_0;
                        NI64 si_153 = IL64(1);
                        NI64 sj_153 = IL64(0);
                        NI64 last_153 = ((NI64)(k_153 + (*w_3).n_0));
                        if  (k_153 < last_153) {
                          while  (NIM_TRUE) {
                            {
                              answers_1[k_153] = (xs_10[i_153] == ys_10[j_153]);
                              i_153 = ((NI64)(i_153 + si_153));
                              j_153 = ((NI64)(j_153 + sj_153));
                              k_153 = ((NI64)(k_153 + IL64(1)));}
                            if (!(k_153 < last_153)) break;}}
                        ;
                        XC2QXB4Qlx_113: ;}
                      X60Qx_189 = nextRun_0_bufycwoyy1(w_3);
                      if (!(X60Qx_189)) break;}}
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
                    NI64 k_154 = IL64(0);
                    NB8 X60Qx_190 = nextRun_0_bufycwoyy1(w_3);
                    if  (X60Qx_190) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_154 = (*w_3).i_0;
                          NI64 j_154 = (*w_3).j_0;
                          NI64 si_154 = IL64(0);
                          NI64 sj_154 = IL64(1);
                          NI64 last_154 = ((NI64)(k_154 + (*w_3).n_0));
                          if  (k_154 < last_154) {
                            while  (NIM_TRUE) {
                              {
                                answers_1[k_154] = (xs_10[i_154] == ys_10[j_154]);
                                i_154 = ((NI64)(i_154 + si_154));
                                j_154 = ((NI64)(j_154 + sj_154));
                                k_154 = ((NI64)(k_154 + IL64(1)));}
                              if (!(k_154 < last_154)) break;}}
                          ;
                          XC2QXB4Qlx_122: ;}
                        X60Qx_190 = nextRun_0_bufycwoyy1(w_3);
                        if (!(X60Qx_190)) break;}}
                    ;
                    XC2QXB4Qlx_120: ;}}
                goto XC2QXB4Qce_116;
                XC2QXB4Qcl_117: ;
                {
                  {
                    NI64 k_155 = IL64(0);
                    NB8 X60Qx_191 = nextRun_0_bufycwoyy1(w_3);
                    if  (X60Qx_191) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_155 = (*w_3).i_0;
                          NI64 j_155 = (*w_3).j_0;
                          NI64 si_155 = (*w_3).si_0;
                          NI64 sj_155 = (*w_3).sj_0;
                          NI64 last_155 = ((NI64)(k_155 + (*w_3).n_0));
                          if  (k_155 < last_155) {
                            while  (NIM_TRUE) {
                              {
                                answers_1[k_155] = (xs_10[i_155] == ys_10[j_155]);
                                i_155 = ((NI64)(i_155 + si_155));
                                j_155 = ((NI64)(j_155 + sj_155));
                                k_155 = ((NI64)(k_155 + IL64(1)));}
                              if (!(k_155 < last_155)) break;}}
                          ;
                          XC2QXB4Qlx_127: ;}
                        X60Qx_191 = nextRun_0_bufycwoyy1(w_3);
                        if (!(X60Qx_191)) break;}}
                    ;
                    XC2QXB4Qlx_125: ;}}
                XC2QXB4Qce_116: ;}
              XC2QXB4Qce_107: ;}
            XC2QXB4Qce_98: ;}}
        else {
          {
            if  (op_3 == IL64(7)) {
              {
                ErrorCode_0_sysvq0asl X60QcanRaise_4 = checkWalk_0_bufycwoyy1((&(*w_3)), xlen_10, ylen_10, n_1);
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
                    NI64 k_156 = IL64(0);
                    NB8 X60Qx_192 = nextRun_0_bufycwoyy1(w_3);
                    if  (X60Qx_192) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_156 = (*w_3).i_0;
                          NI64 j_156 = (*w_3).j_0;
                          NI64 si_156 = IL64(1);
                          NI64 sj_156 = IL64(1);
                          NI64 last_156 = ((NI64)(k_156 + (*w_3).n_0));
                          if  (k_156 < last_156) {
                            while  (NIM_TRUE) {
                              {
                                answers_1[k_156] = (xs_10[i_156] < ys_10[j_156]);
                                i_156 = ((NI64)(i_156 + si_156));
                                j_156 = ((NI64)(j_156 + sj_156));
                                k_156 = ((NI64)(k_156 + IL64(1)));}
                              if (!(k_156 < last_156)) break;}}
                          ;
                          XC2QXB4Qlx_136: ;}
                        X60Qx_192 = nextRun_0_bufycwoyy1(w_3);
                        if (!(X60Qx_192)) break;}}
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
                      NI64 k_157 = IL64(0);
                      NB8 X60Qx_193 = nextRun_0_bufycwoyy1(w_3);
                      if  (X60Qx_193) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_157 = (*w_3).i_0;
                            NI64 j_157 = (*w_3).j_0;
                            NI64 si_157 = IL64(1);
                            NI64 sj_157 = IL64(0);
                            NI64 last_157 = ((NI64)(k_157 + (*w_3).n_0));
                            if  (k_157 < last_157) {
                              while  (NIM_TRUE) {
                                {
                                  answers_1[k_157] = (xs_10[i_157] < ys_10[j_157]);
                                  i_157 = ((NI64)(i_157 + si_157));
                                  j_157 = ((NI64)(j_157 + sj_157));
                                  k_157 = ((NI64)(k_157 + IL64(1)));}
                                if (!(k_157 < last_157)) break;}}
                            ;
                            XC2QXB4Qlx_145: ;}
                          X60Qx_193 = nextRun_0_bufycwoyy1(w_3);
                          if (!(X60Qx_193)) break;}}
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
                        NI64 k_158 = IL64(0);
                        NB8 X60Qx_194 = nextRun_0_bufycwoyy1(w_3);
                        if  (X60Qx_194) {
                          while  (NIM_TRUE) {
                            {
                              NI64 i_158 = (*w_3).i_0;
                              NI64 j_158 = (*w_3).j_0;
                              NI64 si_158 = IL64(0);
                              NI64 sj_158 = IL64(1);
                              NI64 last_158 = ((NI64)(k_158 + (*w_3).n_0));
                              if  (k_158 < last_158) {
                                while  (NIM_TRUE) {
                                  {
                                    answers_1[k_158] = (xs_10[i_158] < ys_10[j_158]);
                                    i_158 = ((NI64)(i_158 + si_158));
                                    j_158 = ((NI64)(j_158 + sj_158));
                                    k_158 = ((NI64)(k_158 + IL64(1)));}
                                  if (!(k_158 < last_158)) break;}}
                              ;
                              XC2QXB4Qlx_154: ;}
                            X60Qx_194 = nextRun_0_bufycwoyy1(w_3);
                            if (!(X60Qx_194)) break;}}
                        ;
                        XC2QXB4Qlx_152: ;}}
                    goto XC2QXB4Qce_148;
                    XC2QXB4Qcl_149: ;
                    {
                      {
                        NI64 k_159 = IL64(0);
                        NB8 X60Qx_195 = nextRun_0_bufycwoyy1(w_3);
                        if  (X60Qx_195) {
                          while  (NIM_TRUE) {
                            {
                              NI64 i_159 = (*w_3).i_0;
                              NI64 j_159 = (*w_3).j_0;
                              NI64 si_159 = (*w_3).si_0;
                              NI64 sj_159 = (*w_3).sj_0;
                              NI64 last_159 = ((NI64)(k_159 + (*w_3).n_0));
                              if  (k_159 < last_159) {
                                while  (NIM_TRUE) {
                                  {
                                    answers_1[k_159] = (xs_10[i_159] < ys_10[j_159]);
                                    i_159 = ((NI64)(i_159 + si_159));
                                    j_159 = ((NI64)(j_159 + sj_159));
                                    k_159 = ((NI64)(k_159 + IL64(1)));}
                                  if (!(k_159 < last_159)) break;}}
                              ;
                              XC2QXB4Qlx_159: ;}
                            X60Qx_195 = nextRun_0_bufycwoyy1(w_3);
                            if (!(X60Qx_195)) break;}}
                        ;
                        XC2QXB4Qlx_157: ;}}
                    XC2QXB4Qce_148: ;}
                  XC2QXB4Qce_139: ;}
                XC2QXB4Qce_130: ;}}
            else {
              {
                ErrorCode_0_sysvq0asl X60QcanRaise_5 = checkWalk_0_bufycwoyy1((&(*w_3)), xlen_10, ylen_10, n_1);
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
                    NI64 k_160 = IL64(0);
                    NB8 X60Qx_196 = nextRun_0_bufycwoyy1(w_3);
                    if  (X60Qx_196) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_160 = (*w_3).i_0;
                          NI64 j_160 = (*w_3).j_0;
                          NI64 si_160 = IL64(1);
                          NI64 sj_160 = IL64(1);
                          NI64 last_160 = ((NI64)(k_160 + (*w_3).n_0));
                          if  (k_160 < last_160) {
                            while  (NIM_TRUE) {
                              {
                                answers_1[k_160] = (xs_10[i_160] <= ys_10[j_160]);
                                i_160 = ((NI64)(i_160 + si_160));
                                j_160 = ((NI64)(j_160 + sj_160));
                                k_160 = ((NI64)(k_160 + IL64(1)));}
                              if (!(k_160 < last_160)) break;}}
                          ;
                          XC2QXB4Qlx_168: ;}
                        X60Qx_196 = nextRun_0_bufycwoyy1(w_3);
                        if (!(X60Qx_196)) break;}}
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
                      NI64 k_161 = IL64(0);
                      NB8 X60Qx_197 = nextRun_0_bufycwoyy1(w_3);
                      if  (X60Qx_197) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_161 = (*w_3).i_0;
                            NI64 j_161 = (*w_3).j_0;
                            NI64 si_161 = IL64(1);
                            NI64 sj_161 = IL64(0);
                            NI64 last_161 = ((NI64)(k_161 + (*w_3).n_0));
                            if  (k_161 < last_161) {
                              while  (NIM_TRUE) {
                                {
                                  answers_1[k_161] = (xs_10[i_161] <= ys_10[j_161]);
                                  i_161 = ((NI64)(i_161 + si_161));
                                  j_161 = ((NI64)(j_161 + sj_161));
                                  k_161 = ((NI64)(k_161 + IL64(1)));}
                                if (!(k_161 < last_161)) break;}}
                            ;
                            XC2QXB4Qlx_177: ;}
                          X60Qx_197 = nextRun_0_bufycwoyy1(w_3);
                          if (!(X60Qx_197)) break;}}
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
                        NI64 k_162 = IL64(0);
                        NB8 X60Qx_198 = nextRun_0_bufycwoyy1(w_3);
                        if  (X60Qx_198) {
                          while  (NIM_TRUE) {
                            {
                              NI64 i_162 = (*w_3).i_0;
                              NI64 j_162 = (*w_3).j_0;
                              NI64 si_162 = IL64(0);
                              NI64 sj_162 = IL64(1);
                              NI64 last_162 = ((NI64)(k_162 + (*w_3).n_0));
                              if  (k_162 < last_162) {
                                while  (NIM_TRUE) {
                                  {
                                    answers_1[k_162] = (xs_10[i_162] <= ys_10[j_162]);
                                    i_162 = ((NI64)(i_162 + si_162));
                                    j_162 = ((NI64)(j_162 + sj_162));
                                    k_162 = ((NI64)(k_162 + IL64(1)));}
                                  if (!(k_162 < last_162)) break;}}
                              ;
                              XC2QXB4Qlx_186: ;}
                            X60Qx_198 = nextRun_0_bufycwoyy1(w_3);
                            if (!(X60Qx_198)) break;}}
                        ;
                        XC2QXB4Qlx_184: ;}}
                    goto XC2QXB4Qce_180;
                    XC2QXB4Qcl_181: ;
                    {
                      {
                        NI64 k_163 = IL64(0);
                        NB8 X60Qx_199 = nextRun_0_bufycwoyy1(w_3);
                        if  (X60Qx_199) {
                          while  (NIM_TRUE) {
                            {
                              NI64 i_163 = (*w_3).i_0;
                              NI64 j_163 = (*w_3).j_0;
                              NI64 si_163 = (*w_3).si_0;
                              NI64 sj_163 = (*w_3).sj_0;
                              NI64 last_163 = ((NI64)(k_163 + (*w_3).n_0));
                              if  (k_163 < last_163) {
                                while  (NIM_TRUE) {
                                  {
                                    answers_1[k_163] = (xs_10[i_163] <= ys_10[j_163]);
                                    i_163 = ((NI64)(i_163 + si_163));
                                    j_163 = ((NI64)(j_163 + sj_163));
                                    k_163 = ((NI64)(k_163 + IL64(1)));}
                                  if (!(k_163 < last_163)) break;}}
                              ;
                              XC2QXB4Qlx_191: ;}
                            X60Qx_199 = nextRun_0_bufycwoyy1(w_3);
                            if (!(X60Qx_199)) break;}}
                        ;
                        XC2QXB4Qlx_189: ;}}
                    XC2QXB4Qce_180: ;}
                  XC2QXB4Qce_171: ;}
                XC2QXB4Qce_162: ;}}
            ;}}
        ;}}
    break;
    default:
    {
      {
        }}
    break;}
  return IL64(0);}
ErrorCode_0_sysvq0asl signedComparison_0_comiqjmne(BinaryOp_0_opsouyxpu op_4, Walk_0_bufycwoyy1* w_4, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* x_4, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* y_4, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* o_4){
  NB8* answers_2;
  {
    {
      answers_2 = (*(&(*o_4).d_00.b_0)).first_0;
      returnLabelX60Qh_207: ;}}
  NI64 n_2;
  {
    {
      n_2 = (*(&(*o_4).d_00.b_0)).count_0;
      returnLabelX60Qh_210: ;}}
  switch ((*x_4).d_00.dtype_0){
    case IL64(1):
    {
      {
        NI8* xs_11;
        {
          {
            xs_11 = (*(&(*x_4).d_00.i8_0)).first_0;
            returnLabelX60Qh_213: ;}}
        NI8* ys_11;
        {
          {
            ys_11 = (*(&(*y_4).d_00.i8_0)).first_0;
            returnLabelX60Qh_216: ;}}
        NI8* os_8;
        {
          {
            os_8 = (*(&(*x_4).d_00.i8_0)).first_0;
            returnLabelX60Qh_219: ;}}
        NI64 xlen_11;
        {
          {
            xlen_11 = (*(&(*x_4).d_00.i8_0)).count_0;
            returnLabelX60Qh_222: ;}}
        NI64 ylen_11;
        {
          {
            ylen_11 = (*(&(*y_4).d_00.i8_0)).count_0;
            returnLabelX60Qh_225: ;}}
        NI64 olen_10;
        {
          {
            olen_10 = (*(&(*x_4).d_00.i8_0)).count_0;
            returnLabelX60Qh_228: ;}}
        if  (op_4 == IL64(6)) {
          {
            ErrorCode_0_sysvq0asl X60QcanRaise_0 = checkWalk_0_bufycwoyy1((&(*w_4)), xlen_11, ylen_11, n_2);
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
                NI64 k_164 = IL64(0);
                NB8 X60Qx_200 = nextRun_0_bufycwoyy1(w_4);
                if  (X60Qx_200) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_164 = (*w_4).i_0;
                      NI64 j_164 = (*w_4).j_0;
                      NI64 si_164 = IL64(1);
                      NI64 sj_164 = IL64(1);
                      NI64 last_164 = ((NI64)(k_164 + (*w_4).n_0));
                      if  (k_164 < last_164) {
                        while  (NIM_TRUE) {
                          {
                            answers_2[k_164] = (xs_11[i_164] == ys_11[j_164]);
                            i_164 = ((NI64)(i_164 + si_164));
                            j_164 = ((NI64)(j_164 + sj_164));
                            k_164 = ((NI64)(k_164 + IL64(1)));}
                          if (!(k_164 < last_164)) break;}}
                      ;
                      XC2QXB4Qlx_8: ;}
                    X60Qx_200 = nextRun_0_bufycwoyy1(w_4);
                    if (!(X60Qx_200)) break;}}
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
                  NI64 k_165 = IL64(0);
                  NB8 X60Qx_201 = nextRun_0_bufycwoyy1(w_4);
                  if  (X60Qx_201) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_165 = (*w_4).i_0;
                        NI64 j_165 = (*w_4).j_0;
                        NI64 si_165 = IL64(1);
                        NI64 sj_165 = IL64(0);
                        NI64 last_165 = ((NI64)(k_165 + (*w_4).n_0));
                        if  (k_165 < last_165) {
                          while  (NIM_TRUE) {
                            {
                              answers_2[k_165] = (xs_11[i_165] == ys_11[j_165]);
                              i_165 = ((NI64)(i_165 + si_165));
                              j_165 = ((NI64)(j_165 + sj_165));
                              k_165 = ((NI64)(k_165 + IL64(1)));}
                            if (!(k_165 < last_165)) break;}}
                        ;
                        XC2QXB4Qlx_17: ;}
                      X60Qx_201 = nextRun_0_bufycwoyy1(w_4);
                      if (!(X60Qx_201)) break;}}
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
                    NI64 k_166 = IL64(0);
                    NB8 X60Qx_202 = nextRun_0_bufycwoyy1(w_4);
                    if  (X60Qx_202) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_166 = (*w_4).i_0;
                          NI64 j_166 = (*w_4).j_0;
                          NI64 si_166 = IL64(0);
                          NI64 sj_166 = IL64(1);
                          NI64 last_166 = ((NI64)(k_166 + (*w_4).n_0));
                          if  (k_166 < last_166) {
                            while  (NIM_TRUE) {
                              {
                                answers_2[k_166] = (xs_11[i_166] == ys_11[j_166]);
                                i_166 = ((NI64)(i_166 + si_166));
                                j_166 = ((NI64)(j_166 + sj_166));
                                k_166 = ((NI64)(k_166 + IL64(1)));}
                              if (!(k_166 < last_166)) break;}}
                          ;
                          XC2QXB4Qlx_26: ;}
                        X60Qx_202 = nextRun_0_bufycwoyy1(w_4);
                        if (!(X60Qx_202)) break;}}
                    ;
                    XC2QXB4Qlx_24: ;}}
                goto XC2QXB4Qce_20;
                XC2QXB4Qcl_21: ;
                {
                  {
                    NI64 k_167 = IL64(0);
                    NB8 X60Qx_203 = nextRun_0_bufycwoyy1(w_4);
                    if  (X60Qx_203) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_167 = (*w_4).i_0;
                          NI64 j_167 = (*w_4).j_0;
                          NI64 si_167 = (*w_4).si_0;
                          NI64 sj_167 = (*w_4).sj_0;
                          NI64 last_167 = ((NI64)(k_167 + (*w_4).n_0));
                          if  (k_167 < last_167) {
                            while  (NIM_TRUE) {
                              {
                                answers_2[k_167] = (xs_11[i_167] == ys_11[j_167]);
                                i_167 = ((NI64)(i_167 + si_167));
                                j_167 = ((NI64)(j_167 + sj_167));
                                k_167 = ((NI64)(k_167 + IL64(1)));}
                              if (!(k_167 < last_167)) break;}}
                          ;
                          XC2QXB4Qlx_31: ;}
                        X60Qx_203 = nextRun_0_bufycwoyy1(w_4);
                        if (!(X60Qx_203)) break;}}
                    ;
                    XC2QXB4Qlx_29: ;}}
                XC2QXB4Qce_20: ;}
              XC2QXB4Qce_11: ;}
            XC2QXB4Qce_2: ;}}
        else {
          {
            if  (op_4 == IL64(7)) {
              {
                ErrorCode_0_sysvq0asl X60QcanRaise_1 = checkWalk_0_bufycwoyy1((&(*w_4)), xlen_11, ylen_11, n_2);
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
                    NI64 k_168 = IL64(0);
                    NB8 X60Qx_204 = nextRun_0_bufycwoyy1(w_4);
                    if  (X60Qx_204) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_168 = (*w_4).i_0;
                          NI64 j_168 = (*w_4).j_0;
                          NI64 si_168 = IL64(1);
                          NI64 sj_168 = IL64(1);
                          NI64 last_168 = ((NI64)(k_168 + (*w_4).n_0));
                          if  (k_168 < last_168) {
                            while  (NIM_TRUE) {
                              {
                                answers_2[k_168] = (xs_11[i_168] < ys_11[j_168]);
                                i_168 = ((NI64)(i_168 + si_168));
                                j_168 = ((NI64)(j_168 + sj_168));
                                k_168 = ((NI64)(k_168 + IL64(1)));}
                              if (!(k_168 < last_168)) break;}}
                          ;
                          XC2QXB4Qlx_40: ;}
                        X60Qx_204 = nextRun_0_bufycwoyy1(w_4);
                        if (!(X60Qx_204)) break;}}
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
                      NI64 k_169 = IL64(0);
                      NB8 X60Qx_205 = nextRun_0_bufycwoyy1(w_4);
                      if  (X60Qx_205) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_169 = (*w_4).i_0;
                            NI64 j_169 = (*w_4).j_0;
                            NI64 si_169 = IL64(1);
                            NI64 sj_169 = IL64(0);
                            NI64 last_169 = ((NI64)(k_169 + (*w_4).n_0));
                            if  (k_169 < last_169) {
                              while  (NIM_TRUE) {
                                {
                                  answers_2[k_169] = (xs_11[i_169] < ys_11[j_169]);
                                  i_169 = ((NI64)(i_169 + si_169));
                                  j_169 = ((NI64)(j_169 + sj_169));
                                  k_169 = ((NI64)(k_169 + IL64(1)));}
                                if (!(k_169 < last_169)) break;}}
                            ;
                            XC2QXB4Qlx_49: ;}
                          X60Qx_205 = nextRun_0_bufycwoyy1(w_4);
                          if (!(X60Qx_205)) break;}}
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
                        NI64 k_170 = IL64(0);
                        NB8 X60Qx_206 = nextRun_0_bufycwoyy1(w_4);
                        if  (X60Qx_206) {
                          while  (NIM_TRUE) {
                            {
                              NI64 i_170 = (*w_4).i_0;
                              NI64 j_170 = (*w_4).j_0;
                              NI64 si_170 = IL64(0);
                              NI64 sj_170 = IL64(1);
                              NI64 last_170 = ((NI64)(k_170 + (*w_4).n_0));
                              if  (k_170 < last_170) {
                                while  (NIM_TRUE) {
                                  {
                                    answers_2[k_170] = (xs_11[i_170] < ys_11[j_170]);
                                    i_170 = ((NI64)(i_170 + si_170));
                                    j_170 = ((NI64)(j_170 + sj_170));
                                    k_170 = ((NI64)(k_170 + IL64(1)));}
                                  if (!(k_170 < last_170)) break;}}
                              ;
                              XC2QXB4Qlx_58: ;}
                            X60Qx_206 = nextRun_0_bufycwoyy1(w_4);
                            if (!(X60Qx_206)) break;}}
                        ;
                        XC2QXB4Qlx_56: ;}}
                    goto XC2QXB4Qce_52;
                    XC2QXB4Qcl_53: ;
                    {
                      {
                        NI64 k_171 = IL64(0);
                        NB8 X60Qx_207 = nextRun_0_bufycwoyy1(w_4);
                        if  (X60Qx_207) {
                          while  (NIM_TRUE) {
                            {
                              NI64 i_171 = (*w_4).i_0;
                              NI64 j_171 = (*w_4).j_0;
                              NI64 si_171 = (*w_4).si_0;
                              NI64 sj_171 = (*w_4).sj_0;
                              NI64 last_171 = ((NI64)(k_171 + (*w_4).n_0));
                              if  (k_171 < last_171) {
                                while  (NIM_TRUE) {
                                  {
                                    answers_2[k_171] = (xs_11[i_171] < ys_11[j_171]);
                                    i_171 = ((NI64)(i_171 + si_171));
                                    j_171 = ((NI64)(j_171 + sj_171));
                                    k_171 = ((NI64)(k_171 + IL64(1)));}
                                  if (!(k_171 < last_171)) break;}}
                              ;
                              XC2QXB4Qlx_63: ;}
                            X60Qx_207 = nextRun_0_bufycwoyy1(w_4);
                            if (!(X60Qx_207)) break;}}
                        ;
                        XC2QXB4Qlx_61: ;}}
                    XC2QXB4Qce_52: ;}
                  XC2QXB4Qce_43: ;}
                XC2QXB4Qce_34: ;}}
            else {
              {
                ErrorCode_0_sysvq0asl X60QcanRaise_2 = checkWalk_0_bufycwoyy1((&(*w_4)), xlen_11, ylen_11, n_2);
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
                    NI64 k_172 = IL64(0);
                    NB8 X60Qx_208 = nextRun_0_bufycwoyy1(w_4);
                    if  (X60Qx_208) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_172 = (*w_4).i_0;
                          NI64 j_172 = (*w_4).j_0;
                          NI64 si_172 = IL64(1);
                          NI64 sj_172 = IL64(1);
                          NI64 last_172 = ((NI64)(k_172 + (*w_4).n_0));
                          if  (k_172 < last_172) {
                            while  (NIM_TRUE) {
                              {
                                answers_2[k_172] = (xs_11[i_172] <= ys_11[j_172]);
                                i_172 = ((NI64)(i_172 + si_172));
                                j_172 = ((NI64)(j_172 + sj_172));
                                k_172 = ((NI64)(k_172 + IL64(1)));}
                              if (!(k_172 < last_172)) break;}}
                          ;
                          XC2QXB4Qlx_72: ;}
                        X60Qx_208 = nextRun_0_bufycwoyy1(w_4);
                        if (!(X60Qx_208)) break;}}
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
                      NI64 k_173 = IL64(0);
                      NB8 X60Qx_209 = nextRun_0_bufycwoyy1(w_4);
                      if  (X60Qx_209) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_173 = (*w_4).i_0;
                            NI64 j_173 = (*w_4).j_0;
                            NI64 si_173 = IL64(1);
                            NI64 sj_173 = IL64(0);
                            NI64 last_173 = ((NI64)(k_173 + (*w_4).n_0));
                            if  (k_173 < last_173) {
                              while  (NIM_TRUE) {
                                {
                                  answers_2[k_173] = (xs_11[i_173] <= ys_11[j_173]);
                                  i_173 = ((NI64)(i_173 + si_173));
                                  j_173 = ((NI64)(j_173 + sj_173));
                                  k_173 = ((NI64)(k_173 + IL64(1)));}
                                if (!(k_173 < last_173)) break;}}
                            ;
                            XC2QXB4Qlx_81: ;}
                          X60Qx_209 = nextRun_0_bufycwoyy1(w_4);
                          if (!(X60Qx_209)) break;}}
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
                        NI64 k_174 = IL64(0);
                        NB8 X60Qx_210 = nextRun_0_bufycwoyy1(w_4);
                        if  (X60Qx_210) {
                          while  (NIM_TRUE) {
                            {
                              NI64 i_174 = (*w_4).i_0;
                              NI64 j_174 = (*w_4).j_0;
                              NI64 si_174 = IL64(0);
                              NI64 sj_174 = IL64(1);
                              NI64 last_174 = ((NI64)(k_174 + (*w_4).n_0));
                              if  (k_174 < last_174) {
                                while  (NIM_TRUE) {
                                  {
                                    answers_2[k_174] = (xs_11[i_174] <= ys_11[j_174]);
                                    i_174 = ((NI64)(i_174 + si_174));
                                    j_174 = ((NI64)(j_174 + sj_174));
                                    k_174 = ((NI64)(k_174 + IL64(1)));}
                                  if (!(k_174 < last_174)) break;}}
                              ;
                              XC2QXB4Qlx_90: ;}
                            X60Qx_210 = nextRun_0_bufycwoyy1(w_4);
                            if (!(X60Qx_210)) break;}}
                        ;
                        XC2QXB4Qlx_88: ;}}
                    goto XC2QXB4Qce_84;
                    XC2QXB4Qcl_85: ;
                    {
                      {
                        NI64 k_175 = IL64(0);
                        NB8 X60Qx_211 = nextRun_0_bufycwoyy1(w_4);
                        if  (X60Qx_211) {
                          while  (NIM_TRUE) {
                            {
                              NI64 i_175 = (*w_4).i_0;
                              NI64 j_175 = (*w_4).j_0;
                              NI64 si_175 = (*w_4).si_0;
                              NI64 sj_175 = (*w_4).sj_0;
                              NI64 last_175 = ((NI64)(k_175 + (*w_4).n_0));
                              if  (k_175 < last_175) {
                                while  (NIM_TRUE) {
                                  {
                                    answers_2[k_175] = (xs_11[i_175] <= ys_11[j_175]);
                                    i_175 = ((NI64)(i_175 + si_175));
                                    j_175 = ((NI64)(j_175 + sj_175));
                                    k_175 = ((NI64)(k_175 + IL64(1)));}
                                  if (!(k_175 < last_175)) break;}}
                              ;
                              XC2QXB4Qlx_95: ;}
                            X60Qx_211 = nextRun_0_bufycwoyy1(w_4);
                            if (!(X60Qx_211)) break;}}
                        ;
                        XC2QXB4Qlx_93: ;}}
                    XC2QXB4Qce_84: ;}
                  XC2QXB4Qce_75: ;}
                XC2QXB4Qce_66: ;}}
            ;}}
        ;}}
    break;
    case IL64(2):
    {
      {
        NI16* xs_12;
        {
          {
            xs_12 = (*(&(*x_4).d_00.i16_0)).first_0;
            returnLabelX60Qh_231: ;}}
        NI16* ys_12;
        {
          {
            ys_12 = (*(&(*y_4).d_00.i16_0)).first_0;
            returnLabelX60Qh_234: ;}}
        NI16* os_9;
        {
          {
            os_9 = (*(&(*x_4).d_00.i16_0)).first_0;
            returnLabelX60Qh_237: ;}}
        NI64 xlen_12;
        {
          {
            xlen_12 = (*(&(*x_4).d_00.i16_0)).count_0;
            returnLabelX60Qh_240: ;}}
        NI64 ylen_12;
        {
          {
            ylen_12 = (*(&(*y_4).d_00.i16_0)).count_0;
            returnLabelX60Qh_243: ;}}
        NI64 olen_11;
        {
          {
            olen_11 = (*(&(*x_4).d_00.i16_0)).count_0;
            returnLabelX60Qh_246: ;}}
        if  (op_4 == IL64(6)) {
          {
            ErrorCode_0_sysvq0asl X60QcanRaise_3 = checkWalk_0_bufycwoyy1((&(*w_4)), xlen_12, ylen_12, n_2);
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
                NI64 k_176 = IL64(0);
                NB8 X60Qx_212 = nextRun_0_bufycwoyy1(w_4);
                if  (X60Qx_212) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_176 = (*w_4).i_0;
                      NI64 j_176 = (*w_4).j_0;
                      NI64 si_176 = IL64(1);
                      NI64 sj_176 = IL64(1);
                      NI64 last_176 = ((NI64)(k_176 + (*w_4).n_0));
                      if  (k_176 < last_176) {
                        while  (NIM_TRUE) {
                          {
                            answers_2[k_176] = (xs_12[i_176] == ys_12[j_176]);
                            i_176 = ((NI64)(i_176 + si_176));
                            j_176 = ((NI64)(j_176 + sj_176));
                            k_176 = ((NI64)(k_176 + IL64(1)));}
                          if (!(k_176 < last_176)) break;}}
                      ;
                      XC2QXB4Qlx_104: ;}
                    X60Qx_212 = nextRun_0_bufycwoyy1(w_4);
                    if (!(X60Qx_212)) break;}}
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
                  NI64 k_177 = IL64(0);
                  NB8 X60Qx_213 = nextRun_0_bufycwoyy1(w_4);
                  if  (X60Qx_213) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_177 = (*w_4).i_0;
                        NI64 j_177 = (*w_4).j_0;
                        NI64 si_177 = IL64(1);
                        NI64 sj_177 = IL64(0);
                        NI64 last_177 = ((NI64)(k_177 + (*w_4).n_0));
                        if  (k_177 < last_177) {
                          while  (NIM_TRUE) {
                            {
                              answers_2[k_177] = (xs_12[i_177] == ys_12[j_177]);
                              i_177 = ((NI64)(i_177 + si_177));
                              j_177 = ((NI64)(j_177 + sj_177));
                              k_177 = ((NI64)(k_177 + IL64(1)));}
                            if (!(k_177 < last_177)) break;}}
                        ;
                        XC2QXB4Qlx_113: ;}
                      X60Qx_213 = nextRun_0_bufycwoyy1(w_4);
                      if (!(X60Qx_213)) break;}}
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
                    NI64 k_178 = IL64(0);
                    NB8 X60Qx_214 = nextRun_0_bufycwoyy1(w_4);
                    if  (X60Qx_214) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_178 = (*w_4).i_0;
                          NI64 j_178 = (*w_4).j_0;
                          NI64 si_178 = IL64(0);
                          NI64 sj_178 = IL64(1);
                          NI64 last_178 = ((NI64)(k_178 + (*w_4).n_0));
                          if  (k_178 < last_178) {
                            while  (NIM_TRUE) {
                              {
                                answers_2[k_178] = (xs_12[i_178] == ys_12[j_178]);
                                i_178 = ((NI64)(i_178 + si_178));
                                j_178 = ((NI64)(j_178 + sj_178));
                                k_178 = ((NI64)(k_178 + IL64(1)));}
                              if (!(k_178 < last_178)) break;}}
                          ;
                          XC2QXB4Qlx_122: ;}
                        X60Qx_214 = nextRun_0_bufycwoyy1(w_4);
                        if (!(X60Qx_214)) break;}}
                    ;
                    XC2QXB4Qlx_120: ;}}
                goto XC2QXB4Qce_116;
                XC2QXB4Qcl_117: ;
                {
                  {
                    NI64 k_179 = IL64(0);
                    NB8 X60Qx_215 = nextRun_0_bufycwoyy1(w_4);
                    if  (X60Qx_215) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_179 = (*w_4).i_0;
                          NI64 j_179 = (*w_4).j_0;
                          NI64 si_179 = (*w_4).si_0;
                          NI64 sj_179 = (*w_4).sj_0;
                          NI64 last_179 = ((NI64)(k_179 + (*w_4).n_0));
                          if  (k_179 < last_179) {
                            while  (NIM_TRUE) {
                              {
                                answers_2[k_179] = (xs_12[i_179] == ys_12[j_179]);
                                i_179 = ((NI64)(i_179 + si_179));
                                j_179 = ((NI64)(j_179 + sj_179));
                                k_179 = ((NI64)(k_179 + IL64(1)));}
                              if (!(k_179 < last_179)) break;}}
                          ;
                          XC2QXB4Qlx_127: ;}
                        X60Qx_215 = nextRun_0_bufycwoyy1(w_4);
                        if (!(X60Qx_215)) break;}}
                    ;
                    XC2QXB4Qlx_125: ;}}
                XC2QXB4Qce_116: ;}
              XC2QXB4Qce_107: ;}
            XC2QXB4Qce_98: ;}}
        else {
          {
            if  (op_4 == IL64(7)) {
              {
                ErrorCode_0_sysvq0asl X60QcanRaise_4 = checkWalk_0_bufycwoyy1((&(*w_4)), xlen_12, ylen_12, n_2);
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
                    NI64 k_180 = IL64(0);
                    NB8 X60Qx_216 = nextRun_0_bufycwoyy1(w_4);
                    if  (X60Qx_216) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_180 = (*w_4).i_0;
                          NI64 j_180 = (*w_4).j_0;
                          NI64 si_180 = IL64(1);
                          NI64 sj_180 = IL64(1);
                          NI64 last_180 = ((NI64)(k_180 + (*w_4).n_0));
                          if  (k_180 < last_180) {
                            while  (NIM_TRUE) {
                              {
                                answers_2[k_180] = (xs_12[i_180] < ys_12[j_180]);
                                i_180 = ((NI64)(i_180 + si_180));
                                j_180 = ((NI64)(j_180 + sj_180));
                                k_180 = ((NI64)(k_180 + IL64(1)));}
                              if (!(k_180 < last_180)) break;}}
                          ;
                          XC2QXB4Qlx_136: ;}
                        X60Qx_216 = nextRun_0_bufycwoyy1(w_4);
                        if (!(X60Qx_216)) break;}}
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
                      NI64 k_181 = IL64(0);
                      NB8 X60Qx_217 = nextRun_0_bufycwoyy1(w_4);
                      if  (X60Qx_217) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_181 = (*w_4).i_0;
                            NI64 j_181 = (*w_4).j_0;
                            NI64 si_181 = IL64(1);
                            NI64 sj_181 = IL64(0);
                            NI64 last_181 = ((NI64)(k_181 + (*w_4).n_0));
                            if  (k_181 < last_181) {
                              while  (NIM_TRUE) {
                                {
                                  answers_2[k_181] = (xs_12[i_181] < ys_12[j_181]);
                                  i_181 = ((NI64)(i_181 + si_181));
                                  j_181 = ((NI64)(j_181 + sj_181));
                                  k_181 = ((NI64)(k_181 + IL64(1)));}
                                if (!(k_181 < last_181)) break;}}
                            ;
                            XC2QXB4Qlx_145: ;}
                          X60Qx_217 = nextRun_0_bufycwoyy1(w_4);
                          if (!(X60Qx_217)) break;}}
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
                        NI64 k_182 = IL64(0);
                        NB8 X60Qx_218 = nextRun_0_bufycwoyy1(w_4);
                        if  (X60Qx_218) {
                          while  (NIM_TRUE) {
                            {
                              NI64 i_182 = (*w_4).i_0;
                              NI64 j_182 = (*w_4).j_0;
                              NI64 si_182 = IL64(0);
                              NI64 sj_182 = IL64(1);
                              NI64 last_182 = ((NI64)(k_182 + (*w_4).n_0));
                              if  (k_182 < last_182) {
                                while  (NIM_TRUE) {
                                  {
                                    answers_2[k_182] = (xs_12[i_182] < ys_12[j_182]);
                                    i_182 = ((NI64)(i_182 + si_182));
                                    j_182 = ((NI64)(j_182 + sj_182));
                                    k_182 = ((NI64)(k_182 + IL64(1)));}
                                  if (!(k_182 < last_182)) break;}}
                              ;
                              XC2QXB4Qlx_154: ;}
                            X60Qx_218 = nextRun_0_bufycwoyy1(w_4);
                            if (!(X60Qx_218)) break;}}
                        ;
                        XC2QXB4Qlx_152: ;}}
                    goto XC2QXB4Qce_148;
                    XC2QXB4Qcl_149: ;
                    {
                      {
                        NI64 k_183 = IL64(0);
                        NB8 X60Qx_219 = nextRun_0_bufycwoyy1(w_4);
                        if  (X60Qx_219) {
                          while  (NIM_TRUE) {
                            {
                              NI64 i_183 = (*w_4).i_0;
                              NI64 j_183 = (*w_4).j_0;
                              NI64 si_183 = (*w_4).si_0;
                              NI64 sj_183 = (*w_4).sj_0;
                              NI64 last_183 = ((NI64)(k_183 + (*w_4).n_0));
                              if  (k_183 < last_183) {
                                while  (NIM_TRUE) {
                                  {
                                    answers_2[k_183] = (xs_12[i_183] < ys_12[j_183]);
                                    i_183 = ((NI64)(i_183 + si_183));
                                    j_183 = ((NI64)(j_183 + sj_183));
                                    k_183 = ((NI64)(k_183 + IL64(1)));}
                                  if (!(k_183 < last_183)) break;}}
                              ;
                              XC2QXB4Qlx_159: ;}
                            X60Qx_219 = nextRun_0_bufycwoyy1(w_4);
                            if (!(X60Qx_219)) break;}}
                        ;
                        XC2QXB4Qlx_157: ;}}
                    XC2QXB4Qce_148: ;}
                  XC2QXB4Qce_139: ;}
                XC2QXB4Qce_130: ;}}
            else {
              {
                ErrorCode_0_sysvq0asl X60QcanRaise_5 = checkWalk_0_bufycwoyy1((&(*w_4)), xlen_12, ylen_12, n_2);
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
                    NI64 k_184 = IL64(0);
                    NB8 X60Qx_220 = nextRun_0_bufycwoyy1(w_4);
                    if  (X60Qx_220) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_184 = (*w_4).i_0;
                          NI64 j_184 = (*w_4).j_0;
                          NI64 si_184 = IL64(1);
                          NI64 sj_184 = IL64(1);
                          NI64 last_184 = ((NI64)(k_184 + (*w_4).n_0));
                          if  (k_184 < last_184) {
                            while  (NIM_TRUE) {
                              {
                                answers_2[k_184] = (xs_12[i_184] <= ys_12[j_184]);
                                i_184 = ((NI64)(i_184 + si_184));
                                j_184 = ((NI64)(j_184 + sj_184));
                                k_184 = ((NI64)(k_184 + IL64(1)));}
                              if (!(k_184 < last_184)) break;}}
                          ;
                          XC2QXB4Qlx_168: ;}
                        X60Qx_220 = nextRun_0_bufycwoyy1(w_4);
                        if (!(X60Qx_220)) break;}}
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
                      NI64 k_185 = IL64(0);
                      NB8 X60Qx_221 = nextRun_0_bufycwoyy1(w_4);
                      if  (X60Qx_221) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_185 = (*w_4).i_0;
                            NI64 j_185 = (*w_4).j_0;
                            NI64 si_185 = IL64(1);
                            NI64 sj_185 = IL64(0);
                            NI64 last_185 = ((NI64)(k_185 + (*w_4).n_0));
                            if  (k_185 < last_185) {
                              while  (NIM_TRUE) {
                                {
                                  answers_2[k_185] = (xs_12[i_185] <= ys_12[j_185]);
                                  i_185 = ((NI64)(i_185 + si_185));
                                  j_185 = ((NI64)(j_185 + sj_185));
                                  k_185 = ((NI64)(k_185 + IL64(1)));}
                                if (!(k_185 < last_185)) break;}}
                            ;
                            XC2QXB4Qlx_177: ;}
                          X60Qx_221 = nextRun_0_bufycwoyy1(w_4);
                          if (!(X60Qx_221)) break;}}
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
                        NI64 k_186 = IL64(0);
                        NB8 X60Qx_222 = nextRun_0_bufycwoyy1(w_4);
                        if  (X60Qx_222) {
                          while  (NIM_TRUE) {
                            {
                              NI64 i_186 = (*w_4).i_0;
                              NI64 j_186 = (*w_4).j_0;
                              NI64 si_186 = IL64(0);
                              NI64 sj_186 = IL64(1);
                              NI64 last_186 = ((NI64)(k_186 + (*w_4).n_0));
                              if  (k_186 < last_186) {
                                while  (NIM_TRUE) {
                                  {
                                    answers_2[k_186] = (xs_12[i_186] <= ys_12[j_186]);
                                    i_186 = ((NI64)(i_186 + si_186));
                                    j_186 = ((NI64)(j_186 + sj_186));
                                    k_186 = ((NI64)(k_186 + IL64(1)));}
                                  if (!(k_186 < last_186)) break;}}
                              ;
                              XC2QXB4Qlx_186: ;}
                            X60Qx_222 = nextRun_0_bufycwoyy1(w_4);
                            if (!(X60Qx_222)) break;}}
                        ;
                        XC2QXB4Qlx_184: ;}}
                    goto XC2QXB4Qce_180;
                    XC2QXB4Qcl_181: ;
                    {
                      {
                        NI64 k_187 = IL64(0);
                        NB8 X60Qx_223 = nextRun_0_bufycwoyy1(w_4);
                        if  (X60Qx_223) {
                          while  (NIM_TRUE) {
                            {
                              NI64 i_187 = (*w_4).i_0;
                              NI64 j_187 = (*w_4).j_0;
                              NI64 si_187 = (*w_4).si_0;
                              NI64 sj_187 = (*w_4).sj_0;
                              NI64 last_187 = ((NI64)(k_187 + (*w_4).n_0));
                              if  (k_187 < last_187) {
                                while  (NIM_TRUE) {
                                  {
                                    answers_2[k_187] = (xs_12[i_187] <= ys_12[j_187]);
                                    i_187 = ((NI64)(i_187 + si_187));
                                    j_187 = ((NI64)(j_187 + sj_187));
                                    k_187 = ((NI64)(k_187 + IL64(1)));}
                                  if (!(k_187 < last_187)) break;}}
                              ;
                              XC2QXB4Qlx_191: ;}
                            X60Qx_223 = nextRun_0_bufycwoyy1(w_4);
                            if (!(X60Qx_223)) break;}}
                        ;
                        XC2QXB4Qlx_189: ;}}
                    XC2QXB4Qce_180: ;}
                  XC2QXB4Qce_171: ;}
                XC2QXB4Qce_162: ;}}
            ;}}
        ;}}
    break;
    case IL64(3):
    {
      {
        NI32* xs_13;
        {
          {
            xs_13 = (*(&(*x_4).d_00.i32_0)).first_0;
            returnLabelX60Qh_249: ;}}
        NI32* ys_13;
        {
          {
            ys_13 = (*(&(*y_4).d_00.i32_0)).first_0;
            returnLabelX60Qh_252: ;}}
        NI32* os_10;
        {
          {
            os_10 = (*(&(*x_4).d_00.i32_0)).first_0;
            returnLabelX60Qh_255: ;}}
        NI64 xlen_13;
        {
          {
            xlen_13 = (*(&(*x_4).d_00.i32_0)).count_0;
            returnLabelX60Qh_258: ;}}
        NI64 ylen_13;
        {
          {
            ylen_13 = (*(&(*y_4).d_00.i32_0)).count_0;
            returnLabelX60Qh_261: ;}}
        NI64 olen_12;
        {
          {
            olen_12 = (*(&(*x_4).d_00.i32_0)).count_0;
            returnLabelX60Qh_264: ;}}
        if  (op_4 == IL64(6)) {
          {
            ErrorCode_0_sysvq0asl X60QcanRaise_6 = checkWalk_0_bufycwoyy1((&(*w_4)), xlen_13, ylen_13, n_2);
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
                NI64 k_188 = IL64(0);
                NB8 X60Qx_224 = nextRun_0_bufycwoyy1(w_4);
                if  (X60Qx_224) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_188 = (*w_4).i_0;
                      NI64 j_188 = (*w_4).j_0;
                      NI64 si_188 = IL64(1);
                      NI64 sj_188 = IL64(1);
                      NI64 last_188 = ((NI64)(k_188 + (*w_4).n_0));
                      if  (k_188 < last_188) {
                        while  (NIM_TRUE) {
                          {
                            answers_2[k_188] = (xs_13[i_188] == ys_13[j_188]);
                            i_188 = ((NI64)(i_188 + si_188));
                            j_188 = ((NI64)(j_188 + sj_188));
                            k_188 = ((NI64)(k_188 + IL64(1)));}
                          if (!(k_188 < last_188)) break;}}
                      ;
                      XC2QXB4Qlx_200: ;}
                    X60Qx_224 = nextRun_0_bufycwoyy1(w_4);
                    if (!(X60Qx_224)) break;}}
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
                  NI64 k_189 = IL64(0);
                  NB8 X60Qx_225 = nextRun_0_bufycwoyy1(w_4);
                  if  (X60Qx_225) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_189 = (*w_4).i_0;
                        NI64 j_189 = (*w_4).j_0;
                        NI64 si_189 = IL64(1);
                        NI64 sj_189 = IL64(0);
                        NI64 last_189 = ((NI64)(k_189 + (*w_4).n_0));
                        if  (k_189 < last_189) {
                          while  (NIM_TRUE) {
                            {
                              answers_2[k_189] = (xs_13[i_189] == ys_13[j_189]);
                              i_189 = ((NI64)(i_189 + si_189));
                              j_189 = ((NI64)(j_189 + sj_189));
                              k_189 = ((NI64)(k_189 + IL64(1)));}
                            if (!(k_189 < last_189)) break;}}
                        ;
                        XC2QXB4Qlx_209: ;}
                      X60Qx_225 = nextRun_0_bufycwoyy1(w_4);
                      if (!(X60Qx_225)) break;}}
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
                    NI64 k_190 = IL64(0);
                    NB8 X60Qx_226 = nextRun_0_bufycwoyy1(w_4);
                    if  (X60Qx_226) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_190 = (*w_4).i_0;
                          NI64 j_190 = (*w_4).j_0;
                          NI64 si_190 = IL64(0);
                          NI64 sj_190 = IL64(1);
                          NI64 last_190 = ((NI64)(k_190 + (*w_4).n_0));
                          if  (k_190 < last_190) {
                            while  (NIM_TRUE) {
                              {
                                answers_2[k_190] = (xs_13[i_190] == ys_13[j_190]);
                                i_190 = ((NI64)(i_190 + si_190));
                                j_190 = ((NI64)(j_190 + sj_190));
                                k_190 = ((NI64)(k_190 + IL64(1)));}
                              if (!(k_190 < last_190)) break;}}
                          ;
                          XC2QXB4Qlx_218: ;}
                        X60Qx_226 = nextRun_0_bufycwoyy1(w_4);
                        if (!(X60Qx_226)) break;}}
                    ;
                    XC2QXB4Qlx_216: ;}}
                goto XC2QXB4Qce_212;
                XC2QXB4Qcl_213: ;
                {
                  {
                    NI64 k_191 = IL64(0);
                    NB8 X60Qx_227 = nextRun_0_bufycwoyy1(w_4);
                    if  (X60Qx_227) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_191 = (*w_4).i_0;
                          NI64 j_191 = (*w_4).j_0;
                          NI64 si_191 = (*w_4).si_0;
                          NI64 sj_191 = (*w_4).sj_0;
                          NI64 last_191 = ((NI64)(k_191 + (*w_4).n_0));
                          if  (k_191 < last_191) {
                            while  (NIM_TRUE) {
                              {
                                answers_2[k_191] = (xs_13[i_191] == ys_13[j_191]);
                                i_191 = ((NI64)(i_191 + si_191));
                                j_191 = ((NI64)(j_191 + sj_191));
                                k_191 = ((NI64)(k_191 + IL64(1)));}
                              if (!(k_191 < last_191)) break;}}
                          ;
                          XC2QXB4Qlx_223: ;}
                        X60Qx_227 = nextRun_0_bufycwoyy1(w_4);
                        if (!(X60Qx_227)) break;}}
                    ;
                    XC2QXB4Qlx_221: ;}}
                XC2QXB4Qce_212: ;}
              XC2QXB4Qce_203: ;}
            XC2QXB4Qce_194: ;}}
        else {
          {
            if  (op_4 == IL64(7)) {
              {
                ErrorCode_0_sysvq0asl X60QcanRaise_7 = checkWalk_0_bufycwoyy1((&(*w_4)), xlen_13, ylen_13, n_2);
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
                    NI64 k_192 = IL64(0);
                    NB8 X60Qx_228 = nextRun_0_bufycwoyy1(w_4);
                    if  (X60Qx_228) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_192 = (*w_4).i_0;
                          NI64 j_192 = (*w_4).j_0;
                          NI64 si_192 = IL64(1);
                          NI64 sj_192 = IL64(1);
                          NI64 last_192 = ((NI64)(k_192 + (*w_4).n_0));
                          if  (k_192 < last_192) {
                            while  (NIM_TRUE) {
                              {
                                answers_2[k_192] = (xs_13[i_192] < ys_13[j_192]);
                                i_192 = ((NI64)(i_192 + si_192));
                                j_192 = ((NI64)(j_192 + sj_192));
                                k_192 = ((NI64)(k_192 + IL64(1)));}
                              if (!(k_192 < last_192)) break;}}
                          ;
                          XC2QXB4Qlx_232: ;}
                        X60Qx_228 = nextRun_0_bufycwoyy1(w_4);
                        if (!(X60Qx_228)) break;}}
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
                      NI64 k_193 = IL64(0);
                      NB8 X60Qx_229 = nextRun_0_bufycwoyy1(w_4);
                      if  (X60Qx_229) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_193 = (*w_4).i_0;
                            NI64 j_193 = (*w_4).j_0;
                            NI64 si_193 = IL64(1);
                            NI64 sj_193 = IL64(0);
                            NI64 last_193 = ((NI64)(k_193 + (*w_4).n_0));
                            if  (k_193 < last_193) {
                              while  (NIM_TRUE) {
                                {
                                  answers_2[k_193] = (xs_13[i_193] < ys_13[j_193]);
                                  i_193 = ((NI64)(i_193 + si_193));
                                  j_193 = ((NI64)(j_193 + sj_193));
                                  k_193 = ((NI64)(k_193 + IL64(1)));}
                                if (!(k_193 < last_193)) break;}}
                            ;
                            XC2QXB4Qlx_241: ;}
                          X60Qx_229 = nextRun_0_bufycwoyy1(w_4);
                          if (!(X60Qx_229)) break;}}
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
                        NI64 k_194 = IL64(0);
                        NB8 X60Qx_230 = nextRun_0_bufycwoyy1(w_4);
                        if  (X60Qx_230) {
                          while  (NIM_TRUE) {
                            {
                              NI64 i_194 = (*w_4).i_0;
                              NI64 j_194 = (*w_4).j_0;
                              NI64 si_194 = IL64(0);
                              NI64 sj_194 = IL64(1);
                              NI64 last_194 = ((NI64)(k_194 + (*w_4).n_0));
                              if  (k_194 < last_194) {
                                while  (NIM_TRUE) {
                                  {
                                    answers_2[k_194] = (xs_13[i_194] < ys_13[j_194]);
                                    i_194 = ((NI64)(i_194 + si_194));
                                    j_194 = ((NI64)(j_194 + sj_194));
                                    k_194 = ((NI64)(k_194 + IL64(1)));}
                                  if (!(k_194 < last_194)) break;}}
                              ;
                              XC2QXB4Qlx_250: ;}
                            X60Qx_230 = nextRun_0_bufycwoyy1(w_4);
                            if (!(X60Qx_230)) break;}}
                        ;
                        XC2QXB4Qlx_248: ;}}
                    goto XC2QXB4Qce_244;
                    XC2QXB4Qcl_245: ;
                    {
                      {
                        NI64 k_195 = IL64(0);
                        NB8 X60Qx_231 = nextRun_0_bufycwoyy1(w_4);
                        if  (X60Qx_231) {
                          while  (NIM_TRUE) {
                            {
                              NI64 i_195 = (*w_4).i_0;
                              NI64 j_195 = (*w_4).j_0;
                              NI64 si_195 = (*w_4).si_0;
                              NI64 sj_195 = (*w_4).sj_0;
                              NI64 last_195 = ((NI64)(k_195 + (*w_4).n_0));
                              if  (k_195 < last_195) {
                                while  (NIM_TRUE) {
                                  {
                                    answers_2[k_195] = (xs_13[i_195] < ys_13[j_195]);
                                    i_195 = ((NI64)(i_195 + si_195));
                                    j_195 = ((NI64)(j_195 + sj_195));
                                    k_195 = ((NI64)(k_195 + IL64(1)));}
                                  if (!(k_195 < last_195)) break;}}
                              ;
                              XC2QXB4Qlx_255: ;}
                            X60Qx_231 = nextRun_0_bufycwoyy1(w_4);
                            if (!(X60Qx_231)) break;}}
                        ;
                        XC2QXB4Qlx_253: ;}}
                    XC2QXB4Qce_244: ;}
                  XC2QXB4Qce_235: ;}
                XC2QXB4Qce_226: ;}}
            else {
              {
                ErrorCode_0_sysvq0asl X60QcanRaise_8 = checkWalk_0_bufycwoyy1((&(*w_4)), xlen_13, ylen_13, n_2);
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
                    NI64 k_196 = IL64(0);
                    NB8 X60Qx_232 = nextRun_0_bufycwoyy1(w_4);
                    if  (X60Qx_232) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_196 = (*w_4).i_0;
                          NI64 j_196 = (*w_4).j_0;
                          NI64 si_196 = IL64(1);
                          NI64 sj_196 = IL64(1);
                          NI64 last_196 = ((NI64)(k_196 + (*w_4).n_0));
                          if  (k_196 < last_196) {
                            while  (NIM_TRUE) {
                              {
                                answers_2[k_196] = (xs_13[i_196] <= ys_13[j_196]);
                                i_196 = ((NI64)(i_196 + si_196));
                                j_196 = ((NI64)(j_196 + sj_196));
                                k_196 = ((NI64)(k_196 + IL64(1)));}
                              if (!(k_196 < last_196)) break;}}
                          ;
                          XC2QXB4Qlx_264: ;}
                        X60Qx_232 = nextRun_0_bufycwoyy1(w_4);
                        if (!(X60Qx_232)) break;}}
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
                      NI64 k_197 = IL64(0);
                      NB8 X60Qx_233 = nextRun_0_bufycwoyy1(w_4);
                      if  (X60Qx_233) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_197 = (*w_4).i_0;
                            NI64 j_197 = (*w_4).j_0;
                            NI64 si_197 = IL64(1);
                            NI64 sj_197 = IL64(0);
                            NI64 last_197 = ((NI64)(k_197 + (*w_4).n_0));
                            if  (k_197 < last_197) {
                              while  (NIM_TRUE) {
                                {
                                  answers_2[k_197] = (xs_13[i_197] <= ys_13[j_197]);
                                  i_197 = ((NI64)(i_197 + si_197));
                                  j_197 = ((NI64)(j_197 + sj_197));
                                  k_197 = ((NI64)(k_197 + IL64(1)));}
                                if (!(k_197 < last_197)) break;}}
                            ;
                            XC2QXB4Qlx_273: ;}
                          X60Qx_233 = nextRun_0_bufycwoyy1(w_4);
                          if (!(X60Qx_233)) break;}}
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
                        NI64 k_198 = IL64(0);
                        NB8 X60Qx_234 = nextRun_0_bufycwoyy1(w_4);
                        if  (X60Qx_234) {
                          while  (NIM_TRUE) {
                            {
                              NI64 i_198 = (*w_4).i_0;
                              NI64 j_198 = (*w_4).j_0;
                              NI64 si_198 = IL64(0);
                              NI64 sj_198 = IL64(1);
                              NI64 last_198 = ((NI64)(k_198 + (*w_4).n_0));
                              if  (k_198 < last_198) {
                                while  (NIM_TRUE) {
                                  {
                                    answers_2[k_198] = (xs_13[i_198] <= ys_13[j_198]);
                                    i_198 = ((NI64)(i_198 + si_198));
                                    j_198 = ((NI64)(j_198 + sj_198));
                                    k_198 = ((NI64)(k_198 + IL64(1)));}
                                  if (!(k_198 < last_198)) break;}}
                              ;
                              XC2QXB4Qlx_282: ;}
                            X60Qx_234 = nextRun_0_bufycwoyy1(w_4);
                            if (!(X60Qx_234)) break;}}
                        ;
                        XC2QXB4Qlx_280: ;}}
                    goto XC2QXB4Qce_276;
                    XC2QXB4Qcl_277: ;
                    {
                      {
                        NI64 k_199 = IL64(0);
                        NB8 X60Qx_235 = nextRun_0_bufycwoyy1(w_4);
                        if  (X60Qx_235) {
                          while  (NIM_TRUE) {
                            {
                              NI64 i_199 = (*w_4).i_0;
                              NI64 j_199 = (*w_4).j_0;
                              NI64 si_199 = (*w_4).si_0;
                              NI64 sj_199 = (*w_4).sj_0;
                              NI64 last_199 = ((NI64)(k_199 + (*w_4).n_0));
                              if  (k_199 < last_199) {
                                while  (NIM_TRUE) {
                                  {
                                    answers_2[k_199] = (xs_13[i_199] <= ys_13[j_199]);
                                    i_199 = ((NI64)(i_199 + si_199));
                                    j_199 = ((NI64)(j_199 + sj_199));
                                    k_199 = ((NI64)(k_199 + IL64(1)));}
                                  if (!(k_199 < last_199)) break;}}
                              ;
                              XC2QXB4Qlx_287: ;}
                            X60Qx_235 = nextRun_0_bufycwoyy1(w_4);
                            if (!(X60Qx_235)) break;}}
                        ;
                        XC2QXB4Qlx_285: ;}}
                    XC2QXB4Qce_276: ;}
                  XC2QXB4Qce_267: ;}
                XC2QXB4Qce_258: ;}}
            ;}}
        ;}}
    break;
    case IL64(4):
    {
      {
        NI64* xs_14;
        {
          {
            xs_14 = (*(&(*x_4).d_00.i64_0)).first_0;
            returnLabelX60Qh_267: ;}}
        NI64* ys_14;
        {
          {
            ys_14 = (*(&(*y_4).d_00.i64_0)).first_0;
            returnLabelX60Qh_270: ;}}
        NI64* os_11;
        {
          {
            os_11 = (*(&(*x_4).d_00.i64_0)).first_0;
            returnLabelX60Qh_273: ;}}
        NI64 xlen_14;
        {
          {
            xlen_14 = (*(&(*x_4).d_00.i64_0)).count_0;
            returnLabelX60Qh_276: ;}}
        NI64 ylen_14;
        {
          {
            ylen_14 = (*(&(*y_4).d_00.i64_0)).count_0;
            returnLabelX60Qh_279: ;}}
        NI64 olen_13;
        {
          {
            olen_13 = (*(&(*x_4).d_00.i64_0)).count_0;
            returnLabelX60Qh_282: ;}}
        if  (op_4 == IL64(6)) {
          {
            ErrorCode_0_sysvq0asl X60QcanRaise_9 = checkWalk_0_bufycwoyy1((&(*w_4)), xlen_14, ylen_14, n_2);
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
                NI64 k_200 = IL64(0);
                NB8 X60Qx_236 = nextRun_0_bufycwoyy1(w_4);
                if  (X60Qx_236) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_200 = (*w_4).i_0;
                      NI64 j_200 = (*w_4).j_0;
                      NI64 si_200 = IL64(1);
                      NI64 sj_200 = IL64(1);
                      NI64 last_200 = ((NI64)(k_200 + (*w_4).n_0));
                      if  (k_200 < last_200) {
                        while  (NIM_TRUE) {
                          {
                            answers_2[k_200] = (xs_14[i_200] == ys_14[j_200]);
                            i_200 = ((NI64)(i_200 + si_200));
                            j_200 = ((NI64)(j_200 + sj_200));
                            k_200 = ((NI64)(k_200 + IL64(1)));}
                          if (!(k_200 < last_200)) break;}}
                      ;
                      XC2QXB4Qlx_296: ;}
                    X60Qx_236 = nextRun_0_bufycwoyy1(w_4);
                    if (!(X60Qx_236)) break;}}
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
                  NI64 k_201 = IL64(0);
                  NB8 X60Qx_237 = nextRun_0_bufycwoyy1(w_4);
                  if  (X60Qx_237) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_201 = (*w_4).i_0;
                        NI64 j_201 = (*w_4).j_0;
                        NI64 si_201 = IL64(1);
                        NI64 sj_201 = IL64(0);
                        NI64 last_201 = ((NI64)(k_201 + (*w_4).n_0));
                        if  (k_201 < last_201) {
                          while  (NIM_TRUE) {
                            {
                              answers_2[k_201] = (xs_14[i_201] == ys_14[j_201]);
                              i_201 = ((NI64)(i_201 + si_201));
                              j_201 = ((NI64)(j_201 + sj_201));
                              k_201 = ((NI64)(k_201 + IL64(1)));}
                            if (!(k_201 < last_201)) break;}}
                        ;
                        XC2QXB4Qlx_305: ;}
                      X60Qx_237 = nextRun_0_bufycwoyy1(w_4);
                      if (!(X60Qx_237)) break;}}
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
                    NI64 k_202 = IL64(0);
                    NB8 X60Qx_238 = nextRun_0_bufycwoyy1(w_4);
                    if  (X60Qx_238) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_202 = (*w_4).i_0;
                          NI64 j_202 = (*w_4).j_0;
                          NI64 si_202 = IL64(0);
                          NI64 sj_202 = IL64(1);
                          NI64 last_202 = ((NI64)(k_202 + (*w_4).n_0));
                          if  (k_202 < last_202) {
                            while  (NIM_TRUE) {
                              {
                                answers_2[k_202] = (xs_14[i_202] == ys_14[j_202]);
                                i_202 = ((NI64)(i_202 + si_202));
                                j_202 = ((NI64)(j_202 + sj_202));
                                k_202 = ((NI64)(k_202 + IL64(1)));}
                              if (!(k_202 < last_202)) break;}}
                          ;
                          XC2QXB4Qlx_314: ;}
                        X60Qx_238 = nextRun_0_bufycwoyy1(w_4);
                        if (!(X60Qx_238)) break;}}
                    ;
                    XC2QXB4Qlx_312: ;}}
                goto XC2QXB4Qce_308;
                XC2QXB4Qcl_309: ;
                {
                  {
                    NI64 k_203 = IL64(0);
                    NB8 X60Qx_239 = nextRun_0_bufycwoyy1(w_4);
                    if  (X60Qx_239) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_203 = (*w_4).i_0;
                          NI64 j_203 = (*w_4).j_0;
                          NI64 si_203 = (*w_4).si_0;
                          NI64 sj_203 = (*w_4).sj_0;
                          NI64 last_203 = ((NI64)(k_203 + (*w_4).n_0));
                          if  (k_203 < last_203) {
                            while  (NIM_TRUE) {
                              {
                                answers_2[k_203] = (xs_14[i_203] == ys_14[j_203]);
                                i_203 = ((NI64)(i_203 + si_203));
                                j_203 = ((NI64)(j_203 + sj_203));
                                k_203 = ((NI64)(k_203 + IL64(1)));}
                              if (!(k_203 < last_203)) break;}}
                          ;
                          XC2QXB4Qlx_319: ;}
                        X60Qx_239 = nextRun_0_bufycwoyy1(w_4);
                        if (!(X60Qx_239)) break;}}
                    ;
                    XC2QXB4Qlx_317: ;}}
                XC2QXB4Qce_308: ;}
              XC2QXB4Qce_299: ;}
            XC2QXB4Qce_290: ;}}
        else {
          {
            if  (op_4 == IL64(7)) {
              {
                ErrorCode_0_sysvq0asl X60QcanRaise_10 = checkWalk_0_bufycwoyy1((&(*w_4)), xlen_14, ylen_14, n_2);
                if  (X60QcanRaise_10) {
                  return X60QcanRaise_10;}
                ;
                if  ((!((*w_4).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_323;}
                ;
                XC2QXB4Qcz_324: ;
                if  ((!((*w_4).sj_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_323;}
                ;
                XC2QXB4Qct_321: ;
                {
                  {
                    NI64 k_204 = IL64(0);
                    NB8 X60Qx_240 = nextRun_0_bufycwoyy1(w_4);
                    if  (X60Qx_240) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_204 = (*w_4).i_0;
                          NI64 j_204 = (*w_4).j_0;
                          NI64 si_204 = IL64(1);
                          NI64 sj_204 = IL64(1);
                          NI64 last_204 = ((NI64)(k_204 + (*w_4).n_0));
                          if  (k_204 < last_204) {
                            while  (NIM_TRUE) {
                              {
                                answers_2[k_204] = (xs_14[i_204] < ys_14[j_204]);
                                i_204 = ((NI64)(i_204 + si_204));
                                j_204 = ((NI64)(j_204 + sj_204));
                                k_204 = ((NI64)(k_204 + IL64(1)));}
                              if (!(k_204 < last_204)) break;}}
                          ;
                          XC2QXB4Qlx_328: ;}
                        X60Qx_240 = nextRun_0_bufycwoyy1(w_4);
                        if (!(X60Qx_240)) break;}}
                    ;
                    XC2QXB4Qlx_326: ;}}
                goto XC2QXB4Qce_322;
                XC2QXB4Qcl_323: ;
                {
                  if  ((!((*w_4).si_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_332;}
                  ;
                  XC2QXB4Qcz_333: ;
                  if  ((!((*w_4).sj_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_332;}
                  ;
                  XC2QXB4Qct_330: ;
                  {
                    {
                      NI64 k_205 = IL64(0);
                      NB8 X60Qx_241 = nextRun_0_bufycwoyy1(w_4);
                      if  (X60Qx_241) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_205 = (*w_4).i_0;
                            NI64 j_205 = (*w_4).j_0;
                            NI64 si_205 = IL64(1);
                            NI64 sj_205 = IL64(0);
                            NI64 last_205 = ((NI64)(k_205 + (*w_4).n_0));
                            if  (k_205 < last_205) {
                              while  (NIM_TRUE) {
                                {
                                  answers_2[k_205] = (xs_14[i_205] < ys_14[j_205]);
                                  i_205 = ((NI64)(i_205 + si_205));
                                  j_205 = ((NI64)(j_205 + sj_205));
                                  k_205 = ((NI64)(k_205 + IL64(1)));}
                                if (!(k_205 < last_205)) break;}}
                            ;
                            XC2QXB4Qlx_337: ;}
                          X60Qx_241 = nextRun_0_bufycwoyy1(w_4);
                          if (!(X60Qx_241)) break;}}
                      ;
                      XC2QXB4Qlx_335: ;}}
                  goto XC2QXB4Qce_331;
                  XC2QXB4Qcl_332: ;
                  {
                    if  ((!((*w_4).si_0 == IL64(0)))) {
                      goto XC2QXB4Qcl_341;}
                    ;
                    XC2QXB4Qcz_342: ;
                    if  ((!((*w_4).sj_0 == IL64(1)))) {
                      goto XC2QXB4Qcl_341;}
                    ;
                    XC2QXB4Qct_339: ;
                    {
                      {
                        NI64 k_206 = IL64(0);
                        NB8 X60Qx_242 = nextRun_0_bufycwoyy1(w_4);
                        if  (X60Qx_242) {
                          while  (NIM_TRUE) {
                            {
                              NI64 i_206 = (*w_4).i_0;
                              NI64 j_206 = (*w_4).j_0;
                              NI64 si_206 = IL64(0);
                              NI64 sj_206 = IL64(1);
                              NI64 last_206 = ((NI64)(k_206 + (*w_4).n_0));
                              if  (k_206 < last_206) {
                                while  (NIM_TRUE) {
                                  {
                                    answers_2[k_206] = (xs_14[i_206] < ys_14[j_206]);
                                    i_206 = ((NI64)(i_206 + si_206));
                                    j_206 = ((NI64)(j_206 + sj_206));
                                    k_206 = ((NI64)(k_206 + IL64(1)));}
                                  if (!(k_206 < last_206)) break;}}
                              ;
                              XC2QXB4Qlx_346: ;}
                            X60Qx_242 = nextRun_0_bufycwoyy1(w_4);
                            if (!(X60Qx_242)) break;}}
                        ;
                        XC2QXB4Qlx_344: ;}}
                    goto XC2QXB4Qce_340;
                    XC2QXB4Qcl_341: ;
                    {
                      {
                        NI64 k_207 = IL64(0);
                        NB8 X60Qx_243 = nextRun_0_bufycwoyy1(w_4);
                        if  (X60Qx_243) {
                          while  (NIM_TRUE) {
                            {
                              NI64 i_207 = (*w_4).i_0;
                              NI64 j_207 = (*w_4).j_0;
                              NI64 si_207 = (*w_4).si_0;
                              NI64 sj_207 = (*w_4).sj_0;
                              NI64 last_207 = ((NI64)(k_207 + (*w_4).n_0));
                              if  (k_207 < last_207) {
                                while  (NIM_TRUE) {
                                  {
                                    answers_2[k_207] = (xs_14[i_207] < ys_14[j_207]);
                                    i_207 = ((NI64)(i_207 + si_207));
                                    j_207 = ((NI64)(j_207 + sj_207));
                                    k_207 = ((NI64)(k_207 + IL64(1)));}
                                  if (!(k_207 < last_207)) break;}}
                              ;
                              XC2QXB4Qlx_351: ;}
                            X60Qx_243 = nextRun_0_bufycwoyy1(w_4);
                            if (!(X60Qx_243)) break;}}
                        ;
                        XC2QXB4Qlx_349: ;}}
                    XC2QXB4Qce_340: ;}
                  XC2QXB4Qce_331: ;}
                XC2QXB4Qce_322: ;}}
            else {
              {
                ErrorCode_0_sysvq0asl X60QcanRaise_11 = checkWalk_0_bufycwoyy1((&(*w_4)), xlen_14, ylen_14, n_2);
                if  (X60QcanRaise_11) {
                  return X60QcanRaise_11;}
                ;
                if  ((!((*w_4).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_355;}
                ;
                XC2QXB4Qcz_356: ;
                if  ((!((*w_4).sj_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_355;}
                ;
                XC2QXB4Qct_353: ;
                {
                  {
                    NI64 k_208 = IL64(0);
                    NB8 X60Qx_244 = nextRun_0_bufycwoyy1(w_4);
                    if  (X60Qx_244) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_208 = (*w_4).i_0;
                          NI64 j_208 = (*w_4).j_0;
                          NI64 si_208 = IL64(1);
                          NI64 sj_208 = IL64(1);
                          NI64 last_208 = ((NI64)(k_208 + (*w_4).n_0));
                          if  (k_208 < last_208) {
                            while  (NIM_TRUE) {
                              {
                                answers_2[k_208] = (xs_14[i_208] <= ys_14[j_208]);
                                i_208 = ((NI64)(i_208 + si_208));
                                j_208 = ((NI64)(j_208 + sj_208));
                                k_208 = ((NI64)(k_208 + IL64(1)));}
                              if (!(k_208 < last_208)) break;}}
                          ;
                          XC2QXB4Qlx_360: ;}
                        X60Qx_244 = nextRun_0_bufycwoyy1(w_4);
                        if (!(X60Qx_244)) break;}}
                    ;
                    XC2QXB4Qlx_358: ;}}
                goto XC2QXB4Qce_354;
                XC2QXB4Qcl_355: ;
                {
                  if  ((!((*w_4).si_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_364;}
                  ;
                  XC2QXB4Qcz_365: ;
                  if  ((!((*w_4).sj_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_364;}
                  ;
                  XC2QXB4Qct_362: ;
                  {
                    {
                      NI64 k_209 = IL64(0);
                      NB8 X60Qx_245 = nextRun_0_bufycwoyy1(w_4);
                      if  (X60Qx_245) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_209 = (*w_4).i_0;
                            NI64 j_209 = (*w_4).j_0;
                            NI64 si_209 = IL64(1);
                            NI64 sj_209 = IL64(0);
                            NI64 last_209 = ((NI64)(k_209 + (*w_4).n_0));
                            if  (k_209 < last_209) {
                              while  (NIM_TRUE) {
                                {
                                  answers_2[k_209] = (xs_14[i_209] <= ys_14[j_209]);
                                  i_209 = ((NI64)(i_209 + si_209));
                                  j_209 = ((NI64)(j_209 + sj_209));
                                  k_209 = ((NI64)(k_209 + IL64(1)));}
                                if (!(k_209 < last_209)) break;}}
                            ;
                            XC2QXB4Qlx_369: ;}
                          X60Qx_245 = nextRun_0_bufycwoyy1(w_4);
                          if (!(X60Qx_245)) break;}}
                      ;
                      XC2QXB4Qlx_367: ;}}
                  goto XC2QXB4Qce_363;
                  XC2QXB4Qcl_364: ;
                  {
                    if  ((!((*w_4).si_0 == IL64(0)))) {
                      goto XC2QXB4Qcl_373;}
                    ;
                    XC2QXB4Qcz_374: ;
                    if  ((!((*w_4).sj_0 == IL64(1)))) {
                      goto XC2QXB4Qcl_373;}
                    ;
                    XC2QXB4Qct_371: ;
                    {
                      {
                        NI64 k_210 = IL64(0);
                        NB8 X60Qx_246 = nextRun_0_bufycwoyy1(w_4);
                        if  (X60Qx_246) {
                          while  (NIM_TRUE) {
                            {
                              NI64 i_210 = (*w_4).i_0;
                              NI64 j_210 = (*w_4).j_0;
                              NI64 si_210 = IL64(0);
                              NI64 sj_210 = IL64(1);
                              NI64 last_210 = ((NI64)(k_210 + (*w_4).n_0));
                              if  (k_210 < last_210) {
                                while  (NIM_TRUE) {
                                  {
                                    answers_2[k_210] = (xs_14[i_210] <= ys_14[j_210]);
                                    i_210 = ((NI64)(i_210 + si_210));
                                    j_210 = ((NI64)(j_210 + sj_210));
                                    k_210 = ((NI64)(k_210 + IL64(1)));}
                                  if (!(k_210 < last_210)) break;}}
                              ;
                              XC2QXB4Qlx_378: ;}
                            X60Qx_246 = nextRun_0_bufycwoyy1(w_4);
                            if (!(X60Qx_246)) break;}}
                        ;
                        XC2QXB4Qlx_376: ;}}
                    goto XC2QXB4Qce_372;
                    XC2QXB4Qcl_373: ;
                    {
                      {
                        NI64 k_211 = IL64(0);
                        NB8 X60Qx_247 = nextRun_0_bufycwoyy1(w_4);
                        if  (X60Qx_247) {
                          while  (NIM_TRUE) {
                            {
                              NI64 i_211 = (*w_4).i_0;
                              NI64 j_211 = (*w_4).j_0;
                              NI64 si_211 = (*w_4).si_0;
                              NI64 sj_211 = (*w_4).sj_0;
                              NI64 last_211 = ((NI64)(k_211 + (*w_4).n_0));
                              if  (k_211 < last_211) {
                                while  (NIM_TRUE) {
                                  {
                                    answers_2[k_211] = (xs_14[i_211] <= ys_14[j_211]);
                                    i_211 = ((NI64)(i_211 + si_211));
                                    j_211 = ((NI64)(j_211 + sj_211));
                                    k_211 = ((NI64)(k_211 + IL64(1)));}
                                  if (!(k_211 < last_211)) break;}}
                              ;
                              XC2QXB4Qlx_383: ;}
                            X60Qx_247 = nextRun_0_bufycwoyy1(w_4);
                            if (!(X60Qx_247)) break;}}
                        ;
                        XC2QXB4Qlx_381: ;}}
                    XC2QXB4Qce_372: ;}
                  XC2QXB4Qce_363: ;}
                XC2QXB4Qce_354: ;}}
            ;}}
        ;}}
    break;
    default:
    {
      {
        }}
    break;}
  return IL64(0);}
ErrorCode_0_sysvq0asl unsignedComparison_0_comiqjmne(BinaryOp_0_opsouyxpu op_5, Walk_0_bufycwoyy1* w_5, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* x_5, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* y_5, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* o_5){
  NB8* answers_3;
  {
    {
      answers_3 = (*(&(*o_5).d_00.b_0)).first_0;
      returnLabelX60Qh_285: ;}}
  NI64 n_3;
  {
    {
      n_3 = (*(&(*o_5).d_00.b_0)).count_0;
      returnLabelX60Qh_288: ;}}
  switch ((*x_5).d_00.dtype_0){
    case IL64(5):
    {
      {
        NU8* xs_15;
        {
          {
            xs_15 = (*(&(*x_5).d_00.u8_0)).first_0;
            returnLabelX60Qh_291: ;}}
        NU8* ys_15;
        {
          {
            ys_15 = (*(&(*y_5).d_00.u8_0)).first_0;
            returnLabelX60Qh_294: ;}}
        NU8* os_12;
        {
          {
            os_12 = (*(&(*x_5).d_00.u8_0)).first_0;
            returnLabelX60Qh_297: ;}}
        NI64 xlen_15;
        {
          {
            xlen_15 = (*(&(*x_5).d_00.u8_0)).count_0;
            returnLabelX60Qh_300: ;}}
        NI64 ylen_15;
        {
          {
            ylen_15 = (*(&(*y_5).d_00.u8_0)).count_0;
            returnLabelX60Qh_303: ;}}
        NI64 olen_14;
        {
          {
            olen_14 = (*(&(*x_5).d_00.u8_0)).count_0;
            returnLabelX60Qh_306: ;}}
        if  (op_5 == IL64(6)) {
          {
            ErrorCode_0_sysvq0asl X60QcanRaise_0 = checkWalk_0_bufycwoyy1((&(*w_5)), xlen_15, ylen_15, n_3);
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
                NI64 k_212 = IL64(0);
                NB8 X60Qx_248 = nextRun_0_bufycwoyy1(w_5);
                if  (X60Qx_248) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_212 = (*w_5).i_0;
                      NI64 j_212 = (*w_5).j_0;
                      NI64 si_212 = IL64(1);
                      NI64 sj_212 = IL64(1);
                      NI64 last_212 = ((NI64)(k_212 + (*w_5).n_0));
                      if  (k_212 < last_212) {
                        while  (NIM_TRUE) {
                          {
                            answers_3[k_212] = (xs_15[i_212] == ys_15[j_212]);
                            i_212 = ((NI64)(i_212 + si_212));
                            j_212 = ((NI64)(j_212 + sj_212));
                            k_212 = ((NI64)(k_212 + IL64(1)));}
                          if (!(k_212 < last_212)) break;}}
                      ;
                      XC2QXB4Qlx_8: ;}
                    X60Qx_248 = nextRun_0_bufycwoyy1(w_5);
                    if (!(X60Qx_248)) break;}}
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
                  NI64 k_213 = IL64(0);
                  NB8 X60Qx_249 = nextRun_0_bufycwoyy1(w_5);
                  if  (X60Qx_249) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_213 = (*w_5).i_0;
                        NI64 j_213 = (*w_5).j_0;
                        NI64 si_213 = IL64(1);
                        NI64 sj_213 = IL64(0);
                        NI64 last_213 = ((NI64)(k_213 + (*w_5).n_0));
                        if  (k_213 < last_213) {
                          while  (NIM_TRUE) {
                            {
                              answers_3[k_213] = (xs_15[i_213] == ys_15[j_213]);
                              i_213 = ((NI64)(i_213 + si_213));
                              j_213 = ((NI64)(j_213 + sj_213));
                              k_213 = ((NI64)(k_213 + IL64(1)));}
                            if (!(k_213 < last_213)) break;}}
                        ;
                        XC2QXB4Qlx_17: ;}
                      X60Qx_249 = nextRun_0_bufycwoyy1(w_5);
                      if (!(X60Qx_249)) break;}}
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
                    NI64 k_214 = IL64(0);
                    NB8 X60Qx_250 = nextRun_0_bufycwoyy1(w_5);
                    if  (X60Qx_250) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_214 = (*w_5).i_0;
                          NI64 j_214 = (*w_5).j_0;
                          NI64 si_214 = IL64(0);
                          NI64 sj_214 = IL64(1);
                          NI64 last_214 = ((NI64)(k_214 + (*w_5).n_0));
                          if  (k_214 < last_214) {
                            while  (NIM_TRUE) {
                              {
                                answers_3[k_214] = (xs_15[i_214] == ys_15[j_214]);
                                i_214 = ((NI64)(i_214 + si_214));
                                j_214 = ((NI64)(j_214 + sj_214));
                                k_214 = ((NI64)(k_214 + IL64(1)));}
                              if (!(k_214 < last_214)) break;}}
                          ;
                          XC2QXB4Qlx_26: ;}
                        X60Qx_250 = nextRun_0_bufycwoyy1(w_5);
                        if (!(X60Qx_250)) break;}}
                    ;
                    XC2QXB4Qlx_24: ;}}
                goto XC2QXB4Qce_20;
                XC2QXB4Qcl_21: ;
                {
                  {
                    NI64 k_215 = IL64(0);
                    NB8 X60Qx_251 = nextRun_0_bufycwoyy1(w_5);
                    if  (X60Qx_251) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_215 = (*w_5).i_0;
                          NI64 j_215 = (*w_5).j_0;
                          NI64 si_215 = (*w_5).si_0;
                          NI64 sj_215 = (*w_5).sj_0;
                          NI64 last_215 = ((NI64)(k_215 + (*w_5).n_0));
                          if  (k_215 < last_215) {
                            while  (NIM_TRUE) {
                              {
                                answers_3[k_215] = (xs_15[i_215] == ys_15[j_215]);
                                i_215 = ((NI64)(i_215 + si_215));
                                j_215 = ((NI64)(j_215 + sj_215));
                                k_215 = ((NI64)(k_215 + IL64(1)));}
                              if (!(k_215 < last_215)) break;}}
                          ;
                          XC2QXB4Qlx_31: ;}
                        X60Qx_251 = nextRun_0_bufycwoyy1(w_5);
                        if (!(X60Qx_251)) break;}}
                    ;
                    XC2QXB4Qlx_29: ;}}
                XC2QXB4Qce_20: ;}
              XC2QXB4Qce_11: ;}
            XC2QXB4Qce_2: ;}}
        else {
          {
            if  (op_5 == IL64(7)) {
              {
                ErrorCode_0_sysvq0asl X60QcanRaise_1 = checkWalk_0_bufycwoyy1((&(*w_5)), xlen_15, ylen_15, n_3);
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
                    NI64 k_216 = IL64(0);
                    NB8 X60Qx_252 = nextRun_0_bufycwoyy1(w_5);
                    if  (X60Qx_252) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_216 = (*w_5).i_0;
                          NI64 j_216 = (*w_5).j_0;
                          NI64 si_216 = IL64(1);
                          NI64 sj_216 = IL64(1);
                          NI64 last_216 = ((NI64)(k_216 + (*w_5).n_0));
                          if  (k_216 < last_216) {
                            while  (NIM_TRUE) {
                              {
                                answers_3[k_216] = (xs_15[i_216] < ys_15[j_216]);
                                i_216 = ((NI64)(i_216 + si_216));
                                j_216 = ((NI64)(j_216 + sj_216));
                                k_216 = ((NI64)(k_216 + IL64(1)));}
                              if (!(k_216 < last_216)) break;}}
                          ;
                          XC2QXB4Qlx_40: ;}
                        X60Qx_252 = nextRun_0_bufycwoyy1(w_5);
                        if (!(X60Qx_252)) break;}}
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
                      NI64 k_217 = IL64(0);
                      NB8 X60Qx_253 = nextRun_0_bufycwoyy1(w_5);
                      if  (X60Qx_253) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_217 = (*w_5).i_0;
                            NI64 j_217 = (*w_5).j_0;
                            NI64 si_217 = IL64(1);
                            NI64 sj_217 = IL64(0);
                            NI64 last_217 = ((NI64)(k_217 + (*w_5).n_0));
                            if  (k_217 < last_217) {
                              while  (NIM_TRUE) {
                                {
                                  answers_3[k_217] = (xs_15[i_217] < ys_15[j_217]);
                                  i_217 = ((NI64)(i_217 + si_217));
                                  j_217 = ((NI64)(j_217 + sj_217));
                                  k_217 = ((NI64)(k_217 + IL64(1)));}
                                if (!(k_217 < last_217)) break;}}
                            ;
                            XC2QXB4Qlx_49: ;}
                          X60Qx_253 = nextRun_0_bufycwoyy1(w_5);
                          if (!(X60Qx_253)) break;}}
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
                        NI64 k_218 = IL64(0);
                        NB8 X60Qx_254 = nextRun_0_bufycwoyy1(w_5);
                        if  (X60Qx_254) {
                          while  (NIM_TRUE) {
                            {
                              NI64 i_218 = (*w_5).i_0;
                              NI64 j_218 = (*w_5).j_0;
                              NI64 si_218 = IL64(0);
                              NI64 sj_218 = IL64(1);
                              NI64 last_218 = ((NI64)(k_218 + (*w_5).n_0));
                              if  (k_218 < last_218) {
                                while  (NIM_TRUE) {
                                  {
                                    answers_3[k_218] = (xs_15[i_218] < ys_15[j_218]);
                                    i_218 = ((NI64)(i_218 + si_218));
                                    j_218 = ((NI64)(j_218 + sj_218));
                                    k_218 = ((NI64)(k_218 + IL64(1)));}
                                  if (!(k_218 < last_218)) break;}}
                              ;
                              XC2QXB4Qlx_58: ;}
                            X60Qx_254 = nextRun_0_bufycwoyy1(w_5);
                            if (!(X60Qx_254)) break;}}
                        ;
                        XC2QXB4Qlx_56: ;}}
                    goto XC2QXB4Qce_52;
                    XC2QXB4Qcl_53: ;
                    {
                      {
                        NI64 k_219 = IL64(0);
                        NB8 X60Qx_255 = nextRun_0_bufycwoyy1(w_5);
                        if  (X60Qx_255) {
                          while  (NIM_TRUE) {
                            {
                              NI64 i_219 = (*w_5).i_0;
                              NI64 j_219 = (*w_5).j_0;
                              NI64 si_219 = (*w_5).si_0;
                              NI64 sj_219 = (*w_5).sj_0;
                              NI64 last_219 = ((NI64)(k_219 + (*w_5).n_0));
                              if  (k_219 < last_219) {
                                while  (NIM_TRUE) {
                                  {
                                    answers_3[k_219] = (xs_15[i_219] < ys_15[j_219]);
                                    i_219 = ((NI64)(i_219 + si_219));
                                    j_219 = ((NI64)(j_219 + sj_219));
                                    k_219 = ((NI64)(k_219 + IL64(1)));}
                                  if (!(k_219 < last_219)) break;}}
                              ;
                              XC2QXB4Qlx_63: ;}
                            X60Qx_255 = nextRun_0_bufycwoyy1(w_5);
                            if (!(X60Qx_255)) break;}}
                        ;
                        XC2QXB4Qlx_61: ;}}
                    XC2QXB4Qce_52: ;}
                  XC2QXB4Qce_43: ;}
                XC2QXB4Qce_34: ;}}
            else {
              {
                ErrorCode_0_sysvq0asl X60QcanRaise_2 = checkWalk_0_bufycwoyy1((&(*w_5)), xlen_15, ylen_15, n_3);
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
                    NI64 k_220 = IL64(0);
                    NB8 X60Qx_256 = nextRun_0_bufycwoyy1(w_5);
                    if  (X60Qx_256) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_220 = (*w_5).i_0;
                          NI64 j_220 = (*w_5).j_0;
                          NI64 si_220 = IL64(1);
                          NI64 sj_220 = IL64(1);
                          NI64 last_220 = ((NI64)(k_220 + (*w_5).n_0));
                          if  (k_220 < last_220) {
                            while  (NIM_TRUE) {
                              {
                                answers_3[k_220] = (xs_15[i_220] <= ys_15[j_220]);
                                i_220 = ((NI64)(i_220 + si_220));
                                j_220 = ((NI64)(j_220 + sj_220));
                                k_220 = ((NI64)(k_220 + IL64(1)));}
                              if (!(k_220 < last_220)) break;}}
                          ;
                          XC2QXB4Qlx_72: ;}
                        X60Qx_256 = nextRun_0_bufycwoyy1(w_5);
                        if (!(X60Qx_256)) break;}}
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
                      NI64 k_221 = IL64(0);
                      NB8 X60Qx_257 = nextRun_0_bufycwoyy1(w_5);
                      if  (X60Qx_257) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_221 = (*w_5).i_0;
                            NI64 j_221 = (*w_5).j_0;
                            NI64 si_221 = IL64(1);
                            NI64 sj_221 = IL64(0);
                            NI64 last_221 = ((NI64)(k_221 + (*w_5).n_0));
                            if  (k_221 < last_221) {
                              while  (NIM_TRUE) {
                                {
                                  answers_3[k_221] = (xs_15[i_221] <= ys_15[j_221]);
                                  i_221 = ((NI64)(i_221 + si_221));
                                  j_221 = ((NI64)(j_221 + sj_221));
                                  k_221 = ((NI64)(k_221 + IL64(1)));}
                                if (!(k_221 < last_221)) break;}}
                            ;
                            XC2QXB4Qlx_81: ;}
                          X60Qx_257 = nextRun_0_bufycwoyy1(w_5);
                          if (!(X60Qx_257)) break;}}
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
                        NI64 k_222 = IL64(0);
                        NB8 X60Qx_258 = nextRun_0_bufycwoyy1(w_5);
                        if  (X60Qx_258) {
                          while  (NIM_TRUE) {
                            {
                              NI64 i_222 = (*w_5).i_0;
                              NI64 j_222 = (*w_5).j_0;
                              NI64 si_222 = IL64(0);
                              NI64 sj_222 = IL64(1);
                              NI64 last_222 = ((NI64)(k_222 + (*w_5).n_0));
                              if  (k_222 < last_222) {
                                while  (NIM_TRUE) {
                                  {
                                    answers_3[k_222] = (xs_15[i_222] <= ys_15[j_222]);
                                    i_222 = ((NI64)(i_222 + si_222));
                                    j_222 = ((NI64)(j_222 + sj_222));
                                    k_222 = ((NI64)(k_222 + IL64(1)));}
                                  if (!(k_222 < last_222)) break;}}
                              ;
                              XC2QXB4Qlx_90: ;}
                            X60Qx_258 = nextRun_0_bufycwoyy1(w_5);
                            if (!(X60Qx_258)) break;}}
                        ;
                        XC2QXB4Qlx_88: ;}}
                    goto XC2QXB4Qce_84;
                    XC2QXB4Qcl_85: ;
                    {
                      {
                        NI64 k_223 = IL64(0);
                        NB8 X60Qx_259 = nextRun_0_bufycwoyy1(w_5);
                        if  (X60Qx_259) {
                          while  (NIM_TRUE) {
                            {
                              NI64 i_223 = (*w_5).i_0;
                              NI64 j_223 = (*w_5).j_0;
                              NI64 si_223 = (*w_5).si_0;
                              NI64 sj_223 = (*w_5).sj_0;
                              NI64 last_223 = ((NI64)(k_223 + (*w_5).n_0));
                              if  (k_223 < last_223) {
                                while  (NIM_TRUE) {
                                  {
                                    answers_3[k_223] = (xs_15[i_223] <= ys_15[j_223]);
                                    i_223 = ((NI64)(i_223 + si_223));
                                    j_223 = ((NI64)(j_223 + sj_223));
                                    k_223 = ((NI64)(k_223 + IL64(1)));}
                                  if (!(k_223 < last_223)) break;}}
                              ;
                              XC2QXB4Qlx_95: ;}
                            X60Qx_259 = nextRun_0_bufycwoyy1(w_5);
                            if (!(X60Qx_259)) break;}}
                        ;
                        XC2QXB4Qlx_93: ;}}
                    XC2QXB4Qce_84: ;}
                  XC2QXB4Qce_75: ;}
                XC2QXB4Qce_66: ;}}
            ;}}
        ;}}
    break;
    case IL64(6):
    {
      {
        NU16* xs_16;
        {
          {
            xs_16 = (*(&(*x_5).d_00.u16_0)).first_0;
            returnLabelX60Qh_309: ;}}
        NU16* ys_16;
        {
          {
            ys_16 = (*(&(*y_5).d_00.u16_0)).first_0;
            returnLabelX60Qh_312: ;}}
        NU16* os_13;
        {
          {
            os_13 = (*(&(*x_5).d_00.u16_0)).first_0;
            returnLabelX60Qh_315: ;}}
        NI64 xlen_16;
        {
          {
            xlen_16 = (*(&(*x_5).d_00.u16_0)).count_0;
            returnLabelX60Qh_318: ;}}
        NI64 ylen_16;
        {
          {
            ylen_16 = (*(&(*y_5).d_00.u16_0)).count_0;
            returnLabelX60Qh_321: ;}}
        NI64 olen_15;
        {
          {
            olen_15 = (*(&(*x_5).d_00.u16_0)).count_0;
            returnLabelX60Qh_324: ;}}
        if  (op_5 == IL64(6)) {
          {
            ErrorCode_0_sysvq0asl X60QcanRaise_3 = checkWalk_0_bufycwoyy1((&(*w_5)), xlen_16, ylen_16, n_3);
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
                NI64 k_224 = IL64(0);
                NB8 X60Qx_260 = nextRun_0_bufycwoyy1(w_5);
                if  (X60Qx_260) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_224 = (*w_5).i_0;
                      NI64 j_224 = (*w_5).j_0;
                      NI64 si_224 = IL64(1);
                      NI64 sj_224 = IL64(1);
                      NI64 last_224 = ((NI64)(k_224 + (*w_5).n_0));
                      if  (k_224 < last_224) {
                        while  (NIM_TRUE) {
                          {
                            answers_3[k_224] = (xs_16[i_224] == ys_16[j_224]);
                            i_224 = ((NI64)(i_224 + si_224));
                            j_224 = ((NI64)(j_224 + sj_224));
                            k_224 = ((NI64)(k_224 + IL64(1)));}
                          if (!(k_224 < last_224)) break;}}
                      ;
                      XC2QXB4Qlx_104: ;}
                    X60Qx_260 = nextRun_0_bufycwoyy1(w_5);
                    if (!(X60Qx_260)) break;}}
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
                  NI64 k_225 = IL64(0);
                  NB8 X60Qx_261 = nextRun_0_bufycwoyy1(w_5);
                  if  (X60Qx_261) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_225 = (*w_5).i_0;
                        NI64 j_225 = (*w_5).j_0;
                        NI64 si_225 = IL64(1);
                        NI64 sj_225 = IL64(0);
                        NI64 last_225 = ((NI64)(k_225 + (*w_5).n_0));
                        if  (k_225 < last_225) {
                          while  (NIM_TRUE) {
                            {
                              answers_3[k_225] = (xs_16[i_225] == ys_16[j_225]);
                              i_225 = ((NI64)(i_225 + si_225));
                              j_225 = ((NI64)(j_225 + sj_225));
                              k_225 = ((NI64)(k_225 + IL64(1)));}
                            if (!(k_225 < last_225)) break;}}
                        ;
                        XC2QXB4Qlx_113: ;}
                      X60Qx_261 = nextRun_0_bufycwoyy1(w_5);
                      if (!(X60Qx_261)) break;}}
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
                    NI64 k_226 = IL64(0);
                    NB8 X60Qx_262 = nextRun_0_bufycwoyy1(w_5);
                    if  (X60Qx_262) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_226 = (*w_5).i_0;
                          NI64 j_226 = (*w_5).j_0;
                          NI64 si_226 = IL64(0);
                          NI64 sj_226 = IL64(1);
                          NI64 last_226 = ((NI64)(k_226 + (*w_5).n_0));
                          if  (k_226 < last_226) {
                            while  (NIM_TRUE) {
                              {
                                answers_3[k_226] = (xs_16[i_226] == ys_16[j_226]);
                                i_226 = ((NI64)(i_226 + si_226));
                                j_226 = ((NI64)(j_226 + sj_226));
                                k_226 = ((NI64)(k_226 + IL64(1)));}
                              if (!(k_226 < last_226)) break;}}
                          ;
                          XC2QXB4Qlx_122: ;}
                        X60Qx_262 = nextRun_0_bufycwoyy1(w_5);
                        if (!(X60Qx_262)) break;}}
                    ;
                    XC2QXB4Qlx_120: ;}}
                goto XC2QXB4Qce_116;
                XC2QXB4Qcl_117: ;
                {
                  {
                    NI64 k_227 = IL64(0);
                    NB8 X60Qx_263 = nextRun_0_bufycwoyy1(w_5);
                    if  (X60Qx_263) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_227 = (*w_5).i_0;
                          NI64 j_227 = (*w_5).j_0;
                          NI64 si_227 = (*w_5).si_0;
                          NI64 sj_227 = (*w_5).sj_0;
                          NI64 last_227 = ((NI64)(k_227 + (*w_5).n_0));
                          if  (k_227 < last_227) {
                            while  (NIM_TRUE) {
                              {
                                answers_3[k_227] = (xs_16[i_227] == ys_16[j_227]);
                                i_227 = ((NI64)(i_227 + si_227));
                                j_227 = ((NI64)(j_227 + sj_227));
                                k_227 = ((NI64)(k_227 + IL64(1)));}
                              if (!(k_227 < last_227)) break;}}
                          ;
                          XC2QXB4Qlx_127: ;}
                        X60Qx_263 = nextRun_0_bufycwoyy1(w_5);
                        if (!(X60Qx_263)) break;}}
                    ;
                    XC2QXB4Qlx_125: ;}}
                XC2QXB4Qce_116: ;}
              XC2QXB4Qce_107: ;}
            XC2QXB4Qce_98: ;}}
        else {
          {
            if  (op_5 == IL64(7)) {
              {
                ErrorCode_0_sysvq0asl X60QcanRaise_4 = checkWalk_0_bufycwoyy1((&(*w_5)), xlen_16, ylen_16, n_3);
                if  (X60QcanRaise_4) {
                  return X60QcanRaise_4;}
                ;
                if  ((!((*w_5).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_131;}
                ;
                XC2QXB4Qcz_132: ;
                if  ((!((*w_5).sj_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_131;}
                ;
                XC2QXB4Qct_129: ;
                {
                  {
                    NI64 k_228 = IL64(0);
                    NB8 X60Qx_264 = nextRun_0_bufycwoyy1(w_5);
                    if  (X60Qx_264) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_228 = (*w_5).i_0;
                          NI64 j_228 = (*w_5).j_0;
                          NI64 si_228 = IL64(1);
                          NI64 sj_228 = IL64(1);
                          NI64 last_228 = ((NI64)(k_228 + (*w_5).n_0));
                          if  (k_228 < last_228) {
                            while  (NIM_TRUE) {
                              {
                                answers_3[k_228] = (xs_16[i_228] < ys_16[j_228]);
                                i_228 = ((NI64)(i_228 + si_228));
                                j_228 = ((NI64)(j_228 + sj_228));
                                k_228 = ((NI64)(k_228 + IL64(1)));}
                              if (!(k_228 < last_228)) break;}}
                          ;
                          XC2QXB4Qlx_136: ;}
                        X60Qx_264 = nextRun_0_bufycwoyy1(w_5);
                        if (!(X60Qx_264)) break;}}
                    ;
                    XC2QXB4Qlx_134: ;}}
                goto XC2QXB4Qce_130;
                XC2QXB4Qcl_131: ;
                {
                  if  ((!((*w_5).si_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_140;}
                  ;
                  XC2QXB4Qcz_141: ;
                  if  ((!((*w_5).sj_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_140;}
                  ;
                  XC2QXB4Qct_138: ;
                  {
                    {
                      NI64 k_229 = IL64(0);
                      NB8 X60Qx_265 = nextRun_0_bufycwoyy1(w_5);
                      if  (X60Qx_265) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_229 = (*w_5).i_0;
                            NI64 j_229 = (*w_5).j_0;
                            NI64 si_229 = IL64(1);
                            NI64 sj_229 = IL64(0);
                            NI64 last_229 = ((NI64)(k_229 + (*w_5).n_0));
                            if  (k_229 < last_229) {
                              while  (NIM_TRUE) {
                                {
                                  answers_3[k_229] = (xs_16[i_229] < ys_16[j_229]);
                                  i_229 = ((NI64)(i_229 + si_229));
                                  j_229 = ((NI64)(j_229 + sj_229));
                                  k_229 = ((NI64)(k_229 + IL64(1)));}
                                if (!(k_229 < last_229)) break;}}
                            ;
                            XC2QXB4Qlx_145: ;}
                          X60Qx_265 = nextRun_0_bufycwoyy1(w_5);
                          if (!(X60Qx_265)) break;}}
                      ;
                      XC2QXB4Qlx_143: ;}}
                  goto XC2QXB4Qce_139;
                  XC2QXB4Qcl_140: ;
                  {
                    if  ((!((*w_5).si_0 == IL64(0)))) {
                      goto XC2QXB4Qcl_149;}
                    ;
                    XC2QXB4Qcz_150: ;
                    if  ((!((*w_5).sj_0 == IL64(1)))) {
                      goto XC2QXB4Qcl_149;}
                    ;
                    XC2QXB4Qct_147: ;
                    {
                      {
                        NI64 k_230 = IL64(0);
                        NB8 X60Qx_266 = nextRun_0_bufycwoyy1(w_5);
                        if  (X60Qx_266) {
                          while  (NIM_TRUE) {
                            {
                              NI64 i_230 = (*w_5).i_0;
                              NI64 j_230 = (*w_5).j_0;
                              NI64 si_230 = IL64(0);
                              NI64 sj_230 = IL64(1);
                              NI64 last_230 = ((NI64)(k_230 + (*w_5).n_0));
                              if  (k_230 < last_230) {
                                while  (NIM_TRUE) {
                                  {
                                    answers_3[k_230] = (xs_16[i_230] < ys_16[j_230]);
                                    i_230 = ((NI64)(i_230 + si_230));
                                    j_230 = ((NI64)(j_230 + sj_230));
                                    k_230 = ((NI64)(k_230 + IL64(1)));}
                                  if (!(k_230 < last_230)) break;}}
                              ;
                              XC2QXB4Qlx_154: ;}
                            X60Qx_266 = nextRun_0_bufycwoyy1(w_5);
                            if (!(X60Qx_266)) break;}}
                        ;
                        XC2QXB4Qlx_152: ;}}
                    goto XC2QXB4Qce_148;
                    XC2QXB4Qcl_149: ;
                    {
                      {
                        NI64 k_231 = IL64(0);
                        NB8 X60Qx_267 = nextRun_0_bufycwoyy1(w_5);
                        if  (X60Qx_267) {
                          while  (NIM_TRUE) {
                            {
                              NI64 i_231 = (*w_5).i_0;
                              NI64 j_231 = (*w_5).j_0;
                              NI64 si_231 = (*w_5).si_0;
                              NI64 sj_231 = (*w_5).sj_0;
                              NI64 last_231 = ((NI64)(k_231 + (*w_5).n_0));
                              if  (k_231 < last_231) {
                                while  (NIM_TRUE) {
                                  {
                                    answers_3[k_231] = (xs_16[i_231] < ys_16[j_231]);
                                    i_231 = ((NI64)(i_231 + si_231));
                                    j_231 = ((NI64)(j_231 + sj_231));
                                    k_231 = ((NI64)(k_231 + IL64(1)));}
                                  if (!(k_231 < last_231)) break;}}
                              ;
                              XC2QXB4Qlx_159: ;}
                            X60Qx_267 = nextRun_0_bufycwoyy1(w_5);
                            if (!(X60Qx_267)) break;}}
                        ;
                        XC2QXB4Qlx_157: ;}}
                    XC2QXB4Qce_148: ;}
                  XC2QXB4Qce_139: ;}
                XC2QXB4Qce_130: ;}}
            else {
              {
                ErrorCode_0_sysvq0asl X60QcanRaise_5 = checkWalk_0_bufycwoyy1((&(*w_5)), xlen_16, ylen_16, n_3);
                if  (X60QcanRaise_5) {
                  return X60QcanRaise_5;}
                ;
                if  ((!((*w_5).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_163;}
                ;
                XC2QXB4Qcz_164: ;
                if  ((!((*w_5).sj_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_163;}
                ;
                XC2QXB4Qct_161: ;
                {
                  {
                    NI64 k_232 = IL64(0);
                    NB8 X60Qx_268 = nextRun_0_bufycwoyy1(w_5);
                    if  (X60Qx_268) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_232 = (*w_5).i_0;
                          NI64 j_232 = (*w_5).j_0;
                          NI64 si_232 = IL64(1);
                          NI64 sj_232 = IL64(1);
                          NI64 last_232 = ((NI64)(k_232 + (*w_5).n_0));
                          if  (k_232 < last_232) {
                            while  (NIM_TRUE) {
                              {
                                answers_3[k_232] = (xs_16[i_232] <= ys_16[j_232]);
                                i_232 = ((NI64)(i_232 + si_232));
                                j_232 = ((NI64)(j_232 + sj_232));
                                k_232 = ((NI64)(k_232 + IL64(1)));}
                              if (!(k_232 < last_232)) break;}}
                          ;
                          XC2QXB4Qlx_168: ;}
                        X60Qx_268 = nextRun_0_bufycwoyy1(w_5);
                        if (!(X60Qx_268)) break;}}
                    ;
                    XC2QXB4Qlx_166: ;}}
                goto XC2QXB4Qce_162;
                XC2QXB4Qcl_163: ;
                {
                  if  ((!((*w_5).si_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_172;}
                  ;
                  XC2QXB4Qcz_173: ;
                  if  ((!((*w_5).sj_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_172;}
                  ;
                  XC2QXB4Qct_170: ;
                  {
                    {
                      NI64 k_233 = IL64(0);
                      NB8 X60Qx_269 = nextRun_0_bufycwoyy1(w_5);
                      if  (X60Qx_269) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_233 = (*w_5).i_0;
                            NI64 j_233 = (*w_5).j_0;
                            NI64 si_233 = IL64(1);
                            NI64 sj_233 = IL64(0);
                            NI64 last_233 = ((NI64)(k_233 + (*w_5).n_0));
                            if  (k_233 < last_233) {
                              while  (NIM_TRUE) {
                                {
                                  answers_3[k_233] = (xs_16[i_233] <= ys_16[j_233]);
                                  i_233 = ((NI64)(i_233 + si_233));
                                  j_233 = ((NI64)(j_233 + sj_233));
                                  k_233 = ((NI64)(k_233 + IL64(1)));}
                                if (!(k_233 < last_233)) break;}}
                            ;
                            XC2QXB4Qlx_177: ;}
                          X60Qx_269 = nextRun_0_bufycwoyy1(w_5);
                          if (!(X60Qx_269)) break;}}
                      ;
                      XC2QXB4Qlx_175: ;}}
                  goto XC2QXB4Qce_171;
                  XC2QXB4Qcl_172: ;
                  {
                    if  ((!((*w_5).si_0 == IL64(0)))) {
                      goto XC2QXB4Qcl_181;}
                    ;
                    XC2QXB4Qcz_182: ;
                    if  ((!((*w_5).sj_0 == IL64(1)))) {
                      goto XC2QXB4Qcl_181;}
                    ;
                    XC2QXB4Qct_179: ;
                    {
                      {
                        NI64 k_234 = IL64(0);
                        NB8 X60Qx_270 = nextRun_0_bufycwoyy1(w_5);
                        if  (X60Qx_270) {
                          while  (NIM_TRUE) {
                            {
                              NI64 i_234 = (*w_5).i_0;
                              NI64 j_234 = (*w_5).j_0;
                              NI64 si_234 = IL64(0);
                              NI64 sj_234 = IL64(1);
                              NI64 last_234 = ((NI64)(k_234 + (*w_5).n_0));
                              if  (k_234 < last_234) {
                                while  (NIM_TRUE) {
                                  {
                                    answers_3[k_234] = (xs_16[i_234] <= ys_16[j_234]);
                                    i_234 = ((NI64)(i_234 + si_234));
                                    j_234 = ((NI64)(j_234 + sj_234));
                                    k_234 = ((NI64)(k_234 + IL64(1)));}
                                  if (!(k_234 < last_234)) break;}}
                              ;
                              XC2QXB4Qlx_186: ;}
                            X60Qx_270 = nextRun_0_bufycwoyy1(w_5);
                            if (!(X60Qx_270)) break;}}
                        ;
                        XC2QXB4Qlx_184: ;}}
                    goto XC2QXB4Qce_180;
                    XC2QXB4Qcl_181: ;
                    {
                      {
                        NI64 k_235 = IL64(0);
                        NB8 X60Qx_271 = nextRun_0_bufycwoyy1(w_5);
                        if  (X60Qx_271) {
                          while  (NIM_TRUE) {
                            {
                              NI64 i_235 = (*w_5).i_0;
                              NI64 j_235 = (*w_5).j_0;
                              NI64 si_235 = (*w_5).si_0;
                              NI64 sj_235 = (*w_5).sj_0;
                              NI64 last_235 = ((NI64)(k_235 + (*w_5).n_0));
                              if  (k_235 < last_235) {
                                while  (NIM_TRUE) {
                                  {
                                    answers_3[k_235] = (xs_16[i_235] <= ys_16[j_235]);
                                    i_235 = ((NI64)(i_235 + si_235));
                                    j_235 = ((NI64)(j_235 + sj_235));
                                    k_235 = ((NI64)(k_235 + IL64(1)));}
                                  if (!(k_235 < last_235)) break;}}
                              ;
                              XC2QXB4Qlx_191: ;}
                            X60Qx_271 = nextRun_0_bufycwoyy1(w_5);
                            if (!(X60Qx_271)) break;}}
                        ;
                        XC2QXB4Qlx_189: ;}}
                    XC2QXB4Qce_180: ;}
                  XC2QXB4Qce_171: ;}
                XC2QXB4Qce_162: ;}}
            ;}}
        ;}}
    break;
    case IL64(7):
    {
      {
        NU32* xs_17;
        {
          {
            xs_17 = (*(&(*x_5).d_00.u32_0)).first_0;
            returnLabelX60Qh_327: ;}}
        NU32* ys_17;
        {
          {
            ys_17 = (*(&(*y_5).d_00.u32_0)).first_0;
            returnLabelX60Qh_330: ;}}
        NU32* os_14;
        {
          {
            os_14 = (*(&(*x_5).d_00.u32_0)).first_0;
            returnLabelX60Qh_333: ;}}
        NI64 xlen_17;
        {
          {
            xlen_17 = (*(&(*x_5).d_00.u32_0)).count_0;
            returnLabelX60Qh_336: ;}}
        NI64 ylen_17;
        {
          {
            ylen_17 = (*(&(*y_5).d_00.u32_0)).count_0;
            returnLabelX60Qh_339: ;}}
        NI64 olen_16;
        {
          {
            olen_16 = (*(&(*x_5).d_00.u32_0)).count_0;
            returnLabelX60Qh_342: ;}}
        if  (op_5 == IL64(6)) {
          {
            ErrorCode_0_sysvq0asl X60QcanRaise_6 = checkWalk_0_bufycwoyy1((&(*w_5)), xlen_17, ylen_17, n_3);
            if  (X60QcanRaise_6) {
              return X60QcanRaise_6;}
            ;
            if  ((!((*w_5).si_0 == IL64(1)))) {
              goto XC2QXB4Qcl_195;}
            ;
            XC2QXB4Qcz_196: ;
            if  ((!((*w_5).sj_0 == IL64(1)))) {
              goto XC2QXB4Qcl_195;}
            ;
            XC2QXB4Qct_193: ;
            {
              {
                NI64 k_236 = IL64(0);
                NB8 X60Qx_272 = nextRun_0_bufycwoyy1(w_5);
                if  (X60Qx_272) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_236 = (*w_5).i_0;
                      NI64 j_236 = (*w_5).j_0;
                      NI64 si_236 = IL64(1);
                      NI64 sj_236 = IL64(1);
                      NI64 last_236 = ((NI64)(k_236 + (*w_5).n_0));
                      if  (k_236 < last_236) {
                        while  (NIM_TRUE) {
                          {
                            answers_3[k_236] = (xs_17[i_236] == ys_17[j_236]);
                            i_236 = ((NI64)(i_236 + si_236));
                            j_236 = ((NI64)(j_236 + sj_236));
                            k_236 = ((NI64)(k_236 + IL64(1)));}
                          if (!(k_236 < last_236)) break;}}
                      ;
                      XC2QXB4Qlx_200: ;}
                    X60Qx_272 = nextRun_0_bufycwoyy1(w_5);
                    if (!(X60Qx_272)) break;}}
                ;
                XC2QXB4Qlx_198: ;}}
            goto XC2QXB4Qce_194;
            XC2QXB4Qcl_195: ;
            {
              if  ((!((*w_5).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_204;}
              ;
              XC2QXB4Qcz_205: ;
              if  ((!((*w_5).sj_0 == IL64(0)))) {
                goto XC2QXB4Qcl_204;}
              ;
              XC2QXB4Qct_202: ;
              {
                {
                  NI64 k_237 = IL64(0);
                  NB8 X60Qx_273 = nextRun_0_bufycwoyy1(w_5);
                  if  (X60Qx_273) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_237 = (*w_5).i_0;
                        NI64 j_237 = (*w_5).j_0;
                        NI64 si_237 = IL64(1);
                        NI64 sj_237 = IL64(0);
                        NI64 last_237 = ((NI64)(k_237 + (*w_5).n_0));
                        if  (k_237 < last_237) {
                          while  (NIM_TRUE) {
                            {
                              answers_3[k_237] = (xs_17[i_237] == ys_17[j_237]);
                              i_237 = ((NI64)(i_237 + si_237));
                              j_237 = ((NI64)(j_237 + sj_237));
                              k_237 = ((NI64)(k_237 + IL64(1)));}
                            if (!(k_237 < last_237)) break;}}
                        ;
                        XC2QXB4Qlx_209: ;}
                      X60Qx_273 = nextRun_0_bufycwoyy1(w_5);
                      if (!(X60Qx_273)) break;}}
                  ;
                  XC2QXB4Qlx_207: ;}}
              goto XC2QXB4Qce_203;
              XC2QXB4Qcl_204: ;
              {
                if  ((!((*w_5).si_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_213;}
                ;
                XC2QXB4Qcz_214: ;
                if  ((!((*w_5).sj_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_213;}
                ;
                XC2QXB4Qct_211: ;
                {
                  {
                    NI64 k_238 = IL64(0);
                    NB8 X60Qx_274 = nextRun_0_bufycwoyy1(w_5);
                    if  (X60Qx_274) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_238 = (*w_5).i_0;
                          NI64 j_238 = (*w_5).j_0;
                          NI64 si_238 = IL64(0);
                          NI64 sj_238 = IL64(1);
                          NI64 last_238 = ((NI64)(k_238 + (*w_5).n_0));
                          if  (k_238 < last_238) {
                            while  (NIM_TRUE) {
                              {
                                answers_3[k_238] = (xs_17[i_238] == ys_17[j_238]);
                                i_238 = ((NI64)(i_238 + si_238));
                                j_238 = ((NI64)(j_238 + sj_238));
                                k_238 = ((NI64)(k_238 + IL64(1)));}
                              if (!(k_238 < last_238)) break;}}
                          ;
                          XC2QXB4Qlx_218: ;}
                        X60Qx_274 = nextRun_0_bufycwoyy1(w_5);
                        if (!(X60Qx_274)) break;}}
                    ;
                    XC2QXB4Qlx_216: ;}}
                goto XC2QXB4Qce_212;
                XC2QXB4Qcl_213: ;
                {
                  {
                    NI64 k_239 = IL64(0);
                    NB8 X60Qx_275 = nextRun_0_bufycwoyy1(w_5);
                    if  (X60Qx_275) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_239 = (*w_5).i_0;
                          NI64 j_239 = (*w_5).j_0;
                          NI64 si_239 = (*w_5).si_0;
                          NI64 sj_239 = (*w_5).sj_0;
                          NI64 last_239 = ((NI64)(k_239 + (*w_5).n_0));
                          if  (k_239 < last_239) {
                            while  (NIM_TRUE) {
                              {
                                answers_3[k_239] = (xs_17[i_239] == ys_17[j_239]);
                                i_239 = ((NI64)(i_239 + si_239));
                                j_239 = ((NI64)(j_239 + sj_239));
                                k_239 = ((NI64)(k_239 + IL64(1)));}
                              if (!(k_239 < last_239)) break;}}
                          ;
                          XC2QXB4Qlx_223: ;}
                        X60Qx_275 = nextRun_0_bufycwoyy1(w_5);
                        if (!(X60Qx_275)) break;}}
                    ;
                    XC2QXB4Qlx_221: ;}}
                XC2QXB4Qce_212: ;}
              XC2QXB4Qce_203: ;}
            XC2QXB4Qce_194: ;}}
        else {
          {
            if  (op_5 == IL64(7)) {
              {
                ErrorCode_0_sysvq0asl X60QcanRaise_7 = checkWalk_0_bufycwoyy1((&(*w_5)), xlen_17, ylen_17, n_3);
                if  (X60QcanRaise_7) {
                  return X60QcanRaise_7;}
                ;
                if  ((!((*w_5).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_227;}
                ;
                XC2QXB4Qcz_228: ;
                if  ((!((*w_5).sj_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_227;}
                ;
                XC2QXB4Qct_225: ;
                {
                  {
                    NI64 k_240 = IL64(0);
                    NB8 X60Qx_276 = nextRun_0_bufycwoyy1(w_5);
                    if  (X60Qx_276) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_240 = (*w_5).i_0;
                          NI64 j_240 = (*w_5).j_0;
                          NI64 si_240 = IL64(1);
                          NI64 sj_240 = IL64(1);
                          NI64 last_240 = ((NI64)(k_240 + (*w_5).n_0));
                          if  (k_240 < last_240) {
                            while  (NIM_TRUE) {
                              {
                                answers_3[k_240] = (xs_17[i_240] < ys_17[j_240]);
                                i_240 = ((NI64)(i_240 + si_240));
                                j_240 = ((NI64)(j_240 + sj_240));
                                k_240 = ((NI64)(k_240 + IL64(1)));}
                              if (!(k_240 < last_240)) break;}}
                          ;
                          XC2QXB4Qlx_232: ;}
                        X60Qx_276 = nextRun_0_bufycwoyy1(w_5);
                        if (!(X60Qx_276)) break;}}
                    ;
                    XC2QXB4Qlx_230: ;}}
                goto XC2QXB4Qce_226;
                XC2QXB4Qcl_227: ;
                {
                  if  ((!((*w_5).si_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_236;}
                  ;
                  XC2QXB4Qcz_237: ;
                  if  ((!((*w_5).sj_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_236;}
                  ;
                  XC2QXB4Qct_234: ;
                  {
                    {
                      NI64 k_241 = IL64(0);
                      NB8 X60Qx_277 = nextRun_0_bufycwoyy1(w_5);
                      if  (X60Qx_277) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_241 = (*w_5).i_0;
                            NI64 j_241 = (*w_5).j_0;
                            NI64 si_241 = IL64(1);
                            NI64 sj_241 = IL64(0);
                            NI64 last_241 = ((NI64)(k_241 + (*w_5).n_0));
                            if  (k_241 < last_241) {
                              while  (NIM_TRUE) {
                                {
                                  answers_3[k_241] = (xs_17[i_241] < ys_17[j_241]);
                                  i_241 = ((NI64)(i_241 + si_241));
                                  j_241 = ((NI64)(j_241 + sj_241));
                                  k_241 = ((NI64)(k_241 + IL64(1)));}
                                if (!(k_241 < last_241)) break;}}
                            ;
                            XC2QXB4Qlx_241: ;}
                          X60Qx_277 = nextRun_0_bufycwoyy1(w_5);
                          if (!(X60Qx_277)) break;}}
                      ;
                      XC2QXB4Qlx_239: ;}}
                  goto XC2QXB4Qce_235;
                  XC2QXB4Qcl_236: ;
                  {
                    if  ((!((*w_5).si_0 == IL64(0)))) {
                      goto XC2QXB4Qcl_245;}
                    ;
                    XC2QXB4Qcz_246: ;
                    if  ((!((*w_5).sj_0 == IL64(1)))) {
                      goto XC2QXB4Qcl_245;}
                    ;
                    XC2QXB4Qct_243: ;
                    {
                      {
                        NI64 k_242 = IL64(0);
                        NB8 X60Qx_278 = nextRun_0_bufycwoyy1(w_5);
                        if  (X60Qx_278) {
                          while  (NIM_TRUE) {
                            {
                              NI64 i_242 = (*w_5).i_0;
                              NI64 j_242 = (*w_5).j_0;
                              NI64 si_242 = IL64(0);
                              NI64 sj_242 = IL64(1);
                              NI64 last_242 = ((NI64)(k_242 + (*w_5).n_0));
                              if  (k_242 < last_242) {
                                while  (NIM_TRUE) {
                                  {
                                    answers_3[k_242] = (xs_17[i_242] < ys_17[j_242]);
                                    i_242 = ((NI64)(i_242 + si_242));
                                    j_242 = ((NI64)(j_242 + sj_242));
                                    k_242 = ((NI64)(k_242 + IL64(1)));}
                                  if (!(k_242 < last_242)) break;}}
                              ;
                              XC2QXB4Qlx_250: ;}
                            X60Qx_278 = nextRun_0_bufycwoyy1(w_5);
                            if (!(X60Qx_278)) break;}}
                        ;
                        XC2QXB4Qlx_248: ;}}
                    goto XC2QXB4Qce_244;
                    XC2QXB4Qcl_245: ;
                    {
                      {
                        NI64 k_243 = IL64(0);
                        NB8 X60Qx_279 = nextRun_0_bufycwoyy1(w_5);
                        if  (X60Qx_279) {
                          while  (NIM_TRUE) {
                            {
                              NI64 i_243 = (*w_5).i_0;
                              NI64 j_243 = (*w_5).j_0;
                              NI64 si_243 = (*w_5).si_0;
                              NI64 sj_243 = (*w_5).sj_0;
                              NI64 last_243 = ((NI64)(k_243 + (*w_5).n_0));
                              if  (k_243 < last_243) {
                                while  (NIM_TRUE) {
                                  {
                                    answers_3[k_243] = (xs_17[i_243] < ys_17[j_243]);
                                    i_243 = ((NI64)(i_243 + si_243));
                                    j_243 = ((NI64)(j_243 + sj_243));
                                    k_243 = ((NI64)(k_243 + IL64(1)));}
                                  if (!(k_243 < last_243)) break;}}
                              ;
                              XC2QXB4Qlx_255: ;}
                            X60Qx_279 = nextRun_0_bufycwoyy1(w_5);
                            if (!(X60Qx_279)) break;}}
                        ;
                        XC2QXB4Qlx_253: ;}}
                    XC2QXB4Qce_244: ;}
                  XC2QXB4Qce_235: ;}
                XC2QXB4Qce_226: ;}}
            else {
              {
                ErrorCode_0_sysvq0asl X60QcanRaise_8 = checkWalk_0_bufycwoyy1((&(*w_5)), xlen_17, ylen_17, n_3);
                if  (X60QcanRaise_8) {
                  return X60QcanRaise_8;}
                ;
                if  ((!((*w_5).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_259;}
                ;
                XC2QXB4Qcz_260: ;
                if  ((!((*w_5).sj_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_259;}
                ;
                XC2QXB4Qct_257: ;
                {
                  {
                    NI64 k_244 = IL64(0);
                    NB8 X60Qx_280 = nextRun_0_bufycwoyy1(w_5);
                    if  (X60Qx_280) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_244 = (*w_5).i_0;
                          NI64 j_244 = (*w_5).j_0;
                          NI64 si_244 = IL64(1);
                          NI64 sj_244 = IL64(1);
                          NI64 last_244 = ((NI64)(k_244 + (*w_5).n_0));
                          if  (k_244 < last_244) {
                            while  (NIM_TRUE) {
                              {
                                answers_3[k_244] = (xs_17[i_244] <= ys_17[j_244]);
                                i_244 = ((NI64)(i_244 + si_244));
                                j_244 = ((NI64)(j_244 + sj_244));
                                k_244 = ((NI64)(k_244 + IL64(1)));}
                              if (!(k_244 < last_244)) break;}}
                          ;
                          XC2QXB4Qlx_264: ;}
                        X60Qx_280 = nextRun_0_bufycwoyy1(w_5);
                        if (!(X60Qx_280)) break;}}
                    ;
                    XC2QXB4Qlx_262: ;}}
                goto XC2QXB4Qce_258;
                XC2QXB4Qcl_259: ;
                {
                  if  ((!((*w_5).si_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_268;}
                  ;
                  XC2QXB4Qcz_269: ;
                  if  ((!((*w_5).sj_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_268;}
                  ;
                  XC2QXB4Qct_266: ;
                  {
                    {
                      NI64 k_245 = IL64(0);
                      NB8 X60Qx_281 = nextRun_0_bufycwoyy1(w_5);
                      if  (X60Qx_281) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_245 = (*w_5).i_0;
                            NI64 j_245 = (*w_5).j_0;
                            NI64 si_245 = IL64(1);
                            NI64 sj_245 = IL64(0);
                            NI64 last_245 = ((NI64)(k_245 + (*w_5).n_0));
                            if  (k_245 < last_245) {
                              while  (NIM_TRUE) {
                                {
                                  answers_3[k_245] = (xs_17[i_245] <= ys_17[j_245]);
                                  i_245 = ((NI64)(i_245 + si_245));
                                  j_245 = ((NI64)(j_245 + sj_245));
                                  k_245 = ((NI64)(k_245 + IL64(1)));}
                                if (!(k_245 < last_245)) break;}}
                            ;
                            XC2QXB4Qlx_273: ;}
                          X60Qx_281 = nextRun_0_bufycwoyy1(w_5);
                          if (!(X60Qx_281)) break;}}
                      ;
                      XC2QXB4Qlx_271: ;}}
                  goto XC2QXB4Qce_267;
                  XC2QXB4Qcl_268: ;
                  {
                    if  ((!((*w_5).si_0 == IL64(0)))) {
                      goto XC2QXB4Qcl_277;}
                    ;
                    XC2QXB4Qcz_278: ;
                    if  ((!((*w_5).sj_0 == IL64(1)))) {
                      goto XC2QXB4Qcl_277;}
                    ;
                    XC2QXB4Qct_275: ;
                    {
                      {
                        NI64 k_246 = IL64(0);
                        NB8 X60Qx_282 = nextRun_0_bufycwoyy1(w_5);
                        if  (X60Qx_282) {
                          while  (NIM_TRUE) {
                            {
                              NI64 i_246 = (*w_5).i_0;
                              NI64 j_246 = (*w_5).j_0;
                              NI64 si_246 = IL64(0);
                              NI64 sj_246 = IL64(1);
                              NI64 last_246 = ((NI64)(k_246 + (*w_5).n_0));
                              if  (k_246 < last_246) {
                                while  (NIM_TRUE) {
                                  {
                                    answers_3[k_246] = (xs_17[i_246] <= ys_17[j_246]);
                                    i_246 = ((NI64)(i_246 + si_246));
                                    j_246 = ((NI64)(j_246 + sj_246));
                                    k_246 = ((NI64)(k_246 + IL64(1)));}
                                  if (!(k_246 < last_246)) break;}}
                              ;
                              XC2QXB4Qlx_282: ;}
                            X60Qx_282 = nextRun_0_bufycwoyy1(w_5);
                            if (!(X60Qx_282)) break;}}
                        ;
                        XC2QXB4Qlx_280: ;}}
                    goto XC2QXB4Qce_276;
                    XC2QXB4Qcl_277: ;
                    {
                      {
                        NI64 k_247 = IL64(0);
                        NB8 X60Qx_283 = nextRun_0_bufycwoyy1(w_5);
                        if  (X60Qx_283) {
                          while  (NIM_TRUE) {
                            {
                              NI64 i_247 = (*w_5).i_0;
                              NI64 j_247 = (*w_5).j_0;
                              NI64 si_247 = (*w_5).si_0;
                              NI64 sj_247 = (*w_5).sj_0;
                              NI64 last_247 = ((NI64)(k_247 + (*w_5).n_0));
                              if  (k_247 < last_247) {
                                while  (NIM_TRUE) {
                                  {
                                    answers_3[k_247] = (xs_17[i_247] <= ys_17[j_247]);
                                    i_247 = ((NI64)(i_247 + si_247));
                                    j_247 = ((NI64)(j_247 + sj_247));
                                    k_247 = ((NI64)(k_247 + IL64(1)));}
                                  if (!(k_247 < last_247)) break;}}
                              ;
                              XC2QXB4Qlx_287: ;}
                            X60Qx_283 = nextRun_0_bufycwoyy1(w_5);
                            if (!(X60Qx_283)) break;}}
                        ;
                        XC2QXB4Qlx_285: ;}}
                    XC2QXB4Qce_276: ;}
                  XC2QXB4Qce_267: ;}
                XC2QXB4Qce_258: ;}}
            ;}}
        ;}}
    break;
    case IL64(8):
    {
      {
        NU64* xs_18;
        {
          {
            xs_18 = (*(&(*x_5).d_00.u64_0)).first_0;
            returnLabelX60Qh_345: ;}}
        NU64* ys_18;
        {
          {
            ys_18 = (*(&(*y_5).d_00.u64_0)).first_0;
            returnLabelX60Qh_348: ;}}
        NU64* os_15;
        {
          {
            os_15 = (*(&(*x_5).d_00.u64_0)).first_0;
            returnLabelX60Qh_351: ;}}
        NI64 xlen_18;
        {
          {
            xlen_18 = (*(&(*x_5).d_00.u64_0)).count_0;
            returnLabelX60Qh_354: ;}}
        NI64 ylen_18;
        {
          {
            ylen_18 = (*(&(*y_5).d_00.u64_0)).count_0;
            returnLabelX60Qh_357: ;}}
        NI64 olen_17;
        {
          {
            olen_17 = (*(&(*x_5).d_00.u64_0)).count_0;
            returnLabelX60Qh_360: ;}}
        if  (op_5 == IL64(6)) {
          {
            ErrorCode_0_sysvq0asl X60QcanRaise_9 = checkWalk_0_bufycwoyy1((&(*w_5)), xlen_18, ylen_18, n_3);
            if  (X60QcanRaise_9) {
              return X60QcanRaise_9;}
            ;
            if  ((!((*w_5).si_0 == IL64(1)))) {
              goto XC2QXB4Qcl_291;}
            ;
            XC2QXB4Qcz_292: ;
            if  ((!((*w_5).sj_0 == IL64(1)))) {
              goto XC2QXB4Qcl_291;}
            ;
            XC2QXB4Qct_289: ;
            {
              {
                NI64 k_248 = IL64(0);
                NB8 X60Qx_284 = nextRun_0_bufycwoyy1(w_5);
                if  (X60Qx_284) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_248 = (*w_5).i_0;
                      NI64 j_248 = (*w_5).j_0;
                      NI64 si_248 = IL64(1);
                      NI64 sj_248 = IL64(1);
                      NI64 last_248 = ((NI64)(k_248 + (*w_5).n_0));
                      if  (k_248 < last_248) {
                        while  (NIM_TRUE) {
                          {
                            answers_3[k_248] = (xs_18[i_248] == ys_18[j_248]);
                            i_248 = ((NI64)(i_248 + si_248));
                            j_248 = ((NI64)(j_248 + sj_248));
                            k_248 = ((NI64)(k_248 + IL64(1)));}
                          if (!(k_248 < last_248)) break;}}
                      ;
                      XC2QXB4Qlx_296: ;}
                    X60Qx_284 = nextRun_0_bufycwoyy1(w_5);
                    if (!(X60Qx_284)) break;}}
                ;
                XC2QXB4Qlx_294: ;}}
            goto XC2QXB4Qce_290;
            XC2QXB4Qcl_291: ;
            {
              if  ((!((*w_5).si_0 == IL64(1)))) {
                goto XC2QXB4Qcl_300;}
              ;
              XC2QXB4Qcz_301: ;
              if  ((!((*w_5).sj_0 == IL64(0)))) {
                goto XC2QXB4Qcl_300;}
              ;
              XC2QXB4Qct_298: ;
              {
                {
                  NI64 k_249 = IL64(0);
                  NB8 X60Qx_285 = nextRun_0_bufycwoyy1(w_5);
                  if  (X60Qx_285) {
                    while  (NIM_TRUE) {
                      {
                        NI64 i_249 = (*w_5).i_0;
                        NI64 j_249 = (*w_5).j_0;
                        NI64 si_249 = IL64(1);
                        NI64 sj_249 = IL64(0);
                        NI64 last_249 = ((NI64)(k_249 + (*w_5).n_0));
                        if  (k_249 < last_249) {
                          while  (NIM_TRUE) {
                            {
                              answers_3[k_249] = (xs_18[i_249] == ys_18[j_249]);
                              i_249 = ((NI64)(i_249 + si_249));
                              j_249 = ((NI64)(j_249 + sj_249));
                              k_249 = ((NI64)(k_249 + IL64(1)));}
                            if (!(k_249 < last_249)) break;}}
                        ;
                        XC2QXB4Qlx_305: ;}
                      X60Qx_285 = nextRun_0_bufycwoyy1(w_5);
                      if (!(X60Qx_285)) break;}}
                  ;
                  XC2QXB4Qlx_303: ;}}
              goto XC2QXB4Qce_299;
              XC2QXB4Qcl_300: ;
              {
                if  ((!((*w_5).si_0 == IL64(0)))) {
                  goto XC2QXB4Qcl_309;}
                ;
                XC2QXB4Qcz_310: ;
                if  ((!((*w_5).sj_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_309;}
                ;
                XC2QXB4Qct_307: ;
                {
                  {
                    NI64 k_250 = IL64(0);
                    NB8 X60Qx_286 = nextRun_0_bufycwoyy1(w_5);
                    if  (X60Qx_286) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_250 = (*w_5).i_0;
                          NI64 j_250 = (*w_5).j_0;
                          NI64 si_250 = IL64(0);
                          NI64 sj_250 = IL64(1);
                          NI64 last_250 = ((NI64)(k_250 + (*w_5).n_0));
                          if  (k_250 < last_250) {
                            while  (NIM_TRUE) {
                              {
                                answers_3[k_250] = (xs_18[i_250] == ys_18[j_250]);
                                i_250 = ((NI64)(i_250 + si_250));
                                j_250 = ((NI64)(j_250 + sj_250));
                                k_250 = ((NI64)(k_250 + IL64(1)));}
                              if (!(k_250 < last_250)) break;}}
                          ;
                          XC2QXB4Qlx_314: ;}
                        X60Qx_286 = nextRun_0_bufycwoyy1(w_5);
                        if (!(X60Qx_286)) break;}}
                    ;
                    XC2QXB4Qlx_312: ;}}
                goto XC2QXB4Qce_308;
                XC2QXB4Qcl_309: ;
                {
                  {
                    NI64 k_251 = IL64(0);
                    NB8 X60Qx_287 = nextRun_0_bufycwoyy1(w_5);
                    if  (X60Qx_287) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_251 = (*w_5).i_0;
                          NI64 j_251 = (*w_5).j_0;
                          NI64 si_251 = (*w_5).si_0;
                          NI64 sj_251 = (*w_5).sj_0;
                          NI64 last_251 = ((NI64)(k_251 + (*w_5).n_0));
                          if  (k_251 < last_251) {
                            while  (NIM_TRUE) {
                              {
                                answers_3[k_251] = (xs_18[i_251] == ys_18[j_251]);
                                i_251 = ((NI64)(i_251 + si_251));
                                j_251 = ((NI64)(j_251 + sj_251));
                                k_251 = ((NI64)(k_251 + IL64(1)));}
                              if (!(k_251 < last_251)) break;}}
                          ;
                          XC2QXB4Qlx_319: ;}
                        X60Qx_287 = nextRun_0_bufycwoyy1(w_5);
                        if (!(X60Qx_287)) break;}}
                    ;
                    XC2QXB4Qlx_317: ;}}
                XC2QXB4Qce_308: ;}
              XC2QXB4Qce_299: ;}
            XC2QXB4Qce_290: ;}}
        else {
          {
            if  (op_5 == IL64(7)) {
              {
                ErrorCode_0_sysvq0asl X60QcanRaise_10 = checkWalk_0_bufycwoyy1((&(*w_5)), xlen_18, ylen_18, n_3);
                if  (X60QcanRaise_10) {
                  return X60QcanRaise_10;}
                ;
                if  ((!((*w_5).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_323;}
                ;
                XC2QXB4Qcz_324: ;
                if  ((!((*w_5).sj_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_323;}
                ;
                XC2QXB4Qct_321: ;
                {
                  {
                    NI64 k_252 = IL64(0);
                    NB8 X60Qx_288 = nextRun_0_bufycwoyy1(w_5);
                    if  (X60Qx_288) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_252 = (*w_5).i_0;
                          NI64 j_252 = (*w_5).j_0;
                          NI64 si_252 = IL64(1);
                          NI64 sj_252 = IL64(1);
                          NI64 last_252 = ((NI64)(k_252 + (*w_5).n_0));
                          if  (k_252 < last_252) {
                            while  (NIM_TRUE) {
                              {
                                answers_3[k_252] = (xs_18[i_252] < ys_18[j_252]);
                                i_252 = ((NI64)(i_252 + si_252));
                                j_252 = ((NI64)(j_252 + sj_252));
                                k_252 = ((NI64)(k_252 + IL64(1)));}
                              if (!(k_252 < last_252)) break;}}
                          ;
                          XC2QXB4Qlx_328: ;}
                        X60Qx_288 = nextRun_0_bufycwoyy1(w_5);
                        if (!(X60Qx_288)) break;}}
                    ;
                    XC2QXB4Qlx_326: ;}}
                goto XC2QXB4Qce_322;
                XC2QXB4Qcl_323: ;
                {
                  if  ((!((*w_5).si_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_332;}
                  ;
                  XC2QXB4Qcz_333: ;
                  if  ((!((*w_5).sj_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_332;}
                  ;
                  XC2QXB4Qct_330: ;
                  {
                    {
                      NI64 k_253 = IL64(0);
                      NB8 X60Qx_289 = nextRun_0_bufycwoyy1(w_5);
                      if  (X60Qx_289) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_253 = (*w_5).i_0;
                            NI64 j_253 = (*w_5).j_0;
                            NI64 si_253 = IL64(1);
                            NI64 sj_253 = IL64(0);
                            NI64 last_253 = ((NI64)(k_253 + (*w_5).n_0));
                            if  (k_253 < last_253) {
                              while  (NIM_TRUE) {
                                {
                                  answers_3[k_253] = (xs_18[i_253] < ys_18[j_253]);
                                  i_253 = ((NI64)(i_253 + si_253));
                                  j_253 = ((NI64)(j_253 + sj_253));
                                  k_253 = ((NI64)(k_253 + IL64(1)));}
                                if (!(k_253 < last_253)) break;}}
                            ;
                            XC2QXB4Qlx_337: ;}
                          X60Qx_289 = nextRun_0_bufycwoyy1(w_5);
                          if (!(X60Qx_289)) break;}}
                      ;
                      XC2QXB4Qlx_335: ;}}
                  goto XC2QXB4Qce_331;
                  XC2QXB4Qcl_332: ;
                  {
                    if  ((!((*w_5).si_0 == IL64(0)))) {
                      goto XC2QXB4Qcl_341;}
                    ;
                    XC2QXB4Qcz_342: ;
                    if  ((!((*w_5).sj_0 == IL64(1)))) {
                      goto XC2QXB4Qcl_341;}
                    ;
                    XC2QXB4Qct_339: ;
                    {
                      {
                        NI64 k_254 = IL64(0);
                        NB8 X60Qx_290 = nextRun_0_bufycwoyy1(w_5);
                        if  (X60Qx_290) {
                          while  (NIM_TRUE) {
                            {
                              NI64 i_254 = (*w_5).i_0;
                              NI64 j_254 = (*w_5).j_0;
                              NI64 si_254 = IL64(0);
                              NI64 sj_254 = IL64(1);
                              NI64 last_254 = ((NI64)(k_254 + (*w_5).n_0));
                              if  (k_254 < last_254) {
                                while  (NIM_TRUE) {
                                  {
                                    answers_3[k_254] = (xs_18[i_254] < ys_18[j_254]);
                                    i_254 = ((NI64)(i_254 + si_254));
                                    j_254 = ((NI64)(j_254 + sj_254));
                                    k_254 = ((NI64)(k_254 + IL64(1)));}
                                  if (!(k_254 < last_254)) break;}}
                              ;
                              XC2QXB4Qlx_346: ;}
                            X60Qx_290 = nextRun_0_bufycwoyy1(w_5);
                            if (!(X60Qx_290)) break;}}
                        ;
                        XC2QXB4Qlx_344: ;}}
                    goto XC2QXB4Qce_340;
                    XC2QXB4Qcl_341: ;
                    {
                      {
                        NI64 k_255 = IL64(0);
                        NB8 X60Qx_291 = nextRun_0_bufycwoyy1(w_5);
                        if  (X60Qx_291) {
                          while  (NIM_TRUE) {
                            {
                              NI64 i_255 = (*w_5).i_0;
                              NI64 j_255 = (*w_5).j_0;
                              NI64 si_255 = (*w_5).si_0;
                              NI64 sj_255 = (*w_5).sj_0;
                              NI64 last_255 = ((NI64)(k_255 + (*w_5).n_0));
                              if  (k_255 < last_255) {
                                while  (NIM_TRUE) {
                                  {
                                    answers_3[k_255] = (xs_18[i_255] < ys_18[j_255]);
                                    i_255 = ((NI64)(i_255 + si_255));
                                    j_255 = ((NI64)(j_255 + sj_255));
                                    k_255 = ((NI64)(k_255 + IL64(1)));}
                                  if (!(k_255 < last_255)) break;}}
                              ;
                              XC2QXB4Qlx_351: ;}
                            X60Qx_291 = nextRun_0_bufycwoyy1(w_5);
                            if (!(X60Qx_291)) break;}}
                        ;
                        XC2QXB4Qlx_349: ;}}
                    XC2QXB4Qce_340: ;}
                  XC2QXB4Qce_331: ;}
                XC2QXB4Qce_322: ;}}
            else {
              {
                ErrorCode_0_sysvq0asl X60QcanRaise_11 = checkWalk_0_bufycwoyy1((&(*w_5)), xlen_18, ylen_18, n_3);
                if  (X60QcanRaise_11) {
                  return X60QcanRaise_11;}
                ;
                if  ((!((*w_5).si_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_355;}
                ;
                XC2QXB4Qcz_356: ;
                if  ((!((*w_5).sj_0 == IL64(1)))) {
                  goto XC2QXB4Qcl_355;}
                ;
                XC2QXB4Qct_353: ;
                {
                  {
                    NI64 k_256 = IL64(0);
                    NB8 X60Qx_292 = nextRun_0_bufycwoyy1(w_5);
                    if  (X60Qx_292) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_256 = (*w_5).i_0;
                          NI64 j_256 = (*w_5).j_0;
                          NI64 si_256 = IL64(1);
                          NI64 sj_256 = IL64(1);
                          NI64 last_256 = ((NI64)(k_256 + (*w_5).n_0));
                          if  (k_256 < last_256) {
                            while  (NIM_TRUE) {
                              {
                                answers_3[k_256] = (xs_18[i_256] <= ys_18[j_256]);
                                i_256 = ((NI64)(i_256 + si_256));
                                j_256 = ((NI64)(j_256 + sj_256));
                                k_256 = ((NI64)(k_256 + IL64(1)));}
                              if (!(k_256 < last_256)) break;}}
                          ;
                          XC2QXB4Qlx_360: ;}
                        X60Qx_292 = nextRun_0_bufycwoyy1(w_5);
                        if (!(X60Qx_292)) break;}}
                    ;
                    XC2QXB4Qlx_358: ;}}
                goto XC2QXB4Qce_354;
                XC2QXB4Qcl_355: ;
                {
                  if  ((!((*w_5).si_0 == IL64(1)))) {
                    goto XC2QXB4Qcl_364;}
                  ;
                  XC2QXB4Qcz_365: ;
                  if  ((!((*w_5).sj_0 == IL64(0)))) {
                    goto XC2QXB4Qcl_364;}
                  ;
                  XC2QXB4Qct_362: ;
                  {
                    {
                      NI64 k_257 = IL64(0);
                      NB8 X60Qx_293 = nextRun_0_bufycwoyy1(w_5);
                      if  (X60Qx_293) {
                        while  (NIM_TRUE) {
                          {
                            NI64 i_257 = (*w_5).i_0;
                            NI64 j_257 = (*w_5).j_0;
                            NI64 si_257 = IL64(1);
                            NI64 sj_257 = IL64(0);
                            NI64 last_257 = ((NI64)(k_257 + (*w_5).n_0));
                            if  (k_257 < last_257) {
                              while  (NIM_TRUE) {
                                {
                                  answers_3[k_257] = (xs_18[i_257] <= ys_18[j_257]);
                                  i_257 = ((NI64)(i_257 + si_257));
                                  j_257 = ((NI64)(j_257 + sj_257));
                                  k_257 = ((NI64)(k_257 + IL64(1)));}
                                if (!(k_257 < last_257)) break;}}
                            ;
                            XC2QXB4Qlx_369: ;}
                          X60Qx_293 = nextRun_0_bufycwoyy1(w_5);
                          if (!(X60Qx_293)) break;}}
                      ;
                      XC2QXB4Qlx_367: ;}}
                  goto XC2QXB4Qce_363;
                  XC2QXB4Qcl_364: ;
                  {
                    if  ((!((*w_5).si_0 == IL64(0)))) {
                      goto XC2QXB4Qcl_373;}
                    ;
                    XC2QXB4Qcz_374: ;
                    if  ((!((*w_5).sj_0 == IL64(1)))) {
                      goto XC2QXB4Qcl_373;}
                    ;
                    XC2QXB4Qct_371: ;
                    {
                      {
                        NI64 k_258 = IL64(0);
                        NB8 X60Qx_294 = nextRun_0_bufycwoyy1(w_5);
                        if  (X60Qx_294) {
                          while  (NIM_TRUE) {
                            {
                              NI64 i_258 = (*w_5).i_0;
                              NI64 j_258 = (*w_5).j_0;
                              NI64 si_258 = IL64(0);
                              NI64 sj_258 = IL64(1);
                              NI64 last_258 = ((NI64)(k_258 + (*w_5).n_0));
                              if  (k_258 < last_258) {
                                while  (NIM_TRUE) {
                                  {
                                    answers_3[k_258] = (xs_18[i_258] <= ys_18[j_258]);
                                    i_258 = ((NI64)(i_258 + si_258));
                                    j_258 = ((NI64)(j_258 + sj_258));
                                    k_258 = ((NI64)(k_258 + IL64(1)));}
                                  if (!(k_258 < last_258)) break;}}
                              ;
                              XC2QXB4Qlx_378: ;}
                            X60Qx_294 = nextRun_0_bufycwoyy1(w_5);
                            if (!(X60Qx_294)) break;}}
                        ;
                        XC2QXB4Qlx_376: ;}}
                    goto XC2QXB4Qce_372;
                    XC2QXB4Qcl_373: ;
                    {
                      {
                        NI64 k_259 = IL64(0);
                        NB8 X60Qx_295 = nextRun_0_bufycwoyy1(w_5);
                        if  (X60Qx_295) {
                          while  (NIM_TRUE) {
                            {
                              NI64 i_259 = (*w_5).i_0;
                              NI64 j_259 = (*w_5).j_0;
                              NI64 si_259 = (*w_5).si_0;
                              NI64 sj_259 = (*w_5).sj_0;
                              NI64 last_259 = ((NI64)(k_259 + (*w_5).n_0));
                              if  (k_259 < last_259) {
                                while  (NIM_TRUE) {
                                  {
                                    answers_3[k_259] = (xs_18[i_259] <= ys_18[j_259]);
                                    i_259 = ((NI64)(i_259 + si_259));
                                    j_259 = ((NI64)(j_259 + sj_259));
                                    k_259 = ((NI64)(k_259 + IL64(1)));}
                                  if (!(k_259 < last_259)) break;}}
                              ;
                              XC2QXB4Qlx_383: ;}
                            X60Qx_295 = nextRun_0_bufycwoyy1(w_5);
                            if (!(X60Qx_295)) break;}}
                        ;
                        XC2QXB4Qlx_381: ;}}
                    XC2QXB4Qce_372: ;}
                  XC2QXB4Qce_363: ;}
                XC2QXB4Qce_354: ;}}
            ;}}
        ;}}
    break;
    default:
    {
      {
        }}
    break;}
  return IL64(0);}
static inline NI64 binarySigned_0_kerwu16of(BinaryOp_0_opsouyxpu op_3, NI64 a_9, NI64 b_6, NI64 bits_3){
  NI64 result_11;
  switch (op_3){
    case IL64(0):
    {
      {
        NI64 X60Qx_25 = plusQpercentQ_3_sysvq0asl(a_9, b_6);
        result_11 = wrapSigned_0_kerwu16of(X60Qx_25, bits_3);}}
    break;
    case IL64(1):
    {
      {
        NI64 X60Qx_26 = minusQpercentQ_3_sysvq0asl(a_9, b_6);
        result_11 = wrapSigned_0_kerwu16of(X60Qx_26, bits_3);}}
    break;
    case IL64(2):
    {
      {
        NI64 X60Qx_27 = starQpercentQ_3_sysvq0asl(a_9, b_6);
        result_11 = wrapSigned_0_kerwu16of(X60Qx_27, bits_3);}}
    break;
    case IL64(4):
    {
      {
        if  (b_6 == ((NI64)IL64(0))) {
          {
            result_11 = ((NI64)IL64(0));}}
        else {
          {
            if  (b_6 == ((NI64)IL64(-1))) {
              {
                NI64 X60Qx_28 = minusQpercentQ_3_sysvq0asl(((NI64)IL64(0)), a_9);
                result_11 = wrapSigned_0_kerwu16of(X60Qx_28, bits_3);}}
            else {
              {
                result_11 = ((NI64)_Qlengc_sdiv64(a_9, b_6));
                if  (((NI64)_Qlengc_smod64(a_9, b_6)) == ((NI64)IL64(0))) {
                  goto XC2QXB4Qce_2;}
                ;
                XC2QXB4Qcz_3: ;
                if  ((a_9 < ((NI64)IL64(0))) == (b_6 < ((NI64)IL64(0)))) {
                  goto XC2QXB4Qce_2;}
                ;
                XC2QXB4Qct_1: ;
                {
                  result_11 = ((NI64)(result_11 - ((NI64)IL64(1))));}
                XC2QXB4Qce_2: ;}}
            ;}}
        ;}}
    break;
    case IL64(5):
    {
      {
        if  (b_6 == ((NI64)IL64(0))) {
          goto XC2QXB4Qct_4;}
        ;
        XC2QXB4Qcz_7: ;
        if  ((!(b_6 == ((NI64)IL64(-1))))) {
          goto XC2QXB4Qcl_6;}
        ;
        XC2QXB4Qct_4: ;
        {
          result_11 = ((NI64)IL64(0));}
        goto XC2QXB4Qce_5;
        XC2QXB4Qcl_6: ;
        {
          result_11 = ((NI64)_Qlengc_smod64(a_9, b_6));
          if  (result_11 == ((NI64)IL64(0))) {
            goto XC2QXB4Qce_9;}
          ;
          XC2QXB4Qcz_10: ;
          if  ((result_11 < ((NI64)IL64(0))) == (b_6 < ((NI64)IL64(0)))) {
            goto XC2QXB4Qce_9;}
          ;
          XC2QXB4Qct_8: ;
          {
            result_11 = ((NI64)(result_11 + b_6));}
          XC2QXB4Qce_9: ;}
        XC2QXB4Qce_5: ;}}
    break;
    case IL64(12):
    {
      {
        NI64 X60Qx_29;
        if  (b_6 <= a_9) {
          {
            X60Qx_29 = a_9;}}
        else {
          {
            X60Qx_29 = b_6;}}
        ;
        result_11 = X60Qx_29;}}
    break;
    case IL64(13):
    {
      {
        NI64 X60Qx_30;
        if  (a_9 <= b_6) {
          {
            X60Qx_30 = a_9;}}
        else {
          {
            X60Qx_30 = b_6;}}
        ;
        result_11 = X60Qx_30;}}
    break;
    case IL64(14):
    {
      {
        result_11 = powerSigned_0_kerwu16of(a_9, b_6, bits_3);}}
    break;
    case IL64(20):
    {
      {
        result_11 = ((NI64)(a_9 & b_6));}}
    break;
    case IL64(21):
    {
      {
        result_11 = ((NI64)(a_9 | b_6));}}
    break;
    case IL64(22):
    {
      {
        result_11 = ((NI64)(a_9 ^ b_6));}}
    break;
    case IL64(23):
    {
      {
        if  (b_6 < ((NI64)IL64(0))) {
          goto XC2QXB4Qct_11;}
        ;
        XC2QXB4Qcz_14: ;
        if  ((!(bits_3 <= b_6))) {
          goto XC2QXB4Qcl_13;}
        ;
        XC2QXB4Qct_11: ;
        {
          result_11 = ((NI64)IL64(0));}
        goto XC2QXB4Qce_12;
        XC2QXB4Qcl_13: ;
        {
          result_11 = wrapSigned_0_kerwu16of(((NI64)(a_9 << b_6)), bits_3);}
        XC2QXB4Qce_12: ;}}
    break;
    case IL64(24):
    {
      {
        if  (b_6 < ((NI64)IL64(0))) {
          goto XC2QXB4Qct_15;}
        ;
        XC2QXB4Qcz_18: ;
        if  ((!(bits_3 <= b_6))) {
          goto XC2QXB4Qcl_17;}
        ;
        XC2QXB4Qct_15: ;
        {
          NI64 X60Qx_31;
          if  (a_9 < ((NI64)IL64(0))) {
            {
              X60Qx_31 = ((NI64)IL64(-1));}}
          else {
            {
              X60Qx_31 = ((NI64)IL64(0));}}
          ;
          result_11 = X60Qx_31;}
        goto XC2QXB4Qce_16;
        XC2QXB4Qcl_17: ;
        {
          result_11 = ((NI64)(((NI64)a_9) >> ((NU64)b_6)));}
        XC2QXB4Qce_16: ;}}
    break;
    default:
    {
      {
        result_11 = ((NI64)IL64(0));}}
    break;}
  return result_11;}
static inline NU64 binaryUnsigned_0_kerwu16of(BinaryOp_0_opsouyxpu op_5, NU64 a_12, NU64 b_8, NI64 bits_7){
  NU64 result_15;
  switch (op_5){
    case IL64(0):
    {
      {
        result_15 = wrapUnsigned_0_kerwu16of(((NU64)(a_12 + b_8)), bits_7);}}
    break;
    case IL64(1):
    {
      {
        result_15 = wrapUnsigned_0_kerwu16of(((NU64)(a_12 - b_8)), bits_7);}}
    break;
    case IL64(2):
    {
      {
        result_15 = wrapUnsigned_0_kerwu16of(((NU64)(a_12 * b_8)), bits_7);}}
    break;
    case IL64(4):
    {
      {
        NU64 X60Qx_38;
        if  (b_8 == ((NU64)0ull)) {
          {
            X60Qx_38 = ((NU64)0ull);}}
        else {
          {
            X60Qx_38 = ((NU64)(a_12 / b_8));}}
        ;
        result_15 = X60Qx_38;}}
    break;
    case IL64(5):
    {
      {
        NU64 X60Qx_39;
        if  (b_8 == ((NU64)0ull)) {
          {
            X60Qx_39 = ((NU64)0ull);}}
        else {
          {
            X60Qx_39 = ((NU64)(a_12 % b_8));}}
        ;
        result_15 = X60Qx_39;}}
    break;
    case IL64(12):
    {
      {
        NU64 X60Qx_40;
        if  (b_8 <= a_12) {
          {
            X60Qx_40 = a_12;}}
        else {
          {
            X60Qx_40 = b_8;}}
        ;
        result_15 = X60Qx_40;}}
    break;
    case IL64(13):
    {
      {
        NU64 X60Qx_41;
        if  (a_12 <= b_8) {
          {
            X60Qx_41 = a_12;}}
        else {
          {
            X60Qx_41 = b_8;}}
        ;
        result_15 = X60Qx_41;}}
    break;
    case IL64(14):
    {
      {
        result_15 = powerUnsigned_0_kerwu16of(a_12, b_8, bits_7);}}
    break;
    case IL64(20):
    {
      {
        result_15 = ((NU64)(a_12 & b_8));}}
    break;
    case IL64(21):
    {
      {
        result_15 = ((NU64)(a_12 | b_8));}}
    break;
    case IL64(22):
    {
      {
        result_15 = ((NU64)(a_12 ^ b_8));}}
    break;
    case IL64(23):
    {
      {
        NU64 X60Qx_42;
        if  (((NU64)bits_7) <= b_8) {
          {
            X60Qx_42 = ((NU64)0ull);}}
        else {
          {
            NU64 X60Qx_43 = wrapUnsigned_0_kerwu16of(((NU64)(a_12 << b_8)), bits_7);
            X60Qx_42 = X60Qx_43;}}
        ;
        result_15 = X60Qx_42;}}
    break;
    case IL64(24):
    {
      {
        NU64 X60Qx_44;
        if  (((NU64)bits_7) <= b_8) {
          {
            X60Qx_44 = ((NU64)0ull);}}
        else {
          {
            X60Qx_44 = ((NU64)(a_12 >> b_8));}}
        ;
        result_15 = X60Qx_44;}}
    break;
    default:
    {
      {
        result_15 = ((NU64)0ull);}}
    break;}
  return result_15;}
static inline NB8 both_0_kerwu16of(NB8 a_15, NB8 b_10){
  NB8 result_23;
  NB8 X60Qx_63;
  if  (a_15) {
    {
      X60Qx_63 = b_10;}}
  else {
    {
      X60Qx_63 = NIM_FALSE;}}
  ;
  result_23 = X60Qx_63;
  return result_23;}
static inline NB8 either_0_kerwu16of(NB8 a_16, NB8 b_11){
  NB8 result_24;
  NB8 X60Qx_64;
  if  (a_16) {
    {
      X60Qx_64 = NIM_TRUE;}}
  else {
    {
      X60Qx_64 = b_11;}}
  ;
  result_24 = X60Qx_64;
  return result_24;}
static inline NI64 plusQpercentQ_3_sysvq0asl(NI64 x_137, NI64 y_94){
  NI64 result_5;
  result_5 = ((NI64)((NU64)(((NU64)x_137) + ((NU64)y_94))));
  return result_5;}
static inline NI64 wrapSigned_0_kerwu16of(NI64 x_0, NI64 bits_1){
  NI64 result_9;
  if  (bits_1 == IL64(64)) {
    {
      return x_0;}}
  ;
  NI64 span_0;
  {
    {
      if  (bits_1 == IL64(8)) {
        {
          span_0 = ((NI64)IL64(256));}}
      else {
        {
          if  (bits_1 == IL64(16)) {
            {
              span_0 = ((NI64)IL64(65536));}}
          else {
            {
              if  (bits_1 == IL64(32)) {
                {
                  span_0 = ((NI64)IL64(4294967296));}}
              else {
                {
                  span_0 = ((NI64)IL64(2));}}
              ;}}
          ;}}
      ;
      returnLabelX60Qh_3: ;}}
  NI64 half_0 = ((NI64)(span_0 / ((NI64)IL64(2))));
  NI64 X60Qx_22 = plusQpercentQ_3_sysvq0asl(x_0, half_0);
  NI64 X60Qxc_0 = nimCheckDiv(((NI64)span_0));
  result_9 = ((NI64)_Qlengc_smod64(X60Qx_22, ((NI64)X60Qxc_0)));
  if  (result_9 < ((NI64)IL64(0))) {
    {
      result_9 = ((NI64)(result_9 + span_0));}}
  ;
  result_9 = ((NI64)(result_9 - half_0));
  return result_9;}
static inline NI64 minusQpercentQ_3_sysvq0asl(NI64 x_141, NI64 y_98){
  NI64 result_9;
  result_9 = ((NI64)((NU64)(((NU64)x_141) - ((NU64)y_98))));
  return result_9;}
static inline NI64 starQpercentQ_3_sysvq0asl(NI64 x_145, NI64 y_102){
  NI64 result_13;
  result_13 = ((NI64)((NU64)(((NU64)x_145) * ((NU64)y_102))));
  return result_13;}
static inline NU64 wrapUnsigned_0_kerwu16of(NU64 x_1, NI64 bits_5){
  NU64 result_13;
  if  (bits_5 == IL64(64)) {
    {
      result_13 = x_1;}}
  else {
    {
      NI64 X60Qx_37;
      {
        {
          if  (bits_5 == IL64(8)) {
            {
              X60Qx_37 = ((NI64)IL64(256));}}
          else {
            {
              if  (bits_5 == IL64(16)) {
                {
                  X60Qx_37 = ((NI64)IL64(65536));}}
              else {
                {
                  if  (bits_5 == IL64(32)) {
                    {
                      X60Qx_37 = ((NI64)IL64(4294967296));}}
                  else {
                    {
                      X60Qx_37 = ((NI64)IL64(2));}}
                  ;}}
              ;}}
          ;
          returnLabelX60Qh_50: ;}}
      NI64 X60Qxc_1 = nimCheckDiv(((NI64)((NU64)X60Qx_37)));
      result_13 = ((NU64)(x_1 % ((NU64)X60Qxc_1)));}}
  ;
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
