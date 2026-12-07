#include "keyboard/MyTiInputForm.h"

#include <new>

namespace textinput {
    namespace extend {
        namespace memo {
            struct AnimationFile {
                u32 id;               // 0x00
                char fileName[0x40];  // 0x04
            };
            struct PaneToAnimation {
                PaneType type;                    // 0x00
                const char* paneName;             // 0x04
                u32 count;                        // 0x08
                const AnimationFile* pAnims[12];  // 0x0C
            };
            struct GroupToAnimation {
                GroupId gId;
                GroupAnimId animIds[3];
            };

            const char* scPaneName[] = {"N_Header", "N_Body", "B_Body", "N_Footer", "Nigaoe", "T_Nigaoe", "B_Nigaoe", "T_Letter", "T_TouchLetter"};

            // clang-format off
            const AnimationFile csAninationFile[] = {
                {ANIM_NORMAL,     "my_Memo_a_normal.brlan"},
                {ANIM_MAIL_IN,    "my_Memo_a_MailIn.brlan"},
                {ANIM_MAIL_OUT,   "my_Memo_a_MailOut.brlan"},
                {ANIM_SEND_OUT,   "my_Memo_a_SendOut.brlan"},
                {ANIM_NIGAOE_IN,  "my_Memo_a_NigaoeFoucusIn.brlan"},
                {ANIM_NIGAOE_OUT, "my_Memo_a_NigaoeFoucusOut.brlan"},
            };
            const PaneToAnimation csPaneToAnimation[] = {
                {PANE_WHOLE,  "N_Memo", 4, {&csAninationFile[ANIM_NORMAL], &csAninationFile[ANIM_MAIL_IN], &csAninationFile[ANIM_MAIL_OUT], &csAninationFile[ANIM_SEND_OUT]}},
                {PANE_NIGAOE, "Nigaoe", 2, {&csAninationFile[ANIM_NIGAOE_IN], &csAninationFile[ANIM_NIGAOE_OUT]}},
            };
            const AnimationFile csGroupAninationFile[] = {
                {GANIM_OFF,       "my_Memo_a_Off.brlan"},
                {GANIM_APPEAR,    "my_Memo_a_Appear.brlan"},
                {GANIM_LOST,      "my_Memo_a_Lost.brlan"},
                {GANIM_ACT_END,   "my_Memo_a_HDActionEnd.brlan"},
                {GANIM_ACT_START, "my_Memo_a_HDActionStart.brlan"},
                {GANIM_LOOP,      "my_Memo_a_Loop.brlan"},
                {GANIM_SELECT,    "my_Memo_a_Select.brlan"},
                {GANIM_FOCUS_OFF, "my_Memo_a_FocusOff.brlan"},
                {GANIM_FOCUS_ON,  "my_Memo_a_FocusOn.brlan"},
            };
            const GroupToAnimation csGroupToAnimation[] = {
                {GID_LOOP,       {GANIM_LOOP, GANIM_MAX, GANIM_MAX}},
                {GID_FOCUS_R,    {GANIM_FOCUS_ON, GANIM_FOCUS_OFF, GANIM_MAX}},
                {GID_FOCUS_L,    {GANIM_FOCUS_ON, GANIM_FOCUS_OFF, GANIM_MAX}},
                {GID_ACTION_R,   {GANIM_SELECT, GANIM_MAX, GANIM_MAX}},
                {GID_ACTION_L,   {GANIM_SELECT, GANIM_MAX, GANIM_MAX}},
                {GID_END_L,      {GANIM_LOST, GANIM_APPEAR, GANIM_MAX}},
                {GID_END_R,      {GANIM_LOST, GANIM_APPEAR, GANIM_MAX}},
                {GID_HDACTION_L, {GANIM_ACT_START, GANIM_ACT_END, GANIM_MAX}},
                {GID_HDACTION_R, {GANIM_ACT_START, GANIM_ACT_END, GANIM_MAX}},
            };
            // clang-format on

            InputForm::~InputForm() {
                mpSendString->~Decolated();
                MEMFreeToAllocator(mpAllocator, mpSendString);
                MEMFreeToAllocator(mpAllocator, mpDefaultNigaoe);
            }

            void InputForm::setAddScroll(f32 scroll, bool up, bool down) {
                setScroll(mfScroll + scroll);
                if (up && !mbScrollUp) {
                    mpScrollButton->changeAnimation(false, 4);
                } else if (down && !mbScrollDown) {
                    mpScrollButton->changeAnimation(true, 4);
                }
                if (!up && mbScrollUp) {
                    mpScrollButton->changeAnimation(false, 3);
                } else if (!down && mbScrollDown) {
                    mpScrollButton->changeAnimation(true, 3);
                }
                mbScrollUp = up;
                mbScrollDown = down;
            }

