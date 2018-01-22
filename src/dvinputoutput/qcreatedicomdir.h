#ifndef DVIEWQCREATEDICOMDIR_H
#define DVIEWQCREATEDICOMDIR_H

#include <QMenu>
#include <ui_qcreatedicomdirbase.h>
#include "createdicomdir.h"

class QProcess;
class QProgressDialog;

namespace dview {

class Study;
class Status;
class Image;
class IsoImageFileCreator;

class QCreateDicomdir : public QDialog, private Ui::QCreateDicomdirBase {
Q_OBJECT
public:
    QCreateDicomdir(QWidget *parent = 0);
    ~QCreateDicomdir() override;

    
    
    void addStudies(const QList<Study*> &studies);

    
    
    
    bool studyExistsInDICOMDIRList(QString studyUID);

public slots:
    
    void removeSelectedStudy();

    
    void resetDICOMDIRList();

    
    void examineDicomdirPath();

    
    void createDicomdir();

protected:
    
    void changeEvent(QEvent *event) override;
    
    
    void closeEvent(QCloseEvent *ce) override;

private:
    
    void initializeControls();

    
    void createConnections();

    
    void createContextMenu();

    
    void showDICOMDIRSize();

    
    
    
    bool enoughFreeSpace(QString path);

    
    
    void showDatabaseErrorMessage(const Status &state);

    
    
    
    Status startCreateDicomdir(QString dicomdirPath);

    
    Status createDicomdirOnCdOrDvd();

    
    void createDicomdirOnHardDiskOrFlashMemories();

    
    bool dicomdirPathIsEmpty(QString dicomdirPath);

    
    
    bool dicomdirPathIsADicomdir(QString dicomdirPath);

    
    
    void burnDicomdir();

    
    
    
    void showProcessErrorMessage(const QProcess &process, QString name);

    
    void clearQCreateDicomdirScreen();

    
    void createActions();

    
    void updateAvailableSpaceToRecord();

    
    void clearTemporaryDICOMDIRPath();

private slots:
    
    void deviceChanged(int value);

    
    void openBurningApplication(bool createIsoResult);

    
    
    void copyContentFolderToDICOMDIRCheckBoxsStateChanged();

    
    void m_anonymizeDICOMDIRCheckBoxToggled(bool checked);

private:
    
    static const int CDRomSizeMb;
    static const int DVDRomSizeMb;

    static const quint64 CDRomSizeBytes;
    static const quint64 DVDRomSizeBytes;

    
    static const int DicomHeaderSizeBytes;

    
    quint64 m_dicomdirSizeBytes;

    
    quint64 m_availableSpaceToRecordInBytes;

    
    QMenu m_contextMenu;

    
    QActionGroup *m_devicesActionGroup;

    
    QAction *m_cdromAction;
    QAction *m_dvdromAction;
    QAction *m_hardDiskAction;
    QAction *m_pendriveAction;

    
    QString m_lastDicomdirDirectory;

    
    QProgressDialog *m_progressBar;

    
    QTimer *m_timer;

    
    IsoImageFileCreator *m_isoImageFileCreator;

    
    CreateDicomdir::recordDeviceDicomDir m_currentDevice;

    
    bool m_folderToCopyToDICOMDIRSizeAddedToDICOMDIRSize;

    
    
    bool checkDICOMDIRBurningApplicationConfiguration();

    
    
    
    
    quint64 getStudySizeInBytes(bool transferSyntaxInLittleEndian, QString studyInstanceUID);

    
    quint64 getImageSizeInBytesInLittleEndianTransferSyntax(Image *image);

    
    QString getTemporaryDICOMDIRPath();

    
    quint64 getFolderToCopyToDICOMDIRSizeInBytes();

    
    
    bool haveToCopyFolderContentToDICOMDIR();

    
    
    
    void updateDICOMDIRSizeWithFolderToCopyToDICOMDIRSize();
};

}

#endif
