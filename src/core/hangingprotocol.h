#ifndef DVIEWHANGINGPROTOCOL_H
#define DVIEWHANGINGPROTOCOL_H

#include <QMap>
#include <QRegExp>

namespace dview {

class HangingProtocolLayout;
class HangingProtocolMask;
class HangingProtocolImageSet;
class HangingProtocolDisplaySet;

class HangingProtocol {

public:
    HangingProtocol();

    
    HangingProtocol(const HangingProtocol &hangingProtocol);

    ~HangingProtocol();

    
    void setName(const QString &name);

    
    enum HangingProtocolLevel { Manufacturer, Site, UserGroup, SingleUser };

    
    HangingProtocolLayout* getHangingProtocolLayout() const;

    
    HangingProtocolMask* getHangingProtocolMask() const;

    
    void setNumberOfScreens(int screens);

    
    void setProtocolsList(const QStringList &protocols);

    
    void setDisplayEnvironmentSpatialPositionList(const QStringList &positions);

    
    void addImageSet(HangingProtocolImageSet *imageSet);

    
    void addDisplaySet(HangingProtocolDisplaySet *displaySet);

    
    QString getName() const;

    
    int getNumberOfImageSets() const;

    
    int getNumberOfDisplaySets() const;

    
    QList<HangingProtocolImageSet*> getImageSets() const;

    
    QList<HangingProtocolDisplaySet*> getDisplaySets() const;

    
    HangingProtocolImageSet* getImageSet(int identifier) const;

    
    HangingProtocolDisplaySet* getDisplaySet(int identifier) const;

    
    void setInstitutionsRegularExpression(const QRegExp &institutionRegularExpression);
    QRegExp getInstitutionsRegularExpression() const;

    
    void show() const;

    
    void setIdentifier(int id);

    
    int getIdentifier() const;

    
    bool isBetterThan(const HangingProtocol *hangingToCompare) const;

    
    bool isStrict() const;

    
    void setStrictness(bool strictness);

    
    bool getAllDifferent() const;

    
    void setAllDifferent(bool allDifferent);

    
    void setIconType(const QString &iconType);

    
    QString getIconType() const;

    
    void setNumberOfPriors(int numberOfPriors);

    
    int getNumberOfPriors() const;

    
    void setPriority(double priority);

    
    double getPriority() const;

    
    bool compareTo(const HangingProtocol &hangingProtocol) const;

    
    int countFilledImageSets() const;
    
    int countFilledImageSetsWithPriors() const;

    
    int countFilledDisplaySets() const;
private:
    
    HangingProtocol& operator=(const HangingProtocol&);

private:
    
    int m_identifier;

    
    QString m_name;

    
    HangingProtocolLayout *m_layout;

    
    HangingProtocolMask *m_mask;

    QRegExp m_institutionsRegularExpression;

    
    QMap<int, HangingProtocolImageSet*> m_imageSets;

    
    QMap<int, HangingProtocolDisplaySet*> m_displaySets;

    
    bool m_strictness;

    
    bool m_allDifferent;

    
    QString m_iconType;

    
    int m_numberOfPriors;

    
    double m_priority;
};

}

#endif
