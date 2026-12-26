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
#include <time.h>
typedef struct LongString_0_sysvq0asl LongString_0_sysvq0asl;
typedef struct Time_0_timsagyye1 Time_0_timsagyye1;
typedef struct X60Qt_0_IArefSX52ootX4fbjX2e0X2esysvq0asl_elef3abwb1 X60Qt_0_IArefSX52ootX4fbjX2e0X2esysvq0asl_elef3abwb1;
typedef struct ZonedTime_0_timsagyye1 ZonedTime_0_timsagyye1;
typedef struct X60Qt_0_IArefSX54imezoneX2eX4fbjX2e0X2etimsagyye1_timsagyye1 X60Qt_0_IArefSX54imezoneX2eX4fbjX2e0X2etimsagyye1_timsagyye1;
typedef struct Rtti_0_sysvq0asl Rtti_0_sysvq0asl;
typedef struct RootObj_0_sysvq0asl RootObj_0_sysvq0asl;
typedef NU8 Month_0_timsagyye1;

#define mJan_0_timsagyye1 ((NU8)IL64(1))
#define mFeb_0_timsagyye1 ((NU8)IL64(2))
#define mMar_0_timsagyye1 ((NU8)IL64(3))
#define mApr_0_timsagyye1 ((NU8)IL64(4))
#define mMay_0_timsagyye1 ((NU8)IL64(5))
#define mJun_0_timsagyye1 ((NU8)IL64(6))
#define mJul_0_timsagyye1 ((NU8)IL64(7))
#define mAug_0_timsagyye1 ((NU8)IL64(8))
#define mSep_0_timsagyye1 ((NU8)IL64(9))
#define mOct_0_timsagyye1 ((NU8)IL64(10))
#define mNov_0_timsagyye1 ((NU8)IL64(11))
#define mDec_0_timsagyye1 ((NU8)IL64(12))
typedef NU8 WeekDay_0_timsagyye1;

#define dMon_0_timsagyye1 ((NU8)IL64(0))
#define dTue_0_timsagyye1 ((NU8)IL64(1))
#define dWed_0_timsagyye1 ((NU8)IL64(2))
#define dThu_0_timsagyye1 ((NU8)IL64(3))
#define dFri_0_timsagyye1 ((NU8)IL64(4))
#define dSat_0_timsagyye1 ((NU8)IL64(5))
#define dSun_0_timsagyye1 ((NU8)IL64(6))
typedef struct Time_0_timsagyye1{
  NI64 seconds_0;
  NI32 nanosecond_0;}
Time_0_timsagyye1;
typedef struct Duration_0_timsagyye1{
  NI64 seconds_0;
  NI32 nanosecond_0;}
Duration_0_timsagyye1;
typedef struct ZonedTime_0_timsagyye1{
  Time_0_timsagyye1 time_0;
  NI64 offsetEast_0;
  NB8 isDst_0;}
ZonedTime_0_timsagyye1;
typedef struct string_0_sysvq0asl{
  NU64 bytes_0;
  LongString_0_sysvq0asl* more_0;}
string_0_sysvq0asl;
typedef N_NIMCALL_PTR(ZonedTime_0_timsagyye1,  X60Qt_0_ISX54imeX2e0X2etimsagyye1ArefSX52ootX4fbjX2e0X2esysvq0aslZSX5aonedX54imeX2e0X2eR13AnimcallZAfalseZAtrue_timsagyye1)(Time_0_timsagyye1, X60Qt_0_IArefSX52ootX4fbjX2e0X2esysvq0asl_elef3abwb1*);
typedef struct X60Qt_0_IAclosureX54upleSX54imeX2e0X2etimsagyye1ArefSX52ootX4fbjX2e0X2esysvq0aslZSX5aonedX54imeX2e0X2eR13AnimcallZAfalseZAtrueArefSX52ootX4fbjX2e0X2esysvq0asl_timsagyye1{
  X60Qt_0_ISX54imeX2e0X2etimsagyye1ArefSX52ootX4fbjX2e0X2esysvq0aslZSX5aonedX54imeX2e0X2eR13AnimcallZAfalseZAtrue_timsagyye1 fld_0;
  X60Qt_0_IArefSX52ootX4fbjX2e0X2esysvq0asl_elef3abwb1* fld_1;}
