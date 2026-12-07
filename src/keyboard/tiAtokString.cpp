#include "keyboard/tiAtokString.h"

#include <revolution/enc.h>

#include <string.h>

// TODO: Move to atok library
extern "C" {
typedef struct AtokOpenSettings2 {
    u32 oemDictSize;  // 0x0
    void* oemDict;    // 0x4
    u32 unk_0x8;      // 0x8
} ATOKOemSettings;
typedef struct AtokOpenSettings {
    u32 atokDictSize;              // 0x00
    void* atokDict;                // 0x04
    u32 apotDictSize;              // 0x08
    void* apotDict;                // 0x0C
    u32 hasOemSettings;            // 0x10
    ATOKOemSettings* oemSettings;  // 0x14
    u32 learnBuff1Size;            // 0x18
    void* learnBuff1;              // 0x1C
    u32 learnBuff2Size;            // 0x20
    void* learnBuff2;              // 0x24
    u32 regBuffSize;               // 0x28
    void* regBuff;                 // 0x2C
    u32 aiLearnBuffSize;           // 0x30
    void* aiLearnBuff;             // 0x34
    u32 apLearnBuffSize;           // 0x38
    void* apLearnBuff;             // 0x3C
    u32 unk_0x40;                  // 0x40
    u32 unk_0x44;                  // 0x44
    u32 unk_0x48;                  // 0x48
    u32 unk_0x4C;                  // 0x4C
    u32 unk_0x50;                  // 0x50
    u32 unk_0x54;                  // 0x54
    u32 unk_0x58;                  // 0x58
} AtokOpenSettings;

extern void ATOKOpen(AtokOpenSettings*);
extern void ATOKDrive(AtokDriveData*);
extern s32 ATOKGetPredictiveItems(void*, u32 itemCount, void* itemsOut);
extern void ATOKCommitPredictiveItem(void*);
}

namespace textinput {
    namespace tistring {
        u8 WithAtok::LearnBuff1[0x800];
        u8 WithAtok::LearnBuff2[0x400];
        u8 WithAtok::Preedit[0x100];
        u8 WithAtok::MultiPurpose[0x100];
        u8 WithAtok::AiLearnBuff[0x800];
        u8 WithAtok::ApLearnBuff[0x1000];
        u8 WithAtok::ComitRead[0x100];
        u8 WithAtok::Comit[0x100];
        u8 WithAtok::Cand[0x80];
        u8 WithAtok::RegBuff[0x800];
        u8 WithAtok::DecHistBuff[0x800];
        WithAtok::PredictedItem WithAtok::predictedItem[40];

        static bool sjisIsDoubleByte(u8 firstByte) {
            bool isDoubleByte;
            if ((0x81 <= firstByte && firstByte <= 0x9F) || (0xE0 <= firstByte && firstByte <= 0xFA)) {
                isDoubleByte = true;
            } else {
                isDoubleByte = false;
            }
            return isDoubleByte;
        }
        static u16 getSjis(const u8* bytes) {
            u32 calcCh = bytes[0];
            if (sjisIsDoubleByte(bytes[0])) {
                calcCh = ((calcCh << 8) & 0xFF00) + (bytes[1] & 0x00FF);
            }
            return calcCh;
        }
        static wchar_t chSjisToUnicode(u32 sjisCh) {
            u16 chDst[2];
            s32 chDstLen = 2;
            u8 chSrc[3];
            s32 chSrcLen = 3;

            u8 hi = ((sjisCh >> 8) & 0xFF);
            u8 lo = (sjisCh);
            chSrc[0] = hi;
            if (chSrc[0] != 0) {
                chSrc[1] = sjisCh;
            } else {
                chSrc[0] = sjisCh;
                chSrc[1] = 0;
            }
            chSrc[2] = 0;
            ENCConvertStringSjisToUnicode(chDst, &chDstLen, chSrc, &chSrcLen);
            return chDst[0];
        }
        static u16 chUnicodeToSjis(wchar_t unicodeCh) {
            s32 srcSize;
            u16 src[2];
            s32 dstSize;
            u8 dst[4];
            dstSize = 3;
            src[0] = unicodeCh;
            src[1] = L'\0';
            srcSize = 2;
            ENCConvertStringUnicodeToSjis(dst, &dstSize, src, &srcSize);

            return getSjis(dst);
        }

