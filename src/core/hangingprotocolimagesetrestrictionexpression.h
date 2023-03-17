#ifndef DVIEW_HANGINGPROTOCOLIMAGESETRESTRICTIONEXPRESSION_H
#define DVIEW_HANGINGPROTOCOLIMAGESETRESTRICTIONEXPRESSION_H

#include "hangingprotocolimagesetrestriction.h"

#include <QMap>
#include <QString>

namespace dview {

class Image;
class Series;

 
                                                                                                                                       
                                                                                                                                                              
  
class HangingProtocolImageSetRestrictionExpression
{
public:
    
    HangingProtocolImageSetRestrictionExpression();
    HangingProtocolImageSetRestrictionExpression(const QString &expression, const QMap<int, HangingProtocolImageSetRestriction> &restrictions);
    ~HangingProtocolImageSetRestrictionExpression();

    
    bool test(const Series *series) const;
    
    bool test(Image *image) const;

    
    bool operator==(const HangingProtocolImageSetRestrictionExpression &that) const;

private:
    
    void sanitize();
    
    void filterUsedRestrictions();
    
    void prepareForEvaluation();
    
    bool evaluate(const QList<bool> &results) const;

private:
    
    QString m_expression;
    
    QMap<int, HangingProtocolImageSetRestriction> m_restrictions;

};

} 

#endif 
