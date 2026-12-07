#ifndef TEXTINPUT_MY_INPUT_FORM_H
#define TEXTINPUT_MY_INPUT_FORM_H

#include "tiInputForm.h"
#include "tiString.h"

#include <nw4r/lyt/pane.h>

#include <revolution/gx/GXStruct.h>

namespace textinput {
    namespace extend {
        namespace memo {
            class NigaoeEventObserver {
            public:
                virtual bool onNigaoeButton() { return false; }

                virtual void pointNigaoeButton() {}
                virtual void leftNigaoeButton() {}
                virtual void moveNigaoeButton() {}
            };

            class ScrollButton;

            class InputForm : public textinput::InputForm {
            public:
                typedef enum EditMode {
                    EM_Appear = 0,
                    EM_Disp,
                    EM_Edit,
                    EM_Disappear,
                    EM_Last
                } EditMode;

                InputForm(Manager* manager, nw4r::lyt::MultiArcResourceAccessor* resAccessor, const char* layoutBinName, EventObserver* event,
                          const char* fontName)
                    : textinput::InputForm(manager, resAccessor, layoutBinName, event, fontName), mpMemoPane(NULL), mpMemoRootPane(NULL),
                      mpTextboxPane(NULL), mpBoundingPane(NULL), mfScroll(0.0f), mfScrollFrom(0.0f), mfScrollTo(0.0f), mnLine(0), mDrawRect(),
                      mDefaultDrawTrans(), mDefaultDrawSize(), mDefaultBoundTrans(), mDefaultBoundSize(), mExScrollAnm(), mpNigaoeObserver(NULL),
                      mpDefaultNigaoe(NULL), mpSendString(NULL), mbEdited(false), mbGoodBye(false), mbEditScrollUp(false), mbEditScrollDown(false),
                      mbCloseWithSend(false), mpScrollButton(NULL), mbScrollUp(false), mbScrollDown(false), meEditMode(EM_Disp) {}

                virtual ~InputForm();                                                                                    // 0x008
                virtual void init() override;                                                                            // 0x010
                virtual void onCommand(INPUT_COMMAND command, void* data) override;                                      // 0x018
                virtual void create(MEMAllocator* allocator, inputform::EditBuffer* editBuffer) override;                // 0x0D4
                virtual bool isInScroll() override { return mExScrollAnm.isActive(); }                                   // 0x120
                virtual void draw() override;                                                                            // 0x140
                virtual void calc() override;                                                                            // 0x144
                virtual void preDraw(u32 wordWrapCounter) override;                                                      // 0x150
                virtual void finishDraw(u32 wordWrapCounter) override;                                                   // 0x154
                virtual void doLineFeed() override;                                                                      // 0x158
                virtual void drawCursor(f32 x, f32 y) override;                                                          // 0x164
                virtual void doScroll(Scroll* scroll) override;                                                          // 0x168
                virtual s32 calcCursorPos(f32 x, f32 y) override;                                                        // 0x180
                virtual nw4r::math::VEC2 getScale() const override;                                                      // 0x188
                virtual void moveCursorUp() override;                                                                    // 0x18C
                virtual void moveCursorDown() override;                                                                  // 0x190
                virtual bool updateInput(int chan, f32 x, f32 y, u32 trig, u32 hold, u32 release, void* data) override;  // 0x224
                virtual bool updateInput(textinput::input::HKBManager& hkbManager) override;                             // 0x228

                virtual void setScroll(f32 scroll);                         // 0x240
                virtual void setAddScroll(f32 scroll, bool up, bool down);  // 0x244

                virtual f32 getScroll() { return mfScroll; }          // 0x248
                virtual f32 getScrollFrom() { return mfScrollFrom; }  // 0x24C
                virtual f32 getScrollTo() { return mfScrollTo; }      // 0x250

                virtual void open();                    // 0x254
                virtual void close();                   // 0x258
                virtual bool isWholePaneInAnimation();  // 0x25C

                virtual void setHeaderCaption(const wchar_t* headerCaption);       // 0x260
                virtual void setMiiName(const wchar_t* miiName);                   // 0x264
                virtual void setTouchLetterCaption(const wchar_t* letterCaption);  // 0x268

                virtual void onNigaoeButtonTrig();   // 0x26C
                virtual void onNigaoeButtonPoint();  // 0x270
                virtual void onNigaoeButtonLeft();   // 0x274
                virtual void setDefaultNigaoe();     // 0x278

                virtual void onArrowRPoint();  // 0x27C
                virtual void onArrowRLeft();   // 0x280
                virtual void onArrowLPoint();  // 0x284
                virtual void onArrowLLeft();   // 0x288
                virtual void onArrowRTrig();   // 0x28C
                virtual void onArrowLTrig();   // 0x290

