#include "keyboard/tiCellPhone.h"

#include "keyboard/tiManager.h"
#include "keyboard/tiPredictLang.h"
#include "keyboard/tiSignWindow.h"

#include <new>
#include <revolution/kbd/hidtypes.h>

namespace textinput {
    namespace keyboard {
        namespace cellphonetype {
            typedef struct {
                inputform::Base::PredictMode predictMode;  // 0x0
                bool unk_0x4;                              // 0x4
            } GetPredictModeCmdData;
            typedef struct {
                u32 unk_0x0;  // 0x0
            } Command18Data;
            // typedef struct {
            //     bool unk_0x0;  // 0x0
            // } Command19Data;
            typedef struct {
                const char* paneName;
                bool wasButtonB;  // 0x4
                bool unk_0x5;     // 0x5
            } OnKeyData;

            struct ForcedName {
            public:
                ForcedName(const char* forcedName) : mpszName(forcedName) {}

                const char* mpszName;
            };
            typedef struct PaneNameNormalAnimationKey {
                char name[20];           // 0x00
                const char* forcedName;  // 0x14
            } PaneNameNormalAnimationKey;

            // clang-format off
            const wchar_t* csszPredictLanguage[] = {L"", L"", L"Eng", L"Fra", L"Esp", L"EN", L"DE", L"FR", L"ES", L"IT", L"NL", L"CN", L"KR"};
            const char* csPaneNameNormalKey[] = {
                "B_CPkey_00", "B_CPkey_01", "B_CPkey_02", "B_CPkey_03",
                "B_CPkey_04", "B_CPkey_05", "B_CPkey_06", "B_CPkey_07",
                "B_CPkey_08", "B_CPkey_09", "B_CPkey_10", "B_CPkey_11",
                "B_CPkey_LF", "B_CPkey_DELETE",
                "B_othersBT_JP", "B_othersBT_EU", "B_spaceBT_JP",
                "B_ChngTag_00", "B_ChngTag_01", "B_ChngTag_02", "B_ChngTag_03",
                "B_SGNkey_close", "B_SGNkey_prev", "B_SGNkey_next",
                "B_CPkey_Prdc_JP", "B_prdcModeBT_EU",
            };

            const char *baseCellPhoneKeyName = "W_CPkey_00";
            const char *baseChngTagName = "W_ChngTag_00";
            const char *baseOthersName = "W_othersBT_EU";
            PaneNameNormalAnimationKey csPaneNameNormalAnimationKey[] = {
                {"W_CPkey_00", NULL}, {"W_CPkey_01", baseCellPhoneKeyName}, {"W_CPkey_02", baseCellPhoneKeyName}, {"W_CPkey_03", baseCellPhoneKeyName},
                {"W_CPkey_04", baseCellPhoneKeyName}, {"W_CPkey_05", baseCellPhoneKeyName}, {"W_CPkey_06", baseCellPhoneKeyName}, {"W_CPkey_07", baseCellPhoneKeyName},
                {"W_CPkey_08", baseCellPhoneKeyName}, {"W_CPkey_09", baseCellPhoneKeyName}, {"W_CPkey_10", baseCellPhoneKeyName}, {"W_CPkey_11", baseCellPhoneKeyName},
                {"W_CPkey_LF", baseCellPhoneKeyName}, {"W_CPkey_DELETE", baseCellPhoneKeyName},
                {"W_spaceBT_JP", baseCellPhoneKeyName}, {"W_othersBT_JP", baseOthersName}, {"W_othersBT_EU", NULL},
                {"W_prdcModeBT_EU", NULL},
                {"W_smlCptChngeBT", NULL},
            };
            PaneNameNormalAnimationKey csPaneNameToggleAnimationKey[] = {{"W_ChngTag_00", NULL}, {"W_ChngTag_01", baseChngTagName}, {"W_ChngTag_02", baseChngTagName}, {"W_ChngTag_03", baseChngTagName}};

            const struct { char name[20]; VKeyCode code; } csPaneNameToControlKey[] = {
                {"B_CPkey_LF",      VCODE_RETURN},
                {"B_CPkey_DELETE",  VCODE_DELETE},
                {"B_othersBT_JP",   VCODE_MORE_CHARS},
                {"B_ChngTag_00",    VCODE_MODE_HIRAGANA},
                {"B_ChngTag_01",    VCODE_MODE_KATAKANA},
                {"B_ChngTag_02",    VCODE_QWERTY_ON},
                {"B_ChngTag_03",    VCODE_SPECIAL_INPUT},
                {"B_othersBT_EU",   VCODE_MORE_CHARS},
                {"B_CPkey_Prdc_JP", VCODE_CHANGE_PRDC_LANG},
                {"B_prdcModeBT_EU", VCODE_CHANGE_PRDC_LANG},
                {"B_smlCptChngeBT", VCODE_TOGGLE_SHIFT},
                {"B_spaceBT_JP",    VCODE_SPACE},
            };
            const AnimationFileForControlKey csAninationFileForControlKey[] = {
                {0, "fs_VK_cellPhone_a_normal.brlan"},
                {1, "fs_VK_cellPhone_a_Focus-IN.brlan"},
                {2, "fs_VK_cellPhone_a_Focus-OUT.brlan"},
                {4, "fs_VK_cellPhone_a_Pushed.brlan"},
                {3, "fs_VK_cellPhone_a_Roll_over.brlan"},
            };
            const AnimationFileForControlKey csAninationFileForControlKey2[] = {
                {0, "fs_VK_cellPhone_a_normal.brlan"},
                {1, "fs_VK_cellPhone_a_Focus-IN.brlan"},
                {2, "fs_VK_cellPhone_a_Focus-OUT.brlan"},
                {4, "fs_VK_cellPhone_a_Pushed.brlan"},
                {5, "fs_VK_cellPhone_a_toggle-ON.brlan"},
                {6, "fs_VK_cellPhone_a_toggle-OFF.brlan"},
            };
            const LanguageDependencyData csLanguageDependencyData[] = {
                {4, { &csKeySetHiragana, &csKeySetKatakana, &csKeySetABCJP, &csKeySetNumber, &csKeySetabcJP}},
                {4, { &csKeySetUSAbc,    &csKeySetUSabc,    &csKeySetUSABC, &csKeySetNumber}},
                {4, { &csKeySetUKAbc,    &csKeySetUKabc,    &csKeySetUKABC, &csKeySetNumber}},
                {4, { &csKeySetFRAbc,    &csKeySetFRabc,    &csKeySetFRABC, &csKeySetNumber}},
                {4, { &csKeySetDEAbc,    &csKeySetDEabc,    &csKeySetDEABC, &csKeySetNumber}},
                {4, { &csKeySetITAbc,    &csKeySetITabc,    &csKeySetITABC, &csKeySetNumber}},
                {4, { &csKeySetSPAbc,    &csKeySetSPabc,    &csKeySetSPABC, &csKeySetNumber}},
                {4, { &csKeySetNLAbc,    &csKeySetNLabc,    &csKeySetNLABC, &csKeySetNumber}},
                {4, { &csKeySetCNPinyin, &csKeySetCNabc,    &csKeySetCNABC, &csKeySetNumber}},
                {4, { &csKeySetHangul,    &csKeySetUSabc,    &csKeySetUSABC, &csKeySetNumber}},
            };
            // clang-format on

