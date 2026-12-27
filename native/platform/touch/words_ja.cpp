/* words_ja.cpp: words.cpp for the Japanese texts. Those name a button in brackets, by its name in the game's menu
 * (tools/japanese_fields.py); the bracket gets the name of the control on the glass instead. */
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "language.h"
#include "touch.h"

typedef unsigned char u8;

/* Blanks, line ends and colours do not count in `from`; a star is all the rest of the text. */
static const struct rule { short first, last; const char *from, *to; } rules[] = {
    /* the way to the reactor, and the beginners' hall */
    { 1, 148, "【キャンセル】ボタンを押しながら【方向キー】を押せば", "スティックを大きくたおせば\n" },
    { 103, 103, "【決定】右の敵", "【右】\n右の敵" },
    { 103, 103, "【きりかえ】左の敵", "【左】\n左の敵" },
    { 103, 103, "【メニュー】メニュー【キャンセル】パーティ編成スタートボタンゲーム開始", "パーティを編成してから\nゲームを開始してください" },
    { 119, 125, "【決定ボタン】", "【のぼる】" },
    { 149, 149, "基本的なボタン操作方法", "基本的な操作方法" },
    { 149, 149, "【方向キー】【ボタン】*", "スティック:歩く、大きくたおすと走る\n【はなす】【しらべる】【のぼる】:話す/決定\n【メニュー】:メニュー" },
    { 149, 149, "【まえのページ】/【つぎのページ】:チョコッとまがる", "やりたいことのボタンを押す" },
    { 149, 149, "「【ヘルプ】を", "「【でぐち】を" },
    { 149, 149, "もう一度【ヘルプ】", "もう一度【でぐち】" },
    { 149, 149, "ときには【ヘルプ】", "ときには【でぐち】" },
    { 149, 378, "【方向キーの左】を押すと可能", "【チェンジ】を押すと可能" },
    { 149, 378, "【方向キーの右】を押すと", "【ぼうぎょ】を押すと" },
    { 149, 378, "【まえのページ】と【つぎのページ】を押し", "【にげる】を押し" },
    { 149, 378, "【メニュー】で次の", "【つぎへ】で次の" },
    { 378, 378, "【まえのページ】/【つぎのページ】で", "【ひとり】/【ぜんたい】で" },
    { 239, 239, "【決定】で", "【あいず】で" },
    { 268, 268, "【きりかえ】で他のメンバーのマテリアをはずす", "他のメンバーから【マテリアをはずす】" },
    /* the pianos */
    { 287, 298, "【キャンセル】ド*", "キーをさわってひいてください。\n\n下は1音ずつ、上は和音です。\n\n何本の指でも同時にひけます。" },
    /* the levers of the coal train */
    { 728, 728, "【方向キー上】【メニュー】", "　　(上)　　　　　　　(上)" },
    { 730, 730, "上【方向キー上】【メニュー】下【方向キー下】【キャンセル】", "　　(上)　　　　　　　　(上)\n　　(下)　　　　　　　　(下)" },
    /* the map of the world explained */
    { 335, 335, "コントローラの【カメラ】", "【してん】" },
    { 335, 335, "【まえのページ】や【つぎのページ】を押してやれば、", "画面を横になぞってやれば、\n" },
    { 335, 335, "【スタートボタン】", "【ちず】" },
    { 335, 335, "ボタン操作について", "乗り降りについて" },
    { 335, 335, "【決定ボタン】", "【のる】" },
    { 335, 335, "【キャンセルボタン】", "【おりる】" },
    /* Fort Condor */
    { 356, 356, "カーソルを動かしてバツ印がでないところで【決定】", "バツ印がでないところをさわって\n【やとう】" },
    { 356, 356, "すべて配置したならば、【キャンセル】で終了", "すべて配置したら、【せんとうかいし】で終了" },
    { 356, 356, "【ヘルプ】でわかるからわからなくなったら、押すといい", "兵をさわればわかる" },
    { 356, 356, "【決定】を押せば", "【しじする】を押せば" },
    { 356, 356, "【キャンセル】を押せば", "【つづける】を押せば" },
    /* Junon */
    { 402, 402, "【メニュー】…頭【きりかえ】…右手【決定】…左手【キャンセル】…足", "　　　　頭\n右手　　　　　　左手\n　　　　　　足" },
    { 406, 406, "ボタン配置", "操作方法" },
    { 406, 406, "LRボタン/スタートボタン", "そのほかの操作" },
    { 406, 406, "【きりかえ】", "【ぎょらい】" },
    { 406, 406, "【つぎのページ】", "【かいず】" },
    { 406, 406, "【まえのページ】", "【うかぶ】" },
    { 406, 406, "【カメラ】", "【もぐる】" },
    { 406, 406, "【ターゲット】", "【してん】" },
    { 406, 406, "スタートボタン:キー操作ヘルプ", "【ストップ】:操作ヘルプ" },
    { 406, 406, "【メニュー】", "【かそく】" },
    { 406, 406, "【キャンセル】", "【げんそく】" },
    { 416, 416, "【決定】", "【ビンタ】" },
    { 434, 434, "【きりかえ】1回目呼吸ゲージ", "【いきをする】1回目　ゲージ" },
    { 434, 434, "【きりかえ】2回目呼吸ゲージ", "【いきをする】2回目　ゲージ" },
    /* Corel, and the Gold Saucer */
    { 462, 462, "【決定連打】", "【ジャンプ】連打" },
    { 462, 462, "【決定】でジャンプ", "【ジャンプ】" },
    { 462, 462, "【決定】", "【ジャンプ】" },
    { 487, 487, "撃つのは【決定】よ", "撃つときは、ねらってさわるのよ" },
    { 507, 507, "【メニュー】で上段", "【上だん】で上段" },
    { 507, 507, "【きりかえ】で中段", "【中だん】で中段" },
    { 507, 507, "【キャンセル】で下段", "【下だん】で下段" },
    { 507, 507, "【きりかえ】で左攻撃", "【左】で左攻撃" },
    { 507, 507, "【決定】で右攻撃", "【右】で右攻撃" },
    { 507, 507, "【きりかえ】で減速", "【ブレーキ】で減速" },
    { 507, 507, "【キャンセル】でジャンプ", "【ジャンプ】でジャンプ" },
    { 507, 507, "【つぎのページ】+", "【エッジ】+" },
    { 507, 507, "【メニュー】で前進", "【かそく】で前進" },
    { 507, 507, "【キャンセル】で後退", "【げんそく】で後退" },
    { 507, 507, "【きりかえ】でギョライ", "【ぎょらい】でギョライ" },
    { 508, 508, "【決定】", "【クポのみ】" },
    { 508, 508, "PUSH【スタート】", "【つづける】" },
    { 511, 511, "方向キーの上下左右でパネル上のカーソルを動かし【決定】で決定します", "パネル上の番号を\nさわって決定します" },
    { 511, 511, "【決定】を押せば取消", "さわれば\n取消" },
    { 511, 511, "【まえのページ】【つぎのページ】のボタンで", "【まえへ】【つぎへ】で" },
    { 511, 511, "【スタート】でレース", "【レースかいし】でレース" },
    { 511, 513, "【ヘルプ】で", "【オート】で" },
    { 511, 513, "【きりかえ】で", "【かそく】で" },
    { 511, 513, "【キャンセル】で", "【げんそく】で" },
    { 511, 513, "【決定】でムチ", "【ダッシュ】でムチ" },
    { 511, 513, "【スタート】を", "【レースをおわる】を" },
    /* Rocket Town, the Temple */
    { 561, 561, "【メニュー】メニューを開く【決定】パーティを編成する【キャンセル】ゲームを続ける", "メニューを開く、\nパーティを編成する、\nゲームを続ける" },
    { 607, 607, "【メニュー】:番人", "【チェンジ】:番人" },
    { 607, 607, "【決定】:ストップ!", "【まわす】:ストップ" },
    { 610, 610, "【決定】で下の段へジャンプ", "下の段へ【ジャンプ】" },
    /* the snow */
    { 654, 654, "【きりかえ】", "【ブレーキ】" },
    { 654, 654, "【キャンセル】", "【ジャンプ】" },
    { 654, 654, "【方向キーの左+つぎのページ】", "【スティックの左+エッジ】" },
    { 654, 654, "【方向キーの右+つぎのページ】", "【スティックの右+エッジ】" },
    { 658, 683, "【きりかえ】", "【ちず】" },
    { 687, 688, "【決定ボタン】", "【のぼる】" },
    { 687, 688, "【きりかえ】連打", "【あたためる】　　連打" },
    /* the world map: its place is none of the fields */
    { 1, 85, "【決定】で目印", "【めじるし】で目印" },
    { 1, 73, "【決定ボタン】乗る", "【のる】　　　　　　乗る" },
    { 1, 73, "/前進", "" },
    { 1, 73, "【キャンセルボタン】降りる", "【おりる】　　　　　降りる" },
    /* what is left */
    { 1, 999, "方向キー", "スティック" },
};
static const struct { const char *text; unsigned bit; } buttons[] = {
    { "【決定】", ACT_OK }, { "【決定ボタン】", ACT_OK }, { "【キャンセル】", ACT_CANCEL }, { "【キャンセルボタン】", ACT_CANCEL },
    { "【メニュー】", ACT_MENU }, { "【メニューボタン】", ACT_MENU }, { "【きりかえ】", ACT_SWITCH }, { "【スタート】", ACT_START },
    { "【スタートボタン】", ACT_START }, { "【まえのページ】", ACT_PAGE_UP }, { "【つぎのページ】", ACT_PAGE_DOWN },
};