            void InputForm::moveCursorUp() {
                f32 newPos = mfCursorY - getLineHeight() + 1.0f;
                if (newPos <= 0.0f) {
                    u32 start, end;
                    mpString->getCursorPos(&start, &end);
                    if (start == 0 && end == 0) {
                        onSE(sound::SE_CHAR_CURSOR_FIX);
                    } else {
                        onSE(sound::SE_CHAR_CURSOR);
                    }
                    setCursorPos(mpString, 0);
                } else {
                    setCursorPos(mpString, calcCursorPos(mfCursorX, newPos - mfScroll));
                    onSE(sound::SE_CHAR_CURSOR);
                }
                meScrollFlag = SF_ScrollOn;
            }
            void InputForm::moveCursorDown() {
                f32 newPos = mfCursorY + getLineHeight() + 1.0f;
                if (newPos / getLineHeight() >= getLine()) {
                    u32 start, end;
                    mpString->getCursorPos(&start, &end);
                    if (start == mpString->getLength() && end == mpString->getLength()) {
                        onSE(sound::SE_CHAR_CURSOR_FIX);
                    } else {
                        onSE(sound::SE_CHAR_CURSOR);
                    }
                    setCursorPos(mpString, mpString->getLength());
                } else {
                    setCursorPos(mpString, calcCursorPos(mfCursorX, newPos - mfScroll));
                    onSE(sound::SE_CHAR_CURSOR);
                }
                meScrollFlag = SF_ScrollOn;
            }

            void InputForm::onCommand(INPUT_COMMAND command, void* arg) {
                if (meEditMode == EM_Edit) {
                    onCommandOnEditMode(command, arg);
                } else if (meEditMode == EM_Disp) {
                    onCommandOnDispMode(command, arg);
                } else {
                    switch (command) {
                        case CMD_CONFIRM_INPUT:
                        case CMD_COMMIT_PREDICTED:
                        case CMD_SET_PREDICT_MODE:
                        case CMD_GET_PREDICT_MODE:
                            inputform::LayoutByNW4R::onCommand(command, arg);
                            break;

                        case CMD_ENTER:
                        case CMD_DPAD_L:
                        case CMD_DPAD_R:
                        case CMD_DPAD_U:
                        case CMD_DPAD_D:
                        case CMD_AFTER_TB_A_BTN_TRIG:
                        case CMD_AFTER_TB_A_BTN_RELEASE:
                        case CMD_TEXTBOX_A_BTN_TRIG:
                        case CMD_TEXTBOX_A_BTN_RELEASE:
                        case CMD_TEXTBOX_A_BTN_HOLD:
                        case INPUT_COMMAND_17:
                        case CMD_SET_TRANSLATE_MODE:
                        case CMD_CHANGE_KANA_MODE:
                        case CMD_SET_FIX_MODE:
                        case CMD_SET_PREDICTED_IDX:
                        case CMD_CLEAR_PREDICTED_IDX:
                        case CMD_DO_SCROLL:
                        case CMD_KANA_TOGGLE_DAKUTEN:
                        case CMD_KANA_TOGGLE_HANDAKU:
                        case CMD_KANA_CYCLE_TYPES:
                        case CMD_KANA_TOGGLE_SMALL:
                        case INPUT_COMMAND_30:
                        default:
                            break;
                    }
                }
            }

            void InputForm::onCommandOnEditMode(INPUT_COMMAND command, void* arg) {
                switch (command) {
                    case CommandReceiver::CMD_DO_SCROLL:
                        if (!mExScrollAnm.isActive()) {
                            if (((Scroll*)arg)->y < 0.0f) {
                                mExScrollAnm.startAnm(mfScroll, mfScroll + getLineHeight(), 15.0f, NULL, NULL);
                            } else {
                                mExScrollAnm.startAnm(mfScroll, mfScroll - getLineHeight(), 15.0f, NULL, NULL);
                            }
                            onSE(sound::SE_LINE_SCROLL);
                        }
                        break;

                    default:
                        inputform::LayoutByNW4R::onCommand(command, arg);
                        break;
                }
            }

            void InputForm::onCommandOnDispMode(INPUT_COMMAND command, void* arg) {
                switch (command) {
                    case CMD_TEXTBOX_A_BTN_TRIG: {
                        nw4r::math::VEC2* data = (nw4r::math::VEC2*)arg;
                        nw4r::math::VEC2 leftTop = getGlobalLeftTopPos();

                        s32 targetLineIdx = (data->y - leftTop.y) / getLineHeight();
                        if (targetLineIdx > getLine() - 1) {
                            targetLineIdx = getLine() - 1;
                        }
                        if (getLine() > 1 && targetLineIdx >= getLine() - 1) {
                            targetLineIdx = getLine() - 2;
                        }

                        mfScrollFrom = mfScroll;
                        mfScrollTo = targetLineIdx * getLineHeight();

                        nw4r::math::VEC2 translatedPos;
                        translatedPos.x = data->x;
                        translatedPos.y = data->y - mfScroll;
                        inputform::LayoutByNW4R::onCommand(CMD_TEXTBOX_A_BTN_TRIG, &translatedPos);

                        FormPress::FormPressData formPressData;
                        formPressData.targetLine = targetLineIdx;
                        FormPress formPress;
                        formPress.flag = 0;
                        formPress.data = &formPressData;
                        inputform::LayoutByNW4R::onCommand(CMD_TOUCH_FORM_IN_DISPLAY, &formPress);
                        mbEdited = true;
                        CandidateBoxCaller::resetCandidate();
                        CandidateBoxCaller::makeEmptyCandidate();
                        break;
                    }

                    case CMD_GET_PREDICT_MODE:
                    case CMD_SET_PREDICT_MODE:
                    case CMD_NOTIFY_CHANGE_MODE:
                        inputform::LayoutByNW4R::onCommand(command, arg);
                        break;

                    default:
                        break;
                }
            }

