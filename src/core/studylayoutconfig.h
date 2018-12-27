#ifndef DVIEWSTUDYLAYOUTCONFIG_H
#define DVIEWSTUDYLAYOUTCONFIG_H

#include <QList>
#include <QString>

namespace dview {

class StudyLayoutConfig {
public:
    enum UnfoldType { UnfoldImages, UnfoldSeries, DefaultUnfoldType = UnfoldSeries };
    enum UnfoldDirectionType { LeftToRightFirst, TopToBottomFirst, DefaultUnfoldDirection = LeftToRightFirst };
    enum ExclusionCriteriaType { Survey, Localizer, CTAttenuationCorrection };
    
    StudyLayoutConfig();
    
    StudyLayoutConfig(const QString &modality, UnfoldType unfoldType = DefaultUnfoldType, UnfoldDirectionType unfoldDirection = DefaultUnfoldDirection);
    ~StudyLayoutConfig();

    void setUnfoldType(UnfoldType unfoldType);
    UnfoldType getUnfoldType() const;

    void setUnfoldDirection(UnfoldDirectionType direction);
    UnfoldDirectionType getUnfoldDirection() const;

    void addExclusionCriteria(ExclusionCriteriaType criteria);
    QList<ExclusionCriteriaType> getExclusionCriteria() const;

    void setModality(const QString &modality);
    QString getModality() const;

    void setMaximumNumberOfViewers(int maximum);
    int getMaximumNumberOfViewers() const;

    bool operator ==(const StudyLayoutConfig &config) const;

private:
    
    int m_maxNumberOfViewers;

    
    UnfoldType m_unfoldType;

    
    UnfoldDirectionType m_unfoldDirection;

    
    QList<ExclusionCriteriaType> m_exclusionCriteria;

    
    QString m_modality;
};

} 

#endif
