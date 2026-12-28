/* An app leaves the screen while the films' thread has work for the graphics card: phone.c must hold the system up
 * until that is done, and let no more begin until the app is back. */
#include <pthread.h>
#include <stdio.h>
#include "../../host/phone/phone.h"

void hostc_stand(int on) { (void)on; }
void hostc_handle(void *w) { (void)w; }
void hostc_visible(int on) { (void)on; }
void hostc_focus(int on) { (void)on; }
void hostc_key(int vk, int scan, int down) { (void)vk; (void)scan; (void)down; }
uint64_t hostc_stood_ns(void) { return 0; }
int  hostc_env_on(const char *name) { (void)name; return 0; }

static _Atomic int working, away, wrong, pieces, over;
static void *films(void *arg)
{
    while (host_gpu_take()) {
        working = 1;
        wrong += away;
        host_sleep_ms(3);
        wrong += away;
        working = 0;
        pieces++;
        host_gpu_give();
    }
    over = 1;
    return arg;
}

int main(void)
{
    int there, held = 0;
    phone_init();
    phone_window_come(&there);
    pthread_t t;
    pthread_create(&t, NULL, films, NULL);
    for (int i = 0; i < 200; i++) {
        host_sleep_ms(4 + i % 5);
        held += phone_window_go(1000);
        away = 1;
        wrong += working;
        int before = pieces;
        host_sleep_ms(2);
        wrong += pieces != before;
        away = 0;
        phone_window_come(&there);
    }
    phone_window_go(1000);
    phone_end();
    pthread_join(t, NULL);
    printf("away: %d of 200 times let go, %d pieces of work, %d while away, ended %d\n", held, pieces, wrong, over);
    return held != 200 || wrong || pieces < 200 || !over;
}
