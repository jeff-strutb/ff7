#include "game.h"

/* WHAT IT DOES: Fills the table with the character code of each letter of the menu font.
 * HOW: The first 96 letters follow ASCII from the space on. The other 129 stand in the order of
 *      the Macintosh character set and get the code Windows uses for the same letter; letters
 *      that are not in it get a space. A with a circumflex gets the code of A with a ring.
 * Entry: nothing.
 * Exit: nothing; the table is filled. */
/* @implements 0x006F3E60 ff7 FillLetterCodes */
void FillLetterCodes(void)
{
    int letter;

    for (letter = 0; letter < 96; letter++) {
        letterCodes[letter] = letter + 32;
    }
    letterCodeUpperADiaeresis = 196;
    letterCodeUpperARingAbove = 197;
    letterCodeUpperCCedilla = 199;
    letterCodeUpperEAcute = 201;
    letterCodeUpperNTilde = 209;
    letterCodeUpperODiaeresis = 214;
    letterCodeUpperUDiaeresis = 220;
    letterCodeLowerAAcute = 225;
    letterCodeLowerAGrave = 224;
    letterCodeLowerACircumflex = 226;
    letterCodeLowerADiaeresis = 228;
    letterCodeLowerATilde = 227;
    letterCodeLowerARingAbove = 229;
    letterCodeLowerCCedilla = 231;
    letterCodeLowerEAcute = 233;
    letterCodeLowerEGrave = 232;
    letterCodeLowerECircumflex = 234;
    letterCodeLowerEDiaeresis = 235;
    letterCodeLowerIAcute = 237;
    letterCodeLowerIGrave = 236;
    letterCodeLowerICircumflex = 238;
    letterCodeLowerIDiaeresis = 239;
    letterCodeLowerNTilde = 241;
    letterCodeLowerOAcute = 243;
    letterCodeLowerOGrave = 242;
    letterCodeLowerOCircumflex = 244;
    letterCodeLowerODiaeresis = 246;
    letterCodeLowerOTilde = 245;
    letterCodeLowerUAcute = 250;
    letterCodeLowerUGrave = 249;
    letterCodeLowerUCircumflex = 251;
    letterCodeLowerUDiaeresis = 252;
    letterCodeDagger = 32;
    letterCodeDegree = 176;
    letterCodeCent = 162;
    letterCodePound = 163;
    letterCodeSection = 32;
    letterCodeBullet = 32;
    letterCodePilcrow = 32;
    letterCodeLowerSharpS = 223;
    letterCodeRegistered = 32;
    letterCodeCopyright = 32;
    letterCodeTrade = 32;
    letterCodeAcuteAccent = 180;
    letterCodeDiaeresis = 168;
    letterCodeNotEqualTo = 32;
    letterCodeUpperAe = 198;
    letterCodeUpperOStroke = 216;
    letterCodeInfinity = 32;
    letterCodePlusMinus = 177;
    letterCodeLessThanOrEqualTo = 32;
    letterCodeGreaterThanOrEqualTo = 32;
    letterCodeYen = 165;
    letterCodeMicro = 181;
    letterCodePartialDifferential = 32;
    letterCodeSummation = 32;
    letterCodeProduct = 32;
    letterCodeLowerPi = 32;
    letterCodeIntegral = 32;
    letterCodeFeminineOrdinalIndicator = 170;
    letterCodeMasculineOrdinalIndicator = 186;
    letterCodeUpperOmega = 32;
    letterCodeLowerAe = 230;
    letterCodeLowerOStroke = 248;
    letterCodeInvertedQuestion = 191;
    letterCodeInvertedExclamation = 161;
    letterCodeNot = 172;
    letterCodeSquareRoot = 32;
    letterCodeLowerFHook = 131;
    letterCodeAlmostEqualTo = 32;
    letterCodeIncrement = 32;
    letterCodeLeftPointingDoubleAngleQuotation = 171;
    letterCodeRightPointingDoubleAngleQuotation = 187;
    letterCodeHorizontalEllipsis = 133;
    letterCodeNoBreakSpace = 32;
    letterCodeUpperAGrave = 192;
    letterCodeUpperATilde = 195;
    letterCodeUpperOTilde = 213;
    letterCodeUpperLigatureOe = 140;
    letterCodeLowerLigatureOe = 156;
    letterCodeEnDash = 150;
    letterCodeEmDash = 151;
    letterCodeLeftDoubleQuotation = 147;
    letterCodeRightDoubleQuotation = 148;
    letterCodeLeftSingleQuotation = 145;
    letterCodeRightSingleQuotation = 146;
    letterCodeDivision = 247;
    letterCodeLozenge = 32;
    letterCodeLowerYDiaeresis = 255;
    letterCodeUpperYDiaeresis = 159;
    letterCodeFractionSlash = 32;
    letterCodeCurrency = 32;
    letterCodeSingleLeftPointingAngleQuotation = 139;
    letterCodeSingleRightPointingAngleQuotation = 155;
    letterCodeLowerLigatureFi = 32;
    letterCodeLowerLigatureFl = 32;
    letterCodeDoubleDagger = 32;
    letterCodeMiddleDot = 149;
    letterCodeSingleLow9Quotation = 130;
    letterCodeDoubleLow9Quotation = 132;
    letterCodePerMille = 137;
    letterCodeUpperACircumflex = 197;
    letterCodeUpperECircumflex = 202;
    letterCodeUpperAAcute = 193;
    letterCodeUpperEDiaeresis = 203;
    letterCodeUpperEGrave = 200;
    letterCodeUpperIAcute = 205;
    letterCodeUpperICircumflex = 206;
    letterCodeUpperIDiaeresis = 207;
    letterCodeUpperIGrave = 204;
    letterCodeUpperOAcute = 211;
    letterCodeUpperOCircumflex = 212;
    letterCodeApple = 32;
    letterCodeUpperOGrave = 210;
    letterCodeUpperUAcute = 218;
    letterCodeUpperUCircumflex = 219;
    letterCodeUpperUGrave = 217;
    letterCodeLowerDotlessI = 32;
    letterCodeModifierCircumflexAccent = 136;
    letterCodeTilde = 152;
    letterCodeMacron = 32;
    letterCodeBreve = 32;
    letterCodeDotAbove = 32;
    letterCodeRingAbove = 32;
    letterCodeCedilla = 184;
    letterCodeDoubleAcuteAccent = 32;
    letterCodeOgonek = 32;
    letterCodeCaron = 32;
    letterCodeAfterLast = 32;
}

