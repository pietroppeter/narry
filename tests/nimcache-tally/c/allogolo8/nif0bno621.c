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
typedef struct string_0_sysvq0asl string_0_sysvq0asl;
typedef struct NifSymbol_0_nif0bno621 NifSymbol_0_nif0bno621;
typedef struct X60Qt_0_IArefSX50oolX2eX4fbjX2e0X2enif0bno621_linkjwbig X60Qt_0_IArefSX50oolX2eX4fbjX2e0X2enif0bno621_linkjwbig;
typedef struct X60Qt_0_IArefSX54agX50oolX2eX4fbjX2e0X2enif0bno621_nif0bno621 X60Qt_0_IArefSX54agX50oolX2eX4fbjX2e0X2enif0bno621_nif0bno621;
typedef struct CursorOwnerObj_0_nif0bno621 CursorOwnerObj_0_nif0bno621;
typedef struct Rtti_0_sysvq0asl Rtti_0_sysvq0asl;
typedef struct LongString_0_sysvq0asl LongString_0_sysvq0asl;
typedef NU8 NifKind_0_nif0bno621;

#define DotToken_0_nif0bno621 ((NU8)IL64(0))
#define CharLit_0_nif0bno621 ((NU8)IL64(1))
#define StrLit_0_nif0bno621 ((NU8)IL64(2))
#define IntLit_0_nif0bno621 ((NU8)IL64(3))
#define UIntLit_0_nif0bno621 ((NU8)IL64(4))
#define FloatLit_0_nif0bno621 ((NU8)IL64(5))
#define Symbol_0_nif0bno621 ((NU8)IL64(6))
#define SymbolDef_0_nif0bno621 ((NU8)IL64(7))
#define Ident_0_nif0bno621 ((NU8)IL64(8))
#define TagLit_0_nif0bno621 ((NU8)IL64(9))
#define ExtendedSuffix_0_nif0bno621 ((NU8)IL64(10))
#define LineInfoLit_0_nif0bno621 ((NU8)IL64(11))
#define UnknownToken_0_nif0bno621 ((NU8)IL64(12))
#define EofToken_0_nif0bno621 ((NU8)IL64(13))
#define ParLe_0_nif0bno621 ((NU8)IL64(14))
#define ParRi_0_nif0bno621 ((NU8)IL64(15))
typedef struct NifLineInfo_0_nif0bno621{
  NU32 file_0;
  NI32 line_0;
  NI32 col_0;
  NU32 comment_0;}
NifLineInfo_0_nif0bno621;
typedef struct NifSymbol_0_nif0bno621{
  NU32 name_0;
  NI32 disamb_0;
  NU32 dedup_0;
  NU32 module_0;}
NifSymbol_0_nif0bno621;
typedef struct seq_0_Ixdx2fh1_alg6wab0a{
  NI64 len_0;
  string_0_sysvq0asl* data_0;}
seq_0_Ixdx2fh1_alg6wab0a;
typedef struct seq_0_Ifpndlw1_linkjwbig{
  NI64 len_0;
  NU32* data_0;}
seq_0_Ifpndlw1_linkjwbig;
typedef struct BiTable_0_I7k2a211_linkjwbig{
  seq_0_Ixdx2fh1_alg6wab0a vals_0;
  seq_0_Ifpndlw1_linkjwbig keys_0;}
BiTable_0_I7k2a211_linkjwbig;
typedef struct seq_0_Ipuk62e_nif0bno621{
  NI64 len_0;
  NifSymbol_0_nif0bno621* data_0;}
seq_0_Ipuk62e_nif0bno621;
typedef struct seq_0_Iabkicg1_nif0bno621{
  NI64 len_0;
  NU32* data_0;}
seq_0_Iabkicg1_nif0bno621;
typedef struct BiTable_0_Is9z0wc_nif0bno621{
  seq_0_Ipuk62e_nif0bno621 vals_0;
  seq_0_Iabkicg1_nif0bno621 keys_0;}
BiTable_0_Is9z0wc_nif0bno621;
typedef struct seq_0_If70loa_nif0bno621{
  NI64 len_0;
  NU32* data_0;}
seq_0_If70loa_nif0bno621;
typedef struct BiTable_0_Ieutpr21_nif0bno621{
  seq_0_Ixdx2fh1_alg6wab0a vals_0;
  seq_0_If70loa_nif0bno621 keys_0;}
BiTable_0_Ieutpr21_nif0bno621;
typedef struct Pool_Obj_0_nif0bno621{
  BiTable_0_I7k2a211_linkjwbig strings_0;
  BiTable_0_Is9z0wc_nif0bno621 symbols_0;
  BiTable_0_Ieutpr21_nif0bno621 filenames_0;}
Pool_Obj_0_nif0bno621;
typedef struct seq_0_Itvft0a_nif0bno621{
  NI64 len_0;
  NU32* data_0;}
seq_0_Itvft0a_nif0bno621;
typedef struct BiTable_0_Idqz8a9_nif0bno621{
  seq_0_Ixdx2fh1_alg6wab0a vals_0;
  seq_0_Itvft0a_nif0bno621 keys_0;}
BiTable_0_Idqz8a9_nif0bno621;
typedef struct TagPool_Obj_0_nif0bno621{
  BiTable_0_Idqz8a9_nif0bno621 tags_0;
  NU32 escapeTag_0;}
TagPool_Obj_0_nif0bno621;
typedef struct Spelling_0_nif0bno621{
  NI64 nameLen_0;
  NI32 disamb_0;
  NI64 dedupStart_0;
  NI64 dedupLen_0;
  NI64 moduleStart_0;
  NI64 moduleLen_0;}
Spelling_0_nif0bno621;
typedef struct SymPool_0_nif0bno621{
  X60Qt_0_IArefSX50oolX2eX4fbjX2e0X2enif0bno621_linkjwbig* pool_0;}
SymPool_0_nif0bno621;
typedef struct CursorOwnerObj_0_nif0bno621{
  NI64 rc_0;
  NU32* data_0;
  X60Qt_0_IArefSX50oolX2eX4fbjX2e0X2enif0bno621_linkjwbig* pool_0;
  X60Qt_0_IArefSX54agX50oolX2eX4fbjX2e0X2enif0bno621_nif0bno621* tags_0;}
CursorOwnerObj_0_nif0bno621;
typedef struct Cursor_0_nif0bno621{
  CursorOwnerObj_0_nif0bno621* owner_0;
  NU32* p_0;
  NI64 rem_0;}
Cursor_0_nif0bno621;
typedef struct CursorScope_0_nif0bno621{
  NU32* savedP_0;
  NI64 savedRem_0;
  NI64 bodyLen_0;}
CursorScope_0_nif0bno621;
typedef struct seq_0_Iotb7mc_alg6wab0a{
  NI64 len_0;
  NI64* data_0;}
