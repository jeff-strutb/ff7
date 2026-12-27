/* typing.cpp: a name typed on a keyboard (include/typing.h).
 *
 * The original goes by the place of a key on an American keyboard. Here it is the character the system makes of it, so
 * every layout types what is on its keys, and a letter that is not on the screen's table can be typed if the font
 * has it. In Japanese the kana are typed as they sound: "kya" are two, "tte" a small tsu and another, "nn" is one and
 * "xa" a small one, in hiragana or katakana by the page that is shown; on the page of Latin letters they stay letters.
 * A keyboard that gives kana is taken at its word. */
#include <stdio.h>
#include <string.h>

#include "game.h"
#include "kept.h"
#include "language.h"
#include "typing.h"

enum { MOST = 32, END = 0xFF, PAGE_LATIN = 2, TICK = 1, TAKEN = 4 };
static int s_waits[MOST], s_count;               /* typed and not yet looked at */
static KEPT char s_sound[4];                     /* the consonants that wait for their vowel */
static KEPT int s_hand[4];                       /* where the hand was when a letter was last typed */

/* ---- as it sounds ---------------------------------------------------------------------------------------------- */
static const struct { const char *sound, *kana; } kana[] = {
    { "a", "あ" }, { "i", "い" }, { "u", "う" }, { "e", "え" }, { "o", "お" }, { "wu", "う" }, { "ye", "いぇ" },
    { "ka", "か" }, { "ki", "き" }, { "ku", "く" }, { "ke", "け" }, { "ko", "こ" }, { "ca", "か" }, { "cu", "く" }, { "co", "こ" },
    { "ci", "し" }, { "ce", "せ" }, { "qa", "くぁ" }, { "qi", "くぃ" }, { "qu", "く" }, { "qe", "くぇ" }, { "qo", "くぉ" },
    { "ga", "が" }, { "gi", "ぎ" }, { "gu", "ぐ" }, { "ge", "げ" }, { "go", "ご" },
    { "sa", "さ" }, { "si", "し" }, { "shi", "し" }, { "su", "す" }, { "se", "せ" }, { "so", "そ" },
    { "za", "ざ" }, { "zi", "じ" }, { "ji", "じ" }, { "zu", "ず" }, { "ze", "ぜ" }, { "zo", "ぞ" },
    { "ta", "た" }, { "ti", "ち" }, { "chi", "ち" }, { "tu", "つ" }, { "tsu", "つ" }, { "te", "て" }, { "to", "と" },
    { "da", "だ" }, { "di", "ぢ" }, { "du", "づ" }, { "de", "で" }, { "do", "ど" },
    { "na", "な" }, { "ni", "に" }, { "nu", "ぬ" }, { "ne", "ね" }, { "no", "の" },
    { "ha", "は" }, { "hi", "ひ" }, { "hu", "ふ" }, { "fu", "ふ" }, { "he", "へ" }, { "ho", "ほ" },
    { "ba", "ば" }, { "bi", "び" }, { "bu", "ぶ" }, { "be", "べ" }, { "bo", "ぼ" },
    { "pa", "ぱ" }, { "pi", "ぴ" }, { "pu", "ぷ" }, { "pe", "ぺ" }, { "po", "ぽ" },
    { "ma", "ま" }, { "mi", "み" }, { "mu", "む" }, { "me", "め" }, { "mo", "も" },
    { "ya", "や" }, { "yi", "い" }, { "yu", "ゆ" }, { "yo", "よ" },
    { "ra", "ら" }, { "ri", "り" }, { "ru", "る" }, { "re", "れ" }, { "ro", "ろ" },
    { "la", "ら" }, { "li", "り" }, { "lu", "る" }, { "le", "れ" }, { "lo", "ろ" },
    { "wa", "わ" }, { "wi", "うぃ" }, { "we", "うぇ" }, { "wo", "を" },
    { "xa", "ぁ" }, { "xi", "ぃ" }, { "xu", "ぅ" }, { "xe", "ぇ" }, { "xo", "ぉ" }, { "xya", "ゃ" }, { "xyu", "ゅ" }, { "xyo", "ょ" },
    { "xtu", "っ" }, { "xtsu", "っ" },
    { "tsa", "つぁ" }, { "tsi", "つぃ" }, { "tse", "つぇ" }, { "tso", "つぉ" },
    { "fa", "ふぁ" }, { "fi", "ふぃ" }, { "fe", "ふぇ" }, { "fo", "ふぉ" },
    { "va", "ヴぁ" }, { "vi", "ヴぃ" }, { "vu", "ヴ" }, { "ve", "ヴぇ" }, { "vo", "ヴぉ" },
    { "ja", "じゃ" }, { "ju", "じゅ" }, { "je", "じぇ" }, { "jo", "じょ" },
    { "sha", "しゃ" }, { "shu", "しゅ" }, { "she", "しぇ" }, { "sho", "しょ" }, { "cha", "ちゃ" }, { "chu", "ちゅ" }, { "che", "ちぇ" },
    { "cho", "ちょ" }, { "tha", "てゃ" }, { "thi", "てぃ" }, { "thu", "てゅ" }, { "the", "てぇ" }, { "tho", "てょ" },
    { "dha", "でゃ" }, { "dhi", "でぃ" }, { "dhu", "でゅ" }, { "dhe", "でぇ" }, { "dho", "でょ" },
};
/* those with a y in between: the kana of the row with i, and a small one */
static const struct { char consonant; const char *kana; } with_y[] = {
    { 'k', "き" }, { 'c', "ち" }, { 'g', "ぎ" }, { 's', "し" }, { 'z', "じ" }, { 'j', "じ" }, { 't', "ち" }, { 'd', "ぢ" }, { 'n', "に" },
    { 'h', "ひ" }, { 'f', "ふ" }, { 'b', "び" }, { 'p', "ぴ" }, { 'm', "み" }, { 'r', "り" }, { 'l', "り" }, { 'v', "ヴ" },
};

