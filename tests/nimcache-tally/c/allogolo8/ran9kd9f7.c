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
LongString_0_sysvq0asl const strlit_0_I16961411146825000482_ran9kd9f7 = {
  .fullLen_0 = IL64(16309), .rc_0 = IL64(0), .capImpl_0 = IL64(0), .data_0 = "narry-reference 1\012numpy 2.5.5\012function random_permutation\012case 0/n0\012tol 0\012in seed uint32 - : 0\012arg n int 0\012out int64 0 :\012case 0/n1\012tol 0\012in seed uint32 - : 0\012arg n int 1\012out int64 1 : 0\012case 0/n2\012tol 0\012in seed uint32 - : 0\012arg n int 2\012out int64 2 : 1 0\012case 0/n10\012tol 0\012in seed uint32 - : 0\012arg n int 10\012out int64 10 : 2 8 4 9 1 6 7 3 0 5\012case 0/n100\012tol 0\012in seed uint32 - : 0\012arg n int 100\012out int64 100 : 26 86 2 55 75 93 16 73 54 95 53 92 78 13 7 30 22 24 33 8 43 62 3 71 45 48 6 99 82 76 60 80 90 68 51 27 18 56 63 74 1 61 42 41 4 15 17 40 38 5 91 59 0 34 28 50 11 35 23 52 10 31 66 57 79 85 32 84 14 89 19 29 49 97 98 69 20 94 72 77 25 37 81 46 39 65 58 12 88 70 87 36 21 83 9 96 67 64 47 44\012case 0/n1000\012tol 0\012in seed uint32 - : 0\012arg n int 1000\012out int64 1000 : 993 859 298 553 672 971 27 231 306 706 496 558 784 239 578 55 906 175 14 77 31 481 310 311 883 788 45 103 760 1 823 710 614 790 408 736 957 366 918 267 230 996 635 698 251 783 819 141 316 587 331 295 262 432 862 582 272 270 987 319 569 643 142 202 413 196 264 531 252 576 738 299 740 247 926 412 389 796 601 654 261 456 386 982 909 693 236 501 497 874 452 494 923 279 638 485 568 108 367 644 785 873 65 902 317 636 666 789 958 214 97 583 466 523 255 385 545 382 489 513 780 904 122 946 60 844 372 283 939 608 495 630 596 713 753 624 312 8 529 876 101 615 520 249 278 424 384 395 54 34 271 30 403 757 975 990 457 362 860 483 580 986 688 864 927 378 320 942 351 418 945 795 145 826 492 751 240 648 886 144 767 999 467 315 989 922 717 458 773 204 834 832 435 5 769 679 722 215 653 150 687 500 332 979 817 620 814 516 518 940 113 612 37 894 895 992 158 154 40 585 805 592 964 266 406 294 604 522 18 425 527 308 622 794 62 79 680 193 750 181 535 484 200 364 991 462 356 2 478 695 253 667 85 969 75 786 658 465 920 38 944 725 436 140 818 602 745 471 342 416 711 557 50 162 765 856 867 524 443 172 956 330 352 857 766 39 852 875 156 222 641 210 746 960 700 167 998 984 491 10 105 68 479 399 434 258 827 884 304 811 938 924 526 20 905 380 420 285 71 49 179 506 929 116 293 76 48 503 263 808 863 748 64 798 52 440 124 650 409 752 952 477 118 12 157 337 127 46 235 538 241 590 358 959 848 792 325 899 809 350 363 17 186 402 338 206 963 345 313 242 913 170 187 934 133 301 731 670 318 78 521 346 198 865 548 915 588 447 21 724 718 250 243 571 35 81 159 333 837 474 671 109 661 379 625 603 92 451 652 822 855 390 577 985 422 211 171 165 238 188 685 803 344 741 453 646 830 155 487 597 988 125 66 908 511 224 268 161 813 618 676 178 950 415 100 733 689 229 334 627 702 878 482 919 220 391 912 427 309 775 885 15 493 245 898 6 613 533 397 721 858 691 104 303 549 729 208 302 51 90 354 632 460 22 374 546 439 218 737 505 605 801 948 683 205 647 190 361 664 375 631 185 732 404 194 564 401 530 656 441 132 233 173 428 567 967 758 626 96 781 499 74 89 609 0 392 476 799 519 107 708 634 223 327 102 704 475 213 135 246 970 891 619 815 365 812 26 642 417 907 921 3 134 355 877 768 836 561 892 225 820 369 681 339 419 829 951 454 63 759 360 237 112 640 532 126 259 742 761 137 7 502 831 762 851 407 692 353 153 566 542 343 887 997 825 56 400 572 473 468 651 669 504 900 649 931 300 674 665 570 163 336 59 821 933 490 787 449 703 437 563 720 890 219 678 586 282 348 686 4 995 463 776 682 879 517 573 793 893 534 903 276 284 470 426 281 120 593 981 13 655 455 584 955 160 977 973 715 744 195 191 628 536 880 164 106 16 575 925 712 540 329 480 498 968 405 743 93 433 83 843 914 657 414 662 978 771 728 911 807 322 556 357 69 514 509 340 221 928 146 289 29 114 508 810 972 176 168 347 376 764 871 889 772 189 136 446 839 254 881 290 941 954 232 645 33 88 44 341 61 953 199 429 747 394 730 297 73 393 547 579 541 854 833 840 663 217 539 828 623 668 824 421 694 138 212 616 842 838 866 727 965 701 726 917 716 234 67 24 381 216 735 129 349 111 166 207 438 552 274 974 591 800 937 525 287 469 326 121 994 507 228 673 595 445 117 464 25 110 149 152 528 696 621 461 598 139 749 260 961 323 897 248 450 410 607 19 328 296 269 226 94 515 841 637 280 286 589 930 444 184 371 872 976 275 806 935 182 32 80 307 770 11 43 86 778 36 980 58 41 782 411 562 209 148 739 594 123 734 574 98 377 130 699 23 869 555 370 512 383 201 368 554 610 387 861 816 292 690 256 606 197 95 962 943 169 581 305 560 853 373 719 791 227 660 143 846 180 868 131 949 47 774 324 203 84 633 565 611 398 896 91 82 430 779 119 870 291 57 321 257 888 947 442 42 617 388 335 273 756 488 550 901 53 932 936 128 802 28 183 882 459 510 675 151 244 714 543 544 639 697 265 288 423 910 147 659 797 966 177 99 850 448 431 847 709 755 115 916 777 72 845 537 677 849 983 174 87 551 486 705 314 396 600 472 70 599 804 754 277 723 9 359 707 763 835 192 629 559 684\012case 0/rows-4x3\012tol 0\012in seed uint32 - : 0\012in x float64 4,3 : 0000000000000000 3ff8000000000000 4008000000000000 4012000000000000 4018000000000000 401e000000000000 4022000000000000 4025000000000000 4028000000000000 402b000000000000 402e000000000000 4030800000000000\012out float64 4,3 : 4022000000000000 4025000000000000 4028000000000000 402b000000000000 402e000000000000 4030800000000000 4012000000000000 4018000000000000 401e000000000000 0000000000000000 3ff8000000000000 4008000000000000\012case 0/blocks-3x4x2\012tol 0\012in seed uint32 - : 0\012in x int32 3,4,2 : 0 1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18 19 20 21 22 23\012out int32 3,4,2 : 16 17 18 19 20 21 22 23 8 9 10 11 12 13 14 15 0 1 2 3 4 5 6 7\012case 0/bools-5\012tol 0\012in seed uint32 - : 0\012in x bool 5 : 1 0 1 1 0\012out bool 5 : 1 1 0 1 0\012case 42/n0\012tol 0\012in seed uint32 - : 42\012arg n int 0\012out int64 0 :\012case 42/n1\012tol 0\012in seed uint32 - : 42\012arg n int 1\012out int64 1 : 0\012case 42/n2\012tol 0\012in seed uint32 - : 42\012arg n int 2\012out int64 2 : 1 0\012case 42/n10\012tol 0\012in seed uint32 - : 42\012arg n int 10\012out int64 10 : 8 1 5 0 7 2 9 4 3 6\012case 42/n100\012tol 0\012in seed uint32 - : 42\012arg n int 100\012out int64 100 : 83 53 70 45 44 39 22 80 10 0 18 30 73 33 90 4 76 77 12 31 55 88 26 42 69 15 40 96 9 72 11 47 85 28 93 5 66 65 35 16 49 34 7 95 27 19 81 25 62 13 24 3 17 38 8 78 6 64 36 89 56 99 54 43 50 67 46 68 61 97 79 41 58 48 98 57 75 32 94 59 63 84 37 29 1 52 21 2 23 87 91 74 86 82 20 60 71 14 92 51\012case 42/n1000\012tol 0\012in seed uint32 - : 42\012arg n int 1000\012out int64 1000 : 521 737 740 660 411 678 626 513 859 136 811 76 636 973 938 899 280 883 761 319 549 174 371 527 210 235 101 986 902 947 346 139 621 499 370 198 687 584 901 59 328 96 312 974 299 277 924 601 439 837 570 879 261 578 23 30 617 10 221 820 296 54 542 209 604 692 662 866 70 543 107 493 590 741 292 289 652 39 589 307 679 66 275 67 318 548 998 714 753 327 382 451 522 218 787 436 764 88 63 826 716 351 936 256 635 644 554 959 168 917 528 823 985 816 86 432 184 978 534 294 892 425 713 260 237 559 583 445 867 800 599 849 265 995 529 55 120 215 25 72 44 247 721 281 893 914 810 244 822 321 643 158 977 429 941 462 309 697 60 884 595 767 649 650 865 668 298 689 314 310 361 479 110 989 486 363 254 259 802 677 494 670 377 526 845 137 355 365 942 749 948 829 656 199 213 408 332 208 613 78 29 535 695 557 836 596 165 918 495 824 65 141 925 827 655 331 664 249 907 708 305 734 975 49 896 2 544 350 904 536 344 994 481 575 33 31 231 963 192 333 3 204 514 799 306 109 430 77 84 286 82 991 789 894 398 323 519 916 922 5 731 465 97 266 357 868 798 380 631 381 490 118 900 250 523 9 196 603 81 783 587 797 239 290 211 717 359 449 227 950 946 796 501 464 362 468 935 428 7 155 541 440 482 422 778 949 334 576 934 567 594 530 581 707 448 453 228 352 728 212 79 148 302 628 777 506 342 485 711 133 703 311 722 629 0 316 706 547 872 532 477 404 172 125 394 420 552 903 90 939 181 274 895 69 291 131 300 424 326 144 423 580 135 450 164 28 773 193 388 852 169 705 140 173 6 745 478 73 910 813 238 145 792 234 220 923 500 132 990 774 185 41 696 108 588 56 405 442 757 997 24 467 539 531 618 694 926 338 51 507 516 920 781 264 817 710 682 832 518 447 18 715 483 568 433 367 83 61 638 272 285 360 354 456 278 12 182 368 881 615 223 572 970 653 545 582 633 176 665 673 585 873 393 163 248 634 885 669 375 412 74 113 598 961 390 104 114 417 525 457 409 92 930 89 336 988 921 933 605 593 611 94 11 396 533 43 42 329 167 497 876 597 756 100 426 178 444 416 870 882 680 177 395 911 793 960 684 383 956 751 257 538 335 15 324 758 222 179 983 22 356 666 861 340 431 551 833 203 630 93 558 68 622 284 844 434 153 75 730 446 188 271 236 487 117 943 512 825 591 126 116 473 693 57 863 912 369 268 46 349 195 999 834 736 263 443 675 304 341 966 149 124 786 50 353 927 142 470 399 625 320 19 809 790 808 407 537 620 38 175 245 828 667 754 858 154 287 602 569 743 17 127 322 255 657 964 190 115 616 606 180 301 759 712 723 685 979 517 984 45 909 157 851 171 16 511 48 971 940 515 952 480 283 718 877 225 26 954 437 951 364 229 37 965 374 469 967 850 704 841 194 854 864 503 969 830 579 968 162 908 152 801 993 755 111 226 688 103 421 419 750 586 780 672 119 53 151 403 945 207 658 843 762 8 807 36 452 651 253 303 746 571 623 732 891 262 610 297 414 150 788 640 889 550 886 488 147 146 720 931 739 659 348 463 325 186 123 853 608 143 958 197 609 279 293 400 122 183 202 438 246 415 932 765 906 835 887 129 637 402 784 770 735 913 219 641 915 752 806 919 624 874 760 386 972 509 267 819 441 496 112 691 232 869 607 671 373 981 842 233 785 676 317 648 410 898 709 358 258 744 627 632 282 376 384 224 953 814 472 347 505 639 987 928 905 619 855 803 645 846 556 957 577 795 85 242 698 159 524 35 540 170 654 890 857 847 944 733 95 563 240 742 574 690 460 553 888 206 392 794 397 766 848 217 4 768 642 929 612 738 546 725 683 98 804 727 573 406 502 47 32 779 839 200 134 27 880 230 489 772 378 288 418 674 391 592 498 138 62 471 647 128 976 520 838 962 64 812 14 156 40 492 379 187 763 216 791 52 878 337 748 719 724 295 701 251 726 461 455 996 815 862 269 201 161 555 729 401 702 476 821 771 105 565 389 1 937 982 561 80 205 34 775 508 427 454 366 91 339 897 564 345 776 241 13 315 600 387 273 166 840 992 646 818 484 980 504 831 243 566 875 562 686 189 782 699 475 681 510 58 474 560 856 747 252 21 313 459 160 276 955 191 385 805 413 491 343 769 308 661 130 663 871 99 372 87 458 330 214 466 121 614 20 700 71 106 270 860 435 102\012case 42/rows-4x3\012tol 0\012in seed uint32 - : 42\012in x float64 4,3 : 0000000000000000 3ff8000000000000 4008000000000000 4012000000000000 4018000000000000 401e000000000000 4022000000000000 4025000000000000 4028000000000000 402b000000000000 402e000000000000 4030800000000000\012out float64 4,3 : 4012000000000000 4018000000000000 401e000000000000 402b000000000000 402e000000000000 4030800000000000 0000000000000000 3ff8000000000000 4008000000000000 4022000000000000 4025000000000000 4028000000000000\012case 42/blocks-3x4x2\012tol 0\012in seed uint32 - : 42\012in x int32 3,4,2 : 0 1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18 19 20 21 22 23\012out int32 3,4,2 : 0 1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18 19 20 21 22 23\012case 42/bools-5\012tol 0\012in seed uint32 - : 42\012in x bool 5 : 1 0 1 1 0\012out bool 5 : 0 0 1 1 1\012case array3/n0\012tol 0\012in seed int64 3 : 1 2 3\012arg n int 0\012out int64 0 :\012case array3/n1\012tol 0\012in seed int64 3 : 1 2 3\012arg n int 1\012out int64 1 : 0\012case array3/n2\012tol 0\012in seed int64 3 : 1 2 3\012arg n int 2\012out int64 2 : 1 0\012case array3/n10\012tol 0\012in seed int64 3 : 1 2 3\012arg n int 10\012out int64 10 : 0 4 8 1 2 6 7 5 3 9\012case array3/n100\012tol 0\012in seed int64 3 : 1 2 3\012arg n int 100\012out int64 100 : 35 61 66 98 21 11 64 68 96 16 38 60 33 32 86 3 82 71 79 76 55 9 23 18 48 53 5 14 62 72 46 17 8 54 99 0 80 31 19 59 91 92 58 65 97 41 50 90 84 36 42 73 10 7 63 70 13 74 6 24 88 39 77 49 1 89 51 34 30 15 37 81 22 2 28 44 20 52 75 56 87 78 27 45 47 43 4 40 95 12 83 57 85 26 29 69 93 67 25 94\012case array3/n1000\012tol 0\012in seed int64 3 : 1 2 3\012arg n int 1000\012out int64 1000 : 276 833 46 102 4 134 764 414 459 525 537 77 314 834 335 214 351 554 703 837 107 800 202 326 866 375 647 113 387 198 266 142 614 425 655 332 236 373 301 839 250 891 147 169 955 423 846 760 211 62 207 436 306 886 312 497 915 392 469 300 673 367 894 860 932 671 415 16 316 574 945 96 883 255 399 585 247 477 550 58 427 289 578 508 774 61 360 307 787 254 582 205 607 408 707 495 971 823 139 695 3 97 818 570 853 321 23 413 37 663 29 871 217 165 884 164 863 227 772 568 372 430 470 845 292 172 924 583 642 563 873 285 962 562 960 527 538 633 474 716 615 702 462 798 168 942 755 998 363 664 305 935 968 848 65 694 194 742 544 536 859 956 251 517 745 558 31 628 670 878 567 64 887 909 789 190 0 393 73 167 641 710 114 140 88 406 531 338 243 751 48 676 813 799 104 252 933 170 453 565 81 36 242 687 434 66 526 397 361 662 815 455 456 934 482 342 402 739 581 468 223 708 458 895 949 767 659 553 420 448 623 872 5 576 521 996 917 398 47 209 552 734 569 796 785 178 374 26 310 761 391 267 466 966 820 115 991 783 807 643 721 106 431 914 262 961 975 21 861 736 921 83 388 713 545 608 492 752 636 572 279 724 350 548 624 555 730 847 811 900 479 501 347 870 674 987 590 457 868 948 666 141 985 944 55 840 952 657 22 484 57 215 346 72 238 149 222 232 681 337 566 856 126 754 293 704 689 118 648 976 269 597 493 511 330 485 920 515 33 844 619 339 898 160 649 320 309 627 192 770 98 270 152 324 804 784 441 696 137 829 629 108 802 950 220 345 377 852 304 937 403 857 419 99 87 156 154 221 297 899 404 268 260 830 364 422 273 447 794 109 589 741 507 302 699 452 869 433 136 957 513 103 299 500 230 749 11 923 541 278 540 667 729 977 740 658 997 294 206 876 656 543 522 219 157 843 778 874 732 383 10 54 471 417 609 506 725 280 705 467 382 851 672 688 911 816 80 575 445 556 132 514 855 203 653 504 771 359 362 442 777 781 684 618 381 587 112 682 586 105 620 128 389 967 523 559 271 528 990 645 352 130 775 187 626 401 904 939 594 530 319 779 241 579 943 191 473 879 53 875 240 226 927 637 491 196 954 50 317 509 94 727 714 384 409 224 438 697 494 116 411 685 654 212 131 603 34 812 535 913 635 821 274 245 331 768 465 416 865 503 889 193 668 323 246 385 174 625 611 91 343 201 691 325 450 70 286 379 617 669 983 969 328 231 315 82 720 953 690 547 435 329 163 901 801 15 766 731 759 973 161 546 496 2 265 195 272 984 100 639 793 788 428 464 182 119 25 125 981 992 151 910 256 400 158 133 881 744 177 144 723 75 842 84 592 520 692 661 228 931 808 838 366 862 150 999 186 155 757 184 275 488 67 746 349 706 902 437 631 336 621 443 446 532 822 686 806 481 49 287 980 148 32 340 612 38 218 728 166 841 486 601 750 634 722 290 264 610 893 444 14 288 120 505 888 313 588 263 380 758 512 475 213 35 478 737 451 259 907 776 19 39 827 502 229 928 28 638 630 970 665 432 988 68 358 42 146 650 40 769 780 519 936 480 281 803 903 533 919 524 849 826 277 181 651 717 253 176 677 418 819 60 959 693 646 369 410 487 753 424 111 978 792 365 711 188 712 616 897 327 303 353 311 867 368 698 334 258 580 809 122 74 476 632 995 679 9 892 880 179 498 6 59 795 573 244 162 835 700 138 44 791 135 947 982 257 906 145 1 912 974 86 461 577 986 709 908 333 925 743 825 204 341 896 454 395 20 571 946 439 8 765 354 885 890 510 916 490 17 810 27 124 591 429 171 210 407 396 239 994 233 79 298 993 499 472 605 831 318 101 683 718 622 234 918 782 295 832 564 261 584 773 828 370 850 542 854 248 972 282 756 95 30 71 929 183 440 529 735 357 613 90 489 644 726 951 675 964 449 790 405 127 836 24 283 291 905 941 52 371 110 216 557 882 858 63 45 817 41 786 18 748 7 421 814 426 958 678 593 200 560 92 733 640 284 159 595 600 938 460 824 390 76 738 762 877 701 356 763 322 123 394 199 561 549 189 121 13 604 378 518 344 719 551 180 129 249 12 864 51 930 599 989 926 143 805 463 965 534 386 596 208 89 412 598 940 660 602 308 715 235 56 483 117 680 78 376 225 539 173 175 43 237 516 296 197 355 747 652 348 979 185 85 922 797 69 93 963 153 606\012case array3/rows-4x3\012tol 0\012in seed int64 3 : 1 2 3\012in x float64 4,3 : 0000000000000000 3ff8000000000000 4008000000000000 4012000000000000 4018000000000000 401e000000000000 4022000000000000 4025000000000000 4028000000000000 402b000000000000 402e000000000000 4030800000000000\012out float64 4,3 : 0000000000000000 3ff8000000000000 4008000000000000 402b000000000000 402e000000000000 4030800000000000 4012000000000000 4018000000000000 401e000000000000 4022000000000000 4025000000000000 4028000000000000\012case array3/blocks-3x4x2\012tol 0\012in seed int64 3 : 1 2 3\012in x int32 3,4,2 : 0 1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18 19 20 21 22 23\012out int32 3,4,2 : 0 1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18 19 20 21 22 23\012case array3/bools-5\012tol 0\012in seed int64 3 : 1 2 3\012in x bool 5 : 1 0 1 1 0\012out bool 5 : 1 1 0 1 0\012"}
;
string_0_sysvq0asl const randomPermutationCases_0_ran9kd9f7 = {
  .bytes_0 = 8227365626727984894ull, .more_0 = (&strlit_0_I16961411146825000482_ran9kd9f7)}
;
