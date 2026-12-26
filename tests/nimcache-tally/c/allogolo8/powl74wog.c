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
typedef struct X60Qt_0_IAarrayAuS16ZS128_powl74wog{
  NU16 a[IL64(128)];}
X60Qt_0_IAarrayAuS16ZS128_powl74wog;
typedef struct X60Qt_0_IAtupleAfS64ZAiS64_fre3u7p9p1{
  NF64 fld_0;
  NI64 fld_1;}
X60Qt_0_IAtupleAfS64ZAiS64_fre3u7p9p1;
typedef struct X60Qt_0_IAarrayAfS32ZS2_powl74wog{
  NF32 a[IL64(2)];}
X60Qt_0_IAarrayAfS32ZS2_powl74wog;
typedef struct X60Qt_0_IAarrayAfS64ZS2_ask5c81m5{
  NF64 a[IL64(2)];}
X60Qt_0_IAarrayAfS64ZS2_ask5c81m5;
typedef struct X60Qt_0_IAarrayAuS64ZS64_powl74wog{
  NU64 a[IL64(64)];}
X60Qt_0_IAarrayAuS64ZS64_powl74wog;
typedef NU8 FloatClass_0_comn7pom51;

#define fcNormal_0_comn7pom51 ((NU8)IL64(0))
#define fcSubnormal_0_comn7pom51 ((NU8)IL64(1))
#define fcZero_0_comn7pom51 ((NU8)IL64(2))
#define fcNegZero_0_comn7pom51 ((NU8)IL64(3))
#define fcNan_0_comn7pom51 ((NU8)IL64(4))
#define fcInf_0_comn7pom51 ((NU8)IL64(5))
#define fcNegInf_0_comn7pom51 ((NU8)IL64(6))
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
static inline void copyMem_0_sysvq0asl(void* dest_8, void* src_5, NI64 size_6);
static inline NF64 abs_1_sysvq0asl(NF64 x_378);
extern LongString_0_sysvq0asl const strlit_0_I582897690723734311_alg6wab0a;
extern void nimStrDestroy(string_0_sysvq0asl s_49);
extern NI64 cQ_signbit_0_Iudoll8_fre3u7p9p1(NF64 x_23);
static inline NB8 isNaN_0_I5o9rpk_exphgqim9(NF64 x_25);
static inline NF64 max_5_sysvq0asl(NF64 x_239, NF64 y_192);
static inline NF64 min_5_sysvq0asl(NF64 x_232, NF64 y_185);
X60Qt_0_IAarrayAfS64ZS2_ask5c81m5 const BPQ_F64_0_powl74wog = {
  .a = {
    1.0, 1.5}}
;
X60Qt_0_IAarrayAfS64ZS2_ask5c81m5 const DPQ_HQ_F64_0_powl74wog = {
  .a = {
    0.0, 0.5849624872207642}}
;
X60Qt_0_IAarrayAfS64ZS2_ask5c81m5 const DPQ_LQ_F64_0_powl74wog = {
  .a = {
    0.0, 1.350039202129749e-8}}
;
X60Qt_0_IAarrayAuS64ZS64_powl74wog const Exp2Tab_0_powl74wog = {
  .a = {
    ((NU64)0ull), ((NU64)4607182418800017408ull), ((NU64)4363093389540324883ull), ((NU64)4607140297302181236ull), ((NU64)4366128403083131757ull), ((NU64)4607100335213349135ull), ((NU64)13588862361555418382ull), ((NU64)4607062579818421073ull), ((NU64)13582886257094398792ull), ((NU64)4607027079437701499ull), ((NU64)4367063335334195040ull), ((NU64)4606993883449571754ull), ((NU64)4365834109879625876ull), ((NU64)4606963042313658936ull), ((NU64)4360319936817113905ull), ((NU64)4606934607594512097ull), ((NU64)4360414030434708406ull), ((NU64)4606908631985796885ull), ((NU64)13588005410925400168ull), ((NU64)4606885169335019979ull), ((NU64)4361066948569222253ull), ((NU64)4606864274668794914ull), ((NU64)4342424336897059857ull), ((NU64)4606846004218661165ull), ((NU64)4356828907110576048ull), ((NU64)4606830415447468583ull), ((NU64)13580849621492512863ull), ((NU64)4606817567076339586ull), ((NU64)4364097860734309385ull), ((NU64)4606807519112221737ull), ((NU64)13586291098077056424ull), ((NU64)4606800332876043653ull), ((NU64)13588402342996091432ull), ((NU64)4606796071031487437ull), ((NU64)13580639192812764879ull), ((NU64)4606794797614391156ull), ((NU64)13581505024848930077ull), ((NU64)4606796578062795143ull), ((NU64)13588320735159072564ull), ((NU64)4606801479247646227ull), ((NU64)4363345029737015988ull), ((NU64)4606809569504174299ull), ((NU64)13573191462042738217ull), ((NU64)4606820918663955941ull), ((NU64)4355455812241575463ull), ((NU64)4606835598087680144ull), ((NU64)13587848060628417301ull), ((NU64)4606853680698631517ull), ((NU64)4362891239881388935ull), ((NU64)4606875241016906669ull), ((NU64)13576337421119623988ull), ((NU64)4606900355194379847ull), ((NU64)4355946959017544883ull), ((NU64)4606929101050434204ull), ((NU64)4352565403421120872ull), ((NU64)4606961558108475497ull), ((NU64)4356286533989107623ull), ((NU64)4606997807633245319ull), ((NU64)13583653763942727199ull), ((NU64)4607037932668951391ull), ((NU64)13587350259894555120ull), ((NU64)4607082018078232794ull), ((NU64)4362409866909812206ull), ((NU64)4607130150581978432ull)}}
;
static inline NF64 powWithLowWord_0_powl74wog(NF64 x_9, NU32 low_0){
  NF64 result_11;
  NU64 X60Qxc_59;
  copyMem_0_sysvq0asl((&X60Qxc_59), (&x_9), sizeof(NU64));
  NU64 X60Qxc_60 = ((NU64)(((NU64)(X60Qxc_59 & ((NU64)18446744069414584320ull))) | ((NU64)low_0)));
  NF64 X60Qxc_61;
  copyMem_0_sysvq0asl((&X60Qxc_61), (&X60Qxc_60), sizeof(NF64));
  result_11 = X60Qxc_61;
  return result_11;}
