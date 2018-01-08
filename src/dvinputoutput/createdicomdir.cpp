#include "createdicomdir.h"

#include <QString>
#include <QDir>

#include <osconfig.h>
#include <dctk.h>

#include <dcddirif.h>

#include <ofstd.h>

#include <ofcond.h>

#include "status.h"
#include "logging.h"

#if defined (HAVE_WINDOWS_H) || defined(HAVE_FNMATCH_H)
#define PATTERN_MATCHING_AVAILABLE
#endif

namespace dview {

CreateDicomdir::CreateDicomdir()
{
    
    m_optProfile = DicomDirInterface::AP_GeneralPurpose;
    
    
    
    
    

    m_ddir.enableMapFilenamesMode(OFTrue);
}

CreateDicomdir::~CreateDicomdir()
{
}

void CreateDicomdir::setDevice(recordDeviceDicomDir deviceToCreateDicomdir)
{
    
    switch (deviceToCreateDicomdir)
    {
        case recordDeviceDicomDir(HardDisk):
            m_optProfile = DicomDirInterface::AP_GeneralPurpose;
            break;
        case recordDeviceDicomDir(CdRom):
            m_optProfile = DicomDirInterface::AP_GeneralPurpose;
            break;
        case recordDeviceDicomDir(DvdRom):
            m_optProfile = DicomDirInterface::AP_GeneralPurposeDVDJPEG;
            break;
        case recordDeviceDicomDir(UsbPen):
            m_optProfile = DicomDirInterface::AP_GeneralPurpose;
            break;
        default:
            m_optProfile = DicomDirInterface::AP_GeneralPurpose;
            break;
    }
}

void CreateDicomdir::setStrictMode(bool enabled)
{
    if (enabled)
    {
        
        m_ddir.enableInventMode(OFFalse);
        
        m_ddir.disableEncodingCheck(OFFalse);
        
        m_ddir.disableResolutionCheck(OFFalse);
        
        m_ddir.enableInventPatientIDMode(OFFalse);

        INFO_LOG("Es creara el DICOMDIR en mode estricte de compliment del DICOM");
    }
    else
    {
        

        
        m_ddir.enableInventMode(OFTrue);
        
        m_ddir.disableEncodingCheck(OFTrue);
        
        m_ddir.disableResolutionCheck(OFTrue);
        
        m_ddir.enableInventPatientIDMode(OFTrue);

        INFO_LOG("Es creara el DICOMDIR en mode permisiu en el compliment del DICOM");
    }
}

void CreateDicomdir::setCheckTransferSyntax(bool checkTransferSyntax)
{
    
    
    m_ddir.disableTransferSyntaxCheck(checkTransferSyntax);
}

Status CreateDicomdir::create(QString dicomdirPath)
{
    
    QString outputDirectory = dicomdirPath + "/DICOMDIR";
    
    OFList<OFString> fileNames;
    const char *opt_pattern = NULL;
    const char *opt_fileset = DEFAULT_FILESETID;
    const char *opt_descriptor = NULL;
    const char *opt_charset = DEFAULT_DESCRIPTOR_CHARSET;
    OFCondition result;
    E_EncodingType opt_enctype = EET_ExplicitLength;
    E_GrpLenEncoding opt_glenc = EGL_withoutGL;

    Status state;

    
    
    OFStandard::searchDirectoryRecursively("", fileNames, opt_pattern, qPrintable(QDir::toNativeSeparators(dicomdirPath)));

    
    if (fileNames.empty())
    {
        ERROR_LOG(QString("El directori destí del DICOMDIR [%1] està buit o no hi tenim accés per llistar-ne el contingut. No podem crear l'arxiu de DICOMDIR.")
            .arg(dicomdirPath));
        state.setStatus("DICOMDIR file destination directory is either empty or not readable.", false, 1301);
        return state;
    }

    
    result = m_ddir.createNewDicomDir(m_optProfile, qPrintable(QDir::toNativeSeparators(outputDirectory)), opt_fileset);

    if (!result.good())
    {
        ERROR_LOG("Error al crear el DICOMDIR. ERROR : " + QString(result.text()));
        state.setStatus(result);
        return state;
    }

    
    result = m_ddir.setFilesetDescriptor(opt_descriptor, opt_charset);
    if (result.good())
    {
        OFListIterator(OFString) iter = fileNames.begin();
        OFListIterator(OFString) last = fileNames.end();

        
        while ((iter != last) && result.good())
        {
            
            result = m_ddir.addDicomFile(qPrintable(QString((*iter).c_str()).toUpper()), qPrintable(QDir::toNativeSeparators(dicomdirPath)));
            if (result.good())
            {
                iter++;
            }
        }

        if (!result.good())
        {
            ERROR_LOG("Error al convertir a DICOMDIR el fitxer : " + dicomdirPath + "/" + (*iter).c_str() + result.text());
            result = EC_IllegalCall;
        }
        else
        {
            
            result = m_ddir.writeDicomDir(opt_enctype, opt_glenc);
        }
    }

    return state.setStatus(result);
}

}
