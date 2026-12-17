/*
 * Regression for the 32.5 km boundary in the MSISE density models.
 * Build separately with msise90_sub.c and -DMSISE_ENTRY=gtd6_, then
 * with nrlmsise00_sub.c and -DMSISE_ENTRY=gtd7_. Link both against libf2c.
 * Run each executable without arguments for a cold start at the boundary,
 * then with 32.501 32.5 32.499 and 32.499 32.5 32.501 to test both crossings.
 */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include "f2c.h"

extern int MSISE_ENTRY(integer *, real *, real *, real *, real *, real *,
                       real *, real *, real *, integer *, real *, real *);

static int CheckAltitude(real altitude)
{
    integer day = 26172;
    integer mass = 48;
    real seconds = 29000.0f;
    real latitude = 60.0f;
    real longitude = -70.0f;
    real localTime = 16.0f;
    real f107Average = 150.0f;
    real f107 = 150.0f;
    real ap[7] = {4.0f, 4.0f, 4.0f, 4.0f, 4.0f, 4.0f, 4.0f};
    real densities[9] = {0.0f};
    real temperatures[2] = {0.0f};

    MSISE_ENTRY(&day, &seconds, &altitude, &latitude, &longitude,
                &localTime, &f107Average, &f107, ap, &mass,
                densities, temperatures);
    if (!isfinite(densities[5]) || densities[5] <= 0.0f ||
        !isfinite(temperatures[1]) || temperatures[1] <= 0.0f)
    {
        fprintf(stderr, "%.3f km: density=%g temperature=%g\n",
                altitude, densities[5], temperatures[1]);
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}

int main(int argc, char **argv)
{
    if (argc == 1)
    {
        return CheckAltitude(32.5f);
    }
    for (int i = 1; i < argc; ++i)
    {
        if (CheckAltitude((real)strtod(argv[i], NULL)) != EXIT_SUCCESS)
        {
            return EXIT_FAILURE;
        }
    }
    return EXIT_SUCCESS;
}