NF64 powExp2Special_0_powl74wog(NF64 tmp_0, NU64 sbits_0, NB8 big_0){
  NF64 result_13;
  if  (big_0) {
    {
      NU64 X60Qxc_65 = ((NU64)(sbits_0 - ((NU64)(((NU64)1009ull) << IL64(52)))));
      NF64 X60Qxc_66;
      copyMem_0_sysvq0asl((&X60Qxc_66), (&X60Qxc_65), sizeof(NF64));
      NF64 scale_1 = X60Qxc_66;
      NU64 X60Qxc_67 = ((NU64)9151314442816847872ull);
      NF64 X60Qxc_68;
      copyMem_0_sysvq0asl((&X60Qxc_68), (&X60Qxc_67), sizeof(NF64));
      result_13 = ((NF64)(X60Qxc_68 * ((NF64)(scale_1 + ((NF64)(scale_1 * tmp_0))))));
      return result_13;}}
  ;
  NU64 low_1 = ((NU64)(sbits_0 + ((NU64)(((NU64)1022ull) << IL64(52)))));
  NF64 X60Qxc_69;
  copyMem_0_sysvq0asl((&X60Qxc_69), (&low_1), sizeof(NF64));
  NF64 scale_2 = X60Qxc_69;
  NF64 y_9 = ((NF64)(scale_2 + ((NF64)(scale_2 * tmp_0))));
  NF64 X60Qx_19 = abs_1_sysvq0asl(y_9);
  if  (X60Qx_19 < 1.0) {
    {
      NF64 X60Qx_20;
      if  (y_9 < 0.0) {
        {
          X60Qx_20 = -1.0;}}
      else {
        {
          X60Qx_20 = 1.0;}}
      ;
      NF64 one_0 = X60Qx_20;
      NF64 lo_0 = ((NF64)(((NF64)(scale_2 - y_9)) + ((NF64)(scale_2 * tmp_0))));
      NF64 hi_0 = ((NF64)(one_0 + y_9));
      lo_0 = ((NF64)(((NF64)(((NF64)(one_0 - hi_0)) + y_9)) + lo_0));
      y_9 = ((NF64)(((NF64)(hi_0 + lo_0)) - one_0));
      if  (y_9 == 0.0) {
        {
          NU64 X60Qxc_70 = ((NU64)(low_1 & ((NU64)9223372036854775808ull)));
          NF64 X60Qxc_71;
          copyMem_0_sysvq0asl((&X60Qxc_71), (&X60Qxc_70), sizeof(NF64));
          y_9 = X60Qxc_71;}}
      ;}}
  ;
  NU64 X60Qxc_72 = ((NU64)4503599627370496ull);
  NF64 X60Qxc_73;
  copyMem_0_sysvq0asl((&X60Qxc_73), (&X60Qxc_72), sizeof(NF64));
  result_13 = ((NF64)(X60Qxc_73 * y_9));
  return result_13;}
static inline NF64 powExp2_0_powl74wog(NF64 pH_0, NF64 pL_0, NF64 sn_0){
  NF64 result_14;
  NF64 z_1 = ((NF64)(pL_0 + pH_0));
  NF64 X60Qx_21 = abs_1_sysvq0asl(z_1);
  if  ((!(X60Qx_21 < 1100.0))) {
    {
      NF64 X60Qx_22;
      if  (0.0 < z_1) {
        {
          X60Qx_22 = ((NF64)(((NF64)(sn_0 * 1e+300)) * 1e+300));}}
      else {
        {
          X60Qx_22 = ((NF64)(((NF64)(sn_0 * 1e-300)) * 1e-300));}}
      ;
      return X60Qx_22;}}
  ;
  NI32 ki_0 = ((NI32)(((NI32)((NF64)(((NF64)(z_1 * 32.0)) + 35200.5))) - ((NI32)IL64(35200))));
  NF64 qH_0 = ((NF64)(pH_0 - ((NF64)(((NF64)ki_0) * 0.03125))));
  NF64 t_2 = powWithLowWord_0_powl74wog(((NF64)(pL_0 + qH_0)), ((NU32)0ull));
  NF64 u_2 = ((NF64)(t_2 * 0.6931471824645996));
  NF64 v_1 = ((NF64)(((NF64)(((NF64)(pL_0 - ((NF64)(t_2 - qH_0)))) * 0.6931471805599453)) + ((NF64)(t_2 * -1.904654299957768e-9))));
  NF64 r_3 = ((NF64)(u_2 + v_1));
  NF64 r2_0 = ((NF64)(r_3 * r_3));
  NI64 j_1 = ((NI64)((NI32)(ki_0 & ((NI32)IL64(31)))));
  NU64 X60Qxc_74 = Exp2Tab_0_powl74wog.a[((NI)((NI64)(IL64(2) * j_1)))];
  NF64 X60Qxc_75;
  copyMem_0_sysvq0asl((&X60Qxc_75), (&X60Qxc_74), sizeof(NF64));
  NF64 tmp_1 = ((NF64)(((NF64)(((NF64)(X60Qxc_75 + v_1)) + u_2)) + ((NF64)(r2_0 * ((NF64)(((NF64)(0.5 + ((NF64)(r_3 * 0.16666666666666666)))) + ((NF64)(r2_0 * ((NF64)(((NF64)(0.041666666666666664 + ((NF64)(r_3 * 0.008333333333333333)))) + ((NF64)(r2_0 * ((NF64)(0.001388888888888889 + ((NF64)(r_3 * 0.0001984126984126984))))))))))))))));
  NU64 X60Qxc_76;
  copyMem_0_sysvq0asl((&X60Qxc_76), (&sn_0), sizeof(NU64));
  NU64 sbits_1 = ((NU64)(((NU64)(Exp2Tab_0_powl74wog.a[((NI)((NI64)(((NI64)(IL64(2) * j_1)) + IL64(1))))] + ((NU64)(((NU64)((NI64)ki_0)) << IL64(47))))) + ((NU64)(X60Qxc_76 & ((NU64)9223372036854775808ull)))));
  if  (ki_0 < ((NI32)IL64(-30720))) {
    goto XC2QXB4Qct_1;}
  ;
  XC2QXB4Qcz_3: ;
  if  ((!(((NI32)IL64(32736)) <= ki_0))) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qct_1: ;
  {
    NF64 X60Qx_23 = powExp2Special_0_powl74wog(tmp_1, sbits_1, (((NI32)IL64(0)) < ki_0));
    return X60Qx_23;}
  XC2QXB4Qce_2: ;
  NF64 X60Qxc_77;
  copyMem_0_sysvq0asl((&X60Qxc_77), (&sbits_1), sizeof(NF64));
  NF64 scale_3 = X60Qxc_77;
  result_14 = ((NF64)(scale_3 + ((NF64)(scale_3 * tmp_1))));
  return result_14;}
