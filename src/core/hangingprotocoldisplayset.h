#ifndef DVIEWHANGINGPROTOCOLDISPLAYSET_H
#define DVIEWHANGINGPROTOCOLDISPLAYSET_H

#include "patientorientation.h"

class QRectF;

namespace dview {

class HangingProtocol;
class HangingProtocolImageSet;

class HangingProtocolDisplaySet {

public:
    HangingProtocolDisplaySet();

    ~HangingProtocolDisplaySet();

    
    void setIdentifier(int identifier);

    
    void setDescription(QString description);

    
    void setImageSet(HangingProtocolImageSet *imageSet);

    
    HangingProtocolImageSet* getImageSet() const;

    
    void setHangingProtocol(HangingProtocol *hangingProtocol);

    
    HangingProtocol* getHangingProtocol() const;

    
    void setPosition(QString position);

    
    void setPatientOrientation(const PatientOrientation &orientation);

    
    void setReconstruction(QString reconstruction);

    
    void setPhase(int phase);

    
    int getIdentifier() const;

    
    QString getDescription() const;

    
    QString getPosition() const;

    
    QRectF getGeometry() const;

    
    PatientOrientation getPatientOrientation() const;

    
    QString getReconstruction() const;

    
    int getPhase() const;

    
    void show();

    
    void setSlice(int sliceNumber);

    
    int getSlice();

    
    void setSliceModifiedForVolumes(int sliceNumber);

    
    int getSliceModifiedForVolumes();

    
    void setIconType(QString iconType);

    
    QString getIconType() const;

    
    void setAlignment(QString alignment);

    
    QString getAlignment() const;

    
    void setToolActivation(QString toolActive);

    
    QString getToolActivation();

    
    void setWindowWidth(double windowWidth);

    
    double getWindowWidth();

    
    void setWindowCenter(double windowCenter);

    
    double getWindowCenter();

private:
    
    int m_identifier;

    
    QString m_description;

    
    HangingProtocol *m_hangingProtocol;

    
    HangingProtocolImageSet *m_imageSet;

    
    QString m_position;

    
    PatientOrientation m_patientOrientation;

    
    QString m_reconstruction;

    
    int m_phase;

    
    int m_sliceNumber;

    
    int m_sliceModifiedForVolumes;

    
    QString m_iconType;

    
    QString m_alignment;

    
    QString m_activateTool;

    
    double m_windowWidth;

    
    double m_windowCenter;
};

}

#endif
