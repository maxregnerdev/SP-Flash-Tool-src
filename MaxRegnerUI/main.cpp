#include <QApplication>
#include <QSplashScreen>
#include <QPixmap>
#include <QTimer>
#include "MaxRegnerUI/src/MaxRegnerMainWindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    // Set application info
    app.setApplicationName("MaxRegner UI - SP Flash Tool");
    app.setApplicationVersion("1.0.0");
    app.setOrganizationName("MaxRegner Dev");
    app.setOrganizationDomain("maxregner.dev");

    // Set style
    app.setStyle("Fusion");

    // Set global stylesheet for dark theme
    QString styleSheet = 
        "QApplication { background-color: #1a1a2e; color: #00ff00; font-family: 'Consolas', monospace; }"
        "QMessageBox { background-color: #1a1a2e; color: #00ff00; }"
        "QMessageBox QLabel { color: #00ff00; }"
        "QMessageBox QPushButton { background: #0f3460; color: #00ff00; border: 2px solid #00ff00; padding: 8px 16px; }"
        "QFileDialog { background-color: #1a1a2e; color: #00ff00; }"
        "QFileDialog QListView { background-color: #0f0f1a; color: #00ff00; }"
        "QFileDialog QTreeView { background-color: #0f0f1a; color: #00ff00; }"
        "QInputDialog { background-color: #1a1a2e; color: #00ff00; }"
        "QInputDialog QLineEdit { background-color: #0f0f1a; color: #00ff00; border: 2px solid #00ff00; }"
        "QColorDialog { background-color: #1a1a2e; }"
        "QFontDialog { background-color: #1a1a2e; }"
        "QProgressDialog { background-color: #1a1a2e; color: #00ff00; }"
        "QProgressDialog QProgressBar { border: 2px solid #00ff00; background: #0f0f1a; text-align: center; }"
        "QWizard { background-color: #1a1a2e; color: #00ff00; }"
        "QWizard QPushButton { background: #0f3460; color: #00ff00; border: 2px solid #00ff00; }"
        "QCalendarWidget { background-color: #1a1a2e; color: #00ff00; }"
        "QCalendarWidget QToolButton { background: #0f3460; color: #00ff00; border: 1px solid #00ff00; }"
        "QComboBox QAbstractItemView { background-color: #0f0f1a; color: #00ff00; border: 2px solid #00ff00; }"
        "QToolTip { background-color: #0f0f1a; color: #00ff00; border: 2px solid #00ff00; padding: 8px; }"
        "QMenu::separator { background: #00ff00; height: 1px; }"
        "QDockWidget { background-color: #1a1a2e; color: #00ff00; border: 2px solid #00ff00; }"
        "QDockWidget::title { background-color: #16213e; color: #00ff00; border: 1px solid #00ff00; padding: 8px; }"
        "QTabBar::tab:disabled { color: #008000; background: #0f0f1a; }"
        "QScrollBar { background: #0f0f1a; border: 1px solid #008000; }"
        "QScrollBar::handle { background: qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #00ff00, stop:1 #008000); border-radius: 5px; }"
        "QScrollBar::add-line, QScrollBar::sub-line { background: #16213e; border: 1px solid #008000; }"
        "QScrollBar::add-line:pressed, QScrollBar::sub-line:pressed { background: #0f3460; }"
        "QScrollBar::add-line:hover, QScrollBar::sub-line:hover { background: #1a4a7a; }"
        "QSlider::groove:horizontal { background: #0f0f1a; border: 2px solid #00ff00; height: 8px; border-radius: 4px; }"
        "QSlider::handle:horizontal { background: qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #00ff00, stop:1 #008000); border: 1px solid #00ff00; width: 16px; height: 16px; border-radius: 8px; }"
        "QSlider::groove:vertical { background: #0f0f1a; border: 2px solid #00ff00; width: 8px; border-radius: 4px; }"
        "QSlider::handle:vertical { background: qlinear-gradient(x1:0, y1:0, x2:1, y2:1, stop:0 #00ff00, stop:1 #008000); border: 1px solid #00ff00; width: 16px; height: 16px; border-radius: 8px; }"
        "QRadioButton { color: #00ff00; spacing: 8px; }"
        "QRadioButton::indicator { width: 20px; height: 20px; }"
        "QRadioButton::indicator:checked { background: #00ff00; border: 2px solid #00ff00; }"
        "QSpinBox, QDoubleSpinBox { background: #0f0f1a; color: #00ff00; border: 2px solid #008000; padding: 4px; }"
        "QSpinBox::up-button, QSpinBox::down-button, QDoubleSpinBox::up-button, QDoubleSpinBox::down-button { background: #16213e; border: 1px solid #00ff00; width: 20px; }"
        "QDateEdit, QTimeEdit, QDateTimeEdit { background: #0f0f1a; color: #00ff00; border: 2px solid #008000; }"
        "QDateEdit::drop-down, QTimeEdit::drop-down, QDateTimeEdit::drop-down { background: #16213e; border: 1px solid #00ff00; }"
        "QLCDNumber { background: #0f0f1a; color: #00ff00; border: 2px solid #008000; }"
        "QDial { background: #0f0f1a; border: 2px solid #00ff00; }"
        "QDial::handle { background: qlinear-gradient(x1:0, y1:0, x2:1, y2:1, stop:0 #00ff00, stop:1 #008000); border: 2px solid #00ff00; width: 12px; height: 12px; border-radius: 6px; }"
        "QToolBox::tab { background: qlinear-gradient(x1:0, y1:0, x2:1, y2:1, stop:0 #16213e, stop:1 #0f3460); color: #00ff00; padding: 8px; border: 1px solid #00ff00; }"
        "QToolBox::tab:selected { background: qlinear-gradient(x1:0, y1:0, x2:1, y2:1, stop:0 #00ff00, stop:1 #00aa00); color: #000000; }"
        "QHeaderView { background: #16213e; color: #00ff00; border: 1px solid #00ff00; }"
        "QHeaderView::section { background: #16213e; color: #00ff00; border: 1px solid #00ff00; padding: 4px; }"
        "QTreeWidget { background: #0f0f1a; color: #00ff00; border: 2px solid #00ff00; }"
        "QTreeWidget::item:selected { background: #00aa00; color: #ffffff; }"
        "QListWidget { background: #0f0f1a; color: #00ff00; border: 2px solid #00ff00; }"
        "QListWidget::item:selected { background: #00aa00; color: #ffffff; }"
        "QTableWidget { background: #0f0f1a; color: #00ff00; border: 2px solid #00ff00; gridline-color: #008000; }"
        "QTableWidget::item:selected { background: #00aa00; color: #ffffff; }"
        "QTextBrowser { background: #0f0f1a; color: #00ff00; border: 2px solid #008000; }"
        "QGraphicsView { background: #0f0f1a; border: 2px solid #008000; }"
        "QOpenGLWidget { background: #0f0f1a; }"
        "QWebView { background: #0f0f1a; }"
        "QWebEngineView { background: #0f0f1a; }"
        "QQuickWidget { background: #0f0f1a; }"
        "QQuickView { background: #0f0f1a; }"
        "QPrintPreviewWidget { background: #0f0f1a; }"
        "QPrintPreviewDialog { background: #1a1a2e; }"
        "QSizeGrip { background: #0f0f1a; }"
        "QStatusBar::size-grip { background: #0f0f1a; }"
        "QMdiArea { background: #0f0f1a; }"
        "QMdiSubWindow { background: #1a1a2e; border: 2px solid #00ff00; }"
        "QMdiSubWindow::title { background: #16213e; color: #00ff00; border: 1px solid #00ff00; }"
        "QWorkspace { background: #0f0f1a; }"
        ;

    app.setStyleSheet(styleSheet);

    // Create and show splash screen
    QPixmap splashPixmap(":/images/application.png");
    QSplashScreen splash(splashPixmap);
    
    if (!splashPixmap.isNull()) {
        splash.show();
        splash.showMessage("MaxRegner UI - Loading...", Qt::AlignBottom | Qt::AlignCenter, Qt::white);
        app.processEvents();
        QTimer::singleShot(2000, &splash, SLOT(close()));
    }

    // Create and show main window
    MaxRegnerMainWindow mainWindow;
    
    // Set window state
    mainWindow.showMaximized();

    return app.exec();
}