NF64 pow_1_powl74wog(NF64 x_11, NF64 y_1){
  NF64 result_15;
  NF64 t1_1;
  NF64 t2_1;
  NU32 X60Qx_24;
  {
    NF64 xX60Qh_136 = x_11;
    {
      NU64 X60QxcX60Qh_138;
      copyMem_0_sysvq0asl((&X60QxcX60Qh_138), (&xX60Qh_136), sizeof(NU64));
      X60Qx_24 = ((NU32)((NU64)(X60QxcX60Qh_138 >> IL64(32))));
      returnLabelX60Qh_139: ;}}
  NI32 hx_2 = ((NI32)X60Qx_24);
  NU32 lx_0;
  {
    NF64 xX60Qh_140 = x_11;
    {
      NU64 X60QxcX60Qh_142;
      copyMem_0_sysvq0asl((&X60QxcX60Qh_142), (&xX60Qh_140), sizeof(NU64));
      lx_0 = ((NU32)((NU64)(X60QxcX60Qh_142 & ((NU64)4294967295ull))));
      returnLabelX60Qh_143: ;}}
  NU32 X60Qx_25;
  {
    NF64 xX60Qh_144 = y_1;
    {
      NU64 X60QxcX60Qh_146;
      copyMem_0_sysvq0asl((&X60QxcX60Qh_146), (&xX60Qh_144), sizeof(NU64));
      X60Qx_25 = ((NU32)((NU64)(X60QxcX60Qh_146 >> IL64(32))));
      returnLabelX60Qh_147: ;}}
  NI32 hy_1 = ((NI32)X60Qx_25);
  NU32 ly_0;
  {
    NF64 xX60Qh_148 = y_1;
    {
      NU64 X60QxcX60Qh_150;
      copyMem_0_sysvq0asl((&X60QxcX60Qh_150), (&xX60Qh_148), sizeof(NU64));
      ly_0 = ((NU32)((NU64)(X60QxcX60Qh_150 & ((NU64)4294967295ull))));
      returnLabelX60Qh_151: ;}}
  NI32 ix_2 = ((NI32)(hx_2 & ((NI32)IL64(2147483647))));
  NI32 iy_1 = ((NI32)(hy_1 & ((NI32)IL64(2147483647))));
  NI32 yisint_1;
  NI32 k_1;
  NI32 j_2;
  if  (((NU32)(((NU32)iy_1) | ly_0)) == ((NU32)0ull)) {
    {
      return 1.0;}}
  ;
  if  ((!(hx_2 == ((NI32)IL64(1072693248))))) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qcz_3: ;
  if  ((!(lx_0 == ((NU32)0ull)))) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qct_1: ;
  {
    return 1.0;}
  XC2QXB4Qce_2: ;
  if  (((NI32)IL64(2146435072)) < ix_2) {
    goto XC2QXB4Qct_4;}
  ;
  XC2QXB4Qcz_8: ;
  if  ((!(ix_2 == ((NI32)IL64(2146435072))))) {
    goto XC2QXB4Qcz_7;}
  ;
  XC2QXB4Qcz_9: ;
  if  ((!(lx_0 == ((NU32)0ull)))) {
    goto XC2QXB4Qct_4;}
  ;
  XC2QXB4Qcz_7: ;
  if  (((NI32)IL64(2146435072)) < iy_1) {
    goto XC2QXB4Qct_4;}
  ;
  XC2QXB4Qcz_6: ;
  if  ((!(iy_1 == ((NI32)IL64(2146435072))))) {
    goto XC2QXB4Qce_5;}
  ;
  XC2QXB4Qcz_10: ;
  if  (ly_0 == ((NU32)0ull)) {
    goto XC2QXB4Qce_5;}
  ;
  XC2QXB4Qct_4: ;
  {
    result_15 = ((NF64)(x_11 + y_1));
    return result_15;}
  XC2QXB4Qce_5: ;
  yisint_1 = ((NI32)IL64(0));
  if  (hx_2 < ((NI32)IL64(0))) {
    {
      if  (((NI32)IL64(1128267776)) <= iy_1) {
        {
          yisint_1 = ((NI32)IL64(2));}}
      else {
        {
          if  (((NI32)IL64(1072693248)) <= iy_1) {
            {
              k_1 = ((NI32)(((NI32)(((NI32)iy_1) >> ((NU32)IL64(20)))) - ((NI32)IL64(1023))));
              if  (((NI32)IL64(20)) < k_1) {
                {
                  j_2 = ((NI32)((NU32)(ly_0 >> ((NI32)(((NI32)IL64(52)) - k_1)))));
                  if  (((NI32)(j_2 << ((NI32)(((NI32)IL64(52)) - k_1)))) == ((NI32)ly_0)) {
                    {
                      yisint_1 = ((NI32)(((NI32)IL64(2)) - ((NI32)(j_2 & ((NI32)IL64(1))))));}}
                  ;}}
              else {
                {
                  if  (ly_0 == ((NU32)0ull)) {
                    {
                      j_2 = ((NI32)(((NI32)iy_1) >> ((NU32)((NI32)(((NI32)IL64(20)) - k_1)))));
                      if  (((NI32)(j_2 << ((NI32)(((NI32)IL64(20)) - k_1)))) == iy_1) {
                        {
                          yisint_1 = ((NI32)(((NI32)IL64(2)) - ((NI32)(j_2 & ((NI32)IL64(1))))));}}
                      ;}}
                  ;}}
              ;}}
          ;}}
      ;}}
  ;
  if  ((!(ix_2 == ((NI32)IL64(0))))) {
    goto XC2QXB4Qce_12;}
  ;
  XC2QXB4Qcz_14: ;
  if  ((!(lx_0 == ((NU32)0ull)))) {
    goto XC2QXB4Qce_12;}
  ;
  XC2QXB4Qcz_13: ;
  if  ((!(hx_2 < ((NI32)IL64(0))))) {
    goto XC2QXB4Qce_12;}
  ;
  XC2QXB4Qct_11: ;
  {
    if  (hy_1 < ((NI32)IL64(0))) {
      {
        NF64 X60Qx_26;
        if  (yisint_1 == ((NI32)IL64(1))) {
          {
            X60Qx_26 = ((NF64)- INF);}}
        else {
          {
            X60Qx_26 = INF;}}
        ;
        return X60Qx_26;}}
    ;
    NF64 X60Qx_27;
    if  (yisint_1 == ((NI32)IL64(1))) {
      {
        NU64 X60Qxc_78 = ((NU64)9223372036854775808ull);
        NF64 X60Qxc_79;
        copyMem_0_sysvq0asl((&X60Qxc_79), (&X60Qxc_78), sizeof(NF64));
        X60Qx_27 = X60Qxc_79;}}
    else {
      {
        X60Qx_27 = 0.0;}}
    ;
    return X60Qx_27;}
  XC2QXB4Qce_12: ;
  if  (ly_0 == ((NU32)0ull)) {
    {
      if  (iy_1 == ((NI32)IL64(2146435072))) {
        {
          if  (((NI32)(((NI32)(ix_2 - ((NI32)IL64(1072693248)))) | ((NI32)lx_0))) == ((NI32)IL64(0))) {
            {
              return 1.0;}}
          ;
          if  (((NI32)IL64(1072693248)) <= ix_2) {
            {
              NF64 X60Qx_28;
              if  (((NI32)IL64(0)) <= hy_1) {
                {
                  X60Qx_28 = y_1;}}
              else {
                {
                  X60Qx_28 = 0.0;}}
              ;
              return X60Qx_28;}}
          ;
          NF64 X60Qx_29;
          if  (((NI32)IL64(0)) <= hy_1) {
            {
              X60Qx_29 = 0.0;}}
          else {
            {
              X60Qx_29 = ((NF64)- y_1);}}
          ;
          return X60Qx_29;}}
      ;
      if  (iy_1 == ((NI32)IL64(1072693248))) {
        {
          NF64 X60Qx_30;
          if  (((NI32)IL64(0)) <= hy_1) {
            {
              X60Qx_30 = x_11;}}
          else {
            {
              X60Qx_30 = ((NF64)(1.0 / x_11));}}
          ;
          return X60Qx_30;}}
      ;
      if  (hy_1 == ((NI32)IL64(1073741824))) {
        {
          result_15 = ((NF64)(x_11 * x_11));
          return result_15;}}
      ;
      if  ((!(hy_1 == ((NI32)IL64(1071644672))))) {
        goto XC2QXB4Qce_16;}
      ;
      XC2QXB4Qcz_17: ;
      if  ((!(((NI32)IL64(0)) <= hx_2))) {
        goto XC2QXB4Qce_16;}
      ;
      XC2QXB4Qct_15: ;
      {
        NF64 X60Qx_31 = __builtin_sqrt(x_11);
        return X60Qx_31;}
      XC2QXB4Qce_16: ;}}
  ;
  NF64 ax_1 = abs_1_sysvq0asl(x_11);
  if  ((!(lx_0 == ((NU32)0ull)))) {
    goto XC2QXB4Qce_19;}
  ;
  XC2QXB4Qcz_20: ;
  if  (ix_2 == ((NI32)IL64(2146435072))) {
    goto XC2QXB4Qct_18;}
  ;
  XC2QXB4Qcz_22: ;
  if  (ix_2 == ((NI32)IL64(0))) {
    goto XC2QXB4Qct_18;}
  ;
  XC2QXB4Qcz_21: ;
  if  ((!(ix_2 == ((NI32)IL64(1072693248))))) {
    goto XC2QXB4Qce_19;}
  ;
  XC2QXB4Qct_18: ;
  {
    NF64 z_2 = ax_1;
    if  (hy_1 < ((NI32)IL64(0))) {
      {
        z_2 = ((NF64)(1.0 / z_2));}}
    ;
    if  (hx_2 < ((NI32)IL64(0))) {
      {
        if  (((NI32)(((NI32)(ix_2 - ((NI32)IL64(1072693248)))) | yisint_1)) == ((NI32)IL64(0))) {
          {
            z_2 = ((NF64)(((NF64)(z_2 - z_2)) / ((NF64)(z_2 - z_2))));}}
        else {
          {
            if  (yisint_1 == ((NI32)IL64(1))) {
              {
                NU64 X60Qxc_80;
                copyMem_0_sysvq0asl((&X60Qxc_80), (&z_2), sizeof(NU64));
                NU64 X60Qxc_81 = ((NU64)(X60Qxc_80 ^ ((NU64)9223372036854775808ull)));
                NF64 X60Qxc_82;
                copyMem_0_sysvq0asl((&X60Qxc_82), (&X60Qxc_81), sizeof(NF64));
                z_2 = X60Qxc_82;}}
            ;}}
        ;}}
    ;
    return z_2;}
  XC2QXB4Qce_19: ;
  NF64 sn_2 = 1.0;
  if  (hx_2 < ((NI32)IL64(0))) {
    {
      if  (yisint_1 == ((NI32)IL64(0))) {
        {
          result_15 = ((NF64)(((NF64)(x_11 - x_11)) / ((NF64)(x_11 - x_11))));
          return result_15;}}
      ;
      if  (yisint_1 == ((NI32)IL64(1))) {
        {
          sn_2 = -1.0;}}
      ;}}
  ;
  if  ((!(((NI32)IL64(1105199104)) < iy_1))) {
    goto XC2QXB4Qcl_25;}
  ;
  XC2QXB4Qcz_26: ;
  if  (((NI32)IL64(1139802112)) < iy_1) {
    goto XC2QXB4Qct_23;}
  ;
  XC2QXB4Qcz_28: ;
  if  (ix_2 < ((NI32)IL64(1072693247))) {
    goto XC2QXB4Qct_23;}
  ;
  XC2QXB4Qcz_27: ;
  if  ((!(((NI32)IL64(1072693248)) < ix_2))) {
    goto XC2QXB4Qcl_25;}
  ;
  XC2QXB4Qct_23: ;
  {
    NF64 X60Qx_32;
    if  ((ix_2 < ((NI32)IL64(1072693248))) == (hy_1 < ((NI32)IL64(0)))) {
      {
        X60Qx_32 = ((NF64)(((NF64)(sn_2 * 1e+300)) * 1e+300));}}
    else {
      {
        X60Qx_32 = ((NF64)(((NF64)(sn_2 * 1e-300)) * 1e-300));}}
    ;
    return X60Qx_32;}
  goto XC2QXB4Qce_24;
  XC2QXB4Qcl_25: ;
  {
    NI32 n_2 = ((NI32)IL64(0));
    if  (ix_2 < ((NI32)IL64(1048576))) {
      {
        {
          {
            (*(&ax_1)) = ((NF64)((*(&ax_1)) * 9007199254740992.0));
            returnLabelX60Qh_154: ;}}
        n_2 = ((NI32)(n_2 - ((NI32)IL64(53))));
        NU32 X60Qx_33;
        {
          NF64 xX60Qh_155 = ax_1;
          {
            NU64 X60QxcX60Qh_157;
            copyMem_0_sysvq0asl((&X60QxcX60Qh_157), (&xX60Qh_155), sizeof(NU64));
            X60Qx_33 = ((NU32)((NU64)(X60QxcX60Qh_157 >> IL64(32))));
            returnLabelX60Qh_158: ;}}
        ix_2 = ((NI32)X60Qx_33);}}
    ;
    n_2 = ((NI32)(n_2 + ((NI32)(((NI32)(((NI32)ix_2) >> ((NU32)IL64(20)))) - ((NI32)IL64(1023))))));
    j_2 = ((NI32)(ix_2 & ((NI32)IL64(1048575))));
    ix_2 = ((NI32)(j_2 | ((NI32)IL64(1072693248))));
    NI32 interval_0;
    if  (j_2 <= ((NI32)IL64(235662))) {
      {
        interval_0 = ((NI32)IL64(0));}}
    else {
      {
        if  (j_2 < ((NI32)IL64(767610))) {
          {
            interval_0 = ((NI32)IL64(1));}}
        else {
          {
            interval_0 = ((NI32)IL64(0));
            n_2 = ((NI32)(n_2 + ((NI32)IL64(1))));
            ix_2 = ((NI32)(ix_2 - ((NI32)IL64(1048576))));}}
        ;}}
    ;
    {
      NF64 xX60Qh_159 = ax_1;
      NU32 highX60Qh_160 = ((NU32)ix_2);
      {
        NF64 resultX60Qh_161;
        NU64 X60QxcX60Qh_162;
        copyMem_0_sysvq0asl((&X60QxcX60Qh_162), (&xX60Qh_159), sizeof(NU64));
        NU64 X60QxcX60Qh_163 = ((NU64)(((NU64)(X60QxcX60Qh_162 & ((NU64)4294967295ull))) | ((NU64)(((NU64)highX60Qh_160) << IL64(32)))));
        NF64 X60QxcX60Qh_164;
        copyMem_0_sysvq0asl((&X60QxcX60Qh_164), (&X60QxcX60Qh_163), sizeof(NF64));
        resultX60Qh_161 = X60QxcX60Qh_164;
        ax_1 = resultX60Qh_161;
        returnLabelX60Qh_165: ;}}
    NF64 bp_0 = BPQ_F64_0_powl74wog.a[((NI)interval_0)];
    NF64 u_3 = ((NF64)(ax_1 - bp_0));
    NF64 v_2 = ((NF64)(1.0 / ((NF64)(ax_1 + bp_0))));
    NF64 ss_0 = ((NF64)(u_3 * v_2));
    NF64 sH_1;
    {
      NF64 xX60Qh_166 = ss_0;
      {
        NU64 X60QxcX60Qh_169;
        copyMem_0_sysvq0asl((&X60QxcX60Qh_169), (&xX60Qh_166), sizeof(NU64));
        NU64 X60QxcX60Qh_170 = ((NU64)(((NU64)(X60QxcX60Qh_169 & ((NU64)18446744069414584320ull))) | ((NU64)((NU32)0ull))));
        copyMem_0_sysvq0asl((&sH_1), (&X60QxcX60Qh_170), sizeof(NF64));
        returnLabelX60Qh_172: ;}}
    NU32 tHbits_0 = ((NU32)(((NU32)(((NU32)(((NU32)(((NU32)ix_2) >> IL64(1))) | ((NU32)536870912ull))) + ((NU32)524288ull))) + ((NU32)(((NU32)interval_0) << IL64(18)))));
    NU64 X60Qxc_83 = ((NU64)(((NU64)tHbits_0) << IL64(32)));
    NF64 X60Qxc_84;
    copyMem_0_sysvq0asl((&X60Qxc_84), (&X60Qxc_83), sizeof(NF64));
    NF64 tH_1 = X60Qxc_84;
    NF64 tL_1 = ((NF64)(ax_1 - ((NF64)(tH_1 - bp_0))));
    NF64 sL_1 = ((NF64)(v_2 * ((NF64)(((NF64)(u_3 - ((NF64)(sH_1 * tH_1)))) - ((NF64)(sH_1 * tL_1))))));
    NF64 s2_1 = ((NF64)(ss_0 * ss_0));
    NF64 r_4 = ((NF64)(((NF64)(s2_1 * s2_1)) * ((NF64)(0.5999999999999946 + ((NF64)(s2_1 * ((NF64)(0.4285714285785502 + ((NF64)(s2_1 * ((NF64)(0.33333332981837743 + ((NF64)(s2_1 * ((NF64)(0.272728123808534 + ((NF64)(s2_1 * ((NF64)(0.23066074577556175 + ((NF64)(s2_1 * 0.20697501780033842))))))))))))))))))))));
    {
      NF64 yX60Qh_174 = ((NF64)(sL_1 * ((NF64)(sH_1 + ss_0))));
      {
        (*(&r_4)) = ((NF64)((*(&r_4)) + yX60Qh_174));
        returnLabelX60Qh_175: ;}}
    NF64 s2h_0 = ((NF64)(sH_1 * sH_1));
    NF64 tH2_0;
    {
      NF64 xX60Qh_176 = ((NF64)(((NF64)(3.0 + s2h_0)) + r_4));
      {
        NU64 X60QxcX60Qh_179;
        copyMem_0_sysvq0asl((&X60QxcX60Qh_179), (&xX60Qh_176), sizeof(NU64));
        NU64 X60QxcX60Qh_180 = ((NU64)(((NU64)(X60QxcX60Qh_179 & ((NU64)18446744069414584320ull))) | ((NU64)((NU32)0ull))));
        copyMem_0_sysvq0asl((&tH2_0), (&X60QxcX60Qh_180), sizeof(NF64));
        returnLabelX60Qh_182: ;}}
    NF64 tL2_0 = ((NF64)(r_4 - ((NF64)(((NF64)(tH2_0 - 3.0)) - s2h_0))));
    NF64 u2_0 = ((NF64)(sH_1 * tH2_0));
    NF64 v2_0 = ((NF64)(((NF64)(sL_1 * tH2_0)) + ((NF64)(tL2_0 * ss_0))));
    NF64 pH_2;
    {
      NF64 xX60Qh_183 = ((NF64)(u2_0 + v2_0));
      {
        NU64 X60QxcX60Qh_186;
        copyMem_0_sysvq0asl((&X60QxcX60Qh_186), (&xX60Qh_183), sizeof(NU64));
        NU64 X60QxcX60Qh_187 = ((NU64)(((NU64)(X60QxcX60Qh_186 & ((NU64)18446744069414584320ull))) | ((NU64)((NU32)0ull))));
        copyMem_0_sysvq0asl((&pH_2), (&X60QxcX60Qh_187), sizeof(NF64));
        returnLabelX60Qh_189: ;}}
    NF64 pL_2 = ((NF64)(v2_0 - ((NF64)(pH_2 - u2_0))));
    NF64 zH_1 = ((NF64)(0.9617967009544373 * pH_2));
    NF64 zL_1 = ((NF64)(((NF64)(((NF64)(-7.028461650952758e-9 * pH_2)) + ((NF64)(pL_2 * 0.9617966939259756)))) + DPQ_LQ_F64_0_powl74wog.a[((NI)interval_0)]));
    NF64 nf_0 = ((NF64)n_2);
    {
      NF64 xX60Qh_190 = ((NF64)(((NF64)(((NF64)(zH_1 + zL_1)) + DPQ_HQ_F64_0_powl74wog.a[((NI)interval_0)])) + nf_0));
      {
        NU64 X60QxcX60Qh_193;
        copyMem_0_sysvq0asl((&X60QxcX60Qh_193), (&xX60Qh_190), sizeof(NU64));
        NU64 X60QxcX60Qh_194 = ((NU64)(((NU64)(X60QxcX60Qh_193 & ((NU64)18446744069414584320ull))) | ((NU64)((NU32)0ull))));
        copyMem_0_sysvq0asl((&t1_1), (&X60QxcX60Qh_194), sizeof(NF64));
        returnLabelX60Qh_196: ;}}
    t2_1 = ((NF64)(zL_1 - ((NF64)(((NF64)(((NF64)(t1_1 - nf_0)) - DPQ_HQ_F64_0_powl74wog.a[((NI)interval_0)])) - zH_1))));}
  XC2QXB4Qce_24: ;
  NF64 y1_1;
  {
    NF64 xX60Qh_197 = y_1;
    {
      NU64 X60QxcX60Qh_200;
      copyMem_0_sysvq0asl((&X60QxcX60Qh_200), (&xX60Qh_197), sizeof(NU64));
      NU64 X60QxcX60Qh_201 = ((NU64)(((NU64)(X60QxcX60Qh_200 & ((NU64)18446744069414584320ull))) | ((NU64)((NU32)0ull))));
      copyMem_0_sysvq0asl((&y1_1), (&X60QxcX60Qh_201), sizeof(NF64));
      returnLabelX60Qh_203: ;}}
  NF64 pL_3 = ((NF64)(((NF64)(((NF64)(y_1 - y1_1)) * t1_1)) + ((NF64)(y_1 * t2_1))));
  NF64 pH_3 = ((NF64)(y1_1 * t1_1));
  result_15 = powExp2_0_powl74wog(pH_3, pL_3, sn_2);
  return result_15;}
