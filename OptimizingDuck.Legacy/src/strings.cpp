#include "strings.h"

#include <windows.h>

namespace od {
namespace {

struct Entry {
    StrId id;
    const wchar_t* text;
};

const Entry kEnglish[] = {
    {S_TITLE, L"OptimizingDuck Legacy"},
    {S_DETECTED, L"Detected system:"},
    {S_EOL_WARNING,
     L"Windows XP, Vista and 7 no longer receive security updates. These tweaks make the "
     L"system leaner and a little safer, but cannot replace a supported Windows."},
    {S_COL_NAME, L"Tweak"},
    {S_COL_RISK, L"Risk"},
    {S_COL_STATUS, L"Status"},
    {S_COL_UNDO, L"Undo"},
    {S_RISK_SAFE, L"Safe"},
    {S_RISK_MODERATE, L"Moderate"},
    {S_STATUS_APPLIED, L"Applied"},
    {S_STATUS_NOT_APPLIED, L"Not applied"},
    {S_STATUS_UNKNOWN, L"Unknown"},
    {S_YES, L"Available"},
    {S_BTN_RECOMMENDED, L"Select recommended"},
    {S_BTN_APPLY, L"Apply selected"},
    {S_BTN_UNDO, L"Undo selected"},
    {S_BTN_CLOSE, L"Close"},
    {S_CHK_RESTORE, L"Create a System Restore point first"},
    {S_NOTHING_SELECTED, L"Tick at least one tweak first."},
    {S_CONFIRM_APPLY, L"Apply %d tweak(s)?"},
    {S_CONFIRM_UNDO, L"Undo %d tweak(s)?"},
    {S_RP_FAILED,
     L"The restore point could not be created (System Restore may be turned off). "
     L"Continue anyway?"},
    {S_APPLY_DONE,
     L"Finished: %d applied, %d failed.\nRestart Windows so all changes take effect."},
    {S_UNDO_DONE,
     L"Finished: %d undone, %d failed, %d without a saved backup.\nRestart Windows so all "
     L"changes take effect."},
    {S_UNSUPPORTED_OS,
     L"This edition is for Windows XP, Vista and 7. On Windows 8 and newer, please use the "
     L"regular OptimizingDuck."},
    {S_NOT_ADMIN, L"Please run OptimizingDuck Legacy as administrator."},
    {S_DESC_RISK, L"Risk:"},
    {S_DESC_UNDO_AVAILABLE, L"The original settings are saved, so this tweak can be undone."},
    {S_RESTORE_POINT_NAME, L"Before OptimizingDuck Legacy"},
    {S_HINT, L"Select a tweak to see what it does. Tick the boxes of the tweaks to apply."},

    {T_FILE_EXT_NAME, L"Show file extensions"},
    {T_FILE_EXT_DESC,
     L"Shows extensions such as .exe and .txt in Explorer, so files disguised with a fake "
     L"icon are easy to spot."},
    {T_HIDDEN_NAME, L"Show hidden files"},
    {T_HIDDEN_DESC, L"Shows hidden files and folders in Explorer."},
    {T_FULL_PATH_NAME, L"Full path in the title bar"},
    {T_FULL_PATH_DESC, L"Shows the full folder path in the Explorer title bar."},
    {T_AUTORUN_NAME, L"Disable AutoRun on all drives"},
    {T_AUTORUN_DESC,
     L"Stops USB sticks, CDs and memory cards from starting programs automatically, the most "
     L"common way malware spreads on older Windows. On XP, update KB967715 is needed for the "
     L"full effect."},
    {T_MENU_DELAY_NAME, L"Faster menus"},
    {T_MENU_DELAY_DESC, L"Opens sub-menus after 100 ms instead of 400 ms. Applies after sign-out."},
    {T_VISUAL_FX_NAME, L"Visual effects for best performance"},
    {T_VISUAL_FX_DESC,
     L"Turns off animations, shadows and smooth effects, which helps a lot on old hardware. "
     L"Windows looks plainer. Applies after sign-out."},
    {T_ERROR_REPORTING_NAME, L"Disable error reporting"},
    {T_ERROR_REPORTING_DESC,
     L"Stops sending crash reports to Microsoft. The reporting servers for these old systems "
     L"are no longer useful."},
    {T_CEIP_NAME, L"Disable Customer Experience Program"},
    {T_CEIP_DESC, L"Stops Windows from collecting and sending usage statistics."},
    {T_REMOTE_ASSIST_NAME, L"Disable Remote Assistance"},
    {T_REMOTE_ASSIST_DESC,
     L"Blocks Remote Assistance invitations, closing a remote access path. Turn it back on if "
     L"someone needs to help you remotely."},
    {T_REMOTE_REGISTRY_NAME, L"Disable Remote Registry service"},
    {T_REMOTE_REGISTRY_DESC,
     L"Prevents other computers on the network from editing this PC's registry."},
    {T_INDEXING_NAME, L"Disable search indexing"},
    {T_INDEXING_DESC,
     L"Stops the indexing service, which reduces background disk activity on old hard drives. "
     L"Searches in Explorer and the Start menu become slower."},
    {T_LAST_ACCESS_NAME, L"Disable last-access timestamps"},
    {T_LAST_ACCESS_DESC,
     L"Stops NTFS from writing a timestamp every time a file is read, which saves disk writes. "
     L"Applies after restart."},
    {T_8DOT3_NAME, L"Disable 8.3 short file names"},
    {T_8DOT3_DESC,
     L"Stops NTFS from creating extra DOS short names for new files. Very old 16-bit programs "
     L"and some old installers may need them. Applies after restart."},
    {T_UPDATE_REBOOT_NAME, L"No automatic restart after updates"},
    {T_UPDATE_REBOOT_DESC,
     L"Windows Update no longer restarts the PC on its own while someone is signed in."},
    {T_BALLOON_NAME, L"Disable balloon tips"},
    {T_BALLOON_DESC,
     L"Hides the pop-up balloons in the notification area. Some useful warnings are hidden "
     L"too. Applies after sign-out."},
    {T_MESSENGER_NAME, L"Disable Windows Messenger"},
    {T_MESSENGER_DESC, L"Prevents the discontinued Windows Messenger from running and starting automatically."},
    {T_CLEANUP_WIZ_NAME, L"Disable Desktop Cleanup Wizard"},
    {T_CLEANUP_WIZ_DESC,
     L"Stops the wizard that offers to move unused desktop icons every 60 days."},
    {T_AERO_SHAKE_NAME, L"Disable Aero Shake"},
    {T_AERO_SHAKE_DESC,
     L"Stops all other windows from minimizing when you shake a window by its title bar."},
    {T_PAGING_EXEC_NAME, L"Keep system code in RAM"},
    {T_PAGING_EXEC_DESC,
     L"Keeps kernel and driver code in memory instead of paging it to disk. Helps only with "
     L"enough RAM (1 GB or more on XP, 4 GB or more on Vista and 7). Applies after restart."},
};

const Entry kGerman[] = {
    {S_DETECTED, L"Erkanntes System:"},
    {S_EOL_WARNING,
     L"Windows XP, Vista und 7 erhalten keine Sicherheitsupdates mehr. Diese Tweaks machen das "
     L"System schlanker und etwas sicherer, ersetzen aber kein unterstütztes Windows."},
    {S_COL_NAME, L"Tweak"},
    {S_COL_RISK, L"Risiko"},
    {S_COL_STATUS, L"Status"},
    {S_COL_UNDO, L"Rückgängig"},
    {S_RISK_SAFE, L"Sicher"},
    {S_RISK_MODERATE, L"Mittel"},
    {S_STATUS_APPLIED, L"Angewendet"},
    {S_STATUS_NOT_APPLIED, L"Nicht angewendet"},
    {S_STATUS_UNKNOWN, L"Unbekannt"},
    {S_YES, L"Möglich"},
    {S_BTN_RECOMMENDED, L"Empfohlene auswählen"},
    {S_BTN_APPLY, L"Auswahl anwenden"},
    {S_BTN_UNDO, L"Auswahl rückgängig"},
    {S_BTN_CLOSE, L"Schließen"},
    {S_CHK_RESTORE, L"Vorher einen Wiederherstellungspunkt erstellen"},
    {S_NOTHING_SELECTED, L"Bitte zuerst mindestens einen Tweak ankreuzen."},
    {S_CONFIRM_APPLY, L"%d Tweak(s) anwenden?"},
    {S_CONFIRM_UNDO, L"%d Tweak(s) rückgängig machen?"},
    {S_RP_FAILED,
     L"Der Wiederherstellungspunkt konnte nicht erstellt werden (vielleicht ist die "
     L"Systemwiederherstellung aus). Trotzdem fortfahren?"},
    {S_APPLY_DONE,
     L"Fertig: %d angewendet, %d fehlgeschlagen.\nStarte Windows neu, damit alle Änderungen "
     L"wirken."},
    {S_UNDO_DONE,
     L"Fertig: %d rückgängig gemacht, %d fehlgeschlagen, %d ohne gespeicherte Sicherung.\n"
     L"Starte Windows neu, damit alle Änderungen wirken."},
    {S_UNSUPPORTED_OS,
     L"Diese Ausgabe ist für Windows XP, Vista und 7. Unter Windows 8 und neuer nutze bitte das "
     L"normale OptimizingDuck."},
    {S_NOT_ADMIN, L"Bitte starte OptimizingDuck Legacy als Administrator."},
    {S_DESC_RISK, L"Risiko:"},
    {S_DESC_UNDO_AVAILABLE,
     L"Die ursprünglichen Einstellungen sind gesichert, dieser Tweak lässt sich rückgängig "
     L"machen."},
    {S_RESTORE_POINT_NAME, L"Vor OptimizingDuck Legacy"},
    {S_HINT,
     L"Wähle einen Tweak aus, um zu sehen, was er macht. Kreuze die Tweaks an, die du anwenden "
     L"willst."},

    {T_FILE_EXT_NAME, L"Dateiendungen anzeigen"},
    {T_FILE_EXT_DESC,
     L"Zeigt Endungen wie .exe und .txt im Explorer an, damit getarnte Dateien mit falschem "
     L"Symbol leicht auffallen."},
    {T_HIDDEN_NAME, L"Versteckte Dateien anzeigen"},
    {T_HIDDEN_DESC, L"Zeigt versteckte Dateien und Ordner im Explorer an."},
    {T_FULL_PATH_NAME, L"Vollständiger Pfad in der Titelleiste"},
    {T_FULL_PATH_DESC, L"Zeigt den vollständigen Ordnerpfad in der Titelleiste des Explorers."},
    {T_AUTORUN_NAME, L"AutoRun für alle Laufwerke deaktivieren"},
    {T_AUTORUN_DESC,
     L"Verhindert, dass USB-Sticks, CDs und Speicherkarten automatisch Programme starten, der "
     L"häufigste Verbreitungsweg für Malware auf alten Windows-Versionen. Unter XP ist für die "
     L"volle Wirkung das Update KB967715 nötig."},
    {T_MENU_DELAY_NAME, L"Schnellere Menüs"},
    {T_MENU_DELAY_DESC,
     L"Öffnet Untermenüs nach 100 ms statt 400 ms. Wirkt nach dem Abmelden."},
    {T_VISUAL_FX_NAME, L"Visuelle Effekte für beste Leistung"},
    {T_VISUAL_FX_DESC,
     L"Schaltet Animationen, Schatten und weiche Effekte ab, was auf alter Hardware viel bringt. "
     L"Windows sieht schlichter aus. Wirkt nach dem Abmelden."},
    {T_ERROR_REPORTING_NAME, L"Fehlerberichterstattung deaktivieren"},
    {T_ERROR_REPORTING_DESC,
     L"Sendet keine Absturzberichte mehr an Microsoft. Für diese alten Systeme bringen sie "
     L"nichts mehr."},
    {T_CEIP_NAME, L"Programm zur Verbesserung der Benutzerfreundlichkeit deaktivieren"},
    {T_CEIP_DESC, L"Verhindert, dass Windows Nutzungsstatistiken sammelt und sendet."},
    {T_REMOTE_ASSIST_NAME, L"Remoteunterstützung deaktivieren"},
    {T_REMOTE_ASSIST_DESC,
     L"Blockiert Einladungen zur Remoteunterstützung und schließt so einen Fernzugriffsweg. "
     L"Wieder einschalten, wenn dir jemand aus der Ferne helfen soll."},
    {T_REMOTE_REGISTRY_NAME, L"Dienst Remoteregistrierung deaktivieren"},
    {T_REMOTE_REGISTRY_DESC,
     L"Verhindert, dass andere Computer im Netzwerk die Registry dieses PCs bearbeiten."},
    {T_INDEXING_NAME, L"Suchindizierung deaktivieren"},
    {T_INDEXING_DESC,
     L"Stoppt den Indizierungsdienst und senkt so die Hintergrundlast auf alten Festplatten. "
     L"Suchen im Explorer und im Startmenü werden langsamer."},
    {T_LAST_ACCESS_NAME, L"Zeitstempel für letzten Zugriff deaktivieren"},
    {T_LAST_ACCESS_DESC,
     L"NTFS schreibt nicht mehr bei jedem Lesen einer Datei einen Zeitstempel, das spart "
     L"Schreibzugriffe. Wirkt nach einem Neustart."},
    {T_8DOT3_NAME, L"8.3-Kurzdateinamen deaktivieren"},
    {T_8DOT3_DESC,
     L"NTFS legt für neue Dateien keine zusätzlichen DOS-Kurznamen mehr an. Sehr alte "
     L"16-Bit-Programme und manche alte Installer brauchen sie. Wirkt nach einem Neustart."},
    {T_UPDATE_REBOOT_NAME, L"Kein automatischer Neustart nach Updates"},
    {T_UPDATE_REBOOT_DESC,
     L"Windows Update startet den PC nicht mehr selbst neu, solange jemand angemeldet ist."},
    {T_BALLOON_NAME, L"Sprechblasen-Hinweise deaktivieren"},
    {T_BALLOON_DESC,
     L"Blendet die Sprechblasen im Infobereich aus. Auch manche nützliche Warnung wird "
     L"ausgeblendet. Wirkt nach dem Abmelden."},
    {T_MESSENGER_NAME, L"Windows Messenger deaktivieren"},
    {T_MESSENGER_DESC,
     L"Verhindert, dass der eingestellte Windows Messenger läuft und automatisch startet."},
    {T_CLEANUP_WIZ_NAME, L"Desktopbereinigungs-Assistent deaktivieren"},
    {T_CLEANUP_WIZ_DESC,
     L"Stoppt den Assistenten, der alle 60 Tage anbietet, ungenutzte Desktopsymbole zu "
     L"verschieben."},
    {T_AERO_SHAKE_NAME, L"Aero Shake deaktivieren"},
    {T_AERO_SHAKE_DESC,
     L"Andere Fenster werden nicht mehr minimiert, wenn du ein Fenster an der Titelleiste "
     L"schüttelst."},
    {T_PAGING_EXEC_NAME, L"Systemcode im Arbeitsspeicher halten"},
    {T_PAGING_EXEC_DESC,
     L"Hält Kernel- und Treibercode im RAM, statt ihn auf die Festplatte auszulagern. Hilft nur "
     L"mit genug RAM (ab 1 GB unter XP, ab 4 GB unter Vista und 7). Wirkt nach einem Neustart."},
};

const Entry kRussian[] = {
    {S_DETECTED, L"Обнаруженная система:"},
    {S_EOL_WARNING,
     L"Windows XP, Vista и 7 больше не получают обновлений безопасности. Эти настройки делают "
     L"систему легче и немного безопаснее, но не заменяют поддерживаемую Windows."},
    {S_COL_NAME, L"Настройка"},
    {S_COL_RISK, L"Риск"},
    {S_COL_STATUS, L"Состояние"},
    {S_COL_UNDO, L"Отмена"},
    {S_RISK_SAFE, L"Безопасно"},
    {S_RISK_MODERATE, L"Средний"},
    {S_STATUS_APPLIED, L"Применено"},
    {S_STATUS_NOT_APPLIED, L"Не применено"},
    {S_STATUS_UNKNOWN, L"Неизвестно"},
    {S_YES, L"Доступна"},
    {S_BTN_RECOMMENDED, L"Выбрать рекомендуемые"},
    {S_BTN_APPLY, L"Применить выбранные"},
    {S_BTN_UNDO, L"Отменить выбранные"},
    {S_BTN_CLOSE, L"Закрыть"},
    {S_CHK_RESTORE, L"Сначала создать точку восстановления"},
    {S_NOTHING_SELECTED, L"Сначала отметьте хотя бы одну настройку."},
    {S_CONFIRM_APPLY, L"Применить настроек: %d?"},
    {S_CONFIRM_UNDO, L"Отменить настроек: %d?"},
    {S_RP_FAILED,
     L"Не удалось создать точку восстановления (возможно, восстановление системы отключено). "
     L"Продолжить?"},
    {S_APPLY_DONE,
     L"Готово: применено %d, ошибок %d.\nПерезагрузите Windows, чтобы все изменения вступили в "
     L"силу."},
    {S_UNDO_DONE,
     L"Готово: отменено %d, ошибок %d, без резервной копии %d.\nПерезагрузите Windows, чтобы все "
     L"изменения вступили в силу."},
    {S_UNSUPPORTED_OS,
     L"Эта версия предназначена для Windows XP, Vista и 7. В Windows 8 и новее используйте "
     L"обычный OptimizingDuck."},
    {S_NOT_ADMIN, L"Запустите OptimizingDuck Legacy от имени администратора."},
    {S_DESC_RISK, L"Риск:"},
    {S_DESC_UNDO_AVAILABLE, L"Исходные параметры сохранены, эту настройку можно отменить."},
    {S_RESTORE_POINT_NAME, L"Перед OptimizingDuck Legacy"},
    {S_HINT,
     L"Выберите настройку, чтобы увидеть её описание. Отметьте флажками настройки для "
     L"применения."},

    {T_FILE_EXT_NAME, L"Показывать расширения файлов"},
    {T_FILE_EXT_DESC,
     L"Показывает расширения вроде .exe и .txt в Проводнике, чтобы замаскированные файлы с "
     L"поддельным значком было легко заметить."},
    {T_HIDDEN_NAME, L"Показывать скрытые файлы"},
    {T_HIDDEN_DESC, L"Показывает скрытые файлы и папки в Проводнике."},
    {T_FULL_PATH_NAME, L"Полный путь в заголовке"},
    {T_FULL_PATH_DESC, L"Показывает полный путь к папке в заголовке окна Проводника."},
    {T_AUTORUN_NAME, L"Отключить AutoRun для всех дисков"},
    {T_AUTORUN_DESC,
     L"Не дает USB-накопителям, дискам и картам памяти автоматически запускать программы. Это "
     L"самый частый путь заражения старых версий Windows. В XP для полного эффекта нужно "
     L"обновление KB967715."},
    {T_MENU_DELAY_NAME, L"Более быстрые меню"},
    {T_MENU_DELAY_DESC,
     L"Подменю открываются через 100 мс вместо 400 мс. Действует после выхода из системы."},
    {T_VISUAL_FX_NAME, L"Визуальные эффекты для лучшей производительности"},
    {T_VISUAL_FX_DESC,
     L"Отключает анимацию, тени и сглаживание, что сильно помогает на старом оборудовании. "
     L"Windows выглядит проще. Действует после выхода из системы."},
    {T_ERROR_REPORTING_NAME, L"Отключить отчеты об ошибках"},
    {T_ERROR_REPORTING_DESC,
     L"Больше не отправляет отчеты о сбоях в Microsoft. Для этих старых систем они уже "
     L"бесполезны."},
    {T_CEIP_NAME, L"Отключить программу улучшения качества"},
    {T_CEIP_DESC, L"Запрещает Windows собирать и отправлять статистику использования."},
    {T_REMOTE_ASSIST_NAME, L"Отключить удаленного помощника"},
    {T_REMOTE_ASSIST_DESC,
     L"Блокирует приглашения удаленного помощника и закрывает путь удаленного доступа. "
     L"Включите снова, если кому-то нужно помочь вам удаленно."},
    {T_REMOTE_REGISTRY_NAME, L"Отключить службу удаленного реестра"},
    {T_REMOTE_REGISTRY_DESC, L"Не дает другим компьютерам в сети изменять реестр этого ПК."},
    {T_INDEXING_NAME, L"Отключить индексирование поиска"},
    {T_INDEXING_DESC,
     L"Останавливает службу индексирования и снижает фоновую нагрузку на старые жесткие диски. "
     L"Поиск в Проводнике и меню Пуск станет медленнее."},
    {T_LAST_ACCESS_NAME, L"Отключить метку последнего доступа"},
    {T_LAST_ACCESS_DESC,
     L"NTFS больше не записывает метку времени при каждом чтении файла, что экономит запись на "
     L"диск. Действует после перезагрузки."},
    {T_8DOT3_NAME, L"Отключить короткие имена 8.3"},
    {T_8DOT3_DESC,
     L"NTFS больше не создает дополнительные короткие DOS-имена для новых файлов. Они нужны "
     L"очень старым 16-битным программам и некоторым старым установщикам. Действует после "
     L"перезагрузки."},
    {T_UPDATE_REBOOT_NAME, L"Без автоперезагрузки после обновлений"},
    {T_UPDATE_REBOOT_DESC,
     L"Центр обновления больше не перезагружает ПК сам, пока кто-то вошел в систему."},
    {T_BALLOON_NAME, L"Отключить всплывающие подсказки"},
    {T_BALLOON_DESC,
     L"Скрывает всплывающие подсказки в области уведомлений, в том числе некоторые полезные "
     L"предупреждения. Действует после выхода из системы."},
    {T_MESSENGER_NAME, L"Отключить Windows Messenger"},
    {T_MESSENGER_DESC,
     L"Запрещает запуск и автозапуск устаревшего Windows Messenger."},
    {T_CLEANUP_WIZ_NAME, L"Отключить мастер очистки рабочего стола"},
    {T_CLEANUP_WIZ_DESC,
     L"Отключает мастер, который каждые 60 дней предлагает убрать неиспользуемые значки."},
    {T_AERO_SHAKE_NAME, L"Отключить Aero Shake"},
    {T_AERO_SHAKE_DESC,
     L"Другие окна больше не сворачиваются, когда вы трясете окно за заголовок."},
    {T_PAGING_EXEC_NAME, L"Держать код системы в памяти"},
    {T_PAGING_EXEC_DESC,
     L"Хранит код ядра и драйверов в ОЗУ вместо файла подкачки. Полезно только при достаточном "
     L"объеме памяти (от 1 ГБ в XP, от 4 ГБ в Vista и 7). Действует после перезагрузки."},
};

const Entry kSpanish[] = {
    {S_DETECTED, L"Sistema detectado:"},
    {S_EOL_WARNING,
     L"Windows XP, Vista y 7 ya no reciben actualizaciones de seguridad. Estos ajustes hacen el "
     L"sistema más ligero y algo más seguro, pero no sustituyen a un Windows con soporte."},
    {S_COL_NAME, L"Ajuste"},
    {S_COL_RISK, L"Riesgo"},
    {S_COL_STATUS, L"Estado"},
    {S_COL_UNDO, L"Deshacer"},
    {S_RISK_SAFE, L"Seguro"},
    {S_RISK_MODERATE, L"Moderado"},
    {S_STATUS_APPLIED, L"Aplicado"},
    {S_STATUS_NOT_APPLIED, L"No aplicado"},
    {S_STATUS_UNKNOWN, L"Desconocido"},
    {S_YES, L"Disponible"},
    {S_BTN_RECOMMENDED, L"Elegir recomendados"},
    {S_BTN_APPLY, L"Aplicar selección"},
    {S_BTN_UNDO, L"Deshacer selección"},
    {S_BTN_CLOSE, L"Cerrar"},
    {S_CHK_RESTORE, L"Crear antes un punto de restauración"},
    {S_NOTHING_SELECTED, L"Marca al menos un ajuste primero."},
    {S_CONFIRM_APPLY, L"¿Aplicar %d ajuste(s)?"},
    {S_CONFIRM_UNDO, L"¿Deshacer %d ajuste(s)?"},
    {S_RP_FAILED,
     L"No se pudo crear el punto de restauración (puede que Restaurar sistema esté desactivado). "
     L"¿Continuar de todos modos?"},
    {S_APPLY_DONE,
     L"Listo: %d aplicados, %d con error.\nReinicia Windows para que todos los cambios surtan "
     L"efecto."},
    {S_UNDO_DONE,
     L"Listo: %d deshechos, %d con error, %d sin copia guardada.\nReinicia Windows para que "
     L"todos los cambios surtan efecto."},
    {S_UNSUPPORTED_OS,
     L"Esta edición es para Windows XP, Vista y 7. En Windows 8 o posterior, usa el "
     L"OptimizingDuck normal."},
    {S_NOT_ADMIN, L"Ejecuta OptimizingDuck Legacy como administrador."},
    {S_DESC_RISK, L"Riesgo:"},
    {S_DESC_UNDO_AVAILABLE,
     L"La configuración original está guardada, así que este ajuste se puede deshacer."},
    {S_RESTORE_POINT_NAME, L"Antes de OptimizingDuck Legacy"},
    {S_HINT,
     L"Selecciona un ajuste para ver qué hace. Marca las casillas de los ajustes que quieras "
     L"aplicar."},

    {T_FILE_EXT_NAME, L"Mostrar extensiones de archivo"},
    {T_FILE_EXT_DESC,
     L"Muestra extensiones como .exe y .txt en el Explorador para detectar fácilmente archivos "
     L"disfrazados con un icono falso."},
    {T_HIDDEN_NAME, L"Mostrar archivos ocultos"},
    {T_HIDDEN_DESC, L"Muestra archivos y carpetas ocultos en el Explorador."},
    {T_FULL_PATH_NAME, L"Ruta completa en la barra de título"},
    {T_FULL_PATH_DESC, L"Muestra la ruta completa de la carpeta en la barra de título del Explorador."},
    {T_AUTORUN_NAME, L"Desactivar AutoRun en todas las unidades"},
    {T_AUTORUN_DESC,
     L"Impide que memorias USB, CD y tarjetas inicien programas automáticamente, la vía más "
     L"común de malware en Windows antiguos. En XP se necesita la actualización KB967715 para "
     L"el efecto completo."},
    {T_MENU_DELAY_NAME, L"Menús más rápidos"},
    {T_MENU_DELAY_DESC,
     L"Abre los submenús tras 100 ms en lugar de 400 ms. Se aplica al cerrar sesión."},
    {T_VISUAL_FX_NAME, L"Efectos visuales para mejor rendimiento"},
    {T_VISUAL_FX_DESC,
     L"Desactiva animaciones, sombras y suavizados, lo que ayuda mucho en equipos antiguos. "
     L"Windows se ve más sencillo. Se aplica al cerrar sesión."},
    {T_ERROR_REPORTING_NAME, L"Desactivar informe de errores"},
    {T_ERROR_REPORTING_DESC,
     L"Deja de enviar informes de bloqueos a Microsoft. Para estos sistemas antiguos ya no "
     L"sirven."},
    {T_CEIP_NAME, L"Desactivar programa de mejora de la experiencia"},
    {T_CEIP_DESC, L"Impide que Windows recopile y envíe estadísticas de uso."},
    {T_REMOTE_ASSIST_NAME, L"Desactivar Asistencia remota"},
    {T_REMOTE_ASSIST_DESC,
     L"Bloquea las invitaciones de Asistencia remota y cierra una vía de acceso remoto. Vuelve "
     L"a activarla si alguien necesita ayudarte a distancia."},
    {T_REMOTE_REGISTRY_NAME, L"Desactivar el servicio Registro remoto"},
    {T_REMOTE_REGISTRY_DESC,
     L"Impide que otros equipos de la red modifiquen el registro de este PC."},
    {T_INDEXING_NAME, L"Desactivar la indexación de búsqueda"},
    {T_INDEXING_DESC,
     L"Detiene el servicio de indexación y reduce la actividad de disco en discos duros "
     L"antiguos. Las búsquedas en el Explorador y el menú Inicio serán más lentas."},
    {T_LAST_ACCESS_NAME, L"Desactivar marca de último acceso"},
    {T_LAST_ACCESS_DESC,
     L"NTFS deja de escribir una marca de tiempo cada vez que se lee un archivo, lo que ahorra "
     L"escrituras. Se aplica tras reiniciar."},
    {T_8DOT3_NAME, L"Desactivar nombres cortos 8.3"},
    {T_8DOT3_DESC,
     L"NTFS deja de crear nombres cortos de DOS para archivos nuevos. Programas de 16 bits muy "
     L"antiguos y algunos instaladores viejos los necesitan. Se aplica tras reiniciar."},
    {T_UPDATE_REBOOT_NAME, L"Sin reinicio automático tras actualizar"},
    {T_UPDATE_REBOOT_DESC,
     L"Windows Update ya no reinicia el equipo por su cuenta mientras haya alguien con sesión "
     L"iniciada."},
    {T_BALLOON_NAME, L"Desactivar globos de notificación"},
    {T_BALLOON_DESC,
     L"Oculta los globos del área de notificación, incluidos algunos avisos útiles. Se aplica "
     L"al cerrar sesión."},
    {T_MESSENGER_NAME, L"Desactivar Windows Messenger"},
    {T_MESSENGER_DESC,
     L"Impide que el descontinuado Windows Messenger se ejecute o se inicie automáticamente."},
    {T_CLEANUP_WIZ_NAME, L"Desactivar el Asistente para limpieza de escritorio"},
    {T_CLEANUP_WIZ_DESC,
     L"Detiene el asistente que cada 60 días ofrece mover los iconos del escritorio sin usar."},
    {T_AERO_SHAKE_NAME, L"Desactivar Aero Shake"},
    {T_AERO_SHAKE_DESC,
     L"Las demás ventanas ya no se minimizan al agitar una ventana por su barra de título."},
    {T_PAGING_EXEC_NAME, L"Mantener el código del sistema en RAM"},
    {T_PAGING_EXEC_DESC,
     L"Mantiene el código del kernel y los controladores en memoria en lugar de paginarlo al "
     L"disco. Solo ayuda con suficiente RAM (1 GB o más en XP, 4 GB o más en Vista y 7). Se "
     L"aplica tras reiniciar."},
};

const Entry kChinese[] = {
    {S_DETECTED, L"检测到的系统："},
    {S_EOL_WARNING,
     L"Windows XP、Vista 和 7 已不再获得安全更新。这些优化能让系统更轻快、更安全一些，但无法替代"
     L"受支持的 Windows。"},
    {S_COL_NAME, L"优化项"},
    {S_COL_RISK, L"风险"},
    {S_COL_STATUS, L"状态"},
    {S_COL_UNDO, L"撤销"},
    {S_RISK_SAFE, L"安全"},
    {S_RISK_MODERATE, L"中等"},
    {S_STATUS_APPLIED, L"已应用"},
    {S_STATUS_NOT_APPLIED, L"未应用"},
    {S_STATUS_UNKNOWN, L"未知"},
    {S_YES, L"可用"},
    {S_BTN_RECOMMENDED, L"选择推荐项"},
    {S_BTN_APPLY, L"应用所选"},
    {S_BTN_UNDO, L"撤销所选"},
    {S_BTN_CLOSE, L"关闭"},
    {S_CHK_RESTORE, L"先创建系统还原点"},
    {S_NOTHING_SELECTED, L"请先勾选至少一个优化项。"},
    {S_CONFIRM_APPLY, L"应用 %d 个优化项？"},
    {S_CONFIRM_UNDO, L"撤销 %d 个优化项？"},
    {S_RP_FAILED, L"无法创建还原点（系统还原可能已关闭）。仍要继续吗？"},
    {S_APPLY_DONE, L"完成：已应用 %d 项，失败 %d 项。\n请重启 Windows 使所有更改生效。"},
    {S_UNDO_DONE,
     L"完成：已撤销 %d 项，失败 %d 项，%d 项没有保存的备份。\n请重启 Windows 使所有更改生效。"},
    {S_UNSUPPORTED_OS,
     L"此版本适用于 Windows XP、Vista 和 7。在 Windows 8 及更高版本上，请使用常规版 "
     L"OptimizingDuck。"},
    {S_NOT_ADMIN, L"请以管理员身份运行 OptimizingDuck Legacy。"},
    {S_DESC_RISK, L"风险："},
    {S_DESC_UNDO_AVAILABLE, L"原始设置已保存，因此可以撤销此优化项。"},
    {S_RESTORE_POINT_NAME, L"OptimizingDuck Legacy 之前"},
    {S_HINT, L"选择一个优化项可查看其作用。勾选要应用的优化项。"},

    {T_FILE_EXT_NAME, L"显示文件扩展名"},
    {T_FILE_EXT_DESC, L"在资源管理器中显示 .exe、.txt 等扩展名，便于识别用假图标伪装的文件。"},
    {T_HIDDEN_NAME, L"显示隐藏文件"},
    {T_HIDDEN_DESC, L"在资源管理器中显示隐藏的文件和文件夹。"},
    {T_FULL_PATH_NAME, L"标题栏显示完整路径"},
    {T_FULL_PATH_DESC, L"在资源管理器标题栏中显示完整文件夹路径。"},
    {T_AUTORUN_NAME, L"禁用所有驱动器的 AutoRun"},
    {T_AUTORUN_DESC,
     L"阻止 U 盘、光盘和存储卡自动启动程序，这是旧版 Windows 上最常见的恶意软件传播方式。在 XP 上"
     L"需要安装更新 KB967715 才能完全生效。"},
    {T_MENU_DELAY_NAME, L"更快的菜单"},
    {T_MENU_DELAY_DESC, L"子菜单在 100 毫秒而不是 400 毫秒后打开。注销后生效。"},
    {T_VISUAL_FX_NAME, L"视觉效果调整为最佳性能"},
    {T_VISUAL_FX_DESC,
     L"关闭动画、阴影和平滑效果，在旧硬件上帮助很大。Windows 外观会更朴素。注销后生效。"},
    {T_ERROR_REPORTING_NAME, L"禁用错误报告"},
    {T_ERROR_REPORTING_DESC, L"不再向 Microsoft 发送崩溃报告。对这些旧系统来说已无意义。"},
    {T_CEIP_NAME, L"禁用客户体验改善计划"},
    {T_CEIP_DESC, L"阻止 Windows 收集和发送使用情况统计。"},
    {T_REMOTE_ASSIST_NAME, L"禁用远程协助"},
    {T_REMOTE_ASSIST_DESC, L"阻止远程协助邀请，关闭一条远程访问途径。需要他人远程帮助时可重新开启。"},
    {T_REMOTE_REGISTRY_NAME, L"禁用远程注册表服务"},
    {T_REMOTE_REGISTRY_DESC, L"防止网络中的其他计算机修改本机注册表。"},
    {T_INDEXING_NAME, L"禁用搜索索引"},
    {T_INDEXING_DESC,
     L"停止索引服务，减少旧硬盘的后台磁盘活动。资源管理器和开始菜单中的搜索会变慢。"},
    {T_LAST_ACCESS_NAME, L"禁用最后访问时间戳"},
    {T_LAST_ACCESS_DESC, L"NTFS 不再在每次读取文件时写入时间戳，可减少磁盘写入。重启后生效。"},
    {T_8DOT3_NAME, L"禁用 8.3 短文件名"},
    {T_8DOT3_DESC,
     L"NTFS 不再为新文件创建额外的 DOS 短文件名。非常旧的 16 位程序和部分旧安装程序需要它们。"
     L"重启后生效。"},
    {T_UPDATE_REBOOT_NAME, L"更新后不自动重启"},
    {T_UPDATE_REBOOT_DESC, L"有用户登录时，Windows 更新不再自动重启电脑。"},
    {T_BALLOON_NAME, L"禁用气球提示"},
    {T_BALLOON_DESC, L"隐藏通知区域的气球提示，部分有用的警告也会被隐藏。注销后生效。"},
    {T_MESSENGER_NAME, L"禁用 Windows Messenger"},
    {T_MESSENGER_DESC, L"阻止已停止服务的 Windows Messenger 运行和自动启动。"},
    {T_CLEANUP_WIZ_NAME, L"禁用桌面清理向导"},
    {T_CLEANUP_WIZ_DESC, L"停止每 60 天提示移走未使用桌面图标的向导。"},
    {T_AERO_SHAKE_NAME, L"禁用 Aero Shake"},
    {T_AERO_SHAKE_DESC, L"拖住标题栏晃动窗口时，不再最小化其他所有窗口。"},
    {T_PAGING_EXEC_NAME, L"将系统代码保留在内存中"},
    {T_PAGING_EXEC_DESC,
     L"将内核和驱动程序代码保留在内存中，而不是换出到磁盘。仅在内存充足时有帮助（XP 需 1 GB "
     L"以上，Vista 和 7 需 4 GB 以上）。重启后生效。"},
};

const Entry kJapanese[] = {
    {S_DETECTED, L"検出されたシステム:"},
    {S_EOL_WARNING,
     L"Windows XP、Vista、7 はセキュリティ更新プログラムを受け取れなくなりました。これらの調整で"
     L"システムは軽く少し安全になりますが、サポート中の Windows の代わりにはなりません。"},
    {S_COL_NAME, L"調整"},
    {S_COL_RISK, L"リスク"},
    {S_COL_STATUS, L"状態"},
    {S_COL_UNDO, L"元に戻す"},
    {S_RISK_SAFE, L"安全"},
    {S_RISK_MODERATE, L"中"},
    {S_STATUS_APPLIED, L"適用済み"},
    {S_STATUS_NOT_APPLIED, L"未適用"},
    {S_STATUS_UNKNOWN, L"不明"},
    {S_YES, L"可能"},
    {S_BTN_RECOMMENDED, L"おすすめを選択"},
    {S_BTN_APPLY, L"選択を適用"},
    {S_BTN_UNDO, L"選択を元に戻す"},
    {S_BTN_CLOSE, L"閉じる"},
    {S_CHK_RESTORE, L"先に復元ポイントを作成する"},
    {S_NOTHING_SELECTED, L"少なくとも 1 つの調整にチェックを入れてください。"},
    {S_CONFIRM_APPLY, L"%d 件の調整を適用しますか?"},
    {S_CONFIRM_UNDO, L"%d 件の調整を元に戻しますか?"},
    {S_RP_FAILED,
     L"復元ポイントを作成できませんでした (システムの復元がオフの可能性があります)。続行しますか?"},
    {S_APPLY_DONE,
     L"完了: 適用 %d 件、失敗 %d 件。\nすべての変更を有効にするには Windows を再起動してください。"},
    {S_UNDO_DONE,
     L"完了: 元に戻した %d 件、失敗 %d 件、バックアップなし %d 件。\nすべての変更を有効にするには "
     L"Windows を再起動してください。"},
    {S_UNSUPPORTED_OS,
     L"このエディションは Windows XP、Vista、7 用です。Windows 8 以降では通常版の "
     L"OptimizingDuck を使用してください。"},
    {S_NOT_ADMIN, L"OptimizingDuck Legacy を管理者として実行してください。"},
    {S_DESC_RISK, L"リスク:"},
    {S_DESC_UNDO_AVAILABLE, L"元の設定が保存されているため、この調整は元に戻せます。"},
    {S_RESTORE_POINT_NAME, L"OptimizingDuck Legacy の前"},
    {S_HINT, L"調整を選択すると内容が表示されます。適用する調整にチェックを入れてください。"},

    {T_FILE_EXT_NAME, L"ファイルの拡張子を表示"},
    {T_FILE_EXT_DESC,
     L"エクスプローラーで .exe や .txt などの拡張子を表示し、偽のアイコンで偽装したファイルを見つけ"
     L"やすくします。"},
    {T_HIDDEN_NAME, L"隠しファイルを表示"},
    {T_HIDDEN_DESC, L"エクスプローラーで隠しファイルと隠しフォルダーを表示します。"},
    {T_FULL_PATH_NAME, L"タイトル バーにフル パスを表示"},
    {T_FULL_PATH_DESC, L"エクスプローラーのタイトル バーにフォルダーのフル パスを表示します。"},
    {T_AUTORUN_NAME, L"すべてのドライブで AutoRun を無効化"},
    {T_AUTORUN_DESC,
     L"USB メモリ、CD、メモリ カードからプログラムが自動で起動しないようにします。古い Windows "
     L"で最も一般的なマルウェアの感染経路です。XP で完全に有効にするには更新プログラム KB967715 が"
     L"必要です。"},
    {T_MENU_DELAY_NAME, L"メニューを速く表示"},
    {T_MENU_DELAY_DESC,
     L"サブメニューを 400 ミリ秒ではなく 100 ミリ秒で開きます。サインアウト後に有効になります。"},
    {T_VISUAL_FX_NAME, L"視覚効果をパフォーマンス優先に"},
    {T_VISUAL_FX_DESC,
     L"アニメーション、影、スムージングをオフにし、古いハードウェアで大きな効果があります。"
     L"Windows の見た目はシンプルになります。サインアウト後に有効になります。"},
    {T_ERROR_REPORTING_NAME, L"エラー報告を無効化"},
    {T_ERROR_REPORTING_DESC,
     L"Microsoft にクラッシュ レポートを送信しなくなります。これらの古いシステムではもう役に"
     L"立ちません。"},
    {T_CEIP_NAME, L"カスタマー エクスペリエンス向上プログラムを無効化"},
    {T_CEIP_DESC, L"Windows が使用状況の統計を収集して送信しないようにします。"},
    {T_REMOTE_ASSIST_NAME, L"リモート アシスタンスを無効化"},
    {T_REMOTE_ASSIST_DESC,
     L"リモート アシスタンスの招待をブロックし、リモート アクセスの経路を閉じます。誰かにリモートで"
     L"助けてもらうときは再度オンにしてください。"},
    {T_REMOTE_REGISTRY_NAME, L"Remote Registry サービスを無効化"},
    {T_REMOTE_REGISTRY_DESC,
     L"ネットワーク上の他のコンピューターがこの PC のレジストリを編集できないようにします。"},
    {T_INDEXING_NAME, L"検索インデックスを無効化"},
    {T_INDEXING_DESC,
     L"インデックス サービスを停止し、古いハード ディスクのバックグラウンド負荷を減らします。"
     L"エクスプローラーとスタート メニューの検索は遅くなります。"},
    {T_LAST_ACCESS_NAME, L"最終アクセス日時の記録を無効化"},
    {T_LAST_ACCESS_DESC,
     L"ファイルを読むたびに NTFS がタイムスタンプを書き込まなくなり、ディスクへの書き込みを"
     L"減らします。再起動後に有効になります。"},
    {T_8DOT3_NAME, L"8.3 形式の短いファイル名を無効化"},
    {T_8DOT3_DESC,
     L"NTFS が新しいファイルに DOS 形式の短い名前を作成しなくなります。非常に古い 16 ビット "
     L"プログラムや一部の古いインストーラーには必要です。再起動後に有効になります。"},
    {T_UPDATE_REBOOT_NAME, L"更新後に自動で再起動しない"},
    {T_UPDATE_REBOOT_DESC,
     L"サインイン中のユーザーがいる間、Windows Update が PC を自動で再起動しなくなります。"},
    {T_BALLOON_NAME, L"バルーン ヒントを無効化"},
    {T_BALLOON_DESC,
     L"通知領域のバルーン ヒントを非表示にします。役に立つ警告も一部表示されなくなります。"
     L"サインアウト後に有効になります。"},
    {T_MESSENGER_NAME, L"Windows Messenger を無効化"},
    {T_MESSENGER_DESC, L"提供終了した Windows Messenger の実行と自動起動を防ぎます。"},
    {T_CLEANUP_WIZ_NAME, L"デスクトップ クリーンアップ ウィザードを無効化"},
    {T_CLEANUP_WIZ_DESC,
     L"60 日ごとに未使用のデスクトップ アイコンの移動を提案するウィザードを停止します。"},
    {T_AERO_SHAKE_NAME, L"Aero シェイクを無効化"},
    {T_AERO_SHAKE_DESC,
     L"ウィンドウのタイトル バーをつかんで振っても、他のウィンドウが最小化されなくなります。"},
    {T_PAGING_EXEC_NAME, L"システム コードをメモリに保持"},
    {T_PAGING_EXEC_DESC,
     L"カーネルとドライバーのコードをディスクにページングせずメモリに保持します。メモリが十分な"
     L"場合のみ有効です (XP は 1 GB 以上、Vista と 7 は 4 GB 以上)。再起動後に有効になります。"},
};

const wchar_t* gTable[S_COUNT] = {};

void Load(const Entry* entries, size_t count) {
    for (size_t i = 0; i < count; ++i)
        gTable[entries[i].id] = entries[i].text;
}

}  // namespace

void InitLanguage() {
    Load(kEnglish, sizeof(kEnglish) / sizeof(kEnglish[0]));
    switch (PRIMARYLANGID(GetUserDefaultUILanguage())) {
        case LANG_GERMAN:
            Load(kGerman, sizeof(kGerman) / sizeof(kGerman[0]));
            break;
        case LANG_RUSSIAN:
            Load(kRussian, sizeof(kRussian) / sizeof(kRussian[0]));
            break;
        case LANG_SPANISH:
            Load(kSpanish, sizeof(kSpanish) / sizeof(kSpanish[0]));
            break;
        case LANG_CHINESE:
            Load(kChinese, sizeof(kChinese) / sizeof(kChinese[0]));
            break;
        case LANG_JAPANESE:
            Load(kJapanese, sizeof(kJapanese) / sizeof(kJapanese[0]));
            break;
        default:
            break;
    }
}

const wchar_t* Tr(StrId id) {
    return gTable[id] ? gTable[id] : L"";
}

}  // namespace od
