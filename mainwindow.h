#pragma once

#include <QMainWindow>
#include <QTimer>
#include <QStringList>

// ================= STATE =================
enum class TimerState
{
    Idle,
    Running,
    Paused,
    Finished
};

// ================= TIMER MODEL =================
struct CountdownTimer
{
    int totalSeconds = 0;
    int remainingSeconds = 0;
    TimerState state = TimerState::Idle;

    void setTime(int seconds)
    {
        totalSeconds = seconds;
        remainingSeconds = seconds;
        state = TimerState::Idle;
    }

    void reset()
    {
        remainingSeconds = totalSeconds;
        state = TimerState::Idle;
    }

    bool tick()
    {
        if (state != TimerState::Running || remainingSeconds <= 0)
            return false;

        remainingSeconds--;

        if (remainingSeconds == 0)
        {
            state = TimerState::Finished;
            return true;
        }
        return false;
    }
};

// ================= BUTTON MODEL =================
struct ControlButton
{
    QString text;

    void updateByState(TimerState state)
    {
        switch (state)
        {
        case TimerState::Idle:
        case TimerState::Paused:
            text = "START";
            break;
        case TimerState::Running:
            text = "PAUSE";
            break;
        case TimerState::Finished:
            text = "RESET";
            break;
        }
    }
};

// ================= MAIN WINDOW =================
class QLabel;
class QPushButton;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

private slots:
    void onMainButtonClicked();
    void onTimerTick();
    void set25Min();
    void set50Min();
    void set4Hour();

private:
    void updateDisplay();
    void updateUIByState();
    void applyPreset(int seconds);
    void updateRandomQuote();
protected:
    void moveToTopRight();
    void moveEvent(QMoveEvent* event) override;
private:
    QLabel* timeLabel;
    QLabel* statusLabel;
    QLabel* quoteLabel;

    QPushButton* mainButton;
    QPushButton* btn25m;
    QPushButton* btn50m;
    QPushButton* btn4h;

    QTimer* qtTimer;

    CountdownTimer timerModel;
    ControlButton  buttonModel;

    QStringList focusQuotes;
};