NF64 hypot_1_powl74wog(NF64 x_13, NF64 y_3){
  NF64 result_17;
  {
    FloatClass_0_comn7pom51 X60Qx_47;
    {
      {
        string_0_sysvq0asl X60QxX60Qh_279 = (string_0_sysvq0asl){
          .bytes_0 = 2334397804780677630ull, .more_0 = (&strlit_0_I582897690723734311_alg6wab0a)}
        ;
        NI64 rX60Qh_280;
        {
          NF64 xX60Qh_286 = x_13;
          {
            NU64 X60QxcX60Qh_288;
            copyMem_0_sysvq0asl((&X60QxcX60Qh_288), (&xX60Qh_286), sizeof(NU64));
            NU64 bX60Qh_289 = X60QxcX60Qh_288;
            NU64 expX60Qh_290 = ((NU64)(((NU64)(bX60Qh_289 >> IL64(52))) & ((NU64)2047ull)));
            NU64 mantX60Qh_291 = ((NU64)(bX60Qh_289 & ((NU64)4503599627370495ull)));
            NI64 X60QxX60Qh_292;
            if  (expX60Qh_290 == ((NU64)2047ull)) {
              {
                NI64 X60QxX60Qh_293;
                if  (mantX60Qh_291 == ((NU64)0ull)) {
                  {
                    X60QxX60Qh_293 = ((NI64)IL64(3));}}
                else {
                  {
                    X60QxX60Qh_293 = ((NI64)IL64(4));}}
                ;
                X60QxX60Qh_292 = X60QxX60Qh_293;}}
            else {
              {
                if  (expX60Qh_290 == ((NU64)0ull)) {
                  {
                    NI64 X60QxX60Qh_294;
                    if  (mantX60Qh_291 == ((NU64)0ull)) {
                      {
                        X60QxX60Qh_294 = ((NI64)IL64(2));}}
                    else {
                      {
                        X60QxX60Qh_294 = ((NI64)IL64(1));}}
                    ;
                    X60QxX60Qh_292 = X60QxX60Qh_294;}}
                else {
                  {
                    X60QxX60Qh_292 = ((NI64)IL64(0));}}
                ;}}
            ;
            rX60Qh_280 = X60QxX60Qh_292;
            returnLabelX60Qh_295: ;}}
        if  (rX60Qh_280 == ((NI64)IL64(0))) {
          {
            X60Qx_47 = IL64(0);}}
        else {
          {
            if  (rX60Qh_280 == ((NI64)IL64(1))) {
              {
                X60Qx_47 = IL64(1);}}
            else {
              {
                if  (rX60Qh_280 == ((NI64)IL64(2))) {
                  {
                    FloatClass_0_comn7pom51 X60QxX60Qh_281;
                    NB8 X60QxX60Qh_282;
                    {
                      {
                        string_0_sysvq0asl X60QxX60Qh_298 = (string_0_sysvq0asl){
                          .bytes_0 = 2334397804780677630ull, .more_0 = (&strlit_0_I582897690723734311_alg6wab0a)}
                        ;
                        NI64 X60QxX60Qh_299;
                        {
                          NF64 xX60Qh_301 = x_13;
                          {
                            NI64 X60QxX60Qh_303;
                            NU64 X60QxcX60Qh_304;
                            copyMem_0_sysvq0asl((&X60QxcX60Qh_304), (&xX60Qh_301), sizeof(NU64));
                            if  ((!(((NU64)(X60QxcX60Qh_304 >> IL64(63))) == ((NU64)0ull)))) {
                              {
                                X60QxX60Qh_303 = IL64(1);}}
                            else {
                              {
                                X60QxX60Qh_303 = IL64(0);}}
                            ;
                            X60QxX60Qh_299 = X60QxX60Qh_303;
                            returnLabelX60Qh_305: ;}}
                        X60QxX60Qh_282 = (!(X60QxX60Qh_299 == IL64(0)));
                        nimStrDestroy(X60QxX60Qh_298);
                        returnLabelX60Qh_300: ;}}
                    if  (X60QxX60Qh_282) {
                      {
                        X60QxX60Qh_281 = IL64(3);}}
                    else {
                      {
                        X60QxX60Qh_281 = IL64(2);}}
                    ;
                    X60Qx_47 = X60QxX60Qh_281;}}
                else {
                  {
                    if  (rX60Qh_280 == ((NI64)IL64(4))) {
                      {
                        X60Qx_47 = IL64(4);}}
                    else {
                      {
                        if  (rX60Qh_280 == ((NI64)IL64(3))) {
                          {
                            FloatClass_0_comn7pom51 X60QxX60Qh_283;
                            NB8 X60QxX60Qh_284;
                            {
                              {
                                string_0_sysvq0asl X60QxX60Qh_308 = (string_0_sysvq0asl){
                                  .bytes_0 = 2334397804780677630ull, .more_0 = (&strlit_0_I582897690723734311_alg6wab0a)}
                                ;
                                NI64 X60QxX60Qh_309;
                                {
                                  NF64 xX60Qh_311 = x_13;
                                  {
                                    NI64 X60QxX60Qh_313;
                                    NU64 X60QxcX60Qh_314;
                                    copyMem_0_sysvq0asl((&X60QxcX60Qh_314), (&xX60Qh_311), sizeof(NU64));
                                    if  ((!(((NU64)(X60QxcX60Qh_314 >> IL64(63))) == ((NU64)0ull)))) {
                                      {
                                        X60QxX60Qh_313 = IL64(1);}}
                                    else {
                                      {
                                        X60QxX60Qh_313 = IL64(0);}}
                                    ;
                                    X60QxX60Qh_309 = X60QxX60Qh_313;
                                    returnLabelX60Qh_315: ;}}
                                X60QxX60Qh_284 = (!(X60QxX60Qh_309 == IL64(0)));
                                nimStrDestroy(X60QxX60Qh_308);
                                returnLabelX60Qh_310: ;}}
                            if  (X60QxX60Qh_284) {
                              {
                                X60QxX60Qh_283 = IL64(6);}}
                            else {
                              {
                                X60QxX60Qh_283 = IL64(5);}}
                            ;
                            X60Qx_47 = X60QxX60Qh_283;}}
                        else {
                          {
                            X60Qx_47 = IL64(4);}}
                        ;}}
                    ;}}
                ;}}
            ;}}
        ;
        nimStrDestroy(X60QxX60Qh_279);
        returnLabelX60Qh_285: ;}}
    NU8 X60Qdesugar_6 = ((NU8)96ull);
    NU64 X60Qdesugar_7 = ((NU)X60Qx_47);
    if  (((NU8)(X60Qdesugar_6 & ((NU8)(((NU8)IL64(1)) << ((NU)(X60Qdesugar_7 & 7ull)))))) != 0ull) {
      {
        goto X60QL_46;}}
    ;
    {
      FloatClass_0_comn7pom51 X60Qx_48;
      {
        {
          string_0_sysvq0asl X60QxX60Qh_318 = (string_0_sysvq0asl){
            .bytes_0 = 2334397804780677630ull, .more_0 = (&strlit_0_I582897690723734311_alg6wab0a)}
          ;
          NI64 rX60Qh_319;
          {
            NF64 xX60Qh_325 = y_3;
            {
              NU64 X60QxcX60Qh_327;
              copyMem_0_sysvq0asl((&X60QxcX60Qh_327), (&xX60Qh_325), sizeof(NU64));
              NU64 bX60Qh_328 = X60QxcX60Qh_327;
              NU64 expX60Qh_329 = ((NU64)(((NU64)(bX60Qh_328 >> IL64(52))) & ((NU64)2047ull)));
              NU64 mantX60Qh_330 = ((NU64)(bX60Qh_328 & ((NU64)4503599627370495ull)));
              NI64 X60QxX60Qh_331;
              if  (expX60Qh_329 == ((NU64)2047ull)) {
                {
                  NI64 X60QxX60Qh_332;
                  if  (mantX60Qh_330 == ((NU64)0ull)) {
                    {
                      X60QxX60Qh_332 = ((NI64)IL64(3));}}
                  else {
                    {
                      X60QxX60Qh_332 = ((NI64)IL64(4));}}
                  ;
                  X60QxX60Qh_331 = X60QxX60Qh_332;}}
              else {
                {
                  if  (expX60Qh_329 == ((NU64)0ull)) {
                    {
                      NI64 X60QxX60Qh_333;
                      if  (mantX60Qh_330 == ((NU64)0ull)) {
                        {
                          X60QxX60Qh_333 = ((NI64)IL64(2));}}
                      else {
                        {
                          X60QxX60Qh_333 = ((NI64)IL64(1));}}
                      ;
                      X60QxX60Qh_331 = X60QxX60Qh_333;}}
                  else {
                    {
                      X60QxX60Qh_331 = ((NI64)IL64(0));}}
                  ;}}
              ;
              rX60Qh_319 = X60QxX60Qh_331;
              returnLabelX60Qh_334: ;}}
          if  (rX60Qh_319 == ((NI64)IL64(0))) {
            {
              X60Qx_48 = IL64(0);}}
          else {
            {
              if  (rX60Qh_319 == ((NI64)IL64(1))) {
                {
                  X60Qx_48 = IL64(1);}}
              else {
                {
                  if  (rX60Qh_319 == ((NI64)IL64(2))) {
                    {
                      FloatClass_0_comn7pom51 X60QxX60Qh_320;
                      NB8 X60QxX60Qh_321;
                      {
                        {
                          string_0_sysvq0asl X60QxX60Qh_337 = (string_0_sysvq0asl){
                            .bytes_0 = 2334397804780677630ull, .more_0 = (&strlit_0_I582897690723734311_alg6wab0a)}
                          ;
                          NI64 X60QxX60Qh_338;
                          {
                            NF64 xX60Qh_340 = y_3;
                            {
                              NI64 X60QxX60Qh_342;
                              NU64 X60QxcX60Qh_343;
                              copyMem_0_sysvq0asl((&X60QxcX60Qh_343), (&xX60Qh_340), sizeof(NU64));
                              if  ((!(((NU64)(X60QxcX60Qh_343 >> IL64(63))) == ((NU64)0ull)))) {
                                {
                                  X60QxX60Qh_342 = IL64(1);}}
                              else {
                                {
                                  X60QxX60Qh_342 = IL64(0);}}
                              ;
                              X60QxX60Qh_338 = X60QxX60Qh_342;
                              returnLabelX60Qh_344: ;}}
                          X60QxX60Qh_321 = (!(X60QxX60Qh_338 == IL64(0)));
                          nimStrDestroy(X60QxX60Qh_337);
                          returnLabelX60Qh_339: ;}}
                      if  (X60QxX60Qh_321) {
                        {
                          X60QxX60Qh_320 = IL64(3);}}
                      else {
                        {
                          X60QxX60Qh_320 = IL64(2);}}
                      ;
                      X60Qx_48 = X60QxX60Qh_320;}}
                  else {
                    {
                      if  (rX60Qh_319 == ((NI64)IL64(4))) {
                        {
                          X60Qx_48 = IL64(4);}}
                      else {
                        {
                          if  (rX60Qh_319 == ((NI64)IL64(3))) {
                            {
                              FloatClass_0_comn7pom51 X60QxX60Qh_322;
                              NB8 X60QxX60Qh_323;
                              {
                                {
                                  string_0_sysvq0asl X60QxX60Qh_347 = (string_0_sysvq0asl){
                                    .bytes_0 = 2334397804780677630ull, .more_0 = (&strlit_0_I582897690723734311_alg6wab0a)}
                                  ;
                                  NI64 X60QxX60Qh_348 = cQ_signbit_0_Iudoll8_fre3u7p9p1(y_3);
                                  X60QxX60Qh_323 = (!(X60QxX60Qh_348 == IL64(0)));
                                  nimStrDestroy(X60QxX60Qh_347);
                                  returnLabelX60Qh_349: ;}}
                              if  (X60QxX60Qh_323) {
                                {
                                  X60QxX60Qh_322 = IL64(6);}}
                              else {
                                {
                                  X60QxX60Qh_322 = IL64(5);}}
                              ;
                              X60Qx_48 = X60QxX60Qh_322;}}
                          else {
                            {
                              X60Qx_48 = IL64(4);}}
                          ;}}
                      ;}}
                  ;}}
              ;}}
          ;
          nimStrDestroy(X60QxX60Qh_318);
          returnLabelX60Qh_324: ;}}
      NU8 X60Qdesugar_8 = ((NU8)96ull);
      NU64 X60Qdesugar_9 = ((NU)X60Qx_48);
      if  ((!(((NU8)(X60Qdesugar_8 & ((NU8)(((NU8)IL64(1)) << ((NU)(X60Qdesugar_9 & 7ull)))))) != 0ull))) {
        {
          goto X60QL_45;}}
      ;}
    X60QL_46: ;
    return INF;}
  X60QL_45: ;
  {
    NB8 X60Qx_51 = isNaN_0_I5o9rpk_exphgqim9(x_13);
    if  (X60Qx_51) {
      {
        goto X60QL_50;}}
    ;
    {
      NB8 X60Qx_52 = isNaN_0_I5o9rpk_exphgqim9(y_3);
      if  ((!X60Qx_52)) {
        {
          goto X60QL_49;}}
      ;}
    X60QL_50: ;
    result_17 = ((NF64)(x_13 + y_3));
    return result_17;}
  X60QL_49: ;
  NF64 ax_3 = abs_1_sysvq0asl(x_13);
  NF64 ay_1 = abs_1_sysvq0asl(y_3);
  NF64 large_1 = max_5_sysvq0asl(ax_3, ay_1);
  NF64 small_1 = min_5_sysvq0asl(ax_3, ay_1);
  if  (large_1 == 0.0) {
    {
      return 0.0;}}
  ;
  NF64 ratio_1 = ((NF64)(small_1 / large_1));
  NF64 X60Qx_53 = __builtin_sqrt(((NF64)(1.0 + ((NF64)(ratio_1 * ratio_1)))));
  result_17 = ((NF64)(large_1 * X60Qx_53));
  return result_17;}
