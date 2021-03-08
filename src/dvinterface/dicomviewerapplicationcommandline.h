#ifndef DVIEWDICOMVIEWERAPPLICATIONCOMMANDLINE_H
#define DVIEWDICOMVIEWERAPPLICATIONCOMMANDLINE_H

#include <QObject>

#include <QCommandLineParser>
#include <QMutex>

class QStringList;

namespace dview {

class ApplicationCommandLineOptions;

 
                                                                                                                       
  
                                
  
                                                                                                                                            
                                                                                                                                          
                                                                           
  
class DicomViewerApplicationCommandLine : public QObject {

    Q_OBJECT

public:
    
    enum DicomViewerCommandLineOption { OpenBlankWindow, RetrieveStudyByUid, RetrieveStudyByAccessionNumber };

    
    DicomViewerApplicationCommandLine(QObject *parent = 0);

    
    const QCommandLineParser& getDicomViewerApplicationCommandLineParser() const;

    
    
    bool parse(QStringList arguments, QString &errorText);

    
    
    
    bool parseAndRun(QStringList arguments, QString &errorText);

    
    
    
    bool parseAndRun(const QString &arguments, QString &errorText);

    
    bool takeOptionToRun(QPair<DicomViewerCommandLineOption, QString> &optionAndValue);

public slots:
    
    
    bool parseAndRun(const QString &arguments);

signals:
    
    void newOptionsToRun();

private:
    
    void addOptionToListToProcess(QPair<DicomViewerCommandLineOption, QString> optionAndValue);

private:
    
    QCommandLineParser m_parser;

    
    QList<QPair<DicomViewerCommandLineOption, QString> > m_commandLineOptionListToProcess;

    
    QMutex m_mutexCommandLineOptionListToProcess;

};

}

#endif
