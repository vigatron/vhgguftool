/* ======================================================================================
 * Library       : vhgguftool
 * Description   : A C++17 CLI/GUI tool for analyzing GGUF v2/v3 models,
 *                 extracting metadata and tensor data,
 *                 and packing BF16 tensors with PushK compression tool.
 * Revision      : 0.2.2
 * Source        : https://github.com/vigatron/vhgguftool
 * Disclaimer    : Provided "AS IS", without warranty.
 * License       : MIT
 * File          : src/mods/gui/wdg_pack_process/wdg_pack_process.cpp
 * Content size  : 30561
 * Date / Time   : 29-12-2026 03:45:39
 * MD5           : c06c127262491f982683ebb0b7a087d4
 * Notes         : MD5 = file content without header/footer
 * Encoding      : UTF-8
 * Author        : Viktor Glebov / V01G04A81
 * Copyright     : © 2026 Viktor Glebov
 * ========================[ BEGIN FILE CONTENT ]====================================== */
/**
 * @file wdg_pack_process.cpp
 * @brief Реализация окна журнала процесса упаковки GGUF-модели.
 */

#include "wdg_pack_process.hpp"

#include "gguf/ggml_type.hpp"
#include "gguf/vhggufmodel/vhggufmodel.hpp"
#include "gguf/vhgguftensor.hpp"
#include "iconsdb/vhiconsdb.hpp"
#include "wdg_pack_ctl/wdg_pack_ctl.hpp"
#include "wdg_pack_tensors/wdg_pack_tensors.hpp"

#include <QApplication>
#include <QDir>
#include <QFile>
#include <QFileDialog>
#include <QFileInfo>
#include <QFont>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPlainTextEdit>
#include <QProgressBar>
#include <QPushButton>
#include <QScrollBar>
#include <QSize>
#include <QTextCursor>
#include <QVBoxLayout>

#include <algorithm>
#include <cstdint>
#include <vector>

#include "texttools/texttools.hpp"

namespace {

constexpr int kLogLines = 10;

/**
 * @brief Санитизирует имя до безопасного имени папки.
 * @details Заменяет все небуквенно-цифровые символы (кроме '_', '-', '.')
 *          на '_'. Пустое имя заменяется на "item".
 * @param name Имя (отображаемое имя модели или имя тензора).
 * @return Безопасное имя для использования как имени подпапки.
 */
QString SafeFolderName(const QString &name)
{
    QString result = name;
    for (QChar &c : result) {
        if (!c.isLetterOrNumber() && c != QLatin1Char('_') &&
            c != QLatin1Char('-') && c != QLatin1Char('.'))
            c = QLatin1Char('_');
    }
    if (result.isEmpty())
        result = QStringLiteral("model");
    return result;
}

/**
 * @brief Записывает часть BF16-массива в бинарный файл.
 * @param path Путь к выходному файлу.
 * @param data Массив BF16-элементов.
 * @return true при успешной записи всех байт.
 */
bool WriteBf16File(const QString &path, const std::vector<uint16_t> &data)
{
    QFile file(path);
    if (!file.open(QIODevice::WriteOnly))
        return false;

    const qint64 expected =
        static_cast<qint64>(data.size()) * static_cast<qint64>(sizeof(uint16_t));
    const qint64 written =
        file.write(reinterpret_cast<const char *>(data.data()), expected);
    file.close();

    return written == expected;
}

} // namespace

/**
 * @brief Конструирует скрытое окно процесса.
 * @details Создаёт top-level окно со строкой статуса, журналом и кнопкой «Close».
 *          Создание элементов выполняется в CreateObjects(),
 *          формирование layout — в CreateLayout().
 * @param parent Родительский виджет (MainWindow).
 */
VHWidgetGGUFPackProcess::VHWidgetGGUFPackProcess(QWidget *parent)
    : QWidget(parent)
{
    setWindowFlag(Qt::Window, true);
    setWindowTitle(QStringLiteral("GGUF Pack Process"));

    CreateObjects();
    CreateLayout();
}

/**
 * @brief Создаёт UI/GUI элементы окна.
 * @details Все элементы создаются через `new` и сохраняются в членах класса.
 */