        void WithAtok::copyAtokPreedit_() {
            unk_0x084.preedit[unk_0x084.unk_0x18] = L'\0';
            copySjisToUnicode_(mpConvertingWcString, mAtokCursorStart, mAtokCursorLen, unk_0x084.preedit, unk_0x084.unk_0x30, unk_0x084.unk_0x32);
            copySjisToUnicode_(mpszString, mAtokCursorStart, mAtokCursorLen, unk_0x084.preedit, unk_0x084.unk_0x30, unk_0x084.unk_0x32);
        }
        void WithAtok::copyAtokDirect_() {
            unk_0x084.preedit[unk_0x084.unk_0x18] = L'\0';
            copySjisToUnicode_(mpszString, mAtokCursorStart, mAtokCursorLen, unk_0x084.preedit, unk_0x084.unk_0x30, unk_0x084.unk_0x32);
        }
        void WithAtok::copyAtokConverting_() {
            unk_0x084.preedit[unk_0x084.unk_0x18] = L'\0';
            copySjisToUnicode_(mpConvertingWcString, mAtokCursorStart, mAtokCursorLen, unk_0x084.preedit, unk_0x084.unk_0x30, unk_0x084.unk_0x32);
        }
        void WithAtok::copyAtokConfirmed_() {
            s16 a, b;
            unk_0x084.commit[unk_0x084.unk_0x0A] = L'\0';
            copySjisToUnicode_(mpConfirmedWcString, a, b, unk_0x084.commit, 0, 0);
        }

        void WithAtok::resetPrediction_() {
            unk_0x084.preedit[unk_0x084.unk_0x18] = L'\0';
            copySjisToUnicode_(mpszString, mAtokCursorStart, mAtokCursorLen, unk_0x084.preedit, unk_0x084.unk_0x30, unk_0x084.unk_0x32);

            mbIsFix = false;
            if (unk_0x084.unk_0x08 == 2) {
                mbIsFix = true;
                copyAtokConfirmed_();
            }

            predict();

            if (getWCString()[0] == L'\0') {
                mbIsFix = true;
            }
            mSelectedCandidate = -1;
        }

        void WithAtok::drive_(u16 a, u16 b, u16 c) {
            if (mbIsDictionaryOpened) {
                unk_0x084.unk_0x00 = a;
                unk_0x084.unk_0x02 = b;
                unk_0x084.unk_0x04 = c;
                ATOKDrive(&unk_0x084);
            }
        }

        void WithAtok::copySjisToUnicode_(wchar_t* dst, s16& r4, s16& r5, const u8* sjis, s16 r7, s16 r8) {
            const u8* currSjis = sjis;
            wchar_t* currDst = dst;

            s16 sjisByteI = 0;
            r4 = 0;
            r5 = 0;

            while (*currSjis != L'\0') {
                u32 sjisCh = 0;
                if (sjisIsDoubleByte(*currSjis)) {
                    sjisCh = *currSjis << 8;
                    sjisByteI++;
                    currSjis++;
                }
                sjisCh += *currSjis;

                wchar_t unicodeCh = chSjisToUnicode(sjisCh);
                currSjis++;
                *currDst++ = unicodeCh;
                sjisByteI++;

                if (sjisByteI <= r7) {
                    r4++;
                }
                if (sjisByteI > r7 && sjisByteI <= r7 + r8) {
                    r5++;
                }
            }
            *currDst = L'\0';
        }