X60Qt_0_IAclosureX54upleSX54imeX2e0X2etimsagyye1ArefSX52ootX4fbjX2e0X2esysvq0aslZSX5aonedX54imeX2e0X2eR13AnimcallZAfalseZAtrueArefSX52ootX4fbjX2e0X2esysvq0asl_timsagyye1;
typedef struct Timezone_Obj_0_timsagyye1{
  string_0_sysvq0asl name_0;
  X60Qt_0_IAclosureX54upleSX54imeX2e0X2etimsagyye1ArefSX52ootX4fbjX2e0X2esysvq0aslZSX5aonedX54imeX2e0X2eR13AnimcallZAfalseZAtrueArefSX52ootX4fbjX2e0X2esysvq0asl_timsagyye1 zonedTimeFromTimeImpl_0;
  X60Qt_0_IAclosureX54upleSX54imeX2e0X2etimsagyye1ArefSX52ootX4fbjX2e0X2esysvq0aslZSX5aonedX54imeX2e0X2eR13AnimcallZAfalseZAtrueArefSX52ootX4fbjX2e0X2esysvq0asl_timsagyye1 zonedTimeFromAdjTimeImpl_0;}
Timezone_Obj_0_timsagyye1;
typedef struct DateTime_0_timsagyye1{
  NI64 year_0;
  Month_0_timsagyye1 month_0;
  NI32 monthday_0;
  NI32 hour_0;
  NI32 minute_0;
  NI32 second_0;
  NI32 nanosecond_0;
  WeekDay_0_timsagyye1 weekday_0;
  NI32 yearday_0;
  NI64 offsetEast_0;
  NB8 isDst_0;
  X60Qt_0_IArefSX54imezoneX2eX4fbjX2e0X2etimsagyye1_timsagyye1* timezone_0;}
DateTime_0_timsagyye1;
typedef struct RootObj_0_sysvq0asl{
  Rtti_0_sysvq0asl* vt_00;}
RootObj_0_sysvq0asl;
typedef struct X60Qt_0_IArefSX52ootX4fbjX2e0X2esysvq0asl_elef3abwb1{
  NI r_00;
  RootObj_0_sysvq0asl d_00;}
X60Qt_0_IArefSX52ootX4fbjX2e0X2esysvq0asl_elef3abwb1;
typedef struct X60Qt_0_IArefSX54imezoneX2eX4fbjX2e0X2etimsagyye1_timsagyye1{
  NI r_00;
  Timezone_Obj_0_timsagyye1 d_00;}
X60Qt_0_IArefSX54imezoneX2eX4fbjX2e0X2etimsagyye1_timsagyye1;
typedef struct X60Qt_0_IAtupleAiS64ZAiS64ZAiS64_funtz6gny{
  NI64 fld_0;
  NI64 fld_1;
  NI64 fld_2;}
X60Qt_0_IAtupleAiS64ZAiS64ZAiS64_funtz6gny;
typedef struct X60Qt_0_IAarrayAiS32ZS12_timsagyye1{
  NI32 a[IL64(12)];}
X60Qt_0_IAarrayAiS32ZS12_timsagyye1;
typedef struct X60Qt_0_IAtupleAiS64ZAbool_timsagyye1{
  NI64 fld_0;
  NB8 fld_1;}
X60Qt_0_IAtupleAiS64ZAbool_timsagyye1;
typedef N_NIMCALL_PTR(void,  X60Qt_0_ISX52ootX4fbjX2e0X2esysvq0aslSEAnimcallZAfalseZAR39_elef3abwb1)(RootObj_0_sysvq0asl*);
typedef struct LongString_0_sysvq0asl{
  NI64 fullLen_0;
  NI64 rc_0;
  NI64 capImpl_0;
  NC8 data_0[];}
