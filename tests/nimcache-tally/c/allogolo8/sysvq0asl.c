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
typedef struct Rtti_0_sysvq0asl Rtti_0_sysvq0asl;
typedef struct CoroutineBase_0_sysvq0asl CoroutineBase_0_sysvq0asl;
typedef struct Continuation_0_sysvq0asl Continuation_0_sysvq0asl;
typedef struct Join_0_sysvq0asl Join_0_sysvq0asl;
typedef struct LongString_0_sysvq0asl LongString_0_sysvq0asl;
typedef struct Trunk_0_sysvq0asl Trunk_0_sysvq0asl;
typedef struct LLChunk_0_sysvq0asl LLChunk_0_sysvq0asl;
typedef struct AvlNode_0_sysvq0asl AvlNode_0_sysvq0asl;
typedef struct FreeCell_0_sysvq0asl FreeCell_0_sysvq0asl;
typedef struct RegionHandle_0_sysvq0asl RegionHandle_0_sysvq0asl;
typedef struct SmallChunk_0_sysvq0asl SmallChunk_0_sysvq0asl;
typedef struct BigChunk_0_sysvq0asl BigChunk_0_sysvq0asl;
typedef struct HeapLinks_0_sysvq0asl HeapLinks_0_sysvq0asl;
typedef struct MemRegion_0_sysvq0asl MemRegion_0_sysvq0asl;
typedef struct RootObj_0_sysvq0asl RootObj_0_sysvq0asl;
typedef struct Exception_0_sysvq0asl Exception_0_sysvq0asl;
typedef struct RootObj_0_sysvq0asl{
  Rtti_0_sysvq0asl* vt_00;}
RootObj_0_sysvq0asl;
typedef N_NIMCALL_PTR(Continuation_0_sysvq0asl,  X60Qt_0_IAptrSX43oroutineX42aseX2e0X2esysvq0aslZSX43ontinuationX2e0X2eR28AnimcallZAfalseZAR73_sysvq0asl)(CoroutineBase_0_sysvq0asl*);
typedef struct Continuation_0_sysvq0asl{
  X60Qt_0_IAptrSX43oroutineX42aseX2e0X2esysvq0aslZSX43ontinuationX2e0X2eR28AnimcallZAfalseZAR73_sysvq0asl fn_0;
  CoroutineBase_0_sysvq0asl* env_0;}
Continuation_0_sysvq0asl;
typedef struct CoroutineBase_0_sysvq0asl{
  RootObj_0_sysvq0asl Q;
  Continuation_0_sysvq0asl caller_0;
  CoroutineBase_0_sysvq0asl* callee_0;}
CoroutineBase_0_sysvq0asl;
typedef struct iterAdvanceX60Qcoro_0_sysvq0asl{
  CoroutineBase_0_sysvq0asl Q;
  Join_0_sysvq0asl* jX60Qf_0_sysvq0asl;}
iterAdvanceX60Qcoro_0_sysvq0asl;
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
typedef struct X60Qt_0_IAarrayAcS8ZS20_sysvq0asl{
  NC8 a[IL64(20)];}
X60Qt_0_IAarrayAcS8ZS20_sysvq0asl;
typedef struct NumBuffer_0_sysvq0asl{
  X60Qt_0_IAarrayAcS8ZS20_sysvq0asl buf_0;}
NumBuffer_0_sysvq0asl;
typedef struct X60Qt_0_IAarrayAuS64ZS8_fol00sf7x1{
  NU64 a[IL64(8)];}
X60Qt_0_IAarrayAuS64ZS8_fol00sf7x1;
typedef struct Trunk_0_sysvq0asl{
  Trunk_0_sysvq0asl* next_0;
  NI64 key_0;
  X60Qt_0_IAarrayAuS64ZS8_fol00sf7x1 bits_0;}
Trunk_0_sysvq0asl;
typedef struct X60Qt_0_IAarrayAptrSX54runkX2e0X2esysvq0aslZS256_sysvq0asl{
  Trunk_0_sysvq0asl* a[IL64(256)];}
X60Qt_0_IAarrayAptrSX54runkX2e0X2esysvq0aslZS256_sysvq0asl;
typedef struct IntSet_0_sysvq0asl{
  X60Qt_0_IAarrayAptrSX54runkX2e0X2esysvq0aslZS256_sysvq0asl data_0;}
IntSet_0_sysvq0asl;
typedef struct LLChunk_0_sysvq0asl{
  NI64 size_0;
  NI64 acc_0;
  LLChunk_0_sysvq0asl* next_0;}
LLChunk_0_sysvq0asl;
typedef struct X60Qt_0_IAarrayAptrSX41vlX4eodeX2e0X2esysvq0aslZS2_sysvq0asl{
  AvlNode_0_sysvq0asl* a[IL64(2)];}
X60Qt_0_IAarrayAptrSX41vlX4eodeX2e0X2esysvq0aslZS2_sysvq0asl;
typedef struct AvlNode_0_sysvq0asl{
  X60Qt_0_IAarrayAptrSX41vlX4eodeX2e0X2esysvq0aslZS2_sysvq0asl link_0;
  NI64 key_0;
  NI64 upperBound_0;
  NI64 level_0;}
AvlNode_0_sysvq0asl;
typedef struct FreeCell_0_sysvq0asl{
  FreeCell_0_sysvq0asl* next_0;
  NI64 alignment_0;}
FreeCell_0_sysvq0asl;
typedef struct BaseChunk_0_sysvq0asl{
  NI64 prevSize_0;
  NI64 size_0;
  RegionHandle_0_sysvq0asl* owner_0;}
BaseChunk_0_sysvq0asl;
typedef struct SmallChunk_0_sysvq0asl{
  BaseChunk_0_sysvq0asl Q;
  SmallChunk_0_sysvq0asl* next_0;
  SmallChunk_0_sysvq0asl* prev_0;
  FreeCell_0_sysvq0asl* freeList_0;
  NI32 free_0;
  NU32 acc_0;
  NI32 foreignCells_0;
  NI32 chunkAlignOff_0;
   NIM_ALIGN(16)NU8 data_0[];}
SmallChunk_0_sysvq0asl;
typedef struct BigChunk_0_sysvq0asl{
  BaseChunk_0_sysvq0asl Q;
  BigChunk_0_sysvq0asl* next_0;
  BigChunk_0_sysvq0asl* prev_0;
   NIM_ALIGN(16)NU8 data_0[];}
BigChunk_0_sysvq0asl;
typedef struct X60Qt_0_IAtupleAptrSX42igX43hunkX2e0X2esysvq0aslZAiS64_sysvq0asl{
  BigChunk_0_sysvq0asl* fld_0;
  NI64 fld_1;}
X60Qt_0_IAtupleAptrSX42igX43hunkX2e0X2esysvq0aslZAiS64_sysvq0asl;
typedef struct X60Qt_0_IAarrayAtupleAptrSX42igX43hunkX2e0X2esysvq0aslZAiS64ZZS30_sysvq0asl{
  X60Qt_0_IAtupleAptrSX42igX43hunkX2e0X2esysvq0aslZAiS64_sysvq0asl a[IL64(30)];}
X60Qt_0_IAarrayAtupleAptrSX42igX43hunkX2e0X2esysvq0aslZAiS64ZZS30_sysvq0asl;
typedef struct HeapLinks_0_sysvq0asl{
  NI64 count_0;
  X60Qt_0_IAarrayAtupleAptrSX42igX43hunkX2e0X2esysvq0aslZAiS64ZZS30_sysvq0asl chunks_0;
  HeapLinks_0_sysvq0asl* next_0;}
HeapLinks_0_sysvq0asl;
typedef struct X60Qt_0_IAarrayAptrSX53mallX43hunkX2e0X2esysvq0aslZS256_sysvq0asl{
  SmallChunk_0_sysvq0asl* a[IL64(256)];}
X60Qt_0_IAarrayAptrSX53mallX43hunkX2e0X2esysvq0aslZS256_sysvq0asl;
typedef struct X60Qt_0_IAarrayAuS32ZS24_sysvq0asl{
  NU32 a[IL64(24)];}
X60Qt_0_IAarrayAuS32ZS24_sysvq0asl;
typedef struct X60Qt_0_IAarrayAptrSX42igX43hunkX2e0X2esysvq0aslZS32_sysvq0asl{
  BigChunk_0_sysvq0asl* a[IL64(32)];}
X60Qt_0_IAarrayAptrSX42igX43hunkX2e0X2esysvq0aslZS32_sysvq0asl;
typedef struct X60Qt_0_IAarrayAR0AptrSX42igX43hunkX2e0X2esysvq0aslZS32ZS24_sysvq0asl{
  X60Qt_0_IAarrayAptrSX42igX43hunkX2e0X2esysvq0aslZS32_sysvq0asl a[IL64(24)];}
X60Qt_0_IAarrayAR0AptrSX42igX43hunkX2e0X2esysvq0aslZS32ZS24_sysvq0asl;
typedef struct MemRegion_0_sysvq0asl{
  RegionHandle_0_sysvq0asl* regionHandle_0;
  X60Qt_0_IAarrayAptrSX53mallX43hunkX2e0X2esysvq0aslZS256_sysvq0asl freeSmallChunks_0;
  NU32 flBitmap_0;
  X60Qt_0_IAarrayAuS32ZS24_sysvq0asl slBitmap_0;
  X60Qt_0_IAarrayAR0AptrSX42igX43hunkX2e0X2esysvq0aslZS32ZS24_sysvq0asl matrix_0;
  LLChunk_0_sysvq0asl* llmem_0;
  NI64 currMem_0;
  NI64 maxMem_0;
  NI64 freeMem_0;
  NI64 occ_0;
  NI64 lastSize_0;
  BigChunk_0_sysvq0asl* sharedFreeListBigChunks_0;
  IntSet_0_sysvq0asl chunkStarts_0;
  NB8 lockActive_0;
  NB8 locked_0;
  NB8 blockChunkSizeIncrease_0;
  NI64 nextChunkSize_0;
  HeapLinks_0_sysvq0asl heapLinks_0;}
MemRegion_0_sysvq0asl;
typedef struct X60Qt_0_IAarrayAptrSX46reeX43ellX2e0X2esysvq0aslZS256_sysvq0asl{
  FreeCell_0_sysvq0asl* a[IL64(256)];}
X60Qt_0_IAarrayAptrSX46reeX43ellX2e0X2esysvq0aslZS256_sysvq0asl;
typedef struct RegionHandle_0_sysvq0asl{
  X60Qt_0_IAarrayAptrSX46reeX43ellX2e0X2esysvq0aslZS256_sysvq0asl sharedFreeLists_0;
  BigChunk_0_sysvq0asl* sharedFreeListBigChunks_0;
  MemRegion_0_sysvq0asl region_0;
  RegionHandle_0_sysvq0asl* next_0;
  MemRegion_0_sysvq0asl* live_0;
  RegionHandle_0_sysvq0asl* allNext_0;
  NI64 state_0;
  NI64 seenEpoch_0;
  NI64 seenRelease_0;
  NI64 occSnapshot_0;
  NB8 participant_0;}
RegionHandle_0_sysvq0asl;
typedef struct Rtti_0_sysvq0asl{
  NI64 dl_0;
  NU32* dy_0;
  void* mt_0[];}
Rtti_0_sysvq0asl;
typedef struct Single_0_sysvq0asl{
  NU32 bits_0;}
Single_0_sysvq0asl;
typedef struct FloatingDecimal32_0_sysvq0asl{
  NU32 digits_0;
  NI64 exponent_0;}
FloatingDecimal32_0_sysvq0asl;
typedef struct Double_0_sysvq0asl{
  NU64 bits_0;}
Double_0_sysvq0asl;
typedef struct uint64x2_0_sysvq0asl{
  NU64 hi_0;
  NU64 lo_0;}
uint64x2_0_sysvq0asl;
typedef struct MulCmp_0_sysvq0asl{
  NU64 mul_0;
  NU64 cmp_0;}
MulCmp_0_sysvq0asl;
typedef struct FloatingDecimal64_0_sysvq0asl{
  NU64 significand_0;
  NI64 exponent_0;}
FloatingDecimal64_0_sysvq0asl;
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
typedef struct Join_0_sysvq0asl{
  CoroutineBase_0_sysvq0asl Q;
  NI64 done_0;
  Continuation_0_sysvq0asl resume_0;}
Join_0_sysvq0asl;
typedef NU8 TypeOfMode_0_sysvq0asl;

#define typeOfProc_0_sysvq0asl ((NU8)IL64(0))
#define typeOfIter_0_sysvq0asl ((NU8)IL64(1))
typedef struct Exception_0_sysvq0asl{
  RootObj_0_sysvq0asl Q;
  string_0_sysvq0asl msg_0;}
Exception_0_sysvq0asl;
typedef struct openArray_0_Ijk0jkw1_decf3yauh1{
  NC8* a_0;
  NI64 len_0;}
openArray_0_Ijk0jkw1_decf3yauh1;
typedef struct HSlice_0_I6e0t4q1_ans73xenm{
  NI64 a_0;
  NI64 b_0;}
HSlice_0_I6e0t4q1_ans73xenm;
typedef struct HSlice_0_Ii5kgy01_ans73xenm{
  NI64 a_0;
  NI64 b_0;}
HSlice_0_Ii5kgy01_ans73xenm;
typedef struct X60Qt_0_IArefSX52ootX4fbjX2e0X2esysvq0asl_elef3abwb1{
  NI r_00;
  RootObj_0_sysvq0asl d_00;}
X60Qt_0_IArefSX52ootX4fbjX2e0X2esysvq0asl_elef3abwb1;
typedef struct X60Qt_0_IAarrayAcS8ZS200_sysvq0asl{
  NC8 a[IL64(200)];}
X60Qt_0_IAarrayAcS8ZS200_sysvq0asl;
typedef N_NIMCALL_PTR(void,  X60Qt_0_ISEAnimcallZAfalseZAR11_sysvq0asl)(void);
typedef struct X60Qt_0_IAarrayAiS8ZS256_sysvq0asl{
  NI8 a[IL64(256)];}
X60Qt_0_IAarrayAiS8ZS256_sysvq0asl;
typedef struct X60Qt_0_IAarrayAuS8ZS256_sysvq0asl{
  NU8 a[IL64(256)];}
X60Qt_0_IAarrayAuS8ZS256_sysvq0asl;
typedef struct X60Qt_0_IAtupleAiS64ZAiS64_ans73xenm{
  NI64 fld_0;
  NI64 fld_1;}
X60Qt_0_IAtupleAiS64ZAiS64_ans73xenm;
typedef struct X60Qt_0_IAtupleArangetypeAiS64ZS0S23ZAR6AiS64ZS0S31_sysvq0asl{
  NI64 fld_0;
  NI64 fld_1;}
X60Qt_0_IAtupleArangetypeAiS64ZS0S23ZAR6AiS64ZS0S31_sysvq0asl;
typedef N_NIMCALL_PTR(void,  X60Qt_0_IAiS64ZSEAnimcallZAfalseZAR17_sysvq0asl)(NI64);
typedef struct X60Qt_0_IAarrayAiS8ZS100_sysvq0asl{
  NI8 a[IL64(100)];}
X60Qt_0_IAarrayAiS8ZS100_sysvq0asl;
typedef struct X60Qt_0_IAarrayAuS64ZS77_sysvq0asl{
  NU64 a[IL64(77)];}
X60Qt_0_IAarrayAuS64ZS77_sysvq0asl;
typedef struct X60Qt_0_IAarraySuint64x2X2e0X2esysvq0aslS619_sysvq0asl{
  uint64x2_0_sysvq0asl a[IL64(619)];}
X60Qt_0_IAarraySuint64x2X2e0X2esysvq0aslS619_sysvq0asl;
typedef struct X60Qt_0_IAarraySX4dulX43mpX2e0X2esysvq0aslS25_sysvq0asl{
  MulCmp_0_sysvq0asl a[IL64(25)];}
X60Qt_0_IAarraySX4dulX43mpX2e0X2esysvq0aslS25_sysvq0asl;
typedef struct X60Qt_0_IAarrayAcS8ZS16_sysvq0asl{
  NC8 a[IL64(16)];}
X60Qt_0_IAarrayAcS8ZS16_sysvq0asl;
typedef struct X60Qt_0_IAarrayAcS8ZS65_sysvq0asl{
  NC8 a[IL64(65)];}
X60Qt_0_IAarrayAcS8ZS65_sysvq0asl;
typedef N_NIMCALL_PTR(Continuation_0_sysvq0asl,  X60Qt_0_ISX43ontinuationX2e0X2esysvq0aslSR0AnimcallZAfalseZAR43_sysvq0asl)(Continuation_0_sysvq0asl);
typedef N_NIMCALL_PTR(void,  X60Qt_0_IAptrSX43oroutineX42aseX2e0X2esysvq0aslZSEAnimcallZAfalseZAR50_sysvq0asl)(CoroutineBase_0_sysvq0asl*);
typedef N_NIMCALL_PTR(void,  X60Qt_0_ISX43oroutineX42aseX2e0X2esysvq0aslSEAnimcallZAfalseZAR45_sysvq0asl)(CoroutineBase_0_sysvq0asl*);
typedef struct X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm{
  NI r_00;
  Exception_0_sysvq0asl d_00;}
X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm;
typedef N_NIMCALL_PTR(void,  X60Qt_0_ISX52ootX4fbjX2e0X2esysvq0aslSEAnimcallZAfalseZAR39_elef3abwb1)(RootObj_0_sysvq0asl*);
typedef N_NIMCALL_PTR(void,  X60Qt_0_ISX45xceptionX2e0X2esysvq0aslSEAnimcallZAfalseZAR39_ask8eew22)(Exception_0_sysvq0asl*);
int cKill_0_sysvq0asl(int pid_0, int sig_0) __asm__(NIM_ASM_PREFIX "kill");
int cGetpid_0_sysvq0asl(void) __asm__(NIM_ASM_PREFIX "getpid");
void __attribute__((noreturn)) cExitSys_0_sysvq0asl(int code_0) __asm__(NIM_ASM_PREFIX "_exit");
void* mmap_0_sysvq0asl(void* adr_0, size_t len_2, int prot_0, int flags_0, int fildes_0, NI64 off_0) __asm__(NIM_ASM_PREFIX "mmap");
N_NOINLINE NC8* beginStoreLong_0_sysvq0asl(string_0_sysvq0asl* s_57, NI64 sl_6, NI64 newLen_9, NI64 start_3);
static inline void arcInc_0_sysvq0asl(NI64* memLoc_0);
static inline NB8 arcDec_0_sysvq0asl(NI64* memLoc_1);
NI64 cWriteErr_0_sysvq0asl(int fd_0, void* buf_3, NU64 n_8) __asm__(NIM_ASM_PREFIX "write");
void writeErr_0_sysvq0asl(string_0_sysvq0asl s_79);
N_NOINLINE void __attribute__((noreturn)) panic_0_sysvq0asl(string_0_sysvq0asl s_81);
void* dlopen_0_sysvq0asl(NC8* path_1, int mode_0) __asm__(NIM_ASM_PREFIX "dlopen");
void* dlsym_0_sysvq0asl(void* lib_1, NC8* name_3) __asm__(NIM_ASM_PREFIX "dlsym");
static inline void listAdd_0_Ik4wxhz_sysvq0asl(SmallChunk_0_sysvq0asl** head_5, SmallChunk_0_sysvq0asl* c_47);
static inline void listRemove_0_Ibzev091_sysvq0asl(SmallChunk_0_sysvq0asl** head_6, SmallChunk_0_sysvq0asl* c_48);
static inline NC8* getQ_11_I4d9let1X60Qbody_0_sysvq0asl(openArray_0_Ijk0jkw1_decf3yauh1 xX60Qb_440, NI64 idxX60Qb_67);
N_NOINLINE void raiseIndexError3_0_Ice8haj1_sysvq0asl(NI64 i_81, NI64 a_106, NI64 b_48);
N_NOINLINE void raiseIndexError3_0_Ils6gq61_sysvq0asl(NU64 i_82, NU64 a_107, NU64 b_49);
static inline void putQ_11_Ixe7539X60Qbody_0_sysvq0asl(openArray_0_Ijk0jkw1_decf3yauh1 xX60Qb_441, NI64 iX60Qb_83, NC8 elemX60Qb_14);
static inline X60Qt_0_IAarrayAcS8ZS16_sysvq0asl default_25_In9kkhs1_sysvq0asl(void);
extern openArray_0_Ijk0jkw1_decf3yauh1 toOpenArray_4_Ijjbanx1_party5a2l1(openArray_0_Ijk0jkw1_decf3yauh1 x_6, NI64 first_5, NI64 last_7);
LongString_0_sysvq0asl const strlit_0_I8405032652499924075_sysvq0asl = {
  .fullLen_0 = IL64(14), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "out of memory\012"}
;
LongString_0_sysvq0asl const strlit_0_I4346519640868640411_sysvq0asl = {
  .fullLen_0 = IL64(89), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "/root/.local/nimony/lib/std/system/stringimpl.nim(688, 37): i < len(s) [AssertionDefect]\012"}
;
LongString_0_sysvq0asl const strlit_0_I17340047017078188367_sysvq0asl = {
  .fullLen_0 = IL64(85), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "/root/.local/nimony/lib/std/system/stringimpl.nim(688, 37): 0 <= i [AssertionDefect]\012"}
;
LongString_0_sysvq0asl const strlit_0_I13065830079028605637_sysvq0asl = {
  .fullLen_0 = IL64(89), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "/root/.local/nimony/lib/std/system/stringimpl.nim(692, 45): i < len(s) [AssertionDefect]\012"}
;
LongString_0_sysvq0asl const strlit_0_I17755105070667686937_sysvq0asl = {
  .fullLen_0 = IL64(85), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "/root/.local/nimony/lib/std/system/stringimpl.nim(692, 45): 0 <= i [AssertionDefect]\012"}
;
LongString_0_sysvq0asl const strlit_0_I7354798776596304623_sysvq0asl = {
  .fullLen_0 = IL64(21), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "index out of bounds: "}
;
LongString_0_sysvq0asl const strlit_0_I13142699008231087055_sysvq0asl = {
  .fullLen_0 = IL64(10), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " notin 0.."}
;
LongString_0_sysvq0asl const strlit_0_I6183454302388661071_sysvq0asl = {
  .fullLen_0 = IL64(17), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "division by zero\012"}
;
LongString_0_sysvq0asl const strlit_0_I9024032308402855447_sysvq0asl = {
  .fullLen_0 = IL64(27), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "invalid object conversion: "}
;
LongString_0_sysvq0asl const strlit_0_I9539980964424671541_sysvq0asl = {
  .fullLen_0 = IL64(35), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "cannot dispatch; dispatcher is nil\012"}
;
LongString_0_sysvq0asl const strlit_0_I2663137925592283371_sysvq0asl = {
  .fullLen_0 = IL64(16), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "could not load: "}
;
LongString_0_sysvq0asl const strlit_0_I6398979095736880414_sysvq0asl = {
  .fullLen_0 = IL64(18), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "could not import: "}
;
X60Qt_0_IAarrayAcS8ZS200_sysvq0asl const DecimalPairs_0_sysvq0asl = {
  .a = {
    (NC8)'0', (NC8)'0', (NC8)'0', (NC8)'1', (NC8)'0', (NC8)'2', (NC8)'0', (NC8)'3', (NC8)'0', (NC8)'4', (NC8)'0', (NC8)'5', (NC8)'0', (NC8)'6', (NC8)'0', (NC8)'7', (NC8)'0', (NC8)'8', (NC8)'0', (NC8)'9', (NC8)'1', (NC8)'0', (NC8)'1', (NC8)'1', (NC8)'1', (NC8)'2', (NC8)'1', (NC8)'3', (NC8)'1', (NC8)'4', (NC8)'1', (NC8)'5', (NC8)'1', (NC8)'6', (NC8)'1', (NC8)'7', (NC8)'1', (NC8)'8', (NC8)'1', (NC8)'9', (NC8)'2', (NC8)'0', (NC8)'2', (NC8)'1', (NC8)'2', (NC8)'2', (NC8)'2', (NC8)'3', (NC8)'2', (NC8)'4', (NC8)'2', (NC8)'5', (NC8)'2', (NC8)'6', (NC8)'2', (NC8)'7', (NC8)'2', (NC8)'8', (NC8)'2', (NC8)'9', (NC8)'3', (NC8)'0', (NC8)'3', (NC8)'1', (NC8)'3', (NC8)'2', (NC8)'3', (NC8)'3', (NC8)'3', (NC8)'4', (NC8)'3', (NC8)'5', (NC8)'3', (NC8)'6', (NC8)'3', (NC8)'7', (NC8)'3', (NC8)'8', (NC8)'3', (NC8)'9', (NC8)'4', (NC8)'0', (NC8)'4', (NC8)'1', (NC8)'4', (NC8)'2', (NC8)'4', (NC8)'3', (NC8)'4', (NC8)'4', (NC8)'4', (NC8)'5', (NC8)'4', (NC8)'6', (NC8)'4', (NC8)'7', (NC8)'4', (NC8)'8', (NC8)'4', (NC8)'9', (NC8)'5', (NC8)'0', (NC8)'5', (NC8)'1', (NC8)'5', (NC8)'2', (NC8)'5', (NC8)'3', (NC8)'5', (NC8)'4', (NC8)'5', (NC8)'5', (NC8)'5', (NC8)'6', (NC8)'5', (NC8)'7', (NC8)'5', (NC8)'8', (NC8)'5', (NC8)'9', (NC8)'6', (NC8)'0', (NC8)'6', (NC8)'1', (NC8)'6', (NC8)'2', (NC8)'6', (NC8)'3', (NC8)'6', (NC8)'4', (NC8)'6', (NC8)'5', (NC8)'6', (NC8)'6', (NC8)'6', (NC8)'7', (NC8)'6', (NC8)'8', (NC8)'6', (NC8)'9', (NC8)'7', (NC8)'0', (NC8)'7', (NC8)'1', (NC8)'7', (NC8)'2', (NC8)'7', (NC8)'3', (NC8)'7', (NC8)'4', (NC8)'7', (NC8)'5', (NC8)'7', (NC8)'6', (NC8)'7', (NC8)'7', (NC8)'7', (NC8)'8', (NC8)'7', (NC8)'9', (NC8)'8', (NC8)'0', (NC8)'8', (NC8)'1', (NC8)'8', (NC8)'2', (NC8)'8', (NC8)'3', (NC8)'8', (NC8)'4', (NC8)'8', (NC8)'5', (NC8)'8', (NC8)'6', (NC8)'8', (NC8)'7', (NC8)'8', (NC8)'8', (NC8)'8', (NC8)'9', (NC8)'9', (NC8)'0', (NC8)'9', (NC8)'1', (NC8)'9', (NC8)'2', (NC8)'9', (NC8)'3', (NC8)'9', (NC8)'4', (NC8)'9', (NC8)'5', (NC8)'9', (NC8)'6', (NC8)'9', (NC8)'7', (NC8)'9', (NC8)'8', (NC8)'9', (NC8)'9'}}
;
X60Qt_0_ISEAnimcallZAfalseZAR11_sysvq0asl gExitFlush_0_sysvq0asl;
X60Qt_0_ISEAnimcallZAfalseZAR11_sysvq0asl gExitProc_0_sysvq0asl = NIM_NIL;
NI64 programResult_0_sysvq0asl;
X60Qt_0_IAarrayAiS8ZS256_sysvq0asl const fsLookupTable_0_sysvq0asl = {
  .a = {
    ((NI8)IL64(-1)), ((NI8)IL64(0)), ((NI8)IL64(1)), ((NI8)IL64(1)), ((NI8)IL64(2)), ((NI8)IL64(2)), ((NI8)IL64(2)), ((NI8)IL64(2)), ((NI8)IL64(3)), ((NI8)IL64(3)), ((NI8)IL64(3)), ((NI8)IL64(3)), ((NI8)IL64(3)), ((NI8)IL64(3)), ((NI8)IL64(3)), ((NI8)IL64(3)), ((NI8)IL64(4)), ((NI8)IL64(4)), ((NI8)IL64(4)), ((NI8)IL64(4)), ((NI8)IL64(4)), ((NI8)IL64(4)), ((NI8)IL64(4)), ((NI8)IL64(4)), ((NI8)IL64(4)), ((NI8)IL64(4)), ((NI8)IL64(4)), ((NI8)IL64(4)), ((NI8)IL64(4)), ((NI8)IL64(4)), ((NI8)IL64(4)), ((NI8)IL64(4)), ((NI8)IL64(5)), ((NI8)IL64(5)), ((NI8)IL64(5)), ((NI8)IL64(5)), ((NI8)IL64(5)), ((NI8)IL64(5)), ((NI8)IL64(5)), ((NI8)IL64(5)), ((NI8)IL64(5)), ((NI8)IL64(5)), ((NI8)IL64(5)), ((NI8)IL64(5)), ((NI8)IL64(5)), ((NI8)IL64(5)), ((NI8)IL64(5)), ((NI8)IL64(5)), ((NI8)IL64(5)), ((NI8)IL64(5)), ((NI8)IL64(5)), ((NI8)IL64(5)), ((NI8)IL64(5)), ((NI8)IL64(5)), ((NI8)IL64(5)), ((NI8)IL64(5)), ((NI8)IL64(5)), ((NI8)IL64(5)), ((NI8)IL64(5)), ((NI8)IL64(5)), ((NI8)IL64(5)), ((NI8)IL64(5)), ((NI8)IL64(5)), ((NI8)IL64(5)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(6)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7)), ((NI8)IL64(7))}}
;
RegionHandle_0_sysvq0asl* regionPool_0_sysvq0asl;
NI64 regionPoolLock_0_sysvq0asl;
NI64 gCollectEpoch_0_sysvq0asl;
NI64 gReleaseEpoch_0_sysvq0asl;
RegionHandle_0_sysvq0asl* allRegions_0_sysvq0asl;
__thread MemRegion_0_sysvq0asl allocator_0_sysvq0asl;
__thread NI64 missingBytes_0_sysvq0asl;
X60Qt_0_IAiS64ZSEAnimcallZAfalseZAR17_sysvq0asl oomHandler_0_sysvq0asl;
X60Qt_0_IAarrayAiS8ZS100_sysvq0asl const trailingZeros100_0_sysvq0asl = {
  .a = {
    ((NI8)IL64(2)), ((NI8)IL64(0)), ((NI8)IL64(0)), ((NI8)IL64(0)), ((NI8)IL64(0)), ((NI8)IL64(0)), ((NI8)IL64(0)), ((NI8)IL64(0)), ((NI8)IL64(0)), ((NI8)IL64(0)), ((NI8)IL64(1)), ((NI8)IL64(0)), ((NI8)IL64(0)), ((NI8)IL64(0)), ((NI8)IL64(0)), ((NI8)IL64(0)), ((NI8)IL64(0)), ((NI8)IL64(0)), ((NI8)IL64(0)), ((NI8)IL64(0)), ((NI8)IL64(1)), ((NI8)IL64(0)), ((NI8)IL64(0)), ((NI8)IL64(0)), ((NI8)IL64(0)), ((NI8)IL64(0)), ((NI8)IL64(0)), ((NI8)IL64(0)), ((NI8)IL64(0)), ((NI8)IL64(0)), ((NI8)IL64(1)), ((NI8)IL64(0)), ((NI8)IL64(0)), ((NI8)IL64(0)), ((NI8)IL64(0)), ((NI8)IL64(0)), ((NI8)IL64(0)), ((NI8)IL64(0)), ((NI8)IL64(0)), ((NI8)IL64(0)), ((NI8)IL64(1)), ((NI8)IL64(0)), ((NI8)IL64(0)), ((NI8)IL64(0)), ((NI8)IL64(0)), ((NI8)IL64(0)), ((NI8)IL64(0)), ((NI8)IL64(0)), ((NI8)IL64(0)), ((NI8)IL64(0)), ((NI8)IL64(1)), ((NI8)IL64(0)), ((NI8)IL64(0)), ((NI8)IL64(0)), ((NI8)IL64(0)), ((NI8)IL64(0)), ((NI8)IL64(0)), ((NI8)IL64(0)), ((NI8)IL64(0)), ((NI8)IL64(0)), ((NI8)IL64(1)), ((NI8)IL64(0)), ((NI8)IL64(0)), ((NI8)IL64(0)), ((NI8)IL64(0)), ((NI8)IL64(0)), ((NI8)IL64(0)), ((NI8)IL64(0)), ((NI8)IL64(0)), ((NI8)IL64(0)), ((NI8)IL64(1)), ((NI8)IL64(0)), ((NI8)IL64(0)), ((NI8)IL64(0)), ((NI8)IL64(0)), ((NI8)IL64(0)), ((NI8)IL64(0)), ((NI8)IL64(0)), ((NI8)IL64(0)), ((NI8)IL64(0)), ((NI8)IL64(1)), ((NI8)IL64(0)), ((NI8)IL64(0)), ((NI8)IL64(0)), ((NI8)IL64(0)), ((NI8)IL64(0)), ((NI8)IL64(0)), ((NI8)IL64(0)), ((NI8)IL64(0)), ((NI8)IL64(0)), ((NI8)IL64(1)), ((NI8)IL64(0)), ((NI8)IL64(0)), ((NI8)IL64(0)), ((NI8)IL64(0)), ((NI8)IL64(0)), ((NI8)IL64(0)), ((NI8)IL64(0)), ((NI8)IL64(0)), ((NI8)IL64(0))}}
;
X60Qt_0_IAarrayAcS8ZS200_sysvq0asl const digits100_0_sysvq0asl = {
  .a = {
    (NC8)'0', (NC8)'0', (NC8)'0', (NC8)'1', (NC8)'0', (NC8)'2', (NC8)'0', (NC8)'3', (NC8)'0', (NC8)'4', (NC8)'0', (NC8)'5', (NC8)'0', (NC8)'6', (NC8)'0', (NC8)'7', (NC8)'0', (NC8)'8', (NC8)'0', (NC8)'9', (NC8)'1', (NC8)'0', (NC8)'1', (NC8)'1', (NC8)'1', (NC8)'2', (NC8)'1', (NC8)'3', (NC8)'1', (NC8)'4', (NC8)'1', (NC8)'5', (NC8)'1', (NC8)'6', (NC8)'1', (NC8)'7', (NC8)'1', (NC8)'8', (NC8)'1', (NC8)'9', (NC8)'2', (NC8)'0', (NC8)'2', (NC8)'1', (NC8)'2', (NC8)'2', (NC8)'2', (NC8)'3', (NC8)'2', (NC8)'4', (NC8)'2', (NC8)'5', (NC8)'2', (NC8)'6', (NC8)'2', (NC8)'7', (NC8)'2', (NC8)'8', (NC8)'2', (NC8)'9', (NC8)'3', (NC8)'0', (NC8)'3', (NC8)'1', (NC8)'3', (NC8)'2', (NC8)'3', (NC8)'3', (NC8)'3', (NC8)'4', (NC8)'3', (NC8)'5', (NC8)'3', (NC8)'6', (NC8)'3', (NC8)'7', (NC8)'3', (NC8)'8', (NC8)'3', (NC8)'9', (NC8)'4', (NC8)'0', (NC8)'4', (NC8)'1', (NC8)'4', (NC8)'2', (NC8)'4', (NC8)'3', (NC8)'4', (NC8)'4', (NC8)'4', (NC8)'5', (NC8)'4', (NC8)'6', (NC8)'4', (NC8)'7', (NC8)'4', (NC8)'8', (NC8)'4', (NC8)'9', (NC8)'5', (NC8)'0', (NC8)'5', (NC8)'1', (NC8)'5', (NC8)'2', (NC8)'5', (NC8)'3', (NC8)'5', (NC8)'4', (NC8)'5', (NC8)'5', (NC8)'5', (NC8)'6', (NC8)'5', (NC8)'7', (NC8)'5', (NC8)'8', (NC8)'5', (NC8)'9', (NC8)'6', (NC8)'0', (NC8)'6', (NC8)'1', (NC8)'6', (NC8)'2', (NC8)'6', (NC8)'3', (NC8)'6', (NC8)'4', (NC8)'6', (NC8)'5', (NC8)'6', (NC8)'6', (NC8)'6', (NC8)'7', (NC8)'6', (NC8)'8', (NC8)'6', (NC8)'9', (NC8)'7', (NC8)'0', (NC8)'7', (NC8)'1', (NC8)'7', (NC8)'2', (NC8)'7', (NC8)'3', (NC8)'7', (NC8)'4', (NC8)'7', (NC8)'5', (NC8)'7', (NC8)'6', (NC8)'7', (NC8)'7', (NC8)'7', (NC8)'8', (NC8)'7', (NC8)'9', (NC8)'8', (NC8)'0', (NC8)'8', (NC8)'1', (NC8)'8', (NC8)'2', (NC8)'8', (NC8)'3', (NC8)'8', (NC8)'4', (NC8)'8', (NC8)'5', (NC8)'8', (NC8)'6', (NC8)'8', (NC8)'7', (NC8)'8', (NC8)'8', (NC8)'8', (NC8)'9', (NC8)'9', (NC8)'0', (NC8)'9', (NC8)'1', (NC8)'9', (NC8)'2', (NC8)'9', (NC8)'3', (NC8)'9', (NC8)'4', (NC8)'9', (NC8)'5', (NC8)'9', (NC8)'6', (NC8)'9', (NC8)'7', (NC8)'9', (NC8)'8', (NC8)'9', (NC8)'9'}}
;
X60Qt_0_IAarraySuint64x2X2e0X2esysvq0aslS619_sysvq0asl const pow10_0_sysvq0asl = {
  .a = {
    {
      .hi_0 = ((NU64)18408377700990114895ull), .lo_0 = ((NU64)2731688931043774331ull)}
    , {
      .hi_0 = ((NU64)11505236063118821809ull), .lo_0 = ((NU64)8624834609543440813ull)}
    , {
      .hi_0 = ((NU64)14381545078898527261ull), .lo_0 = ((NU64)15392729280356688920ull)}
    , {
      .hi_0 = ((NU64)17976931348623159077ull), .lo_0 = ((NU64)5405853545163697438ull)}
    , {
      .hi_0 = ((NU64)11235582092889474423ull), .lo_0 = ((NU64)5684501474941004851ull)}
    , {
      .hi_0 = ((NU64)14044477616111843029ull), .lo_0 = ((NU64)2493940825248868160ull)}
    , {
      .hi_0 = ((NU64)17555597020139803786ull), .lo_0 = ((NU64)7729112049988473104ull)}
    , {
      .hi_0 = ((NU64)10972248137587377366ull), .lo_0 = ((NU64)9442381049670183594ull)}
    , {
      .hi_0 = ((NU64)13715310171984221708ull), .lo_0 = ((NU64)2579604275232953684ull)}
    , {
      .hi_0 = ((NU64)17144137714980277135ull), .lo_0 = ((NU64)3224505344041192105ull)}
    , {
      .hi_0 = ((NU64)10715086071862673209ull), .lo_0 = ((NU64)8932844867666826922ull)}
    , {
      .hi_0 = ((NU64)13393857589828341511ull), .lo_0 = ((NU64)15777742103010921556ull)}
    , {
      .hi_0 = ((NU64)16742321987285426889ull), .lo_0 = ((NU64)15110491610336264041ull)}
    , {
      .hi_0 = ((NU64)10463951242053391806ull), .lo_0 = ((NU64)2526528228819083170ull)}
    , {
      .hi_0 = ((NU64)13079939052566739757ull), .lo_0 = ((NU64)12381532322878629771ull)}
    , {
      .hi_0 = ((NU64)16349923815708424697ull), .lo_0 = ((NU64)1641857348316123501ull)}
    , {
      .hi_0 = ((NU64)10218702384817765435ull), .lo_0 = ((NU64)12555375888766046948ull)}
    , {
      .hi_0 = ((NU64)12773377981022206794ull), .lo_0 = ((NU64)11082533842530170781ull)}
    , {
      .hi_0 = ((NU64)15966722476277758493ull), .lo_0 = ((NU64)4629795266307937668ull)}
    , {
      .hi_0 = ((NU64)9979201547673599058ull), .lo_0 = ((NU64)5199465050656154995ull)}
    , {
      .hi_0 = ((NU64)12474001934591998822ull), .lo_0 = ((NU64)15722703350174969552ull)}
    , {
      .hi_0 = ((NU64)15592502418239998528ull), .lo_0 = ((NU64)10430007150863936131ull)}
    , {
      .hi_0 = ((NU64)9745314011399999080ull), .lo_0 = ((NU64)6518754469289960082ull)}
    , {
      .hi_0 = ((NU64)12181642514249998850ull), .lo_0 = ((NU64)8148443086612450103ull)}
    , {
      .hi_0 = ((NU64)15227053142812498563ull), .lo_0 = ((NU64)962181821410786820ull)}
    , {
      .hi_0 = ((NU64)9516908214257811601ull), .lo_0 = ((NU64)16742264702877599427ull)}
    , {
      .hi_0 = ((NU64)11896135267822264502ull), .lo_0 = ((NU64)7092772823314835571ull)}
    , {
      .hi_0 = ((NU64)14870169084777830627ull), .lo_0 = ((NU64)18089338065998320272ull)}
    , {
      .hi_0 = ((NU64)9293855677986144142ull), .lo_0 = ((NU64)8999993282035256218ull)}
    , {
      .hi_0 = ((NU64)11617319597482680178ull), .lo_0 = ((NU64)2026619565689294465ull)}
    , {
      .hi_0 = ((NU64)14521649496853350222ull), .lo_0 = ((NU64)11756646493966393889ull)}
    , {
      .hi_0 = ((NU64)18152061871066687778ull), .lo_0 = ((NU64)5472436080603216553ull)}
    , {
      .hi_0 = ((NU64)11345038669416679861ull), .lo_0 = ((NU64)8031958568804398250ull)}
    , {
      .hi_0 = ((NU64)14181298336770849826ull), .lo_0 = ((NU64)14651634229432885716ull)}
    , {
      .hi_0 = ((NU64)17726622920963562283ull), .lo_0 = ((NU64)9091170749936331337ull)}
    , {
      .hi_0 = ((NU64)11079139325602226427ull), .lo_0 = ((NU64)3376138709496513134ull)}
    , {
      .hi_0 = ((NU64)13848924157002783033ull), .lo_0 = ((NU64)18055231442152805129ull)}
    , {
      .hi_0 = ((NU64)17311155196253478792ull), .lo_0 = ((NU64)8733981247408842699ull)}
    , {
      .hi_0 = ((NU64)10819471997658424245ull), .lo_0 = ((NU64)5458738279630526687ull)}
    , {
      .hi_0 = ((NU64)13524339997073030306ull), .lo_0 = ((NU64)11435108867965546263ull)}
    , {
      .hi_0 = ((NU64)16905424996341287883ull), .lo_0 = ((NU64)5070514048102157021ull)}
    , {
      .hi_0 = ((NU64)10565890622713304927ull), .lo_0 = ((NU64)863228270850154186ull)}
    , {
      .hi_0 = ((NU64)13207363278391631158ull), .lo_0 = ((NU64)14914093393844856444ull)}
    , {
      .hi_0 = ((NU64)16509204097989538948ull), .lo_0 = ((NU64)9419244705451294747ull)}
    , {
      .hi_0 = ((NU64)10318252561243461842ull), .lo_0 = ((NU64)15110399977761835025ull)}
    , {
      .hi_0 = ((NU64)12897815701554327303ull), .lo_0 = ((NU64)9664627935347517974ull)}
    , {
      .hi_0 = ((NU64)16122269626942909129ull), .lo_0 = ((NU64)7469098900757009563ull)}
    , {
      .hi_0 = ((NU64)10076418516839318205ull), .lo_0 = ((NU64)16197401859041600737ull)}
    , {
      .hi_0 = ((NU64)12595523146049147757ull), .lo_0 = ((NU64)6411694268519837209ull)}
    , {
      .hi_0 = ((NU64)15744403932561434696ull), .lo_0 = ((NU64)12626303854077184415ull)}
    , {
      .hi_0 = ((NU64)9840252457850896685ull), .lo_0 = ((NU64)7891439908798240260ull)}
    , {
      .hi_0 = ((NU64)12300315572313620856ull), .lo_0 = ((NU64)14475985904425188228ull)}
    , {
      .hi_0 = ((NU64)15375394465392026070ull), .lo_0 = ((NU64)18094982380531485285ull)}
    , {
      .hi_0 = ((NU64)9609621540870016294ull), .lo_0 = ((NU64)6697677969404790400ull)}
    , {
      .hi_0 = ((NU64)12012026926087520367ull), .lo_0 = ((NU64)17595469498610763807ull)}
    , {
      .hi_0 = ((NU64)15015033657609400459ull), .lo_0 = ((NU64)17382650854836066855ull)}
    , {
      .hi_0 = ((NU64)9384396036005875287ull), .lo_0 = ((NU64)8558313775058847833ull)}
    , {
      .hi_0 = ((NU64)11730495045007344109ull), .lo_0 = ((NU64)6086206200396171887ull)}
    , {
      .hi_0 = ((NU64)14663118806259180136ull), .lo_0 = ((NU64)12219443768922602762ull)}
    , {
      .hi_0 = ((NU64)18328898507823975170ull), .lo_0 = ((NU64)15274304711153253453ull)}
    , {
      .hi_0 = ((NU64)11455561567389984481ull), .lo_0 = ((NU64)14158126462898171312ull)}
    , {
      .hi_0 = ((NU64)14319451959237480602ull), .lo_0 = ((NU64)3862600023340550428ull)}
    , {
      .hi_0 = ((NU64)17899314949046850752ull), .lo_0 = ((NU64)14051622066030463843ull)}
    , {
      .hi_0 = ((NU64)11187071843154281720ull), .lo_0 = ((NU64)8782263791269039902ull)}
    , {
      .hi_0 = ((NU64)13983839803942852150ull), .lo_0 = ((NU64)10977829739086299877ull)}
    , {
      .hi_0 = ((NU64)17479799754928565188ull), .lo_0 = ((NU64)4498915137003099038ull)}
    , {
      .hi_0 = ((NU64)10924874846830353242ull), .lo_0 = ((NU64)12035193997481712707ull)}
    , {
      .hi_0 = ((NU64)13656093558537941553ull), .lo_0 = ((NU64)5820620459997365076ull)}
    , {
      .hi_0 = ((NU64)17070116948172426941ull), .lo_0 = ((NU64)11887461593424094249ull)}
    , {
      .hi_0 = ((NU64)10668823092607766838ull), .lo_0 = ((NU64)9735506505103752858ull)}
    , {
      .hi_0 = ((NU64)13336028865759708548ull), .lo_0 = ((NU64)2946011094524915264ull)}
    , {
      .hi_0 = ((NU64)16670036082199635685ull), .lo_0 = ((NU64)3682513868156144080ull)}
    , {
      .hi_0 = ((NU64)10418772551374772303ull), .lo_0 = ((NU64)4607414176811284002ull)}
    , {
      .hi_0 = ((NU64)13023465689218465379ull), .lo_0 = ((NU64)1147581702586717098ull)}
    , {
      .hi_0 = ((NU64)16279332111523081723ull), .lo_0 = ((NU64)15269535183515560085ull)}
    , {
      .hi_0 = ((NU64)10174582569701926077ull), .lo_0 = ((NU64)7237616480483531101ull)}
    , {
      .hi_0 = ((NU64)12718228212127407596ull), .lo_0 = ((NU64)13658706619031801780ull)}
    , {
      .hi_0 = ((NU64)15897785265159259495ull), .lo_0 = ((NU64)17073383273789752225ull)}
    , {
      .hi_0 = ((NU64)9936115790724537184ull), .lo_0 = ((NU64)17588393573759676997ull)}
    , {
      .hi_0 = ((NU64)12420144738405671481ull), .lo_0 = ((NU64)3538747893490044630ull)}
    , {
      .hi_0 = ((NU64)15525180923007089351ull), .lo_0 = ((NU64)9035120885289943692ull)}
    , {
      .hi_0 = ((NU64)9703238076879430844ull), .lo_0 = ((NU64)12564479580947296664ull)}
    , {
      .hi_0 = ((NU64)12129047596099288555ull), .lo_0 = ((NU64)15705599476184120829ull)}
    , {
      .hi_0 = ((NU64)15161309495124110694ull), .lo_0 = ((NU64)15020313326802763132ull)}
    , {
      .hi_0 = ((NU64)9475818434452569184ull), .lo_0 = ((NU64)4776009810824339054ull)}
    , {
      .hi_0 = ((NU64)11844773043065711480ull), .lo_0 = ((NU64)5970012263530423817ull)}
    , {
      .hi_0 = ((NU64)14805966303832139350ull), .lo_0 = ((NU64)7462515329413029772ull)}
    , {
      .hi_0 = ((NU64)9253728939895087094ull), .lo_0 = ((NU64)52386062455755703ull)}
    , {
      .hi_0 = ((NU64)11567161174868858867ull), .lo_0 = ((NU64)9288854614924470437ull)}
    , {
      .hi_0 = ((NU64)14458951468586073584ull), .lo_0 = ((NU64)6999382250228200142ull)}
    , {
      .hi_0 = ((NU64)18073689335732591980ull), .lo_0 = ((NU64)8749227812785250178ull)}
    , {
      .hi_0 = ((NU64)11296055834832869987ull), .lo_0 = ((NU64)14691639419845557169ull)}
    , {
      .hi_0 = ((NU64)14120069793541087484ull), .lo_0 = ((NU64)13752863256379558557ull)}
    , {
      .hi_0 = ((NU64)17650087241926359355ull), .lo_0 = ((NU64)17191079070474448197ull)}
    , {
      .hi_0 = ((NU64)11031304526203974597ull), .lo_0 = ((NU64)8438581409832836171ull)}
    , {
      .hi_0 = ((NU64)13789130657754968246ull), .lo_0 = ((NU64)15159912780718433118ull)}
    , {
      .hi_0 = ((NU64)17236413322193710308ull), .lo_0 = ((NU64)9726518939043265589ull)}
    , {
      .hi_0 = ((NU64)10772758326371068942ull), .lo_0 = ((NU64)15302446373756816801ull)}
    , {
      .hi_0 = ((NU64)13465947907963836178ull), .lo_0 = ((NU64)9904685930341245194ull)}
    , {
      .hi_0 = ((NU64)16832434884954795223ull), .lo_0 = ((NU64)3157485376071780684ull)}
    , {
      .hi_0 = ((NU64)10520271803096747014ull), .lo_0 = ((NU64)8890957387685944784ull)}
    , {
      .hi_0 = ((NU64)13150339753870933768ull), .lo_0 = ((NU64)1890324697752655171ull)}
    , {
      .hi_0 = ((NU64)16437924692338667210ull), .lo_0 = ((NU64)2362905872190818964ull)}
    , {
      .hi_0 = ((NU64)10273702932711667006ull), .lo_0 = ((NU64)6088502188546649757ull)}
    , {
      .hi_0 = ((NU64)12842128665889583757ull), .lo_0 = ((NU64)16833999772538088004ull)}
    , {
      .hi_0 = ((NU64)16052660832361979697ull), .lo_0 = ((NU64)7207441660390446293ull)}
    , {
      .hi_0 = ((NU64)10032913020226237310ull), .lo_0 = ((NU64)16033866083812498693ull)}
    , {
      .hi_0 = ((NU64)12541141275282796638ull), .lo_0 = ((NU64)10818960567910847558ull)}
    , {
      .hi_0 = ((NU64)15676426594103495798ull), .lo_0 = ((NU64)4300328673033783640ull)}
    , {
      .hi_0 = ((NU64)9797766621314684873ull), .lo_0 = ((NU64)16522763475928278487ull)}
    , {
      .hi_0 = ((NU64)12247208276643356092ull), .lo_0 = ((NU64)6818396289628184397ull)}
    , {
      .hi_0 = ((NU64)15309010345804195115ull), .lo_0 = ((NU64)8522995362035230496ull)}
    , {
      .hi_0 = ((NU64)9568131466127621947ull), .lo_0 = ((NU64)3021029092058325108ull)}
    , {
      .hi_0 = ((NU64)11960164332659527433ull), .lo_0 = ((NU64)17611344420355070097ull)}
    , {
      .hi_0 = ((NU64)14950205415824409292ull), .lo_0 = ((NU64)8179122470161673909ull)}
    , {
      .hi_0 = ((NU64)9343878384890255807ull), .lo_0 = ((NU64)14335323580705822001ull)}
    , {
      .hi_0 = ((NU64)11679847981112819759ull), .lo_0 = ((NU64)13307468457454889597ull)}
    , {
      .hi_0 = ((NU64)14599809976391024699ull), .lo_0 = ((NU64)12022649553391224093ull)}
    , {
      .hi_0 = ((NU64)18249762470488780874ull), .lo_0 = ((NU64)10416625923311642212ull)}
    , {
      .hi_0 = ((NU64)11406101544055488046ull), .lo_0 = ((NU64)11122077220497164287ull)}
    , {
      .hi_0 = ((NU64)14257626930069360058ull), .lo_0 = ((NU64)4679224488766679550ull)}
    , {
      .hi_0 = ((NU64)17822033662586700072ull), .lo_0 = ((NU64)15072402647813125245ull)}
    , {
      .hi_0 = ((NU64)11138771039116687545ull), .lo_0 = ((NU64)9420251654883203279ull)}
    , {
      .hi_0 = ((NU64)13923463798895859431ull), .lo_0 = ((NU64)16387000587031392002ull)}
    , {
      .hi_0 = ((NU64)17404329748619824289ull), .lo_0 = ((NU64)15872064715361852098ull)}
    , {
      .hi_0 = ((NU64)10877706092887390181ull), .lo_0 = ((NU64)3002511419460075706ull)}
    , {
      .hi_0 = ((NU64)13597132616109237726ull), .lo_0 = ((NU64)8364825292752482536ull)}
    , {
      .hi_0 = ((NU64)16996415770136547158ull), .lo_0 = ((NU64)1232659579085827362ull)}
    , {
      .hi_0 = ((NU64)10622759856335341973ull), .lo_0 = ((NU64)14605470292210805813ull)}
    , {
      .hi_0 = ((NU64)13278449820419177467ull), .lo_0 = ((NU64)4421779809981343555ull)}
    , {
      .hi_0 = ((NU64)16598062275523971834ull), .lo_0 = ((NU64)915538744049291539ull)}
    , {
      .hi_0 = ((NU64)10373788922202482396ull), .lo_0 = ((NU64)5183897733458195116ull)}
    , {
      .hi_0 = ((NU64)12967236152753102995ull), .lo_0 = ((NU64)6479872166822743895ull)}
    , {
      .hi_0 = ((NU64)16209045190941378744ull), .lo_0 = ((NU64)3488154190101041965ull)}
    , {
      .hi_0 = ((NU64)10130653244338361715ull), .lo_0 = ((NU64)2180096368813151228ull)}
    , {
      .hi_0 = ((NU64)12663316555422952143ull), .lo_0 = ((NU64)16560178516298602747ull)}
    , {
      .hi_0 = ((NU64)15829145694278690179ull), .lo_0 = ((NU64)16088537126945865530ull)}
    , {
      .hi_0 = ((NU64)9893216058924181362ull), .lo_0 = ((NU64)7749492695127472004ull)}
    , {
      .hi_0 = ((NU64)12366520073655226703ull), .lo_0 = ((NU64)463493832054564197ull)}
    , {
      .hi_0 = ((NU64)15458150092069033378ull), .lo_0 = ((NU64)14414425345350368958ull)}
    , {
      .hi_0 = ((NU64)9661343807543145861ull), .lo_0 = ((NU64)13620701859271368503ull)}
    , {
      .hi_0 = ((NU64)12076679759428932327ull), .lo_0 = ((NU64)3190819268807046917ull)}
    , {
      .hi_0 = ((NU64)15095849699286165408ull), .lo_0 = ((NU64)17823582141290972358ull)}
    , {
      .hi_0 = ((NU64)9434906062053853380ull), .lo_0 = ((NU64)11139738838306857724ull)}
    , {
      .hi_0 = ((NU64)11793632577567316725ull), .lo_0 = ((NU64)13924673547883572155ull)}
    , {
      .hi_0 = ((NU64)14742040721959145907ull), .lo_0 = ((NU64)3570783879572301481ull)}
    , {
      .hi_0 = ((NU64)18427550902448932383ull), .lo_0 = ((NU64)18298537904747540563ull)}
    , {
      .hi_0 = ((NU64)11517219314030582739ull), .lo_0 = ((NU64)18354115218108294708ull)}
    , {
      .hi_0 = ((NU64)14396524142538228424ull), .lo_0 = ((NU64)18330958004207980481ull)}
    , {
      .hi_0 = ((NU64)17995655178172785531ull), .lo_0 = ((NU64)4466953431550423985ull)}
    , {
      .hi_0 = ((NU64)11247284486357990957ull), .lo_0 = ((NU64)486002885505321039ull)}
    , {
      .hi_0 = ((NU64)14059105607947488696ull), .lo_0 = ((NU64)5219189625309039203ull)}
    , {
      .hi_0 = ((NU64)17573882009934360870ull), .lo_0 = ((NU64)6523987031636299003ull)}
    , {
      .hi_0 = ((NU64)10983676256208975543ull), .lo_0 = ((NU64)17912549950054850589ull)}
    , {
      .hi_0 = ((NU64)13729595320261219429ull), .lo_0 = ((NU64)17779001419141175332ull)}
    , {
      .hi_0 = ((NU64)17161994150326524287ull), .lo_0 = ((NU64)8388693718644305453ull)}
    , {
      .hi_0 = ((NU64)10726246343954077679ull), .lo_0 = ((NU64)12160462601793772765ull)}
    , {
      .hi_0 = ((NU64)13407807929942597099ull), .lo_0 = ((NU64)10588892233814828052ull)}
    , {
      .hi_0 = ((NU64)16759759912428246374ull), .lo_0 = ((NU64)8624429273841147160ull)}
    , {
      .hi_0 = ((NU64)10474849945267653984ull), .lo_0 = ((NU64)778582277723329071ull)}
    , {
      .hi_0 = ((NU64)13093562431584567480ull), .lo_0 = ((NU64)973227847154161339ull)}
    , {
      .hi_0 = ((NU64)16366953039480709350ull), .lo_0 = ((NU64)1216534808942701674ull)}
    , {
      .hi_0 = ((NU64)10229345649675443343ull), .lo_0 = ((NU64)14595392310871352258ull)}
    , {
      .hi_0 = ((NU64)12786682062094304179ull), .lo_0 = ((NU64)13632554370161802419ull)}
    , {
      .hi_0 = ((NU64)15983352577617880224ull), .lo_0 = ((NU64)12429006944274865119ull)}
    , {
      .hi_0 = ((NU64)9989595361011175140ull), .lo_0 = ((NU64)7768129340171790700ull)}
    , {
      .hi_0 = ((NU64)12486994201263968925ull), .lo_0 = ((NU64)9710161675214738375ull)}
    , {
      .hi_0 = ((NU64)15608742751579961156ull), .lo_0 = ((NU64)16749388112445810872ull)}
    , {
      .hi_0 = ((NU64)9755464219737475723ull), .lo_0 = ((NU64)1244995533423855987ull)}
    , {
      .hi_0 = ((NU64)12194330274671844653ull), .lo_0 = ((NU64)15391302472061983696ull)}
    , {
      .hi_0 = ((NU64)15242912843339805817ull), .lo_0 = ((NU64)5404070034795315908ull)}
    , {
      .hi_0 = ((NU64)9526820527087378635ull), .lo_0 = ((NU64)14906758817815542203ull)}
    , {
      .hi_0 = ((NU64)11908525658859223294ull), .lo_0 = ((NU64)14021762503842039849ull)}
    , {
      .hi_0 = ((NU64)14885657073574029118ull), .lo_0 = ((NU64)8303831092947774003ull)}
    , {
      .hi_0 = ((NU64)9303535670983768199ull), .lo_0 = ((NU64)578208414664970848ull)}
    , {
      .hi_0 = ((NU64)11629419588729710248ull), .lo_0 = ((NU64)14557818573613377272ull)}
    , {
      .hi_0 = ((NU64)14536774485912137810ull), .lo_0 = ((NU64)18197273217016721590ull)}
    , {
      .hi_0 = ((NU64)18170968107390172263ull), .lo_0 = ((NU64)13523219484416126179ull)}
    , {
      .hi_0 = ((NU64)11356855067118857664ull), .lo_0 = ((NU64)15369541205401160718ull)}
    , {
      .hi_0 = ((NU64)14196068833898572081ull), .lo_0 = ((NU64)765182433041899282ull)}
    , {
      .hi_0 = ((NU64)17745086042373215101ull), .lo_0 = ((NU64)5568164059729762006ull)}
    , {
      .hi_0 = ((NU64)11090678776483259438ull), .lo_0 = ((NU64)5785945546544795206ull)}
    , {
      .hi_0 = ((NU64)13863348470604074297ull), .lo_0 = ((NU64)16455803970035769815ull)}
    , {
      .hi_0 = ((NU64)17329185588255092872ull), .lo_0 = ((NU64)6734696907262548557ull)}
    , {
      .hi_0 = ((NU64)10830740992659433045ull), .lo_0 = ((NU64)4209185567039092848ull)}
    , {
      .hi_0 = ((NU64)13538426240824291306ull), .lo_0 = ((NU64)9873167977226253964ull)}
    , {
      .hi_0 = ((NU64)16923032801030364133ull), .lo_0 = ((NU64)3118087934678041647ull)}
    , {
      .hi_0 = ((NU64)10576895500643977583ull), .lo_0 = ((NU64)4254647968387469982ull)}
    , {
      .hi_0 = ((NU64)13221119375804971979ull), .lo_0 = ((NU64)706623942056949573ull)}
    , {
      .hi_0 = ((NU64)16526399219756214973ull), .lo_0 = ((NU64)14718337982853350678ull)}
    , {
      .hi_0 = ((NU64)10328999512347634358ull), .lo_0 = ((NU64)11504804248497038126ull)}
    , {
      .hi_0 = ((NU64)12911249390434542948ull), .lo_0 = ((NU64)5157633273766521850ull)}
    , {
      .hi_0 = ((NU64)16139061738043178685ull), .lo_0 = ((NU64)6447041592208152312ull)}
    , {
      .hi_0 = ((NU64)10086913586276986678ull), .lo_0 = ((NU64)6335244004343789147ull)}
    , {
      .hi_0 = ((NU64)12608641982846233347ull), .lo_0 = ((NU64)17142427042284512242ull)}
    , {
      .hi_0 = ((NU64)15760802478557791684ull), .lo_0 = ((NU64)16816347784428252398ull)}
    , {
      .hi_0 = ((NU64)9850501549098619803ull), .lo_0 = ((NU64)1286845328412881941ull)}
    , {
      .hi_0 = ((NU64)12313126936373274753ull), .lo_0 = ((NU64)15443614715798266138ull)}
    , {
      .hi_0 = ((NU64)15391408670466593442ull), .lo_0 = ((NU64)5469460339465668960ull)}
    , {
      .hi_0 = ((NU64)9619630419041620901ull), .lo_0 = ((NU64)8030098730593431004ull)}
    , {
      .hi_0 = ((NU64)12024538023802026126ull), .lo_0 = ((NU64)14649309431669176659ull)}
    , {
      .hi_0 = ((NU64)15030672529752532658ull), .lo_0 = ((NU64)9088264752731695016ull)}
    , {
      .hi_0 = ((NU64)9394170331095332911ull), .lo_0 = ((NU64)10291851488884697289ull)}
    , {
      .hi_0 = ((NU64)11742712913869166139ull), .lo_0 = ((NU64)8253128342678483707ull)}
    , {
      .hi_0 = ((NU64)14678391142336457674ull), .lo_0 = ((NU64)5704724409920716730ull)}
    , {
      .hi_0 = ((NU64)18347988927920572092ull), .lo_0 = ((NU64)16354277549255671721ull)}
    , {
      .hi_0 = ((NU64)11467493079950357558ull), .lo_0 = ((NU64)998051431430019018ull)}
    , {
      .hi_0 = ((NU64)14334366349937946947ull), .lo_0 = ((NU64)10470936326142299580ull)}
    , {
      .hi_0 = ((NU64)17917957937422433684ull), .lo_0 = ((NU64)8476984389250486571ull)}
    , {
      .hi_0 = ((NU64)11198723710889021052ull), .lo_0 = ((NU64)14521487280136329915ull)}
    , {
      .hi_0 = ((NU64)13998404638611276315ull), .lo_0 = ((NU64)18151859100170412393ull)}
    , {
      .hi_0 = ((NU64)17498005798264095394ull), .lo_0 = ((NU64)18078137856785627588ull)}
    , {
      .hi_0 = ((NU64)10936253623915059621ull), .lo_0 = ((NU64)15910522178918405147ull)}
    , {
      .hi_0 = ((NU64)13670317029893824527ull), .lo_0 = ((NU64)6053094668365842721ull)}
    , {
      .hi_0 = ((NU64)17087896287367280659ull), .lo_0 = ((NU64)2954682317029915497ull)}
    , {
      .hi_0 = ((NU64)10679935179604550411ull), .lo_0 = ((NU64)17987577512639554850ull)}
    , {
      .hi_0 = ((NU64)13349918974505688014ull), .lo_0 = ((NU64)17872785872372055658ull)}
    , {
      .hi_0 = ((NU64)16687398718132110018ull), .lo_0 = ((NU64)13117610303610293765ull)}
    , {
      .hi_0 = ((NU64)10429624198832568761ull), .lo_0 = ((NU64)12810192458183821507ull)}
    , {
      .hi_0 = ((NU64)13037030248540710952ull), .lo_0 = ((NU64)2177682517447613172ull)}
    , {
      .hi_0 = ((NU64)16296287810675888690ull), .lo_0 = ((NU64)2722103146809516465ull)}
    , {
      .hi_0 = ((NU64)10185179881672430431ull), .lo_0 = ((NU64)6313000485183335695ull)}
    , {
      .hi_0 = ((NU64)12731474852090538039ull), .lo_0 = ((NU64)3279564588051781714ull)}
    , {
      .hi_0 = ((NU64)15914343565113172548ull), .lo_0 = ((NU64)17934513790346890854ull)}
    , {
      .hi_0 = ((NU64)9946464728195732843ull), .lo_0 = ((NU64)1985699082112030976ull)}
    , {
      .hi_0 = ((NU64)12433080910244666053ull), .lo_0 = ((NU64)16317181907922202432ull)}
    , {
      .hi_0 = ((NU64)15541351137805832567ull), .lo_0 = ((NU64)6561419329620589328ull)}
    , {
      .hi_0 = ((NU64)9713344461128645354ull), .lo_0 = ((NU64)11018416108653950186ull)}
    , {
      .hi_0 = ((NU64)12141680576410806693ull), .lo_0 = ((NU64)4549648098962661925ull)}
    , {
      .hi_0 = ((NU64)15177100720513508366ull), .lo_0 = ((NU64)10298746142130715310ull)}
    , {
      .hi_0 = ((NU64)9485687950320942729ull), .lo_0 = ((NU64)1825030320404309165ull)}
    , {
      .hi_0 = ((NU64)11857109937901178411ull), .lo_0 = ((NU64)6892973918932774360ull)}
    , {
      .hi_0 = ((NU64)14821387422376473014ull), .lo_0 = ((NU64)4004531380238580046ull)}
    , {
      .hi_0 = ((NU64)9263367138985295633ull), .lo_0 = ((NU64)16337890167931276241ull)}
    , {
      .hi_0 = ((NU64)11579208923731619542ull), .lo_0 = ((NU64)6587304654631931589ull)}
    , {
      .hi_0 = ((NU64)14474011154664524427ull), .lo_0 = ((NU64)17457502855144690294ull)}
    , {
      .hi_0 = ((NU64)18092513943330655534ull), .lo_0 = ((NU64)17210192550503474963ull)}
    , {
      .hi_0 = ((NU64)11307821214581659709ull), .lo_0 = ((NU64)6144684325637283948ull)}
    , {
      .hi_0 = ((NU64)14134776518227074636ull), .lo_0 = ((NU64)12292541425473992839ull)}
    , {
      .hi_0 = ((NU64)17668470647783843295ull), .lo_0 = ((NU64)15365676781842491049ull)}
    , {
      .hi_0 = ((NU64)11042794154864902059ull), .lo_0 = ((NU64)16521077016292638762ull)}
    , {
      .hi_0 = ((NU64)13803492693581127574ull), .lo_0 = ((NU64)16039660251938410548ull)}
    , {
      .hi_0 = ((NU64)17254365866976409468ull), .lo_0 = ((NU64)10826203278068237377ull)}
    , {
      .hi_0 = ((NU64)10783978666860255917ull), .lo_0 = ((NU64)15989749085647424169ull)}
    , {
      .hi_0 = ((NU64)13479973333575319897ull), .lo_0 = ((NU64)6152128301777116499ull)}
    , {
      .hi_0 = ((NU64)16849966666969149871ull), .lo_0 = ((NU64)12301846395648783527ull)}
    , {
      .hi_0 = ((NU64)10531229166855718669ull), .lo_0 = ((NU64)14606183024921571561ull)}
    , {
      .hi_0 = ((NU64)13164036458569648337ull), .lo_0 = ((NU64)4422670725869800739ull)}
    , {
      .hi_0 = ((NU64)16455045573212060421ull), .lo_0 = ((NU64)10140024425764638827ull)}
    , {
      .hi_0 = ((NU64)10284403483257537763ull), .lo_0 = ((NU64)8643358275316593219ull)}
    , {
      .hi_0 = ((NU64)12855504354071922204ull), .lo_0 = ((NU64)6192511825718353620ull)}
    , {
      .hi_0 = ((NU64)16069380442589902755ull), .lo_0 = ((NU64)7740639782147942025ull)}
    , {
      .hi_0 = ((NU64)10043362776618689222ull), .lo_0 = ((NU64)2532056854628769814ull)}
    , {
      .hi_0 = ((NU64)12554203470773361527ull), .lo_0 = ((NU64)12388443105140738075ull)}
    , {
      .hi_0 = ((NU64)15692754338466701909ull), .lo_0 = ((NU64)10873867862998534690ull)}
    , {
      .hi_0 = ((NU64)9807971461541688693ull), .lo_0 = ((NU64)9102010423587778133ull)}
    , {
      .hi_0 = ((NU64)12259964326927110866ull), .lo_0 = ((NU64)15989199047912110570ull)}
    , {
      .hi_0 = ((NU64)15324955408658888583ull), .lo_0 = ((NU64)10763126773035362405ull)}
    , {
      .hi_0 = ((NU64)9578097130411805364ull), .lo_0 = ((NU64)13644483260788183359ull)}
    , {
      .hi_0 = ((NU64)11972621413014756705ull), .lo_0 = ((NU64)17055604075985229199ull)}
    , {
      .hi_0 = ((NU64)14965776766268445882ull), .lo_0 = ((NU64)7484447039699372787ull)}
    , {
      .hi_0 = ((NU64)9353610478917778676ull), .lo_0 = ((NU64)9289465418239495896ull)}
    , {
      .hi_0 = ((NU64)11692013098647223345ull), .lo_0 = ((NU64)11611831772799369870ull)}
    , {
      .hi_0 = ((NU64)14615016373309029182ull), .lo_0 = ((NU64)679731660717048625ull)}
    , {
      .hi_0 = ((NU64)18268770466636286477ull), .lo_0 = ((NU64)10073036612751086589ull)}
    , {
      .hi_0 = ((NU64)11417981541647679048ull), .lo_0 = ((NU64)8601490892183123070ull)}
    , {
      .hi_0 = ((NU64)14272476927059598810ull), .lo_0 = ((NU64)10751863615228903838ull)}
    , {
      .hi_0 = ((NU64)17840596158824498513ull), .lo_0 = ((NU64)4216457482181353989ull)}
    , {
      .hi_0 = ((NU64)11150372599265311570ull), .lo_0 = ((NU64)14164500972431816003ull)}
    , {
      .hi_0 = ((NU64)13937965749081639463ull), .lo_0 = ((NU64)8482254178684994196ull)}
    , {
      .hi_0 = ((NU64)17422457186352049329ull), .lo_0 = ((NU64)5991131704928854841ull)}
    , {
      .hi_0 = ((NU64)10889035741470030830ull), .lo_0 = ((NU64)15273672361649004036ull)}
    , {
      .hi_0 = ((NU64)13611294676837538538ull), .lo_0 = ((NU64)9868718415206479237ull)}
    , {
      .hi_0 = ((NU64)17014118346046923173ull), .lo_0 = ((NU64)3112525982153323238ull)}
    , {
      .hi_0 = ((NU64)10633823966279326983ull), .lo_0 = ((NU64)4251171748059520976ull)}
    , {
      .hi_0 = ((NU64)13292279957849158729ull), .lo_0 = ((NU64)702278666647013315ull)}
    , {
      .hi_0 = ((NU64)16615349947311448411ull), .lo_0 = ((NU64)5489534351736154548ull)}
    , {
      .hi_0 = ((NU64)10384593717069655257ull), .lo_0 = ((NU64)1125115960621402641ull)}
    , {
      .hi_0 = ((NU64)12980742146337069071ull), .lo_0 = ((NU64)6018080969204141205ull)}
    , {
      .hi_0 = ((NU64)16225927682921336339ull), .lo_0 = ((NU64)2910915193077788602ull)}
    , {
      .hi_0 = ((NU64)10141204801825835211ull), .lo_0 = ((NU64)17960223060169475540ull)}
    , {
      .hi_0 = ((NU64)12676506002282294014ull), .lo_0 = ((NU64)17838592806784456521ull)}
    , {
      .hi_0 = ((NU64)15845632502852867518ull), .lo_0 = ((NU64)13074868971625794844ull)}
    , {
      .hi_0 = ((NU64)9903520314283042199ull), .lo_0 = ((NU64)3560107088838733873ull)}
    , {
      .hi_0 = ((NU64)12379400392853802748ull), .lo_0 = ((NU64)18285191916330581054ull)}
    , {
      .hi_0 = ((NU64)15474250491067253436ull), .lo_0 = ((NU64)4409745821703674701ull)}
    , {
      .hi_0 = ((NU64)9671406556917033397ull), .lo_0 = ((NU64)11979463175419572496ull)}
    , {
      .hi_0 = ((NU64)12089258196146291747ull), .lo_0 = ((NU64)1139270913992301908ull)}
    , {
      .hi_0 = ((NU64)15111572745182864683ull), .lo_0 = ((NU64)15259146697772541097ull)}
    , {
      .hi_0 = ((NU64)9444732965739290427ull), .lo_0 = ((NU64)7231123676894144234ull)}
    , {
      .hi_0 = ((NU64)11805916207174113034ull), .lo_0 = ((NU64)4427218577690292388ull)}
    , {
      .hi_0 = ((NU64)14757395258967641292ull), .lo_0 = ((NU64)14757395258967641293ull)}
    , {
      .hi_0 = ((NU64)9223372036854775808ull), .lo_0 = ((NU64)0ull)}
    , {
      .hi_0 = ((NU64)11529215046068469760ull), .lo_0 = ((NU64)0ull)}
    , {
      .hi_0 = ((NU64)14411518807585587200ull), .lo_0 = ((NU64)0ull)}
    , {
      .hi_0 = ((NU64)18014398509481984000ull), .lo_0 = ((NU64)0ull)}
    , {
      .hi_0 = ((NU64)11258999068426240000ull), .lo_0 = ((NU64)0ull)}
    , {
      .hi_0 = ((NU64)14073748835532800000ull), .lo_0 = ((NU64)0ull)}
    , {
      .hi_0 = ((NU64)17592186044416000000ull), .lo_0 = ((NU64)0ull)}
    , {
      .hi_0 = ((NU64)10995116277760000000ull), .lo_0 = ((NU64)0ull)}
    , {
      .hi_0 = ((NU64)13743895347200000000ull), .lo_0 = ((NU64)0ull)}
    , {
      .hi_0 = ((NU64)17179869184000000000ull), .lo_0 = ((NU64)0ull)}
    , {
      .hi_0 = ((NU64)10737418240000000000ull), .lo_0 = ((NU64)0ull)}
    , {
      .hi_0 = ((NU64)13421772800000000000ull), .lo_0 = ((NU64)0ull)}
    , {
      .hi_0 = ((NU64)16777216000000000000ull), .lo_0 = ((NU64)0ull)}
    , {
      .hi_0 = ((NU64)10485760000000000000ull), .lo_0 = ((NU64)0ull)}
    , {
      .hi_0 = ((NU64)13107200000000000000ull), .lo_0 = ((NU64)0ull)}
    , {
      .hi_0 = ((NU64)16384000000000000000ull), .lo_0 = ((NU64)0ull)}
    , {
      .hi_0 = ((NU64)10240000000000000000ull), .lo_0 = ((NU64)0ull)}
    , {
      .hi_0 = ((NU64)12800000000000000000ull), .lo_0 = ((NU64)0ull)}
    , {
      .hi_0 = ((NU64)16000000000000000000ull), .lo_0 = ((NU64)0ull)}
    , {
      .hi_0 = ((NU64)10000000000000000000ull), .lo_0 = ((NU64)0ull)}
    , {
      .hi_0 = ((NU64)12500000000000000000ull), .lo_0 = ((NU64)0ull)}
    , {
      .hi_0 = ((NU64)15625000000000000000ull), .lo_0 = ((NU64)0ull)}
    , {
      .hi_0 = ((NU64)9765625000000000000ull), .lo_0 = ((NU64)0ull)}
    , {
      .hi_0 = ((NU64)12207031250000000000ull), .lo_0 = ((NU64)0ull)}
    , {
      .hi_0 = ((NU64)15258789062500000000ull), .lo_0 = ((NU64)0ull)}
    , {
      .hi_0 = ((NU64)9536743164062500000ull), .lo_0 = ((NU64)0ull)}
    , {
      .hi_0 = ((NU64)11920928955078125000ull), .lo_0 = ((NU64)0ull)}
    , {
      .hi_0 = ((NU64)14901161193847656250ull), .lo_0 = ((NU64)0ull)}
    , {
      .hi_0 = ((NU64)9313225746154785156ull), .lo_0 = ((NU64)4611686018427387904ull)}
    , {
      .hi_0 = ((NU64)11641532182693481445ull), .lo_0 = ((NU64)5764607523034234880ull)}
    , {
      .hi_0 = ((NU64)14551915228366851806ull), .lo_0 = ((NU64)11817445422220181504ull)}
    , {
      .hi_0 = ((NU64)18189894035458564758ull), .lo_0 = ((NU64)5548434740920451072ull)}
    , {
      .hi_0 = ((NU64)11368683772161602973ull), .lo_0 = ((NU64)17302829768357445632ull)}
    , {
      .hi_0 = ((NU64)14210854715202003717ull), .lo_0 = ((NU64)7793479155164643328ull)}
    , {
      .hi_0 = ((NU64)17763568394002504646ull), .lo_0 = ((NU64)14353534962383192064ull)}
    , {
      .hi_0 = ((NU64)11102230246251565404ull), .lo_0 = ((NU64)4359273333062107136ull)}
    , {
      .hi_0 = ((NU64)13877787807814456755ull), .lo_0 = ((NU64)5449091666327633920ull)}
    , {
      .hi_0 = ((NU64)17347234759768070944ull), .lo_0 = ((NU64)2199678564482154496ull)}
    , {
      .hi_0 = ((NU64)10842021724855044340ull), .lo_0 = ((NU64)1374799102801346560ull)}
    , {
      .hi_0 = ((NU64)13552527156068805425ull), .lo_0 = ((NU64)1718498878501683200ull)}
    , {
      .hi_0 = ((NU64)16940658945086006781ull), .lo_0 = ((NU64)6759809616554491904ull)}
    , {
      .hi_0 = ((NU64)10587911840678754238ull), .lo_0 = ((NU64)6530724019560251392ull)}
    , {
      .hi_0 = ((NU64)13234889800848442797ull), .lo_0 = ((NU64)17386777061305090048ull)}
    , {
      .hi_0 = ((NU64)16543612251060553497ull), .lo_0 = ((NU64)7898413271349198848ull)}
    , {
      .hi_0 = ((NU64)10339757656912845935ull), .lo_0 = ((NU64)16465723340661719040ull)}
    , {
      .hi_0 = ((NU64)12924697071141057419ull), .lo_0 = ((NU64)15970468157399760896ull)}
    , {
      .hi_0 = ((NU64)16155871338926321774ull), .lo_0 = ((NU64)15351399178322313216ull)}
    , {
      .hi_0 = ((NU64)10097419586828951109ull), .lo_0 = ((NU64)4982938468024057856ull)}
    , {
      .hi_0 = ((NU64)12621774483536188886ull), .lo_0 = ((NU64)10840359103457460224ull)}
    , {
      .hi_0 = ((NU64)15777218104420236108ull), .lo_0 = ((NU64)4327076842467049472ull)}
    , {
      .hi_0 = ((NU64)9860761315262647567ull), .lo_0 = ((NU64)11927795063396681728ull)}
    , {
      .hi_0 = ((NU64)12325951644078309459ull), .lo_0 = ((NU64)10298057810818464256ull)}
    , {
      .hi_0 = ((NU64)15407439555097886824ull), .lo_0 = ((NU64)8260886245095692416ull)}
    , {
      .hi_0 = ((NU64)9629649721936179265ull), .lo_0 = ((NU64)5163053903184807760ull)}
    , {
      .hi_0 = ((NU64)12037062152420224081ull), .lo_0 = ((NU64)11065503397408397604ull)}
    , {
      .hi_0 = ((NU64)15046327690525280101ull), .lo_0 = ((NU64)18443565265187884909ull)}
    , {
      .hi_0 = ((NU64)9403954806578300063ull), .lo_0 = ((NU64)13833071299956122020ull)}
    , {
      .hi_0 = ((NU64)11754943508222875079ull), .lo_0 = ((NU64)12679653106517764621ull)}
    , {
      .hi_0 = ((NU64)14693679385278593849ull), .lo_0 = ((NU64)11237880364719817872ull)}
    , {
      .hi_0 = ((NU64)18367099231598242312ull), .lo_0 = ((NU64)212292400617608628ull)}
    , {
      .hi_0 = ((NU64)11479437019748901445ull), .lo_0 = ((NU64)132682750386005392ull)}
    , {
      .hi_0 = ((NU64)14349296274686126806ull), .lo_0 = ((NU64)4777539456409894645ull)}
    , {
      .hi_0 = ((NU64)17936620343357658507ull), .lo_0 = ((NU64)15195296357367144114ull)}
    , {
      .hi_0 = ((NU64)11210387714598536567ull), .lo_0 = ((NU64)7191217214140771119ull)}
    , {
      .hi_0 = ((NU64)14012984643248170709ull), .lo_0 = ((NU64)4377335499248575995ull)}
    , {
      .hi_0 = ((NU64)17516230804060213386ull), .lo_0 = ((NU64)10083355392488107898ull)}
    , {
      .hi_0 = ((NU64)10947644252537633366ull), .lo_0 = ((NU64)10913783138732455340ull)}
    , {
      .hi_0 = ((NU64)13684555315672041708ull), .lo_0 = ((NU64)4418856886560793367ull)}
    , {
      .hi_0 = ((NU64)17105694144590052135ull), .lo_0 = ((NU64)5523571108200991709ull)}
    , {
      .hi_0 = ((NU64)10691058840368782584ull), .lo_0 = ((NU64)10369760970266701674ull)}
    , {
      .hi_0 = ((NU64)13363823550460978230ull), .lo_0 = ((NU64)12962201212833377092ull)}
    , {
      .hi_0 = ((NU64)16704779438076222788ull), .lo_0 = ((NU64)6979379479186945558ull)}
    , {
      .hi_0 = ((NU64)10440487148797639242ull), .lo_0 = ((NU64)13585484211346616781ull)}
    , {
      .hi_0 = ((NU64)13050608935997049053ull), .lo_0 = ((NU64)7758483227328495169ull)}
    , {
      .hi_0 = ((NU64)16313261169996311316ull), .lo_0 = ((NU64)14309790052588006865ull)}
    , {
      .hi_0 = ((NU64)10195788231247694572ull), .lo_0 = ((NU64)18166990819722280098ull)}
    , {
      .hi_0 = ((NU64)12744735289059618216ull), .lo_0 = ((NU64)4261994450943298507ull)}
    , {
      .hi_0 = ((NU64)15930919111324522770ull), .lo_0 = ((NU64)5327493063679123134ull)}
    , {
      .hi_0 = ((NU64)9956824444577826731ull), .lo_0 = ((NU64)7941369183226839863ull)}
    , {
      .hi_0 = ((NU64)12446030555722283414ull), .lo_0 = ((NU64)5315025460606161924ull)}
    , {
      .hi_0 = ((NU64)15557538194652854267ull), .lo_0 = ((NU64)15867153862612478214ull)}
    , {
      .hi_0 = ((NU64)9723461371658033917ull), .lo_0 = ((NU64)7611128154919104931ull)}
    , {
      .hi_0 = ((NU64)12154326714572542396ull), .lo_0 = ((NU64)14125596212076269068ull)}
    , {
      .hi_0 = ((NU64)15192908393215677995ull), .lo_0 = ((NU64)17656995265095336336ull)}
    , {
      .hi_0 = ((NU64)9495567745759798747ull), .lo_0 = ((NU64)8729779031470891258ull)}
    , {
      .hi_0 = ((NU64)11869459682199748434ull), .lo_0 = ((NU64)6300537770911226168ull)}
    , {
      .hi_0 = ((NU64)14836824602749685542ull), .lo_0 = ((NU64)17099044250493808518ull)}
    , {
      .hi_0 = ((NU64)9273015376718553464ull), .lo_0 = ((NU64)6075216638131242420ull)}
    , {
      .hi_0 = ((NU64)11591269220898191830ull), .lo_0 = ((NU64)7594020797664053025ull)}
    , {
      .hi_0 = ((NU64)14489086526122739788ull), .lo_0 = ((NU64)269153960225290473ull)}
    , {
      .hi_0 = ((NU64)18111358157653424735ull), .lo_0 = ((NU64)336442450281613091ull)}
    , {
      .hi_0 = ((NU64)11319598848533390459ull), .lo_0 = ((NU64)7127805559067090038ull)}
    , {
      .hi_0 = ((NU64)14149498560666738074ull), .lo_0 = ((NU64)4298070930406474644ull)}
    , {
      .hi_0 = ((NU64)17686873200833422592ull), .lo_0 = ((NU64)14595960699862869113ull)}
    , {
      .hi_0 = ((NU64)11054295750520889120ull), .lo_0 = ((NU64)9122475437414293195ull)}
    , {
      .hi_0 = ((NU64)13817869688151111400ull), .lo_0 = ((NU64)11403094296767866494ull)}
    , {
      .hi_0 = ((NU64)17272337110188889250ull), .lo_0 = ((NU64)14253867870959833118ull)}
    , {
      .hi_0 = ((NU64)10795210693868055781ull), .lo_0 = ((NU64)13520353437777283602ull)}
    , {
      .hi_0 = ((NU64)13494013367335069727ull), .lo_0 = ((NU64)3065383741939440791ull)}
    , {
      .hi_0 = ((NU64)16867516709168837158ull), .lo_0 = ((NU64)17666787732706464701ull)}
    , {
      .hi_0 = ((NU64)10542197943230523224ull), .lo_0 = ((NU64)6430056314514152534ull)}
    , {
      .hi_0 = ((NU64)13177747429038154030ull), .lo_0 = ((NU64)8037570393142690668ull)}
    , {
      .hi_0 = ((NU64)16472184286297692538ull), .lo_0 = ((NU64)823590954573587527ull)}
    , {
      .hi_0 = ((NU64)10295115178936057836ull), .lo_0 = ((NU64)5126430365035880108ull)}
    , {
      .hi_0 = ((NU64)12868893973670072295ull), .lo_0 = ((NU64)6408037956294850135ull)}
    , {
      .hi_0 = ((NU64)16086117467087590369ull), .lo_0 = ((NU64)3398361426941174765ull)}
    , {
      .hi_0 = ((NU64)10053823416929743980ull), .lo_0 = ((NU64)13653190937906703988ull)}
    , {
      .hi_0 = ((NU64)12567279271162179975ull), .lo_0 = ((NU64)17066488672383379985ull)}
    , {
      .hi_0 = ((NU64)15709099088952724969ull), .lo_0 = ((NU64)16721424822051837077ull)}
    , {
      .hi_0 = ((NU64)9818186930595453106ull), .lo_0 = ((NU64)3533361486141316317ull)}
    , {
      .hi_0 = ((NU64)12272733663244316382ull), .lo_0 = ((NU64)13640073894531421205ull)}
    , {
      .hi_0 = ((NU64)15340917079055395478ull), .lo_0 = ((NU64)7826720331309500698ull)}
    , {
      .hi_0 = ((NU64)9588073174409622174ull), .lo_0 = ((NU64)280014188641050032ull)}
    , {
      .hi_0 = ((NU64)11985091468012027717ull), .lo_0 = ((NU64)9573389772656088348ull)}
    , {
      .hi_0 = ((NU64)14981364335015034646ull), .lo_0 = ((NU64)16578423234247498339ull)}
    , {
      .hi_0 = ((NU64)9363352709384396654ull), .lo_0 = ((NU64)5749828502977298558ull)}
    , {
      .hi_0 = ((NU64)11704190886730495817ull), .lo_0 = ((NU64)16410657665576399005ull)}
    , {
      .hi_0 = ((NU64)14630238608413119772ull), .lo_0 = ((NU64)6678264026688335045ull)}
    , {
      .hi_0 = ((NU64)18287798260516399715ull), .lo_0 = ((NU64)8347830033360418806ull)}
    , {
      .hi_0 = ((NU64)11429873912822749822ull), .lo_0 = ((NU64)2911550761636567802ull)}
    , {
      .hi_0 = ((NU64)14287342391028437277ull), .lo_0 = ((NU64)12862810488900485560ull)}
    , {
      .hi_0 = ((NU64)17859177988785546597ull), .lo_0 = ((NU64)2243455055843443238ull)}
    , {
      .hi_0 = ((NU64)11161986242990966623ull), .lo_0 = ((NU64)3708002419115845976ull)}
    , {
      .hi_0 = ((NU64)13952482803738708279ull), .lo_0 = ((NU64)23317005467419566ull)}
    , {
      .hi_0 = ((NU64)17440603504673385348ull), .lo_0 = ((NU64)13864204312116438170ull)}
    , {
      .hi_0 = ((NU64)10900377190420865842ull), .lo_0 = ((NU64)17888499731927549664ull)}
    , {
      .hi_0 = ((NU64)13625471488026082303ull), .lo_0 = ((NU64)13137252628054661272ull)}
    , {
      .hi_0 = ((NU64)17031839360032602879ull), .lo_0 = ((NU64)11809879766640938686ull)}
    , {
      .hi_0 = ((NU64)10644899600020376799ull), .lo_0 = ((NU64)14298703881791668535ull)}
    , {
      .hi_0 = ((NU64)13306124500025470999ull), .lo_0 = ((NU64)13261693833812197764ull)}
    , {
      .hi_0 = ((NU64)16632655625031838749ull), .lo_0 = ((NU64)11965431273837859301ull)}
    , {
      .hi_0 = ((NU64)10395409765644899218ull), .lo_0 = ((NU64)9784237555362356015ull)}
    , {
      .hi_0 = ((NU64)12994262207056124023ull), .lo_0 = ((NU64)3006924907348169211ull)}
    , {
      .hi_0 = ((NU64)16242827758820155028ull), .lo_0 = ((NU64)17593714189467375226ull)}
    , {
      .hi_0 = ((NU64)10151767349262596893ull), .lo_0 = ((NU64)1772699331562333708ull)}
    , {
      .hi_0 = ((NU64)12689709186578246116ull), .lo_0 = ((NU64)6827560182880305039ull)}
    , {
      .hi_0 = ((NU64)15862136483222807645ull), .lo_0 = ((NU64)8534450228600381299ull)}
    , {
      .hi_0 = ((NU64)9913835302014254778ull), .lo_0 = ((NU64)7639874402088932264ull)}
    , {
      .hi_0 = ((NU64)12392294127517818473ull), .lo_0 = ((NU64)326470965756389522ull)}
    , {
      .hi_0 = ((NU64)15490367659397273091ull), .lo_0 = ((NU64)5019774725622874806ull)}
    , {
      .hi_0 = ((NU64)9681479787123295682ull), .lo_0 = ((NU64)831516194300602802ull)}
    , {
      .hi_0 = ((NU64)12101849733904119602ull), .lo_0 = ((NU64)10262767279730529310ull)}
    , {
      .hi_0 = ((NU64)15127312167380149503ull), .lo_0 = ((NU64)3605087062808385830ull)}
    , {
      .hi_0 = ((NU64)9454570104612593439ull), .lo_0 = ((NU64)9170708441896323000ull)}
    , {
      .hi_0 = ((NU64)11818212630765741799ull), .lo_0 = ((NU64)6851699533943015846ull)}
    , {
      .hi_0 = ((NU64)14772765788457177249ull), .lo_0 = ((NU64)3952938399001381903ull)}
    , {
      .hi_0 = ((NU64)9232978617785735780ull), .lo_0 = ((NU64)13999801545444333449ull)}
    , {
      .hi_0 = ((NU64)11541223272232169725ull), .lo_0 = ((NU64)17499751931805416812ull)}
    , {
      .hi_0 = ((NU64)14426529090290212157ull), .lo_0 = ((NU64)8039631859474607303ull)}
    , {
      .hi_0 = ((NU64)18033161362862765196ull), .lo_0 = ((NU64)14661225842770647033ull)}
    , {
      .hi_0 = ((NU64)11270725851789228247ull), .lo_0 = ((NU64)18386638188586430203ull)}
    , {
      .hi_0 = ((NU64)14088407314736535309ull), .lo_0 = ((NU64)18371611717305649850ull)}
    , {
      .hi_0 = ((NU64)17610509143420669137ull), .lo_0 = ((NU64)9129456591349898601ull)}
    , {
      .hi_0 = ((NU64)11006568214637918210ull), .lo_0 = ((NU64)17235125415662156385ull)}
    , {
      .hi_0 = ((NU64)13758210268297397763ull), .lo_0 = ((NU64)12320534732722919674ull)}
    , {
      .hi_0 = ((NU64)17197762835371747204ull), .lo_0 = ((NU64)10788982397476261688ull)}
    , {
      .hi_0 = ((NU64)10748601772107342002ull), .lo_0 = ((NU64)15966486035277439363ull)}
    , {
      .hi_0 = ((NU64)13435752215134177503ull), .lo_0 = ((NU64)10734735507242023396ull)}
    , {
      .hi_0 = ((NU64)16794690268917721879ull), .lo_0 = ((NU64)8806733365625141341ull)}
    , {
      .hi_0 = ((NU64)10496681418073576174ull), .lo_0 = ((NU64)12421737381156795194ull)}
    , {
      .hi_0 = ((NU64)13120851772591970218ull), .lo_0 = ((NU64)6303799689591218185ull)}
    , {
      .hi_0 = ((NU64)16401064715739962772ull), .lo_0 = ((NU64)17103121648843798539ull)}
    , {
      .hi_0 = ((NU64)10250665447337476733ull), .lo_0 = ((NU64)1466078993672598279ull)}
    , {
      .hi_0 = ((NU64)12813331809171845916ull), .lo_0 = ((NU64)6444284760518135752ull)}
    , {
      .hi_0 = ((NU64)16016664761464807395ull), .lo_0 = ((NU64)8055355950647669691ull)}
    , {
      .hi_0 = ((NU64)10010415475915504622ull), .lo_0 = ((NU64)2728754459941099604ull)}
    , {
      .hi_0 = ((NU64)12513019344894380777ull), .lo_0 = ((NU64)12634315111781150314ull)}
    , {
      .hi_0 = ((NU64)15641274181117975972ull), .lo_0 = ((NU64)1957835834444274180ull)}
    , {
      .hi_0 = ((NU64)9775796363198734982ull), .lo_0 = ((NU64)10447019433382447170ull)}
    , {
      .hi_0 = ((NU64)12219745453998418728ull), .lo_0 = ((NU64)3835402254873283155ull)}
    , {
      .hi_0 = ((NU64)15274681817498023410ull), .lo_0 = ((NU64)4794252818591603944ull)}
    , {
      .hi_0 = ((NU64)9546676135936264631ull), .lo_0 = ((NU64)7608094030047140369ull)}
    , {
      .hi_0 = ((NU64)11933345169920330789ull), .lo_0 = ((NU64)4898431519131537557ull)}
    , {
      .hi_0 = ((NU64)14916681462400413486ull), .lo_0 = ((NU64)10734725417341809851ull)}
    , {
      .hi_0 = ((NU64)9322925914000258429ull), .lo_0 = ((NU64)2097517367411243253ull)}
    , {
      .hi_0 = ((NU64)11653657392500323036ull), .lo_0 = ((NU64)7233582727691441970ull)}
    , {
      .hi_0 = ((NU64)14567071740625403795ull), .lo_0 = ((NU64)9041978409614302462ull)}
    , {
      .hi_0 = ((NU64)18208839675781754744ull), .lo_0 = ((NU64)6690786993590490174ull)}
    , {
      .hi_0 = ((NU64)11380524797363596715ull), .lo_0 = ((NU64)4181741870994056359ull)}
    , {
      .hi_0 = ((NU64)14225655996704495894ull), .lo_0 = ((NU64)615491320315182544ull)}
    , {
      .hi_0 = ((NU64)17782069995880619867ull), .lo_0 = ((NU64)9992736187248753989ull)}
    , {
      .hi_0 = ((NU64)11113793747425387417ull), .lo_0 = ((NU64)3939617107816777291ull)}
    , {
      .hi_0 = ((NU64)13892242184281734271ull), .lo_0 = ((NU64)9536207403198359517ull)}
    , {
      .hi_0 = ((NU64)17365302730352167839ull), .lo_0 = ((NU64)7308573235570561493ull)}
    , {
      .hi_0 = ((NU64)10853314206470104899ull), .lo_0 = ((NU64)11485387299872682789ull)}
    , {
      .hi_0 = ((NU64)13566642758087631124ull), .lo_0 = ((NU64)9745048106413465582ull)}
    , {
      .hi_0 = ((NU64)16958303447609538905ull), .lo_0 = ((NU64)12181310133016831978ull)}
    , {
      .hi_0 = ((NU64)10598939654755961816ull), .lo_0 = ((NU64)695789805494438130ull)}
    , {
      .hi_0 = ((NU64)13248674568444952270ull), .lo_0 = ((NU64)869737256868047663ull)}
    , {
      .hi_0 = ((NU64)16560843210556190337ull), .lo_0 = ((NU64)10310543607939835386ull)}
    , {
      .hi_0 = ((NU64)10350527006597618960ull), .lo_0 = ((NU64)17973304801030866876ull)}
    , {
      .hi_0 = ((NU64)12938158758247023701ull), .lo_0 = ((NU64)4019886927579031980ull)}
    , {
      .hi_0 = ((NU64)16172698447808779626ull), .lo_0 = ((NU64)9636544677901177879ull)}
    , {
      .hi_0 = ((NU64)10107936529880487266ull), .lo_0 = ((NU64)10634526442115624078ull)}
    , {
      .hi_0 = ((NU64)12634920662350609083ull), .lo_0 = ((NU64)4069786015789754290ull)}
    , {
      .hi_0 = ((NU64)15793650827938261354ull), .lo_0 = ((NU64)475546501309804958ull)}
    , {
      .hi_0 = ((NU64)9871031767461413346ull), .lo_0 = ((NU64)4908902581746016003ull)}
    , {
      .hi_0 = ((NU64)12338789709326766682ull), .lo_0 = ((NU64)15359500264037295811ull)}
    , {
      .hi_0 = ((NU64)15423487136658458353ull), .lo_0 = ((NU64)9976003293191843956ull)}
    , {
      .hi_0 = ((NU64)9639679460411536470ull), .lo_0 = ((NU64)17764217104313372233ull)}
    , {
      .hi_0 = ((NU64)12049599325514420588ull), .lo_0 = ((NU64)12981899343536939483ull)}
    , {
      .hi_0 = ((NU64)15061999156893025735ull), .lo_0 = ((NU64)16227374179421174354ull)}
    , {
      .hi_0 = ((NU64)9413749473058141084ull), .lo_0 = ((NU64)17059637889779315827ull)}
    , {
      .hi_0 = ((NU64)11767186841322676356ull), .lo_0 = ((NU64)2877803288514593168ull)}
    , {
      .hi_0 = ((NU64)14708983551653345445ull), .lo_0 = ((NU64)3597254110643241460ull)}
    , {
      .hi_0 = ((NU64)18386229439566681806ull), .lo_0 = ((NU64)9108253656731439729ull)}
    , {
      .hi_0 = ((NU64)11491393399729176129ull), .lo_0 = ((NU64)1080972517029761926ull)}
    , {
      .hi_0 = ((NU64)14364241749661470161ull), .lo_0 = ((NU64)5962901664714590312ull)}
    , {
      .hi_0 = ((NU64)17955302187076837701ull), .lo_0 = ((NU64)12065313099320625794ull)}
    , {
      .hi_0 = ((NU64)11222063866923023563ull), .lo_0 = ((NU64)9846663696289085073ull)}
    , {
      .hi_0 = ((NU64)14027579833653779454ull), .lo_0 = ((NU64)7696643601933968437ull)}
    , {
      .hi_0 = ((NU64)17534474792067224318ull), .lo_0 = ((NU64)397432465562684739ull)}
    , {
      .hi_0 = ((NU64)10959046745042015198ull), .lo_0 = ((NU64)14083453346258841674ull)}
    , {
      .hi_0 = ((NU64)13698808431302518998ull), .lo_0 = ((NU64)8380944645968776284ull)}
    , {
      .hi_0 = ((NU64)17123510539128148748ull), .lo_0 = ((NU64)1252808770606194547ull)}
    , {
      .hi_0 = ((NU64)10702194086955092967ull), .lo_0 = ((NU64)10006377518483647400ull)}
    , {
      .hi_0 = ((NU64)13377742608693866209ull), .lo_0 = ((NU64)7896285879677171346ull)}
    , {
      .hi_0 = ((NU64)16722178260867332761ull), .lo_0 = ((NU64)14482043368023852087ull)}
    , {
      .hi_0 = ((NU64)10451361413042082976ull), .lo_0 = ((NU64)2133748077373825698ull)}
    , {
      .hi_0 = ((NU64)13064201766302603720ull), .lo_0 = ((NU64)2667185096717282123ull)}
    , {
      .hi_0 = ((NU64)16330252207878254650ull), .lo_0 = ((NU64)3333981370896602653ull)}
    , {
      .hi_0 = ((NU64)10206407629923909156ull), .lo_0 = ((NU64)6695424375237764562ull)}
    , {
      .hi_0 = ((NU64)12758009537404886445ull), .lo_0 = ((NU64)8369280469047205703ull)}
    , {
      .hi_0 = ((NU64)15947511921756108056ull), .lo_0 = ((NU64)15073286604736395033ull)}
    , {
      .hi_0 = ((NU64)9967194951097567535ull), .lo_0 = ((NU64)9420804127960246895ull)}
    , {
      .hi_0 = ((NU64)12458993688871959419ull), .lo_0 = ((NU64)7164319141522920715ull)}
    , {
      .hi_0 = ((NU64)15573742111089949274ull), .lo_0 = ((NU64)4343712908476262990ull)}
    , {
      .hi_0 = ((NU64)9733588819431218296ull), .lo_0 = ((NU64)7326506586225052273ull)}
    , {
      .hi_0 = ((NU64)12166986024289022870ull), .lo_0 = ((NU64)9158133232781315341ull)}
    , {
      .hi_0 = ((NU64)15208732530361278588ull), .lo_0 = ((NU64)2224294504121868368ull)}
    , {
      .hi_0 = ((NU64)9505457831475799117ull), .lo_0 = ((NU64)10613556101930943538ull)}
    , {
      .hi_0 = ((NU64)11881822289344748896ull), .lo_0 = ((NU64)17878631145841067327ull)}
    , {
      .hi_0 = ((NU64)14852277861680936121ull), .lo_0 = ((NU64)3901544858591782542ull)}
    , {
      .hi_0 = ((NU64)9282673663550585075ull), .lo_0 = ((NU64)13967680582688333849ull)}
    , {
      .hi_0 = ((NU64)11603342079438231344ull), .lo_0 = ((NU64)12847914709933029407ull)}
    , {
      .hi_0 = ((NU64)14504177599297789180ull), .lo_0 = ((NU64)16059893387416286759ull)}
    , {
      .hi_0 = ((NU64)18130221999122236476ull), .lo_0 = ((NU64)1628122660560806833ull)}
    , {
      .hi_0 = ((NU64)11331388749451397797ull), .lo_0 = ((NU64)10240948699705280078ull)}
    , {
      .hi_0 = ((NU64)14164235936814247246ull), .lo_0 = ((NU64)17412871893058988002ull)}
    , {
      .hi_0 = ((NU64)17705294921017809058ull), .lo_0 = ((NU64)12542717829468959195ull)}
    , {
      .hi_0 = ((NU64)11065809325636130661ull), .lo_0 = ((NU64)12450884661845487401ull)}
    , {
      .hi_0 = ((NU64)13832261657045163327ull), .lo_0 = ((NU64)1728547772024695539ull)}
    , {
      .hi_0 = ((NU64)17290327071306454158ull), .lo_0 = ((NU64)15995742770313033136ull)}
    , {
      .hi_0 = ((NU64)10806454419566533849ull), .lo_0 = ((NU64)5385653213018257806ull)}
    , {
      .hi_0 = ((NU64)13508068024458167311ull), .lo_0 = ((NU64)11343752534700210161ull)}
    , {
      .hi_0 = ((NU64)16885085030572709139ull), .lo_0 = ((NU64)9568004649947874797ull)}
    , {
      .hi_0 = ((NU64)10553178144107943212ull), .lo_0 = ((NU64)3674159897003727796ull)}
    , {
      .hi_0 = ((NU64)13191472680134929015ull), .lo_0 = ((NU64)4592699871254659745ull)}
    , {
      .hi_0 = ((NU64)16489340850168661269ull), .lo_0 = ((NU64)1129188820640936778ull)}
    , {
      .hi_0 = ((NU64)10305838031355413293ull), .lo_0 = ((NU64)3011586022114279438ull)}
    , {
      .hi_0 = ((NU64)12882297539194266616ull), .lo_0 = ((NU64)8376168546070237202ull)}
    , {
      .hi_0 = ((NU64)16102871923992833270ull), .lo_0 = ((NU64)10470210682587796502ull)}
    , {
      .hi_0 = ((NU64)10064294952495520794ull), .lo_0 = ((NU64)1932195658189984910ull)}
    , {
      .hi_0 = ((NU64)12580368690619400992ull), .lo_0 = ((NU64)11638616609592256945ull)}
    , {
      .hi_0 = ((NU64)15725460863274251240ull), .lo_0 = ((NU64)14548270761990321182ull)}
    , {
      .hi_0 = ((NU64)9828413039546407025ull), .lo_0 = ((NU64)9092669226243950738ull)}
    , {
      .hi_0 = ((NU64)12285516299433008781ull), .lo_0 = ((NU64)15977522551232326327ull)}
    , {
      .hi_0 = ((NU64)15356895374291260977ull), .lo_0 = ((NU64)6136845133758244197ull)}
    , {
      .hi_0 = ((NU64)9598059608932038110ull), .lo_0 = ((NU64)15364743254667372383ull)}
    , {
      .hi_0 = ((NU64)11997574511165047638ull), .lo_0 = ((NU64)9982557031479439671ull)}
    , {
      .hi_0 = ((NU64)14996968138956309548ull), .lo_0 = ((NU64)3254824252494523781ull)}
    , {
      .hi_0 = ((NU64)9373105086847693467ull), .lo_0 = ((NU64)11257637194663853171ull)}
    , {
      .hi_0 = ((NU64)11716381358559616834ull), .lo_0 = ((NU64)9460360474902428559ull)}
    , {
      .hi_0 = ((NU64)14645476698199521043ull), .lo_0 = ((NU64)2602078556773259891ull)}
    , {
      .hi_0 = ((NU64)18306845872749401303ull), .lo_0 = ((NU64)17087656251248738576ull)}
    , {
      .hi_0 = ((NU64)11441778670468375814ull), .lo_0 = ((NU64)17597314184671543466ull)}
    , {
      .hi_0 = ((NU64)14302223338085469768ull), .lo_0 = ((NU64)12773270693984653525ull)}
    , {
      .hi_0 = ((NU64)17877779172606837210ull), .lo_0 = ((NU64)15966588367480816906ull)}
    , {
      .hi_0 = ((NU64)11173611982879273256ull), .lo_0 = ((NU64)14590803748102898470ull)}
    , {
      .hi_0 = ((NU64)13967014978599091570ull), .lo_0 = ((NU64)18238504685128623088ull)}
    , {
      .hi_0 = ((NU64)17458768723248864463ull), .lo_0 = ((NU64)13574758819556003052ull)}
    , {
      .hi_0 = ((NU64)10911730452030540289ull), .lo_0 = ((NU64)15401753289863583763ull)}
    , {
      .hi_0 = ((NU64)13639663065038175362ull), .lo_0 = ((NU64)5417133557047315992ull)}
    , {
      .hi_0 = ((NU64)17049578831297719202ull), .lo_0 = ((NU64)15994788983163920798ull)}
    , {
      .hi_0 = ((NU64)10655986769561074501ull), .lo_0 = ((NU64)14608429132904838403ull)}
    , {
      .hi_0 = ((NU64)13319983461951343127ull), .lo_0 = ((NU64)4425478360848884291ull)}
    , {
      .hi_0 = ((NU64)16649979327439178909ull), .lo_0 = ((NU64)920161932633717460ull)}
    , {
      .hi_0 = ((NU64)10406237079649486818ull), .lo_0 = ((NU64)2880944217109767365ull)}
    , {
      .hi_0 = ((NU64)13007796349561858522ull), .lo_0 = ((NU64)12824552308241985014ull)}
    , {
      .hi_0 = ((NU64)16259745436952323153ull), .lo_0 = ((NU64)6807318348447705459ull)}
    , {
      .hi_0 = ((NU64)10162340898095201970ull), .lo_0 = ((NU64)15783789013848285672ull)}
    , {
      .hi_0 = ((NU64)12702926122619002463ull), .lo_0 = ((NU64)10506364230455581282ull)}
    , {
      .hi_0 = ((NU64)15878657653273753079ull), .lo_0 = ((NU64)8521269269642088699ull)}
    , {
      .hi_0 = ((NU64)9924161033296095674ull), .lo_0 = ((NU64)12243322321167387293ull)}
    , {
      .hi_0 = ((NU64)12405201291620119593ull), .lo_0 = ((NU64)6080780864604458308ull)}
    , {
      .hi_0 = ((NU64)15506501614525149491ull), .lo_0 = ((NU64)12212662099182960789ull)}
    , {
      .hi_0 = ((NU64)9691563509078218432ull), .lo_0 = ((NU64)5327070802775656541ull)}
    , {
      .hi_0 = ((NU64)12114454386347773040ull), .lo_0 = ((NU64)6658838503469570676ull)}
    , {
      .hi_0 = ((NU64)15143067982934716300ull), .lo_0 = ((NU64)8323548129336963345ull)}
    , {
      .hi_0 = ((NU64)9464417489334197687ull), .lo_0 = ((NU64)14425589617690377899ull)}
    , {
      .hi_0 = ((NU64)11830521861667747109ull), .lo_0 = ((NU64)13420301003685584469ull)}
    , {
      .hi_0 = ((NU64)14788152327084683887ull), .lo_0 = ((NU64)2940318199324816875ull)}
    , {
      .hi_0 = ((NU64)9242595204427927429ull), .lo_0 = ((NU64)8755227902219092403ull)}
    , {
      .hi_0 = ((NU64)11553244005534909286ull), .lo_0 = ((NU64)15555720896201253407ull)}
    , {
      .hi_0 = ((NU64)14441555006918636608ull), .lo_0 = ((NU64)10221279083396790951ull)}
    , {
      .hi_0 = ((NU64)18051943758648295760ull), .lo_0 = ((NU64)12776598854245988689ull)}
    , {
      .hi_0 = ((NU64)11282464849155184850ull), .lo_0 = ((NU64)7985374283903742931ull)}
    , {
      .hi_0 = ((NU64)14103081061443981063ull), .lo_0 = ((NU64)758345818024902856ull)}
    , {
      .hi_0 = ((NU64)17628851326804976328ull), .lo_0 = ((NU64)14782990327813292282ull)}
    , {
      .hi_0 = ((NU64)11018032079253110205ull), .lo_0 = ((NU64)9239368954883307676ull)}
    , {
      .hi_0 = ((NU64)13772540099066387756ull), .lo_0 = ((NU64)16160897212031522499ull)}
    , {
      .hi_0 = ((NU64)17215675123832984696ull), .lo_0 = ((NU64)1754377441329851508ull)}
    , {
      .hi_0 = ((NU64)10759796952395615435ull), .lo_0 = ((NU64)1096485900831157192ull)}
    , {
      .hi_0 = ((NU64)13449746190494519293ull), .lo_0 = ((NU64)15205665431321110202ull)}
    , {
      .hi_0 = ((NU64)16812182738118149117ull), .lo_0 = ((NU64)5172023733869224041ull)}
    , {
      .hi_0 = ((NU64)10507614211323843198ull), .lo_0 = ((NU64)5538357842881958977ull)}
    , {
      .hi_0 = ((NU64)13134517764154803997ull), .lo_0 = ((NU64)16146319340457224530ull)}
    , {
      .hi_0 = ((NU64)16418147205193504997ull), .lo_0 = ((NU64)6347841120289366950ull)}
    , {
      .hi_0 = ((NU64)10261342003245940623ull), .lo_0 = ((NU64)6273243709394548296ull)}
    , {
      .hi_0 = ((NU64)12826677504057425779ull), .lo_0 = ((NU64)3229868618315797466ull)}
    , {
      .hi_0 = ((NU64)16033346880071782223ull), .lo_0 = ((NU64)17872393828176910545ull)}
    , {
      .hi_0 = ((NU64)10020841800044863889ull), .lo_0 = ((NU64)18087775170251650946ull)}
    , {
      .hi_0 = ((NU64)12526052250056079862ull), .lo_0 = ((NU64)8774660907532399971ull)}
    , {
      .hi_0 = ((NU64)15657565312570099828ull), .lo_0 = ((NU64)1744954097560724156ull)}
    , {
      .hi_0 = ((NU64)9785978320356312392ull), .lo_0 = ((NU64)10313968347830228405ull)}
    , {
      .hi_0 = ((NU64)12232472900445390490ull), .lo_0 = ((NU64)12892460434787785506ull)}
    , {
      .hi_0 = ((NU64)15290591125556738113ull), .lo_0 = ((NU64)6892203506629956075ull)}
    , {
      .hi_0 = ((NU64)9556619453472961320ull), .lo_0 = ((NU64)15836842237712192307ull)}
    , {
      .hi_0 = ((NU64)11945774316841201651ull), .lo_0 = ((NU64)1349308723430688768ull)}
    , {
      .hi_0 = ((NU64)14932217896051502063ull), .lo_0 = ((NU64)15521693959570524672ull)}
    , {
      .hi_0 = ((NU64)9332636185032188789ull), .lo_0 = ((NU64)16618587752372659776ull)}
    , {
      .hi_0 = ((NU64)11665795231290235987ull), .lo_0 = ((NU64)6938176635183661008ull)}
    , {
      .hi_0 = ((NU64)14582244039112794984ull), .lo_0 = ((NU64)4061034775552188356ull)}
    , {
      .hi_0 = ((NU64)18227805048890993730ull), .lo_0 = ((NU64)5076293469440235445ull)}
    , {
      .hi_0 = ((NU64)11392378155556871081ull), .lo_0 = ((NU64)7784369436827535057ull)}
    , {
      .hi_0 = ((NU64)14240472694446088851ull), .lo_0 = ((NU64)14342147814461806725ull)}
    , {
      .hi_0 = ((NU64)17800590868057611064ull), .lo_0 = ((NU64)13315998749649870503ull)}}}
;
X60Qt_0_IAarraySX4dulX43mpX2e0X2esysvq0aslS25_sysvq0asl const mod5_0_sysvq0asl = {
  .a = {
    {
      .mul_0 = ((NU64)1ull), .cmp_0 = ((NU64)18446744073709551615ull)}
    , {
      .mul_0 = ((NU64)14757395258967641293ull), .cmp_0 = ((NU64)3689348814741910323ull)}
    , {
      .mul_0 = ((NU64)10330176681277348905ull), .cmp_0 = ((NU64)737869762948382064ull)}
    , {
      .mul_0 = ((NU64)2066035336255469781ull), .cmp_0 = ((NU64)147573952589676412ull)}
    , {
      .mul_0 = ((NU64)15170602326218735249ull), .cmp_0 = ((NU64)29514790517935282ull)}
    , {
      .mul_0 = ((NU64)6723469279985657373ull), .cmp_0 = ((NU64)5902958103587056ull)}
    , {
      .mul_0 = ((NU64)8723391485480952121ull), .cmp_0 = ((NU64)1180591620717411ull)}
    , {
      .mul_0 = ((NU64)16502073556063831717ull), .cmp_0 = ((NU64)236118324143482ull)}
    , {
      .mul_0 = ((NU64)14368461155438497313ull), .cmp_0 = ((NU64)47223664828696ull)}
    , {
      .mul_0 = ((NU64)10252389860571520109ull), .cmp_0 = ((NU64)9444732965739ull)}
    , {
      .mul_0 = ((NU64)5739826786856214345ull), .cmp_0 = ((NU64)1888946593147ull)}
    , {
      .mul_0 = ((NU64)1147965357371242869ull), .cmp_0 = ((NU64)377789318629ull)}
    , {
      .mul_0 = ((NU64)3918941886216158897ull), .cmp_0 = ((NU64)75557863725ull)}
    , {
      .mul_0 = ((NU64)11851834821468962749ull), .cmp_0 = ((NU64)15111572745ull)}
    , {
      .mul_0 = ((NU64)6059715779035702873ull), .cmp_0 = ((NU64)3022314549ull)}
    , {
      .mul_0 = ((NU64)8590640785290961221ull), .cmp_0 = ((NU64)604462909ull)}
    , {
      .mul_0 = ((NU64)16475523416025833537ull), .cmp_0 = ((NU64)120892581ull)}
    , {
      .mul_0 = ((NU64)14363151127430897677ull), .cmp_0 = ((NU64)24178516ull)}
    , {
      .mul_0 = ((NU64)13940676669711910505ull), .cmp_0 = ((NU64)4835703ull)}
    , {
      .mul_0 = ((NU64)2788135333942382101ull), .cmp_0 = ((NU64)967140ull)}
    , {
      .mul_0 = ((NU64)15315022325756117713ull), .cmp_0 = ((NU64)193428ull)}
    , {
      .mul_0 = ((NU64)10441702094635044189ull), .cmp_0 = ((NU64)38685ull)}
    , {
      .mul_0 = ((NU64)5777689233668919161ull), .cmp_0 = ((NU64)7737ull)}
    , {
      .mul_0 = ((NU64)15912933105701425125ull), .cmp_0 = ((NU64)1547ull)}
    , {
      .mul_0 = ((NU64)3182586621140285025ull), .cmp_0 = ((NU64)309ull)}}}
;
__thread X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* exc_0_sysvq0asl;
NB8 X60QiniGuard_0_sysvq0asl;
static inline NI8 plusQpercentQ_0_sysvq0asl(NI8 x_134, NI8 y_91){
  NI8 result_2;
  result_2 = ((NI8)((NU8)(((NU8)x_134) + ((NU8)y_91))));
  return result_2;}
static inline NI16 plusQpercentQ_1_sysvq0asl(NI16 x_135, NI16 y_92){
  NI16 result_3;
  result_3 = ((NI16)((NU16)(((NU16)x_135) + ((NU16)y_92))));
  return result_3;}
static inline NI32 plusQpercentQ_2_sysvq0asl(NI32 x_136, NI32 y_93){
  NI32 result_4;
  result_4 = ((NI32)((NU32)(((NU32)x_136) + ((NU32)y_93))));
  return result_4;}
static inline NI64 plusQpercentQ_3_sysvq0asl(NI64 x_137, NI64 y_94){
  NI64 result_5;
  result_5 = ((NI64)((NU64)(((NU64)x_137) + ((NU64)y_94))));
  return result_5;}
static inline NI8 minusQpercentQ_0_sysvq0asl(NI8 x_138, NI8 y_95){
  NI8 result_6;
  result_6 = ((NI8)((NU8)(((NU8)x_138) - ((NU8)y_95))));
  return result_6;}
static inline NI16 minusQpercentQ_1_sysvq0asl(NI16 x_139, NI16 y_96){
  NI16 result_7;
  result_7 = ((NI16)((NU16)(((NU16)x_139) - ((NU16)y_96))));
  return result_7;}
static inline NI32 minusQpercentQ_2_sysvq0asl(NI32 x_140, NI32 y_97){
  NI32 result_8;
  result_8 = ((NI32)((NU32)(((NU32)x_140) - ((NU32)y_97))));
  return result_8;}
static inline NI64 minusQpercentQ_3_sysvq0asl(NI64 x_141, NI64 y_98){
  NI64 result_9;
  result_9 = ((NI64)((NU64)(((NU64)x_141) - ((NU64)y_98))));
  return result_9;}
static inline NI8 starQpercentQ_0_sysvq0asl(NI8 x_142, NI8 y_99){
  NI8 result_10;
  result_10 = ((NI8)((NU8)(((NU8)x_142) * ((NU8)y_99))));
  return result_10;}
static inline NI16 starQpercentQ_1_sysvq0asl(NI16 x_143, NI16 y_100){
  NI16 result_11;
  result_11 = ((NI16)((NU16)(((NU16)x_143) * ((NU16)y_100))));
  return result_11;}
static inline NI32 starQpercentQ_2_sysvq0asl(NI32 x_144, NI32 y_101){
  NI32 result_12;
  result_12 = ((NI32)((NU32)(((NU32)x_144) * ((NU32)y_101))));
  return result_12;}
static inline NI64 starQpercentQ_3_sysvq0asl(NI64 x_145, NI64 y_102){
  NI64 result_13;
  result_13 = ((NI64)((NU64)(((NU64)x_145) * ((NU64)y_102))));
  return result_13;}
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
NI64 fmtInner_0_sysvq0asl(NU64 x_263, X60Qt_0_IAarrayAcS8ZS20_sysvq0asl* buf_0){
  NI64 result_48;
  NI64 offset_1 = ((NI64)(((NI64)(((NI64)((NI64)IL64(19))) - ((NI64)((NI64)IL64(0))))) + IL64(1)));
  NU64 remain_0 = x_263;
  while  (NIM_TRUE) {
    if  ((!(IL64(4) <= offset_1))) {
      goto XC2QXB4Qcl_5;}
    ;
    XC2QXB4Qcz_6: ;
    if  ((!(((NU64)999ull) < remain_0))) {
      goto XC2QXB4Qcl_5;}
    ;
    XC2QXB4Qct_3: ;
    {
      offset_1 = ((NI64)(offset_1 - IL64(4)));
      NU64 quad_0 = ((NU64)(remain_0 % ((NU64)10000ull)));
      remain_0 = ((NU64)(remain_0 / ((NU64)10000ull)));
      NI64 pair1_0 = ((NI64)((NU64)(quad_0 / ((NU64)100ull))));
      NI64 pair2_0 = ((NI64)((NU64)(quad_0 % ((NU64)100ull))));
      (*buf_0).a[((NI)((NI64)(offset_1 + IL64(0))))] = DecimalPairs_0_sysvq0asl.a[((NI)((NI64)(((NI64)(pair1_0 * IL64(2))) + IL64(0))))];
      (*buf_0).a[((NI)((NI64)(offset_1 + IL64(1))))] = DecimalPairs_0_sysvq0asl.a[((NI)((NI64)(((NI64)(pair1_0 * IL64(2))) + IL64(1))))];
      (*buf_0).a[((NI)((NI64)(offset_1 + IL64(2))))] = DecimalPairs_0_sysvq0asl.a[((NI)((NI64)(((NI64)(pair2_0 * IL64(2))) + IL64(0))))];
      (*buf_0).a[((NI)((NI64)(offset_1 + IL64(3))))] = DecimalPairs_0_sysvq0asl.a[((NI)((NI64)(((NI64)(pair2_0 * IL64(2))) + IL64(1))))];}
    goto XC2QXB4Qce_4;
    XC2QXB4Qcl_5: ;
    {
      goto XC2QXB4Qlx_1;}
    XC2QXB4Qce_4: ;}
  XC2QXB4Qlx_1: ;
  if  ((!(IL64(2) <= offset_1))) {
    goto XC2QXB4Qce_8;}
  ;
  XC2QXB4Qcz_9: ;
  if  ((!(((NU64)9ull) < remain_0))) {
    goto XC2QXB4Qce_8;}
  ;
  XC2QXB4Qct_7: ;
  {
    offset_1 = ((NI64)(offset_1 - IL64(2)));
    NI64 pair_0 = ((NI64)((NU64)(remain_0 % ((NU64)100ull))));
    remain_0 = ((NU64)(remain_0 / ((NU64)100ull)));
    (*buf_0).a[((NI)((NI64)(offset_1 + IL64(0))))] = DecimalPairs_0_sysvq0asl.a[((NI)((NI64)(((NI64)(pair_0 * IL64(2))) + IL64(0))))];
    (*buf_0).a[((NI)((NI64)(offset_1 + IL64(1))))] = DecimalPairs_0_sysvq0asl.a[((NI)((NI64)(((NI64)(pair_0 * IL64(2))) + IL64(1))))];}
  XC2QXB4Qce_8: ;
  if  ((!(IL64(1) <= offset_1))) {
    goto XC2QXB4Qce_11;}
  ;
  XC2QXB4Qcz_12: ;
  if  ((!(remain_0 == ((NU64)0ull)))) {
    goto XC2QXB4Qct_10;}
  ;
  XC2QXB4Qcz_13: ;
  if  ((!(x_263 == ((NU64)0ull)))) {
    goto XC2QXB4Qce_11;}
  ;
  XC2QXB4Qct_10: ;
  {
    offset_1 = ((NI64)(offset_1 - IL64(1)));
    NI64 last_7 = ((NI64)((NU64)(remain_0 & ((NU64)15ull))));
    (*buf_0).a[((NI)offset_1)] = DecimalPairs_0_sysvq0asl.a[((NI)((NI64)(((NI64)(last_7 * IL64(2))) + IL64(1))))];}
  XC2QXB4Qce_11: ;
  result_48 = offset_1;
  return result_48;}
void addInt_0_sysvq0asl(string_0_sysvq0asl* s_0, NI64 x_266){
  NumBuffer_0_sysvq0asl buf_10;
  openArray_0_Ijk0jkw1_decf3yauh1 X60Qx_15;
  {
    {
      NU64 X60QxX60Qh_10;
      if  (x_266 < IL64(0)) {
        {
          X60QxX60Qh_10 = ((NU64)(((NU64)0ull) - ((NU64)x_266)));}}
      else {
        {
          X60QxX60Qh_10 = ((NU64)x_266);}}
      ;
      NU64 magnitudeX60Qh_11 = X60QxX60Qh_10;
      NI64 offsetX60Qh_12 = fmtInner_0_sysvq0asl(magnitudeX60Qh_11, (&(*(&buf_10)).buf_0));
      if  ((!(x_266 < IL64(0)))) {
        goto XC2QXB4QceX60Qh_15;}
      ;
      XC2QXB4QczX60Qh_13: ;
      if  ((!(IL64(1) <= offsetX60Qh_12))) {
        goto XC2QXB4QceX60Qh_15;}
      ;
      XC2QXB4QctX60Qh_14: ;
      {
        offsetX60Qh_12 = ((NI64)(offsetX60Qh_12 - IL64(1)));
        (*(&buf_10)).buf_0.a[((NI)offsetX60Qh_12)] = (NC8)'-';}
      XC2QXB4QceX60Qh_15: ;
      openArray_0_Ijk0jkw1_decf3yauh1 X60QxX60Qh_16;
      {
        {
          if  (((NI64)(((NI64)(((NI64)((NI64)IL64(19))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
            {
              X60QxX60Qh_16 = (openArray_0_Ijk0jkw1_decf3yauh1){
                .a_0 = NIM_NIL, .len_0 = IL64(0)}
              ;}}
          else {
            {
              X60QxX60Qh_16 = (openArray_0_Ijk0jkw1_decf3yauh1){
                .a_0 = ((NC8*)(&(*(&(*(&buf_10)).buf_0)))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(19))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
              ;}}
          ;
          returnLabelX60Qh_20: ;}}
      X60Qx_15 = toOpenArray_4_Ijjbanx1_party5a2l1(X60QxX60Qh_16, offsetX60Qh_12, ((NI64)(((NI64)(((NI64)(((NI64)((NI64)IL64(19))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) - IL64(1))));
      returnLabelX60Qh_17: ;}}
  {
    {
      if  (IL64(0) < X60Qx_15.len_0) {
        {
          NI64 startX60Qh_23;
          {
            string_0_sysvq0asl sX60Qh_27 = (*s_0);
            {
              {
                {
                  startX60Qh_23 = ((NI64)((NU64)(sX60Qh_27.bytes_0 & 255ull)));
                  returnLabelX60Qh_32: ;}}
              if  (((NI64)IL64(14)) < startX60Qh_23) {
                {
                  startX60Qh_23 = (*sX60Qh_27.more_0).fullLen_0;}}
              ;
              returnLabelX60Qh_29: ;}}
          NC8* pX60Qh_24;
          {
            NI64 newLenX60Qh_34 = ((NI64)(startX60Qh_23 + X60Qx_15.len_0));
            {
              NI64 slX60Qh_37;
              {
                {
                  slX60Qh_37 = ((NI64)((NU64)((*s_0).bytes_0 & 255ull)));
                  returnLabelX60Qh_45: ;}}
              if  ((!(newLenX60Qh_34 <= ((NI64)IL64(14))))) {
                goto XC2QXB4QclX60Qh_40;}
              ;
              XC2QXB4QczX60Qh_38: ;
              if  ((!(slX60Qh_37 <= ((NI64)IL64(14))))) {
                goto XC2QXB4QclX60Qh_40;}
              ;
              XC2QXB4QctX60Qh_39: ;
              {
                if  ((!(newLenX60Qh_34 == slX60Qh_37))) {
                  {
                    (*((NU8*)(&(*s_0).bytes_0))) = ((NU8)newLenX60Qh_34);}}
                ;
                pX60Qh_24 = ((NC8*)((NU64)(((NU64)((NC8*)((NU64)(((NU64)(&(*s_0).bytes_0)) + 1ull)))) + ((NU64)startX60Qh_23))));}
              goto XC2QXB4QceX60Qh_41;
              XC2QXB4QclX60Qh_40: ;
              {
                pX60Qh_24 = beginStoreLong_0_sysvq0asl(s_0, slX60Qh_37, newLenX60Qh_34, startX60Qh_23);}
              XC2QXB4QceX60Qh_41: ;
              returnLabelX60Qh_42: ;}}
          if  ((!(pX60Qh_24 == NIM_NIL))) {
            {
              NC8* X60QxX60Qh_25;
              {
                {
                  X60QxX60Qh_25 = (&X60Qx_15.a_0[IL64(0)]);
                  returnLabelX60Qh_49: ;}}
              {
                void* destX60Qh_50 = ((void*)pX60Qh_24);
                void* srcX60Qh_51 = ((void*)(&(*X60QxX60Qh_25)));
                NI64 sizeX60Qh_52 = X60Qx_15.len_0;
                {
                  memcpy(destX60Qh_50, srcX60Qh_51, ((size_t)sizeX60Qh_52));
                  returnLabelX60Qh_53: ;}}
              if  (startX60Qh_23 < ((NI64)IL64(7))) {
                {
                  {
                    {
                      NI64 X60QxX60Qh_55;
                      {
                        {
                          X60QxX60Qh_55 = ((NI64)((NU64)((*s_0).bytes_0 & 255ull)));
                          returnLabelX60Qh_59: ;}}
                      if  (((NI64)IL64(14)) < X60QxX60Qh_55) {
                        {
                          {
                            void* destX60Qh_60 = ((void*)((NC8*)((NU64)(((NU64)(&(*s_0).bytes_0)) + 1ull))));
                            void* srcX60Qh_61 = ((void*)(&(*(*s_0).more_0).data_0[IL64(0)]));
                            {
                              memcpy(destX60Qh_60, srcX60Qh_61, ((size_t)((NI64)IL64(7))));
                              returnLabelX60Qh_63: ;}}}}
                      ;
                      returnLabelX60Qh_56: ;}}}}
              ;}}
          ;}}
      ;
      returnLabelX60Qh_26: ;}}}
void addInt_1_sysvq0asl(string_0_sysvq0asl* s_1, NU64 x_267){
  NumBuffer_0_sysvq0asl buf_11;
  openArray_0_Ijk0jkw1_decf3yauh1 X60Qx_16;
  {
    {
      NI64 offsetX60Qh_67 = fmtInner_0_sysvq0asl(x_267, (&(*(&buf_11)).buf_0));
      openArray_0_Ijk0jkw1_decf3yauh1 X60QxX60Qh_68;
      {
        {
          if  (((NI64)(((NI64)(((NI64)((NI64)IL64(19))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
            {
              X60QxX60Qh_68 = (openArray_0_Ijk0jkw1_decf3yauh1){
                .a_0 = NIM_NIL, .len_0 = IL64(0)}
              ;}}
          else {
            {
              X60QxX60Qh_68 = (openArray_0_Ijk0jkw1_decf3yauh1){
                .a_0 = ((NC8*)(&(*(&(*(&buf_11)).buf_0)))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(19))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
              ;}}
          ;
          returnLabelX60Qh_72: ;}}
      X60Qx_16 = toOpenArray_4_Ijjbanx1_party5a2l1(X60QxX60Qh_68, offsetX60Qh_67, ((NI64)(((NI64)(((NI64)(((NI64)((NI64)IL64(19))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) - IL64(1))));
      returnLabelX60Qh_69: ;}}
  {
    {
      if  (IL64(0) < X60Qx_16.len_0) {
        {
          NI64 startX60Qh_75;
          {
            string_0_sysvq0asl sX60Qh_79 = (*s_1);
            {
              {
                {
                  startX60Qh_75 = ((NI64)((NU64)(sX60Qh_79.bytes_0 & 255ull)));
                  returnLabelX60Qh_84: ;}}
              if  (((NI64)IL64(14)) < startX60Qh_75) {
                {
                  startX60Qh_75 = (*sX60Qh_79.more_0).fullLen_0;}}
              ;
              returnLabelX60Qh_81: ;}}
          NC8* pX60Qh_76;
          {
            NI64 newLenX60Qh_86 = ((NI64)(startX60Qh_75 + X60Qx_16.len_0));
            {
              NI64 slX60Qh_89;
              {
                {
                  slX60Qh_89 = ((NI64)((NU64)((*s_1).bytes_0 & 255ull)));
                  returnLabelX60Qh_97: ;}}
              if  ((!(newLenX60Qh_86 <= ((NI64)IL64(14))))) {
                goto XC2QXB4QclX60Qh_92;}
              ;
              XC2QXB4QczX60Qh_90: ;
              if  ((!(slX60Qh_89 <= ((NI64)IL64(14))))) {
                goto XC2QXB4QclX60Qh_92;}
              ;
              XC2QXB4QctX60Qh_91: ;
              {
                if  ((!(newLenX60Qh_86 == slX60Qh_89))) {
                  {
                    (*((NU8*)(&(*s_1).bytes_0))) = ((NU8)newLenX60Qh_86);}}
                ;
                pX60Qh_76 = ((NC8*)((NU64)(((NU64)((NC8*)((NU64)(((NU64)(&(*s_1).bytes_0)) + 1ull)))) + ((NU64)startX60Qh_75))));}
              goto XC2QXB4QceX60Qh_93;
              XC2QXB4QclX60Qh_92: ;
              {
                pX60Qh_76 = beginStoreLong_0_sysvq0asl(s_1, slX60Qh_89, newLenX60Qh_86, startX60Qh_75);}
              XC2QXB4QceX60Qh_93: ;
              returnLabelX60Qh_94: ;}}
          if  ((!(pX60Qh_76 == NIM_NIL))) {
            {
              NC8* X60QxX60Qh_77;
              {
                {
                  X60QxX60Qh_77 = (&X60Qx_16.a_0[IL64(0)]);
                  returnLabelX60Qh_101: ;}}
              {
                void* destX60Qh_102 = ((void*)pX60Qh_76);
                void* srcX60Qh_103 = ((void*)(&(*X60QxX60Qh_77)));
                NI64 sizeX60Qh_104 = X60Qx_16.len_0;
                {
                  memcpy(destX60Qh_102, srcX60Qh_103, ((size_t)sizeX60Qh_104));
                  returnLabelX60Qh_105: ;}}
              if  (startX60Qh_75 < ((NI64)IL64(7))) {
                {
                  {
                    {
                      NI64 X60QxX60Qh_107;
                      {
                        {
                          X60QxX60Qh_107 = ((NI64)((NU64)((*s_1).bytes_0 & 255ull)));
                          returnLabelX60Qh_111: ;}}
                      if  (((NI64)IL64(14)) < X60QxX60Qh_107) {
                        {
                          {
                            void* destX60Qh_112 = ((void*)((NC8*)((NU64)(((NU64)(&(*s_1).bytes_0)) + 1ull))));
                            void* srcX60Qh_113 = ((void*)(&(*(*s_1).more_0).data_0[IL64(0)]));
                            {
                              memcpy(destX60Qh_112, srcX60Qh_113, ((size_t)((NI64)IL64(7))));
                              returnLabelX60Qh_115: ;}}}}
                      ;
                      returnLabelX60Qh_108: ;}}}}
              ;}}
          ;}}
      ;
      returnLabelX60Qh_78: ;}}}
N_NIMCALL(void, nimNoopFlush_0_sysvq0asl)(void){
  }
static inline void setExitFlush_0_sysvq0asl(X60Qt_0_ISEAnimcallZAfalseZAR11_sysvq0asl p_0){
  gExitFlush_0_sysvq0asl = p_0;}
void nimFlushStdStreams(void){
  {
    {
      X60Qt_0_ISEAnimcallZAfalseZAR11_sysvq0asl pX60Qh_154 = gExitProc_0_sysvq0asl;
      gExitProc_0_sysvq0asl = NIM_NIL;
      if  ((!(pX60Qh_154 == NIM_NIL))) {
        {
          NI64 resX60Qh_155 = programResult_0_sysvq0asl;
          pX60Qh_154();
          programResult_0_sysvq0asl = resX60Qh_155;}}
      ;
      returnLabelX60Qh_156: ;}}
  gExitFlush_0_sysvq0asl();}
void __attribute__((noreturn)) cExit_0_sysvq0asl(NI64 code_1){
  {
    {
      X60Qt_0_ISEAnimcallZAfalseZAR11_sysvq0asl pX60Qh_157 = gExitProc_0_sysvq0asl;
      gExitProc_0_sysvq0asl = NIM_NIL;
      if  ((!(pX60Qh_157 == NIM_NIL))) {
        {
          NI64 resX60Qh_158 = programResult_0_sysvq0asl;
          pX60Qh_157();
          programResult_0_sysvq0asl = resX60Qh_158;}}
      ;
      returnLabelX60Qh_159: ;}}
  gExitFlush_0_sysvq0asl();
  cExitSys_0_sysvq0asl(((NI32)code_1));}
void __attribute__((noreturn)) cAbort_0_sysvq0asl(void){
  gExitFlush_0_sysvq0asl();
  int X60Qx_22 = cGetpid_0_sysvq0asl();
  int X60Qx_23 = cKill_0_sysvq0asl(X60Qx_22, ((NI32)IL64(6)));
  cExitSys_0_sysvq0asl(((NI32)IL64(127)));}
static inline void copyMem_0_sysvq0asl(void* dest_8, void* src_5, NI64 size_6){
  memcpy(dest_8, src_5, ((size_t)size_6));}
static inline NI64 cmpMem_0_sysvq0asl(void* a_9, void* b_10, NI64 size_8){
  NI64 result_63;
  int X60Qx_24 = memcmp(a_9, b_10, ((size_t)size_8));
  result_63 = ((NI64)X60Qx_24);
  return result_63;}
static inline void zeroMem_0_sysvq0asl(void* dest_10, NI64 size_9){
  memset(dest_10, ((int)IL64(0)), ((size_t)size_9));}
N_NOINLINE void __attribute__((noreturn)) raiseOutOfMem_0_sysvq0asl(void){
  writeErr_0_sysvq0asl((string_0_sysvq0asl){
    .bytes_0 = 2334675642021670910ull, .more_0 = (&strlit_0_I8405032652499924075_sysvq0asl)}
  );
  cAbort_0_sysvq0asl();}
static inline NI64 roundup_0_sysvq0asl(NI64 x_334, NI64 v_0){
  NI64 result_65;
  result_65 = ((NI64)(((NI64)(x_334 + ((NI64)(v_0 - IL64(1))))) & ((NI64) ~ ((NI64)(v_0 - IL64(1))))));
  return result_65;}
static inline void* osAllocPages_0_sysvq0asl(NI64 size_10){
  void* result_66;
  result_66 = mmap_0_sysvq0asl(NIM_NIL, ((size_t)size_10), ((int)((NI64)(((NI64)IL64(1)) | ((NI64)IL64(2))))), ((int)((NI64)(((NI64)(((NI64)IL64(32)) | ((NI64)IL64(2)))) | ((NI64)IL64(0))))), ((int)IL64(-1)), IL64(0));
  {
    if  (result_66 == NIM_NIL) {
      {
        goto X60QL_26;}}
    ;
    {
      if  ((!(result_66 == ((void*)IL64(-1))))) {
        {
          goto X60QL_25;}}
      ;}
    X60QL_26: ;
    raiseOutOfMem_0_sysvq0asl();}
  X60QL_25: ;
  return result_66;}
static inline void setBit_0_sysvq0asl(NI64 nr_0, NU32* dest_11){
  (*dest_11) = ((NU32)((*dest_11) | ((NU32)(((NU32)1ull) << ((NI64)(nr_0 & IL64(31)))))));}
static inline void clearBit_0_sysvq0asl(NI64 nr_1, NU32* dest_12){
  (*dest_12) = ((NU32)((*dest_12) & ((NU32) ~ ((NU32)(((NU32)1ull) << ((NI64)(nr_1 & IL64(31))))))));}
static inline void mappingSearch_0_sysvq0asl(NI64* r_0, NI64* fl_0, NI64* sl_0){
  NI64 X60Qx_33;
  {
    NU32 xX60Qh_187 = ((NU32)(*r_0));
    {
      NI64 X60QxX60Qh_189;
      if  (xX60Qh_187 <= ((NU32)65535ull)) {
        {
          NI64 X60QxX60Qh_190;
          if  (xX60Qh_187 <= ((NU32)IL64(255))) {
            {
              X60QxX60Qh_190 = IL64(0);}}
          else {
            {
              X60QxX60Qh_190 = IL64(8);}}
          ;
          X60QxX60Qh_189 = X60QxX60Qh_190;}}
      else {
        {
          NI64 X60QxX60Qh_191;
          if  (xX60Qh_187 <= ((NU32)16777215ull)) {
            {
              X60QxX60Qh_191 = IL64(16);}}
          else {
            {
              X60QxX60Qh_191 = IL64(24);}}
          ;
          X60QxX60Qh_189 = X60QxX60Qh_191;}}
      ;
      NI64 aX60Qh_192 = X60QxX60Qh_189;
      X60Qx_33 = ((NI64)(((NI64)fsLookupTable_0_sysvq0asl.a[((NU)((NU8)((NU32)(xX60Qh_187 >> aX60Qh_192))))]) + aX60Qh_192));
      returnLabelX60Qh_193: ;}}
  NI64 X60Qx_34;
  {
    NI64 xX60Qh_194 = ((NI64)(IL64(1) << ((NI64)(X60Qx_33 - ((NI64)IL64(5))))));
    {
      X60Qx_34 = ((NI64)(((NI64)(xX60Qh_194 + ((NI64)(((NI64)IL64(4096)) - IL64(1))))) & ((NI64) ~ ((NI64)(((NI64)IL64(4096)) - IL64(1))))));
      returnLabelX60Qh_197: ;}}
  NI64 t_3 = ((NI64)(X60Qx_34 - IL64(1)));
  (*r_0) = ((NI64)((*r_0) + t_3));
  (*r_0) = ((NI64)((*r_0) & ((NI64) ~ t_3)));
  NI64 X60Qx_35;
  {
    {
      if  ((*r_0) <= ((NI64)IL64(1056964608))) {
        {
          X60Qx_35 = (*r_0);}}
      else {
        {
          X60Qx_35 = ((NI64)IL64(1056964608));}}
      ;
      returnLabelX60Qh_202: ;}}
  (*r_0) = ((NI64)X60Qx_35);
  NI64 f_3;
  {
    NU32 xX60Qh_203 = ((NU32)(*r_0));
    {
      NI64 X60QxX60Qh_205;
      if  (xX60Qh_203 <= ((NU32)65535ull)) {
        {
          NI64 X60QxX60Qh_206;
          if  (xX60Qh_203 <= ((NU32)IL64(255))) {
            {
              X60QxX60Qh_206 = IL64(0);}}
          else {
            {
              X60QxX60Qh_206 = IL64(8);}}
          ;
          X60QxX60Qh_205 = X60QxX60Qh_206;}}
      else {
        {
          NI64 X60QxX60Qh_207;
          if  (xX60Qh_203 <= ((NU32)16777215ull)) {
            {
              X60QxX60Qh_207 = IL64(16);}}
          else {
            {
              X60QxX60Qh_207 = IL64(24);}}
          ;
          X60QxX60Qh_205 = X60QxX60Qh_207;}}
      ;
      NI64 aX60Qh_208 = X60QxX60Qh_205;
      f_3 = ((NI64)(((NI64)fsLookupTable_0_sysvq0asl.a[((NU)((NU8)((NU32)(xX60Qh_203 >> aX60Qh_208))))]) + aX60Qh_208));
      returnLabelX60Qh_209: ;}}
  NI64 s_109 = ((NI64)(((NI64)(((NI64)(*r_0)) >> ((NU64)((NI64)(f_3 - ((NI64)IL64(5))))))) - ((NI64)IL64(32))));
  (*fl_0) = ((NI64)(f_3 - ((NI64)IL64(6))));
  (*sl_0) = s_109;}
static inline X60Qt_0_IAtupleArangetypeAiS64ZS0S23ZAR6AiS64ZS0S31_sysvq0asl mappingInsert_0_sysvq0asl(NI64 r_1){
  X60Qt_0_IAtupleArangetypeAiS64ZS0S23ZAR6AiS64ZS0S31_sysvq0asl result_74;
  NI64 f_4;
  {
    NU32 xX60Qh_210 = ((NU32)r_1);
    {
      NI64 X60QxX60Qh_212;
      if  (xX60Qh_210 <= ((NU32)65535ull)) {
        {
          NI64 X60QxX60Qh_213;
          if  (xX60Qh_210 <= ((NU32)IL64(255))) {
            {
              X60QxX60Qh_213 = IL64(0);}}
          else {
            {
              X60QxX60Qh_213 = IL64(8);}}
          ;
          X60QxX60Qh_212 = X60QxX60Qh_213;}}
      else {
        {
          NI64 X60QxX60Qh_214;
          if  (xX60Qh_210 <= ((NU32)16777215ull)) {
            {
              X60QxX60Qh_214 = IL64(16);}}
          else {
            {
              X60QxX60Qh_214 = IL64(24);}}
          ;
          X60QxX60Qh_212 = X60QxX60Qh_214;}}
      ;
      NI64 aX60Qh_215 = X60QxX60Qh_212;
      f_4 = ((NI64)(((NI64)fsLookupTable_0_sysvq0asl.a[((NU)((NU8)((NU32)(xX60Qh_210 >> aX60Qh_215))))]) + aX60Qh_215));
      returnLabelX60Qh_216: ;}}
  NI64 s_110 = ((NI64)(((NI64)(((NI64)r_1) >> ((NU64)((NI64)(f_4 - ((NI64)IL64(5))))))) - ((NI64)IL64(32))));
  result_74 = (X60Qt_0_IAtupleArangetypeAiS64ZS0S23ZAR6AiS64ZS0S31_sysvq0asl){
    .fld_0 = ((NI64)((NI64)(f_4 - ((NI64)IL64(6))))), .fld_1 = ((NI64)s_110)}
  ;
  return result_74;}
static inline BigChunk_0_sysvq0asl* findSuitableBlock_0_sysvq0asl(MemRegion_0_sysvq0asl* a_11, NI64* fl_1, NI64* sl_1){
  BigChunk_0_sysvq0asl* result_75;
  NU32 tmp_2 = ((NU32)((*a_11).slBitmap_0.a[((NI)(*fl_1))] & ((NU32)(((NU32) ~ ((NU32)0ull)) << ((NI64)(*sl_1))))));
  result_75 = NIM_NIL;
  if  ((!(tmp_2 == ((NU32)IL64(0))))) {
    {
      NI64 s_111;
      {
        {
          {
            NU32 xX60Qh_220 = ((NU32)(tmp_2 & ((NU32)(((NU32) ~ tmp_2) + ((NU32)IL64(1))))));
            {
              NI64 X60QxX60Qh_222;
              if  (xX60Qh_220 <= ((NU32)65535ull)) {
                {
                  NI64 X60QxX60Qh_223;
                  if  (xX60Qh_220 <= ((NU32)IL64(255))) {
                    {
                      X60QxX60Qh_223 = IL64(0);}}
                  else {
                    {
                      X60QxX60Qh_223 = IL64(8);}}
                  ;
                  X60QxX60Qh_222 = X60QxX60Qh_223;}}
              else {
                {
                  NI64 X60QxX60Qh_224;
                  if  (xX60Qh_220 <= ((NU32)16777215ull)) {
                    {
                      X60QxX60Qh_224 = IL64(16);}}
                  else {
                    {
                      X60QxX60Qh_224 = IL64(24);}}
                  ;
                  X60QxX60Qh_222 = X60QxX60Qh_224;}}
              ;
              NI64 aX60Qh_225 = X60QxX60Qh_222;
              s_111 = ((NI64)(((NI64)fsLookupTable_0_sysvq0asl.a[((NU)((NU8)((NU32)(xX60Qh_220 >> aX60Qh_225))))]) + aX60Qh_225));
              returnLabelX60Qh_226: ;}}
          returnLabelX60Qh_219: ;}}
      (*sl_1) = s_111;
      result_75 = (*a_11).matrix_0.a[((NI)(*fl_1))].a[((NI)(*sl_1))];}}
  else {
    {
      NI64 f_5;
      {
        NU32 xX60Qh_227 = ((NU32)((*a_11).flBitmap_0 & ((NU32)(((NU32) ~ ((NU32)0ull)) << ((NI64)(((NI64)(*fl_1)) + IL64(1)))))));
        {
          {
            NU32 xX60Qh_230 = ((NU32)(xX60Qh_227 & ((NU32)(((NU32) ~ xX60Qh_227) + ((NU32)IL64(1))))));
            {
              NI64 X60QxX60Qh_232;
              if  (xX60Qh_230 <= ((NU32)65535ull)) {
                {
                  NI64 X60QxX60Qh_233;
                  if  (xX60Qh_230 <= ((NU32)IL64(255))) {
                    {
                      X60QxX60Qh_233 = IL64(0);}}
                  else {
                    {
                      X60QxX60Qh_233 = IL64(8);}}
                  ;
                  X60QxX60Qh_232 = X60QxX60Qh_233;}}
              else {
                {
                  NI64 X60QxX60Qh_234;
                  if  (xX60Qh_230 <= ((NU32)16777215ull)) {
                    {
                      X60QxX60Qh_234 = IL64(16);}}
                  else {
                    {
                      X60QxX60Qh_234 = IL64(24);}}
                  ;
                  X60QxX60Qh_232 = X60QxX60Qh_234;}}
              ;
              NI64 aX60Qh_235 = X60QxX60Qh_232;
              f_5 = ((NI64)(((NI64)fsLookupTable_0_sysvq0asl.a[((NU)((NU8)((NU32)(xX60Qh_230 >> aX60Qh_235))))]) + aX60Qh_235));
              returnLabelX60Qh_236: ;}}
          returnLabelX60Qh_229: ;}}
      if  (IL64(0) < f_5) {
        {
          (*fl_1) = f_5;
          NI64 s_112;
          {
            NU32 xX60Qh_237 = (*a_11).slBitmap_0.a[((NI)(*fl_1))];
            {
              {
                NU32 xX60Qh_240 = ((NU32)(xX60Qh_237 & ((NU32)(((NU32) ~ xX60Qh_237) + ((NU32)IL64(1))))));
                {
                  NI64 X60QxX60Qh_242;
                  if  (xX60Qh_240 <= ((NU32)65535ull)) {
                    {
                      NI64 X60QxX60Qh_243;
                      if  (xX60Qh_240 <= ((NU32)IL64(255))) {
                        {
                          X60QxX60Qh_243 = IL64(0);}}
                      else {
                        {
                          X60QxX60Qh_243 = IL64(8);}}
                      ;
                      X60QxX60Qh_242 = X60QxX60Qh_243;}}
                  else {
                    {
                      NI64 X60QxX60Qh_244;
                      if  (xX60Qh_240 <= ((NU32)16777215ull)) {
                        {
                          X60QxX60Qh_244 = IL64(16);}}
                      else {
                        {
                          X60QxX60Qh_244 = IL64(24);}}
                      ;
                      X60QxX60Qh_242 = X60QxX60Qh_244;}}
                  ;
                  NI64 aX60Qh_245 = X60QxX60Qh_242;
                  s_112 = ((NI64)(((NI64)fsLookupTable_0_sysvq0asl.a[((NU)((NU8)((NU32)(xX60Qh_240 >> aX60Qh_245))))]) + aX60Qh_245));
                  returnLabelX60Qh_246: ;}}
              returnLabelX60Qh_239: ;}}
          (*sl_1) = s_112;
          result_75 = (*a_11).matrix_0.a[((NI)(*fl_1))].a[((NI)(*sl_1))];}}
      ;}}
  ;
  return result_75;}
void removeChunkFromMatrix_0_sysvq0asl(MemRegion_0_sysvq0asl* a_12, BigChunk_0_sysvq0asl* b_11){
  X60Qt_0_IAtupleArangetypeAiS64ZS0S23ZAR6AiS64ZS0S31_sysvq0asl X60Qtmptup_1 = mappingInsert_0_sysvq0asl((*b_11).Q.size_0);
  NI64 fl_4 = X60Qtmptup_1.fld_0;
  NI64 sl_7 = X60Qtmptup_1.fld_1;
  if  ((!((*b_11).next_0 == NIM_NIL))) {
    {
      (*(*b_11).next_0).prev_0 = (*b_11).prev_0;}}
  ;
  if  ((!((*b_11).prev_0 == NIM_NIL))) {
    {
      (*(*b_11).prev_0).next_0 = (*b_11).next_0;}}
  ;
  if  ((*a_12).matrix_0.a[((NI)fl_4)].a[((NI)sl_7)] == b_11) {
    {
      (*a_12).matrix_0.a[((NI)fl_4)].a[((NI)sl_7)] = (*b_11).next_0;
      if  ((*a_12).matrix_0.a[((NI)fl_4)].a[((NI)sl_7)] == NIM_NIL) {
        {
          clearBit_0_sysvq0asl(sl_7, (&(*a_12).slBitmap_0.a[((NI)fl_4)]));
          if  ((*a_12).slBitmap_0.a[((NI)fl_4)] == ((NU32)0ull)) {
            {
              clearBit_0_sysvq0asl(fl_4, (&(*a_12).flBitmap_0));}}
          ;}}
      ;}}
  ;
  (*b_11).prev_0 = NIM_NIL;
  (*b_11).next_0 = NIM_NIL;}
void removeChunkFromMatrix2_0_sysvq0asl(MemRegion_0_sysvq0asl* a_13, BigChunk_0_sysvq0asl* b_12, NI64 fl_3, NI64 sl_3){
  (*a_13).matrix_0.a[((NI)fl_3)].a[((NI)sl_3)] = (*b_12).next_0;
  if  ((!((*a_13).matrix_0.a[((NI)fl_3)].a[((NI)sl_3)] == NIM_NIL))) {
    {
      (*(*a_13).matrix_0.a[((NI)fl_3)].a[((NI)sl_3)]).prev_0 = NIM_NIL;}}
  else {
    {
      {
        NU32* destX60Qh_248 = (&(*a_13).slBitmap_0.a[((NI)fl_3)]);
        {
          (*destX60Qh_248) = ((NU32)((*destX60Qh_248) & ((NU32) ~ ((NU32)(((NU32)1ull) << ((NI64)(sl_3 & IL64(31))))))));
          returnLabelX60Qh_249: ;}}
      if  ((*a_13).slBitmap_0.a[((NI)fl_3)] == ((NU32)0ull)) {
        {
          {
            NU32* destX60Qh_251 = (&(*a_13).flBitmap_0);
            {
              (*destX60Qh_251) = ((NU32)((*destX60Qh_251) & ((NU32) ~ ((NU32)(((NU32)1ull) << ((NI64)(fl_3 & IL64(31))))))));
              returnLabelX60Qh_252: ;}}}}
      ;}}
  ;
  (*b_12).prev_0 = NIM_NIL;
  (*b_12).next_0 = NIM_NIL;}
void addChunkToMatrix_0_sysvq0asl(MemRegion_0_sysvq0asl* a_14, BigChunk_0_sysvq0asl* b_13){
  X60Qt_0_IAtupleArangetypeAiS64ZS0S23ZAR6AiS64ZS0S31_sysvq0asl X60Qtmptup_2 = mappingInsert_0_sysvq0asl((*b_13).Q.size_0);
  NI64 fl_5 = X60Qtmptup_2.fld_0;
  NI64 sl_8 = X60Qtmptup_2.fld_1;
  (*b_13).prev_0 = NIM_NIL;
  (*b_13).next_0 = (*a_14).matrix_0.a[((NI)fl_5)].a[((NI)sl_8)];
  if  ((!((*a_14).matrix_0.a[((NI)fl_5)].a[((NI)sl_8)] == NIM_NIL))) {
    {
      (*(*a_14).matrix_0.a[((NI)fl_5)].a[((NI)sl_8)]).prev_0 = b_13;}}
  ;
  (*a_14).matrix_0.a[((NI)fl_5)].a[((NI)sl_8)] = b_13;
  setBit_0_sysvq0asl(sl_8, (&(*a_14).slBitmap_0.a[((NI)fl_5)]));
  setBit_0_sysvq0asl(fl_5, (&(*a_14).flBitmap_0));}
static inline void incCurrMem_0_sysvq0asl(MemRegion_0_sysvq0asl* a_15, NI64 bytes_0){
  NI64* X60Qdesugar_0 = (&(*a_15).currMem_0);
  (*X60Qdesugar_0) = ((NI64)((*X60Qdesugar_0) + bytes_0));}
void* allocPages_0_sysvq0asl(MemRegion_0_sysvq0asl* a_18, NI64 size_18){
  void* result_77;
  {
    {
      result_77 = mmap_0_sysvq0asl(NIM_NIL, ((size_t)size_18), ((int)((NI64)(((NI64)IL64(1)) | ((NI64)IL64(2))))), ((int)((NI64)(((NI64)(((NI64)IL64(32)) | ((NI64)IL64(2)))) | ((NI64)IL64(0))))), ((int)IL64(-1)), IL64(0));
      {
        if  (result_77 == NIM_NIL) {
          {
            goto X60QLX60Qh_265;}}
        ;
        {
          if  ((!(result_77 == ((void*)IL64(-1))))) {
            {
              goto X60QLX60Qh_266;}}
          ;}
        X60QLX60Qh_265: ;
        raiseOutOfMem_0_sysvq0asl();}
      X60QLX60Qh_266: ;
      returnLabelX60Qh_267: ;}}
  return result_77;}
void* tryAllocPages_0_sysvq0asl(MemRegion_0_sysvq0asl* a_19, NI64 size_19){
  void* result_78;
  {
    {
      result_78 = mmap_0_sysvq0asl(NIM_NIL, ((size_t)size_19), ((int)((NI64)(((NI64)IL64(1)) | ((NI64)IL64(2))))), ((int)((NI64)(((NI64)(((NI64)IL64(32)) | ((NI64)IL64(2)))) | ((NI64)IL64(0))))), ((int)IL64(-1)), IL64(0));
      if  (result_78 == ((void*)IL64(-1))) {
        {
          result_78 = NIM_NIL;}}
      ;
      returnLabelX60Qh_270: ;}}
  return result_78;}
void* llAlloc_0_sysvq0asl(MemRegion_0_sysvq0asl* a_20, NI64 size_20){
  void* result_79;
  if  ((*a_20).llmem_0 == NIM_NIL) {
    goto XC2QXB4Qct_1;}
  ;
  XC2QXB4Qcz_3: ;
  if  ((!((*(*a_20).llmem_0).size_0 < size_20))) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qct_1: ;
  {
    LLChunk_0_sysvq0asl* old_1 = (*a_20).llmem_0;
    void* X60Qx_37 = allocPages_0_sysvq0asl(a_20, ((NI64)IL64(4096)));
    (*a_20).llmem_0 = ((LLChunk_0_sysvq0asl*)X60Qx_37);
    incCurrMem_0_sysvq0asl(a_20, ((NI64)IL64(4096)));
    (*(*a_20).llmem_0).size_0 = ((NI64)(((NI64)IL64(4096)) - sizeof(LLChunk_0_sysvq0asl)));
    (*(*a_20).llmem_0).acc_0 = sizeof(LLChunk_0_sysvq0asl);
    (*(*a_20).llmem_0).next_0 = old_1;}
  XC2QXB4Qce_2: ;
  result_79 = ((void*)((NI64)(((NI64)(*a_20).llmem_0) + (*(*a_20).llmem_0).acc_0)));
  NI64* X60Qdesugar_2 = (&(*(*a_20).llmem_0).size_0);
  (*X60Qdesugar_2) = ((NI64)((*X60Qdesugar_2) - size_20));
  NI64* X60Qdesugar_3 = (&(*(*a_20).llmem_0).acc_0);
  (*X60Qdesugar_3) = ((NI64)((*X60Qdesugar_3) + size_20));
  zeroMem_0_sysvq0asl(result_79, size_20);
  return result_79;}
HeapLinks_0_sysvq0asl* addHeapLink_0_sysvq0asl(MemRegion_0_sysvq0asl* a_21, BigChunk_0_sysvq0asl* p_18, NI64 size_21){
  HeapLinks_0_sysvq0asl* result_80;
  HeapLinks_0_sysvq0asl* it_0 = (&(*a_21).heapLinks_0);
  while  (NIM_TRUE) {
    if  (it_0 == NIM_NIL) {
      goto XC2QXB4Qcl_5;}
    ;
    XC2QXB4Qcz_6: ;
    if  ((!(((NI64)(((NI64)(((NI64)((NI64)IL64(29))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) <= (*it_0).count_0))) {
      goto XC2QXB4Qcl_5;}
    ;
    XC2QXB4Qct_3: ;
    {
      it_0 = (*it_0).next_0;}
    goto XC2QXB4Qce_4;
    XC2QXB4Qcl_5: ;
    {
      goto XC2QXB4Qlx_1;}
    XC2QXB4Qce_4: ;}
  XC2QXB4Qlx_1: ;
  if  (it_0 == NIM_NIL) {
    {
      void* X60Qx_38 = llAlloc_0_sysvq0asl(a_21, sizeof(HeapLinks_0_sysvq0asl));
      HeapLinks_0_sysvq0asl* n_11 = ((HeapLinks_0_sysvq0asl*)X60Qx_38);
      (*n_11).next_0 = (*a_21).heapLinks_0.next_0;
      (*a_21).heapLinks_0.next_0 = n_11;
      (*n_11).chunks_0.a[IL64(0)] = (X60Qt_0_IAtupleAptrSX42igX43hunkX2e0X2esysvq0aslZAiS64_sysvq0asl){
        .fld_0 = p_18, .fld_1 = size_21}
      ;
      (*n_11).count_0 = IL64(1);
      result_80 = n_11;}}
  else {
    {
      NI64 L_0 = (*it_0).count_0;
      (*it_0).chunks_0.a[((NI)L_0)] = (X60Qt_0_IAtupleAptrSX42igX43hunkX2e0X2esysvq0aslZAiS64_sysvq0asl){
        .fld_0 = p_18, .fld_1 = size_21}
      ;
      (*it_0).count_0 = ((NI64)(L_0 + IL64(1)));
      result_80 = it_0;}}
  ;
  return result_80;}
Trunk_0_sysvq0asl* intSetGet_0_sysvq0asl(IntSet_0_sysvq0asl* t_0, NI64 key_0){
  Trunk_0_sysvq0asl* result_81;
  Trunk_0_sysvq0asl* it_2 = (*t_0).data_0.a[((NI)((NI64)(key_0 & ((NI64)IL64(255)))))];
  if  ((!(it_2 == NIM_NIL))) {
    while  (NIM_TRUE) {
      {
        if  ((*it_2).key_0 == key_0) {
          {
            return it_2;}}
        ;
        it_2 = (*it_2).next_0;}
      if (!((!(it_2 == NIM_NIL)))) break;}}
  ;
  XC2QXB4Qlx_1: ;
  result_81 = NIM_NIL;
  return result_81;}
NB8 contains_1_sysvq0asl(IntSet_0_sysvq0asl* s_4, NI64 key_2){
  NB8 result_83;
  Trunk_0_sysvq0asl* t_4 = intSetGet_0_sysvq0asl((&(*s_4)), ((NI64)(((NI64)key_2) >> ((NU64)((NI64)IL64(9))))));
  if  ((!(t_4 == NIM_NIL))) {
    {
      NI64 u_1 = ((NI64)(key_2 & ((NI64)IL64(511))));
      result_83 = (!(((NU64)((*t_4).bits_0.a[((NI)((NI64)(((NI64)u_1) >> ((NU64)((NI64)IL64(6))))))] & ((NU64)(((NU64)IL64(1)) << ((NI64)(u_1 & ((NI64)IL64(63)))))))) == ((NU64)IL64(0))));}}
  else {
    {
      result_83 = NIM_FALSE;}}
  ;
  return result_83;}
void incl_2_sysvq0asl(MemRegion_0_sysvq0asl* a_24, NI64 key_3){
  Trunk_0_sysvq0asl* t_5;
  {
    NI64 keyX60Qh_281 = ((NI64)(((NI64)key_3) >> ((NU64)((NI64)IL64(9)))));
    {
      {
        {
          Trunk_0_sysvq0asl* resultX60Qh_287;
          Trunk_0_sysvq0asl* itX60Qh_288 = (*(&(*a_24).chunkStarts_0)).data_0.a[((NI)((NI64)(keyX60Qh_281 & ((NI64)IL64(255)))))];
          if  ((!(itX60Qh_288 == NIM_NIL))) {
            while  (NIM_TRUE) {
              {
                if  ((*itX60Qh_288).key_0 == keyX60Qh_281) {
                  {
                    t_5 = itX60Qh_288;
                    goto returnLabelX60Qh_290;}}
                ;
                itX60Qh_288 = (*itX60Qh_288).next_0;}
              if (!((!(itX60Qh_288 == NIM_NIL)))) break;}}
          ;
          XC2QXB4QlxX60Qh_289: ;
          resultX60Qh_287 = NIM_NIL;
          t_5 = resultX60Qh_287;
          returnLabelX60Qh_290: ;}}
      if  (t_5 == NIM_NIL) {
        {
          void* X60QxX60Qh_283 = llAlloc_0_sysvq0asl(a_24, sizeof(Trunk_0_sysvq0asl));
          t_5 = ((Trunk_0_sysvq0asl*)X60QxX60Qh_283);
          (*t_5).next_0 = (*a_24).chunkStarts_0.data_0.a[((NI)((NI64)(keyX60Qh_281 & ((NI64)IL64(255)))))];
          (*a_24).chunkStarts_0.data_0.a[((NI)((NI64)(keyX60Qh_281 & ((NI64)IL64(255)))))] = t_5;
          (*t_5).key_0 = keyX60Qh_281;}}
      ;
      returnLabelX60Qh_284: ;}}
  NI64 u_2 = ((NI64)(key_3 & ((NI64)IL64(511))));
  (*t_5).bits_0.a[((NI)((NI64)(((NI64)u_2) >> ((NU64)((NI64)IL64(6))))))] = ((NU64)((*t_5).bits_0.a[((NI)((NI64)(((NI64)u_2) >> ((NU64)((NI64)IL64(6))))))] | ((NU64)(((NU64)IL64(1)) << ((NI64)(u_2 & ((NI64)IL64(63))))))));}
void excl_2_sysvq0asl(IntSet_0_sysvq0asl* s_5, NI64 key_4){
  Trunk_0_sysvq0asl* t_6 = intSetGet_0_sysvq0asl((&(*s_5)), ((NI64)(((NI64)key_4) >> ((NU64)((NI64)IL64(9))))));
  if  ((!(t_6 == NIM_NIL))) {
    {
      NI64 u_3 = ((NI64)(key_4 & ((NI64)IL64(511))));
      (*t_6).bits_0.a[((NI)((NI64)(((NI64)u_3) >> ((NU64)((NI64)IL64(6))))))] = ((NU64)((*t_6).bits_0.a[((NI)((NI64)(((NI64)u_3) >> ((NU64)((NI64)IL64(6))))))] & ((NU64) ~ ((NU64)(((NU64)IL64(1)) << ((NI64)(u_3 & ((NI64)IL64(63)))))))));}}
  ;}
static inline NB8 isSmallChunk_0_sysvq0asl(BaseChunk_0_sysvq0asl* c_0){
  NB8 result_85;
  result_85 = ((*c_0).size_0 <= ((NI64)(((NI64)IL64(4096)) - sizeof(SmallChunk_0_sysvq0asl))));
  return result_85;}
static inline NB8 chunkUnused_0_sysvq0asl(BaseChunk_0_sysvq0asl* c_1){
  NB8 result_86;
  result_86 = (((NI64)((*c_1).prevSize_0 & IL64(1))) == IL64(0));
  return result_86;}
static inline NI64 pageIndex_0_sysvq0asl(BaseChunk_0_sysvq0asl* c_2){
  NI64 result_87;
  result_87 = ((NI64)(((NI64)((NI64)c_2)) >> ((NU64)((NI64)IL64(12)))));
  return result_87;}
static inline BaseChunk_0_sysvq0asl* pageAddr_0_sysvq0asl(void* p_20){
  BaseChunk_0_sysvq0asl* result_89;
  result_89 = ((BaseChunk_0_sysvq0asl*)((NI64)(((NI64)p_20) & ((NI64) ~ ((NI64)IL64(4095))))));
  return result_89;}
static inline void lockRegionPool_0_sysvq0asl(void){
  NI64 X60Qx_41 = __atomic_exchange_n((&regionPoolLock_0_sysvq0asl), IL64(1), __ATOMIC_ACQUIRE);
  if  ((!(X60Qx_41 == IL64(0)))) {
    while  (NIM_TRUE) {
      {
        NI64 X60Qx_42 = __atomic_load_n((&regionPoolLock_0_sysvq0asl), __ATOMIC_RELAXED);
        if  ((!(X60Qx_42 == IL64(0)))) {
          while  (NIM_TRUE) {
            {
              }
            X60Qx_42 = __atomic_load_n((&regionPoolLock_0_sysvq0asl), __ATOMIC_RELAXED);
            if (!((!(X60Qx_42 == IL64(0))))) break;}}
        ;
        XC2QXB4Qlx_3: ;}
      X60Qx_41 = __atomic_exchange_n((&regionPoolLock_0_sysvq0asl), IL64(1), __ATOMIC_ACQUIRE);
      if (!((!(X60Qx_41 == IL64(0))))) break;}}
  ;
  XC2QXB4Qlx_1: ;}
static inline void unlockRegionPool_0_sysvq0asl(void){
  __atomic_store_n((&regionPoolLock_0_sysvq0asl), IL64(0), __ATOMIC_RELEASE);}
static inline void moveMemRegion_0_sysvq0asl(MemRegion_0_sysvq0asl* dest_13, MemRegion_0_sysvq0asl* source_0){
  {
    void* destX60Qh_291 = ((void*)dest_13);
    void* srcX60Qh_292 = ((void*)source_0);
    {
      memcpy(destX60Qh_291, srcX60Qh_292, ((size_t)sizeof(MemRegion_0_sysvq0asl)));
      returnLabelX60Qh_294: ;}}
  {
    void* destX60Qh_295 = ((void*)source_0);
    {
      memset(destX60Qh_295, ((int)IL64(0)), ((size_t)sizeof(MemRegion_0_sysvq0asl)));
      returnLabelX60Qh_297: ;}}}
void acquireMemRegion_0_sysvq0asl(MemRegion_0_sysvq0asl* a_25){
  if  ((!((*a_25).regionHandle_0 == NIM_NIL))) {
    {
      return;}}
  ;
  lockRegionPool_0_sysvq0asl();
  RegionHandle_0_sysvq0asl* handle_2 = regionPool_0_sysvq0asl;
  if  ((!(handle_2 == NIM_NIL))) {
    {
      regionPool_0_sysvq0asl = (*handle_2).next_0;}}
  ;
  unlockRegionPool_0_sysvq0asl();
  if  (handle_2 == NIM_NIL) {
    {
      NI64 handleSize_0 = roundup_0_sysvq0asl(sizeof(RegionHandle_0_sysvq0asl), ((NI64)IL64(4096)));
      void* X60Qx_43 = osAllocPages_0_sysvq0asl(handleSize_0);
      RegionHandle_0_sysvq0asl* newHandle_0 = ((RegionHandle_0_sysvq0asl*)X60Qx_43);
      zeroMem_0_sysvq0asl(((void*)newHandle_0), sizeof(RegionHandle_0_sysvq0asl));
      (*a_25).regionHandle_0 = newHandle_0;
      NI64 X60Qx_44 = __atomic_load_n((&gCollectEpoch_0_sysvq0asl), __ATOMIC_ACQUIRE);
      (*newHandle_0).seenEpoch_0 = X60Qx_44;
      NI64 X60Qx_45 = __atomic_load_n((&gReleaseEpoch_0_sysvq0asl), __ATOMIC_RELAXED);
      (*newHandle_0).seenRelease_0 = X60Qx_45;
      (*newHandle_0).live_0 = (&(*a_25));
      lockRegionPool_0_sysvq0asl();
      (*newHandle_0).allNext_0 = allRegions_0_sysvq0asl;
      __atomic_store_n((&allRegions_0_sysvq0asl), newHandle_0, __ATOMIC_RELEASE);
      unlockRegionPool_0_sysvq0asl();}}
  else {
    {
      NI64 expected_1 = ((NI64)IL64(1));
      NB8 X60Qx_46 = __atomic_compare_exchange_n((&(*handle_2).state_0), (&expected_1), ((NI64)IL64(0)), NIM_FALSE, __ATOMIC_ACQUIRE, __ATOMIC_RELAXED);
      if  ((!X60Qx_46)) {
        while  (NIM_TRUE) {
          {
            expected_1 = ((NI64)IL64(1));}
          X60Qx_46 = __atomic_compare_exchange_n((&(*handle_2).state_0), (&expected_1), ((NI64)IL64(0)), NIM_FALSE, __ATOMIC_ACQUIRE, __ATOMIC_RELAXED);
          if (!((!X60Qx_46))) break;}}
      ;
      XC2QXB4Qlx_1: ;
      moveMemRegion_0_sysvq0asl((&(*a_25)), (&(*handle_2).region_0));
      (*handle_2).live_0 = (&(*a_25));}}
  ;}
BigChunk_0_sysvq0asl* requestOsChunks_0_sysvq0asl(MemRegion_0_sysvq0asl* a_27, NI64 size_22){
  BigChunk_0_sysvq0asl* result_90;
  if  ((!(*a_27).blockChunkSizeIncrease_0)) {
    {
      NI64 usedMem_0 = (*a_27).occ_0;
      if  (usedMem_0 < ((NI64)(IL64(64) * IL64(1024)))) {
        {
          (*a_27).nextChunkSize_0 = ((NI64)(((NI64)IL64(4096)) * IL64(4)));}}
      else {
        {
          NI64 X60Qx_47 = roundup_0_sysvq0asl(((NI64)(((NI64)usedMem_0) >> ((NU64)IL64(2)))), ((NI64)IL64(4096)));
          NI64 X60Qx_48 = min_3_sysvq0asl(X60Qx_47, ((NI64)((*a_27).nextChunkSize_0 * IL64(2))));
          (*a_27).nextChunkSize_0 = X60Qx_48;
          NI64 X60Qx_49 = min_3_sysvq0asl((*a_27).nextChunkSize_0, ((NI64)IL64(1056964608)));
          (*a_27).nextChunkSize_0 = ((NI64)X60Qx_49);}}
      ;}}
  ;
  NI64 size_43 = size_22;
  if  ((*a_27).nextChunkSize_0 < size_43) {
    {
      void* X60Qx_50 = allocPages_0_sysvq0asl(a_27, size_43);
      result_90 = ((BigChunk_0_sysvq0asl*)X60Qx_50);}}
  else {
    {
      void* X60Qx_51 = tryAllocPages_0_sysvq0asl(a_27, (*a_27).nextChunkSize_0);
      result_90 = ((BigChunk_0_sysvq0asl*)X60Qx_51);
      if  (result_90 == NIM_NIL) {
        {
          void* X60Qx_52 = allocPages_0_sysvq0asl(a_27, size_43);
          result_90 = ((BigChunk_0_sysvq0asl*)X60Qx_52);
          (*a_27).blockChunkSizeIncrease_0 = NIM_TRUE;}}
      else {
        {
          size_43 = (*a_27).nextChunkSize_0;}}
      ;}}
  ;
  incCurrMem_0_sysvq0asl(a_27, size_43);
  NI64* X60Qdesugar_4 = (&(*a_27).freeMem_0);
  (*X60Qdesugar_4) = ((NI64)((*X60Qdesugar_4) + size_43));
  HeapLinks_0_sysvq0asl* heapLink_0 = addHeapLink_0_sysvq0asl(a_27, result_90, size_43);
  (*result_90).next_0 = NIM_NIL;
  (*result_90).prev_0 = NIM_NIL;
  (*result_90).Q.size_0 = size_43;
  NI64 nxt_0 = plusQpercentQ_3_sysvq0asl(((NI64)result_90), size_43);
  BaseChunk_0_sysvq0asl* next_2 = ((BaseChunk_0_sysvq0asl*)nxt_0);
  NI64 X60Qx_53 = pageIndex_0_sysvq0asl(next_2);
  NB8 X60Qx_54 = contains_1_sysvq0asl((&(*a_27).chunkStarts_0), X60Qx_53);
  if  (X60Qx_54) {
    {
      (*next_2).prevSize_0 = ((NI64)(size_43 | ((NI64)((*next_2).prevSize_0 & IL64(1)))));}}
  ;
  NI64 X60Qx_55;
  if  ((!((*a_27).lastSize_0 == IL64(0)))) {
    {
      X60Qx_55 = (*a_27).lastSize_0;}}
  else {
    {
      X60Qx_55 = ((NI64)IL64(4096));}}
  ;
  NI64 lastSize_0 = X60Qx_55;
  NI64 prv_0 = minusQpercentQ_3_sysvq0asl(((NI64)result_90), lastSize_0);
  BaseChunk_0_sysvq0asl* prev_1 = ((BaseChunk_0_sysvq0asl*)prv_0);
  {
    NI64 X60Qx_58 = pageIndex_0_sysvq0asl(prev_1);
    NB8 X60Qx_59 = contains_1_sysvq0asl((&(*a_27).chunkStarts_0), X60Qx_58);
    if  ((!X60Qx_59)) {
      {
        goto X60QL_57;}}
    ;
    if  ((!((*prev_1).size_0 == lastSize_0))) {
      {
        goto X60QL_57;}}
    ;
    (*result_90).Q.prevSize_0 = ((NI64)(lastSize_0 | ((NI64)((*result_90).Q.prevSize_0 & IL64(1)))));}
  goto X60QL_56;
  X60QL_57: ;
  {
    (*result_90).Q.prevSize_0 = ((NI64)(IL64(0) | ((NI64)((*result_90).Q.prevSize_0 & IL64(1)))));}
  X60QL_56: ;
  (*a_27).lastSize_0 = size_43;
  return result_90;}
static inline NB8 isAccessible_0_sysvq0asl(MemRegion_0_sysvq0asl* a_28, void* p_21){
  NB8 result_91;
  NI64 X60Qx_60;
  {
    {
      X60Qx_60 = ((NI64)(((NI64)((NI64)p_21)) >> ((NU64)((NI64)IL64(12)))));
      returnLabelX60Qh_316: ;}}
  result_91 = contains_1_sysvq0asl((&(*a_28).chunkStarts_0), X60Qx_60);
  return result_91;}
static inline void updatePrevSize_0_sysvq0asl(MemRegion_0_sysvq0asl* a_29, BigChunk_0_sysvq0asl* c_5, NI64 prevSize_0){
  NI64 X60Qx_61;
  {
    NI64 xX60Qh_317 = ((NI64)c_5);
    {
      X60Qx_61 = ((NI64)((NU64)(((NU64)xX60Qh_317) + ((NU64)(*c_5).Q.size_0))));
      returnLabelX60Qh_320: ;}}
  BaseChunk_0_sysvq0asl* ri_0 = ((BaseChunk_0_sysvq0asl*)X60Qx_61);
  NB8 X60Qx_62;
  {
    MemRegion_0_sysvq0asl* aX60Qh_321 = (&(*a_29));
    void* pX60Qh_322 = ((void*)ri_0);
    {
      NI64 X60QxX60Qh_324;
      {
        {
          X60QxX60Qh_324 = ((NI64)(((NI64)((NI64)pX60Qh_322)) >> ((NU64)((NI64)IL64(12)))));
          returnLabelX60Qh_328: ;}}
      X60Qx_62 = contains_1_sysvq0asl((&(*aX60Qh_321).chunkStarts_0), X60QxX60Qh_324);
      returnLabelX60Qh_325: ;}}
  if  (X60Qx_62) {
    {
      (*ri_0).prevSize_0 = ((NI64)(prevSize_0 | ((NI64)((*ri_0).prevSize_0 & IL64(1)))));}}
  ;}
BigChunk_0_sysvq0asl* splitChunk2_0_sysvq0asl(MemRegion_0_sysvq0asl* a_30, BigChunk_0_sysvq0asl* c_6, NI64 size_23){
  BigChunk_0_sysvq0asl* result_92;
  NI64 X60Qx_63 = plusQpercentQ_3_sysvq0asl(((NI64)c_6), size_23);
  result_92 = ((BigChunk_0_sysvq0asl*)X60Qx_63);
  (*result_92).Q.size_0 = ((NI64)((*c_6).Q.size_0 - size_23));
  (*result_92).next_0 = NIM_NIL;
  (*result_92).prev_0 = NIM_NIL;
  (*result_92).Q.prevSize_0 = size_23;
  (*result_92).Q.owner_0 = (*a_30).regionHandle_0;
  updatePrevSize_0_sysvq0asl(a_30, c_6, (*result_92).Q.size_0);
  (*c_6).Q.size_0 = size_23;
  NI64 X60Qx_64 = pageIndex_0_sysvq0asl(((BaseChunk_0_sysvq0asl*)result_92));
  incl_2_sysvq0asl(a_30, X60Qx_64);
  return result_92;}
void splitChunk_0_sysvq0asl(MemRegion_0_sysvq0asl* a_31, BigChunk_0_sysvq0asl* c_7, NI64 size_24){
  BigChunk_0_sysvq0asl* rest_0 = splitChunk2_0_sysvq0asl(a_31, c_7, size_24);
  addChunkToMatrix_0_sysvq0asl(a_31, rest_0);}
void freeBigChunk_0_sysvq0asl(MemRegion_0_sysvq0asl* a_32, BigChunk_0_sysvq0asl* c_8){
  BigChunk_0_sysvq0asl* c_31 = c_8;
  NI64* X60Qdesugar_5 = (&(*a_32).freeMem_0);
  (*X60Qdesugar_5) = ((NI64)((*X60Qdesugar_5) + (*c_31).Q.size_0));
  (*c_31).Q.prevSize_0 = ((NI64)((*c_31).Q.prevSize_0 & ((NI64) ~ IL64(1))));
  NI64 prevSize_1 = (*c_31).Q.prevSize_0;
  if  ((!(prevSize_1 == IL64(0)))) {
    {
      NI64 X60Qx_65 = minusQpercentQ_3_sysvq0asl(((NI64)c_31), prevSize_1);
      BaseChunk_0_sysvq0asl* le_0 = ((BaseChunk_0_sysvq0asl*)X60Qx_65);
      {
        NB8 X60Qx_67 = isAccessible_0_sysvq0asl((&(*a_32)), ((void*)le_0));
        if  ((!X60Qx_67)) {
          {
            goto X60QL_66;}}
        ;
        {
          NB8 X60Qx_68 = chunkUnused_0_sysvq0asl(le_0);
          if  ((!X60Qx_68)) {
            {
              goto X60QL_66;}}
          ;}
        {
          NB8 X60Qx_70 = isSmallChunk_0_sysvq0asl(le_0);
          if  (X60Qx_70) {
            {
              goto X60QL_69;}}
          ;
          if  ((!((*le_0).size_0 < ((NI64)IL64(1056964608))))) {
            {
              goto X60QL_69;}}
          ;
          removeChunkFromMatrix_0_sysvq0asl(a_32, ((BigChunk_0_sysvq0asl*)le_0));
          NI64* X60Qdesugar_6 = (&(*le_0).size_0);
          (*X60Qdesugar_6) = ((NI64)((*X60Qdesugar_6) + (*c_31).Q.size_0));
          NI64 X60Qx_71 = pageIndex_0_sysvq0asl(((BaseChunk_0_sysvq0asl*)c_31));
          excl_2_sysvq0asl((&(*a_32).chunkStarts_0), X60Qx_71);
          c_31 = ((BigChunk_0_sysvq0asl*)le_0);
          if  (((NI64)IL64(1056964608)) < (*c_31).Q.size_0) {
            {
              BigChunk_0_sysvq0asl* rest_1 = splitChunk2_0_sysvq0asl(a_32, c_31, ((NI64)IL64(1056964608)));
              addChunkToMatrix_0_sysvq0asl(a_32, c_31);
              c_31 = rest_1;}}
          ;}
        X60QL_69: ;}
      X60QL_66: ;}}
  ;
  NI64 X60Qx_72 = plusQpercentQ_3_sysvq0asl(((NI64)c_31), (*c_31).Q.size_0);
  BaseChunk_0_sysvq0asl* ri_1 = ((BaseChunk_0_sysvq0asl*)X60Qx_72);
  {
    NB8 X60Qx_74 = isAccessible_0_sysvq0asl((&(*a_32)), ((void*)ri_1));
    if  ((!X60Qx_74)) {
      {
        goto X60QL_73;}}
    ;
    {
      NB8 X60Qx_75 = chunkUnused_0_sysvq0asl(ri_1);
      if  ((!X60Qx_75)) {
        {
          goto X60QL_73;}}
      ;}
    {
      NB8 X60Qx_77 = isSmallChunk_0_sysvq0asl(ri_1);
      if  (X60Qx_77) {
        {
          goto X60QL_76;}}
      ;
      if  ((!((*c_31).Q.size_0 < ((NI64)IL64(1056964608))))) {
        {
          goto X60QL_76;}}
      ;
      removeChunkFromMatrix_0_sysvq0asl(a_32, ((BigChunk_0_sysvq0asl*)ri_1));
      NI64* X60Qdesugar_7 = (&(*c_31).Q.size_0);
      (*X60Qdesugar_7) = ((NI64)((*X60Qdesugar_7) + (*ri_1).size_0));
      NI64 X60Qx_78 = pageIndex_0_sysvq0asl(ri_1);
      excl_2_sysvq0asl((&(*a_32).chunkStarts_0), X60Qx_78);
      if  (((NI64)IL64(1056964608)) < (*c_31).Q.size_0) {
        {
          BigChunk_0_sysvq0asl* rest_2 = splitChunk2_0_sysvq0asl(a_32, c_31, ((NI64)IL64(1056964608)));
          addChunkToMatrix_0_sysvq0asl(a_32, rest_2);}}
      ;}
    X60QL_76: ;}
  X60QL_73: ;
  addChunkToMatrix_0_sysvq0asl(a_32, c_31);}
BigChunk_0_sysvq0asl* getBigChunk_0_sysvq0asl(MemRegion_0_sysvq0asl* a_33, NI64 size_25){
  BigChunk_0_sysvq0asl* result_93;
  NI64 size_44 = size_25;
  NI64 fl_6 = IL64(0);
  NI64 sl_9 = IL64(0);
  mappingSearch_0_sysvq0asl((&size_44), (&fl_6), (&sl_9));
  result_93 = findSuitableBlock_0_sysvq0asl((&(*a_33)), (&fl_6), (&sl_9));
  if  (result_93 == NIM_NIL) {
    {
      if  (size_44 < ((NI64)(((NI64)IL64(128)) * ((NI64)IL64(4096))))) {
        {
          result_93 = requestOsChunks_0_sysvq0asl(a_33, ((NI64)(((NI64)IL64(128)) * ((NI64)IL64(4096)))));
          splitChunk_0_sysvq0asl(a_33, result_93, size_44);}}
      else {
        {
          result_93 = requestOsChunks_0_sysvq0asl(a_33, size_44);
          if  (size_44 < (*result_93).Q.size_0) {
            {
              splitChunk_0_sysvq0asl(a_33, result_93, size_44);}}
          ;}}
      ;
      (*result_93).Q.owner_0 = (*a_33).regionHandle_0;}}
  else {
    {
      removeChunkFromMatrix2_0_sysvq0asl(a_33, result_93, fl_6, sl_9);
      if  (((NI64)(size_44 + ((NI64)IL64(4096)))) <= (*result_93).Q.size_0) {
        {
          splitChunk_0_sysvq0asl(a_33, result_93, size_44);}}
      ;}}
  ;
  (*result_93).Q.prevSize_0 = IL64(1);
  NI64 X60Qx_79 = pageIndex_0_sysvq0asl(((BaseChunk_0_sysvq0asl*)result_93));
  incl_2_sysvq0asl(a_33, X60Qx_79);
  NI64* X60Qdesugar_8 = (&(*a_33).freeMem_0);
  (*X60Qdesugar_8) = ((NI64)((*X60Qdesugar_8) - size_44));
  return result_93;}
BigChunk_0_sysvq0asl* getHugeChunk_0_sysvq0asl(MemRegion_0_sysvq0asl* a_34, NI64 size_26){
  BigChunk_0_sysvq0asl* result_94;
  void* X60Qx_80;
  {
    {
      {
        {
          X60Qx_80 = mmap_0_sysvq0asl(NIM_NIL, ((size_t)size_26), ((int)((NI64)(((NI64)IL64(1)) | ((NI64)IL64(2))))), ((int)((NI64)(((NI64)(((NI64)IL64(32)) | ((NI64)IL64(2)))) | ((NI64)IL64(0))))), ((int)IL64(-1)), IL64(0));
          {
            if  (X60Qx_80 == NIM_NIL) {
              {
                goto X60QLX60Qh_335;}}
            ;
            {
              if  ((!(X60Qx_80 == ((void*)IL64(-1))))) {
                {
                  goto X60QLX60Qh_336;}}
              ;}
            X60QLX60Qh_335: ;
            raiseOutOfMem_0_sysvq0asl();}
          X60QLX60Qh_336: ;
          returnLabelX60Qh_337: ;}}
      returnLabelX60Qh_332: ;}}
  result_94 = ((BigChunk_0_sysvq0asl*)X60Qx_80);
  {
    {
      NI64* X60QdesugarX60Qh_340 = (&(*a_34).currMem_0);
      (*X60QdesugarX60Qh_340) = ((NI64)((*X60QdesugarX60Qh_340) + size_26));
      returnLabelX60Qh_341: ;}}
  (*result_94).next_0 = NIM_NIL;
  (*result_94).prev_0 = NIM_NIL;
  (*result_94).Q.size_0 = size_26;
  (*result_94).Q.prevSize_0 = IL64(1);
  (*result_94).Q.owner_0 = (*a_34).regionHandle_0;
  NI64 X60Qx_81;
  {
    BaseChunk_0_sysvq0asl* cX60Qh_342 = ((BaseChunk_0_sysvq0asl*)result_94);
    {
      X60Qx_81 = ((NI64)(((NI64)((NI64)cX60Qh_342)) >> ((NU64)((NI64)IL64(12)))));
      returnLabelX60Qh_344: ;}}
  {
    {
      Trunk_0_sysvq0asl* tX60Qh_347;
      {
        NI64 keyX60Qh_351 = ((NI64)(((NI64)X60Qx_81) >> ((NU64)((NI64)IL64(9)))));
        {
          {
            {
              Trunk_0_sysvq0asl* resultX60Qh_357;
              Trunk_0_sysvq0asl* itX60Qh_358 = (*(&(*a_34).chunkStarts_0)).data_0.a[((NI)((NI64)(keyX60Qh_351 & ((NI64)IL64(255)))))];
              if  ((!(itX60Qh_358 == NIM_NIL))) {
                while  (NIM_TRUE) {
                  {
                    if  ((*itX60Qh_358).key_0 == keyX60Qh_351) {
                      {
                        tX60Qh_347 = itX60Qh_358;
                        goto returnLabelX60Qh_360;}}
                    ;
                    itX60Qh_358 = (*itX60Qh_358).next_0;}
                  if (!((!(itX60Qh_358 == NIM_NIL)))) break;}}
              ;
              XC2QXB4QlxX60Qh_359: ;
              resultX60Qh_357 = NIM_NIL;
              tX60Qh_347 = resultX60Qh_357;
              returnLabelX60Qh_360: ;}}
          if  (tX60Qh_347 == NIM_NIL) {
            {
              void* X60QxX60Qh_353 = llAlloc_0_sysvq0asl(a_34, sizeof(Trunk_0_sysvq0asl));
              tX60Qh_347 = ((Trunk_0_sysvq0asl*)X60QxX60Qh_353);
              (*tX60Qh_347).next_0 = (*a_34).chunkStarts_0.data_0.a[((NI)((NI64)(keyX60Qh_351 & ((NI64)IL64(255)))))];
              (*a_34).chunkStarts_0.data_0.a[((NI)((NI64)(keyX60Qh_351 & ((NI64)IL64(255)))))] = tX60Qh_347;
              (*tX60Qh_347).key_0 = keyX60Qh_351;}}
          ;
          returnLabelX60Qh_354: ;}}
      NI64 uX60Qh_348 = ((NI64)(X60Qx_81 & ((NI64)IL64(511))));
      (*tX60Qh_347).bits_0.a[((NI)((NI64)(((NI64)uX60Qh_348) >> ((NU64)((NI64)IL64(6))))))] = ((NU64)((*tX60Qh_347).bits_0.a[((NI)((NI64)(((NI64)uX60Qh_348) >> ((NU64)((NI64)IL64(6))))))] | ((NU64)(((NU64)IL64(1)) << ((NI64)(uX60Qh_348 & ((NI64)IL64(63))))))));
      returnLabelX60Qh_349: ;}}
  return result_94;}
void freeHugeChunk_0_sysvq0asl(MemRegion_0_sysvq0asl* a_35, BigChunk_0_sysvq0asl* c_9){
  NI64 size_45 = (*c_9).Q.size_0;
  NI64 X60Qx_82;
  {
    BaseChunk_0_sysvq0asl* cX60Qh_361 = ((BaseChunk_0_sysvq0asl*)c_9);
    {
      X60Qx_82 = ((NI64)(((NI64)((NI64)cX60Qh_361)) >> ((NU64)((NI64)IL64(12)))));
      returnLabelX60Qh_363: ;}}
  excl_2_sysvq0asl((&(*a_35).chunkStarts_0), X60Qx_82);
  {
    {
      NI64 X60QxX60Qh_366;
      {
        {
          if  ((*a_35).currMem_0 <= (*a_35).maxMem_0) {
            {
              X60QxX60Qh_366 = (*a_35).maxMem_0;}}
          else {
            {
              X60QxX60Qh_366 = (*a_35).currMem_0;}}
          ;
          returnLabelX60Qh_373: ;}}
      (*a_35).maxMem_0 = X60QxX60Qh_366;
      NI64* X60QdesugarX60Qh_367 = (&(*a_35).currMem_0);
      (*X60QdesugarX60Qh_367) = ((NI64)((*X60QdesugarX60Qh_367) - size_45));
      returnLabelX60Qh_368: ;}}
  {
    void* pX60Qh_374 = ((void*)c_9);
    {
      returnLabelX60Qh_376: ;}}}
SmallChunk_0_sysvq0asl* getSmallChunk_0_sysvq0asl(MemRegion_0_sysvq0asl* a_36){
  SmallChunk_0_sysvq0asl* result_95;
  BigChunk_0_sysvq0asl* res_3 = getBigChunk_0_sysvq0asl(a_36, ((NI64)IL64(4096)));
  result_95 = ((SmallChunk_0_sysvq0asl*)res_3);
  return result_95;}
void deallocBigChunk_0_sysvq0asl(MemRegion_0_sysvq0asl* a_38, BigChunk_0_sysvq0asl* c_10){
  NI64* X60Qdesugar_9 = (&(*a_38).occ_0);
  (*X60Qdesugar_9) = ((NI64)((*X60Qdesugar_9) - (*c_10).Q.size_0));
  (*c_10).prev_0 = NIM_NIL;
  if  (((NI64)IL64(1056964609)) <= (*c_10).Q.size_0) {
    {
      {
        {
          NI64 sizeX60Qh_379 = (*c_10).Q.size_0;
          NI64 X60QxX60Qh_380;
          {
            BaseChunk_0_sysvq0asl* cX60Qh_382 = ((BaseChunk_0_sysvq0asl*)c_10);
            {
              X60QxX60Qh_380 = ((NI64)(((NI64)((NI64)cX60Qh_382)) >> ((NU64)((NI64)IL64(12)))));
              returnLabelX60Qh_384: ;}}
          excl_2_sysvq0asl((&(*a_38).chunkStarts_0), X60QxX60Qh_380);
          {
            {
              NI64 X60QxX60Qh_387;
              {
                {
                  if  ((*a_38).currMem_0 <= (*a_38).maxMem_0) {
                    {
                      X60QxX60Qh_387 = (*a_38).maxMem_0;}}
                  else {
                    {
                      X60QxX60Qh_387 = (*a_38).currMem_0;}}
                  ;
                  returnLabelX60Qh_394: ;}}
              (*a_38).maxMem_0 = X60QxX60Qh_387;
              NI64* X60QdesugarX60Qh_388 = (&(*a_38).currMem_0);
              (*X60QdesugarX60Qh_388) = ((NI64)((*X60QdesugarX60Qh_388) - sizeX60Qh_379));
              returnLabelX60Qh_389: ;}}
          {
            void* pX60Qh_395 = ((void*)c_10);
            {
              returnLabelX60Qh_397: ;}}
          returnLabelX60Qh_381: ;}}}}
  else {
    {
      freeBigChunk_0_sysvq0asl(a_38, c_10);}}
  ;}
static inline void addToSharedFreeListBigChunks_0_sysvq0asl(RegionHandle_0_sysvq0asl* handle_0, BigChunk_0_sysvq0asl* c_11){
  BigChunk_0_sysvq0asl* X60Qx_83 = __atomic_load_n((&(*handle_0).sharedFreeListBigChunks_0), __ATOMIC_RELAXED);
  __atomic_store_n((&(*c_11).next_0), X60Qx_83, __ATOMIC_RELAXED);
  NB8 X60Qx_84 = __atomic_compare_exchange_n((&(*handle_0).sharedFreeListBigChunks_0), (&(*c_11).next_0), c_11, NIM_TRUE, __ATOMIC_RELEASE, __ATOMIC_RELAXED);
  if  (X60Qx_84) {
    {
      goto XC2QXB4Qlx_1;}}
  ;
  while  (NIM_TRUE) {
    X60Qx_83 = __atomic_load_n((&(*handle_0).sharedFreeListBigChunks_0), __ATOMIC_RELAXED);
    __atomic_store_n((&(*c_11).next_0), X60Qx_83, __ATOMIC_RELAXED);
    X60Qx_84 = __atomic_compare_exchange_n((&(*handle_0).sharedFreeListBigChunks_0), (&(*c_11).next_0), c_11, NIM_TRUE, __ATOMIC_RELEASE, __ATOMIC_RELAXED);
    if (!((!X60Qx_84))) break;}
  XC2QXB4Qlx_1: ;}
static inline void addToSharedFreeList_0_sysvq0asl(RegionHandle_0_sysvq0asl* handle_1, FreeCell_0_sysvq0asl* f_1, NI64 size_27){
  while  (NIM_TRUE) {
    FreeCell_0_sysvq0asl* X60Qx_87 = __atomic_load_n((&(*handle_1).sharedFreeLists_0.a[((NI)size_27)]), __ATOMIC_RELAXED);
    __atomic_store_n((&(*f_1).next_0), X60Qx_87, __ATOMIC_RELAXED);
    NB8 X60Qx_88 = __atomic_compare_exchange_n((&(*handle_1).sharedFreeLists_0.a[((NI)size_27)]), (&(*f_1).next_0), f_1, NIM_TRUE, __ATOMIC_RELEASE, __ATOMIC_RELAXED);
    if  (X60Qx_88) {
      {
        goto XC2QXB4Qlx_1;}}
    ;}
  XC2QXB4Qlx_1: ;}
void compensateCounters_0_sysvq0asl(MemRegion_0_sysvq0asl* a_40, SmallChunk_0_sysvq0asl* c_12, NI64 size_28){
  FreeCell_0_sysvq0asl* it_3 = (*c_12).freeList_0;
  NI64 total_0 = IL64(0);
  if  ((!(it_3 == NIM_NIL))) {
    while  (NIM_TRUE) {
      {
        total_0 = ((NI64)(total_0 + size_28));
        BaseChunk_0_sysvq0asl* X60Qx_89 = pageAddr_0_sysvq0asl(((void*)it_3));
        SmallChunk_0_sysvq0asl* chunk_0 = ((SmallChunk_0_sysvq0asl*)X60Qx_89);
        if  ((!(c_12 == chunk_0))) {
          {
            (*c_12).foreignCells_0 = ((NI32)((*c_12).foreignCells_0 + ((NI32)IL64(1))));}}
        ;
        it_3 = (*it_3).next_0;}
      if (!((!(it_3 == NIM_NIL)))) break;}}
  ;
  XC2QXB4Qlx_1: ;
  (*c_12).free_0 = ((NI32)((*c_12).free_0 + ((NI32)total_0)));
  NI64* X60Qdesugar_10 = (&(*a_40).occ_0);
  (*X60Qdesugar_10) = ((NI64)((*X60Qdesugar_10) - total_0));}
void freeDeferredObjects_0_sysvq0asl(MemRegion_0_sysvq0asl* a_41){
  {
    NI64 X60Qlf_0 = IL64(0);
    NI64 X60Qii_0 = X60Qlf_0;
    if  (X60Qii_0 <= ((NI64)IL64(20))) {
      while  (NIM_TRUE) {
        {
          {
            BigChunk_0_sysvq0asl* X60Qii_2;
            {
              {
                if  ((*a_41).sharedFreeListBigChunks_0 == NIM_NIL) {
                  {
                    BigChunk_0_sysvq0asl** sharedHeadX60Qh_400 = (&(*(*a_41).regionHandle_0).sharedFreeListBigChunks_0);
                    BigChunk_0_sysvq0asl* X60QxX60Qh_401 = __atomic_load_n(sharedHeadX60Qh_400, __ATOMIC_RELAXED);
                    if  ((!(X60QxX60Qh_401 == NIM_NIL))) {
                      {
                        BigChunk_0_sysvq0asl* X60QxX60Qh_402 = __atomic_exchange_n(sharedHeadX60Qh_400, NIM_NIL, __ATOMIC_ACQUIRE);
                        (*a_41).sharedFreeListBigChunks_0 = X60QxX60Qh_402;}}
                    ;}}
                ;
                X60Qii_2 = (*a_41).sharedFreeListBigChunks_0;
                if  ((!(X60Qii_2 == NIM_NIL))) {
                  {
                    (*a_41).sharedFreeListBigChunks_0 = (*X60Qii_2).next_0;
                    (*X60Qii_2).next_0 = NIM_NIL;}}
                ;
                returnLabelX60Qh_403: ;}}
            if  (X60Qii_2 == NIM_NIL) {
              {
                goto XC2QXB4Qlx_1;}}
            ;
            {
              {
                NI64* X60QdesugarX60Qh_406 = (&(*a_41).occ_0);
                (*X60QdesugarX60Qh_406) = ((NI64)((*X60QdesugarX60Qh_406) - (*X60Qii_2).Q.size_0));
                (*X60Qii_2).prev_0 = NIM_NIL;
                if  (((NI64)IL64(1056964609)) <= (*X60Qii_2).Q.size_0) {
                  {
                    {
                      {
                        NI64 sizeX60Qh_410 = (*X60Qii_2).Q.size_0;
                        NI64 X60QxX60Qh_411;
                        {
                          BaseChunk_0_sysvq0asl* cX60Qh_413 = ((BaseChunk_0_sysvq0asl*)X60Qii_2);
                          {
                            X60QxX60Qh_411 = ((NI64)(((NI64)((NI64)cX60Qh_413)) >> ((NU64)((NI64)IL64(12)))));
                            returnLabelX60Qh_415: ;}}
                        excl_2_sysvq0asl((&(*a_41).chunkStarts_0), X60QxX60Qh_411);
                        {
                          {
                            NI64 X60QxX60Qh_418;
                            {
                              {
                                if  ((*a_41).currMem_0 <= (*a_41).maxMem_0) {
                                  {
                                    X60QxX60Qh_418 = (*a_41).maxMem_0;}}
                                else {
                                  {
                                    X60QxX60Qh_418 = (*a_41).currMem_0;}}
                                ;
                                returnLabelX60Qh_425: ;}}
                            (*a_41).maxMem_0 = X60QxX60Qh_418;
                            NI64* X60QdesugarX60Qh_419 = (&(*a_41).currMem_0);
                            (*X60QdesugarX60Qh_419) = ((NI64)((*X60QdesugarX60Qh_419) - sizeX60Qh_410));
                            returnLabelX60Qh_420: ;}}
                        {
                          void* pX60Qh_426 = ((void*)X60Qii_2);
                          {
                            returnLabelX60Qh_428: ;}}
                        returnLabelX60Qh_412: ;}}}}
                else {
                  {
                    freeBigChunk_0_sysvq0asl(a_41, X60Qii_2);}}
                ;
                returnLabelX60Qh_407: ;}}}
          X60Qii_0 = ((NI64)(X60Qii_0 + IL64(1)));}
        if (!(X60Qii_0 <= ((NI64)IL64(20)))) break;}}
    ;
    X60Qii_1: ;}
  XC2QXB4Qlx_1: ;}
void* rawAlloc_0_sysvq0asl(MemRegion_0_sysvq0asl* a_43, NI64 requestedSize_0){
  void* result_99;
  NI64 size_47 = ((NI64)(((NI64)(requestedSize_0 + ((NI64)(((NI64)IL64(16)) - IL64(1))))) & ((NI64) ~ ((NI64)(((NI64)IL64(16)) - IL64(1))))));
  NI64 alignOff_1 = IL64(0);
  if  (((NI64)(size_47 + alignOff_1)) <= ((NI64)(((NI64)IL64(4096)) - sizeof(SmallChunk_0_sysvq0asl)))) {
    {
      NI64 s_114 = ((NI64)(((NI64)size_47) >> ((NU64)((NI64)IL64(4)))));
      SmallChunk_0_sysvq0asl* c_34 = (*a_43).freeSmallChunks_0.a[((NI)s_114)];
      if  (c_34 == NIM_NIL) {
        goto XC2QXB4Qce_2;}
      ;
      XC2QXB4Qcz_3: ;
      if  ((*c_34).chunkAlignOff_0 == ((NI32)alignOff_1)) {
        goto XC2QXB4Qce_2;}
      ;
      XC2QXB4Qct_1: ;
      {
        c_34 = NIM_NIL;}
      XC2QXB4Qce_2: ;
      if  (c_34 == NIM_NIL) {
        {
          c_34 = getSmallChunk_0_sysvq0asl(a_43);
          (*c_34).freeList_0 = NIM_NIL;
          (*c_34).foreignCells_0 = ((NI32)IL64(0));
          (*c_34).chunkAlignOff_0 = ((NI32)alignOff_1);
          (*c_34).Q.size_0 = size_47;
          (*c_34).acc_0 = ((NU32)((NI64)(alignOff_1 + size_47)));
          (*c_34).free_0 = ((NI32)((NI64)(((NI64)(((NI64)(((NI64)IL64(4096)) - sizeof(SmallChunk_0_sysvq0asl))) - alignOff_1)) - size_47)));
          (*c_34).next_0 = NIM_NIL;
          (*c_34).prev_0 = NIM_NIL;
          if  ((*c_34).freeList_0 == NIM_NIL) {
            {
              FreeCell_0_sysvq0asl** sharedHead_2 = (&(*(*c_34).Q.owner_0).sharedFreeLists_0.a[((NI)s_114)]);
              FreeCell_0_sysvq0asl* X60Qx_92 = __atomic_load_n(sharedHead_2, __ATOMIC_RELAXED);
              if  ((!(X60Qx_92 == NIM_NIL))) {
                {
                  FreeCell_0_sysvq0asl* X60Qx_93 = __atomic_exchange_n(sharedHead_2, NIM_NIL, __ATOMIC_ACQUIRE);
                  (*c_34).freeList_0 = X60Qx_93;}}
              ;
              if  ((!((*c_34).freeList_0 == NIM_NIL))) {
                {
                  compensateCounters_0_sysvq0asl(a_43, c_34, size_47);}}
              ;}}
          ;
          if  (size_47 <= ((NI64)(*c_34).free_0)) {
            {
              listAdd_0_Ik4wxhz_sysvq0asl((&(*a_43).freeSmallChunks_0.a[((NI)s_114)]), c_34);}}
          ;
          result_99 = ((void*)((NI64)(((NI64)((void*)((void*)(&(*c_34).data_0)))) + alignOff_1)));}}
      else {
        {
          if  ((*c_34).freeList_0 == NIM_NIL) {
            {
              NI64 X60Qx_94 = plusQpercentQ_3_sysvq0asl(((NI64)(&(*c_34).data_0)), ((NI64)(*c_34).acc_0));
              result_99 = ((void*)X60Qx_94);
              (*c_34).acc_0 = ((NU32)((*c_34).acc_0 + ((NU32)size_47)));}}
          else {
            {
              result_99 = ((void*)(*c_34).freeList_0);
              (*c_34).freeList_0 = (*(*c_34).freeList_0).next_0;
              BaseChunk_0_sysvq0asl* X60Qx_95 = pageAddr_0_sysvq0asl(result_99);
              if  ((!(((SmallChunk_0_sysvq0asl*)X60Qx_95) == c_34))) {
                {
                  (*c_34).foreignCells_0 = ((NI32)((*c_34).foreignCells_0 - ((NI32)IL64(1))));}}
              else {
                {
                  }}
              ;}}
          ;
          (*c_34).free_0 = ((NI32)((*c_34).free_0 - ((NI32)size_47)));
          if  ((*c_34).freeList_0 == NIM_NIL) {
            {
              FreeCell_0_sysvq0asl** sharedHead_3 = (&(*(*c_34).Q.owner_0).sharedFreeLists_0.a[((NI)s_114)]);
              FreeCell_0_sysvq0asl* X60Qx_96 = __atomic_load_n(sharedHead_3, __ATOMIC_RELAXED);
              if  ((!(X60Qx_96 == NIM_NIL))) {
                {
                  FreeCell_0_sysvq0asl* X60Qx_97 = __atomic_exchange_n(sharedHead_3, NIM_NIL, __ATOMIC_ACQUIRE);
                  (*c_34).freeList_0 = X60Qx_97;}}
              ;
              if  ((!((*c_34).freeList_0 == NIM_NIL))) {
                {
                  compensateCounters_0_sysvq0asl(a_43, c_34, size_47);}}
              ;}}
          ;
          if  (((NI64)(*c_34).free_0) < size_47) {
            {
              listRemove_0_Ibzev091_sysvq0asl((&(*a_43).freeSmallChunks_0.a[((NI)s_114)]), c_34);}}
          ;}}
      ;
      NI64* X60Qdesugar_11 = (&(*a_43).occ_0);
      (*X60Qdesugar_11) = ((NI64)((*X60Qdesugar_11) + size_47));}}
  else {
    {
      freeDeferredObjects_0_sysvq0asl(a_43);
      NI64 alignPad_1 = IL64(0);
      size_47 = ((NI64)(((NI64)(requestedSize_0 + sizeof(BigChunk_0_sysvq0asl))) + alignPad_1));
      BigChunk_0_sysvq0asl* X60Qx_98;
      if  (((NI64)IL64(1056964609)) <= size_47) {
        {
          BigChunk_0_sysvq0asl* X60Qx_99 = getHugeChunk_0_sysvq0asl(a_43, size_47);
          X60Qx_98 = X60Qx_99;}}
      else {
        {
          BigChunk_0_sysvq0asl* X60Qx_100 = getBigChunk_0_sysvq0asl(a_43, size_47);
          X60Qx_98 = X60Qx_100;}}
      ;
      BigChunk_0_sysvq0asl* c_35 = X60Qx_98;
      result_99 = ((void*)((NI64)(((NI64)((void*)((void*)(&(*c_35).data_0)))) + alignPad_1)));
      (*c_35).prev_0 = ((BigChunk_0_sysvq0asl*)result_99);
      NI64* X60Qdesugar_12 = (&(*a_43).occ_0);
      (*X60Qdesugar_12) = ((NI64)((*X60Qdesugar_12) + (*c_35).Q.size_0));}}
  ;
  return result_99;}
static inline void deallocOwnedCell_0_sysvq0asl(MemRegion_0_sysvq0asl* a_46, SmallChunk_0_sysvq0asl* c_13, FreeCell_0_sysvq0asl* f_2){
  NI64 s_116 = (*c_13).Q.size_0;
  NI64* X60Qdesugar_15 = (&(*a_46).occ_0);
  (*X60Qdesugar_15) = ((NI64)((*X60Qdesugar_15) - s_116));
  SmallChunk_0_sysvq0asl* activeChunk_0 = (*a_46).freeSmallChunks_0.a[((NI)((NI64)(((NI64)s_116) >> ((NU64)((NI64)IL64(4))))))];
  if  (activeChunk_0 == NIM_NIL) {
    goto XC2QXB4Qcl_3;}
  ;
  XC2QXB4Qcz_5: ;
  if  (c_13 == activeChunk_0) {
    goto XC2QXB4Qcl_3;}
  ;
  XC2QXB4Qcz_4: ;
  if  ((!((*activeChunk_0).chunkAlignOff_0 == (*c_13).chunkAlignOff_0))) {
    goto XC2QXB4Qcl_3;}
  ;
  XC2QXB4Qct_1: ;
  {
    (*f_2).next_0 = (*activeChunk_0).freeList_0;
    (*activeChunk_0).freeList_0 = f_2;
    (*activeChunk_0).free_0 = ((NI32)((*activeChunk_0).free_0 + ((NI32)s_116)));
    (*activeChunk_0).foreignCells_0 = ((NI32)((*activeChunk_0).foreignCells_0 + ((NI32)IL64(1))));}
  goto XC2QXB4Qce_2;
  XC2QXB4Qcl_3: ;
  {
    (*f_2).next_0 = (*c_13).freeList_0;
    (*c_13).freeList_0 = f_2;
    if  (((NI64)(*c_13).free_0) < s_116) {
      {
        listAdd_0_Ik4wxhz_sysvq0asl((&(*a_46).freeSmallChunks_0.a[((NI)((NI64)(((NI64)s_116) >> ((NU64)((NI64)IL64(4))))))]), c_13);
        (*c_13).free_0 = ((NI32)((*c_13).free_0 + ((NI32)s_116)));}}
    else {
      {
        (*c_13).free_0 = ((NI32)((*c_13).free_0 + ((NI32)s_116)));}}
    ;}
  XC2QXB4Qce_2: ;}
void nimAllocThreadInit_0_sysvq0asl(void){
  acquireMemRegion_0_sysvq0asl((&allocator_0_sysvq0asl));}
void* alloc_1_sysvq0asl(NI64 size_32){
  void* result_115;
  {
    {
      result_115 = rawAlloc_0_sysvq0asl((&allocator_0_sysvq0asl), size_32);
      returnLabelX60Qh_820: ;}}
  return result_115;}
void* alloc0_1_sysvq0asl(NI64 size_33){
  void* result_116;
  {
    {
      {
        {
          result_116 = rawAlloc_0_sysvq0asl((&allocator_0_sysvq0asl), size_33);
          returnLabelX60Qh_828: ;}}
      if  ((!(result_116 == NIM_NIL))) {
        {
          {
            {
              memset(result_116, ((int)IL64(0)), ((size_t)size_33));
              returnLabelX60Qh_831: ;}}}}
      ;
      returnLabelX60Qh_824: ;}}
  return result_116;}
void* realloc_1_sysvq0asl(void* p_27, NI64 size_34){
  void* result_117;
  {
    {
      result_117 = NIM_NIL;
      if  (IL64(0) < size_34) {
        {
          {
            {
              result_117 = rawAlloc_0_sysvq0asl((&allocator_0_sysvq0asl), size_34);
              returnLabelX60Qh_845: ;}}
          if  (result_117 == NIM_NIL) {
            goto XC2QXB4QceX60Qh_840;}
          ;
          XC2QXB4QczX60Qh_836: ;
          if  (p_27 == NIM_NIL) {
            goto XC2QXB4QceX60Qh_840;}
          ;
          XC2QXB4QctX60Qh_837: ;
          {
            NI64 X60QxX60Qh_838;
            {
              {
                BaseChunk_0_sysvq0asl* cX60Qh_848;
                {
                  {
                    cX60Qh_848 = ((BaseChunk_0_sysvq0asl*)((NI64)(((NI64)p_27) & ((NI64) ~ ((NI64)IL64(4095))))));
                    returnLabelX60Qh_853: ;}}
                X60QxX60Qh_838 = (*cX60Qh_848).size_0;
                if  ((!((*cX60Qh_848).size_0 <= ((NI64)(((NI64)IL64(4096)) - sizeof(SmallChunk_0_sysvq0asl)))))) {
                  {
                    X60QxX60Qh_838 = ((NI64)(X60QxX60Qh_838 - sizeof(BigChunk_0_sysvq0asl)));}}
                ;
                returnLabelX60Qh_850: ;}}
            NI64 X60QxX60Qh_839;
            {
              {
                if  (X60QxX60Qh_838 <= size_34) {
                  {
                    X60QxX60Qh_839 = X60QxX60Qh_838;}}
                else {
                  {
                    X60QxX60Qh_839 = size_34;}}
                ;
                returnLabelX60Qh_859: ;}}
            {
              {
                memcpy(result_117, p_27, ((size_t)X60QxX60Qh_839));
                returnLabelX60Qh_863: ;}}
            {
              {
                {
                  {
                    BaseChunk_0_sysvq0asl* cX60Qh_869;
                    {
                      {
                        cX60Qh_869 = ((BaseChunk_0_sysvq0asl*)((NI64)(((NI64)p_27) & ((NI64) ~ ((NI64)IL64(4095))))));
                        returnLabelX60Qh_879: ;}}
                    if  ((*cX60Qh_869).size_0 <= ((NI64)(((NI64)IL64(4096)) - sizeof(SmallChunk_0_sysvq0asl)))) {
                      {
                        SmallChunk_0_sysvq0asl* cX60Qh_871 = ((SmallChunk_0_sysvq0asl*)cX60Qh_869);
                        NI64 sX60Qh_872 = (*cX60Qh_871).Q.size_0;
                        FreeCell_0_sysvq0asl* fX60Qh_873 = ((FreeCell_0_sysvq0asl*)p_27);
                        RegionHandle_0_sysvq0asl* ownerX60Qh_874 = (*cX60Qh_871).Q.owner_0;
                        if  (ownerX60Qh_874 == (*(&allocator_0_sysvq0asl)).regionHandle_0) {
                          {
                            deallocOwnedCell_0_sysvq0asl((&allocator_0_sysvq0asl), cX60Qh_871, fX60Qh_873);}}
                        else {
                          {
                            addToSharedFreeList_0_sysvq0asl(ownerX60Qh_874, fX60Qh_873, ((NI64)(((NI64)sX60Qh_872) >> ((NU64)((NI64)IL64(4))))));}}
                        ;}}
                    else {
                      {
                        RegionHandle_0_sysvq0asl* ownerX60Qh_875 = (*cX60Qh_869).owner_0;
                        if  (ownerX60Qh_875 == (*(&allocator_0_sysvq0asl)).regionHandle_0) {
                          {
                            deallocBigChunk_0_sysvq0asl((&allocator_0_sysvq0asl), ((BigChunk_0_sysvq0asl*)cX60Qh_869));}}
                        else {
                          {
                            addToSharedFreeListBigChunks_0_sysvq0asl(ownerX60Qh_875, ((BigChunk_0_sysvq0asl*)cX60Qh_869));}}
                        ;}}
                    ;
                    returnLabelX60Qh_876: ;}}
                returnLabelX60Qh_866: ;}}}
          XC2QXB4QceX60Qh_840: ;}}
      else {
        {
          if  ((!(p_27 == NIM_NIL))) {
            {
              {
                {
                  {
                    {
                      BaseChunk_0_sysvq0asl* cX60Qh_886;
                      {
                        {
                          cX60Qh_886 = ((BaseChunk_0_sysvq0asl*)((NI64)(((NI64)p_27) & ((NI64) ~ ((NI64)IL64(4095))))));
                          returnLabelX60Qh_896: ;}}
                      if  ((*cX60Qh_886).size_0 <= ((NI64)(((NI64)IL64(4096)) - sizeof(SmallChunk_0_sysvq0asl)))) {
                        {
                          SmallChunk_0_sysvq0asl* cX60Qh_888 = ((SmallChunk_0_sysvq0asl*)cX60Qh_886);
                          NI64 sX60Qh_889 = (*cX60Qh_888).Q.size_0;
                          FreeCell_0_sysvq0asl* fX60Qh_890 = ((FreeCell_0_sysvq0asl*)p_27);
                          RegionHandle_0_sysvq0asl* ownerX60Qh_891 = (*cX60Qh_888).Q.owner_0;
                          if  (ownerX60Qh_891 == (*(&allocator_0_sysvq0asl)).regionHandle_0) {
                            {
                              deallocOwnedCell_0_sysvq0asl((&allocator_0_sysvq0asl), cX60Qh_888, fX60Qh_890);}}
                          else {
                            {
                              addToSharedFreeList_0_sysvq0asl(ownerX60Qh_891, fX60Qh_890, ((NI64)(((NI64)sX60Qh_889) >> ((NU64)((NI64)IL64(4))))));}}
                          ;}}
                      else {
                        {
                          RegionHandle_0_sysvq0asl* ownerX60Qh_892 = (*cX60Qh_886).owner_0;
                          if  (ownerX60Qh_892 == (*(&allocator_0_sysvq0asl)).regionHandle_0) {
                            {
                              deallocBigChunk_0_sysvq0asl((&allocator_0_sysvq0asl), ((BigChunk_0_sysvq0asl*)cX60Qh_886));}}
                          else {
                            {
                              addToSharedFreeListBigChunks_0_sysvq0asl(ownerX60Qh_892, ((BigChunk_0_sysvq0asl*)cX60Qh_886));}}
                          ;}}
                      ;
                      returnLabelX60Qh_893: ;}}
                  returnLabelX60Qh_883: ;}}}}
          ;}}
      ;
      returnLabelX60Qh_841: ;}}
  return result_117;}
void dealloc_1_sysvq0asl(void* p_28){
  {
    {
      {
        {
          BaseChunk_0_sysvq0asl* cX60Qh_903;
          {
            {
              cX60Qh_903 = ((BaseChunk_0_sysvq0asl*)((NI64)(((NI64)p_28) & ((NI64) ~ ((NI64)IL64(4095))))));
              returnLabelX60Qh_913: ;}}
          if  ((*cX60Qh_903).size_0 <= ((NI64)(((NI64)IL64(4096)) - sizeof(SmallChunk_0_sysvq0asl)))) {
            {
              SmallChunk_0_sysvq0asl* cX60Qh_905 = ((SmallChunk_0_sysvq0asl*)cX60Qh_903);
              NI64 sX60Qh_906 = (*cX60Qh_905).Q.size_0;
              FreeCell_0_sysvq0asl* fX60Qh_907 = ((FreeCell_0_sysvq0asl*)p_28);
              RegionHandle_0_sysvq0asl* ownerX60Qh_908 = (*cX60Qh_905).Q.owner_0;
              if  (ownerX60Qh_908 == (*(&allocator_0_sysvq0asl)).regionHandle_0) {
                {
                  deallocOwnedCell_0_sysvq0asl((&allocator_0_sysvq0asl), cX60Qh_905, fX60Qh_907);}}
              else {
                {
                  {
                    NI64 sizeX60Qh_917 = ((NI64)(((NI64)sX60Qh_906) >> ((NU64)((NI64)IL64(4)))));
                    {
                      while  (NIM_TRUE) {
                        FreeCell_0_sysvq0asl* X60QxX60Qh_918 = __atomic_load_n((&(*ownerX60Qh_908).sharedFreeLists_0.a[((NI)sizeX60Qh_917)]), __ATOMIC_RELAXED);
                        __atomic_store_n((&(*fX60Qh_907).next_0), X60QxX60Qh_918, __ATOMIC_RELAXED);
                        NB8 X60QxX60Qh_919 = __atomic_compare_exchange_n((&(*ownerX60Qh_908).sharedFreeLists_0.a[((NI)sizeX60Qh_917)]), (&(*fX60Qh_907).next_0), fX60Qh_907, NIM_TRUE, __ATOMIC_RELEASE, __ATOMIC_RELAXED);
                        if  (X60QxX60Qh_919) {
                          {
                            goto XC2QXB4QlxX60Qh_920;}}
                        ;}
                      XC2QXB4QlxX60Qh_920: ;
                      returnLabelX60Qh_921: ;}}}}
              ;}}
          else {
            {
              RegionHandle_0_sysvq0asl* ownerX60Qh_909 = (*cX60Qh_903).owner_0;
              if  (ownerX60Qh_909 == (*(&allocator_0_sysvq0asl)).regionHandle_0) {
                {
                  {
                    BigChunk_0_sysvq0asl* cX60Qh_923 = ((BigChunk_0_sysvq0asl*)cX60Qh_903);
                    {
                      NI64* X60QdesugarX60Qh_924 = (&(*(&allocator_0_sysvq0asl)).occ_0);
                      (*X60QdesugarX60Qh_924) = ((NI64)((*X60QdesugarX60Qh_924) - (*cX60Qh_923).Q.size_0));
                      (*cX60Qh_923).prev_0 = NIM_NIL;
                      if  (((NI64)IL64(1056964609)) <= (*cX60Qh_923).Q.size_0) {
                        {
                          freeHugeChunk_0_sysvq0asl((&allocator_0_sysvq0asl), cX60Qh_923);}}
                      else {
                        {
                          freeBigChunk_0_sysvq0asl((&allocator_0_sysvq0asl), cX60Qh_923);}}
                      ;
                      returnLabelX60Qh_925: ;}}}}
              else {
                {
                  {
                    BigChunk_0_sysvq0asl* cX60Qh_927 = ((BigChunk_0_sysvq0asl*)cX60Qh_903);
                    {
                      BigChunk_0_sysvq0asl* X60QxX60Qh_928 = __atomic_load_n((&(*ownerX60Qh_909).sharedFreeListBigChunks_0), __ATOMIC_RELAXED);
                      __atomic_store_n((&(*cX60Qh_927).next_0), X60QxX60Qh_928, __ATOMIC_RELAXED);
                      NB8 X60QxX60Qh_929 = __atomic_compare_exchange_n((&(*ownerX60Qh_909).sharedFreeListBigChunks_0), (&(*cX60Qh_927).next_0), cX60Qh_927, NIM_TRUE, __ATOMIC_RELEASE, __ATOMIC_RELAXED);
                      if  (X60QxX60Qh_929) {
                        {
                          goto XC2QXB4QlxX60Qh_930;}}
                      ;
                      while  (NIM_TRUE) {
                        X60QxX60Qh_928 = __atomic_load_n((&(*ownerX60Qh_909).sharedFreeListBigChunks_0), __ATOMIC_RELAXED);
                        __atomic_store_n((&(*cX60Qh_927).next_0), X60QxX60Qh_928, __ATOMIC_RELAXED);
                        X60QxX60Qh_929 = __atomic_compare_exchange_n((&(*ownerX60Qh_909).sharedFreeListBigChunks_0), (&(*cX60Qh_927).next_0), cX60Qh_927, NIM_TRUE, __ATOMIC_RELEASE, __ATOMIC_RELAXED);
                        if (!((!X60QxX60Qh_929))) break;}
                      XC2QXB4QlxX60Qh_930: ;
                      returnLabelX60Qh_931: ;}}}}
              ;}}
          ;
          returnLabelX60Qh_910: ;}}
      returnLabelX60Qh_900: ;}}}
NI64 allocatedSize_0_sysvq0asl(void* p_29){
  NI64 result_118;
  {
    {
      BaseChunk_0_sysvq0asl* cX60Qh_934;
      {
        {
          cX60Qh_934 = ((BaseChunk_0_sysvq0asl*)((NI64)(((NI64)p_29) & ((NI64) ~ ((NI64)IL64(4095))))));
          returnLabelX60Qh_939: ;}}
      result_118 = (*cX60Qh_934).size_0;
      if  ((!((*cX60Qh_934).size_0 <= ((NI64)(((NI64)IL64(4096)) - sizeof(SmallChunk_0_sysvq0asl)))))) {
        {
          result_118 = ((NI64)(result_118 - sizeof(BigChunk_0_sysvq0asl)));}}
      ;
      returnLabelX60Qh_936: ;}}
  return result_118;}
void* allocFixed_0_sysvq0asl(NI64 size_35){
  void* result_127;
  {
    {
      {
        {
          result_127 = rawAlloc_0_sysvq0asl((&allocator_0_sysvq0asl), size_35);
          returnLabelX60Qh_1024: ;}}
      returnLabelX60Qh_1020: ;}}
  return result_127;}
void deallocFixed_0_sysvq0asl(void* p_30){
  {
    {
      {
        {
          {
            {
              BaseChunk_0_sysvq0asl* cX60Qh_1032;
              {
                {
                  cX60Qh_1032 = ((BaseChunk_0_sysvq0asl*)((NI64)(((NI64)p_30) & ((NI64) ~ ((NI64)IL64(4095))))));
                  returnLabelX60Qh_1042: ;}}
              if  ((*cX60Qh_1032).size_0 <= ((NI64)(((NI64)IL64(4096)) - sizeof(SmallChunk_0_sysvq0asl)))) {
                {
                  SmallChunk_0_sysvq0asl* cX60Qh_1034 = ((SmallChunk_0_sysvq0asl*)cX60Qh_1032);
                  NI64 sX60Qh_1035 = (*cX60Qh_1034).Q.size_0;
                  FreeCell_0_sysvq0asl* fX60Qh_1036 = ((FreeCell_0_sysvq0asl*)p_30);
                  RegionHandle_0_sysvq0asl* ownerX60Qh_1037 = (*cX60Qh_1034).Q.owner_0;
                  if  (ownerX60Qh_1037 == (*(&allocator_0_sysvq0asl)).regionHandle_0) {
                    {
                      deallocOwnedCell_0_sysvq0asl((&allocator_0_sysvq0asl), cX60Qh_1034, fX60Qh_1036);}}
                  else {
                    {
                      addToSharedFreeList_0_sysvq0asl(ownerX60Qh_1037, fX60Qh_1036, ((NI64)(((NI64)sX60Qh_1035) >> ((NU64)((NI64)IL64(4))))));}}
                  ;}}
              else {
                {
                  RegionHandle_0_sysvq0asl* ownerX60Qh_1038 = (*cX60Qh_1032).owner_0;
                  if  (ownerX60Qh_1038 == (*(&allocator_0_sysvq0asl)).regionHandle_0) {
                    {
                      deallocBigChunk_0_sysvq0asl((&allocator_0_sysvq0asl), ((BigChunk_0_sysvq0asl*)cX60Qh_1032));}}
                  else {
                    {
                      addToSharedFreeListBigChunks_0_sysvq0asl(ownerX60Qh_1038, ((BigChunk_0_sysvq0asl*)cX60Qh_1032));}}
                  ;}}
              ;
              returnLabelX60Qh_1039: ;}}
          returnLabelX60Qh_1029: ;}}
      returnLabelX60Qh_1026: ;}}}
N_NIMCALL(void, continueAfterOutOfMem_0_sysvq0asl)(NI64 size_36){
  if  (missingBytes_0_sysvq0asl < ((NI64)(((NI64)IL64(9223372036854775807)) - size_36))) {
    {
      missingBytes_0_sysvq0asl = ((NI64)(missingBytes_0_sysvq0asl + size_36));}}
  else {
    {
      missingBytes_0_sysvq0asl = ((NI64)IL64(9223372036854775807));}}
  ;}
static inline void seqFenceExit_0_sysvq0asl(NB8 fenced_0){
  }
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
static inline NI64 ssLenOf_0_sysvq0asl(NU64 bytes_2){
  NI64 result_153;
  result_153 = ((NI64)((NU64)(bytes_2 & 255ull)));
  return result_153;}
static inline NC8* rawData_1_sysvq0asl(string_0_sysvq0asl* s_37){
  NC8* result_154;
  NI64 X60Qx_128;
  {
    {
      X60Qx_128 = ((NI64)((NU64)((*s_37).bytes_0 & 255ull)));
      returnLabelX60Qh_1051: ;}}
  if  (((NI64)IL64(14)) < X60Qx_128) {
    {
      result_154 = ((NC8*)(&(*(*s_37).more_0).data_0[IL64(0)]));}}
  else {
    {
      result_154 = ((NC8*)((NU64)(((NU64)(&(*s_37).bytes_0)) + 1ull)));}}
  ;
  return result_154;}
NI64 len_4_sysvq0asl(string_0_sysvq0asl s_38){
  NI64 result_156;
  {
    {
      result_156 = ((NI64)((NU64)(s_38.bytes_0 & 255ull)));
      returnLabelX60Qh_1054: ;}}
  if  (((NI64)IL64(14)) < result_156) {
    {
      result_156 = (*s_38.more_0).fullLen_0;}}
  ;
  return result_156;}
NI64 high_4_sysvq0asl(string_0_sysvq0asl s_39){
  NI64 result_157;
  NI64 X60Qx_129;
  {
    {
      {
        {
          X60Qx_129 = ((NI64)((NU64)(s_39.bytes_0 & 255ull)));
          returnLabelX60Qh_1060: ;}}
      if  (((NI64)IL64(14)) < X60Qx_129) {
        {
          X60Qx_129 = (*s_39.more_0).fullLen_0;}}
      ;
      returnLabelX60Qh_1057: ;}}
  result_157 = ((NI64)(X60Qx_129 - IL64(1)));
  return result_157;}
N_NOINLINE NU64 hashStrLong_0_sysvq0asl(NU64 v_2, NI64 sl_4, LongString_0_sysvq0asl* more_0){
  NU64 result_161;
  result_161 = 0ull;
  if  (sl_4 <= ((NI64)IL64(14))) {
    {
      NU64 ww_2 = v_2;
      NU64 r_5 = ((NU64)(result_161 + ((NU64)(ww_2 & 255ull))));
      r_5 = ((NU64)(r_5 + ((NU64)(r_5 << IL64(10)))));
      r_5 = ((NU64)(r_5 ^ ((NU64)(r_5 >> IL64(6)))));
      result_161 = r_5;
      NU64 r_6 = ((NU64)(result_161 + ((NU64)(((NU64)(ww_2 >> 8ull)) & 255ull))));
      r_6 = ((NU64)(r_6 + ((NU64)(r_6 << IL64(10)))));
      r_6 = ((NU64)(r_6 ^ ((NU64)(r_6 >> IL64(6)))));
      result_161 = r_6;
      NU64 r_7 = ((NU64)(result_161 + ((NU64)(((NU64)(ww_2 >> 16ull)) & 255ull))));
      r_7 = ((NU64)(r_7 + ((NU64)(r_7 << IL64(10)))));
      r_7 = ((NU64)(r_7 ^ ((NU64)(r_7 >> IL64(6)))));
      result_161 = r_7;
      NU64 r_8 = ((NU64)(result_161 + ((NU64)(((NU64)(ww_2 >> 24ull)) & 255ull))));
      r_8 = ((NU64)(r_8 + ((NU64)(r_8 << IL64(10)))));
      r_8 = ((NU64)(r_8 ^ ((NU64)(r_8 >> IL64(6)))));
      result_161 = r_8;
      NU64 r_9 = ((NU64)(result_161 + ((NU64)(((NU64)(ww_2 >> 32ull)) & 255ull))));
      r_9 = ((NU64)(r_9 + ((NU64)(r_9 << IL64(10)))));
      r_9 = ((NU64)(r_9 ^ ((NU64)(r_9 >> IL64(6)))));
      result_161 = r_9;
      NU64 r_10 = ((NU64)(result_161 + ((NU64)(((NU64)(ww_2 >> 40ull)) & 255ull))));
      r_10 = ((NU64)(r_10 + ((NU64)(r_10 << IL64(10)))));
      r_10 = ((NU64)(r_10 ^ ((NU64)(r_10 >> IL64(6)))));
      result_161 = r_10;
      NU64 r_11 = ((NU64)(result_161 + ((NU64)(((NU64)(ww_2 >> 48ull)) & 255ull))));
      r_11 = ((NU64)(r_11 + ((NU64)(r_11 << IL64(10)))));
      r_11 = ((NU64)(r_11 ^ ((NU64)(r_11 >> IL64(6)))));
      result_161 = r_11;
      NU64 ww_3 = ((NU64)more_0);
      NI64 nn_1 = ((NI64)(sl_4 - ((NI64)IL64(7))));
      if  (IL64(1) <= nn_1) {
        {
          NU64 r_12 = ((NU64)(result_161 + ((NU64)(ww_3 & 255ull))));
          r_12 = ((NU64)(r_12 + ((NU64)(r_12 << IL64(10)))));
          r_12 = ((NU64)(r_12 ^ ((NU64)(r_12 >> IL64(6)))));
          result_161 = r_12;}}
      ;
      if  (IL64(2) <= nn_1) {
        {
          NU64 r_13 = ((NU64)(result_161 + ((NU64)(((NU64)(ww_3 >> 8ull)) & 255ull))));
          r_13 = ((NU64)(r_13 + ((NU64)(r_13 << IL64(10)))));
          r_13 = ((NU64)(r_13 ^ ((NU64)(r_13 >> IL64(6)))));
          result_161 = r_13;}}
      ;
      if  (IL64(3) <= nn_1) {
        {
          NU64 r_14 = ((NU64)(result_161 + ((NU64)(((NU64)(ww_3 >> 16ull)) & 255ull))));
          r_14 = ((NU64)(r_14 + ((NU64)(r_14 << IL64(10)))));
          r_14 = ((NU64)(r_14 ^ ((NU64)(r_14 >> IL64(6)))));
          result_161 = r_14;}}
      ;
      if  (IL64(4) <= nn_1) {
        {
          NU64 r_15 = ((NU64)(result_161 + ((NU64)(((NU64)(ww_3 >> 24ull)) & 255ull))));
          r_15 = ((NU64)(r_15 + ((NU64)(r_15 << IL64(10)))));
          r_15 = ((NU64)(r_15 ^ ((NU64)(r_15 >> IL64(6)))));
          result_161 = r_15;}}
      ;
      if  (IL64(5) <= nn_1) {
        {
          NU64 r_16 = ((NU64)(result_161 + ((NU64)(((NU64)(ww_3 >> 32ull)) & 255ull))));
          r_16 = ((NU64)(r_16 + ((NU64)(r_16 << IL64(10)))));
          r_16 = ((NU64)(r_16 ^ ((NU64)(r_16 >> IL64(6)))));
          result_161 = r_16;}}
      ;
      if  (IL64(6) <= nn_1) {
        {
          NU64 r_17 = ((NU64)(result_161 + ((NU64)(((NU64)(ww_3 >> 40ull)) & 255ull))));
          r_17 = ((NU64)(r_17 + ((NU64)(r_17 << IL64(10)))));
          r_17 = ((NU64)(r_17 ^ ((NU64)(r_17 >> IL64(6)))));
          result_161 = r_17;}}
      ;
      if  (IL64(7) <= nn_1) {
        {
          NU64 r_18 = ((NU64)(result_161 + ((NU64)(((NU64)(ww_3 >> 48ull)) & 255ull))));
          r_18 = ((NU64)(r_18 + ((NU64)(r_18 << IL64(10)))));
          r_18 = ((NU64)(r_18 ^ ((NU64)(r_18 >> IL64(6)))));
          result_161 = r_18;}}
      ;}}
  else {
    {
      NI64 n_12 = (*more_0).fullLen_0;
      if  (n_12 <= ((NI64)IL64(7))) {
        {
          NU64 ww_4 = v_2;
          NI64 nn_2 = n_12;
          if  (IL64(1) <= nn_2) {
            {
              NU64 r_19 = ((NU64)(result_161 + ((NU64)(ww_4 & 255ull))));
              r_19 = ((NU64)(r_19 + ((NU64)(r_19 << IL64(10)))));
              r_19 = ((NU64)(r_19 ^ ((NU64)(r_19 >> IL64(6)))));
              result_161 = r_19;}}
          ;
          if  (IL64(2) <= nn_2) {
            {
              NU64 r_20 = ((NU64)(result_161 + ((NU64)(((NU64)(ww_4 >> 8ull)) & 255ull))));
              r_20 = ((NU64)(r_20 + ((NU64)(r_20 << IL64(10)))));
              r_20 = ((NU64)(r_20 ^ ((NU64)(r_20 >> IL64(6)))));
              result_161 = r_20;}}
          ;
          if  (IL64(3) <= nn_2) {
            {
              NU64 r_21 = ((NU64)(result_161 + ((NU64)(((NU64)(ww_4 >> 16ull)) & 255ull))));
              r_21 = ((NU64)(r_21 + ((NU64)(r_21 << IL64(10)))));
              r_21 = ((NU64)(r_21 ^ ((NU64)(r_21 >> IL64(6)))));
              result_161 = r_21;}}
          ;
          if  (IL64(4) <= nn_2) {
            {
              NU64 r_22 = ((NU64)(result_161 + ((NU64)(((NU64)(ww_4 >> 24ull)) & 255ull))));
              r_22 = ((NU64)(r_22 + ((NU64)(r_22 << IL64(10)))));
              r_22 = ((NU64)(r_22 ^ ((NU64)(r_22 >> IL64(6)))));
              result_161 = r_22;}}
          ;
          if  (IL64(5) <= nn_2) {
            {
              NU64 r_23 = ((NU64)(result_161 + ((NU64)(((NU64)(ww_4 >> 32ull)) & 255ull))));
              r_23 = ((NU64)(r_23 + ((NU64)(r_23 << IL64(10)))));
              r_23 = ((NU64)(r_23 ^ ((NU64)(r_23 >> IL64(6)))));
              result_161 = r_23;}}
          ;
          if  (IL64(6) <= nn_2) {
            {
              NU64 r_24 = ((NU64)(result_161 + ((NU64)(((NU64)(ww_4 >> 40ull)) & 255ull))));
              r_24 = ((NU64)(r_24 + ((NU64)(r_24 << IL64(10)))));
              r_24 = ((NU64)(r_24 ^ ((NU64)(r_24 >> IL64(6)))));
              result_161 = r_24;}}
          ;
          if  (IL64(7) <= nn_2) {
            {
              NU64 r_25 = ((NU64)(result_161 + ((NU64)(((NU64)(ww_4 >> 48ull)) & 255ull))));
              r_25 = ((NU64)(r_25 + ((NU64)(r_25 << IL64(10)))));
              r_25 = ((NU64)(r_25 ^ ((NU64)(r_25 >> IL64(6)))));
              result_161 = r_25;}}
          ;}}
      else {
        {
          NU64 ww_5 = v_2;
          NU64 r_26 = ((NU64)(result_161 + ((NU64)(ww_5 & 255ull))));
          r_26 = ((NU64)(r_26 + ((NU64)(r_26 << IL64(10)))));
          r_26 = ((NU64)(r_26 ^ ((NU64)(r_26 >> IL64(6)))));
          result_161 = r_26;
          NU64 r_27 = ((NU64)(result_161 + ((NU64)(((NU64)(ww_5 >> 8ull)) & 255ull))));
          r_27 = ((NU64)(r_27 + ((NU64)(r_27 << IL64(10)))));
          r_27 = ((NU64)(r_27 ^ ((NU64)(r_27 >> IL64(6)))));
          result_161 = r_27;
          NU64 r_28 = ((NU64)(result_161 + ((NU64)(((NU64)(ww_5 >> 16ull)) & 255ull))));
          r_28 = ((NU64)(r_28 + ((NU64)(r_28 << IL64(10)))));
          r_28 = ((NU64)(r_28 ^ ((NU64)(r_28 >> IL64(6)))));
          result_161 = r_28;
          NU64 r_29 = ((NU64)(result_161 + ((NU64)(((NU64)(ww_5 >> 24ull)) & 255ull))));
          r_29 = ((NU64)(r_29 + ((NU64)(r_29 << IL64(10)))));
          r_29 = ((NU64)(r_29 ^ ((NU64)(r_29 >> IL64(6)))));
          result_161 = r_29;
          NU64 r_30 = ((NU64)(result_161 + ((NU64)(((NU64)(ww_5 >> 32ull)) & 255ull))));
          r_30 = ((NU64)(r_30 + ((NU64)(r_30 << IL64(10)))));
          r_30 = ((NU64)(r_30 ^ ((NU64)(r_30 >> IL64(6)))));
          result_161 = r_30;
          NU64 r_31 = ((NU64)(result_161 + ((NU64)(((NU64)(ww_5 >> 40ull)) & 255ull))));
          r_31 = ((NU64)(r_31 + ((NU64)(r_31 << IL64(10)))));
          r_31 = ((NU64)(r_31 ^ ((NU64)(r_31 >> IL64(6)))));
          result_161 = r_31;
          NU64 r_32 = ((NU64)(result_161 + ((NU64)(((NU64)(ww_5 >> 48ull)) & 255ull))));
          r_32 = ((NU64)(r_32 + ((NU64)(r_32 << IL64(10)))));
          r_32 = ((NU64)(r_32 ^ ((NU64)(r_32 >> IL64(6)))));
          result_161 = r_32;
          NC8* p_54 = ((NC8*)((NU64)(((NU64)more_0) + ((NU64)((NI64)IL64(24))))));
          NI64 i_53 = ((NI64)IL64(7));
          if  (i_53 < n_12) {
            while  (NIM_TRUE) {
              {
                NU64 r_33 = ((NU64)(result_161 + ((NU64)p_54[i_53])));
                r_33 = ((NU64)(r_33 + ((NU64)(r_33 << IL64(10)))));
                r_33 = ((NU64)(r_33 ^ ((NU64)(r_33 >> IL64(6)))));
                result_161 = r_33;
                i_53 = ((NI64)(i_53 + IL64(1)));}
              if (!(i_53 < n_12)) break;}}
          ;
          XC2QXB4Qlx_1: ;}}
      ;}}
  ;
  return result_161;}
NU64 hashStr_0_sysvq0asl(string_0_sysvq0asl s_43){
  NU64 result_162;
  NU64 w_5 = s_43.bytes_0;
  NI64 sl_12;
  {
    {
      sl_12 = ((NI64)((NU64)(w_5 & 255ull)));
      returnLabelX60Qh_1066: ;}}
  result_162 = 0ull;
  if  (sl_12 <= ((NI64)IL64(7))) {
    {
      NU64 ww_6 = ((NU64)(w_5 >> IL64(8)));
      NI64 nn_3 = sl_12;
      if  (IL64(1) <= nn_3) {
        {
          NU64 r_34 = ((NU64)(result_162 + ((NU64)(ww_6 & 255ull))));
          r_34 = ((NU64)(r_34 + ((NU64)(r_34 << IL64(10)))));
          r_34 = ((NU64)(r_34 ^ ((NU64)(r_34 >> IL64(6)))));
          result_162 = r_34;}}
      ;
      if  (IL64(2) <= nn_3) {
        {
          NU64 r_35 = ((NU64)(result_162 + ((NU64)(((NU64)(ww_6 >> 8ull)) & 255ull))));
          r_35 = ((NU64)(r_35 + ((NU64)(r_35 << IL64(10)))));
          r_35 = ((NU64)(r_35 ^ ((NU64)(r_35 >> IL64(6)))));
          result_162 = r_35;}}
      ;
      if  (IL64(3) <= nn_3) {
        {
          NU64 r_36 = ((NU64)(result_162 + ((NU64)(((NU64)(ww_6 >> 16ull)) & 255ull))));
          r_36 = ((NU64)(r_36 + ((NU64)(r_36 << IL64(10)))));
          r_36 = ((NU64)(r_36 ^ ((NU64)(r_36 >> IL64(6)))));
          result_162 = r_36;}}
      ;
      if  (IL64(4) <= nn_3) {
        {
          NU64 r_37 = ((NU64)(result_162 + ((NU64)(((NU64)(ww_6 >> 24ull)) & 255ull))));
          r_37 = ((NU64)(r_37 + ((NU64)(r_37 << IL64(10)))));
          r_37 = ((NU64)(r_37 ^ ((NU64)(r_37 >> IL64(6)))));
          result_162 = r_37;}}
      ;
      if  (IL64(5) <= nn_3) {
        {
          NU64 r_38 = ((NU64)(result_162 + ((NU64)(((NU64)(ww_6 >> 32ull)) & 255ull))));
          r_38 = ((NU64)(r_38 + ((NU64)(r_38 << IL64(10)))));
          r_38 = ((NU64)(r_38 ^ ((NU64)(r_38 >> IL64(6)))));
          result_162 = r_38;}}
      ;
      if  (IL64(6) <= nn_3) {
        {
          NU64 r_39 = ((NU64)(result_162 + ((NU64)(((NU64)(ww_6 >> 40ull)) & 255ull))));
          r_39 = ((NU64)(r_39 + ((NU64)(r_39 << IL64(10)))));
          r_39 = ((NU64)(r_39 ^ ((NU64)(r_39 >> IL64(6)))));
          result_162 = r_39;}}
      ;
      if  (IL64(7) <= nn_3) {
        {
          NU64 r_40 = ((NU64)(result_162 + ((NU64)(((NU64)(ww_6 >> 48ull)) & 255ull))));
          r_40 = ((NU64)(r_40 + ((NU64)(r_40 << IL64(10)))));
          r_40 = ((NU64)(r_40 ^ ((NU64)(r_40 >> IL64(6)))));
          result_162 = r_40;}}
      ;}}
  else {
    {
      result_162 = hashStrLong_0_sysvq0asl(((NU64)(w_5 >> IL64(8))), sl_12, s_43.more_0);}}
  ;
  NU64 r_41 = ((NU64)(result_162 + ((NU64)(result_162 << IL64(3)))));
  r_41 = ((NU64)(r_41 ^ ((NU64)(r_41 >> IL64(11)))));
  r_41 = ((NU64)(r_41 + ((NU64)(r_41 << IL64(15)))));
  result_162 = r_41;
  return result_162;}
NC8* readRawData_0_sysvq0asl(string_0_sysvq0asl* s_44, NI64 start_1){
  NC8* result_163;
  NI64 X60Qx_131;
  {
    {
      X60Qx_131 = ((NI64)((NU64)((*s_44).bytes_0 & 255ull)));
      returnLabelX60Qh_1069: ;}}
  if  (((NI64)IL64(14)) < X60Qx_131) {
    {
      result_163 = ((NC8*)((NU64)(((NU64)(&(*(*s_44).more_0).data_0[IL64(0)])) + ((NU64)start_1))));}}
  else {
    {
      result_163 = ((NC8*)((NU64)(((NU64)((NC8*)((NU64)(((NU64)(&(*s_44).bytes_0)) + 1ull)))) + ((NU64)start_1))));}}
  ;
  return result_163;}
static inline void nimStrWasMoved(string_0_sysvq0asl* s_48){
  (*s_48).bytes_0 = ((NU64)IL64(0));}
N_NOINLINE void destroyHeapStr_0_sysvq0asl(LongString_0_sysvq0asl* more_1){
  NB8 X60Qx_134 = arcDec_0_sysvq0asl((&(*more_1).rc_0));
  if  (X60Qx_134) {
    {
      dealloc_1_sysvq0asl(((void*)more_1));}}
  ;}
void nimStrDestroy(string_0_sysvq0asl s_49){
  NI64 X60Qx_135;
  {
    {
      X60Qx_135 = ((NI64)((NU64)(s_49.bytes_0 & 255ull)));
      returnLabelX60Qh_1072: ;}}
  if  (X60Qx_135 == ((NI64)IL64(255))) {
    {
      destroyHeapStr_0_sysvq0asl(s_49.more_0);}}
  ;}
static inline NB8 isUniqueHeap_0_sysvq0asl(string_0_sysvq0asl s_50){
  NB8 result_164;
  {
    {
      NI64 X60QxX60Qh_1075 = __atomic_load_n((&(*(&(*s_50.more_0).rc_0))), __ATOMIC_ACQUIRE);
      result_164 = (X60QxX60Qh_1075 == IL64(0));
      returnLabelX60Qh_1076: ;}}
  return result_164;}
void nimStrCopy(string_0_sysvq0asl* dest_18, string_0_sysvq0asl src_10){
  NI64 ssrc_0 = ssLenOf_0_sysvq0asl(src_10.bytes_0);
  if  (ssrc_0 <= ((NI64)IL64(14))) {
    NI64 sdest_0 = ssLenOf_0_sysvq0asl((*dest_18).bytes_0);
    if  (sdest_0 == ((NI64)IL64(255))) {
      NB8 X60Qx_136 = arcDec_0_sysvq0asl((&(*(*dest_18).more_0).rc_0));
      if  (X60Qx_136) {
        dealloc_1_sysvq0asl(((void*)(*dest_18).more_0));}
      ;}
    ;
    copyMem_0_sysvq0asl(((void*)(&(*dest_18).bytes_0)), ((void*)(&src_10.bytes_0)), sizeof(string_0_sysvq0asl));}
  else {
    if  ((&(*dest_18)) == (&src_10)) {
      return;}
    ;
    NI64 sdest_1 = ssLenOf_0_sysvq0asl((*dest_18).bytes_0);
    if  (sdest_1 == ((NI64)IL64(255))) {
      NB8 X60Qx_137 = arcDec_0_sysvq0asl((&(*(*dest_18).more_0).rc_0));
      if  (X60Qx_137) {
        dealloc_1_sysvq0asl(((void*)(*dest_18).more_0));}
      ;}
    ;
    if  (ssrc_0 == ((NI64)IL64(255))) {
      arcInc_0_sysvq0asl((&(*src_10.more_0).rc_0));}
    ;
    copyMem_0_sysvq0asl(((void*)(&(*dest_18).bytes_0)), ((void*)(&src_10.bytes_0)), sizeof(string_0_sysvq0asl));}
  ;}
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
static inline LongString_0_sysvq0asl* allocLong_0_sysvq0asl(NI64 cap_1){
  LongString_0_sysvq0asl* result_169;
  if  (((NI64)IL64(4611686018427387903)) < cap_1) {
    {
      result_169 = NIM_NIL;}}
  else {
    {
      NI64 X60Qx_140;
      {
        {
          if  (((NI64)IL64(7)) <= cap_1) {
            {
              X60Qx_140 = cap_1;}}
          else {
            {
              X60Qx_140 = ((NI64)IL64(7));}}
          ;
          returnLabelX60Qh_1092: ;}}
      void* X60Qx_141;
      {
        NI64 sizeX60Qh_1093 = ((NI64)(((NI64)IL64(24)) + X60Qx_140));
        {
          {
            {
              X60Qx_141 = rawAlloc_0_sysvq0asl((&allocator_0_sysvq0asl), sizeX60Qh_1093);
              returnLabelX60Qh_1099: ;}}
          returnLabelX60Qh_1095: ;}}
      result_169 = ((LongString_0_sysvq0asl*)X60Qx_141);}}
  ;
  return result_169;}
static inline NI64 growCap_0_sysvq0asl(NI64 newLen_6, NI64 grown_0){
  NI64 result_170;
  result_170 = grown_0;
  if  ((!(((NI64)IL64(4611686018427387903)) < result_170))) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qcz_3: ;
  if  ((!(newLen_6 <= ((NI64)IL64(4611686018427387903))))) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qct_1: ;
  {
    result_170 = ((NI64)IL64(4611686018427387903));}
  XC2QXB4Qce_2: ;
  return result_170;}
static inline void initLongString_0_sysvq0asl(LongString_0_sysvq0asl* p_31, NI64 len_6, NI64 cap_2){
  (*p_31).rc_0 = IL64(0);
  (*p_31).fullLen_0 = len_6;
  (*p_31).capImpl_0 = cap_2;}
static inline NI64 ssResize_0_sysvq0asl(NI64 old_0){
  NI64 result_171;
  NI64 X60Qx_142;
  if  (old_0 <= IL64(0)) {
    {
      X60Qx_142 = IL64(4);}}
  else {
    {
      if  (old_0 <= IL64(32767)) {
        {
          X60Qx_142 = ((NI64)(old_0 * IL64(2)));}}
      else {
        {
          X60Qx_142 = ((NI64)(((NI64)(old_0 / IL64(2))) + old_0));}}
      ;}}
  ;
  result_171 = X60Qx_142;
  return result_171;}
void ensureUniqueLong_0_sysvq0asl(string_0_sysvq0asl* s_52, NI64 oldLen_0, NI64 newLen_7){
  NI64 sl_13 = ssLenOf_0_sysvq0asl((*s_52).bytes_0);
  NB8 isHeap_0 = (sl_13 == ((NI64)IL64(255)));
  NI64 X60Qx_143;
  if  (isHeap_0) {
    {
      X60Qx_143 = (*(*s_52).more_0).capImpl_0;}}
  else {
    {
      X60Qx_143 = IL64(0);}}
  ;
  NI64 cap_3 = X60Qx_143;
  {
    if  ((!isHeap_0)) {
      {
        goto X60QL_145;}}
    ;
    {
      NB8 X60Qx_146 = isUniqueHeap_0_sysvq0asl((*s_52));
      if  ((!X60Qx_146)) {
        {
          goto X60QL_145;}}
      ;}
    if  ((!(newLen_7 <= cap_3))) {
      {
        goto X60QL_145;}}
    ;
    (*(*s_52).more_0).fullLen_0 = newLen_7;
    if  (oldLen_0 < ((NI64)IL64(7))) {
      {
        copyMem_0_sysvq0asl(((void*)((NC8*)((NU64)(((NU64)(&(*s_52).bytes_0)) + 1ull)))), ((void*)(&(*(*s_52).more_0).data_0[IL64(0)])), oldLen_0);}}
    ;}
  goto X60QL_144;
  X60QL_145: ;
  {
    NI64 X60Qx_147;
    if  (cap_3 < newLen_7) {
      {
        NI64 X60Qx_148 = ssResize_0_sysvq0asl(cap_3);
        NI64 X60Qx_149 = max_3_sysvq0asl(newLen_7, X60Qx_148);
        NI64 X60Qx_150 = growCap_0_sysvq0asl(newLen_7, X60Qx_149);
        X60Qx_147 = X60Qx_150;}}
    else {
      {
        X60Qx_147 = cap_3;}}
    ;
    NI64 newCap_2 = X60Qx_147;
    LongString_0_sysvq0asl* p_58 = allocLong_0_sysvq0asl(newCap_2);
    if  ((!(p_58 == NIM_NIL))) {
      {
        initLongString_0_sysvq0asl(p_58, newLen_7, newCap_2);
        if  (isHeap_0) {
          {
            LongString_0_sysvq0asl* old_2 = (*s_52).more_0;
            NI64 X60Qx_151 = min_3_sysvq0asl(oldLen_0, newCap_2);
            copyMem_0_sysvq0asl(((void*)(&(*p_58).data_0[IL64(0)])), ((void*)(&(*old_2).data_0[IL64(0)])), X60Qx_151);
            NB8 X60Qx_152 = arcDec_0_sysvq0asl((&(*old_2).rc_0));
            if  (X60Qx_152) {
              {
                dealloc_1_sysvq0asl(((void*)old_2));}}
            ;}}
        else {
          {
            NI64 X60Qx_153 = min_3_sysvq0asl(oldLen_0, newCap_2);
            copyMem_0_sysvq0asl(((void*)(&(*p_58).data_0[IL64(0)])), ((void*)(&(*(*s_52).more_0).data_0[IL64(0)])), X60Qx_153);}}
        ;
        (*s_52).more_0 = p_58;
        (*((NU8*)(&(*s_52).bytes_0))) = ((NU8)((NI64)IL64(255)));
        NI64 X60Qx_154 = min_3_sysvq0asl(oldLen_0, ((NI64)IL64(7)));
        copyMem_0_sysvq0asl(((void*)((NC8*)((NU64)(((NU64)(&(*s_52).bytes_0)) + 1ull)))), ((void*)(&(*p_58).data_0[IL64(0)])), X60Qx_154);}}
    else {
      {
        if  (isHeap_0) {
          {
            LongString_0_sysvq0asl* old_3 = (*s_52).more_0;
            NB8 X60Qx_155 = arcDec_0_sysvq0asl((&(*old_3).rc_0));
            if  (X60Qx_155) {
              {
                dealloc_1_sysvq0asl(((void*)old_3));}}
            ;}}
        ;
        oomHandler_0_sysvq0asl(((NI64)(((NI64)IL64(24)) + newCap_2)));
        (*s_52).bytes_0 = ((NU64)21760775509248519ull);
        (*s_52).more_0 = NIM_NIL;}}
    ;}
  X60QL_144: ;}
void transitionToLong_0_sysvq0asl(string_0_sysvq0asl* s_53, NI64 sl_5, NI64 newLen_8){
  NI64 X60Qx_156 = ssResize_0_sysvq0asl(newLen_8);
  NI64 X60Qx_157 = max_3_sysvq0asl(newLen_8, X60Qx_156);
  NI64 newCap_3 = growCap_0_sysvq0asl(newLen_8, X60Qx_157);
  LongString_0_sysvq0asl* p_59 = allocLong_0_sysvq0asl(newCap_3);
  if  ((!(p_59 == NIM_NIL))) {
    {
      initLongString_0_sysvq0asl(p_59, newLen_8, newCap_3);
      copyMem_0_sysvq0asl(((void*)(&(*p_59).data_0[IL64(0)])), ((void*)((NC8*)((NU64)(((NU64)(&(*s_53).bytes_0)) + 1ull)))), sl_5);
      (*s_53).more_0 = p_59;
      (*((NU8*)(&(*s_53).bytes_0))) = ((NU8)((NI64)IL64(255)));
      NI64 X60Qx_158 = min_3_sysvq0asl(sl_5, ((NI64)IL64(7)));
      copyMem_0_sysvq0asl(((void*)((NC8*)((NU64)(((NU64)(&(*s_53).bytes_0)) + 1ull)))), ((void*)(&(*p_59).data_0[IL64(0)])), X60Qx_158);}}
  else {
    {
      oomHandler_0_sysvq0asl(((NI64)(((NI64)IL64(24)) + newCap_3)));
      (*s_53).bytes_0 = ((NU64)21760775509248519ull);
      (*s_53).more_0 = NIM_NIL;}}
  ;}
NB8 makeUnique_0_sysvq0asl(string_0_sysvq0asl* s_55){
  NB8 result_173;
  result_173 = NIM_TRUE;
  NI64 sl_15 = ssLenOf_0_sysvq0asl((*s_55).bytes_0);
  {
    if  (sl_15 == ((NI64)IL64(254))) {
      {
        goto X60QL_161;}}
    ;
    if  ((!(sl_15 == ((NI64)IL64(255))))) {
      {
        goto X60QL_160;}}
    ;
    {
      NB8 X60Qx_162 = isUniqueHeap_0_sysvq0asl((*s_55));
      if  (X60Qx_162) {
        {
          goto X60QL_160;}}
      ;}
    X60QL_161: ;
    if  (sl_15 == ((NI64)IL64(255))) {
      {
        NB8 X60Qx_163 = arcDec_0_sysvq0asl((&(*(*s_55).more_0).rc_0));}}
    ;
    LongString_0_sysvq0asl* old_4 = (*s_55).more_0;
    NI64 oldLen_2 = (*old_4).fullLen_0;
    LongString_0_sysvq0asl* p_60 = allocLong_0_sysvq0asl(oldLen_2);
    if  ((!(p_60 == NIM_NIL))) {
      {
        initLongString_0_sysvq0asl(p_60, oldLen_2, oldLen_2);
        copyMem_0_sysvq0asl(((void*)(&(*p_60).data_0[IL64(0)])), ((void*)(&(*old_4).data_0[IL64(0)])), oldLen_2);
        (*s_55).more_0 = p_60;
        (*((NU8*)(&(*s_55).bytes_0))) = ((NU8)((NI64)IL64(255)));}}
    else {
      {
        oomHandler_0_sysvq0asl(((NI64)(((NI64)IL64(24)) + oldLen_2)));
        (*s_55).bytes_0 = ((NU64)21760775509248519ull);
        (*s_55).more_0 = NIM_NIL;
        result_173 = NIM_FALSE;}}
    ;}
  X60QL_160: ;
  return result_173;}
N_NOINLINE NC8* beginStoreLong_0_sysvq0asl(string_0_sysvq0asl* s_57, NI64 sl_6, NI64 newLen_9, NI64 start_3){
  NC8* result_174;
  if  (sl_6 <= ((NI64)IL64(14))) {
    {
      transitionToLong_0_sysvq0asl(s_57, sl_6, newLen_9);}}
  else {
    {
      ensureUniqueLong_0_sysvq0asl(s_57, (*(*s_57).more_0).fullLen_0, newLen_9);}}
  ;
  LongString_0_sysvq0asl* m_0 = (*s_57).more_0;
  if  ((!(m_0 == NIM_NIL))) {
    {
      result_174 = ((NC8*)(&(*m_0).data_0[start_3]));}}
  else {
    {
      result_174 = NIM_NIL;}}
  ;
  return result_174;}
void add_1_sysvq0asl(string_0_sysvq0asl* s_60, NC8 c_15){
  NI64 sl_17 = ssLenOf_0_sysvq0asl((*s_60).bytes_0);
  if  (sl_17 < ((NI64)IL64(14))) {
    {
      NI64 newLen_17 = ((NI64)(sl_17 + IL64(1)));
      ((NC8*)((NU64)(((NU64)(&(*s_60).bytes_0)) + 1ull)))[sl_17] = c_15;
      (*((NU8*)(&(*s_60).bytes_0))) = ((NU8)newLen_17);}}
  else {
    {
      if  (((NI64)IL64(14)) < sl_17) {
        {
          NI64 l_1 = (*(*s_60).more_0).fullLen_0;
          {
            if  ((!(sl_17 == ((NI64)IL64(255))))) {
              {
                goto X60QL_167;}}
            ;
            {
              NB8 X60Qx_168 = isUniqueHeap_0_sysvq0asl((*s_60));
              if  ((!X60Qx_168)) {
                {
                  goto X60QL_167;}}
              ;}
            if  ((!(l_1 < (*(*s_60).more_0).capImpl_0))) {
              {
                goto X60QL_167;}}
            ;
            (*(*s_60).more_0).data_0[l_1] = c_15;
            (*(*s_60).more_0).fullLen_0 = ((NI64)(l_1 + IL64(1)));
            if  (l_1 < ((NI64)IL64(7))) {
              {
                ((NC8*)((NU64)(((NU64)(&(*s_60).bytes_0)) + 1ull)))[l_1] = c_15;}}
            ;}
          goto X60QL_166;
          X60QL_167: ;
          {
            NI64 oldLen_3 = (*(*s_60).more_0).fullLen_0;
            ensureUniqueLong_0_sysvq0asl(s_60, oldLen_3, ((NI64)(oldLen_3 + IL64(1))));
            NI64 X60Qx_169 = ssLenOf_0_sysvq0asl((*s_60).bytes_0);
            if  (X60Qx_169 == ((NI64)IL64(255))) {
              {
                (*(*s_60).more_0).data_0[oldLen_3] = c_15;
                if  (oldLen_3 < ((NI64)IL64(7))) {
                  {
                    ((NC8*)((NU64)(((NU64)(&(*s_60).bytes_0)) + 1ull)))[oldLen_3] = c_15;}}
                ;}}
            ;}
          X60QL_166: ;}}
      else {
        {
          transitionToLong_0_sysvq0asl(s_60, sl_17, ((NI64)(sl_17 + IL64(1))));
          NI64 X60Qx_170 = ssLenOf_0_sysvq0asl((*s_60).bytes_0);
          if  (X60Qx_170 == ((NI64)IL64(255))) {
            {
              (*(*s_60).more_0).data_0[sl_17] = c_15;}}
          ;}}
      ;}}
  ;}
void add_2_sysvq0asl(string_0_sysvq0asl* s_61, string_0_sysvq0asl part_0){
  NI64 partLen_0 = len_4_sysvq0asl(part_0);
  if  (partLen_0 == IL64(0)) {
    {
      return;}}
  ;
  NC8* partData_0 = rawData_1_sysvq0asl((&part_0));
  NI64 sl_18 = ssLenOf_0_sysvq0asl((*s_61).bytes_0);
  if  (sl_18 <= ((NI64)IL64(14))) {
    {
      NI64 sLen_0 = sl_18;
      NI64 newLen_18 = ((NI64)(sLen_0 + partLen_0));
      if  (newLen_18 <= ((NI64)IL64(14))) {
        {
          copyMem_0_sysvq0asl(((void*)((NU64)(((NU64)(((NU64)(&(*s_61).bytes_0)) + 1ull)) + ((NU64)sLen_0)))), ((void*)partData_0), partLen_0);
          (*((NU8*)(&(*s_61).bytes_0))) = ((NU8)newLen_18);}}
      else {
        {
          transitionToLong_0_sysvq0asl(s_61, sLen_0, newLen_18);
          NI64 X60Qx_171 = ssLenOf_0_sysvq0asl((*s_61).bytes_0);
          if  (X60Qx_171 == ((NI64)IL64(255))) {
            {
              copyMem_0_sysvq0asl(((void*)((NU64)(((NU64)(&(*(*s_61).more_0).data_0[IL64(0)])) + ((NU64)sLen_0)))), ((void*)partData_0), partLen_0);
              copyMem_0_sysvq0asl(((void*)((NC8*)((NU64)(((NU64)(&(*s_61).bytes_0)) + 1ull)))), ((void*)(&(*(*s_61).more_0).data_0[IL64(0)])), ((NI64)IL64(7)));}}
          ;}}
      ;}}
  else {
    {
      NI64 sLen_1 = (*(*s_61).more_0).fullLen_0;
      NI64 newLen_19 = ((NI64)(sLen_1 + partLen_0));
      ensureUniqueLong_0_sysvq0asl(s_61, sLen_1, newLen_19);
      NI64 X60Qx_172 = ssLenOf_0_sysvq0asl((*s_61).bytes_0);
      if  (X60Qx_172 == ((NI64)IL64(255))) {
        {
          copyMem_0_sysvq0asl(((void*)((NU64)(((NU64)(&(*(*s_61).more_0).data_0[IL64(0)])) + ((NU64)sLen_1)))), ((void*)partData_0), partLen_0);
          if  (sLen_1 < ((NI64)IL64(7))) {
            {
              copyMem_0_sysvq0asl(((void*)((NC8*)((NU64)(((NU64)(&(*s_61).bytes_0)) + 1ull)))), ((void*)(&(*(*s_61).more_0).data_0[IL64(0)])), ((NI64)IL64(7)));}}
          ;}}
      ;}}
  ;}
static inline NU64 zeroSwarPadImpl_0_sysvq0asl(NU64 bytes_5, NI64 newLen_13){
  NU64 result_178;
  {
    {
      NU64 keepBitsX60Qh_1123 = ((NU64)((NI64)(((NI64)(newLen_13 + IL64(1))) * IL64(8))));
      NU64 X60QxX60Qh_1124;
      if  (((NU64)((NI64)(sizeof(NU64) * IL64(8)))) <= keepBitsX60Qh_1123) {
        {
          X60QxX60Qh_1124 = ((NU64) ~ 0ull);}}
      else {
        {
          X60QxX60Qh_1124 = ((NU64)(((NU64)(((NU64)IL64(1)) << keepBitsX60Qh_1123)) - 1ull));}}
      ;
      NU64 maskX60Qh_1125 = X60QxX60Qh_1124;
      result_178 = ((NU64)(((NU64)(bytes_5 & ((NU64)(maskX60Qh_1125 & ((NU64) ~ 255ull))))) | ((NU64)newLen_13)));
      returnLabelX60Qh_1126: ;}}
  return result_178;}
void shrink_1_sysvq0asl(string_0_sysvq0asl* s_63, NI64 newLen_15){
  NI64 X60Qx_175 = len_4_sysvq0asl((*s_63));
  if  (newLen_15 <= X60Qx_175) {
    {
      NI64 sl_19 = ssLenOf_0_sysvq0asl((*s_63).bytes_0);
      if  (sl_19 <= ((NI64)IL64(14))) {
        {
          if  (newLen_15 <= ((NI64)IL64(7))) {
            {
              NU64 X60Qx_176 = zeroSwarPadImpl_0_sysvq0asl((*s_63).bytes_0, newLen_15);
              (*s_63).bytes_0 = X60Qx_176;}}
          else {
            {
              (*((NU8*)(&(*s_63).bytes_0))) = ((NU8)newLen_15);}}
          ;}}
      else {
        {
          NB8 X60Qx_177 = makeUnique_0_sysvq0asl(s_63);
          if  (X60Qx_177) {
            {
              (*(*s_63).more_0).fullLen_0 = newLen_15;
              NI64 X60Qx_178 = min_3_sysvq0asl(newLen_15, ((NI64)IL64(7)));
              copyMem_0_sysvq0asl(((void*)((NC8*)((NU64)(((NU64)(&(*s_63).bytes_0)) + 1ull)))), ((void*)(&(*(*s_63).more_0).data_0[IL64(0)])), X60Qx_178);}}
          ;}}
      ;}}
  ;}
void setLen_1_sysvq0asl(string_0_sysvq0asl* s_64, NI64 newLen_16){
  NI64 X60Qx_179;
  {
    string_0_sysvq0asl sX60Qh_1127 = (*s_64);
    {
      {
        {
          X60Qx_179 = ((NI64)((NU64)(sX60Qh_1127.bytes_0 & 255ull)));
          returnLabelX60Qh_1132: ;}}
      if  (((NI64)IL64(14)) < X60Qx_179) {
        {
          X60Qx_179 = (*sX60Qh_1127.more_0).fullLen_0;}}
      ;
      returnLabelX60Qh_1129: ;}}
  if  (newLen_16 <= X60Qx_179) {
    {
      shrink_1_sysvq0asl(s_64, newLen_16);
      return;}}
  ;
  NI64 sl_20;
  {
    {
      sl_20 = ((NI64)((NU64)((*s_64).bytes_0 & 255ull)));
      returnLabelX60Qh_1135: ;}}
  if  (sl_20 <= ((NI64)IL64(14))) {
    {
      NI64 curLen_0;
      {
        string_0_sysvq0asl sX60Qh_1136 = (*s_64);
        {
          {
            {
              curLen_0 = ((NI64)((NU64)(sX60Qh_1136.bytes_0 & 255ull)));
              returnLabelX60Qh_1141: ;}}
          if  (((NI64)IL64(14)) < curLen_0) {
            {
              curLen_0 = (*sX60Qh_1136.more_0).fullLen_0;}}
          ;
          returnLabelX60Qh_1138: ;}}
      if  (newLen_16 <= ((NI64)IL64(14))) {
        {
          if  (curLen_0 < newLen_16) {
            {
              {
                void* destX60Qh_1142 = ((void*)((NU64)(((NU64)(((NU64)(&(*s_64).bytes_0)) + 1ull)) + ((NU64)curLen_0))));
                NI64 sizeX60Qh_1143 = ((NI64)(newLen_16 - curLen_0));
                {
                  memset(destX60Qh_1142, ((int)IL64(0)), ((size_t)sizeX60Qh_1143));
                  returnLabelX60Qh_1144: ;}}
              (*((NU8*)(&(*s_64).bytes_0))) = ((NU8)newLen_16);}}
          else {
            {
              if  (newLen_16 <= ((NI64)IL64(7))) {
                {
                  NU64 X60Qx_180;
                  {
                    NU64 bytesX60Qh_1145 = (*s_64).bytes_0;
                    {
                      {
                        {
                          NU64 keepBitsX60Qh_1152 = ((NU64)((NI64)(((NI64)(newLen_16 + IL64(1))) * IL64(8))));
                          NU64 X60QxX60Qh_1153;
                          if  (((NU64)((NI64)(sizeof(NU64) * IL64(8)))) <= keepBitsX60Qh_1152) {
                            {
                              X60QxX60Qh_1153 = ((NU64) ~ 0ull);}}
                          else {
                            {
                              X60QxX60Qh_1153 = ((NU64)(((NU64)(((NU64)IL64(1)) << keepBitsX60Qh_1152)) - 1ull));}}
                          ;
                          NU64 maskX60Qh_1154 = X60QxX60Qh_1153;
                          X60Qx_180 = ((NU64)(((NU64)(bytesX60Qh_1145 & ((NU64)(maskX60Qh_1154 & ((NU64) ~ 255ull))))) | ((NU64)newLen_16)));
                          returnLabelX60Qh_1155: ;}}
                      returnLabelX60Qh_1148: ;}}
                  (*s_64).bytes_0 = X60Qx_180;}}
              else {
                {
                  (*((NU8*)(&(*s_64).bytes_0))) = ((NU8)newLen_16);}}
              ;}}
          ;}}
      else {
        {
          transitionToLong_0_sysvq0asl(s_64, curLen_0, newLen_16);
          NI64 X60Qx_181;
          {
            {
              X60Qx_181 = ((NI64)((NU64)((*s_64).bytes_0 & 255ull)));
              returnLabelX60Qh_1158: ;}}
          if  (X60Qx_181 == ((NI64)IL64(255))) {
            {
              {
                void* destX60Qh_1159 = ((void*)((NU64)(((NU64)(&(*(*s_64).more_0).data_0[IL64(0)])) + ((NU64)curLen_0))));
                NI64 sizeX60Qh_1160 = ((NI64)(newLen_16 - curLen_0));
                {
                  memset(destX60Qh_1159, ((int)IL64(0)), ((size_t)sizeX60Qh_1160));
                  returnLabelX60Qh_1161: ;}}}}
          ;}}
      ;}}
  else {
    {
      NI64 curLen_1;
      {
        string_0_sysvq0asl sX60Qh_1162 = (*s_64);
        {
          {
            {
              curLen_1 = ((NI64)((NU64)(sX60Qh_1162.bytes_0 & 255ull)));
              returnLabelX60Qh_1167: ;}}
          if  (((NI64)IL64(14)) < curLen_1) {
            {
              curLen_1 = (*sX60Qh_1162.more_0).fullLen_0;}}
          ;
          returnLabelX60Qh_1164: ;}}
      ensureUniqueLong_0_sysvq0asl(s_64, curLen_1, newLen_16);
      NI64 X60Qx_182;
      {
        {
          X60Qx_182 = ((NI64)((NU64)((*s_64).bytes_0 & 255ull)));
          returnLabelX60Qh_1170: ;}}
      if  (X60Qx_182 == ((NI64)IL64(255))) {
        {
          if  (curLen_1 < newLen_16) {
            {
              {
                void* destX60Qh_1171 = ((void*)((NU64)(((NU64)(&(*(*s_64).more_0).data_0[IL64(0)])) + ((NU64)curLen_1))));
                NI64 sizeX60Qh_1172 = ((NI64)(newLen_16 - curLen_1));
                {
                  memset(destX60Qh_1171, ((int)IL64(0)), ((size_t)sizeX60Qh_1172));
                  returnLabelX60Qh_1173: ;}}}}
          ;
          {
            void* destX60Qh_1174 = ((void*)((NC8*)((NU64)(((NU64)(&(*s_64).bytes_0)) + 1ull))));
            void* srcX60Qh_1175 = ((void*)(&(*(*s_64).more_0).data_0[IL64(0)]));
            {
              memcpy(destX60Qh_1174, srcX60Qh_1175, ((size_t)((NI64)IL64(7))));
              returnLabelX60Qh_1177: ;}}}}
      ;}}
  ;}
NC8 getQX60Qbody_10_sysvq0asl(string_0_sysvq0asl sX60Qb_65, NI64 iX60Qb_17){
  NC8 result_179;
  NC8 X60Qx_183;
  NI64 X60Qx_184;
  {
    {
      X60Qx_184 = ((NI64)((NU64)(sX60Qb_65.bytes_0 & 255ull)));
      returnLabelX60Qh_1180: ;}}
  if  (((NI64)IL64(14)) < X60Qx_184) {
    {
      X60Qx_183 = (*sX60Qb_65.more_0).data_0[iX60Qb_17];}}
  else {
    {
      X60Qx_183 = ((NC8*)((NU64)(((NU64)(&sX60Qb_65.bytes_0)) + 1ull)))[iX60Qb_17];}}
  ;
  result_179 = X60Qx_183;
  return result_179;}
NC8 getQ_10_sysvq0asl(string_0_sysvq0asl s_65, NI64 i_17){
  NI64 X60Qxc_0;
  {
    {
      {
        {
          X60Qxc_0 = ((NI64)((NU64)(s_65.bytes_0 & 255ull)));
          returnLabelX60Qh_1186: ;}}
      if  (((NI64)IL64(14)) < X60Qxc_0) {
        {
          X60Qxc_0 = (*s_65.more_0).fullLen_0;}}
      ;
      returnLabelX60Qh_1183: ;}}
  if  ((!(i_17 < X60Qxc_0))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I4346519640868640411_sysvq0asl)}
    );}
  ;
  if  ((!(IL64(0) <= i_17))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I17340047017078188367_sysvq0asl)}
    );}
  ;
  NC8 resultX60Qwres_0;
  {
    string_0_sysvq0asl sX60QbX60Qh_1187 = s_65;
    {
      NI64 X60QxX60Qh_1191;
      {
        {
          X60QxX60Qh_1191 = ((NI64)((NU64)(sX60QbX60Qh_1187.bytes_0 & 255ull)));
          returnLabelX60Qh_1195: ;}}
      if  (((NI64)IL64(14)) < X60QxX60Qh_1191) {
        {
          resultX60Qwres_0 = (*sX60QbX60Qh_1187.more_0).data_0[i_17];}}
      else {
        {
          resultX60Qwres_0 = ((NC8*)((NU64)(((NU64)(&sX60QbX60Qh_1187.bytes_0)) + 1ull)))[i_17];}}
      ;
      returnLabelX60Qh_1192: ;}}
  return resultX60Qwres_0;}
static inline void putQ_10_sysvq0asl(string_0_sysvq0asl* s_66, NI64 i_18, NC8 c_16){
  NI64 X60Qxc_1;
  {
    string_0_sysvq0asl sX60Qh_1199 = (*s_66);
    {
      {
        {
          X60Qxc_1 = ((NI64)((NU64)(sX60Qh_1199.bytes_0 & 255ull)));
          returnLabelX60Qh_1204: ;}}
      if  (((NI64)IL64(14)) < X60Qxc_1) {
        {
          X60Qxc_1 = (*sX60Qh_1199.more_0).fullLen_0;}}
      ;
      returnLabelX60Qh_1201: ;}}
  if  ((!(i_18 < X60Qxc_1))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I13065830079028605637_sysvq0asl)}
    );}
  ;
  if  ((!(IL64(0) <= i_18))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I17755105070667686937_sysvq0asl)}
    );}
  ;
  {
    {
      NB8 X60QxX60Qh_1208 = makeUnique_0_sysvq0asl(s_66);
      if  (X60QxX60Qh_1208) {
        {
          NI64 X60QxX60Qh_1209;
          {
            {
              X60QxX60Qh_1209 = ((NI64)((NU64)((*s_66).bytes_0 & 255ull)));
              returnLabelX60Qh_1213: ;}}
          if  (((NI64)IL64(14)) < X60QxX60Qh_1209) {
            {
              (*(*s_66).more_0).data_0[i_18] = c_16;
              if  (i_18 < ((NI64)IL64(7))) {
                {
                  ((NC8*)((NU64)(((NU64)(&(*s_66).bytes_0)) + 1ull)))[i_18] = c_16;}}
              ;}}
          else {
            {
              ((NC8*)((NU64)(((NU64)(&(*s_66).bytes_0)) + 1ull)))[i_18] = c_16;}}
          ;}}
      ;
      returnLabelX60Qh_1210: ;}}}
static inline NU64 prefixMask_0_sysvq0asl(NI64 n_7){
  NU64 result_194;
  {
    {
      if  (n_7 <= IL64(0)) {
        {
          result_194 = 0ull;}}
      else {
        {
          if  (((NI64)IL64(7)) <= n_7) {
            {
              result_194 = ((NU64)(((NU64) ~ 0ull) >> IL64(8)));}}
          else {
            {
              result_194 = ((NU64)(((NU64)(1ull << ((NU64)((NI64)(n_7 * IL64(8)))))) - 1ull));}}
          ;}}
      ;
      returnLabelX60Qh_1273: ;}}
  return result_194;}
N_NOINLINE NB8 equalStringsLong_0_sysvq0asl(string_0_sysvq0asl a_66, string_0_sysvq0asl b_16){
  NB8 result_195;
  NI64 aslen_4 = ssLenOf_0_sysvq0asl(a_66.bytes_0);
  NI64 bslen_4 = ssLenOf_0_sysvq0asl(b_16.bytes_0);
  NI64 X60Qx_201;
  if  (((NI64)IL64(14)) < aslen_4) {
    {
      X60Qx_201 = (*a_66.more_0).fullLen_0;}}
  else {
    {
      X60Qx_201 = aslen_4;}}
  ;
  NI64 la_1 = X60Qx_201;
  NI64 X60Qx_202;
  if  (((NI64)IL64(14)) < bslen_4) {
    {
      X60Qx_202 = (*b_16.more_0).fullLen_0;}}
  else {
    {
      X60Qx_202 = bslen_4;}}
  ;
  NI64 lb_1 = X60Qx_202;
  if  ((!(la_1 == lb_1))) {
    {
      return NIM_FALSE;}}
  ;
  NI64 X60Qx_203 = min_3_sysvq0asl(la_1, ((NI64)IL64(7)));
  NU64 m_1 = prefixMask_0_sysvq0asl(X60Qx_203);
  if  ((!(((NU64)(((NU64)(a_66.bytes_0 >> IL64(8))) & m_1)) == ((NU64)(((NU64)(b_16.bytes_0 >> IL64(8))) & m_1))))) {
    {
      return NIM_FALSE;}}
  ;
  if  (la_1 <= ((NI64)IL64(7))) {
    {
      return NIM_TRUE;}}
  ;
  if  ((!(aslen_4 <= ((NI64)IL64(14))))) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qcz_3: ;
  if  ((!(bslen_4 <= ((NI64)IL64(14))))) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qct_1: ;
  {
    NU64 nbits_0 = ((NU64)(((NU64)((NI64)(la_1 - ((NI64)IL64(7))))) * 8ull));
    NU64 mask_2 = ((NU64)(((NU64)(1ull << nbits_0)) - 1ull));
    result_195 = (((NU64)(((NU64)a_66.more_0) & mask_2)) == ((NU64)(((NU64)b_16.more_0) & mask_2)));
    return result_195;}
  XC2QXB4Qce_2: ;
  void* X60Qx_204;
  if  (((NI64)IL64(14)) < aslen_4) {
    {
      X60Qx_204 = ((void*)((NU64)(((NU64)(&(*a_66.more_0).data_0[IL64(0)])) + ((NU64)((NI64)IL64(7))))));}}
  else {
    {
      X60Qx_204 = ((void*)((NC8*)((NU64)(((NU64)(((NU64)(&a_66)) + 1ull)) + ((NU64)((NI64)IL64(7)))))));}}
  ;
  void* ap0_0 = X60Qx_204;
  void* X60Qx_205;
  if  (((NI64)IL64(14)) < bslen_4) {
    {
      X60Qx_205 = ((void*)((NU64)(((NU64)(&(*b_16.more_0).data_0[IL64(0)])) + ((NU64)((NI64)IL64(7))))));}}
  else {
    {
      X60Qx_205 = ((void*)((NC8*)((NU64)(((NU64)(((NU64)(&b_16)) + 1ull)) + ((NU64)((NI64)IL64(7)))))));}}
  ;
  void* bp0_0 = X60Qx_205;
  NI64 X60Qx_206 = cmpMem_0_sysvq0asl(ap0_0, bp0_0, ((NI64)(la_1 - ((NI64)IL64(7)))));
  result_195 = (X60Qx_206 == IL64(0));
  return result_195;}
NB8 equalStrings_0_sysvq0asl(string_0_sysvq0asl a_67, string_0_sysvq0asl b_17){
  NB8 result_196;
  NU64 abytes_4 = a_67.bytes_0;
  NU64 bbytes_4 = b_17.bytes_0;
  NI64 aslen_5;
  {
    {
      aslen_5 = ((NI64)((NU64)(abytes_4 & 255ull)));
      returnLabelX60Qh_1276: ;}}
  NI64 bslen_5;
  {
    {
      bslen_5 = ((NI64)((NU64)(bbytes_4 & 255ull)));
      returnLabelX60Qh_1279: ;}}
  if  ((!(aslen_5 <= ((NI64)IL64(7))))) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qcz_3: ;
  if  ((!(bslen_5 <= ((NI64)IL64(7))))) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qct_1: ;
  {
    result_196 = (abytes_4 == bbytes_4);
    return result_196;}
  XC2QXB4Qce_2: ;
  result_196 = equalStringsLong_0_sysvq0asl(a_67, b_17);
  return result_196;}
NB8 eqQ_21_sysvq0asl(string_0_sysvq0asl a_68, string_0_sysvq0asl b_18){
  NB8 result_197;
  NU64 abytes_5 = a_68.bytes_0;
  NU64 bbytes_5 = b_18.bytes_0;
  NI64 aslen_6;
  {
    {
      aslen_6 = ((NI64)((NU64)(abytes_5 & 255ull)));
      returnLabelX60Qh_1282: ;}}
  NI64 bslen_6;
  {
    {
      bslen_6 = ((NI64)((NU64)(bbytes_5 & 255ull)));
      returnLabelX60Qh_1285: ;}}
  if  ((!(aslen_6 <= ((NI64)IL64(7))))) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qcz_3: ;
  if  ((!(bslen_6 <= ((NI64)IL64(7))))) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qct_1: ;
  {
    result_197 = (abytes_5 == bbytes_5);
    return result_197;}
  XC2QXB4Qce_2: ;
  result_197 = equalStringsLong_0_sysvq0asl(a_68, b_18);
  return result_197;}
static inline NB8 nimStrAtLe_0_sysvq0asl(string_0_sysvq0asl s_69, NI64 idx_2, NC8 ch_0){
  NB8 result_198;
  NB8 X60Qx_207;
  NI64 X60Qx_208;
  {
    {
      {
        {
          X60Qx_208 = ((NI64)((NU64)(s_69.bytes_0 & 255ull)));
          returnLabelX60Qh_1291: ;}}
      if  (((NI64)IL64(14)) < X60Qx_208) {
        {
          X60Qx_208 = (*s_69.more_0).fullLen_0;}}
      ;
      returnLabelX60Qh_1288: ;}}
  if  (idx_2 < X60Qx_208) {
    {
      NC8 X60Qx_209;
      {
        string_0_sysvq0asl sX60QbX60Qh_1292 = s_69;
        {
          NI64 X60QxX60Qh_1296;
          {
            {
              X60QxX60Qh_1296 = ((NI64)((NU64)(sX60QbX60Qh_1292.bytes_0 & 255ull)));
              returnLabelX60Qh_1300: ;}}
          if  (((NI64)IL64(14)) < X60QxX60Qh_1296) {
            {
              X60Qx_209 = (*sX60QbX60Qh_1292.more_0).data_0[idx_2];}}
          else {
            {
              X60Qx_209 = ((NC8*)((NU64)(((NU64)(&sX60QbX60Qh_1292.bytes_0)) + 1ull)))[idx_2];}}
          ;
          returnLabelX60Qh_1297: ;}}
      X60Qx_207 = (X60Qx_209 <= ch_0);}}
  else {
    {
      X60Qx_207 = NIM_FALSE;}}
  ;
  result_198 = X60Qx_207;
  return result_198;}
string_0_sysvq0asl newStringOfCap_0_sysvq0asl(NI64 len_8){
  string_0_sysvq0asl result_204;
  {
    {
      (*(&result_204)).bytes_0 = ((NU64)IL64(0));
      returnLabelX60Qh_1477: ;}}
  result_204 = (string_0_sysvq0asl){
    .bytes_0 = 0ull, .more_0 = NIM_NIL}
  ;
  if  (len_8 <= ((NI64)IL64(14))) {
    {
      return result_204;}}
  ;
  LongString_0_sysvq0asl* p_63;
  {
    {
      if  (((NI64)IL64(4611686018427387903)) < len_8) {
        {
          p_63 = NIM_NIL;}}
      else {
        {
          NI64 X60QxX60Qh_1480;
          {
            {
              if  (((NI64)IL64(7)) <= len_8) {
                {
                  X60QxX60Qh_1480 = len_8;}}
              else {
                {
                  X60QxX60Qh_1480 = ((NI64)IL64(7));}}
              ;
              returnLabelX60Qh_1487: ;}}
          void* X60QxX60Qh_1481;
          {
            NI64 sizeX60Qh_1488 = ((NI64)(((NI64)IL64(24)) + X60QxX60Qh_1480));
            {
              {
                {
                  X60QxX60Qh_1481 = rawAlloc_0_sysvq0asl((&allocator_0_sysvq0asl), sizeX60Qh_1488);
                  returnLabelX60Qh_1494: ;}}
              returnLabelX60Qh_1490: ;}}
          p_63 = ((LongString_0_sysvq0asl*)X60QxX60Qh_1481);}}
      ;
      returnLabelX60Qh_1482: ;}}
  if  ((!(p_63 == NIM_NIL))) {
    {
      {
        {
          (*p_63).rc_0 = IL64(0);
          (*p_63).fullLen_0 = IL64(0);
          (*p_63).capImpl_0 = len_8;
          returnLabelX60Qh_1498: ;}}
      result_204.more_0 = p_63;
      (*((NU8*)(&result_204.bytes_0))) = ((NU8)((NI64)IL64(255)));}}
  else {
    {
      oomHandler_0_sysvq0asl(((NI64)(((NI64)IL64(24)) + len_8)));
      result_204.bytes_0 = ((NU64)21760775509248519ull);
      result_204.more_0 = NIM_NIL;}}
  ;
  return result_204;}
string_0_sysvq0asl ampQ_3_sysvq0asl(string_0_sysvq0asl a_72, string_0_sysvq0asl b_22){
  string_0_sysvq0asl result_205;
  nimStrWasMoved((&result_205));
  result_205 = (string_0_sysvq0asl){
    .bytes_0 = 0ull, .more_0 = NIM_NIL}
  ;
  NI64 X60Qx_219 = len_4_sysvq0asl(a_72);
  NI64 X60Qx_220 = len_4_sysvq0asl(b_22);
  NI64 rlen_0 = ((NI64)(X60Qx_219 + X60Qx_220));
  if  (rlen_0 == IL64(0)) {
    {
      return result_205;}}
  ;
  if  (rlen_0 <= ((NI64)IL64(14))) {
    {
      NI64 al_0 = len_4_sysvq0asl(a_72);
      (*((NU8*)(&result_205.bytes_0))) = ((NU8)rlen_0);
      if  (IL64(0) < al_0) {
        {
          NC8* X60Qx_221 = rawData_1_sysvq0asl((&a_72));
          copyMem_0_sysvq0asl(((void*)((NC8*)((NU64)(((NU64)(&result_205.bytes_0)) + 1ull)))), ((void*)X60Qx_221), al_0);}}
      ;
      NI64 X60Qx_222 = len_4_sysvq0asl(b_22);
      if  (IL64(0) < X60Qx_222) {
        {
          NC8* X60Qx_223 = rawData_1_sysvq0asl((&b_22));
          NI64 X60Qx_224 = len_4_sysvq0asl(b_22);
          copyMem_0_sysvq0asl(((void*)((NU64)(((NU64)(((NU64)(&result_205.bytes_0)) + 1ull)) + ((NU64)al_0)))), ((void*)X60Qx_223), X60Qx_224);}}
      ;}}
  else {
    {
      LongString_0_sysvq0asl* p_64 = allocLong_0_sysvq0asl(rlen_0);
      if  ((!(p_64 == NIM_NIL))) {
        {
          initLongString_0_sysvq0asl(p_64, rlen_0, rlen_0);
          NI64 al_1 = len_4_sysvq0asl(a_72);
          if  (IL64(0) < al_1) {
            {
              NC8* X60Qx_225 = rawData_1_sysvq0asl((&a_72));
              copyMem_0_sysvq0asl(((void*)(&(*p_64).data_0[IL64(0)])), ((void*)X60Qx_225), al_1);}}
          ;
          NI64 X60Qx_226 = len_4_sysvq0asl(b_22);
          if  (IL64(0) < X60Qx_226) {
            {
              NC8* X60Qx_227 = rawData_1_sysvq0asl((&b_22));
              NI64 X60Qx_228 = len_4_sysvq0asl(b_22);
              copyMem_0_sysvq0asl(((void*)((NU64)(((NU64)(&(*p_64).data_0[IL64(0)])) + ((NU64)al_1)))), ((void*)X60Qx_227), X60Qx_228);}}
          ;
          result_205.more_0 = p_64;
          (*((NU8*)(&result_205.bytes_0))) = ((NU8)((NI64)IL64(255)));
          copyMem_0_sysvq0asl(((void*)((NC8*)((NU64)(((NU64)(&result_205.bytes_0)) + 1ull)))), ((void*)(&(*p_64).data_0[IL64(0)])), ((NI64)IL64(7)));}}
      else {
        {
          oomHandler_0_sysvq0asl(((NI64)(((NI64)IL64(24)) + rlen_0)));
          result_205.bytes_0 = ((NU64)21760775509248519ull);
          result_205.more_0 = NIM_NIL;}}
      ;}}
  ;
  return result_205;}
static inline openArray_0_Ijk0jkw1_decf3yauh1 toOpenArray_2_sysvq0asl(string_0_sysvq0asl* s_78){
  openArray_0_Ijk0jkw1_decf3yauh1 result_224;
  NC8* X60Qx_235;
  {
    string_0_sysvq0asl* sX60Qh_1605 = (&(*s_78));
    {
      NI64 X60QxX60Qh_1608;
      {
        {
          X60QxX60Qh_1608 = ((NI64)((NU64)((*sX60Qh_1605).bytes_0 & 255ull)));
          returnLabelX60Qh_1612: ;}}
      if  (((NI64)IL64(14)) < X60QxX60Qh_1608) {
        {
          X60Qx_235 = ((NC8*)((NU64)(((NU64)(&(*(*sX60Qh_1605).more_0).data_0[IL64(0)])) + ((NU64)IL64(0)))));}}
      else {
        {
          X60Qx_235 = ((NC8*)((NU64)(((NU64)((NC8*)((NU64)(((NU64)(&(*sX60Qh_1605).bytes_0)) + 1ull)))) + ((NU64)IL64(0)))));}}
      ;
      returnLabelX60Qh_1609: ;}}
  NI64 X60Qx_236;
  {
    string_0_sysvq0asl sX60Qh_1613 = (*s_78);
    {
      {
        {
          X60Qx_236 = ((NI64)((NU64)(sX60Qh_1613.bytes_0 & 255ull)));
          returnLabelX60Qh_1618: ;}}
      if  (((NI64)IL64(14)) < X60Qx_236) {
        {
          X60Qx_236 = (*sX60Qh_1613.more_0).fullLen_0;}}
      ;
      returnLabelX60Qh_1615: ;}}
  result_224 = (openArray_0_Ijk0jkw1_decf3yauh1){
    .a_0 = X60Qx_235, .len_0 = X60Qx_236}
  ;
  return result_224;}
NI64 viewLen_0_sysvq0asl(NI64 first_2, NI64 last_1){
  NI64 result_228;
  if  (last_1 < first_2) {
    {
      return IL64(0);}}
  ;
  NU64 d_3 = ((NU64)(((NU64)last_1) - ((NU64)first_2)));
  if  (((NU64)((NI64)IL64(4611686018427387903))) <= d_3) {
    {
      oomHandler_0_sysvq0asl(((NI64)IL64(9223372036854775807)));
      result_228 = IL64(0);}}
  else {
    {
      result_228 = ((NI64)(((NI64)d_3) + IL64(1)));}}
  ;
  return result_228;}
static inline void arcInc_0_sysvq0asl(NI64* memLoc_0){
  NI64 X60Qx_237 = __atomic_add_fetch((&(*memLoc_0)), IL64(1), __ATOMIC_SEQ_CST);}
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
void writeErr_0_sysvq0asl(string_0_sysvq0asl s_79){
  NC8* X60Qx_241;
  {
    {
      NI64 X60QxX60Qh_1622;
      {
        {
          X60QxX60Qh_1622 = ((NI64)((NU64)((*(&s_79)).bytes_0 & 255ull)));
          returnLabelX60Qh_1626: ;}}
      if  (((NI64)IL64(14)) < X60QxX60Qh_1622) {
        {
          X60Qx_241 = ((NC8*)((NU64)(((NU64)(&(*(*(&s_79)).more_0).data_0[IL64(0)])) + ((NU64)IL64(0)))));}}
      else {
        {
          X60Qx_241 = ((NC8*)((NU64)(((NU64)((NC8*)((NU64)(((NU64)(&(*(&s_79)).bytes_0)) + 1ull)))) + ((NU64)IL64(0)))));}}
      ;
      returnLabelX60Qh_1623: ;}}
  NI64 X60Qx_242;
  {
    {
      {
        {
          X60Qx_242 = ((NI64)((NU64)(s_79.bytes_0 & 255ull)));
          returnLabelX60Qh_1632: ;}}
      if  (((NI64)IL64(14)) < X60Qx_242) {
        {
          X60Qx_242 = (*s_79.more_0).fullLen_0;}}
      ;
      returnLabelX60Qh_1629: ;}}
  NI64 X60Qx_243 = cWriteErr_0_sysvq0asl(((NI32)IL64(2)), ((void*)X60Qx_241), ((NU64)X60Qx_242));}
void writeErr_2_sysvq0asl(NI64 x_370){
  string_0_sysvq0asl s_119 = (string_0_sysvq0asl){
    .bytes_0 = 0ull, .more_0 = NIM_NIL}
  ;
  {
    {
      NumBuffer_0_sysvq0asl bufX60Qh_1635;
      openArray_0_Ijk0jkw1_decf3yauh1 X60QxX60Qh_1636;
      {
        {
          NU64 X60QxX60Qh_1641;
          if  (x_370 < IL64(0)) {
            {
              X60QxX60Qh_1641 = ((NU64)(((NU64)0ull) - ((NU64)x_370)));}}
          else {
            {
              X60QxX60Qh_1641 = ((NU64)x_370);}}
          ;
          NU64 magnitudeX60Qh_1642 = X60QxX60Qh_1641;
          NI64 offsetX60Qh_1643 = fmtInner_0_sysvq0asl(magnitudeX60Qh_1642, (&(*(&bufX60Qh_1635)).buf_0));
          if  ((!(x_370 < IL64(0)))) {
            goto XC2QXB4QceX60Qh_1646;}
          ;
          XC2QXB4QczX60Qh_1644: ;
          if  ((!(IL64(1) <= offsetX60Qh_1643))) {
            goto XC2QXB4QceX60Qh_1646;}
          ;
          XC2QXB4QctX60Qh_1645: ;
          {
            offsetX60Qh_1643 = ((NI64)(offsetX60Qh_1643 - IL64(1)));
            (*(&bufX60Qh_1635)).buf_0.a[((NI)offsetX60Qh_1643)] = (NC8)'-';}
          XC2QXB4QceX60Qh_1646: ;
          openArray_0_Ijk0jkw1_decf3yauh1 X60QxX60Qh_1647;
          {
            {
              if  (((NI64)(((NI64)(((NI64)((NI64)IL64(19))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
                {
                  X60QxX60Qh_1647 = (openArray_0_Ijk0jkw1_decf3yauh1){
                    .a_0 = NIM_NIL, .len_0 = IL64(0)}
                  ;}}
              else {
                {
                  X60QxX60Qh_1647 = (openArray_0_Ijk0jkw1_decf3yauh1){
                    .a_0 = ((NC8*)(&(*(&(*(&bufX60Qh_1635)).buf_0)))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(19))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
                  ;}}
              ;
              returnLabelX60Qh_1651: ;}}
          X60QxX60Qh_1636 = toOpenArray_4_Ijjbanx1_party5a2l1(X60QxX60Qh_1647, offsetX60Qh_1643, ((NI64)(((NI64)(((NI64)(((NI64)((NI64)IL64(19))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) - IL64(1))));
          returnLabelX60Qh_1648: ;}}
      {
        {
          if  (IL64(0) < X60QxX60Qh_1636.len_0) {
            {
              NI64 startX60Qh_1654;
              {
                string_0_sysvq0asl sX60Qh_1658 = (*(&s_119));
                {
                  {
                    {
                      startX60Qh_1654 = ((NI64)((NU64)(sX60Qh_1658.bytes_0 & 255ull)));
                      returnLabelX60Qh_1663: ;}}
                  if  (((NI64)IL64(14)) < startX60Qh_1654) {
                    {
                      startX60Qh_1654 = (*sX60Qh_1658.more_0).fullLen_0;}}
                  ;
                  returnLabelX60Qh_1660: ;}}
              NC8* pX60Qh_1655;
              {
                NI64 newLenX60Qh_1665 = ((NI64)(startX60Qh_1654 + X60QxX60Qh_1636.len_0));
                {
                  NI64 slX60Qh_1668;
                  {
                    {
                      slX60Qh_1668 = ((NI64)((NU64)((*(&s_119)).bytes_0 & 255ull)));
                      returnLabelX60Qh_1676: ;}}
                  if  ((!(newLenX60Qh_1665 <= ((NI64)IL64(14))))) {
                    goto XC2QXB4QclX60Qh_1671;}
                  ;
                  XC2QXB4QczX60Qh_1669: ;
                  if  ((!(slX60Qh_1668 <= ((NI64)IL64(14))))) {
                    goto XC2QXB4QclX60Qh_1671;}
                  ;
                  XC2QXB4QctX60Qh_1670: ;
                  {
                    if  ((!(newLenX60Qh_1665 == slX60Qh_1668))) {
                      {
                        (*((NU8*)(&(*(&s_119)).bytes_0))) = ((NU8)newLenX60Qh_1665);}}
                    ;
                    pX60Qh_1655 = ((NC8*)((NU64)(((NU64)((NC8*)((NU64)(((NU64)(&(*(&s_119)).bytes_0)) + 1ull)))) + ((NU64)startX60Qh_1654))));}
                  goto XC2QXB4QceX60Qh_1672;
                  XC2QXB4QclX60Qh_1671: ;
                  {
                    pX60Qh_1655 = beginStoreLong_0_sysvq0asl((&s_119), slX60Qh_1668, newLenX60Qh_1665, startX60Qh_1654);}
                  XC2QXB4QceX60Qh_1672: ;
                  returnLabelX60Qh_1673: ;}}
              if  ((!(pX60Qh_1655 == NIM_NIL))) {
                {
                  NC8* X60QxX60Qh_1656;
                  {
                    {
                      X60QxX60Qh_1656 = (&X60QxX60Qh_1636.a_0[IL64(0)]);
                      returnLabelX60Qh_1680: ;}}
                  {
                    void* destX60Qh_1681 = ((void*)pX60Qh_1655);
                    void* srcX60Qh_1682 = ((void*)(&(*X60QxX60Qh_1656)));
                    NI64 sizeX60Qh_1683 = X60QxX60Qh_1636.len_0;
                    {
                      memcpy(destX60Qh_1681, srcX60Qh_1682, ((size_t)sizeX60Qh_1683));
                      returnLabelX60Qh_1684: ;}}
                  if  (startX60Qh_1654 < ((NI64)IL64(7))) {
                    {
                      {
                        {
                          NI64 X60QxX60Qh_1686;
                          {
                            {
                              X60QxX60Qh_1686 = ((NI64)((NU64)((*(&s_119)).bytes_0 & 255ull)));
                              returnLabelX60Qh_1690: ;}}
                          if  (((NI64)IL64(14)) < X60QxX60Qh_1686) {
                            {
                              {
                                void* destX60Qh_1691 = ((void*)((NC8*)((NU64)(((NU64)(&(*(&s_119)).bytes_0)) + 1ull))));
                                void* srcX60Qh_1692 = ((void*)(&(*(*(&s_119)).more_0).data_0[IL64(0)]));
                                {
                                  memcpy(destX60Qh_1691, srcX60Qh_1692, ((size_t)((NI64)IL64(7))));
                                  returnLabelX60Qh_1694: ;}}}}
                          ;
                          returnLabelX60Qh_1687: ;}}}}
                  ;}}
              ;}}
          ;
          returnLabelX60Qh_1657: ;}}
      returnLabelX60Qh_1637: ;}}
  {
    string_0_sysvq0asl sX60Qh_1695 = s_119;
    {
      NC8* X60QxX60Qh_1696;
      {
        {
          NI64 X60QxX60Qh_1703;
          {
            {
              X60QxX60Qh_1703 = ((NI64)((NU64)((*(&sX60Qh_1695)).bytes_0 & 255ull)));
              returnLabelX60Qh_1707: ;}}
          if  (((NI64)IL64(14)) < X60QxX60Qh_1703) {
            {
              X60QxX60Qh_1696 = ((NC8*)((NU64)(((NU64)(&(*(*(&sX60Qh_1695)).more_0).data_0[IL64(0)])) + ((NU64)IL64(0)))));}}
          else {
            {
              X60QxX60Qh_1696 = ((NC8*)((NU64)(((NU64)((NC8*)((NU64)(((NU64)(&(*(&sX60Qh_1695)).bytes_0)) + 1ull)))) + ((NU64)IL64(0)))));}}
          ;
          returnLabelX60Qh_1704: ;}}
      NI64 X60QxX60Qh_1697;
      {
        {
          {
            {
              X60QxX60Qh_1697 = ((NI64)((NU64)(sX60Qh_1695.bytes_0 & 255ull)));
              returnLabelX60Qh_1713: ;}}
          if  (((NI64)IL64(14)) < X60QxX60Qh_1697) {
            {
              X60QxX60Qh_1697 = (*sX60Qh_1695.more_0).fullLen_0;}}
          ;
          returnLabelX60Qh_1710: ;}}
      NI64 X60QxX60Qh_1698 = cWriteErr_0_sysvq0asl(((NI32)IL64(2)), ((void*)X60QxX60Qh_1696), ((NU64)X60QxX60Qh_1697));
      returnLabelX60Qh_1699: ;}}
  {
    {
      NI64 X60QxX60Qh_1715;
      {
        {
          X60QxX60Qh_1715 = ((NI64)((NU64)(s_119.bytes_0 & 255ull)));
          returnLabelX60Qh_1719: ;}}
      if  (X60QxX60Qh_1715 == ((NI64)IL64(255))) {
        {
          destroyHeapStr_0_sysvq0asl(s_119.more_0);}}
      ;
      returnLabelX60Qh_1716: ;}}}
void writeErr_3_sysvq0asl(NU64 x_371){
  string_0_sysvq0asl s_120 = (string_0_sysvq0asl){
    .bytes_0 = 0ull, .more_0 = NIM_NIL}
  ;
  {
    {
      NumBuffer_0_sysvq0asl bufX60Qh_1722;
      openArray_0_Ijk0jkw1_decf3yauh1 X60QxX60Qh_1723;
      {
        {
          NI64 offsetX60Qh_1728 = fmtInner_0_sysvq0asl(x_371, (&(*(&bufX60Qh_1722)).buf_0));
          openArray_0_Ijk0jkw1_decf3yauh1 X60QxX60Qh_1729;
          {
            {
              if  (((NI64)(((NI64)(((NI64)((NI64)IL64(19))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
                {
                  X60QxX60Qh_1729 = (openArray_0_Ijk0jkw1_decf3yauh1){
                    .a_0 = NIM_NIL, .len_0 = IL64(0)}
                  ;}}
              else {
                {
                  X60QxX60Qh_1729 = (openArray_0_Ijk0jkw1_decf3yauh1){
                    .a_0 = ((NC8*)(&(*(&(*(&bufX60Qh_1722)).buf_0)))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(19))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
                  ;}}
              ;
              returnLabelX60Qh_1733: ;}}
          X60QxX60Qh_1723 = toOpenArray_4_Ijjbanx1_party5a2l1(X60QxX60Qh_1729, offsetX60Qh_1728, ((NI64)(((NI64)(((NI64)(((NI64)((NI64)IL64(19))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) - IL64(1))));
          returnLabelX60Qh_1730: ;}}
      {
        {
          if  (IL64(0) < X60QxX60Qh_1723.len_0) {
            {
              NI64 startX60Qh_1736;
              {
                string_0_sysvq0asl sX60Qh_1740 = (*(&s_120));
                {
                  {
                    {
                      startX60Qh_1736 = ((NI64)((NU64)(sX60Qh_1740.bytes_0 & 255ull)));
                      returnLabelX60Qh_1745: ;}}
                  if  (((NI64)IL64(14)) < startX60Qh_1736) {
                    {
                      startX60Qh_1736 = (*sX60Qh_1740.more_0).fullLen_0;}}
                  ;
                  returnLabelX60Qh_1742: ;}}
              NC8* pX60Qh_1737;
              {
                NI64 newLenX60Qh_1747 = ((NI64)(startX60Qh_1736 + X60QxX60Qh_1723.len_0));
                {
                  NI64 slX60Qh_1750;
                  {
                    {
                      slX60Qh_1750 = ((NI64)((NU64)((*(&s_120)).bytes_0 & 255ull)));
                      returnLabelX60Qh_1758: ;}}
                  if  ((!(newLenX60Qh_1747 <= ((NI64)IL64(14))))) {
                    goto XC2QXB4QclX60Qh_1753;}
                  ;
                  XC2QXB4QczX60Qh_1751: ;
                  if  ((!(slX60Qh_1750 <= ((NI64)IL64(14))))) {
                    goto XC2QXB4QclX60Qh_1753;}
                  ;
                  XC2QXB4QctX60Qh_1752: ;
                  {
                    if  ((!(newLenX60Qh_1747 == slX60Qh_1750))) {
                      {
                        (*((NU8*)(&(*(&s_120)).bytes_0))) = ((NU8)newLenX60Qh_1747);}}
                    ;
                    pX60Qh_1737 = ((NC8*)((NU64)(((NU64)((NC8*)((NU64)(((NU64)(&(*(&s_120)).bytes_0)) + 1ull)))) + ((NU64)startX60Qh_1736))));}
                  goto XC2QXB4QceX60Qh_1754;
                  XC2QXB4QclX60Qh_1753: ;
                  {
                    pX60Qh_1737 = beginStoreLong_0_sysvq0asl((&s_120), slX60Qh_1750, newLenX60Qh_1747, startX60Qh_1736);}
                  XC2QXB4QceX60Qh_1754: ;
                  returnLabelX60Qh_1755: ;}}
              if  ((!(pX60Qh_1737 == NIM_NIL))) {
                {
                  NC8* X60QxX60Qh_1738;
                  {
                    {
                      X60QxX60Qh_1738 = (&X60QxX60Qh_1723.a_0[IL64(0)]);
                      returnLabelX60Qh_1762: ;}}
                  {
                    void* destX60Qh_1763 = ((void*)pX60Qh_1737);
                    void* srcX60Qh_1764 = ((void*)(&(*X60QxX60Qh_1738)));
                    NI64 sizeX60Qh_1765 = X60QxX60Qh_1723.len_0;
                    {
                      memcpy(destX60Qh_1763, srcX60Qh_1764, ((size_t)sizeX60Qh_1765));
                      returnLabelX60Qh_1766: ;}}
                  if  (startX60Qh_1736 < ((NI64)IL64(7))) {
                    {
                      {
                        {
                          NI64 X60QxX60Qh_1768;
                          {
                            {
                              X60QxX60Qh_1768 = ((NI64)((NU64)((*(&s_120)).bytes_0 & 255ull)));
                              returnLabelX60Qh_1772: ;}}
                          if  (((NI64)IL64(14)) < X60QxX60Qh_1768) {
                            {
                              {
                                void* destX60Qh_1773 = ((void*)((NC8*)((NU64)(((NU64)(&(*(&s_120)).bytes_0)) + 1ull))));
                                void* srcX60Qh_1774 = ((void*)(&(*(*(&s_120)).more_0).data_0[IL64(0)]));
                                {
                                  memcpy(destX60Qh_1773, srcX60Qh_1774, ((size_t)((NI64)IL64(7))));
                                  returnLabelX60Qh_1776: ;}}}}
                          ;
                          returnLabelX60Qh_1769: ;}}}}
                  ;}}
              ;}}
          ;
          returnLabelX60Qh_1739: ;}}
      returnLabelX60Qh_1724: ;}}
  {
    string_0_sysvq0asl sX60Qh_1777 = s_120;
    {
      NC8* X60QxX60Qh_1778;
      {
        {
          NI64 X60QxX60Qh_1785;
          {
            {
              X60QxX60Qh_1785 = ((NI64)((NU64)((*(&sX60Qh_1777)).bytes_0 & 255ull)));
              returnLabelX60Qh_1789: ;}}
          if  (((NI64)IL64(14)) < X60QxX60Qh_1785) {
            {
              X60QxX60Qh_1778 = ((NC8*)((NU64)(((NU64)(&(*(*(&sX60Qh_1777)).more_0).data_0[IL64(0)])) + ((NU64)IL64(0)))));}}
          else {
            {
              X60QxX60Qh_1778 = ((NC8*)((NU64)(((NU64)((NC8*)((NU64)(((NU64)(&(*(&sX60Qh_1777)).bytes_0)) + 1ull)))) + ((NU64)IL64(0)))));}}
          ;
          returnLabelX60Qh_1786: ;}}
      NI64 X60QxX60Qh_1779;
      {
        {
          {
            {
              X60QxX60Qh_1779 = ((NI64)((NU64)(sX60Qh_1777.bytes_0 & 255ull)));
              returnLabelX60Qh_1795: ;}}
          if  (((NI64)IL64(14)) < X60QxX60Qh_1779) {
            {
              X60QxX60Qh_1779 = (*sX60Qh_1777.more_0).fullLen_0;}}
          ;
          returnLabelX60Qh_1792: ;}}
      NI64 X60QxX60Qh_1780 = cWriteErr_0_sysvq0asl(((NI32)IL64(2)), ((void*)X60QxX60Qh_1778), ((NU64)X60QxX60Qh_1779));
      returnLabelX60Qh_1781: ;}}
  {
    {
      NI64 X60QxX60Qh_1797;
      {
        {
          X60QxX60Qh_1797 = ((NI64)((NU64)(s_120.bytes_0 & 255ull)));
          returnLabelX60Qh_1801: ;}}
      if  (X60QxX60Qh_1797 == ((NI64)IL64(255))) {
        {
          destroyHeapStr_0_sysvq0asl(s_120.more_0);}}
      ;
      returnLabelX60Qh_1798: ;}}}
void __attribute__((noreturn)) die_0_sysvq0asl(NI32 value_0){
  {
    NI64 codeX60Qh_1802 = ((NI64)value_0);
    {
      {
        {
          X60Qt_0_ISEAnimcallZAfalseZAR11_sysvq0asl pX60Qh_1804 = gExitProc_0_sysvq0asl;
          gExitProc_0_sysvq0asl = NIM_NIL;
          if  ((!(pX60Qh_1804 == NIM_NIL))) {
            {
              NI64 resX60Qh_1805 = programResult_0_sysvq0asl;
              pX60Qh_1804();
              programResult_0_sysvq0asl = resX60Qh_1805;}}
          ;
          returnLabelX60Qh_1806: ;}}
      gExitFlush_0_sysvq0asl();
      cExitSys_0_sysvq0asl(((NI32)codeX60Qh_1802));
      returnLabelX60Qh_1803: ;}}}
N_NOINLINE void __attribute__((noreturn)) panic_0_sysvq0asl(string_0_sysvq0asl s_81){
  writeErr_0_sysvq0asl(s_81);
  die_0_sysvq0asl(((NI32)IL64(1)));}
N_NOINLINE void __attribute__((noreturn)) panicOutOfMem_0_sysvq0asl(void){
  panic_0_sysvq0asl((string_0_sysvq0asl){
    .bytes_0 = 2334675642021670910ull, .more_0 = (&strlit_0_I8405032652499924075_sysvq0asl)}
  );}
N_NOINLINE void __attribute__((noreturn)) raiseViewIndexError_0_sysvq0asl(NI64 first_5, NI64 last_4, NI64 len_9){
  writeErr_0_sysvq0asl((string_0_sysvq0asl){
    .bytes_0 = 8007532514336729598ull, .more_0 = (&strlit_0_I7354798776596304623_sysvq0asl)}
  );
  writeErr_2_sysvq0asl(first_5);
  writeErr_0_sysvq0asl((string_0_sysvq0asl){
    .bytes_0 = 3026434ull, .more_0 = NIM_NIL}
  );
  writeErr_2_sysvq0asl(last_4);
  writeErr_0_sysvq0asl((string_0_sysvq0asl){
    .bytes_0 = 2336921205458477310ull, .more_0 = (&strlit_0_I13142699008231087055_sysvq0asl)}
  );
  writeErr_2_sysvq0asl(((NI64)((NI64)(len_9 - IL64(1)))));
  writeErr_0_sysvq0asl((string_0_sysvq0asl){
    .bytes_0 = 2561ull, .more_0 = NIM_NIL}
  );
  die_0_sysvq0asl(((NI32)IL64(1)));}
static inline NI64 nimIcheckAB(NI64 i_21, NI64 a_87, NI64 b_26){
  NI64 result_234;
  if  ((!(a_87 <= i_21))) {
    goto XC2QXB4Qcl_3;}
  ;
  XC2QXB4Qcz_4: ;
  if  ((!(i_21 <= b_26))) {
    goto XC2QXB4Qcl_3;}
  ;
  XC2QXB4Qct_1: ;
  {
    result_234 = ((NI64)(i_21 - a_87));}
  goto XC2QXB4Qce_2;
  XC2QXB4Qcl_3: ;
  {
    result_234 = IL64(0);
    raiseIndexError3_0_Ice8haj1_sysvq0asl(i_21, a_87, b_26);}
  XC2QXB4Qce_2: ;
  return result_234;}
static inline NI64 nimIcheckB(NI64 i_22, NI64 b_27){
  NI64 result_235;
  if  ((!(IL64(0) <= i_22))) {
    goto XC2QXB4Qcl_3;}
  ;
  XC2QXB4Qcz_4: ;
  if  ((!(i_22 <= b_27))) {
    goto XC2QXB4Qcl_3;}
  ;
  XC2QXB4Qct_1: ;
  {
    result_235 = i_22;}
  goto XC2QXB4Qce_2;
  XC2QXB4Qcl_3: ;
  {
    result_235 = IL64(0);
    raiseIndexError3_0_Ice8haj1_sysvq0asl(i_22, IL64(0), b_27);}
  XC2QXB4Qce_2: ;
  return result_235;}
static inline NU64 nimUcheckAB(NU64 i_23, NU64 a_88, NU64 b_28){
  NU64 result_236;
  if  ((!(a_88 <= i_23))) {
    goto XC2QXB4Qcl_3;}
  ;
  XC2QXB4Qcz_4: ;
  if  ((!(i_23 <= b_28))) {
    goto XC2QXB4Qcl_3;}
  ;
  XC2QXB4Qct_1: ;
  {
    result_236 = ((NU64)(i_23 - a_88));}
  goto XC2QXB4Qce_2;
  XC2QXB4Qcl_3: ;
  {
    result_236 = ((NU64)IL64(0));
    raiseIndexError3_0_Ils6gq61_sysvq0asl(i_23, a_88, b_28);}
  XC2QXB4Qce_2: ;
  return result_236;}
static inline NU64 nimUcheckB(NU64 i_24, NU64 b_29){
  NU64 result_237;
  result_237 = i_24;
  if  (b_29 < result_237) {
    {
      raiseIndexError3_0_Ils6gq61_sysvq0asl(i_24, ((NU64)IL64(0)), b_29);}}
  ;
  return result_237;}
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
static inline void nimInvalidObjConv(string_0_sysvq0asl name_1){
  writeErr_0_sysvq0asl((string_0_sysvq0asl){
    .bytes_0 = 7235433442201987582ull, .more_0 = (&strlit_0_I9024032308402855447_sysvq0asl)}
  );
  {
    string_0_sysvq0asl sX60Qh_1807 = name_1;
    {
      NC8* X60QxX60Qh_1808;
      {
        {
          NI64 X60QxX60Qh_1815;
          {
            {
              X60QxX60Qh_1815 = ((NI64)((NU64)((*(&sX60Qh_1807)).bytes_0 & 255ull)));
              returnLabelX60Qh_1819: ;}}
          if  (((NI64)IL64(14)) < X60QxX60Qh_1815) {
            {
              X60QxX60Qh_1808 = ((NC8*)((NU64)(((NU64)(&(*(*(&sX60Qh_1807)).more_0).data_0[IL64(0)])) + ((NU64)IL64(0)))));}}
          else {
            {
              X60QxX60Qh_1808 = ((NC8*)((NU64)(((NU64)((NC8*)((NU64)(((NU64)(&(*(&sX60Qh_1807)).bytes_0)) + 1ull)))) + ((NU64)IL64(0)))));}}
          ;
          returnLabelX60Qh_1816: ;}}
      NI64 X60QxX60Qh_1809;
      {
        {
          {
            {
              X60QxX60Qh_1809 = ((NI64)((NU64)(sX60Qh_1807.bytes_0 & 255ull)));
              returnLabelX60Qh_1825: ;}}
          if  (((NI64)IL64(14)) < X60QxX60Qh_1809) {
            {
              X60QxX60Qh_1809 = (*sX60Qh_1807.more_0).fullLen_0;}}
          ;
          returnLabelX60Qh_1822: ;}}
      NI64 X60QxX60Qh_1810 = cWriteErr_0_sysvq0asl(((NI32)IL64(2)), ((void*)X60QxX60Qh_1808), ((NU64)X60QxX60Qh_1809));
      returnLabelX60Qh_1811: ;}}
  writeErr_0_sysvq0asl((string_0_sysvq0asl){
    .bytes_0 = 2561ull, .more_0 = NIM_NIL}
  );
  {
    {
      {
        {
          {
            {
              X60Qt_0_ISEAnimcallZAfalseZAR11_sysvq0asl pX60Qh_1830 = gExitProc_0_sysvq0asl;
              gExitProc_0_sysvq0asl = NIM_NIL;
              if  ((!(pX60Qh_1830 == NIM_NIL))) {
                {
                  NI64 resX60Qh_1831 = programResult_0_sysvq0asl;
                  pX60Qh_1830();
                  programResult_0_sysvq0asl = resX60Qh_1831;}}
              ;
              returnLabelX60Qh_1832: ;}}
          gExitFlush_0_sysvq0asl();
          cExitSys_0_sysvq0asl(((NI32)((NI64)((NI32)IL64(1)))));
          returnLabelX60Qh_1829: ;}}
      returnLabelX60Qh_1827: ;}}}
static inline void nimChckNilDisp(void* p_34){
  if  (p_34 == NIM_NIL) {
    {
      writeErr_0_sysvq0asl((string_0_sysvq0asl){
        .bytes_0 = 2338616626601092094ull, .more_0 = (&strlit_0_I9539980964424671541_sysvq0asl)}
      );
      {
        {
          {
            {
              {
                {
                  X60Qt_0_ISEAnimcallZAfalseZAR11_sysvq0asl pX60Qh_1837 = gExitProc_0_sysvq0asl;
                  gExitProc_0_sysvq0asl = NIM_NIL;
                  if  ((!(pX60Qh_1837 == NIM_NIL))) {
                    {
                      NI64 resX60Qh_1838 = programResult_0_sysvq0asl;
                      pX60Qh_1837();
                      programResult_0_sysvq0asl = resX60Qh_1838;}}
                  ;
                  returnLabelX60Qh_1839: ;}}
              gExitFlush_0_sysvq0asl();
              cExitSys_0_sysvq0asl(((NI32)((NI64)((NI32)IL64(1)))));
              returnLabelX60Qh_1836: ;}}
          returnLabelX60Qh_1834: ;}}}}
  ;}
void* nimLoadLibrary(NC8* path_2){
  void* result_240;
  int flags_1 = ((NI32)IL64(2));
  result_240 = dlopen_0_sysvq0asl(path_2, flags_1);
  return result_240;}
void* nimGetProcAddr(void* lib_3, NC8* name_4){
  void* result_241;
  result_241 = dlsym_0_sysvq0asl(lib_3, name_4);
  if  (result_241 == NIM_NIL) {
    {
      {
        {
          writeErr_0_sysvq0asl((string_0_sysvq0asl){
            .bytes_0 = 7935452960416293886ull, .more_0 = (&strlit_0_I6398979095736880414_sysvq0asl)}
          );
          {
            {
              NI64 nX60Qh_1910 = IL64(0);
              NC8* pX60Qh_1911 = ((NC8*)name_4);
              if  ((!(pX60Qh_1911[nX60Qh_1910] == (NC8)'\000'))) {
                while  (NIM_TRUE) {
                  {
                    nX60Qh_1910 = ((NI64)(nX60Qh_1910 + IL64(1)));}
                  if (!((!(pX60Qh_1911[nX60Qh_1910] == (NC8)'\000')))) break;}}
              ;
              XC2QXB4QlxX60Qh_1912: ;
              NI64 X60QxX60Qh_1913 = cWriteErr_0_sysvq0asl(((NI32)IL64(2)), ((void*)pX60Qh_1911), ((NU64)nX60Qh_1910));
              returnLabelX60Qh_1914: ;}}
          writeErr_0_sysvq0asl((string_0_sysvq0asl){
            .bytes_0 = 2561ull, .more_0 = NIM_NIL}
          );
          {
            {
              {
                {
                  {
                    {
                      X60Qt_0_ISEAnimcallZAfalseZAR11_sysvq0asl pX60Qh_1919 = gExitProc_0_sysvq0asl;
                      gExitProc_0_sysvq0asl = NIM_NIL;
                      if  ((!(pX60Qh_1919 == NIM_NIL))) {
                        {
                          NI64 resX60Qh_1920 = programResult_0_sysvq0asl;
                          pX60Qh_1919();
                          programResult_0_sysvq0asl = resX60Qh_1920;}}
                      ;
                      returnLabelX60Qh_1921: ;}}
                  gExitFlush_0_sysvq0asl();
                  cExitSys_0_sysvq0asl(((NI32)((NI64)((NI32)IL64(1)))));
                  returnLabelX60Qh_1918: ;}}
              returnLabelX60Qh_1916: ;}}
          returnLabelX60Qh_1908: ;}}}}
  ;
  return result_241;}
void* nimDynlibLoadStep(void* prev_0, NC8* cand_0){
  void* result_242;
  if  ((!(prev_0 == NIM_NIL))) {
    {
      result_242 = prev_0;}}
  else {
    {
      {
        {
          int flagsX60Qh_1924 = ((NI32)IL64(2));
          result_242 = dlopen_0_sysvq0asl(cand_0, flagsX60Qh_1924);
          returnLabelX60Qh_1925: ;}}}}
  ;
  return result_242;}
void* nimDynlibCheck(void* lib_4, NC8* path_3){
  void* result_243;
  if  (lib_4 == NIM_NIL) {
    {
      writeErr_0_sysvq0asl((string_0_sysvq0asl){
        .bytes_0 = 7935452960416293886ull, .more_0 = (&strlit_0_I2663137925592283371_sysvq0asl)}
      );
      {
        {
          NI64 nX60Qh_1927 = IL64(0);
          NC8* pX60Qh_1928 = ((NC8*)path_3);
          if  ((!(pX60Qh_1928[nX60Qh_1927] == (NC8)'\000'))) {
            while  (NIM_TRUE) {
              {
                nX60Qh_1927 = ((NI64)(nX60Qh_1927 + IL64(1)));}
              if (!((!(pX60Qh_1928[nX60Qh_1927] == (NC8)'\000')))) break;}}
          ;
          XC2QXB4QlxX60Qh_1929: ;
          NI64 X60QxX60Qh_1930 = cWriteErr_0_sysvq0asl(((NI32)IL64(2)), ((void*)pX60Qh_1928), ((NU64)nX60Qh_1927));
          returnLabelX60Qh_1931: ;}}
      writeErr_0_sysvq0asl((string_0_sysvq0asl){
        .bytes_0 = 2561ull, .more_0 = NIM_NIL}
      );
      {
        {
          {
            {
              {
                {
                  X60Qt_0_ISEAnimcallZAfalseZAR11_sysvq0asl pX60Qh_1936 = gExitProc_0_sysvq0asl;
                  gExitProc_0_sysvq0asl = NIM_NIL;
                  if  ((!(pX60Qh_1936 == NIM_NIL))) {
                    {
                      NI64 resX60Qh_1937 = programResult_0_sysvq0asl;
                      pX60Qh_1936();
                      programResult_0_sysvq0asl = resX60Qh_1937;}}
                  ;
                  returnLabelX60Qh_1938: ;}}
              gExitFlush_0_sysvq0asl();
              cExitSys_0_sysvq0asl(((NI32)((NI64)((NI32)IL64(1)))));
              returnLabelX60Qh_1935: ;}}
          returnLabelX60Qh_1933: ;}}}}
  ;
  result_243 = lib_4;
  return result_243;}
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
static inline NC8 chr_0_sysvq0asl(NI64 u_0){
  NC8 result_248;
  result_248 = ((NC8)((NI64)u_0));
  return result_248;}
static inline void utoa2Digits_0_sysvq0asl(openArray_0_Ijk0jkw1_decf3yauh1 buf_6, NI64 pos_0, NU32 digits_0){
  NI64 idx_7 = pos_0;
  {
    NC8 elemX60QbX60Qh_1963 = digits100_0_sysvq0asl.a[((NI)((NI64)((NU32)(((NU32)IL64(2)) * digits_0))))];
    {
      NC8* X60QxX60Qh_1964;
      {
        {
          X60QxX60Qh_1964 = (&buf_6.a_0[idx_7]);
          returnLabelX60Qh_1969: ;}}
      (*X60QxX60Qh_1964) = elemX60QbX60Qh_1963;
      returnLabelX60Qh_1965: ;}}
  NI64 idx_8 = ((NI64)(pos_0 + IL64(1)));
  {
    NC8 elemX60QbX60Qh_1972 = digits100_0_sysvq0asl.a[((NI)((NI64)((NU32)(((NU32)(((NU32)IL64(2)) * digits_0)) + ((NU32)IL64(1))))))];
    {
      NC8* X60QxX60Qh_1973;
      {
        {
          X60QxX60Qh_1973 = (&buf_6.a_0[idx_8]);
          returnLabelX60Qh_1978: ;}}
      (*X60QxX60Qh_1973) = elemX60QbX60Qh_1972;
      returnLabelX60Qh_1974: ;}}}
static inline NI64 trailingZeros2Digits_0_sysvq0asl(NU32 digits_1){
  NI64 result_249;
  result_249 = ((NI64)trailingZeros100_0_sysvq0asl.a[((NI)((NI64)digits_1))]);
  return result_249;}
Double_0_sysvq0asl constructDouble_0_sysvq0asl(NF64 value_3){
  Double_0_sysvq0asl result_267;
  NU64 X60Qxc_9;
  {
    {
      memcpy((&X60Qxc_9), (&value_3), ((size_t)sizeof(NU64)));
      returnLabelX60Qh_2005: ;}}
  result_267 = (Double_0_sysvq0asl){
    .bits_0 = X60Qxc_9}
  ;
  return result_267;}
NU64 physicalSignificand_1_sysvq0asl(Double_0_sysvq0asl this_3){
  NU64 result_268;
  result_268 = ((NU64)(this_3.bits_0 & ((NU64)4503599627370495ull)));
  return result_268;}
NU64 physicalExponent_1_sysvq0asl(Double_0_sysvq0asl this_4){
  NU64 result_269;
  result_269 = ((NU64)(((NU64)(this_4.bits_0 & ((NU64)9218868437227405312ull))) >> ((NI64)(((NI64)IL64(53)) - IL64(1)))));
  return result_269;}
NI64 signBit_1_sysvq0asl(Double_0_sysvq0asl this_5){
  NI64 result_270;
  result_270 = ((NI64)(!(((NU64)(this_5.bits_0 & ((NU64)9223372036854775808ull))) == ((NU64)IL64(0)))));
  return result_270;}
static inline NI64 dbFloorLog2Pow10_0_sysvq0asl(NI64 e_1){
  NI64 result_272;
  {
    {
      result_272 = ((NI64)(((NI64)((NI64)(e_1 * IL64(1741647)))) >> ((NU64)IL64(19))));
      returnLabelX60Qh_2009: ;}}
  return result_272;}
static inline NI64 dbFloorLog10Pow2_0_sysvq0asl(NI64 e_2){
  NI64 result_273;
  {
    {
      result_273 = ((NI64)(((NI64)((NI64)(e_2 * IL64(1262611)))) >> ((NU64)IL64(22))));
      returnLabelX60Qh_2013: ;}}
  return result_273;}
static inline NI64 dbFloorLog10ThreeQQuartersPow2_0_sysvq0asl(NI64 e_3){
  NI64 result_274;
  {
    {
      result_274 = ((NI64)(((NI64)((NI64)(((NI64)(e_3 * IL64(1262611))) - IL64(524031)))) >> ((NU64)IL64(22))));
      returnLabelX60Qh_2017: ;}}
  return result_274;}
static inline uint64x2_0_sysvq0asl computePow10_0_sysvq0asl(NI64 k_1){
  uint64x2_0_sysvq0asl result_275;
  result_275 = pow10_0_sysvq0asl.a[((NI)((NI64)(k_1 - ((NI64)IL64(-292)))))];
  return result_275;}
static inline NB8 multipleOfPow2_1_sysvq0asl(NU64 value_4, NI64 e2_1){
  NB8 result_276;
  NB8 X60Qx_274;
  if  (e2_1 < IL64(64)) {
    {
      X60Qx_274 = (((NU64)(value_4 & ((NU64)(((NU64)(((NU64)IL64(1)) << e2_1)) - ((NU64)IL64(1)))))) == ((NU64)IL64(0)));}}
  else {
    {
      X60Qx_274 = NIM_FALSE;}}
  ;
  result_276 = X60Qx_274;
  return result_276;}
static inline FloatingDecimal64_0_sysvq0asl toDecimal64AsymmetricInterval_0_sysvq0asl(NI64 e2_2){
  FloatingDecimal64_0_sysvq0asl result_278;
  NI64 minusK_2 = dbFloorLog10ThreeQQuartersPow2_0_sysvq0asl(e2_2);
  NI64 X60Qx_275 = dbFloorLog2Pow10_0_sysvq0asl(((NI64)- minusK_2));
  NI64 betaMinus1_2 = ((NI64)(e2_2 + X60Qx_275));
  uint64x2_0_sysvq0asl pow10_3 = computePow10_0_sysvq0asl(((NI64)- minusK_2));
  NU64 lowerEndpoint_0 = ((NU64)(((NU64)(pow10_3.hi_0 - ((NU64)(pow10_3.hi_0 >> ((NI64)(((NI64)IL64(53)) + IL64(1))))))) >> ((NI64)(((NI64)(IL64(64) - ((NI64)IL64(53)))) - betaMinus1_2))));
  NU64 upperEndpoint_0 = ((NU64)(((NU64)(pow10_3.hi_0 + ((NU64)(pow10_3.hi_0 >> ((NI64)(((NI64)IL64(53)) + IL64(0))))))) >> ((NI64)(((NI64)(IL64(64) - ((NI64)IL64(53)))) - betaMinus1_2))));
  NB8 X60Qx_276;
  if  (IL64(2) <= e2_2) {
    {
      X60Qx_276 = (e2_2 <= IL64(3));}}
  else {
    {
      X60Qx_276 = NIM_FALSE;}}
  ;
  NB8 lowerEndpointIsInteger_0 = X60Qx_276;
  NU64 xi_0 = ((NU64)(lowerEndpoint_0 + ((NU64)(!lowerEndpointIsInteger_0))));
  NU64 zi_0 = upperEndpoint_0;
  NU64 q_5 = ((NU64)(zi_0 / ((NU64)IL64(10))));
  if  (xi_0 <= ((NU64)(q_5 * ((NU64)IL64(10))))) {
    {
      result_278 = (FloatingDecimal64_0_sysvq0asl){
        .significand_0 = q_5, .exponent_0 = ((NI64)(minusK_2 + IL64(1)))}
      ;
      return result_278;}}
  ;
  q_5 = ((NU64)(((NU64)(((NU64)(pow10_3.hi_0 >> ((NI64)(((NI64)(IL64(64) - ((NI64)(((NI64)IL64(53)) + IL64(1))))) - betaMinus1_2)))) + ((NU64)IL64(1)))) / ((NU64)IL64(2))));
  if  (e2_2 == IL64(-77)) {
    {
      q_5 = ((NU64)(q_5 - ((NU64)((NI64)(!(((NU64)(q_5 % ((NU64)IL64(2)))) == ((NU64)IL64(0))))))));}}
  else {
    {
      q_5 = ((NU64)(q_5 + ((NU64)((NI64)(q_5 < xi_0)))));}}
  ;
  result_278 = (FloatingDecimal64_0_sysvq0asl){
    .significand_0 = q_5, .exponent_0 = minusK_2}
  ;
  return result_278;}
static inline NU32 computeDelta_0_sysvq0asl(uint64x2_0_sysvq0asl pow10_0, NI64 betaMinus1_0){
  NU32 result_279;
  result_279 = ((NU32)((NU64)(pow10_0.hi_0 >> ((NI64)(((NI64)(IL64(64) - IL64(1))) - betaMinus1_0)))));
  return result_279;}
static inline NU32 dbLo32_0_sysvq0asl(NU64 x_385){
  NU32 result_280;
  result_280 = ((NU32)x_385);
  return result_280;}
static inline NU32 dbHi32_0_sysvq0asl(NU64 x_386){
  NU32 result_281;
  result_281 = ((NU32)((NU64)(x_386 >> IL64(32))));
  return result_281;}
static inline uint64x2_0_sysvq0asl mul128_0_sysvq0asl(NU64 a_89, NU64 b_30){
  uint64x2_0_sysvq0asl result_282;
  NU32 X60Qx_277 = dbLo32_0_sysvq0asl(a_89);
  NU32 X60Qx_278 = dbLo32_0_sysvq0asl(b_30);
  NU64 b00_0 = ((NU64)(((NU64)X60Qx_277) * ((NU64)X60Qx_278)));
  NU32 X60Qx_279 = dbLo32_0_sysvq0asl(a_89);
  NU32 X60Qx_280 = dbHi32_0_sysvq0asl(b_30);
  NU64 b01_1 = ((NU64)(((NU64)X60Qx_279) * ((NU64)X60Qx_280)));
  NU32 X60Qx_281 = dbHi32_0_sysvq0asl(a_89);
  NU32 X60Qx_282 = dbLo32_0_sysvq0asl(b_30);
  NU64 b10_0 = ((NU64)(((NU64)X60Qx_281) * ((NU64)X60Qx_282)));
  NU32 X60Qx_283 = dbHi32_0_sysvq0asl(a_89);
  NU32 X60Qx_284 = dbHi32_0_sysvq0asl(b_30);
  NU64 b11_1 = ((NU64)(((NU64)X60Qx_283) * ((NU64)X60Qx_284)));
  NU32 X60Qx_285 = dbHi32_0_sysvq0asl(b00_0);
  NU64 mid1_0 = ((NU64)(b10_0 + ((NU64)X60Qx_285)));
  NU32 X60Qx_286 = dbLo32_0_sysvq0asl(mid1_0);
  NU64 mid2_0 = ((NU64)(b01_1 + ((NU64)X60Qx_286)));
  NU32 X60Qx_287 = dbHi32_0_sysvq0asl(mid1_0);
  NU32 X60Qx_288 = dbHi32_0_sysvq0asl(mid2_0);
  NU64 hi_1 = ((NU64)(((NU64)(b11_1 + ((NU64)X60Qx_287))) + ((NU64)X60Qx_288)));
  NU32 X60Qx_289 = dbLo32_0_sysvq0asl(b00_0);
  NU32 X60Qx_290 = dbLo32_0_sysvq0asl(mid2_0);
  NU64 lo_0 = ((NU64)(((NU64)X60Qx_289) | ((NU64)(((NU64)X60Qx_290) << IL64(32)))));
  result_282 = (uint64x2_0_sysvq0asl){
    .hi_0 = hi_1, .lo_0 = lo_0}
  ;
  return result_282;}
static inline NU64 mulShift_0_sysvq0asl(NU64 x_387, uint64x2_0_sysvq0asl y_234){
  NU64 result_283;
  uint64x2_0_sysvq0asl p1_0 = mul128_0_sysvq0asl(x_387, y_234.hi_0);
  uint64x2_0_sysvq0asl p0_0 = mul128_0_sysvq0asl(x_387, y_234.lo_0);
  p1_0.lo_0 = ((NU64)(p1_0.lo_0 + p0_0.hi_0));
  p1_0.hi_0 = ((NU64)(p1_0.hi_0 + ((NU64)((NI64)(p1_0.lo_0 < p0_0.hi_0)))));
  result_283 = p1_0.hi_0;
  return result_283;}
static inline NB8 mulParity_0_sysvq0asl(NU64 twoF_0, uint64x2_0_sysvq0asl pow10_1, NI64 betaMinus1_1){
  NB8 result_284;
  NU64 p01_0 = ((NU64)(twoF_0 * pow10_1.hi_0));
  uint64x2_0_sysvq0asl X60Qx_291 = mul128_0_sysvq0asl(twoF_0, pow10_1.lo_0);
  NU64 p10_0 = X60Qx_291.hi_0;
  NU64 mid_1 = ((NU64)(p01_0 + p10_0));
  result_284 = (!(((NU64)(mid_1 & ((NU64)(((NU64)IL64(1)) << ((NI64)(IL64(64) - betaMinus1_1)))))) == ((NU64)IL64(0))));
  return result_284;}
static inline NB8 isIntegralEndpoint_0_sysvq0asl(NU64 twoF_1, NI64 e2_3, NI64 minusK_0){
  NB8 result_285;
  if  (e2_3 < IL64(-2)) {
    {
      return NIM_FALSE;}}
  ;
  if  (e2_3 <= IL64(9)) {
    {
      return NIM_TRUE;}}
  ;
  if  (e2_3 <= IL64(86)) {
    {
      NB8 X60Qx_292;
      {
        {
          MulCmp_0_sysvq0asl m5X60Qh_2021 = mod5_0_sysvq0asl.a[((NI)minusK_0)];
          X60Qx_292 = (((NU64)(twoF_1 * m5X60Qh_2021.mul_0)) <= m5X60Qh_2021.cmp_0);
          returnLabelX60Qh_2022: ;}}
      return X60Qx_292;}}
  ;
  result_285 = NIM_FALSE;
  return result_285;}
static inline NB8 isIntegralMidpoint_0_sysvq0asl(NU64 twoF_2, NI64 e2_4, NI64 minusK_1){
  NB8 result_286;
  if  (e2_4 < IL64(-4)) {
    {
      NB8 X60Qx_293;
      {
        NI64 e2X60Qh_2024 = ((NI64)(((NI64)(minusK_1 - e2_4)) + IL64(1)));
        {
          if  (e2X60Qh_2024 < IL64(64)) {
            {
              X60Qx_293 = (((NU64)(twoF_2 & ((NU64)(((NU64)(((NU64)IL64(1)) << e2X60Qh_2024)) - ((NU64)IL64(1)))))) == ((NU64)IL64(0)));}}
          else {
            {
              X60Qx_293 = NIM_FALSE;}}
          ;
          returnLabelX60Qh_2027: ;}}
      return X60Qx_293;}}
  ;
  if  (e2_4 <= IL64(9)) {
    {
      return NIM_TRUE;}}
  ;
  if  (e2_4 <= IL64(86)) {
    {
      NB8 X60Qx_294;
      {
        {
          MulCmp_0_sysvq0asl m5X60Qh_2031 = mod5_0_sysvq0asl.a[((NI)minusK_1)];
          X60Qx_294 = (((NU64)(twoF_2 * m5X60Qh_2031.mul_0)) <= m5X60Qh_2031.cmp_0);
          returnLabelX60Qh_2032: ;}}
      return X60Qx_294;}}
  ;
  result_286 = NIM_FALSE;
  return result_286;}
FloatingDecimal64_0_sysvq0asl toDecimal64_0_sysvq0asl(NU64 ieeeSignificand_1, NU64 ieeeExponent_1){
  FloatingDecimal64_0_sysvq0asl result_287;
  NU64 m2_0;
  NI64 e2_5;
  if  ((!(ieeeExponent_1 == ((NU64)IL64(0))))) {
    {
      m2_0 = ((NU64)(((NU64)4503599627370496ull) | ieeeSignificand_1));
      e2_5 = ((NI64)(((NI64)ieeeExponent_1) - ((NI64)IL64(1075))));
      {
        if  ((!(IL64(0) <= ((NI64)- e2_5)))) {
          {
            goto X60QL_295;}}
        ;
        if  ((!(((NI64)- e2_5) < ((NI64)IL64(53))))) {
          {
            goto X60QL_295;}}
        ;
        {
          NB8 X60Qx_296 = multipleOfPow2_1_sysvq0asl(m2_0, ((NI64)- e2_5));
          if  ((!X60Qx_296)) {
            {
              goto X60QL_295;}}
          ;}
        result_287 = (FloatingDecimal64_0_sysvq0asl){
          .significand_0 = ((NU64)(m2_0 >> ((NI64)- e2_5))), .exponent_0 = IL64(0)}
        ;
        return result_287;}
      X60QL_295: ;
      if  ((!(ieeeSignificand_1 == ((NU64)IL64(0))))) {
        goto XC2QXB4Qce_2;}
      ;
      XC2QXB4Qcz_3: ;
      if  ((!(((NU64)IL64(1)) < ieeeExponent_1))) {
        goto XC2QXB4Qce_2;}
      ;
      XC2QXB4Qct_1: ;
      {
        FloatingDecimal64_0_sysvq0asl X60Qx_297 = toDecimal64AsymmetricInterval_0_sysvq0asl(e2_5);
        return X60Qx_297;}
      XC2QXB4Qce_2: ;}}
  else {
    {
      m2_0 = ieeeSignificand_1;
      e2_5 = ((NI64)(IL64(1) - ((NI64)IL64(1075))));}}
  ;
  NB8 isEven_1 = (((NU64)(m2_0 % ((NU64)IL64(2)))) == ((NU64)IL64(0)));
  NB8 acceptLower_0 = isEven_1;
  NB8 acceptUpper_0 = isEven_1;
  NI64 X60Qx_298 = dbFloorLog10Pow2_0_sysvq0asl(e2_5);
  NI64 minusK_3 = ((NI64)(X60Qx_298 - ((NI64)IL64(2))));
  NI64 X60Qx_299 = dbFloorLog2Pow10_0_sysvq0asl(((NI64)- minusK_3));
  NI64 betaMinus1_3 = ((NI64)(e2_5 + X60Qx_299));
  uint64x2_0_sysvq0asl pow10_4 = computePow10_0_sysvq0asl(((NI64)- minusK_3));
  NU32 delta_0 = computeDelta_0_sysvq0asl(pow10_4, betaMinus1_3);
  NU64 twoFl_0 = ((NU64)(((NU64)(((NU64)IL64(2)) * m2_0)) - ((NU64)IL64(1))));
  NU64 twoFc_0 = ((NU64)(((NU64)IL64(2)) * m2_0));
  NU64 twoFr_0 = ((NU64)(((NU64)(((NU64)IL64(2)) * m2_0)) + ((NU64)IL64(1))));
  NU64 zi_1 = mulShift_0_sysvq0asl(((NU64)(twoFr_0 << betaMinus1_3)), pow10_4);
  NU64 q_6 = ((NU64)(zi_1 / ((NU64)((NU32)1000ull))));
  NU32 r_44 = ((NU32)(((NU32)zi_1) - ((NU32)(((NU32)1000ull) * ((NU32)q_6)))));
  if  (r_44 < delta_0) {
    {
      {
        if  ((!(r_44 == ((NU32)IL64(0))))) {
          {
            goto X60QL_301;}}
        ;
        if  (acceptUpper_0) {
          {
            goto X60QL_301;}}
        ;
        {
          NB8 X60Qx_302 = isIntegralEndpoint_0_sysvq0asl(twoFr_0, e2_5, minusK_3);
          if  (X60Qx_302) {
            {
              goto X60QL_300;}}
          ;}
        X60QL_301: ;
        result_287 = (FloatingDecimal64_0_sysvq0asl){
          .significand_0 = q_6, .exponent_0 = ((NI64)(((NI64)(minusK_3 + ((NI64)IL64(2)))) + IL64(1)))}
        ;
        return result_287;}
      X60QL_300: ;
      q_6 = ((NU64)(q_6 - 1ull));
      r_44 = ((NU32)1000ull);}}
  else {
    {
      if  (r_44 == delta_0) {
        {
          {
            if  ((!acceptLower_0)) {
              {
                goto X60QL_305;}}
            ;
            {
              NB8 X60Qx_306 = isIntegralEndpoint_0_sysvq0asl(twoFl_0, e2_5, minusK_3);
              if  (X60Qx_306) {
                {
                  goto X60QL_304;}}
              ;}
            X60QL_305: ;
            {
              NB8 X60Qx_307 = mulParity_0_sysvq0asl(twoFl_0, pow10_4, betaMinus1_3);
              if  ((!X60Qx_307)) {
                {
                  goto X60QL_303;}}
              ;}
            X60QL_304: ;
            result_287 = (FloatingDecimal64_0_sysvq0asl){
              .significand_0 = q_6, .exponent_0 = ((NI64)(((NI64)(minusK_3 + ((NI64)IL64(2)))) + IL64(1)))}
            ;
            return result_287;}
          X60QL_303: ;}}
      else {
        {
          }}
      ;}}
  ;
  q_6 = ((NU64)(q_6 * ((NU64)IL64(10))));
  NU32 dist_0 = ((NU32)(((NU32)(r_44 - ((NU32)(delta_0 / ((NU32)IL64(2)))))) + ((NU32)(((NU32)100ull) / ((NU32)IL64(2))))));
  NU32 distQQ_0 = ((NU32)(dist_0 / ((NU32)IL64(100))));
  q_6 = ((NU64)(q_6 + ((NU64)distQQ_0)));
  if  (dist_0 == ((NU32)(distQQ_0 * ((NU32)IL64(100))))) {
    {
      NB8 approxYParity_0 = (!(((NU32)(dist_0 & ((NU32)IL64(1)))) == ((NU32)IL64(0))));
      {
        NB8 X60Qx_310 = mulParity_0_sysvq0asl(twoFc_0, pow10_4, betaMinus1_3);
        if  (X60Qx_310 == approxYParity_0) {
          {
            goto X60QL_309;}}
        ;
        q_6 = ((NU64)(q_6 - 1ull));}
      goto X60QL_308;
      X60QL_309: ;
      {
        if  (((NU64)(q_6 % ((NU64)IL64(2)))) == ((NU64)IL64(0))) {
          {
            goto X60QL_308;}}
        ;
        {
          NB8 X60Qx_311 = isIntegralMidpoint_0_sysvq0asl(twoFc_0, e2_5, minusK_3);
          if  ((!X60Qx_311)) {
            {
              goto X60QL_308;}}
          ;}
        q_6 = ((NU64)(q_6 - 1ull));}
      X60QL_308: ;}}
  ;
  result_287 = (FloatingDecimal64_0_sysvq0asl){
    .significand_0 = q_6, .exponent_0 = ((NI64)(minusK_3 + ((NI64)IL64(2))))}
  ;
  return result_287;}
static inline NI64 utoa8DigitsSkipTrailingZeros_0_sysvq0asl(openArray_0_Ijk0jkw1_decf3yauh1 buf_8, NI64 pos_3, NU32 digits_3){
  NI64 result_288;
  NU32 q_7 = ((NU32)(digits_3 / ((NU32)IL64(10000))));
  NU32 r_45 = ((NU32)(digits_3 % ((NU32)IL64(10000))));
  NU32 qH_0 = ((NU32)(q_7 / ((NU32)IL64(100))));
  NU32 qL_0 = ((NU32)(q_7 % ((NU32)IL64(100))));
  utoa2Digits_0_sysvq0asl(buf_8, pos_3, qH_0);
  utoa2Digits_0_sysvq0asl(buf_8, ((NI64)(pos_3 + IL64(2))), qL_0);
  if  (r_45 == ((NU32)IL64(0))) {
    {
      NU32 X60Qx_312;
      if  (qL_0 == ((NU32)IL64(0))) {
        {
          X60Qx_312 = qH_0;}}
      else {
        {
          X60Qx_312 = qL_0;}}
      ;
      NI64 X60Qx_313 = trailingZeros2Digits_0_sysvq0asl(X60Qx_312);
      NI64 X60Qx_314;
      if  (qL_0 == ((NU32)IL64(0))) {
        {
          X60Qx_314 = IL64(6);}}
      else {
        {
          X60Qx_314 = IL64(4);}}
      ;
      result_288 = ((NI64)(X60Qx_313 + X60Qx_314));}}
  else {
    {
      NU32 rH_1 = ((NU32)(r_45 / ((NU32)IL64(100))));
      NU32 rL_1 = ((NU32)(r_45 % ((NU32)IL64(100))));
      utoa2Digits_0_sysvq0asl(buf_8, ((NI64)(pos_3 + IL64(4))), rH_1);
      utoa2Digits_0_sysvq0asl(buf_8, ((NI64)(pos_3 + IL64(6))), rL_1);
      NU32 X60Qx_315;
      if  (rL_1 == ((NU32)IL64(0))) {
        {
          X60Qx_315 = rH_1;}}
      else {
        {
          X60Qx_315 = rL_1;}}
      ;
      NI64 X60Qx_316 = trailingZeros2Digits_0_sysvq0asl(X60Qx_315);
      NI64 X60Qx_317;
      if  (rL_1 == ((NU32)IL64(0))) {
        {
          X60Qx_317 = IL64(2);}}
      else {
        {
          X60Qx_317 = IL64(0);}}
      ;
      result_288 = ((NI64)(X60Qx_316 + X60Qx_317));}}
  ;
  return result_288;}
static inline NI64 printDecimalDigitsBackwards_1_sysvq0asl(openArray_0_Ijk0jkw1_decf3yauh1 buf_9, NI64 pos_4, NU64 output64_0){
  NI64 result_289;
  NI64 pos_9 = pos_4;
  NU64 output64_1 = output64_0;
  NI64 tz_2 = IL64(0);
  NI64 nd_1 = IL64(0);
  if  (((NU64)100000000ull) <= output64_1) {
    {
      NU64 q_8 = ((NU64)(output64_1 / ((NU64)100000000ull)));
      NU32 r_46 = ((NU32)((NU64)(output64_1 % ((NU64)100000000ull))));
      output64_1 = q_8;
      pos_9 = ((NI64)(pos_9 - IL64(8)));
      if  ((!(r_46 == ((NU32)IL64(0))))) {
        {
          tz_2 = utoa8DigitsSkipTrailingZeros_0_sysvq0asl(buf_9, pos_9, r_46);}}
      else {
        {
          tz_2 = IL64(8);}}
      ;
      nd_1 = IL64(8);}}
  ;
  NU32 output_2 = ((NU32)output64_1);
  if  (((NU32)IL64(10000)) <= output_2) {
    {
      NU32 q_9 = ((NU32)(output_2 / ((NU32)IL64(10000))));
      NU32 r_47 = ((NU32)(output_2 % ((NU32)IL64(10000))));
      output_2 = q_9;
      pos_9 = ((NI64)(pos_9 - IL64(4)));
      if  ((!(r_47 == ((NU32)IL64(0))))) {
        {
          NU32 rH_2 = ((NU32)(r_47 / ((NU32)IL64(100))));
          NU32 rL_2 = ((NU32)(r_47 % ((NU32)IL64(100))));
          utoa2Digits_0_sysvq0asl(buf_9, pos_9, rH_2);
          utoa2Digits_0_sysvq0asl(buf_9, ((NI64)(pos_9 + IL64(2))), rL_2);
          if  (tz_2 == nd_1) {
            {
              NU32 X60Qx_318;
              if  (rL_2 == ((NU32)IL64(0))) {
                {
                  X60Qx_318 = rH_2;}}
              else {
                {
                  X60Qx_318 = rL_2;}}
              ;
              NI64 X60Qx_319 = trailingZeros2Digits_0_sysvq0asl(X60Qx_318);
              NI64 X60Qx_320;
              if  (rL_2 == ((NU32)IL64(0))) {
                {
                  X60Qx_320 = IL64(2);}}
              else {
                {
                  X60Qx_320 = IL64(0);}}
              ;
              tz_2 = ((NI64)(tz_2 + ((NI64)(X60Qx_319 + X60Qx_320))));}}
          ;}}
      else {
        {
          if  (tz_2 == nd_1) {
            {
              tz_2 = ((NI64)(tz_2 + IL64(4)));}}
          else {
            {
              {
                NI64 X60Qlf_21 = IL64(0);
                NI64 X60Qlf_22 = IL64(3);
                NI64 X60Qii_39 = X60Qlf_21;
                if  (X60Qii_39 <= X60Qlf_22) {
                  while  (NIM_TRUE) {
                    {
                      {
                        NI64 X60Qii_41 = ((NI64)(pos_9 + X60Qii_39));
                        putQ_11_Ixe7539X60Qbody_0_sysvq0asl(buf_9, X60Qii_41, (NC8)'0');}
                      X60Qii_39 = ((NI64)(X60Qii_39 + IL64(1)));}
                    if (!(X60Qii_39 <= X60Qlf_22)) break;}}
                ;
                X60Qii_40: ;}
              XC2QXB4Qlx_1: ;}}
          ;}}
      ;
      nd_1 = ((NI64)(nd_1 + IL64(4)));}}
  ;
  if  (((NU32)IL64(100)) <= output_2) {
    {
      NU32 q_10 = ((NU32)(output_2 / ((NU32)IL64(100))));
      NU32 r_48 = ((NU32)(output_2 % ((NU32)IL64(100))));
      output_2 = q_10;
      pos_9 = ((NI64)(pos_9 - IL64(2)));
      utoa2Digits_0_sysvq0asl(buf_9, pos_9, r_48);
      if  (tz_2 == nd_1) {
        {
          NI64 X60Qx_321 = trailingZeros2Digits_0_sysvq0asl(r_48);
          tz_2 = ((NI64)(tz_2 + X60Qx_321));}}
      ;
      nd_1 = ((NI64)(nd_1 + IL64(2)));
      if  (((NU32)IL64(100)) <= output_2) {
        {
          NU32 q2_1 = ((NU32)(output_2 / ((NU32)IL64(100))));
          NU32 r2_1 = ((NU32)(output_2 % ((NU32)IL64(100))));
          output_2 = q2_1;
          pos_9 = ((NI64)(pos_9 - IL64(2)));
          utoa2Digits_0_sysvq0asl(buf_9, pos_9, r2_1);
          if  (tz_2 == nd_1) {
            {
              NI64 X60Qx_322 = trailingZeros2Digits_0_sysvq0asl(r2_1);
              tz_2 = ((NI64)(tz_2 + X60Qx_322));}}
          ;
          nd_1 = ((NI64)(nd_1 + IL64(2)));}}
      ;}}
  ;
  if  (((NU32)IL64(10)) <= output_2) {
    {
      NU32 q_11 = output_2;
      pos_9 = ((NI64)(pos_9 - IL64(2)));
      utoa2Digits_0_sysvq0asl(buf_9, pos_9, q_11);
      if  (tz_2 == nd_1) {
        {
          NI64 X60Qx_323 = trailingZeros2Digits_0_sysvq0asl(q_11);
          tz_2 = ((NI64)(tz_2 + X60Qx_323));}}
      ;}}
  else {
    {
      NU32 q_12 = output_2;
      pos_9 = ((NI64)(pos_9 - IL64(1)));
      NI64 idx_38 = pos_9;
      NC8 X60Qx_324 = chr_0_sysvq0asl(((NI64)(((NI64)(NC8)'0') + ((NI64)q_12))));
      putQ_11_Ixe7539X60Qbody_0_sysvq0asl(buf_9, idx_38, X60Qx_324);}}
  ;
  result_289 = tz_2;
  return result_289;}
static inline NI64 decimalLength_1_sysvq0asl(NU64 v_5){
  NI64 result_290;
  if  ((!(((NU32)((NU64)(v_5 >> IL64(32)))) == ((NU32)IL64(0))))) {
    {
      if  (((NU64)10000000000000000ull) <= v_5) {
        {
          return IL64(17);}}
      ;
      if  (((NU64)1000000000000000ull) <= v_5) {
        {
          return IL64(16);}}
      ;
      if  (((NU64)100000000000000ull) <= v_5) {
        {
          return IL64(15);}}
      ;
      if  (((NU64)10000000000000ull) <= v_5) {
        {
          return IL64(14);}}
      ;
      if  (((NU64)1000000000000ull) <= v_5) {
        {
          return IL64(13);}}
      ;
      if  (((NU64)100000000000ull) <= v_5) {
        {
          return IL64(12);}}
      ;
      if  (((NU64)10000000000ull) <= v_5) {
        {
          return IL64(11);}}
      ;
      return IL64(10);}}
  ;
  NU32 v32_0 = ((NU32)v_5);
  if  (((NU32)1000000000ull) <= v32_0) {
    {
      return IL64(10);}}
  ;
  if  (((NU32)100000000ull) <= v32_0) {
    {
      return IL64(9);}}
  ;
  if  (((NU32)10000000ull) <= v32_0) {
    {
      return IL64(8);}}
  ;
  if  (((NU32)1000000ull) <= v32_0) {
    {
      return IL64(7);}}
  ;
  if  (((NU32)100000ull) <= v32_0) {
    {
      return IL64(6);}}
  ;
  if  (((NU32)10000ull) <= v32_0) {
    {
      return IL64(5);}}
  ;
  if  (((NU32)1000ull) <= v32_0) {
    {
      return IL64(4);}}
  ;
  if  (((NU32)100ull) <= v32_0) {
    {
      return IL64(3);}}
  ;
  if  (((NU32)10ull) <= v32_0) {
    {
      return IL64(2);}}
  ;
  result_290 = IL64(1);
  return result_290;}
static inline NI64 formatDigits_1_sysvq0asl(openArray_0_Ijk0jkw1_decf3yauh1 buffer_2, NI64 pos_5, NU64 digits_4, NI64 decimalExponent_1, NB8 forceTrailingDotZero_2){
  NI64 result_291;
  NI64 pos_10 = pos_5;
  NI64 numDigits_1 = decimalLength_1_sysvq0asl(digits_4);
  NI64 decimalPoint_1 = ((NI64)(numDigits_1 + decimalExponent_1));
  NB8 X60Qx_325;
  if  (((NI64)IL64(-6)) <= decimalPoint_1) {
    {
      X60Qx_325 = (decimalPoint_1 <= ((NI64)IL64(17)));}}
  else {
    {
      X60Qx_325 = NIM_FALSE;}}
  ;
  NB8 useFixed_1 = X60Qx_325;
  {
    NI64 X60Qlf_24 = IL64(0);
    NI64 X60Qlf_25 = IL64(32);
    NI64 X60Qii_42 = X60Qlf_24;
    if  (X60Qii_42 < X60Qlf_25) {
      while  (NIM_TRUE) {
        {
          {
            NI64 X60Qii_44 = ((NI64)(pos_10 + X60Qii_42));
            putQ_11_Ixe7539X60Qbody_0_sysvq0asl(buffer_2, X60Qii_44, (NC8)'0');}
          X60Qii_42 = ((NI64)(X60Qii_42 + IL64(1)));}
        if (!(X60Qii_42 < X60Qlf_25)) break;}}
    ;
    X60Qii_43: ;}
  XC2QXB4Qlx_1: ;
  NI64 decimalDigitsPosition_1;
  if  (useFixed_1) {
    {
      if  (decimalPoint_1 <= IL64(0)) {
        {
          decimalDigitsPosition_1 = ((NI64)(IL64(2) - decimalPoint_1));}}
      else {
        {
          decimalDigitsPosition_1 = IL64(0);}}
      ;}}
  else {
    {
      decimalDigitsPosition_1 = IL64(1);}}
  ;
  NI64 digitsEnd_1 = ((NI64)(((NI64)(pos_10 + decimalDigitsPosition_1)) + numDigits_1));
  NI64 tz_3 = printDecimalDigitsBackwards_1_sysvq0asl(buffer_2, digitsEnd_1, digits_4);
  digitsEnd_1 = ((NI64)(digitsEnd_1 - tz_3));
  numDigits_1 = ((NI64)(numDigits_1 - tz_3));
  if  (useFixed_1) {
    {
      if  (decimalPoint_1 <= IL64(0)) {
        {
          NI64 idx_40 = ((NI64)(pos_10 + IL64(1)));
          putQ_11_Ixe7539X60Qbody_0_sysvq0asl(buffer_2, idx_40, (NC8)'.');
          pos_10 = digitsEnd_1;}}
      else {
        {
          if  (decimalPoint_1 < numDigits_1) {
            {
              X60Qt_0_IAarrayAcS8ZS16_sysvq0asl tmp_3 = default_25_In9kkhs1_sysvq0asl();
              {
                NI64 X60Qlf_27 = IL64(0);
                NI64 X60Qlf_28 = IL64(16);
                NI64 X60Qii_45 = X60Qlf_27;
                if  (X60Qii_45 < X60Qlf_28) {
                  while  (NIM_TRUE) {
                    {
                      {
                        NI64 X60Qii_47 = ((NI64)(((NI64)(X60Qii_45 + pos_10)) + decimalPoint_1));
                        NC8* X60Qii_48 = getQ_11_I4d9let1X60Qbody_0_sysvq0asl(buffer_2, X60Qii_47);
                        tmp_3.a[((NI)X60Qii_45)] = (*X60Qii_48);}
                      X60Qii_45 = ((NI64)(X60Qii_45 + IL64(1)));}
                    if (!(X60Qii_45 < X60Qlf_28)) break;}}
                ;
                X60Qii_46: ;}
              XC2QXB4Qlx_3: ;
              {
                NI64 X60Qlf_30 = IL64(0);
                NI64 X60Qlf_31 = IL64(16);
                NI64 X60Qii_49 = X60Qlf_30;
                if  (X60Qii_49 < X60Qlf_31) {
                  while  (NIM_TRUE) {
                    {
                      {
                        NI64 X60Qii_51 = ((NI64)(((NI64)(((NI64)(X60Qii_49 + pos_10)) + decimalPoint_1)) + IL64(1)));
                        putQ_11_Ixe7539X60Qbody_0_sysvq0asl(buffer_2, X60Qii_51, tmp_3.a[((NI)X60Qii_49)]);}
                      X60Qii_49 = ((NI64)(X60Qii_49 + IL64(1)));}
                    if (!(X60Qii_49 < X60Qlf_31)) break;}}
                ;
                X60Qii_50: ;}
              XC2QXB4Qlx_5: ;
              NI64 idx_43 = ((NI64)(pos_10 + decimalPoint_1));
              putQ_11_Ixe7539X60Qbody_0_sysvq0asl(buffer_2, idx_43, (NC8)'.');
              pos_10 = ((NI64)(digitsEnd_1 + IL64(1)));}}
          else {
            {
              pos_10 = ((NI64)(pos_10 + decimalPoint_1));
              if  (forceTrailingDotZero_2) {
                {
                  NI64 idx_44 = pos_10;
                  putQ_11_Ixe7539X60Qbody_0_sysvq0asl(buffer_2, idx_44, (NC8)'.');
                  NI64 idx_45 = ((NI64)(pos_10 + IL64(1)));
                  putQ_11_Ixe7539X60Qbody_0_sysvq0asl(buffer_2, idx_45, (NC8)'0');
                  pos_10 = ((NI64)(pos_10 + IL64(2)));}}
              ;}}
          ;}}
      ;}}
  else {
    {
      NI64 idx_47 = pos_10;
      NI64 idx_46 = ((NI64)(pos_10 + IL64(1)));
      NC8* X60Qx_327 = getQ_11_I4d9let1X60Qbody_0_sysvq0asl(buffer_2, idx_46);
      putQ_11_Ixe7539X60Qbody_0_sysvq0asl(buffer_2, idx_47, (*X60Qx_327));
      if  (numDigits_1 == IL64(1)) {
        {
          pos_10 = ((NI64)(pos_10 + IL64(1)));}}
      else {
        {
          NI64 idx_48 = ((NI64)(pos_10 + IL64(1)));
          putQ_11_Ixe7539X60Qbody_0_sysvq0asl(buffer_2, idx_48, (NC8)'.');
          pos_10 = digitsEnd_1;}}
      ;
      NI64 scientificExponent_1 = ((NI64)(decimalPoint_1 - IL64(1)));
      NI64 idx_49 = pos_10;
      putQ_11_Ixe7539X60Qbody_0_sysvq0asl(buffer_2, idx_49, (NC8)'e');
      NI64 idx_50 = ((NI64)(pos_10 + IL64(1)));
      NC8 X60Qx_328;
      if  (scientificExponent_1 < IL64(0)) {
        {
          X60Qx_328 = (NC8)'-';}}
      else {
        {
          X60Qx_328 = (NC8)'+';}}
      ;
      putQ_11_Ixe7539X60Qbody_0_sysvq0asl(buffer_2, idx_50, X60Qx_328);
      pos_10 = ((NI64)(pos_10 + IL64(2)));
      NI64 X60Qx_329;
      if  (scientificExponent_1 < IL64(0)) {
        {
          X60Qx_329 = ((NI64)- scientificExponent_1);}}
      else {
        {
          X60Qx_329 = scientificExponent_1;}}
      ;
      NU32 k_4 = ((NU32)X60Qx_329);
      if  (k_4 < ((NU32)IL64(10))) {
        {
          NI64 idx_51 = pos_10;
          NC8 X60Qx_330 = chr_0_sysvq0asl(((NI64)(((NI64)(NC8)'0') + ((NI64)k_4))));
          putQ_11_Ixe7539X60Qbody_0_sysvq0asl(buffer_2, idx_51, X60Qx_330);
          pos_10 = ((NI64)(pos_10 + IL64(1)));}}
      else {
        {
          if  (k_4 < ((NU32)IL64(100))) {
            {
              utoa2Digits_0_sysvq0asl(buffer_2, pos_10, k_4);
              pos_10 = ((NI64)(pos_10 + IL64(2)));}}
          else {
            {
              NU32 q_13 = ((NU32)(k_4 / ((NU32)IL64(100))));
              NU32 r_49 = ((NU32)(k_4 % ((NU32)IL64(100))));
              NI64 idx_52 = pos_10;
              NC8 X60Qx_331 = chr_0_sysvq0asl(((NI64)(((NI64)(NC8)'0') + ((NI64)q_13))));
              putQ_11_Ixe7539X60Qbody_0_sysvq0asl(buffer_2, idx_52, X60Qx_331);
              pos_10 = ((NI64)(pos_10 + IL64(1)));
              utoa2Digits_0_sysvq0asl(buffer_2, pos_10, r_49);
              pos_10 = ((NI64)(pos_10 + IL64(2)));}}
          ;}}
      ;}}
  ;
  result_291 = pos_10;
  return result_291;}
NI64 toChars_0_sysvq0asl(openArray_0_Ijk0jkw1_decf3yauh1 buffer_3, NF64 v_6, NB8 forceTrailingDotZero_3){
  NI64 result_292;
  NI64 pos_11 = IL64(0);
  Double_0_sysvq0asl double_0 = constructDouble_0_sysvq0asl(v_6);
  NU64 significand_1 = physicalSignificand_1_sysvq0asl(double_0);
  NU64 exponent_1 = physicalExponent_1_sysvq0asl(double_0);
  if  ((!(exponent_1 == ((NU64)2047ull)))) {
    {
      NI64 idx_53 = pos_11;
      putQ_11_Ixe7539X60Qbody_0_sysvq0asl(buffer_3, idx_53, (NC8)'-');
      NI64 X60Qx_332 = signBit_1_sysvq0asl(double_0);
      pos_11 = ((NI64)(pos_11 + X60Qx_332));
      if  ((!(exponent_1 == ((NU64)IL64(0))))) {
        goto XC2QXB4Qct_1;}
      ;
      XC2QXB4Qcz_4: ;
      if  (significand_1 == ((NU64)IL64(0))) {
        goto XC2QXB4Qcl_3;}
      ;
      XC2QXB4Qct_1: ;
      {
        FloatingDecimal64_0_sysvq0asl dec_1 = toDecimal64_0_sysvq0asl(significand_1, exponent_1);
        NI64 X60Qx_333 = formatDigits_1_sysvq0asl(buffer_3, pos_11, dec_1.significand_0, dec_1.exponent_0, forceTrailingDotZero_3);
        return X60Qx_333;}
      goto XC2QXB4Qce_2;
      XC2QXB4Qcl_3: ;
      {
        NI64 idx_54 = pos_11;
        putQ_11_Ixe7539X60Qbody_0_sysvq0asl(buffer_3, idx_54, (NC8)'0');
        NI64 idx_55 = ((NI64)(pos_11 + IL64(1)));
        putQ_11_Ixe7539X60Qbody_0_sysvq0asl(buffer_3, idx_55, (NC8)'.');
        NI64 idx_56 = ((NI64)(pos_11 + IL64(2)));
        putQ_11_Ixe7539X60Qbody_0_sysvq0asl(buffer_3, idx_56, (NC8)'0');
        NI64 idx_57 = ((NI64)(pos_11 + IL64(3)));
        putQ_11_Ixe7539X60Qbody_0_sysvq0asl(buffer_3, idx_57, (NC8)' ');
        NI64 X60Qx_334;
        if  (forceTrailingDotZero_3) {
          {
            X60Qx_334 = IL64(3);}}
        else {
          {
            X60Qx_334 = IL64(1);}}
        ;
        pos_11 = ((NI64)(pos_11 + X60Qx_334));
        return pos_11;}
      XC2QXB4Qce_2: ;}}
  ;
  if  (significand_1 == ((NU64)IL64(0))) {
    {
      NI64 idx_58 = pos_11;
      putQ_11_Ixe7539X60Qbody_0_sysvq0asl(buffer_3, idx_58, (NC8)'-');
      NI64 X60Qx_335 = signBit_1_sysvq0asl(double_0);
      pos_11 = ((NI64)(pos_11 + X60Qx_335));
      NI64 idx_59 = pos_11;
      putQ_11_Ixe7539X60Qbody_0_sysvq0asl(buffer_3, idx_59, (NC8)'i');
      NI64 idx_60 = ((NI64)(pos_11 + IL64(1)));
      putQ_11_Ixe7539X60Qbody_0_sysvq0asl(buffer_3, idx_60, (NC8)'n');
      NI64 idx_61 = ((NI64)(pos_11 + IL64(2)));
      putQ_11_Ixe7539X60Qbody_0_sysvq0asl(buffer_3, idx_61, (NC8)'f');
      NI64 idx_62 = ((NI64)(pos_11 + IL64(3)));
      putQ_11_Ixe7539X60Qbody_0_sysvq0asl(buffer_3, idx_62, (NC8)' ');
      result_292 = ((NI64)(pos_11 + IL64(3)));
      return result_292;}}
  else {
    {
      NI64 idx_63 = pos_11;
      putQ_11_Ixe7539X60Qbody_0_sysvq0asl(buffer_3, idx_63, (NC8)'n');
      NI64 idx_64 = ((NI64)(pos_11 + IL64(1)));
      putQ_11_Ixe7539X60Qbody_0_sysvq0asl(buffer_3, idx_64, (NC8)'a');
      NI64 idx_65 = ((NI64)(pos_11 + IL64(2)));
      putQ_11_Ixe7539X60Qbody_0_sysvq0asl(buffer_3, idx_65, (NC8)'n');
      NI64 idx_66 = ((NI64)(pos_11 + IL64(3)));
      putQ_11_Ixe7539X60Qbody_0_sysvq0asl(buffer_3, idx_66, (NC8)' ');
      result_292 = ((NI64)(pos_11 + IL64(3)));
      return result_292;}}
  ;
  return result_292;}
void addFloat_0_sysvq0asl(string_0_sysvq0asl* result_0, NF64 x_388){
  X60Qt_0_IAarrayAcS8ZS65_sysvq0asl buffer_4;
  {
    {
      openArray_0_Ijk0jkw1_decf3yauh1 X60QxX60Qh_2034;
      {
        {
          if  (((NI64)(((NI64)(((NI64)((NI64)IL64(64))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
            {
              X60QxX60Qh_2034 = (openArray_0_Ijk0jkw1_decf3yauh1){
                .a_0 = NIM_NIL, .len_0 = IL64(0)}
              ;}}
          else {
            {
              X60QxX60Qh_2034 = (openArray_0_Ijk0jkw1_decf3yauh1){
                .a_0 = ((NC8*)(&(*(&buffer_4)))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(64))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
              ;}}
          ;
          returnLabelX60Qh_2044: ;}}
      {
        openArray_0_Ijk0jkw1_decf3yauh1 X60QlfX60Qh_2035 = X60QxX60Qh_2034;
        NI64 X60QiiX60Qh_2036 = IL64(0);
        NI64 X60QiiX60Qh_2037;
        {
          {
            X60QiiX60Qh_2037 = X60QlfX60Qh_2035.len_0;
            returnLabelX60Qh_2047: ;}}
        if  (X60QiiX60Qh_2036 < X60QiiX60Qh_2037) {
          while  (NIM_TRUE) {
            NC8* X60QiiX60Qh_2038;
            {
              {
                X60QiiX60Qh_2038 = (&X60QlfX60Qh_2035.a_0[X60QiiX60Qh_2036]);
                returnLabelX60Qh_2051: ;}}
            {
              (*X60QiiX60Qh_2038) = (NC8)'\000';}
            X60QiiX60Qh_2036 = ((NI64)(X60QiiX60Qh_2036 + IL64(1)));
            {
              {
                X60QiiX60Qh_2037 = X60QlfX60Qh_2035.len_0;
                returnLabelX60Qh_2054: ;}}
            if (!(X60QiiX60Qh_2036 < X60QiiX60Qh_2037)) break;}}
        ;
        X60QiiX60Qh_2039: ;}
      XC2QXB4QlxX60Qh_2040: ;
      returnLabelX60Qh_2041: ;}}
  openArray_0_Ijk0jkw1_decf3yauh1 X60Qx_336;
  {
    {
      if  (((NI64)(((NI64)(((NI64)((NI64)IL64(64))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
        {
          X60Qx_336 = (openArray_0_Ijk0jkw1_decf3yauh1){
            .a_0 = NIM_NIL, .len_0 = IL64(0)}
          ;}}
      else {
        {
          X60Qx_336 = (openArray_0_Ijk0jkw1_decf3yauh1){
            .a_0 = ((NC8*)(&(*(&buffer_4)))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(64))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
          ;}}
      ;
      returnLabelX60Qh_2057: ;}}
  NI64 n_17 = toChars_0_sysvq0asl(X60Qx_336, x_388, NIM_TRUE);
  if  (IL64(0) < n_17) {
    {
      openArray_0_Ijk0jkw1_decf3yauh1 X60Qx_337;
      {
        {
          if  (((NI64)(((NI64)(((NI64)((NI64)IL64(64))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
            {
              X60Qx_337 = (openArray_0_Ijk0jkw1_decf3yauh1){
                .a_0 = NIM_NIL, .len_0 = IL64(0)}
              ;}}
          else {
            {
              X60Qx_337 = (openArray_0_Ijk0jkw1_decf3yauh1){
                .a_0 = ((NC8*)(&(*(&buffer_4)))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(64))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
              ;}}
          ;
          returnLabelX60Qh_2060: ;}}
      openArray_0_Ijk0jkw1_decf3yauh1 X60Qx_338 = toOpenArray_4_Ijjbanx1_party5a2l1(X60Qx_337, IL64(0), ((NI64)(n_17 - IL64(1))));
      {
        {
          if  (IL64(0) < X60Qx_338.len_0) {
            {
              NI64 startX60Qh_2063;
              {
                string_0_sysvq0asl sX60Qh_2067 = (*result_0);
                {
                  {
                    {
                      startX60Qh_2063 = ((NI64)((NU64)(sX60Qh_2067.bytes_0 & 255ull)));
                      returnLabelX60Qh_2072: ;}}
                  if  (((NI64)IL64(14)) < startX60Qh_2063) {
                    {
                      startX60Qh_2063 = (*sX60Qh_2067.more_0).fullLen_0;}}
                  ;
                  returnLabelX60Qh_2069: ;}}
              NC8* pX60Qh_2064;
              {
                NI64 newLenX60Qh_2074 = ((NI64)(startX60Qh_2063 + X60Qx_338.len_0));
                {
                  NI64 slX60Qh_2077;
                  {
                    {
                      slX60Qh_2077 = ((NI64)((NU64)((*result_0).bytes_0 & 255ull)));
                      returnLabelX60Qh_2085: ;}}
                  if  ((!(newLenX60Qh_2074 <= ((NI64)IL64(14))))) {
                    goto XC2QXB4QclX60Qh_2080;}
                  ;
                  XC2QXB4QczX60Qh_2078: ;
                  if  ((!(slX60Qh_2077 <= ((NI64)IL64(14))))) {
                    goto XC2QXB4QclX60Qh_2080;}
                  ;
                  XC2QXB4QctX60Qh_2079: ;
                  {
                    if  ((!(newLenX60Qh_2074 == slX60Qh_2077))) {
                      {
                        (*((NU8*)(&(*result_0).bytes_0))) = ((NU8)newLenX60Qh_2074);}}
                    ;
                    pX60Qh_2064 = ((NC8*)((NU64)(((NU64)((NC8*)((NU64)(((NU64)(&(*result_0).bytes_0)) + 1ull)))) + ((NU64)startX60Qh_2063))));}
                  goto XC2QXB4QceX60Qh_2081;
                  XC2QXB4QclX60Qh_2080: ;
                  {
                    pX60Qh_2064 = beginStoreLong_0_sysvq0asl(result_0, slX60Qh_2077, newLenX60Qh_2074, startX60Qh_2063);}
                  XC2QXB4QceX60Qh_2081: ;
                  returnLabelX60Qh_2082: ;}}
              if  ((!(pX60Qh_2064 == NIM_NIL))) {
                {
                  NC8* X60QxX60Qh_2065;
                  {
                    {
                      X60QxX60Qh_2065 = (&X60Qx_338.a_0[IL64(0)]);
                      returnLabelX60Qh_2089: ;}}
                  {
                    void* destX60Qh_2090 = ((void*)pX60Qh_2064);
                    void* srcX60Qh_2091 = ((void*)(&(*X60QxX60Qh_2065)));
                    NI64 sizeX60Qh_2092 = X60Qx_338.len_0;
                    {
                      memcpy(destX60Qh_2090, srcX60Qh_2091, ((size_t)sizeX60Qh_2092));
                      returnLabelX60Qh_2093: ;}}
                  if  (startX60Qh_2063 < ((NI64)IL64(7))) {
                    {
                      {
                        {
                          NI64 X60QxX60Qh_2095;
                          {
                            {
                              X60QxX60Qh_2095 = ((NI64)((NU64)((*result_0).bytes_0 & 255ull)));
                              returnLabelX60Qh_2099: ;}}
                          if  (((NI64)IL64(14)) < X60QxX60Qh_2095) {
                            {
                              {
                                void* destX60Qh_2100 = ((void*)((NC8*)((NU64)(((NU64)(&(*result_0).bytes_0)) + 1ull))));
                                void* srcX60Qh_2101 = ((void*)(&(*(*result_0).more_0).data_0[IL64(0)]));
                                {
                                  memcpy(destX60Qh_2100, srcX60Qh_2101, ((size_t)((NI64)IL64(7))));
                                  returnLabelX60Qh_2103: ;}}}}
                          ;
                          returnLabelX60Qh_2096: ;}}}}
                  ;}}
              ;}}
          ;
          returnLabelX60Qh_2066: ;}}}}
  ;}
string_0_sysvq0asl dollarQ_8_sysvq0asl(NF64 x_412){
  string_0_sysvq0asl result_319;
  {
    {
      (*(&result_319)).bytes_0 = ((NU64)IL64(0));
      returnLabelX60Qh_2342: ;}}
  result_319 = (string_0_sysvq0asl){
    .bytes_0 = 0ull, .more_0 = NIM_NIL}
  ;
  {
    {
      X60Qt_0_IAarrayAcS8ZS65_sysvq0asl bufferX60Qh_2345;
      {
        {
          openArray_0_Ijk0jkw1_decf3yauh1 X60QxX60Qh_2352;
          {
            {
              if  (((NI64)(((NI64)(((NI64)((NI64)IL64(64))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
                {
                  X60QxX60Qh_2352 = (openArray_0_Ijk0jkw1_decf3yauh1){
                    .a_0 = NIM_NIL, .len_0 = IL64(0)}
                  ;}}
              else {
                {
                  X60QxX60Qh_2352 = (openArray_0_Ijk0jkw1_decf3yauh1){
                    .a_0 = ((NC8*)(&(*(&bufferX60Qh_2345)))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(64))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
                  ;}}
              ;
              returnLabelX60Qh_2362: ;}}
          {
            openArray_0_Ijk0jkw1_decf3yauh1 X60QlfX60Qh_2353 = X60QxX60Qh_2352;
            NI64 X60QiiX60Qh_2354 = IL64(0);
            NI64 X60QiiX60Qh_2355;
            {
              {
                X60QiiX60Qh_2355 = X60QlfX60Qh_2353.len_0;
                returnLabelX60Qh_2365: ;}}
            if  (X60QiiX60Qh_2354 < X60QiiX60Qh_2355) {
              while  (NIM_TRUE) {
                NC8* X60QiiX60Qh_2356;
                {
                  {
                    X60QiiX60Qh_2356 = (&X60QlfX60Qh_2353.a_0[X60QiiX60Qh_2354]);
                    returnLabelX60Qh_2369: ;}}
                {
                  (*X60QiiX60Qh_2356) = (NC8)'\000';}
                X60QiiX60Qh_2354 = ((NI64)(X60QiiX60Qh_2354 + IL64(1)));
                {
                  {
                    X60QiiX60Qh_2355 = X60QlfX60Qh_2353.len_0;
                    returnLabelX60Qh_2372: ;}}
                if (!(X60QiiX60Qh_2354 < X60QiiX60Qh_2355)) break;}}
            ;
            X60QiiX60Qh_2357: ;}
          XC2QXB4QlxX60Qh_2358: ;
          returnLabelX60Qh_2359: ;}}
      openArray_0_Ijk0jkw1_decf3yauh1 X60QxX60Qh_2346;
      {
        {
          if  (((NI64)(((NI64)(((NI64)((NI64)IL64(64))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
            {
              X60QxX60Qh_2346 = (openArray_0_Ijk0jkw1_decf3yauh1){
                .a_0 = NIM_NIL, .len_0 = IL64(0)}
              ;}}
          else {
            {
              X60QxX60Qh_2346 = (openArray_0_Ijk0jkw1_decf3yauh1){
                .a_0 = ((NC8*)(&(*(&bufferX60Qh_2345)))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(64))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
              ;}}
          ;
          returnLabelX60Qh_2375: ;}}
      NI64 nX60Qh_2347 = toChars_0_sysvq0asl(X60QxX60Qh_2346, x_412, NIM_TRUE);
      if  (IL64(0) < nX60Qh_2347) {
        {
          openArray_0_Ijk0jkw1_decf3yauh1 X60QxX60Qh_2348;
          {
            {
              if  (((NI64)(((NI64)(((NI64)((NI64)IL64(64))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
                {
                  X60QxX60Qh_2348 = (openArray_0_Ijk0jkw1_decf3yauh1){
                    .a_0 = NIM_NIL, .len_0 = IL64(0)}
                  ;}}
              else {
                {
                  X60QxX60Qh_2348 = (openArray_0_Ijk0jkw1_decf3yauh1){
                    .a_0 = ((NC8*)(&(*(&bufferX60Qh_2345)))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(64))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
                  ;}}
              ;
              returnLabelX60Qh_2378: ;}}
          openArray_0_Ijk0jkw1_decf3yauh1 X60QxX60Qh_2349 = toOpenArray_4_Ijjbanx1_party5a2l1(X60QxX60Qh_2348, IL64(0), ((NI64)(nX60Qh_2347 - IL64(1))));
          {
            {
              if  (IL64(0) < X60QxX60Qh_2349.len_0) {
                {
                  NI64 startX60Qh_2381;
                  {
                    string_0_sysvq0asl sX60Qh_2385 = (*(&result_319));
                    {
                      {
                        {
                          startX60Qh_2381 = ((NI64)((NU64)(sX60Qh_2385.bytes_0 & 255ull)));
                          returnLabelX60Qh_2390: ;}}
                      if  (((NI64)IL64(14)) < startX60Qh_2381) {
                        {
                          startX60Qh_2381 = (*sX60Qh_2385.more_0).fullLen_0;}}
                      ;
                      returnLabelX60Qh_2387: ;}}
                  NC8* pX60Qh_2382;
                  {
                    NI64 newLenX60Qh_2392 = ((NI64)(startX60Qh_2381 + X60QxX60Qh_2349.len_0));
                    {
                      NI64 slX60Qh_2395;
                      {
                        {
                          slX60Qh_2395 = ((NI64)((NU64)((*(&result_319)).bytes_0 & 255ull)));
                          returnLabelX60Qh_2403: ;}}
                      if  ((!(newLenX60Qh_2392 <= ((NI64)IL64(14))))) {
                        goto XC2QXB4QclX60Qh_2398;}
                      ;
                      XC2QXB4QczX60Qh_2396: ;
                      if  ((!(slX60Qh_2395 <= ((NI64)IL64(14))))) {
                        goto XC2QXB4QclX60Qh_2398;}
                      ;
                      XC2QXB4QctX60Qh_2397: ;
                      {
                        if  ((!(newLenX60Qh_2392 == slX60Qh_2395))) {
                          {
                            (*((NU8*)(&(*(&result_319)).bytes_0))) = ((NU8)newLenX60Qh_2392);}}
                        ;
                        pX60Qh_2382 = ((NC8*)((NU64)(((NU64)((NC8*)((NU64)(((NU64)(&(*(&result_319)).bytes_0)) + 1ull)))) + ((NU64)startX60Qh_2381))));}
                      goto XC2QXB4QceX60Qh_2399;
                      XC2QXB4QclX60Qh_2398: ;
                      {
                        pX60Qh_2382 = beginStoreLong_0_sysvq0asl((&result_319), slX60Qh_2395, newLenX60Qh_2392, startX60Qh_2381);}
                      XC2QXB4QceX60Qh_2399: ;
                      returnLabelX60Qh_2400: ;}}
                  if  ((!(pX60Qh_2382 == NIM_NIL))) {
                    {
                      NC8* X60QxX60Qh_2383;
                      {
                        {
                          X60QxX60Qh_2383 = (&X60QxX60Qh_2349.a_0[IL64(0)]);
                          returnLabelX60Qh_2407: ;}}
                      {
                        void* destX60Qh_2408 = ((void*)pX60Qh_2382);
                        void* srcX60Qh_2409 = ((void*)(&(*X60QxX60Qh_2383)));
                        NI64 sizeX60Qh_2410 = X60QxX60Qh_2349.len_0;
                        {
                          memcpy(destX60Qh_2408, srcX60Qh_2409, ((size_t)sizeX60Qh_2410));
                          returnLabelX60Qh_2411: ;}}
                      if  (startX60Qh_2381 < ((NI64)IL64(7))) {
                        {
                          {
                            {
                              NI64 X60QxX60Qh_2413;
                              {
                                {
                                  X60QxX60Qh_2413 = ((NI64)((NU64)((*(&result_319)).bytes_0 & 255ull)));
                                  returnLabelX60Qh_2417: ;}}
                              if  (((NI64)IL64(14)) < X60QxX60Qh_2413) {
                                {
                                  {
                                    void* destX60Qh_2418 = ((void*)((NC8*)((NU64)(((NU64)(&(*(&result_319)).bytes_0)) + 1ull))));
                                    void* srcX60Qh_2419 = ((void*)(&(*(*(&result_319)).more_0).data_0[IL64(0)]));
                                    {
                                      memcpy(destX60Qh_2418, srcX60Qh_2419, ((size_t)((NI64)IL64(7))));
                                      returnLabelX60Qh_2421: ;}}}}
                              ;
                              returnLabelX60Qh_2414: ;}}}}
                      ;}}
                  ;}}
              ;
              returnLabelX60Qh_2384: ;}}}}
      ;
      returnLabelX60Qh_2350: ;}}
  return result_319;}
static inline void listAdd_0_Ik4wxhz_sysvq0asl(SmallChunk_0_sysvq0asl** head_5, SmallChunk_0_sysvq0asl* c_47){
  (*c_47).next_0 = (*head_5);
  if  ((!((*head_5) == NIM_NIL))) {
    {
      (*(*head_5)).prev_0 = c_47;}}
  ;
  (*head_5) = c_47;}
static inline void listRemove_0_Ibzev091_sysvq0asl(SmallChunk_0_sysvq0asl** head_6, SmallChunk_0_sysvq0asl* c_48){
  if  (c_48 == (*head_6)) {
    {
      (*head_6) = (*c_48).next_0;
      if  ((!((*head_6) == NIM_NIL))) {
        {
          (*(*head_6)).prev_0 = NIM_NIL;}}
      ;}}
  else {
    {
      (*(*c_48).prev_0).next_0 = (*c_48).next_0;
      if  ((!((*c_48).next_0 == NIM_NIL))) {
        {
          (*(*c_48).next_0).prev_0 = (*c_48).prev_0;}}
      ;}}
  ;
  (*c_48).next_0 = NIM_NIL;
  (*c_48).prev_0 = NIM_NIL;}
static inline NC8* getQ_11_I4d9let1X60Qbody_0_sysvq0asl(openArray_0_Ijk0jkw1_decf3yauh1 xX60Qb_440, NI64 idxX60Qb_67){
  NC8* result_336;
  result_336 = (&xX60Qb_440.a_0[idxX60Qb_67]);
  return result_336;}
N_NOINLINE void raiseIndexError3_0_Ice8haj1_sysvq0asl(NI64 i_81, NI64 a_106, NI64 b_48){
  writeErr_0_sysvq0asl((string_0_sysvq0asl){
    .bytes_0 = 8007532514336729598ull, .more_0 = (&strlit_0_I7354798776596304623_sysvq0asl)}
  );
  writeErr_2_sysvq0asl(i_81);
  writeErr_0_sysvq0asl((string_0_sysvq0asl){
    .bytes_0 = 2336921205458477063ull, .more_0 = NIM_NIL}
  );
  writeErr_2_sysvq0asl(a_106);
  writeErr_0_sysvq0asl((string_0_sysvq0asl){
    .bytes_0 = 3026434ull, .more_0 = NIM_NIL}
  );
  writeErr_2_sysvq0asl(b_48);
  writeErr_0_sysvq0asl((string_0_sysvq0asl){
    .bytes_0 = 2561ull, .more_0 = NIM_NIL}
  );
  die_0_sysvq0asl(((NI32)IL64(1)));}
N_NOINLINE void raiseIndexError3_0_Ils6gq61_sysvq0asl(NU64 i_82, NU64 a_107, NU64 b_49){
  writeErr_0_sysvq0asl((string_0_sysvq0asl){
    .bytes_0 = 8007532514336729598ull, .more_0 = (&strlit_0_I7354798776596304623_sysvq0asl)}
  );
  writeErr_3_sysvq0asl(i_82);
  writeErr_0_sysvq0asl((string_0_sysvq0asl){
    .bytes_0 = 2336921205458477063ull, .more_0 = NIM_NIL}
  );
  writeErr_3_sysvq0asl(a_107);
  writeErr_0_sysvq0asl((string_0_sysvq0asl){
    .bytes_0 = 3026434ull, .more_0 = NIM_NIL}
  );
  writeErr_3_sysvq0asl(b_49);
  writeErr_0_sysvq0asl((string_0_sysvq0asl){
    .bytes_0 = 2561ull, .more_0 = NIM_NIL}
  );
  die_0_sysvq0asl(((NI32)IL64(1)));}
static inline void putQ_11_Ixe7539X60Qbody_0_sysvq0asl(openArray_0_Ijk0jkw1_decf3yauh1 xX60Qb_441, NI64 iX60Qb_83, NC8 elemX60Qb_14){
  NC8* X60Qx_360;
  {
    {
      X60Qx_360 = (&xX60Qb_441.a_0[iX60Qb_83]);
      returnLabelX60Qh_2668: ;}}
  (*X60Qx_360) = elemX60Qb_14;}
static inline X60Qt_0_IAarrayAcS8ZS16_sysvq0asl default_25_In9kkhs1_sysvq0asl(void){
  X60Qt_0_IAarrayAcS8ZS16_sysvq0asl result_342;
  openArray_0_Ijk0jkw1_decf3yauh1 X60Qx_361;
  {
    {
      if  (((NI64)(((NI64)(((NI64)((NI64)IL64(15))) - ((NI64)((NI64)IL64(0))))) + IL64(1))) == IL64(0)) {
        {
          X60Qx_361 = (openArray_0_Ijk0jkw1_decf3yauh1){
            .a_0 = NIM_NIL, .len_0 = IL64(0)}
          ;}}
      else {
        {
          X60Qx_361 = (openArray_0_Ijk0jkw1_decf3yauh1){
            .a_0 = ((NC8*)(&(*(&result_342)))), .len_0 = ((NI64)(((NI64)(((NI64)((NI64)IL64(15))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))}
          ;}}
      ;
      returnLabelX60Qh_2680: ;}}
  {
    openArray_0_Ijk0jkw1_decf3yauh1 X60Qlf_33 = X60Qx_361;
    NI64 X60Qii_52 = IL64(0);
    NI64 X60Qii_53;
    {
      {
        X60Qii_53 = X60Qlf_33.len_0;
        returnLabelX60Qh_2683: ;}}
    if  (X60Qii_52 < X60Qii_53) {
      while  (NIM_TRUE) {
        NC8* X60Qii_54;
        {
          {
            X60Qii_54 = (&X60Qlf_33.a_0[X60Qii_52]);
            returnLabelX60Qh_2687: ;}}
        {
          (*X60Qii_54) = (NC8)'\000';}
        X60Qii_52 = ((NI64)(X60Qii_52 + IL64(1)));
        {
          {
            X60Qii_53 = X60Qlf_33.len_0;
            returnLabelX60Qh_2690: ;}}
        if (!(X60Qii_52 < X60Qii_53)) break;}}
    ;
    X60Qii_55: ;}
  XC2QXB4Qlx_1: ;
  return result_342;}
void eQdestroyQ_SX52ootX4fbjX2e0X2esysvq0asl_0_sysvq0asl(RootObj_0_sysvq0asl* dest_0){
  }
void eQdestroyQ_SX45xceptionX2e0X2esysvq0asl_0_sysvq0asl(Exception_0_sysvq0asl* dest_0){
  {
    string_0_sysvq0asl sX60Qh_2766 = (*dest_0).msg_0;
    {
      NI64 X60QxX60Qh_2767;
      {
        {
          X60QxX60Qh_2767 = ((NI64)((NU64)(sX60Qh_2766.bytes_0 & 255ull)));
          returnLabelX60Qh_2771: ;}}
      if  (X60QxX60Qh_2767 == ((NI64)IL64(255))) {
        {
          destroyHeapStr_0_sysvq0asl(sX60Qh_2766.more_0);}}
      ;
      returnLabelX60Qh_2768: ;}}
  {
    {
      returnLabelX60Qh_2773: ;}}}
void eQwasmovedQ_ArefSX45xceptionX2e0X2esysvq0asl_0_sysvq0asl(X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm** dest_0){
  (*dest_0) = NIM_NIL;}
N_NOINLINE void X60Qini_0_sysvq0asl(void){
  if (X60QiniGuard_0_sysvq0asl){
    return;}
  X60QiniGuard_0_sysvq0asl = NIM_TRUE;
  nimAllocThreadInit_0_sysvq0asl();
  eQwasmovedQ_ArefSX45xceptionX2e0X2esysvq0asl_0_sysvq0asl((&exc_0_sysvq0asl));}
static void __attribute__((constructor)) init(void) {gExitFlush_0_sysvq0asl = nimNoopFlush_0_sysvq0asl;
oomHandler_0_sysvq0asl = continueAfterOutOfMem_0_sysvq0asl;
}

