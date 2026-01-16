#include "mainwindow.h"

#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QRandomGenerator>

#include <QGuiApplication>   // ✅ thêm
#include <QScreen>           // ✅ thêm
static constexpr int SEC_25_MIN = 25 * 60;
static constexpr int SEC_50_MIN = 50 * 60;
static constexpr int SEC_4_HOUR = 4 * 60 * 60;

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    QWidget* central = new QWidget(this);
    setCentralWidget(central);
    // Always on top (ghim cửa sổ)
    setWindowFlags(windowFlags() | Qt::WindowStaysOnTopHint);

    // -------- Quotes --------
    focusQuotes = {
        "Kỷ luật tạo nên sự tự do.",
        "Không tập trung bây giờ, trả giá sau.",
        "Làm việc khi không ai ép bạn.",
        "Không cảm hứng, vẫn làm.",
        "Ngồi xuống. Tập trung. Hoàn thành.",
        "Mỗi phiên tập trung là một lần tự thắng mình.",
        "Im lặng làm việc, để kết quả lên tiếng.",
        "Không cần nhanh, chỉ cần không dừng.",
        "Sự thoải mái hôm nay là áp lực ngày mai.",
        "Bạn đang xây dựng tương lai hoặc đang trì hoãn nó.",
        "Không ai cứu bạn ngoài chính bạn.",
        "Giữ lời hứa với chính mình.",
        "Đau hôm nay, tự do ngày mai.",
        "Làm khó bây giờ để sống dễ sau.",
        "Không tập trung là đang lãng phí đời mình.",
        "Mỗi phút trôi qua hoặc giúp bạn tiến lên, hoặc kéo bạn lại.",
        "Bạn không mệt, bạn chỉ đang muốn bỏ cuộc.",
        "Tập trung là kỹ năng sống còn.",
        "Ngừng phân tâm. Bắt đầu làm.",
        "Nếu không bây giờ, thì khi nào?"
    };

    // -------- UI --------
    timeLabel = new QLabel("25:00");
    timeLabel->setObjectName("TimeLabel");
    timeLabel->setAlignment(Qt::AlignCenter);

    statusLabel = new QLabel("Ready");
    statusLabel->setObjectName("StatusLabel");
    statusLabel->setAlignment(Qt::AlignCenter);

    quoteLabel = new QLabel("Focus on progress, not perfection.");
    quoteLabel->setObjectName("QuoteLabel");
    quoteLabel->setAlignment(Qt::AlignCenter);
    quoteLabel->setWordWrap(true);
    quoteLabel->setStyleSheet(R"(
    QLabel {
        color: #d0d0d0;
        font-size: 15px;
        font-style: italic;
        font-weight: 500;
        padding: 6px 10px;
    }
)");

    mainButton = new QPushButton("START");
    mainButton->setObjectName("MainButton");
    mainButton->setFixedHeight(48);

    btn25m = new QPushButton("25m");
    btn50m = new QPushButton("50m");
    btn4h  = new QPushButton("4h");

    QVBoxLayout* mainLayout = new QVBoxLayout;
    mainLayout->setContentsMargins(30, 30, 30, 30);
    mainLayout->setSpacing(14);

    mainLayout->addWidget(timeLabel);
    mainLayout->addWidget(statusLabel);
    mainLayout->addWidget(quoteLabel);
    mainLayout->addSpacing(10);
    mainLayout->addWidget(mainButton);

    QHBoxLayout* presetLayout = new QHBoxLayout;
    presetLayout->setSpacing(10);
    presetLayout->addWidget(btn25m);
    presetLayout->addWidget(btn50m);
    presetLayout->addWidget(btn4h);

    mainLayout->addSpacing(10);
    mainLayout->addLayout(presetLayout);

    central->setLayout(mainLayout);

    // -------- Timer --------
    qtTimer = new QTimer(this);
    qtTimer->setInterval(1000);

    // -------- Model init --------
    timerModel.setTime(SEC_25_MIN);
    buttonModel.updateByState(timerModel.state);

    // -------- Connect --------
    connect(qtTimer, &QTimer::timeout, this, &MainWindow::onTimerTick);
    connect(mainButton, &QPushButton::clicked, this, &MainWindow::onMainButtonClicked);

    connect(btn25m, &QPushButton::clicked, this, &MainWindow::set25Min);
    connect(btn50m, &QPushButton::clicked, this, &MainWindow::set50Min);
    connect(btn4h,  &QPushButton::clicked, this, &MainWindow::set4Hour);

    updateDisplay();
    updateUIByState();
}

// ================= MAIN BUTTON =================
void MainWindow::onMainButtonClicked()
{
    switch (timerModel.state)
    {
    case TimerState::Idle:
    case TimerState::Paused:
        timerModel.state = TimerState::Running;
        qtTimer->start();
        updateRandomQuote();
        break;

    case TimerState::Running:
        timerModel.state = TimerState::Paused;
        qtTimer->stop();
        break;

    case TimerState::Finished:
        timerModel.reset();
        break;
    }

    buttonModel.updateByState(timerModel.state);
    updateUIByState();
    updateDisplay();
}

// ================= TIMER TICK =================
void MainWindow::onTimerTick()
{
    if (timerModel.tick())
        qtTimer->stop();

    buttonModel.updateByState(timerModel.state);
    updateUIByState();
    updateDisplay();
}

// ================= PRESET =================
void MainWindow::applyPreset(int seconds)
{
    if (timerModel.state == TimerState::Running)
        return;

    qtTimer->stop();
    timerModel.setTime(seconds);

    buttonModel.updateByState(timerModel.state);
    updateUIByState();
    updateDisplay();
}

void MainWindow::set25Min() { applyPreset(SEC_25_MIN); }
void MainWindow::set50Min() { applyPreset(SEC_50_MIN); }
void MainWindow::set4Hour() { applyPreset(SEC_4_HOUR); }

// ================= UI UPDATE =================
void MainWindow::updateUIByState()
{
    mainButton->setText(buttonModel.text);

    switch (timerModel.state)
    {
    case TimerState::Idle:
        statusLabel->setText("Ready");
        break;
    case TimerState::Running:
        statusLabel->setText("Focus Session");
        break;
    case TimerState::Paused:
        statusLabel->setText("Paused");
        break;
    case TimerState::Finished:
        statusLabel->setText("Session Complete 🎉");
        break;
    }
}

void MainWindow::updateDisplay()
{
    int h = timerModel.remainingSeconds / 3600;
    int m = (timerModel.remainingSeconds % 3600) / 60;
    int s = timerModel.remainingSeconds % 60;

    QString text = (h > 0)
                       ? QString("%1:%2:%3").arg(h,2,10,QChar('0'))
                             .arg(m,2,10,QChar('0'))
                             .arg(s,2,10,QChar('0'))
                       : QString("%1:%2").arg(m,2,10,QChar('0'))
                             .arg(s,2,10,QChar('0'));

    timeLabel->setText(text);
}

// ================= QUOTE =================
void MainWindow::updateRandomQuote()
{
    int index = QRandomGenerator::global()->bounded(focusQuotes.size());
    quoteLabel->setText(focusQuotes[index]);
}
// ================= MOVE ==================
void MainWindow::moveToTopRight()
{
    QRect screen = QGuiApplication::primaryScreen()->availableGeometry();

    int x = screen.right() - width() - 20;
    int y = screen.top() + 20;

    move(x, y);
}
void MainWindow::moveEvent(QMoveEvent* event)
{
    QMainWindow::moveEvent(event);
    moveToTopRight(); // ép về vị trí cố định
}