void VHWidgetGGUFPackProcess::CreateObjects()
{
    m_layout = new QVBoxLayout(this);

    // Строка статуса: отображает имя тензора и фазу обработки.
    m_statusLabel = new QLabel(QStringLiteral("Готов к упаковке"), this);
    m_statusLabel->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    QFont statusFont = m_statusLabel->font();
    statusFont.setBold(true);
    m_statusLabel->setFont(statusFont);
    m_statusLabel->setStyleSheet(QStringLiteral("QLabel { color: #2c5f2a; }"));

    m_log = new QPlainTextEdit(this);
    m_log->setReadOnly(true);
    m_log->setLineWrapMode(QPlainTextEdit::NoWrap);
    const int lineHeight = m_log->fontMetrics().lineSpacing();
    m_log->setMinimumHeight(lineHeight * kLogLines + 16);

    // Прогресс-бар общего прогресса упаковки:
    // упаковано тензоров / выбрано тензоров для упаковки (в %).
    m_overallProgress = new QProgressBar(this);
    m_overallProgress->setRange(0, 100);
    m_overallProgress->setValue(0);
    m_overallProgress->setTextVisible(true);
    m_overallProgress->setFormat(QStringLiteral("%v / %m (%p%)"));

    // Прогресс-бар упаковки текущего тензора:
    // упаковано частей / всего частей в тензоре (в %).
    m_tensorProgress = new QProgressBar(this);
    m_tensorProgress->setRange(0, 100);
    m_tensorProgress->setValue(0);
    m_tensorProgress->setTextVisible(true);
    m_tensorProgress->setFormat(QStringLiteral("%v / %m (%p%)"));

    // Строка Output Folder: метка, поле пути и кнопка обзора.
    m_outputFolderLayout = new QHBoxLayout();

    m_outputFolderLabel = new QLabel(QStringLiteral("Output folder"), this);
    m_outputFolderLabel->setToolTip(
        QStringLiteral("Folder for packed layers and compression files"));

    m_outputFolderEdit = new QLineEdit(this);
    m_outputFolderEdit->setPlaceholderText(
        QStringLiteral("Path to output folder"));
    m_outputFolderEdit->setText(
        QStringLiteral("/tmp/ramdisk/vhgguftool/output"));
    m_outputFolderEdit->setToolTip(
        QStringLiteral("Folder for packed layers and compression files"));

    m_outputFolderButton = new QPushButton(QStringLiteral("Browse..."), this);
    m_outputFolderButton->setIcon(VHIconsDB::GetIcon("folder"));
    m_outputFolderButton->setIconSize(QSize(16, 16));
    m_outputFolderButton->setToolTip(QStringLiteral("Select output folder"));
    connect(m_outputFolderButton, &QPushButton::clicked,
            this, &VHWidgetGGUFPackProcess::OnBrowseOutputFolder);

    m_buttonLayout = new QHBoxLayout();

    m_startButton = new QPushButton(QStringLiteral("Start"), this);
    m_startButton->setIcon(VHIconsDB::GetIcon("play"));
    m_startButton->setIconSize(QSize(16, 16));
    connect(m_startButton, &QPushButton::clicked,
            this, &VHWidgetGGUFPackProcess::OnStartClicked);

    m_stopButton = new QPushButton(QStringLiteral("Stop"), this);
    m_stopButton->setIcon(VHIconsDB::GetIcon("minimize"));
    m_stopButton->setIconSize(QSize(16, 16));
    m_stopButton->setEnabled(false);
    connect(m_stopButton, &QPushButton::clicked,
            this, &VHWidgetGGUFPackProcess::OnStopClicked);

    m_closeButton = new QPushButton(QStringLiteral("Close"), this);
    m_closeButton->setIcon(VHIconsDB::GetIcon("x"));
    m_closeButton->setIconSize(QSize(16, 16));
    connect(m_closeButton, &QPushButton::clicked,
            this, &VHWidgetGGUFPackProcess::OnCloseClicked);
}

/**
 * @brief Формирует layout окна из созданных компонентов.
 */
