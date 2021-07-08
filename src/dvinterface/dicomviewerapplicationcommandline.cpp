#include "dicomviewerapplicationcommandline.h"

#include "logging.h"
#include "dicomviewerapplication.h"

namespace dview {

namespace {

const QString StudyInstanceUidOption("studyinstanceuid");
const QString AccessionNumberOption("accessionnumber");

}

DicomViewerApplicationCommandLine::DicomViewerApplicationCommandLine(QObject *parent)
    : QObject(parent)
{
    m_parser.setSingleDashWordOptionMode(QCommandLineParser::ParseAsLongOptions);
    m_parser.setApplicationDescription(ApplicationNameString);

#ifndef DICOMVIEWER_LITE
    QCommandLineOption studyInstanceUidOption(StudyInstanceUidOption, tr("Retrieve the study with the given Study Instance UID from the query default PACS."),
                                              "studyInstanceUid");
    m_parser.addOption(studyInstanceUidOption);

    
    QCommandLineOption accessionNumberOption(AccessionNumberOption, tr("Retrieve the study with the given Accession Number from the query default PACS."),
                                             "accessionNumber");
    m_parser.addOption(accessionNumberOption);
#endif
}

const QCommandLineParser& DicomViewerApplicationCommandLine::getDicomViewerApplicationCommandLineParser() const
{
    return m_parser;
}

bool DicomViewerApplicationCommandLine::parse(QStringList arguments, QString &errorText)
{
    if (m_parser.parse(arguments))
    {
        return true;
    }
    else
    {
        errorText = m_parser.errorText();
        return false;
    }
}

bool DicomViewerApplicationCommandLine::parseAndRun(QStringList arguments, QString &errorText)
{
    if (m_parser.parse(arguments))
    {
        if (m_parser.isSet(StudyInstanceUidOption))
        {
            addOptionToListToProcess(qMakePair(RetrieveStudyByUid, m_parser.value(StudyInstanceUidOption)));
        }
        else if (m_parser.isSet(AccessionNumberOption))
        {
            addOptionToListToProcess(qMakePair(RetrieveStudyByAccessionNumber, m_parser.value(AccessionNumberOption)));
        }
        else 
        {
            addOptionToListToProcess(qMakePair(OpenBlankWindow, QString()));
        }

        emit newOptionsToRun();
        return true;
    }
    else
    {
        errorText = m_parser.errorText();
        return false;
    }
}

bool DicomViewerApplicationCommandLine::parseAndRun(const QString &arguments, QString &errorText)
{
    return parseAndRun(arguments.split(";"), errorText);
}

bool DicomViewerApplicationCommandLine::takeOptionToRun(QPair<DicomViewerApplicationCommandLine::DicomViewerCommandLineOption, QString> &optionAndValue)
{
    QMutexLocker locker(&m_mutexCommandLineOptionListToProcess);

    if (!m_commandLineOptionListToProcess.isEmpty())
    {
        optionAndValue = m_commandLineOptionListToProcess.takeFirst();
        return true;
    }
    else
    {
        return false;
    }
}

bool DicomViewerApplicationCommandLine::parseAndRun(const QString &arguments)
{
    QString errorText;

    if (parseAndRun(arguments, errorText))
    {
        return true;
    }
    else
    {
        ERROR_LOG("Invalid command line arguments: " + errorText);
        return false;
    }
}

void DicomViewerApplicationCommandLine::addOptionToListToProcess(QPair<DicomViewerCommandLineOption, QString> optionAndValue)
{
    QMutexLocker locker(&m_mutexCommandLineOptionListToProcess);
    m_commandLineOptionListToProcess.append(optionAndValue);
}

}
