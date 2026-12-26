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
typedef struct string_0_sysvq0asl string_0_sysvq0asl;
typedef struct RefArg_0_ref3e1grm1 RefArg_0_ref3e1grm1;
typedef struct LongString_0_sysvq0asl LongString_0_sysvq0asl;
typedef struct Rtti_0_sysvq0asl Rtti_0_sysvq0asl;
typedef struct seq_0_Izimvvd1_ans73xenm{
  NI64 len_0;
  NF64* data_0;}
seq_0_Izimvvd1_ans73xenm;
typedef struct Table_0_dectcgkg81{
  NI64 rows_0;
  NI64 cols_0;
  seq_0_Izimvvd1_ans73xenm re_0;
  seq_0_Izimvvd1_ans73xenm im_0;}
Table_0_dectcgkg81;
typedef struct seq_0_Ixdx2fh1_alg6wab0a{
  NI64 len_0;
  string_0_sysvq0asl* data_0;}
seq_0_Ixdx2fh1_alg6wab0a;
typedef struct Finding_0_dectcgkg81{
  NB8 ok_0;
  NF64 back_0;
  NF64 square_0;
  NF64 values_0;
  seq_0_Ixdx2fh1_alg6wab0a problems_0;}
Finding_0_dectcgkg81;
typedef struct seq_0_I0tuylb_ans73xenm{
  NI64 len_0;
  RefArg_0_ref3e1grm1* data_0;}
seq_0_I0tuylb_ans73xenm;
typedef struct seq_0_Iotb7mc_alg6wab0a{
  NI64 len_0;
  NI64* data_0;}
seq_0_Iotb7mc_alg6wab0a;
typedef struct seq_0_Ijmiee61_con0ljxz8{
  NI64 len_0;
  NU64* data_0;}
seq_0_Ijmiee61_con0ljxz8;
typedef struct openArray_0_I8jqt5c1_ask5c81m5{
  NF64* a_0;
  NI64 len_0;}
openArray_0_I8jqt5c1_ask5c81m5;
typedef struct openArray_0_Ig73pnk_alg6wab0a{
  string_0_sysvq0asl* a_0;
  NI64 len_0;}
openArray_0_Ig73pnk_alg6wab0a;
typedef struct openArray_0_I3bzrjr1_ans73xenm{
  RefArg_0_ref3e1grm1* a_0;
  NI64 len_0;}
openArray_0_I3bzrjr1_ans73xenm;
typedef struct seq_0_Iflf8jf1_con0ljxz8{
  NI64 len_0;
  NB8* data_0;}
seq_0_Iflf8jf1_con0ljxz8;
typedef struct openArray_0_Ij9i6zj_alg6wab0a{
  NI64* a_0;
  NI64 len_0;}
openArray_0_Ij9i6zj_alg6wab0a;
typedef struct string_0_sysvq0asl{
  NU64 bytes_0;
  LongString_0_sysvq0asl* more_0;}
string_0_sysvq0asl;
typedef struct X60Qt_0_IAarraySstringX2e0X2esysvq0aslS9_dectcgkg81{
  string_0_sysvq0asl a[IL64(9)];}
X60Qt_0_IAarraySstringX2e0X2esysvq0aslS9_dectcgkg81;
typedef struct X60Qt_0_IAarraySstringX2e0X2esysvq0aslS2_dectcgkg81{
  string_0_sysvq0asl a[IL64(2)];}
X60Qt_0_IAarraySstringX2e0X2esysvq0aslS2_dectcgkg81;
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
typedef struct LongString_0_sysvq0asl{
  NI64 fullLen_0;
  NI64 rc_0;
  NI64 capImpl_0;
  NC8 data_0[];}
LongString_0_sysvq0asl;
typedef struct RefArray_0_ref3e1grm1{
  string_0_sysvq0asl dtype_0;
  seq_0_Iotb7mc_alg6wab0a shape_0;
  seq_0_Izimvvd1_ans73xenm f_0;
  seq_0_Iotb7mc_alg6wab0a i_0;
  seq_0_Ijmiee61_con0ljxz8 u_0;}
RefArray_0_ref3e1grm1;
typedef struct RefArg_0_ref3e1grm1{
  string_0_sysvq0asl name_0;
  string_0_sysvq0asl kind_0;
  RefArray_0_ref3e1grm1 arr_0;
  NI64 intValue_0;
  NF64 floatValue_0;
  NF64 imagValue_0;
  NB8 boolValue_0;
  seq_0_Iotb7mc_alg6wab0a ints_0;
  string_0_sysvq0asl str_0;}
RefArg_0_ref3e1grm1;
typedef struct RefCase_0_ref3e1grm1{
  string_0_sysvq0asl function_0;
  string_0_sysvq0asl label_0;
  NI64 tol_0;
  NI64 whole_0;
  NI64 signal_0;
  seq_0_I0tuylb_ans73xenm args_0;
  RefArray_0_ref3e1grm1 expected_0;
  seq_0_I0tuylb_ans73xenm answers_0;}
RefCase_0_ref3e1grm1;
typedef N_NIMCALL_PTR(void,  X60Qt_0_IAiS64ZSEAnimcallZAfalseZAR17_sysvq0asl)(NI64);
typedef struct Rtti_0_sysvq0asl{
  NI64 dl_0;
  NU32* dy_0;
  void* mt_0[];}
Rtti_0_sysvq0asl;
seq_0_Ixdx2fh1_alg6wab0a atQ_0_If5lxvm_dectcgkg81(X60Qt_0_IAarraySstringX2e0X2esysvq0aslS9_dectcgkg81 a_28);
seq_0_Ixdx2fh1_alg6wab0a atQ_0_Ifpvyyi_dectcgkg81(X60Qt_0_IAarraySstringX2e0X2esysvq0aslS2_dectcgkg81 a_29);
static inline seq_0_Iotb7mc_alg6wab0a newSeqUninit_0_I7whkjh1X60Qbody_0_dectcgkg81(NI64 sizeX60Qb_5);
static inline seq_0_Izimvvd1_ans73xenm newSeqUninit_0_I02czk9X60Qbody_0_dectcgkg81(NI64 sizeX60Qb_7);
static inline seq_0_Ijmiee61_con0ljxz8 newSeqUninit_0_Igtmzv6X60Qbody_0_dectcgkg81(NI64 sizeX60Qb_9);
static inline NF64* getQ_8_IcpmxdmX60Qbody_0_dectcgkg81(seq_0_Izimvvd1_ans73xenm* sX60Qb_20, NI64 iX60Qb_16);
static inline void putQ_8_I2kr6wk1X60Qbody_0_dectcgkg81(seq_0_Izimvvd1_ans73xenm* sX60Qb_21, NI64 iX60Qb_17, NF64 elemX60Qb_6);
static inline seq_0_Iflf8jf1_con0ljxz8 newSeqUninit_0_I5mozxi1X60Qbody_0_dectcgkg81(NI64 sizeX60Qb_11);
static inline void add_0_Irnc3p1_dectcgkg81(seq_0_Iflf8jf1_con0ljxz8* s_32, NB8 elem_8);
static inline seq_0_Ixdx2fh1_alg6wab0a newSeqUninit_0_Im3cqd9X60Qbody_0_dectcgkg81(NI64 sizeX60Qb_13);
static inline RefArg_0_ref3e1grm1* getQ_8_I6ulabn1X60Qbody_0_dectcgkg81(seq_0_I0tuylb_ans73xenm* sX60Qb_39, NI64 iX60Qb_25);
static inline NF64* getQ_11_In0lw1jX60Qbody_0_dectcgkg81(openArray_0_I8jqt5c1_ask5c81m5 xX60Qb_13, NI64 idxX60Qb_4);
static inline string_0_sysvq0asl* getQ_11_IggvztrX60Qbody_0_dectcgkg81(openArray_0_Ig73pnk_alg6wab0a xX60Qb_14, NI64 idxX60Qb_5);
static inline RefArg_0_ref3e1grm1* getQ_11_I668hfhX60Qbody_0_dectcgkg81(openArray_0_I3bzrjr1_ans73xenm xX60Qb_15, NI64 idxX60Qb_6);
static inline NI64* getQ_11_I07krrj1X60Qbody_0_dectcgkg81(openArray_0_Ij9i6zj_alg6wab0a xX60Qb_16, NI64 idxX60Qb_7);
void eQdestroyQ_SX54ableX2e0X2edectcgkg81_0_dectcgkg81(Table_0_dectcgkg81* dest_0);
void eQwasmovedQ_SX54ableX2e0X2edectcgkg81_0_dectcgkg81(Table_0_dectcgkg81* dest_0);
Table_0_dectcgkg81 eQdupQ_SX54ableX2e0X2edectcgkg81_0_dectcgkg81(Table_0_dectcgkg81* src_0);
void eQwasmovedQ_SX46indingX2e0X2edectcgkg81_0_dectcgkg81(Finding_0_dectcgkg81* dest_0);
static inline string_0_sysvq0asl nimStrDup(string_0_sysvq0asl s_51);
extern string_0_sysvq0asl const eighCases_0_eigcp85;
extern string_0_sysvq0asl const svdCases_0_svdyvig2a;
extern string_0_sysvq0asl const qrCases_0_qru8j1ho;
extern string_0_sysvq0asl const choleskyCases_0_choumlta;
extern string_0_sysvq0asl const eigCases_0_eigxa0xy9;
extern string_0_sysvq0asl const solveCases_0_solgifd9o;
extern string_0_sysvq0asl const invCases_0_inve0zt48;
extern string_0_sysvq0asl const detCases_0_detwqqp3d1;
extern string_0_sysvq0asl const slogdetCases_0_slo37xi8x1;
extern string_0_sysvq0asl const pinvCases_0_pinxf2uxa;
extern string_0_sysvq0asl const matrixRankCases_0_mat0xq8rf1;
extern void eQwasmovedQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1(RefArg_0_ref3e1grm1* dest_0);
extern RefArray_0_ref3e1grm1 eQdupQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1(RefArray_0_ref3e1grm1* src_0);
extern void nimStrDestroy(string_0_sysvq0asl s_49);
extern void eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1(RefArray_0_ref3e1grm1* dest_0);
static inline void add_0_Irfqsxp_con0ljxz8(seq_0_Izimvvd1_ans73xenm* s_55, NF64 elem_14);
extern NB8 isComplexDtype_0_ref3e1grm1(string_0_sysvq0asl dtype_1);
static inline NF64* getQ_8_Icpmxdm_ans73xenm(seq_0_Izimvvd1_ans73xenm* s_5, NI64 i_3);
static inline void putQ_8_I2kr6wk1_con0ljxz8(seq_0_Izimvvd1_ans73xenm* s_78, NI64 i_22, NF64 elem_20);
extern NB8 isNaN_0_ref3e1grm1(NF64 x_1);
static inline NI64 len_3_I9o6asf_ans73xenm(seq_0_Izimvvd1_ans73xenm s_49);
extern N_NOINLINE void __attribute__((noreturn)) panic_0_sysvq0asl(string_0_sysvq0asl s_81);
extern LongString_0_sysvq0asl const strlit_0_I12772532834582577562_ans73xenm;
extern LongString_0_sysvq0asl const strlit_0_I7548690297617547839_ans73xenm;
extern LongString_0_sysvq0asl const strlit_0_I254376287442003950_bufycwoyy1;
extern LongString_0_sysvq0asl const strlit_0_I5800680306735620323_bufycwoyy1;
extern NF64 scale2_0_ref3e1grm1(NF64 x_0, NI64 k_0);
static inline openArray_0_I8jqt5c1_ask5c81m5 toOpenArray_1_I4quhor1_ask8eew22(seq_0_Izimvvd1_ans73xenm* s_3);
static inline NI64 len_6_Ikw51oq1_ask5c81m5(openArray_0_I8jqt5c1_ask5c81m5 a_16);
static inline openArray_0_Ig73pnk_alg6wab0a toOpenArray_1_I6b60gk1_con0ljxz8(seq_0_Ixdx2fh1_alg6wab0a* s_84);
static inline NI64 len_6_Igv2wyu1_con0ljxz8(openArray_0_Ig73pnk_alg6wab0a a_73);
extern NB8 eqQ_21_sysvq0asl(string_0_sysvq0asl a_68, string_0_sysvq0asl b_18);
static inline void add_0_Ig6072n_cmdqs323n1(seq_0_Ixdx2fh1_alg6wab0a* s_1, string_0_sysvq0asl elem_1);
extern void eQwasmovedQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1(RefArray_0_ref3e1grm1* dest_0);
static inline openArray_0_I3bzrjr1_ans73xenm toOpenArray_1_I66pqs6_ans73xenm(seq_0_I0tuylb_ans73xenm* s_6);
static inline NI64 len_6_Iix9xc91_ans73xenm(openArray_0_I3bzrjr1_ans73xenm a_22);
static inline NB8* getQ_8_Ist65uy_cpuy20tdr1(seq_0_Iflf8jf1_con0ljxz8* s_33, NI64 i_120);
static inline void putQ_8_Id8qcrh_cpuy20tdr1(seq_0_Iflf8jf1_con0ljxz8* s_34, NI64 i_121, NB8 elem_4);
extern void eQdestroy_1_I7a20g9_con0ljxz8(seq_0_Iflf8jf1_con0ljxz8 s_168);
static inline openArray_0_Ij9i6zj_alg6wab0a toOpenArray_1_I0f1kd4_ans73xenm(seq_0_Iotb7mc_alg6wab0a* s_13);
static inline NI64 len_6_I1j98r6_ans73xenm(openArray_0_Ij9i6zj_alg6wab0a a_25);
extern RefArray_0_ref3e1grm1 answer_0_ref3e1grm1(RefCase_0_ref3e1grm1* c_5, string_0_sysvq0asl name_5);
static inline NI64 max_3_sysvq0asl(NI64 x_237, NI64 y_190);
extern NF64 pow_1_powl74wog(NF64 x_11, NF64 y_1);
static inline NF64 max_5_sysvq0asl(NF64 x_239, NF64 y_192);
static inline void nimStrWasMoved(string_0_sysvq0asl* s_48);
static inline NF64 floor_1_rou5f6hwp(NF64 x_15);
extern LongString_0_sysvq0asl const strlit_0_I3204600598531446216_deci2zzl5;
extern NF64 ln_1_exphgqim9(NF64 x_3);
static inline void eQwasMoved_1_I5vdnla_alg6wab0a(seq_0_Ixdx2fh1_alg6wab0a* s_12);
extern RefArray_0_ref3e1grm1 arrayArg_0_ref3e1grm1(RefCase_0_ref3e1grm1* c_4, string_0_sysvq0asl name_4);
static inline NI64 len_3_Iopntv11_ans73xenm(seq_0_I0tuylb_ans73xenm s_16);
extern __thread X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* exc_0_sysvq0asl;
extern LongString_0_sysvq0asl const strlit_0_I13954632646888530635_deci2zzl5;
extern void eQdestroy_1_Ivioh0a_alg6wab0a(seq_0_Ixdx2fh1_alg6wab0a s_11);
extern string_0_sysvq0asl answerText_0_ref3e1grm1(RefCase_0_ref3e1grm1* c_6, string_0_sysvq0asl name_6);
extern LongString_0_sysvq0asl const strlit_0_I6988824827116953343_deci2zzl5;
extern LongString_0_sysvq0asl const strlit_0_I18288241720922351188_deci2zzl5;
extern NB8 eqQ_25_Iobtno91_con0ljxz8(seq_0_Iotb7mc_alg6wab0a x_44, seq_0_Iotb7mc_alg6wab0a y_14);
extern string_0_sysvq0asl ampQ_3_sysvq0asl(string_0_sysvq0asl a_72, string_0_sysvq0asl b_22);
static inline NI64 len_3_I12oavy1_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_15);
static inline NI64* getQ_8_Ii9b88k_ans73xenm(seq_0_Iotb7mc_alg6wab0a* s_9, NI64 i_5);
extern NB8 isSingle_0_ref3e1grm1(string_0_sysvq0asl dtype_2);
extern LongString_0_sysvq0asl const strlit_0_I6463266181974824651_deci2zzl5;
static inline NI64 nimCheckDiv(NI64 d_0);
extern LongString_0_sysvq0asl const strlit_0_I4379142003495690442_deci2zzl5;
extern void dealloc_1_sysvq0asl(void* p_28);
static inline void seqFenceExit_0_sysvq0asl(NB8 fenced_0);
extern LongString_0_sysvq0asl const strlit_0_I2256239163249099293_deci2zzl5;
extern LongString_0_sysvq0asl const strlit_0_I14535803620912907909_deci2zzl5;
extern LongString_0_sysvq0asl const strlit_0_I10475228618632964034_deci2zzl5;
extern LongString_0_sysvq0asl const strlit_0_I14308235060904778426_deci2zzl5;
extern NI64 allocatedSize_0_sysvq0asl(void* p_29);
static inline NI64 recalcCap_0_sysvq0asl(NI64 oldCap_0, NI64 addedElements_0);
extern void* realloc_1_sysvq0asl(void* p_27, NI64 size_34);
extern X60Qt_0_IAiS64ZSEAnimcallZAfalseZAR17_sysvq0asl oomHandler_0_sysvq0asl;
extern void eQdestroy_1_Ittbaxj1_ans73xenm(seq_0_Izimvvd1_ans73xenm s_40);
static inline void eQwasMoved_1_Ia0kll01_alg6wab0a(seq_0_Iotb7mc_alg6wab0a* s_8);
extern LongString_0_sysvq0asl const strlit_0_I18102645703041790676_deci2zzl5;
extern void eQdestroy_1_Iez2nr5_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_7);
extern LongString_0_sysvq0asl const strlit_0_I8996792782586643211_deci2zzl5;
extern LongString_0_sysvq0asl const strlit_0_I7174888996564582005_deceqey121;
extern RefArg_0_ref3e1grm1 arg_0_ref3e1grm1(RefCase_0_ref3e1grm1* c_3, string_0_sysvq0asl name_3);
extern LongString_0_sysvq0asl const strlit_0_I15643035313941278940_deci2zzl5;
extern void eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1(RefArg_0_ref3e1grm1* dest_0);
extern LongString_0_sysvq0asl const strlit_0_I17461093660662964235_deci2zzl5;
extern LongString_0_sysvq0asl const strlit_0_I3168175169437045975_deci2zzl5;
extern LongString_0_sysvq0asl const strlit_0_I7746548203227300673_deci2zzl5;
extern LongString_0_sysvq0asl const strlit_0_I8100688190045902549_deci2zzl5;
extern LongString_0_sysvq0asl const strlit_0_I11917879645440521488_deci2zzl5;
extern void* alloc_1_sysvq0asl(NI64 size_32);
extern LongString_0_sysvq0asl const strlit_0_I17883998204239970631_alg6wab0a;
static inline void copyMem_0_sysvq0asl(void* dest_8, void* src_5, NI64 size_6);
extern LongString_0_sysvq0asl const strlit_0_I6183454302388661071_sysvq0asl;
LongString_0_sysvq0asl const strlit_0_I14098367219715167728_dectcgkg81 = {
  .fullLen_0 = IL64(10), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "ArrayError"}
;
LongString_0_sysvq0asl const strlit_0_I4421395296156421597_dectcgkg81 = {
  .fullLen_0 = IL64(10), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "exact_log2"}
;
LongString_0_sysvq0asl const strlit_0_I1865361352941282356_dectcgkg81 = {
  .fullLen_0 = IL64(11), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "exact_reach"}
;
LongString_0_sysvq0asl const strlit_0_I11519693011147627056_dectcgkg81 = {
  .fullLen_0 = IL64(10), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "exact_sign"}
;
LongString_0_sysvq0asl const strlit_0_I13979993614855411680_dectcgkg81 = {
  .fullLen_0 = IL64(47), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "a determinant too large for a float is infinite"}
;
LongString_0_sysvq0asl const strlit_0_I13538319398876547174_dectcgkg81 = {
  .fullLen_0 = IL64(43), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "a determinant too small for a float is zero"}
;
LongString_0_sysvq0asl const strlit_0_I1993118912845369813_dectcgkg81 = {
  .fullLen_0 = IL64(42), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "the logarithm of nothing is minus infinity"}
;
LongString_0_sysvq0asl const strlit_0_I2689867353005517202_dectcgkg81 = {
  .fullLen_0 = IL64(27), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " has another dtype or shape"}
;
LongString_0_sysvq0asl const strlit_0_I10153446974211981969_dectcgkg81 = {
  .fullLen_0 = IL64(30), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "out holds a NaN or an infinity"}
;
LongString_0_sysvq0asl const strlit_0_I7623230635545628049_dectcgkg81 = {
  .fullLen_0 = IL64(17), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "exact_eigenvalues"}
;
LongString_0_sysvq0asl const strlit_0_I9917500503173391187_dectcgkg81 = {
  .fullLen_0 = IL64(27), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = " holds a NaN or an infinity"}
;
LongString_0_sysvq0asl const strlit_0_I8578558825622244911_dectcgkg81 = {
  .fullLen_0 = IL64(47), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "L is not zero on the other side of its diagonal"}
;
LongString_0_sysvq0asl const strlit_0_I974866858075250819_dectcgkg81 = {
  .fullLen_0 = IL64(16), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "no way to judge "}
;
seq_0_Ixdx2fh1_alg6wab0a decompositionCases_0_dectcgkg81(void){
  seq_0_Ixdx2fh1_alg6wab0a result_0;
  {
    {
      (*(&result_0)).len_0 = IL64(0);
      (*(&result_0)).data_0 = NIM_NIL;
      returnLabelX60Qh_2: ;}}
  string_0_sysvq0asl X60Qxc_0 = nimStrDup(eighCases_0_eigcp85);
  string_0_sysvq0asl X60Qxc_1 = nimStrDup(svdCases_0_svdyvig2a);
  string_0_sysvq0asl X60Qxc_2 = nimStrDup(qrCases_0_qru8j1ho);
  string_0_sysvq0asl X60Qxc_3 = nimStrDup(choleskyCases_0_choumlta);
  string_0_sysvq0asl X60Qxc_4 = nimStrDup(eigCases_0_eigxa0xy9);
  string_0_sysvq0asl X60Qxc_5 = nimStrDup(solveCases_0_solgifd9o);
  string_0_sysvq0asl X60Qxc_6 = nimStrDup(invCases_0_inve0zt48);
  string_0_sysvq0asl X60Qxc_7 = nimStrDup(detCases_0_detwqqp3d1);
  string_0_sysvq0asl X60Qxc_8 = nimStrDup(slogdetCases_0_slo37xi8x1);
  result_0 = atQ_0_If5lxvm_dectcgkg81((X60Qt_0_IAarraySstringX2e0X2esysvq0aslS9_dectcgkg81){
    .a = {
      X60Qxc_0, X60Qxc_1, X60Qxc_2, X60Qxc_3, X60Qxc_4, X60Qxc_5, X60Qxc_6, X60Qxc_7, X60Qxc_8}}
  );
  return result_0;}
seq_0_Ixdx2fh1_alg6wab0a singleAnswerCases_0_dectcgkg81(void){
  seq_0_Ixdx2fh1_alg6wab0a result_1;
  {
    {
      (*(&result_1)).len_0 = IL64(0);
      (*(&result_1)).data_0 = NIM_NIL;
      returnLabelX60Qh_4: ;}}
  string_0_sysvq0asl X60Qxc_9 = nimStrDup(pinvCases_0_pinxf2uxa);
  string_0_sysvq0asl X60Qxc_10 = nimStrDup(matrixRankCases_0_mat0xq8rf1);
  result_1 = atQ_0_Ifpvyyi_dectcgkg81((X60Qt_0_IAarraySstringX2e0X2esysvq0aslS2_dectcgkg81){
    .a = {
      X60Qxc_9, X60Qxc_10}}
  );
  return result_1;}
RefArg_0_ref3e1grm1 part_0_dectcgkg81(string_0_sysvq0asl name_0, RefArray_0_ref3e1grm1* a_0){
  RefArg_0_ref3e1grm1 result_2;
  eQwasmovedQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&result_2));
  seq_0_Iotb7mc_alg6wab0a X60Qx_0;
  {
    {
      X60Qx_0 = (seq_0_Iotb7mc_alg6wab0a){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_10: ;}}
  seq_0_Iotb7mc_alg6wab0a X60Qtmp_0 = X60Qx_0;
  string_0_sysvq0asl X60Qxc_11 = nimStrDup(name_0);
  RefArray_0_ref3e1grm1 X60Qxc_12 = eQdupQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&(*a_0)));
  result_2 = (RefArg_0_ref3e1grm1){
    .name_0 = X60Qxc_11, .kind_0 = (string_0_sysvq0asl){
      .bytes_0 = 133459438887173ull, .more_0 = NIM_NIL}
    , .arr_0 = X60Qxc_12, .intValue_0 = IL64(0), .floatValue_0 = 0.0, .imagValue_0 = 0.0, .boolValue_0 = NIM_FALSE, .ints_0 = X60Qtmp_0, .str_0 = (string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}}
  ;
  return result_2;}