            VKeyCode getVKeyCode(const char* paneName) {
                for (u16 i = 0; i < ARRAY_LENGTH(csPaneNameToControlKey); i++) {
                    if (util::strcmp(csPaneNameToControlKey[i].name, paneName)) {
                        return csPaneNameToControlKey[i].code;
                    }
                }
                return VCODE_MAX;
            }
            const PaneNameToCharCode* getPaneNameToCharCode(const char* paneName, const KeySet* keySet) {
                const PaneNameToCharCode* puVar10 = keySet->pPaneNameToCharCode;
                for (u16 i = 0; i < 12; i++) {
                    if (util::strcmp(puVar10[i].szPaneName, paneName)) {
                        return &puVar10[i];
                    }
                }
                return 0;
            }

            void Base::create(MEMAllocator* alloc) {
                mpAllocator = alloc;
                Base::init();
            }
            void Base::init() {
                mHeldButtonCharIdx = 0;
                mInputMode = INPUT_MODE_UNK_0;
                mpHeldButtonData = 0;
                mbIsLocked = false;
                mbIsNumericWithDot = false;
                mbIsNumeric = false;
                mbIsUpperCase = true;
                mbNextIsCapital = true;
                mbPrdcModeOn = false;
                mpLangDepData = &csLanguageDependencyData[getLanguage()];

                CommandReceiver::Command3Or5Data cmd = {};
                sendCommand(CommandReceiver::CMD_INPUT_INPUTTING, &cmd);
            }
            void Base::calc() {
            }
            void Base::onKey(u32 event, void* data) {
                if (mbIsLocked != false) {
                    return;
                }
                const char* pressedPaneName = ((OnKeyData*)data)->paneName;
                if (event == gui::EventHandler::ON_TRIG) {
                    bool wasButtonB = ((OnKeyData*)data)->wasButtonB;
                    VKeyCode code = getVKeyCode(pressedPaneName);

                    if (code != VCODE_MAX) {
                        onCtrlKey_(code);
                    } else {
                        if (!isZiActive() || getLanguage() == CN || (getLanguage() == KR && mInputMode != INPUT_MODE_UNK_0) || getInputType() == 1) {
                            if (mpHeldButtonData == NULL) {
                                InputMode apparentInputMode = mInputMode;
                                if (getLanguage() == JP && apparentInputMode == INPUT_MODE_ABC_UPPER) {
                                    if (!mbIsUpperCase) {
                                        apparentInputMode = INPUT_MODE_ABC_LOWER_JP;
                                    }
                                } else if (mpLangDepData->keySets[apparentInputMode]->uType == KEY_TYPE_ABC_UPPER && !mbIsUpperCase) {
                                    apparentInputMode = INPUT_MODE_ABC_LOWER;
                                }
                                mpHeldButtonData = getPaneNameToCharCode(pressedPaneName, mpLangDepData->keySets[apparentInputMode]);
                                if (wasButtonB) {
                                    mHeldButtonCharIdx = 0xf;
                                    while (mpHeldButtonData->wc[mHeldButtonCharIdx] == L'\0') {
                                        mHeldButtonCharIdx--;
                                    }
                                } else {
                                    mHeldButtonCharIdx = 0;
                                }
                            } else {
                                if (wasButtonB) {
                                    mHeldButtonCharIdx--;
                                } else {
                                    mHeldButtonCharIdx++;
                                }
                                if (mHeldButtonCharIdx == 0x10) {
                                    mHeldButtonCharIdx = 0;
                                } else if (mHeldButtonCharIdx < 0) {
                                    mHeldButtonCharIdx = 0xf;
                                    while (mpHeldButtonData->wc[mHeldButtonCharIdx] == L'\0') {
                                        mHeldButtonCharIdx--;
                                    }
                                }
                                if (mpHeldButtonData->wc[mHeldButtonCharIdx] == L'\0') {
                                    mHeldButtonCharIdx = 0;
                                }
                            }
                            if (mpHeldButtonData != NULL) {
                                CommandReceiver::Command3Or5Data cmdData = {};
                                cmdData.ch = mpHeldButtonData->wc[mHeldButtonCharIdx];
                                cmdData.paneNameToCharCode = mpHeldButtonData;

                                if (getInputType() == 1 && mpHeldButtonData->wc[1] != L'0' && mpHeldButtonData->wc[0] != L' ') {
                                    cmdData.isDirect = true;
                                }
                                if (getLanguage() == KR && mInputMode != INPUT_MODE_UNK_0) {
                                    cmdData.isDirect = true;
                                }
                                if (getLanguage() == CN && mInputMode != INPUT_MODE_UNK_0) {
                                    cmdData.isDirect = true;
                                }
                                if (mpHeldButtonData->wc[1] == L'\0') {
                                    if (mbIsNumericWithDot && cmdData.ch == L'*') {
                                        cmdData.ch = L'.';
                                    }
                                    sendCommand(CommandReceiver::CMD_CONFIRM_INPUTTING, &cmdData);
                                    mHeldButtonCharIdx = 0;
                                    mpHeldButtonData = NULL;
                                } else {
                                    if (getLanguage() == JP && cmdData.ch == L' ' && getInputMode() != INPUT_MODE_ABC_LOWER_JP &&
                                        getInputMode() != INPUT_MODE_ABC_UPPER) {
                                        cmdData.ch = L'　';  // Ideographic space U+3000
                                    }
                                    sendCommand(CommandReceiver::CMD_INPUT_INPUTTING, &cmdData);
                                }
                            }
                        } else {
                            for (u16 i = 0; i < 12; i++) {
                                if (!util::strcmp(csKeySetNumber.pPaneNameToCharCode[i].szPaneName, pressedPaneName))
                                    continue;

                                wchar_t ch = csKeySetNumber.pPaneNameToCharCode[i].wc[0];
                                CommandReceiver::Command3Or5Data cmdData = {ch, mInputMode, false, false, false, false, mpHeldButtonData};

                                bool local_78[1];
                                sendCommand(CommandReceiver::CMD_ZI_HAS_PREDICTED, local_78);
                                if (ch == L'0' && getLanguage() != KR) {
                                    if (local_78[0] != '\0') {
                                        sendCommand(CommandReceiver::CMD_CONFIRM_INPUT, NULL);
                                    }

                                    CommandReceiver::Command3Or5Data cmdData2 = {L' ', mInputMode, true, false, true, false, mpHeldButtonData};
                                    sendCommand(CommandReceiver::CMD_CONFIRM_INPUTTING, &cmdData2);
                                    mHeldButtonCharIdx = 0;
                                    mpHeldButtonData = NULL;
                                } else {
                                    cmdData.paneNameToCharCode = getPaneNameToCharCode(pressedPaneName, mpLangDepData->keySets[mInputMode]);

                                    if (mpLangDepData->keySets[mInputMode]->uType == KEY_TYPE_ABC_UPPER && !mbNextIsCapital) {
                                        cmdData.inputMode = 1;
                                        cmdData.paneNameToCharCode = getPaneNameToCharCode(pressedPaneName, mpLangDepData->keySets[1]);
                                    }
                                    cmdData.ch = convertToZiCellphoneInput_(cmdData.ch);
                                    sendCommand(CommandReceiver::CMD_CONFIRM_INPUTTING, &cmdData);
                                }
                            }
                        }
                    }
                }
                if (event == gui::EventHandler::ON_LEFT && mpHeldButtonData != NULL && util::strcmp(pressedPaneName, mpHeldButtonData->szPaneName)) {
                    wchar_t currCh = mpHeldButtonData->wc[mHeldButtonCharIdx];
                    if (currCh != L'゛' && currCh != L'゜') {  // Voiced & semi-voiced sound marks (U+309B & U+309C)
                        if (getLanguage() == 0 && currCh == L' ' && getInputMode() != 4 && getInputMode() != 2) {
                            currCh = L'　';  // Ideographic space U+3000
                        }

                        CommandReceiver::Command3Or5Data cmdData = {currCh, INPUT_MODE_UNK_0, false, false, true, false, mpHeldButtonData};
                        if (getInputType() == 1) {
                            cmdData.isDirect = true;
                        }
                        if (getLanguage() == KR && mInputMode != INPUT_MODE_UNK_0) {
                            cmdData.isDirect = true;
                        }
                        if (getLanguage() == CN && mInputMode != INPUT_MODE_UNK_0) {
                            cmdData.isDirect = true;
                        }
                        sendCommand(CommandReceiver::CMD_CONFIRM_INPUTTING, &cmdData);
                    }
                    mHeldButtonCharIdx = 0;
                    mpHeldButtonData = NULL;
                }
            }
            void Base::onCtrlKey_(VKeyCode code) {
                switch (code) {
                    case VCODE_RETURN:
                        sendCommand(CommandReceiver::CMD_ENTER, NULL);
                        break;
                    case VCODE_DELETE:
                        sendCommand(CommandReceiver::CMD_BACKSPACE, NULL);
                        break;
                    case VCODE_MODE_HIRAGANA:
                        sendCommand(CommandReceiver::CMD_CONFIRM_INPUT, NULL);
                        changeInputMode(INPUT_MODE_UNK_0);
                        break;
                    case VCODE_MODE_KATAKANA:
                        sendCommand(CommandReceiver::CMD_CONFIRM_INPUT, NULL);
                        changeInputMode(INPUT_MODE_ABC_LOWER);
                        break;
                    case VCODE_QWERTY_ON:
                        sendCommand(CommandReceiver::CMD_CONFIRM_INPUT, NULL);
                        changeInputMode(INPUT_MODE_ABC_UPPER);
                        break;
                    case VCODE_SPECIAL_INPUT:
                        sendCommand(CommandReceiver::CMD_CONFIRM_INPUT, NULL);
                        changeInputMode(INPUT_MODE_NUMERIC);
                        break;
                    case VCODE_MORE_CHARS:
                        goSignInputMode();
                        break;
                    case VCODE_CHANGE_PRDC_LANG:
                        changePredictLanguage();
                        break;
                    case VCODE_TOGGLE_SHIFT:
                        setAbcMode(!mbIsUpperCase);
                        break;
                }
            }
            void Base::goSignInputMode() {
            }
            void Base::changePredictLanguage() {
            }
            void Base::updateFromReceiver(u32 command, void* data) {
                if (getLanguage() != JP) {
                    if ((int)command == CommandReceiver::CMD_SETUP_SENTENCE_CASE) {
                        setAbcMode(1);
                    }
                    if ((int)command == CommandReceiver::CMD_CONFIRM_INPUTTING && !((CommandReceiver::Command3Or5Data*)data)->unk_0x5) {
                        setAbcMode(0);
                        mbNextIsCapital = false;
                    }
                }
            }
            void Base::onActive() {
                u8 cmd18[4] = {0, 0, 0, 0};
                sendCommand(CommandReceiver::CMD_SET_TRANSLATE_MODE, cmd18);
                if (mInputMode == INPUT_MODE_UNK_0) {
                    CommandReceiver::ChangeKanaMode kanaMode = {1};
                    sendCommand(CommandReceiver::CMD_CHANGE_KANA_MODE, &kanaMode);
                }
                if (mInputMode == INPUT_MODE_ABC_LOWER) {
                    CommandReceiver::ChangeKanaMode cmd19 = {0};
                    sendCommand(CommandReceiver::CMD_CHANGE_KANA_MODE, &cmd19);
                }
                if (mInputMode == INPUT_MODE_UNK_0) {
                    sendCommand(CommandReceiver::CMD_CONFIRM_INPUT, NULL);
                    changeInputMode(mInputMode);
                }
                updateFixMode();
            }
            void Base::onClose() {
            }

