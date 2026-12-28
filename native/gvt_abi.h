#ifndef GVT_ABI_H
#define GVT_ABI_H

#include <ghostty/vt.h>

/*
 * The frame format and the Kotlin API pass these values of libghostty-vt on without a change. An update that
 * renumbers one must fail the build, because it changes the meaning of the public API of this library.
 */

/* GhosttyRenderStateDirty */
_Static_assert(GHOSTTY_RENDER_STATE_DIRTY_FALSE == 0, "GHOSTTY_RENDER_STATE_DIRTY_FALSE changed");
_Static_assert(GHOSTTY_RENDER_STATE_DIRTY_PARTIAL == 1, "GHOSTTY_RENDER_STATE_DIRTY_PARTIAL changed");
_Static_assert(GHOSTTY_RENDER_STATE_DIRTY_FULL == 2, "GHOSTTY_RENDER_STATE_DIRTY_FULL changed");

/* GhosttyTerminalScreen */
_Static_assert(GHOSTTY_TERMINAL_SCREEN_PRIMARY == 0, "GHOSTTY_TERMINAL_SCREEN_PRIMARY changed");
_Static_assert(GHOSTTY_TERMINAL_SCREEN_ALTERNATE == 1, "GHOSTTY_TERMINAL_SCREEN_ALTERNATE changed");

/* GhosttyCursorStyle */
_Static_assert(GHOSTTY_CURSOR_STYLE_BAR == 0, "GHOSTTY_CURSOR_STYLE_BAR changed");
_Static_assert(GHOSTTY_CURSOR_STYLE_BLOCK == 1, "GHOSTTY_CURSOR_STYLE_BLOCK changed");
_Static_assert(GHOSTTY_CURSOR_STYLE_UNDERLINE == 2, "GHOSTTY_CURSOR_STYLE_UNDERLINE changed");
_Static_assert(GHOSTTY_CURSOR_STYLE_BLOCK_HOLLOW == 3, "GHOSTTY_CURSOR_STYLE_BLOCK_HOLLOW changed");

/* GhosttyCellWide */
_Static_assert(GHOSTTY_CELL_WIDE_NARROW == 0, "GHOSTTY_CELL_WIDE_NARROW changed");
_Static_assert(GHOSTTY_CELL_WIDE_WIDE == 1, "GHOSTTY_CELL_WIDE_WIDE changed");
_Static_assert(GHOSTTY_CELL_WIDE_SPACER_TAIL == 2, "GHOSTTY_CELL_WIDE_SPACER_TAIL changed");
_Static_assert(GHOSTTY_CELL_WIDE_SPACER_HEAD == 3, "GHOSTTY_CELL_WIDE_SPACER_HEAD changed");

/* GhosttySgrUnderline */
_Static_assert(GHOSTTY_SGR_UNDERLINE_NONE == 0, "GHOSTTY_SGR_UNDERLINE_NONE changed");
_Static_assert(GHOSTTY_SGR_UNDERLINE_SINGLE == 1, "GHOSTTY_SGR_UNDERLINE_SINGLE changed");
_Static_assert(GHOSTTY_SGR_UNDERLINE_DOUBLE == 2, "GHOSTTY_SGR_UNDERLINE_DOUBLE changed");
_Static_assert(GHOSTTY_SGR_UNDERLINE_CURLY == 3, "GHOSTTY_SGR_UNDERLINE_CURLY changed");
_Static_assert(GHOSTTY_SGR_UNDERLINE_DOTTED == 4, "GHOSTTY_SGR_UNDERLINE_DOTTED changed");
_Static_assert(GHOSTTY_SGR_UNDERLINE_DASHED == 5, "GHOSTTY_SGR_UNDERLINE_DASHED changed");

/* GhosttyImageLayer */
_Static_assert(GHOSTTY_IMAGE_LAYER_BELOW_BACKGROUND == 0, "GHOSTTY_IMAGE_LAYER_BELOW_BACKGROUND changed");
_Static_assert(GHOSTTY_IMAGE_LAYER_BELOW_TEXT == 1, "GHOSTTY_IMAGE_LAYER_BELOW_TEXT changed");
_Static_assert(GHOSTTY_IMAGE_LAYER_ABOVE_TEXT == 2, "GHOSTTY_IMAGE_LAYER_ABOVE_TEXT changed");

