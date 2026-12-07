#ifndef TEXTINPUT_MY_MANAGER_H
#define TEXTINPUT_MY_MANAGER_H

#include "tiManager.h"

// #include "MyTiBg.h"
#include "MyTiInputForm.h"
#include "MyTiLetterForm.h"

namespace textinput {
    namespace extend {
        namespace bg {
            class LayoutByNW4R;
        }
    }  // namespace extend
    typedef extend::bg::LayoutByNW4R Background;
    namespace extend {
        namespace memo {
            class State;

            class Manager : public textinput::Manager {
            public:
                typedef enum ConfigType {
                    CT_Default = 0,
                    CT_Letter,
                    CT_PhotoLetter,
                    CT_Numeric,
                    CT_NormalWithoutLineFeed,
                    CT_NormalBigTextWithoutLineFeed,
                    CT_OnlyQwertyWithoutLineFeedAndSign,
                    CT_OnlyQwertyBigTextWithoutLineFeedAndSign,
                    CT_NumericWithDot,
                    CT_NumericBigTextWithDot,
                    CT_NormalBigTextWithoutLineFeedWithSign,
                    CT_NumericWithSeparator,
                    CT_NormalWithoutLineFeedWithSign,
                    CT_PredictWithoutLineFeed,
                    CT_PredictBigText,

                    CT_Last
                } ConfigType;

                typedef enum StateType {
                    ST_Hidden = 0,
                    ST_Appearing,
                    ST_Visible,
                    ST_Disappearing,

                    ST_Last,
                } StateType;

                typedef enum StateTimeLine {
                    STL_Still = 0,
                    STL_Transition,
                    STL_Last
                } StateTimeLine;

                Manager(MEMAllocator* allocator, nw4r::lyt::MultiArcResourceAccessor* multiArc, textinput::EventObserver* event)
                    : textinput::Manager(allocator, multiArc, event), mpCurrentState(NULL), meConfigType(CT_Letter), mpMemoInputForm(NULL),
                      mpLetterInputForm(NULL), mpBigTextInputForm(NULL), mpDefaultPCKeyboard(NULL), mpDefaultCellPhoneKeyboard(NULL),
                      mpDefaultInputForm(NULL), mpDefaultCandidateBox(NULL), mpDefaultToolBar(NULL), mpDefaultPredictLanguageDialog(NULL),
                      mpDefaultSignWindow(NULL), mpBackGround(NULL) {}

                virtual ~Manager();

                virtual void create(MEMAllocator* allocator) override;
                virtual void init() override;

                virtual void calc() override;
                virtual void draw() override;

                virtual bool updateInput(int chan, f32 x, f32 y, u32 trig, u32 hold, u32 release) override;
                virtual bool updateInput(input::HKBManager& hkbManager) override;

                virtual void SetFont(nw4r::lyt::FontRefLink* fontLink) override;

                virtual void start() override;
                virtual void end() override;

                virtual textinput::InputForm* createInputForm() override;

                virtual void memoDraw();  // 0x0D0

                virtual void setSaveData(savedata::MemoSetting memoSetting) { mMemoSetting = memoSetting; }  // 0x0D4
                virtual savedata::MemoSetting getSaveData() { return mMemoSetting; }                         // 0x0D8

                virtual void changeState(StateTimeLine stateTimeLine);  // 0x0DC
                virtual State* getState() { return mpCurrentState; }    // 0x0E0
                virtual void setState(StateType stateType);             // 0x0E4

                virtual ConfigType getConfigType() { return meConfigType; }  // 0x0E8

                virtual void setSaveData();      // 0x0EC
                virtual void reflectSaveData();  // 0x0F0

                virtual void configDefault();                                  // 0x0F4
                virtual void configLetter();                                   // 0x0F8
                virtual void configPhotoLetter();                              // 0x0FC
                virtual void configNumeric();                                  // 0x100
                virtual void configNormalWithoutLineFeed();                    // 0x104
                virtual void configNormalBigTextWithoutLineFeed();             // 0x108
                virtual void configOnlyQwertyWithoutLineFeedAndSign();         // 0x10C
                virtual void configOnlyQwertyBigTextWithoutLineFeedAndSign();  // 0x110
                virtual void configNumericWithDot();                           // 0x114
                virtual void configNumericBigTextWithDot();                    // 0x118
                virtual void configNormalBigTextWithoutLineFeedWithSign();     // 0x11C
                virtual void configNumericWithSeparator();                     // 0x120
                virtual void configNormalWithoutLineFeedWithSign();            // 0x124
                virtual void configPredictWithoutLineFeed();                   // 0x128
                virtual void configPredictBigText();                           // 0x12C
                virtual MemoInputForm* createMemoInputForm();                  // 0x130
                virtual LetterInputForm* createLetterInputForm();              // 0x134
                virtual textinput::InputForm* createBigTextInputForm();        // 0x138
                virtual Background* createBG();                                // 0x13C

                Background* getBG() { return mpBackGround; }
                void reflectSaveDataDefault();
                void reflectSaveDataRev1();