seq_0_Iotb7mc_alg6wab0a;
typedef struct TokenBuf_0_nif0bno621{
  NU32* data_0;
  NI64 len_0;
  NI64 cap_0;
  CursorOwnerObj_0_nif0bno621* owner_0;
  seq_0_Iotb7mc_alg6wab0a openTags_0;
  X60Qt_0_IArefSX50oolX2eX4fbjX2e0X2enif0bno621_linkjwbig* pool_0;
  X60Qt_0_IArefSX54agX50oolX2eX4fbjX2e0X2enif0bno621_nif0bno621* tags_0;}
TokenBuf_0_nif0bno621;
typedef struct openArray_0_Ijk0jkw1_decf3yauh1{
  NC8* a_0;
  NI64 len_0;}
openArray_0_Ijk0jkw1_decf3yauh1;
typedef struct X60Qt_0_IAarrayAuS8ZS32_cmdqs323n1{
  NU8 a[IL64(32)];}
X60Qt_0_IAarrayAuS8ZS32_cmdqs323n1;
typedef struct X60Qt_0_IArefSX50oolX2eX4fbjX2e0X2enif0bno621_linkjwbig{
  NI r_00;
  Pool_Obj_0_nif0bno621 d_00;}
X60Qt_0_IArefSX50oolX2eX4fbjX2e0X2enif0bno621_linkjwbig;
typedef struct X60Qt_0_IArefSX54agX50oolX2eX4fbjX2e0X2enif0bno621_nif0bno621{
  NI r_00;
  TagPool_Obj_0_nif0bno621 d_00;}
X60Qt_0_IArefSX54agX50oolX2eX4fbjX2e0X2enif0bno621_nif0bno621;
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
NU32 getOrIncl_0_Iz54oh51_nif0bno621(BiTable_0_Idqz8a9_nif0bno621* t_20, string_0_sysvq0asl v_14);
static inline seq_0_Ixdx2fh1_alg6wab0a newSeqUninit_0_Im3cqd9X60Qbody_0_nif0bno621(NI64 sizeX60Qb_9);
static inline seq_0_If70loa_nif0bno621 newSeqUninit_0_Il1doiwX60Qbody_0_nif0bno621(NI64 sizeX60Qb_17);
void ensureIndexed_0_Idb39l01_nif0bno621(BiTable_0_Idqz8a9_nif0bno621* t_43);
static inline NI64 high_3_I611qb2_nif0bno621(seq_0_Itvft0a_nif0bno621 s_71);
static inline NI64 len_3_Iqcl8cl1_nif0bno621(seq_0_Itvft0a_nif0bno621 s_72);
static inline NU32* getQ_9_I56rrtt_nif0bno621(seq_0_Itvft0a_nif0bno621* s_73, NU64 i_36);
void enlarge_0_Iq1hd1m1_nif0bno621(BiTable_0_Idqz8a9_nif0bno621* t_46);
void setLen_0_Ikmfp061X60Qbody_0_nif0bno621(seq_0_Itvft0a_nif0bno621* sX60Qb_78, NI64 newLenX60Qb_10);
static inline void putQ_9_Iq1wzqj1_nif0bno621(seq_0_Itvft0a_nif0bno621* s_81, NU64 i_41, NU32 elem_8);
void rebuildIndex_0_Is3ub361_nif0bno621(BiTable_0_Idqz8a9_nif0bno621* t_58);
static inline void newSeq_2_IyyvrtbX60Qbody_0_nif0bno621(seq_0_Itvft0a_nif0bno621* sX60Qb_118, NI64 newLenX60Qb_27);
static inline void swap_0_Inn8qw41_nif0bno621(seq_0_Itvft0a_nif0bno621* x_35, seq_0_Itvft0a_nif0bno621* y_4);
static inline NU32* getQ_8_Ibiowwx1X60Qbody_0_nif0bno621(seq_0_Itvft0a_nif0bno621* sX60Qb_119, NI64 iX60Qb_63);
static inline NU32 move_0_Il1mqyn_nif0bno621(NU32* x_36);
seq_0_Itvft0a_nif0bno621 newSeq_1_I7wayy41X60Qbody_0_nif0bno621(NI64 sizeX60Qb_34);
seq_0_Itvft0a_nif0bno621 newSeq_1_I7wayy41_nif0bno621(NI64 size_34);
void eQdestroy_1_Iivnyrg_nif0bno621(seq_0_Itvft0a_nif0bno621 s_179);
static inline void eQwasMoved_1_I9u1qxw1_nif0bno621(seq_0_Itvft0a_nif0bno621* s_180);
extern void* allocFixed_0_sysvq0asl(NI64 size_35);
extern NU64 hash_1_has9tn57v(string_0_sysvq0asl s_0);
static inline string_0_sysvq0asl* getQ_8_Io06vsh1_dra68ls39(seq_0_Ixdx2fh1_alg6wab0a* s_49, NI64 i_23);
extern NB8 eqQ_21_sysvq0asl(string_0_sysvq0asl a_68, string_0_sysvq0asl b_18);
static inline NU64 nextTry_0_bitekkhcx1(NU64 h_0, NU64 maxHash_0);
static inline NI64 len_3_Ixq6taz_alg6wab0a(seq_0_Ixdx2fh1_alg6wab0a s_17);
static inline NB8 mustRehash_0_bitekkhcx1(NI64 length_0, NI64 counter_0);
static inline string_0_sysvq0asl nimStrDup(string_0_sysvq0asl s_51);
static inline void add_0_Ig6072n_cmdqs323n1(seq_0_Ixdx2fh1_alg6wab0a* s_1, string_0_sysvq0asl elem_1);
extern N_NOINLINE void __attribute__((noreturn)) panic_0_sysvq0asl(string_0_sysvq0asl s_81);
extern LongString_0_sysvq0asl const strlit_0_I3549552136080872769_dir38pj6l;
extern void* alloc_1_sysvq0asl(NI64 size_32);
extern LongString_0_sysvq0asl const strlit_0_I17883998204239970631_alg6wab0a;
extern X60Qt_0_IAiS64ZSEAnimcallZAfalseZAR17_sysvq0asl oomHandler_0_sysvq0asl;
extern LongString_0_sysvq0asl const strlit_0_I11405300594595797009_intjzfpa;
static inline void seqFenceExit_0_sysvq0asl(NB8 fenced_0);
extern NI64 allocatedSize_0_sysvq0asl(void* p_29);
static inline NI64 recalcCap_0_sysvq0asl(NI64 oldCap_0, NI64 addedElements_0);
extern void* realloc_1_sysvq0asl(void* p_27, NI64 size_34);
extern LongString_0_sysvq0asl const strlit_0_I10512468462690947708_bufycwoyy1;
extern void dealloc_1_sysvq0asl(void* p_28);
extern LongString_0_sysvq0asl const strlit_0_I12772532834582577562_ans73xenm;
extern LongString_0_sysvq0asl const strlit_0_I7548690297617547839_ans73xenm;
extern N_NOINLINE void __attribute__((noreturn)) failedAssertImpl_0_assy765wm(string_0_sysvq0asl msg_1);
extern void nimStrDestroy(string_0_sysvq0asl s_49);
LongString_0_sysvq0asl const strlit_0_I7412597664283835001_nif0bno621 = {
  .fullLen_0 = IL64(93), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "/root/.local/nimony/lib/std/system/seqimpl.nim(258, 54): i < uint64(s.len) [AssertionDefect]\012"}
