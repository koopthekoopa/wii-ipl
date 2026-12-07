#include "keyboard/MyTiManager.h"

#include "keyboard/MyTiBg.h"
#include "keyboard/tiLanguageIndependentData.h"

#include <revolution/kbd/hidtypes.h>

#include <new>

namespace textinput {
    namespace extend {
        namespace memo {
            static DispMemoState sDispMemoState;
            static EditMemoState sEditMemoState;
            static AppearMemoState sAppearMemoState;
            static DisappearMemoState sDisappearMemoState;

            struct VisParams {
                f32 hidden;  // 0x0
                f32 shown;   // 0x4
            };
            VisParams sOffsetYRange = {-200.0f, 0.0f};
            VisParams sAlphaRange = {0.0f, 255.0f};
            VisParams sMemoFormOffsetYRange = {0.0f, 145.0f};

            Manager::~Manager() {
                if (mpDefaultPCKeyboard != NULL) {
                    mpDefaultPCKeyboard->~PCKeyboard();
                    MEMFreeToAllocator(mpAllocator, mpDefaultPCKeyboard);
                }
                if (mpDefaultCellPhoneKeyboard != NULL) {
                    mpDefaultCellPhoneKeyboard->~CellPhoneKeyboard();
                    MEMFreeToAllocator(mpAllocator, mpDefaultCellPhoneKeyboard);
                }
                if (mpDefaultInputForm != NULL) {
                    mpDefaultInputForm->~LayoutByNW4R();
                    MEMFreeToAllocator(mpAllocator, mpDefaultInputForm);
                }
                if (mpDefaultCandidateBox != NULL) {
                    mpDefaultCandidateBox->~CandidateBox();
                    MEMFreeToAllocator(mpAllocator, mpDefaultCandidateBox);
                }
                if (mpDefaultToolBar != NULL) {
                    mpDefaultToolBar->~ToolBar();
                    MEMFreeToAllocator(mpAllocator, mpDefaultToolBar);
                }
                if (mpDefaultPredictLanguageDialog != NULL) {
                    mpDefaultPredictLanguageDialog->~PredictLanguageSelectDialog();
                    MEMFreeToAllocator(mpAllocator, mpDefaultPredictLanguageDialog);
                }
                if (mpDefaultSignWindow != NULL) {
                    mpDefaultSignWindow->~SignKeyboard();
                    MEMFreeToAllocator(mpAllocator, mpDefaultSignWindow);
                }
                if (mpMemoInputForm != NULL) {
                    mpMemoInputForm->~MemoInputForm();
                    MEMFreeToAllocator(mpAllocator, mpMemoInputForm);
                }
                if (mpLetterInputForm != NULL) {
                    mpLetterInputForm->~MemoInputForm();
                    MEMFreeToAllocator(mpAllocator, mpLetterInputForm);
                }
                if (mpBigTextInputForm != NULL) {
                    mpBigTextInputForm->~LayoutByNW4R();
                    MEMFreeToAllocator(mpAllocator, mpBigTextInputForm);
                }
                if (mpBackGround != NULL) {
                    mpBackGround->~Background();
                    MEMFreeToAllocator(mpAllocator, mpBackGround);
                }

                mpPCKeyboard = NULL;
                mpCellPhoneKeyboard = NULL;
                mpInputForm = NULL;
                mpCandidateBox = NULL;
                mpToolBar = NULL;
                mpPredictLanguageDialog = NULL;
                mpSignWindow = NULL;
            }

