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
typedef struct seq_0_Iotb7mc_alg6wab0a{
  NI64 len_0;
  NI64* data_0;}
seq_0_Iotb7mc_alg6wab0a;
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
typedef N_NIMCALL_PTR(void,  X60Qt_0_IAiS64ZSEAnimcallZAfalseZAR17_sysvq0asl)(NI64);
seq_0_Iotb7mc_alg6wab0a newSeq_1_Ifq0odo1X60Qbody_0_resxo5vsx1(NI64 sizeX60Qb_2);
static inline NI64* getQ_8_Ii9b88kX60Qbody_0_resxo5vsx1(seq_0_Iotb7mc_alg6wab0a* sX60Qb_5, NI64 iX60Qb_4);
extern NI64 allocatedSize_0_sysvq0asl(void* p_29);
static inline NI64 recalcCap_0_sysvq0asl(NI64 oldCap_0, NI64 addedElements_0);
extern void* realloc_1_sysvq0asl(void* p_27, NI64 size_34);
extern X60Qt_0_IAiS64ZSEAnimcallZAfalseZAR17_sysvq0asl oomHandler_0_sysvq0asl;
static inline void seqFenceExit_0_sysvq0asl(NB8 fenced_0);
extern N_NOINLINE void __attribute__((noreturn)) panic_0_sysvq0asl(string_0_sysvq0asl s_81);
extern LongString_0_sysvq0asl const strlit_0_I12772532834582577562_ans73xenm;
extern LongString_0_sysvq0asl const strlit_0_I7548690297617547839_ans73xenm;
static inline void add_0_I8fahwb_ask5c81m5(seq_0_Iotb7mc_alg6wab0a* s_18, NI64 elem_1);
static inline NI64* getQ_8_Ii9b88k_ans73xenm(seq_0_Iotb7mc_alg6wab0a* s_9, NI64 i_5);
extern void eQdestroy_1_Iez2nr5_alg6wab0a(seq_0_Iotb7mc_alg6wab0a s_7);
static inline void putQ_8_Ijgx1q61_bufycwoyy1(seq_0_Iotb7mc_alg6wab0a* s_11, NI64 i_6, NI64 elem_2);
static inline NI64 memSizeInBytes_0_Iqj0wsf_alg6wab0a(NI64 size_6);
extern void* alloc_1_sysvq0asl(NI64 size_32);
extern LongString_0_sysvq0asl const strlit_0_I254376287442003950_bufycwoyy1;
extern LongString_0_sysvq0asl const strlit_0_I5800680306735620323_bufycwoyy1;
seq_0_Iotb7mc_alg6wab0a reshapedStrides_0_resxo5vsx1(seq_0_Iotb7mc_alg6wab0a shape_0, seq_0_Iotb7mc_alg6wab0a strides_0, seq_0_Iotb7mc_alg6wab0a newShape_0, NB8* ok_0){
  NB8 LENGC_OVF_ = NIM_FALSE;
  seq_0_Iotb7mc_alg6wab0a result_0;
  {
    {
      (*(&result_0)).len_0 = IL64(0);
      (*(&result_0)).data_0 = NIM_NIL;
      returnLabelX60Qh_2: ;}}
  (*ok_0) = NIM_TRUE;
  NI64 X60Qx_0;
  {
    {
      X60Qx_0 = newShape_0.len_0;
      returnLabelX60Qh_5: ;}}
  result_0 = newSeq_1_Ifq0odo1X60Qbody_0_resxo5vsx1(X60Qx_0);
  seq_0_Iotb7mc_alg6wab0a oldDims_0;
  {
    {
      oldDims_0 = (seq_0_Iotb7mc_alg6wab0a){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_11: ;}}
  seq_0_Iotb7mc_alg6wab0a oldStrides_0;
  {
    {
      oldStrides_0 = (seq_0_Iotb7mc_alg6wab0a){
        .len_0 = IL64(0), .data_0 = NIM_NIL}
      ;
      returnLabelX60Qh_24: ;}}
  NI64 X60Qx_1;
  {
    {
      X60Qx_1 = shape_0.len_0;
      returnLabelX60Qh_34: ;}}
  {
    NI64 X60Qlf_0 = IL64(0);
    NI64 X60Qii_0 = X60Qlf_0;
    if  (X60Qii_0 < X60Qx_1) {
      while  (NIM_TRUE) {
        {
          {
            NI64* X60Qii_2;
            {
              {
                X60Qii_2 = (&(*(&shape_0)).data_0[X60Qii_0]);
                returnLabelX60Qh_38: ;}}
            if  ((!((*X60Qii_2) == IL64(1)))) {
              {
                NI64* X60Qii_3;
                {
                  {
                    X60Qii_3 = (&(*(&shape_0)).data_0[X60Qii_0]);
                    returnLabelX60Qh_42: ;}}
                {
                  NI64 elemX60Qh_44 = (*X60Qii_3);
                  {
                    NB8 fencedX60Qh_45;
                    {
                      {
                        fencedX60Qh_45 = NIM_FALSE;
                        returnLabelX60Qh_54: ;}}
                    NI64 LX60Qh_46 = (*(&oldDims_0)).len_0;
                    {
                      NI64 X60QxX60Qh_47;
                      {
                        seq_0_Iotb7mc_alg6wab0a sX60Qh_55 = (*(&oldDims_0));
                        {
                          if  ((!(sX60Qh_55.data_0 == NIM_NIL))) {
                            {
                              NI64 X60QxX60Qh_58 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_55.data_0)));
                              X60QxX60Qh_47 = X60QxX60Qh_58;}}
                          else {
                            {
                              X60QxX60Qh_47 = IL64(0);}}
                          ;
                          returnLabelX60Qh_59: ;}}
                      if  ((!(X60QxX60Qh_47 < ((NI64)(((NI64)(LX60Qh_46 * sizeof(NI64))) + sizeof(NI64)))))) {
                        goto X60QLX60Qh_49;}
                      ;
                      {
                        NB8 X60QxX60Qh_48;
                        {
                          {
                            NI64 X60QxX60Qh_63;
                            {
                              seq_0_Iotb7mc_alg6wab0a sX60Qh_70 = (*(&oldDims_0));
                              {
                                if  ((!(sX60Qh_70.data_0 == NIM_NIL))) {
                                  {
                                    NI64 X60QxX60Qh_73 = allocatedSize_0_sysvq0asl(((void*)((void*)sX60Qh_70.data_0)));
                                    X60QxX60Qh_63 = X60QxX60Qh_73;}}
                                else {
                                  {
                                    X60QxX60Qh_63 = IL64(0);}}
                                ;
                                returnLabelX60Qh_74: ;}}
                            NI64 oldCapX60Qh_64 = ((NI64)_Qlengc_sdiv64(X60QxX60Qh_63, sizeof(NI64)));
                            NI64 newCapX60Qh_65 = recalcCap_0_sysvq0asl(oldCapX60Qh_64, IL64(1));
                            NI64 memSizeX60Qh_66;
                            {
                              {
                                NI64 X60QconstRefTempX60Qh_77;
                                LENGC_OVF_ = __builtin_mul_overflow(newCapX60Qh_65, sizeof(NI64), &X60QconstRefTempX60Qh_77);
                                memSizeX60Qh_66 = X60QconstRefTempX60Qh_77;
                                if  (LENGC_OVF_) {
                                  goto XC2QXB4QctX60Qh_79;}
                                ;
                                XC2QXB4QczX60Qh_78: ;
                                if  ((!(((NI64)IL64(4611686018427387903)) < newCapX60Qh_65))) {
                                  goto XC2QXB4QceX60Qh_80;}
                                ;
                                XC2QXB4QctX60Qh_79: ;
                                {
                                  memSizeX60Qh_66 = ((NI64)IL64(9223372036854775807));}
                                XC2QXB4QceX60Qh_80: ;
                                returnLabelX60Qh_81: ;}}
                            void* X60QxX60Qh_67 = realloc_1_sysvq0asl(((void*)((void*)(*(&oldDims_0)).data_0)), memSizeX60Qh_66);
                            NI64* pX60Qh_68 = ((NI64*)X60QxX60Qh_67);
                            if  (pX60Qh_68 == NIM_NIL) {
                              oomHandler_0_sysvq0asl(memSizeX60Qh_66);
                              X60QxX60Qh_48 = NIM_FALSE;}
                            else {
                              (*(&oldDims_0)).data_0 = pX60Qh_68;
                              X60QxX60Qh_48 = NIM_TRUE;}
                            ;
                            returnLabelX60Qh_69: ;}}
                        if  (X60QxX60Qh_48) {
                          goto X60QLX60Qh_49;}
                        ;}
                      seqFenceExit_0_sysvq0asl(fencedX60Qh_45);}
                    goto X60QLX60Qh_51;
                    X60QLX60Qh_49: ;
                    {
                      (*(&oldDims_0)).data_0[LX60Qh_46] = elemX60Qh_44;
                      NI64* X60QdesugarX60Qh_50 = (&(*(&oldDims_0)).len_0);
                      (*X60QdesugarX60Qh_50) = ((NI64)((*X60QdesugarX60Qh_50) + IL64(1)));
                      seqFenceExit_0_sysvq0asl(fencedX60Qh_45);}
                    X60QLX60Qh_51: ;
                    returnLabelX60Qh_52: ;}}
                NI64* X60Qii_4;
                {
                  {
                    if  ((!(X60Qii_0 < (*(&strides_0)).len_0))) {
                      panic_0_sysvq0asl((string_0_sysvq0asl){
                        .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
                      );}
                    ;
                    if  ((!(IL64(0) <= X60Qii_0))) {
                      panic_0_sysvq0asl((string_0_sysvq0asl){
                        .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
                      );}
                    ;
                    {
                      {
                        X60Qii_4 = (&(*(&(*(&strides_0)))).data_0[X60Qii_0]);
                        returnLabelX60Qh_89: ;}}
                    returnLabelX60Qh_85: ;}}
                add_0_I8fahwb_ask5c81m5((&oldStrides_0), (*X60Qii_4));}}
            ;}
          X60Qii_0 = ((NI64)(X60Qii_0 + IL64(1)));}
        if (!(X60Qii_0 < X60Qx_1)) break;}}
    ;
    X60Qii_1: ;}
  XC2QXB4Qlx_1: ;
  NI64 oi_0 = IL64(0);
  NI64 oj_0 = IL64(1);
  NI64 ni_0 = IL64(0);
  NI64 nj_0 = IL64(1);
  while  (NIM_TRUE) {
    NI64 X60Qx_7;
    {
      {
        X60Qx_7 = newShape_0.len_0;
        returnLabelX60Qh_92: ;}}
    if  ((!(ni_0 < X60Qx_7))) {
      {
        goto X60QL_6;}}
    ;
    {
      NI64 X60Qx_8;
      {
        {
          X60Qx_8 = oldDims_0.len_0;
          returnLabelX60Qh_95: ;}}
      if  (oi_0 < X60Qx_8) {
        {
          goto X60QL_5;}}
      ;}
    X60QL_6: ;
    goto XC2QXB4Qlx_3;
    X60QL_5: ;
    NI64* X60Qx_9;
    {
      {
        if  ((!(ni_0 < (*(&newShape_0)).len_0))) {
          panic_0_sysvq0asl((string_0_sysvq0asl){
            .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I12772532834582577562_ans73xenm)}
          );}
        ;
        if  ((!(IL64(0) <= ni_0))) {
          panic_0_sysvq0asl((string_0_sysvq0asl){
            .bytes_0 = 3328006671610032126ull, .more_0 = (&strlit_0_I7548690297617547839_ans73xenm)}
          );}
        ;
        X60Qx_9 = getQ_8_Ii9b88kX60Qbody_0_resxo5vsx1((&(*(&newShape_0))), ni_0);
        returnLabelX60Qh_99: ;}}
    NI64 np_0 = (*X60Qx_9);
    NI64* X60Qx_10 = getQ_8_Ii9b88k_ans73xenm((&oldDims_0), oi_0);
    NI64 op_0 = (*X60Qx_10);
    if  ((!(np_0 == op_0))) {
      while  (NIM_TRUE) {
        {
          if  (np_0 < op_0) {
            {
              NI64* X60Qx_11 = getQ_8_Ii9b88k_ans73xenm((&newShape_0), nj_0);
              np_0 = ((NI64)(np_0 * (*X60Qx_11)));
              nj_0 = ((NI64)(nj_0 + IL64(1)));}}
          else {
            {
              NI64* X60Qx_12 = getQ_8_Ii9b88k_ans73xenm((&oldDims_0), oj_0);
              op_0 = ((NI64)(op_0 * (*X60Qx_12)));
              oj_0 = ((NI64)(oj_0 + IL64(1)));}}
          ;}
        if (!((!(np_0 == op_0)))) break;}}
    ;
    XC2QXB4Qlx_5: ;
    {
      NI64 X60Qlf_2 = ((NI64)(oj_0 - IL64(1)));
      NI64 X60Qii_5 = oi_0;
      if  (X60Qii_5 < X60Qlf_2) {
        while  (NIM_TRUE) {
          {
            {
              NI64* X60Qii_7 = getQ_8_Ii9b88k_ans73xenm((&oldStrides_0), X60Qii_5);
              NI64* X60Qii_8 = getQ_8_Ii9b88k_ans73xenm((&oldDims_0), ((NI64)(X60Qii_5 + IL64(1))));
              NI64* X60Qii_9 = getQ_8_Ii9b88k_ans73xenm((&oldStrides_0), ((NI64)(X60Qii_5 + IL64(1))));
              if  ((!((*X60Qii_7) == ((NI64)((*X60Qii_8) * (*X60Qii_9)))))) {
                {
                  (*ok_0) = NIM_FALSE;
                  eQdestroy_1_Iez2nr5_alg6wab0a(oldStrides_0);
                  eQdestroy_1_Iez2nr5_alg6wab0a(oldDims_0);
                  return result_0;}}
              ;}
            X60Qii_5 = ((NI64)(X60Qii_5 + IL64(1)));}
          if (!(X60Qii_5 < X60Qlf_2)) break;}}
      ;
      X60Qii_6: ;}
    XC2QXB4Qlx_7: ;
    NI64* X60Qx_16 = getQ_8_Ii9b88k_ans73xenm((&oldStrides_0), ((NI64)(oj_0 - IL64(1))));
    putQ_8_Ijgx1q61_bufycwoyy1((&result_0), ((NI64)(nj_0 - IL64(1))), (*X60Qx_16));
    NI64 nk_0 = ((NI64)(nj_0 - IL64(1)));
    if  (ni_0 < nk_0) {
      while  (NIM_TRUE) {
        {
          NI64* X60Qx_17 = getQ_8_Ii9b88k_ans73xenm((&result_0), nk_0);
          NI64* X60Qx_18 = getQ_8_Ii9b88k_ans73xenm((&newShape_0), nk_0);
          putQ_8_Ijgx1q61_bufycwoyy1((&result_0), ((NI64)(nk_0 - IL64(1))), ((NI64)((*X60Qx_17) * (*X60Qx_18))));
          nk_0 = ((NI64)(nk_0 - IL64(1)));}
        if (!(ni_0 < nk_0)) break;}}
    ;
    XC2QXB4Qlx_9: ;
    ni_0 = nj_0;
    nj_0 = ((NI64)(nj_0 + IL64(1)));
    oi_0 = oj_0;
    oj_0 = ((NI64)(oj_0 + IL64(1)));}
  XC2QXB4Qlx_3: ;
  NI64 last_0 = IL64(1);
  if  (IL64(1) <= ni_0) {
    {
      NI64* X60Qx_19 = getQ_8_Ii9b88k_ans73xenm((&result_0), ((NI64)(ni_0 - IL64(1))));
      last_0 = (*X60Qx_19);}}
  ;
  NI64 X60Qx_20;
  {
    {
      X60Qx_20 = newShape_0.len_0;
      returnLabelX60Qh_102: ;}}
  {
    NI64 X60Qii_10 = ni_0;
    if  (X60Qii_10 < X60Qx_20) {
      while  (NIM_TRUE) {
        {
          {
            putQ_8_Ijgx1q61_bufycwoyy1((&result_0), X60Qii_10, last_0);}
          X60Qii_10 = ((NI64)(X60Qii_10 + IL64(1)));}
        if (!(X60Qii_10 < X60Qx_20)) break;}}
    ;
    X60Qii_11: ;}
  XC2QXB4Qlx_11: ;
  eQdestroy_1_Iez2nr5_alg6wab0a(oldStrides_0);
  eQdestroy_1_Iez2nr5_alg6wab0a(oldDims_0);
  return result_0;}