            void InputForm::create(MEMAllocator* allocator, inputform::EditBuffer* editBuffer) {
                inputform::LayoutByNW4R::create(allocator, editBuffer);
                mpSendString = new (MEMAllocFromAllocator(allocator, sizeof(tistring::Decolated))) tistring::Decolated(0x400);
                mpSendString->create(allocator);

                MEMFreeToAllocator(allocator, mpEventHandler);
                mpEventHandler = new (MEMAllocFromAllocator(allocator, sizeof(EventHandler))) EventHandler(this);
                mpEventHandler->setEventObserver(mpEventObserver);
                mpPaneManager->changeEventHandler(mpEventHandler);

                mpDefaultNigaoe = (GXTexObj*)MEMAllocFromAllocator(allocator, sizeof(GXTexObj));
                getNigaoePaneMaterial()->GetTexture(mpDefaultNigaoe, 0);

                setVisible("P_2l_TextBox", true);
                mpTextboxPane = mpLayout->GetRootPane()->FindPaneByName("T_2l_TextBox");
                mDefaultBoundTrans = mpTextboxPane->GetTranslate();
                mDefaultBoundSize = mpTextboxPane->GetSize();

                mpBoundingPane = mpLayout->GetRootPane()->FindPaneByName("B_2l_TextBox");
                mpPaneManager->getPaneComponentByPane(mpBoundingPane)->setTriggerTarget(false);

                mDrawRect = mpBoundingPane->GetPaneRect(mDrawInfo);
                mDefaultDrawTrans = mpBoundingPane->GetTranslate();
                mDefaultDrawSize = mpBoundingPane->GetSize();

                mpMemoPane = mpLayout->GetRootPane()->FindPaneByName("N_Memo");
                mpMemoRootPane = mpLayout->GetRootPane()->FindPaneByName("N_MemoRoot");

                setScroll(0.0f);
                mnLine = 1;
                mfScrollFrom = 0.0f;
                mfScrollTo = 0.0f;
                PSMTXIdentity(mDrawMtx);
                PSMTXIdentity(mBoundMtx);
                createAnimation(allocator);

                mpScrollButton = new (MEMAllocFromAllocator(allocator, sizeof(ScrollButton))) ScrollButton(mpLayout);
                mpScrollButton->create(allocator, mpMultiArcResourceAccessor);
            }

            void InputForm::createAnimation(MEMAllocator* allocator) {
                for (u16 i = 0; i < ARRAY_LENGTH(csPaneToAnimation); i++) {
                    const PaneToAnimation* currPaneToAnim = &csPaneToAnimation[i];
                    AnmPane* pane = NULL;
                    switch (currPaneToAnim->type) {
                        case PANE_WHOLE:
                            pane = new (MEMAllocFromAllocator(allocator, sizeof(WholePane))) WholePane(getPane(currPaneToAnim->paneName), NULL);
                            break;
                        case PANE_NIGAOE:
                            pane = new (MEMAllocFromAllocator(allocator, sizeof(NigaoePane))) NigaoePane(getPane(currPaneToAnim->paneName), NULL);
                            break;
                    }
                    nw4r::ut::List_Append(&mAnmPanes, pane);

                    for (u16 j = 0; j < currPaneToAnim->count; j++) {
                        void* anmResBuf = mpMultiArcResourceAccessor->GetResource(0, currPaneToAnim->pAnims[j]->fileName);
                        AnimTransformPane* animTransformPane =
                            (AnimTransformPane*)getLayout()->CreateAnimTransform(anmResBuf, mpMultiArcResourceAccessor);
                        pane->addAnimation(allocator, currPaneToAnim->pAnims[j]->id, animTransformPane, false, true);
                    }
                }
            }

            const char* csGroupName[] = {"G_ArwRoop",  "G_ArwR_Focus", "G_ArwL_Focus", "G_ArwR_Ac",  "G_ArwL_Ac",
                                         "G_ArwL_End", "G_ArwR_End",   "G_ArwL_HDAc",  "G_ArwR_HDAc"};
            void ScrollButton::create(MEMAllocator* allocator, nw4r::lyt::MultiArcResourceAccessor* resAccessor) {
                for (int i = 0; i < 9; i++) {
                    mbAnimGroupUsedFlags[i] = false;

                    nw4r::lyt::Group* group = mpTiLayout->GetGroupContainer()->FindGroupByName(csGroupName[i]);
                    mpAnimGroups[i] = new (MEMAllocFromAllocator(allocator, sizeof(nw4rmanager::AnimPaneGroup))) nw4rmanager::AnimPaneGroup(group);

                    for (nw4r::lyt::PaneLinkList::Iterator it = group->GetPaneList().GetBeginIter(); it != group->GetPaneList().GetEndIter(); it++) {
                        SimpleAnmPane* ptVar4 = new (MEMAllocFromAllocator(allocator, sizeof(SimpleAnmPane))) SimpleAnmPane(it->mTarget, NULL);

                        for (u16 j = 0; j < 3; j++) {
                            GroupAnimId animId = csGroupToAnimation[i].animIds[j];
                            if (animId != GANIM_MAX) {
                                void* resource = resAccessor->GetResource(NULL, csGroupAninationFile[animId].fileName);
                                AnimTransformPane* animTransformPane = (AnimTransformPane*)mpTiLayout->CreateAnimTransform(resource, resAccessor);

                                bool shouldLoop = false;
                                if (animId == GANIM_LOOP)
                                    shouldLoop = true;

                                ptVar4->addAnimation(allocator, animId, animTransformPane, shouldLoop, false);
                            }
                        }
                        mpAnimGroups[i]->addAnimPane(ptVar4);
                    }
                }
                changeAnimation(true, GANIM_LOOP);
                changeAnimation(false, GANIM_LOOP);
                changeAnimation(true, GANIM_LOST);
                changeAnimation(false, GANIM_LOST);

                // That's a lot of calcs!
                // Likely here to finish the ANIM_****_OUT animations to set up
                // the scale right.
                // A bit of a hack due to the brlyt or brlan being set up
                // incorrectly perhaps?
                for (int i = 0; i < 10; i++) {
                    calc();
                }
            }