void VHWidgetGGUFPackProcess::CreateLayout()
{
    m_layout->setContentsMargins(8, 8, 8, 8);
    m_layout->addWidget(m_statusLabel);
    m_layout->addWidget(m_log);
    m_layout->addWidget(m_overallProgress);
    m_layout->addWidget(m_tensorProgress);

    // Строка Output Folder.
    m_outputFolderLayout->addWidget(m_outputFolderLabel);
    m_outputFolderLayout->addWidget(m_outputFolderEdit, 1);
    m_outputFolderLayout->addWidget(m_outputFolderButton);
    m_layout->addLayout(m_outputFolderLayout);

    m_buttonLayout->addStretch(1);
    m_buttonLayout->addWidget(m_startButton);
    m_buttonLayout->addWidget(m_stopButton);
    m_buttonLayout->addWidget(m_closeButton);
    m_layout->addLayout(m_buttonLayout);

    setMinimumWidth(460);
    resize(640, m_log->minimumHeight() + m_statusLabel->sizeHint().height() + 96);
}

/**
 * @brief Устанавливает исходные виджеты для данных упаковки.
 * @param tensors Виджет выбора тензоров (источник списка id).
 * @param ctl Виджет управления упаковкой (источник arrsize).
 */
void VHWidgetGGUFPackProcess::setSourceWidgets(VHWidgetGGUFPackTensors *tensors,
                                               VHWidgetGGUFPackCtl *ctl)
{
    m_packTensorsWidget = tensors;
    m_packCtlWidget = ctl;
}

/**
 * @brief Запускает отображение процесса для указанной модели.
 * @details Очищает журнал, выводит отображаемое имя модели и строку
 *          «Starting packing process ...», затем выполняет алгоритм
 *          извлечения и упаковки выбранных BF16-тензоров и показывает окно.
 * @param model Модель GGUF (может быть nullptr или незагруженной).
 */
void VHWidgetGGUFPackProcess::setModel(VHGGUFModel *model)
{
    m_model = model;
}

void VHWidgetGGUFPackProcess::StartProcess(VHGGUFModel *model)
{
    // Запоминаем модель, чтобы кнопка «Start» могла запустить упаковку
    // повторно без участия MainWindow.
    m_model = model;
    m_stopRequested = false;

    ClearLog();
    AppendStatus(QString());

    const QString modelName = (model && model->is_loaded())
                                  ? QString::fromStdString(model->display_name())
                                  : QStringLiteral("(not loaded)");
    AppendLog(QStringLiteral("Model: %1").arg(modelName));
    AppendLog(QStringLiteral("Ready. Нажмите «Start» для начала упаковки."));

    // Заголовок окна с именем модели.
    setWindowTitle(
        QStringLiteral("GGUF Pack Process — %1").arg(modelName));

    // Показываем окно процесса сразу,
    // и обрабатываем события, чтобы окно и первые строки журнала
    // отобразились немедленно.
    show();
    raise();
    activateWindow();
    QApplication::processEvents();

    // Кнопки до начала упаковки: Start включён, Stop выключен.
    m_startButton->setEnabled(true);
    m_stopButton->setEnabled(false);
}

/**
 * @brief Выполняет алгоритм извлечения и упаковки выбранных тензоров.
 * @details Шаги:
 *          0 — проверка наличия pushk2 (при отсутствии — немедленная
 *              остановка процесса с ошибкой, без обхода фрагментов);
 *          1 — получить список id отмеченных тензоров (QCheckBox);
 *          проверка arrsize и создание подпапок original/ и compressed/;
 *          далее для каждого тензора вызывается ProcessTensor().
 *          Любая ошибка при обработке части (запись оригинала или сжатие)
 *          немедленно останавливает весь процесс упаковки.
 * @param model Загруженная модель GGUF.
 */
