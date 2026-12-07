#include "keyboard/MyTiLetterForm.h"

#include <new>

namespace textinput {
    namespace extend {
        namespace letter {
            const char* scPaneName[] = {"N_Header", "N_Body", "B_Body", "N_Footer", "Nigaoe", "T_Nigaoe", "B_Nigaoe", "T_Letter", "T_TouchLetter"};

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

            // clang-format off
            const AnimationFile csAninationFile[] = {
                {ANIM_PIC_IN,     "my_LetterL_PicFocusIn.brlan"},
                {ANIM_SELECT_PIC, "my_LetterL_SelectPic.brlan"},
                {ANIM_EXIT_PIC,   "my_LetterL_ExitPic.brlan"},
                {ANIM_PIC_OUT,    "my_LetterL_PicFocusOut.brlan"},
                {ANIM_RETURN_IN,  "my_LetterL_ReturnIn.brlan"},
                {ANIM_SEND_OUT,   "my_LetterL_SendOut.brlan"},
                {ANIM_MAIL_IN,    "my_LetterL_MailIn.brlan"},
                {ANIM_MAIL_OUT,   "my_LetterL_MailOut.brlan"},
            };
            const PaneToAnimation csPaneToAnimation[] = {
                {PANE_WHOLE, "N_MemoRoot", 4, {&csAninationFile[ANIM_RETURN_IN], &csAninationFile[ANIM_SEND_OUT], &csAninationFile[ANIM_MAIL_IN], &csAninationFile[ANIM_MAIL_OUT]}},
                {PANE_WHOLE, "SendPic"   , 4, {&csAninationFile[ANIM_RETURN_IN], &csAninationFile[ANIM_SEND_OUT], &csAninationFile[ANIM_MAIL_IN], &csAninationFile[ANIM_MAIL_OUT]}},
                {PANE_PIC  , "N_Pic"     , 5, {&csAninationFile[ANIM_PIC_IN], &csAninationFile[ANIM_SELECT_PIC], &csAninationFile[ANIM_EXIT_PIC], &csAninationFile[ANIM_PIC_OUT], &csAninationFile[ANIM_RETURN_IN]}},
                {PANE_WHOLE, "N_SendMes" , 1, {&csAninationFile[ANIM_SEND_OUT]}},
            };
            // clang-format on