            void ScrollButton::calc() {
                for (int i = 0; i < (int)ARRAY_LENGTH(mpAnimGroups); i++) {
                    mpAnimGroups[i]->calc();
                }
            }

            void ScrollButton::changeAnimation(bool isDown, u32 animId) {
                meAnimId = animId;
                if (isDown) {
                    switch (animId) {
                        case GANIM_OFF:
                            meGroupId = GID_LOOP;
                            break;
                        case GANIM_APPEAR:
                            meGroupId = GID_END_L;
                            break;
                        case GANIM_LOST:
                            meGroupId = GID_END_L;
                            break;
                        case GANIM_ACT_END:
                            if (!mbInActionD)
                                return;
                            meGroupId = GID_HDACTION_R;
                            mbInActionD = false;
                            break;
                        case GANIM_ACT_START:
                            if (mbInActionD)
                                return;
                            meGroupId = GID_HDACTION_R;
                            mbInActionD = true;
                            break;
                        case GANIM_LOOP:
                            meGroupId = GID_LOOP;
                            break;
                        case GANIM_SELECT:
                            meGroupId = GID_ACTION_L;
                            break;
                        case GANIM_FOCUS_OFF:
                            meGroupId = GID_FOCUS_L;
                            break;
                        case GANIM_FOCUS_ON:
                            meGroupId = GID_FOCUS_L;
                            break;
                    }
                } else {
                    switch (animId) {
                        case GANIM_OFF:
                            meGroupId = GID_LOOP;
                            break;
                        case GANIM_APPEAR:
                            meGroupId = GID_END_R;
                            break;
                        case GANIM_LOST:
                            meGroupId = GID_END_R;
                            break;
                        case GANIM_ACT_END:
                            if (!mbInActionU)
                                return;
                            meGroupId = GID_HDACTION_L;
                            mbInActionU = false;
                            break;
                        case GANIM_ACT_START:
                            if (mbInActionU)
                                return;
                            meGroupId = GID_HDACTION_L;
                            mbInActionU = true;
                            break;
                        case GANIM_LOOP:
                            meGroupId = GID_LOOP;
                            break;
                        case GANIM_SELECT:
                            meGroupId = GID_ACTION_R;
                            break;
                        case GANIM_FOCUS_OFF:
                            meGroupId = GID_FOCUS_R;
                            break;
                        case GANIM_FOCUS_ON:
                            meGroupId = GID_FOCUS_R;
                            break;
                    }
                }
                mbAnimGroupUsedFlags[meGroupId] = true;
                mpAnimGroups[meGroupId]->changeAnimation(animId);
            }

            void InputForm::onArrowRPoint() {
                if (meEditMode == EM_Disp) {
                    mpScrollButton->changeAnimation(false, GANIM_FOCUS_ON);
                    onSE(sound::SE_BT_TARGETTING);
                }
            }
            void InputForm::onArrowRLeft() {
                if (meEditMode == EM_Disp) {
                    mpScrollButton->changeAnimation(false, GANIM_FOCUS_OFF);
                }
            }
            void InputForm::onArrowLPoint() {
                if (meEditMode == EM_Disp) {
                    mpScrollButton->changeAnimation(true, GANIM_FOCUS_ON);
                    onSE(sound::SE_BT_TARGETTING);
                }
            }
            void InputForm::onArrowLLeft() {
                if (meEditMode == EM_Disp) {
                    mpScrollButton->changeAnimation(true, GANIM_FOCUS_OFF);
                }
            }

            void InputForm::onArrowRTrig() {
                if (meEditMode == EM_Disp && !mExScrollAnm.isActive()) {
                    mpScrollButton->changeAnimation(false, GANIM_SELECT);
                    f32 newScroll = mfScroll - (getLineHeight() * 3.0f);
                    if (newScroll <= getScrollMin()) {
                        newScroll = getScrollMin();
                    }
                    mExScrollAnm.startAnm(mfScroll, newScroll, 15.0f, NULL, NULL);

                    onSE(sound::SE_LINE_SCROLL);
                }
            }
            void InputForm::onArrowLTrig() {
                if (meEditMode == EM_Disp && !mExScrollAnm.isActive()) {
                    mpScrollButton->changeAnimation(true, GANIM_SELECT);
                    f32 newScroll = mfScroll + (getLineHeight() * 3.0f);
                    if (newScroll >= getScrollMax()) {
                        newScroll = getScrollMax();
                    }
                    mExScrollAnm.startAnm(mfScroll, newScroll, 15.0f, NULL, NULL);

                    onSE(sound::SE_LINE_SCROLL);
                }
            }