            void Manager::create(MEMAllocator* allocator) {
                mpEditBuffer = createEditBuffer();
                mpEditBuffer->create(mpAllocator);

                mpHWKeyboard = createHWKeyboard();

                mpDefaultPCKeyboard = createPCTypeKeyboard();
                mpDefaultPCKeyboard->create(mpAllocator);

                mpDefaultCellPhoneKeyboard = createCellPhoneTypeKeyboard();
                mpDefaultCellPhoneKeyboard->create(mpAllocator);

                mpDefaultInputForm = createInputForm();
                mpDefaultInputForm->create(mpAllocator, mpEditBuffer);

                mpDefaultCandidateBox = createCandidateBox();
                mpDefaultCandidateBox->create(mpAllocator);

                mpDefaultToolBar = createToolBar();
                mpDefaultToolBar->create(mpAllocator);

                mpDefaultPredictLanguageDialog = createPredictLanguageDialog();
                mpDefaultPredictLanguageDialog->create(mpAllocator);

                mpDefaultSignWindow = createSignWindow();
                mpDefaultSignWindow->create(mpAllocator);

                mpMemoInputForm = createMemoInputForm();
                mpMemoInputForm->create(mpAllocator, mpEditBuffer);

                mpLetterInputForm = createLetterInputForm();
                mpLetterInputForm->create(mpAllocator, mpEditBuffer);

                mpBigTextInputForm = createBigTextInputForm();
                mpBigTextInputForm->create(mpAllocator, mpEditBuffer);

                mpBackGround = createBG();
                mpBackGround->create(mpAllocator);

                configDefault();
                sDispMemoState.setManager(this);
                sEditMemoState.setManager(this);
                sAppearMemoState.setManager(this);
                sDisappearMemoState.setManager(this);
                sDisappearMemoState.create();
                textinput::Manager::initAspect();
                mMemoSetting.uRevisionAndType = 0xf0;
                mMemoSetting.uDictionary = 0;
                mMemoSetting.uPredictOnOff = 0;
                mMemoSetting.uSignPage = 0;
                mMemoSetting.uRawData.val[3] = 0;
                mMemoSetting.uRawData.val[4] = 0;
                mMemoSetting.uReserve3 = 0;
                mMemoSetting.uReserve4 = 0;
                init();
            }
            void Manager::init() {
                mpCurrentState = &sDispMemoState;
                mpCurrentState->start();
                mpCurrentState->init();

                mpDefaultPCKeyboard->getLayout()->GetRootPane()->SetInfluencedAlpha(true);
                mpDefaultCellPhoneKeyboard->getLayout()->GetRootPane()->SetInfluencedAlpha(true);
                mpDefaultInputForm->getLayout()->GetRootPane()->SetInfluencedAlpha(true);
                mpMemoInputForm->getLayout()->GetRootPane()->SetInfluencedAlpha(true);
                mpLetterInputForm->getLayout()->GetRootPane()->SetInfluencedAlpha(true);
                mpBigTextInputForm->getLayout()->GetRootPane()->SetInfluencedAlpha(true);
                mpDefaultCandidateBox->getLayout()->GetRootPane()->SetInfluencedAlpha(true);
                mpDefaultToolBar->getLayout()->GetRootPane()->SetInfluencedAlpha(true);
                mpBackGround->getLayout()->GetRootPane()->SetInfluencedAlpha(true);
            }
            void Manager::calc() {
                mpCurrentState->calc();
            }
            void Manager::draw() {
                mpCurrentState->draw();
            }
            void Manager::memoDraw() {
                mpCurrentState->memoDraw();
            }
            bool Manager::updateInput(int chan, f32 x, f32 y, u32 trig, u32 hold, u32 release) {
                return mpCurrentState->updateInput(chan, x, y, trig, hold, release);
            }
            bool Manager::updateInput(input::HKBManager& hkbManager) {
                return mpCurrentState->updateInput(hkbManager);
            }
            void Manager::changeState(StateTimeLine stateTimeLine) {
                if (stateTimeLine == STL_Transition) {
                    setState(mpCurrentState->getStateType());
                }
            }
            void Manager::setState(StateType stateType) {
                switch (stateType) {
                    case ST_Hidden:
                        mpEventObserver->onSE(sound::SE_OPEN);
                        mpCurrentState->end();
                        mpCurrentState = &sAppearMemoState;
                        mpCurrentState->start();
                        break;

                    case ST_Appearing:
                        mpEventObserver->onSE(sound::SE_APPEARED);
                        mpCurrentState->end();
                        mpCurrentState = &sEditMemoState;
                        mpCurrentState->start();
                        break;

                    case ST_Visible:
                        mpCurrentState->end();
                        mpCurrentState = &sDisappearMemoState;
                        mpCurrentState->start();
                        break;

                    case ST_Disappearing:
                        mpEventObserver->onSE(sound::SE_DISAPPEARD);
                        mpCurrentState->end();
                        mpCurrentState = &sDispMemoState;
                        mpCurrentState->start();
                        break;

                    default:
                        break;
                }
            }

