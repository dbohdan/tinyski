#include <signal.h>    //  ski.3d2k.com
#include <stdint.h>    // By Frank Force
#include <stdio.h>     //  -+TINY SKI+-
#include <stdlib.h>    // Unoffical port
#include <sys/ioctl.h> // .O       O....
#include <termios.h>   // ..O  \^\  O...
#include <time.h>      // ...O       O..
#include <unistd.h>    // ....O       O.

#define KEY_NOTHING 0
#define KEY_RETURN 1
#define KEY_LEFT 2
#define KEY_RIGHT 4

struct termios old_attr;

void clean_up()
{
    // Show the cursor.
    printf("\033[?25h");
    tcsetattr(STDIN_FILENO, TCSANOW, &old_attr);
}

void handle_signal(int sig)
{
    exit(0);
}

// Rough and buggy.
uint8_t get_input()
{
    int bytes = 0;

    if (ioctl(STDIN_FILENO, FIONREAD, &bytes) == -1 || bytes == 0)
    {
        return 0;
    }

    uint8_t k = 0, pk = 0, ppk = 0, result = KEY_NOTHING;

    for (int i = 0; i < bytes; i++)
    {
        ppk = pk;
        pk = k;

        if (read(STDIN_FILENO, &k, 1) <= 0)
            return result;

        if (ppk == '\033' && pk == '[')
        {
            if (k == 'C')
                result = KEY_RIGHT;
            if (k == 'D')
                result = KEY_LEFT;
        }

        if (k == 'a' || k == 'h')
            result = KEY_LEFT;
        if (k == 'd' || k == 'l')
            result = KEY_RIGHT;
        if (k == '\n' || k == '\r')
            result = KEY_RETURN;
    }

    return result;
}

void cursor_absx_rely(int16_t x, int16_t dy)
{
    printf("\033[%dA\033[%dG", dy, x + 1);
}

void cursor_save()
{
    printf("\033[s");
}

void cursor_restore()
{
    printf("\033[u");
}

void sleep_ms(int32_t ms)
{
    struct timespec ts = {0, ms * 1000000L};
    nanosleep(&ts, NULL);
}

void O(int _)
{
    while (_--)
        printf("%c", !(rand() % (9)) ? '*' : '.');
}

int main()
{
    struct termios new_attr;

    atexit(clean_up);
    signal(SIGINT, handle_signal);
    signal(SIGTERM, handle_signal);

    tcgetattr(STDIN_FILENO, &old_attr);
    new_attr = old_attr;
    new_attr.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &new_attr);
    setvbuf(stdout, NULL, _IONBF, 0);

    // Hide the cursor.
    printf("\033[?25l");

_:
    int16_t s = 72, k = 1, i = 70, w = 11, h = 0, o = 36, a[11][2], *g = *a, m, e = -1;

    while (w--)
        printf("\n");
    srand((int)time(0));

    while (++w < 12 || g[1] >= o && *g < o)
    {
        O(k);
        printf("O");
        for (m = i; m--;)
            printf("%c", w % 100 ? ' ' : '-');
        printf("O");
        O(s - k - i);
        if (w % 10 == 0)
            printf(" %i", w / 10);
        cursor_save();
        cursor_absx_rely(o - 1, 11);
        printf(". .");
        cursor_restore();
        printf("\n");

        uint8_t input = get_input();
        m = 0;
        if (input == KEY_LEFT)
        {
            m = -1;
        }
        else if (input == KEY_RIGHT)
        {
            m = 1;
        }
        o += m;

        cursor_save();
        cursor_absx_rely(o - 1, 11);
        printf(m ? m < 0 ? "/^/" : "\\^\\" : "|^|");
        *g++ = k;
        *g = i + k;
        cursor_restore();
        h = k < 1 ? 1 : s <= k + i ? -1 : !(rand() % (50)) ? !(rand() % (2)) * 2 - 1 : h;
        k += !(rand() % (2)) * h;
        sleep_ms(w < 99 ? 50 - w / 3 : 16);
        !(rand() % (5)) ? e = i < -25 * e * !(rand() % (i - 15)) || 25 < i * e && !(rand() % (35 - i)) ? -e : e,
                          k -= e * (!(rand() % (2)) * k || s < k + i + e), i += e : 1;
        g = a[w % 11];
    }
    printf("\n%g meters!", w * .1 - 1.1);
    while (get_input() != KEY_RETURN)
        sleep_ms(10);
    goto _;
}