            private:
                State* mpCurrentState;                                        // 0x40
                ConfigType meConfigType;                                      // 0x44
                savedata::MemoSetting mMemoSetting;                           // 0x48
                MemoInputForm* mpMemoInputForm;                               // 0x50
                MemoInputForm* mpLetterInputForm;                             // 0x54
                textinput::InputForm* mpBigTextInputForm;                     // 0x58
                PCKeyboard* mpDefaultPCKeyboard;                              // 0x5C
                CellPhoneKeyboard* mpDefaultCellPhoneKeyboard;                // 0x60
                textinput::InputForm* mpDefaultInputForm;                     // 0x64
                CandidateBox* mpDefaultCandidateBox;                          // 0x68
                ToolBar* mpDefaultToolBar;                                    // 0x6C
                PredictLanguageSelectDialog* mpDefaultPredictLanguageDialog;  // 0x70
                SignKeyboard* mpDefaultSignWindow;                            // 0x74
                Background* mpBackGround;                                     // 0x78
            };

            class State {
            public:
                State() : mpManager(NULL) {}
                // State() {}

                virtual ~State() {}                             // 0x08
                virtual Manager::StateType getStateType() = 0;  // 0x0C

                virtual void create() = 0;  // 0x10

                virtual void init() = 0;  // 0x14

                virtual void draw() = 0;      // 0x18
                virtual void memoDraw() = 0;  // 0x1C

                virtual void calc() = 0;  // 0x20

                virtual bool updateInput(int chan, f32 x, f32 y, u32 trig, u32 hold, u32 release) = 0;  // 0x24
                virtual bool updateInput(input::HKBManager& hkbManager) = 0;                            // 0x28

                virtual void start() = 0;  // 0x2C
                virtual void end() = 0;    // 0x30

                virtual textinput::InputForm* InputForm() { return mpManager->getInputForm(); }                                             // 0x34
                virtual keyboard::hwkey::HWKeyboard* HWKeyboard() { return mpManager->getHWKeyboard(); }                                    // 0x38
                virtual PCKeyboard* PCKeyboard() { return mpManager->getPCKeyboard(); }                                                     // 0x3C
                virtual CellPhoneKeyboard* CellPhoneKeyboard() { return mpManager->getCellPhoneKeyboard(); }                                // 0x40
                virtual SignKeyboard* SignKeyboard() { return mpManager->getSignKeyboard(); }                                               // 0x44
                virtual CandidateBox* CandidateBox() { return mpManager->getCandidateBox(); }                                               // 0x48
                virtual ToolBar* ToolBar() { return mpManager->getToolBar(); }                                                              // 0x4C
                virtual PredictLanguageSelectDialog* PredictLanguageSelectDialog() { return mpManager->getPredictLanguageSelectDialog(); }  // 0x50
                virtual Background* BG() { return mpManager->getBG(); }                                                                     // 0x54

                void setManager(Manager* manager) { mpManager = manager; }

            protected:
                Manager* mpManager;  // 0x04
            };

            class DispMemoState : public State {
            public:
                // virtual ~DispMemoState();  // 0x08

                virtual Manager::StateType getStateType() override { return Manager::ST_Hidden; }  // 0x0C

                virtual void create() override;  // 0x10

                virtual void init() override;  // 0x14

                virtual void draw() override;      // 0x18
                virtual void memoDraw() override;  // 0x1C

                virtual void calc() override;  // 0x20

                virtual bool updateInput(int chan, f32 x, f32 y, u32 trig, u32 hold, u32 release) override;  // 0x24
                virtual bool updateInput(input::HKBManager& hkbManager) override;                            // 0x28

                virtual void start() override;  // 0x2C
                virtual void end() override {}  // 0x30
            };
            class AppearMemoState : public State {
            public:
                AppearMemoState() : mfFrameCount(0.0f) {}

                virtual Manager::StateType getStateType() override { return Manager::ST_Appearing; }  // 0x0C
                virtual ~AppearMemoState() {}                                                         // 0x08

                virtual void create() override;  // 0x10

                virtual void init() override;  // 0x14

                virtual void draw() override;      // 0x18
                virtual void memoDraw() override;  // 0x1C

                virtual void calc() override;  // 0x20

                virtual bool updateInput(int chan, f32 x, f32 y, u32 trig, u32 hold, u32 release) override;  // 0x24
                virtual bool updateInput(input::HKBManager& hkbManager) override;                            // 0x28

                virtual void start() override;  // 0x2C
                virtual void end() override {}  // 0x30

            protected:
                f32 mfFrameCount;  // 0x8
            };

            class EditMemoState : public State {
            public:
                // virtual ~EditMemoState();  // 0x08

                virtual Manager::StateType getStateType() override { return Manager::ST_Visible; }  // 0x0C

                virtual void create() override;  // 0x10

                virtual void init() override;  // 0x14

                virtual void draw() override;      // 0x18
                virtual void memoDraw() override;  // 0x1C

                virtual void calc() override;  // 0x20

                virtual bool updateInput(int chan, f32 x, f32 y, u32 trig, u32 hold, u32 release) override;  // 0x24
                virtual bool updateInput(input::HKBManager& hkbManager) override;                            // 0x28

                virtual void start() override;  // 0x2C
                virtual void end() override {}  // 0x30
            };

            class DisappearMemoState : public AppearMemoState {
            public:
                // virtual ~DisappearMemoState();  // 0x08

                virtual Manager::StateType getStateType() override { return Manager::ST_Disappearing; }  // 0x0C

                virtual void calc() override;  // 0x20

                virtual void start() override;  // 0x2C
            };

        }  // namespace memo
    }  // namespace extend
    typedef extend::memo::Manager MemoManager;
}  // namespace textinput

#endif  // TEXTINPUT_MY_MANAGER_H
