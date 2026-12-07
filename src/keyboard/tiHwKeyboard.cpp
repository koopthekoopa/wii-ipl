#include "keyboard/tiHwKeyboard.h"

#include "keyboard/tiHKBManager.h"
#include "keyboard/tiLayoutGather.h"
#include "keyboard/tiManager.h"
#include "keyboard/tiSignWindow.h"

#include <revolution/kbd/hidtypes.h>

namespace textinput {

    namespace keyboard {

        namespace hwkey {
            HWKeyboard::HWKeyboard(Manager* manager) : mpManager(manager), mbShiftHeld(0), mbSingleQuoteR(false), mbDoubleQuoteR(false) {
            }

            void HWKeyboard::init() {
                LayoutGather::Singleton::getInstance().setHWPressedShift(false);

                u32 modifierState = input::HKBManager::getInstance().GetModifierState();
                input::HKBManager::getInstance().SetModifierState(modifierState | KBD_HID_MOD_NUM_LOCK, KBD_HID_MODS_WITHLEDS);

                resetQuotes();
            }

            void HWKeyboard::updateShift(input::HKBManager& hkbManager) {
                LayoutGather& gather = LayoutGather::Singleton::getInstance();

                u32 modifierState = hkbManager.GetModifierState();

                if (!mgr()->getToolBar()->isQwerty() && !mgr()->getToolBar()->isEnableKeytopChange()) {
                    return;
                }

                bool previousShift = gather.isHoldingShift();

                if (modifierState & KBD_HID_MOD_SHIFT) {
                    gather.setHWPressedShift(true);
                    if (!previousShift) {
                        mgr()->getPCKeyboard()->onPressedShift(true);
                    }
                } else {
                    gather.setHWPressedShift(false);
                    if (previousShift) {
                        if (!gather.isHoldingShift()) {
                            mgr()->getPCKeyboard()->onReleasedShift();
                        }
                    }
                }
            }

            bool HWKeyboard::updateInput(input::HKBManager& hkbManager) {
                if (!mgr()->getSignKeyboard()->isActive()) {
                    if (!updateFinalizeKey_(hkbManager)) {
                        if (!updateRepeatKey_(hkbManager)) {
                            if (!updateTriggerKey_(hkbManager)) {
                                updateTappingShift_(hkbManager);
                            }
                        }
                    }
                }
                updateShift(hkbManager);

                return false;
            }

            bool HWKeyboard::updateFinalizeKey_(input::HKBManager& hkbManager) {
                if (!(hkbManager.GetModifierState() & KBD_HID_MOD_ALT)) {
                    return false;
                }

                input::HKBManager::KeySet currKeySet;
                for (currKeySet = hkbManager.GetTriggeredKeySet(); currKeySet.IsValid(); currKeySet = currKeySet.GetNext()) {
                    switch (currKeySet.GetKey()) {
                        case KBD_KEY_KEYBOARD_ENTER:
                        case KBD_KEY_KEYPAD_ENTER:
                            mgr()->getToolBar()->onOK();
                            return true;

                        case KBD_KEY_KEYBOARD_ESCAPE:
                        case KBD_KEY_KEYBOARD_BACKSPACE:
                            mgr()->getToolBar()->onCancel();
                            return true;
                    }
                }
                return false;
            }