            bool InputForm::updateInput(int chan, f32 x, f32 y, u32 trig, u32 hold, u32 release, void* data) {
                if (meEditMode == EM_Disp) {
                    if (hold & WPAD_BUTTON_B) {
                        return inputform::LayoutByNW4R::updateInput(chan, 0.0f, 0.0f, 0, 0, 0, data);
                    }

                    if (trig & WPAD_BUTTON_UP) {
                        mpScrollButton->changeAnimation(false, GANIM_ACT_START);
                    }
                    if (release & WPAD_BUTTON_UP) {
                        mpScrollButton->changeAnimation(false, GANIM_ACT_END);
                    }
                    if (trig & WPAD_BUTTON_DOWN) {
                        mpScrollButton->changeAnimation(true, GANIM_ACT_START);
                    }
                    if (release & WPAD_BUTTON_DOWN) {
                        mpScrollButton->changeAnimation(true, GANIM_ACT_END);
                    }
                    if (hold & WPAD_BUTTON_UP) {
                        if (getScrollMin() <= mfScroll) {
                            setScroll(mfScroll - 3.5f);
                            if (mfScroll <= getScrollMin()) {
                                setScroll(getScrollMin());
                            } else {
                                onSE(sound::SE_MESSAGE_SCROLL);
                            }
                        }
                        mpScrollButton->changeAnimation(false, GANIM_ACT_START);
                    } else {
                        mpScrollButton->changeAnimation(false, GANIM_ACT_END);
                    }
                    if (hold & WPAD_BUTTON_DOWN) {
                        if (getScrollMax() >= mfScroll) {
                            setScroll(mfScroll + 3.5f);
                            if (mfScroll >= getScrollMax()) {
                                setScroll(getScrollMax());
                            } else {
                                onSE(sound::SE_MESSAGE_SCROLL);
                            }
                        }
                        mpScrollButton->changeAnimation(true, GANIM_ACT_START);
                    } else {
                        mpScrollButton->changeAnimation(true, GANIM_ACT_END);
                    }
                }
                return inputform::LayoutByNW4R::updateInput(chan, x, y, trig, hold, release, data);
            }
            bool InputForm::updateInput(textinput::input::HKBManager& hkbManager) {
                return inputform::LayoutByNW4R::updateInput(hkbManager);
            }

            void InputForm::init() {
                if (mpTextboxPane != NULL) {
                    mCharColor.Set(0x14, 0x14, 0x14, 0xFF);
                }
                mbAbleToUp = false;
                mbAbleToDown = false;

                searchAnmPane("P_txtScrll_UP")->changeAnimation(GANIM_FOCUS_OFF);
                searchAnmPane("P_txtScrll_DOWN")->changeAnimation(GANIM_FOCUS_OFF);

                mbGoodBye = false;
                mbEditScrollUp = false;
                mbEditScrollDown = false;

                setScroll(0.0f);
                mfScrollFrom = 0.0f;
                mfScrollTo = 0.0f;

                resetRelation();
                updateCandidateState_();
                setLineDrawInfo(true, 10);
            }

            void InputForm::draw() {
                setProjectionMtx();
                drawHeader();
                drawBody();
                drawFooter();
                if (meEditMode == EM_Edit) {
                    getPane("N_txt_scrl")->Draw(mDrawInfo);
                }

                inputform::Base::draw();
                if (meEditMode == EM_Disp) {
                    setProjectionMtx();
                    getPane("N_TopBtn_00")->Animate();
                    getPane("N_TopBtn_00")->CalculateMtx(mDrawInfo);
                    getPane("N_TopBtn_00")->Draw(mDrawInfo);
                }

                mnLine = getLine();
                if (mnLine <= 4)
                    mnLine = 4;
            }

            void InputForm::setScroll(f32 scroll) {
                mfScroll = scroll;
                setScrollOffsetY(meEditMode == EM_Edit ? -mfScroll : 0.0f);
            }