enum { LINE = 0xE7, PAGE = 0xE8, MORE = 0xFE, END = 0xFF, BLANK = 0x3F, EVEN = 0xE9, PLAIN = 0xD9, MOST = 3000 };

/* how many bytes the letter or the code there has */
static int length(const u8 *p)
{
    return *p < 0xFA || *p == END ? 1 : *p == MORE && p[1] == 0xDD ? 4 : *p == MORE && p[1] == 0xE2 ? 6 : 2;
}
static int is_colour(const u8 *p) { return p[0] == MORE && p[1] >= 0xD2 && p[1] <= 0xD9; }
static int is_nothing(const u8 *p) { return *p == LINE || *p == BLANK || is_colour(p) || (*p == MORE && p[1] == EVEN); }

/* where `what` that starts at `in` ends, or 0 */
static const u8 *match(const u8 *in, const char *what)
{
    u8 letters[400];
    const u8 *w = letters;
    size_t n = strlen(what);
    int rest = n && what[n - 1] == '*';
    char plain[600];
    memcpy(plain, what, n - (size_t)rest);
    plain[n - (size_t)rest] = 0;
    language_letters(plain, letters, sizeof letters);
    while (*w != END) {
        int k = length(w);
        while (w != letters && *in != END && is_nothing(in))
            in += length(in);
        if (*in == END || length(in) != k || memcmp(in, w, (size_t)k))
            return 0;
        in += k;
        w += k;
    }
    while (rest && *in != END)
        in += length(in);
    return in;
}