            MemoInputForm* Manager::createMemoInputForm() {
                return new (MEMAllocFromAllocator(mpAllocator, sizeof(MemoInputForm)))
                    MemoInputForm(this, mpMultiArcResourceAccessor, "my_Memo_a.brlyt", mpEventObserver, "WiiBitmapFontType2.brfnt");
            }
            LetterInputForm* Manager::createLetterInputForm() {
                return new (MEMAllocFromAllocator(mpAllocator, sizeof(LetterInputForm)))
                    LetterInputForm(this, mpMultiArcResourceAccessor, "my_LetterL.brlyt", mpEventObserver, "WiiBitmapFontType2.brfnt");
            }
            textinput::InputForm* Manager::createInputForm() {
                return new (MEMAllocFromAllocator(mpAllocator, sizeof(textinput::InputForm)))
                    textinput::InputForm(this, mpMultiArcResourceAccessor, "fs_VK_textBox_a.brlyt", mpEventObserver, "WiiBitmapFontType1.brfnt");
            }
            textinput::InputForm* Manager::createBigTextInputForm() {
                return new (MEMAllocFromAllocator(mpAllocator, sizeof(textinput::InputForm)))
                    textinput::InputForm(this, mpMultiArcResourceAccessor, "fs_VK_textBox_b.brlyt", mpEventObserver, "WiiBitmapFontType1.brfnt");
            }
            Background* Manager::createBG() {
                return new (MEMAllocFromAllocator(mpAllocator, sizeof(Background)))
                    Background(mpMultiArcResourceAccessor, "fs_VK_bg_a.brlyt", mpEventObserver);
            }
            void Manager::configDefault() {
                meConfigType = CT_Default;
                mpPCKeyboard = mpDefaultPCKeyboard;
                mpCellPhoneKeyboard = mpDefaultCellPhoneKeyboard;
                mpInputForm = mpDefaultInputForm;
                mpCandidateBox = mpDefaultCandidateBox;
                mpToolBar = mpDefaultToolBar;
                mpPredictLanguageDialog = mpDefaultPredictLanguageDialog;
                mpSignWindow = mpDefaultSignWindow;
                textinput::Manager::init();

                mpToolBar->setQwerty(true);
                mpInputForm->enableSpaceByRight(false);
                mpInputForm->doWordWrap(true);
                if (meDestination != DST_US && meDestination != DST_EU) {
                    mpInputForm->doWordWrap(false);
                }
                mpInputForm->dirtyCacheAll();
            }
            void Manager::configNumeric() {
                meConfigType = CT_Numeric;
                mpPCKeyboard = mpDefaultPCKeyboard;
                mpCellPhoneKeyboard = mpDefaultCellPhoneKeyboard;
                mpInputForm = mpBigTextInputForm;
                mpCandidateBox = mpDefaultCandidateBox;
                mpToolBar = mpDefaultToolBar;
                mpPredictLanguageDialog = mpDefaultPredictLanguageDialog;
                mpSignWindow = mpDefaultSignWindow;
                textinput::Manager::init();

                mpToolBar->setQwerty(false);
                mpToolBar->enableKeytopChange(false);
                mpCellPhoneKeyboard->doNumericMode(true);
                mpCellPhoneKeyboard->setLineFeedButton(false);
                mpCandidateBox->setActive(false);
                mpCellPhoneKeyboard->setPredictLanguageButton(false);
                mpPCKeyboard->setPredictLanguageButton(false);
                mpInputForm->doWordWrap(false);
                mpInputForm->enableSpaceByRight(false);
                mpInputForm->dirtyCacheAll();
            }
            void Manager::configNumericWithSeparator() {
                configNumeric();
                meConfigType = CT_NumericWithSeparator;
                mpInputForm->visibleSeparator(true);
            }
            void Manager::configLetter() {
                meConfigType = CT_Letter;
                mpPCKeyboard = mpDefaultPCKeyboard;
                mpCellPhoneKeyboard = mpDefaultCellPhoneKeyboard;
                mpInputForm = mpMemoInputForm;
                mpCandidateBox = mpDefaultCandidateBox;
                mpToolBar = mpDefaultToolBar;
                mpPredictLanguageDialog = mpDefaultPredictLanguageDialog;
                mpSignWindow = mpDefaultSignWindow;
                textinput::Manager::init();

                Language lang = mpToolBar->getLanguage();
                const wchar_t* okCaption = langindependent::cLanguageIndependentString[langindependent::LANG_STRID_OK][lang];
                const wchar_t* cancelCaption = langindependent::cLanguageIndependentString[langindependent::LANG_STRID_BACK][lang];
                mpToolBar->setOKButtonVisible(true);
                mpToolBar->setOKButtonCaption(okCaption);
                mpToolBar->setCancelButtonCaption(cancelCaption);

                mpInputForm->doWordWrap(true);
                mpInputForm->enableSpaceByRight(true);
                if (meDestination != DST_US && meDestination != DST_EU) {
                    mpInputForm->doWordWrap(false);
                }
                reflectSaveData();
                limitStringLength(0x100);
                limitRowNum(0x10);
                sMemoFormOffsetYRange.shown = 145.0f;
                mpInputForm->dirtyCacheAll();
            }
            void Manager::configPhotoLetter() {
                meConfigType = CT_PhotoLetter;
                mpPCKeyboard = mpDefaultPCKeyboard;
                mpCellPhoneKeyboard = mpDefaultCellPhoneKeyboard;
                mpInputForm = mpLetterInputForm;
                mpCandidateBox = mpDefaultCandidateBox;
                mpToolBar = mpDefaultToolBar;
                mpPredictLanguageDialog = mpDefaultPredictLanguageDialog;
                mpSignWindow = mpDefaultSignWindow;
                textinput::Manager::init();

                mpToolBar->setOKButtonVisible(true);

                const wchar_t* okCaption = langindependent::cLanguageIndependentString[langindependent::LANG_STRID_OK][mpToolBar->getLanguage()];
                mpToolBar->setOKButtonCaption(okCaption);

                const wchar_t* cancelCaption =
                    langindependent::cLanguageIndependentString[langindependent::LANG_STRID_BACK][mpToolBar->getLanguage()];
                mpToolBar->setCancelButtonCaption(cancelCaption);

                mpInputForm->doWordWrap(true);
                mpInputForm->enableSpaceByRight(true);
                if (meDestination != DST_US && meDestination != DST_EU) {
                    mpInputForm->doWordWrap(false);
                }
                reflectSaveData();
                limitStringLength(0x100);
                limitRowNum(0x10);
                sMemoFormOffsetYRange.shown = 151.0f;
                mpInputForm->dirtyCacheAll();
            }
            void Manager::configNormalWithoutLineFeed() {
                configDefault();
                meConfigType = CT_NormalWithoutLineFeed;

                mpCellPhoneKeyboard->setLineFeedButton(false);
                mpPCKeyboard->setLineFeedButton(false);

                mpCandidateBox->setActive(false);
                mpCellPhoneKeyboard->setPredictLanguageButton(false);
                mpPCKeyboard->setPredictLanguageButton(false);
                mpCellPhoneKeyboard->setSignWindowButton(false);
                mpPCKeyboard->setSignWindowButton(false);

                mpInputForm->doWordWrap(false);
                mpInputForm->enableSpaceByRight(false);
            }
            void Manager::configNormalBigTextWithoutLineFeed() {
                configDefault();

                mpInputForm = mpBigTextInputForm;
                textinput::Manager::init();
                meConfigType = CT_NormalBigTextWithoutLineFeed;

                mpCellPhoneKeyboard->setLineFeedButton(false);
                mpPCKeyboard->setLineFeedButton(false);

                mpCandidateBox->setActive(false);

                mpCellPhoneKeyboard->setPredictLanguageButton(false);
                mpPCKeyboard->setPredictLanguageButton(false);
                mpToolBar->enableKeytopChange(true);
                mpToolBar->setQwerty(true);
                mpCellPhoneKeyboard->setSignWindowButton(false);
                mpPCKeyboard->setSignWindowButton(false);

                mpInputForm->doWordWrap(false);
                mpInputForm->enableSpaceByRight(false);

                mpInputForm->dirtyCacheAll();
            }
            void Manager::configOnlyQwertyWithoutLineFeedAndSign() {
                meConfigType = CT_OnlyQwertyWithoutLineFeedAndSign;
                mpPCKeyboard = mpDefaultPCKeyboard;
                mpCellPhoneKeyboard = mpDefaultCellPhoneKeyboard;
                mpInputForm = mpDefaultInputForm;
                mpCandidateBox = mpDefaultCandidateBox;
                mpToolBar = mpDefaultToolBar;
                mpPredictLanguageDialog = mpDefaultPredictLanguageDialog;
                mpSignWindow = mpDefaultSignWindow;
                textinput::Manager::init();

                mpToolBar->setQwerty(true);
                mpPCKeyboard->onlyQwerty(true);
                mpToolBar->enableKeytopChange(false);

                mpPCKeyboard->setLineFeedButton(false);
                mpCellPhoneKeyboard->setLineFeedButton(false);

                mpCandidateBox->setActive(false);

                mpCellPhoneKeyboard->setPredictLanguageButton(false);
                mpPCKeyboard->setPredictLanguageButton(false);
                mpCellPhoneKeyboard->setSignWindowButton(false);
                mpPCKeyboard->setSignWindowButton(false);

                mpInputForm->doWordWrap(false);
                mpInputForm->enableSpaceByRight(false);

                mpInputForm->dirtyCacheAll();
            }
            void Manager::configOnlyQwertyBigTextWithoutLineFeedAndSign() {
                meConfigType = CT_OnlyQwertyBigTextWithoutLineFeedAndSign;
                mpPCKeyboard = mpDefaultPCKeyboard;
                mpCellPhoneKeyboard = mpDefaultCellPhoneKeyboard;
                mpInputForm = mpBigTextInputForm;
                mpCandidateBox = mpDefaultCandidateBox;
                mpToolBar = mpDefaultToolBar;
                mpPredictLanguageDialog = mpDefaultPredictLanguageDialog;
                mpSignWindow = mpDefaultSignWindow;
                textinput::Manager::init();

                mpToolBar->setQwerty(true);
                mpPCKeyboard->onlyQwerty(true);
                mpToolBar->enableKeytopChange(false);

                mpPCKeyboard->setLineFeedButton(false);
                mpCellPhoneKeyboard->setLineFeedButton(false);

                mpCandidateBox->setActive(false);

                mpCellPhoneKeyboard->setPredictLanguageButton(false);
                mpPCKeyboard->setPredictLanguageButton(false);
                mpCellPhoneKeyboard->setSignWindowButton(false);
                mpPCKeyboard->setSignWindowButton(false);

                mpInputForm->doWordWrap(false);
                mpInputForm->enableSpaceByRight(false);

                mpInputForm->dirtyCacheAll();
            }
            void Manager::configNumericWithDot() {
                configNumeric();
                meConfigType = CT_NumericWithDot;
                mpCellPhoneKeyboard->doNumericWithDotMode(true);
            }
            void Manager::configNumericBigTextWithDot() {
                configNumericWithDot();
                meConfigType = CT_NumericBigTextWithDot;
            }
            void Manager::configNormalBigTextWithoutLineFeedWithSign() {
                configDefault();
                mpInputForm = mpBigTextInputForm;
                textinput::Manager::init();
                meConfigType = CT_NormalBigTextWithoutLineFeedWithSign;

                mpCellPhoneKeyboard->setLineFeedButton(false);
                mpPCKeyboard->setLineFeedButton(false);

                mpCandidateBox->setActive(false);
                mpCellPhoneKeyboard->setPredictLanguageButton(false);
                mpPCKeyboard->setPredictLanguageButton(false);

                mpToolBar->enableKeytopChange(true);
                mpToolBar->setQwerty(true);

                mpCellPhoneKeyboard->setSignWindowButton(true);
                mpPCKeyboard->setSignWindowButton(true);

                mpInputForm->doWordWrap(false);
                mpInputForm->enableSpaceByRight(false);

                mpInputForm->dirtyCacheAll();
            }
            void Manager::configNormalWithoutLineFeedWithSign() {
                configDefault();
                textinput::Manager::init();
                // @bug should be CT_NormalWithoutLineFeedWithSign
                meConfigType = CT_NormalBigTextWithoutLineFeedWithSign;

                mpCellPhoneKeyboard->setLineFeedButton(false);
                mpPCKeyboard->setLineFeedButton(false);

                mpCandidateBox->setActive(false);
                mpCellPhoneKeyboard->setPredictLanguageButton(false);
                mpPCKeyboard->setPredictLanguageButton(false);

                mpToolBar->enableKeytopChange(true);
                mpToolBar->setQwerty(true);

                mpCellPhoneKeyboard->setSignWindowButton(true);
                mpPCKeyboard->setSignWindowButton(true);

                mpInputForm->doWordWrap(false);
                mpInputForm->enableSpaceByRight(false);

                mpInputForm->dirtyCacheAll();
            }
            void Manager::configPredictWithoutLineFeed() {
                configDefault();
                meConfigType = CT_PredictWithoutLineFeed;

                mpCellPhoneKeyboard->setLineFeedButton(false);
                mpPCKeyboard->setLineFeedButton(false);
            }
            void Manager::configPredictBigText() {
                configPredictWithoutLineFeed();
                meConfigType = CT_PredictBigText;
                mpInputForm = mpBigTextInputForm;
                textinput::Manager::init();
            }