                virtual void setNigaoeEventObserver(NigaoeEventObserver* nigaoeObserver) { mpNigaoeObserver = nigaoeObserver; }  // 0x294
                virtual nw4r::lyt::Pane* getNigaoePane();                                                                        // 0x298
                virtual nw4r::lyt::Material* getNigaoePaneMaterial();                                                            // 0x29C

                virtual f32 getDrawBoxHeight() { return mnLine * getLineHeight(); }  // 0x2A0

                virtual f32 getScrollMin();  // 0x2A4
                virtual f32 getScrollMax();  // 0x2A8

                virtual void beginDraw(const nw4r::ut::Rect& rect) override;  // 0x2AC
                virtual void put(wchar_t ch) override;                        // 0x2B0

                virtual void createAnimation(MEMAllocator* allocator);  // 0x2B4

                virtual void drawHeader();  // 0x2B8
                virtual void drawBody();    // 0x2BC
                virtual void drawFooter();  // 0x2C0

                virtual void onCommandOnDispMode(INPUT_COMMAND command, void* arg);  // 0x2C4
                virtual void onCommandOnEditMode(INPUT_COMMAND command, void* arg);  // 0x2C8

                virtual void doAutoScroll();  // 0x2CC

                /* For letter writing */

                void setEdited(bool edited) { mbEdited = edited; }
                void setGoodBye(bool goodbye) { mbGoodBye = goodbye; }
                void setEditScrollUp(bool editScrollUp) { mbEditScrollUp = editScrollUp; }
                void setEditScrollDown(bool editScrollDown) { mbEditScrollUp = editScrollDown; }
                void setCloseWithSend(bool closeWithSend) { mbCloseWithSend = closeWithSend; }

                // void setEditMode(EditMode editMode) { meEditMode = editMode; }
                void setEditMode(EditMode editMode);

                bool isEdited() { return mbEdited; }
                bool isGoodBye() { return mbGoodBye; }
                bool isEditScrollUp() { return mbEditScrollUp; }
                bool isEditScrollDown() { return mbEditScrollDown; }
                bool isCloseWithSend() { return mbCloseWithSend; }

                EditMode getEditMode() { return meEditMode; }

                tistring::Decolated* getSendString() { return mpSendString; }

                nw4r::math::VEC2 getBottomLeft(nw4r::ut::Rect& boundingRect) {
                    Vec bottomLeftTransformable;
                    bottomLeftTransformable.x = boundingRect.left;
                    bottomLeftTransformable.y = boundingRect.bottom;
                    bottomLeftTransformable.z = 0.0f;
                    PSMTXMultVec(mDrawMtx, &bottomLeftTransformable, &bottomLeftTransformable);

                    return nw4r::math::VEC2(bottomLeftTransformable.x, -bottomLeftTransformable.y);
                }

            protected:
                nw4r::lyt::Pane* mpMemoPane;            // 0x308
                nw4r::lyt::Pane* mpMemoRootPane;        // 0x30C
                nw4r::lyt::Pane* mpTextboxPane;         // 0x310
                nw4r::lyt::Pane* mpBoundingPane;        // 0x314
                f32 mfScroll;                           // 0x318
                f32 mfScrollFrom;                       // 0x31C
                f32 mfScrollTo;                         // 0x320
                int mnLine;                             // 0x324
                nw4r::ut::Rect mDrawRect;               // 0x328
                nw4r::math::VEC3 mDefaultDrawTrans;     // 0x338
                nw4r::lyt::Size mDefaultDrawSize;       // 0x344
                nw4r::math::VEC3 mDefaultBoundTrans;    // 0x34C
                nw4r::lyt::Size mDefaultBoundSize;      // 0x358
                Mtx mDrawMtx;                           // 0x360
                Mtx mBoundMtx;                          // 0x390
                util::Animation mExScrollAnm;           // 0x3C0
                NigaoeEventObserver* mpNigaoeObserver;  // 0x3E0
                GXTexObj* mpDefaultNigaoe;              // 0x3E4
                tistring::Decolated* mpSendString;      // 0x3E8
                bool mbEdited;                          // 0x3EC
                bool mbGoodBye;                         // 0x3ED
                bool mbEditScrollUp;                    // 0x3EE
                bool mbEditScrollDown;                  // 0x3EF
                bool mbCloseWithSend;                   // 0x3F0
                ScrollButton* mpScrollButton;           // 0x3F4
                bool mbScrollUp;                        // 0x3F8
                bool mbScrollDown;                      // 0x3F9
                EditMode meEditMode;                    // 0x3FC
            };

