#ifndef DVIEWTHUMBNAILCREATOR_H
#define DVIEWTHUMBNAILCREATOR_H

class QImage;
class QPixmap;
class QString;
class DicomImage;

namespace dview {

class Series;
class Image;
class DICOMTagReader;

class ThumbnailCreator {
public:
    
    QImage getThumbnail(const Series *series, int resolution = 96);

    
    QImage getThumbnail(const Image *image, int resolution = 96);

    
    QImage getThumbnail(const DICOMTagReader *reader, int resolution = 96);

    
    static QImage makeEmptyThumbnailWithCustomText(const QString &text, int resolution = 96);

private:
    
    QImage createImageThumbnail(const QString &imageFileName, int resolution);

    
    QImage createIconThumbnail(const QString &iconFileName, int resolution);

    
    QImage createThumbnail(const DICOMTagReader *reader, int resolution);

    
    QImage createThumbnail(DicomImage *dicomImage, int resolution);

    
    
    bool isSuitableForThumbnailCreation(const DICOMTagReader *reader) const;

    
    QPixmap convertToQPixmap(DicomImage *dicomImage);
};

}

#endif