        WithAtok::~WithAtok() {
            MEMFreeToAllocator(mpAllocator, (void*)mpConfirmedWcString);
            MEMFreeToAllocator(mpAllocator, (void*)mpConvertingWcString);
            for (int i = 0; i < (int)ARRAY_LENGTH(unk_0x148); i++) {
                MEMFreeToAllocator(mpAllocator, unk_0x148[i]);
            }
        }
        void WithAtok::create(MEMAllocator* allocator) {
            StringBase::create(allocator);

            mpConfirmedWcString = (wchar_t*)MEMAllocFromAllocator(allocator, muMaxLength * sizeof(wchar_t));
            wmemset(mpConfirmedWcString, L'\0', muMaxLength);

            mpConvertingWcString = (wchar_t*)MEMAllocFromAllocator(allocator, muMaxLength * sizeof(wchar_t));
            wmemset(mpConvertingWcString, L'\0', muMaxLength);

            wmemset(unk_0x0CC, L'\0', 61);

            for (int i = 0; i < (int)ARRAY_LENGTH(unk_0x148); i++) {
                unk_0x148[i] = (wchar_t*)MEMAllocFromAllocator(allocator, 61 * sizeof(wchar_t));
            }

            memset(LearnBuff1, 0, sizeof(LearnBuff1));
            memset(LearnBuff2, 0, sizeof(LearnBuff2));
            memset(RegBuff, 0, sizeof(RegBuff));
            memset(DecHistBuff, 0, sizeof(DecHistBuff));
            memset(AiLearnBuff, 0, sizeof(AiLearnBuff));
            memset(ApLearnBuff, 0, sizeof(ApLearnBuff));
            memset(Preedit, 0, sizeof(Preedit));
            memset(Comit, 0, sizeof(Comit));
            memset(ComitRead, 0, sizeof(ComitRead));
            memset(Cand, 0, sizeof(Cand));
            memset(MultiPurpose, 0, sizeof(MultiPurpose));
            memset(predictedItem, 0, sizeof(predictedItem));

            memset(&unk_0x084, L'\0', sizeof(unk_0x084));
            unk_0x084.preedit = Preedit;
            unk_0x084.commit = Comit;
            unk_0x084.commitRead = ComitRead;
            unk_0x084.cand = Cand;
            unk_0x084.multipurpose = MultiPurpose;
        }
        void WithAtok::openDictionary(void* atokDict, int atokDictSize, void* apotDict, int apotDictSize, void* nintendoDict, int nintendoDictSize) {
            AtokOpenSettings openSettings;
            memset(&openSettings, 0xFF, sizeof(openSettings));
            openSettings.atokDict = atokDict;
            openSettings.atokDictSize = atokDictSize;
            openSettings.apotDict = apotDict;
            openSettings.apotDictSize = apotDictSize;

            ATOKOemSettings oemSettings;
            oemSettings.oemDict = nintendoDict;
            oemSettings.oemDictSize = nintendoDictSize;
            oemSettings.unk_0x8 = 0;
            openSettings.hasOemSettings = 1;
            openSettings.oemSettings = &oemSettings;

            openSettings.learnBuff1 = LearnBuff1;
            openSettings.learnBuff1Size = sizeof(LearnBuff1);
            openSettings.learnBuff2 = LearnBuff2;
            openSettings.learnBuff2Size = sizeof(LearnBuff2);
            openSettings.regBuff = RegBuff;
            openSettings.regBuffSize = sizeof(RegBuff);
            openSettings.aiLearnBuff = AiLearnBuff;
            openSettings.aiLearnBuffSize = sizeof(AiLearnBuff);
            openSettings.apLearnBuff = ApLearnBuff;
            openSettings.apLearnBuffSize = sizeof(ApLearnBuff);

            openSettings.unk_0x40 = 0x1E;
            openSettings.unk_0x48 = 0;
            openSettings.unk_0x4C = 0x1F;
            openSettings.unk_0x44 = 0;
            openSettings.unk_0x54 = 0x3F;
            ATOKOpen(&openSettings);

            mbIsDictionaryOpened = true;

            drive_(265, 264, 0);
            drive_(263, 0, 1);
            drive_(257, 0, 0);
            drive_(275, 0, 1);

            setFixMode(false);
            resetRelation();
            init();
        }

        void WithAtok::init() {
            mbIsFix = true;
            unk_0x04D = false;
            mbHasConfirmedString = false;
            mAtokCursorStart = 0;
            mAtokCursorLen = 0;
            mCurrNumPredicted = -1;
            mSelectedCandidate = -1;
            unk_0x068 = 0;
            wmemset(mpConfirmedWcString, L'\0', muMaxLength);
            wmemset(mpConvertingWcString, L'\0', muMaxLength);
            wmemset(unk_0x0CC, L'\0', 61);
            wmemset(mpszString, L'\0', muMaxLength);

            initKanaConverter();

            resetPrediction_();
        }

        void WithAtok::resetRelation() {
            drive_(26, 0, 0);

            predict();
        }

        void WithAtok::updatePrediction() {
            predict();
        }

        void WithAtok::setFixMode(bool mode) {
            mbFixMode = mode;
            if (mode) {
                drive_(5, 0, 5);
            } else {
                drive_(5, 0, 0);
            }
        }
        void WithAtok::clear() {
            StringBase::clear();
        }
        void WithAtok::pushBack(wchar_t ch) {
        }
        void WithAtok::popBack() {
        }

