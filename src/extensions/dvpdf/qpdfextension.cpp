#include "qpdfextension.h"

#include "dicomtagreader.h"
#include "encapsulateddocument.h"
#include "logging.h"
#include "patient.h"

#include <QDesktopServices>
#include <QFile>
#include <QUrl>

namespace dview {

QPdfExtension::QPdfExtension(QWidget *parent)
    : QWidget(parent)
{
    setupUi(this);

    connect(m_listWidget, &QListWidget::itemActivated, this, &QPdfExtension::openPdf);
}

QPdfExtension::~QPdfExtension()
{
}

void QPdfExtension::setPatient(Patient *patient)
{
    m_listWidget->clear();

    if (!patient)
    {
        DEBUG_LOG("Received a null patient");
        return;
    }

    int count = 0;

    foreach (Study *study, patient->getStudies())
    {
        foreach (Series *series, study->getSeries())
        {
            foreach (EncapsulatedDocument *document, series->getEncapsulatedDocuments())
            {
                if (document->getMimeTypeOfEncapsulatedDocument() == "application/pdf")
                {
                    count++;
                    QListWidgetItem *item = new QListWidgetItem(QIcon(":/images/icons/mime-pdf.svg"), document->getDocumentTitle(), m_listWidget);
                    if (document->getDocumentTitle().isEmpty())
                    {
                        item->setText(tr("Document %1").arg(count));
                    }
                    item->setData(Qt::UserRole, document->getPath());
                    if (count == 1)
                    {
                        item->setSelected(true);
                    }
                }
            }
        }
    }
}

void QPdfExtension::showEvent(QShowEvent*)
{
    m_listWidget->setFocus();
}

void QPdfExtension::openPdf(QListWidgetItem *item)
{
    QString path = item->data(Qt::UserRole).toString();

    DICOMTagReader dicomTagReader(path);
    QByteArray pdfData = dicomTagReader.getValueAttributeAsByteArray(DICOMEncapsulatedDocument);

    QFile pdfFile(path + ".pdf");
    if (!pdfFile.open(QFile::WriteOnly | QFile::Truncate))
    {
        ERROR_LOG("Can't write to file " + pdfFile.fileName());
        return;
    }
    pdfFile.write(pdfData);
    pdfFile.close();

    if (!QDesktopServices::openUrl(QUrl::fromLocalFile(pdfFile.fileName())))
    {
        ERROR_LOG("Can't open file " + pdfFile.fileName());
    }
}

} 