;
X60Qt_0_IArefSX50oolX2eX4fbjX2e0X2enif0bno621_linkjwbig* newPool_0_nif0bno621(void){
  X60Qt_0_IArefSX50oolX2eX4fbjX2e0X2enif0bno621_linkjwbig* result_29;
  {
    {
      (*(&result_29)) = NIM_NIL;
      returnLabelX60Qh_47: ;}}
  BiTable_0_I7k2a211_linkjwbig X60Qx_24;
  {
    {
      {
        {
          {
            seq_0_Ixdx2fh1_alg6wab0a* sX60Qh_56 = (&(*(&X60Qx_24)).vals_0);
            {
              (*sX60Qh_56).len_0 = IL64(0);
              (*sX60Qh_56).data_0 = NIM_NIL;
              returnLabelX60Qh_57: ;}}
          {
            seq_0_Ifpndlw1_linkjwbig* sX60Qh_58 = (&(*(&X60Qx_24)).keys_0);
            {
              (*sX60Qh_58).len_0 = IL64(0);
              (*sX60Qh_58).data_0 = NIM_NIL;
              returnLabelX60Qh_59: ;}}
          returnLabelX60Qh_55: ;}}
      seq_0_Ixdx2fh1_alg6wab0a X60QxX60Qh_49;
      {
        {
          X60QxX60Qh_49 = (seq_0_Ixdx2fh1_alg6wab0a){
            .len_0 = IL64(0), .data_0 = NIM_NIL}
          ;
          returnLabelX60Qh_65: ;}}
      seq_0_Ifpndlw1_linkjwbig X60QxX60Qh_50;
      {
        {
          X60QxX60Qh_50 = (seq_0_Ifpndlw1_linkjwbig){
            .len_0 = IL64(0), .data_0 = NIM_NIL}
          ;
          returnLabelX60Qh_78: ;}}
      seq_0_Ixdx2fh1_alg6wab0a X60QtmpX60Qh_51 = X60QxX60Qh_49;
      seq_0_Ifpndlw1_linkjwbig X60QtmpX60Qh_52 = X60QxX60Qh_50;
      X60Qx_24 = (BiTable_0_I7k2a211_linkjwbig){
        .vals_0 = X60QtmpX60Qh_51, .keys_0 = X60QtmpX60Qh_52}
      ;
      returnLabelX60Qh_53: ;}}
  BiTable_0_Is9z0wc_nif0bno621 X60Qx_25;
  {
    {
      {
        {
          {
            seq_0_Ipuk62e_nif0bno621* sX60Qh_94 = (&(*(&X60Qx_25)).vals_0);
            {
              (*sX60Qh_94).len_0 = IL64(0);
              (*sX60Qh_94).data_0 = NIM_NIL;
              returnLabelX60Qh_95: ;}}
          {
            seq_0_Iabkicg1_nif0bno621* sX60Qh_96 = (&(*(&X60Qx_25)).keys_0);
            {
              (*sX60Qh_96).len_0 = IL64(0);
              (*sX60Qh_96).data_0 = NIM_NIL;
              returnLabelX60Qh_97: ;}}
          returnLabelX60Qh_93: ;}}
      seq_0_Ipuk62e_nif0bno621 X60QxX60Qh_87;
      {
        {
          X60QxX60Qh_87 = (seq_0_Ipuk62e_nif0bno621){
            .len_0 = IL64(0), .data_0 = NIM_NIL}
          ;
          returnLabelX60Qh_103: ;}}
      seq_0_Iabkicg1_nif0bno621 X60QxX60Qh_88;
      {
        {
          X60QxX60Qh_88 = (seq_0_Iabkicg1_nif0bno621){
            .len_0 = IL64(0), .data_0 = NIM_NIL}
          ;
          returnLabelX60Qh_116: ;}}
      seq_0_Ipuk62e_nif0bno621 X60QtmpX60Qh_89 = X60QxX60Qh_87;
      seq_0_Iabkicg1_nif0bno621 X60QtmpX60Qh_90 = X60QxX60Qh_88;
      X60Qx_25 = (BiTable_0_Is9z0wc_nif0bno621){
        .vals_0 = X60QtmpX60Qh_89, .keys_0 = X60QtmpX60Qh_90}
      ;
      returnLabelX60Qh_91: ;}}
  BiTable_0_Ieutpr21_nif0bno621 X60Qx_26;
  {
    {
      {
        {
          {
            seq_0_Ixdx2fh1_alg6wab0a* sX60Qh_132 = (&(*(&X60Qx_26)).vals_0);
            {
              (*sX60Qh_132).len_0 = IL64(0);
              (*sX60Qh_132).data_0 = NIM_NIL;
              returnLabelX60Qh_133: ;}}
          {
            seq_0_If70loa_nif0bno621* sX60Qh_134 = (&(*(&X60Qx_26)).keys_0);
            {
              (*sX60Qh_134).len_0 = IL64(0);
              (*sX60Qh_134).data_0 = NIM_NIL;
              returnLabelX60Qh_135: ;}}
          returnLabelX60Qh_131: ;}}
      seq_0_Ixdx2fh1_alg6wab0a X60QxX60Qh_125 = newSeqUninit_0_Im3cqd9X60Qbody_0_nif0bno621(IL64(0));
      seq_0_If70loa_nif0bno621 X60QxX60Qh_126 = newSeqUninit_0_Il1doiwX60Qbody_0_nif0bno621(IL64(0));
      seq_0_Ixdx2fh1_alg6wab0a X60QtmpX60Qh_127 = X60QxX60Qh_125;
      seq_0_If70loa_nif0bno621 X60QtmpX60Qh_128 = X60QxX60Qh_126;
      X60Qx_26 = (BiTable_0_Ieutpr21_nif0bno621){
        .vals_0 = X60QtmpX60Qh_127, .keys_0 = X60QtmpX60Qh_128}
      ;
      returnLabelX60Qh_129: ;}}
  BiTable_0_I7k2a211_linkjwbig X60Qtmp_2 = X60Qx_24;
  BiTable_0_Is9z0wc_nif0bno621 X60Qtmp_3 = X60Qx_25;
  BiTable_0_Ieutpr21_nif0bno621 X60Qtmp_4 = X60Qx_26;
  void* X60Qxc_0 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX50oolX2eX4fbjX2e0X2enif0bno621_linkjwbig));
  X60Qt_0_IArefSX50oolX2eX4fbjX2e0X2enif0bno621_linkjwbig* X60Qtmp_1 = ((X60Qt_0_IArefSX50oolX2eX4fbjX2e0X2enif0bno621_linkjwbig*)X60Qxc_0);
  if  ((!(X60Qtmp_1 == NIM_NIL))) {
    (*X60Qtmp_1) = (X60Qt_0_IArefSX50oolX2eX4fbjX2e0X2enif0bno621_linkjwbig){
      .r_00 = IL64(0), .d_00 = (Pool_Obj_0_nif0bno621){
        .strings_0 = X60Qtmp_2, .symbols_0 = X60Qtmp_3, .filenames_0 = X60Qtmp_4}}
    ;}
  ;
  result_29 = X60Qtmp_1;
  return result_29;}