LongString_0_sysvq0asl;
typedef struct Rtti_0_sysvq0asl{
  NI64 dl_0;
  NU32* dy_0;
  void* mt_0[];}
Rtti_0_sysvq0asl;
X60Qt_0_IAtupleAiS64ZAbool_timsagyye1 localOffsetAndDst_0_timsagyye1(NI64 unix_1);
extern void* allocFixed_0_sysvq0asl(NI64 size_35);
extern N_NOINLINE void __attribute__((noreturn)) panicOutOfMem_0_sysvq0asl(void);
static inline string_0_sysvq0asl nimStrDup(string_0_sysvq0asl s_51);
static inline void arcInc_0_sysvq0asl(NI64* memLoc_0);
extern N_NOINLINE void X60Qini_0_sysvq0asl(void);
extern N_NOINLINE void X60Qini_0_syn1lfpjv(void);
X60Qt_0_IArefSX54imezoneX2eX4fbjX2e0X2etimsagyye1_timsagyye1* utcInstance_0_timsagyye1;
X60Qt_0_IArefSX54imezoneX2eX4fbjX2e0X2etimsagyye1_timsagyye1* localInstance_0_timsagyye1;
NB8 X60QiniGuard_0_timsagyye1;
ZonedTime_0_timsagyye1 X60Qcthunk_2_timsagyye1(Time_0_timsagyye1 t_5, X60Qt_0_IArefSX52ootX4fbjX2e0X2esysvq0asl_elef3abwb1* X60Qep_0){
  ZonedTime_0_timsagyye1 X60QctRes_0;
  {
    {
      X60QctRes_0 = (ZonedTime_0_timsagyye1){
        .time_0 = t_5, .offsetEast_0 = IL64(0), .isDst_0 = NIM_FALSE}
      ;
      returnLabelX60Qh_3: ;}}
  return X60QctRes_0;}
ZonedTime_0_timsagyye1 X60Qcthunk_3_timsagyye1(Time_0_timsagyye1 t_7, X60Qt_0_IArefSX52ootX4fbjX2e0X2esysvq0asl_elef3abwb1* X60Qep_0){
  ZonedTime_0_timsagyye1 X60QctRes_0;
  {
    {
      X60Qt_0_IAtupleAiS64ZAbool_timsagyye1 X60QtmptupX60Qh_6 = localOffsetAndDst_0_timsagyye1(t_7.seconds_0);
      NI64 offX60Qh_7 = X60QtmptupX60Qh_6.fld_0;
      NB8 dstX60Qh_8 = X60QtmptupX60Qh_6.fld_1;
      X60QctRes_0 = (ZonedTime_0_timsagyye1){
        .time_0 = t_7, .offsetEast_0 = offX60Qh_7, .isDst_0 = dstX60Qh_8}
      ;
      returnLabelX60Qh_9: ;}}
  return X60QctRes_0;}
