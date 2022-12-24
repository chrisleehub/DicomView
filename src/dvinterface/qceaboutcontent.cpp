#include "qceaboutcontent.h"

#include "dicomviewerapplication.h"

#include <QRegularExpression>

namespace dview {

QCeAboutContent::QCeAboutContent(QWidget *parent)
    : QWidget(parent)
{
    setupUi(this);

    m_applicationNameLabel->setText(m_applicationNameLabel->text().arg(ApplicationNameString));
    m_versionLabel->setText(m_versionLabel->text().arg(DicomViewerVersionString));
    m_ceAboutTextLabel->setText(m_ceAboutTextLabel->text().arg(ApplicationNameString).arg(2019).arg(OrganizationEmailString).arg(OrganizationWebURL));
    QString buildDate = DicomViewerBuildID;
    buildDate.replace(QRegularExpression("(\\d{4})(\\d{2})(\\d{2})\\d{2}"), "\\1-\\2-\\3");
    m_buildDateLabel->setText(m_buildDateLabel->text().arg(buildDate));

    m_ceAboutTextLabel->setOpenExternalLinks(true);
    m_ceManufacturerLabel->setOpenExternalLinks(true);
}

} 