X60Qt_0_IArefSX54agX50oolX2eX4fbjX2e0X2enif0bno621_nif0bno621* newTagPool_0_nif0bno621(void){
  X60Qt_0_IArefSX54agX50oolX2eX4fbjX2e0X2enif0bno621_nif0bno621* result_30;
  {
    {
      (*(&result_30)) = NIM_NIL;
      returnLabelX60Qh_137: ;}}
  BiTable_0_Idqz8a9_nif0bno621 X60Qx_27;
  {
    {
      {
        {
          {
            seq_0_Ixdx2fh1_alg6wab0a* sX60Qh_146 = (&(*(&X60Qx_27)).vals_0);
            {
              (*sX60Qh_146).len_0 = IL64(0);
              (*sX60Qh_146).data_0 = NIM_NIL;
              returnLabelX60Qh_147: ;}}
          {
            seq_0_Itvft0a_nif0bno621* sX60Qh_148 = (&(*(&X60Qx_27)).keys_0);
            {
              (*sX60Qh_148).len_0 = IL64(0);
              (*sX60Qh_148).data_0 = NIM_NIL;
              returnLabelX60Qh_149: ;}}
          returnLabelX60Qh_145: ;}}
      seq_0_Ixdx2fh1_alg6wab0a X60QxX60Qh_139;
      {
        {
          X60QxX60Qh_139 = (seq_0_Ixdx2fh1_alg6wab0a){
            .len_0 = IL64(0), .data_0 = NIM_NIL}
          ;
          returnLabelX60Qh_155: ;}}
      seq_0_Itvft0a_nif0bno621 X60QxX60Qh_140;
      {
        {
          X60QxX60Qh_140 = (seq_0_Itvft0a_nif0bno621){
            .len_0 = IL64(0), .data_0 = NIM_NIL}
          ;
          returnLabelX60Qh_168: ;}}
      seq_0_Ixdx2fh1_alg6wab0a X60QtmpX60Qh_141 = X60QxX60Qh_139;
      seq_0_Itvft0a_nif0bno621 X60QtmpX60Qh_142 = X60QxX60Qh_140;
      X60Qx_27 = (BiTable_0_Idqz8a9_nif0bno621){
        .vals_0 = X60QtmpX60Qh_141, .keys_0 = X60QtmpX60Qh_142}
      ;
      returnLabelX60Qh_143: ;}}
  BiTable_0_Idqz8a9_nif0bno621 X60Qtmp_6 = X60Qx_27;
  void* X60Qxc_1 = allocFixed_0_sysvq0asl(sizeof(X60Qt_0_IArefSX54agX50oolX2eX4fbjX2e0X2enif0bno621_nif0bno621));
  X60Qt_0_IArefSX54agX50oolX2eX4fbjX2e0X2enif0bno621_nif0bno621* X60Qtmp_5 = ((X60Qt_0_IArefSX54agX50oolX2eX4fbjX2e0X2enif0bno621_nif0bno621*)X60Qxc_1);
  if  ((!(X60Qtmp_5 == NIM_NIL))) {
    (*X60Qtmp_5) = (X60Qt_0_IArefSX54agX50oolX2eX4fbjX2e0X2enif0bno621_nif0bno621){
      .r_00 = IL64(0), .d_00 = (TagPool_Obj_0_nif0bno621){
        .tags_0 = X60Qtmp_6, .escapeTag_0 = ((NU32)IL64(0))}}
    ;}
  ;
  result_30 = X60Qtmp_5;
  return result_30;}
NU32 registerTag_0_nif0bno621(X60Qt_0_IArefSX54agX50oolX2eX4fbjX2e0X2enif0bno621_nif0bno621* tp_0, string_0_sysvq0asl tag_0){
  NU32 result_31;
  result_31 = getOrIncl_0_Iz54oh51_nif0bno621((&(*tp_0).d_00.tags_0), tag_0);
  return result_31;}
NU32 getOrIncl_0_Iz54oh51_nif0bno621(BiTable_0_Idqz8a9_nif0bno621* t_20, string_0_sysvq0asl v_14){
  NU32 result_133;
  ensureIndexed_0_Idb39l01_nif0bno621(t_20);
  NU64 origH_0 = hash_1_has9tn57v(v_14);
  NI64 X60Qx_427 = high_3_I611qb2_nif0bno621((*t_20).keys_0);
  NU64 h_1 = ((NU64)(origH_0 & ((NU64)X60Qx_427)));
  NI64 X60Qx_428 = len_3_Iqcl8cl1_nif0bno621((*t_20).keys_0);
  if  ((!(X60Qx_428 == IL64(0)))) {
    {
      NU32* X60Qx_429 = getQ_9_I56rrtt_nif0bno621((&(*t_20).keys_0), h_1);
      NU32 strId_4 = (*X60Qx_429);
      if  ((!(((NU32)0ull) < strId_4))) {
        {
          goto XC2QXB4Qlx_1;}}
      ;
      while  (NIM_TRUE) {
        string_0_sysvq0asl* X60Qx_430 = getQ_8_Io06vsh1_dra68ls39((&(*t_20).vals_0), ((NI64)(((NI64)strId_4) - ((NI64)IL64(1)))));
        NB8 X60Qx_431 = eqQ_21_sysvq0asl(v_14, (*X60Qx_430));
        if  (X60Qx_431) {
          {
            return strId_4;}}
        ;
        NI64 X60Qx_432 = high_3_I611qb2_nif0bno621((*t_20).keys_0);
        h_1 = nextTry_0_bitekkhcx1(h_1, ((NU64)X60Qx_432));
        X60Qx_429 = getQ_9_I56rrtt_nif0bno621((&(*t_20).keys_0), h_1);
        strId_4 = (*X60Qx_429);
        if (!((!(!(((NU32)0ull) < strId_4))))) break;}
      XC2QXB4Qlx_1: ;
      NI64 X60Qx_433 = len_3_Iqcl8cl1_nif0bno621((*t_20).keys_0);
      NI64 X60Qx_434 = len_3_Ixq6taz_alg6wab0a((*t_20).vals_0);
      NB8 X60Qx_435 = mustRehash_0_bitekkhcx1(X60Qx_433, X60Qx_434);
      if  (X60Qx_435) {
        {
          enlarge_0_Iq1hd1m1_nif0bno621(t_20);
          NI64 X60Qx_436 = high_3_I611qb2_nif0bno621((*t_20).keys_0);
          h_1 = ((NU64)(origH_0 & ((NU64)X60Qx_436)));
          NU32* X60Qx_437 = getQ_9_I56rrtt_nif0bno621((&(*t_20).keys_0), h_1);
          NU32 strId_5 = (*X60Qx_437);
          if  ((!(((NU32)0ull) < strId_5))) {
            {
              goto XC2QXB4Qlx_3;}}
          ;
          while  (NIM_TRUE) {
            NI64 X60Qx_438 = high_3_I611qb2_nif0bno621((*t_20).keys_0);
            h_1 = nextTry_0_bitekkhcx1(h_1, ((NU64)X60Qx_438));
            X60Qx_437 = getQ_9_I56rrtt_nif0bno621((&(*t_20).keys_0), h_1);
            strId_5 = (*X60Qx_437);
            if (!((!(!(((NU32)0ull) < strId_5))))) break;}
          XC2QXB4Qlx_3: ;}}
      ;}}
  else {
    {
      setLen_0_Ikmfp061X60Qbody_0_nif0bno621((&(*t_20).keys_0), IL64(16));
      NI64 X60Qx_439 = high_3_I611qb2_nif0bno621((*t_20).keys_0);
      h_1 = ((NU64)(origH_0 & ((NU64)X60Qx_439)));}}
  ;
  NI64 X60Qx_440 = len_3_Ixq6taz_alg6wab0a((*t_20).vals_0);
  result_133 = ((NU32)((NI64)(X60Qx_440 + ((NI64)IL64(1)))));
  putQ_9_Iq1wzqj1_nif0bno621((&(*t_20).keys_0), h_1, result_133);
  string_0_sysvq0asl X60Qxc_16 = nimStrDup(v_14);
  add_0_Ig6072n_cmdqs323n1((&(*t_20).vals_0), X60Qxc_16);
  return result_133;}
