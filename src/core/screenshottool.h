#ifndef DVIEWSCREENSHOTTOOL_H
#define DVIEWSCREENSHOTTOOL_H

#include "tool.h"

#include <QStringList>

class QString;

namespace dview {

class QViewer;

 
                                        
                                                                      
                                                                                                           
                                                              
   
class ScreenShotTool : public Tool {
Q_OBJECT
public:
    explicit ScreenShotTool(QViewer *viewer, QObject *parent = nullptr);
    ~ScreenShotTool() override;

    void handleEvent(unsigned long eventID) override;

public slots:
    
    void singleCapture();

    
    void completeCapture();

private slots:
    
    
    void screenShot(bool singleShot = true);

    
    void readSettings();

    
    void writeSettings();

    
    QString compoundSelectedName();

private:
    
    static const QString PngFileFilter;
    static const QString JpegFileFilter;
    static const QString BmpFileFilter;
    static const QString TiffFileFilter;

    
    QString m_lastScreenShotPath;

    
    QString m_lastScreenShotExtensionFilter;

    
    QString m_lastScreenShotFileName;

    
    QString m_fileExtensionFilters;
};

}

#endif