            void Base::changeInputMode(InputMode newMode) {
                mInputMode = newMode;
                if (getLanguage() != JP) {
                    mbIsUpperCase = true;
                    mbNextIsCapital = true;
                }
                if (mpMgr->getCandidateBox() != 0) {
                    mpMgr->getCandidateBox()->checkValidation();
                }

                if (newMode == INPUT_MODE_UNK_0) {
                    CommandReceiver::ChangeKanaMode cmd19 = {1};
                    sendCommand(CommandReceiver::CMD_CHANGE_KANA_MODE, &cmd19);
                }
                if (newMode == INPUT_MODE_ABC_LOWER) {
                    CommandReceiver::ChangeKanaMode cmd19 = {0};
                    sendCommand(CommandReceiver::CMD_CHANGE_KANA_MODE, &cmd19);
                }
                updateFixMode();
                sendCommand(CommandReceiver::CMD_NOTIFY_CHANGE_MODE, NULL);
            }
            bool Base::isZiActive() {
                CommandReceiver::ChangePredictMode predictMode = {};
                sendCommand(CommandReceiver::CMD_GET_PREDICT_MODE, &predictMode);

                bool enabled = predictMode.bPredictEnabled;
                inputform::Base::PredictMode mode = (inputform::Base::PredictMode)predictMode.ePredictMode;

                if (enabled) {
                    return mode != inputform::Base::PM_Atok;
                } else {
                    return false;
                }
            }
            bool Base::isAtokActive() {
                CommandReceiver::ChangePredictMode predictMode = {};
                sendCommand(CommandReceiver::CMD_GET_PREDICT_MODE, &predictMode);
                bool enabled = predictMode.bPredictEnabled;
                inputform::Base::PredictMode mode = (inputform::Base::PredictMode)predictMode.ePredictMode;

                if (enabled && mode == inputform::Base::PM_Atok)
                    return true;
                else
                    return false;
            }
            void Base::setAbcMode(bool upperCase) {
                mbIsUpperCase = upperCase;
                if (upperCase) {
                    mbNextIsCapital = true;
                }
            }
            void Base::doNumericMode(bool numeric) {
                mbIsNumeric = numeric;
                if (numeric) {
                    input::HKBManager::getInstance().SetModifierState(0x100, 0x100);
                    getLanguage();
                    changeInputMode(INPUT_MODE_NUMERIC);
                    if (mpMgr->getToolBar() != NULL) {
                        mpMgr->getToolBar()->setQwerty(false);
                    }
                }
            }

            void Base::updateFixMode() {
                if (mpMgr->getToolBar() != NULL) {
                    if (mpMgr->getToolBar()->isQwerty() != 0) {
                        return;
                    }
                }
                switch (getLanguage()) {
                    default:
                        break;

                    case JP:
                        CommandReceiver::SetFixMode local_18 = {};
                        if (mInputMode == INPUT_MODE_ABC_LOWER_JP || mInputMode == INPUT_MODE_ABC_UPPER) {
                            // abcJP or ABCJP
                            local_18.bFixOn = true;
                        } else {
                            local_18.bFixOn = false;
                        }
                        sendCommand(CommandReceiver::CMD_SET_FIX_MODE, &local_18);
                        break;
                }
            }

            wchar_t Base::convertToZiCellphoneInput_(wchar_t ziCh) {
#if !(defined(VERSION_43U) | defined(VERSION_43E))
                return ziCh;
#endif
                switch (ziCh) {
                    case L'1':
                        return 0xEFF1;
                    case L'2':
                        return 0xEFF2;
                    case L'3':
                        return 0xEFF3;
                    case L'4':
                        return 0xEFF4;
                    case L'5':
                        return 0xEFF5;
                    case L'6':
                        return 0xEFF6;
                    case L'7':
                        return 0xEFF7;
                    case L'8':
                        return 0xEFF8;
                    case L'9':
                        return 0xEFF9;
                    case L'0':
                        return 0xEFFA;
                    default:
                        return ziCh;
                }
            }