RefArg_0_ref3e1grm1 refused_0_dectcgkg81(void){
  RefArg_0_ref3e1grm1 result_3;
  eQwasmovedQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&result_3));
  seq_0_Iotb7mc_alg6wab0a X60Qx_1;
  {
    {
      X60Qx_1 = (seq_0_Iotb7mc_alg6wab0a){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_23: ;}}
  seq_0_Izimvvd1_ans73xenm X60Qx_2;
  {
    {
      X60Qx_2 = (seq_0_Izimvvd1_ans73xenm){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_36: ;}}
  seq_0_Iotb7mc_alg6wab0a X60Qx_3;
  {
    {
      X60Qx_3 = (seq_0_Iotb7mc_alg6wab0a){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_49: ;}}
  seq_0_Ijmiee61_con0ljxz8 X60Qx_4;
  {
    {
      X60Qx_4 = (seq_0_Ijmiee61_con0ljxz8){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_62: ;}}
  seq_0_Iotb7mc_alg6wab0a X60Qtmp_2 = X60Qx_1;
  seq_0_Izimvvd1_ans73xenm X60Qtmp_3 = X60Qx_2;
  seq_0_Iotb7mc_alg6wab0a X60Qtmp_4 = X60Qx_3;
  seq_0_Ijmiee61_con0ljxz8 X60Qtmp_5 = X60Qx_4;
  RefArray_0_ref3e1grm1 X60Qtmp_1 = (RefArray_0_ref3e1grm1){
    .dtype_0 = (string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    , .shape_0 = X60Qtmp_2, .f_0 = X60Qtmp_3, .i_0 = X60Qtmp_4, .u_0 = X60Qtmp_5}
  ;
  result_3 = part_0_dectcgkg81((string_0_sysvq0asl){
    .bytes_0 = 32481168685363718ull, .more_0 = NIM_NIL}
  , (&X60Qtmp_1));
  string_0_sysvq0asl* X60Qlhs_6 = (&result_3.kind_0);
  nimStrDestroy((*X60Qlhs_6));
  (*X60Qlhs_6) = (string_0_sysvq0asl){
    .bytes_0 = 1920234243ull, .more_0 = NIM_NIL}
  ;
  string_0_sysvq0asl* X60Qlhs_7 = (&result_3.str_0);
  nimStrDestroy((*X60Qlhs_7));
  (*X60Qlhs_7) = (string_0_sysvq0asl){
    .bytes_0 = 8234120953155699198ull, .more_0 = (&strlit_0_I14098367219715167728_dectcgkg81)}
  ;
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qtmp_1));
  return result_3;}
Table_0_dectcgkg81 newTable_0_dectcgkg81(NI64 rows_0, NI64 cols_0){
  Table_0_dectcgkg81 result_4;
  eQwasmovedQ_SX54ableX2e0X2edectcgkg81_0_dectcgkg81((&result_4));
  seq_0_Izimvvd1_ans73xenm X60Qx_5 = newSeqUninit_0_I02czk9X60Qbody_0_dectcgkg81(IL64(0));
  seq_0_Izimvvd1_ans73xenm X60Qx_6 = newSeqUninit_0_I02czk9X60Qbody_0_dectcgkg81(IL64(0));
  seq_0_Izimvvd1_ans73xenm X60Qtmp_8 = X60Qx_5;
  seq_0_Izimvvd1_ans73xenm X60Qtmp_9 = X60Qx_6;
  result_4 = (Table_0_dectcgkg81){
    .rows_0 = rows_0, .cols_0 = cols_0, .re_0 = X60Qtmp_8, .im_0 = X60Qtmp_9}
  ;
  NI64 k_3 = IL64(0);
  if  (k_3 < ((NI64)(rows_0 * cols_0))) {
    while  (NIM_TRUE) {
      {
        add_0_Irfqsxp_con0ljxz8((&result_4.re_0), 0.0);
        add_0_Irfqsxp_con0ljxz8((&result_4.im_0), 0.0);
        k_3 = ((NI64)(k_3 + IL64(1)));}
      if (!(k_3 < ((NI64)(rows_0 * cols_0)))) break;}}
  ;
  XC2QXB4Qlx_1: ;
  return result_4;}
NF64 size_0_dectcgkg81(NF64 x_0){
  NF64 result_5;
  NF64 X60Qx_7;
  if  (x_0 < 0.0) {
    {
      X60Qx_7 = ((NF64)- x_0);}}
  else {
    {
      X60Qx_7 = x_0;}}
  ;
  result_5 = X60Qx_7;
  return result_5;}
Table_0_dectcgkg81 tableAt_0_dectcgkg81(RefArray_0_ref3e1grm1* a_1, NI64 k_0, NI64 rows_1, NI64 cols_1){
  Table_0_dectcgkg81 result_6;
  eQwasmovedQ_SX54ableX2e0X2edectcgkg81_0_dectcgkg81((&result_6));
  result_6 = newTable_0_dectcgkg81(rows_1, cols_1);
  NB8 wide_0 = isComplexDtype_0_ref3e1grm1((*a_1).dtype_0);
  NI64 first_2 = ((NI64)(((NI64)(k_0 * rows_1)) * cols_1));
  NI64 j_1 = IL64(0);
  if  (j_1 < ((NI64)(rows_1 * cols_1))) {
    while  (NIM_TRUE) {
      {
        if  (wide_0) {
          {
            NF64* X60Qx_8 = getQ_8_Icpmxdm_ans73xenm((&(*a_1).f_0), ((NI64)(IL64(2) * ((NI64)(first_2 + j_1)))));
            putQ_8_I2kr6wk1_con0ljxz8((&result_6.re_0), j_1, (*X60Qx_8));
            NF64* X60Qx_9 = getQ_8_Icpmxdm_ans73xenm((&(*a_1).f_0), ((NI64)(((NI64)(IL64(2) * ((NI64)(first_2 + j_1)))) + IL64(1))));
            putQ_8_I2kr6wk1_con0ljxz8((&result_6.im_0), j_1, (*X60Qx_9));}}
        else {
          {
            NF64* X60Qx_10 = getQ_8_Icpmxdm_ans73xenm((&(*a_1).f_0), ((NI64)(first_2 + j_1)));
            putQ_8_I2kr6wk1_con0ljxz8((&result_6.re_0), j_1, (*X60Qx_10));}}
        ;
        j_1 = ((NI64)(j_1 + IL64(1)));}
      if (!(j_1 < ((NI64)(rows_1 * cols_1)))) break;}}
  ;
  XC2QXB4Qlx_1: ;
  return result_6;}
Table_0_dectcgkg81 product_0_dectcgkg81(Table_0_dectcgkg81* a_2, Table_0_dectcgkg81* b_0){
  Table_0_dectcgkg81 result_7;
  eQwasmovedQ_SX54ableX2e0X2edectcgkg81_0_dectcgkg81((&result_7));
  result_7 = newTable_0_dectcgkg81((*a_2).rows_0, (*b_0).cols_0);
  NI64 i_2 = IL64(0);
  if  (i_2 < (*a_2).rows_0) {
    while  (NIM_TRUE) {
      {
        NI64 j_2 = IL64(0);
        if  (j_2 < (*b_0).cols_0) {
          while  (NIM_TRUE) {
            {
              NF64 re_0 = 0.0;
              NF64 im_0 = 0.0;
              NI64 k_4 = IL64(0);
              if  (k_4 < (*a_2).cols_0) {
                while  (NIM_TRUE) {
                  {
                    NI64 p_0 = ((NI64)(((NI64)(i_2 * (*a_2).cols_0)) + k_4));
                    NI64 q_0 = ((NI64)(((NI64)(k_4 * (*b_0).cols_0)) + j_2));
                    NF64* X60Qx_11 = getQ_8_Icpmxdm_ans73xenm((&(*a_2).re_0), p_0);
                    NF64* X60Qx_12 = getQ_8_Icpmxdm_ans73xenm((&(*b_0).re_0), q_0);
                    NF64* X60Qx_13 = getQ_8_Icpmxdm_ans73xenm((&(*a_2).im_0), p_0);
                    NF64* X60Qx_14 = getQ_8_Icpmxdm_ans73xenm((&(*b_0).im_0), q_0);
                    re_0 = ((NF64)(re_0 + ((NF64)(((NF64)((*X60Qx_11) * (*X60Qx_12))) - ((NF64)((*X60Qx_13) * (*X60Qx_14)))))));
                    NF64* X60Qx_15 = getQ_8_Icpmxdm_ans73xenm((&(*a_2).re_0), p_0);
                    NF64* X60Qx_16 = getQ_8_Icpmxdm_ans73xenm((&(*b_0).im_0), q_0);
                    NF64* X60Qx_17 = getQ_8_Icpmxdm_ans73xenm((&(*a_2).im_0), p_0);
                    NF64* X60Qx_18 = getQ_8_Icpmxdm_ans73xenm((&(*b_0).re_0), q_0);
                    im_0 = ((NF64)(im_0 + ((NF64)(((NF64)((*X60Qx_15) * (*X60Qx_16))) + ((NF64)((*X60Qx_17) * (*X60Qx_18)))))));
                    k_4 = ((NI64)(k_4 + IL64(1)));}
                  if (!(k_4 < (*a_2).cols_0)) break;}}
              ;
              XC2QXB4Qlx_5: ;
              putQ_8_I2kr6wk1_con0ljxz8((&result_7.re_0), ((NI64)(((NI64)(i_2 * (*b_0).cols_0)) + j_2)), re_0);
              putQ_8_I2kr6wk1_con0ljxz8((&result_7.im_0), ((NI64)(((NI64)(i_2 * (*b_0).cols_0)) + j_2)), im_0);
              j_2 = ((NI64)(j_2 + IL64(1)));}
            if (!(j_2 < (*b_0).cols_0)) break;}}
        ;
        XC2QXB4Qlx_3: ;
        i_2 = ((NI64)(i_2 + IL64(1)));}
      if (!(i_2 < (*a_2).rows_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  return result_7;}
Table_0_dectcgkg81 turnedOver_0_dectcgkg81(Table_0_dectcgkg81* a_3){
  Table_0_dectcgkg81 result_8;
  eQwasmovedQ_SX54ableX2e0X2edectcgkg81_0_dectcgkg81((&result_8));
  result_8 = newTable_0_dectcgkg81((*a_3).cols_0, (*a_3).rows_0);
  NI64 i_3 = IL64(0);
  if  (i_3 < (*a_3).rows_0) {
    while  (NIM_TRUE) {
      {
        NI64 j_3 = IL64(0);
        if  (j_3 < (*a_3).cols_0) {
          while  (NIM_TRUE) {
            {
              NF64* X60Qx_19 = getQ_8_Icpmxdm_ans73xenm((&(*a_3).re_0), ((NI64)(((NI64)(i_3 * (*a_3).cols_0)) + j_3)));
              putQ_8_I2kr6wk1_con0ljxz8((&result_8.re_0), ((NI64)(((NI64)(j_3 * (*a_3).rows_0)) + i_3)), (*X60Qx_19));
              NF64* X60Qx_20 = getQ_8_Icpmxdm_ans73xenm((&(*a_3).im_0), ((NI64)(((NI64)(i_3 * (*a_3).cols_0)) + j_3)));
              putQ_8_I2kr6wk1_con0ljxz8((&result_8.im_0), ((NI64)(((NI64)(j_3 * (*a_3).rows_0)) + i_3)), ((NF64)- (*X60Qx_20)));
              j_3 = ((NI64)(j_3 + IL64(1)));}
            if (!(j_3 < (*a_3).cols_0)) break;}}
        ;
        XC2QXB4Qlx_3: ;
        i_3 = ((NI64)(i_3 + IL64(1)));}
      if (!(i_3 < (*a_3).rows_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  return result_8;}
NF64 norm_0_dectcgkg81(Table_0_dectcgkg81* a_4){
  NF64 result_9;
  result_9 = 0.0;
  NI64 j_4 = IL64(0);
  if  (j_4 < (*a_4).cols_0) {
    while  (NIM_TRUE) {
      {
        NF64 total_0 = 0.0;
        NI64 i_4 = IL64(0);
        if  (i_4 < (*a_4).rows_0) {
          while  (NIM_TRUE) {
            {
              NF64* X60Qx_21 = getQ_8_Icpmxdm_ans73xenm((&(*a_4).re_0), ((NI64)(((NI64)(i_4 * (*a_4).cols_0)) + j_4)));
              NF64 X60Qx_22 = size_0_dectcgkg81((*X60Qx_21));
              NF64* X60Qx_23 = getQ_8_Icpmxdm_ans73xenm((&(*a_4).im_0), ((NI64)(((NI64)(i_4 * (*a_4).cols_0)) + j_4)));
              NF64 X60Qx_24 = size_0_dectcgkg81((*X60Qx_23));
              total_0 = ((NF64)(((NF64)(total_0 + X60Qx_22)) + X60Qx_24));
              i_4 = ((NI64)(i_4 + IL64(1)));}
            if (!(i_4 < (*a_4).rows_0)) break;}}
        ;
        XC2QXB4Qlx_3: ;
        {
          if  (result_9 < total_0) {
            {
              goto X60QL_26;}}
          ;
          {
            NB8 X60Qx_27 = isNaN_0_ref3e1grm1(total_0);
            if  ((!X60Qx_27)) {
              {
                goto X60QL_25;}}
            ;}
          X60QL_26: ;
          result_9 = total_0;}
        X60QL_25: ;
        j_4 = ((NI64)(j_4 + IL64(1)));}
      if (!(j_4 < (*a_4).cols_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  return result_9;}
NF64 apart_0_dectcgkg81(Table_0_dectcgkg81* a_5, Table_0_dectcgkg81* b_1){
  NF64 result_10;
  Table_0_dectcgkg81 d_0 = eQdupQ_SX54ableX2e0X2edectcgkg81_0_dectcgkg81((&(*a_5)));
  NI64 k_5 = IL64(0);
  NI64 X60Qx_28 = len_3_I9o6asf_ans73xenm(d_0.re_0);
  if  (k_5 < X60Qx_28) {
    while  (NIM_TRUE) {
      {
        NF64* X60Qx_29 = getQ_8_IcpmxdmX60Qbody_0_dectcgkg81((&d_0.re_0), k_5);
        NF64* X60Qx_30 = getQ_8_Icpmxdm_ans73xenm((&(*b_1).re_0), k_5);
        putQ_8_I2kr6wk1X60Qbody_0_dectcgkg81((&d_0.re_0), k_5, ((NF64)((*X60Qx_29) - (*X60Qx_30))));
        NF64* X60Qx_31 = getQ_8_Icpmxdm_ans73xenm((&d_0.im_0), k_5);
        NF64* X60Qx_32 = getQ_8_Icpmxdm_ans73xenm((&(*b_1).im_0), k_5);
        putQ_8_I2kr6wk1_con0ljxz8((&d_0.im_0), k_5, ((NF64)((*X60Qx_31) - (*X60Qx_32))));
        k_5 = ((NI64)(k_5 + IL64(1)));}
      X60Qx_28 = len_3_I9o6asf_ans73xenm(d_0.re_0);
      if (!(k_5 < X60Qx_28)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  result_10 = norm_0_dectcgkg81((&d_0));
  eQdestroyQ_SX54ableX2e0X2edectcgkg81_0_dectcgkg81((&d_0));
  return result_10;}
NF64 largest_0_dectcgkg81(Table_0_dectcgkg81* a_6, Table_0_dectcgkg81* b_2){
  NF64 result_12;
  result_12 = 0.0;
  NI64 k_6 = IL64(0);
  NI64 X60Qx_33 = len_3_I9o6asf_ans73xenm((*a_6).re_0);
  if  (k_6 < X60Qx_33) {
    while  (NIM_TRUE) {
      {
        NF64* X60Qx_34 = getQ_8_IcpmxdmX60Qbody_0_dectcgkg81((&(*a_6).re_0), k_6);
        NF64* X60Qx_35 = getQ_8_Icpmxdm_ans73xenm((&(*b_2).re_0), k_6);
        NF64 X60Qx_36 = size_0_dectcgkg81(((NF64)((*X60Qx_34) - (*X60Qx_35))));
        NF64* X60Qx_37 = getQ_8_Icpmxdm_ans73xenm((&(*a_6).im_0), k_6);
        NF64* X60Qx_38 = getQ_8_Icpmxdm_ans73xenm((&(*b_2).im_0), k_6);
        NF64 X60Qx_39 = size_0_dectcgkg81(((NF64)((*X60Qx_37) - (*X60Qx_38))));
        NF64 d_1 = ((NF64)(X60Qx_36 + X60Qx_39));
        {
          if  (result_12 < d_1) {
            {
              goto X60QL_41;}}
          ;
          {
            NB8 X60Qx_42 = isNaN_0_ref3e1grm1(d_1);
            if  ((!X60Qx_42)) {
              {
                goto X60QL_40;}}
            ;}
          X60QL_41: ;
          result_12 = d_1;}
        X60QL_40: ;
        k_6 = ((NI64)(k_6 + IL64(1)));}
      X60Qx_33 = len_3_I9o6asf_ans73xenm((*a_6).re_0);
      if (!(k_6 < X60Qx_33)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  return result_12;}
NF64 fromOne_0_dectcgkg81(Table_0_dectcgkg81* v_0){
  NF64 result_13;
  Table_0_dectcgkg81 X60Qx_43 = turnedOver_0_dectcgkg81((&(*v_0)));
  Table_0_dectcgkg81 got_4 = product_0_dectcgkg81((&X60Qx_43), (&(*v_0)));
  NI64 k_7 = IL64(0);
  if  (k_7 < got_4.rows_0) {
    while  (NIM_TRUE) {
      {
        NF64* X60Qx_44 = getQ_8_Icpmxdm_ans73xenm((&got_4.re_0), ((NI64)(((NI64)(k_7 * got_4.cols_0)) + k_7)));
        putQ_8_I2kr6wk1_con0ljxz8((&got_4.re_0), ((NI64)(((NI64)(k_7 * got_4.cols_0)) + k_7)), ((NF64)((*X60Qx_44) - 1.0)));
        k_7 = ((NI64)(k_7 + IL64(1)));}
      if (!(k_7 < got_4.rows_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  result_13 = norm_0_dectcgkg81((&got_4));
  eQdestroyQ_SX54ableX2e0X2edectcgkg81_0_dectcgkg81((&got_4));
  eQdestroyQ_SX54ableX2e0X2edectcgkg81_0_dectcgkg81((&X60Qx_43));
  return result_13;}
Table_0_dectcgkg81 oneColumn_0_dectcgkg81(Table_0_dectcgkg81* a_7, NI64 j_0){
  Table_0_dectcgkg81 result_14;
  eQwasmovedQ_SX54ableX2e0X2edectcgkg81_0_dectcgkg81((&result_14));
  result_14 = newTable_0_dectcgkg81((*a_7).rows_0, IL64(1));
  NI64 i_5 = IL64(0);
  if  (i_5 < (*a_7).rows_0) {
    while  (NIM_TRUE) {
      {
        NF64* X60Qx_45 = getQ_8_Icpmxdm_ans73xenm((&(*a_7).re_0), ((NI64)(((NI64)(i_5 * (*a_7).cols_0)) + j_0)));
        putQ_8_I2kr6wk1_con0ljxz8((&result_14.re_0), i_5, (*X60Qx_45));
        NF64* X60Qx_46 = getQ_8_Icpmxdm_ans73xenm((&(*a_7).im_0), ((NI64)(((NI64)(i_5 * (*a_7).cols_0)) + j_0)));
        putQ_8_I2kr6wk1_con0ljxz8((&result_14.im_0), i_5, (*X60Qx_46));
        i_5 = ((NI64)(i_5 + IL64(1)));}
      if (!(i_5 < (*a_7).rows_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  return result_14;}
Table_0_dectcgkg81 columns_0_dectcgkg81(Table_0_dectcgkg81* a_8, NI64 first_0){
  Table_0_dectcgkg81 result_15;
  {
    {
      {
        seq_0_Izimvvd1_ans73xenm* sX60Qh_72 = (&(*(&result_15)).re_0);
        {
          (*sX60Qh_72).len_0 = IL64(0);
          (*sX60Qh_72).data_0 = NIM_NIL;
          returnLabelX60Qh_73: ;}}
      {
        seq_0_Izimvvd1_ans73xenm* sX60Qh_74 = (&(*(&result_15)).im_0);
        {
          (*sX60Qh_74).len_0 = IL64(0);
          (*sX60Qh_74).data_0 = NIM_NIL;
          returnLabelX60Qh_75: ;}}
      returnLabelX60Qh_71: ;}}
  result_15 = newTable_0_dectcgkg81((*a_8).rows_0, first_0);
  NI64 i_6 = IL64(0);
  if  (i_6 < (*a_8).rows_0) {
    while  (NIM_TRUE) {
      {
        NI64 j_5 = IL64(0);
        if  (j_5 < first_0) {
          while  (NIM_TRUE) {
            {
              NF64* X60Qx_47;
              {
                seq_0_Izimvvd1_ans73xenm* sX60Qh_76 = (&(*a_8).re_0);
                NI64 iX60Qh_77 = ((NI64)(((NI64)(i_6 * (*a_8).cols_0)) + j_5));
                {
                  if  ((!(iX60Qh_77 < (*sX60Qh_76).len_0))) {
                    panic_0_sysvq0asl((string_0_sysvq0asl){
                      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
                    );}
                  ;
                  if  ((!(IL64(0) <= iX60Qh_77))) {
                    panic_0_sysvq0asl((string_0_sysvq0asl){
                      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
                    );}
                  ;
                  {
                    {
                      X60Qx_47 = (&(*(&(*sX60Qh_76))).data_0[iX60Qh_77]);
                      returnLabelX60Qh_83: ;}}
                  returnLabelX60Qh_79: ;}}
              {
                seq_0_Izimvvd1_ans73xenm* sX60Qh_84 = (&result_15.re_0);
                NI64 iX60Qh_85 = ((NI64)(((NI64)(i_6 * first_0)) + j_5));
                NF64 elemX60Qh_86 = (*X60Qx_47);
                {
                  if  ((!(iX60Qh_85 < (*sX60Qh_84).len_0))) {
                    panic_0_sysvq0asl((string_0_sysvq0asl){
                      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I254376287442003950_bufycwoyy1)}
                    );}
                  ;
                  if  ((!(IL64(0) <= iX60Qh_85))) {
                    panic_0_sysvq0asl((string_0_sysvq0asl){
                      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I5800680306735620323_bufycwoyy1)}
                    );}
                  ;
                  {
                    {
                      (*sX60Qh_84).data_0[iX60Qh_85] = elemX60Qh_86;
                      returnLabelX60Qh_91: ;}}
                  returnLabelX60Qh_87: ;}}
              NF64* X60Qx_48;
              {
                seq_0_Izimvvd1_ans73xenm* sX60Qh_92 = (&(*a_8).im_0);
                NI64 iX60Qh_93 = ((NI64)(((NI64)(i_6 * (*a_8).cols_0)) + j_5));
                {
                  if  ((!(iX60Qh_93 < (*sX60Qh_92).len_0))) {
                    panic_0_sysvq0asl((string_0_sysvq0asl){
                      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
                    );}
                  ;
                  if  ((!(IL64(0) <= iX60Qh_93))) {
                    panic_0_sysvq0asl((string_0_sysvq0asl){
                      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
                    );}
                  ;
                  {
                    {
                      X60Qx_48 = (&(*(&(*sX60Qh_92))).data_0[iX60Qh_93]);
                      returnLabelX60Qh_99: ;}}
                  returnLabelX60Qh_95: ;}}
              {
                seq_0_Izimvvd1_ans73xenm* sX60Qh_100 = (&result_15.im_0);
                NI64 iX60Qh_101 = ((NI64)(((NI64)(i_6 * first_0)) + j_5));
                NF64 elemX60Qh_102 = (*X60Qx_48);
                {
                  if  ((!(iX60Qh_101 < (*sX60Qh_100).len_0))) {
                    panic_0_sysvq0asl((string_0_sysvq0asl){
                      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I254376287442003950_bufycwoyy1)}
                    );}
                  ;
                  if  ((!(IL64(0) <= iX60Qh_101))) {
                    panic_0_sysvq0asl((string_0_sysvq0asl){
                      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I5800680306735620323_bufycwoyy1)}
                    );}
                  ;
                  {
                    {
                      (*sX60Qh_100).data_0[iX60Qh_101] = elemX60Qh_102;
                      returnLabelX60Qh_107: ;}}
                  returnLabelX60Qh_103: ;}}
              j_5 = ((NI64)(j_5 + IL64(1)));}
            if (!(j_5 < first_0)) break;}}
        ;
        XC2QXB4Qlx_3: ;
        i_6 = ((NI64)(i_6 + IL64(1)));}
      if (!(i_6 < (*a_8).rows_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  return result_15;}
Table_0_dectcgkg81 rowsOf_0_dectcgkg81(Table_0_dectcgkg81* a_9, NI64 first_1){
  Table_0_dectcgkg81 result_16;
  {
    {
      {
        seq_0_Izimvvd1_ans73xenm* sX60Qh_110 = (&(*(&result_16)).re_0);
        {
          (*sX60Qh_110).len_0 = IL64(0);
          (*sX60Qh_110).data_0 = NIM_NIL;
          returnLabelX60Qh_111: ;}}
      {
        seq_0_Izimvvd1_ans73xenm* sX60Qh_112 = (&(*(&result_16)).im_0);
        {
          (*sX60Qh_112).len_0 = IL64(0);
          (*sX60Qh_112).data_0 = NIM_NIL;
          returnLabelX60Qh_113: ;}}
      returnLabelX60Qh_109: ;}}
  result_16 = newTable_0_dectcgkg81(first_1, (*a_9).cols_0);
  NI64 k_8 = IL64(0);
  if  (k_8 < ((NI64)(first_1 * (*a_9).cols_0))) {
    while  (NIM_TRUE) {
      {
        NF64* X60Qx_49;
        {
          seq_0_Izimvvd1_ans73xenm* sX60Qh_114 = (&(*a_9).re_0);
          {
            if  ((!(k_8 < (*sX60Qh_114).len_0))) {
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
                X60Qx_49 = (&(*(&(*sX60Qh_114))).data_0[k_8]);
                returnLabelX60Qh_121: ;}}
            returnLabelX60Qh_117: ;}}
        {
          seq_0_Izimvvd1_ans73xenm* sX60Qh_122 = (&result_16.re_0);
          NF64 elemX60Qh_124 = (*X60Qx_49);
          {
            if  ((!(k_8 < (*sX60Qh_122).len_0))) {
              panic_0_sysvq0asl((string_0_sysvq0asl){
                .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I254376287442003950_bufycwoyy1)}
              );}
            ;
            if  ((!(IL64(0) <= k_8))) {
              panic_0_sysvq0asl((string_0_sysvq0asl){
                .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I5800680306735620323_bufycwoyy1)}
              );}
            ;
            {
              {
                (*sX60Qh_122).data_0[k_8] = elemX60Qh_124;
                returnLabelX60Qh_129: ;}}
            returnLabelX60Qh_125: ;}}
        NF64* X60Qx_50;
        {
          seq_0_Izimvvd1_ans73xenm* sX60Qh_130 = (&(*a_9).im_0);
          {
            if  ((!(k_8 < (*sX60Qh_130).len_0))) {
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
                X60Qx_50 = (&(*(&(*sX60Qh_130))).data_0[k_8]);
                returnLabelX60Qh_137: ;}}
            returnLabelX60Qh_133: ;}}
        {
          seq_0_Izimvvd1_ans73xenm* sX60Qh_138 = (&result_16.im_0);
          NF64 elemX60Qh_140 = (*X60Qx_50);
          {
            if  ((!(k_8 < (*sX60Qh_138).len_0))) {
              panic_0_sysvq0asl((string_0_sysvq0asl){
                .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I254376287442003950_bufycwoyy1)}
              );}
            ;
            if  ((!(IL64(0) <= k_8))) {
              panic_0_sysvq0asl((string_0_sysvq0asl){
                .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I5800680306735620323_bufycwoyy1)}
              );}
            ;
            {
              {
                (*sX60Qh_138).data_0[k_8] = elemX60Qh_140;
                returnLabelX60Qh_145: ;}}
            returnLabelX60Qh_141: ;}}
        k_8 = ((NI64)(k_8 + IL64(1)));}
      if (!(k_8 < ((NI64)(first_1 * (*a_9).cols_0)))) break;}}
  ;
  XC2QXB4Qlx_1: ;
  return result_16;}
Table_0_dectcgkg81 times_0_dectcgkg81(Table_0_dectcgkg81* a_10, Table_0_dectcgkg81* values_0){
  Table_0_dectcgkg81 result_17;
  eQwasmovedQ_SX54ableX2e0X2edectcgkg81_0_dectcgkg81((&result_17));
  result_17 = eQdupQ_SX54ableX2e0X2edectcgkg81_0_dectcgkg81((&(*a_10)));
  NI64 i_7 = IL64(0);
  if  (i_7 < (*a_10).rows_0) {
    while  (NIM_TRUE) {
      {
        NI64 j_6 = IL64(0);
        if  (j_6 < (*a_10).cols_0) {
          while  (NIM_TRUE) {
            {
              NI64 k_9 = ((NI64)(((NI64)(i_7 * (*a_10).cols_0)) + j_6));
              NF64* X60Qx_51 = getQ_8_Icpmxdm_ans73xenm((&(*a_10).re_0), k_9);
              NF64* X60Qx_52 = getQ_8_Icpmxdm_ans73xenm((&(*values_0).re_0), j_6);
              NF64* X60Qx_53 = getQ_8_Icpmxdm_ans73xenm((&(*a_10).im_0), k_9);
              NF64* X60Qx_54 = getQ_8_Icpmxdm_ans73xenm((&(*values_0).im_0), j_6);
              putQ_8_I2kr6wk1_con0ljxz8((&result_17.re_0), k_9, ((NF64)(((NF64)((*X60Qx_51) * (*X60Qx_52))) - ((NF64)((*X60Qx_53) * (*X60Qx_54))))));
              NF64* X60Qx_55 = getQ_8_Icpmxdm_ans73xenm((&(*a_10).re_0), k_9);
              NF64* X60Qx_56 = getQ_8_Icpmxdm_ans73xenm((&(*values_0).im_0), j_6);
              NF64* X60Qx_57 = getQ_8_Icpmxdm_ans73xenm((&(*a_10).im_0), k_9);
              NF64* X60Qx_58 = getQ_8_Icpmxdm_ans73xenm((&(*values_0).re_0), j_6);
              putQ_8_I2kr6wk1_con0ljxz8((&result_17.im_0), k_9, ((NF64)(((NF64)((*X60Qx_55) * (*X60Qx_56))) + ((NF64)((*X60Qx_57) * (*X60Qx_58))))));
              j_6 = ((NI64)(j_6 + IL64(1)));}
            if (!(j_6 < (*a_10).cols_0)) break;}}
        ;
        XC2QXB4Qlx_3: ;
        i_7 = ((NI64)(i_7 + IL64(1)));}
      if (!(i_7 < (*a_10).rows_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  return result_17;}
Table_0_dectcgkg81 scaled_0_dectcgkg81(Table_0_dectcgkg81* a_11, NI64 k_1){
  Table_0_dectcgkg81 result_18;
  eQwasmovedQ_SX54ableX2e0X2edectcgkg81_0_dectcgkg81((&result_18));
  result_18 = eQdupQ_SX54ableX2e0X2edectcgkg81_0_dectcgkg81((&(*a_11)));
  NI64 j_7 = IL64(0);
  NI64 X60Qx_59 = len_3_I9o6asf_ans73xenm((*a_11).re_0);
  if  (j_7 < X60Qx_59) {
    while  (NIM_TRUE) {
      {
        NF64* X60Qx_60 = getQ_8_IcpmxdmX60Qbody_0_dectcgkg81((&(*a_11).re_0), j_7);
        NF64 X60Qx_61 = scale2_0_ref3e1grm1((*X60Qx_60), k_1);
        putQ_8_I2kr6wk1X60Qbody_0_dectcgkg81((&result_18.re_0), j_7, X60Qx_61);
        NF64* X60Qx_62 = getQ_8_Icpmxdm_ans73xenm((&(*a_11).im_0), j_7);
        NF64 X60Qx_63 = scale2_0_ref3e1grm1((*X60Qx_62), k_1);
        putQ_8_I2kr6wk1_con0ljxz8((&result_18.im_0), j_7, X60Qx_63);
        j_7 = ((NI64)(j_7 + IL64(1)));}
      X60Qx_59 = len_3_I9o6asf_ans73xenm((*a_11).re_0);
      if (!(j_7 < X60Qx_59)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  return result_18;}
NI64 powerNear_0_dectcgkg81(Table_0_dectcgkg81* a_12){
  NI64 result_19;
  NF64 top_0 = 0.0;
  openArray_0_I8jqt5c1_ask5c81m5 X60Qx_64 = toOpenArray_1_I4quhor1_ask8eew22((&(*a_12).re_0));
  {
    NI64 X60Qii_0 = IL64(0);
    NI64 X60Qii_1 = len_6_Ikw51oq1_ask5c81m5(X60Qx_64);
    if  (X60Qii_0 < X60Qii_1) {
      while  (NIM_TRUE) {
        {
          NF64* X60Qii_2 = getQ_11_In0lw1jX60Qbody_0_dectcgkg81(X60Qx_64, X60Qii_0);
          {
            NF64 X60Qii_4 = size_0_dectcgkg81((*X60Qii_2));
            if  (top_0 < X60Qii_4) {
              {
                top_0 = size_0_dectcgkg81((*X60Qii_2));}}
            ;}
          X60Qii_0 = ((NI64)(X60Qii_0 + IL64(1)));}
        X60Qii_1 = len_6_Ikw51oq1_ask5c81m5(X60Qx_64);
        if (!(X60Qii_0 < X60Qii_1)) break;}}
    ;
    X60Qii_3: ;}
  XC2QXB4Qlx_1: ;
  openArray_0_I8jqt5c1_ask5c81m5 X60Qx_66 = toOpenArray_1_I4quhor1_ask8eew22((&(*a_12).im_0));
  {
    NI64 X60Qii_5 = IL64(0);
    NI64 X60Qii_6 = len_6_Ikw51oq1_ask5c81m5(X60Qx_66);
    if  (X60Qii_5 < X60Qii_6) {
      while  (NIM_TRUE) {
        {
          NF64* X60Qii_7 = getQ_11_In0lw1jX60Qbody_0_dectcgkg81(X60Qx_66, X60Qii_5);
          {
            NF64 X60Qii_9 = size_0_dectcgkg81((*X60Qii_7));
            if  (top_0 < X60Qii_9) {
              {
                top_0 = size_0_dectcgkg81((*X60Qii_7));}}
            ;}
          X60Qii_5 = ((NI64)(X60Qii_5 + IL64(1)));}
        X60Qii_6 = len_6_Ikw51oq1_ask5c81m5(X60Qx_66);
        if (!(X60Qii_5 < X60Qii_6)) break;}}
    ;
    X60Qii_8: ;}
  XC2QXB4Qlx_3: ;
  result_19 = IL64(0);
  if  (top_0 == 0.0) {
    {
      return result_19;}}
  ;
  if  (2.0 <= top_0) {
    while  (NIM_TRUE) {
      {
        top_0 = ((NF64)(top_0 / 2.0));
        result_19 = ((NI64)(result_19 - IL64(1)));}
      if (!(2.0 <= top_0)) break;}}
  ;
  XC2QXB4Qlx_5: ;
  if  (top_0 < 1.0) {
    while  (NIM_TRUE) {
      {
        top_0 = ((NF64)(top_0 * 2.0));
        result_19 = ((NI64)(result_19 + IL64(1)));}
      if (!(top_0 < 1.0)) break;}}
  ;
  XC2QXB4Qlx_7: ;
  if  ((!(((NI64)(result_19 % IL64(2))) == IL64(0)))) {
    {
      result_19 = ((NI64)(result_19 + IL64(1)));}}
  ;
  return result_19;}
Table_0_dectcgkg81 lowerHalf_0_dectcgkg81(Table_0_dectcgkg81* a_13){
  Table_0_dectcgkg81 result_21;
  eQwasmovedQ_SX54ableX2e0X2edectcgkg81_0_dectcgkg81((&result_21));
  result_21 = eQdupQ_SX54ableX2e0X2edectcgkg81_0_dectcgkg81((&(*a_13)));
  NI64 i_8 = IL64(0);
  if  (i_8 < (*a_13).rows_0) {
    while  (NIM_TRUE) {
      {
        putQ_8_I2kr6wk1_con0ljxz8((&result_21.im_0), ((NI64)(((NI64)(i_8 * (*a_13).cols_0)) + i_8)), 0.0);
        NI64 j_8 = ((NI64)(i_8 + IL64(1)));
        if  (j_8 < (*a_13).cols_0) {
          while  (NIM_TRUE) {
            {
              NF64* X60Qx_68 = getQ_8_Icpmxdm_ans73xenm((&(*a_13).re_0), ((NI64)(((NI64)(j_8 * (*a_13).cols_0)) + i_8)));
              putQ_8_I2kr6wk1_con0ljxz8((&result_21.re_0), ((NI64)(((NI64)(i_8 * (*a_13).cols_0)) + j_8)), (*X60Qx_68));
              NF64* X60Qx_69 = getQ_8_Icpmxdm_ans73xenm((&(*a_13).im_0), ((NI64)(((NI64)(j_8 * (*a_13).cols_0)) + i_8)));
              putQ_8_I2kr6wk1_con0ljxz8((&result_21.im_0), ((NI64)(((NI64)(i_8 * (*a_13).cols_0)) + j_8)), ((NF64)- (*X60Qx_69)));
              j_8 = ((NI64)(j_8 + IL64(1)));}
            if (!(j_8 < (*a_13).cols_0)) break;}}
        ;
        XC2QXB4Qlx_3: ;
        i_8 = ((NI64)(i_8 + IL64(1)));}
      if (!(i_8 < (*a_13).rows_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  return result_21;}
NB8 allFinite_0_dectcgkg81(RefArray_0_ref3e1grm1* a_14){
  NB8 result_22;
  result_22 = NIM_TRUE;
  openArray_0_I8jqt5c1_ask5c81m5 X60Qx_70 = toOpenArray_1_I4quhor1_ask8eew22((&(*a_14).f_0));
  {
    NI64 X60Qii_10 = IL64(0);
    NI64 X60Qii_11 = len_6_Ikw51oq1_ask5c81m5(X60Qx_70);
    if  (X60Qii_10 < X60Qii_11) {
      while  (NIM_TRUE) {
        {
          NF64* X60Qii_12 = getQ_11_In0lw1jX60Qbody_0_dectcgkg81(X60Qx_70, X60Qii_10);
          {
            if  ((!(((NF64)((*X60Qii_12) - (*X60Qii_12))) == 0.0))) {
              {
                result_22 = NIM_FALSE;
                return result_22;}}
            ;}
          X60Qii_10 = ((NI64)(X60Qii_10 + IL64(1)));}
        X60Qii_11 = len_6_Ikw51oq1_ask5c81m5(X60Qx_70);
        if (!(X60Qii_10 < X60Qii_11)) break;}}
    ;
    X60Qii_13: ;}
  XC2QXB4Qlx_1: ;
  return result_22;}
NF64 roundings_0_dectcgkg81(NF64 distance_0, NF64 about_0, NI64 n_0, NF64 eps_0){
  NF64 result_23;
  {
    if  ((!(distance_0 == 0.0))) {
      {
        goto X60QL_72;}}
    ;
    result_23 = 0.0;}
  goto X60QL_71;
  X60QL_72: ;
  {
    if  (about_0 == 0.0) {
      {
        goto X60QL_74;}}
    ;
    {
      NB8 X60Qx_75 = isNaN_0_ref3e1grm1(distance_0);
      if  ((!X60Qx_75)) {
        {
          goto X60QL_73;}}
      ;}
    X60QL_74: ;
    result_23 = 1e+300;}
  goto X60QL_71;
  X60QL_73: ;
  {
    result_23 = ((NF64)(distance_0 / ((NF64)(((NF64)(about_0 * ((NF64)n_0))) * eps_0))));}
  X60QL_71: ;
  return result_23;}
void raise1_0_dectcgkg81(NF64* a_15, NF64 b_3){
  if  ((*a_15) < b_3) {
    {
      (*a_15) = b_3;}}
  ;}
void wrong_0_dectcgkg81(Finding_0_dectcgkg81* f_0, string_0_sysvq0asl what_0){
  (*f_0).ok_0 = NIM_FALSE;
  openArray_0_Ig73pnk_alg6wab0a X60Qx_76 = toOpenArray_1_I6b60gk1_con0ljxz8((&(*f_0).problems_0));
  {
    NI64 X60Qii_14 = IL64(0);
    NI64 X60Qii_15 = len_6_Igv2wyu1_con0ljxz8(X60Qx_76);
    if  (X60Qii_14 < X60Qii_15) {
      while  (NIM_TRUE) {
        {
          string_0_sysvq0asl* X60Qii_16 = getQ_11_IggvztrX60Qbody_0_dectcgkg81(X60Qx_76, X60Qii_14);
          {
            NB8 X60Qii_18 = eqQ_21_sysvq0asl((*X60Qii_16), what_0);
            if  (X60Qii_18) {
              {
                return;}}
            ;}
          X60Qii_14 = ((NI64)(X60Qii_14 + IL64(1)));}
        X60Qii_15 = len_6_Igv2wyu1_con0ljxz8(X60Qx_76);
        if (!(X60Qii_14 < X60Qii_15)) break;}}
    ;
    X60Qii_17: ;}
  XC2QXB4Qlx_1: ;
  string_0_sysvq0asl X60Qxc_13 = nimStrDup(what_0);
  add_0_Ig6072n_cmdqs323n1((&(*f_0).problems_0), X60Qxc_13);}
RefArray_0_ref3e1grm1 partOf_0_dectcgkg81(seq_0_I0tuylb_ans73xenm got_0, string_0_sysvq0asl name_1){
  RefArray_0_ref3e1grm1 result_25;
  eQwasmovedQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&result_25));
  seq_0_Iotb7mc_alg6wab0a X60Qx_78 = newSeqUninit_0_I7whkjh1X60Qbody_0_dectcgkg81(IL64(0));
  seq_0_Izimvvd1_ans73xenm X60Qx_79 = newSeqUninit_0_I02czk9X60Qbody_0_dectcgkg81(IL64(0));
  seq_0_Iotb7mc_alg6wab0a X60Qx_80 = newSeqUninit_0_I7whkjh1X60Qbody_0_dectcgkg81(IL64(0));
  seq_0_Ijmiee61_con0ljxz8 X60Qx_81 = newSeqUninit_0_Igtmzv6X60Qbody_0_dectcgkg81(IL64(0));
  seq_0_Iotb7mc_alg6wab0a X60Qtmp_10 = X60Qx_78;
  seq_0_Izimvvd1_ans73xenm X60Qtmp_11 = X60Qx_79;
  seq_0_Iotb7mc_alg6wab0a X60Qtmp_12 = X60Qx_80;
  seq_0_Ijmiee61_con0ljxz8 X60Qtmp_13 = X60Qx_81;
  result_25 = (RefArray_0_ref3e1grm1){
    .dtype_0 = (string_0_sysvq0asl){
      .bytes_0 = 0ull, .more_0 = NIM_NIL}
    , .shape_0 = X60Qtmp_10, .f_0 = X60Qtmp_11, .i_0 = X60Qtmp_12, .u_0 = X60Qtmp_13}
  ;
  openArray_0_I3bzrjr1_ans73xenm X60Qx_82 = toOpenArray_1_I66pqs6_ans73xenm((&got_0));
  {
    NI64 X60Qii_19 = IL64(0);
    NI64 X60Qii_20 = len_6_Iix9xc91_ans73xenm(X60Qx_82);
    if  (X60Qii_19 < X60Qii_20) {
      while  (NIM_TRUE) {
        {
          RefArg_0_ref3e1grm1* X60Qii_21 = getQ_11_I668hfhX60Qbody_0_dectcgkg81(X60Qx_82, X60Qii_19);
          {
            NB8 X60Qii_23 = eqQ_21_sysvq0asl((*X60Qii_21).name_0, name_1);
            if  (X60Qii_23) {
              {
                eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&result_25));
                result_25 = eQdupQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&(*X60Qii_21).arr_0));}}
            ;}
          X60Qii_19 = ((NI64)(X60Qii_19 + IL64(1)));}
        X60Qii_20 = len_6_Iix9xc91_ans73xenm(X60Qx_82);
        if (!(X60Qii_19 < X60Qii_20)) break;}}
    ;
    X60Qii_22: ;}
  XC2QXB4Qlx_1: ;
  return result_25;}
NB8 inOrder_0_dectcgkg81(Table_0_dectcgkg81* values_1, NB8 upwards_0, NB8 fromZero_0){
  NB8 result_27;
  result_27 = NIM_TRUE;
  NI64 k_10 = IL64(0);
  if  (k_10 < (*values_1).cols_0) {
    while  (NIM_TRUE) {
      {
        {
          if  ((!fromZero_0)) {
            {
              goto X60QL_84;}}
          ;
          {
            NF64* X60Qx_85 = getQ_8_Icpmxdm_ans73xenm((&(*values_1).re_0), k_10);
            if  (0.0 <= (*X60Qx_85)) {
              {
                goto X60QL_84;}}
            ;}
          result_27 = NIM_FALSE;
          return result_27;}
        X60QL_84: ;
        if  (IL64(0) < k_10) {
          {
            {
              if  ((!upwards_0)) {
                {
                  goto X60QL_86;}}
              ;
              {
                NF64* X60Qx_87 = getQ_8_Icpmxdm_ans73xenm((&(*values_1).re_0), ((NI64)(k_10 - IL64(1))));
                NF64* X60Qx_88 = getQ_8_Icpmxdm_ans73xenm((&(*values_1).re_0), k_10);
                if  ((*X60Qx_87) <= (*X60Qx_88)) {
                  {
                    goto X60QL_86;}}
                ;}
              result_27 = NIM_FALSE;
              return result_27;}
            X60QL_86: ;
            {
              if  (upwards_0) {
                {
                  goto X60QL_89;}}
              ;
              {
                NF64* X60Qx_90 = getQ_8_Icpmxdm_ans73xenm((&(*values_1).re_0), k_10);
                NF64* X60Qx_91 = getQ_8_Icpmxdm_ans73xenm((&(*values_1).re_0), ((NI64)(k_10 - IL64(1))));
                if  ((*X60Qx_90) <= (*X60Qx_91)) {
                  {
                    goto X60QL_89;}}
                ;}
              result_27 = NIM_FALSE;
              return result_27;}
            X60QL_89: ;}}
        ;
        k_10 = ((NI64)(k_10 + IL64(1)));}
      if (!(k_10 < (*values_1).cols_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  return result_27;}
NB8 isTriangle_0_dectcgkg81(Table_0_dectcgkg81* a_16, NB8 upper_0){
  NB8 result_28;
  result_28 = NIM_TRUE;
  NI64 i_9 = IL64(0);
  if  (i_9 < (*a_16).rows_0) {
    while  (NIM_TRUE) {
      {
        NI64 j_9 = IL64(0);
        if  (j_9 < (*a_16).cols_0) {
          while  (NIM_TRUE) {
            {
              NB8 X60Qx_92;
              if  (upper_0) {
                {
                  X60Qx_92 = (j_9 < i_9);}}
              else {
                {
                  X60Qx_92 = (i_9 < j_9);}}
              ;
              NB8 other_0 = X60Qx_92;
              {
                if  ((!other_0)) {
                  {
                    goto X60QL_93;}}
                ;
                {
                  NF64* X60Qx_95 = getQ_8_Icpmxdm_ans73xenm((&(*a_16).re_0), ((NI64)(((NI64)(i_9 * (*a_16).cols_0)) + j_9)));
                  if  ((!((*X60Qx_95) == 0.0))) {
                    {
                      goto X60QL_94;}}
                  ;}
                {
                  NF64* X60Qx_96 = getQ_8_Icpmxdm_ans73xenm((&(*a_16).im_0), ((NI64)(((NI64)(i_9 * (*a_16).cols_0)) + j_9)));
                  if  ((*X60Qx_96) == 0.0) {
                    {
                      goto X60QL_93;}}
                  ;}
                X60QL_94: ;
                result_28 = NIM_FALSE;
                return result_28;}
              X60QL_93: ;
              j_9 = ((NI64)(j_9 + IL64(1)));}
            if (!(j_9 < (*a_16).cols_0)) break;}}
        ;
        XC2QXB4Qlx_3: ;
        i_9 = ((NI64)(i_9 + IL64(1)));}
      if (!(i_9 < (*a_16).rows_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  return result_28;}
NF64 sums_0_dectcgkg81(Table_0_dectcgkg81* a_17, Table_0_dectcgkg81* values_2){
  NF64 result_29;
  result_29 = 0.0;
  Table_0_dectcgkg81 square_0 = product_0_dectcgkg81((&(*a_17)), (&(*a_17)));
  NF64 re_1 = 0.0;
  NF64 im_1 = 0.0;
  NF64 re2_0 = 0.0;
  NF64 im2_0 = 0.0;
  NI64 k_11 = IL64(0);
  if  (k_11 < (*a_17).cols_0) {
    while  (NIM_TRUE) {
      {
        NI64 d_2 = ((NI64)(((NI64)(k_11 * (*a_17).cols_0)) + k_11));
        NF64* X60Qx_97 = getQ_8_Icpmxdm_ans73xenm((&(*values_2).re_0), k_11);
        NF64* X60Qx_98 = getQ_8_Icpmxdm_ans73xenm((&(*a_17).re_0), d_2);
        re_1 = ((NF64)(re_1 + ((NF64)((*X60Qx_97) - (*X60Qx_98)))));
        NF64* X60Qx_99 = getQ_8_Icpmxdm_ans73xenm((&(*values_2).im_0), k_11);
        NF64* X60Qx_100 = getQ_8_Icpmxdm_ans73xenm((&(*a_17).im_0), d_2);
        im_1 = ((NF64)(im_1 + ((NF64)((*X60Qx_99) - (*X60Qx_100)))));
        NF64* X60Qx_101 = getQ_8_Icpmxdm_ans73xenm((&(*values_2).re_0), k_11);
        NF64* X60Qx_102 = getQ_8_Icpmxdm_ans73xenm((&(*values_2).re_0), k_11);
        NF64* X60Qx_103 = getQ_8_Icpmxdm_ans73xenm((&(*values_2).im_0), k_11);
        NF64* X60Qx_104 = getQ_8_Icpmxdm_ans73xenm((&(*values_2).im_0), k_11);
        NF64* X60Qx_105 = getQ_8_Icpmxdm_ans73xenm((&square_0.re_0), d_2);
        re2_0 = ((NF64)(re2_0 + ((NF64)(((NF64)(((NF64)((*X60Qx_101) * (*X60Qx_102))) - ((NF64)((*X60Qx_103) * (*X60Qx_104))))) - (*X60Qx_105)))));
        NF64* X60Qx_106 = getQ_8_Icpmxdm_ans73xenm((&(*values_2).re_0), k_11);
        NF64* X60Qx_107 = getQ_8_Icpmxdm_ans73xenm((&(*values_2).im_0), k_11);
        NF64* X60Qx_108 = getQ_8_Icpmxdm_ans73xenm((&square_0.im_0), d_2);
        im2_0 = ((NF64)(im2_0 + ((NF64)(((NF64)(((NF64)(2.0 * (*X60Qx_106))) * (*X60Qx_107))) - (*X60Qx_108)))));
        k_11 = ((NI64)(k_11 + IL64(1)));}
      if (!(k_11 < (*a_17).cols_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  NF64 about_1 = norm_0_dectcgkg81((&(*a_17)));
  NF64 X60Qx_109 = size_0_dectcgkg81(re_1);
  NF64 X60Qx_110 = size_0_dectcgkg81(im_1);
  result_29 = ((NF64)(X60Qx_109 + X60Qx_110));
  if  (0.0 < about_1) {
    {
      NF64 X60Qx_111 = size_0_dectcgkg81(re2_0);
      NF64 X60Qx_112 = size_0_dectcgkg81(im2_0);
      raise1_0_dectcgkg81((&result_29), ((NF64)(((NF64)(X60Qx_111 + X60Qx_112)) / about_1)));}}
  ;
  eQdestroyQ_SX54ableX2e0X2edectcgkg81_0_dectcgkg81((&square_0));
  return result_29;}
NF64 fromExact_0_dectcgkg81(Table_0_dectcgkg81* values_3, Table_0_dectcgkg81* exact_0, seq_0_Izimvvd1_ans73xenm reach_0, NI64 n_1, NF64 eps_1){
  NF64 result_30;
  result_30 = 0.0;
  seq_0_Iflf8jf1_con0ljxz8 taken_0 = newSeqUninit_0_I5mozxi1X60Qbody_0_dectcgkg81(IL64(0));
  seq_0_Iflf8jf1_con0ljxz8 done_0 = newSeqUninit_0_I5mozxi1X60Qbody_0_dectcgkg81(IL64(0));
  {
    NI64 X60Qlf_15 = IL64(0);
    NI64 X60Qii_24 = X60Qlf_15;
    if  (X60Qii_24 < n_1) {
      while  (NIM_TRUE) {
        {
          {
            add_0_Irnc3p1_dectcgkg81((&taken_0), NIM_FALSE);
            add_0_Irnc3p1_dectcgkg81((&done_0), NIM_FALSE);}
          X60Qii_24 = ((NI64)(X60Qii_24 + IL64(1)));}
        if (!(X60Qii_24 < n_1)) break;}}
    ;
    X60Qii_25: ;}
  XC2QXB4Qlx_1: ;
  {
    NI64 X60Qlf_17 = IL64(0);
    NI64 X60Qii_26 = X60Qlf_17;
    if  (X60Qii_26 < n_1) {
      while  (NIM_TRUE) {
        {
          {
            NI64 X60Qii_28 = IL64(-1);
            {
              NI64 X60Qlf_19 = IL64(0);
              NI64 X60Qii_55 = X60Qlf_19;
              if  (X60Qii_55 < n_1) {
                while  (NIM_TRUE) {
                  {
                    {
                      {
                        NB8* X60Qii_57 = getQ_8_Ist65uy_cpuy20tdr1((&done_0), X60Qii_55);
                        if  ((*X60Qii_57)) {
                          {
                            goto X60Qii_61;}}
                        ;
                        if  (X60Qii_28 < IL64(0)) {
                          {
                            goto X60Qii_60;}}
                        ;
                        {
                          NF64* X60Qii_58 = getQ_8_Icpmxdm_ans73xenm((&reach_0), X60Qii_55);
                          NF64* X60Qii_59 = getQ_8_Icpmxdm_ans73xenm((&reach_0), X60Qii_28);
                          if  ((!((*X60Qii_58) < (*X60Qii_59)))) {
                            {
                              goto X60Qii_61;}}
                          ;}
                        X60Qii_60: ;
                        X60Qii_28 = X60Qii_55;}
                      X60Qii_61: ;}
                    X60Qii_55 = ((NI64)(X60Qii_55 + IL64(1)));}
                  if (!(X60Qii_55 < n_1)) break;}}
              ;
              X60Qii_56: ;}
            X60Qii_35: ;
            putQ_8_Id8qcrh_cpuy20tdr1((&done_0), X60Qii_28, NIM_TRUE);
            NF64* X60Qii_36 = getQ_8_Icpmxdm_ans73xenm((&reach_0), X60Qii_28);
            NF64* X60Qii_37 = getQ_8_Icpmxdm_ans73xenm((&reach_0), X60Qii_28);
            if  ((!(((NF64)((*X60Qii_36) - (*X60Qii_37))) == 0.0))) {
              {
                eQdestroy_1_I7a20g9_con0ljxz8(done_0);
                eQdestroy_1_I7a20g9_con0ljxz8(taken_0);
                return result_30;}}
            ;
            NI64 X60Qii_38 = IL64(-1);
            NF64 X60Qii_39 = 0.0;
            {
              NI64 X60Qlf_21 = IL64(0);
              NI64 X60Qii_62 = X60Qlf_21;
              if  (X60Qii_62 < n_1) {
                while  (NIM_TRUE) {
                  {
                    {
                      NB8* X60Qii_64 = getQ_8_Ist65uy_cpuy20tdr1((&taken_0), X60Qii_62);
                      if  ((!(*X60Qii_64))) {
                        {
                          NF64* X60Qii_65 = getQ_8_Icpmxdm_ans73xenm((&(*values_3).re_0), X60Qii_62);
                          NF64* X60Qii_66 = getQ_8_Icpmxdm_ans73xenm((&(*exact_0).re_0), X60Qii_28);
                          NF64 X60Qii_67 = size_0_dectcgkg81(((NF64)((*X60Qii_65) - (*X60Qii_66))));
                          NF64* X60Qii_68 = getQ_8_Icpmxdm_ans73xenm((&(*values_3).im_0), X60Qii_62);
                          NF64* X60Qii_69 = getQ_8_Icpmxdm_ans73xenm((&(*exact_0).im_0), X60Qii_28);
                          NF64 X60Qii_70 = size_0_dectcgkg81(((NF64)((*X60Qii_68) - (*X60Qii_69))));
                          NF64 X60Qii_71 = ((NF64)(X60Qii_67 + X60Qii_70));
                          if  (X60Qii_38 < IL64(0)) {
                            goto X60Qii_73;}
                          ;
                          X60Qii_72: ;
                          if  ((!(X60Qii_71 < X60Qii_39))) {
                            goto X60Qii_74;}
                          ;
                          X60Qii_73: ;
                          {
                            X60Qii_38 = X60Qii_62;
                            X60Qii_39 = X60Qii_71;}
                          X60Qii_74: ;}}
                      ;}
                    X60Qii_62 = ((NI64)(X60Qii_62 + IL64(1)));}
                  if (!(X60Qii_62 < n_1)) break;}}
              ;
              X60Qii_63: ;}
            X60Qii_52: ;
            putQ_8_Id8qcrh_cpuy20tdr1((&taken_0), X60Qii_38, NIM_TRUE);
            NF64* X60Qii_53 = getQ_8_Icpmxdm_ans73xenm((&reach_0), X60Qii_28);
            NF64 X60Qii_54 = roundings_0_dectcgkg81(X60Qii_39, (*X60Qii_53), n_1, eps_1);
            raise1_0_dectcgkg81((&result_30), X60Qii_54);}
          X60Qii_26 = ((NI64)(X60Qii_26 + IL64(1)));}
        if (!(X60Qii_26 < n_1)) break;}}
    ;
    X60Qii_27: ;}
  XC2QXB4Qlx_3: ;
  eQdestroy_1_I7a20g9_con0ljxz8(done_0);
  eQdestroy_1_I7a20g9_con0ljxz8(taken_0);
  return result_30;}
RefArray_0_ref3e1grm1 inFloats_0_dectcgkg81(RefArray_0_ref3e1grm1* a_18){
  RefArray_0_ref3e1grm1 result_32;
  eQwasmovedQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&result_32));
  result_32 = eQdupQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&(*a_18)));
  NI64 X60Qx_129 = len_3_I9o6asf_ans73xenm((*a_18).f_0);
  if  (X60Qx_129 == IL64(0)) {
    {
      string_0_sysvq0asl* X60Qlhs_14 = (&result_32.dtype_0);
      nimStrDestroy((*X60Qlhs_14));
      (*X60Qlhs_14) = (string_0_sysvq0asl){
        .bytes_0 = 3762322500544652807ull, .more_0 = NIM_NIL}
      ;
      openArray_0_Ij9i6zj_alg6wab0a X60Qx_130 = toOpenArray_1_I0f1kd4_ans73xenm((&(*a_18).i_0));
      {
        NI64 X60Qii_75 = IL64(0);
        NI64 X60Qii_76 = len_6_I1j98r6_ans73xenm(X60Qx_130);
        if  (X60Qii_75 < X60Qii_76) {
          while  (NIM_TRUE) {
            {
              NI64* X60Qii_77 = getQ_11_I07krrj1X60Qbody_0_dectcgkg81(X60Qx_130, X60Qii_75);
              {
                add_0_Irfqsxp_con0ljxz8((&result_32.f_0), ((NF64)(*X60Qii_77)));}
              X60Qii_75 = ((NI64)(X60Qii_75 + IL64(1)));}
            X60Qii_76 = len_6_I1j98r6_ans73xenm(X60Qx_130);
            if (!(X60Qii_75 < X60Qii_76)) break;}}
        ;
        X60Qii_78: ;}
      XC2QXB4Qlx_1: ;}}
  ;
  return result_32;}
NF64 bound_0_dectcgkg81(RefCase_0_ref3e1grm1* c_0, NI64 k_2, NI64 n_2, NF64 eps_2){
  NF64 result_34;
  RefArray_0_ref3e1grm1 X60Qx_131 = answer_0_ref3e1grm1((&(*c_0)), (string_0_sysvq0asl){
    .bytes_0 = 7809088249069594110ull, .more_0 = (&strlit_0_I4421395296156421597_dectcgkg81)}
  );
  NF64* X60Qx_132;
  {
    seq_0_Izimvvd1_ans73xenm* sX60Qh_146 = (&X60Qx_131.f_0);
    {
      if  ((!(k_2 < (*sX60Qh_146).len_0))) {
        panic_0_sysvq0asl((string_0_sysvq0asl){
          .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
        );}
      ;
      if  ((!(IL64(0) <= k_2))) {
        panic_0_sysvq0asl((string_0_sysvq0asl){
          .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
        );}
      ;
      {
        {
          X60Qx_132 = (&(*(&(*sX60Qh_146))).data_0[k_2]);
          returnLabelX60Qh_153: ;}}
      returnLabelX60Qh_149: ;}}
  NF64 none_0 = (*X60Qx_132);
  RefArray_0_ref3e1grm1 X60Qx_133 = answer_0_ref3e1grm1((&(*c_0)), (string_0_sysvq0asl){
    .bytes_0 = 8241433813297161726ull, .more_0 = (&strlit_0_I1865361352941282356_dectcgkg81)}
  );
  NF64* X60Qx_134;
  {
    seq_0_Izimvvd1_ans73xenm* sX60Qh_154 = (&X60Qx_133.f_0);
    {
      if  ((!(k_2 < (*sX60Qh_154).len_0))) {
        panic_0_sysvq0asl((string_0_sysvq0asl){
          .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
        );}
      ;
      if  ((!(IL64(0) <= k_2))) {
        panic_0_sysvq0asl((string_0_sysvq0asl){
          .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
        );}
      ;
      {
        {
          X60Qx_134 = (&(*(&(*sX60Qh_154))).data_0[k_2]);
          returnLabelX60Qh_161: ;}}
      returnLabelX60Qh_157: ;}}
  NF64 reach_1 = (*X60Qx_134);
  if  ((!(((NF64)(none_0 - none_0)) == 0.0))) {
    {
      NI64 X60Qx_135 = max_3_sysvq0asl(n_2, IL64(1));
      NF64 X60Qx_136 = pow_1_powl74wog(2.0, reach_1);
      result_34 = ((NF64)(((NF64)(((NF64)X60Qx_135) * eps_2)) * X60Qx_136));}}
  else {
    {
      NI64 X60Qx_137 = max_3_sysvq0asl(n_2, IL64(1));
      NF64 X60Qx_138 = max_5_sysvq0asl(reach_1, 1.0);
      result_34 = ((NF64)(((NF64)(((NF64)X60Qx_137) * eps_2)) * X60Qx_138));}}
  ;
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_133));
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_131));
  return result_34;}
void judgeDeterminant_0_dectcgkg81(RefCase_0_ref3e1grm1* c_1, seq_0_I0tuylb_ans73xenm got_1, NI64 n_3, NF64 eps_3, Finding_0_dectcgkg81* f_1){
  RefArray_0_ref3e1grm1 sign_0 = answer_0_ref3e1grm1((&(*c_1)), (string_0_sysvq0asl){
    .bytes_0 = 8313491407335089662ull, .more_0 = (&strlit_0_I11519693011147627056_dectcgkg81)}
  );
  RefArray_0_ref3e1grm1 power_0 = answer_0_ref3e1grm1((&(*c_1)), (string_0_sysvq0asl){
    .bytes_0 = 7809088249069594110ull, .more_0 = (&strlit_0_I4421395296156421597_dectcgkg81)}
  );
  NB8 wide_1 = isComplexDtype_0_ref3e1grm1(sign_0.dtype_0);
  string_0_sysvq0asl X60Qx_139;
  nimStrWasMoved((&X60Qx_139));
  NB8 X60Qx_140 = eqQ_21_sysvq0asl((*c_1).function_0, (string_0_sysvq0asl){
    .bytes_0 = 1952801795ull, .more_0 = NIM_NIL}
  );
  if  (X60Qx_140) {
    {
      X60Qx_139 = (string_0_sysvq0asl){
        .bytes_0 = 1953853187ull, .more_0 = NIM_NIL}
      ;}}
  else {
    {
      X60Qx_139 = (string_0_sysvq0asl){
        .bytes_0 = 474181366532ull, .more_0 = NIM_NIL}
      ;}}
  ;
  RefArray_0_ref3e1grm1 first_3 = partOf_0_dectcgkg81(got_1, X60Qx_139);
  NI64 X60Qx_141 = len_3_I9o6asf_ans73xenm(power_0.f_0);
  {
    NI64 X60Qlf_26 = IL64(0);
    NI64 X60Qii_79 = X60Qlf_26;
    if  (X60Qii_79 < X60Qx_141) {
      while  (NIM_TRUE) {
        {
          {
            NF64 X60Qii_81 = bound_0_dectcgkg81((&(*c_1)), X60Qii_79, n_3, eps_3);
            NF64* X60Qii_82 = getQ_8_IcpmxdmX60Qbody_0_dectcgkg81((&power_0.f_0), X60Qii_79);
            NF64 X60Qii_83 = (*X60Qii_82);
            NB8 X60Qii_84 = (!(((NF64)(X60Qii_83 - X60Qii_83)) == 0.0));
            NI64 X60Qii_85;
            if  (wide_1) {
              {
                X60Qii_85 = ((NI64)(IL64(2) * X60Qii_79));}}
            else {
              {
                X60Qii_85 = X60Qii_79;}}
            ;
            NF64* X60Qii_86 = getQ_8_Icpmxdm_ans73xenm((&first_3.f_0), X60Qii_85);
            NF64 X60Qii_87 = (*X60Qii_86);
            NF64 X60Qii_88;
            if  (wide_1) {
              {
                NF64* X60Qii_89 = getQ_8_Icpmxdm_ans73xenm((&first_3.f_0), ((NI64)(((NI64)(IL64(2) * X60Qii_79)) + IL64(1))));
                X60Qii_88 = (*X60Qii_89);}}
            else {
              {
                X60Qii_88 = 0.0;}}
            ;
            NF64 X60Qii_90 = X60Qii_88;
            NI64 X60Qii_91;
            if  (wide_1) {
              {
                X60Qii_91 = ((NI64)(IL64(2) * X60Qii_79));}}
            else {
              {
                X60Qii_91 = X60Qii_79;}}
            ;
            NF64* X60Qii_92 = getQ_8_Icpmxdm_ans73xenm((&sign_0.f_0), X60Qii_91);
            NF64 X60Qii_93 = (*X60Qii_92);
            NF64 X60Qii_94;
            if  (wide_1) {
              {
                NF64* X60Qii_95 = getQ_8_Icpmxdm_ans73xenm((&sign_0.f_0), ((NI64)(((NI64)(IL64(2) * X60Qii_79)) + IL64(1))));
                X60Qii_94 = (*X60Qii_95);}}
            else {
              {
                X60Qii_94 = 0.0;}}
            ;
            NF64 X60Qii_96 = X60Qii_94;
            NB8 X60Qii_97 = eqQ_21_sysvq0asl((*c_1).function_0, (string_0_sysvq0asl){
              .bytes_0 = 1952801795ull, .more_0 = NIM_NIL}
            );
            if  (X60Qii_97) {
              {
                if  (X60Qii_84) {
                  {
                    NF64 X60Qii_98 = size_0_dectcgkg81(X60Qii_87);
                    NF64 X60Qii_99 = size_0_dectcgkg81(X60Qii_90);
                    raise1_0_dectcgkg81((&(*f_1).values_0), ((NF64)(((NF64)(X60Qii_98 + X60Qii_99)) / X60Qii_81)));}}
                else {
                  {
                    if  (1100.0 < X60Qii_83) {
                      {
                        if  ((!(((NF64)(X60Qii_87 * X60Qii_93)) == INF))) {
                          {
                            wrong_0_dectcgkg81(f_1, (string_0_sysvq0asl){
                              .bytes_0 = 8243122671791923710ull, .more_0 = (&strlit_0_I13979993614855411680_dectcgkg81)}
                            );}}
                        ;}}
                    else {
                      {
                        if  (X60Qii_83 < -1100.0) {
                          {
                            if  ((!(X60Qii_87 == 0.0))) {
                              goto X60Qii_101;}
                            ;
                            X60Qii_100: ;
                            if  (X60Qii_90 == 0.0) {
                              goto X60Qii_102;}
                            ;
                            X60Qii_101: ;
                            {
                              wrong_0_dectcgkg81(f_1, (string_0_sysvq0asl){
                                .bytes_0 = 8243122671791923710ull, .more_0 = (&strlit_0_I13538319398876547174_dectcgkg81)}
                              );}
                            X60Qii_102: ;}}
                        else {
                          {
                            NF64 X60Qii_103 = floor_1_rou5f6hwp(X60Qii_83);
                            NF64 X60Qii_104 = pow_1_powl74wog(2.0, ((NF64)(X60Qii_83 - X60Qii_103)));
                            NF64 X60Qii_105 = scale2_0_ref3e1grm1(X60Qii_87, ((NI64)- ((NI64)X60Qii_103)));
                            X60Qii_87 = ((NF64)(X60Qii_105 / X60Qii_104));
                            NF64 X60Qii_106 = scale2_0_ref3e1grm1(X60Qii_90, ((NI64)- ((NI64)X60Qii_103)));
                            X60Qii_90 = ((NF64)(X60Qii_106 / X60Qii_104));
                            NF64 X60Qii_107 = size_0_dectcgkg81(((NF64)(X60Qii_87 - X60Qii_93)));
                            NF64 X60Qii_108 = size_0_dectcgkg81(((NF64)(X60Qii_90 - X60Qii_96)));
                            raise1_0_dectcgkg81((&(*f_1).values_0), ((NF64)(((NF64)(X60Qii_107 + X60Qii_108)) / X60Qii_81)));}}
                        ;}}
                    ;}}
                ;}}
            else {
              {
                RefArray_0_ref3e1grm1 X60Qii_109 = partOf_0_dectcgkg81(got_1, (string_0_sysvq0asl){
                  .bytes_0 = 7238237196601224446ull, .more_0 = (&strlit_0_I3204600598531446216_deci2zzl5)}
                );
                NF64* X60Qii_110 = getQ_8_Icpmxdm_ans73xenm((&X60Qii_109.f_0), X60Qii_79);
                NF64 X60Qii_111 = (*X60Qii_110);
                if  (X60Qii_84) {
                  {
                    if  ((!(X60Qii_87 == 0.0))) {
                      goto X60Qii_114;}
                    ;
                    X60Qii_112: ;
                    if  ((!(X60Qii_90 == 0.0))) {
                      goto X60Qii_114;}
                    ;
                    X60Qii_113: ;
                    {
                      if  ((!(X60Qii_111 == ((NF64)- INF)))) {
                        {
                          wrong_0_dectcgkg81(f_1, (string_0_sysvq0asl){
                            .bytes_0 = 7453294794717558014ull, .more_0 = (&strlit_0_I1993118912845369813_dectcgkg81)}
                          );}}
                      ;}
                    goto X60Qii_116;
                    X60Qii_114: ;
                    {
                      NF64 X60Qii_115 = pow_1_powl74wog(2.718281828459045, X60Qii_111);
                      raise1_0_dectcgkg81((&(*f_1).values_0), ((NF64)(X60Qii_115 / X60Qii_81)));}
                    X60Qii_116: ;}}
                else {
                  {
                    NF64 X60Qii_117 = size_0_dectcgkg81(((NF64)(X60Qii_87 - X60Qii_93)));
                    NF64 X60Qii_118 = size_0_dectcgkg81(((NF64)(X60Qii_90 - X60Qii_96)));
                    raise1_0_dectcgkg81((&(*f_1).values_0), ((NF64)(((NF64)(X60Qii_117 + X60Qii_118)) / X60Qii_81)));
                    NF64 X60Qii_119 = ln_1_exphgqim9(2.0);
                    NF64 X60Qii_120 = size_0_dectcgkg81(((NF64)(X60Qii_111 - ((NF64)(X60Qii_83 * X60Qii_119)))));
                    NF64 X60Qii_121 = size_0_dectcgkg81(X60Qii_83);
                    raise1_0_dectcgkg81((&(*f_1).values_0), ((NF64)(X60Qii_120 / ((NF64)(X60Qii_81 + ((NF64)(eps_3 * X60Qii_121)))))));}}
                ;
                eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_109));}}
            ;}
          X60Qii_79 = ((NI64)(X60Qii_79 + IL64(1)));}
        if (!(X60Qii_79 < X60Qx_141)) break;}}
    ;
    X60Qii_80: ;}
  XC2QXB4Qlx_1: ;
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&first_3));
  nimStrDestroy(X60Qx_139);
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&power_0));
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&sign_0));}
Finding_0_dectcgkg81 judgeSystem_0_dectcgkg81(RefCase_0_ref3e1grm1* c_2, seq_0_I0tuylb_ans73xenm got_2){
  Finding_0_dectcgkg81 result_35;
  eQwasmovedQ_SX46indingX2e0X2edectcgkg81_0_dectcgkg81((&result_35));
  seq_0_Ixdx2fh1_alg6wab0a X60Qx_166 = newSeqUninit_0_Im3cqd9X60Qbody_0_dectcgkg81(IL64(0));
  seq_0_Ixdx2fh1_alg6wab0a X60Qtmp_15 = X60Qx_166;
  eQwasMoved_1_I5vdnla_alg6wab0a((&X60Qx_166));
  result_35 = (Finding_0_dectcgkg81){
    .ok_0 = NIM_TRUE, .back_0 = 0.0, .square_0 = 0.0, .values_0 = 0.0, .problems_0 = X60Qtmp_15}
  ;
  NB8 solving_0 = eqQ_21_sysvq0asl((*c_2).function_0, (string_0_sysvq0asl){
    .bytes_0 = 111559299789573ull, .more_0 = NIM_NIL}
  );
  string_0_sysvq0asl X60Qx_167;
  nimStrWasMoved((&X60Qx_167));
  if  (solving_0) {
    {
      X60Qx_167 = (string_0_sysvq0asl){
        .bytes_0 = 3241986ull, .more_0 = NIM_NIL}
      ;}}
  else {
    {
      X60Qx_167 = (string_0_sysvq0asl){
        .bytes_0 = 30721ull, .more_0 = NIM_NIL}
      ;}}
  ;
  RefArray_0_ref3e1grm1 x_5 = arrayArg_0_ref3e1grm1((&(*c_2)), X60Qx_167);
  NB8 X60Qx_168;
  NI64 X60Qx_169 = len_3_Iopntv11_ans73xenm(got_2);
  if  (X60Qx_169 == IL64(1)) {
    {
      RefArg_0_ref3e1grm1* X60Qx_170 = getQ_8_I6ulabn1X60Qbody_0_dectcgkg81((&got_2), IL64(0));
      NB8 X60Qx_171 = eqQ_21_sysvq0asl((*X60Qx_170).kind_0, (string_0_sysvq0asl){
        .bytes_0 = 1920234243ull, .more_0 = NIM_NIL}
      );
      X60Qx_168 = X60Qx_171;}}
  else {
    {
      X60Qx_168 = NIM_FALSE;}}
  ;
  NB8 failed_0 = X60Qx_168;
  NB8 X60Qx_172 = allFinite_0_dectcgkg81((&x_5));
  if  ((!X60Qx_172)) {
    {
      {
        if  (failed_0) {
          {
            goto X60QL_173;}}
        ;
        {
          RefArray_0_ref3e1grm1 X60Qx_174 = partOf_0_dectcgkg81(got_2, (string_0_sysvq0asl){
            .bytes_0 = 1953853187ull, .more_0 = NIM_NIL}
          );
          NB8 X60Qx_175 = allFinite_0_dectcgkg81((&X60Qx_174));
          if  ((!X60Qx_175)) {
            {
              X60Qt_0_IArefSX45xceptionX2e0X2esysvq0asl_ans73xenm* X60QexitExc_0 = exc_0_sysvq0asl;
              exc_0_sysvq0asl = NIM_NIL;
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_174));
              exc_0_sysvq0asl = X60QexitExc_0;
              goto X60QL_173;}}
          ;
          eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_174));}
        wrong_0_dectcgkg81((&result_35), (string_0_sysvq0asl){
          .bytes_0 = 2334399978034259710ull, .more_0 = (&strlit_0_I13954632646888530635_deci2zzl5)}
        );}
      X60QL_173: ;
      eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&x_5));
      nimStrDestroy(X60Qx_167);
      eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_166);
      return result_35;}}
  ;
  string_0_sysvq0asl X60Qx_176 = answerText_0_ref3e1grm1((&(*c_2)), (string_0_sysvq0asl){
    .bytes_0 = 32481168685363718ull, .more_0 = NIM_NIL}
  );
  NB8 X60Qx_177 = eqQ_21_sysvq0asl(X60Qx_176, (string_0_sysvq0asl){
    .bytes_0 = 0ull, .more_0 = NIM_NIL}
  );
  if  ((!X60Qx_177)) {
    {
      string_0_sysvq0asl X60Qx_178 = answerText_0_ref3e1grm1((&(*c_2)), (string_0_sysvq0asl){
        .bytes_0 = 461230140420ull, .more_0 = NIM_NIL}
      );
      NB8 X60Qx_179 = eqQ_21_sysvq0asl(X60Qx_178, (string_0_sysvq0asl){
        .bytes_0 = 0ull, .more_0 = NIM_NIL}
      );
      NB8 lucky_0 = (!X60Qx_179);
      if  (failed_0) {
        goto XC2QXB4Qce_2;}
      ;
      XC2QXB4Qcz_3: ;
      if  (lucky_0) {
        goto XC2QXB4Qce_2;}
      ;
      XC2QXB4Qct_1: ;
      {
        wrong_0_dectcgkg81((&result_35), (string_0_sysvq0asl){
          .bytes_0 = 8223706305919274750ull, .more_0 = (&strlit_0_I6988824827116953343_deci2zzl5)}
        );}
      XC2QXB4Qce_2: ;
      if  (failed_0) {
        goto XC2QXB4Qct_4;}
      ;
      XC2QXB4Qcz_6: ;
      if  (lucky_0) {
        goto XC2QXB4Qce_5;}
      ;
      XC2QXB4Qct_4: ;
      {
        nimStrDestroy(X60Qx_178);
        nimStrDestroy(X60Qx_176);
        eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&x_5));
        nimStrDestroy(X60Qx_167);
        eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_166);
        return result_35;}
      XC2QXB4Qce_5: ;
      nimStrDestroy(X60Qx_178);}}
  ;
  if  (failed_0) {
    {
      wrong_0_dectcgkg81((&result_35), (string_0_sysvq0asl){
        .bytes_0 = 7234315324506862334ull, .more_0 = (&strlit_0_I18288241720922351188_deci2zzl5)}
      );
      nimStrDestroy(X60Qx_176);
      eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&x_5));
      nimStrDestroy(X60Qx_167);
      eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_166);
      return result_35;}}
  ;
  openArray_0_I3bzrjr1_ans73xenm X60Qx_180 = toOpenArray_1_I66pqs6_ans73xenm((&(*c_2).answers_0));
  {
    NI64 X60Qii_122 = IL64(0);
    NI64 X60Qii_123 = len_6_Iix9xc91_ans73xenm(X60Qx_180);
    if  (X60Qii_122 < X60Qii_123) {
      while  (NIM_TRUE) {
        {
          RefArg_0_ref3e1grm1* X60Qii_124 = getQ_11_I668hfhX60Qbody_0_dectcgkg81(X60Qx_180, X60Qii_122);
          {
            {
              {
                NB8 X60Qii_126 = eqQ_21_sysvq0asl((*X60Qii_124).name_0, (string_0_sysvq0asl){
                  .bytes_0 = 8313491407335089662ull, .more_0 = (&strlit_0_I11519693011147627056_dectcgkg81)}
                );
                if  (X60Qii_126) {
                  {
                    goto X60Qii_129;}}
                ;
                {
                  NB8 X60Qii_127 = eqQ_21_sysvq0asl((*X60Qii_124).name_0, (string_0_sysvq0asl){
                    .bytes_0 = 7809088249069594110ull, .more_0 = (&strlit_0_I4421395296156421597_dectcgkg81)}
                  );
                  if  (X60Qii_127) {
                    {
                      goto X60Qii_129;}}
                  ;}
                {
                  NB8 X60Qii_128 = eqQ_21_sysvq0asl((*X60Qii_124).name_0, (string_0_sysvq0asl){
                    .bytes_0 = 8241433813297161726ull, .more_0 = (&strlit_0_I1865361352941282356_dectcgkg81)}
                  );
                  if  ((!X60Qii_128)) {
                    {
                      goto X60Qii_130;}}
                  ;}
                X60Qii_129: ;
                goto X60Qii_139;}
              X60Qii_130: ;
              RefArray_0_ref3e1grm1 X60Qii_131 = partOf_0_dectcgkg81(got_2, (*X60Qii_124).name_0);
              {
                NB8 X60Qii_132 = eqQ_21_sysvq0asl(X60Qii_131.dtype_0, (*X60Qii_124).arr_0.dtype_0);
                if  ((!X60Qii_132)) {
                  {
                    goto X60Qii_136;}}
                ;
                {
                  NB8 X60Qii_133 = eqQ_25_Iobtno91_con0ljxz8(X60Qii_131.shape_0, (*X60Qii_124).arr_0.shape_0);
                  if  ((!X60Qii_133)) {
                    {
                      goto X60Qii_136;}}
                  ;}
                {
                  NI64 X60Qii_134 = len_3_I9o6asf_ans73xenm(X60Qii_131.f_0);
                  NI64 X60Qii_135 = len_3_I9o6asf_ans73xenm((*X60Qii_124).arr_0.f_0);
                  if  (X60Qii_134 == X60Qii_135) {
                    {
                      goto X60Qii_138;}}
                  ;}
                X60Qii_136: ;
                string_0_sysvq0asl X60Qii_137 = ampQ_3_sysvq0asl((*X60Qii_124).name_0, (string_0_sysvq0asl){
                  .bytes_0 = 7953674096840548606ull, .more_0 = (&strlit_0_I2689867353005517202_dectcgkg81)}
                );
                wrong_0_dectcgkg81((&result_35), X60Qii_137);
                nimStrDestroy(X60Qii_137);}
              X60Qii_138: ;
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_131));}
            X60Qii_139: ;}
          X60Qii_122 = ((NI64)(X60Qii_122 + IL64(1)));}
        X60Qii_123 = len_6_Iix9xc91_ans73xenm(X60Qx_180);
        if (!(X60Qii_122 < X60Qii_123)) break;}}
    ;
    X60Qii_125: ;}
  XC2QXB4Qlx_7: ;
  if  ((!result_35.ok_0)) {
    {
      nimStrDestroy(X60Qx_176);
      eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&x_5));
      nimStrDestroy(X60Qx_167);
      eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_166);
      return result_35;}}
  ;
  NI64 X60Qx_193 = len_3_I12oavy1_alg6wab0a(x_5.shape_0);
  NI64* X60Qx_194 = getQ_8_Ii9b88k_ans73xenm((&x_5.shape_0), ((NI64)(X60Qx_193 - IL64(1))));
  NI64 n_4 = (*X60Qx_194);
  {
    if  (solving_0) {
      {
        goto X60QL_195;}}
    ;
    {
      NB8 X60Qx_196 = eqQ_21_sysvq0asl((*c_2).function_0, (string_0_sysvq0asl){
        .bytes_0 = 1986947331ull, .more_0 = NIM_NIL}
      );
      if  (X60Qx_196) {
        {
          goto X60QL_195;}}
      ;}
    NF64 X60Qx_197;
    NB8 X60Qx_198 = isSingle_0_ref3e1grm1(x_5.dtype_0);
    if  (X60Qx_198) {
      {
        NF64 X60Qx_199 = scale2_0_ref3e1grm1(1.0, IL64(-23));
        X60Qx_197 = X60Qx_199;}}
    else {
      {
        NF64 X60Qx_200 = scale2_0_ref3e1grm1(1.0, IL64(-52));
        X60Qx_197 = X60Qx_200;}}
    ;
    judgeDeterminant_0_dectcgkg81((&(*c_2)), got_2, n_4, X60Qx_197, (&result_35));
    if  ((!(result_35.values_0 <= 30.0))) {
      {
        wrong_0_dectcgkg81((&result_35), (string_0_sysvq0asl){
          .bytes_0 = 8387219971350492414ull, .more_0 = (&strlit_0_I6463266181974824651_deci2zzl5)}
        );}}
    ;
    nimStrDestroy(X60Qx_176);
    eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&x_5));
    nimStrDestroy(X60Qx_167);
    eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_166);
    return result_35;}
  X60QL_195: ;
  RefArray_0_ref3e1grm1 y_1 = partOf_0_dectcgkg81(got_2, (string_0_sysvq0asl){
    .bytes_0 = 1953853187ull, .more_0 = NIM_NIL}
  );
  NB8 X60Qx_201 = allFinite_0_dectcgkg81((&y_1));
  if  ((!X60Qx_201)) {
    {
      wrong_0_dectcgkg81((&result_35), (string_0_sysvq0asl){
        .bytes_0 = 7813578367113195518ull, .more_0 = (&strlit_0_I10153446974211981969_dectcgkg81)}
      );
      eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&y_1));
      nimStrDestroy(X60Qx_176);
      eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&x_5));
      nimStrDestroy(X60Qx_167);
      eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_166);
      return result_35;}}
  ;
  NI64 X60Qx_202 = len_3_I9o6asf_ans73xenm(y_1.f_0);
  if  (X60Qx_202 == IL64(0)) {
    {
      eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&y_1));
      nimStrDestroy(X60Qx_176);
      eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&x_5));
      nimStrDestroy(X60Qx_167);
      eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_166);
      return result_35;}}
  ;
  NF64 X60Qx_203;
  NB8 X60Qx_204 = isSingle_0_ref3e1grm1(y_1.dtype_0);
  if  (X60Qx_204) {
    {
      NF64 X60Qx_205 = scale2_0_ref3e1grm1(1.0, IL64(-23));
      X60Qx_203 = X60Qx_205;}}
  else {
    {
      NF64 X60Qx_206 = scale2_0_ref3e1grm1(1.0, IL64(-52));
      X60Qx_203 = X60Qx_206;}}
  ;
  NF64 eps_4 = X60Qx_203;
  RefArray_0_ref3e1grm1 X60Qx_207;
  eQwasmovedQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qx_207));
  if  (solving_0) {
    {
      RefArray_0_ref3e1grm1 X60Qx_208 = arrayArg_0_ref3e1grm1((&(*c_2)), (string_0_sysvq0asl){
        .bytes_0 = 3307522ull, .more_0 = NIM_NIL}
      );
      X60Qx_207 = X60Qx_208;}}
  else {
    {
      X60Qx_207 = eQdupQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&x_5));}}
  ;
  RefArray_0_ref3e1grm1 b_5 = X60Qx_207;
  NB8 X60Qx_209;
  if  (solving_0) {
    {
      NI64 X60Qx_210 = len_3_I12oavy1_alg6wab0a(b_5.shape_0);
      X60Qx_209 = (X60Qx_210 == IL64(1));}}
  else {
    {
      X60Qx_209 = NIM_FALSE;}}
  ;
  NB8 one_0 = X60Qx_209;
  NI64 X60Qx_211;
  if  (one_0) {
    {
      X60Qx_211 = IL64(1);}}
  else {
    {
      NI64 X60Qx_212 = len_3_I12oavy1_alg6wab0a(y_1.shape_0);
      NI64* X60Qx_213 = getQ_8_Ii9b88k_ans73xenm((&y_1.shape_0), ((NI64)(X60Qx_212 - IL64(1))));
      X60Qx_211 = (*X60Qx_213);}}
  ;
  NI64 m_0 = X60Qx_211;
  NI64 X60Qx_214;
  NB8 X60Qx_215 = isComplexDtype_0_ref3e1grm1(x_5.dtype_0);
  if  (X60Qx_215) {
    {
      X60Qx_214 = IL64(2);}}
  else {
    {
      X60Qx_214 = IL64(1);}}
  ;
  NI64 xw_0 = X60Qx_214;
  NI64 X60Qx_216;
  NB8 X60Qx_217 = isComplexDtype_0_ref3e1grm1(y_1.dtype_0);
  if  (X60Qx_217) {
    {
      X60Qx_216 = IL64(2);}}
  else {
    {
      X60Qx_216 = IL64(1);}}
  ;
  NI64 yw_0 = X60Qx_216;
  NI64 X60Qx_218;
  NB8 X60Qx_219 = isComplexDtype_0_ref3e1grm1(b_5.dtype_0);
  if  (X60Qx_219) {
    {
      X60Qx_218 = IL64(2);}}
  else {
    {
      X60Qx_218 = IL64(1);}}
  ;
  NI64 bw_0 = X60Qx_218;
  NI64 X60Qx_220;
  NI64 X60Qx_221 = len_3_I9o6asf_ans73xenm(x_5.f_0);
  if  (IL64(0) < X60Qx_221) {
    {
      NI64 X60Qx_222 = len_3_I9o6asf_ans73xenm(x_5.f_0);
      NI64 X60Qxc_14 = nimCheckDiv(((NI64)((NI64)(((NI64)(n_4 * n_4)) * xw_0))));
      X60Qx_220 = ((NI64)_Qlengc_sdiv64(X60Qx_222, ((NI64)X60Qxc_14)));}}
  else {
    {
      NI64 X60Qx_223 = len_3_I12oavy1_alg6wab0a(x_5.i_0);
      NI64 X60Qxc_15 = nimCheckDiv(((NI64)((NI64)(n_4 * n_4))));
      X60Qx_220 = ((NI64)_Qlengc_sdiv64(X60Qx_223, ((NI64)X60Qxc_15)));}}
  ;
  NI64 known_0 = X60Qx_220;
  NI64 X60Qx_224;
  NI64 X60Qx_225 = len_3_I9o6asf_ans73xenm(b_5.f_0);
  if  (IL64(0) < X60Qx_225) {
    {
      NI64 X60Qx_226 = len_3_I9o6asf_ans73xenm(b_5.f_0);
      NI64 X60Qxc_16 = nimCheckDiv(((NI64)((NI64)(((NI64)(n_4 * m_0)) * bw_0))));
      X60Qx_224 = ((NI64)_Qlengc_sdiv64(X60Qx_226, ((NI64)X60Qxc_16)));}}
  else {
    {
      NI64 X60Qx_227 = len_3_I12oavy1_alg6wab0a(b_5.i_0);
      NI64 X60Qxc_17 = nimCheckDiv(((NI64)((NI64)(n_4 * m_0))));
      X60Qx_224 = ((NI64)_Qlengc_sdiv64(X60Qx_227, ((NI64)X60Qxc_17)));}}
  ;
  NI64 sides_0 = X60Qx_224;
  NI64 X60Qx_228 = len_3_I9o6asf_ans73xenm(y_1.f_0);
  {
    NI64 X60Qlf_31 = IL64(0);
    NI64 X60Qxc_18 = nimCheckDiv(((NI64)((NI64)(((NI64)(n_4 * m_0)) * yw_0))));
    NI64 X60Qlf_32 = ((NI64)_Qlengc_sdiv64(X60Qx_228, ((NI64)X60Qxc_18)));
    NI64 X60Qii_140 = X60Qlf_31;
    if  (X60Qii_140 < X60Qlf_32) {
      while  (NIM_TRUE) {
        {
          {
            RefArray_0_ref3e1grm1 X60Qii_142 = inFloats_0_dectcgkg81((&x_5));
            NI64 X60Qxc_19 = nimCheckDiv(((NI64)known_0));
            Table_0_dectcgkg81 X60Qii_143 = tableAt_0_dectcgkg81((&X60Qii_142), ((NI64)_Qlengc_smod64(X60Qii_140, ((NI64)X60Qxc_19))), n_4, n_4);
            NI64 X60Qii_144 = powerNear_0_dectcgkg81((&X60Qii_143));
            Table_0_dectcgkg81 X60Qlhs_16 = scaled_0_dectcgkg81((&X60Qii_143), X60Qii_144);
            eQdestroyQ_SX54ableX2e0X2edectcgkg81_0_dectcgkg81((&X60Qii_143));
            X60Qii_143 = X60Qlhs_16;
            Table_0_dectcgkg81 X60Qii_145 = tableAt_0_dectcgkg81((&y_1), X60Qii_140, n_4, m_0);
            Table_0_dectcgkg81 X60Qii_146 = scaled_0_dectcgkg81((&X60Qii_145), ((NI64)- X60Qii_144));
            Table_0_dectcgkg81 X60Qii_147 = product_0_dectcgkg81((&X60Qii_143), (&X60Qii_146));
            {
              NI64 X60Qlf_34 = IL64(0);
              NI64 X60Qii_159 = X60Qlf_34;
              if  (X60Qii_159 < m_0) {
                while  (NIM_TRUE) {
                  {
                    {
                      Table_0_dectcgkg81 X60Qii_161 = newTable_0_dectcgkg81(n_4, IL64(1));
                      if  (solving_0) {
                        {
                          RefArray_0_ref3e1grm1 X60Qii_162 = inFloats_0_dectcgkg81((&b_5));
                          NI64 X60Qxc_20 = nimCheckDiv(((NI64)sides_0));
                          Table_0_dectcgkg81 X60Qii_163 = tableAt_0_dectcgkg81((&X60Qii_162), ((NI64)_Qlengc_smod64(X60Qii_140, ((NI64)X60Qxc_20))), n_4, m_0);
                          eQdestroyQ_SX54ableX2e0X2edectcgkg81_0_dectcgkg81((&X60Qii_161));
                          X60Qii_161 = oneColumn_0_dectcgkg81((&X60Qii_163), X60Qii_159);
                          eQdestroyQ_SX54ableX2e0X2edectcgkg81_0_dectcgkg81((&X60Qii_163));
                          eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_162));}}
                      else {
                        {
                          putQ_8_I2kr6wk1_con0ljxz8((&X60Qii_161.re_0), X60Qii_159, 1.0);}}
                      ;
                      Table_0_dectcgkg81 X60Qii_164 = oneColumn_0_dectcgkg81((&X60Qii_147), X60Qii_159);
                      NF64 X60Qii_165 = apart_0_dectcgkg81((&X60Qii_164), (&X60Qii_161));
                      NF64 X60Qii_166 = norm_0_dectcgkg81((&X60Qii_143));
                      Table_0_dectcgkg81 X60Qii_167 = oneColumn_0_dectcgkg81((&X60Qii_146), X60Qii_159);
                      NF64 X60Qii_168 = norm_0_dectcgkg81((&X60Qii_167));
                      NF64 X60Qii_169 = roundings_0_dectcgkg81(X60Qii_165, ((NF64)(X60Qii_166 * X60Qii_168)), n_4, eps_4);
                      raise1_0_dectcgkg81((&result_35.back_0), X60Qii_169);
                      eQdestroyQ_SX54ableX2e0X2edectcgkg81_0_dectcgkg81((&X60Qii_167));
                      eQdestroyQ_SX54ableX2e0X2edectcgkg81_0_dectcgkg81((&X60Qii_164));
                      eQdestroyQ_SX54ableX2e0X2edectcgkg81_0_dectcgkg81((&X60Qii_161));}
                    X60Qii_159 = ((NI64)(X60Qii_159 + IL64(1)));}
                  if (!(X60Qii_159 < m_0)) break;}}
              ;
              X60Qii_160: ;}
            X60Qii_158: ;
            eQdestroyQ_SX54ableX2e0X2edectcgkg81_0_dectcgkg81((&X60Qii_147));
            eQdestroyQ_SX54ableX2e0X2edectcgkg81_0_dectcgkg81((&X60Qii_146));
            eQdestroyQ_SX54ableX2e0X2edectcgkg81_0_dectcgkg81((&X60Qii_145));
            eQdestroyQ_SX54ableX2e0X2edectcgkg81_0_dectcgkg81((&X60Qii_143));
            eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_142));}
          X60Qii_140 = ((NI64)(X60Qii_140 + IL64(1)));}
        if (!(X60Qii_140 < X60Qlf_32)) break;}}
    ;
    X60Qii_141: ;}
  XC2QXB4Qlx_9: ;
  if  ((!(result_35.back_0 <= 30.0))) {
    {
      wrong_0_dectcgkg81((&result_35), (string_0_sysvq0asl){
        .bytes_0 = 7161112774028128510ull, .more_0 = (&strlit_0_I4379142003495690442_deci2zzl5)}
      );}}
  ;
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&b_5));
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&y_1));
  nimStrDestroy(X60Qx_176);
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&x_5));
  nimStrDestroy(X60Qx_167);
  eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_166);
  return result_35;}
