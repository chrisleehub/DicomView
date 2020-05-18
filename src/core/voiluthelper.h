#ifndef VOILUTHELPER_H
#define VOILUTHELPER_H

class QString;

namespace dview {

class Image;
class VoiLut;
class VoiLutPresetsToolData;
class Volume;
class WindowLevel;

class VoiLutHelper {
public:
    VoiLutHelper();

    
    void initializeVoiLutData(VoiLutPresetsToolData *voiLutData, Volume *volume);

    
    VoiLut getDefaultVoiLutForPresentation(Image *image, int index);

    
    static void selectDefaultPreset(VoiLutPresetsToolData *voiLutData, Volume *volume);

private:
    
    WindowLevel getCurrentAutomaticWindowLevel(Volume *volume);

    
    QString getDefaultVoiLutDescription(int index);

private:
    
    static const double DefaultPETWindowWidthThreshold;
};

}

#endif 
