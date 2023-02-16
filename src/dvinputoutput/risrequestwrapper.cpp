#include "risrequestwrapper.h"
#include "logging.h"
#include "inputoutputsettings.h"
#include "dicomviewerapplication.h"

#include <QTcpSocket>
#include <QProcess>
#include <QCoreApplication>

namespace dview {

void RISRequestWrapper::sendRequestToLocalDicomViewer(QString accessionNumber)
{
    Settings settings;
    QTcpSocket tcpSocket;
    
    QString locaHostAddress = "127.0.0.1";
    
    int DicomViewerRisPort = settings.getValue(InputOutputSettings::RISRequestsPort).toInt();

    INFO_LOG(QString("RISRequestWrapper::Demanare a DicomViewer local pel port %1 la descarrega de l'estudi amb accession number %2")
                .arg(QString().setNum(DicomViewerRisPort), accessionNumber));

    
    tcpSocket.connectToHost(locaHostAddress, DicomViewerRisPort);
    
    if (!tcpSocket.waitForConnected())
    {
        errorConnecting(DicomViewerRisPort, tcpSocket.errorString());
        return;
    }

    
    tcpSocket.write(getXmlPier(accessionNumber).toLocal8Bit());
    if (!tcpSocket.waitForBytesWritten())
    {
        INFO_LOG("RISRequestWrapper::No s'ha pogut enviar la petició a DicomViewer");

        if (tcpSocket.error() != QAbstractSocket::UnknownSocketError)
        {
            errorWriting(tcpSocket.errorString());
        }
    }
    else
    {
        INFO_LOG("RISRequestWrapper::S'ha enviat la petició correctament al DicomViewer");
    }

    tcpSocket.flush();

    
    tcpSocket.disconnectFromHost();
    if (tcpSocket.state() != QAbstractSocket::UnconnectedState && !tcpSocket.waitForDisconnected())
    {
        INFO_LOG("RISRequestWrapper::No he pogut desconnectar de DicomViewer");
    }
    else
    {
        INFO_LOG("RISRequestWrapper::He desconnectat de DicomViewer");
    }

    if (tcpSocket.error() != QAbstractSocket::UnknownSocketError)
    {
        errorClosing(tcpSocket.errorString());
    }
}

QString RISRequestWrapper::getXmlPier(QString accessionNumber)
{
    QString xml = "<?xml version='1.0' encoding='UTF-8'?><Msg Name='OpenStudies'><Param Name='AccessionNumber'>" + accessionNumber + "</Param></Msg>";
    return xml;
}

void RISRequestWrapper::errorConnecting(int DicomViewerRisPort, QString errorDescription)
{
    QString messageError = QString("Unable to connect with %3 on port %1, be sure %3 is running. Error description: %2.")
                .arg(QString().setNum(DicomViewerRisPort), errorDescription, ApplicationNameString) + "\n";

    ERROR_LOG(QString("RISRequestWrapper::No s'ha pogut connectar amb DicomViewer pel port %1, descripcio error: %2")
                 .arg(QString().setNum(DicomViewerRisPort), errorDescription));
}

void RISRequestWrapper::errorWriting(QString errorDescription)
{
    QString messageError = QString("Error cannot send the request to %2. Error description:  %1.").arg(errorDescription).arg(ApplicationNameString) + "\n";

    ERROR_LOG("RISRequestWrapper::No s'ha pogut enviar la peticio al DicomViewer, descripcio error: " + errorDescription);
}

void RISRequestWrapper::errorClosing(QString errorDescription)
{
    QString messageError = QString("Error while disconnecting from host. Error description:  %1.").arg(errorDescription) + "\n";

    ERROR_LOG("RISRequestWrapper::S'ha produit un error desconnectant del host, descripcio del error: " + errorDescription);
}
}