Finding_0_dectcgkg81 judge_0_dectcgkg81(RefCase_0_ref3e1grm1* c_3, seq_0_I0tuylb_ans73xenm got_3){
  NB8 LENGC_OVF_ = NIM_FALSE;
  Finding_0_dectcgkg81 result_38;
  {
    {
      {
        seq_0_Ixdx2fh1_alg6wab0a* sX60Qh_164 = (&(*(&result_38)).problems_0);
        {
          (*sX60Qh_164).len_0 = IL64(0);
          (*sX60Qh_164).data_0 = NIM_NIL;
          returnLabelX60Qh_165: ;}}
      returnLabelX60Qh_163: ;}}
  {
    NB8 X60Qx_241 = eqQ_21_sysvq0asl((*c_3).function_0, (string_0_sysvq0asl){
      .bytes_0 = 111559299789573ull, .more_0 = NIM_NIL}
    );
    if  (X60Qx_241) {
      {
        goto X60QL_240;}}
    ;
    {
      NB8 X60Qx_242 = eqQ_21_sysvq0asl((*c_3).function_0, (string_0_sysvq0asl){
        .bytes_0 = 1986947331ull, .more_0 = NIM_NIL}
      );
      if  (X60Qx_242) {
        {
          goto X60QL_240;}}
      ;}
    {
      NB8 X60Qx_243 = eqQ_21_sysvq0asl((*c_3).function_0, (string_0_sysvq0asl){
        .bytes_0 = 1952801795ull, .more_0 = NIM_NIL}
      );
      if  (X60Qx_243) {
        {
          goto X60QL_240;}}
      ;}
    {
      NB8 X60Qx_244 = eqQ_21_sysvq0asl((*c_3).function_0, (string_0_sysvq0asl){
        .bytes_0 = 8387220276461204231ull, .more_0 = NIM_NIL}
      );
      if  ((!X60Qx_244)) {
        {
          goto X60QL_239;}}
      ;}
    X60QL_240: ;
    Finding_0_dectcgkg81 X60Qx_245 = judgeSystem_0_dectcgkg81((&(*c_3)), got_3);
    Finding_0_dectcgkg81 X60Qtmp_17 = X60Qx_245;
    return X60Qtmp_17;}
  X60QL_239: ;
  seq_0_Ixdx2fh1_alg6wab0a X60Qx_246;
  {
    {
      X60Qx_246 = (seq_0_Ixdx2fh1_alg6wab0a){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_171: ;}}
  seq_0_Ixdx2fh1_alg6wab0a X60Qtmp_18 = X60Qx_246;
  {
    {
      (*(&X60Qx_246)).len_0 = IL64(0);
      (*(&X60Qx_246)).data_0 = NIM_NIL;
      returnLabelX60Qh_180: ;}}
  result_38 = (Finding_0_dectcgkg81){
    .ok_0 = NIM_TRUE, .back_0 = 0.0, .square_0 = 0.0, .values_0 = 0.0, .problems_0 = X60Qtmp_18}
  ;
  RefArray_0_ref3e1grm1 x_7 = arrayArg_0_ref3e1grm1((&(*c_3)), (string_0_sysvq0asl){
    .bytes_0 = 30721ull, .more_0 = NIM_NIL}
  );
  NB8 X60Qx_247;
  NI64 X60Qx_248;
  {
    {
      X60Qx_248 = got_3.len_0;
      returnLabelX60Qh_183: ;}}
  if  (X60Qx_248 == IL64(1)) {
    {
      RefArg_0_ref3e1grm1* X60Qx_249;
      {
        {
          X60Qx_249 = (&(*(&got_3)).data_0[IL64(0)]);
          returnLabelX60Qh_187: ;}}
      NB8 X60Qx_250 = eqQ_21_sysvq0asl((*X60Qx_249).kind_0, (string_0_sysvq0asl){
        .bytes_0 = 1920234243ull, .more_0 = NIM_NIL}
      );
      X60Qx_247 = X60Qx_250;}}
  else {
    {
      X60Qx_247 = NIM_FALSE;}}
  ;
  NB8 failed_1 = X60Qx_247;
  NB8 X60Qx_251 = allFinite_0_dectcgkg81((&x_7));
  if  ((!X60Qx_251)) {
    {
      NB8 plain_0 = (!failed_1);
      openArray_0_I3bzrjr1_ans73xenm X60Qx_252;
      {
        {
          RefArg_0_ref3e1grm1* X60QxX60Qh_190;
          {
            {
              X60QxX60Qh_190 = (*(&got_3)).data_0;
              returnLabelX60Qh_194: ;}}
          X60Qx_252 = (openArray_0_I3bzrjr1_ans73xenm){
            .a_0 = X60QxX60Qh_190, .len_0 = (*(&got_3)).len_0}
          ;
          returnLabelX60Qh_191: ;}}
      {
        NI64 X60Qii_170 = IL64(0);
        NI64 X60Qii_171;
        {
          {
            X60Qii_171 = X60Qx_252.len_0;
            returnLabelX60Qh_197: ;}}
        if  (X60Qii_170 < X60Qii_171) {
          while  (NIM_TRUE) {
            {
              RefArg_0_ref3e1grm1* X60Qii_172;
              {
                {
                  X60Qii_172 = (&X60Qx_252.a_0[X60Qii_170]);
                  returnLabelX60Qh_201: ;}}
              {
                {
                  NB8 X60Qii_174 = eqQ_21_sysvq0asl((*X60Qii_172).kind_0, (string_0_sysvq0asl){
                    .bytes_0 = 133459438887173ull, .more_0 = NIM_NIL}
                  );
                  if  ((!X60Qii_174)) {
                    {
                      goto X60Qii_176;}}
                  ;
                  {
                    NB8 X60Qii_175 = allFinite_0_dectcgkg81((&(*X60Qii_172).arr_0));
                    if  (X60Qii_175) {
                      {
                        goto X60Qii_176;}}
                    ;}
                  plain_0 = NIM_FALSE;}
                X60Qii_176: ;}
              X60Qii_170 = ((NI64)(X60Qii_170 + IL64(1)));}
            {
              {
                X60Qii_171 = X60Qx_252.len_0;
                returnLabelX60Qh_204: ;}}
            if (!(X60Qii_170 < X60Qii_171)) break;}}
        ;
        X60Qii_173: ;}
      XC2QXB4Qlx_1: ;
      if  (plain_0) {
        {
          wrong_0_dectcgkg81((&result_38), (string_0_sysvq0asl){
            .bytes_0 = 2334399978034259710ull, .more_0 = (&strlit_0_I13954632646888530635_deci2zzl5)}
          );}}
      ;
      eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&x_7));
      {
        {
          if  ((!(X60Qx_246.data_0 == NIM_NIL))) {
            {
              NI64 iX60Qh_206 = IL64(0);
              if  (iX60Qh_206 < X60Qx_246.len_0) {
                while  (NIM_TRUE) {
                  {
                    nimStrDestroy(X60Qx_246.data_0[iX60Qh_206]);
                    iX60Qh_206 = ((NI64)(iX60Qh_206 + IL64(1)));}
                  if (!(iX60Qh_206 < X60Qx_246.len_0)) break;}}
              ;
              XC2QXB4QlxX60Qh_207: ;
              NB8 fencedX60Qh_208;
              {
                {
                  fencedX60Qh_208 = NIM_FALSE;
                  returnLabelX60Qh_211: ;}}
              dealloc_1_sysvq0asl(((void*)((void*)X60Qx_246.data_0)));
              seqFenceExit_0_sysvq0asl(fencedX60Qh_208);}}
          ;
          returnLabelX60Qh_209: ;}}
      return result_38;}}
  ;
  string_0_sysvq0asl X60Qx_256 = answerText_0_ref3e1grm1((&(*c_3)), (string_0_sysvq0asl){
    .bytes_0 = 32481168685363718ull, .more_0 = NIM_NIL}
  );
  NB8 X60Qx_257 = eqQ_21_sysvq0asl(X60Qx_256, (string_0_sysvq0asl){
    .bytes_0 = 0ull, .more_0 = NIM_NIL}
  );
  if  ((!X60Qx_257)) {
    {
      if  ((!failed_1)) {
        {
          wrong_0_dectcgkg81((&result_38), (string_0_sysvq0asl){
            .bytes_0 = 8223706305919274750ull, .more_0 = (&strlit_0_I6988824827116953343_deci2zzl5)}
          );}}
      ;
      nimStrDestroy(X60Qx_256);
      eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&x_7));
      {
        {
          if  ((!(X60Qx_246.data_0 == NIM_NIL))) {
            {
              NI64 iX60Qh_213 = IL64(0);
              if  (iX60Qh_213 < X60Qx_246.len_0) {
                while  (NIM_TRUE) {
                  {
                    nimStrDestroy(X60Qx_246.data_0[iX60Qh_213]);
                    iX60Qh_213 = ((NI64)(iX60Qh_213 + IL64(1)));}
                  if (!(iX60Qh_213 < X60Qx_246.len_0)) break;}}
              ;
              XC2QXB4QlxX60Qh_214: ;
              NB8 fencedX60Qh_215;
              {
                {
                  fencedX60Qh_215 = NIM_FALSE;
                  returnLabelX60Qh_218: ;}}
              dealloc_1_sysvq0asl(((void*)((void*)X60Qx_246.data_0)));
              seqFenceExit_0_sysvq0asl(fencedX60Qh_215);}}
          ;
          returnLabelX60Qh_216: ;}}
      return result_38;}}
  ;
  if  (failed_1) {
    {
      wrong_0_dectcgkg81((&result_38), (string_0_sysvq0asl){
        .bytes_0 = 7234315324506862334ull, .more_0 = (&strlit_0_I18288241720922351188_deci2zzl5)}
      );
      nimStrDestroy(X60Qx_256);
      eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&x_7));
      {
        {
          if  ((!(X60Qx_246.data_0 == NIM_NIL))) {
            {
              NI64 iX60Qh_220 = IL64(0);
              if  (iX60Qh_220 < X60Qx_246.len_0) {
                while  (NIM_TRUE) {
                  {
                    nimStrDestroy(X60Qx_246.data_0[iX60Qh_220]);
                    iX60Qh_220 = ((NI64)(iX60Qh_220 + IL64(1)));}
                  if (!(iX60Qh_220 < X60Qx_246.len_0)) break;}}
              ;
              XC2QXB4QlxX60Qh_221: ;
              NB8 fencedX60Qh_222;
              {
                {
                  fencedX60Qh_222 = NIM_FALSE;
                  returnLabelX60Qh_225: ;}}
              dealloc_1_sysvq0asl(((void*)((void*)X60Qx_246.data_0)));
              seqFenceExit_0_sysvq0asl(fencedX60Qh_222);}}
          ;
          returnLabelX60Qh_223: ;}}
      return result_38;}}
  ;
  openArray_0_I3bzrjr1_ans73xenm X60Qx_258;
  {
    seq_0_I0tuylb_ans73xenm* sX60Qh_226 = (&(*c_3).answers_0);
    {
      RefArg_0_ref3e1grm1* X60QxX60Qh_228;
      {
        {
          X60QxX60Qh_228 = (*sX60Qh_226).data_0;
          returnLabelX60Qh_232: ;}}
      X60Qx_258 = (openArray_0_I3bzrjr1_ans73xenm){
        .a_0 = X60QxX60Qh_228, .len_0 = (*sX60Qh_226).len_0}
      ;
      returnLabelX60Qh_229: ;}}
  {
    NI64 X60Qii_177 = IL64(0);
    NI64 X60Qii_178;
    {
      {
        X60Qii_178 = X60Qx_258.len_0;
        returnLabelX60Qh_235: ;}}
    if  (X60Qii_177 < X60Qii_178) {
      while  (NIM_TRUE) {
        {
          RefArg_0_ref3e1grm1* X60Qii_179;
          {
            {
              X60Qii_179 = (&X60Qx_258.a_0[X60Qii_177]);
              returnLabelX60Qh_239: ;}}
          {
            {
              {
                NB8 X60Qii_181 = eqQ_21_sysvq0asl((*X60Qii_179).name_0, (string_0_sysvq0asl){
                  .bytes_0 = 7304685090804098558ull, .more_0 = (&strlit_0_I7623230635545628049_dectcgkg81)}
                );
                if  (X60Qii_181) {
                  {
                    goto X60Qii_183;}}
                ;
                {
                  NB8 X60Qii_182 = eqQ_21_sysvq0asl((*X60Qii_179).name_0, (string_0_sysvq0asl){
                    .bytes_0 = 8241433813297161726ull, .more_0 = (&strlit_0_I1865361352941282356_dectcgkg81)}
                  );
                  if  ((!X60Qii_182)) {
                    {
                      goto X60Qii_184;}}
                  ;}
                X60Qii_183: ;
                goto X60Qii_196;}
              X60Qii_184: ;
              RefArray_0_ref3e1grm1 X60Qii_185 = partOf_0_dectcgkg81(got_3, (*X60Qii_179).name_0);
              {
                NB8 X60Qii_186 = eqQ_21_sysvq0asl(X60Qii_185.dtype_0, (*X60Qii_179).arr_0.dtype_0);
                if  ((!X60Qii_186)) {
                  {
                    goto X60Qii_190;}}
                ;
                {
                  NB8 X60Qii_187 = eqQ_25_Iobtno91_con0ljxz8(X60Qii_185.shape_0, (*X60Qii_179).arr_0.shape_0);
                  if  ((!X60Qii_187)) {
                    {
                      goto X60Qii_190;}}
                  ;}
                {
                  NI64 X60Qii_188;
                  {
                    {
                      X60Qii_188 = X60Qii_185.f_0.len_0;
                      returnLabelX60Qh_242: ;}}
                  NI64 X60Qii_189;
                  {
                    {
                      X60Qii_189 = (*X60Qii_179).arr_0.f_0.len_0;
                      returnLabelX60Qh_245: ;}}
                  if  (X60Qii_188 == X60Qii_189) {
                    {
                      goto X60Qii_192;}}
                  ;}
                X60Qii_190: ;
                string_0_sysvq0asl X60Qii_191 = ampQ_3_sysvq0asl((*X60Qii_179).name_0, (string_0_sysvq0asl){
                  .bytes_0 = 7953674096840548606ull, .more_0 = (&strlit_0_I2689867353005517202_dectcgkg81)}
                );
                wrong_0_dectcgkg81((&result_38), X60Qii_191);
                nimStrDestroy(X60Qii_191);}
              goto X60Qii_195;
              X60Qii_192: ;
              {
                NB8 X60Qii_193 = allFinite_0_dectcgkg81((&X60Qii_185));
                if  (X60Qii_193) {
                  {
                    goto X60Qii_195;}}
                ;
                string_0_sysvq0asl X60Qii_194 = ampQ_3_sysvq0asl((*X60Qii_179).name_0, (string_0_sysvq0asl){
                  .bytes_0 = 2338323048423760126ull, .more_0 = (&strlit_0_I9917500503173391187_dectcgkg81)}
                );
                wrong_0_dectcgkg81((&result_38), X60Qii_194);
                nimStrDestroy(X60Qii_194);}
              X60Qii_195: ;
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_185));}
            X60Qii_196: ;}
          X60Qii_177 = ((NI64)(X60Qii_177 + IL64(1)));}
        {
          {
            X60Qii_178 = X60Qx_258.len_0;
            returnLabelX60Qh_248: ;}}
        if (!(X60Qii_177 < X60Qii_178)) break;}}
    ;
    X60Qii_180: ;}
  XC2QXB4Qlx_3: ;
  if  ((!result_38.ok_0)) {
    {
      nimStrDestroy(X60Qx_256);
      eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&x_7));
      {
        {
          if  ((!(X60Qx_246.data_0 == NIM_NIL))) {
            {
              NI64 iX60Qh_250 = IL64(0);
              if  (iX60Qh_250 < X60Qx_246.len_0) {
                while  (NIM_TRUE) {
                  {
                    nimStrDestroy(X60Qx_246.data_0[iX60Qh_250]);
                    iX60Qh_250 = ((NI64)(iX60Qh_250 + IL64(1)));}
                  if (!(iX60Qh_250 < X60Qx_246.len_0)) break;}}
              ;
              XC2QXB4QlxX60Qh_251: ;
              NB8 fencedX60Qh_252;
              {
                {
                  fencedX60Qh_252 = NIM_FALSE;
                  returnLabelX60Qh_255: ;}}
              dealloc_1_sysvq0asl(((void*)((void*)X60Qx_246.data_0)));
              seqFenceExit_0_sysvq0asl(fencedX60Qh_252);}}
          ;
          returnLabelX60Qh_253: ;}}
      return result_38;}}
  ;
  NI64 nd_0;
  {
    {
      nd_0 = x_7.shape_0.len_0;
      returnLabelX60Qh_258: ;}}
  NI64* X60Qx_273;
  {
    seq_0_Iotb7mc_alg6wab0a* sX60Qh_259 = (&x_7.shape_0);
    NI64 iX60Qh_260 = ((NI64)(nd_0 - IL64(2)));
    {
      if  ((!(iX60Qh_260 < (*sX60Qh_259).len_0))) {
        panic_0_sysvq0asl((string_0_sysvq0asl){
          .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
        );}
      ;
      if  ((!(IL64(0) <= iX60Qh_260))) {
        panic_0_sysvq0asl((string_0_sysvq0asl){
          .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
        );}
      ;
      {
        {
          X60Qx_273 = (&(*(&(*sX60Qh_259))).data_0[iX60Qh_260]);
          returnLabelX60Qh_266: ;}}
      returnLabelX60Qh_262: ;}}
  NI64 m_1 = (*X60Qx_273);
  NI64* X60Qx_274;
  {
    seq_0_Iotb7mc_alg6wab0a* sX60Qh_267 = (&x_7.shape_0);
    NI64 iX60Qh_268 = ((NI64)(nd_0 - IL64(1)));
    {
      if  ((!(iX60Qh_268 < (*sX60Qh_267).len_0))) {
        panic_0_sysvq0asl((string_0_sysvq0asl){
          .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
        );}
      ;
      if  ((!(IL64(0) <= iX60Qh_268))) {
        panic_0_sysvq0asl((string_0_sysvq0asl){
          .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
        );}
      ;
      {
        {
          X60Qx_274 = (&(*(&(*sX60Qh_267))).data_0[iX60Qh_268]);
          returnLabelX60Qh_274: ;}}
      returnLabelX60Qh_270: ;}}
  NI64 n_5 = (*X60Qx_274);
  NI64 X60Qx_275;
  if  (m_1 < n_5) {
    {
      X60Qx_275 = m_1;}}
  else {
    {
      X60Qx_275 = n_5;}}
  ;
  NI64 small_0 = X60Qx_275;
  NI64 X60Qx_276;
  if  (m_1 < n_5) {
    {
      X60Qx_276 = n_5;}}
  else {
    {
      X60Qx_276 = m_1;}}
  ;
  NI64 large_0 = X60Qx_276;
  NF64 X60Qx_277;
  NB8 X60Qx_278 = isSingle_0_ref3e1grm1(x_7.dtype_0);
  if  (X60Qx_278) {
    {
      NF64 X60Qx_279 = scale2_0_ref3e1grm1(1.0, IL64(-23));
      X60Qx_277 = X60Qx_279;}}
  else {
    {
      NF64 X60Qx_280 = scale2_0_ref3e1grm1(1.0, IL64(-52));
      X60Qx_277 = X60Qx_280;}}
  ;
  NF64 eps_5 = X60Qx_277;
  NI64 tables_0 = IL64(1);
  {
    NI64 X60Qlf_42 = IL64(0);
    NI64 X60Qlf_43 = ((NI64)(nd_0 - IL64(2)));
    NI64 X60Qii_197 = X60Qlf_42;
    if  (X60Qii_197 < X60Qlf_43) {
      while  (NIM_TRUE) {
        {
          {
            NI64* X60Qii_199;
            {
              {
                X60Qii_199 = (&(*(&x_7.shape_0)).data_0[X60Qii_197]);
                returnLabelX60Qh_278: ;}}
            tables_0 = ((NI64)(tables_0 * (*X60Qii_199)));}
          X60Qii_197 = ((NI64)(X60Qii_197 + IL64(1)));}
        if (!(X60Qii_197 < X60Qlf_43)) break;}}
    ;
    X60Qii_198: ;}
  XC2QXB4Qlx_5: ;
  {
    NI64 X60Qlf_45 = IL64(0);
    NI64 X60Qii_200 = X60Qlf_45;
    if  (X60Qii_200 < tables_0) {
      while  (NIM_TRUE) {
        {
          {
            Table_0_dectcgkg81 X60Qii_202 = tableAt_0_dectcgkg81((&x_7), X60Qii_200, m_1, n_5);
            NI64 X60Qii_203 = powerNear_0_dectcgkg81((&X60Qii_202));
            Table_0_dectcgkg81 X60Qlhs_19 = scaled_0_dectcgkg81((&X60Qii_202), X60Qii_203);
            {
              {
                {
                  seq_0_Izimvvd1_ans73xenm sX60Qh_281 = (*(&X60Qii_202)).im_0;
                  {
                    if  ((!(sX60Qh_281.data_0 == NIM_NIL))) {
                      {
                        NI64 iX60Qh_282 = IL64(0);
                        XC2QXB4QlxX60Qh_283: ;
                        NB8 fencedX60Qh_284;
                        {
                          {
                            fencedX60Qh_284 = NIM_FALSE;
                            returnLabelX60Qh_287: ;}}
                        dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_281.data_0)));
                        seqFenceExit_0_sysvq0asl(fencedX60Qh_284);}}
                    ;
                    returnLabelX60Qh_285: ;}}
                {
                  seq_0_Izimvvd1_ans73xenm sX60Qh_288 = (*(&X60Qii_202)).re_0;
                  {
                    if  ((!(sX60Qh_288.data_0 == NIM_NIL))) {
                      {
                        NI64 iX60Qh_289 = IL64(0);
                        XC2QXB4QlxX60Qh_290: ;
                        NB8 fencedX60Qh_291;
                        {
                          {
                            fencedX60Qh_291 = NIM_FALSE;
                            returnLabelX60Qh_294: ;}}
                        dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_288.data_0)));
                        seqFenceExit_0_sysvq0asl(fencedX60Qh_291);}}
                    ;
                    returnLabelX60Qh_292: ;}}
                returnLabelX60Qh_280: ;}}
            X60Qii_202 = X60Qlhs_19;
            {
              NB8 X60Qii_204 = eqQ_21_sysvq0asl((*c_3).function_0, (string_0_sysvq0asl){
                .bytes_0 = 448411559172ull, .more_0 = NIM_NIL}
              );
              if  (X60Qii_204) {
                {
                  goto X60Qii_206;}}
              ;
              {
                NB8 X60Qii_205 = eqQ_21_sysvq0asl((*c_3).function_0, (string_0_sysvq0asl){
                  .bytes_0 = 1734960387ull, .more_0 = NIM_NIL}
                );
                if  ((!X60Qii_205)) {
                  {
                    goto X60Qii_251;}}
                ;}
              X60Qii_206: ;
              RefArray_0_ref3e1grm1 X60Qii_207 = partOf_0_dectcgkg81(got_3, (string_0_sysvq0asl){
                .bytes_0 = 7022922050736580094ull, .more_0 = (&strlit_0_I2256239163249099293_deci2zzl5)}
              );
              Table_0_dectcgkg81 X60Qii_208 = tableAt_0_dectcgkg81((&X60Qii_207), X60Qii_200, IL64(1), n_5);
              Table_0_dectcgkg81 X60Qii_209 = scaled_0_dectcgkg81((&X60Qii_208), X60Qii_203);
              RefArray_0_ref3e1grm1 X60Qii_210 = partOf_0_dectcgkg81(got_3, (string_0_sysvq0asl){
                .bytes_0 = 7311152426888291838ull, .more_0 = (&strlit_0_I14535803620912907909_deci2zzl5)}
              );
              Table_0_dectcgkg81 X60Qii_211 = tableAt_0_dectcgkg81((&X60Qii_210), X60Qii_200, n_5, n_5);
              NB8 X60Qii_212 = eqQ_21_sysvq0asl((*c_3).function_0, (string_0_sysvq0asl){
                .bytes_0 = 448411559172ull, .more_0 = NIM_NIL}
              );
              if  (X60Qii_212) {
                {
                  RefArray_0_ref3e1grm1 X60Qii_213 = answer_0_ref3e1grm1((&(*c_3)), (string_0_sysvq0asl){
                    .bytes_0 = 7022922050736580094ull, .more_0 = (&strlit_0_I2256239163249099293_deci2zzl5)}
                  );
                  Table_0_dectcgkg81 X60Qii_214 = tableAt_0_dectcgkg81((&X60Qii_213), X60Qii_200, IL64(1), n_5);
                  Table_0_dectcgkg81 X60Qii_215 = scaled_0_dectcgkg81((&X60Qii_214), X60Qii_203);
                  Table_0_dectcgkg81 X60Qlhs_20 = lowerHalf_0_dectcgkg81((&X60Qii_202));
                  {
                    {
                      {
                        seq_0_Izimvvd1_ans73xenm sX60Qh_297 = (*(&X60Qii_202)).im_0;
                        {
                          if  ((!(sX60Qh_297.data_0 == NIM_NIL))) {
                            {
                              NI64 iX60Qh_298 = IL64(0);
                              XC2QXB4QlxX60Qh_299: ;
                              NB8 fencedX60Qh_300;
                              {
                                {
                                  fencedX60Qh_300 = NIM_FALSE;
                                  returnLabelX60Qh_303: ;}}
                              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_297.data_0)));
                              seqFenceExit_0_sysvq0asl(fencedX60Qh_300);}}
                          ;
                          returnLabelX60Qh_301: ;}}
                      {
                        seq_0_Izimvvd1_ans73xenm sX60Qh_304 = (*(&X60Qii_202)).re_0;
                        {
                          if  ((!(sX60Qh_304.data_0 == NIM_NIL))) {
                            {
                              NI64 iX60Qh_305 = IL64(0);
                              XC2QXB4QlxX60Qh_306: ;
                              NB8 fencedX60Qh_307;
                              {
                                {
                                  fencedX60Qh_307 = NIM_FALSE;
                                  returnLabelX60Qh_310: ;}}
                              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_304.data_0)));
                              seqFenceExit_0_sysvq0asl(fencedX60Qh_307);}}
                          ;
                          returnLabelX60Qh_308: ;}}
                      returnLabelX60Qh_296: ;}}
                  X60Qii_202 = X60Qlhs_20;
                  NB8 X60Qii_216 = inOrder_0_dectcgkg81((&X60Qii_209), NIM_TRUE, NIM_FALSE);
                  if  ((!X60Qii_216)) {
                    {
                      wrong_0_dectcgkg81((&result_38), (string_0_sysvq0asl){
                        .bytes_0 = 7809653110349526270ull, .more_0 = (&strlit_0_I10475228618632964034_deci2zzl5)}
                      );}}
                  ;
                  Table_0_dectcgkg81 X60Qii_217 = times_0_dectcgkg81((&X60Qii_211), (&X60Qii_209));
                  Table_0_dectcgkg81 X60Qii_218 = turnedOver_0_dectcgkg81((&X60Qii_211));
                  Table_0_dectcgkg81 X60Qii_219 = product_0_dectcgkg81((&X60Qii_217), (&X60Qii_218));
                  NF64 X60Qii_220 = apart_0_dectcgkg81((&X60Qii_219), (&X60Qii_202));
                  NF64 X60Qii_221 = norm_0_dectcgkg81((&X60Qii_202));
                  NF64 X60Qii_222;
                  {
                    {
                      {
                        if  ((!(X60Qii_220 == 0.0))) {
                          {
                            goto X60QLX60Qh_316;}}
                        ;
                        X60Qii_222 = 0.0;}
                      goto X60QLX60Qh_320;
                      X60QLX60Qh_316: ;
                      {
                        if  (X60Qii_221 == 0.0) {
                          {
                            goto X60QLX60Qh_318;}}
                        ;
                        {
                          NB8 X60QxX60Qh_317 = isNaN_0_ref3e1grm1(X60Qii_220);
                          if  ((!X60QxX60Qh_317)) {
                            {
                              goto X60QLX60Qh_319;}}
                          ;}
                        X60QLX60Qh_318: ;
                        X60Qii_222 = 1e+300;}
                      goto X60QLX60Qh_320;
                      X60QLX60Qh_319: ;
                      {
                        X60Qii_222 = ((NF64)(X60Qii_220 / ((NF64)(((NF64)(X60Qii_221 * ((NF64)n_5))) * eps_5))));}
                      X60QLX60Qh_320: ;
                      returnLabelX60Qh_321: ;}}
                  {
                    NF64* aX60Qh_322 = (&result_38.back_0);
                    {
                      if  ((*aX60Qh_322) < X60Qii_222) {
                        {
                          (*aX60Qh_322) = X60Qii_222;}}
                      ;
                      returnLabelX60Qh_324: ;}}
                  NF64 X60Qii_223 = fromOne_0_dectcgkg81((&X60Qii_211));
                  NF64 X60Qii_224;
                  {
                    {
                      {
                        if  ((!(X60Qii_223 == 0.0))) {
                          {
                            goto X60QLX60Qh_330;}}
                        ;
                        X60Qii_224 = 0.0;}
                      goto X60QLX60Qh_334;
                      X60QLX60Qh_330: ;
                      {
                        if  (1.0 == 0.0) {
                          {
                            goto X60QLX60Qh_332;}}
                        ;
                        {
                          NB8 X60QxX60Qh_331 = isNaN_0_ref3e1grm1(X60Qii_223);
                          if  ((!X60QxX60Qh_331)) {
                            {
                              goto X60QLX60Qh_333;}}
                          ;}
                        X60QLX60Qh_332: ;
                        X60Qii_224 = 1e+300;}
                      goto X60QLX60Qh_334;
                      X60QLX60Qh_333: ;
                      {
                        X60Qii_224 = ((NF64)(X60Qii_223 / ((NF64)(((NF64)(1.0 * ((NF64)n_5))) * eps_5))));}
                      X60QLX60Qh_334: ;
                      returnLabelX60Qh_335: ;}}
                  {
                    NF64* aX60Qh_336 = (&result_38.square_0);
                    {
                      if  ((*aX60Qh_336) < X60Qii_224) {
                        {
                          (*aX60Qh_336) = X60Qii_224;}}
                      ;
                      returnLabelX60Qh_338: ;}}
                  NF64 X60Qii_225 = largest_0_dectcgkg81((&X60Qii_209), (&X60Qii_215));
                  NF64 X60Qii_226 = norm_0_dectcgkg81((&X60Qii_202));
                  NF64 X60Qii_227;
                  {
                    {
                      {
                        if  ((!(X60Qii_225 == 0.0))) {
                          {
                            goto X60QLX60Qh_344;}}
                        ;
                        X60Qii_227 = 0.0;}
                      goto X60QLX60Qh_348;
                      X60QLX60Qh_344: ;
                      {
                        if  (X60Qii_226 == 0.0) {
                          {
                            goto X60QLX60Qh_346;}}
                        ;
                        {
                          NB8 X60QxX60Qh_345 = isNaN_0_ref3e1grm1(X60Qii_225);
                          if  ((!X60QxX60Qh_345)) {
                            {
                              goto X60QLX60Qh_347;}}
                          ;}
                        X60QLX60Qh_346: ;
                        X60Qii_227 = 1e+300;}
                      goto X60QLX60Qh_348;
                      X60QLX60Qh_347: ;
                      {
                        X60Qii_227 = ((NF64)(X60Qii_225 / ((NF64)(((NF64)(X60Qii_226 * ((NF64)n_5))) * eps_5))));}
                      X60QLX60Qh_348: ;
                      returnLabelX60Qh_349: ;}}
                  {
                    NF64* aX60Qh_350 = (&result_38.values_0);
                    {
                      if  ((*aX60Qh_350) < X60Qii_227) {
                        {
                          (*aX60Qh_350) = X60Qii_227;}}
                      ;
                      returnLabelX60Qh_352: ;}}
                  {
                    {
                      {
                        seq_0_Izimvvd1_ans73xenm sX60Qh_355 = (*(&X60Qii_219)).im_0;
                        {
                          if  ((!(sX60Qh_355.data_0 == NIM_NIL))) {
                            {
                              NI64 iX60Qh_356 = IL64(0);
                              XC2QXB4QlxX60Qh_357: ;
                              NB8 fencedX60Qh_358;
                              {
                                {
                                  fencedX60Qh_358 = NIM_FALSE;
                                  returnLabelX60Qh_361: ;}}
                              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_355.data_0)));
                              seqFenceExit_0_sysvq0asl(fencedX60Qh_358);}}
                          ;
                          returnLabelX60Qh_359: ;}}
                      {
                        seq_0_Izimvvd1_ans73xenm sX60Qh_362 = (*(&X60Qii_219)).re_0;
                        {
                          if  ((!(sX60Qh_362.data_0 == NIM_NIL))) {
                            {
                              NI64 iX60Qh_363 = IL64(0);
                              XC2QXB4QlxX60Qh_364: ;
                              NB8 fencedX60Qh_365;
                              {
                                {
                                  fencedX60Qh_365 = NIM_FALSE;
                                  returnLabelX60Qh_368: ;}}
                              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_362.data_0)));
                              seqFenceExit_0_sysvq0asl(fencedX60Qh_365);}}
                          ;
                          returnLabelX60Qh_366: ;}}
                      returnLabelX60Qh_354: ;}}
                  {
                    {
                      {
                        seq_0_Izimvvd1_ans73xenm sX60Qh_371 = (*(&X60Qii_218)).im_0;
                        {
                          if  ((!(sX60Qh_371.data_0 == NIM_NIL))) {
                            {
                              NI64 iX60Qh_372 = IL64(0);
                              XC2QXB4QlxX60Qh_373: ;
                              NB8 fencedX60Qh_374;
                              {
                                {
                                  fencedX60Qh_374 = NIM_FALSE;
                                  returnLabelX60Qh_377: ;}}
                              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_371.data_0)));
                              seqFenceExit_0_sysvq0asl(fencedX60Qh_374);}}
                          ;
                          returnLabelX60Qh_375: ;}}
                      {
                        seq_0_Izimvvd1_ans73xenm sX60Qh_378 = (*(&X60Qii_218)).re_0;
                        {
                          if  ((!(sX60Qh_378.data_0 == NIM_NIL))) {
                            {
                              NI64 iX60Qh_379 = IL64(0);
                              XC2QXB4QlxX60Qh_380: ;
                              NB8 fencedX60Qh_381;
                              {
                                {
                                  fencedX60Qh_381 = NIM_FALSE;
                                  returnLabelX60Qh_384: ;}}
                              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_378.data_0)));
                              seqFenceExit_0_sysvq0asl(fencedX60Qh_381);}}
                          ;
                          returnLabelX60Qh_382: ;}}
                      returnLabelX60Qh_370: ;}}
                  {
                    {
                      {
                        seq_0_Izimvvd1_ans73xenm sX60Qh_387 = (*(&X60Qii_217)).im_0;
                        {
                          if  ((!(sX60Qh_387.data_0 == NIM_NIL))) {
                            {
                              NI64 iX60Qh_388 = IL64(0);
                              XC2QXB4QlxX60Qh_389: ;
                              NB8 fencedX60Qh_390;
                              {
                                {
                                  fencedX60Qh_390 = NIM_FALSE;
                                  returnLabelX60Qh_393: ;}}
                              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_387.data_0)));
                              seqFenceExit_0_sysvq0asl(fencedX60Qh_390);}}
                          ;
                          returnLabelX60Qh_391: ;}}
                      {
                        seq_0_Izimvvd1_ans73xenm sX60Qh_394 = (*(&X60Qii_217)).re_0;
                        {
                          if  ((!(sX60Qh_394.data_0 == NIM_NIL))) {
                            {
                              NI64 iX60Qh_395 = IL64(0);
                              XC2QXB4QlxX60Qh_396: ;
                              NB8 fencedX60Qh_397;
                              {
                                {
                                  fencedX60Qh_397 = NIM_FALSE;
                                  returnLabelX60Qh_400: ;}}
                              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_394.data_0)));
                              seqFenceExit_0_sysvq0asl(fencedX60Qh_397);}}
                          ;
                          returnLabelX60Qh_398: ;}}
                      returnLabelX60Qh_386: ;}}
                  {
                    {
                      {
                        seq_0_Izimvvd1_ans73xenm sX60Qh_403 = (*(&X60Qii_215)).im_0;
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
                      {
                        seq_0_Izimvvd1_ans73xenm sX60Qh_410 = (*(&X60Qii_215)).re_0;
                        {
                          if  ((!(sX60Qh_410.data_0 == NIM_NIL))) {
                            {
                              NI64 iX60Qh_411 = IL64(0);
                              XC2QXB4QlxX60Qh_412: ;
                              NB8 fencedX60Qh_413;
                              {
                                {
                                  fencedX60Qh_413 = NIM_FALSE;
                                  returnLabelX60Qh_416: ;}}
                              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_410.data_0)));
                              seqFenceExit_0_sysvq0asl(fencedX60Qh_413);}}
                          ;
                          returnLabelX60Qh_414: ;}}
                      returnLabelX60Qh_402: ;}}
                  {
                    {
                      {
                        seq_0_Izimvvd1_ans73xenm sX60Qh_419 = (*(&X60Qii_214)).im_0;
                        {
                          if  ((!(sX60Qh_419.data_0 == NIM_NIL))) {
                            {
                              NI64 iX60Qh_420 = IL64(0);
                              XC2QXB4QlxX60Qh_421: ;
                              NB8 fencedX60Qh_422;
                              {
                                {
                                  fencedX60Qh_422 = NIM_FALSE;
                                  returnLabelX60Qh_425: ;}}
                              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_419.data_0)));
                              seqFenceExit_0_sysvq0asl(fencedX60Qh_422);}}
                          ;
                          returnLabelX60Qh_423: ;}}
                      {
                        seq_0_Izimvvd1_ans73xenm sX60Qh_426 = (*(&X60Qii_214)).re_0;
                        {
                          if  ((!(sX60Qh_426.data_0 == NIM_NIL))) {
                            {
                              NI64 iX60Qh_427 = IL64(0);
                              XC2QXB4QlxX60Qh_428: ;
                              NB8 fencedX60Qh_429;
                              {
                                {
                                  fencedX60Qh_429 = NIM_FALSE;
                                  returnLabelX60Qh_432: ;}}
                              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_426.data_0)));
                              seqFenceExit_0_sysvq0asl(fencedX60Qh_429);}}
                          ;
                          returnLabelX60Qh_430: ;}}
                      returnLabelX60Qh_418: ;}}
                  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_213));}}
              else {
                {
                  Table_0_dectcgkg81 X60Qii_228 = product_0_dectcgkg81((&X60Qii_202), (&X60Qii_211));
                  Table_0_dectcgkg81 X60Qii_229 = times_0_dectcgkg81((&X60Qii_211), (&X60Qii_209));
                  NF64 X60Qii_230 = apart_0_dectcgkg81((&X60Qii_228), (&X60Qii_229));
                  NF64 X60Qii_231 = norm_0_dectcgkg81((&X60Qii_202));
                  NF64 X60Qii_232;
                  {
                    {
                      {
                        if  ((!(X60Qii_230 == 0.0))) {
                          {
                            goto X60QLX60Qh_438;}}
                        ;
                        X60Qii_232 = 0.0;}
                      goto X60QLX60Qh_442;
                      X60QLX60Qh_438: ;
                      {
                        if  (X60Qii_231 == 0.0) {
                          {
                            goto X60QLX60Qh_440;}}
                        ;
                        {
                          NB8 X60QxX60Qh_439 = isNaN_0_ref3e1grm1(X60Qii_230);
                          if  ((!X60QxX60Qh_439)) {
                            {
                              goto X60QLX60Qh_441;}}
                          ;}
                        X60QLX60Qh_440: ;
                        X60Qii_232 = 1e+300;}
                      goto X60QLX60Qh_442;
                      X60QLX60Qh_441: ;
                      {
                        X60Qii_232 = ((NF64)(X60Qii_230 / ((NF64)(((NF64)(X60Qii_231 * ((NF64)n_5))) * eps_5))));}
                      X60QLX60Qh_442: ;
                      returnLabelX60Qh_443: ;}}
                  {
                    NF64* aX60Qh_444 = (&result_38.back_0);
                    {
                      if  ((*aX60Qh_444) < X60Qii_232) {
                        {
                          (*aX60Qh_444) = X60Qii_232;}}
                      ;
                      returnLabelX60Qh_446: ;}}
                  {
                    NI64 X60Qlf_47 = IL64(0);
                    NI64 X60Qii_323 = X60Qlf_47;
                    if  (X60Qii_323 < n_5) {
                      while  (NIM_TRUE) {
                        {
                          {
                            Table_0_dectcgkg81 X60Qii_325 = oneColumn_0_dectcgkg81((&X60Qii_211), X60Qii_323);
                            NF64 X60Qii_326 = fromOne_0_dectcgkg81((&X60Qii_325));
                            NF64 X60Qii_327;
                            {
                              {
                                {
                                  if  ((!(X60Qii_326 == 0.0))) {
                                    {
                                      goto X60QLX60Qh_452;}}
                                  ;
                                  X60Qii_327 = 0.0;}
                                goto X60QLX60Qh_456;
                                X60QLX60Qh_452: ;
                                {
                                  if  (1.0 == 0.0) {
                                    {
                                      goto X60QLX60Qh_454;}}
                                  ;
                                  {
                                    NB8 X60QxX60Qh_453 = isNaN_0_ref3e1grm1(X60Qii_326);
                                    if  ((!X60QxX60Qh_453)) {
                                      {
                                        goto X60QLX60Qh_455;}}
                                    ;}
                                  X60QLX60Qh_454: ;
                                  X60Qii_327 = 1e+300;}
                                goto X60QLX60Qh_456;
                                X60QLX60Qh_455: ;
                                {
                                  X60Qii_327 = ((NF64)(X60Qii_326 / ((NF64)(((NF64)(1.0 * ((NF64)n_5))) * eps_5))));}
                                X60QLX60Qh_456: ;
                                returnLabelX60Qh_457: ;}}
                            {
                              NF64* aX60Qh_458 = (&result_38.square_0);
                              {
                                if  ((*aX60Qh_458) < X60Qii_327) {
                                  {
                                    (*aX60Qh_458) = X60Qii_327;}}
                                ;
                                returnLabelX60Qh_460: ;}}
                            {
                              {
                                {
                                  seq_0_Izimvvd1_ans73xenm sX60Qh_463 = (*(&X60Qii_325)).im_0;
                                  {
                                    if  ((!(sX60Qh_463.data_0 == NIM_NIL))) {
                                      {
                                        NI64 iX60Qh_464 = IL64(0);
                                        XC2QXB4QlxX60Qh_465: ;
                                        NB8 fencedX60Qh_466;
                                        {
                                          {
                                            fencedX60Qh_466 = NIM_FALSE;
                                            returnLabelX60Qh_469: ;}}
                                        dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_463.data_0)));
                                        seqFenceExit_0_sysvq0asl(fencedX60Qh_466);}}
                                    ;
                                    returnLabelX60Qh_467: ;}}
                                {
                                  seq_0_Izimvvd1_ans73xenm sX60Qh_470 = (*(&X60Qii_325)).re_0;
                                  {
                                    if  ((!(sX60Qh_470.data_0 == NIM_NIL))) {
                                      {
                                        NI64 iX60Qh_471 = IL64(0);
                                        XC2QXB4QlxX60Qh_472: ;
                                        NB8 fencedX60Qh_473;
                                        {
                                          {
                                            fencedX60Qh_473 = NIM_FALSE;
                                            returnLabelX60Qh_476: ;}}
                                        dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_470.data_0)));
                                        seqFenceExit_0_sysvq0asl(fencedX60Qh_473);}}
                                    ;
                                    returnLabelX60Qh_474: ;}}
                                returnLabelX60Qh_462: ;}}}
                          X60Qii_323 = ((NI64)(X60Qii_323 + IL64(1)));}
                        if (!(X60Qii_323 < n_5)) break;}}
                    ;
                    X60Qii_324: ;}
                  X60Qii_237: ;
                  NF64 X60Qii_238 = sums_0_dectcgkg81((&X60Qii_202), (&X60Qii_209));
                  NF64 X60Qii_239 = norm_0_dectcgkg81((&X60Qii_202));
                  NF64 X60Qii_240;
                  {
                    {
                      {
                        if  ((!(X60Qii_238 == 0.0))) {
                          {
                            goto X60QLX60Qh_482;}}
                        ;
                        X60Qii_240 = 0.0;}
                      goto X60QLX60Qh_486;
                      X60QLX60Qh_482: ;
                      {
                        if  (X60Qii_239 == 0.0) {
                          {
                            goto X60QLX60Qh_484;}}
                        ;
                        {
                          NB8 X60QxX60Qh_483 = isNaN_0_ref3e1grm1(X60Qii_238);
                          if  ((!X60QxX60Qh_483)) {
                            {
                              goto X60QLX60Qh_485;}}
                          ;}
                        X60QLX60Qh_484: ;
                        X60Qii_240 = 1e+300;}
                      goto X60QLX60Qh_486;
                      X60QLX60Qh_485: ;
                      {
                        X60Qii_240 = ((NF64)(X60Qii_238 / ((NF64)(((NF64)(X60Qii_239 * ((NF64)n_5))) * eps_5))));}
                      X60QLX60Qh_486: ;
                      returnLabelX60Qh_487: ;}}
                  {
                    NF64* aX60Qh_488 = (&result_38.values_0);
                    {
                      if  ((*aX60Qh_488) < X60Qii_240) {
                        {
                          (*aX60Qh_488) = X60Qii_240;}}
                      ;
                      returnLabelX60Qh_490: ;}}
                  if  ((!(result_38.values_0 <= 30.0))) {
                    {
                      wrong_0_dectcgkg81((&result_38), (string_0_sysvq0asl){
                        .bytes_0 = 7809653110349526270ull, .more_0 = (&strlit_0_I14308235060904778426_deci2zzl5)}
                      );}}
                  ;
                  seq_0_Izimvvd1_ans73xenm X60Qii_241;
                  {
                    {
                      X60Qii_241 = (seq_0_Izimvvd1_ans73xenm){
                        .len_0 = IL64(0), .data_0 = NIM_NIL}
                      ;
                      returnLabelX60Qh_496: ;}}
                  {
                    NI64 X60Qlf_49 = IL64(0);
                    NI64 X60Qii_328 = X60Qlf_49;
                    if  (X60Qii_328 < n_5) {
                      while  (NIM_TRUE) {
                        {
                          {
                            RefArray_0_ref3e1grm1 X60Qii_330 = answer_0_ref3e1grm1((&(*c_3)), (string_0_sysvq0asl){
                              .bytes_0 = 8241433813297161726ull, .more_0 = (&strlit_0_I1865361352941282356_dectcgkg81)}
                            );
                            NF64* X60Qii_331;
                            {
                              seq_0_Izimvvd1_ans73xenm* sX60Qh_504 = (&X60Qii_330.f_0);
                              NI64 iX60Qh_505 = ((NI64)(((NI64)(X60Qii_200 * n_5)) + X60Qii_328));
                              {
                                if  ((!(iX60Qh_505 < (*sX60Qh_504).len_0))) {
                                  panic_0_sysvq0asl((string_0_sysvq0asl){
                                    .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
                                  );}
                                ;
                                if  ((!(IL64(0) <= iX60Qh_505))) {
                                  panic_0_sysvq0asl((string_0_sysvq0asl){
                                    .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
                                  );}
                                ;
                                {
                                  {
                                    X60Qii_331 = (&(*(&(*sX60Qh_504))).data_0[iX60Qh_505]);
                                    returnLabelX60Qh_511: ;}}
                                returnLabelX60Qh_507: ;}}
                            NF64 X60Qii_332 = scale2_0_ref3e1grm1((*X60Qii_331), X60Qii_203);
                            {
                              {
                                NB8 fencedX60Qh_514;
                                {
                                  {
                                    fencedX60Qh_514 = NIM_FALSE;
                                    returnLabelX60Qh_523: ;}}
                                NI64 LX60Qh_515 = (*(&X60Qii_241)).len_0;
                                {
                                  NI64 X60QxX60Qh_516;
                                  {
                                    seq_0_Izimvvd1_ans73xenm sX60Qh_524 = (*(&X60Qii_241));
                                    {
                                      if  ((!(sX60Qh_524.data_0 == NIM_NIL))) {
                                        {
                                          NI64 X60QxX60Qh_527 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_524.data_0)));
                                          X60QxX60Qh_516 = X60QxX60Qh_527;}}
                                      else {
                                        {
                                          X60QxX60Qh_516 = IL64(0);}}
                                      ;
                                      returnLabelX60Qh_528: ;}}
                                  if  ((!(X60QxX60Qh_516 < ((NI64)(((NI64)(LX60Qh_515 * sizeof(NF64))) + sizeof(NF64)))))) {
                                    goto X60QLX60Qh_518;}
                                  ;
                                  {
                                    NB8 X60QxX60Qh_517;
                                    {
                                      {
                                        NI64 X60QxX60Qh_532;
                                        {
                                          seq_0_Izimvvd1_ans73xenm sX60Qh_539 = (*(&X60Qii_241));
                                          {
                                            if  ((!(sX60Qh_539.data_0 == NIM_NIL))) {
                                              {
                                                NI64 X60QxX60Qh_542 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_539.data_0)));
                                                X60QxX60Qh_532 = X60QxX60Qh_542;}}
                                            else {
                                              {
                                                X60QxX60Qh_532 = IL64(0);}}
                                            ;
                                            returnLabelX60Qh_543: ;}}
                                        NI64 oldCapX60Qh_533 = ((NI64)_Qlengc_sdiv64(X60QxX60Qh_532, sizeof(NF64)));
                                        NI64 newCapX60Qh_534 = recalcCap_0_sysvq0asl(oldCapX60Qh_533, IL64(1));
                                        NI64 memSizeX60Qh_535;
                                        {
                                          {
                                            NI64 X60QconstRefTempX60Qh_546;
                                            LENGC_OVF_ = __builtin_mul_overflow(newCapX60Qh_534, sizeof(NF64), &X60QconstRefTempX60Qh_546);
                                            memSizeX60Qh_535 = X60QconstRefTempX60Qh_546;
                                            if  (LENGC_OVF_) {
                                              goto XC2QXB4QctX60Qh_548;}
                                            ;
                                            XC2QXB4QczX60Qh_547: ;
                                            if  ((!(((NI64)IL64(4611686018427387903)) < newCapX60Qh_534))) {
                                              goto XC2QXB4QceX60Qh_549;}
                                            ;
                                            XC2QXB4QctX60Qh_548: ;
                                            {
                                              memSizeX60Qh_535 = ((NI64)IL64(9223372036854775807));}
                                            XC2QXB4QceX60Qh_549: ;
                                            returnLabelX60Qh_550: ;}}
                                        void* X60QxX60Qh_536 = realloc_1_sysvq0asl(((void*)((void*)(*(&X60Qii_241)).data_0)), memSizeX60Qh_535);
                                        NF64* pX60Qh_537 = ((NF64*)X60QxX60Qh_536);
                                        if  (pX60Qh_537 == NIM_NIL) {
                                          oomHandler_0_sysvq0asl(memSizeX60Qh_535);
                                          X60QxX60Qh_517 = NIM_FALSE;}
                                        else {
                                          (*(&X60Qii_241)).data_0 = pX60Qh_537;
                                          X60QxX60Qh_517 = NIM_TRUE;}
                                        ;
                                        returnLabelX60Qh_538: ;}}
                                    if  (X60QxX60Qh_517) {
                                      goto X60QLX60Qh_518;}
                                    ;}
                                  seqFenceExit_0_sysvq0asl(fencedX60Qh_514);}
                                goto X60QLX60Qh_520;
                                X60QLX60Qh_518: ;
                                {
                                  (*(&X60Qii_241)).data_0[LX60Qh_515] = X60Qii_332;
                                  NI64* X60QdesugarX60Qh_519 = (&(*(&X60Qii_241)).len_0);
                                  (*X60QdesugarX60Qh_519) = ((NI64)((*X60QdesugarX60Qh_519) + IL64(1)));
                                  seqFenceExit_0_sysvq0asl(fencedX60Qh_514);}
                                X60QLX60Qh_520: ;
                                returnLabelX60Qh_521: ;}}
                            eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_330));}
                          X60Qii_328 = ((NI64)(X60Qii_328 + IL64(1)));}
                        if (!(X60Qii_328 < n_5)) break;}}
                    ;
                    X60Qii_329: ;}
                  X60Qii_246: ;
                  RefArray_0_ref3e1grm1 X60Qii_247 = answer_0_ref3e1grm1((&(*c_3)), (string_0_sysvq0asl){
                    .bytes_0 = 7304685090804098558ull, .more_0 = (&strlit_0_I7623230635545628049_dectcgkg81)}
                  );
                  Table_0_dectcgkg81 X60Qii_248 = tableAt_0_dectcgkg81((&X60Qii_247), X60Qii_200, IL64(1), n_5);
                  Table_0_dectcgkg81 X60Qii_249 = scaled_0_dectcgkg81((&X60Qii_248), X60Qii_203);
                  NF64 X60Qii_250 = fromExact_0_dectcgkg81((&X60Qii_209), (&X60Qii_249), X60Qii_241, n_5, eps_5);
                  {
                    NF64* aX60Qh_551 = (&result_38.values_0);
                    {
                      if  ((*aX60Qh_551) < X60Qii_250) {
                        {
                          (*aX60Qh_551) = X60Qii_250;}}
                      ;
                      returnLabelX60Qh_553: ;}}
                  {
                    {
                      {
                        seq_0_Izimvvd1_ans73xenm sX60Qh_556 = (*(&X60Qii_249)).im_0;
                        {
                          if  ((!(sX60Qh_556.data_0 == NIM_NIL))) {
                            {
                              NI64 iX60Qh_557 = IL64(0);
                              XC2QXB4QlxX60Qh_558: ;
                              NB8 fencedX60Qh_559;
                              {
                                {
                                  fencedX60Qh_559 = NIM_FALSE;
                                  returnLabelX60Qh_562: ;}}
                              dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_556.data_0)));
                              seqFenceExit_0_sysvq0asl(fencedX60Qh_559);}}
                          ;
                          returnLabelX60Qh_560: ;}}
                      eQdestroy_1_Ittbaxj1_ans73xenm((*(&X60Qii_249)).re_0);
                      returnLabelX60Qh_555: ;}}
                  {
                    {
                      eQdestroy_1_Ittbaxj1_ans73xenm((*(&X60Qii_248)).im_0);
                      eQdestroy_1_Ittbaxj1_ans73xenm((*(&X60Qii_248)).re_0);
                      returnLabelX60Qh_564: ;}}
                  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_247));
                  eQdestroy_1_Ittbaxj1_ans73xenm(X60Qii_241);
                  {
                    {
                      eQdestroy_1_Ittbaxj1_ans73xenm((*(&X60Qii_229)).im_0);
                      eQdestroy_1_Ittbaxj1_ans73xenm((*(&X60Qii_229)).re_0);
                      returnLabelX60Qh_566: ;}}
                  eQdestroyQ_SX54ableX2e0X2edectcgkg81_0_dectcgkg81((&X60Qii_228));}}
              ;
              eQdestroyQ_SX54ableX2e0X2edectcgkg81_0_dectcgkg81((&X60Qii_211));
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_210));
              eQdestroyQ_SX54ableX2e0X2edectcgkg81_0_dectcgkg81((&X60Qii_209));
              eQdestroyQ_SX54ableX2e0X2edectcgkg81_0_dectcgkg81((&X60Qii_208));
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_207));}
            goto X60Qii_322;
            X60Qii_251: ;
            {
              NB8 X60Qii_252 = eqQ_21_sysvq0asl((*c_3).function_0, (string_0_sysvq0asl){
                .bytes_0 = 1685484291ull, .more_0 = NIM_NIL}
              );
              if  ((!X60Qii_252)) {
                {
                  goto X60Qii_285;}}
              ;
              RefArray_0_ref3e1grm1 X60Qii_253 = partOf_0_dectcgkg81(got_3, (string_0_sysvq0asl){
                .bytes_0 = 21761ull, .more_0 = NIM_NIL}
              );
              seq_0_Iotb7mc_alg6wab0a X60Qii_254 = X60Qii_253.shape_0;
              eQwasMoved_1_Ia0kll01_alg6wab0a((&X60Qii_253.shape_0));
              RefArray_0_ref3e1grm1 X60Qii_255 = partOf_0_dectcgkg81(got_3, (string_0_sysvq0asl){
                .bytes_0 = 6837762ull, .more_0 = NIM_NIL}
              );
              seq_0_Iotb7mc_alg6wab0a X60Qii_256 = X60Qii_255.shape_0;
              eQwasMoved_1_Ia0kll01_alg6wab0a((&X60Qii_255.shape_0));
              RefArray_0_ref3e1grm1 X60Qii_257 = partOf_0_dectcgkg81(got_3, (string_0_sysvq0asl){
                .bytes_0 = 21761ull, .more_0 = NIM_NIL}
              );
              NI64* X60Qii_258 = getQ_8_Ii9b88k_ans73xenm((&X60Qii_254), ((NI64)(nd_0 - IL64(1))));
              Table_0_dectcgkg81 X60Qii_259 = tableAt_0_dectcgkg81((&X60Qii_257), X60Qii_200, m_1, (*X60Qii_258));
              RefArray_0_ref3e1grm1 X60Qii_260 = partOf_0_dectcgkg81(got_3, (string_0_sysvq0asl){
                .bytes_0 = 6837762ull, .more_0 = NIM_NIL}
              );
              NI64* X60Qii_261 = getQ_8_Ii9b88k_ans73xenm((&X60Qii_256), ((NI64)(nd_0 - IL64(2))));
              Table_0_dectcgkg81 X60Qii_262 = tableAt_0_dectcgkg81((&X60Qii_260), X60Qii_200, (*X60Qii_261), n_5);
              RefArray_0_ref3e1grm1 X60Qii_263 = partOf_0_dectcgkg81(got_3, (string_0_sysvq0asl){
                .bytes_0 = 21249ull, .more_0 = NIM_NIL}
              );
              Table_0_dectcgkg81 X60Qii_264 = tableAt_0_dectcgkg81((&X60Qii_263), X60Qii_200, IL64(1), small_0);
              Table_0_dectcgkg81 X60Qii_265 = scaled_0_dectcgkg81((&X60Qii_264), X60Qii_203);
              RefArray_0_ref3e1grm1 X60Qii_266 = answer_0_ref3e1grm1((&(*c_3)), (string_0_sysvq0asl){
                .bytes_0 = 21249ull, .more_0 = NIM_NIL}
              );
              Table_0_dectcgkg81 X60Qii_267 = tableAt_0_dectcgkg81((&X60Qii_266), X60Qii_200, IL64(1), small_0);
              Table_0_dectcgkg81 X60Qii_268 = scaled_0_dectcgkg81((&X60Qii_267), X60Qii_203);
              NB8 X60Qii_269 = inOrder_0_dectcgkg81((&X60Qii_265), NIM_FALSE, NIM_TRUE);
              if  ((!X60Qii_269)) {
                {
                  wrong_0_dectcgkg81((&result_38), (string_0_sysvq0asl){
                    .bytes_0 = 7809653110349526270ull, .more_0 = (&strlit_0_I18102645703041790676_deci2zzl5)}
                  );}}
              ;
              Table_0_dectcgkg81 X60Qii_270 = columns_0_dectcgkg81((&X60Qii_259), small_0);
              Table_0_dectcgkg81 X60Qii_271 = times_0_dectcgkg81((&X60Qii_270), (&X60Qii_265));
              Table_0_dectcgkg81 X60Qii_272 = rowsOf_0_dectcgkg81((&X60Qii_262), small_0);
              Table_0_dectcgkg81 X60Qii_273 = product_0_dectcgkg81((&X60Qii_271), (&X60Qii_272));
              NF64 X60Qii_274 = apart_0_dectcgkg81((&X60Qii_273), (&X60Qii_202));
              NF64 X60Qii_275 = norm_0_dectcgkg81((&X60Qii_202));
              NF64 X60Qii_276 = roundings_0_dectcgkg81(X60Qii_274, X60Qii_275, large_0, eps_5);
              raise1_0_dectcgkg81((&result_38.back_0), X60Qii_276);
              NF64 X60Qii_277 = fromOne_0_dectcgkg81((&X60Qii_259));
              NF64 X60Qii_278 = roundings_0_dectcgkg81(X60Qii_277, 1.0, m_1, eps_5);
              raise1_0_dectcgkg81((&result_38.square_0), X60Qii_278);
              Table_0_dectcgkg81 X60Qii_279 = turnedOver_0_dectcgkg81((&X60Qii_262));
              NF64 X60Qii_280 = fromOne_0_dectcgkg81((&X60Qii_279));
              NF64 X60Qii_281 = roundings_0_dectcgkg81(X60Qii_280, 1.0, n_5, eps_5);
              raise1_0_dectcgkg81((&result_38.square_0), X60Qii_281);
              NF64 X60Qii_282 = largest_0_dectcgkg81((&X60Qii_265), (&X60Qii_268));
              NF64 X60Qii_283 = norm_0_dectcgkg81((&X60Qii_202));
              NF64 X60Qii_284 = roundings_0_dectcgkg81(X60Qii_282, X60Qii_283, large_0, eps_5);
              raise1_0_dectcgkg81((&result_38.values_0), X60Qii_284);
              eQdestroyQ_SX54ableX2e0X2edectcgkg81_0_dectcgkg81((&X60Qii_279));
              eQdestroyQ_SX54ableX2e0X2edectcgkg81_0_dectcgkg81((&X60Qii_273));
              eQdestroyQ_SX54ableX2e0X2edectcgkg81_0_dectcgkg81((&X60Qii_272));
              eQdestroyQ_SX54ableX2e0X2edectcgkg81_0_dectcgkg81((&X60Qii_271));
              eQdestroyQ_SX54ableX2e0X2edectcgkg81_0_dectcgkg81((&X60Qii_270));
              eQdestroyQ_SX54ableX2e0X2edectcgkg81_0_dectcgkg81((&X60Qii_268));
              eQdestroyQ_SX54ableX2e0X2edectcgkg81_0_dectcgkg81((&X60Qii_267));
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_266));
              eQdestroyQ_SX54ableX2e0X2edectcgkg81_0_dectcgkg81((&X60Qii_265));
              eQdestroyQ_SX54ableX2e0X2edectcgkg81_0_dectcgkg81((&X60Qii_264));
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_263));
              eQdestroyQ_SX54ableX2e0X2edectcgkg81_0_dectcgkg81((&X60Qii_262));
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_260));
              eQdestroyQ_SX54ableX2e0X2edectcgkg81_0_dectcgkg81((&X60Qii_259));
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_257));
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_256);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_255));
              eQdestroy_1_Iez2nr5_alg6wab0a(X60Qii_254);
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_253));}
            goto X60Qii_322;
            X60Qii_285: ;
            {
              NB8 X60Qii_286 = eqQ_21_sysvq0asl((*c_3).function_0, (string_0_sysvq0asl){
                .bytes_0 = 7500034ull, .more_0 = NIM_NIL}
              );
              if  ((!X60Qii_286)) {
                {
                  goto X60Qii_302;}}
              ;
              RefArray_0_ref3e1grm1 X60Qii_287 = partOf_0_dectcgkg81(got_3, (string_0_sysvq0asl){
                .bytes_0 = 20737ull, .more_0 = NIM_NIL}
              );
              NI64* X60Qii_288 = getQ_8_Ii9b88k_ans73xenm((&X60Qii_287.shape_0), ((NI64)(nd_0 - IL64(1))));
              NI64 X60Qii_289 = (*X60Qii_288);
              RefArray_0_ref3e1grm1 X60Qii_290 = partOf_0_dectcgkg81(got_3, (string_0_sysvq0asl){
                .bytes_0 = 20737ull, .more_0 = NIM_NIL}
              );
              Table_0_dectcgkg81 X60Qii_291 = tableAt_0_dectcgkg81((&X60Qii_290), X60Qii_200, m_1, X60Qii_289);
              RefArray_0_ref3e1grm1 X60Qii_292 = partOf_0_dectcgkg81(got_3, (string_0_sysvq0asl){
                .bytes_0 = 20993ull, .more_0 = NIM_NIL}
              );
              Table_0_dectcgkg81 X60Qii_293 = tableAt_0_dectcgkg81((&X60Qii_292), X60Qii_200, X60Qii_289, n_5);
              Table_0_dectcgkg81 X60Qii_294 = scaled_0_dectcgkg81((&X60Qii_293), X60Qii_203);
              NB8 X60Qii_295 = isTriangle_0_dectcgkg81((&X60Qii_294), NIM_TRUE);
              if  ((!X60Qii_295)) {
                {
                  wrong_0_dectcgkg81((&result_38), (string_0_sysvq0asl){
                    .bytes_0 = 8029390865705227006ull, .more_0 = (&strlit_0_I8996792782586643211_deci2zzl5)}
                  );}}
              ;
              Table_0_dectcgkg81 X60Qii_296 = product_0_dectcgkg81((&X60Qii_291), (&X60Qii_294));
              NF64 X60Qii_297 = apart_0_dectcgkg81((&X60Qii_296), (&X60Qii_202));
              NF64 X60Qii_298 = norm_0_dectcgkg81((&X60Qii_202));
              NF64 X60Qii_299 = roundings_0_dectcgkg81(X60Qii_297, X60Qii_298, large_0, eps_5);
              raise1_0_dectcgkg81((&result_38.back_0), X60Qii_299);
              NF64 X60Qii_300 = fromOne_0_dectcgkg81((&X60Qii_291));
              NF64 X60Qii_301 = roundings_0_dectcgkg81(X60Qii_300, 1.0, m_1, eps_5);
              raise1_0_dectcgkg81((&result_38.square_0), X60Qii_301);
              eQdestroyQ_SX54ableX2e0X2edectcgkg81_0_dectcgkg81((&X60Qii_296));
              eQdestroyQ_SX54ableX2e0X2edectcgkg81_0_dectcgkg81((&X60Qii_294));
              eQdestroyQ_SX54ableX2e0X2edectcgkg81_0_dectcgkg81((&X60Qii_293));
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_292));
              eQdestroyQ_SX54ableX2e0X2edectcgkg81_0_dectcgkg81((&X60Qii_291));
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_290));
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_287));}
            goto X60Qii_322;
            X60Qii_302: ;
            {
              NB8 X60Qii_303 = eqQ_21_sysvq0asl((*c_3).function_0, (string_0_sysvq0asl){
                .bytes_0 = 7742643700780000254ull, .more_0 = (&strlit_0_I7174888996564582005_deceqey121)}
              );
              if  ((!X60Qii_303)) {
                {
                  goto X60Qii_320;}}
              ;
              RefArg_0_ref3e1grm1 X60Qii_304 = arg_0_ref3e1grm1((&(*c_3)), (string_0_sysvq0asl){
                .bytes_0 = 125780003681541ull, .more_0 = NIM_NIL}
              );
              NB8 X60Qii_305 = X60Qii_304.boolValue_0;
              RefArray_0_ref3e1grm1 X60Qii_306 = partOf_0_dectcgkg81(got_3, (string_0_sysvq0asl){
                .bytes_0 = 19457ull, .more_0 = NIM_NIL}
              );
              Table_0_dectcgkg81 X60Qii_307 = tableAt_0_dectcgkg81((&X60Qii_306), X60Qii_200, n_5, n_5);
              NB8 X60Qii_308 = isTriangle_0_dectcgkg81((&X60Qii_307), X60Qii_305);
              if  ((!X60Qii_308)) {
                {
                  wrong_0_dectcgkg81((&result_38), (string_0_sysvq0asl){
                    .bytes_0 = 8029390865705225470ull, .more_0 = (&strlit_0_I8578558825622244911_dectcgkg81)}
                  );}}
              ;
              {
                NI64 X60Qlf_51 = IL64(0);
                NI64 X60Qii_333 = X60Qlf_51;
                if  (X60Qii_333 < n_5) {
                  while  (NIM_TRUE) {
                    {
                      {
                        {
                          NF64* X60Qii_335 = getQ_8_Icpmxdm_ans73xenm((&X60Qii_307.re_0), ((NI64)(((NI64)(X60Qii_333 * n_5)) + X60Qii_333)));
                          if  ((!(0.0 < (*X60Qii_335)))) {
                            {
                              goto X60Qii_337;}}
                          ;
                          {
                            NF64* X60Qii_336 = getQ_8_Icpmxdm_ans73xenm((&X60Qii_307.im_0), ((NI64)(((NI64)(X60Qii_333 * n_5)) + X60Qii_333)));
                            if  ((*X60Qii_336) == 0.0) {
                              {
                                goto X60Qii_338;}}
                            ;}
                          X60Qii_337: ;
                          wrong_0_dectcgkg81((&result_38), (string_0_sysvq0asl){
                            .bytes_0 = 7019251584536704254ull, .more_0 = (&strlit_0_I15643035313941278940_deci2zzl5)}
                          );}
                        X60Qii_338: ;}
                      X60Qii_333 = ((NI64)(X60Qii_333 + IL64(1)));}
                    if (!(X60Qii_333 < n_5)) break;}}
                ;
                X60Qii_334: ;}
              X60Qii_314: ;
              if  (X60Qii_305) {
                {
                  Table_0_dectcgkg81 X60Qlhs_21 = turnedOver_0_dectcgkg81((&X60Qii_307));
                  eQdestroyQ_SX54ableX2e0X2edectcgkg81_0_dectcgkg81((&X60Qii_307));
                  X60Qii_307 = X60Qlhs_21;}}
              ;
              Table_0_dectcgkg81 X60Qlhs_22 = scaled_0_dectcgkg81((&X60Qii_307), ((NI64)(X60Qii_203 / IL64(2))));
              eQdestroyQ_SX54ableX2e0X2edectcgkg81_0_dectcgkg81((&X60Qii_307));
              X60Qii_307 = X60Qlhs_22;
              Table_0_dectcgkg81 X60Qlhs_23 = lowerHalf_0_dectcgkg81((&X60Qii_202));
              eQdestroyQ_SX54ableX2e0X2edectcgkg81_0_dectcgkg81((&X60Qii_202));
              X60Qii_202 = X60Qlhs_23;
              Table_0_dectcgkg81 X60Qii_315 = turnedOver_0_dectcgkg81((&X60Qii_307));
              Table_0_dectcgkg81 X60Qii_316 = product_0_dectcgkg81((&X60Qii_307), (&X60Qii_315));
              NF64 X60Qii_317 = apart_0_dectcgkg81((&X60Qii_316), (&X60Qii_202));
              NF64 X60Qii_318 = norm_0_dectcgkg81((&X60Qii_202));
              NF64 X60Qii_319 = roundings_0_dectcgkg81(X60Qii_317, X60Qii_318, n_5, eps_5);
              raise1_0_dectcgkg81((&result_38.back_0), X60Qii_319);
              eQdestroyQ_SX54ableX2e0X2edectcgkg81_0_dectcgkg81((&X60Qii_316));
              eQdestroyQ_SX54ableX2e0X2edectcgkg81_0_dectcgkg81((&X60Qii_315));
              eQdestroyQ_SX54ableX2e0X2edectcgkg81_0_dectcgkg81((&X60Qii_307));
              eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_306));
              eQdestroyQ_SX52efX41rgX2e0X2eref3e1grm1_0_ref3e1grm1((&X60Qii_304));}
            goto X60Qii_322;
            X60Qii_320: ;
            {
              string_0_sysvq0asl X60Qii_321 = ampQ_3_sysvq0asl((string_0_sysvq0asl){
                .bytes_0 = 2340008645668859646ull, .more_0 = (&strlit_0_I974866858075250819_dectcgkg81)}
              , (*c_3).function_0);
              wrong_0_dectcgkg81((&result_38), X60Qii_321);
              nimStrDestroy(X60Qii_321);}
            X60Qii_322: ;
            eQdestroyQ_SX54ableX2e0X2edectcgkg81_0_dectcgkg81((&X60Qii_202));}
          X60Qii_200 = ((NI64)(X60Qii_200 + IL64(1)));}
        if (!(X60Qii_200 < tables_0)) break;}}
    ;
    X60Qii_201: ;}
  XC2QXB4Qlx_7: ;
  if  ((!(result_38.back_0 <= 30.0))) {
    {
      wrong_0_dectcgkg81((&result_38), (string_0_sysvq0asl){
        .bytes_0 = 8241992077507327230ull, .more_0 = (&strlit_0_I17461093660662964235_deci2zzl5)}
      );}}
  ;
  if  ((!(result_38.square_0 <= 30.0))) {
    {
      string_0_sysvq0asl X60Qx_380;
      nimStrWasMoved((&X60Qx_380));
      NB8 X60Qx_381 = eqQ_21_sysvq0asl((*c_3).function_0, (string_0_sysvq0asl){
        .bytes_0 = 1734960387ull, .more_0 = NIM_NIL}
      );
      if  (X60Qx_381) {
        {
          X60Qx_380 = (string_0_sysvq0asl){
            .bytes_0 = 8031153322933117438ull, .more_0 = (&strlit_0_I3168175169437045975_deci2zzl5)}
          ;}}
      else {
        {
          X60Qx_380 = (string_0_sysvq0asl){
            .bytes_0 = 7162260663915017470ull, .more_0 = (&strlit_0_I7746548203227300673_deci2zzl5)}
          ;}}
      ;
      wrong_0_dectcgkg81((&result_38), X60Qx_380);
      nimStrDestroy(X60Qx_380);}}
  ;
  if  ((!(result_38.values_0 <= 30.0))) {
    {
      string_0_sysvq0asl X60Qx_382;
      nimStrWasMoved((&X60Qx_382));
      NB8 X60Qx_383 = eqQ_21_sysvq0asl((*c_3).function_0, (string_0_sysvq0asl){
        .bytes_0 = 1734960387ull, .more_0 = NIM_NIL}
      );
      if  (X60Qx_383) {
        {
          X60Qx_382 = (string_0_sysvq0asl){
            .bytes_0 = 7310868735955329534ull, .more_0 = (&strlit_0_I8100688190045902549_deci2zzl5)}
          ;}}
      else {
        {
          X60Qx_382 = (string_0_sysvq0asl){
            .bytes_0 = 7809653110349526270ull, .more_0 = (&strlit_0_I11917879645440521488_deci2zzl5)}
          ;}}
      ;
      wrong_0_dectcgkg81((&result_38), X60Qx_382);
      nimStrDestroy(X60Qx_382);}}
  ;
  nimStrDestroy(X60Qx_256);
  eQdestroyQ_SX52efX41rrayX2e0X2eref3e1grm1_0_ref3e1grm1((&x_7));
  eQdestroy_1_Ivioh0a_alg6wab0a(X60Qx_246);
  return result_38;}
