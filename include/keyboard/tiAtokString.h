
#ifndef TEXTINPUT_ATOK_STRING_H
#define TEXTINPUT_ATOK_STRING_H

#include "keyboard/tiString.h"

#include <eztx.h>
#include <revolution/gx/GXStruct.h>
#include <revolution/mem/allocator.h>

// TODO: Move to Atok library
extern "C" {
typedef struct AtokDriveData {
    u16 unk_0x00;      // 0x00
    u16 unk_0x02;      // 0x02
    u16 unk_0x04;      // 0x04
    u16 unk_0x06;      // 0x06
    s16 unk_0x08;      // 0x08
    s16 unk_0x0A;      // 0x0A
    u8* commit;        // 0x0C
    u32 unk_0x10;      // 0x10
    u8* commitRead;    // 0x14
    s16 unk_0x18;      // 0x18
    u8* preedit;       // 0x1C
    u32 unk_0x20;      // 0x20
    u8* cand;          // 0x24
    u32 unk_0x28;      // 0x28
    u8* multipurpose;  // 0x2C
    s16 unk_0x30;      // 0x30
    s16 unk_0x32;      // 0x32
    u32 unk_0x34;      // 0x34
    u16 unk_0x38;      // 0x38
    s16 unk_0x3A;      // 0x3A
    u32 unk_0x3C;      // 0x3C
    u32 unk_0x40;      // 0x40
} AtokDriveData;
}

namespace textinput {
    namespace tistring {
#ifndef VERSION_43J
        class WithAtok : public Decolated {
        public:
            struct DrawInfo {
                const wchar_t* unk_0x00;                       // 0x00
                s16 unk_0x04;                                  // 0x04
                s16 unk_0x06;                                  // 0x06
                u8 unk_0x08;                                   // 0x08
                GXColor unk_0x0C __attribute__((aligned(4)));  // 0x0C
                GXColor unk_0x10 __attribute__((aligned(4)));  // 0x10
            };

            WithAtok(u16 maxLen) : Decolated(maxLen) {}

            virtual void pushBack(wchar_t ch) override {}                // 0x010
            virtual void popBack() override {}                           // 0x014
            virtual void inputChar(wchar_t ch) override {}               // 0x050
            virtual void backSpace() override {}                         // 0x05C
            virtual void confirm(const wchar_t* string) override {}      // 0x060
            virtual bool moveCursorRight() override { return false; }    // 0x064
            virtual bool moveCursorLeft() override { return false; }     // 0x068
            virtual void getCursorPos(u32* start, u32* end) override {}  // 0x080

            virtual bool isFix() { return true; }                                 // 0x0D0
            virtual void setFix(bool _) {}                                        // 0x0D4
            virtual void initConverting() {}                                      // 0x0D8
            virtual bool isConverting() { return false; }                         // 0x0DC
            virtual const wchar_t* getConfirmedWCString() const { return NULL; }  // 0x0E0
            virtual s32 getCurrentNumPredicted() { return NULL; }                 // 0x0E4
            virtual void getPredicted(int, wchar_t*) {}                           // 0x0E8
            virtual void commitPredicted(int) {}                                  // 0x0EC
            virtual void setSelectedCandidate(s32) {}                             // 0x0F0
            virtual bool isCandidateSelected() { return false; }                  // 0x0F4
            virtual s32 getSelectedCandidate() { return 0; }                      // 0x0F8
            virtual void init() {}                                                // 0x0FC
            virtual void setInputting(wchar_t) {}                                 // 0x100
            virtual void getDrawString(DrawInfo&) {}                              // 0x104
            virtual void openDictionary(void* atokDict, int atokDictSize, void* apotDict, int apotDictSize, void* nintendoDict,
                                        int nintendoDictSize) {}     // 0x108
            virtual void closeDictionary() {}                        // 0x10C
            virtual bool hasConfirmedString() { return false; }      // 0x110
            virtual void enableConfirmedString(bool enabled) {}      // 0x114
            virtual void startConverting() {}                        // 0x118
            virtual bool isDictionaryOpened() { return false; }      // 0x11C
            virtual void changeKanaMode(bool) {}                     // 0x120
            virtual u16 getInputStringLength() { return 0; }         // 0x124
            virtual void resetRelation() {}                          // 0x128
            virtual void setFixMode(bool) {}                         // 0x12C
            virtual void setFixPrediction(int, const char**) {}      // 0x130
            virtual void setDefaultPrediction(int, const char**) {}  // 0x134
            virtual s16 getSelectedConverting() { return 0; }        // 0x138
            virtual u32 getFixedPredictionNum() { return 0; }        // 0x13C

