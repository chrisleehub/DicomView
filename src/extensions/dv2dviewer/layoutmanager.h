#ifndef DVIEWLAYOUTMANAGER_H
#define DVIEWLAYOUTMANAGER_H

#include <QObject>
#include <QRectF>
#include <QSet>

namespace dview {

class AnatomicalPlane;
class Patient;
class Study;
class ViewersLayout;
class HangingProtocolManager;
class StudyLayoutConfig;
class HangingProtocol;
class Volume;

 
                                                                                                    
  
class LayoutManager : public QObject {
Q_OBJECT
public:
    LayoutManager(Patient *patient, ViewersLayout *layout, QObject *parent = 0);
    ~LayoutManager();

    
    void initialize();

    
    void cancelOngoingOperations();

    
    
    
    void setGrid(int rows, int columns);

public slots:

    
    void applyNextHangingProtocol();

    
    void applyPreviousHangingProtocol();

    
    
    void setWorkingStudies(const QString &currentStudyUID, const QString &priorStudyUID);

    
    
    
    void setCurrentHangingProtocol(int hangingProtocolNumber);
    void setPriorHangingProtocol(int hangingProtocolNumber);
    void setCombinedHangingProtocol(int hangingProtocolNumber);

    
    void setFusionLayout2x1First(const QList<Volume*> &volumes, const AnatomicalPlane &anatomicalPlane);
    
    void setFusionLayout2x1Second(const QList<Volume*> &volumes, const AnatomicalPlane &anatomicalPlane);
    
    void setFusionLayout3x1(const QList<Volume*> &volumes, const AnatomicalPlane &anatomicalPlane);
    
    void setFusionLayout2x3First(const QList<Volume*> &volumes);
    
    void setFusionLayout2x3Second(const QList<Volume*> &volumes);
    
    void setFusionLayout3x3(const QList<Volume*> &volumes);
    
    void setFusionLayoutMprRight(const QList<Volume*> &volumes);

signals:
    
    void hangingProtocolCandidatesFound(const QList<HangingProtocol*> &combined, const QList<HangingProtocol*> &current, const QList<HangingProtocol*> &prior);

    
    void activeCombinedHangingProtocolChanged(HangingProtocol*);
    
    void activeCurrentHangingProtocolChanged(HangingProtocol*);
    
    void activePriorHangingProtocolChanged(HangingProtocol*);

private:
    
    bool hasStudyAnyModalityWithHangingProtocolPriority(Study *study);

    
    void applyProperLayoutChoice(bool changeCurrentStudyLayout, bool changePriorStudyLayout, bool comparativeModeToggled);
    HangingProtocol *applyProperLayoutChoice(Study *study, const QList<HangingProtocol*> &hangingProtocols, const QRectF &studyLayoutGeometry);
    
    

    
    
    HangingProtocol* applyBestHangingProtocol(const QList<HangingProtocol *> hangingProtocols, const QRectF &geometry);

    

    
    QList<StudyLayoutConfig> getLayoutCandidates(Study *study);

    
    void applyLayoutCandidates(const QList<StudyLayoutConfig> &candidates, Study *study, const QRectF &geometry);
    void applyLayoutCandidates(const QList<StudyLayoutConfig> &candidates, Study *study, const QRectF &geometry, int rows, int columns);

    
    StudyLayoutConfig getBestLayoutCandidate(const QList<StudyLayoutConfig> &candidates, Study *study);

    
    
    
    
    
    StudyLayoutConfig getMergedStudyLayoutConfig(const QList<StudyLayoutConfig> &configurations);

    
    HangingProtocol* setHangingProtocol(int hangingProtocolNumber, const QList<HangingProtocol*> &hangingProtocols, const QRectF &geometry);

    
    
    
    
    void getHangingProtocolAppliedCandidatesAndSetterForSelectedViewer(HangingProtocol* &hangingProtocolApplied,
                                                                       QList<HangingProtocol*> &hangingProtocolCandidates,
                                                                       void (LayoutManager::* &setHangingProtocol)(int)) const;

    
    void setCombinedHangingProtocolApplied(HangingProtocol *activeCombinedHangingProtocolChanged);
    
    void setCurrentHangingProtocolApplied(HangingProtocol *activeCurrentHangingProtocolChanged);
    
    void setPriorHangingProtocolApplied(HangingProtocol *activePriorHangingProtocolChanged);

    
    
    
    QRectF prepareToChangeLayoutOfStudy(Study *study);

private:
    
    Patient *m_patient;

    
    Study *m_currentStudy;
    Study *m_priorStudy;

    
    ViewersLayout *m_layout;

    
    HangingProtocolManager *m_hangingProtocolManager;

    
    QList<HangingProtocol*> m_currentStudyHangingProtocolCandidates;
    QList<HangingProtocol*> m_priorStudyHangingProtocolCandidates;
    QList<HangingProtocol*> m_combinedHangingProtocolCandidates;

    
    HangingProtocol *m_currentHangingProtocolApplied;
    
    HangingProtocol *m_priorHangingProtocolApplied;
    
    HangingProtocol *m_combinedHangingProtocolApplied;

    
    QRectF m_currentStudyGeometry;
    
    QRectF m_priorStudyGeometry;

};

} 

#endif
