#ifndef DVIEWIMAGE_H
#define DVIEWIMAGE_H

#include <QObject>
#include <QDateTime>
#include <QList>
#include <QPair>
#include <QStringList>
#include <QPixmap>

#include "dicomsource.h"
#include "dicomtagreader.h"
#include "imageorientation.h"
#include "patientorientation.h"
#include "photometricinterpretation.h"
#include "imageoverlay.h"
#include "displayshutter.h"
#include "voilut.h"
#include "pixelspacing2d.h"

namespace dview {

class Series;

 
                                                                                    
   
class Image : public QObject {
Q_OBJECT
public:
    Image(QObject *parent = 0);
    ~Image();

    
    void setSOPInstanceUID(const QString &uid);
    QString getSOPInstanceUID() const;

    
    void setInstanceNumber(const QString &number);
    QString getInstanceNumber() const;

    
    
    
    
    void setImageOrientationPatient(const ImageOrientation &imageOrientation);
    ImageOrientation getImageOrientationPatient() const;

    
    void setPatientOrientation(const PatientOrientation &orientation);
    PatientOrientation getPatientOrientation() const;

    
    void setPixelSpacing(double x, double y);
    void setPixelSpacing(const PixelSpacing2D &spacing);
    PixelSpacing2D getPixelSpacing() const;

    
    void setImagerPixelSpacing(double x, double y);
    void setImagerPixelSpacing(const PixelSpacing2D &spacing);
    PixelSpacing2D getImagerPixelSpacing() const;

    
    void setEstimatedRadiographicMagnificationFactor(double x);
    double getEstimatedRadiographicMagnificationFactor() const;

    
    
    
    
    PixelSpacing2D getPreferredPixelSpacing() const;

    
    void setSliceThickness(double z);
    double getSliceThickness() const;

    
    void setImagePositionPatient(double position[3]);
    const double* getImagePositionPatient() const;

    
    void setSamplesPerPixel(int samples);
    int getSamplesPerPixel() const;

    
    void setPhotometricInterpretation(const QString &value);
    PhotometricInterpretation getPhotometricInterpretation() const;

    
    void setRows(int rows);
    int getRows() const;
    void setColumns(int columns);
    int getColumns() const;

    
    void setBitsAllocated(int bits);
    int getBitsAllocated() const;

    
    void setBitsStored(int bits);
    int getBitsStored() const;

    
    void setHighBit(int highBit);
    int getHighBit() const;

    
    void setPixelRepresentation(int representation);
    int getPixelRepresentation() const;

    
    
    void setRescaleSlope(double slope);
    double getRescaleSlope() const;
    void setRescaleIntercept(double intercept);
    double getRescaleIntercept() const;

    
    void addVoiLut(const VoiLut &voiLut);
    VoiLut getVoiLut(int index = 0) const;

    
    
    void setVoiLutList(const QList<VoiLut> &voiLutList);
    
    
    int getNumberOfVoiLuts() const;

    
    void setParentSeries(Series *series);
    Series* getParentSeries() const;

    
    void setPath(const QString &path);
    QString getPath() const;

    
    void setSliceLocation(const QString &sliceLocation);
    QString getSliceLocation() const;

    
    void setRetrievedDate(QDate date);
    void setRetrievedTime(QTime time);
    QDate getRetrievedDate() const;
    QTime getRetrievedTime() const;

    
    const QString& getAcquisitionNumber() const;
    
    void setAcquisitionNumber(QString acquisitionNumber);

    
    void setImageType(const QString &imageType);
    QString getImageType() const;

    
    void setViewPosition(const QString &viewPosition);
    QString getViewPosition() const;

    
    void setImageLaterality(const QChar &imageLaterality);
    QChar getImageLaterality() const;

    
    void setViewCodeMeaning(const QString &viewCodeMeaning);
    QString getViewCodeMeaning() const;

    
    void setFrameNumber(int frameNumber);
    int getFrameNumber() const;

    
    void setPhaseNumber (int phaseNumber);
    int getPhaseNumber() const;

    
    void setVolumeNumberInSeries (int volumeNumberInSeries);
    int getVolumeNumberInSeries() const;

    
    void setOrderNumberInVolume(int orderNumberInVolume);
    int getOrderNumberInVolume() const;

    
    void setImageTime(const QString &imageTime);
    QString getImageTime() const;

    
    QString getFormattedImageTime() const;

    
    void setTransferSyntaxUID(const QString &transferSyntaxUID);
    