            bool HWKeyboard::updateRepeatKey_(input::HKBManager& hkbManager) {
                u32 modifierState = hkbManager.GetModifierState();

                input::HKBManager::KeySet currKeySet;
                currKeySet = hkbManager.GetRepeatedKeySet();
                if (!currKeySet.IsValid())
                    return false;

                if (!mgr()->getToolBar()->isQwerty() && mgr()->getToolBar()->isEnableKeytopChange()) {
                    return true;
                }

                for (; currKeySet.IsValid(); currKeySet = currKeySet.GetNext()) {
                    switch (currKeySet.GetKey()) {
                        case KBD_KEY_KEYBOARD_DELETE:
                            sendCommand(CommandReceiver::CMD_DEL_FORWARD, NULL);
                            break;

                        case KBD_KEY_KEYBOARD_BACKSPACE:
                            sendCommand(CommandReceiver::CMD_BACKSPACE, NULL);
                            break;

                            // TODO: un-goto this thing
                            {
                                HVKCode ctrlCode;
                                case KBD_KEY_KEYBOARD_RIGHTARROW:
                                    ctrlCode = HVKCODE_ARROW_R;
                                    goto SEND_CTRL_CODE_CMD;
                                case KBD_KEY_KEYBOARD_LEFTARROW:
                                    ctrlCode = HVKCODE_ARROW_L;
                                    goto SEND_CTRL_CODE_CMD;
                                case KBD_KEY_KEYBOARD_DOWNARROW:
                                    ctrlCode = HVKCODE_ARROW_D;
                                    goto SEND_CTRL_CODE_CMD;
                                case KBD_KEY_KEYBOARD_UPARROW:
                                    ctrlCode = HVKCODE_ARROW_U;
                                    goto SEND_CTRL_CODE_CMD;

                                SEND_CTRL_CODE_CMD:
                                    CommandReceiver::HandleHWCtrlCode cmdData = {ctrlCode, modifierState};
                                    sendCommand(CommandReceiver::CMD_HWKB_CTRL_CODE, &cmdData);
                                    break;
                            }

                        case KBD_KEY_KEYBOARD_SPACEBAR:
                            if (mgr()->getToolBar()->isQwerty() || !mgr()->getCellPhoneKeyboard()->isNumeric()) {
                                if (!(modifierState & KBD_HID_MOD_GUI)) {
                                    CommandReceiver::HandleHWCtrlCode values = {HVKCODE_SPACE_SPECIAL, modifierState};
                                    sendCommand(CommandReceiver::CMD_HWKB_CTRL_CODE, &values);
                                }
                            }
                            break;
                    }
                }
                return false;
            }

