#ifndef TEXTINPUT_MY_LETTER_FORM_H
#define TEXTINPUT_MY_LETTER_FORM_H

#include "MyTiInputForm.h"

namespace textinput {
    namespace extend {
        namespace letter {
            class InputForm : public textinput::MemoInputForm {
            public:
                typedef enum Type {
                    T_MailAddressSel = 0,
                    T_Address,
                    T_Picture,
                    T_Reply,
                    T_Last,
                } Type;

                InputForm(Manager* manager, nw4r::lyt::MultiArcResourceAccessor* resAccessor, const char* layoutBinName, EventObserver* event,
                          const char* fontName)
                    : memo::InputForm(manager, resAccessor, layoutBinName, event, fontName), mbPhotoScaled(false), mbPhotoDraw(false),
                      meType(T_MailAddressSel) {}

                virtual void create(MEMAllocator* allocator, inputform::EditBuffer* editBuffer) override;
                virtual void drawBody() override;
                virtual void drawFooter() override;
                virtual void open() override;
                virtual void close() override;
                virtual bool isWholePaneInAnimation() override;

                virtual nw4r::lyt::Material* getPhotoPaneMaterial();

                virtual void onPhotoTrig();
                virtual void onPhotoPoint();
                virtual void onPhotoLeft();
                virtual bool isPhotoScaledUp();
                virtual void setPhotoDraw(bool photoDraw) { mbPhotoDraw = photoDraw; }

                virtual void setType(Type type) { meType = type; }

                virtual void setSendOutMessage(const wchar_t* sendOutMessage);

                void resizePhotoPane(f32 width, f32 height);

            private:
                bool mbPhotoScaled;
                bool mbPhotoDraw;  // 0x401
                Type meType;       // 0x404
            };

            class EventHandler : public memo::EventHandler {
            public:
                EventHandler(InputForm* lyt) : memo::EventHandler(lyt) {}
                void onTiEvent(gui::PaneComponent* paneComponent, u32 event, Input* input) override;
            };

            enum PaneType {
                PANE_WHOLE = 0,
                PANE_PIC,
            };
            enum AnimId {
                ANIM_PIC_IN = 0,
                ANIM_SELECT_PIC,
                ANIM_EXIT_PIC,
                ANIM_PIC_OUT,
                ANIM_RETURN_IN,
                ANIM_SEND_OUT,
                ANIM_MAIL_IN,
                ANIM_MAIL_OUT,
                ANIM_MAX,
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

                virtual void onAnmEvent(AnmPaneEvent paneEvent) override {}  // 0x10
                virtual ~WholePane() {}
            };
            class PicPane : public AnmPane {
            public:
                PicPane(nw4r::lyt::Pane* pane, nw4rmanager::AnmObserver* observer) : AnmPane(pane, observer) { mKeyType = PANE_PIC; }

                virtual void onAnmEvent(AnmPaneEvent paneEvent) override {}  // 0x10
                virtual ~PicPane() {}
            };
        }  // namespace letter
    }  // namespace extend
    typedef extend::letter::InputForm LetterInputForm;
}  // namespace textinput

#endif  // TEXTINPUT_MY_LETTER_FORM_H
