#include "qlogviewer.h"

#include "coresettings.h"
#include "logging.h"
#include "dicomviewerapplication.h"


#include <QFile>
#include <QTextStream>
#include <QDir>
#include <QTextCodec>
#include <QFileDialog>

namespace dview {

QLogViewer::QLogViewer(QWidget *parent)
 : QDialog(parent)
{
    setupUi(this);
    readSettings();
    createConnections();
}

QLogViewer::~QLogViewer()
{
    writeSettings();
}

void QLogViewer::updateData()
{
    
    QFile logFile(dview::UserLogsFile);
    if (!logFile.open(QFile::ReadOnly | QFile::Text))
    {
        ERROR_LOG("No s'ha pogut obrir l'arxiu de logs");
        m_logBrowser->setPlainText(tr("ERROR: No Log file found at this path: %1\nEnvironment variable (logFilePath): %2").arg(dview::UserLogsFile).arg(
                                   QString::fromLocal8Bit(qgetenv("logFilePath"))));
    }
    else
    {
        INFO_LOG("S'ha obert amb èxit l'arxiu de logs [" + dview::getLogFilePath() + "]");
        m_logBrowser->setPlainText(logFile.readAll());
        m_logBrowser->moveCursor(QTextCursor::End);
    }
}

void QLogViewer::createConnections()
{
    connect(m_closeButton, SIGNAL(clicked()), this, SLOT(close()));
    connect(m_saveButton, SIGNAL(clicked()), this, SLOT(saveLogFileAs()));
}

void QLogViewer::saveLogFileAs()
{
    QString fileName = QFileDialog::getSaveFileName(this, tr("Save As..."), QString(), tr("Log Files (*.log)"));

    if (fileName.isEmpty())
    {
        return;
    }

    QFile file(fileName);
    if (!file.open(QFile::WriteOnly))
    {
        return;
    }

    QTextStream logStream(&file);
    logStream << m_logBrowser->document()->toPlainText();
}

void QLogViewer::writeSettings()
{
    Settings settings;
    settings.saveGeometry(CoreSettings::LogViewerGeometry, this);
}

void QLogViewer::readSettings()
{
    Settings settings;
    settings.restoreGeometry(CoreSettings::LogViewerGeometry, this);
}

}