static inline void copyMem_0_sysvq0asl(void* dest_8, void* src_5, NI64 size_6){
  memcpy(dest_8, src_5, ((size_t)size_6));}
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
static inline NB8 isNaN_0_I5o9rpk_exphgqim9(NF64 x_25){
  NB8 result_13;
  string_0_sysvq0asl X60Qx_13 = (string_0_sysvq0asl){
    .bytes_0 = 2334397804780677630ull, .more_0 = (&strlit_0_I582897690723734311_alg6wab0a)}
  ;
  NI64 X60Qx_14;
  {
    NF64 xX60Qh_44 = x_25;
    {
      NU64 X60QxcX60Qh_46;
      copyMem_0_sysvq0asl((&X60QxcX60Qh_46), (&xX60Qh_44), sizeof(NU64));
      NU64 bX60Qh_47 = X60QxcX60Qh_46;
      NI64 X60QxX60Qh_48;
      if  ((!(((NU64)(((NU64)(bX60Qh_47 >> IL64(52))) & ((NU64)2047ull))) == ((NU64)2047ull)))) {
        goto XC2QXB4QclX60Qh_51;}
      ;
      XC2QXB4QczX60Qh_49: ;
      if  (((NU64)(bX60Qh_47 & ((NU64)4503599627370495ull))) == ((NU64)0ull)) {
        goto XC2QXB4QclX60Qh_51;}
      ;
      XC2QXB4QctX60Qh_50: ;
      {
        X60QxX60Qh_48 = IL64(1);}
      goto XC2QXB4QceX60Qh_52;
      XC2QXB4QclX60Qh_51: ;
      {
        X60QxX60Qh_48 = IL64(0);}
      XC2QXB4QceX60Qh_52: ;
      X60Qx_14 = X60QxX60Qh_48;
      returnLabelX60Qh_53: ;}}
  result_13 = (!(X60Qx_14 == IL64(0)));
  nimStrDestroy(X60Qx_13);
  return result_13;}