            void Manager::start() {
                switch (meConfigType) {
                    case CT_Letter:
                    case CT_PhotoLetter:
                        ((MemoInputForm*)mpInputForm)->open();
                        break;
                    default:
                        break;
                }
            }
            void Manager::end() {
                switch (meConfigType) {
                    case CT_Letter:
                    case CT_PhotoLetter:
                        ((MemoInputForm*)mpInputForm)->close();
                        break;
                    default:
                        break;
                }
            }
            void Manager::setSaveData() {
                mMemoSetting.uRevisionAndType = mpToolBar->isQwerty() | 0x10;
                mMemoSetting.uDictionary = mpInputForm->getPredictMode();
                mMemoSetting.uPredictOnOff = mpCandidateBox->isOn();
                mMemoSetting.uSignPage = mpSignWindow->getPage();
                mMemoSetting.uKeitaiUpperCaseJP = mpCellPhoneKeyboard->isUpperCase();
                mMemoSetting.uKeitaiInputMode = mpCellPhoneKeyboard->getInputMode();
                mMemoSetting.uQwertyABC = mpPCKeyboard->isABC();
                mMemoSetting.uReserve2 = 0;

                mMemoSetting.uABCInputMode = mpPCKeyboard->getKeyState()->getABCInputModeInternal();
                mMemoSetting.uAIUInputMode = mpPCKeyboard->getKeyState()->getAIUInputModeInternal();
                mMemoSetting.uNumLockOff = !(input::HKBManager::getInstance().GetModifierState() & KBD_HID_MOD_NUM_LOCK);
                mMemoSetting.uReserve3 = 0;
                mMemoSetting.uReserve4 = 0;
            }
            void Manager::reflectSaveData() {
                switch ((mMemoSetting.uRevisionAndType >> 4) & 0xF) {
                    case 1:
                        reflectSaveDataRev1();
                        break;
                    case 0:
                    default:
                        reflectSaveDataDefault();
                        break;
                }
            }
            void Manager::reflectSaveDataRev1() {
                if ((mMemoSetting.uRevisionAndType & 1) == 1) {
                    mpToolBar->setQwerty(true);
                } else {
                    mpToolBar->setQwerty(false);
                }

                mpSignWindow->setPage(mMemoSetting.uSignPage);

                if (!mMemoSetting.uPredictOnOff) {
                    mpCandidateBox->turnOff();
                } else {
                    mpCandidateBox->turnOn();
                }
                if (mMemoSetting.uDictionary != 0xfa) {
                    mpInputForm->setPredictMode((InputForm::PredictMode)mMemoSetting.uDictionary);
                }

                if (meLanguage == JP) {
                    mpPCKeyboard->setInputModeJP(mMemoSetting.uQwertyABC, mMemoSetting.uABCInputMode, mMemoSetting.uAIUInputMode);
                } else if (meLanguage == CN || meLanguage == KR) {
                    mpPCKeyboard->setInputModeCK(mMemoSetting.uABCInputMode);
                }
                mpCellPhoneKeyboard->setUpperCaseJP(mMemoSetting.uKeitaiUpperCaseJP);
                mpCellPhoneKeyboard->setInputMode((CellPhoneKeyboard::InputMode)mMemoSetting.uKeitaiInputMode);
                mpCandidateBox->checkValidation();

                input::HKBManager::getInstance().SetModifierState(!mMemoSetting.uNumLockOff ? KBD_HID_MOD_NUM_LOCK : 0, KBD_HID_MOD_NUM_LOCK);
            }
            void Manager::reflectSaveDataDefault() {
                mpToolBar->setQwerty(true);

                mpSignWindow->setPage(0);

                if (meLanguage == JP) {
                    mpCandidateBox->turnOn();
                } else {
                    mpCandidateBox->turnOff();
                }
                if (meLanguage == JP) {
                    mpPCKeyboard->setInputModeJP(false, 1, 0);
                } else if (meLanguage == CN || meLanguage == KR) {
                    mpPCKeyboard->setInputModeCK(1);
                }

                mpCellPhoneKeyboard->setUpperCaseJP(true);
                mpCellPhoneKeyboard->setInputMode(CellPhoneKeyboard::INPUT_MODE_ABC_UPPER);
                mpCandidateBox->checkValidation();

                input::HKBManager::getInstance().SetModifierState(KBD_HID_MOD_NUM_LOCK, KBD_HID_MOD_NUM_LOCK);
            }
            void Manager::SetFont(nw4r::lyt::FontRefLink* fontLink) {
                textinput::Manager::SetFont(fontLink);

                const nw4r::ut::Font& font = *fontLink->GetFont();
                if (mpBigTextInputForm != NULL)
                    mpBigTextInputForm->SetFont(font);
                if (mpMemoInputForm != NULL)
                    mpMemoInputForm->SetFont(font);
                if (mpLetterInputForm != NULL)
                    mpLetterInputForm->SetFont(font);
            }

