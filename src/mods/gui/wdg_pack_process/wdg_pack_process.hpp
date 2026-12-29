/* ======================================================================================
 * Library       : vhgguftool
 * Description   : A C++17 CLI/GUI tool for analyzing GGUF v2/v3 models,
 *                 extracting metadata and tensor data,
 *                 and packing BF16 tensors with PushK compression tool.
 * Revision      : 0.2.2
 * Source        : https://github.com/vigatron/vhgguftool
 * Disclaimer    : Provided "AS IS", without warranty.
 * License       : MIT
 * File          : src/mods/gui/wdg_pack_process/wdg_pack_process.hpp
 * Content size  : 10846
 * Date / Time   : 29-12-2026 03:45:39
 * MD5           : 6568c051fcd293df73642d433efa4eb9
 * Notes         : MD5 = file content without header/footer
 * Encoding      : UTF-8
 * Author        : Viktor Glebov / V01G04A81
 * Copyright     : © 2026 Viktor Glebov
 * ========================[ BEGIN FILE CONTENT ]====================================== */
/**
 * @file wdg_pack_process.hpp
 * @brief Окно журнала процесса упаковки GGUF-модели с извлечением BF16-тензоров.
 */

#pragma once

#include <QWidget>

#include "pushk_caller/vhpushkcaller.hpp"

#include <cstddef>

class QHBoxLayout;
class QLabel;
class QLineEdit;
class QPlainTextEdit;
class QProgressBar;
class QPushButton;
class QVBoxLayout;
class VHGGUFModel;
class VHWidgetGGUFPackCtl;
class VHWidgetGGUFPackTensors;

/**
 * @brief Окно журнала процесса упаковки GGUF-модели.
 * @details Создаётся скрытым и показывается при нажатии «Pack» в
 *          VHWidgetGGUFPackCtl. Содержит строку статуса (какой тензор
 *          извлекается/упаковывается), доступный только для чтения
 *          QPlainTextEdit примерно на 10 строк, строку «Output folder»
 *          (поле пути + кнопка обзора), два QProgressBar под окном вывода
 *          (общий прогресс упаковки и прогресс упаковки текущего тензора)
 *          и кнопки «Start», «Stop», «Close».
 *          Процесс компрессии НЕ стартует автоматически — только после
 *          нажатия кнопки «Start». Перед стартом содержимое Output Folder
 *          полностью очищается.
 *          Окно является самостоятельным top-level QWidget с родителем
 *          MainWindow, поэтому не встраивается в layout главного окна.
 *          В заголовке окна отображается имя упаковываемой модели.
 */
class VHWidgetGGUFPackProcess : public QWidget
{
    Q_OBJECT

public:
    /**
     * @brief Конструирует скрытое окно процесса.
     * @param parent Родительский виджет (MainWindow).
     */
    explicit VHWidgetGGUFPackProcess(QWidget *parent = nullptr);

    /**
     * @brief Деструктор.
     */
    ~VHWidgetGGUFPackProcess() override = default;

    /**
     * @brief Устанавливает исходные виджеты для данных упаковки.
     * @details Позволяет процессу получать индексы отмеченных тензоров
     *          и размер части (arrsize).
     * @param tensors Виджет выбора тензоров (источник списка id).
     * @param ctl Виджет управления упаковкой (источник arrsize).
     */
    void setSourceWidgets(VHWidgetGGUFPackTensors *tensors,
                          VHWidgetGGUFPackCtl *ctl);

    /**
     * @brief Устанавливает модель GGUF для упаковки.
     * @param model Указатель на модель GGUF (может быть nullptr).
     */
    void setModel(VHGGUFModel *model);

    /**
     * @brief Подготавливает и показывает окно процесса.
     * @details Очищает журнал, устанавливает заголовок окна с именем
     *          модели, сбрасывает прогресс-бары, блокирует/разблокирует
     *          кнопки. Процесс компрессии НЕ запускается — он стартует
     *          только после нажатия кнопки «Start».
     * @param model Модель GGUF (может быть nullptr или незагруженной).
     */
    void StartProcess(VHGGUFModel *model);

    /**
     * @brief Возвращает путь к папке результата (Output folder).
     * @return Путь из поля «Output folder» без окружающих пробелов.
     */
    QString outputFolder() const;

    /**
     * @brief Добавляет строку в журнал процесса.
     * @param line Текст строки.
     */
    void AppendLog(const QString &line);

    /**
     * @brief Очищает журнал процесса.
     */
    void ClearLog();

private:
    /**
     * @brief Создаёт UI/GUI элементы окна.
     * @details Все элементы создаются через `new` и сохраняются в членах класса.
     */
    void CreateObjects();

    /**
     * @brief Формирует layout окна из созданных компонентов.
     */
    void CreateLayout();

    /**
     * @brief Полностью очищает содержимое Output Folder (удаляет все
     *          файлы и подпапки, включая старые файлы компрессии).
     */
    void clearOutputFolder();

