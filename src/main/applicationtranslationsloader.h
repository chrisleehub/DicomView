#ifndef DVIEWAPPLICATIONTRANSLATIONSLOADER_H
#define DVIEWAPPLICATIONTRANSLATIONSLOADER_H

#include <QLocale>

class QApplication;

namespace dview {

 
                                                                             
                                                                                                                 
                                                                
   
class ApplicationTranslationsLoader {
public:
    
    ApplicationTranslationsLoader(QApplication *application);
    ~ApplicationTranslationsLoader();

    
    QLocale getDefaultLocale();

    
    
    bool loadTranslation(QString translationFilePath, const QString &directory = QString());

private:
    QApplication *m_application;
};

} 

#endif
