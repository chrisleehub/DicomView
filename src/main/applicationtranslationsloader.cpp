#include "applicationtranslationsloader.h"

#include <QApplication>
#include <QTranslator>

#include "dicomviewerapplication.h"
#include "coresettings.h"

namespace dview {

ApplicationTranslationsLoader::ApplicationTranslationsLoader(QApplication *application)
{
    m_application = application;
}

ApplicationTranslationsLoader::~ApplicationTranslationsLoader()
{
}

QLocale ApplicationTranslationsLoader::getDefaultLocale()
{
    Settings settings;
    QString defaultLocale = settings.getValue(CoreSettings::LanguageLocale).toString();

    
    
    
    QLocale::Language language;
    QLocale::Country country;

    if (defaultLocale.startsWith("en_"))
    {
        language = QLocale::English;
    }
    else if (defaultLocale.startsWith("es_"))
    {
        language = QLocale::Spanish;
    }
    else if (defaultLocale.startsWith("ca_"))
    {
        language = QLocale::Catalan;
    }
    else
    {
        
        language = QLocale::C;
    }

    if (defaultLocale.endsWith("_GB"))
    {
        country = QLocale::UnitedKingdom;
    }
    else if (defaultLocale.endsWith("_ES"))
    {
        country = QLocale::Spain;
    }
    else
    {
        
        country = QLocale::AnyCountry;
    }

    return QLocale(language, country);
}

bool ApplicationTranslationsLoader::loadTranslation(QString translationFilePath, const QString &directory)
{
    QTranslator *translator = new QTranslator(m_application);
    if (translator->load(translationFilePath, directory))
    {
        m_application->installTranslator(translator);
        return true;
    }
    else
    {
        return false;
    }
}

} 