            class EventHandler : public inputform::EventHandler {
            public:
                EventHandler(InputForm* lyt) : inputform::EventHandler(lyt), mpLyt(lyt) {}
                void onTiEvent(gui::PaneComponent* paneComponent, u32 event, Input* input) override;

            protected:
                InputForm* mpLyt;
            };

            enum PaneType {
                PANE_WHOLE = 0,
                PANE_NIGAOE,
            };
            enum AnimId {
                ANIM_NORMAL = 0,
                ANIM_MAIL_IN,
                ANIM_MAIL_OUT,
                ANIM_SEND_OUT,
                ANIM_NIGAOE_IN,
                ANIM_NIGAOE_OUT,
                ANIM_MAX,
            };
            enum GroupAnimId {
                GANIM_OFF = 0,
                GANIM_APPEAR,
                GANIM_LOST,
                GANIM_ACT_END,
                GANIM_ACT_START,
                GANIM_LOOP,
                GANIM_SELECT,
                GANIM_FOCUS_OFF,
                GANIM_FOCUS_ON,
                GANIM_MAX,
            };

            enum GroupId {
                GID_LOOP = 0,
                GID_FOCUS_R,
                GID_FOCUS_L,
                GID_ACTION_R,
                GID_ACTION_L,
                GID_END_L,
                GID_END_R,
                GID_HDACTION_L,
                GID_HDACTION_R,
            };

            class AnmPane : public nw4rmanager::AnmPane {
            public:
                AnmPane(nw4r::lyt::Pane* pane, nw4rmanager::AnmObserver* observer) : nw4rmanager::AnmPane(pane, observer), mCurrAnimId(0) {}

                virtual void init() override { mCurrAnimId = 0; }                                                           // 0x08
                virtual PaneType getKeyType() const { return mKeyType; }                                                    // 0x24
                virtual void changeAnimation(u32 id) override { nw4rmanager::AnmPane::changeAnimation(mCurrAnimId = id); }  // 0x14

                virtual int getState() { return mCurrAnimId; }  // 0x28

            protected:
                int mCurrAnimId;
                PaneType mKeyType;
            };

            class WholePane : public AnmPane {
            public:
                WholePane(nw4r::lyt::Pane* pane, nw4rmanager::AnmObserver* observer) : AnmPane(pane, observer) { mKeyType = PANE_WHOLE; }
                virtual ~WholePane() {}

                virtual void onAnmEvent(AnmPaneEvent paneEvent) override;  // 0x10
            };
            class NigaoePane : public AnmPane {
            public:
                NigaoePane(nw4r::lyt::Pane* pane, nw4rmanager::AnmObserver* observer) : AnmPane(pane, observer) { mKeyType = PANE_NIGAOE; }

                virtual void onAnmEvent(AnmPaneEvent paneEvent) override {}  // 0x10
                virtual ~NigaoePane() {}
            };

            class ScrollButton {
            public:
                ScrollButton(TiLayout* tiLayout)
                    : meGroupId(GID_LOOP), meAnimId(ANIM_NORMAL), mpTiLayout(tiLayout), mbInActionD(false), mbInActionU(false) {}

                virtual void create(MEMAllocator* allocator, nw4r::lyt::MultiArcResourceAccessor* resAccessor);  // 0x08
                virtual void init() {}                                                                           // 0x0C
                virtual void calc();                                                                             // 0x10
                virtual void changeAnimation(bool isLeft, u32 animId);                                           // 0x14

            private:
                GroupId meGroupId;                            // 0x04
                u32 meAnimId;                                 // 0x08
                TiLayout* mpTiLayout;                         // 0x0C
                nw4rmanager::AnimPaneGroup* mpAnimGroups[9];  // 0x10
                bool mbAnimGroupUsedFlags[9];                 // 0x34
                bool mbInActionD;                             // 0x3D
                bool mbInActionU;                             // 0x3E
            };

            class SimpleAnmPane : public nw4rmanager::AnmPane {
            public:
                SimpleAnmPane(nw4r::lyt::Pane* pane, nw4rmanager::AnmObserver* observer) : nw4rmanager::AnmPane(pane, observer) {}
                virtual void init() override {}                                                                // 0x08
                virtual void changeAnimation(u32 id) override { nw4rmanager::AnmPane::changeAnimation(id); };  // 0x14
            };
        }  // namespace memo
    }  // namespace extend
    typedef extend::memo::InputForm MemoInputForm;
}  // namespace textinput

#endif  // TEXTINPUT_MY_INPUT_FORM_H
