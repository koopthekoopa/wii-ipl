#ifndef TEXTINPUT_BASE_H
#define TEXTINPUT_BASE_H

#include <revolution/types.h>

#include <revolution/mem/allocator.h>

#include <nw4r/ut/list.h>

namespace textinput {
    class Manager;
    namespace predictlang {
        class LayoutByNW4R;
    }
    namespace keyboard {
        namespace signwindow {
            class LayoutByNW4R;
        }
    }  // namespace keyboard

    typedef enum Language {
        JP = 0,
        USA,
        UK,
        FR,
        DE,
        IT,
        SP,
        NL,
        CN,
        KR,

        LanguageEnd
    } Language;

    typedef enum Destination {
        DST_JP = 0,
        DST_US,
        DST_EU,
        DST_CN,
        DST_KR,

        DST_Last
    } Destination;

    // TODO: Location?
    typedef enum HVKCode {
        HVKCODE_NONE = 0,

        HVKCODE_ESCAPE,  // Escape

        // Main typing keypad keys
        HVKCODE_TOGGLE_KANJI,   // (Backtick/tilde)
        HVKCODE_TAB,            // Tab
        HVKCODE_CAPS_LOCK,      // Caps Lock
        HVKCODE_SHIFT,          // Shift
        HVKCODE_CTRL,           // Ctrl
        HVKCODE_ALT,            // Alt
        HVKCODE_SPACE_SPECIAL,  // Gui + Space
        HVKCODE_ENTER,          // Enter
        HVKCODE_BACKSPACE,      // Backspace
        HVKCODE_GUI,            // Gui
        HVKCODE_APPLICATION,    // Application

        // Idk what this is
        HVKCODE_UNUSED_13,

        // Language change keys
        HVKCODE_INTL_5,  // International 5
        HVKCODE_INTL_4,  // International 4
        HVKCODE_INTL_2,  // International 2
        HVKCODE_LANG_1,  // Lang 1
        HVKCODE_LANG_2,  // Lang 2

        // Navigation keys (and num lock I guess)
        HVKCODE_INSERT,       // Insert
        HVKCODE_DELETE,       // Delete
        HVKCODE_HOME,         // Home
        HVKCODE_END,          // End
        HVKCODE_PAGE_UP,      // Page Up
        HVKCODE_PAGE_DOWN,    // Page Down
        HVKCODE_PRINT_SCRN,   // Print Screen
        HVKCODE_SCROLL_LOCK,  // Scroll Lock
        HVKCODE_PAUSE,        // Pause
        HVKCODE_NUM_LOCK,     // Num Lock

        // Arrow keys
        HVKCODE_ARROW_U,  // Up arrow
        HVKCODE_ARROW_D,  // Down arrow
        HVKCODE_ARROW_L,  // Left arrow
        HVKCODE_ARROW_R,  // Right arrow

        // Function keys
        HVKCODE_F1,   // F1
        HVKCODE_F2,   // F2
        HVKCODE_F3,   // F3
        HVKCODE_F4,   // F4
        HVKCODE_F5,   // F5
        HVKCODE_F6,   // F6
        HVKCODE_F7,   // F7
        HVKCODE_F8,   // F8
        HVKCODE_F9,   // F9
        HVKCODE_F10,  // F10
        HVKCODE_F11,  // F11
        HVKCODE_F12,  // F12
    } HVKCode;

    class Base {
    public:
        virtual ~Base() {}                               // 0x08
        virtual void create(MEMAllocator* allocator) {}  // 0x0C
        virtual void init() {}                           // 0x10
    };