            void setUnk_0x080(bool flag) {}
            bool getFixMode() { return false; }
            bool getKanaMode() { return false; }
            void confirmAll() {}
            void unselect() {}
            void updatePrediction() {}
        };
#else

        class WithAtok : public Decolated {
        public:
            struct DrawInfo {
                const wchar_t* wcStr;                          // 0x00
                s16 cursorStart;                               // 0x04
                s16 cursorEnd;                                 // 0x06
                u8 unk_0x08;                                   // 0x08
                GXColor unk_0x0C __attribute__((aligned(4)));  // 0x0C
                GXColor unk_0x10 __attribute__((aligned(4)));  // 0x10
            };

            WithAtok(u16 maxLen)
                : Decolated(maxLen), mbIsFix(false), unk_0x04D(false), mbHasConfirmedString(false), mbIsDictionaryOpened(false), unk_0x05C(40),
                  mCurrNumPredicted(-1), mFixedPredNum(0), mFixedPreds(NULL), mDefaultPredNum(0), mDefaultPreds(0), mSelectedConverting(0),
                  unk_0x080(false), mbFixMode(false), mbIsHiragana(false), mAtokCursorStart(0), mAtokCursorLen(0) {
                unk_0x068 = 0;
            }

            virtual ~WithAtok() override;                              // 0x008
            virtual void create(MEMAllocator* allocator) override;     // 0x00C
            virtual void pushBack(wchar_t ch) override;                // 0x010
            virtual void popBack() override;                           // 0x014
            virtual void clear() override;                             // 0x018
            virtual void setCandidate(wchar_t candidate) override;     // 0x040
            virtual void inputChar(wchar_t ch) override;               // 0x050
            virtual void backSpace() override;                         // 0x05C
            virtual void confirm(const wchar_t* string) override;      // 0x060
            virtual bool moveCursorRight() override;                   // 0x064
            virtual bool moveCursorLeft() override;                    // 0x068
            virtual void getCursorPos(u32* start, u32* end) override;  // 0x080
            virtual wchar_t getWCharAtCursor() override;               // 0x090
            virtual void replaceAtCursor(wchar_t newCh) override;      // 0x094
            virtual void converDakuten() override;                     // 0x09C
            virtual void converHandaku() override;                     // 0x0A4
            virtual void convertAll() override;                        // 0x0A8
            virtual void converSmall() override;                       // 0x0B0

            virtual void openDictionary(void* atokDict, int atokDictSize, void* apotDict, int apotDictSize, void* nintendoDict,
                                        int nintendoDictSize);                                     // 0x0D0
            virtual void closeDictionary() { mbIsDictionaryOpened = false; }                       // 0x0D4
            virtual void init();                                                                   // 0x0D8
            virtual void setInputting(wchar_t);                                                    // 0x0DC
            virtual bool isFix() { return mbIsFix && Decolated::isKanaFix(); }                     // 0x0E0
            virtual void setFix(bool newIsFix) { mbIsFix = newIsFix; }                             // 0x0E4
            virtual void initConverting();                                                         // 0x0E8
            virtual bool isConverting() { return unk_0x068 == 1; }                                 // 0x0EC
            virtual const wchar_t* getConfirmedWCString() const { return mpConfirmedWcString; }    // 0x0F0
            virtual const wchar_t* getConvertingWCString() const { return mpConvertingWcString; }  // 0x0F4
            virtual s32 getCurrentNumPredicted() { return mCurrNumPredicted; }                     // 0x0F8
            virtual void getPredicted(int, wchar_t*);                                              // 0x0FC
            virtual void commitPredicted(int);                                                     // 0x100
            virtual void resetRelation();                                                          // 0x104
            virtual void setFixMode(bool);                                                         // 0x108
            virtual void changeKanaMode(bool isHira);                                              // 0x10C
            virtual void setSelectedCandidate(s32);                                                // 0x110
            virtual s32 getSelectedCandidate() { return mSelectedCandidate; }                      // 0x114
            virtual bool isCandidateSelected() { return mSelectedCandidate != -1; }                // 0x118
            virtual void getDrawString(DrawInfo&);                                                 // 0x11C
            virtual void startConverting() {                                                       // 0x120
                mSelectedConverting = 0;
                mSelectedCandidate = -1;
                setCandidate(L'\0');
                translateConverting();
            }
            virtual bool hasConfirmedString() { return mbHasConfirmedString; }    // 0x124
            virtual void enableConfirmedString(bool enabled);                     // 0x128
            virtual bool isDictionaryOpened() { return mbIsDictionaryOpened; }    // 0x12C
            virtual u16 getInputStringLength();                                   // 0x130
            virtual void setFixPrediction(int count, const char** predictions) {  // 0x134
                mFixedPredNum = count;
                mFixedPreds = predictions;
            }
            virtual void setDefaultPrediction(int, const char**);                // 0x138
            virtual s32 getSelectedConverting() { return mSelectedConverting; }  // 0x13C
            virtual u32 getFixedPredictionNum() { return mFixedPredNum; }        // 0x140
            virtual u32 getDefaultPredictionNum() { return mDefaultPredNum; }    // 0x144

