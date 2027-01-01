/* say.cpp: the words of the port's own menus and controls in Japanese (include/language.h). They are the port's own, in
 * the letters that the game has. */
#include <string.h>

#include "language.h"

static const char *const said[][2] = {
    /* the pause menu */
    { "Paused", "ポーズ" }, { "Game", "ゲーム" }, { "Leave", "やめる" }, { "Settings", "せってい" },
    { "Resume", "ゲームにもどる" }, { "Quick save", "クイックセーブ" }, { "Quick load", "クイックロード" },
    { "Quit to title", "タイトルへもどる" }, { "Quit game", "ゲームをおわる" }, { "Language", "ことば" },
    { "Cinematics", "ムービー" }, { "Backdrops", "はいけい" }, { "Original", "オリジナル" }, { "Restored", "しゅうふく" },
    { "Full screen", "フルスクリーン" }, { "Music volume", "おんがく" }, { "Sound volume", "こうかおん" },
    { "Controls", "そうさのせってい" }, { "On", "オン" }, { "Off", "オフ" }, { "Sure?", "いいですか?" },
    { "Walk with", "いどう" }, { "LEFT STICK", "ひだりスティック" }, { "RIGHT STICK", "みぎスティック" },
    { "Defaults", "さいしょにもどす" }, { "Yes", "はい" }, { "No", "いいえ" },
    { "Save over this quick save?", "このデータにうわがきしますか?" }, { "It will be erased.", "いまのデータはきえます。" },
    { "Load this quick save?", "このデータをロードしますか?" }, { "Anything not saved will be lost.", "セーブしていないものはきえます。" },
    { "Quick save done.", "クイックセーブしました。" }, { "The quick save could not be written.", "クイックセーブできませんでした。" },
    { "Another version of the game made this.", "ちがうバージョンのデータです。" }, { "It cannot be loaded here.", "ここではロードできません。" },
    { "The quick save could not be read.", "クイックセーブをよめませんでした。" },
    { "Place", "ばしょ" }, { "Time", "タイム" }, { "Gil", "ギル" },
    { "a button", "ボタン" }, { "a key or button", "キーかボタン" }, { "a key", "キー" },
    /* the buttons and the keys */
    { "OK", "けってい" }, { "Cancel", "キャンセル" }, { "Menu", "メニュー" }, { "Switch", "きりかえ" },
    { "Page up", "まえのページ" }, { "Page down", "つぎのページ" }, { "Camera", "カメラ" }, { "Target", "ターゲット" },
    { "Assist", "ヘルプ" }, { "Start", "スタート" }, { "Up", "上" }, { "Down", "下" }, { "Left", "左" }, { "Right", "右" },
    { "UP", "上" }, { "DOWN", "下" }, { "LEFT", "左" }, { "RIGHT", "右" }, { "SPACE", "スペース" }, { "LEFT SHIFT", "左SHIFT" },
    { "RIGHT SHIFT", "右SHIFT" }, { "LEFT CONTROL", "左CONTROL" }, { "RIGHT CONTROL", "右CONTROL" }, { "LEFT ALT", "左ALT" },
    { "RIGHT ALT", "右ALT" },
    /* the controls on the glass */
    { "Back", "もどる" }, { "Next", "つぎへ" }, { "Previous", "まえへ" }, { "Help", "ヘルプ" }, { "Status", "ステータス" },
    { "Change", "チェンジ" }, { "Defend", "ぼうぎょ" }, { "Flee", "にげる" }, { "One", "ひとり" }, { "All", "ぜんたい" },
    { "Targets", "ターゲット" }, { "Form Party", "パーティへんせい" }, { "Change Party", "パーティへんせい" }, { "Start Game", "ゲームスタート" },
    { "Squat", "しゃがむ" }, { "Get up", "たつ" }, { "Ready", "よし" }, { "Jump", "ジャンプ" }, { "Signal", "あいず" },
    { "Done", "おわる" }, { "Remove Materia", "マテリアをはずす" }, { "Head", "あたま" }, { "Right arm", "右て" }, { "Left arm", "左て" },
    { "Legs", "あし" }, { "Slap", "ビンタ" }, { "Whistle", "ふえ" }, { "Breathe", "いきをする" }, { "Go", "それ" },
    { "Low attack", "下だん" }, { "Mid attack", "中だん" }, { "Hi attack", "上だん" }, { "Continue", "つづける" }, { "Push", "おす" },
    { "Spin", "まわす" }, { "Proceed", "すすむ" }, { "Release", "はなす" }, { "Give up", "あきらめる" }, { "Map", "ちず" },
    { "Close", "とじる" }, { "Warm up", "あたためる" }, { "Left lever down", "左レバー下" }, { "Left lever up", "左レバー上" },
    { "Right lever down", "右レバー下" }, { "Right lever up", "右レバー上" }, { "Climb", "のぼる" }, { "Here", "ここだ" },
    { "End", "おわる" }, { "Kupo nut", "クポのみ" }, { "Do", "ド" }, { "Re", "レ" }, { "Mi", "ミ" }, { "Fa", "ファ" }, { "So", "ソ" },
    { "La", "ラ" }, { "Ti", "シ" }, { "Do ", "ド" }, { "Do Mi So", "ドミソ" }, { "Do Fa La", "ドファラ" }, { "Re So Ti", "レソシ" },
    { "Mi So Do", "ミソド" }, { "Read", "よむ" }, { "Open", "あける" }, { "Look", "しらべる" }, { "Talk", "はなす" }, { "Exits", "でぐち" },
    { "Start race", "レースかいし" }, { "Result", "けっか" }, { "End race", "レースをおわる" }, { "Take the reins", "マニュアル" },
    { "Let it run", "オート" }, { "Sprint", "ダッシュ" }, { "Slower", "げんそく" }, { "Faster", "かそく" }, { "Recover", "かいふく" },
    { "Hard turn", "エッジ" }, { "Brake", "ブレーキ" }, { "Push off", "すべりだす" }, { "Skip", "スキップ" }, { "Options", "オプション" },
    { "Go on", "つづける" }, { "Hire", "やとう" }, { "Carry on", "つづける" }, { "Give orders", "しじする" }, { "Watch", "みる" },
    { "Start battle", "せんとうかいし" }, { "Halt", "ていし" }, { "Torpedo", "ぎょらい" }, { "Dive", "もぐる" }, { "Rise", "うかぶ" },
    { "View", "してん" }, { "Chart", "かいず" }, { "Stop", "ストップ" }, { "Take off", "はずす" }, { "Materia", "マテリア" },
    { "More", "つぎ" }, { "Equip", "そうび" }, { "Keyboard", "キーボード" }, { "Buy", "かう" }, { "Sell", "うる" }, { "Fly", "とぶ" },
    { "Slide", "よこいどう" }, { "Land", "おりる" }, { "Forward", "ぜんしん" }, { "Surface", "うかぶ" }, { "Get off", "おりる" },
    { "Set marker", "めじるし" }, { "Get on", "のる" }, { "Go inside", "なかへ" },
    /* the game's screens */
    { "Equip effect", "そうびこうか" }, { "MP needed", "消費MP" }
};

extern "C" const char *language_say(const char *english)
{
    for (auto &s : said)
        if (!strcmp(s[0], english))
            return s[1];
    return 0;
}