static inline NI64 pop_0_I2onziw1_nif0bno621(seq_0_Iotb7mc_alg6wab0a* s_65){
  if  ((!(IL64(0) < (*s_65).len_0))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I3549552136080872769_dir38pj6l)}
    );}
  ;
  NI64 resultX60Qwres_0;
  {
    {
      NI64 LX60Qh_3183 = ((NI64)((*s_65).len_0 - IL64(1)));
      NI64* X60QxX60Qh_3184;
      {
        {
          X60QxX60Qh_3184 = (&(*(&(*s_65))).data_0[LX60Qh_3183]);
          returnLabelX60Qh_3189: ;}}
      resultX60Qwres_0 = (*X60QxX60Qh_3184);
      (*s_65).len_0 = LX60Qh_3183;
      returnLabelX60Qh_3185: ;}}
  return resultX60Qwres_0;}
static inline seq_0_Ixdx2fh1_alg6wab0a newSeqUninit_0_Im3cqd9X60Qbody_0_nif0bno621(NI64 sizeX60Qb_9){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Ixdx2fh1_alg6wab0a result_168;
  if  (sizeX60Qb_9 == IL64(0)) {
    result_168 = (seq_0_Ixdx2fh1_alg6wab0a){
      .len_0 = sizeX60Qb_9, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_1;
    {
      {
        NI64 X60QconstRefTempX60Qh_3203;
        LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qb_9, sizeof(string_0_sysvq0asl), &X60QconstRefTempX60Qh_3203);
        memSize_1 = X60QconstRefTempX60Qh_3203;
        if  (LENGC_OVF_) {
          goto XC2QXB4QctX60Qh_3205;}
        ;
        XC2QXB4QczX60Qh_3204: ;
        if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qb_9))) {
          goto XC2QXB4QceX60Qh_3206;}
        ;
        XC2QXB4QctX60Qh_3205: ;
        {
          memSize_1 = ((NI64)IL64(9223372036854775807));}
        XC2QXB4QceX60Qh_3206: ;
        returnLabelX60Qh_3207: ;}}
    void* X60Qx_512 = alloc_1_sysvq0asl(memSize_1);
    result_168 = (seq_0_Ixdx2fh1_alg6wab0a){
      .len_0 = sizeX60Qb_9, .data_0 = ((string_0_sysvq0asl*)X60Qx_512)}
    ;
    if  ((!(result_168.data_0 == NIM_NIL))) {
      string_0_sysvq0asl X60Qx_513 = (string_0_sysvq0asl){
        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
      ;}
    else {
      result_168.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_1);}
    ;}
  ;
  return result_168;}
static inline seq_0_If70loa_nif0bno621 newSeqUninit_0_Il1doiwX60Qbody_0_nif0bno621(NI64 sizeX60Qb_17){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_If70loa_nif0bno621 result_172;
  if  (sizeX60Qb_17 == IL64(0)) {
    result_172 = (seq_0_If70loa_nif0bno621){
      .len_0 = sizeX60Qb_17, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_5;
    {
      {
        NI64 X60QconstRefTempX60Qh_3283;
        LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qb_17, sizeof(NU32), &X60QconstRefTempX60Qh_3283);
        memSize_5 = X60QconstRefTempX60Qh_3283;
        if  (LENGC_OVF_) {
          goto XC2QXB4QctX60Qh_3285;}
        ;
        XC2QXB4QczX60Qh_3284: ;
        if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qb_17))) {
          goto XC2QXB4QceX60Qh_3286;}
        ;
        XC2QXB4QctX60Qh_3285: ;
        {
          memSize_5 = ((NI64)IL64(9223372036854775807));}
        XC2QXB4QceX60Qh_3286: ;
        returnLabelX60Qh_3287: ;}}
    void* X60Qx_520 = alloc_1_sysvq0asl(memSize_5);
    result_172 = (seq_0_If70loa_nif0bno621){
      .len_0 = sizeX60Qb_17, .data_0 = ((NU32*)X60Qx_520)}
    ;
    if  ((!(result_172.data_0 == NIM_NIL))) {
      string_0_sysvq0asl X60Qx_521 = (string_0_sysvq0asl){
        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
      ;}
    else {
      result_172.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_5);}
    ;}
  ;
  return result_172;}
void ensureIndexed_0_Idb39l01_nif0bno621(BiTable_0_Idqz8a9_nif0bno621* t_43){
  NB8 X60Qx_524;
  {
    BiTable_0_Idqz8a9_nif0bno621* tX60Qh_3321 = (&(*t_43));
    {
      NI64 X60QxX60Qh_3324;
      {
        {
          X60QxX60Qh_3324 = (*tX60Qh_3321).keys_0.len_0;
          returnLabelX60Qh_3329: ;}}
      if  ((!(X60QxX60Qh_3324 == IL64(0)))) {
        {
          X60Qx_524 = NIM_TRUE;}}
      else {
        {
          NI64 X60QxX60Qh_3325;
          {
            {
              X60QxX60Qh_3325 = (*tX60Qh_3321).vals_0.len_0;
              returnLabelX60Qh_3332: ;}}
          X60Qx_524 = (X60QxX60Qh_3325 == IL64(0));}}
      ;
      returnLabelX60Qh_3326: ;}}
  if  ((!X60Qx_524)) {
    {
      rebuildIndex_0_Is3ub361_nif0bno621(t_43);}}
  ;}