ZonedTime_0_timsagyye1 X60Qcthunk_4_timsagyye1(Time_0_timsagyye1 adj_1, X60Qt_0_IArefSX52ootX4fbjX2e0X2esysvq0asl_elef3abwb1* X60Qep_0){
  ZonedTime_0_timsagyye1 X60QctRes_0;
  {
    {
      NI64 adjUnixX60Qh_12 = adj_1.seconds_0;
      X60Qt_0_IAtupleAiS64ZAbool_timsagyye1 X60QtmptupX60Qh_13 = localOffsetAndDst_0_timsagyye1(((NI64)(adjUnixX60Qh_12 - ((NI64)IL64(86400)))));
      NI64 pastOffX60Qh_14 = X60QtmptupX60Qh_13.fld_0;
      NB8 Q_X60Qh_15 = X60QtmptupX60Qh_13.fld_1;
      X60Qt_0_IAtupleAiS64ZAbool_timsagyye1 X60QtmptupX60Qh_16 = localOffsetAndDst_0_timsagyye1(((NI64)(adjUnixX60Qh_12 + ((NI64)IL64(86400)))));
      NI64 futureOffX60Qh_17 = X60QtmptupX60Qh_16.fld_0;
      NB8 Q_X60Qh_18 = X60QtmptupX60Qh_16.fld_1;
      NI64 offX60Qh_19 = pastOffX60Qh_14;
      if  ((!(pastOffX60Qh_14 == futureOffX60Qh_17))) {
        {
          if  (pastOffX60Qh_14 < futureOffX60Qh_17) {
            {
              adjUnixX60Qh_12 = ((NI64)(adjUnixX60Qh_12 - ((NI64)IL64(3600))));}}
          ;
          adjUnixX60Qh_12 = ((NI64)(adjUnixX60Qh_12 - pastOffX60Qh_14));
          X60Qt_0_IAtupleAiS64ZAbool_timsagyye1 X60QxX60Qh_20 = localOffsetAndDst_0_timsagyye1(adjUnixX60Qh_12);
          offX60Qh_19 = X60QxX60Qh_20.fld_0;}}
      ;
      NI64 utcUnixX60Qh_21 = ((NI64)(adj_1.seconds_0 - offX60Qh_19));
      X60Qt_0_IAtupleAiS64ZAbool_timsagyye1 X60QtmptupX60Qh_22 = localOffsetAndDst_0_timsagyye1(utcUnixX60Qh_21);
      NI64 finalOffX60Qh_23 = X60QtmptupX60Qh_22.fld_0;
      NB8 dstX60Qh_24 = X60QtmptupX60Qh_22.fld_1;
      Time_0_timsagyye1 X60QxX60Qh_25;
      {
        NI64 nanosecondsX60Qh_28 = ((NI64)adj_1.nanosecond_0);
        {
          NI64 sX60Qh_30 = ((NI64)(utcUnixX60Qh_21 + ((NI64)(nanosecondsX60Qh_28 / ((NI64)IL64(1000000000))))));
          NI64 nX60Qh_31 = ((NI64)(nanosecondsX60Qh_28 % ((NI64)IL64(1000000000))));
          if  (nX60Qh_31 < IL64(0)) {
            {
              nX60Qh_31 = ((NI64)(nX60Qh_31 + ((NI64)IL64(1000000000))));
              sX60Qh_30 = ((NI64)(sX60Qh_30 - IL64(1)));}}
          ;
          X60QxX60Qh_25 = (Time_0_timsagyye1){
            .seconds_0 = sX60Qh_30, .nanosecond_0 = ((NI32)nX60Qh_31)}
          ;
          returnLabelX60Qh_32: ;}}
      X60QctRes_0 = (ZonedTime_0_timsagyye1){
        .time_0 = X60QxX60Qh_25, .offsetEast_0 = finalOffX60Qh_23, .isDst_0 = dstX60Qh_24}
      ;
      returnLabelX60Qh_26: ;}}
  return X60QctRes_0;}
NI64 daysFromCivil_0_timsagyye1(NI64 y_0, NI64 m_0, NI64 d_6){
  NI64 result_23;
  NI64 X60Qx_17;
  if  (m_0 <= IL64(2)) {
    {
      X60Qx_17 = ((NI64)(y_0 - IL64(1)));}}
  else {
    {
      X60Qx_17 = y_0;}}
  ;
  NI64 yy_0 = X60Qx_17;
  NI64 X60Qx_18;
  if  (IL64(0) <= yy_0) {
    {
      X60Qx_18 = yy_0;}}
  else {
    {
      X60Qx_18 = ((NI64)(yy_0 - IL64(399)));}}
  ;
  NI64 era_1 = ((NI64)(X60Qx_18 / IL64(400)));
  NI64 yoe_1 = ((NI64)((NI64)(yy_0 - ((NI64)(era_1 * IL64(400))))));
  NI64 X60Qx_19;
  if  (IL64(2) < m_0) {
    {
      X60Qx_19 = ((NI64)(m_0 - IL64(3)));}}
  else {
    {
      X60Qx_19 = ((NI64)(m_0 + IL64(9)));}}
  ;
  NI64 mm_0 = X60Qx_19;
  NI64 doy_1 = ((NI64)((NI64)(((NI64)(((NI64)(((NI64)(((NI64)(IL64(153) * mm_0)) + IL64(2))) / IL64(5))) + d_6)) - IL64(1))));
  NI64 doe_1 = ((NI64)(((NI64)(((NI64)(((NI64)(yoe_1 * ((NI64)IL64(365)))) + ((NI64)(yoe_1 / ((NI64)IL64(4)))))) - ((NI64)(yoe_1 / ((NI64)IL64(100)))))) + doy_1));
  result_23 = ((NI64)(((NI64)(((NI64)(era_1 * ((NI64)IL64(146097)))) + doe_1)) - ((NI64)IL64(719468))));
  return result_23;}