            void InputForm::calc() {
                nw4rmanager::Layout::calc();
                muGlobalAlpha = getLayout()->GetRootPane()->GetAlpha();
                mpLayout->Animate();
                mpLayout->CalculateMtx(mDrawInfo);

                mpLayout->GetRootPane()->FindPaneByName("N_Memo")->SetTranslate(nw4r::math::VEC2(0.0f, mfScroll));

                {
                    f32 lineOffs = mnLine * getLineHeight();
                    f32 boundingY = mDefaultDrawTrans.y - (lineOffs - mDefaultDrawSize.height) / 2.0f;
                    mpBoundingPane->SetSize(nw4r::lyt::Size(mpBoundingPane->GetSize().width, lineOffs));
                    mpBoundingPane->SetTranslate(nw4r::math::VEC2(mDefaultDrawTrans.x, boundingY));
                    mpBoundingPane->CalculateMtx(mDrawInfo);
                    AdjustPaneMtx(mDrawMtx, mDrawInfo, mpBoundingPane->GetGlobalMtx());
                }

                {
                    nw4r::ut::Rect boundingRect;
                    boundingRect = mpBoundingPane->GetPaneRect(mDrawInfo);

                    nw4r::math::VEC2 scale(getScale().x, 1.0f);
                    nw4r::math::VEC2 bottomLeft = getBottomLeft(boundingRect);
                    mDrawRect.left = bottomLeft.x;
                    mDrawRect.bottom = bottomLeft.y;
                    mDrawRect.right = bottomLeft.x + scale.x * (boundingRect.right - boundingRect.left);
                    mDrawRect.top = bottomLeft.y + scale.y * (boundingRect.top - boundingRect.bottom);
                }

                f32 lineOffs = mnLine * getLineHeight();
                f32 boundingY = mDefaultBoundTrans.y - (lineOffs - mDefaultBoundSize.height) / 2.0f;
                if (meEditMode == EM_Edit) {
                    lineOffs = getLineHeight() * 2.0f;
                    boundingY = (mDefaultBoundTrans.y - (lineOffs - mDefaultBoundSize.height) / 2.0f) - mfScroll;
                } else {
                    setScrollOffsetY(0.0f);
                }
                mpTextboxPane->SetSize(nw4r::lyt::Size(mpTextboxPane->GetSize().width, lineOffs));
                mpTextboxPane->SetTranslate(nw4r::math::VEC2(mDefaultBoundTrans.x, boundingY));
                mpTextboxPane->CalculateMtx(mDrawInfo);
                AdjustPaneMtx(mBoundMtx, mDrawInfo, mpTextboxPane->GetGlobalMtx());
                AdjustPaneMtx(mMtx.m, mDrawInfo, mpTextboxPane->GetGlobalMtx());

                mRect = mpTextboxPane->GetPaneRect(mDrawInfo);
                muGlobalAlpha = mpTextboxPane->GetAlpha();

                mExScrollAnm.calc();
                if (mExScrollAnm.isActive()) {
                    setScroll(mExScrollAnm.getValue());
                } else {
                    if (meEditMode == EM_Edit) {
                        doAutoScroll();
                        if (!mExScrollAnm.isActive()) {
                            if (mfScroll - getLineHeight() / 2.0f > 0.0f) {
                                if (!mbAbleToUp) {
                                    searchAnmPane("P_txtScrll_UP")->changeAnimation(GANIM_LOOP);
                                    mpPaneManager->getPaneComponentByPane(getPane("B_txtScrll_UP"))->init();
                                }
                                mbAbleToUp = true;
                            } else {
                                if (mbAbleToUp) {
                                    searchAnmPane("P_txtScrll_UP")->changeAnimation(GANIM_SELECT);
                                }
                                mbAbleToUp = false;
                            }
                            if (mfScroll + lineOffs + getLineHeight() / 2.0f < getLine() * getLineHeight()) {
                                if (!mbAbleToDown) {
                                    searchAnmPane("P_txtScrll_DOWN")->changeAnimation(GANIM_LOOP);
                                    mpPaneManager->getPaneComponentByPane(getPane("B_txtScrll_DOWN"))->init();
                                }
                                mbAbleToDown = true;
                            } else {
                                if (mbAbleToDown) {
                                    searchAnmPane("P_txtScrll_DOWN")->changeAnimation(GANIM_SELECT);
                                }
                                mbAbleToDown = false;
                            }
                        }
                    } else {
                        mbAbleToUp = false;
                        mbAbleToDown = false;
                        searchAnmPane("P_txtScrll_UP")->changeAnimation(GANIM_FOCUS_OFF);
                        searchAnmPane("P_txtScrll_DOWN")->changeAnimation(GANIM_FOCUS_OFF);
                        getPane("N_txt_scrl")->Animate();
                        getPane("N_txt_scrl")->CalculateMtx(mDrawInfo);
                    }
                }

                nw4r::lyt::Pane* scrollPane = getPane("N_txt_scrl");
                scrollPane->SetTranslate(nw4r::math::VEC2(scrollPane->GetTranslate().x, 0.0f));
                if (meEditMode == EM_Disp) {
                    mpScrollButton->calc();
                    if (!mbGoodBye) {
                        if (mbEditScrollUp && getScrollMin() >= mfScroll) {
                            mbEditScrollUp = false;
                            mpScrollButton->changeAnimation(false, GANIM_LOST);
                        } else if (!mbEditScrollUp && getScrollMin() < mfScroll) {
                            mbEditScrollUp = true;
                            mpScrollButton->changeAnimation(false, GANIM_APPEAR);
                        }
                        if (mbEditScrollDown && getScrollMax() <= mfScroll) {
                            mbEditScrollDown = false;
                            mpScrollButton->changeAnimation(true, GANIM_LOST);
                        }
                        if (!mbEditScrollDown && getScrollMax() > mfScroll) {
                            mbEditScrollDown = true;
                            mpScrollButton->changeAnimation(true, GANIM_APPEAR);
                        }
                        if (mpNigaoeObserver != NULL) {
                            mpNigaoeObserver->moveNigaoeButton();
                        }
                    }
                }
                inputform::Base::calcCursorTimer();
            }

