/* bindings.h: which key and which button does what. This table is the truth: the game's own table
 * (src/main/pad.cpp) and its Config screen show it and change it (os/input.cpp), and it is kept in ff7.cfg. */
#ifndef FF7_BINDINGS_H
#define FF7_BINDINGS_H
#ifdef __cplusplus
extern "C" {
#endif

/* the fourteen the player can set, in the order of the game's own screen for them */
enum { BIND_OK, BIND_CANCEL, BIND_MENU, BIND_SWITCH, BIND_PAGE_UP, BIND_PAGE_DOWN, BIND_CAMERA, BIND_TARGET,
       BIND_ASSIST, BIND_START, BIND_UP, BIND_DOWN, BIND_LEFT, BIND_RIGHT, BINDS };

/* Keys are DirectInput's numbers, as in the game's table. So are buttons, by the game's numbers for them:
 * 227 to 230 the cross (up, down, left, right), 235 to 244 its ten buttons, and 245 one more */
enum { DEV_KEYS, DEV_PAD, DEVS };
enum { PAD_FIRST = 227, PAD_LAST = 245 };

void bind_load(void);                            /* from ff7.cfg; what makes no sense is left out */
int  bind_of(int dev, int what);                 /* the key or button in force */
unsigned bind_action(int what);                  /* actions.h's bit */
const char *bind_name(int what);                 /* "Page up" */
/* the key or button is for this now; what had it takes the old one. 0: it cannot be bound */
int  bind_take(int dev, int what, int code);
void bind_defaults(void);                        /* back to what holds for everyone; the player's own are kept */
int  bind_own(void);                             /* 1: the player's own are in force, 0: the defaults */
void bind_use_own(int own);                      /* the game's Config: Normal or Customize */
int  bind_key_free(int key);                     /* 1: this key has no use among the bindings */
int  bind_stick(void);                           /* 0: the left stick walks, 1: the right one */
void bind_set_stick(int right);

int  bind_host_bit(int code);                    /* host.h's bit for a button's number, or -1 */
int  bind_code_of_bit(int bit);                  /* and back; 0 for the menu button, which is not bound */
/* the name as it is printed on the controller, or the key's, in capitals as the game has them */
const char *bind_key_name(int key);
const char *bind_pad_name(int code, int kind);
const char *bind_menu_button(int kind);

#ifdef __cplusplus
}
#endif
#endif