static inline NF64 max_5_sysvq0asl(NF64 x_239, NF64 y_192){
  NF64 result_34;
  NF64 X60Qx_11;
  if  (y_192 <= x_239) {
    goto XC2QXB4Qct_1;}
  ;
  XC2QXB4Qcz_4: ;
  if  (y_192 == y_192) {
    goto XC2QXB4Qcl_3;}
  ;
  XC2QXB4Qct_1: ;
  {
    X60Qx_11 = x_239;}
  goto XC2QXB4Qce_2;
  XC2QXB4Qcl_3: ;
  {
    X60Qx_11 = y_192;}
  XC2QXB4Qce_2: ;
  result_34 = X60Qx_11;
  return result_34;}
static inline NF64 min_5_sysvq0asl(NF64 x_232, NF64 y_185){
  NF64 result_23;
  NF64 X60Qx_5;
  if  (x_232 <= y_185) {
    goto XC2QXB4Qct_1;}
  ;
  XC2QXB4Qcz_4: ;
  if  (y_185 == y_185) {
    goto XC2QXB4Qcl_3;}
  ;
  XC2QXB4Qct_1: ;
  {
    X60Qx_5 = x_232;}
  goto XC2QXB4Qce_2;
  XC2QXB4Qcl_3: ;
  {
    X60Qx_5 = y_185;}
  XC2QXB4Qce_2: ;
  result_23 = X60Qx_5;
  return result_23;}