            inline int Base::getInputTypeForKeySet(const KeySet* keySet) const {
                if (getLanguage() == KR && keySet->uType == KEY_TYPE_HANGUL) {
                    return 3;
                } else if (getLanguage() == CN && keySet->uType == KEY_TYPE_PINYIN) {
                    return 4;
                } else if (keySet->uType == KEY_TYPE_NUMBER) {
                    return 1;
                } else if (keySet->uType == KEY_TYPE_NORMAL) {
                    switch (getLanguage()) {
                        case JP:
                            return 2;
                        default:
                            return 0;
                    }
                } else {
                    return 0;
                }
            }
            int Base::getInputType() const {
                const KeySet* keySet = mpLangDepData->keySets[mInputMode];
                return getInputTypeForKeySet(keySet);
            }
            void Base::setLangKeyActive(bool isActive) {
                mbLangKeyActive = isActive;
                if (getLanguage() == KR || getLanguage() == CN) {
                    if (isActive) {
                        setInputMode(INPUT_MODE_UNK_0);
                    } else if (getInputMode() == INPUT_MODE_UNK_0) {
                        setInputMode(INPUT_MODE_ABC_LOWER);
                    }
                }
            }
            void Base::setInputMode(InputMode mode) {
            }

            LayoutByNW4R::~LayoutByNW4R() {
                mpEventHandler->~TiEventHandler();
                MEMFreeToAllocator(mpAllocator, mpEventHandler);
                nw4rmanager::AnmPane* pane = (nw4rmanager::AnmPane*)nw4r::ut::List_GetFirst(&mAnmPanes);
                while (pane != NULL) {
                    nw4r::ut::List_Remove(&mAnmPanes, pane);
                    pane->destroy(mpAllocator);
                    pane = (nw4rmanager::AnmPane*)nw4r::ut::List_GetFirst(&mAnmPanes);
                }
            }
            EventHandler::~EventHandler() {
            }

            void LayoutByNW4R::create(MEMAllocator* alloc) {
                Base::create(alloc);

                mpEventHandler = new (MEMAllocFromAllocator(alloc, sizeof(EventHandler))) EventHandler(this);
                Layout::createWithEventHandler(alloc, mpEventHandler);

                mpPaneManager->setAllComponentTriggerTarget(false);
                mpPaneManager->setAllBoundingBoxComponentTriggerTarget(true);

                for (u16 i = 0; i < ARRAY_LENGTH(csPaneNameNormalAnimationKey); i++) {
                    CellPhoneAnmPane* cellPhonePane = new (MEMAllocFromAllocator(alloc, sizeof(CellPhoneAnmPane)))
                        CellPhoneAnmPane(getPane(csPaneNameNormalAnimationKey[i].name), NULL);
                    nw4r::ut::List_Append(&mAnmPanes, cellPhonePane);

                    const char* forcedName;
                    const PaneNameNormalAnimationKey* normalAnimKey;
                    normalAnimKey = &csPaneNameNormalAnimationKey[i];
                    forcedName = csPaneNameNormalAnimationKey[i].forcedName;
                    for (u16 j = 0; j < ARRAY_LENGTH(csAninationFileForControlKey); j++) {
                        void* animationFile = mpMultiArcResourceAccessor->GetResource(0, csAninationFileForControlKey[j].fileName);
                        AnimTransformPane* transform =
                            (AnimTransformPane*)getLayout()->CreateAnimTransform(animationFile, mpMultiArcResourceAccessor);
                        if (forcedName) {
                            cellPhonePane->forceAddAnimation(alloc, csAninationFileForControlKey[j].id, transform, normalAnimKey->forcedName, false,
                                                             true);
                        } else {
                            cellPhonePane->addAnimation(alloc, csAninationFileForControlKey[j].id, transform, false, true);
                        }
                    }
                }
                for (u16 i = 0; i < ARRAY_LENGTH(csPaneNameToggleAnimationKey); i++) {
                    CellPhoneControlAnmPane* cellPhonePane = new (MEMAllocFromAllocator(alloc, sizeof(CellPhoneControlAnmPane)))
                        CellPhoneControlAnmPane(getPane(csPaneNameToggleAnimationKey[i].name), NULL);
                    nw4r::ut::List_Append(&mAnmPanes, cellPhonePane);

                    const PaneNameNormalAnimationKey* normalAnimKey;
                    const char* forcedName;
                    normalAnimKey = &csPaneNameToggleAnimationKey[i];
                    forcedName = csPaneNameToggleAnimationKey[i].forcedName;
                    for (u16 j = 0; j < ARRAY_LENGTH(csAninationFileForControlKey2); j++) {
                        void* animationFile = mpMultiArcResourceAccessor->GetResource(0, csAninationFileForControlKey2[j].fileName);
                        AnimTransformPane* transform =
                            (AnimTransformPane*)getLayout()->CreateAnimTransform(animationFile, mpMultiArcResourceAccessor);
                        if (forcedName) {
                            cellPhonePane->forceAddAnimation(alloc, csAninationFileForControlKey2[j].id, transform, normalAnimKey->forcedName, false,
                                                             true);
                        } else {
                            cellPhonePane->addAnimation(alloc, csAninationFileForControlKey2[j].id, transform, false, true);
                        }
                    }
                }

                nw4r::lyt::Pane* rootPane = mpLayout->GetRootPane();
                rootPane->FindPaneByName("P_spaceBT_JP")->GetMaterial()->GetTexture(&mTexObjSpaceBtnJP, false);
                rootPane->FindPaneByName("P_spaceBT_CN")->GetMaterial()->GetTexture(&mTexObjSpaceBtnCN, false);
                rootPane->FindPaneByName("P_spaceBT_KR")->GetMaterial()->GetTexture(&mTexObjSpaceBtnKR, false);
                init();
                setLanguage(getLanguage());
            }

            inline void LayoutByNW4R::setKeysetTextboxes() {
                for (int i = 0; i < 4; i++) {
                    char textboxName[0x11];
                    memset(textboxName, 0, 0x11);

                    const char* anmKeyName = csPaneNameToggleAnimationKey[i].name;
                    strncpy(textboxName, anmKeyName, strlen(anmKeyName));
                    textboxName[0] = 'T';

                    nw4r::lyt::TextBox* paneT = (nw4r::lyt::TextBox*)getPane(textboxName);
                    nw4r::lyt::Pane* paneB = getPane(csPaneNameToggleAnimationKey[i].name);
                    if (mpLangDepData->keySets[i] == NULL) {
                        paneB->SetVisible(false);
                    } else {
                        paneB->SetVisible(true);
                        paneT->SetString(mpLangDepData->keySets[i]->szKeySetName);
                    }
                }
            }