void VHWidgetGGUFPackProcess::RunPacking(VHGGUFModel *model)
{
    // Шаг 0 — проверка наличия pushk2 в самом начале процесса.
    // Если утилита не найдена — процесс упаковки сразу останавливается
    // с сообщением об ошибке, фрагменты не обрабатываются.
    if (!VHPushKCaller::isAvailable()) {
        AppendLog(QStringLiteral(
            "Ошибка: pushk2 не найден в системе. Упаковка прервана, файлы не сохранены."));
        AppendStatus(QStringLiteral("Ошибка: pushk2 не найден"));
        return;
    }

    // Шаг 1 — список id выбранных тензоров (QCheckBox).
    const std::vector<std::size_t> tensorIds =
        m_packTensorsWidget->selectedTensorIndices();

    if (tensorIds.empty()) {
        AppendLog(QStringLiteral("Нет выбранных тензоров для упаковки."));
        AppendStatus(QStringLiteral("Нет выбранных тензоров"));
        return;
    }

    // Инициализируем прогресс-бары перед началом упаковки.
    setOverallProgress(0, static_cast<int>(tensorIds.size()));
    setTensorProgress(0, 0);

    // Параметры упаковки.
    const int arrsize = m_packCtlWidget->arraysCount();
    if (arrsize <= 0) {
        AppendLog(
            QStringLiteral("Ошибка: arrsize (%1) должен быть больше 0.").arg(arrsize));
        AppendStatus(QStringLiteral("Ошибка: неверный arrsize"));
        return;
    }

    const QString outputDir = outputFolder();
    if (!QDir(outputDir).mkpath(".")) {
        AppendLog(
            QStringLiteral("Ошибка: не удалось создать папку вывода %1.")
                .arg(outputDir));
        AppendStatus(QStringLiteral("Ошибка: папка вывода"));
        return;
    }

    // Папки original/ compressed/ tmp/ создаются внутри подпапки
    // <outputDir>/<tensorName>/ для каждого тензора в цикле ниже.

    int processedTensors = 0;

    for (const std::size_t tensorIdx : tensorIds) {
        // Проверяем запрос остановки от пользователя (кнопка «Stop»).
        if (m_stopRequested) {
            AppendStatus(QStringLiteral("Остановка упаковки ..."));
            AppendLog(QStringLiteral("Упаковка остановлена пользователем после %1 тензоров.")
                          .arg(processedTensors));
            break;
        }

        const VHGUFFTensor &tensor = model->GetTensor(tensorIdx);
        const QString tensorName = QString::fromStdString(tensor.name);

        // Подпапка упаковки по имени тензора: <outputDir>/<tensorName>/
        const QString tensorFolderName = SafeFolderName(tensorName);
        const QString tensorFolder =
            outputDir + QDir::separator() + tensorFolderName;

        const QString originalFolder =
            tensorFolder + QDir::separator() + QStringLiteral("original");
        const QString compressedFolder =
            tensorFolder + QDir::separator() + QStringLiteral("compressed");
        const QString tmpFolder =
            tensorFolder + QDir::separator() + QStringLiteral("tmp");

        if (!QDir().mkpath(tensorFolder)) {
            AppendLog(
                QStringLiteral("Ошибка: не удалось создать папку %1.").arg(tensorFolder));
            AppendStatus(QStringLiteral("Ошибка: папка тензора"));
            return;
        }
        if (!QDir(tensorFolder).mkpath(QStringLiteral("original"))) {
            AppendLog(
                QStringLiteral("Ошибка: не удалось создать папку %1.").arg(originalFolder));
            AppendStatus(QStringLiteral("Ошибка: папка original"));
            return;
        }
        if (!QDir(tensorFolder).mkpath(QStringLiteral("compressed"))) {
            AppendLog(
                QStringLiteral("Ошибка: не удалось создать папку %1.").arg(compressedFolder));
            AppendStatus(QStringLiteral("Ошибка: папка compressed"));
            return;
        }
        if (!QDir(tensorFolder).mkpath(QStringLiteral("tmp"))) {
            AppendLog(
                QStringLiteral("Ошибка: не удалось создать папку %1.").arg(tmpFolder));
            AppendStatus(QStringLiteral("Ошибка: папка tmp"));
            return;
        }

        if (!ProcessTensor(model, tensorIdx, arrsize,
                           originalFolder, compressedFolder, tmpFolder)) {
            // Ошибка уже записана в журнал/статус — процесс остановлен.
            return;
        }
        ++processedTensors;
        setOverallProgress(processedTensors, static_cast<int>(tensorIds.size()));
        QApplication::processEvents();
    }

    if (m_stopRequested) {
        AppendStatus(QStringLiteral("Упаковка остановлена"));
    } else {
        AppendStatus(QStringLiteral("Упаковка завершена"));
        AppendLog(
            QStringLiteral("Packing process finished. Обработано %1 тензоров.")
                .arg(processedTensors));
    }
}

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
 * @return true, если тензор обработан (или пропущен как неподходящий);
 *         false при фатальной ошибке (остановка процесса).
 */
