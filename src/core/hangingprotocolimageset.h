#ifndef DVIEWHANGINGPROTOCOLIMAGESET_H
#define DVIEWHANGINGPROTOCOLIMAGESET_H

#include "hangingprotocolimagesetrestrictionexpression.h"

#include <QVector>

namespace dview {

class Series;
class Study;
class HangingProtocol;

class HangingProtocolImageSet {

public:
    
    enum class Type { Series, Image, Fusion };

    HangingProtocolImageSet();
    ~HangingProtocolImageSet();

    
    void setIdentifier(int identifier);

    
    int getIdentifier() const;

    
    void setHangingProtocol(HangingProtocol *hangingProtocol);

    
    HangingProtocol* getHangingProtocol() const;

    
    const QVector<HangingProtocolImageSetRestrictionExpression>& getRestrictionExpressions() const;
    
    void setRestrictionExpressions(const QVector<HangingProtocolImageSetRestrictionExpression> &restrictionExpressions);
    
    void addRestrictionExpression(const HangingProtocolImageSetRestrictionExpression &restrictionExpression);
    
    int getNumberOfRestrictionExpressions() const;

    
    void setType(Type type);
    
    Type getType() const;

    
    void setImageToDisplay(int imageNumber);

    
    int getImageToDisplay() const;

    
    void addSeriesToDisplay(Series *series);
    
    void clearSeriesToDisplay();
    
    const QVector<Series*>& getSeriesToDisplay() const;
    
    int getNumberOfSeriesToDisplay() const;

    
    void show();

    
    void setDownloaded(bool option);

    
    bool isDownloaded();

    
    void setPreviousStudyToDisplay(Study *study);

    
    Study* getPreviousStudyToDisplay();

    
    int getAbstractPriorValue() const;
    
    void setAbstractPriorValue(int value);

    
    int getImageNumberInStudyModality();

    
    void setImageNumberInStudyModality(int imageNumberInStudyModality);

    
    bool isFilled() const;

private:
    
    QVector<HangingProtocolImageSetRestrictionExpression> m_restrictionExpressions;

    
    int m_identifier;

    
    HangingProtocol *m_hangingProtocol;

    
    Type m_type;

    
    QVector<Series*> m_seriesToDisplay;

    
    
    int m_imageToDisplay;

    
    
    int m_imageNumberInStudyModality;

    
    bool m_downloaded;

    
    Study *m_previousStudyToDisplay;

    
    
    
    int m_abstractPriorValue;

};

}

#endif