            void LayoutByNW4R::init() {
                Base::init();

                getAnmPane(INPUT_MODE_UNK_0)->changeAnimation(0);
                getAnmPane(INPUT_MODE_ABC_LOWER)->changeAnimation(0);
                getAnmPane(INPUT_MODE_ABC_UPPER)->changeAnimation(0);
                getAnmPane(INPUT_MODE_NUMERIC)->changeAnimation(0);
                getAnmPane(mInputMode)->changeAnimation(5);
                setLineFeedButton(1);
                doNumericMode(0);
                setPredictLanguageButton(1);
                setSignWindowButton(1);
                setVisible("W_ChngTag_00", true);
                setVisible("W_ChngTag_01", true);
                setVisible("W_ChngTag_02", true);
                setVisible("W_ChngTag_03", true);

                setKeysetTextboxes();

                if (getLanguage() == JP) {
                    setVisible("W_prdcModeBT_EU", false);
                    setVisible("W_othersBT_EU", false);
                    setVisible("W_smlCptChngeBT", true);
                    setVisible("W_othersBT_JP", true);
                    setVisible("W_CPkey_Prdc_JP", true);
                    setVisible("W_spaceBT_JP", true);
                    setVisible("W_CPkey_09", true);
                    setVisible("W_CPkey_11", true);
                } else if (getLanguage() == CN) {
                    setVisible("W_prdcModeBT_EU", true);
                    setVisible("W_othersBT_EU", true);
                    setVisible("W_smlCptChngeBT", false);
                    setVisible("W_othersBT_JP", false);
                    setVisible("W_CPkey_Prdc_JP", false);
                    setVisible("W_spaceBT_JP", true);
                    setVisible("W_CPkey_09", true);
                    setVisible("W_CPkey_11", false);
                    setPredictLanguageButton(false);
                } else if (getLanguage() == KR) {
                    setVisible("W_prdcModeBT_EU", true);
                    setVisible("W_othersBT_EU", true);
                    setVisible("W_smlCptChngeBT", false);
                    setVisible("W_othersBT_JP", false);
                    setVisible("W_CPkey_Prdc_JP", false);
                    setVisible("W_spaceBT_JP", true);
                    setVisible("W_CPkey_09", false);
                    setVisible("W_CPkey_11", false);
                    setPredictLanguageButton(false);
                } else {
                    setVisible("W_prdcModeBT_EU", true);
                    setVisible("W_othersBT_EU", true);
                    setVisible("W_smlCptChngeBT", false);
                    setVisible("W_othersBT_JP", false);
                    setVisible("W_CPkey_Prdc_JP", false);
                    setVisible("W_spaceBT_JP", false);
                    setVisible("W_CPkey_09", false);
                    setVisible("W_CPkey_11", false);
#if defined(VERSION_43J) | defined(VERSION_43K)
                    setPredictLanguageButton(false);
#endif
                }
                changeInputMode(mInputMode);
                setLangKeyActive(true);

                CommandReceiver::ChangePredictMode prdcMode = {};
                sendCommand(CommandReceiver::CMD_GET_PREDICT_MODE, &prdcMode);
                updatePredictLanguage(&prdcMode);

                initPaneLastDrawReceived();
                mpLayout->Animate(false);
                mpLayout->CalculateMtx(mDrawInfo);
                nw4r::lyt::Pane* pane1 = mpLayout->GetRootPane()->FindPaneByName("P_spaceBT_JP");
                nw4r::lyt::Pane* pane2 = mpLayout->GetRootPane()->FindPaneByName("P_HENKAN_JP");
                pane1->SetVisible(true);
                pane2->SetVisible(false);
            }
            void LayoutByNW4R::draw() {
                Layout::draw();
            }
            void LayoutByNW4R::calc() {
                Layout::calc();

                nw4r::lyt::Pane* pane1 = mpLayout->GetRootPane()->FindPaneByName("P_spaceBT_JP");
                nw4r::lyt::Pane* pane2 = mpLayout->GetRootPane()->FindPaneByName("P_HENKAN_JP");
                if (mpMgr->getInputForm()->canConvert()) {
                    pane1->SetVisible(false);
                    pane2->SetVisible(true);
                } else {
                    pane1->SetVisible(true);
                    pane2->SetVisible(false);
                }
            }
            void LayoutByNW4R::update() {
            }
            void LayoutByNW4R::onKey(u32 event, void* data) {
                Base::onKey(event, data);

                if (mbIsLocked)
                    return;
                const char* __s2 = ((OnKeyData*)data)->paneName;
                if (event != gui::EventHandler::ON_TRIG)
                    return;

                VKeyCode code = getVKeyCode(__s2);
                if (code == VCODE_MAX)
                    return;

                switch (code) {
                    case VCODE_MODE_HIRAGANA:
                    case VCODE_MODE_KATAKANA:
                    case VCODE_QWERTY_ON:
                    case VCODE_SPECIAL_INPUT:
                        mpEventObserver->onSE(sound::SE_KETAI_MODE_SWITCHING);
                        break;

                    case VCODE_TOGGLE_SHIFT:
                        if (!mbIsUpperCase) {
                            mpEventObserver->onSE(sound::SE_CHAR_LOWER);
                        } else {
                            mpEventObserver->onSE(sound::SE_CHAR_LARGER);
                        }
                        break;

                    case VCODE_SPACE:
                        if (mpMgr->getInputForm()->canConvert()) {
                            sendCommand(CommandReceiver::CMD_CONVERT_ALL, NULL);
                        } else {
                            CommandReceiver::InputChar local_28 = {L' ', 0, false, true, 0};
                            sendCommand(CommandReceiver::CMD_INPUT_CHAR, &local_28);
                        }
                        break;

                    default:
                        break;
                }
            }

            void LayoutByNW4R::onActive() {
                Base::onActive();
                Layout::init();
            }

            void LayoutByNW4R::onClose() {
                initPaneLastDrawReceived();
                changeAnimationAllToNormal();
            }

            void LayoutByNW4R::updateFromReceiver(u32 command, void* data) {
                Base::updateFromReceiver(command, data);

                switch (command) {
                    case CommandReceiver::CMD_SET_PREDICT_MODE:
                        updatePredictLanguage((CommandReceiver::ChangePredictMode*)data);
                        break;
                }
            }

            void LayoutByNW4R::changeInputMode(InputMode newMode) {
                Base::changeInputMode(newMode);
                if (getLanguage() == JP) {
                    if (!mbIsUpperCase && newMode == INPUT_MODE_ABC_UPPER) {
                        newMode = INPUT_MODE_ABC_LOWER_JP;
                    }
                    switch (newMode) {
                        case INPUT_MODE_UNK_0:
                        case INPUT_MODE_ABC_LOWER:
                            setVisible("W_smlCptChngeBT", false);
                            setVisible("W_CPkey_09", true);
                            setVisible("P_CPkey_dakuten", true);
                            setVisible("W_smlCptChngeBT", false);
                            break;
                        case INPUT_MODE_ABC_UPPER:
                        case INPUT_MODE_ABC_LOWER_JP:
                            setVisible("W_smlCptChngeBT", true);
                            setVisible("W_CPkey_09", false);
                            setVisible("P_CPkey_dakuten", false);
                            setVisible("W_smlCptChngeBT", true);
                            break;

                        case INPUT_MODE_NUMERIC:
                            setVisible("W_smlCptChngeBT", false);
                            setVisible("W_CPkey_09", true);
                            setVisible("P_CPkey_dakuten", false);
                            setVisible("W_smlCptChngeBT", false);
                            break;
                    }
                } else {
                    setVisible("P_CPkey_dakuten", false);
                }

                changeKeyTop(mpLangDepData->keySets[newMode]->pPaneNameToCharCode);
                initPaneLastDrawReceived();
            }
            void LayoutByNW4R::changeKeyTop(const PaneNameToCharCode* paneNameToCharCodes) {
                for (u16 i = 0; i < 12; i++) {
                    char textPaneName[0x11];
                    util::replaceChar(textPaneName, 0x11, paneNameToCharCodes[i].szPaneName, 0, 'T');
                    nw4r::lyt::TextBox* textBox = nw4r::ut::DynamicCast<nw4r::lyt::TextBox*>(mpLayout->GetRootPane()->FindPaneByName(textPaneName));
                    if (textBox != NULL) {
                        textBox->SetString(paneNameToCharCodes[i].szPaneDisp);
                    }
                }
                changeSpaceKeyTop(paneNameToCharCodes);
            }
            void LayoutByNW4R::changeSpaceKeyTop(const PaneNameToCharCode* paneNameToCharCodes) {
                if (getLanguage() == JP)
                    return;

                char spaceKeyTextPaneName[0x11];
                util::replaceChar(spaceKeyTextPaneName, 0x11, paneNameToCharCodes[10].szPaneName, 0, 'T');
                nw4r::lyt::TextBox* spaceKey = (nw4r::lyt::TextBox*)mpLayout->GetRootPane()->FindPaneByName(spaceKeyTextPaneName);

                if (paneNameToCharCodes[10].wc[0] == 0xE057) {  // Custom space character I think
                    // @bug treats csSpaceZero and csSpace as the wrong type.
                    // TREATED AS:  const wchar_t *csSpace;
                    // ACTUAL TYPE: const wchar_t csSpace[3];
                    //
                    // This would crash the menu... if this branch was ever
                    // taken. There is no language or key type that actually
                    // defines its spacebar/zero key with 0xE057 as the first
                    // character. Otherwise it would pass in a const wchar_t *
                    // with a value of:
                    // - csSpaceZero: 0xE0570030 ({ 0xE057, L'0', 0 })
                    // - csSpace:     0xE0570000 ({ 0xE057, 0 })

                    if (!mbPrdcModeOn) {
                        spaceKey->SetString((wchar_t*)*(void**)csSpaceZero);
                    } else {
                        spaceKey->SetString((wchar_t*)*(void**)csSpace);
                    }
                }
            }

