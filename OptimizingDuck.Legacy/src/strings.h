// Localized UI text. English is the fallback for any string a language lacks.
#pragma once

namespace od {

enum StrId {
    S_TITLE,
    S_DETECTED,
    S_EOL_WARNING,
    S_COL_NAME,
    S_COL_RISK,
    S_COL_STATUS,
    S_COL_UNDO,
    S_RISK_SAFE,
    S_RISK_MODERATE,
    S_STATUS_APPLIED,
    S_STATUS_NOT_APPLIED,
    S_STATUS_UNKNOWN,
    S_YES,
    S_BTN_RECOMMENDED,
    S_BTN_APPLY,
    S_BTN_UNDO,
    S_BTN_CLOSE,
    S_CHK_RESTORE,
    S_NOTHING_SELECTED,
    S_CONFIRM_APPLY,  // %d = number of tweaks
    S_CONFIRM_UNDO,   // %d = number of tweaks
    S_RP_FAILED,
    S_APPLY_DONE,  // %d succeeded, %d failed
    S_UNDO_DONE,   // %d undone, %d failed, %d without backup
    S_UNSUPPORTED_OS,
    S_NOT_ADMIN,
    S_DESC_RISK,
    S_DESC_UNDO_AVAILABLE,
    S_RESTORE_POINT_NAME,
    S_HINT,

    T_FILE_EXT_NAME,
    T_FILE_EXT_DESC,
    T_HIDDEN_NAME,
    T_HIDDEN_DESC,
    T_FULL_PATH_NAME,
    T_FULL_PATH_DESC,
    T_AUTORUN_NAME,
    T_AUTORUN_DESC,
    T_MENU_DELAY_NAME,
    T_MENU_DELAY_DESC,
    T_VISUAL_FX_NAME,
    T_VISUAL_FX_DESC,
    T_ERROR_REPORTING_NAME,
    T_ERROR_REPORTING_DESC,
    T_CEIP_NAME,
    T_CEIP_DESC,
    T_REMOTE_ASSIST_NAME,
    T_REMOTE_ASSIST_DESC,
    T_REMOTE_REGISTRY_NAME,
    T_REMOTE_REGISTRY_DESC,
    T_INDEXING_NAME,
    T_INDEXING_DESC,
    T_LAST_ACCESS_NAME,
    T_LAST_ACCESS_DESC,
    T_8DOT3_NAME,
    T_8DOT3_DESC,
    T_UPDATE_REBOOT_NAME,
    T_UPDATE_REBOOT_DESC,
    T_BALLOON_NAME,
    T_BALLOON_DESC,
    T_MESSENGER_NAME,
    T_MESSENGER_DESC,
    T_CLEANUP_WIZ_NAME,
    T_CLEANUP_WIZ_DESC,
    T_AERO_SHAKE_NAME,
    T_AERO_SHAKE_DESC,
    T_PAGING_EXEC_NAME,
    T_PAGING_EXEC_DESC,

    S_COUNT
};

void InitLanguage();
const wchar_t* Tr(StrId id);

}  // namespace od
