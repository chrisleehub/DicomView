#ifndef DVIEWHANGINGPROTOCOLMANAGER_H
#define DVIEWHANGINGPROTOCOLMANAGER_H

#include <QObject>
#include <QList>
#include <QMultiHash>
#include <QPointer>
#include <QProgressDialog>

namespace dview {

class ViewersLayout;
class HangingProtocol;
class HangingProtocolImageSet;
class HangingProtocolDisplaySet;
class Patient;
class Series;
class Study;
class Image;
class Q2DViewerWidget;
class Q2DViewer;
class RelatedStudiesManager;

 
                                                                                
                                                                                                                      
   
class HangingProtocolManager : public QObject {
Q_OBJECT
public:
    HangingProtocolManager(QObject *parent = 0);
    ~HangingProtocolManager();

    
    QList<HangingProtocol*> searchHangingProtocols(Study *study);
    QList<HangingProtocol*> searchHangingProtocols(Study *study, const QList<Study*> &previousStudies);

    
    void applyHangingProtocol(HangingProtocol *hangingProtocol, ViewersLayout *layout, Patient *patient);
    void applyHangingProtocol(HangingProtocol *hangingProtocol, ViewersLayout *layout, Patient *patient, const QRectF &geometry);

    
    HangingProtocol* setBestHangingProtocol(Patient *patient, const QList<HangingProtocol*> &hangingProtocolList, ViewersLayout *layout, const QRectF &geometry);

    
    void cancelAllHangingProtocolsDownloading();
    void cancelHangingProtocolDownloading(HangingProtocol *hangingProtocol);

protected:

    
    virtual void copyHangingProtocolRepository();

protected:
    
    QList<HangingProtocol*> m_availableHangingProtocols;

private slots:
    
    void previousStudyDownloaded(Study *study);

    
    void errorDownloadingPreviousStudies(const QString &studyUID);

private:
    
    bool isModalityCompatible(HangingProtocol *protocol, Study *study);

    
    bool isModalityCompatible(HangingProtocol *protocol, const QString &modality);

    
    bool isInstitutionCompatible(HangingProtocol *protocol, Study *study);

    
    bool isValidInstitution(HangingProtocol *protocol, const QString &institutionName);

    
    void setInputToViewer(Q2DViewerWidget *viewerWidget, HangingProtocolDisplaySet *displaySet);

private:
    
    
    struct StructPreviousStudyDownloading
    {
        
        QPointer<Q2DViewerWidget> widgetToDisplay;
        
        HangingProtocolDisplaySet *displaySet;
    };

    QHash<HangingProtocol*, QMultiHash<QString, StructPreviousStudyDownloading*>*> *m_hangingProtocolsDownloading;

    
    RelatedStudiesManager *m_relatedStudiesManager;
};

}

#endif