            nw4rmanager::AnmPane* LayoutByNW4R::getAnmPane(InputMode mode) {
                switch (mode) {
                    case INPUT_MODE_ABC_UPPER:
                        return searchAnmPane(csPaneNameToggleAnimationKey[2].name);
                    case INPUT_MODE_NUMERIC:
                        return searchAnmPane(csPaneNameToggleAnimationKey[3].name);
                    case INPUT_MODE_UNK_0:
                        return searchAnmPane(csPaneNameToggleAnimationKey[0].name);
                    case INPUT_MODE_ABC_LOWER:
                        return searchAnmPane(csPaneNameToggleAnimationKey[1].name);
                    default:
                        return NULL;
                }
            }

            void LayoutByNW4R::throwReleaseForAll() {
                for (CellPhoneAnmPane* pane = (CellPhoneAnmPane*)nw4r::ut::List_GetFirst(&mAnmPanes); pane != NULL;
                     pane = (CellPhoneAnmPane*)nw4r::ut::List_GetNext(&mAnmPanes, pane)) {
                    if (pane->getKeyType() == 0) {
                        pane->onAnmEvent(nw4rmanager::AnmPane::PE_2);
                    }
                }
            }
            void LayoutByNW4R::changeAnimationAllToNormal() {
                for (CellPhoneAnmPane* pane = (CellPhoneAnmPane*)nw4r::ut::List_GetFirst(&mAnmPanes); pane != NULL;
                     pane = (CellPhoneAnmPane*)nw4r::ut::List_GetNext(&mAnmPanes, pane)) {
                    if (pane->getKeyType() == 0) {
                        pane->changeAnimation(nw4rmanager::AnmPane::PE_0);
                    }
                }
            }
            void LayoutByNW4R::setLanguage(Language newLang) {
                Base::setLanguage(newLang);
                // meLanguage = newLang;
                nw4r::lyt::Pane* rootPane = mpLayout->GetRootPane();
                if (newLang == JP) {
                    rootPane->FindPaneByName("P_spaceBT_JP")->GetMaterial()->SetTexture(0, mTexObjSpaceBtnJP);
                } else if (newLang == CN) {
                    rootPane->FindPaneByName("P_spaceBT_JP")->GetMaterial()->SetTexture(0, mTexObjSpaceBtnCN);
                } else if (newLang == KR) {
                    rootPane->FindPaneByName("P_spaceBT_JP")->GetMaterial()->SetTexture(0, mTexObjSpaceBtnKR);
                }
                if (mpLayout != NULL) {
                    init();
                    initPaneLastDrawReceived();
                }
            }
            void LayoutByNW4R::changePredictLanguage() {
                throwReleaseForAll();

                GetPredictModeCmdData prdcMode = {};
                sendCommand(CommandReceiver::CMD_GET_PREDICT_MODE, &prdcMode);

                mpPredictLangDialog->open(prdcMode.predictMode, this);
            }
            void LayoutByNW4R::updatePredictLanguage(CommandReceiver::ChangePredictMode* changePredictMode) {
                if (getLanguage() == JP)
                    return;

                if (!changePredictMode->bPredictEnabled) {
                    setVisible("N_prdc_EU_ON", false);
                    setVisible("N_prdc_EU_OFF", true);
                    mbPrdcModeOn = false;
                } else {
                    setVisible("N_prdc_EU_ON", true);
                    setVisible("N_prdc_EU_OFF", false);
                    mbPrdcModeOn = true;
                }
                nw4r::lyt::TextBox* pic = (nw4r::lyt::TextBox*)getPane("N_prdc_EU_lang");
                pic->SetString(csszPredictLanguage[changePredictMode->ePredictMode]);
                changeSpaceKeyTop(mpLangDepData->keySets[mInputMode]->pPaneNameToCharCode);
            }

            void LayoutByNW4R::setAbcMode(bool upperCase) {
                Base::setAbcMode(upperCase);

                if (getLanguage() == JP) {
                    InputMode inputMode = INPUT_MODE_ABC_UPPER;
                    if (!mbIsUpperCase)
                        inputMode = INPUT_MODE_ABC_LOWER_JP;

                    changeKeyTop(mpLangDepData->keySets[inputMode]->pPaneNameToCharCode);
                    mpEventObserver->onSE(sound::SE_18);
                } else if (mpLangDepData->keySets[mInputMode]->uType == KEY_TYPE_ABC_UPPER) {
                    InputMode inputMode = INPUT_MODE_UNK_0;
                    if (!mbIsUpperCase)
                        inputMode = INPUT_MODE_ABC_LOWER;

                    changeKeyTop(mpLangDepData->keySets[inputMode]->pPaneNameToCharCode);
                }
            }
            void LayoutByNW4R::goSignInputMode() {
                bool isNumeric = false;
                if (mInputMode == INPUT_MODE_NUMERIC)
                    isNumeric = true;
                mpSignWindow->open(this, isNumeric);
                throwReleaseForAll();
            }

