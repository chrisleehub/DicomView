#include "customwindowlevelswriter.h"
#include "windowlevel.h"
#include "customwindowlevelsrepository.h"
#include "dicomviewerapplication.h"
#include "logging.h"
#include "coresettings.h"

#include <QFile>
#include <QFileInfo>
#include <QXmlStreamWriter>

namespace dview {

CustomWindowLevelsWriter::CustomWindowLevelsWriter()
{
}

CustomWindowLevelsWriter::~CustomWindowLevelsWriter()
{
}

void CustomWindowLevelsWriter::write()
{
    
    QString path = getPath();

    if (path.isEmpty())
    {
        return;
    }

    QFile file(path);
    if (file.exists())
    {
        
        QFile::remove(path);
    }
    if (!file.open(QFile::ReadWrite | QFile::Text))
    {
        return;
    }

    QXmlStreamWriter writer(&file);

    
    writer.setAutoFormatting(true);
    writer.writeStartDocument();
    writer.writeStartElement(QString("CustomWindowLevels"));
    
    

    
    foreach (WindowLevel *windowLevel, CustomWindowLevelsRepository::getRepository()->getItems())
    {
        writer.writeStartElement(QString("CustomWindowLevel"));
        writer.writeAttribute(QString("name"), QString("%1").arg(windowLevel->getName()));
        
        writer.writeTextElement(QString("width"), QString("%1").arg(windowLevel->getWidth()));
        writer.writeTextElement(QString("level"), QString("%1").arg(windowLevel->getCenter()));
        writer.writeEndElement();
    }
    writer.writeEndElement();
    writer.writeEndDocument();

    INFO_LOG(QString("S'han guardat els custom window levels a: %1").arg(path));
}

QString CustomWindowLevelsWriter::getPath()
{
    Settings systemSettings;
    QString userPath = systemSettings.getValue(CoreSettings::UserCustomWindowLevelsPath).toString();

    if (userPath.isEmpty())
    {
        return "";
    }

    QFileInfo fileInfo(userPath);
    QDir dir;
    if (!dir.exists(fileInfo.absolutePath()))
    {
        if (!dir.mkpath(fileInfo.absolutePath()))
        {
            return "";
        }
    }

    if (fileInfo.isDir())
    {
        
        userPath += "customwindowlevels.xml";
    }

    return userPath;
}

}
