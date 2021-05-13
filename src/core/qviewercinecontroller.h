#ifndef DVIEWQVIEWERCINECONTROLLER_H
#define DVIEWQVIEWERCINECONTROLLER_H

#include <QObject>

class QAction;
class QBasicTimer;

namespace dview {

class QViewer;
class Q2DViewer;
class Volume;

 
                                                                   
   
class QViewerCINEController : public QObject {
Q_OBJECT
public:
    QViewerCINEController(QObject *parent = 0);

    ~QViewerCINEController();

    
    
    void setInputViewer(QViewer *viewer);

    enum CINEDimensionType { SpatialDimension, TemporalDimension };
    void setCINEDimension(int dimension);

    QAction* getPlayAction() const;
    QAction* getLoopAction() const;
    QAction* getBoomerangAction() const;

signals:
    void playing();
    void paused();
    void velocityChanged(int velocity);

public slots:
    
    void play();

    
    void pause();

    
    void setVelocity(int imagesPerSecond);

    
    
    void enableLoop(bool enable);

    
    
    void enableBoomerang(bool enable);

    
    void setPlayInterval(int firstImage, int lastImage);

    
    
    void resetCINEInformation(Volume *input);

    
    void updateSliceRange();

protected:
    void timerEvent(QTimerEvent *event);

private:
    
    
    void handleCINETimerEvent();

private:
    
    int m_firstSliceInterval;
    int m_lastSliceInterval;

    
    int m_nextStep;

    
    int m_velocity;

    QBasicTimer *m_timer;

    Q2DViewer *m_2DViewer;

    
    bool m_playing;

    
    int m_cineDimension;

    
    bool m_loopEnabled;
    bool m_boomerangEnabled;

    QAction *m_playAction;
    QAction *m_loopAction;
    QAction *m_boomerangAction;

};

}

#endif