bool VHWidgetGGUFPackProcess::ProcessTensor(VHGGUFModel *model,
                                            std::size_t tensorIdx, int arrsize,
                                            const QString &originalFolder,
                                            const QString &compressedFolder,
                                            const QString &tmpFolder)
{
    const VHGUFFTensor &tensor = model->GetTensor(tensorIdx);

    // Проверяем, что тензор подходит для упаковки (BF16, 2D).
    if (tensor.type != GGML_TYPE_BF16 || tensor.dims.size() != 2) {
        AppendLog(QStringLiteral("Пропуск %1: не BF16 или не 2D тензор.")
                      .arg(QString::fromStdString(tensor.name)));
        return true;
    }

    const QString tensorName = QString::fromStdString(tensor.name);
    const u64 elements = tensor.dim_full_size();
    const u64 declaredParts =
        elements > 0 ? (elements + static_cast<u64>(arrsize) - 1) /
                           static_cast<u64>(arrsize)
                     : 0;

    AppendLog(QStringLiteral(
                  "Processing %1 (id=%2, elements=%3, arrsize=%4, parts=%5) ...")
                  .arg(tensorName)
                  .arg(static_cast<qlonglong>(tensorIdx))
                  .arg(static_cast<qlonglong>(elements))
                  .arg(arrsize)
                  .arg(static_cast<qlonglong>(declaredParts)));

    QApplication::processEvents();

    // Шаг 2 — извлечь BF16-данные тензора (весь тензор, все слои).
    const std::vector<uint16_t> bf16Data =
        model->ReadTensorContent(tensorIdx, 0, 0);

    if (bf16Data.empty()) {
        AppendLog(QStringLiteral("%1: ошибка чтения BF16 данных.")
                      .arg(tensorName));
        AppendLog(QStringLiteral("Упаковка прервана."));
        AppendStatus(QStringLiteral("Ошибка чтения: %1").arg(tensorName));
        return false;
    }

    // Шаг 3 — дробить массив BF16 на части по arrsize элементов.
    const u64 total = static_cast<u64>(bf16Data.size());
    const u64 totalParts =
        (total + static_cast<u64>(arrsize) - 1) / static_cast<u64>(arrsize);
    u64 offset = 0;
    int part = 1;
    int packedParts = 0;   // число уже упакованных частей текущего тензора
    int savedParts = 0;
    int compressedParts = 0;
    qint64 totalCompressedSize = 0;

    // Инициализируем прогресс-бар текущего тензора (0 из totalParts частей).
    setTensorProgress(0, static_cast<int>(totalParts));

    while (offset < total) {
        // Проверяем запрос остановки от пользователя (кнопка «Stop»).
        if (m_stopRequested) {
            AppendStatus(QStringLiteral("Остановка упаковки ..."));
            return false;
        }

        const u64 partSize =
            std::min<u64>(static_cast<u64>(arrsize), total - offset);

        std::vector<uint16_t> partData(
            bf16Data.begin() + static_cast<std::ptrdiff_t>(offset),
            bf16Data.begin() + static_cast<std::ptrdiff_t>(offset) +
                static_cast<std::ptrdiff_t>(partSize));

        // Шаг 6 — имя файла <name>_part<part>.bf16.
        const QString fileName =
            QStringLiteral("%1_part%2.bf16").arg(tensorName).arg(part);
        const QString originalPath =
            originalFolder + QDir::separator() + fileName;

        // Шаг 4 — сохранить оригинал части в original/.
        AppendStatus(QStringLiteral("Извлечение: %1 (part %2/%3)")
                         .arg(tensorName)
                         .arg(part)
                         .arg(totalParts));
        QApplication::processEvents();

        if (!WriteBf16File(originalPath, partData)) {
            AppendLog(QStringLiteral("%1: ошибка записи файла %2.")
                          .arg(tensorName, fileName));
            AppendLog(QStringLiteral("Упаковка прервана."));
            AppendStatus(QStringLiteral("Ошибка записи: %1").arg(fileName));
            return false;
        }
        ++savedParts;

        // Шаг 5 — сжать часть через pushk2 в compressed/ (.bf16.pushk).
        const QString compressedPath =
            compressedFolder + QDir::separator() + fileName +
            QStringLiteral(".pushk");

        AppendStatus(QStringLiteral("Компрессия: %1 (part %2/%3)")
                         .arg(tensorName)
                         .arg(part)
                         .arg(totalParts));
        QApplication::processEvents();

        if (!m_pushkCaller.packFile(originalPath, compressedPath,
                                    QStringLiteral("-userhint-bf16array"),
                                    QString(), tmpFolder)) {
            const QString compressError = m_pushkCaller.lastError();
            AppendLog(QStringLiteral("%1: ошибка сжатия — %2")
                          .arg(fileName, compressError));
            AppendLog(QStringLiteral("Упаковка прервана."));
            AppendStatus(QStringLiteral("Ошибка сжатия: %1").arg(fileName));
            return false;
        }

        ++compressedParts;
        // Накопление суммарного размера сжатых файлов-частей для колонки Packed Size.
        const QFileInfo compressedInfo(compressedPath);
        if (compressedInfo.exists() && compressedInfo.isFile())
            totalCompressedSize += compressedInfo.size();

        AppendLog(QStringLiteral("%1: сжато в %2").arg(fileName, compressedPath));

        offset += partSize;
        ++part;
        ++packedParts;
        setTensorProgress(packedParts, static_cast<int>(totalParts));

        QApplication::processEvents();
    }

    AppendLog(QStringLiteral("%1: сохранено %2 оригиналов в %3")
                  .arg(tensorName)
                  .arg(savedParts)
                  .arg(originalFolder));
    AppendLog(QStringLiteral("%1: сжато %2 частей в %3")
                  .arg(tensorName)
                  .arg(compressedParts)
                  .arg(compressedFolder));

    // Заполняем колонки Packed Size и Ratio % в виджете тензоров.
    const qint64 originalBytes =
        static_cast<qint64>(total) * static_cast<qint64>(sizeof(uint16_t));
    if (m_packTensorsWidget)
        m_packTensorsWidget->setPackedInfo(tensorIdx, totalCompressedSize, originalBytes);

    return true;
}