            bool HWKeyboard::updateTriggerKey_(input::HKBManager& hkbManager) {
                u32 modifierState = hkbManager.GetModifierState();

                input::HKBManager::KeySet currKeySet;
                currKeySet = hkbManager.GetTriggeredKeySet();
                if (!currKeySet.IsValid())
                    return false;

                if (!mgr()->getToolBar()->isQwerty() && mgr()->getToolBar()->isEnableKeytopChange()) {
                    return true;
                }
                if (!mgr()->getPCKeyboard()->isABC()) {
                    if (mgr()->getToolBar()->isQwerty()) {
                        mgr()->onSE(sound::SE_KETAI_MODE_SWITCHING);
                    }
                    mgr()->getPCKeyboard()->setABC(true);
                }

                for (; currKeySet.IsValid(); currKeySet = currKeySet.GetNext()) {
                    wchar_t ch = currKeySet.GetWChar();
                    u8 key = currKeySet.GetKey();

                    if (ch == L' ') {
                        if (modifierState & KBD_HID_MOD_GUI) {
                            CommandReceiver::HandleHWCtrlCode cmdData = {HVKCODE_SPACE_SPECIAL, modifierState};
                            sendCommand(CommandReceiver::CMD_HWKB_CTRL_CODE, &cmdData);
                        }
                    } else if (ch != L'\0') {
                        bool chValid = true;
                        if (!mgr()->getToolBar()->isQwerty() && mgr()->getCellPhoneKeyboard()->isNumeric()) {
                            switch (ch) {
                                case L'0':
                                case L'1':
                                case L'2':
                                case L'3':
                                case L'4':
                                case L'5':
                                case L'6':
                                case L'7':
                                case L'8':
                                case L'9':
                                    break;

                                case L'.':
                                    if (mgr()->getCellPhoneKeyboard()->isNumericWithDot())
                                        break;

                                default:
                                    chValid = false;
                                    break;
                            }
                        }
                        if (chValid) {
                            modifierState = 0;
                            if (hkbManager.GetModifierState() & KBD_HID_MOD_SHIFT) {
                                modifierState |= 1;
                            }
                            if (hkbManager.GetModifierState() & KBD_HID_MOD_CAPSLOCK) {
                                modifierState |= 2;
                            }
                            if (!(modifierState & 1)) {
                                mgr()->getPCKeyboard()->getKeyState()->updateABCFlags(0, PCKeyboard::KeyState::MODFLAG_SHIFT);
                            }

                            ch = (wchar_t)convertWCCode(ch);
                            CommandReceiver::InputChar cmdData = {ch, modifierState, true, false, 0};
                            sendCommand(CommandReceiver::CMD_INPUT_CHAR, &cmdData);
                            if (mgr()->getLanguage() == CN) {
                                if (ch == L'“' || ch == L'”') {
                                    mbDoubleQuoteR = !mbDoubleQuoteR;
                                } else if (ch == L'‘' || ch == L'’') {
                                    mbSingleQuoteR = !mbSingleQuoteR;
                                }
                            }
                        }
                    } else {
                        bool shouldSendHwKeycode = true;

                        // I can't get sCtrlCodeMap to go into r26 instead of r31

                        HVKCode hwCode;

                        // Outlined
                        hwCode = hidCodeToHwKeycode_(key);

                        // Inlined
                        // if (key < KBD_KEY_KEYBOARD_3_HASH) {
                        //     hwCode = HVK_NONE;
                        // } else if (key < KBD_KEY_KEYBOARD_3_HASH + ARRAY_LENGTH(sCtrlCodeMap.nonModifier)) {
                        //     hwCode = (HVKCode)sCtrlCodeMap.nonModifier[key - KBD_KEY_KEYBOARD_3_HASH];
                        // } else if (key < KBD_KEY_MODIFIER_BASE) {
                        //     hwCode = HVK_NONE;
                        // } else if (key < KBD_KEY_MODIFIER_BASE + ARRAY_LENGTH(sCtrlCodeMap.modifier)) {
                        //     hwCode = (HVKCode)sCtrlCodeMap.modifier[key - KBD_KEY_MODIFIER_BASE];
                        // } else {
                        //     hwCode = HVK_NONE;
                        // }

                        if (hwCode == HVKCODE_NUM_LOCK) {
                            bool isNumLock = !(hkbManager.GetModifierState() & KBD_HID_MOD_NUM_LOCK);
                            if (!mgr()->getToolBar()->isQwerty() && mgr()->getCellPhoneKeyboard()->isNumeric()) {
                                isNumLock = true;
                            }
                            hkbManager.SetModifierState(isNumLock ? KBD_HID_MOD_NUM_LOCK : 0, KBD_HID_MOD_NUM_LOCK);
                        }

                        if (!mgr()->getToolBar()->isQwerty() && mgr()->getCellPhoneKeyboard()->isNumeric()) {
                            switch (hwCode) {
                                default:
                                    shouldSendHwKeycode = false;
                                    break;

                                case HVKCODE_HOME:
                                case HVKCODE_END:
                                case HVKCODE_ARROW_U:
                                case HVKCODE_ARROW_D:
                                case HVKCODE_ARROW_L:
                                case HVKCODE_ARROW_R:
                                    break;
                            }
                        }
                        if (shouldSendHwKeycode) {
                            CommandReceiver::HandleHWCtrlCode cmdData = {hwCode, modifierState};
                            sendCommand(CommandReceiver::CMD_HWKB_CTRL_CODE, &cmdData);
                        }
                    }

                    switch (currKeySet.GetKey()) {
                        case KBD_KEY_KEYBOARD_CAPSLOCK:
                            if (mgr()->getToolBar()->isQwerty() || mgr()->getToolBar()->isEnableKeytopChange()) {
                                mgr()->getPCKeyboard()->onPressedCaps();
                            }
                            break;
                    }
                }
                return false;
            }

            HVKCode HWKeyboard::hidCodeToHwKeycode_(u8 key) {
                if (key < KBD_KEY_KEYBOARD_3_HASH) {
                    return HVKCODE_NONE;
                } else if (key < KBD_KEY_KEYBOARD_3_HASH + ARRAY_LENGTH(sCtrlCodeMap.nonModifier)) {
                    return (HVKCode)sCtrlCodeMap.nonModifier[key - KBD_KEY_KEYBOARD_3_HASH];
                } else if (key < KBD_KEY_MODIFIER_BASE) {
                    return HVKCODE_NONE;
                } else if (key < KBD_KEY_MODIFIER_BASE + ARRAY_LENGTH(sCtrlCodeMap.modifier)) {
                    return (HVKCode)sCtrlCodeMap.modifier[key - KBD_KEY_MODIFIER_BASE];
                } else {
                    return HVKCODE_NONE;
                }
            }

