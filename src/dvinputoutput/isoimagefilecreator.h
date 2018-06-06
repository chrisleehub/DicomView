#ifndef DVIEWISOIMAGEFILECREATOR_H
#define DVIEWISOIMAGEFILECREATOR_H

#include <QString>
#include <QObject>

class QProcess;

namespace dview {

 
                                                                
   
class IsoImageFileCreator : public QObject {
Q_OBJECT
public:
    enum ImageFileCreationError { InputPathNotFound, OutputPathNotFound, OutputDirPathAccessDenied, OutputFilePathAccessDenied, InternalError };

    IsoImageFileCreator();
    IsoImageFileCreator(const QString &inputPath, const QString &outputIsoImageFilePath);
    ~IsoImageFileCreator();

    
    QString getIsoImageLabel() const;
    void setIsoImageLabel(const QString &isoImageLabel);

    
    QString getInputPath() const;
    void setInputPath(const QString &inputPath);

    
    QString getOutputIsoImageFilePath() const;
    void setOutputIsoImageFilePath(const QString &outputIsoImageFilePath);

    
    QString getLastErrorDescription() const;

    
    ImageFileCreationError getLastError() const;

    
    
    
    
    
    void startCreateIsoImageFile();

signals:
    
    
    void finishedCreateIsoImageFile(bool result);

private slots:
    
    void finishCreationProcess(int exitCode);

private:
    
    QString m_isoImageLabel;

    
    QString m_inputPath;

    
    QString m_outputIsoImageFilePath;

    
    QString m_lastErrorDescription;

    
    ImageFileCreationError m_lastError;

    
    QProcess *m_process;
};

}

#endif
