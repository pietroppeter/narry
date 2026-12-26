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
typedef struct seq_0_Iotb7mc_alg6wab0a{
  NI64 len_0;
  NI64* data_0;}
seq_0_Iotb7mc_alg6wab0a;
typedef struct MatPlan_0_proukbwr2{
  seq_0_Iotb7mc_alg6wab0a xs_0;
  seq_0_Iotb7mc_alg6wab0a ys_0;
  NI64 n_0;
  NI64 k_0;
  NI64 m_0;
  NI64 xr_0;
  NI64 xc_0;
  NI64 yr_0;
  NI64 yc_0;}
MatPlan_0_proukbwr2;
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
typedef struct seq_0_Itcb5t6_proukbwr2{
  NI64 len_0;
  NI8* data_0;}
seq_0_Itcb5t6_proukbwr2;
typedef struct seq_0_I966onp_proukbwr2{
  NI64 len_0;
  NI16* data_0;}
seq_0_I966onp_proukbwr2;
typedef struct seq_0_Ift2sne_par4jb8421{
  NI64 len_0;
  NI32* data_0;}
seq_0_Ift2sne_par4jb8421;
typedef struct seq_0_Incv1wn_fil5gtkhy{
  NI64 len_0;
  NU8* data_0;}
seq_0_Incv1wn_fil5gtkhy;
typedef struct seq_0_Ip1xda31_proukbwr2{
  NI64 len_0;
  NU16* data_0;}
seq_0_Ip1xda31_proukbwr2;
typedef struct seq_0_Igsxz3n_proukbwr2{
  NI64 len_0;
  NU32* data_0;}
seq_0_Igsxz3n_proukbwr2;
typedef struct seq_0_Ijmiee61_con0ljxz8{
  NI64 len_0;
  NU64* data_0;}
seq_0_Ijmiee61_con0ljxz8;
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
typedef struct X60Qt_0_IAarrayAiS64ZS1_ans73xenm{
  NI64 a[IL64(1)];}
X60Qt_0_IAarrayAiS64ZS1_ans73xenm;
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
typedef N_NIMCALL_PTR(void,  X60Qt_0_IAiS64ZSEAnimcallZAfalseZAR17_sysvq0asl)(NI64);
static inline NI64* getQ_8_Ii9b88kX60Qbody_0_proukbwr2(seq_0_Iotb7mc_alg6wab0a* sX60Qb_3, NI64 iX60Qb_11);
void rowsMultiplied_0_Iee3h281_proukbwr2(MatPlan_0_proukbwr2* p_39, NI8* x_73, NI8* y_39, NI8* z_40, NI8 none_36);
void rowsMultiplied_0_Iwk1zi81_proukbwr2(MatPlan_0_proukbwr2* p_44, NI16* x_80, NI16* y_44, NI16* z_45, NI16 none_41);
void rowsMultiplied_0_Iso1yci1_proukbwr2(MatPlan_0_proukbwr2* p_49, NI32* x_87, NI32* y_49, NI32* z_50, NI32 none_46);
void rowsMultiplied_0_Isnhkem1_proukbwr2(MatPlan_0_proukbwr2* p_54, NI64* x_94, NI64* y_54, NI64* z_55, NI64 none_51);
void rowsMultiplied_0_I7gjuvq1_proukbwr2(MatPlan_0_proukbwr2* p_59, NU8* x_101, NU8* y_59, NU8* z_60, NU8 none_56);
void rowsMultiplied_0_Iizinzi1_proukbwr2(MatPlan_0_proukbwr2* p_64, NU16* x_108, NU16* y_64, NU16* z_65, NU16 none_61);
void rowsMultiplied_0_I1lwfid1_proukbwr2(MatPlan_0_proukbwr2* p_69, NU32* x_115, NU32* y_69, NU32* z_70, NU32 none_66);
void rowsMultiplied_0_Iwj6x1s_proukbwr2(MatPlan_0_proukbwr2* p_74, NU64* x_122, NU64* y_74, NU64* z_75, NU64 none_71);
void rowsMultiplied_0_I1fcn8d1_proukbwr2(MatPlan_0_proukbwr2* p_79, NF32* x_127, NF32* y_79, NF32* z_80, NF32 none_76);
void rowsMultiplied_0_Ipcecl21_proukbwr2(MatPlan_0_proukbwr2* p_84, NF64* x_132, NF64* y_84, NF64* z_85, NF64 none_81);
N_NOINLINE void sumsTogether_0_Iwv933l1_proukbwr2(MatPlan_0_proukbwr2* p_89, NI64 t_59, NI8* x_137, NI8* y_89, NI8* z_90, NI8 none_86);
N_NOINLINE void sumsOfRows_0_Ijb76yv_proukbwr2(MatPlan_0_proukbwr2* p_90, NI64 t_60, NI8* x_138, NI8* y_90, NI8* z_91, NI8 none_87);
void turned_0_I20capm1_proukbwr2(MatPlan_0_proukbwr2* p_91, NI64 t_61, NI8* x_139, NI8* y_91, NI8* z_92, NI8 none_88);
N_NOINLINE void rowsTogether_0_Itnw1qd1_proukbwr2(MatPlan_0_proukbwr2* p_92, NI64 t_62, NI64 base_13, NI8* x_140, NI8* y_92, NI8* z_93, NI8 none_89);
N_NOINLINE void sumsTogether_0_I33fbri_proukbwr2(MatPlan_0_proukbwr2* p_93, NI64 t_63, NI16* x_141, NI16* y_93, NI16* z_94, NI16 none_90);
N_NOINLINE void sumsOfRows_0_Ir2e08f1_proukbwr2(MatPlan_0_proukbwr2* p_94, NI64 t_64, NI16* x_142, NI16* y_94, NI16* z_95, NI16 none_91);
void turned_0_Ipt5os7_proukbwr2(MatPlan_0_proukbwr2* p_95, NI64 t_65, NI16* x_143, NI16* y_95, NI16* z_96, NI16 none_92);
N_NOINLINE void rowsTogether_0_Ied7ahy1_proukbwr2(MatPlan_0_proukbwr2* p_96, NI64 t_66, NI64 base_15, NI16* x_144, NI16* y_96, NI16* z_97, NI16 none_93);
N_NOINLINE void sumsTogether_0_Ib17u92_proukbwr2(MatPlan_0_proukbwr2* p_97, NI64 t_67, NI32* x_145, NI32* y_97, NI32* z_98, NI32 none_94);
N_NOINLINE void sumsOfRows_0_Illcmss_proukbwr2(MatPlan_0_proukbwr2* p_98, NI64 t_68, NI32* x_146, NI32* y_98, NI32* z_99, NI32 none_95);
void turned_0_Ix9qgmp1_proukbwr2(MatPlan_0_proukbwr2* p_99, NI64 t_69, NI32* x_147, NI32* y_99, NI32* z_100, NI32 none_96);
N_NOINLINE void rowsTogether_0_Itzcibj1_proukbwr2(MatPlan_0_proukbwr2* p_100, NI64 t_70, NI64 base_17, NI32* x_148, NI32* y_100, NI32* z_101, NI32 none_97);
N_NOINLINE void sumsTogether_0_I9wrft1_proukbwr2(MatPlan_0_proukbwr2* p_101, NI64 t_71, NI64* x_149, NI64* y_101, NI64* z_102, NI64 none_98);
N_NOINLINE void sumsOfRows_0_I6eue641_proukbwr2(MatPlan_0_proukbwr2* p_102, NI64 t_72, NI64* x_150, NI64* y_102, NI64* z_103, NI64 none_99);
void turned_0_Inokzys_proukbwr2(MatPlan_0_proukbwr2* p_103, NI64 t_73, NI64* x_151, NI64* y_103, NI64* z_104, NI64 none_100);
N_NOINLINE void rowsTogether_0_Icrryf1_proukbwr2(MatPlan_0_proukbwr2* p_104, NI64 t_74, NI64 base_19, NI64* x_152, NI64* y_104, NI64* z_105, NI64 none_101);
N_NOINLINE void sumsTogether_0_I68rpa91_proukbwr2(MatPlan_0_proukbwr2* p_105, NI64 t_75, NU8* x_153, NU8* y_105, NU8* z_106, NU8 none_102);
N_NOINLINE void sumsOfRows_0_Iq05l18_proukbwr2(MatPlan_0_proukbwr2* p_106, NI64 t_76, NU8* x_154, NU8* y_106, NU8* z_107, NU8 none_103);
void turned_0_I2fqh8c1_proukbwr2(MatPlan_0_proukbwr2* p_107, NI64 t_77, NU8* x_155, NU8* y_107, NU8* z_108, NU8 none_104);
N_NOINLINE void rowsTogether_0_Ixke4471_proukbwr2(MatPlan_0_proukbwr2* p_108, NI64 t_78, NI64 base_21, NU8* x_156, NU8* y_108, NU8* z_109, NU8 none_105);
N_NOINLINE void sumsTogether_0_Ies3coc1_proukbwr2(MatPlan_0_proukbwr2* p_109, NI64 t_79, NU16* x_157, NU16* y_109, NU16* z_110, NU16 none_106);
N_NOINLINE void sumsOfRows_0_Iq36zyp_proukbwr2(MatPlan_0_proukbwr2* p_110, NI64 t_80, NU16* x_158, NU16* y_110, NU16* z_111, NU16 none_107);
void turned_0_Inm3w6b1_proukbwr2(MatPlan_0_proukbwr2* p_111, NI64 t_81, NU16* x_159, NU16* y_111, NU16* z_112, NU16 none_108);
N_NOINLINE void rowsTogether_0_I7xojgl1_proukbwr2(MatPlan_0_proukbwr2* p_112, NI64 t_82, NI64 base_23, NU16* x_160, NU16* y_112, NU16* z_113, NU16 none_109);
N_NOINLINE void sumsTogether_0_Ide058m_proukbwr2(MatPlan_0_proukbwr2* p_113, NI64 t_83, NU32* x_161, NU32* y_113, NU32* z_114, NU32 none_110);
N_NOINLINE void sumsOfRows_0_I7scvue_proukbwr2(MatPlan_0_proukbwr2* p_114, NI64 t_84, NU32* x_162, NU32* y_114, NU32* z_115, NU32 none_111);
void turned_0_I3amp8q_proukbwr2(MatPlan_0_proukbwr2* p_115, NI64 t_85, NU32* x_163, NU32* y_115, NU32* z_116, NU32 none_112);
N_NOINLINE void rowsTogether_0_It41rc91_proukbwr2(MatPlan_0_proukbwr2* p_116, NI64 t_86, NI64 base_25, NU32* x_164, NU32* y_116, NU32* z_117, NU32 none_113);
N_NOINLINE void sumsTogether_0_Idmzal51_proukbwr2(MatPlan_0_proukbwr2* p_117, NI64 t_87, NU64* x_165, NU64* y_117, NU64* z_118, NU64 none_114);
N_NOINLINE void sumsOfRows_0_Ioj7hg9_proukbwr2(MatPlan_0_proukbwr2* p_118, NI64 t_88, NU64* x_166, NU64* y_118, NU64* z_119, NU64 none_115);
void turned_0_I80wcv31_proukbwr2(MatPlan_0_proukbwr2* p_119, NI64 t_89, NU64* x_167, NU64* y_119, NU64* z_120, NU64 none_116);
N_NOINLINE void rowsTogether_0_Il8yvpe_proukbwr2(MatPlan_0_proukbwr2* p_120, NI64 t_90, NI64 base_27, NU64* x_168, NU64* y_120, NU64* z_121, NU64 none_117);
N_NOINLINE void sumsTogether_0_Icy23wp_proukbwr2(MatPlan_0_proukbwr2* p_121, NI64 t_91, NF32* x_169, NF32* y_121, NF32* z_122, NF32 none_118);
N_NOINLINE void sumsOfRows_0_Iap6yf51_proukbwr2(MatPlan_0_proukbwr2* p_122, NI64 t_92, NF32* x_170, NF32* y_122, NF32* z_123, NF32 none_119);
void turned_0_Idp2yxg1_proukbwr2(MatPlan_0_proukbwr2* p_123, NI64 t_93, NF32* x_171, NF32* y_123, NF32* z_124, NF32 none_120);
N_NOINLINE void rowsTogether_0_I9tnggm_proukbwr2(MatPlan_0_proukbwr2* p_124, NI64 t_94, NI64 base_29, NF32* x_172, NF32* y_124, NF32* z_125, NF32 none_121);
N_NOINLINE void sumsTogether_0_Ird48dj_proukbwr2(MatPlan_0_proukbwr2* p_125, NI64 t_95, NF64* x_173, NF64* y_125, NF64* z_126, NF64 none_122);
N_NOINLINE void sumsOfRows_0_I3gn0mi1_proukbwr2(MatPlan_0_proukbwr2* p_126, NI64 t_96, NF64* x_174, NF64* y_126, NF64* z_127, NF64 none_123);
void turned_0_I00gkhr1_proukbwr2(MatPlan_0_proukbwr2* p_127, NI64 t_97, NF64* x_175, NF64* y_127, NF64* z_128, NF64 none_124);
N_NOINLINE void rowsTogether_0_Ilemr7c_proukbwr2(MatPlan_0_proukbwr2* p_128, NI64 t_98, NI64 base_31, NF64* x_176, NF64* y_128, NF64* z_129, NF64 none_125);
static inline seq_0_Itcb5t6_proukbwr2 unwritten_0_Ii1a03v1_proukbwr2(NI64 n_10, NB8 zeros_10);
static inline NI8* rowToWrite_0_In7tsul_proukbwr2(seq_0_Itcb5t6_proukbwr2* s_15);
static inline seq_0_I966onp_proukbwr2 unwritten_0_Ibg1v3r_proukbwr2(NI64 n_11, NB8 zeros_11);
static inline NI16* rowToWrite_0_Itrkfl3_proukbwr2(seq_0_I966onp_proukbwr2* s_18);
static inline seq_0_Ift2sne_par4jb8421 unwritten_0_Imirmka_proukbwr2(NI64 n_12, NB8 zeros_12);
static inline NI32* rowToWrite_0_Ib1ajsx_proukbwr2(seq_0_Ift2sne_par4jb8421* s_21);
static inline seq_0_Incv1wn_fil5gtkhy unwritten_0_I1wkp1m_proukbwr2(NI64 n_14, NB8 zeros_14);
static inline NU8* rowToWrite_0_Ia5uuc_proukbwr2(seq_0_Incv1wn_fil5gtkhy* s_25);
static inline seq_0_Ip1xda31_proukbwr2 unwritten_0_I90znal1_proukbwr2(NI64 n_15, NB8 zeros_15);
static inline NU16* rowToWrite_0_Isse48q1_proukbwr2(seq_0_Ip1xda31_proukbwr2* s_28);
static inline seq_0_Igsxz3n_proukbwr2 unwritten_0_Isvapjn1_proukbwr2(NI64 n_16, NB8 zeros_16);
static inline NU32* rowToWrite_0_Iu5fwe7_proukbwr2(seq_0_Igsxz3n_proukbwr2* s_31);
void eQdestroy_1_I11e604_proukbwr2(seq_0_Itcb5t6_proukbwr2 s_93);
void eQdestroy_1_Iosw86c_proukbwr2(seq_0_I966onp_proukbwr2 s_96);
void eQdestroy_1_I9oa9mk1_proukbwr2(seq_0_Ip1xda31_proukbwr2 s_105);
void eQdestroy_1_Ib6pp1_proukbwr2(seq_0_Igsxz3n_proukbwr2 s_108);
void eQdestroyQ_SX4datX50lanX2e0X2eproukbwr2_0_proukbwr2(MatPlan_0_proukbwr2* dest_0);
static inline NF32* rowOf_0_Ie8l312_ariqv3zzs(Numbers_0_Id2xy7l_ariqv3zzs* x_95);
static inline NF32* rowToWrite_0_Iav7ru5_ariqv3zzs(Numbers_0_Id2xy7l_ariqv3zzs* x_96);
static inline NI64 len_0_Iowabi61_ariqv3zzs(Numbers_0_Id2xy7l_ariqv3zzs* x_97);
static inline NI64 len_3_I12oavy1_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_15);
static inline NI64* getQ_8_Ii9b88k_ans73xenm(seq_0_Iotb7mc_alg6wab0a* s_9, NI64 i_5);
static inline NF64 productRe_0_coml2yl7h1(NF64 ar_0, NF64 ai_0, NF64 br_0, NF64 bi_0, NB8 narrow_2);
static inline NF64 plus_0_coml2yl7h1(NF64 a_0, NF64 b_0, NB8 narrow_1);
static inline NF64 productIm_0_coml2yl7h1(NF64 ar_1, NF64 ai_1, NF64 br_1, NF64 bi_1, NB8 narrow_3);
static inline NF32 single_1_sincritmb(NF64 x_1);
static inline NF64* rowOf_0_I4v07vq_ariqv3zzs(Numbers_0_I7tianu1_ariqv3zzs* x_98);
static inline NF64* rowToWrite_0_I9thl401_ariqv3zzs(Numbers_0_I7tianu1_ariqv3zzs* x_99);
static inline NI64 len_0_Ih1a9gj1_ariqv3zzs(Numbers_0_I7tianu1_ariqv3zzs* x_100);
static inline NB8* rowOf_0_Iwzqol01_casgqvlte(Numbers_0_I7ro4cf1_ariqv3zzs* x_86);
static inline NB8* rowToWrite_0_Imodm9p_ariqv3zzs(Numbers_0_I7ro4cf1_ariqv3zzs* x_125);
static inline NB8 both_0_kerwu16of(NB8 a_15, NB8 b_10);
static inline NI64 min_3_sysvq0asl(NI64 x_230, NI64 y_183);
static inline NI8 plain_3_plaeghy0s(BinaryOp_0_opsouyxpu op_3, NI8 a_3, NI8 b_3);
extern seq_0_Iotb7mc_alg6wab0a atQ_0_Iq62prd_ans73xenm(X60Qt_0_IAarrayAiS64ZS1_ans73xenm a_18);
static inline NI16 plain_4_plaeghy0s(BinaryOp_0_opsouyxpu op_4, NI16 a_4, NI16 b_4);
static inline NI32 plain_5_plaeghy0s(BinaryOp_0_opsouyxpu op_5, NI32 a_5, NI32 b_5);
extern void eQdestroy_1_Iv9ij5i1_par4jb8421(seq_0_Ift2sne_par4jb8421 s_154);
static inline NI64 plain_6_plaeghy0s(BinaryOp_0_opsouyxpu op_6, NI64 a_6, NI64 b_6);
static inline seq_0_Iotb7mc_alg6wab0a unwritten_0_Ihbfpnn_cpuy20tdr1(NI64 n_28, NB8 zeros_4);
static inline NI64* rowToWrite_0_I3xxjs31_cpuy20tdr1(seq_0_Iotb7mc_alg6wab0a* s_31);
extern void eQdestroy_1_Iez2nr5_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_7);
static inline NU8 plain_7_plaeghy0s(BinaryOp_0_opsouyxpu op_7, NU8 a_7, NU8 b_7);
extern void eQdestroy_1_Ijx6eoq_fil5gtkhy(seq_0_Incv1wn_fil5gtkhy s_9);
static inline NU16 plain_8_plaeghy0s(BinaryOp_0_opsouyxpu op_8, NU16 a_8, NU16 b_8);
static inline NU32 plain_9_plaeghy0s(BinaryOp_0_opsouyxpu op_9, NU32 a_9, NU32 b_9);
static inline NU64 plain_10_plaeghy0s(BinaryOp_0_opsouyxpu op_10, NU64 a_10, NU64 b_10);
static inline seq_0_Ijmiee61_con0ljxz8 unwritten_0_Ionclzw_cpuy20tdr1(NI64 n_29, NB8 zeros_5);
static inline NU64* rowToWrite_0_I2w98nq1_cpuy20tdr1(seq_0_Ijmiee61_con0ljxz8* s_32);
extern void eQdestroy_1_Ic8bbvt1_con0ljxz8(seq_0_Ijmiee61_con0ljxz8 s_159);
static inline NF32 plain_2_plaeghy0s(BinaryOp_0_opsouyxpu op_2, NF32 a_2, NF32 b_2);
static inline seq_0_I98s1ya_fol00sf7x1 unwritten_0_I31tk4_fol00sf7x1(NI64 n_54, NB8 zeros_2);
static inline NF32* rowToWrite_0_I2cve961_fol00sf7x1(seq_0_I98s1ya_fol00sf7x1* s_23);
extern void eQdestroy_1_I85n7w9_fol00sf7x1(seq_0_I98s1ya_fol00sf7x1 s_49);
static inline NF64 plain_1_plaeghy0s(BinaryOp_0_opsouyxpu op_1, NF64 a_1, NF64 b_1);
static inline seq_0_Izimvvd1_ans73xenm unwritten_0_Iyuaeze1_cpuy20tdr1(NI64 n_27, NB8 zeros_3);
static inline NF64* rowToWrite_0_I89wz3t_cpuy20tdr1(seq_0_Izimvvd1_ans73xenm* s_30);
extern void eQdestroy_1_Ittbaxj1_ans73xenm(seq_0_Izimvvd1_ans73xenm s_40);
extern N_NOINLINE void __attribute__((noreturn)) panic_0_sysvq0asl(string_0_sysvq0asl s_81);
extern LongString_0_sysvq0asl const strlit_0_I18379272799612419387_alg6wab0a;
extern void* alloc_1_sysvq0asl(NI64 size_32);
extern LongString_0_sysvq0asl const strlit_0_I17883998204239970631_alg6wab0a;
extern X60Qt_0_IAiS64ZSEAnimcallZAfalseZAR17_sysvq0asl oomHandler_0_sysvq0asl;
extern LongString_0_sysvq0asl const strlit_0_I12772532834582577562_ans73xenm;
extern LongString_0_sysvq0asl const strlit_0_I7548690297617547839_ans73xenm;
static inline void zeroMem_0_sysvq0asl(void* dest_10, NI64 size_9);
extern void dealloc_1_sysvq0asl(void* p_28);
static inline void seqFenceExit_0_sysvq0asl(NB8 fenced_0);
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
static inline NI64 plusQpercentQ_3_sysvq0asl(NI64 x_137, NI64 y_94);
static inline NI64 minusQpercentQ_3_sysvq0asl(NI64 x_141, NI64 y_98);
static inline NI64 starQpercentQ_3_sysvq0asl(NI64 x_145, NI64 y_102);
void complexMatmul_0_proukbwr2(MatPlan_0_proukbwr2* p_5, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* x_5, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* y_5, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* o_0){
  NI64 at_1 = IL64(0);
  switch ((*x_5).d_00.dtype_0){
    case IL64(9):
    {
      {
        NF32* xs_0 = rowOf_0_Ie8l312_ariqv3zzs((&(*x_5).d_00.f32_0));
        NF32* ys_0 = rowOf_0_Ie8l312_ariqv3zzs((&(*y_5).d_00.f32_0));
        NF32* os_0 = rowToWrite_0_Iav7ru5_ariqv3zzs((&(*o_0).d_00.f32_0));
        NI64 X60Qx_0 = len_0_Iowabi61_ariqv3zzs((&(*x_5).d_00.f32_0));
        NI64 xlen_0 = ((NI64)(X60Qx_0 / IL64(2)));
        NI64 X60Qx_1 = len_0_Iowabi61_ariqv3zzs((&(*y_5).d_00.f32_0));
        NI64 ylen_0 = ((NI64)(X60Qx_1 / IL64(2)));
        NI64 X60Qx_2 = len_0_Iowabi61_ariqv3zzs((&(*o_0).d_00.f32_0));
        NI64 olen_0 = ((NI64)(X60Qx_2 / IL64(2)));
        NI64 t_6 = IL64(0);
        NI64 X60Qx_3 = len_3_I12oavy1_alg6wab0a((*p_5).xs_0);
        if  (t_6 < X60Qx_3) {
          while  (NIM_TRUE) {
            {
              NI64 r_4 = IL64(0);
              if  (r_4 < (*p_5).n_0) {
                while  (NIM_TRUE) {
                  {
                    NI64 c_5 = IL64(0);
                    if  (c_5 < (*p_5).m_0) {
                      while  (NIM_TRUE) {
                        {
                          NF64 re_3 = 0.0;
                          NF64 im_3 = 0.0;
                          NI64* X60Qx_4 = getQ_8_Ii9b88kX60Qbody_0_proukbwr2((&(*p_5).xs_0), t_6);
                          NI64 i_8 = ((NI64)((*X60Qx_4) + ((NI64)(r_4 * (*p_5).xr_0))));
                          NI64* X60Qx_5 = getQ_8_Ii9b88k_ans73xenm((&(*p_5).ys_0), t_6);
                          NI64 j_7 = ((NI64)((*X60Qx_5) + ((NI64)(c_5 * (*p_5).yc_0))));
                          NI64 z_7 = IL64(0);
                          if  (z_7 < (*p_5).k_0) {
                            while  (NIM_TRUE) {
                              {
                                NF64 ar_1 = ((NF64)xs_0[((NI64)(IL64(2) * i_8))]);
                                NF64 ai_1 = ((NF64)xs_0[((NI64)(((NI64)(IL64(2) * i_8)) + IL64(1)))]);
                                NF64 br_1 = ((NF64)ys_0[((NI64)(IL64(2) * j_7))]);
                                NF64 bi_1 = ((NF64)ys_0[((NI64)(((NI64)(IL64(2) * j_7)) + IL64(1)))]);
                                NF64 X60Qx_6 = productRe_0_coml2yl7h1(ar_1, ai_1, br_1, bi_1, NIM_TRUE);
                                re_3 = plus_0_coml2yl7h1(re_3, X60Qx_6, NIM_TRUE);
                                NF64 X60Qx_7 = productIm_0_coml2yl7h1(ar_1, ai_1, br_1, bi_1, NIM_TRUE);
                                im_3 = plus_0_coml2yl7h1(im_3, X60Qx_7, NIM_TRUE);
                                i_8 = ((NI64)(i_8 + (*p_5).xc_0));
                                j_7 = ((NI64)(j_7 + (*p_5).yr_0));
                                z_7 = ((NI64)(z_7 + IL64(1)));}
                              if (!(z_7 < (*p_5).k_0)) break;}}
                          ;
                          XC2QXB4Qlx_7: ;
                          NF32 X60Qx_8 = single_1_sincritmb(re_3);
                          os_0[((NI64)(IL64(2) * at_1))] = X60Qx_8;
                          NF32 X60Qx_9 = single_1_sincritmb(im_3);
                          os_0[((NI64)(((NI64)(IL64(2) * at_1)) + IL64(1)))] = X60Qx_9;
                          at_1 = ((NI64)(at_1 + IL64(1)));
                          c_5 = ((NI64)(c_5 + IL64(1)));}
                        if (!(c_5 < (*p_5).m_0)) break;}}
                    ;
                    XC2QXB4Qlx_5: ;
                    r_4 = ((NI64)(r_4 + IL64(1)));}
                  if (!(r_4 < (*p_5).n_0)) break;}}
              ;
              XC2QXB4Qlx_3: ;
              t_6 = ((NI64)(t_6 + IL64(1)));}
            X60Qx_3 = len_3_I12oavy1_alg6wab0a((*p_5).xs_0);
            if (!(t_6 < X60Qx_3)) break;}}
        ;
        XC2QXB4Qlx_1: ;}}
    break;
    case IL64(10):
    {
      {
        NF64* xs_1 = rowOf_0_I4v07vq_ariqv3zzs((&(*x_5).d_00.f64_0));
        NF64* ys_1 = rowOf_0_I4v07vq_ariqv3zzs((&(*y_5).d_00.f64_0));
        NF64* os_1 = rowToWrite_0_I9thl401_ariqv3zzs((&(*o_0).d_00.f64_0));
        NI64 X60Qx_10 = len_0_Ih1a9gj1_ariqv3zzs((&(*x_5).d_00.f64_0));
        NI64 xlen_1 = ((NI64)(X60Qx_10 / IL64(2)));
        NI64 X60Qx_11 = len_0_Ih1a9gj1_ariqv3zzs((&(*y_5).d_00.f64_0));
        NI64 ylen_1 = ((NI64)(X60Qx_11 / IL64(2)));
        NI64 X60Qx_12 = len_0_Ih1a9gj1_ariqv3zzs((&(*o_0).d_00.f64_0));
        NI64 olen_1 = ((NI64)(X60Qx_12 / IL64(2)));
        NI64 t_7 = IL64(0);
        NI64 X60Qx_13 = len_3_I12oavy1_alg6wab0a((*p_5).xs_0);
        if  (t_7 < X60Qx_13) {
          while  (NIM_TRUE) {
            {
              NI64 r_5 = IL64(0);
              if  (r_5 < (*p_5).n_0) {
                while  (NIM_TRUE) {
                  {
                    NI64 c_6 = IL64(0);
                    if  (c_6 < (*p_5).m_0) {
                      while  (NIM_TRUE) {
                        {
                          NF64 re_4 = 0.0;
                          NF64 im_4 = 0.0;
                          NI64* X60Qx_14 = getQ_8_Ii9b88kX60Qbody_0_proukbwr2((&(*p_5).xs_0), t_7);
                          NI64 i_9 = ((NI64)((*X60Qx_14) + ((NI64)(r_5 * (*p_5).xr_0))));
                          NI64* X60Qx_15 = getQ_8_Ii9b88k_ans73xenm((&(*p_5).ys_0), t_7);
                          NI64 j_8 = ((NI64)((*X60Qx_15) + ((NI64)(c_6 * (*p_5).yc_0))));
                          NI64 z_8 = IL64(0);
                          if  (z_8 < (*p_5).k_0) {
                            while  (NIM_TRUE) {
                              {
                                NF64 ar_2 = xs_1[((NI64)(IL64(2) * i_9))];
                                NF64 ai_2 = xs_1[((NI64)(((NI64)(IL64(2) * i_9)) + IL64(1)))];
                                NF64 br_2 = ys_1[((NI64)(IL64(2) * j_8))];
                                NF64 bi_2 = ys_1[((NI64)(((NI64)(IL64(2) * j_8)) + IL64(1)))];
                                NF64 X60Qx_16 = productRe_0_coml2yl7h1(ar_2, ai_2, br_2, bi_2, NIM_FALSE);
                                re_4 = plus_0_coml2yl7h1(re_4, X60Qx_16, NIM_FALSE);
                                NF64 X60Qx_17 = productIm_0_coml2yl7h1(ar_2, ai_2, br_2, bi_2, NIM_FALSE);
                                im_4 = plus_0_coml2yl7h1(im_4, X60Qx_17, NIM_FALSE);
                                i_9 = ((NI64)(i_9 + (*p_5).xc_0));
                                j_8 = ((NI64)(j_8 + (*p_5).yr_0));
                                z_8 = ((NI64)(z_8 + IL64(1)));}
                              if (!(z_8 < (*p_5).k_0)) break;}}
                          ;
                          XC2QXB4Qlx_15: ;
                          os_1[((NI64)(IL64(2) * at_1))] = re_4;
                          os_1[((NI64)(((NI64)(IL64(2) * at_1)) + IL64(1)))] = im_4;
                          at_1 = ((NI64)(at_1 + IL64(1)));
                          c_6 = ((NI64)(c_6 + IL64(1)));}
                        if (!(c_6 < (*p_5).m_0)) break;}}
                    ;
                    XC2QXB4Qlx_13: ;
                    r_5 = ((NI64)(r_5 + IL64(1)));}
                  if (!(r_5 < (*p_5).n_0)) break;}}
              ;
              XC2QXB4Qlx_11: ;
              t_7 = ((NI64)(t_7 + IL64(1)));}
            X60Qx_13 = len_3_I12oavy1_alg6wab0a((*p_5).xs_0);
            if (!(t_7 < X60Qx_13)) break;}}
        ;
        XC2QXB4Qlx_9: ;}}
    break;
    default:
    {
      {
        }}
    break;}}
void boolMatmul_0_proukbwr2(MatPlan_0_proukbwr2* p_6, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* x_6, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* y_6, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* o_1){
  NB8* xs_2 = rowOf_0_Iwzqol01_casgqvlte((&(*x_6).d_00.b_0));
  NB8* ys_2 = rowOf_0_Iwzqol01_casgqvlte((&(*y_6).d_00.b_0));
  NB8* z_9 = rowToWrite_0_Imodm9p_ariqv3zzs((&(*o_1).d_00.b_0));
  NI64 at_22 = IL64(0);
  NI64 t_8 = IL64(0);
  NI64 X60Qx_18 = len_3_I12oavy1_alg6wab0a((*p_6).xs_0);
  if  (t_8 < X60Qx_18) {
    while  (NIM_TRUE) {
      {
        NI64 r_6 = IL64(0);
        if  (r_6 < (*p_6).n_0) {
          while  (NIM_TRUE) {
            {
              NI64 c_7 = IL64(0);
              if  (c_7 < (*p_6).m_0) {
                while  (NIM_TRUE) {
                  {
                    NB8 acc_0 = NIM_FALSE;
                    NI64* X60Qx_19 = getQ_8_Ii9b88kX60Qbody_0_proukbwr2((&(*p_6).xs_0), t_8);
                    NI64 i_10 = ((NI64)((*X60Qx_19) + ((NI64)(r_6 * (*p_6).xr_0))));
                    NI64* X60Qx_20 = getQ_8_Ii9b88k_ans73xenm((&(*p_6).ys_0), t_8);
                    NI64 j_9 = ((NI64)((*X60Qx_20) + ((NI64)(c_7 * (*p_6).yc_0))));
                    NI64 k_6 = IL64(0);
                    while  (NIM_TRUE) {
                      if  ((!(k_6 < (*p_6).k_0))) {
                        goto XC2QXB4Qcl_11;}
                      ;
                      XC2QXB4Qcz_12: ;
                      if  (acc_0) {
                        goto XC2QXB4Qcl_11;}
                      ;
                      XC2QXB4Qct_9: ;
                      {
                        acc_0 = both_0_kerwu16of(xs_2[i_10], ys_2[j_9]);
                        i_10 = ((NI64)(i_10 + (*p_6).xc_0));
                        j_9 = ((NI64)(j_9 + (*p_6).yr_0));
                        k_6 = ((NI64)(k_6 + IL64(1)));}
                      goto XC2QXB4Qce_10;
                      XC2QXB4Qcl_11: ;
                      {
                        goto XC2QXB4Qlx_7;}
                      XC2QXB4Qce_10: ;}
                    XC2QXB4Qlx_7: ;
                    z_9[at_22] = acc_0;
                    at_22 = ((NI64)(at_22 + IL64(1)));
                    c_7 = ((NI64)(c_7 + IL64(1)));}
                  if (!(c_7 < (*p_6).m_0)) break;}}
              ;
              XC2QXB4Qlx_5: ;
              r_6 = ((NI64)(r_6 + IL64(1)));}
            if (!(r_6 < (*p_6).n_0)) break;}}
        ;
        XC2QXB4Qlx_3: ;
        t_8 = ((NI64)(t_8 + IL64(1)));}
      X60Qx_18 = len_3_I12oavy1_alg6wab0a((*p_6).xs_0);
      if (!(t_8 < X60Qx_18)) break;}}
  ;
  XC2QXB4Qlx_1: ;}
ErrorCode_0_sysvq0asl multiply_0_proukbwr2(MatPlan_0_proukbwr2* p_8, NB8 isPairs_0, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* x_8, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* y_8, X60Qt_0_IArefSX42ufferX2eX4fbjX2e0X2ebufycwoyy1_ariqv3zzs* o_2){
  if  (isPairs_0) {
    {
      complexMatmul_0_proukbwr2((&(*p_8)), x_8, y_8, o_2);}}
  else {
    {
      switch ((*x_8).d_00.dtype_0){
        case IL64(0):
        {
          {
            boolMatmul_0_proukbwr2((&(*p_8)), x_8, y_8, o_2);}}
        break;
        case IL64(1):
        {
          {
            ErrorCode_0_sysvq0asl X60QcanRaise_0;
            {
              MatPlan_0_proukbwr2* pX60Qh_1 = (&(*p_8));
              Numbers_0_I3p523h_ariqv3zzs* xX60Qh_2 = (&(*x_8).d_00.i8_0);
              Numbers_0_I3p523h_ariqv3zzs* yX60Qh_3 = (&(*y_8).d_00.i8_0);
              Numbers_0_I3p523h_ariqv3zzs* zX60Qh_4 = (&(*o_2).d_00.i8_0);
              {
                NI8* X60QxX60Qh_6;
                {
                  {
                    X60QxX60Qh_6 = (*(&(*xX60Qh_2))).first_0;
                    returnLabelX60Qh_12: ;}}
                NI8* X60QxX60Qh_7;
                {
                  {
                    X60QxX60Qh_7 = (*(&(*yX60Qh_3))).first_0;
                    returnLabelX60Qh_15: ;}}
                NI8* X60QxX60Qh_8;
                {
                  {
                    X60QxX60Qh_8 = (*zX60Qh_4).first_0;
                    returnLabelX60Qh_18: ;}}
                rowsMultiplied_0_Iee3h281_proukbwr2((&(*pX60Qh_1)), X60QxX60Qh_6, X60QxX60Qh_7, X60QxX60Qh_8, ((NI8)IL64(0)));
                X60QcanRaise_0 = IL64(0);
                returnLabelX60Qh_9: ;}}
            if  (X60QcanRaise_0) {
              return X60QcanRaise_0;}
            ;}}
        break;
        case IL64(2):
        {
          {
            ErrorCode_0_sysvq0asl X60QcanRaise_1;
            {
              MatPlan_0_proukbwr2* pX60Qh_19 = (&(*p_8));
              Numbers_0_Iwwxxzg1_ariqv3zzs* xX60Qh_20 = (&(*x_8).d_00.i16_0);
              Numbers_0_Iwwxxzg1_ariqv3zzs* yX60Qh_21 = (&(*y_8).d_00.i16_0);
              Numbers_0_Iwwxxzg1_ariqv3zzs* zX60Qh_22 = (&(*o_2).d_00.i16_0);
              {
                NI16* X60QxX60Qh_24;
                {
                  {
                    X60QxX60Qh_24 = (*(&(*xX60Qh_20))).first_0;
                    returnLabelX60Qh_30: ;}}
                NI16* X60QxX60Qh_25;
                {
                  {
                    X60QxX60Qh_25 = (*(&(*yX60Qh_21))).first_0;
                    returnLabelX60Qh_33: ;}}
                NI16* X60QxX60Qh_26;
                {
                  {
                    X60QxX60Qh_26 = (*zX60Qh_22).first_0;
                    returnLabelX60Qh_36: ;}}
                rowsMultiplied_0_Iwk1zi81_proukbwr2((&(*pX60Qh_19)), X60QxX60Qh_24, X60QxX60Qh_25, X60QxX60Qh_26, ((NI16)IL64(0)));
                X60QcanRaise_1 = IL64(0);
                returnLabelX60Qh_27: ;}}
            if  (X60QcanRaise_1) {
              return X60QcanRaise_1;}
            ;}}
        break;
        case IL64(3):
        {
          {
            ErrorCode_0_sysvq0asl X60QcanRaise_2;
            {
              MatPlan_0_proukbwr2* pX60Qh_37 = (&(*p_8));
              Numbers_0_Ialug1c1_ariqv3zzs* xX60Qh_38 = (&(*x_8).d_00.i32_0);
              Numbers_0_Ialug1c1_ariqv3zzs* yX60Qh_39 = (&(*y_8).d_00.i32_0);
              Numbers_0_Ialug1c1_ariqv3zzs* zX60Qh_40 = (&(*o_2).d_00.i32_0);
              {
                NI32* X60QxX60Qh_42;
                {
                  {
                    X60QxX60Qh_42 = (*(&(*xX60Qh_38))).first_0;
                    returnLabelX60Qh_48: ;}}
                NI32* X60QxX60Qh_43;
                {
                  {
                    X60QxX60Qh_43 = (*(&(*yX60Qh_39))).first_0;
                    returnLabelX60Qh_51: ;}}
                NI32* X60QxX60Qh_44;
                {
                  {
                    X60QxX60Qh_44 = (*zX60Qh_40).first_0;
                    returnLabelX60Qh_54: ;}}
                rowsMultiplied_0_Iso1yci1_proukbwr2((&(*pX60Qh_37)), X60QxX60Qh_42, X60QxX60Qh_43, X60QxX60Qh_44, ((NI32)IL64(0)));
                X60QcanRaise_2 = IL64(0);
                returnLabelX60Qh_45: ;}}
            if  (X60QcanRaise_2) {
              return X60QcanRaise_2;}
            ;}}
        break;
        case IL64(4):
        {
          {
            ErrorCode_0_sysvq0asl X60QcanRaise_3;
            {
              MatPlan_0_proukbwr2* pX60Qh_55 = (&(*p_8));
              Numbers_0_Iupjo531_ariqv3zzs* xX60Qh_56 = (&(*x_8).d_00.i64_0);
              Numbers_0_Iupjo531_ariqv3zzs* yX60Qh_57 = (&(*y_8).d_00.i64_0);
              Numbers_0_Iupjo531_ariqv3zzs* zX60Qh_58 = (&(*o_2).d_00.i64_0);
              {
                NI64* X60QxX60Qh_60;
                {
                  {
                    X60QxX60Qh_60 = (*(&(*xX60Qh_56))).first_0;
                    returnLabelX60Qh_66: ;}}
                NI64* X60QxX60Qh_61;
                {
                  {
                    X60QxX60Qh_61 = (*(&(*yX60Qh_57))).first_0;
                    returnLabelX60Qh_69: ;}}
                NI64* X60QxX60Qh_62;
                {
                  {
                    X60QxX60Qh_62 = (*zX60Qh_58).first_0;
                    returnLabelX60Qh_72: ;}}
                rowsMultiplied_0_Isnhkem1_proukbwr2((&(*pX60Qh_55)), X60QxX60Qh_60, X60QxX60Qh_61, X60QxX60Qh_62, ((NI64)IL64(0)));
                X60QcanRaise_3 = IL64(0);
                returnLabelX60Qh_63: ;}}
            if  (X60QcanRaise_3) {
              return X60QcanRaise_3;}
            ;}}
        break;
        case IL64(5):
        {
          {
            ErrorCode_0_sysvq0asl X60QcanRaise_4;
            {
              MatPlan_0_proukbwr2* pX60Qh_73 = (&(*p_8));
              Numbers_0_Il34eg8_ariqv3zzs* xX60Qh_74 = (&(*x_8).d_00.u8_0);
              Numbers_0_Il34eg8_ariqv3zzs* yX60Qh_75 = (&(*y_8).d_00.u8_0);
              Numbers_0_Il34eg8_ariqv3zzs* zX60Qh_76 = (&(*o_2).d_00.u8_0);
              {
                NU8* X60QxX60Qh_78;
                {
                  {
                    X60QxX60Qh_78 = (*(&(*xX60Qh_74))).first_0;
                    returnLabelX60Qh_84: ;}}
                NU8* X60QxX60Qh_79;
                {
                  {
                    X60QxX60Qh_79 = (*(&(*yX60Qh_75))).first_0;
                    returnLabelX60Qh_87: ;}}
                NU8* X60QxX60Qh_80;
                {
                  {
                    X60QxX60Qh_80 = (*zX60Qh_76).first_0;
                    returnLabelX60Qh_90: ;}}
                rowsMultiplied_0_I7gjuvq1_proukbwr2((&(*pX60Qh_73)), X60QxX60Qh_78, X60QxX60Qh_79, X60QxX60Qh_80, ((NU8)0ull));
                X60QcanRaise_4 = IL64(0);
                returnLabelX60Qh_81: ;}}
            if  (X60QcanRaise_4) {
              return X60QcanRaise_4;}
            ;}}
        break;
        case IL64(6):
        {
          {
            ErrorCode_0_sysvq0asl X60QcanRaise_5;
            {
              MatPlan_0_proukbwr2* pX60Qh_91 = (&(*p_8));
              Numbers_0_Ipwo682_ariqv3zzs* xX60Qh_92 = (&(*x_8).d_00.u16_0);
              Numbers_0_Ipwo682_ariqv3zzs* yX60Qh_93 = (&(*y_8).d_00.u16_0);
              Numbers_0_Ipwo682_ariqv3zzs* zX60Qh_94 = (&(*o_2).d_00.u16_0);
              {
                NU16* X60QxX60Qh_96;
                {
                  {
                    X60QxX60Qh_96 = (*(&(*xX60Qh_92))).first_0;
                    returnLabelX60Qh_102: ;}}
                NU16* X60QxX60Qh_97;
                {
                  {
                    X60QxX60Qh_97 = (*(&(*yX60Qh_93))).first_0;
                    returnLabelX60Qh_105: ;}}
                NU16* X60QxX60Qh_98;
                {
                  {
                    X60QxX60Qh_98 = (*zX60Qh_94).first_0;
                    returnLabelX60Qh_108: ;}}
                rowsMultiplied_0_Iizinzi1_proukbwr2((&(*pX60Qh_91)), X60QxX60Qh_96, X60QxX60Qh_97, X60QxX60Qh_98, ((NU16)0ull));
                X60QcanRaise_5 = IL64(0);
                returnLabelX60Qh_99: ;}}
            if  (X60QcanRaise_5) {
              return X60QcanRaise_5;}
            ;}}
        break;
        case IL64(7):
        {
          {
            ErrorCode_0_sysvq0asl X60QcanRaise_6;
            {
              MatPlan_0_proukbwr2* pX60Qh_109 = (&(*p_8));
              Numbers_0_Iyonsx01_ariqv3zzs* xX60Qh_110 = (&(*x_8).d_00.u32_0);
              Numbers_0_Iyonsx01_ariqv3zzs* yX60Qh_111 = (&(*y_8).d_00.u32_0);
              Numbers_0_Iyonsx01_ariqv3zzs* zX60Qh_112 = (&(*o_2).d_00.u32_0);
              {
                NU32* X60QxX60Qh_114;
                {
                  {
                    X60QxX60Qh_114 = (*(&(*xX60Qh_110))).first_0;
                    returnLabelX60Qh_120: ;}}
                NU32* X60QxX60Qh_115;
                {
                  {
                    X60QxX60Qh_115 = (*(&(*yX60Qh_111))).first_0;
                    returnLabelX60Qh_123: ;}}
                NU32* X60QxX60Qh_116;
                {
                  {
                    X60QxX60Qh_116 = (*zX60Qh_112).first_0;
                    returnLabelX60Qh_126: ;}}
                rowsMultiplied_0_I1lwfid1_proukbwr2((&(*pX60Qh_109)), X60QxX60Qh_114, X60QxX60Qh_115, X60QxX60Qh_116, ((NU32)0ull));
                X60QcanRaise_6 = IL64(0);
                returnLabelX60Qh_117: ;}}
            if  (X60QcanRaise_6) {
              return X60QcanRaise_6;}
            ;}}
        break;
        case IL64(8):
        {
          {
            ErrorCode_0_sysvq0asl X60QcanRaise_7;
            {
              MatPlan_0_proukbwr2* pX60Qh_127 = (&(*p_8));
              Numbers_0_Ikiqn6s1_ariqv3zzs* xX60Qh_128 = (&(*x_8).d_00.u64_0);
              Numbers_0_Ikiqn6s1_ariqv3zzs* yX60Qh_129 = (&(*y_8).d_00.u64_0);
              Numbers_0_Ikiqn6s1_ariqv3zzs* zX60Qh_130 = (&(*o_2).d_00.u64_0);
              {
                NU64* X60QxX60Qh_132;
                {
                  {
                    X60QxX60Qh_132 = (*(&(*xX60Qh_128))).first_0;
                    returnLabelX60Qh_138: ;}}
                NU64* X60QxX60Qh_133;
                {
                  {
                    X60QxX60Qh_133 = (*(&(*yX60Qh_129))).first_0;
                    returnLabelX60Qh_141: ;}}
                NU64* X60QxX60Qh_134;
                {
                  {
                    X60QxX60Qh_134 = (*zX60Qh_130).first_0;
                    returnLabelX60Qh_144: ;}}
                rowsMultiplied_0_Iwj6x1s_proukbwr2((&(*pX60Qh_127)), X60QxX60Qh_132, X60QxX60Qh_133, X60QxX60Qh_134, ((NU64)0ull));
                X60QcanRaise_7 = IL64(0);
                returnLabelX60Qh_135: ;}}
            if  (X60QcanRaise_7) {
              return X60QcanRaise_7;}
            ;}}
        break;
        case IL64(9):
        {
          {
            ErrorCode_0_sysvq0asl X60QcanRaise_8;
            {
              MatPlan_0_proukbwr2* pX60Qh_145 = (&(*p_8));
              Numbers_0_Id2xy7l_ariqv3zzs* xX60Qh_146 = (&(*x_8).d_00.f32_0);
              Numbers_0_Id2xy7l_ariqv3zzs* yX60Qh_147 = (&(*y_8).d_00.f32_0);
              Numbers_0_Id2xy7l_ariqv3zzs* zX60Qh_148 = (&(*o_2).d_00.f32_0);
              {
                NF32* X60QxX60Qh_150;
                {
                  {
                    X60QxX60Qh_150 = (*(&(*xX60Qh_146))).first_0;
                    returnLabelX60Qh_156: ;}}
                NF32* X60QxX60Qh_151;
                {
                  {
                    X60QxX60Qh_151 = (*(&(*yX60Qh_147))).first_0;
                    returnLabelX60Qh_159: ;}}
                NF32* X60QxX60Qh_152;
                {
                  {
                    X60QxX60Qh_152 = (*zX60Qh_148).first_0;
                    returnLabelX60Qh_162: ;}}
                rowsMultiplied_0_I1fcn8d1_proukbwr2((&(*pX60Qh_145)), X60QxX60Qh_150, X60QxX60Qh_151, X60QxX60Qh_152, ((NF32)0.0));
                X60QcanRaise_8 = IL64(0);
                returnLabelX60Qh_153: ;}}
            if  (X60QcanRaise_8) {
              return X60QcanRaise_8;}
            ;}}
        break;
        case IL64(10):
        {
          {
            ErrorCode_0_sysvq0asl X60QcanRaise_9;
            {
              MatPlan_0_proukbwr2* pX60Qh_163 = (&(*p_8));
              Numbers_0_I7tianu1_ariqv3zzs* xX60Qh_164 = (&(*x_8).d_00.f64_0);
              Numbers_0_I7tianu1_ariqv3zzs* yX60Qh_165 = (&(*y_8).d_00.f64_0);
              Numbers_0_I7tianu1_ariqv3zzs* zX60Qh_166 = (&(*o_2).d_00.f64_0);
              {
                NF64* X60QxX60Qh_168;
                {
                  {
                    X60QxX60Qh_168 = (*(&(*xX60Qh_164))).first_0;
                    returnLabelX60Qh_174: ;}}
                NF64* X60QxX60Qh_169;
                {
                  {
                    X60QxX60Qh_169 = (*(&(*yX60Qh_165))).first_0;
                    returnLabelX60Qh_177: ;}}
                NF64* X60QxX60Qh_170;
                {
                  {
                    X60QxX60Qh_170 = (*zX60Qh_166).first_0;
                    returnLabelX60Qh_180: ;}}
                rowsMultiplied_0_Ipcecl21_proukbwr2((&(*pX60Qh_163)), X60QxX60Qh_168, X60QxX60Qh_169, X60QxX60Qh_170, ((NF64)0.0));
                X60QcanRaise_9 = IL64(0);
                returnLabelX60Qh_171: ;}}
            if  (X60QcanRaise_9) {
              return X60QcanRaise_9;}
            ;}}
        break;
        case IL64(11):
        case IL64(12):
        {
          {
            }}
        break;}}}
  ;
  return IL64(0);}
static inline NI64* getQ_8_Ii9b88kX60Qbody_0_proukbwr2(seq_0_Iotb7mc_alg6wab0a* sX60Qb_3, NI64 iX60Qb_11){
  NI64* result_4;
  result_4 = (&(*sX60Qb_3).data_0[iX60Qb_11]);
  return result_4;}
void rowsMultiplied_0_Iee3h281_proukbwr2(MatPlan_0_proukbwr2* p_39, NI8* x_73, NI8* y_39, NI8* z_40, NI8 none_36){
  NI64 m_3 = (*p_39).m_0;
  NB8 X60Qx_51;
  if  (m_3 <= ((NI64)IL64(6))) {
    {
      X60Qx_51 = (((NI64)IL64(4)) <= (*p_39).n_0);}}
  else {
    {
      X60Qx_51 = NIM_FALSE;}}
  ;
  NB8 few_1 = X60Qx_51;
  NI64 t_9 = IL64(0);
  NI64 X60Qx_52 = len_3_I12oavy1_alg6wab0a((*p_39).xs_0);
  if  (t_9 < X60Qx_52) {
    while  (NIM_TRUE) {
      {
        if  ((!NIM_TRUE)) {
          goto XC2QXB4Qcl_5;}
        ;
        XC2QXB4Qcz_8: ;
        if  ((!(m_3 == IL64(1)))) {
          goto XC2QXB4Qcl_5;}
        ;
        XC2QXB4Qcz_7: ;
        if  ((!((*p_39).xr_0 == IL64(1)))) {
          goto XC2QXB4Qcl_5;}
        ;
        XC2QXB4Qcz_6: ;
        if  ((!(IL64(8) <= (*p_39).n_0))) {
          goto XC2QXB4Qcl_5;}
        ;
        XC2QXB4Qct_3: ;
        {
          sumsTogether_0_Iwv933l1_proukbwr2((&(*p_39)), t_9, x_73, y_39, z_40, none_36);}
        goto XC2QXB4Qce_4;
        XC2QXB4Qcl_5: ;
        {
          if  (m_3 == IL64(1)) {
            goto XC2QXB4Qct_9;}
          ;
          XC2QXB4Qcz_12: ;
          if  ((!NIM_TRUE)) {
            goto XC2QXB4Qcl_11;}
          ;
          XC2QXB4Qcz_14: ;
          if  ((!few_1)) {
            goto XC2QXB4Qcl_11;}
          ;
          XC2QXB4Qcz_13: ;
          if  ((!((*p_39).xc_0 == IL64(1)))) {
            goto XC2QXB4Qcl_11;}
          ;
          XC2QXB4Qct_9: ;
          {
            sumsOfRows_0_Ijb76yv_proukbwr2((&(*p_39)), t_9, x_73, y_39, z_40, none_36);}
          goto XC2QXB4Qce_10;
          XC2QXB4Qcl_11: ;
          {
            if  ((!NIM_TRUE)) {
              goto XC2QXB4Qcl_17;}
            ;
            XC2QXB4Qcz_20: ;
            if  ((!few_1)) {
              goto XC2QXB4Qcl_17;}
            ;
            XC2QXB4Qcz_19: ;
            if  ((!((*p_39).xr_0 == IL64(1)))) {
              goto XC2QXB4Qcl_17;}
            ;
            XC2QXB4Qcz_18: ;
            if  ((!(IL64(8) <= (*p_39).n_0))) {
              goto XC2QXB4Qcl_17;}
            ;
            XC2QXB4Qct_15: ;
            {
              turned_0_I20capm1_proukbwr2((&(*p_39)), t_9, x_73, y_39, z_40, none_36);}
            goto XC2QXB4Qce_16;
            XC2QXB4Qcl_17: ;
            {
              rowsTogether_0_Itnw1qd1_proukbwr2((&(*p_39)), t_9, ((NI64)(((NI64)(t_9 * (*p_39).n_0)) * m_3)), x_73, y_39, z_40, none_36);}
            XC2QXB4Qce_16: ;}
          XC2QXB4Qce_10: ;}
        XC2QXB4Qce_4: ;
        t_9 = ((NI64)(t_9 + IL64(1)));}
      X60Qx_52 = len_3_I12oavy1_alg6wab0a((*p_39).xs_0);
      if (!(t_9 < X60Qx_52)) break;}}
  ;
  XC2QXB4Qlx_1: ;}
void rowsMultiplied_0_Iwk1zi81_proukbwr2(MatPlan_0_proukbwr2* p_44, NI16* x_80, NI16* y_44, NI16* z_45, NI16 none_41){
  NI64 m_4 = (*p_44).m_0;
  NB8 X60Qx_53;
  if  (m_4 <= ((NI64)IL64(6))) {
    {
      X60Qx_53 = (((NI64)IL64(4)) <= (*p_44).n_0);}}
  else {
    {
      X60Qx_53 = NIM_FALSE;}}
  ;
  NB8 few_2 = X60Qx_53;
  NI64 t_14 = IL64(0);
  NI64 X60Qx_54 = len_3_I12oavy1_alg6wab0a((*p_44).xs_0);
  if  (t_14 < X60Qx_54) {
    while  (NIM_TRUE) {
      {
        if  ((!NIM_TRUE)) {
          goto XC2QXB4Qcl_5;}
        ;
        XC2QXB4Qcz_8: ;
        if  ((!(m_4 == IL64(1)))) {
          goto XC2QXB4Qcl_5;}
        ;
        XC2QXB4Qcz_7: ;
        if  ((!((*p_44).xr_0 == IL64(1)))) {
          goto XC2QXB4Qcl_5;}
        ;
        XC2QXB4Qcz_6: ;
        if  ((!(IL64(8) <= (*p_44).n_0))) {
          goto XC2QXB4Qcl_5;}
        ;
        XC2QXB4Qct_3: ;
        {
          sumsTogether_0_I33fbri_proukbwr2((&(*p_44)), t_14, x_80, y_44, z_45, none_41);}
        goto XC2QXB4Qce_4;
        XC2QXB4Qcl_5: ;
        {
          if  (m_4 == IL64(1)) {
            goto XC2QXB4Qct_9;}
          ;
          XC2QXB4Qcz_12: ;
          if  ((!NIM_TRUE)) {
            goto XC2QXB4Qcl_11;}
          ;
          XC2QXB4Qcz_14: ;
          if  ((!few_2)) {
            goto XC2QXB4Qcl_11;}
          ;
          XC2QXB4Qcz_13: ;
          if  ((!((*p_44).xc_0 == IL64(1)))) {
            goto XC2QXB4Qcl_11;}
          ;
          XC2QXB4Qct_9: ;
          {
            sumsOfRows_0_Ir2e08f1_proukbwr2((&(*p_44)), t_14, x_80, y_44, z_45, none_41);}
          goto XC2QXB4Qce_10;
          XC2QXB4Qcl_11: ;
          {
            if  ((!NIM_TRUE)) {
              goto XC2QXB4Qcl_17;}
            ;
            XC2QXB4Qcz_20: ;
            if  ((!few_2)) {
              goto XC2QXB4Qcl_17;}
            ;
            XC2QXB4Qcz_19: ;
            if  ((!((*p_44).xr_0 == IL64(1)))) {
              goto XC2QXB4Qcl_17;}
            ;
            XC2QXB4Qcz_18: ;
            if  ((!(IL64(8) <= (*p_44).n_0))) {
              goto XC2QXB4Qcl_17;}
            ;
            XC2QXB4Qct_15: ;
            {
              turned_0_Ipt5os7_proukbwr2((&(*p_44)), t_14, x_80, y_44, z_45, none_41);}
            goto XC2QXB4Qce_16;
            XC2QXB4Qcl_17: ;
            {
              rowsTogether_0_Ied7ahy1_proukbwr2((&(*p_44)), t_14, ((NI64)(((NI64)(t_14 * (*p_44).n_0)) * m_4)), x_80, y_44, z_45, none_41);}
            XC2QXB4Qce_16: ;}
          XC2QXB4Qce_10: ;}
        XC2QXB4Qce_4: ;
        t_14 = ((NI64)(t_14 + IL64(1)));}
      X60Qx_54 = len_3_I12oavy1_alg6wab0a((*p_44).xs_0);
      if (!(t_14 < X60Qx_54)) break;}}
  ;
  XC2QXB4Qlx_1: ;}
void rowsMultiplied_0_Iso1yci1_proukbwr2(MatPlan_0_proukbwr2* p_49, NI32* x_87, NI32* y_49, NI32* z_50, NI32 none_46){
  NI64 m_5 = (*p_49).m_0;
  NB8 X60Qx_55;
  if  (m_5 <= ((NI64)IL64(6))) {
    {
      X60Qx_55 = (((NI64)IL64(4)) <= (*p_49).n_0);}}
  else {
    {
      X60Qx_55 = NIM_FALSE;}}
  ;
  NB8 few_3 = X60Qx_55;
  NI64 t_19 = IL64(0);
  NI64 X60Qx_56 = len_3_I12oavy1_alg6wab0a((*p_49).xs_0);
  if  (t_19 < X60Qx_56) {
    while  (NIM_TRUE) {
      {
        if  ((!NIM_TRUE)) {
          goto XC2QXB4Qcl_5;}
        ;
        XC2QXB4Qcz_8: ;
        if  ((!(m_5 == IL64(1)))) {
          goto XC2QXB4Qcl_5;}
        ;
        XC2QXB4Qcz_7: ;
        if  ((!((*p_49).xr_0 == IL64(1)))) {
          goto XC2QXB4Qcl_5;}
        ;
        XC2QXB4Qcz_6: ;
        if  ((!(IL64(8) <= (*p_49).n_0))) {
          goto XC2QXB4Qcl_5;}
        ;
        XC2QXB4Qct_3: ;
        {
          sumsTogether_0_Ib17u92_proukbwr2((&(*p_49)), t_19, x_87, y_49, z_50, none_46);}
        goto XC2QXB4Qce_4;
        XC2QXB4Qcl_5: ;
        {
          if  (m_5 == IL64(1)) {
            goto XC2QXB4Qct_9;}
          ;
          XC2QXB4Qcz_12: ;
          if  ((!NIM_TRUE)) {
            goto XC2QXB4Qcl_11;}
          ;
          XC2QXB4Qcz_14: ;
          if  ((!few_3)) {
            goto XC2QXB4Qcl_11;}
          ;
          XC2QXB4Qcz_13: ;
          if  ((!((*p_49).xc_0 == IL64(1)))) {
            goto XC2QXB4Qcl_11;}
          ;
          XC2QXB4Qct_9: ;
          {
            sumsOfRows_0_Illcmss_proukbwr2((&(*p_49)), t_19, x_87, y_49, z_50, none_46);}
          goto XC2QXB4Qce_10;
          XC2QXB4Qcl_11: ;
          {
            if  ((!NIM_TRUE)) {
              goto XC2QXB4Qcl_17;}
            ;
            XC2QXB4Qcz_20: ;
            if  ((!few_3)) {
              goto XC2QXB4Qcl_17;}
            ;
            XC2QXB4Qcz_19: ;
            if  ((!((*p_49).xr_0 == IL64(1)))) {
              goto XC2QXB4Qcl_17;}
            ;
            XC2QXB4Qcz_18: ;
            if  ((!(IL64(8) <= (*p_49).n_0))) {
              goto XC2QXB4Qcl_17;}
            ;
            XC2QXB4Qct_15: ;
            {
              turned_0_Ix9qgmp1_proukbwr2((&(*p_49)), t_19, x_87, y_49, z_50, none_46);}
            goto XC2QXB4Qce_16;
            XC2QXB4Qcl_17: ;
            {
              rowsTogether_0_Itzcibj1_proukbwr2((&(*p_49)), t_19, ((NI64)(((NI64)(t_19 * (*p_49).n_0)) * m_5)), x_87, y_49, z_50, none_46);}
            XC2QXB4Qce_16: ;}
          XC2QXB4Qce_10: ;}
        XC2QXB4Qce_4: ;
        t_19 = ((NI64)(t_19 + IL64(1)));}
      X60Qx_56 = len_3_I12oavy1_alg6wab0a((*p_49).xs_0);
      if (!(t_19 < X60Qx_56)) break;}}
  ;
  XC2QXB4Qlx_1: ;}
void rowsMultiplied_0_Isnhkem1_proukbwr2(MatPlan_0_proukbwr2* p_54, NI64* x_94, NI64* y_54, NI64* z_55, NI64 none_51){
  NI64 m_6 = (*p_54).m_0;
  NB8 X60Qx_57;
  if  (m_6 <= ((NI64)IL64(6))) {
    {
      X60Qx_57 = (((NI64)IL64(4)) <= (*p_54).n_0);}}
  else {
    {
      X60Qx_57 = NIM_FALSE;}}
  ;
  NB8 few_4 = X60Qx_57;
  NI64 t_24 = IL64(0);
  NI64 X60Qx_58 = len_3_I12oavy1_alg6wab0a((*p_54).xs_0);
  if  (t_24 < X60Qx_58) {
    while  (NIM_TRUE) {
      {
        if  ((!NIM_TRUE)) {
          goto XC2QXB4Qcl_5;}
        ;
        XC2QXB4Qcz_8: ;
        if  ((!(m_6 == IL64(1)))) {
          goto XC2QXB4Qcl_5;}
        ;
        XC2QXB4Qcz_7: ;
        if  ((!((*p_54).xr_0 == IL64(1)))) {
          goto XC2QXB4Qcl_5;}
        ;
        XC2QXB4Qcz_6: ;
        if  ((!(IL64(8) <= (*p_54).n_0))) {
          goto XC2QXB4Qcl_5;}
        ;
        XC2QXB4Qct_3: ;
        {
          sumsTogether_0_I9wrft1_proukbwr2((&(*p_54)), t_24, x_94, y_54, z_55, none_51);}
        goto XC2QXB4Qce_4;
        XC2QXB4Qcl_5: ;
        {
          if  (m_6 == IL64(1)) {
            goto XC2QXB4Qct_9;}
          ;
          XC2QXB4Qcz_12: ;
          if  ((!NIM_TRUE)) {
            goto XC2QXB4Qcl_11;}
          ;
          XC2QXB4Qcz_14: ;
          if  ((!few_4)) {
            goto XC2QXB4Qcl_11;}
          ;
          XC2QXB4Qcz_13: ;
          if  ((!((*p_54).xc_0 == IL64(1)))) {
            goto XC2QXB4Qcl_11;}
          ;
          XC2QXB4Qct_9: ;
          {
            sumsOfRows_0_I6eue641_proukbwr2((&(*p_54)), t_24, x_94, y_54, z_55, none_51);}
          goto XC2QXB4Qce_10;
          XC2QXB4Qcl_11: ;
          {
            if  ((!NIM_TRUE)) {
              goto XC2QXB4Qcl_17;}
            ;
            XC2QXB4Qcz_20: ;
            if  ((!few_4)) {
              goto XC2QXB4Qcl_17;}
            ;
            XC2QXB4Qcz_19: ;
            if  ((!((*p_54).xr_0 == IL64(1)))) {
              goto XC2QXB4Qcl_17;}
            ;
            XC2QXB4Qcz_18: ;
            if  ((!(IL64(8) <= (*p_54).n_0))) {
              goto XC2QXB4Qcl_17;}
            ;
            XC2QXB4Qct_15: ;
            {
              turned_0_Inokzys_proukbwr2((&(*p_54)), t_24, x_94, y_54, z_55, none_51);}
            goto XC2QXB4Qce_16;
            XC2QXB4Qcl_17: ;
            {
              rowsTogether_0_Icrryf1_proukbwr2((&(*p_54)), t_24, ((NI64)(((NI64)(t_24 * (*p_54).n_0)) * m_6)), x_94, y_54, z_55, none_51);}
            XC2QXB4Qce_16: ;}
          XC2QXB4Qce_10: ;}
        XC2QXB4Qce_4: ;
        t_24 = ((NI64)(t_24 + IL64(1)));}
      X60Qx_58 = len_3_I12oavy1_alg6wab0a((*p_54).xs_0);
      if (!(t_24 < X60Qx_58)) break;}}
  ;
  XC2QXB4Qlx_1: ;}
void rowsMultiplied_0_I7gjuvq1_proukbwr2(MatPlan_0_proukbwr2* p_59, NU8* x_101, NU8* y_59, NU8* z_60, NU8 none_56){
  NI64 m_7 = (*p_59).m_0;
  NB8 X60Qx_59;
  if  (m_7 <= ((NI64)IL64(6))) {
    {
      X60Qx_59 = (((NI64)IL64(4)) <= (*p_59).n_0);}}
  else {
    {
      X60Qx_59 = NIM_FALSE;}}
  ;
  NB8 few_5 = X60Qx_59;
  NI64 t_29 = IL64(0);
  NI64 X60Qx_60 = len_3_I12oavy1_alg6wab0a((*p_59).xs_0);
  if  (t_29 < X60Qx_60) {
    while  (NIM_TRUE) {
      {
        if  ((!NIM_TRUE)) {
          goto XC2QXB4Qcl_5;}
        ;
        XC2QXB4Qcz_8: ;
        if  ((!(m_7 == IL64(1)))) {
          goto XC2QXB4Qcl_5;}
        ;
        XC2QXB4Qcz_7: ;
        if  ((!((*p_59).xr_0 == IL64(1)))) {
          goto XC2QXB4Qcl_5;}
        ;
        XC2QXB4Qcz_6: ;
        if  ((!(IL64(8) <= (*p_59).n_0))) {
          goto XC2QXB4Qcl_5;}
        ;
        XC2QXB4Qct_3: ;
        {
          sumsTogether_0_I68rpa91_proukbwr2((&(*p_59)), t_29, x_101, y_59, z_60, none_56);}
        goto XC2QXB4Qce_4;
        XC2QXB4Qcl_5: ;
        {
          if  (m_7 == IL64(1)) {
            goto XC2QXB4Qct_9;}
          ;
          XC2QXB4Qcz_12: ;
          if  ((!NIM_TRUE)) {
            goto XC2QXB4Qcl_11;}
          ;
          XC2QXB4Qcz_14: ;
          if  ((!few_5)) {
            goto XC2QXB4Qcl_11;}
          ;
          XC2QXB4Qcz_13: ;
          if  ((!((*p_59).xc_0 == IL64(1)))) {
            goto XC2QXB4Qcl_11;}
          ;
          XC2QXB4Qct_9: ;
          {
            sumsOfRows_0_Iq05l18_proukbwr2((&(*p_59)), t_29, x_101, y_59, z_60, none_56);}
          goto XC2QXB4Qce_10;
          XC2QXB4Qcl_11: ;
          {
            if  ((!NIM_TRUE)) {
              goto XC2QXB4Qcl_17;}
            ;
            XC2QXB4Qcz_20: ;
            if  ((!few_5)) {
              goto XC2QXB4Qcl_17;}
            ;
            XC2QXB4Qcz_19: ;
            if  ((!((*p_59).xr_0 == IL64(1)))) {
              goto XC2QXB4Qcl_17;}
            ;
            XC2QXB4Qcz_18: ;
            if  ((!(IL64(8) <= (*p_59).n_0))) {
              goto XC2QXB4Qcl_17;}
            ;
            XC2QXB4Qct_15: ;
            {
              turned_0_I2fqh8c1_proukbwr2((&(*p_59)), t_29, x_101, y_59, z_60, none_56);}
            goto XC2QXB4Qce_16;
            XC2QXB4Qcl_17: ;
            {
              rowsTogether_0_Ixke4471_proukbwr2((&(*p_59)), t_29, ((NI64)(((NI64)(t_29 * (*p_59).n_0)) * m_7)), x_101, y_59, z_60, none_56);}
            XC2QXB4Qce_16: ;}
          XC2QXB4Qce_10: ;}
        XC2QXB4Qce_4: ;
        t_29 = ((NI64)(t_29 + IL64(1)));}
      X60Qx_60 = len_3_I12oavy1_alg6wab0a((*p_59).xs_0);
      if (!(t_29 < X60Qx_60)) break;}}
  ;
  XC2QXB4Qlx_1: ;}
void rowsMultiplied_0_Iizinzi1_proukbwr2(MatPlan_0_proukbwr2* p_64, NU16* x_108, NU16* y_64, NU16* z_65, NU16 none_61){
  NI64 m_8 = (*p_64).m_0;
  NB8 X60Qx_61;
  if  (m_8 <= ((NI64)IL64(6))) {
    {
      X60Qx_61 = (((NI64)IL64(4)) <= (*p_64).n_0);}}
  else {
    {
      X60Qx_61 = NIM_FALSE;}}
  ;
  NB8 few_6 = X60Qx_61;
  NI64 t_34 = IL64(0);
  NI64 X60Qx_62 = len_3_I12oavy1_alg6wab0a((*p_64).xs_0);
  if  (t_34 < X60Qx_62) {
    while  (NIM_TRUE) {
      {
        if  ((!NIM_TRUE)) {
          goto XC2QXB4Qcl_5;}
        ;
        XC2QXB4Qcz_8: ;
        if  ((!(m_8 == IL64(1)))) {
          goto XC2QXB4Qcl_5;}
        ;
        XC2QXB4Qcz_7: ;
        if  ((!((*p_64).xr_0 == IL64(1)))) {
          goto XC2QXB4Qcl_5;}
        ;
        XC2QXB4Qcz_6: ;
        if  ((!(IL64(8) <= (*p_64).n_0))) {
          goto XC2QXB4Qcl_5;}
        ;
        XC2QXB4Qct_3: ;
        {
          sumsTogether_0_Ies3coc1_proukbwr2((&(*p_64)), t_34, x_108, y_64, z_65, none_61);}
        goto XC2QXB4Qce_4;
        XC2QXB4Qcl_5: ;
        {
          if  (m_8 == IL64(1)) {
            goto XC2QXB4Qct_9;}
          ;
          XC2QXB4Qcz_12: ;
          if  ((!NIM_TRUE)) {
            goto XC2QXB4Qcl_11;}
          ;
          XC2QXB4Qcz_14: ;
          if  ((!few_6)) {
            goto XC2QXB4Qcl_11;}
          ;
          XC2QXB4Qcz_13: ;
          if  ((!((*p_64).xc_0 == IL64(1)))) {
            goto XC2QXB4Qcl_11;}
          ;
          XC2QXB4Qct_9: ;
          {
            sumsOfRows_0_Iq36zyp_proukbwr2((&(*p_64)), t_34, x_108, y_64, z_65, none_61);}
          goto XC2QXB4Qce_10;
          XC2QXB4Qcl_11: ;
          {
            if  ((!NIM_TRUE)) {
              goto XC2QXB4Qcl_17;}
            ;
            XC2QXB4Qcz_20: ;
            if  ((!few_6)) {
              goto XC2QXB4Qcl_17;}
            ;
            XC2QXB4Qcz_19: ;
            if  ((!((*p_64).xr_0 == IL64(1)))) {
              goto XC2QXB4Qcl_17;}
            ;
            XC2QXB4Qcz_18: ;
            if  ((!(IL64(8) <= (*p_64).n_0))) {
              goto XC2QXB4Qcl_17;}
            ;
            XC2QXB4Qct_15: ;
            {
              turned_0_Inm3w6b1_proukbwr2((&(*p_64)), t_34, x_108, y_64, z_65, none_61);}
            goto XC2QXB4Qce_16;
            XC2QXB4Qcl_17: ;
            {
              rowsTogether_0_I7xojgl1_proukbwr2((&(*p_64)), t_34, ((NI64)(((NI64)(t_34 * (*p_64).n_0)) * m_8)), x_108, y_64, z_65, none_61);}
            XC2QXB4Qce_16: ;}
          XC2QXB4Qce_10: ;}
        XC2QXB4Qce_4: ;
        t_34 = ((NI64)(t_34 + IL64(1)));}
      X60Qx_62 = len_3_I12oavy1_alg6wab0a((*p_64).xs_0);
      if (!(t_34 < X60Qx_62)) break;}}
  ;
  XC2QXB4Qlx_1: ;}
void rowsMultiplied_0_I1lwfid1_proukbwr2(MatPlan_0_proukbwr2* p_69, NU32* x_115, NU32* y_69, NU32* z_70, NU32 none_66){
  NI64 m_9 = (*p_69).m_0;
  NB8 X60Qx_63;
  if  (m_9 <= ((NI64)IL64(6))) {
    {
      X60Qx_63 = (((NI64)IL64(4)) <= (*p_69).n_0);}}
  else {
    {
      X60Qx_63 = NIM_FALSE;}}
  ;
  NB8 few_7 = X60Qx_63;
  NI64 t_39 = IL64(0);
  NI64 X60Qx_64 = len_3_I12oavy1_alg6wab0a((*p_69).xs_0);
  if  (t_39 < X60Qx_64) {
    while  (NIM_TRUE) {
      {
        if  ((!NIM_TRUE)) {
          goto XC2QXB4Qcl_5;}
        ;
        XC2QXB4Qcz_8: ;
        if  ((!(m_9 == IL64(1)))) {
          goto XC2QXB4Qcl_5;}
        ;
        XC2QXB4Qcz_7: ;
        if  ((!((*p_69).xr_0 == IL64(1)))) {
          goto XC2QXB4Qcl_5;}
        ;
        XC2QXB4Qcz_6: ;
        if  ((!(IL64(8) <= (*p_69).n_0))) {
          goto XC2QXB4Qcl_5;}
        ;
        XC2QXB4Qct_3: ;
        {
          sumsTogether_0_Ide058m_proukbwr2((&(*p_69)), t_39, x_115, y_69, z_70, none_66);}
        goto XC2QXB4Qce_4;
        XC2QXB4Qcl_5: ;
        {
          if  (m_9 == IL64(1)) {
            goto XC2QXB4Qct_9;}
          ;
          XC2QXB4Qcz_12: ;
          if  ((!NIM_TRUE)) {
            goto XC2QXB4Qcl_11;}
          ;
          XC2QXB4Qcz_14: ;
          if  ((!few_7)) {
            goto XC2QXB4Qcl_11;}
          ;
          XC2QXB4Qcz_13: ;
          if  ((!((*p_69).xc_0 == IL64(1)))) {
            goto XC2QXB4Qcl_11;}
          ;
          XC2QXB4Qct_9: ;
          {
            sumsOfRows_0_I7scvue_proukbwr2((&(*p_69)), t_39, x_115, y_69, z_70, none_66);}
          goto XC2QXB4Qce_10;
          XC2QXB4Qcl_11: ;
          {
            if  ((!NIM_TRUE)) {
              goto XC2QXB4Qcl_17;}
            ;
            XC2QXB4Qcz_20: ;
            if  ((!few_7)) {
              goto XC2QXB4Qcl_17;}
            ;
            XC2QXB4Qcz_19: ;
            if  ((!((*p_69).xr_0 == IL64(1)))) {
              goto XC2QXB4Qcl_17;}
            ;
            XC2QXB4Qcz_18: ;
            if  ((!(IL64(8) <= (*p_69).n_0))) {
              goto XC2QXB4Qcl_17;}
            ;
            XC2QXB4Qct_15: ;
            {
              turned_0_I3amp8q_proukbwr2((&(*p_69)), t_39, x_115, y_69, z_70, none_66);}
            goto XC2QXB4Qce_16;
            XC2QXB4Qcl_17: ;
            {
              rowsTogether_0_It41rc91_proukbwr2((&(*p_69)), t_39, ((NI64)(((NI64)(t_39 * (*p_69).n_0)) * m_9)), x_115, y_69, z_70, none_66);}
            XC2QXB4Qce_16: ;}
          XC2QXB4Qce_10: ;}
        XC2QXB4Qce_4: ;
        t_39 = ((NI64)(t_39 + IL64(1)));}
      X60Qx_64 = len_3_I12oavy1_alg6wab0a((*p_69).xs_0);
      if (!(t_39 < X60Qx_64)) break;}}
  ;
  XC2QXB4Qlx_1: ;}
void rowsMultiplied_0_Iwj6x1s_proukbwr2(MatPlan_0_proukbwr2* p_74, NU64* x_122, NU64* y_74, NU64* z_75, NU64 none_71){
  NI64 m_10 = (*p_74).m_0;
  NB8 X60Qx_65;
  if  (m_10 <= ((NI64)IL64(6))) {
    {
      X60Qx_65 = (((NI64)IL64(4)) <= (*p_74).n_0);}}
  else {
    {
      X60Qx_65 = NIM_FALSE;}}
  ;
  NB8 few_8 = X60Qx_65;
  NI64 t_44 = IL64(0);
  NI64 X60Qx_66 = len_3_I12oavy1_alg6wab0a((*p_74).xs_0);
  if  (t_44 < X60Qx_66) {
    while  (NIM_TRUE) {
      {
        if  ((!NIM_TRUE)) {
          goto XC2QXB4Qcl_5;}
        ;
        XC2QXB4Qcz_8: ;
        if  ((!(m_10 == IL64(1)))) {
          goto XC2QXB4Qcl_5;}
        ;
        XC2QXB4Qcz_7: ;
        if  ((!((*p_74).xr_0 == IL64(1)))) {
          goto XC2QXB4Qcl_5;}
        ;
        XC2QXB4Qcz_6: ;
        if  ((!(IL64(8) <= (*p_74).n_0))) {
          goto XC2QXB4Qcl_5;}
        ;
        XC2QXB4Qct_3: ;
        {
          sumsTogether_0_Idmzal51_proukbwr2((&(*p_74)), t_44, x_122, y_74, z_75, none_71);}
        goto XC2QXB4Qce_4;
        XC2QXB4Qcl_5: ;
        {
          if  (m_10 == IL64(1)) {
            goto XC2QXB4Qct_9;}
          ;
          XC2QXB4Qcz_12: ;
          if  ((!NIM_TRUE)) {
            goto XC2QXB4Qcl_11;}
          ;
          XC2QXB4Qcz_14: ;
          if  ((!few_8)) {
            goto XC2QXB4Qcl_11;}
          ;
          XC2QXB4Qcz_13: ;
          if  ((!((*p_74).xc_0 == IL64(1)))) {
            goto XC2QXB4Qcl_11;}
          ;
          XC2QXB4Qct_9: ;
          {
            sumsOfRows_0_Ioj7hg9_proukbwr2((&(*p_74)), t_44, x_122, y_74, z_75, none_71);}
          goto XC2QXB4Qce_10;
          XC2QXB4Qcl_11: ;
          {
            if  ((!NIM_TRUE)) {
              goto XC2QXB4Qcl_17;}
            ;
            XC2QXB4Qcz_20: ;
            if  ((!few_8)) {
              goto XC2QXB4Qcl_17;}
            ;
            XC2QXB4Qcz_19: ;
            if  ((!((*p_74).xr_0 == IL64(1)))) {
              goto XC2QXB4Qcl_17;}
            ;
            XC2QXB4Qcz_18: ;
            if  ((!(IL64(8) <= (*p_74).n_0))) {
              goto XC2QXB4Qcl_17;}
            ;
            XC2QXB4Qct_15: ;
            {
              turned_0_I80wcv31_proukbwr2((&(*p_74)), t_44, x_122, y_74, z_75, none_71);}
            goto XC2QXB4Qce_16;
            XC2QXB4Qcl_17: ;
            {
              rowsTogether_0_Il8yvpe_proukbwr2((&(*p_74)), t_44, ((NI64)(((NI64)(t_44 * (*p_74).n_0)) * m_10)), x_122, y_74, z_75, none_71);}
            XC2QXB4Qce_16: ;}
          XC2QXB4Qce_10: ;}
        XC2QXB4Qce_4: ;
        t_44 = ((NI64)(t_44 + IL64(1)));}
      X60Qx_66 = len_3_I12oavy1_alg6wab0a((*p_74).xs_0);
      if (!(t_44 < X60Qx_66)) break;}}
  ;
  XC2QXB4Qlx_1: ;}
void rowsMultiplied_0_I1fcn8d1_proukbwr2(MatPlan_0_proukbwr2* p_79, NF32* x_127, NF32* y_79, NF32* z_80, NF32 none_76){
  NI64 m_11 = (*p_79).m_0;
  NB8 X60Qx_67;
  if  (m_11 <= ((NI64)IL64(6))) {
    {
      X60Qx_67 = (((NI64)IL64(4)) <= (*p_79).n_0);}}
  else {
    {
      X60Qx_67 = NIM_FALSE;}}
  ;
  NB8 few_9 = X60Qx_67;
  NI64 t_49 = IL64(0);
  NI64 X60Qx_68 = len_3_I12oavy1_alg6wab0a((*p_79).xs_0);
  if  (t_49 < X60Qx_68) {
    while  (NIM_TRUE) {
      {
        if  ((!NIM_TRUE)) {
          goto XC2QXB4Qcl_5;}
        ;
        XC2QXB4Qcz_8: ;
        if  ((!(m_11 == IL64(1)))) {
          goto XC2QXB4Qcl_5;}
        ;
        XC2QXB4Qcz_7: ;
        if  ((!((*p_79).xr_0 == IL64(1)))) {
          goto XC2QXB4Qcl_5;}
        ;
        XC2QXB4Qcz_6: ;
        if  ((!(IL64(8) <= (*p_79).n_0))) {
          goto XC2QXB4Qcl_5;}
        ;
        XC2QXB4Qct_3: ;
        {
          sumsTogether_0_Icy23wp_proukbwr2((&(*p_79)), t_49, x_127, y_79, z_80, none_76);}
        goto XC2QXB4Qce_4;
        XC2QXB4Qcl_5: ;
        {
          if  (m_11 == IL64(1)) {
            goto XC2QXB4Qct_9;}
          ;
          XC2QXB4Qcz_12: ;
          if  ((!NIM_TRUE)) {
            goto XC2QXB4Qcl_11;}
          ;
          XC2QXB4Qcz_14: ;
          if  ((!few_9)) {
            goto XC2QXB4Qcl_11;}
          ;
          XC2QXB4Qcz_13: ;
          if  ((!((*p_79).xc_0 == IL64(1)))) {
            goto XC2QXB4Qcl_11;}
          ;
          XC2QXB4Qct_9: ;
          {
            sumsOfRows_0_Iap6yf51_proukbwr2((&(*p_79)), t_49, x_127, y_79, z_80, none_76);}
          goto XC2QXB4Qce_10;
          XC2QXB4Qcl_11: ;
          {
            if  ((!NIM_TRUE)) {
              goto XC2QXB4Qcl_17;}
            ;
            XC2QXB4Qcz_20: ;
            if  ((!few_9)) {
              goto XC2QXB4Qcl_17;}
            ;
            XC2QXB4Qcz_19: ;
            if  ((!((*p_79).xr_0 == IL64(1)))) {
              goto XC2QXB4Qcl_17;}
            ;
            XC2QXB4Qcz_18: ;
            if  ((!(IL64(8) <= (*p_79).n_0))) {
              goto XC2QXB4Qcl_17;}
            ;
            XC2QXB4Qct_15: ;
            {
              turned_0_Idp2yxg1_proukbwr2((&(*p_79)), t_49, x_127, y_79, z_80, none_76);}
            goto XC2QXB4Qce_16;
            XC2QXB4Qcl_17: ;
            {
              rowsTogether_0_I9tnggm_proukbwr2((&(*p_79)), t_49, ((NI64)(((NI64)(t_49 * (*p_79).n_0)) * m_11)), x_127, y_79, z_80, none_76);}
            XC2QXB4Qce_16: ;}
          XC2QXB4Qce_10: ;}
        XC2QXB4Qce_4: ;
        t_49 = ((NI64)(t_49 + IL64(1)));}
      X60Qx_68 = len_3_I12oavy1_alg6wab0a((*p_79).xs_0);
      if (!(t_49 < X60Qx_68)) break;}}
  ;
  XC2QXB4Qlx_1: ;}
void rowsMultiplied_0_Ipcecl21_proukbwr2(MatPlan_0_proukbwr2* p_84, NF64* x_132, NF64* y_84, NF64* z_85, NF64 none_81){
  NI64 m_12 = (*p_84).m_0;
  NB8 X60Qx_69;
  if  (m_12 <= ((NI64)IL64(6))) {
    {
      X60Qx_69 = (((NI64)IL64(4)) <= (*p_84).n_0);}}
  else {
    {
      X60Qx_69 = NIM_FALSE;}}
  ;
  NB8 few_10 = X60Qx_69;
  NI64 t_54 = IL64(0);
  NI64 X60Qx_70 = len_3_I12oavy1_alg6wab0a((*p_84).xs_0);
  if  (t_54 < X60Qx_70) {
    while  (NIM_TRUE) {
      {
        if  ((!NIM_TRUE)) {
          goto XC2QXB4Qcl_5;}
        ;
        XC2QXB4Qcz_8: ;
        if  ((!(m_12 == IL64(1)))) {
          goto XC2QXB4Qcl_5;}
        ;
        XC2QXB4Qcz_7: ;
        if  ((!((*p_84).xr_0 == IL64(1)))) {
          goto XC2QXB4Qcl_5;}
        ;
        XC2QXB4Qcz_6: ;
        if  ((!(IL64(8) <= (*p_84).n_0))) {
          goto XC2QXB4Qcl_5;}
        ;
        XC2QXB4Qct_3: ;
        {
          sumsTogether_0_Ird48dj_proukbwr2((&(*p_84)), t_54, x_132, y_84, z_85, none_81);}
        goto XC2QXB4Qce_4;
        XC2QXB4Qcl_5: ;
        {
          if  (m_12 == IL64(1)) {
            goto XC2QXB4Qct_9;}
          ;
          XC2QXB4Qcz_12: ;
          if  ((!NIM_TRUE)) {
            goto XC2QXB4Qcl_11;}
          ;
          XC2QXB4Qcz_14: ;
          if  ((!few_10)) {
            goto XC2QXB4Qcl_11;}
          ;
          XC2QXB4Qcz_13: ;
          if  ((!((*p_84).xc_0 == IL64(1)))) {
            goto XC2QXB4Qcl_11;}
          ;
          XC2QXB4Qct_9: ;
          {
            sumsOfRows_0_I3gn0mi1_proukbwr2((&(*p_84)), t_54, x_132, y_84, z_85, none_81);}
          goto XC2QXB4Qce_10;
          XC2QXB4Qcl_11: ;
          {
            if  ((!NIM_TRUE)) {
              goto XC2QXB4Qcl_17;}
            ;
            XC2QXB4Qcz_20: ;
            if  ((!few_10)) {
              goto XC2QXB4Qcl_17;}
            ;
            XC2QXB4Qcz_19: ;
            if  ((!((*p_84).xr_0 == IL64(1)))) {
              goto XC2QXB4Qcl_17;}
            ;
            XC2QXB4Qcz_18: ;
            if  ((!(IL64(8) <= (*p_84).n_0))) {
              goto XC2QXB4Qcl_17;}
            ;
            XC2QXB4Qct_15: ;
            {
              turned_0_I00gkhr1_proukbwr2((&(*p_84)), t_54, x_132, y_84, z_85, none_81);}
            goto XC2QXB4Qce_16;
            XC2QXB4Qcl_17: ;
            {
              rowsTogether_0_Ilemr7c_proukbwr2((&(*p_84)), t_54, ((NI64)(((NI64)(t_54 * (*p_84).n_0)) * m_12)), x_132, y_84, z_85, none_81);}
            XC2QXB4Qce_16: ;}
          XC2QXB4Qce_10: ;}
        XC2QXB4Qce_4: ;
        t_54 = ((NI64)(t_54 + IL64(1)));}
      X60Qx_70 = len_3_I12oavy1_alg6wab0a((*p_84).xs_0);
      if (!(t_54 < X60Qx_70)) break;}}
  ;
  XC2QXB4Qlx_1: ;}
N_NOINLINE void sumsTogether_0_Iwv933l1_proukbwr2(MatPlan_0_proukbwr2* p_89, NI64 t_59, NI8* x_137, NI8* y_89, NI8* z_90, NI8 none_86){
  NI64 start_2 = IL64(0);
  if  (start_2 < (*p_89).n_0) {
    while  (NIM_TRUE) {
      {
        NI64 many_1 = min_3_sysvq0asl(((NI64)IL64(1024)), ((NI64)((*p_89).n_0 - start_2)));
        NI64 at_23 = ((NI64)(((NI64)(t_59 * (*p_89).n_0)) + start_2));
        NI64 c_8 = IL64(0);
        if  (c_8 < many_1) {
          while  (NIM_TRUE) {
            {
              z_90[((NI64)(at_23 + c_8))] = none_86;
              c_8 = ((NI64)(c_8 + IL64(1)));}
            if (!(c_8 < many_1)) break;}}
        ;
        XC2QXB4Qlx_3: ;
        NI64* X60Qx_71 = getQ_8_Ii9b88k_ans73xenm((&(*p_89).xs_0), t_59);
        NI64 i_12 = ((NI64)((*X60Qx_71) + start_2));
        NI64* X60Qx_72 = getQ_8_Ii9b88k_ans73xenm((&(*p_89).ys_0), t_59);
        NI64 j_10 = (*X60Qx_72);
        NI64 k_7 = IL64(0);
        if  (((NI64)(k_7 + IL64(4))) <= (*p_89).k_0) {
          while  (NIM_TRUE) {
            {
              NI8 y0_2 = y_89[j_10];
              NI8 y1_1 = y_89[((NI64)(j_10 + (*p_89).yr_0))];
              NI8 y2_1 = y_89[((NI64)(j_10 + ((NI64)(IL64(2) * (*p_89).yr_0))))];
              NI8 y3_1 = y_89[((NI64)(j_10 + ((NI64)(IL64(3) * (*p_89).yr_0))))];
              NI64 i1_1 = ((NI64)(i_12 + (*p_89).xc_0));
              NI64 i2_1 = ((NI64)(i1_1 + (*p_89).xc_0));
              NI64 i3_1 = ((NI64)(i2_1 + (*p_89).xc_0));
              c_8 = IL64(0);
              if  (c_8 < many_1) {
                while  (NIM_TRUE) {
                  {
                    NI8 v_7 = z_90[((NI64)(at_23 + c_8))];
                    NI8 X60Qx_73 = plain_3_plaeghy0s(IL64(2), x_137[((NI64)(i_12 + c_8))], y0_2);
                    v_7 = plain_3_plaeghy0s(IL64(0), v_7, X60Qx_73);
                    NI8 X60Qx_74 = plain_3_plaeghy0s(IL64(2), x_137[((NI64)(i1_1 + c_8))], y1_1);
                    v_7 = plain_3_plaeghy0s(IL64(0), v_7, X60Qx_74);
                    NI8 X60Qx_75 = plain_3_plaeghy0s(IL64(2), x_137[((NI64)(i2_1 + c_8))], y2_1);
                    v_7 = plain_3_plaeghy0s(IL64(0), v_7, X60Qx_75);
                    NI8 X60Qx_76 = plain_3_plaeghy0s(IL64(2), x_137[((NI64)(i3_1 + c_8))], y3_1);
                    v_7 = plain_3_plaeghy0s(IL64(0), v_7, X60Qx_76);
                    z_90[((NI64)(at_23 + c_8))] = v_7;
                    c_8 = ((NI64)(c_8 + IL64(1)));}
                  if (!(c_8 < many_1)) break;}}
              ;
              XC2QXB4Qlx_7: ;
              i_12 = ((NI64)(i3_1 + (*p_89).xc_0));
              j_10 = ((NI64)(j_10 + ((NI64)(IL64(4) * (*p_89).yr_0))));
              k_7 = ((NI64)(k_7 + IL64(4)));}
            if (!(((NI64)(k_7 + IL64(4))) <= (*p_89).k_0)) break;}}
        ;
        XC2QXB4Qlx_5: ;
        if  (k_7 < (*p_89).k_0) {
          while  (NIM_TRUE) {
            {
              NI8 y0_3 = y_89[j_10];
              c_8 = IL64(0);
              if  (c_8 < many_1) {
                while  (NIM_TRUE) {
                  {
                    NI8 X60Qx_77 = plain_3_plaeghy0s(IL64(2), x_137[((NI64)(i_12 + c_8))], y0_3);
                    NI8 X60Qx_78 = plain_3_plaeghy0s(IL64(0), z_90[((NI64)(at_23 + c_8))], X60Qx_77);
                    z_90[((NI64)(at_23 + c_8))] = X60Qx_78;
                    c_8 = ((NI64)(c_8 + IL64(1)));}
                  if (!(c_8 < many_1)) break;}}
              ;
              XC2QXB4Qlx_11: ;
              i_12 = ((NI64)(i_12 + (*p_89).xc_0));
              j_10 = ((NI64)(j_10 + (*p_89).yr_0));
              k_7 = ((NI64)(k_7 + IL64(1)));}
            if (!(k_7 < (*p_89).k_0)) break;}}
        ;
        XC2QXB4Qlx_9: ;
        start_2 = ((NI64)(start_2 + many_1));}
      if (!(start_2 < (*p_89).n_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;}
N_NOINLINE void sumsOfRows_0_Ijb76yv_proukbwr2(MatPlan_0_proukbwr2* p_90, NI64 t_60, NI8* x_138, NI8* y_90, NI8* z_91, NI8 none_87){
  NI64 m_13 = (*p_90).m_0;
  NI64 r_7 = IL64(0);
  if  (r_7 < (*p_90).n_0) {
    while  (NIM_TRUE) {
      {
        NI64 X60Qx_79;
        if  (NIM_TRUE) {
          {
            X60Qx_79 = ((NI64)((*p_90).n_0 - r_7));}}
        else {
          {
            X60Qx_79 = IL64(1);}}
        ;
        NI64 left_1 = X60Qx_79;
        NI64* X60Qx_80 = getQ_8_Ii9b88k_ans73xenm((&(*p_90).xs_0), t_60);
        NI64 first_1 = ((NI64)((*X60Qx_80) + ((NI64)(r_7 * (*p_90).xr_0))));
        NI64 row_2 = ((NI64)(((NI64)(((NI64)(t_60 * (*p_90).n_0)) + r_7)) * m_13));
        NI64 c_9 = IL64(0);
        if  (IL64(5) <= left_1) {
          {
            NI64 d1_2 = (*p_90).xr_0;
            NI64 d2_2 = ((NI64)(IL64(2) * (*p_90).xr_0));
            NI64 d3_2 = ((NI64)(IL64(3) * (*p_90).xr_0));
            NI64 d4_1 = ((NI64)(IL64(4) * (*p_90).xr_0));
            NI64 X60Qx_81;
            if  (IL64(5) < left_1) {
              {
                X60Qx_81 = ((NI64)(IL64(5) * (*p_90).xr_0));}}
            else {
              {
                X60Qx_81 = IL64(0);}}
            ;
            NI64 d5_1 = X60Qx_81;
            NI64 X60Qx_82;
            if  (IL64(6) < left_1) {
              {
                X60Qx_82 = ((NI64)(IL64(6) * (*p_90).xr_0));}}
            else {
              {
                X60Qx_82 = IL64(0);}}
            ;
            NI64 d6_1 = X60Qx_82;
            NI64 X60Qx_83;
            if  (IL64(7) < left_1) {
              {
                X60Qx_83 = ((NI64)(IL64(7) * (*p_90).xr_0));}}
            else {
              {
                X60Qx_83 = IL64(0);}}
            ;
            NI64 d7_1 = X60Qx_83;
            if  (c_9 < m_13) {
              while  (NIM_TRUE) {
                {
                  NI64 i_13 = first_1;
                  NI64* X60Qx_84 = getQ_8_Ii9b88k_ans73xenm((&(*p_90).ys_0), t_60);
                  NI64 j_11 = ((NI64)((*X60Qx_84) + ((NI64)(c_9 * (*p_90).yc_0))));
                  NI8 s0_4 = none_87;
                  NI8 s1_3 = none_87;
                  NI8 s2_2 = none_87;
                  NI8 s3_2 = none_87;
                  NI8 s4_1 = none_87;
                  NI8 s5_1 = none_87;
                  NI8 s6_1 = none_87;
                  NI8 s7_1 = none_87;
                  NI64 k_8 = IL64(0);
                  if  (k_8 < (*p_90).k_0) {
                    while  (NIM_TRUE) {
                      {
                        NI8 v_8 = y_90[j_11];
                        NI8 X60Qx_85 = plain_3_plaeghy0s(IL64(2), x_138[i_13], v_8);
                        s0_4 = plain_3_plaeghy0s(IL64(0), s0_4, X60Qx_85);
                        NI8 X60Qx_86 = plain_3_plaeghy0s(IL64(2), x_138[((NI64)(i_13 + d1_2))], v_8);
                        s1_3 = plain_3_plaeghy0s(IL64(0), s1_3, X60Qx_86);
                        NI8 X60Qx_87 = plain_3_plaeghy0s(IL64(2), x_138[((NI64)(i_13 + d2_2))], v_8);
                        s2_2 = plain_3_plaeghy0s(IL64(0), s2_2, X60Qx_87);
                        NI8 X60Qx_88 = plain_3_plaeghy0s(IL64(2), x_138[((NI64)(i_13 + d3_2))], v_8);
                        s3_2 = plain_3_plaeghy0s(IL64(0), s3_2, X60Qx_88);
                        NI8 X60Qx_89 = plain_3_plaeghy0s(IL64(2), x_138[((NI64)(i_13 + d4_1))], v_8);
                        s4_1 = plain_3_plaeghy0s(IL64(0), s4_1, X60Qx_89);
                        NI8 X60Qx_90 = plain_3_plaeghy0s(IL64(2), x_138[((NI64)(i_13 + d5_1))], v_8);
                        s5_1 = plain_3_plaeghy0s(IL64(0), s5_1, X60Qx_90);
                        NI8 X60Qx_91 = plain_3_plaeghy0s(IL64(2), x_138[((NI64)(i_13 + d6_1))], v_8);
                        s6_1 = plain_3_plaeghy0s(IL64(0), s6_1, X60Qx_91);
                        NI8 X60Qx_92 = plain_3_plaeghy0s(IL64(2), x_138[((NI64)(i_13 + d7_1))], v_8);
                        s7_1 = plain_3_plaeghy0s(IL64(0), s7_1, X60Qx_92);
                        i_13 = ((NI64)(i_13 + (*p_90).xc_0));
                        j_11 = ((NI64)(j_11 + (*p_90).yr_0));
                        k_8 = ((NI64)(k_8 + IL64(1)));}
                      if (!(k_8 < (*p_90).k_0)) break;}}
                  ;
                  XC2QXB4Qlx_5: ;
                  z_91[((NI64)(row_2 + c_9))] = s0_4;
                  z_91[((NI64)(((NI64)(row_2 + m_13)) + c_9))] = s1_3;
                  z_91[((NI64)(((NI64)(row_2 + ((NI64)(IL64(2) * m_13)))) + c_9))] = s2_2;
                  z_91[((NI64)(((NI64)(row_2 + ((NI64)(IL64(3) * m_13)))) + c_9))] = s3_2;
                  z_91[((NI64)(((NI64)(row_2 + ((NI64)(IL64(4) * m_13)))) + c_9))] = s4_1;
                  if  (IL64(5) < left_1) {
                    {
                      z_91[((NI64)(((NI64)(row_2 + ((NI64)(IL64(5) * m_13)))) + c_9))] = s5_1;}}
                  ;
                  if  (IL64(6) < left_1) {
                    {
                      z_91[((NI64)(((NI64)(row_2 + ((NI64)(IL64(6) * m_13)))) + c_9))] = s6_1;}}
                  ;
                  if  (IL64(7) < left_1) {
                    {
                      z_91[((NI64)(((NI64)(row_2 + ((NI64)(IL64(7) * m_13)))) + c_9))] = s7_1;}}
                  ;
                  c_9 = ((NI64)(c_9 + IL64(1)));}
                if (!(c_9 < m_13)) break;}}
            ;
            XC2QXB4Qlx_3: ;
            r_7 = ((NI64)(r_7 + IL64(8)));}}
        else {
          {
            if  (IL64(3) <= left_1) {
              {
                NI64 d1_3 = (*p_90).xr_0;
                NI64 d2_3 = ((NI64)(IL64(2) * (*p_90).xr_0));
                NI64 X60Qx_93;
                if  (IL64(3) < left_1) {
                  {
                    X60Qx_93 = ((NI64)(IL64(3) * (*p_90).xr_0));}}
                else {
                  {
                    X60Qx_93 = IL64(0);}}
                ;
                NI64 d3_3 = X60Qx_93;
                if  (c_9 < m_13) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_14 = first_1;
                      NI64* X60Qx_94 = getQ_8_Ii9b88k_ans73xenm((&(*p_90).ys_0), t_60);
                      NI64 j_12 = ((NI64)((*X60Qx_94) + ((NI64)(c_9 * (*p_90).yc_0))));
                      NI8 s0_5 = none_87;
                      NI8 s1_4 = none_87;
                      NI8 s2_3 = none_87;
                      NI8 s3_3 = none_87;
                      NI64 k_9 = IL64(0);
                      if  (k_9 < (*p_90).k_0) {
                        while  (NIM_TRUE) {
                          {
                            NI8 v_9 = y_90[j_12];
                            NI8 X60Qx_95 = plain_3_plaeghy0s(IL64(2), x_138[i_14], v_9);
                            s0_5 = plain_3_plaeghy0s(IL64(0), s0_5, X60Qx_95);
                            NI8 X60Qx_96 = plain_3_plaeghy0s(IL64(2), x_138[((NI64)(i_14 + d1_3))], v_9);
                            s1_4 = plain_3_plaeghy0s(IL64(0), s1_4, X60Qx_96);
                            NI8 X60Qx_97 = plain_3_plaeghy0s(IL64(2), x_138[((NI64)(i_14 + d2_3))], v_9);
                            s2_3 = plain_3_plaeghy0s(IL64(0), s2_3, X60Qx_97);
                            NI8 X60Qx_98 = plain_3_plaeghy0s(IL64(2), x_138[((NI64)(i_14 + d3_3))], v_9);
                            s3_3 = plain_3_plaeghy0s(IL64(0), s3_3, X60Qx_98);
                            i_14 = ((NI64)(i_14 + (*p_90).xc_0));
                            j_12 = ((NI64)(j_12 + (*p_90).yr_0));
                            k_9 = ((NI64)(k_9 + IL64(1)));}
                          if (!(k_9 < (*p_90).k_0)) break;}}
                      ;
                      XC2QXB4Qlx_9: ;
                      z_91[((NI64)(row_2 + c_9))] = s0_5;
                      z_91[((NI64)(((NI64)(row_2 + m_13)) + c_9))] = s1_4;
                      z_91[((NI64)(((NI64)(row_2 + ((NI64)(IL64(2) * m_13)))) + c_9))] = s2_3;
                      if  (IL64(3) < left_1) {
                        {
                          z_91[((NI64)(((NI64)(row_2 + ((NI64)(IL64(3) * m_13)))) + c_9))] = s3_3;}}
                      ;
                      c_9 = ((NI64)(c_9 + IL64(1)));}
                    if (!(c_9 < m_13)) break;}}
                ;
                XC2QXB4Qlx_7: ;
                r_7 = ((NI64)(r_7 + IL64(4)));}}
            else {
              {
                if  (left_1 == IL64(2)) {
                  {
                    if  (c_9 < m_13) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_15 = first_1;
                          NI64* X60Qx_99 = getQ_8_Ii9b88k_ans73xenm((&(*p_90).ys_0), t_60);
                          NI64 j_13 = ((NI64)((*X60Qx_99) + ((NI64)(c_9 * (*p_90).yc_0))));
                          NI8 s0_6 = none_87;
                          NI8 s1_5 = none_87;
                          NI64 k_10 = IL64(0);
                          if  (k_10 < (*p_90).k_0) {
                            while  (NIM_TRUE) {
                              {
                                NI8 v_10 = y_90[j_13];
                                NI8 X60Qx_100 = plain_3_plaeghy0s(IL64(2), x_138[i_15], v_10);
                                s0_6 = plain_3_plaeghy0s(IL64(0), s0_6, X60Qx_100);
                                NI8 X60Qx_101 = plain_3_plaeghy0s(IL64(2), x_138[((NI64)(i_15 + (*p_90).xr_0))], v_10);
                                s1_5 = plain_3_plaeghy0s(IL64(0), s1_5, X60Qx_101);
                                i_15 = ((NI64)(i_15 + (*p_90).xc_0));
                                j_13 = ((NI64)(j_13 + (*p_90).yr_0));
                                k_10 = ((NI64)(k_10 + IL64(1)));}
                              if (!(k_10 < (*p_90).k_0)) break;}}
                          ;
                          XC2QXB4Qlx_13: ;
                          z_91[((NI64)(row_2 + c_9))] = s0_6;
                          z_91[((NI64)(((NI64)(row_2 + m_13)) + c_9))] = s1_5;
                          c_9 = ((NI64)(c_9 + IL64(1)));}
                        if (!(c_9 < m_13)) break;}}
                    ;
                    XC2QXB4Qlx_11: ;
                    r_7 = ((NI64)(r_7 + IL64(2)));}}
                else {
                  {
                    if  (c_9 < m_13) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_16 = first_1;
                          NI64* X60Qx_102 = getQ_8_Ii9b88k_ans73xenm((&(*p_90).ys_0), t_60);
                          NI64 j_14 = ((NI64)((*X60Qx_102) + ((NI64)(c_9 * (*p_90).yc_0))));
                          NI8 s0_7 = none_87;
                          NI64 k_11 = IL64(0);
                          if  (k_11 < (*p_90).k_0) {
                            while  (NIM_TRUE) {
                              {
                                NI8 X60Qx_103 = plain_3_plaeghy0s(IL64(2), x_138[i_16], y_90[j_14]);
                                s0_7 = plain_3_plaeghy0s(IL64(0), s0_7, X60Qx_103);
                                i_16 = ((NI64)(i_16 + (*p_90).xc_0));
                                j_14 = ((NI64)(j_14 + (*p_90).yr_0));
                                k_11 = ((NI64)(k_11 + IL64(1)));}
                              if (!(k_11 < (*p_90).k_0)) break;}}
                          ;
                          XC2QXB4Qlx_17: ;
                          z_91[((NI64)(row_2 + c_9))] = s0_7;
                          c_9 = ((NI64)(c_9 + IL64(1)));}
                        if (!(c_9 < m_13)) break;}}
                    ;
                    XC2QXB4Qlx_15: ;
                    r_7 = ((NI64)(r_7 + IL64(1)));}}
                ;}}
            ;}}
        ;}
      if (!(r_7 < (*p_90).n_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;}
void turned_0_I20capm1_proukbwr2(MatPlan_0_proukbwr2* p_91, NI64 t_61, NI8* x_139, NI8* y_91, NI8* z_92, NI8 none_88){
  NI64* X60Qx_104 = getQ_8_Ii9b88k_ans73xenm((&(*p_91).ys_0), t_61);
  seq_0_Iotb7mc_alg6wab0a X60Qx_105 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
    .a = {
      (*X60Qx_104)}}
  );
  NI64* X60Qx_106 = getQ_8_Ii9b88k_ans73xenm((&(*p_91).xs_0), t_61);
  seq_0_Iotb7mc_alg6wab0a X60Qx_107 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
    .a = {
      (*X60Qx_106)}}
  );
  seq_0_Iotb7mc_alg6wab0a X60Qtmp_0 = X60Qx_105;
  seq_0_Iotb7mc_alg6wab0a X60Qtmp_1 = X60Qx_107;
  MatPlan_0_proukbwr2 q_1 = (MatPlan_0_proukbwr2){
    .xs_0 = X60Qtmp_0, .ys_0 = X60Qtmp_1, .n_0 = (*p_91).m_0, .k_0 = (*p_91).k_0, .m_0 = (*p_91).n_0, .xr_0 = (*p_91).yc_0, .xc_0 = (*p_91).yr_0, .yr_0 = (*p_91).xc_0, .yc_0 = (*p_91).xr_0}
  ;
  seq_0_Itcb5t6_proukbwr2 held_1 = unwritten_0_Ii1a03v1_proukbwr2(((NI64)((*p_91).n_0 * (*p_91).m_0)), NIM_FALSE);
  NI8* w_1 = rowToWrite_0_In7tsul_proukbwr2((&held_1));
  rowsTogether_0_Itnw1qd1_proukbwr2((&q_1), IL64(0), IL64(0), y_91, x_139, w_1, none_88);
  NI64 base_12 = ((NI64)(((NI64)(t_61 * (*p_91).n_0)) * (*p_91).m_0));
  NI64 r_8 = IL64(0);
  if  (r_8 < (*p_91).n_0) {
    while  (NIM_TRUE) {
      {
        NI64 c_10 = IL64(0);
        if  (c_10 < (*p_91).m_0) {
          while  (NIM_TRUE) {
            {
              z_92[((NI64)(((NI64)(base_12 + ((NI64)(r_8 * (*p_91).m_0)))) + c_10))] = w_1[((NI64)(((NI64)(c_10 * (*p_91).n_0)) + r_8))];
              c_10 = ((NI64)(c_10 + IL64(1)));}
            if (!(c_10 < (*p_91).m_0)) break;}}
        ;
        XC2QXB4Qlx_3: ;
        r_8 = ((NI64)(r_8 + IL64(1)));}
      if (!(r_8 < (*p_91).n_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  eQdestroy_1_I11e604_proukbwr2(held_1);
  eQdestroyQ_SX4datX50lanX2e0X2eproukbwr2_0_proukbwr2((&q_1));}
N_NOINLINE void rowsTogether_0_Itnw1qd1_proukbwr2(MatPlan_0_proukbwr2* p_92, NI64 t_62, NI64 base_13, NI8* x_140, NI8* y_92, NI8* z_93, NI8 none_89){
  NI64 m_14 = (*p_92).m_0;
  NI64 c_11 = IL64(0);
  if  (c_11 < ((NI64)((*p_92).n_0 * m_14))) {
    while  (NIM_TRUE) {
      {
        z_93[((NI64)(base_13 + c_11))] = none_89;
        c_11 = ((NI64)(c_11 + IL64(1)));}
      if (!(c_11 < ((NI64)((*p_92).n_0 * m_14)))) break;}}
  ;
  XC2QXB4Qlx_1: ;
  NI64 start_3 = IL64(0);
  if  (start_3 < (*p_92).k_0) {
    while  (NIM_TRUE) {
      {
        NI64 stop_1 = min_3_sysvq0asl(((NI64)(start_3 + ((NI64)IL64(64)))), (*p_92).k_0);
        NI64 r_9 = IL64(0);
        if  (r_9 < (*p_92).n_0) {
          while  (NIM_TRUE) {
            {
              NI64 row_3 = ((NI64)(base_13 + ((NI64)(r_9 * m_14))));
              NI64* X60Qx_108 = getQ_8_Ii9b88k_ans73xenm((&(*p_92).xs_0), t_62);
              NI64 i_17 = ((NI64)(((NI64)((*X60Qx_108) + ((NI64)(r_9 * (*p_92).xr_0)))) + ((NI64)(start_3 * (*p_92).xc_0))));
              NI64* X60Qx_109 = getQ_8_Ii9b88k_ans73xenm((&(*p_92).ys_0), t_62);
              NI64 j_15 = ((NI64)((*X60Qx_109) + ((NI64)(start_3 * (*p_92).yr_0))));
              NI64 k_12 = start_3;
              if  (((NI64)(k_12 + IL64(4))) <= stop_1) {
                while  (NIM_TRUE) {
                  {
                    NI8 x0_2 = x_140[i_17];
                    NI8 x1_1 = x_140[((NI64)(i_17 + (*p_92).xc_0))];
                    NI8 x2_1 = x_140[((NI64)(i_17 + ((NI64)(IL64(2) * (*p_92).xc_0))))];
                    NI8 x3_1 = x_140[((NI64)(i_17 + ((NI64)(IL64(3) * (*p_92).xc_0))))];
                    NI64 j1_1 = ((NI64)(j_15 + (*p_92).yr_0));
                    NI64 j2_1 = ((NI64)(j1_1 + (*p_92).yr_0));
                    NI64 j3_1 = ((NI64)(j2_1 + (*p_92).yr_0));
                    c_11 = IL64(0);
                    if  (c_11 < m_14) {
                      while  (NIM_TRUE) {
                        {
                          NI8 v_11 = z_93[((NI64)(row_3 + c_11))];
                          NI8 X60Qx_110 = plain_3_plaeghy0s(IL64(2), x0_2, y_92[((NI64)(j_15 + c_11))]);
                          v_11 = plain_3_plaeghy0s(IL64(0), v_11, X60Qx_110);
                          NI8 X60Qx_111 = plain_3_plaeghy0s(IL64(2), x1_1, y_92[((NI64)(j1_1 + c_11))]);
                          v_11 = plain_3_plaeghy0s(IL64(0), v_11, X60Qx_111);
                          NI8 X60Qx_112 = plain_3_plaeghy0s(IL64(2), x2_1, y_92[((NI64)(j2_1 + c_11))]);
                          v_11 = plain_3_plaeghy0s(IL64(0), v_11, X60Qx_112);
                          NI8 X60Qx_113 = plain_3_plaeghy0s(IL64(2), x3_1, y_92[((NI64)(j3_1 + c_11))]);
                          v_11 = plain_3_plaeghy0s(IL64(0), v_11, X60Qx_113);
                          z_93[((NI64)(row_3 + c_11))] = v_11;
                          c_11 = ((NI64)(c_11 + IL64(1)));}
                        if (!(c_11 < m_14)) break;}}
                    ;
                    XC2QXB4Qlx_9: ;
                    i_17 = ((NI64)(i_17 + ((NI64)(IL64(4) * (*p_92).xc_0))));
                    j_15 = ((NI64)(j3_1 + (*p_92).yr_0));
                    k_12 = ((NI64)(k_12 + IL64(4)));}
                  if (!(((NI64)(k_12 + IL64(4))) <= stop_1)) break;}}
              ;
              XC2QXB4Qlx_7: ;
              if  (k_12 < stop_1) {
                while  (NIM_TRUE) {
                  {
                    NI8 x0_3 = x_140[i_17];
                    c_11 = IL64(0);
                    if  (c_11 < m_14) {
                      while  (NIM_TRUE) {
                        {
                          NI8 X60Qx_114 = plain_3_plaeghy0s(IL64(2), x0_3, y_92[((NI64)(j_15 + c_11))]);
                          NI8 X60Qx_115 = plain_3_plaeghy0s(IL64(0), z_93[((NI64)(row_3 + c_11))], X60Qx_114);
                          z_93[((NI64)(row_3 + c_11))] = X60Qx_115;
                          c_11 = ((NI64)(c_11 + IL64(1)));}
                        if (!(c_11 < m_14)) break;}}
                    ;
                    XC2QXB4Qlx_13: ;
                    i_17 = ((NI64)(i_17 + (*p_92).xc_0));
                    j_15 = ((NI64)(j_15 + (*p_92).yr_0));
                    k_12 = ((NI64)(k_12 + IL64(1)));}
                  if (!(k_12 < stop_1)) break;}}
              ;
              XC2QXB4Qlx_11: ;
              r_9 = ((NI64)(r_9 + IL64(1)));}
            if (!(r_9 < (*p_92).n_0)) break;}}
        ;
        XC2QXB4Qlx_5: ;
        start_3 = stop_1;}
      if (!(start_3 < (*p_92).k_0)) break;}}
  ;
  XC2QXB4Qlx_3: ;}
N_NOINLINE void sumsTogether_0_I33fbri_proukbwr2(MatPlan_0_proukbwr2* p_93, NI64 t_63, NI16* x_141, NI16* y_93, NI16* z_94, NI16 none_90){
  NI64 start_4 = IL64(0);
  if  (start_4 < (*p_93).n_0) {
    while  (NIM_TRUE) {
      {
        NI64 many_2 = min_3_sysvq0asl(((NI64)IL64(1024)), ((NI64)((*p_93).n_0 - start_4)));
        NI64 at_24 = ((NI64)(((NI64)(t_63 * (*p_93).n_0)) + start_4));
        NI64 c_12 = IL64(0);
        if  (c_12 < many_2) {
          while  (NIM_TRUE) {
            {
              z_94[((NI64)(at_24 + c_12))] = none_90;
              c_12 = ((NI64)(c_12 + IL64(1)));}
            if (!(c_12 < many_2)) break;}}
        ;
        XC2QXB4Qlx_3: ;
        NI64* X60Qx_116 = getQ_8_Ii9b88k_ans73xenm((&(*p_93).xs_0), t_63);
        NI64 i_18 = ((NI64)((*X60Qx_116) + start_4));
        NI64* X60Qx_117 = getQ_8_Ii9b88k_ans73xenm((&(*p_93).ys_0), t_63);
        NI64 j_16 = (*X60Qx_117);
        NI64 k_13 = IL64(0);
        if  (((NI64)(k_13 + IL64(4))) <= (*p_93).k_0) {
          while  (NIM_TRUE) {
            {
              NI16 y0_4 = y_93[j_16];
              NI16 y1_2 = y_93[((NI64)(j_16 + (*p_93).yr_0))];
              NI16 y2_2 = y_93[((NI64)(j_16 + ((NI64)(IL64(2) * (*p_93).yr_0))))];
              NI16 y3_2 = y_93[((NI64)(j_16 + ((NI64)(IL64(3) * (*p_93).yr_0))))];
              NI64 i1_2 = ((NI64)(i_18 + (*p_93).xc_0));
              NI64 i2_2 = ((NI64)(i1_2 + (*p_93).xc_0));
              NI64 i3_2 = ((NI64)(i2_2 + (*p_93).xc_0));
              c_12 = IL64(0);
              if  (c_12 < many_2) {
                while  (NIM_TRUE) {
                  {
                    NI16 v_12 = z_94[((NI64)(at_24 + c_12))];
                    NI16 X60Qx_118 = plain_4_plaeghy0s(IL64(2), x_141[((NI64)(i_18 + c_12))], y0_4);
                    v_12 = plain_4_plaeghy0s(IL64(0), v_12, X60Qx_118);
                    NI16 X60Qx_119 = plain_4_plaeghy0s(IL64(2), x_141[((NI64)(i1_2 + c_12))], y1_2);
                    v_12 = plain_4_plaeghy0s(IL64(0), v_12, X60Qx_119);
                    NI16 X60Qx_120 = plain_4_plaeghy0s(IL64(2), x_141[((NI64)(i2_2 + c_12))], y2_2);
                    v_12 = plain_4_plaeghy0s(IL64(0), v_12, X60Qx_120);
                    NI16 X60Qx_121 = plain_4_plaeghy0s(IL64(2), x_141[((NI64)(i3_2 + c_12))], y3_2);
                    v_12 = plain_4_plaeghy0s(IL64(0), v_12, X60Qx_121);
                    z_94[((NI64)(at_24 + c_12))] = v_12;
                    c_12 = ((NI64)(c_12 + IL64(1)));}
                  if (!(c_12 < many_2)) break;}}
              ;
              XC2QXB4Qlx_7: ;
              i_18 = ((NI64)(i3_2 + (*p_93).xc_0));
              j_16 = ((NI64)(j_16 + ((NI64)(IL64(4) * (*p_93).yr_0))));
              k_13 = ((NI64)(k_13 + IL64(4)));}
            if (!(((NI64)(k_13 + IL64(4))) <= (*p_93).k_0)) break;}}
        ;
        XC2QXB4Qlx_5: ;
        if  (k_13 < (*p_93).k_0) {
          while  (NIM_TRUE) {
            {
              NI16 y0_5 = y_93[j_16];
              c_12 = IL64(0);
              if  (c_12 < many_2) {
                while  (NIM_TRUE) {
                  {
                    NI16 X60Qx_122 = plain_4_plaeghy0s(IL64(2), x_141[((NI64)(i_18 + c_12))], y0_5);
                    NI16 X60Qx_123 = plain_4_plaeghy0s(IL64(0), z_94[((NI64)(at_24 + c_12))], X60Qx_122);
                    z_94[((NI64)(at_24 + c_12))] = X60Qx_123;
                    c_12 = ((NI64)(c_12 + IL64(1)));}
                  if (!(c_12 < many_2)) break;}}
              ;
              XC2QXB4Qlx_11: ;
              i_18 = ((NI64)(i_18 + (*p_93).xc_0));
              j_16 = ((NI64)(j_16 + (*p_93).yr_0));
              k_13 = ((NI64)(k_13 + IL64(1)));}
            if (!(k_13 < (*p_93).k_0)) break;}}
        ;
        XC2QXB4Qlx_9: ;
        start_4 = ((NI64)(start_4 + many_2));}
      if (!(start_4 < (*p_93).n_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;}
N_NOINLINE void sumsOfRows_0_Ir2e08f1_proukbwr2(MatPlan_0_proukbwr2* p_94, NI64 t_64, NI16* x_142, NI16* y_94, NI16* z_95, NI16 none_91){
  NI64 m_15 = (*p_94).m_0;
  NI64 r_10 = IL64(0);
  if  (r_10 < (*p_94).n_0) {
    while  (NIM_TRUE) {
      {
        NI64 X60Qx_124;
        if  (NIM_TRUE) {
          {
            X60Qx_124 = ((NI64)((*p_94).n_0 - r_10));}}
        else {
          {
            X60Qx_124 = IL64(1);}}
        ;
        NI64 left_2 = X60Qx_124;
        NI64* X60Qx_125 = getQ_8_Ii9b88k_ans73xenm((&(*p_94).xs_0), t_64);
        NI64 first_2 = ((NI64)((*X60Qx_125) + ((NI64)(r_10 * (*p_94).xr_0))));
        NI64 row_4 = ((NI64)(((NI64)(((NI64)(t_64 * (*p_94).n_0)) + r_10)) * m_15));
        NI64 c_13 = IL64(0);
        if  (IL64(5) <= left_2) {
          {
            NI64 d1_4 = (*p_94).xr_0;
            NI64 d2_4 = ((NI64)(IL64(2) * (*p_94).xr_0));
            NI64 d3_4 = ((NI64)(IL64(3) * (*p_94).xr_0));
            NI64 d4_2 = ((NI64)(IL64(4) * (*p_94).xr_0));
            NI64 X60Qx_126;
            if  (IL64(5) < left_2) {
              {
                X60Qx_126 = ((NI64)(IL64(5) * (*p_94).xr_0));}}
            else {
              {
                X60Qx_126 = IL64(0);}}
            ;
            NI64 d5_2 = X60Qx_126;
            NI64 X60Qx_127;
            if  (IL64(6) < left_2) {
              {
                X60Qx_127 = ((NI64)(IL64(6) * (*p_94).xr_0));}}
            else {
              {
                X60Qx_127 = IL64(0);}}
            ;
            NI64 d6_2 = X60Qx_127;
            NI64 X60Qx_128;
            if  (IL64(7) < left_2) {
              {
                X60Qx_128 = ((NI64)(IL64(7) * (*p_94).xr_0));}}
            else {
              {
                X60Qx_128 = IL64(0);}}
            ;
            NI64 d7_2 = X60Qx_128;
            if  (c_13 < m_15) {
              while  (NIM_TRUE) {
                {
                  NI64 i_19 = first_2;
                  NI64* X60Qx_129 = getQ_8_Ii9b88k_ans73xenm((&(*p_94).ys_0), t_64);
                  NI64 j_17 = ((NI64)((*X60Qx_129) + ((NI64)(c_13 * (*p_94).yc_0))));
                  NI16 s0_8 = none_91;
                  NI16 s1_6 = none_91;
                  NI16 s2_4 = none_91;
                  NI16 s3_4 = none_91;
                  NI16 s4_2 = none_91;
                  NI16 s5_2 = none_91;
                  NI16 s6_2 = none_91;
                  NI16 s7_2 = none_91;
                  NI64 k_14 = IL64(0);
                  if  (k_14 < (*p_94).k_0) {
                    while  (NIM_TRUE) {
                      {
                        NI16 v_13 = y_94[j_17];
                        NI16 X60Qx_130 = plain_4_plaeghy0s(IL64(2), x_142[i_19], v_13);
                        s0_8 = plain_4_plaeghy0s(IL64(0), s0_8, X60Qx_130);
                        NI16 X60Qx_131 = plain_4_plaeghy0s(IL64(2), x_142[((NI64)(i_19 + d1_4))], v_13);
                        s1_6 = plain_4_plaeghy0s(IL64(0), s1_6, X60Qx_131);
                        NI16 X60Qx_132 = plain_4_plaeghy0s(IL64(2), x_142[((NI64)(i_19 + d2_4))], v_13);
                        s2_4 = plain_4_plaeghy0s(IL64(0), s2_4, X60Qx_132);
                        NI16 X60Qx_133 = plain_4_plaeghy0s(IL64(2), x_142[((NI64)(i_19 + d3_4))], v_13);
                        s3_4 = plain_4_plaeghy0s(IL64(0), s3_4, X60Qx_133);
                        NI16 X60Qx_134 = plain_4_plaeghy0s(IL64(2), x_142[((NI64)(i_19 + d4_2))], v_13);
                        s4_2 = plain_4_plaeghy0s(IL64(0), s4_2, X60Qx_134);
                        NI16 X60Qx_135 = plain_4_plaeghy0s(IL64(2), x_142[((NI64)(i_19 + d5_2))], v_13);
                        s5_2 = plain_4_plaeghy0s(IL64(0), s5_2, X60Qx_135);
                        NI16 X60Qx_136 = plain_4_plaeghy0s(IL64(2), x_142[((NI64)(i_19 + d6_2))], v_13);
                        s6_2 = plain_4_plaeghy0s(IL64(0), s6_2, X60Qx_136);
                        NI16 X60Qx_137 = plain_4_plaeghy0s(IL64(2), x_142[((NI64)(i_19 + d7_2))], v_13);
                        s7_2 = plain_4_plaeghy0s(IL64(0), s7_2, X60Qx_137);
                        i_19 = ((NI64)(i_19 + (*p_94).xc_0));
                        j_17 = ((NI64)(j_17 + (*p_94).yr_0));
                        k_14 = ((NI64)(k_14 + IL64(1)));}
                      if (!(k_14 < (*p_94).k_0)) break;}}
                  ;
                  XC2QXB4Qlx_5: ;
                  z_95[((NI64)(row_4 + c_13))] = s0_8;
                  z_95[((NI64)(((NI64)(row_4 + m_15)) + c_13))] = s1_6;
                  z_95[((NI64)(((NI64)(row_4 + ((NI64)(IL64(2) * m_15)))) + c_13))] = s2_4;
                  z_95[((NI64)(((NI64)(row_4 + ((NI64)(IL64(3) * m_15)))) + c_13))] = s3_4;
                  z_95[((NI64)(((NI64)(row_4 + ((NI64)(IL64(4) * m_15)))) + c_13))] = s4_2;
                  if  (IL64(5) < left_2) {
                    {
                      z_95[((NI64)(((NI64)(row_4 + ((NI64)(IL64(5) * m_15)))) + c_13))] = s5_2;}}
                  ;
                  if  (IL64(6) < left_2) {
                    {
                      z_95[((NI64)(((NI64)(row_4 + ((NI64)(IL64(6) * m_15)))) + c_13))] = s6_2;}}
                  ;
                  if  (IL64(7) < left_2) {
                    {
                      z_95[((NI64)(((NI64)(row_4 + ((NI64)(IL64(7) * m_15)))) + c_13))] = s7_2;}}
                  ;
                  c_13 = ((NI64)(c_13 + IL64(1)));}
                if (!(c_13 < m_15)) break;}}
            ;
            XC2QXB4Qlx_3: ;
            r_10 = ((NI64)(r_10 + IL64(8)));}}
        else {
          {
            if  (IL64(3) <= left_2) {
              {
                NI64 d1_5 = (*p_94).xr_0;
                NI64 d2_5 = ((NI64)(IL64(2) * (*p_94).xr_0));
                NI64 X60Qx_138;
                if  (IL64(3) < left_2) {
                  {
                    X60Qx_138 = ((NI64)(IL64(3) * (*p_94).xr_0));}}
                else {
                  {
                    X60Qx_138 = IL64(0);}}
                ;
                NI64 d3_5 = X60Qx_138;
                if  (c_13 < m_15) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_20 = first_2;
                      NI64* X60Qx_139 = getQ_8_Ii9b88k_ans73xenm((&(*p_94).ys_0), t_64);
                      NI64 j_18 = ((NI64)((*X60Qx_139) + ((NI64)(c_13 * (*p_94).yc_0))));
                      NI16 s0_9 = none_91;
                      NI16 s1_7 = none_91;
                      NI16 s2_5 = none_91;
                      NI16 s3_5 = none_91;
                      NI64 k_15 = IL64(0);
                      if  (k_15 < (*p_94).k_0) {
                        while  (NIM_TRUE) {
                          {
                            NI16 v_14 = y_94[j_18];
                            NI16 X60Qx_140 = plain_4_plaeghy0s(IL64(2), x_142[i_20], v_14);
                            s0_9 = plain_4_plaeghy0s(IL64(0), s0_9, X60Qx_140);
                            NI16 X60Qx_141 = plain_4_plaeghy0s(IL64(2), x_142[((NI64)(i_20 + d1_5))], v_14);
                            s1_7 = plain_4_plaeghy0s(IL64(0), s1_7, X60Qx_141);
                            NI16 X60Qx_142 = plain_4_plaeghy0s(IL64(2), x_142[((NI64)(i_20 + d2_5))], v_14);
                            s2_5 = plain_4_plaeghy0s(IL64(0), s2_5, X60Qx_142);
                            NI16 X60Qx_143 = plain_4_plaeghy0s(IL64(2), x_142[((NI64)(i_20 + d3_5))], v_14);
                            s3_5 = plain_4_plaeghy0s(IL64(0), s3_5, X60Qx_143);
                            i_20 = ((NI64)(i_20 + (*p_94).xc_0));
                            j_18 = ((NI64)(j_18 + (*p_94).yr_0));
                            k_15 = ((NI64)(k_15 + IL64(1)));}
                          if (!(k_15 < (*p_94).k_0)) break;}}
                      ;
                      XC2QXB4Qlx_9: ;
                      z_95[((NI64)(row_4 + c_13))] = s0_9;
                      z_95[((NI64)(((NI64)(row_4 + m_15)) + c_13))] = s1_7;
                      z_95[((NI64)(((NI64)(row_4 + ((NI64)(IL64(2) * m_15)))) + c_13))] = s2_5;
                      if  (IL64(3) < left_2) {
                        {
                          z_95[((NI64)(((NI64)(row_4 + ((NI64)(IL64(3) * m_15)))) + c_13))] = s3_5;}}
                      ;
                      c_13 = ((NI64)(c_13 + IL64(1)));}
                    if (!(c_13 < m_15)) break;}}
                ;
                XC2QXB4Qlx_7: ;
                r_10 = ((NI64)(r_10 + IL64(4)));}}
            else {
              {
                if  (left_2 == IL64(2)) {
                  {
                    if  (c_13 < m_15) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_21 = first_2;
                          NI64* X60Qx_144 = getQ_8_Ii9b88k_ans73xenm((&(*p_94).ys_0), t_64);
                          NI64 j_19 = ((NI64)((*X60Qx_144) + ((NI64)(c_13 * (*p_94).yc_0))));
                          NI16 s0_10 = none_91;
                          NI16 s1_8 = none_91;
                          NI64 k_16 = IL64(0);
                          if  (k_16 < (*p_94).k_0) {
                            while  (NIM_TRUE) {
                              {
                                NI16 v_15 = y_94[j_19];
                                NI16 X60Qx_145 = plain_4_plaeghy0s(IL64(2), x_142[i_21], v_15);
                                s0_10 = plain_4_plaeghy0s(IL64(0), s0_10, X60Qx_145);
                                NI16 X60Qx_146 = plain_4_plaeghy0s(IL64(2), x_142[((NI64)(i_21 + (*p_94).xr_0))], v_15);
                                s1_8 = plain_4_plaeghy0s(IL64(0), s1_8, X60Qx_146);
                                i_21 = ((NI64)(i_21 + (*p_94).xc_0));
                                j_19 = ((NI64)(j_19 + (*p_94).yr_0));
                                k_16 = ((NI64)(k_16 + IL64(1)));}
                              if (!(k_16 < (*p_94).k_0)) break;}}
                          ;
                          XC2QXB4Qlx_13: ;
                          z_95[((NI64)(row_4 + c_13))] = s0_10;
                          z_95[((NI64)(((NI64)(row_4 + m_15)) + c_13))] = s1_8;
                          c_13 = ((NI64)(c_13 + IL64(1)));}
                        if (!(c_13 < m_15)) break;}}
                    ;
                    XC2QXB4Qlx_11: ;
                    r_10 = ((NI64)(r_10 + IL64(2)));}}
                else {
                  {
                    if  (c_13 < m_15) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_22 = first_2;
                          NI64* X60Qx_147 = getQ_8_Ii9b88k_ans73xenm((&(*p_94).ys_0), t_64);
                          NI64 j_20 = ((NI64)((*X60Qx_147) + ((NI64)(c_13 * (*p_94).yc_0))));
                          NI16 s0_11 = none_91;
                          NI64 k_17 = IL64(0);
                          if  (k_17 < (*p_94).k_0) {
                            while  (NIM_TRUE) {
                              {
                                NI16 X60Qx_148 = plain_4_plaeghy0s(IL64(2), x_142[i_22], y_94[j_20]);
                                s0_11 = plain_4_plaeghy0s(IL64(0), s0_11, X60Qx_148);
                                i_22 = ((NI64)(i_22 + (*p_94).xc_0));
                                j_20 = ((NI64)(j_20 + (*p_94).yr_0));
                                k_17 = ((NI64)(k_17 + IL64(1)));}
                              if (!(k_17 < (*p_94).k_0)) break;}}
                          ;
                          XC2QXB4Qlx_17: ;
                          z_95[((NI64)(row_4 + c_13))] = s0_11;
                          c_13 = ((NI64)(c_13 + IL64(1)));}
                        if (!(c_13 < m_15)) break;}}
                    ;
                    XC2QXB4Qlx_15: ;
                    r_10 = ((NI64)(r_10 + IL64(1)));}}
                ;}}
            ;}}
        ;}
      if (!(r_10 < (*p_94).n_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;}
void turned_0_Ipt5os7_proukbwr2(MatPlan_0_proukbwr2* p_95, NI64 t_65, NI16* x_143, NI16* y_95, NI16* z_96, NI16 none_92){
  NI64* X60Qx_149 = getQ_8_Ii9b88k_ans73xenm((&(*p_95).ys_0), t_65);
  seq_0_Iotb7mc_alg6wab0a X60Qx_150 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
    .a = {
      (*X60Qx_149)}}
  );
  NI64* X60Qx_151 = getQ_8_Ii9b88k_ans73xenm((&(*p_95).xs_0), t_65);
  seq_0_Iotb7mc_alg6wab0a X60Qx_152 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
    .a = {
      (*X60Qx_151)}}
  );
  seq_0_Iotb7mc_alg6wab0a X60Qtmp_2 = X60Qx_150;
  seq_0_Iotb7mc_alg6wab0a X60Qtmp_3 = X60Qx_152;
  MatPlan_0_proukbwr2 q_2 = (MatPlan_0_proukbwr2){
    .xs_0 = X60Qtmp_2, .ys_0 = X60Qtmp_3, .n_0 = (*p_95).m_0, .k_0 = (*p_95).k_0, .m_0 = (*p_95).n_0, .xr_0 = (*p_95).yc_0, .xc_0 = (*p_95).yr_0, .yr_0 = (*p_95).xc_0, .yc_0 = (*p_95).xr_0}
  ;
  seq_0_I966onp_proukbwr2 held_2 = unwritten_0_Ibg1v3r_proukbwr2(((NI64)((*p_95).n_0 * (*p_95).m_0)), NIM_FALSE);
  NI16* w_2 = rowToWrite_0_Itrkfl3_proukbwr2((&held_2));
  rowsTogether_0_Ied7ahy1_proukbwr2((&q_2), IL64(0), IL64(0), y_95, x_143, w_2, none_92);
  NI64 base_14 = ((NI64)(((NI64)(t_65 * (*p_95).n_0)) * (*p_95).m_0));
  NI64 r_11 = IL64(0);
  if  (r_11 < (*p_95).n_0) {
    while  (NIM_TRUE) {
      {
        NI64 c_14 = IL64(0);
        if  (c_14 < (*p_95).m_0) {
          while  (NIM_TRUE) {
            {
              z_96[((NI64)(((NI64)(base_14 + ((NI64)(r_11 * (*p_95).m_0)))) + c_14))] = w_2[((NI64)(((NI64)(c_14 * (*p_95).n_0)) + r_11))];
              c_14 = ((NI64)(c_14 + IL64(1)));}
            if (!(c_14 < (*p_95).m_0)) break;}}
        ;
        XC2QXB4Qlx_3: ;
        r_11 = ((NI64)(r_11 + IL64(1)));}
      if (!(r_11 < (*p_95).n_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  eQdestroy_1_Iosw86c_proukbwr2(held_2);
  eQdestroyQ_SX4datX50lanX2e0X2eproukbwr2_0_proukbwr2((&q_2));}
N_NOINLINE void rowsTogether_0_Ied7ahy1_proukbwr2(MatPlan_0_proukbwr2* p_96, NI64 t_66, NI64 base_15, NI16* x_144, NI16* y_96, NI16* z_97, NI16 none_93){
  NI64 m_16 = (*p_96).m_0;
  NI64 c_15 = IL64(0);
  if  (c_15 < ((NI64)((*p_96).n_0 * m_16))) {
    while  (NIM_TRUE) {
      {
        z_97[((NI64)(base_15 + c_15))] = none_93;
        c_15 = ((NI64)(c_15 + IL64(1)));}
      if (!(c_15 < ((NI64)((*p_96).n_0 * m_16)))) break;}}
  ;
  XC2QXB4Qlx_1: ;
  NI64 start_5 = IL64(0);
  if  (start_5 < (*p_96).k_0) {
    while  (NIM_TRUE) {
      {
        NI64 stop_2 = min_3_sysvq0asl(((NI64)(start_5 + ((NI64)IL64(64)))), (*p_96).k_0);
        NI64 r_12 = IL64(0);
        if  (r_12 < (*p_96).n_0) {
          while  (NIM_TRUE) {
            {
              NI64 row_5 = ((NI64)(base_15 + ((NI64)(r_12 * m_16))));
              NI64* X60Qx_153 = getQ_8_Ii9b88k_ans73xenm((&(*p_96).xs_0), t_66);
              NI64 i_23 = ((NI64)(((NI64)((*X60Qx_153) + ((NI64)(r_12 * (*p_96).xr_0)))) + ((NI64)(start_5 * (*p_96).xc_0))));
              NI64* X60Qx_154 = getQ_8_Ii9b88k_ans73xenm((&(*p_96).ys_0), t_66);
              NI64 j_21 = ((NI64)((*X60Qx_154) + ((NI64)(start_5 * (*p_96).yr_0))));
              NI64 k_18 = start_5;
              if  (((NI64)(k_18 + IL64(4))) <= stop_2) {
                while  (NIM_TRUE) {
                  {
                    NI16 x0_4 = x_144[i_23];
                    NI16 x1_2 = x_144[((NI64)(i_23 + (*p_96).xc_0))];
                    NI16 x2_2 = x_144[((NI64)(i_23 + ((NI64)(IL64(2) * (*p_96).xc_0))))];
                    NI16 x3_2 = x_144[((NI64)(i_23 + ((NI64)(IL64(3) * (*p_96).xc_0))))];
                    NI64 j1_2 = ((NI64)(j_21 + (*p_96).yr_0));
                    NI64 j2_2 = ((NI64)(j1_2 + (*p_96).yr_0));
                    NI64 j3_2 = ((NI64)(j2_2 + (*p_96).yr_0));
                    c_15 = IL64(0);
                    if  (c_15 < m_16) {
                      while  (NIM_TRUE) {
                        {
                          NI16 v_16 = z_97[((NI64)(row_5 + c_15))];
                          NI16 X60Qx_155 = plain_4_plaeghy0s(IL64(2), x0_4, y_96[((NI64)(j_21 + c_15))]);
                          v_16 = plain_4_plaeghy0s(IL64(0), v_16, X60Qx_155);
                          NI16 X60Qx_156 = plain_4_plaeghy0s(IL64(2), x1_2, y_96[((NI64)(j1_2 + c_15))]);
                          v_16 = plain_4_plaeghy0s(IL64(0), v_16, X60Qx_156);
                          NI16 X60Qx_157 = plain_4_plaeghy0s(IL64(2), x2_2, y_96[((NI64)(j2_2 + c_15))]);
                          v_16 = plain_4_plaeghy0s(IL64(0), v_16, X60Qx_157);
                          NI16 X60Qx_158 = plain_4_plaeghy0s(IL64(2), x3_2, y_96[((NI64)(j3_2 + c_15))]);
                          v_16 = plain_4_plaeghy0s(IL64(0), v_16, X60Qx_158);
                          z_97[((NI64)(row_5 + c_15))] = v_16;
                          c_15 = ((NI64)(c_15 + IL64(1)));}
                        if (!(c_15 < m_16)) break;}}
                    ;
                    XC2QXB4Qlx_9: ;
                    i_23 = ((NI64)(i_23 + ((NI64)(IL64(4) * (*p_96).xc_0))));
                    j_21 = ((NI64)(j3_2 + (*p_96).yr_0));
                    k_18 = ((NI64)(k_18 + IL64(4)));}
                  if (!(((NI64)(k_18 + IL64(4))) <= stop_2)) break;}}
              ;
              XC2QXB4Qlx_7: ;
              if  (k_18 < stop_2) {
                while  (NIM_TRUE) {
                  {
                    NI16 x0_5 = x_144[i_23];
                    c_15 = IL64(0);
                    if  (c_15 < m_16) {
                      while  (NIM_TRUE) {
                        {
                          NI16 X60Qx_159 = plain_4_plaeghy0s(IL64(2), x0_5, y_96[((NI64)(j_21 + c_15))]);
                          NI16 X60Qx_160 = plain_4_plaeghy0s(IL64(0), z_97[((NI64)(row_5 + c_15))], X60Qx_159);
                          z_97[((NI64)(row_5 + c_15))] = X60Qx_160;
                          c_15 = ((NI64)(c_15 + IL64(1)));}
                        if (!(c_15 < m_16)) break;}}
                    ;
                    XC2QXB4Qlx_13: ;
                    i_23 = ((NI64)(i_23 + (*p_96).xc_0));
                    j_21 = ((NI64)(j_21 + (*p_96).yr_0));
                    k_18 = ((NI64)(k_18 + IL64(1)));}
                  if (!(k_18 < stop_2)) break;}}
              ;
              XC2QXB4Qlx_11: ;
              r_12 = ((NI64)(r_12 + IL64(1)));}
            if (!(r_12 < (*p_96).n_0)) break;}}
        ;
        XC2QXB4Qlx_5: ;
        start_5 = stop_2;}
      if (!(start_5 < (*p_96).k_0)) break;}}
  ;
  XC2QXB4Qlx_3: ;}
N_NOINLINE void sumsTogether_0_Ib17u92_proukbwr2(MatPlan_0_proukbwr2* p_97, NI64 t_67, NI32* x_145, NI32* y_97, NI32* z_98, NI32 none_94){
  NI64 start_6 = IL64(0);
  if  (start_6 < (*p_97).n_0) {
    while  (NIM_TRUE) {
      {
        NI64 many_3 = min_3_sysvq0asl(((NI64)IL64(1024)), ((NI64)((*p_97).n_0 - start_6)));
        NI64 at_25 = ((NI64)(((NI64)(t_67 * (*p_97).n_0)) + start_6));
        NI64 c_16 = IL64(0);
        if  (c_16 < many_3) {
          while  (NIM_TRUE) {
            {
              z_98[((NI64)(at_25 + c_16))] = none_94;
              c_16 = ((NI64)(c_16 + IL64(1)));}
            if (!(c_16 < many_3)) break;}}
        ;
        XC2QXB4Qlx_3: ;
        NI64* X60Qx_161 = getQ_8_Ii9b88k_ans73xenm((&(*p_97).xs_0), t_67);
        NI64 i_24 = ((NI64)((*X60Qx_161) + start_6));
        NI64* X60Qx_162 = getQ_8_Ii9b88k_ans73xenm((&(*p_97).ys_0), t_67);
        NI64 j_22 = (*X60Qx_162);
        NI64 k_19 = IL64(0);
        if  (((NI64)(k_19 + IL64(4))) <= (*p_97).k_0) {
          while  (NIM_TRUE) {
            {
              NI32 y0_6 = y_97[j_22];
              NI32 y1_3 = y_97[((NI64)(j_22 + (*p_97).yr_0))];
              NI32 y2_3 = y_97[((NI64)(j_22 + ((NI64)(IL64(2) * (*p_97).yr_0))))];
              NI32 y3_3 = y_97[((NI64)(j_22 + ((NI64)(IL64(3) * (*p_97).yr_0))))];
              NI64 i1_3 = ((NI64)(i_24 + (*p_97).xc_0));
              NI64 i2_3 = ((NI64)(i1_3 + (*p_97).xc_0));
              NI64 i3_3 = ((NI64)(i2_3 + (*p_97).xc_0));
              c_16 = IL64(0);
              if  (c_16 < many_3) {
                while  (NIM_TRUE) {
                  {
                    NI32 v_17 = z_98[((NI64)(at_25 + c_16))];
                    NI32 X60Qx_163 = plain_5_plaeghy0s(IL64(2), x_145[((NI64)(i_24 + c_16))], y0_6);
                    v_17 = plain_5_plaeghy0s(IL64(0), v_17, X60Qx_163);
                    NI32 X60Qx_164 = plain_5_plaeghy0s(IL64(2), x_145[((NI64)(i1_3 + c_16))], y1_3);
                    v_17 = plain_5_plaeghy0s(IL64(0), v_17, X60Qx_164);
                    NI32 X60Qx_165 = plain_5_plaeghy0s(IL64(2), x_145[((NI64)(i2_3 + c_16))], y2_3);
                    v_17 = plain_5_plaeghy0s(IL64(0), v_17, X60Qx_165);
                    NI32 X60Qx_166 = plain_5_plaeghy0s(IL64(2), x_145[((NI64)(i3_3 + c_16))], y3_3);
                    v_17 = plain_5_plaeghy0s(IL64(0), v_17, X60Qx_166);
                    z_98[((NI64)(at_25 + c_16))] = v_17;
                    c_16 = ((NI64)(c_16 + IL64(1)));}
                  if (!(c_16 < many_3)) break;}}
              ;
              XC2QXB4Qlx_7: ;
              i_24 = ((NI64)(i3_3 + (*p_97).xc_0));
              j_22 = ((NI64)(j_22 + ((NI64)(IL64(4) * (*p_97).yr_0))));
              k_19 = ((NI64)(k_19 + IL64(4)));}
            if (!(((NI64)(k_19 + IL64(4))) <= (*p_97).k_0)) break;}}
        ;
        XC2QXB4Qlx_5: ;
        if  (k_19 < (*p_97).k_0) {
          while  (NIM_TRUE) {
            {
              NI32 y0_7 = y_97[j_22];
              c_16 = IL64(0);
              if  (c_16 < many_3) {
                while  (NIM_TRUE) {
                  {
                    NI32 X60Qx_167 = plain_5_plaeghy0s(IL64(2), x_145[((NI64)(i_24 + c_16))], y0_7);
                    NI32 X60Qx_168 = plain_5_plaeghy0s(IL64(0), z_98[((NI64)(at_25 + c_16))], X60Qx_167);
                    z_98[((NI64)(at_25 + c_16))] = X60Qx_168;
                    c_16 = ((NI64)(c_16 + IL64(1)));}
                  if (!(c_16 < many_3)) break;}}
              ;
              XC2QXB4Qlx_11: ;
              i_24 = ((NI64)(i_24 + (*p_97).xc_0));
              j_22 = ((NI64)(j_22 + (*p_97).yr_0));
              k_19 = ((NI64)(k_19 + IL64(1)));}
            if (!(k_19 < (*p_97).k_0)) break;}}
        ;
        XC2QXB4Qlx_9: ;
        start_6 = ((NI64)(start_6 + many_3));}
      if (!(start_6 < (*p_97).n_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;}
N_NOINLINE void sumsOfRows_0_Illcmss_proukbwr2(MatPlan_0_proukbwr2* p_98, NI64 t_68, NI32* x_146, NI32* y_98, NI32* z_99, NI32 none_95){
  NI64 m_17 = (*p_98).m_0;
  NI64 r_13 = IL64(0);
  if  (r_13 < (*p_98).n_0) {
    while  (NIM_TRUE) {
      {
        NI64 X60Qx_169;
        if  (NIM_TRUE) {
          {
            X60Qx_169 = ((NI64)((*p_98).n_0 - r_13));}}
        else {
          {
            X60Qx_169 = IL64(1);}}
        ;
        NI64 left_3 = X60Qx_169;
        NI64* X60Qx_170 = getQ_8_Ii9b88k_ans73xenm((&(*p_98).xs_0), t_68);
        NI64 first_3 = ((NI64)((*X60Qx_170) + ((NI64)(r_13 * (*p_98).xr_0))));
        NI64 row_6 = ((NI64)(((NI64)(((NI64)(t_68 * (*p_98).n_0)) + r_13)) * m_17));
        NI64 c_17 = IL64(0);
        if  (IL64(5) <= left_3) {
          {
            NI64 d1_6 = (*p_98).xr_0;
            NI64 d2_6 = ((NI64)(IL64(2) * (*p_98).xr_0));
            NI64 d3_6 = ((NI64)(IL64(3) * (*p_98).xr_0));
            NI64 d4_3 = ((NI64)(IL64(4) * (*p_98).xr_0));
            NI64 X60Qx_171;
            if  (IL64(5) < left_3) {
              {
                X60Qx_171 = ((NI64)(IL64(5) * (*p_98).xr_0));}}
            else {
              {
                X60Qx_171 = IL64(0);}}
            ;
            NI64 d5_3 = X60Qx_171;
            NI64 X60Qx_172;
            if  (IL64(6) < left_3) {
              {
                X60Qx_172 = ((NI64)(IL64(6) * (*p_98).xr_0));}}
            else {
              {
                X60Qx_172 = IL64(0);}}
            ;
            NI64 d6_3 = X60Qx_172;
            NI64 X60Qx_173;
            if  (IL64(7) < left_3) {
              {
                X60Qx_173 = ((NI64)(IL64(7) * (*p_98).xr_0));}}
            else {
              {
                X60Qx_173 = IL64(0);}}
            ;
            NI64 d7_3 = X60Qx_173;
            if  (c_17 < m_17) {
              while  (NIM_TRUE) {
                {
                  NI64 i_25 = first_3;
                  NI64* X60Qx_174 = getQ_8_Ii9b88k_ans73xenm((&(*p_98).ys_0), t_68);
                  NI64 j_23 = ((NI64)((*X60Qx_174) + ((NI64)(c_17 * (*p_98).yc_0))));
                  NI32 s0_12 = none_95;
                  NI32 s1_9 = none_95;
                  NI32 s2_6 = none_95;
                  NI32 s3_6 = none_95;
                  NI32 s4_3 = none_95;
                  NI32 s5_3 = none_95;
                  NI32 s6_3 = none_95;
                  NI32 s7_3 = none_95;
                  NI64 k_20 = IL64(0);
                  if  (k_20 < (*p_98).k_0) {
                    while  (NIM_TRUE) {
                      {
                        NI32 v_18 = y_98[j_23];
                        NI32 X60Qx_175 = plain_5_plaeghy0s(IL64(2), x_146[i_25], v_18);
                        s0_12 = plain_5_plaeghy0s(IL64(0), s0_12, X60Qx_175);
                        NI32 X60Qx_176 = plain_5_plaeghy0s(IL64(2), x_146[((NI64)(i_25 + d1_6))], v_18);
                        s1_9 = plain_5_plaeghy0s(IL64(0), s1_9, X60Qx_176);
                        NI32 X60Qx_177 = plain_5_plaeghy0s(IL64(2), x_146[((NI64)(i_25 + d2_6))], v_18);
                        s2_6 = plain_5_plaeghy0s(IL64(0), s2_6, X60Qx_177);
                        NI32 X60Qx_178 = plain_5_plaeghy0s(IL64(2), x_146[((NI64)(i_25 + d3_6))], v_18);
                        s3_6 = plain_5_plaeghy0s(IL64(0), s3_6, X60Qx_178);
                        NI32 X60Qx_179 = plain_5_plaeghy0s(IL64(2), x_146[((NI64)(i_25 + d4_3))], v_18);
                        s4_3 = plain_5_plaeghy0s(IL64(0), s4_3, X60Qx_179);
                        NI32 X60Qx_180 = plain_5_plaeghy0s(IL64(2), x_146[((NI64)(i_25 + d5_3))], v_18);
                        s5_3 = plain_5_plaeghy0s(IL64(0), s5_3, X60Qx_180);
                        NI32 X60Qx_181 = plain_5_plaeghy0s(IL64(2), x_146[((NI64)(i_25 + d6_3))], v_18);
                        s6_3 = plain_5_plaeghy0s(IL64(0), s6_3, X60Qx_181);
                        NI32 X60Qx_182 = plain_5_plaeghy0s(IL64(2), x_146[((NI64)(i_25 + d7_3))], v_18);
                        s7_3 = plain_5_plaeghy0s(IL64(0), s7_3, X60Qx_182);
                        i_25 = ((NI64)(i_25 + (*p_98).xc_0));
                        j_23 = ((NI64)(j_23 + (*p_98).yr_0));
                        k_20 = ((NI64)(k_20 + IL64(1)));}
                      if (!(k_20 < (*p_98).k_0)) break;}}
                  ;
                  XC2QXB4Qlx_5: ;
                  z_99[((NI64)(row_6 + c_17))] = s0_12;
                  z_99[((NI64)(((NI64)(row_6 + m_17)) + c_17))] = s1_9;
                  z_99[((NI64)(((NI64)(row_6 + ((NI64)(IL64(2) * m_17)))) + c_17))] = s2_6;
                  z_99[((NI64)(((NI64)(row_6 + ((NI64)(IL64(3) * m_17)))) + c_17))] = s3_6;
                  z_99[((NI64)(((NI64)(row_6 + ((NI64)(IL64(4) * m_17)))) + c_17))] = s4_3;
                  if  (IL64(5) < left_3) {
                    {
                      z_99[((NI64)(((NI64)(row_6 + ((NI64)(IL64(5) * m_17)))) + c_17))] = s5_3;}}
                  ;
                  if  (IL64(6) < left_3) {
                    {
                      z_99[((NI64)(((NI64)(row_6 + ((NI64)(IL64(6) * m_17)))) + c_17))] = s6_3;}}
                  ;
                  if  (IL64(7) < left_3) {
                    {
                      z_99[((NI64)(((NI64)(row_6 + ((NI64)(IL64(7) * m_17)))) + c_17))] = s7_3;}}
                  ;
                  c_17 = ((NI64)(c_17 + IL64(1)));}
                if (!(c_17 < m_17)) break;}}
            ;
            XC2QXB4Qlx_3: ;
            r_13 = ((NI64)(r_13 + IL64(8)));}}
        else {
          {
            if  (IL64(3) <= left_3) {
              {
                NI64 d1_7 = (*p_98).xr_0;
                NI64 d2_7 = ((NI64)(IL64(2) * (*p_98).xr_0));
                NI64 X60Qx_183;
                if  (IL64(3) < left_3) {
                  {
                    X60Qx_183 = ((NI64)(IL64(3) * (*p_98).xr_0));}}
                else {
                  {
                    X60Qx_183 = IL64(0);}}
                ;
                NI64 d3_7 = X60Qx_183;
                if  (c_17 < m_17) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_26 = first_3;
                      NI64* X60Qx_184 = getQ_8_Ii9b88k_ans73xenm((&(*p_98).ys_0), t_68);
                      NI64 j_24 = ((NI64)((*X60Qx_184) + ((NI64)(c_17 * (*p_98).yc_0))));
                      NI32 s0_13 = none_95;
                      NI32 s1_10 = none_95;
                      NI32 s2_7 = none_95;
                      NI32 s3_7 = none_95;
                      NI64 k_21 = IL64(0);
                      if  (k_21 < (*p_98).k_0) {
                        while  (NIM_TRUE) {
                          {
                            NI32 v_19 = y_98[j_24];
                            NI32 X60Qx_185 = plain_5_plaeghy0s(IL64(2), x_146[i_26], v_19);
                            s0_13 = plain_5_plaeghy0s(IL64(0), s0_13, X60Qx_185);
                            NI32 X60Qx_186 = plain_5_plaeghy0s(IL64(2), x_146[((NI64)(i_26 + d1_7))], v_19);
                            s1_10 = plain_5_plaeghy0s(IL64(0), s1_10, X60Qx_186);
                            NI32 X60Qx_187 = plain_5_plaeghy0s(IL64(2), x_146[((NI64)(i_26 + d2_7))], v_19);
                            s2_7 = plain_5_plaeghy0s(IL64(0), s2_7, X60Qx_187);
                            NI32 X60Qx_188 = plain_5_plaeghy0s(IL64(2), x_146[((NI64)(i_26 + d3_7))], v_19);
                            s3_7 = plain_5_plaeghy0s(IL64(0), s3_7, X60Qx_188);
                            i_26 = ((NI64)(i_26 + (*p_98).xc_0));
                            j_24 = ((NI64)(j_24 + (*p_98).yr_0));
                            k_21 = ((NI64)(k_21 + IL64(1)));}
                          if (!(k_21 < (*p_98).k_0)) break;}}
                      ;
                      XC2QXB4Qlx_9: ;
                      z_99[((NI64)(row_6 + c_17))] = s0_13;
                      z_99[((NI64)(((NI64)(row_6 + m_17)) + c_17))] = s1_10;
                      z_99[((NI64)(((NI64)(row_6 + ((NI64)(IL64(2) * m_17)))) + c_17))] = s2_7;
                      if  (IL64(3) < left_3) {
                        {
                          z_99[((NI64)(((NI64)(row_6 + ((NI64)(IL64(3) * m_17)))) + c_17))] = s3_7;}}
                      ;
                      c_17 = ((NI64)(c_17 + IL64(1)));}
                    if (!(c_17 < m_17)) break;}}
                ;
                XC2QXB4Qlx_7: ;
                r_13 = ((NI64)(r_13 + IL64(4)));}}
            else {
              {
                if  (left_3 == IL64(2)) {
                  {
                    if  (c_17 < m_17) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_27 = first_3;
                          NI64* X60Qx_189 = getQ_8_Ii9b88k_ans73xenm((&(*p_98).ys_0), t_68);
                          NI64 j_25 = ((NI64)((*X60Qx_189) + ((NI64)(c_17 * (*p_98).yc_0))));
                          NI32 s0_14 = none_95;
                          NI32 s1_11 = none_95;
                          NI64 k_22 = IL64(0);
                          if  (k_22 < (*p_98).k_0) {
                            while  (NIM_TRUE) {
                              {
                                NI32 v_20 = y_98[j_25];
                                NI32 X60Qx_190 = plain_5_plaeghy0s(IL64(2), x_146[i_27], v_20);
                                s0_14 = plain_5_plaeghy0s(IL64(0), s0_14, X60Qx_190);
                                NI32 X60Qx_191 = plain_5_plaeghy0s(IL64(2), x_146[((NI64)(i_27 + (*p_98).xr_0))], v_20);
                                s1_11 = plain_5_plaeghy0s(IL64(0), s1_11, X60Qx_191);
                                i_27 = ((NI64)(i_27 + (*p_98).xc_0));
                                j_25 = ((NI64)(j_25 + (*p_98).yr_0));
                                k_22 = ((NI64)(k_22 + IL64(1)));}
                              if (!(k_22 < (*p_98).k_0)) break;}}
                          ;
                          XC2QXB4Qlx_13: ;
                          z_99[((NI64)(row_6 + c_17))] = s0_14;
                          z_99[((NI64)(((NI64)(row_6 + m_17)) + c_17))] = s1_11;
                          c_17 = ((NI64)(c_17 + IL64(1)));}
                        if (!(c_17 < m_17)) break;}}
                    ;
                    XC2QXB4Qlx_11: ;
                    r_13 = ((NI64)(r_13 + IL64(2)));}}
                else {
                  {
                    if  (c_17 < m_17) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_28 = first_3;
                          NI64* X60Qx_192 = getQ_8_Ii9b88k_ans73xenm((&(*p_98).ys_0), t_68);
                          NI64 j_26 = ((NI64)((*X60Qx_192) + ((NI64)(c_17 * (*p_98).yc_0))));
                          NI32 s0_15 = none_95;
                          NI64 k_23 = IL64(0);
                          if  (k_23 < (*p_98).k_0) {
                            while  (NIM_TRUE) {
                              {
                                NI32 X60Qx_193 = plain_5_plaeghy0s(IL64(2), x_146[i_28], y_98[j_26]);
                                s0_15 = plain_5_plaeghy0s(IL64(0), s0_15, X60Qx_193);
                                i_28 = ((NI64)(i_28 + (*p_98).xc_0));
                                j_26 = ((NI64)(j_26 + (*p_98).yr_0));
                                k_23 = ((NI64)(k_23 + IL64(1)));}
                              if (!(k_23 < (*p_98).k_0)) break;}}
                          ;
                          XC2QXB4Qlx_17: ;
                          z_99[((NI64)(row_6 + c_17))] = s0_15;
                          c_17 = ((NI64)(c_17 + IL64(1)));}
                        if (!(c_17 < m_17)) break;}}
                    ;
                    XC2QXB4Qlx_15: ;
                    r_13 = ((NI64)(r_13 + IL64(1)));}}
                ;}}
            ;}}
        ;}
      if (!(r_13 < (*p_98).n_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;}
void turned_0_Ix9qgmp1_proukbwr2(MatPlan_0_proukbwr2* p_99, NI64 t_69, NI32* x_147, NI32* y_99, NI32* z_100, NI32 none_96){
  NI64* X60Qx_194 = getQ_8_Ii9b88k_ans73xenm((&(*p_99).ys_0), t_69);
  seq_0_Iotb7mc_alg6wab0a X60Qx_195 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
    .a = {
      (*X60Qx_194)}}
  );
  NI64* X60Qx_196 = getQ_8_Ii9b88k_ans73xenm((&(*p_99).xs_0), t_69);
  seq_0_Iotb7mc_alg6wab0a X60Qx_197 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
    .a = {
      (*X60Qx_196)}}
  );
  seq_0_Iotb7mc_alg6wab0a X60Qtmp_4 = X60Qx_195;
  seq_0_Iotb7mc_alg6wab0a X60Qtmp_5 = X60Qx_197;
  MatPlan_0_proukbwr2 q_3 = (MatPlan_0_proukbwr2){
    .xs_0 = X60Qtmp_4, .ys_0 = X60Qtmp_5, .n_0 = (*p_99).m_0, .k_0 = (*p_99).k_0, .m_0 = (*p_99).n_0, .xr_0 = (*p_99).yc_0, .xc_0 = (*p_99).yr_0, .yr_0 = (*p_99).xc_0, .yc_0 = (*p_99).xr_0}
  ;
  seq_0_Ift2sne_par4jb8421 held_3 = unwritten_0_Imirmka_proukbwr2(((NI64)((*p_99).n_0 * (*p_99).m_0)), NIM_FALSE);
  NI32* w_3 = rowToWrite_0_Ib1ajsx_proukbwr2((&held_3));
  rowsTogether_0_Itzcibj1_proukbwr2((&q_3), IL64(0), IL64(0), y_99, x_147, w_3, none_96);
  NI64 base_16 = ((NI64)(((NI64)(t_69 * (*p_99).n_0)) * (*p_99).m_0));
  NI64 r_14 = IL64(0);
  if  (r_14 < (*p_99).n_0) {
    while  (NIM_TRUE) {
      {
        NI64 c_18 = IL64(0);
        if  (c_18 < (*p_99).m_0) {
          while  (NIM_TRUE) {
            {
              z_100[((NI64)(((NI64)(base_16 + ((NI64)(r_14 * (*p_99).m_0)))) + c_18))] = w_3[((NI64)(((NI64)(c_18 * (*p_99).n_0)) + r_14))];
              c_18 = ((NI64)(c_18 + IL64(1)));}
            if (!(c_18 < (*p_99).m_0)) break;}}
        ;
        XC2QXB4Qlx_3: ;
        r_14 = ((NI64)(r_14 + IL64(1)));}
      if (!(r_14 < (*p_99).n_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  eQdestroy_1_Iv9ij5i1_par4jb8421(held_3);
  eQdestroyQ_SX4datX50lanX2e0X2eproukbwr2_0_proukbwr2((&q_3));}
N_NOINLINE void rowsTogether_0_Itzcibj1_proukbwr2(MatPlan_0_proukbwr2* p_100, NI64 t_70, NI64 base_17, NI32* x_148, NI32* y_100, NI32* z_101, NI32 none_97){
  NI64 m_18 = (*p_100).m_0;
  NI64 c_19 = IL64(0);
  if  (c_19 < ((NI64)((*p_100).n_0 * m_18))) {
    while  (NIM_TRUE) {
      {
        z_101[((NI64)(base_17 + c_19))] = none_97;
        c_19 = ((NI64)(c_19 + IL64(1)));}
      if (!(c_19 < ((NI64)((*p_100).n_0 * m_18)))) break;}}
  ;
  XC2QXB4Qlx_1: ;
  NI64 start_7 = IL64(0);
  if  (start_7 < (*p_100).k_0) {
    while  (NIM_TRUE) {
      {
        NI64 stop_3 = min_3_sysvq0asl(((NI64)(start_7 + ((NI64)IL64(64)))), (*p_100).k_0);
        NI64 r_15 = IL64(0);
        if  (r_15 < (*p_100).n_0) {
          while  (NIM_TRUE) {
            {
              NI64 row_7 = ((NI64)(base_17 + ((NI64)(r_15 * m_18))));
              NI64* X60Qx_198 = getQ_8_Ii9b88k_ans73xenm((&(*p_100).xs_0), t_70);
              NI64 i_29 = ((NI64)(((NI64)((*X60Qx_198) + ((NI64)(r_15 * (*p_100).xr_0)))) + ((NI64)(start_7 * (*p_100).xc_0))));
              NI64* X60Qx_199 = getQ_8_Ii9b88k_ans73xenm((&(*p_100).ys_0), t_70);
              NI64 j_27 = ((NI64)((*X60Qx_199) + ((NI64)(start_7 * (*p_100).yr_0))));
              NI64 k_24 = start_7;
              if  (((NI64)(k_24 + IL64(4))) <= stop_3) {
                while  (NIM_TRUE) {
                  {
                    NI32 x0_6 = x_148[i_29];
                    NI32 x1_3 = x_148[((NI64)(i_29 + (*p_100).xc_0))];
                    NI32 x2_3 = x_148[((NI64)(i_29 + ((NI64)(IL64(2) * (*p_100).xc_0))))];
                    NI32 x3_3 = x_148[((NI64)(i_29 + ((NI64)(IL64(3) * (*p_100).xc_0))))];
                    NI64 j1_3 = ((NI64)(j_27 + (*p_100).yr_0));
                    NI64 j2_3 = ((NI64)(j1_3 + (*p_100).yr_0));
                    NI64 j3_3 = ((NI64)(j2_3 + (*p_100).yr_0));
                    c_19 = IL64(0);
                    if  (c_19 < m_18) {
                      while  (NIM_TRUE) {
                        {
                          NI32 v_21 = z_101[((NI64)(row_7 + c_19))];
                          NI32 X60Qx_200 = plain_5_plaeghy0s(IL64(2), x0_6, y_100[((NI64)(j_27 + c_19))]);
                          v_21 = plain_5_plaeghy0s(IL64(0), v_21, X60Qx_200);
                          NI32 X60Qx_201 = plain_5_plaeghy0s(IL64(2), x1_3, y_100[((NI64)(j1_3 + c_19))]);
                          v_21 = plain_5_plaeghy0s(IL64(0), v_21, X60Qx_201);
                          NI32 X60Qx_202 = plain_5_plaeghy0s(IL64(2), x2_3, y_100[((NI64)(j2_3 + c_19))]);
                          v_21 = plain_5_plaeghy0s(IL64(0), v_21, X60Qx_202);
                          NI32 X60Qx_203 = plain_5_plaeghy0s(IL64(2), x3_3, y_100[((NI64)(j3_3 + c_19))]);
                          v_21 = plain_5_plaeghy0s(IL64(0), v_21, X60Qx_203);
                          z_101[((NI64)(row_7 + c_19))] = v_21;
                          c_19 = ((NI64)(c_19 + IL64(1)));}
                        if (!(c_19 < m_18)) break;}}
                    ;
                    XC2QXB4Qlx_9: ;
                    i_29 = ((NI64)(i_29 + ((NI64)(IL64(4) * (*p_100).xc_0))));
                    j_27 = ((NI64)(j3_3 + (*p_100).yr_0));
                    k_24 = ((NI64)(k_24 + IL64(4)));}
                  if (!(((NI64)(k_24 + IL64(4))) <= stop_3)) break;}}
              ;
              XC2QXB4Qlx_7: ;
              if  (k_24 < stop_3) {
                while  (NIM_TRUE) {
                  {
                    NI32 x0_7 = x_148[i_29];
                    c_19 = IL64(0);
                    if  (c_19 < m_18) {
                      while  (NIM_TRUE) {
                        {
                          NI32 X60Qx_204 = plain_5_plaeghy0s(IL64(2), x0_7, y_100[((NI64)(j_27 + c_19))]);
                          NI32 X60Qx_205 = plain_5_plaeghy0s(IL64(0), z_101[((NI64)(row_7 + c_19))], X60Qx_204);
                          z_101[((NI64)(row_7 + c_19))] = X60Qx_205;
                          c_19 = ((NI64)(c_19 + IL64(1)));}
                        if (!(c_19 < m_18)) break;}}
                    ;
                    XC2QXB4Qlx_13: ;
                    i_29 = ((NI64)(i_29 + (*p_100).xc_0));
                    j_27 = ((NI64)(j_27 + (*p_100).yr_0));
                    k_24 = ((NI64)(k_24 + IL64(1)));}
                  if (!(k_24 < stop_3)) break;}}
              ;
              XC2QXB4Qlx_11: ;
              r_15 = ((NI64)(r_15 + IL64(1)));}
            if (!(r_15 < (*p_100).n_0)) break;}}
        ;
        XC2QXB4Qlx_5: ;
        start_7 = stop_3;}
      if (!(start_7 < (*p_100).k_0)) break;}}
  ;
  XC2QXB4Qlx_3: ;}
N_NOINLINE void sumsTogether_0_I9wrft1_proukbwr2(MatPlan_0_proukbwr2* p_101, NI64 t_71, NI64* x_149, NI64* y_101, NI64* z_102, NI64 none_98){
  NI64 start_8 = IL64(0);
  if  (start_8 < (*p_101).n_0) {
    while  (NIM_TRUE) {
      {
        NI64 many_4 = min_3_sysvq0asl(((NI64)IL64(1024)), ((NI64)((*p_101).n_0 - start_8)));
        NI64 at_26 = ((NI64)(((NI64)(t_71 * (*p_101).n_0)) + start_8));
        NI64 c_20 = IL64(0);
        if  (c_20 < many_4) {
          while  (NIM_TRUE) {
            {
              z_102[((NI64)(at_26 + c_20))] = none_98;
              c_20 = ((NI64)(c_20 + IL64(1)));}
            if (!(c_20 < many_4)) break;}}
        ;
        XC2QXB4Qlx_3: ;
        NI64* X60Qx_206 = getQ_8_Ii9b88k_ans73xenm((&(*p_101).xs_0), t_71);
        NI64 i_30 = ((NI64)((*X60Qx_206) + start_8));
        NI64* X60Qx_207 = getQ_8_Ii9b88k_ans73xenm((&(*p_101).ys_0), t_71);
        NI64 j_28 = (*X60Qx_207);
        NI64 k_25 = IL64(0);
        if  (((NI64)(k_25 + IL64(4))) <= (*p_101).k_0) {
          while  (NIM_TRUE) {
            {
              NI64 y0_8 = y_101[j_28];
              NI64 y1_4 = y_101[((NI64)(j_28 + (*p_101).yr_0))];
              NI64 y2_4 = y_101[((NI64)(j_28 + ((NI64)(IL64(2) * (*p_101).yr_0))))];
              NI64 y3_4 = y_101[((NI64)(j_28 + ((NI64)(IL64(3) * (*p_101).yr_0))))];
              NI64 i1_4 = ((NI64)(i_30 + (*p_101).xc_0));
              NI64 i2_4 = ((NI64)(i1_4 + (*p_101).xc_0));
              NI64 i3_4 = ((NI64)(i2_4 + (*p_101).xc_0));
              c_20 = IL64(0);
              if  (c_20 < many_4) {
                while  (NIM_TRUE) {
                  {
                    NI64 v_22 = z_102[((NI64)(at_26 + c_20))];
                    NI64 X60Qx_208 = plain_6_plaeghy0s(IL64(2), x_149[((NI64)(i_30 + c_20))], y0_8);
                    v_22 = plain_6_plaeghy0s(IL64(0), v_22, X60Qx_208);
                    NI64 X60Qx_209 = plain_6_plaeghy0s(IL64(2), x_149[((NI64)(i1_4 + c_20))], y1_4);
                    v_22 = plain_6_plaeghy0s(IL64(0), v_22, X60Qx_209);
                    NI64 X60Qx_210 = plain_6_plaeghy0s(IL64(2), x_149[((NI64)(i2_4 + c_20))], y2_4);
                    v_22 = plain_6_plaeghy0s(IL64(0), v_22, X60Qx_210);
                    NI64 X60Qx_211 = plain_6_plaeghy0s(IL64(2), x_149[((NI64)(i3_4 + c_20))], y3_4);
                    v_22 = plain_6_plaeghy0s(IL64(0), v_22, X60Qx_211);
                    z_102[((NI64)(at_26 + c_20))] = v_22;
                    c_20 = ((NI64)(c_20 + IL64(1)));}
                  if (!(c_20 < many_4)) break;}}
              ;
              XC2QXB4Qlx_7: ;
              i_30 = ((NI64)(i3_4 + (*p_101).xc_0));
              j_28 = ((NI64)(j_28 + ((NI64)(IL64(4) * (*p_101).yr_0))));
              k_25 = ((NI64)(k_25 + IL64(4)));}
            if (!(((NI64)(k_25 + IL64(4))) <= (*p_101).k_0)) break;}}
        ;
        XC2QXB4Qlx_5: ;
        if  (k_25 < (*p_101).k_0) {
          while  (NIM_TRUE) {
            {
              NI64 y0_9 = y_101[j_28];
              c_20 = IL64(0);
              if  (c_20 < many_4) {
                while  (NIM_TRUE) {
                  {
                    NI64 X60Qx_212 = plain_6_plaeghy0s(IL64(2), x_149[((NI64)(i_30 + c_20))], y0_9);
                    NI64 X60Qx_213 = plain_6_plaeghy0s(IL64(0), z_102[((NI64)(at_26 + c_20))], X60Qx_212);
                    z_102[((NI64)(at_26 + c_20))] = X60Qx_213;
                    c_20 = ((NI64)(c_20 + IL64(1)));}
                  if (!(c_20 < many_4)) break;}}
              ;
              XC2QXB4Qlx_11: ;
              i_30 = ((NI64)(i_30 + (*p_101).xc_0));
              j_28 = ((NI64)(j_28 + (*p_101).yr_0));
              k_25 = ((NI64)(k_25 + IL64(1)));}
            if (!(k_25 < (*p_101).k_0)) break;}}
        ;
        XC2QXB4Qlx_9: ;
        start_8 = ((NI64)(start_8 + many_4));}
      if (!(start_8 < (*p_101).n_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;}
N_NOINLINE void sumsOfRows_0_I6eue641_proukbwr2(MatPlan_0_proukbwr2* p_102, NI64 t_72, NI64* x_150, NI64* y_102, NI64* z_103, NI64 none_99){
  NI64 m_19 = (*p_102).m_0;
  NI64 r_16 = IL64(0);
  if  (r_16 < (*p_102).n_0) {
    while  (NIM_TRUE) {
      {
        NI64 X60Qx_214;
        if  (NIM_TRUE) {
          {
            X60Qx_214 = ((NI64)((*p_102).n_0 - r_16));}}
        else {
          {
            X60Qx_214 = IL64(1);}}
        ;
        NI64 left_4 = X60Qx_214;
        NI64* X60Qx_215 = getQ_8_Ii9b88k_ans73xenm((&(*p_102).xs_0), t_72);
        NI64 first_4 = ((NI64)((*X60Qx_215) + ((NI64)(r_16 * (*p_102).xr_0))));
        NI64 row_8 = ((NI64)(((NI64)(((NI64)(t_72 * (*p_102).n_0)) + r_16)) * m_19));
        NI64 c_21 = IL64(0);
        if  (IL64(5) <= left_4) {
          {
            NI64 d1_8 = (*p_102).xr_0;
            NI64 d2_8 = ((NI64)(IL64(2) * (*p_102).xr_0));
            NI64 d3_8 = ((NI64)(IL64(3) * (*p_102).xr_0));
            NI64 d4_4 = ((NI64)(IL64(4) * (*p_102).xr_0));
            NI64 X60Qx_216;
            if  (IL64(5) < left_4) {
              {
                X60Qx_216 = ((NI64)(IL64(5) * (*p_102).xr_0));}}
            else {
              {
                X60Qx_216 = IL64(0);}}
            ;
            NI64 d5_4 = X60Qx_216;
            NI64 X60Qx_217;
            if  (IL64(6) < left_4) {
              {
                X60Qx_217 = ((NI64)(IL64(6) * (*p_102).xr_0));}}
            else {
              {
                X60Qx_217 = IL64(0);}}
            ;
            NI64 d6_4 = X60Qx_217;
            NI64 X60Qx_218;
            if  (IL64(7) < left_4) {
              {
                X60Qx_218 = ((NI64)(IL64(7) * (*p_102).xr_0));}}
            else {
              {
                X60Qx_218 = IL64(0);}}
            ;
            NI64 d7_4 = X60Qx_218;
            if  (c_21 < m_19) {
              while  (NIM_TRUE) {
                {
                  NI64 i_31 = first_4;
                  NI64* X60Qx_219 = getQ_8_Ii9b88k_ans73xenm((&(*p_102).ys_0), t_72);
                  NI64 j_29 = ((NI64)((*X60Qx_219) + ((NI64)(c_21 * (*p_102).yc_0))));
                  NI64 s0_16 = none_99;
                  NI64 s1_12 = none_99;
                  NI64 s2_8 = none_99;
                  NI64 s3_8 = none_99;
                  NI64 s4_4 = none_99;
                  NI64 s5_4 = none_99;
                  NI64 s6_4 = none_99;
                  NI64 s7_4 = none_99;
                  NI64 k_26 = IL64(0);
                  if  (k_26 < (*p_102).k_0) {
                    while  (NIM_TRUE) {
                      {
                        NI64 v_23 = y_102[j_29];
                        NI64 X60Qx_220 = plain_6_plaeghy0s(IL64(2), x_150[i_31], v_23);
                        s0_16 = plain_6_plaeghy0s(IL64(0), s0_16, X60Qx_220);
                        NI64 X60Qx_221 = plain_6_plaeghy0s(IL64(2), x_150[((NI64)(i_31 + d1_8))], v_23);
                        s1_12 = plain_6_plaeghy0s(IL64(0), s1_12, X60Qx_221);
                        NI64 X60Qx_222 = plain_6_plaeghy0s(IL64(2), x_150[((NI64)(i_31 + d2_8))], v_23);
                        s2_8 = plain_6_plaeghy0s(IL64(0), s2_8, X60Qx_222);
                        NI64 X60Qx_223 = plain_6_plaeghy0s(IL64(2), x_150[((NI64)(i_31 + d3_8))], v_23);
                        s3_8 = plain_6_plaeghy0s(IL64(0), s3_8, X60Qx_223);
                        NI64 X60Qx_224 = plain_6_plaeghy0s(IL64(2), x_150[((NI64)(i_31 + d4_4))], v_23);
                        s4_4 = plain_6_plaeghy0s(IL64(0), s4_4, X60Qx_224);
                        NI64 X60Qx_225 = plain_6_plaeghy0s(IL64(2), x_150[((NI64)(i_31 + d5_4))], v_23);
                        s5_4 = plain_6_plaeghy0s(IL64(0), s5_4, X60Qx_225);
                        NI64 X60Qx_226 = plain_6_plaeghy0s(IL64(2), x_150[((NI64)(i_31 + d6_4))], v_23);
                        s6_4 = plain_6_plaeghy0s(IL64(0), s6_4, X60Qx_226);
                        NI64 X60Qx_227 = plain_6_plaeghy0s(IL64(2), x_150[((NI64)(i_31 + d7_4))], v_23);
                        s7_4 = plain_6_plaeghy0s(IL64(0), s7_4, X60Qx_227);
                        i_31 = ((NI64)(i_31 + (*p_102).xc_0));
                        j_29 = ((NI64)(j_29 + (*p_102).yr_0));
                        k_26 = ((NI64)(k_26 + IL64(1)));}
                      if (!(k_26 < (*p_102).k_0)) break;}}
                  ;
                  XC2QXB4Qlx_5: ;
                  z_103[((NI64)(row_8 + c_21))] = s0_16;
                  z_103[((NI64)(((NI64)(row_8 + m_19)) + c_21))] = s1_12;
                  z_103[((NI64)(((NI64)(row_8 + ((NI64)(IL64(2) * m_19)))) + c_21))] = s2_8;
                  z_103[((NI64)(((NI64)(row_8 + ((NI64)(IL64(3) * m_19)))) + c_21))] = s3_8;
                  z_103[((NI64)(((NI64)(row_8 + ((NI64)(IL64(4) * m_19)))) + c_21))] = s4_4;
                  if  (IL64(5) < left_4) {
                    {
                      z_103[((NI64)(((NI64)(row_8 + ((NI64)(IL64(5) * m_19)))) + c_21))] = s5_4;}}
                  ;
                  if  (IL64(6) < left_4) {
                    {
                      z_103[((NI64)(((NI64)(row_8 + ((NI64)(IL64(6) * m_19)))) + c_21))] = s6_4;}}
                  ;
                  if  (IL64(7) < left_4) {
                    {
                      z_103[((NI64)(((NI64)(row_8 + ((NI64)(IL64(7) * m_19)))) + c_21))] = s7_4;}}
                  ;
                  c_21 = ((NI64)(c_21 + IL64(1)));}
                if (!(c_21 < m_19)) break;}}
            ;
            XC2QXB4Qlx_3: ;
            r_16 = ((NI64)(r_16 + IL64(8)));}}
        else {
          {
            if  (IL64(3) <= left_4) {
              {
                NI64 d1_9 = (*p_102).xr_0;
                NI64 d2_9 = ((NI64)(IL64(2) * (*p_102).xr_0));
                NI64 X60Qx_228;
                if  (IL64(3) < left_4) {
                  {
                    X60Qx_228 = ((NI64)(IL64(3) * (*p_102).xr_0));}}
                else {
                  {
                    X60Qx_228 = IL64(0);}}
                ;
                NI64 d3_9 = X60Qx_228;
                if  (c_21 < m_19) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_32 = first_4;
                      NI64* X60Qx_229 = getQ_8_Ii9b88k_ans73xenm((&(*p_102).ys_0), t_72);
                      NI64 j_30 = ((NI64)((*X60Qx_229) + ((NI64)(c_21 * (*p_102).yc_0))));
                      NI64 s0_17 = none_99;
                      NI64 s1_13 = none_99;
                      NI64 s2_9 = none_99;
                      NI64 s3_9 = none_99;
                      NI64 k_27 = IL64(0);
                      if  (k_27 < (*p_102).k_0) {
                        while  (NIM_TRUE) {
                          {
                            NI64 v_24 = y_102[j_30];
                            NI64 X60Qx_230 = plain_6_plaeghy0s(IL64(2), x_150[i_32], v_24);
                            s0_17 = plain_6_plaeghy0s(IL64(0), s0_17, X60Qx_230);
                            NI64 X60Qx_231 = plain_6_plaeghy0s(IL64(2), x_150[((NI64)(i_32 + d1_9))], v_24);
                            s1_13 = plain_6_plaeghy0s(IL64(0), s1_13, X60Qx_231);
                            NI64 X60Qx_232 = plain_6_plaeghy0s(IL64(2), x_150[((NI64)(i_32 + d2_9))], v_24);
                            s2_9 = plain_6_plaeghy0s(IL64(0), s2_9, X60Qx_232);
                            NI64 X60Qx_233 = plain_6_plaeghy0s(IL64(2), x_150[((NI64)(i_32 + d3_9))], v_24);
                            s3_9 = plain_6_plaeghy0s(IL64(0), s3_9, X60Qx_233);
                            i_32 = ((NI64)(i_32 + (*p_102).xc_0));
                            j_30 = ((NI64)(j_30 + (*p_102).yr_0));
                            k_27 = ((NI64)(k_27 + IL64(1)));}
                          if (!(k_27 < (*p_102).k_0)) break;}}
                      ;
                      XC2QXB4Qlx_9: ;
                      z_103[((NI64)(row_8 + c_21))] = s0_17;
                      z_103[((NI64)(((NI64)(row_8 + m_19)) + c_21))] = s1_13;
                      z_103[((NI64)(((NI64)(row_8 + ((NI64)(IL64(2) * m_19)))) + c_21))] = s2_9;
                      if  (IL64(3) < left_4) {
                        {
                          z_103[((NI64)(((NI64)(row_8 + ((NI64)(IL64(3) * m_19)))) + c_21))] = s3_9;}}
                      ;
                      c_21 = ((NI64)(c_21 + IL64(1)));}
                    if (!(c_21 < m_19)) break;}}
                ;
                XC2QXB4Qlx_7: ;
                r_16 = ((NI64)(r_16 + IL64(4)));}}
            else {
              {
                if  (left_4 == IL64(2)) {
                  {
                    if  (c_21 < m_19) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_33 = first_4;
                          NI64* X60Qx_234 = getQ_8_Ii9b88k_ans73xenm((&(*p_102).ys_0), t_72);
                          NI64 j_31 = ((NI64)((*X60Qx_234) + ((NI64)(c_21 * (*p_102).yc_0))));
                          NI64 s0_18 = none_99;
                          NI64 s1_14 = none_99;
                          NI64 k_28 = IL64(0);
                          if  (k_28 < (*p_102).k_0) {
                            while  (NIM_TRUE) {
                              {
                                NI64 v_25 = y_102[j_31];
                                NI64 X60Qx_235 = plain_6_plaeghy0s(IL64(2), x_150[i_33], v_25);
                                s0_18 = plain_6_plaeghy0s(IL64(0), s0_18, X60Qx_235);
                                NI64 X60Qx_236 = plain_6_plaeghy0s(IL64(2), x_150[((NI64)(i_33 + (*p_102).xr_0))], v_25);
                                s1_14 = plain_6_plaeghy0s(IL64(0), s1_14, X60Qx_236);
                                i_33 = ((NI64)(i_33 + (*p_102).xc_0));
                                j_31 = ((NI64)(j_31 + (*p_102).yr_0));
                                k_28 = ((NI64)(k_28 + IL64(1)));}
                              if (!(k_28 < (*p_102).k_0)) break;}}
                          ;
                          XC2QXB4Qlx_13: ;
                          z_103[((NI64)(row_8 + c_21))] = s0_18;
                          z_103[((NI64)(((NI64)(row_8 + m_19)) + c_21))] = s1_14;
                          c_21 = ((NI64)(c_21 + IL64(1)));}
                        if (!(c_21 < m_19)) break;}}
                    ;
                    XC2QXB4Qlx_11: ;
                    r_16 = ((NI64)(r_16 + IL64(2)));}}
                else {
                  {
                    if  (c_21 < m_19) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_34 = first_4;
                          NI64* X60Qx_237 = getQ_8_Ii9b88k_ans73xenm((&(*p_102).ys_0), t_72);
                          NI64 j_32 = ((NI64)((*X60Qx_237) + ((NI64)(c_21 * (*p_102).yc_0))));
                          NI64 s0_19 = none_99;
                          NI64 k_29 = IL64(0);
                          if  (k_29 < (*p_102).k_0) {
                            while  (NIM_TRUE) {
                              {
                                NI64 X60Qx_238 = plain_6_plaeghy0s(IL64(2), x_150[i_34], y_102[j_32]);
                                s0_19 = plain_6_plaeghy0s(IL64(0), s0_19, X60Qx_238);
                                i_34 = ((NI64)(i_34 + (*p_102).xc_0));
                                j_32 = ((NI64)(j_32 + (*p_102).yr_0));
                                k_29 = ((NI64)(k_29 + IL64(1)));}
                              if (!(k_29 < (*p_102).k_0)) break;}}
                          ;
                          XC2QXB4Qlx_17: ;
                          z_103[((NI64)(row_8 + c_21))] = s0_19;
                          c_21 = ((NI64)(c_21 + IL64(1)));}
                        if (!(c_21 < m_19)) break;}}
                    ;
                    XC2QXB4Qlx_15: ;
                    r_16 = ((NI64)(r_16 + IL64(1)));}}
                ;}}
            ;}}
        ;}
      if (!(r_16 < (*p_102).n_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;}
void turned_0_Inokzys_proukbwr2(MatPlan_0_proukbwr2* p_103, NI64 t_73, NI64* x_151, NI64* y_103, NI64* z_104, NI64 none_100){
  NI64* X60Qx_239 = getQ_8_Ii9b88k_ans73xenm((&(*p_103).ys_0), t_73);
  seq_0_Iotb7mc_alg6wab0a X60Qx_240 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
    .a = {
      (*X60Qx_239)}}
  );
  NI64* X60Qx_241 = getQ_8_Ii9b88k_ans73xenm((&(*p_103).xs_0), t_73);
  seq_0_Iotb7mc_alg6wab0a X60Qx_242 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
    .a = {
      (*X60Qx_241)}}
  );
  seq_0_Iotb7mc_alg6wab0a X60Qtmp_6 = X60Qx_240;
  seq_0_Iotb7mc_alg6wab0a X60Qtmp_7 = X60Qx_242;
  MatPlan_0_proukbwr2 q_4 = (MatPlan_0_proukbwr2){
    .xs_0 = X60Qtmp_6, .ys_0 = X60Qtmp_7, .n_0 = (*p_103).m_0, .k_0 = (*p_103).k_0, .m_0 = (*p_103).n_0, .xr_0 = (*p_103).yc_0, .xc_0 = (*p_103).yr_0, .yr_0 = (*p_103).xc_0, .yc_0 = (*p_103).xr_0}
  ;
  seq_0_Iotb7mc_alg6wab0a held_4 = unwritten_0_Ihbfpnn_cpuy20tdr1(((NI64)((*p_103).n_0 * (*p_103).m_0)), NIM_FALSE);
  NI64* w_4 = rowToWrite_0_I3xxjs31_cpuy20tdr1((&held_4));
  rowsTogether_0_Icrryf1_proukbwr2((&q_4), IL64(0), IL64(0), y_103, x_151, w_4, none_100);
  NI64 base_18 = ((NI64)(((NI64)(t_73 * (*p_103).n_0)) * (*p_103).m_0));
  NI64 r_17 = IL64(0);
  if  (r_17 < (*p_103).n_0) {
    while  (NIM_TRUE) {
      {
        NI64 c_22 = IL64(0);
        if  (c_22 < (*p_103).m_0) {
          while  (NIM_TRUE) {
            {
              z_104[((NI64)(((NI64)(base_18 + ((NI64)(r_17 * (*p_103).m_0)))) + c_22))] = w_4[((NI64)(((NI64)(c_22 * (*p_103).n_0)) + r_17))];
              c_22 = ((NI64)(c_22 + IL64(1)));}
            if (!(c_22 < (*p_103).m_0)) break;}}
        ;
        XC2QXB4Qlx_3: ;
        r_17 = ((NI64)(r_17 + IL64(1)));}
      if (!(r_17 < (*p_103).n_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  eQdestroy_1_Iez2nr5_alg6wab0a(held_4);
  eQdestroyQ_SX4datX50lanX2e0X2eproukbwr2_0_proukbwr2((&q_4));}
N_NOINLINE void rowsTogether_0_Icrryf1_proukbwr2(MatPlan_0_proukbwr2* p_104, NI64 t_74, NI64 base_19, NI64* x_152, NI64* y_104, NI64* z_105, NI64 none_101){
  NI64 m_20 = (*p_104).m_0;
  NI64 c_23 = IL64(0);
  if  (c_23 < ((NI64)((*p_104).n_0 * m_20))) {
    while  (NIM_TRUE) {
      {
        z_105[((NI64)(base_19 + c_23))] = none_101;
        c_23 = ((NI64)(c_23 + IL64(1)));}
      if (!(c_23 < ((NI64)((*p_104).n_0 * m_20)))) break;}}
  ;
  XC2QXB4Qlx_1: ;
  NI64 start_9 = IL64(0);
  if  (start_9 < (*p_104).k_0) {
    while  (NIM_TRUE) {
      {
        NI64 stop_4 = min_3_sysvq0asl(((NI64)(start_9 + ((NI64)IL64(64)))), (*p_104).k_0);
        NI64 r_18 = IL64(0);
        if  (r_18 < (*p_104).n_0) {
          while  (NIM_TRUE) {
            {
              NI64 row_9 = ((NI64)(base_19 + ((NI64)(r_18 * m_20))));
              NI64* X60Qx_243 = getQ_8_Ii9b88k_ans73xenm((&(*p_104).xs_0), t_74);
              NI64 i_35 = ((NI64)(((NI64)((*X60Qx_243) + ((NI64)(r_18 * (*p_104).xr_0)))) + ((NI64)(start_9 * (*p_104).xc_0))));
              NI64* X60Qx_244 = getQ_8_Ii9b88k_ans73xenm((&(*p_104).ys_0), t_74);
              NI64 j_33 = ((NI64)((*X60Qx_244) + ((NI64)(start_9 * (*p_104).yr_0))));
              NI64 k_30 = start_9;
              if  (((NI64)(k_30 + IL64(4))) <= stop_4) {
                while  (NIM_TRUE) {
                  {
                    NI64 x0_8 = x_152[i_35];
                    NI64 x1_4 = x_152[((NI64)(i_35 + (*p_104).xc_0))];
                    NI64 x2_4 = x_152[((NI64)(i_35 + ((NI64)(IL64(2) * (*p_104).xc_0))))];
                    NI64 x3_4 = x_152[((NI64)(i_35 + ((NI64)(IL64(3) * (*p_104).xc_0))))];
                    NI64 j1_4 = ((NI64)(j_33 + (*p_104).yr_0));
                    NI64 j2_4 = ((NI64)(j1_4 + (*p_104).yr_0));
                    NI64 j3_4 = ((NI64)(j2_4 + (*p_104).yr_0));
                    c_23 = IL64(0);
                    if  (c_23 < m_20) {
                      while  (NIM_TRUE) {
                        {
                          NI64 v_26 = z_105[((NI64)(row_9 + c_23))];
                          NI64 X60Qx_245 = plain_6_plaeghy0s(IL64(2), x0_8, y_104[((NI64)(j_33 + c_23))]);
                          v_26 = plain_6_plaeghy0s(IL64(0), v_26, X60Qx_245);
                          NI64 X60Qx_246 = plain_6_plaeghy0s(IL64(2), x1_4, y_104[((NI64)(j1_4 + c_23))]);
                          v_26 = plain_6_plaeghy0s(IL64(0), v_26, X60Qx_246);
                          NI64 X60Qx_247 = plain_6_plaeghy0s(IL64(2), x2_4, y_104[((NI64)(j2_4 + c_23))]);
                          v_26 = plain_6_plaeghy0s(IL64(0), v_26, X60Qx_247);
                          NI64 X60Qx_248 = plain_6_plaeghy0s(IL64(2), x3_4, y_104[((NI64)(j3_4 + c_23))]);
                          v_26 = plain_6_plaeghy0s(IL64(0), v_26, X60Qx_248);
                          z_105[((NI64)(row_9 + c_23))] = v_26;
                          c_23 = ((NI64)(c_23 + IL64(1)));}
                        if (!(c_23 < m_20)) break;}}
                    ;
                    XC2QXB4Qlx_9: ;
                    i_35 = ((NI64)(i_35 + ((NI64)(IL64(4) * (*p_104).xc_0))));
                    j_33 = ((NI64)(j3_4 + (*p_104).yr_0));
                    k_30 = ((NI64)(k_30 + IL64(4)));}
                  if (!(((NI64)(k_30 + IL64(4))) <= stop_4)) break;}}
              ;
              XC2QXB4Qlx_7: ;
              if  (k_30 < stop_4) {
                while  (NIM_TRUE) {
                  {
                    NI64 x0_9 = x_152[i_35];
                    c_23 = IL64(0);
                    if  (c_23 < m_20) {
                      while  (NIM_TRUE) {
                        {
                          NI64 X60Qx_249 = plain_6_plaeghy0s(IL64(2), x0_9, y_104[((NI64)(j_33 + c_23))]);
                          NI64 X60Qx_250 = plain_6_plaeghy0s(IL64(0), z_105[((NI64)(row_9 + c_23))], X60Qx_249);
                          z_105[((NI64)(row_9 + c_23))] = X60Qx_250;
                          c_23 = ((NI64)(c_23 + IL64(1)));}
                        if (!(c_23 < m_20)) break;}}
                    ;
                    XC2QXB4Qlx_13: ;
                    i_35 = ((NI64)(i_35 + (*p_104).xc_0));
                    j_33 = ((NI64)(j_33 + (*p_104).yr_0));
                    k_30 = ((NI64)(k_30 + IL64(1)));}
                  if (!(k_30 < stop_4)) break;}}
              ;
              XC2QXB4Qlx_11: ;
              r_18 = ((NI64)(r_18 + IL64(1)));}
            if (!(r_18 < (*p_104).n_0)) break;}}
        ;
        XC2QXB4Qlx_5: ;
        start_9 = stop_4;}
      if (!(start_9 < (*p_104).k_0)) break;}}
  ;
  XC2QXB4Qlx_3: ;}
N_NOINLINE void sumsTogether_0_I68rpa91_proukbwr2(MatPlan_0_proukbwr2* p_105, NI64 t_75, NU8* x_153, NU8* y_105, NU8* z_106, NU8 none_102){
  NI64 start_10 = IL64(0);
  if  (start_10 < (*p_105).n_0) {
    while  (NIM_TRUE) {
      {
        NI64 many_5 = min_3_sysvq0asl(((NI64)IL64(1024)), ((NI64)((*p_105).n_0 - start_10)));
        NI64 at_27 = ((NI64)(((NI64)(t_75 * (*p_105).n_0)) + start_10));
        NI64 c_24 = IL64(0);
        if  (c_24 < many_5) {
          while  (NIM_TRUE) {
            {
              z_106[((NI64)(at_27 + c_24))] = none_102;
              c_24 = ((NI64)(c_24 + IL64(1)));}
            if (!(c_24 < many_5)) break;}}
        ;
        XC2QXB4Qlx_3: ;
        NI64* X60Qx_251 = getQ_8_Ii9b88k_ans73xenm((&(*p_105).xs_0), t_75);
        NI64 i_36 = ((NI64)((*X60Qx_251) + start_10));
        NI64* X60Qx_252 = getQ_8_Ii9b88k_ans73xenm((&(*p_105).ys_0), t_75);
        NI64 j_34 = (*X60Qx_252);
        NI64 k_31 = IL64(0);
        if  (((NI64)(k_31 + IL64(4))) <= (*p_105).k_0) {
          while  (NIM_TRUE) {
            {
              NU8 y0_10 = y_105[j_34];
              NU8 y1_5 = y_105[((NI64)(j_34 + (*p_105).yr_0))];
              NU8 y2_5 = y_105[((NI64)(j_34 + ((NI64)(IL64(2) * (*p_105).yr_0))))];
              NU8 y3_5 = y_105[((NI64)(j_34 + ((NI64)(IL64(3) * (*p_105).yr_0))))];
              NI64 i1_5 = ((NI64)(i_36 + (*p_105).xc_0));
              NI64 i2_5 = ((NI64)(i1_5 + (*p_105).xc_0));
              NI64 i3_5 = ((NI64)(i2_5 + (*p_105).xc_0));
              c_24 = IL64(0);
              if  (c_24 < many_5) {
                while  (NIM_TRUE) {
                  {
                    NU8 v_27 = z_106[((NI64)(at_27 + c_24))];
                    NU8 X60Qx_253 = plain_7_plaeghy0s(IL64(2), x_153[((NI64)(i_36 + c_24))], y0_10);
                    v_27 = plain_7_plaeghy0s(IL64(0), v_27, X60Qx_253);
                    NU8 X60Qx_254 = plain_7_plaeghy0s(IL64(2), x_153[((NI64)(i1_5 + c_24))], y1_5);
                    v_27 = plain_7_plaeghy0s(IL64(0), v_27, X60Qx_254);
                    NU8 X60Qx_255 = plain_7_plaeghy0s(IL64(2), x_153[((NI64)(i2_5 + c_24))], y2_5);
                    v_27 = plain_7_plaeghy0s(IL64(0), v_27, X60Qx_255);
                    NU8 X60Qx_256 = plain_7_plaeghy0s(IL64(2), x_153[((NI64)(i3_5 + c_24))], y3_5);
                    v_27 = plain_7_plaeghy0s(IL64(0), v_27, X60Qx_256);
                    z_106[((NI64)(at_27 + c_24))] = v_27;
                    c_24 = ((NI64)(c_24 + IL64(1)));}
                  if (!(c_24 < many_5)) break;}}
              ;
              XC2QXB4Qlx_7: ;
              i_36 = ((NI64)(i3_5 + (*p_105).xc_0));
              j_34 = ((NI64)(j_34 + ((NI64)(IL64(4) * (*p_105).yr_0))));
              k_31 = ((NI64)(k_31 + IL64(4)));}
            if (!(((NI64)(k_31 + IL64(4))) <= (*p_105).k_0)) break;}}
        ;
        XC2QXB4Qlx_5: ;
        if  (k_31 < (*p_105).k_0) {
          while  (NIM_TRUE) {
            {
              NU8 y0_11 = y_105[j_34];
              c_24 = IL64(0);
              if  (c_24 < many_5) {
                while  (NIM_TRUE) {
                  {
                    NU8 X60Qx_257 = plain_7_plaeghy0s(IL64(2), x_153[((NI64)(i_36 + c_24))], y0_11);
                    NU8 X60Qx_258 = plain_7_plaeghy0s(IL64(0), z_106[((NI64)(at_27 + c_24))], X60Qx_257);
                    z_106[((NI64)(at_27 + c_24))] = X60Qx_258;
                    c_24 = ((NI64)(c_24 + IL64(1)));}
                  if (!(c_24 < many_5)) break;}}
              ;
              XC2QXB4Qlx_11: ;
              i_36 = ((NI64)(i_36 + (*p_105).xc_0));
              j_34 = ((NI64)(j_34 + (*p_105).yr_0));
              k_31 = ((NI64)(k_31 + IL64(1)));}
            if (!(k_31 < (*p_105).k_0)) break;}}
        ;
        XC2QXB4Qlx_9: ;
        start_10 = ((NI64)(start_10 + many_5));}
      if (!(start_10 < (*p_105).n_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;}
N_NOINLINE void sumsOfRows_0_Iq05l18_proukbwr2(MatPlan_0_proukbwr2* p_106, NI64 t_76, NU8* x_154, NU8* y_106, NU8* z_107, NU8 none_103){
  NI64 m_21 = (*p_106).m_0;
  NI64 r_19 = IL64(0);
  if  (r_19 < (*p_106).n_0) {
    while  (NIM_TRUE) {
      {
        NI64 X60Qx_259;
        if  (NIM_TRUE) {
          {
            X60Qx_259 = ((NI64)((*p_106).n_0 - r_19));}}
        else {
          {
            X60Qx_259 = IL64(1);}}
        ;
        NI64 left_5 = X60Qx_259;
        NI64* X60Qx_260 = getQ_8_Ii9b88k_ans73xenm((&(*p_106).xs_0), t_76);
        NI64 first_5 = ((NI64)((*X60Qx_260) + ((NI64)(r_19 * (*p_106).xr_0))));
        NI64 row_10 = ((NI64)(((NI64)(((NI64)(t_76 * (*p_106).n_0)) + r_19)) * m_21));
        NI64 c_25 = IL64(0);
        if  (IL64(5) <= left_5) {
          {
            NI64 d1_10 = (*p_106).xr_0;
            NI64 d2_10 = ((NI64)(IL64(2) * (*p_106).xr_0));
            NI64 d3_10 = ((NI64)(IL64(3) * (*p_106).xr_0));
            NI64 d4_5 = ((NI64)(IL64(4) * (*p_106).xr_0));
            NI64 X60Qx_261;
            if  (IL64(5) < left_5) {
              {
                X60Qx_261 = ((NI64)(IL64(5) * (*p_106).xr_0));}}
            else {
              {
                X60Qx_261 = IL64(0);}}
            ;
            NI64 d5_5 = X60Qx_261;
            NI64 X60Qx_262;
            if  (IL64(6) < left_5) {
              {
                X60Qx_262 = ((NI64)(IL64(6) * (*p_106).xr_0));}}
            else {
              {
                X60Qx_262 = IL64(0);}}
            ;
            NI64 d6_5 = X60Qx_262;
            NI64 X60Qx_263;
            if  (IL64(7) < left_5) {
              {
                X60Qx_263 = ((NI64)(IL64(7) * (*p_106).xr_0));}}
            else {
              {
                X60Qx_263 = IL64(0);}}
            ;
            NI64 d7_5 = X60Qx_263;
            if  (c_25 < m_21) {
              while  (NIM_TRUE) {
                {
                  NI64 i_37 = first_5;
                  NI64* X60Qx_264 = getQ_8_Ii9b88k_ans73xenm((&(*p_106).ys_0), t_76);
                  NI64 j_35 = ((NI64)((*X60Qx_264) + ((NI64)(c_25 * (*p_106).yc_0))));
                  NU8 s0_20 = none_103;
                  NU8 s1_15 = none_103;
                  NU8 s2_10 = none_103;
                  NU8 s3_10 = none_103;
                  NU8 s4_5 = none_103;
                  NU8 s5_5 = none_103;
                  NU8 s6_5 = none_103;
                  NU8 s7_5 = none_103;
                  NI64 k_32 = IL64(0);
                  if  (k_32 < (*p_106).k_0) {
                    while  (NIM_TRUE) {
                      {
                        NU8 v_28 = y_106[j_35];
                        NU8 X60Qx_265 = plain_7_plaeghy0s(IL64(2), x_154[i_37], v_28);
                        s0_20 = plain_7_plaeghy0s(IL64(0), s0_20, X60Qx_265);
                        NU8 X60Qx_266 = plain_7_plaeghy0s(IL64(2), x_154[((NI64)(i_37 + d1_10))], v_28);
                        s1_15 = plain_7_plaeghy0s(IL64(0), s1_15, X60Qx_266);
                        NU8 X60Qx_267 = plain_7_plaeghy0s(IL64(2), x_154[((NI64)(i_37 + d2_10))], v_28);
                        s2_10 = plain_7_plaeghy0s(IL64(0), s2_10, X60Qx_267);
                        NU8 X60Qx_268 = plain_7_plaeghy0s(IL64(2), x_154[((NI64)(i_37 + d3_10))], v_28);
                        s3_10 = plain_7_plaeghy0s(IL64(0), s3_10, X60Qx_268);
                        NU8 X60Qx_269 = plain_7_plaeghy0s(IL64(2), x_154[((NI64)(i_37 + d4_5))], v_28);
                        s4_5 = plain_7_plaeghy0s(IL64(0), s4_5, X60Qx_269);
                        NU8 X60Qx_270 = plain_7_plaeghy0s(IL64(2), x_154[((NI64)(i_37 + d5_5))], v_28);
                        s5_5 = plain_7_plaeghy0s(IL64(0), s5_5, X60Qx_270);
                        NU8 X60Qx_271 = plain_7_plaeghy0s(IL64(2), x_154[((NI64)(i_37 + d6_5))], v_28);
                        s6_5 = plain_7_plaeghy0s(IL64(0), s6_5, X60Qx_271);
                        NU8 X60Qx_272 = plain_7_plaeghy0s(IL64(2), x_154[((NI64)(i_37 + d7_5))], v_28);
                        s7_5 = plain_7_plaeghy0s(IL64(0), s7_5, X60Qx_272);
                        i_37 = ((NI64)(i_37 + (*p_106).xc_0));
                        j_35 = ((NI64)(j_35 + (*p_106).yr_0));
                        k_32 = ((NI64)(k_32 + IL64(1)));}
                      if (!(k_32 < (*p_106).k_0)) break;}}
                  ;
                  XC2QXB4Qlx_5: ;
                  z_107[((NI64)(row_10 + c_25))] = s0_20;
                  z_107[((NI64)(((NI64)(row_10 + m_21)) + c_25))] = s1_15;
                  z_107[((NI64)(((NI64)(row_10 + ((NI64)(IL64(2) * m_21)))) + c_25))] = s2_10;
                  z_107[((NI64)(((NI64)(row_10 + ((NI64)(IL64(3) * m_21)))) + c_25))] = s3_10;
                  z_107[((NI64)(((NI64)(row_10 + ((NI64)(IL64(4) * m_21)))) + c_25))] = s4_5;
                  if  (IL64(5) < left_5) {
                    {
                      z_107[((NI64)(((NI64)(row_10 + ((NI64)(IL64(5) * m_21)))) + c_25))] = s5_5;}}
                  ;
                  if  (IL64(6) < left_5) {
                    {
                      z_107[((NI64)(((NI64)(row_10 + ((NI64)(IL64(6) * m_21)))) + c_25))] = s6_5;}}
                  ;
                  if  (IL64(7) < left_5) {
                    {
                      z_107[((NI64)(((NI64)(row_10 + ((NI64)(IL64(7) * m_21)))) + c_25))] = s7_5;}}
                  ;
                  c_25 = ((NI64)(c_25 + IL64(1)));}
                if (!(c_25 < m_21)) break;}}
            ;
            XC2QXB4Qlx_3: ;
            r_19 = ((NI64)(r_19 + IL64(8)));}}
        else {
          {
            if  (IL64(3) <= left_5) {
              {
                NI64 d1_11 = (*p_106).xr_0;
                NI64 d2_11 = ((NI64)(IL64(2) * (*p_106).xr_0));
                NI64 X60Qx_273;
                if  (IL64(3) < left_5) {
                  {
                    X60Qx_273 = ((NI64)(IL64(3) * (*p_106).xr_0));}}
                else {
                  {
                    X60Qx_273 = IL64(0);}}
                ;
                NI64 d3_11 = X60Qx_273;
                if  (c_25 < m_21) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_38 = first_5;
                      NI64* X60Qx_274 = getQ_8_Ii9b88k_ans73xenm((&(*p_106).ys_0), t_76);
                      NI64 j_36 = ((NI64)((*X60Qx_274) + ((NI64)(c_25 * (*p_106).yc_0))));
                      NU8 s0_21 = none_103;
                      NU8 s1_16 = none_103;
                      NU8 s2_11 = none_103;
                      NU8 s3_11 = none_103;
                      NI64 k_33 = IL64(0);
                      if  (k_33 < (*p_106).k_0) {
                        while  (NIM_TRUE) {
                          {
                            NU8 v_29 = y_106[j_36];
                            NU8 X60Qx_275 = plain_7_plaeghy0s(IL64(2), x_154[i_38], v_29);
                            s0_21 = plain_7_plaeghy0s(IL64(0), s0_21, X60Qx_275);
                            NU8 X60Qx_276 = plain_7_plaeghy0s(IL64(2), x_154[((NI64)(i_38 + d1_11))], v_29);
                            s1_16 = plain_7_plaeghy0s(IL64(0), s1_16, X60Qx_276);
                            NU8 X60Qx_277 = plain_7_plaeghy0s(IL64(2), x_154[((NI64)(i_38 + d2_11))], v_29);
                            s2_11 = plain_7_plaeghy0s(IL64(0), s2_11, X60Qx_277);
                            NU8 X60Qx_278 = plain_7_plaeghy0s(IL64(2), x_154[((NI64)(i_38 + d3_11))], v_29);
                            s3_11 = plain_7_plaeghy0s(IL64(0), s3_11, X60Qx_278);
                            i_38 = ((NI64)(i_38 + (*p_106).xc_0));
                            j_36 = ((NI64)(j_36 + (*p_106).yr_0));
                            k_33 = ((NI64)(k_33 + IL64(1)));}
                          if (!(k_33 < (*p_106).k_0)) break;}}
                      ;
                      XC2QXB4Qlx_9: ;
                      z_107[((NI64)(row_10 + c_25))] = s0_21;
                      z_107[((NI64)(((NI64)(row_10 + m_21)) + c_25))] = s1_16;
                      z_107[((NI64)(((NI64)(row_10 + ((NI64)(IL64(2) * m_21)))) + c_25))] = s2_11;
                      if  (IL64(3) < left_5) {
                        {
                          z_107[((NI64)(((NI64)(row_10 + ((NI64)(IL64(3) * m_21)))) + c_25))] = s3_11;}}
                      ;
                      c_25 = ((NI64)(c_25 + IL64(1)));}
                    if (!(c_25 < m_21)) break;}}
                ;
                XC2QXB4Qlx_7: ;
                r_19 = ((NI64)(r_19 + IL64(4)));}}
            else {
              {
                if  (left_5 == IL64(2)) {
                  {
                    if  (c_25 < m_21) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_39 = first_5;
                          NI64* X60Qx_279 = getQ_8_Ii9b88k_ans73xenm((&(*p_106).ys_0), t_76);
                          NI64 j_37 = ((NI64)((*X60Qx_279) + ((NI64)(c_25 * (*p_106).yc_0))));
                          NU8 s0_22 = none_103;
                          NU8 s1_17 = none_103;
                          NI64 k_34 = IL64(0);
                          if  (k_34 < (*p_106).k_0) {
                            while  (NIM_TRUE) {
                              {
                                NU8 v_30 = y_106[j_37];
                                NU8 X60Qx_280 = plain_7_plaeghy0s(IL64(2), x_154[i_39], v_30);
                                s0_22 = plain_7_plaeghy0s(IL64(0), s0_22, X60Qx_280);
                                NU8 X60Qx_281 = plain_7_plaeghy0s(IL64(2), x_154[((NI64)(i_39 + (*p_106).xr_0))], v_30);
                                s1_17 = plain_7_plaeghy0s(IL64(0), s1_17, X60Qx_281);
                                i_39 = ((NI64)(i_39 + (*p_106).xc_0));
                                j_37 = ((NI64)(j_37 + (*p_106).yr_0));
                                k_34 = ((NI64)(k_34 + IL64(1)));}
                              if (!(k_34 < (*p_106).k_0)) break;}}
                          ;
                          XC2QXB4Qlx_13: ;
                          z_107[((NI64)(row_10 + c_25))] = s0_22;
                          z_107[((NI64)(((NI64)(row_10 + m_21)) + c_25))] = s1_17;
                          c_25 = ((NI64)(c_25 + IL64(1)));}
                        if (!(c_25 < m_21)) break;}}
                    ;
                    XC2QXB4Qlx_11: ;
                    r_19 = ((NI64)(r_19 + IL64(2)));}}
                else {
                  {
                    if  (c_25 < m_21) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_40 = first_5;
                          NI64* X60Qx_282 = getQ_8_Ii9b88k_ans73xenm((&(*p_106).ys_0), t_76);
                          NI64 j_38 = ((NI64)((*X60Qx_282) + ((NI64)(c_25 * (*p_106).yc_0))));
                          NU8 s0_23 = none_103;
                          NI64 k_35 = IL64(0);
                          if  (k_35 < (*p_106).k_0) {
                            while  (NIM_TRUE) {
                              {
                                NU8 X60Qx_283 = plain_7_plaeghy0s(IL64(2), x_154[i_40], y_106[j_38]);
                                s0_23 = plain_7_plaeghy0s(IL64(0), s0_23, X60Qx_283);
                                i_40 = ((NI64)(i_40 + (*p_106).xc_0));
                                j_38 = ((NI64)(j_38 + (*p_106).yr_0));
                                k_35 = ((NI64)(k_35 + IL64(1)));}
                              if (!(k_35 < (*p_106).k_0)) break;}}
                          ;
                          XC2QXB4Qlx_17: ;
                          z_107[((NI64)(row_10 + c_25))] = s0_23;
                          c_25 = ((NI64)(c_25 + IL64(1)));}
                        if (!(c_25 < m_21)) break;}}
                    ;
                    XC2QXB4Qlx_15: ;
                    r_19 = ((NI64)(r_19 + IL64(1)));}}
                ;}}
            ;}}
        ;}
      if (!(r_19 < (*p_106).n_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;}
void turned_0_I2fqh8c1_proukbwr2(MatPlan_0_proukbwr2* p_107, NI64 t_77, NU8* x_155, NU8* y_107, NU8* z_108, NU8 none_104){
  NI64* X60Qx_284 = getQ_8_Ii9b88k_ans73xenm((&(*p_107).ys_0), t_77);
  seq_0_Iotb7mc_alg6wab0a X60Qx_285 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
    .a = {
      (*X60Qx_284)}}
  );
  NI64* X60Qx_286 = getQ_8_Ii9b88k_ans73xenm((&(*p_107).xs_0), t_77);
  seq_0_Iotb7mc_alg6wab0a X60Qx_287 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
    .a = {
      (*X60Qx_286)}}
  );
  seq_0_Iotb7mc_alg6wab0a X60Qtmp_8 = X60Qx_285;
  seq_0_Iotb7mc_alg6wab0a X60Qtmp_9 = X60Qx_287;
  MatPlan_0_proukbwr2 q_5 = (MatPlan_0_proukbwr2){
    .xs_0 = X60Qtmp_8, .ys_0 = X60Qtmp_9, .n_0 = (*p_107).m_0, .k_0 = (*p_107).k_0, .m_0 = (*p_107).n_0, .xr_0 = (*p_107).yc_0, .xc_0 = (*p_107).yr_0, .yr_0 = (*p_107).xc_0, .yc_0 = (*p_107).xr_0}
  ;
  seq_0_Incv1wn_fil5gtkhy held_5 = unwritten_0_I1wkp1m_proukbwr2(((NI64)((*p_107).n_0 * (*p_107).m_0)), NIM_FALSE);
  NU8* w_5 = rowToWrite_0_Ia5uuc_proukbwr2((&held_5));
  rowsTogether_0_Ixke4471_proukbwr2((&q_5), IL64(0), IL64(0), y_107, x_155, w_5, none_104);
  NI64 base_20 = ((NI64)(((NI64)(t_77 * (*p_107).n_0)) * (*p_107).m_0));
  NI64 r_20 = IL64(0);
  if  (r_20 < (*p_107).n_0) {
    while  (NIM_TRUE) {
      {
        NI64 c_26 = IL64(0);
        if  (c_26 < (*p_107).m_0) {
          while  (NIM_TRUE) {
            {
              z_108[((NI64)(((NI64)(base_20 + ((NI64)(r_20 * (*p_107).m_0)))) + c_26))] = w_5[((NI64)(((NI64)(c_26 * (*p_107).n_0)) + r_20))];
              c_26 = ((NI64)(c_26 + IL64(1)));}
            if (!(c_26 < (*p_107).m_0)) break;}}
        ;
        XC2QXB4Qlx_3: ;
        r_20 = ((NI64)(r_20 + IL64(1)));}
      if (!(r_20 < (*p_107).n_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  eQdestroy_1_Ijx6eoq_fil5gtkhy(held_5);
  eQdestroyQ_SX4datX50lanX2e0X2eproukbwr2_0_proukbwr2((&q_5));}
N_NOINLINE void rowsTogether_0_Ixke4471_proukbwr2(MatPlan_0_proukbwr2* p_108, NI64 t_78, NI64 base_21, NU8* x_156, NU8* y_108, NU8* z_109, NU8 none_105){
  NI64 m_22 = (*p_108).m_0;
  NI64 c_27 = IL64(0);
  if  (c_27 < ((NI64)((*p_108).n_0 * m_22))) {
    while  (NIM_TRUE) {
      {
        z_109[((NI64)(base_21 + c_27))] = none_105;
        c_27 = ((NI64)(c_27 + IL64(1)));}
      if (!(c_27 < ((NI64)((*p_108).n_0 * m_22)))) break;}}
  ;
  XC2QXB4Qlx_1: ;
  NI64 start_11 = IL64(0);
  if  (start_11 < (*p_108).k_0) {
    while  (NIM_TRUE) {
      {
        NI64 stop_5 = min_3_sysvq0asl(((NI64)(start_11 + ((NI64)IL64(64)))), (*p_108).k_0);
        NI64 r_21 = IL64(0);
        if  (r_21 < (*p_108).n_0) {
          while  (NIM_TRUE) {
            {
              NI64 row_11 = ((NI64)(base_21 + ((NI64)(r_21 * m_22))));
              NI64* X60Qx_288 = getQ_8_Ii9b88k_ans73xenm((&(*p_108).xs_0), t_78);
              NI64 i_41 = ((NI64)(((NI64)((*X60Qx_288) + ((NI64)(r_21 * (*p_108).xr_0)))) + ((NI64)(start_11 * (*p_108).xc_0))));
              NI64* X60Qx_289 = getQ_8_Ii9b88k_ans73xenm((&(*p_108).ys_0), t_78);
              NI64 j_39 = ((NI64)((*X60Qx_289) + ((NI64)(start_11 * (*p_108).yr_0))));
              NI64 k_36 = start_11;
              if  (((NI64)(k_36 + IL64(4))) <= stop_5) {
                while  (NIM_TRUE) {
                  {
                    NU8 x0_10 = x_156[i_41];
                    NU8 x1_5 = x_156[((NI64)(i_41 + (*p_108).xc_0))];
                    NU8 x2_5 = x_156[((NI64)(i_41 + ((NI64)(IL64(2) * (*p_108).xc_0))))];
                    NU8 x3_5 = x_156[((NI64)(i_41 + ((NI64)(IL64(3) * (*p_108).xc_0))))];
                    NI64 j1_5 = ((NI64)(j_39 + (*p_108).yr_0));
                    NI64 j2_5 = ((NI64)(j1_5 + (*p_108).yr_0));
                    NI64 j3_5 = ((NI64)(j2_5 + (*p_108).yr_0));
                    c_27 = IL64(0);
                    if  (c_27 < m_22) {
                      while  (NIM_TRUE) {
                        {
                          NU8 v_31 = z_109[((NI64)(row_11 + c_27))];
                          NU8 X60Qx_290 = plain_7_plaeghy0s(IL64(2), x0_10, y_108[((NI64)(j_39 + c_27))]);
                          v_31 = plain_7_plaeghy0s(IL64(0), v_31, X60Qx_290);
                          NU8 X60Qx_291 = plain_7_plaeghy0s(IL64(2), x1_5, y_108[((NI64)(j1_5 + c_27))]);
                          v_31 = plain_7_plaeghy0s(IL64(0), v_31, X60Qx_291);
                          NU8 X60Qx_292 = plain_7_plaeghy0s(IL64(2), x2_5, y_108[((NI64)(j2_5 + c_27))]);
                          v_31 = plain_7_plaeghy0s(IL64(0), v_31, X60Qx_292);
                          NU8 X60Qx_293 = plain_7_plaeghy0s(IL64(2), x3_5, y_108[((NI64)(j3_5 + c_27))]);
                          v_31 = plain_7_plaeghy0s(IL64(0), v_31, X60Qx_293);
                          z_109[((NI64)(row_11 + c_27))] = v_31;
                          c_27 = ((NI64)(c_27 + IL64(1)));}
                        if (!(c_27 < m_22)) break;}}
                    ;
                    XC2QXB4Qlx_9: ;
                    i_41 = ((NI64)(i_41 + ((NI64)(IL64(4) * (*p_108).xc_0))));
                    j_39 = ((NI64)(j3_5 + (*p_108).yr_0));
                    k_36 = ((NI64)(k_36 + IL64(4)));}
                  if (!(((NI64)(k_36 + IL64(4))) <= stop_5)) break;}}
              ;
              XC2QXB4Qlx_7: ;
              if  (k_36 < stop_5) {
                while  (NIM_TRUE) {
                  {
                    NU8 x0_11 = x_156[i_41];
                    c_27 = IL64(0);
                    if  (c_27 < m_22) {
                      while  (NIM_TRUE) {
                        {
                          NU8 X60Qx_294 = plain_7_plaeghy0s(IL64(2), x0_11, y_108[((NI64)(j_39 + c_27))]);
                          NU8 X60Qx_295 = plain_7_plaeghy0s(IL64(0), z_109[((NI64)(row_11 + c_27))], X60Qx_294);
                          z_109[((NI64)(row_11 + c_27))] = X60Qx_295;
                          c_27 = ((NI64)(c_27 + IL64(1)));}
                        if (!(c_27 < m_22)) break;}}
                    ;
                    XC2QXB4Qlx_13: ;
                    i_41 = ((NI64)(i_41 + (*p_108).xc_0));
                    j_39 = ((NI64)(j_39 + (*p_108).yr_0));
                    k_36 = ((NI64)(k_36 + IL64(1)));}
                  if (!(k_36 < stop_5)) break;}}
              ;
              XC2QXB4Qlx_11: ;
              r_21 = ((NI64)(r_21 + IL64(1)));}
            if (!(r_21 < (*p_108).n_0)) break;}}
        ;
        XC2QXB4Qlx_5: ;
        start_11 = stop_5;}
      if (!(start_11 < (*p_108).k_0)) break;}}
  ;
  XC2QXB4Qlx_3: ;}
N_NOINLINE void sumsTogether_0_Ies3coc1_proukbwr2(MatPlan_0_proukbwr2* p_109, NI64 t_79, NU16* x_157, NU16* y_109, NU16* z_110, NU16 none_106){
  NI64 start_12 = IL64(0);
  if  (start_12 < (*p_109).n_0) {
    while  (NIM_TRUE) {
      {
        NI64 many_6 = min_3_sysvq0asl(((NI64)IL64(1024)), ((NI64)((*p_109).n_0 - start_12)));
        NI64 at_28 = ((NI64)(((NI64)(t_79 * (*p_109).n_0)) + start_12));
        NI64 c_28 = IL64(0);
        if  (c_28 < many_6) {
          while  (NIM_TRUE) {
            {
              z_110[((NI64)(at_28 + c_28))] = none_106;
              c_28 = ((NI64)(c_28 + IL64(1)));}
            if (!(c_28 < many_6)) break;}}
        ;
        XC2QXB4Qlx_3: ;
        NI64* X60Qx_296 = getQ_8_Ii9b88k_ans73xenm((&(*p_109).xs_0), t_79);
        NI64 i_42 = ((NI64)((*X60Qx_296) + start_12));
        NI64* X60Qx_297 = getQ_8_Ii9b88k_ans73xenm((&(*p_109).ys_0), t_79);
        NI64 j_40 = (*X60Qx_297);
        NI64 k_37 = IL64(0);
        if  (((NI64)(k_37 + IL64(4))) <= (*p_109).k_0) {
          while  (NIM_TRUE) {
            {
              NU16 y0_12 = y_109[j_40];
              NU16 y1_6 = y_109[((NI64)(j_40 + (*p_109).yr_0))];
              NU16 y2_6 = y_109[((NI64)(j_40 + ((NI64)(IL64(2) * (*p_109).yr_0))))];
              NU16 y3_6 = y_109[((NI64)(j_40 + ((NI64)(IL64(3) * (*p_109).yr_0))))];
              NI64 i1_6 = ((NI64)(i_42 + (*p_109).xc_0));
              NI64 i2_6 = ((NI64)(i1_6 + (*p_109).xc_0));
              NI64 i3_6 = ((NI64)(i2_6 + (*p_109).xc_0));
              c_28 = IL64(0);
              if  (c_28 < many_6) {
                while  (NIM_TRUE) {
                  {
                    NU16 v_32 = z_110[((NI64)(at_28 + c_28))];
                    NU16 X60Qx_298 = plain_8_plaeghy0s(IL64(2), x_157[((NI64)(i_42 + c_28))], y0_12);
                    v_32 = plain_8_plaeghy0s(IL64(0), v_32, X60Qx_298);
                    NU16 X60Qx_299 = plain_8_plaeghy0s(IL64(2), x_157[((NI64)(i1_6 + c_28))], y1_6);
                    v_32 = plain_8_plaeghy0s(IL64(0), v_32, X60Qx_299);
                    NU16 X60Qx_300 = plain_8_plaeghy0s(IL64(2), x_157[((NI64)(i2_6 + c_28))], y2_6);
                    v_32 = plain_8_plaeghy0s(IL64(0), v_32, X60Qx_300);
                    NU16 X60Qx_301 = plain_8_plaeghy0s(IL64(2), x_157[((NI64)(i3_6 + c_28))], y3_6);
                    v_32 = plain_8_plaeghy0s(IL64(0), v_32, X60Qx_301);
                    z_110[((NI64)(at_28 + c_28))] = v_32;
                    c_28 = ((NI64)(c_28 + IL64(1)));}
                  if (!(c_28 < many_6)) break;}}
              ;
              XC2QXB4Qlx_7: ;
              i_42 = ((NI64)(i3_6 + (*p_109).xc_0));
              j_40 = ((NI64)(j_40 + ((NI64)(IL64(4) * (*p_109).yr_0))));
              k_37 = ((NI64)(k_37 + IL64(4)));}
            if (!(((NI64)(k_37 + IL64(4))) <= (*p_109).k_0)) break;}}
        ;
        XC2QXB4Qlx_5: ;
        if  (k_37 < (*p_109).k_0) {
          while  (NIM_TRUE) {
            {
              NU16 y0_13 = y_109[j_40];
              c_28 = IL64(0);
              if  (c_28 < many_6) {
                while  (NIM_TRUE) {
                  {
                    NU16 X60Qx_302 = plain_8_plaeghy0s(IL64(2), x_157[((NI64)(i_42 + c_28))], y0_13);
                    NU16 X60Qx_303 = plain_8_plaeghy0s(IL64(0), z_110[((NI64)(at_28 + c_28))], X60Qx_302);
                    z_110[((NI64)(at_28 + c_28))] = X60Qx_303;
                    c_28 = ((NI64)(c_28 + IL64(1)));}
                  if (!(c_28 < many_6)) break;}}
              ;
              XC2QXB4Qlx_11: ;
              i_42 = ((NI64)(i_42 + (*p_109).xc_0));
              j_40 = ((NI64)(j_40 + (*p_109).yr_0));
              k_37 = ((NI64)(k_37 + IL64(1)));}
            if (!(k_37 < (*p_109).k_0)) break;}}
        ;
        XC2QXB4Qlx_9: ;
        start_12 = ((NI64)(start_12 + many_6));}
      if (!(start_12 < (*p_109).n_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;}
N_NOINLINE void sumsOfRows_0_Iq36zyp_proukbwr2(MatPlan_0_proukbwr2* p_110, NI64 t_80, NU16* x_158, NU16* y_110, NU16* z_111, NU16 none_107){
  NI64 m_23 = (*p_110).m_0;
  NI64 r_22 = IL64(0);
  if  (r_22 < (*p_110).n_0) {
    while  (NIM_TRUE) {
      {
        NI64 X60Qx_304;
        if  (NIM_TRUE) {
          {
            X60Qx_304 = ((NI64)((*p_110).n_0 - r_22));}}
        else {
          {
            X60Qx_304 = IL64(1);}}
        ;
        NI64 left_6 = X60Qx_304;
        NI64* X60Qx_305 = getQ_8_Ii9b88k_ans73xenm((&(*p_110).xs_0), t_80);
        NI64 first_6 = ((NI64)((*X60Qx_305) + ((NI64)(r_22 * (*p_110).xr_0))));
        NI64 row_12 = ((NI64)(((NI64)(((NI64)(t_80 * (*p_110).n_0)) + r_22)) * m_23));
        NI64 c_29 = IL64(0);
        if  (IL64(5) <= left_6) {
          {
            NI64 d1_12 = (*p_110).xr_0;
            NI64 d2_12 = ((NI64)(IL64(2) * (*p_110).xr_0));
            NI64 d3_12 = ((NI64)(IL64(3) * (*p_110).xr_0));
            NI64 d4_6 = ((NI64)(IL64(4) * (*p_110).xr_0));
            NI64 X60Qx_306;
            if  (IL64(5) < left_6) {
              {
                X60Qx_306 = ((NI64)(IL64(5) * (*p_110).xr_0));}}
            else {
              {
                X60Qx_306 = IL64(0);}}
            ;
            NI64 d5_6 = X60Qx_306;
            NI64 X60Qx_307;
            if  (IL64(6) < left_6) {
              {
                X60Qx_307 = ((NI64)(IL64(6) * (*p_110).xr_0));}}
            else {
              {
                X60Qx_307 = IL64(0);}}
            ;
            NI64 d6_6 = X60Qx_307;
            NI64 X60Qx_308;
            if  (IL64(7) < left_6) {
              {
                X60Qx_308 = ((NI64)(IL64(7) * (*p_110).xr_0));}}
            else {
              {
                X60Qx_308 = IL64(0);}}
            ;
            NI64 d7_6 = X60Qx_308;
            if  (c_29 < m_23) {
              while  (NIM_TRUE) {
                {
                  NI64 i_43 = first_6;
                  NI64* X60Qx_309 = getQ_8_Ii9b88k_ans73xenm((&(*p_110).ys_0), t_80);
                  NI64 j_41 = ((NI64)((*X60Qx_309) + ((NI64)(c_29 * (*p_110).yc_0))));
                  NU16 s0_24 = none_107;
                  NU16 s1_18 = none_107;
                  NU16 s2_12 = none_107;
                  NU16 s3_12 = none_107;
                  NU16 s4_6 = none_107;
                  NU16 s5_6 = none_107;
                  NU16 s6_6 = none_107;
                  NU16 s7_6 = none_107;
                  NI64 k_38 = IL64(0);
                  if  (k_38 < (*p_110).k_0) {
                    while  (NIM_TRUE) {
                      {
                        NU16 v_33 = y_110[j_41];
                        NU16 X60Qx_310 = plain_8_plaeghy0s(IL64(2), x_158[i_43], v_33);
                        s0_24 = plain_8_plaeghy0s(IL64(0), s0_24, X60Qx_310);
                        NU16 X60Qx_311 = plain_8_plaeghy0s(IL64(2), x_158[((NI64)(i_43 + d1_12))], v_33);
                        s1_18 = plain_8_plaeghy0s(IL64(0), s1_18, X60Qx_311);
                        NU16 X60Qx_312 = plain_8_plaeghy0s(IL64(2), x_158[((NI64)(i_43 + d2_12))], v_33);
                        s2_12 = plain_8_plaeghy0s(IL64(0), s2_12, X60Qx_312);
                        NU16 X60Qx_313 = plain_8_plaeghy0s(IL64(2), x_158[((NI64)(i_43 + d3_12))], v_33);
                        s3_12 = plain_8_plaeghy0s(IL64(0), s3_12, X60Qx_313);
                        NU16 X60Qx_314 = plain_8_plaeghy0s(IL64(2), x_158[((NI64)(i_43 + d4_6))], v_33);
                        s4_6 = plain_8_plaeghy0s(IL64(0), s4_6, X60Qx_314);
                        NU16 X60Qx_315 = plain_8_plaeghy0s(IL64(2), x_158[((NI64)(i_43 + d5_6))], v_33);
                        s5_6 = plain_8_plaeghy0s(IL64(0), s5_6, X60Qx_315);
                        NU16 X60Qx_316 = plain_8_plaeghy0s(IL64(2), x_158[((NI64)(i_43 + d6_6))], v_33);
                        s6_6 = plain_8_plaeghy0s(IL64(0), s6_6, X60Qx_316);
                        NU16 X60Qx_317 = plain_8_plaeghy0s(IL64(2), x_158[((NI64)(i_43 + d7_6))], v_33);
                        s7_6 = plain_8_plaeghy0s(IL64(0), s7_6, X60Qx_317);
                        i_43 = ((NI64)(i_43 + (*p_110).xc_0));
                        j_41 = ((NI64)(j_41 + (*p_110).yr_0));
                        k_38 = ((NI64)(k_38 + IL64(1)));}
                      if (!(k_38 < (*p_110).k_0)) break;}}
                  ;
                  XC2QXB4Qlx_5: ;
                  z_111[((NI64)(row_12 + c_29))] = s0_24;
                  z_111[((NI64)(((NI64)(row_12 + m_23)) + c_29))] = s1_18;
                  z_111[((NI64)(((NI64)(row_12 + ((NI64)(IL64(2) * m_23)))) + c_29))] = s2_12;
                  z_111[((NI64)(((NI64)(row_12 + ((NI64)(IL64(3) * m_23)))) + c_29))] = s3_12;
                  z_111[((NI64)(((NI64)(row_12 + ((NI64)(IL64(4) * m_23)))) + c_29))] = s4_6;
                  if  (IL64(5) < left_6) {
                    {
                      z_111[((NI64)(((NI64)(row_12 + ((NI64)(IL64(5) * m_23)))) + c_29))] = s5_6;}}
                  ;
                  if  (IL64(6) < left_6) {
                    {
                      z_111[((NI64)(((NI64)(row_12 + ((NI64)(IL64(6) * m_23)))) + c_29))] = s6_6;}}
                  ;
                  if  (IL64(7) < left_6) {
                    {
                      z_111[((NI64)(((NI64)(row_12 + ((NI64)(IL64(7) * m_23)))) + c_29))] = s7_6;}}
                  ;
                  c_29 = ((NI64)(c_29 + IL64(1)));}
                if (!(c_29 < m_23)) break;}}
            ;
            XC2QXB4Qlx_3: ;
            r_22 = ((NI64)(r_22 + IL64(8)));}}
        else {
          {
            if  (IL64(3) <= left_6) {
              {
                NI64 d1_13 = (*p_110).xr_0;
                NI64 d2_13 = ((NI64)(IL64(2) * (*p_110).xr_0));
                NI64 X60Qx_318;
                if  (IL64(3) < left_6) {
                  {
                    X60Qx_318 = ((NI64)(IL64(3) * (*p_110).xr_0));}}
                else {
                  {
                    X60Qx_318 = IL64(0);}}
                ;
                NI64 d3_13 = X60Qx_318;
                if  (c_29 < m_23) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_44 = first_6;
                      NI64* X60Qx_319 = getQ_8_Ii9b88k_ans73xenm((&(*p_110).ys_0), t_80);
                      NI64 j_42 = ((NI64)((*X60Qx_319) + ((NI64)(c_29 * (*p_110).yc_0))));
                      NU16 s0_25 = none_107;
                      NU16 s1_19 = none_107;
                      NU16 s2_13 = none_107;
                      NU16 s3_13 = none_107;
                      NI64 k_39 = IL64(0);
                      if  (k_39 < (*p_110).k_0) {
                        while  (NIM_TRUE) {
                          {
                            NU16 v_34 = y_110[j_42];
                            NU16 X60Qx_320 = plain_8_plaeghy0s(IL64(2), x_158[i_44], v_34);
                            s0_25 = plain_8_plaeghy0s(IL64(0), s0_25, X60Qx_320);
                            NU16 X60Qx_321 = plain_8_plaeghy0s(IL64(2), x_158[((NI64)(i_44 + d1_13))], v_34);
                            s1_19 = plain_8_plaeghy0s(IL64(0), s1_19, X60Qx_321);
                            NU16 X60Qx_322 = plain_8_plaeghy0s(IL64(2), x_158[((NI64)(i_44 + d2_13))], v_34);
                            s2_13 = plain_8_plaeghy0s(IL64(0), s2_13, X60Qx_322);
                            NU16 X60Qx_323 = plain_8_plaeghy0s(IL64(2), x_158[((NI64)(i_44 + d3_13))], v_34);
                            s3_13 = plain_8_plaeghy0s(IL64(0), s3_13, X60Qx_323);
                            i_44 = ((NI64)(i_44 + (*p_110).xc_0));
                            j_42 = ((NI64)(j_42 + (*p_110).yr_0));
                            k_39 = ((NI64)(k_39 + IL64(1)));}
                          if (!(k_39 < (*p_110).k_0)) break;}}
                      ;
                      XC2QXB4Qlx_9: ;
                      z_111[((NI64)(row_12 + c_29))] = s0_25;
                      z_111[((NI64)(((NI64)(row_12 + m_23)) + c_29))] = s1_19;
                      z_111[((NI64)(((NI64)(row_12 + ((NI64)(IL64(2) * m_23)))) + c_29))] = s2_13;
                      if  (IL64(3) < left_6) {
                        {
                          z_111[((NI64)(((NI64)(row_12 + ((NI64)(IL64(3) * m_23)))) + c_29))] = s3_13;}}
                      ;
                      c_29 = ((NI64)(c_29 + IL64(1)));}
                    if (!(c_29 < m_23)) break;}}
                ;
                XC2QXB4Qlx_7: ;
                r_22 = ((NI64)(r_22 + IL64(4)));}}
            else {
              {
                if  (left_6 == IL64(2)) {
                  {
                    if  (c_29 < m_23) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_45 = first_6;
                          NI64* X60Qx_324 = getQ_8_Ii9b88k_ans73xenm((&(*p_110).ys_0), t_80);
                          NI64 j_43 = ((NI64)((*X60Qx_324) + ((NI64)(c_29 * (*p_110).yc_0))));
                          NU16 s0_26 = none_107;
                          NU16 s1_20 = none_107;
                          NI64 k_40 = IL64(0);
                          if  (k_40 < (*p_110).k_0) {
                            while  (NIM_TRUE) {
                              {
                                NU16 v_35 = y_110[j_43];
                                NU16 X60Qx_325 = plain_8_plaeghy0s(IL64(2), x_158[i_45], v_35);
                                s0_26 = plain_8_plaeghy0s(IL64(0), s0_26, X60Qx_325);
                                NU16 X60Qx_326 = plain_8_plaeghy0s(IL64(2), x_158[((NI64)(i_45 + (*p_110).xr_0))], v_35);
                                s1_20 = plain_8_plaeghy0s(IL64(0), s1_20, X60Qx_326);
                                i_45 = ((NI64)(i_45 + (*p_110).xc_0));
                                j_43 = ((NI64)(j_43 + (*p_110).yr_0));
                                k_40 = ((NI64)(k_40 + IL64(1)));}
                              if (!(k_40 < (*p_110).k_0)) break;}}
                          ;
                          XC2QXB4Qlx_13: ;
                          z_111[((NI64)(row_12 + c_29))] = s0_26;
                          z_111[((NI64)(((NI64)(row_12 + m_23)) + c_29))] = s1_20;
                          c_29 = ((NI64)(c_29 + IL64(1)));}
                        if (!(c_29 < m_23)) break;}}
                    ;
                    XC2QXB4Qlx_11: ;
                    r_22 = ((NI64)(r_22 + IL64(2)));}}
                else {
                  {
                    if  (c_29 < m_23) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_46 = first_6;
                          NI64* X60Qx_327 = getQ_8_Ii9b88k_ans73xenm((&(*p_110).ys_0), t_80);
                          NI64 j_44 = ((NI64)((*X60Qx_327) + ((NI64)(c_29 * (*p_110).yc_0))));
                          NU16 s0_27 = none_107;
                          NI64 k_41 = IL64(0);
                          if  (k_41 < (*p_110).k_0) {
                            while  (NIM_TRUE) {
                              {
                                NU16 X60Qx_328 = plain_8_plaeghy0s(IL64(2), x_158[i_46], y_110[j_44]);
                                s0_27 = plain_8_plaeghy0s(IL64(0), s0_27, X60Qx_328);
                                i_46 = ((NI64)(i_46 + (*p_110).xc_0));
                                j_44 = ((NI64)(j_44 + (*p_110).yr_0));
                                k_41 = ((NI64)(k_41 + IL64(1)));}
                              if (!(k_41 < (*p_110).k_0)) break;}}
                          ;
                          XC2QXB4Qlx_17: ;
                          z_111[((NI64)(row_12 + c_29))] = s0_27;
                          c_29 = ((NI64)(c_29 + IL64(1)));}
                        if (!(c_29 < m_23)) break;}}
                    ;
                    XC2QXB4Qlx_15: ;
                    r_22 = ((NI64)(r_22 + IL64(1)));}}
                ;}}
            ;}}
        ;}
      if (!(r_22 < (*p_110).n_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;}
void turned_0_Inm3w6b1_proukbwr2(MatPlan_0_proukbwr2* p_111, NI64 t_81, NU16* x_159, NU16* y_111, NU16* z_112, NU16 none_108){
  NI64* X60Qx_329 = getQ_8_Ii9b88k_ans73xenm((&(*p_111).ys_0), t_81);
  seq_0_Iotb7mc_alg6wab0a X60Qx_330 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
    .a = {
      (*X60Qx_329)}}
  );
  NI64* X60Qx_331 = getQ_8_Ii9b88k_ans73xenm((&(*p_111).xs_0), t_81);
  seq_0_Iotb7mc_alg6wab0a X60Qx_332 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
    .a = {
      (*X60Qx_331)}}
  );
  seq_0_Iotb7mc_alg6wab0a X60Qtmp_10 = X60Qx_330;
  seq_0_Iotb7mc_alg6wab0a X60Qtmp_11 = X60Qx_332;
  MatPlan_0_proukbwr2 q_6 = (MatPlan_0_proukbwr2){
    .xs_0 = X60Qtmp_10, .ys_0 = X60Qtmp_11, .n_0 = (*p_111).m_0, .k_0 = (*p_111).k_0, .m_0 = (*p_111).n_0, .xr_0 = (*p_111).yc_0, .xc_0 = (*p_111).yr_0, .yr_0 = (*p_111).xc_0, .yc_0 = (*p_111).xr_0}
  ;
  seq_0_Ip1xda31_proukbwr2 held_6 = unwritten_0_I90znal1_proukbwr2(((NI64)((*p_111).n_0 * (*p_111).m_0)), NIM_FALSE);
  NU16* w_6 = rowToWrite_0_Isse48q1_proukbwr2((&held_6));
  rowsTogether_0_I7xojgl1_proukbwr2((&q_6), IL64(0), IL64(0), y_111, x_159, w_6, none_108);
  NI64 base_22 = ((NI64)(((NI64)(t_81 * (*p_111).n_0)) * (*p_111).m_0));
  NI64 r_23 = IL64(0);
  if  (r_23 < (*p_111).n_0) {
    while  (NIM_TRUE) {
      {
        NI64 c_30 = IL64(0);
        if  (c_30 < (*p_111).m_0) {
          while  (NIM_TRUE) {
            {
              z_112[((NI64)(((NI64)(base_22 + ((NI64)(r_23 * (*p_111).m_0)))) + c_30))] = w_6[((NI64)(((NI64)(c_30 * (*p_111).n_0)) + r_23))];
              c_30 = ((NI64)(c_30 + IL64(1)));}
            if (!(c_30 < (*p_111).m_0)) break;}}
        ;
        XC2QXB4Qlx_3: ;
        r_23 = ((NI64)(r_23 + IL64(1)));}
      if (!(r_23 < (*p_111).n_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  eQdestroy_1_I9oa9mk1_proukbwr2(held_6);
  eQdestroyQ_SX4datX50lanX2e0X2eproukbwr2_0_proukbwr2((&q_6));}
N_NOINLINE void rowsTogether_0_I7xojgl1_proukbwr2(MatPlan_0_proukbwr2* p_112, NI64 t_82, NI64 base_23, NU16* x_160, NU16* y_112, NU16* z_113, NU16 none_109){
  NI64 m_24 = (*p_112).m_0;
  NI64 c_31 = IL64(0);
  if  (c_31 < ((NI64)((*p_112).n_0 * m_24))) {
    while  (NIM_TRUE) {
      {
        z_113[((NI64)(base_23 + c_31))] = none_109;
        c_31 = ((NI64)(c_31 + IL64(1)));}
      if (!(c_31 < ((NI64)((*p_112).n_0 * m_24)))) break;}}
  ;
  XC2QXB4Qlx_1: ;
  NI64 start_13 = IL64(0);
  if  (start_13 < (*p_112).k_0) {
    while  (NIM_TRUE) {
      {
        NI64 stop_6 = min_3_sysvq0asl(((NI64)(start_13 + ((NI64)IL64(64)))), (*p_112).k_0);
        NI64 r_24 = IL64(0);
        if  (r_24 < (*p_112).n_0) {
          while  (NIM_TRUE) {
            {
              NI64 row_13 = ((NI64)(base_23 + ((NI64)(r_24 * m_24))));
              NI64* X60Qx_333 = getQ_8_Ii9b88k_ans73xenm((&(*p_112).xs_0), t_82);
              NI64 i_47 = ((NI64)(((NI64)((*X60Qx_333) + ((NI64)(r_24 * (*p_112).xr_0)))) + ((NI64)(start_13 * (*p_112).xc_0))));
              NI64* X60Qx_334 = getQ_8_Ii9b88k_ans73xenm((&(*p_112).ys_0), t_82);
              NI64 j_45 = ((NI64)((*X60Qx_334) + ((NI64)(start_13 * (*p_112).yr_0))));
              NI64 k_42 = start_13;
              if  (((NI64)(k_42 + IL64(4))) <= stop_6) {
                while  (NIM_TRUE) {
                  {
                    NU16 x0_12 = x_160[i_47];
                    NU16 x1_6 = x_160[((NI64)(i_47 + (*p_112).xc_0))];
                    NU16 x2_6 = x_160[((NI64)(i_47 + ((NI64)(IL64(2) * (*p_112).xc_0))))];
                    NU16 x3_6 = x_160[((NI64)(i_47 + ((NI64)(IL64(3) * (*p_112).xc_0))))];
                    NI64 j1_6 = ((NI64)(j_45 + (*p_112).yr_0));
                    NI64 j2_6 = ((NI64)(j1_6 + (*p_112).yr_0));
                    NI64 j3_6 = ((NI64)(j2_6 + (*p_112).yr_0));
                    c_31 = IL64(0);
                    if  (c_31 < m_24) {
                      while  (NIM_TRUE) {
                        {
                          NU16 v_36 = z_113[((NI64)(row_13 + c_31))];
                          NU16 X60Qx_335 = plain_8_plaeghy0s(IL64(2), x0_12, y_112[((NI64)(j_45 + c_31))]);
                          v_36 = plain_8_plaeghy0s(IL64(0), v_36, X60Qx_335);
                          NU16 X60Qx_336 = plain_8_plaeghy0s(IL64(2), x1_6, y_112[((NI64)(j1_6 + c_31))]);
                          v_36 = plain_8_plaeghy0s(IL64(0), v_36, X60Qx_336);
                          NU16 X60Qx_337 = plain_8_plaeghy0s(IL64(2), x2_6, y_112[((NI64)(j2_6 + c_31))]);
                          v_36 = plain_8_plaeghy0s(IL64(0), v_36, X60Qx_337);
                          NU16 X60Qx_338 = plain_8_plaeghy0s(IL64(2), x3_6, y_112[((NI64)(j3_6 + c_31))]);
                          v_36 = plain_8_plaeghy0s(IL64(0), v_36, X60Qx_338);
                          z_113[((NI64)(row_13 + c_31))] = v_36;
                          c_31 = ((NI64)(c_31 + IL64(1)));}
                        if (!(c_31 < m_24)) break;}}
                    ;
                    XC2QXB4Qlx_9: ;
                    i_47 = ((NI64)(i_47 + ((NI64)(IL64(4) * (*p_112).xc_0))));
                    j_45 = ((NI64)(j3_6 + (*p_112).yr_0));
                    k_42 = ((NI64)(k_42 + IL64(4)));}
                  if (!(((NI64)(k_42 + IL64(4))) <= stop_6)) break;}}
              ;
              XC2QXB4Qlx_7: ;
              if  (k_42 < stop_6) {
                while  (NIM_TRUE) {
                  {
                    NU16 x0_13 = x_160[i_47];
                    c_31 = IL64(0);
                    if  (c_31 < m_24) {
                      while  (NIM_TRUE) {
                        {
                          NU16 X60Qx_339 = plain_8_plaeghy0s(IL64(2), x0_13, y_112[((NI64)(j_45 + c_31))]);
                          NU16 X60Qx_340 = plain_8_plaeghy0s(IL64(0), z_113[((NI64)(row_13 + c_31))], X60Qx_339);
                          z_113[((NI64)(row_13 + c_31))] = X60Qx_340;
                          c_31 = ((NI64)(c_31 + IL64(1)));}
                        if (!(c_31 < m_24)) break;}}
                    ;
                    XC2QXB4Qlx_13: ;
                    i_47 = ((NI64)(i_47 + (*p_112).xc_0));
                    j_45 = ((NI64)(j_45 + (*p_112).yr_0));
                    k_42 = ((NI64)(k_42 + IL64(1)));}
                  if (!(k_42 < stop_6)) break;}}
              ;
              XC2QXB4Qlx_11: ;
              r_24 = ((NI64)(r_24 + IL64(1)));}
            if (!(r_24 < (*p_112).n_0)) break;}}
        ;
        XC2QXB4Qlx_5: ;
        start_13 = stop_6;}
      if (!(start_13 < (*p_112).k_0)) break;}}
  ;
  XC2QXB4Qlx_3: ;}
N_NOINLINE void sumsTogether_0_Ide058m_proukbwr2(MatPlan_0_proukbwr2* p_113, NI64 t_83, NU32* x_161, NU32* y_113, NU32* z_114, NU32 none_110){
  NI64 start_14 = IL64(0);
  if  (start_14 < (*p_113).n_0) {
    while  (NIM_TRUE) {
      {
        NI64 many_7 = min_3_sysvq0asl(((NI64)IL64(1024)), ((NI64)((*p_113).n_0 - start_14)));
        NI64 at_29 = ((NI64)(((NI64)(t_83 * (*p_113).n_0)) + start_14));
        NI64 c_32 = IL64(0);
        if  (c_32 < many_7) {
          while  (NIM_TRUE) {
            {
              z_114[((NI64)(at_29 + c_32))] = none_110;
              c_32 = ((NI64)(c_32 + IL64(1)));}
            if (!(c_32 < many_7)) break;}}
        ;
        XC2QXB4Qlx_3: ;
        NI64* X60Qx_341 = getQ_8_Ii9b88k_ans73xenm((&(*p_113).xs_0), t_83);
        NI64 i_48 = ((NI64)((*X60Qx_341) + start_14));
        NI64* X60Qx_342 = getQ_8_Ii9b88k_ans73xenm((&(*p_113).ys_0), t_83);
        NI64 j_46 = (*X60Qx_342);
        NI64 k_43 = IL64(0);
        if  (((NI64)(k_43 + IL64(4))) <= (*p_113).k_0) {
          while  (NIM_TRUE) {
            {
              NU32 y0_14 = y_113[j_46];
              NU32 y1_7 = y_113[((NI64)(j_46 + (*p_113).yr_0))];
              NU32 y2_7 = y_113[((NI64)(j_46 + ((NI64)(IL64(2) * (*p_113).yr_0))))];
              NU32 y3_7 = y_113[((NI64)(j_46 + ((NI64)(IL64(3) * (*p_113).yr_0))))];
              NI64 i1_7 = ((NI64)(i_48 + (*p_113).xc_0));
              NI64 i2_7 = ((NI64)(i1_7 + (*p_113).xc_0));
              NI64 i3_7 = ((NI64)(i2_7 + (*p_113).xc_0));
              c_32 = IL64(0);
              if  (c_32 < many_7) {
                while  (NIM_TRUE) {
                  {
                    NU32 v_37 = z_114[((NI64)(at_29 + c_32))];
                    NU32 X60Qx_343 = plain_9_plaeghy0s(IL64(2), x_161[((NI64)(i_48 + c_32))], y0_14);
                    v_37 = plain_9_plaeghy0s(IL64(0), v_37, X60Qx_343);
                    NU32 X60Qx_344 = plain_9_plaeghy0s(IL64(2), x_161[((NI64)(i1_7 + c_32))], y1_7);
                    v_37 = plain_9_plaeghy0s(IL64(0), v_37, X60Qx_344);
                    NU32 X60Qx_345 = plain_9_plaeghy0s(IL64(2), x_161[((NI64)(i2_7 + c_32))], y2_7);
                    v_37 = plain_9_plaeghy0s(IL64(0), v_37, X60Qx_345);
                    NU32 X60Qx_346 = plain_9_plaeghy0s(IL64(2), x_161[((NI64)(i3_7 + c_32))], y3_7);
                    v_37 = plain_9_plaeghy0s(IL64(0), v_37, X60Qx_346);
                    z_114[((NI64)(at_29 + c_32))] = v_37;
                    c_32 = ((NI64)(c_32 + IL64(1)));}
                  if (!(c_32 < many_7)) break;}}
              ;
              XC2QXB4Qlx_7: ;
              i_48 = ((NI64)(i3_7 + (*p_113).xc_0));
              j_46 = ((NI64)(j_46 + ((NI64)(IL64(4) * (*p_113).yr_0))));
              k_43 = ((NI64)(k_43 + IL64(4)));}
            if (!(((NI64)(k_43 + IL64(4))) <= (*p_113).k_0)) break;}}
        ;
        XC2QXB4Qlx_5: ;
        if  (k_43 < (*p_113).k_0) {
          while  (NIM_TRUE) {
            {
              NU32 y0_15 = y_113[j_46];
              c_32 = IL64(0);
              if  (c_32 < many_7) {
                while  (NIM_TRUE) {
                  {
                    NU32 X60Qx_347 = plain_9_plaeghy0s(IL64(2), x_161[((NI64)(i_48 + c_32))], y0_15);
                    NU32 X60Qx_348 = plain_9_plaeghy0s(IL64(0), z_114[((NI64)(at_29 + c_32))], X60Qx_347);
                    z_114[((NI64)(at_29 + c_32))] = X60Qx_348;
                    c_32 = ((NI64)(c_32 + IL64(1)));}
                  if (!(c_32 < many_7)) break;}}
              ;
              XC2QXB4Qlx_11: ;
              i_48 = ((NI64)(i_48 + (*p_113).xc_0));
              j_46 = ((NI64)(j_46 + (*p_113).yr_0));
              k_43 = ((NI64)(k_43 + IL64(1)));}
            if (!(k_43 < (*p_113).k_0)) break;}}
        ;
        XC2QXB4Qlx_9: ;
        start_14 = ((NI64)(start_14 + many_7));}
      if (!(start_14 < (*p_113).n_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;}
N_NOINLINE void sumsOfRows_0_I7scvue_proukbwr2(MatPlan_0_proukbwr2* p_114, NI64 t_84, NU32* x_162, NU32* y_114, NU32* z_115, NU32 none_111){
  NI64 m_25 = (*p_114).m_0;
  NI64 r_25 = IL64(0);
  if  (r_25 < (*p_114).n_0) {
    while  (NIM_TRUE) {
      {
        NI64 X60Qx_349;
        if  (NIM_TRUE) {
          {
            X60Qx_349 = ((NI64)((*p_114).n_0 - r_25));}}
        else {
          {
            X60Qx_349 = IL64(1);}}
        ;
        NI64 left_7 = X60Qx_349;
        NI64* X60Qx_350 = getQ_8_Ii9b88k_ans73xenm((&(*p_114).xs_0), t_84);
        NI64 first_7 = ((NI64)((*X60Qx_350) + ((NI64)(r_25 * (*p_114).xr_0))));
        NI64 row_14 = ((NI64)(((NI64)(((NI64)(t_84 * (*p_114).n_0)) + r_25)) * m_25));
        NI64 c_33 = IL64(0);
        if  (IL64(5) <= left_7) {
          {
            NI64 d1_14 = (*p_114).xr_0;
            NI64 d2_14 = ((NI64)(IL64(2) * (*p_114).xr_0));
            NI64 d3_14 = ((NI64)(IL64(3) * (*p_114).xr_0));
            NI64 d4_7 = ((NI64)(IL64(4) * (*p_114).xr_0));
            NI64 X60Qx_351;
            if  (IL64(5) < left_7) {
              {
                X60Qx_351 = ((NI64)(IL64(5) * (*p_114).xr_0));}}
            else {
              {
                X60Qx_351 = IL64(0);}}
            ;
            NI64 d5_7 = X60Qx_351;
            NI64 X60Qx_352;
            if  (IL64(6) < left_7) {
              {
                X60Qx_352 = ((NI64)(IL64(6) * (*p_114).xr_0));}}
            else {
              {
                X60Qx_352 = IL64(0);}}
            ;
            NI64 d6_7 = X60Qx_352;
            NI64 X60Qx_353;
            if  (IL64(7) < left_7) {
              {
                X60Qx_353 = ((NI64)(IL64(7) * (*p_114).xr_0));}}
            else {
              {
                X60Qx_353 = IL64(0);}}
            ;
            NI64 d7_7 = X60Qx_353;
            if  (c_33 < m_25) {
              while  (NIM_TRUE) {
                {
                  NI64 i_49 = first_7;
                  NI64* X60Qx_354 = getQ_8_Ii9b88k_ans73xenm((&(*p_114).ys_0), t_84);
                  NI64 j_47 = ((NI64)((*X60Qx_354) + ((NI64)(c_33 * (*p_114).yc_0))));
                  NU32 s0_28 = none_111;
                  NU32 s1_21 = none_111;
                  NU32 s2_14 = none_111;
                  NU32 s3_14 = none_111;
                  NU32 s4_7 = none_111;
                  NU32 s5_7 = none_111;
                  NU32 s6_7 = none_111;
                  NU32 s7_7 = none_111;
                  NI64 k_44 = IL64(0);
                  if  (k_44 < (*p_114).k_0) {
                    while  (NIM_TRUE) {
                      {
                        NU32 v_38 = y_114[j_47];
                        NU32 X60Qx_355 = plain_9_plaeghy0s(IL64(2), x_162[i_49], v_38);
                        s0_28 = plain_9_plaeghy0s(IL64(0), s0_28, X60Qx_355);
                        NU32 X60Qx_356 = plain_9_plaeghy0s(IL64(2), x_162[((NI64)(i_49 + d1_14))], v_38);
                        s1_21 = plain_9_plaeghy0s(IL64(0), s1_21, X60Qx_356);
                        NU32 X60Qx_357 = plain_9_plaeghy0s(IL64(2), x_162[((NI64)(i_49 + d2_14))], v_38);
                        s2_14 = plain_9_plaeghy0s(IL64(0), s2_14, X60Qx_357);
                        NU32 X60Qx_358 = plain_9_plaeghy0s(IL64(2), x_162[((NI64)(i_49 + d3_14))], v_38);
                        s3_14 = plain_9_plaeghy0s(IL64(0), s3_14, X60Qx_358);
                        NU32 X60Qx_359 = plain_9_plaeghy0s(IL64(2), x_162[((NI64)(i_49 + d4_7))], v_38);
                        s4_7 = plain_9_plaeghy0s(IL64(0), s4_7, X60Qx_359);
                        NU32 X60Qx_360 = plain_9_plaeghy0s(IL64(2), x_162[((NI64)(i_49 + d5_7))], v_38);
                        s5_7 = plain_9_plaeghy0s(IL64(0), s5_7, X60Qx_360);
                        NU32 X60Qx_361 = plain_9_plaeghy0s(IL64(2), x_162[((NI64)(i_49 + d6_7))], v_38);
                        s6_7 = plain_9_plaeghy0s(IL64(0), s6_7, X60Qx_361);
                        NU32 X60Qx_362 = plain_9_plaeghy0s(IL64(2), x_162[((NI64)(i_49 + d7_7))], v_38);
                        s7_7 = plain_9_plaeghy0s(IL64(0), s7_7, X60Qx_362);
                        i_49 = ((NI64)(i_49 + (*p_114).xc_0));
                        j_47 = ((NI64)(j_47 + (*p_114).yr_0));
                        k_44 = ((NI64)(k_44 + IL64(1)));}
                      if (!(k_44 < (*p_114).k_0)) break;}}
                  ;
                  XC2QXB4Qlx_5: ;
                  z_115[((NI64)(row_14 + c_33))] = s0_28;
                  z_115[((NI64)(((NI64)(row_14 + m_25)) + c_33))] = s1_21;
                  z_115[((NI64)(((NI64)(row_14 + ((NI64)(IL64(2) * m_25)))) + c_33))] = s2_14;
                  z_115[((NI64)(((NI64)(row_14 + ((NI64)(IL64(3) * m_25)))) + c_33))] = s3_14;
                  z_115[((NI64)(((NI64)(row_14 + ((NI64)(IL64(4) * m_25)))) + c_33))] = s4_7;
                  if  (IL64(5) < left_7) {
                    {
                      z_115[((NI64)(((NI64)(row_14 + ((NI64)(IL64(5) * m_25)))) + c_33))] = s5_7;}}
                  ;
                  if  (IL64(6) < left_7) {
                    {
                      z_115[((NI64)(((NI64)(row_14 + ((NI64)(IL64(6) * m_25)))) + c_33))] = s6_7;}}
                  ;
                  if  (IL64(7) < left_7) {
                    {
                      z_115[((NI64)(((NI64)(row_14 + ((NI64)(IL64(7) * m_25)))) + c_33))] = s7_7;}}
                  ;
                  c_33 = ((NI64)(c_33 + IL64(1)));}
                if (!(c_33 < m_25)) break;}}
            ;
            XC2QXB4Qlx_3: ;
            r_25 = ((NI64)(r_25 + IL64(8)));}}
        else {
          {
            if  (IL64(3) <= left_7) {
              {
                NI64 d1_15 = (*p_114).xr_0;
                NI64 d2_15 = ((NI64)(IL64(2) * (*p_114).xr_0));
                NI64 X60Qx_363;
                if  (IL64(3) < left_7) {
                  {
                    X60Qx_363 = ((NI64)(IL64(3) * (*p_114).xr_0));}}
                else {
                  {
                    X60Qx_363 = IL64(0);}}
                ;
                NI64 d3_15 = X60Qx_363;
                if  (c_33 < m_25) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_50 = first_7;
                      NI64* X60Qx_364 = getQ_8_Ii9b88k_ans73xenm((&(*p_114).ys_0), t_84);
                      NI64 j_48 = ((NI64)((*X60Qx_364) + ((NI64)(c_33 * (*p_114).yc_0))));
                      NU32 s0_29 = none_111;
                      NU32 s1_22 = none_111;
                      NU32 s2_15 = none_111;
                      NU32 s3_15 = none_111;
                      NI64 k_45 = IL64(0);
                      if  (k_45 < (*p_114).k_0) {
                        while  (NIM_TRUE) {
                          {
                            NU32 v_39 = y_114[j_48];
                            NU32 X60Qx_365 = plain_9_plaeghy0s(IL64(2), x_162[i_50], v_39);
                            s0_29 = plain_9_plaeghy0s(IL64(0), s0_29, X60Qx_365);
                            NU32 X60Qx_366 = plain_9_plaeghy0s(IL64(2), x_162[((NI64)(i_50 + d1_15))], v_39);
                            s1_22 = plain_9_plaeghy0s(IL64(0), s1_22, X60Qx_366);
                            NU32 X60Qx_367 = plain_9_plaeghy0s(IL64(2), x_162[((NI64)(i_50 + d2_15))], v_39);
                            s2_15 = plain_9_plaeghy0s(IL64(0), s2_15, X60Qx_367);
                            NU32 X60Qx_368 = plain_9_plaeghy0s(IL64(2), x_162[((NI64)(i_50 + d3_15))], v_39);
                            s3_15 = plain_9_plaeghy0s(IL64(0), s3_15, X60Qx_368);
                            i_50 = ((NI64)(i_50 + (*p_114).xc_0));
                            j_48 = ((NI64)(j_48 + (*p_114).yr_0));
                            k_45 = ((NI64)(k_45 + IL64(1)));}
                          if (!(k_45 < (*p_114).k_0)) break;}}
                      ;
                      XC2QXB4Qlx_9: ;
                      z_115[((NI64)(row_14 + c_33))] = s0_29;
                      z_115[((NI64)(((NI64)(row_14 + m_25)) + c_33))] = s1_22;
                      z_115[((NI64)(((NI64)(row_14 + ((NI64)(IL64(2) * m_25)))) + c_33))] = s2_15;
                      if  (IL64(3) < left_7) {
                        {
                          z_115[((NI64)(((NI64)(row_14 + ((NI64)(IL64(3) * m_25)))) + c_33))] = s3_15;}}
                      ;
                      c_33 = ((NI64)(c_33 + IL64(1)));}
                    if (!(c_33 < m_25)) break;}}
                ;
                XC2QXB4Qlx_7: ;
                r_25 = ((NI64)(r_25 + IL64(4)));}}
            else {
              {
                if  (left_7 == IL64(2)) {
                  {
                    if  (c_33 < m_25) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_51 = first_7;
                          NI64* X60Qx_369 = getQ_8_Ii9b88k_ans73xenm((&(*p_114).ys_0), t_84);
                          NI64 j_49 = ((NI64)((*X60Qx_369) + ((NI64)(c_33 * (*p_114).yc_0))));
                          NU32 s0_30 = none_111;
                          NU32 s1_23 = none_111;
                          NI64 k_46 = IL64(0);
                          if  (k_46 < (*p_114).k_0) {
                            while  (NIM_TRUE) {
                              {
                                NU32 v_40 = y_114[j_49];
                                NU32 X60Qx_370 = plain_9_plaeghy0s(IL64(2), x_162[i_51], v_40);
                                s0_30 = plain_9_plaeghy0s(IL64(0), s0_30, X60Qx_370);
                                NU32 X60Qx_371 = plain_9_plaeghy0s(IL64(2), x_162[((NI64)(i_51 + (*p_114).xr_0))], v_40);
                                s1_23 = plain_9_plaeghy0s(IL64(0), s1_23, X60Qx_371);
                                i_51 = ((NI64)(i_51 + (*p_114).xc_0));
                                j_49 = ((NI64)(j_49 + (*p_114).yr_0));
                                k_46 = ((NI64)(k_46 + IL64(1)));}
                              if (!(k_46 < (*p_114).k_0)) break;}}
                          ;
                          XC2QXB4Qlx_13: ;
                          z_115[((NI64)(row_14 + c_33))] = s0_30;
                          z_115[((NI64)(((NI64)(row_14 + m_25)) + c_33))] = s1_23;
                          c_33 = ((NI64)(c_33 + IL64(1)));}
                        if (!(c_33 < m_25)) break;}}
                    ;
                    XC2QXB4Qlx_11: ;
                    r_25 = ((NI64)(r_25 + IL64(2)));}}
                else {
                  {
                    if  (c_33 < m_25) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_52 = first_7;
                          NI64* X60Qx_372 = getQ_8_Ii9b88k_ans73xenm((&(*p_114).ys_0), t_84);
                          NI64 j_50 = ((NI64)((*X60Qx_372) + ((NI64)(c_33 * (*p_114).yc_0))));
                          NU32 s0_31 = none_111;
                          NI64 k_47 = IL64(0);
                          if  (k_47 < (*p_114).k_0) {
                            while  (NIM_TRUE) {
                              {
                                NU32 X60Qx_373 = plain_9_plaeghy0s(IL64(2), x_162[i_52], y_114[j_50]);
                                s0_31 = plain_9_plaeghy0s(IL64(0), s0_31, X60Qx_373);
                                i_52 = ((NI64)(i_52 + (*p_114).xc_0));
                                j_50 = ((NI64)(j_50 + (*p_114).yr_0));
                                k_47 = ((NI64)(k_47 + IL64(1)));}
                              if (!(k_47 < (*p_114).k_0)) break;}}
                          ;
                          XC2QXB4Qlx_17: ;
                          z_115[((NI64)(row_14 + c_33))] = s0_31;
                          c_33 = ((NI64)(c_33 + IL64(1)));}
                        if (!(c_33 < m_25)) break;}}
                    ;
                    XC2QXB4Qlx_15: ;
                    r_25 = ((NI64)(r_25 + IL64(1)));}}
                ;}}
            ;}}
        ;}
      if (!(r_25 < (*p_114).n_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;}
void turned_0_I3amp8q_proukbwr2(MatPlan_0_proukbwr2* p_115, NI64 t_85, NU32* x_163, NU32* y_115, NU32* z_116, NU32 none_112){
  NI64* X60Qx_374 = getQ_8_Ii9b88k_ans73xenm((&(*p_115).ys_0), t_85);
  seq_0_Iotb7mc_alg6wab0a X60Qx_375 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
    .a = {
      (*X60Qx_374)}}
  );
  NI64* X60Qx_376 = getQ_8_Ii9b88k_ans73xenm((&(*p_115).xs_0), t_85);
  seq_0_Iotb7mc_alg6wab0a X60Qx_377 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
    .a = {
      (*X60Qx_376)}}
  );
  seq_0_Iotb7mc_alg6wab0a X60Qtmp_12 = X60Qx_375;
  seq_0_Iotb7mc_alg6wab0a X60Qtmp_13 = X60Qx_377;
  MatPlan_0_proukbwr2 q_7 = (MatPlan_0_proukbwr2){
    .xs_0 = X60Qtmp_12, .ys_0 = X60Qtmp_13, .n_0 = (*p_115).m_0, .k_0 = (*p_115).k_0, .m_0 = (*p_115).n_0, .xr_0 = (*p_115).yc_0, .xc_0 = (*p_115).yr_0, .yr_0 = (*p_115).xc_0, .yc_0 = (*p_115).xr_0}
  ;
  seq_0_Igsxz3n_proukbwr2 held_7 = unwritten_0_Isvapjn1_proukbwr2(((NI64)((*p_115).n_0 * (*p_115).m_0)), NIM_FALSE);
  NU32* w_7 = rowToWrite_0_Iu5fwe7_proukbwr2((&held_7));
  rowsTogether_0_It41rc91_proukbwr2((&q_7), IL64(0), IL64(0), y_115, x_163, w_7, none_112);
  NI64 base_24 = ((NI64)(((NI64)(t_85 * (*p_115).n_0)) * (*p_115).m_0));
  NI64 r_26 = IL64(0);
  if  (r_26 < (*p_115).n_0) {
    while  (NIM_TRUE) {
      {
        NI64 c_34 = IL64(0);
        if  (c_34 < (*p_115).m_0) {
          while  (NIM_TRUE) {
            {
              z_116[((NI64)(((NI64)(base_24 + ((NI64)(r_26 * (*p_115).m_0)))) + c_34))] = w_7[((NI64)(((NI64)(c_34 * (*p_115).n_0)) + r_26))];
              c_34 = ((NI64)(c_34 + IL64(1)));}
            if (!(c_34 < (*p_115).m_0)) break;}}
        ;
        XC2QXB4Qlx_3: ;
        r_26 = ((NI64)(r_26 + IL64(1)));}
      if (!(r_26 < (*p_115).n_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  eQdestroy_1_Ib6pp1_proukbwr2(held_7);
  eQdestroyQ_SX4datX50lanX2e0X2eproukbwr2_0_proukbwr2((&q_7));}
N_NOINLINE void rowsTogether_0_It41rc91_proukbwr2(MatPlan_0_proukbwr2* p_116, NI64 t_86, NI64 base_25, NU32* x_164, NU32* y_116, NU32* z_117, NU32 none_113){
  NI64 m_26 = (*p_116).m_0;
  NI64 c_35 = IL64(0);
  if  (c_35 < ((NI64)((*p_116).n_0 * m_26))) {
    while  (NIM_TRUE) {
      {
        z_117[((NI64)(base_25 + c_35))] = none_113;
        c_35 = ((NI64)(c_35 + IL64(1)));}
      if (!(c_35 < ((NI64)((*p_116).n_0 * m_26)))) break;}}
  ;
  XC2QXB4Qlx_1: ;
  NI64 start_15 = IL64(0);
  if  (start_15 < (*p_116).k_0) {
    while  (NIM_TRUE) {
      {
        NI64 stop_7 = min_3_sysvq0asl(((NI64)(start_15 + ((NI64)IL64(64)))), (*p_116).k_0);
        NI64 r_27 = IL64(0);
        if  (r_27 < (*p_116).n_0) {
          while  (NIM_TRUE) {
            {
              NI64 row_15 = ((NI64)(base_25 + ((NI64)(r_27 * m_26))));
              NI64* X60Qx_378 = getQ_8_Ii9b88k_ans73xenm((&(*p_116).xs_0), t_86);
              NI64 i_53 = ((NI64)(((NI64)((*X60Qx_378) + ((NI64)(r_27 * (*p_116).xr_0)))) + ((NI64)(start_15 * (*p_116).xc_0))));
              NI64* X60Qx_379 = getQ_8_Ii9b88k_ans73xenm((&(*p_116).ys_0), t_86);
              NI64 j_51 = ((NI64)((*X60Qx_379) + ((NI64)(start_15 * (*p_116).yr_0))));
              NI64 k_48 = start_15;
              if  (((NI64)(k_48 + IL64(4))) <= stop_7) {
                while  (NIM_TRUE) {
                  {
                    NU32 x0_14 = x_164[i_53];
                    NU32 x1_7 = x_164[((NI64)(i_53 + (*p_116).xc_0))];
                    NU32 x2_7 = x_164[((NI64)(i_53 + ((NI64)(IL64(2) * (*p_116).xc_0))))];
                    NU32 x3_7 = x_164[((NI64)(i_53 + ((NI64)(IL64(3) * (*p_116).xc_0))))];
                    NI64 j1_7 = ((NI64)(j_51 + (*p_116).yr_0));
                    NI64 j2_7 = ((NI64)(j1_7 + (*p_116).yr_0));
                    NI64 j3_7 = ((NI64)(j2_7 + (*p_116).yr_0));
                    c_35 = IL64(0);
                    if  (c_35 < m_26) {
                      while  (NIM_TRUE) {
                        {
                          NU32 v_41 = z_117[((NI64)(row_15 + c_35))];
                          NU32 X60Qx_380 = plain_9_plaeghy0s(IL64(2), x0_14, y_116[((NI64)(j_51 + c_35))]);
                          v_41 = plain_9_plaeghy0s(IL64(0), v_41, X60Qx_380);
                          NU32 X60Qx_381 = plain_9_plaeghy0s(IL64(2), x1_7, y_116[((NI64)(j1_7 + c_35))]);
                          v_41 = plain_9_plaeghy0s(IL64(0), v_41, X60Qx_381);
                          NU32 X60Qx_382 = plain_9_plaeghy0s(IL64(2), x2_7, y_116[((NI64)(j2_7 + c_35))]);
                          v_41 = plain_9_plaeghy0s(IL64(0), v_41, X60Qx_382);
                          NU32 X60Qx_383 = plain_9_plaeghy0s(IL64(2), x3_7, y_116[((NI64)(j3_7 + c_35))]);
                          v_41 = plain_9_plaeghy0s(IL64(0), v_41, X60Qx_383);
                          z_117[((NI64)(row_15 + c_35))] = v_41;
                          c_35 = ((NI64)(c_35 + IL64(1)));}
                        if (!(c_35 < m_26)) break;}}
                    ;
                    XC2QXB4Qlx_9: ;
                    i_53 = ((NI64)(i_53 + ((NI64)(IL64(4) * (*p_116).xc_0))));
                    j_51 = ((NI64)(j3_7 + (*p_116).yr_0));
                    k_48 = ((NI64)(k_48 + IL64(4)));}
                  if (!(((NI64)(k_48 + IL64(4))) <= stop_7)) break;}}
              ;
              XC2QXB4Qlx_7: ;
              if  (k_48 < stop_7) {
                while  (NIM_TRUE) {
                  {
                    NU32 x0_15 = x_164[i_53];
                    c_35 = IL64(0);
                    if  (c_35 < m_26) {
                      while  (NIM_TRUE) {
                        {
                          NU32 X60Qx_384 = plain_9_plaeghy0s(IL64(2), x0_15, y_116[((NI64)(j_51 + c_35))]);
                          NU32 X60Qx_385 = plain_9_plaeghy0s(IL64(0), z_117[((NI64)(row_15 + c_35))], X60Qx_384);
                          z_117[((NI64)(row_15 + c_35))] = X60Qx_385;
                          c_35 = ((NI64)(c_35 + IL64(1)));}
                        if (!(c_35 < m_26)) break;}}
                    ;
                    XC2QXB4Qlx_13: ;
                    i_53 = ((NI64)(i_53 + (*p_116).xc_0));
                    j_51 = ((NI64)(j_51 + (*p_116).yr_0));
                    k_48 = ((NI64)(k_48 + IL64(1)));}
                  if (!(k_48 < stop_7)) break;}}
              ;
              XC2QXB4Qlx_11: ;
              r_27 = ((NI64)(r_27 + IL64(1)));}
            if (!(r_27 < (*p_116).n_0)) break;}}
        ;
        XC2QXB4Qlx_5: ;
        start_15 = stop_7;}
      if (!(start_15 < (*p_116).k_0)) break;}}
  ;
  XC2QXB4Qlx_3: ;}
N_NOINLINE void sumsTogether_0_Idmzal51_proukbwr2(MatPlan_0_proukbwr2* p_117, NI64 t_87, NU64* x_165, NU64* y_117, NU64* z_118, NU64 none_114){
  NI64 start_16 = IL64(0);
  if  (start_16 < (*p_117).n_0) {
    while  (NIM_TRUE) {
      {
        NI64 many_8 = min_3_sysvq0asl(((NI64)IL64(1024)), ((NI64)((*p_117).n_0 - start_16)));
        NI64 at_30 = ((NI64)(((NI64)(t_87 * (*p_117).n_0)) + start_16));
        NI64 c_36 = IL64(0);
        if  (c_36 < many_8) {
          while  (NIM_TRUE) {
            {
              z_118[((NI64)(at_30 + c_36))] = none_114;
              c_36 = ((NI64)(c_36 + IL64(1)));}
            if (!(c_36 < many_8)) break;}}
        ;
        XC2QXB4Qlx_3: ;
        NI64* X60Qx_386 = getQ_8_Ii9b88k_ans73xenm((&(*p_117).xs_0), t_87);
        NI64 i_54 = ((NI64)((*X60Qx_386) + start_16));
        NI64* X60Qx_387 = getQ_8_Ii9b88k_ans73xenm((&(*p_117).ys_0), t_87);
        NI64 j_52 = (*X60Qx_387);
        NI64 k_49 = IL64(0);
        if  (((NI64)(k_49 + IL64(4))) <= (*p_117).k_0) {
          while  (NIM_TRUE) {
            {
              NU64 y0_16 = y_117[j_52];
              NU64 y1_8 = y_117[((NI64)(j_52 + (*p_117).yr_0))];
              NU64 y2_8 = y_117[((NI64)(j_52 + ((NI64)(IL64(2) * (*p_117).yr_0))))];
              NU64 y3_8 = y_117[((NI64)(j_52 + ((NI64)(IL64(3) * (*p_117).yr_0))))];
              NI64 i1_8 = ((NI64)(i_54 + (*p_117).xc_0));
              NI64 i2_8 = ((NI64)(i1_8 + (*p_117).xc_0));
              NI64 i3_8 = ((NI64)(i2_8 + (*p_117).xc_0));
              c_36 = IL64(0);
              if  (c_36 < many_8) {
                while  (NIM_TRUE) {
                  {
                    NU64 v_42 = z_118[((NI64)(at_30 + c_36))];
                    NU64 X60Qx_388 = plain_10_plaeghy0s(IL64(2), x_165[((NI64)(i_54 + c_36))], y0_16);
                    v_42 = plain_10_plaeghy0s(IL64(0), v_42, X60Qx_388);
                    NU64 X60Qx_389 = plain_10_plaeghy0s(IL64(2), x_165[((NI64)(i1_8 + c_36))], y1_8);
                    v_42 = plain_10_plaeghy0s(IL64(0), v_42, X60Qx_389);
                    NU64 X60Qx_390 = plain_10_plaeghy0s(IL64(2), x_165[((NI64)(i2_8 + c_36))], y2_8);
                    v_42 = plain_10_plaeghy0s(IL64(0), v_42, X60Qx_390);
                    NU64 X60Qx_391 = plain_10_plaeghy0s(IL64(2), x_165[((NI64)(i3_8 + c_36))], y3_8);
                    v_42 = plain_10_plaeghy0s(IL64(0), v_42, X60Qx_391);
                    z_118[((NI64)(at_30 + c_36))] = v_42;
                    c_36 = ((NI64)(c_36 + IL64(1)));}
                  if (!(c_36 < many_8)) break;}}
              ;
              XC2QXB4Qlx_7: ;
              i_54 = ((NI64)(i3_8 + (*p_117).xc_0));
              j_52 = ((NI64)(j_52 + ((NI64)(IL64(4) * (*p_117).yr_0))));
              k_49 = ((NI64)(k_49 + IL64(4)));}
            if (!(((NI64)(k_49 + IL64(4))) <= (*p_117).k_0)) break;}}
        ;
        XC2QXB4Qlx_5: ;
        if  (k_49 < (*p_117).k_0) {
          while  (NIM_TRUE) {
            {
              NU64 y0_17 = y_117[j_52];
              c_36 = IL64(0);
              if  (c_36 < many_8) {
                while  (NIM_TRUE) {
                  {
                    NU64 X60Qx_392 = plain_10_plaeghy0s(IL64(2), x_165[((NI64)(i_54 + c_36))], y0_17);
                    NU64 X60Qx_393 = plain_10_plaeghy0s(IL64(0), z_118[((NI64)(at_30 + c_36))], X60Qx_392);
                    z_118[((NI64)(at_30 + c_36))] = X60Qx_393;
                    c_36 = ((NI64)(c_36 + IL64(1)));}
                  if (!(c_36 < many_8)) break;}}
              ;
              XC2QXB4Qlx_11: ;
              i_54 = ((NI64)(i_54 + (*p_117).xc_0));
              j_52 = ((NI64)(j_52 + (*p_117).yr_0));
              k_49 = ((NI64)(k_49 + IL64(1)));}
            if (!(k_49 < (*p_117).k_0)) break;}}
        ;
        XC2QXB4Qlx_9: ;
        start_16 = ((NI64)(start_16 + many_8));}
      if (!(start_16 < (*p_117).n_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;}
N_NOINLINE void sumsOfRows_0_Ioj7hg9_proukbwr2(MatPlan_0_proukbwr2* p_118, NI64 t_88, NU64* x_166, NU64* y_118, NU64* z_119, NU64 none_115){
  NI64 m_27 = (*p_118).m_0;
  NI64 r_28 = IL64(0);
  if  (r_28 < (*p_118).n_0) {
    while  (NIM_TRUE) {
      {
        NI64 X60Qx_394;
        if  (NIM_TRUE) {
          {
            X60Qx_394 = ((NI64)((*p_118).n_0 - r_28));}}
        else {
          {
            X60Qx_394 = IL64(1);}}
        ;
        NI64 left_8 = X60Qx_394;
        NI64* X60Qx_395 = getQ_8_Ii9b88k_ans73xenm((&(*p_118).xs_0), t_88);
        NI64 first_8 = ((NI64)((*X60Qx_395) + ((NI64)(r_28 * (*p_118).xr_0))));
        NI64 row_16 = ((NI64)(((NI64)(((NI64)(t_88 * (*p_118).n_0)) + r_28)) * m_27));
        NI64 c_37 = IL64(0);
        if  (IL64(5) <= left_8) {
          {
            NI64 d1_16 = (*p_118).xr_0;
            NI64 d2_16 = ((NI64)(IL64(2) * (*p_118).xr_0));
            NI64 d3_16 = ((NI64)(IL64(3) * (*p_118).xr_0));
            NI64 d4_8 = ((NI64)(IL64(4) * (*p_118).xr_0));
            NI64 X60Qx_396;
            if  (IL64(5) < left_8) {
              {
                X60Qx_396 = ((NI64)(IL64(5) * (*p_118).xr_0));}}
            else {
              {
                X60Qx_396 = IL64(0);}}
            ;
            NI64 d5_8 = X60Qx_396;
            NI64 X60Qx_397;
            if  (IL64(6) < left_8) {
              {
                X60Qx_397 = ((NI64)(IL64(6) * (*p_118).xr_0));}}
            else {
              {
                X60Qx_397 = IL64(0);}}
            ;
            NI64 d6_8 = X60Qx_397;
            NI64 X60Qx_398;
            if  (IL64(7) < left_8) {
              {
                X60Qx_398 = ((NI64)(IL64(7) * (*p_118).xr_0));}}
            else {
              {
                X60Qx_398 = IL64(0);}}
            ;
            NI64 d7_8 = X60Qx_398;
            if  (c_37 < m_27) {
              while  (NIM_TRUE) {
                {
                  NI64 i_55 = first_8;
                  NI64* X60Qx_399 = getQ_8_Ii9b88k_ans73xenm((&(*p_118).ys_0), t_88);
                  NI64 j_53 = ((NI64)((*X60Qx_399) + ((NI64)(c_37 * (*p_118).yc_0))));
                  NU64 s0_32 = none_115;
                  NU64 s1_24 = none_115;
                  NU64 s2_16 = none_115;
                  NU64 s3_16 = none_115;
                  NU64 s4_8 = none_115;
                  NU64 s5_8 = none_115;
                  NU64 s6_8 = none_115;
                  NU64 s7_8 = none_115;
                  NI64 k_50 = IL64(0);
                  if  (k_50 < (*p_118).k_0) {
                    while  (NIM_TRUE) {
                      {
                        NU64 v_43 = y_118[j_53];
                        NU64 X60Qx_400 = plain_10_plaeghy0s(IL64(2), x_166[i_55], v_43);
                        s0_32 = plain_10_plaeghy0s(IL64(0), s0_32, X60Qx_400);
                        NU64 X60Qx_401 = plain_10_plaeghy0s(IL64(2), x_166[((NI64)(i_55 + d1_16))], v_43);
                        s1_24 = plain_10_plaeghy0s(IL64(0), s1_24, X60Qx_401);
                        NU64 X60Qx_402 = plain_10_plaeghy0s(IL64(2), x_166[((NI64)(i_55 + d2_16))], v_43);
                        s2_16 = plain_10_plaeghy0s(IL64(0), s2_16, X60Qx_402);
                        NU64 X60Qx_403 = plain_10_plaeghy0s(IL64(2), x_166[((NI64)(i_55 + d3_16))], v_43);
                        s3_16 = plain_10_plaeghy0s(IL64(0), s3_16, X60Qx_403);
                        NU64 X60Qx_404 = plain_10_plaeghy0s(IL64(2), x_166[((NI64)(i_55 + d4_8))], v_43);
                        s4_8 = plain_10_plaeghy0s(IL64(0), s4_8, X60Qx_404);
                        NU64 X60Qx_405 = plain_10_plaeghy0s(IL64(2), x_166[((NI64)(i_55 + d5_8))], v_43);
                        s5_8 = plain_10_plaeghy0s(IL64(0), s5_8, X60Qx_405);
                        NU64 X60Qx_406 = plain_10_plaeghy0s(IL64(2), x_166[((NI64)(i_55 + d6_8))], v_43);
                        s6_8 = plain_10_plaeghy0s(IL64(0), s6_8, X60Qx_406);
                        NU64 X60Qx_407 = plain_10_plaeghy0s(IL64(2), x_166[((NI64)(i_55 + d7_8))], v_43);
                        s7_8 = plain_10_plaeghy0s(IL64(0), s7_8, X60Qx_407);
                        i_55 = ((NI64)(i_55 + (*p_118).xc_0));
                        j_53 = ((NI64)(j_53 + (*p_118).yr_0));
                        k_50 = ((NI64)(k_50 + IL64(1)));}
                      if (!(k_50 < (*p_118).k_0)) break;}}
                  ;
                  XC2QXB4Qlx_5: ;
                  z_119[((NI64)(row_16 + c_37))] = s0_32;
                  z_119[((NI64)(((NI64)(row_16 + m_27)) + c_37))] = s1_24;
                  z_119[((NI64)(((NI64)(row_16 + ((NI64)(IL64(2) * m_27)))) + c_37))] = s2_16;
                  z_119[((NI64)(((NI64)(row_16 + ((NI64)(IL64(3) * m_27)))) + c_37))] = s3_16;
                  z_119[((NI64)(((NI64)(row_16 + ((NI64)(IL64(4) * m_27)))) + c_37))] = s4_8;
                  if  (IL64(5) < left_8) {
                    {
                      z_119[((NI64)(((NI64)(row_16 + ((NI64)(IL64(5) * m_27)))) + c_37))] = s5_8;}}
                  ;
                  if  (IL64(6) < left_8) {
                    {
                      z_119[((NI64)(((NI64)(row_16 + ((NI64)(IL64(6) * m_27)))) + c_37))] = s6_8;}}
                  ;
                  if  (IL64(7) < left_8) {
                    {
                      z_119[((NI64)(((NI64)(row_16 + ((NI64)(IL64(7) * m_27)))) + c_37))] = s7_8;}}
                  ;
                  c_37 = ((NI64)(c_37 + IL64(1)));}
                if (!(c_37 < m_27)) break;}}
            ;
            XC2QXB4Qlx_3: ;
            r_28 = ((NI64)(r_28 + IL64(8)));}}
        else {
          {
            if  (IL64(3) <= left_8) {
              {
                NI64 d1_17 = (*p_118).xr_0;
                NI64 d2_17 = ((NI64)(IL64(2) * (*p_118).xr_0));
                NI64 X60Qx_408;
                if  (IL64(3) < left_8) {
                  {
                    X60Qx_408 = ((NI64)(IL64(3) * (*p_118).xr_0));}}
                else {
                  {
                    X60Qx_408 = IL64(0);}}
                ;
                NI64 d3_17 = X60Qx_408;
                if  (c_37 < m_27) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_56 = first_8;
                      NI64* X60Qx_409 = getQ_8_Ii9b88k_ans73xenm((&(*p_118).ys_0), t_88);
                      NI64 j_54 = ((NI64)((*X60Qx_409) + ((NI64)(c_37 * (*p_118).yc_0))));
                      NU64 s0_33 = none_115;
                      NU64 s1_25 = none_115;
                      NU64 s2_17 = none_115;
                      NU64 s3_17 = none_115;
                      NI64 k_51 = IL64(0);
                      if  (k_51 < (*p_118).k_0) {
                        while  (NIM_TRUE) {
                          {
                            NU64 v_44 = y_118[j_54];
                            NU64 X60Qx_410 = plain_10_plaeghy0s(IL64(2), x_166[i_56], v_44);
                            s0_33 = plain_10_plaeghy0s(IL64(0), s0_33, X60Qx_410);
                            NU64 X60Qx_411 = plain_10_plaeghy0s(IL64(2), x_166[((NI64)(i_56 + d1_17))], v_44);
                            s1_25 = plain_10_plaeghy0s(IL64(0), s1_25, X60Qx_411);
                            NU64 X60Qx_412 = plain_10_plaeghy0s(IL64(2), x_166[((NI64)(i_56 + d2_17))], v_44);
                            s2_17 = plain_10_plaeghy0s(IL64(0), s2_17, X60Qx_412);
                            NU64 X60Qx_413 = plain_10_plaeghy0s(IL64(2), x_166[((NI64)(i_56 + d3_17))], v_44);
                            s3_17 = plain_10_plaeghy0s(IL64(0), s3_17, X60Qx_413);
                            i_56 = ((NI64)(i_56 + (*p_118).xc_0));
                            j_54 = ((NI64)(j_54 + (*p_118).yr_0));
                            k_51 = ((NI64)(k_51 + IL64(1)));}
                          if (!(k_51 < (*p_118).k_0)) break;}}
                      ;
                      XC2QXB4Qlx_9: ;
                      z_119[((NI64)(row_16 + c_37))] = s0_33;
                      z_119[((NI64)(((NI64)(row_16 + m_27)) + c_37))] = s1_25;
                      z_119[((NI64)(((NI64)(row_16 + ((NI64)(IL64(2) * m_27)))) + c_37))] = s2_17;
                      if  (IL64(3) < left_8) {
                        {
                          z_119[((NI64)(((NI64)(row_16 + ((NI64)(IL64(3) * m_27)))) + c_37))] = s3_17;}}
                      ;
                      c_37 = ((NI64)(c_37 + IL64(1)));}
                    if (!(c_37 < m_27)) break;}}
                ;
                XC2QXB4Qlx_7: ;
                r_28 = ((NI64)(r_28 + IL64(4)));}}
            else {
              {
                if  (left_8 == IL64(2)) {
                  {
                    if  (c_37 < m_27) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_57 = first_8;
                          NI64* X60Qx_414 = getQ_8_Ii9b88k_ans73xenm((&(*p_118).ys_0), t_88);
                          NI64 j_55 = ((NI64)((*X60Qx_414) + ((NI64)(c_37 * (*p_118).yc_0))));
                          NU64 s0_34 = none_115;
                          NU64 s1_26 = none_115;
                          NI64 k_52 = IL64(0);
                          if  (k_52 < (*p_118).k_0) {
                            while  (NIM_TRUE) {
                              {
                                NU64 v_45 = y_118[j_55];
                                NU64 X60Qx_415 = plain_10_plaeghy0s(IL64(2), x_166[i_57], v_45);
                                s0_34 = plain_10_plaeghy0s(IL64(0), s0_34, X60Qx_415);
                                NU64 X60Qx_416 = plain_10_plaeghy0s(IL64(2), x_166[((NI64)(i_57 + (*p_118).xr_0))], v_45);
                                s1_26 = plain_10_plaeghy0s(IL64(0), s1_26, X60Qx_416);
                                i_57 = ((NI64)(i_57 + (*p_118).xc_0));
                                j_55 = ((NI64)(j_55 + (*p_118).yr_0));
                                k_52 = ((NI64)(k_52 + IL64(1)));}
                              if (!(k_52 < (*p_118).k_0)) break;}}
                          ;
                          XC2QXB4Qlx_13: ;
                          z_119[((NI64)(row_16 + c_37))] = s0_34;
                          z_119[((NI64)(((NI64)(row_16 + m_27)) + c_37))] = s1_26;
                          c_37 = ((NI64)(c_37 + IL64(1)));}
                        if (!(c_37 < m_27)) break;}}
                    ;
                    XC2QXB4Qlx_11: ;
                    r_28 = ((NI64)(r_28 + IL64(2)));}}
                else {
                  {
                    if  (c_37 < m_27) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_58 = first_8;
                          NI64* X60Qx_417 = getQ_8_Ii9b88k_ans73xenm((&(*p_118).ys_0), t_88);
                          NI64 j_56 = ((NI64)((*X60Qx_417) + ((NI64)(c_37 * (*p_118).yc_0))));
                          NU64 s0_35 = none_115;
                          NI64 k_53 = IL64(0);
                          if  (k_53 < (*p_118).k_0) {
                            while  (NIM_TRUE) {
                              {
                                NU64 X60Qx_418 = plain_10_plaeghy0s(IL64(2), x_166[i_58], y_118[j_56]);
                                s0_35 = plain_10_plaeghy0s(IL64(0), s0_35, X60Qx_418);
                                i_58 = ((NI64)(i_58 + (*p_118).xc_0));
                                j_56 = ((NI64)(j_56 + (*p_118).yr_0));
                                k_53 = ((NI64)(k_53 + IL64(1)));}
                              if (!(k_53 < (*p_118).k_0)) break;}}
                          ;
                          XC2QXB4Qlx_17: ;
                          z_119[((NI64)(row_16 + c_37))] = s0_35;
                          c_37 = ((NI64)(c_37 + IL64(1)));}
                        if (!(c_37 < m_27)) break;}}
                    ;
                    XC2QXB4Qlx_15: ;
                    r_28 = ((NI64)(r_28 + IL64(1)));}}
                ;}}
            ;}}
        ;}
      if (!(r_28 < (*p_118).n_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;}
void turned_0_I80wcv31_proukbwr2(MatPlan_0_proukbwr2* p_119, NI64 t_89, NU64* x_167, NU64* y_119, NU64* z_120, NU64 none_116){
  NI64* X60Qx_419 = getQ_8_Ii9b88k_ans73xenm((&(*p_119).ys_0), t_89);
  seq_0_Iotb7mc_alg6wab0a X60Qx_420 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
    .a = {
      (*X60Qx_419)}}
  );
  NI64* X60Qx_421 = getQ_8_Ii9b88k_ans73xenm((&(*p_119).xs_0), t_89);
  seq_0_Iotb7mc_alg6wab0a X60Qx_422 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
    .a = {
      (*X60Qx_421)}}
  );
  seq_0_Iotb7mc_alg6wab0a X60Qtmp_14 = X60Qx_420;
  seq_0_Iotb7mc_alg6wab0a X60Qtmp_15 = X60Qx_422;
  MatPlan_0_proukbwr2 q_8 = (MatPlan_0_proukbwr2){
    .xs_0 = X60Qtmp_14, .ys_0 = X60Qtmp_15, .n_0 = (*p_119).m_0, .k_0 = (*p_119).k_0, .m_0 = (*p_119).n_0, .xr_0 = (*p_119).yc_0, .xc_0 = (*p_119).yr_0, .yr_0 = (*p_119).xc_0, .yc_0 = (*p_119).xr_0}
  ;
  seq_0_Ijmiee61_con0ljxz8 held_8 = unwritten_0_Ionclzw_cpuy20tdr1(((NI64)((*p_119).n_0 * (*p_119).m_0)), NIM_FALSE);
  NU64* w_8 = rowToWrite_0_I2w98nq1_cpuy20tdr1((&held_8));
  rowsTogether_0_Il8yvpe_proukbwr2((&q_8), IL64(0), IL64(0), y_119, x_167, w_8, none_116);
  NI64 base_26 = ((NI64)(((NI64)(t_89 * (*p_119).n_0)) * (*p_119).m_0));
  NI64 r_29 = IL64(0);
  if  (r_29 < (*p_119).n_0) {
    while  (NIM_TRUE) {
      {
        NI64 c_38 = IL64(0);
        if  (c_38 < (*p_119).m_0) {
          while  (NIM_TRUE) {
            {
              z_120[((NI64)(((NI64)(base_26 + ((NI64)(r_29 * (*p_119).m_0)))) + c_38))] = w_8[((NI64)(((NI64)(c_38 * (*p_119).n_0)) + r_29))];
              c_38 = ((NI64)(c_38 + IL64(1)));}
            if (!(c_38 < (*p_119).m_0)) break;}}
        ;
        XC2QXB4Qlx_3: ;
        r_29 = ((NI64)(r_29 + IL64(1)));}
      if (!(r_29 < (*p_119).n_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  eQdestroy_1_Ic8bbvt1_con0ljxz8(held_8);
  eQdestroyQ_SX4datX50lanX2e0X2eproukbwr2_0_proukbwr2((&q_8));}
N_NOINLINE void rowsTogether_0_Il8yvpe_proukbwr2(MatPlan_0_proukbwr2* p_120, NI64 t_90, NI64 base_27, NU64* x_168, NU64* y_120, NU64* z_121, NU64 none_117){
  NI64 m_28 = (*p_120).m_0;
  NI64 c_39 = IL64(0);
  if  (c_39 < ((NI64)((*p_120).n_0 * m_28))) {
    while  (NIM_TRUE) {
      {
        z_121[((NI64)(base_27 + c_39))] = none_117;
        c_39 = ((NI64)(c_39 + IL64(1)));}
      if (!(c_39 < ((NI64)((*p_120).n_0 * m_28)))) break;}}
  ;
  XC2QXB4Qlx_1: ;
  NI64 start_17 = IL64(0);
  if  (start_17 < (*p_120).k_0) {
    while  (NIM_TRUE) {
      {
        NI64 stop_8 = min_3_sysvq0asl(((NI64)(start_17 + ((NI64)IL64(64)))), (*p_120).k_0);
        NI64 r_30 = IL64(0);
        if  (r_30 < (*p_120).n_0) {
          while  (NIM_TRUE) {
            {
              NI64 row_17 = ((NI64)(base_27 + ((NI64)(r_30 * m_28))));
              NI64* X60Qx_423 = getQ_8_Ii9b88k_ans73xenm((&(*p_120).xs_0), t_90);
              NI64 i_59 = ((NI64)(((NI64)((*X60Qx_423) + ((NI64)(r_30 * (*p_120).xr_0)))) + ((NI64)(start_17 * (*p_120).xc_0))));
              NI64* X60Qx_424 = getQ_8_Ii9b88k_ans73xenm((&(*p_120).ys_0), t_90);
              NI64 j_57 = ((NI64)((*X60Qx_424) + ((NI64)(start_17 * (*p_120).yr_0))));
              NI64 k_54 = start_17;
              if  (((NI64)(k_54 + IL64(4))) <= stop_8) {
                while  (NIM_TRUE) {
                  {
                    NU64 x0_16 = x_168[i_59];
                    NU64 x1_8 = x_168[((NI64)(i_59 + (*p_120).xc_0))];
                    NU64 x2_8 = x_168[((NI64)(i_59 + ((NI64)(IL64(2) * (*p_120).xc_0))))];
                    NU64 x3_8 = x_168[((NI64)(i_59 + ((NI64)(IL64(3) * (*p_120).xc_0))))];
                    NI64 j1_8 = ((NI64)(j_57 + (*p_120).yr_0));
                    NI64 j2_8 = ((NI64)(j1_8 + (*p_120).yr_0));
                    NI64 j3_8 = ((NI64)(j2_8 + (*p_120).yr_0));
                    c_39 = IL64(0);
                    if  (c_39 < m_28) {
                      while  (NIM_TRUE) {
                        {
                          NU64 v_46 = z_121[((NI64)(row_17 + c_39))];
                          NU64 X60Qx_425 = plain_10_plaeghy0s(IL64(2), x0_16, y_120[((NI64)(j_57 + c_39))]);
                          v_46 = plain_10_plaeghy0s(IL64(0), v_46, X60Qx_425);
                          NU64 X60Qx_426 = plain_10_plaeghy0s(IL64(2), x1_8, y_120[((NI64)(j1_8 + c_39))]);
                          v_46 = plain_10_plaeghy0s(IL64(0), v_46, X60Qx_426);
                          NU64 X60Qx_427 = plain_10_plaeghy0s(IL64(2), x2_8, y_120[((NI64)(j2_8 + c_39))]);
                          v_46 = plain_10_plaeghy0s(IL64(0), v_46, X60Qx_427);
                          NU64 X60Qx_428 = plain_10_plaeghy0s(IL64(2), x3_8, y_120[((NI64)(j3_8 + c_39))]);
                          v_46 = plain_10_plaeghy0s(IL64(0), v_46, X60Qx_428);
                          z_121[((NI64)(row_17 + c_39))] = v_46;
                          c_39 = ((NI64)(c_39 + IL64(1)));}
                        if (!(c_39 < m_28)) break;}}
                    ;
                    XC2QXB4Qlx_9: ;
                    i_59 = ((NI64)(i_59 + ((NI64)(IL64(4) * (*p_120).xc_0))));
                    j_57 = ((NI64)(j3_8 + (*p_120).yr_0));
                    k_54 = ((NI64)(k_54 + IL64(4)));}
                  if (!(((NI64)(k_54 + IL64(4))) <= stop_8)) break;}}
              ;
              XC2QXB4Qlx_7: ;
              if  (k_54 < stop_8) {
                while  (NIM_TRUE) {
                  {
                    NU64 x0_17 = x_168[i_59];
                    c_39 = IL64(0);
                    if  (c_39 < m_28) {
                      while  (NIM_TRUE) {
                        {
                          NU64 X60Qx_429 = plain_10_plaeghy0s(IL64(2), x0_17, y_120[((NI64)(j_57 + c_39))]);
                          NU64 X60Qx_430 = plain_10_plaeghy0s(IL64(0), z_121[((NI64)(row_17 + c_39))], X60Qx_429);
                          z_121[((NI64)(row_17 + c_39))] = X60Qx_430;
                          c_39 = ((NI64)(c_39 + IL64(1)));}
                        if (!(c_39 < m_28)) break;}}
                    ;
                    XC2QXB4Qlx_13: ;
                    i_59 = ((NI64)(i_59 + (*p_120).xc_0));
                    j_57 = ((NI64)(j_57 + (*p_120).yr_0));
                    k_54 = ((NI64)(k_54 + IL64(1)));}
                  if (!(k_54 < stop_8)) break;}}
              ;
              XC2QXB4Qlx_11: ;
              r_30 = ((NI64)(r_30 + IL64(1)));}
            if (!(r_30 < (*p_120).n_0)) break;}}
        ;
        XC2QXB4Qlx_5: ;
        start_17 = stop_8;}
      if (!(start_17 < (*p_120).k_0)) break;}}
  ;
  XC2QXB4Qlx_3: ;}
N_NOINLINE void sumsTogether_0_Icy23wp_proukbwr2(MatPlan_0_proukbwr2* p_121, NI64 t_91, NF32* x_169, NF32* y_121, NF32* z_122, NF32 none_118){
  NI64 start_18 = IL64(0);
  if  (start_18 < (*p_121).n_0) {
    while  (NIM_TRUE) {
      {
        NI64 many_9 = min_3_sysvq0asl(((NI64)IL64(1024)), ((NI64)((*p_121).n_0 - start_18)));
        NI64 at_31 = ((NI64)(((NI64)(t_91 * (*p_121).n_0)) + start_18));
        NI64 c_40 = IL64(0);
        if  (c_40 < many_9) {
          while  (NIM_TRUE) {
            {
              z_122[((NI64)(at_31 + c_40))] = none_118;
              c_40 = ((NI64)(c_40 + IL64(1)));}
            if (!(c_40 < many_9)) break;}}
        ;
        XC2QXB4Qlx_3: ;
        NI64* X60Qx_431 = getQ_8_Ii9b88k_ans73xenm((&(*p_121).xs_0), t_91);
        NI64 i_60 = ((NI64)((*X60Qx_431) + start_18));
        NI64* X60Qx_432 = getQ_8_Ii9b88k_ans73xenm((&(*p_121).ys_0), t_91);
        NI64 j_58 = (*X60Qx_432);
        NI64 k_55 = IL64(0);
        if  (((NI64)(k_55 + IL64(4))) <= (*p_121).k_0) {
          while  (NIM_TRUE) {
            {
              NF32 y0_18 = y_121[j_58];
              NF32 y1_9 = y_121[((NI64)(j_58 + (*p_121).yr_0))];
              NF32 y2_9 = y_121[((NI64)(j_58 + ((NI64)(IL64(2) * (*p_121).yr_0))))];
              NF32 y3_9 = y_121[((NI64)(j_58 + ((NI64)(IL64(3) * (*p_121).yr_0))))];
              NI64 i1_9 = ((NI64)(i_60 + (*p_121).xc_0));
              NI64 i2_9 = ((NI64)(i1_9 + (*p_121).xc_0));
              NI64 i3_9 = ((NI64)(i2_9 + (*p_121).xc_0));
              c_40 = IL64(0);
              if  (c_40 < many_9) {
                while  (NIM_TRUE) {
                  {
                    NF32 v_47 = z_122[((NI64)(at_31 + c_40))];
                    NF32 X60Qx_433 = plain_2_plaeghy0s(IL64(2), x_169[((NI64)(i_60 + c_40))], y0_18);
                    v_47 = plain_2_plaeghy0s(IL64(0), v_47, X60Qx_433);
                    NF32 X60Qx_434 = plain_2_plaeghy0s(IL64(2), x_169[((NI64)(i1_9 + c_40))], y1_9);
                    v_47 = plain_2_plaeghy0s(IL64(0), v_47, X60Qx_434);
                    NF32 X60Qx_435 = plain_2_plaeghy0s(IL64(2), x_169[((NI64)(i2_9 + c_40))], y2_9);
                    v_47 = plain_2_plaeghy0s(IL64(0), v_47, X60Qx_435);
                    NF32 X60Qx_436 = plain_2_plaeghy0s(IL64(2), x_169[((NI64)(i3_9 + c_40))], y3_9);
                    v_47 = plain_2_plaeghy0s(IL64(0), v_47, X60Qx_436);
                    z_122[((NI64)(at_31 + c_40))] = v_47;
                    c_40 = ((NI64)(c_40 + IL64(1)));}
                  if (!(c_40 < many_9)) break;}}
              ;
              XC2QXB4Qlx_7: ;
              i_60 = ((NI64)(i3_9 + (*p_121).xc_0));
              j_58 = ((NI64)(j_58 + ((NI64)(IL64(4) * (*p_121).yr_0))));
              k_55 = ((NI64)(k_55 + IL64(4)));}
            if (!(((NI64)(k_55 + IL64(4))) <= (*p_121).k_0)) break;}}
        ;
        XC2QXB4Qlx_5: ;
        if  (k_55 < (*p_121).k_0) {
          while  (NIM_TRUE) {
            {
              NF32 y0_19 = y_121[j_58];
              c_40 = IL64(0);
              if  (c_40 < many_9) {
                while  (NIM_TRUE) {
                  {
                    NF32 X60Qx_437 = plain_2_plaeghy0s(IL64(2), x_169[((NI64)(i_60 + c_40))], y0_19);
                    NF32 X60Qx_438 = plain_2_plaeghy0s(IL64(0), z_122[((NI64)(at_31 + c_40))], X60Qx_437);
                    z_122[((NI64)(at_31 + c_40))] = X60Qx_438;
                    c_40 = ((NI64)(c_40 + IL64(1)));}
                  if (!(c_40 < many_9)) break;}}
              ;
              XC2QXB4Qlx_11: ;
              i_60 = ((NI64)(i_60 + (*p_121).xc_0));
              j_58 = ((NI64)(j_58 + (*p_121).yr_0));
              k_55 = ((NI64)(k_55 + IL64(1)));}
            if (!(k_55 < (*p_121).k_0)) break;}}
        ;
        XC2QXB4Qlx_9: ;
        start_18 = ((NI64)(start_18 + many_9));}
      if (!(start_18 < (*p_121).n_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;}
N_NOINLINE void sumsOfRows_0_Iap6yf51_proukbwr2(MatPlan_0_proukbwr2* p_122, NI64 t_92, NF32* x_170, NF32* y_122, NF32* z_123, NF32 none_119){
  NI64 m_29 = (*p_122).m_0;
  NI64 r_31 = IL64(0);
  if  (r_31 < (*p_122).n_0) {
    while  (NIM_TRUE) {
      {
        NI64 X60Qx_439;
        if  (NIM_TRUE) {
          {
            X60Qx_439 = ((NI64)((*p_122).n_0 - r_31));}}
        else {
          {
            X60Qx_439 = IL64(1);}}
        ;
        NI64 left_9 = X60Qx_439;
        NI64* X60Qx_440 = getQ_8_Ii9b88k_ans73xenm((&(*p_122).xs_0), t_92);
        NI64 first_9 = ((NI64)((*X60Qx_440) + ((NI64)(r_31 * (*p_122).xr_0))));
        NI64 row_18 = ((NI64)(((NI64)(((NI64)(t_92 * (*p_122).n_0)) + r_31)) * m_29));
        NI64 c_41 = IL64(0);
        if  (IL64(5) <= left_9) {
          {
            NI64 d1_18 = (*p_122).xr_0;
            NI64 d2_18 = ((NI64)(IL64(2) * (*p_122).xr_0));
            NI64 d3_18 = ((NI64)(IL64(3) * (*p_122).xr_0));
            NI64 d4_9 = ((NI64)(IL64(4) * (*p_122).xr_0));
            NI64 X60Qx_441;
            if  (IL64(5) < left_9) {
              {
                X60Qx_441 = ((NI64)(IL64(5) * (*p_122).xr_0));}}
            else {
              {
                X60Qx_441 = IL64(0);}}
            ;
            NI64 d5_9 = X60Qx_441;
            NI64 X60Qx_442;
            if  (IL64(6) < left_9) {
              {
                X60Qx_442 = ((NI64)(IL64(6) * (*p_122).xr_0));}}
            else {
              {
                X60Qx_442 = IL64(0);}}
            ;
            NI64 d6_9 = X60Qx_442;
            NI64 X60Qx_443;
            if  (IL64(7) < left_9) {
              {
                X60Qx_443 = ((NI64)(IL64(7) * (*p_122).xr_0));}}
            else {
              {
                X60Qx_443 = IL64(0);}}
            ;
            NI64 d7_9 = X60Qx_443;
            if  (c_41 < m_29) {
              while  (NIM_TRUE) {
                {
                  NI64 i_61 = first_9;
                  NI64* X60Qx_444 = getQ_8_Ii9b88k_ans73xenm((&(*p_122).ys_0), t_92);
                  NI64 j_59 = ((NI64)((*X60Qx_444) + ((NI64)(c_41 * (*p_122).yc_0))));
                  NF32 s0_36 = none_119;
                  NF32 s1_27 = none_119;
                  NF32 s2_18 = none_119;
                  NF32 s3_18 = none_119;
                  NF32 s4_9 = none_119;
                  NF32 s5_9 = none_119;
                  NF32 s6_9 = none_119;
                  NF32 s7_9 = none_119;
                  NI64 k_56 = IL64(0);
                  if  (k_56 < (*p_122).k_0) {
                    while  (NIM_TRUE) {
                      {
                        NF32 v_48 = y_122[j_59];
                        NF32 X60Qx_445 = plain_2_plaeghy0s(IL64(2), x_170[i_61], v_48);
                        s0_36 = plain_2_plaeghy0s(IL64(0), s0_36, X60Qx_445);
                        NF32 X60Qx_446 = plain_2_plaeghy0s(IL64(2), x_170[((NI64)(i_61 + d1_18))], v_48);
                        s1_27 = plain_2_plaeghy0s(IL64(0), s1_27, X60Qx_446);
                        NF32 X60Qx_447 = plain_2_plaeghy0s(IL64(2), x_170[((NI64)(i_61 + d2_18))], v_48);
                        s2_18 = plain_2_plaeghy0s(IL64(0), s2_18, X60Qx_447);
                        NF32 X60Qx_448 = plain_2_plaeghy0s(IL64(2), x_170[((NI64)(i_61 + d3_18))], v_48);
                        s3_18 = plain_2_plaeghy0s(IL64(0), s3_18, X60Qx_448);
                        NF32 X60Qx_449 = plain_2_plaeghy0s(IL64(2), x_170[((NI64)(i_61 + d4_9))], v_48);
                        s4_9 = plain_2_plaeghy0s(IL64(0), s4_9, X60Qx_449);
                        NF32 X60Qx_450 = plain_2_plaeghy0s(IL64(2), x_170[((NI64)(i_61 + d5_9))], v_48);
                        s5_9 = plain_2_plaeghy0s(IL64(0), s5_9, X60Qx_450);
                        NF32 X60Qx_451 = plain_2_plaeghy0s(IL64(2), x_170[((NI64)(i_61 + d6_9))], v_48);
                        s6_9 = plain_2_plaeghy0s(IL64(0), s6_9, X60Qx_451);
                        NF32 X60Qx_452 = plain_2_plaeghy0s(IL64(2), x_170[((NI64)(i_61 + d7_9))], v_48);
                        s7_9 = plain_2_plaeghy0s(IL64(0), s7_9, X60Qx_452);
                        i_61 = ((NI64)(i_61 + (*p_122).xc_0));
                        j_59 = ((NI64)(j_59 + (*p_122).yr_0));
                        k_56 = ((NI64)(k_56 + IL64(1)));}
                      if (!(k_56 < (*p_122).k_0)) break;}}
                  ;
                  XC2QXB4Qlx_5: ;
                  z_123[((NI64)(row_18 + c_41))] = s0_36;
                  z_123[((NI64)(((NI64)(row_18 + m_29)) + c_41))] = s1_27;
                  z_123[((NI64)(((NI64)(row_18 + ((NI64)(IL64(2) * m_29)))) + c_41))] = s2_18;
                  z_123[((NI64)(((NI64)(row_18 + ((NI64)(IL64(3) * m_29)))) + c_41))] = s3_18;
                  z_123[((NI64)(((NI64)(row_18 + ((NI64)(IL64(4) * m_29)))) + c_41))] = s4_9;
                  if  (IL64(5) < left_9) {
                    {
                      z_123[((NI64)(((NI64)(row_18 + ((NI64)(IL64(5) * m_29)))) + c_41))] = s5_9;}}
                  ;
                  if  (IL64(6) < left_9) {
                    {
                      z_123[((NI64)(((NI64)(row_18 + ((NI64)(IL64(6) * m_29)))) + c_41))] = s6_9;}}
                  ;
                  if  (IL64(7) < left_9) {
                    {
                      z_123[((NI64)(((NI64)(row_18 + ((NI64)(IL64(7) * m_29)))) + c_41))] = s7_9;}}
                  ;
                  c_41 = ((NI64)(c_41 + IL64(1)));}
                if (!(c_41 < m_29)) break;}}
            ;
            XC2QXB4Qlx_3: ;
            r_31 = ((NI64)(r_31 + IL64(8)));}}
        else {
          {
            if  (IL64(3) <= left_9) {
              {
                NI64 d1_19 = (*p_122).xr_0;
                NI64 d2_19 = ((NI64)(IL64(2) * (*p_122).xr_0));
                NI64 X60Qx_453;
                if  (IL64(3) < left_9) {
                  {
                    X60Qx_453 = ((NI64)(IL64(3) * (*p_122).xr_0));}}
                else {
                  {
                    X60Qx_453 = IL64(0);}}
                ;
                NI64 d3_19 = X60Qx_453;
                if  (c_41 < m_29) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_62 = first_9;
                      NI64* X60Qx_454 = getQ_8_Ii9b88k_ans73xenm((&(*p_122).ys_0), t_92);
                      NI64 j_60 = ((NI64)((*X60Qx_454) + ((NI64)(c_41 * (*p_122).yc_0))));
                      NF32 s0_37 = none_119;
                      NF32 s1_28 = none_119;
                      NF32 s2_19 = none_119;
                      NF32 s3_19 = none_119;
                      NI64 k_57 = IL64(0);
                      if  (k_57 < (*p_122).k_0) {
                        while  (NIM_TRUE) {
                          {
                            NF32 v_49 = y_122[j_60];
                            NF32 X60Qx_455 = plain_2_plaeghy0s(IL64(2), x_170[i_62], v_49);
                            s0_37 = plain_2_plaeghy0s(IL64(0), s0_37, X60Qx_455);
                            NF32 X60Qx_456 = plain_2_plaeghy0s(IL64(2), x_170[((NI64)(i_62 + d1_19))], v_49);
                            s1_28 = plain_2_plaeghy0s(IL64(0), s1_28, X60Qx_456);
                            NF32 X60Qx_457 = plain_2_plaeghy0s(IL64(2), x_170[((NI64)(i_62 + d2_19))], v_49);
                            s2_19 = plain_2_plaeghy0s(IL64(0), s2_19, X60Qx_457);
                            NF32 X60Qx_458 = plain_2_plaeghy0s(IL64(2), x_170[((NI64)(i_62 + d3_19))], v_49);
                            s3_19 = plain_2_plaeghy0s(IL64(0), s3_19, X60Qx_458);
                            i_62 = ((NI64)(i_62 + (*p_122).xc_0));
                            j_60 = ((NI64)(j_60 + (*p_122).yr_0));
                            k_57 = ((NI64)(k_57 + IL64(1)));}
                          if (!(k_57 < (*p_122).k_0)) break;}}
                      ;
                      XC2QXB4Qlx_9: ;
                      z_123[((NI64)(row_18 + c_41))] = s0_37;
                      z_123[((NI64)(((NI64)(row_18 + m_29)) + c_41))] = s1_28;
                      z_123[((NI64)(((NI64)(row_18 + ((NI64)(IL64(2) * m_29)))) + c_41))] = s2_19;
                      if  (IL64(3) < left_9) {
                        {
                          z_123[((NI64)(((NI64)(row_18 + ((NI64)(IL64(3) * m_29)))) + c_41))] = s3_19;}}
                      ;
                      c_41 = ((NI64)(c_41 + IL64(1)));}
                    if (!(c_41 < m_29)) break;}}
                ;
                XC2QXB4Qlx_7: ;
                r_31 = ((NI64)(r_31 + IL64(4)));}}
            else {
              {
                if  (left_9 == IL64(2)) {
                  {
                    if  (c_41 < m_29) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_63 = first_9;
                          NI64* X60Qx_459 = getQ_8_Ii9b88k_ans73xenm((&(*p_122).ys_0), t_92);
                          NI64 j_61 = ((NI64)((*X60Qx_459) + ((NI64)(c_41 * (*p_122).yc_0))));
                          NF32 s0_38 = none_119;
                          NF32 s1_29 = none_119;
                          NI64 k_58 = IL64(0);
                          if  (k_58 < (*p_122).k_0) {
                            while  (NIM_TRUE) {
                              {
                                NF32 v_50 = y_122[j_61];
                                NF32 X60Qx_460 = plain_2_plaeghy0s(IL64(2), x_170[i_63], v_50);
                                s0_38 = plain_2_plaeghy0s(IL64(0), s0_38, X60Qx_460);
                                NF32 X60Qx_461 = plain_2_plaeghy0s(IL64(2), x_170[((NI64)(i_63 + (*p_122).xr_0))], v_50);
                                s1_29 = plain_2_plaeghy0s(IL64(0), s1_29, X60Qx_461);
                                i_63 = ((NI64)(i_63 + (*p_122).xc_0));
                                j_61 = ((NI64)(j_61 + (*p_122).yr_0));
                                k_58 = ((NI64)(k_58 + IL64(1)));}
                              if (!(k_58 < (*p_122).k_0)) break;}}
                          ;
                          XC2QXB4Qlx_13: ;
                          z_123[((NI64)(row_18 + c_41))] = s0_38;
                          z_123[((NI64)(((NI64)(row_18 + m_29)) + c_41))] = s1_29;
                          c_41 = ((NI64)(c_41 + IL64(1)));}
                        if (!(c_41 < m_29)) break;}}
                    ;
                    XC2QXB4Qlx_11: ;
                    r_31 = ((NI64)(r_31 + IL64(2)));}}
                else {
                  {
                    if  (c_41 < m_29) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_64 = first_9;
                          NI64* X60Qx_462 = getQ_8_Ii9b88k_ans73xenm((&(*p_122).ys_0), t_92);
                          NI64 j_62 = ((NI64)((*X60Qx_462) + ((NI64)(c_41 * (*p_122).yc_0))));
                          NF32 s0_39 = none_119;
                          NI64 k_59 = IL64(0);
                          if  (k_59 < (*p_122).k_0) {
                            while  (NIM_TRUE) {
                              {
                                NF32 X60Qx_463 = plain_2_plaeghy0s(IL64(2), x_170[i_64], y_122[j_62]);
                                s0_39 = plain_2_plaeghy0s(IL64(0), s0_39, X60Qx_463);
                                i_64 = ((NI64)(i_64 + (*p_122).xc_0));
                                j_62 = ((NI64)(j_62 + (*p_122).yr_0));
                                k_59 = ((NI64)(k_59 + IL64(1)));}
                              if (!(k_59 < (*p_122).k_0)) break;}}
                          ;
                          XC2QXB4Qlx_17: ;
                          z_123[((NI64)(row_18 + c_41))] = s0_39;
                          c_41 = ((NI64)(c_41 + IL64(1)));}
                        if (!(c_41 < m_29)) break;}}
                    ;
                    XC2QXB4Qlx_15: ;
                    r_31 = ((NI64)(r_31 + IL64(1)));}}
                ;}}
            ;}}
        ;}
      if (!(r_31 < (*p_122).n_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;}
void turned_0_Idp2yxg1_proukbwr2(MatPlan_0_proukbwr2* p_123, NI64 t_93, NF32* x_171, NF32* y_123, NF32* z_124, NF32 none_120){
  NI64* X60Qx_464 = getQ_8_Ii9b88k_ans73xenm((&(*p_123).ys_0), t_93);
  seq_0_Iotb7mc_alg6wab0a X60Qx_465 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
    .a = {
      (*X60Qx_464)}}
  );
  NI64* X60Qx_466 = getQ_8_Ii9b88k_ans73xenm((&(*p_123).xs_0), t_93);
  seq_0_Iotb7mc_alg6wab0a X60Qx_467 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
    .a = {
      (*X60Qx_466)}}
  );
  seq_0_Iotb7mc_alg6wab0a X60Qtmp_16 = X60Qx_465;
  seq_0_Iotb7mc_alg6wab0a X60Qtmp_17 = X60Qx_467;
  MatPlan_0_proukbwr2 q_9 = (MatPlan_0_proukbwr2){
    .xs_0 = X60Qtmp_16, .ys_0 = X60Qtmp_17, .n_0 = (*p_123).m_0, .k_0 = (*p_123).k_0, .m_0 = (*p_123).n_0, .xr_0 = (*p_123).yc_0, .xc_0 = (*p_123).yr_0, .yr_0 = (*p_123).xc_0, .yc_0 = (*p_123).xr_0}
  ;
  seq_0_I98s1ya_fol00sf7x1 held_9 = unwritten_0_I31tk4_fol00sf7x1(((NI64)((*p_123).n_0 * (*p_123).m_0)), NIM_FALSE);
  NF32* w_9 = rowToWrite_0_I2cve961_fol00sf7x1((&held_9));
  rowsTogether_0_I9tnggm_proukbwr2((&q_9), IL64(0), IL64(0), y_123, x_171, w_9, none_120);
  NI64 base_28 = ((NI64)(((NI64)(t_93 * (*p_123).n_0)) * (*p_123).m_0));
  NI64 r_32 = IL64(0);
  if  (r_32 < (*p_123).n_0) {
    while  (NIM_TRUE) {
      {
        NI64 c_42 = IL64(0);
        if  (c_42 < (*p_123).m_0) {
          while  (NIM_TRUE) {
            {
              z_124[((NI64)(((NI64)(base_28 + ((NI64)(r_32 * (*p_123).m_0)))) + c_42))] = w_9[((NI64)(((NI64)(c_42 * (*p_123).n_0)) + r_32))];
              c_42 = ((NI64)(c_42 + IL64(1)));}
            if (!(c_42 < (*p_123).m_0)) break;}}
        ;
        XC2QXB4Qlx_3: ;
        r_32 = ((NI64)(r_32 + IL64(1)));}
      if (!(r_32 < (*p_123).n_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  eQdestroy_1_I85n7w9_fol00sf7x1(held_9);
  eQdestroyQ_SX4datX50lanX2e0X2eproukbwr2_0_proukbwr2((&q_9));}
N_NOINLINE void rowsTogether_0_I9tnggm_proukbwr2(MatPlan_0_proukbwr2* p_124, NI64 t_94, NI64 base_29, NF32* x_172, NF32* y_124, NF32* z_125, NF32 none_121){
  NI64 m_30 = (*p_124).m_0;
  NI64 c_43 = IL64(0);
  if  (c_43 < ((NI64)((*p_124).n_0 * m_30))) {
    while  (NIM_TRUE) {
      {
        z_125[((NI64)(base_29 + c_43))] = none_121;
        c_43 = ((NI64)(c_43 + IL64(1)));}
      if (!(c_43 < ((NI64)((*p_124).n_0 * m_30)))) break;}}
  ;
  XC2QXB4Qlx_1: ;
  NI64 start_19 = IL64(0);
  if  (start_19 < (*p_124).k_0) {
    while  (NIM_TRUE) {
      {
        NI64 stop_9 = min_3_sysvq0asl(((NI64)(start_19 + ((NI64)IL64(64)))), (*p_124).k_0);
        NI64 r_33 = IL64(0);
        if  (r_33 < (*p_124).n_0) {
          while  (NIM_TRUE) {
            {
              NI64 row_19 = ((NI64)(base_29 + ((NI64)(r_33 * m_30))));
              NI64* X60Qx_468 = getQ_8_Ii9b88k_ans73xenm((&(*p_124).xs_0), t_94);
              NI64 i_65 = ((NI64)(((NI64)((*X60Qx_468) + ((NI64)(r_33 * (*p_124).xr_0)))) + ((NI64)(start_19 * (*p_124).xc_0))));
              NI64* X60Qx_469 = getQ_8_Ii9b88k_ans73xenm((&(*p_124).ys_0), t_94);
              NI64 j_63 = ((NI64)((*X60Qx_469) + ((NI64)(start_19 * (*p_124).yr_0))));
              NI64 k_60 = start_19;
              if  (((NI64)(k_60 + IL64(4))) <= stop_9) {
                while  (NIM_TRUE) {
                  {
                    NF32 x0_18 = x_172[i_65];
                    NF32 x1_9 = x_172[((NI64)(i_65 + (*p_124).xc_0))];
                    NF32 x2_9 = x_172[((NI64)(i_65 + ((NI64)(IL64(2) * (*p_124).xc_0))))];
                    NF32 x3_9 = x_172[((NI64)(i_65 + ((NI64)(IL64(3) * (*p_124).xc_0))))];
                    NI64 j1_9 = ((NI64)(j_63 + (*p_124).yr_0));
                    NI64 j2_9 = ((NI64)(j1_9 + (*p_124).yr_0));
                    NI64 j3_9 = ((NI64)(j2_9 + (*p_124).yr_0));
                    c_43 = IL64(0);
                    if  (c_43 < m_30) {
                      while  (NIM_TRUE) {
                        {
                          NF32 v_51 = z_125[((NI64)(row_19 + c_43))];
                          NF32 X60Qx_470 = plain_2_plaeghy0s(IL64(2), x0_18, y_124[((NI64)(j_63 + c_43))]);
                          v_51 = plain_2_plaeghy0s(IL64(0), v_51, X60Qx_470);
                          NF32 X60Qx_471 = plain_2_plaeghy0s(IL64(2), x1_9, y_124[((NI64)(j1_9 + c_43))]);
                          v_51 = plain_2_plaeghy0s(IL64(0), v_51, X60Qx_471);
                          NF32 X60Qx_472 = plain_2_plaeghy0s(IL64(2), x2_9, y_124[((NI64)(j2_9 + c_43))]);
                          v_51 = plain_2_plaeghy0s(IL64(0), v_51, X60Qx_472);
                          NF32 X60Qx_473 = plain_2_plaeghy0s(IL64(2), x3_9, y_124[((NI64)(j3_9 + c_43))]);
                          v_51 = plain_2_plaeghy0s(IL64(0), v_51, X60Qx_473);
                          z_125[((NI64)(row_19 + c_43))] = v_51;
                          c_43 = ((NI64)(c_43 + IL64(1)));}
                        if (!(c_43 < m_30)) break;}}
                    ;
                    XC2QXB4Qlx_9: ;
                    i_65 = ((NI64)(i_65 + ((NI64)(IL64(4) * (*p_124).xc_0))));
                    j_63 = ((NI64)(j3_9 + (*p_124).yr_0));
                    k_60 = ((NI64)(k_60 + IL64(4)));}
                  if (!(((NI64)(k_60 + IL64(4))) <= stop_9)) break;}}
              ;
              XC2QXB4Qlx_7: ;
              if  (k_60 < stop_9) {
                while  (NIM_TRUE) {
                  {
                    NF32 x0_19 = x_172[i_65];
                    c_43 = IL64(0);
                    if  (c_43 < m_30) {
                      while  (NIM_TRUE) {
                        {
                          NF32 X60Qx_474 = plain_2_plaeghy0s(IL64(2), x0_19, y_124[((NI64)(j_63 + c_43))]);
                          NF32 X60Qx_475 = plain_2_plaeghy0s(IL64(0), z_125[((NI64)(row_19 + c_43))], X60Qx_474);
                          z_125[((NI64)(row_19 + c_43))] = X60Qx_475;
                          c_43 = ((NI64)(c_43 + IL64(1)));}
                        if (!(c_43 < m_30)) break;}}
                    ;
                    XC2QXB4Qlx_13: ;
                    i_65 = ((NI64)(i_65 + (*p_124).xc_0));
                    j_63 = ((NI64)(j_63 + (*p_124).yr_0));
                    k_60 = ((NI64)(k_60 + IL64(1)));}
                  if (!(k_60 < stop_9)) break;}}
              ;
              XC2QXB4Qlx_11: ;
              r_33 = ((NI64)(r_33 + IL64(1)));}
            if (!(r_33 < (*p_124).n_0)) break;}}
        ;
        XC2QXB4Qlx_5: ;
        start_19 = stop_9;}
      if (!(start_19 < (*p_124).k_0)) break;}}
  ;
  XC2QXB4Qlx_3: ;}
N_NOINLINE void sumsTogether_0_Ird48dj_proukbwr2(MatPlan_0_proukbwr2* p_125, NI64 t_95, NF64* x_173, NF64* y_125, NF64* z_126, NF64 none_122){
  NI64 start_20 = IL64(0);
  if  (start_20 < (*p_125).n_0) {
    while  (NIM_TRUE) {
      {
        NI64 many_10 = min_3_sysvq0asl(((NI64)IL64(1024)), ((NI64)((*p_125).n_0 - start_20)));
        NI64 at_32 = ((NI64)(((NI64)(t_95 * (*p_125).n_0)) + start_20));
        NI64 c_44 = IL64(0);
        if  (c_44 < many_10) {
          while  (NIM_TRUE) {
            {
              z_126[((NI64)(at_32 + c_44))] = none_122;
              c_44 = ((NI64)(c_44 + IL64(1)));}
            if (!(c_44 < many_10)) break;}}
        ;
        XC2QXB4Qlx_3: ;
        NI64* X60Qx_476 = getQ_8_Ii9b88k_ans73xenm((&(*p_125).xs_0), t_95);
        NI64 i_66 = ((NI64)((*X60Qx_476) + start_20));
        NI64* X60Qx_477 = getQ_8_Ii9b88k_ans73xenm((&(*p_125).ys_0), t_95);
        NI64 j_64 = (*X60Qx_477);
        NI64 k_61 = IL64(0);
        if  (((NI64)(k_61 + IL64(4))) <= (*p_125).k_0) {
          while  (NIM_TRUE) {
            {
              NF64 y0_20 = y_125[j_64];
              NF64 y1_10 = y_125[((NI64)(j_64 + (*p_125).yr_0))];
              NF64 y2_10 = y_125[((NI64)(j_64 + ((NI64)(IL64(2) * (*p_125).yr_0))))];
              NF64 y3_10 = y_125[((NI64)(j_64 + ((NI64)(IL64(3) * (*p_125).yr_0))))];
              NI64 i1_10 = ((NI64)(i_66 + (*p_125).xc_0));
              NI64 i2_10 = ((NI64)(i1_10 + (*p_125).xc_0));
              NI64 i3_10 = ((NI64)(i2_10 + (*p_125).xc_0));
              c_44 = IL64(0);
              if  (c_44 < many_10) {
                while  (NIM_TRUE) {
                  {
                    NF64 v_52 = z_126[((NI64)(at_32 + c_44))];
                    NF64 X60Qx_478 = plain_1_plaeghy0s(IL64(2), x_173[((NI64)(i_66 + c_44))], y0_20);
                    v_52 = plain_1_plaeghy0s(IL64(0), v_52, X60Qx_478);
                    NF64 X60Qx_479 = plain_1_plaeghy0s(IL64(2), x_173[((NI64)(i1_10 + c_44))], y1_10);
                    v_52 = plain_1_plaeghy0s(IL64(0), v_52, X60Qx_479);
                    NF64 X60Qx_480 = plain_1_plaeghy0s(IL64(2), x_173[((NI64)(i2_10 + c_44))], y2_10);
                    v_52 = plain_1_plaeghy0s(IL64(0), v_52, X60Qx_480);
                    NF64 X60Qx_481 = plain_1_plaeghy0s(IL64(2), x_173[((NI64)(i3_10 + c_44))], y3_10);
                    v_52 = plain_1_plaeghy0s(IL64(0), v_52, X60Qx_481);
                    z_126[((NI64)(at_32 + c_44))] = v_52;
                    c_44 = ((NI64)(c_44 + IL64(1)));}
                  if (!(c_44 < many_10)) break;}}
              ;
              XC2QXB4Qlx_7: ;
              i_66 = ((NI64)(i3_10 + (*p_125).xc_0));
              j_64 = ((NI64)(j_64 + ((NI64)(IL64(4) * (*p_125).yr_0))));
              k_61 = ((NI64)(k_61 + IL64(4)));}
            if (!(((NI64)(k_61 + IL64(4))) <= (*p_125).k_0)) break;}}
        ;
        XC2QXB4Qlx_5: ;
        if  (k_61 < (*p_125).k_0) {
          while  (NIM_TRUE) {
            {
              NF64 y0_21 = y_125[j_64];
              c_44 = IL64(0);
              if  (c_44 < many_10) {
                while  (NIM_TRUE) {
                  {
                    NF64 X60Qx_482 = plain_1_plaeghy0s(IL64(2), x_173[((NI64)(i_66 + c_44))], y0_21);
                    NF64 X60Qx_483 = plain_1_plaeghy0s(IL64(0), z_126[((NI64)(at_32 + c_44))], X60Qx_482);
                    z_126[((NI64)(at_32 + c_44))] = X60Qx_483;
                    c_44 = ((NI64)(c_44 + IL64(1)));}
                  if (!(c_44 < many_10)) break;}}
              ;
              XC2QXB4Qlx_11: ;
              i_66 = ((NI64)(i_66 + (*p_125).xc_0));
              j_64 = ((NI64)(j_64 + (*p_125).yr_0));
              k_61 = ((NI64)(k_61 + IL64(1)));}
            if (!(k_61 < (*p_125).k_0)) break;}}
        ;
        XC2QXB4Qlx_9: ;
        start_20 = ((NI64)(start_20 + many_10));}
      if (!(start_20 < (*p_125).n_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;}
N_NOINLINE void sumsOfRows_0_I3gn0mi1_proukbwr2(MatPlan_0_proukbwr2* p_126, NI64 t_96, NF64* x_174, NF64* y_126, NF64* z_127, NF64 none_123){
  NI64 m_31 = (*p_126).m_0;
  NI64 r_34 = IL64(0);
  if  (r_34 < (*p_126).n_0) {
    while  (NIM_TRUE) {
      {
        NI64 X60Qx_484;
        if  (NIM_TRUE) {
          {
            X60Qx_484 = ((NI64)((*p_126).n_0 - r_34));}}
        else {
          {
            X60Qx_484 = IL64(1);}}
        ;
        NI64 left_10 = X60Qx_484;
        NI64* X60Qx_485 = getQ_8_Ii9b88k_ans73xenm((&(*p_126).xs_0), t_96);
        NI64 first_10 = ((NI64)((*X60Qx_485) + ((NI64)(r_34 * (*p_126).xr_0))));
        NI64 row_20 = ((NI64)(((NI64)(((NI64)(t_96 * (*p_126).n_0)) + r_34)) * m_31));
        NI64 c_45 = IL64(0);
        if  (IL64(5) <= left_10) {
          {
            NI64 d1_20 = (*p_126).xr_0;
            NI64 d2_20 = ((NI64)(IL64(2) * (*p_126).xr_0));
            NI64 d3_20 = ((NI64)(IL64(3) * (*p_126).xr_0));
            NI64 d4_10 = ((NI64)(IL64(4) * (*p_126).xr_0));
            NI64 X60Qx_486;
            if  (IL64(5) < left_10) {
              {
                X60Qx_486 = ((NI64)(IL64(5) * (*p_126).xr_0));}}
            else {
              {
                X60Qx_486 = IL64(0);}}
            ;
            NI64 d5_10 = X60Qx_486;
            NI64 X60Qx_487;
            if  (IL64(6) < left_10) {
              {
                X60Qx_487 = ((NI64)(IL64(6) * (*p_126).xr_0));}}
            else {
              {
                X60Qx_487 = IL64(0);}}
            ;
            NI64 d6_10 = X60Qx_487;
            NI64 X60Qx_488;
            if  (IL64(7) < left_10) {
              {
                X60Qx_488 = ((NI64)(IL64(7) * (*p_126).xr_0));}}
            else {
              {
                X60Qx_488 = IL64(0);}}
            ;
            NI64 d7_10 = X60Qx_488;
            if  (c_45 < m_31) {
              while  (NIM_TRUE) {
                {
                  NI64 i_67 = first_10;
                  NI64* X60Qx_489 = getQ_8_Ii9b88k_ans73xenm((&(*p_126).ys_0), t_96);
                  NI64 j_65 = ((NI64)((*X60Qx_489) + ((NI64)(c_45 * (*p_126).yc_0))));
                  NF64 s0_40 = none_123;
                  NF64 s1_30 = none_123;
                  NF64 s2_20 = none_123;
                  NF64 s3_20 = none_123;
                  NF64 s4_10 = none_123;
                  NF64 s5_10 = none_123;
                  NF64 s6_10 = none_123;
                  NF64 s7_10 = none_123;
                  NI64 k_62 = IL64(0);
                  if  (k_62 < (*p_126).k_0) {
                    while  (NIM_TRUE) {
                      {
                        NF64 v_53 = y_126[j_65];
                        NF64 X60Qx_490 = plain_1_plaeghy0s(IL64(2), x_174[i_67], v_53);
                        s0_40 = plain_1_plaeghy0s(IL64(0), s0_40, X60Qx_490);
                        NF64 X60Qx_491 = plain_1_plaeghy0s(IL64(2), x_174[((NI64)(i_67 + d1_20))], v_53);
                        s1_30 = plain_1_plaeghy0s(IL64(0), s1_30, X60Qx_491);
                        NF64 X60Qx_492 = plain_1_plaeghy0s(IL64(2), x_174[((NI64)(i_67 + d2_20))], v_53);
                        s2_20 = plain_1_plaeghy0s(IL64(0), s2_20, X60Qx_492);
                        NF64 X60Qx_493 = plain_1_plaeghy0s(IL64(2), x_174[((NI64)(i_67 + d3_20))], v_53);
                        s3_20 = plain_1_plaeghy0s(IL64(0), s3_20, X60Qx_493);
                        NF64 X60Qx_494 = plain_1_plaeghy0s(IL64(2), x_174[((NI64)(i_67 + d4_10))], v_53);
                        s4_10 = plain_1_plaeghy0s(IL64(0), s4_10, X60Qx_494);
                        NF64 X60Qx_495 = plain_1_plaeghy0s(IL64(2), x_174[((NI64)(i_67 + d5_10))], v_53);
                        s5_10 = plain_1_plaeghy0s(IL64(0), s5_10, X60Qx_495);
                        NF64 X60Qx_496 = plain_1_plaeghy0s(IL64(2), x_174[((NI64)(i_67 + d6_10))], v_53);
                        s6_10 = plain_1_plaeghy0s(IL64(0), s6_10, X60Qx_496);
                        NF64 X60Qx_497 = plain_1_plaeghy0s(IL64(2), x_174[((NI64)(i_67 + d7_10))], v_53);
                        s7_10 = plain_1_plaeghy0s(IL64(0), s7_10, X60Qx_497);
                        i_67 = ((NI64)(i_67 + (*p_126).xc_0));
                        j_65 = ((NI64)(j_65 + (*p_126).yr_0));
                        k_62 = ((NI64)(k_62 + IL64(1)));}
                      if (!(k_62 < (*p_126).k_0)) break;}}
                  ;
                  XC2QXB4Qlx_5: ;
                  z_127[((NI64)(row_20 + c_45))] = s0_40;
                  z_127[((NI64)(((NI64)(row_20 + m_31)) + c_45))] = s1_30;
                  z_127[((NI64)(((NI64)(row_20 + ((NI64)(IL64(2) * m_31)))) + c_45))] = s2_20;
                  z_127[((NI64)(((NI64)(row_20 + ((NI64)(IL64(3) * m_31)))) + c_45))] = s3_20;
                  z_127[((NI64)(((NI64)(row_20 + ((NI64)(IL64(4) * m_31)))) + c_45))] = s4_10;
                  if  (IL64(5) < left_10) {
                    {
                      z_127[((NI64)(((NI64)(row_20 + ((NI64)(IL64(5) * m_31)))) + c_45))] = s5_10;}}
                  ;
                  if  (IL64(6) < left_10) {
                    {
                      z_127[((NI64)(((NI64)(row_20 + ((NI64)(IL64(6) * m_31)))) + c_45))] = s6_10;}}
                  ;
                  if  (IL64(7) < left_10) {
                    {
                      z_127[((NI64)(((NI64)(row_20 + ((NI64)(IL64(7) * m_31)))) + c_45))] = s7_10;}}
                  ;
                  c_45 = ((NI64)(c_45 + IL64(1)));}
                if (!(c_45 < m_31)) break;}}
            ;
            XC2QXB4Qlx_3: ;
            r_34 = ((NI64)(r_34 + IL64(8)));}}
        else {
          {
            if  (IL64(3) <= left_10) {
              {
                NI64 d1_21 = (*p_126).xr_0;
                NI64 d2_21 = ((NI64)(IL64(2) * (*p_126).xr_0));
                NI64 X60Qx_498;
                if  (IL64(3) < left_10) {
                  {
                    X60Qx_498 = ((NI64)(IL64(3) * (*p_126).xr_0));}}
                else {
                  {
                    X60Qx_498 = IL64(0);}}
                ;
                NI64 d3_21 = X60Qx_498;
                if  (c_45 < m_31) {
                  while  (NIM_TRUE) {
                    {
                      NI64 i_68 = first_10;
                      NI64* X60Qx_499 = getQ_8_Ii9b88k_ans73xenm((&(*p_126).ys_0), t_96);
                      NI64 j_66 = ((NI64)((*X60Qx_499) + ((NI64)(c_45 * (*p_126).yc_0))));
                      NF64 s0_41 = none_123;
                      NF64 s1_31 = none_123;
                      NF64 s2_21 = none_123;
                      NF64 s3_21 = none_123;
                      NI64 k_63 = IL64(0);
                      if  (k_63 < (*p_126).k_0) {
                        while  (NIM_TRUE) {
                          {
                            NF64 v_54 = y_126[j_66];
                            NF64 X60Qx_500 = plain_1_plaeghy0s(IL64(2), x_174[i_68], v_54);
                            s0_41 = plain_1_plaeghy0s(IL64(0), s0_41, X60Qx_500);
                            NF64 X60Qx_501 = plain_1_plaeghy0s(IL64(2), x_174[((NI64)(i_68 + d1_21))], v_54);
                            s1_31 = plain_1_plaeghy0s(IL64(0), s1_31, X60Qx_501);
                            NF64 X60Qx_502 = plain_1_plaeghy0s(IL64(2), x_174[((NI64)(i_68 + d2_21))], v_54);
                            s2_21 = plain_1_plaeghy0s(IL64(0), s2_21, X60Qx_502);
                            NF64 X60Qx_503 = plain_1_plaeghy0s(IL64(2), x_174[((NI64)(i_68 + d3_21))], v_54);
                            s3_21 = plain_1_plaeghy0s(IL64(0), s3_21, X60Qx_503);
                            i_68 = ((NI64)(i_68 + (*p_126).xc_0));
                            j_66 = ((NI64)(j_66 + (*p_126).yr_0));
                            k_63 = ((NI64)(k_63 + IL64(1)));}
                          if (!(k_63 < (*p_126).k_0)) break;}}
                      ;
                      XC2QXB4Qlx_9: ;
                      z_127[((NI64)(row_20 + c_45))] = s0_41;
                      z_127[((NI64)(((NI64)(row_20 + m_31)) + c_45))] = s1_31;
                      z_127[((NI64)(((NI64)(row_20 + ((NI64)(IL64(2) * m_31)))) + c_45))] = s2_21;
                      if  (IL64(3) < left_10) {
                        {
                          z_127[((NI64)(((NI64)(row_20 + ((NI64)(IL64(3) * m_31)))) + c_45))] = s3_21;}}
                      ;
                      c_45 = ((NI64)(c_45 + IL64(1)));}
                    if (!(c_45 < m_31)) break;}}
                ;
                XC2QXB4Qlx_7: ;
                r_34 = ((NI64)(r_34 + IL64(4)));}}
            else {
              {
                if  (left_10 == IL64(2)) {
                  {
                    if  (c_45 < m_31) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_69 = first_10;
                          NI64* X60Qx_504 = getQ_8_Ii9b88k_ans73xenm((&(*p_126).ys_0), t_96);
                          NI64 j_67 = ((NI64)((*X60Qx_504) + ((NI64)(c_45 * (*p_126).yc_0))));
                          NF64 s0_42 = none_123;
                          NF64 s1_32 = none_123;
                          NI64 k_64 = IL64(0);
                          if  (k_64 < (*p_126).k_0) {
                            while  (NIM_TRUE) {
                              {
                                NF64 v_55 = y_126[j_67];
                                NF64 X60Qx_505 = plain_1_plaeghy0s(IL64(2), x_174[i_69], v_55);
                                s0_42 = plain_1_plaeghy0s(IL64(0), s0_42, X60Qx_505);
                                NF64 X60Qx_506 = plain_1_plaeghy0s(IL64(2), x_174[((NI64)(i_69 + (*p_126).xr_0))], v_55);
                                s1_32 = plain_1_plaeghy0s(IL64(0), s1_32, X60Qx_506);
                                i_69 = ((NI64)(i_69 + (*p_126).xc_0));
                                j_67 = ((NI64)(j_67 + (*p_126).yr_0));
                                k_64 = ((NI64)(k_64 + IL64(1)));}
                              if (!(k_64 < (*p_126).k_0)) break;}}
                          ;
                          XC2QXB4Qlx_13: ;
                          z_127[((NI64)(row_20 + c_45))] = s0_42;
                          z_127[((NI64)(((NI64)(row_20 + m_31)) + c_45))] = s1_32;
                          c_45 = ((NI64)(c_45 + IL64(1)));}
                        if (!(c_45 < m_31)) break;}}
                    ;
                    XC2QXB4Qlx_11: ;
                    r_34 = ((NI64)(r_34 + IL64(2)));}}
                else {
                  {
                    if  (c_45 < m_31) {
                      while  (NIM_TRUE) {
                        {
                          NI64 i_70 = first_10;
                          NI64* X60Qx_507 = getQ_8_Ii9b88k_ans73xenm((&(*p_126).ys_0), t_96);
                          NI64 j_68 = ((NI64)((*X60Qx_507) + ((NI64)(c_45 * (*p_126).yc_0))));
                          NF64 s0_43 = none_123;
                          NI64 k_65 = IL64(0);
                          if  (k_65 < (*p_126).k_0) {
                            while  (NIM_TRUE) {
                              {
                                NF64 X60Qx_508 = plain_1_plaeghy0s(IL64(2), x_174[i_70], y_126[j_68]);
                                s0_43 = plain_1_plaeghy0s(IL64(0), s0_43, X60Qx_508);
                                i_70 = ((NI64)(i_70 + (*p_126).xc_0));
                                j_68 = ((NI64)(j_68 + (*p_126).yr_0));
                                k_65 = ((NI64)(k_65 + IL64(1)));}
                              if (!(k_65 < (*p_126).k_0)) break;}}
                          ;
                          XC2QXB4Qlx_17: ;
                          z_127[((NI64)(row_20 + c_45))] = s0_43;
                          c_45 = ((NI64)(c_45 + IL64(1)));}
                        if (!(c_45 < m_31)) break;}}
                    ;
                    XC2QXB4Qlx_15: ;
                    r_34 = ((NI64)(r_34 + IL64(1)));}}
                ;}}
            ;}}
        ;}
      if (!(r_34 < (*p_126).n_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;}
void turned_0_I00gkhr1_proukbwr2(MatPlan_0_proukbwr2* p_127, NI64 t_97, NF64* x_175, NF64* y_127, NF64* z_128, NF64 none_124){
  NI64* X60Qx_509 = getQ_8_Ii9b88k_ans73xenm((&(*p_127).ys_0), t_97);
  seq_0_Iotb7mc_alg6wab0a X60Qx_510 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
    .a = {
      (*X60Qx_509)}}
  );
  NI64* X60Qx_511 = getQ_8_Ii9b88k_ans73xenm((&(*p_127).xs_0), t_97);
  seq_0_Iotb7mc_alg6wab0a X60Qx_512 = atQ_0_Iq62prd_ans73xenm((X60Qt_0_IAarrayAiS64ZS1_ans73xenm){
    .a = {
      (*X60Qx_511)}}
  );
  seq_0_Iotb7mc_alg6wab0a X60Qtmp_18 = X60Qx_510;
  seq_0_Iotb7mc_alg6wab0a X60Qtmp_19 = X60Qx_512;
  MatPlan_0_proukbwr2 q_10 = (MatPlan_0_proukbwr2){
    .xs_0 = X60Qtmp_18, .ys_0 = X60Qtmp_19, .n_0 = (*p_127).m_0, .k_0 = (*p_127).k_0, .m_0 = (*p_127).n_0, .xr_0 = (*p_127).yc_0, .xc_0 = (*p_127).yr_0, .yr_0 = (*p_127).xc_0, .yc_0 = (*p_127).xr_0}
  ;
  seq_0_Izimvvd1_ans73xenm held_10 = unwritten_0_Iyuaeze1_cpuy20tdr1(((NI64)((*p_127).n_0 * (*p_127).m_0)), NIM_FALSE);
  NF64* w_10 = rowToWrite_0_I89wz3t_cpuy20tdr1((&held_10));
  rowsTogether_0_Ilemr7c_proukbwr2((&q_10), IL64(0), IL64(0), y_127, x_175, w_10, none_124);
  NI64 base_30 = ((NI64)(((NI64)(t_97 * (*p_127).n_0)) * (*p_127).m_0));
  NI64 r_35 = IL64(0);
  if  (r_35 < (*p_127).n_0) {
    while  (NIM_TRUE) {
      {
        NI64 c_46 = IL64(0);
        if  (c_46 < (*p_127).m_0) {
          while  (NIM_TRUE) {
            {
              z_128[((NI64)(((NI64)(base_30 + ((NI64)(r_35 * (*p_127).m_0)))) + c_46))] = w_10[((NI64)(((NI64)(c_46 * (*p_127).n_0)) + r_35))];
              c_46 = ((NI64)(c_46 + IL64(1)));}
            if (!(c_46 < (*p_127).m_0)) break;}}
        ;
        XC2QXB4Qlx_3: ;
        r_35 = ((NI64)(r_35 + IL64(1)));}
      if (!(r_35 < (*p_127).n_0)) break;}}
  ;
  XC2QXB4Qlx_1: ;
  eQdestroy_1_Ittbaxj1_ans73xenm(held_10);
  eQdestroyQ_SX4datX50lanX2e0X2eproukbwr2_0_proukbwr2((&q_10));}
N_NOINLINE void rowsTogether_0_Ilemr7c_proukbwr2(MatPlan_0_proukbwr2* p_128, NI64 t_98, NI64 base_31, NF64* x_176, NF64* y_128, NF64* z_129, NF64 none_125){
  NI64 m_32 = (*p_128).m_0;
  NI64 c_47 = IL64(0);
  if  (c_47 < ((NI64)((*p_128).n_0 * m_32))) {
    while  (NIM_TRUE) {
      {
        z_129[((NI64)(base_31 + c_47))] = none_125;
        c_47 = ((NI64)(c_47 + IL64(1)));}
      if (!(c_47 < ((NI64)((*p_128).n_0 * m_32)))) break;}}
  ;
  XC2QXB4Qlx_1: ;
  NI64 start_21 = IL64(0);
  if  (start_21 < (*p_128).k_0) {
    while  (NIM_TRUE) {
      {
        NI64 stop_10 = min_3_sysvq0asl(((NI64)(start_21 + ((NI64)IL64(64)))), (*p_128).k_0);
        NI64 r_36 = IL64(0);
        if  (r_36 < (*p_128).n_0) {
          while  (NIM_TRUE) {
            {
              NI64 row_21 = ((NI64)(base_31 + ((NI64)(r_36 * m_32))));
              NI64* X60Qx_513 = getQ_8_Ii9b88k_ans73xenm((&(*p_128).xs_0), t_98);
              NI64 i_71 = ((NI64)(((NI64)((*X60Qx_513) + ((NI64)(r_36 * (*p_128).xr_0)))) + ((NI64)(start_21 * (*p_128).xc_0))));
              NI64* X60Qx_514 = getQ_8_Ii9b88k_ans73xenm((&(*p_128).ys_0), t_98);
              NI64 j_69 = ((NI64)((*X60Qx_514) + ((NI64)(start_21 * (*p_128).yr_0))));
              NI64 k_66 = start_21;
              if  (((NI64)(k_66 + IL64(4))) <= stop_10) {
                while  (NIM_TRUE) {
                  {
                    NF64 x0_20 = x_176[i_71];
                    NF64 x1_10 = x_176[((NI64)(i_71 + (*p_128).xc_0))];
                    NF64 x2_10 = x_176[((NI64)(i_71 + ((NI64)(IL64(2) * (*p_128).xc_0))))];
                    NF64 x3_10 = x_176[((NI64)(i_71 + ((NI64)(IL64(3) * (*p_128).xc_0))))];
                    NI64 j1_10 = ((NI64)(j_69 + (*p_128).yr_0));
                    NI64 j2_10 = ((NI64)(j1_10 + (*p_128).yr_0));
                    NI64 j3_10 = ((NI64)(j2_10 + (*p_128).yr_0));
                    c_47 = IL64(0);
                    if  (c_47 < m_32) {
                      while  (NIM_TRUE) {
                        {
                          NF64 v_56 = z_129[((NI64)(row_21 + c_47))];
                          NF64 X60Qx_515 = plain_1_plaeghy0s(IL64(2), x0_20, y_128[((NI64)(j_69 + c_47))]);
                          v_56 = plain_1_plaeghy0s(IL64(0), v_56, X60Qx_515);
                          NF64 X60Qx_516 = plain_1_plaeghy0s(IL64(2), x1_10, y_128[((NI64)(j1_10 + c_47))]);
                          v_56 = plain_1_plaeghy0s(IL64(0), v_56, X60Qx_516);
                          NF64 X60Qx_517 = plain_1_plaeghy0s(IL64(2), x2_10, y_128[((NI64)(j2_10 + c_47))]);
                          v_56 = plain_1_plaeghy0s(IL64(0), v_56, X60Qx_517);
                          NF64 X60Qx_518 = plain_1_plaeghy0s(IL64(2), x3_10, y_128[((NI64)(j3_10 + c_47))]);
                          v_56 = plain_1_plaeghy0s(IL64(0), v_56, X60Qx_518);
                          z_129[((NI64)(row_21 + c_47))] = v_56;
                          c_47 = ((NI64)(c_47 + IL64(1)));}
                        if (!(c_47 < m_32)) break;}}
                    ;
                    XC2QXB4Qlx_9: ;
                    i_71 = ((NI64)(i_71 + ((NI64)(IL64(4) * (*p_128).xc_0))));
                    j_69 = ((NI64)(j3_10 + (*p_128).yr_0));
                    k_66 = ((NI64)(k_66 + IL64(4)));}
                  if (!(((NI64)(k_66 + IL64(4))) <= stop_10)) break;}}
              ;
              XC2QXB4Qlx_7: ;
              if  (k_66 < stop_10) {
                while  (NIM_TRUE) {
                  {
                    NF64 x0_21 = x_176[i_71];
                    c_47 = IL64(0);
                    if  (c_47 < m_32) {
                      while  (NIM_TRUE) {
                        {
                          NF64 X60Qx_519 = plain_1_plaeghy0s(IL64(2), x0_21, y_128[((NI64)(j_69 + c_47))]);
                          NF64 X60Qx_520 = plain_1_plaeghy0s(IL64(0), z_129[((NI64)(row_21 + c_47))], X60Qx_519);
                          z_129[((NI64)(row_21 + c_47))] = X60Qx_520;
                          c_47 = ((NI64)(c_47 + IL64(1)));}
                        if (!(c_47 < m_32)) break;}}
                    ;
                    XC2QXB4Qlx_13: ;
                    i_71 = ((NI64)(i_71 + (*p_128).xc_0));
                    j_69 = ((NI64)(j_69 + (*p_128).yr_0));
                    k_66 = ((NI64)(k_66 + IL64(1)));}
                  if (!(k_66 < stop_10)) break;}}
              ;
              XC2QXB4Qlx_11: ;
              r_36 = ((NI64)(r_36 + IL64(1)));}
            if (!(r_36 < (*p_128).n_0)) break;}}
        ;
        XC2QXB4Qlx_5: ;
        start_21 = stop_10;}
      if (!(start_21 < (*p_128).k_0)) break;}}
  ;
  XC2QXB4Qlx_3: ;}
static inline seq_0_Itcb5t6_proukbwr2 unwritten_0_Ii1a03v1_proukbwr2(NI64 n_10, NB8 zeros_10){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Itcb5t6_proukbwr2 result_30;
  {
    {
      (*(&result_30)).len_0 = IL64(0);
      (*(&result_30)).data_0 = NIM_NIL;
      returnLabelX60Qh_276: ;}}
  {
    {
      if  ((!(IL64(0) <= n_10))) {
        panic_0_sysvq0asl((string_0_sysvq0asl){
          .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I18379272799612419387_alg6wab0a)}
        );}
      ;
      {
        {
          if  (n_10 == IL64(0)) {
            result_30 = (seq_0_Itcb5t6_proukbwr2){
              .len_0 = n_10, .data_0 = NIM_NIL}
            ;}
          else {
            NI64 memSizeX60Qh_282;
            {
              {
                NI64 X60QconstRefTempX60Qh_288;
                LENGC_OVF_ = __builtin_mul_overflow(n_10, sizeof(NI8), &X60QconstRefTempX60Qh_288);
                memSizeX60Qh_282 = X60QconstRefTempX60Qh_288;
                if  (LENGC_OVF_) {
                  goto XC2QXB4QctX60Qh_290;}
                ;
                XC2QXB4QczX60Qh_289: ;
                if  ((!(((NI64)IL64(4611686018427387903)) < n_10))) {
                  goto XC2QXB4QceX60Qh_291;}
                ;
                XC2QXB4QctX60Qh_290: ;
                {
                  memSizeX60Qh_282 = ((NI64)IL64(9223372036854775807));}
                XC2QXB4QceX60Qh_291: ;
                returnLabelX60Qh_292: ;}}
            void* X60QxX60Qh_283 = alloc_1_sysvq0asl(memSizeX60Qh_282);
            result_30 = (seq_0_Itcb5t6_proukbwr2){
              .len_0 = n_10, .data_0 = ((NI8*)X60QxX60Qh_283)}
            ;
            if  ((!(result_30.data_0 == NIM_NIL))) {
              string_0_sysvq0asl X60QxX60Qh_284 = (string_0_sysvq0asl){
                .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
              ;}
            else {
              result_30.len_0 = IL64(0);
              oomHandler_0_sysvq0asl(memSizeX60Qh_282);}
            ;}
          ;
          returnLabelX60Qh_285: ;}}
      returnLabelX60Qh_279: ;}}
  if  ((!zeros_10)) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qcz_3: ;
  if  ((!(IL64(0) < n_10))) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qct_1: ;
  {
    NI8* X60Qx_521;
    {
      {
        if  ((!(IL64(0) < (*(&result_30)).len_0))) {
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
            X60Qx_521 = (&(*(&(*(&result_30)))).data_0[IL64(0)]);
            returnLabelX60Qh_300: ;}}
        returnLabelX60Qh_296: ;}}
    zeroMem_0_sysvq0asl(((void*)((void*)(&(*X60Qx_521)))), ((NI64)(n_10 * sizeof(NI8))));}
  XC2QXB4Qce_2: ;
  return result_30;}
static inline NI8* rowToWrite_0_In7tsul_proukbwr2(seq_0_Itcb5t6_proukbwr2* s_15){
  NI8* result_31;
  NI8* X60Qx_522;
  NI64 X60Qx_523;
  {
    {
      X60Qx_523 = (*s_15).len_0;
      returnLabelX60Qh_303: ;}}
  if  (X60Qx_523 == IL64(0)) {
    {
      X60Qx_522 = ((NI8*)((NI64)IL64(8)));}}
  else {
    {
      NI8* X60Qx_524;
      {
        {
          X60Qx_524 = (&(*(&(*s_15))).data_0[IL64(0)]);
          returnLabelX60Qh_307: ;}}
      X60Qx_522 = ((NI8*)(&(*X60Qx_524)));}}
  ;
  result_31 = X60Qx_522;
  return result_31;}
static inline seq_0_I966onp_proukbwr2 unwritten_0_Ibg1v3r_proukbwr2(NI64 n_11, NB8 zeros_11){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_I966onp_proukbwr2 result_33;
  {
    {
      (*(&result_33)).len_0 = IL64(0);
      (*(&result_33)).data_0 = NIM_NIL;
      returnLabelX60Qh_309: ;}}
  {
    {
      if  ((!(IL64(0) <= n_11))) {
        panic_0_sysvq0asl((string_0_sysvq0asl){
          .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I18379272799612419387_alg6wab0a)}
        );}
      ;
      {
        {
          if  (n_11 == IL64(0)) {
            result_33 = (seq_0_I966onp_proukbwr2){
              .len_0 = n_11, .data_0 = NIM_NIL}
            ;}
          else {
            NI64 memSizeX60Qh_315;
            {
              {
                NI64 X60QconstRefTempX60Qh_321;
                LENGC_OVF_ = __builtin_mul_overflow(n_11, sizeof(NI16), &X60QconstRefTempX60Qh_321);
                memSizeX60Qh_315 = X60QconstRefTempX60Qh_321;
                if  (LENGC_OVF_) {
                  goto XC2QXB4QctX60Qh_323;}
                ;
                XC2QXB4QczX60Qh_322: ;
                if  ((!(((NI64)IL64(4611686018427387903)) < n_11))) {
                  goto XC2QXB4QceX60Qh_324;}
                ;
                XC2QXB4QctX60Qh_323: ;
                {
                  memSizeX60Qh_315 = ((NI64)IL64(9223372036854775807));}
                XC2QXB4QceX60Qh_324: ;
                returnLabelX60Qh_325: ;}}
            void* X60QxX60Qh_316 = alloc_1_sysvq0asl(memSizeX60Qh_315);
            result_33 = (seq_0_I966onp_proukbwr2){
              .len_0 = n_11, .data_0 = ((NI16*)X60QxX60Qh_316)}
            ;
            if  ((!(result_33.data_0 == NIM_NIL))) {
              string_0_sysvq0asl X60QxX60Qh_317 = (string_0_sysvq0asl){
                .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
              ;}
            else {
              result_33.len_0 = IL64(0);
              oomHandler_0_sysvq0asl(memSizeX60Qh_315);}
            ;}
          ;
          returnLabelX60Qh_318: ;}}
      returnLabelX60Qh_312: ;}}
  if  ((!zeros_11)) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qcz_3: ;
  if  ((!(IL64(0) < n_11))) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qct_1: ;
  {
    NI16* X60Qx_525;
    {
      {
        if  ((!(IL64(0) < (*(&result_33)).len_0))) {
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
            X60Qx_525 = (&(*(&(*(&result_33)))).data_0[IL64(0)]);
            returnLabelX60Qh_333: ;}}
        returnLabelX60Qh_329: ;}}
    zeroMem_0_sysvq0asl(((void*)((void*)(&(*X60Qx_525)))), ((NI64)(n_11 * sizeof(NI16))));}
  XC2QXB4Qce_2: ;
  return result_33;}
static inline NI16* rowToWrite_0_Itrkfl3_proukbwr2(seq_0_I966onp_proukbwr2* s_18){
  NI16* result_34;
  NI16* X60Qx_526;
  NI64 X60Qx_527;
  {
    {
      X60Qx_527 = (*s_18).len_0;
      returnLabelX60Qh_336: ;}}
  if  (X60Qx_527 == IL64(0)) {
    {
      X60Qx_526 = ((NI16*)((NI64)IL64(8)));}}
  else {
    {
      NI16* X60Qx_528;
      {
        {
          X60Qx_528 = (&(*(&(*s_18))).data_0[IL64(0)]);
          returnLabelX60Qh_340: ;}}
      X60Qx_526 = ((NI16*)(&(*X60Qx_528)));}}
  ;
  result_34 = X60Qx_526;
  return result_34;}
static inline seq_0_Ift2sne_par4jb8421 unwritten_0_Imirmka_proukbwr2(NI64 n_12, NB8 zeros_12){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Ift2sne_par4jb8421 result_36;
  {
    {
      (*(&result_36)).len_0 = IL64(0);
      (*(&result_36)).data_0 = NIM_NIL;
      returnLabelX60Qh_342: ;}}
  {
    {
      if  ((!(IL64(0) <= n_12))) {
        panic_0_sysvq0asl((string_0_sysvq0asl){
          .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I18379272799612419387_alg6wab0a)}
        );}
      ;
      {
        {
          if  (n_12 == IL64(0)) {
            result_36 = (seq_0_Ift2sne_par4jb8421){
              .len_0 = n_12, .data_0 = NIM_NIL}
            ;}
          else {
            NI64 memSizeX60Qh_348;
            {
              {
                NI64 X60QconstRefTempX60Qh_354;
                LENGC_OVF_ = __builtin_mul_overflow(n_12, sizeof(NI32), &X60QconstRefTempX60Qh_354);
                memSizeX60Qh_348 = X60QconstRefTempX60Qh_354;
                if  (LENGC_OVF_) {
                  goto XC2QXB4QctX60Qh_356;}
                ;
                XC2QXB4QczX60Qh_355: ;
                if  ((!(((NI64)IL64(4611686018427387903)) < n_12))) {
                  goto XC2QXB4QceX60Qh_357;}
                ;
                XC2QXB4QctX60Qh_356: ;
                {
                  memSizeX60Qh_348 = ((NI64)IL64(9223372036854775807));}
                XC2QXB4QceX60Qh_357: ;
                returnLabelX60Qh_358: ;}}
            void* X60QxX60Qh_349 = alloc_1_sysvq0asl(memSizeX60Qh_348);
            result_36 = (seq_0_Ift2sne_par4jb8421){
              .len_0 = n_12, .data_0 = ((NI32*)X60QxX60Qh_349)}
            ;
            if  ((!(result_36.data_0 == NIM_NIL))) {
              string_0_sysvq0asl X60QxX60Qh_350 = (string_0_sysvq0asl){
                .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
              ;}
            else {
              result_36.len_0 = IL64(0);
              oomHandler_0_sysvq0asl(memSizeX60Qh_348);}
            ;}
          ;
          returnLabelX60Qh_351: ;}}
      returnLabelX60Qh_345: ;}}
  if  ((!zeros_12)) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qcz_3: ;
  if  ((!(IL64(0) < n_12))) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qct_1: ;
  {
    NI32* X60Qx_529;
    {
      {
        if  ((!(IL64(0) < (*(&result_36)).len_0))) {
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
            X60Qx_529 = (&(*(&(*(&result_36)))).data_0[IL64(0)]);
            returnLabelX60Qh_366: ;}}
        returnLabelX60Qh_362: ;}}
    zeroMem_0_sysvq0asl(((void*)((void*)(&(*X60Qx_529)))), ((NI64)(n_12 * sizeof(NI32))));}
  XC2QXB4Qce_2: ;
  return result_36;}
static inline NI32* rowToWrite_0_Ib1ajsx_proukbwr2(seq_0_Ift2sne_par4jb8421* s_21){
  NI32* result_37;
  NI32* X60Qx_530;
  NI64 X60Qx_531;
  {
    {
      X60Qx_531 = (*s_21).len_0;
      returnLabelX60Qh_369: ;}}
  if  (X60Qx_531 == IL64(0)) {
    {
      X60Qx_530 = ((NI32*)((NI64)IL64(8)));}}
  else {
    {
      NI32* X60Qx_532;
      {
        {
          X60Qx_532 = (&(*(&(*s_21))).data_0[IL64(0)]);
          returnLabelX60Qh_373: ;}}
      X60Qx_530 = ((NI32*)(&(*X60Qx_532)));}}
  ;
  result_37 = X60Qx_530;
  return result_37;}
static inline seq_0_Incv1wn_fil5gtkhy unwritten_0_I1wkp1m_proukbwr2(NI64 n_14, NB8 zeros_14){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Incv1wn_fil5gtkhy result_41;
  {
    {
      (*(&result_41)).len_0 = IL64(0);
      (*(&result_41)).data_0 = NIM_NIL;
      returnLabelX60Qh_408: ;}}
  {
    {
      if  ((!(IL64(0) <= n_14))) {
        panic_0_sysvq0asl((string_0_sysvq0asl){
          .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I18379272799612419387_alg6wab0a)}
        );}
      ;
      {
        {
          if  (n_14 == IL64(0)) {
            result_41 = (seq_0_Incv1wn_fil5gtkhy){
              .len_0 = n_14, .data_0 = NIM_NIL}
            ;}
          else {
            NI64 memSizeX60Qh_414;
            {
              {
                NI64 X60QconstRefTempX60Qh_420;
                LENGC_OVF_ = __builtin_mul_overflow(n_14, sizeof(NU8), &X60QconstRefTempX60Qh_420);
                memSizeX60Qh_414 = X60QconstRefTempX60Qh_420;
                if  (LENGC_OVF_) {
                  goto XC2QXB4QctX60Qh_422;}
                ;
                XC2QXB4QczX60Qh_421: ;
                if  ((!(((NI64)IL64(4611686018427387903)) < n_14))) {
                  goto XC2QXB4QceX60Qh_423;}
                ;
                XC2QXB4QctX60Qh_422: ;
                {
                  memSizeX60Qh_414 = ((NI64)IL64(9223372036854775807));}
                XC2QXB4QceX60Qh_423: ;
                returnLabelX60Qh_424: ;}}
            void* X60QxX60Qh_415 = alloc_1_sysvq0asl(memSizeX60Qh_414);
            result_41 = (seq_0_Incv1wn_fil5gtkhy){
              .len_0 = n_14, .data_0 = ((NU8*)X60QxX60Qh_415)}
            ;
            if  ((!(result_41.data_0 == NIM_NIL))) {
              string_0_sysvq0asl X60QxX60Qh_416 = (string_0_sysvq0asl){
                .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
              ;}
            else {
              result_41.len_0 = IL64(0);
              oomHandler_0_sysvq0asl(memSizeX60Qh_414);}
            ;}
          ;
          returnLabelX60Qh_417: ;}}
      returnLabelX60Qh_411: ;}}
  if  ((!zeros_14)) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qcz_3: ;
  if  ((!(IL64(0) < n_14))) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qct_1: ;
  {
    NU8* X60Qx_537;
    {
      {
        if  ((!(IL64(0) < (*(&result_41)).len_0))) {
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
            X60Qx_537 = (&(*(&(*(&result_41)))).data_0[IL64(0)]);
            returnLabelX60Qh_432: ;}}
        returnLabelX60Qh_428: ;}}
    zeroMem_0_sysvq0asl(((void*)((void*)(&(*X60Qx_537)))), ((NI64)(n_14 * sizeof(NU8))));}
  XC2QXB4Qce_2: ;
  return result_41;}
static inline NU8* rowToWrite_0_Ia5uuc_proukbwr2(seq_0_Incv1wn_fil5gtkhy* s_25){
  NU8* result_42;
  NU8* X60Qx_538;
  NI64 X60Qx_539;
  {
    {
      X60Qx_539 = (*s_25).len_0;
      returnLabelX60Qh_435: ;}}
  if  (X60Qx_539 == IL64(0)) {
    {
      X60Qx_538 = ((NU8*)((NI64)IL64(8)));}}
  else {
    {
      NU8* X60Qx_540;
      {
        {
          X60Qx_540 = (&(*(&(*s_25))).data_0[IL64(0)]);
          returnLabelX60Qh_439: ;}}
      X60Qx_538 = ((NU8*)(&(*X60Qx_540)));}}
  ;
  result_42 = X60Qx_538;
  return result_42;}
static inline seq_0_Ip1xda31_proukbwr2 unwritten_0_I90znal1_proukbwr2(NI64 n_15, NB8 zeros_15){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Ip1xda31_proukbwr2 result_44;
  {
    {
      (*(&result_44)).len_0 = IL64(0);
      (*(&result_44)).data_0 = NIM_NIL;
      returnLabelX60Qh_441: ;}}
  {
    {
      if  ((!(IL64(0) <= n_15))) {
        panic_0_sysvq0asl((string_0_sysvq0asl){
          .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I18379272799612419387_alg6wab0a)}
        );}
      ;
      {
        {
          if  (n_15 == IL64(0)) {
            result_44 = (seq_0_Ip1xda31_proukbwr2){
              .len_0 = n_15, .data_0 = NIM_NIL}
            ;}
          else {
            NI64 memSizeX60Qh_447;
            {
              {
                NI64 X60QconstRefTempX60Qh_453;
                LENGC_OVF_ = __builtin_mul_overflow(n_15, sizeof(NU16), &X60QconstRefTempX60Qh_453);
                memSizeX60Qh_447 = X60QconstRefTempX60Qh_453;
                if  (LENGC_OVF_) {
                  goto XC2QXB4QctX60Qh_455;}
                ;
                XC2QXB4QczX60Qh_454: ;
                if  ((!(((NI64)IL64(4611686018427387903)) < n_15))) {
                  goto XC2QXB4QceX60Qh_456;}
                ;
                XC2QXB4QctX60Qh_455: ;
                {
                  memSizeX60Qh_447 = ((NI64)IL64(9223372036854775807));}
                XC2QXB4QceX60Qh_456: ;
                returnLabelX60Qh_457: ;}}
            void* X60QxX60Qh_448 = alloc_1_sysvq0asl(memSizeX60Qh_447);
            result_44 = (seq_0_Ip1xda31_proukbwr2){
              .len_0 = n_15, .data_0 = ((NU16*)X60QxX60Qh_448)}
            ;
            if  ((!(result_44.data_0 == NIM_NIL))) {
              string_0_sysvq0asl X60QxX60Qh_449 = (string_0_sysvq0asl){
                .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
              ;}
            else {
              result_44.len_0 = IL64(0);
              oomHandler_0_sysvq0asl(memSizeX60Qh_447);}
            ;}
          ;
          returnLabelX60Qh_450: ;}}
      returnLabelX60Qh_444: ;}}
  if  ((!zeros_15)) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qcz_3: ;
  if  ((!(IL64(0) < n_15))) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qct_1: ;
  {
    NU16* X60Qx_541;
    {
      {
        if  ((!(IL64(0) < (*(&result_44)).len_0))) {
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
            X60Qx_541 = (&(*(&(*(&result_44)))).data_0[IL64(0)]);
            returnLabelX60Qh_465: ;}}
        returnLabelX60Qh_461: ;}}
    zeroMem_0_sysvq0asl(((void*)((void*)(&(*X60Qx_541)))), ((NI64)(n_15 * sizeof(NU16))));}
  XC2QXB4Qce_2: ;
  return result_44;}
static inline NU16* rowToWrite_0_Isse48q1_proukbwr2(seq_0_Ip1xda31_proukbwr2* s_28){
  NU16* result_45;
  NU16* X60Qx_542;
  NI64 X60Qx_543;
  {
    {
      X60Qx_543 = (*s_28).len_0;
      returnLabelX60Qh_468: ;}}
  if  (X60Qx_543 == IL64(0)) {
    {
      X60Qx_542 = ((NU16*)((NI64)IL64(8)));}}
  else {
    {
      NU16* X60Qx_544;
      {
        {
          X60Qx_544 = (&(*(&(*s_28))).data_0[IL64(0)]);
          returnLabelX60Qh_472: ;}}
      X60Qx_542 = ((NU16*)(&(*X60Qx_544)));}}
  ;
  result_45 = X60Qx_542;
  return result_45;}
static inline seq_0_Igsxz3n_proukbwr2 unwritten_0_Isvapjn1_proukbwr2(NI64 n_16, NB8 zeros_16){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Igsxz3n_proukbwr2 result_47;
  {
    {
      (*(&result_47)).len_0 = IL64(0);
      (*(&result_47)).data_0 = NIM_NIL;
      returnLabelX60Qh_474: ;}}
  {
    {
      if  ((!(IL64(0) <= n_16))) {
        panic_0_sysvq0asl((string_0_sysvq0asl){
          .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I18379272799612419387_alg6wab0a)}
        );}
      ;
      {
        {
          if  (n_16 == IL64(0)) {
            result_47 = (seq_0_Igsxz3n_proukbwr2){
              .len_0 = n_16, .data_0 = NIM_NIL}
            ;}
          else {
            NI64 memSizeX60Qh_480;
            {
              {
                NI64 X60QconstRefTempX60Qh_486;
                LENGC_OVF_ = __builtin_mul_overflow(n_16, sizeof(NU32), &X60QconstRefTempX60Qh_486);
                memSizeX60Qh_480 = X60QconstRefTempX60Qh_486;
                if  (LENGC_OVF_) {
                  goto XC2QXB4QctX60Qh_488;}
                ;
                XC2QXB4QczX60Qh_487: ;
                if  ((!(((NI64)IL64(4611686018427387903)) < n_16))) {
                  goto XC2QXB4QceX60Qh_489;}
                ;
                XC2QXB4QctX60Qh_488: ;
                {
                  memSizeX60Qh_480 = ((NI64)IL64(9223372036854775807));}
                XC2QXB4QceX60Qh_489: ;
                returnLabelX60Qh_490: ;}}
            void* X60QxX60Qh_481 = alloc_1_sysvq0asl(memSizeX60Qh_480);
            result_47 = (seq_0_Igsxz3n_proukbwr2){
              .len_0 = n_16, .data_0 = ((NU32*)X60QxX60Qh_481)}
            ;
            if  ((!(result_47.data_0 == NIM_NIL))) {
              string_0_sysvq0asl X60QxX60Qh_482 = (string_0_sysvq0asl){
                .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
              ;}
            else {
              result_47.len_0 = IL64(0);
              oomHandler_0_sysvq0asl(memSizeX60Qh_480);}
            ;}
          ;
          returnLabelX60Qh_483: ;}}
      returnLabelX60Qh_477: ;}}
  if  ((!zeros_16)) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qcz_3: ;
  if  ((!(IL64(0) < n_16))) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qct_1: ;
  {
    NU32* X60Qx_545;
    {
      {
        if  ((!(IL64(0) < (*(&result_47)).len_0))) {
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
            X60Qx_545 = (&(*(&(*(&result_47)))).data_0[IL64(0)]);
            returnLabelX60Qh_498: ;}}
        returnLabelX60Qh_494: ;}}
    zeroMem_0_sysvq0asl(((void*)((void*)(&(*X60Qx_545)))), ((NI64)(n_16 * sizeof(NU32))));}
  XC2QXB4Qce_2: ;
  return result_47;}
static inline NU32* rowToWrite_0_Iu5fwe7_proukbwr2(seq_0_Igsxz3n_proukbwr2* s_31){
  NU32* result_48;
  NU32* X60Qx_546;
  NI64 X60Qx_547;
  {
    {
      X60Qx_547 = (*s_31).len_0;
      returnLabelX60Qh_501: ;}}
  if  (X60Qx_547 == IL64(0)) {
    {
      X60Qx_546 = ((NU32*)((NI64)IL64(8)));}}
  else {
    {
      NU32* X60Qx_548;
      {
        {
          X60Qx_548 = (&(*(&(*s_31))).data_0[IL64(0)]);
          returnLabelX60Qh_505: ;}}
      X60Qx_546 = ((NU32*)(&(*X60Qx_548)));}}
  ;
  result_48 = X60Qx_546;
  return result_48;}
static inline NI8* getQ_8_I5g8zto1_proukbwr2(seq_0_Itcb5t6_proukbwr2* s_42, NI64 i_82){
  if  ((!(i_82 < (*s_42).len_0))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
    );}
  ;
  if  ((!(IL64(0) <= i_82))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
    );}
  ;
  NI8* resultX60Qwres_0;
  {
    {
      resultX60Qwres_0 = (&(*(&(*s_42))).data_0[i_82]);
      returnLabelX60Qh_648: ;}}
  return resultX60Qwres_0;}
static inline NI16* getQ_8_Inqu2sp_proukbwr2(seq_0_I966onp_proukbwr2* s_44, NI64 i_83){
  if  ((!(i_83 < (*s_44).len_0))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
    );}
  ;
  if  ((!(IL64(0) <= i_83))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
    );}
  ;
  NI16* resultX60Qwres_0;
  {
    {
      resultX60Qwres_0 = (&(*(&(*s_44))).data_0[i_83]);
      returnLabelX60Qh_672: ;}}
  return resultX60Qwres_0;}
static inline NU16* getQ_8_I4zmmdf_proukbwr2(seq_0_Ip1xda31_proukbwr2* s_50, NI64 i_86){
  if  ((!(i_86 < (*s_50).len_0))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
    );}
  ;
  if  ((!(IL64(0) <= i_86))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
    );}
  ;
  NU16* resultX60Qwres_0;
  {
    {
      resultX60Qwres_0 = (&(*(&(*s_50))).data_0[i_86]);
      returnLabelX60Qh_744: ;}}
  return resultX60Qwres_0;}
static inline NU32* getQ_8_I1luqda1_proukbwr2(seq_0_Igsxz3n_proukbwr2* s_52, NI64 i_87){
  if  ((!(i_87 < (*s_52).len_0))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
    );}
  ;
  if  ((!(IL64(0) <= i_87))) {
    panic_0_sysvq0asl((string_0_sysvq0asl){
      .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
    );}
  ;
  NU32* resultX60Qwres_0;
  {
    {
      resultX60Qwres_0 = (&(*(&(*s_52))).data_0[i_87]);
      returnLabelX60Qh_768: ;}}
  return resultX60Qwres_0;}
static inline NI64 len_3_I3cga53_proukbwr2(seq_0_Igsxz3n_proukbwr2 s_53){
  NI64 result_88;
  result_88 = s_53.len_0;
  return result_88;}
static inline NI64 memSizeInBytes_0_Iqnemfx_proukbwr2(NI64 size_31){
  NB8 LENGC_OVF_ = NIM_FALSE;
  NI64 result_106;
  NI64 X60QconstRefTemp_0;
  LENGC_OVF_ = __builtin_mul_overflow(size_31, sizeof(NI8), &X60QconstRefTemp_0);
  result_106 = X60QconstRefTemp_0;
  if  (LENGC_OVF_) {
    goto XC2QXB4Qct_1;}
  ;
  XC2QXB4Qcz_3: ;
  if  ((!(((NI64)IL64(4611686018427387903)) < size_31))) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qct_1: ;
  {
    result_106 = ((NI64)IL64(9223372036854775807));}
  XC2QXB4Qce_2: ;
  return result_106;}
static inline NI64 memSizeInBytes_0_Ioqvae11_proukbwr2(NI64 size_36){
  NB8 LENGC_OVF_ = NIM_FALSE;
  NI64 result_111;
  NI64 X60QconstRefTemp_0;
  LENGC_OVF_ = __builtin_mul_overflow(size_36, sizeof(NU32), &X60QconstRefTemp_0);
  result_111 = X60QconstRefTemp_0;
  if  (LENGC_OVF_) {
    goto XC2QXB4Qct_1;}
  ;
  XC2QXB4Qcz_3: ;
  if  ((!(((NI64)IL64(4611686018427387903)) < size_36))) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qct_1: ;
  {
    result_111 = ((NI64)IL64(9223372036854775807));}
  XC2QXB4Qce_2: ;
  return result_111;}
void eQdestroy_1_I11e604_proukbwr2(seq_0_Itcb5t6_proukbwr2 s_93){
  if  ((!(s_93.data_0 == NIM_NIL))) {
    {
      NI64 i_94 = IL64(0);
      XC2QXB4Qlx_1: ;
      NB8 fenced_2;
      {
        {
          fenced_2 = NIM_FALSE;
          returnLabelX60Qh_862: ;}}
      dealloc_1_sysvq0asl(((void*)((void*)s_93.data_0)));
      seqFenceExit_0_sysvq0asl(fenced_2);}}
  ;}
void eQdestroy_1_Iosw86c_proukbwr2(seq_0_I966onp_proukbwr2 s_96){
  if  ((!(s_96.data_0 == NIM_NIL))) {
    {
      NI64 i_97 = IL64(0);
      XC2QXB4Qlx_1: ;
      NB8 fenced_4;
      {
        {
          fenced_4 = NIM_FALSE;
          returnLabelX60Qh_882: ;}}
      dealloc_1_sysvq0asl(((void*)((void*)s_96.data_0)));
      seqFenceExit_0_sysvq0asl(fenced_4);}}
  ;}
void eQdestroy_1_I9oa9mk1_proukbwr2(seq_0_Ip1xda31_proukbwr2 s_105){
  if  ((!(s_105.data_0 == NIM_NIL))) {
    {
      NI64 i_106 = IL64(0);
      XC2QXB4Qlx_1: ;
      NB8 fenced_10;
      {
        {
          fenced_10 = NIM_FALSE;
          returnLabelX60Qh_942: ;}}
      dealloc_1_sysvq0asl(((void*)((void*)s_105.data_0)));
      seqFenceExit_0_sysvq0asl(fenced_10);}}
  ;}
void eQdestroy_1_Ib6pp1_proukbwr2(seq_0_Igsxz3n_proukbwr2 s_108){
  if  ((!(s_108.data_0 == NIM_NIL))) {
    {
      NI64 i_109 = IL64(0);
      XC2QXB4Qlx_1: ;
      NB8 fenced_12;
      {
        {
          fenced_12 = NIM_FALSE;
          returnLabelX60Qh_962: ;}}
      dealloc_1_sysvq0asl(((void*)((void*)s_108.data_0)));
      seqFenceExit_0_sysvq0asl(fenced_12);}}
  ;}
void eQdestroyQ_SX4datX50lanX2e0X2eproukbwr2_0_proukbwr2(MatPlan_0_proukbwr2* dest_0){
  {
    seq_0_Iotb7mc_alg6wab0a sX60Qh_1041 = (*dest_0).ys_0;
    {
      if  ((!(sX60Qh_1041.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_1042 = IL64(0);
          XC2QXB4QlxX60Qh_1043: ;
          NB8 fencedX60Qh_1044;
          {
            {
              fencedX60Qh_1044 = NIM_FALSE;
              returnLabelX60Qh_1047: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1041.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_1044);}}
      ;
      returnLabelX60Qh_1045: ;}}
  {
    seq_0_Iotb7mc_alg6wab0a sX60Qh_1048 = (*dest_0).xs_0;
    {
      if  ((!(sX60Qh_1048.data_0 == NIM_NIL))) {
        {
          NI64 iX60Qh_1049 = IL64(0);
          XC2QXB4QlxX60Qh_1050: ;
          NB8 fencedX60Qh_1051;
          {
            {
              fencedX60Qh_1051 = NIM_FALSE;
              returnLabelX60Qh_1054: ;}}
          dealloc_1_sysvq0asl(((void*)((void*)sX60Qh_1048.data_0)));
          seqFenceExit_0_sysvq0asl(fencedX60Qh_1051);}}
      ;
      returnLabelX60Qh_1052: ;}}}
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
static inline NB8* rowOf_0_Iwzqol01_casgqvlte(Numbers_0_I7ro4cf1_ariqv3zzs* x_86){
  NB8* result_24;
  result_24 = (*x_86).first_0;
  return result_24;}
static inline NB8* rowToWrite_0_Imodm9p_ariqv3zzs(Numbers_0_I7ro4cf1_ariqv3zzs* x_125){
  NB8* result_30;
  result_30 = (*x_125).first_0;
  return result_30;}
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
static inline seq_0_Iotb7mc_alg6wab0a unwritten_0_Ihbfpnn_cpuy20tdr1(NI64 n_28, NB8 zeros_4){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Iotb7mc_alg6wab0a result_107;
  {
    {
      (*(&result_107)).len_0 = IL64(0);
      (*(&result_107)).data_0 = NIM_NIL;
      returnLabelX60Qh_1302: ;}}
  {
    {
      if  ((!(IL64(0) <= n_28))) {
        panic_0_sysvq0asl((string_0_sysvq0asl){
          .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I18379272799612419387_alg6wab0a)}
        );}
      ;
      {
        {
          if  (n_28 == IL64(0)) {
            result_107 = (seq_0_Iotb7mc_alg6wab0a){
              .len_0 = n_28, .data_0 = NIM_NIL}
            ;}
          else {
            NI64 memSizeX60Qh_1308;
            {
              {
                NI64 X60QconstRefTempX60Qh_1314;
                LENGC_OVF_ = __builtin_mul_overflow(n_28, sizeof(NI64), &X60QconstRefTempX60Qh_1314);
                memSizeX60Qh_1308 = X60QconstRefTempX60Qh_1314;
                if  (LENGC_OVF_) {
                  goto XC2QXB4QctX60Qh_1316;}
                ;
                XC2QXB4QczX60Qh_1315: ;
                if  ((!(((NI64)IL64(4611686018427387903)) < n_28))) {
                  goto XC2QXB4QceX60Qh_1317;}
                ;
                XC2QXB4QctX60Qh_1316: ;
                {
                  memSizeX60Qh_1308 = ((NI64)IL64(9223372036854775807));}
                XC2QXB4QceX60Qh_1317: ;
                returnLabelX60Qh_1318: ;}}
            void* X60QxX60Qh_1309 = alloc_1_sysvq0asl(memSizeX60Qh_1308);
            result_107 = (seq_0_Iotb7mc_alg6wab0a){
              .len_0 = n_28, .data_0 = ((NI64*)X60QxX60Qh_1309)}
            ;
            if  ((!(result_107.data_0 == NIM_NIL))) {
              string_0_sysvq0asl X60QxX60Qh_1310 = (string_0_sysvq0asl){
                .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
              ;}
            else {
              result_107.len_0 = IL64(0);
              oomHandler_0_sysvq0asl(memSizeX60Qh_1308);}
            ;}
          ;
          returnLabelX60Qh_1311: ;}}
      returnLabelX60Qh_1305: ;}}
  if  ((!zeros_4)) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qcz_3: ;
  if  ((!(IL64(0) < n_28))) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qct_1: ;
  {
    NI64* X60Qx_756;
    {
      {
        if  ((!(IL64(0) < (*(&result_107)).len_0))) {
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
            X60Qx_756 = (&(*(&(*(&result_107)))).data_0[IL64(0)]);
            returnLabelX60Qh_1326: ;}}
        returnLabelX60Qh_1322: ;}}
    zeroMem_0_sysvq0asl(((void*)((void*)(&(*X60Qx_756)))), ((NI64)(n_28 * sizeof(NI64))));}
  XC2QXB4Qce_2: ;
  return result_107;}
static inline NI64* rowToWrite_0_I3xxjs31_cpuy20tdr1(seq_0_Iotb7mc_alg6wab0a* s_31){
  NI64* result_108;
  NI64* X60Qx_757;
  NI64 X60Qx_758;
  {
    {
      X60Qx_758 = (*s_31).len_0;
      returnLabelX60Qh_1329: ;}}
  if  (X60Qx_758 == IL64(0)) {
    {
      X60Qx_757 = ((NI64*)((NI64)IL64(8)));}}
  else {
    {
      NI64* X60Qx_759;
      {
        {
          X60Qx_759 = (&(*(&(*s_31))).data_0[IL64(0)]);
          returnLabelX60Qh_1333: ;}}
      X60Qx_757 = ((NI64*)(&(*X60Qx_759)));}}
  ;
  result_108 = X60Qx_757;
  return result_108;}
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
static inline seq_0_Ijmiee61_con0ljxz8 unwritten_0_Ionclzw_cpuy20tdr1(NI64 n_29, NB8 zeros_5){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Ijmiee61_con0ljxz8 result_113;
  {
    {
      (*(&result_113)).len_0 = IL64(0);
      (*(&result_113)).data_0 = NIM_NIL;
      returnLabelX60Qh_1335: ;}}
  {
    {
      if  ((!(IL64(0) <= n_29))) {
        panic_0_sysvq0asl((string_0_sysvq0asl){
          .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I18379272799612419387_alg6wab0a)}
        );}
      ;
      {
        {
          if  (n_29 == IL64(0)) {
            result_113 = (seq_0_Ijmiee61_con0ljxz8){
              .len_0 = n_29, .data_0 = NIM_NIL}
            ;}
          else {
            NI64 memSizeX60Qh_1341;
            {
              {
                NI64 X60QconstRefTempX60Qh_1347;
                LENGC_OVF_ = __builtin_mul_overflow(n_29, sizeof(NU64), &X60QconstRefTempX60Qh_1347);
                memSizeX60Qh_1341 = X60QconstRefTempX60Qh_1347;
                if  (LENGC_OVF_) {
                  goto XC2QXB4QctX60Qh_1349;}
                ;
                XC2QXB4QczX60Qh_1348: ;
                if  ((!(((NI64)IL64(4611686018427387903)) < n_29))) {
                  goto XC2QXB4QceX60Qh_1350;}
                ;
                XC2QXB4QctX60Qh_1349: ;
                {
                  memSizeX60Qh_1341 = ((NI64)IL64(9223372036854775807));}
                XC2QXB4QceX60Qh_1350: ;
                returnLabelX60Qh_1351: ;}}
            void* X60QxX60Qh_1342 = alloc_1_sysvq0asl(memSizeX60Qh_1341);
            result_113 = (seq_0_Ijmiee61_con0ljxz8){
              .len_0 = n_29, .data_0 = ((NU64*)X60QxX60Qh_1342)}
            ;
            if  ((!(result_113.data_0 == NIM_NIL))) {
              string_0_sysvq0asl X60QxX60Qh_1343 = (string_0_sysvq0asl){
                .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
              ;}
            else {
              result_113.len_0 = IL64(0);
              oomHandler_0_sysvq0asl(memSizeX60Qh_1341);}
            ;}
          ;
          returnLabelX60Qh_1344: ;}}
      returnLabelX60Qh_1338: ;}}
  if  ((!zeros_5)) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qcz_3: ;
  if  ((!(IL64(0) < n_29))) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qct_1: ;
  {
    NU64* X60Qx_760;
    {
      {
        if  ((!(IL64(0) < (*(&result_113)).len_0))) {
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
            X60Qx_760 = (&(*(&(*(&result_113)))).data_0[IL64(0)]);
            returnLabelX60Qh_1359: ;}}
        returnLabelX60Qh_1355: ;}}
    zeroMem_0_sysvq0asl(((void*)((void*)(&(*X60Qx_760)))), ((NI64)(n_29 * sizeof(NU64))));}
  XC2QXB4Qce_2: ;
  return result_113;}
static inline NU64* rowToWrite_0_I2w98nq1_cpuy20tdr1(seq_0_Ijmiee61_con0ljxz8* s_32){
  NU64* result_114;
  NU64* X60Qx_761;
  NI64 X60Qx_762;
  {
    {
      X60Qx_762 = (*s_32).len_0;
      returnLabelX60Qh_1362: ;}}
  if  (X60Qx_762 == IL64(0)) {
    {
      X60Qx_761 = ((NU64*)((NI64)IL64(8)));}}
  else {
    {
      NU64* X60Qx_763;
      {
        {
          X60Qx_763 = (&(*(&(*s_32))).data_0[IL64(0)]);
          returnLabelX60Qh_1366: ;}}
      X60Qx_761 = ((NU64*)(&(*X60Qx_763)));}}
  ;
  result_114 = X60Qx_761;
  return result_114;}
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
static inline seq_0_Izimvvd1_ans73xenm unwritten_0_Iyuaeze1_cpuy20tdr1(NI64 n_27, NB8 zeros_3){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Izimvvd1_ans73xenm result_103;
  {
    {
      (*(&result_103)).len_0 = IL64(0);
      (*(&result_103)).data_0 = NIM_NIL;
      returnLabelX60Qh_1269: ;}}
  {
    {
      if  ((!(IL64(0) <= n_27))) {
        panic_0_sysvq0asl((string_0_sysvq0asl){
          .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I18379272799612419387_alg6wab0a)}
        );}
      ;
      {
        {
          if  (n_27 == IL64(0)) {
            result_103 = (seq_0_Izimvvd1_ans73xenm){
              .len_0 = n_27, .data_0 = NIM_NIL}
            ;}
          else {
            NI64 memSizeX60Qh_1275;
            {
              {
                NI64 X60QconstRefTempX60Qh_1281;
                LENGC_OVF_ = __builtin_mul_overflow(n_27, sizeof(NF64), &X60QconstRefTempX60Qh_1281);
                memSizeX60Qh_1275 = X60QconstRefTempX60Qh_1281;
                if  (LENGC_OVF_) {
                  goto XC2QXB4QctX60Qh_1283;}
                ;
                XC2QXB4QczX60Qh_1282: ;
                if  ((!(((NI64)IL64(4611686018427387903)) < n_27))) {
                  goto XC2QXB4QceX60Qh_1284;}
                ;
                XC2QXB4QctX60Qh_1283: ;
                {
                  memSizeX60Qh_1275 = ((NI64)IL64(9223372036854775807));}
                XC2QXB4QceX60Qh_1284: ;
                returnLabelX60Qh_1285: ;}}
            void* X60QxX60Qh_1276 = alloc_1_sysvq0asl(memSizeX60Qh_1275);
            result_103 = (seq_0_Izimvvd1_ans73xenm){
              .len_0 = n_27, .data_0 = ((NF64*)X60QxX60Qh_1276)}
            ;
            if  ((!(result_103.data_0 == NIM_NIL))) {
              string_0_sysvq0asl X60QxX60Qh_1277 = (string_0_sysvq0asl){
                .bytes_0 = 8439857260806892798ull, .more_0 = (&strlit_0_I17883998204239970631_alg6wab0a)}
              ;}
            else {
              result_103.len_0 = IL64(0);
              oomHandler_0_sysvq0asl(memSizeX60Qh_1275);}
            ;}
          ;
          returnLabelX60Qh_1278: ;}}
      returnLabelX60Qh_1272: ;}}
  if  ((!zeros_3)) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qcz_3: ;
  if  ((!(IL64(0) < n_27))) {
    goto XC2QXB4Qce_2;}
  ;
  XC2QXB4Qct_1: ;
  {
    NF64* X60Qx_752;
    {
      {
        if  ((!(IL64(0) < (*(&result_103)).len_0))) {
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
            X60Qx_752 = (&(*(&(*(&result_103)))).data_0[IL64(0)]);
            returnLabelX60Qh_1293: ;}}
        returnLabelX60Qh_1289: ;}}
    zeroMem_0_sysvq0asl(((void*)((void*)(&(*X60Qx_752)))), ((NI64)(n_27 * sizeof(NF64))));}
  XC2QXB4Qce_2: ;
  return result_103;}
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
static inline void zeroMem_0_sysvq0asl(void* dest_10, NI64 size_9){
  memset(dest_10, ((int)IL64(0)), ((size_t)size_9));}
static inline void seqFenceExit_0_sysvq0asl(NB8 fenced_0){
  }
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
static inline NI64 plusQpercentQ_3_sysvq0asl(NI64 x_137, NI64 y_94){
  NI64 result_5;
  result_5 = ((NI64)((NU64)(((NU64)x_137) + ((NU64)y_94))));
  return result_5;}
static inline NI64 minusQpercentQ_3_sysvq0asl(NI64 x_141, NI64 y_98){
  NI64 result_9;
  result_9 = ((NI64)((NU64)(((NU64)x_141) - ((NU64)y_98))));
  return result_9;}
static inline NI64 starQpercentQ_3_sysvq0asl(NI64 x_145, NI64 y_102){
  NI64 result_13;
  result_13 = ((NI64)((NU64)(((NU64)x_145) * ((NU64)y_102))));
  return result_13;}