seq_0_Ixdx2fh1_alg6wab0a atQ_0_If5lxvm_dectcgkg81(X60Qt_0_IAarraySstringX2e0X2esysvq0aslS9_dectcgkg81 a_28){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Ixdx2fh1_alg6wab0a result_39;
  {
    NI64 sizeX60QbX60Qh_567 = ((NI64)(((NI64)(((NI64)((NI64)IL64(8))) - ((NI64)((NI64)IL64(0))))) + IL64(1)));
    {
      if  (sizeX60QbX60Qh_567 == IL64(0)) {
        result_39 = (seq_0_Ixdx2fh1_alg6wab0a){
          .len_0 = sizeX60QbX60Qh_567, .data_0 = NIM_NIL}
        ;}
      else {
        NI64 memSizeX60Qh_569;
        {
          {
            NI64 X60QconstRefTempX60Qh_575;
            LENGC_OVF_ = __builtin_mul_overflow(sizeX60QbX60Qh_567, sizeof(string_0_sysvq0asl), &X60QconstRefTempX60Qh_575);
            memSizeX60Qh_569 = X60QconstRefTempX60Qh_575;
            if  (LENGC_OVF_) {
              goto XC2QXB4QctX60Qh_577;}
            ;
            XC2QXB4QczX60Qh_576: ;
            if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60QbX60Qh_567))) {
              goto XC2QXB4QceX60Qh_578;}
            ;
            XC2QXB4QctX60Qh_577: ;
            {
              memSizeX60Qh_569 = ((NI64)IL64(9223372036854775807));}
            XC2QXB4QceX60Qh_578: ;
            returnLabelX60Qh_579: ;}}
        void* X60QxX60Qh_570 = alloc_1_sysvq0asl(memSizeX60Qh_569);
        result_39 = (seq_0_Ixdx2fh1_alg6wab0a){
          .len_0 = sizeX60QbX60Qh_567, .data_0 = ((string_0_sysvq0asl*)X60QxX60Qh_570)}
        ;
        if  ((!(result_39.data_0 == NIM_NIL))) {
          string_0_sysvq0asl X60QxX60Qh_571 = (string_0_sysvq0asl){
            .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
          ;}
        else {
          result_39.len_0 = IL64(0);
          oomHandler_0_sysvq0asl(memSizeX60Qh_569);}
        ;}
      ;
      returnLabelX60Qh_572: ;}}
  if  ((!(result_39.data_0 == NIM_NIL))) {
    NI64 i_14 = IL64(0);
    if  (i_14 < ((NI64)(((NI64)(((NI64)((NI64)IL64(8))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))) {
      while  (NIM_TRUE) {
        result_39.data_0[i_14] = a_28.a[((NI)((NI64)(i_14 + ((NI64)((NI64)IL64(0))))))];
        i_14 = ((NI64)(i_14 + IL64(1)));
        if (!(i_14 < ((NI64)(((NI64)(((NI64)((NI64)IL64(8))) - ((NI64)((NI64)IL64(0))))) + IL64(1))))) break;}}
    ;
    XC2QXB4Qlx_1: ;}
  else {
    {
      {
        NI idxX60Qh_581 = IL64(0);
        if  (idxX60Qh_581 < IL64(9)) {
          while  (NIM_TRUE) {
            nimStrDestroy((*(&a_28)).a[idxX60Qh_581]);
            idxX60Qh_581 = ((NI)(idxX60Qh_581 + IL64(1)));
            if (!(idxX60Qh_581 < IL64(9))) break;}}
        ;
        XC2QXB4QlxX60Qh_582: ;
        returnLabelX60Qh_583: ;}}}
  ;
  return result_39;}
seq_0_Ixdx2fh1_alg6wab0a atQ_0_Ifpvyyi_dectcgkg81(X60Qt_0_IAarraySstringX2e0X2esysvq0aslS2_dectcgkg81 a_29){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Ixdx2fh1_alg6wab0a result_40;
  {
    NI64 sizeX60QbX60Qh_584 = ((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1)));
    {
      if  (sizeX60QbX60Qh_584 == IL64(0)) {
        result_40 = (seq_0_Ixdx2fh1_alg6wab0a){
          .len_0 = sizeX60QbX60Qh_584, .data_0 = NIM_NIL}
        ;}
      else {
        NI64 memSizeX60Qh_586;
        {
          {
            NI64 X60QconstRefTempX60Qh_592;
            LENGC_OVF_ = __builtin_mul_overflow(sizeX60QbX60Qh_584, sizeof(string_0_sysvq0asl), &X60QconstRefTempX60Qh_592);
            memSizeX60Qh_586 = X60QconstRefTempX60Qh_592;
            if  (LENGC_OVF_) {
              goto XC2QXB4QctX60Qh_594;}
            ;
            XC2QXB4QczX60Qh_593: ;
            if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60QbX60Qh_584))) {
              goto XC2QXB4QceX60Qh_595;}
            ;
            XC2QXB4QctX60Qh_594: ;
            {
              memSizeX60Qh_586 = ((NI64)IL64(9223372036854775807));}
            XC2QXB4QceX60Qh_595: ;
            returnLabelX60Qh_596: ;}}
        void* X60QxX60Qh_587 = alloc_1_sysvq0asl(memSizeX60Qh_586);
        result_40 = (seq_0_Ixdx2fh1_alg6wab0a){
          .len_0 = sizeX60QbX60Qh_584, .data_0 = ((string_0_sysvq0asl*)X60QxX60Qh_587)}
        ;
        if  ((!(result_40.data_0 == NIM_NIL))) {
          string_0_sysvq0asl X60QxX60Qh_588 = (string_0_sysvq0asl){
            .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
          ;}
        else {
          result_40.len_0 = IL64(0);
          oomHandler_0_sysvq0asl(memSizeX60Qh_586);}
        ;}
      ;
      returnLabelX60Qh_589: ;}}
  if  ((!(result_40.data_0 == NIM_NIL))) {
    NI64 i_15 = IL64(0);
    if  (i_15 < ((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1)))) {
      while  (NIM_TRUE) {
        result_40.data_0[i_15] = a_29.a[((NI)((NI64)(i_15 + ((NI64)((NI64)IL64(0))))))];
        i_15 = ((NI64)(i_15 + IL64(1)));
        if (!(i_15 < ((NI64)(((NI64)(((NI64)((NI64)IL64(1))) - ((NI64)((NI64)IL64(0))))) + IL64(1))))) break;}}
    ;
    XC2QXB4Qlx_1: ;}
  else {
    {
      {
        NI idxX60Qh_598 = IL64(0);
        if  (idxX60Qh_598 < IL64(2)) {
          while  (NIM_TRUE) {
            nimStrDestroy((*(&a_29)).a[idxX60Qh_598]);
            idxX60Qh_598 = ((NI)(idxX60Qh_598 + IL64(1)));
            if (!(idxX60Qh_598 < IL64(2))) break;}}
        ;
        XC2QXB4QlxX60Qh_599: ;
        returnLabelX60Qh_600: ;}}}
  ;
  return result_40;}
