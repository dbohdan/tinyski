#include <signal.h>    //  ski.3d2k.com
#include <stdint.h>    // By Frank Force
#include <stdio.h>     //  -+TINY SKI+-
#include <stdlib.h>    // Unoffical port
#include <sys/ioctl.h> // .O       O....
#include <termios.h>   // ..O  \^\  O...
#include <time.h>      // ...O       O..
#include <unistd.h>    // ....O       O.

#define KEY_NONE 0
#define KEY_RETURN 1
#define KEY_LEFT 2
#define KEY_RIGHT 4
#define KEY_HOLD_TIME 100

struct termios old_attr;
uint8_t pressed_key = KEY_NONE;
uint64_t last_updated = 0;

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
void update_input()
{
    int bytes = 0;

    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);

    uint8_t prev_pressed_key = pressed_key;
    uint64_t millis = ts.tv_sec * 1000 + ts.tv_nsec / 1000000;

    if (millis - last_updated >= KEY_HOLD_TIME)
    {
        pressed_key = KEY_NONE;
        last_updated = millis;
    }

    if (ioctl(STDIN_FILENO, FIONREAD, &bytes) > -1 && bytes > 0)
    {
        uint8_t k = 0, pk = 0, ppk = 0;

        for (int i = 0; i < bytes; i++)
        {
            ppk = pk;
            pk = k;

            if (read(STDIN_FILENO, &k, 1) <= 0)
                return;

            if (ppk == '\033' && (pk == '[' || pk == 'O'))
            {
                if (k == 'C')
                    pressed_key = KEY_RIGHT;
                if (k == 'D')
                    pressed_key = KEY_LEFT;
            }

            if (k == 'a' || k == 'h')
                pressed_key = KEY_LEFT;
            if (k == 'd' || k == 'l')
                pressed_key = KEY_RIGHT;
            if (k == '\n' || k == '\r')
                pressed_key = KEY_RETURN;
        }
    }

    if (pressed_key != prev_pressed_key)
    {
        last_updated = millis;
    }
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

void border(int _)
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
    new_attr.c_cc[VMIN] = 0;
    new_attr.c_cc[VTIME] = 0;
    tcsetattr(STDIN_FILENO, TCSANOW, &new_attr);
    setvbuf(stdout, NULL, _IONBF, 0);

    // Hide the cursor.
    printf("\033[?25l");

    int16_t columns, left, width, distance, sign, x, gain;
    int16_t boundaries[11][2], *boundary;

_:
    columns = 72;
    left = 1;
    width = 70;
    distance = 1;
    sign = 0;
    x = 32;
    gain = -1;
    boundary = *boundaries;

    while (distance--)
        printf("\n");
    srand((int)time(0));

    while (++distance < 12 || boundary[1] >= x && boundary[0] < x)
    {
        border(left);
        printf("O");
        for (int16_t j = width; j--;)
            printf("%c", distance % 100 ? ' ' : '-');
        printf("O");
        border(columns - left - width);
        if (distance % 10 == 0)
            printf(" %i", distance / 10);

        cursor_save();
        cursor_absx_rely(x - 1, 11);
        printf(". .");
        cursor_restore();
        printf("\n");

        update_input();
        int16_t dx = 0;
        if (pressed_key == KEY_LEFT)
        {
            dx = -1;
        }
        else if (pressed_key == KEY_RIGHT)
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
    while (update_input(), pressed_key != KEY_RETURN)
        sleep_ms(10);

    goto _;
}