/* GhosttySelectionGestureBehavior */
_Static_assert(GHOSTTY_SELECTION_GESTURE_BEHAVIOR_CELL == 0, "GHOSTTY_SELECTION_GESTURE_BEHAVIOR_CELL changed");
_Static_assert(GHOSTTY_SELECTION_GESTURE_BEHAVIOR_WORD == 1, "GHOSTTY_SELECTION_GESTURE_BEHAVIOR_WORD changed");
_Static_assert(GHOSTTY_SELECTION_GESTURE_BEHAVIOR_LINE == 2, "GHOSTTY_SELECTION_GESTURE_BEHAVIOR_LINE changed");
_Static_assert(GHOSTTY_SELECTION_GESTURE_BEHAVIOR_OUTPUT == 3, "GHOSTTY_SELECTION_GESTURE_BEHAVIOR_OUTPUT changed");

/* GhosttySearchStatus */
_Static_assert(GHOSTTY_SEARCH_STATUS_RUNNING == 0, "GHOSTTY_SEARCH_STATUS_RUNNING changed");
_Static_assert(GHOSTTY_SEARCH_STATUS_FEED_REQUIRED == 1, "GHOSTTY_SEARCH_STATUS_FEED_REQUIRED changed");
_Static_assert(GHOSTTY_SEARCH_STATUS_COMPLETE == 2, "GHOSTTY_SEARCH_STATUS_COMPLETE changed");

/* GhosttyKeyAction */
_Static_assert(GHOSTTY_KEY_ACTION_RELEASE == 0, "GHOSTTY_KEY_ACTION_RELEASE changed");
_Static_assert(GHOSTTY_KEY_ACTION_PRESS == 1, "GHOSTTY_KEY_ACTION_PRESS changed");
_Static_assert(GHOSTTY_KEY_ACTION_REPEAT == 2, "GHOSTTY_KEY_ACTION_REPEAT changed");

/* GhosttyMouseAction */
_Static_assert(GHOSTTY_MOUSE_ACTION_PRESS == 0, "GHOSTTY_MOUSE_ACTION_PRESS changed");
_Static_assert(GHOSTTY_MOUSE_ACTION_RELEASE == 1, "GHOSTTY_MOUSE_ACTION_RELEASE changed");
_Static_assert(GHOSTTY_MOUSE_ACTION_MOTION == 2, "GHOSTTY_MOUSE_ACTION_MOTION changed");

/* GhosttyMouseButton */
_Static_assert(GHOSTTY_MOUSE_BUTTON_UNKNOWN == 0, "GHOSTTY_MOUSE_BUTTON_UNKNOWN changed");
_Static_assert(GHOSTTY_MOUSE_BUTTON_LEFT == 1, "GHOSTTY_MOUSE_BUTTON_LEFT changed");
_Static_assert(GHOSTTY_MOUSE_BUTTON_RIGHT == 2, "GHOSTTY_MOUSE_BUTTON_RIGHT changed");
_Static_assert(GHOSTTY_MOUSE_BUTTON_MIDDLE == 3, "GHOSTTY_MOUSE_BUTTON_MIDDLE changed");
_Static_assert(GHOSTTY_MOUSE_BUTTON_FOUR == 4, "GHOSTTY_MOUSE_BUTTON_FOUR changed");
_Static_assert(GHOSTTY_MOUSE_BUTTON_FIVE == 5, "GHOSTTY_MOUSE_BUTTON_FIVE changed");
_Static_assert(GHOSTTY_MOUSE_BUTTON_SIX == 6, "GHOSTTY_MOUSE_BUTTON_SIX changed");
_Static_assert(GHOSTTY_MOUSE_BUTTON_SEVEN == 7, "GHOSTTY_MOUSE_BUTTON_SEVEN changed");
_Static_assert(GHOSTTY_MOUSE_BUTTON_EIGHT == 8, "GHOSTTY_MOUSE_BUTTON_EIGHT changed");
_Static_assert(GHOSTTY_MOUSE_BUTTON_NINE == 9, "GHOSTTY_MOUSE_BUTTON_NINE changed");
_Static_assert(GHOSTTY_MOUSE_BUTTON_TEN == 10, "GHOSTTY_MOUSE_BUTTON_TEN changed");
_Static_assert(GHOSTTY_MOUSE_BUTTON_ELEVEN == 11, "GHOSTTY_MOUSE_BUTTON_ELEVEN changed");