            void InputForm::doAutoScroll() {
                if (!mExScrollAnm.isActive() && (meScrollFlag == SF_ScrollOn || meScrollFlag == SF_ScrollByBS)) {
                    if (meEditMode == EM_Edit) {
                        f32 lineCenterY = mfCursorY + getLineHeight() / 2.0f;
                        if (mfScroll > lineCenterY) {
                            int scrollLineCount = (mfScroll - mfCursorY) / getLineHeight();
                            mExScrollAnm.startAnm(mfScroll, mfScroll - scrollLineCount * getLineHeight(), 15.0f, NULL, NULL);
                            onSE(sound::SE_LINE_SCROLL);
                        }
                        if (mfScroll + getLineHeight() * 2.0f < lineCenterY) {
                            int scrollLineCount = (int)((lineCenterY - (mfScroll + getLineHeight() * 2.0f)) / getLineHeight()) + 1;
                            mExScrollAnm.startAnm(mfScroll, mfScroll + scrollLineCount * getLineHeight(), 15.0f, NULL, NULL);
                            onSE(sound::SE_LINE_SCROLL);
                        }
                    }
                    meScrollFlag = SF_NoScroll;
                }
            }
            void InputForm::beginDraw(const nw4r::ut::Rect& rect) {
                if (mDrawRect.left == mDrawRect.right) {
                    mDrawRect.right += 0.1f;
                }
                if (mDrawRect.top == mDrawRect.bottom) {
                    mDrawRect.top += 0.1f;
                }
                textdrawer::Base::beginDraw(mDrawRect);
            }
            void InputForm::doScroll(Scroll* scroll) {
            }
            s32 InputForm::calcCursorPos(f32 x, f32 y) {
                u32 line = getLine();
                if (line > muLimitRowNum)
                    line = muLimitRowNum;

                if (y + mfScroll > line * getLineHeight()) {
                    return inputform::Base::calcCursorPos(x, line * getLineHeight());
                } else {
                    return inputform::Base::calcCursorPos(x, y + mfScroll);
                }
            }

            void InputForm::drawCursor(f32 x, f32 y) {
                if (meEditMode != EM_Disp) {
                    inputform::Base::drawCursor(x, y);
                }
            }

            nw4r::math::VEC2 InputForm::getScale() const {
                if (mpMemoRootPane == NULL) {
                    return nw4r::math::VEC2(1.0f, 1.0f);
                } else {
                    return mpMemoRootPane->GetScale();
                }
            }

            void InputForm::drawHeader() {
                getPane(scPaneName[0])->Draw(mDrawInfo);
                getPane("Nigaoe")->Draw(mDrawInfo);
                getPane("T_Nigaoe")->Draw(mDrawInfo);
            }
            void InputForm::drawBody() {
                nw4r::lyt::Pane* pane = getPane(scPaneName[1]);

                f32 yOffset = 0.0f;
                for (int i = 0; i < mnLine; i++) {
                    pane->SetTranslate(nw4r::math::VEC2(0.0f, yOffset));
                    pane->CalculateMtx(mDrawInfo);
                    pane->Draw(mDrawInfo);

                    yOffset -= pane->GetSize().height;
                }
                if (!mbEdited) {
                    getPane("T_TouchLetter")->Draw(mDrawInfo);
                }
            }
            void InputForm::drawFooter() {
                nw4r::lyt::Pane* body = getPane(scPaneName[1]);

                f32 yOffset = (mnLine - 1) * (body->GetSize().height * -1.0f);
                nw4r::lyt::Pane* footer = getPane(scPaneName[3]);
                footer->SetTranslate(nw4r::math::VEC2(0.0f, yOffset));
                footer->CalculateMtx(mDrawInfo);
                footer->Draw(mDrawInfo);
            }

            void InputForm::open() {
                setScroll(0.0f);
                mfScrollFrom = 0.0f;
                mfScrollTo = 0.0f;

                mpLayout->GetRootPane()->SetTranslate(nw4r::math::VEC2(0.0f, 0.0f));

                searchAnmPane("N_Memo")->changeAnimation(ANIM_MAIL_IN);
                searchAnmPane("P_txtScrll_UP")->changeAnimation(GANIM_FOCUS_OFF);
                searchAnmPane("P_txtScrll_DOWN")->changeAnimation(GANIM_FOCUS_OFF);
            }
            void InputForm::close() {
                if (!mbCloseWithSend) {
                    searchAnmPane("N_Memo")->changeAnimation(ANIM_MAIL_OUT);
                } else {
                    searchAnmPane("N_Memo")->changeAnimation(ANIM_SEND_OUT);
                }
                if (mbEditScrollUp) {
                    mpScrollButton->changeAnimation(false, GANIM_LOST);
                    mbEditScrollUp = false;
                }
                if (mbEditScrollDown) {
                    mpScrollButton->changeAnimation(true, GANIM_LOST);
                    mbEditScrollDown = false;
                }
                mbGoodBye = true;
            }
            bool InputForm::isWholePaneInAnimation() {
                return searchAnmPane("N_Memo")->isInAnimation();
            }
            void InputForm::setHeaderCaption(const wchar_t* headerCaption) {
                nw4r::lyt::TextBox* headerTb = (nw4r::lyt::TextBox*)mpLayout->GetRootPane()->FindPaneByName("T_Header");
                headerTb->SetString(headerCaption);
            }
            void InputForm::setMiiName(const wchar_t* miiName) {
                nw4r::lyt::TextBox* miiTb = (nw4r::lyt::TextBox*)mpLayout->GetRootPane()->FindPaneByName("T_Nigaoe");
                miiTb->SetString(miiName);
            }
            void InputForm::setTouchLetterCaption(const wchar_t* letterCaption) {
                nw4r::lyt::TextBox* touchLetterTb = (nw4r::lyt::TextBox*)mpLayout->GetRootPane()->FindPaneByName("T_TouchLetter");
                touchLetterTb->SetString(letterCaption);
                mbEdited = false;
            }
            nw4r::lyt::Pane* InputForm::getNigaoePane() {
                return getPane("Nigaoe");
            }
            nw4r::lyt::Material* InputForm::getNigaoePaneMaterial() {
                return getPane("Nigaoe")->FindMaterialByName("Nigaoe");
            }
            f32 InputForm::getScrollMin() {
                return 0.0f;
            }
            f32 InputForm::getScrollMax() {
                return getDrawBoxHeight() - 100.0f;
            }