static inline seq_0_Iotb7mc_alg6wab0a newSeqUninit_0_I7whkjh1X60Qbody_0_dectcgkg81(NI64 sizeX60Qb_5){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Iotb7mc_alg6wab0a result_41;
  if  (sizeX60Qb_5 == IL64(0)) {
    result_41 = (seq_0_Iotb7mc_alg6wab0a){
      .len_0 = sizeX60Qb_5, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_0;
    {
      {
        NI64 X60QconstRefTempX60Qh_603;
        LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qb_5, sizeof(NI64), &X60QconstRefTempX60Qh_603);
        memSize_0 = X60QconstRefTempX60Qh_603;
        if  (LENGC_OVF_) {
          goto XC2QXB4QctX60Qh_605;}
        ;
        XC2QXB4QczX60Qh_604: ;
        if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qb_5))) {
          goto XC2QXB4QceX60Qh_606;}
        ;
        XC2QXB4QctX60Qh_605: ;
        {
          memSize_0 = ((NI64)IL64(9223372036854775807));}
        XC2QXB4QceX60Qh_606: ;
        returnLabelX60Qh_607: ;}}
    void* X60Qx_384 = alloc_1_sysvq0asl(memSize_0);
    result_41 = (seq_0_Iotb7mc_alg6wab0a){
      .len_0 = sizeX60Qb_5, .data_0 = ((NI64*)X60Qx_384)}
    ;
    if  ((!(result_41.data_0 == NIM_NIL))) {
      string_0_sysvq0asl X60Qx_385 = (string_0_sysvq0asl){
        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
      ;}
    else {
      result_41.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_0);}
    ;}
  ;
  return result_41;}
