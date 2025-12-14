#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>

#define VX 0.8
#define VY -1.2
#define VZ 0.9
#define VW -0.5

#define E 1.0

#define WIDTH 40
#define HEIGHT 20

// ANSI Color Codes
#define COLOR_RED "\033[38;2;255;10;10m"
#define COLOR_GREEN "\033[38;2;0;255;65m"
#define COLOR_BLUE "\033[38;2;30;144;255m"
#define COLOR_RESET "\033[0m"

#define HIDE_CURSOR "\033[?25l"
#define SHOW_CURSOR "\033[?25h"

void draw_frame(double t, double x, double y, double z, double w, double side_length, double e, double vx, double vy, double vz, double vw)
{

    printf("\033[H");

    int col = (int)((x / side_length) * (WIDTH - 2)) + 1;
    int row = (int)((y / side_length) * (HEIGHT - 2)) + 1;

    // Depth Logic (z axis)
    char ball;
    if (z >= (side_length * (0.67)))
        ball = '@'; // Close (Big)
    else if (z >= side_length * (0.33) && z < side_length * (0.67))
        ball = 'O'; // Mid
    else
        ball = '.'; // Far (Small)

    // w axis as color

    char *ball_color;
    if (w >= (side_length * (0.67)))
        ball_color = COLOR_RED;
    else if (w >= side_length * (0.33) && w < side_length * (0.67))
        ball_color = COLOR_GREEN;
    else
        ball_color = COLOR_BLUE;

    for (int i = 0; i < HEIGHT; i++)
    {
        for (int j = 0; j < WIDTH; j++)
        {
            if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1)
                printf("#");
            else if (i == row && j == col)

                printf("%s%c%s", ball_color, ball, COLOR_RESET);
            else
                printf(" ");
        }
        printf("\n");
    }
    printf("Pos: (%.2f, %.2f, %.2f, %.2f)  \n", x, y, z, w);
    printf("Time: %.2f sec\n", t);
    printf("Vel: (%.2f, %.2f, %.2f, %.2f)  \n", vx, vy, vz, vw);
    printf("Coeff of Restitution: %.2f  \n", e);
}

void simulate(double vx, double vy, double vz, double vw, double e)
{
    double x = 1.0, y = 1.0, z = 1.0, w = 1.0;
    double dt = 0.05;
    double side_length = 2.0;
    double t = 0.0;

    printf("\033[2J");
    printf(HIDE_CURSOR);

    while (1)
    {
        draw_frame(t, x, y, z, w, side_length, e, vx, vy, vz, vw);

        // Physics Logic
        if (x + vx * dt <= 0 || x + vx * dt >= side_length)
            vx = -vx * e;

        if (y + vy * dt <= 0 || y + vy * dt >= side_length)
            vy = -vy * e;

        if (z + vz * dt <= 0 || z + vz * dt >= side_length)
            vz = -vz * e;

        if (w + vw * dt <= 0 || w + vw * dt >= side_length)
            vw = -vw * e;

        x += vx * dt;
        y += vy * dt;
        z += vz * dt;
        w += vw * dt;

        t += dt;

        usleep(50000);
    }
}

void cleanup(int sig)
{
    (void)sig;
    printf(SHOW_CURSOR);
    exit(0);
}

int main(int argc, char const *argv[])
{
    signal(SIGINT, cleanup);

    if (argc >= 2 && (strcmp(argv[1], "-h") == 0 ||
                      strcmp(argv[1], "--help") == 0 ||
                      strcmp(argv[1], "help") == 0 ||
                      strcmp(argv[1], "h") == 0 ||
                      strcmp(argv[1], "-help") == 0))
    {
        printf("Usage: ./ball [e] [vx] [vy] [vz] [vw]\n");
        printf("  e   : Coefficient of Restitution (0.0 - 1.0)\n");
        printf("  vx, vy, vz, vw : Initial velocities\n");
        return 0;
    }

    double e = E;
    double vx = VX, vy = VY, vz = VZ, vw = VW;

    if (argc >= 2)
        e = atof(argv[1]);
    if (argc >= 3)
        vx = atof(argv[2]);
    if (argc >= 4)
        vy = atof(argv[3]);
    if (argc >= 5)
        vz = atof(argv[4]);
    if (argc >= 6)
        vw = atof(argv[5]);

    if (e < 0 || e > 1)
    {
        fprintf(stderr, "Error: e must be between 0 and 1\n");
        return 1;
    }

    simulate(vx, vy, vz, vw, e);

    return 0;
}