    class CommandSender;
    class CommandReceiver : public Base {
    public:
        typedef enum INPUT_COMMAND {
            CMD_INPUT_CHAR = 0,          // Input Character
            CMD_BACKSPACE,               // Backspace
            CMD_DEL_FORWARD,             // Delete Forward
            CMD_INPUT_INPUTTING,         // Input Inputting (Cell phone initial press)
            INPUT_COMMAND_4,             // 4  (might not exist)
            CMD_CONFIRM_INPUTTING,       // Confirm Inputting (Cell Phone press stale (timeout or cursor left))
            CMD_CONFIRM_INPUT,           // Confirm Input
            CMD_ENTER,                   // Enter/Return (Accepts prediction or line feeds)
            CMD_DPAD_L,                  // DPAD Left
            CMD_DPAD_R,                  // DPAD Right
            CMD_DPAD_U,                  // DPAD Up
            CMD_DPAD_D,                  // DPAD Down
            CMD_AFTER_TB_A_BTN_TRIG,     // After Texbox A Button Trig
            CMD_AFTER_TB_A_BTN_RELEASE,  // After Texbox A Button Release
            CMD_TEXTBOX_A_BTN_TRIG,      // Textbox A Button Trig
            CMD_TEXTBOX_A_BTN_RELEASE,   // Textbox A Button Release
            CMD_TEXTBOX_A_BTN_HOLD,      // Textbox A Button Hold
            INPUT_COMMAND_17,            // 17 Unknown (Something to do with romaji and Atok?)
            CMD_SET_TRANSLATE_MODE,      // Update Translate Mode
            CMD_CHANGE_KANA_MODE,        // Change Kana Mode
            CMD_SET_FIX_MODE,            // Set Fix Mode
            CMD_COMMIT_PREDICTED,        // Commit Predicted
            CMD_SET_PREDICTED_IDX,       // Update Predict Selection
            CMD_CLEAR_PREDICTED_IDX,     // Clear Predict Selection
            CMD_DO_SCROLL,               // Do Scroll
            CMD_KANA_TOGGLE_DAKUTEN,     // Toggle Kana Dakuten
            CMD_KANA_TOGGLE_HANDAKU,     // Toggle Kana Handakuten
            CMD_KANA_CYCLE_TYPES,        // Cycle Kana (Normal -> Dakuten -> Handakuten -> Small -> Normal)
            CMD_KANA_TOGGLE_SMALL,       // Toggle Kana Small
            CMD_SET_PREDICT_MODE,        // Set Predict Mode
            INPUT_COMMAND_30,            // After Update Zi Predict Mode
            CMD_GET_PREDICT_MODE,        // Get Predict Mode
            CMD_ZI_HAS_PREDICTED,        // Zi Has Predicted
            CMD_SETUP_SENTENCE_CASE,     // Setup Sentence Capital
            CMD_SET_CANDIDATES_INVALID,  // Set Candidates Invalid
            CMD_GET_CANDIDATES_INVALID,  // Get Candidates Invalid
            CMD_SET_STR_LENGTH,          // Set Length
            CMD_TOUCH_FORM_IN_DISPLAY,   // Form touched while in Display mode
            CMD_HWKB_CTRL_CODE,          // Handle HVKCode
            CMD_CLEAR_DEADKEY,           // Dead Key Clear
            CMD_CONVERT_ALL,             // Convert All (Dead Key & ATOK kana stuff)
            CMD_NOTIFY_CHANGE_MODE,      // Notify Mode Changed
            CMD_HW_ARROW_L,              // Hardware Keyboard Arrow Left
            CMD_HW_ARROW_R,              // Hardware Keyboard Arrow Right
            CMD_HW_ARROW_U,              // Hardware Keyboard Arrow Up
            CMD_HW_ARROW_D,              // Hardware Keyboard Arrow Down
            CMD_HW_SHIFT_TAPPED,         // Hardware Keyboard Shift Tapped
            CMD_AFTER_SCROLL,            // After Scroll
        } INPUT_COMMAND;
        struct ChangePredictMode {
            int ePredictMode;    // 0x0
            u8 bPredictEnabled;  // 0x4
        };
        typedef struct Scroll {
            bool absY;  // 0x00
            f32 x;      // 0x04
            f32 y;      // 0x08
        } Scroll;
        struct Command3Or5Data {
            wchar_t ch;                      // 0x0
            u16 inputMode;                   // 0x2
            bool isDirect;                   // 0x4
            bool unk_0x5;                    // 0x5
            bool unk_0x6;                    // 0x6
            bool unk_0x7;                    // 0x7
            const void* paneNameToCharCode;  // 0x8
        };

        struct InputChar {
            wchar_t ch;               // 0x0
            u32 inputFlags;           // 0x4
            u8 bCopyTranslateModes;   // 0x8
            u8 bUseCombiningAccents;  // 0x9
            u32 unk_0xC;              // 0xC, not sure if this exists???

            static const u32 FLAG_NONE = 0b00;
            static const u32 FLAG_CAPS = 0b10;
            static const u32 FLAG_SHIFT = 0b01;
        };

        struct ChangeKanaMode {
            bool bKanaOn;  // 0x0
        };
        struct SetFixMode {
            bool bFixOn;  // 0x0
        };

        struct HandleHWCtrlCode {  // HWKB Ctrl Code
            HVKCode ctrlCode;      // 0x0
            u32 flags;             // 0x4
        };

        struct FormPress {
            struct FormPressData {
                u32 targetLine;
            };

            u32 flag;             // 0x0
            FormPressData* data;  // 0x4
        };

        CommandReceiver() { clearSender(); }

        virtual void clearSender();
        virtual void onCommand(INPUT_COMMAND command, void* data);
        virtual void addSender(CommandSender* cmdSend) { nw4r::ut::List_Append(&mSenderList, cmdSend); }

    private:
        nw4r::ut::List mSenderList;  // 0x04
    };

    class CommandSender : public Base {
    public:
        CommandSender() : mpCommandReceiver(NULL) {}

        virtual void setCommandReceiver(CommandReceiver* cmdRecv);  // 0x14
        virtual void sendCommand(u32 command, void* data) {         // 0x18
            if (mpCommandReceiver)
                mpCommandReceiver->onCommand((CommandReceiver::INPUT_COMMAND)command, data);
        }
        virtual void updateFromReceiver(u32 command, void* data) {}  // 0x1C

        nw4r::ut::Link mLink;  // 0x04

    private:
        CommandReceiver* mpCommandReceiver;  // 0x0C
    };
}  // namespace textinput

#endif  // TEXTINPUT_BASE_H
