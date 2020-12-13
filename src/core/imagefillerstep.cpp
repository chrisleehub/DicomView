#include "imagefillerstep.h"

#include "dicomformattedvaluesconverter.h"
#include "dicomsequenceattribute.h"
#include "dicomsequenceitem.h"
#include "dicomtagreader.h"
#include "dicomvalueattribute.h"
#include "dicomvaluerepresentationconverter.h"
#include "image.h"
#include "patientfillerinput.h"
#include "series.h"

namespace dview {

namespace {


int getNumberOfFrames(const DICOMTagReader *dicomReader)
{
    if (dicomReader->tagExists(DICOMNumberOfFrames))
    {
        return dicomReader->getValueAttributeAsQString(DICOMNumberOfFrames).toInt();
    }
    else
    {
        return 1;
    }
}



void fillPatientOrientation(Image *image, const DICOMTagReader *dicomReader)
{
    
    
    PatientOrientation patientOrientation;
    QString value = dicomReader->getValueAttributeAsQString(DICOMPatientOrientation);
    if (!value.isEmpty())
    {
        patientOrientation.setDICOMFormattedPatientOrientation(value);
    }
    else
    {
        patientOrientation.setPatientOrientationFromImageOrientation(image->getImageOrientationPatient());
    }
    image->setPatientOrientation(patientOrientation);
}


template <class C>
void fillVoiLuts(Image *image, const C *voiLutsContainer)
{
    QList<VoiLut> voiLutList;

    
    
    
    

    
    QString windowCenterString = voiLutsContainer->getValueAttributeAsQString(DICOMWindowCenter);
    
    QString windowWidthString = voiLutsContainer->getValueAttributeAsQString(DICOMWindowWidth);
    
    QString windowLevelExplanationString = voiLutsContainer->getValueAttributeAsQString(DICOMWindowCenterWidthExplanation);
    QList<WindowLevel> windowLevelList =
            DICOMFormattedValuesConverter::parseWindowLevelValues(windowWidthString, windowCenterString, windowLevelExplanationString);
    foreach (const WindowLevel &windowLevel, windowLevelList)
    {
        voiLutList.append(windowLevel);
    }

    
    
    if (voiLutsContainer->hasAttribute(DICOMVOILUTSequence))
    {
        
        QList<DICOMSequenceItem*> items = voiLutsContainer->getSequenceAttribute(DICOMVOILUTSequence)->getItems();

        foreach (DICOMSequenceItem *item, items)
        {
            if (!item->hasAttribute(DICOMLUTDescriptor) || !item->hasAttribute(DICOMLUTData))
            {
                DEBUG_LOG("Missing type 1 attributes in a VOI LUT sequence item");
                continue;
            }

            
            QString lutDescriptor = item->getValueAttributeAsQString(DICOMLUTDescriptor);
            
            QString lutExplanation = item->getValueAttributeAsQString(DICOMLUTExplanation);
            
            QString lutData = item->getValueAttributeAsQString(DICOMLUTData);
            voiLutList.append(DICOMFormattedValuesConverter::parseVoiLut(lutDescriptor, lutExplanation, lutData));
        }
    }

    image->setVoiLutList(voiLutList);
}


template <class C>
void fillDisplayShutterInformation(Image *image, const C *displayShutterContainer)
{
    
    DICOMValueAttribute *dicomValue = displayShutterContainer->getValueAttribute(DICOMShutterShape);
    QString shutterShape;
    if (dicomValue)
    {
        shutterShape = dicomValue->getValueAsQString();
    }
    else
    {
        
        return;
    }

    
    unsigned short presentationValue = 0;
    dicomValue = displayShutterContainer->getValueAttribute(DICOMShutterPresentationValue);
    if (dicomValue)
    {
        presentationValue = dicomValue->getValueAsQString().toUShort();
    }

    
    if (shutterShape.contains("RECTANGULAR"))
    {
        int minX, maxX, minY, maxY;
        
        dicomValue = displayShutterContainer->getValueAttribute(DICOMShutterLeftVerticalEdge);
        if (dicomValue)
        {
            minX = dicomValue->getValueAsInt();
        }
        else
        {
            ERROR_LOG("No s'ha trobat el tag Shutter Left Vertical Edge en un arxiu que se suposa que l'ha de tenir!");
        }

        
        dicomValue = displayShutterContainer->getValueAttribute(DICOMShutterRightVerticalEdge);
        if (dicomValue)
        {
            maxX = dicomValue->getValueAsInt();
        }
        else
        {
            ERROR_LOG("No s'ha trobat el tag Shutter Right Vertical Edge en un arxiu que se suposa que l'ha de tenir!");
        }

        
        dicomValue = displayShutterContainer->getValueAttribute(DICOMShutterUpperHorizontalEdge);
        if (dicomValue)
        {
            minY = dicomValue->getValueAsInt();
        }
        else
        {
            ERROR_LOG("No s'ha trobat el tag Shutter Upper Horizontal Edge en un arxiu que se suposa que l'ha de tenir!");
        }

        
        dicomValue = displayShutterContainer->getValueAttribute(DICOMShutterLowerHorizontalEdge);
        if (dicomValue)
        {
            maxY = dicomValue->getValueAsInt();
        }
        else
        {
            ERROR_LOG("No s'ha trobat el tag Shutter Lower Horizontal Edge en un arxiu que se suposa que l'ha de tenir!");
        }

        DisplayShutter rectangularShutter;
        rectangularShutter.setShape(DisplayShutter::RectangularShape);
        rectangularShutter.setShutterValue(presentationValue);
        rectangularShutter.setPoints(QPoint(minX, minY), QPoint(maxX, maxY));

        image->addDisplayShutter(rectangularShutter);
    }

    if (shutterShape.contains("CIRCULAR"))
    {
        
        int radius = 0;
        dicomValue = displayShutterContainer->getValueAttribute(DICOMRadiusOfCircularShutter);
        if (dicomValue)
        {
            radius = dicomValue->getValueAsInt();
        }
        else
        {
            ERROR_LOG("No s'ha trobat el tag Radius of Circular Shutter en un arxiu que se suposa que l'ha de tenir!");
        }

        
        QPoint centre;
        dicomValue = displayShutterContainer->getValueAttribute(DICOMCenterOfCircularShutter);
        if (dicomValue)
        {
            QStringList centreStringList = dicomValue->getValueAsQString().split("\\");
            if (centreStringList.count() != 2)
            {
                ERROR_LOG("L'atribut Center of Circular Shutter està en un format inesperat: " + dicomValue->getValueAsQString());
            }
            else
            {

                centre.setX(centreStringList.at(1).toInt());
                centre.setY(centreStringList.at(0).toInt());
            }
        }
        else
        {
            ERROR_LOG("No s'ha trobat el tag Radius of Circular Shutter en un arxiu que se suposa que l'ha de tenir!");
        }

        DisplayShutter circularShutter;
        circularShutter.setShape(DisplayShutter::CircularShape);
        circularShutter.setShutterValue(presentationValue);
        circularShutter.setPoints(centre, radius);

        image->addDisplayShutter(circularShutter);
    }

    if (shutterShape.contains("POLYGONAL"))
    {
        QVector<QPoint> polygonVertices;


        dicomValue = displayShutterContainer->getValueAttribute(DICOMVerticesOfThePolygonalShutter);
        if (dicomValue)
        {
            QStringList vertices = dicomValue->getValueAsQString().split("\\");
            if (MathTools::isOdd(vertices.count()))
            {
                ERROR_LOG("L'atribut Vertices of the Polygonal Shutter està en un format inesperat: " + dicomValue->getValueAsQString());
            }
            else
            {
                for (int i = 0; i < vertices.count() - 1; i += 2 )
                {

                    polygonVertices << QPoint(vertices.at(i + 1).toInt(), vertices.at(i).toInt());
                }
            }
        }
        else
        {
            ERROR_LOG("No s'ha trobat el tag Vertices of the Polygonal Shutter en un arxiu que se suposa que l'ha de tenir!");
        }

        DisplayShutter polygonalShutter;
        polygonalShutter.setShape(DisplayShutter::PolygonalShape);
        polygonalShutter.setShutterValue(presentationValue);
        polygonalShutter.setPoints(polygonVertices);

        image->addDisplayShutter(polygonalShutter);
    }
}

}

ImageFillerStep::ImageFillerStep()
{
}

ImageFillerStep::~ImageFillerStep()
{
}

bool ImageFillerStep::fillIndividually()
{
    Q_ASSERT(m_input);

    bool ok = false;

    const DICOMTagReader *dicomReader = m_input->getDICOMFile();

    if (dicomReader)
    {
        ok = true;
        QList<Image*> generatedImages = processDICOMFile(dicomReader);
        if (!generatedImages.isEmpty())
        {
            m_input->setCurrentImages(generatedImages);
        }
    }

    return ok;
}

QList<Image*> ImageFillerStep::processDICOMFile(const DICOMTagReader *dicomReader)
{
    QList<Image*> generatedImages;
    bool ok = dicomReader->tagExists(DICOMPixelData);
    if (ok)
    {

        if (isEnhancedImageSOPClass(dicomReader->getValueAttributeAsQString(DICOMSOPClassUID)))
        {
            generatedImages = processEnhancedDICOMFile(dicomReader);
        }
        else
        {
            int numberOfFrames = getNumberOfFrames(dicomReader);

            for (int frameNumber = 0; frameNumber < numberOfFrames; frameNumber++)
            {
                Image *image = new Image();
                image->setFrameNumber(frameNumber);
                processImage(image, dicomReader);


                if (m_input->getCurrentSeries()->addImage(image))
                {
                    generatedImages << image;
                }
                else
                {
                    delete image;
                }
            }
        }
    }
    return generatedImages;
}

void ImageFillerStep::fillCommonImageInformation(Image *image, const DICOMTagReader *dicomReader)
{

    image->setPath(dicomReader->getFileName());


    image->setDICOMSource(m_input->getDICOMSource());


    image->setSOPInstanceUID(dicomReader->getValueAttributeAsQString(DICOMSOPInstanceUID));
    image->setInstanceNumber(dicomReader->getValueAttributeAsQString(DICOMInstanceNumber));


    image->setSamplesPerPixel(dicomReader->getValueAttributeAsQString(DICOMSamplesPerPixel).toInt());
    image->setPhotometricInterpretation(dicomReader->getValueAttributeAsQString(DICOMPhotometricInterpretation));
    image->setRows(dicomReader->getValueAttributeAsQString(DICOMRows).toInt());
    image->setColumns(dicomReader->getValueAttributeAsQString(DICOMColumns).toInt());
    image->setBitsAllocated(dicomReader->getValueAttributeAsQString(DICOMBitsAllocated).toInt());
    image->setBitsStored(dicomReader->getValueAttributeAsQString(DICOMBitsStored).toInt());
    image->setPixelRepresentation(dicomReader->getValueAttributeAsQString(DICOMPixelRepresentation).toInt());





    image->setImageType(dicomReader->getValueAttributeAsQString(DICOMImageType));




    image->setImageTime(dicomReader->getValueAttributeAsQString(DICOMContentTime));

    image->setAcquisitionNumber(dicomReader->getValueAttributeAsQString(DICOMAcquisitionNumber));


    image->setNumberOfOverlays(getNumberOfOverlays(dicomReader));


    image->setTransferSyntaxUID(dicomReader->getValueAttributeAsQString(DICOMTransferSyntaxUID));
}

void ImageFillerStep::processImage(Image *image, const DICOMTagReader *dicomReader)
{
    QString value;


    fillCommonImageInformation(image, dicomReader);


    computePixelSpacing(image, dicomReader);

    checkAndSetEstimatedRadiographicMagnificationFactor(image, dicomReader);






    value = dicomReader->getValueAttributeAsQString(DICOMSliceThickness);
    if (!value.isEmpty())
    {
        image->setSliceThickness(value.toDouble());
    }


    if (dicomReader->tagExists(DICOMSliceLocation))
    {
        image->setSliceLocation(dicomReader->getValueAttributeAsQString(DICOMSliceLocation));
    }




    if (dicomReader->getValueAttributeAsQString(DICOMModality) == "NM" && image->getImageType().contains("PRIMARY\\RECON")
            && dicomReader->tagExists(DICOMDetectorInformationSequence))
    {


        DICOMSequenceItem *firstDetectorItem = dicomReader->getFirstSequenceItem(DICOMDetectorInformationSequence);

        if (firstDetectorItem)
        {
            QString imageOrientationString = firstDetectorItem->getValueAttribute(DICOMImageOrientationPatient)->getValueAsQString();

            if (!imageOrientationString.isEmpty())
            {
                ImageOrientation imageOrientation;
                imageOrientation.setDICOMFormattedImageOrientation(imageOrientationString);
                image->setImageOrientationPatient(imageOrientation);

                fillPatientOrientation(image, dicomReader);



                QString imagePositionPatientString = firstDetectorItem->getValueAttribute(DICOMImagePositionPatient)->getValueAsQString();
                double spacingBetweenSlices = dicomReader->getValueAttributeAsQString(DICOMSpacingBetweenSlices).toDouble();

                if (!imagePositionPatientString.isEmpty() && spacingBetweenSlices != 0.0)
                {
                    QStringList values = imagePositionPatientString.split("\\");
                    QVector3D firstFrameImagePositionPatient(values.at(0).toDouble(), values.at(1).toDouble(), values.at(2).toDouble());
                    QVector3D imagePositionPatient = firstFrameImagePositionPatient + image->getFrameNumber() * spacingBetweenSlices * imageOrientation.getNormalVector();
                    double position[3] = { imagePositionPatient.x(), imagePositionPatient.y(), imagePositionPatient.z() };
                    image->setImagePositionPatient(position);
                }
            }
        }
    }
    else
    {

        value = dicomReader->getValueAttributeAsQString(DICOMImagePositionPatient);
        if (!value.isEmpty())
        {
            QStringList list = value.split("\\");
            if (list.size() == 3)
            {
                double position[3] = { list.at(0).toDouble(), list.at(1).toDouble(), list.at(2).toDouble() };
                image->setImagePositionPatient(position);
            }
        }


        if (dicomReader->tagExists(DICOMImageOrientationPatient))
        {
            value = dicomReader->getValueAttributeAsQString(DICOMImageOrientationPatient);
            ImageOrientation imageOrientation;
            imageOrientation.setDICOMFormattedImageOrientation(value);
            image->setImageOrientationPatient(imageOrientation);

            fillPatientOrientation(image, dicomReader);
        }
        else
        {





            value = dicomReader->getValueAttributeAsQString(DICOMPatientOrientation);

            PatientOrientation patientOrientation;
            patientOrientation.setDICOMFormattedPatientOrientation(value);
            image->setPatientOrientation(patientOrientation);
        }
    }




    value = dicomReader->getValueAttributeAsQString(DICOMRescaleSlope);
    if (value.toDouble() == 0)
    {
        image->setRescaleSlope(1.);
    }
    else
    {
        image->setRescaleSlope(value.toDouble());
    }

    image->setRescaleIntercept(dicomReader->getValueAttributeAsQString(DICOMRescaleIntercept).toDouble());

    fillVoiLuts(image, dicomReader);


    value = dicomReader->getValueAttributeAsQString(DICOMImageLaterality);
    if (!value.isEmpty())
    {
        image->setImageLaterality(value.at(0));
    }


    DICOMSequenceItem *viewCodeSequenceItem = dicomReader->getFirstSequenceItem(DICOMViewCodeSequence);
    if (viewCodeSequenceItem)
    {
        image->setViewCodeMeaning(viewCodeSequenceItem->getValueAttribute(DICOMCodeMeaning)->getValueAsQString());
    }


    image->setViewPosition(dicomReader->getValueAttributeAsQString(DICOMViewPosition));



    fillDisplayShutterInformation(image, dicomReader);

    image->setStackId(dicomReader->getValueAttributeAsQString(DICOMStackID));
}

QList<Image*> ImageFillerStep::processEnhancedDICOMFile(const DICOMTagReader *dicomReader)
{
    QList<Image*> generatedImages;
    int numberOfFrames = getNumberOfFrames(dicomReader);

    for (int frameNumber = 0; frameNumber < numberOfFrames; frameNumber++)
    {
        Image *image = new Image();
        fillCommonImageInformation(image, dicomReader);

        image->setFrameNumber(frameNumber);


        if (m_input->getCurrentSeries()->addImage(image))
        {
            generatedImages << image;
        }
    }


    DICOMSequenceAttribute *sharedFunctionalGroupsSequence = dicomReader->getSequenceAttribute(DICOMSharedFunctionalGroupsSequence);
    if (sharedFunctionalGroupsSequence)
    {

        QList<DICOMSequenceItem*> sharedItems = sharedFunctionalGroupsSequence->getItems();
        if (!sharedItems.isEmpty())
        {
            foreach (Image *image, generatedImages)
            {
                fillFunctionalGroupsInformation(image, sharedItems.first());
            }
        }
    }
    else
    {
        ERROR_LOG("No hem trobat la Shared Functional Groups Sequence en un arxiu DICOM que es presuposa Enhanced");
    }

    DICOMSequenceAttribute *perFrameFunctionalGroupsSequence = dicomReader->getSequenceAttribute(DICOMPerFrameFunctionalGroupsSequence);
    if (perFrameFunctionalGroupsSequence)
    {
        QList<DICOMSequenceItem*> perFrameItems = perFrameFunctionalGroupsSequence->getItems();
        int frameNumber = 0;
        foreach (DICOMSequenceItem *item, perFrameItems)
        {
            fillFunctionalGroupsInformation(generatedImages.at(frameNumber), item);
            frameNumber++;
        }
    }
    else
    {
        ERROR_LOG("No hem trobat la per-frame Functional Groups Sequence en un arxiu DICOM que es presuposa Enhanced");
    }

    return generatedImages;
}

void ImageFillerStep::fillFunctionalGroupsInformation(Image *image, DICOMSequenceItem *frameItem)
{

    QString sopClassUID = m_input->getDICOMFile()->getValueAttributeAsQString(DICOMSOPClassUID);


    if (sopClassUID == UIDEnhancedCTImageStorage || sopClassUID == UIDEnhancedMRImageStorage || sopClassUID == UIDBreastTomosynthesisImageStorage)
    {

        DICOMSequenceAttribute *imageFrameTypeSequence = 0;
        if (sopClassUID == UIDEnhancedCTImageStorage)
        {

            imageFrameTypeSequence = frameItem->getSequenceAttribute(DICOMCTImageFrameTypeSequence);
        }
        else if (sopClassUID == UIDEnhancedMRImageStorage)
        {

            imageFrameTypeSequence = frameItem->getSequenceAttribute(DICOMMRImageFrameTypeSequence);
        }
        else
        {

            imageFrameTypeSequence = frameItem->getSequenceAttribute(DICOMXRay3DFrameTypeSequence);
        }


        if (imageFrameTypeSequence)
        {

            QList<DICOMSequenceItem*> imageFrameTypeItems = imageFrameTypeSequence->getItems();
            if (!imageFrameTypeItems.empty())
            {
                DICOMSequenceItem *item = imageFrameTypeItems.at(0);

                DICOMValueAttribute *dicomValue = item->getValueAttribute(DICOMFrameType);
                if (dicomValue)
                {
                    image->setImageType(dicomValue->getValueAsQString());
                }
                else
                {
                    ERROR_LOG("Falta el tag FrameType que hauria d'estar present!");
                }
            }
        }



        if (DICOMSequenceItem *item = frameItem->getFirstSequenceItem(DICOMPixelMeasuresSequence))
        {

            DICOMValueAttribute *dicomValue = item->getValueAttribute(DICOMPixelSpacing);
            if (dicomValue)
            {
                validateAndSetSpacingAttribute(image, dicomValue->getValueAsQString());
            }


            dicomValue = item->getValueAttribute(DICOMSliceThickness);
            if (dicomValue)
            {
                image->setSliceThickness(dicomValue->getValueAsDouble());
            }
        }

        
        
        if (DICOMSequenceItem *item = frameItem->getFirstSequenceItem(DICOMFrameContentSequence))
        {
            DICOMValueAttribute *dicomValue = item->getValueAttribute(DICOMStackID);
            if (dicomValue)
            {
                image->setStackId(dicomValue->getValueAsQString());
            }

            dicomValue = item->getValueAttribute(DICOMDimensionIndexValues);
            if (dicomValue)
            {
                image->setDimensionIndexValues(DICOMValueRepresentationConverter::unsignedLongStringToUintVector(dicomValue->getValueAsQString()));
            }
        }

        
        
        if (DICOMSequenceItem *item = frameItem->getFirstSequenceItem(DICOMPlaneOrientationSequence))
        {
            
            DICOMValueAttribute *dicomValue = item->getValueAttribute(DICOMImageOrientationPatient);
            if (dicomValue)
            {
                ImageOrientation imageOrientation;
                imageOrientation.setDICOMFormattedImageOrientation(dicomValue->getValueAsQString());
                image->setImageOrientationPatient(imageOrientation);
                
                PatientOrientation patientOrientation;
                patientOrientation.setPatientOrientationFromImageOrientation(image->getImageOrientationPatient());
                image->setPatientOrientation(patientOrientation);
            }
        }

        
        
        if (DICOMSequenceItem *item = frameItem->getFirstSequenceItem(DICOMPlanePositionSequence))
        {
            
            DICOMValueAttribute *dicomValue = item->getValueAttribute(DICOMImagePositionPatient);
            if (dicomValue)
            {
                QString imagePositionPatientString = dicomValue->getValueAsQString();
                if (!imagePositionPatientString.isEmpty())
                {
                    QStringList list = imagePositionPatientString.split("\\");
                    if (list.size() == 3)
                    {
                        double position[3] = { list.at(0).toDouble(), list.at(1).toDouble(), list.at(2).toDouble() };
                        image->setImagePositionPatient(position);
                    }
                }
                else
                {
                    DEBUG_LOG("El valor està buit quan hauria de contenir algun valor!");
                }
            }
        }





        if (DICOMSequenceItem *item = frameItem->getFirstSequenceItem(DICOMPixelValueTransformationSequence))
        {

            DICOMValueAttribute *dicomValue = item->getValueAttribute(DICOMRescaleIntercept);
            if (dicomValue)
            {
                image->setRescaleIntercept(dicomValue->getValueAsDouble());
            }
            else
            {
                ERROR_LOG("Falta el tag RescaleIntercept que hauria d'estar present!");
            }

            dicomValue = item->getValueAttribute(DICOMRescaleSlope);
            if (dicomValue)
            {
                image->setRescaleSlope(dicomValue->getValueAsDouble());
            }
            else
            {
                ERROR_LOG("Falta el tag RescaleSlope que hauria d'estar present!");
            }
        }
    }

    else if (sopClassUID == UIDEnhancedXAImageStorage || sopClassUID == UIDEnhancedXRFImageStorage)
    {


        if (DICOMSequenceItem *item = frameItem->getFirstSequenceItem(DICOMFramePixelDataPropertiesSequence))
        {


            DICOMValueAttribute *dicomValue = item->getValueAttribute(DICOMImagerPixelSpacing);
            if (dicomValue)
            {
                validateAndSetSpacingAttribute(image, dicomValue->getValueAsQString(), DICOMImagerPixelSpacing);
            }
            else
            {
                ERROR_LOG("Imager Pixel Spacing not found in a sequence where is suposed to be present");
            }
        }


        if (DICOMSequenceItem *item = frameItem->getFirstSequenceItem(DICOMObjectThicknessSequence))
        {

            DICOMValueAttribute *dicomValue = item->getValueAttribute(DICOMCalculatedAnatomyThickness);
            if (dicomValue)
            {
                image->setSliceThickness(dicomValue->getValueAsDouble());
            }
            else
            {
                ERROR_LOG("No s'ha trobat el tag Calculated Anatomy Thickness en una seqüència que se suposa que l'ha de tenir!");
            }
        }





        if (DICOMSequenceItem *item = frameItem->getFirstSequenceItem(DICOMPatientOrientationInFrameSequence))
        {

            DICOMValueAttribute *dicomValue = item->getValueAttribute(DICOMPatientOrientation);
            if (dicomValue)
            {
                PatientOrientation patientOrientation;
                patientOrientation.setDICOMFormattedPatientOrientation(dicomValue->getValueAsQString());
                image->setPatientOrientation(patientOrientation);
            }
            else
            {
                ERROR_LOG("No s'ha trobat el tag Patient Orientation en una seqüència que se suposa que l'ha de tenir!");
            }
        }
    }



    if (sopClassUID == UIDEnhancedXAImageStorage || sopClassUID == UIDEnhancedXRFImageStorage || sopClassUID == UIDEnhancedUSVolumeStorage)
    {

        if (DICOMSequenceItem *item = frameItem->getFirstSequenceItem(DICOMFrameDisplayShutterSequence))
        {
            fillDisplayShutterInformation(image, item);
        }
    }
    




    if (DICOMSequenceItem *item = frameItem->getFirstSequenceItem(DICOMFrameVOILUTSequence))
    {
        fillVoiLuts(image, item);
    }





    if (DICOMSequenceItem *item = frameItem->getFirstSequenceItem(DICOMFrameAnatomySequence))
    {

        DICOMValueAttribute *dicomValue = item->getValueAttribute(DICOMFrameLaterality);
        if (dicomValue)
        {
            image->setImageLaterality(dicomValue->getValueAsQString().at(0));
        }
        else
        {
            ERROR_LOG("No s'ha trobat el tag Frame Laterality en una seqüència que se suposa que l'ha de tenir!");
        }
    }
}

unsigned short ImageFillerStep::getNumberOfOverlays(const DICOMTagReader *dicomReader)
{
    DICOMTag overlayTag(DICOMOverlayRows);

    unsigned short numberOfOverlays = 0;

    bool stop = false;
    while (!stop)
    {
        if (dicomReader->tagExists(overlayTag))
        {
            ++numberOfOverlays;
            overlayTag.setGroup(overlayTag.getGroup() + 2);
        }
        else
        {
            stop = true;
        }
    }

    return numberOfOverlays;
}

void ImageFillerStep::computePixelSpacing(Image *image, const DICOMTagReader *dicomReader)
{

    QString pixelSpacing;
    QString imagerPixelSpacing;
    QString modality = dicomReader->getValueAttributeAsQString(DICOMModality);



    if (modality == "CT" || modality == "MR" || modality == "PT")
    {
        pixelSpacing = dicomReader->getValueAttributeAsQString(DICOMPixelSpacing);
    }
    else if (modality == "US")
    {

        DICOMSequenceAttribute *ultraSoundsRegionsSequence = dicomReader->getSequenceAttribute(DICOMSequenceOfUltrasoundRegions);

        if (ultraSoundsRegionsSequence)
        {


            QList<DICOMSequenceItem*> items = ultraSoundsRegionsSequence->getItems();
            if (!items.isEmpty())
            {
                int physicalUnitsX = items.at(0)->getValueAttribute(DICOMPhysicalUnitsXDirection)->getValueAsInt();
                int physicalUnitsY = items.at(0)->getValueAttribute(DICOMPhysicalUnitsYDirection)->getValueAsInt();


                if (physicalUnitsX == 3 && physicalUnitsY == 3)
                {
                    double physicalDeltaX = items.at(0)->getValueAttribute(DICOMPhysicalDeltaX)->getValueAsDouble();
                    double physicalDeltaY = items.at(0)->getValueAttribute(DICOMPhysicalDeltaY)->getValueAsDouble();

                    physicalDeltaX = qAbs(physicalDeltaX) * 10.;
                    physicalDeltaY = qAbs(physicalDeltaY) * 10.;


                    pixelSpacing = QString("%1\\%2").arg(physicalDeltaY).arg(physicalDeltaX);
                }
            }
        }
    }
    else if (modality == "CR" || modality == "DX" || modality == "RF" || modality == "XA" || modality == "MG" || modality == "IO")
    {

        pixelSpacing = dicomReader->getValueAttributeAsQString(DICOMPixelSpacing);
        imagerPixelSpacing = dicomReader->getValueAttributeAsQString(DICOMImagerPixelSpacing);

        if (dicomReader->getValueAttributeAsQString(DICOMSOPClassUID) == UIDXRay3DAngiographicImageStorage)
        {


            DICOMSequenceAttribute *contributingSourcesSequence = dicomReader->getSequenceAttribute(DICOMContributingSourcesSequence);
            if (contributingSourcesSequence)
            {
                QList<DICOMSequenceItem*> items = contributingSourcesSequence->getItems();
                if (items.count() == 0)
                {
                    ERROR_LOG("Error: Contributing Sources Sequence should have one ore more items. Sequence is empty.");
                }
                else
                {

                    DICOMValueAttribute *value = items.first()->getValueAttribute(DICOMImagerPixelSpacing);
                    if (value)
                    {
                        imagerPixelSpacing = value->getValueAsQString();
                    }
                    else
                    {
                        ERROR_LOG("Error: Imager Pixel Spacing not found when it should be present in Contributing Sources Sequence (1C).");
                    }
                }
            }
        }
    }
    else
    {

        pixelSpacing = dicomReader->getValueAttributeAsQString(DICOMPixelSpacing);
    }


    validateAndSetSpacingAttribute(image, pixelSpacing, DICOMPixelSpacing);
    validateAndSetSpacingAttribute(image, imagerPixelSpacing, DICOMImagerPixelSpacing);
}

void ImageFillerStep::checkAndSetEstimatedRadiographicMagnificationFactor(Image *image, const DICOMTagReader *dicomReader)
{
    QString factor;
    QString modality = dicomReader->getValueAttributeAsQString(DICOMModality);




    if (modality == "XA" || modality == "RF" || modality == "DX" || modality == "MG" || modality == "IO")
    {
        factor = dicomReader->getValueAttributeAsQString(DICOMEstimatedRadiographicMagnificationFactor);
    }
    else
    {
        DICOMSequenceAttribute *xRay3DAcquisitionSequence = dicomReader->getSequenceAttribute(DICOMXRay3DAcquisitionSequence);
        if (xRay3DAcquisitionSequence)
        {
            QList<DICOMSequenceItem*> items = xRay3DAcquisitionSequence->getItems();
            if (items.count() == 0)
            {
                ERROR_LOG("Error: X-Ray 3D Acquisition Sequence should have one ore more items. Sequence is empty.");
            }
            else
            {

                DICOMValueAttribute *value = items.first()->getValueAttribute(DICOMEstimatedRadiographicMagnificationFactor);
                if (value)
                {
                    factor = value->getValueAsQString();
                }
                else
                {
                    ERROR_LOG("Error: Estimated Pixel Spacing not found when it is mandatory in X-Ray 3D Acquisition Sequence (1).");
                }
            }
        }
    }

    if (!factor.isEmpty())
    {
        image->setEstimatedRadiographicMagnificationFactor(factor.toDouble());
    }
}

bool ImageFillerStep::isEnhancedImageSOPClass(const QString &sopClassUID)
{
    return (sopClassUID == UIDEnhancedCTImageStorage || sopClassUID == UIDEnhancedMRImageStorage || sopClassUID == UIDEnhancedXAImageStorage ||
        sopClassUID == UIDEnhancedXRFImageStorage || sopClassUID == UIDEnhancedUSVolumeStorage || sopClassUID == UIDEnhancedMRColorImageStorage ||
        sopClassUID == UIDEnhancedPETImageStorage || sopClassUID == UIDBreastTomosynthesisImageStorage);
}

void ImageFillerStep::validateAndSetSpacingAttribute(Image *image, const QString &spacing, const DICOMTag &tag)
{
    if (spacing.isEmpty())
    {
        return;
    }

    PixelSpacing2D pixelSpacing = DICOMFormattedValuesConverter::parsePixelSpacing(spacing);

    if (pixelSpacing.isValid())
    {
        if (tag == DICOMPixelSpacing)
        {
            image->setPixelSpacing(pixelSpacing);
        }
        else if (tag == DICOMImagerPixelSpacing)
        {
            image->setImagerPixelSpacing(pixelSpacing);
        }
        else
        {
            DEBUG_LOG("Wrong pixel spacing tag provided");
        }
    }
    else
    {
        DEBUG_LOG("No s'ha trobat cap valor de pixel spacing definit de forma estàndar esperada: " + spacing);
    }
}

}