/* ---- into the name ---------------------------------------------------------------------------------------------- */
static void hand(int *at)
{
    at[0] = nameCursorNumber;
    at[1] = nameCursors[0].column;
    at[2] = nameCursors[0].row;
    at[3] = nameCursors[1].row;
}

/* the letter goes into the name, and the hand to it when it is on the page */
static void letter(int code)
{
    int rows = !language_japanese ? 7 : letterPage == PAGE_LATIN ? NAME_LATIN_JA : NAME_ROWS_JA;
    AddNameLetter((u8)code);
    if (code == language_space())
        return;
    for (int i = 0; i < rows * 10; i++)
        if ((u8)GetPageLetter(letterPage, i % 10, i / 10) == code) {
            nameCursors[0].column = i % 10;
            nameCursors[0].row = i / 10;
            return;
        }
}

static int utf8(int ch, char *to)
{
    int n = 0;
    if (ch >= 0x800)
        to[n++] = (char)(0xE0 | ch >> 12), to[n++] = (char)(0x80 | (ch >> 6 & 63));
    else if (ch >= 0x80)
        to[n++] = (char)(0xC0 | ch >> 6);
    to[n++] = (char)(ch < 0x80 ? ch : 0x80 | (ch & 63));
    to[n] = 0;
    return n;
}

/* one of the Japanese font's; 0: a name can not have it (a kanji takes two places) */
static int japanese(int ch)
{
    char text[4];
    uint8_t code[8];
    utf8(ch, text);
    if (language_letters(text, code, sizeof code) != 1)
        return 0;
    letter(code[0]);
    return 1;
}

static int full(void) { return typedNameLength == NAME_LETTERS_JA - 1 && typedName[typedNameLength] != END; }

/* kana in UTF-8, as the page has them. One that has no room does not push out the one before it. */
static void write(const char *s)
{
    for (int first = 1; s[0]; s += 3, first = 0) {
        int ch = (s[0] & 15) << 12 | (s[1] & 63) << 6 | (s[2] & 63);
        if (!first && full())
            return;
        if (letterPage == 1 && ch >= 0x3041 && ch <= 0x3096)
            ch += 0x60;                          /* hiragana to katakana */
        japanese(ch);
    }
}

/* an n that no vowel follows is a kana itself */
static void end_sound(void)
{
    if (!strcmp(s_sound, "n"))
        write("ん");
    s_sound[0] = 0;
}

static int vowel_of(int ch)
{
    const char *at = ch ? strchr("aiueo", ch) : 0;
    return at ? (int)(at - "aiueo") : -1;
}