        void WithAtok::inputChar(wchar_t ch) {
            wchar_t translated[5];
            translated[4] = 0;
            translated[3] = 0;
            translated[2] = 0;
            translated[1] = 0;
            translated[0] = 0;

            bool bIsKanaFix = isKanaFix();

            if (getTranslateMode() != TM_NONE) {
                translateRomajiKana2(ch, translated);
            } else {
                translated[0] = ch;
                translated[1] = L'\0';
            }

            if (translated[0] == L'\0') {
                u32 len = getInputStringLength() + KPRLookAhead(&mKanaStream.mQueue, NULL, 0);
                if (len < 20)
                    return;

                drive_(265, 263, 0);

                resetPrediction_();
                mbHasConfirmedString = true;
                return;
            } else {
                if (unk_0x068 == 1) {
                    confirmAll();
                }
                s32 len = getInputStringLength();
                if (hasCandidate()) {
                    drive_(265, 256, 0);
                    setCandidate(L'\0');
                    len--;
                }
                len += KPRLookAhead(&mKanaStream.mQueue, NULL, 0);
                if (getInputStringLength() == 0 && ((u16)ch == L' ' || (u16)ch == L'　')) {
                    wchar_t* curr = translated;

                    wchar_t currCh;
                    for (; (currCh = *curr) != L'\0' && *curr != L' ' && *curr != L'　'; curr++) {
                        u16 calcCh = chUnicodeToSjis(currCh);
                        if (calcCh > 0xFF) {
                            drive_(265, 273, calcCh);
                        } else {
                            drive_(265, calcCh, 0);
                        }
                    }
                    confirm(NULL);
                    wmemset(mpConvertingWcString, L'\0', muMaxLength);
                    wmemset(unk_0x0CC, L'\0', 61);
                    wmemset(mpszString, L'\0', muMaxLength);

                    s16 a, b;
                    unk_0x084.commit[unk_0x084.unk_0x0A] = L'\0';
                    copySjisToUnicode_(mpConfirmedWcString, a, b, unk_0x084.commit, 0, 0);

                    u16 oldLen = wcsLen(mpConfirmedWcString);
                    wchar_t chToInput = L'　';
                    if (unk_0x04D)
                        chToInput = ch;

                    mpConfirmedWcString[oldLen] = chToInput;
                    mpConfirmedWcString[oldLen + 1] = L'\0';

                    mbHasConfirmedString = true;
                    mbIsFix = true;
                    unk_0x04D = false;
                } else {
                    wchar_t currCh;
                    wchar_t* curr = translated;
                    for (; (currCh = *curr) != L'\0'; curr++) {
                        if (len >= 20) {
                            if (!bIsKanaFix) {
                                wchar_t currCh;
                                for (; (currCh = *curr) != L'\0'; curr++) {
                                    u16 calcCh = chUnicodeToSjis(currCh);
                                    if (calcCh > 0xFF) {
                                        drive_(265, 273, calcCh);
                                    } else {
                                        drive_(265, calcCh, 0);
                                    }
                                }

                                drive_(265, 263, 0);

                                resetPrediction_();
                                mbHasConfirmedString = true;
                                return;
                            } else {
                                confirm(NULL);
                                mbHasConfirmedString = true;
                                currCh = *curr;
                                if (*curr == L' ') {
                                    inputChar(*curr);
                                    return;
                                }
                            }
                        }

                        u16 calcCh = chUnicodeToSjis(currCh);
                        if (calcCh > 0xFF) {
                            drive_(265, 273, calcCh);
                        } else {
                            drive_(265, calcCh, 0);
                        }
                    }
                    resetPrediction_();
                    unk_0x04D = false;
                }
            }
        }

        void WithAtok::backSpace() {
            unselect();

            if (unk_0x068 != 1) {
                if (getTranslateMode() != TM_NONE && KPRLookAhead(&mKanaStream.mQueue, NULL, 0)) {
                    mKanaStream.mQueue.iCount--;
                    u8 lookaheadIdx = KPRLookAhead(&mKanaStream.mQueue, NULL, 0);
                    mKanaBuf[lookaheadIdx] = L'\0';
                    return;
                }

                drive_(265, 256, 0);

                resetPrediction_();
            }
        }

        void WithAtok::unselect() {
            if (unk_0x068 == 1) {
                drive_(265, 265, 0);
                copyAtokPreedit_();

                unk_0x068 = 0;
                mCurrNumPredicted = ATOKGetPredictiveItems(NULL, unk_0x05C, predictedItem);
            } else if (mSelectedCandidate != -1) {
                mSelectedCandidate = -1;
            }
        }