X60Qt_0_IArefSX54imezoneX2eX4fbjX2e0X2etimsagyye1_timsagyye1* newTimezone_0_timsagyye1(string_0_sysvq0asl name_0, X60Qt_0_IAclosureX54upleSX54imeX2e0X2etimsagyye1ArefSX52ootX4fbjX2e0X2esysvq0aslZSX5aonedX54imeX2e0X2eR13AnimcallZAfalseZAtrueArefSX52ootX4fbjX2e0X2esysvq0asl_timsagyye1 zonedTimeFromTimeImpl_0, X60Qt_0_IAclosureX54upleSX54imeX2e0X2etimsagyye1ArefSX52ootX4fbjX2e0X2esysvq0aslZSX5aonedX54imeX2e0X2eR13AnimcallZAfalseZAtrueArefSX52ootX4fbjX2e0X2esysvq0asl_timsagyye1 zonedTimeFromAdjTimeImpl_0){
  X60Qt_0_IArefSX54imezoneX2eX4fbjX2e0X2etimsagyye1_timsagyye1* result_32;
  {
    {
      (*(&result_32)) = NIM_NIL;
      returnLabelX60Qh_72: ;}}
  void* X60Qxc_0 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX54imezoneX2eX4fbjX2e0X2etimsagyye1_timsagyye1));
  X60Qt_0_IArefSX54imezoneX2eX4fbjX2e0X2etimsagyye1_timsagyye1* X60Qtmp_0 = ((X60Qt_0_IArefSX54imezoneX2eX4fbjX2e0X2etimsagyye1_timsagyye1*)X60Qxc_0);
  if  (X60Qtmp_0 == NIM_NIL) {
    panicOutOfMem_0_sysvq0asl();}
  ;
  string_0_sysvq0asl X60Qxc_1 = nimStrDup(name_0);
  X60Qt_0_IAclosureX54upleSX54imeX2e0X2etimsagyye1ArefSX52ootX4fbjX2e0X2esysvq0aslZSX5aonedX54imeX2e0X2eR13AnimcallZAfalseZAtrueArefSX52ootX4fbjX2e0X2esysvq0asl_timsagyye1 X60Qxc_2;
  {
    {
      X60Qxc_2.fld_0 = zonedTimeFromTimeImpl_0.fld_0;
      X60Qt_0_IArefSX52ootX4fbjX2e0X2esysvq0asl_elef3abwb1* X60QxX60Qh_75;
      {
        X60Qt_0_IArefSX52ootX4fbjX2e0X2esysvq0asl_elef3abwb1* srcX60Qh_77 = zonedTimeFromTimeImpl_0.fld_1;
        {
          if  (srcX60Qh_77) {
            arcInc_0_sysvq0asl((&(*srcX60Qh_77).r_00));}
          ;
          X60QxX60Qh_75 = srcX60Qh_77;
          returnLabelX60Qh_79: ;}}
      X60Qxc_2.fld_1 = X60QxX60Qh_75;
      returnLabelX60Qh_76: ;}}
  X60Qt_0_IAclosureX54upleSX54imeX2e0X2etimsagyye1ArefSX52ootX4fbjX2e0X2esysvq0aslZSX5aonedX54imeX2e0X2eR13AnimcallZAfalseZAtrueArefSX52ootX4fbjX2e0X2esysvq0asl_timsagyye1 X60Qxc_3;
  {
    {
      X60Qxc_3.fld_0 = zonedTimeFromAdjTimeImpl_0.fld_0;
      X60Qt_0_IArefSX52ootX4fbjX2e0X2esysvq0asl_elef3abwb1* X60QxX60Qh_82;
      {
        X60Qt_0_IArefSX52ootX4fbjX2e0X2esysvq0asl_elef3abwb1* srcX60Qh_84 = zonedTimeFromAdjTimeImpl_0.fld_1;
        {
          if  (srcX60Qh_84) {
            arcInc_0_sysvq0asl((&(*srcX60Qh_84).r_00));}
          ;
          X60QxX60Qh_82 = srcX60Qh_84;
          returnLabelX60Qh_86: ;}}
      X60Qxc_3.fld_1 = X60QxX60Qh_82;
      returnLabelX60Qh_83: ;}}
  (*X60Qtmp_0) = (X60Qt_0_IArefSX54imezoneX2eX4fbjX2e0X2etimsagyye1_timsagyye1){
    .r_00 = IL64(0), .d_00 = (Timezone_Obj_0_timsagyye1){
      .name_0 = X60Qxc_1, .zonedTimeFromTimeImpl_0 = X60Qxc_2, .zonedTimeFromAdjTimeImpl_0 = X60Qxc_3}}
  ;
  result_32 = X60Qtmp_0;
  return result_32;}