/* WHAT IT DOES: Turns the table of codes round, to find the letter for a code.
 * HOW: Goes over 225 letters. As every letter without a code was entered as a space, the space
 *      is set back to letter 0 at the end.
 * Entry: nothing.
 * Exit: nothing; the table is filled. */
/* @implements 0x006F439C ff7 FillLettersByCode */
void FillLettersByCode(void)
{
    int letter;

    for (letter = 0; letter < 225; letter++) {
        lettersByCode[letterCodes[letter]] = letter;
    }
    spaceLetter = 0;
}

/* WHAT IT DOES: Fills both tables for turning plain text into letters of the menu font.
 * HOW: Calls the two routines that do it. Nothing calls it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006F43DB ff7 InitLetterTables */
void InitLetterTables(void)
{
    FillLetterCodes();
    FillLettersByCode();
}

/* WHAT IT DOES: Turns plain text into the letters of the menu font, when the tables are filled
 *      already.
 * HOW: Looks up each letter and ends with 255. Nothing calls it.
 * Entry: place for the letters, the plain text.
 * Exit: nothing. */
/* @implements 0x006F43EA ff7 EncodePreparedText */
void EncodePreparedText(u8 *letters, s8 *plainText)
{
    while (*plainText) {
        *letters = lettersByCode[*(u8 *)plainText];
        letters++;
        plainText++;
    }
    *letters = 255;
}

/* WHAT IT DOES: Turns plain text into the letters of the menu font, ended by 255.
 * HOW: Fills both tables each time, then looks up each letter.
 * Entry: place for the letters, the plain text.
 * Exit: nothing. */
/* @implements 0x006F4425 ff7 EncodeMenuText */
void EncodeMenuText(u8 *letters, s8 *plainText)
{
    FillLetterCodes();
    FillLettersByCode();
    while (*plainText) {
        *letters = lettersByCode[*(u8 *)plainText];
        letters++;
        plainText++;
    }
    *letters = 255;
}