/* GhosttyKey */
_Static_assert(GHOSTTY_KEY_UNIDENTIFIED == 0, "GHOSTTY_KEY_UNIDENTIFIED changed");
_Static_assert(GHOSTTY_KEY_BACKQUOTE == 1, "GHOSTTY_KEY_BACKQUOTE changed");
_Static_assert(GHOSTTY_KEY_BACKSLASH == 2, "GHOSTTY_KEY_BACKSLASH changed");
_Static_assert(GHOSTTY_KEY_BRACKET_LEFT == 3, "GHOSTTY_KEY_BRACKET_LEFT changed");
_Static_assert(GHOSTTY_KEY_BRACKET_RIGHT == 4, "GHOSTTY_KEY_BRACKET_RIGHT changed");
_Static_assert(GHOSTTY_KEY_COMMA == 5, "GHOSTTY_KEY_COMMA changed");
_Static_assert(GHOSTTY_KEY_DIGIT_0 == 6, "GHOSTTY_KEY_DIGIT_0 changed");
_Static_assert(GHOSTTY_KEY_DIGIT_1 == 7, "GHOSTTY_KEY_DIGIT_1 changed");
_Static_assert(GHOSTTY_KEY_DIGIT_2 == 8, "GHOSTTY_KEY_DIGIT_2 changed");
_Static_assert(GHOSTTY_KEY_DIGIT_3 == 9, "GHOSTTY_KEY_DIGIT_3 changed");
_Static_assert(GHOSTTY_KEY_DIGIT_4 == 10, "GHOSTTY_KEY_DIGIT_4 changed");
_Static_assert(GHOSTTY_KEY_DIGIT_5 == 11, "GHOSTTY_KEY_DIGIT_5 changed");
_Static_assert(GHOSTTY_KEY_DIGIT_6 == 12, "GHOSTTY_KEY_DIGIT_6 changed");
_Static_assert(GHOSTTY_KEY_DIGIT_7 == 13, "GHOSTTY_KEY_DIGIT_7 changed");
_Static_assert(GHOSTTY_KEY_DIGIT_8 == 14, "GHOSTTY_KEY_DIGIT_8 changed");
_Static_assert(GHOSTTY_KEY_DIGIT_9 == 15, "GHOSTTY_KEY_DIGIT_9 changed");
_Static_assert(GHOSTTY_KEY_EQUAL == 16, "GHOSTTY_KEY_EQUAL changed");
_Static_assert(GHOSTTY_KEY_INTL_BACKSLASH == 17, "GHOSTTY_KEY_INTL_BACKSLASH changed");
_Static_assert(GHOSTTY_KEY_INTL_RO == 18, "GHOSTTY_KEY_INTL_RO changed");
_Static_assert(GHOSTTY_KEY_INTL_YEN == 19, "GHOSTTY_KEY_INTL_YEN changed");
_Static_assert(GHOSTTY_KEY_A == 20, "GHOSTTY_KEY_A changed");
_Static_assert(GHOSTTY_KEY_B == 21, "GHOSTTY_KEY_B changed");
_Static_assert(GHOSTTY_KEY_C == 22, "GHOSTTY_KEY_C changed");
_Static_assert(GHOSTTY_KEY_D == 23, "GHOSTTY_KEY_D changed");
_Static_assert(GHOSTTY_KEY_E == 24, "GHOSTTY_KEY_E changed");
_Static_assert(GHOSTTY_KEY_F == 25, "GHOSTTY_KEY_F changed");
_Static_assert(GHOSTTY_KEY_G == 26, "GHOSTTY_KEY_G changed");
_Static_assert(GHOSTTY_KEY_H == 27, "GHOSTTY_KEY_H changed");
_Static_assert(GHOSTTY_KEY_I == 28, "GHOSTTY_KEY_I changed");
_Static_assert(GHOSTTY_KEY_J == 29, "GHOSTTY_KEY_J changed");
_Static_assert(GHOSTTY_KEY_K == 30, "GHOSTTY_KEY_K changed");
_Static_assert(GHOSTTY_KEY_L == 31, "GHOSTTY_KEY_L changed");
_Static_assert(GHOSTTY_KEY_M == 32, "GHOSTTY_KEY_M changed");
_Static_assert(GHOSTTY_KEY_N == 33, "GHOSTTY_KEY_N changed");
_Static_assert(GHOSTTY_KEY_O == 34, "GHOSTTY_KEY_O changed");
_Static_assert(GHOSTTY_KEY_P == 35, "GHOSTTY_KEY_P changed");
_Static_assert(GHOSTTY_KEY_Q == 36, "GHOSTTY_KEY_Q changed");
_Static_assert(GHOSTTY_KEY_R == 37, "GHOSTTY_KEY_R changed");
_Static_assert(GHOSTTY_KEY_S == 38, "GHOSTTY_KEY_S changed");
_Static_assert(GHOSTTY_KEY_T == 39, "GHOSTTY_KEY_T changed");
_Static_assert(GHOSTTY_KEY_U == 40, "GHOSTTY_KEY_U changed");
_Static_assert(GHOSTTY_KEY_V == 41, "GHOSTTY_KEY_V changed");
_Static_assert(GHOSTTY_KEY_W == 42, "GHOSTTY_KEY_W changed");
_Static_assert(GHOSTTY_KEY_X == 43, "GHOSTTY_KEY_X changed");
_Static_assert(GHOSTTY_KEY_Y == 44, "GHOSTTY_KEY_Y changed");
_Static_assert(GHOSTTY_KEY_Z == 45, "GHOSTTY_KEY_Z changed");
_Static_assert(GHOSTTY_KEY_MINUS == 46, "GHOSTTY_KEY_MINUS changed");
_Static_assert(GHOSTTY_KEY_PERIOD == 47, "GHOSTTY_KEY_PERIOD changed");
_Static_assert(GHOSTTY_KEY_QUOTE == 48, "GHOSTTY_KEY_QUOTE changed");
_Static_assert(GHOSTTY_KEY_SEMICOLON == 49, "GHOSTTY_KEY_SEMICOLON changed");
_Static_assert(GHOSTTY_KEY_SLASH == 50, "GHOSTTY_KEY_SLASH changed");
_Static_assert(GHOSTTY_KEY_ALT_LEFT == 51, "GHOSTTY_KEY_ALT_LEFT changed");
_Static_assert(GHOSTTY_KEY_ALT_RIGHT == 52, "GHOSTTY_KEY_ALT_RIGHT changed");
_Static_assert(GHOSTTY_KEY_BACKSPACE == 53, "GHOSTTY_KEY_BACKSPACE changed");
_Static_assert(GHOSTTY_KEY_CAPS_LOCK == 54, "GHOSTTY_KEY_CAPS_LOCK changed");
_Static_assert(GHOSTTY_KEY_CONTEXT_MENU == 55, "GHOSTTY_KEY_CONTEXT_MENU changed");
_Static_assert(GHOSTTY_KEY_CONTROL_LEFT == 56, "GHOSTTY_KEY_CONTROL_LEFT changed");
_Static_assert(GHOSTTY_KEY_CONTROL_RIGHT == 57, "GHOSTTY_KEY_CONTROL_RIGHT changed");
_Static_assert(GHOSTTY_KEY_ENTER == 58, "GHOSTTY_KEY_ENTER changed");
_Static_assert(GHOSTTY_KEY_META_LEFT == 59, "GHOSTTY_KEY_META_LEFT changed");
_Static_assert(GHOSTTY_KEY_META_RIGHT == 60, "GHOSTTY_KEY_META_RIGHT changed");
_Static_assert(GHOSTTY_KEY_SHIFT_LEFT == 61, "GHOSTTY_KEY_SHIFT_LEFT changed");
_Static_assert(GHOSTTY_KEY_SHIFT_RIGHT == 62, "GHOSTTY_KEY_SHIFT_RIGHT changed");
_Static_assert(GHOSTTY_KEY_SPACE == 63, "GHOSTTY_KEY_SPACE changed");
_Static_assert(GHOSTTY_KEY_TAB == 64, "GHOSTTY_KEY_TAB changed");
_Static_assert(GHOSTTY_KEY_CONVERT == 65, "GHOSTTY_KEY_CONVERT changed");
_Static_assert(GHOSTTY_KEY_KANA_MODE == 66, "GHOSTTY_KEY_KANA_MODE changed");
_Static_assert(GHOSTTY_KEY_NON_CONVERT == 67, "GHOSTTY_KEY_NON_CONVERT changed");
_Static_assert(GHOSTTY_KEY_DELETE == 68, "GHOSTTY_KEY_DELETE changed");
_Static_assert(GHOSTTY_KEY_END == 69, "GHOSTTY_KEY_END changed");
_Static_assert(GHOSTTY_KEY_HELP == 70, "GHOSTTY_KEY_HELP changed");
_Static_assert(GHOSTTY_KEY_HOME == 71, "GHOSTTY_KEY_HOME changed");
_Static_assert(GHOSTTY_KEY_INSERT == 72, "GHOSTTY_KEY_INSERT changed");
_Static_assert(GHOSTTY_KEY_PAGE_DOWN == 73, "GHOSTTY_KEY_PAGE_DOWN changed");
_Static_assert(GHOSTTY_KEY_PAGE_UP == 74, "GHOSTTY_KEY_PAGE_UP changed");
_Static_assert(GHOSTTY_KEY_ARROW_DOWN == 75, "GHOSTTY_KEY_ARROW_DOWN changed");
_Static_assert(GHOSTTY_KEY_ARROW_LEFT == 76, "GHOSTTY_KEY_ARROW_LEFT changed");
_Static_assert(GHOSTTY_KEY_ARROW_RIGHT == 77, "GHOSTTY_KEY_ARROW_RIGHT changed");
_Static_assert(GHOSTTY_KEY_ARROW_UP == 78, "GHOSTTY_KEY_ARROW_UP changed");
_Static_assert(GHOSTTY_KEY_NUM_LOCK == 79, "GHOSTTY_KEY_NUM_LOCK changed");
_Static_assert(GHOSTTY_KEY_NUMPAD_0 == 80, "GHOSTTY_KEY_NUMPAD_0 changed");
_Static_assert(GHOSTTY_KEY_NUMPAD_1 == 81, "GHOSTTY_KEY_NUMPAD_1 changed");
_Static_assert(GHOSTTY_KEY_NUMPAD_2 == 82, "GHOSTTY_KEY_NUMPAD_2 changed");
_Static_assert(GHOSTTY_KEY_NUMPAD_3 == 83, "GHOSTTY_KEY_NUMPAD_3 changed");
_Static_assert(GHOSTTY_KEY_NUMPAD_4 == 84, "GHOSTTY_KEY_NUMPAD_4 changed");
_Static_assert(GHOSTTY_KEY_NUMPAD_5 == 85, "GHOSTTY_KEY_NUMPAD_5 changed");
_Static_assert(GHOSTTY_KEY_NUMPAD_6 == 86, "GHOSTTY_KEY_NUMPAD_6 changed");
_Static_assert(GHOSTTY_KEY_NUMPAD_7 == 87, "GHOSTTY_KEY_NUMPAD_7 changed");
_Static_assert(GHOSTTY_KEY_NUMPAD_8 == 88, "GHOSTTY_KEY_NUMPAD_8 changed");
_Static_assert(GHOSTTY_KEY_NUMPAD_9 == 89, "GHOSTTY_KEY_NUMPAD_9 changed");
_Static_assert(GHOSTTY_KEY_NUMPAD_ADD == 90, "GHOSTTY_KEY_NUMPAD_ADD changed");
_Static_assert(GHOSTTY_KEY_NUMPAD_BACKSPACE == 91, "GHOSTTY_KEY_NUMPAD_BACKSPACE changed");
_Static_assert(GHOSTTY_KEY_NUMPAD_CLEAR == 92, "GHOSTTY_KEY_NUMPAD_CLEAR changed");
_Static_assert(GHOSTTY_KEY_NUMPAD_CLEAR_ENTRY == 93, "GHOSTTY_KEY_NUMPAD_CLEAR_ENTRY changed");
_Static_assert(GHOSTTY_KEY_NUMPAD_COMMA == 94, "GHOSTTY_KEY_NUMPAD_COMMA changed");
_Static_assert(GHOSTTY_KEY_NUMPAD_DECIMAL == 95, "GHOSTTY_KEY_NUMPAD_DECIMAL changed");
_Static_assert(GHOSTTY_KEY_NUMPAD_DIVIDE == 96, "GHOSTTY_KEY_NUMPAD_DIVIDE changed");
_Static_assert(GHOSTTY_KEY_NUMPAD_ENTER == 97, "GHOSTTY_KEY_NUMPAD_ENTER changed");
_Static_assert(GHOSTTY_KEY_NUMPAD_EQUAL == 98, "GHOSTTY_KEY_NUMPAD_EQUAL changed");
_Static_assert(GHOSTTY_KEY_NUMPAD_MEMORY_ADD == 99, "GHOSTTY_KEY_NUMPAD_MEMORY_ADD changed");
_Static_assert(GHOSTTY_KEY_NUMPAD_MEMORY_CLEAR == 100, "GHOSTTY_KEY_NUMPAD_MEMORY_CLEAR changed");
_Static_assert(GHOSTTY_KEY_NUMPAD_MEMORY_RECALL == 101, "GHOSTTY_KEY_NUMPAD_MEMORY_RECALL changed");
_Static_assert(GHOSTTY_KEY_NUMPAD_MEMORY_STORE == 102, "GHOSTTY_KEY_NUMPAD_MEMORY_STORE changed");
_Static_assert(GHOSTTY_KEY_NUMPAD_MEMORY_SUBTRACT == 103, "GHOSTTY_KEY_NUMPAD_MEMORY_SUBTRACT changed");
_Static_assert(GHOSTTY_KEY_NUMPAD_MULTIPLY == 104, "GHOSTTY_KEY_NUMPAD_MULTIPLY changed");
_Static_assert(GHOSTTY_KEY_NUMPAD_PAREN_LEFT == 105, "GHOSTTY_KEY_NUMPAD_PAREN_LEFT changed");
_Static_assert(GHOSTTY_KEY_NUMPAD_PAREN_RIGHT == 106, "GHOSTTY_KEY_NUMPAD_PAREN_RIGHT changed");
_Static_assert(GHOSTTY_KEY_NUMPAD_SUBTRACT == 107, "GHOSTTY_KEY_NUMPAD_SUBTRACT changed");
_Static_assert(GHOSTTY_KEY_NUMPAD_SEPARATOR == 108, "GHOSTTY_KEY_NUMPAD_SEPARATOR changed");
_Static_assert(GHOSTTY_KEY_NUMPAD_UP == 109, "GHOSTTY_KEY_NUMPAD_UP changed");
_Static_assert(GHOSTTY_KEY_NUMPAD_DOWN == 110, "GHOSTTY_KEY_NUMPAD_DOWN changed");
_Static_assert(GHOSTTY_KEY_NUMPAD_RIGHT == 111, "GHOSTTY_KEY_NUMPAD_RIGHT changed");
_Static_assert(GHOSTTY_KEY_NUMPAD_LEFT == 112, "GHOSTTY_KEY_NUMPAD_LEFT changed");
_Static_assert(GHOSTTY_KEY_NUMPAD_BEGIN == 113, "GHOSTTY_KEY_NUMPAD_BEGIN changed");
_Static_assert(GHOSTTY_KEY_NUMPAD_HOME == 114, "GHOSTTY_KEY_NUMPAD_HOME changed");
_Static_assert(GHOSTTY_KEY_NUMPAD_END == 115, "GHOSTTY_KEY_NUMPAD_END changed");
_Static_assert(GHOSTTY_KEY_NUMPAD_INSERT == 116, "GHOSTTY_KEY_NUMPAD_INSERT changed");
_Static_assert(GHOSTTY_KEY_NUMPAD_DELETE == 117, "GHOSTTY_KEY_NUMPAD_DELETE changed");
_Static_assert(GHOSTTY_KEY_NUMPAD_PAGE_UP == 118, "GHOSTTY_KEY_NUMPAD_PAGE_UP changed");
_Static_assert(GHOSTTY_KEY_NUMPAD_PAGE_DOWN == 119, "GHOSTTY_KEY_NUMPAD_PAGE_DOWN changed");
_Static_assert(GHOSTTY_KEY_ESCAPE == 120, "GHOSTTY_KEY_ESCAPE changed");
_Static_assert(GHOSTTY_KEY_F1 == 121, "GHOSTTY_KEY_F1 changed");
_Static_assert(GHOSTTY_KEY_F2 == 122, "GHOSTTY_KEY_F2 changed");
_Static_assert(GHOSTTY_KEY_F3 == 123, "GHOSTTY_KEY_F3 changed");
_Static_assert(GHOSTTY_KEY_F4 == 124, "GHOSTTY_KEY_F4 changed");
_Static_assert(GHOSTTY_KEY_F5 == 125, "GHOSTTY_KEY_F5 changed");
_Static_assert(GHOSTTY_KEY_F6 == 126, "GHOSTTY_KEY_F6 changed");
_Static_assert(GHOSTTY_KEY_F7 == 127, "GHOSTTY_KEY_F7 changed");
_Static_assert(GHOSTTY_KEY_F8 == 128, "GHOSTTY_KEY_F8 changed");
_Static_assert(GHOSTTY_KEY_F9 == 129, "GHOSTTY_KEY_F9 changed");
_Static_assert(GHOSTTY_KEY_F10 == 130, "GHOSTTY_KEY_F10 changed");
_Static_assert(GHOSTTY_KEY_F11 == 131, "GHOSTTY_KEY_F11 changed");
_Static_assert(GHOSTTY_KEY_F12 == 132, "GHOSTTY_KEY_F12 changed");
_Static_assert(GHOSTTY_KEY_F13 == 133, "GHOSTTY_KEY_F13 changed");
_Static_assert(GHOSTTY_KEY_F14 == 134, "GHOSTTY_KEY_F14 changed");
_Static_assert(GHOSTTY_KEY_F15 == 135, "GHOSTTY_KEY_F15 changed");
_Static_assert(GHOSTTY_KEY_F16 == 136, "GHOSTTY_KEY_F16 changed");
_Static_assert(GHOSTTY_KEY_F17 == 137, "GHOSTTY_KEY_F17 changed");
_Static_assert(GHOSTTY_KEY_F18 == 138, "GHOSTTY_KEY_F18 changed");
_Static_assert(GHOSTTY_KEY_F19 == 139, "GHOSTTY_KEY_F19 changed");
_Static_assert(GHOSTTY_KEY_F20 == 140, "GHOSTTY_KEY_F20 changed");
_Static_assert(GHOSTTY_KEY_F21 == 141, "GHOSTTY_KEY_F21 changed");
_Static_assert(GHOSTTY_KEY_F22 == 142, "GHOSTTY_KEY_F22 changed");
_Static_assert(GHOSTTY_KEY_F23 == 143, "GHOSTTY_KEY_F23 changed");
_Static_assert(GHOSTTY_KEY_F24 == 144, "GHOSTTY_KEY_F24 changed");
_Static_assert(GHOSTTY_KEY_F25 == 145, "GHOSTTY_KEY_F25 changed");
_Static_assert(GHOSTTY_KEY_FN == 146, "GHOSTTY_KEY_FN changed");
_Static_assert(GHOSTTY_KEY_FN_LOCK == 147, "GHOSTTY_KEY_FN_LOCK changed");
_Static_assert(GHOSTTY_KEY_PRINT_SCREEN == 148, "GHOSTTY_KEY_PRINT_SCREEN changed");
_Static_assert(GHOSTTY_KEY_SCROLL_LOCK == 149, "GHOSTTY_KEY_SCROLL_LOCK changed");
_Static_assert(GHOSTTY_KEY_PAUSE == 150, "GHOSTTY_KEY_PAUSE changed");
_Static_assert(GHOSTTY_KEY_BROWSER_BACK == 151, "GHOSTTY_KEY_BROWSER_BACK changed");
_Static_assert(GHOSTTY_KEY_BROWSER_FAVORITES == 152, "GHOSTTY_KEY_BROWSER_FAVORITES changed");
_Static_assert(GHOSTTY_KEY_BROWSER_FORWARD == 153, "GHOSTTY_KEY_BROWSER_FORWARD changed");
_Static_assert(GHOSTTY_KEY_BROWSER_HOME == 154, "GHOSTTY_KEY_BROWSER_HOME changed");
_Static_assert(GHOSTTY_KEY_BROWSER_REFRESH == 155, "GHOSTTY_KEY_BROWSER_REFRESH changed");
_Static_assert(GHOSTTY_KEY_BROWSER_SEARCH == 156, "GHOSTTY_KEY_BROWSER_SEARCH changed");
_Static_assert(GHOSTTY_KEY_BROWSER_STOP == 157, "GHOSTTY_KEY_BROWSER_STOP changed");
_Static_assert(GHOSTTY_KEY_EJECT == 158, "GHOSTTY_KEY_EJECT changed");
_Static_assert(GHOSTTY_KEY_LAUNCH_APP_1 == 159, "GHOSTTY_KEY_LAUNCH_APP_1 changed");
_Static_assert(GHOSTTY_KEY_LAUNCH_APP_2 == 160, "GHOSTTY_KEY_LAUNCH_APP_2 changed");
_Static_assert(GHOSTTY_KEY_LAUNCH_MAIL == 161, "GHOSTTY_KEY_LAUNCH_MAIL changed");
_Static_assert(GHOSTTY_KEY_MEDIA_PLAY_PAUSE == 162, "GHOSTTY_KEY_MEDIA_PLAY_PAUSE changed");
_Static_assert(GHOSTTY_KEY_MEDIA_SELECT == 163, "GHOSTTY_KEY_MEDIA_SELECT changed");
_Static_assert(GHOSTTY_KEY_MEDIA_STOP == 164, "GHOSTTY_KEY_MEDIA_STOP changed");
_Static_assert(GHOSTTY_KEY_MEDIA_TRACK_NEXT == 165, "GHOSTTY_KEY_MEDIA_TRACK_NEXT changed");
_Static_assert(GHOSTTY_KEY_MEDIA_TRACK_PREVIOUS == 166, "GHOSTTY_KEY_MEDIA_TRACK_PREVIOUS changed");
_Static_assert(GHOSTTY_KEY_POWER == 167, "GHOSTTY_KEY_POWER changed");
_Static_assert(GHOSTTY_KEY_SLEEP == 168, "GHOSTTY_KEY_SLEEP changed");
_Static_assert(GHOSTTY_KEY_AUDIO_VOLUME_DOWN == 169, "GHOSTTY_KEY_AUDIO_VOLUME_DOWN changed");
_Static_assert(GHOSTTY_KEY_AUDIO_VOLUME_MUTE == 170, "GHOSTTY_KEY_AUDIO_VOLUME_MUTE changed");
_Static_assert(GHOSTTY_KEY_AUDIO_VOLUME_UP == 171, "GHOSTTY_KEY_AUDIO_VOLUME_UP changed");
_Static_assert(GHOSTTY_KEY_WAKE_UP == 172, "GHOSTTY_KEY_WAKE_UP changed");
_Static_assert(GHOSTTY_KEY_COPY == 173, "GHOSTTY_KEY_COPY changed");
_Static_assert(GHOSTTY_KEY_CUT == 174, "GHOSTTY_KEY_CUT changed");
_Static_assert(GHOSTTY_KEY_PASTE == 175, "GHOSTTY_KEY_PASTE changed");