        void WithAtok::confirm(const wchar_t* string) {
            if (unk_0x068 == 1) {
                if (getTranslateMode() != TM_NONE && KPRLookAhead(&mKanaStream.mQueue, NULL, 0) != 0) {
                    inputChar(L'\n');
                }

                confirmAll();
            } else {
                if (getTranslateMode() != TM_NONE && KPRLookAhead(&mKanaStream.mQueue, NULL, 0) != 0) {
                    inputChar(L'\n');
                }

                unk_0x068 = 0;
                drive_(265, 263, 0);

                resetPrediction_();
            }
        }

        void WithAtok::confirmAll() {
            if (unk_0x068 == 1) {
                drive_(265, 263, 0);

                s16 a, b;
                unk_0x084.commit[unk_0x084.unk_0x0A] = L'\0';
                copySjisToUnicode_(mpConfirmedWcString, a, b, unk_0x084.commit, 0, 0);

                unk_0x068 = 0;
                wmemset(mpConvertingWcString, L'\0', muMaxLength);
                wmemset(unk_0x0CC, L'\0', 61);
                wmemset(mpszString, L'\0', muMaxLength);

                mbHasConfirmedString = true;
                mbIsFix = true;
                predict();
            }
        }

        bool WithAtok::moveCursorRight() {
            if (unk_0x068 == 1) {
                drive_(265, 267, 0);
                translateConverting();

                while (unk_0x084.unk_0x3A != 3) {
                    drive_(265, 260, 0);
                }
                drive_(265, 260, 0);
                unk_0x084.preedit[unk_0x084.unk_0x18] = L'\0';
                copySjisToUnicode_(mpConvertingWcString, mAtokCursorStart, mAtokCursorLen, unk_0x084.preedit, unk_0x084.unk_0x30, unk_0x084.unk_0x32);
                mSelectedConverting = 0;
            }

            return false;
        }
        bool WithAtok::moveCursorLeft() {
            if (unk_0x068 == 1) {
                drive_(265, 268, 0);
                translateConverting();

                while (unk_0x084.unk_0x3A != 3) {
                    drive_(265, 260, 0);
                }
                drive_(265, 260, 0);

                unk_0x084.preedit[unk_0x084.unk_0x18] = L'\0';
                copySjisToUnicode_(mpConvertingWcString, mAtokCursorStart, mAtokCursorLen, unk_0x084.preedit, unk_0x084.unk_0x30, unk_0x084.unk_0x32);
                mSelectedConverting = 0;
            }

            return false;
        }

        void WithAtok::setInputting(wchar_t ch) {
            if (unk_0x068 == 1) {
                confirmAll();
            }

            if (hasCandidate()) {
                drive_(265, 256, 0);
            }
            if (ch == L' ' || ch == L'　') {
                if (getInputStringLength() == 0 || (getInputStringLength() == 1 && hasCandidate())) {
                    mwcCandidate = ch;
                    mbIsFix = true;
                    unk_0x04D = true;
                    resetPrediction_();
                    return;
                }
            }

            u16 calcCh = chUnicodeToSjis(ch);
            if (calcCh > 0xFF) {
                drive_(265, 273, calcCh);
            } else {
                drive_(265, calcCh, 0);
            }
            mwcCandidate = ch;
            resetPrediction_();
        }