static inline seq_0_Izimvvd1_ans73xenm newSeqUninit_0_I02czk9X60Qbody_0_dectcgkg81(NI64 sizeX60Qb_7){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Izimvvd1_ans73xenm result_42;
  if  (sizeX60Qb_7 == IL64(0)) {
    result_42 = (seq_0_Izimvvd1_ans73xenm){
      .len_0 = sizeX60Qb_7, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_1;
    {
      {
        NI64 X60QconstRefTempX60Qh_623;
        LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qb_7, sizeof(NF64), &X60QconstRefTempX60Qh_623);
        memSize_1 = X60QconstRefTempX60Qh_623;
        if  (LENGC_OVF_) {
          goto XC2QXB4QctX60Qh_625;}
        ;
        XC2QXB4QczX60Qh_624: ;
        if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qb_7))) {
          goto XC2QXB4QceX60Qh_626;}
        ;
        XC2QXB4QctX60Qh_625: ;
        {
          memSize_1 = ((NI64)IL64(9223372036854775807));}
        XC2QXB4QceX60Qh_626: ;
        returnLabelX60Qh_627: ;}}
    void* X60Qx_386 = alloc_1_sysvq0asl(memSize_1);
    result_42 = (seq_0_Izimvvd1_ans73xenm){
      .len_0 = sizeX60Qb_7, .data_0 = ((NF64*)X60Qx_386)}
    ;
    if  ((!(result_42.data_0 == NIM_NIL))) {
      string_0_sysvq0asl X60Qx_387 = (string_0_sysvq0asl){
        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
      ;}
    else {
      result_42.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_1);}
    ;}
  ;
  return result_42;}
