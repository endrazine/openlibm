/*
 * HPPA floating point format - minimal to avoid conflicts
 * Use conservative approach to avoid assembly issues
 */

/* HPPA is typically big-endian, use simple approach */
union IEEEl2bits {
	long double	e;
	struct {
		unsigned int	sign	:1;
		unsigned int	exp	:11;
		unsigned int	manh	:20;
		unsigned int	manl	:32;
	} bits;
};

#define	LDBL_NBIT	0x80000000
#define	mask_nbit_l(u)	((void)0)
#define	LDBL_MANH_SIZE	20
#define	LDBL_MANL_SIZE	32

/* Use system-provided values if available */
#ifndef LDBL_MAX_EXP
#define	LDBL_MAX_EXP	2047
#endif

#ifndef LDBL_MIN_EXP
#define	LDBL_MIN_EXP	(-1022)
#endif

/* Conservative macro to avoid assembly generation issues */
#define	LDBL_TO_ARRAY32(u, a) do {			\
	volatile union { long double ld; unsigned int i[2]; } conv;	\
	conv.ld = (u).e;				\
	(a)[0] = conv.i[1];  /* manl - adjust for endianness */	\
	(a)[1] = conv.i[0];  /* manh */			\
} while(0)

/* Define HPPA to use simpler math paths */
#define __HPPA_SIMPLE_MATH__ 1