            bool HWKeyboard::updateTappingShift_(input::HKBManager& hkbManager) {
                u32 modifierState = hkbManager.GetModifierState();  // Unused

                input::HKBManager::KeySet currKeySet;
                for (currKeySet = hkbManager.GetTriggeredKeySet(); currKeySet.IsValid(); currKeySet = currKeySet.GetNext()) {
                    switch (currKeySet.GetKey()) {
                        case KBD_KEY_KEYBOARD_L_SHIFT:
                        case KBD_KEY_KEYBOARD_R_SHIFT:
                            mbShiftHeld = true;
                            return false;

                        default:
                            mbShiftHeld = false;
                            break;
                    }
                }
                if (!mbShiftHeld)
                    return false;

                for (currKeySet = hkbManager.GetReleasedKeySet(); currKeySet.IsValid(); currKeySet = currKeySet.GetNext()) {
                    switch (currKeySet.GetKey()) {
                        case KBD_KEY_KEYBOARD_L_SHIFT:
                        case KBD_KEY_KEYBOARD_R_SHIFT:
                            mbShiftHeld = false;
                            if (mgr()->getToolBar()->isQwerty() && mgr()->getPCKeyboard()->isLangKeyActive()) {
                                sendCommand(CommandReceiver::CMD_HW_SHIFT_TAPPED, NULL);
                            }
                            return false;
                    }
                }
                return false;
            }

            void HWKeyboard::updateInput(int chan, f32 x, f32 y, u32 trig, u32 hold, u32 release, void* data) {
                if (trig != 0) {
                    mbShiftHeld = false;
                }
            }

            wchar_t HWKeyboard::convertWCCode(wchar_t code) const {
                if (mgr()->getToolBar()->isQwerty()) {
                    if (mgr()->getPCKeyboard()->getTranslateMode() != pctype::Base::TM_DIRECT) {
                        if (mgr()->getLanguage() == JP) {
                            switch (code) {
                                case L',':
                                    return L'、';
                                case L'.':
                                    return L'。';
                                case L'-':
                                    return L'ー';
                                case L'[':
                                    return L'「';
                                case L']':
                                    return L'」';
                            }
                        } else if (mgr()->getLanguage() == CN) {
                            switch (code) {
                                case L',':
                                    return L'，';
                                case L'.':
                                    return L'。';
                                case L'<':
                                    return L'《';
                                case L'>':
                                    return L'》';
                                case L'!':
                                    return L'！';
                                case L'?':
                                    return L'？';
                                case L'(':
                                    return L'（';
                                case L')':
                                    return L'）';
                                case L':':
                                    return L'：';
                                case L';':
                                    return L'；';
                                case L'-':
                                    return L'－';
                                case L'_':
                                    return L'＿';
                                case L'\\':
                                    return L'、';
                                case L'\'':
                                    return mbSingleQuoteR ? L'’' : L'‘';
                                case L'"':
                                    return mbDoubleQuoteR ? L'”' : L'“';
                            }
                        }
                    }
                }
                return code;
            }

            void HWKeyboard::setLanguage(textinput::Destination destination, textinput::Language language) {
                if (destination == DST_EU) {
                    input::HKBManager::getInstance().SetCountry(sKbdCountryCodesEur[language]);
                } else {
                    input::HKBManager::getInstance().SetCountry(sKbdCountryCodesAll[language]);
                }
            }

            const u8 HWKeyboard::sKbdCountryCodesEur[textinput::LanguageEnd] = {
                KBD_CC_JAPAN,   KBD_CC_UNITED_STATES, KBD_CC_UNITED_KINGDOM, KBD_CC_FRENCH,        KBD_CC_GERMAN,
                KBD_CC_ITALIAN, KBD_CC_SPANISH,       KBD_CC_INTERNATIONAL,  KBD_CC_UNITED_STATES, KBD_CC_UNITED_STATES,
            };
            const u8 HWKeyboard::sKbdCountryCodesAll[textinput::LanguageEnd] = {
                KBD_CC_JAPAN,   KBD_CC_UNITED_STATES,  KBD_CC_UNITED_KINGDOM, KBD_CC_CANADIAN_FR,   KBD_CC_GERMAN,
                KBD_CC_ITALIAN, KBD_CC_LATIN_AMERICAN, KBD_CC_INTERNATIONAL,  KBD_CC_UNITED_STATES, KBD_CC_UNITED_STATES,
            };