            void InputForm::create(MEMAllocator* allocator, inputform::EditBuffer* editBuffer) {
                memo::InputForm::create(allocator, editBuffer);

                MEMFreeToAllocator(allocator, mpEventHandler);
                mpEventHandler = new (MEMAllocFromAllocator(allocator, sizeof(EventHandler))) EventHandler(this);
                mpEventHandler->setEventObserver(mpEventObserver);
                mpPaneManager->changeEventHandler(mpEventHandler);

                for (u16 i = 0; i < 4; i++) {
                    const PaneToAnimation* currPaneToAnim = &csPaneToAnimation[i];
                    AnmPane* pane = NULL;
                    switch (currPaneToAnim->type) {
                        case PANE_PIC:
                            pane = new (MEMAllocFromAllocator(allocator, sizeof(PicPane))) PicPane(getPane(currPaneToAnim->paneName), NULL);
                            break;
                        case PANE_WHOLE:
                            pane = new (MEMAllocFromAllocator(allocator, sizeof(WholePane))) WholePane(getPane(currPaneToAnim->paneName), NULL);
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

                searchAnmPane("N_Pic")->changeAnimation(3);

                mpLayout->Animate();
                mpLayout->CalculateMtx(mDrawInfo);

                mbPhotoScaled = false;
                mbPhotoDraw = false;
                mbCloseWithSend = false;
            }
            void InputForm::drawBody() {
                nw4r::lyt::Pane* pane = getPane(scPaneName[1]);

                f32 yOffset = 0.0f;
                for (int i = 0; i < (mnLine - 1) / 4 + 1; i++) {
                    pane->SetTranslate(nw4r::math::VEC2(0.0f, yOffset));
                    pane->CalculateMtx(mDrawInfo);
                    pane->Draw(mDrawInfo);

                    yOffset -= pane->GetSize().height;
                }

                if (!mbEdited) {
                    getPane("T_TouchLetter")->Draw(mDrawInfo);
                }

                getPane("SendPic")->Draw(mDrawInfo);
                getPane("N_SendMes")->Draw(mDrawInfo);

                getPane("N_txt_scrl")->SetTranslate(nw4r::math::VEC2(getPane("N_txt_scrl")->GetTranslate().x, -6.0f));
            }
            void InputForm::drawFooter() {
                nw4r::lyt::Pane* body = getPane(scPaneName[1]);

                f32 yOffset = (mnLine - 1) / 4 * (body->GetSize().height * -1.0f);  // NOLINT (int division in float expr)
                nw4r::lyt::Pane* footer = getPane(scPaneName[3]);
                footer->SetTranslate(nw4r::math::VEC2(0.0f, yOffset));
                footer->CalculateMtx(mDrawInfo);
                footer->Draw(mDrawInfo);
                if (mbPhotoDraw) {
                    getPane("N_Pic")->Draw(mDrawInfo);
                }
            }

            nw4r::lyt::Material* InputForm::getPhotoPaneMaterial() {
                return getPane("Pic")->FindMaterialByName("Pic");
            }
            void InputForm::onPhotoTrig() {
                if (meEditMode != EM_Disp || !mbPhotoDraw) {
                    return;
                }
            }
            void InputForm::onPhotoPoint() {
                if (meEditMode != EM_Disp || mbPhotoScaled || !mbPhotoDraw) {
                    return;
                }
            }
            void InputForm::onPhotoLeft() {
                if (meEditMode != EM_Disp || mbPhotoScaled || !mbPhotoDraw) {
                    return;
                }
            }

            void InputForm::open() {
                memo::InputForm::open();
                switch (meType) {
                    case T_MailAddressSel:
                        searchAnmPane("N_MemoRoot")->changeAnimation(ANIM_MAIL_IN);
                        break;

                    case T_Address:
                    case T_Picture:
                    case T_Reply:
                    case T_Last:
                    default:
                        searchAnmPane("N_MemoRoot")->changeAnimation(ANIM_RETURN_IN);
                        break;
                }
            }
            void InputForm::close() {
                memo::InputForm::close();
                if (mbCloseWithSend) {
                    searchAnmPane("N_MemoRoot")->changeAnimation(ANIM_SEND_OUT);
                    searchAnmPane("SendPic")->changeAnimation(ANIM_SEND_OUT);
                    searchAnmPane("N_SendMes")->changeAnimation(ANIM_SEND_OUT);
                } else {
                    searchAnmPane("N_MemoRoot")->changeAnimation(ANIM_MAIL_OUT);
                    searchAnmPane("SendPic")->changeAnimation(ANIM_MAIL_OUT);
                }
            }
            bool InputForm::isWholePaneInAnimation() {
                return searchAnmPane("N_MemoRoot")->isInAnimation();
            }

            void InputForm::resizePhotoPane(f32 width, f32 height) {
                nw4r::lyt::Pane* picPane = getPane("Pic");

                picPane->SetSize(nw4r::lyt::Size(412.0f, 309.0f));

                nw4r::lyt::Size maxSize(picPane->GetSize());
                nw4r::lyt::Size size = maxSize;
                if (width != 0.0f && height != 0.0f) {
                    if (width > height) {
                        size.height = maxSize.width * height / width;
                        if (size.height > maxSize.height) {
                            f32 scale = maxSize.height / size.height;

                            size.width = maxSize.width * scale;
                            size.height = maxSize.height;
                        }
                    } else {
                        size.width = size.height * width / height;
                        if (size.width > maxSize.width) {
                            f32 scale = maxSize.width / size.width;

                            size.width = maxSize.width;
                            size.height = maxSize.height * scale;
                        }
                    }
                    picPane->SetSize(size);
                }
            }

            void InputForm::setSendOutMessage(const wchar_t* sendOutMessage) {
                nw4r::ut::DynamicCast<nw4r::lyt::TextBox*>(mpLayout->GetRootPane()->FindPaneByName("T_SendMes"))->SetString(sendOutMessage);
            }

            void EventHandler::onTiEvent(gui::PaneComponent* paneComponent, u32 event, Input* input) {
                if (!((InputForm*)mpLyt)->isPhotoScaledUp()) {
                    memo::EventHandler::onTiEvent(paneComponent, event, input);
                }

                const char* paneName = paneComponent->getPane()->GetName();
                if (paneName[0] == 'B') {
                    if (event == ON_TRIG && (input->trig & WPAD_BUTTON_A) && util::strcmp("B_Pic", paneName)) {
                        ((InputForm*)mpLyt)->onPhotoTrig();
                    }
                    if (event == ON_POINT && util::strcmp("B_Pic", paneName)) {
                        ((InputForm*)mpLyt)->onPhotoPoint();
                    }
                    if (event == ON_LEFT && util::strcmp("B_Pic", paneName)) {
                        ((InputForm*)mpLyt)->onPhotoLeft();
                    }
                }
            }

            bool InputForm::isPhotoScaledUp() {
                return mbPhotoScaled;
            }
        }  // namespace letter
    }  // namespace extend
}  // namespace textinput
