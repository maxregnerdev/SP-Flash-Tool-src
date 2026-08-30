#include "UI/ModernMainWindow.h"
#include "Core/FlashEngine.h"
#include "Utils/Logger.h"
#include "Utils/VersionInfo.h"
#include "Settings/AppSettings.h"
#include "Utils/SystemInfo.h"
#include <QApplication>
#include <QSplashScreen>
#include <QMessageBox>
#include <QDebug>
#include <QFile>
#include <QDir>

int main(int argc, char *argv[])
{
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QApplication::setAttribute(Qt::AA_UseHighDpiPixmaps);
    
    QApplication app(argc, argv);
    
    // Initialize logging
    Logger::initialize("MaxRegnerFlashTool");
    LOG_INFO("Application started");
    
    // Set application info
    app.setApplicationName("MaxRegner Flash Tool");
    app.setApplicationVersion(VersionInfo::getVersion());
    app.setOrganizationName("MaxRegner Dev");
    app.setOrganizationDomain("maxregner.dev");
    
    // Check system requirements
    if (!SystemInfo::checkRequirements()) {
        QMessageBox::critical(nullptr, "System Requirements", 
                            "Your system does not meet the minimum requirements.\n\n"
                            "Required: Qt 5.8+, 2GB RAM, 500MB disk space");
        return 1;
    }
    
    // Show splash screen
    QSplashScreen splash(QPixmap(":/images/splash.png"));
    splash.show();
    splash.showMessage("MaxRegner Flash Tool v" + VersionInfo::getVersion() + "\n"
                       "Loading...", Qt::AlignBottom, Qt::white);
    
    app.processEvents();
    
    try {
        // Initialize settings
        AppSettings::initialize();
        
        // Initialize flash engine
        FlashEngine::initialize();
        
        // Create and show main window
        ModernMainWindow window;
        window.show();
        
        splash.finish(&window);
        
        LOG_INFO("Main window shown");
        
        return app.exec();
    } catch (const std::exception& e) {
        LOG_ERROR("Fatal error: " + QString(e.what()));
        QMessageBox::critical(nullptr, "Fatal Error", 
                            "An unexpected error occurred:\n\n" + QString(e.what()));
        return 1;
    }
}