static u8 *put_colour(u8 *o, u8 *now, u8 colour)
{
    if (*now != colour) {
        *now = colour;
        *o++ = MORE;
        *o++ = colour;
    }
    return o;
}

/* `text` behind a text in the colour `now`: the names in brackets in the colour `name`,
 * the rest behind them as what follows. */
static u8 *write(u8 *o, const char *text, int under, u8 *now, u8 name, u8 after)
{
    char part[300];
    u8 rest = strstr(text, "【") ? *now : after;    /* what stands before the first name */
    while (*text) {
        size_t n;
        int is_name = !strncmp(text, "【", strlen("【"));
        const char *end = is_name ? strstr(text, "】") : 0;
        if (*text == '\n') {
            *o++ = LINE;
            if (under)
                *o++ = BLANK;
            text++;
            continue;
        }
        if (end)
            n = (size_t)(end - text) + strlen("】");
        else
            for (n = 1; text[n] && text[n] != '\n' && strncmp(text + n, "【", strlen("【")); n++)
                ;
        memcpy(part, text, n);
        part[n] = 0;
        o = put_colour(o, now, end ? name : rest);
        o += language_letters(part, o, 300);
        text += n;
        if (end)
            rest = after;
    }
    return put_colour(o, now, after);
}

int touch_reword_japanese(const u8 *in, u8 *out, int field)
{
    const u8 *p = in, *q;
    u8 *o = out, colour = PLAIN;
    int changed = 0;
    while (*p != END) {
        const char *to = 0;
        char name[100];
        if (p - in > MOST || o - out > 4096 - 700)
            return 0;
        if (is_nothing(p)) {
            if (is_colour(p))
                colour = p[1];
        } else {
            for (auto &r : rules)
                if (field >= r.first && field <= r.last && (q = match(p, r.from)) != 0) {
                    to = r.to;
                    break;
                }
            if (!to)
                for (auto &b : buttons) {
                    const char *w = touch_name(b.bit, field);
                    if (w && (q = match(p, b.text)) != 0) {
                        snprintf(name, sizeof name, "【%s】", language_say(w));
                        to = name;
                        break;
                    }
                }
        }
        if (to) {
            int under, open = 0;
            u8 last = colour, named = colour, bracket[8];
            const u8 *line;
            for (line = p; *line != END && *line != LINE && *line != PAGE; line += length(line))
                ;
            under = *line == LINE && line[1] == BLANK;
            language_letters("【", bracket, sizeof bracket);
            for (; p < q; p += length(p))
                if (is_colour(p))
                    last = p[1];
                else if (!open && !memcmp(p, bracket, (size_t)length(p))) {
                    named = last;
                    open = 1;
                }
            o = write(o, to, under, &colour, named, last);
            changed = 1;
            continue;
        }
        for (int k = length(p); k; k--)
            *o++ = *p++;
    }
    *o = END;
    return changed;
}
