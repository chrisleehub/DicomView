#ifndef DVIEWSTUDYLAYOUTMAPPER_H
#define DVIEWSTUDYLAYOUTMAPPER_H

#include <QList>
#include <QPair>
#include <QRectF>

#include "studylayoutconfig.h"

namespace dview {

class ViewersLayout;
class Patient;
class Volume;
class Study;

class StudyLayoutMapper {
public:
    StudyLayoutMapper();
    ~StudyLayoutMapper();

    
    
    void applyConfig(const StudyLayoutConfig &config, ViewersLayout *layout, Study *study, const QRectF &geometry);
    void applyConfig(const StudyLayoutConfig &config, ViewersLayout *layout, Study *study, const QRectF &geometry, int rows, int columns);

private:
    
    QList<QPair<Volume*, int> > getImagesToPlace(const StudyLayoutConfig &config, const QList<Study*> &matchingStudies);
    
    
    void placeImagesInCurrentLayout(const QList<QPair<Volume*, int> > &volumesToPlace, StudyLayoutConfig::UnfoldDirectionType unfoldDirection,
                                    ViewersLayout *layout, int rows, int columns, const QRectF &geometry);

    
    QPair<int, int> getOptimalViewersGrid(const StudyLayoutConfig &config, const QList<QPair<Volume *, int> > &candidateImages);
};

} 

#endif
