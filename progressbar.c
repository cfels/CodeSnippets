
#include <windows.h>
#include <stdio.h>

int main()
{
    // fix shitty windows encoding issue
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    // how long will the progress bar be?
    int width = 30;
    int progress = 0;

    int r1 = 173, g1 = 216, b1 = 230;
    int r2 = 255, g2 = 182, b2 = 193;

    while (progress <= width)
    {
        printf("\r");

        for (int i = 0; i < width; ++i)
        {
            if (i < progress)
            {
                float t = (float)i / width;

                int r = (1 - t) * r1 + t * r2;
                int g = (1 - t) * g1 + t * g2;
                int b = (1 - t) * b1 + t * b2;

                printf("\033[38;2;%d;%d;%dm█", r, g, b);
            }
            else
            {
                printf("\033[38;2;70;70;70m░");
            }
        }

        printf("\033[0m %d%%", progress * 100 / width);
        fflush(stdout);

        Sleep(100);
        progress++;
    }
    return 0;
}
