                                                                                    
                                                                            
                                       
                                   
                           

                                                                                     
                                                                               
                                                                                     
                                                                                     
                                                                             
                                      

                                                                    
                    

                                         

                                                                   
                                                                    
                                           

                                                         

                                                                       
                                                                     
                                                                            
                                                                       
                                  
                                                                                      

#include "itkDCMTKImageIO.h"

#include "itkByteSwapper.h"
#include "itksys/SystemTools.hxx"
#include "itkDCMTKFileReader.h"
#include <iostream>

#include "dcmtk/dcmimgle/dcmimage.h"
#include "dcmtk/dcmjpeg/djdecode.h"
#include "dcmtk/dcmjpls/djdecode.h"
#include "dcmtk/dcmdata/dcrledrg.h"
#include "dcmtk/dcmdata/dcfilefo.h"

namespace itk
{
               
DCMTKImageIO::DCMTKImageIO()
{
  m_DImage = NULL;

  
  m_ByteOrder = BigEndian;
  this->SetNumberOfDimensions(3); 
  m_PixelType = SCALAR;
  m_ComponentType = UCHAR;
  

  
  m_UseJPEGCodec = false;
  m_UseJPLSCodec = false;
  m_UseRLECodec  = false;
  m_DicomImageSetByUser = 0;

  this->AddSupportedWriteExtension(".dcm");
  this->AddSupportedWriteExtension(".DCM");
  this->AddSupportedWriteExtension(".dicom");
  this->AddSupportedWriteExtension(".DICOM");

  
  
  
  

  m_ReadFrameByFrame = false;
}

              
DCMTKImageIO::~DCMTKImageIO()
{
  if(!this->m_DicomImageSetByUser)
    {
    delete m_DImage;
    }
  
  
}

bool DCMTKImageIO::CanReadFile(const char *filename)
{
  
  std::string fname = filename;

  if ( fname == "" )
    {
    itkDebugMacro(<< "No filename specified.");
    }

  return DCMTKFileReader::IsImageFile(filename);
}

bool DCMTKImageIO::CanWriteFile(const char *name)
{
  std::string fname = name;

  if ( fname == "" )
    {
    itkDebugMacro(<< "No filename specified.");
    }

  bool                   extensionFound = false;
  std::string::size_type dcmPos = fname.rfind(".dcm");
  if ( ( dcmPos != std::string::npos )
       && ( dcmPos == fname.length() - 4 ) )
    {
    extensionFound = true;
    }

  dcmPos = fname.rfind(".DCM");
  if ( ( dcmPos != std::string::npos )
       && ( dcmPos == fname.length() - 4 ) )
    {
    extensionFound = true;
    }

  dcmPos = fname.rfind(".dicom");
  if ( ( dcmPos != std::string::npos )
       && ( dcmPos == fname.length() - 6 ) )
    {
    extensionFound = true;
    }

  dcmPos = fname.rfind(".DICOM");
  if ( ( dcmPos != std::string::npos )
       && ( dcmPos == fname.length() - 6 ) )
    {
    extensionFound = true;
    }

  if ( !extensionFound )
    {
    itkDebugMacro(<< "The filename extension is not recognized");
    return false;
    }

  if ( extensionFound )
    {
    return true;
    }
  return false;
}

void
DCMTKImageIO
::OpenDicomImage()
{
  if(this->m_DImage != 0)
    {
    if( !this->m_DicomImageSetByUser &&
        this->m_FileName != this->m_LastFileName)
      {
      delete m_DImage;
      this->m_DImage = 0;
      }
    }
  if( m_DImage == NULL )
    {
    DcmFileFormat dicomFile;
    OFCondition status = dicomFile.loadFile(m_FileName.c_str());
    if (status.good())
    {
        DcmDataset *dataset = dicomFile.getAndRemoveDataset();
        if (m_ReadFrameByFrame)
        {
            m_DImage = new DicomImage(dataset, dataset->getOriginalXfer(), this->m_RescaleSlope, this->m_RescaleIntercept,
                                      CIF_TakeOverExternalDataset | CIF_UsePartialAccessToPixelData | CIF_UseAbsolutePixelRange, 0, 1);
        }
        else
        {
            m_DImage = new DicomImage(dataset, dataset->getOriginalXfer(), this->m_RescaleSlope, this->m_RescaleIntercept, CIF_TakeOverExternalDataset);
        }
        this->m_LastFileName = this->m_FileName;
    }
    }
  if(this->m_DImage == 0)
    {
    itkExceptionMacro(<< "Can't create DicomImage for "
                      << this->m_FileName)
    }
}

void
DCMTKImageIO
::Read(void *buffer)
{
  this->OpenDicomImage();
  if (m_DImage->getStatus() == EIS_Normal)
    {
    m_Dimensions[0] = (unsigned int)(m_DImage->getWidth());
    m_Dimensions[1] = (unsigned int)(m_DImage->getHeight());
    
    
    
    

    
    
    
    size_t scalarSize = 0;
    switch(this->m_ComponentType)
      {
      case UCHAR:
        scalarSize = sizeof(unsigned char);
        break;
      case CHAR:
        scalarSize = sizeof(char);
        break;
      case USHORT:
        scalarSize = sizeof(unsigned short);
        break;
      case SHORT:
        scalarSize = sizeof(short);
        break;
      case UINT:
        scalarSize = sizeof(unsigned int);
        break;
      case INT:
        scalarSize = sizeof(int);
        break;
      case ULONG:
        scalarSize = sizeof(unsigned long);
        break;
      case LONG:
        scalarSize = sizeof(long);
        break;
      case UNKNOWNCOMPONENTTYPE:
      case FLOAT:
      case DOUBLE:
        itkExceptionMacro(<< "Bad component type" <<
                          ImageIOBase::GetComponentTypeAsString(this->m_ComponentType));
        break;
      }
    size_t voxelSize(scalarSize);
    switch(this->m_PixelType)
      {
      case VECTOR:
        voxelSize *= this->GetNumberOfComponents();
        break;
      case RGB:
        voxelSize *= 3;
        break;
      case RGBA:
        voxelSize *= 4;
        break;
      default:
        voxelSize *= 1;
        break;
      }
    
    size_t readBytes = 0;
    do
    {
        const DiPixel * const interData = m_DImage->getInterData();
        memcpy(static_cast<char*>(buffer) + readBytes, interData->getData(), interData->getCount() * voxelSize);
        readBytes += interData->getCount() * voxelSize;
    }
    while (m_DImage->processNextFrames());
    }
  else
    {
    std::cerr << "Error: cannot load DICOM image (";
    std::cerr << DicomImage::getString(m_DImage->getStatus());
    std::cerr << ")" << std::endl;
    }

}

 
                                         
  
void DCMTKImageIO::ReadImageInformation()
{

  DJDecoderRegistration::registerCodecs();
  DcmRLEDecoderRegistration::registerCodecs();

  DCMTKFileReader reader;
  reader.SetFileName(this->m_FileName);
  try
    {
    reader.LoadFile();
    }
  catch(...)
    {
    std::cerr << "DCMTKImageIO::ReadImageInformation: "
              << "DicomImage could not read the file." << std::endl;
    }
  unsigned short rows,columns;
  reader.GetDimensions(rows,columns);
  this->m_Dimensions[0] = columns;
  this->m_Dimensions[1] = rows;
  this->m_Dimensions[2] = reader.GetFrameCount();

  vnl_vector<double> dir1(3),dir2(3),dir3(3);
  reader.GetDirCosines(dir1,dir2,dir3);
  this->SetDirection(0,dir1);
  this->SetDirection(1,dir2);
  if(this->m_NumberOfDimensions > 2)
    {
    this->SetDirection(2,dir3);
    }
  
  reader.GetSlopeIntercept(this->m_RescaleSlope,this->m_RescaleIntercept);
  this->m_ComponentType = reader.GetImageDataType();
  this->m_PixelType = reader.GetImagePixelType();
  double spacing[3];
  double origin[3];
  reader.GetSpacing(spacing);
  reader.GetOrigin(origin);
  this->m_Origin.resize(3);
  for(unsigned i = 0; i < 3; i++)
    {
    this->m_Origin[i] = origin[i];
    }

  this->m_Spacing.clear();
  for(unsigned i = 0; i < 3; i++)
    {
    this->m_Spacing.push_back(spacing[i]);
    }

  this->OpenDicomImage();
  const DiPixel *interData = this->m_DImage->getInterData();

  if(interData == 0)
    {
    itkExceptionMacro(<< "Missing Image Data in "
                      << this->m_FileName);
    }

  EP_Representation pixelRep = this->m_DImage->getInterData()->getRepresentation();
  switch(pixelRep)
    {
    case EPR_Uint8:
      this->m_ComponentType = UCHAR; break;
    case EPR_Sint8:
      this->m_ComponentType = CHAR; break;
    case EPR_Uint16:
      this->m_ComponentType = USHORT; break;
    case EPR_Sint16:
      this->m_ComponentType = SHORT; break;
    case EPR_Uint32:
      this->m_ComponentType = UINT; break;
    case EPR_Sint32:
      this->m_ComponentType = INT; break;
    default: 
      this->m_ComponentType = USHORT; break;
    }
  int numPlanes = this->m_DImage->getInterData()->getPlanes();
  switch(numPlanes)
    {
    case 1:
      this->m_PixelType = SCALAR; break;
    case 2:
      
      this->SetNumberOfComponents(2);
      this->m_PixelType = VECTOR; break;
      break;
    case 3:
      this->m_PixelType = RGB; break;
    case 4:
      this->m_PixelType = RGBA; break;
    }
}

bool DCMTKImageIO::GetReadFrameByFrame() const
{
    return m_ReadFrameByFrame;
}

void DCMTKImageIO::SetReadFrameByFrame(bool readFrameByFrame)
{
    m_ReadFrameByFrame = readFrameByFrame;
}

void
DCMTKImageIO
::WriteImageInformation(void)
{}

   
void
DCMTKImageIO
::Write(const void *buffer)
{
  (void)(buffer);
}

                     
void DCMTKImageIO::PrintSelf(std::ostream & os, Indent indent) const
{
  Superclass::PrintSelf(os, indent);
}
} 