            void LayoutByNW4R::doNumericMode(bool isNumeric) {
                mbIsNumeric = isNumeric;
                if (isNumeric) {
                    input::HKBManager::getInstance().SetModifierState(0x100, 0x100);
                    getLanguage();
                    changeInputMode(INPUT_MODE_NUMERIC);
                    if (mpMgr->getToolBar() != NULL) {
                        mpMgr->getToolBar()->setQwerty(false);
                    }
                }
                if (isNumeric) {
                    setVisible("W_smlCptChngeBT", !isNumeric);
                    setVisible("W_CPkey_09", !isNumeric);
                    setVisible("P_CPkey_dakuten", !isNumeric);
                    setVisible("W_smlCptChngeBT", !isNumeric);
                    setVisible("W_prdcModeBT_EU", !isNumeric);
                    setVisible("W_othersBT_EU", !isNumeric);
                    setVisible("W_spaceBT_JP", !isNumeric);
                    setVisible("W_smlCptChngeBT", !isNumeric);
                    setVisible("W_othersBT_JP", !isNumeric);
                    setVisible("W_CPkey_Prdc_JP", !isNumeric);
                    setVisible("W_CPkey_09", !isNumeric);
                    setVisible("W_CPkey_11", !isNumeric);
                    setVisible("W_ChngTag_00", !isNumeric);
                    setVisible("W_ChngTag_01", !isNumeric);
                    setVisible("W_ChngTag_02", !isNumeric);
                    setVisible("W_ChngTag_03", !isNumeric);
                }
            }
            void LayoutByNW4R::doNumericWithDotMode(bool isNumericWithDot) {
                doNumericMode(isNumericWithDot);
                setString("T_CPkey_11", L".");
                setVisible("W_CPkey_11", isNumericWithDot);
                mbIsNumericWithDot = true;
            }
            void LayoutByNW4R::setLineFeedButton(bool lineFeedButtonEnabled) {
                mbLineFeedButtonEnabled = lineFeedButtonEnabled;
                setVisible("W_CPkey_LF", mbLineFeedButtonEnabled);
            }
            void LayoutByNW4R::setPredictLanguageButton(bool prdcLangButtonEnabled) {
                setVisible("W_prdcModeBT_EU", prdcLangButtonEnabled);
            }
            void LayoutByNW4R::setSignWindowButton(bool signWindowButtonEnabled) {
                if (!signWindowButtonEnabled) {
                    setVisible("W_othersBT_EU", signWindowButtonEnabled);
                    setVisible("W_othersBT_JP", signWindowButtonEnabled);
                } else {
                    setVisible("W_othersBT_EU", false);
                    setVisible("W_othersBT_JP", false);
                    if (getLanguage() == JP) {
                        setVisible("W_othersBT_JP", true);
                    } else {
                        setVisible("W_othersBT_EU", true);
                    }
                }
            }
            void LayoutByNW4R::setInputMode(InputMode newMode) {
                if (mpLangDepData->keySets[mInputMode] == NULL) {
                    newMode = INPUT_MODE_NUMERIC;
                }
                changeInputMode(newMode);
                getAnmPane(INPUT_MODE_UNK_0)->changeAnimation(0);
                getAnmPane(INPUT_MODE_ABC_LOWER)->changeAnimation(0);
                getAnmPane(INPUT_MODE_ABC_UPPER)->changeAnimation(0);
                getAnmPane(INPUT_MODE_NUMERIC)->changeAnimation(0);
                getAnmPane(mInputMode)->changeAnimation(5);
                mpLayout->Animate();
                mpLayout->CalculateMtx(mDrawInfo);
            }
            void LayoutByNW4R::setUpperCaseJP(bool isUpperCaseJP) {
                if (getLanguage() == JP) {
                    mbIsUpperCase = isUpperCaseJP;
                }
            }

            bool LayoutByNW4R::updateInput(input::HKBManager& hkbManager) {
                if (mpMgr->getToolBar()->isEnableKeytopChange()) {
                    input::HKBManager::KeySet keySet = hkbManager.GetTriggeredKeySet();
                    if (keySet.IsValid()) {
                        if (mpHeldButtonData != NULL) {
                            OnKeyData data = {};
                            data.paneName = mpHeldButtonData->szPaneName;
                            onKey(gui::EventHandler::ON_LEFT, &data);
                        }
                        changeAnimationAllToNormal();
                        mpMgr->getToolBar()->setQwertyWithSE(true);
                        if (!mpMgr->getPCKeyboard()->isABC()) {
                            mpMgr->getPCKeyboard()->setABC(true);
                        }
                    }
                } else {
                    input::HKBManager::KeySet curr = hkbManager.GetTriggeredKeySet();
                    for (; curr.IsValid(); curr = curr.GetNext()) {
                        nw4rmanager::AnmPane* pane = NULL;
                        u8 keyCode = curr.GetKey();
                        wchar_t ch = curr.GetWChar();
                        switch (keyCode) {
                            case KBD_KEY_KEYBOARD_ENTER:
                            case KBD_KEY_KEYPAD_ENTER:
                                if (hkbManager.GetModifierState() & KBD_HID_MOD_ALT)
                                    break;

                                pane = searchAnmPane("W_CPkey_LF");
                                break;

                            default:
                                pane = searchAnmPane(ch);
                                break;
                        }
                        if (pane != NULL) {
                            pane->onAnmEvent(nw4rmanager::AnmPane::PE_0);
                        }
                    }

                    curr = hkbManager.GetRepeatedKeySet();
                    for (; curr.IsValid(); curr = curr.GetNext()) {
                        nw4rmanager::AnmPane* pane = NULL;
                        u8 keyCode = curr.GetKey();
                        wchar_t ch = curr.GetWChar();
                        switch (keyCode) {
                            case KBD_KEY_KEYBOARD_BACKSPACE:
                                if (hkbManager.GetModifierState() & KBD_HID_MOD_ALT)
                                    break;
                            case KBD_KEY_KEYBOARD_DELETE:
                                pane = searchAnmPane("W_CPkey_DELETE");
                                break;
                        }
                        if (pane != NULL) {
                            pane->onAnmEvent(nw4rmanager::AnmPane::PE_0);
                        }
                    }
                }
                return false;
            }

            void LayoutByNW4R::setLangKeyActive(bool langKeyActive) {
                mbLangKeyActive = langKeyActive;
                if (getLanguage() == KR || getLanguage() == CN) {
                    if (langKeyActive) {
                        setInputMode(INPUT_MODE_UNK_0);
                    } else {
                        if (getInputMode() == INPUT_MODE_UNK_0) {
                            setInputMode(INPUT_MODE_ABC_LOWER);
                        }
                    }
                }
                if (getLanguage() == KR || getLanguage() == CN) {
                    setVisible("W_ChngTag_00", langKeyActive);
                    setVisible("T_ChngTag_00", langKeyActive);
                }
            }

            void LayoutByNW4R::resetHoldingButton() {
                mpHeldButtonData = NULL;
                mHeldButtonCharIdx = 0;
            }

            void CellPhoneAnmPane::changeAnimation(u32 id) {
                mCurrAnimId = id;
                nw4rmanager::AnmPane::changeAnimation(id == 7 ? 2 : id);
            }
            void CellPhoneAnmPane::onAnmEvent(AnmPaneEvent paneEvent) {
                switch (mCurrAnimId) {
                    case 0:
                        if (paneEvent == PE_1) {
                            changeAnimation(1);
                        }
                        if (paneEvent == PE_0) {
                            changeAnimation(7);
                        }
                        break;
                    case 1:
                        if (paneEvent == PE_4) {
                            changeAnimation(3);
                        }
                        if (paneEvent == PE_2) {
                            changeAnimation(2);
                        }
                        if (paneEvent == PE_0) {
                            changeAnimation(4);
                        }
                        break;
                    case 3:
                        if (paneEvent == PE_2) {
                            changeAnimation(2);
                        }
                        if (paneEvent == PE_0) {
                            changeAnimation(4);
                        }
                        break;
                    case 2:
                        if (paneEvent == PE_4) {
                            changeAnimation(0);
                        }
                        if (paneEvent == PE_1) {
                            changeAnimation(1);
                        }
                        if (paneEvent == PE_0) {
                            changeAnimation(7);
                        }
                        break;
                    case 4:
                        if (paneEvent == PE_4) {
                            changeAnimation(3);
                        }
                        if (paneEvent == PE_2) {
                            changeAnimation(2);
                        }
                        if (paneEvent == PE_0) {
                            changeAnimation(4);
                        }
                        break;
                    case 7:
                        if (paneEvent == PE_4) {
                            changeAnimation(0);
                        }
                        if (paneEvent == PE_1) {
                            changeAnimation(1);
                        }
                        if (paneEvent == PE_0) {
                            changeAnimation(7);
                        }
                }
            }