    /**
     * @brief Выполняет алгоритм извлечения и упаковки выбранных тензоров.
     * @details Шаги: 0 — проверка наличия pushk2 (при отсутствии — немедленная
     *          остановка процесса с ошибкой, без обхода фрагментов);
     *          1 — список id отмеченных тензоров; проверка arrsize; создание
     *          подпапок original/, compressed/ и tmp/; далее для каждого
     *          тензора вызывается ProcessTensor(). Любая ошибка при обработке
     *          части (запись оригинала или сжатие) немедленно останавливает
     *          весь процесс упаковки.
     * @param model Загруженная модель GGUF.
     */
    void RunPacking(VHGGUFModel *model);

    /**
     * @brief Извлекает и упаковывает один тензор (все его части).
     * @details При любой ошибке чтения, записи оригинала или сжатия
     *          записывает сообщение в журнал/статус и возвращает false
     *          (процесс упаковки должен быть немедленно остановлен).
     * @param model Загруженная модель GGUF.
     * @param tensorIdx Индекс тензора в модели.
     * @param arrsize Размер части в элементах.
     * @param originalFolder Папка для оригиналов original/.
     * @param compressedFolder Папка для сжатых файлов compressed/.
     * @param tmpFolder Папка tmp/ для логов pushk2 (-logfolder).
     * @return true, если тензор обработан (или пропущен как неподходящий);
     *         false при фатальной ошибке (остановка процесса).
     */
    bool ProcessTensor(VHGGUFModel *model, std::size_t tensorIdx, int arrsize,
                       const QString &originalFolder,
                       const QString &compressedFolder,
                       const QString &tmpFolder);

    /**
     * @brief Обновляет строку статуса окна процесса.
     * @param text Текст статуса (пустая строка — сброс в «Готов к упаковке»).
     */
    void AppendStatus(const QString &text);

    /**
     * @brief Устанавливает общий прогресс упаковки (упаковано / всего тензоров).
     * @param packed Число уже упакованных тензоров.
     * @param total Общее число выбранных для упаковки тензоров.
     */
    void setOverallProgress(int packed, int total);

    /**
     * @brief Устанавливает прогресс упаковки текущего тензора (части / всего частей).
     * @param packedParts Число уже упакованных частей текущего тензора.
     * @param totalParts Общее число частей текущего тензора.
     */
    void setTensorProgress(int packedParts, int totalParts);

    /**
     * @brief Обработчик нажатия кнопки «Start»: очищает Output Folder
     *          и начинает упаковку.
     */
    void OnStartClicked();

    /**
     * @brief Обработчик нажатия кнопки «Stop»: запрашивает остановку упаковки.
     */
    void OnStopClicked();

    /**
     * @brief Скрывает окно процесса по нажатию кнопки «Close».
     */
    void OnCloseClicked();

    /**
     * @brief Открывает диалог выбора Output Folder.
     */
    void OnBrowseOutputFolder();

    QVBoxLayout * m_layout = nullptr;
    QLabel * m_statusLabel = nullptr;      ///< строка статуса: какой тензор и фаза обработки
    QPlainTextEdit * m_log = nullptr;
    QProgressBar * m_overallProgress = nullptr;  ///< общий прогресс: упаковано тензоров / всего выбранных
    QProgressBar * m_tensorProgress = nullptr;   ///< прогресс текущего тензора: упаковано частей / всего частей
    QHBoxLayout * m_buttonLayout = nullptr;
    QPushButton * m_startButton = nullptr;   ///< кнопка «Start» — запуск упаковки
    QPushButton * m_stopButton = nullptr;    ///< кнопка «Stop» — остановка упаковки
    QPushButton * m_closeButton = nullptr;   ///< кнопка «Close» — скрыть окно

    // Output folder строка
    QHBoxLayout * m_outputFolderLayout = nullptr;
    QLabel * m_outputFolderLabel = nullptr;
    QLineEdit * m_outputFolderEdit = nullptr;
    QPushButton * m_outputFolderButton = nullptr;

    VHGGUFModel * m_model = nullptr;         ///< модель GGUF для упаковки
    VHWidgetGGUFPackTensors * m_packTensorsWidget = nullptr; ///< источник списка id тензоров
    VHWidgetGGUFPackCtl * m_packCtlWidget = nullptr;         ///< источник arrsize
    VHPushKCaller m_pushkCaller;                             ///< обертка для сжатия частей через pushk2
    bool m_stopRequested = false;                            ///< флаг запроса остановки упаковки
};
/* ========================[  END FILE CONTENT  ]========================
 * Library          : vhgguftool
 * File             : src/mods/gui/wdg_pack_process/wdg_pack_process.hpp
 * Revision         : 0.2.2
 * Content size     : 10846
 * Date / Time      : 29-12-2026 03:45:39
 * MD5              : 6568c051fcd293df73642d433efa4eb9
 * Copyright        : © 2026 Viktor Glebov
 * ====================================================================== */