        void WithAtok::initConverting() {
            drive_(265, 264, 0);
            unk_0x084.preedit[0] = 0;
        }
        void WithAtok::translateConverting() {
            unk_0x068 = 1;

            while (unk_0x084.unk_0x3A != 3) {
                drive_(265, 260, 0);
            }
            drive_(265, 260, 0);

            wchar_t output[0x40];

            int i;
            for (i = 0; unk_0x084.unk_0x3A != 3 && i < 40; i++) {
                unk_0x084.preedit[unk_0x084.unk_0x18] = L'\0';
                copySjisToUnicode_(output, mAtokCursorStart, mAtokCursorLen, unk_0x084.preedit, unk_0x084.unk_0x30, unk_0x084.unk_0x32);

                for (int j = mAtokCursorStart; j < mAtokCursorStart + mAtokCursorLen; j++) {
                    unk_0x148[i][j - mAtokCursorStart] = output[j];
                }
                unk_0x148[i][mAtokCursorLen] = L'\0';

                drive_(265, 260, 0);
            }
            if (i < 40) {
                unk_0x084.preedit[unk_0x084.unk_0x18] = L'\0';
                copySjisToUnicode_(output, mAtokCursorStart, mAtokCursorLen, unk_0x084.preedit, unk_0x084.unk_0x30, unk_0x084.unk_0x32);

                for (int j = mAtokCursorStart; j < mAtokCursorStart + mAtokCursorLen; j++) {
                    unk_0x148[i][j - mAtokCursorStart] = output[j];
                }
                unk_0x148[i][mAtokCursorLen] = L'\0';
            }

            while (unk_0x084.unk_0x3A != 3) {
                drive_(265, 260, 0);
            }
            drive_(265, 260, 0);

            unk_0x084.preedit[unk_0x084.unk_0x18] = L'\0';
            copySjisToUnicode_(mpConvertingWcString, mAtokCursorStart, mAtokCursorLen, unk_0x084.preedit, unk_0x084.unk_0x30, unk_0x084.unk_0x32);

            mSelectedConverting = 0;
            mCurrNumPredicted = i;
        }

        void WithAtok::getCursorPos(u32* start, u32* end) {
            *start = mAtokCursorStart;
            *end = mAtokCursorLen;
        }
        void WithAtok::predict() {
            if (mbIsDictionaryOpened) {
                if (mFixedPredNum != 0) {
                    mCurrNumPredicted = mFixedPredNum;
                    for (int predI = 0; predI < mCurrNumPredicted; predI++) {
                        memset(predictedItem[predI].unk_0x1F, 0, sizeof(predictedItem[predI].unk_0x1F));
                        memcpy(predictedItem[predI].unk_0x1F, mFixedPreds[predI], strlen(mFixedPreds[predI]));
                    }
                } else if (mDefaultPredNum != 0 && getInputStringLength() == 0 && unk_0x080) {
                    mCurrNumPredicted = mDefaultPredNum;
                    for (int predI = 0; predI < mCurrNumPredicted; predI++) {
                        memset(predictedItem[predI].unk_0x1F, 0, sizeof(predictedItem[predI].unk_0x1F));
                        memcpy(predictedItem[predI].unk_0x1F, mDefaultPreds[predI], strlen(mDefaultPreds[predI]));
                    }
                } else {
                    mCurrNumPredicted = ATOKGetPredictiveItems(NULL, unk_0x05C, predictedItem);
                }
            }
        }
        void WithAtok::getPredicted(int idx, wchar_t* strOut) {
            if (unk_0x068 == 1) {
                for (int i = 0; i < 61; i++) {
                    strOut[i] = unk_0x148[idx][i];
                }
            } else {
                s16 _;
                copySjisToUnicode_(strOut, _, _, predictedItem[idx].unk_0x1F, 0, 0);
            }
        }

        void WithAtok::commitPredicted(int idx) {
            if (mbIsDictionaryOpened) {
                if (unk_0x068 == 1) {
                    while (unk_0x084.unk_0x3A != 3) {
                        drive_(265, 260, 0);
                    }
                    drive_(265, 260, 0);
                    for (int i = 0; i < idx; i++) {
                        drive_(265, 260, 0);
                    }

                    copyAtokConverting_();

                    mSelectedConverting = idx;
                    drive_(265, 262, 0);

                    copyAtokConfirmed_();
                    copyAtokConverting_();

                    if (unk_0x084.unk_0x18 == 0) {
                        unk_0x068 = 0;
                        wmemset(mpConvertingWcString, L'\0', muMaxLength);
                        wmemset(unk_0x0CC, L'\0', 61);
                        wmemset(mpszString, L'\0', muMaxLength);

                        mbIsFix = true;
                        predict();
                    } else {
                        translateConverting();
                    }
                    mbHasConfirmedString = true;
                } else {
                    if (mFixedPredNum == 0) {
                        ATOKCommitPredictiveItem(&predictedItem[idx]);
                    }
                    initConverting();

                    resetPrediction_();
                    init();
                }
            }
        }