            void DispMemoState::create() {
            }
            void DispMemoState::init() {
                switch (mpManager->getConfigType()) {
                    case Manager::CT_Letter:
                    case Manager::CT_PhotoLetter:
                        break;

                    default:
                        break;
                }
            }
            void DispMemoState::calc() {
                switch (mpManager->getConfigType()) {
                    case Manager::CT_Letter:
                    case Manager::CT_PhotoLetter:
                        InputForm()->calc();
                        break;

                    default:
                        break;
                }
            }
            void DispMemoState::draw() {
            }
            void DispMemoState::memoDraw() {
                if (mpManager->getConfigType() == Manager::CT_Letter || mpManager->getConfigType() == Manager::CT_PhotoLetter) {
                    InputForm()->draw();
                }
            }
            bool DispMemoState::updateInput(int chan, f32 x, f32 y, u32 trig, u32 hold, u32 release) {
                switch (mpManager->getConfigType()) {
                    case Manager::CT_Letter:
                    case Manager::CT_PhotoLetter: {
                        InputForm();
                        nw4rmanager::TiEventHandler::Input inputData = {chan, x, y, trig, hold, release};
                        return InputForm()->updateInput(chan, x, y, trig, hold, release, &inputData);
                    }
                    default:
                        return false;
                }
            }
            bool DispMemoState::updateInput(input::HKBManager& hkbManager) {
                switch (mpManager->getConfigType()) {
                    case Manager::CT_Letter:
                    case Manager::CT_PhotoLetter:
                        InputForm();
                        return InputForm()->updateInput(hkbManager);

                    default:
                        return false;
                }
            }
            void DispMemoState::start() {
                switch (mpManager->getConfigType()) {
                    case Manager::CT_Letter:
                    case Manager::CT_PhotoLetter:
                        ((MemoInputForm*)InputForm())->setEditMode(InputForm::EM_Disp);
                        InputForm()->getLayout()->GetRootPane()->SetTranslate(nw4r::math::VEC2(0.0f, sMemoFormOffsetYRange.hidden));
                        InputForm()->getLayout()->GetRootPane()->SetAlpha(0xFF);
                        break;

                    default:
                        InputForm()->getLayout()->GetRootPane()->SetTranslate(nw4r::math::VEC2(0.0f, sOffsetYRange.hidden));
                        InputForm()->getLayout()->GetRootPane()->SetAlpha(sAlphaRange.hidden);
                        break;
                }
                PCKeyboard()->getLayout()->GetRootPane()->SetTranslate(nw4r::math::VEC2(0.0f, sOffsetYRange.hidden));
                CellPhoneKeyboard()->getLayout()->GetRootPane()->SetTranslate(nw4r::math::VEC2(0.0f, sOffsetYRange.hidden));
                CandidateBox()->getLayout()->GetRootPane()->SetTranslate(nw4r::math::VEC2(0.0f, sOffsetYRange.hidden));
                ToolBar()->getDownArea()->SetTranslate(nw4r::math::VEC2(0.0f, sOffsetYRange.hidden / 3.0f));
                ToolBar()->getUpArea()->SetTranslate(nw4r::math::VEC2(0.0f, -sOffsetYRange.hidden / 3.0f));

                BG()->getLayout()->GetRootPane()->SetTranslate(nw4r::math::VEC2(0.0f, 0.0f));

                PCKeyboard()->getLayout()->GetRootPane()->SetAlpha(sAlphaRange.hidden);
                CellPhoneKeyboard()->getLayout()->GetRootPane()->SetAlpha(sAlphaRange.hidden);
                CandidateBox()->getLayout()->GetRootPane()->SetAlpha(sAlphaRange.hidden);
                ToolBar()->getDownArea()->SetAlpha(sAlphaRange.hidden);
                ToolBar()->getUpArea()->SetAlpha(sAlphaRange.hidden);
                BG()->getLayout()->GetRootPane()->SetAlpha(sAlphaRange.hidden);
            }