NB8 brokenDownLocal_0_timsagyye1(time_t* tt_0, struct tm* tmv_0){
  NB8 result_38;
  void* X60Qx_26 = localtime_r((&(*tt_0)), (&(*tmv_0)));
  result_38 = (!(X60Qx_26 == NIM_NIL));
  return result_38;}
X60Qt_0_IAtupleAiS64ZAbool_timsagyye1 localOffsetAndDst_0_timsagyye1(NI64 unix_1){
  X60Qt_0_IAtupleAiS64ZAbool_timsagyye1 result_39;
  tzset();
  time_t tt_1 = ((time_t)unix_1);
  struct tm tmv_1 = (struct tm){
    .tm_sec = ((NI32)IL64(0)), .tm_min = ((NI32)IL64(0)), .tm_hour = ((NI32)IL64(0)), .tm_mday = ((NI32)IL64(0)), .tm_mon = ((NI32)IL64(0)), .tm_year = ((NI32)IL64(0)), .tm_wday = ((NI32)IL64(0)), .tm_yday = ((NI32)IL64(0)), .tm_isdst = ((NI32)IL64(0)), .tm_gmtoff = ((NI64)IL64(0)), .tm_zone = NIM_NIL}
  ;
  NB8 X60Qx_27 = brokenDownLocal_0_timsagyye1((&tt_1), (&tmv_1));
  if  ((!X60Qx_27)) {
    {
      result_39 = (X60Qt_0_IAtupleAiS64ZAbool_timsagyye1){
        .fld_0 = IL64(0), .fld_1 = NIM_FALSE}
      ;
      return result_39;}}
  ;
  NI64 X60Qx_28 = daysFromCivil_0_timsagyye1(((NI64)(((NI64)tmv_1.tm_year) + IL64(1900))), ((NI64)(((NI64)tmv_1.tm_mon) + IL64(1))), ((NI64)tmv_1.tm_mday));
  NI64 asIfUtc_0 = ((NI64)(((NI64)(((NI64)(((NI64)(X60Qx_28 * ((NI64)IL64(86400)))) + ((NI64)(((NI64)tmv_1.tm_hour) * ((NI64)IL64(3600)))))) + ((NI64)(((NI64)tmv_1.tm_min) * ((NI64)IL64(60)))))) + ((NI64)tmv_1.tm_sec)));
  result_39 = (X60Qt_0_IAtupleAiS64ZAbool_timsagyye1){
    .fld_0 = ((NI64)((NI64)(asIfUtc_0 - unix_1))), .fld_1 = (((int)IL64(0)) < tmv_1.tm_isdst)}
  ;
  return result_39;}
