#include "settingsparser.h"


#include <QHostInfo>
#include <QRegExp>
#include <QDir>

#include <QProcess>
#include "logging.h"

namespace dview {


const QChar delimiterChar('%');

SettingsParser::SettingsParser()
{
    initializeParseableStringsTable();
}

SettingsParser::~SettingsParser()
{
}

QString SettingsParser::parse(const QString &stringToParse)
{
    
    
    
    QRegExp regExp;

    
    QStringList keys = m_parseableStringsTable.uniqueKeys();
    QString keysPattern = "(%" + keys.join("%|%") + "%)";
    
    QString maskPattern = "(\\[\\d+:\\S?\\])?";
    
    
    

    
    regExp.setPattern(keysPattern + maskPattern);

    
    QString parsedString = stringToParse;
    
    int keyIndex = 0;
    
    QString capturedKey;
    
    QString capturedMask;
    
    QString keyToReplace;
    
    QString maskedString;
    
    int truncate = 0;
    
    QChar paddingChar;

    
    
    
    while ((keyIndex = regExp.indexIn(parsedString)) != -1)
    {
        
        capturedKey = regExp.cap(1);
        
        capturedMask = regExp.cap(2);
        
        keyToReplace = QString(capturedKey).replace("%", "");
        
        if (!capturedMask.isEmpty())
        {
            
            QRegExp maskRegExp("\\[(\\d+):(\\S)?\\]");
            if (maskRegExp.indexIn(capturedMask) != -1)
            {
                
                truncate = maskRegExp.cap(1).toInt();
                
                maskedString = QString(m_parseableStringsTable.value(keyToReplace)).right(truncate);
                
                if (!maskRegExp.cap(2).isEmpty())
                {
                    
                    paddingChar = maskRegExp.cap(2).at(0);
                    maskedString = maskedString.rightJustified(truncate, paddingChar);
                }
                
                parsedString.replace(keyIndex, capturedKey.size() + capturedMask.size(), maskedString);
            }
            else
            {
                DEBUG_LOG("EP! Hem comés algun error de sintaxi amb l'expressió regular!");
            }
        }
        
        else
        {
            parsedString.replace(keyIndex, capturedKey.size(), m_parseableStringsTable.value(keyToReplace));
        }
    }

    return parsedString;
}

void SettingsParser::initializeParseableStringsTable()
{
    
    QString localHostName = QHostInfo::localHostName();
    m_parseableStringsTable["HOSTNAME"] = localHostName;

    
    QStringList ipV4Addresses = getLocalHostIPv4Addresses();
    QString ip;
    if (!ipV4Addresses.isEmpty())
    {
        
        ip = ipV4Addresses.first();

        m_parseableStringsTable["IP"] = ip;

        
        QStringList ipParts = ip.split(".");
        
        if (ipParts.count() == 4)
        {
            m_parseableStringsTable["IP.1"] = ipParts.at(0);
            m_parseableStringsTable["IP.2"] = ipParts.at(1);
            m_parseableStringsTable["IP.3"] = ipParts.at(2);
            m_parseableStringsTable["IP.4"] = ipParts.at(3);
        }
    }
    else
    {
        
        m_parseableStringsTable["IP"] = "N/A";
        m_parseableStringsTable["IP.1"] = "[N/A]";
        m_parseableStringsTable["IP.2"] = "[N/A]";
        m_parseableStringsTable["IP.3"] = "[N/A]";
        m_parseableStringsTable["IP.4"] = "[N/A]";
        WARN_LOG("No s'ha recongeut cap adreça IPv4 en l'equip.");
    }

    
    m_parseableStringsTable["HOMEPATH"] = QDir::homePath();

    
    QStringList environmentList = QProcess::systemEnvironment();
    
    int index = environmentList.indexOf("USERNAME");
    if (index != -1)
    {
        m_parseableStringsTable["USERNAME"] = environmentList.at(index);
    }
    else
    {
        
        index = environmentList.indexOf("USER");
        if (index != -1)
        {
            m_parseableStringsTable["USERNAME"] = environmentList.at(index);
        }
    }
}

bool SettingsParser::isIPv4Address(const QString &ipAddress)
{
    QString zeroTo255Range("([0-9]|[1-9][0-9]|1[0-9][0-9]|2[0-4][0-9]|25[0-5])");
    QRegExp ipv4AddressRegularExpression("^" + zeroTo255Range + "\\." + zeroTo255Range + "\\." + zeroTo255Range + "\\." + zeroTo255Range + "$");

    return ipv4AddressRegularExpression.exactMatch(ipAddress);
}

QStringList SettingsParser::getLocalHostIPv4Addresses()
{
    QStringList ipV4List;

    QHostInfo hostInfo = QHostInfo::fromName(QHostInfo::localHostName());
    
    
    foreach (const QHostAddress &ip, hostInfo.addresses())
    {
        QString ipString = ip.toString();
        if (isIPv4Address(ipString))
        {
            ipV4List << ipString;
            DEBUG_LOG(ipString + " -> És una adreça IPv4 vàlida");
        }
        else
        {
            DEBUG_LOG(ipString + " -> NO és una adreça IPv4 vàlida");
        }
    }

    return ipV4List;
}

} 