        void WithAtok::setSelectedCandidate(s32 idx) {
            if (unk_0x068 == 1) {
                if (idx != -1) {
                    while (unk_0x084.unk_0x3A != 3) {
                        drive_(265, 260, 0);
                    }
                    drive_(265, 260, 0);
                    for (int i = 0; i < idx; i++) {
                        drive_(265, 260, 0);
                    }
                    copyAtokConverting_();
                    mSelectedConverting = idx;
                }
            } else {
                if (idx != -1) {
                    mSelectedCandidate = idx;
                    getPredicted(idx, unk_0x0CC);
                } else {
                    mSelectedCandidate = -1;
                    wmemset(unk_0x0CC, L'\0', 61);
                }
            }
        }

        void WithAtok::enableConfirmedString(bool enabled) {
            mbHasConfirmedString = enabled;
            if (!mbHasConfirmedString) {
                wmemset(mpConfirmedWcString, L'\0', muMaxLength);
                unk_0x084.commit[0] = 0;
            }
        }

        void WithAtok::changeKanaMode(bool mode) {
            mbIsHiragana = mode;
            if (mode) {
                drive_(275, 0, 1);
            } else {
                drive_(275, 0, 2);
            }
        }

        wchar_t WithAtok::getWCharAtCursor() {
            u32 len = wcsLen(mpszString);
            if (len == 0) {
                return L'\0';
            } else {
                return mpszString[len - 1];
            }
        }

        void WithAtok::replaceAtCursor(wchar_t newCh) {
            drive_(265, 256, 0);
            copyAtokDirect_();
            inputChar(newCh);
        }

        u16 WithAtok::getInputStringLength() {
            return wcsLen(mpszString);
        }

        void WithAtok::converDakuten() {
            if (unk_0x068 != 1) {
                Decolated::converDakuten();
            }
        }
        void WithAtok::converHandaku() {
            if (unk_0x068 != 1) {
                Decolated::converHandaku();
            }
        }
        void WithAtok::convertAll() {
            if (unk_0x068 != 1) {
                Decolated::convertAll();
            }
        }
        void WithAtok::converSmall() {
            if (unk_0x068 != 1) {
                Decolated::converSmall();
            }
        }

        void WithAtok::setCandidate(wchar_t candidate) {
            mwcCandidate = candidate;
        }

        void WithAtok::getDrawString(DrawInfo& drawInfo) {
            drawInfo.wcStr = NULL;
            drawInfo.unk_0x0C.r = 0x00;
            drawInfo.unk_0x0C.g = 0x00;
            drawInfo.unk_0x0C.b = 0x00;
            drawInfo.unk_0x0C.a = 0xFF;
            drawInfo.cursorStart = -1;
            drawInfo.cursorEnd = -1;
            drawInfo.unk_0x08 = 0;
            drawInfo.unk_0x10.r = 0x00;
            drawInfo.unk_0x10.g = 0x00;
            drawInfo.unk_0x10.b = 0x00;
            drawInfo.unk_0x10.a = 0xFF;
            if (isCandidateSelected()) {
                drawInfo.wcStr = unk_0x0CC;
                drawInfo.unk_0x0C.r = 0xC8;
                drawInfo.unk_0x0C.g = 0x32;
                drawInfo.unk_0x0C.b = 0x32;
                drawInfo.unk_0x0C.a = 0xFF;
                drawInfo.unk_0x08 = 1;
                drawInfo.unk_0x10.r = 0x40;
                drawInfo.unk_0x10.g = 0xC0;
                drawInfo.unk_0x10.b = 0xE8;
                drawInfo.unk_0x10.a = 0xFF;
            } else if (unk_0x068 == 1) {
                drawInfo.wcStr = getConvertingWCString();
                drawInfo.unk_0x0C.r = 0xC8;
                drawInfo.unk_0x0C.g = 0x32;
                drawInfo.unk_0x0C.b = 0x32;
                drawInfo.unk_0x0C.a = 0xFF;
                drawInfo.cursorStart = mAtokCursorStart;
                drawInfo.cursorEnd = mAtokCursorStart + mAtokCursorLen;
            } else {
                drawInfo.wcStr = getWCString();
                drawInfo.unk_0x0C.r = 0x80;
                drawInfo.unk_0x0C.g = 0x80;
                drawInfo.unk_0x0C.b = 0x80;
                drawInfo.unk_0x0C.a = 0xFF;
                drawInfo.unk_0x08 = 1;
                drawInfo.unk_0x10.r = 0x40;
                drawInfo.unk_0x10.g = 0xC0;
                drawInfo.unk_0x10.b = 0xE8;
                drawInfo.unk_0x10.a = 0xFF;
            }
        }
    }  // namespace tistring
}  // namespace textinput