static inline seq_0_Ijmiee61_con0ljxz8 newSeqUninit_0_Igtmzv6X60Qbody_0_dectcgkg81(NI64 sizeX60Qb_9){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Ijmiee61_con0ljxz8 result_43;
  if  (sizeX60Qb_9 == IL64(0)) {
    result_43 = (seq_0_Ijmiee61_con0ljxz8){
      .len_0 = sizeX60Qb_9, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_2;
    {
      {
        NI64 X60QconstRefTempX60Qh_643;
        LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qb_9, sizeof(NU64), &X60QconstRefTempX60Qh_643);
        memSize_2 = X60QconstRefTempX60Qh_643;
        if  (LENGC_OVF_) {
          goto XC2QXB4QctX60Qh_645;}
        ;
        XC2QXB4QczX60Qh_644: ;
        if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qb_9))) {
          goto XC2QXB4QceX60Qh_646;}
        ;
        XC2QXB4QctX60Qh_645: ;
        {
          memSize_2 = ((NI64)IL64(9223372036854775807));}
        XC2QXB4QceX60Qh_646: ;
        returnLabelX60Qh_647: ;}}
    void* X60Qx_388 = alloc_1_sysvq0asl(memSize_2);
    result_43 = (seq_0_Ijmiee61_con0ljxz8){
      .len_0 = sizeX60Qb_9, .data_0 = ((NU64*)X60Qx_388)}
    ;
    if  ((!(result_43.data_0 == NIM_NIL))) {
      string_0_sysvq0asl X60Qx_389 = (string_0_sysvq0asl){
        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
      ;}
    else {
      result_43.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_2);}
    ;}
  ;
  return result_43;}
