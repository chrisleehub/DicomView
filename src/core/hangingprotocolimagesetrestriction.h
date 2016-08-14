#ifndef DVIEW_HANGINGPROTOCOLIMAGESETRESTRICTION_H
#define DVIEW_HANGINGPROTOCOLIMAGESETRESTRICTION_H

#include <QString>

namespace dview {

class Image;
class Series;

 
                                                                                                                                                   
  
                                                                                       
  
class HangingProtocolImageSetRestriction
{
public:
    HangingProtocolImageSetRestriction();
    HangingProtocolImageSetRestriction(int identifier, const QString &selectorAttribute, const QString &selectorValue, int selectorValueNumber);
    ~HangingProtocolImageSetRestriction();

    int getIdentifier() const;
    void setIdentifier(int identifier);

    const QString& getSelectorAttribute() const;
    void setSelectorAttribute(const QString &selectorAttribute);

    const QString& getSelectorValue() const;
    void setSelectorValue(const QString &selectorValue);

    int getSelectorValueNumber() const;
    void setSelectorValueNumber(int selectorValueNumber);

    
    bool test(const Series *series) const;
    
    bool test(Image *image) const;

    
    bool operator==(const HangingProtocolImageSetRestriction &that) const;

private:
    
    
    enum class TestResult { Pass, Fail, Undecided };
    
    TestResult testSeries(const Series *series) const;
    
    TestResult testImage(Image *image) const;
    
    
    TestResult testCustomAttribute(Image *image) const;

private:
    
    int m_identifier;
    
    
    QString m_selectorAttribute;
    
    
    QString m_selectorValue;
    
    
    int m_selectorValueNumber;

};

} 

#endif 
