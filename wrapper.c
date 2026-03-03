#include <emscripten.h>

/* f2c-generated prototypes — Fortran passes everything by pointer */
extern int bscall_(double *s, double *k, double *t, double *r,
                   double *sigma, double *cprice, double *pprice);

extern int bsfull_(double *s, double *k, double *t, double *r,
                   double *sigma, double *cprice, double *pprice,
                   double *d1, double *d2, double *nd1, double *nd2,
                   double *pvk);

/* Result buffer: cprice, pprice, d1, d2, nd1, nd2, pvk */
static double results[7];

EMSCRIPTEN_KEEPALIVE
double bs_call(double s, double k, double t, double r, double sigma) {
    double cprice, pprice;
    bscall_(&s, &k, &t, &r, &sigma, &cprice, &pprice);
    return cprice;
}

EMSCRIPTEN_KEEPALIVE
double bs_put(double s, double k, double t, double r, double sigma) {
    double cprice, pprice;
    bscall_(&s, &k, &t, &r, &sigma, &cprice, &pprice);
    return pprice;
}

EMSCRIPTEN_KEEPALIVE
double *bs_full(double s, double k, double t, double r, double sigma) {
    bsfull_(&s, &k, &t, &r, &sigma,
            &results[0], &results[1],   /* cprice, pprice */
            &results[2], &results[3],   /* d1, d2 */
            &results[4], &results[5],   /* nd1, nd2 */
            &results[6]);               /* pvk */
    return results;
}