static inline NI64 high_3_I611qb2_nif0bno621(seq_0_Itvft0a_nif0bno621 s_71){
  NI64 result_174;
  NI64 X60Qx_525;
  {
    {
      X60Qx_525 = s_71.len_0;
      returnLabelX60Qh_3335: ;}}
  result_174 = ((NI64)(X60Qx_525 - IL64(1)));
  return result_174;}
static inline NI64 len_3_Iqcl8cl1_nif0bno621(seq_0_Itvft0a_nif0bno621 s_72){
  NI64 result_176;
  result_176 = s_72.len_0;
  return result_176;}
static inline NU32* getQ_9_I56rrtt_nif0bno621(seq_0_Itvft0a_nif0bno621* s_73, NU64 i_36){
  if  ((!(i_36 < ((NU64)(*s_73).len_0)))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I11405300594595797009_intjzfpa)}
    );}
  ;
  NU32* resultX60Qwres_0;
  {
    {
      resultX60Qwres_0 = (&(*(&(*s_73))).data_0[((NI64)i_36)]);
      returnLabelX60Qh_3339: ;}}
  return resultX60Qwres_0;}
static inline string_0_sysvq0asl* getQ_8_Io06vsh1X60Qbody_0_nif0bno621(seq_0_Ixdx2fh1_alg6wab0a* sX60Qb_74, NI64 iX60Qb_37){
  string_0_sysvq0asl* result_179;
  result_179 = (&(*sX60Qb_74).data_0[iX60Qb_37]);
  return result_179;}
void enlarge_0_Iq1hd1m1_nif0bno621(BiTable_0_Idqz8a9_nif0bno621* t_46){
  seq_0_Itvft0a_nif0bno621 n_11;
  eQwasMoved_1_I9u1qxw1_nif0bno621((&n_11));
  NI64 X60Qx_526 = len_3_Iqcl8cl1_nif0bno621((*t_46).keys_0);
  newSeq_2_IyyvrtbX60Qbody_0_nif0bno621((&n_11), ((NI64)(X60Qx_526 * IL64(2))));
  swap_0_Inn8qw41_nif0bno621((&(*t_46).keys_0), (&n_11));
  NI64 X60Qx_527 = high_3_I611qb2_nif0bno621(n_11);
  {
    NI64 X60Qlf_41 = IL64(0);
    NI64 X60Qii_51 = X60Qlf_41;
    if  (X60Qii_51 <= X60Qx_527) {
      while  (NIM_TRUE) {
        {
          {
            NU32* X60Qii_53 = getQ_8_Ibiowwx1X60Qbody_0_nif0bno621((&n_11), X60Qii_51);
            NU32 X60Qii_54 = (*X60Qii_53);
            if  (((NU32)0ull) < X60Qii_54) {
              {
                string_0_sysvq0asl* X60Qii_55 = getQ_8_Io06vsh1_dra68ls39((&(*t_46).vals_0), ((NI64)(((NI64)X60Qii_54) - ((NI64)IL64(1)))));
                NU64 X60Qii_56 = hash_1_has9tn57v((*X60Qii_55));
                NI64 X60Qii_57 = high_3_I611qb2_nif0bno621((*t_46).keys_0);
                NU64 X60Qii_58 = ((NU64)(X60Qii_56 & ((NU64)X60Qii_57)));
                NU32* X60Qii_59 = getQ_9_I56rrtt_nif0bno621((&(*t_46).keys_0), X60Qii_58);
                if  (((NU32)0ull) < (*X60Qii_59)) {
                  while  (NIM_TRUE) {
                    {
                      NI64 X60Qii_60 = high_3_I611qb2_nif0bno621((*t_46).keys_0);
                      X60Qii_58 = nextTry_0_bitekkhcx1(X60Qii_58, ((NU64)X60Qii_60));}
                    X60Qii_59 = getQ_9_I56rrtt_nif0bno621((&(*t_46).keys_0), X60Qii_58);
                    if (!(((NU32)0ull) < (*X60Qii_59))) break;}}
                ;
                X60Qii_61: ;
                NU32* X60Qii_62 = getQ_8_Ibiowwx1X60Qbody_0_nif0bno621((&n_11), X60Qii_51);
                NU32 X60Qii_63 = move_0_Il1mqyn_nif0bno621(X60Qii_62);
                putQ_9_Iq1wzqj1_nif0bno621((&(*t_46).keys_0), X60Qii_58, X60Qii_63);}}
            ;}
          X60Qii_51 = ((NI64)(X60Qii_51 + IL64(1)));}
        if (!(X60Qii_51 <= X60Qx_527)) break;}}
    ;
    X60Qii_52: ;}
  XC2QXB4Qlx_1: ;
  eQdestroy_1_Iivnyrg_nif0bno621(n_11);}