            void AppearMemoState::create() {
            }
            void AppearMemoState::init() {
            }
            void AppearMemoState::calc() {
                InputForm()->calc();
                if (ToolBar()->isQwerty()) {
                    PCKeyboard()->calc();
                } else {
                    CellPhoneKeyboard()->calc();
                }
                if (CandidateBox()->isActive()) {
                    CandidateBox()->calc();
                }
                ToolBar()->calc();
                BG()->calc();

                if (30.0f <= mfFrameCount) {
                    mpManager->changeState(Manager::STL_Transition);
                }

                f32 yOffs = util::hermiteInterporation(mfFrameCount, 0.0f, sOffsetYRange.hidden, 0.0f, 30.0f, sOffsetYRange.shown, 0.0f);
                PCKeyboard()->getLayout()->GetRootPane()->SetTranslate(nw4r::math::VEC2(0.0f, yOffs));
                CellPhoneKeyboard()->getLayout()->GetRootPane()->SetTranslate(nw4r::math::VEC2(0.0f, yOffs));
                CandidateBox()->getLayout()->GetRootPane()->SetTranslate(nw4r::math::VEC2(0.0f, yOffs));
                ToolBar()->getDownArea()->SetTranslate(nw4r::math::VEC2(0.0f, yOffs / 3.0f));
                ToolBar()->getUpArea()->SetTranslate(nw4r::math::VEC2(0.0f, -yOffs / 3.0f));

                BG()->getLayout()->GetRootPane()->SetTranslate(nw4r::math::VEC2(0.0f, 0.0f));

                int alpha = util::hermiteInterporation(mfFrameCount, 0.0f, sAlphaRange.hidden, 0.0f, 30.0f, sAlphaRange.shown, 0.0f);
                PCKeyboard()->getLayout()->GetRootPane()->SetAlpha(alpha);
                CellPhoneKeyboard()->getLayout()->GetRootPane()->SetAlpha(alpha);
                CandidateBox()->getLayout()->GetRootPane()->SetAlpha(alpha);
                ToolBar()->getDownArea()->SetAlpha(alpha);
                // ToolBar()->getUpArea()->SetAlpha(alpha);
                BG()->getLayout()->GetRootPane()->SetAlpha(alpha);

                switch (mpManager->getConfigType()) {
                    case Manager::CT_Letter:
                    case Manager::CT_PhotoLetter: {
                        f32 letterYOffs = util::hermiteInterporation(mfFrameCount, 0.0f, sMemoFormOffsetYRange.hidden, 0.0f, 30.0f,
                                                                     sMemoFormOffsetYRange.shown, 0.0f);
                        InputForm()->getLayout()->GetRootPane()->SetTranslate(nw4r::math::VEC2(0.0f, letterYOffs));
                        InputForm()->getLayout()->GetRootPane()->SetAlpha(0xFF);

                        MemoInputForm* form = (MemoInputForm*)InputForm();
                        f32 scroll = util::hermiteInterporation(mfFrameCount, 0.0f, form->getScrollFrom(), 0.0f, 30.0f, form->getScrollTo(), 0.0f);
                        form->setScroll(scroll);
                        break;
                    }

                    default:
                        InputForm()->getLayout()->GetRootPane()->SetTranslate(nw4r::math::VEC2(0.0f, yOffs));
                        InputForm()->getLayout()->GetRootPane()->SetAlpha(alpha);
                        break;
                }

                mfFrameCount += 1.0f;
            }
            void AppearMemoState::draw() {
                if (mpManager->getConfigType() != Manager::CT_Letter && mpManager->getConfigType() != Manager::CT_PhotoLetter) {
                    BG()->draw();
                }
                ToolBar()->draw();

                if (mpManager->getConfigType() != Manager::CT_Letter && mpManager->getConfigType() != Manager::CT_PhotoLetter) {
                    InputForm()->draw();
                }

                if (CandidateBox()->isActive()) {
                    CandidateBox()->draw();
                }

                if (ToolBar()->isQwerty()) {
                    PCKeyboard()->draw();
                } else {
                    CellPhoneKeyboard()->draw();
                }
            }
            void AppearMemoState::memoDraw() {
                if (mpManager->getConfigType() == Manager::CT_Letter || mpManager->getConfigType() == Manager::CT_PhotoLetter) {
                    InputForm()->draw();
                }
            }
            bool AppearMemoState::updateInput(int chan, f32 x, f32 y, u32 trig, u32 hold, u32 release) {
                return false;
            }
            bool AppearMemoState::updateInput(input::HKBManager& hkbManager) {
                return false;
            }
            void AppearMemoState::start() {
                mfFrameCount = 0.0f;
                switch (mpManager->getConfigType()) {
                    case Manager::CT_Letter:
                    case Manager::CT_PhotoLetter:
                        ((MemoInputForm*)InputForm())->setEditMode(InputForm::EM_Appear);
                        break;

                    default:
                        break;
                }
            }