    const QString& getTransferSyntaxUID() const;

    
    void setStackId(QString stackId);
    
    const QString& getStackId() const;

    
    void setDimensionIndexValues(QVector<uint> dimensionIndexValues);
    
    const QVector<uint>& getDimensionIndexValues() const;

    
    
    static double distance(const Image *image);
    
    
    bool hasOverlays() const;
    unsigned short getNumberOfOverlays() const;
    void setNumberOfOverlays(unsigned short overlays);

    
    QList<ImageOverlay> getOverlays();

    
    
    QList<ImageOverlay> getOverlaysSplit();

    
    bool hasDisplayShutters() const;
    
    
    void addDisplayShutter(const DisplayShutter &shutter);
    
    
    void setDisplayShutters(const QList<DisplayShutter> &shuttersList);
    
    
    QList<DisplayShutter> getDisplayShutters() const;

    
    
    DisplayShutter getDisplayShutterForDisplay();

    
    
    vtkImageData* getDisplayShutterForDisplayAsVtkImageData();

    
    void setDICOMSource(const DICOMSource &imageDICOMSource);
    DICOMSource getDICOMSource() const;

    
    QString getKeyIdentifier() const;

    
    
    
    
    
    QPixmap getThumbnail(bool getFromCache = false, int resolution = 100);

    
    const DICOMTagReader& getDicomTagReader();

    
    static QStringList getSupportedModalities();

private:
    
    
    bool readOverlays(bool splitOverlays = true);

private:
    

    
    QString m_SOPInstanceUID;

    

    
    QString m_instanceNumber;

    
    
    PatientOrientation m_patientOrientation;

    
    

    

    
    
    PixelSpacing2D m_pixelSpacing;
    
    
    
    
    PixelSpacing2D m_imagerPixelSpacing;

    
    
    
    
    double m_estimatedRadiographicMagnificationFactor;

    
    
    ImageOrientation m_imageOrientationPatient;

    
    
    double m_imagePositionPatient[3];

    
    double m_sliceThickness;

    
    
    int m_samplesPerPixel;

    
    PhotometricInterpretation m_photometricInterpretation;

    
    int m_rows;
    int m_columns;

    
    int m_bitsAllocated;

    
    int m_bitsStored;

    
    int m_highBit;

    
    int m_pixelRepresentation;

    
    double m_rescaleSlope, m_rescaleIntercept;

    
    
    
    QList<VoiLut> m_voiLutList;

    
    
    
    
    
    QString m_sliceLocation;

    
    
    
    QString m_imageType;

    
    
    
    
    
    
    
    
    
    
    QString m_viewPosition;

    
    
    
    
    
    
    
    
    QChar m_imageLaterality;

    
    
    
    QString m_viewCodeMeaning;

    
    int m_frameNumber;

    
    int m_phaseNumber;

    
    int m_volumeNumberInSeries;

    
    int m_orderNumberInVolume;

    
    QString m_imageTime;

    

    
    
    QString m_transferSyntaxUID;

    
    QString m_stackId;

    
    QVector<uint> m_dimensionIndexValues;

    

    
    QString m_path;

    
    QDate m_retrievedDate;
    QTime m_retrieveTime;

    
    
    QString m_acquisitionNumber;

    
    unsigned short m_numberOfOverlays;
    
    
    QList<ImageOverlay> m_overlaysList;

    
    QList<ImageOverlay> m_overlaysSplit;
    
    bool m_overlaysSplitComputed;

    
    QList<DisplayShutter> m_shuttersList;
    
    
    DisplayShutter m_displayShutterForDisplay;
    
    
    bool m_haveToBuildDisplayShutterForDisplay;

    
    vtkSmartPointer<vtkImageData> m_displayShutterForDisplayVtkImageData;

    
    Series *m_parentSeries;

    
    QPixmap m_thumbnail;

    
    DICOMSource m_imageDICOMSource;

    
    DICOMTagReader m_dicomTagReader;
};

}

#endif