/* GhosttyMods */
_Static_assert(GHOSTTY_MODS_SHIFT == 1 << 0, "GHOSTTY_MODS_SHIFT changed");
_Static_assert(GHOSTTY_MODS_CTRL == 1 << 1, "GHOSTTY_MODS_CTRL changed");
_Static_assert(GHOSTTY_MODS_ALT == 1 << 2, "GHOSTTY_MODS_ALT changed");
_Static_assert(GHOSTTY_MODS_SUPER == 1 << 3, "GHOSTTY_MODS_SUPER changed");
_Static_assert(GHOSTTY_MODS_CAPS_LOCK == 1 << 4, "GHOSTTY_MODS_CAPS_LOCK changed");
_Static_assert(GHOSTTY_MODS_NUM_LOCK == 1 << 5, "GHOSTTY_MODS_NUM_LOCK changed");
_Static_assert(GHOSTTY_MODS_SHIFT_SIDE == 1 << 6, "GHOSTTY_MODS_SHIFT_SIDE changed");
_Static_assert(GHOSTTY_MODS_CTRL_SIDE == 1 << 7, "GHOSTTY_MODS_CTRL_SIDE changed");
_Static_assert(GHOSTTY_MODS_ALT_SIDE == 1 << 8, "GHOSTTY_MODS_ALT_SIDE changed");
_Static_assert(GHOSTTY_MODS_SUPER_SIDE == 1 << 9, "GHOSTTY_MODS_SUPER_SIDE changed");

