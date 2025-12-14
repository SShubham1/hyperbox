#include <stdio.h>

void simulate(const double T, double vx, double vy, double vz, double e)
{
    double x = 1;
    double y = 1;
    double z = 1;
    double t = 0;
    double dt = 0.01;
    
    while (t < T)
    {
        printf("Ball at (%0.2f, %0.2f, %0.2f) when %0.2f seconds have passed\n", x, y, z, t);
        
        if (x + vx * dt < 0 || x + vx * dt > 2)
        {
            vx = -vx*e;
        }
        if (y + vy * dt < 0 || y + vy * dt > 2)
        {
            vy = -vy*e;
        }
        if (z + vz * dt < 0 || z + vz * dt > 2)
        {
            vz = -vz*e;
        }

        x += vx * dt;
        y += vy * dt;
        z += vz * dt;
        t += dt;
    }
}

int main()
{
    simulate(10, 1, -2, -1, 0.75);
    return 0;
}