            virtual bool canBackSpace() override { return mpszString[0] != 0 ? true : Decolated::canBackSpace(); }  // 0x084

            void translateConverting();

            void confirmAll();
            void unselect();
            void updatePrediction();

            void predict();

            void setUnk_0x080(bool flag) { unk_0x080 = flag; }
            bool getFixMode() { return mbFixMode; }
            bool getKanaMode() { return mbIsHiragana; }

        private:
            static void copySjisToUnicode_(wchar_t* dst, s16& r4, s16& r5, const u8* sjis, s16 r7, s16 r8);

            void resetPrediction_();
            void copyAtokPreedit_();
            void copyAtokDirect_();
            void copyAtokConverting_();
            void copyAtokConfirmed_();

            void drive_(u16 a, u16 b, u16 c);

            bool mbIsFix;                   // 0x04C
            bool unk_0x04D;                 // 0x04D
            bool mbHasConfirmedString;      // 0x04E
            bool mbIsDictionaryOpened;      // 0x04F
            u8 unk_0x050[0x4];              // 0x050
            wchar_t* mpConfirmedWcString;   // 0x054
            wchar_t* mpConvertingWcString;  // 0x058
            u32 unk_0x05C;                  // 0x05C
            s32 mCurrNumPredicted;          // 0x060
            s32 mSelectedCandidate;         // 0x064
            s32 unk_0x068;                  // 0x068
            u32 mFixedPredNum;              // 0x06C
            const char** mFixedPreds;       // 0x070
            u32 mDefaultPredNum;            // 0x074
            const char** mDefaultPreds;     // 0x078
            u32 mSelectedConverting;        // 0x07C
            bool unk_0x080;                 // 0x080
            bool mbFixMode;                 // 0x081
            bool mbIsHiragana;              // 0x082
            AtokDriveData unk_0x084;        // 0x084
            s16 mAtokCursorStart;           // 0x0C8
            s16 mAtokCursorLen;             // 0x0CA
            wchar_t unk_0x0CC[61];          // 0x0CC
            wchar_t* unk_0x148[40];         // 0x148

            struct PredictedItem {
                u8 unk_0x00[0x1F];
                u8 unk_0x1F[61];  // 0x1f
                u8 unk_0x5C[8];   // 0x5C
            };

            static u8 LearnBuff1[0x800];
            static u8 LearnBuff2[0x400];
            static u8 Preedit[0x100];
            static u8 MultiPurpose[0x100];
            static u8 AiLearnBuff[0x800];
            static u8 ApLearnBuff[0x1000];
            static u8 ComitRead[0x100];
            static u8 Comit[0x100];
            static u8 Cand[0x80];
            static u8 RegBuff[0x800];
            static u8 DecHistBuff[0x800];
            static PredictedItem predictedItem[40];
        };
#endif
    }  // namespace tistring
}  // namespace textinput

#endif  // TEXTINPUT_ATOK_STRING_H