            void InputForm::onNigaoeButtonTrig() {
                if (meEditMode == EM_Disp && mpNigaoeObserver != NULL && mpNigaoeObserver->onNigaoeButton()) {
                    onSE(sound::SE_DECIDE);
                }
            }
            void InputForm::onNigaoeButtonPoint() {
                if (meEditMode == EM_Disp) {
                    searchAnmPane("Nigaoe")->changeAnimation(ANIM_NIGAOE_IN);
                    if (mpNigaoeObserver != NULL) {
                        mpNigaoeObserver->pointNigaoeButton();
                    }
                    onSE(sound::SE_BT_TARGETTING);
                }
            }
            void InputForm::onNigaoeButtonLeft() {
                if (meEditMode == EM_Disp) {
                    if (mpNigaoeObserver != NULL) {
                        mpNigaoeObserver->leftNigaoeButton();
                    }
                    searchAnmPane("Nigaoe")->changeAnimation(ANIM_NIGAOE_OUT);
                }
            }
            void InputForm::setDefaultNigaoe() {
                getNigaoePaneMaterial()->SetTexture(0, *mpDefaultNigaoe);
            }
            void InputForm::setEditMode(EditMode editMode) {
                meEditMode = editMode;
                switch (meEditMode) {
                    case EM_Disp:
                        getPane("N_txt_scrl")->SetVisible(false);
                        break;
                    case EM_Edit:
                        getPane("N_txt_scrl")->SetVisible(true);
                        break;
                    case EM_Disappear:
                        onCommand(CMD_CONFIRM_INPUT, NULL);
#if defined(VERSION_43J)
                        if (!mpUnfixString->isFix()) {
                            onCommand(CMD_CONFIRM_INPUT, NULL);
                        }
#endif
                        CandidateBoxCaller::resetCandidate();
                        CandidateBoxCaller::makeEmptyCandidate();
                        break;
                    default:
                        break;
                }
            }
            void InputForm::preDraw(u32 wordWrapCounter) {
                if (meEditMode == EM_Disp) {
                    mpSendString->clear();
                }
                inputform::Base::preDraw(wordWrapCounter);
            }
            void InputForm::doLineFeed() {
                if (meEditMode == EM_Disp) {
                    mpSendString->pushBack(L'\n');
                }
                inputform::Base::doLineFeed();
            }
            void InputForm::put(wchar_t ch) {
                if (meEditMode == EM_Disp) {
                    mpSendString->pushBack(ch);
                }
                inputform::Base::put(ch);
            }
            void InputForm::finishDraw(u32 wordWrapCounter) {
                if (meEditMode == EM_Disp) {
                    mpSendString->pushBack(L'\0');
                }
            }

            void WholePane::onAnmEvent(AnmPaneEvent paneEvent) {
            }
            void EventHandler::onTiEvent(gui::PaneComponent* paneComponent, u32 event, Input* input) {
                inputform::EventHandler::onTiEvent(paneComponent, event, input);
                const char* paneName = paneComponent->getPane()->GetName();
                if (paneName[0] == 'B') {
                    if (event == ON_TRIG && (input->trig & WPAD_BUTTON_A)) {
                        if (util::strcmp("B_Nigaoe", paneName)) {
                            mpLyt->onNigaoeButtonTrig();
                        }
                        if (util::strcmp("B_ArwR", paneName)) {
                            mpLyt->onArrowRTrig();
                        }
                        if (util::strcmp("B_ArwL", paneName)) {
                            mpLyt->onArrowLTrig();
                        }
                    }
                    if (event == ON_POINT) {
                        if (util::strcmp("B_Nigaoe", paneName)) {
                            mpLyt->onNigaoeButtonPoint();
                        }
                        if (util::strcmp("B_ArwR", paneName)) {
                            mpLyt->onArrowRPoint();
                        }
                        if (util::strcmp("B_ArwL", paneName)) {
                            mpLyt->onArrowLPoint();
                        }
                    }
                    if (event == ON_LEFT) {
                        if (util::strcmp("B_Nigaoe", paneName)) {
                            mpLyt->onNigaoeButtonLeft();
                        }
                        if (util::strcmp("B_ArwR", paneName)) {
                            mpLyt->onArrowRLeft();
                        }
                        if (util::strcmp("B_ArwL", paneName)) {
                            mpLyt->onArrowLLeft();
                        }
                    }
                }
            }
        }  // namespace memo
    }  // namespace extend
}  // namespace textinput