void setLen_0_Ikmfp061X60Qbody_0_nif0bno621(seq_0_Itvft0a_nif0bno621* sX60Qb_78, NI64 newLenX60Qb_10){
  NB8 LENGC_OVF_ = NIM_FALSE;
  if  (newLenX60Qb_10 < (*sX60Qb_78).len_0) {
    {
      {
        NB8 fencedX60Qh_3346;
        {
          {
            fencedX60Qh_3346 = NIM_FALSE;
            returnLabelX60Qh_3351: ;}}
        NI64 iX60Qh_3347 = ((NI64)((*sX60Qb_78).len_0 - IL64(1)));
        XC2QXB4QlxX60Qh_3348: ;
        (*sX60Qb_78).len_0 = newLenX60Qb_10;
        seqFenceExit_0_sysvq0asl(fencedX60Qh_3346);
        returnLabelX60Qh_3349: ;}}}
  else {
    NB8 fenced_3;
    {
      {
        fenced_3 = NIM_FALSE;
        returnLabelX60Qh_3353: ;}}
    NI64 i_40 = (*sX60Qb_78).len_0;
    {
      {
        NI64 X60QconstRefTempX60Qh_3356;
        LENGC_OVF_ = __builtin_mul_overflow(newLenX60Qb_10, sizeof(NU32), &X60QconstRefTempX60Qh_3356);
        NI64 newSizeX60Qh_3357 = X60QconstRefTempX60Qh_3356;
        if  (LENGC_OVF_) {
          goto XC2QXB4QctX60Qh_3359;}
        ;
        XC2QXB4QczX60Qh_3358: ;
        if  ((!(((NI64)IL64(4611686018427387903)) < newLenX60Qb_10))) {
          goto XC2QXB4QceX60Qh_3360;}
        ;
        XC2QXB4QctX60Qh_3359: ;
        {
          oomHandler_0_sysvq0asl(((NI64)IL64(9223372036854775807)));
          goto returnLabelX60Qh_3363;}
        XC2QXB4QceX60Qh_3360: ;
        NI64 X60QxX60Qh_3361;
        {
          seq_0_Itvft0a_nif0bno621 sX60Qh_3364 = (*sX60Qb_78);
          {
            if  ((!(sX60Qh_3364.data_0 == NIM_NIL))) {
              {
                NI64 X60QxX60Qh_3367 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_3364.data_0)));
                X60QxX60Qh_3361 = X60QxX60Qh_3367;}}
            else {
              {
                X60QxX60Qh_3361 = IL64(0);}}
            ;
            returnLabelX60Qh_3368: ;}}
        if  (X60QxX60Qh_3361 < newSizeX60Qh_3357) {
          {
            NB8 X60QxX60Qh_3362;
            {
              NI64 addedElementsX60Qh_3370 = ((NI64)(newLenX60Qb_10 - (*sX60Qb_78).len_0));
              {
                NI64 X60QxX60Qh_3372;
                {
                  seq_0_Itvft0a_nif0bno621 sX60Qh_3379 = (*sX60Qb_78);
                  {
                    if  ((!(sX60Qh_3379.data_0 == NIM_NIL))) {
                      {
                        NI64 X60QxX60Qh_3382 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_3379.data_0)));
                        X60QxX60Qh_3372 = X60QxX60Qh_3382;}}
                    else {
                      {
                        X60QxX60Qh_3372 = IL64(0);}}
                    ;
                    returnLabelX60Qh_3383: ;}}
                NI64 oldCapX60Qh_3373 = ((NI64)_Qlengc_sdiv64(X60QxX60Qh_3372, sizeof(NU32)));
                NI64 newCapX60Qh_3374 = recalcCap_0_sysvq0asl(oldCapX60Qh_3373, addedElementsX60Qh_3370);
                NI64 memSizeX60Qh_3375;
                {
                  {
                    NI64 X60QconstRefTempX60Qh_3386;
                    LENGC_OVF_ = __builtin_mul_overflow(newCapX60Qh_3374, sizeof(NU32), &X60QconstRefTempX60Qh_3386);
                    memSizeX60Qh_3375 = X60QconstRefTempX60Qh_3386;
                    if  (LENGC_OVF_) {
                      goto XC2QXB4QctX60Qh_3388;}
                    ;
                    XC2QXB4QczX60Qh_3387: ;
                    if  ((!(((NI64)IL64(4611686018427387903)) < newCapX60Qh_3374))) {
                      goto XC2QXB4QceX60Qh_3389;}
                    ;
                    XC2QXB4QctX60Qh_3388: ;
                    {
                      memSizeX60Qh_3375 = ((NI64)IL64(9223372036854775807));}
                    XC2QXB4QceX60Qh_3389: ;
                    returnLabelX60Qh_3390: ;}}
                void* X60QxX60Qh_3376 = realloc_1_sysvq0asl(((void*)((void*)(*sX60Qb_78).data_0)), memSizeX60Qh_3375);
                NU32* pX60Qh_3377 = ((NU32*)X60QxX60Qh_3376);
                if  (pX60Qh_3377 == NIM_NIL) {
                  oomHandler_0_sysvq0asl(memSizeX60Qh_3375);
                  X60QxX60Qh_3362 = NIM_FALSE;}
                else {
                  (*sX60Qb_78).data_0 = pX60Qh_3377;
                  X60QxX60Qh_3362 = NIM_TRUE;}
                ;
                returnLabelX60Qh_3378: ;}}
            if  ((!X60QxX60Qh_3362)) {
              {
                goto returnLabelX60Qh_3363;}}
            ;}}
        ;
        (*sX60Qb_78).len_0 = newLenX60Qb_10;
        returnLabelX60Qh_3363: ;}}
    if  (newLenX60Qb_10 <= (*sX60Qb_78).len_0) {
      if  (i_40 < newLenX60Qb_10) {
        while  (NIM_TRUE) {
          (*sX60Qb_78).data_0[i_40] = ((NU32)0ull);
          i_40 = ((NI64)(i_40 + IL64(1)));
          if (!(i_40 < newLenX60Qb_10)) break;}}
      ;
      XC2QXB4Qlx_1: ;}
    ;
    seqFenceExit_0_sysvq0asl(fenced_3);}
  ;}
static inline void putQ_9_Iq1wzqj1_nif0bno621(seq_0_Itvft0a_nif0bno621* s_81, NU64 i_41, NU32 elem_8){
  if  ((!(i_41 < ((NU64)(*s_81).len_0)))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7412597664283835001_nif0bno621)}
    );}
  ;
  {
    {
      (*s_81).data_0[((NI64)i_41)] = elem_8;
      returnLabelX60Qh_3447: ;}}}
static inline NI64 memSizeInBytes_0_I9n2goe_nif0bno621(NI64 size_29){
  NB8 LENGC_OVF_ = NIM_FALSE;
  NI64 result_214;
  NI64 X60QconstRefTemp_0;
  LENGC_OVF_ = __builtin_mul_overflow(size_29, sizeof(NU32), &X60QconstRefTemp_0);
  result_214 = X60QconstRefTemp_0;
  if  (LENGC_OVF_) {
    goto XC2QXB4Qct_1;}
  ;
  XC2QXB4Qcz_3: ;
  if  ((!(((NI64)IL64(4611686018427387903)) < size_29))) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qct_1: ;
  {
    result_214 = ((NI64)IL64(9223372036854775807));}
  XC2QXB4Qce_2: ;
  return result_214;}