            void EditMemoState::create() {
            }
            void EditMemoState::init() {
            }
            void EditMemoState::calc() {
                if (ToolBar()->isQwerty()) {
                    PCKeyboard()->calc();
                } else {
                    CellPhoneKeyboard()->calc();
                }

                ToolBar()->calc();

                if (CandidateBox()->isActive()) {
                    CandidateBox()->calc();
                }

                InputForm()->calc();

                if (PredictLanguageSelectDialog()->isActive()) {
                    PredictLanguageSelectDialog()->calc();
                }

                if (SignKeyboard()->isActive()) {
                    SignKeyboard()->calc();
                }

                if (mpManager->getConfigType() != Manager::CT_Letter && mpManager->getConfigType() != Manager::CT_PhotoLetter) {
                    BG()->calc();
                }
            }
            void EditMemoState::draw() {
                GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);

                if (mpManager->getConfigType() != Manager::CT_Letter && mpManager->getConfigType() != Manager::CT_PhotoLetter) {
                    BG()->draw();
                }
                ToolBar()->draw();

                if (mpManager->getConfigType() != Manager::CT_Letter && mpManager->getConfigType() != Manager::CT_PhotoLetter) {
                    InputForm()->draw();
                }

                if (CandidateBox()->isActive()) {
                    CandidateBox()->draw();
                }

                if (ToolBar()->isQwerty()) {
                    PCKeyboard()->draw();
                } else {
                    CellPhoneKeyboard()->draw();
                }

                if (PredictLanguageSelectDialog()->isActive()) {
                    PredictLanguageSelectDialog()->draw();
                }

                if (SignKeyboard()->isActive()) {
                    SignKeyboard()->draw();
                }
            }
            void EditMemoState::memoDraw() {
                if (mpManager->getConfigType() == Manager::CT_Letter || mpManager->getConfigType() == Manager::CT_PhotoLetter) {
                    InputForm()->draw();
                }
            }
            bool EditMemoState::updateInput(int chan, f32 x, f32 y, u32 trig, u32 hold, u32 release) {
                bool isQwerty = ToolBar()->isQwerty();
                nw4rmanager::TiEventHandler::Input inputData = {chan, x, y, trig, hold, release};
                HWKeyboard()->updateInput(chan, x, y, trig, hold, release, &inputData);

                if (PredictLanguageSelectDialog()->isActive()) {
                    return PredictLanguageSelectDialog()->updateInput(chan, x, y, trig, hold, release, &inputData);
                }

                InputForm()->updateInputCommon(chan, trig, hold, release, &inputData);

                if (SignKeyboard()->isActive()) {
                    return SignKeyboard()->updateInput(chan, x, y, trig, hold, release, &inputData);
                }

                bool result;
                bool keyboardRes;
                bool toolbarRes;
                bool candidateBoxRes;
                bool inputFormRes;
                if (isQwerty) {
                    keyboardRes = PCKeyboard()->updateInput(chan, x, y, trig, hold, release, &inputData);
                } else {
                    keyboardRes = CellPhoneKeyboard()->updateInput(chan, x, y, trig, hold, release, &inputData);
                }

                toolbarRes = ToolBar()->updateInput(chan, x, y, trig, hold, release, &inputData);

                candidateBoxRes = false;
                if (CandidateBox()->isActive()) {
                    candidateBoxRes = CandidateBox()->updateInput(chan, x, y, trig, hold, release, &inputData);
                }

                inputFormRes = false;
                if (!candidateBoxRes) {
                    inputFormRes = InputForm()->updateInput(chan, x, y, trig, hold, release, &inputData);
                } else {
                    // NOTE: Probably some macro somewhere? This is INFINITY.
                    InputForm()->updateInput(chan, 1.0f / 0.0f, 1.0f / 0.0f, trig, hold, release, &inputData);
                }

                result = toolbarRes | candidateBoxRes | inputFormRes | keyboardRes;

                if (isQwerty != ToolBar()->isQwerty()) {
                    InputForm()->onCommand(CommandReceiver::CMD_CONFIRM_INPUT, NULL);
                    CandidateBox()->checkValidation();

                    if (ToolBar()->isQwerty()) {
                        PCKeyboard()->onActive();
                    } else {
                        CellPhoneKeyboard()->onActive();
                    }
                }
                return result;
            }
            bool EditMemoState::updateInput(input::HKBManager& hkbManager) {
                bool isQwerty = ToolBar()->isQwerty();

                if (PredictLanguageSelectDialog()->isActive()) {
                    return false;
                }

                HWKeyboard()->updateInput(hkbManager);
                if (SignKeyboard()->isActive()) {
                    return SignKeyboard()->updateInput(hkbManager);
                }

                bool result;
                if (isQwerty) {
                    result = PCKeyboard()->updateInput(hkbManager);
                } else {
                    result = CellPhoneKeyboard()->updateInput(hkbManager);
                }

                if (isQwerty != ToolBar()->isQwerty()) {
                    InputForm()->onCommand(CommandReceiver::CMD_CONFIRM_INPUT, NULL);
                    CandidateBox()->checkValidation();

                    if (ToolBar()->isQwerty()) {
                        PCKeyboard()->onActive();
                    } else {
                        CellPhoneKeyboard()->onActive();
                    }
                }
                return result;
            }
            void EditMemoState::start() {
                if (mpManager->getConfigType() == Manager::CT_Letter || mpManager->getConfigType() == Manager::CT_PhotoLetter) {
                    ((MemoInputForm*)InputForm())->setEditMode(InputForm::EM_Edit);
                    InputForm()->getLayout()->GetRootPane()->SetTranslate(nw4r::math::VEC2(0.0f, sMemoFormOffsetYRange.shown));
                    InputForm()->getLayout()->GetRootPane()->SetAlpha(0xFF);
                } else {
                    InputForm()->getLayout()->GetRootPane()->SetTranslate(nw4r::math::VEC2(0.0f, sOffsetYRange.shown));
                    InputForm()->getLayout()->GetRootPane()->SetAlpha(sAlphaRange.shown);
                }
                PCKeyboard()->getLayout()->GetRootPane()->SetTranslate(nw4r::math::VEC2(0.0f, sOffsetYRange.shown));
                CellPhoneKeyboard()->getLayout()->GetRootPane()->SetTranslate(nw4r::math::VEC2(0.0f, sOffsetYRange.shown));
                CandidateBox()->getLayout()->GetRootPane()->SetTranslate(nw4r::math::VEC2(0.0f, sOffsetYRange.shown));
                ToolBar()->getDownArea()->SetTranslate(nw4r::math::VEC2(0.0f, sOffsetYRange.shown / 3.0f));
                ToolBar()->getUpArea()->SetTranslate(nw4r::math::VEC2(0.0f, -sOffsetYRange.shown / 3.0f));

                BG()->getLayout()->GetRootPane()->SetTranslate(nw4r::math::VEC2(0.0f, 0.0f));

                PCKeyboard()->getLayout()->GetRootPane()->SetAlpha(sAlphaRange.shown);
                CellPhoneKeyboard()->getLayout()->GetRootPane()->SetAlpha(sAlphaRange.shown);
                CandidateBox()->getLayout()->GetRootPane()->SetAlpha(sAlphaRange.shown);
                ToolBar()->getDownArea()->SetAlpha(sAlphaRange.shown);
                ToolBar()->getUpArea()->SetAlpha(sAlphaRange.shown);
                BG()->getLayout()->GetRootPane()->SetAlpha(sAlphaRange.shown);

                PCKeyboard()->onActive();
                CellPhoneKeyboard()->onActive();
                if (ToolBar()->isQwerty()) {
                    PCKeyboard()->onActive();
                } else {
                    CellPhoneKeyboard()->onActive();
                }
            }