static int as_it_sounds(int ch)
{
    static const char *const small_y[] = { "ゃ", "ぃ", "ゅ", "ぇ", "ょ" };
    int vowel = vowel_of(ch), n = (int)strlen(s_sound);
    char all[6];
    if (vowel >= 0) {
        snprintf(all, sizeof all, "%s%c", s_sound, ch);
        s_sound[0] = 0;
        for (auto &k : kana)
            if (!strcmp(k.sound, all)) {
                write(k.kana);
                return 1;
            }
        if (n == 2 && all[1] == 'y')
            for (auto &y : with_y)
                if (y.consonant == all[0]) {
                    char two[8];
                    snprintf(two, sizeof two, "%s%s", y.kana, small_y[vowel]);
                    write(two);
                    return 1;
                }
        all[0] = (char)ch;                       /* no such sound: the vowel alone */
        all[1] = 0;
        for (auto &k : kana)
            if (!strcmp(k.sound, all))
                write(k.kana);
        return 1;
    }
    if (!strcmp(s_sound, "n") && ch == 'n') {
        end_sound();
        return 1;
    }
    if (!strcmp(s_sound, "n") && ch != 'y') {
        end_sound();
        n = 0;
    } else if (n == 1 && (s_sound[0] == ch || (s_sound[0] == 't' && ch == 'c'))) {
        write("っ");
        n = 0;
    } else if (n == 3)
        n = 0;
    s_sound[n] = (char)ch;
    s_sound[n + 1] = 0;
    return 1;
}

static int type_japanese(int ch)
{
    static const struct { int typed, kana; } signs[] = {
        { '-', 0x30FC }, { '~', 0x301C }, { '.', 0x3002 }, { ',', 0x3001 }, { '[', 0x3010 }, { ']', 0x3011 }, { 0xFF5E, 0x301C },
    };
    if (ch >= 0xFF01 && ch < 0xFF5E)
        ch -= 0xFEE0;                            /* the wide ones */
    if (ch == 0x3000)
        ch = ' ';
    if (letterPage != PAGE_LATIN) {
        int small = ch >= 'A' && ch <= 'Z' ? ch + 32 : ch;
        if (small >= 'a' && small <= 'z')
            return as_it_sounds(small);
        for (auto &s : signs)
            if (s.typed == ch) {
                ch = s.kana;
                break;
            }
    }
    end_sound();
    if (ch == ' ') {
        letter(language_space());
        return 1;
    }
    return japanese(ch);
}

static int type_english(int ch)
{
    u8 code[2];
    s8 plain[2] = { (s8)ch, 0 };
    if (ch < 127) {
        letter(ch - 32);
        return 1;
    }
    if (ch < 160 || ch > 255)
        return 0;
    EncodeMenuText(code, plain);
    if (!code[0] || code[0] >= 0xE0)
        return 0;
    letter(code[0]);
    return 1;
}

/* ---- the seam ----------------------------------------------------------------------------------------------------- */
void typing_character(int ch)
{
    if (nameScreenOpen == 1 && nameScreenState == 1 && s_count < MOST)
        s_waits[s_count++] = ch;
}

void typing_begin(void)
{
    s_count = 0;
    s_sound[0] = 0;
    hand(s_hand);
}

int typing_return_ends(void)
{
    int at[4];
    hand(at);
    return nameScreenOpen == 1 && nameScreenState == 1 && !memcmp(at, s_hand, sizeof at);
}

int typing_step(void)
{
    for (int i = 0; i < s_count; i++) {
        int ch = s_waits[i];
        if (ch == 13) {
            s_count = 0;
            if (language_japanese)
                end_sound();
            return 1;
        }
        if (ch == 8) {
            if (s_sound[0])
                s_sound[0] = 0;
            else
                DeleteNameLetter();
            PlaySoundEffect(TAKEN);
        } else if (ch == 9) {
            if (language_japanese) {
                end_sound();
                letterPage = (letterPage + 1) % 3;
                PlaySoundEffect(TICK);
            }
        } else if (ch >= 32 && ch != 127 && (language_japanese ? type_japanese(ch) : type_english(ch)))
            PlaySoundEffect(TICK);
        hand(s_hand);
    }
    s_count = 0;
    return 0;
}

const u8 *typing_waiting(void)
{
    static uint8_t letters[12];
    language_letters(language_japanese ? s_sound : "", letters, sizeof letters);
    return letters;
}