            void CellPhoneControlAnmPane::onAnmEvent(AnmPaneEvent paneEvent) {
                if (paneEvent == PE_5 && mCurrAnimId != 6) {
                    if (mCurrAnimId == 5) {
                        changeAnimation(6);
                        return;
                    }
                    if (mCurrAnimId != 0 && mCurrAnimId != 2) {
                        changeAnimation(2);
                        return;
                    }
                }
                if (paneEvent == PE_0) {
                    changeAnimation(4);
                    return;
                }

                switch (mCurrAnimId) {
                    case 0:
                        if (paneEvent == PE_1) {
                            changeAnimation(1);
                        }
                        break;
                    case 1:
                        if (paneEvent == PE_4) {
                            changeAnimation(3);
                        }
                        if (paneEvent == PE_2) {
                            changeAnimation(2);
                        }
                        if (paneEvent == PE_0) {
                            changeAnimation(4);
                        }
                        break;
                    case 3:
                        if (paneEvent == PE_2) {
                            changeAnimation(2);
                        }
                        if (paneEvent == PE_0) {
                            changeAnimation(4);
                        }
                        break;
                    case 2:
                        if (paneEvent == PE_4) {
                            changeAnimation(0);
                        }
                        break;
                    case 6:
                        if (paneEvent == PE_4) {
                            changeAnimation(0);
                        }
                        if (paneEvent == PE_1) {
                            changeAnimation(1);
                        }
                        break;
                    case 4:
                        if (paneEvent == PE_4) {
                            changeAnimation(5);
                        }
                        break;
                }
            }

            bool isKeyPane(const char* paneName) {
                for (int i = 0; i < 12; i++) {
                    if (util::strcmp(paneName, csPaneNameNormalKey[i])) {
                        return true;
                    }
                }
                return false;
            }
            void EventHandler::onTiEvent(gui::PaneComponent* paneComponent, u32 event, Input* input) {
                CellPhoneAnmPane* pane;
                const char* paneName = paneComponent->getPane()->GetName();
                char acStack_3c[0x11];
                char acStack_50[0x11];

                if (paneName[0] == 'B') {
                    util::replaceChar(acStack_3c, 0x11, paneName, 0, 'W');
                    pane = (CellPhoneAnmPane*)mpLyt->searchAnmPane(acStack_3c);
                    if (pane != NULL) {
                        switch (event) {
                            case ON_TRIG:
                                if (!(input->trig & WPAD_BUTTON_A) && (!(input->trig & WPAD_BUTTON_B) || !isKeyPane(paneName)))
                                    break;

                                if (pane->getKeyType() == 1) {
                                    nw4r::ut::List& paneList = mpLyt->getAnmPaneList();
                                    CellPhoneAnmPane* currPane;
                                    for (currPane = (CellPhoneAnmPane*)nw4r::ut::List_GetNext(&paneList, NULL); currPane != NULL;
                                         currPane = (CellPhoneAnmPane*)nw4r::ut::List_GetNext(&paneList, currPane)) {
                                        if (currPane != pane && currPane->getKeyType() == 1) {
                                            currPane->onAnmEvent(nw4rmanager::AnmPane::PE_5);
                                        }
                                    }
                                }
                                pane->onAnmEvent(nw4rmanager::AnmPane::PE_0);
                                break;

                            case ON_LEFT:
                                pane->onAnmEvent(nw4rmanager::AnmPane::PE_2);
                                break;

                            case ON_POINT:
                                mpEventObserver->onSE(sound::SE_SELECT);
                                mpLyt->setPaneLastDrawReceived(pane->getPane());
                                pane->onAnmEvent(nw4rmanager::AnmPane::PE_1);
                                break;
                        }
                    }
                }

                // TODO: This is a thing.
                OnKeyData local_54 = {};
                local_54.paneName = paneName;
                if (event == ON_TRIG) {
                    if (input->trig & WPAD_BUTTON_A) {
                        local_54.wasButtonB = false;
                        mpLyt->onKey(ON_TRIG, &local_54);
                    } else if (input->trig & WPAD_BUTTON_B) {
                        if (isKeyPane(paneName)) {
                            local_54.wasButtonB = true;
                            mpLyt->onKey(ON_TRIG, &local_54);
                            paneComponent->setFlightDuration(input->chan, 0);
                        }
                    }
                }
                if (event == nw4rmanager::AnmPane::PE_1) {
                    mpLyt->onKey(ON_LEFT, &local_54);
                }
                if (event == nw4rmanager::AnmPane::PE_2 && (input->hold & WPAD_BUTTON_A) && !(input->trig & WPAD_BUTTON_A) &&
                    (util::strcmp(csPaneNameNormalKey[13], paneName) || util::strcmp(csPaneNameNormalKey[16], paneName)) &&
                    paneComponent->isDragging(input->chan) != 0) {
                    u32 flightDuration = mpLyt->getFlightDuration(input->chan, paneName);
                    if (flightDuration >= 30 && flightDuration % 9 == 0) {
                        util::replaceChar(acStack_50, 0x11, paneName, 0, 'W');
                        nw4rmanager::AnmPane* pane = mpLyt->searchAnmPane(acStack_50);
                        pane->onAnmEvent(nw4rmanager::AnmPane::PE_0);
                        mpLyt->onKey(ON_TRIG, &local_54);
                    }
                }
                if (event == nw4rmanager::AnmPane::PE_2 && mpLyt->getFlightDuration(input->chan, paneName) == 90) {
                    local_54.unk_0x5 = true;
                    mpLyt->onKey(ON_LEFT, &local_54);
                }
            }

            bool LayoutByNW4R::updateInput(int point, f32 x, f32 y, u32 trig, u32 hold, u32 release, void* data) {
                return nw4rmanager::Layout::updateInput(point, x, y, trig, hold, release, data);
            }

            // Header-defined?
            void Base::doInput() {
            }
            bool Base::isUpperCase() {
                return mbIsUpperCase;
            }
            bool Base::isHoldingButton() const {
                return mpHeldButtonData != NULL;
            }
            bool Base::isNumericWithDot() const {
                return mbIsNumericWithDot;
            }
            bool Base::isNumeric() const {
                return mbIsNumeric;
            }
            bool Base::isLocked() const {
                return mbIsLocked;
            }
            int Base::getType() {
                return 1;
            }

            void LayoutByNW4R::setSignWindow(signwindow::LayoutByNW4R* signWindow) {
                mpSignWindow = signWindow;
            }
            void LayoutByNW4R::setPredictLanguageDialog(predictlang::LayoutByNW4R* predictLangDialog) {
                mpPredictLangDialog = predictLangDialog;
            }
            void LayoutByNW4R::setCommandReceiver(CommandReceiver* cmdRecv) {
                CommandSender::setCommandReceiver(cmdRecv);
                init();
            }
            void Base::setUpperCaseJP(bool isUpperCaseJP) {
            }
            void Base::draw() {
            }
            // CellPhoneControlAnmPane::~CellPhoneControlAnmPane() {
            // }
        }  // namespace cellphonetype
    }  // namespace keyboard
}  // namespace textinput
