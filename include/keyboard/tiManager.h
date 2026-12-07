#ifndef TEXTINPUT_MANAGER_H
#define TEXTINPUT_MANAGER_H

#include "tiTextInputBase.h"

#include "tiPcKeyboard.h"
#include "tiCellPhone.h"
#include "tiCandidateBox.h"
#include "tiInputForm.h"
#include "tiToolBar.h"
#include "tiPredictLang.h"
#include "tiSignWindow.h"

#include "tiHWKeyboard.h"

#include "tiSaveData.h"

#include <nw4r/lyt/pane.h>
#include <nw4r/lyt/arcResourceAccessor.h>

#include <revolution/types.h>
#include <revolution/mem/allocator.h>

#include <stdio.h>

#include "tiSEId.h"

namespace textinput {
    class EventObserver {
        public:
            virtual void    onInput(CommandReceiver::INPUT_COMMAND command, void* data) {}      // 0x08
            virtual void    onCommand(CommandReceiver::INPUT_COMMAND command, void* data) {}    // 0x0C
            virtual void    onEvent(nw4r::lyt::Pane* pane, u32 event) {}                        // 0x10

            virtual void    onSE(sound::SE seId)    {}
            virtual void    onOK()                  { printf("OK!\n"); }
            virtual void    onCancel()              { printf("Cancel!\n"); }
            virtual void    onOutOfLength()         { printf("OutOfLength\n"); }
    };
    
    class Manager : public Base {
        public:
            Manager(MEMAllocator* allocator, nw4r::lyt::MultiArcResourceAccessor* multiArc, textinput::EventObserver* event);
            virtual ~Manager();

            virtual void                                create(MEMAllocator* allocator);

            virtual void                                init();

            virtual void                                calc();

            virtual void                                draw();

            virtual bool                                updateInput(int chan, f32 x, f32 y, u32 trig, u32 hold, u32 release);
            virtual bool                                updateInput(input::HKBManager& hkbManager);

            virtual void                                SetFont(nw4r::lyt::FontRefLink* fontLink);

            virtual wchar_t*                            getWCString() const;
            virtual void                                setWCString(const wchar_t* string);

            virtual void                                setLanguage(Language language);
            virtual Language                            getLanguage() const { return meLanguage; }

            virtual void                                setDestination(Destination destination);

            virtual void                                limitStringLength(u32 limitStringLength);
            virtual void                                limitRowNum(u32 limitRowNum);

            virtual void                                setAnimationOn(bool flag);
            
            virtual void                                setAspectRatio(bool b4x3);

            virtual void                                setSecretInputMode(bool secretInputMode) { mpInputForm->setSecretModeOn(secretInputMode); }

            virtual void                                setDefaultPredictionJP(int num, const char** predicts) { getInputForm()->getAtokString()->setDefaultPrediction(num, predicts); }
            virtual void                                setFixedPredictionJP(int num, const char** predicts);

            virtual void                                setTitleText(const wchar_t* titleText);

            virtual void                                start() {}
            virtual void                                end()   {}

            virtual InputForm*                          getInputForm()                          { return mpInputForm; }
            virtual const InputForm*                    getInputForm() const                    { return mpInputForm; }
            
            virtual keyboard::hwkey::HWKeyboard*        getHWKeyboard()                         { return mpHWKeyboard; }
            virtual const keyboard::hwkey::HWKeyboard*  getHWKeyboard() const                   { return mpHWKeyboard; }
            
            virtual keyboard::pctype::LayoutByNW4R*       getPCKeyboard()                         { return mpPCKeyboard; }
            virtual const keyboard::pctype::LayoutByNW4R* getPCKeyboard() const                   { return mpPCKeyboard; }
            
            virtual keyboard::cellphonetype::LayoutByNW4R*       getCellPhoneKeyboard()                  { return mpCellPhoneKeyboard; }
            virtual const keyboard::cellphonetype::LayoutByNW4R* getCellPhoneKeyboard() const            { return mpCellPhoneKeyboard; }
            
            virtual keyboard::signwindow::LayoutByNW4R* getSignKeyboard()                       { return mpSignWindow; }
            virtual const keyboard::signwindow::LayoutByNW4R* getSignKeyboard() const           { return mpSignWindow; }
            
            virtual candidatebox::LayoutByNW4R*         getCandidateBox()                       { return mpCandidateBox; }
            virtual const candidatebox::LayoutByNW4R*   getCandidateBox() const                 { return mpCandidateBox; }
            
            virtual toolbar::LayoutByNW4R*              getToolBar()                            { return mpToolBar; }
            virtual const toolbar::LayoutByNW4R*        getToolBar() const                      { return mpToolBar; }
            
            virtual PredictLanguageSelectDialog*        getPredictLanguageSelectDialog()        { return mpPredictLanguageDialog; }
            virtual const PredictLanguageSelectDialog*  getPredictLanguageSelectDialog() const  { return mpPredictLanguageDialog; }

            virtual inputform::EditBuffer*              createEditBuffer();
            virtual keyboard::hwkey::HWKeyboard*        createHWKeyboard();
            virtual keyboard::pctype::LayoutByNW4R*     createPCTypeKeyboard();
            virtual keyboard::cellphonetype::LayoutByNW4R* createCellPhoneTypeKeyboard();
            virtual InputForm*                          createInputForm();
            virtual candidatebox::LayoutByNW4R*         createCandidateBox();
            virtual toolbar::LayoutByNW4R*              createToolBar();
            virtual predictlang::LayoutByNW4R*          createPredictLanguageDialog();
            virtual keyboard::signwindow::LayoutByNW4R* createSignWindow();

            virtual void                                setLayoutScaleFor16x9();
            virtual void                                setLayoutScaleFor4x3();

            void                                        enableCompatibleFilter(bool compatibleFilter);

            bool                                        isVacancy() const;
            void                                        startPredictTurnOn(bool);
            bool                                        isPredictTurning() const;
            void                                        onSE(sound::SE id)                      { if (mpEventObserver != NULL) mpEventObserver->onSE(id); }
            void                                        initAspect();
            void                                        enableKSXFilter(bool);

        protected:
            MEMAllocator*                           mpAllocator;                // 0x04
            nw4r::lyt::MultiArcResourceAccessor*    mpMultiArcResourceAccessor; // 0x08

            inputform::EditBuffer*                  mpEditBuffer;               // 0x0C

            keyboard::hwkey::HWKeyboard*            mpHWKeyboard;               // 0x10
            keyboard::pctype::LayoutByNW4R*         mpPCKeyboard;               // 0x14
            keyboard::cellphonetype::LayoutByNW4R*  mpCellPhoneKeyboard;        // 0x18
            InputForm*                              mpInputForm;                // 0x1C
            candidatebox::LayoutByNW4R*             mpCandidateBox;             // 0x20
            toolbar::LayoutByNW4R*                  mpToolBar;                  // 0x24
            predictlang::LayoutByNW4R*              mpPredictLanguageDialog;    // 0x28
            keyboard::signwindow::LayoutByNW4R*     mpSignWindow;               // 0x2C

            EventObserver*                          mpEventObserver;            // 0x30

            Destination                             meDestination;              // 0x34
            Language                                meLanguage;                 // 0x38

            bool                                    mbAspectRatio4x3;           // 0x3C
    };
}

#endif // TEXTINPUT_MANAGER_H
