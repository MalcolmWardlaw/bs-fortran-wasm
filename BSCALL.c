/* BSCALL.F -- translated by f2c (version 20240504).
   You must link the resulting object file with libf2c:
	on Microsoft Windows system, link with libf2c.lib;
	on Linux or Unix systems, link with .../path/to/libf2c.a -lm
	or, if you install libf2c.a in a standard place, with -lf2c -lm
	-- in that order, at the end of the command line, as in
		cc *.o -lf2c -lm
	Source for libf2c is in /netlib/f2c/libf2c.zip, e.g.,

		http://www.netlib.org/f2c/libf2c.zip
*/

#include "f2c.h"

/*     ============================================= */
/*     BLACK-SCHOLES EUROPEAN OPTION PRICING MODEL */
/*     F. BLACK & M. SCHOLES (1973) */
/*     ============================================= */

/* Subroutine */ int bscall_(doublereal *s, doublereal *k, doublereal *t, 
	doublereal *r__, doublereal *sigma, doublereal *cprice, doublereal *
	pprice)
{
    /* System generated locals */
    doublereal d__1;

    /* Builtin functions */
    double log(doublereal), sqrt(doublereal), exp(doublereal);

    /* Local variables */
    static doublereal d1, d2;
    extern doublereal cnd_(doublereal *);


/*     COMPUTE D1 AND D2 */

/* Computing 2nd power */
    d__1 = *sigma;
    d1 = (log(*s / *k) + (*r__ + d__1 * d__1 * .5) * *t) / (*sigma * sqrt(*t))
	    ;
    d2 = d1 - *sigma * sqrt(*t);

/*     EUROPEAN CALL: C = S*N(D1) - K*EXP(-R*T)*N(D2) */

    *cprice = *s * cnd_(&d1) - *k * exp(-(*r__) * *t) * cnd_(&d2);

/*     EUROPEAN PUT VIA PUT-CALL PARITY */

    *pprice = *cprice - *s + *k * exp(-(*r__) * *t);

    return 0;
} /* bscall_ */


/*     ============================================= */
/*     FULL BLACK-SCHOLES WITH ALL INTERMEDIATES */
/*     RETURNS: CPRICE, PPRICE, D1, D2, ND1, ND2, PVK */
/*     ============================================= */

/* Subroutine */ int bsfull_(doublereal *s, doublereal *k, doublereal *t, 
	doublereal *r__, doublereal *sigma, doublereal *cprice, doublereal *
	pprice, doublereal *d1, doublereal *d2, doublereal *nd1, doublereal *
	nd2, doublereal *pvk)
{
    /* System generated locals */
    doublereal d__1;

    /* Builtin functions */
    double log(doublereal), sqrt(doublereal), exp(doublereal);

    /* Local variables */
    extern doublereal cnd_(doublereal *);


/*     COMPUTE D1 AND D2 */

/* Computing 2nd power */
    d__1 = *sigma;
    *d1 = (log(*s / *k) + (*r__ + d__1 * d__1 * .5) * *t) / (*sigma * sqrt(*t)
	    );
    *d2 = *d1 - *sigma * sqrt(*t);

/*     CUMULATIVE NORMALS */

    *nd1 = cnd_(d1);
    *nd2 = cnd_(d2);

/*     PRESENT VALUE OF STRIKE */

    *pvk = *k * exp(-(*r__) * *t);

/*     EUROPEAN CALL AND PUT */

    *cprice = *s * *nd1 - *pvk * *nd2;
    *pprice = *cprice - *s + *pvk;

    return 0;
} /* bsfull_ */


/*     ============================================= */
/*     CUMULATIVE NORMAL DISTRIBUTION FUNCTION */
/*     ABRAMOWITZ & STEGUN (1964), FORMULA 26.2.17 */
/*     ============================================= */

doublereal cnd_(doublereal *x)
{
    /* System generated locals */
    doublereal ret_val, d__1, d__2, d__3, d__4, d__5;

    /* Builtin functions */
    double sqrt(doublereal), exp(doublereal);

    /* Local variables */
    static doublereal l, k2;


    l = abs(*x);
    k2 = 1. / (l * .2316419 + 1.);
/* Computing 2nd power */
    d__1 = k2;
/* Computing 3rd power */
    d__2 = k2;
/* Computing 4th power */
    d__3 = k2, d__3 *= d__3;
/* Computing 5th power */
    d__4 = k2, d__5 = d__4, d__4 *= d__4;
    ret_val = 1. - 1. / sqrt(6.2831853071795862) * exp(-l * l / 2.) * (k2 * 
	    .31938153 + d__1 * d__1 * -.356563782 + d__2 * (d__2 * d__2) * 
	    1.781477937 + d__3 * d__3 * -1.821255978 + d__5 * (d__4 * d__4) * 
	    1.330274429);

    if (*x < 0.) {
	ret_val = 1. - ret_val;
    }

    return ret_val;
} /* cnd_ */