/**
 * @brief Обновляет строку статуса окна процесса.
 * @param text Текст статуса (пустая строка — сброс в «Готов к упаковке»).
 */
void VHWidgetGGUFPackProcess::AppendStatus(const QString &text)
{
    if (text.isEmpty()) {
        m_statusLabel->setText(QStringLiteral("Готов к упаковке"));
        m_statusLabel->setStyleSheet(QStringLiteral("QLabel { color: #2c5f2a; }"));
    } else {
        m_statusLabel->setText(text);
        m_statusLabel->setStyleSheet(QStringLiteral("QLabel { color: #b3541e; }"));
    }
}

/**
 * @brief Добавляет строку в журнал процесса.
 * @param line Текст строки.
 */
void VHWidgetGGUFPackProcess::AppendLog(const QString &line)
{
    m_log->appendPlainText(line);

    QTextCursor cursor = m_log->textCursor();
    cursor.movePosition(QTextCursor::End);
    m_log->setTextCursor(cursor);
    m_log->ensureCursorVisible();
    // Длинная строка не должна сдвигать видимую область вправо — виден
    // должен оставаться текст с самого начала (слева).
    m_log->horizontalScrollBar()->setValue(0);
}

/**
 * @brief Очищает журнал процесса.
 */
void VHWidgetGGUFPackProcess::ClearLog()
{
    m_log->clear();
}

/**
 * @brief Скрывает окно процесса по нажатию кнопки «Close».
 */
void VHWidgetGGUFPackProcess::OnCloseClicked()
{
    hide();
}