            void DisappearMemoState::calc() {
                if (30.0f <= mfFrameCount) {
                    mpManager->changeState(Manager::STL_Transition);
                }

                InputForm()->calc();

                f32 yOffs = util::hermiteInterporation(mfFrameCount, 0.0f, sOffsetYRange.shown, 0.0f, 30.0f, sOffsetYRange.hidden, 0.0f);
                PCKeyboard()->getLayout()->GetRootPane()->SetTranslate(nw4r::math::VEC2(0.0f, yOffs));
                CellPhoneKeyboard()->getLayout()->GetRootPane()->SetTranslate(nw4r::math::VEC2(0.0f, yOffs));
                CandidateBox()->getLayout()->GetRootPane()->SetTranslate(nw4r::math::VEC2(0.0f, yOffs));
                ToolBar()->getDownArea()->SetTranslate(nw4r::math::VEC2(0.0f, yOffs / 3.0f));
                ToolBar()->getUpArea()->SetTranslate(nw4r::math::VEC2(0.0f, -yOffs / 3.0f));

                BG()->getLayout()->GetRootPane()->SetTranslate(nw4r::math::VEC2(0.0f, 0.0f));

                int alpha = util::hermiteInterporation(mfFrameCount, 0.0f, sAlphaRange.shown, 0.0f, 30.0f, sAlphaRange.hidden, 0.0f);
                PCKeyboard()->getLayout()->GetRootPane()->SetAlpha(alpha);
                CellPhoneKeyboard()->getLayout()->GetRootPane()->SetAlpha(alpha);
                CandidateBox()->getLayout()->GetRootPane()->SetAlpha(alpha);
                ToolBar()->getDownArea()->SetAlpha(alpha);
                ToolBar()->getUpArea()->SetAlpha(alpha);
                BG()->getLayout()->GetRootPane()->SetAlpha(alpha);

                switch (mpManager->getConfigType()) {
                    case Manager::CT_Letter:
                    case Manager::CT_PhotoLetter: {
                        f32 letterYOffs = util::hermiteInterporation(mfFrameCount, 0.0f, sMemoFormOffsetYRange.shown, 0.0f, 30.0f,
                                                                     sMemoFormOffsetYRange.hidden, 0.0f);
                        InputForm()->getLayout()->GetRootPane()->SetTranslate(nw4r::math::VEC2(0.0f, letterYOffs));
                        InputForm()->getLayout()->GetRootPane()->SetAlpha(0xFF);
                        break;
                    }

                    default:
                        InputForm()->getLayout()->GetRootPane()->SetTranslate(nw4r::math::VEC2(0.0f, yOffs));
                        InputForm()->getLayout()->GetRootPane()->SetAlpha(alpha);
                        break;
                }

                mfFrameCount += 1.0f;
            }
            void DisappearMemoState::start() {
                mfFrameCount = 0.0f;
                switch (mpManager->getConfigType()) {
                    case Manager::CT_Letter:
                    case Manager::CT_PhotoLetter:
                        ((MemoInputForm*)InputForm())->setEditMode(InputForm::EM_Disappear);
                        mpManager->setSaveData();
                        break;

                    default:
                        InputForm()->onClose();
                        break;
                }
            }
        }  // namespace memo
    }  // namespace extend
}  // namespace textinput