/* GhosttyStyleFlags */
_Static_assert(GHOSTTY_STYLE_FLAG_BOLD == 1u << 0, "GHOSTTY_STYLE_FLAG_BOLD changed");
_Static_assert(GHOSTTY_STYLE_FLAG_ITALIC == 1u << 1, "GHOSTTY_STYLE_FLAG_ITALIC changed");
_Static_assert(GHOSTTY_STYLE_FLAG_FAINT == 1u << 2, "GHOSTTY_STYLE_FLAG_FAINT changed");
_Static_assert(GHOSTTY_STYLE_FLAG_BLINK == 1u << 3, "GHOSTTY_STYLE_FLAG_BLINK changed");
_Static_assert(GHOSTTY_STYLE_FLAG_INVERSE == 1u << 4, "GHOSTTY_STYLE_FLAG_INVERSE changed");
_Static_assert(GHOSTTY_STYLE_FLAG_INVISIBLE == 1u << 5, "GHOSTTY_STYLE_FLAG_INVISIBLE changed");
_Static_assert(GHOSTTY_STYLE_FLAG_STRIKETHROUGH == 1u << 6, "GHOSTTY_STYLE_FLAG_STRIKETHROUGH changed");
_Static_assert(GHOSTTY_STYLE_FLAG_OVERLINE == 1u << 7, "GHOSTTY_STYLE_FLAG_OVERLINE changed");

#endif