            // clang-format off
            const HWKeyboard::CtrlCodeMap HWKeyboard::sCtrlCodeMap = {{
                0,                      // KEYBOARD_3_HASH
                0,                      // KEYBOARD_4_DOLLAR
                0,                      // KEYBOARD_5_PERCENT
                0,                      // KEYBOARD_6_CARET
                0,                      // KEYBOARD_7_AMPERSAND
                0,                      // KEYBOARD_8_ASTERISK
                0,                      // KEYBOARD_9_OPENPARENS
                0,                      // KEYBOARD_0_CLOSEPARENS
                HVKCODE_ENTER,          // KEYBOARD_ENTER
                HVKCODE_ESCAPE,         // KEYBOARD_ESCAPE
                HVKCODE_BACKSPACE,      // KEYBOARD_BACKSPACE
                HVKCODE_TAB,            // KEYBOARD_TAB
                HVKCODE_SPACE_SPECIAL,  // KEYBOARD_SPACEBAR
                0,                      // KEYBOARD_DASH_UNDERSCORE
                0,                      // KEYBOARD_EQUAL_PLUS
                0,                      // KEYBOARD_OPENBRACKET_OPENBRACE
                0,                      // KEYBOARD_CLOSEBRACKET_CLOSEBRACE
                0,                      // KEYBOARD_BACKSLASH_BAR
                0,                      // KEYBOARD_NON_US_HASH
                0,                      // KEYBOARD_SEMICOLON_COLON
                0,                      // KEYBOARD_SINGLEQUOTE_DOUBLEQUOTE
                HVKCODE_TOGGLE_KANJI,   // KEYBOARD_BACKTICK_TILDE
                0,                      // KEYBOARD_COMMA_LESSTHAN
                0,                      // KEYBOARD_PERIOD_GREATERTHAN
                0,                      // KEYBOARD_SLASH_QUESTION
                HVKCODE_CAPS_LOCK,      // KEYBOARD_CAPSLOCK
                HVKCODE_F1,             // KEYBOARD_F1
                HVKCODE_F2,             // KEYBOARD_F2
                HVKCODE_F3,             // KEYBOARD_F3
                HVKCODE_F4,             // KEYBOARD_F4
                HVKCODE_F5,             // KEYBOARD_F5
                HVKCODE_F6,             // KEYBOARD_F6
                HVKCODE_F7,             // KEYBOARD_F7
                HVKCODE_F8,             // KEYBOARD_F8
                HVKCODE_F9,             // KEYBOARD_F9
                HVKCODE_F10,            // KEYBOARD_F10
                HVKCODE_F11,            // KEYBOARD_F11
                HVKCODE_F12,            // KEYBOARD_F12
                HVKCODE_PRINT_SCRN,     // KEYBOARD_PRINTSCREEN
                HVKCODE_SCROLL_LOCK,    // KEYBOARD_SCROLL_LOCK
                HVKCODE_PAUSE,          // KEYBOARD_PAUSE
                HVKCODE_INSERT,         // KEYBOARD_INSERT
                HVKCODE_HOME,           // KEYBOARD_HOME
                HVKCODE_PAGE_UP,        // KEYBOARD_PAGEUP
                HVKCODE_DELETE,         // KEYBOARD_DELETE
                HVKCODE_END,            // KEYBOARD_END
                HVKCODE_PAGE_DOWN,      // KEYBOARD_PAGEDOWN
                0,                      // KEYBOARD_RIGHTARROW
                0,                      // KEYBOARD_LEFTARROW
                0,                      // KEYBOARD_DOWNARROW
                0,                      // KEYBOARD_UPARROW
                HVKCODE_NUM_LOCK,       // KEYPAD_NUMLOCK
                0,                      // KEYPAD_DIVIDE
                0,                      // KEYPAD_MULTIPLY
                0,                      // KEYPAD_MINUS
                0,                      // KEYPAD_PLUS
                HVKCODE_ENTER,          // KEYPAD_ENTER
                0,                      // KEYPAD_1_END
                0,                      // KEYPAD_2_DOWNARROW
                0,                      // KEYPAD_3_PAGEDOWN
                0,                      // KEYPAD_4_LEFTARROW
                0,                      // KEYPAD_5
                0,                      // KEYPAD_6_RIGHTARROW
                0,                      // KEYPAD_7_HOME
                0,                      // KEYPAD_8_UPARROW
                0,                      // KEYPAD_9_PAGEUP
                0,                      // KEYPAD_0_INSERT
                0,                      // KEYPAD_PERIOD_DELETE
                0,                      // KEYBOARD_NON_US_SLASH
                HVKCODE_APPLICATION,    // KEYBOARD_APPLICATION
                0,                      // KEYBOARD_POWER
                0,                      // KEYPAD_EQUAL
                0,                      // KEYBOARD_F13
                0,                      // KEYBOARD_F14
                0,                      // KEYBOARD_F15
                0,                      // KEYBOARD_F16
                0,                      // KEYBOARD_F17
                0,                      // KEYBOARD_F18
                0,                      // KEYBOARD_F19
                0,                      // KEYBOARD_F20
                0,                      // KEYBOARD_F21
                0,                      // KEYBOARD_F22
                0,                      // KEYBOARD_F23
                0,                      // KEYBOARD_F24
                0,                      // KEYBOARD_EXECUTE
                0,                      // KEYBOARD_HELP
                0,                      // KEYBOARD_MENU
                0,                      // KEYBOARD_SELECT
                0,                      // KEYBOARD_STOP
                0,                      // KEYBOARD_AGAIN
                0,                      // KEYBOARD_UNDO
                0,                      // KEYBOARD_CUT
                0,                      // KEYBOARD_COPY
                0,                      // KEYBOARD_PASTE
                0,                      // KEYBOARD_FIND
                0,                      // KEYBOARD_MUTE
                0,                      // KEYBOARD_VOLUME_UP
                0,                      // KEYBOARD_VOLUME_DOWN
                0,                      // KEYBOARD_LOCKING_CAPS_LOCK
                0,                      // KEYBOARD_LOCKING_NUM_LOCK
                0,                      // KEYBOARD_LOCKING_SCROLL_LOCK
                0,                      // KEYPAD_COMMA
                0,                      // KEYPAD_EQUALSIGN
                0,                      // KEYBOARD_INTERNATIONAL1
                HVKCODE_INTL_2,         // KEYBOARD_INTERNATIONAL2
                0,                      // KEYBOARD_INTERNATIONAL3
                HVKCODE_INTL_4,         // KEYBOARD_INTERNATIONAL4
                HVKCODE_INTL_5,         // KEYBOARD_INTERNATIONAL5
                0,                      // KEYBOARD_INTERNATIONAL6
                0,                      // KEYBOARD_INTERNATIONAL7
                0,                      // KEYBOARD_INTERNATIONAL8
                0,                      // KEYBOARD_INTERNATIONAL9
                HVKCODE_LANG_1,         // KEYBOARD_LANG1
                HVKCODE_LANG_2,         // KEYBOARD_LANG2
                0,                      // KEYBOARD_LANG3
                0,                      // KEYBOARD_LANG4
                0,                      // KEYBOARD_LANG5
                0,                      // KEYBOARD_LANG6
                0,                      // KEYBOARD_LANG7
                0,                      // KEYBOARD_LANG8
            }, {
                HVKCODE_CTRL,   // KEYBOARD_L_CONTROL
                HVKCODE_SHIFT,  // KEYBOARD_L_SHIFT
                HVKCODE_ALT,    // KEYBOARD_L_ALT
                HVKCODE_GUI,    // KEYBOARD_L_GUI
                HVKCODE_CTRL,   // KEYBOARD_R_CONTROL
                HVKCODE_SHIFT,  // KEYBOARD_R_SHIFT
                HVKCODE_ALT,    // KEYBOARD_R_ALT
                HVKCODE_GUI,    // KEYBOARD_R_GUI
            },};
            // clang-format on
        }  // namespace hwkey

    }  // namespace keyboard

}  // namespace textinput