seq_0_Iotb7mc_alg6wab0a newSeq_1_Ifq0odo1X60Qbody_0_resxo5vsx1(NI64 sizeX60Qb_2){
  seq_0_Iotb7mc_alg6wab0a result_6;
  if  (sizeX60Qb_2 == IL64(0)) {
    result_6 = (seq_0_Iotb7mc_alg6wab0a){
      .len_0 = sizeX60Qb_2, .data_0 = NIM_NIL}
    ;}
  else {
    NI64 memSize_0 = memSizeInBytes_0_Iqj0wsf_alg6wab0a(sizeX60Qb_2);
    void* X60Qx_21 = alloc_1_sysvq0asl(memSize_0);
    result_6 = (seq_0_Iotb7mc_alg6wab0a){
      .len_0 = sizeX60Qb_2, .data_0 = ((NI64*)X60Qx_21)}
    ;
    if  ((!(result_6.data_0 == NIM_NIL))) {
      NI64 i_2 = IL64(0);
      if  (i_2 < sizeX60Qb_2) {
        while  (NIM_TRUE) {
          result_6.data_0[i_2] = ((NI64)IL64(0));
          i_2 = ((NI64)(i_2 + IL64(1)));
          if (!(i_2 < sizeX60Qb_2)) break;}}
      ;
      XC2QXB4Qlx_1: ;}
    else {
      result_6.len_0 = IL64(0);
      oomHandler_0_sysvq0asl(memSize_0);}
    ;}
  ;
  return result_6;}
static inline NI64* getQ_8_Ii9b88kX60Qbody_0_resxo5vsx1(seq_0_Iotb7mc_alg6wab0a* sX60Qb_5, NI64 iX60Qb_4){
  NI64* result_10;
  result_10 = (&(*sX60Qb_5).data_0[iX60Qb_4]);
  return result_10;}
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
static inline void seqFenceExit_0_sysvq0asl(NB8 fenced_0){
  }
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