N_NOINLINE void X60Qini_0_timsagyye1(void){
  if (X60QiniGuard_0_timsagyye1){
    return;}
  X60QiniGuard_0_timsagyye1 = NIM_TRUE;
  X60Qini_0_sysvq0asl();
  X60Qini_0_syn1lfpjv();
  utcInstance_0_timsagyye1 = newTimezone_0_timsagyye1((string_0_sysvq0asl){
    .bytes_0 = 4851596360605254919ull, .more_0 = NIM_NIL}
  , (X60Qt_0_IAclosureX54upleSX54imeX2e0X2etimsagyye1ArefSX52ootX4fbjX2e0X2esysvq0aslZSX5aonedX54imeX2e0X2eR13AnimcallZAfalseZAtrueArefSX52ootX4fbjX2e0X2esysvq0asl_timsagyye1){
    .fld_0 = ((X60Qt_0_ISX54imeX2e0X2etimsagyye1ArefSX52ootX4fbjX2e0X2esysvq0aslZSX5aonedX54imeX2e0X2eR13AnimcallZAfalseZAtrue_timsagyye1)X60Qcthunk_2_timsagyye1), .fld_1 = NIM_NIL}
  , (X60Qt_0_IAclosureX54upleSX54imeX2e0X2etimsagyye1ArefSX52ootX4fbjX2e0X2esysvq0aslZSX5aonedX54imeX2e0X2eR13AnimcallZAfalseZAtrueArefSX52ootX4fbjX2e0X2esysvq0asl_timsagyye1){
    .fld_0 = ((X60Qt_0_ISX54imeX2e0X2etimsagyye1ArefSX52ootX4fbjX2e0X2esysvq0aslZSX5aonedX54imeX2e0X2eR13AnimcallZAfalseZAtrue_timsagyye1)X60Qcthunk_2_timsagyye1), .fld_1 = NIM_NIL}
  );
  localInstance_0_timsagyye1 = newTimezone_0_timsagyye1((string_0_sysvq0asl){
    .bytes_0 = 83843185855493ull, .more_0 = NIM_NIL}
  , (X60Qt_0_IAclosureX54upleSX54imeX2e0X2etimsagyye1ArefSX52ootX4fbjX2e0X2esysvq0aslZSX5aonedX54imeX2e0X2eR13AnimcallZAfalseZAtrueArefSX52ootX4fbjX2e0X2esysvq0asl_timsagyye1){
    .fld_0 = ((X60Qt_0_ISX54imeX2e0X2etimsagyye1ArefSX52ootX4fbjX2e0X2esysvq0aslZSX5aonedX54imeX2e0X2eR13AnimcallZAfalseZAtrue_timsagyye1)X60Qcthunk_3_timsagyye1), .fld_1 = NIM_NIL}
  , (X60Qt_0_IAclosureX54upleSX54imeX2e0X2etimsagyye1ArefSX52ootX4fbjX2e0X2esysvq0aslZSX5aonedX54imeX2e0X2eR13AnimcallZAfalseZAtrueArefSX52ootX4fbjX2e0X2esysvq0asl_timsagyye1){
    .fld_0 = ((X60Qt_0_ISX54imeX2e0X2etimsagyye1ArefSX52ootX4fbjX2e0X2esysvq0aslZSX5aonedX54imeX2e0X2eR13AnimcallZAfalseZAtrue_timsagyye1)X60Qcthunk_4_timsagyye1), .fld_1 = NIM_NIL}
  );}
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
static inline void arcInc_0_sysvq0asl(NI64* memLoc_0){
  NI64 X60Qx_237 = __atomic_add_fetch((&(*memLoc_0)), IL64(1), __ATOMIC_SEQ_CST);}
