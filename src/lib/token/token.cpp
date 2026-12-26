#include "game.h"

/* WHAT IT DOES: Counts how often a letter is in a text.
 * HOW: Compares every letter, with regard to capitals.
 * Entry: the letter, the text.
 * Exit: returns the count. */
/* @implements 0x006AC490 ff7 CountLetterInText */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int CountLetterInText(s8 letter, s8 *text)
{
    int i;
    int textLength;
    int thisLetterTotal;

    thisLetterTotal = 0;
    textLength = strlen((const char *)text);
    for (i = 0; i < textLength; i++) {
        if (letter == text[i]) {
            thisLetterTotal++;
        }
    }
    return thisLetterTotal;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Returns the place of a letter in a text.
 * HOW: Compares from the start until the letter is found.
 * Entry: the letter, the text.
 * Exit: returns the place from 0, or -1. */
/* @implements 0x006AC4EE ff7 FindLetterInText */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int FindLetterInText(s8 letter, s8 *text)
{
    int i;
    int textLength;
    int curPlace;

    curPlace = -1;
    textLength = strlen((const char *)text);
    for (i = 0; i < textLength; i++) {
        if (letter == text[i]) {
            curPlace = i;
            break;
        }
    }
    return curPlace;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Reads a hex number from a text and can skip the leading 0x.
 * HOW: Adds up the digits from the last to the first. Letters that are no hex digits are not
 *      caught.
 * Entry: 1 when the text begins with 0x, else 0; the text.
 * Exit: returns the number. */
/* @implements 0x006AC54B ff7 ParseHexNumber */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int ParseHexNumber(int hasPrefix, s8 *text)
{
    int index;
    int firstDigit;
    int theTextLength;
    int curNumber;
    int placeValue;
    s8 digitLetter;
    int digit;

    curNumber = 0;
    theTextLength = strlen((const char *)text);
    firstDigit = 0;
    if (hasPrefix) {
        firstDigit = 2;
    }
    if (theTextLength > 0) {
        placeValue = 1;
        for (index = theTextLength - 1; index >= firstDigit; index--) {
            digitLetter = text[index];
            if (isdigit(digitLetter)) {
                digit = digitLetter - 48;
            } else {
                digit = toupper(digitLetter) - 55;
            }
            curNumber += digit * placeValue;
            placeValue *= 16;
        }
    }
    return curNumber;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Reads a floating point number from a text.
 * HOW: Calls atof.
 * Entry: the text.
 * Exit: returns the number. */
/* @implements 0x006AC605 ff7 ParseFloatNumber */
float ParseFloatNumber(s8 *text)
{
    float number;

    number = atof((int)text);
    return number;
}

/* WHAT IT DOES: Reads a whole number from a text.
 * HOW: Calls atoi.
 * Entry: the text.
 * Exit: returns the number. */
/* @implements 0x006AC61C ff7 ParseWholeNumber */
void *ParseWholeNumber(s8 *text)
{
    return (void *)atoi((int)text);
}

/* WHAT IT DOES: Frees a text file that was cut into words.
 * HOW: Frees the addresses of the words, the text and the record.
 * Entry: the file; 0 is allowed.
 * Exit: nothing. */
/* @implements 0x006AC62D ff7 FreeTokenFile */
void FreeTokenFile(TokenFile *file)
{
    if (file) {
        FreeMemory((int)file->tokens, "C:\\lib\\src\\token\\token.cpp", 108);
        FreeMemory(file->textBuffer, "C:\\lib\\src\\token\\token.cpp", 109);
        FreeMemory((int)file, "C:\\lib\\src\\token\\token.cpp", 110);
    }
}

/* WHAT IT DOES: Reads a text file as the file settings say and cuts it into words.
 * HOW: Loads the file with one byte more and ends it with a 0. A routine may change the text,
 *      for instance turn commas into ends of words. Every blank, tab and line end becomes a 0.
 *      Then the words are counted, and in a second walk their addresses are stored.
 * Entry: the routine for the text or 0, the file settings, name of the file.
 * Exit: returns the file, or 0 when it is empty or missing. */
/* @implements 0x006AC677 ff7 LoadTokenFileWithSettings */
TokenFile *LoadTokenFileWithSettings(int textRoutine, GraphicsLoadOptions *settings, void *path)
{
    int oneIncomplete;
    TokenFile *file;
    int iHere;
    int words;
    s8 *letters;
    int fileLength;
    int spareBytes;
    MemoryBlock *myLoadedText;

    oneIncomplete = 1;
    file = (TokenFile *)AllocateClearedMemory(1, 20, "C:\\lib\\src\\token\\token.cpp", 126);
    if (file) {
        spareBytes = 1;
        myLoadedText = LoadFileWithSpareRoom(settings, spareBytes, &fileLength, path);
        if (myLoadedText && fileLength > 0) {
            file->byteCount = fileLength;
            file->textBuffer = (int)myLoadedText;
            file->cutRoutine = textRoutine;
            letters = (s8 *)myLoadedText;
            letters[fileLength] = 0;
            if (textRoutine) {
                ((int (*)(int, int))textRoutine)(fileLength, (int)letters);
            }
            for (iHere = 0; iHere < fileLength; iHere++) {
                if (isspace(letters[iHere])) {
                    letters[iHere] = 0;
                }
            }
            iHere = 0;
            words = 0;
            while (iHere <= fileLength) {
                while (iHere <= fileLength && !letters[iHere]) {
                    iHere++;
                }
                if (iHere < fileLength) {
                    words++;
                }
                while (iHere <= fileLength && letters[iHere]) {
                    iHere++;
                }
            }
            file->tokenCount = words;
            file->tokens = (int *)AllocateClearedMemory(words, 4, "C:\\lib\\src\\token\\token.cpp", 178);
            iHere = 0;
            words = 0;
            while (iHere <= fileLength) {
                while (iHere <= fileLength && !letters[iHere]) {
                    iHere++;
                }
                if (iHere < fileLength) {
                    file->tokens[words] = (int)letters + iHere;
                    words++;
                }
                while (iHere <= fileLength && letters[iHere]) {
                    iHere++;
                }
            }
            if (words == file->tokenCount) {
                oneIncomplete = 0;
            }
        }
        if (oneIncomplete) {
            FreeTokenFile(file);
            file = 0;
        }
    }
    return file;
}

/* WHAT IT DOES: Reads a text file from disk and cuts it into words.
 * HOW: Uses plain settings for reading.
 * Entry: a routine for the text or 0, name of the file.
 * Exit: returns the file, or 0. */
/* @implements 0x006AC88E ff7 LoadTokenFile */
TokenFile *LoadTokenFile(int textRoutine, void *path)
{
    int settings[4];

    InitFileSettings(0, settings);
    return LoadTokenFileWithSettings(textRoutine, (GraphicsLoadOptions *)settings, path);
}

/* WHAT IT DOES: Returns one word of a text file as a whole number.
 * HOW: Checks the number of the word and calls atoi.
 * Entry: number of the word from 0, the file.
 * Exit: returns the number, 0 when there is no such word. */
/* @implements 0x006AC8BA ff7 GetTokenWholeNumber */
void *GetTokenWholeNumber(int wordIndex, TokenFile *file)
{
    int number;

    number = 0;
    if (file && (wordIndex >= 0 && wordIndex < file->tokenCount)) {
        number = atoi(file->tokens[wordIndex]);
    }
    return (void *)number;
}

/* WHAT IT DOES: Returns one word of a text file as a floating point number.
 * HOW: Checks the number of the word and reads it.
 * Entry: number of the word from 0, the file.
 * Exit: returns the number, 0 when there is no such word. */
/* @implements 0x006AC8FA ff7 GetTokenFloat */
float GetTokenFloat(int wordIndex, TokenFile *file)
{
    float number;

    number = 0.0f;
    if (file && (wordIndex >= 0 && wordIndex < file->tokenCount)) {
        number = ParseFloatNumber((s8 *)file->tokens[wordIndex]);
    }
    return number;
}

/* WHAT IT DOES: Returns one word of a text file.
 * HOW: Checks the number of the word and gives its address.
 * Entry: number of the word from 0, the file.
 * Exit: returns the word, or an empty text when there is no such word. */
/* @implements 0x006AC93A ff7 GetTokenText */
s8 *GetTokenText(int wordIndex, TokenFile *file)
{
    s8 *word;

    word = (s8 *)emptyTokenText;
    if (file && (wordIndex >= 0 && wordIndex < file->tokenCount)) {
        word = (s8 *)file->tokens[wordIndex];
    }
    return word;
}

/* WHAT IT DOES: Turns the commas of a text into ends of words.
 * HOW: Puts a 0 in the place of every comma.
 * Entry: length of the text, the text.
 * Exit: nothing. */
/* @implements 0x006AC971 ff7 BlankCommas */
void BlankCommas(int textLength, s8 *text)
{
    int i;

    for (i = 0; i < textLength; i++) {
        if (text[i] == 44) {
            text[i] = 0;
        }
    }
}

/* WHAT IT DOES: Turns the commas and equals signs of a text into ends of words.
 * HOW: Puts a 0 in the place of each. Nothing in the program uses it.
 * Entry: length of the text, the text.
 * Exit: nothing. */
/* @implements 0x006AC9AC ff7 BlankCommasAndEquals */
void BlankCommasAndEquals(int textLength, s8 *text)
{
    int i;

    for (i = 0; i < textLength; i++) {
        if (text[i] == 44) {
            text[i] = 0;
        }
        if (text[i] == 61) {
            text[i] = 0;
        }
    }
}

/* WHAT IT DOES: Reads the bytes written in hex between the braces of a text file.
 * HOW: Looks for the words that begin with an opening and a closing brace and counts the words
 *      between them, commas left out. Then it takes that much memory and reads each word as a
 *      hex number with a leading 0x.
 * Entry: a routine for the text or 0, where to put the count, name of the file.
 * Exit: returns the bytes, or 0. The count is set only when the file could be read. */
/* @implements 0x006AC9FE ff7 LoadHexTable */
u8 *LoadHexTable(int textRoutine, int *countResult, void *path)
{
    int byteTotal;
    int i;
    int myInsideBraces;
    int filled;
    int ownClosingWord;
    s8 *text;
    int firstWord;
    TokenFile *tokenFile;
    u8 *myTable;

    myTable = 0;
    tokenFile = LoadTokenFile(textRoutine, path);
    if (tokenFile) {
        myInsideBraces = 0;
        byteTotal = 0;
        firstWord = 0;
        ownClosingWord = 0;
        for (i = 0; i < tokenFile->tokenCount; i++) {
            text = GetTokenText(i, tokenFile);
            if (*text == 123) {
                firstWord = i + 1;
                myInsideBraces = 1;
            } else if (myInsideBraces) {
                if (*text == 125) {
                    ownClosingWord = i;
                    break;
                }
                if (*text != 44) {
                    byteTotal++;
                }
            }
        }
        *countResult = byteTotal;
        myTable = (u8 *)AllocateClearedMemory(byteTotal, 1, "C:\\lib\\src\\token\\token.cpp", 364);
        if (myTable) {
            filled = 0;
            for (i = firstWord; i < ownClosingWord; i++) {
                text = GetTokenText(i, tokenFile);
                if (*text != 44) {
                    myTable[filled] = ParseHexNumber(1, text);
                    filled++;
                }
            }
        }
        FreeTokenFile(tokenFile);
    }
    return myTable;
}