static inline NF64* getQ_8_IcpmxdmX60Qbody_0_dectcgkg81(seq_0_Izimvvd1_ans73xenm* sX60Qb_20, NI64 iX60Qb_16){
  NF64* result_44;
  result_44 = (&(*sX60Qb_20).data_0[iX60Qb_16]);
  return result_44;}
static inline void putQ_8_I2kr6wk1X60Qbody_0_dectcgkg81(seq_0_Izimvvd1_ans73xenm* sX60Qb_21, NI64 iX60Qb_17, NF64 elemX60Qb_6){
  (*sX60Qb_21).data_0[iX60Qb_17] = elemX60Qb_6;}
static inline seq_0_Iflf8jf1_con0ljxz8 newSeqUninit_0_I5mozxi1X60Qbody_0_dectcgkg81(NI64 sizeX60Qb_11){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Iflf8jf1_con0ljxz8 result_61;
  if  (sizeX60Qb_11 == IL64(0)) {
    result_61 = (seq_0_Iflf8jf1_con0ljxz8){
      .len_0 = sizeX60Qb_11, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_3;
    {
      {
        NI64 X60QconstRefTempX60Qh_738;
        LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qb_11, sizeof(NB8), &X60QconstRefTempX60Qh_738);
        memSize_3 = X60QconstRefTempX60Qh_738;
        if  (LENGC_OVF_) {
          goto XC2QXB4QctX60Qh_740;}
        ;
        XC2QXB4QczX60Qh_739: ;
        if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qb_11))) {
          goto XC2QXB4QceX60Qh_741;}
        ;
        XC2QXB4QctX60Qh_740: ;
        {
          memSize_3 = ((NI64)IL64(9223372036854775807));}
        XC2QXB4QceX60Qh_741: ;
        returnLabelX60Qh_742: ;}}
    void* X60Qx_407 = alloc_1_sysvq0asl(memSize_3);
    result_61 = (seq_0_Iflf8jf1_con0ljxz8){
      .len_0 = sizeX60Qb_11, .data_0 = ((NB8*)X60Qx_407)}
    ;
    if  ((!(result_61.data_0 == NIM_NIL))) {
      string_0_sysvq0asl X60Qx_408 = (string_0_sysvq0asl){
        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
      ;}
    else {
      result_61.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_3);}
    ;}
  ;
  return result_61;}
static inline void add_0_Irnc3p1_dectcgkg81(seq_0_Iflf8jf1_con0ljxz8* s_32, NB8 elem_8){
  NB8 LENGC_OVF_ = NIM_FALSE;
  NB8 fenced_2;
  {
    {
      fenced_2 = NIM_FALSE;
      returnLabelX60Qh_757: ;}}
  NI64 L_2 = (*s_32).len_0;
  {
    NI64 X60Qx_411;
    {
      seq_0_Iflf8jf1_con0ljxz8 sX60Qh_758 = (*s_32);
      {
        if  ((!(sX60Qh_758.data_0 == NIM_NIL))) {
          {
            NI64 X60QxX60Qh_761 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_758.data_0)));
            X60Qx_411 = X60QxX60Qh_761;}}
        else {
          {
            X60Qx_411 = IL64(0);}}
        ;
        returnLabelX60Qh_762: ;}}
    if  ((!(X60Qx_411 < ((NI64)(((NI64)(L_2 * sizeof(NB8))) + sizeof(NB8)))))) {
      goto X60QL_410;}
    ;
    {
      NB8 X60Qx_412;
      {
        {
          NI64 X60QxX60Qh_766;
          {
            seq_0_Iflf8jf1_con0ljxz8 sX60Qh_773 = (*s_32);
            {
              if  ((!(sX60Qh_773.data_0 == NIM_NIL))) {
                {
                  NI64 X60QxX60Qh_776 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_773.data_0)));
                  X60QxX60Qh_766 = X60QxX60Qh_776;}}
              else {
                {
                  X60QxX60Qh_766 = IL64(0);}}
              ;
              returnLabelX60Qh_777: ;}}
          NI64 oldCapX60Qh_767 = ((NI64)_Qlengc_sdiv64(X60QxX60Qh_766, sizeof(NB8)));
          NI64 newCapX60Qh_768 = recalcCap_0_sysvq0asl(oldCapX60Qh_767, IL64(1));
          NI64 memSizeX60Qh_769;
          {
            {
              NI64 X60QconstRefTempX60Qh_780;
              LENGC_OVF_ = __builtin_mul_overflow(newCapX60Qh_768, sizeof(NB8), &X60QconstRefTempX60Qh_780);
              memSizeX60Qh_769 = X60QconstRefTempX60Qh_780;
              if  (LENGC_OVF_) {
                goto XC2QXB4QctX60Qh_782;}
              ;
              XC2QXB4QczX60Qh_781: ;
              if  ((!(((NI64)IL64(4611686018427387903)) < newCapX60Qh_768))) {
                goto XC2QXB4QceX60Qh_783;}
              ;
              XC2QXB4QctX60Qh_782: ;
              {
                memSizeX60Qh_769 = ((NI64)IL64(9223372036854775807));}
              XC2QXB4QceX60Qh_783: ;
              returnLabelX60Qh_784: ;}}
          void* X60QxX60Qh_770 = realloc_1_sysvq0asl(((void*)((void*)(*s_32).data_0)), memSizeX60Qh_769);
          NB8* pX60Qh_771 = ((NB8*)X60QxX60Qh_770);
          if  (pX60Qh_771 == NIM_NIL) {
            oomHandler_0_sysvq0asl(memSizeX60Qh_769);
            X60Qx_412 = NIM_FALSE;}
          else {
            (*s_32).data_0 = pX60Qh_771;
            X60Qx_412 = NIM_TRUE;}
          ;
          returnLabelX60Qh_772: ;}}
      if  (X60Qx_412) {
        goto X60QL_410;}
      ;}
    seqFenceExit_0_sysvq0asl(fenced_2);}
  goto X60QL_409;
  X60QL_410: ;
  {
    (*s_32).data_0[L_2] = elem_8;
    NI64* X60Qdesugar_2 = (&(*s_32).len_0);
    (*X60Qdesugar_2) = ((NI64)((*X60Qdesugar_2) + IL64(1)));
    seqFenceExit_0_sysvq0asl(fenced_2);}
  X60QL_409: ;}
static inline seq_0_Ixdx2fh1_alg6wab0a newSeqUninit_0_Im3cqd9X60Qbody_0_dectcgkg81(NI64 sizeX60Qb_13){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Ixdx2fh1_alg6wab0a result_69;
  if  (sizeX60Qb_13 == IL64(0)) {
    result_69 = (seq_0_Ixdx2fh1_alg6wab0a){
      .len_0 = sizeX60Qb_13, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_4;
    {
      {
        NI64 X60QconstRefTempX60Qh_798;
        LENGC_OVF_ = __builtin_mul_overflow(sizeX60Qb_13, sizeof(string_0_sysvq0asl), &X60QconstRefTempX60Qh_798);
        memSize_4 = X60QconstRefTempX60Qh_798;
        if  (LENGC_OVF_) {
          goto XC2QXB4QctX60Qh_800;}
        ;
        XC2QXB4QczX60Qh_799: ;
        if  ((!(((NI64)IL64(4611686018427387903)) < sizeX60Qb_13))) {
          goto XC2QXB4QceX60Qh_801;}
        ;
        XC2QXB4QctX60Qh_800: ;
        {
          memSize_4 = ((NI64)IL64(9223372036854775807));}
        XC2QXB4QceX60Qh_801: ;
        returnLabelX60Qh_802: ;}}
    void* X60Qx_416 = alloc_1_sysvq0asl(memSize_4);
    result_69 = (seq_0_Ixdx2fh1_alg6wab0a){
      .len_0 = sizeX60Qb_13, .data_0 = ((string_0_sysvq0asl*)X60Qx_416)}
    ;
    if  ((!(result_69.data_0 == NIM_NIL))) {
      string_0_sysvq0asl X60Qx_417 = (string_0_sysvq0asl){
        .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
      ;}
    else {
      result_69.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_4);}
    ;}
  ;
  return result_69;}
static inline RefArg_0_ref3e1grm1* getQ_8_I6ulabn1X60Qbody_0_dectcgkg81(seq_0_I0tuylb_ans73xenm* sX60Qb_39, NI64 iX60Qb_25){
  RefArg_0_ref3e1grm1* result_73;
  result_73 = (&(*sX60Qb_39).data_0[iX60Qb_25]);
  return result_73;}
static inline NF64* getQ_11_In0lw1jX60Qbody_0_dectcgkg81(openArray_0_I8jqt5c1_ask5c81m5 xX60Qb_13, NI64 idxX60Qb_4){
  NF64* result_89;
  result_89 = (&xX60Qb_13.a_0[idxX60Qb_4]);
  return result_89;}
static inline string_0_sysvq0asl* getQ_11_IggvztrX60Qbody_0_dectcgkg81(openArray_0_Ig73pnk_alg6wab0a xX60Qb_14, NI64 idxX60Qb_5){
  string_0_sysvq0asl* result_97;
  result_97 = (&xX60Qb_14.a_0[idxX60Qb_5]);
  return result_97;}
static inline RefArg_0_ref3e1grm1* getQ_11_I668hfhX60Qbody_0_dectcgkg81(openArray_0_I3bzrjr1_ans73xenm xX60Qb_15, NI64 idxX60Qb_6){
  RefArg_0_ref3e1grm1* result_105;
  result_105 = (&xX60Qb_15.a_0[idxX60Qb_6]);
  return result_105;}
static inline NI64* getQ_11_I07krrj1X60Qbody_0_dectcgkg81(openArray_0_Ij9i6zj_alg6wab0a xX60Qb_16, NI64 idxX60Qb_7){
  NI64* result_114;
  result_114 = (&xX60Qb_16.a_0[idxX60Qb_7]);
  return result_114;}
void eQdestroyQ_SX54ableX2e0X2edectcgkg81_0_dectcgkg81(Table_0_dectcgkg81* dest_0){
  {
    seq_0_Izimvvd1_ans73xenm sX60Qh_1016 = (*dest_0).im_0;
    {
      if  ((!(sX60Qh_1016.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_1017 = IL64(0);
          XC2QXB4QlxX60Qh_1018: ;
          NB8 fencedX60Qh_1019;
          {
            {
              fencedX60Qh_1019 = NIM_FALSE;
              returnLabelX60Qh_1022: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1016.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_1019);}}
      ;
      returnLabelX60Qh_1020: ;}}
  {
    seq_0_Izimvvd1_ans73xenm sX60Qh_1023 = (*dest_0).re_0;
    {
      if  ((!(sX60Qh_1023.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_1024 = IL64(0);
          XC2QXB4QlxX60Qh_1025: ;
          NB8 fencedX60Qh_1026;
          {
            {
              fencedX60Qh_1026 = NIM_FALSE;
              returnLabelX60Qh_1029: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1023.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_1026);}}
      ;
      returnLabelX60Qh_1027: ;}}}
void eQwasmovedQ_SX54ableX2e0X2edectcgkg81_0_dectcgkg81(Table_0_dectcgkg81* dest_0){
  {
    seq_0_Izimvvd1_ans73xenm* sX60Qh_1030 = (&(*dest_0).re_0);
    {
      (*sX60Qh_1030).len_0 = IL64(0);
      (*sX60Qh_1030).data_0 = NIM_NIL;
      returnLabelX60Qh_1031: ;}}
  {
    seq_0_Izimvvd1_ans73xenm* sX60Qh_1032 = (&(*dest_0).im_0);
    {
      (*sX60Qh_1032).len_0 = IL64(0);
      (*sX60Qh_1032).data_0 = NIM_NIL;
      returnLabelX60Qh_1033: ;}}}
Table_0_dectcgkg81 eQdupQ_SX54ableX2e0X2edectcgkg81_0_dectcgkg81(Table_0_dectcgkg81* src_0){
  NB8 LENGC_OVF_ = NIM_FALSE;
  Table_0_dectcgkg81 dest_0;
  dest_0.rows_0 = (*src_0).rows_0;
  dest_0.cols_0 = (*src_0).cols_0;
  seq_0_Izimvvd1_ans73xenm X60Qx_472;
  {
    seq_0_Izimvvd1_ans73xenm aX60Qh_1034 = (*src_0).re_0;
    {
      NI64 X60QxX60Qh_1036;
      {
        {
          X60QxX60Qh_1036 = aX60Qh_1034.len_0;
          returnLabelX60Qh_1042: ;}}
      {
        {
          if  (X60QxX60Qh_1036 == IL64(0)) {
            X60Qx_472 = (seq_0_Izimvvd1_ans73xenm){
              .len_0 = X60QxX60Qh_1036, .data_0 = NIM_NIL}
            ;}
          else {
            NI64 memSizeX60Qh_1045;
            {
              {
                NI64 X60QconstRefTempX60Qh_1051;
                LENGC_OVF_ = __builtin_mul_overflow(X60QxX60Qh_1036, sizeof(NF64), &X60QconstRefTempX60Qh_1051);
                memSizeX60Qh_1045 = X60QconstRefTempX60Qh_1051;
                if  (LENGC_OVF_) {
                  goto XC2QXB4QctX60Qh_1053;}
                ;
                XC2QXB4QczX60Qh_1052: ;
                if  ((!(((NI64)IL64(4611686018427387903)) < X60QxX60Qh_1036))) {
                  goto XC2QXB4QceX60Qh_1054;}
                ;
                XC2QXB4QctX60Qh_1053: ;
                {
                  memSizeX60Qh_1045 = ((NI64)IL64(9223372036854775807));}
                XC2QXB4QceX60Qh_1054: ;
                returnLabelX60Qh_1055: ;}}
            void* X60QxX60Qh_1046 = alloc_1_sysvq0asl(memSizeX60Qh_1045);
            X60Qx_472 = (seq_0_Izimvvd1_ans73xenm){
              .len_0 = X60QxX60Qh_1036, .data_0 = ((NF64*)X60QxX60Qh_1046)}
            ;
            if  ((!(X60Qx_472.data_0 == NIM_NIL))) {
              string_0_sysvq0asl X60QxX60Qh_1047 = (string_0_sysvq0asl){
                .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
              ;}
            else {
              X60Qx_472.len_0 = IL64(0);
              oomHandler_0_sysvq0asl(memSizeX60Qh_1045);}
            ;}
          ;
          returnLabelX60Qh_1048: ;}}
      NI64 iX60Qh_1037 = IL64(0);
      if  (iX60Qh_1037 < X60Qx_472.len_0) {
        while  (NIM_TRUE) {
          X60Qx_472.data_0[iX60Qh_1037] = aX60Qh_1034.data_0[iX60Qh_1037];
          iX60Qh_1037 = ((NI64)(iX60Qh_1037 + IL64(1)));
          if (!(iX60Qh_1037 < X60Qx_472.len_0)) break;}}
      ;
      XC2QXB4QlxX60Qh_1038: ;
      returnLabelX60Qh_1039: ;}}
  dest_0.re_0 = X60Qx_472;
  seq_0_Izimvvd1_ans73xenm X60Qx_473;
  {
    seq_0_Izimvvd1_ans73xenm aX60Qh_1056 = (*src_0).im_0;
    {
      NI64 X60QxX60Qh_1058;
      {
        {
          X60QxX60Qh_1058 = aX60Qh_1056.len_0;
          returnLabelX60Qh_1064: ;}}
      {
        {
          if  (X60QxX60Qh_1058 == IL64(0)) {
            X60Qx_473 = (seq_0_Izimvvd1_ans73xenm){
              .len_0 = X60QxX60Qh_1058, .data_0 = NIM_NIL}
            ;}
          else {
            NI64 memSizeX60Qh_1067;
            {
              {
                NI64 X60QconstRefTempX60Qh_1073;
                LENGC_OVF_ = __builtin_mul_overflow(X60QxX60Qh_1058, sizeof(NF64), &X60QconstRefTempX60Qh_1073);
                memSizeX60Qh_1067 = X60QconstRefTempX60Qh_1073;
                if  (LENGC_OVF_) {
                  goto XC2QXB4QctX60Qh_1075;}
                ;
                XC2QXB4QczX60Qh_1074: ;
                if  ((!(((NI64)IL64(4611686018427387903)) < X60QxX60Qh_1058))) {
                  goto XC2QXB4QceX60Qh_1076;}
                ;
                XC2QXB4QctX60Qh_1075: ;
                {
                  memSizeX60Qh_1067 = ((NI64)IL64(9223372036854775807));}
                XC2QXB4QceX60Qh_1076: ;
                returnLabelX60Qh_1077: ;}}
            void* X60QxX60Qh_1068 = alloc_1_sysvq0asl(memSizeX60Qh_1067);
            X60Qx_473 = (seq_0_Izimvvd1_ans73xenm){
              .len_0 = X60QxX60Qh_1058, .data_0 = ((NF64*)X60QxX60Qh_1068)}
            ;
            if  ((!(X60Qx_473.data_0 == NIM_NIL))) {
              string_0_sysvq0asl X60QxX60Qh_1069 = (string_0_sysvq0asl){
                .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
              ;}
            else {
              X60Qx_473.len_0 = IL64(0);
              oomHandler_0_sysvq0asl(memSizeX60Qh_1067);}
            ;}
          ;
          returnLabelX60Qh_1070: ;}}
      NI64 iX60Qh_1059 = IL64(0);
      if  (iX60Qh_1059 < X60Qx_473.len_0) {
        while  (NIM_TRUE) {
          X60Qx_473.data_0[iX60Qh_1059] = aX60Qh_1056.data_0[iX60Qh_1059];
          iX60Qh_1059 = ((NI64)(iX60Qh_1059 + IL64(1)));
          if (!(iX60Qh_1059 < X60Qx_473.len_0)) break;}}
      ;
      XC2QXB4QlxX60Qh_1060: ;
      returnLabelX60Qh_1061: ;}}
  dest_0.im_0 = X60Qx_473;
  return dest_0;}
void eQdestroyQ_SX46indingX2e0X2edectcgkg81_0_dectcgkg81(Finding_0_dectcgkg81* dest_0){
  {
    seq_0_Ixdx2fh1_alg6wab0a sX60Qh_1112 = (*dest_0).problems_0;
    {
      if  ((!(sX60Qh_1112.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_1113 = IL64(0);
          if  (iX60Qh_1113 < sX60Qh_1112.len_0) {
            while  (NIM_TRUE) {
              {
                nimStrDestroy(sX60Qh_1112.data_0[iX60Qh_1113]);
                iX60Qh_1113 = ((NI64)(iX60Qh_1113 + IL64(1)));}
              if (!(iX60Qh_1113 < sX60Qh_1112.len_0)) break;}}
          ;
          XC2QXB4QlxX60Qh_1114: ;
          NB8 fencedX60Qh_1115;
          {
            {
              fencedX60Qh_1115 = NIM_FALSE;
              returnLabelX60Qh_1118: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1112.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_1115);}}
      ;
      returnLabelX60Qh_1116: ;}}}
void eQwasmovedQ_SX46indingX2e0X2edectcgkg81_0_dectcgkg81(Finding_0_dectcgkg81* dest_0){
  {
    seq_0_Ixdx2fh1_alg6wab0a* sX60Qh_1119 = (&(*dest_0).problems_0);
    {
      (*sX60Qh_1119).len_0 = IL64(0);
      (*sX60Qh_1119).data_0 = NIM_NIL;
      returnLabelX60Qh_1120: ;}}}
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
static inline void add_0_Irfqsxp_con0ljxz8(seq_0_Izimvvd1_ans73xenm* s_55, NF64 elem_14){
  NB8 LENGC_OVF_ = NIM_FALSE;
  NB8 fenced_3;
  {
    {
      fenced_3 = NIM_FALSE;
      returnLabelX60Qh_481: ;}}
  NI64 L_3 = (*s_55).len_0;
  {
    NI64 X60Qx_2195;
    {
      seq_0_Izimvvd1_ans73xenm sX60Qh_482 = (*s_55);
      {
        if  ((!(sX60Qh_482.data_0 == NIM_NIL))) {
          {
            NI64 X60QxX60Qh_485 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_482.data_0)));
            X60Qx_2195 = X60QxX60Qh_485;}}
        else {
          {
            X60Qx_2195 = IL64(0);}}
        ;
        returnLabelX60Qh_486: ;}}
    if  ((!(X60Qx_2195 < ((NI64)(((NI64)(L_3 * sizeof(NF64))) + sizeof(NF64)))))) {
      goto X60QL_2194;}
    ;
    {
      NB8 X60Qx_2196;
      {
        {
          NI64 X60QxX60Qh_490;
          {
            seq_0_Izimvvd1_ans73xenm sX60Qh_497 = (*s_55);
            {
              if  ((!(sX60Qh_497.data_0 == NIM_NIL))) {
                {
                  NI64 X60QxX60Qh_500 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_497.data_0)));
                  X60QxX60Qh_490 = X60QxX60Qh_500;}}
              else {
                {
                  X60QxX60Qh_490 = IL64(0);}}
              ;
              returnLabelX60Qh_501: ;}}
          NI64 oldCapX60Qh_491 = ((NI64)_Qlengc_sdiv64(X60QxX60Qh_490, sizeof(NF64)));
          NI64 newCapX60Qh_492 = recalcCap_0_sysvq0asl(oldCapX60Qh_491, IL64(1));
          NI64 memSizeX60Qh_493;
          {
            {
              NI64 X60QconstRefTempX60Qh_504;
              LENGC_OVF_ = __builtin_mul_overflow(newCapX60Qh_492, sizeof(NF64), &X60QconstRefTempX60Qh_504);
              memSizeX60Qh_493 = X60QconstRefTempX60Qh_504;
              if  (LENGC_OVF_) {
                goto XC2QXB4QctX60Qh_506;}
              ;
              XC2QXB4QczX60Qh_505: ;
              if  ((!(((NI64)IL64(4611686018427387903)) < newCapX60Qh_492))) {
                goto XC2QXB4QceX60Qh_507;}
              ;
              XC2QXB4QctX60Qh_506: ;
              {
                memSizeX60Qh_493 = ((NI64)IL64(9223372036854775807));}
              XC2QXB4QceX60Qh_507: ;
              returnLabelX60Qh_508: ;}}
          void* X60QxX60Qh_494 = realloc_1_sysvq0asl(((void*)((void*)(*s_55).data_0)), memSizeX60Qh_493);
          NF64* pX60Qh_495 = ((NF64*)X60QxX60Qh_494);
          if  (pX60Qh_495 == NIM_NIL) {
            oomHandler_0_sysvq0asl(memSizeX60Qh_493);
            X60Qx_2196 = NIM_FALSE;}
          else {
            (*s_55).data_0 = pX60Qh_495;
            X60Qx_2196 = NIM_TRUE;}
          ;
          returnLabelX60Qh_496: ;}}
      if  (X60Qx_2196) {
        goto X60QL_2194;}
      ;}
    seqFenceExit_0_sysvq0asl(fenced_3);}
  goto X60QL_2193;
  X60QL_2194: ;
  {
    (*s_55).data_0[L_3] = elem_14;
    NI64* X60Qdesugar_3 = (&(*s_55).len_0);
    (*X60Qdesugar_3) = ((NI64)((*X60Qdesugar_3) + IL64(1)));
    seqFenceExit_0_sysvq0asl(fenced_3);}
  X60QL_2193: ;}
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
static inline void putQ_8_I2kr6wk1_con0ljxz8(seq_0_Izimvvd1_ans73xenm* s_78, NI64 i_22, NF64 elem_20){
  if  ((!(i_22 < (*s_78).len_0))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I254376287442003950_bufycwoyy1)}
    );}
  ;
  if  ((!(IL64(0) <= i_22))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I5800680306735620323_bufycwoyy1)}
    );}
  ;
  {
    {
      (*s_78).data_0[i_22] = elem_20;
      returnLabelX60Qh_805: ;}}}
static inline NI64 len_3_I9o6asf_ans73xenm(seq_0_Izimvvd1_ans73xenm s_49){
  NI64 result_89;
  result_89 = s_49.len_0;
  return result_89;}
static inline openArray_0_I8jqt5c1_ask5c81m5 toOpenArray_1_I4quhor1_ask8eew22(seq_0_Izimvvd1_ans73xenm* s_3){
  openArray_0_I8jqt5c1_ask5c81m5 result_11;
  NF64* X60Qx_344;
  {
    {
      X60Qx_344 = (*s_3).data_0;
      returnLabelX60Qh_10372: ;}}
  result_11 = (openArray_0_I8jqt5c1_ask5c81m5){
    .a_0 = X60Qx_344, .len_0 = (*s_3).len_0}
  ;
  return result_11;}
static inline NI64 len_6_Ikw51oq1_ask5c81m5(openArray_0_I8jqt5c1_ask5c81m5 a_16){
  NI64 result_110;
  result_110 = a_16.len_0;
  return result_110;}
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
static inline openArray_0_I3bzrjr1_ans73xenm toOpenArray_1_I66pqs6_ans73xenm(seq_0_I0tuylb_ans73xenm* s_6){
  openArray_0_I3bzrjr1_ans73xenm result_20;
  RefArg_0_ref3e1grm1* X60Qx_189;
  {
    {
      X60Qx_189 = (*s_6).data_0;
      returnLabelX60Qh_1156: ;}}
  result_20 = (openArray_0_I3bzrjr1_ans73xenm){
    .a_0 = X60Qx_189, .len_0 = (*s_6).len_0}
  ;
  return result_20;}
static inline NI64 len_6_Iix9xc91_ans73xenm(openArray_0_I3bzrjr1_ans73xenm a_22){
  NI64 result_52;
  result_52 = a_22.len_0;
  return result_52;}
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
static inline void nimStrWasMoved(string_0_sysvq0asl* s_48){
  (*s_48).bytes_0 = ((NU64)IL64(0));}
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
static inline void eQwasMoved_1_I5vdnla_alg6wab0a(seq_0_Ixdx2fh1_alg6wab0a* s_12){
  (*s_12).len_0 = IL64(0);
  (*s_12).data_0 = NIM_NIL;}
static inline NI64 len_3_Iopntv11_ans73xenm(seq_0_I0tuylb_ans73xenm s_16){
  NI64 result_55;
  result_55 = s_16.len_0;
  return result_55;}
static inline NI64 len_3_I12oavy1_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_15){
  NI64 result_13;
  result_13 = s_15.len_0;
  return result_13;}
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
static inline void eQwasMoved_1_Ia0kll01_alg6wab0a(seq_0_Iotb7mc_alg6wab0a* s_8){
  (*s_8).len_0 = IL64(0);
  (*s_8).data_0 = NIM_NIL;}
static inline void copyMem_0_sysvq0asl(void* dest_8, void* src_5, NI64 size_6){
  memcpy(dest_8, src_5, ((size_t)size_6));}
