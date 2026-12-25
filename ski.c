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
    printf("\0337");
}

void cursor_restore()
{
    printf("\0338");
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
    int16_t columns = 72, left = 1, width = 70, distance = 11, sign = 0, x = 36, boundaries[11][2], *boundary = *boundaries,
            gain = -1;

    while (distance--)
        printf("\n");
    srand((int)time(0));

    while (++distance < 12 || boundary[1] >= x && boundary[0] < x)
    {
        O(left);
        printf("O");
        for (int16_t j = width; j--;)
            printf("%c", distance % 100 ? ' ' : '-');
        printf("O");
        O(columns - left - width);
        if (distance % 10 == 0)
            printf(" %i", distance / 10);
        cursor_save();
        cursor_absx_rely(x - 1, 11);
        printf(". .");
        cursor_restore();
        printf("\n");

        uint8_t input = get_input();
        int16_t dx = 0;
        if (input == KEY_LEFT)
        {
            dx = -1;
        }
        else if (input == KEY_RIGHT)
        {
            dx = 1;
        }
        x += dx;

        cursor_save();
        cursor_absx_rely(x - 1, 11);
        printf(dx ? (dx < 0 ? "/^/" : "\\^\\") : "|^|");
        *boundary++ = left;
        *boundary = width + left;
        cursor_restore();

        if (left < 1)
        {
            sign = 1;
        }
        else if (columns <= left + width)
        {
            sign = -1;
        }
        else
        {
            sign = rand() % 50 ? sign : !(rand() % 2) * 2 - 1;
        }
        left += !(rand() % 2) * sign;
        sleep_ms(distance < 99 ? 50 - distance / 3 : 16);
        if (!(rand() % 5))
        {
            if (width < -25 * gain * !(rand() % (width - 15)) || 25 < width * gain && !(rand() % (35 - width)))
            {
                gain = -gain;
            }
            left -= gain * (!(rand() % (2)) * left || columns < left + width + gain);
            width += gain;
        }
        boundary = boundaries[distance % 11];
    }
    printf("\n%g meters!", distance * .1 - 1.1);
    while (get_input() != KEY_RETURN)
        sleep_ms(10);
    goto _;
}