void VHWidgetGGUFPackProcess::OnStartClicked()
{
    if (!m_model) {
        AppendLog(QStringLiteral("Ошибка: модель GGUF не задана."));
        return;
    }
    if (!m_model->is_loaded()) {
        AppendLog(QStringLiteral("Ошибка: модель не загружена."));
        return;
    }
    if (!m_packTensorsWidget || !m_packCtlWidget) {
        AppendLog(QStringLiteral("Ошибка: не установлены исходные виджеты упаковки."));
        return;
    }

    // Очищаем Output Folder от старых файлов компрессии перед началом.
    clearOutputFolder();

    // Кнопки на время упаковки: Start выключен, Stop включён.
    m_startButton->setEnabled(false);
    m_stopButton->setEnabled(true);

    AppendLog(QStringLiteral("Starting packing process ..."));
    RunPacking(m_model);

    // Упаковка завершена (успешно, с ошибкой или остановлена пользователем).
    m_startButton->setEnabled(true);
    m_stopButton->setEnabled(false);
}

void VHWidgetGGUFPackProcess::OnStopClicked()
{
    m_stopRequested = true;
    AppendStatus(QStringLiteral("Остановка упаковки ..."));
    AppendLog(QStringLiteral("Запрос остановки упаковки пользователем."));
}

/**
 * @brief Возвращает путь к папке результата (Output folder).
 * @return Путь из поля «Output folder» без окружающих пробелов.
 */
QString VHWidgetGGUFPackProcess::outputFolder() const
{
    return m_outputFolderEdit->text().trimmed();
}

/**
 * @brief Открывает диалог выбора Output Folder.
 */
void VHWidgetGGUFPackProcess::OnBrowseOutputFolder()
{
    const QString current = m_outputFolderEdit->text().trimmed();
    const QString dir = QFileDialog::getExistingDirectory(
        this,
        QStringLiteral("Select Output Folder"),
        current);
    if (!dir.isEmpty())
        m_outputFolderEdit->setText(dir);
}

/**
 * @brief Полностью очищает содержимое Output Folder (удаляет все
 *          файлы и подпапки, включая старые файлы компрессии).
 */
void VHWidgetGGUFPackProcess::clearOutputFolder()
{
    const QString folder = outputFolder();
    if (folder.isEmpty()) {
        AppendLog(QStringLiteral("Ошибка: Output folder не указан."));
        return;
    }

    QDir dir(folder);
    if (!dir.exists()) {
        // Создаём папку, если её нет.
        if (!dir.mkpath(".")) {
            AppendLog(
                QStringLiteral("Ошибка: не удалось создать папку %1.").arg(folder));
            return;
        }
        return;
    }

    const QStringList entries = dir.entryList(QDir::AllEntries | QDir::NoDotAndDotDot);
    for (const QString &entry : entries) {
        const QString path = dir.absoluteFilePath(entry);
        QFileInfo info(path);
        if (info.isDir()) {
            QDir subDir(path);
            if (!subDir.removeRecursively()) {
                AppendLog(QStringLiteral("Не удалось удалить папку %1.").arg(path));
            }
        } else {
            if (!QFile::remove(path)) {
                AppendLog(QStringLiteral("Не удалось удалить файл %1.").arg(path));
            }
        }
    }

    AppendLog(QStringLiteral("Output folder очищен: %1").arg(folder));
}

void VHWidgetGGUFPackProcess::setOverallProgress(int packed, int total)
{
    if (!m_overallProgress)
        return;
    const int maximum = total > 0 ? total : 100;
    m_overallProgress->setRange(0, maximum);
    m_overallProgress->setValue(packed);
}

void VHWidgetGGUFPackProcess::setTensorProgress(int packedParts,
                                                int totalParts)
{
    if (!m_tensorProgress)
        return;
    const int maximum = totalParts > 0 ? totalParts : 100;
    m_tensorProgress->setRange(0, maximum);
    m_tensorProgress->setValue(packedParts);
}
/* ========================[  END FILE CONTENT  ]========================
 * Library          : vhgguftool
 * File             : src/mods/gui/wdg_pack_process/wdg_pack_process.cpp
 * Revision         : 0.2.2
 * Content size     : 30561
 * Date / Time      : 29-12-2026 03:45:39
 * MD5              : c06c127262491f982683ebb0b7a087d4
 * Copyright        : © 2026 Viktor Glebov
 * ====================================================================== */