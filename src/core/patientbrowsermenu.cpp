#include "patientbrowsermenu.h"

#include "patient.h"
#include "patientbrowsermenuextendedinfo.h"
#include "patientbrowsermenuextendeditem.h"
#include "patientbrowsermenulist.h"
#include "series.h"
#include "image.h"
#include "volume.h"
#include "volumerepository.h"
#include "screenmanager.h"

#include "patientbrowsermenugroup.h"

#include <QPainter>
#include <QVBoxLayout>

namespace dview {

PatientBrowserMenu::PatientBrowserMenu(QWidget *parent)
 : QWidget(parent), m_patientBrowserList(0), m_patientAdditionalInfo(0)
{
    
    m_currentScreenID = m_leftScreenID = m_rightScreenID = -1;

    m_showFusionOptions = false;
}

PatientBrowserMenu::~PatientBrowserMenu()
{
}

void PatientBrowserMenu::setPatient(Patient *patient)
{
    createWidgets();
    QString caption;
    QString label;
    
    foreach (Study *study, patient->getStudies())
    {
        
        caption = tr("Study %1 %2 [%3] %4")
            .arg(study->getDate().toString(Qt::ISODate))
            .arg(study->getTimeAsString())
            .arg(study->getModalitiesAsSingleString())
            .arg(study->getDescription());

        
        QList<QPair<QString, QString> > itemsList;
        QList<QPair<QString, QString> > fusionItemsList;
        foreach (Series *series, study->getViewableSeries())
        {
            label = tr(" Series %1: %2 %3 %4 %5")
                        .arg(series->getSeriesNumber().trimmed())
                        .arg(series->getProtocolName().trimmed())
                        .arg(series->getDescription().trimmed())
                        .arg(series->getBodyPartExamined())
                        .arg(series->getViewPosition());

            int volumeNumber = 1;
            foreach (Volume *volume, series->getVolumesList())
            {
                QPair<QString, QString> itemPair;
                
                if (series->getNumberOfVolumes() > 1)
                {
                    itemPair.first = label + " (" + QString::number(volumeNumber) + ")";
                }
                else
                {
                    itemPair.first = label;
                }

                volumeNumber++;
                
                itemPair.second = QString::number(volume->getIdentifier().getValue());
                
                itemsList << itemPair;

                
                if (m_showFusionOptions)
                {
                    if (series->getModality() == "CT" && !series->isCTLocalizer())
                    {
                        AnatomicalPlane acquisitionPlane = volume->getAcquisitionPlane();

                        if (acquisitionPlane != AnatomicalPlane::NotAvailable)
                        {
                            int zIndex = volume->getCorrespondingOrthogonalPlane(acquisitionPlane).getZIndex();
                            double margin = series->getImages().first()->getSliceThickness() * 5;

                            double range1[2];
                            range1[0] = volume->getImages().first()->getImagePositionPatient()[zIndex];
                            range1[1] = volume->getImages().last()->getImagePositionPatient()[zIndex];
                            
                            foreach (Series * secondSeries, study->getViewableSeries())
                            {
                                if ((secondSeries->getModality() == "PT" || secondSeries->getModality() == "NM") && series->getFrameOfReferenceUID() == secondSeries->getFrameOfReferenceUID())
                                {
                                    foreach (Volume *secondVolume, secondSeries->getVolumesList())
                                    {
                                        if (secondVolume->getAcquisitionPlane() == acquisitionPlane)
                                        {
                                            double range2[2];
                                            range2[0] = secondVolume->getImages().first()->getImagePositionPatient()[zIndex];
                                            range2[1] = secondVolume->getImages().last()->getImagePositionPatient()[zIndex];
                                            
                                            if ((range1[0] + margin > range2[0] && range1[1] - margin < range2[1]) || (range2[0] + margin > range1[0] && range2[1] - margin < range1[1]))
                                            {
                                                QPair<QString, QString> itemPair;
                                                
                                                itemPair.first = QString("%1 + %2").arg(series->getProtocolName().trimmed() + series->getDescription().trimmed()).arg(secondSeries->getProtocolName().trimmed() + secondSeries->getDescription().trimmed());
                                                
                                                itemPair.second = QString("%1+%2").arg(volume->getIdentifier().getValue()).arg(secondVolume->getIdentifier().getValue());
                                                
                                                fusionItemsList << itemPair;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        
        m_patientBrowserList->addItemsGroup(caption, itemsList << fusionItemsList);
    }

    connect(m_patientBrowserList, SIGNAL(isActive(QString)), SLOT(updateActiveItemView(QString)));
    connect(m_patientBrowserList, SIGNAL(selectedItem(QString)), SLOT(processSelectedItem(QString)));
}

void PatientBrowserMenu::setShowFusionOptions(bool show)
{
    m_showFusionOptions = show;
}

void PatientBrowserMenu::updateActiveItemView(const QString &identifier)
{
    if (identifier.contains("+"))
    {
        QList<PatientBrowserMenuExtendedItem*> items;
        foreach(const QString &stringID, identifier.split("+"))
        {
            Identifier id(stringID.toInt());
            Volume *volume = VolumeRepository::getRepository()->getVolume(id);
            if (volume)
            {
                
                PatientBrowserMenuExtendedItem *item = new PatientBrowserMenuExtendedItem(m_patientAdditionalInfo);
                item->setPixmap(volume->getThumbnail());
                Series *series = volume->getImage(0)->getParentSeries();
                item->setText(QString(tr("%1\n%2\n%3\n%4 Images"))
                              .arg(series->getDescription().trimmed())
                              .arg(series->getModality().trimmed())
                              .arg(series->getProtocolName().trimmed())
                              .arg(volume->getNumberOfFrames())
                              );
                items << item;
            }
        }
        m_patientAdditionalInfo->setItems(items);
    }
    else
    {
        Identifier id(identifier.toInt());
        Volume *volume = VolumeRepository::getRepository()->getVolume(id);
        if (volume)
        {
            
            PatientBrowserMenuExtendedItem *item = new PatientBrowserMenuExtendedItem(m_patientAdditionalInfo);
            item->setPixmap(volume->getThumbnail());
            Series *series = volume->getImage(0)->getParentSeries();
            item->setText(QString(tr("%1\n%2\n%3\n%4 Images"))
                                            .arg(series->getDescription().trimmed())
                                            .arg(series->getModality().trimmed())
                                            .arg(series->getProtocolName().trimmed())
                                            .arg(volume->getNumberOfFrames())
                                             );
            m_patientAdditionalInfo->setItems(QList<PatientBrowserMenuExtendedItem*>() << item);
        }
    }
    placeAdditionalInfoWidget();
}

void PatientBrowserMenu::popup(const QPoint &point, const QString &identifier)
{
    
    m_patientBrowserList->markItem(identifier);

    
    ScreenManager screenManager;
    m_currentScreenID = screenManager.getScreenID(point);
    ScreenLayout screenLayout = screenManager.getScreenLayout();
    m_leftScreenID = screenLayout.getScreenOnTheLeftOf(m_currentScreenID);
    m_rightScreenID = screenLayout.getScreenOnTheRightOf(m_currentScreenID);

    QRect currentScreenGeometry = screenLayout.getScreen(m_currentScreenID).getAvailableGeometry();

    m_patientBrowserList->setMaximumWidth(currentScreenGeometry.width() - 300);
    m_patientBrowserList->setMaximumHeight(currentScreenGeometry.height() - currentScreenGeometry.height() / 5);

    
    bool rightAligned = shouldAlignMenuToTheRight(currentScreenGeometry);
    
    
    
    QSize outside;
    computeListOutsideSize(point, outside, rightAligned);

    
    
    
    
    
    const int Margin = 5;
    int menuXPosition = point.x();
    int menuYPosition = point.y();
    if (outside.width() > 0)
    {
        menuXPosition -= outside.width() + Margin;
    }
    if (outside.height() > 0)
    {
        menuYPosition -= outside.height() + Margin;
    }

    
    m_patientBrowserList->move(menuXPosition, menuYPosition);

    
    placeAdditionalInfoWidget();
    m_patientAdditionalInfo->show();
    
    
    
    
    
    
    m_patientBrowserList->show();

    
    
    
    
}

bool PatientBrowserMenu::shouldAlignMenuToTheRight(const QRect &currentScreenGeometry)
{
    bool rightAligned = true;
    
    if (m_patientBrowserList->sizeHint().width() > currentScreenGeometry.width())
    {
        if (m_leftScreenID == -1)
        {
            if (m_rightScreenID == -1)
            {
                
                
            }
            else
            {
                
                rightAligned = false;
            }
        }
        else
        {
            if (m_rightScreenID == -1)
            {
                
                rightAligned = true;
            }
            else
            {
                
                
                ScreenLayout screenLayout = ScreenManager().getScreenLayout();
                QRect leftScreenGeometry = screenLayout.getScreen(m_leftScreenID).getGeometry();
                QRect rightScreenGeometry = screenLayout.getScreen(m_rightScreenID).getGeometry();

                if (leftScreenGeometry.height() >= rightScreenGeometry.height())
                {
                    rightAligned = true;
                }
                else
                {
                    rightAligned = false;
                }
            }
        }
    }

    return rightAligned;
}

void PatientBrowserMenu::computeListOutsideSize(const QPoint &popupPoint, QSize &out, bool rightAligned)
{
    
    ScreenLayout screenLayout = ScreenManager().getScreenLayout();
    QRect currentScreenGeometry = screenLayout.getScreen(m_currentScreenID).getAvailableGeometry();
    QPoint currentScreenGlobalOriginPoint = currentScreenGeometry.topLeft();

    
    
    
    
    
    
    int mainMenuApproximateWidth = m_patientBrowserList->sizeHint().width();
    int wholeMenuApproximateHeight = qMax(m_patientBrowserList->sizeHint().height(), m_patientAdditionalInfo->sizeHint().height());

    
    if (rightAligned)
    {
        int globalRight = currentScreenGlobalOriginPoint.x() + currentScreenGeometry.width();
        int widgetRight = mainMenuApproximateWidth + popupPoint.x();
        out.setWidth(widgetRight - globalRight);
    }
    else
    {
        int globalLeft = currentScreenGlobalOriginPoint.x();
        int widgetLeft = popupPoint.x();
        out.setWidth(widgetLeft - globalLeft);
    }
    
    
    int globalBottom = currentScreenGlobalOriginPoint.y() + currentScreenGeometry.height();
    int widgetBottom = wholeMenuApproximateHeight + popupPoint.y();
    out.setHeight(widgetBottom - globalBottom);
}

void PatientBrowserMenu::placeAdditionalInfoWidget()
{
    ScreenLayout screenLayout = ScreenManager().getScreenLayout();
    QRect currentScreenGeometry = screenLayout.getScreen(m_currentScreenID).getAvailableGeometry();
    QPoint currentScreenGlobalOriginPoint = currentScreenGeometry.topLeft();

    
    int mainMenuApproximateWidth = m_patientBrowserList->sizeHint().width();
    int menuXPosition = m_patientBrowserList->pos().x();
    int menuYPosition = m_patientBrowserList->pos().y();
    
    m_patientAdditionalInfo->adjustSize();
    int additionalInfoWidgetApproximateWidth = m_patientAdditionalInfo->frameGeometry().width();

    int menuXShift = 0;
    if (menuXPosition + mainMenuApproximateWidth + additionalInfoWidgetApproximateWidth > currentScreenGlobalOriginPoint.x() + currentScreenGeometry.width())
    {
        
        if (mainMenuApproximateWidth + additionalInfoWidgetApproximateWidth >= currentScreenGlobalOriginPoint.x() + currentScreenGeometry.width())
        {
            if (m_leftScreenID != -1)
            {
                
                menuXShift = -additionalInfoWidgetApproximateWidth;
            }
            else if (m_rightScreenID != -1)
            {
                
                menuXShift = mainMenuApproximateWidth;
            }
            else
            {
                
                menuXShift = -additionalInfoWidgetApproximateWidth;
            }
        }
        else
        {
            
            menuXShift = -additionalInfoWidgetApproximateWidth;
        }
    }
    else
    {
        
        menuXShift = mainMenuApproximateWidth;
    }

    m_patientAdditionalInfo->move(menuXPosition + menuXShift, menuYPosition);
}

void PatientBrowserMenu::processSelectedItem(const QString &identifier)
{
    m_patientAdditionalInfo->hide();
    m_patientBrowserList->hide();

    if (m_patientBrowserList->getMarkedItem() != identifier)
    {
        if (!identifier.contains("+"))
        {
            Identifier id(identifier.toInt());
            emit selectedVolume(VolumeRepository::getRepository()->getVolume(id));
        }
        else
        {
            QList<Volume*> volumes;
            foreach (const QString &id, identifier.split("+"))
            {
                volumes << VolumeRepository::getRepository()->getVolume(Identifier(id.toInt()));
            }
            emit selectedVolumes(volumes);
        }
    }
}

void PatientBrowserMenu::createWidgets()
{
    if (m_patientAdditionalInfo)
    {
        delete m_patientAdditionalInfo;
    }

    if (m_patientBrowserList)
    {
        delete m_patientBrowserList;
    }

    m_patientAdditionalInfo = new PatientBrowserMenuExtendedInfo(this);
    m_patientBrowserList = new PatientBrowserMenuList(this);

    m_patientAdditionalInfo->setWindowFlags(Qt::Popup);
    m_patientBrowserList->setWindowFlags(Qt::Popup);

    connect(m_patientAdditionalInfo, SIGNAL(closed()), m_patientBrowserList, SLOT(close()));
    connect(m_patientBrowserList, SIGNAL(closed()), m_patientAdditionalInfo, SLOT(close()));
}

}