void rebuildIndex_0_Is3ub361_nif0bno621(BiTable_0_Idqz8a9_nif0bno621* t_58){
  NI64 cap_4 = IL64(16);
  NI64 X60Qx_613 = len_3_Ixq6taz_alg6wab0a((*t_58).vals_0);
  if  (cap_4 <= X60Qx_613) {
    while  (NIM_TRUE) {
      {
        cap_4 = ((NI64)(cap_4 * IL64(2)));}
      X60Qx_613 = len_3_Ixq6taz_alg6wab0a((*t_58).vals_0);
      if (!(cap_4 <= X60Qx_613)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  NI64 X60Qx_614 = len_3_Ixq6taz_alg6wab0a((*t_58).vals_0);
  NB8 X60Qx_615 = mustRehash_0_bitekkhcx1(cap_4, X60Qx_614);
  if  (X60Qx_615) {
    while  (NIM_TRUE) {
      {
        cap_4 = ((NI64)(cap_4 * IL64(2)));}
      X60Qx_614 = len_3_Ixq6taz_alg6wab0a((*t_58).vals_0);
      X60Qx_615 = mustRehash_0_bitekkhcx1(cap_4, X60Qx_614);
      if (!(X60Qx_615)) break;}}
  ;
  XC2QXB4Qlx_3: ;
  seq_0_Itvft0a_nif0bno621 X60Qx_616 = newSeq_1_I7wayy41_nif0bno621(cap_4);
  seq_0_Itvft0a_nif0bno621* X60Qlhs_37 = (&(*t_58).keys_0);
  eQdestroy_1_Iivnyrg_nif0bno621((*X60Qlhs_37));
  (*X60Qlhs_37) = X60Qx_616;
  NI64 X60Qx_617 = len_3_Ixq6taz_alg6wab0a((*t_58).vals_0);
  {
    NI64 X60Qlf_53 = IL64(0);
    NI64 X60Qii_121 = X60Qlf_53;
    if  (X60Qii_121 < X60Qx_617) {
      while  (NIM_TRUE) {
        {
          {
            string_0_sysvq0asl* X60Qii_123 = getQ_8_Io06vsh1X60Qbody_0_nif0bno621((&(*t_58).vals_0), X60Qii_121);
            NU64 X60Qii_124 = hash_1_has9tn57v((*X60Qii_123));
            NI64 X60Qii_125 = high_3_I611qb2_nif0bno621((*t_58).keys_0);
            NU64 X60Qii_126 = ((NU64)(X60Qii_124 & ((NU64)X60Qii_125)));
            NU32* X60Qii_127 = getQ_9_I56rrtt_nif0bno621((&(*t_58).keys_0), X60Qii_126);
            if  (((NU32)0ull) < (*X60Qii_127)) {
              while  (NIM_TRUE) {
                {
                  NI64 X60Qii_128 = high_3_I611qb2_nif0bno621((*t_58).keys_0);
                  X60Qii_126 = nextTry_0_bitekkhcx1(X60Qii_126, ((NU64)X60Qii_128));}
                X60Qii_127 = getQ_9_I56rrtt_nif0bno621((&(*t_58).keys_0), X60Qii_126);
                if (!(((NU32)0ull) < (*X60Qii_127))) break;}}
            ;
            X60Qii_129: ;
            putQ_9_Iq1wzqj1_nif0bno621((&(*t_58).keys_0), X60Qii_126, ((NU32)((NI64)(X60Qii_121 + ((NI64)IL64(1))))));}
          X60Qii_121 = ((NI64)(X60Qii_121 + IL64(1)));}
        if (!(X60Qii_121 < X60Qx_617)) break;}}
    ;
    X60Qii_122: ;}
  XC2QXB4Qlx_5: ;}
static inline void newSeq_2_IyyvrtbX60Qbody_0_nif0bno621(seq_0_Itvft0a_nif0bno621* sX60Qb_118, NI64 newLenX60Qb_27){
  seq_0_Itvft0a_nif0bno621 X60Qx_623 = newSeq_1_I7wayy41X60Qbody_0_nif0bno621(newLenX60Qb_27);
  (*sX60Qb_118) = X60Qx_623;}
static inline void swap_0_Inn8qw41_nif0bno621(seq_0_Itvft0a_nif0bno621* x_35, seq_0_Itvft0a_nif0bno621* y_4){
  seq_0_Itvft0a_nif0bno621 tmp_1 = (*x_35);
  (*x_35) = (*y_4);
  (*y_4) = tmp_1;}
static inline NU32* getQ_8_Ibiowwx1X60Qbody_0_nif0bno621(seq_0_Itvft0a_nif0bno621* sX60Qb_119, NI64 iX60Qb_63){
  NU32* result_218;
  result_218 = (&(*sX60Qb_119).data_0[iX60Qb_63]);
  return result_218;}
static inline NU32 move_0_Il1mqyn_nif0bno621(NU32* x_36){
  NU32 result_219;
  result_219 = (*x_36);
  (*x_36) = ((NU32)0ull);
  return result_219;}
seq_0_Itvft0a_nif0bno621 newSeq_1_I7wayy41X60Qbody_0_nif0bno621(NI64 sizeX60Qb_34){
  seq_0_Itvft0a_nif0bno621 result_239;
  if  (sizeX60Qb_34 == IL64(0)) {
    result_239 = (seq_0_Itvft0a_nif0bno621){
      .len_0 = sizeX60Qb_34, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_12 = memSizeInBytes_0_I9n2goe_nif0bno621(sizeX60Qb_34);
    void* X60Qx_658 = alloc_1_sysvq0asl(memSize_12);
    result_239 = (seq_0_Itvft0a_nif0bno621){
      .len_0 = sizeX60Qb_34, .data_0 = ((NU32*)X60Qx_658)}
    ;
    if  ((!(result_239.data_0 == NIM_NIL))) {
      NI64 i_74 = IL64(0);
      if  (i_74 < sizeX60Qb_34) {
        while  (NIM_TRUE) {
          result_239.data_0[i_74] = ((NU32)0ull);
          i_74 = ((NI64)(i_74 + IL64(1)));
          if (!(i_74 < sizeX60Qb_34)) break;}}
      ;
      XC2QXB4Qlx_1: ;}
    else {
      result_239.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_12);}
    ;}
  ;
  return result_239;}
seq_0_Itvft0a_nif0bno621 newSeq_1_I7wayy41_nif0bno621(NI64 size_34){
  if  ((!(IL64(0) <= size_34))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I10512468462690947708_bufycwoyy1)}
    );}
  ;
  seq_0_Itvft0a_nif0bno621 resultX60Qwres_0;
  resultX60Qwres_0 = newSeq_1_I7wayy41X60Qbody_0_nif0bno621(size_34);
  return resultX60Qwres_0;}
void eQdestroy_1_Iivnyrg_nif0bno621(seq_0_Itvft0a_nif0bno621 s_179){
  if  ((!(s_179.data_0 == NIM_NIL))) {
    {
      NI64 i_91 = IL64(0);
      XC2QXB4Qlx_1: ;
      NB8 fenced_24;
      {
        {
          fenced_24 = NIM_FALSE;
          returnLabelX60Qh_4262: ;}}
      dealloc_1_sysvq0asl(((void*)((void*)s_179.data_0)));
      seqFenceExit_0_sysvq0asl(fenced_24);}}
  ;}
static inline void eQwasMoved_1_I9u1qxw1_nif0bno621(seq_0_Itvft0a_nif0bno621* s_180){
  (*s_180).len_0 = IL64(0);
  (*s_180).data_0 = NIM_NIL;}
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
static inline NU64 nextTry_0_bitekkhcx1(NU64 h_0, NU64 maxHash_0){
  NU64 result_0;
  result_0 = ((NU64)(((NU64)(h_0 + ((NU64)IL64(1)))) & maxHash_0));
  return result_0;}
static inline NI64 len_3_Ixq6taz_alg6wab0a(seq_0_Ixdx2fh1_alg6wab0a s_17){
  NI64 result_18;
  result_18 = s_17.len_0;
  return result_18;}
static inline NB8 mustRehash_0_bitekkhcx1(NI64 length_0, NI64 counter_0){
  NB8 result_1;
  if  ((!(counter_0 < length_0))) {
    {
      failedAssertImpl_0_assy765wm((string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );}}
  ;
  NB8 X60Qx_0;
  if  (length_0 < ((NI64)(((NI64)(counter_0 / IL64(2))) + counter_0))) {
    {
      X60Qx_0 = NIM_TRUE;}}
  else {
    {
      X60Qx_0 = (((NI64)(length_0 - counter_0)) < IL64(4));}}
  ;
  result_1 = X60Qx_0;
  return result_1;}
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
